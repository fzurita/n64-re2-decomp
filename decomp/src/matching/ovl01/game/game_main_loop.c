/* Merged Pure-C TU: ovl01/game/ovl01_mod_246 (9 TUs, profile=gcc281_o2_asn64) */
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
    Vec3 *f14;
} ModelInfo;
typedef struct Actor Actor;
struct Actor {
    u32 flags;
    s32 f04;
    u8 id;
    u8 f09;
    u8 pad0A[2];
    u8 f0C;
    u8 pad0D[0x1B];
    s32 x;
    s32 y;
    s32 z;
    u16 f34;
    u16 f36;
    u16 f38;
    u16 f3A;
    u16 f3C;
    u16 f3E;
    u8 pad40[0x26];
    s16 f66;
    u8 pad68[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x76];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u32 f1AC;
    u8 pad1B0[0x48];
    s16 f1F8;
    s16 f1FA;
    s16 f1FC;
    u8 pad1FE[0xA];
    ModelInfo *f208;
    u8 pad20C[0x28];
    s32 f234;
    u8 pad238[0x26];
    u16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x1C];
    s32 f28C;
    u8 pad290[0x10];
    void (*f2A0)(Actor *);
    void (*f2A4)(Actor *);
    u8 pad2A8[6];
    u16 f2AE;
};
typedef struct {
    u8 pad[0x1A3C];
    u32 f1A3C;
    u8 pad2[0x1C];
    u32 f1A5C;
} Sub18000;
typedef struct {
    u8 pad00[0x18000];
    u8 f18000[0x25E];
    u16 f1825E;
    u8 pad18260[8];
    u32 f18268;
    u8 pad1826C[0x1C];
    Actor *f18288;
    Actor **f1828C;
    u8 pad18290[0x17AC];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad19A64[0x14];
    union {
        s16 s;
        u8 b[2];
    } f19A78;
    u8 pad19A7A[6];
    Actor player;
    u8 pad_after_player[0x19D38 - (0x19A80 + sizeof(Actor))];
    Actor *actor_list[34];
    void (*enemy_funcs[64])(Actor *);
    u8 pad_to_20F56[0x20F56 - (0x19DC0 + 64 * 4)];
    u16 f20F56;
    u8 pad20F58[0x31C];
    void (*f21274)(void);
    void (*f21278)(void);
    u8 pad2127C[0x212];
    u8 f2148E;
    u8 pad2148F[0x11];
    u16 f214A0;
    u8 pad214A2[0x156];
    union {
        s32 word;
        struct {
            s16 stage_id;
            s16 room_id;
        } parts;
    } stage_room;
    s16 f215FC;
    u8 pad215FE[0x10];
    u16 f2160E;
    u8 pad21610[0x20];
    u32 f21630;
} GlobalC76B0;
typedef struct {
    u8 pad00[0xCC];
    u8 fCC;
    s8 fCD;
    u8 fCE;
    u8 fCF;
} WorkE9174;
typedef struct {
    u8 pad00[0xD00C];
    u8 fD00C;
} MsgWork;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[0x3E];
    u32 f40;
    u32 f44;
    u8 pad48[0x34];
    u16 f7C;
    u8 pad7E[0x710];
    u8 f78E;
} MainCtrl;
typedef struct {
    u8 pad[0xCD];
    u8 unkCD;
} S_800e9174;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
} DoorData;
typedef struct {
    u8 pad0[0x184A8];
    DoorData *f184A8;
    u8 pad184AC[0x1590];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u8 pad19A60[0x48];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    s16 f19AB4;
    s16 f19AB6;
    s16 f19AB8;
    u8 pad19ABA[0x2C];
    s16 f19AE6;
    u8 pad19AE8[0x13A];
    u8 f19C22;
    u8 pad19C23[0x11];
    s16 f19C34;
    s16 f19C36;
    u8 pad19C38[0xA6];
    s16 f19CDE;
    u8 pad19CE0[0x7918];
    s16 f215F8;
    u16 f215FA;
    s16 f215FC;
    u16 f215FE;
} GlobalC76B0_u3;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[3];
    s8 f3;
    u8 pad4[6];
    u8 fA;
    u8 fB;
    u8 fC;
    u8 padD[0xF];
    s16 f1C;
    s16 f1E;
    s16 f20;
    u8 pad22[4];
    s16 f26;
} S_light;
typedef struct {
    u8 pad0[0x2C];
    S_light *f2C;
} S_rdt;
typedef struct {
    u8 pad0[0x1827C];
    S_rdt *f1827C;
    u8 pad18280[0x1828];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x32];
    s16 f19AE6;
    u8 pad19AE8[0x7B14];
    s16 f215FC;
} S_800c76b0;
typedef struct {
    u8 pad0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 pad6[2];
    u8 f8[0x28];
    s32 f30;
    s32 f34;
    s32 f38;
} S_80131780;
typedef struct {
    u8 pad[0x2C];
    u8 *f2c;
} Sub9b138;
typedef struct {
    u8 pad0[0x1827C];
    Sub9b138 *f1827c;
    u8 pad1[0x937C];
    s16 f215fc;
} G800c76b0;
typedef struct {
    u8 pad[0x21962];
    u8 unk21962;
} S_800c76b0_u6;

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
    extern GlobalC76B0 g_game_state;
    extern WorkE9174 g_screen_fade_ctrl;
    extern MainCtrl g_gameloop_ctrl;
    extern s32 bitflag_test(u32 *, s32);
    extern void camutil_rotate_vec_y(s16, SVec3 *, SVec3 *);

    char buf[24];
    GlobalC76B0 *g = &g_game_state;
    s16 timer_sub;
    s16 timer_frm;

    title_init_game_session();
    g_main_cached_bg0_id = -1;
    g_main_cached_bg1_id = -1;
    gameloop_pre_init();
    if (g->f19A3C & 0x2000) {
        g_pad_rumble_stop_req = 1;
    }
    task_sleep(1);
    timer_frm = 0;
    timer_sub = 8;
    g_game_state.f19A60 = 0;
    g_gameloop_deferred_status_flags = 0;
    g_pad_menu_mode_stack <<= 1;
    goto case3_enter;

demo_end:
    bgm_ctrl_clear_non_looping_se();
    goto exit_main;

    while (1) {
        if (!(g_game_state.f19A3C & 0x40000000)) {
            break;
        }
        if (g_wpn_emd_area_overflow_bytes != 0) {
            msg_printf_small(0xA, 0x32, 0, 0, "PL EMD AREA overflow by %d bytes", g_wpn_emd_area_overflow_bytes);
        }
        if (0) {
            msg_printf_small(0xA, 0x32, 0, 0, "ROOM AREA overflow by %d bytes", 0);
        }
        if (g_debug_perf_meter_enable != 0) {
            switch (g_main_frame_vi_delta) {
            case 0:
            case 1:
            case 2:
                sprintf(buf, "%2d:     ", g_gfx_video_mode_idx);
                break;
            case 3:
                sprintf(buf, "%2d:  XXX", g_gfx_video_mode_idx);
                break;
            case 4:
                sprintf(buf, "%2d: XXXX", g_gfx_video_mode_idx);
                break;
            default:
                sprintf(buf, "%2d:XXXXX", g_gfx_video_mode_idx);
                break;
            }
            msg_printf_small(0xC8, 0x14, 0, 0, "%s", buf);
        }
        if (g_debug_hud_enable != 0) {
            sprintf(buf, "%1x%02x%1x", g_game_state.stage_room.parts.stage_id + 1, g_game_state.stage_room.parts.room_id, g_game_state.f215FC);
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

        g_gameloop_ctrl.f40 = 0;
        if (g_screen_fade_ctrl.fCC == 0) {
            if (g_game_state.f19A3C & 4) {
                if (++timer_frm == 0x10) {
                    mode_ovl_load_and_spawn(1, 3);
                    g_msg_work.fD00C = 0;
                    timer_frm = -0x7530;
                }
                goto after_logic;
            }

            if ((g_game_state.f19A3C & 0x2000) && g_gameloop_ctrl.f00 == 0 && g->f20F56 > g_gameloop_ctrl.f7C) {
                g->f2148E = g_gameloop_ctrl.f78E;
                g_game_state.f19A60 |= 0xFF000000;
                if (g_screen_fade_ctrl.fCF != 0) {
                    fade_start_channel(0x200, 0x800, 7, 1);
                } else {
                    fade_start_channel(0x200, 0x200, 7, 1);
                }
                g_gameloop_ctrl.f00 = 2;
            }

            switch (g_gameloop_ctrl.f00) {
            case 1:
                if (g_msg_work.fD00C & 0x80) {
                    break;
                }
                if (fade_is_channel_done(0) == 0) {
                    break;
                }
                g_game_state.f19A60 |= 0xFF000000;
                if (!(g_game_state.f19A5C & 0x8000) && !(g_game_state.f19A3C & 0x40000)) {
                    g_game_state.f19A3C |= 0x10000;
                    fade_set_bg_clear_mode(1, 0);
                    g->f19A60 = 0;
                    g_gameloop_deferred_status_flags = 0;
                    g_game_state.f19A3C |= 0x4000;
                    gameloop_exec_room_transition();
                    goto case3_post;
                }
                fade_start_channel(0x200, 0x1800, 7, 1);
                g_gameloop_ctrl.f00 = 2;
                /* fallthrough */

            case 2:
                if (fade_is_channel_done(0) == 0) {
                    break;
                }
                fade_start_channel(0x200, 0, 7, 1);
                fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
                task_sleep(2);
                if ((g_game_state.f19A3C & 0x2000) && g->f20F56 > g_gameloop_ctrl.f7C) {
                    goto demo_end;
                }
                {
                Sub18000 *s18;
                g->f19A60 = 0;
                g_gameloop_deferred_status_flags = 0;
                s18 = (Sub18000 *)((u32)g_game_state.f18000 | (((u32)g_game_state.f18000 << 1) & 1U));
                s18->f1A3C |= 0x4000;
                if (s18->f1A5C & 0x8000) {
                    if (s18->f1A3C & 0x08000000) {
                        s18->f1A3C &= ~0x08000000;
                        pad_rumble_reset_all();
                        g_pad_rumble_stop_req = 1;
                        mode_ovl_load_and_spawn(1, 4);
                    } else {
                        pad_rumble_reset_all();
                        g_pad_rumble_stop_req = 1;
                        mode_ovl_load_and_spawn(1, 8);
                        task_sleep(1);
                    }
                    g_gameloop_deferred_status_flags = g_gameloop_ctrl.f44;
                    g_gameloop_ctrl.f44 = 0;
                    g_game_state.f19A5C &= ~0x40;
                    g_game_state.f19A5C &= ~0x8000;
                } else if (s18->f1A3C & 0x40000) {
                    g_game_state.f19A3C = s18->f1A3C & ~0x40000;
                    mode_ovl_load_and_spawn(1, 2);
                    g_gameloop_deferred_status_flags = g_gameloop_ctrl.f44;
                    g_gameloop_ctrl.f44 = 0;
                    task_sleep(1);
                    g_gameloop_ctrl.f00 = 3;
                    g_game_state.f19A3C &= ~0x400;
                    goto case3_enter;
                }
                }
                task_sleep(1);
                g_gameloop_ctrl.f00 = 3;
                /* fallthrough */

            case 3:
            case3_enter:
                g->f18288 = &g->player;
                g->player.f04 = 0;
                pl_main_update(&g->player);
            case3_post:
                g_gameloop_deferred_status_flags |= g->f19A60;
                g_game_state.f19A3C &= ~0x4000;
                g_game_state.f19A60 |= 0xEF000000;
                if (gameloop_is_fade_flag_set() == 0) {
                    fade_start_channel(0x200, -0x1800, 7, 1);
                }
                if ((g_game_state.f19A3C & 8) && g->stage_room.word == 0x1C) {
                    if (timer_frm == 0) {
                        timer_frm = 0x1D;
                        g->f2160E--;
                    } else {
                        timer_frm--;
                    }
                    timer_sub = timer_frm;
                }
                g_gameloop_ctrl.f00 = 5;
                break;

            case 4:
                g_game_state.f19A60 |= 0xFF000000;
                g_gameloop_ctrl.f00 = 5;
                break;

            case 5:
                if (fade_is_channel_done(0) != 0) {
                    break;
                }
                g->f19A60 = g_gameloop_deferred_status_flags;
                g_gameloop_ctrl.f00 = 0;
                break;

            case 6:
                while (g_gameloop_ctrl.f00 == 6) {
                    task_sleep(1);
                }
                break;

            case 7:
                task_spawn(1, (void *)pc_term_main_loop);
                g_gameloop_ctrl.f00 = 0;
                goto end_frame;
            }

            if (!(g_game_state.f19A5C & 0x01000000)) {
                if (g_game_state.f19A5C & 0x08000000) {
                    s32 color = 1;
                    if (g_game_state.f19A3C & 8) {
                        if (timer_frm >= 0x1E || !(g_gameloop_prev_scenario_flags & 0x08000000)) {
                            timer_frm = 0;
                            timer_sub = 0;
                            g->f2160E++;
                        }
                        msg_printf_large(0x68, 0x20, 0, 2, "%2d^%d%d=%d%d",
                                      (s16)((s16)g->f2160E / 60),
                                      (s16)(((s16)g->f2160E % 60) / 10),
                                      (s16)(((s16)g->f2160E % 60) % 10),
                                      (s16)(timer_frm / 3),
                                      k_gameloop_timer_subsec_digits[(s16)(timer_sub % 9)]);
                        if ((s16)g->f2160E == 0x176F && timer_frm == 0x1B) {
                            timer_sub = 8;
                        } else if (g_gameloop_ctrl.f00 == 0 && fade_is_channel_done(0) != 0) {
                            if (g->stage_room.word != 0x1C) {
                                timer_frm++;
                                timer_sub = timer_frm;
                            }
                        }
                    } else {
                        if (timer_frm >= 0x1E || !(g_gameloop_prev_scenario_flags & 0x08000000)) {
                            timer_frm = 0;
                            timer_sub = 8;
                            g->f2160E--;
                        }
                        if ((s16)g->f2160E < 60) {
                            color = 2;
                        }
                        if ((s16)g->f2160E >= 0) {
                            msg_printf_large(0x68, 0x20, color, 2, "%2d^%d%d=%d%d",
                                          (s16)((s16)g->f2160E / 60),
                                          (s16)(((s16)g->f2160E % 60) / 10),
                                          (s16)(((s16)g->f2160E % 60) % 10),
                                          9 - (s16)(timer_frm / 3),
                                          timer_sub);
                        } else {
                            msg_printf_large(0x68, 0x20, 2, 0, " 0^00=00");
                        }
                        if ((s16)g->f2160E < 0) {
                            {
                            s32 ok = (g_gameloop_ctrl.f00 == 0 && fade_is_channel_done(0) != 0 && task_get_state(1) == 0);
                            if (ok) {
                                g_game_state.f19A5C &= ~0x08000000;
                                timer_frm = 0;
                                timer_sub = 0;
                                g_game_state.f19A3C |= 4;
                            }
                            }
                            goto after_logic;
                        }
                        if (g_gameloop_ctrl.f00 == 0 && fade_is_channel_done(0) != 0) {
                            timer_sub -= 3;
                            timer_frm++;
                            if (timer_sub <= 0) {
                                timer_sub = 8;
                            }
                        }
                    }
                }

                g_gameloop_prev_scenario_flags = g->f19A5C;
                if (g->f21274 != NULL) {
                    g->f21274();
                }
                if (!(g_game_state.f19A5C & 0x100)) {
                    camutil_check_camera_zones(0);
                }
                scd_run_room_main_scripts();

                if (task_get_state(1) == 0 && g_cam_cut_pending_flag == 0 && g_gameloop_ctrl.f00 == 0 &&
                    !(g_game_state.f19A5C & 0x40) && !(g_game_state.f19A60 & 0x01000000) &&
                    g->player.f26F == 0 && !(g_game_state.f19A3C & 0x04000200)) {
                    if ((g_game_state.f1825E & 0x100) && !(g_game_state.f19A5C & 0x8000)) {
                        g_game_state.f19A3C |= 0x08000000;
                        g_game_state.f19A5C |= 0x8000;
                    }
                    if ((g_game_state.f18268 & 0x4000) && !(g_game_state.f19A5C & 0x10)) {
                        g_game_state.f19A5C |= 0x8000;
                    }
                    if ((g_game_state.f1825E & 2) && !(g_game_state.f19A5C & 0x10)) {
                        g_game_state.f19A5C |= 0x8000;
                        g_stat_work_screen_mode = 3;
                    }
                    if (g_game_state.f19A5C & 0x8000) {
                        g_game_state.f19A5C |= 0x40;
                        g_gameloop_ctrl.f44 = g->f19A60;
                        g_gameloop_ctrl.f00 = 1;
                        g_game_state.f19A60 |= 0xFF000000;
                        if (g_stat_work_screen_mode != 2) {
                            sndmgr_queue_sfx_3d(0x04060000, 0);
                        }
                        goto after_logic;
                    }
                }

                camutil_prof_noop_a();
                g_gameloop_ctrl.f40 |= 1;
                {
                    Actor *pl1 = &g->player;
                    Actor **ap;
                    g->f19A78.s = g->f19A78.b[1];
                    for (ap = &g->actor_list[1]; ap != g->f1828C; ap++) {
                        Actor *a = *ap;
                        if (((u32)a << 1) & 1U) { a->f66 = timer_frm; a->f1F8 = timer_frm; }
                        g->f18288 = a;
                        if ((a->flags & 1) && !(a->f1AA & 0x8000)) {
                            s32 dx = a->x - pl1->x;
                            s32 dz = a->z - pl1->z;
                            a->f28C = gte_sqrt_u32(dx * dx + dz * dz);
                            g->enemy_funcs[a->id - 0x10](a);
                        }
                    }
                }
                {
                    u32 off1 = 0x18000;
                    Actor *pl = &g->player;
                    *(Actor **)((u8 *)g + off1 + 0x288) = pl;
                    if (!(pl->f1AA & 0x8000)) {
                        pl_main_update(pl);
                        col_resolve_actor_mask(pl);
                        col_check_actor_bg(pl, 0x8000);
                        camutil_calc_actor_probe_pos(pl);
                        g_gameloop_pl_col_probe_pos.x = pl->f1F8;
                        g_gameloop_pl_col_probe_pos.z = pl->f1FC;
                        pl->f1AC |= sca_check_actor_collision(&g_gameloop_pl_col_probe_pos, 0x1C2, 1 << pl->f1A2, 0x8000) << 16;
                    }
                }
                omodel_update_all();
                aot_update_all_actors();
                if (g->f21278 != NULL) {
                    g->f21278();
                }
            }

            if ((g_game_state.f19A3C & 0x04000000) && task_get_state(1) == 0 && g_cam_cut_pending_flag == 0) {
                mode_ovl_load_and_spawn(1, 3);
                g_game_state.f19A3C &= ~0x04000000;
            }
        }

    after_logic:
        if (g_game_state.f19A5C & 0x10000) {
            mirror_setup_reflected_cam();
        }
        if (!(g_game_state.f19A3C & 0x100000)) {
            bg_mask_draw_alpha_overlays();
        }
        if (g_gameloop_ctrl.f01 & 1) {
            gameloop_apply_muzzle_light();
        }
        gfx_cam_emit_setup_dl(0);
        {
        Actor **ap = &g->actor_list[0];
        while (1) {
            Actor *a;
            ModelInfo *mi;
            if (ap == g->f1828C) {
                break;
            }
            a = *ap;
            g->f18288 = a;
            if (a->f0C != g_gameloop_skip_actor_id && (a->flags & 1)) {
                mi = a->f208;
                if (((u32)a << 1) & 1U) { a->f28C = (s32)&g->player; a->f120 = (s32)&g->player; }
                if (a == &g->player) {
                    g_gameloop_pl_floor_probe_off.x = a->f2AE;
                    g_gameloop_pl_floor_probe_off.z = 0;
                    camutil_rotate_vec_y(a->f66, &g_gameloop_pl_floor_probe_off, &g_gameloop_pl_floor_probe_off);
                    g_gameloop_pl_floor_probe_pos.x = mi->f14->x + g_gameloop_pl_floor_probe_off.x;
                    g_gameloop_pl_floor_probe_pos.y = mi->f14->y;
                    g_gameloop_pl_floor_probe_pos.z = mi->f14->z + g_gameloop_pl_floor_probe_off.z;
                    a->f25E = sca_query_floor_ceil_y(&g_gameloop_pl_floor_probe_pos, 0, a->f09 << 8, 0);
                } else {
                    a->f25E = sca_query_floor_ceil_y(mi->f14, 0, a->f09 << 8, 0);
                }
                if (a->f2A0 != NULL) {
                    a->f2A0(a);
                }
                skelanim_render_actor(a, a->f234, a->flags, &a->x);
                if (g_game_state.f19A5C & 0x10000) {
                    mirror_render_actor(a);
                }
                shadow_update_slot_pos(mi, a->f25E + 2, a->f66, (a->flags & 0x400) >> 9);
                if (a->f2A4 != NULL) {
                    a->f2A4(a);
                }
                a->f34 = a->x;
                a->f36 = a->y;
                a->f38 = a->z;
                a->f3A = a->f120;
                a->f3C = a->f124;
                a->f3E = a->f128;
            }
            ap++;
        }
        }

        omodel_render_all();
        gfx_cam_flush_state();
        if (g_gameloop_ctrl.f01 != 0) {
            gameloop_restore_room_light();
        }
        main_kick_primary_rsp_task();
        if (g_gameloop_ctrl.f40 != 0) {
            esp_update_all();
        }
        esprnd_render_if_enabled();
        shadow_render_all();
        screen_quake_update();

    end_frame:
        if (g_game_state.f19A3C & 0x200000) {
            fade_set_bg_clear_mode(2, 1);
        }
        task_sleep(1);
        if (g_game_state.f19A3C & 0x200000) {
            mode_ovl_load_and_chain(6);
        }
    }
    if (!(g_game_state.f19A3C & 8) && !(g_game_state.f19A5C & 0x40000000) &&
        (g_game_state.f19A3C & 0x20080) == 0x20000 && bitflag_test(&g->f21630, 6) == 0 &&
        g->f214A0 == 0) {
        g_game_state.f19A3C |= 0x80;
    }

exit_main:
    pad_rumble_reset_all();
    fade_set_bg_clear_mode(2, 1);
    g_pad_menu_mode_stack >>= 1;
    if ((g_game_state.f19A3C & 0x2000) && g_screen_fade_ctrl.fCF == 0) {
        main_reset_global_game_state();
        g_screen_fade_ctrl.fCD = 0;
        g_game_state.f19A3C |= 2;
        task_spawn(1, (void *)gameloop_wait_demo_exit);
    } else {
        g_title_return_mode = 1;
        if (((u32)g << 1) & 1U) { g_cam_cut_pending_flag = g_title_return_mode; g_cam_cut_pending_flag = g_title_return_mode; }
        main_reset_global_game_state();
    }
    task_chain(&g_title_ovl_base);
}

void gameloop_wait_demo_exit(void) {
    extern S_800e9174 g_screen_fade_ctrl;

    while (g_screen_fade_ctrl.unkCD == 0) {
        task_sleep(1);
    }
    g_demo_skip_flag = 0;
    task_exit();
}

void gameloop_exec_room_transition(void) {
    extern GlobalC76B0_u3 g_game_state;

    DoorData *d;
    s32 prev_room;

    pad_rumble_reset_all();
    while (g_game_state.f19A3C & 0x10000) {
        task_sleep(1);
    }
    if (g_gameloop_enable_door_trans != 0) {
        g_snd_door_edh_loaded_flag = 0;
        task_spawn(1, k_doortrans_task_entry);
    }
    task_sleep(1);
    d = g_game_state.f184A8;
    g_game_state.f19AA8 = g_game_state.f19C34 = g_game_state.f19AB4 = d->f00;
    g_game_state.f19AAC = g_game_state.f19AB6 = d->f02;
    g_game_state.f19AB0 = g_game_state.f19C36 = g_game_state.f19AB8 = d->f04;
    g_game_state.f19AE6 = d->f06;
    g_game_state.f19C22 = d->f0B;
    g_game_state.f19CDE = -(g_game_state.f19C22 * 1800);
    main_set_room_camera_cut(d->f0A);
    prev_room = g_game_state.f215F8;
    g_game_state.f215FE = ((prev_room + 1) << 8) + g_game_state.f215FA;
    g_game_state.f215FA = g_game_state.f184A8->f09;
    if (prev_room != g_game_state.f184A8->f08) {
        g_game_state.f215F8 = g_game_state.f184A8->f08;
        rdt_room_reset_heap();
    }
    bgm_ctrl_room_fadeout_bgm();
    shadow_system_init();
    rdt_room_load_all();
    while (g_game_state.f19A3C & 0x2000000) {
        task_sleep(1);
    }
    camutil_switch_camera_cut(g_game_state.f215FC);
    analog_cam_update_yaw();
    fade_set_bg_clear_mode(0, 0);
    camutil_check_camera_zones(1);
    g_cam_cut_pending_flag = 1;
    task_sleep(1);
    if (g_game_state.f19A5C & 0x400000) {
        g_game_state.f19A5C &= ~0x400000;
    }
}

void gameloop_apply_muzzle_light(void) {
    extern void camutil_rotate_vec_y(s16, SVECTOR *, SVECTOR *);
    extern S_800c76b0 g_game_state;
    extern S_80131780 g_gameloop_ctrl;

    SVECTOR sv;
    S_light *lt;
    S_80131780 *p;

    lt = &g_game_state.f1827C->f2C[g_game_state.f215FC];
    camutil_byte_copy(g_gameloop_saved_room_light, lt, 0x28);
    p = (S_80131780 *)(g_gameloop_saved_room_light - 8);
    lt->f3 = 0;
    lt->f26 = 1;
    if (!(p->f1 & 0x10)) {
        sv.vx = 0x4B0;
        sv.vy = 0;
        sv.vz = 0;
        camutil_rotate_vec_y(g_game_state.f19AE6, &sv, &sv);
        p->f34 = -0x960;
        p->f3 = 0xFF;
        p->f4 = 0xE6;
        p->f5 = 0xA0;
        p->f30 = g_game_state.f19AA8 + sv.vx;
        p->f38 = g_game_state.f19AB0 + sv.vz;
    }
    switch (p->f2) {
    case 0:
        if (lt->fA < p->f3) lt->fA = p->f3;
        if (lt->fB < p->f4) lt->fB = p->f4;
        if (lt->fC < p->f5) lt->fC = p->f5;
        p->f2++;
        break;
    case 1:
        if (lt->fA < (p->f3 >> 1)) lt->fA = p->f3 >> 1;
        if (lt->fB < (p->f4 >> 1)) lt->fB = p->f4 >> 1;
        if (lt->fC < (p->f5 >> 1)) lt->fC = p->f5 >> 1;
        p->f2++;
        break;
    }
    lt->f1C = g_gameloop_ctrl.f30;
    lt->f1E = g_gameloop_ctrl.f34;
    {
        s16 t = g_gameloop_ctrl.f38;
        lt->f26 = 0x1770;
        lt->f20 = t;
    }
}

void gameloop_restore_room_light(void) {
    extern G800c76b0 g_game_state;

    u8 *p;
    camutil_byte_copy(g_game_state.f1827c->f2c + g_game_state.f215fc * 0x28, g_gameloop_saved_room_light, 0x28);
    p = g_gameloop_saved_room_light - 8;
    if (p[2] >= 2) {
        p[1] = 0;
        p[2] = 0;
    }
}

void gameloop_sync_costume_nibble(void) {
    extern S_800c76b0_u6 g_game_state;

    if (g_gameloop_saved_costume_nibble == -1) {
        g_gameloop_saved_costume_nibble = (s8)(g_game_state.unk21962 >> 4);
    } else {
        g_game_state.unk21962 = (g_game_state.unk21962 & 0xF) | (((u8)g_gameloop_saved_costume_nibble & 0xF) << 4);
    }
}

void gameloop_init_hook_noop(void) {

}

s32 gameloop_is_fade_flag_set(void) {
    extern s32 bitflag_test();

    return bitflag_test(&g_common_flags, 0xC3) != 0;
}
