/* pc_interactive.cpp — Single-window SDL3 + Dear ImGui interactive host layer
 * for Resident Evil 2 N64 PC Port.
 *
 * Architecture (lessons from IJIM / BFN / RS64):
 *  - Single SDL3 window (owned by RT64) and single Dear ImGui context (owned by
 *    RT64's Inspector). All chrome draws inside pc_interactive_draw_overlay()
 *    called from RT64's Inspector::newFrame() under inspectorMutex.
 *  - Disable ImGuiConfigFlags_NavEnableGamepad to prevent SDL joystick lock /
 *    inspectorMutex deadlock on Windows.
 *  - Direct MusyX v1.1 DSP audio sink with 100 ms target buffer, adaptive
 *    SDL_SetAudioStreamFrequencyRatio (+-2%), and 64-frame clickless fade-in.
 *  - SDL3 gamepad hotplug, octagonal-gated analog stick, keyboard + gamepad
 *    rebindable controls, and SDL_RumbleGamepad wired to N64 osMotor*.
 */

#include "pc_interactive.h"
#include "pc_config.h"
#include "pc_gfx.h"
#include "pc_guestmem.h"
#include "pc_savestate.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>

namespace {

constexpr uint32_t KSEG0_BASE              = 0x80000000u;
constexpr uint32_t KSEG_PHYS_MASK          = 0x1FFFFFFFu;
constexpr uint32_t RDRAM_8MB_LIMIT         = 0x00800000u;
constexpr unsigned AUDIO_STAGE_MAX_BYTES   = 16384u;
constexpr unsigned AUDIO_FADE_IN_FRAMES    = 64u;
constexpr int      AUDIO_SAMPLE_CLAMP_MAX  = 32767;
constexpr int      AUDIO_SAMPLE_CLAMP_MIN  = -32768;
constexpr uint64_t NS_PER_MS               = 1000000ull;

/* N64 controller button bits (OSContPad.button) */
constexpr uint16_t N64_A       = 0x8000u;
constexpr uint16_t N64_B       = 0x4000u;
constexpr uint16_t N64_Z       = 0x2000u;
constexpr uint16_t N64_START   = 0x1000u;
constexpr uint16_t N64_DUP     = 0x0800u;
constexpr uint16_t N64_DDOWN   = 0x0400u;
constexpr uint16_t N64_DLEFT   = 0x0200u;
constexpr uint16_t N64_DRIGHT  = 0x0100u;
constexpr uint16_t N64_L       = 0x0020u;
constexpr uint16_t N64_R       = 0x0010u;
constexpr uint16_t N64_CU      = 0x0008u;
constexpr uint16_t N64_CD      = 0x0004u;
constexpr uint16_t N64_CL      = 0x0002u;
constexpr uint16_t N64_CR      = 0x0001u;

static const uint16_t kBindToN64[PC_BIND_COUNT] = {
    N64_A, N64_B, N64_Z, N64_START, N64_L, N64_R,
    N64_DUP, N64_DDOWN, N64_DLEFT, N64_DRIGHT,
    N64_CU, N64_CD, N64_CL, N64_CR
};

static const char *const kBindLabels[PC_BIND_COUNT] = {
    "A  (Action / Fire)",
    "B  (Run / Cancel)",
    "Z  (Alt Action)",
    "START  (Inventory)",
    "L  (L Trigger)",
    "R  (Aim)",
    "D-UP  (Forward)",
    "D-DOWN  (Back)",
    "D-LEFT  (Turn Left)",
    "D-RIGHT  (Turn Right)",
    "C-UP  (Pause / Options)",
    "C-DOWN  (Target Switch)",
    "C-LEFT  (Map)",
    "C-RIGHT  (Unused)"
};

/* Global interactive state */
std::atomic<bool>     g_armed{false};
std::atomic<bool>     g_quit_req{false};
std::atomic<bool>     g_paused{false};
std::atomic<bool>     g_fullscreen{false};
std::atomic<bool>     g_fs_pending{false};
std::atomic<bool>     g_ui_capture{false};
std::atomic<int>      g_speed_mult{1};
std::atomic<int>      g_device_mode{0};
std::atomic<unsigned> g_overlay_frames{0};
std::atomic<uint64_t> g_last_vi{0};
std::atomic<uint32_t> g_last_gfx{0};
std::atomic<uint64_t> g_quit_after_vi{0};

/* Audio state */
std::mutex            g_audio_mu;
std::atomic<bool>     g_audio_on{true};
std::atomic<bool>     g_mute{false};
std::atomic<int>      g_gain_pct{100};
std::atomic<bool>     g_audio_flush_req{false};
SDL_AudioStream      *g_stream = nullptr;
bool                  g_dev_failed = false;
bool                  g_stream_resumed = false;
uint32_t              g_stream_rate = 22050u;
float                 g_stream_ratio = 1.0f;
unsigned              g_fade_in_rem = 0;
uint64_t              g_open_ns = 0;
uint64_t              g_feeds = 0;
uint64_t              g_qdrop = 0;
uint64_t              g_underruns = 0;

/* Pad & gamepad state */
std::mutex            g_pad_mu;
uint16_t              g_snap_btn = 0;
int8_t                g_snap_sx = 0;
int8_t                g_snap_sy = 0;
int                   g_snap_have = 0;
SDL_Gamepad          *g_pad = nullptr;
SDL_JoystickID        g_pad_id = 0;
char                  g_pad_name[128] = "None";
std::atomic<bool>     g_pad_connected{false};
std::atomic<int>      g_rumble_req{-1}; /* -1 none, 0 off, 1 on */

/* Edge-detect hotkeys on poll thread */
bool g_prev_f5 = false;
bool g_prev_f9 = false;
bool g_prev_f11 = false;
bool g_prev_esc = false;

/* Pending savestate request (poll/UI -> boot_main) */
std::mutex g_state_mu;
int        g_state_req_kind = 0; /* 0=none, 1=save, 2=load */
int        g_state_req_slot = 0;

/* ImGui dialog & toast state (draw thread owned) */
bool     g_show_controls = false;
bool     g_show_about = false;
bool     g_show_stats = true;
bool     g_imgui_init_applied = false;
char     g_controls_status[128] = "";
std::mutex g_toast_mu;
char     g_toast_msg[160] = "";
uint64_t g_toast_until_ms = 0;
bool     g_toast_error = false;

/* Rebind capture handoff */
std::atomic<int> g_capture_act{-1};
std::atomic<int> g_cap_pending_act{-1};
std::atomic<int> g_cap_pending_key{-1};
std::atomic<int> g_cap_pending_pad{-1};

/* Window geometry tracking */
bool g_win_applied_initial = false;

void post_toast(const char *msg, bool is_err = false) {
    std::lock_guard<std::mutex> lk(g_toast_mu);
    std::snprintf(g_toast_msg, sizeof(g_toast_msg), "%s", msg ? msg : "");
    g_toast_error = is_err;
    g_toast_until_ms = SDL_GetTicks() + 2800ull;
}

const char *pc_pad_virtual_name(int code) {
    switch (code) {
    case PC_PAD_LTRIGGER: return "Left Trigger";
    case PC_PAD_RTRIGGER: return "Right Trigger";
    case PC_PAD_RSTICK_U: return "R-Stick Up";
    case PC_PAD_RSTICK_D: return "R-Stick Down";
    case PC_PAD_RSTICK_L: return "R-Stick Left";
    case PC_PAD_RSTICK_R: return "R-Stick Right";
    default: return nullptr;
    }
}

bool pad_code_pressed(SDL_Gamepad *pad, int code) {
    if (!pad || code < 0) return false;
    if (code < (int)SDL_GAMEPAD_BUTTON_COUNT) {
        return SDL_GetGamepadButton(pad, (SDL_GamepadButton)code);
    }
    constexpr int16_t kTrigThresh = 12000;
    constexpr int16_t kRStickThresh = 16000;
    switch (code) {
    case PC_PAD_LTRIGGER: return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > kTrigThresh;
    case PC_PAD_RTRIGGER: return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > kTrigThresh;
    case PC_PAD_RSTICK_U: return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTY) < -kRStickThresh;
    case PC_PAD_RSTICK_D: return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTY) >  kRStickThresh;
    case PC_PAD_RSTICK_L: return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTX) < -kRStickThresh;
    case PC_PAD_RSTICK_R: return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTX) >  kRStickThresh;
    default: return false;
    }
}

void reconcile_gamepad() {
    if (g_pad && !SDL_GamepadConnected(g_pad)) {
        SDL_CloseGamepad(g_pad);
        g_pad = nullptr;
        g_pad_id = 0;
        std::snprintf(g_pad_name, sizeof(g_pad_name), "None");
        g_pad_connected.store(false);
        post_toast("Gamepad disconnected");
    }
    if (!g_pad) {
        int count = 0;
        SDL_JoystickID *ids = SDL_GetGamepads(&count);
        if (ids && count > 0) {
            SDL_Gamepad *gp = SDL_OpenGamepad(ids[0]);
            if (gp) {
                g_pad = gp;
                g_pad_id = ids[0];
                const char *nm = SDL_GetGamepadName(gp);
                std::snprintf(g_pad_name, sizeof(g_pad_name), "%s", (nm && nm[0]) ? nm : "Gamepad");
                g_pad_connected.store(true);
                char msg[160];
                std::snprintf(msg, sizeof(msg), "Gamepad connected: %s", g_pad_name);
                post_toast(msg);
            }
        }
        SDL_free(ids);
    }
}

/* Map raw SDL gamepad left stick (-32768..32767) into N64 octagonal gate (-85..85). */
void map_gamepad_stick(SDL_Gamepad *pad, int8_t *out_x, int8_t *out_y) {
    int rx = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTX);
    int ry = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTY);
    float fx = (float)rx / 32767.0f;
    float fy = -(float)ry / 32767.0f; /* N64 Y is forward-positive */
    float mag = std::sqrt(fx * fx + fy * fy);
    constexpr float kDeadzone = 0.18f;
    if (mag < kDeadzone) {
        *out_x = 0;
        *out_y = 0;
        return;
    }
    float scaled = (mag - kDeadzone) / (1.0f - kDeadzone);
    if (scaled > 1.0f) scaled = 1.0f;
    float nx = (fx / mag) * scaled * 85.0f;
    float ny = (fy / mag) * scaled * 85.0f;
    int ix = (int)std::lround(nx);
    int iy = (int)std::lround(ny);
    *out_x = (int8_t)std::clamp(ix, -85, 85);
    *out_y = (int8_t)std::clamp(iy, -85, 85);
}

bool audio_try_open(uint32_t rate_hz) {
    if (rate_hz < 8000u || rate_hz > 96000u) rate_hz = 22050u;
    SDL_AudioSpec spec{};
    spec.freq = (int)rate_hz;
    spec.format = SDL_AUDIO_S16;
    spec.channels = 2;
    g_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
    if (!g_stream) {
        g_dev_failed = true;
        std::fprintf(stderr, "[re2-audio] SDL_OpenAudioDeviceStream(%u Hz) failed: %s\n",
                     rate_hz, SDL_GetError());
        return false;
    }
    g_stream_rate = rate_hz;
    g_stream_ratio = 1.0f;
    g_stream_resumed = false;
    g_fade_in_rem = AUDIO_FADE_IN_FRAMES;
    g_open_ns = SDL_GetTicksNS();
    return true;
}

void queue_state_action(int kind, int slot) {
    std::lock_guard<std::mutex> lk(g_state_mu);
    g_state_req_kind = kind;
    g_state_req_slot = std::clamp(slot, 0, 9);
}

void draw_toast(bool is_fs) {
    char msg[160];
    bool is_err = false;
    uint64_t until = 0;
    {
        std::lock_guard<std::mutex> lk(g_toast_mu);
        until = g_toast_until_ms;
        if (!g_toast_msg[0]) return;
        std::snprintf(msg, sizeof(msg), "%s", g_toast_msg);
        is_err = g_toast_error;
    }
    uint64_t now = SDL_GetTicks();
    if (now >= until) return;
    float remain = (float)(until - now) / 2800.0f;
    ImVec4 col = is_err ? ImVec4(0.95f, 0.40f, 0.35f, 1.0f)
                        : ImVec4(0.45f, 0.92f, 0.50f, 1.0f);
    col.w = (remain < 0.25f) ? (remain * 4.0f) : 1.0f;
    const ImVec2 disp = ImGui::GetIO().DisplaySize;
    const float top_y = is_fs ? 10.0f : (ImGui::GetFrameHeight() + 10.0f);
    ImGui::SetNextWindowPos(ImVec2(disp.x - 10.0f, top_y), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
    ImGui::SetNextWindowBgAlpha(0.85f * col.w);
    const ImGuiWindowFlags tf = ImGuiWindowFlags_NoInputs |
        ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("##re2_toast", nullptr, tf))
        ImGui::TextColored(col, "%s", msg);
    ImGui::End();
}

void draw_controls_window() {
    {
        const int p_act = g_cap_pending_act.exchange(-1);
        if (p_act >= 0 && p_act < PC_BIND_COUNT) {
            const int fk = g_cap_pending_key.load();
            const int fp = g_cap_pending_pad.load();
            pc_config_t *mcfg = pc_config_mut();
            if (fk >= 0) mcfg->bind[p_act] = fk;
            if (fp >= 0) mcfg->pad_bind[p_act] = fp;
            pc_config_save();
            std::snprintf(g_controls_status, sizeof(g_controls_status),
                          "Bound %s (saved)", kBindLabels[p_act]);
            g_capture_act.store(-1);
        }
    }
    if (!g_show_controls) return;
    ImGui::SetNextWindowSize(ImVec2(580.0f, 520.0f), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Controls & Gamepad", &g_show_controls, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }
    ImGui::Text("Gamepad: %s", g_pad_connected.load() ? g_pad_name : "None (plug in anytime; Rumble supported)");
    const pc_config_t *cfg = pc_config_get();
    int dev = g_device_mode.load();
    ImGui::TextUnformatted("Input Mode:");
    ImGui::SameLine();
    if (ImGui::RadioButton("Gamepad + Keyboard", &dev, 0)) {
        g_device_mode.store(0);
        pc_config_mut()->device_mode = 0;
        pc_config_save();
    }
    ImGui::SameLine();
    if (ImGui::RadioButton("Keyboard Only", &dev, 1)) {
        g_device_mode.store(1);
        pc_config_mut()->device_mode = 1;
        pc_config_save();
    }
    ImGui::Separator();
    const int cap = g_capture_act.load();
    if (cap >= 0 && cap < PC_BIND_COUNT) {
        ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.25f, 1.0f),
                           "Press a key, gamepad button, trigger, or R-stick for [%s] (ESC cancels)...",
                           kBindLabels[cap]);
    } else {
        ImGui::TextDisabled("Movement: WASD / Arrow Keys / Gamepad Left Stick or D-Pad");
    }
    if (ImGui::BeginTable("re2_bindings", 3,
                          ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                          ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("Action", ImGuiTableColumnFlags_WidthFixed, 175.0f);
        ImGui::TableSetupColumn("Binding (Key | Gamepad)", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Map", ImGuiTableColumnFlags_WidthFixed, 84.0f);
        ImGui::TableHeadersRow();
        for (int a = 0; a < PC_BIND_COUNT; a++) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(kBindLabels[a]);
            ImGui::TableSetColumnIndex(1);
            const int sc = cfg->bind[a];
            const char *kn = (sc > 0 && sc < SDL_SCANCODE_COUNT)
                             ? SDL_GetScancodeName((SDL_Scancode)sc) : nullptr;
            const int pb = cfg->pad_bind[a];
            const char *pn = (pb >= 0 && pb < (int)SDL_GAMEPAD_BUTTON_COUNT)
                             ? SDL_GetGamepadStringForButton((SDL_GamepadButton)pb)
                             : pc_pad_virtual_name(pb);
            char desc[160];
            std::snprintf(desc, sizeof(desc), "%s  |  %s",
                          (kn && kn[0]) ? kn : "-",
                          (pn && pn[0]) ? pn : "-");
            ImGui::TextUnformatted(desc);
            ImGui::TableSetColumnIndex(2);
            ImGui::PushID(a);
            bool armed = (cap == a);
            if (ImGui::Button(armed ? "Cancel" : "Rebind", ImVec2(-1.0f, 0.0f))) {
                g_capture_act.store(armed ? -1 : a);
                g_controls_status[0] = '\0';
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::Spacing();
    if (ImGui::Button("Reset Defaults")) {
        pc_config_reset_bindings();
        g_capture_act.store(-1);
        pc_config_save();
        std::snprintf(g_controls_status, sizeof(g_controls_status), "Defaults restored");
    }
    ImGui::SameLine();
    if (ImGui::Button("Close")) {
        g_capture_act.store(-1);
        g_show_controls = false;
    }
    if (g_controls_status[0]) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.45f, 0.92f, 0.50f, 1.0f), "%s", g_controls_status);
    }
    ImGui::End();
}

void draw_about_window() {
    if (!g_show_about) return;
    ImGui::SetNextWindowSize(ImVec2(460.0f, 240.0f), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("About RE2-N64", &g_show_about, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }
    ImGui::TextUnformatted("RE2-N64 — Unofficial Native PC Port");
    ImGui::Separator();
    ImGui::TextWrapped(
        "Unofficial open-source PC port engine built from the 100%%-matching N64 decompilation "
        "using RT64 (S2DEX2 + F3DEX2.Rej), MusyX v1.1 + GSM 06.10 HLE audio, SDL3 gamepad + "
        "rumble, and automatic 32 KiB SRAM saves. Not affiliated with or endorsed by Capcom Co., "
        "Ltd. or Nintendo Co., Ltd.");
    ImGui::Spacing();
    ImGui::TextDisabled("Hotkeys: F5 Quick Save | F9 Quick Load | F11 Fullscreen");
    ImGui::Spacing();
    if (ImGui::Button("OK", ImVec2(90.0f, 0.0f))) g_show_about = false;
    ImGui::End();
}

} // namespace

extern "C" {

int pc_interactive_init(void) {
    pc_config_init_once();
    const pc_config_t *cfg = pc_config_get();
    g_mute.store(cfg->mute != 0);
    g_gain_pct.store(cfg->volume);
    g_device_mode.store(cfg->device_mode);
    g_show_stats = (cfg->show_stats != 0);
    g_fullscreen.store(cfg->fullscreen != 0);
    if (cfg->fullscreen) g_fs_pending.store(true);

    const char *env_aud = std::getenv("RE2_AUDIO");
    if (env_aud && env_aud[0] == '0') g_audio_on.store(false);
    const char *env_quit = std::getenv("RE2_QUIT_AFTER_VI");
    if (env_quit && env_quit[0]) g_quit_after_vi.store((uint64_t)std::strtoull(env_quit, nullptr, 10));

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO)) {
        std::fprintf(stderr, "[re2-interactive] SDL_Init failed: %s\n", SDL_GetError());
        return 0;
    }
    reconcile_gamepad();
    g_armed.store(true);
    std::fprintf(stderr, "[re2-interactive] SDL3 interactive layer armed (audio=%d, gamepad=%s)\n",
                 g_audio_on.load() ? 1 : 0, g_pad_connected.load() ? g_pad_name : "none");
    return 1;
}

int pc_interactive_poll(uint64_t vi_fields, uint32_t gfx_submits) {
    if (!g_armed.load()) return 0;
    g_last_vi.store(vi_fields, std::memory_order_relaxed);
    g_last_gfx.store(gfx_submits, std::memory_order_relaxed);

    uint64_t qvi = g_quit_after_vi.load();
    if (qvi > 0 && vi_fields >= qvi) {
        g_quit_req.store(true);
        return 1;
    }

    SDL_PumpEvents();

    /* Peek for quit/window-close without consuming events owned by RT64 Inspector */
    SDL_Event evs[16];
    int n = SDL_PeepEvents(evs, 16, SDL_PEEKEVENT, SDL_EVENT_FIRST, SDL_EVENT_LAST);
    for (int i = 0; i < n; i++) {
        if (evs[i].type == SDL_EVENT_QUIT || evs[i].type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
            g_quit_req.store(true);
        }
    }

    /* Apply initial window size/position once RT64 creates the SDL window */
    if (!g_win_applied_initial && pc_gfx_window_id() != 0) {
        g_win_applied_initial = true;
        const pc_config_t *cfg = pc_config_get();
        if (cfg->width >= 320 && cfg->height >= 240)
            pc_gfx_set_window_size(cfg->width, cfg->height);
        if ((cfg->has_pos & 3) == 3)
            pc_gfx_set_window_pos(cfg->pos_x, cfg->pos_y);
    }

    if (g_fs_pending.exchange(false)) {
        pc_gfx_set_fullscreen(g_fullscreen.load() ? 1 : 0);
    }

    /* Hotplug gamepad check every ~30 VIs */
    if ((vi_fields % 30ull) == 0ull) {
        reconcile_gamepad();
    }

    /* Apply pending Rumble Pak motor command on main/poll thread */
    int rreq = g_rumble_req.exchange(-1);
    if (rreq >= 0 && g_pad) {
        if (rreq > 0) {
            SDL_RumbleGamepad(g_pad, 0xC000u, 0xE000u, 2000u);
        } else {
            SDL_RumbleGamepad(g_pad, 0u, 0u, 0u);
        }
    }

    int numkeys = 0;
    const bool *keys = SDL_GetKeyboardState(&numkeys);
    auto key_down = [&](int sc) -> bool {
        return keys && sc > 0 && sc < numkeys && keys[sc];
    };

    /* Rebind capture scanner */
    const int cap = g_capture_act.load();
    if (cap >= 0 && cap < PC_BIND_COUNT) {
        if (key_down(SDL_SCANCODE_ESCAPE)) {
            g_capture_act.store(-1);
        } else {
            int found_k = -1, found_p = -1;
            for (int sc = SDL_SCANCODE_A; sc < std::min(numkeys, (int)SDL_SCANCODE_COUNT); sc++) {
                if (sc == SDL_SCANCODE_ESCAPE || sc == SDL_SCANCODE_F5 ||
                    sc == SDL_SCANCODE_F9 || sc == SDL_SCANCODE_F11) continue;
                if (keys[sc]) { found_k = sc; break; }
            }
            if (found_k < 0 && g_pad) {
                for (int b = 0; b < (int)SDL_GAMEPAD_BUTTON_COUNT; b++) {
                    if (SDL_GetGamepadButton(g_pad, (SDL_GamepadButton)b)) { found_p = b; break; }
                }
                if (found_p < 0) {
                    const int vcodes[] = { PC_PAD_LTRIGGER, PC_PAD_RTRIGGER,
                                           PC_PAD_RSTICK_U, PC_PAD_RSTICK_D,
                                           PC_PAD_RSTICK_L, PC_PAD_RSTICK_R };
                    for (int vc : vcodes) {
                        if (pad_code_pressed(g_pad, vc)) { found_p = vc; break; }
                    }
                }
            }
            if (found_k >= 0 || found_p >= 0) {
                g_cap_pending_key.store(found_k);
                g_cap_pending_pad.store(found_p);
                g_cap_pending_act.store(cap);
            }
        }
        std::lock_guard<std::mutex> lk(g_pad_mu);
        g_snap_btn = 0; g_snap_sx = 0; g_snap_sy = 0; g_snap_have = 1;
        return g_quit_req.load() ? 1 : 0;
    }

    /* Global hotkeys (edge-triggered) */
    bool f5  = key_down(SDL_SCANCODE_F5);
    bool f9  = key_down(SDL_SCANCODE_F9);
    bool f11 = key_down(SDL_SCANCODE_F11);
    bool esc = key_down(SDL_SCANCODE_ESCAPE);
    if (f5 && !g_prev_f5) {
        queue_state_action(1, pc_config_get()->state_slot);
    }
    if (f9 && !g_prev_f9) {
        queue_state_action(2, pc_config_get()->state_slot);
    }
    if (f11 && !g_prev_f11) {
        bool nf = !g_fullscreen.load();
        g_fullscreen.store(nf);
        g_fs_pending.store(true);
        pc_config_mut()->fullscreen = nf ? 1 : 0;
        pc_config_save();
        post_toast(nf ? "Fullscreen ON (F11)" : "Windowed mode (F11)");
    }
    if (esc && !g_prev_esc && g_fullscreen.load()) {
        g_fullscreen.store(false);
        g_fs_pending.store(true);
    }
    g_prev_f5 = f5; g_prev_f9 = f9; g_prev_f11 = f11; g_prev_esc = esc;

    /* Freeze game input while user interacts with ImGui menu/dialogs */
    if (g_ui_capture.load()) {
        std::lock_guard<std::mutex> lk(g_pad_mu);
        g_snap_btn = 0; g_snap_sx = 0; g_snap_sy = 0; g_snap_have = 1;
        return g_quit_req.load() ? 1 : 0;
    }

    const pc_config_t *cfg = pc_config_get();
    uint16_t btn = 0;
    for (int i = 0; i < PC_BIND_COUNT; i++) {
        if (key_down(cfg->bind[i])) btn |= kBindToN64[i];
    }
    /* Convenient built-in secondary aliases for RE2 comfort */
    if (key_down(SDL_SCANCODE_RETURN)) btn |= N64_START;
    if (key_down(SDL_SCANCODE_J))      btn |= N64_A;
    if (key_down(SDL_SCANCODE_K))      btn |= N64_B;
    if (key_down(SDL_SCANCODE_RSHIFT)) btn |= N64_R;
    if (key_down(SDL_SCANCODE_I))      btn |= N64_START;

    /* Keyboard WASD analog stick (magnitude 85, forward-positive Y) */
    int ksx = 0, ksy = 0;
    if (key_down(SDL_SCANCODE_W) || key_down(SDL_SCANCODE_KP_8)) ksy += 85;
    if (key_down(SDL_SCANCODE_S) || key_down(SDL_SCANCODE_KP_2)) ksy -= 85;
    if (key_down(SDL_SCANCODE_A) || key_down(SDL_SCANCODE_KP_4)) ksx -= 85;
    if (key_down(SDL_SCANCODE_D) || key_down(SDL_SCANCODE_KP_6)) ksx += 85;

    int8_t sx = (int8_t)std::clamp(ksx, -85, 85);
    int8_t sy = (int8_t)std::clamp(ksy, -85, 85);

    if (g_device_mode.load() == 0 && g_pad) {
        for (int i = 0; i < PC_BIND_COUNT; i++) {
            if (pad_code_pressed(g_pad, cfg->pad_bind[i])) btn |= kBindToN64[i];
        }
        /* Also let WEST (X/Square) act as B (Run/Cancel) and RIGHTSHOULDER act as R (Aim) */
        if (SDL_GetGamepadButton(g_pad, SDL_GAMEPAD_BUTTON_WEST))           btn |= N64_B;
        if (SDL_GetGamepadButton(g_pad, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)) btn |= N64_R;

        int8_t gx = 0, gy = 0;
        map_gamepad_stick(g_pad, &gx, &gy);
        if (gx != 0 || gy != 0) {
            sx = gx;
            sy = gy;
        }
    }

    {
        std::lock_guard<std::mutex> lk(g_pad_mu);
        g_snap_btn = btn;
        g_snap_sx = sx;
        g_snap_sy = sy;
        g_snap_have = 1;
    }
    return g_quit_req.load() ? 1 : 0;
}

void pc_interactive_draw_overlay(void) {
    if (!g_armed.load()) return;
    g_overlay_frames.fetch_add(1u, std::memory_order_relaxed);

    if (!g_imgui_init_applied) {
        g_imgui_init_applied = true;
        ImGuiIO &io = ImGui::GetIO();
        /* Prevent ImGui gamepad polling deadlock with SDL joystick lock on Windows */
        io.ConfigFlags &= ~ImGuiConfigFlags_NavEnableGamepad;
        io.IniFilename = nullptr;
    }

    const bool is_fs = g_fullscreen.load();
    bool menu_open = false;

    if (!is_fs && ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            menu_open = true;
            int slot = pc_config_get()->state_slot;
            char lbl[64];
            std::snprintf(lbl, sizeof(lbl), "Quick Save (Slot %d)", slot);
            if (ImGui::MenuItem(lbl, "F5")) queue_state_action(1, slot);
            std::snprintf(lbl, sizeof(lbl), "Quick Load (Slot %d)", slot);
            if (ImGui::MenuItem(lbl, "F9")) queue_state_action(2, slot);
            if (ImGui::BeginMenu("Savestate Slot")) {
                for (int s = 0; s < 10; s++) {
                    std::snprintf(lbl, sizeof(lbl), "Slot %d", s);
                    if (ImGui::MenuItem(lbl, nullptr, slot == s)) {
                        pc_config_mut()->state_slot = s;
                        pc_config_save();
                    }
                }
                ImGui::EndMenu();
            }
            ImGui::Separator();
            bool p = g_paused.load();
            if (ImGui::MenuItem("Pause Emulation", nullptr, p)) {
                g_paused.store(!p);
                if (!p) g_audio_flush_req.store(true);
                post_toast(!p ? "Paused" : "Resumed");
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Quit", "Alt+F4")) {
                g_quit_req.store(true);
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Display")) {
            menu_open = true;
            bool fs = g_fullscreen.load();
            if (ImGui::MenuItem("Fullscreen", "F11", fs)) {
                g_fullscreen.store(!fs);
                g_fs_pending.store(true);
                pc_config_mut()->fullscreen = !fs ? 1 : 0;
                pc_config_save();
            }
            ImGui::Separator();
            int ws = pc_config_get()->widescreen;
            if (ImGui::BeginMenu("Aspect Ratio")) {
                if (ImGui::MenuItem("4:3 (Original)", nullptr, ws == 0)) {
                    pc_config_mut()->widescreen = 0; pc_config_save(); pc_gfx_apply_widescreen_config(0);
                }
                if (ImGui::MenuItem("Smart Widescreen (Menus 16:9, Rooms 4:3)", nullptr, ws == 1)) {
                    pc_config_mut()->widescreen = 1; pc_config_save(); pc_gfx_apply_widescreen_config(1);
                }
                if (ImGui::MenuItem("16:9 Full Widescreen", nullptr, ws == 2)) {
                    pc_config_mut()->widescreen = 2; pc_config_save(); pc_gfx_apply_widescreen_config(2);
                }
                ImGui::EndMenu();
            }
            int mfps = pc_max_fps_cap();
            if (ImGui::BeginMenu("Framerate (RT64 Interpolation)")) {
                const struct { const char *name; int v; } caps[] = {
                    {"30 FPS (Original)", 30},
                    {"60 FPS (Smooth)", 60},
                    {"120 FPS (Ultra Smooth)", 120}
                };
                for (auto &c : caps) {
                    if (ImGui::MenuItem(c.name, nullptr, mfps == c.v)) {
                        pc_set_max_fps_cap(c.v);
                        pc_config_save();
                        pc_gfx_apply_fps_config(30, c.v);
                    }
                }
                ImGui::EndMenu();
            }
            bool hires = pc_hires_lock_enabled() != 0;
            if (ImGui::MenuItem("Lock Hi-Res 640x480 (No Downscale)", nullptr, hires)) {
                pc_set_hires_lock_enabled(!hires ? 1 : 0);
                pc_config_save();
                post_toast(!hires ? "Hi-Res 640x480 Lock ON (takes effect on next room/cut)" : "Dynamic Resolution Restored");
            }
            bool hdui = pc_hd_ui_enabled() != 0;
            if (ImGui::MenuItem("HD Crisp Text & 2D UI", nullptr, hdui)) {
                pc_set_hd_ui_enabled(!hdui ? 1 : 0);
                pc_config_save();
                post_toast(!hdui ? "HD Crisp Text & UI ON" : "Original N64 Bilinear UI");
            }
            int spd = g_speed_mult.load();
            if (ImGui::BeginMenu("Emulation Speed")) {
                const struct { const char *name; int v; } speeds[] = {
                    {"1x (Normal)", 1}, {"2x Fast", 2}, {"4x Fast", 4}, {"Turbo (Unlimited)", 0}
                };
                for (auto &sp : speeds) {
                    if (ImGui::MenuItem(sp.name, nullptr, spd == sp.v)) {
                        g_speed_mult.store(sp.v);
                        g_audio_flush_req.store(true);
                    }
                }
                ImGui::EndMenu();
            }
            if (ImGui::MenuItem("Show Status Info", nullptr, g_show_stats)) {
                g_show_stats = !g_show_stats;
                pc_config_mut()->show_stats = g_show_stats ? 1 : 0;
                pc_config_save();
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Audio")) {
            menu_open = true;
            bool m = g_mute.load();
            if (ImGui::MenuItem("Mute", nullptr, m)) {
                g_mute.store(!m);
                pc_config_mut()->mute = !m ? 1 : 0;
                pc_config_save();
            }
            int vol = g_gain_pct.load();
            ImGui::SetNextItemWidth(160.0f);
            if (ImGui::SliderInt("Volume %", &vol, 0, 150)) {
                g_gain_pct.store(vol);
                pc_config_mut()->volume = vol;
                pc_config_save();
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Controls")) {
            menu_open = true;
            if (ImGui::MenuItem("Configure Controls & Gamepad...")) {
                g_show_controls = true;
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Help")) {
            menu_open = true;
            if (ImGui::MenuItem("About Resident Evil 2 PC Port")) {
                g_show_about = true;
            }
            ImGui::EndMenu();
        }
        if (g_show_stats) {
            char st[96];
            std::snprintf(st, sizeof(st), "VI:%llu  GFX:%u  %s%s",
                          (unsigned long long)g_last_vi.load(std::memory_order_relaxed),
                          g_last_gfx.load(std::memory_order_relaxed),
                          g_paused.load() ? "[PAUSED] " : "",
                          g_pad_connected.load() ? "[PAD]" : "[KBD]");
            float tw = ImGui::CalcTextSize(st).x;
            float avail = ImGui::GetContentRegionAvail().x;
            if (avail > tw + 16.0f) {
                ImGui::SetCursorPosX(ImGui::GetCursorPosX() + avail - tw - 8.0f);
                ImGui::TextDisabled("%s", st);
            }
        }
        ImGui::EndMainMenuBar();
    }

    draw_controls_window();
    draw_about_window();
    draw_toast(is_fs);

    const bool cap = menu_open || g_show_controls || g_show_about ||
                     ImGui::GetIO().WantTextInput || (g_capture_act.load() >= 0);
    g_ui_capture.store(cap, std::memory_order_relaxed);
}

void pc_interactive_pad_state(uint16_t *btn, int8_t *sx, int8_t *sy, int *have) {
    std::lock_guard<std::mutex> lk(g_pad_mu);
    *btn = g_snap_btn;
    *sx = g_snap_sx;
    *sy = g_snap_sy;
    *have = g_snap_have;
}

int pc_interactive_paused(void) { return g_paused.load() ? 1 : 0; }
int pc_interactive_speed(void)  { return g_speed_mult.load(); }

int pc_interactive_has_gamepad(int channel) {
    return (channel == 0 && g_pad_connected.load()) ? 1 : 0;
}

void pc_interactive_set_rumble(int channel, int on) {
    if (channel != 0 || !g_pad_connected.load()) return;
    g_rumble_req.store(on ? 1 : 0, std::memory_order_relaxed);
}

int pc_interactive_pop_state_action(int *out_slot) {
    std::lock_guard<std::mutex> lk(g_state_mu);
    int k = g_state_req_kind;
    if (k != 0 && out_slot) *out_slot = g_state_req_slot;
    g_state_req_kind = 0;
    return k;
}

void pc_interactive_notify_state_result(int is_load, int slot, int ok, const char *detail) {
    char msg[160];
    std::snprintf(msg, sizeof(msg), "%s Slot %d: %s%s%s",
                  is_load ? "Loaded" : "Saved", slot,
                  ok ? "OK" : "FAILED",
                  (detail && detail[0]) ? " — " : "",
                  (detail && detail[0]) ? detail : "");
    post_toast(msg, !ok);
}

void pc_interactive_audio_feed(uint32_t dram_phys, uint32_t len, uint32_t rate_hz) {
    std::lock_guard<std::mutex> lk(g_audio_mu);
    if (!g_armed.load() || !g_audio_on.load() ||
        (dram_phys & KSEG_PHYS_MASK) + len > RDRAM_8MB_LIMIT) {
        if (g_audio_on.load()) g_qdrop++;
        return;
    }
    const uint8_t *src = static_cast<const uint8_t *>(
        pc_guest_ptr(KSEG0_BASE + (dram_phys & KSEG_PHYS_MASK)));
    unsigned nw = len / 4u;
    if (!nw) return;
    if (nw > AUDIO_STAGE_MAX_BYTES / 4u) nw = AUDIO_STAGE_MAX_BYTES / 4u;
    static thread_local int16_t stage[AUDIO_STAGE_MAX_BYTES / 4u * 2u];
    unsigned nb = nw * 4u;
    g_feeds++;

    if (!g_stream && !g_dev_failed) {
        if (!audio_try_open(rate_hz)) return;
    } else if (g_stream && rate_hz >= 8000u && rate_hz <= 96000u && rate_hz != g_stream_rate) {
        SDL_AudioSpec ns{};
        ns.freq = (int)rate_hz;
        ns.format = SDL_AUDIO_S16;
        ns.channels = 2;
        if (SDL_SetAudioStreamFormat(g_stream, &ns, nullptr)) {
            g_stream_rate = rate_hz;
            g_fade_in_rem = AUDIO_FADE_IN_FRAMES;
        } else {
            SDL_DestroyAudioStream(g_stream);
            g_stream = nullptr;
            g_dev_failed = false;
            if (!audio_try_open(rate_hz)) return;
        }
    }
    if (!g_stream) return;

    if (g_audio_flush_req.exchange(false)) {
        SDL_PauseAudioStreamDevice(g_stream);
        SDL_ClearAudioStream(g_stream);
        SDL_SetAudioStreamFrequencyRatio(g_stream, 1.0f);
        g_stream_ratio = 1.0f;
        g_stream_resumed = false;
        g_fade_in_rem = AUDIO_FADE_IN_FRAMES;
        g_open_ns = SDL_GetTicksNS();
    }

    int queued = SDL_GetAudioStreamQueued(g_stream);
    const int spd = g_speed_mult.load();
    const uint32_t cap  = (spd != 1) ? (g_stream_rate * 4u * 120u / 1000u)
                                     : (g_stream_rate * 4u * 360u / 1000u);
    const uint32_t need = (spd != 1) ? (g_stream_rate * 4u *  40u / 1000u)
                                     : (g_stream_rate * 4u * 100u / 1000u);
    const uint32_t resync_hi = g_stream_rate * 4u * 500u / 1000u;

    if (spd == 1 && queued > 0 && (uint32_t)queued > resync_hi) {
        SDL_PauseAudioStreamDevice(g_stream);
        SDL_ClearAudioStream(g_stream);
        SDL_SetAudioStreamFrequencyRatio(g_stream, 1.0f);
        g_stream_ratio = 1.0f;
        g_stream_resumed = false;
        g_fade_in_rem = AUDIO_FADE_IN_FRAMES;
        g_open_ns = SDL_GetTicksNS();
        queued = 0;
    }
    if (g_stream_resumed && queued == 0) {
        g_underruns++;
        g_fade_in_rem = AUDIO_FADE_IN_FRAMES;
    }
    if ((uint64_t)(queued > 0 ? queued : 0) + nb > cap) {
        if (!g_stream_resumed && queued > 0) {
            SDL_ResumeAudioStreamDevice(g_stream);
            g_stream_resumed = true;
        }
        g_qdrop += nb;
        return;
    }

    const int gain = g_mute.load() ? 0 : g_gain_pct.load();
    for (unsigned i = 0; i < nw; i++) {
        uint32_t w;
        std::memcpy(&w, src + 4u * i, 4u);
        long l = (long)(int16_t)(w >> 16) * gain / 100;
        long r = (long)(int16_t)(w & 0xFFFFu) * gain / 100;
        if (g_fade_in_rem > 0u) {
            long num = (long)(AUDIO_FADE_IN_FRAMES - g_fade_in_rem);
            l = (l * num) / (long)AUDIO_FADE_IN_FRAMES;
            r = (r * num) / (long)AUDIO_FADE_IN_FRAMES;
            g_fade_in_rem--;
        }
        stage[2 * i]     = (int16_t)std::clamp(l, (long)AUDIO_SAMPLE_CLAMP_MIN, (long)AUDIO_SAMPLE_CLAMP_MAX);
        stage[2 * i + 1] = (int16_t)std::clamp(r, (long)AUDIO_SAMPLE_CLAMP_MIN, (long)AUDIO_SAMPLE_CLAMP_MAX);
    }
    if (!SDL_PutAudioStreamData(g_stream, stage, (int)nb)) {
        g_qdrop += nb;
        return;
    }
    int q_after = SDL_GetAudioStreamQueued(g_stream);
    if (!g_stream_resumed) {
        uint64_t held_ms = (SDL_GetTicksNS() - g_open_ns) / NS_PER_MS;
        if ((q_after > 0 && (uint32_t)q_after >= need) || (held_ms >= 1000ull && q_after > 0)) {
            SDL_ResumeAudioStreamDevice(g_stream);
            g_stream_resumed = true;
        }
    } else if (spd == 1 && g_stream_rate > 0u && q_after >= 0) {
        float q_ms = (float)q_after * 1000.0f / (float)(g_stream_rate * 4u);
        float err = q_ms - 100.0f;
        float ratio = 1.0f;
        if (err > 15.0f) {
            ratio = std::min(1.020f, 1.0f + (err - 15.0f) * 0.0005f);
        } else if (err < -15.0f) {
            ratio = std::max(0.980f, 1.0f + (err + 15.0f) * 0.0005f);
        }
        if (std::fabs(ratio - g_stream_ratio) >= 0.0005f) {
            SDL_SetAudioStreamFrequencyRatio(g_stream, ratio);
            g_stream_ratio = ratio;
        }
    } else if (spd != 1 && g_stream_ratio != 1.0f) {
        SDL_SetAudioStreamFrequencyRatio(g_stream, 1.0f);
        g_stream_ratio = 1.0f;
    }
}

void pc_interactive_audio_clear(void) {
    std::lock_guard<std::mutex> lk(g_audio_mu);
    if (g_stream) {
        SDL_PauseAudioStreamDevice(g_stream);
        SDL_ClearAudioStream(g_stream);
        SDL_SetAudioStreamFrequencyRatio(g_stream, 1.0f);
        g_stream_ratio = 1.0f;
        g_stream_resumed = false;
        g_fade_in_rem = AUDIO_FADE_IN_FRAMES;
        g_open_ns = SDL_GetTicksNS();
    }
}

void pc_interactive_shutdown(void) {
    if (!g_armed.exchange(false)) return;
    {
        std::lock_guard<std::mutex> lk(g_audio_mu);
        if (g_stream) {
            SDL_DestroyAudioStream(g_stream);
            g_stream = nullptr;
        }
    }
    if (g_pad) {
        SDL_RumbleGamepad(g_pad, 0, 0, 0);
        SDL_CloseGamepad(g_pad);
        g_pad = nullptr;
        g_pad_connected.store(false);
    }
}

int pc_interactive_armed(void)              { return g_armed.load() ? 1 : 0; }
int pc_interactive_fullscreen(void)         { return g_fullscreen.load() ? 1 : 0; }
int pc_interactive_ui_capture(void)         { return g_ui_capture.load() ? 1 : 0; }
unsigned pc_interactive_overlay_frames(void){ return g_overlay_frames.load(std::memory_order_relaxed); }
int pc_interactive_show_rt64_editor(void)   { return 0; }

} // extern "C"
