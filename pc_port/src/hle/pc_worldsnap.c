/* pc_worldsnap.c — Cross-version, cross-platform Semantic World Snapshots
 * ("IJWORLD1") for Resident Evil 2 N64 (pc_port).
 *
 * Serializes RE2's pure logical game state (the 0x6EC-byte Capcom SaveData
 * block packed from live gameplay + exact 32-bit player/partner transform,
 * camera cut, session flags, countdown timer, and audio/control settings)
 * into a canonical little-endian, CRC-32-verified binary file (~2 KiB) with
 * ZERO raw guest pointers, ZERO host function pointers, ZERO x86_64 fiber
 * stacks, and ZERO binary/ELF anchors.
 *
 * Consequence:
 *  - Works across any binary rebuild, compiler upgrade, or code change.
 *  - Works identically across Linux x86-64 and Windows x86-64.
 *  - Can be loaded cleanly from gameplay (same room or any other stage/room),
 *    Status/Inventory/Pause menus, Title Screen, Demo mode, or Game Over.
 */
#define _GNU_SOURCE
#include "pc_worldsnap.h"
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <direct.h>
#else
#include <unistd.h>
#endif

/* =========================================================================
 * External matched game globals & helpers (resolved via data_symbols.S /
 * matched_game archive)
 * ========================================================================= */

#define RE2_SAVE_DATA_BYTES          0x6ECu
#define RE2_WS_PAYLOAD_MAGIC         0x31535732u /* "2WS1" */
#define RE2_WS_PAYLOAD_VERSION       1u

/* Engine / sys_flags bits (g_game_state.sys_flags @ +0x19A3C) */
#define WS_SYS_TOFU_MODE             0x00000001u
#define WS_SYS_COUNT_UP_TIMER        0x00000008u
#define WS_SYS_EXTRA_MODE            0x00000008u
#define WS_SYS_EASY_MODE             0x00000020u
#define WS_SYS_INITIALIZED           0x00000040u
#define WS_SYS_ARRANGE_MODE          0x00000100u
#define WS_SYS_RESET_TITLE           0x00001000u
#define WS_SYS_DEMO_MODE             0x00002000u
#define WS_SYS_NEW_GAME              0x00020000u
#define WS_SYS_IN_GAME               0x40000000u
#define WS_SYS_SESSION_MASK          (WS_SYS_TOFU_MODE | WS_SYS_EXTRA_MODE | WS_SYS_EASY_MODE | WS_SYS_ARRANGE_MODE)

/* Status flags bits (g_game_state.status_flg @ +0x19A5C) */
#define WS_STATUS_VOICE_BUSY         0x00000020u
#define WS_STATUS_MENU_PENDING       0x00000040u
#define WS_STATUS_ARRANGE_MODE       0x00000800u
#define WS_STATUS_OPEN_MENU_REQ      0x00008000u
#define WS_STATUS_PARTNER_ACTIVE     0x10000000u
#define WS_STATUS_SCENARIO_B         0x40000000u
#define WS_STATUS_CLAIRE             0x80000000u
#define WS_STATUS_TRANSIENT_MASK     (0x0F000000u | WS_STATUS_OPEN_MENU_REQ | WS_STATUS_MENU_PENDING | WS_STATUS_VOICE_BUSY)

/* Scenario/system flags bits (g_game_state.scenario_flags @ +0x19A60) */
#define WS_SCEN_TIMER_ACTIVE         0x08000000u
#define WS_SCEN_EASY_OR_SPECIAL      0x40000000u
#define WS_SCEN_SESSION_MASK         (WS_SCEN_TIMER_ACTIVE | WS_SCEN_EASY_OR_SPECIAL)

#define WS_PL_ID_HUNK                12u
#define WS_PL_ID_TOFU                13u

extern Re2GameState      g_game_state;
extern Re2GameStateHi    g_game_state_hi;
extern u8                g_save_data_buf[];
extern Re2StatusWork     g_stat_work;
extern Re2ScreenFadeCtrl g_screen_fade_ctrl;
extern Re2GameLoopCtrl   g_gameloop_ctrl;

extern volatile s32 g_zlib_heap_base;
extern u8  g_letterbox_bar_height;
extern u8  g_snd_se_master_vol;
extern u8  g_snd_bgm_master_vol;
extern u8  g_pad_control_scheme;
extern s8  g_gameloop_saved_costume_nibble;
extern u8  g_title_keep_files_flag;
extern u8  g_stat_work_screen_mode;
extern u8  g_screen_overlay_mode;
extern u8  g_cam_cut_pending_flag;
extern u32 g_pad_menu_mode_stack;
extern s32 g_main_cached_bg0_id;
extern s32 g_main_cached_bg1_id;
extern s32 g_main_active_bg_id;
extern u32 g_main_queued_bg_id;
extern s32 g_gfx_bg_redraw_flag;
extern volatile s32 g_fmvplay_display_mode;
extern u32 g_font_atlas_tex[];

extern s32  n64_sched_wait_retrace(s32);
extern s32  n64_sched_wait_gfx_task1(s32);
extern void n64_sched_set_audio_pause(s32);
extern void n64_sched_set_vi_swap_enable(s32);
extern void sndmgr_set_bgm_paused(s32);
extern void fade_set_bg_clear_mode(s32, s32);
extern void task_kill(s32);
extern void bgm_ctrl_stop_all_and_unload(void);
extern void bgm_ctrl_reset_channels_and_mode(void);
extern void bgm_ctrl_set_stereo_mode(s32);
extern void se_bank_apply_master_volume(s32);
extern void main_reset_global_game_state(void);
extern void font_reset_sprite_pools(void);
extern void esprnd_reset_quad_cursor(void);
extern s32  mode_ovl_load_and_spawn(s32, s32);
extern void camutil_switch_camera_cut(s32);
extern s32  camutil_check_camera_zones(s32);

/* =========================================================================
 * Canonical on-disk payload (zero pointers, zero host/build dependencies)
 * ========================================================================= */

typedef struct {
    uint32_t payload_magic;
    uint32_t payload_ver;
    uint8_t  save_data[RE2_SAVE_DATA_BYTES];
    uint32_t sys_flags_session;
    uint32_t scenario_flags_session;
    uint32_t status_flg_clean;
    int32_t  pos_x;
    int32_t  pos_y;
    int32_t  pos_z;
    int16_t  rot_y;
    int16_t  floor_idx;
    int16_t  ground_y;
    int16_t  stage_no;
    int16_t  room_no;
    int16_t  cam_id;
    int16_t  prev_room_cut;
    int16_t  prev_cut;
    int16_t  pl_hp;
    int16_t  pl_hp_max;
    uint16_t poison_flg;
    uint16_t countdown_secs;
    int8_t   player_poison_tick;
    int8_t   saved_costume_nibble;
    uint8_t  player_char_id;
    uint8_t  equip_item_id;
    uint8_t  equip_slot_idx;
    uint8_t  keep_files_flag;
    uint8_t  se_vol;
    uint8_t  bgm_vol;
    uint8_t  sound_mode;
    uint8_t  control_mode;
    uint8_t  partner_present;
    uint8_t  partner_char_id;
    uint8_t  partner_pad[2];
    int32_t  partner_pos_x;
    int32_t  partner_pos_y;
    int32_t  partner_pos_z;
    int16_t  partner_rot_y;
    int16_t  partner_hp;
    uint32_t reserved[8];
} Re2WorldSnapPayload;

/* =========================================================================
 * Thread-safe request state (UI/CLI thread <-> main_frame_tick game thread)
 * ========================================================================= */

static pthread_mutex_t g_ws_mu = PTHREAD_MUTEX_INITIALIZER;
static volatile int    g_ws_save_pending;
static char            g_ws_save_path[1024];
static int             g_ws_save_slot = -1;

static volatile int    g_ws_load_pending;
static volatile int    g_ws_hydrating;
static int             g_ws_load_slot = -1;
static char            g_ws_load_label[64];
static Re2WorldSnapPayload g_ws_staged_payload;

/* =========================================================================
 * CRC-32 & atomic file I/O helpers
 * ========================================================================= */

static uint32_t ws_crc32(const uint8_t *data, size_t len)
{
    uint32_t crc = 0xFFFFFFFFu;
    for (size_t i = 0; i < len; i++) {
        crc ^= data[i];
        for (int b = 0; b < 8; b++)
            crc = (crc >> 1) ^ (0xEDB88320u & (uint32_t)-(int32_t)(crc & 1u));
    }
    return ~crc;
}

static void ws_ensure_parent_dir(const char *path)
{
    char buf[1024];
    size_t len = strlen(path);
    if (len == 0 || len >= sizeof(buf))
        return;
    memcpy(buf, path, len + 1);
    for (char *p = buf + 1; *p; p++) {
        if (*p == '/' || *p == '\\') {
#ifdef _WIN32
            if (p == buf + 2 && buf[1] == ':')
                continue;
#endif
            char sep = *p;
            *p = 0;
#ifdef _WIN32
            _mkdir(buf);
#else
            mkdir(buf, 0777);
#endif
            *p = sep;
        }
    }
}

static int ws_atomic_write(const char *path, const uint8_t *data, size_t len)
{
    char tmp[1088];
    if (strlen(path) + 5 >= sizeof(tmp))
        return -1;
    snprintf(tmp, sizeof(tmp), "%s.tmp", path);
    ws_ensure_parent_dir(path);
    FILE *f = fopen(tmp, "wb");
    if (!f)
        return -1;
    if (fwrite(data, 1, len, f) != len || fflush(f) != 0) {
        fclose(f);
        remove(tmp);
        return -1;
    }
    if (fclose(f) != 0) {
        remove(tmp);
        return -1;
    }
#ifdef _WIN32
    if (!MoveFileExA(tmp, path, MOVEFILE_REPLACE_EXISTING)) {
        remove(tmp);
        return -1;
    }
#else
    if (rename(tmp, path) != 0) {
        unlink(tmp);
        return -1;
    }
#endif
    return 0;
}

static void ws_format_label(char out[32], uint8_t char_id, uint32_t status_flg,
                            uint32_t sys_flags, int16_t stage_no, int16_t room_no,
                            int16_t hp)
{
    const char *who = "Leon";
    const char *scen = (status_flg & WS_STATUS_SCENARIO_B) ? "B" : "A";
    if ((sys_flags & WS_SYS_EXTRA_MODE) && (sys_flags & WS_SYS_TOFU_MODE)) {
        who = "Tofu";
        scen = "";
    } else if ((sys_flags & WS_SYS_EXTRA_MODE) || char_id == WS_PL_ID_HUNK) {
        who = "Hunk";
        scen = "";
    } else if (char_id == WS_PL_ID_TOFU) {
        who = "Tofu";
        scen = "";
    } else if (status_flg & WS_STATUS_CLAIRE) {
        who = "Claire";
    }
    int st = (stage_no >= 0 && stage_no < 16) ? (stage_no + 1) : 0;
    int rm = (room_no >= 0 && room_no < 256) ? room_no : 0;
    if (scen[0])
        snprintf(out, 32, "%s %s R%X%02X HP %d", who, scen, st, rm, (int)hp);
    else
        snprintf(out, 32, "%s R%X%02X HP %d", who, st, rm, (int)hp);
}

/* =========================================================================
 * Public query & request APIs (called from UI / pc_savestate.c)
 * ========================================================================= */

int pc_worldsnap_in_gameplay(void)
{
    const Re2GameState *g = &g_game_state;
    uint32_t sf = (uint32_t)g->sys_flags;
    return ((sf & WS_SYS_IN_GAME) != 0u &&
            (sf & WS_SYS_DEMO_MODE) == 0u) ? 1 : 0;
}

int pc_worldsnap_load_pending(void) { return g_ws_load_pending; }
int pc_worldsnap_is_hydrating(void) { return g_ws_hydrating; }
void pc_worldsnap_set_in_gameplay(int in_gameplay) { (void)in_gameplay; }
int pc_worldsnap_poll_frame(void *scene_ctx, void *boot_ctx_buf) { (void)scene_ctx; (void)boot_ctx_buf; return 0; }
int pc_worldsnap_prepare_boot_jump(int32_t *out_level_id) { (void)out_level_id; return 0; }
int pc_worldsnap_on_level_boot(void) { return 0; }

int pc_worldsnap_request_save(const char *path, int slot, char *err_buf, size_t err_sz)
{
    if (!path || !path[0]) {
        if (err_buf) snprintf(err_buf, err_sz, "empty path");
        return -1;
    }
    if (!pc_worldsnap_in_gameplay()) {
        if (err_buf) snprintf(err_buf, err_sz, "enter gameplay before saving");
        return -1;
    }
    pthread_mutex_lock(&g_ws_mu);
    snprintf(g_ws_save_path, sizeof(g_ws_save_path), "%s", path);
    g_ws_save_slot = slot;
    g_ws_save_pending = 1;
    pthread_mutex_unlock(&g_ws_mu);
    return 0;
}

int pc_worldsnap_request_load(const char *path, int slot, char *err_buf, size_t err_sz)
{
    if (!path || !path[0]) {
        if (err_buf) snprintf(err_buf, err_sz, "empty path");
        return -1;
    }
    FILE *f = fopen(path, "rb");
    if (!f) {
        if (err_buf) snprintf(err_buf, err_sz, "not found");
        return -1;
    }
    pc_worldsnap_hdr_t hdr;
    if (fread(&hdr, 1, sizeof(hdr), f) != sizeof(hdr)) {
        fclose(f);
        if (err_buf) snprintf(err_buf, err_sz, "truncated header");
        return -1;
    }
    if (memcmp(hdr.magic, PC_WORLDSNAP_MAGIC, 8) != 0) {
        fclose(f);
        if (err_buf) snprintf(err_buf, err_sz, "not a world snapshot");
        return -1;
    }
    if (hdr.version != PC_WORLDSNAP_VERSION) {
        fclose(f);
        if (err_buf) snprintf(err_buf, err_sz, "unsupported snapshot version %u", hdr.version);
        return -1;
    }
    if (hdr.payload_len != sizeof(Re2WorldSnapPayload)) {
        fclose(f);
        if (err_buf) snprintf(err_buf, err_sz, "incompatible snapshot payload size (%u vs %zu)",
                              hdr.payload_len, sizeof(Re2WorldSnapPayload));
        return -1;
    }
    Re2WorldSnapPayload payload;
    if (fread(&payload, 1, sizeof(payload), f) != sizeof(payload)) {
        fclose(f);
        if (err_buf) snprintf(err_buf, err_sz, "truncated payload");
        return -1;
    }
    fclose(f);

    if (ws_crc32((const uint8_t *)&payload, sizeof(payload)) != hdr.payload_crc32) {
        if (err_buf) snprintf(err_buf, err_sz, "CRC-32 mismatch (corrupted file)");
        return -1;
    }
    if (payload.payload_magic != RE2_WS_PAYLOAD_MAGIC ||
        payload.payload_ver != RE2_WS_PAYLOAD_VERSION) {
        if (err_buf) snprintf(err_buf, err_sz, "unrecognized RE2 snapshot payload");
        return -1;
    }
    if (payload.stage_no < 0 || payload.stage_no >= 16 ||
        payload.room_no < 0 || payload.room_no >= 64) {
        if (err_buf) snprintf(err_buf, err_sz, "invalid stage/room (%d/%d)",
                              payload.stage_no, payload.room_no);
        return -1;
    }

    hdr.level_name[sizeof(hdr.level_name) - 1] = '\0';
    pthread_mutex_lock(&g_ws_mu);
    g_ws_staged_payload = payload;
    g_ws_load_slot = slot;
    snprintf(g_ws_load_label, sizeof(g_ws_load_label), "%s", hdr.level_name);
    g_ws_load_pending = 1;
    pthread_mutex_unlock(&g_ws_mu);
    return 0;
}

/* =========================================================================
 * Save execution (runs cleanly at top of main_frame_tick, outside Task 0/1)
 * ========================================================================= */

static void ws_do_save_now(const char *path, int slot)
{
    const Re2GameState *g = &g_game_state;
    if (!pc_worldsnap_in_gameplay()) {
        char msg[256];
        if (slot >= 0)
            snprintf(msg, sizeof(msg), "Save Slot %d failed: enter gameplay first", slot);
        else
            snprintf(msg, sizeof(msg), "Save failed: enter gameplay first");
        pc_savestate_post_result(1, msg);
        return;
    }

    Re2WorldSnapPayload pl;
    memset(&pl, 0, sizeof(pl));
    pl.payload_magic = RE2_WS_PAYLOAD_MAGIC;
    pl.payload_ver   = RE2_WS_PAYLOAD_VERSION;

    /* Snapshot the 0x6EC-byte Capcom SaveData block non-destructively. */
    memcpy(pl.save_data, g_save_data_buf, RE2_SAVE_DATA_BYTES);

    /* Apply the exact fields saveui_pack_game_state() packs into save_data,
     * operating on our temporary copy so live g_game_state is untouched. */
    {
        /* Offsets relative to g_save_data_buf (+0x21280 in Re2GameState): */
        const size_t base = 0x21280u;
        uint32_t cur_ret = (uint32_t)n64_sched_wait_retrace(-1);
        int32_t accum = g->accum_frames;
        if (!(g->sys_flags & 0x00000004)) {
            accum += (int32_t)(cur_ret - (uint32_t)g->start_frame);
        } else {
            accum = 0;
        }
        uint32_t packed_status = ((uint32_t)g->status_flg & ~WS_STATUS_TRANSIENT_MASK);
        if ((uint32_t)g->sys_flags & WS_SYS_ARRANGE_MODE)
            packed_status |= WS_STATUS_ARRANGE_MODE;

        int16_t px16 = (int16_t)g->player_pos_x.w;
        int16_t py16 = (int16_t)g->player_pos_y.w;
        int16_t pz16 = (int16_t)g->player_pos_z.w;
        uint16_t ry16 = g->pl_rot_y;
        uint16_t hp16 = (uint16_t)g->pl_hp;
        uint16_t pois16 = g->poison_flg;
        uint8_t  ptick8 = (uint8_t)g->player_poison_tick;

        memcpy(pl.save_data + (0x21480u - base), &accum, 4);
        pl.save_data[0x21489u - base] = g->sound_mode;
        pl.save_data[0x2148Au - base] = g->player_char_id;
        pl.save_data[0x2148Cu - base] = g_snd_se_master_vol;
        pl.save_data[0x2148Du - base] = g_snd_bgm_master_vol;
        pl.save_data[0x2148Eu - base] = g_pad_control_scheme;
        pl.save_data[0x2148Fu - base] = ptick8;
        memcpy(pl.save_data + (0x21490u - base), &pois16, 2);
        memcpy(pl.save_data + (0x21494u - base), &packed_status, 4);
        pl.save_data[0x21498u - base] = g_stat_work.equip_item_id;
        pl.save_data[0x21499u - base] = g_stat_work.equip_slot_idx;
        memcpy(pl.save_data + (0x2149Au - base), &hp16, 2);
        memcpy(pl.save_data + (0x214A2u - base), &px16, 2);
        memcpy(pl.save_data + (0x214A4u - base), &py16, 2);
        memcpy(pl.save_data + (0x214A6u - base), &pz16, 2);
        memcpy(pl.save_data + (0x2195Cu - base), &ry16, 2);

        pl.status_flg_clean = packed_status;
    }

    pl.sys_flags_session      = (uint32_t)g->sys_flags & WS_SYS_SESSION_MASK;
    pl.scenario_flags_session = (uint32_t)g->scenario_flags & WS_SCEN_SESSION_MASK;
    pl.pos_x                  = g->player_pos_x.w;
    pl.pos_y                  = g->player_pos_y.w;
    pl.pos_z                  = g->player_pos_z.w;
    pl.rot_y                  = (int16_t)g->pl_rot_y;
    pl.floor_idx              = (int16_t)g->player_floor_idx;
    pl.ground_y               = g->player_ground_y;
    pl.stage_no               = g->stage_no;
    pl.room_no                = g->room_no;
    pl.cam_id                 = g->cam_id;
    pl.prev_room_cut          = g->prev_room_cut;
    pl.prev_cut               = g->prev_cut;
    pl.pl_hp                  = g->pl_hp;
    pl.pl_hp_max              = (int16_t)(g->pl_hp_max ? g->pl_hp_max : (g->player_char_id == WS_PL_ID_TOFU ? 400 : 200));
    pl.poison_flg             = g->poison_flg;
    /* countdown_secs lives at +0x2160E inside g_game_state */
    memcpy(&pl.countdown_secs, ((const uint8_t *)g) + 0x2160Eu, 2);
    pl.player_poison_tick     = g->player_poison_tick;
    pl.saved_costume_nibble   = g_gameloop_saved_costume_nibble;
    pl.player_char_id         = g->player_char_id;
    pl.equip_item_id          = g_stat_work.equip_item_id;
    pl.equip_slot_idx         = g_stat_work.equip_slot_idx;
    pl.keep_files_flag        = g_title_keep_files_flag;
    pl.se_vol                 = g_snd_se_master_vol;
    pl.bgm_vol                = g_snd_bgm_master_vol;
    pl.sound_mode             = g->sound_mode;
    pl.control_mode           = g_pad_control_scheme;

    /* Partner transform if active (validate guest 32-bit KSEG0 address before translating) */
    uint32_t pt_guest = (uint32_t)g_game_state_hi.partner_actor;
    if (pt_guest >= 0x80000000u && pt_guest < 0x80800000u) {
        Re2Actor *pt = (Re2Actor *)RE2_PTR_GET(g_game_state_hi.partner_actor, void);
        if (pt && (pt->be_flg & BE_FLAG_ALIVE)) {
            pl.partner_present = 1;
            pl.partner_char_id = pt->id;
            pl.partner_pos_x   = pt->pos_x.w;
            pl.partner_pos_y   = pt->pos_y.w;
            pl.partner_pos_z   = pt->pos_z.w;
            pl.partner_rot_y   = pt->rot_y.s;
            pl.partner_hp      = pt->hp;
        }
    }

    pc_worldsnap_hdr_t hdr;
    memset(&hdr, 0, sizeof(hdr));
    memcpy(hdr.magic, PC_WORLDSNAP_MAGIC, 8);
    hdr.version         = PC_WORLDSNAP_VERSION;
    hdr.level_id        = (uint32_t)(pl.stage_no >= 0 && pl.stage_no < 16 ? pl.stage_no : 0);
    {
        int32_t acc = 0;
        memcpy(&acc, pl.save_data + (0x21480u - 0x21280u), 4);
        hdr.game_time_ms = (acc > 0) ? (uint32_t)(((uint64_t)acc * 1000ull) / 60ull) : 0u;
    }
    hdr.cur_frame       = (uint32_t)n64_sched_wait_retrace(-1);
    hdr.player_hp       = (uint16_t)(pl.pl_hp > 0 ? pl.pl_hp : 0);
    hdr.player_max_hp   = (uint16_t)(pl.pl_hp_max > 0 ? pl.pl_hp_max : 200);
    hdr.treasures_found = g->save_count;
    hdr.active_things   = (uint16_t)(((pl.stage_no & 0xF) << 8) | (pl.room_no & 0xFF));
    hdr.payload_len     = (uint32_t)sizeof(pl);
    hdr.payload_crc32   = ws_crc32((const uint8_t *)&pl, sizeof(pl));
    ws_format_label(hdr.level_name, pl.player_char_id, pl.status_flg_clean,
                    pl.sys_flags_session, pl.stage_no, pl.room_no, pl.pl_hp);

    uint8_t file_buf[sizeof(hdr) + sizeof(pl)];
    memcpy(file_buf, &hdr, sizeof(hdr));
    memcpy(file_buf + sizeof(hdr), &pl, sizeof(pl));

    char msg[256];
    if (ws_atomic_write(path, file_buf, sizeof(file_buf)) != 0) {
        if (slot >= 0)
            snprintf(msg, sizeof(msg), "Save Slot %d failed: write error", slot);
        else
            snprintf(msg, sizeof(msg), "Save failed: write error");
        pc_savestate_post_result(1, msg);
        return;
    }

    fprintf(stderr, "[pc_worldsnap] SAVED %s (%zu B, %s)\n", path, sizeof(file_buf), hdr.level_name);
    if (slot >= 0)
        snprintf(msg, sizeof(msg), "Saved Slot %d (%s)", slot, hdr.level_name);
    else
        snprintf(msg, sizeof(msg), "Saved state (%s)", hdr.level_name);
    pc_savestate_post_result(0, msg);
}

/* =========================================================================
 * Load execution (runs at top of main_frame_tick, mirrors main_reset_to_title)
 * ========================================================================= */

static int ws_boot_ready(void)
{
    /* Wait until main_boot_sequence_task has finished asset_tag_load_table()
     * and loaded g_font_atlas_tex (g_font_atlas_tex[1] == pitch != 0). */
    return (((uint32_t)g_game_state.sys_flags & WS_SYS_INITIALIZED) != 0u &&
            g_font_atlas_tex[1] != 0u) ? 1 : 0;
}

int pc_worldsnap_poll_tick(void)
{
    if (g_ws_save_pending) {
        char path[1024];
        int slot;
        pthread_mutex_lock(&g_ws_mu);
        snprintf(path, sizeof(path), "%s", g_ws_save_path);
        slot = g_ws_save_slot;
        g_ws_save_pending = 0;
        pthread_mutex_unlock(&g_ws_mu);
        ws_do_save_now(path, slot);
    }

    if (g_ws_load_pending && ws_boot_ready()) {
        Re2WorldSnapPayload pl;
        pthread_mutex_lock(&g_ws_mu);
        pl = g_ws_staged_payload;
        g_ws_load_pending = 0;
        g_ws_hydrating = 1;
        pthread_mutex_unlock(&g_ws_mu);

        /* Clean teardown mirroring main_reset_to_title() — safe from gameplay,
         * Status/Inventory, Pause, Title Screen, Demo, or Game Over. */
        g_game_state.pad_repeat = 0;
        n64_sched_set_audio_pause(0);
        n64_sched_set_vi_swap_enable(1);
        sndmgr_set_bgm_paused(1);
        g_fmvplay_display_mode = 0;
        n64_sched_wait_gfx_task1(0);
        n64_sched_wait_retrace(0);
        fade_set_bg_clear_mode(2, 1);
        task_kill(0);
        task_kill(1);
        bgm_ctrl_stop_all_and_unload();
        bgm_ctrl_reset_channels_and_mode();
        main_reset_global_game_state();
        g_letterbox_bar_height = 0;
        font_reset_sprite_pools();
        esprnd_reset_quad_cursor();
        g_zlib_heap_base = 0;
        g_pad_menu_mode_stack = 0;
        g_screen_fade_ctrl.logic_paused = 0;
        g_screen_fade_ctrl.fade_state = 0;
        g_screen_fade_ctrl.vi_hold_flag = 0;
        g_screen_fade_ctrl.demo_fast_fade = 0;
        g_stat_work_screen_mode = 0;
        g_screen_overlay_mode = 2;
        g_cam_cut_pending_flag = 0;
        g_main_cached_bg0_id = -1;
        g_main_cached_bg1_id = -1;
        g_main_active_bg_id = -1;
        g_main_queued_bg_id = 0;
        g_gfx_bg_redraw_flag = 1;
        g_gameloop_ctrl.mode_req = 0;
        g_gameloop_ctrl.saved_stop_flg = 0;
        g_gameloop_ctrl.light_type = 0;

        /* Hydrate Capcom SaveData + session flags before spawning gameplay. */
        memcpy(g_save_data_buf, pl.save_data, RE2_SAVE_DATA_BYTES);

        g_game_state.status_flg = (s32)pl.status_flg_clean;
        {
            uint32_t sf = (uint32_t)g_game_state.sys_flags;
            sf &= ~(WS_SYS_NEW_GAME | WS_SYS_DEMO_MODE | WS_SYS_RESET_TITLE | WS_SYS_SESSION_MASK);
            sf |= WS_SYS_INITIALIZED | (pl.sys_flags_session & WS_SYS_SESSION_MASK);
            if (pl.status_flg_clean & WS_STATUS_ARRANGE_MODE)
                sf |= WS_SYS_ARRANGE_MODE;
            g_game_state.sys_flags = (s32)sf;
        }
        g_game_state.scenario_flags = (s32)(pl.scenario_flags_session & WS_SCEN_SESSION_MASK);

        /* Mirror saveui_unpack_game_state() */
        bgm_ctrl_set_stereo_mode(pl.sound_mode);
        g_stat_work.equip_item_id  = pl.equip_item_id;
        g_stat_work.equip_slot_idx = pl.equip_slot_idx;
        g_game_state.pl_hp              = pl.pl_hp;
        g_game_state.player_poison_tick = pl.player_poison_tick;
        g_game_state.poison_flg         = pl.poison_flg;
        g_snd_se_master_vol             = pl.se_vol;
        g_snd_bgm_master_vol            = pl.bgm_vol;
        se_bank_apply_master_volume(1);
        g_game_state.sound_mode         = pl.sound_mode;
        g_pad_control_scheme            = pl.control_mode;
        g_gameloop_saved_costume_nibble = pl.saved_costume_nibble;
        g_title_keep_files_flag         = pl.keep_files_flag;

        /* Spawn gameloop_main_entry (mode 7) cleanly on Task 0. */
        mode_ovl_load_and_spawn(0, 7);
        pc_savestate_notify_post_load();
        return 1;
    }

    return 0;
}

/* Called at the end of title_init_game_session() once rdt_room_load_all() and
 * pl_init_model_and_state() have booted the target room and player actor. */
void pc_worldsnap_on_session_ready(void)
{
    if (!g_ws_hydrating)
        return;

    Re2WorldSnapPayload pl;
    int slot;
    char label[64];
    pthread_mutex_lock(&g_ws_mu);
    pl = g_ws_staged_payload;
    slot = g_ws_load_slot;
    snprintf(label, sizeof(label), "%s", g_ws_load_label);
    g_ws_hydrating = 0;
    pthread_mutex_unlock(&g_ws_mu);

    Re2GameState *g = &g_game_state;
    g->player_pos_x.w = pl.pos_x;
    g->pl_col_x       = (s16)pl.pos_x;
    g->pl_prev_x      = (s16)pl.pos_x;
    g->player_pos_y.w = pl.pos_y;
    g->pl_prev_y      = (s16)pl.pos_y;
    g->player_pos_z.w = pl.pos_z;
    g->pl_col_z       = (s16)pl.pos_z;
    g->pl_prev_z      = (s16)pl.pos_z;
    g->pl_rot_y       = (u16)pl.rot_y;
    g->player_floor_idx = (u8)pl.floor_idx;
    g->player_ground_y  = pl.ground_y;
    g->pl_hp          = pl.pl_hp;
    g->pl_hp_max      = (u16)pl.pl_hp_max;
    g->poison_flg     = pl.poison_flg;
    g->player_poison_tick = pl.player_poison_tick;
    g->prev_room_cut  = pl.prev_room_cut;
    g->prev_cut       = pl.prev_cut;
    g->cam_id         = pl.cam_id;
    memcpy(((uint8_t *)g) + 0x2160Eu, &pl.countdown_secs, 2);
    g->scenario_flags = (s32)((((uint32_t)g->scenario_flags) & ~WS_SCEN_SESSION_MASK) |
                              (pl.scenario_flags_session & WS_SCEN_SESSION_MASK));

    /* Clear SYS_FLAG_MENU_PENDING (0x40) that title_init_game_session() sets for
     * prologue_seq (Task 1), since we skipped spawning prologue_seq on hydration. */
    g->status_flg &= ~(s32)(WS_STATUS_MENU_PENDING | WS_STATUS_OPEN_MENU_REQ);

    /* Restore partner transform if the room spawned a partner actor */
    if (pl.partner_present) {
        uint32_t pt_guest = (uint32_t)g_game_state_hi.partner_actor;
        if (pt_guest >= 0x80000000u && pt_guest < 0x80800000u) {
            Re2Actor *pt = (Re2Actor *)RE2_PTR_GET(g_game_state_hi.partner_actor, void);
            if (pt && (pt->be_flg & BE_FLAG_ALIVE)) {
                pt->pos_x.w = pl.partner_pos_x;
                pt->pos_y.w = pl.partner_pos_y;
                pt->pos_z.w = pl.partner_pos_z;
                pt->rot_y.s = pl.partner_rot_y;
                pt->hp      = pl.partner_hp;
            }
        }
    }

    camutil_switch_camera_cut(pl.cam_id);
    camutil_check_camera_zones(1);

    fprintf(stderr, "[pc_worldsnap] LOADED (%s, pos=(%d,%d,%d) rot=%d cam=%d)\n",
            label, pl.pos_x, pl.pos_y, pl.pos_z, (int)pl.rot_y, (int)pl.cam_id);
    char msg[256];
    if (slot >= 0)
        snprintf(msg, sizeof(msg), "Loaded Slot %d (%s)", slot, label);
    else
        snprintf(msg, sizeof(msg), "Loaded state (%s)", label);
    pc_savestate_post_result(0, msg);
}
