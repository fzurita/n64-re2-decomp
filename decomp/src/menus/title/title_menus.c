/* menus/title/title_menus.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "common.h"
#include "types.h"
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
#define TITLE_RGB_NEUTRAL_PACKED    0x808080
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
#define TITLE_REGALLOC_HINT_OPT_TOGGLE(ot_ptr) { s32 t = (s32)((TitleOptToggleWorkView *)g_title_work)->fade_in_rgb; t = (t ^ 1) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 2) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 3) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 4) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 5) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 6) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 7) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 8) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 9) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 10) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 11) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 12) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 13) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 14) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; t = (t ^ 15) + (s32)((TitleOptToggleWorkView *)g_title_work)->pulse_val; (ot_ptr)->ot_cur = t; }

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

typedef struct {
    u8 pad0[0x18258];
    u32 pad_held;
    u8 pad1825C[2];
    u16 pad_repeat;
    u8 pad18260[8];
    u32 pad_trg;
    u8 pad1826C[0x96F6];
    u8 opt_flags;
} GameState;
typedef struct {
    u8 pad0[2];
    u8 menu_mode;
    u8 menu_step;
    u8 pad04[1];
    u8 confirm_flag;
    u8 cursor_idx;
    u8 pulse_val;
    u8 pulse_dir;
    u8 fade_step;
    u8 fade_out_rgb;
    u8 fade_in_rgb;
    u8 pad0C[1];
    u8 sub_choice;
} Ovl03State;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x258];
        u32 pad_held;
        u8 pad25C[2];
        u16 pad_repeat;
        u8 pad260[8];
        u32 pad_trg;
        u8 pad26C[0x7D94];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 opt_flags;
    } s20000;
} TitleViolenceGameView;
typedef struct {
    u8 main_state;
    u8 extra_substate;
    s8 menu_mode;
    u8 menu_step;
    u8 saved_stereo_mode;
    s8 confirm_flag;
    u8 cursor_idx;
    u8 pulse_val;
    u8 pulse_dir;
    u8 fade_step;
    u8 fade_out_rgb;
    u8 fade_in_rgb;
    u8 reserved_c;
    s8 sub_choice;
} TitleViolenceWorkView;
typedef struct {
    s32 blood_mode_hi;
    s32 blood_mode_lo;
    u8 pad08[0x18000 - 8];
    struct {
        u8 pad0[0x258];
        u32 pad_held;
        u8 pad25C[2];
        u16 pad_repeat;
        u8 pad260[8];
        u32 pad_trg;
        u8 pad26C[0x19A3C - 0x1826C];
        u32 sys_flags;
        u8 pad1A40[0x20000 - 0x19A40];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 opt_flags;
    } s20000;
} TitleBloodGameView;
typedef struct {
    u8 pad00[2];
    s8 menu_mode;
    u8 menu_step;
    u8 pad04;
    s8 confirm_flag;
    u8 cursor_idx;
    u8 pulse_val;
    u8 pulse_dir;
    u8 fade_step;
    u8 fade_out_rgb;
    u8 fade_in_rgb;
    u8 pad0C;
    u8 sub_choice;
} TitleBloodWorkView;
typedef struct {
    u8 pad0[0x18258];
    u32 pad_held;
    u8 pad1825C[2];
    u16 pad_repeat;
    u8 pad18260[8];
    u32 pad_trg;
    u8 pad1826C[0x2CD];
    u8 stereo_mode;
} GState;
typedef struct {
    u8 main_state;
    u8 extra_substate;
    s8 menu_mode;
    u8 menu_step;
    u8 saved_stereo_mode;
    u8 confirm_flag;
    u8 cursor_idx;
    u8 pulse_val;
    u8 pulse_dir;
    u8 fade_step;
    u8 fade_out_rgb;
    u8 fade_in_rgb;
} MenuState;
typedef struct {
    s32 blood_mode_hi;
    s32 blood_mode_lo;
    u8 pad0[0x19A34];
    s32 sys_flags;
    u8 pad1[0x7F22];
    u8 opt_flags;
} TitleLoadGameView;
typedef struct {
    u8 pad[0x19A3C];
    u32 sys_flags;
} TitleOptionsGameView;
typedef struct {
    u8 pad[0x19A3C];
    u32 sys_flags;
} TitleInitExtraGameView;
typedef struct {
    u8 main_state;
    s8 extra_substate;
    s8 menu_mode;
    s8 menu_step;
    s8 saved_stereo_mode;
    s8 confirm_flag;
    s8 cursor_idx;
    s8 pulse_val;
    s8 pulse_dir;
    s8 fade_step;
    s8 fade_out_rgb;
    s8 fade_in_rgb;
    s8 reserved_c;
    s8 sub_choice;
    s16 reserved_e;
    s16 curtain_alpha;
    s16 curtain_step;
    s16 flash_alpha;
    s16 logo_y_ofs;
    s32 logo_drop_timer;
} TitleInitExtraWorkView;
typedef struct {
    u8 pad[0x1825E];
    u16 pad_repeat;
} TitleExtraFadeGameView;
typedef struct {
    u8 main_state;
    u8 extra_substate;
    u8 menu_mode;
    u8 pad3[7];
    u8 fade_out_rgb;
    u8 fade_in_rgb;
    u8 padC[4];
    s16 curtain_alpha;
    s16 curtain_step;
} TitleExtraFadeWorkView;
typedef struct {
    u8 main_state;
    u8 extra_substate;
    u8 pad02[0x4];
    u8 cursor_idx;
    u8 pulse_val;
    u8 pulse_dir;
    u8 pad09;
    u8 fade_out_rgb;
    u8 fade_in_rgb;
    u8 pad0C[0x4];
    s16 curtain_alpha;
    s16 curtain_step;
} TitleExtraLoopWorkView;
typedef struct {
    u8 pad0[0x18258];
    u32 pad_held;
    u8 pad1[0x2];
    u16 pad_repeat;
    u8 pad2[0x8];
    u32 pad_trg;
    u8 pad3[0x19A3C - 0x1826C];
    union { u32 w; struct { u32 hi:28; u32 b3:1; u32 b21:2; u32 b0:1; } b; } sys_flags;
    u8 pad4[0x21962 - 0x19A40];
    u8 opt_flags;
} TitleExtraLoopGameView;
typedef struct {
    u8 pad00[0x8];
    s16 rect_x;
    u8 pad0A[0x2];
    s16 rect_w;
    u8 pad0E[0x2];
} Rect16;
typedef struct {
    u8 pad0[0x204];
    s32 ot_cur;
    u8 pad1[0x258 - 0x208];
    u32 pad_held;
    u8 pad2[0x2];
    u16 pad_repeat;
    u8 pad3[0x8];
    u32 pad_trg;
    u8 pad4[0x1A3C - 0x26C];
    u32 sys_flags;
} TitleExtraSelectGameHiView;
typedef struct {
    u16 pos_x;
    u16 pos_y;
    u16 width;
    u16 height;
    u8 u0;
    u8 v0;
    u8 semi_trans;
} Entry;
typedef struct {
    union {
        u32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } rgba;
    u16 pos_x;
    u16 pos_y;
    u8 u0;
    u8 v0;
    s16 clut;
    F5_PTR_CELL(void) tex_info;
    u16 width;
    u16 height;
} Sprite;
typedef struct {
    u8 pad00[0x19A3C];
    u32 sys_flags;
} TitleInitSprGameView;
typedef struct {
    u8 pad00[0x7A0];
    u16 extra_opt0_x;
    u16 extra_opt0_y;
    u8 pad7A4[0x10];
    u16 extra_opt1_x;
    u16 extra_opt1_y;
} TitleInitSprWorkView;
typedef struct {
    u8 pad00[2];
    u16 pos_y;
    u8 pad04[8];
} TitleSpriteDefItem;
typedef struct {
    u8 pad00[0x18];
    TitleSpriteDefItem items[16];
} MenuTbl;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad03[3];
    u16 pos_y;
    u8 pad08[2];
    s16 clut;
    u8 pad0C[8];
} HalfSpr;
typedef union {
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 pad03[3];
        u16 pos_y;
        u8 pad08[0x20];
    } s;
    HalfSpr half[2];
} Spr40;
typedef struct {
    u8 pad00[7];
    u8 pulse_val;
    u8 pad08;
    u8 fade_step;
    u8 fade_out_rgb;
    u8 pad0B[0x11];
    Spr40 spr[16];
} Ovl03Dat;
typedef struct {
    u8 pad00[0x204];
    s32 ot_cur;
    u8 pad208[0x538 - 0x208];
    u8 buf_idx;
} TitleMainDrawGameHiView;
typedef struct {
    u8 r, g, b, code;
    u16 pos_x;
    u16 pos_y;
    u8 u0;
    u8 v0;
    s16 clut;
    F5_PTR_CELL(void) tex_info;
    u16 width;
    u16 height;
} TitleDiffSprite;
typedef struct {
    u8 pad00[0x07];
    u8 pulse_val;
    u8 pad08[3];
    u8 fade_in_rgb;
    u8 pad0C[1];
    u8 sub_choice;
    u8 pad0E[0x0E];
    TitleDiffSprite sprites[52][2];
} Menu0C1C;
typedef struct {
    u8 pad00[0x204];
    s32 ot_cur;
    u8 pad208[0x330];
    u8 buf_idx;
} OtStruct;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad03[7];
    s16 clut;
    u8 pad0C[8];
} TitleCharSprite;
typedef struct {
    u8 pad00[7];
    u8 pulse_val;
    u8 pad08[3];
    u8 fade_in_rgb;
    u8 pad0C[0x10];
    TitleCharSprite items[52][2];
} Ovl03Data;
typedef struct {
    u8 pad00[0x204];
    s32 ot_cur;
    u8 pad208[0x330];
    u8 buf_idx;
} Ovl03Global;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad03[7];
    s16 x0;
    u8 pad0C[8];
} SprPkt;
typedef struct {
    SprPkt pkt[2];
} Sprite40;
typedef struct {
    u8 pad00[0x7];
    u8 pulse_val;
    u8 pad08[0x3];
    u8 fade_in_rgb;
    u8 pad0C[0x10];
    Sprite40 spr[32];
} TitleRandDrawWorkView;
typedef struct {
    u8 pad00[0x204];
    s32 ot_cur;
    u8 pad208[0x330];
    u8 buf_idx;
} TitleRandDrawGameHiView;
typedef struct {
    u8 r, g, b;
    u8 pad03[7];
    s16 w;
    u8 pad0C[0x1C];
} Sprt28;
typedef struct {
    u8 pad0[0xA];
    s16 clut;
    u8 pad0C[8];
} TitleViolenceSprHalf;
typedef struct {
    u8 pad0[7];
    u8 pulse_val;
    u8 pad08[3];
    u8 fade_in_rgb;
    u8 pad0C[0x10];
    TitleViolenceSprHalf sub[40][2];
} Ovl03Menu;
typedef struct {
    u8 pad0[0x204];
    F5_PTR_CELL(void) ot_cur;
    u8 pad208[0x330];
    u8 buf_idx;
} TitleViolenceGameHiView;
typedef struct {
    u8 pad0[0x1962];
    u8 opt_flags;
} TitleViolenceSaveHiView;
typedef struct {
    u8 r, g, b, code;
    u16 pos_x;
    u16 pos_y;
    u8 u0;
    u8 v0;
    s16 clut;
    F5_PTR_CELL(void) tex_info;
    u16 width;
    u16 height;
} TitleBloodSprite;
typedef struct {
    u8 pad00[0x07];
    u8 pulse_val;
    u8 pad08[3];
    u8 fade_in_rgb;
    u8 pad0C[0x10];
    TitleBloodSprite sprites[52][2];
} TitleBloodDrawWorkView;
typedef struct {
    u8 pad00[0x18204];
    s32 ot_cur;
    u8 pad18208[0x975A];
    u8 opt_flags;
} TitleBloodDrawGameView;
typedef struct {
    u8 pad00[0x0A];
    s16 clut;
    u8 pad0C[0x08];
} TitleOptToggleSprHalf;
typedef union {
    struct {
        u8 r, g, b, code;
        u8 pad04[0x24];
    } c;
    TitleOptToggleSprHalf sub[2];
} Poly28;
typedef struct {
    u8 pad00[0x07];
    u8 pulse_val;
    u8 pad08[3];
    u8 fade_in_rgb;
    u8 pad0C[0x10];
    Poly28 polys[0x26];
} TitleOptToggleWorkView;
typedef struct {
    u8 pad00[0x204];
    s32 ot_cur;
    u8 pad208[0x330];
    u8 buf_idx;
    u8 stereo_mode;
} TitleOptToggleGameHiView;
typedef struct {
    u8 pad0[0x204];
    s32 ot_cur;
    u8 pad208[0x330];
    u8 buf_idx;
} TitleExtraDrawGameHiView;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad03[7];
    s16 clut;
    u8 pad0C[8];
} Poly20;
typedef struct {
    Poly20 p[2];
} PolyPair;
typedef struct {
    u8 pad0[0x6];
    u8 cursor_idx;
    u8 pulse_val;
    u8 pad8[0x14];
    PolyPair items[64];
} Ovl03Work;
typedef struct { u8 pad[0x18204]; s32 ot_cur; } TitleBannerGameView;
typedef struct { u8 pad[0x204]; s32 ot_cur; } TitleBannerGameHiView;
typedef struct { u8 pad0[0x1C]; s8 r; s8 g; s8 b; u8 pad1F[7]; s16 depth; } PolyItem;
typedef struct {
    u8 pad_00[0x1C];
    s8 r;
    s8 g;
    s8 b;
    u8 pad_1F[7];
    s16 depth;
    F5_PTR_CELL(s32) tex_info;
} TitleBannerSlot;
typedef struct { u8 pad0[0x6E0]; PolyItem items[5]; F5_PTR_CELL(s32) banner_tex_info; } TitleBannerWorkView;
typedef struct {
    u8 pad0[0x1C];
    u8 r;
    u8 g;
    u8 b;
    u8 pad1F[9];
} TitlePromptWorkSlot;
typedef struct {
    u8 pad0[0x204];
    s32 ot_cur;
} TitlePromptGameHiView;
typedef struct {
    u8 pad[0x18204];
    s32 ot_cur;
} TitleBackdropGameView;
typedef struct {
    u8 pad00[0x18204];
    s32 ot_cur;
} TitleLogoGameView;
typedef struct {
    u8 pad00[0x14];
    s16 flash_alpha;
    s16 logo_y_ofs;
    s32 logo_drop_timer;
    u8 pad1C[0x7A8];
    u8 logo_spr0[6];
    s16 logo_spr0_y;
    u8 pad7CC[0x20];
    u8 logo_spr1[6];
    s16 logo_spr1_y;
    u8 pad7F4[0x20];
    u8 logo_spr2[6];
    s16 logo_spr2_y;
} TitleLogoWorkView;
typedef struct {
    u8 pad[0x18204];
    s32 ot_cur;
} TitleSubtitleGameView;
typedef struct { u8 pad[0x18204]; s32 ot_cur; } TitleFlashGameView;
typedef struct { u8 pad0[4]; u8 r, g, b; u8 pad7[0x1D]; u8 r2, g2, b2; u8 pad27; } TitleFlashOverlayPoly;
typedef struct { u8 pad0[0x14]; s16 flash_alpha; } TitleFlashWorkView;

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
extern F5_FPTR_CELL(k_title_extra_substate_tbl_PcFn) k_title_extra_substate_tbl[];
extern Rect16 g_title_extra_curtain_rects[2];
extern Entry k_title_sprite_defs[];
extern s32 g_title_menu_tex_info;
extern u16 k_title_char_menu_spr_offsets[3];
extern u16 k_title_rand_menu_spr_offsets[];
extern TitleViolenceSaveHiView g_game_state_save_hi;
extern u16 k_title_violence_spr_offsets[];
extern TitleBloodSprite k_title_blood_menu_sprite_init;
extern u16 k_title_blood_spr_offsets[4];
extern s32 g_title_backdrop_ui_sprite;
extern s32 g_title_subtitle_sprite;
extern TitleFlashOverlayPoly g_title_flash_overlay_poly;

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
extern F5_PTR_CELL(void) g_title_sprite_def_ptr;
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

    switch (((Ovl03State *)g_title_work)->menu_step) {
    case TITLE_SUBMENU_INIT:
        g_title_char_menu_cursor = 0;
        ((Ovl03State *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
        ((Ovl03State *)g_title_work)->pulse_dir = 2;
        ((Ovl03State *)g_title_work)->fade_step = 0;
        ((Ovl03State *)g_title_work)->fade_in_rgb = 0;
        ((Ovl03State *)g_title_work)->pulse_val = 0;
        g_title_rand_menu_closing = 0;
        ((Ovl03State *)g_title_work)->menu_step = 1;
    case TITLE_SUBMENU_FADE_IN:
        ((Ovl03State *)g_title_work)->fade_out_rgb -= TITLE_FADE_STEP_RGB;
        ((Ovl03State *)g_title_work)->fade_step++;
        ((Ovl03State *)g_title_work)->fade_in_rgb += TITLE_FADE_STEP_RGB;
        if (((Ovl03State *)g_title_work)->fade_step == 8) {
            ((Ovl03State *)g_title_work)->fade_out_rgb = 0;
            ((Ovl03State *)g_title_work)->fade_in_rgb = TITLE_RGB_FULL;
            ((Ovl03State *)g_title_work)->menu_step++;
        }
        break;
    case TITLE_SUBMENU_INPUT:
        if (((GameState *)g_game_state)->pad_repeat & TITLE_PAD_DOWN) {
            if (((Ovl03State *)g_title_work)->cursor_idx == 0) {
                ((Ovl03State *)g_title_work)->cursor_idx++;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (((GameState *)g_game_state)->pad_repeat & TITLE_PAD_UP) {
            if (((Ovl03State *)g_title_work)->cursor_idx != 0) {
                ((Ovl03State *)g_title_work)->cursor_idx--;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (((Ovl03State *)g_title_work)->cursor_idx == 0) {
            if ((((GameState *)g_game_state)->pad_repeat & TITLE_PAD_LEFT) && g_title_char_menu_cursor != 0) {
                g_title_char_menu_cursor--;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
            if (((GameState *)g_game_state)->pad_repeat & TITLE_PAD_RIGHT) {
                if (g_title_char_menu_cursor == 0) {
                    g_title_char_menu_cursor = 1;
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                }
            }
        }
        ((Ovl03State *)g_title_work)->pulse_val += ((Ovl03State *)g_title_work)->pulse_dir;
        if (((Ovl03State *)g_title_work)->pulse_val == 0 || ((Ovl03State *)g_title_work)->pulse_val >= TITLE_PULSE_UPPER_LIMIT) {
            ((Ovl03State *)g_title_work)->pulse_dir *= -1;
        }
        if (((GameState *)g_game_state)->pad_trg & TITLE_PAD_CANCEL) {
            sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
            ((Ovl03State *)g_title_work)->menu_step = 3;
        }
        if ((((GameState *)g_game_state)->pad_trg & TITLE_PAD_CONFIRM) || (((GameState *)g_game_state)->pad_held & TITLE_PAD_START)) {
            if (((Ovl03State *)g_title_work)->cursor_idx == 1) {
                sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                ((Ovl03State *)g_title_work)->menu_step = 3;
                ((Ovl03State *)g_title_work)->sub_choice = 0;
            } else {
                ((Ovl03State *)g_title_work)->confirm_flag = 1;
                ((Ovl03State *)g_title_work)->menu_mode = 4;
                ((GameState *)g_game_state)->opt_flags &= BIT_MASK_4;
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
                    ((GameState *)g_game_state)->opt_flags |= n << 4;
                }
                sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
            }
        }
        break;
    case TITLE_SUBMENU_FADE_OUT:
        g_title_rand_menu_closing = 1;
        ((Ovl03State *)g_title_work)->pulse_val = 0;
        ((Ovl03State *)g_title_work)->fade_out_rgb += TITLE_FADE_STEP_RGB;
        ((Ovl03State *)g_title_work)->fade_in_rgb -= TITLE_FADE_STEP_RGB;
        ((Ovl03State *)g_title_work)->fade_step--;
        if (((Ovl03State *)g_title_work)->fade_step == 0) {
            ((Ovl03State *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
            ((Ovl03State *)g_title_work)->fade_in_rgb = 0;
            ((Ovl03State *)g_title_work)->cursor_idx = 1;
            ((Ovl03State *)g_title_work)->menu_mode = 0;
            ((Ovl03State *)g_title_work)->menu_step = 0;
        }
        break;
    }
    title_draw_randomizer_menu(((Ovl03State *)g_title_work)->cursor_idx);
    title_draw_main_menu(1, 1, TITLE_SLIDE_DIST_STD, g_title_rand_menu_closing);
}

void title_menu_violence(void) {

    switch (((TitleViolenceWorkView *)g_title_work)->menu_step) {
    case TITLE_SUBMENU_INIT:
        ((TitleViolenceWorkView *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
        ((TitleViolenceWorkView *)g_title_work)->pulse_dir = 2;
        ((TitleViolenceWorkView *)g_title_work)->fade_step = 0;
        ((TitleViolenceWorkView *)g_title_work)->fade_in_rgb = 0;
        ((TitleViolenceWorkView *)g_title_work)->pulse_val = 0;
        g_title_violence_menu_closing = 0;
        ((TitleViolenceWorkView *)g_title_work)->menu_step = 1;
        ((TitleViolenceGameView *)g_game_state)->s20000.opt_flags &= ~TITLE_OPT_VIOLENCE_MASK;
    case TITLE_SUBMENU_FADE_IN:
        ((TitleViolenceWorkView *)g_title_work)->fade_out_rgb -= TITLE_FADE_STEP_RGB;
        ((TitleViolenceWorkView *)g_title_work)->fade_step++;
        ((TitleViolenceWorkView *)g_title_work)->fade_in_rgb += TITLE_FADE_STEP_RGB;
        if (((TitleViolenceWorkView *)g_title_work)->fade_step == 8) {
            ((TitleViolenceWorkView *)g_title_work)->fade_out_rgb = 0;
            ((TitleViolenceWorkView *)g_title_work)->fade_in_rgb = TITLE_RGB_FULL;
            ((TitleViolenceWorkView *)g_title_work)->menu_step++;
        }
        break;
    case TITLE_SUBMENU_INPUT:
        if (((TitleViolenceGameView *)g_game_state)->s18000.pad_repeat & TITLE_PAD_DOWN) {
            if (((TitleViolenceWorkView *)g_title_work)->cursor_idx == 0) {
                ((TitleViolenceWorkView *)g_title_work)->cursor_idx++;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (((TitleViolenceGameView *)g_game_state)->s18000.pad_repeat & TITLE_PAD_UP) {
            if (((TitleViolenceWorkView *)g_title_work)->cursor_idx != 0) {
                ((TitleViolenceWorkView *)g_title_work)->cursor_idx--;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (((TitleViolenceWorkView *)g_title_work)->cursor_idx == 0) {
            if ((((TitleViolenceGameView *)g_game_state)->s18000.pad_repeat & TITLE_PAD_LEFT) && ((((TitleViolenceGameView *)g_game_state)->s20000.opt_flags & TITLE_OPT_VIOLENCE_MASK) != 0)) {
                ((TitleViolenceGameView *)g_game_state)->s20000.opt_flags = (((TitleViolenceGameView *)g_game_state)->s20000.opt_flags & ~TITLE_OPT_VIOLENCE_MASK) | ((((TitleViolenceGameView *)g_game_state)->s20000.opt_flags & TITLE_OPT_VIOLENCE_MASK) - 4);
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
            if ((((TitleViolenceGameView *)g_game_state)->s18000.pad_repeat & TITLE_PAD_RIGHT) && (((u32)(((TitleViolenceGameView *)g_game_state)->s20000.opt_flags & TITLE_OPT_VIOLENCE_MASK) >> 2) < 2U)) {
                ((TitleViolenceGameView *)g_game_state)->s20000.opt_flags = (((TitleViolenceGameView *)g_game_state)->s20000.opt_flags & ~TITLE_OPT_VIOLENCE_MASK) | ((((u32)(((TitleViolenceGameView *)g_game_state)->s20000.opt_flags & TITLE_OPT_VIOLENCE_MASK) >> 2) + 1) << 2);
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        ((TitleViolenceWorkView *)g_title_work)->pulse_val += ((TitleViolenceWorkView *)g_title_work)->pulse_dir;
        if ((u8)(((TitleViolenceWorkView *)g_title_work)->pulse_val - 1) >= TITLE_PULSE_MAX) {
            ((TitleViolenceWorkView *)g_title_work)->pulse_dir *= -1;
        }
        if (((TitleViolenceGameView *)g_game_state)->s18000.pad_trg & TITLE_PAD_CANCEL) {
            sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
            ((TitleViolenceWorkView *)g_title_work)->menu_step = 3;
        }
        if ((((TitleViolenceGameView *)g_game_state)->s18000.pad_trg & TITLE_PAD_CONFIRM) || (((TitleViolenceGameView *)g_game_state)->s18000.pad_held & TITLE_PAD_START)) {
            if (((TitleViolenceWorkView *)g_title_work)->cursor_idx == 1) {
                sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                ((TitleViolenceWorkView *)g_title_work)->menu_step = 3;
                ((TitleViolenceWorkView *)g_title_work)->sub_choice = 0;
            } else {
                ((TitleViolenceWorkView *)g_title_work)->confirm_flag = 1;
                ((TitleViolenceWorkView *)g_title_work)->menu_mode = 5;
                sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
            }
        }
        break;
    case TITLE_SUBMENU_FADE_OUT:
        g_title_violence_menu_closing = 1;
        ((TitleViolenceWorkView *)g_title_work)->pulse_val = 0;
        ((TitleViolenceWorkView *)g_title_work)->fade_out_rgb += TITLE_FADE_STEP_RGB;
        ((TitleViolenceWorkView *)g_title_work)->fade_in_rgb -= TITLE_FADE_STEP_RGB;
        ((TitleViolenceWorkView *)g_title_work)->fade_step--;
        if (((TitleViolenceWorkView *)g_title_work)->fade_step == 0) {
            ((TitleViolenceWorkView *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
            ((TitleViolenceWorkView *)g_title_work)->fade_in_rgb = 0;
            ((TitleViolenceWorkView *)g_title_work)->cursor_idx = 1;
            ((TitleViolenceWorkView *)g_title_work)->menu_mode = 0;
            ((TitleViolenceWorkView *)g_title_work)->menu_step = 0;
        }
        break;
    }
    title_draw_violence_menu(((TitleViolenceWorkView *)g_title_work)->cursor_idx);
    title_draw_main_menu(1, 1, TITLE_SLIDE_DIST_STD, g_title_violence_menu_closing);
}

void title_menu_blood_color(void) {

    switch (((TitleBloodWorkView *)g_title_work)->menu_step) {
    case TITLE_SUBMENU_INIT:
        ((TitleBloodWorkView *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
        ((TitleBloodWorkView *)g_title_work)->pulse_dir = 2;
        ((TitleBloodWorkView *)g_title_work)->fade_step = 0;
        ((TitleBloodWorkView *)g_title_work)->fade_in_rgb = 0;
        ((TitleBloodWorkView *)g_title_work)->pulse_val = 0;
        g_title_blood_menu_closing = 0;
        ((TitleBloodWorkView *)g_title_work)->menu_step = 1;
        ((TitleBloodGameView *)g_game_state)->s20000.opt_flags &= TITLE_OPT_BLOOD_CLEAR_MASK;
        /* fallthrough */
    case TITLE_SUBMENU_FADE_IN:
        ((TitleBloodWorkView *)g_title_work)->fade_out_rgb -= TITLE_FADE_STEP_RGB;
        ((TitleBloodWorkView *)g_title_work)->fade_step++;
        ((TitleBloodWorkView *)g_title_work)->fade_in_rgb += TITLE_FADE_STEP_RGB;
        if (((TitleBloodWorkView *)g_title_work)->fade_step == 8) {
            ((TitleBloodWorkView *)g_title_work)->fade_out_rgb = 0;
            ((TitleBloodWorkView *)g_title_work)->fade_in_rgb = TITLE_RGB_FULL;
            ((TitleBloodWorkView *)g_title_work)->menu_step++;
        }
        break;
    case TITLE_SUBMENU_INPUT:
        if (((TitleBloodGameView *)g_game_state)->s18000.pad_repeat & TITLE_PAD_DOWN) {
            if (((TitleBloodWorkView *)g_title_work)->cursor_idx == 0) {
                ((TitleBloodWorkView *)g_title_work)->cursor_idx++;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (((TitleBloodGameView *)g_game_state)->s18000.pad_repeat & TITLE_PAD_UP) {
            if (((TitleBloodWorkView *)g_title_work)->cursor_idx != 0) {
                ((TitleBloodWorkView *)g_title_work)->cursor_idx--;
                sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (((TitleBloodWorkView *)g_title_work)->cursor_idx == 0) {
            if (((TitleBloodGameView *)g_game_state)->s18000.pad_repeat & TITLE_PAD_LEFT) {
                s32 v = ((TitleBloodGameView *)g_game_state)->s20000.opt_flags & 3;
                if (v != 0) {
                    ((TitleBloodGameView *)g_game_state)->s20000.opt_flags = (((TitleBloodGameView *)g_game_state)->s20000.opt_flags & TITLE_OPT_BLOOD_CLEAR_MASK) | (v - 1);
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                }
            }
            if (((TitleBloodGameView *)g_game_state)->s18000.pad_repeat & TITLE_PAD_RIGHT) {
                u32 v = ((TitleBloodGameView *)g_game_state)->s20000.opt_flags & 3;
                if (v < 2U) {
                    ((TitleBloodGameView *)g_game_state)->s20000.opt_flags = (((TitleBloodGameView *)g_game_state)->s20000.opt_flags & TITLE_OPT_BLOOD_CLEAR_MASK) | (v + 1);
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                }
            }
        }
        ((TitleBloodWorkView *)g_title_work)->pulse_val += ((TitleBloodWorkView *)g_title_work)->pulse_dir;
        if (((TitleBloodWorkView *)g_title_work)->pulse_val == 0 || ((TitleBloodWorkView *)g_title_work)->pulse_val > TITLE_PULSE_MAX) {
            ((TitleBloodWorkView *)g_title_work)->pulse_dir *= -1;
        }
        if (((TitleBloodGameView *)g_game_state)->s18000.pad_trg & TITLE_PAD_CANCEL) {
            sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
            ((TitleBloodWorkView *)g_title_work)->menu_step = 3;
        }
        if ((((TitleBloodGameView *)g_game_state)->s18000.pad_trg & TITLE_PAD_CONFIRM) || (((TitleBloodGameView *)g_game_state)->s18000.pad_held & TITLE_PAD_START)) {
            if (((TitleBloodWorkView *)g_title_work)->cursor_idx == 1) {
                sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                ((TitleBloodWorkView *)g_title_work)->menu_step = 3;
                ((TitleBloodWorkView *)g_title_work)->sub_choice = 0;
            } else {
                ((TitleBloodGameView *)g_game_state)->s18000.sys_flags |= TITLE_SYS_FLG_EXTRA_ACTIVE;
                if (((TitleBloodWorkView *)g_title_work)->sub_choice == 1) {
                    ((TitleBloodGameView *)g_game_state)->s18000.sys_flags |= TITLE_SYS_FLG_BLOOD_SET;
                }
                ((TitleBloodWorkView *)g_title_work)->confirm_flag = 1;
                ((TitleBloodWorkView *)g_title_work)->menu_mode = 6;
                ((TitleBloodGameView *)g_game_state)->blood_mode_hi = k_title_blood_mode_hi_tbl[((TitleBloodGameView *)g_game_state)->s20000.opt_flags & 3];
                ((TitleBloodGameView *)g_game_state)->blood_mode_lo = k_title_blood_mode_lo_tbl[((TitleBloodGameView *)g_game_state)->s20000.opt_flags & 3];
            }
        }
        break;
    case TITLE_SUBMENU_FADE_OUT:
        g_title_blood_menu_closing = 1;
        ((TitleBloodWorkView *)g_title_work)->pulse_val = 0;
        ((TitleBloodWorkView *)g_title_work)->fade_out_rgb += TITLE_FADE_STEP_RGB;
        ((TitleBloodWorkView *)g_title_work)->fade_in_rgb -= TITLE_FADE_STEP_RGB;
        ((TitleBloodWorkView *)g_title_work)->fade_step--;
        if (((TitleBloodWorkView *)g_title_work)->fade_step == 0) {
            ((TitleBloodWorkView *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
            ((TitleBloodWorkView *)g_title_work)->fade_in_rgb = 0;
            ((TitleBloodWorkView *)g_title_work)->cursor_idx = 1;
            ((TitleBloodWorkView *)g_title_work)->menu_mode = 0;
            ((TitleBloodWorkView *)g_title_work)->menu_step = 0;
        }
        break;
    }
    title_draw_blood_color_menu(((TitleBloodWorkView *)g_title_work)->cursor_idx);
    title_draw_main_menu(1, 1, TITLE_SLIDE_DIST_STD, g_title_blood_menu_closing);
}

void title_menu_option_toggle(void) {

    switch (((MenuState *)g_title_work)->menu_step) {
        case TITLE_SUBMENU_INIT:
            ((MenuState *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
            ((MenuState *)g_title_work)->pulse_dir = 2;
            ((MenuState *)g_title_work)->fade_step = 0;
            ((MenuState *)g_title_work)->fade_in_rgb = 0;
            ((MenuState *)g_title_work)->pulse_val = 0;
            g_title_opt_toggle_closing = 0;
            ((MenuState *)g_title_work)->menu_step = 1;
        case TITLE_SUBMENU_FADE_IN:
            ((MenuState *)g_title_work)->fade_out_rgb -= TITLE_FADE_STEP_RGB;
            ((MenuState *)g_title_work)->fade_step++;
            ((MenuState *)g_title_work)->fade_in_rgb += TITLE_FADE_STEP_RGB;
            if (((MenuState *)g_title_work)->fade_step == 8) {
                ((MenuState *)g_title_work)->fade_out_rgb = 0;
                ((MenuState *)g_title_work)->fade_in_rgb = TITLE_RGB_FULL;
                ((MenuState *)g_title_work)->menu_step++;
            }
            break;
        case TITLE_SUBMENU_INPUT:
            if (((GState *)g_game_state)->pad_repeat & TITLE_PAD_DOWN) {
                if (((MenuState *)g_title_work)->cursor_idx == 0) {
                    ((MenuState *)g_title_work)->cursor_idx++;
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                }
            }
            if (((GState *)g_game_state)->pad_repeat & TITLE_PAD_UP) {
                if (((MenuState *)g_title_work)->cursor_idx != 0) {
                    ((MenuState *)g_title_work)->cursor_idx--;
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                }
            }
            if (((MenuState *)g_title_work)->cursor_idx == 0) {
                if (((GState *)g_game_state)->pad_repeat & TITLE_PAD_LEFT) {
                    if (((GState *)g_game_state)->stereo_mode != 0) {
                        ((GState *)g_game_state)->stereo_mode = 0;
                        sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                    }
                }
                if (((GState *)g_game_state)->pad_repeat & TITLE_PAD_RIGHT) {
                    if (((GState *)g_game_state)->stereo_mode == 0) {
                        ((GState *)g_game_state)->stereo_mode = 1;
                        sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                    }
                }
            }
            ((MenuState *)g_title_work)->pulse_val += ((MenuState *)g_title_work)->pulse_dir;
            if ((u8)(((MenuState *)g_title_work)->pulse_val - 1) >= TITLE_PULSE_MAX) {
                ((MenuState *)g_title_work)->pulse_dir *= -1;
            }
            if (((GState *)g_game_state)->pad_trg & TITLE_PAD_CANCEL) {
                sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                ((MenuState *)g_title_work)->menu_step = 3;
                ((GState *)g_game_state)->stereo_mode = ((MenuState *)g_title_work)->saved_stereo_mode;
            }
            if ((((GState *)g_game_state)->pad_trg & TITLE_PAD_CONFIRM) || (((GState *)g_game_state)->pad_held & TITLE_PAD_START)) {
                bgm_ctrl_set_stereo_mode(((GState *)g_game_state)->stereo_mode);
                if (((MenuState *)g_title_work)->cursor_idx == 0) {
                    sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
                } else {
                    sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                }
                ((MenuState *)g_title_work)->menu_step = 3;
            }
            break;
        case TITLE_SUBMENU_FADE_OUT:
            ((MenuState *)g_title_work)->pulse_val = 0;
            g_title_opt_toggle_closing = 1;
            ((MenuState *)g_title_work)->fade_out_rgb += TITLE_FADE_STEP_RGB;
            ((MenuState *)g_title_work)->fade_in_rgb -= TITLE_FADE_STEP_RGB;
            ((MenuState *)g_title_work)->fade_step--;
            if (((MenuState *)g_title_work)->fade_step == 0) {
                ((MenuState *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
                ((MenuState *)g_title_work)->fade_in_rgb = 0;
                ((MenuState *)g_title_work)->cursor_idx = 2;
                ((MenuState *)g_title_work)->menu_mode = 0;
                ((MenuState *)g_title_work)->menu_step = 0;
            }
            break;
    }
    title_draw_option_toggle_menu(((MenuState *)g_title_work)->cursor_idx);
    title_draw_main_menu(2, 2, TITLE_SLIDE_DIST_OPT, g_title_opt_toggle_closing);
}

void title_substate_load_game(void) {

    s32 blood_idx;
    s32 sys_flags;
    s32 *tbl;

    ((TitleLoadGameView *)g_game_state)->sys_flags |= TITLE_SYS_FLG_LOAD_OVL;
    g_screen_fade_ctrl[SCREEN_FADE_CTRL_PAUSE_IDX] = 0;
    mode_ovl_load_and_spawn(1, 2);
    task_sleep(1);
    g_screen_fade_ctrl[SCREEN_FADE_CTRL_PAUSE_IDX] = 1;
    tbl = k_title_blood_mode_hi_tbl;
    blood_idx = ((TitleLoadGameView *)g_game_state)->opt_flags & 3;
    ((TitleLoadGameView *)g_game_state)->blood_mode_hi = tbl[blood_idx];
    ((TitleLoadGameView *)g_game_state)->blood_mode_lo = k_title_blood_mode_lo_tbl[blood_idx];
    sys_flags = ((TitleLoadGameView *)g_game_state)->sys_flags;
    if (sys_flags & TITLE_SYS_FLG_LOAD_OVL) {
        ((TitleLoadGameView *)g_game_state)->sys_flags = sys_flags & ~TITLE_SYS_FLG_LOAD_OVL;
        if (sys_flags & 8) {
            g_title_work[0] = 3;
        } else {
            title_load_main_graphics();
            g_title_work[0] = 1;
        }
    } else {
        ((TitleLoadGameView *)g_game_state)->sys_flags = sys_flags & TITLE_SYS_FLG_EXTRA_CLR;
        g_title_substate = 3;
    }
}

void title_substate_options(void) {

    ((TitleOptionsGameView *)g_game_state)->sys_flags |= TITLE_SYS_FLG_OPTIONS;
    mode_ovl_load_and_spawn(1, 4);
    task_sleep(1);
    g_pause_disable_flag = 1;
    ((TitleOptionsGameView *)g_game_state)->sys_flags &= TITLE_SYS_FLG_OPTIONS_CLR;
    title_load_main_graphics();
    g_title_work[0] = 1;
}

void title_substate_noop(void) {

}

void title_state_init_extra(void) {

    g_screen_overlay_mode = 0;
    if (((TitleInitExtraGameView *)g_game_state)->sys_flags & 1) {
        bgm_ctrl_load_player_se_bank(TITLE_SE_BANK_EXTRA_A, 0);
        prim_load_rom_tex(F5_PTR(void, g_title_tex_heap_cursor), &g_title_extra_tex_info, TITLE_ROM_EXTRA_TEX_A, 1);
    } else {
        bgm_ctrl_load_player_se_bank(TITLE_SE_BANK_EXTRA_B, 0);
        prim_load_rom_tex(F5_PTR(void, g_title_tex_heap_cursor), &g_title_extra_tex_info, TITLE_ROM_EXTRA_TEX_B, 1);
    }
    g_pause_disable_flag = 1;
    fade_start_channel(TITLE_FADE_CH_EXTRA, 0, 7, 0);
    fade_set_channel_rect(3, TITLE_FADE_RECT_EXTRA_MASK, 0, NULL);
    main_queue_video_mode(0);
    if (((TitleInitExtraGameView *)g_game_state)->sys_flags & 1) {
        main_queue_bg_image(TITLE_ROM_EXTRA_BG_A);
    } else {
        main_queue_bg_image(TITLE_ROM_EXTRA_BG_B);
    }
    title_init_sprites();
    ((TitleInitExtraWorkView *)g_title_work)->pulse_dir = 2;
    ((TitleInitExtraWorkView *)g_title_work)->cursor_idx = 0;
    ((TitleInitExtraWorkView *)g_title_work)->curtain_step = 0;
    ((TitleInitExtraWorkView *)g_title_work)->curtain_alpha = 0;
    ((TitleInitExtraWorkView *)g_title_work)->pulse_val = 0;
    ((TitleInitExtraWorkView *)g_title_work)->extra_substate = 0;
    ((TitleInitExtraWorkView *)g_title_work)->menu_mode = 0;
    ((TitleInitExtraWorkView *)g_title_work)->menu_step = 0;
    ((TitleInitExtraWorkView *)g_title_work)->fade_out_rgb = 0;
    ((TitleInitExtraWorkView *)g_title_work)->fade_in_rgb = 0;
    ((TitleInitExtraWorkView *)g_title_work)->logo_y_ofs = RE2_SCREEN_HEIGHT;
    ((TitleInitExtraWorkView *)g_title_work)->flash_alpha = 0;
    ((TitleInitExtraWorkView *)g_title_work)->logo_drop_timer = -1;
    ((TitleInitExtraWorkView *)g_title_work)->main_state++;
    fade_set_bg_clear_mode(0, 0);
    fade_stop_channel(0);
}

s32 title_state_run_extra(void) {
    return F5_FPTR_GET(k_title_extra_substate_tbl[g_title_substate], k_title_extra_substate_tbl_PcFn)();
}

void title_extra_fade_in(void) {

    fade_set_channel_rect(3, TITLE_FADE_RECT_EXTRA_MASK, 0, NULL);
    switch (((TitleExtraFadeWorkView *)g_title_work)->menu_mode) {
    case TITLE_EXTRA_FADE_BG:
        ((TitleExtraFadeWorkView *)g_title_work)->fade_out_rgb += 2;
        title_draw_extra_banner(0, ((TitleExtraFadeWorkView *)g_title_work)->fade_out_rgb, 0);
        if ((s8)((TitleExtraFadeWorkView *)g_title_work)->fade_out_rgb < 0) {
            ((TitleExtraFadeWorkView *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
            ((TitleExtraFadeWorkView *)g_title_work)->menu_mode++;
        }
        break;
    case TITLE_EXTRA_FADE_BANNER:
        ((TitleExtraFadeWorkView *)g_title_work)->fade_in_rgb++;
        title_draw_extra_banner(((TitleExtraFadeWorkView *)g_title_work)->fade_in_rgb, TITLE_RGB_FULL, 0);
        if ((s8)((TitleExtraFadeWorkView *)g_title_work)->fade_in_rgb < 0) {
            ((TitleExtraFadeWorkView *)g_title_work)->fade_in_rgb = TITLE_RGB_FULL;
            ((TitleExtraFadeWorkView *)g_title_work)->curtain_step = -TITLE_CURTAIN_STEP_SLOW;
            ((TitleExtraFadeWorkView *)g_title_work)->curtain_alpha = TITLE_CURTAIN_INIT_ALPHA;
            ((TitleExtraFadeWorkView *)g_title_work)->menu_mode++;
        }
        break;
    case TITLE_EXTRA_FADE_CURTAIN:
        title_draw_extra_banner(TITLE_RGB_FULL, TITLE_RGB_FULL, 0);
        ((TitleExtraFadeWorkView *)g_title_work)->curtain_alpha += ((TitleExtraFadeWorkView *)g_title_work)->curtain_step;
        fade_set_channel_rect(3, ((TitleExtraFadeWorkView *)g_title_work)->curtain_alpha, 0, NULL);
        if (fade_is_channel_done(3) != 0) {
            sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
            ((TitleExtraFadeWorkView *)g_title_work)->curtain_step = 0;
            ((TitleExtraFadeWorkView *)g_title_work)->curtain_alpha = -1;
            ((TitleExtraFadeWorkView *)g_title_work)->extra_substate = 1;
        }
        break;
    }
    if (((TitleExtraFadeGameView *)g_game_state)->pad_repeat & TITLE_PAD_SKIP_MASK) {
        sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
        ((TitleExtraFadeWorkView *)g_title_work)->curtain_step = -TITLE_CURTAIN_STEP_FAST;
        ((TitleExtraFadeWorkView *)g_title_work)->extra_substate++;
        if (((TitleExtraFadeWorkView *)g_title_work)->curtain_alpha == 0) {
            ((TitleExtraFadeWorkView *)g_title_work)->curtain_alpha = TITLE_CURTAIN_INIT_ALPHA;
        }
    }
}

void title_extra_menu_loop(void) {

    ((TitleExtraLoopWorkView *)g_title_work)->curtain_alpha += ((TitleExtraLoopWorkView *)g_title_work)->curtain_step;
    fade_set_channel_rect(3, ((TitleExtraLoopWorkView *)g_title_work)->curtain_alpha, 0, NULL);
    if (fade_is_channel_done(3)) {
        ((TitleExtraLoopWorkView *)g_title_work)->curtain_step = 0;
        ((TitleExtraLoopWorkView *)g_title_work)->curtain_alpha = -1;
    }

    if ((((TitleExtraLoopGameView *)g_game_state)->pad_trg & TITLE_PAD_CONFIRM) || (((TitleExtraLoopGameView *)g_game_state)->pad_held & TITLE_PAD_START)) {
        if (fade_is_channel_done(3)) {
            if (((TitleExtraLoopWorkView *)g_title_work)->cursor_idx == 0) {
                ((TitleExtraLoopWorkView *)g_title_work)->main_state = 2;
                ((TitleExtraLoopWorkView *)g_title_work)->extra_substate = 3;
                ((TitleExtraLoopGameView *)g_game_state)->sys_flags.w |= TITLE_SYS_FLG_EXTRA_ACTIVE;
                sndmgr_queue_sfx_3d(TITLE_SFX_START_EXTRA, NULL);
                fade_start_channel(TITLE_FADE_CH_BG, -TITLE_FADE_RATE_BG_OUT, 7, 1);
                while (!fade_is_channel_done(0)) {
                    title_draw_extra_banner(TITLE_RGB_FULL, TITLE_RGB_FULL, 1);
                    title_draw_extra_menu();
                    task_sleep(1);
                }
                fade_start_channel(TITLE_FADE_CH_MAIN, TITLE_FADE_RATE_SLOW, 7, 1);
            } else {
                ((TitleExtraLoopWorkView *)g_title_work)->main_state = 1;
                ((TitleExtraLoopGameView *)g_game_state)->opt_flags = 0;
                sndmgr_queue_sfx_3d(TITLE_SFX_CANCEL, NULL);
                ((TitleExtraLoopGameView *)g_game_state)->sys_flags.b.b3 = 0;
                ((TitleExtraLoopGameView *)g_game_state)->sys_flags.b.b0 = 0;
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
            if (((TitleExtraLoopWorkView *)g_title_work)->cursor_idx != 0) {
                bgm_ctrl_load_player_se_bank(TITLE_SE_BANK_DEFAULT, 0);
            }
            title_load_main_graphics();
            return;
        }
        ((TitleExtraLoopWorkView *)g_title_work)->curtain_step = -TITLE_CURTAIN_STEP_FAST;
    }

    ((TitleExtraLoopWorkView *)g_title_work)->pulse_val += ((TitleExtraLoopWorkView *)g_title_work)->pulse_dir;
    if (((TitleExtraLoopWorkView *)g_title_work)->pulse_val == 0 || ((TitleExtraLoopWorkView *)g_title_work)->pulse_val >= TITLE_PULSE_UPPER_LIMIT) {
        ((TitleExtraLoopWorkView *)g_title_work)->pulse_dir *= -1;
    }

    if ((((TitleExtraLoopGameView *)g_game_state)->pad_repeat & TITLE_PAD_UP) && ((TitleExtraLoopWorkView *)g_title_work)->cursor_idx == 1) {
        sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
        ((TitleExtraLoopWorkView *)g_title_work)->cursor_idx = 0;
    }
    if ((((TitleExtraLoopGameView *)g_game_state)->pad_repeat & TITLE_PAD_DOWN) && ((TitleExtraLoopWorkView *)g_title_work)->cursor_idx == 0) {
        sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
        ((TitleExtraLoopWorkView *)g_title_work)->cursor_idx = 1;
    }

    ((TitleExtraLoopWorkView *)g_title_work)->fade_out_rgb += TITLE_FADE_STEP_RGB;
    if ((s8)((TitleExtraLoopWorkView *)g_title_work)->fade_out_rgb < 0) {
        ((TitleExtraLoopWorkView *)g_title_work)->fade_out_rgb = TITLE_RGB_FULL;
    }
    ((TitleExtraLoopWorkView *)g_title_work)->fade_in_rgb += TITLE_FADE_STEP_RGB;
    if ((s8)((TitleExtraLoopWorkView *)g_title_work)->fade_in_rgb < 0) {
        ((TitleExtraLoopWorkView *)g_title_work)->fade_in_rgb = TITLE_RGB_FULL;
    }

    title_draw_extra_banner(((TitleExtraLoopWorkView *)g_title_work)->fade_in_rgb, ((TitleExtraLoopWorkView *)g_title_work)->fade_out_rgb, 0);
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
                if (sel == 0 && (((TitleExtraSelectGameHiView *)g_game_state_hi)->pad_repeat & TITLE_PAD_RIGHT)) {
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                    state = 2;
                }
                if (sel == 1 && (((TitleExtraSelectGameHiView *)g_game_state_hi)->pad_repeat & TITLE_PAD_LEFT)) {
                    sndmgr_queue_sfx_3d(TITLE_SFX_CURSOR_MOVE, NULL);
                    state = 3;
                }
                if ((((TitleExtraSelectGameHiView *)g_game_state_hi)->pad_trg & TITLE_PAD_CONFIRM) || (((TitleExtraSelectGameHiView *)g_game_state_hi)->pad_held & TITLE_PAD_START)) {
                    if (sel == 0) {
                        sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
                        mode = 1;
                    } else {
                        sndmgr_queue_sfx_3d(TITLE_SFX_CONFIRM, NULL);
                        mode = 2;
                    }
                    state = 4;
                }
                if (((TitleExtraSelectGameHiView *)g_game_state_hi)->pad_trg & TITLE_PAD_CANCEL) {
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
                        ((TitleExtraSelectGameHiView *)g_game_state_hi)->sys_flags |= 8;
                    case TITLE_EXTRA_EXIT_CANCEL:
                        task_resume(0);
                        task_exit();
                        break;
                    }
                }
                break;
            case TITLE_EXTRA_SEL_WAIT_RETURN:
                while (((TitleExtraSelectGameHiView *)g_game_state_hi)->sys_flags & TITLE_SYS_FLG_EXTRA_WAIT) {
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
                ((TitleExtraSelectGameHiView *)g_game_state_hi)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_tile(F5_PTR(void, ((TitleExtraSelectGameHiView *)g_game_state_hi)->ot_cur), &g_title_extra_curtain_rects[i]));
            }
            task_sleep(1);
    }
}

void title_init_sprites(void) {

    u32 i;
    u32 j;

    F5_PTR_SET(g_title_sprite_def_ptr, void, k_title_sprite_defs);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < TITLE_SPRITE_COUNT; j++) {
            Sprite *sp = &((Sprite (*)[2])g_title_menu_sprites)[j][i];
            sp->rgba.w = TITLE_RGB_NEUTRAL_PACKED;
            sp->rgba.b.b3 = 0;
            F5_PTR_SET(sp->tex_info, void, &g_title_menu_tex_info);
            sp->pos_x = F5_PTR_GET(g_title_sprite_def_ptr, Entry)[j].pos_x;
            sp->pos_y = F5_PTR_GET(g_title_sprite_def_ptr, Entry)[j].pos_y;
            sp->width = F5_PTR_GET(g_title_sprite_def_ptr, Entry)[j].width;
            sp->height = F5_PTR_GET(g_title_sprite_def_ptr, Entry)[j].height;
            sp->u0 = F5_PTR_GET(g_title_sprite_def_ptr, Entry)[j].u0;
            sp->v0 = F5_PTR_GET(g_title_sprite_def_ptr, Entry)[j].v0;
            if (j < TITLE_SPRITE_CLUT_ALT_START) {
                sp->clut = 0;
            } else if (j == TITLE_SPRITE_CLUT_SPEC_IDX) {
                sp->clut = TITLE_CLUT_SPECIAL;
            } else if (j >= TITLE_SPRITE_EXTRA_START) {
                F5_PTR_SET(sp->tex_info, void, &g_title_extra_tex_info);
                sp->clut = 0;
            } else {
                sp->clut = TITLE_CLUT_DIM;
            }
            prim_set_semi_trans_ft4(sp, F5_PTR_GET(g_title_sprite_def_ptr, Entry)[j].semi_trans);
        }
    }
    if (((TitleInitSprGameView *)g_game_state)->sys_flags & 1) {
        ((TitleInitSprWorkView *)g_title_work)->extra_opt0_x += TITLE_EXTRA_OPT_X_SHIFT;
        ((TitleInitSprWorkView *)g_title_work)->extra_opt1_x += TITLE_EXTRA_OPT_X_SHIFT;
        ((TitleInitSprWorkView *)g_title_work)->extra_opt0_y -= 4;
        ((TitleInitSprWorkView *)g_title_work)->extra_opt1_y -= 4;
    }
}

void title_draw_main_menu(s32 selected_idx, s32 slide_idx, s32 slide_dist, s32 is_closing) {

    u32 i, j;
    s32 t;

    prim_reset_rdp_cache();
    if (is_closing != 0) {
        t = ((Ovl03Dat *)g_title_work)->fade_step;
    } else {
        t = 8 - ((Ovl03Dat *)g_title_work)->fade_step;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            Spr40 *sp = &((Ovl03Dat *)g_title_work)->spr[(i + 1) * 2 + j];
            MenuTbl *mt = F5_PTR_GET(g_title_sprite_def_ptr, MenuTbl); u32 val = (i * 2 + j)[mt->items].pos_y;
            {
                u8 c80 = (u8)(TITLE_RGB_FULL | ((j << 1) & 1U));
                sp->s.b = c80;
                sp->s.g = c80;
                sp->s.r = c80;
            }
            sp->s.pos_y = val;
            if (((Ovl03Dat *)g_title_work)->fade_step != 0) {
                if ((s32)i == slide_idx) {
                    if (is_closing != 0) {
                        { u32 vt = val | ((val << 1) & 1U); if ((vt << 1) & 1U) { sp->s.pos_y = 0; } sp->s.pos_y = vt - ((u32)(slide_dist * t * t * t * t) >> 12); }
                    } else {
                        if ((F5_PTR_ADDR(sp) << 1) & 1U) { sp->s.pos_y = 0; }
                        sp->s.pos_y -= slide_dist - ((u32)(slide_dist * t * t * t * t) >> 12);
                    }
                } else {
                    u8 col = ((Ovl03Dat *)g_title_work)->fade_out_rgb;
                    sp->s.b = col;
                    sp->s.g = col;
                    sp->s.r = col;
                }
            }
            if ((s32)i == selected_idx) {
                if (((Ovl03Dat *)g_title_work)->fade_step == 8) {
                    if (j == 0) {
                        ((Ovl03Dat *)g_title_work)->spr[i * 2 + 2].half[((TitleMainDrawGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
                    } else {
                        { u32 k = j + 2; ((Ovl03Dat *)g_title_work)->spr[((i * 2) | ((F5_PTR_ADDR(sp) << 1) & 1U)) + k].half[((TitleMainDrawGameHiView *)g_game_state_hi)->buf_idx].clut = 0; }
                    }
                } else {
                    u8 col;
                    if (j == 0) {
                        ((Ovl03Dat *)g_title_work)->spr[i * 2 + 2].half[((TitleMainDrawGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
                    } else {
                        { u32 k = j + 2; ((Ovl03Dat *)g_title_work)->spr[((i * 2) | ((F5_PTR_ADDR(sp) << 1) & 1U)) + k].half[((TitleMainDrawGameHiView *)g_game_state_hi)->buf_idx].clut = 0; }
                    }
                    col = ((Ovl03Dat *)g_title_work)->pulse_val + TITLE_RGB_FULL;
                    sp->s.b = col;
                    sp->s.g = col;
                    sp->s.r = col;
                }
            } else {
                { u32 k = j + 2; ((Ovl03Dat *)g_title_work)->spr[((i * 2) | ((F5_PTR_ADDR(sp) << 1) & 1U)) + k].half[((TitleMainDrawGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM; }
            }
            ((TitleMainDrawGameHiView *)g_game_state_hi)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((TitleMainDrawGameHiView *)g_game_state_hi)->ot_cur), sp, 0, 0));
        }
    }
}

void title_draw_difficulty_menu(s32 cursor_idx) {

    u32 i, j;
    s32 sel;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; ) {
            u32 off = ((i + TITLE_SPR_DIFF_PAIR_BASE) * 2 + j) * sizeof(TitleDiffSprite) * 2;
            TitleDiffSprite *p;
            u8 col;
            do { p = (TitleDiffSprite *)((u8 *)&((Menu0C1C *)g_title_work)->sprites[0][0] + off); } while (0);
            col = ((Menu0C1C *)g_title_work)->fade_in_rgb;
            j++;
            p->b = col;
            p->g = col;
            p->r = col;
            if (((u32)j << 1) & 1U) { p->r = off; }
        }
    }
    for (j = 0; j < 1; j++) {
        if (cursor_idx == 0) {
            if (((Menu0C1C *)g_title_work)->sub_choice == 1) {
                ((Menu0C1C *)g_title_work)->sprites[TITLE_SPR_DIFF_EASY + j][((OtStruct *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((Menu0C1C *)g_title_work)->sprites[TITLE_SPR_DIFF_NORMAL][((OtStruct *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((Menu0C1C *)g_title_work)->sprites[TITLE_SPR_DIFF_NORMAL + j][((OtStruct *)g_game_state_hi)->buf_idx].clut = 0;
                }
                sel = 1;
            } else {
                ((Menu0C1C *)g_title_work)->sprites[TITLE_SPR_DIFF_NORMAL + j][((OtStruct *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((Menu0C1C *)g_title_work)->sprites[TITLE_SPR_DIFF_EASY][((OtStruct *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((Menu0C1C *)g_title_work)->sprites[TITLE_SPR_DIFF_EASY + j][((OtStruct *)g_game_state_hi)->buf_idx].clut = 0;
                }
                sel = 0;
            }
            ((Menu0C1C *)g_title_work)->sprites[TITLE_SPR_DIFF_EXIT + j][((OtStruct *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
        } else {
            ((Menu0C1C *)g_title_work)->sprites[TITLE_SPR_DIFF_EASY + j][((OtStruct *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((Menu0C1C *)g_title_work)->sprites[TITLE_SPR_DIFF_NORMAL + j][((OtStruct *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((Menu0C1C *)g_title_work)->sprites[TITLE_SPR_DIFF_EXIT][((OtStruct *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((Menu0C1C *)g_title_work)->sprites[TITLE_SPR_DIFF_EXIT + j][((OtStruct *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            sel = 2;
        }
    }
    {
        TitleDiffSprite *p;
        OtStruct *g;
        u32 k;
        u8 val;
        do { p = &((Menu0C1C *)g_title_work)->sprites[TITLE_SPR_DIFF_EASY + sel * 2][0]; } while (0);
        i = 0;
        g = ((OtStruct *)g_game_state_hi);
        do { val = ((Menu0C1C *)g_title_work)->fade_in_rgb + ((Menu0C1C *)g_title_work)->pulse_val; k = TITLE_SPR_DIFF_EASY; } while (0);
        p->b = val;
        p->g = val;
        p->r = val;
        if (((u32)cursor_idx << 1) & 1U) { p->r = cursor_idx; }
    loop3:
        for (j = 0; j < 1; ) {
            do {
                g->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, g->ot_cur), &((TitleDiffSprite (*)[2])g_title_menu_sprites)[k + j][0], 0, 0));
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

    TitleCharSprite *it;
    u32 i;
    u32 j;
    u32 sel;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            u8 val;
            it = &((Ovl03Data *)g_title_work)->items[k_title_char_menu_spr_offsets[i] + j][0];
            val = ((Ovl03Data *)g_title_work)->fade_in_rgb;
            it->b = val;
            it->g = val;
            it->r = val;
        }
    }
    for (j = 0; j < 1; j++) {
        if (cursor_idx == 0) {
            switch (g_title_char_menu_cursor) {
            case TITLE_CHAR_SEL_LEON:
                ((Ovl03Data *)g_title_work)->items[TITLE_SPR_CHAR_CLAIRE + j][((Ovl03Global *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((Ovl03Data *)g_title_work)->items[TITLE_SPR_CHAR_LEON][((Ovl03Global *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((Ovl03Data *)g_title_work)->items[TITLE_SPR_CHAR_LEON + j][((Ovl03Global *)g_game_state_hi)->buf_idx].clut = 0;
                }
                sel = 0;
                break;
            case TITLE_CHAR_SEL_CLAIRE:
                ((Ovl03Data *)g_title_work)->items[TITLE_SPR_CHAR_LEON + j][((Ovl03Global *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((Ovl03Data *)g_title_work)->items[TITLE_SPR_CHAR_CLAIRE][((Ovl03Global *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((Ovl03Data *)g_title_work)->items[TITLE_SPR_CHAR_CLAIRE + j][((Ovl03Global *)g_game_state_hi)->buf_idx].clut = 0;
                }
                sel = 2;
                break;
            }
            ((Ovl03Data *)g_title_work)->items[TITLE_SPR_CHAR_EXIT + j][((Ovl03Global *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
        } else {
            ((Ovl03Data *)g_title_work)->items[TITLE_SPR_CHAR_LEON + j][((Ovl03Global *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((Ovl03Data *)g_title_work)->items[TITLE_SPR_CHAR_CLAIRE + j][((Ovl03Global *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((Ovl03Data *)g_title_work)->items[TITLE_SPR_CHAR_EXIT][((Ovl03Global *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((Ovl03Data *)g_title_work)->items[TITLE_SPR_CHAR_EXIT + j][((Ovl03Global *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            sel = 4;
        }
    }
    i = 0;
    {
        u32 idx = k_title_char_menu_spr_offsets[sel >> 1];
        Ovl03Global *g = ((Ovl03Global *)g_game_state_hi);
        u8 val;
        it = &((Ovl03Data *)g_title_work)->items[idx][0];
        val = ((Ovl03Data *)g_title_work)->fade_in_rgb + ((Ovl03Data *)g_title_work)->pulse_val;
        it->b = val;
        it->g = val;
        it->r = val;
    loop3:
        for (j = 0; j < 1; ) {
            do {
                g->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, g->ot_cur), &((Ovl03Data *)g_title_work)->items[k_title_char_menu_spr_offsets[i] + j][0], 0, 0));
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
    Sprite40 *sp;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            sp = &((TitleRandDrawWorkView *)g_title_work)->spr[k_title_rand_menu_spr_offsets[i] + j];
            c = ((TitleRandDrawWorkView *)g_title_work)->fade_in_rgb;
            sp->pkt[0].b = c;
            sp->pkt[0].g = c;
            sp->pkt[0].r = c;
        }
    }

    for (j = 0; j < 1; j++) {
        if (cursor_idx == 0) {
            switch (g_title_char_menu_cursor) {
            case TITLE_RAND_SEL_OFF:
                ((TitleRandDrawWorkView *)g_title_work)->spr[TITLE_SPR_RAND_ON + j].pkt[((TitleRandDrawGameHiView *)g_game_state_hi)->buf_idx].x0 = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((TitleRandDrawWorkView *)g_title_work)->spr[TITLE_SPR_RAND_OFF].pkt[((TitleRandDrawGameHiView *)g_game_state_hi)->buf_idx].x0 = 0;
                } else {
                    ((TitleRandDrawWorkView *)g_title_work)->spr[TITLE_SPR_RAND_OFF + j].pkt[((TitleRandDrawGameHiView *)g_game_state_hi)->buf_idx].x0 = 0;
                }
                sel = 0;
                break;
            case TITLE_RAND_SEL_ON:
                ((TitleRandDrawWorkView *)g_title_work)->spr[TITLE_SPR_RAND_OFF + j].pkt[((TitleRandDrawGameHiView *)g_game_state_hi)->buf_idx].x0 = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((TitleRandDrawWorkView *)g_title_work)->spr[TITLE_SPR_RAND_ON].pkt[((TitleRandDrawGameHiView *)g_game_state_hi)->buf_idx].x0 = 0;
                } else {
                    ((TitleRandDrawWorkView *)g_title_work)->spr[TITLE_SPR_RAND_ON + j].pkt[((TitleRandDrawGameHiView *)g_game_state_hi)->buf_idx].x0 = 0;
                }
                sel = 2;
                break;
            }
            ((TitleRandDrawWorkView *)g_title_work)->spr[TITLE_SPR_RAND_EXIT + j].pkt[((TitleRandDrawGameHiView *)g_game_state_hi)->buf_idx].x0 = TITLE_CLUT_DIM;
        } else {
            ((TitleRandDrawWorkView *)g_title_work)->spr[TITLE_SPR_RAND_OFF + j].pkt[((TitleRandDrawGameHiView *)g_game_state_hi)->buf_idx].x0 = TITLE_CLUT_DIM;
            ((TitleRandDrawWorkView *)g_title_work)->spr[TITLE_SPR_RAND_ON + j].pkt[((TitleRandDrawGameHiView *)g_game_state_hi)->buf_idx].x0 = TITLE_CLUT_DIM;
            if (j == 0) {
                ((TitleRandDrawWorkView *)g_title_work)->spr[TITLE_SPR_RAND_EXIT].pkt[((TitleRandDrawGameHiView *)g_game_state_hi)->buf_idx].x0 = 0;
            } else {
                ((TitleRandDrawWorkView *)g_title_work)->spr[TITLE_SPR_RAND_EXIT + j].pkt[((TitleRandDrawGameHiView *)g_game_state_hi)->buf_idx].x0 = TITLE_CLUT_DIM;
            }
            sel = 4;
        }
    }

    sp = &((TitleRandDrawWorkView *)g_title_work)->spr[k_title_rand_menu_spr_offsets[sel >> 1]];
    c = ((TitleRandDrawWorkView *)g_title_work)->fade_in_rgb + ((TitleRandDrawWorkView *)g_title_work)->pulse_val;
    sp->pkt[0].b = c;
    sp->pkt[0].g = c;
    sp->pkt[0].r = c;

    i = 0;
    {
        TitleRandDrawGameHiView *df = ((TitleRandDrawGameHiView *)g_game_state_hi);
    loop3:
        for (j = 0; j < 1; j++) {
            df->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, df->ot_cur), &((TitleRandDrawWorkView *)g_title_work)->spr[k_title_rand_menu_spr_offsets[i] + j], 0, 0));
        }
        i++;
        if (i < 3) goto loop3;
        if ((F5_PTR_ADDR(df) << 1) & 1U)
            TITLE_REGALLOC_HINT_RAND_MENU(df, i)
    }
}

void title_draw_violence_menu(s32 cursor_idx) {

    u32 i;
    u32 j;
    s32 sel;
    Sprt28 *sp;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 1; j++) {
            sp = &((Sprt28 *)g_title_menu_sprites)[k_title_violence_spr_offsets[i] + j];
            sp->r = sp->g = sp->b = ((Ovl03Menu *)((u8 *)g_title_menu_sprites - TITLE_WORK_SPR_HDR_OFS))->fade_in_rgb;
        }
    }
    for (j = 0; j < 1; j++) {
        if (cursor_idx == 0) {
            ((Ovl03Menu *)g_title_work)->sub[TITLE_SPR_VIOLENCE_LVL3 + j][((TitleViolenceGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
            ((Ovl03Menu *)g_title_work)->sub[TITLE_SPR_VIOLENCE_LVL2 + j][((TitleViolenceGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
            ((Ovl03Menu *)g_title_work)->sub[TITLE_SPR_VIOLENCE_LVL1 + j][((TitleViolenceGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
            ((Ovl03Menu *)g_title_work)->sub[TITLE_SPR_VIOLENCE_LVL0 + j][((TitleViolenceGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
            sel = (g_game_state_save_hi.opt_flags >> 2) & 3;
        } else {
            ((Ovl03Menu *)g_title_work)->sub[TITLE_SPR_VIOLENCE_LVL3 + j][((TitleViolenceGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((Ovl03Menu *)g_title_work)->sub[TITLE_SPR_VIOLENCE_LVL2 + j][((TitleViolenceGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((Ovl03Menu *)g_title_work)->sub[TITLE_SPR_VIOLENCE_LVL1 + j][((TitleViolenceGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((Ovl03Menu *)g_title_work)->sub[TITLE_SPR_VIOLENCE_LVL0 + j][((TitleViolenceGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((Ovl03Menu *)g_title_work)->sub[TITLE_SPR_VIOLENCE_EXIT][((TitleViolenceGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((Ovl03Menu *)g_title_work)->sub[TITLE_SPR_VIOLENCE_EXIT + j][((TitleViolenceGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            sel = 3;
        }
    }
    {
        Ovl03Menu *m;
        sp = &((Sprt28 *)g_title_menu_sprites)[k_title_violence_spr_offsets[sel + 2]];
        m = (Ovl03Menu *)((u8 *)g_title_menu_sprites - TITLE_WORK_SPR_HDR_OFS);
        sp->r = sp->g = sp->b = m->fade_in_rgb + m->pulse_val;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            void *ot = F5_PTR_GET(((TitleViolenceGameHiView *)g_game_state_hi)->ot_cur, void);
            u32 da = F5_PTR_ADDR(&g_game_state_save_hi) ^ F5_PTR_ADDR((Ovl03Menu *)g_title_work);
            u32 db = da ^ F5_PTR_ADDR((TitleViolenceGameHiView *)g_game_state_hi);
            da ^= db;
            F5_PTR_SET(((TitleViolenceGameHiView *)g_game_state_hi)->ot_cur, void, prim_draw_sprt(ot, &((Sprt28 *)g_title_menu_sprites)[k_title_violence_spr_offsets[i] + j], 0, 0));
        }
    }
    for (j = 0; j < 1; j++) {
        F5_PTR_SET(((TitleViolenceGameHiView *)g_game_state_hi)->ot_cur, void, prim_draw_sprt(F5_PTR_GET(((TitleViolenceGameHiView *)g_game_state_hi)->ot_cur, void), &((Sprt28 *)g_title_menu_sprites)[k_title_violence_spr_offsets[((g_game_state_save_hi.opt_flags >> 2) & 3) + 2] + j], 0, 0));
    }
}

void title_draw_blood_color_menu(s32 cursor_idx) {

    TitleBloodSprite sp = k_title_blood_menu_sprite_init;
    u32 i, j;
    s32 sel;
    OtStruct *ot;
    TitleBloodSprite *p;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 1; j++) {
            u8 c;
            p = &((TitleBloodDrawWorkView *)g_title_work)->sprites[k_title_blood_spr_offsets[i] + j][0];
            c = ((TitleBloodDrawWorkView *)g_title_work)->fade_in_rgb;
            p->b = c;
            p->g = c;
            p->r = c;
        }
    }
    for (j = 0; j < 1; j++) {
        sel = 0;
        if (cursor_idx == 0) {
            ((TitleBloodDrawWorkView *)g_title_work)->sprites[TITLE_SPR_BLOOD_EXIT + j][((OtStruct *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((TitleBloodDrawWorkView *)g_title_work)->sprites[TITLE_SPR_BLOOD_OPT][((OtStruct *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((TitleBloodDrawWorkView *)g_title_work)->sprites[TITLE_SPR_BLOOD_OPT + j][((OtStruct *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
        } else {
            ((TitleBloodDrawWorkView *)g_title_work)->sprites[TITLE_SPR_BLOOD_OPT + j][((OtStruct *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((TitleBloodDrawWorkView *)g_title_work)->sprites[TITLE_SPR_BLOOD_EXIT][((OtStruct *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((TitleBloodDrawWorkView *)g_title_work)->sprites[TITLE_SPR_BLOOD_EXIT + j][((OtStruct *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            sel = 1;
        }
    }
    i = 0;
    {
        u8 c;
        u16 *base = k_title_blood_spr_offsets;
        u16 *tp = &base[sel];
        ot = ((OtStruct *)g_game_state_hi);
        p = &((TitleBloodDrawWorkView *)g_title_work)->sprites[*tp][0];
        c = ((TitleBloodDrawWorkView *)g_title_work)->fade_in_rgb + ((TitleBloodDrawWorkView *)g_title_work)->pulse_val;
        p->b = c;
        p->g = c;
        p->r = c;
    }
loop3:
    for (j = 0; j < 1; j++) {
        ot->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ot->ot_cur), &((TitleBloodDrawWorkView *)g_title_work)->sprites[k_title_blood_spr_offsets[i] + j][0], 0, 0));
    }
    i++;
    if (i < 2) {
        goto loop3;
    }
    sp.clut = (((TitleBloodDrawGameView *)g_game_state)->opt_flags & 3) << 5;
    ((TitleBloodDrawGameView *)g_game_state)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((TitleBloodDrawGameView *)g_game_state)->ot_cur), &sp, 0, 0));
    if (((u32)i << 1) & 1U) { ot->ot_cur = 0; }
}

void title_draw_option_toggle_menu(s32 cursor_idx) {

    u32 i, j;
    s32 sel;
    Poly28 *p;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            p = &((TitleOptToggleWorkView *)g_title_work)->polys[i * 2 + (TITLE_SPR_OPT_TOGGLE_STEREO + j)];
            c = ((TitleOptToggleWorkView *)g_title_work)->fade_in_rgb;
            p->c.b = c;
            p->c.g = c;
            p->c.r = c;
        }
    }
    for (j = 0; j < 1; j++) {
        if (cursor_idx == 0) {
            if (((TitleOptToggleGameHiView *)g_game_state_hi)->stereo_mode != 0) {
                ((TitleOptToggleWorkView *)g_title_work)->polys[TITLE_SPR_OPT_TOGGLE_STEREO + j].sub[((TitleOptToggleGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                if (j == 0) {
                    ((TitleOptToggleWorkView *)g_title_work)->polys[TITLE_SPR_OPT_TOGGLE_MONO].sub[((TitleOptToggleGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((TitleOptToggleWorkView *)g_title_work)->polys[TITLE_SPR_OPT_TOGGLE_MONO + j].sub[((TitleOptToggleGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
                }
                sel = 1;
            } else {
                if (j == 0) {
                    ((TitleOptToggleWorkView *)g_title_work)->polys[TITLE_SPR_OPT_TOGGLE_STEREO].sub[((TitleOptToggleGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((TitleOptToggleWorkView *)g_title_work)->polys[TITLE_SPR_OPT_TOGGLE_STEREO + j].sub[((TitleOptToggleGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
                }
                ((TitleOptToggleWorkView *)g_title_work)->polys[TITLE_SPR_OPT_TOGGLE_MONO + j].sub[((TitleOptToggleGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
                sel = 0;
            }
            ((TitleOptToggleWorkView *)g_title_work)->polys[TITLE_SPR_OPT_TOGGLE_EXIT + j].sub[((TitleOptToggleGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
        } else {
            ((TitleOptToggleWorkView *)g_title_work)->polys[TITLE_SPR_OPT_TOGGLE_STEREO + j].sub[((TitleOptToggleGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            ((TitleOptToggleWorkView *)g_title_work)->polys[TITLE_SPR_OPT_TOGGLE_MONO + j].sub[((TitleOptToggleGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            if (j == 0) {
                ((TitleOptToggleWorkView *)g_title_work)->polys[TITLE_SPR_OPT_TOGGLE_EXIT].sub[((TitleOptToggleGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
            } else {
                ((TitleOptToggleWorkView *)g_title_work)->polys[TITLE_SPR_OPT_TOGGLE_EXIT + j].sub[((TitleOptToggleGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            sel = 2;
        }
    }
    {
        TitleOptToggleGameHiView *ot;
        u32 k;
        p = &((TitleOptToggleWorkView *)g_title_work)->polys[TITLE_SPR_OPT_TOGGLE_STEREO + sel * 2];
        i = 0;
        ot = ((TitleOptToggleGameHiView *)g_game_state_hi);
        c = ((TitleOptToggleWorkView *)g_title_work)->fade_in_rgb + ((TitleOptToggleWorkView *)g_title_work)->pulse_val;
        k = TITLE_SPR_OPT_TOGGLE_STEREO;
        p->c.b = c;
        p->c.g = c;
        p->c.r = c;
    loop3:
        for (j = 0; j < 1; j++) {
            ot->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ot->ot_cur), &((TitleOptToggleWorkView *)g_title_work)->polys[k + j], 0, 0));
        }
        if (((u32)k << 1) & 1U) { k += 1; }
        i++;
        k += 2;
        if (i < 3) {
            goto loop3;
        }
        if ((F5_PTR_ADDR(ot) << 1) & 1U)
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
            Poly20 *p = &((Ovl03Work *)g_title_work)->items[i * 2 + (TITLE_SPR_EXTRA_MENU_BASE + j)].p[0];
            p->b = TITLE_RGB_FULL;
            p->g = TITLE_RGB_FULL;
            p->r = TITLE_RGB_FULL;
            if (i == ((Ovl03Work *)g_title_work)->cursor_idx) {
                u8 c;
                if (j == 0) {
                    ((Ovl03Work *)g_title_work)->items[TITLE_SPR_EXTRA_MENU_BASE + i * 2].p[((TitleExtraDrawGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
                } else {
                    ((Ovl03Work *)g_title_work)->items[TITLE_SPR_EXTRA_MENU_BASE + i * 2 + j].p[((TitleExtraDrawGameHiView *)g_game_state_hi)->buf_idx].clut = 0;
                }
                c = ((Ovl03Work *)g_title_work)->pulse_val + TITLE_RGB_FULL;
                p->b = c;
                p->g = c;
                p->r = c;
            } else {
                ((Ovl03Work *)g_title_work)->items[TITLE_SPR_EXTRA_MENU_BASE + i * 2 + j].p[((TitleExtraDrawGameHiView *)g_game_state_hi)->buf_idx].clut = TITLE_CLUT_DIM;
            }
            ((TitleExtraDrawGameHiView *)g_game_state_hi)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((TitleExtraDrawGameHiView *)g_game_state_hi)->ot_cur), &((Ovl03Work *)g_title_work)->items[i * 2 + (TITLE_SPR_EXTRA_MENU_BASE + j)], 0, 0));
        }
    }
}

void title_draw_extra_banner(s32 label_rgb, s32 bg_rgb, s32 opaque_flag) {

    u32 i;
    s32 *p1480;
    TitleBannerGameHiView *df;
    s8 *base;
    s8 *s0;
    s32 off;

    i = 0;
    p1480 = &g_title_extra_tex_info;
    df = ((TitleBannerGameHiView *)g_game_state_hi);
    base = (s8 *)((TitleBannerWorkView *)g_title_work);
    s0 = &((TitleBannerWorkView *)g_title_work)->items[0].r;
    off = TITLE_BANNER_WORK_OFS;
    do {
        TitleBannerSlot *slot = F5_PTR(TitleBannerSlot, (u32)off + F5_PTR_ADDR(base));
        F5_PTR_SET(slot->tex_info, s32, p1480);
        slot->depth = 0;
        slot->b = label_rgb;
        slot->g = label_rgb;
        slot->r = label_rgb;
        if (opaque_flag != 0) {
            prim_set_semi_trans_ft4(s0, 0);
        } else {
            prim_set_semi_trans_ft4(s0, 1);
        }
        off += TITLE_BANNER_ITEM_STRIDE;
        df->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, df->ot_cur), s0, 0, 0));
        s0 += TITLE_BANNER_ITEM_STRIDE;
        i += 1;
    } while (i < 4U);
    F5_PTR_SET(((TitleBannerWorkView *)g_title_work)->banner_tex_info, s32, &g_title_extra_tex_info);
    ((TitleBannerWorkView *)g_title_work)->items[4].depth = TITLE_BANNER_BG_DEPTH;
    ((TitleBannerWorkView *)g_title_work)->items[4].b = bg_rgb;
    ((TitleBannerWorkView *)g_title_work)->items[4].g = bg_rgb;
    ((TitleBannerWorkView *)g_title_work)->items[4].r = bg_rgb;
    ((TitleBannerGameView *)g_game_state)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((TitleBannerGameView *)g_game_state)->ot_cur), &((TitleBannerWorkView *)g_title_work)->items[4].r, 0, 0));
}

void title_draw_prompt_sprite(s32 rgb) {

    u32 i;

    for (i = 0; i < 1U; i++) {
        ((TitlePromptWorkSlot *)g_title_work)[i].b = (u8)rgb;
        ((TitlePromptWorkSlot *)g_title_work)[i].g = (u8)rgb;
        ((TitlePromptWorkSlot *)g_title_work)[i].r = (u8)rgb;
        ((TitlePromptGameHiView *)g_game_state_hi)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((TitlePromptGameHiView *)g_game_state_hi)->ot_cur), &((TitlePromptWorkSlot *)g_title_work)[i].r, 0, 0));
    }
}

void title_draw_backdrop_ui(void) {

    ((TitleBackdropGameView *)g_game_state)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((TitleBackdropGameView *)g_game_state)->ot_cur), &g_title_backdrop_ui_sprite, 0, 0));
    title_draw_subtitle_sprite();
}

void title_draw_logo(void) {

    s16 y;

    if (((TitleLogoWorkView *)g_title_work)->flash_alpha != 0) {
        ((TitleLogoWorkView *)g_title_work)->flash_alpha -= 2;
    }
    if (((TitleLogoWorkView *)g_title_work)->logo_drop_timer >= 0) {
        ((TitleLogoWorkView *)g_title_work)->logo_drop_timer--;
        ((TitleLogoWorkView *)g_title_work)->logo_y_ofs = ((((TitleLogoWorkView *)g_title_work)->logo_drop_timer * TITLE_LOGO_DROP_RANGE) * ((TitleLogoWorkView *)g_title_work)->logo_drop_timer) / TITLE_LOGO_DROP_DENOM - TITLE_LOGO_DROP_RANGE;
    }
    y = ((TitleLogoWorkView *)g_title_work)->logo_y_ofs + TITLE_LOGO_BASE_Y;
    ((TitleLogoWorkView *)g_title_work)->logo_spr0_y = y;
    ((TitleLogoWorkView *)g_title_work)->logo_spr1_y = y;
    ((TitleLogoWorkView *)g_title_work)->logo_spr2_y = y;
    ((TitleLogoGameView *)g_game_state)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((TitleLogoGameView *)g_game_state)->ot_cur), ((TitleLogoWorkView *)g_title_work)->logo_spr0, 0, 0));
    ((TitleLogoGameView *)g_game_state)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((TitleLogoGameView *)g_game_state)->ot_cur), ((TitleLogoWorkView *)g_title_work)->logo_spr1, 0, 0));
    ((TitleLogoGameView *)g_game_state)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((TitleLogoGameView *)g_game_state)->ot_cur), ((TitleLogoWorkView *)g_title_work)->logo_spr2, 0, 0));
}

void title_draw_subtitle_sprite(void) {

    ((TitleSubtitleGameView *)g_game_state)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((TitleSubtitleGameView *)g_game_state)->ot_cur), &g_title_subtitle_sprite, 0, 0));
}

void title_draw_flash_overlay(void) {

    g_title_flash_overlay_poly.r2 = ((TitleFlashWorkView *)g_title_work)->flash_alpha;
    g_title_flash_overlay_poly.g2 = ((TitleFlashWorkView *)g_title_work)->flash_alpha;
    g_title_flash_overlay_poly.b2 = ((TitleFlashWorkView *)g_title_work)->flash_alpha;
    g_title_flash_overlay_poly.r = ((TitleFlashWorkView *)g_title_work)->flash_alpha;
    g_title_flash_overlay_poly.g = ((TitleFlashWorkView *)g_title_work)->flash_alpha;
    g_title_flash_overlay_poly.b = ((TitleFlashWorkView *)g_title_work)->flash_alpha;
    do {
        if (((TitleFlashWorkView *)g_title_work)->flash_alpha > 0) {
            ((TitleFlashGameView *)g_game_state)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_tile(F5_PTR(void, ((TitleFlashGameView *)g_game_state)->ot_cur), &g_title_flash_overlay_poly));
            ((TitleFlashGameView *)g_game_state)->ot_cur = (s32)F5_PTR_ADDR(prim_draw_tile(F5_PTR(void, ((TitleFlashGameView *)g_game_state)->ot_cur), (u8 *)&g_title_flash_overlay_poly + TITLE_FLASH_POLY2_OFS));
        }
    } while (0);
}
