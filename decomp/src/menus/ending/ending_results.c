/* menus/ending/ending_results.c (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum EndingSeqPhase {
    ENDING_SEQ_START_BGM         = 0,
    ENDING_SEQ_START_CREDITS     = 1,
    ENDING_SEQ_CREDITS_IDLE      = 2,
    ENDING_SEQ_WAIT_CREDITS      = 3,
    ENDING_SEQ_SHOW_RESULTS      = 4,
    ENDING_SEQ_RESULTS_HOLD      = 5,
    ENDING_SEQ_WEAPON_UNLOCK     = 6,
    ENDING_SEQ_SAVE_CLEAR_DATA   = 7,
    ENDING_SEQ_CHECK_HUNK_UNLOCK = 8,
    ENDING_SEQ_HUNK_UNLOCK_HOLD  = 9,
    ENDING_SEQ_HUNK_UNLOCK_SAVE  = 10,
    ENDING_SEQ_CHECK_TOFU_UNLOCK = 11,
    ENDING_SEQ_TOFU_UNLOCK_HOLD  = 12,
    ENDING_SEQ_TOFU_UNLOCK_SAVE  = 13,
    ENDING_SEQ_CHECK_EX_UNLOCK   = 14,
    ENDING_SEQ_EX_UNLOCK_HOLD    = 15,
    ENDING_SEQ_EX_UNLOCK_EXIT    = 16,
    ENDING_SEQ_EXTRA_START       = 17,
    ENDING_SEQ_EXTRA_HOLD        = 18
} EndingSeqPhase;

typedef struct {
    u8 pad0[0x1827C];
    void *room_data;
    u8 pad18280[4];
    s32 scratch_buf;
    u8 pad18288[0x17D4];
    s32 scenario_flags;
    u8 pad19A60[0x14];
    s8 bgm_vol_a;
    s8 bgm_vol_b;
} EndingInitGameState;
typedef struct {
    u8 pad0[0x18];
    s32 tlut_addr;
} ImgInfo;
typedef struct {
    u8 pad0[6];
    s8 room_flags;
    u8 pad7;
    s32 snd_bank_addr;
} EndingRoomObj;
typedef struct {
    s32 w[0x13B];
} Copy4EC;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x25C];
        u16 pad_repeat;
        u8 pad25E[0x17DE];
        u32 game_flags;
        u8 pad1A40[0x1C];
        u32 scenario_flags;
    } s18000;
} EndingSeqGameState;
typedef struct {
    u8 track_id;
    u8 play_state;
    u8 pad2[2];
    s16 vol_cur;
    s16 vol_target;
} EndingBgmSlotState;
typedef struct {
    u8 flags;
    u8 pad[11];
} EndingLabelFlagSlot;
typedef struct {
    s32 w[315];
} Copy1260;
typedef struct {
    u8 flags;
    u8 attr;
    u8 pad02;
    u8 str_idx;
    u16 pos_x;
    u16 pos_y;
    u32 color_rgb;
} EndingLabelEntry;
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
    s32 dl_ptr;
} Ovl07Disp;
typedef struct {
    u16 v[10];
} Arr10;
typedef struct {
    u16 tpage;
    u16 clut;
    u8 u;
    u8 v;
    u8 uw;
    u8 vh;
    u8 w;
    u8 h;
} EndingGlyphEntry;
typedef struct {
    u8 pad00[0x9C];
    u8 rank_flags;
    u8 pad9D[7];
    u32 rank_color;
} EndingRankLabelState;
typedef struct {
    union {
        u32 w;
        struct { u8 r, g, b, code; } c;
    } color;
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
    s32 tex;
} EndingStatPolyFT4;
typedef struct {
    u8 pad00[0x204];
    s32 dl_ptr;
} OtStruct;
typedef struct {
    u16 a[5];
} RankTable;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x534];
        s32 start_frame;
        u8 pad538[0x1524];
        u32 scenario_flags;
    } s18000;
    u8 pad19A60[0x65A0];
    struct {
        u8 pad00[0x1480];
        s32 accum_frames;
    } s20000;
} EndingRankGameState;
typedef struct {
    u8 pad00[0x1E];
    u16 spray_count;
    u16 save_count;
} Ovl07Stat;
typedef struct {
    u8 pad00[0x170];
    struct {
        u8 pad00[0x156];
        u8 clear_count;
    } extra_flags;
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
extern EndingRoomObj g_ending_room_obj;
extern s16 g_fade_channels;
extern s32 g_gfx_bg_zbuf_scratch_addr;
extern u8 g_snd_bgm_fade_state;
extern u16 *g_bgm_room_track_pair_ptr;
extern EndingBgmSlotState g_snd_bgm_slot_states[];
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
extern void fade_set_bg_clear_mode(s32, s32);
extern s32 prim_draw_poly_ft4_quad(s32, void *, s32);
extern void task_sleep(s32);
extern u8 g_ending_clear_data_snapshot[];
extern u16 g_ending_clear_rank;
extern u32 g_ending_fade_label_idx;
extern EndingLabelFlagSlot g_ending_label_entries[];
extern u32 g_ending_phase_timer;
extern u8 g_ending_score_saves;
extern u8 g_ending_score_sprays;
extern u8 g_ending_score_time;
extern u8 g_ending_seq_phase;
extern u8 g_ending_stat_digit_glyphs[];
extern u8 g_game_state[];
extern u8 g_game_state_hi[];
extern u8 g_save_slot_summary_buf[];
extern u8 k_ending_glyph_uv_table[];
extern u32 k_ending_tex_info_ptrs[];
void ending_init(void);
void ending_draw_result_labels(void);
void ending_draw_clear_stats(void);
void ending_set_label_flags(u32 label_mask, s8 flags, u8 clear_unmatched);
void ending_calc_rank_and_unlocks(void);
s32 ending_find_unlocked_weapon(u8 item_id);

void ending_main(void) {

    ending_init();
    do {
        k_ending_state_tbl[g_ending_main_state]();
        ending_draw_result_labels();
        task_sleep(1);
    } while (1);
}

void ending_init(void) {

    s32 pad[4];
    s32 sz;

    main_queue_video_mode(0);
    sndmgr_fade_out_bgm(0xB4, 0x18);
    g_pad_rumble_stop_req = 1;
    ((EndingInitGameState *)g_game_state)->scenario_flags &= ~0x10;
    fade_set_bg_clear_mode(2, 1);
    g_screen_fade_ctrl[0xF] = 0;
    pad_ctrl_set_repeat_config(0xF01C, 0x803);
    gfx_cam_set_projection(0xC8);
    g_screen_fade_ctrl[0xE] = 0;
    g_ending_backdrop_loaded_flag = 0;
    ((EndingInitGameState *)g_game_state)->scratch_buf = (g_arena_room_scratch_buf + 0x10007) & ~7;
    ((EndingInitGameState *)g_game_state)->scratch_buf = (prim_load_rom_tex(((EndingInitGameState *)g_game_state)->scratch_buf, &g_ending_tex_info_0, 0x15BE, 1) + 7) & ~7;
    ((EndingInitGameState *)g_game_state)->scratch_buf = (prim_load_rom_tex(((EndingInitGameState *)g_game_state)->scratch_buf, &g_ending_tex_info_1, 0x15BF, 1) + 7) & ~7;
    ((EndingInitGameState *)g_game_state)->scratch_buf = (prim_load_rom_tex(((EndingInitGameState *)g_game_state)->scratch_buf, &g_ending_tex_info_2, 0x15C0, 1) + 7) & ~7;
    ((EndingInitGameState *)g_game_state)->scratch_buf = (prim_load_rom_tex(((EndingInitGameState *)g_game_state)->scratch_buf, &g_ending_tex_info_3, 0x15C1, 1) + 7) & ~7;
    {
        s32 p = g_ending_tex_info_0.tlut_addr;
        ((EndingInitGameState *)g_game_state)->scratch_buf = (((EndingInitGameState *)g_game_state)->scratch_buf + 7) & ~7;
        ((EndingInitGameState *)g_game_state)->bgm_vol_b = 0x10;
        ((EndingInitGameState *)g_game_state)->bgm_vol_a = 8;
        g_ending_tex_info_3.tlut_addr = p;
        g_ending_tex_info_2.tlut_addr = p;
        g_ending_tex_info_1.tlut_addr = p;
    }
    sz = rom_archive_load_entry(0x758, ((EndingInitGameState *)g_game_state)->scratch_buf, 1, g_ending_room_snd_load_ctx);
    g_ending_room_obj.room_flags = 0;
    ((EndingInitGameState *)g_game_state)->room_data = &g_ending_room_obj;
    {
        s32 cur = ((EndingInitGameState *)g_game_state)->scratch_buf;
        g_ending_room_obj.snd_bank_addr = cur;
        cur += sz;
        ((EndingInitGameState *)g_game_state)->scratch_buf = cur;
        bgm_ctrl_load_room_se_bank(cur);
    }
    g_ending_main_state = 1;
    if (((EndingInitGameState *)g_game_state)->scenario_flags & 0x02000000) {
        g_ending_seq_phase = 0x11;
    } else {
        g_ending_seq_phase = 0;
    }
    g_ending_phase_timer = 0;
    g_ending_unlock_flags = 0x2000;
    g_ending_fade_label_idx = 0;
    *(Copy4EC *)g_ending_clear_data_snapshot = *(Copy4EC *)g_save_slot_summary_buf;
    g_ending_clear_rank = 0;
    g_ending_score_time = 0;
    g_ending_score_saves = 0;
    g_ending_score_sprays = 0;
    ending_calc_rank_and_unlocks();
}

void ending_exit_to_title(void) {

    s32 wait_frames;

    wait_frames = 60;
    do {
        wait_frames -= 1;
        fade_set_bg_clear_mode(2, 1);
        task_sleep(1);
    } while (wait_frames != 0);
    main_reset_global_game_state();
    fade_set_bg_clear_mode(2, 1);
    mode_ovl_load_and_chain(1);
}

void ending_state_fade_in(void) {

    u16 flags;

    if (*(u16 *)((s32)&g_ending_unlock_flags) & 1) {
        if (fade_is_channel_done(0) != 0) {
            *(s8 *)((s32)&g_ending_main_state) = 1;
            *(u16 *)((s32)&g_ending_unlock_flags) ^= 1;
        }
    } else {
        fade_start_channel(0x200, -0x100, 7, 1);
        (*(s8 *)((void *)((s32)&g_ending_main_state))) = 0;
        flags = *(u16 *)((s32)&g_ending_unlock_flags) | 1;
        *(u16 *)((s32)&g_ending_unlock_flags) = flags;
        if (flags & 0x800) {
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

    u16 flags;
    u16 next_flags;
    u16 cur_flags;

    flags = *(u16 *)((s32)&g_ending_unlock_flags);
    if (flags & 2) {
        if ((g_fade_channels < 0) || (g_fade_channels == 0x7FFF)) {
            next_flags = flags ^ 2;
            *(u16 *)((s32)&g_ending_unlock_flags) = next_flags;
            if (next_flags & 4) {
                *(u16 *)((s32)&g_ending_unlock_flags) = flags ^ 6;
                *(s8 *)((s32)&g_ending_main_state) = 3;
            } else if (next_flags & 8) {
                *(u16 *)((s32)&g_ending_unlock_flags) = flags ^ 0xA;
                (*(s8 *)((void *)((s32)&g_ending_main_state))) = 1;
            } else {
                (*(s8 *)((void *)((s32)&g_ending_main_state))) = 0;
            }
            cur_flags = (*(u16 *)((void *)((s32)&g_ending_unlock_flags)));
            if (cur_flags & 0x2000) {
                (*(u16 *)((void *)((s32)&g_ending_unlock_flags))) = (u16) (cur_flags ^ 0x2000);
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

    s16 phase_delays[2] = { 600, 1200 };
    u16 bgm_track_pair;

    switch (g_ending_seq_phase) {
    case ENDING_SEQ_START_BGM:
        if (g_snd_bgm_fade_state == 0) {
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & 0x40000000) {
                fmvplay_start_movie(0xE);
            }
            bgm_track_pair = 0x26FF;
            g_bgm_room_track_pair_ptr = &bgm_track_pair;
            g_snd_bgm_slot_states[0].play_state = 0;
            g_snd_bgm_slot_states[0].vol_cur = 100;
            g_snd_bgm_slot_states[0].vol_target = 100;
            sndmgr_load_main_bgm();
            sndmgr_exec_bgm_cmd(0x01000000);
            g_ending_seq_phase = 1;
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_START_CREDITS:
        if (g_ending_phase_timer == 300) {
            ending_run_credits_scroll();
            g_ending_seq_phase = 3;
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_CREDITS_IDLE:
        break;
    case ENDING_SEQ_WAIT_CREDITS:
        if (!(((EndingSeqGameState *)g_game_state)->s18000.game_flags & 0x200)) {
            if (!(((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & 0x40000000)) {
                g_ending_unlock_flags |= 0x800;
                sndmgr_fade_out_bgm(180, 24);
            }
            g_ending_seq_phase = 4;
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_SHOW_RESULTS:
        if (g_snd_bgm_fade_state == 0) {
            if (!(((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & 0x40000000)) {
                bgm_track_pair = 0xFFFF;
                g_bgm_room_track_pair_ptr = &bgm_track_pair;
                g_snd_bgm_slot_states[0].play_state = 0;
                g_snd_bgm_slot_states[0].vol_cur = 100;
                g_snd_bgm_slot_states[0].vol_target = 100;
                sndmgr_load_main_bgm();
            }
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & 0x80000000U) {
                ending_load_backdrop(1);
            } else {
                ending_load_backdrop(0);
            }
            ending_set_fade_level(0, 0, 1, 0);
            g_ending_unlock_flags |= 0x800;
            ending_state_fade_in();
            bgm_track_pair = 0x26FF;
            g_bgm_room_track_pair_ptr = &bgm_track_pair;
            g_snd_bgm_slot_states[0].play_state = 0;
            g_snd_bgm_slot_states[0].vol_cur = 100;
            g_snd_bgm_slot_states[0].vol_target = 100;
            sndmgr_load_main_bgm();
            sndmgr_exec_bgm_cmd(0x01000000);
            g_ending_seq_phase = 5;
            g_ending_phase_timer = 0;
            g_ending_seq_substep = 0;
        }
        break;
    case ENDING_SEQ_RESULTS_HOLD:
        if (((EndingSeqGameState *)g_game_state)->s18000.pad_repeat & 0x800) {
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
            g_ending_label_entries[g_ending_clear_rank + 4].flags = 5;
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & 0x40000000) {
                if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & 0x80000000U) {
                    g_ending_label_entries[12].flags = 5;
                } else {
                    g_ending_label_entries[11].flags = 5;
                }
            } else {
                if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & 0x80000000U) {
                    g_ending_label_entries[10].flags = 5;
                } else {
                    g_ending_label_entries[9].flags = 5;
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
    case ENDING_SEQ_WEAPON_UNLOCK:
        if (g_ending_phase_timer >= 301U && (((EndingSeqGameState *)g_game_state)->s18000.pad_repeat & 0x800)) {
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
    case ENDING_SEQ_SAVE_CLEAR_DATA:
        if (g_snd_bgm_fade_state == 0) {
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & 0x40000000) {
                s32 id = g_gfx_bg_zbuf_scratch_addr;
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags &= ~0x40000000;
                sram_write_header_word(g_gfx_bg_zbuf_scratch_addr, sram_read_header_word(id) | 1);
            } else {
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags |= 0x40000000;
            }
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & 0x80000000U) {
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags &= ~0x80000000U;
            } else {
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags |= 0x80000000U;
            }
            ending_prep_next_scenario_save();
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags &= ~0x00040000;
            mode_ovl_load_and_spawn(1, 2);
            task_sleep(1);
            {
                u32 f = ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags;
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags = (f & 0x40000000) ? (f & ~0x40000000) : (f | 0x40000000);
            }
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & 0x80000000U) {
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags &= ~0x80000000U;
            } else {
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags |= 0x80000000U;
            }
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & 0x40000000) {
                bgm_track_pair = 0xFFFF;
                g_bgm_room_track_pair_ptr = &bgm_track_pair;
                g_snd_bgm_slot_states[0].play_state = 0;
                g_snd_bgm_slot_states[0].vol_cur = 100;
                g_snd_bgm_slot_states[0].vol_target = 100;
                sndmgr_load_main_bgm();
                bgm_track_pair = 0xFF33;
                g_bgm_room_track_pair_ptr = &bgm_track_pair;
                g_snd_bgm_slot_states[1].play_state = 0;
                g_snd_bgm_slot_states[1].vol_cur = 100;
                g_snd_bgm_slot_states[1].vol_target = 100;
                g_snd_bgm_slot_states[2].play_state = 0;
                g_snd_bgm_slot_states[2].vol_cur = 100;
                g_snd_bgm_slot_states[2].vol_target = 100;
                sndmgr_load_main_bgm();
                sndmgr_load_sub_bgm();
                g_ending_seq_phase = 8;
                g_ending_phase_timer = 0;
            } else {
                ending_exit_to_title();
            }
        }
        break;
    case ENDING_SEQ_CHECK_HUNK_UNLOCK:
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
    case ENDING_SEQ_HUNK_UNLOCK_HOLD:
        if ((((EndingSeqGameState *)g_game_state)->s18000.pad_repeat & 0x800) && g_ending_phase_timer >= 181U && g_ending_seq_substep == 1) {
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
    case ENDING_SEQ_HUNK_UNLOCK_SAVE:
        if (g_ending_phase_timer == 60) {
            *(Copy1260 *)g_save_slot_summary_buf = *(Copy1260 *)g_ending_clear_data_snapshot;
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags |= 8;
            ending_prep_next_scenario_save();
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags &= ~0x00040000;
            mode_ovl_load_and_spawn(1, 2);
            task_sleep(1);
            g_ending_seq_phase = 11;
            g_ending_phase_timer = 0;
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags &= ~8;
        }
        break;
    case ENDING_SEQ_CHECK_TOFU_UNLOCK:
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
    case ENDING_SEQ_TOFU_UNLOCK_HOLD:
        if ((((EndingSeqGameState *)g_game_state)->s18000.pad_repeat & 0x800) && g_ending_phase_timer >= 181U && g_ending_seq_substep == 1) {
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
    case ENDING_SEQ_TOFU_UNLOCK_SAVE:
        if (g_ending_phase_timer == 60) {
            *(Copy1260 *)g_save_slot_summary_buf = *(Copy1260 *)g_ending_clear_data_snapshot;
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags |= 9;
            ending_prep_next_scenario_save();
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags &= ~0x00040000;
            mode_ovl_load_and_spawn(1, 2);
            task_sleep(1);
            g_ending_seq_phase = 14;
            g_ending_phase_timer = 0;
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags &= ~8;
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags &= ~1;
        }
        break;
    case ENDING_SEQ_CHECK_EX_UNLOCK:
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
    case ENDING_SEQ_EX_UNLOCK_HOLD:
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
    case ENDING_SEQ_EX_UNLOCK_EXIT:
        if (g_ending_phase_timer == 30) {
            ending_set_label_flags(0x50000000, 0, 0);
            ending_exit_to_title();
        }
        break;
    case ENDING_SEQ_EXTRA_START:
        if (g_snd_bgm_fade_state == 0) {
            bgm_track_pair = 0x30FF;
            g_bgm_room_track_pair_ptr = &bgm_track_pair;
            g_snd_bgm_slot_states[0].play_state = 0;
            g_snd_bgm_slot_states[0].vol_cur = 100;
            g_snd_bgm_slot_states[0].vol_target = 100;
            sndmgr_load_main_bgm();
            sndmgr_exec_bgm_cmd(0x01000000);
            ending_state_fade_in();
            g_ending_label_fade_step = 0x10101000;
            g_ending_seq_phase = 18;
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_EXTRA_HOLD:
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

    PolyFT4 poly;
    PolyFT4 *p = &poly;
    EndingLabelEntry *sp;
    u8 *txt;
    s32 i;
    s32 k;
    u32 col;
    u16 x, y;
    u16 tp_base = 0x80;
    GlyphA *g;

    p->pad1A = 0;
    sp = (EndingLabelEntry *)g_ending_label_entries;
    i = 31;
    do {
        i--;
        if (sp->attr & 0x20) {
            sp->flags = 0;
        }
        if (sp->flags & 1) {
            txt = k_ending_result_strings;
            for (k = 0; sp->str_idx != k; txt++) {
                if (*txt == 0xFF) {
                    k++;
                }
            }
            col = 0x2C;
            if (sp->flags & 8) {
                col = 0x2E;
                sp->color_rgb -= g_ending_label_fade_step;
                if (sp->color_rgb > 0x80807FFFU) {
                    sp->flags = 0;
                    sp->color_rgb = 0;
                }
            }
            if (sp->flags & 4) {
                col = 0x2E;
                sp->color_rgb += g_ending_label_fade_step;
                if (sp->color_rgb > 0x80807FFFU) {
                    sp->flags &= ~4;
                    sp->color_rgb = 0x80808000U;
                    col = 0x2C;
                }
            }
            col += sp->color_rgb;
            x = sp->pos_x;
            y = sp->pos_y;
            while (*txt != 0xFF) {
                u8 u1, v1;
                s16 x1, y1;
                s32 w, h;
                s32 b;
                prim_reset_rdp_cache();
                g = &((GlyphA *)k_ending_glyph_uv_table)[*txt];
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
                ((Ovl07Disp *)g_game_state_hi)->dl_ptr = prim_draw_poly_ft4_quad(((Ovl07Disp *)g_game_state_hi)->dl_ptr, p, 0);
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

    EndingStatPolyFT4 poly;
    Arr10 x_arr = k_ending_stat_digit_x;
    Arr10 y_arr = k_ending_stat_digit_y;
    EndingStatPolyFT4 *p = &poly;
    u32 color = ((EndingRankLabelState *)g_ending_label_entries)->rank_color;
    s32 i;

    if (((EndingRankLabelState *)g_ending_label_entries)->rank_flags & 0xC) {
        color |= 0x2E;
    } else {
        color |= 0x2C;
    }

    i = 10;
    p->pad1A = 0;
    do {
        EndingGlyphEntry *e;
        u8 u1, v1;
        s16 x1, y1;
        s32 b;

        i--;
        prim_reset_rdp_cache();
        e = &((EndingGlyphEntry *)k_ending_glyph_uv_table)[g_ending_stat_digit_glyphs[i]];
        {
        u32 gw = e->w;
        u32 tx = x_arr.v[i];
        u32 gh = e->h;
        u32 ty = y_arr.v[i];
        u32 gu = e->u;
        u32 guw = e->uw;
        u32 gv = e->v;
        u32 gvh = e->vh;
        p->color.w = color;
        u1 = gu + guw;
        v1 = gv + gvh;
        x1 = tx + gw;
        y1 = ty + gh;
        }
        b = p->color.c.b;
        if (b != 0) {
            p->color.c.b = (b - 1) * 2;
        }
        p->x0 = x_arr.v[i];
        p->y0 = y_arr.v[i];
        p->u0 = e->u;
        p->v0 = e->v;
        p->clut = e->clut * 8;
        p->x1 = x1;
        p->y1 = y_arr.v[i];
        p->u1 = u1;
        p->v1 = e->v;
        p->tpage = e->tpage + 0x80;
        p->x2 = x_arr.v[i];
        p->y2 = y1;
        p->u2 = e->u;
        p->u3 = u1;
        p->v2 = v1;
        p->x3 = x1;
        p->y3 = y1;
        p->v3 = v1;
        p->tex = k_ending_tex_info_ptrs[(p->tpage - 0x88) >> 1];
        p->color.c.code = 4;
        ((OtStruct *)g_game_state_hi)->dl_ptr = prim_draw_poly_ft4_quad(((OtStruct *)g_game_state_hi)->dl_ptr, p, 0);
    } while (i != 0);
}

void ending_set_label_flags(u32 label_mask, s8 flags, u8 clear_unmatched) {

    u32 idx;
    EndingLabelEntry *entry;

    entry = (EndingLabelEntry *)g_ending_label_entries;
    idx = 0;
    do {
        if ((label_mask >> idx) & 1) {
            entry->flags = flags;
        } else if (clear_unmatched) {
            entry->flags = 0;
        }
        if (entry->attr & 0x20) {
            entry->flags = 0;
        }
        idx += 1;
        entry++;
    } while (idx < 0x1FU);
}

void ending_calc_rank_and_unlocks(void) {

    RankTable tbl;
    EndingRankGameState *gs;
    u32 elapsed;
    u32 limit;
    u32 i;

    tbl = k_ending_rank_thresholds;
    gs = ((EndingRankGameState *)g_game_state);
    {
        s32 tmp = gs->s20000.accum_frames + n64_sched_wait_retrace(-1);
        elapsed = tmp - gs->s18000.start_frame;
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

    if (((Ovl07Stat *)g_ending_clear_data_snapshot)->save_count >= 20) {
        g_ending_score_saves = 0;
    } else {
        g_ending_score_saves = 100 - ((Ovl07Stat *)g_ending_clear_data_snapshot)->save_count * 5;
    }

    if (((Ovl07Stat *)g_ending_clear_data_snapshot)->spray_count >= 6) {
        g_ending_score_sprays = 0;
    } else {
        g_ending_score_sprays = 100 - ((Ovl07Stat *)g_ending_clear_data_snapshot)->spray_count * 15;
    }

    g_ending_clear_rank = g_ending_score_time + g_ending_score_saves + g_ending_score_sprays;
    if (((EndingRankGameState *)g_game_state)->s18000.scenario_flags & 0x800000) {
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

    if (!(((EndingRankGameState *)g_game_state)->s18000.scenario_flags & 0x04000000)) {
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

        if (((EndingRankGameState *)g_game_state)->s18000.scenario_flags & 0x40000000) {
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

            if (bitflag_test(&g_ending_next_scenario_save.extra_flags, 0x13) != 0) {
                if (bitflag_test(&g_ending_next_scenario_save.extra_flags, 0x14) == 0 && g_ending_next_scenario_save.extra_flags.clear_count >= 2) {
                    bitflag_set(&g_ending_next_scenario_save.extra_flags, 0x14);
                    g_ending_unlock_flags |= 0x200;
                }
            } else if (g_ending_clear_rank == 0) {
                bitflag_set(&g_ending_next_scenario_save.extra_flags, 0x13);
                g_ending_unlock_flags |= 0x100;
            }

            if (bitflag_test(&g_ending_next_scenario_save, 0x9C) == 0 && bitflag_test(&g_ending_next_scenario_save.extra_flags, 0x12) != 0) {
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
                bitflag_set(&g_ending_next_scenario_save.extra_flags, 0x12);
            }
        }
    }
}

s32 ending_find_unlocked_weapon(u8 item_id) {

    s32 i;
    u8 id;

    i = 11;
    do {
        i--;
        id = ((Ovl07Dat *)g_ending_clear_data_snapshot)->inv[i].id;
        if (id == item_id && ((id != 17 && id != 15) || ((Ovl07Dat *)g_ending_clear_data_snapshot)->inv[i].qty == 255)) {
            return ++i;
        }
    } while (i != 0);
    i = 64;
    do {
        i--;
        id = ((Ovl07Dat *)g_ending_clear_data_snapshot)->box[i].id;
        if (id == item_id && ((id != 17 && id != 15) || ((Ovl07Dat *)g_ending_clear_data_snapshot)->box[i].qty == 255)) {
            return (++i) << 16;
        }
    } while (i != 0);
    return 0;
}
