/* Merged Pure-C TU: ovl03/ovl03_mod_02 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "common.h"
#include "types.h"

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
    u8 padB;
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
    void *tex_info;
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
    void *tex_info;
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
    void *ot_cur;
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
    void *tex_info;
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
    s32 *tex_info;
} TitleBannerSlot;
typedef struct { u8 pad0[0x6E0]; PolyItem items[5]; s32 *banner_tex_info; } TitleBannerWorkView;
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
extern s32 (*k_title_extra_substate_tbl[])(void);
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
extern s32 mode_ovl_load_and_spawn();
extern void main_queue_bg_image(s32);
extern void main_queue_video_mode(s32);
extern void fade_set_bg_clear_mode(s32, s32);
extern void fade_start_channel(s32, s32, s32, s32);
extern void fade_set_channel_rect(s32, s32, s32, s32);
extern void fade_stop_channel(s32);
extern void prim_load_rom_tex(s32, void *, s32, s32);
extern void bgm_ctrl_load_player_se_bank(s32, s32);
extern s32 fade_is_channel_done(s32);
extern void task_exit(void);
extern void task_suspend(s32);
extern void task_resume(s32);
extern void prim_reset_rdp_cache(void);
void title_init_sprites(void);
void title_draw_main_menu(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void title_draw_randomizer_menu(s32 arg0);
void title_draw_violence_menu(s32 arg0);
void title_draw_blood_color_menu(s32 arg0);
void title_draw_option_toggle_menu(s32 arg0);
void title_draw_extra_menu(void);
void title_draw_extra_banner(s32 arg0, s32 arg1, s32 arg2);
void title_draw_subtitle_sprite(void);

void title_menu_randomizer(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GameState g_game_state;
    extern Ovl03State g_title_work;

    switch (g_title_work.menu_step) {
    case TITLE_SUBMENU_INIT:
        g_title_char_menu_cursor = 0;
        g_title_work.fade_out_rgb = 0x80;
        g_title_work.pulse_dir = 2;
        g_title_work.fade_step = 0;
        g_title_work.fade_in_rgb = 0;
        g_title_work.pulse_val = 0;
        g_title_rand_menu_closing = 0;
        g_title_work.menu_step = 1;
    case TITLE_SUBMENU_FADE_IN:
        g_title_work.fade_out_rgb -= 0x10;
        g_title_work.fade_step++;
        g_title_work.fade_in_rgb += 0x10;
        if (g_title_work.fade_step == 8) {
            g_title_work.fade_out_rgb = 0;
            g_title_work.fade_in_rgb = 0x80;
            g_title_work.menu_step++;
        }
        break;
    case TITLE_SUBMENU_INPUT:
        if (g_game_state.pad_repeat & 0x4000) {
            if (g_title_work.cursor_idx == 0) {
                g_title_work.cursor_idx++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_game_state.pad_repeat & 0x1000) {
            if (g_title_work.cursor_idx != 0) {
                g_title_work.cursor_idx--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_title_work.cursor_idx == 0) {
            if ((g_game_state.pad_repeat & 0x8000) && g_title_char_menu_cursor != 0) {
                g_title_char_menu_cursor--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if (g_game_state.pad_repeat & 0x2000) {
                if (g_title_char_menu_cursor == 0) {
                    g_title_char_menu_cursor = 1;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
        }
        g_title_work.pulse_val += g_title_work.pulse_dir;
        if (g_title_work.pulse_val == 0 || g_title_work.pulse_val >= 0x31) {
            g_title_work.pulse_dir *= -1;
        }
        if (g_game_state.pad_trg & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_title_work.menu_step = 3;
        }
        if ((g_game_state.pad_trg & 0x1000) || (g_game_state.pad_held & 0x800)) {
            if (g_title_work.cursor_idx == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_title_work.menu_step = 3;
                g_title_work.sub_choice = 0;
            } else {
                g_title_work.confirm_flag = 1;
                g_title_work.menu_mode = 4;
                g_game_state.opt_flags &= 0xF;
                if (g_title_char_menu_cursor & 1) {
                    f32 v, av, frac;
                    s32 rnd = osGetCount() * 0x41C64E6D + 0x3039;
                    s32 n;
                    g_lcg_rng_seed = rnd;
                    v = (f32)(((f64)(((rnd >> 16) & 0x7FFF) % 32767) / 32767.0) * 14.0 + 1.0);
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
                    g_game_state.opt_flags |= n << 4;
                }
                sndmgr_queue_sfx_3d(0x04060000, 0);
            }
        }
        break;
    case TITLE_SUBMENU_FADE_OUT:
        g_title_rand_menu_closing = 1;
        g_title_work.pulse_val = 0;
        g_title_work.fade_out_rgb += 0x10;
        g_title_work.fade_in_rgb -= 0x10;
        g_title_work.fade_step--;
        if (g_title_work.fade_step == 0) {
            g_title_work.fade_out_rgb = 0x80;
            g_title_work.fade_in_rgb = 0;
            g_title_work.cursor_idx = 1;
            g_title_work.menu_mode = 0;
            g_title_work.menu_step = 0;
        }
        break;
    }
    title_draw_randomizer_menu(g_title_work.cursor_idx);
    title_draw_main_menu(1, 1, 0x1B, g_title_rand_menu_closing);
}

void title_menu_violence(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern TitleViolenceGameView g_game_state;
    extern TitleViolenceWorkView g_title_work;

    switch (g_title_work.menu_step) {
    case TITLE_SUBMENU_INIT:
        g_title_work.fade_out_rgb = 0x80;
        g_title_work.pulse_dir = 2;
        g_title_work.fade_step = 0;
        g_title_work.fade_in_rgb = 0;
        g_title_work.pulse_val = 0;
        g_title_violence_menu_closing = 0;
        g_title_work.menu_step = 1;
        g_game_state.s20000.opt_flags &= ~0xC;
    case TITLE_SUBMENU_FADE_IN:
        g_title_work.fade_out_rgb -= 0x10;
        g_title_work.fade_step++;
        g_title_work.fade_in_rgb += 0x10;
        if (g_title_work.fade_step == 8) {
            g_title_work.fade_out_rgb = 0;
            g_title_work.fade_in_rgb = 0x80;
            g_title_work.menu_step++;
        }
        break;
    case TITLE_SUBMENU_INPUT:
        if (g_game_state.s18000.pad_repeat & 0x4000) {
            if (g_title_work.cursor_idx == 0) {
                g_title_work.cursor_idx++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_game_state.s18000.pad_repeat & 0x1000) {
            if (g_title_work.cursor_idx != 0) {
                g_title_work.cursor_idx--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_title_work.cursor_idx == 0) {
            if ((g_game_state.s18000.pad_repeat & 0x8000) && ((g_game_state.s20000.opt_flags & 0xC) != 0)) {
                g_game_state.s20000.opt_flags = (g_game_state.s20000.opt_flags & ~0xC) | ((g_game_state.s20000.opt_flags & 0xC) - 4);
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if ((g_game_state.s18000.pad_repeat & 0x2000) && (((u32)(g_game_state.s20000.opt_flags & 0xC) >> 2) < 2U)) {
                g_game_state.s20000.opt_flags = (g_game_state.s20000.opt_flags & ~0xC) | ((((u32)(g_game_state.s20000.opt_flags & 0xC) >> 2) + 1) << 2);
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        g_title_work.pulse_val += g_title_work.pulse_dir;
        if ((u8)(g_title_work.pulse_val - 1) >= 0x30) {
            g_title_work.pulse_dir *= -1;
        }
        if (g_game_state.s18000.pad_trg & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_title_work.menu_step = 3;
        }
        if ((g_game_state.s18000.pad_trg & 0x1000) || (g_game_state.s18000.pad_held & 0x800)) {
            if (g_title_work.cursor_idx == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_title_work.menu_step = 3;
                g_title_work.sub_choice = 0;
            } else {
                g_title_work.confirm_flag = 1;
                g_title_work.menu_mode = 5;
                sndmgr_queue_sfx_3d(0x04060000, 0);
            }
        }
        break;
    case TITLE_SUBMENU_FADE_OUT:
        g_title_violence_menu_closing = 1;
        g_title_work.pulse_val = 0;
        g_title_work.fade_out_rgb += 0x10;
        g_title_work.fade_in_rgb -= 0x10;
        g_title_work.fade_step--;
        if (g_title_work.fade_step == 0) {
            g_title_work.fade_out_rgb = 0x80;
            g_title_work.fade_in_rgb = 0;
            g_title_work.cursor_idx = 1;
            g_title_work.menu_mode = 0;
            g_title_work.menu_step = 0;
        }
        break;
    }
    title_draw_violence_menu(g_title_work.cursor_idx);
    title_draw_main_menu(1, 1, 0x1B, g_title_violence_menu_closing);
}

void title_menu_blood_color(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern TitleBloodGameView g_game_state;
    extern TitleBloodWorkView g_title_work;

    switch (g_title_work.menu_step) {
    case TITLE_SUBMENU_INIT:
        g_title_work.fade_out_rgb = 0x80;
        g_title_work.pulse_dir = 2;
        g_title_work.fade_step = 0;
        g_title_work.fade_in_rgb = 0;
        g_title_work.pulse_val = 0;
        g_title_blood_menu_closing = 0;
        g_title_work.menu_step = 1;
        g_game_state.s20000.opt_flags &= 0xFC;
        /* fallthrough */
    case TITLE_SUBMENU_FADE_IN:
        g_title_work.fade_out_rgb -= 0x10;
        g_title_work.fade_step++;
        g_title_work.fade_in_rgb += 0x10;
        if (g_title_work.fade_step == 8) {
            g_title_work.fade_out_rgb = 0;
            g_title_work.fade_in_rgb = 0x80;
            g_title_work.menu_step++;
        }
        break;
    case TITLE_SUBMENU_INPUT:
        if (g_game_state.s18000.pad_repeat & 0x4000) {
            if (g_title_work.cursor_idx == 0) {
                g_title_work.cursor_idx++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_game_state.s18000.pad_repeat & 0x1000) {
            if (g_title_work.cursor_idx != 0) {
                g_title_work.cursor_idx--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_title_work.cursor_idx == 0) {
            if (g_game_state.s18000.pad_repeat & 0x8000) {
                s32 v = g_game_state.s20000.opt_flags & 3;
                if (v != 0) {
                    g_game_state.s20000.opt_flags = (g_game_state.s20000.opt_flags & 0xFC) | (v - 1);
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if (g_game_state.s18000.pad_repeat & 0x2000) {
                u32 v = g_game_state.s20000.opt_flags & 3;
                if (v < 2U) {
                    g_game_state.s20000.opt_flags = (g_game_state.s20000.opt_flags & 0xFC) | (v + 1);
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
        }
        g_title_work.pulse_val += g_title_work.pulse_dir;
        if (g_title_work.pulse_val == 0 || g_title_work.pulse_val > 0x30) {
            g_title_work.pulse_dir *= -1;
        }
        if (g_game_state.s18000.pad_trg & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_title_work.menu_step = 3;
        }
        if ((g_game_state.s18000.pad_trg & 0x1000) || (g_game_state.s18000.pad_held & 0x800)) {
            if (g_title_work.cursor_idx == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_title_work.menu_step = 3;
                g_title_work.sub_choice = 0;
            } else {
                g_game_state.s18000.sys_flags |= 0x20000;
                if (g_title_work.sub_choice == 1) {
                    g_game_state.s18000.sys_flags |= 0x20;
                }
                g_title_work.confirm_flag = 1;
                g_title_work.menu_mode = 6;
                g_game_state.blood_mode_hi = k_title_blood_mode_hi_tbl[g_game_state.s20000.opt_flags & 3];
                g_game_state.blood_mode_lo = k_title_blood_mode_lo_tbl[g_game_state.s20000.opt_flags & 3];
            }
        }
        break;
    case TITLE_SUBMENU_FADE_OUT:
        g_title_blood_menu_closing = 1;
        g_title_work.pulse_val = 0;
        g_title_work.fade_out_rgb += 0x10;
        g_title_work.fade_in_rgb -= 0x10;
        g_title_work.fade_step--;
        if (g_title_work.fade_step == 0) {
            g_title_work.fade_out_rgb = 0x80;
            g_title_work.fade_in_rgb = 0;
            g_title_work.cursor_idx = 1;
            g_title_work.menu_mode = 0;
            g_title_work.menu_step = 0;
        }
        break;
    }
    title_draw_blood_color_menu(g_title_work.cursor_idx);
    title_draw_main_menu(1, 1, 0x1B, g_title_blood_menu_closing);
}

void title_menu_option_toggle(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GState g_game_state;
    extern MenuState g_title_work;

    switch (g_title_work.menu_step) {
        case TITLE_SUBMENU_INIT:
            g_title_work.fade_out_rgb = 0x80;
            g_title_work.pulse_dir = 2;
            g_title_work.fade_step = 0;
            g_title_work.fade_in_rgb = 0;
            g_title_work.pulse_val = 0;
            g_title_opt_toggle_closing = 0;
            g_title_work.menu_step = 1;
        case TITLE_SUBMENU_FADE_IN:
            g_title_work.fade_out_rgb -= 0x10;
            g_title_work.fade_step++;
            g_title_work.fade_in_rgb += 0x10;
            if (g_title_work.fade_step == 8) {
                g_title_work.fade_out_rgb = 0;
                g_title_work.fade_in_rgb = 0x80;
                g_title_work.menu_step++;
            }
            break;
        case TITLE_SUBMENU_INPUT:
            if (g_game_state.pad_repeat & 0x4000) {
                if (g_title_work.cursor_idx == 0) {
                    g_title_work.cursor_idx++;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if (g_game_state.pad_repeat & 0x1000) {
                if (g_title_work.cursor_idx != 0) {
                    g_title_work.cursor_idx--;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if (g_title_work.cursor_idx == 0) {
                if (g_game_state.pad_repeat & 0x8000) {
                    if (g_game_state.stereo_mode != 0) {
                        g_game_state.stereo_mode = 0;
                        sndmgr_queue_sfx_3d(0x04040000, 0);
                    }
                }
                if (g_game_state.pad_repeat & 0x2000) {
                    if (g_game_state.stereo_mode == 0) {
                        g_game_state.stereo_mode = 1;
                        sndmgr_queue_sfx_3d(0x04040000, 0);
                    }
                }
            }
            g_title_work.pulse_val += g_title_work.pulse_dir;
            if ((u8)(g_title_work.pulse_val - 1) >= 48) {
                g_title_work.pulse_dir *= -1;
            }
            if (g_game_state.pad_trg & 0x2000) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_title_work.menu_step = 3;
                g_game_state.stereo_mode = g_title_work.saved_stereo_mode;
            }
            if ((g_game_state.pad_trg & 0x1000) || (g_game_state.pad_held & 0x800)) {
                bgm_ctrl_set_stereo_mode(g_game_state.stereo_mode);
                if (g_title_work.cursor_idx == 0) {
                    sndmgr_queue_sfx_3d(0x04060000, 0);
                } else {
                    sndmgr_queue_sfx_3d(0x04050000, 0);
                }
                g_title_work.menu_step = 3;
            }
            break;
        case TITLE_SUBMENU_FADE_OUT:
            g_title_work.pulse_val = 0;
            g_title_opt_toggle_closing = 1;
            g_title_work.fade_out_rgb += 0x10;
            g_title_work.fade_in_rgb -= 0x10;
            g_title_work.fade_step--;
            if (g_title_work.fade_step == 0) {
                g_title_work.fade_out_rgb = 0x80;
                g_title_work.fade_in_rgb = 0;
                g_title_work.cursor_idx = 2;
                g_title_work.menu_mode = 0;
                g_title_work.menu_step = 0;
            }
            break;
    }
    title_draw_option_toggle_menu(g_title_work.cursor_idx);
    title_draw_main_menu(2, 2, 0x2F, g_title_opt_toggle_closing);
}

void title_substate_load_game(void) {
    extern s32 task_sleep();
    extern s32 title_load_main_graphics();
    extern TitleLoadGameView g_game_state;
    extern u8 g_title_work;

    s32 temp_v1;
    s32 temp_v1_2;
    s32 *tbl;

    g_game_state.sys_flags |= 0x400;
    g_screen_fade_ctrl[0xCB] = 0;
    mode_ovl_load_and_spawn(1, 2);
    task_sleep(1);
    g_screen_fade_ctrl[0xCB] = 1;
    tbl = k_title_blood_mode_hi_tbl;
    temp_v1 = g_game_state.opt_flags & 3;
    g_game_state.blood_mode_hi = tbl[temp_v1];
    g_game_state.blood_mode_lo = k_title_blood_mode_lo_tbl[temp_v1];
    temp_v1_2 = g_game_state.sys_flags;
    if (temp_v1_2 & 0x400) {
        g_game_state.sys_flags = temp_v1_2 & ~0x400;
        if (temp_v1_2 & 8) {
            g_title_work = 3;
        } else {
            title_load_main_graphics();
            g_title_work = 1;
        }
    } else {
        g_game_state.sys_flags = temp_v1_2 & 0xFFFDFFFF;
        g_title_substate = 3;
    }
}

void title_substate_options(void) {
    extern s32 task_sleep();
    extern s32 title_load_main_graphics();
    extern TitleOptionsGameView g_game_state;
    extern u8 g_title_work;

    g_game_state.sys_flags |= 0x08000000;
    mode_ovl_load_and_spawn(1, 4);
    task_sleep(1);
    g_pause_disable_flag = 1;
    g_game_state.sys_flags &= 0xF7FFFFFF;
    title_load_main_graphics();
    g_title_work = 1;
}

void title_substate_noop(void) {

}

void title_state_init_extra(void) {
    extern TitleInitExtraGameView g_game_state;
    extern TitleInitExtraWorkView g_title_work;

    g_screen_overlay_mode = 0;
    if (g_game_state.sys_flags & 1) {
        bgm_ctrl_load_player_se_bank(19, 0);
        prim_load_rom_tex(g_title_tex_heap_cursor, &g_title_extra_tex_info, 0x14CD, 1);
    } else {
        bgm_ctrl_load_player_se_bank(18, 0);
        prim_load_rom_tex(g_title_tex_heap_cursor, &g_title_extra_tex_info, 0x14CE, 1);
    }
    g_pause_disable_flag = 1;
    fade_start_channel(0x203, 0, 7, 0);
    fade_set_channel_rect(3, 0x7C00, 0, 0);
    main_queue_video_mode(0);
    if (g_game_state.sys_flags & 1) {
        main_queue_bg_image(0x14BC);
    } else {
        main_queue_bg_image(0x14BB);
    }
    title_init_sprites();
    g_title_work.pulse_dir = 2;
    g_title_work.cursor_idx = 0;
    g_title_work.curtain_step = 0;
    g_title_work.curtain_alpha = 0;
    g_title_work.pulse_val = 0;
    g_title_work.extra_substate = 0;
    g_title_work.menu_mode = 0;
    g_title_work.menu_step = 0;
    g_title_work.fade_out_rgb = 0;
    g_title_work.fade_in_rgb = 0;
    g_title_work.logo_y_ofs = 0xF0;
    g_title_work.flash_alpha = 0;
    g_title_work.logo_drop_timer = -1;
    g_title_work.main_state++;
    fade_set_bg_clear_mode(0, 0);
    fade_stop_channel(0);
}

s32 title_state_run_extra(void) {
    return k_title_extra_substate_tbl[g_title_substate]();
}

void title_extra_fade_in(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern TitleExtraFadeGameView g_game_state;
    extern TitleExtraFadeWorkView g_title_work;

    fade_set_channel_rect(3, 0x7C00, 0, 0);
    switch (g_title_work.menu_mode) {
    case TITLE_EXTRA_FADE_BG:
        g_title_work.fade_out_rgb += 2;
        title_draw_extra_banner(0, g_title_work.fade_out_rgb, 0);
        if ((s8)g_title_work.fade_out_rgb < 0) {
            g_title_work.fade_out_rgb = 0x80;
            g_title_work.menu_mode++;
        }
        break;
    case TITLE_EXTRA_FADE_BANNER:
        g_title_work.fade_in_rgb++;
        title_draw_extra_banner(g_title_work.fade_in_rgb, 0x80, 0);
        if ((s8)g_title_work.fade_in_rgb < 0) {
            g_title_work.fade_in_rgb = 0x80;
            g_title_work.curtain_step = -0x100;
            g_title_work.curtain_alpha = 0x5A00;
            g_title_work.menu_mode++;
        }
        break;
    case TITLE_EXTRA_FADE_CURTAIN:
        title_draw_extra_banner(0x80, 0x80, 0);
        g_title_work.curtain_alpha += g_title_work.curtain_step;
        fade_set_channel_rect(3, g_title_work.curtain_alpha, 0, 0);
        if (fade_is_channel_done(3) != 0) {
            sndmgr_queue_sfx_3d(0x04060000, 0);
            g_title_work.curtain_step = 0;
            g_title_work.curtain_alpha = -1;
            g_title_work.extra_substate = 1;
        }
        break;
    }
    if (g_game_state.pad_repeat & 0x9FF) {
        sndmgr_queue_sfx_3d(0x04060000, 0);
        g_title_work.curtain_step = -0x1000;
        g_title_work.extra_substate++;
        if (g_title_work.curtain_alpha == 0) {
            g_title_work.curtain_alpha = 0x5A00;
        }
    }
}

void title_extra_menu_loop(void) {
    extern void task_sleep(s32);
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern void title_load_main_graphics(void);
    extern TitleExtraLoopGameView g_game_state;
    extern TitleExtraLoopWorkView g_title_work;

    g_title_work.curtain_alpha += g_title_work.curtain_step;
    fade_set_channel_rect(3, g_title_work.curtain_alpha, 0, 0);
    if (fade_is_channel_done(3)) {
        g_title_work.curtain_step = 0;
        g_title_work.curtain_alpha = -1;
    }

    if ((g_game_state.pad_trg & 0x1000) || (g_game_state.pad_held & 0x800)) {
        if (fade_is_channel_done(3)) {
            if (g_title_work.cursor_idx == 0) {
                g_title_work.main_state = 2;
                g_title_work.extra_substate = 3;
                g_game_state.sys_flags.w |= 0x20000;
                sndmgr_queue_sfx_3d(0x04000000, 0);
                fade_start_channel(0x100, -0x800, 7, 1);
                while (!fade_is_channel_done(0)) {
                    title_draw_extra_banner(0x80, 0x80, 1);
                    title_draw_extra_menu();
                    task_sleep(1);
                }
                fade_start_channel(0x200, 0x80, 7, 1);
            } else {
                g_title_work.main_state = 1;
                g_game_state.opt_flags = 0;
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_game_state.sys_flags.b.b3 = 0;
                g_game_state.sys_flags.b.b0 = 0;
                fade_start_channel(0x200, 0x1800, 7, 1);
            }
            fade_set_channel_rect(0, 0x200, 0x1085, 0);
            while (!fade_is_channel_done(0)) {
                title_draw_extra_banner(0x80, 0x80, 1);
                title_draw_extra_menu();
                task_sleep(1);
            }
            fade_start_channel(0x200, 0, 7, 1);
            fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
            task_sleep(1);
            if (g_title_work.cursor_idx != 0) {
                bgm_ctrl_load_player_se_bank(0x11, 0);
            }
            title_load_main_graphics();
            return;
        }
        g_title_work.curtain_step = -0x1000;
    }

    g_title_work.pulse_val += g_title_work.pulse_dir;
    if (g_title_work.pulse_val == 0 || g_title_work.pulse_val >= 0x31) {
        g_title_work.pulse_dir *= -1;
    }

    if ((g_game_state.pad_repeat & 0x1000) && g_title_work.cursor_idx == 1) {
        sndmgr_queue_sfx_3d(0x04040000, 0);
        g_title_work.cursor_idx = 0;
    }
    if ((g_game_state.pad_repeat & 0x4000) && g_title_work.cursor_idx == 0) {
        sndmgr_queue_sfx_3d(0x04040000, 0);
        g_title_work.cursor_idx = 1;
    }

    g_title_work.fade_out_rgb += 0x10;
    if ((s8)g_title_work.fade_out_rgb < 0) {
        g_title_work.fade_out_rgb = 0x80;
    }
    g_title_work.fade_in_rgb += 0x10;
    if ((s8)g_title_work.fade_in_rgb < 0) {
        g_title_work.fade_in_rgb = 0x80;
    }

    title_draw_extra_banner(g_title_work.fade_in_rgb, g_title_work.fade_out_rgb, 0);
    title_draw_extra_menu();
}

void title_extra_mode_select(void) {
    extern s32 prim_draw_tile(s32, Rect16 *);
    extern void task_sleep(s32);
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern TitleExtraSelectGameHiView g_game_state_hi;
    extern u8 g_title_work;

    s32 state, sel, mode, t, pos, i;

    task_suspend(0);
    fade_start_channel(0x200, 0x555, 7, 0);
    fade_set_channel_rect(0, 0, 0, 0);
    while (!fade_is_channel_done(0)) {
        task_sleep(1);
    }

    restart:
    fade_start_channel(0x200, -0x554, 7, 0);
    fade_set_channel_rect(0, 0, 0, 0);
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
                if (sel == 0 && (g_game_state_hi.pad_repeat & 0x2000)) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                    state = 2;
                }
                if (sel == 1 && (g_game_state_hi.pad_repeat & 0x8000)) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                    state = 3;
                }
                if ((g_game_state_hi.pad_trg & 0x1000) || (g_game_state_hi.pad_held & 0x800)) {
                    if (sel == 0) {
                        sndmgr_queue_sfx_3d(0x04060000, 0);
                        mode = 1;
                    } else {
                        sndmgr_queue_sfx_3d(0x04060000, 0);
                        mode = 2;
                    }
                    state = 4;
                }
                if (g_game_state_hi.pad_trg & 0x2000) {
                    sndmgr_queue_sfx_3d(0x04050000, 0);
                    g_title_work = 1;
                    state = 4;
                }
                break;
            case TITLE_EXTRA_SEL_SLIDE_RIGHT:
                sel = 1;
                pos = 0x94 - ((0x94 * t) * t * t * t) / 0x1000;
                if (--t < 0) {
                    state = 0;
                }
                break;
            case TITLE_EXTRA_SEL_SLIDE_LEFT:
                sel = 0;
                pos = ((0x94 * t) * t * t * t) / 0x1000;
                if (--t < 0) {
                    state = 0;
                }
                break;
            case TITLE_EXTRA_SEL_START_FADE_OUT:
                fade_start_channel(0x200, 0x555, 7, 0);
                fade_set_channel_rect(0, 0, 0, 0);
                state = 5;
            case TITLE_EXTRA_SEL_WAIT_FADE_OUT:
                if (fade_is_channel_done(0)) {
                    fade_set_bg_clear_mode(2, 1);
                    switch (mode) {
                    case TITLE_EXTRA_EXIT_START_MODE_A:
                        state = 6;
                        break;
                    case TITLE_EXTRA_EXIT_START_MODE_B:
                        g_game_state_hi.sys_flags |= 8;
                    case TITLE_EXTRA_EXIT_CANCEL:
                        task_resume(0);
                        task_exit();
                        break;
                    }
                }
                break;
            case TITLE_EXTRA_SEL_WAIT_RETURN:
                while (g_game_state_hi.sys_flags & 0x200) {
                    task_sleep(1);
                }
                fade_set_bg_clear_mode(0, 0);
                fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
                goto restart;
            }

            g_title_extra_curtain_rects[0].rect_w = pos + 0x14;
            g_title_extra_curtain_rects[1].rect_x = pos + 0x98;
            g_title_extra_curtain_rects[1].rect_w = 0xA8 - pos;
            for (i = 0; i < 2; i++) {
                g_game_state_hi.ot_cur = prim_draw_tile(g_game_state_hi.ot_cur, &g_title_extra_curtain_rects[i]);
            }
            task_sleep(1);
    }
}

void title_init_sprites(void) {
    extern void prim_set_semi_trans_ft4(Sprite *, u8);
    extern TitleInitSprGameView g_game_state;
    extern TitleInitSprWorkView g_title_work;
    extern Sprite g_title_menu_sprites[52][2];
    extern Entry *g_title_sprite_def_ptr;

    u32 i;
    u32 j;

    g_title_sprite_def_ptr = k_title_sprite_defs;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x34; j++) {
            Sprite *sp = &g_title_menu_sprites[j][i];
            sp->rgba.w = 0x808080;
            sp->rgba.b.b3 = 0;
            sp->tex_info = &g_title_menu_tex_info;
            sp->pos_x = g_title_sprite_def_ptr[j].pos_x;
            sp->pos_y = g_title_sprite_def_ptr[j].pos_y;
            sp->width = g_title_sprite_def_ptr[j].width;
            sp->height = g_title_sprite_def_ptr[j].height;
            sp->u0 = g_title_sprite_def_ptr[j].u0;
            sp->v0 = g_title_sprite_def_ptr[j].v0;
            if (j < 0x2C) {
                sp->clut = 0;
            } else if (j == 0x30) {
                sp->clut = 0x140;
            } else if (j >= 0x31) {
                sp->tex_info = &g_title_extra_tex_info;
                sp->clut = 0;
            } else {
                sp->clut = 0x100;
            }
            prim_set_semi_trans_ft4(sp, g_title_sprite_def_ptr[j].semi_trans);
        }
    }
    if (g_game_state.sys_flags & 1) {
        g_title_work.extra_opt0_x += 0x10;
        g_title_work.extra_opt1_x += 0x10;
        g_title_work.extra_opt0_y -= 4;
        g_title_work.extra_opt1_y -= 4;
    }
}

void title_draw_main_menu(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern TitleMainDrawGameHiView g_game_state_hi;
    extern Ovl03Dat g_title_work;
    extern MenuTbl *g_title_sprite_def_ptr;

    u32 i, j;
    s32 t;

    prim_reset_rdp_cache();
    if (arg3 != 0) {
        t = g_title_work.fade_step;
    } else {
        t = 8 - g_title_work.fade_step;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            Spr40 *sp = &g_title_work.spr[(i + 1) * 2 + j];
            MenuTbl *mt = g_title_sprite_def_ptr; u32 val = *(u16 *)((u8 *)mt + (i * 2 + j) * 12 + 0x1A);
            {
                u8 c80 = (u8)(0x80 | ((j << 1) & 1U));
                sp->s.b = c80;
                sp->s.g = c80;
                sp->s.r = c80;
            }
            sp->s.pos_y = val;
            if (g_title_work.fade_step != 0) {
                if ((s32)i == arg1) {
                    if (arg3 != 0) {
                        { u32 vt = val | ((val << 1) & 1U); if ((vt << 1) & 1U) { sp->s.pos_y = 0; } sp->s.pos_y = vt - ((u32)(arg2 * t * t * t * t) >> 12); }
                    } else {
                        if (((u32)sp << 1) & 1U) { sp->s.pos_y = 0; }
                        sp->s.pos_y -= arg2 - ((u32)(arg2 * t * t * t * t) >> 12);
                    }
                } else {
                    u8 col = g_title_work.fade_out_rgb;
                    sp->s.b = col;
                    sp->s.g = col;
                    sp->s.r = col;
                }
            }
            if ((s32)i == arg0) {
                if (g_title_work.fade_step == 8) {
                    if (j == 0) {
                        g_title_work.spr[i * 2 + 2].half[g_game_state_hi.buf_idx].clut = 0;
                    } else {
                        { u32 k = j + 2; g_title_work.spr[((i * 2) | (((u32)sp << 1) & 1U)) + k].half[g_game_state_hi.buf_idx].clut = 0; }
                    }
                } else {
                    u8 col;
                    if (j == 0) {
                        g_title_work.spr[i * 2 + 2].half[g_game_state_hi.buf_idx].clut = 0;
                    } else {
                        { u32 k = j + 2; g_title_work.spr[((i * 2) | (((u32)sp << 1) & 1U)) + k].half[g_game_state_hi.buf_idx].clut = 0; }
                    }
                    col = g_title_work.pulse_val + 0x80;
                    sp->s.b = col;
                    sp->s.g = col;
                    sp->s.r = col;
                }
            } else {
                { u32 k = j + 2; g_title_work.spr[((i * 2) | (((u32)sp << 1) & 1U)) + k].half[g_game_state_hi.buf_idx].clut = 0x100; }
            }
            g_game_state_hi.ot_cur = prim_draw_sprt(g_game_state_hi.ot_cur, sp, 0, 0);
        }
    }
}

void title_draw_difficulty_menu(s32 arg0) {
    extern s32 prim_draw_sprt(s32, TitleDiffSprite *, s32, s32);
    extern OtStruct g_game_state_hi;
    extern Menu0C1C g_title_work;
    extern TitleDiffSprite g_title_menu_sprites[52][2];

    u32 i, j;
    s32 sel;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; ) {
            u32 off = ((i + 0xD) * 2 + j) * sizeof(TitleDiffSprite) * 2;
            TitleDiffSprite *p;
            u8 col;
            do { p = (TitleDiffSprite *)((u8 *)&g_title_work.sprites[0][0] + off); } while (0);
            col = g_title_work.fade_in_rgb;
            j++;
            p->b = col;
            p->g = col;
            p->r = col;
            if (((u32)j << 1) & 1U) { p->r = off; }
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            if (g_title_work.sub_choice == 1) {
                g_title_work.sprites[0x1A + j][g_game_state_hi.buf_idx].clut = 0x100;
                if (j == 0) {
                    g_title_work.sprites[0x1C][g_game_state_hi.buf_idx].clut = 0;
                } else {
                    g_title_work.sprites[0x1C + j][g_game_state_hi.buf_idx].clut = 0;
                }
                sel = 1;
            } else {
                g_title_work.sprites[0x1C + j][g_game_state_hi.buf_idx].clut = 0x100;
                if (j == 0) {
                    g_title_work.sprites[0x1A][g_game_state_hi.buf_idx].clut = 0;
                } else {
                    g_title_work.sprites[0x1A + j][g_game_state_hi.buf_idx].clut = 0;
                }
                sel = 0;
            }
            g_title_work.sprites[0x1E + j][g_game_state_hi.buf_idx].clut = 0x100;
        } else {
            g_title_work.sprites[0x1A + j][g_game_state_hi.buf_idx].clut = 0x100;
            g_title_work.sprites[0x1C + j][g_game_state_hi.buf_idx].clut = 0x100;
            if (j == 0) {
                g_title_work.sprites[0x1E][g_game_state_hi.buf_idx].clut = 0;
            } else {
                g_title_work.sprites[0x1E + j][g_game_state_hi.buf_idx].clut = 0x100;
            }
            sel = 2;
        }
    }
    {
        TitleDiffSprite *p;
        OtStruct *g;
        u32 k;
        u8 val;
        do { p = &g_title_work.sprites[0x1A + sel * 2][0]; } while (0);
        i = 0;
        g = &g_game_state_hi;
        do { val = g_title_work.fade_in_rgb + g_title_work.pulse_val; k = 26; } while (0);
        p->b = val;
        p->g = val;
        p->r = val;
        if (((u32)arg0 << 1) & 1U) { p->r = arg0; }
    loop3:
        for (j = 0; j < 1; ) {
            do {
                g->ot_cur = prim_draw_sprt(g->ot_cur, &g_title_menu_sprites[k + j][0], 0, 0);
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

void title_draw_character_menu(s32 arg0) {
    extern s32 prim_draw_sprt(s32, TitleCharSprite *, s32, s32);
    extern Ovl03Global g_game_state_hi;
    extern Ovl03Data g_title_work;

    TitleCharSprite *it;
    u32 i;
    u32 j;
    u32 sel;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            u8 val;
            it = &g_title_work.items[k_title_char_menu_spr_offsets[i] + j][0];
            val = g_title_work.fade_in_rgb;
            it->b = val;
            it->g = val;
            it->r = val;
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            switch (g_title_char_menu_cursor) {
            case TITLE_CHAR_SEL_LEON:
                g_title_work.items[14 + j][g_game_state_hi.buf_idx].clut = 0x100;
                if (j == 0) {
                    g_title_work.items[8][g_game_state_hi.buf_idx].clut = 0;
                } else {
                    g_title_work.items[8 + j][g_game_state_hi.buf_idx].clut = 0;
                }
                sel = 0;
                break;
            case TITLE_CHAR_SEL_CLAIRE:
                g_title_work.items[8 + j][g_game_state_hi.buf_idx].clut = 0x100;
                if (j == 0) {
                    g_title_work.items[14][g_game_state_hi.buf_idx].clut = 0;
                } else {
                    g_title_work.items[14 + j][g_game_state_hi.buf_idx].clut = 0;
                }
                sel = 2;
                break;
            }
            g_title_work.items[30 + j][g_game_state_hi.buf_idx].clut = 0x100;
        } else {
            g_title_work.items[8 + j][g_game_state_hi.buf_idx].clut = 0x100;
            g_title_work.items[14 + j][g_game_state_hi.buf_idx].clut = 0x100;
            if (j == 0) {
                g_title_work.items[30][g_game_state_hi.buf_idx].clut = 0;
            } else {
                g_title_work.items[30 + j][g_game_state_hi.buf_idx].clut = 0x100;
            }
            sel = 4;
        }
    }
    i = 0;
    {
        u32 idx = k_title_char_menu_spr_offsets[sel >> 1];
        Ovl03Global *g = &g_game_state_hi;
        u8 val;
        it = &g_title_work.items[idx][0];
        val = g_title_work.fade_in_rgb + g_title_work.pulse_val;
        it->b = val;
        it->g = val;
        it->r = val;
    loop3:
        for (j = 0; j < 1; ) {
            do {
                g->ot_cur = prim_draw_sprt(g->ot_cur, &g_title_work.items[k_title_char_menu_spr_offsets[i] + j][0], 0, 0);
                j++;
            } while (0);
        }
        i++;
        if (i < 3) {
            goto loop3;
        }
    }
}

void title_draw_randomizer_menu(s32 arg0) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern TitleRandDrawGameHiView g_game_state_hi;
    extern TitleRandDrawWorkView g_title_work;

    u32 i;
    u32 j;
    u32 sel;
    Sprite40 *sp;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            sp = &g_title_work.spr[k_title_rand_menu_spr_offsets[i] + j];
            c = g_title_work.fade_in_rgb;
            sp->pkt[0].b = c;
            sp->pkt[0].g = c;
            sp->pkt[0].r = c;
        }
    }

    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            switch (g_title_char_menu_cursor) {
            case TITLE_RAND_SEL_OFF:
                g_title_work.spr[24 + j].pkt[g_game_state_hi.buf_idx].x0 = 0x100;
                if (j == 0) {
                    g_title_work.spr[22].pkt[g_game_state_hi.buf_idx].x0 = 0;
                } else {
                    g_title_work.spr[22 + j].pkt[g_game_state_hi.buf_idx].x0 = 0;
                }
                sel = 0;
                break;
            case TITLE_RAND_SEL_ON:
                g_title_work.spr[22 + j].pkt[g_game_state_hi.buf_idx].x0 = 0x100;
                if (j == 0) {
                    g_title_work.spr[24].pkt[g_game_state_hi.buf_idx].x0 = 0;
                } else {
                    g_title_work.spr[24 + j].pkt[g_game_state_hi.buf_idx].x0 = 0;
                }
                sel = 2;
                break;
            }
            g_title_work.spr[30 + j].pkt[g_game_state_hi.buf_idx].x0 = 0x100;
        } else {
            g_title_work.spr[22 + j].pkt[g_game_state_hi.buf_idx].x0 = 0x100;
            g_title_work.spr[24 + j].pkt[g_game_state_hi.buf_idx].x0 = 0x100;
            if (j == 0) {
                g_title_work.spr[30].pkt[g_game_state_hi.buf_idx].x0 = 0;
            } else {
                g_title_work.spr[30 + j].pkt[g_game_state_hi.buf_idx].x0 = 0x100;
            }
            sel = 4;
        }
    }

    sp = &g_title_work.spr[k_title_rand_menu_spr_offsets[sel >> 1]];
    c = g_title_work.fade_in_rgb + g_title_work.pulse_val;
    sp->pkt[0].b = c;
    sp->pkt[0].g = c;
    sp->pkt[0].r = c;

    i = 0;
    {
        TitleRandDrawGameHiView *df = &g_game_state_hi;
    loop3:
        for (j = 0; j < 1; j++) {
            df->ot_cur = prim_draw_sprt(df->ot_cur, &g_title_work.spr[k_title_rand_menu_spr_offsets[i] + j], 0, 0);
        }
        i++;
        if (i < 3) goto loop3;
        if (((u32)df << 1) & 1U) {
            s32 t = (s32)i;
            t = (t ^ 1) + (s32)k_title_rand_menu_spr_offsets[0];
            t = (t ^ 2) + (s32)k_title_rand_menu_spr_offsets[1];
            t = (t ^ 3) + (s32)k_title_rand_menu_spr_offsets[2];
            t = (t ^ 4) + (s32)k_title_rand_menu_spr_offsets[0];
            t = (t ^ 5) + (s32)k_title_rand_menu_spr_offsets[1];
            t = (t ^ 6) + (s32)k_title_rand_menu_spr_offsets[2];
            t = (t ^ 7) + (s32)k_title_rand_menu_spr_offsets[0];
            t = (t ^ 8) + (s32)k_title_rand_menu_spr_offsets[1];
            t = (t ^ 9) + (s32)k_title_rand_menu_spr_offsets[2];
            t = (t ^ 10) + (s32)k_title_rand_menu_spr_offsets[0];
            t = (t ^ 11) + (s32)k_title_rand_menu_spr_offsets[1];
            t = (t ^ 12) + (s32)k_title_rand_menu_spr_offsets[2];
            t = (t ^ 13) + (s32)k_title_rand_menu_spr_offsets[0];
            t = (t ^ 14) + (s32)k_title_rand_menu_spr_offsets[1];
            t = (t ^ 15) + (s32)k_title_rand_menu_spr_offsets[2];
            t = (t ^ 16) + (s32)k_title_rand_menu_spr_offsets[0];
            t = (t ^ 17) + (s32)k_title_rand_menu_spr_offsets[1];
            t = (t ^ 18) + (s32)k_title_rand_menu_spr_offsets[2];
            t = (t ^ 19) + (s32)k_title_rand_menu_spr_offsets[0];
            t = (t ^ 20) + (s32)k_title_rand_menu_spr_offsets[1];
            df->ot_cur = t;
        }
    }
}

void title_draw_violence_menu(s32 arg0) {
    extern void *prim_draw_sprt(void *, void *, s32, s32);
    extern TitleViolenceGameHiView g_game_state_hi;
    extern Ovl03Menu g_title_work;
    extern Sprt28 g_title_menu_sprites[];

    u32 i;
    u32 j;
    s32 sel;
    Sprt28 *sp;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 1; j++) {
            sp = &g_title_menu_sprites[k_title_violence_spr_offsets[i] + j];
            sp->r = sp->g = sp->b = ((Ovl03Menu *)((u8 *)g_title_menu_sprites - 0x1C))->fade_in_rgb;
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            g_title_work.sub[20 + j][g_game_state_hi.buf_idx].clut = 0;
            g_title_work.sub[16 + j][g_game_state_hi.buf_idx].clut = 0;
            g_title_work.sub[12 + j][g_game_state_hi.buf_idx].clut = 0;
            g_title_work.sub[10 + j][g_game_state_hi.buf_idx].clut = 0;
            sel = (g_game_state_save_hi.opt_flags >> 2) & 3;
        } else {
            g_title_work.sub[20 + j][g_game_state_hi.buf_idx].clut = 0x100;
            g_title_work.sub[16 + j][g_game_state_hi.buf_idx].clut = 0x100;
            g_title_work.sub[12 + j][g_game_state_hi.buf_idx].clut = 0x100;
            g_title_work.sub[10 + j][g_game_state_hi.buf_idx].clut = 0x100;
            if (j == 0) {
                g_title_work.sub[30][g_game_state_hi.buf_idx].clut = 0;
            } else {
                g_title_work.sub[30 + j][g_game_state_hi.buf_idx].clut = 0x100;
            }
            sel = 3;
        }
    }
    {
        Ovl03Menu *m;
        sp = &g_title_menu_sprites[k_title_violence_spr_offsets[sel + 2]];
        m = (Ovl03Menu *)((u8 *)g_title_menu_sprites - 0x1C);
        sp->r = sp->g = sp->b = m->fade_in_rgb + m->pulse_val;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            void *ot = g_game_state_hi.ot_cur;
            u32 da = (u32)&g_game_state_save_hi ^ (u32)&g_title_work;
            u32 db = da ^ (u32)&g_game_state_hi;
            da ^= db;
            g_game_state_hi.ot_cur = prim_draw_sprt(ot, &g_title_menu_sprites[k_title_violence_spr_offsets[i] + j], 0, 0);
        }
    }
    for (j = 0; j < 1; j++) {
        g_game_state_hi.ot_cur = prim_draw_sprt(g_game_state_hi.ot_cur, &g_title_menu_sprites[k_title_violence_spr_offsets[((g_game_state_save_hi.opt_flags >> 2) & 3) + 2] + j], 0, 0);
    }
}

void title_draw_blood_color_menu(s32 arg0) {
    extern s32 prim_draw_sprt(s32, TitleBloodSprite *, s32, s32);
    extern TitleBloodDrawGameView g_game_state;
    extern OtStruct g_game_state_hi;
    extern TitleBloodDrawWorkView g_title_work;

    TitleBloodSprite sp = k_title_blood_menu_sprite_init;
    u32 i, j;
    s32 sel;
    OtStruct *ot;
    TitleBloodSprite *p;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 1; j++) {
            u8 c;
            p = &g_title_work.sprites[k_title_blood_spr_offsets[i] + j][0];
            c = g_title_work.fade_in_rgb;
            p->b = c;
            p->g = c;
            p->r = c;
        }
    }
    for (j = 0; j < 1; j++) {
        sel = 0;
        if (arg0 == 0) {
            g_title_work.sprites[0x1E + j][g_game_state_hi.buf_idx].clut = 0x100;
            if (j == 0) {
                g_title_work.sprites[0x12][g_game_state_hi.buf_idx].clut = 0;
            } else {
                g_title_work.sprites[0x12 + j][g_game_state_hi.buf_idx].clut = 0x100;
            }
        } else {
            g_title_work.sprites[0x12 + j][g_game_state_hi.buf_idx].clut = 0x100;
            if (j == 0) {
                g_title_work.sprites[0x1E][g_game_state_hi.buf_idx].clut = 0;
            } else {
                g_title_work.sprites[0x1E + j][g_game_state_hi.buf_idx].clut = 0x100;
            }
            sel = 1;
        }
    }
    i = 0;
    {
        u8 c;
        u16 *base = k_title_blood_spr_offsets;
        u16 *tp = &base[sel];
        ot = &g_game_state_hi;
        p = &g_title_work.sprites[*tp][0];
        c = g_title_work.fade_in_rgb + g_title_work.pulse_val;
        p->b = c;
        p->g = c;
        p->r = c;
    }
loop3:
    for (j = 0; j < 1; j++) {
        ot->ot_cur = prim_draw_sprt(ot->ot_cur, &g_title_work.sprites[k_title_blood_spr_offsets[i] + j][0], 0, 0);
    }
    i++;
    if (i < 2) {
        goto loop3;
    }
    sp.clut = (g_game_state.opt_flags & 3) << 5;
    g_game_state.ot_cur = prim_draw_sprt(g_game_state.ot_cur, &sp, 0, 0);
    if (((u32)i << 1) & 1U) { ot->ot_cur = 0; }
}

void title_draw_option_toggle_menu(s32 arg0) {
    extern s32 prim_draw_sprt(s32, Poly28 *, s32, s32);
    extern TitleOptToggleGameHiView g_game_state_hi;
    extern TitleOptToggleWorkView g_title_work;

    u32 i, j;
    s32 sel;
    Poly28 *p;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            p = &g_title_work.polys[i * 2 + (0x20 + j)];
            c = g_title_work.fade_in_rgb;
            p->c.b = c;
            p->c.g = c;
            p->c.r = c;
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            if (g_game_state_hi.stereo_mode != 0) {
                g_title_work.polys[0x20 + j].sub[g_game_state_hi.buf_idx].clut = 0x100;
                if (j == 0) {
                    g_title_work.polys[0x22].sub[g_game_state_hi.buf_idx].clut = 0;
                } else {
                    g_title_work.polys[0x22 + j].sub[g_game_state_hi.buf_idx].clut = 0;
                }
                sel = 1;
            } else {
                if (j == 0) {
                    g_title_work.polys[0x20].sub[g_game_state_hi.buf_idx].clut = 0;
                } else {
                    g_title_work.polys[0x20 + j].sub[g_game_state_hi.buf_idx].clut = 0;
                }
                g_title_work.polys[0x22 + j].sub[g_game_state_hi.buf_idx].clut = 0x100;
                sel = 0;
            }
            g_title_work.polys[0x24 + j].sub[g_game_state_hi.buf_idx].clut = 0x100;
        } else {
            g_title_work.polys[0x20 + j].sub[g_game_state_hi.buf_idx].clut = 0x100;
            g_title_work.polys[0x22 + j].sub[g_game_state_hi.buf_idx].clut = 0x100;
            if (j == 0) {
                g_title_work.polys[0x24].sub[g_game_state_hi.buf_idx].clut = 0;
            } else {
                g_title_work.polys[0x24 + j].sub[g_game_state_hi.buf_idx].clut = 0x100;
            }
            sel = 2;
        }
    }
    {
        TitleOptToggleGameHiView *ot;
        u32 k;
        p = &g_title_work.polys[0x20 + sel * 2];
        i = 0;
        ot = &g_game_state_hi;
        c = g_title_work.fade_in_rgb + g_title_work.pulse_val;
        k = 0x20;
        p->c.b = c;
        p->c.g = c;
        p->c.r = c;
    loop3:
        for (j = 0; j < 1; j++) {
            ot->ot_cur = prim_draw_sprt(ot->ot_cur, &g_title_work.polys[k + j], 0, 0);
        }
        if (((u32)k << 1) & 1U) { k += 1; }
        i++;
        k += 2;
        if (i < 3) {
            goto loop3;
        }
        if (((u32)ot << 1) & 1U) {
            s32 t = (s32)g_title_work.fade_in_rgb;
            t = (t ^ 1) + (s32)g_title_work.pulse_val;
            t = (t ^ 2) + (s32)g_title_work.pulse_val;
            t = (t ^ 3) + (s32)g_title_work.pulse_val;
            t = (t ^ 4) + (s32)g_title_work.pulse_val;
            t = (t ^ 5) + (s32)g_title_work.pulse_val;
            t = (t ^ 6) + (s32)g_title_work.pulse_val;
            t = (t ^ 7) + (s32)g_title_work.pulse_val;
            t = (t ^ 8) + (s32)g_title_work.pulse_val;
            t = (t ^ 9) + (s32)g_title_work.pulse_val;
            t = (t ^ 10) + (s32)g_title_work.pulse_val;
            t = (t ^ 11) + (s32)g_title_work.pulse_val;
            t = (t ^ 12) + (s32)g_title_work.pulse_val;
            t = (t ^ 13) + (s32)g_title_work.pulse_val;
            t = (t ^ 14) + (s32)g_title_work.pulse_val;
            t = (t ^ 15) + (s32)g_title_work.pulse_val;
            ot->ot_cur = t;
        }
    }
}

void title_draw_extra_menu(void) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern TitleExtraDrawGameHiView g_game_state_hi;
    extern Ovl03Work g_title_work;

    u32 i;
    u32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
        }
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            Poly20 *p = &g_title_work.items[i * 2 + (39 + j)].p[0];
            p->b = 0x80;
            p->g = 0x80;
            p->r = 0x80;
            if (i == g_title_work.cursor_idx) {
                u8 c;
                if (j == 0) {
                    g_title_work.items[39 + i * 2].p[g_game_state_hi.buf_idx].clut = 0;
                } else {
                    g_title_work.items[39 + i * 2 + j].p[g_game_state_hi.buf_idx].clut = 0;
                }
                c = g_title_work.pulse_val + 0x80;
                p->b = c;
                p->g = c;
                p->r = c;
            } else {
                g_title_work.items[39 + i * 2 + j].p[g_game_state_hi.buf_idx].clut = 0x100;
            }
            g_game_state_hi.ot_cur = prim_draw_sprt(g_game_state_hi.ot_cur, &g_title_work.items[i * 2 + (39 + j)], 0, 0);
        }
    }
}

void title_draw_extra_banner(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 prim_draw_sprt();
    extern s32 prim_set_semi_trans_ft4();
    extern TitleBannerGameView g_game_state;
    extern TitleBannerGameHiView g_game_state_hi;
    extern TitleBannerWorkView g_title_work;

    u32 i;
    s32 *p1480;
    TitleBannerGameHiView *df;
    s8 *base;
    s8 *s0;
    s32 off;

    i = 0;
    p1480 = &g_title_extra_tex_info;
    df = &g_game_state_hi;
    base = (s8 *)&g_title_work;
    s0 = &g_title_work.items[0].r;
    off = 0x6E0;
    do {
        TitleBannerSlot *slot = (TitleBannerSlot *)((u32)off + (u32)base);
        slot->tex_info = p1480;
        slot->depth = 0;
        slot->b = arg0;
        slot->g = arg0;
        slot->r = arg0;
        if (arg2 != 0) {
            prim_set_semi_trans_ft4(s0, 0);
        } else {
            prim_set_semi_trans_ft4(s0, 1);
        }
        off += 0x28;
        df->ot_cur = prim_draw_sprt(df->ot_cur, s0, 0, 0);
        s0 += 0x28;
        i += 1;
    } while (i < 4U);
    g_title_work.banner_tex_info = &g_title_extra_tex_info;
    g_title_work.items[4].depth = 0x200;
    g_title_work.items[4].b = arg1;
    g_title_work.items[4].g = arg1;
    g_title_work.items[4].r = arg1;
    g_game_state.ot_cur = prim_draw_sprt(g_game_state.ot_cur, &g_title_work.items[4].r, 0, 0);
}

void title_draw_prompt_sprite(s32 arg0) {
    extern s32 prim_draw_sprt();
    extern TitlePromptGameHiView g_game_state_hi;
    extern TitlePromptWorkSlot g_title_work[];

    u32 i;

    for (i = 0; i < 1U; i++) {
        g_title_work[i].b = (u8)arg0;
        g_title_work[i].g = (u8)arg0;
        g_title_work[i].r = (u8)arg0;
        g_game_state_hi.ot_cur = prim_draw_sprt(g_game_state_hi.ot_cur, &g_title_work[i].r, 0, 0);
    }
}

void title_draw_backdrop_ui(void) {
    extern s32 prim_draw_sprt();
    extern TitleBackdropGameView g_game_state;

    g_game_state.ot_cur = prim_draw_sprt(g_game_state.ot_cur, &g_title_backdrop_ui_sprite, 0, 0);
    title_draw_subtitle_sprite();
}

void title_draw_logo(void) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern TitleLogoGameView g_game_state;
    extern TitleLogoWorkView g_title_work;

    s16 y;

    if (g_title_work.flash_alpha != 0) {
        g_title_work.flash_alpha -= 2;
    }
    if (g_title_work.logo_drop_timer >= 0) {
        g_title_work.logo_drop_timer--;
        g_title_work.logo_y_ofs = ((g_title_work.logo_drop_timer * 46) * g_title_work.logo_drop_timer) / 484 - 46;
    }
    y = g_title_work.logo_y_ofs + 76;
    g_title_work.logo_spr0_y = y;
    g_title_work.logo_spr1_y = y;
    g_title_work.logo_spr2_y = y;
    g_game_state.ot_cur = prim_draw_sprt(g_game_state.ot_cur, g_title_work.logo_spr0, 0, 0);
    g_game_state.ot_cur = prim_draw_sprt(g_game_state.ot_cur, g_title_work.logo_spr1, 0, 0);
    g_game_state.ot_cur = prim_draw_sprt(g_game_state.ot_cur, g_title_work.logo_spr2, 0, 0);
}

void title_draw_subtitle_sprite(void) {
    extern s32 prim_draw_sprt();
    extern TitleSubtitleGameView g_game_state;

    g_game_state.ot_cur = prim_draw_sprt(g_game_state.ot_cur, &g_title_subtitle_sprite, 0, 0);
}

void title_draw_flash_overlay(void) {
    extern s32 prim_draw_tile();
    extern TitleFlashGameView g_game_state;
    extern TitleFlashWorkView g_title_work;

    g_title_flash_overlay_poly.r2 = g_title_work.flash_alpha;
    g_title_flash_overlay_poly.g2 = g_title_work.flash_alpha;
    g_title_flash_overlay_poly.b2 = g_title_work.flash_alpha;
    g_title_flash_overlay_poly.r = g_title_work.flash_alpha;
    g_title_flash_overlay_poly.g = g_title_work.flash_alpha;
    g_title_flash_overlay_poly.b = g_title_work.flash_alpha;
    do {
        if (g_title_work.flash_alpha > 0) {
            g_game_state.ot_cur = prim_draw_tile(g_game_state.ot_cur, &g_title_flash_overlay_poly);
            g_game_state.ot_cur = prim_draw_tile(g_game_state.ot_cur, (u8 *)&g_title_flash_overlay_poly + 0x20);
        }
    } while (0);
}
