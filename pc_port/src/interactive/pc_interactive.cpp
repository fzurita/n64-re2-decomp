// pc_interactive.cpp — Single-window SDL3 + Dear ImGui interactive host layer
// for RE2-N64 (ported from the Battle for Naboo ImGui implementation, with
// RE2-specific rendering, resolution-lock, HD UI, Rumble Pak, and adaptive
// MusyX audio preserved).
//
// Architecture (ONE window, ONE ImGui context, owner-thread discipline):
//   * The ONLY SDL window is RT64's Vulkan/D3D12 game window and the ONLY
//     ImGui context is RT64 Inspector's. All UI chrome draws inside
//     Inspector::newFrame() via pc_interactive_draw_overlay(), on RT64's
//     state/workload thread under inspectorMutex.
//   * ImGuiConfigFlags_NavEnableGamepad is disabled to prevent SDL joystick
//     lock / inspectorMutex deadlock on Windows.
//   * The poll thread drains SDL3's event queue (preventing 65k queue growth),
//     reconciles gamepad hotplug, applies deferred fullscreen/FPS/widescreen/
//     rumble intents, saves debounced window geometry, and latches pad state.
//   * Direct MusyX v1.1 + GSM audio sink with 100 ms target buffer, adaptive
//     SDL_SetAudioStreamFrequencyRatio (+-2%), and 64-frame clickless fade-in.

#include "pc_interactive.h"
#include "pc_guestmem.h"
#include "pc_gfx.h"
#include "pc_config.h"
#include "pc_persistence.h"
#include "pc_savestate.h"
#include "pc_worldsnap.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_filesystem.h>
#include "imgui.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <mutex>
#include <sys/stat.h>

#ifdef _WIN32
static inline int re2_setenv(const char *name_, const char *value_, int overwrite_) {
    char buf_[1024];
    if (!name_ || !value_) return -1;
    if (!overwrite_ && std::getenv(name_)) return 0;
    size_t ln_ = std::strlen(name_), lv_ = std::strlen(value_);
    if (ln_ + lv_ + 2u > sizeof buf_) return -1;
    std::memcpy(buf_, name_, ln_);
    buf_[ln_] = '=';
    std::memcpy(buf_ + ln_ + 1u, value_, lv_ + 1u);
    return _putenv(buf_);
}
#define setenv re2_setenv
#endif

namespace {

// libultra CONT_* wire bits (OSContPad.button)
constexpr uint16_t BIT_A      = 0x8000u;
constexpr uint16_t BIT_B      = 0x4000u;
constexpr uint16_t BIT_Z      = 0x2000u;
constexpr uint16_t BIT_START  = 0x1000u;
constexpr uint16_t BIT_DUP    = 0x0800u;
constexpr uint16_t BIT_DDOWN  = 0x0400u;
constexpr uint16_t BIT_DLEFT  = 0x0200u;
constexpr uint16_t BIT_DRIGHT = 0x0100u;
constexpr uint16_t BIT_L      = 0x0020u;
constexpr uint16_t BIT_R      = 0x0010u;
constexpr uint16_t BIT_CU     = 0x0008u;
constexpr uint16_t BIT_CD     = 0x0004u;
constexpr uint16_t BIT_CL     = 0x0002u;
constexpr uint16_t BIT_CR     = 0x0001u;

// N64 octagonal stick gate constants
constexpr double STICK_CARDINAL = 85.0;
constexpr double STICK_DIAGONAL = 69.0;
constexpr double STICK_DZ       = 7.0 / 85.0;
constexpr int    KBD_MAG        = 85;

// Gamepad axis & capture thresholds (SDL3 Sint16 range [-32768, 32767])
constexpr int    PAD_TRIGGER_THRESHOLD  = 14000;
constexpr int    PAD_RSTICK_THRESHOLD   = 15000;
constexpr int    PAD_CAPTURE_TRIGGER_TH = 18000;
constexpr int    PAD_CAPTURE_RSTICK_TH  = 20000;
constexpr double PAD_AXIS_SCALE         = 32768.0;

// Guest memory & audio staging constants
constexpr uint32_t KSEG0_BASE              = 0x80000000u;
constexpr uint32_t KSEG_PHYS_MASK          = 0x1FFFFFFFu;
constexpr uint32_t RDRAM_8MB_LIMIT         = 0x00800000u;
constexpr unsigned AUDIO_STAGE_MAX_BYTES   = 16384u;
constexpr unsigned AUDIO_FADE_IN_FRAMES    = 64u;
constexpr uint32_t AUDIO_DEFAULT_RATE_HZ   = 22050u;
constexpr long     AUDIO_SAMPLE_CLAMP_MAX  = 32767;
constexpr long     AUDIO_SAMPLE_CLAMP_MIN  = -32768;

// Nanosecond timing constants
constexpr uint64_t NS_PER_MS                = 1000000ull;
constexpr double   NS_PER_SEC_F             = 1e9;
constexpr uint64_t PAD_HOTPLUG_PERIOD_NS    = 250000000ull;
constexpr uint64_t RATE_SAMPLE_PERIOD_NS    = 500000000ull;
constexpr uint64_t OVERLAY_STALE_TIMEOUT_NS = 2000000000ull;

std::atomic<bool>     g_armed{false};
std::atomic<bool>     g_paused{false};
std::atomic<bool>     g_quit{false};
std::atomic<int>      g_gain_pct{100};
std::atomic<bool>     g_mute{false};
std::atomic<int>      g_speed_mult{1}; /* 1/2/4 = speed mult, 0 = turbo */
std::atomic<bool>     g_audio_flush_req{false};
std::atomic<int>      g_device_mode{0}; /* 0=gamepad+keyboard, 1=keyboard only */

/* Live status-bar rates (poll-thread written, draw-thread read) */
std::atomic<int>      g_fps_x10{0};
std::atomic<int>      g_sim_fps_x10{0};
std::atomic<int>      g_virate_x10{0};
std::atomic<int>      g_res_w{0}, g_res_h{0};
std::atomic<bool>     g_fps_cfg_pending{false};
std::atomic<int>      g_wide_cfg_pending{-1};
std::atomic<int>      g_wide_resize_pending{0};

/* Cross-thread overlay state (draw thread <-> poll thread) */
std::atomic<bool>     g_ui_capture{false};
std::atomic<bool>     g_fullscreen{false};
std::atomic<int>      g_fs_pending{-1}; /* -1 none, 0 off, 1 on */
bool                  g_win_applied_initial = false; // poll thread only
bool                  g_win_size_dirty = false;      // poll thread only
uint64_t              g_win_size_dirty_ms = 0;       // poll thread only
std::atomic<uint64_t> g_last_overlay_ns{0};
std::atomic<unsigned> g_overlay_frames{0};
std::atomic<float>    g_viewport_inset_top{0.0f};
std::atomic<float>    g_viewport_inset_bottom{0.0f};
std::atomic<uint64_t> g_vi{0};
std::atomic<uint32_t> g_submits{0};
std::atomic<uint64_t> g_quit_after_vi{0};

/* Gamepad & Rumble state */
SDL_Gamepad          *g_pad = nullptr; // poll thread only
std::mutex            g_pad_info_mu;
char                  g_pad_name[128] = "";
std::atomic<bool>     g_pad_connected{false};
std::atomic<int>      g_rumble_req{-1}; /* -1 none, 0 off, 1 on */

/* Latched pad snapshot */
std::mutex            g_pad_mu;
uint16_t              g_snap_btn = 0;
int8_t                g_snap_sx = 0, g_snap_sy = 0;
int                   g_snap_have = 0;
unsigned long long    g_snap_seq = 0;

/* Overlay widget state (touched ONLY on the draw thread) */
bool g_imgui_init_applied = false;
bool g_show_controls = false, g_show_about = false, g_show_stats = true;
bool g_show_storage = false, g_show_states = false, g_show_rt64_editor = false;
int  g_state_slot = 0;
char g_storage_edit[512] = {};
bool g_storage_edit_loaded = false;
char g_storage_status[160] = {};
char g_controls_status[160] = {};
char g_manual_state_path[640] = {};
bool g_manual_state_loaded = false;

/* Toast state (mutex-guarded so both poll and draw threads can post) */
std::mutex g_toast_mu;
char       g_toast_msg[192] = {};
int        g_toast_error = 0;
uint64_t   g_toast_until_ms = 0;

/* Audio sink state (RE2 smooth drift-tracking + 64-frame clickless fade-in) */
std::mutex            g_audio_mu;
std::atomic<bool>     g_audio_on{true};
SDL_AudioStream      *g_stream = nullptr;
bool                  g_dev_failed = false;
bool                  g_stream_resumed = false;
uint32_t              g_stream_rate = AUDIO_DEFAULT_RATE_HZ;
float                 g_stream_ratio = 1.0f;
unsigned              g_fade_in_rem = 0;
uint64_t              g_open_ns = 0;
unsigned long long    g_feeds = 0, g_bytes = 0, g_qdrop = 0, g_underruns = 0;

/* DPI scale tracking (poll thread -> draw thread) */
std::atomic<float> g_ui_scale{1.0f};
float              g_applied_ui_scale = 0.0f; // draw thread only

/* Controls rebind capture state */
std::atomic<int> g_capture_act{-1};
std::atomic<int> g_cap_pending_act{-1};
std::atomic<int> g_cap_pending_key{-1};
std::atomic<int> g_cap_pending_pad{-1};

static const char *const kPcBindLabels[PC_BIND_COUNT] = {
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
    "C-UP  (Pause / Opt)",
    "C-DOWN  (Target)",
    "C-LEFT  (Map)",
    "C-RIGHT  (Unused)"
};

static void apply_fps_to_rt64() {
    /* Defer to pc_interactive_poll() so we never mutate RT64 userConfig
     * synchronously from inside Inspector::newFrame() / State::inspect(). */
    g_fps_cfg_pending.store(true);
}

void pc_toast(const char *msg, int is_error);

static void set_emulation_speed(int nxt) {
    const int prev = g_speed_mult.exchange(nxt);
    apply_fps_to_rt64();
    if (prev != nxt) {
        g_audio_flush_req.store(true);
        const char *lbl = (nxt == 0) ? "Unlimited (Turbo)"
                        : (nxt == 4) ? "4x Fast"
                        : (nxt == 2) ? "2x Fast"
                        : "1x (Normal)";
        std::fprintf(stderr, "[re2-interactive] speed %d -> %d (%s)\n", prev, nxt, lbl);
        std::fflush(stderr);
        char msg[64];
        std::snprintf(msg, sizeof(msg), "Emulation Speed: %s", lbl);
        pc_toast(msg, 0);
    }
}

static void apply_widescreen_to_rt64(int mode, bool resize_window) {
    if (resize_window) g_wide_resize_pending.store(1);
    g_wide_cfg_pending.store(mode);
}

void config_save_from_settings() {
    pc_config_t *c = pc_config_mut();
    c->volume = g_gain_pct.load();
    c->mute = g_mute.load() ? 1 : 0;
    c->fullscreen = g_fullscreen.load() ? 1 : 0;
    pc_config_save();
}

void pc_toast(const char *msg, int is_error) {
    std::lock_guard<std::mutex> lk(g_toast_mu);
    std::snprintf(g_toast_msg, sizeof(g_toast_msg), "%s", msg ? msg : "");
    g_toast_error = is_error ? 1 : 0;
    g_toast_until_ms = SDL_GetTicks() + 3000ull;
}

double dz_axis(double v, double dz) {
    double a = std::fabs(v);
    if (a <= dz) return 0.0;
    if (a > 1.0) a = 1.0;
    double r = (a - dz) / (1.0 - dz);
    return (v < 0.0) ? -r : r;
}

// Host axes (SDL x right+, y down+) -> N64 wire (x right+, y forward+)
// with octagonal gate clamping.
void stick_map(double hx, double hy, int8_t *xo, int8_t *yo) {
    double X = dz_axis(hx, STICK_DZ) * STICK_CARDINAL;
    double Y = dz_axis(hy, STICK_DZ) * STICK_CARDINAL;
    double mx = std::fabs(X), my = std::fabs(Y);
    double hi = mx > my ? mx : my, lo = mx > my ? my : mx;
    double denom = STICK_DIAGONAL * hi + (STICK_CARDINAL - STICK_DIAGONAL) * lo;
    if (denom > STICK_DIAGONAL * STICK_CARDINAL) {
        double t = (STICK_DIAGONAL * STICK_CARDINAL) / denom;
        X *= t;
        Y *= t;
    }
    auto clamp85 = [](double v) {
        return v > STICK_CARDINAL ? STICK_CARDINAL
               : v < -STICK_CARDINAL ? -STICK_CARDINAL : v;
    };
    *xo = (int8_t)std::lround(clamp85(X));
    *yo = (int8_t)std::lround(-clamp85(Y));
}

bool key_down(const bool *kb, int nk, SDL_Scancode sc) {
    return (int)sc >= 0 && (int)sc < nk && kb[sc];
}

void request_fullscreen(bool on) {
    g_fullscreen.store(on);
    g_fs_pending.store(on ? 1 : 0);
    setenv("RE2_PC_FULLSCREEN", on ? "1" : "0", 1);
    pc_config_mut()->fullscreen = on ? 1 : 0;
    pc_config_save();
    pc_toast(on ? "Fullscreen ON (F11)" : "Windowed mode (F11)", 0);
}

static const char *pc_pad_virtual_name(int code) {
    switch (code) {
    case PC_PAD_LTRIGGER: return "LT";
    case PC_PAD_RTRIGGER: return "RT";
    case PC_PAD_RSTICK_U: return "R-Stick Up";
    case PC_PAD_RSTICK_D: return "R-Stick Down";
    case PC_PAD_RSTICK_L: return "R-Stick Left";
    case PC_PAD_RSTICK_R: return "R-Stick Right";
    default:              return nullptr;
    }
}

static bool pc_pad_input_held(SDL_Gamepad *pad, int code) {
    if (!pad || code < 0) return false;
    if (code < (int)SDL_GAMEPAD_BUTTON_COUNT)
        return SDL_GetGamepadButton(pad, (SDL_GamepadButton)code);
    switch (code) {
    case PC_PAD_LTRIGGER:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > PAD_TRIGGER_THRESHOLD;
    case PC_PAD_RTRIGGER:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > PAD_TRIGGER_THRESHOLD;
    case PC_PAD_RSTICK_U:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTY) < -PAD_RSTICK_THRESHOLD;
    case PC_PAD_RSTICK_D:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTY) > PAD_RSTICK_THRESHOLD;
    case PC_PAD_RSTICK_L:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTX) < -PAD_RSTICK_THRESHOLD;
    case PC_PAD_RSTICK_R:
        return SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_RIGHTX) > PAD_RSTICK_THRESHOLD;
    default:
        return false;
    }
}

void latch_pad_state() {
    uint16_t btn = 0;
    int8_t ksx = 0, ksy = 0;
    {
        int nk = 0;
        const bool *kb = SDL_GetKeyboardState(&nk);
        if (kb) {
            const pc_config_t *cfg = pc_config_get();
            auto kd = [&](int sc) {
                return sc > 0 && sc < nk && kb[sc];
            };
            if (kd(cfg->bind[PC_BIND_A]) || key_down(kb, nk, SDL_SCANCODE_J)) btn |= BIT_A;
            if (kd(cfg->bind[PC_BIND_B]) || key_down(kb, nk, SDL_SCANCODE_K) ||
                key_down(kb, nk, SDL_SCANCODE_LCTRL)) btn |= BIT_B;
            if (kd(cfg->bind[PC_BIND_Z])) btn |= BIT_Z;
            if (kd(cfg->bind[PC_BIND_START]) || key_down(kb, nk, SDL_SCANCODE_RETURN) ||
                key_down(kb, nk, SDL_SCANCODE_I)) btn |= BIT_START;
            if (kd(cfg->bind[PC_BIND_L])) btn |= BIT_L;
            if (kd(cfg->bind[PC_BIND_R]) || key_down(kb, nk, SDL_SCANCODE_RSHIFT)) btn |= BIT_R;
            if (kd(cfg->bind[PC_BIND_DUP])) btn |= BIT_DUP;
            if (kd(cfg->bind[PC_BIND_DDOWN])) btn |= BIT_DDOWN;
            if (kd(cfg->bind[PC_BIND_DLEFT])) btn |= BIT_DLEFT;
            if (kd(cfg->bind[PC_BIND_DRIGHT])) btn |= BIT_DRIGHT;
            if (kd(cfg->bind[PC_BIND_CU])) btn |= BIT_CU;
            if (kd(cfg->bind[PC_BIND_CD])) btn |= BIT_CD;
            if (kd(cfg->bind[PC_BIND_CL])) btn |= BIT_CL;
            if (kd(cfg->bind[PC_BIND_CR])) btn |= BIT_CR;
            int sx = 0, sy = 0;
            if (key_down(kb, nk, SDL_SCANCODE_D) || key_down(kb, nk, SDL_SCANCODE_KP_6)) sx += KBD_MAG;
            if (key_down(kb, nk, SDL_SCANCODE_A) || key_down(kb, nk, SDL_SCANCODE_KP_4)) sx -= KBD_MAG;
            if (key_down(kb, nk, SDL_SCANCODE_W) || key_down(kb, nk, SDL_SCANCODE_KP_8)) sy += KBD_MAG;
            if (key_down(kb, nk, SDL_SCANCODE_S) || key_down(kb, nk, SDL_SCANCODE_KP_2)) sy -= KBD_MAG;
            ksx = (int8_t)std::clamp(sx, -85, 85);
            ksy = (int8_t)std::clamp(sy, -85, 85);
        }
    }
    uint16_t pbtn = 0;
    double phx = 0.0, phy = 0.0;
    const bool have_pad = g_pad != nullptr && g_device_mode.load() == 0;
    if (have_pad) {
        const pc_config_t *cfg = pc_config_get();
        auto pbc = [&](int idx) {
            return pc_pad_input_held(g_pad, cfg->pad_bind[idx]);
        };
        if (pbc(PC_BIND_A)) pbtn |= BIT_A;
        if (pbc(PC_BIND_B) || SDL_GetGamepadButton(g_pad, SDL_GAMEPAD_BUTTON_WEST)) pbtn |= BIT_B;
        if (pbc(PC_BIND_Z)) pbtn |= BIT_Z;
        if (pbc(PC_BIND_START)) pbtn |= BIT_START;
        if (pbc(PC_BIND_L)) pbtn |= BIT_L;
        if (pbc(PC_BIND_R) || SDL_GetGamepadButton(g_pad, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER)) pbtn |= BIT_R;
        if (pbc(PC_BIND_DUP)) pbtn |= BIT_DUP;
        if (pbc(PC_BIND_DDOWN)) pbtn |= BIT_DDOWN;
        if (pbc(PC_BIND_DLEFT)) pbtn |= BIT_DLEFT;
        if (pbc(PC_BIND_DRIGHT)) pbtn |= BIT_DRIGHT;
        if (pbc(PC_BIND_CU)) pbtn |= BIT_CU;
        if (pbc(PC_BIND_CD)) pbtn |= BIT_CD;
        if (pbc(PC_BIND_CL)) pbtn |= BIT_CL;
        if (pbc(PC_BIND_CR)) pbtn |= BIT_CR;
        phx = (double)SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_LEFTX) / PAD_AXIS_SCALE;
        phy = (double)SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_LEFTY) / PAD_AXIS_SCALE;
    }
    int8_t sx = ksx, sy = ksy;
    if (have_pad) {
        int8_t psx = 0, psy = 0;
        stick_map(phx, phy, &psx, &psy);
        if (psx != 0 || psy != 0) {
            sx = psx;
            sy = psy;
        }
    }
    uint16_t nb2 = (uint16_t)(btn | pbtn);
    if (g_ui_capture.load() || g_capture_act.load() >= 0) {
        nb2 = 0;
        sx = 0;
        sy = 0;
    }
    std::lock_guard<std::mutex> lk(g_pad_mu);
    g_snap_btn = nb2;
    g_snap_sx = sx;
    g_snap_sy = sy;
    g_snap_have = 1;
    g_snap_seq++;
}

void open_first_gamepad(bool notify_toast) {
    if (g_pad) return;
    int n = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&n);
    for (int i = 0; ids && i < n; i++) {
        g_pad = SDL_OpenGamepad(ids[i]);
        if (g_pad) {
            const char *nm = SDL_GetGamepadName(g_pad);
            const char *tp = SDL_GetGamepadStringForType(SDL_GetGamepadType(g_pad));
            const char *label = (nm && nm[0]) ? nm : (tp ? tp : "Gamepad");
            {
                std::lock_guard<std::mutex> lk(g_pad_info_mu);
                std::snprintf(g_pad_name, sizeof g_pad_name, "%s", label);
            }
            g_pad_connected.store(true);
            std::fprintf(stderr, "[re2-interactive] gamepad opened: %s (id=%u)\n",
                         label, (unsigned)ids[i]);
            if (notify_toast) {
                char msg[160];
                std::snprintf(msg, sizeof(msg), "Gamepad connected: %s", label);
                pc_toast(msg, 0);
            }
            break;
        }
    }
    if (ids) SDL_free(ids);
}

void reconcile_gamepad() {
    static uint64_t last_ns = 0; // poll thread only
    uint64_t now = SDL_GetTicksNS();
    if (last_ns && now - last_ns < PAD_HOTPLUG_PERIOD_NS) return;
    last_ns = now;
    if (g_pad) {
        SDL_JoystickID my = SDL_GetGamepadID(g_pad);
        int n = 0;
        SDL_JoystickID *ids = SDL_GetGamepads(&n);
        bool present = false;
        for (int i = 0; ids && i < n; i++) {
            if (ids[i] == my) { present = true; break; }
        }
        if (ids) SDL_free(ids);
        if (!present) {
            std::fprintf(stderr, "[re2-interactive] gamepad removed (id=%u); closing\n",
                         (unsigned)my);
            SDL_CloseGamepad(g_pad);
            g_pad = nullptr;
            {
                std::lock_guard<std::mutex> lk(g_pad_info_mu);
                g_pad_name[0] = '\0';
            }
            g_pad_connected.store(false);
            pc_toast("Gamepad disconnected", 0);
        }
    }
    if (!g_pad) open_first_gamepad(true);
}

bool audio_try_open(uint32_t rate_hz) {
    if (rate_hz < 8000u || rate_hz > 96000u) rate_hz = AUDIO_DEFAULT_RATE_HZ;
    SDL_AudioSpec spec{};
    spec.freq = (int)rate_hz;
    spec.format = SDL_AUDIO_S16;
    spec.channels = 2;
    g_stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK,
                                         &spec, nullptr, nullptr);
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

static float ui_s() {
    return g_applied_ui_scale > 0.0f ? g_applied_ui_scale : 1.0f;
}

static float compute_ui_scale_for_win(SDL_Window *win) {
    if (!win) return 1.0f;
    float ds = SDL_GetWindowDisplayScale(win);
    float pd = SDL_GetWindowPixelDensity(win);
    if (ds <= 0.0f) ds = 1.0f;
    if (pd <= 0.0f) pd = 1.0f;
    float s = ds / pd;
    return (s < 0.5f) ? 1.0f : s;
}

void apply_clean_style(float scale) {
    ImGuiStyle &st = ImGui::GetStyle();
    st = ImGuiStyle();
    ImGui::StyleColorsDark();
    st.WindowRounding = 4.0f;
    st.FrameRounding = 3.0f;
    st.PopupRounding = 4.0f;
    st.ScrollbarRounding = 4.0f;
    st.WindowBorderSize = 1.0f;
    st.FramePadding = ImVec2(6.0f, 3.0f);
    st.ItemSpacing = ImVec2(8.0f, 4.0f);
    st.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.11f, 0.12f, 0.15f, 0.98f);
    st.Colors[ImGuiCol_WindowBg] = ImVec4(0.09f, 0.10f, 0.13f, 0.96f);
    st.ScaleAllSizes(scale);
    st.FontSizeBase = 15.0f;
    st.FontScaleDpi = scale;
}

/* RE2 default data directory: matches boot_main.c's resolve_default_sram_path()
 * so SRAM (re2_sram.sav) and save states (<dir>/states/slot_<N>.ck) live together. */
static void re2_default_data_dir(char *buf, unsigned len) {
    buf[0] = '\0';
#ifdef _WIN32
    const char *la = std::getenv("LOCALAPPDATA");
    if (la && la[0]) {
        std::snprintf(buf, len, "%s\\re2", la);
        return;
    }
#else
    const char *xdg = std::getenv("XDG_CONFIG_HOME");
    if (xdg && xdg[0]) {
        std::snprintf(buf, len, "%s/re2", xdg);
        return;
    }
    const char *home = std::getenv("HOME");
    if (home && home[0]) {
        std::snprintf(buf, len, "%s/.config/re2", home);
        return;
    }
#endif
    char exedir[512];
    pc_config_exe_dir(exedir, sizeof(exedir));
    if (exedir[0]) {
        std::snprintf(buf, len, "%s", exedir);
        return;
    }
    pc_persist_default_data_dir(buf, len);
}

void pc_data_dir_resolved(char *buf, unsigned len) {
    const pc_config_t *cfg = pc_config_get();
    if (cfg->eeprom_path[0]) {
        std::snprintf(buf, len, "%s", cfg->eeprom_path);
        char *s = std::strrchr(buf, '/');
#ifdef _WIN32
        char *s2 = std::strrchr(buf, '\\');
        if (s2 && (!s || s2 > s)) s = s2;
#endif
        if (s) *s = '\0';
        if (buf[0]) return;
    }
    re2_default_data_dir(buf, len);
}

static void SDLCALL pc_folder_dialog_cb(void *, const char *const *filelist, int) {
    if (!filelist || !filelist[0]) return;
    std::snprintf(g_storage_edit, sizeof(g_storage_edit), "%s", filelist[0]);
    g_storage_edit_loaded = true;
}

static const SDL_DialogFileFilter kStateDialogFilters[] = {
    { "Save states (*.ck)", "ck" },
    { "All files", "*" },
};

static const char *base_name_of(const char *p) {
    const char *s = p;
    for (const char *q = p; *q; q++)
        if (*q == '/' || *q == '\\') s = q + 1;
    return s;
}

static void append_ck_if_missing(char *buf, size_t cap) {
    const char *b = base_name_of(buf);
    size_t n = std::strlen(b);
    if (n >= 3 && std::strcmp(b + n - 3, ".ck") == 0) return;
    if (std::strlen(buf) + 4 <= cap)
        std::strncat(buf, ".ck", cap - std::strlen(buf) - 1);
}

static void SDLCALL pc_save_state_dialog_cb(void *, const char *const *filelist, int) {
    if (!filelist || !filelist[0] || !filelist[0][0]) return;
    char path[640];
    std::snprintf(path, sizeof(path), "%s", filelist[0]);
    append_ck_if_missing(path, sizeof(path));
    pc_state_request_save(path, -1);
}

static void SDLCALL pc_load_state_dialog_cb(void *, const char *const *filelist, int) {
    if (!filelist || !filelist[0] || !filelist[0][0]) return;
    if (g_paused.load()) g_paused.store(false);
    pc_state_request_load(filelist[0], -1);
}

static SDL_Window *pc_ui_window(void) {
    uint32_t id = pc_gfx_window_id();
    return id ? SDL_GetWindowFromID(id) : nullptr;
}

static void ensure_states_dir_live(char *sdir_out, size_t cap) {
    char dir[512];
    pc_data_dir_resolved(dir, sizeof(dir));
    SDL_CreateDirectory(dir);
    char sdir[600];
    std::snprintf(sdir, sizeof(sdir), "%s/states", dir);
    SDL_CreateDirectory(sdir);
    if (sdir_out && cap) std::snprintf(sdir_out, cap, "%s", sdir);
}

static void open_states_dialog(bool save) {
    SDL_Window *win = pc_ui_window();
    if (!win) {
        pc_toast("No window for file dialog", 1);
        return;
    }
    char def[608];
    ensure_states_dir_live(def, sizeof(def) - 2);
    size_t dn = std::strlen(def);
    if (dn > 0 && def[dn - 1] != '/' && def[dn - 1] != '\\' && dn + 2 < sizeof(def)) {
#ifdef _WIN32
        def[dn] = '\\';
#else
        def[dn] = '/';
#endif
        def[dn + 1] = '\0';
    }
    if (save)
        SDL_ShowSaveFileDialog(pc_save_state_dialog_cb, nullptr, win,
                               kStateDialogFilters, 2, def);
    else
        SDL_ShowOpenFileDialog(pc_load_state_dialog_cb, nullptr, win,
                               kStateDialogFilters, 2, def, false);
}

static bool slot_file_info(int slot, char *path_out, size_t cap,
                           char *when_out, size_t wcap, long long *size_out,
                           uint32_t *vi_out, uint32_t *ram_out,
                           pc_worldsnap_hdr_t *ws_out = nullptr, int *kind_out = nullptr) {
    char dir[512], spath[640];
    pc_data_dir_resolved(dir, sizeof(dir));
    pc_state_slot_path(dir, slot, spath, sizeof(spath));
    if (path_out && cap) std::snprintf(path_out, cap, "%s", spath);
    SDL_PathInfo info{};
    if (!SDL_GetPathInfo(spath, &info)) return false;
    uint32_t svi = 0, sram = 0;
    int kind = pc_state_peek_header(spath, &svi, &sram);
    if (!kind) return false;
    if (kind == 2 && ws_out) pc_worldsnap_peek_header(spath, ws_out);
    if (kind_out) *kind_out = kind;
    if (size_out) *size_out = (long long)info.size;
    if (vi_out) *vi_out = svi;
    if (ram_out) *ram_out = sram;
    if (when_out && wcap) {
        std::time_t t = (std::time_t)SDL_NS_TO_SECONDS(info.modify_time);
        std::tm tmv{};
#ifdef _WIN32
        localtime_s(&tmv, &t);
#else
        localtime_r(&t, &tmv);
#endif
        std::strftime(when_out, wcap, "%Y-%m-%d %H:%M", &tmv);
    }
    return true;
}

static void select_state_slot(int slot, bool show_toast) {
    if (slot < 0) slot = 0;
    if (slot > 9) slot = 9;
    g_state_slot = slot;
    pc_config_mut()->state_slot = slot;
    pc_config_save();
    char dir[512];
    pc_data_dir_resolved(dir, sizeof(dir));
    pc_state_slot_path(dir, slot, g_manual_state_path, sizeof(g_manual_state_path));
    g_manual_state_loaded = true;
    if (show_toast) {
        char mbuf[64];
        std::snprintf(mbuf, sizeof(mbuf), "Active slot: Slot %d", slot);
        pc_toast(mbuf, 0);
    }
}

static void trigger_slot_save(int slot) {
    ensure_states_dir_live(nullptr, 0);
    if (g_paused.load()) g_paused.store(false);
    char dir[512], path[640];
    pc_data_dir_resolved(dir, sizeof(dir));
    pc_state_slot_path(dir, slot, path, sizeof(path));
    pc_state_request_save(path, slot);
}

static void trigger_slot_load(int slot) {
    if (g_paused.load()) g_paused.store(false);
    char dir[512], path[640];
    pc_data_dir_resolved(dir, sizeof(dir));
    pc_state_slot_path(dir, slot, path, sizeof(path));
    pc_state_request_load(path, slot);
}

static void draw_toast(bool is_fs) {
    char msg[192];
    int is_err = 0;
    uint64_t until = 0;
    {
        std::lock_guard<std::mutex> lk(g_toast_mu);
        if (!g_toast_msg[0]) return;
        until = g_toast_until_ms;
        uint64_t now = SDL_GetTicks();
        if (now >= until) {
            g_toast_msg[0] = '\0';
            return;
        }
        std::snprintf(msg, sizeof(msg), "%s", g_toast_msg);
        is_err = g_toast_error;
    }
    uint64_t now = SDL_GetTicks();
    if (now >= until) return;
    const float remain = (float)(until - now) / 3000.0f;
    ImVec4 col = is_err ? ImVec4(0.95f, 0.45f, 0.35f, 1.0f)
                        : ImVec4(0.45f, 0.92f, 0.50f, 1.0f);
    col.w = remain < 0.25f ? remain * 4.0f : 1.0f;
    const float s = ui_s();
    const ImVec2 disp = ImGui::GetIO().DisplaySize;
    const float top_y = is_fs ? (10.0f * s) : (ImGui::GetFrameHeight() + 10.0f * s);
    ImGui::SetNextWindowPos(ImVec2(disp.x - 10.0f * s, top_y), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
    ImGui::SetNextWindowBgAlpha(0.85f * col.w);
    const ImGuiWindowFlags tf = ImGuiWindowFlags_NoInputs |
        ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoDecoration |
        ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("##pc_toast", nullptr, tf))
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
                          "Bound %s (saved)", kPcBindLabels[p_act]);
            g_capture_act.store(-1);
        }
    }
    if (!g_show_controls) return;
    const float s = ui_s();
    ImGui::SetNextWindowSize(ImVec2(580.0f * s, 540.0f * s), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Controls & Gamepad", &g_show_controls, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }
    {
        char pname[128] = "";
        if (g_pad_connected.load()) {
            std::lock_guard<std::mutex> lk(g_pad_info_mu);
            std::snprintf(pname, sizeof(pname), "%s", g_pad_name);
        }
        ImGui::Text("Connected Gamepad: %s",
                    pname[0] ? pname : "None (plug in anytime; Rumble supported)");
    }
    const pc_config_t *cfg = pc_config_get();
    int dev = g_device_mode.load();
    ImGui::TextUnformatted("Active Input Mode:");
    ImGui::SameLine();
    if (ImGui::RadioButton("Gamepad + Keyboard", &dev, 0)) {
        g_device_mode.store(0);
        pc_config_mut()->device_mode = 0;
        pc_config_save();
        std::snprintf(g_controls_status, sizeof(g_controls_status), "Saved");
    }
    ImGui::SameLine();
    if (ImGui::RadioButton("Keyboard Only", &dev, 1)) {
        g_device_mode.store(1);
        pc_config_mut()->device_mode = 1;
        pc_config_save();
        std::snprintf(g_controls_status, sizeof(g_controls_status), "Saved");
    }
    ImGui::Separator();
    const int cap = g_capture_act.load();
    if (cap >= 0 && cap < PC_BIND_COUNT) {
        ImGui::TextColored(ImVec4(1.0f, 0.85f, 0.25f, 1.0f),
                           "Listening for [%s]: press a key, gamepad button, trigger, or right stick (ESC cancels)...",
                           kPcBindLabels[cap]);
    } else {
        ImGui::TextDisabled("Click Rebind on any action to map a key, gamepad button, trigger, or right stick.");
    }
    ImGui::TextDisabled("Combat: Hold R (Aim: E / RShift / Pad RT or RB), then press A or Z (Fire: Space / J / Z / Pad A).");
    if (ImGui::BeginTable("bindings_tbl", 3,
                          ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                          ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("N64 Action", ImGuiTableColumnFlags_WidthFixed, 155.0f * s);
        ImGui::TableSetupColumn("Current Binding", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Map", ImGuiTableColumnFlags_WidthFixed, 88.0f * s);
        ImGui::TableHeadersRow();
        for (int a = 0; a < PC_BIND_COUNT; a++) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(kPcBindLabels[a]);
            ImGui::TableSetColumnIndex(1);
            char desc[160];
            const int sc = cfg->bind[a];
            const char *kn = (sc > 0 && sc < SDL_SCANCODE_COUNT)
                                 ? SDL_GetScancodeName((SDL_Scancode)sc) : nullptr;
            const int pb = cfg->pad_bind[a];
            const char *pn = (pb >= 0 && pb < (int)SDL_GAMEPAD_BUTTON_COUNT)
                                 ? SDL_GetGamepadStringForButton((SDL_GamepadButton)pb)
                                 : pc_pad_virtual_name(pb);
            const char *alt = (a == PC_BIND_A) ? " / J"
                            : (a == PC_BIND_B) ? " / K / LCtrl"
                            : (a == PC_BIND_R) ? " / RShift"
                            : (a == PC_BIND_START) ? " / Enter / I" : "";
            const char *palt = (a == PC_BIND_B) ? " / West"
                             : (a == PC_BIND_R) ? " / RB" : "";
            std::snprintf(desc, sizeof(desc), "%s%s%s%s%s",
                          (kn && kn[0]) ? kn : "-", alt,
                          (pn && pn[0]) ? "  |  Pad: " : "",
                          (pn && pn[0]) ? pn : "",
                          (pn && pn[0]) ? palt : "");
            ImGui::TextUnformatted(desc);
            ImGui::TableSetColumnIndex(2);
            ImGui::PushID(a);
            const bool armed = (cap == a);
            if (ImGui::Button(armed ? "Cancel" : "Rebind", ImVec2(-1.0f, 0.0f))) {
                g_capture_act.store(armed ? -1 : a);
                g_controls_status[0] = '\0';
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::Spacing();
    ImGui::TextDisabled("Analog Stick: Gamepad Left Stick or WASD / Numpad (2/4/6/8)");
    if (ImGui::Button("Reset Defaults")) {
        pc_config_reset_bindings();
        g_capture_act.store(-1);
        pc_config_save();
        std::snprintf(g_controls_status, sizeof(g_controls_status), "Defaults restored + saved");
    }
    ImGui::SameLine();
    if (ImGui::Button("Close")) {
        g_capture_act.store(-1);
        g_show_controls = false;
    }
    if (g_controls_status[0]) {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.55f, 0.90f, 0.55f, 1.0f), "%s", g_controls_status);
    }
    ImGui::End();
}

void draw_storage_window() {
    if (!g_show_storage) return;
    if (!g_storage_edit_loaded) {
        pc_data_dir_resolved(g_storage_edit, sizeof(g_storage_edit));
        g_storage_edit_loaded = true;
    }
    const float s = ui_s();
    ImGui::SetNextWindowSize(ImVec2(560.0f * s, 240.0f * s), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Storage Settings", &g_show_storage, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }
    ImGui::TextUnformatted("Game Data Directory (32 KiB SRAM & Save States):");
    ImGui::SetNextItemWidth(-96.0f * s);
    ImGui::InputText("##data_dir", g_storage_edit, sizeof(g_storage_edit));
    ImGui::SameLine();
    if (ImGui::Button("Browse...")) {
        SDL_Window *win = pc_ui_window();
        if (win) SDL_ShowOpenFolderDialog(pc_folder_dialog_cb, nullptr, win, g_storage_edit, false);
        else pc_toast("No window for folder dialog", 1);
    }
    char sram_path[640], states_path[640];
    std::snprintf(sram_path, sizeof(sram_path), "%s/re2_sram.sav", g_storage_edit);
    std::snprintf(states_path, sizeof(states_path), "%s/states", g_storage_edit);
    struct stat st{};
    const bool sram_exists = stat(sram_path, &st) == 0;
    ImGui::Text("SRAM file: %s", sram_path);
    ImGui::Text("Save states folder: %s", states_path);
    ImGui::Text("Config file: %s", pc_config_path()[0] ? pc_config_path() : "(none)");
    ImGui::TextColored(sram_exists ? ImVec4(0.50f, 0.92f, 0.55f, 1.0f)
                                   : ImVec4(0.85f, 0.78f, 0.45f, 1.0f),
                       "%s", sram_exists ? "SRAM file found on disk" : "Not present yet (created automatically on first typewriter save)");
    ImGui::Spacing();
    if (ImGui::Button("Save")) {
        pc_config_t *mcfg = pc_config_mut();
        mcfg->saves_on = 1;
        std::snprintf(mcfg->eeprom_path, sizeof(mcfg->eeprom_path), "%s", sram_path);
        pc_config_save();
        g_manual_state_loaded = false;
        std::snprintf(g_storage_status, sizeof(g_storage_status),
                      "Saved (SRAM path applies next boot; states folder active now)");
    }
    ImGui::SameLine();
    if (ImGui::Button("Reset Default")) {
        pc_config_mut()->eeprom_path[0] = '\0';
        pc_config_save();
        g_manual_state_loaded = false;
        re2_default_data_dir(g_storage_edit, sizeof(g_storage_edit));
        std::snprintf(g_storage_status, sizeof(g_storage_status), "Defaults restored + saved");
    }
    ImGui::SameLine();
    if (ImGui::Button("Close")) g_show_storage = false;
    if (g_storage_status[0]) {
        ImGui::Spacing();
        ImGui::TextColored(ImVec4(0.55f, 0.90f, 0.55f, 1.0f), "%s", g_storage_status);
    }
    ImGui::End();
}

void draw_states_window() {
    if (!g_show_states) return;
    char dir[512];
    pc_data_dir_resolved(dir, sizeof(dir));
    if (!g_manual_state_loaded) {
        pc_state_slot_path(dir, g_state_slot, g_manual_state_path, sizeof(g_manual_state_path));
        g_manual_state_loaded = true;
    }
    const float s = ui_s();
    ImGui::SetNextWindowSize(ImVec2(620.0f * s, 450.0f * s), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Save States", &g_show_states, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }
    ImGui::Text("States folder: %s/states", dir);
    ImGui::TextDisabled("Cross-build Semantic Save States (works across updates & rebuilds). Hotkeys: F5 save, F7/F9 load, F6 cycle, Ctrl+0-9 select.");
    ImGui::Separator();
    if (ImGui::BeginTable("states_tbl", 4,
                          ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                          ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("Slot", ImGuiTableColumnFlags_WidthFixed, 80.0f * s);
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Size", ImGuiTableColumnFlags_WidthFixed, 82.0f * s);
        ImGui::TableSetupColumn("Actions", ImGuiTableColumnFlags_WidthFixed, 190.0f * s);
        ImGui::TableHeadersRow();
        for (int sl = 0; sl < 10; sl++) {
            char spath[640], when[64] = "";
            long long sz = 0;
            uint32_t svi = 0, sram = 0;
            pc_worldsnap_hdr_t whdr{};
            int kind = 0;
            const bool exists = slot_file_info(sl, spath, sizeof(spath),
                                               when, sizeof(when), &sz, &svi, &sram,
                                               &whdr, &kind);
            ImGui::TableNextRow();
            ImGui::PushID(sl);
            ImGui::TableSetColumnIndex(0);
            char slbl[24];
            std::snprintf(slbl, sizeof(slbl), "Slot %d", sl);
            if (ImGui::RadioButton(slbl, g_state_slot == sl))
                select_state_slot(sl, false);
            ImGui::TableSetColumnIndex(1);
            if (exists) {
                if (kind == 2 && whdr.level_name[0])
                    ImGui::Text("%s  [%s]", when, whdr.level_name);
                else
                    ImGui::Text("%s  (Legacy VM f%u, %u MiB)", when, svi, sram >> 20);
            } else {
                ImGui::TextDisabled("(empty)");
            }
            ImGui::TableSetColumnIndex(2);
            if (exists) {
                if (sz >= 1024LL * 1024LL)
                    ImGui::Text("%.1f MiB", (double)sz / (1024.0 * 1024.0));
                else
                    ImGui::Text("%.1f KiB", (double)sz / 1024.0);
            }
            ImGui::TableSetColumnIndex(3);
            if (ImGui::Button("Save")) {
                select_state_slot(sl, false);
                trigger_slot_save(sl);
            }
            ImGui::SameLine();
            if (!exists) ImGui::BeginDisabled();
            if (ImGui::Button("Load")) {
                select_state_slot(sl, false);
                trigger_slot_load(sl);
            }
            ImGui::SameLine();
            if (ImGui::Button("Delete")) {
                if (exists) (void)SDL_RemovePath(spath);
            }
            if (!exists) ImGui::EndDisabled();
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    ImGui::Spacing();
    ImGui::TextUnformatted("Manual file path:");
    ImGui::SetNextItemWidth(-1.0f);
    ImGui::InputText("##manual_path", g_manual_state_path, sizeof(g_manual_state_path));
    if (ImGui::Button("Save to Path")) {
        if (g_manual_state_path[0]) {
            char path[640];
            std::snprintf(path, sizeof(path), "%s", g_manual_state_path);
            append_ck_if_missing(path, sizeof(path));
            pc_state_request_save(path, -1);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Load from Path")) {
        if (g_manual_state_path[0])
            pc_state_request_load(g_manual_state_path, -1);
    }
    ImGui::SameLine();
    if (ImGui::Button("Browse Save...")) open_states_dialog(true);
    ImGui::SameLine();
    if (ImGui::Button("Browse Load...")) open_states_dialog(false);
    ImGui::SameLine();
    if (ImGui::Button("Close")) g_show_states = false;
    ImGui::End();
}

void draw_about_window() {
    if (!g_show_about) return;
    const float s = ui_s();
    ImGui::SetNextWindowSize(ImVec2(480.0f * s, 260.0f * s), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("About RE2-N64", &g_show_about, ImGuiWindowFlags_NoCollapse)) {
        ImGui::End();
        return;
    }
    ImGui::TextUnformatted("RE2-N64 — Unofficial Native PC Port");
    ImGui::TextWrapped(
        "Unofficial open-source native PC port built from the 100%%-matching N64 "
        "decompilation with RT64 graphics (S2DEX2 + F3DEX2.Rej), 60/120 FPS "
        "interpolation, Hi-Res 640x480 lock, HD UI, MusyX v1.1 + GSM audio, "
        "SDL3 gamepad + rumble, automatic 32 KiB SRAM saves, and deterministic "
        "save states. Bring your own compatible N64 ROM.");
    ImGui::TextDisabled("Not affiliated with or endorsed by Capcom Co., Ltd. or Nintendo Co., Ltd.");
    ImGui::Separator();
    ImGui::TextWrapped("Hotkeys: F5 quick save, F7/F9 quick load, F6 cycle slot, "
                       "Ctrl+0-9 select slot, Ctrl+S/L state files, F8 fast-forward (2x), "
                       "F11 fullscreen, Ctrl+P pause emulator, ESC close/exit.");
    if (ImGui::Button("Close")) g_show_about = false;
    ImGui::End();
}

void draw_frame_overlay() {
    if (!g_imgui_init_applied) {
        g_imgui_init_applied = true;
        ImGuiIO &io_init = ImGui::GetIO();
        /* Prevent ImGui gamepad polling deadlock with SDL joystick lock on Windows */
        io_init.ConfigFlags &= ~ImGuiConfigFlags_NavEnableGamepad;
        io_init.IniFilename = nullptr;
    }

    const float want_scale = g_ui_scale.load(std::memory_order_relaxed);
    if (std::fabs(want_scale - g_applied_ui_scale) > 0.01f) {
        g_applied_ui_scale = (want_scale >= 0.5f) ? want_scale : 1.0f;
        apply_clean_style(g_applied_ui_scale);
    }
    const float s = ui_s();
    ImGuiIO &io = ImGui::GetIO();

    const bool popup_at_start = ImGui::IsPopupOpen(
        nullptr, ImGuiPopupFlags_AnyPopupId | ImGuiPopupFlags_AnyPopupLevel);

    if (ImGui::IsKeyPressed(ImGuiKey_F11, false))
        request_fullscreen(!g_fullscreen.load());

    if (!io.WantTextInput) {
        const int cap_act = g_capture_act.load();
        if (cap_act < 0) {
            if ((io.KeyCtrl && !io.KeyAlt && ImGui::IsKeyPressed(ImGuiKey_P, false)) ||
                ImGui::IsKeyPressed(ImGuiKey_Pause, false)) {
                const bool p = g_paused.load();
                g_paused.store(!p);
                if (!p) g_audio_flush_req.store(true);
                pc_toast(!p ? "Paused" : "Resumed", 0);
            }
            if (ImGui::IsKeyPressed(ImGuiKey_F8, false)) {
                const int cur = g_speed_mult.load();
                const int nxt = (cur != 1) ? 1 : 2;
                set_emulation_speed(nxt);
            }
            if (ImGui::IsKeyPressed(ImGuiKey_F5, false)) {
                trigger_slot_save(g_state_slot);
            }
            if (ImGui::IsKeyPressed(ImGuiKey_F7, false) ||
                ImGui::IsKeyPressed(ImGuiKey_F9, false)) {
                trigger_slot_load(g_state_slot);
            }
            if (ImGui::IsKeyPressed(ImGuiKey_F6, false)) {
                select_state_slot(io.KeyShift ? ((g_state_slot + 9) % 10)
                                              : ((g_state_slot + 1) % 10), true);
            }
            if (io.KeyCtrl && !io.KeyAlt) {
                if (ImGui::IsKeyPressed(ImGuiKey_S, false))
                    open_states_dialog(true);
                else if (ImGui::IsKeyPressed(ImGuiKey_L, false))
                    open_states_dialog(false);
                else {
                    for (int d = 0; d < 10; d++) {
                        if (ImGui::IsKeyPressed((ImGuiKey)(ImGuiKey_0 + d), false)) {
                            select_state_slot(d, true);
                            break;
                        }
                    }
                }
            }
        }
    }

    /* Drain completed save/load state result toast */
    {
        char smsg[256];
        int serr = 0;
        if (pc_state_poll_result(smsg, sizeof(smsg), &serr))
            pc_toast(smsg, serr);
    }

    if (ImGui::IsKeyPressed(ImGuiKey_Escape, false)) {
        if (g_capture_act.load() >= 0) {
            g_capture_act.store(-1);
        } else if (g_show_controls || g_show_about || g_show_storage || g_show_states || g_show_rt64_editor) {
            g_show_controls = false;
            g_show_about = false;
            g_show_storage = false;
            g_show_states = false;
            g_show_rt64_editor = false;
            g_capture_act.store(-1);
        } else if (popup_at_start) {
            /* ImGui closes popup; do not quit */
        } else if (g_fullscreen.load()) {
            request_fullscreen(false);
        } else {
            g_quit.store(true);
        }
    }

    const bool is_fs = g_fullscreen.load();
    float menubar_h = 0.0f;
    float statusbar_h = 0.0f;
    if (!is_fs && ImGui::BeginMainMenuBar()) {
        menubar_h = ImGui::GetWindowHeight();
        if (ImGui::BeginMenu("Game")) {
            if (ImGui::MenuItem("Controls / Gamepad...")) {
                g_show_controls = true;
                g_capture_act.store(-1);
            }
            if (ImGui::MenuItem("Storage...")) {
                g_show_storage = true;
                g_storage_edit_loaded = false;
                g_storage_status[0] = '\0';
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Fullscreen", "F11", g_fullscreen.load()))
                request_fullscreen(!g_fullscreen.load());
            {
                pc_config_t *cfg = pc_config_mut();
                if (ImGui::BeginMenu("Aspect Ratio")) {
                    const int wmode = cfg->widescreen;
                    if (ImGui::MenuItem("Original (4:3)", nullptr, wmode == 0)) {
                        cfg->widescreen = 0;
                        apply_widescreen_to_rt64(0, false);
                        pc_config_save();
                    }
                    if (ImGui::MenuItem("Widescreen 16:9 (Zoom / Crop)", nullptr, wmode == 1)) {
                        const int curW = g_res_w.load();
                        const int curH = g_res_h.load();
                        const bool narrow = (wmode == 0) && (curW > 0 && curH > 0) && (curW * 10 < curH * 15);
                        cfg->widescreen = 1;
                        apply_widescreen_to_rt64(1, narrow);
                        pc_config_save();
                    }
                    if (ImGui::MenuItem("Widescreen 16:9 (Stretch)", nullptr, wmode == 2)) {
                        const int curW = g_res_w.load();
                        const int curH = g_res_h.load();
                        const bool narrow = (wmode == 0) && (curW > 0 && curH > 0) && (curW * 10 < curH * 15);
                        cfg->widescreen = 2;
                        apply_widescreen_to_rt64(2, narrow);
                        pc_config_save();
                    }
                    ImGui::EndMenu();
                }
            }
            if (ImGui::BeginMenu("Framerate (RT64 Interpolation)")) {
                const int maxf = pc_max_fps_cap();
                const unsigned disp_hz = pc_gfx_display_refresh_hz();
                if (ImGui::MenuItem("30 FPS (Original)", nullptr, maxf == 30)) {
                    pc_set_max_fps_cap(30);
                    apply_fps_to_rt64();
                    pc_config_save();
                }
                if (ImGui::MenuItem("60 FPS (Smooth)", nullptr, maxf == 60)) {
                    pc_set_max_fps_cap(60);
                    apply_fps_to_rt64();
                    pc_config_save();
                }
                if (ImGui::MenuItem("90 FPS", nullptr, maxf == 90)) {
                    pc_set_max_fps_cap(90);
                    apply_fps_to_rt64();
                    pc_config_save();
                }
                if (ImGui::MenuItem("120 FPS (Ultra Smooth)", nullptr, maxf == 120)) {
                    pc_set_max_fps_cap(120);
                    apply_fps_to_rt64();
                    pc_config_save();
                }
                if (disp_hz > 0) {
                    ImGui::Separator();
                    ImGui::BeginDisabled();
                    char dlbl[48];
                    std::snprintf(dlbl, sizeof(dlbl), "Display Refresh: %u Hz", disp_hz);
                    ImGui::MenuItem(dlbl);
                    ImGui::EndDisabled();
                }
                ImGui::EndMenu();
            }
            {
                bool hires = pc_hires_lock_enabled() != 0;
                if (ImGui::MenuItem("Lock Hi-Res 640x480 (No Downscale)", nullptr, hires)) {
                    pc_set_hires_lock_enabled(!hires ? 1 : 0);
                    pc_config_save();
                    pc_toast(!hires ? "Hi-Res 640x480 Lock ON (takes effect on next room/cut)"
                                    : "Dynamic Resolution Restored", 0);
                }
                bool hdui = pc_hd_ui_enabled() != 0;
                if (ImGui::MenuItem("HD Smooth Text & 2D UI", nullptr, hdui)) {
                    int next = !hdui ? 1 : 0;
                    pc_set_hd_ui_enabled(next);
                    pc_gfx_apply_filter_config(pc_scaling_filter_mode(), next);
                    pc_config_save();
                    pc_toast(next ? "HD Smooth Text & 2D UI ON" : "Original N64 3-Point UI", 0);
                }
            }
            if (ImGui::BeginMenu("Scaling Filter")) {
                const int curf = pc_scaling_filter_mode();
                if (ImGui::MenuItem("Smooth (Bilinear)", nullptr, curf == 0)) {
                    pc_set_scaling_filter_mode(0);
                    pc_gfx_apply_filter_config(0, pc_hd_ui_enabled());
                    pc_config_save();
                    pc_toast("Scaling Filter: Smooth (Bilinear)", 0);
                }
                if (ImGui::MenuItem("Sharp Pixel (AA)", nullptr, curf == 1)) {
                    pc_set_scaling_filter_mode(1);
                    pc_gfx_apply_filter_config(1, pc_hd_ui_enabled());
                    pc_config_save();
                    pc_toast("Scaling Filter: Sharp Pixel (AA)", 0);
                }
                if (ImGui::MenuItem("Nearest (Raw Pixel)", nullptr, curf == 2)) {
                    pc_set_scaling_filter_mode(2);
                    pc_gfx_apply_filter_config(2, pc_hd_ui_enabled());
                    pc_config_save();
                    pc_toast("Scaling Filter: Nearest (Raw Pixel)", 0);
                }
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Emulation Speed")) {
                const int cur = g_speed_mult.load();
                if (ImGui::MenuItem("1x (Normal)", nullptr, cur == 1)) set_emulation_speed(1);
                if (ImGui::MenuItem("2x Fast", "F8", cur == 2)) set_emulation_speed(2);
                if (ImGui::MenuItem("4x Fast", nullptr, cur == 4)) set_emulation_speed(4);
                if (ImGui::MenuItem("Unlimited (Turbo)", nullptr, cur == 0)) set_emulation_speed(0);
                ImGui::EndMenu();
            }
            {
                const bool paused = g_paused.load();
                if (ImGui::MenuItem("Pause", "Ctrl+P", paused)) {
                    g_paused.store(!paused);
                    if (!paused) g_audio_flush_req.store(true);
                    pc_toast(!paused ? "Paused" : "Resumed", 0);
                }
            }
            ImGui::Separator();
            {
                int gain = g_gain_pct.load();
                ImGui::Text("Volume: %d%%", gain);
                ImGui::SetNextItemWidth(180.0f * s);
                if (ImGui::SliderInt("##vol", &gain, 0, 150, "%d%%")) g_gain_pct.store(gain);
                if (ImGui::IsItemDeactivatedAfterEdit()) config_save_from_settings();
                bool mute = g_mute.load();
                if (ImGui::Checkbox("Mute", &mute)) {
                    g_mute.store(mute);
                    config_save_from_settings();
                }
            }
            {
                pc_config_t *cfg = pc_config_mut();
                bool verb = cfg->verbose != 0;
                if (ImGui::MenuItem("Verbose Logging", nullptr, verb)) {
                    cfg->verbose = verb ? 0 : 1;
                    pc_config_set_verbose(cfg->verbose);
                    pc_config_save();
                }
                if (ImGui::MenuItem("Save Settings")) {
                    config_save_from_settings();
                    pc_toast("Settings saved", 0);
                }
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Show Stats Bar", nullptr, &g_show_stats)) {
                pc_config_mut()->show_stats = g_show_stats ? 1 : 0;
                pc_config_save();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "ESC")) {
                g_quit.store(true);
            }
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("States")) {
            char lbl[64];
            std::snprintf(lbl, sizeof(lbl), "Quick Save (Slot %d)", g_state_slot);
            if (ImGui::MenuItem(lbl, "F5")) trigger_slot_save(g_state_slot);
            std::snprintf(lbl, sizeof(lbl), "Quick Load (Slot %d)", g_state_slot);
            if (ImGui::MenuItem(lbl, "F7/F9")) trigger_slot_load(g_state_slot);
            if (ImGui::BeginMenu("Select Slot")) {
                for (int sl = 0; sl < 10; sl++) {
                    char when[64] = "";
                    const bool have = slot_file_info(sl, nullptr, 0,
                                                     when, sizeof(when), nullptr,
                                                     nullptr, nullptr);
                    char item[128];
                    if (have)
                        std::snprintf(item, sizeof(item), "Slot %d  [%s]", sl, when);
                    else
                        std::snprintf(item, sizeof(item), "Slot %d  (empty)", sl);
                    if (ImGui::MenuItem(item, nullptr, sl == g_state_slot))
                        select_state_slot(sl, true);
                }
                ImGui::EndMenu();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Save State to File...", "Ctrl+S"))
                open_states_dialog(true);
            if (ImGui::MenuItem("Load State from File...", "Ctrl+L"))
                open_states_dialog(false);
            if (ImGui::MenuItem("Manage Slots & Files..."))
                g_show_states = true;
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("About...")) g_show_about = true;
            ImGui::Separator();
            ImGui::MenuItem("RT64 Game Editor", nullptr, &g_show_rt64_editor);
            ImGui::EndMenu();
        }
        {
            float right_off = 0.0f;
            const int spd = g_speed_mult.load();
            if (spd != 1) {
                const char *badge = (spd == 0) ? "[TURBO]" : (spd == 4) ? "[4x]" : "[2x]";
                float bw = ImGui::CalcTextSize(badge).x + 12.0f * s;
                right_off += bw;
                ImGui::SetCursorPosX(ImGui::GetWindowWidth() - right_off);
                ImGui::TextColored(ImVec4(1.0f, 0.72f, 0.20f, 1.0f), "%s", badge);
            }
            if (g_paused.load()) {
                const char *badge = "[PAUSED]";
                float bw = ImGui::CalcTextSize(badge).x + 12.0f * s;
                ImGui::SetCursorPosX(ImGui::GetWindowWidth() - bw - right_off);
                ImGui::TextColored(ImVec4(1.0f, 0.72f, 0.20f, 1.0f), "%s", badge);
            }
        }
        ImGui::EndMainMenuBar();
    }

    draw_controls_window();
    draw_storage_window();
    draw_states_window();
    draw_about_window();
    draw_toast(is_fs);

    if (g_show_stats && !is_fs) {
        float bar_h = ImGui::GetFrameHeight() + 4.0f * s;
        ImVec2 disp = io.DisplaySize;
        if (disp.x > 0 && disp.y > bar_h + 24.0f * s) {
            statusbar_h = bar_h;
            ImGui::SetNextWindowPos(ImVec2(0, disp.y - bar_h), ImGuiCond_Always);
            ImGui::SetNextWindowSize(ImVec2(disp.x, bar_h), ImGuiCond_Always);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.0f * s, 3.0f * s));
            ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
            ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(1, 1));
            const ImGuiWindowFlags sf = ImGuiWindowFlags_NoDecoration |
                ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings |
                ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNav |
                ImGuiWindowFlags_NoInputs |
                ImGuiWindowFlags_NoScrollbar |
                ImGuiWindowFlags_NoScrollWithMouse;
            if (ImGui::Begin("##pcinteractive_status", nullptr, sf)) {
                const int spd = g_speed_mult.load();
                const char *spdlabel = (spd == 0) ? "TURBO" : (spd == 2) ? "2x" : (spd == 4) ? "4x" : "1x";
                if (ImGui::BeginTable("##pc_status_cols", 9,
                                      ImGuiTableFlags_SizingFixedFit |
                                      ImGuiTableFlags_NoSavedSettings)) {
                    ImGui::TableSetupColumn("fps",   ImGuiTableColumnFlags_WidthFixed, 80.0f * s);
                    ImGui::TableSetupColumn("sim",   ImGuiTableColumnFlags_WidthFixed, 72.0f * s);
                    ImGui::TableSetupColumn("vi",    ImGuiTableColumnFlags_WidthFixed, 80.0f * s);
                    ImGui::TableSetupColumn("field", ImGuiTableColumnFlags_WidthFixed, 88.0f * s);
                    ImGui::TableSetupColumn("res",   ImGuiTableColumnFlags_WidthFixed, 90.0f * s);
                    ImGui::TableSetupColumn("speed", ImGuiTableColumnFlags_WidthFixed, 58.0f * s);
                    ImGui::TableSetupColumn("be",    ImGuiTableColumnFlags_WidthFixed, 66.0f * s);
                    ImGui::TableSetupColumn("inp",   ImGuiTableColumnFlags_WidthFixed, 50.0f * s);
                    ImGui::TableSetupColumn("aud",   ImGuiTableColumnFlags_WidthStretch);
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::Text("FPS %5.1f", g_fps_x10.load() / 10.0);
                    ImGui::TableSetColumnIndex(1);
                    ImGui::Text("SIM %4.1f", g_sim_fps_x10.load() / 10.0);
                    ImGui::TableSetColumnIndex(2);
                    ImGui::Text("VI/s %4.1f", g_virate_x10.load() / 10.0);
                    ImGui::TableSetColumnIndex(3);
                    ImGui::Text("f%llu", (unsigned long long)g_vi.load());
                    ImGui::TableSetColumnIndex(4);
                    ImGui::Text("%dx%d", g_res_w.load(), g_res_h.load());
                    ImGui::TableSetColumnIndex(5);
                    ImGui::TextUnformatted(spdlabel);
                    ImGui::TableSetColumnIndex(6);
                    ImGui::TextUnformatted("RT64");
                    ImGui::TableSetColumnIndex(7);
                    ImGui::TextUnformatted(g_pad_connected.load() ? "PAD" : "KBD");
                    ImGui::TableSetColumnIndex(8);
                    ImGui::TextUnformatted(g_audio_on.load() ? "AUDIO" : "no-audio");
                    ImGui::EndTable();
                }
            }
            ImGui::End();
            ImGui::PopStyleVar(3);
        }
    }

    const float fb_scale_y = (io.DisplayFramebufferScale.y > 0.0f) ? io.DisplayFramebufferScale.y : 1.0f;
    g_viewport_inset_top.store(menubar_h * fb_scale_y, std::memory_order_relaxed);
    g_viewport_inset_bottom.store(statusbar_h * fb_scale_y, std::memory_order_relaxed);

    const bool popup_open = ImGui::IsPopupOpen(nullptr, ImGuiPopupFlags_AnyPopupId |
                                                       ImGuiPopupFlags_AnyPopupLevel);
    const float mb_h = ImGui::GetFrameHeightWithSpacing();
    const bool hover_menubar = !is_fs &&
                               io.MousePos.x >= 0.0f &&
                               io.MousePos.x <= io.DisplaySize.x &&
                               io.MousePos.y >= 0.0f && io.MousePos.y < mb_h;
    const bool any_dlg = g_show_controls || g_show_about || g_show_storage ||
                         g_show_states || g_show_rt64_editor;
    const bool cap = popup_open || hover_menubar || any_dlg || io.WantTextInput;
    g_ui_capture.store(cap);
    g_last_overlay_ns.store(SDL_GetTicksNS());
    g_overlay_frames.fetch_add(1u, std::memory_order_relaxed);
}

} // namespace

extern "C" {

void pc_interactive_draw_overlay(void) {
    if (!g_armed.load()) return;
    draw_frame_overlay();
}

int pc_interactive_show_rt64_editor(void) {
    return g_show_rt64_editor ? 1 : 0;
}

void pc_interactive_viewport_insets(float *top_px, float *bottom_px) {
    if (top_px) *top_px = g_viewport_inset_top.load(std::memory_order_relaxed);
    if (bottom_px) *bottom_px = g_viewport_inset_bottom.load(std::memory_order_relaxed);
}

int pc_interactive_armed(void)              { return g_armed.load() ? 1 : 0; }
int pc_interactive_paused(void)             { return g_paused.load() ? 1 : 0; }
int pc_interactive_fullscreen(void)         { return g_fullscreen.load() ? 1 : 0; }
int pc_interactive_ui_capture(void)         { return g_ui_capture.load() ? 1 : 0; }
unsigned pc_interactive_overlay_frames(void){ return g_overlay_frames.load(std::memory_order_relaxed); }
int pc_interactive_speed(void)              { return g_speed_mult.load(); }

int pc_interactive_has_gamepad(int channel) {
    return (channel == 0 && g_pad_connected.load()) ? 1 : 0;
}

void pc_interactive_set_rumble(int channel, int on) {
    if (channel != 0 || !g_pad_connected.load()) return;
    g_rumble_req.store(on ? 1 : 0, std::memory_order_relaxed);
}

int pc_interactive_pop_state_action(int *out_slot) {
    (void)out_slot;
    return 0; /* Save/load actions now go directly through pc_state_request_{save,load} */
}

void pc_interactive_notify_state_result(int is_load, int slot, int ok, const char *detail) {
    char msg[192];
    if (detail && detail[0]) {
        std::snprintf(msg, sizeof(msg), "%s", detail);
    } else {
        std::snprintf(msg, sizeof(msg), "%s Slot %d: %s",
                      is_load ? "Loaded" : "Saved", slot, ok ? "OK" : "FAILED");
    }
    pc_toast(msg, !ok);
}

int pc_interactive_init(void) {
    if (g_armed.load()) return 1;
    pc_config_init_once();

    const char *env_aud = std::getenv("RE2_AUDIO");
    const bool audio_wanted = !(env_aud && env_aud[0] == '0');
    const char *env_quit = std::getenv("RE2_QUIT_AFTER_VI");
    if (env_quit && env_quit[0])
        g_quit_after_vi.store((uint64_t)std::strtoull(env_quit, nullptr, 10));

    if (!SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD |
                           (audio_wanted ? SDL_INIT_AUDIO : 0))) {
        std::fprintf(stderr, "[re2-interactive] SDL_InitSubSystem failed: %s\n", SDL_GetError());
        return 0;
    }
#ifdef _WIN32
    {
        float ds = SDL_GetDisplayContentScale(SDL_GetPrimaryDisplay());
        if (ds >= 0.5f) g_ui_scale.store(ds, std::memory_order_relaxed);
    }
#endif
    open_first_gamepad(false);
    {
        const pc_config_t *cfg = pc_config_get();
        const char *g = std::getenv("RE2_AUDIO_GAIN");
        int v = g ? std::atoi(g) : cfg->volume;
        g_gain_pct.store(v < 0 ? 0 : v > 150 ? 150 : v);
        const char *mu = std::getenv("RE2_AUDIO_MUTE");
        if (mu ? (mu[0] == '1') : (cfg->mute != 0)) g_mute.store(true);
        g_show_stats = cfg->show_stats != 0;
        g_device_mode.store(cfg->device_mode ? 1 : 0);
        g_state_slot = (cfg->state_slot < 0) ? 0 : (cfg->state_slot > 9) ? 9 : cfg->state_slot;
        const char *fs = std::getenv("RE2_PC_FULLSCREEN");
        const bool want_fs = fs ? (fs[0] == '1') : (cfg->fullscreen != 0);
        if (want_fs) {
            g_fullscreen.store(true);
            g_fs_pending.store(1);
        }
        const char *sp = std::getenv("RE2_SPEED");
        if (sp && sp[0]) {
            int sm = std::atoi(sp);
            if (sm == 0 || sm == 1 || sm == 2 || sm == 4)
                g_speed_mult.store(sm);
        }
    }
    g_audio_on.store(audio_wanted);
    g_armed.store(true);
    std::fprintf(stderr, "[re2-interactive] SDL3 single-window interactive layer armed "
                         "(audio=%d, gain=%d%%, gamepad=%s, fs=%d)\n",
                 audio_wanted ? 1 : 0, g_gain_pct.load(),
                 g_pad_connected.load() ? g_pad_name : "none",
                 g_fullscreen.load() ? 1 : 0);
    return 1;
}

int pc_interactive_poll(uint64_t vi_fields, uint32_t gfx_submits) {
    if (!g_armed.load()) return 0;
    g_vi.store(vi_fields, std::memory_order_relaxed);
    g_submits.store(gfx_submits, std::memory_order_relaxed);

    uint64_t qvi = g_quit_after_vi.load();
    if (qvi > 0 && vi_fields >= qvi) {
        g_quit.store(true);
        return 1;
    }

    /* Drain the SDL3 event queue on every poll (RT64's event filter runs inside
     * SDL_PumpEvents before events enter the queue, so draining prevents SDL3's
     * 65k queue from filling up while keeping window resize/move/close synced). */
    {
        SDL_Event ev{};
        uint32_t wid = pc_gfx_window_id();
        static uint32_t s_scale_wid = 0;
        if (wid && wid != s_scale_wid) {
            if (SDL_Window *w = SDL_GetWindowFromID(wid)) {
                g_ui_scale.store(compute_ui_scale_for_win(w), std::memory_order_relaxed);
                s_scale_wid = wid;
            }
        }
        if (!g_win_applied_initial && wid != 0) {
            g_win_applied_initial = true;
            const pc_config_t *cfg = pc_config_get();
            if (cfg->width >= 320 && cfg->height >= 240)
                pc_gfx_set_window_size(cfg->width, cfg->height);
            if ((cfg->has_pos & 3) == 3)
                pc_gfx_set_window_pos(cfg->pos_x, cfg->pos_y);
        }
        bool q = false;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_EVENT_QUIT) {
                q = true;
            } else if (wid && ev.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
                       (uint32_t)ev.window.windowID == wid) {
                if (!g_fullscreen.load() && g_fs_pending.load() < 0) {
                    if (SDL_Window *w = SDL_GetWindowFromID(wid)) {
                        const SDL_WindowFlags wf = SDL_GetWindowFlags(w);
                        if ((wf & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MINIMIZED | SDL_WINDOW_MAXIMIZED)) == 0) {
                            int wx = 0, wy = 0;
                            if (SDL_GetWindowPosition(w, &wx, &wy) &&
                                wx > -16000 && wy > -16000 && wx < 32000 && wy < 32000) {
                                pc_config_t *mc = pc_config_mut();
                                if (mc->has_pos != 3 || mc->pos_x != wx || mc->pos_y != wy) {
                                    mc->pos_x = wx;
                                    mc->pos_y = wy;
                                    mc->has_pos = 3;
                                    g_win_size_dirty = true;
                                }
                            }
                        }
                    }
                }
                q = true;
            } else if (wid && (ev.type == SDL_EVENT_WINDOW_RESIZED ||
                               ev.type == SDL_EVENT_WINDOW_MOVED) &&
                       (uint32_t)ev.window.windowID == wid) {
                if (!g_fullscreen.load() && g_fs_pending.load() < 0) {
                    if (SDL_Window *w = SDL_GetWindowFromID(wid)) {
                        const SDL_WindowFlags wf = SDL_GetWindowFlags(w);
                        if ((wf & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MINIMIZED | SDL_WINDOW_MAXIMIZED)) == 0) {
                            pc_config_t *mc = pc_config_mut();
                            bool changed = false;
                            if (ev.type == SDL_EVENT_WINDOW_RESIZED) {
                                int ww = 0, wh = 0;
                                SDL_GetWindowSize(w, &ww, &wh);
                                if (ww >= 320 && ww <= 7680 && wh >= 240 && wh <= 4320) {
                                    if (mc->width != ww || mc->height != wh) {
                                        mc->width = ww;
                                        mc->height = wh;
                                        changed = true;
                                    }
                                }
                            }
                            int wx = 0, wy = 0;
                            if (SDL_GetWindowPosition(w, &wx, &wy) &&
                                wx > -16000 && wy > -16000 && wx < 32000 && wy < 32000) {
                                if (mc->has_pos != 3 || mc->pos_x != wx || mc->pos_y != wy) {
                                    mc->pos_x = wx;
                                    mc->pos_y = wy;
                                    mc->has_pos = 3;
                                    changed = true;
                                }
                            }
                            if (changed) {
                                g_win_size_dirty = true;
                                g_win_size_dirty_ms = SDL_GetTicks();
                            }
                        }
                    }
                }
            } else if (wid && (ev.type == SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED ||
                               ev.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) &&
                       (uint32_t)ev.window.windowID == wid) {
                if (SDL_Window *w = SDL_GetWindowFromID(wid)) {
                    g_ui_scale.store(compute_ui_scale_for_win(w), std::memory_order_relaxed);
                }
            } else if (wid && ev.type == SDL_EVENT_WINDOW_ENTER_FULLSCREEN &&
                       (uint32_t)ev.window.windowID == wid && g_fs_pending.load() < 0) {
                g_fullscreen.store(true);
            } else if (wid && ev.type == SDL_EVENT_WINDOW_LEAVE_FULLSCREEN &&
                       (uint32_t)ev.window.windowID == wid && g_fs_pending.load() < 0) {
                g_fullscreen.store(false);
            }
        }
        if (q) g_quit.store(true);
        if (g_win_size_dirty && (SDL_GetTicks() - g_win_size_dirty_ms) >= 400u) {
            g_win_size_dirty = false;
            pc_config_save();
        }
    }

    reconcile_gamepad();

    /* Apply pending Rumble Pak motor command on poll thread */
    {
        int rreq = g_rumble_req.exchange(-1);
        if (rreq >= 0 && g_pad) {
            if (rreq > 0)
                SDL_RumbleGamepad(g_pad, 0xC000u, 0xE000u, 2000u);
            else
                SDL_RumbleGamepad(g_pad, 0u, 0u, 0u);
        }
    }

    /* Apply deferred fullscreen / FPS / widescreen updates safely on poll thread */
    {
        int pend = g_fs_pending.load();
        if (pend >= 0 && pc_gfx_window_id() != 0) {
            g_fs_pending.store(-1);
            pc_gfx_set_fullscreen(pend);
        }
        if (g_fps_cfg_pending.exchange(false)) {
            const int mult = g_speed_mult.load();
            const int maxf = (mult == 1) ? pc_max_fps_cap() : 30;
            pc_gfx_apply_fps_config(30, maxf);
        }
        {
            const int wmode = g_wide_cfg_pending.exchange(-1);
            if (wmode >= 0) {
                if (g_wide_resize_pending.exchange(0) != 0 && !g_fullscreen.load()) {
                    pc_gfx_set_window_size(1280, 720);
                    pc_config_t *mc = pc_config_mut();
                    mc->width = 1280;
                    mc->height = 720;
                    g_win_size_dirty = false;
                    pc_config_save();
                }
                pc_gfx_apply_widescreen_config(wmode);
            }
        }
    }

    /* Stale-overlay watchdog: thaw pad capture if overlay stops framing >2s */
    if (g_ui_capture.load()) {
        uint64_t last = g_last_overlay_ns.load();
        if (last && SDL_GetTicksNS() - last > OVERLAY_STALE_TIMEOUT_NS) {
            g_ui_capture.store(false);
        }
    }

    /* Edge-detected Controls rebind capture scan */
    {
        static bool s_prev_key[512] = {};
        static bool s_prev_padbtn[32] = {};
        static bool s_prev_vpad[6] = {};
        const int cap_act = g_capture_act.load();
        int nk = 0;
        const bool *kb = SDL_GetKeyboardState(&nk);
        int found_key = -1;
        if (kb && nk > 0) {
            const int lim = nk < 512 ? nk : 512;
            for (int sc = 0; sc < lim; sc++) {
                if (sc != SDL_SCANCODE_ESCAPE && kb[sc] && !s_prev_key[sc]) {
                    found_key = sc;
                    break;
                }
            }
            for (int sc = 0; sc < lim; sc++) s_prev_key[sc] = kb[sc];
        }
        int found_pad = -1;
        if (g_pad) {
            for (int b = 0; b < (int)SDL_GAMEPAD_BUTTON_COUNT && b < 32; b++) {
                const bool dn = SDL_GetGamepadButton(g_pad, (SDL_GamepadButton)b);
                if (dn && !s_prev_padbtn[b]) {
                    found_pad = b;
                    break;
                }
            }
            for (int b = 0; b < (int)SDL_GAMEPAD_BUTTON_COUNT && b < 32; b++)
                s_prev_padbtn[b] = SDL_GetGamepadButton(g_pad, (SDL_GamepadButton)b);

            const bool vnow[6] = {
                SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER) > PAD_CAPTURE_TRIGGER_TH,
                SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER) > PAD_CAPTURE_TRIGGER_TH,
                SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_RIGHTY) < -PAD_CAPTURE_RSTICK_TH,
                SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_RIGHTY) > PAD_CAPTURE_RSTICK_TH,
                SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_RIGHTX) < -PAD_CAPTURE_RSTICK_TH,
                SDL_GetGamepadAxis(g_pad, SDL_GAMEPAD_AXIS_RIGHTX) > PAD_CAPTURE_RSTICK_TH,
            };
            static const int vcodes[6] = {
                PC_PAD_LTRIGGER, PC_PAD_RTRIGGER,
                PC_PAD_RSTICK_U, PC_PAD_RSTICK_D,
                PC_PAD_RSTICK_L, PC_PAD_RSTICK_R,
            };
            if (found_pad < 0) {
                for (int v = 0; v < 6; v++) {
                    if (vnow[v] && !s_prev_vpad[v]) {
                        found_pad = vcodes[v];
                        break;
                    }
                }
            }
            for (int v = 0; v < 6; v++) s_prev_vpad[v] = vnow[v];
        }
        if (cap_act >= 0 && cap_act < PC_BIND_COUNT &&
            (found_key >= 0 || found_pad >= 0)) {
            g_cap_pending_key.store(found_key);
            g_cap_pending_pad.store(found_pad);
            g_cap_pending_act.store(cap_act);
        }

        /* Status-bar FPS/SIM/VI/s sampling (~2 Hz) + window size */
        static uint64_t s_rate_ns = 0;
        static uint64_t s_rate_vi = 0, s_rate_sub = 0, s_rate_pres = 0;
        const uint64_t now_ns = SDL_GetTicksNS();
        const uint64_t pres_now = pc_gfx_presented_count();
        if (vi_fields < s_rate_vi || gfx_submits < s_rate_sub || pres_now < s_rate_pres) {
            s_rate_ns = now_ns;
            s_rate_vi = vi_fields;
            s_rate_sub = gfx_submits;
            s_rate_pres = pres_now;
        } else if (s_rate_ns && now_ns - s_rate_ns >= RATE_SAMPLE_PERIOD_NS) {
            const double dt = (double)(now_ns - s_rate_ns) / NS_PER_SEC_F;
            if (dt > 0) {
                const int sim_x10 = (int)(10.0 * (double)(gfx_submits - s_rate_sub) / dt);
                const uint64_t dpres = pres_now - s_rate_pres;
                g_virate_x10.store((int)(10.0 * (double)(vi_fields - s_rate_vi) / dt));
                g_sim_fps_x10.store(sim_x10);
                g_fps_x10.store(dpres > 0 ? (int)(10.0 * (double)dpres / dt) : sim_x10);
            }
            s_rate_ns = now_ns;
            s_rate_vi = vi_fields;
            s_rate_sub = gfx_submits;
            s_rate_pres = pres_now;
        } else if (!s_rate_ns) {
            s_rate_ns = now_ns;
            s_rate_vi = vi_fields;
            s_rate_sub = gfx_submits;
            s_rate_pres = pres_now;
        }
        if (SDL_Window *win = pc_ui_window()) {
            int ww = 0, wh = 0;
            SDL_GetWindowSize(win, &ww, &wh);
            if (ww > 0 && wh > 0) {
                g_res_w.store(ww);
                g_res_h.store(wh);
            }
        }
    }

    latch_pad_state();
    return g_quit.load() ? 1 : 0;
}

void pc_interactive_pad_state(uint16_t *btn, int8_t *sx, int8_t *sy, int *have) {
    std::lock_guard<std::mutex> lk(g_pad_mu);
    *btn = g_snap_btn;
    *sx = g_snap_sx;
    *sy = g_snap_sy;
    *have = g_snap_have;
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
    g_bytes += nb;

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
        stage[2 * i]     = (int16_t)std::clamp(l, AUDIO_SAMPLE_CLAMP_MIN, AUDIO_SAMPLE_CLAMP_MAX);
        stage[2 * i + 1] = (int16_t)std::clamp(r, AUDIO_SAMPLE_CLAMP_MIN, AUDIO_SAMPLE_CLAMP_MAX);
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
    if (g_win_size_dirty) {
        g_win_size_dirty = false;
        pc_config_save();
    }
    g_audio_on.store(false);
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
    std::fprintf(stderr, "[re2-interactive] shutdown overlay_frames=%u latch_seq=%llu "
                         "audio_feeds=%llu drop=%llu underruns=%llu\n",
                 g_overlay_frames.load(), g_snap_seq, g_feeds, g_qdrop, g_underruns);
}

} // extern "C"
