/* menus/title/title_menus.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "common.h"
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

/* RE2 internal title/menu pad masks */
#define TITLE_PAD_START             0x0800
#define TITLE_PAD_UP                0x1000
#define TITLE_PAD_RIGHT             0x2000
#define TITLE_PAD_DOWN              0x4000
#define TITLE_PAD_LEFT              0x8000
#define TITLE_PAD_CONFIRM           0x1000
#define TITLE_PAD_CANCEL            0x2000
#define TITLE_PAD_SKIP_MASK         0x09FF

/* Title menu SFX IDs */
#define TITLE_SFX_START_EXTRA       0x04000000
#define TITLE_SFX_CURSOR_MOVE       0x04040000
#define TITLE_SFX_CANCEL            0x04050000
#define TITLE_SFX_CONFIRM           0x04060000

/* Title menu fade / pulse / layout / RNG constants */
#define TITLE_RGB_FULL              0x80
#define TITLE_RGB_NEUTRAL_PACKED    RE2_BE4(0x808080)
#define TITLE_FADE_STEP_RGB         0x10
#define TITLE_PULSE_MAX             0x30
#define TITLE_PULSE_UPPER_LIMIT     0x31
#define TITLE_SLIDE_DIST_STD        0x1B
#define TITLE_SLIDE_DIST_OPT        0x2F
#define TITLE_OPT_VIOLENCE_MASK     0x0C
#define TITLE_OPT_BLOOD_CLEAR_MASK  0xFC
#define TITLE_LCG_MULT              0x41C64E6D
#define TITLE_LCG_INC               0x3039
#define TITLE_LCG_MOD_INT           32767
#define TITLE_LCG_MOD_F64           32767.0
#define TITLE_LOGO_DROP_DENOM       484
#define TITLE_LOGO_DROP_RANGE       46
#define TITLE_LOGO_BASE_Y           76

/* Title system flags & fade / ROM asset IDs */
#define TITLE_SYS_FLG_BLOOD_SET     0x00000020
#define TITLE_SYS_FLG_EXTRA_WAIT    0x00000200
#define TITLE_SYS_FLG_LOAD_OVL      0x00000400
#define TITLE_SYS_FLG_EXTRA_ACTIVE  0x00020000
#define TITLE_SYS_FLG_EXTRA_CLR     0xFFFDFFFF
#define TITLE_SYS_FLG_OPTIONS       0x08000000
#define TITLE_SYS_FLG_OPTIONS_CLR   0xF7FFFFFF
#define SCREEN_FADE_CTRL_PAUSE_IDX  0xCB
#define TITLE_ROM_EXTRA_TEX_A       0x14CD
#define TITLE_ROM_EXTRA_TEX_B       0x14CE
#define TITLE_ROM_EXTRA_BG_A        0x14BC
#define TITLE_ROM_EXTRA_BG_B        0x14BB
#define TITLE_SE_BANK_DEFAULT       0x11
#define TITLE_SE_BANK_EXTRA_B       18
#define TITLE_SE_BANK_EXTRA_A       19
#define TITLE_FADE_CH_BG            0x100
#define TITLE_FADE_CH_MAIN          0x200
#define TITLE_FADE_CH_EXTRA         0x203
#define TITLE_FADE_RECT_EXTRA_MASK  0x7C00
#define TITLE_FADE_RECT_CLOSE_X     0x200
#define TITLE_FADE_RECT_CLOSE_Y     0x1085
#define TITLE_FADE_RATE_BG_OUT      0x800
#define TITLE_FADE_RATE_SLOW        0x80
#define TITLE_FADE_RATE_FAST        0x1800
#define TITLE_FADE_RATE_MODE_OUT    0x555
#define TITLE_FADE_RATE_MODE_IN     0x554
#define TITLE_CURTAIN_INIT_ALPHA    0x5A00
#define TITLE_CURTAIN_STEP_SLOW     0x100
#define TITLE_CURTAIN_STEP_FAST     0x1000
#define TITLE_CURTAIN_SLIDE_MAX     0x94
#define TITLE_CURTAIN_SLIDE_DIV     0x1000
#define TITLE_CURTAIN_LEFT_PAD      0x14
#define TITLE_CURTAIN_RIGHT_BASE    0x98
#define TITLE_CURTAIN_RIGHT_MAX     0xA8

/* Title sprite table indices, CLUTs, and work buffer offsets */
#define TITLE_SPRITE_COUNT          0x34
#define TITLE_SPRITE_CLUT_ALT_START 0x2C
#define TITLE_SPRITE_CLUT_SPEC_IDX  0x30
#define TITLE_SPRITE_EXTRA_START    0x31
#define TITLE_CLUT_DIM              0x100
#define TITLE_CLUT_SPECIAL          0x140
#define TITLE_EXTRA_OPT_X_SHIFT     0x10
#define TITLE_SPR_DIFF_PAIR_BASE    0x0D
#define TITLE_SPR_DIFF_EASY         0x1A
#define TITLE_SPR_DIFF_NORMAL       0x1C
#define TITLE_SPR_DIFF_EXIT         0x1E
#define TITLE_SPR_BLOOD_OPT         0x12
#define TITLE_SPR_BLOOD_EXIT        0x1E
#define TITLE_SPR_OPT_TOGGLE_STEREO 0x20
#define TITLE_SPR_OPT_TOGGLE_MONO   0x22
#define TITLE_SPR_OPT_TOGGLE_EXIT   0x24
#define TITLE_WORK_SPR_HDR_OFS      0x1C
#define TITLE_BANNER_WORK_OFS       0x6E0
#define TITLE_BANNER_ITEM_STRIDE    0x28
#define TITLE_BANNER_BG_DEPTH       0x200
#define TITLE_FLASH_POLY2_OFS       0x20
#define TITLE_SPR_CHAR_LEON         8
#define TITLE_SPR_CHAR_CLAIRE       14
#define TITLE_SPR_CHAR_EXIT         30
#define TITLE_SPR_RAND_OFF          22
#define TITLE_SPR_RAND_ON           24
#define TITLE_SPR_RAND_EXIT         30
#define TITLE_SPR_VIOLENCE_LVL0     10
#define TITLE_SPR_VIOLENCE_LVL1     12
#define TITLE_SPR_VIOLENCE_LVL2     16
#define TITLE_SPR_VIOLENCE_LVL3     20
#define TITLE_SPR_VIOLENCE_EXIT     30
#define TITLE_SPR_EXTRA_MENU_BASE   39

/* Unreachable-branch register-pressure hints matching GCC 2.8.1 allocation */
#define TITLE_REGALLOC_HINT_RAND_MENU(df_ptr, loop_i) { s32 t = (s32)(loop_i); t = (t ^ 1) + (s32)k_title_rand_menu_spr_offsets[0]; t = (t ^ 2) + (s32)k_title_rand_menu_spr_offsets[1]; t = (t ^ 3) + (s32)k_title_rand_menu_spr_offsets[2]; t = (t ^ 4) + (s32)k_title_rand_menu_spr_offsets[0]; t = (t ^ 5) + (s32)k_title_rand_menu_spr_offsets[1]; t = (t ^ 6) + (s32)k_title_rand_menu_spr_offsets[2]; t = (t ^ 7) + (s32)k_title_rand_menu_spr_offsets[0]; t = (t ^ 8) + (s32)k_title_rand_menu_spr_offsets[1]; t = (t ^ 9) + (s32)k_title_rand_menu_spr_offsets[2]; t = (t ^ 10) + (s32)k_title_rand_menu_spr_offsets[0]; t = (t ^ 11) + (s32)k_title_rand_menu_spr_offsets[1]; t = (t ^ 12) + (s32)k_title_rand_menu_spr_offsets[2]; t = (t ^ 13) + (s32)k_title_rand_menu_spr_offsets[0]; t = (t ^ 14) + (s32)k_title_rand_menu_spr_offsets[1]; t = (t ^ 15) + (s32)k_title_rand_menu_spr_offsets[2]; t = (t ^ 16) + (s32)k_title_rand_menu_spr_offsets[0]; t = (t ^ 17) + (s32)k_title_rand_menu_spr_offsets[1]; t = (t ^ 18) + (s32)k_title_rand_menu_spr_offsets[2]; t = (t ^ 19) + (s32)k_title_rand_menu_spr_offsets[0]; t = (t ^ 20) + (s32)k_title_rand_menu_spr_offsets[1]; (df_ptr)->ot_cur = t; }
#define TITLE_REGALLOC_HINT_OPT_TOGGLE(ot_ptr) { s32 t = (s32)((TitleMenuWork *)g_title_work)->fade_in_rgb; t = (t ^ 1) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 2) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 3) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 4) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 5) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 6) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 7) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 8) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 9) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 10) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 11) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 12) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 13) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 14) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; t = (t ^ 15) + (s32)((TitleMenuWork *)g_title_work)->pulse_val; (ot_ptr)->ot_cur = t; }

enum TitleSubmenuStep {
    TITLE_SUBMENU_INIT     = 0,
    TITLE_SUBMENU_FADE_IN  = 1,
    TITLE_SUBMENU_INPUT    = 2,
    TITLE_SUBMENU_FADE_OUT = 3
};

enum TitleExtraFadeStep {
    TITLE_EXTRA_FADE_BG      = 0,
    TITLE_EXTRA_FADE_BANNER  = 1,
    TITLE_EXTRA_FADE_CURTAIN = 2
};

enum TitleExtraSelectState {
    TITLE_EXTRA_SEL_WAIT_FADE_IN   = 0,
    TITLE_EXTRA_SEL_INPUT          = 1,
    TITLE_EXTRA_SEL_SLIDE_RIGHT    = 2,
    TITLE_EXTRA_SEL_SLIDE_LEFT     = 3,
    TITLE_EXTRA_SEL_START_FADE_OUT = 4,
    TITLE_EXTRA_SEL_WAIT_FADE_OUT  = 5,
    TITLE_EXTRA_SEL_WAIT_RETURN    = 6
};

enum TitleExtraExitMode {
    TITLE_EXTRA_EXIT_CANCEL       = 0,
    TITLE_EXTRA_EXIT_START_MODE_A = 1,
    TITLE_EXTRA_EXIT_START_MODE_B = 2
};

enum TitleCharMenuChoice {
    TITLE_CHAR_SEL_LEON   = 0,
    TITLE_CHAR_SEL_CLAIRE = 1
};

enum TitleRandMenuChoice {
    TITLE_RAND_SEL_OFF = 0,
    TITLE_RAND_SEL_ON  = 1
};

typedef union {
    u32 w;
    struct { RE2_BE_QUAD(u32 hi:28, u32 b3:1, u32 b21:2, u32 b0:1); } b;
} TitleSysFlagsBits;

typedef struct {
    u32 tag;
    u8 r;
    u8 g;
    u8 b;
    u8 code;
    s16 rect_x;
    s16 rect_y;
    s16 rect_w;
    s16 rect_h;
} TitleCurtainRect;

typedef struct {
    u16 pos_x;
    u16 pos_y;
    u16 width;
    u16 height;
    u8 u0;
    u8 v0;
    u8 semi_trans;
    u8 reserved;
} TitleSpriteDef;

typedef struct {
    union {
        u32 w;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 code;
        } b;
    } rgba;
    u16 pos_x;
    u16 pos_y;
    u8 u0;
    u8 v0;
    s16 clut;
    RE2_PTR_CELL(void) tex_info;
    u16 width;
    u16 height;
} TitleSprtPrim;

typedef struct {
    u8 main_state;         /* 0x00 */
    s8 sub_state;          /* 0x01 */
    u8 menu_mode;          /* 0x02 */
    u8 menu_step;          /* 0x03 */
    u8 saved_stereo_mode;  /* 0x04 */
    u8 confirm_flag;       /* 0x05 */
    u8 cursor_idx;         /* 0x06 */
    u8 pulse_val;          /* 0x07 */
    u8 pulse_dir;          /* 0x08 */
    u8 fade_step;          /* 0x09 */
    u8 fade_out_rgb;       /* 0x0A */
    u8 fade_in_rgb;        /* 0x0B */
    s8 sub_cursor;         /* 0x0C */
    u8 sub_choice;         /* 0x0D */
    s16 idle_timer;        /* 0x0E */
    s16 fade_level;        /* 0x10 */
    s16 fade_delta;        /* 0x12 */
    s16 flash_timer;       /* 0x14 */
    s16 logo_y;            /* 0x16 */
    s32 flash_step;        /* 0x18 */
    TitleSprtPrim sprites[TITLE_SPRITE_COUNT][2]; /* 0x1C..0x83B */
} TitleMenuWork;

typedef struct {
    u32 tag;
    u8 r;
    u8 g;
    u8 b;
    u8 code;
    s16 coords[12];
} TitleFlashTile;

extern u32 g_lcg_rng_seed;
extern s32 g_title_rand_menu_closing;
extern s32 g_title_char_menu_cursor;
extern s32 g_title_violence_menu_closing;
extern s32 k_title_blood_mode_hi_tbl[];
extern s32 k_title_blood_mode_lo_tbl[];
extern s32 g_title_blood_menu_closing;
extern s32 g_title_opt_toggle_closing;
extern s8 g_screen_fade_ctrl[];
extern u8 g_title_substate;
extern u8 g_pause_disable_flag;
extern u8 g_screen_overlay_mode;
extern s32 g_title_extra_tex_info;
extern s32 g_title_tex_heap_cursor;
typedef s32 (*k_title_extra_substate_tbl_PcFn)(void);
extern RE2_FPTR_CELL(k_title_extra_substate_tbl_PcFn) k_title_extra_substate_tbl[];
extern TitleCurtainRect g_title_extra_curtain_rects[2];
extern TitleSpriteDef k_title_sprite_defs[];
extern s32 g_title_menu_tex_info;
extern u16 k_title_char_menu_spr_offsets[3];
extern u16 k_title_rand_menu_spr_offsets[];
extern Re2GameStateSaveHi g_game_state_save_hi;
extern u16 k_title_violence_spr_offsets[];
extern TitleSprtPrim k_title_blood_menu_sprite_init;
extern u16 k_title_blood_spr_offsets[4];
extern s32 g_title_backdrop_ui_sprite;
extern s32 g_title_subtitle_sprite;
extern TitleFlashTile g_title_flash_overlay_poly[2];

extern u32 osGetCount(void);
extern void bgm_ctrl_set_stereo_mode(s32);
extern s32 mode_ovl_load_and_spawn(s32, s32);
extern void main_queue_bg_image(s32);
extern void main_queue_video_mode(s32);
extern void fade_set_bg_clear_mode(s32, s32);
extern void fade_start_channel(s32, s32, s32, s32);
extern void fade_set_channel_rect(s32, s16, s32, u16 *);
extern void fade_stop_channel(s32);
extern void *prim_load_rom_tex(void *, void *, u16, s32);
extern void bgm_ctrl_load_player_se_bank(s32, s32);
extern s32 fade_is_channel_done(s32);
extern void task_exit(void);
extern void task_suspend(s32);
extern void task_resume(s32);
extern void prim_reset_rdp_cache(void);
extern void *prim_draw_sprt(void *, void *, u16, u16);
extern void *prim_draw_tile(void *, void *);
extern void prim_set_semi_trans_ft4(void *, u8);
extern void sndmgr_queue_sfx_3d(u32, s32 *);
extern void task_sleep(s32);
extern void title_load_main_graphics(void);
extern u8 g_game_state[];
extern u8 g_game_state_hi[];
extern u8 g_title_menu_sprites[];
extern RE2_PTR_CELL(void) g_title_sprite_def_ptr;
extern u8 g_title_work[];
void title_init_sprites(void);
void title_draw_main_menu(s32 selected_idx, s32 slide_idx, s32 slide_dist, s32 is_closing);
void title_draw_randomizer_menu(s32 cursor_idx);
void title_draw_violence_menu(s32 cursor_idx);
void title_draw_blood_color_menu(s32 cursor_idx);
void title_draw_option_toggle_menu(s32 cursor_idx);
void title_draw_extra_menu(void);
void title_draw_extra_banner(s32 label_rgb, s32 bg_rgb, s32 opaque_flag);
void title_draw_subtitle_sprite(void);

void title_menu_randomizer(void) {

    switch (((TitleMenuWork *)g_title_work)->menu_step) {
    case TITLE_SUBMENU_INIT:
        g_title_char_menu_cursor = 0;
        ((TitleMenuWork *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
        ((TitleMenuWork *)g_title_work)->pulse_dir = 2;
        ((TitleMenuWork *)g_title_work)->fade_step = 0;
        ((TitleMenuWork *)g_title_work)->fade_in_rgb = 0;
        ((TitleMenuWork *)g_title_work)->pulse_val = 0;
        g_title_rand_menu_closing = 0;
        ((TitleMenuWork *)g_title_work)->menu_step = 1;
    case TITLE_SUBMENU_FADE_IN:
        ((TitleMenuWork *)g_title_work)->fade_out_rgb -= TITLE_FADE_STEP_RGB;
        ((TitleMenuWork *)g_title_work)->fade_step++;
        ((TitleMenuWork *)g_title_work)->fade_in_rgb += TITLE_FADE_STEP_RGB;
        if (((TitleMenuWork *)g_title_work)->fade_step == 8) {
            ((TitleMenuWork *)g_title_work)->fade_out_rgb = 0;
            ((TitleMenuWork *)g_title_work)->fade_in_rgb = TITLE_RGB_FULL;
            ((TitleMenuWork *)g_title_work)->menu_step++;
        }
        break;
    case TITLE_SUBMENU_INPUT:
        if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_DOWN) {
            if (((TitleMenuWork *)g_title_work)->cursor_idx == 0) {
                ((TitleMenuWork *)g_title_work)->cursor_idx++;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_UP) {
            if (((TitleMenuWork *)g_title_work)->cursor_idx != 0) {
                ((TitleMenuWork *)g_title_work)->cursor_idx--;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (((TitleMenuWork *)g_title_work)->cursor_idx == 0) {
            if ((((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_LEFT) && g_title_char_menu_cursor != 0) {
                g_title_char_menu_cursor--;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
            if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_RIGHT) {
                if (g_title_char_menu_cursor == 0) {
                    g_title_char_menu_cursor = 1;
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                }
            }
        }
        ((TitleMenuWork *)g_title_work)->pulse_val += ((TitleMenuWork *)g_title_work)->pulse_dir;
        if (((TitleMenuWork *)g_title_work)->pulse_val == 0 || ((TitleMenuWork *)g_title_work)->pulse_val >= TITLE_PULSE_UPPER_LIMIT) {
            ((TitleMenuWork *)g_title_work)->pulse_dir *= -1;
        }
        if (((Re2GameState *)g_game_state)->pad_trig_18268 & TITLE_PAD_CANCEL) {
            sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
            ((TitleMenuWork *)g_title_work)->menu_step = 3;
        }
        if ((((Re2GameState *)g_game_state)->pad_trig_18268 & TITLE_PAD_CONFIRM) || (((Re2GameState *)g_game_state)->pad_held & TITLE_PAD_START)) {
            if (((TitleMenuWork *)g_title_work)->cursor_idx == 1) {
                sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                ((TitleMenuWork *)g_title_work)->menu_step = 3;
                ((TitleMenuWork *)g_title_work)->sub_choice = 0;
            } else {
                ((TitleMenuWork *)g_title_work)->confirm_flag = 1;
                ((TitleMenuWork *)g_title_work)->menu_mode = 4;
                ((Re2GameState *)g_game_state)->opt_flags &= BIT_MASK_4;
                if (g_title_char_menu_cursor & 1) {
                    f32 v, av, frac;
                    s32 rnd = osGetCount() * TITLE_LCG_MULT + TITLE_LCG_INC;
                    s32 n;
                    g_lcg_rng_seed = rnd;
                    v = (f32)(((f64)(((rnd >> 16) & S16_MAX_VAL) % TITLE_LCG_MOD_INT) / TITLE_LCG_MOD_F64) * 14.0 + 1.0);
                    av = v;
                    if (v < 0.0f) {
                        av = -v;
                    }
                    frac = av;
                    frac = frac - (f32)(s32)frac;
                    if (frac > 0.5) {
                        if (v > 0.0) {
                            v = (f32)(v + (1.0 - frac));
                        } else {
                            v = v - frac;
                        }
                    } else if (v >= 0.0) {
                        v = v - frac;
                    } else {
                        v = (f32)(v - (1.0 - frac));
                    }
                    n = (s32)v;
                    ((Re2GameState *)g_game_state)->opt_flags |= n << 4;
                }
                sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
            }
        }
        break;
    case TITLE_SUBMENU_FADE_OUT:
        g_title_rand_menu_closing = 1;
        ((TitleMenuWork *)g_title_work)->pulse_val = 0;
        ((TitleMenuWork *)g_title_work)->fade_out_rgb += TITLE_FADE_STEP_RGB;
        ((TitleMenuWork *)g_title_work)->fade_in_rgb -= TITLE_FADE_STEP_RGB;
        ((TitleMenuWork *)g_title_work)->fade_step--;
        if (((TitleMenuWork *)g_title_work)->fade_step == 0) {
            ((TitleMenuWork *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
            ((TitleMenuWork *)g_title_work)->fade_in_rgb = 0;
            ((TitleMenuWork *)g_title_work)->cursor_idx = 1;
            ((TitleMenuWork *)g_title_work)->menu_mode = 0;
            ((TitleMenuWork *)g_title_work)->menu_step = 0;
        }
        break;
    }
    title_draw_randomizer_menu(((TitleMenuWork *)g_title_work)->cursor_idx);
    title_draw_main_menu(1, 1, TITLE_SLIDE_DIST_STD, g_title_rand_menu_closing);
}

void title_menu_violence(void) {

    switch (((TitleMenuWork *)g_title_work)->menu_step) {
    case TITLE_SUBMENU_INIT:
        ((TitleMenuWork *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
        ((TitleMenuWork *)g_title_work)->pulse_dir = 2;
        ((TitleMenuWork *)g_title_work)->fade_step = 0;
        ((TitleMenuWork *)g_title_work)->fade_in_rgb = 0;
        ((TitleMenuWork *)g_title_work)->pulse_val = 0;
        g_title_violence_menu_closing = 0;
        ((TitleMenuWork *)g_title_work)->menu_step = 1;
        ((Re2GameState *)g_game_state)->opt_flags &= ~TITLE_OPT_VIOLENCE_MASK;
    case TITLE_SUBMENU_FADE_IN:
        ((TitleMenuWork *)g_title_work)->fade_out_rgb -= TITLE_FADE_STEP_RGB;
        ((TitleMenuWork *)g_title_work)->fade_step++;
        ((TitleMenuWork *)g_title_work)->fade_in_rgb += TITLE_FADE_STEP_RGB;
        if (((TitleMenuWork *)g_title_work)->fade_step == 8) {
            ((TitleMenuWork *)g_title_work)->fade_out_rgb = 0;
            ((TitleMenuWork *)g_title_work)->fade_in_rgb = TITLE_RGB_FULL;
            ((TitleMenuWork *)g_title_work)->menu_step++;
        }
        break;
    case TITLE_SUBMENU_INPUT:
        if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_DOWN) {
            if (((TitleMenuWork *)g_title_work)->cursor_idx == 0) {
                ((TitleMenuWork *)g_title_work)->cursor_idx++;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_UP) {
            if (((TitleMenuWork *)g_title_work)->cursor_idx != 0) {
                ((TitleMenuWork *)g_title_work)->cursor_idx--;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (((TitleMenuWork *)g_title_work)->cursor_idx == 0) {
            if ((((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_LEFT) && ((((Re2GameState *)g_game_state)->opt_flags & TITLE_OPT_VIOLENCE_MASK) != 0)) {
                ((Re2GameState *)g_game_state)->opt_flags = (((Re2GameState *)g_game_state)->opt_flags & ~TITLE_OPT_VIOLENCE_MASK) | ((((Re2GameState *)g_game_state)->opt_flags & TITLE_OPT_VIOLENCE_MASK) - 4);
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
            if ((((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_RIGHT) && (((u32)(((Re2GameState *)g_game_state)->opt_flags & TITLE_OPT_VIOLENCE_MASK) >> 2) < 2U)) {
                ((Re2GameState *)g_game_state)->opt_flags = (((Re2GameState *)g_game_state)->opt_flags & ~TITLE_OPT_VIOLENCE_MASK) | ((((u32)(((Re2GameState *)g_game_state)->opt_flags & TITLE_OPT_VIOLENCE_MASK) >> 2) + 1) << 2);
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        ((TitleMenuWork *)g_title_work)->pulse_val += ((TitleMenuWork *)g_title_work)->pulse_dir;
        if ((u8)(((TitleMenuWork *)g_title_work)->pulse_val - 1) >= TITLE_PULSE_MAX) {
            ((TitleMenuWork *)g_title_work)->pulse_dir *= -1;
        }
        if (((Re2GameState *)g_game_state)->pad_trig_18268 & TITLE_PAD_CANCEL) {
            sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
            ((TitleMenuWork *)g_title_work)->menu_step = 3;
        }
        if ((((Re2GameState *)g_game_state)->pad_trig_18268 & TITLE_PAD_CONFIRM) || (((Re2GameState *)g_game_state)->pad_held & TITLE_PAD_START)) {
            if (((TitleMenuWork *)g_title_work)->cursor_idx == 1) {
                sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                ((TitleMenuWork *)g_title_work)->menu_step = 3;
                ((TitleMenuWork *)g_title_work)->sub_choice = 0;
            } else {
                ((TitleMenuWork *)g_title_work)->confirm_flag = 1;
                ((TitleMenuWork *)g_title_work)->menu_mode = 5;
                sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
            }
        }
        break;
    case TITLE_SUBMENU_FADE_OUT:
        g_title_violence_menu_closing = 1;
        ((TitleMenuWork *)g_title_work)->pulse_val = 0;
        ((TitleMenuWork *)g_title_work)->fade_out_rgb += TITLE_FADE_STEP_RGB;
        ((TitleMenuWork *)g_title_work)->fade_in_rgb -= TITLE_FADE_STEP_RGB;
        ((TitleMenuWork *)g_title_work)->fade_step--;
        if (((TitleMenuWork *)g_title_work)->fade_step == 0) {
            ((TitleMenuWork *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
            ((TitleMenuWork *)g_title_work)->fade_in_rgb = 0;
            ((TitleMenuWork *)g_title_work)->cursor_idx = 1;
            ((TitleMenuWork *)g_title_work)->menu_mode = 0;
            ((TitleMenuWork *)g_title_work)->menu_step = 0;
        }
        break;
    }
    title_draw_violence_menu(((TitleMenuWork *)g_title_work)->cursor_idx);
    title_draw_main_menu(1, 1, TITLE_SLIDE_DIST_STD, g_title_violence_menu_closing);
}

void title_menu_blood_color(void) {

    switch (((TitleMenuWork *)g_title_work)->menu_step) {
    case TITLE_SUBMENU_INIT:
        ((TitleMenuWork *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
        ((TitleMenuWork *)g_title_work)->pulse_dir = 2;
        ((TitleMenuWork *)g_title_work)->fade_step = 0;
        ((TitleMenuWork *)g_title_work)->fade_in_rgb = 0;
        ((TitleMenuWork *)g_title_work)->pulse_val = 0;
        g_title_blood_menu_closing = 0;
        ((TitleMenuWork *)g_title_work)->menu_step = 1;
        ((Re2GameState *)g_game_state)->opt_flags &= TITLE_OPT_BLOOD_CLEAR_MASK;
        /* fallthrough */
    case TITLE_SUBMENU_FADE_IN:
        ((TitleMenuWork *)g_title_work)->fade_out_rgb -= TITLE_FADE_STEP_RGB;
        ((TitleMenuWork *)g_title_work)->fade_step++;
        ((TitleMenuWork *)g_title_work)->fade_in_rgb += TITLE_FADE_STEP_RGB;
        if (((TitleMenuWork *)g_title_work)->fade_step == 8) {
            ((TitleMenuWork *)g_title_work)->fade_out_rgb = 0;
            ((TitleMenuWork *)g_title_work)->fade_in_rgb = TITLE_RGB_FULL;
            ((TitleMenuWork *)g_title_work)->menu_step++;
        }
        break;
    case TITLE_SUBMENU_INPUT:
        if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_DOWN) {
            if (((TitleMenuWork *)g_title_work)->cursor_idx == 0) {
                ((TitleMenuWork *)g_title_work)->cursor_idx++;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_UP) {
            if (((TitleMenuWork *)g_title_work)->cursor_idx != 0) {
                ((TitleMenuWork *)g_title_work)->cursor_idx--;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (((TitleMenuWork *)g_title_work)->cursor_idx == 0) {
            if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_LEFT) {
                s32 v = ((Re2GameState *)g_game_state)->opt_flags & 3;
                if (v != 0) {
                    ((Re2GameState *)g_game_state)->opt_flags = (((Re2GameState *)g_game_state)->opt_flags & TITLE_OPT_BLOOD_CLEAR_MASK) | (v - 1);
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                }
            }
            if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_RIGHT) {
                u32 v = ((Re2GameState *)g_game_state)->opt_flags & 3;
                if (v < 2U) {
                    ((Re2GameState *)g_game_state)->opt_flags = (((Re2GameState *)g_game_state)->opt_flags & TITLE_OPT_BLOOD_CLEAR_MASK) | (v + 1);
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                }
            }
        }
        ((TitleMenuWork *)g_title_work)->pulse_val += ((TitleMenuWork *)g_title_work)->pulse_dir;
        if (((TitleMenuWork *)g_title_work)->pulse_val == 0 || ((TitleMenuWork *)g_title_work)->pulse_val > TITLE_PULSE_MAX) {
            ((TitleMenuWork *)g_title_work)->pulse_dir *= -1;
        }
        if (((Re2GameState *)g_game_state)->pad_trig_18268 & TITLE_PAD_CANCEL) {
            sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
            ((TitleMenuWork *)g_title_work)->menu_step = 3;
        }
        if ((((Re2GameState *)g_game_state)->pad_trig_18268 & TITLE_PAD_CONFIRM) || (((Re2GameState *)g_game_state)->pad_held & TITLE_PAD_START)) {
            if (((TitleMenuWork *)g_title_work)->cursor_idx == 1) {
                sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                ((TitleMenuWork *)g_title_work)->menu_step = 3;
                ((TitleMenuWork *)g_title_work)->sub_choice = 0;
            } else {
                ((Re2GameState *)g_game_state)->sys_flags |= TITLE_SYS_FLG_EXTRA_ACTIVE;
                if (((TitleMenuWork *)g_title_work)->sub_choice == 1) {
                    ((Re2GameState *)g_game_state)->sys_flags |= TITLE_SYS_FLG_BLOOD_SET;
                }
                ((TitleMenuWork *)g_title_work)->confirm_flag = 1;
                ((TitleMenuWork *)g_title_work)->menu_mode = 6;
                ((Re2GameState *)g_game_state)->blood_mode_hi = k_title_blood_mode_hi_tbl[((Re2GameState *)g_game_state)->opt_flags & 3];
                ((Re2GameState *)g_game_state)->blood_mode_lo = k_title_blood_mode_lo_tbl[((Re2GameState *)g_game_state)->opt_flags & 3];
            }
        }
        break;
    case TITLE_SUBMENU_FADE_OUT:
        g_title_blood_menu_closing = 1;
        ((TitleMenuWork *)g_title_work)->pulse_val = 0;
        ((TitleMenuWork *)g_title_work)->fade_out_rgb += TITLE_FADE_STEP_RGB;
        ((TitleMenuWork *)g_title_work)->fade_in_rgb -= TITLE_FADE_STEP_RGB;
        ((TitleMenuWork *)g_title_work)->fade_step--;
        if (((TitleMenuWork *)g_title_work)->fade_step == 0) {
            ((TitleMenuWork *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
            ((TitleMenuWork *)g_title_work)->fade_in_rgb = 0;
            ((TitleMenuWork *)g_title_work)->cursor_idx = 1;
            ((TitleMenuWork *)g_title_work)->menu_mode = 0;
            ((TitleMenuWork *)g_title_work)->menu_step = 0;
        }
        break;
    }
    title_draw_blood_color_menu(((TitleMenuWork *)g_title_work)->cursor_idx);
    title_draw_main_menu(1, 1, TITLE_SLIDE_DIST_STD, g_title_blood_menu_closing);
}

void title_menu_option_toggle(void) {

    switch (((TitleMenuWork *)g_title_work)->menu_step) {
        case TITLE_SUBMENU_INIT:
            ((TitleMenuWork *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
            ((TitleMenuWork *)g_title_work)->pulse_dir = 2;
            ((TitleMenuWork *)g_title_work)->fade_step = 0;
            ((TitleMenuWork *)g_title_work)->fade_in_rgb = 0;
            ((TitleMenuWork *)g_title_work)->pulse_val = 0;
            g_title_opt_toggle_closing = 0;
            ((TitleMenuWork *)g_title_work)->menu_step = 1;
        case TITLE_SUBMENU_FADE_IN:
            ((TitleMenuWork *)g_title_work)->fade_out_rgb -= TITLE_FADE_STEP_RGB;
            ((TitleMenuWork *)g_title_work)->fade_step++;
            ((TitleMenuWork *)g_title_work)->fade_in_rgb += TITLE_FADE_STEP_RGB;
            if (((TitleMenuWork *)g_title_work)->fade_step == 8) {
                ((TitleMenuWork *)g_title_work)->fade_out_rgb = 0;
                ((TitleMenuWork *)g_title_work)->fade_in_rgb = TITLE_RGB_FULL;
                ((TitleMenuWork *)g_title_work)->menu_step++;
            }
            break;
        case TITLE_SUBMENU_INPUT:
            if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_DOWN) {
                if (((TitleMenuWork *)g_title_work)->cursor_idx == 0) {
                    ((TitleMenuWork *)g_title_work)->cursor_idx++;
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                }
            }
            if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_UP) {
                if (((TitleMenuWork *)g_title_work)->cursor_idx != 0) {
                    ((TitleMenuWork *)g_title_work)->cursor_idx--;
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                }
            }
            if (((TitleMenuWork *)g_title_work)->cursor_idx == 0) {
                if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_LEFT) {
                    if (((Re2GameState *)g_game_state)->sound_mode != 0) {
                        ((Re2GameState *)g_game_state)->sound_mode = 0;
                        sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                    }
                }
                if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_RIGHT) {
                    if (((Re2GameState *)g_game_state)->sound_mode == 0) {
                        ((Re2GameState *)g_game_state)->sound_mode = 1;
                        sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                    }
                }
            }
            ((TitleMenuWork *)g_title_work)->pulse_val += ((TitleMenuWork *)g_title_work)->pulse_dir;
            if ((u8)(((TitleMenuWork *)g_title_work)->pulse_val - 1) >= TITLE_PULSE_MAX) {
                ((TitleMenuWork *)g_title_work)->pulse_dir *= -1;
            }
            if (((Re2GameState *)g_game_state)->pad_trig_18268 & TITLE_PAD_CANCEL) {
                sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                ((TitleMenuWork *)g_title_work)->menu_step = 3;
                ((Re2GameState *)g_game_state)->sound_mode = ((TitleMenuWork *)g_title_work)->saved_stereo_mode;
            }
            if ((((Re2GameState *)g_game_state)->pad_trig_18268 & TITLE_PAD_CONFIRM) || (((Re2GameState *)g_game_state)->pad_held & TITLE_PAD_START)) {
                bgm_ctrl_set_stereo_mode(((Re2GameState *)g_game_state)->sound_mode);
                if (((TitleMenuWork *)g_title_work)->cursor_idx == 0) {
                    sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
                } else {
                    sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                }
                ((TitleMenuWork *)g_title_work)->menu_step = 3;
            }
            break;
        case TITLE_SUBMENU_FADE_OUT:
            ((TitleMenuWork *)g_title_work)->pulse_val = 0;
            g_title_opt_toggle_closing = 1;
            ((TitleMenuWork *)g_title_work)->fade_out_rgb += TITLE_FADE_STEP_RGB;
            ((TitleMenuWork *)g_title_work)->fade_in_rgb -= TITLE_FADE_STEP_RGB;
            ((TitleMenuWork *)g_title_work)->fade_step--;
            if (((TitleMenuWork *)g_title_work)->fade_step == 0) {
                ((TitleMenuWork *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
                ((TitleMenuWork *)g_title_work)->fade_in_rgb = 0;
                ((TitleMenuWork *)g_title_work)->cursor_idx = 2;
                ((TitleMenuWork *)g_title_work)->menu_mode = 0;
                ((TitleMenuWork *)g_title_work)->menu_step = 0;
            }
            break;
    }
    title_draw_option_toggle_menu(((TitleMenuWork *)g_title_work)->cursor_idx);
    title_draw_main_menu(2, 2, TITLE_SLIDE_DIST_OPT, g_title_opt_toggle_closing);
}

void title_substate_load_game(void) {

    s32 blood_idx;
    s32 sys_flags;
    s32 *tbl;

    ((Re2GameState *)g_game_state)->sys_flags |= TITLE_SYS_FLG_LOAD_OVL;
    g_screen_fade_ctrl[SCREEN_FADE_CTRL_PAUSE_IDX] = 0;
    mode_ovl_load_and_spawn(1, 2);
    task_sleep(1);
    g_screen_fade_ctrl[SCREEN_FADE_CTRL_PAUSE_IDX] = 1;
    tbl = k_title_blood_mode_hi_tbl;
    blood_idx = ((Re2GameState *)g_game_state)->opt_flags & 3;
    ((Re2GameState *)g_game_state)->blood_mode_hi = tbl[blood_idx];
    ((Re2GameState *)g_game_state)->blood_mode_lo = k_title_blood_mode_lo_tbl[blood_idx];
    sys_flags = ((Re2GameState *)g_game_state)->sys_flags;
    if (sys_flags & TITLE_SYS_FLG_LOAD_OVL) {
        ((Re2GameState *)g_game_state)->sys_flags = sys_flags & ~TITLE_SYS_FLG_LOAD_OVL;
        if (sys_flags & 8) {
            g_title_work[0] = 3;
        } else {
            title_load_main_graphics();
            g_title_work[0] = 1;
        }
    } else {
        ((Re2GameState *)g_game_state)->sys_flags = sys_flags & TITLE_SYS_FLG_EXTRA_CLR;
        g_title_substate = 3;
    }
}

void title_substate_options(void) {

    ((Re2GameState *)g_game_state)->sys_flags |= TITLE_SYS_FLG_OPTIONS;
    mode_ovl_load_and_spawn(1, 4);
    task_sleep(1);
    g_pause_disable_flag = 1;
    ((Re2GameState *)g_game_state)->sys_flags &= TITLE_SYS_FLG_OPTIONS_CLR;
    title_load_main_graphics();
    g_title_work[0] = 1;
}

void title_substate_noop(void) {

}

void title_state_init_extra(void) {

    g_screen_overlay_mode = 0;
    if (((Re2GameState *)g_game_state)->sys_flags & 1) {
        bgm_ctrl_load_player_se_bank(TITLE_SE_BANK_EXTRA_A, 0);
        prim_load_rom_tex(RE2_PTR(void, g_title_tex_heap_cursor), &g_title_extra_tex_info, TITLE_ROM_EXTRA_TEX_A, 1);
    } else {
        bgm_ctrl_load_player_se_bank(TITLE_SE_BANK_EXTRA_B, 0);
        prim_load_rom_tex(RE2_PTR(void, g_title_tex_heap_cursor), &g_title_extra_tex_info, TITLE_ROM_EXTRA_TEX_B, 1);
    }
    g_pause_disable_flag = 1;
    fade_start_channel(TITLE_FADE_CH_EXTRA, 0, 7, 0);
    fade_set_channel_rect(3, TITLE_FADE_RECT_EXTRA_MASK, 0, NULL);
    main_queue_video_mode(0);
    if (((Re2GameState *)g_game_state)->sys_flags & 1) {
        main_queue_bg_image(TITLE_ROM_EXTRA_BG_A);
    } else {
        main_queue_bg_image(TITLE_ROM_EXTRA_BG_B);
    }
    title_init_sprites();
    ((TitleMenuWork *)g_title_work)->pulse_dir = 2;
    ((TitleMenuWork *)g_title_work)->cursor_idx = 0;
    ((TitleMenuWork *)g_title_work)->fade_delta = 0;
    ((TitleMenuWork *)g_title_work)->fade_level = 0;
    ((TitleMenuWork *)g_title_work)->pulse_val = 0;
    ((TitleMenuWork *)g_title_work)->sub_state = 0;
    ((TitleMenuWork *)g_title_work)->menu_mode = 0;
    ((TitleMenuWork *)g_title_work)->menu_step = 0;
    ((TitleMenuWork *)g_title_work)->fade_out_rgb = 0;
    ((TitleMenuWork *)g_title_work)->fade_in_rgb = 0;
    ((TitleMenuWork *)g_title_work)->logo_y = RE2_SCREEN_HEIGHT;
    ((TitleMenuWork *)g_title_work)->flash_timer = 0;
    ((TitleMenuWork *)g_title_work)->flash_step = -1;
    ((TitleMenuWork *)g_title_work)->main_state++;
    fade_set_bg_clear_mode(0, 0);
    fade_stop_channel(0);
}

s32 title_state_run_extra(void) {
    return RE2_FPTR_GET(k_title_extra_substate_tbl[g_title_substate], k_title_extra_substate_tbl_PcFn)();
}

void title_extra_fade_in(void) {

    fade_set_channel_rect(3, TITLE_FADE_RECT_EXTRA_MASK, 0, NULL);
    switch (((TitleMenuWork *)g_title_work)->menu_mode) {
    case TITLE_EXTRA_FADE_BG:
        ((TitleMenuWork *)g_title_work)->fade_out_rgb += 2;
        title_draw_extra_banner(0, ((TitleMenuWork *)g_title_work)->fade_out_rgb, 0);
        if ((s8)((TitleMenuWork *)g_title_work)->fade_out_rgb < 0) {
            ((TitleMenuWork *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
            ((TitleMenuWork *)g_title_work)->menu_mode++;
        }
        break;
    case TITLE_EXTRA_FADE_BANNER:
        ((TitleMenuWork *)g_title_work)->fade_in_rgb++;
        title_draw_extra_banner(((TitleMenuWork *)g_title_work)->fade_in_rgb, TITLE_RGB_FULL, 0);
        if ((s8)((TitleMenuWork *)g_title_work)->fade_in_rgb < 0) {
            ((TitleMenuWork *)g_title_work)->fade_in_rgb = TITLE_RGB_FULL;
            ((TitleMenuWork *)g_title_work)->fade_delta = -TITLE_CURTAIN_STEP_SLOW;
            ((TitleMenuWork *)g_title_work)->fade_level = TITLE_CURTAIN_INIT_ALPHA;
            ((TitleMenuWork *)g_title_work)->menu_mode++;
        }
        break;
    case TITLE_EXTRA_FADE_CURTAIN:
        title_draw_extra_banner(TITLE_RGB_FULL, TITLE_RGB_FULL, 0);
        ((TitleMenuWork *)g_title_work)->fade_level += ((TitleMenuWork *)g_title_work)->fade_delta;
        fade_set_channel_rect(3, ((TitleMenuWork *)g_title_work)->fade_level, 0, NULL);
        if (fade_is_channel_done(3) != 0) {
            sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
            ((TitleMenuWork *)g_title_work)->fade_delta = 0;
            ((TitleMenuWork *)g_title_work)->fade_level = -1;
            ((TitleMenuWork *)g_title_work)->sub_state = 1;
        }
        break;
    }
    if (((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_SKIP_MASK) {
        sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
        ((TitleMenuWork *)g_title_work)->fade_delta = -TITLE_CURTAIN_STEP_FAST;
        ((TitleMenuWork *)g_title_work)->sub_state++;
        if (((TitleMenuWork *)g_title_work)->fade_level == 0) {
            ((TitleMenuWork *)g_title_work)->fade_level = TITLE_CURTAIN_INIT_ALPHA;
        }
    }
}

void title_extra_menu_loop(void) {

    ((TitleMenuWork *)g_title_work)->fade_level += ((TitleMenuWork *)g_title_work)->fade_delta;
    fade_set_channel_rect(3, ((TitleMenuWork *)g_title_work)->fade_level, 0, NULL);
    if (fade_is_channel_done(3)) {
        ((TitleMenuWork *)g_title_work)->fade_delta = 0;
        ((TitleMenuWork *)g_title_work)->fade_level = -1;
    }

    if ((((Re2GameState *)g_game_state)->pad_trig_18268 & TITLE_PAD_CONFIRM) || (((Re2GameState *)g_game_state)->pad_held & TITLE_PAD_START)) {
        if (fade_is_channel_done(3)) {
            if (((TitleMenuWork *)g_title_work)->cursor_idx == 0) {
                ((TitleMenuWork *)g_title_work)->main_state = 2;
                ((TitleMenuWork *)g_title_work)->sub_state = 3;
                ((Re2GameState *)g_game_state)->sys_flags |= TITLE_SYS_FLG_EXTRA_ACTIVE;
                sndmgr_queue_sfx_3d(TITLE_SFX_START_EXTRA, NULL);
                fade_start_channel(TITLE_FADE_CH_BG, -TITLE_FADE_RATE_BG_OUT, 7, 1);
                while (!fade_is_channel_done(0)) {
                    title_draw_extra_banner(TITLE_RGB_FULL, TITLE_RGB_FULL, 1);
                    title_draw_extra_menu();
                    task_sleep(1);
                }
                fade_start_channel(TITLE_FADE_CH_MAIN, TITLE_FADE_RATE_SLOW, 7, 1);
            } else {
                ((TitleMenuWork *)g_title_work)->main_state = 1;
                ((Re2GameState *)g_game_state)->opt_flags = 0;
                sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                {
                    TitleSysFlagsBits sf;
                    sf.w = ((Re2GameState *)g_game_state)->sys_flags;
                    sf.b.b3 = 0;
                    sf.b.b0 = 0;
                    ((Re2GameState *)g_game_state)->sys_flags = sf.w;
                }
                fade_start_channel(TITLE_FADE_CH_MAIN, TITLE_FADE_RATE_FAST, 7, 1);
            }
            fade_set_channel_rect(0, TITLE_FADE_RECT_CLOSE_X, TITLE_FADE_RECT_CLOSE_Y, NULL);
            while (!fade_is_channel_done(0)) {
                title_draw_extra_banner(TITLE_RGB_FULL, TITLE_RGB_FULL, 1);
                title_draw_extra_menu();
                task_sleep(1);
            }
            fade_start_channel(TITLE_FADE_CH_MAIN, 0, 7, 1);
            fade_set_channel_rect(0, S16_MAX_VAL, HALFWORD_MASK, NULL);
            task_sleep(1);
            if (((TitleMenuWork *)g_title_work)->cursor_idx != 0) {
                bgm_ctrl_load_player_se_bank(TITLE_SE_BANK_DEFAULT, 0);
            }
            title_load_main_graphics();
            return;
        }
        ((TitleMenuWork *)g_title_work)->fade_delta = -TITLE_CURTAIN_STEP_FAST;
    }

    ((TitleMenuWork *)g_title_work)->pulse_val += ((TitleMenuWork *)g_title_work)->pulse_dir;
    if (((TitleMenuWork *)g_title_work)->pulse_val == 0 || ((TitleMenuWork *)g_title_work)->pulse_val >= TITLE_PULSE_UPPER_LIMIT) {
        ((TitleMenuWork *)g_title_work)->pulse_dir *= -1;
    }

    if ((((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_UP) && ((TitleMenuWork *)g_title_work)->cursor_idx == 1) {
        sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
        ((TitleMenuWork *)g_title_work)->cursor_idx = 0;
    }
    if ((((Re2GameState *)g_game_state)->pad_trig & TITLE_PAD_DOWN) && ((TitleMenuWork *)g_title_work)->cursor_idx == 0) {
        sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
        ((TitleMenuWork *)g_title_work)->cursor_idx = 1;
    }

    ((TitleMenuWork *)g_title_work)->fade_out_rgb += TITLE_FADE_STEP_RGB;
    if ((s8)((TitleMenuWork *)g_title_work)->fade_out_rgb < 0) {
        ((TitleMenuWork *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
    }
    ((TitleMenuWork *)g_title_work)->fade_in_rgb += TITLE_FADE_STEP_RGB;
    if ((s8)((TitleMenuWork *)g_title_work)->fade_in_rgb < 0) {
        ((TitleMenuWork *)g_title_work)->fade_in_rgb = TITLE_RGB_FULL;
    }

    title_draw_extra_banner(((TitleMenuWork *)g_title_work)->fade_in_rgb, ((TitleMenuWork *)g_title_work)->fade_out_rgb, 0);
    title_draw_extra_menu();
}

void title_extra_mode_select(void) {

    s32 state, sel, mode, t, pos, i;

    task_suspend(0);
    fade_start_channel(TITLE_FADE_CH_MAIN, TITLE_FADE_RATE_MODE_OUT, 7, 0);
    fade_set_channel_rect(0, 0, 0, NULL);
    while (!fade_is_channel_done(0)) {
        task_sleep(1);
    }

    restart:
    fade_start_channel(TITLE_FADE_CH_MAIN, -TITLE_FADE_RATE_MODE_IN, 7, 0);
    fade_set_channel_rect(0, 0, 0, NULL);
    sel = 0;
    pos = 0;
    state = 0;
    mode = 0;

    for (;;) {
            switch (state) {
            case TITLE_EXTRA_SEL_WAIT_FADE_IN:
                if (fade_is_channel_done(0)) {
                    state = 1;
                }
                break;
            case TITLE_EXTRA_SEL_INPUT:
                t = 8;
                if (sel == 0 && (((Re2GameStateHi *)g_game_state_hi)->pad_repeat & TITLE_PAD_RIGHT)) {
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                    state = 2;
                }
                if (sel == 1 && (((Re2GameStateHi *)g_game_state_hi)->pad_repeat & TITLE_PAD_LEFT)) {
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                    state = 3;
                }
                if ((((Re2GameStateHi *)g_game_state_hi)->pad_trg & TITLE_PAD_CONFIRM) || (((Re2GameStateHi *)g_game_state_hi)->pad_held & TITLE_PAD_START)) {
                    if (sel == 0) {
                        sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
                        mode = 1;
                    } else {
                        sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
                        mode = 2;
                    }
                    state = 4;
                }
                if (((Re2GameStateHi *)g_game_state_hi)->pad_trg & TITLE_PAD_CANCEL) {
                    sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                    g_title_work[0] = 1;
                    state = 4;
                }
                break;
            case TITLE_EXTRA_SEL_SLIDE_RIGHT:
                sel = 1;
                pos = TITLE_CURTAIN_SLIDE_MAX - ((TITLE_CURTAIN_SLIDE_MAX * t) * t * t * t) / TITLE_CURTAIN_SLIDE_DIV;
                if (--t < 0) {
                    state = 0;
                }
                break;
            case TITLE_EXTRA_SEL_SLIDE_LEFT:
                sel = 0;
                pos = ((TITLE_CURTAIN_SLIDE_MAX * t) * t * t * t) / TITLE_CURTAIN_SLIDE_DIV;
                if (--t < 0) {
                    state = 0;
                }
                break;
            case TITLE_EXTRA_SEL_START_FADE_OUT:
                fade_start_channel(TITLE_FADE_CH_MAIN, TITLE_FADE_RATE_MODE_OUT, 7, 0);
                fade_set_channel_rect(0, 0, 0, NULL);
                state = 5;
            case TITLE_EXTRA_SEL_WAIT_FADE_OUT:
                if (fade_is_channel_done(0)) {
                    fade_set_bg_clear_mode(2, 1);
                    switch (mode) {
                    case TITLE_EXTRA_EXIT_START_MODE_A:
                        state = 6;
                        break;
                    case TITLE_EXTRA_EXIT_START_MODE_B:
                        ((Re2GameStateHi *)g_game_state_hi)->sys_flags |= 8;
                    case TITLE_EXTRA_EXIT_CANCEL:
                        task_resume(0);
                        task_exit();
                        break;
                    }
                }
                break;
            case TITLE_EXTRA_SEL_WAIT_RETURN:
                while (((Re2GameStateHi *)g_game_state_hi)->sys_flags & TITLE_SYS_FLG_EXTRA_WAIT) {
                    task_sleep(1);
                }
                fade_set_bg_clear_mode(0, 0);
                fade_set_channel_rect(0, S16_MAX_VAL, HALFWORD_MASK, NULL);
                goto restart;
            }

            g_title_extra_curtain_rects[0].rect_w = pos + TITLE_CURTAIN_LEFT_PAD;
            g_title_extra_curtain_rects[1].rect_x = pos + TITLE_CURTAIN_RIGHT_BASE;
            g_title_extra_curtain_rects[1].rect_w = TITLE_CURTAIN_RIGHT_MAX - pos;
            for (i = 0; i < 2; i++) {
                ((Re2GameStateHi *)g_game_state_hi)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_tile(RE2_PTR(void, ((Re2GameStateHi *)g_game_state_hi)->ot_cur), &g_title_extra_curtain_rects[i]));
            }
            task_sleep(1);
    }
}

void title_init_sprites(void) {

    u32 i;
    u32 j;

    RE2_PTR_SET(g_title_sprite_def_ptr, void, k_title_sprite_defs);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < TITLE_SPRITE_COUNT; j++) {
            TitleSprtPrim *sp = &((TitleSprtPrim (*)[2])g_title_menu_sprites)[j][i];
            sp->rgba.w = TITLE_RGB_NEUTRAL_PACKED;
            sp->rgba.b.code = 0;
            RE2_PTR_SET(sp->tex_info, void, &g_title_menu_tex_info);
            sp->pos_x = RE2_PTR_GET(g_title_sprite_def_ptr, TitleSpriteDef)[j].pos_x;
            sp->pos_y = RE2_PTR_GET(g_title_sprite_def_ptr, TitleSpriteDef)[j].pos_y;
            sp->width = RE2_PTR_GET(g_title_sprite_def_ptr, TitleSpriteDef)[j].width;
            sp->height = RE2_PTR_GET(g_title_sprite_def_ptr, TitleSpriteDef)[j].height;
            sp->u0 = RE2_PTR_GET(g_title_sprite_def_ptr, TitleSpriteDef)[j].u0;
            sp->v0 = RE2_PTR_GET(g_title_sprite_def_ptr, TitleSpriteDef)[j].v0;
            if (j < TITLE_SPRITE_CLUT_ALT_START) {
                sp->clut = 0;
            } else if (j == TITLE_SPRITE_CLUT_SPEC_IDX) {
                sp->clut = TITLE_CLUT_SPECIAL;
            } else if (j >= TITLE_SPRITE_EXTRA_START) {
                RE2_PTR_SET(sp->tex_info, void, &g_title_extra_tex_info);
                sp->clut = 0;
            } else {
                sp->clut = TITLE_CLUT_DIM;
            }
            prim_set_semi_trans_ft4(sp, RE2_PTR_GET(g_title_sprite_def_ptr, TitleSpriteDef)[j].semi_trans);
        }
    }
    if (((Re2GameState *)g_game_state)->sys_flags & 1) {
        ((TitleMenuWork *)g_title_work)->sprites[48][0].pos_x += TITLE_EXTRA_OPT_X_SHIFT;
        ((TitleMenuWork *)g_title_work)->sprites[48][1].pos_x += TITLE_EXTRA_OPT_X_SHIFT;
        ((TitleMenuWork *)g_title_work)->sprites[48][0].pos_y -= 4;
        ((TitleMenuWork *)g_title_work)->sprites[48][1].pos_y -= 4;
    }
}

void title_draw_main_menu(s32 selected_idx, s32 slide_idx, s32 slide_dist, s32 is_closing) {

    u32 i, j;
    s32 t;

    prim_reset_rdp_cache();
    if (is_closing != 0) {
        t = ((TitleMenuWork *)g_title_work)->fade_step;
    } else {
        t = 8 - ((TitleMenuWork *)g_title_work)->fade_step;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            TitleSprtPrim *sp = &((TitleMenuWork *)g_title_work)->sprites[(i + 1) * 2 + j][0];
            TitleSpriteDef *mt = RE2_PTR_GET(g_title_sprite_def_ptr, TitleSpriteDef); u32 val = (i * 2 + j)[mt + 2].pos_y;
            {
                u8 c80 = (u8)(TITLE_RGB_FULL | ((j << 1) & 1U));
                sp->rgba.b.b = c80;
                sp->rgba.b.g = c80;
                sp->rgba.b.r = c80;
            }
            sp->pos_y = val;
            if (((TitleMenuWork *)g_title_work)->fade_step != 0) {
                if ((s32)i == slide_idx) {
                    if (is_closing != 0) {
                        { u32 vt = val | ((val << 1) & 1U); if ((vt << 1) & 1U) { sp->pos_y = 0; } sp->pos_y = vt - ((u32)(slide_dist * t * t * t * t) >> 12); }
                    } else {
                        if ((RE2_PTR_ADDR(sp) << 1) & 1U) { sp->pos_y = 0; }
                        sp->pos_y -= slide_dist - ((u32)(slide_dist * t * t * t * t) >> 12);
                    }
                } else {
                    u8 col = ((TitleMenuWork *)g_title_work)->fade_out_rgb;
                    sp->rgba.b.b = col;
                    sp->rgba.b.g = col;
                    sp->rgba.b.r = col;
                }
            }
            if ((s32)i == selected_idx) {
                if (((TitleMenuWork *)g_title_work)->fade_step == 8) {
                    if (j == 0) {
                        ((TitleMenuWork *)g_title_work)->sprites[i * 2 + 2][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                    } else {
                        { u32 k = j + 2; ((TitleMenuWork *)g_title_work)->sprites[((i * 2) | ((RE2_PTR_ADDR(sp) << 1) & 1U)) + k][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0; }
                    }
                } else {
                    u8 col;
                    if (j == 0) {
                        ((TitleMenuWork *)g_title_work)->sprites[i * 2 + 2][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                    } else {
                        { u32 k = j + 2; ((TitleMenuWork *)g_title_work)->sprites[((i * 2) | ((RE2_PTR_ADDR(sp) << 1) & 1U)) + k][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0; }
                    }
                    col = ((TitleMenuWork *)g_title_work)->pulse_val + TITLE_RGB_FULL;
                    sp->rgba.b.b = col;
                    sp->rgba.b.g = col;
                    sp->rgba.b.r = col;
                }
            } else {
                { u32 k = j + 2; ((TitleMenuWork *)g_title_work)->sprites[((i * 2) | ((RE2_PTR_ADDR(sp) << 1) & 1U)) + k][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM; }
            }
            ((Re2GameStateHi *)g_game_state_hi)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ((Re2GameStateHi *)g_game_state_hi)->ot_cur), sp, 0, 0));
        }
    }
}

void title_draw_difficulty_menu(s32 cursor_idx) {

    u32 i, j;
    s32 sel;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; ) {
            u32 off = ((i + TITLE_SPR_DIFF_PAIR_BASE) * 2 + j) * sizeof(TitleSprtPrim) * 2;
            TitleSprtPrim *p;
            u8 col;
            do { p = (TitleSprtPrim *)((u8 *)&((TitleMenuWork *)g_title_work)->sprites[0][0] + off); } while (0);
            col = ((TitleMenuWork *)g_title_work)->fade_in_rgb;
            j++;
            p->rgba.b.b = col;
            p->rgba.b.g = col;
            p->rgba.b.r = col;
            if (((u32)j << 1) & 1U) { p->rgba.b.r = off; }
        }
    }
    for (j = 0; j < 1; j++) {
        if (cursor_idx == 0) {
            if (((TitleMenuWork *)g_title_work)->sub_choice == 1) {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_DIFF_EASY + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_DIFF_NORMAL][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_DIFF_NORMAL + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                }
                sel = 1;
            } else {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_DIFF_NORMAL + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_DIFF_EASY][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_DIFF_EASY + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                }
                sel = 0;
            }
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_DIFF_EXIT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
        } else {
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_DIFF_EASY + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_DIFF_NORMAL + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_DIFF_EXIT][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_DIFF_EXIT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            sel = 2;
        }
    }
    {
        TitleSprtPrim *p;
        Re2GameStateHi *g;
        u32 k;
        u8 val;
        do { p = &((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_DIFF_EASY + sel * 2][0]; } while (0);
        i = 0;
        g = ((Re2GameStateHi *)g_game_state_hi);
        do { val = ((TitleMenuWork *)g_title_work)->fade_in_rgb + ((TitleMenuWork *)g_title_work)->pulse_val; k = TITLE_SPR_DIFF_EASY; } while (0);
        p->rgba.b.b = val;
        p->rgba.b.g = val;
        p->rgba.b.r = val;
        if (((u32)cursor_idx << 1) & 1U) { p->rgba.b.r = cursor_idx; }
    loop3:
        for (j = 0; j < 1; ) {
            do {
                g->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, g->ot_cur), &((TitleSprtPrim (*)[2])g_title_menu_sprites)[k + j][0], 0, 0));
                j++;
            } while (0);
        }
        i++;
        do { do { k += 2; } while (0); } while (0);
        if (i < 3) {
            goto loop3;
        }
    }
}

void title_draw_character_menu(s32 cursor_idx) {

    TitleSprtPrim *it;
    u32 i;
    u32 j;
    u32 sel;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            u8 val;
            it = &((TitleMenuWork *)g_title_work)->sprites[k_title_char_menu_spr_offsets[i] + j][0];
            val = ((TitleMenuWork *)g_title_work)->fade_in_rgb;
            it->rgba.b.b = val;
            it->rgba.b.g = val;
            it->rgba.b.r = val;
        }
    }
    for (j = 0; j < 1; j++) {
        if (cursor_idx == 0) {
            switch (g_title_char_menu_cursor) {
            case TITLE_CHAR_SEL_LEON:
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_CHAR_CLAIRE + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_CHAR_LEON][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_CHAR_LEON + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                }
                sel = 0;
                break;
            case TITLE_CHAR_SEL_CLAIRE:
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_CHAR_LEON + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_CHAR_CLAIRE][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_CHAR_CLAIRE + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                }
                sel = 2;
                break;
            }
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_CHAR_EXIT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
        } else {
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_CHAR_LEON + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_CHAR_CLAIRE + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_CHAR_EXIT][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_CHAR_EXIT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            sel = 4;
        }
    }
    i = 0;
    {
        u32 idx = k_title_char_menu_spr_offsets[sel >> 1];
        Re2GameStateHi *g = ((Re2GameStateHi *)g_game_state_hi);
        u8 val;
        it = &((TitleMenuWork *)g_title_work)->sprites[idx][0];
        val = ((TitleMenuWork *)g_title_work)->fade_in_rgb + ((TitleMenuWork *)g_title_work)->pulse_val;
        it->rgba.b.b = val;
        it->rgba.b.g = val;
        it->rgba.b.r = val;
    loop3:
        for (j = 0; j < 1; ) {
            do {
                g->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, g->ot_cur), &((TitleMenuWork *)g_title_work)->sprites[k_title_char_menu_spr_offsets[i] + j][0], 0, 0));
                j++;
            } while (0);
        }
        i++;
        if (i < 3) {
            goto loop3;
        }
    }
}

void title_draw_randomizer_menu(s32 cursor_idx) {

    u32 i;
    u32 j;
    u32 sel;
    TitleSprtPrim *sp;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            sp = &((TitleMenuWork *)g_title_work)->sprites[k_title_rand_menu_spr_offsets[i] + j][0];
            c = ((TitleMenuWork *)g_title_work)->fade_in_rgb;
            sp->rgba.b.b = c;
            sp->rgba.b.g = c;
            sp->rgba.b.r = c;
        }
    }

    for (j = 0; j < 1; j++) {
        if (cursor_idx == 0) {
            switch (g_title_char_menu_cursor) {
            case TITLE_RAND_SEL_OFF:
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_RAND_ON + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_RAND_OFF][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_RAND_OFF + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                }
                sel = 0;
                break;
            case TITLE_RAND_SEL_ON:
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_RAND_OFF + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_RAND_ON][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_RAND_ON + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                }
                sel = 2;
                break;
            }
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_RAND_EXIT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
        } else {
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_RAND_OFF + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_RAND_ON + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_RAND_EXIT][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_RAND_EXIT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            sel = 4;
        }
    }

    sp = &((TitleMenuWork *)g_title_work)->sprites[k_title_rand_menu_spr_offsets[sel >> 1]][0];
    c = ((TitleMenuWork *)g_title_work)->fade_in_rgb + ((TitleMenuWork *)g_title_work)->pulse_val;
    sp->rgba.b.b = c;
    sp->rgba.b.g = c;
    sp->rgba.b.r = c;

    i = 0;
    {
        Re2GameStateHi *df = ((Re2GameStateHi *)g_game_state_hi);
    loop3:
        for (j = 0; j < 1; j++) {
            df->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, df->ot_cur), &((TitleMenuWork *)g_title_work)->sprites[k_title_rand_menu_spr_offsets[i] + j][0], 0, 0));
        }
        i++;
        if (i < 3) goto loop3;
        if ((RE2_PTR_ADDR(df) << 1) & 1U)
            TITLE_REGALLOC_HINT_RAND_MENU(df, i)
    }
}

void title_draw_violence_menu(s32 cursor_idx) {

    u32 i;
    u32 j;
    s32 sel;
    TitleSprtPrim *sp;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 1; j++) {
            sp = &((TitleSprtPrim (*)[2])g_title_menu_sprites)[k_title_violence_spr_offsets[i] + j][0];
            sp->rgba.b.r = sp->rgba.b.g = sp->rgba.b.b = ((TitleMenuWork *)((u8 *)g_title_menu_sprites - TITLE_WORK_SPR_HDR_OFS))->fade_in_rgb;
        }
    }
    for (j = 0; j < 1; j++) {
        if (cursor_idx == 0) {
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_VIOLENCE_LVL3 + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_VIOLENCE_LVL2 + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_VIOLENCE_LVL1 + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_VIOLENCE_LVL0 + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
            sel = (g_game_state_save_hi.detach_fx_flg >> 2) & 3;
        } else {
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_VIOLENCE_LVL3 + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_VIOLENCE_LVL2 + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_VIOLENCE_LVL1 + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_VIOLENCE_LVL0 + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_VIOLENCE_EXIT][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_VIOLENCE_EXIT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            sel = 3;
        }
    }
    {
        TitleMenuWork *m;
        sp = &((TitleSprtPrim (*)[2])g_title_menu_sprites)[k_title_violence_spr_offsets[sel + 2]][0];
        m = (TitleMenuWork *)((u8 *)g_title_menu_sprites - TITLE_WORK_SPR_HDR_OFS);
        sp->rgba.b.r = sp->rgba.b.g = sp->rgba.b.b = m->fade_in_rgb + m->pulse_val;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            void *ot = RE2_PTR(void, ((Re2GameStateHi *)g_game_state_hi)->ot_cur);
            u32 da = RE2_PTR_ADDR(&g_game_state_save_hi) ^ RE2_PTR_ADDR((TitleMenuWork *)g_title_work);
            u32 db = da ^ RE2_PTR_ADDR((Re2GameStateHi *)g_game_state_hi);
            da ^= db;
            ((Re2GameStateHi *)g_game_state_hi)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(ot, &((TitleSprtPrim (*)[2])g_title_menu_sprites)[k_title_violence_spr_offsets[i] + j][0], 0, 0));
        }
    }
    for (j = 0; j < 1; j++) {
        ((Re2GameStateHi *)g_game_state_hi)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ((Re2GameStateHi *)g_game_state_hi)->ot_cur), &((TitleSprtPrim (*)[2])g_title_menu_sprites)[k_title_violence_spr_offsets[((g_game_state_save_hi.detach_fx_flg >> 2) & 3) + 2] + j][0], 0, 0));
    }
}

void title_draw_blood_color_menu(s32 cursor_idx) {

    TitleSprtPrim sp = k_title_blood_menu_sprite_init;
    u32 i, j;
    s32 sel;
    Re2GameStateHi *ot;
    TitleSprtPrim *p;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 1; j++) {
            u8 c;
            p = &((TitleMenuWork *)g_title_work)->sprites[k_title_blood_spr_offsets[i] + j][0];
            c = ((TitleMenuWork *)g_title_work)->fade_in_rgb;
            p->rgba.b.b = c;
            p->rgba.b.g = c;
            p->rgba.b.r = c;
        }
    }
    for (j = 0; j < 1; j++) {
        sel = 0;
        if (cursor_idx == 0) {
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_BLOOD_EXIT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_BLOOD_OPT][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_BLOOD_OPT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
        } else {
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_BLOOD_OPT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_BLOOD_EXIT][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_BLOOD_EXIT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            sel = 1;
        }
    }
    i = 0;
    {
        u8 c;
        u16 *base = k_title_blood_spr_offsets;
        u16 *tp = &base[sel];
        ot = ((Re2GameStateHi *)g_game_state_hi);
        p = &((TitleMenuWork *)g_title_work)->sprites[*tp][0];
        c = ((TitleMenuWork *)g_title_work)->fade_in_rgb + ((TitleMenuWork *)g_title_work)->pulse_val;
        p->rgba.b.b = c;
        p->rgba.b.g = c;
        p->rgba.b.r = c;
    }
loop3:
    for (j = 0; j < 1; j++) {
        ot->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ot->ot_cur), &((TitleMenuWork *)g_title_work)->sprites[k_title_blood_spr_offsets[i] + j][0], 0, 0));
    }
    i++;
    if (i < 2) {
        goto loop3;
    }
    sp.clut = (((Re2GameState *)g_game_state)->opt_flags & 3) << 5;
    ((Re2GameState *)g_game_state)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ((Re2GameState *)g_game_state)->ot_cur), &sp, 0, 0));
    if (((u32)i << 1) & 1U) { ot->ot_cur = 0; }
}

void title_draw_option_toggle_menu(s32 cursor_idx) {

    u32 i, j;
    s32 sel;
    TitleSprtPrim *p;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            p = &((TitleMenuWork *)g_title_work)->sprites[i * 2 + (TITLE_SPR_OPT_TOGGLE_STEREO + j)][0];
            c = ((TitleMenuWork *)g_title_work)->fade_in_rgb;
            p->rgba.b.b = c;
            p->rgba.b.g = c;
            p->rgba.b.r = c;
        }
    }
    for (j = 0; j < 1; j++) {
        if (cursor_idx == 0) {
            if (((Re2GameStateHi *)g_game_state_hi)->stereo_mode != 0) {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_OPT_TOGGLE_STEREO + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_OPT_TOGGLE_MONO][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_OPT_TOGGLE_MONO + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                }
                sel = 1;
            } else {
                if (j == 0) {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_OPT_TOGGLE_STEREO][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_OPT_TOGGLE_STEREO + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                }
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_OPT_TOGGLE_MONO + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                sel = 0;
            }
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_OPT_TOGGLE_EXIT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
        } else {
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_OPT_TOGGLE_STEREO + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_OPT_TOGGLE_MONO + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_OPT_TOGGLE_EXIT][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_OPT_TOGGLE_EXIT + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            sel = 2;
        }
    }
    {
        Re2GameStateHi *ot;
        u32 k;
        p = &((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_OPT_TOGGLE_STEREO + sel * 2][0];
        i = 0;
        ot = ((Re2GameStateHi *)g_game_state_hi);
        c = ((TitleMenuWork *)g_title_work)->fade_in_rgb + ((TitleMenuWork *)g_title_work)->pulse_val;
        k = TITLE_SPR_OPT_TOGGLE_STEREO;
        p->rgba.b.b = c;
        p->rgba.b.g = c;
        p->rgba.b.r = c;
    loop3:
        for (j = 0; j < 1; j++) {
            ot->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ot->ot_cur), &((TitleMenuWork *)g_title_work)->sprites[k + j][0], 0, 0));
        }
        if (((u32)k << 1) & 1U) { k += 1; }
        i++;
        k += 2;
        if (i < 3) {
            goto loop3;
        }
        if ((RE2_PTR_ADDR(ot) << 1) & 1U)
            TITLE_REGALLOC_HINT_OPT_TOGGLE(ot)
    }
}

void title_draw_extra_menu(void) {

    u32 i;
    u32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
        }
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            TitleSprtPrim *p = &((TitleMenuWork *)g_title_work)->sprites[i * 2 + (TITLE_SPR_EXTRA_MENU_BASE + j)][0];
            p->rgba.b.b = TITLE_RGB_FULL;
            p->rgba.b.g = TITLE_RGB_FULL;
            p->rgba.b.r = TITLE_RGB_FULL;
            if (i == ((TitleMenuWork *)g_title_work)->cursor_idx) {
                u8 c;
                if (j == 0) {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_EXTRA_MENU_BASE + i * 2][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_EXTRA_MENU_BASE + i * 2 + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = 0;
                }
                c = ((TitleMenuWork *)g_title_work)->pulse_val + TITLE_RGB_FULL;
                p->rgba.b.b = c;
                p->rgba.b.g = c;
                p->rgba.b.r = c;
            } else {
                ((TitleMenuWork *)g_title_work)->sprites[TITLE_SPR_EXTRA_MENU_BASE + i * 2 + j][((Re2GameStateHi *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            ((Re2GameStateHi *)g_game_state_hi)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ((Re2GameStateHi *)g_game_state_hi)->ot_cur), &((TitleMenuWork *)g_title_work)->sprites[i * 2 + (TITLE_SPR_EXTRA_MENU_BASE + j)][0], 0, 0));
        }
    }
}

void title_draw_extra_banner(s32 label_rgb, s32 bg_rgb, s32 opaque_flag) {

    u32 i;
    s32 *p1480;
    Re2GameStateHi *df;
    u8 *base;
    u8 *s0;
    s32 off;

    i = 0;
    p1480 = &g_title_extra_tex_info;
    df = ((Re2GameStateHi *)g_game_state_hi);
    base = (u8 *)((TitleMenuWork *)g_title_work);
    s0 = (u8 *)&((TitleMenuWork *)g_title_work)->sprites[44][0];
    off = TITLE_BANNER_WORK_OFS;
    do {
        TitleMenuWork *slot = RE2_PTR(TitleMenuWork, (u32)off + RE2_PTR_ADDR(base));
        RE2_PTR_SET(slot->sprites[0][0].tex_info, void, p1480);
        slot->sprites[0][0].clut = 0;
        slot->sprites[0][0].rgba.b.b = label_rgb;
        slot->sprites[0][0].rgba.b.g = label_rgb;
        slot->sprites[0][0].rgba.b.r = label_rgb;
        if (opaque_flag != 0) {
            prim_set_semi_trans_ft4(s0, 0);
        } else {
            prim_set_semi_trans_ft4(s0, 1);
        }
        off += TITLE_BANNER_ITEM_STRIDE;
        df->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, df->ot_cur), s0, 0, 0));
        s0 += TITLE_BANNER_ITEM_STRIDE;
        i += 1;
    } while (i < 4U);
    RE2_PTR_SET(((TitleMenuWork *)g_title_work)->sprites[48][0].tex_info, void, &g_title_extra_tex_info);
    ((TitleMenuWork *)g_title_work)->sprites[48][0].clut = TITLE_BANNER_BG_DEPTH;
    ((TitleMenuWork *)g_title_work)->sprites[48][0].rgba.b.b = bg_rgb;
    ((TitleMenuWork *)g_title_work)->sprites[48][0].rgba.b.g = bg_rgb;
    ((TitleMenuWork *)g_title_work)->sprites[48][0].rgba.b.r = bg_rgb;
    ((Re2GameState *)g_game_state)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ((Re2GameState *)g_game_state)->ot_cur), &((TitleMenuWork *)g_title_work)->sprites[48][0], 0, 0));
}

void title_draw_prompt_sprite(s32 rgb) {

    u32 i;

    for (i = 0; i < 1U; i++) {
        ((TitleMenuWork *)g_title_work)->sprites[i][0].rgba.b.b = (u8)rgb;
        ((TitleMenuWork *)g_title_work)->sprites[i][0].rgba.b.g = (u8)rgb;
        ((TitleMenuWork *)g_title_work)->sprites[i][0].rgba.b.r = (u8)rgb;
        ((Re2GameStateHi *)g_game_state_hi)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ((Re2GameStateHi *)g_game_state_hi)->ot_cur), &((TitleMenuWork *)g_title_work)->sprites[i][0], 0, 0));
    }
}

void title_draw_backdrop_ui(void) {

    ((Re2GameState *)g_game_state)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ((Re2GameState *)g_game_state)->ot_cur), &g_title_backdrop_ui_sprite, 0, 0));
    title_draw_subtitle_sprite();
}

void title_draw_logo(void) {

    s16 y;

    if (((TitleMenuWork *)g_title_work)->flash_timer != 0) {
        ((TitleMenuWork *)g_title_work)->flash_timer -= 2;
    }
    if (((TitleMenuWork *)g_title_work)->flash_step >= 0) {
        ((TitleMenuWork *)g_title_work)->flash_step--;
        ((TitleMenuWork *)g_title_work)->logo_y = ((((TitleMenuWork *)g_title_work)->flash_step * TITLE_LOGO_DROP_RANGE) * ((TitleMenuWork *)g_title_work)->flash_step) / TITLE_LOGO_DROP_DENOM - TITLE_LOGO_DROP_RANGE;
    }
    y = ((TitleMenuWork *)g_title_work)->logo_y + TITLE_LOGO_BASE_Y;
    ((TitleMenuWork *)g_title_work)->sprites[49][0].pos_y = y;
    ((TitleMenuWork *)g_title_work)->sprites[50][0].pos_y = y;
    ((TitleMenuWork *)g_title_work)->sprites[51][0].pos_y = y;
    ((Re2GameState *)g_game_state)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ((Re2GameState *)g_game_state)->ot_cur), &((TitleMenuWork *)g_title_work)->sprites[49][0], 0, 0));
    ((Re2GameState *)g_game_state)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ((Re2GameState *)g_game_state)->ot_cur), &((TitleMenuWork *)g_title_work)->sprites[50][0], 0, 0));
    ((Re2GameState *)g_game_state)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ((Re2GameState *)g_game_state)->ot_cur), &((TitleMenuWork *)g_title_work)->sprites[51][0], 0, 0));
}

void title_draw_subtitle_sprite(void) {

    ((Re2GameState *)g_game_state)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_sprt(RE2_PTR(void, ((Re2GameState *)g_game_state)->ot_cur), &g_title_subtitle_sprite, 0, 0));
}

void title_draw_flash_overlay(void) {

    g_title_flash_overlay_poly[1].r = ((TitleMenuWork *)g_title_work)->flash_timer;
    g_title_flash_overlay_poly[1].g = ((TitleMenuWork *)g_title_work)->flash_timer;
    g_title_flash_overlay_poly[1].b = ((TitleMenuWork *)g_title_work)->flash_timer;
    g_title_flash_overlay_poly[0].r = ((TitleMenuWork *)g_title_work)->flash_timer;
    g_title_flash_overlay_poly[0].g = ((TitleMenuWork *)g_title_work)->flash_timer;
    g_title_flash_overlay_poly[0].b = ((TitleMenuWork *)g_title_work)->flash_timer;
    do {
        if (((TitleMenuWork *)g_title_work)->flash_timer > 0) {
            ((Re2GameState *)g_game_state)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_tile(RE2_PTR(void, ((Re2GameState *)g_game_state)->ot_cur), &g_title_flash_overlay_poly[0]));
            ((Re2GameState *)g_game_state)->ot_cur = (s32)RE2_PTR_ADDR(prim_draw_tile(RE2_PTR(void, ((Re2GameState *)g_game_state)->ot_cur), &g_title_flash_overlay_poly[1]));
        }
    } while (0);
}
