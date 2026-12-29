/* menus/ending/ending_results.c (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define ENDING_BGM_FADE_RATE          0xB4
#define ENDING_BGM_FADE_VOL           0x18
#define ENDING_SCEN_FLAG_CLR_10       0x10
#define ENDING_SCEN_FLAG_SPECIAL_WPN  0x800000
#define ENDING_SCEN_FLAG_EXTRA_MODE   0x02000000
#define ENDING_SCEN_FLAG_NO_UNLOCK    0x04000000
#define ENDING_SCEN_FLAG_SCENARIO_B   0x40000000
#define ENDING_SCEN_FLAG_CLAIRE       0x80000000U
#define ENDING_GAME_FLAG_CREDITS_BUSY 0x200
#define ENDING_GAME_FLAG_SAVE_LOCK    0x00040000
#define ENDING_FADE_CTRL_IDX_E        0xE
#define ENDING_FADE_CTRL_IDX_F        0xF
#define ENDING_PAD_REPEAT_MASK        0xF01C
#define ENDING_PAD_REPEAT_CFG         0x803
#define ENDING_PAD_SKIP_MASK          0x800
#define ENDING_CAM_PROJECTION         0xC8
#define ENDING_SCRATCH_BASE_ALIGN     0x10007
#define ENDING_TEX_ROM_ID_0           0x15BE
#define ENDING_TEX_ROM_ID_1           0x15BF
#define ENDING_TEX_ROM_ID_2           0x15C0
#define ENDING_TEX_ROM_ID_3           0x15C1
#define ENDING_BGM_VOL_B_INIT         0x10
#define ENDING_SND_BANK_ROM_ID        0x758
#define ENDING_FADE_CHAN_MODE         0x200
#define ENDING_FADE_RATE_IN           (-0x100)
#define ENDING_FADE_RATE_OUT          0x100
#define ENDING_FLAG_FADE_TO_SEQ_XOR   0xA
#define ENDING_FLAG_UNLOCK_SMG        0x10
#define ENDING_FLAG_UNLOCK_ROCKET     0x20
#define ENDING_FLAG_UNLOCK_GATLING    0x40
#define ENDING_FLAG_NEW_WEAPON        0x80
#define ENDING_FLAG_NEW_SMG           0x90
#define ENDING_FLAG_NEW_ROCKET        0xA0
#define ENDING_FLAG_NEW_GATLING       0xC0
#define ENDING_FLAG_UNLOCK_HUNK       0x100
#define ENDING_FLAG_UNLOCK_TOFU       0x200
#define ENDING_FLAG_UNLOCK_EX         0x400
#define ENDING_FLAG_BG_KEEP           0x800
#define ENDING_FLAG_SHOW_LABEL        0x1000
#define ENDING_FLAG_CLEAR_LABELS      0x2000
#define ENDING_FLAG_FADE_EXIT_SEQ     0x2008
#define ENDING_FLAG_FADE_SHOW_NEXT    0x3000
#define ENDING_FMV_ID_SCENARIO_B      0xE
#define ENDING_BGM_PAIR_RESULTS       0x26FF
#define ENDING_BGM_PAIR_STOP          0xFFFF
#define ENDING_BGM_PAIR_UNLOCK        0xFF33
#define ENDING_BGM_PAIR_EXTRA         0x30FF
#define ENDING_BGM_VOL_FULL           100
#define ENDING_BGM_CMD_PLAY_MAIN      0x01000000
#define ENDING_BGM_CMD_PLAY_SUB1      0x11000000
#define ENDING_BGM_CMD_PLAY_SUB2      0x21000000
#define ENDING_LABEL_MASK_RESULTS     0x0003E000
#define ENDING_LABEL_MASK_WEAPON      0x01BC0000
#define ENDING_LABEL_MASK_HUNK        0x02000000
#define ENDING_LABEL_MASK_TOFU        0x04000000
#define ENDING_LABEL_MASK_EX_A        0x08000000
#define ENDING_LABEL_MASK_EX_B        0x10000000
#define ENDING_LABEL_MASK_EX_A_SUB    0x20000000
#define ENDING_LABEL_MASK_EX_A_ALL    0x28000000
#define ENDING_LABEL_MASK_EX_B_SUB    0x40000000
#define ENDING_LABEL_MASK_EX_B_ALL    0x50000000
#define ENDING_LABEL_FADE_STEP_INIT   0x10101000
#define ENDING_TPAGE_BASE             0x80
#define ENDING_TPAGE_TEX_BASE         0x88
#define ENDING_LABEL_ATTR_HIDDEN      0x20
#define ENDING_POLY_CODE_OPAQUE       0x2C
#define ENDING_POLY_CODE_TRANS        0x2E
#define ENDING_LABEL_COLOR_LIMIT      0x80807FFFU
#define ENDING_LABEL_COLOR_MAX        0x80808000U
#define ENDING_LABEL_FADE_BITS        0xC
#define ENDING_LABEL_COUNT            0x1FU
#define ENDING_FRAMES_PER_HOUR        216000
#define ENDING_FRAMES_PER_MIN         3600
#define ENDING_FRAMES_PER_SEC         60
#define ENDING_STAT_MAX_TWO_DIGIT     99
#define ENDING_GLYPH_DIGIT_0          0x17
#define ENDING_GLYPH_DIGIT_9          0x20
#define ENDING_GLYPH_COLON            0x24
#define ENDING_RANK_TIME_BASE_FRAMES  0x83D60
#define ENDING_RANK_TIME_STEP_FRAMES  0x34BC0
#define ENDING_RANK_SCORE_MAX         100
#define ENDING_RANK_SPECIAL_PENALTY   50
#define ENDING_UNLOCK_COLOR_BRIGHT    0x808080
#define ENDING_EXTRA_FLAG_EX_READY    0x12
#define ENDING_EXTRA_FLAG_HUNK        0x13
#define ENDING_EXTRA_FLAG_TOFU        0x14
#define ENDING_SAVE_FLAG_EX_SEEN      0x9C
#define ENDING_INV_SLOT_COUNT         11
#define ENDING_BOX_SLOT_COUNT         64
#define ENDING_LABEL_COUNT_S32        31
#define ENDING_STAT_DIGIT_COUNT       10
#define ENDING_DEC_RADIX              10
#define ENDING_RANK_TIME_STEPS_MAX    10
#define ENDING_RANK_TIME_PENALTY_STEP 10
#define ENDING_RANK_SAVES_ZERO_THRESH 20
#define ENDING_RANK_SPRAY_PENALTY_STEP 15
#define ENDING_PHASE_DELAY_SHORT      600
#define ENDING_PHASE_DELAY_LONG       1200
#define ENDING_CREDITS_START_DELAY    300
#define ENDING_RESULTS_SKIP_MIN_U     300U
#define ENDING_RESULTS_SHOW_TIME      480
#define ENDING_RESULTS_HOLD_END       1201
#define ENDING_RESULTS_HOLD_END_U     1201U
#define ENDING_WPN_SKIP_MIN_U         301U
#define ENDING_WPN_HOLD_END           901
#define ENDING_WPN_HOLD_END_U         901U
#define ENDING_CHAR_UNLOCK_SKIP_MIN_U 181U
#define ENDING_CHAR_UNLOCK_HOLD_END   341
#define ENDING_CHAR_UNLOCK_HOLD_END_U 341U
#define ENDING_UNLOCK_LABEL_DELAY     40
#define ENDING_EX_LABEL_B_TIME        240
#define ENDING_EX_LABEL_B_SUB_TIME    260
#define ENDING_EX_UNLOCK_HOLD_END_U   441U
#define ENDING_EX_EXIT_DELAY          30
#define ENDING_EXTRA_LABEL1_TIME      180
#define ENDING_EXTRA_LABEL1_SUB_TIME  200
#define ENDING_EXTRA_LABEL1_FADE_TIME 500
#define ENDING_EXTRA_LABEL2_TIME      640
#define ENDING_EXTRA_LABEL2_SUB_TIME  660
#define ENDING_EXTRA_LABEL2_FADE_TIME 1060
#define ENDING_EXTRA_EXIT_TIME        1200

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
    F5_PTR_CELL(void) room_data;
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

typedef void (*k_ending_state_tbl_PcFn)(void);
extern F5_FPTR_CELL(k_ending_state_tbl_PcFn) k_ending_state_tbl[];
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
extern F5_PTR_CELL(u16) g_bgm_room_track_pair_ptr;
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

extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern void main_queue_video_mode(s32);
extern void gfx_cam_set_projection(s32);
extern void *prim_load_rom_tex(void *, ImgInfo *, u16, s32);
extern void pad_ctrl_set_repeat_config(s32, s32);
extern void bgm_ctrl_load_room_se_bank(void);
extern void sndmgr_fade_out_bgm(s32, s32);
extern void main_reset_global_game_state(void);
extern void mode_ovl_load_and_chain(s32);
extern void fade_start_channel(s32, s32, s32, s32);
extern u32 fade_is_channel_done(s32);
extern s32 mode_ovl_load_and_spawn(s32, s32);
extern s32 sndmgr_load_main_bgm(void);
extern s32 sndmgr_load_sub_bgm(void);
extern void sndmgr_exec_bgm_cmd(u32);
extern s32 sram_read_header_word(void *);
extern void sram_write_header_word(void *, s32);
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
extern void *prim_draw_poly_ft4_quad(void *, void *, u8);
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
        F5_FPTR_GET(k_ending_state_tbl[g_ending_main_state], k_ending_state_tbl_PcFn)();
        ending_draw_result_labels();
        task_sleep(1);
    } while (1);
}

void ending_init(void) {

    s32 pad[4];
    s32 sz;

    main_queue_video_mode(0);
    sndmgr_fade_out_bgm(ENDING_BGM_FADE_RATE, ENDING_BGM_FADE_VOL);
    g_pad_rumble_stop_req = 1;
    ((EndingInitGameState *)g_game_state)->scenario_flags &= ~ENDING_SCEN_FLAG_CLR_10;
    fade_set_bg_clear_mode(2, 1);
    g_screen_fade_ctrl[ENDING_FADE_CTRL_IDX_F] = 0;
    pad_ctrl_set_repeat_config(ENDING_PAD_REPEAT_MASK, ENDING_PAD_REPEAT_CFG);
    gfx_cam_set_projection(ENDING_CAM_PROJECTION);
    g_screen_fade_ctrl[ENDING_FADE_CTRL_IDX_E] = 0;
    g_ending_backdrop_loaded_flag = 0;
    ((EndingInitGameState *)g_game_state)->scratch_buf = (g_arena_room_scratch_buf + ENDING_SCRATCH_BASE_ALIGN) & ~7;
    ((EndingInitGameState *)g_game_state)->scratch_buf = ((s32)F5_PTR_ADDR(prim_load_rom_tex(F5_PTR(void, ((EndingInitGameState *)g_game_state)->scratch_buf), &g_ending_tex_info_0, ENDING_TEX_ROM_ID_0, 1)) + 7) & ~7;
    ((EndingInitGameState *)g_game_state)->scratch_buf = ((s32)F5_PTR_ADDR(prim_load_rom_tex(F5_PTR(void, ((EndingInitGameState *)g_game_state)->scratch_buf), &g_ending_tex_info_1, ENDING_TEX_ROM_ID_1, 1)) + 7) & ~7;
    ((EndingInitGameState *)g_game_state)->scratch_buf = ((s32)F5_PTR_ADDR(prim_load_rom_tex(F5_PTR(void, ((EndingInitGameState *)g_game_state)->scratch_buf), &g_ending_tex_info_2, ENDING_TEX_ROM_ID_2, 1)) + 7) & ~7;
    ((EndingInitGameState *)g_game_state)->scratch_buf = ((s32)F5_PTR_ADDR(prim_load_rom_tex(F5_PTR(void, ((EndingInitGameState *)g_game_state)->scratch_buf), &g_ending_tex_info_3, ENDING_TEX_ROM_ID_3, 1)) + 7) & ~7;
    {
        s32 p = g_ending_tex_info_0.tlut_addr;
        ((EndingInitGameState *)g_game_state)->scratch_buf = (((EndingInitGameState *)g_game_state)->scratch_buf + 7) & ~7;
        ((EndingInitGameState *)g_game_state)->bgm_vol_b = ENDING_BGM_VOL_B_INIT;
        ((EndingInitGameState *)g_game_state)->bgm_vol_a = 8;
        g_ending_tex_info_3.tlut_addr = p;
        g_ending_tex_info_2.tlut_addr = p;
        g_ending_tex_info_1.tlut_addr = p;
    }
    sz = rom_archive_load_entry(ENDING_SND_BANK_ROM_ID, F5_PTR(void, ((EndingInitGameState *)g_game_state)->scratch_buf), 1, g_ending_room_snd_load_ctx);
    g_ending_room_obj.room_flags = 0;
    F5_PTR_SET(((EndingInitGameState *)g_game_state)->room_data, void, &g_ending_room_obj);
    {
        s32 cur = ((EndingInitGameState *)g_game_state)->scratch_buf;
        g_ending_room_obj.snd_bank_addr = cur;
        cur += sz;
        ((EndingInitGameState *)g_game_state)->scratch_buf = cur;
        bgm_ctrl_load_room_se_bank();
    }
    g_ending_main_state = 1;
    if (((EndingInitGameState *)g_game_state)->scenario_flags & ENDING_SCEN_FLAG_EXTRA_MODE) {
        g_ending_seq_phase = ENDING_SEQ_EXTRA_START;
    } else {
        g_ending_seq_phase = ENDING_SEQ_START_BGM;
    }
    g_ending_phase_timer = 0;
    g_ending_unlock_flags = ENDING_FLAG_CLEAR_LABELS;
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

    wait_frames = ENDING_FRAMES_PER_SEC;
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

    if (g_ending_unlock_flags & 1) {
        if (fade_is_channel_done(0) != 0) {
            g_ending_main_state = 1;
            g_ending_unlock_flags ^= 1;
        }
    } else {
        fade_start_channel(ENDING_FADE_CHAN_MODE, ENDING_FADE_RATE_IN, 7, 1);
        g_ending_main_state = 0;
        flags = g_ending_unlock_flags | 1;
        g_ending_unlock_flags = flags;
        if (flags & ENDING_FLAG_BG_KEEP) {
            fade_set_bg_clear_mode(0, 0);
            g_ending_unlock_flags ^= ENDING_FLAG_BG_KEEP;
        } else {
            fade_set_bg_clear_mode(2, 1);
        }
        if (g_ending_unlock_flags & ENDING_FLAG_SHOW_LABEL) {
            ending_set_label_flags((s32)g_ending_fade_label_idx, 1, 0);
            g_ending_fade_label_idx = 0;
            g_ending_unlock_flags = (u16)(g_ending_unlock_flags ^ ENDING_FLAG_SHOW_LABEL);
        }
    }
}

void ending_state_fade_out(void) {

    u16 flags;
    u16 next_flags;
    u16 cur_flags;

    flags = g_ending_unlock_flags;
    if (flags & 2) {
        if ((g_fade_channels < 0) || (g_fade_channels == S16_MAX_VAL)) {
            next_flags = flags ^ 2;
            g_ending_unlock_flags = next_flags;
            if (next_flags & 4) {
                g_ending_unlock_flags = flags ^ 6;
                g_ending_main_state = 3;
            } else if (next_flags & 8) {
                g_ending_unlock_flags = flags ^ ENDING_FLAG_FADE_TO_SEQ_XOR;
                g_ending_main_state = 1;
            } else {
                g_ending_main_state = 0;
            }
            cur_flags = g_ending_unlock_flags;
            if (cur_flags & ENDING_FLAG_CLEAR_LABELS) {
                g_ending_unlock_flags = (u16)(cur_flags ^ ENDING_FLAG_CLEAR_LABELS);
                ending_set_label_flags(-1, 0, 1);
            }
            fade_set_bg_clear_mode(2, 1);
        }
    } else {
        fade_start_channel(ENDING_FADE_CHAN_MODE, ENDING_FADE_RATE_OUT, 7, 1);
        g_ending_main_state = 2;
        g_ending_unlock_flags |= 2;
    }
}

void ending_state_sequence(void) {

    s16 phase_delays[2] = { ENDING_PHASE_DELAY_SHORT, ENDING_PHASE_DELAY_LONG };
    u16 bgm_track_pair;

    switch (g_ending_seq_phase) {
    case ENDING_SEQ_START_BGM:
        if (g_snd_bgm_fade_state == 0) {
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_SCENARIO_B) {
                fmvplay_start_movie(ENDING_FMV_ID_SCENARIO_B);
            }
            bgm_track_pair = ENDING_BGM_PAIR_RESULTS;
            F5_PTR_SET(g_bgm_room_track_pair_ptr, u16, &bgm_track_pair);
            g_snd_bgm_slot_states[0].play_state = 0;
            g_snd_bgm_slot_states[0].vol_cur = ENDING_BGM_VOL_FULL;
            g_snd_bgm_slot_states[0].vol_target = ENDING_BGM_VOL_FULL;
            sndmgr_load_main_bgm();
            sndmgr_exec_bgm_cmd(ENDING_BGM_CMD_PLAY_MAIN);
            g_ending_seq_phase = 1;
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_START_CREDITS:
        if (g_ending_phase_timer == ENDING_CREDITS_START_DELAY) {
            ending_run_credits_scroll();
            g_ending_seq_phase = 3;
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_CREDITS_IDLE:
        break;
    case ENDING_SEQ_WAIT_CREDITS:
        if (!(((EndingSeqGameState *)g_game_state)->s18000.game_flags & ENDING_GAME_FLAG_CREDITS_BUSY)) {
            if (!(((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_SCENARIO_B)) {
                g_ending_unlock_flags |= ENDING_FLAG_BG_KEEP;
                sndmgr_fade_out_bgm(ENDING_BGM_FADE_RATE, ENDING_BGM_FADE_VOL);
            }
            g_ending_seq_phase = 4;
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_SHOW_RESULTS:
        if (g_snd_bgm_fade_state == 0) {
            if (!(((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_SCENARIO_B)) {
                bgm_track_pair = ENDING_BGM_PAIR_STOP;
                F5_PTR_SET(g_bgm_room_track_pair_ptr, u16, &bgm_track_pair);
                g_snd_bgm_slot_states[0].play_state = 0;
                g_snd_bgm_slot_states[0].vol_cur = ENDING_BGM_VOL_FULL;
                g_snd_bgm_slot_states[0].vol_target = ENDING_BGM_VOL_FULL;
                sndmgr_load_main_bgm();
            }
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_CLAIRE) {
                ending_load_backdrop(1);
            } else {
                ending_load_backdrop(0);
            }
            ending_set_fade_level(0, 0, 1, 0);
            g_ending_unlock_flags |= ENDING_FLAG_BG_KEEP;
            ending_state_fade_in();
            bgm_track_pair = ENDING_BGM_PAIR_RESULTS;
            F5_PTR_SET(g_bgm_room_track_pair_ptr, u16, &bgm_track_pair);
            g_snd_bgm_slot_states[0].play_state = 0;
            g_snd_bgm_slot_states[0].vol_cur = ENDING_BGM_VOL_FULL;
            g_snd_bgm_slot_states[0].vol_target = ENDING_BGM_VOL_FULL;
            sndmgr_load_main_bgm();
            sndmgr_exec_bgm_cmd(ENDING_BGM_CMD_PLAY_MAIN);
            g_ending_seq_phase = 5;
            g_ending_phase_timer = 0;
            g_ending_seq_substep = 0;
        }
        break;
    case ENDING_SEQ_RESULTS_HOLD:
        if (((EndingSeqGameState *)g_game_state)->s18000.pad_repeat & ENDING_PAD_SKIP_MASK) {
            if (g_ending_phase_timer < ENDING_RESULTS_SKIP_MIN_U) {
                if (g_ending_seq_substep == 0) {
                    g_ending_phase_timer = ENDING_RESULTS_SHOW_TIME;
                }
            } else {
                if (g_ending_seq_substep == 0) {
                    g_ending_phase_timer = ENDING_RESULTS_SHOW_TIME;
                }
                if (g_ending_seq_substep == 1) {
                    g_ending_phase_timer = ENDING_RESULTS_HOLD_END;
                }
            }
        }
        if (g_ending_phase_timer == ENDING_RESULTS_SHOW_TIME && g_ending_seq_substep == 0) {
            g_ending_label_entries[g_ending_clear_rank + 4].flags = 5;
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_SCENARIO_B) {
                if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_CLAIRE) {
                    g_ending_label_entries[12].flags = 5;
                } else {
                    g_ending_label_entries[11].flags = 5;
                }
            } else {
                if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_CLAIRE) {
                    g_ending_label_entries[10].flags = 5;
                } else {
                    g_ending_label_entries[9].flags = 5;
                }
            }
            ending_set_label_flags(ENDING_LABEL_MASK_RESULTS, 5, 0);
            g_ending_label_fade_step = ENDING_LABEL_FADE_STEP_INIT;
            g_ending_seq_substep = 1;
            g_ending_phase_timer = 0;
        }
        if (g_ending_phase_timer >= ENDING_RESULTS_HOLD_END_U) {
            if (g_ending_unlock_flags & ENDING_FLAG_NEW_WEAPON) {
                g_ending_unlock_flags |= ENDING_FLAG_FADE_SHOW_NEXT;
                g_ending_fade_label_idx = ENDING_LABEL_MASK_WEAPON;
                g_ending_seq_phase = 6;
            } else {
                sndmgr_fade_out_bgm(ENDING_BGM_FADE_RATE, ENDING_BGM_FADE_VOL);
                g_ending_seq_phase = 7;
                g_ending_unlock_flags |= ENDING_FLAG_FADE_EXIT_SEQ;
            }
            ending_state_fade_out();
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_WEAPON_UNLOCK:
        if (g_ending_phase_timer >= ENDING_WPN_SKIP_MIN_U && (((EndingSeqGameState *)g_game_state)->s18000.pad_repeat & ENDING_PAD_SKIP_MASK)) {
            g_ending_phase_timer = ENDING_WPN_HOLD_END;
        }
        if (g_ending_phase_timer >= ENDING_WPN_HOLD_END_U) {
            sndmgr_fade_out_bgm(ENDING_BGM_FADE_RATE, ENDING_BGM_FADE_VOL);
            g_ending_unlock_flags |= ENDING_FLAG_FADE_EXIT_SEQ;
            ending_state_fade_out();
            g_ending_seq_phase = 7;
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_SAVE_CLEAR_DATA:
        if (g_snd_bgm_fade_state == 0) {
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_SCENARIO_B) {
                s32 id = g_gfx_bg_zbuf_scratch_addr;
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags &= ~ENDING_SCEN_FLAG_SCENARIO_B;
                sram_write_header_word(F5_PTR(void, g_gfx_bg_zbuf_scratch_addr), sram_read_header_word(F5_PTR(void, id)) | 1);
            } else {
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags |= ENDING_SCEN_FLAG_SCENARIO_B;
            }
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_CLAIRE) {
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags &= ~ENDING_SCEN_FLAG_CLAIRE;
            } else {
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags |= ENDING_SCEN_FLAG_CLAIRE;
            }
            ending_prep_next_scenario_save();
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags &= ~ENDING_GAME_FLAG_SAVE_LOCK;
            mode_ovl_load_and_spawn(1, 2);
            task_sleep(1);
            {
                u32 f = ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags;
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags = (f & ENDING_SCEN_FLAG_SCENARIO_B) ? (f & ~ENDING_SCEN_FLAG_SCENARIO_B) : (f | ENDING_SCEN_FLAG_SCENARIO_B);
            }
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_CLAIRE) {
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags &= ~ENDING_SCEN_FLAG_CLAIRE;
            } else {
                ((EndingSeqGameState *)g_game_state)->s18000.scenario_flags |= ENDING_SCEN_FLAG_CLAIRE;
            }
            if (((EndingSeqGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_SCENARIO_B) {
                bgm_track_pair = ENDING_BGM_PAIR_STOP;
                F5_PTR_SET(g_bgm_room_track_pair_ptr, u16, &bgm_track_pair);
                g_snd_bgm_slot_states[0].play_state = 0;
                g_snd_bgm_slot_states[0].vol_cur = ENDING_BGM_VOL_FULL;
                g_snd_bgm_slot_states[0].vol_target = ENDING_BGM_VOL_FULL;
                sndmgr_load_main_bgm();
                bgm_track_pair = ENDING_BGM_PAIR_UNLOCK;
                F5_PTR_SET(g_bgm_room_track_pair_ptr, u16, &bgm_track_pair);
                g_snd_bgm_slot_states[1].play_state = 0;
                g_snd_bgm_slot_states[1].vol_cur = ENDING_BGM_VOL_FULL;
                g_snd_bgm_slot_states[1].vol_target = ENDING_BGM_VOL_FULL;
                g_snd_bgm_slot_states[2].play_state = 0;
                g_snd_bgm_slot_states[2].vol_cur = ENDING_BGM_VOL_FULL;
                g_snd_bgm_slot_states[2].vol_target = ENDING_BGM_VOL_FULL;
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
        if (g_ending_unlock_flags & ENDING_FLAG_UNLOCK_HUNK) {
            ending_load_backdrop(2);
            ending_set_fade_level(0, 0, 1, 0);
            g_ending_unlock_flags |= ENDING_FLAG_BG_KEEP;
            ending_state_fade_in();
            sndmgr_exec_bgm_cmd(ENDING_BGM_CMD_PLAY_SUB1);
            g_ending_seq_phase = 9;
        } else {
            g_ending_seq_phase = ENDING_SEQ_CHECK_TOFU_UNLOCK;
        }
        g_ending_phase_timer = 0;
        g_ending_seq_substep = 1;
        break;
    case ENDING_SEQ_HUNK_UNLOCK_HOLD:
        if ((((EndingSeqGameState *)g_game_state)->s18000.pad_repeat & ENDING_PAD_SKIP_MASK) && g_ending_phase_timer >= ENDING_CHAR_UNLOCK_SKIP_MIN_U && g_ending_seq_substep == 1) {
            g_ending_phase_timer = ENDING_CHAR_UNLOCK_HOLD_END;
        }
        if (g_ending_phase_timer == ENDING_UNLOCK_LABEL_DELAY && g_ending_seq_substep == 0) {
            ending_set_label_flags(ENDING_LABEL_MASK_HUNK, 1, 0);
            g_ending_seq_substep = 1;
        }
        if (g_ending_phase_timer >= ENDING_CHAR_UNLOCK_HOLD_END_U) {
            ending_set_label_flags(ENDING_LABEL_MASK_HUNK, 0, 0);
            g_ending_unlock_flags |= ENDING_FLAG_FADE_EXIT_SEQ;
            ending_state_fade_out();
            g_ending_seq_phase = ENDING_SEQ_HUNK_UNLOCK_SAVE;
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_HUNK_UNLOCK_SAVE:
        if (g_ending_phase_timer == ENDING_FRAMES_PER_SEC) {
            *(Copy1260 *)g_save_slot_summary_buf = *(Copy1260 *)g_ending_clear_data_snapshot;
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags |= 8;
            ending_prep_next_scenario_save();
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags &= ~ENDING_GAME_FLAG_SAVE_LOCK;
            mode_ovl_load_and_spawn(1, 2);
            task_sleep(1);
            g_ending_seq_phase = ENDING_SEQ_CHECK_TOFU_UNLOCK;
            g_ending_phase_timer = 0;
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags &= ~8;
        }
        break;
    case ENDING_SEQ_CHECK_TOFU_UNLOCK:
        if (g_ending_unlock_flags & ENDING_FLAG_UNLOCK_TOFU) {
            ending_load_backdrop(4);
            ending_set_fade_level(0, 0, 1, 0);
            g_ending_unlock_flags |= ENDING_FLAG_BG_KEEP;
            ending_state_fade_in();
            sndmgr_exec_bgm_cmd(ENDING_BGM_CMD_PLAY_SUB1);
            g_ending_seq_phase = ENDING_SEQ_TOFU_UNLOCK_HOLD;
        } else {
            g_ending_seq_phase = ENDING_SEQ_CHECK_EX_UNLOCK;
        }
        g_ending_phase_timer = 0;
        g_ending_seq_substep = 1;
        break;
    case ENDING_SEQ_TOFU_UNLOCK_HOLD:
        if ((((EndingSeqGameState *)g_game_state)->s18000.pad_repeat & ENDING_PAD_SKIP_MASK) && g_ending_phase_timer >= ENDING_CHAR_UNLOCK_SKIP_MIN_U && g_ending_seq_substep == 1) {
            g_ending_phase_timer = ENDING_CHAR_UNLOCK_HOLD_END;
        }
        if (g_ending_phase_timer == ENDING_UNLOCK_LABEL_DELAY && g_ending_seq_substep == 0) {
            ending_set_label_flags(ENDING_LABEL_MASK_TOFU, 1, 0);
            g_ending_seq_substep = 1;
            g_ending_phase_timer = 0;
        }
        if (g_ending_phase_timer >= ENDING_CHAR_UNLOCK_HOLD_END_U) {
            ending_set_label_flags(ENDING_LABEL_MASK_TOFU, 0, 0);
            g_ending_unlock_flags |= ENDING_FLAG_FADE_EXIT_SEQ;
            ending_state_fade_out();
            g_ending_seq_phase = ENDING_SEQ_TOFU_UNLOCK_SAVE;
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_TOFU_UNLOCK_SAVE:
        if (g_ending_phase_timer == ENDING_FRAMES_PER_SEC) {
            *(Copy1260 *)g_save_slot_summary_buf = *(Copy1260 *)g_ending_clear_data_snapshot;
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags |= 9;
            ending_prep_next_scenario_save();
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags &= ~ENDING_GAME_FLAG_SAVE_LOCK;
            mode_ovl_load_and_spawn(1, 2);
            task_sleep(1);
            g_ending_seq_phase = ENDING_SEQ_CHECK_EX_UNLOCK;
            g_ending_phase_timer = 0;
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags &= ~8;
            ((EndingSeqGameState *)g_game_state)->s18000.game_flags &= ~1;
        }
        break;
    case ENDING_SEQ_CHECK_EX_UNLOCK:
        if (g_ending_unlock_flags & ENDING_FLAG_UNLOCK_EX) {
            ending_load_backdrop(3);
            ending_set_fade_level(0, 0, 1, 0);
            g_ending_unlock_flags |= ENDING_FLAG_BG_KEEP;
            ending_state_fade_in();
            sndmgr_exec_bgm_cmd(ENDING_BGM_CMD_PLAY_SUB2);
            g_ending_seq_phase = ENDING_SEQ_EX_UNLOCK_HOLD;
            g_ending_phase_timer = 0;
            g_ending_seq_substep = 1;
        } else {
            ending_exit_to_title();
        }
        break;
    case ENDING_SEQ_EX_UNLOCK_HOLD:
        if (g_ending_phase_timer == ENDING_UNLOCK_LABEL_DELAY && g_ending_seq_substep == 0) {
            ending_set_label_flags(ENDING_LABEL_MASK_EX_A, 5, 0);
        }
        if (g_ending_phase_timer == ENDING_FRAMES_PER_SEC) {
            ending_set_label_flags(ENDING_LABEL_MASK_EX_A_SUB, 1, 0);
        }
        if (g_ending_phase_timer == ENDING_EX_LABEL_B_TIME) {
            ending_set_label_flags(ENDING_LABEL_MASK_EX_A_ALL, 0, 0);
            ending_set_label_flags(ENDING_LABEL_MASK_EX_B, 5, 0);
        }
        if (g_ending_phase_timer == ENDING_EX_LABEL_B_SUB_TIME) {
            ending_set_label_flags(ENDING_LABEL_MASK_EX_B_SUB, 1, 0);
        }
        if (g_ending_phase_timer >= ENDING_EX_UNLOCK_HOLD_END_U) {
            ending_set_label_flags(ENDING_LABEL_MASK_EX_B_SUB, 0, 0);
            g_ending_unlock_flags |= ENDING_FLAG_FADE_EXIT_SEQ;
            ending_state_fade_out();
            g_ending_seq_phase = ENDING_SEQ_EX_UNLOCK_EXIT;
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_EX_UNLOCK_EXIT:
        if (g_ending_phase_timer == ENDING_EX_EXIT_DELAY) {
            ending_set_label_flags(ENDING_LABEL_MASK_EX_B_ALL, 0, 0);
            ending_exit_to_title();
        }
        break;
    case ENDING_SEQ_EXTRA_START:
        if (g_snd_bgm_fade_state == 0) {
            bgm_track_pair = ENDING_BGM_PAIR_EXTRA;
            F5_PTR_SET(g_bgm_room_track_pair_ptr, u16, &bgm_track_pair);
            g_snd_bgm_slot_states[0].play_state = 0;
            g_snd_bgm_slot_states[0].vol_cur = ENDING_BGM_VOL_FULL;
            g_snd_bgm_slot_states[0].vol_target = ENDING_BGM_VOL_FULL;
            sndmgr_load_main_bgm();
            sndmgr_exec_bgm_cmd(ENDING_BGM_CMD_PLAY_MAIN);
            ending_state_fade_in();
            g_ending_label_fade_step = ENDING_LABEL_FADE_STEP_INIT;
            g_ending_seq_phase = ENDING_SEQ_EXTRA_HOLD;
            g_ending_phase_timer = 0;
        }
        break;
    case ENDING_SEQ_EXTRA_HOLD:
        if (g_ending_phase_timer == ENDING_EXTRA_LABEL1_TIME) {
            ending_set_label_flags(1, 5, 0);
        }
        if (g_ending_phase_timer == ENDING_EXTRA_LABEL1_SUB_TIME) {
            ending_set_label_flags(4, 1, 0);
        }
        if (g_ending_phase_timer == ENDING_EXTRA_LABEL1_FADE_TIME) {
            ending_set_label_flags(4, 0, 0);
            g_ending_unlock_flags |= ENDING_FLAG_FADE_EXIT_SEQ;
            ending_state_fade_out();
        }
        if (g_ending_phase_timer == ENDING_EXTRA_LABEL2_TIME) {
            ending_set_label_flags(2, 5, 0);
        }
        if (g_ending_phase_timer == ENDING_EXTRA_LABEL2_SUB_TIME) {
            ending_set_label_flags(8, 1, 0);
        }
        if (g_ending_phase_timer == ENDING_EXTRA_LABEL2_FADE_TIME) {
            ending_set_label_flags(8, 0, 0);
            g_ending_unlock_flags |= ENDING_FLAG_FADE_EXIT_SEQ;
            ending_state_fade_out();
            sndmgr_fade_out_bgm(ENDING_BGM_FADE_RATE, ENDING_BGM_FADE_VOL);
        }
        if (g_ending_phase_timer == ENDING_EXTRA_EXIT_TIME) {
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
    u16 tp_base = ENDING_TPAGE_BASE;
    GlyphA *g;

    p->pad1A = 0;
    sp = (EndingLabelEntry *)g_ending_label_entries;
    i = ENDING_LABEL_COUNT_S32;
    do {
        i--;
        if (sp->attr & ENDING_LABEL_ATTR_HIDDEN) {
            sp->flags = 0;
        }
        if (sp->flags & 1) {
            txt = k_ending_result_strings;
            for (k = 0; sp->str_idx != k; txt++) {
                if (*txt == INVALID_IDX_U8) {
                    k++;
                }
            }
            col = ENDING_POLY_CODE_OPAQUE;
            if (sp->flags & 8) {
                col = ENDING_POLY_CODE_TRANS;
                sp->color_rgb -= g_ending_label_fade_step;
                if (sp->color_rgb > ENDING_LABEL_COLOR_LIMIT) {
                    sp->flags = 0;
                    sp->color_rgb = 0;
                }
            }
            if (sp->flags & 4) {
                col = ENDING_POLY_CODE_TRANS;
                sp->color_rgb += g_ending_label_fade_step;
                if (sp->color_rgb > ENDING_LABEL_COLOR_LIMIT) {
                    sp->flags &= ~4;
                    sp->color_rgb = ENDING_LABEL_COLOR_MAX;
                    col = ENDING_POLY_CODE_OPAQUE;
                }
            }
            col += sp->color_rgb;
            x = sp->pos_x;
            y = sp->pos_y;
            while (*txt != INVALID_IDX_U8) {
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
                p->tex = k_ending_tex_info_ptrs[(p->tpage - ENDING_TPAGE_TEX_BASE) >> 1];
                p->color.c.code = 4;
                ((Ovl07Disp *)g_game_state_hi)->dl_ptr = (s32)F5_PTR_ADDR(prim_draw_poly_ft4_quad(F5_PTR(void, ((Ovl07Disp *)g_game_state_hi)->dl_ptr), p, 0));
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

    if (((EndingRankLabelState *)g_ending_label_entries)->rank_flags & ENDING_LABEL_FADE_BITS) {
        color |= ENDING_POLY_CODE_TRANS;
    } else {
        color |= ENDING_POLY_CODE_OPAQUE;
    }

    i = ENDING_STAT_DIGIT_COUNT;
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
        p->tpage = e->tpage + ENDING_TPAGE_BASE;
        p->x2 = x_arr.v[i];
        p->y2 = y1;
        p->u2 = e->u;
        p->u3 = u1;
        p->v2 = v1;
        p->x3 = x1;
        p->y3 = y1;
        p->v3 = v1;
        p->tex = k_ending_tex_info_ptrs[(p->tpage - ENDING_TPAGE_TEX_BASE) >> 1];
        p->color.c.code = 4;
        ((OtStruct *)g_game_state_hi)->dl_ptr = (s32)F5_PTR_ADDR(prim_draw_poly_ft4_quad(F5_PTR(void, ((OtStruct *)g_game_state_hi)->dl_ptr), p, 0));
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
        if (entry->attr & ENDING_LABEL_ATTR_HIDDEN) {
            entry->flags = 0;
        }
        idx += 1;
        entry++;
    } while (idx < ENDING_LABEL_COUNT);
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
    g_ending_clear_hours = elapsed / ENDING_FRAMES_PER_HOUR;
    if (g_ending_clear_hours != 0) {
        if (g_ending_clear_hours >= ENDING_STAT_MAX_TWO_DIGIT) {
            g_ending_stat_digit_glyphs[0] = ENDING_GLYPH_DIGIT_9;
            g_ending_stat_digit_glyphs[1] = ENDING_GLYPH_DIGIT_9;
        } else {
            g_ending_stat_digit_glyphs[0] = (g_ending_clear_hours / ENDING_DEC_RADIX) + ENDING_GLYPH_DIGIT_0;
            g_ending_stat_digit_glyphs[1] = (g_ending_clear_hours % ENDING_DEC_RADIX) + ENDING_GLYPH_DIGIT_0;
        }
    } else {
        g_ending_stat_digit_glyphs[0] = ENDING_GLYPH_DIGIT_0;
        g_ending_stat_digit_glyphs[1] = ENDING_GLYPH_DIGIT_0;
    }
    g_ending_stat_digit_glyphs[2] = ENDING_GLYPH_COLON;
    g_ending_stat_digit_glyphs[5] = ENDING_GLYPH_COLON;
    limit = elapsed % ENDING_FRAMES_PER_HOUR;
    g_ending_clear_minutes = limit / ENDING_FRAMES_PER_MIN;
    limit = elapsed % ENDING_FRAMES_PER_MIN;
    g_ending_clear_seconds = limit / ENDING_FRAMES_PER_SEC;
    g_ending_stat_digit_glyphs[3] = (g_ending_clear_minutes / ENDING_DEC_RADIX) + ENDING_GLYPH_DIGIT_0;
    g_ending_stat_digit_glyphs[4] = (g_ending_clear_minutes % ENDING_DEC_RADIX) + ENDING_GLYPH_DIGIT_0;
    g_ending_stat_digit_glyphs[6] = (g_ending_clear_seconds / ENDING_DEC_RADIX) + ENDING_GLYPH_DIGIT_0;
    g_ending_stat_digit_glyphs[7] = (g_ending_clear_seconds % ENDING_DEC_RADIX) + ENDING_GLYPH_DIGIT_0;
    g_ending_clear_saves = g_ending_snapshot_save_count;
    if (g_ending_clear_saves >= ENDING_STAT_MAX_TWO_DIGIT) {
        g_ending_stat_digit_glyphs[8] = ENDING_GLYPH_DIGIT_9;
        g_ending_stat_digit_glyphs[9] = ENDING_GLYPH_DIGIT_9;
    } else {
        g_ending_stat_digit_glyphs[8] = (g_ending_clear_saves / ENDING_DEC_RADIX) + ENDING_GLYPH_DIGIT_0;
        g_ending_stat_digit_glyphs[9] = (g_ending_clear_saves % ENDING_DEC_RADIX) + ENDING_GLYPH_DIGIT_0;
    }

    limit = ENDING_RANK_TIME_BASE_FRAMES;
    i = 0;
    while (elapsed > limit) {
        i++;
        limit += ENDING_RANK_TIME_STEP_FRAMES;
        if (i >= ENDING_RANK_TIME_STEPS_MAX) {
            i = ENDING_RANK_TIME_STEPS_MAX;
            break;
        }
    }
    g_ending_score_time = ENDING_RANK_SCORE_MAX - i * ENDING_RANK_TIME_PENALTY_STEP;

    if (((Ovl07Stat *)g_ending_clear_data_snapshot)->save_count >= ENDING_RANK_SAVES_ZERO_THRESH) {
        g_ending_score_saves = 0;
    } else {
        g_ending_score_saves = ENDING_RANK_SCORE_MAX - ((Ovl07Stat *)g_ending_clear_data_snapshot)->save_count * 5;
    }

    if (((Ovl07Stat *)g_ending_clear_data_snapshot)->spray_count >= 6) {
        g_ending_score_sprays = 0;
    } else {
        g_ending_score_sprays = ENDING_RANK_SCORE_MAX - ((Ovl07Stat *)g_ending_clear_data_snapshot)->spray_count * ENDING_RANK_SPRAY_PENALTY_STEP;
    }

    g_ending_clear_rank = g_ending_score_time + g_ending_score_saves + g_ending_score_sprays;
    if (((EndingRankGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_SPECIAL_WPN) {
        if (g_ending_clear_rank >= ENDING_RANK_SPECIAL_PENALTY) {
            g_ending_clear_rank -= ENDING_RANK_SPECIAL_PENALTY;
        } else {
            g_ending_clear_rank = 0;
        }
    }

    i = 0;
    while (g_ending_clear_rank < tbl.a[i]) {
        i++;
    }
    g_ending_clear_rank = i;

    if (!(((EndingRankGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_NO_UNLOCK)) {
        if (g_ending_score_time == ENDING_RANK_SCORE_MAX && g_ending_clear_rank < 2) {
            if (ending_find_unlocked_weapon(WPN_ROCKET_LAUNCHER) == 0) {
                g_ending_unlock_rocket_color = ENDING_UNLOCK_COLOR_BRIGHT;
                g_ending_unlock_flags |= ENDING_FLAG_NEW_ROCKET;
            } else {
                g_ending_unlock_rocket_color = 0;
                g_ending_unlock_flags |= ENDING_FLAG_UNLOCK_ROCKET;
            }
        } else if (ending_find_unlocked_weapon(WPN_ROCKET_LAUNCHER) != 0) {
            g_ending_unlock_rocket_color = 0;
            g_ending_unlock_flags |= ENDING_FLAG_UNLOCK_ROCKET;
        }

        if (((EndingRankGameState *)g_game_state)->s18000.scenario_flags & ENDING_SCEN_FLAG_SCENARIO_B) {
            if (g_ending_score_sprays == ENDING_RANK_SCORE_MAX && g_ending_clear_rank < 2) {
                if (ending_find_unlocked_weapon(WPN_SMG) == 0) {
                    g_ending_unlock_smg_color = ENDING_UNLOCK_COLOR_BRIGHT;
                    g_ending_unlock_flags |= ENDING_FLAG_NEW_SMG;
                } else {
                    g_ending_unlock_smg_color = 0;
                    g_ending_unlock_flags |= ENDING_FLAG_UNLOCK_SMG;
                }
            } else if (ending_find_unlocked_weapon(WPN_SMG) != 0) {
                g_ending_unlock_smg_color = 0;
                g_ending_unlock_flags |= ENDING_FLAG_UNLOCK_SMG;
            }

            if (g_ending_score_saves == ENDING_RANK_SCORE_MAX && g_ending_clear_rank < 2) {
                if (ending_find_unlocked_weapon(WPN_GATLING_GUN) == 0) {
                    g_ending_unlock_gatling_color = ENDING_UNLOCK_COLOR_BRIGHT;
                    g_ending_unlock_flags |= ENDING_FLAG_NEW_GATLING;
                } else {
                    g_ending_unlock_gatling_color = 0;
                    g_ending_unlock_flags |= ENDING_FLAG_UNLOCK_GATLING;
                }
            } else if (ending_find_unlocked_weapon(WPN_GATLING_GUN) != 0) {
                g_ending_unlock_gatling_color = 0;
                g_ending_unlock_flags |= ENDING_FLAG_UNLOCK_GATLING;
            }

            if (bitflag_test(&g_ending_next_scenario_save.extra_flags, ENDING_EXTRA_FLAG_HUNK) != 0) {
                if (bitflag_test(&g_ending_next_scenario_save.extra_flags, ENDING_EXTRA_FLAG_TOFU) == 0 && g_ending_next_scenario_save.extra_flags.clear_count >= 2) {
                    bitflag_set(&g_ending_next_scenario_save.extra_flags, ENDING_EXTRA_FLAG_TOFU);
                    g_ending_unlock_flags |= ENDING_FLAG_UNLOCK_TOFU;
                }
            } else if (g_ending_clear_rank == 0) {
                bitflag_set(&g_ending_next_scenario_save.extra_flags, ENDING_EXTRA_FLAG_HUNK);
                g_ending_unlock_flags |= ENDING_FLAG_UNLOCK_HUNK;
            }

            if (bitflag_test(&g_ending_next_scenario_save, ENDING_SAVE_FLAG_EX_SEEN) == 0 && bitflag_test(&g_ending_next_scenario_save.extra_flags, ENDING_EXTRA_FLAG_EX_READY) != 0) {
                g_ending_unlock_flags |= ENDING_FLAG_UNLOCK_EX;
            }
        } else {
            if (ending_find_unlocked_weapon(WPN_SMG) != 0) {
                g_ending_unlock_smg_color = 0;
                g_ending_unlock_flags |= ENDING_FLAG_UNLOCK_SMG;
            }
            if (ending_find_unlocked_weapon(WPN_GATLING_GUN) != 0) {
                g_ending_unlock_gatling_color = 0;
                g_ending_unlock_flags |= ENDING_FLAG_UNLOCK_GATLING;
            }
            if (bitflag_test(&g_ending_next_scenario_save, ENDING_SAVE_FLAG_EX_SEEN) == 0) {
                bitflag_set(&g_ending_next_scenario_save.extra_flags, ENDING_EXTRA_FLAG_EX_READY);
            }
        }
    }
}

s32 ending_find_unlocked_weapon(u8 item_id) {

    s32 i;
    u8 id;

    i = ENDING_INV_SLOT_COUNT;
    do {
        i--;
        id = ((Ovl07Dat *)g_ending_clear_data_snapshot)->inv[i].id;
        if (id == item_id && ((id != WPN_ROCKET_LAUNCHER && id != WPN_SMG) || ((Ovl07Dat *)g_ending_clear_data_snapshot)->inv[i].qty == BYTE_MASK)) {
            return ++i;
        }
    } while (i != 0);
    i = ENDING_BOX_SLOT_COUNT;
    do {
        i--;
        id = ((Ovl07Dat *)g_ending_clear_data_snapshot)->box[i].id;
        if (id == item_id && ((id != WPN_ROCKET_LAUNCHER && id != WPN_SMG) || ((Ovl07Dat *)g_ending_clear_data_snapshot)->box[i].qty == BYTE_MASK)) {
            return (++i) << 16;
        }
    } while (i != 0);
    return 0;
}
