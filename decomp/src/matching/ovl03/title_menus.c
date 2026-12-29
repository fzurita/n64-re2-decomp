/* Merged Pure-C TU: ovl03/ovl03_mod_02 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "common.h"
#include "types.h"

typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u8 pad1825C[2];
    u16 f1825E;
    u8 pad18260[8];
    u32 f18268;
    u8 pad1826C[0x96F6];
    u8 f21962;
} GameState;
typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 f03;
    u8 pad04[1];
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 pad0C[1];
    u8 f0D;
} Ovl03State;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x258];
        u32 f258;
        u8 pad25C[2];
        u16 f25E;
        u8 pad260[8];
        u32 f268;
        u8 pad26C[0x7D94];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 f1962;
    } s20000;
} GameState_u1_2;
typedef struct {
    u8 f00;
    u8 f01;
    s8 f02;
    u8 f03;
    u8 f04;
    s8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    s8 f0D;
} Ovl03State_u1_2;
typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0x18000 - 8];
    struct {
        u8 pad0[0x258];
        u32 f258;
        u8 pad25C[2];
        u16 f25E;
        u8 pad260[8];
        u32 f268;
        u8 pad26C[0x19A3C - 0x1826C];
        u32 f1A3C;
        u8 pad1A40[0x20000 - 0x19A40];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 f1962;
    } s20000;
} GameState_u1;
typedef struct {
    u8 pad00[2];
    s8 f02;
    u8 f03;
    u8 pad04;
    s8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 pad0C;
    u8 f0D;
} Ovl03State_u1;
typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u8 pad1825C[2];
    u16 f1825E;
    u8 pad18260[8];
    u32 f18268;
    u8 pad1826C[0x2CD];
    u8 f18539;
} GState;
typedef struct {
    u8 f00;
    u8 f01;
    s8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
} MenuState;
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad0[0x19A34];
    s32 unk19A3C;
    u8 pad1[0x7F22];
    u8 unk21962;
} S_800c76b0;
typedef struct {
    u8 pad[0x19A3C];
    u32 unk19A3C;
} S_800c76b0_u4;
typedef struct {
    u8 pad[0x19A3C];
    u32 f19A3C;
} S_800c76b0_u6;
typedef struct {
    u8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    s8 f5;
    s8 f6;
    s8 f7;
    s8 f8;
    s8 f9;
    s8 fA;
    s8 fB;
    s8 fC;
    s8 fD;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s32 f18;
} S_80160c1c;
typedef struct {
    u8 pad[0x1825E];
    u16 f1825E;
} S_800c76b0_u8;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[7];
    u8 fA;
    u8 fB;
    u8 padC[4];
    s16 f10;
    s16 f12;
} S_80160c1c_u8;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[0x4];
    u8 f06;
    u8 f07;
    u8 f08;
    u8 pad09;
    u8 f0A;
    u8 f0B;
    u8 pad0C[0x4];
    s16 f10;
    s16 f12;
} S_c1c;
typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u8 pad1[0x2];
    u16 f1825E;
    u8 pad2[0x8];
    u32 f18268;
    u8 pad3[0x19A3C - 0x1826C];
    union { u32 w; struct { u32 hi:28; u32 b3:1; u32 b21:2; u32 b0:1; } b; } f19A3C;
    u8 pad4[0x21962 - 0x19A40];
    u8 f21962;
} S_c76b0;
typedef struct {
    u8 pad00[0x8];
    s16 f08;
    u8 pad0A[0x2];
    s16 f0C;
    u8 pad0E[0x2];
} Rect16;
typedef struct {
    u8 pad0[0x204];
    s32 f204;
    u8 pad1[0x258 - 0x208];
    u32 f258;
    u8 pad2[0x2];
    u16 f25E;
    u8 pad3[0x8];
    u32 f268;
    u8 pad4[0x1A3C - 0x26C];
    u32 f1A3C;
} S_df6b0;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 padB;
} Entry;
typedef struct {
    union {
        u32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f00;
    u16 f04;
    u16 f06;
    u8 f08;
    u8 f09;
    s16 f0A;
    void *f0C;
    u16 f10;
    u16 f12;
} Sprite;
typedef struct {
    u8 pad00[0x19A3C];
    u32 f19A3C;
} GState_u11;
typedef struct {
    u8 pad00[0x7A0];
    u16 f7A0;
    u16 f7A2;
    u8 pad7A4[0x10];
    u16 f7B4;
    u16 f7B6;
} Unk0c1c;
typedef struct {
    u8 pad00[2];
    u16 f02;
    u8 pad04[8];
} ItemC;
typedef struct {
    u8 pad00[0x18];
    ItemC items[16];
} MenuTbl;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 pad03[3];
    u16 f06;
    u8 pad08[2];
    s16 f0A;
    u8 pad0C[8];
} HalfSpr;
typedef union {
    struct {
        u8 f00;
        u8 f01;
        u8 f02;
        u8 pad03[3];
        u16 f06;
        u8 pad08[0x20];
    } s;
    HalfSpr half[2];
} Spr40;
typedef struct {
    u8 pad00[7];
    u8 f07;
    u8 pad08;
    u8 f09;
    u8 f0A;
    u8 pad0B[0x11];
    Spr40 spr[16];
} Ovl03Dat;
typedef struct {
    u8 pad00[0x204];
    s32 f204;
    u8 pad208[0x538 - 0x208];
    u8 f538;
} S_800df6b0;
typedef struct {
    u8 r, g, b, code;
    u16 f04;
    u16 f06;
    u8 f08;
    u8 f09;
    s16 clut;
    void *f0C;
    u16 f10;
    u16 f12;
} Sprite_u13;
typedef struct {
    u8 pad00[0x07];
    u8 f07;
    u8 pad08[3];
    u8 f0B;
    u8 pad0C[1];
    u8 f0D;
    u8 pad0E[0x0E];
    Sprite_u13 sprites[52][2];
} Menu0C1C;
typedef struct {
    u8 pad00[0x204];
    s32 f204;
    u8 pad208[0x330];
    u8 f538;
} OtStruct;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad03[7];
    s16 f0A;
    u8 pad0C[8];
} Sprite_u14;
typedef struct {
    u8 pad00[7];
    u8 f07;
    u8 pad08[3];
    u8 f0B;
    u8 pad0C[0x10];
    Sprite_u14 items[52][2];
} Ovl03Data;
typedef struct {
    u8 pad00[0x204];
    s32 f204;
    u8 pad208[0x330];
    u8 f538;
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
    u8 f07;
    u8 pad08[0x3];
    u8 f0B;
    u8 pad0C[0x10];
    Sprite40 spr[32];
} Ovl03Dat_u15;
typedef struct {
    u8 pad00[0x204];
    s32 f204;
    u8 pad208[0x330];
    u8 f538;
} S_df6b0_u15;
typedef struct {
    u8 r, g, b;
    u8 pad03[7];
    s16 w;
    u8 pad0C[0x1C];
} Sprt28;
typedef struct {
    u8 pad0[0xA];
    s16 f0A;
    u8 pad0C[8];
} Sub14;
typedef struct {
    u8 pad0[7];
    u8 f07;
    u8 pad08[3];
    u8 f0B;
    u8 pad0C[0x10];
    Sub14 sub[40][2];
} Ovl03Menu;
typedef struct {
    u8 pad0[0x204];
    void *f204;
    u8 pad208[0x330];
    u8 f538;
} GlobalDF6B0;
typedef struct {
    u8 pad0[0x1962];
    u8 f1962;
} GlobalE76B0;
typedef struct {
    u8 r, g, b, code;
    u16 f04;
    u16 f06;
    u8 f08;
    u8 f09;
    s16 clut;
    void *f0C;
    u16 f10;
    u16 f12;
} Sprite_u17;
typedef struct {
    u8 pad00[0x07];
    u8 f07;
    u8 pad08[3];
    u8 f0B;
    u8 pad0C[0x10];
    Sprite_u17 sprites[52][2];
} Menu0C1C_u17;
typedef struct {
    u8 pad00[0x18204];
    s32 f18204;
    u8 pad18208[0x975A];
    u8 f21962;
} GState_u17;
typedef struct {
    u8 pad00[0x0A];
    s16 clut;
    u8 pad0C[0x08];
} Sub20;
typedef union {
    struct {
        u8 r, g, b, code;
        u8 pad04[0x24];
    } c;
    Sub20 sub[2];
} Poly28;
typedef struct {
    u8 pad00[0x07];
    u8 f07;
    u8 pad08[3];
    u8 f0B;
    u8 pad0C[0x10];
    Poly28 polys[0x26];
} Menu0C1C_u18;
typedef struct {
    u8 pad00[0x204];
    s32 f204;
    u8 pad208[0x330];
    u8 f538;
    u8 f539;
} OtStruct_u18;
typedef struct {
    u8 pad0[0x204];
    s32 f204;
    u8 pad208[0x330];
    u8 f538;
} S_df6b0_u19;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad03[7];
    s16 f0A;
    u8 pad0C[8];
} Poly20;
typedef struct {
    Poly20 p[2];
} PolyPair;
typedef struct {
    u8 pad0[0x6];
    u8 f06;
    u8 f07;
    u8 pad8[0x14];
    PolyPair items[64];
} Ovl03Work;
typedef struct { u8 pad[0x18204]; s32 f18204; } S_c76b0_u20;
typedef struct { u8 pad[0x204]; s32 f204; } S_df6b0_u20;
typedef struct { u8 pad0[0x1C]; s8 r; s8 g; s8 b; u8 pad1F[7]; s16 f26; } PolyItem;
typedef struct {
    u8 pad_00[0x1C];
    s8 r;
    s8 g;
    s8 b;
    u8 pad_1F[7];
    s16 depth;
    s32 *tex_info;
} TitleBannerSlot;
typedef struct { u8 pad0[0x6E0]; PolyItem items[5]; s32 *f7A8; } S_160c1c;
typedef struct {
    u8 pad0[0x1C];
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 pad1F[9];
} Entry03;
typedef struct {
    u8 pad0[0x204];
    s32 unk204;
} S_800df6b0_u21;
typedef struct {
    u8 pad[0x18204];
    s32 f18204;
} S_800c76b0_u22;
typedef struct {
    u8 pad00[0x18204];
    s32 f18204;
} GState_u23;
typedef struct {
    u8 pad00[0x14];
    s16 f14;
    s16 f16;
    s32 f18;
    u8 pad1C[0x7A8];
    u8 f7C4[6];
    s16 f7CA;
    u8 pad7CC[0x20];
    u8 f7EC[6];
    s16 f7F2;
    u8 pad7F4[0x20];
    u8 f814[6];
    s16 f81A;
} Ovl03Dat_u23;
typedef struct {
    u8 pad[0x18204];
    s32 f18204;
} S_c76b0_u24;
typedef struct { u8 pad[0x18204]; s32 f18204; } S_800c76b0_u25;
typedef struct { u8 pad0[4]; u8 r, g, b; u8 pad7[0x1D]; u8 r2, g2, b2; u8 pad27; } S_80160888;
typedef struct { u8 pad0[0x14]; s16 f14; } S_80160c1c_u25;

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
extern GlobalE76B0 g_game_state_save_hi;
extern u16 k_title_violence_spr_offsets[];
extern Sprite_u17 k_title_blood_menu_sprite_init;
extern u16 k_title_blood_spr_offsets[4];
extern s32 g_title_backdrop_ui_sprite;
extern s32 g_title_subtitle_sprite;
extern S_80160888 g_title_flash_overlay_poly;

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

    switch (g_title_work.f03) {
    case 0:
        g_title_char_menu_cursor = 0;
        g_title_work.f0A = 0x80;
        g_title_work.f08 = 2;
        g_title_work.f09 = 0;
        g_title_work.f0B = 0;
        g_title_work.f07 = 0;
        g_title_rand_menu_closing = 0;
        g_title_work.f03 = 1;
    case 1:
        g_title_work.f0A -= 0x10;
        g_title_work.f09++;
        g_title_work.f0B += 0x10;
        if (g_title_work.f09 == 8) {
            g_title_work.f0A = 0;
            g_title_work.f0B = 0x80;
            g_title_work.f03++;
        }
        break;
    case 2:
        if (g_game_state.f1825E & 0x4000) {
            if (g_title_work.f06 == 0) {
                g_title_work.f06++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_game_state.f1825E & 0x1000) {
            if (g_title_work.f06 != 0) {
                g_title_work.f06--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_title_work.f06 == 0) {
            if ((g_game_state.f1825E & 0x8000) && g_title_char_menu_cursor != 0) {
                g_title_char_menu_cursor--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if (g_game_state.f1825E & 0x2000) {
                if (g_title_char_menu_cursor == 0) {
                    g_title_char_menu_cursor = 1;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
        }
        g_title_work.f07 += g_title_work.f08;
        if (g_title_work.f07 == 0 || g_title_work.f07 >= 0x31) {
            g_title_work.f08 *= -1;
        }
        if (g_game_state.f18268 & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_title_work.f03 = 3;
        }
        if ((g_game_state.f18268 & 0x1000) || (g_game_state.f18258 & 0x800)) {
            if (g_title_work.f06 == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_title_work.f03 = 3;
                g_title_work.f0D = 0;
            } else {
                g_title_work.f05 = 1;
                g_title_work.f02 = 4;
                g_game_state.f21962 &= 0xF;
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
                    g_game_state.f21962 |= n << 4;
                }
                sndmgr_queue_sfx_3d(0x04060000, 0);
            }
        }
        break;
    case 3:
        g_title_rand_menu_closing = 1;
        g_title_work.f07 = 0;
        g_title_work.f0A += 0x10;
        g_title_work.f0B -= 0x10;
        g_title_work.f09--;
        if (g_title_work.f09 == 0) {
            g_title_work.f0A = 0x80;
            g_title_work.f0B = 0;
            g_title_work.f06 = 1;
            g_title_work.f02 = 0;
            g_title_work.f03 = 0;
        }
        break;
    }
    title_draw_randomizer_menu(g_title_work.f06);
    title_draw_main_menu(1, 1, 0x1B, g_title_rand_menu_closing);
}

void title_menu_violence(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GameState_u1_2 g_game_state;
    extern Ovl03State_u1_2 g_title_work;

    switch (g_title_work.f03) {
    case 0:
        g_title_work.f0A = 0x80;
        g_title_work.f08 = 2;
        g_title_work.f09 = 0;
        g_title_work.f0B = 0;
        g_title_work.f07 = 0;
        g_title_violence_menu_closing = 0;
        g_title_work.f03 = 1;
        g_game_state.s20000.f1962 &= ~0xC;
    case 1:
        g_title_work.f0A -= 0x10;
        g_title_work.f09++;
        g_title_work.f0B += 0x10;
        if (g_title_work.f09 == 8) {
            g_title_work.f0A = 0;
            g_title_work.f0B = 0x80;
            g_title_work.f03++;
        }
        break;
    case 2:
        if (g_game_state.s18000.f25E & 0x4000) {
            if (g_title_work.f06 == 0) {
                g_title_work.f06++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_game_state.s18000.f25E & 0x1000) {
            if (g_title_work.f06 != 0) {
                g_title_work.f06--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_title_work.f06 == 0) {
            if ((g_game_state.s18000.f25E & 0x8000) && ((g_game_state.s20000.f1962 & 0xC) != 0)) {
                g_game_state.s20000.f1962 = (g_game_state.s20000.f1962 & ~0xC) | ((g_game_state.s20000.f1962 & 0xC) - 4);
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if ((g_game_state.s18000.f25E & 0x2000) && (((u32)(g_game_state.s20000.f1962 & 0xC) >> 2) < 2U)) {
                g_game_state.s20000.f1962 = (g_game_state.s20000.f1962 & ~0xC) | ((((u32)(g_game_state.s20000.f1962 & 0xC) >> 2) + 1) << 2);
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        g_title_work.f07 += g_title_work.f08;
        if ((u8)(g_title_work.f07 - 1) >= 0x30) {
            g_title_work.f08 *= -1;
        }
        if (g_game_state.s18000.f268 & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_title_work.f03 = 3;
        }
        if ((g_game_state.s18000.f268 & 0x1000) || (g_game_state.s18000.f258 & 0x800)) {
            if (g_title_work.f06 == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_title_work.f03 = 3;
                g_title_work.f0D = 0;
            } else {
                g_title_work.f05 = 1;
                g_title_work.f02 = 5;
                sndmgr_queue_sfx_3d(0x04060000, 0);
            }
        }
        break;
    case 3:
        g_title_violence_menu_closing = 1;
        g_title_work.f07 = 0;
        g_title_work.f0A += 0x10;
        g_title_work.f0B -= 0x10;
        g_title_work.f09--;
        if (g_title_work.f09 == 0) {
            g_title_work.f0A = 0x80;
            g_title_work.f0B = 0;
            g_title_work.f06 = 1;
            g_title_work.f02 = 0;
            g_title_work.f03 = 0;
        }
        break;
    }
    title_draw_violence_menu(g_title_work.f06);
    title_draw_main_menu(1, 1, 0x1B, g_title_violence_menu_closing);
}

void title_menu_blood_color(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GameState_u1 g_game_state;
    extern Ovl03State_u1 g_title_work;

    switch (g_title_work.f03) {
    case 0:
        g_title_work.f0A = 0x80;
        g_title_work.f08 = 2;
        g_title_work.f09 = 0;
        g_title_work.f0B = 0;
        g_title_work.f07 = 0;
        g_title_blood_menu_closing = 0;
        g_title_work.f03 = 1;
        g_game_state.s20000.f1962 &= 0xFC;
        /* fallthrough */
    case 1:
        g_title_work.f0A -= 0x10;
        g_title_work.f09++;
        g_title_work.f0B += 0x10;
        if (g_title_work.f09 == 8) {
            g_title_work.f0A = 0;
            g_title_work.f0B = 0x80;
            g_title_work.f03++;
        }
        break;
    case 2:
        if (g_game_state.s18000.f25E & 0x4000) {
            if (g_title_work.f06 == 0) {
                g_title_work.f06++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_game_state.s18000.f25E & 0x1000) {
            if (g_title_work.f06 != 0) {
                g_title_work.f06--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g_title_work.f06 == 0) {
            if (g_game_state.s18000.f25E & 0x8000) {
                s32 v = g_game_state.s20000.f1962 & 3;
                if (v != 0) {
                    g_game_state.s20000.f1962 = (g_game_state.s20000.f1962 & 0xFC) | (v - 1);
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if (g_game_state.s18000.f25E & 0x2000) {
                u32 v = g_game_state.s20000.f1962 & 3;
                if (v < 2U) {
                    g_game_state.s20000.f1962 = (g_game_state.s20000.f1962 & 0xFC) | (v + 1);
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
        }
        g_title_work.f07 += g_title_work.f08;
        if (g_title_work.f07 == 0 || g_title_work.f07 > 0x30) {
            g_title_work.f08 *= -1;
        }
        if (g_game_state.s18000.f268 & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_title_work.f03 = 3;
        }
        if ((g_game_state.s18000.f268 & 0x1000) || (g_game_state.s18000.f258 & 0x800)) {
            if (g_title_work.f06 == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_title_work.f03 = 3;
                g_title_work.f0D = 0;
            } else {
                g_game_state.s18000.f1A3C |= 0x20000;
                if (g_title_work.f0D == 1) {
                    g_game_state.s18000.f1A3C |= 0x20;
                }
                g_title_work.f05 = 1;
                g_title_work.f02 = 6;
                g_game_state.f00 = k_title_blood_mode_hi_tbl[g_game_state.s20000.f1962 & 3];
                g_game_state.f04 = k_title_blood_mode_lo_tbl[g_game_state.s20000.f1962 & 3];
            }
        }
        break;
    case 3:
        g_title_blood_menu_closing = 1;
        g_title_work.f07 = 0;
        g_title_work.f0A += 0x10;
        g_title_work.f0B -= 0x10;
        g_title_work.f09--;
        if (g_title_work.f09 == 0) {
            g_title_work.f0A = 0x80;
            g_title_work.f0B = 0;
            g_title_work.f06 = 1;
            g_title_work.f02 = 0;
            g_title_work.f03 = 0;
        }
        break;
    }
    title_draw_blood_color_menu(g_title_work.f06);
    title_draw_main_menu(1, 1, 0x1B, g_title_blood_menu_closing);
}

void title_menu_option_toggle(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GState g_game_state;
    extern MenuState g_title_work;

    switch (g_title_work.f03) {
        case 0:
            g_title_work.f0A = 0x80;
            g_title_work.f08 = 2;
            g_title_work.f09 = 0;
            g_title_work.f0B = 0;
            g_title_work.f07 = 0;
            g_title_opt_toggle_closing = 0;
            g_title_work.f03 = 1;
        case 1:
            g_title_work.f0A -= 0x10;
            g_title_work.f09++;
            g_title_work.f0B += 0x10;
            if (g_title_work.f09 == 8) {
                g_title_work.f0A = 0;
                g_title_work.f0B = 0x80;
                g_title_work.f03++;
            }
            break;
        case 2:
            if (g_game_state.f1825E & 0x4000) {
                if (g_title_work.f06 == 0) {
                    g_title_work.f06++;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if (g_game_state.f1825E & 0x1000) {
                if (g_title_work.f06 != 0) {
                    g_title_work.f06--;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if (g_title_work.f06 == 0) {
                if (g_game_state.f1825E & 0x8000) {
                    if (g_game_state.f18539 != 0) {
                        g_game_state.f18539 = 0;
                        sndmgr_queue_sfx_3d(0x04040000, 0);
                    }
                }
                if (g_game_state.f1825E & 0x2000) {
                    if (g_game_state.f18539 == 0) {
                        g_game_state.f18539 = 1;
                        sndmgr_queue_sfx_3d(0x04040000, 0);
                    }
                }
            }
            g_title_work.f07 += g_title_work.f08;
            if ((u8)(g_title_work.f07 - 1) >= 48) {
                g_title_work.f08 *= -1;
            }
            if (g_game_state.f18268 & 0x2000) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_title_work.f03 = 3;
                g_game_state.f18539 = g_title_work.f04;
            }
            if ((g_game_state.f18268 & 0x1000) || (g_game_state.f18258 & 0x800)) {
                bgm_ctrl_set_stereo_mode(g_game_state.f18539);
                if (g_title_work.f06 == 0) {
                    sndmgr_queue_sfx_3d(0x04060000, 0);
                } else {
                    sndmgr_queue_sfx_3d(0x04050000, 0);
                }
                g_title_work.f03 = 3;
            }
            break;
        case 3:
            g_title_work.f07 = 0;
            g_title_opt_toggle_closing = 1;
            g_title_work.f0A += 0x10;
            g_title_work.f0B -= 0x10;
            g_title_work.f09--;
            if (g_title_work.f09 == 0) {
                g_title_work.f0A = 0x80;
                g_title_work.f0B = 0;
                g_title_work.f06 = 2;
                g_title_work.f02 = 0;
                g_title_work.f03 = 0;
            }
            break;
    }
    title_draw_option_toggle_menu(g_title_work.f06);
    title_draw_main_menu(2, 2, 0x2F, g_title_opt_toggle_closing);
}

void title_substate_load_game(void) {
    extern s32 task_sleep();
    extern s32 title_load_main_graphics();
    extern S_800c76b0 g_game_state;
    extern u8 g_title_work;

    s32 temp_v1;
    s32 temp_v1_2;
    s32 *tbl;

    g_game_state.unk19A3C |= 0x400;
    g_screen_fade_ctrl[0xCB] = 0;
    mode_ovl_load_and_spawn(1, 2);
    task_sleep(1);
    g_screen_fade_ctrl[0xCB] = 1;
    tbl = k_title_blood_mode_hi_tbl;
    temp_v1 = g_game_state.unk21962 & 3;
    g_game_state.f0 = tbl[temp_v1];
    g_game_state.f4 = k_title_blood_mode_lo_tbl[temp_v1];
    temp_v1_2 = g_game_state.unk19A3C;
    if (temp_v1_2 & 0x400) {
        g_game_state.unk19A3C = temp_v1_2 & ~0x400;
        if (temp_v1_2 & 8) {
            g_title_work = 3;
        } else {
            title_load_main_graphics();
            g_title_work = 1;
        }
    } else {
        g_game_state.unk19A3C = temp_v1_2 & 0xFFFDFFFF;
        g_title_substate = 3;
    }
}

void title_substate_options(void) {
    extern s32 task_sleep();
    extern s32 title_load_main_graphics();
    extern S_800c76b0_u4 g_game_state;
    extern u8 g_title_work;

    g_game_state.unk19A3C |= 0x08000000;
    mode_ovl_load_and_spawn(1, 4);
    task_sleep(1);
    g_pause_disable_flag = 1;
    g_game_state.unk19A3C &= 0xF7FFFFFF;
    title_load_main_graphics();
    g_title_work = 1;
}

void title_substate_noop(void) {

}

void title_state_init_extra(void) {
    extern S_800c76b0_u6 g_game_state;
    extern S_80160c1c g_title_work;

    g_screen_overlay_mode = 0;
    if (g_game_state.f19A3C & 1) {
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
    if (g_game_state.f19A3C & 1) {
        main_queue_bg_image(0x14BC);
    } else {
        main_queue_bg_image(0x14BB);
    }
    title_init_sprites();
    g_title_work.f8 = 2;
    g_title_work.f6 = 0;
    g_title_work.f12 = 0;
    g_title_work.f10 = 0;
    g_title_work.f7 = 0;
    g_title_work.f1 = 0;
    g_title_work.f2 = 0;
    g_title_work.f3 = 0;
    g_title_work.fA = 0;
    g_title_work.fB = 0;
    g_title_work.f16 = 0xF0;
    g_title_work.f14 = 0;
    g_title_work.f18 = -1;
    g_title_work.f0++;
    fade_set_bg_clear_mode(0, 0);
    fade_stop_channel(0);
}

s32 title_state_run_extra(void) {
    return k_title_extra_substate_tbl[g_title_substate]();
}

void title_extra_fade_in(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern S_800c76b0_u8 g_game_state;
    extern S_80160c1c_u8 g_title_work;

    fade_set_channel_rect(3, 0x7C00, 0, 0);
    switch (g_title_work.f2) {
    case 0:
        g_title_work.fA += 2;
        title_draw_extra_banner(0, g_title_work.fA, 0);
        if ((s8)g_title_work.fA < 0) {
            g_title_work.fA = 0x80;
            g_title_work.f2++;
        }
        break;
    case 1:
        g_title_work.fB++;
        title_draw_extra_banner(g_title_work.fB, 0x80, 0);
        if ((s8)g_title_work.fB < 0) {
            g_title_work.fB = 0x80;
            g_title_work.f12 = -0x100;
            g_title_work.f10 = 0x5A00;
            g_title_work.f2++;
        }
        break;
    case 2:
        title_draw_extra_banner(0x80, 0x80, 0);
        g_title_work.f10 += g_title_work.f12;
        fade_set_channel_rect(3, g_title_work.f10, 0, 0);
        if (fade_is_channel_done(3) != 0) {
            sndmgr_queue_sfx_3d(0x04060000, 0);
            g_title_work.f12 = 0;
            g_title_work.f10 = -1;
            g_title_work.f1 = 1;
        }
        break;
    }
    if (g_game_state.f1825E & 0x9FF) {
        sndmgr_queue_sfx_3d(0x04060000, 0);
        g_title_work.f12 = -0x1000;
        g_title_work.f1++;
        if (g_title_work.f10 == 0) {
            g_title_work.f10 = 0x5A00;
        }
    }
}

void title_extra_menu_loop(void) {
    extern void task_sleep(s32);
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern void title_load_main_graphics(void);
    extern S_c76b0 g_game_state;
    extern S_c1c g_title_work;

    g_title_work.f10 += g_title_work.f12;
    fade_set_channel_rect(3, g_title_work.f10, 0, 0);
    if (fade_is_channel_done(3)) {
        g_title_work.f12 = 0;
        g_title_work.f10 = -1;
    }

    if ((g_game_state.f18268 & 0x1000) || (g_game_state.f18258 & 0x800)) {
        if (fade_is_channel_done(3)) {
            if (g_title_work.f06 == 0) {
                g_title_work.f00 = 2;
                g_title_work.f01 = 3;
                g_game_state.f19A3C.w |= 0x20000;
                sndmgr_queue_sfx_3d(0x04000000, 0);
                fade_start_channel(0x100, -0x800, 7, 1);
                while (!fade_is_channel_done(0)) {
                    title_draw_extra_banner(0x80, 0x80, 1);
                    title_draw_extra_menu();
                    task_sleep(1);
                }
                fade_start_channel(0x200, 0x80, 7, 1);
            } else {
                g_title_work.f00 = 1;
                g_game_state.f21962 = 0;
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_game_state.f19A3C.b.b3 = 0;
                g_game_state.f19A3C.b.b0 = 0;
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
            if (g_title_work.f06 != 0) {
                bgm_ctrl_load_player_se_bank(0x11, 0);
            }
            title_load_main_graphics();
            return;
        }
        g_title_work.f12 = -0x1000;
    }

    g_title_work.f07 += g_title_work.f08;
    if (g_title_work.f07 == 0 || g_title_work.f07 >= 0x31) {
        g_title_work.f08 *= -1;
    }

    if ((g_game_state.f1825E & 0x1000) && g_title_work.f06 == 1) {
        sndmgr_queue_sfx_3d(0x04040000, 0);
        g_title_work.f06 = 0;
    }
    if ((g_game_state.f1825E & 0x4000) && g_title_work.f06 == 0) {
        sndmgr_queue_sfx_3d(0x04040000, 0);
        g_title_work.f06 = 1;
    }

    g_title_work.f0A += 0x10;
    if ((s8)g_title_work.f0A < 0) {
        g_title_work.f0A = 0x80;
    }
    g_title_work.f0B += 0x10;
    if ((s8)g_title_work.f0B < 0) {
        g_title_work.f0B = 0x80;
    }

    title_draw_extra_banner(g_title_work.f0B, g_title_work.f0A, 0);
    title_draw_extra_menu();
}

void title_extra_mode_select(void) {
    extern s32 prim_draw_tile(s32, Rect16 *);
    extern void task_sleep(s32);
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern S_df6b0 g_game_state_hi;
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
            case 0:
                if (fade_is_channel_done(0)) {
                    state = 1;
                }
                break;
            case 1:
                t = 8;
                if (sel == 0 && (g_game_state_hi.f25E & 0x2000)) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                    state = 2;
                }
                if (sel == 1 && (g_game_state_hi.f25E & 0x8000)) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                    state = 3;
                }
                if ((g_game_state_hi.f268 & 0x1000) || (g_game_state_hi.f258 & 0x800)) {
                    if (sel == 0) {
                        sndmgr_queue_sfx_3d(0x04060000, 0);
                        mode = 1;
                    } else {
                        sndmgr_queue_sfx_3d(0x04060000, 0);
                        mode = 2;
                    }
                    state = 4;
                }
                if (g_game_state_hi.f268 & 0x2000) {
                    sndmgr_queue_sfx_3d(0x04050000, 0);
                    g_title_work = 1;
                    state = 4;
                }
                break;
            case 2:
                sel = 1;
                pos = 0x94 - ((0x94 * t) * t * t * t) / 0x1000;
                if (--t < 0) {
                    state = 0;
                }
                break;
            case 3:
                sel = 0;
                pos = ((0x94 * t) * t * t * t) / 0x1000;
                if (--t < 0) {
                    state = 0;
                }
                break;
            case 4:
                fade_start_channel(0x200, 0x555, 7, 0);
                fade_set_channel_rect(0, 0, 0, 0);
                state = 5;
            case 5:
                if (fade_is_channel_done(0)) {
                    fade_set_bg_clear_mode(2, 1);
                    switch (mode) {
                    case 1:
                        state = 6;
                        break;
                    case 2:
                        g_game_state_hi.f1A3C |= 8;
                    case 0:
                        task_resume(0);
                        task_exit();
                        break;
                    }
                }
                break;
            case 6:
                while (g_game_state_hi.f1A3C & 0x200) {
                    task_sleep(1);
                }
                fade_set_bg_clear_mode(0, 0);
                fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
                goto restart;
            }

            g_title_extra_curtain_rects[0].f0C = pos + 0x14;
            g_title_extra_curtain_rects[1].f08 = pos + 0x98;
            g_title_extra_curtain_rects[1].f0C = 0xA8 - pos;
            for (i = 0; i < 2; i++) {
                g_game_state_hi.f204 = prim_draw_tile(g_game_state_hi.f204, &g_title_extra_curtain_rects[i]);
            }
            task_sleep(1);
    }
}

void title_init_sprites(void) {
    extern void prim_set_semi_trans_ft4(Sprite *, u8);
    extern GState_u11 g_game_state;
    extern Unk0c1c g_title_work;
    extern Sprite g_title_menu_sprites[52][2];
    extern Entry *g_title_sprite_def_ptr;

    u32 i;
    u32 j;

    g_title_sprite_def_ptr = k_title_sprite_defs;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x34; j++) {
            Sprite *sp = &g_title_menu_sprites[j][i];
            sp->f00.w = 0x808080;
            sp->f00.b.b3 = 0;
            sp->f0C = &g_title_menu_tex_info;
            sp->f04 = g_title_sprite_def_ptr[j].f0;
            sp->f06 = g_title_sprite_def_ptr[j].f2;
            sp->f10 = g_title_sprite_def_ptr[j].f4;
            sp->f12 = g_title_sprite_def_ptr[j].f6;
            sp->f08 = g_title_sprite_def_ptr[j].f8;
            sp->f09 = g_title_sprite_def_ptr[j].f9;
            if (j < 0x2C) {
                sp->f0A = 0;
            } else if (j == 0x30) {
                sp->f0A = 0x140;
            } else if (j >= 0x31) {
                sp->f0C = &g_title_extra_tex_info;
                sp->f0A = 0;
            } else {
                sp->f0A = 0x100;
            }
            prim_set_semi_trans_ft4(sp, g_title_sprite_def_ptr[j].fA);
        }
    }
    if (g_game_state.f19A3C & 1) {
        g_title_work.f7A0 += 0x10;
        g_title_work.f7B4 += 0x10;
        g_title_work.f7A2 -= 4;
        g_title_work.f7B6 -= 4;
    }
}

void title_draw_main_menu(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern S_800df6b0 g_game_state_hi;
    extern Ovl03Dat g_title_work;
    extern MenuTbl *g_title_sprite_def_ptr;

    u32 i, j;
    s32 t;

    prim_reset_rdp_cache();
    if (arg3 != 0) {
        t = g_title_work.f09;
    } else {
        t = 8 - g_title_work.f09;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            Spr40 *sp = &g_title_work.spr[(i + 1) * 2 + j];
            MenuTbl *mt = g_title_sprite_def_ptr; u32 val = *(u16 *)((u8 *)mt + (i * 2 + j) * 12 + 0x1A);
            {
                u8 c80 = (u8)(0x80 | ((j << 1) & 1U));
                sp->s.f02 = c80;
                sp->s.f01 = c80;
                sp->s.f00 = c80;
            }
            sp->s.f06 = val;
            if (g_title_work.f09 != 0) {
                if ((s32)i == arg1) {
                    if (arg3 != 0) {
                        { u32 vt = val | ((val << 1) & 1U); if ((vt << 1) & 1U) { sp->s.f06 = 0; } sp->s.f06 = vt - ((u32)(arg2 * t * t * t * t) >> 12); }
                    } else {
                        if (((u32)sp << 1) & 1U) { sp->s.f06 = 0; }
                        sp->s.f06 -= arg2 - ((u32)(arg2 * t * t * t * t) >> 12);
                    }
                } else {
                    u8 col = g_title_work.f0A;
                    sp->s.f02 = col;
                    sp->s.f01 = col;
                    sp->s.f00 = col;
                }
            }
            if ((s32)i == arg0) {
                if (g_title_work.f09 == 8) {
                    if (j == 0) {
                        g_title_work.spr[i * 2 + 2].half[g_game_state_hi.f538].f0A = 0;
                    } else {
                        { u32 k = j + 2; g_title_work.spr[((i * 2) | (((u32)sp << 1) & 1U)) + k].half[g_game_state_hi.f538].f0A = 0; }
                    }
                } else {
                    u8 col;
                    if (j == 0) {
                        g_title_work.spr[i * 2 + 2].half[g_game_state_hi.f538].f0A = 0;
                    } else {
                        { u32 k = j + 2; g_title_work.spr[((i * 2) | (((u32)sp << 1) & 1U)) + k].half[g_game_state_hi.f538].f0A = 0; }
                    }
                    col = g_title_work.f07 + 0x80;
                    sp->s.f02 = col;
                    sp->s.f01 = col;
                    sp->s.f00 = col;
                }
            } else {
                { u32 k = j + 2; g_title_work.spr[((i * 2) | (((u32)sp << 1) & 1U)) + k].half[g_game_state_hi.f538].f0A = 0x100; }
            }
            g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, sp, 0, 0);
        }
    }
}

void title_draw_difficulty_menu(s32 arg0) {
    extern s32 prim_draw_sprt(s32, Sprite_u13 *, s32, s32);
    extern OtStruct g_game_state_hi;
    extern Menu0C1C g_title_work;
    extern Sprite_u13 g_title_menu_sprites[52][2];

    u32 i, j;
    s32 sel;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; ) {
            u32 off = ((i + 0xD) * 2 + j) * sizeof(Sprite_u13) * 2;
            Sprite_u13 *p;
            u8 col;
            do { p = (Sprite_u13 *)((u8 *)&g_title_work.sprites[0][0] + off); } while (0);
            col = g_title_work.f0B;
            j++;
            p->b = col;
            p->g = col;
            p->r = col;
            if (((u32)j << 1) & 1U) { p->r = off; }
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            if (g_title_work.f0D == 1) {
                g_title_work.sprites[0x1A + j][g_game_state_hi.f538].clut = 0x100;
                if (j == 0) {
                    g_title_work.sprites[0x1C][g_game_state_hi.f538].clut = 0;
                } else {
                    g_title_work.sprites[0x1C + j][g_game_state_hi.f538].clut = 0;
                }
                sel = 1;
            } else {
                g_title_work.sprites[0x1C + j][g_game_state_hi.f538].clut = 0x100;
                if (j == 0) {
                    g_title_work.sprites[0x1A][g_game_state_hi.f538].clut = 0;
                } else {
                    g_title_work.sprites[0x1A + j][g_game_state_hi.f538].clut = 0;
                }
                sel = 0;
            }
            g_title_work.sprites[0x1E + j][g_game_state_hi.f538].clut = 0x100;
        } else {
            g_title_work.sprites[0x1A + j][g_game_state_hi.f538].clut = 0x100;
            g_title_work.sprites[0x1C + j][g_game_state_hi.f538].clut = 0x100;
            if (j == 0) {
                g_title_work.sprites[0x1E][g_game_state_hi.f538].clut = 0;
            } else {
                g_title_work.sprites[0x1E + j][g_game_state_hi.f538].clut = 0x100;
            }
            sel = 2;
        }
    }
    {
        Sprite_u13 *p;
        OtStruct *g;
        u32 k;
        u8 val;
        do { p = &g_title_work.sprites[0x1A + sel * 2][0]; } while (0);
        i = 0;
        g = &g_game_state_hi;
        do { val = g_title_work.f0B + g_title_work.f07; k = 26; } while (0);
        p->b = val;
        p->g = val;
        p->r = val;
        if (((u32)arg0 << 1) & 1U) { p->r = arg0; }
    loop3:
        for (j = 0; j < 1; ) {
            do {
                g->f204 = prim_draw_sprt(g->f204, &g_title_menu_sprites[k + j][0], 0, 0);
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
    extern s32 prim_draw_sprt(s32, Sprite_u14 *, s32, s32);
    extern Ovl03Global g_game_state_hi;
    extern Ovl03Data g_title_work;

    Sprite_u14 *it;
    u32 i;
    u32 j;
    u32 sel;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            u8 val;
            it = &g_title_work.items[k_title_char_menu_spr_offsets[i] + j][0];
            val = g_title_work.f0B;
            it->b = val;
            it->g = val;
            it->r = val;
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            switch (g_title_char_menu_cursor) {
            case 0:
                g_title_work.items[14 + j][g_game_state_hi.f538].f0A = 0x100;
                if (j == 0) {
                    g_title_work.items[8][g_game_state_hi.f538].f0A = 0;
                } else {
                    g_title_work.items[8 + j][g_game_state_hi.f538].f0A = 0;
                }
                sel = 0;
                break;
            case 1:
                g_title_work.items[8 + j][g_game_state_hi.f538].f0A = 0x100;
                if (j == 0) {
                    g_title_work.items[14][g_game_state_hi.f538].f0A = 0;
                } else {
                    g_title_work.items[14 + j][g_game_state_hi.f538].f0A = 0;
                }
                sel = 2;
                break;
            }
            g_title_work.items[30 + j][g_game_state_hi.f538].f0A = 0x100;
        } else {
            g_title_work.items[8 + j][g_game_state_hi.f538].f0A = 0x100;
            g_title_work.items[14 + j][g_game_state_hi.f538].f0A = 0x100;
            if (j == 0) {
                g_title_work.items[30][g_game_state_hi.f538].f0A = 0;
            } else {
                g_title_work.items[30 + j][g_game_state_hi.f538].f0A = 0x100;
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
        val = g_title_work.f0B + g_title_work.f07;
        it->b = val;
        it->g = val;
        it->r = val;
    loop3:
        for (j = 0; j < 1; ) {
            do {
                g->f204 = prim_draw_sprt(g->f204, &g_title_work.items[k_title_char_menu_spr_offsets[i] + j][0], 0, 0);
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
    extern S_df6b0_u15 g_game_state_hi;
    extern Ovl03Dat_u15 g_title_work;

    u32 i;
    u32 j;
    u32 sel;
    Sprite40 *sp;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            sp = &g_title_work.spr[k_title_rand_menu_spr_offsets[i] + j];
            c = g_title_work.f0B;
            sp->pkt[0].b = c;
            sp->pkt[0].g = c;
            sp->pkt[0].r = c;
        }
    }

    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            switch (g_title_char_menu_cursor) {
            case 0:
                g_title_work.spr[24 + j].pkt[g_game_state_hi.f538].x0 = 0x100;
                if (j == 0) {
                    g_title_work.spr[22].pkt[g_game_state_hi.f538].x0 = 0;
                } else {
                    g_title_work.spr[22 + j].pkt[g_game_state_hi.f538].x0 = 0;
                }
                sel = 0;
                break;
            case 1:
                g_title_work.spr[22 + j].pkt[g_game_state_hi.f538].x0 = 0x100;
                if (j == 0) {
                    g_title_work.spr[24].pkt[g_game_state_hi.f538].x0 = 0;
                } else {
                    g_title_work.spr[24 + j].pkt[g_game_state_hi.f538].x0 = 0;
                }
                sel = 2;
                break;
            }
            g_title_work.spr[30 + j].pkt[g_game_state_hi.f538].x0 = 0x100;
        } else {
            g_title_work.spr[22 + j].pkt[g_game_state_hi.f538].x0 = 0x100;
            g_title_work.spr[24 + j].pkt[g_game_state_hi.f538].x0 = 0x100;
            if (j == 0) {
                g_title_work.spr[30].pkt[g_game_state_hi.f538].x0 = 0;
            } else {
                g_title_work.spr[30 + j].pkt[g_game_state_hi.f538].x0 = 0x100;
            }
            sel = 4;
        }
    }

    sp = &g_title_work.spr[k_title_rand_menu_spr_offsets[sel >> 1]];
    c = g_title_work.f0B + g_title_work.f07;
    sp->pkt[0].b = c;
    sp->pkt[0].g = c;
    sp->pkt[0].r = c;

    i = 0;
    {
        S_df6b0_u15 *df = &g_game_state_hi;
    loop3:
        for (j = 0; j < 1; j++) {
            df->f204 = prim_draw_sprt(df->f204, &g_title_work.spr[k_title_rand_menu_spr_offsets[i] + j], 0, 0);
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
            df->f204 = t;
        }
    }
}

void title_draw_violence_menu(s32 arg0) {
    extern void *prim_draw_sprt(void *, void *, s32, s32);
    extern GlobalDF6B0 g_game_state_hi;
    extern Ovl03Menu g_title_work;
    extern Sprt28 g_title_menu_sprites[];

    u32 i;
    u32 j;
    s32 sel;
    Sprt28 *sp;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 1; j++) {
            sp = &g_title_menu_sprites[k_title_violence_spr_offsets[i] + j];
            sp->r = sp->g = sp->b = ((Ovl03Menu *)((u8 *)g_title_menu_sprites - 0x1C))->f0B;
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            g_title_work.sub[20 + j][g_game_state_hi.f538].f0A = 0;
            g_title_work.sub[16 + j][g_game_state_hi.f538].f0A = 0;
            g_title_work.sub[12 + j][g_game_state_hi.f538].f0A = 0;
            g_title_work.sub[10 + j][g_game_state_hi.f538].f0A = 0;
            sel = (g_game_state_save_hi.f1962 >> 2) & 3;
        } else {
            g_title_work.sub[20 + j][g_game_state_hi.f538].f0A = 0x100;
            g_title_work.sub[16 + j][g_game_state_hi.f538].f0A = 0x100;
            g_title_work.sub[12 + j][g_game_state_hi.f538].f0A = 0x100;
            g_title_work.sub[10 + j][g_game_state_hi.f538].f0A = 0x100;
            if (j == 0) {
                g_title_work.sub[30][g_game_state_hi.f538].f0A = 0;
            } else {
                g_title_work.sub[30 + j][g_game_state_hi.f538].f0A = 0x100;
            }
            sel = 3;
        }
    }
    {
        Ovl03Menu *m;
        sp = &g_title_menu_sprites[k_title_violence_spr_offsets[sel + 2]];
        m = (Ovl03Menu *)((u8 *)g_title_menu_sprites - 0x1C);
        sp->r = sp->g = sp->b = m->f0B + m->f07;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            void *ot = g_game_state_hi.f204;
            u32 da = (u32)&g_game_state_save_hi ^ (u32)&g_title_work;
            u32 db = da ^ (u32)&g_game_state_hi;
            da ^= db;
            g_game_state_hi.f204 = prim_draw_sprt(ot, &g_title_menu_sprites[k_title_violence_spr_offsets[i] + j], 0, 0);
        }
    }
    for (j = 0; j < 1; j++) {
        g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, &g_title_menu_sprites[k_title_violence_spr_offsets[((g_game_state_save_hi.f1962 >> 2) & 3) + 2] + j], 0, 0);
    }
}

void title_draw_blood_color_menu(s32 arg0) {
    extern s32 prim_draw_sprt(s32, Sprite_u17 *, s32, s32);
    extern GState_u17 g_game_state;
    extern OtStruct g_game_state_hi;
    extern Menu0C1C_u17 g_title_work;

    Sprite_u17 sp = k_title_blood_menu_sprite_init;
    u32 i, j;
    s32 sel;
    OtStruct *ot;
    Sprite_u17 *p;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 1; j++) {
            u8 c;
            p = &g_title_work.sprites[k_title_blood_spr_offsets[i] + j][0];
            c = g_title_work.f0B;
            p->b = c;
            p->g = c;
            p->r = c;
        }
    }
    for (j = 0; j < 1; j++) {
        sel = 0;
        if (arg0 == 0) {
            g_title_work.sprites[0x1E + j][g_game_state_hi.f538].clut = 0x100;
            if (j == 0) {
                g_title_work.sprites[0x12][g_game_state_hi.f538].clut = 0;
            } else {
                g_title_work.sprites[0x12 + j][g_game_state_hi.f538].clut = 0x100;
            }
        } else {
            g_title_work.sprites[0x12 + j][g_game_state_hi.f538].clut = 0x100;
            if (j == 0) {
                g_title_work.sprites[0x1E][g_game_state_hi.f538].clut = 0;
            } else {
                g_title_work.sprites[0x1E + j][g_game_state_hi.f538].clut = 0x100;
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
        c = g_title_work.f0B + g_title_work.f07;
        p->b = c;
        p->g = c;
        p->r = c;
    }
loop3:
    for (j = 0; j < 1; j++) {
        ot->f204 = prim_draw_sprt(ot->f204, &g_title_work.sprites[k_title_blood_spr_offsets[i] + j][0], 0, 0);
    }
    i++;
    if (i < 2) {
        goto loop3;
    }
    sp.clut = (g_game_state.f21962 & 3) << 5;
    g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, &sp, 0, 0);
    if (((u32)i << 1) & 1U) { ot->f204 = 0; }
}

void title_draw_option_toggle_menu(s32 arg0) {
    extern s32 prim_draw_sprt(s32, Poly28 *, s32, s32);
    extern OtStruct_u18 g_game_state_hi;
    extern Menu0C1C_u18 g_title_work;

    u32 i, j;
    s32 sel;
    Poly28 *p;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            p = &g_title_work.polys[i * 2 + (0x20 + j)];
            c = g_title_work.f0B;
            p->c.b = c;
            p->c.g = c;
            p->c.r = c;
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            if (g_game_state_hi.f539 != 0) {
                g_title_work.polys[0x20 + j].sub[g_game_state_hi.f538].clut = 0x100;
                if (j == 0) {
                    g_title_work.polys[0x22].sub[g_game_state_hi.f538].clut = 0;
                } else {
                    g_title_work.polys[0x22 + j].sub[g_game_state_hi.f538].clut = 0;
                }
                sel = 1;
            } else {
                if (j == 0) {
                    g_title_work.polys[0x20].sub[g_game_state_hi.f538].clut = 0;
                } else {
                    g_title_work.polys[0x20 + j].sub[g_game_state_hi.f538].clut = 0;
                }
                g_title_work.polys[0x22 + j].sub[g_game_state_hi.f538].clut = 0x100;
                sel = 0;
            }
            g_title_work.polys[0x24 + j].sub[g_game_state_hi.f538].clut = 0x100;
        } else {
            g_title_work.polys[0x20 + j].sub[g_game_state_hi.f538].clut = 0x100;
            g_title_work.polys[0x22 + j].sub[g_game_state_hi.f538].clut = 0x100;
            if (j == 0) {
                g_title_work.polys[0x24].sub[g_game_state_hi.f538].clut = 0;
            } else {
                g_title_work.polys[0x24 + j].sub[g_game_state_hi.f538].clut = 0x100;
            }
            sel = 2;
        }
    }
    {
        OtStruct_u18 *ot;
        u32 k;
        p = &g_title_work.polys[0x20 + sel * 2];
        i = 0;
        ot = &g_game_state_hi;
        c = g_title_work.f0B + g_title_work.f07;
        k = 0x20;
        p->c.b = c;
        p->c.g = c;
        p->c.r = c;
    loop3:
        for (j = 0; j < 1; j++) {
            ot->f204 = prim_draw_sprt(ot->f204, &g_title_work.polys[k + j], 0, 0);
        }
        if (((u32)k << 1) & 1U) { k += 1; }
        i++;
        k += 2;
        if (i < 3) {
            goto loop3;
        }
        if (((u32)ot << 1) & 1U) {
            s32 t = (s32)g_title_work.f0B;
            t = (t ^ 1) + (s32)g_title_work.f07;
            t = (t ^ 2) + (s32)g_title_work.f07;
            t = (t ^ 3) + (s32)g_title_work.f07;
            t = (t ^ 4) + (s32)g_title_work.f07;
            t = (t ^ 5) + (s32)g_title_work.f07;
            t = (t ^ 6) + (s32)g_title_work.f07;
            t = (t ^ 7) + (s32)g_title_work.f07;
            t = (t ^ 8) + (s32)g_title_work.f07;
            t = (t ^ 9) + (s32)g_title_work.f07;
            t = (t ^ 10) + (s32)g_title_work.f07;
            t = (t ^ 11) + (s32)g_title_work.f07;
            t = (t ^ 12) + (s32)g_title_work.f07;
            t = (t ^ 13) + (s32)g_title_work.f07;
            t = (t ^ 14) + (s32)g_title_work.f07;
            t = (t ^ 15) + (s32)g_title_work.f07;
            ot->f204 = t;
        }
    }
}

void title_draw_extra_menu(void) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern S_df6b0_u19 g_game_state_hi;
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
            if (i == g_title_work.f06) {
                u8 c;
                if (j == 0) {
                    g_title_work.items[39 + i * 2].p[g_game_state_hi.f538].f0A = 0;
                } else {
                    g_title_work.items[39 + i * 2 + j].p[g_game_state_hi.f538].f0A = 0;
                }
                c = g_title_work.f07 + 0x80;
                p->b = c;
                p->g = c;
                p->r = c;
            } else {
                g_title_work.items[39 + i * 2 + j].p[g_game_state_hi.f538].f0A = 0x100;
            }
            g_game_state_hi.f204 = prim_draw_sprt(g_game_state_hi.f204, &g_title_work.items[i * 2 + (39 + j)], 0, 0);
        }
    }
}

void title_draw_extra_banner(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 prim_draw_sprt();
    extern s32 prim_set_semi_trans_ft4();
    extern S_c76b0_u20 g_game_state;
    extern S_df6b0_u20 g_game_state_hi;
    extern S_160c1c g_title_work;

    u32 i;
    s32 *p1480;
    S_df6b0_u20 *df;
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
        df->f204 = prim_draw_sprt(df->f204, s0, 0, 0);
        s0 += 0x28;
        i += 1;
    } while (i < 4U);
    g_title_work.f7A8 = &g_title_extra_tex_info;
    g_title_work.items[4].f26 = 0x200;
    g_title_work.items[4].b = arg1;
    g_title_work.items[4].g = arg1;
    g_title_work.items[4].r = arg1;
    g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, &g_title_work.items[4].r, 0, 0);
}

void title_draw_prompt_sprite(s32 arg0) {
    extern s32 prim_draw_sprt();
    extern S_800df6b0_u21 g_game_state_hi;
    extern Entry03 g_title_work[];

    u32 i;

    for (i = 0; i < 1U; i++) {
        g_title_work[i].f1E = (u8)arg0;
        g_title_work[i].f1D = (u8)arg0;
        g_title_work[i].f1C = (u8)arg0;
        g_game_state_hi.unk204 = prim_draw_sprt(g_game_state_hi.unk204, &g_title_work[i].f1C, 0, 0);
    }
}

void title_draw_backdrop_ui(void) {
    extern s32 prim_draw_sprt();
    extern S_800c76b0_u22 g_game_state;

    g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, &g_title_backdrop_ui_sprite, 0, 0);
    title_draw_subtitle_sprite();
}

void title_draw_logo(void) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern GState_u23 g_game_state;
    extern Ovl03Dat_u23 g_title_work;

    s16 y;

    if (g_title_work.f14 != 0) {
        g_title_work.f14 -= 2;
    }
    if (g_title_work.f18 >= 0) {
        g_title_work.f18--;
        g_title_work.f16 = ((g_title_work.f18 * 46) * g_title_work.f18) / 484 - 46;
    }
    y = g_title_work.f16 + 76;
    g_title_work.f7CA = y;
    g_title_work.f7F2 = y;
    g_title_work.f81A = y;
    g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, g_title_work.f7C4, 0, 0);
    g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, g_title_work.f7EC, 0, 0);
    g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, g_title_work.f814, 0, 0);
}

void title_draw_subtitle_sprite(void) {
    extern s32 prim_draw_sprt();
    extern S_c76b0_u24 g_game_state;

    g_game_state.f18204 = prim_draw_sprt(g_game_state.f18204, &g_title_subtitle_sprite, 0, 0);
}

void title_draw_flash_overlay(void) {
    extern s32 prim_draw_tile();
    extern S_800c76b0_u25 g_game_state;
    extern S_80160c1c_u25 g_title_work;

    g_title_flash_overlay_poly.r2 = g_title_work.f14;
    g_title_flash_overlay_poly.g2 = g_title_work.f14;
    g_title_flash_overlay_poly.b2 = g_title_work.f14;
    g_title_flash_overlay_poly.r = g_title_work.f14;
    g_title_flash_overlay_poly.g = g_title_work.f14;
    g_title_flash_overlay_poly.b = g_title_work.f14;
    do {
        if (g_title_work.f14 > 0) {
            g_game_state.f18204 = prim_draw_tile(g_game_state.f18204, &g_title_flash_overlay_poly);
            g_game_state.f18204 = prim_draw_tile(g_game_state.f18204, (u8 *)&g_title_flash_overlay_poly + 0x20);
        }
    } while (0);
}
