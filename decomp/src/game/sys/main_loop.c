/* game/sys/main_loop.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define MAIN_SYS_FLAG_INITIALIZED       0x40
#define MAIN_SYS_FLAG_VI_HOLD           0x200
#define MAIN_SYS_FLAG_RESET_TITLE       0x1000
#define MAIN_SYS_FLAG_HIDE_LETTERBOX    0x4000
#define MAIN_SYS_FLAG_FLASH_FADE        0x10000
#define MAIN_SYS_FLAG_FAST_FADE         0x02000000
#define MAIN_SYS_FLAG_PAUSE_BLOCK       0x02202200
#define MAIN_SYS_FLAG_IN_GAME           0x40000000
#define MAIN_SYS_FLAGS_PRESERVE_MASK    0xD9
#define MAIN_SYS_B_NO_PAUSE             0x01000000
#define MAIN_STATUS_LETTERBOX_ACTIVE    0x10
#define MAIN_STATUS_PAUSE_BLOCK         0x00100010
#define MAIN_STATUS_CAM_CUT_CHANGED     0x100000
#define MAIN_STATUS_CLEAR_PER_FRAME     0x00300000

#define MAIN_PAUSE_TEXT_X               135
#define MAIN_PAUSE_TEXT_Y               107
#define MAIN_PAUSE_TEXT_FLAG            0x4000
#define MAIN_PAD_BTN_PAUSE_RESUME       0x800
#define MAIN_RUMBLE_PROBE_INTERVAL      61
#define MAIN_FLASH_FADE_LEVEL           31
#define MAIN_FLASH_FADE_COLOR           0x08080800
#define MAIN_FLASH_FADE_CH0_COLOR       0x08080810
#define MAIN_DEFAULT_MASTER_VOL         100
#define MAIN_VIEWPORT_WH_320X240        0x014000F0
#define MAIN_CLEAR_FB_WIDTH             0x400
#define MAIN_CLEAR_FB_HEIGHT            0x200
#define MAIN_FONT_ATLAS_WORK_OFS        0xF400
#define MAIN_FONT_ATLAS_ROM_ID          5331
#define MAIN_RSP_STAGE_IDLE             10
#define MAIN_REF_SCREEN_W_D             320.0
#define MAIN_REF_SCREEN_H_D             240.0
#define MAIN_RAM_SIZE_8MB_LIMIT         0x7FFFFF
#define MAIN_BG_BOTTOM_STRIP_ROWS       50
#define MAIN_BG_BLACK_STRIP_PACKED      0x0000000000010001ULL
#define MAIN_BG_ROM_DUAL_LAYER_A_Z      0x1113
#define MAIN_BG_ROM_DUAL_LAYER_B_Z      0x14AB
#define MAIN_ZBUF_CLEAR_PATTERN         0xFFFDFFFDFFFDFFFDULL
#define MAIN_SIGN_BIT_SHIFT             31
#define MAIN_LETTERBOX_ALPHA_MAX        0xF0
#define MAIN_LETTERBOX_ALPHA_STEP       0x10
#define MAIN_RESET_CLEAR_REGION_BYTES   0x1FC4
#define MAIN_PAD_INIT_STATE             0xFFFF0000
#define MAIN_SCREEN_CENTER_X            160
#define MAIN_SCREEN_CENTER_Y            120

typedef struct {
    u8 pad[0x1825C];
    s16 reset_flag;
} MainResetGameState;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x10];
    Gfx gfx0[1];
    u8 pad18[0x181E8];
    F5_PTR_CELL(Gfx) dl_3d_cur;
    F5_PTR_CELL(Gfx) dl_ovl0_cur;
    F5_PTR_CELL(Gfx) dl_ovl1_cur;
    u8 pad1820C[2];
    u8 pad_hi;
    u8 pad_lo;
    u8 pad18210[0x182C];
    u32 sys_flags;
    u8 pad19A40[0x1C];
    u32 status_flags;
    u32 sys_flags_b;
} MainTickGameState;
typedef struct {
    u8 pad0[0xF];
    u8 vi_hold_flag;
    s16 ch0_level;
    u8 pad12[0xA];
    u8 ch0_tile_buf[0xB0];
    u8 pause_step;
    u8 padCD;
    u8 pause_req;
    u16 pause_pad_cur;
    u16 pause_pad_trg;
} MainTickFadeCtrl;
typedef struct {
    u8 pad0[0x18538];
    s8 fb_toggle;
    s8 sound_mode;
    u8 pad1[0x1502];
    u32 sys_flags;
    u8 pad2[0x7F22];
    s8 game_config_flags;
} MainInitGameState;
typedef struct {
    u8 pad0[0xC0];
    s32 viewport_xy;
    s32 viewport_wh;
    u8 padC8[2];
    s8 default_ctrl_mode;
} MainInitFadeCtrl;
typedef struct {
    u8 pad0[8];
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} FadeTilePrim;
typedef struct {
    u8 pad0[0xC];
    FadeTilePrim sub[2];
} FadeChannelTiles;
typedef struct {
    u8 pad0[0x10];
    FadeChannelTiles arr[4];
    u8 padC0[0xD];
    u8 intro_done_flag;
} MainBootFadeCtrl;
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flags;
} MainBootGameState;
typedef struct MainVideoModeEntry {
    s32 width;
    s32 height;
    s32 crop_l;
    s32 crop_r;
    s32 crop_t;
    s32 crop_b;
    s32 vi_h0;
    s32 vi_h1;
    s32 vi_v0;
    s32 vi_v1;
} MainVideoModeEntry;
typedef struct {
    u8 pad00[0x215F8];
    s16 stage;
    s16 room;
    s16 cut;
} MainBgQueueGameState;
typedef struct {
    u8 pad00[0xC8];
    u8 bg_clear_mode;
} MainBgQueueFadeCtrl;
typedef struct {
    u8 pad0[0x18290];
    s32 zone_list_ptr;
    u8 pad1[0x19A5C - 0x18294];
    s32 status_flags;
    u8 pad2[0x215FC - 0x19A60];
    s16 cut;
    u8 pad3[2];
    s16 prev_cut;
} MainCamCutGameState;
typedef struct {
    u8 pad0[0x18538];
    u8 fb_toggle;
    u8 pad18539[0x19A3C - 0x18539];
    u32 sys_flags;
} MainSubmitGameState;
typedef struct {
    u8 pad0[0xE];
    u8 retrace_interval;
    u8 vi_hold_flag;
} MainSubmitFadeCtrl;
typedef struct {
    u8 pad0[0x19A3C];
    s32 sys_flags;
} FadeStartGameState;
typedef struct {
    s16 level;
    s16 step;
    u8 blend_mode;
    u8 mask_r;
    u8 mask_g;
    u8 mask_b;
    u8 priority;
    u8 pad9[0x23];
} FadeChannelWork;
typedef struct { u8 pad0[0x18538]; u8 fb_toggle; } FadeRectGameState;
typedef struct {
    u32 tag;
    union {
        s32 color_code;
        struct {
            u8 rgb_pad[3];
            u8 prim_code;
        } b;
    } c;
    union {
        u16 h[4];
        u32 w[2];
    } rect;
} FadeRectTile;
typedef struct {
    s16 level;
    u8 pad2[0xA];
    FadeRectTile tiles[2];
} FadeRectSlot;
typedef struct FadeStopChannelElem { u8 pad_0[0x10]; s16 level; u8 pad_end[0x1A]; } FadeStopChannelElem;
typedef struct FadeQueryChannelElem { u8 pad_0[0x10]; s16 level; u8 pad_end[0x1A]; } FadeQueryChannelElem;
typedef struct {
    u8 pad0[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad8[0x18];
} FadeDrawPrim;
typedef struct {
    u16 level;
    u16 step;
    u8 blend_mode;
    u8 mask_r;
    u8 mask_g;
    u8 mask_b;
    u8 pad8[4];
    FadeDrawPrim prim;
} FadeDrawChannel;
typedef struct {
    u8 pad0[0x10];
    FadeDrawChannel entries[4];
    u8 padC0[8];
    u8 bg_clear_mode;
    u8 letterbox_alpha;
} FadeUpdateCtrl;
typedef struct {
    u8 pad0[0x18208];
    F5_PTR_CELL(Gfx) dl_ovl1_cur;
    u8 pad1820C[0x1830];
    s32 sys_flags;
    u8 pad19A40[0x1C];
    s32 status_flags;
} FadeUpdateGameState;
typedef struct {
    u8 pad0[0x208];
    F5_PTR_CELL(Gfx) dl_ovl1_cur;
} MainGameStateHi;
typedef struct {
    u8 pad0[7];
    u8 alpha;
    u8 pad8[0x18];
} FadeLetterboxTile;
typedef struct {
    u8 pad0[0x1820C]; s32 pad_cur; u8 pad18210[0x20]; s32 pad_prev;
    u8 pad18234[0x1808]; s32 sys_flags; u8 pad19A40[0x1C]; u8 clear_region[0x1FC4];
    u8 pad1BA20[0x5A6E]; u8 control_mode; u8 pad2148F[0x16F]; s16 prev_room_cut; s16 prev_cut;
    u8 pad21602[0x360]; u8 game_config_flags;
} MainResetStateLayout;
typedef struct { s16 level; u8 pad2[0x2A]; } FadeResetChannel;
typedef struct { u8 pad0[0x10]; FadeResetChannel entries[4]; u8 padC0[0xA]; u8 default_ctrl_mode; } MainResetFadeCtrl;
typedef struct {
    u16 x;
    u16 y;
} Pt16;

extern volatile s32 g_zlib_heap_base;
extern u8 g_letterbox_bar_height;
extern s32 k_str_paused;
extern Gfx g_gfx_overlay_dl_buf_a[];
extern Gfx g_gfx_overlay_dl_buf_b[];
extern s32 g_main_arena_free_bytes;
extern s32 g_main_dl_3d_peak_len;
extern s32 g_main_dl_ovl0_peak_len;
extern s32 g_main_dl_ovl1_peak_len;
extern s32 g_pad_rumble_active_flag;
extern s32 g_pad_rumble_stop_req;
extern s32 g_pad_rumble_probe_timer;
extern u32 g_fade_ch0_color;
extern u8 g_pad_skip_update_flag;
extern u8 g_n64_sched_rumble_duty[2];
extern u8 g_gameloop_ctrl;
extern u8 g_snd_se_master_vol;
extern u8 g_snd_bgm_master_vol;
extern F5_PTR_CELL(u8) g_arena_asset_work_buf;
extern s32 g_font_atlas_tex;
extern u8 g_gfx_cur_fb_idx;
extern s32 g_gfx_fb_addr_0;
extern s32 g_n64_sched_gfx_task1_done_cnt;
extern f32 g_main_screen_scale_x;
extern f32 g_main_screen_scale_y;
extern MainVideoModeEntry g_gfx_video_mode_table[];
extern u32 g_gfx_fb_width;
extern u32 g_gfx_fb_height;
extern s32 g_main_queued_video_mode;
extern s32 g_main_bg_zbuf_clear_req;
extern s32 g_main_bg_layout_reset_req;
extern u32 g_os_mem_size;
extern s32 g_main_bg_decode_enable;
extern s32 g_main_bg_zbuf_enable;
extern s32 g_main_cached_bg0_id;
extern s32 g_main_cached_bg1_id;
extern s32 g_main_cached_bg0_mode;
extern s32 g_main_cached_bg1_mode;
extern s32 g_main_bg_cache_toggle;
extern u8 g_cam_cut_pending_flag;
extern s32 g_main_active_bg_id;
extern s32 g_main_active_video_mode;
extern u32 g_gfx_bg_color_buf_0;
extern u32 g_gfx_bg_color_buf_1;
extern u32 g_gfx_bg_zbuf_scratch_addr;
extern u32 g_gfx_zbuf_addr;
extern u32 g_n64_sched_vi_width;
extern u32 g_n64_sched_vi_height;
extern F5_PTR_CELL(F5_PTR_CELL(u16)) k_camutil_room_bg_rom_id_ptrs[];
extern s32 g_main_last_vi_tick;
extern s32 g_main_frame_vi_delta;
extern s32 g_mpeg_last_fb_addr;
extern s32 g_n64_sched_audio_deferred_ticks;
extern s32 g_n64_sched_retrace_count;
extern s32 g_n64_sched_audio_tick_mq;
extern volatile s32 g_fmvplay_display_mode;
extern MainGameStateHi g_game_state_hi;
extern FadeLetterboxTile g_fade_letterbox_tiles[2];

extern void font_reset_sprite_pools(void);
extern s32 mode_ovl_load_and_spawn(s32, s32);
extern void task_kill(s32);
extern s32 n64_sched_wait_retrace(s32);
extern s32 n64_sched_wait_gfx_task1(s32);
extern void bgm_ctrl_reset_channels_and_mode(void);
extern void bgm_ctrl_stop_all_and_unload(void);
extern void esprnd_reset_quad_cursor(void);
extern void rom_voice_update(void);
extern void prim_reset_rdp_cache(void);
extern s32 msg_printf_large(s32, s32, s32, s32, void *, ...);
extern void msg_update_all(void);
extern void task_sched_tick(void);
extern void pad_ctrl_update_state(void);
extern void n64_sched_set_vi_swap_enable(s32);
extern void n64_sched_wait_fb_swap(void);
extern void sndmgr_set_bgm_paused(s32);
extern void sipak_request_motor_probe(s32);
extern void sipak_request_motor_stop(s32);
extern s32 arena_get_free_bytes(void);
extern void rom_voice_reset(void);
extern void gfx_cam_init(void);
extern void font_init_sprite_pools(void);
extern void task_sched_init(void);
extern void se_bank_apply_master_volume(s32);
extern void bgm_ctrl_clear_bank_slots(void);
extern void esprnd_init_quad_pool(void);
extern void task_exit(void);
extern void boot_intro_logo_sequence(void);
extern void asset_tag_load_table(void);
extern void prim_set_rgb0_tile(void *, s32, s32, s32);
extern void *prim_load_rom_tex(void *, void *, u16, s32);
extern void mode_ovl_load_and_chain(s32);
extern void task_sleep(s32);
extern void bgm_ctrl_init_sound_engine(void);
extern void camutil_clear_framebuffers(void);
extern s32 os_disable_interrupts(void);
extern void n64_sched_request_fb_swap(void *);
void camutil_load_room_bg_image(void);
void gfx_set_video_mode(s32);
void gfx_set_active_bg_image(u32);
void jpeg_decode_rom_bg(u32, s32);
void bg_mask_rasterize_zbuf(u32);
extern void gfx_build_main_3d_task(void);
extern void n64_sched_prof_mark(s32, s32, s32);
extern void n64_sched_dispatch_rsp_task(void);
extern void *camutil_find_zone_list_for_cam(s32);
extern s32 osSendMesg(void *, s32, s32);
extern void osViBlack(s32);
extern void gfx_build_overlay_2d_task(void);
extern void gfx_build_bg_zbuf_task(void);
extern void gfx_build_bg_color_task(void);
extern void mode_ovl_load_and_call(s32);
extern void sndmgr_flush_sfx_queue(void);
extern void camutil_zero_words(void *, s32);
extern f32 __cosf(f32);
extern f32 __sinf(f32);
extern void re2_memset(void *, s32, s32);
typedef void (*MainRspStageCallbackFn)(void);
extern u8 g_game_state[];
extern u8 g_screen_fade_ctrl[];
extern u8 g_fade_channels[];
extern s32 g_gfx_bg_redraw_flag;
extern u32 g_gfx_fb_addr_1;
extern u32 g_main_queued_bg_id;
extern volatile u8 g_main_rsp_stage_cur;
extern volatile s32 g_n64_sched_frame_submit_cnt;
extern u8 g_n64_sched_task_states[];
extern void n64_sched_wait_gfx_task2(s32);
extern void n64_sched_wait_gfx_task3(s32);
extern void os_enable_interrupts(s32);
extern Gfx *prim_draw_tile(Gfx *, void *);
extern void task_spawn(s32, void (*)(void));
void main_boot_sequence_task(void);
void main_submit_frame_and_swap(void);
void fade_set_bg_clear_mode(s8 mode, s16 param);
void fade_set_channel_rect(s32 ch_idx, s16 level, s32 color, u16 *rect);
u32 fade_is_channel_done(s32 ch_idx);
void fade_update_and_draw_all(void);
void main_reset_global_game_state(void);

void main_reset_to_title(void) {
    ((MainResetGameState *)g_game_state)->reset_flag = 0;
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
    mode_ovl_load_and_spawn(0, 1);
}

void main_frame_tick(void) {

    MainTickGameState *g = (MainTickGameState *)g_game_state;
    MainTickFadeCtrl *e = (MainTickFadeCtrl *)g_screen_fade_ctrl;
    Gfx *p0 = g->gfx0;
    Gfx *p1;
    Gfx *p2;
    s32 n;

    n = F5_PTR_GET(g->dl_3d_cur, Gfx) - p0;
    if (g_main_dl_3d_peak_len < n) {
        g_main_dl_3d_peak_len = n;
    }
    p1 = g_gfx_overlay_dl_buf_a;
    n = F5_PTR_GET(g->dl_ovl0_cur, Gfx) - p1;
    if (g_main_dl_ovl0_peak_len < n) {
        g_main_dl_ovl0_peak_len = n;
    }
    p2 = g_gfx_overlay_dl_buf_b;
    n = F5_PTR_GET(g->dl_ovl1_cur, Gfx) - p2;
    if (g_main_dl_ovl1_peak_len < n) {
        g_main_dl_ovl1_peak_len = n;
    }
    F5_PTR_SET(g->dl_3d_cur, Gfx, p0);
    F5_PTR_SET(g->dl_ovl0_cur, Gfx, p1);
    F5_PTR_SET(g->dl_ovl1_cur, Gfx, p2);

    if (g->sys_flags & MAIN_SYS_FLAG_RESET_TITLE) {
        main_reset_to_title();
        return;
    }
    if ((g->sys_flags & MAIN_SYS_FLAG_IN_GAME) && e->vi_hold_flag == 0 && g_gameloop_ctrl == 0 &&
        !(g->sys_flags_b & MAIN_SYS_B_NO_PAUSE) && !(g->sys_flags & MAIN_SYS_FLAG_PAUSE_BLOCK) &&
        !(g->status_flags & MAIN_STATUS_PAUSE_BLOCK) && e->pause_req != 0) {
        if (e->pause_step < 2) {
            if (e->pause_step == 0) {
                msg_printf_large(MAIN_PAUSE_TEXT_X, MAIN_PAUSE_TEXT_Y, 0, MAIN_PAUSE_TEXT_FLAG, &k_str_paused);
            }
            e->pause_step++;
            if (e->pause_req != 0) {
                sndmgr_set_bgm_paused(0);
            } else {
                goto update_pad_input;
            }
        } else {
            u16 old = e->pause_pad_cur;
            u16 cur;
            e->pause_pad_trg = old;
            cur = ~((g->pad_hi << 8) | g->pad_lo);
            e->pause_pad_cur = cur;
            e->pause_pad_trg = cur & (old ^ cur);
            if (e->pause_pad_trg & MAIN_PAD_BTN_PAUSE_RESUME) {
                sndmgr_set_bgm_paused(1);
                e->pause_req = 0;
            }
            g_n64_sched_rumble_duty[1] = 0;
            g_n64_sched_rumble_duty[0] = 0;
            n64_sched_wait_retrace(0);
            n64_sched_wait_fb_swap();
            return;
        }
    } else {
        e->pause_step = 0;
        if (g_pad_skip_update_flag == 0) {
        update_pad_input:
            pad_ctrl_update_state();
        }
        g_pad_skip_update_flag = 0;
    }

    esprnd_reset_quad_cursor();
    font_reset_sprite_pools();
    g_main_arena_free_bytes = arena_get_free_bytes();
    task_sched_tick();

    if (g_pad_rumble_stop_req != 0) {
        sipak_request_motor_stop(0);
        g_pad_rumble_probe_timer = 0;
        g_pad_rumble_active_flag = 0;
        g_pad_rumble_stop_req = 0;
    } else if (g_pad_rumble_active_flag != 0) {
        if (g_pad_rumble_probe_timer >= MAIN_RUMBLE_PROBE_INTERVAL) {
            sipak_request_motor_probe(0);
            g_pad_rumble_probe_timer = 0;
        }
        g_pad_rumble_active_flag = 0;
    }
    g_pad_rumble_probe_timer++;
    g->status_flags &= ~MAIN_STATUS_CLEAR_PER_FRAME;
    if (((MainTickGameState *)g_game_state)->sys_flags & MAIN_SYS_FLAG_FLASH_FADE) {
        if (fade_is_channel_done(0) != 0) {
            fade_set_channel_rect(0, MAIN_FLASH_FADE_LEVEL, MAIN_FLASH_FADE_COLOR, 0);
            g_fade_ch0_color = MAIN_FLASH_FADE_CH0_COLOR;
            n64_sched_set_vi_swap_enable(0);
        }
        prim_reset_rdp_cache();
        F5_PTR_SET(((MainTickGameState *)g_game_state)->dl_ovl1_cur, Gfx, prim_draw_tile(F5_PTR_GET(((MainTickGameState *)g_game_state)->dl_ovl1_cur, Gfx), e->ch0_tile_buf));
        e->ch0_level -= 2;
        if (e->ch0_level < 0) {
            ((MainTickGameState *)g_game_state)->sys_flags &= ~MAIN_SYS_FLAG_FLASH_FADE;
            n64_sched_set_vi_swap_enable(1);
        }
        main_submit_frame_and_swap();
    } else {
        msg_update_all();
        main_submit_frame_and_swap();
        rom_voice_update();
    }
}

void main_system_init(void) {
    MainInitFadeCtrl *e = (MainInitFadeCtrl *)g_screen_fade_ctrl;
    MainInitGameState *g = (MainInitGameState *)g_game_state;
    u32 tmp_flags;

    gfx_cam_init();
    task_sched_init();
    rom_voice_reset();
    tmp_flags = g->sys_flags | MAIN_SYS_FLAG_INITIALIZED;
    g->game_config_flags = 0;
    g->sys_flags = tmp_flags;
    main_reset_global_game_state();
    g->fb_toggle = 0;
    g_snd_se_master_vol = MAIN_DEFAULT_MASTER_VOL;
    g_snd_bgm_master_vol = MAIN_DEFAULT_MASTER_VOL;
    g->sound_mode = 0;
    e->default_ctrl_mode = 0;
    e->viewport_xy = 0;
    e->viewport_wh = MAIN_VIEWPORT_WH_320X240;
    se_bank_apply_master_volume(1);
    bgm_ctrl_clear_bank_slots();
    font_init_sprite_pools();
    esprnd_init_quad_pool();
    task_spawn(0, main_boot_sequence_task);
}

void main_exit_current_task(void) {
    task_exit();
}

void main_boot_sequence_task(void) {
    MainBootFadeCtrl *p = (MainBootFadeCtrl *)g_screen_fade_ctrl;
    s32 i;
    s32 j;

    bgm_ctrl_init_sound_engine();
    gfx_cam_init();
#if defined(__mips__) || defined(_MIPS_SZPTR)
    ((void (*)(s32, s32, s32, s32))camutil_clear_framebuffers)(0, 0, MAIN_CLEAR_FB_WIDTH, MAIN_CLEAR_FB_HEIGHT);
#else
    camutil_clear_framebuffers();
#endif
    fade_set_bg_clear_mode(2, 1);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 2; j++) {
            FadeChannelTiles *e = &p->arr[i];
            p->arr[i].sub[j].x = 0;
            p->arr[i].sub[j].y = 0;
            p->arr[i].sub[j].w = RE2_SCREEN_WIDTH;
            p->arr[i].sub[j].h = RE2_SCREEN_HEIGHT;
            prim_set_rgb0_tile(&e->sub[j], 0, 0, 0);
        }
    }
    asset_tag_load_table();
    task_sleep(1);
    prim_load_rom_tex(F5_PTR_GET(g_arena_asset_work_buf, u8) + MAIN_FONT_ATLAS_WORK_OFS, &g_font_atlas_tex, MAIN_FONT_ATLAS_ROM_ID, 0);
    ((MainBootFadeCtrl *)g_screen_fade_ctrl)->intro_done_flag = 0;
    task_spawn(1, boot_intro_logo_sequence);
    while (((MainBootFadeCtrl *)g_screen_fade_ctrl)->intro_done_flag == 0) {
        task_sleep(1);
    }
    ((MainBootGameState *)g_game_state)->sys_flags |= 2;
    mode_ovl_load_and_chain(1);
}

void main_run_rsp_stage_locked(s32 stage_idx, MainRspStageCallbackFn callback_fn, s32 done_state) {
    s32 saved_mask;
    s32 saved_mask2;
    u8 *state_ptr;

    saved_mask = os_disable_interrupts();
    g_main_rsp_stage_cur = (u8) stage_idx;
    state_ptr = &g_n64_sched_task_states[stage_idx];
    *state_ptr = 1;
    os_enable_interrupts(saved_mask);
    callback_fn();
    saved_mask2 = os_disable_interrupts();
    *state_ptr = (u8) done_state;
    os_enable_interrupts(saved_mask2);
}

void main_mark_rsp_stage_idle(void) {
    g_main_rsp_stage_cur = MAIN_RSP_STAGE_IDLE;
}

void main_set_rsp_stage_state(s32 stage_idx, u8 state) {
    s32 saved_mask;

    saved_mask = os_disable_interrupts();
    g_n64_sched_task_states[stage_idx] = state;
    os_enable_interrupts(saved_mask);
}

void main_present_active_fb(void) {
    s32 fb_addr;

    if (g_gfx_cur_fb_idx == 0) {
        fb_addr = g_gfx_fb_addr_1;
    } else {
        fb_addr = g_gfx_fb_addr_0;
    }
    n64_sched_request_fb_swap(F5_PTR(void, fb_addr));
}

void main_present_fb_if_ready(void) {

    s32 fb_addr;

    if (g_n64_sched_frame_submit_cnt == g_n64_sched_gfx_task1_done_cnt) {
        if (g_gfx_cur_fb_idx == 0) {
            fb_addr = g_gfx_fb_addr_1;
        } else {
            fb_addr = g_gfx_fb_addr_0;
        }
        n64_sched_request_fb_swap(F5_PTR(void, fb_addr));
    }
}

void main_queue_bg_image(s32 bg_id) {
    g_main_queued_bg_id = bg_id;
}

void main_set_screen_scale_factors(s32 width, s32 height, s32 crop_l, s32 crop_r, s32 crop_t, s32 crop_b) {
    g_main_screen_scale_x = (f32) ((f64) (f32) ((width - crop_l) - crop_r) / MAIN_REF_SCREEN_W_D);
    g_main_screen_scale_y = (f32) ((f64) (f32) ((height - crop_t) - crop_b) / MAIN_REF_SCREEN_H_D);
}

void main_queue_video_mode(s32 mode_idx) {
    u32 area;

    area = g_gfx_fb_width * g_gfx_fb_height;
    while (area < (u32)((g_gfx_video_mode_table[mode_idx].width - g_gfx_video_mode_table[mode_idx].crop_r - g_gfx_video_mode_table[mode_idx].crop_l) *
                        (g_gfx_video_mode_table[mode_idx].height - g_gfx_video_mode_table[mode_idx].crop_b - g_gfx_video_mode_table[mode_idx].crop_t))) {
        mode_idx--;
    }
    g_main_queued_video_mode = mode_idx;
    main_set_screen_scale_factors(g_gfx_video_mode_table[mode_idx].width, g_gfx_video_mode_table[mode_idx].height, g_gfx_video_mode_table[mode_idx].crop_l,
                  g_gfx_video_mode_table[mode_idx].crop_r, g_gfx_video_mode_table[mode_idx].crop_t, g_gfx_video_mode_table[mode_idx].crop_b);
}

void main_request_bg_zbuf_clear(void) {
    g_main_bg_zbuf_clear_req = 1;
}

void main_request_bg_layout_reset(void) {
    g_main_bg_layout_reset_req = 1;
}

typedef enum MainSpecialBgRomId {
    MAIN_BG_ROM_BOTTOM_STRIP_CLEAR = 0x0FDB,
    MAIN_BG_ROM_DUAL_LAYER_A       = 0x1112,
    MAIN_BG_ROM_DUAL_LAYER_B       = 0x14AA
} MainSpecialBgRomId;

void main_process_bg_and_mode_queue(void) {

    if (((MainBgQueueFadeCtrl *)g_screen_fade_ctrl)->bg_clear_mode == 0 || ((MainBgQueueFadeCtrl *)g_screen_fade_ctrl)->bg_clear_mode == 3) {
        u16 val = F5_PTR_GET(F5_PTR_GET(k_camutil_room_bg_rom_id_ptrs[((MainBgQueueGameState *)g_game_state)->stage], F5_PTR_CELL(u16))[((MainBgQueueGameState *)g_game_state)->room], u16)[((MainBgQueueGameState *)g_game_state)->cut];
        if (val == MAIN_BG_ROM_DUAL_LAYER_A || val == MAIN_BG_ROM_DUAL_LAYER_B) {
            ((MainBgQueueFadeCtrl *)g_screen_fade_ctrl)->bg_clear_mode = 3;
        } else {
            ((MainBgQueueFadeCtrl *)g_screen_fade_ctrl)->bg_clear_mode = 0;
        }
        if (g_cam_cut_pending_flag != 0) {
            u8 saved[2];
            n64_sched_wait_gfx_task2(0);
            n64_sched_wait_gfx_task3(0);
            saved[0] = g_n64_sched_rumble_duty[0];
            saved[1] = g_n64_sched_rumble_duty[1];
            g_n64_sched_rumble_duty[1] = 0;
            g_n64_sched_rumble_duty[0] = 0;
            camutil_load_room_bg_image();
            g_n64_sched_rumble_duty[0] = saved[0];
            g_n64_sched_rumble_duty[1] = saved[1];
        }
    }

    if (g_main_queued_video_mode != -1) {
        gfx_set_video_mode(g_main_queued_video_mode);
        g_main_active_video_mode = g_main_queued_video_mode;
        g_main_queued_video_mode = -1;
    }

    if (g_main_queued_bg_id != 0) {
        if (g_main_queued_bg_id == g_main_cached_bg0_id && g_main_active_video_mode == g_main_cached_bg0_mode) {
            gfx_set_active_bg_image(g_gfx_bg_color_buf_0);
            g_main_active_bg_id = g_main_queued_bg_id;
            g_main_queued_bg_id = 0;
        }
        if (g_main_queued_bg_id == g_main_cached_bg1_id && g_main_active_video_mode == g_main_cached_bg1_mode) {
            gfx_set_active_bg_image(g_gfx_bg_color_buf_1);
            g_main_active_bg_id = g_main_queued_bg_id;
            g_main_queued_bg_id = 0;
        }
    }

    if ((g_main_queued_bg_id != 0 && g_main_bg_decode_enable != 0) || g_main_bg_layout_reset_req != 0) {
        n64_sched_wait_gfx_task3(0);
        if (g_main_bg_layout_reset_req != 0) {
            u32 sz = g_gfx_fb_width * g_gfx_fb_height * 2;
            g_main_bg_layout_reset_req = 0;
            g_gfx_bg_zbuf_scratch_addr = g_gfx_bg_color_buf_0 - sz;
            g_gfx_zbuf_addr = g_gfx_fb_addr_1 + sz;
        }
    }

    if (g_main_queued_bg_id != 0 && g_main_bg_decode_enable != 0) {
        switch (g_main_queued_bg_id) {
        case MAIN_BG_ROM_BOTTOM_STRIP_CLEAR:
            jpeg_decode_rom_bg(g_gfx_bg_color_buf_0, MAIN_BG_ROM_BOTTOM_STRIP_CLEAR);
            g_main_cached_bg0_id = g_main_queued_bg_id;
            g_main_cached_bg0_mode = g_main_active_video_mode;
            gfx_set_active_bg_image(g_gfx_bg_color_buf_0);
            if (g_os_mem_size <= MAIN_RAM_SIZE_8MB_LIMIT) {
                u64 *p = F5_PTR(u64, g_gfx_bg_color_buf_0 + g_n64_sched_vi_width * (g_n64_sched_vi_height - MAIN_BG_BOTTOM_STRIP_ROWS) * 2);
                u32 cnt = (g_n64_sched_vi_width * MAIN_BG_BOTTOM_STRIP_ROWS * 2) >> 3;
                while (cnt-- != 0) {
                    *p++ = MAIN_BG_BLACK_STRIP_PACKED;
                }
            }
            break;

        case MAIN_BG_ROM_DUAL_LAYER_A:
            jpeg_decode_rom_bg(g_gfx_bg_color_buf_0 - g_n64_sched_vi_width * g_n64_sched_vi_height * 2, MAIN_BG_ROM_DUAL_LAYER_A_Z);
            jpeg_decode_rom_bg(g_gfx_bg_color_buf_0, g_main_queued_bg_id);
            g_main_bg_zbuf_clear_req = 0;
            g_main_cached_bg1_id = -1;
            g_main_cached_bg0_id = -1;
            {
                u32 sz = g_gfx_fb_width * g_gfx_fb_height * 2;
                g_gfx_bg_zbuf_scratch_addr = g_gfx_bg_color_buf_0 - sz;
                g_gfx_zbuf_addr = g_gfx_fb_addr_1 + sz;
                gfx_set_active_bg_image(g_gfx_bg_color_buf_0);
            }
            break;

        case MAIN_BG_ROM_DUAL_LAYER_B:
            jpeg_decode_rom_bg(g_gfx_bg_color_buf_0 - g_n64_sched_vi_width * g_n64_sched_vi_height * 2, MAIN_BG_ROM_DUAL_LAYER_B_Z);
            jpeg_decode_rom_bg(g_gfx_bg_color_buf_0, g_main_queued_bg_id);
            g_main_bg_zbuf_clear_req = 0;
            {
                u32 sz = g_gfx_fb_width * g_gfx_fb_height * 2;
                g_gfx_bg_zbuf_scratch_addr = g_gfx_bg_color_buf_0 - sz;
                g_gfx_zbuf_addr = g_gfx_fb_addr_1 + sz;
                gfx_set_active_bg_image(g_gfx_bg_color_buf_0);
            }
            break;

        default:
            g_gfx_bg_zbuf_scratch_addr = g_gfx_fb_addr_1 + g_gfx_fb_width * g_gfx_fb_height * 2;
            g_gfx_zbuf_addr = g_gfx_bg_color_buf_0 - g_gfx_fb_width * g_gfx_fb_height * 2;
            if (g_main_bg_cache_toggle == 0) {
                jpeg_decode_rom_bg(g_gfx_bg_color_buf_0, g_main_queued_bg_id);
                g_main_cached_bg0_id = g_main_queued_bg_id;
                g_main_cached_bg0_mode = g_main_active_video_mode;
                gfx_set_active_bg_image(g_gfx_bg_color_buf_0);
            } else {
                jpeg_decode_rom_bg(g_gfx_bg_color_buf_1, g_main_queued_bg_id);
                g_main_cached_bg1_id = g_main_queued_bg_id;
                g_main_cached_bg1_mode = g_main_active_video_mode;
                gfx_set_active_bg_image(g_gfx_bg_color_buf_1);
            }
            if (g_gfx_bg_color_buf_1 != 0) {
                g_main_bg_cache_toggle ^= 1;
            }
            break;
        }
        g_gfx_bg_redraw_flag = 1;
        g_main_active_bg_id = g_main_queued_bg_id;
        g_main_queued_bg_id = 0;
    }

    if (g_main_bg_zbuf_clear_req != 0 && g_main_bg_zbuf_enable != 0) {
        u32 cnt;
        u64 *p;
        n64_sched_wait_gfx_task2(0);
        cnt = (g_gfx_fb_width * g_gfx_fb_height * 2) >> 3;
        p = F5_PTR(u64, g_gfx_bg_zbuf_scratch_addr);
        while (cnt-- != 0) {
            *p++ = MAIN_ZBUF_CLEAR_PATTERN;
        }
        bg_mask_rasterize_zbuf(1);
        g_main_bg_zbuf_clear_req = 0;
    }
}

void main_kick_primary_rsp_task(void) {

    s32 saved_mask;

    main_process_bg_and_mode_queue();
    gfx_build_main_3d_task();
    saved_mask = os_disable_interrupts();
    g_n64_sched_task_states[0] = 4;
    n64_sched_prof_mark(0, 0, 2);
    g_main_rsp_stage_cur = 1;
    n64_sched_prof_mark(1, 0, 1);
    g_n64_sched_task_states[g_main_rsp_stage_cur] = 1;
    os_enable_interrupts(saved_mask);
    n64_sched_dispatch_rsp_task();
}

void main_set_room_camera_cut(s32 cut_idx) {
    ((MainCamCutGameState *)g_game_state)->prev_cut = ((MainCamCutGameState *)g_game_state)->cut;
    if (((MainCamCutGameState *)g_game_state)->cut != cut_idx) {
        ((MainCamCutGameState *)g_game_state)->cut = cut_idx;
        g_cam_cut_pending_flag = 1;
        ((MainCamCutGameState *)g_game_state)->status_flags |= MAIN_STATUS_CAM_CUT_CHANGED;
    }
    ((MainCamCutGameState *)g_game_state)->zone_list_ptr = F5_PTR_ADDR(camutil_find_zone_list_for_cam(((MainCamCutGameState *)g_game_state)->cut));
}

void main_submit_frame_and_swap(void) {

    MainSubmitFadeCtrl *p1 = (MainSubmitFadeCtrl *)g_screen_fade_ctrl;
    MainSubmitGameState *g = (MainSubmitGameState *)g_game_state;
    s32 mask;

    if (g_n64_sched_task_states[0] == 1) {
        main_kick_primary_rsp_task();
    }
    { s32 z = 0; if (z) { gfx_build_overlay_2d_task(); } else { mask = 0; } }
    if (!(g->sys_flags & MAIN_SYS_FLAG_FLASH_FADE)) {
        fade_update_and_draw_all();
    }
    n64_sched_prof_mark(1, 0, 2);
    gfx_build_overlay_2d_task();
    if (!(g->sys_flags & MAIN_SYS_FLAG_VI_HOLD)) {
        p1->vi_hold_flag = 0;
    }
    main_mark_rsp_stage_idle();
    if (g_n64_sched_frame_submit_cnt != 0) {
        n64_sched_wait_gfx_task2(0);
        n64_sched_wait_gfx_task3(0);
    }
    mask = os_disable_interrupts();
    g_n64_sched_frame_submit_cnt++;
    os_enable_interrupts(mask);
    main_set_rsp_stage_state(1, 4);
    n64_sched_dispatch_rsp_task();
    n64_sched_prof_mark(2, 0, 1);
    main_run_rsp_stage_locked(2, gfx_build_bg_zbuf_task, 4);
    n64_sched_prof_mark(2, 0, 2);
    n64_sched_dispatch_rsp_task();
    n64_sched_prof_mark(3, 0, 1);
    main_run_rsp_stage_locked(3, gfx_build_bg_color_task, 3);
    n64_sched_prof_mark(3, 0, 2);
    main_mark_rsp_stage_idle();
    n64_sched_wait_gfx_task1(0);
    if (g_n64_sched_audio_deferred_ticks != 0) {
        osSendMesg(&g_n64_sched_audio_tick_mq, 0, 0);
        g_n64_sched_audio_deferred_ticks--;
    }
    n64_sched_wait_retrace(p1->retrace_interval);
    n64_sched_wait_fb_swap();
    if (g_fmvplay_display_mode == 1) {
        g_fmvplay_display_mode = 2;
    }
    mask = os_disable_interrupts();
    if (g_n64_sched_frame_submit_cnt == 2) {
        osViBlack(0);
    }
    g_gfx_cur_fb_idx = (g_gfx_cur_fb_idx == 0);
    os_enable_interrupts(mask);
    if (g_fmvplay_display_mode == 2) {
        mode_ovl_load_and_call(0);
        main_request_bg_zbuf_clear();
        g_gfx_bg_redraw_flag = 1;
        g_fmvplay_display_mode = 0;
        g_gfx_cur_fb_idx = (g_mpeg_last_fb_addr == g_gfx_fb_addr_1);
    }
    main_set_rsp_stage_state(3, 4);
    n64_sched_dispatch_rsp_task();
    sndmgr_flush_sfx_queue();
    main_set_rsp_stage_state(5, 8);
    main_set_rsp_stage_state(6, 8);
    g_main_frame_vi_delta = g_n64_sched_retrace_count - g_main_last_vi_tick;
    g_main_last_vi_tick = g_n64_sched_retrace_count;
    mask = os_disable_interrupts();
    g_main_rsp_stage_cur = 0;
    n64_sched_prof_mark(0, 0, 1);
    g_n64_sched_task_states[g_main_rsp_stage_cur] = 1;
    g_n64_sched_task_states[1] = 1;
    os_enable_interrupts(mask);
    g->fb_toggle ^= 1;
}

typedef struct {
    u8 pad00[0xC8];
    s8 bg_clear_mode;
    u8 padC9[0x0D];
    s16 bg_clear_param;
} ScreenFadeBgCtrl;

void fade_set_bg_clear_mode(s8 mode, s16 param) {
    ScreenFadeBgCtrl *ctrl = (ScreenFadeBgCtrl *)g_screen_fade_ctrl;
    ctrl->bg_clear_param = param;
    ctrl->bg_clear_mode = mode;
}

void fade_start_channel(s32 ch_and_mode, s32 step_speed, s32 color_mask, s32 priority) {
    FadeChannelWork *slot;
    u16 speed;

    speed = step_speed; if (((FadeStartGameState *)g_game_state)->sys_flags & MAIN_SYS_FLAG_FAST_FADE) speed = step_speed * 2;
    slot = &((FadeChannelWork *)g_fade_channels)[ch_and_mode & BYTE_MASK];
    slot->blend_mode = (u32)ch_and_mode >> 8;
    slot->step = speed;
    slot->priority = priority;
    if (color_mask & 4) {
        slot->mask_r = BYTE_MASK;
    } else {
        slot->mask_r = 0;
    }
    if (color_mask & 2) {
        slot->mask_g = BYTE_MASK;
    } else {
        slot->mask_g = 0;
    }
    if (color_mask & 1) {
        slot->mask_b = BYTE_MASK;
    } else {
        slot->mask_b = 0;
    }
    if ((s16)speed < 0) {
        slot->level = speed + S16_SIGN_BIT;
    } else {
        slot->level = 0;
    }
}

void fade_set_channel_rect(s32 ch_idx, s16 level, s32 color, u16 *rect) {
    FadeRectSlot *p;
    s32 val;
    u32 idx;
    p = &((FadeRectSlot *)g_fade_channels)[ch_idx];
    val = ((unsigned int)(color | (p->tiles[0].c.b.prim_code << 24)) | (((unsigned int)(color | (p->tiles[0].c.b.prim_code << 24)) << 1) & 1U));
    p->level = level;
    idx = ((FadeRectGameState *)g_game_state)->fb_toggle;
    do { idx[p->tiles].c.color_code = val; } while (0);
    if (rect != NULL) {
        p->tiles[0].rect.h[0] = rect[0];
        p->tiles[0].rect.h[1] = rect[1];
        p->tiles[0].rect.h[2] = rect[2];
        p->tiles[0].rect.h[3] = rect[3];
        return;
    }
    p->tiles[0].rect.w[0] = 0;
    p->tiles[0].rect.w[1] = MAIN_VIEWPORT_WH_320X240;
}

void fade_stop_channel(s32 ch_idx) {
    ((FadeStopChannelElem *)g_screen_fade_ctrl)[ch_idx].level = -1;
}

u32 fade_is_channel_done(s32 ch_idx) {
    return (u32) ((FadeQueryChannelElem *)g_screen_fade_ctrl)[ch_idx].level >> MAIN_SIGN_BIT_SHIFT;
}

void fade_update_and_draw_all(void) {

    FadeDrawChannel *p = ((FadeUpdateCtrl *)g_screen_fade_ctrl)->entries;
    s32 i;
    s32 v;

    prim_reset_rdp_cache();
    i = 4;
    do {
        if ((s16)p->level >= 0) {
            v = (s16)p->level >> 7;
            if (p->blend_mode == 1) {
                p->prim.r = p->mask_r & v;
                p->prim.g = p->mask_g & v;
                p->prim.b = p->mask_b & v;
            } else {
                p->prim.b = 0;
                p->prim.g = 0;
                p->prim.r = 0;
            }
            p->prim.a = p->level >> 7;
            p->level += p->step;
            if (p->prim.a != 0 && ((FadeUpdateCtrl *)g_screen_fade_ctrl)->bg_clear_mode != 5) {
                F5_PTR_SET(g_game_state_hi.dl_ovl1_cur, Gfx, prim_draw_tile(F5_PTR_GET(g_game_state_hi.dl_ovl1_cur, Gfx), &p->prim));
            }
        }
        { s32 da = i, db = (s32)F5_PTR_ADDR(p); da ^= db; db ^= da; da ^= db; db ^= da; }
        p++;
    } while (--i > 0);
    if (((FadeUpdateGameState *)g_game_state)->status_flags & MAIN_STATUS_LETTERBOX_ACTIVE) {
        if (((FadeUpdateCtrl *)g_screen_fade_ctrl)->letterbox_alpha < MAIN_LETTERBOX_ALPHA_MAX) {
            ((FadeUpdateCtrl *)g_screen_fade_ctrl)->letterbox_alpha += MAIN_LETTERBOX_ALPHA_STEP;
        }
    } else {
        if (((FadeUpdateCtrl *)g_screen_fade_ctrl)->letterbox_alpha >= MAIN_LETTERBOX_ALPHA_STEP) {
            ((FadeUpdateCtrl *)g_screen_fade_ctrl)->letterbox_alpha -= MAIN_LETTERBOX_ALPHA_STEP;
        }
    }
    g_fade_letterbox_tiles[1].alpha = ((FadeUpdateCtrl *)g_screen_fade_ctrl)->letterbox_alpha;
    g_fade_letterbox_tiles[0].alpha = ((FadeUpdateCtrl *)g_screen_fade_ctrl)->letterbox_alpha;
    if (!(((FadeUpdateGameState *)g_game_state)->sys_flags & MAIN_SYS_FLAG_HIDE_LETTERBOX) && ((FadeUpdateCtrl *)g_screen_fade_ctrl)->letterbox_alpha != 0) {
        F5_PTR_SET(((FadeUpdateGameState *)g_game_state)->dl_ovl1_cur, Gfx, prim_draw_tile(F5_PTR_GET(((FadeUpdateGameState *)g_game_state)->dl_ovl1_cur, Gfx), &g_fade_letterbox_tiles[0]));
        F5_PTR_SET(((FadeUpdateGameState *)g_game_state)->dl_ovl1_cur, Gfx, prim_draw_tile(F5_PTR_GET(((FadeUpdateGameState *)g_game_state)->dl_ovl1_cur, Gfx), &g_fade_letterbox_tiles[1]));
    }
}

void main_reset_global_game_state(void) {
    MainResetFadeCtrl *e = (MainResetFadeCtrl *)g_screen_fade_ctrl;
    MainResetStateLayout *g = (MainResetStateLayout *)g_game_state;
    u8 saved = g->game_config_flags;
    FadeResetChannel *p;
    camutil_zero_words(g->clear_region, MAIN_RESET_CLEAR_REGION_BYTES);
    p = e->entries;
    p[0].level = -1;
    p[1].level = -1;
    p[2].level = -1;
    p[3].level = -1;
    g->prev_cut = -1;
    g->prev_room_cut = -1;
    g->pad_cur = MAIN_PAD_INIT_STATE;
    g->pad_prev = MAIN_PAD_INIT_STATE;
    g->game_config_flags = saved;
    g->sys_flags &= MAIN_SYS_FLAGS_PRESERVE_MASK;
    g->control_mode = e->default_ctrl_mode;
}

void main_frame_hook_noop(void) {

}

void main_rotate_sprite_quad_2d(s16 *dst_quad, Pt16 *src_pts, f32 angle) {
    f32 pt[2];
    s32 i;
    s16 *out;

    re2_memset(pt, 0, sizeof(pt));
    out = dst_quad + 2;
    i = 0;
    while (1) {
        u16 sx;
        u16 sy;
        f32 y;
        f32 x;
        f32 c;
        if (i >= 4) {
            break;
        }
        sx = src_pts->x;
        sy = src_pts->y;
        pt[0] = (f32)(sx - MAIN_SCREEN_CENTER_X);
        pt[1] = (f32)(sy - MAIN_SCREEN_CENTER_Y);
        c = __cosf(angle);
        y = pt[0];
        y *= c;
        x = y - pt[1] * __sinf(angle);
        c = __sinf(angle);
        y = pt[0];
        y *= c;
        y = y + pt[1] * __cosf(angle);
        if (x > 0.0f) {
            x += 0.5f;
        }
        if (y > 0.0f) {
            y += 0.5f;
        }
        out[0] = (s32)x + MAIN_SCREEN_CENTER_X;
        out[1] = (s32)y + MAIN_SCREEN_CENTER_Y;
        out += 4;
        src_pts++;
        i++;
    }
}
