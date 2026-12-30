/* game/sys/game_main_loop.c (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Engine flags (g_game_state.engine_flags) */
#define ENG_FLAG_DEMO_WAIT_EXIT    0x00000002
#define ENG_FLAG_GAME_OVER         0x00000004
#define ENG_FLAG_COUNT_UP_TIMER    0x00000008
#define ENG_FLAG_NO_SAVE_BONUS     0x00000080
#define ENG_FLAG_MAP_RETURN        0x00000400
#define ENG_FLAG_DEMO_MODE         0x00002000
#define ENG_FLAG_TRANSITION_BUSY   0x00004000
#define ENG_FLAG_ROOM_TRANS_REQ    0x00010000
#define ENG_FLAG_SCENARIO_CLEAR    0x00020000
#define ENG_FLAG_NO_SAVE_MASK      0x00020080
#define ENG_FLAG_SUBSCREEN_MAP     0x00040000
#define ENG_FLAG_NO_BG_MASKS       0x00100000
#define ENG_FLAG_ENDING_CHAIN      0x00200000
#define ENG_FLAG_DOOR_WAIT         0x02000000
#define ENG_FLAG_EVENT_GAMEOVER    0x04000000
#define ENG_FLAG_MENU_BLOCK_MASK   0x04000200
#define ENG_FLAG_PAUSE_MENU_REQ    0x08000000
#define ENG_FLAG_MAIN_LOOP_RUN     0x40000000

/* System flags (g_game_state.system_flags) */
#define SYS_FLAG_MENU_LOCKED       0x00000010
#define SYS_FLAG_MENU_PENDING      0x00000040
#define SYS_FLAG_CAM_LOCKED        0x00000100
#define SYS_FLAG_OPEN_MENU_REQ     0x00008000
#define SYS_FLAG_MIRROR_ROOM       0x00010000
#define SYS_FLAG_POST_TRANS_CLR    0x00400000
#define SYS_FLAG_LOGIC_SKIP        0x01000000
#define SYS_FLAG_TIMER_ACTIVE      0x08000000
#define SYS_FLAG_EASY_OR_SPECIAL   0x40000000

/* Status flags (g_game_state.status_flags) */
#define STATUS_FLAG_LOCK_ALL       0xFF000000
#define STATUS_FLAG_RESUME_MASK    0xEF000000
#define STATUS_FLAG_CUTSCENE       0x01000000

/* Debug HUD & timer layout coordinates */
#define HUD_OVERFLOW_X             10
#define HUD_OVERFLOW_Y             50
#define HUD_PERF_X                 200
#define HUD_PERF_Y                 20
#define HUD_DEBUG_X                190
#define HUD_DEBUG_ROW0_Y           35
#define HUD_DEBUG_ROW1_Y           50
#define HUD_DEBUG_ROW2_Y           65
#define HUD_DEBUG_ROW3_Y           80
#define HUD_DEBUG_ROW4_Y           95
#define HUD_DEBUG_ROW5_Y           110
#define HUD_TIMER_X                104
#define HUD_TIMER_Y                32

/* Misc main-loop & lighting constants */
#define GAMELOOP_GAMEOVER_DELAY    16
#define GAMELOOP_GAMEOVER_SENTINEL 30000
#define GAMELOOP_FADE_CHAN_FLAG    0x200
#define GAMELOOP_FADE_RATE_SLOW    0x200
#define GAMELOOP_FADE_RATE_FAST    0x800
#define GAMELOOP_FADE_RATE_MENU    0x1800
#define GAMELOOP_TIMER_FREEZE_ROOM RE2_PACK_BE_U16_PAIR(0, 0x1C)
#define GAMELOOP_TIMER_LAST_FRM    29
#define GAMELOOP_TIMER_MAX_SECS    5999
#define GAMELOOP_TIMER_MAX_FRM     27
#define GAMELOOP_SECS_PER_MIN      60
#define GAMELOOP_DECIMAL_BASE      10
#define GAMELOOP_PAD_START_BIT     0x100
#define GAMELOOP_PAD_ITEM_MENU     0x4000
#define GAMELOOP_PAD_MAP_BTN       2
#define GAMELOOP_SFX_MENU_OPEN     0x04060000
#define GAMELOOP_PL_COL_MASK       0x8000
#define GAMELOOP_PL_COL_RADIUS     450
#define GAMELOOP_ACTOR_SHADOW_BIT  0x400
#define GAMELOOP_FLOOR_HEIGHT_UNIT 1800
#define GAMELOOP_ROOM_LIGHT_SIZE   0x28
#define GAMELOOP_MUZZLE_CUSTOM_FLG 0x10
#define GAMELOOP_MUZZLE_FWD_OFS    0x4B0
#define GAMELOOP_MUZZLE_Y_OFS      0x960
#define GAMELOOP_MUZZLE_RGB_R      0xFF
#define GAMELOOP_MUZZLE_RGB_G      0xE6
#define GAMELOOP_MUZZLE_RGB_B      0xA0
#define GAMELOOP_MUZZLE_BRIGHTNESS 0x1770
#define GAMELOOP_COMMON_FLAG_NO_FADE 0xC3

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec3;
typedef void (*ActorCbFn)(Re2Actor *);
typedef void (*GameloopCbFn)(void);
typedef struct {
    u8 low_region[0x18000];
    u8 sec_18000[0x25E];
    u16 pad_trig;
    u8 pad18260[8];
    u32 pad_press;
    u8 pad1826C[0x1C];
    RE2_PTR_CELL(Re2Actor) cur_actor;
    RE2_PTR_CELL(RE2_PTR_CELL(Re2Actor)) actor_list_end;
    u8 pad18290[0x17AC];
    u32 engine_flags;
    u8 pad19A40[0x1C];
    u32 system_flags;
    u32 status_flags;
    u8 pad19A64[0x14];
    union {
        s16 s;
        u8 b[2];
    } active_em_slot;
    u8 pad19A7A[6];
    u8 player_buf[0x19D38 - 0x19A80];
    RE2_PTR_CELL(Re2Actor) actor_list[34];
    RE2_FPTR_CELL(ActorCbFn) enemy_funcs[64];
    u8 pad_to_20F56[0x20F56 - 0x19EC0];
    u16 demo_frame_counter;
    u8 pad20F58[0x31C];
    RE2_FPTR_CELL(GameloopCbFn) pre_update_cb;
    RE2_FPTR_CELL(GameloopCbFn) post_update_cb;
    u8 pad2127C[0x212];
    u8 demo_exit_code;
    u8 pad2148F[0x11];
    u16 save_count;
    u8 pad214A2[0x156];
    union {
        s32 word;
        struct {
            s16 stage_id;
            s16 room_id;
        } parts;
    } stage_room;
    s16 cur_camera_cut;
    u8 pad215FE[0x10];
    u16 countdown_secs;
    u8 pad21610[0x20];
    u32 scenario_flags;
} GameStateMainView;
typedef struct {
    s16 dest_x;
    s16 dest_y;
    s16 dest_z;
    s16 dest_rot_y;
    u8 dest_stage;
    u8 dest_room;
    u8 dest_cut;
    u8 dest_floor;
} DoorData;
typedef struct {
    u8 mag_type[3];
    s8 light_type;
    u8 col0[3];
    u8 col1[3];
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 ambient[3];
    s16 pos0[3];
    s16 pos1[3];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 bright0;
    s16 bright1;
    s16 brightness;
} RoomLightData;

extern u32 g_boot_build_version_str;
extern s32 g_debug_hud_enable;
extern s32 g_debug_perf_meter_enable;
extern s32 g_gfx_video_mode_idx;
extern s32 g_main_dl_3d_peak_len;
extern s32 g_main_dl_ovl0_peak_len;
extern s32 g_main_dl_ovl1_peak_len;
extern s32 g_pad_rumble_stop_req;
extern s32 g_main_frame_vi_delta;
extern s32 g_main_cached_bg0_id;
extern s32 g_main_cached_bg1_id;
extern u8 g_cam_cut_pending_flag;
extern u8 g_title_return_mode;
extern Re2MsgWork g_msg_work;
extern u32 g_pad_menu_mode_stack;
extern s32 g_wpn_emd_area_overflow_bytes;
extern u32 g_rdt_min_free_mem_bytes;
extern u8 g_stat_work_screen_mode;
extern s32 g_gameloop_skip_actor_id;
extern s8 k_gameloop_timer_subsec_digits[];
extern u32 g_gameloop_deferred_status_flags;
extern u32 g_gameloop_prev_scenario_flags;
extern Vec3 g_gameloop_pl_col_probe_pos;
extern Vec3 g_gameloop_pl_floor_probe_pos;
extern SVec3 g_gameloop_pl_floor_probe_off;
extern u8 g_title_ovl_base;
extern u8 g_demo_skip_flag;
extern u8 k_doortrans_task_entry[];
extern s16 g_snd_door_edh_loaded_flag;
extern s32 g_gameloop_enable_door_trans;
extern u8 g_gameloop_saved_room_light[];
extern s8 g_gameloop_saved_costume_nibble;
extern s32 g_common_flags;
extern GameStateMainView g_game_state;
extern Re2ScreenFadeCtrl g_screen_fade_ctrl;
extern Re2GameLoopCtrl g_gameloop_ctrl;

extern s32 bitflag_test(void *, s32);
extern void camutil_rotate_vec_y(s16, void *, void *);

extern int sprintf(char *, const char *, ...);
void main_kick_primary_rsp_task(void);
void fade_set_bg_clear_mode(s32, s32);
void fade_start_channel(s32, s32, s32, s32);
void fade_set_channel_rect(s32, s32, s32, s32);
s32 fade_is_channel_done(s32);
void main_reset_global_game_state(void);
void shadow_update_slot_pos(Re2ShadowSlot *, s16, s16, u32);
void shadow_render_all(void);
void esp_update_all(void);
s32 gte_sqrt_u32(s32);
void gfx_cam_flush_state(void);
void gfx_cam_emit_setup_dl(s32);
void mirror_render_actor(Re2Actor *);
void mirror_setup_reflected_cam(void);
void msg_printf_small(s32, s32, s32, s32, char *, ...);
void msg_printf_large(s32, s32, s32, s32, char *, ...);
void mode_ovl_load_and_spawn(s32, s32);
void mode_ovl_load_and_chain(s32);
void task_spawn(s32, void *);
void task_sleep(s32);
void task_chain(void *);
s32 task_get_state(s32);
void col_resolve_actor_mask(Re2Actor *);
void col_check_actor_bg(Re2Actor *, s32);
void omodel_update_all(void);
void omodel_render_all(void);
void pad_rumble_reset_all(void);
void pc_term_main_loop(void);
void pl_main_update(Re2Actor *);
void bg_mask_draw_alpha_overlays(void);
u32 sca_check_actor_collision(Vec3 *, s32, s32, s32);
u16 sca_query_floor_ceil_y(Vec3 *, s32, s32, s32);
void scd_run_room_main_scripts(void);
void aot_update_all_actors(void);
void screen_quake_update(void);
void bgm_ctrl_clear_non_looping_se(void);
void sndmgr_queue_sfx_3d(s32, s32);
void camutil_calc_actor_probe_pos(Re2Actor *);
void camutil_prof_noop_a(void);
void camutil_check_camera_zones(s32);
void esprnd_render_if_enabled(void);
void skelanim_render_actor(Re2Actor *, void *, u32, s32 *);
u32 arena_get_free_bytes(void);
void title_init_game_session(void);
extern void task_exit(void);
extern void main_set_room_camera_cut(s32);
extern void shadow_system_init(void);
extern void analog_cam_update_yaw(void);
extern void rdt_room_load_all(void);
extern void rdt_room_reset_heap(void);
extern void bgm_ctrl_room_fadeout_bgm(void);
extern void camutil_switch_camera_cut(s32);
extern void camutil_byte_copy(void *, void *, s32);
void gameloop_wait_demo_exit(void);
void gameloop_exec_room_transition(void);
void gameloop_apply_muzzle_light(void);
void gameloop_restore_room_light(void);
void gameloop_init_hook_noop(void);
s32 gameloop_is_fade_flag_set(void);

void gameloop_pre_init(void) {
    gameloop_init_hook_noop();
}

void gameloop_main_entry(void) {
    char buf[24];
    GameStateMainView *g = &g_game_state;
    s16 timer_sub;
    s16 timer_frm;

    title_init_game_session();
    g_main_cached_bg0_id = -1;
    g_main_cached_bg1_id = -1;
    gameloop_pre_init();
    if (g->engine_flags & ENG_FLAG_DEMO_MODE) {
        g_pad_rumble_stop_req = 1;
    }
    task_sleep(1);
    timer_frm = 0;
    timer_sub = 8;
    g_game_state.status_flags = 0;
    g_gameloop_deferred_status_flags = 0;
    g_pad_menu_mode_stack <<= 1;
    goto case3_enter;

demo_end:
    bgm_ctrl_clear_non_looping_se();
    goto exit_main;

    while (1) {
        if (!(g_game_state.engine_flags & ENG_FLAG_MAIN_LOOP_RUN)) {
            break;
        }
        if (g_wpn_emd_area_overflow_bytes != 0) {
            msg_printf_small(HUD_OVERFLOW_X, HUD_OVERFLOW_Y, 0, 0, "PL EMD AREA overflow by %d bytes", g_wpn_emd_area_overflow_bytes);
        }
        if (0) {
            msg_printf_small(HUD_OVERFLOW_X, HUD_OVERFLOW_Y, 0, 0, "ROOM AREA overflow by %d bytes", 0);
        }
        if (g_debug_perf_meter_enable != 0) {
            enum GameLoopViDelta {
                GAMELOOP_VI_DELTA_0 = 0,
                GAMELOOP_VI_DELTA_1 = 1,
                GAMELOOP_VI_DELTA_2 = 2,
                GAMELOOP_VI_DELTA_3 = 3,
                GAMELOOP_VI_DELTA_4 = 4
            };
            switch (g_main_frame_vi_delta) {
            case GAMELOOP_VI_DELTA_0:
            case GAMELOOP_VI_DELTA_1:
            case GAMELOOP_VI_DELTA_2:
                sprintf(buf, "%2d:     ", g_gfx_video_mode_idx);
                break;
            case GAMELOOP_VI_DELTA_3:
                sprintf(buf, "%2d:  XXX", g_gfx_video_mode_idx);
                break;
            case GAMELOOP_VI_DELTA_4:
                sprintf(buf, "%2d: XXXX", g_gfx_video_mode_idx);
                break;
            default:
                sprintf(buf, "%2d:XXXXX", g_gfx_video_mode_idx);
                break;
            }
            msg_printf_small(HUD_PERF_X, HUD_PERF_Y, 0, 0, "%s", buf);
        }
        if (g_debug_hud_enable != 0) {
            sprintf(buf, "%1x%02x%1x", g_game_state.stage_room.parts.stage_id + 1, g_game_state.stage_room.parts.room_id, g_game_state.cur_camera_cut);
            msg_printf_small(HUD_DEBUG_X, HUD_DEBUG_ROW0_Y, 0, 0, buf);
            sprintf(buf, "%s", g_boot_build_version_str);
            msg_printf_small(HUD_DEBUG_X, HUD_DEBUG_ROW1_Y, 0, 0, buf);
            sprintf(buf, "0x%08x", arena_get_free_bytes());
            msg_printf_small(HUD_DEBUG_X, HUD_DEBUG_ROW2_Y, 0, 0, buf);
            sprintf(buf, "0x%08x", g_rdt_min_free_mem_bytes);
            msg_printf_small(HUD_DEBUG_X, HUD_DEBUG_ROW3_Y, 0, 0, buf);
            sprintf(buf, "0x%08x", g_rdt_min_free_mem_bytes);
            msg_printf_small(HUD_DEBUG_X, HUD_DEBUG_ROW3_Y, 0, 0, buf);
            sprintf(buf, "%04x %04x", g_main_dl_3d_peak_len, g_main_dl_ovl0_peak_len);
            msg_printf_small(HUD_DEBUG_X, HUD_DEBUG_ROW4_Y, 0, 0, buf);
            sprintf(buf, "%04x", g_main_dl_ovl1_peak_len);
            msg_printf_small(HUD_DEBUG_X, HUD_DEBUG_ROW5_Y, 0, 0, buf);
        }

        g_gameloop_ctrl.logic_ticked = 0;
        if (g_screen_fade_ctrl.logic_paused == 0) {
            if (g_game_state.engine_flags & ENG_FLAG_GAME_OVER) {
                if (++timer_frm == GAMELOOP_GAMEOVER_DELAY) {
                    mode_ovl_load_and_spawn(1, 3);
                    g_msg_work.msg_status = 0;
                    timer_frm = -GAMELOOP_GAMEOVER_SENTINEL;
                }
                goto after_logic;
            }

            if ((g_game_state.engine_flags & ENG_FLAG_DEMO_MODE) && g_gameloop_ctrl.mode_req == 0 && g->demo_frame_counter > g_gameloop_ctrl.demo_max_frames) {
                g->demo_exit_code = ((u8 *)&g_gameloop_ctrl)[0x78E];
                g_game_state.status_flags |= STATUS_FLAG_LOCK_ALL;
                if (g_screen_fade_ctrl.demo_fast_fade != 0) {
                    fade_start_channel(GAMELOOP_FADE_CHAN_FLAG, GAMELOOP_FADE_RATE_FAST, 7, 1);
                } else {
                    fade_start_channel(GAMELOOP_FADE_CHAN_FLAG, GAMELOOP_FADE_RATE_SLOW, 7, 1);
                }
                g_gameloop_ctrl.mode_req = 2;
            }

            {
            enum GameLoopMode {
                GAMELOOP_MODE_FADE_OUT_PREP   = 1,
                GAMELOOP_MODE_OVERLAY_OR_WAIT = 2,
                GAMELOOP_MODE_ROOM_RESUME     = 3,
                GAMELOOP_MODE_LOCK_STATUS     = 4,
                GAMELOOP_MODE_FADE_IN_WAIT    = 5,
                GAMELOOP_MODE_SUSPEND_WAIT    = 6,
                GAMELOOP_MODE_PC_TERMINAL     = 7
            };
            switch (g_gameloop_ctrl.mode_req) {
            case GAMELOOP_MODE_FADE_OUT_PREP:
                if (g_msg_work.msg_status & S8_SIGN_BIT) {
                    break;
                }
                if (fade_is_channel_done(0) == 0) {
                    break;
                }
                g_game_state.status_flags |= STATUS_FLAG_LOCK_ALL;
                if (!(g_game_state.system_flags & SYS_FLAG_OPEN_MENU_REQ) && !(g_game_state.engine_flags & ENG_FLAG_SUBSCREEN_MAP)) {
                    g_game_state.engine_flags |= ENG_FLAG_ROOM_TRANS_REQ;
                    fade_set_bg_clear_mode(1, 0);
                    g->status_flags = 0;
                    g_gameloop_deferred_status_flags = 0;
                    g_game_state.engine_flags |= ENG_FLAG_TRANSITION_BUSY;
                    gameloop_exec_room_transition();
                    goto case3_post;
                }
                fade_start_channel(GAMELOOP_FADE_CHAN_FLAG, GAMELOOP_FADE_RATE_MENU, 7, 1);
                g_gameloop_ctrl.mode_req = GAMELOOP_MODE_OVERLAY_OR_WAIT;
                /* fallthrough */

            case GAMELOOP_MODE_OVERLAY_OR_WAIT:
                if (fade_is_channel_done(0) == 0) {
                    break;
                }
                fade_start_channel(GAMELOOP_FADE_CHAN_FLAG, 0, 7, 1);
                fade_set_channel_rect(0, S16_MAX_VAL, HALFWORD_MASK, 0);
                task_sleep(2);
                if ((g_game_state.engine_flags & ENG_FLAG_DEMO_MODE) && g->demo_frame_counter > g_gameloop_ctrl.demo_max_frames) {
                    goto demo_end;
                }
                {
                Re2GameStateHi *s18;
                g->status_flags = 0;
                g_gameloop_deferred_status_flags = 0;
                s18 = RE2_PTR(Re2GameStateHi, RE2_PTR_ADDR(g_game_state.sec_18000) | ((RE2_PTR_ADDR(g_game_state.sec_18000) << 1) & 1U));
                s18->sys_flags |= ENG_FLAG_TRANSITION_BUSY;
                if (s18->event_flags & SYS_FLAG_OPEN_MENU_REQ) {
                    if (s18->sys_flags & ENG_FLAG_PAUSE_MENU_REQ) {
                        s18->sys_flags &= ~ENG_FLAG_PAUSE_MENU_REQ;
                        pad_rumble_reset_all();
                        g_pad_rumble_stop_req = 1;
                        mode_ovl_load_and_spawn(1, 4);
                    } else {
                        pad_rumble_reset_all();
                        g_pad_rumble_stop_req = 1;
                        mode_ovl_load_and_spawn(1, 8);
                        task_sleep(1);
                    }
                    g_gameloop_deferred_status_flags = g_gameloop_ctrl.saved_stop_flg;
                    g_gameloop_ctrl.saved_stop_flg = 0;
                    g_game_state.system_flags &= ~SYS_FLAG_MENU_PENDING;
                    g_game_state.system_flags &= ~SYS_FLAG_OPEN_MENU_REQ;
                } else if (s18->sys_flags & ENG_FLAG_SUBSCREEN_MAP) {
                    g_game_state.engine_flags = s18->sys_flags & ~ENG_FLAG_SUBSCREEN_MAP;
                    mode_ovl_load_and_spawn(1, 2);
                    g_gameloop_deferred_status_flags = g_gameloop_ctrl.saved_stop_flg;
                    g_gameloop_ctrl.saved_stop_flg = 0;
                    task_sleep(1);
                    g_gameloop_ctrl.mode_req = GAMELOOP_MODE_ROOM_RESUME;
                    g_game_state.engine_flags &= ~ENG_FLAG_MAP_RETURN;
                    goto case3_enter;
                }
                }
                task_sleep(1);
                g_gameloop_ctrl.mode_req = GAMELOOP_MODE_ROOM_RESUME;
                /* fallthrough */

            case GAMELOOP_MODE_ROOM_RESUME:
            case3_enter:
                RE2_PTR_SET(g->cur_actor, Re2Actor, (Re2Actor *)g->player_buf);
                ((Re2Actor *)g->player_buf)->routine.s_word = 0;
                pl_main_update((Re2Actor *)g->player_buf);
            case3_post:
                g_gameloop_deferred_status_flags |= g->status_flags;
                g_game_state.engine_flags &= ~ENG_FLAG_TRANSITION_BUSY;
                g_game_state.status_flags |= STATUS_FLAG_RESUME_MASK;
                if (gameloop_is_fade_flag_set() == 0) {
                    fade_start_channel(GAMELOOP_FADE_CHAN_FLAG, -GAMELOOP_FADE_RATE_MENU, 7, 1);
                }
                if ((g_game_state.engine_flags & ENG_FLAG_COUNT_UP_TIMER) && g->stage_room.word == GAMELOOP_TIMER_FREEZE_ROOM) {
                    if (timer_frm == 0) {
                        timer_frm = GAMELOOP_TIMER_LAST_FRM;
                        g->countdown_secs--;
                    } else {
                        timer_frm--;
                    }
                    timer_sub = timer_frm;
                }
                g_gameloop_ctrl.mode_req = GAMELOOP_MODE_FADE_IN_WAIT;
                break;

            case GAMELOOP_MODE_LOCK_STATUS:
                g_game_state.status_flags |= STATUS_FLAG_LOCK_ALL;
                g_gameloop_ctrl.mode_req = GAMELOOP_MODE_FADE_IN_WAIT;
                break;

            case GAMELOOP_MODE_FADE_IN_WAIT:
                if (fade_is_channel_done(0) != 0) {
                    break;
                }
                g->status_flags = g_gameloop_deferred_status_flags;
                g_gameloop_ctrl.mode_req = 0;
                break;

            case GAMELOOP_MODE_SUSPEND_WAIT:
                while (g_gameloop_ctrl.mode_req == GAMELOOP_MODE_SUSPEND_WAIT) {
                    task_sleep(1);
                }
                break;

            case GAMELOOP_MODE_PC_TERMINAL:
                task_spawn(1, (void *)pc_term_main_loop);
                g_gameloop_ctrl.mode_req = 0;
                goto end_frame;
            }
            }

            if (!(g_game_state.system_flags & SYS_FLAG_LOGIC_SKIP)) {
                if (g_game_state.system_flags & SYS_FLAG_TIMER_ACTIVE) {
                    s32 color = 1;
                    if (g_game_state.engine_flags & ENG_FLAG_COUNT_UP_TIMER) {
                        if (timer_frm >= RE2_FPS || !(g_gameloop_prev_scenario_flags & SYS_FLAG_TIMER_ACTIVE)) {
                            timer_frm = 0;
                            timer_sub = 0;
                            g->countdown_secs++;
                        }
                        msg_printf_large(HUD_TIMER_X, HUD_TIMER_Y, 0, 2, "%2d^%d%d=%d%d",
                                      (s16)((s16)g->countdown_secs / GAMELOOP_SECS_PER_MIN),
                                      (s16)(((s16)g->countdown_secs % GAMELOOP_SECS_PER_MIN) / GAMELOOP_DECIMAL_BASE),
                                      (s16)(((s16)g->countdown_secs % GAMELOOP_SECS_PER_MIN) % GAMELOOP_DECIMAL_BASE),
                                      (s16)(timer_frm / 3),
                                      k_gameloop_timer_subsec_digits[(s16)(timer_sub % 9)]);
                        if ((s16)g->countdown_secs == GAMELOOP_TIMER_MAX_SECS && timer_frm == GAMELOOP_TIMER_MAX_FRM) {
                            timer_sub = 8;
                        } else if (g_gameloop_ctrl.mode_req == 0 && fade_is_channel_done(0) != 0) {
                            if (g->stage_room.word != GAMELOOP_TIMER_FREEZE_ROOM) {
                                timer_frm++;
                                timer_sub = timer_frm;
                            }
                        }
                    } else {
                        if (timer_frm >= RE2_FPS || !(g_gameloop_prev_scenario_flags & SYS_FLAG_TIMER_ACTIVE)) {
                            timer_frm = 0;
                            timer_sub = 8;
                            g->countdown_secs--;
                        }
                        if ((s16)g->countdown_secs < GAMELOOP_SECS_PER_MIN) {
                            color = 2;
                        }
                        if ((s16)g->countdown_secs >= 0) {
                            msg_printf_large(HUD_TIMER_X, HUD_TIMER_Y, color, 2, "%2d^%d%d=%d%d",
                                          (s16)((s16)g->countdown_secs / GAMELOOP_SECS_PER_MIN),
                                          (s16)(((s16)g->countdown_secs % GAMELOOP_SECS_PER_MIN) / GAMELOOP_DECIMAL_BASE),
                                          (s16)(((s16)g->countdown_secs % GAMELOOP_SECS_PER_MIN) % GAMELOOP_DECIMAL_BASE),
                                          9 - (s16)(timer_frm / 3),
                                          timer_sub);
                        } else {
                            msg_printf_large(HUD_TIMER_X, HUD_TIMER_Y, 2, 0, " 0^00=00");
                        }
                        if ((s16)g->countdown_secs < 0) {
                            {
                            s32 ok = (g_gameloop_ctrl.mode_req == 0 && fade_is_channel_done(0) != 0 && task_get_state(1) == 0);
                            if (ok) {
                                g_game_state.system_flags &= ~SYS_FLAG_TIMER_ACTIVE;
                                timer_frm = 0;
                                timer_sub = 0;
                                g_game_state.engine_flags |= ENG_FLAG_GAME_OVER;
                            }
                            }
                            goto after_logic;
                        }
                        if (g_gameloop_ctrl.mode_req == 0 && fade_is_channel_done(0) != 0) {
                            timer_sub -= 3;
                            timer_frm++;
                            if (timer_sub <= 0) {
                                timer_sub = 8;
                            }
                        }
                    }
                }

                g_gameloop_prev_scenario_flags = g->system_flags;
                if (RE2_FPTR_GET(g->pre_update_cb, GameloopCbFn) != NULL) {
                    RE2_FPTR_GET(g->pre_update_cb, GameloopCbFn)();
                }
                if (!(g_game_state.system_flags & SYS_FLAG_CAM_LOCKED)) {
                    camutil_check_camera_zones(0);
                }
                scd_run_room_main_scripts();

                if (task_get_state(1) == 0 && g_cam_cut_pending_flag == 0 && g_gameloop_ctrl.mode_req == 0 &&
                    !(g_game_state.system_flags & SYS_FLAG_MENU_PENDING) && !(g_game_state.status_flags & STATUS_FLAG_CUTSCENE) &&
                    ((Re2Actor *)g->player_buf)->invuln_timer == 0 && !(g_game_state.engine_flags & ENG_FLAG_MENU_BLOCK_MASK)) {
                    if ((g_game_state.pad_trig & GAMELOOP_PAD_START_BIT) && !(g_game_state.system_flags & SYS_FLAG_OPEN_MENU_REQ)) {
                        g_game_state.engine_flags |= ENG_FLAG_PAUSE_MENU_REQ;
                        g_game_state.system_flags |= SYS_FLAG_OPEN_MENU_REQ;
                    }
                    if ((g_game_state.pad_press & GAMELOOP_PAD_ITEM_MENU) && !(g_game_state.system_flags & SYS_FLAG_MENU_LOCKED)) {
                        g_game_state.system_flags |= SYS_FLAG_OPEN_MENU_REQ;
                    }
                    if ((g_game_state.pad_trig & GAMELOOP_PAD_MAP_BTN) && !(g_game_state.system_flags & SYS_FLAG_MENU_LOCKED)) {
                        g_game_state.system_flags |= SYS_FLAG_OPEN_MENU_REQ;
                        g_stat_work_screen_mode = 3;
                    }
                    if (g_game_state.system_flags & SYS_FLAG_OPEN_MENU_REQ) {
                        g_game_state.system_flags |= SYS_FLAG_MENU_PENDING;
                        g_gameloop_ctrl.saved_stop_flg = g->status_flags;
                        g_gameloop_ctrl.mode_req = 1;
                        g_game_state.status_flags |= STATUS_FLAG_LOCK_ALL;
                        if (g_stat_work_screen_mode != 2) {
                            sndmgr_queue_sfx_3d(GAMELOOP_SFX_MENU_OPEN, 0);
                        }
                        goto after_logic;
                    }
                }

                camutil_prof_noop_a();
                g_gameloop_ctrl.logic_ticked |= 1;
                {
                    Re2Actor *pl1 = (Re2Actor *)g->player_buf;
                    RE2_PTR_CELL(Re2Actor) *ap;
                    g->active_em_slot.s = g->active_em_slot.b[1];
                    for (ap = &g->actor_list[1]; ap != RE2_PTR_GET(g->actor_list_end, RE2_PTR_CELL(Re2Actor)); ap++) {
                        Re2Actor *a = RE2_PTR_GET(*ap, Re2Actor);
                        if ((RE2_PTR_ADDR(a) << 1) & 1U) { a->rot_y.s = timer_frm; a->probe_x = timer_frm; }
                        RE2_PTR_SET(g->cur_actor, Re2Actor, a);
                        if ((a->be_flg & BE_FLAG_ALIVE) && !(a->status_flags & S16_SIGN_BIT)) {
                            s32 dx = a->pos_x.w - pl1->pos_x.w;
                            s32 dz = a->pos_z.w - pl1->pos_z.w;
                            a->dist_to_player = gte_sqrt_u32(dx * dx + dz * dz);
                            RE2_FPTR_GET(g->enemy_funcs[a->id - EM_ID_ZOMBIE_COP], ActorCbFn)(a);
                        }
                    }
                }
                {
                    u32 sec_ofs = sizeof(g->low_region);
                    Re2Actor *pl = (Re2Actor *)g->player_buf;
                    RE2_PTR_STORE(&((Re2GameStateHi *)&g->low_region[sec_ofs])->pad_26c[0x1C], Re2Actor, pl);
                    if (!(pl->status_flags & S16_SIGN_BIT)) {
                        pl_main_update(pl);
                        col_resolve_actor_mask(pl);
                        col_check_actor_bg(pl, GAMELOOP_PL_COL_MASK);
                        camutil_calc_actor_probe_pos(pl);
                        g_gameloop_pl_col_probe_pos.x = pl->probe_x;
                        g_gameloop_pl_col_probe_pos.z = pl->probe_z;
                        pl->move_flags_1ac |= sca_check_actor_collision(&g_gameloop_pl_col_probe_pos, GAMELOOP_PL_COL_RADIUS, 1 << pl->floor_no, GAMELOOP_PL_COL_MASK) << 16;
                    }
                }
                omodel_update_all();
                aot_update_all_actors();
                if (RE2_FPTR_GET(g->post_update_cb, GameloopCbFn) != NULL) {
                    RE2_FPTR_GET(g->post_update_cb, GameloopCbFn)();
                }
            }

            if ((g_game_state.engine_flags & ENG_FLAG_EVENT_GAMEOVER) && task_get_state(1) == 0 && g_cam_cut_pending_flag == 0) {
                mode_ovl_load_and_spawn(1, 3);
                g_game_state.engine_flags &= ~ENG_FLAG_EVENT_GAMEOVER;
            }
        }

    after_logic:
        if (g_game_state.system_flags & SYS_FLAG_MIRROR_ROOM) {
            mirror_setup_reflected_cam();
        }
        if (!(g_game_state.engine_flags & ENG_FLAG_NO_BG_MASKS)) {
            bg_mask_draw_alpha_overlays();
        }
        if (g_gameloop_ctrl.light_type & 1) {
            gameloop_apply_muzzle_light();
        }
        gfx_cam_emit_setup_dl(0);
        {
        RE2_PTR_CELL(Re2Actor) *ap = &g->actor_list[0];
        while (1) {
            Re2Actor *a;
            Re2ShadowSlot *mi;
            if (ap == RE2_PTR_GET(g->actor_list_end, RE2_PTR_CELL(Re2Actor))) {
                break;
            }
            a = RE2_PTR_GET(*ap, Re2Actor);
            RE2_PTR_SET(g->cur_actor, Re2Actor, a);
            if (a->attribute != g_gameloop_skip_actor_id && (a->be_flg & BE_FLAG_ALIVE)) {
                mi = RE2_PTR_GET(a->shadow_slot, Re2ShadowSlot);
                if ((RE2_PTR_ADDR(a) << 1) & 1U) { a->dist_to_player = (s32)RE2_PTR_ADDR(g->player_buf); a->col_x = (s32)RE2_PTR_ADDR(g->player_buf); }
                if (a == (Re2Actor *)g->player_buf) {
                    g_gameloop_pl_floor_probe_off.x = *(u16 *)&a->pad_2a8[6];
                    g_gameloop_pl_floor_probe_off.z = 0;
                    camutil_rotate_vec_y(a->rot_y.s, &g_gameloop_pl_floor_probe_off, &g_gameloop_pl_floor_probe_off);
                    g_gameloop_pl_floor_probe_pos.x = RE2_PTR_GET(mi->follow_pos, Vec3)->x + g_gameloop_pl_floor_probe_off.x;
                    g_gameloop_pl_floor_probe_pos.y = RE2_PTR_GET(mi->follow_pos, Vec3)->y;
                    g_gameloop_pl_floor_probe_pos.z = RE2_PTR_GET(mi->follow_pos, Vec3)->z + g_gameloop_pl_floor_probe_off.z;
                    a->ground_y = sca_query_floor_ceil_y(&g_gameloop_pl_floor_probe_pos, 0, a->type << 8, 0);
                } else {
                    a->ground_y = sca_query_floor_ceil_y(RE2_PTR_GET(mi->follow_pos, Vec3), 0, a->type << 8, 0);
                }
                if (RE2_FPTR_LOAD(&a->pre_render_cb, ActorCbFn) != NULL) {
                    RE2_FPTR_LOAD(&a->pre_render_cb, ActorCbFn)(a);
                }
                skelanim_render_actor(a, RE2_PTR_GET(a->parts, void), a->be_flg, &a->pos_x.w);
                if (g_game_state.system_flags & SYS_FLAG_MIRROR_ROOM) {
                    mirror_render_actor(a);
                }
                shadow_update_slot_pos(mi, a->ground_y + 2, a->rot_y.s, ((u32)a->be_flg & GAMELOOP_ACTOR_SHADOW_BIT) >> 9);
                if (RE2_FPTR_LOAD(&a->morph_cb, ActorCbFn) != NULL) {
                    RE2_FPTR_LOAD(&a->morph_cb, ActorCbFn)(a);
                }
                a->prev_pos_x = a->pos_x.w;
                a->spawn_y = a->pos_y.w;
                a->cdir_x = a->pos_z.w;
                a->cdir_y = a->col_x;
                a->cdir_z = a->col_y;
                a->prev_col_z = a->col_z;
            }
            ap++;
        }
        }

        omodel_render_all();
        gfx_cam_flush_state();
        if (g_gameloop_ctrl.light_type != 0) {
            gameloop_restore_room_light();
        }
        main_kick_primary_rsp_task();
        if (g_gameloop_ctrl.logic_ticked != 0) {
            esp_update_all();
        }
        esprnd_render_if_enabled();
        shadow_render_all();
        screen_quake_update();

    end_frame:
        if (g_game_state.engine_flags & ENG_FLAG_ENDING_CHAIN) {
            fade_set_bg_clear_mode(2, 1);
        }
        task_sleep(1);
        if (g_game_state.engine_flags & ENG_FLAG_ENDING_CHAIN) {
            mode_ovl_load_and_chain(6);
        }
    }
    if (!(g_game_state.engine_flags & ENG_FLAG_COUNT_UP_TIMER) && !(g_game_state.system_flags & SYS_FLAG_EASY_OR_SPECIAL) &&
        (g_game_state.engine_flags & ENG_FLAG_NO_SAVE_MASK) == ENG_FLAG_SCENARIO_CLEAR && bitflag_test(&g->scenario_flags, 6) == 0 &&
        g->save_count == 0) {
        g_game_state.engine_flags |= ENG_FLAG_NO_SAVE_BONUS;
    }

exit_main:
    pad_rumble_reset_all();
    fade_set_bg_clear_mode(2, 1);
    g_pad_menu_mode_stack >>= 1;
    if ((g_game_state.engine_flags & ENG_FLAG_DEMO_MODE) && g_screen_fade_ctrl.demo_fast_fade == 0) {
        main_reset_global_game_state();
        g_screen_fade_ctrl.intro_sync_state = 0;
        g_game_state.engine_flags |= ENG_FLAG_DEMO_WAIT_EXIT;
        task_spawn(1, (void *)gameloop_wait_demo_exit);
    } else {
        g_title_return_mode = 1;
        if ((RE2_PTR_ADDR(g) << 1) & 1U) { g_cam_cut_pending_flag = g_title_return_mode; g_cam_cut_pending_flag = g_title_return_mode; }
        main_reset_global_game_state();
    }
    task_chain(&g_title_ovl_base);
}

void gameloop_wait_demo_exit(void) {
    while (((Re2ScreenFadeCtrl *)&g_screen_fade_ctrl)->intro_sync_state == 0) {
        task_sleep(1);
    }
    g_demo_skip_flag = 0;
    task_exit();
}

void gameloop_exec_room_transition(void) {
    DoorData *d;
    s32 prev_room;

    pad_rumble_reset_all();
    while (((Re2GameState *)&g_game_state)->sys_flags & ENG_FLAG_ROOM_TRANS_REQ) {
        task_sleep(1);
    }
    if (g_gameloop_enable_door_trans != 0) {
        g_snd_door_edh_loaded_flag = 0;
        task_spawn(1, k_doortrans_task_entry);
    }
    task_sleep(1);
    d = RE2_PTR_GET(((Re2GameState *)&g_game_state)->active_door, DoorData);
    ((Re2GameState *)&g_game_state)->player_pos_x.w = ((Re2GameState *)&g_game_state)->pl_col_x = ((Re2GameState *)&g_game_state)->pl_prev_x = d->dest_x;
    ((Re2GameState *)&g_game_state)->player_pos_y.w = ((Re2GameState *)&g_game_state)->pl_prev_y = d->dest_y;
    ((Re2GameState *)&g_game_state)->player_pos_z.w = ((Re2GameState *)&g_game_state)->pl_col_z = ((Re2GameState *)&g_game_state)->pl_prev_z = d->dest_z;
    ((Re2GameState *)&g_game_state)->pl_rot_y = d->dest_rot_y;
    ((Re2GameState *)&g_game_state)->player_floor_idx = d->dest_floor;
    ((Re2GameState *)&g_game_state)->player_ground_y = -(((Re2GameState *)&g_game_state)->player_floor_idx * GAMELOOP_FLOOR_HEIGHT_UNIT);
    main_set_room_camera_cut(d->dest_cut);
    prev_room = ((Re2GameState *)&g_game_state)->stage_no;
    ((Re2GameState *)&g_game_state)->prev_room_cut = ((prev_room + 1) << 8) + ((Re2GameState *)&g_game_state)->room_no;
    ((Re2GameState *)&g_game_state)->room_no = RE2_PTR_GET(((Re2GameState *)&g_game_state)->active_door, DoorData)->dest_room;
    if (prev_room != RE2_PTR_GET(((Re2GameState *)&g_game_state)->active_door, DoorData)->dest_stage) {
        ((Re2GameState *)&g_game_state)->stage_no = RE2_PTR_GET(((Re2GameState *)&g_game_state)->active_door, DoorData)->dest_stage;
        rdt_room_reset_heap();
    }
    bgm_ctrl_room_fadeout_bgm();
    shadow_system_init();
    rdt_room_load_all();
    while (((Re2GameState *)&g_game_state)->sys_flags & ENG_FLAG_DOOR_WAIT) {
        task_sleep(1);
    }
    camutil_switch_camera_cut(((Re2GameState *)&g_game_state)->cam_id);
    analog_cam_update_yaw();
    fade_set_bg_clear_mode(0, 0);
    camutil_check_camera_zones(1);
    g_cam_cut_pending_flag = 1;
    task_sleep(1);
    if (((Re2GameState *)&g_game_state)->status_flg & SYS_FLAG_POST_TRANS_CLR) {
        ((Re2GameState *)&g_game_state)->status_flg &= ~SYS_FLAG_POST_TRANS_CLR;
    }
}

enum MuzzleFlashFrame {
    MUZZLE_FLASH_FRAME_FULL = 0,
    MUZZLE_FLASH_FRAME_HALF = 1
};

void gameloop_apply_muzzle_light(void) {
    Re2SVec sv;
    RoomLightData *lt;
    Re2GameLoopCtrl *p;

    lt = &RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)&g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, RoomLightData)[((Re2GameState *)&g_game_state)->cam_id];
    camutil_byte_copy(g_gameloop_saved_room_light, lt, GAMELOOP_ROOM_LIGHT_SIZE);
    p = (Re2GameLoopCtrl *)(g_gameloop_saved_room_light - 8);
    lt->light_type = 0;
    lt->brightness = 1;
    if (!(p->light_type & GAMELOOP_MUZZLE_CUSTOM_FLG)) {
        sv.vx = GAMELOOP_MUZZLE_FWD_OFS;
        sv.vy = 0;
        sv.vz = 0;
        camutil_rotate_vec_y(((Re2GameState *)&g_game_state)->pl_rot_y, &sv, &sv);
        p->pos_y = -GAMELOOP_MUZZLE_Y_OFS;
        *(u8 *)&p->color_r = GAMELOOP_MUZZLE_RGB_R;
        *(u8 *)&p->color_g = GAMELOOP_MUZZLE_RGB_G;
        *(u8 *)&p->color_b = GAMELOOP_MUZZLE_RGB_B;
        p->pos_x = ((Re2GameState *)&g_game_state)->player_pos_x.w + sv.vx;
        p->pos_z = ((Re2GameState *)&g_game_state)->player_pos_z.w + sv.vz;
    }
    switch (p->light_mode) {
    case MUZZLE_FLASH_FRAME_FULL:
        if (lt->color_r < (u8)p->color_r) lt->color_r = (u8)p->color_r;
        if (lt->color_g < (u8)p->color_g) lt->color_g = (u8)p->color_g;
        if (lt->color_b < (u8)p->color_b) lt->color_b = (u8)p->color_b;
        p->light_mode++;
        break;
    case MUZZLE_FLASH_FRAME_HALF:
        if (lt->color_r < ((u8)p->color_r >> 1)) lt->color_r = (u8)p->color_r >> 1;
        if (lt->color_g < ((u8)p->color_g >> 1)) lt->color_g = (u8)p->color_g >> 1;
        if (lt->color_b < ((u8)p->color_b >> 1)) lt->color_b = (u8)p->color_b >> 1;
        p->light_mode++;
        break;
    }
    lt->pos_x = g_gameloop_ctrl.pos_x;
    lt->pos_y = g_gameloop_ctrl.pos_y;
    {
        s16 t = g_gameloop_ctrl.pos_z;
        lt->brightness = GAMELOOP_MUZZLE_BRIGHTNESS;
        lt->pos_z = t;
    }
}

void gameloop_restore_room_light(void) {
    u8 *p;
    camutil_byte_copy(RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)&g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, u8) + ((Re2GameState *)&g_game_state)->cam_id * GAMELOOP_ROOM_LIGHT_SIZE, g_gameloop_saved_room_light, GAMELOOP_ROOM_LIGHT_SIZE);
    p = g_gameloop_saved_room_light - 8;
    if (p[2] >= 2) {
        p[1] = 0;
        p[2] = 0;
    }
}

void gameloop_sync_costume_nibble(void) {
    if (g_gameloop_saved_costume_nibble == -1) {
        g_gameloop_saved_costume_nibble = (s8)(((Re2GameState *)&g_game_state)->opt_flags >> 4);
    } else {
        ((Re2GameState *)&g_game_state)->opt_flags = (((Re2GameState *)&g_game_state)->opt_flags & BIT_MASK_4) | (((u8)g_gameloop_saved_costume_nibble & BIT_MASK_4) << 4);
    }
}

void gameloop_init_hook_noop(void) {

}

s32 gameloop_is_fade_flag_set(void) {
    return bitflag_test(&g_common_flags, GAMELOOP_COMMON_FLAG_NO_FADE) != 0;
}
