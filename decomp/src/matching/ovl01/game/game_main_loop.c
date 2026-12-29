/* ovl01/game/game_main_loop.c (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
typedef struct {
    u8 pad00[0x14];
    Vec3 *root_pos;
} ModelInfo;
typedef struct Actor Actor;
struct Actor {
    u32 flags;
    s32 state_word;
    u8 id;
    u8 floor_level;
    u8 pad0A[2];
    u8 slot_idx;
    u8 pad0D[0x1B];
    s32 x;
    s32 y;
    s32 z;
    u16 prev_x;
    u16 prev_y;
    u16 prev_z;
    u16 prev_col_x;
    u16 prev_col_y;
    u16 prev_col_z;
    u8 pad40[0x26];
    s16 rot_y;
    u8 pad68[0xB8];
    s32 col_x;
    s32 col_y;
    s32 col_z;
    u8 pad12C[0x76];
    u8 floor_mask_idx;
    u8 pad1A3[7];
    u16 attr_flags;
    u32 col_hit_flags;
    u8 pad1B0[0x48];
    s16 probe_x;
    s16 probe_y;
    s16 probe_z;
    u8 pad1FE[0xA];
    ModelInfo *shadow_info;
    u8 pad20C[0x28];
    s32 parts_ptr;
    u8 pad238[0x26];
    u16 ground_y;
    u8 pad260[0xF];
    u8 invuln_timer;
    u8 pad270[0x1C];
    s32 dist_to_player;
    u8 pad290[0x10];
    void (*pre_render_cb)(Actor *);
    void (*post_render_cb)(Actor *);
    u8 pad2A8[6];
    u16 floor_probe_ofs;
};
typedef struct {
    u8 pad00[0x288];
    Actor *cur_actor;
    u8 pad28C[0x1A3C - 0x28C];
    u32 engine_flags;
    u8 pad2[0x1C];
    u32 system_flags;
} GameStateMainSub18000;
typedef struct {
    u8 low_region[0x18000];
    u8 sec_18000[0x25E];
    u16 pad_trig;
    u8 pad18260[8];
    u32 pad_press;
    u8 pad1826C[0x1C];
    Actor *cur_actor;
    Actor **actor_list_end;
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
    Actor player;
    u8 pad_after_player[0x19D38 - (0x19A80 + sizeof(Actor))];
    Actor *actor_list[34];
    void (*enemy_funcs[64])(Actor *);
    u8 pad_to_20F56[0x20F56 - (0x19DC0 + 64 * 4)];
    u16 demo_frame_counter;
    u8 pad20F58[0x31C];
    void (*pre_update_cb)(void);
    void (*post_update_cb)(void);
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
    u8 pad00[0xCC];
    u8 logic_paused;
    s8 demo_wait_flag;
    u8 fade_state;
    u8 demo_fast_fade;
} ScreenFadeCtrlMainView;
typedef struct {
    u8 pad00[0xD00C];
    u8 dialog_flags;
} MsgWork;
typedef struct {
    u8 loop_mode;
    u8 muzzle_light_active;
    u8 pad02[0x3E];
    u32 logic_ticked;
    u32 saved_status_flags;
    u8 pad48[0x34];
    u16 demo_max_frames;
    u8 pad7E[0x710];
    u8 demo_next_code;
} MainCtrl;
typedef struct {
    u8 pad[0xCD];
    u8 demo_wait_flag;
} ScreenFadeDemoWaitView;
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
    u8 pad0[0x184A8];
    DoorData *active_door;
    u8 pad184AC[0x1590];
    u32 engine_flags;
    u8 pad19A40[0x1C];
    u32 system_flags;
    u8 pad19A60[0x48];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
    s16 pl_prev_x;
    s16 pl_prev_y;
    s16 pl_prev_z;
    u8 pad19ABA[0x2C];
    s16 pl_rot_y;
    u8 pad19AE8[0x13A];
    u8 pl_floor_level;
    u8 pad19C23[0x11];
    s16 pl_col_x;
    s16 pl_col_z;
    u8 pad19C38[0xA6];
    s16 pl_ground_y;
    u8 pad19CE0[0x7918];
    s16 cur_stage;
    u16 cur_room;
    s16 cur_camera_cut;
    u16 prev_stage_room;
} GameStateRoomTransView;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[3];
    s8 light_type;
    u8 pad4[6];
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 padD[0xF];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    u8 pad22[4];
    s16 brightness;
} RoomLightData;
typedef struct {
    u8 pad0[0x2C];
    RoomLightData *lights;
} RdtHeaderLightView;
typedef struct {
    u8 pad0[0x1827C];
    RdtHeaderLightView *cur_rdt_hdr;
    u8 pad18280[0x1828];
    s32 pl_pos_x;
    u8 pad19AAC[4];
    s32 pl_pos_z;
    u8 pad19AB4[0x32];
    s16 pl_rot_y;
    u8 pad19AE8[0x7B14];
    s16 cur_camera_cut;
} GameStateMuzzleLightView;
typedef struct {
    u8 pad0;
    u8 muzzle_flags;
    u8 flash_frame;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 pad6[2];
    u8 saved_light_buf[0x28];
    s32 light_x;
    s32 light_y;
    s32 light_z;
} GameloopMuzzleLightCtrl;
typedef struct {
    u8 pad[0x2C];
    u8 *lights_raw;
} RdtHeaderRestoreView;
typedef struct {
    u8 pad0[0x1827C];
    RdtHeaderRestoreView *cur_rdt_hdr;
    u8 pad1[0x937C];
    s16 cur_camera_cut;
} GameStateLightRestoreView;
typedef struct {
    u8 pad[0x21962];
    u8 costume_flags;
} GameStateCostumeView;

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
extern MsgWork g_msg_work;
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
extern ScreenFadeCtrlMainView g_screen_fade_ctrl;
extern MainCtrl g_gameloop_ctrl;

extern s32 bitflag_test(void *, s32);
extern void camutil_rotate_vec_y(s16, void *, void *);

void sprintf(char *, char *, ...);
void main_kick_primary_rsp_task(void);
void fade_set_bg_clear_mode(s32, s32);
void fade_start_channel(s32, s32, s32, s32);
void fade_set_channel_rect(s32, s32, s32, s32);
s32 fade_is_channel_done(s32);
void main_reset_global_game_state(void);
void shadow_update_slot_pos(ModelInfo *, s16, s16, u32);
void shadow_render_all(void);
void esp_update_all(void);
s32 gte_sqrt_u32(s32);
void gfx_cam_flush_state(void);
void gfx_cam_emit_setup_dl(s32);
void mirror_render_actor(Actor *);
void mirror_setup_reflected_cam(void);
void msg_printf_small(s32, s32, s32, s32, char *, ...);
void msg_printf_large(s32, s32, s32, s32, char *, ...);
void mode_ovl_load_and_spawn(s32, s32);
void mode_ovl_load_and_chain(s32);
void task_spawn(s32, void *);
void task_sleep(s32);
void task_chain(void *);
s32 task_get_state(s32);
void col_resolve_actor_mask(Actor *);
void col_check_actor_bg(Actor *, s32);
void omodel_update_all(void);
void omodel_render_all(void);
void pad_rumble_reset_all(void);
void pc_term_main_loop(void);
void pl_main_update(Actor *);
void bg_mask_draw_alpha_overlays(void);
u32 sca_check_actor_collision(Vec3 *, s32, s32, s32);
u16 sca_query_floor_ceil_y(Vec3 *, s32, s32, s32);
void scd_run_room_main_scripts(void);
void aot_update_all_actors(void);
void screen_quake_update(void);
void bgm_ctrl_clear_non_looping_se(void);
void sndmgr_queue_sfx_3d(s32, s32);
void camutil_calc_actor_probe_pos(Actor *);
void camutil_prof_noop_a(void);
void camutil_check_camera_zones(s32);
void esprnd_render_if_enabled(void);
void skelanim_render_actor(Actor *, s32, u32, s32 *);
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
    if (g->engine_flags & 0x2000) {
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
        if (!(g_game_state.engine_flags & 0x40000000)) {
            break;
        }
        if (g_wpn_emd_area_overflow_bytes != 0) {
            msg_printf_small(0xA, 0x32, 0, 0, "PL EMD AREA overflow by %d bytes", g_wpn_emd_area_overflow_bytes);
        }
        if (0) {
            msg_printf_small(0xA, 0x32, 0, 0, "ROOM AREA overflow by %d bytes", 0);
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
            msg_printf_small(0xC8, 0x14, 0, 0, "%s", buf);
        }
        if (g_debug_hud_enable != 0) {
            sprintf(buf, "%1x%02x%1x", g_game_state.stage_room.parts.stage_id + 1, g_game_state.stage_room.parts.room_id, g_game_state.cur_camera_cut);
            msg_printf_small(0xBE, 0x23, 0, 0, buf);
            sprintf(buf, "%s", g_boot_build_version_str);
            msg_printf_small(0xBE, 0x32, 0, 0, buf);
            sprintf(buf, "0x%08x", arena_get_free_bytes());
            msg_printf_small(0xBE, 0x41, 0, 0, buf);
            sprintf(buf, "0x%08x", g_rdt_min_free_mem_bytes);
            msg_printf_small(0xBE, 0x50, 0, 0, buf);
            sprintf(buf, "0x%08x", g_rdt_min_free_mem_bytes);
            msg_printf_small(0xBE, 0x50, 0, 0, buf);
            sprintf(buf, "%04x %04x", g_main_dl_3d_peak_len, g_main_dl_ovl0_peak_len);
            msg_printf_small(0xBE, 0x5F, 0, 0, buf);
            sprintf(buf, "%04x", g_main_dl_ovl1_peak_len);
            msg_printf_small(0xBE, 0x6E, 0, 0, buf);
        }

        g_gameloop_ctrl.logic_ticked = 0;
        if (g_screen_fade_ctrl.logic_paused == 0) {
            if (g_game_state.engine_flags & 4) {
                if (++timer_frm == 0x10) {
                    mode_ovl_load_and_spawn(1, 3);
                    g_msg_work.dialog_flags = 0;
                    timer_frm = -0x7530;
                }
                goto after_logic;
            }

            if ((g_game_state.engine_flags & 0x2000) && g_gameloop_ctrl.loop_mode == 0 && g->demo_frame_counter > g_gameloop_ctrl.demo_max_frames) {
                g->demo_exit_code = g_gameloop_ctrl.demo_next_code;
                g_game_state.status_flags |= 0xFF000000;
                if (g_screen_fade_ctrl.demo_fast_fade != 0) {
                    fade_start_channel(0x200, 0x800, 7, 1);
                } else {
                    fade_start_channel(0x200, 0x200, 7, 1);
                }
                g_gameloop_ctrl.loop_mode = 2;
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
            switch (g_gameloop_ctrl.loop_mode) {
            case GAMELOOP_MODE_FADE_OUT_PREP:
                if (g_msg_work.dialog_flags & 0x80) {
                    break;
                }
                if (fade_is_channel_done(0) == 0) {
                    break;
                }
                g_game_state.status_flags |= 0xFF000000;
                if (!(g_game_state.system_flags & 0x8000) && !(g_game_state.engine_flags & 0x40000)) {
                    g_game_state.engine_flags |= 0x10000;
                    fade_set_bg_clear_mode(1, 0);
                    g->status_flags = 0;
                    g_gameloop_deferred_status_flags = 0;
                    g_game_state.engine_flags |= 0x4000;
                    gameloop_exec_room_transition();
                    goto case3_post;
                }
                fade_start_channel(0x200, 0x1800, 7, 1);
                g_gameloop_ctrl.loop_mode = 2;
                /* fallthrough */

            case GAMELOOP_MODE_OVERLAY_OR_WAIT:
                if (fade_is_channel_done(0) == 0) {
                    break;
                }
                fade_start_channel(0x200, 0, 7, 1);
                fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
                task_sleep(2);
                if ((g_game_state.engine_flags & 0x2000) && g->demo_frame_counter > g_gameloop_ctrl.demo_max_frames) {
                    goto demo_end;
                }
                {
                GameStateMainSub18000 *s18;
                g->status_flags = 0;
                g_gameloop_deferred_status_flags = 0;
                s18 = (GameStateMainSub18000 *)((u32)g_game_state.sec_18000 | (((u32)g_game_state.sec_18000 << 1) & 1U));
                s18->engine_flags |= 0x4000;
                if (s18->system_flags & 0x8000) {
                    if (s18->engine_flags & 0x08000000) {
                        s18->engine_flags &= ~0x08000000;
                        pad_rumble_reset_all();
                        g_pad_rumble_stop_req = 1;
                        mode_ovl_load_and_spawn(1, 4);
                    } else {
                        pad_rumble_reset_all();
                        g_pad_rumble_stop_req = 1;
                        mode_ovl_load_and_spawn(1, 8);
                        task_sleep(1);
                    }
                    g_gameloop_deferred_status_flags = g_gameloop_ctrl.saved_status_flags;
                    g_gameloop_ctrl.saved_status_flags = 0;
                    g_game_state.system_flags &= ~0x40;
                    g_game_state.system_flags &= ~0x8000;
                } else if (s18->engine_flags & 0x40000) {
                    g_game_state.engine_flags = s18->engine_flags & ~0x40000;
                    mode_ovl_load_and_spawn(1, 2);
                    g_gameloop_deferred_status_flags = g_gameloop_ctrl.saved_status_flags;
                    g_gameloop_ctrl.saved_status_flags = 0;
                    task_sleep(1);
                    g_gameloop_ctrl.loop_mode = 3;
                    g_game_state.engine_flags &= ~0x400;
                    goto case3_enter;
                }
                }
                task_sleep(1);
                g_gameloop_ctrl.loop_mode = 3;
                /* fallthrough */

            case GAMELOOP_MODE_ROOM_RESUME:
            case3_enter:
                g->cur_actor = &g->player;
                g->player.state_word = 0;
                pl_main_update(&g->player);
            case3_post:
                g_gameloop_deferred_status_flags |= g->status_flags;
                g_game_state.engine_flags &= ~0x4000;
                g_game_state.status_flags |= 0xEF000000;
                if (gameloop_is_fade_flag_set() == 0) {
                    fade_start_channel(0x200, -0x1800, 7, 1);
                }
                if ((g_game_state.engine_flags & 8) && g->stage_room.word == 0x1C) {
                    if (timer_frm == 0) {
                        timer_frm = 0x1D;
                        g->countdown_secs--;
                    } else {
                        timer_frm--;
                    }
                    timer_sub = timer_frm;
                }
                g_gameloop_ctrl.loop_mode = 5;
                break;

            case GAMELOOP_MODE_LOCK_STATUS:
                g_game_state.status_flags |= 0xFF000000;
                g_gameloop_ctrl.loop_mode = 5;
                break;

            case GAMELOOP_MODE_FADE_IN_WAIT:
                if (fade_is_channel_done(0) != 0) {
                    break;
                }
                g->status_flags = g_gameloop_deferred_status_flags;
                g_gameloop_ctrl.loop_mode = 0;
                break;

            case GAMELOOP_MODE_SUSPEND_WAIT:
                while (g_gameloop_ctrl.loop_mode == 6) {
                    task_sleep(1);
                }
                break;

            case GAMELOOP_MODE_PC_TERMINAL:
                task_spawn(1, (void *)pc_term_main_loop);
                g_gameloop_ctrl.loop_mode = 0;
                goto end_frame;
            }
            }

            if (!(g_game_state.system_flags & 0x01000000)) {
                if (g_game_state.system_flags & 0x08000000) {
                    s32 color = 1;
                    if (g_game_state.engine_flags & 8) {
                        if (timer_frm >= 0x1E || !(g_gameloop_prev_scenario_flags & 0x08000000)) {
                            timer_frm = 0;
                            timer_sub = 0;
                            g->countdown_secs++;
                        }
                        msg_printf_large(0x68, 0x20, 0, 2, "%2d^%d%d=%d%d",
                                      (s16)((s16)g->countdown_secs / 60),
                                      (s16)(((s16)g->countdown_secs % 60) / 10),
                                      (s16)(((s16)g->countdown_secs % 60) % 10),
                                      (s16)(timer_frm / 3),
                                      k_gameloop_timer_subsec_digits[(s16)(timer_sub % 9)]);
                        if ((s16)g->countdown_secs == 0x176F && timer_frm == 0x1B) {
                            timer_sub = 8;
                        } else if (g_gameloop_ctrl.loop_mode == 0 && fade_is_channel_done(0) != 0) {
                            if (g->stage_room.word != 0x1C) {
                                timer_frm++;
                                timer_sub = timer_frm;
                            }
                        }
                    } else {
                        if (timer_frm >= 0x1E || !(g_gameloop_prev_scenario_flags & 0x08000000)) {
                            timer_frm = 0;
                            timer_sub = 8;
                            g->countdown_secs--;
                        }
                        if ((s16)g->countdown_secs < 60) {
                            color = 2;
                        }
                        if ((s16)g->countdown_secs >= 0) {
                            msg_printf_large(0x68, 0x20, color, 2, "%2d^%d%d=%d%d",
                                          (s16)((s16)g->countdown_secs / 60),
                                          (s16)(((s16)g->countdown_secs % 60) / 10),
                                          (s16)(((s16)g->countdown_secs % 60) % 10),
                                          9 - (s16)(timer_frm / 3),
                                          timer_sub);
                        } else {
                            msg_printf_large(0x68, 0x20, 2, 0, " 0^00=00");
                        }
                        if ((s16)g->countdown_secs < 0) {
                            {
                            s32 ok = (g_gameloop_ctrl.loop_mode == 0 && fade_is_channel_done(0) != 0 && task_get_state(1) == 0);
                            if (ok) {
                                g_game_state.system_flags &= ~0x08000000;
                                timer_frm = 0;
                                timer_sub = 0;
                                g_game_state.engine_flags |= 4;
                            }
                            }
                            goto after_logic;
                        }
                        if (g_gameloop_ctrl.loop_mode == 0 && fade_is_channel_done(0) != 0) {
                            timer_sub -= 3;
                            timer_frm++;
                            if (timer_sub <= 0) {
                                timer_sub = 8;
                            }
                        }
                    }
                }

                g_gameloop_prev_scenario_flags = g->system_flags;
                if (g->pre_update_cb != NULL) {
                    g->pre_update_cb();
                }
                if (!(g_game_state.system_flags & 0x100)) {
                    camutil_check_camera_zones(0);
                }
                scd_run_room_main_scripts();

                if (task_get_state(1) == 0 && g_cam_cut_pending_flag == 0 && g_gameloop_ctrl.loop_mode == 0 &&
                    !(g_game_state.system_flags & 0x40) && !(g_game_state.status_flags & 0x01000000) &&
                    g->player.invuln_timer == 0 && !(g_game_state.engine_flags & 0x04000200)) {
                    if ((g_game_state.pad_trig & 0x100) && !(g_game_state.system_flags & 0x8000)) {
                        g_game_state.engine_flags |= 0x08000000;
                        g_game_state.system_flags |= 0x8000;
                    }
                    if ((g_game_state.pad_press & 0x4000) && !(g_game_state.system_flags & 0x10)) {
                        g_game_state.system_flags |= 0x8000;
                    }
                    if ((g_game_state.pad_trig & 2) && !(g_game_state.system_flags & 0x10)) {
                        g_game_state.system_flags |= 0x8000;
                        g_stat_work_screen_mode = 3;
                    }
                    if (g_game_state.system_flags & 0x8000) {
                        g_game_state.system_flags |= 0x40;
                        g_gameloop_ctrl.saved_status_flags = g->status_flags;
                        g_gameloop_ctrl.loop_mode = 1;
                        g_game_state.status_flags |= 0xFF000000;
                        if (g_stat_work_screen_mode != 2) {
                            sndmgr_queue_sfx_3d(0x04060000, 0);
                        }
                        goto after_logic;
                    }
                }

                camutil_prof_noop_a();
                g_gameloop_ctrl.logic_ticked |= 1;
                {
                    Actor *pl1 = &g->player;
                    Actor **ap;
                    g->active_em_slot.s = g->active_em_slot.b[1];
                    for (ap = &g->actor_list[1]; ap != g->actor_list_end; ap++) {
                        Actor *a = *ap;
                        if (((u32)a << 1) & 1U) { a->rot_y = timer_frm; a->probe_x = timer_frm; }
                        g->cur_actor = a;
                        if ((a->flags & 1) && !(a->attr_flags & 0x8000)) {
                            s32 dx = a->x - pl1->x;
                            s32 dz = a->z - pl1->z;
                            a->dist_to_player = gte_sqrt_u32(dx * dx + dz * dz);
                            g->enemy_funcs[a->id - 0x10](a);
                        }
                    }
                }
                {
                    u32 sec_ofs = sizeof(g->low_region);
                    Actor *pl = &g->player;
                    ((GameStateMainSub18000 *)&g->low_region[sec_ofs])->cur_actor = pl;
                    if (!(pl->attr_flags & 0x8000)) {
                        pl_main_update(pl);
                        col_resolve_actor_mask(pl);
                        col_check_actor_bg(pl, 0x8000);
                        camutil_calc_actor_probe_pos(pl);
                        g_gameloop_pl_col_probe_pos.x = pl->probe_x;
                        g_gameloop_pl_col_probe_pos.z = pl->probe_z;
                        pl->col_hit_flags |= sca_check_actor_collision(&g_gameloop_pl_col_probe_pos, 0x1C2, 1 << pl->floor_mask_idx, 0x8000) << 16;
                    }
                }
                omodel_update_all();
                aot_update_all_actors();
                if (g->post_update_cb != NULL) {
                    g->post_update_cb();
                }
            }

            if ((g_game_state.engine_flags & 0x04000000) && task_get_state(1) == 0 && g_cam_cut_pending_flag == 0) {
                mode_ovl_load_and_spawn(1, 3);
                g_game_state.engine_flags &= ~0x04000000;
            }
        }

    after_logic:
        if (g_game_state.system_flags & 0x10000) {
            mirror_setup_reflected_cam();
        }
        if (!(g_game_state.engine_flags & 0x100000)) {
            bg_mask_draw_alpha_overlays();
        }
        if (g_gameloop_ctrl.muzzle_light_active & 1) {
            gameloop_apply_muzzle_light();
        }
        gfx_cam_emit_setup_dl(0);
        {
        Actor **ap = &g->actor_list[0];
        while (1) {
            Actor *a;
            ModelInfo *mi;
            if (ap == g->actor_list_end) {
                break;
            }
            a = *ap;
            g->cur_actor = a;
            if (a->slot_idx != g_gameloop_skip_actor_id && (a->flags & 1)) {
                mi = a->shadow_info;
                if (((u32)a << 1) & 1U) { a->dist_to_player = (s32)&g->player; a->col_x = (s32)&g->player; }
                if (a == &g->player) {
                    g_gameloop_pl_floor_probe_off.x = a->floor_probe_ofs;
                    g_gameloop_pl_floor_probe_off.z = 0;
                    camutil_rotate_vec_y(a->rot_y, &g_gameloop_pl_floor_probe_off, &g_gameloop_pl_floor_probe_off);
                    g_gameloop_pl_floor_probe_pos.x = mi->root_pos->x + g_gameloop_pl_floor_probe_off.x;
                    g_gameloop_pl_floor_probe_pos.y = mi->root_pos->y;
                    g_gameloop_pl_floor_probe_pos.z = mi->root_pos->z + g_gameloop_pl_floor_probe_off.z;
                    a->ground_y = sca_query_floor_ceil_y(&g_gameloop_pl_floor_probe_pos, 0, a->floor_level << 8, 0);
                } else {
                    a->ground_y = sca_query_floor_ceil_y(mi->root_pos, 0, a->floor_level << 8, 0);
                }
                if (a->pre_render_cb != NULL) {
                    a->pre_render_cb(a);
                }
                skelanim_render_actor(a, a->parts_ptr, a->flags, &a->x);
                if (g_game_state.system_flags & 0x10000) {
                    mirror_render_actor(a);
                }
                shadow_update_slot_pos(mi, a->ground_y + 2, a->rot_y, (a->flags & 0x400) >> 9);
                if (a->post_render_cb != NULL) {
                    a->post_render_cb(a);
                }
                a->prev_x = a->x;
                a->prev_y = a->y;
                a->prev_z = a->z;
                a->prev_col_x = a->col_x;
                a->prev_col_y = a->col_y;
                a->prev_col_z = a->col_z;
            }
            ap++;
        }
        }

        omodel_render_all();
        gfx_cam_flush_state();
        if (g_gameloop_ctrl.muzzle_light_active != 0) {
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
        if (g_game_state.engine_flags & 0x200000) {
            fade_set_bg_clear_mode(2, 1);
        }
        task_sleep(1);
        if (g_game_state.engine_flags & 0x200000) {
            mode_ovl_load_and_chain(6);
        }
    }
    if (!(g_game_state.engine_flags & 8) && !(g_game_state.system_flags & 0x40000000) &&
        (g_game_state.engine_flags & 0x20080) == 0x20000 && bitflag_test(&g->scenario_flags, 6) == 0 &&
        g->save_count == 0) {
        g_game_state.engine_flags |= 0x80;
    }

exit_main:
    pad_rumble_reset_all();
    fade_set_bg_clear_mode(2, 1);
    g_pad_menu_mode_stack >>= 1;
    if ((g_game_state.engine_flags & 0x2000) && g_screen_fade_ctrl.demo_fast_fade == 0) {
        main_reset_global_game_state();
        g_screen_fade_ctrl.demo_wait_flag = 0;
        g_game_state.engine_flags |= 2;
        task_spawn(1, (void *)gameloop_wait_demo_exit);
    } else {
        g_title_return_mode = 1;
        if (((u32)g << 1) & 1U) { g_cam_cut_pending_flag = g_title_return_mode; g_cam_cut_pending_flag = g_title_return_mode; }
        main_reset_global_game_state();
    }
    task_chain(&g_title_ovl_base);
}

void gameloop_wait_demo_exit(void) {
    while (((ScreenFadeDemoWaitView *)&g_screen_fade_ctrl)->demo_wait_flag == 0) {
        task_sleep(1);
    }
    g_demo_skip_flag = 0;
    task_exit();
}

void gameloop_exec_room_transition(void) {
    DoorData *d;
    s32 prev_room;

    pad_rumble_reset_all();
    while (((GameStateRoomTransView *)&g_game_state)->engine_flags & 0x10000) {
        task_sleep(1);
    }
    if (g_gameloop_enable_door_trans != 0) {
        g_snd_door_edh_loaded_flag = 0;
        task_spawn(1, k_doortrans_task_entry);
    }
    task_sleep(1);
    d = ((GameStateRoomTransView *)&g_game_state)->active_door;
    ((GameStateRoomTransView *)&g_game_state)->pl_pos_x = ((GameStateRoomTransView *)&g_game_state)->pl_col_x = ((GameStateRoomTransView *)&g_game_state)->pl_prev_x = d->dest_x;
    ((GameStateRoomTransView *)&g_game_state)->pl_pos_y = ((GameStateRoomTransView *)&g_game_state)->pl_prev_y = d->dest_y;
    ((GameStateRoomTransView *)&g_game_state)->pl_pos_z = ((GameStateRoomTransView *)&g_game_state)->pl_col_z = ((GameStateRoomTransView *)&g_game_state)->pl_prev_z = d->dest_z;
    ((GameStateRoomTransView *)&g_game_state)->pl_rot_y = d->dest_rot_y;
    ((GameStateRoomTransView *)&g_game_state)->pl_floor_level = d->dest_floor;
    ((GameStateRoomTransView *)&g_game_state)->pl_ground_y = -(((GameStateRoomTransView *)&g_game_state)->pl_floor_level * 1800);
    main_set_room_camera_cut(d->dest_cut);
    prev_room = ((GameStateRoomTransView *)&g_game_state)->cur_stage;
    ((GameStateRoomTransView *)&g_game_state)->prev_stage_room = ((prev_room + 1) << 8) + ((GameStateRoomTransView *)&g_game_state)->cur_room;
    ((GameStateRoomTransView *)&g_game_state)->cur_room = ((GameStateRoomTransView *)&g_game_state)->active_door->dest_room;
    if (prev_room != ((GameStateRoomTransView *)&g_game_state)->active_door->dest_stage) {
        ((GameStateRoomTransView *)&g_game_state)->cur_stage = ((GameStateRoomTransView *)&g_game_state)->active_door->dest_stage;
        rdt_room_reset_heap();
    }
    bgm_ctrl_room_fadeout_bgm();
    shadow_system_init();
    rdt_room_load_all();
    while (((GameStateRoomTransView *)&g_game_state)->engine_flags & 0x2000000) {
        task_sleep(1);
    }
    camutil_switch_camera_cut(((GameStateRoomTransView *)&g_game_state)->cur_camera_cut);
    analog_cam_update_yaw();
    fade_set_bg_clear_mode(0, 0);
    camutil_check_camera_zones(1);
    g_cam_cut_pending_flag = 1;
    task_sleep(1);
    if (((GameStateRoomTransView *)&g_game_state)->system_flags & 0x400000) {
        ((GameStateRoomTransView *)&g_game_state)->system_flags &= ~0x400000;
    }
}

enum MuzzleFlashFrame {
    MUZZLE_FLASH_FRAME_FULL = 0,
    MUZZLE_FLASH_FRAME_HALF = 1
};

void gameloop_apply_muzzle_light(void) {
    SVECTOR sv;
    RoomLightData *lt;
    GameloopMuzzleLightCtrl *p;

    lt = &((GameStateMuzzleLightView *)&g_game_state)->cur_rdt_hdr->lights[((GameStateMuzzleLightView *)&g_game_state)->cur_camera_cut];
    camutil_byte_copy(g_gameloop_saved_room_light, lt, 0x28);
    p = (GameloopMuzzleLightCtrl *)(g_gameloop_saved_room_light - 8);
    lt->light_type = 0;
    lt->brightness = 1;
    if (!(p->muzzle_flags & 0x10)) {
        sv.vx = 0x4B0;
        sv.vy = 0;
        sv.vz = 0;
        camutil_rotate_vec_y(((GameStateMuzzleLightView *)&g_game_state)->pl_rot_y, &sv, &sv);
        p->light_y = -0x960;
        p->color_r = 0xFF;
        p->color_g = 0xE6;
        p->color_b = 0xA0;
        p->light_x = ((GameStateMuzzleLightView *)&g_game_state)->pl_pos_x + sv.vx;
        p->light_z = ((GameStateMuzzleLightView *)&g_game_state)->pl_pos_z + sv.vz;
    }
    switch (p->flash_frame) {
    case MUZZLE_FLASH_FRAME_FULL:
        if (lt->color_r < p->color_r) lt->color_r = p->color_r;
        if (lt->color_g < p->color_g) lt->color_g = p->color_g;
        if (lt->color_b < p->color_b) lt->color_b = p->color_b;
        p->flash_frame++;
        break;
    case MUZZLE_FLASH_FRAME_HALF:
        if (lt->color_r < (p->color_r >> 1)) lt->color_r = p->color_r >> 1;
        if (lt->color_g < (p->color_g >> 1)) lt->color_g = p->color_g >> 1;
        if (lt->color_b < (p->color_b >> 1)) lt->color_b = p->color_b >> 1;
        p->flash_frame++;
        break;
    }
    lt->pos_x = ((GameloopMuzzleLightCtrl *)&g_gameloop_ctrl)->light_x;
    lt->pos_y = ((GameloopMuzzleLightCtrl *)&g_gameloop_ctrl)->light_y;
    {
        s16 t = ((GameloopMuzzleLightCtrl *)&g_gameloop_ctrl)->light_z;
        lt->brightness = 0x1770;
        lt->pos_z = t;
    }
}

void gameloop_restore_room_light(void) {
    u8 *p;
    camutil_byte_copy(((GameStateLightRestoreView *)&g_game_state)->cur_rdt_hdr->lights_raw + ((GameStateLightRestoreView *)&g_game_state)->cur_camera_cut * 0x28, g_gameloop_saved_room_light, 0x28);
    p = g_gameloop_saved_room_light - 8;
    if (p[2] >= 2) {
        p[1] = 0;
        p[2] = 0;
    }
}

void gameloop_sync_costume_nibble(void) {
    if (g_gameloop_saved_costume_nibble == -1) {
        g_gameloop_saved_costume_nibble = (s8)(((GameStateCostumeView *)&g_game_state)->costume_flags >> 4);
    } else {
        ((GameStateCostumeView *)&g_game_state)->costume_flags = (((GameStateCostumeView *)&g_game_state)->costume_flags & 0xF) | (((u8)g_gameloop_saved_costume_nibble & 0xF) << 4);
    }
}

void gameloop_init_hook_noop(void) {

}

s32 gameloop_is_fade_flag_set(void) {
    return bitflag_test(&g_common_flags, 0xC3) != 0;
}
