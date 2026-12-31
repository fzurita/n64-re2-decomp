// pc_gfx_rt64.cpp — Resident Evil 2 N64 RT64 graphics backend (PC_PORT_RT64=ON).
//
// Executes RE2's stock Nintendo S2DEX2 2.06 + F3DEX2.Rej 2.06 RSP/RDP display
// lists natively via RT64 (fzurita/rt64 f5-pc-port). Switches GBI dynamically
// whenever OSTask (ucode, ucode_data) changes between S2DEX2 (0x0001b740 /
// 0x000bb680) and F3DEX2.Rej (0x0001f7c0 / 0x000bc630), and updates RT64 on
// VI swaps so CPU/custom-RSP FMV frames (ovl02 yuv2rgb/fb_blend) present too!
#include "pc_gfx.h"
#include "pc_guestmem.h"
#include "pc_config.h"

#include <atomic>
#include <climits>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <mutex>
#include <vector>

#include <SDL3/SDL.h>

#include "hle/rt64_application.h"

#ifdef _WIN32
static inline int setenv(const char *name_, const char *value_, int overwrite_)
{
    char buf_[1024];
    if (!name_ || !value_) return -1;
    if (!overwrite_ && std::getenv(name_)) return 0;
    size_t ln_ = std::strlen(name_), lv_ = std::strlen(value_);
    if (ln_ + lv_ + 2u > sizeof buf_) return -1;
    memcpy(buf_, name_, ln_);
    buf_[ln_] = '=';
    memcpy(buf_ + ln_ + 1u, value_, lv_ + 1u);
    return _putenv(buf_);
}
#endif

namespace {
constexpr uint32_t KSEG0_BASE              = 0x80000000u;
constexpr uint32_t KSEG_PHYS_MASK          = 0x1FFFFFFFu;
constexpr uint32_t RDRAM_ADDR_MASK         = 0x00FFFFFFu;
constexpr uint32_t RDRAM_8MB_LIMIT         = 0x00800000u;

#ifdef _WIN32
static inline int re2_setenv(const char *k, const char *v, int overwrite)
{
    if (!overwrite && std::getenv(k) != nullptr) return 0;
    char buf[512];
    std::snprintf(buf, sizeof(buf), "%s=%s", k, v);
    return _putenv(buf);
}
#define setenv re2_setenv
#endif

constexpr uint32_t SP_DMEM_VA              = 0xA4000000u;
constexpr uint32_t SP_IMEM_VA              = 0xA4001000u;
constexpr uint32_t SP_DMEM_OSTASK_VA       = 0xA4000FC0u;

constexpr uint32_t DPC_START_REG_VA        = 0xA4100000u;
constexpr uint32_t DPC_END_REG_VA          = 0xA4100004u;
constexpr uint32_t DPC_CURRENT_REG_VA      = 0xA4100008u;
constexpr uint32_t DPC_STATUS_REG_VA       = 0xA410000Cu;
constexpr uint32_t DPC_CLOCK_REG_VA        = 0xA4100010u;
constexpr uint32_t DPC_BUFBUSY_REG_VA      = 0xA4100014u;
constexpr uint32_t DPC_PIPEBUSY_REG_VA     = 0xA4100018u;
constexpr uint32_t DPC_TMEM_REG_VA         = 0xA410001Cu;
constexpr uint32_t MI_INTR_REG_VA          = 0xA430000Cu;
constexpr uint32_t VI_STATUS_REG_VA        = 0xA4400000u;
constexpr uint32_t VI_ORIGIN_REG_VA        = 0xA4400004u;
constexpr uint32_t VI_WIDTH_REG_VA         = 0xA4400008u;
constexpr uint32_t VI_INTR_REG_VA          = 0xA440000Cu;
constexpr uint32_t VI_V_CURRENT_REG_VA     = 0xA4400010u;
constexpr uint32_t VI_TIMING_REG_VA        = 0xA4400014u;
constexpr uint32_t VI_V_SYNC_REG_VA        = 0xA4400018u;
constexpr uint32_t VI_H_SYNC_REG_VA        = 0xA440001Cu;
constexpr uint32_t VI_LEAP_REG_VA          = 0xA4400020u;
constexpr uint32_t VI_H_START_REG_VA       = 0xA4400024u;
constexpr uint32_t VI_V_START_REG_VA       = 0xA4400028u;
constexpr uint32_t VI_V_BURST_REG_VA       = 0xA440002Cu;
constexpr uint32_t VI_X_SCALE_REG_VA       = 0xA4400030u;
constexpr uint32_t VI_Y_SCALE_REG_VA       = 0xA4400034u;

constexpr uint32_t VI_STATUS_TYPE_MASK     = 0x00000003u;
constexpr uint32_t VI_STATUS_TYPE_16BPP    = 0x00000002u;
constexpr uint32_t VI_WIDTH_MASK           = 0x00000FFFu;
constexpr uint32_t SCREEN_FADE_MODE_VA     = 0x800E9182u; /* g_screen_fade_ctrl.fade_mode */
constexpr uint16_t NTSC_FIELD_HZ           = 60u;
constexpr uint16_t MIN_LOGICAL_HZ          = 12u;

constexpr uint32_t PNG_CRC32_POLY          = 0xEDB88320u;
constexpr uint32_t PNG_CRC32_INIT          = 0xFFFFFFFFu;
constexpr uint32_t PNG_ADLER32_MOD         = 65521u;
constexpr unsigned PNG_ZLIB_MAX_BLOCK      = 65535u;
constexpr uint32_t COLOR_HASH_KNUTH_MULT   = 2654435761u;

std::unique_ptr<RT64::Application> g_app;
std::recursive_mutex g_gfx_mu;
std::atomic<bool> g_gfx_closing{false};
std::atomic<uint16_t> g_game_refresh_hz{30u};
std::atomic<int> g_widescreen_mode{0};
std::atomic<float> g_widescreen_aspect_scale{1.0f};
std::atomic<float> g_rt64_aspect_scale{1.0f};

unsigned g_submitted = 0;
unsigned g_dl_walked = 0;
uint32_t g_last_ucode_text = 0;
uint32_t g_last_ucode_data = 0;

#ifdef PC_PORT_RT64_OFFLINE
struct ViModeTuple { uint32_t origin, width, status, hreg, vreg; };
ViModeTuple g_vi_seen[16];
unsigned g_vi_seen_n = 0;
uint32_t g_vi_last_mode_w = 0, g_vi_last_mode_s = 0, g_vi_last_mode_h = 0, g_vi_last_mode_v = 0;

void maybe_sync_offline_vi()
{
    if (!g_app) return;
    uint32_t origin = *(const volatile uint32_t *)pc_guest_ptr(VI_ORIGIN_REG_VA) & RDRAM_ADDR_MASK;
    uint32_t width  = *(const volatile uint32_t *)pc_guest_ptr(VI_WIDTH_REG_VA) & VI_WIDTH_MASK;
    uint32_t status = *(const volatile uint32_t *)pc_guest_ptr(VI_STATUS_REG_VA);
    uint32_t hreg   = *(const volatile uint32_t *)pc_guest_ptr(VI_H_START_REG_VA);
    uint32_t vreg   = *(const volatile uint32_t *)pc_guest_ptr(VI_V_START_REG_VA);
    if ((status & VI_STATUS_TYPE_MASK) < VI_STATUS_TYPE_16BPP || width == 0)
        return;
    bool mode_changed = (width != g_vi_last_mode_w || status != g_vi_last_mode_s ||
                         hreg != g_vi_last_mode_h || vreg != g_vi_last_mode_v);
    bool origin_new = true;
    for (unsigned i = 0; i < g_vi_seen_n; i++) {
        if (g_vi_seen[i].origin == origin && g_vi_seen[i].width == width &&
            g_vi_seen[i].status == status && g_vi_seen[i].hreg == hreg &&
            g_vi_seen[i].vreg == vreg) {
            origin_new = false;
            break;
        }
    }
    if (mode_changed || origin_new) {
        if (mode_changed) {
            g_vi_last_mode_w = width;
            g_vi_last_mode_s = status;
            g_vi_last_mode_h = hreg;
            g_vi_last_mode_v = vreg;
            g_vi_seen_n = 0;
        }
        if (g_vi_seen_n < 16)
            g_vi_seen[g_vi_seen_n++] = {origin, width, status, hreg, vreg};
        g_app->updateScreen();
    }
}
#endif

static uint8_t *mirror_phys_base()
{
    return static_cast<uint8_t *>(pc_guest_ptr(KSEG0_BASE));
}

/* RE2 switches between S2DEX2 (0x0001b740/0x000bb680) and F3DEX2.Rej
 * (0x0001f7c0/0x000bc630) on every GFX task (and mid-DL via G_LOAD_UCODE).
 * Always match the live OSTask header at SP DMEM+0xFC0! */
bool ensure_gbi_for_current_task()
{
    if (!g_app || !g_app->interpreter)
        return false;
    const uint8_t *dmem = static_cast<const uint8_t *>(pc_guest_cptr(SP_DMEM_OSTASK_VA));
    uint32_t ucode_text = 0, ucode_data = 0;
    memcpy(&ucode_text, dmem + 16, 4);
    memcpy(&ucode_data, dmem + 24, 4);
    ucode_text &= KSEG_PHYS_MASK;
    ucode_data &= KSEG_PHYS_MASK;
    if (ucode_text == 0)
        return g_app->interpreter->hleGBI != nullptr;

    /* Always reload GBI when ucode changes OR when hleGBI is unset.
     * Note: Task 0 starts in S2DEX2 and switches mid-DL to F3DEX2 via G_LOAD_UCODE,
     * so even if two consecutive tasks both start in S2DEX2, hleGBI might still
     * point to F3DEX2 from the end of the previous DL! Therefore always call
     * loadUCodeGBI(ucode_text, ucode_data, true) — RT64 caches the GBI by hash! */
    static int s_verbose = -1;
    static unsigned s_log = 0;
    if (s_verbose < 0) s_verbose = (std::getenv("RE2_VERBOSE") != nullptr);
    g_app->interpreter->loadUCodeGBI(ucode_text, ucode_data, true);
    if (g_app->interpreter->hleGBI != nullptr) {
        if (ucode_text != g_last_ucode_text || ucode_data != g_last_ucode_data) {
            g_last_ucode_text = ucode_text;
            g_last_ucode_data = ucode_data;
            if (s_verbose && ++s_log <= 12) {
                std::fprintf(stderr, "[pc_gfx] GBI selected: text=0x%08x data=0x%08x -> ucode=%u\n",
                             ucode_text, ucode_data, (unsigned)g_app->interpreter->hleGBI->ucode);
            }
        }
        return true;
    }
    if (++s_log <= 12) {
        std::fprintf(stderr, "[pc_gfx] WARN: loadUCodeGBI miss text=0x%08x data=0x%08x\n",
                     ucode_text, ucode_data);
    }
    return false;
}

/* Self-contained PNG writer (zero collision with guest zlib 1.0.4 symbols!) */
static uint32_t pc_png_adler32(uint32_t adler, const uint8_t *buf, size_t len)
{
    uint32_t a = adler & 0xFFFFu, b = (adler >> 16) & 0xFFFFu;
    for (size_t i = 0; i < len; i++) {
        a = (a + buf[i]) % PNG_ADLER32_MOD;
        b = (b + a) % PNG_ADLER32_MOD;
    }
    return (b << 16) | a;
}
static uint32_t pc_png_crc32(uint32_t crc, const unsigned char *buf, size_t len)
{
    static uint32_t tab[256];
    static bool init = false;
    if (!init) {
        for (uint32_t n = 0; n < 256; n++) {
            uint32_t c = n;
            for (int k = 0; k < 8; k++)
                c = (c & 1) ? (PNG_CRC32_POLY ^ (c >> 1)) : (c >> 1);
            tab[n] = c;
        }
        init = true;
    }
    uint32_t c = crc ^ PNG_CRC32_INIT;
    for (size_t i = 0; i < len; i++)
        c = tab[(c ^ buf[i]) & 0xFFu] ^ (c >> 8);
    return c ^ PNG_CRC32_INIT;
}
static bool write_png(const char *path, const uint8_t *rgb, int w, int h)
{
    FILE *f = fopen(path, "wb");
    if (!f) return false;
    auto put32 = [&](uint32_t v) {
        uint8_t b[4] = {(uint8_t)(v >> 24), (uint8_t)(v >> 16), (uint8_t)(v >> 8), (uint8_t)v};
        fwrite(b, 1, 4, f);
    };
    auto chunk = [&](const char *type, const uint8_t *data, size_t len) {
        put32((uint32_t)len);
        fwrite(type, 1, 4, f);
        if (len > 0 && data) fwrite(data, 1, len, f);
        uint32_t crc = pc_png_crc32(0u, (const unsigned char *)type, 4);
        if (len > 0 && data) crc = pc_png_crc32(crc, data, len);
        put32(crc);
    };
    static const uint8_t sig[8] = {137, 80, 78, 71, 13, 10, 26, 10};
    fwrite(sig, 1, 8, f);
    uint8_t ihdr[13] = {
        (uint8_t)(w >> 24), (uint8_t)(w >> 16), (uint8_t)(w >> 8), (uint8_t)w,
        (uint8_t)(h >> 24), (uint8_t)(h >> 16), (uint8_t)(h >> 8), (uint8_t)h,
        8, 2, 0, 0, 0
    };
    chunk("IHDR", ihdr, 13);
    std::vector<uint8_t> raw((size_t)(w * 3 + 1) * h);
    for (int y = 0; y < h; y++) {
        raw[(size_t)y * (w * 3 + 1)] = 0;
        memcpy(&raw[(size_t)y * (w * 3 + 1) + 1], rgb + (size_t)y * w * 3, (size_t)w * 3);
    }
    size_t bound = raw.size() + (raw.size() / PNG_ZLIB_MAX_BLOCK + 1u) * 5u + 6u;
    std::vector<uint8_t> comp(bound);
    uint8_t *o = comp.data();
    *o++ = 0x78u;
    *o++ = 0x01u;
    size_t left = raw.size();
    const uint8_t *s = raw.data();
    do {
        unsigned blk = left > PNG_ZLIB_MAX_BLOCK ? PNG_ZLIB_MAX_BLOCK : (unsigned)left;
        *o++ = (blk == left) ? 1u : 0u;
        *o++ = (uint8_t)(blk & 0xFFu);
        *o++ = (uint8_t)((blk >> 8) & 0xFFu);
        unsigned nlen = (~blk) & 0xFFFFu;
        *o++ = (uint8_t)(nlen & 0xFFu);
        *o++ = (uint8_t)((nlen >> 8) & 0xFFu);
        memcpy(o, s, blk);
        o += blk;
        s += blk;
        left -= blk;
    } while (left > 0);
    uint32_t ad = pc_png_adler32(1, raw.data(), raw.size());
    *o++ = (uint8_t)(ad >> 24);
    *o++ = (uint8_t)(ad >> 16);
    *o++ = (uint8_t)(ad >> 8);
    *o++ = (uint8_t)ad;
    chunk("IDAT", comp.data(), (size_t)(o - comp.data()));
    chunk("IEND", nullptr, 0);
    fclose(f);
    return true;
}
} // namespace

int pc_gfx_init(void)
{
    /* RE2 draws pre-rendered room BGs & Z-buffers via S2DEX2 at w=512 into the
     * back framebuffer and then switches G_SETCIMG to w=436 (or w=320) for 3D
     * and 2D overlays. Allow RT64 RDRAM writeback on all non-zero framebuffers
     * so w=512 BG strips transfer cleanly into the w=436 color/depth targets! */
    setenv("IJIM_FBWRITE_MODE", "all", 0);
    /* Allow direct-RDRAM FMV VI modes (264x120 32bpp at 0x63e000/0x76a000) to
     * upload pixels even though they overlap prior 436x383 16bpp GPU buffers. */
    setenv("IJIM_FBLC_KEEP_STALE_RAM", "1", 0);
#ifdef PC_PORT_RT64_OFFLINE
    setenv("SDL_VIDEODRIVER", "offscreen", 1);
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "offscreen");
    std::fprintf(stderr, "[pc_gfx-offline] forced SDL_VIDEODRIVER=offscreen\n");
#endif
    RT64::Application::Core core{};
    core.RDRAM = mirror_phys_base();
    core.DMEM  = static_cast<uint8_t *>(pc_guest_ptr(SP_DMEM_VA));
    core.IMEM  = static_cast<uint8_t *>(pc_guest_ptr(SP_IMEM_VA));
    core.MI_INTR_REG          = static_cast<uint32_t *>(pc_guest_ptr(MI_INTR_REG_VA));
    core.DPC_START_REG        = static_cast<uint32_t *>(pc_guest_ptr(DPC_START_REG_VA));
    core.DPC_END_REG          = static_cast<uint32_t *>(pc_guest_ptr(DPC_END_REG_VA));
    core.DPC_CURRENT_REG      = static_cast<uint32_t *>(pc_guest_ptr(DPC_CURRENT_REG_VA));
    core.DPC_STATUS_REG       = static_cast<uint32_t *>(pc_guest_ptr(DPC_STATUS_REG_VA));
    core.DPC_CLOCK_REG        = static_cast<uint32_t *>(pc_guest_ptr(DPC_CLOCK_REG_VA));
    core.DPC_BUFBUSY_REG      = static_cast<uint32_t *>(pc_guest_ptr(DPC_BUFBUSY_REG_VA));
    core.DPC_PIPEBUSY_REG     = static_cast<uint32_t *>(pc_guest_ptr(DPC_PIPEBUSY_REG_VA));
    core.DPC_TMEM_REG         = static_cast<uint32_t *>(pc_guest_ptr(DPC_TMEM_REG_VA));
    core.VI_STATUS_REG        = static_cast<uint32_t *>(pc_guest_ptr(VI_STATUS_REG_VA));
    core.VI_ORIGIN_REG        = static_cast<uint32_t *>(pc_guest_ptr(VI_ORIGIN_REG_VA));
    core.VI_WIDTH_REG         = static_cast<uint32_t *>(pc_guest_ptr(VI_WIDTH_REG_VA));
    core.VI_INTR_REG          = static_cast<uint32_t *>(pc_guest_ptr(VI_INTR_REG_VA));
    core.VI_V_CURRENT_LINE_REG= static_cast<uint32_t *>(pc_guest_ptr(VI_V_CURRENT_REG_VA));
    core.VI_TIMING_REG        = static_cast<uint32_t *>(pc_guest_ptr(VI_TIMING_REG_VA));
    core.VI_V_SYNC_REG        = static_cast<uint32_t *>(pc_guest_ptr(VI_V_SYNC_REG_VA));
    core.VI_H_SYNC_REG        = static_cast<uint32_t *>(pc_guest_ptr(VI_H_SYNC_REG_VA));
    core.VI_LEAP_REG          = static_cast<uint32_t *>(pc_guest_ptr(VI_LEAP_REG_VA));
    core.VI_H_START_REG       = static_cast<uint32_t *>(pc_guest_ptr(VI_H_START_REG_VA));
    core.VI_V_START_REG       = static_cast<uint32_t *>(pc_guest_ptr(VI_V_START_REG_VA));
    core.VI_V_BURST_REG       = static_cast<uint32_t *>(pc_guest_ptr(VI_V_BURST_REG_VA));
    core.VI_X_SCALE_REG       = static_cast<uint32_t *>(pc_guest_ptr(VI_X_SCALE_REG_VA));
    core.VI_Y_SCALE_REG       = static_cast<uint32_t *>(pc_guest_ptr(VI_Y_SCALE_REG_VA));
    static void (*const noop_check_interrupts)() = []() {};
    core.checkInterrupts = noop_check_interrupts;

    RT64::ApplicationConfiguration appConfig{};
    appConfig.appId = "re2_pc_port";
    /* RE2's FMV player (ovl02) decodes 32-bpp YUV frames directly into RDRAM
     * reusing the same framebuffer addresses previously held by 16-bpp title/
     * game buffers; keep scratch-RAM uploads enabled so FMV buffers aren't
     * suppressed as stale IJIM geometry. */
    setenv("IJIM_FBLC_KEEP_STALE_RAM", "1", 0);
#ifdef PC_PORT_RT64_OFFLINE
    appConfig.developerMode = false;
    appConfig.offlineMode = true;
#else
    appConfig.developerMode = true;
#endif
    g_app = std::make_unique<RT64::Application>(core, appConfig);
    /* Use 16-bit/channel internal render targets to eliminate 5-bit banding on fades/lighting. */
    g_app->userConfig.internalColorFormat = RT64::UserConfiguration::InternalColorFormat::High;
#if defined(_WIN32) && defined(__MINGW32__)
    {
        const char *api_env = std::getenv("RE2_RT64_API");
        if (!api_env || std::strcmp(api_env, "d3d12") != 0) {
            g_app->appConfig.useConfigurationFile = false;
            g_app->userConfig.graphicsAPI = RT64::UserConfiguration::GraphicsAPI::Vulkan;
        }
    }
#endif
    auto res = g_app->setup(0);
    if (res != RT64::Application::SetupResult::Success) {
        std::fprintf(stderr, "[pc_gfx] RT64 setup FAILED (result %d)\n", static_cast<int>(res));
        g_app.reset();
        return -1;
    }
    std::fprintf(stderr, "[pc_gfx] RT64 backend initialised (S2DEX2 + F3DEX2.Rej)\n");
    if (g_app->appWindow && g_app->appWindow->sdlWindow) {
        SDL_SetWindowTitle(g_app->appWindow->sdlWindow, "RE2-N64 — Unofficial PC Port");
    }
#ifdef PC_PORT_RT64_OFFLINE
    g_app->userConfig.idleWorkActive = false;
    pc_gfx_apply_filter_config(pc_scaling_filter_mode(), pc_hd_ui_enabled());
    g_vi_seen_n = 0;
    g_vi_last_mode_w = g_vi_last_mode_s = g_vi_last_mode_h = g_vi_last_mode_v = 0;
#else
    pc_gfx_apply_fps_config(pc_config_get()->physics_fps, pc_config_get()->max_fps);
    pc_gfx_apply_widescreen_config(pc_config_get()->widescreen);
    pc_gfx_apply_filter_config(pc_scaling_filter_mode(), pc_hd_ui_enabled());
    g_app->processDeveloperShortcut(RT64::Application::DeveloperShortcut::Inspector);
#endif
    return 0;
}

void pc_gfx_submit_dl(uint32_t dram_phys, size_t dram_len)
{
    if (g_gfx_closing.load()) return;
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app) return;

    g_submitted++;
    if (!ensure_gbi_for_current_task())
        return;

    g_dl_walked++;
    uint32_t start_off = dram_phys & KSEG_PHYS_MASK;
    uint32_t end_off   = (dram_len > 0) ? (start_off + (uint32_t)dram_len) : 0u;
    if (std::getenv("RE2_DIAG") && (g_dl_walked == 12 || g_dl_walked == 13 || g_dl_walked == 600 || g_dl_walked == 601)) {
        auto dump_dl = [&](const char *tag, uint32_t phys, int max_n) {
            const uint32_t *dl = reinterpret_cast<const uint32_t *>(mirror_phys_base() + (phys & KSEG_PHYS_MASK));
            std::fprintf(stderr, "[DIAG] %s phys=0x%08x\n", tag, phys & KSEG_PHYS_MASK);
            for (int i = 0; i < max_n; i++) {
                uint32_t w0 = dl[i * 2], w1 = dl[i * 2 + 1];
                std::fprintf(stderr, "  [%02d] %08x %08x\n", i, w0, w1);
                if ((w0 >> 24) == 0xDFu || (w0 == 0 && w1 == 0)) break;
            }
        };
        std::fprintf(stderr, "[DIAG] DL #%u phys=0x%08x len=0x%zx ucode=%u VI(stat=0x%x orig=0x%x w=%u hst=0x%x vst=0x%x xsc=0x%x ysc=0x%x)\n",
                     g_dl_walked, start_off, dram_len, (unsigned)g_app->interpreter->hleGBI->ucode,
                     *(const volatile uint32_t *)pc_guest_ptr(VI_STATUS_REG_VA),
                     *(const volatile uint32_t *)pc_guest_ptr(VI_ORIGIN_REG_VA),
                     *(const volatile uint32_t *)pc_guest_ptr(VI_WIDTH_REG_VA),
                     *(const volatile uint32_t *)pc_guest_ptr(VI_H_START_REG_VA),
                     *(const volatile uint32_t *)pc_guest_ptr(VI_V_START_REG_VA),
                     *(const volatile uint32_t *)pc_guest_ptr(VI_X_SCALE_REG_VA),
                     *(const volatile uint32_t *)pc_guest_ptr(VI_Y_SCALE_REG_VA));
        dump_dl("ROOT", start_off, 32);
        const uint32_t *dl = reinterpret_cast<const uint32_t *>(mirror_phys_base() + start_off);
        for (int i = 0; i < 32; i++) {
            uint32_t w0 = dl[i * 2], w1 = dl[i * 2 + 1];
            if ((w0 >> 24) == 0xDEu && w1 != 0) {
                dump_dl("SUB", w1, 24);
                const uint32_t *sdl = reinterpret_cast<const uint32_t *>(mirror_phys_base() + (w1 & KSEG_PHYS_MASK));
                for (int j = 0; j < 24; j++) {
                    uint32_t sw0 = sdl[j * 2], sw1 = sdl[j * 2 + 1];
                    if ((sw0 >> 24) == 0xDEu && sw1 != 0) dump_dl("SUB2", sw1, 48);
                    if ((sw0 >> 24) == 0xDFu || (sw0 == 0 && sw1 == 0)) break;
                }
            }
            if ((w0 >> 24) == 0xDFu || (w0 == 0 && w1 == 0)) break;
        }
        /* Dump g_gfx_bg_color_sprite (0x800c4eb8) */
        const uint16_t *bg = reinterpret_cast<const uint16_t *>(pc_guest_cptr(0x800c4eb8u));
        std::fprintf(stderr, "[DIAG] bg_sprite: imgX=%u imgW=%u frmX=%d frmW=%u imgY=%u imgH=%u frmY=%d frmH=%u ptr=0x%08x load=0x%x fmt=%u siz=%u\n",
                     bg[0], bg[1], (int16_t)bg[2], bg[3], bg[4], bg[5], (int16_t)bg[6], bg[7],
                     *(const uint32_t *)(bg + 8), bg[10], ((const uint8_t *)bg)[22], ((const uint8_t *)bg)[23]);
    }
#ifdef PC_PORT_RT64_OFFLINE
    maybe_sync_offline_vi();
#else
    {
        /* Report RE2's live logical refresh rate from g_screen_fade_ctrl.fade_mode:
         * 0/1 = 60 Hz (Boot Intro, Title, Prologue, Menus), 2 = 30 Hz (3D Gameplay),
         * 5 = 12 Hz (Super Tyrant slow-mo). Using a static 30 Hz here causes RT64 to
         * double-present 60 Hz screens at 120 FPS and throttle them back down to 30 VI/s. */
        const uint8_t fade_mode = *static_cast<const volatile uint8_t *>(pc_guest_cptr(SCREEN_FADE_MODE_VA));
        uint16_t live_hz = (fade_mode >= 2u) ? static_cast<uint16_t>(NTSC_FIELD_HZ / fade_mode) : NTSC_FIELD_HZ;
        if (live_hz < MIN_LOGICAL_HZ) live_hz = MIN_LOGICAL_HZ;
        if (g_app->state)
            g_app->state->setRefreshRate(live_hz);
    }
#endif
    g_app->processDisplayLists(mirror_phys_base(), start_off, end_off, true);
}

void pc_gfx_on_vi_swap(void)
{
    if (g_gfx_closing.load()) return;
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app) return;

#ifdef PC_PORT_RT64_OFFLINE
    maybe_sync_offline_vi();
#else
    const char *ep = std::getenv("RE2_RT64_PRESENT");
    if (!ep || ep[0] != '0') {
        g_app->updateScreen();
    }
#endif
}

unsigned pc_gfx_submitted_count(void) { return g_submitted; }

int pc_gfx_capture_png(const char *prefix, unsigned seq)
{
    if (g_gfx_closing.load() || !g_app || !prefix)
        return -1;
#ifdef PC_PORT_RT64_OFFLINE
    uint64_t before = 0;
    {
        std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
        if (g_gfx_closing.load() || !g_app) return -1;
        before = g_app->offlineCaptureSeq();
        g_app->requestOfflineCapture();
        g_app->updateScreen();
    }
    std::vector<uint8_t> bgra;
    uint32_t w = 0, h = 0;
    if (!g_app->waitOfflineCapture(before, bgra, w, h, 15000)) {
        std::fprintf(stderr, "[pc_gfx-offline] capture seq=%u TIMEOUT (before=%llu)\n",
                     seq, (unsigned long long)before);
        return -1;
    }
    if (bgra.size() != (size_t)w * h * 4) return -1;

    std::vector<uint8_t> rgb((size_t)w * h * 3);
    struct ColorSlot { uint32_t key, count, gen; };
    static std::vector<ColorSlot> color_tab;
    static uint32_t color_gen = 0;
    if (color_tab.empty()) color_tab.resize(1u << 18);
    if (++color_gen == 0) { std::memset(color_tab.data(), 0, color_tab.size() * sizeof(ColorSlot)); color_gen = 1; }
    size_t mask = color_tab.size() - 1;
    size_t distinct = 0;
    uint32_t dominant = 0, dominant_count = 0;
    const size_t npix = (size_t)w * h;
    for (size_t i = 0; i < npix; i++) {
        uint8_t b = bgra[i * 4 + 0], g = bgra[i * 4 + 1], r = bgra[i * 4 + 2];
        rgb[i * 3 + 0] = r; rgb[i * 3 + 1] = g; rgb[i * 3 + 2] = b;
        uint32_t key = ((uint32_t)r << 16) | ((uint32_t)g << 8) | b;
        if (distinct * 2 >= color_tab.size()) {
            std::vector<ColorSlot> grown(color_tab.size() * 2);
            size_t gmask = grown.size() - 1;
            for (const auto &s : color_tab) {
                if (s.gen != color_gen) continue;
                size_t idx = ((size_t)s.key * COLOR_HASH_KNUTH_MULT) & gmask;
                while (grown[idx].gen == color_gen) idx = (idx + 1) & gmask;
                grown[idx] = s;
            }
            color_tab.swap(grown);
            mask = gmask;
        }
        size_t idx = ((size_t)key * COLOR_HASH_KNUTH_MULT) & mask;
        while (color_tab[idx].gen == color_gen && color_tab[idx].key != key) idx = (idx + 1) & mask;
        if (color_tab[idx].gen != color_gen) {
            color_tab[idx] = {key, 1, color_gen};
            distinct++;
            if (1 > dominant_count) { dominant_count = 1; dominant = key; }
        } else {
            uint32_t c = ++color_tab[idx].count;
            if (c > dominant_count) { dominant_count = c; dominant = key; }
        }
    }
    char path[1024];
    snprintf(path, sizeof(path), "%s_%03u.png", prefix, seq);
    bool ok = write_png(path, rgb.data(), (int)w, (int)h);
    std::fprintf(stderr,
                 "[pc_gfx-offline] capture seq=%u %s %ux%u -> %s distinct=%zu dom=0x%06x(%.1f%%) "
                 "sub=%u walk=%u VI(orig=0x%08x w=%u stat=0x%x hst=0x%x vst=0x%x xsc=0x%x ysc=0x%x)\n",
                 seq, ok ? "OK" : "FAIL", w, h, path, distinct, dominant,
                 100.0 * (double)dominant_count / ((double)w * h),
                 g_submitted, g_dl_walked,
                 *(const volatile uint32_t *)pc_guest_ptr(VI_ORIGIN_REG_VA),
                 *(const volatile uint32_t *)pc_guest_ptr(VI_WIDTH_REG_VA),
                 *(const volatile uint32_t *)pc_guest_ptr(VI_STATUS_REG_VA),
                 *(const volatile uint32_t *)pc_guest_ptr(VI_H_START_REG_VA),
                 *(const volatile uint32_t *)pc_guest_ptr(VI_V_START_REG_VA),
                 *(const volatile uint32_t *)pc_guest_ptr(VI_X_SCALE_REG_VA),
                 *(const volatile uint32_t *)pc_guest_ptr(VI_Y_SCALE_REG_VA));
    if (std::getenv("RE2_DIAG")) {
        uint32_t orig = *(const volatile uint32_t *)pc_guest_ptr(VI_ORIGIN_REG_VA) & RDRAM_ADDR_MASK;
        const uint32_t *fbw = reinterpret_cast<const uint32_t *>(mirror_phys_base() + orig);
        uint32_t nz = 0;
        for (uint32_t k = 0; k < 16384; k++) if (fbw[k] != 0 && fbw[k] != 0x000000FFu) nz++;
        std::fprintf(stderr, "[DIAG] RDRAM@VI_ORIG(0x%08x) nz=%u/16384 sample=%08x %08x %08x %08x\n",
                     orig, nz, fbw[0], fbw[100], fbw[1000], fbw[5000]);
    }
    return ok ? 0 : -1;
#else
    (void)prefix; (void)seq;
    return -1;
#endif
}

void pc_gfx_shutdown(void)
{
    g_gfx_closing.store(true);
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_app) {
        g_app->end();
        g_app.reset();
    }
}

int pc_gfx_set_fullscreen(int on)
{
    SDL_Window *win = nullptr;
    {
        std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
        if (g_gfx_closing.load() || !g_app || !g_app->appWindow) return -1;
        win = g_app->appWindow->sdlWindow;
    }
    if (!win) return -1;
    if (on) SDL_SetWindowFullscreenMode(win, nullptr);
    bool ok = SDL_SetWindowFullscreen(win, on != 0);
    return ok ? 0 : -1;
}

uint32_t pc_gfx_window_id(void)
{
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app || !g_app->appWindow || !g_app->appWindow->sdlWindow)
        return 0;
    return (uint32_t)SDL_GetWindowID(g_app->appWindow->sdlWindow);
}

int pc_gfx_set_window_size(int w, int h)
{
    if (w <= 0 || h <= 0) return -1;
    SDL_Window *win = nullptr;
    {
        std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
        if (g_gfx_closing.load() || !g_app || !g_app->appWindow) return -1;
        win = g_app->appWindow->sdlWindow;
    }
    if (!win) return -1;
    return SDL_SetWindowSize(win, w, h) ? 0 : -1;
}

int pc_gfx_set_window_pos(int x, int y)
{
#ifdef PC_PORT_RT64_OFFLINE
    (void)x; (void)y;
    return 0;
#else
    if (x <= -16000 || y <= -16000 || x >= 32000 || y >= 32000) return -1;
    SDL_Window *win = nullptr;
    {
        std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
        if (g_gfx_closing.load() || !g_app || !g_app->appWindow) return -1;
        win = g_app->appWindow->sdlWindow;
    }
    if (!win) return -1;
    return SDL_SetWindowPosition(win, x, y) ? 0 : -1;
#endif
}

int pc_gfx_readback_fb_to_rdram(uint32_t fb_front_addr, uint32_t fb_back_addr, uint16_t w, uint16_t h)
{
    if (g_gfx_closing.load() || !fb_front_addr || w == 0 || h == 0) return 0;
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app) return 0;
    const uint32_t fp = fb_front_addr & KSEG_PHYS_MASK;
    const uint32_t bp = fb_back_addr ? (fb_back_addr & KSEG_PHYS_MASK) : 0u;
    if (fp >= RDRAM_8MB_LIMIT || (uint64_t)fp + (uint64_t)w * h * 2u > RDRAM_8MB_LIMIT) return 0;
    uint16_t *dst = static_cast<uint16_t *>(pc_guest_ptr(fb_front_addr));
    return g_app->readbackFramebufferToRDRAM(fp, bp, w, h, dst) ? 1 : 0;
}

void pc_gfx_set_game_refresh_rate(unsigned hz)
{
#ifndef PC_PORT_RT64_OFFLINE
    if (hz == 0) return;
    g_game_refresh_hz.store((uint16_t)hz, std::memory_order_relaxed);
    if (g_gfx_closing.load()) return;
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app || !g_app->state) return;
    g_app->state->setRefreshRate((uint16_t)hz);
#else
    (void)hz;
#endif
}

void pc_gfx_apply_fps_config(int physics_fps, int max_fps)
{
#ifndef PC_PORT_RT64_OFFLINE
    if (g_gfx_closing.load()) return;
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app) return;
    if (physics_fps <= 30) physics_fps = 30; else physics_fps = 60;
    if (max_fps < 30) max_fps = 30;
    if (max_fps > 120) max_fps = 120;
    if (max_fps <= physics_fps) {
        g_app->userConfig.refreshRate = RT64::UserConfiguration::RefreshRate::Original;
        g_app->userConfig.refreshRateTarget = max_fps;
    } else {
        g_app->userConfig.refreshRate = RT64::UserConfiguration::RefreshRate::Manual;
        g_app->userConfig.refreshRateTarget = max_fps;
    }
    g_app->updateUserConfig(false);
    pc_gfx_set_game_refresh_rate((unsigned)physics_fps);
    std::fprintf(stderr, "[pc_gfx] fps config: physics=%d max_fps=%d mode=%s target=%d\n",
                 physics_fps, max_fps,
                 (g_app->userConfig.refreshRate == RT64::UserConfiguration::RefreshRate::Manual) ? "Manual" : "Original",
                 g_app->userConfig.refreshRateTarget);
    std::fflush(stderr);
#else
    (void)physics_fps; (void)max_fps;
#endif
}

static int g_applied_aspect_mode = -1;

static void apply_effective_aspect_locked(int mode)
{
    /* RE2 renders pre-rendered 4:3 room backgrounds + matching 4:3 Z-buffers
     * via S2DEX2, so internal RT64 3D geometry MUST stay at Original (4:3)
     * or 3D actors/props spill outside the room art into the sidebars.
     * Mode 0 = Original (4:3)       -> Fit (pillarbox/letterbox)
     * Mode 1 = Widescreen (Zoom)    -> Zoom/Crop (fill width, keep aspect)
     * Mode 2 = Widescreen (Stretch) -> Stretch (fill window, no crop) */
    if (mode == g_applied_aspect_mode) return;
    g_applied_aspect_mode = mode;
    g_app->userConfig.aspectRatio = RT64::UserConfiguration::AspectRatio::Original;
    g_app->userConfig.extAspectRatio = RT64::UserConfiguration::AspectRatio::Original;
    g_app->updateUserConfig(true);
    g_app->enhancementConfig.presentation.presentFit = mode;
    g_app->updateEnhancementConfig();
}

void pc_gfx_apply_widescreen_config(int mode)
{
    if (mode < 0) mode = 0;
    if (mode > 2) mode = 2;
    g_widescreen_mode.store(mode, std::memory_order_relaxed);
    if (g_gfx_closing.load()) return;
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app) return;
    g_applied_aspect_mode = -1;
    apply_effective_aspect_locked(mode);
}

void pc_gfx_apply_filter_config(int filter_mode, int hd_ui)
{
    if (filter_mode < 0) filter_mode = 0;
    if (filter_mode > 2) filter_mode = 2;
    if (g_gfx_closing.load()) return;
    std::lock_guard<std::recursive_mutex> lk(g_gfx_mu);
    if (g_gfx_closing.load() || !g_app) return;
    switch (filter_mode) {
    case 1:
        g_app->userConfig.filtering = RT64::UserConfiguration::Filtering::AntiAliasedPixelScaling;
        break;
    case 2:
        g_app->userConfig.filtering = RT64::UserConfiguration::Filtering::Nearest;
        break;
    case 0:
    default:
        g_app->userConfig.filtering = RT64::UserConfiguration::Filtering::Linear;
        break;
    }
    /* True 4-tap bilinear removes N64 3-point triangle artifacts when HD 2D UI is enabled. */
    g_app->userConfig.threePointFiltering = (hd_ui == 0);
    g_app->userConfig.upscale2D = hd_ui
        ? RT64::UserConfiguration::Upscale2D::All
        : RT64::UserConfiguration::Upscale2D::ScaledOnly;
    g_app->updateUserConfig(false);
}

void pc_gfx_set_prerendered_room_hint(int in_room)
{
    (void)in_room;
}

int pc_widescreen_enabled(void) { return g_widescreen_mode.load(std::memory_order_relaxed) != 0 ? 1 : 0; }
float pc_widescreen_aspect_scale(void) { return g_widescreen_aspect_scale.load(std::memory_order_relaxed); }
float pc_widescreen_rt64_aspect_scale(void) { return g_rt64_aspect_scale.load(std::memory_order_relaxed); }
uint64_t pc_gfx_presented_count(void) { return (!g_gfx_closing.load() && g_app) ? g_app->presentedFrameCount() : 0ull; }
unsigned pc_gfx_display_refresh_hz(void) { return (!g_gfx_closing.load() && g_app) ? g_app->detectedRefreshRate() : 0u; }

void pc_gfx_tag_matrix(uint32_t phys, uint32_t matrix_id) { (void)phys; (void)matrix_id; }
uint32_t pc_gfx_set_camera_segment(uint32_t cam_id, const float *v, const float *p) { (void)cam_id; (void)v; (void)p; return 0; }
void pc_gfx_tag_matrix_split(uint32_t phys, uint32_t id, uint32_t cs, const float *m, int w) { (void)phys; (void)id; (void)cs; (void)m; (void)w; }
void pc_gfx_tag_texrect_mode(uint32_t dl_phys, int mode) { (void)dl_phys; (void)mode; }
void pc_gfx_tag_texrect_stretch(uint32_t dl_phys, int stretch) { (void)dl_phys; (void)stretch; }
void pc_gfx_reset_sideband(void) {}

#if defined(__GNUC__) || defined(__clang__)
extern "C" __attribute__((weak)) void pc_interactive_draw_overlay(void) {}
extern "C" __attribute__((weak)) int pc_interactive_show_rt64_editor(void) { return 0; }
extern "C" __attribute__((weak)) void pc_interactive_viewport_insets(float *top_px, float *bottom_px) {
    if (top_px) *top_px = 0.0f;
    if (bottom_px) *bottom_px = 0.0f;
}
#elif !defined(PC_PORT_INTERACTIVE)
extern "C" void pc_interactive_draw_overlay(void) {}
extern "C" int pc_interactive_show_rt64_editor(void) { return 0; }
extern "C" void pc_interactive_viewport_insets(float *top_px, float *bottom_px) {
    if (top_px) *top_px = 0.0f;
    if (bottom_px) *bottom_px = 0.0f;
}
#endif
