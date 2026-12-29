/* Merged Pure-C TU: ovl07/ovl07_mod_01 (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x1827C];
    void *f1827C;
    u8 pad18280[4];
    s32 f18284;
    u8 pad18288[0x17D4];
    s32 f19A5C;
    u8 pad19A60[0x14];
    s8 f19A74;
    s8 f19A75;
} GState;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
} ImgInfo;
typedef struct {
    u8 pad0[6];
    s8 f06;
    u8 pad7;
    s32 f08;
} ObjDF8;
typedef struct {
    s32 w[0x13B];
} Copy4EC;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x25C];
        u16 f025C;
        u8 pad25E[0x17DE];
        u32 f1A3C;
        u8 pad1A40[0x1C];
        u32 f1A5C;
    } s18000;
} GameState;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s16 f4;
    s16 f6;
} Struct9EE4;
typedef struct {
    u8 f0;
    u8 pad[11];
} Struct1AAC;
typedef struct {
    s32 w[315];
} Copy1260;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02;
    u8 f03;
    u16 f04;
    u16 f06;
    u32 f08;
} SlotC;
typedef struct {
    u16 tpage;
    u16 clut;
    u8 u;
    u8 v;
    u8 uw;
    u8 vh;
    u8 w;
    u8 h;
} GlyphA;
typedef struct {
    union {
        u32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 code;
        } c;
    } color;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    u16 tpage;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    u16 pad1A;
    s16 x3;
    s16 y3;
    u8 u3;
    u8 v3;
    u16 pad22;
    u32 tex;
} PolyFT4;
typedef struct {
    u8 pad0[0x204];
    s32 f204;
} Ovl07Disp;
typedef struct {
    u16 v[10];
} Arr10;
typedef struct {
    u16 f00;
    u16 f02;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
} EntryA;
typedef struct {
    u8 pad00[0x9C];
    u8 f9C;
    u8 pad9D[7];
    u32 fA4;
} State1AAC;
typedef struct {
    union {
        u32 w;
        struct { u8 r, g, b, code; } c;
    } f00;
    s16 x0, y0;
    u8 u0, v0;
    s16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    s16 pad1A;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad22;
    s32 f24;
} PolyFT4_u7;
typedef struct {
    u8 pad00[0x204];
    s32 f204;
} OtStruct;
typedef struct {
    u16 a[5];
} RankTable;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x534];
        s32 f534;
        u8 pad538[0x1524];
        u32 f1A5C;
    } s18000;
    u8 pad19A60[0x65A0];
    struct {
        u8 pad00[0x1480];
        s32 f1480;
    } s20000;
} GameState_u9;
typedef struct {
    u8 pad00[0x1E];
    u16 f1E;
    u16 f20;
} Ovl07Stat;
typedef struct {
    u8 pad00[0x170];
    struct {
        u8 pad00[0x156];
        u8 f156;
    } f170;
} Ovl07Save;
typedef struct {
    u8 id;
    u8 qty;
    u8 pad[2];
} Slot;
typedef struct {
    u8 pad00[0x398];
    Slot inv[11];
    Slot box[64];
} Ovl07Dat;

extern void (*k_ending_state_tbl[])(void);
extern u8 g_ending_main_state;
extern s32 g_arena_room_scratch_buf;
extern s32 g_pad_rumble_stop_req;
extern u8 g_screen_fade_ctrl[];
extern u8 g_ending_room_snd_load_ctx[];
extern ImgInfo g_ending_tex_info_0;
extern ImgInfo g_ending_tex_info_1;
extern ImgInfo g_ending_tex_info_2;
extern ImgInfo g_ending_tex_info_3;
extern s8 g_ending_backdrop_loaded_flag;
extern u16 g_ending_unlock_flags;
extern ObjDF8 g_ending_room_obj;
extern s16 g_fade_channels;
extern s32 g_gfx_bg_zbuf_scratch_addr;
extern u8 g_snd_bgm_fade_state;
extern u16 *g_bgm_room_track_pair_ptr;
extern Struct9EE4 g_snd_bgm_slot_states[];
extern u8 g_ending_seq_substep;
extern u32 g_ending_label_fade_step;
extern u8 g_ending_rank_label_flags;
extern u8 k_ending_result_strings[];
extern Arr10 k_ending_stat_digit_x;
extern Arr10 k_ending_stat_digit_y;
extern RankTable k_ending_rank_thresholds;
extern s32 g_ending_unlock_smg_color;
extern s32 g_ending_unlock_rocket_color;
extern s32 g_ending_unlock_gatling_color;
extern u8 g_ending_clear_hours;
extern u8 g_ending_clear_minutes;
extern u8 g_ending_clear_seconds;
extern u8 g_ending_clear_saves;
extern u8 g_ending_snapshot_save_count;
extern Ovl07Save g_ending_next_scenario_save;

extern s32 rom_archive_load_entry(s32, s32, s32, void *);
extern void main_queue_video_mode(s32);
extern void gfx_cam_set_projection(s32);
extern s32 prim_load_rom_tex(s32, ImgInfo *, s32, s32);
extern void pad_ctrl_set_repeat_config(s32, s32);
extern void bgm_ctrl_load_room_se_bank(s32);
extern void sndmgr_fade_out_bgm(s32, s32);
extern s32 main_reset_global_game_state();
extern s32 mode_ovl_load_and_chain();
extern s32 fade_start_channel();
extern s32 fade_is_channel_done();
extern void mode_ovl_load_and_spawn(s32, s32);
extern void sndmgr_load_main_bgm(void);
extern void sndmgr_load_sub_bgm(void);
extern void sndmgr_exec_bgm_cmd(u32);
extern u32 sram_read_header_word(s32);
extern void sram_write_header_word(s32, u32);
extern void fmvplay_start_movie(s32);
extern void ending_prep_next_scenario_save(void);
extern void ending_load_backdrop(s32);
extern void ending_set_fade_level(s32, s32, s32, s32);
extern void ending_run_credits_scroll(void);
extern void prim_reset_rdp_cache(void);
extern s32 n64_sched_wait_retrace(s32);
extern void bitflag_set(void *, u32);
extern s32 bitflag_test(void *, u32);
void ending_init(void);
void ending_draw_result_labels(void);
void ending_draw_clear_stats(void);
void ending_set_label_flags(u32 arg0, s8 arg1, u8 arg2);
void ending_calc_rank_and_unlocks(void);
s32 ending_find_unlocked_weapon(u8 arg0);

void ending_main(void) {
    extern s32 task_sleep();

    ending_init();
    do {
        k_ending_state_tbl[g_ending_main_state]();
        ending_draw_result_labels();
        task_sleep(1);
    } while (1);
}

void ending_init(void) {
    extern void fade_set_bg_clear_mode(s32, s32);
    extern GState g_game_state;
    extern Copy4EC g_save_slot_summary_buf;
    extern s8 g_ending_seq_phase;
    extern s16 g_ending_clear_rank;
    extern s8 g_ending_score_time;
    extern s8 g_ending_score_saves;
    extern s8 g_ending_score_sprays;
    extern s32 g_ending_phase_timer;
    extern s32 g_ending_fade_label_idx;
    extern Copy4EC g_ending_clear_data_snapshot;

    s32 pad[4];
    s32 sz;

    main_queue_video_mode(0);
    sndmgr_fade_out_bgm(0xB4, 0x18);
    g_pad_rumble_stop_req = 1;
    g_game_state.f19A5C &= ~0x10;
    fade_set_bg_clear_mode(2, 1);
    g_screen_fade_ctrl[0xF] = 0;
    pad_ctrl_set_repeat_config(0xF01C, 0x803);
    gfx_cam_set_projection(0xC8);
    g_screen_fade_ctrl[0xE] = 0;
    g_ending_backdrop_loaded_flag = 0;
    g_game_state.f18284 = (g_arena_room_scratch_buf + 0x10007) & ~7;
    g_game_state.f18284 = (prim_load_rom_tex(g_game_state.f18284, &g_ending_tex_info_0, 0x15BE, 1) + 7) & ~7;
    g_game_state.f18284 = (prim_load_rom_tex(g_game_state.f18284, &g_ending_tex_info_1, 0x15BF, 1) + 7) & ~7;
    g_game_state.f18284 = (prim_load_rom_tex(g_game_state.f18284, &g_ending_tex_info_2, 0x15C0, 1) + 7) & ~7;
    g_game_state.f18284 = (prim_load_rom_tex(g_game_state.f18284, &g_ending_tex_info_3, 0x15C1, 1) + 7) & ~7;
    {
        s32 p = g_ending_tex_info_0.f18;
        g_game_state.f18284 = (g_game_state.f18284 + 7) & ~7;
        g_game_state.f19A75 = 0x10;
        g_game_state.f19A74 = 8;
        g_ending_tex_info_3.f18 = p;
        g_ending_tex_info_2.f18 = p;
        g_ending_tex_info_1.f18 = p;
    }
    sz = rom_archive_load_entry(0x758, g_game_state.f18284, 1, g_ending_room_snd_load_ctx);
    g_ending_room_obj.f06 = 0;
    g_game_state.f1827C = &g_ending_room_obj;
    {
        s32 cur = g_game_state.f18284;
        g_ending_room_obj.f08 = cur;
        cur += sz;
        g_game_state.f18284 = cur;
        bgm_ctrl_load_room_se_bank(cur);
    }
    g_ending_main_state = 1;
    if (g_game_state.f19A5C & 0x02000000) {
        g_ending_seq_phase = 0x11;
    } else {
        g_ending_seq_phase = 0;
    }
    g_ending_phase_timer = 0;
    g_ending_unlock_flags = 0x2000;
    g_ending_fade_label_idx = 0;
    g_ending_clear_data_snapshot = g_save_slot_summary_buf;
    g_ending_clear_rank = 0;
    g_ending_score_time = 0;
    g_ending_score_saves = 0;
    g_ending_score_sprays = 0;
    ending_calc_rank_and_unlocks();
}

void ending_exit_to_title(void) {
    extern s32 fade_set_bg_clear_mode();
    extern s32 task_sleep();

    s32 var_s0;

    var_s0 = 60;
    do {
        var_s0 -= 1;
        fade_set_bg_clear_mode(2, 1);
        task_sleep(1);
    } while (var_s0 != 0);
    main_reset_global_game_state();
    fade_set_bg_clear_mode(2, 1);
    mode_ovl_load_and_chain(1);
}

void ending_state_fade_in(void) {
    extern s32 fade_set_bg_clear_mode();
    extern s32 g_ending_fade_label_idx;

    u16 temp_v0;

    if (*(u16 *)((s32)&g_ending_unlock_flags) & 1) {
        if (fade_is_channel_done(0) != 0) {
            *(s8 *)((s32)&g_ending_main_state) = 1;
            *(u16 *)((s32)&g_ending_unlock_flags) ^= 1;
        }
    } else {
        fade_start_channel(0x200, -0x100, 7, 1);
        (*(s8 *)((void *)((s32)&g_ending_main_state))) = 0;
        temp_v0 = *(u16 *)((s32)&g_ending_unlock_flags) | 1;
        *(u16 *)((s32)&g_ending_unlock_flags) = temp_v0;
        if (temp_v0 & 0x800) {
            fade_set_bg_clear_mode(0, 0);
            *(u16 *)((s32)&g_ending_unlock_flags) ^= 0x800;
        } else {
            fade_set_bg_clear_mode(2, 1);
        }
        if ((*(u16 *)((void *)((s32)&g_ending_unlock_flags))) & 0x1000) {
            ending_set_label_flags(*(s32 *)((s32)&g_ending_fade_label_idx), 1, 0);
            *(s32 *)((s32)&g_ending_fade_label_idx) = 0;
            (*(u16 *)((void *)((s32)&g_ending_unlock_flags))) = (u16) ((*(u16 *)((void *)((s32)&g_ending_unlock_flags))) ^ 0x1000);
        }
    }
}

void ending_state_fade_out(void) {
    extern s32 fade_set_bg_clear_mode();

    u16 temp_a0;
    u16 temp_v1;
    u16 temp_v1_2;

    temp_a0 = *(u16 *)((s32)&g_ending_unlock_flags);
    if (temp_a0 & 2) {
        if ((g_fade_channels < 0) || (g_fade_channels == 0x7FFF)) {
            temp_v1 = temp_a0 ^ 2;
            *(u16 *)((s32)&g_ending_unlock_flags) = temp_v1;
            if (temp_v1 & 4) {
                *(u16 *)((s32)&g_ending_unlock_flags) = temp_a0 ^ 6;
                *(s8 *)((s32)&g_ending_main_state) = 3;
            } else if (temp_v1 & 8) {
                *(u16 *)((s32)&g_ending_unlock_flags) = temp_a0 ^ 0xA;
                (*(s8 *)((void *)((s32)&g_ending_main_state))) = 1;
            } else {
                (*(s8 *)((void *)((s32)&g_ending_main_state))) = 0;
            }
            temp_v1_2 = (*(u16 *)((void *)((s32)&g_ending_unlock_flags)));
            if (temp_v1_2 & 0x2000) {
                (*(u16 *)((void *)((s32)&g_ending_unlock_flags))) = (u16) (temp_v1_2 ^ 0x2000);
                ending_set_label_flags(-1, 0, 1);
            }
            fade_set_bg_clear_mode(2, 1);
        }
    } else {
        fade_start_channel(0x200, 0x100, 7, 1);
        (*(s8 *)((void *)((s32)&g_ending_main_state))) = 2;
        *(u16 *)((s32)&g_ending_unlock_flags) |= 2;
    }
}

void ending_state_sequence(void) {
    extern void task_sleep(s32);
    extern GameState g_game_state;
    extern Copy1260 g_save_slot_summary_buf;
    extern Struct1AAC g_ending_label_entries[];
    extern u8 g_ending_seq_phase;
    extern u16 g_ending_clear_rank;
    extern u32 g_ending_phase_timer;
    extern u32 g_ending_fade_label_idx;
    extern Copy1260 g_ending_clear_data_snapshot;

    s16 sp10[2] = { 600, 1200 };
    u16 sp18;

    switch (g_ending_seq_phase) {
    case 0:
        if (g_snd_bgm_fade_state == 0) {
            if (g_game_state.s18000.f1A5C & 0x40000000) {
                fmvplay_start_movie(0xE);
            }
            sp18 = 0x26FF;
            g_bgm_room_track_pair_ptr = &sp18;
            g_snd_bgm_slot_states[0].f1 = 0;
            g_snd_bgm_slot_states[0].f4 = 100;
            g_snd_bgm_slot_states[0].f6 = 100;
            sndmgr_load_main_bgm();
            sndmgr_exec_bgm_cmd(0x01000000);
            g_ending_seq_phase = 1;
            g_ending_phase_timer = 0;
        }
        break;
    case 1:
        if (g_ending_phase_timer == 300) {
            ending_run_credits_scroll();
            g_ending_seq_phase = 3;
            g_ending_phase_timer = 0;
        }
        break;
    case 2:
        break;
    case 3:
        if (!(g_game_state.s18000.f1A3C & 0x200)) {
            if (!(g_game_state.s18000.f1A5C & 0x40000000)) {
                g_ending_unlock_flags |= 0x800;
                sndmgr_fade_out_bgm(180, 24);
            }
            g_ending_seq_phase = 4;
            g_ending_phase_timer = 0;
        }
        break;
    case 4:
        if (g_snd_bgm_fade_state == 0) {
            if (!(g_game_state.s18000.f1A5C & 0x40000000)) {
                sp18 = 0xFFFF;
                g_bgm_room_track_pair_ptr = &sp18;
                g_snd_bgm_slot_states[0].f1 = 0;
                g_snd_bgm_slot_states[0].f4 = 100;
                g_snd_bgm_slot_states[0].f6 = 100;
                sndmgr_load_main_bgm();
            }
            if (g_game_state.s18000.f1A5C & 0x80000000U) {
                ending_load_backdrop(1);
            } else {
                ending_load_backdrop(0);
            }
            ending_set_fade_level(0, 0, 1, 0);
            g_ending_unlock_flags |= 0x800;
            ending_state_fade_in();
            sp18 = 0x26FF;
            g_bgm_room_track_pair_ptr = &sp18;
            g_snd_bgm_slot_states[0].f1 = 0;
            g_snd_bgm_slot_states[0].f4 = 100;
            g_snd_bgm_slot_states[0].f6 = 100;
            sndmgr_load_main_bgm();
            sndmgr_exec_bgm_cmd(0x01000000);
            g_ending_seq_phase = 5;
            g_ending_phase_timer = 0;
            g_ending_seq_substep = 0;
        }
        break;
    case 5:
        if (g_game_state.s18000.f025C & 0x800) {
            if (g_ending_phase_timer < 300U) {
                if (g_ending_seq_substep == 0) {
                    g_ending_phase_timer = 480;
                }
            } else {
                if (g_ending_seq_substep == 0) {
                    g_ending_phase_timer = 480;
                }
                if (g_ending_seq_substep == 1) {
                    g_ending_phase_timer = 1201;
                }
            }
        }
        if (g_ending_phase_timer == 480 && g_ending_seq_substep == 0) {
            g_ending_label_entries[g_ending_clear_rank + 4].f0 = 5;
            if (g_game_state.s18000.f1A5C & 0x40000000) {
                if (g_game_state.s18000.f1A5C & 0x80000000U) {
                    g_ending_label_entries[12].f0 = 5;
                } else {
                    g_ending_label_entries[11].f0 = 5;
                }
            } else {
                if (g_game_state.s18000.f1A5C & 0x80000000U) {
                    g_ending_label_entries[10].f0 = 5;
                } else {
                    g_ending_label_entries[9].f0 = 5;
                }
            }
            ending_set_label_flags(0x0003E000, 5, 0);
            g_ending_label_fade_step = 0x10101000;
            g_ending_seq_substep = 1;
            g_ending_phase_timer = 0;
        }
        if (g_ending_phase_timer >= 1201U) {
            if (g_ending_unlock_flags & 0x80) {
                g_ending_unlock_flags |= 0x3000;
                g_ending_fade_label_idx = 0x01BC0000;
                g_ending_seq_phase = 6;
            } else {
                sndmgr_fade_out_bgm(180, 24);
                g_ending_seq_phase = 7;
                g_ending_unlock_flags |= 0x2008;
            }
            ending_state_fade_out();
            g_ending_phase_timer = 0;
        }
        break;
    case 6:
        if (g_ending_phase_timer >= 301U && (g_game_state.s18000.f025C & 0x800)) {
            g_ending_phase_timer = 901;
        }
        if (g_ending_phase_timer >= 901U) {
            sndmgr_fade_out_bgm(180, 24);
            g_ending_unlock_flags |= 0x2008;
            ending_state_fade_out();
            g_ending_seq_phase = 7;
            g_ending_phase_timer = 0;
        }
        break;
    case 7:
        if (g_snd_bgm_fade_state == 0) {
            if (g_game_state.s18000.f1A5C & 0x40000000) {
                s32 id = g_gfx_bg_zbuf_scratch_addr;
                g_game_state.s18000.f1A5C &= ~0x40000000;
                sram_write_header_word(g_gfx_bg_zbuf_scratch_addr, sram_read_header_word(id) | 1);
            } else {
                g_game_state.s18000.f1A5C |= 0x40000000;
            }
            if (g_game_state.s18000.f1A5C & 0x80000000U) {
                g_game_state.s18000.f1A5C &= ~0x80000000U;
            } else {
                g_game_state.s18000.f1A5C |= 0x80000000U;
            }
            ending_prep_next_scenario_save();
            g_game_state.s18000.f1A3C &= ~0x00040000;
            mode_ovl_load_and_spawn(1, 2);
            task_sleep(1);
            {
                u32 f = g_game_state.s18000.f1A5C;
                g_game_state.s18000.f1A5C = (f & 0x40000000) ? (f & ~0x40000000) : (f | 0x40000000);
            }
            if (g_game_state.s18000.f1A5C & 0x80000000U) {
                g_game_state.s18000.f1A5C &= ~0x80000000U;
            } else {
                g_game_state.s18000.f1A5C |= 0x80000000U;
            }
            if (g_game_state.s18000.f1A5C & 0x40000000) {
                sp18 = 0xFFFF;
                g_bgm_room_track_pair_ptr = &sp18;
                g_snd_bgm_slot_states[0].f1 = 0;
                g_snd_bgm_slot_states[0].f4 = 100;
                g_snd_bgm_slot_states[0].f6 = 100;
                sndmgr_load_main_bgm();
                sp18 = 0xFF33;
                g_bgm_room_track_pair_ptr = &sp18;
                g_snd_bgm_slot_states[1].f1 = 0;
                g_snd_bgm_slot_states[1].f4 = 100;
                g_snd_bgm_slot_states[1].f6 = 100;
                g_snd_bgm_slot_states[2].f1 = 0;
                g_snd_bgm_slot_states[2].f4 = 100;
                g_snd_bgm_slot_states[2].f6 = 100;
                sndmgr_load_main_bgm();
                sndmgr_load_sub_bgm();
                g_ending_seq_phase = 8;
                g_ending_phase_timer = 0;
            } else {
                ending_exit_to_title();
            }
        }
        break;
    case 8:
        if (g_ending_unlock_flags & 0x100) {
            ending_load_backdrop(2);
            ending_set_fade_level(0, 0, 1, 0);
            g_ending_unlock_flags |= 0x800;
            ending_state_fade_in();
            sndmgr_exec_bgm_cmd(0x11000000);
            g_ending_seq_phase = 9;
        } else {
            g_ending_seq_phase = 11;
        }
        g_ending_phase_timer = 0;
        g_ending_seq_substep = 1;
        break;
    case 9:
        if ((g_game_state.s18000.f025C & 0x800) && g_ending_phase_timer >= 181U && g_ending_seq_substep == 1) {
            g_ending_phase_timer = 341;
        }
        if (g_ending_phase_timer == 40 && g_ending_seq_substep == 0) {
            ending_set_label_flags(0x02000000, 1, 0);
            g_ending_seq_substep = 1;
        }
        if (g_ending_phase_timer >= 341U) {
            ending_set_label_flags(0x02000000, 0, 0);
            g_ending_unlock_flags |= 0x2008;
            ending_state_fade_out();
            g_ending_seq_phase = 10;
            g_ending_phase_timer = 0;
        }
        break;
    case 10:
        if (g_ending_phase_timer == 60) {
            g_save_slot_summary_buf = g_ending_clear_data_snapshot;
            g_game_state.s18000.f1A3C |= 8;
            ending_prep_next_scenario_save();
            g_game_state.s18000.f1A3C &= ~0x00040000;
            mode_ovl_load_and_spawn(1, 2);
            task_sleep(1);
            g_ending_seq_phase = 11;
            g_ending_phase_timer = 0;
            g_game_state.s18000.f1A3C &= ~8;
        }
        break;
    case 11:
        if (g_ending_unlock_flags & 0x200) {
            ending_load_backdrop(4);
            ending_set_fade_level(0, 0, 1, 0);
            g_ending_unlock_flags |= 0x800;
            ending_state_fade_in();
            sndmgr_exec_bgm_cmd(0x11000000);
            g_ending_seq_phase = 12;
        } else {
            g_ending_seq_phase = 14;
        }
        g_ending_phase_timer = 0;
        g_ending_seq_substep = 1;
        break;
    case 12:
        if ((g_game_state.s18000.f025C & 0x800) && g_ending_phase_timer >= 181U && g_ending_seq_substep == 1) {
            g_ending_phase_timer = 341;
        }
        if (g_ending_phase_timer == 40 && g_ending_seq_substep == 0) {
            ending_set_label_flags(0x04000000, 1, 0);
            g_ending_seq_substep = 1;
            g_ending_phase_timer = 0;
        }
        if (g_ending_phase_timer >= 341U) {
            ending_set_label_flags(0x04000000, 0, 0);
            g_ending_unlock_flags |= 0x2008;
            ending_state_fade_out();
            g_ending_seq_phase = 13;
            g_ending_phase_timer = 0;
        }
        break;
    case 13:
        if (g_ending_phase_timer == 60) {
            g_save_slot_summary_buf = g_ending_clear_data_snapshot;
            g_game_state.s18000.f1A3C |= 9;
            ending_prep_next_scenario_save();
            g_game_state.s18000.f1A3C &= ~0x00040000;
            mode_ovl_load_and_spawn(1, 2);
            task_sleep(1);
            g_ending_seq_phase = 14;
            g_ending_phase_timer = 0;
            g_game_state.s18000.f1A3C &= ~8;
            g_game_state.s18000.f1A3C &= ~1;
        }
        break;
    case 14:
        if (g_ending_unlock_flags & 0x400) {
            ending_load_backdrop(3);
            ending_set_fade_level(0, 0, 1, 0);
            g_ending_unlock_flags |= 0x800;
            ending_state_fade_in();
            sndmgr_exec_bgm_cmd(0x21000000);
            g_ending_seq_phase = 15;
            g_ending_phase_timer = 0;
            g_ending_seq_substep = 1;
        } else {
            ending_exit_to_title();
        }
        break;
    case 15:
        if (g_ending_phase_timer == 40 && g_ending_seq_substep == 0) {
            ending_set_label_flags(0x08000000, 5, 0);
        }
        if (g_ending_phase_timer == 60) {
            ending_set_label_flags(0x20000000, 1, 0);
        }
        if (g_ending_phase_timer == 240) {
            ending_set_label_flags(0x28000000, 0, 0);
            ending_set_label_flags(0x10000000, 5, 0);
        }
        if (g_ending_phase_timer == 260) {
            ending_set_label_flags(0x40000000, 1, 0);
        }
        if (g_ending_phase_timer >= 441U) {
            ending_set_label_flags(0x40000000, 0, 0);
            g_ending_unlock_flags |= 0x2008;
            ending_state_fade_out();
            g_ending_seq_phase = 16;
            g_ending_phase_timer = 0;
        }
        break;
    case 16:
        if (g_ending_phase_timer == 30) {
            ending_set_label_flags(0x50000000, 0, 0);
            ending_exit_to_title();
        }
        break;
    case 17:
        if (g_snd_bgm_fade_state == 0) {
            sp18 = 0x30FF;
            g_bgm_room_track_pair_ptr = &sp18;
            g_snd_bgm_slot_states[0].f1 = 0;
            g_snd_bgm_slot_states[0].f4 = 100;
            g_snd_bgm_slot_states[0].f6 = 100;
            sndmgr_load_main_bgm();
            sndmgr_exec_bgm_cmd(0x01000000);
            ending_state_fade_in();
            g_ending_label_fade_step = 0x10101000;
            g_ending_seq_phase = 18;
            g_ending_phase_timer = 0;
        }
        break;
    case 18:
        if (g_ending_phase_timer == 180) {
            ending_set_label_flags(1, 5, 0);
        }
        if (g_ending_phase_timer == 200) {
            ending_set_label_flags(4, 1, 0);
        }
        if (g_ending_phase_timer == 500) {
            ending_set_label_flags(4, 0, 0);
            g_ending_unlock_flags |= 0x2008;
            ending_state_fade_out();
        }
        if (g_ending_phase_timer == 640) {
            ending_set_label_flags(2, 5, 0);
        }
        if (g_ending_phase_timer == 660) {
            ending_set_label_flags(8, 1, 0);
        }
        if (g_ending_phase_timer == 1060) {
            ending_set_label_flags(8, 0, 0);
            g_ending_unlock_flags |= 0x2008;
            ending_state_fade_out();
            sndmgr_fade_out_bgm(180, 24);
        }
        if (g_ending_phase_timer == 1200) {
            ending_exit_to_title();
        }
        break;
    }
    g_ending_phase_timer++;
}

void ending_draw_result_labels(void) {
    extern s32 prim_draw_poly_ft4_quad(s32, PolyFT4 *, s32);
    extern Ovl07Disp g_game_state_hi;
    extern GlyphA k_ending_glyph_uv_table[];
    extern SlotC g_ending_label_entries[31];
    extern u32 k_ending_tex_info_ptrs[];

    PolyFT4 poly;
    PolyFT4 *p = &poly;
    SlotC *sp;
    u8 *txt;
    s32 i;
    s32 k;
    u32 col;
    u16 x, y;
    u16 tp_base = 0x80;
    GlyphA *g;

    p->pad1A = 0;
    sp = g_ending_label_entries;
    i = 31;
    do {
        i--;
        if (sp->f01 & 0x20) {
            sp->f00 = 0;
        }
        if (sp->f00 & 1) {
            txt = k_ending_result_strings;
            for (k = 0; sp->f03 != k; txt++) {
                if (*txt == 0xFF) {
                    k++;
                }
            }
            col = 0x2C;
            if (sp->f00 & 8) {
                col = 0x2E;
                sp->f08 -= g_ending_label_fade_step;
                if (sp->f08 > 0x80807FFFU) {
                    sp->f00 = 0;
                    sp->f08 = 0;
                }
            }
            if (sp->f00 & 4) {
                col = 0x2E;
                sp->f08 += g_ending_label_fade_step;
                if (sp->f08 > 0x80807FFFU) {
                    sp->f00 &= ~4;
                    sp->f08 = 0x80808000U;
                    col = 0x2C;
                }
            }
            col += sp->f08;
            x = sp->f04;
            y = sp->f06;
            while (*txt != 0xFF) {
                u8 u1, v1;
                s16 x1, y1;
                s32 w, h;
                s32 b;
                prim_reset_rdp_cache();
                g = &k_ending_glyph_uv_table[*txt];
                w = g->w;
                h = g->h;
                u1 = g->u + g->uw;
                v1 = g->v + g->vh;
                p->color.word = col;
                x1 = x + w;
                y1 = y + h;
                b = p->color.c.b;
                if (b != 0) {
                    p->color.c.b = (b - 1) * 2;
                }
                p->x0 = x;
                p->y0 = y;
                p->u0 = g->u;
                p->v0 = g->v;
                p->clut = g->clut * 8;
                p->x1 = x1;
                p->y1 = y;
                p->u1 = u1;
                p->v1 = g->v;
                p->tpage = tp_base + g->tpage;
                txt++;
                p->x2 = x;
                p->y2 = y1;
                p->u2 = g->u;
                p->v2 = v1;
                p->x3 = x1;
                p->y3 = y1;
                p->u3 = u1;
                p->v3 = v1;
                p->tex = k_ending_tex_info_ptrs[(p->tpage - 0x88) >> 1];
                p->color.c.code = 4;
                g_game_state_hi.f204 = prim_draw_poly_ft4_quad(g_game_state_hi.f204, p, 0);
                x += g->w;
            }
        }
        sp++;
    } while (i != 0);
    if (g_ending_rank_label_flags & 1) {
        ending_draw_clear_stats();
    }
}

void ending_draw_clear_stats(void) {
    extern s32 prim_draw_poly_ft4_quad(s32, PolyFT4_u7 *, s32);
    extern OtStruct g_game_state_hi;
    extern EntryA k_ending_glyph_uv_table[];
    extern State1AAC g_ending_label_entries;
    extern s32 k_ending_tex_info_ptrs[];
    extern u8 g_ending_stat_digit_glyphs[];

    PolyFT4_u7 poly;
    Arr10 x_arr = k_ending_stat_digit_x;
    Arr10 y_arr = k_ending_stat_digit_y;
    PolyFT4_u7 *p = &poly;
    u32 color = g_ending_label_entries.fA4;
    s32 i;

    if (g_ending_label_entries.f9C & 0xC) {
        color |= 0x2E;
    } else {
        color |= 0x2C;
    }

    i = 10;
    p->pad1A = 0;
    do {
        EntryA *e;
        u8 u1, v1;
        s16 x1, y1;
        s32 b;

        i--;
        prim_reset_rdp_cache();
        e = &k_ending_glyph_uv_table[g_ending_stat_digit_glyphs[i]];
        {
        u32 f8 = e->f08;
        u32 tx = x_arr.v[i];
        u32 f9 = e->f09;
        u32 ty = y_arr.v[i];
        u32 f4 = e->f04;
        u32 f6 = e->f06;
        u32 f5 = e->f05;
        u32 f7 = e->f07;
        p->f00.w = color;
        u1 = f4 + f6;
        v1 = f5 + f7;
        x1 = tx + f8;
        y1 = ty + f9;
        }
        b = p->f00.c.b;
        if (b != 0) {
            p->f00.c.b = (b - 1) * 2;
        }
        p->x0 = x_arr.v[i];
        p->y0 = y_arr.v[i];
        p->u0 = e->f04;
        p->v0 = e->f05;
        p->clut = e->f02 * 8;
        p->x1 = x1;
        p->y1 = y_arr.v[i];
        p->u1 = u1;
        p->v1 = e->f05;
        p->tpage = e->f00 + 0x80;
        p->x2 = x_arr.v[i];
        p->y2 = y1;
        p->u2 = e->f04;
        p->u3 = u1;
        p->v2 = v1;
        p->x3 = x1;
        p->y3 = y1;
        p->v3 = v1;
        p->f24 = k_ending_tex_info_ptrs[(p->tpage - 0x88) >> 1];
        p->f00.c.code = 4;
        g_game_state_hi.f204 = prim_draw_poly_ft4_quad(g_game_state_hi.f204, p, 0);
    } while (i != 0);
}

void ending_set_label_flags(u32 arg0, s8 arg1, u8 arg2) {
    extern s32 g_ending_label_entries;

    u32 var_a3;
    void *var_v1;

    var_v1 = (void *)((s32)&g_ending_label_entries);
    var_a3 = 0;
    do {
        if ((arg0 >> var_a3) & 1) {
            (*(s8 *)(var_v1)) = arg1;
        } else if (arg2) {
            (*(s8 *)(var_v1)) = 0;
        }
        if ((*(u8 *)((s8 *)(var_v1) + (1))) & 0x20) {
            (*(s8 *)(var_v1)) = 0;
        }
        var_a3 += 1;
        var_v1 += 0xC;
    } while (var_a3 < 0x1FU);
}

void ending_calc_rank_and_unlocks(void) {
    extern GameState_u9 g_game_state;
    extern u16 g_ending_clear_rank;
    extern u8 g_ending_score_time;
    extern u8 g_ending_score_saves;
    extern u8 g_ending_score_sprays;
    extern Ovl07Stat g_ending_clear_data_snapshot;
    extern s8 g_ending_stat_digit_glyphs[];

    RankTable tbl;
    GameState_u9 *gs;
    u32 elapsed;
    u32 limit;
    u32 i;

    tbl = k_ending_rank_thresholds;
    gs = &g_game_state;
    {
        s32 tmp = gs->s20000.f1480 + n64_sched_wait_retrace(-1);
        elapsed = tmp - gs->s18000.f534;
    }
    g_ending_clear_hours = elapsed / 216000;
    if (g_ending_clear_hours != 0) {
        if (g_ending_clear_hours >= 99) {
            g_ending_stat_digit_glyphs[0] = 0x20;
            g_ending_stat_digit_glyphs[1] = 0x20;
        } else {
            g_ending_stat_digit_glyphs[0] = (g_ending_clear_hours / 10) + 0x17;
            g_ending_stat_digit_glyphs[1] = (g_ending_clear_hours % 10) + 0x17;
        }
    } else {
        g_ending_stat_digit_glyphs[0] = 0x17;
        g_ending_stat_digit_glyphs[1] = 0x17;
    }
    g_ending_stat_digit_glyphs[2] = 0x24;
    g_ending_stat_digit_glyphs[5] = 0x24;
    limit = elapsed % 216000;
    g_ending_clear_minutes = limit / 3600;
    limit = elapsed % 3600;
    g_ending_clear_seconds = limit / 60;
    g_ending_stat_digit_glyphs[3] = (g_ending_clear_minutes / 10) + 0x17;
    g_ending_stat_digit_glyphs[4] = (g_ending_clear_minutes % 10) + 0x17;
    g_ending_stat_digit_glyphs[6] = (g_ending_clear_seconds / 10) + 0x17;
    g_ending_stat_digit_glyphs[7] = (g_ending_clear_seconds % 10) + 0x17;
    g_ending_clear_saves = g_ending_snapshot_save_count;
    if (g_ending_clear_saves >= 99) {
        g_ending_stat_digit_glyphs[8] = 0x20;
        g_ending_stat_digit_glyphs[9] = 0x20;
    } else {
        g_ending_stat_digit_glyphs[8] = (g_ending_clear_saves / 10) + 0x17;
        g_ending_stat_digit_glyphs[9] = (g_ending_clear_saves % 10) + 0x17;
    }

    limit = 0x83D60;
    i = 0;
    while (elapsed > limit) {
        i++;
        limit += 0x34BC0;
        if (i >= 10) {
            i = 10;
            break;
        }
    }
    g_ending_score_time = 100 - i * 10;

    if (g_ending_clear_data_snapshot.f20 >= 20) {
        g_ending_score_saves = 0;
    } else {
        g_ending_score_saves = 100 - g_ending_clear_data_snapshot.f20 * 5;
    }

    if (g_ending_clear_data_snapshot.f1E >= 6) {
        g_ending_score_sprays = 0;
    } else {
        g_ending_score_sprays = 100 - g_ending_clear_data_snapshot.f1E * 15;
    }

    g_ending_clear_rank = g_ending_score_time + g_ending_score_saves + g_ending_score_sprays;
    if (g_game_state.s18000.f1A5C & 0x800000) {
        if (g_ending_clear_rank >= 50) {
            g_ending_clear_rank -= 50;
        } else {
            g_ending_clear_rank = 0;
        }
    }

    i = 0;
    while (g_ending_clear_rank < tbl.a[i]) {
        i++;
    }
    g_ending_clear_rank = i;

    if (!(g_game_state.s18000.f1A5C & 0x04000000)) {
        if (g_ending_score_time == 100 && g_ending_clear_rank < 2) {
            if (ending_find_unlocked_weapon(0x11) == 0) {
                g_ending_unlock_rocket_color = 0x808080;
                g_ending_unlock_flags |= 0xA0;
            } else {
                g_ending_unlock_rocket_color = 0;
                g_ending_unlock_flags |= 0x20;
            }
        } else if (ending_find_unlocked_weapon(0x11) != 0) {
            g_ending_unlock_rocket_color = 0;
            g_ending_unlock_flags |= 0x20;
        }

        if (g_game_state.s18000.f1A5C & 0x40000000) {
            if (g_ending_score_sprays == 100 && g_ending_clear_rank < 2) {
                if (ending_find_unlocked_weapon(0xF) == 0) {
                    g_ending_unlock_smg_color = 0x808080;
                    g_ending_unlock_flags |= 0x90;
                } else {
                    g_ending_unlock_smg_color = 0;
                    g_ending_unlock_flags |= 0x10;
                }
            } else if (ending_find_unlocked_weapon(0xF) != 0) {
                g_ending_unlock_smg_color = 0;
                g_ending_unlock_flags |= 0x10;
            }

            if (g_ending_score_saves == 100 && g_ending_clear_rank < 2) {
                if (ending_find_unlocked_weapon(0x12) == 0) {
                    g_ending_unlock_gatling_color = 0x808080;
                    g_ending_unlock_flags |= 0xC0;
                } else {
                    g_ending_unlock_gatling_color = 0;
                    g_ending_unlock_flags |= 0x40;
                }
            } else if (ending_find_unlocked_weapon(0x12) != 0) {
                g_ending_unlock_gatling_color = 0;
                g_ending_unlock_flags |= 0x40;
            }

            if (bitflag_test(&g_ending_next_scenario_save.f170, 0x13) != 0) {
                if (bitflag_test(&g_ending_next_scenario_save.f170, 0x14) == 0 && g_ending_next_scenario_save.f170.f156 >= 2) {
                    bitflag_set(&g_ending_next_scenario_save.f170, 0x14);
                    g_ending_unlock_flags |= 0x200;
                }
            } else if (g_ending_clear_rank == 0) {
                bitflag_set(&g_ending_next_scenario_save.f170, 0x13);
                g_ending_unlock_flags |= 0x100;
            }

            if (bitflag_test(&g_ending_next_scenario_save, 0x9C) == 0 && bitflag_test(&g_ending_next_scenario_save.f170, 0x12) != 0) {
                g_ending_unlock_flags |= 0x400;
            }
        } else {
            if (ending_find_unlocked_weapon(0xF) != 0) {
                g_ending_unlock_smg_color = 0;
                g_ending_unlock_flags |= 0x10;
            }
            if (ending_find_unlocked_weapon(0x12) != 0) {
                g_ending_unlock_gatling_color = 0;
                g_ending_unlock_flags |= 0x40;
            }
            if (bitflag_test(&g_ending_next_scenario_save, 0x9C) == 0) {
                bitflag_set(&g_ending_next_scenario_save.f170, 0x12);
            }
        }
    }
}

s32 ending_find_unlocked_weapon(u8 arg0) {
    extern Ovl07Dat g_ending_clear_data_snapshot;

    s32 i;
    u8 id;

    i = 11;
    do {
        i--;
        id = g_ending_clear_data_snapshot.inv[i].id;
        if (id == arg0 && ((id != 17 && id != 15) || g_ending_clear_data_snapshot.inv[i].qty == 255)) {
            return ++i;
        }
    } while (i != 0);
    i = 64;
    do {
        i--;
        id = g_ending_clear_data_snapshot.box[i].id;
        if (id == arg0 && ((id != 17 && id != 15) || g_ending_clear_data_snapshot.box[i].qty == 255)) {
            return (++i) << 16;
        }
    } while (i != 0);
    return 0;
}
