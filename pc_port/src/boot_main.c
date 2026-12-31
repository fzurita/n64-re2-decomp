/* boot_main.c — Resident Evil 2 N64 native matched-source PC port harness.
 *
 * Brings up Resident Evil 2 (USA, Rev A) natively on host x86_64:
 *   1. Guards Linux 6.10+ brk ASLR (pc_guestmem_ensure_low_brk);
 *   2. Reserves & backs the 32-bit guest VA mirror (pc_guestmem_init);
 *   3. Loads the user-supplied 64 MiB retail .z64 ROM into host memory;
 *   4. Inflates & loads boot, ovl01, and all 34 overlays with typed endian
 *      conversion, per-overlay non-overlapping .data slots, and fnptr fixups;
 *   5. Intercepts boot_load_main_overlay, mode_ovl_decompress, and
 *      em_mgr_load_enemy_overlay via GNU ld --wrap;
 *   6. Drives virtual-clock VI retraces (60 Hz), AI DAC interrupts, timers,
 *      PI/EPi DMA (64 MiB ROM + 32 KiB SRAM), SP GFX/Audio/5 Custom RSP tasks;
 *   7. Launches RE2's retail entry point boot_main() on a <2 GiB stack!
 */
#define _GNU_SOURCE
#include <execinfo.h>
#include <errno.h>
#include <pthread.h>
#include <signal.h>
#ifndef _WIN32
#include <ucontext.h>
#else
#include <windows.h>
#include <mmsystem.h>
#endif
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#ifndef _WIN32
#include <unistd.h>
#endif

#include "pc_config.h"
#include "pc_gfx.h"
#include "pc_guestmem.h"
#include "pc_hle.h"
#ifdef PC_PORT_INTERACTIVE
#include "pc_interactive.h"
#endif
#include "pc_loader.h"
#include "pc_persistence.h"
#include "pc_savestate.h"

#define REG32(va) (*(volatile uint32_t *)(uintptr_t)(va))

/* N64 MMIO shadow registers in KSEG1 mirror */
#define SP_STATUS            0xA4040010u
#define SP_DMEM_TASK_VA      0xA4000FC0u
#define SP_DMEM_TASK_UCODE   0xA4000FD0u
#define SP_DMEM_TASK_UDATA   0xA4000FD8u
#define SP_DMEM_TASK_DATA    0xA4000FF0u
#define SP_DMEM_TASK_DSIZE   0xA4000FF4u
#define OS_TASK_TYPE_GFX     1u
#define OS_TASK_TYPE_AUDIO   2u

#define AI_DRAM_ADDR         0xA4500000u
#define AI_LEN               0xA4500004u
#define AI_STATUS            0xA450000Cu
#define AI_DACRATE           0xA4500010u

#define VI_ORIGIN            0xA4400004u
#define VI_WIDTH             0xA4400008u

/* RE2 guest OS event table & IPL3 hardware cells */
#define RE2_EVENT_STATE_TAB_VA 0x80017730u
#define OS_EVENT_SP            4u
#define OS_EVENT_SI            5u
#define OS_EVENT_AI            6u
#define OS_EVENT_VI            7u
#define OS_EVENT_PI            8u
#define OS_EVENT_DP            9u

#define PC_IPL3_TV_TYPE_VA     0x80000300u
#define PC_IPL3_RESET_TYPE_VA  0x8000030Cu
#define PC_IPL3_MEMSIZE_VA     0x80000318u

/* External RE2 game & HLE functions */
extern void osInitialize(void);
extern void boot_set_cp0_sr_asm(int32_t);
extern void rdram_start_init_thread(void);
extern int32_t osSendMesg(void *mq, void *msg, int32_t flags);
extern int32_t osJamMesg(void *mq, void *msg, int32_t flags);
extern void __osViSwapContext(void);
extern void *__osViGetCurrentContext(void);
extern void pc_spdma_service_pending_with_host(void *host_dram_ptr);
extern int pc_spdma_exec_audio_task(uint32_t data_ptr, uint32_t data_size);
extern void pc_spdma_set_audio_sink(void (*fn)(uint32_t phys, uint32_t len, uint32_t rate_hz));
extern int pc_re2_try_exec_custom_rsp(uint32_t ucode_phys, uint32_t ucode_data_phys);
extern void pc_re2_asset_endian_init(const uint8_t *rom, size_t rom_size);
extern void pc_re2_on_pi_dma_complete(uint32_t dev_addr, uint32_t dram_va, uint32_t len);
extern void pc_re2_on_archive_asset_loaded(int32_t entry_id, void *dst_buf, int32_t out_size, const void *tag);
extern void pc_hle_timers_tick(uint64_t delta_counts);
extern unsigned pc_hle_threads_created(void);
extern unsigned pc_hle_threads_started(void);
extern void pc_hle_run_on_low_stack(void (*fn)(void));
extern int  pc_hle_fiber_mode_active(void);
extern void pc_hle_fiber_run(void);

extern void pc_hle_token_on_vi_field(int driver_pass) __attribute__((weak));
extern void pc_hle_token_note_io(void) __attribute__((weak));
extern void pc_hle_token_set_poller_cb(void (*cb)(void)) __attribute__((weak));
extern int pc_hle_token_enabled(void) __attribute__((weak));
extern void pc_hle_yield_cooperative(void) __attribute__((weak));

/* Retail ROM buffer & 32 KiB Cartridge SRAM buffer */
static uint8_t *g_rom_buf;
static size_t   g_rom_size;
static uint8_t  g_sram_buf[32768];
static char     g_sram_path[1024];

/* Device counters & run target */
static volatile int g_stop_poller;
static unsigned g_pi_dmas, g_sram_dmas, g_vi_ticks, g_vi_posts;
static unsigned g_sp_gfx, g_sp_aud, g_sp_custom, g_ai_bufs;
static unsigned g_target_vi = 180; /* default 3.0s stub smoke */
static unsigned g_shot_vi[32];
static unsigned g_shot_n;
static char     g_shot_prefix[512];
static unsigned g_cli_save_vi;
static char     g_cli_save_path[512];
static unsigned g_cli_load_vi;
static char     g_cli_load_path[512];
static int      g_cli_load_done;

static int post_os_event(uint32_t ev)
{
    uint32_t mq_va = REG32(RE2_EVENT_STATE_TAB_VA + ev * 8u + 0u);
    uint32_t msg   = REG32(RE2_EVENT_STATE_TAB_VA + ev * 8u + 4u);
    if (mq_va >= 0x80000000u && mq_va < 0x81000000u) {
        osSendMesg((void *)(uintptr_t)mq_va, (void *)(uintptr_t)msg, 0);
        return 1;
    }
    return 0;
}

/* ---------------- SRAM persistence (32 KiB @ 0x08000000) ----------------- */
static void ensure_parent_dir(const char *path)
{
    char buf[1024];
    size_t len = strlen(path);
    if (len == 0 || len >= sizeof(buf)) return;
    memcpy(buf, path, len + 1);
    for (char *p = buf + 1; *p; p++) {
        if (*p == '/' || *p == '\\') {
#ifdef _WIN32
            if (p == buf + 2 && buf[1] == ':') continue;
            char sep = *p; *p = 0;
            CreateDirectoryA(buf, NULL);
            *p = sep;
#else
            char sep = *p; *p = 0;
            mkdir(buf, 0755);
            *p = sep;
#endif
        }
    }
}

static void resolve_default_sram_path(void)
{
    if (g_sram_path[0]) return;
    const pc_config_t *cfg = pc_config_get();
    if (cfg && cfg->eeprom_path[0]) {
        snprintf(g_sram_path, sizeof(g_sram_path), "%s", cfg->eeprom_path);
        return;
    }
#ifdef _WIN32
    const char *la = getenv("LOCALAPPDATA");
    if (la && la[0]) {
        snprintf(g_sram_path, sizeof(g_sram_path), "%s\\re2\\re2_sram.sav", la);
        return;
    }
#else
    const char *xdg = getenv("XDG_CONFIG_HOME");
    if (xdg && xdg[0]) {
        snprintf(g_sram_path, sizeof(g_sram_path), "%s/re2/re2_sram.sav", xdg);
        return;
    }
    const char *home = getenv("HOME");
    if (home && home[0]) {
        snprintf(g_sram_path, sizeof(g_sram_path), "%s/.config/re2/re2_sram.sav", home);
        return;
    }
#endif
    char exedir[512];
    pc_config_exe_dir(exedir, sizeof(exedir));
    if (exedir[0])
        snprintf(g_sram_path, sizeof(g_sram_path), "%s/re2_sram.sav", exedir);
}

static void sram_load_file(void)
{
    memset(g_sram_buf, 0, sizeof(g_sram_buf));
    if (!g_sram_path[0]) return;
    FILE *f = fopen(g_sram_path, "rb");
    if (f) {
        size_t n = fread(g_sram_buf, 1, sizeof(g_sram_buf), f);
        fclose(f);
        fprintf(stderr, "[re2_sram] loaded %zu B from %s\n", n, g_sram_path);
    }
}

static void sram_save_file(void)
{
    if (!g_sram_path[0]) return;
    ensure_parent_dir(g_sram_path);
    char tmp[1040];
    snprintf(tmp, sizeof(tmp), "%s.tmp", g_sram_path);
    FILE *f = fopen(tmp, "wb");
    if (!f) return;
    fwrite(g_sram_buf, 1, sizeof(g_sram_buf), f);
    fflush(f);
    fclose(f);
#ifdef _WIN32
    MoveFileExA(tmp, g_sram_path, MOVEFILE_REPLACE_EXISTING);
#else
    rename(tmp, g_sram_path);
#endif
}

/* ---------------- HLE device callbacks (called by pc_hle_libultra.c) ----- */
int32_t pc_re2_pi_dma(int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size)
{
    if (pc_hle_token_note_io)
        pc_hle_token_note_io();
    uint32_t dram_va = (uint32_t)(uintptr_t)dramAddr;
    if (dram_va < 0x20000000u)
        dram_va = 0x80000000u | (dram_va & 0x1FFFFFFFu);
    if ((devAddr & 0x1FFFFFFFu) >= 0x08000000u && (devAddr & 0x1FFFFFFFu) < 0x08010000u) {
        uint32_t off = (devAddr & 0x1FFFFFFFu) - 0x08000000u;
        if (off + size <= sizeof(g_sram_buf)) {
            if (dir == 0) {
                memcpy((void *)(uintptr_t)dram_va, g_sram_buf + off, size);
            } else {
                memcpy(g_sram_buf + off, (const void *)(uintptr_t)dram_va, size);
                sram_save_file();
            }
        }
        post_os_event(OS_EVENT_PI);
        return 0;
    }
    if (dir == 0 /* OS_READ */ && g_rom_buf) {
        uint32_t rom_off = devAddr & 0x0FFFFFFFu;
        if ((uint64_t)rom_off + size <= g_rom_size) {
            memcpy((void *)(uintptr_t)dram_va, g_rom_buf + rom_off, size);
            g_pi_dmas++;
            pc_re2_on_pi_dma_complete(devAddr, dram_va, size);
            if (getenv("RE2_VERBOSE") && (g_pi_dmas <= 10 || (g_pi_dmas % 250) == 0)) {
                fprintf(stderr, "[re2_pi] #%u ROM 0x%08x -> RAM 0x%08x (%u B)\n",
                        g_pi_dmas, rom_off, dram_va, size);
            }
        } else {
            fprintf(stderr, "[re2_pi] OOB read ROM 0x%08x len=%u\n", rom_off, size);
        }
    }
    post_os_event(OS_EVENT_PI);
    return 0;
}

int32_t pc_re2_epi_dma(void *pihandle, int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size)
{
    uint32_t base = 0xB0000000u;
    if (pihandle)
        memcpy(&base, (const uint8_t *)pihandle + 4, 4);
    uint32_t phys_dev = (base + devAddr) & 0x1FFFFFFFu;

    /* Cartridge SRAM lives at physical 0x08000000 (32 KiB) */
    if (phys_dev >= 0x08000000u && phys_dev < 0x08008000u) {
        uint32_t off = phys_dev - 0x08000000u;
        uint32_t dram_va = (uint32_t)(uintptr_t)dramAddr;
        if (dram_va < 0x20000000u)
            dram_va = 0x80000000u | (dram_va & 0x1FFFFFFFu);
        if (off + size <= sizeof(g_sram_buf)) {
            if (dir == 0 /* OS_READ */) {
                memcpy((void *)(uintptr_t)dram_va, g_sram_buf + off, size);
            } else {
                memcpy(g_sram_buf + off, (void *)(uintptr_t)dram_va, size);
                sram_save_file();
            }
            g_sram_dmas++;
        }
        post_os_event(OS_EVENT_PI);
        return 0;
    }
    return pc_re2_pi_dma(dir, devAddr, dramAddr, size);
}

void pc_re2_on_sp_dma(int32_t dir, uint32_t spAddr, void *dramAddr, uint32_t size)
{
    /* Mirror SP DMA into KSEG1 SP DMEM/IMEM window (0xA4000000..0xA4001FFF) */
    uint32_t sp_va = 0xA4000000u | (spAddr & 0x1FFFu);
    if (dir == 1 /* OS_WRITE: DRAM -> SP */) {
        memcpy(pc_guest_ptr(sp_va), dramAddr, size);
    } else {
        memcpy(dramAddr, pc_guest_ptr(sp_va), size);
    }
    pc_spdma_service_pending_with_host(dramAddr);
}

/* Deferred SP/DP completion events: queued inside osSpTaskStartGo (where
 * n64_sched_dispatch_rsp_task still holds interrupts disabled and has not yet
 * written g_n64_sched_active_dp_task_id / g_n64_sched_active_sp_task_id!) and
 * delivered the instant os_enable_interrupts() re-enables IE, matching N64 HW! */
static volatile uint32_t g_pending_sp_dp_mask;

void pc_re2_flush_pending_sp_dp(void)
{
    uint32_t m = __sync_lock_test_and_set(&g_pending_sp_dp_mask, 0u);
    if (!m) return;
    if (m & (1u << OS_EVENT_SP))
        post_os_event(OS_EVENT_SP);
    if (m & (1u << OS_EVENT_DP))
        post_os_event(OS_EVENT_DP);
}

void pc_re2_on_sp_start(uint32_t status)
{
    if (status & 0x00000001u /* SP_CLR_HALT */) {
        uint32_t task_type  = REG32(SP_DMEM_TASK_VA);
        uint32_t ucode_phys = REG32(SP_DMEM_TASK_UCODE) & 0x1FFFFFFFu;
        uint32_t udata_phys = REG32(SP_DMEM_TASK_UDATA) & 0x1FFFFFFFu;
        uint32_t data_ptr   = REG32(SP_DMEM_TASK_DATA);
        uint32_t data_size  = REG32(SP_DMEM_TASK_DSIZE);

        if (task_type == OS_TASK_TYPE_GFX) {
            if (pc_re2_try_exec_custom_rsp(ucode_phys, udata_phys)) {
                g_sp_custom++;
                REG32(SP_STATUS) = 0x00000203u;
                __sync_fetch_and_or(&g_pending_sp_dp_mask, (1u << OS_EVENT_SP));
            } else {
                uint32_t dl_phys = data_ptr & 0x1FFFFFFFu;
                g_sp_gfx++;
                pc_gfx_submit_dl(dl_phys, data_size);
                REG32(SP_STATUS) = 0x00000203u;
                __sync_fetch_and_or(&g_pending_sp_dp_mask, (1u << OS_EVENT_SP) | (1u << OS_EVENT_DP));
            }
        } else if (task_type == OS_TASK_TYPE_AUDIO) {
            g_sp_aud++;
            pc_spdma_exec_audio_task(data_ptr, data_size);
            REG32(SP_STATUS) = 0x00000203u;
            __sync_fetch_and_or(&g_pending_sp_dp_mask, (1u << OS_EVENT_SP));
        } else {
            REG32(SP_STATUS) = 0x00000203u;
            __sync_fetch_and_or(&g_pending_sp_dp_mask, (1u << OS_EVENT_SP));
        }
        /* If caller invoked osSpTaskStartGo with interrupts already enabled, deliver immediately */
        if (pc_hle_status_get() & 1u) {
            pc_re2_flush_pending_sp_dp();
        }
    }
}

/* Sub-VI AI DAC pacing (Lesson 5 from RS64!) */
static uint64_t g_ai_accum_us;
static uint32_t g_ai_buf_len = 0x300u;

int32_t pc_re2_on_ai_next_buf(void *vaddr, uint32_t nbytes)
{
    REG32(AI_DRAM_ADDR) = (uint32_t)(uintptr_t)vaddr & 0x1FFFFFFFu;
    REG32(AI_LEN) = nbytes;
    REG32(AI_STATUS) = 0;
    if (nbytes > 0)
        g_ai_buf_len = nbytes;
    g_ai_bufs++;
    return 0;
}

/* ---------------- Pad input (scripted + live interactive) ---------------- */
typedef struct {
    uint32_t vi_start;
    uint32_t vi_end;
    uint16_t buttons;
    int8_t   sx, sy;
} ScriptInput;
static ScriptInput g_script_inputs[64];
static unsigned    g_script_input_n;

void pc_re2_get_live_pad(int port, uint16_t *buttons, int8_t *sx, int8_t *sy)
{
    *buttons = 0;
    *sx = 0;
    *sy = 0;
    if (port == 0) {
        for (unsigned i = 0; i < g_script_input_n; i++) {
            if (g_vi_ticks >= g_script_inputs[i].vi_start && g_vi_ticks <= g_script_inputs[i].vi_end) {
                *buttons |= g_script_inputs[i].buttons;
                if (g_script_inputs[i].sx) *sx = g_script_inputs[i].sx;
                if (g_script_inputs[i].sy) *sy = g_script_inputs[i].sy;
            }
        }
#ifdef PC_PORT_INTERACTIVE
        uint16_t lb = 0;
        int8_t lsx = 0, lsy = 0;
        int lhave = 0;
        pc_interactive_pad_state(&lb, &lsx, &lsy, &lhave);
        if (lhave) {
            *buttons |= lb;
            if (!*sx && lsx) *sx = lsx;
            if (!*sy && lsy) *sy = lsy;
        }
#endif
    }
}

/* ---------------- Linker --wrap hooks for RE2 boot & overlays ------------ */

/* 1. boot_load_main_overlay: ovl01 is already inflated, endian-converted,
 * and BSS-zeroed by pc_loader_init_from_rom(); jump straight to rdram_start_init_thread! */
void __wrap_boot_load_main_overlay(void)
{
    fprintf(stderr, "[re2_boot] boot_load_main_overlay() -> rdram_start_init_thread()\n");
    rdram_start_init_thread();
}

/* 2. mode_ovl_decompress(RomSegmentDesc *seg): refresh that overlay's PC .data slot */
typedef struct { uint32_t rom_offset, comp_size, dst_addr; } Re2RomSegDesc;
int32_t __wrap_mode_ovl_decompress(Re2RomSegDesc *seg)
{
    if (!seg || seg->comp_size == 0)
        return 0;
    int32_t eid = pc_loader_find_entry_by_rom_off(seg->rom_offset);
    if (eid >= 2) {
        int32_t raw_sz = pc_loader_refresh_overlay_by_entry(eid);
        fprintf(stderr, "[re2_ovl] mode_ovl_decompress(seg=%d, rom=0x%x) -> refreshed (%d B)\n",
                eid, seg->rom_offset, raw_sz);
        return raw_sz > 0 ? raw_sz : 0;
    }
    return 0;
}

/* 3. em_mgr_load_enemy_overlay(s32 enemy_id): preserve RE2 slot bookkeeping
 * while refreshing the enemy overlay's dedicated PC .data slot (skipping
 * raw MIPS zlib inflate & Slot-1 binary patching!). */
extern uint8_t g_game_state[];
extern uint32_t k_em_overlay_slot_tables[2];

void __wrap_em_mgr_load_enemy_overlay(int32_t enemy_id)
{
    typedef struct { uint16_t loaded_em_id; uint16_t in_use_flag; } EmSlot;
    typedef struct {
        uint8_t pad0[0x19DC0];
        uint32_t em_dispatch_tbl[0x60];
        uint32_t em_slot_entry_tbl[2][0x60];
        EmSlot ovl_slots[2];
    } EmGameState;

    EmGameState *g = (EmGameState *)g_game_state;
    int32_t idx = enemy_id - 0x10;
    if (idx < 0 || idx >= 0x60 || g->em_slot_entry_tbl[0][idx] == 0)
        return;

    int32_t id = enemy_id;
    if ((uint32_t)idx < 16u) id = 0x10; /* Zombies 0x10..0x1F share ovl11 */

    int32_t slot = 0;
    if (id == 0x10) {
        for (slot = 1; slot >= 0; slot--) {
            if (g->ovl_slots[slot].loaded_em_id == (uint16_t)id) {
                g->ovl_slots[slot].in_use_flag = 1;
                g->em_dispatch_tbl[idx] = g->em_slot_entry_tbl[slot][idx];
                return;
            }
        }
        slot = (g->ovl_slots[1].in_use_flag == 0) ? 1 : 0;
    } else {
        for (slot = 0; slot < 2; slot++) {
            if (g->ovl_slots[slot].loaded_em_id == (uint16_t)id) {
                g->ovl_slots[slot].in_use_flag = 1;
                g->em_dispatch_tbl[idx] = g->em_slot_entry_tbl[slot][idx];
                return;
            }
        }
        slot = (g->ovl_slots[0].in_use_flag == 0) ? 0 : 1;
    }

    g->ovl_slots[slot].in_use_flag = 1;
    g->ovl_slots[slot].loaded_em_id = (uint16_t)id;
    g->em_dispatch_tbl[idx] = g->em_slot_entry_tbl[slot][idx];

    int32_t tbl_id = (id == 0x39) ? 0x2E : id;
    const uint8_t *slot0_tbl = (const uint8_t *)pc_guest_cptr(k_em_overlay_slot_tables[0]);
    int32_t seg_id = slot0_tbl[tbl_id - 0x10];
    pc_loader_refresh_overlay_by_entry(seg_id);
    fprintf(stderr, "[re2_ovl] em_mgr_load_enemy_overlay(em=0x%02x -> seg=%d, slot=%d)\n",
            enemy_id, seg_id, slot);
}

/* 4. rom_archive_load_entry / sync wrap for asset endianness hook */
extern int32_t __real_rom_archive_load_entry(int32_t, void *, int32_t, void *);
int32_t __wrap_rom_archive_load_entry(int32_t id, void *dst, int32_t flags, void *tag)
{
    int32_t sz = __real_rom_archive_load_entry(id, dst, flags, tag);
    if (sz > 0)
        pc_re2_on_archive_asset_loaded(id, dst, sz, tag);
    return sz;
}

extern int32_t __real_rom_archive_load_entry_sync(int32_t, void *, int32_t, void *);
int32_t __wrap_rom_archive_load_entry_sync(int32_t id, void *dst, int32_t flags, void *tag)
{
    int32_t sz = __real_rom_archive_load_entry_sync(id, dst, flags, tag);
    if (sz > 0)
        pc_re2_on_archive_asset_loaded(id, dst, sz, tag);
    return sz;
}

/* ---------------- Virtual-tick VI / Timer / AI poller -------------------- */
typedef struct {
    uint16_t state;
    uint16_t retraceCount;
    uint32_t framep;
    uint32_t modep;
    uint32_t control;
    uint32_t msgq;
    uint32_t msg;
} ViCtxHead;

static uint64_t re2_now_ns(void);

static void re2_device_poller_step(void)
{
    g_vi_ticks++;
    /* Flush any deferred SP/DP completion events BEFORE posting VI retrace so
     * SP_DONE is always processed ahead of the next retrace (prevents FMV
     * fmvplay_step_vblank_pipeline spinning on g_fmvplay_rsp_job_kind != 0). */
    pc_re2_flush_pending_sp_dp();
    /* Advance COP0/osGetTime & OS timers for the ENDING NTSC 60 Hz field
     * (781,250 counts) BEFORE posting the next field's VI retrace message.
     * In fiber mode, osSendMesg only queues messages until n64_task_sched runs;
     * ticking timers first ensures the ending field's 742,140-count retrace
     * watchdog (N64_SCHED_MSG_WATCHDOG) is queued ahead of N64_SCHED_MSG_RETRACE
     * so RETRACE clears N64_SCHED_STAT_WATCHDOG for the new field instead of
     * WATCHDOG firing right behind RETRACE and forcing DEFER_SWAP (halving all
     * 60 FPS fade_mode=0 screens like Intro, Title, Prologue, and Menus to 30 FPS!). */
    pc_hle_timers_tick(781250ull);

    /* Swap VI context & deliver VI retrace message to n64_task_sched.
     * In fast-forward / Unlimited (Turbo) modes (spd != 1), throttle RT64 VI
     * presents to ~60 Hz (16 ms) so fast-forward runs at full speed without
     * flooding PresentQueue or starving the ImGui menu / status bar. */
    __osViSwapContext();
    {
        int do_present = 1;
#ifdef PC_PORT_INTERACTIVE
        if (pc_interactive_armed() && pc_interactive_speed() != 1) {
            static uint64_t s_last_ff_present_ns;
            uint64_t now_ns = re2_now_ns();
            if (now_ns < s_last_ff_present_ns + 16000000ull) {
                do_present = 0;
            } else {
                s_last_ff_present_ns = now_ns;
            }
        }
#endif
        if (do_present) {
            pc_gfx_on_vi_swap();
        }
    }
    ViCtxHead *vc = (ViCtxHead *)__osViGetCurrentContext();
    if (vc && vc->msgq >= 0x80000000u && vc->msgq < 0x81000000u) {
        osSendMesg((void *)(uintptr_t)vc->msgq, (void *)(uintptr_t)vc->msg, 0);
        g_vi_posts++;
    }

    /* Sub-VI AI DAC interrupt pacing (16,683 us per NTSC 59.94 Hz field) */
    {
        uint32_t dac = REG32(AI_DACRATE);
        uint32_t rate_hz = (dac >= 132u && dac < 10000u) ? (48681812u / (dac + 1u)) : 22050u;
        uint32_t frames = (g_ai_buf_len >= 4u) ? (g_ai_buf_len / 4u) : 192u;
        uint64_t period_us = ((uint64_t)frames * 1000000ull) / rate_hz;
        if (period_us < 1000ull) period_us = 1000ull;
        g_ai_accum_us += 16683ull;
        while (g_ai_accum_us >= period_us) {
            g_ai_accum_us -= period_us;
            post_os_event(OS_EVENT_AI);
        }
    }

    if (g_shot_prefix[0] && g_shot_n > 0) {
        for (unsigned i = 0; i < g_shot_n; i++) {
            if (g_shot_vi[i] == g_vi_ticks) {
                pc_gfx_capture_png(g_shot_prefix, g_vi_ticks);
            }
        }
    }

    if (g_vi_ticks % 60u == 0u || g_vi_ticks == 1u) {
        uint32_t fsub = REG32(0x801127e0u); /* g_n64_sched_frame_submit_cnt */
        uint32_t f0   = REG32(0x801127e4u); /* g_n64_sched_gfx_task0_done_cnt */
        uint32_t f1   = REG32(0x801127e8u); /* g_n64_sched_gfx_task1_done_cnt */
        uint32_t rcnt = REG32(0x80112a1cu); /* g_n64_sched_retrace_count */
        fprintf(stderr,
                "[virtsig] vi=%u posts=%u rcnt=%u fsub=%u(t0=%u,t1=%u) pi=%u sp_gfx=%u sp_cust=%u sp_aud=%u ai=%u thr=%u/%u\n",
                g_vi_ticks, g_vi_posts, rcnt, fsub, f0, f1, g_pi_dmas,
                g_sp_gfx, g_sp_custom, g_sp_aud, g_ai_bufs,
                pc_hle_threads_started(), pc_hle_threads_created());
        fflush(stderr);
    }

    if (pc_hle_token_on_vi_field)
        pc_hle_token_on_vi_field(1);

    if (g_cli_save_vi > 0 && g_vi_ticks == g_cli_save_vi && g_cli_save_path[0]) {
        pc_state_request_save(g_cli_save_path, -1);
    }
    if (g_cli_load_vi > 0 && !g_cli_load_done && g_vi_ticks == g_cli_load_vi && g_cli_load_path[0]) {
        g_cli_load_done = 1;
        pc_state_request_load(g_cli_load_path, -1);
    }

    if (g_target_vi > 0 && g_vi_ticks >= g_target_vi) {
        fprintf(stderr, "[re2_boot] reached target vi=%u — clean exit!\n", g_vi_ticks);
        fflush(stderr);
        g_stop_poller = 1;
        if (!pc_hle_fiber_mode_active()) {
#ifdef PC_PORT_INTERACTIVE
            pc_interactive_shutdown();
#endif
            pc_gfx_shutdown();
            exit(0);
        }
    }
}

static void re2_sleep_us(unsigned us)
{
#ifdef _WIN32
    DWORD ms = us / 1000u;
    if (ms > 0) Sleep(ms);
#else
    usleep(us);
#endif
}

/* ---------------- Fiber-mode virtual event callbacks --------------------- */
static uint64_t g_last_field_ns;
static int g_last_pace_spd = 1;
static uint64_t re2_now_ns(void)
{
#ifdef _WIN32
    static LARGE_INTEGER s_freq;
    if (!s_freq.QuadPart) QueryPerformanceFrequency(&s_freq);
    LARGE_INTEGER ctr;
    QueryPerformanceCounter(&ctr);
    uint64_t q = (uint64_t)ctr.QuadPart;
    uint64_t f = (uint64_t)s_freq.QuadPart;
    return (q / f) * 1000000000ull + ((q % f) * 1000000000ull) / f;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
#endif
}

static void re2_wait_until_ns(uint64_t target_ns)
{
    for (;;) {
        uint64_t now = re2_now_ns();
        if (now >= target_ns) break;
        uint64_t rem_ns = target_ns - now;
        if (rem_ns > 2000000ull) {
            re2_sleep_us((unsigned)((rem_ns - 1500000ull) / 1000ull));
        } else {
#ifdef _WIN32
            YieldProcessor();
#else
            struct timespec ts = {0, 50000};
            nanosleep(&ts, NULL);
#endif
        }
    }
}

/* Retail n64_sched completed frame counter (30 Hz gameplay cadence, unlike
 * g_sp_gfx which counts all 4 RSP display-list tasks per RE2 frame). */
static uint32_t re2_sim_frame_count(void)
{
    return REG32(0x801127e0u);
}

int pc_virtual_target_reached(void)
{
    if (g_stop_poller) return 1;
    if (g_target_vi > 0 && g_vi_ticks >= g_target_vi) return 1;
    return 0;
}

int pc_virtual_service_due(void)
{
    /* Never preempt runnable high-priority threads with a synthetic VI tick;
     * pc_hle_token_yield_for_event() / fiber quiescence advances VI only when
     * no higher-priority thread (such as n64_sched draining OS_EVENT_SP) can run. */
    return 0;
}

int pc_virtual_advance_next_event(void);
void pc_virtual_service_if_due(void)
{
    pc_virtual_advance_next_event();
}

int pc_virtual_advance_next_event(void)
{
    if (pc_virtual_target_reached()) return 0;

#ifdef PC_PORT_INTERACTIVE
    if (pc_interactive_armed()) {
        for (;;) {
            if (pc_interactive_poll(g_vi_ticks, re2_sim_frame_count())) {
                g_stop_poller = 1;
                return 0;
            }
            if (pc_state_request_pending()) {
                /* Let pc_hle_fiber_run service save/load immediately (even while paused). */
                return 1;
            }
            if (!pc_interactive_paused()) break;
            pc_gfx_on_vi_swap();
            re2_sleep_us(16000u);
            g_last_field_ns = 0;
        }
        int spd = pc_interactive_speed();
        if (spd != g_last_pace_spd) {
            g_last_field_ns = 0;
            g_last_pace_spd = spd;
        }
        if (spd > 0) {
            uint64_t period_ns = 16683333ull / (uint64_t)spd;
            uint64_t now = re2_now_ns();
            if (g_last_field_ns == 0 ||
                now > g_last_field_ns + 100000000ull ||
                g_last_field_ns > now + 100000000ull) {
                g_last_field_ns = now;
            } else {
                g_last_field_ns += period_ns;
                if (now < g_last_field_ns) {
                    re2_wait_until_ns(g_last_field_ns);
                }
            }
        } else {
            g_last_field_ns = 0;
        }
    }
#endif

    re2_device_poller_step();
    return pc_virtual_target_reached() ? 0 : 1;
}

static void *poller_thread_fn(void *arg)
{
    (void)arg;
    const char *env_us = getenv("RE2_VI_USLEEP");
    unsigned base_us = 16667u;
    if (env_us && env_us[0]) {
        int v = atoi(env_us);
        if (v >= 200 && v <= 100000) base_us = (unsigned)v;
    }
    while (!g_stop_poller) {
#ifdef PC_PORT_INTERACTIVE
        if (pc_interactive_armed()) {
            if (pc_interactive_poll(g_vi_ticks, re2_sim_frame_count())) {
                g_stop_poller = 1;
                pc_interactive_shutdown();
                pc_gfx_shutdown();
                exit(0);
            }
            if (pc_interactive_paused()) {
                re2_sleep_us(16000u);
                continue;
            }
            int spd = pc_interactive_speed();
            unsigned vi_us = (spd == 0) ? 500u : (spd >= 4) ? (base_us / 4u)
                             : (spd == 2) ? (base_us / 2u) : base_us;
            re2_device_poller_step();
            re2_sleep_us(vi_us);
            continue;
        }
#endif
        re2_device_poller_step();
        re2_sleep_us(base_us);
    }
    return NULL;
}

/* ---------------- Crash handler (Linux SIGSEGV / Win64 VEH) -------------- */
#ifndef _WIN32
static void crash_handler(int sig, siginfo_t *si, void *uctx)
{
    ucontext_t *uc = (ucontext_t *)uctx;
    fprintf(stderr, "\n[re2_crash] signal=%d addr=%p rip=0x%llx rsp=0x%llx vi=%u\n",
            sig, si ? si->si_addr : NULL,
            (unsigned long long)uc->uc_mcontext.gregs[REG_RIP],
            (unsigned long long)uc->uc_mcontext.gregs[REG_RSP],
            g_vi_ticks);
    void *bt[24];
    int n = backtrace(bt, 24);
    backtrace_symbols_fd(bt, n, 2);
    _exit(128 + sig);
}
#else
static LONG CALLBACK win_crash_veh(EXCEPTION_POINTERS *ep)
{
    DWORD code = ep && ep->ExceptionRecord ? ep->ExceptionRecord->ExceptionCode : 0;
    if (code == EXCEPTION_ACCESS_VIOLATION || code == EXCEPTION_ILLEGAL_INSTRUCTION ||
        code == EXCEPTION_INT_DIVIDE_BY_ZERO || code == EXCEPTION_STACK_OVERFLOW) {
        void *addr = ep->ExceptionRecord->ExceptionAddress;
        HMODULE mod = NULL;
        GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (LPCSTR)addr, &mod);
        uintptr_t rva = mod ? ((uintptr_t)addr - (uintptr_t)mod) : (uintptr_t)addr;
        ULONG_PTR fault = (ep->ExceptionRecord->NumberParameters >= 2)
                          ? ep->ExceptionRecord->ExceptionInformation[1] : 0;
        CONTEXT *ctx = ep->ContextRecord;
        fprintf(stderr,
                "\n[re2_crash] win32 exc=0x%08lx addr=%p rva=0x%llx fault=0x%llx vi=%u\n"
                "  rcx=0x%llx rdx=0x%llx r8=0x%llx r9=0x%llx r13=0x%llx rsp=0x%llx\n",
                (unsigned long)code, addr, (unsigned long long)rva,
                (unsigned long long)fault, g_vi_ticks,
                ctx ? (unsigned long long)ctx->Rcx : 0ull,
                ctx ? (unsigned long long)ctx->Rdx : 0ull,
                ctx ? (unsigned long long)ctx->R8  : 0ull,
                ctx ? (unsigned long long)ctx->R9  : 0ull,
                ctx ? (unsigned long long)ctx->R13 : 0ull,
                ctx ? (unsigned long long)ctx->Rsp : 0ull);
        void *bt[16];
        USHORT nf = RtlCaptureStackBackTrace(0, 16, bt, NULL);
        for (USHORT i = 0; i < nf; i++) {
            HMODULE fm = NULL;
            GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, (LPCSTR)bt[i], &fm);
            uintptr_t frva = fm ? ((uintptr_t)bt[i] - (uintptr_t)fm) : (uintptr_t)bt[i];
            fprintf(stderr, "  bt[%u] %p (rva=0x%llx)\n", (unsigned)i, bt[i], (unsigned long long)frva);
        }
        fflush(stderr);
    }
    return EXCEPTION_CONTINUE_SEARCH;
}
#endif

/* Savestate host hooks */
extern int pc_hle_libultra_state_rw(int save, void *buf, size_t *io_len);

static int re2_boot_state_save(uint8_t **out_buf, size_t *out_len)
{
    size_t lib_len = 0;
    if (pc_hle_libultra_state_rw(1, NULL, &lib_len) != 0)
        return -1;
    size_t hdr_len = 8 * sizeof(uint32_t);
    uint8_t *buf = (uint8_t *)malloc(hdr_len + lib_len);
    if (!buf) return -1;
    uint32_t *p = (uint32_t *)buf;
    p[0] = g_vi_ticks; p[1] = g_vi_posts; p[2] = g_ai_buf_len; p[3] = g_pending_sp_dp_mask;
    p[4] = (uint32_t)(g_ai_accum_us & 0xFFFFFFFFu);
    p[5] = (uint32_t)(g_ai_accum_us >> 32);
    p[6] = g_sp_gfx; p[7] = g_sp_aud;
    if (pc_hle_libultra_state_rw(1, buf + hdr_len, &lib_len) != 0) {
        free(buf);
        return -1;
    }
    *out_buf = buf;
    *out_len = hdr_len + lib_len;
    return 0;
}
static int re2_boot_state_load(const uint8_t *buf, size_t len)
{
    size_t hdr_len = 8 * sizeof(uint32_t);
    size_t lib_len = 0;
    if (pc_hle_libultra_state_rw(1, NULL, &lib_len) != 0)
        return -1;
    if (!buf || len < hdr_len + lib_len) return -1;
    const uint32_t *p = (const uint32_t *)buf;
    g_vi_ticks = p[0]; g_vi_posts = p[1]; g_ai_buf_len = p[2]; g_pending_sp_dp_mask = p[3];
    g_ai_accum_us = (uint64_t)p[4] | ((uint64_t)p[5] << 32);
    g_sp_gfx = p[6]; g_sp_aud = p[7];
    if (pc_hle_libultra_state_rw(0, (void *)(buf + hdr_len), &lib_len) != 0)
        return -1;
    return 0;
}
static uint32_t re2_get_ram_bytes(void) { return 0x00800000u; }
static uint32_t re2_get_vi_ticks(void)  { return g_vi_ticks; }

/* Self-contained SHA-256 of the running host executable so VM snapshots
 * (which embed host x86_64 fiber stacks & .bss addresses) are safely rejected
 * whenever the executable has been rebuilt instead of crashing on resume. */
typedef struct {
    uint32_t state[8];
    uint64_t bitlen;
    uint8_t  buf[64];
    size_t   buflen;
} Re2Sha256Ctx;

static void re2_sha256_transform(Re2Sha256Ctx *ctx, const uint8_t data[64])
{
    static const uint32_t k[64] = {
        0x428a2f98u,0x71374491u,0xb5c0fbcfu,0xe9b5dba5u,0x3956c25bu,0x59f111f1u,0x923f82a4u,0xab1c5ed5u,
        0xd807aa98u,0x12835b01u,0x243185beu,0x550c7dc3u,0x72be5d74u,0x80deb1feu,0x9bdc06a7u,0xc19bf174u,
        0xe49b69c1u,0xefbe4786u,0x0fc19dc6u,0x240ca1ccu,0x2de92c6fu,0x4a7484aau,0x5cb0a9dcu,0x76f988dau,
        0x983e5152u,0xa831c66du,0xb00327c8u,0xbf597fc7u,0xc6e00bf3u,0xd5a79147u,0x06ca6351u,0x14292967u,
        0x27b70a85u,0x2e1b2138u,0x4d2c6dfcu,0x53380d13u,0x650a7354u,0x766a0abbu,0x81c2c92eu,0x92722c85u,
        0xa2bfe8a1u,0xa81a664bu,0xc24b8b70u,0xc76c51a3u,0xd192e819u,0xd6990624u,0xf40e3585u,0x106aa070u,
        0x19a4c116u,0x1e376c08u,0x2748774cu,0x34b0bcb5u,0x391c0cb3u,0x4ed8aa4au,0x5b9cca4fu,0x682e6ff3u,
        0x748f82eeu,0x78a5636fu,0x84c87814u,0x8cc70208u,0x90befffau,0xa4506cebu,0xbef9a3f7u,0xc67178f2u
    };
    uint32_t m[64];
    for (int i = 0; i < 16; i++) {
        m[i] = ((uint32_t)data[i * 4] << 24) | ((uint32_t)data[i * 4 + 1] << 16) |
               ((uint32_t)data[i * 4 + 2] << 8) | (uint32_t)data[i * 4 + 3];
    }
    for (int i = 16; i < 64; i++) {
        uint32_t s0 = ((m[i - 15] >> 7) | (m[i - 15] << 25)) ^ ((m[i - 15] >> 18) | (m[i - 15] << 14)) ^ (m[i - 15] >> 3);
        uint32_t s1 = ((m[i - 2] >> 17) | (m[i - 2] << 15)) ^ ((m[i - 2] >> 19) | (m[i - 2] << 13)) ^ (m[i - 2] >> 10);
        m[i] = m[i - 16] + s0 + m[i - 7] + s1;
    }
    uint32_t a = ctx->state[0], b = ctx->state[1], c = ctx->state[2], d = ctx->state[3];
    uint32_t e = ctx->state[4], f = ctx->state[5], g = ctx->state[6], h = ctx->state[7];
    for (int i = 0; i < 64; i++) {
        uint32_t S1 = ((e >> 6) | (e << 26)) ^ ((e >> 11) | (e << 21)) ^ ((e >> 25) | (e << 7));
        uint32_t ch = (e & f) ^ ((~e) & g);
        uint32_t t1 = h + S1 + ch + k[i] + m[i];
        uint32_t S0 = ((a >> 2) | (a << 30)) ^ ((a >> 13) | (a << 19)) ^ ((a >> 22) | (a << 10));
        uint32_t maj = (a & b) ^ (a & c) ^ (b & c);
        uint32_t t2 = S0 + maj;
        h = g; g = f; f = e; e = d + t1;
        d = c; c = b; b = a; a = t1 + t2;
    }
    ctx->state[0] += a; ctx->state[1] += b; ctx->state[2] += c; ctx->state[3] += d;
    ctx->state[4] += e; ctx->state[5] += f; ctx->state[6] += g; ctx->state[7] += h;
}

static void re2_sha256_update(Re2Sha256Ctx *ctx, const uint8_t *data, size_t len)
{
    for (size_t i = 0; i < len; i++) {
        ctx->buf[ctx->buflen++] = data[i];
        if (ctx->buflen == 64) {
            re2_sha256_transform(ctx, ctx->buf);
            ctx->bitlen += 512;
            ctx->buflen = 0;
        }
    }
}

static void re2_sha256_final(Re2Sha256Ctx *ctx, uint8_t out[32])
{
    size_t i = ctx->buflen;
    ctx->bitlen += (uint64_t)ctx->buflen * 8u;
    ctx->buf[i++] = 0x80u;
    if (i > 56) {
        while (i < 64) ctx->buf[i++] = 0;
        re2_sha256_transform(ctx, ctx->buf);
        i = 0;
    }
    while (i < 56) ctx->buf[i++] = 0;
    for (int j = 7; j >= 0; j--)
        ctx->buf[56 + (7 - j)] = (uint8_t)(ctx->bitlen >> (j * 8));
    re2_sha256_transform(ctx, ctx->buf);
    for (int j = 0; j < 8; j++) {
        out[j * 4 + 0] = (uint8_t)(ctx->state[j] >> 24);
        out[j * 4 + 1] = (uint8_t)(ctx->state[j] >> 16);
        out[j * 4 + 2] = (uint8_t)(ctx->state[j] >> 8);
        out[j * 4 + 3] = (uint8_t)(ctx->state[j]);
    }
}

static void re2_get_elf_sha256(char out[65])
{
    static char s_cached[65];
    static int  s_ready;
    if (!s_ready) {
        char exe_path[1024] = {0};
#ifdef _WIN32
        DWORD n = GetModuleFileNameA(NULL, exe_path, (DWORD)(sizeof(exe_path) - 1));
        if (n == 0 || n >= sizeof(exe_path) - 1) exe_path[0] = '\0';
#else
        ssize_t n = readlink("/proc/self/exe", exe_path, sizeof(exe_path) - 1);
        if (n > 0) exe_path[n] = '\0';
        else exe_path[0] = '\0';
#endif
        Re2Sha256Ctx ctx;
        ctx.state[0] = 0x6a09e667u; ctx.state[1] = 0xbb67ae85u;
        ctx.state[2] = 0x3c6ef372u; ctx.state[3] = 0xa54ff53au;
        ctx.state[4] = 0x510e527fu; ctx.state[5] = 0x9b05688cu;
        ctx.state[6] = 0x1f83d9abu; ctx.state[7] = 0x5be0cd19u;
        ctx.bitlen = 0;
        ctx.buflen = 0;

        FILE *f = exe_path[0] ? fopen(exe_path, "rb") : NULL;
        if (f) {
            uint8_t chunk[16384];
            size_t got;
            while ((got = fread(chunk, 1, sizeof(chunk), f)) > 0)
                re2_sha256_update(&ctx, chunk, got);
            fclose(f);
        } else {
            /* Fallback: hash build timestamp so mismatched builds still differ. */
            const char *fb = __DATE__ " " __TIME__;
            re2_sha256_update(&ctx, (const uint8_t *)fb, strlen(fb));
        }
        uint8_t digest[32];
        re2_sha256_final(&ctx, digest);
        static const char hex[] = "0123456789abcdef";
        for (int i = 0; i < 32; i++) {
            s_cached[i * 2 + 0] = hex[digest[i] >> 4];
            s_cached[i * 2 + 1] = hex[digest[i] & 0xFu];
        }
        s_cached[64] = '\0';
        s_ready = 1;
    }
    memcpy(out, s_cached, 65);
}
static void re2_post_load_hook(void) {
    g_last_field_ns = 0;
#ifdef PC_PORT_INTERACTIVE
    pc_interactive_audio_clear();
#endif
}

/* Normalize .v64 (byte-swapped 16-bit) or .n64 (little-endian 32-bit) to .z64 (BE) */
static void normalize_rom_endian(uint8_t *buf, size_t sz)
{
    if (sz < 4) return;
    if (buf[0] == 0x80 && buf[1] == 0x37 && buf[2] == 0x12 && buf[3] == 0x40)
        return; /* already .z64 (BE) */
    if (buf[0] == 0x37 && buf[1] == 0x80 && buf[2] == 0x40 && buf[3] == 0x12) {
        fprintf(stderr, "[re2_boot] byte-swapping .v64 ROM -> .z64 in memory\n");
        for (size_t i = 0; i + 1 < sz; i += 2) {
            uint8_t t = buf[i]; buf[i] = buf[i + 1]; buf[i + 1] = t;
        }
    } else if (buf[0] == 0x40 && buf[1] == 0x12 && buf[2] == 0x37 && buf[3] == 0x80) {
        fprintf(stderr, "[re2_boot] word-swapping .n64 ROM -> .z64 in memory\n");
        for (size_t i = 0; i + 3 < sz; i += 4) {
            uint8_t a = buf[i], b = buf[i+1], c = buf[i+2], d = buf[i+3];
            buf[i] = d; buf[i+1] = c; buf[i+2] = b; buf[i+3] = a;
        }
    }
}

static void boot_trampoline(void)
{
    boot_set_cp0_sr_asm(0);
    osInitialize();
    rdram_start_init_thread();
}

int main(int argc, char **argv)
{
    pc_guestmem_ensure_low_brk(argv);
    pc_config_init_once();

#ifndef _WIN32
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_sigaction = crash_handler;
    sa.sa_flags = SA_SIGINFO;
    sigaction(SIGSEGV, &sa, NULL);
    sigaction(SIGABRT, &sa, NULL);
    sigaction(SIGBUS, &sa, NULL);
#else
    timeBeginPeriod(1);
    AddVectoredExceptionHandler(1, win_crash_veh);
#endif

    const char *rom_path = NULL;
#ifdef PC_PORT_INTERACTIVE
    double seconds = 0.0; /* run interactively until user closes window / File->Quit */
#else
    double seconds = 3.0;
#endif
    for (int i = 1; i < argc; i++) {
        if (strncmp(argv[i], "--rom=", 6) == 0) {
            rom_path = argv[i] + 6;
        } else if (strncmp(argv[i], "--seconds=", 10) == 0) {
            seconds = atof(argv[i] + 10);
        } else if (strncmp(argv[i], "--sram=", 7) == 0) {
            snprintf(g_sram_path, sizeof(g_sram_path), "%s", argv[i] + 7);
        } else if (strncmp(argv[i], "--shot=", 7) == 0) {
            snprintf(g_shot_prefix, sizeof(g_shot_prefix), "%s", argv[i] + 7);
        } else if (strncmp(argv[i], "--shot-vi=", 10) == 0) {
            const char *p = argv[i] + 10;
            while (*p && g_shot_n < 32) {
                g_shot_vi[g_shot_n++] = (unsigned)strtoul(p, (char **)&p, 10);
                if (*p == ',') p++;
            }
        } else if (strncmp(argv[i], "--save-state-vi=", 16) == 0) {
            const char *colon = strchr(argv[i] + 16, ':');
            if (colon) {
                g_cli_save_vi = (unsigned)strtoul(argv[i] + 16, NULL, 10);
                snprintf(g_cli_save_path, sizeof(g_cli_save_path), "%s", colon + 1);
            }
        } else if (strncmp(argv[i], "--load-state-vi=", 16) == 0) {
            const char *colon = strchr(argv[i] + 16, ':');
            if (colon) {
                g_cli_load_vi = (unsigned)strtoul(argv[i] + 16, NULL, 10);
                snprintf(g_cli_load_path, sizeof(g_cli_load_path), "%s", colon + 1);
            }
        } else if (strncmp(argv[i], "--input=", 8) == 0) {
            /* Format: start-end:hexmask[,start-end:hexmask...] e.g. 1400-1415:1000 */
            const char *p = argv[i] + 8;
            while (*p && g_script_input_n < 64) {
                unsigned a = 0, b = 0, m = 0;
                int sx = 0, sy = 0;
                int n = sscanf(p, "%u-%u:%x:%d:%d", &a, &b, &m, &sx, &sy);
                if (n < 3) n = sscanf(p, "%u-%u:%x", &a, &b, &m);
                if (n >= 3) {
                    g_script_inputs[g_script_input_n].vi_start = a;
                    g_script_inputs[g_script_input_n].vi_end   = b;
                    g_script_inputs[g_script_input_n].buttons  = (uint16_t)m;
                    g_script_inputs[g_script_input_n].sx       = (int8_t)sx;
                    g_script_inputs[g_script_input_n].sy       = (int8_t)sy;
                    g_script_input_n++;
                }
                const char *comma = strchr(p, ',');
                if (!comma) break;
                p = comma + 1;
            }
        }
    }
    g_target_vi = (seconds > 0.0) ? (unsigned)(seconds * 60.0) : 0u;

    /* Auto-discover ROM if not explicitly given on CLI */
    char rom_cand[1024];
    if (!rom_path || !rom_path[0]) {
        const pc_config_t *cfg = pc_config_get();
        if (cfg && cfg->rom_path[0]) {
            rom_path = cfg->rom_path;
        } else {
            char exedir[512];
            pc_config_exe_dir(exedir, sizeof(exedir));
            const char *cands[4];
            int nc = 0;
            if (exedir[0]) {
                snprintf(rom_cand, sizeof(rom_cand), "%s/Resident Evil 2 (USA) (Rev A).z64", exedir);
                cands[nc++] = rom_cand;
            }
            cands[nc++] = "Resident Evil 2 (USA) (Rev A).z64";
            cands[nc++] = "../Resident Evil 2 (USA) (Rev A).z64";
            rom_path = "../Resident Evil 2 (USA) (Rev A).z64";
            for (int ci = 0; ci < nc; ci++) {
                FILE *tf = fopen(cands[ci], "rb");
                if (tf) { fclose(tf); rom_path = cands[ci]; break; }
            }
        }
    }

    if (pc_guestmem_init() != 0) {
        fprintf(stderr, "[re2_boot] FATAL: pc_guestmem_init failed\n");
        return 1;
    }

    /* Load 64 MiB retail ROM into host buffer */
    FILE *rf = fopen(rom_path, "rb");
    if (!rf) {
        fprintf(stderr, "[re2_boot] FATAL: cannot open ROM '%s': %s\n", rom_path, strerror(errno));
        return 1;
    }
    fseek(rf, 0, SEEK_END);
    long rsz = ftell(rf);
    fseek(rf, 0, SEEK_SET);
    if (rsz <= 0) { fclose(rf); return 1; }
    g_rom_size = (size_t)rsz;
    g_rom_buf = (uint8_t *)malloc(g_rom_size);
    if (!g_rom_buf || fread(g_rom_buf, 1, g_rom_size, rf) != g_rom_size) {
        fprintf(stderr, "[re2_boot] FATAL: short read on ROM '%s'\n", rom_path);
        fclose(rf);
        return 1;
    }
    fclose(rf);
    normalize_rom_endian(g_rom_buf, g_rom_size);
    fprintf(stderr, "[re2_boot] loaded retail ROM '%s' (%zu bytes)\n", rom_path, g_rom_size);
    pc_re2_asset_endian_init(g_rom_buf, g_rom_size);

#ifdef PC_PORT_INTERACTIVE
    resolve_default_sram_path();
#endif
    sram_load_file();

    /* Register savestate hooks */
    {
        pc_savestate_hooks_t sh = {
            re2_boot_state_save, re2_boot_state_load,
            re2_get_ram_bytes, re2_get_vi_ticks,
            re2_get_elf_sha256, re2_post_load_hook
        };
        pc_savestate_register_hooks(&sh);
    }

    /* Load & convert boot + ovl01 + all 34 overlays into guest VA mirror */
    pc_loader_stats_t lstats;
    if (pc_loader_init_from_rom(g_rom_buf, g_rom_size, &lstats) != 0) {
        fprintf(stderr, "[re2_boot] FATAL: pc_loader_init_from_rom failed\n");
        return 1;
    }

    /* Seed IPL3 hardware registers (NTSC, cold boot, 8 MiB Expansion Pak) */
    REG32(PC_IPL3_TV_TYPE_VA)    = 1u;          /* OS_TV_NTSC */
    REG32(PC_IPL3_RESET_TYPE_VA) = 0u;          /* cold reset */
    REG32(PC_IPL3_MEMSIZE_VA)    = 0x00800000u; /* 8 MiB Expansion Pak */

#ifdef PC_PORT_INTERACTIVE
    if (pc_interactive_init()) {
        pc_spdma_set_audio_sink(pc_interactive_audio_feed);
    }
#endif

    if (pc_gfx_init() != 0) {
        fprintf(stderr, "[re2_boot] FATAL: pc_gfx_init failed\n");
        return 1;
    }

    if (pc_hle_fiber_mode_active()) {
        fprintf(stderr, "[re2_boot] launching RE2 in fiber mode (target_vi=%u)...\n", g_target_vi);
        fflush(stderr);
        pc_hle_run_on_low_stack(boot_trampoline);
        pc_hle_fiber_run();
#ifdef PC_PORT_INTERACTIVE
        pc_interactive_shutdown();
#endif
        pc_gfx_shutdown();
        return 0;
    }

    if (pc_hle_token_set_poller_cb)
        pc_hle_token_set_poller_cb(re2_device_poller_step);

    pthread_t poller_thr;
    pthread_create(&poller_thr, NULL, poller_thread_fn, NULL);

    fprintf(stderr, "[re2_boot] launching RE2 rdram_start_init_thread() (target_vi=%u)...\n", g_target_vi);
    fflush(stderr);
    pc_hle_run_on_low_stack(boot_trampoline);

    while (!g_stop_poller) {
        re2_sleep_us(10000);
    }
    pthread_join(poller_thr, NULL);
#ifdef PC_PORT_INTERACTIVE
    pc_interactive_shutdown();
#endif
    pc_gfx_shutdown();
    return 0;
}
