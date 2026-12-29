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

extern u32 D_800f9e30;
extern s32 ovl03_D_801614f0;
extern s32 ovl03_D_8016150c;
extern s32 ovl03_D_801614f8;
extern s32 ovl03_D_80160870[];
extern s32 ovl03_D_8016087c[];
extern s32 ovl03_D_80161500;
extern s32 ovl03_D_80161508;
extern s8 D_800e9174[];
extern u8 ovl03_D_80160c1d;
extern u8 D_800e923f;
extern u8 D_800e9182;
extern s32 ovl03_D_80161480;
extern s32 ovl03_D_80161510;
extern s32 (*ovl03_D_80160b70[])(void);
extern Rect16 ovl03_D_80160b78[2];
extern Entry ovl03_D_801608c8[];
extern s32 ovl03_D_8016149c;
extern u16 ovl03_D_80160bf8[3];
extern u16 ovl03_D_80160c00[];
extern GlobalE76B0 D_800e76b0;
extern u16 ovl03_D_80160c08[];
extern Sprite_u17 ovl03_D_8016048c;
extern u16 ovl03_D_80160c14[4];
extern s32 ovl03_D_801612f0;
extern s32 ovl03_D_80161228;
extern S_80160888 ovl03_D_80160888;

extern u32 func_80007000(void);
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
    extern GameState D_800c76b0;
    extern Ovl03State ovl03_D_80160c1c;

    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_8016150c = 0;
        ovl03_D_80160c1c.f0A = 0x80;
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f0B = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_801614f0 = 0;
        ovl03_D_80160c1c.f03 = 1;
    case 1:
        ovl03_D_80160c1c.f0A -= 0x10;
        ovl03_D_80160c1c.f09++;
        ovl03_D_80160c1c.f0B += 0x10;
        if (ovl03_D_80160c1c.f09 == 8) {
            ovl03_D_80160c1c.f0A = 0;
            ovl03_D_80160c1c.f0B = 0x80;
            ovl03_D_80160c1c.f03++;
        }
        break;
    case 2:
        if (D_800c76b0.f1825E & 0x4000) {
            if (ovl03_D_80160c1c.f06 == 0) {
                ovl03_D_80160c1c.f06++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (D_800c76b0.f1825E & 0x1000) {
            if (ovl03_D_80160c1c.f06 != 0) {
                ovl03_D_80160c1c.f06--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (ovl03_D_80160c1c.f06 == 0) {
            if ((D_800c76b0.f1825E & 0x8000) && ovl03_D_8016150c != 0) {
                ovl03_D_8016150c--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if (D_800c76b0.f1825E & 0x2000) {
                if (ovl03_D_8016150c == 0) {
                    ovl03_D_8016150c = 1;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if (ovl03_D_80160c1c.f07 == 0 || ovl03_D_80160c1c.f07 >= 0x31) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        if (D_800c76b0.f18268 & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            ovl03_D_80160c1c.f03 = 3;
        }
        if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
            if (ovl03_D_80160c1c.f06 == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                ovl03_D_80160c1c.f0D = 0;
            } else {
                ovl03_D_80160c1c.f05 = 1;
                ovl03_D_80160c1c.f02 = 4;
                D_800c76b0.f21962 &= 0xF;
                if (ovl03_D_8016150c & 1) {
                    f32 v, av, frac;
                    s32 rnd = func_80007000() * 0x41C64E6D + 0x3039;
                    s32 n;
                    D_800f9e30 = rnd;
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
                    D_800c76b0.f21962 |= n << 4;
                }
                sndmgr_queue_sfx_3d(0x04060000, 0);
            }
        }
        break;
    case 3:
        ovl03_D_801614f0 = 1;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f0A += 0x10;
        ovl03_D_80160c1c.f0B -= 0x10;
        ovl03_D_80160c1c.f09--;
        if (ovl03_D_80160c1c.f09 == 0) {
            ovl03_D_80160c1c.f0A = 0x80;
            ovl03_D_80160c1c.f0B = 0;
            ovl03_D_80160c1c.f06 = 1;
            ovl03_D_80160c1c.f02 = 0;
            ovl03_D_80160c1c.f03 = 0;
        }
        break;
    }
    title_draw_randomizer_menu(ovl03_D_80160c1c.f06);
    title_draw_main_menu(1, 1, 0x1B, ovl03_D_801614f0);
}

void title_menu_violence(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GameState_u1_2 D_800c76b0;
    extern Ovl03State_u1_2 ovl03_D_80160c1c;

    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_80160c1c.f0A = 0x80;
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f0B = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_801614f8 = 0;
        ovl03_D_80160c1c.f03 = 1;
        D_800c76b0.s20000.f1962 &= ~0xC;
    case 1:
        ovl03_D_80160c1c.f0A -= 0x10;
        ovl03_D_80160c1c.f09++;
        ovl03_D_80160c1c.f0B += 0x10;
        if (ovl03_D_80160c1c.f09 == 8) {
            ovl03_D_80160c1c.f0A = 0;
            ovl03_D_80160c1c.f0B = 0x80;
            ovl03_D_80160c1c.f03++;
        }
        break;
    case 2:
        if (D_800c76b0.s18000.f25E & 0x4000) {
            if (ovl03_D_80160c1c.f06 == 0) {
                ovl03_D_80160c1c.f06++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (D_800c76b0.s18000.f25E & 0x1000) {
            if (ovl03_D_80160c1c.f06 != 0) {
                ovl03_D_80160c1c.f06--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (ovl03_D_80160c1c.f06 == 0) {
            if ((D_800c76b0.s18000.f25E & 0x8000) && ((D_800c76b0.s20000.f1962 & 0xC) != 0)) {
                D_800c76b0.s20000.f1962 = (D_800c76b0.s20000.f1962 & ~0xC) | ((D_800c76b0.s20000.f1962 & 0xC) - 4);
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            if ((D_800c76b0.s18000.f25E & 0x2000) && (((u32)(D_800c76b0.s20000.f1962 & 0xC) >> 2) < 2U)) {
                D_800c76b0.s20000.f1962 = (D_800c76b0.s20000.f1962 & ~0xC) | ((((u32)(D_800c76b0.s20000.f1962 & 0xC) >> 2) + 1) << 2);
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if ((u8)(ovl03_D_80160c1c.f07 - 1) >= 0x30) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        if (D_800c76b0.s18000.f268 & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            ovl03_D_80160c1c.f03 = 3;
        }
        if ((D_800c76b0.s18000.f268 & 0x1000) || (D_800c76b0.s18000.f258 & 0x800)) {
            if (ovl03_D_80160c1c.f06 == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                ovl03_D_80160c1c.f0D = 0;
            } else {
                ovl03_D_80160c1c.f05 = 1;
                ovl03_D_80160c1c.f02 = 5;
                sndmgr_queue_sfx_3d(0x04060000, 0);
            }
        }
        break;
    case 3:
        ovl03_D_801614f8 = 1;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f0A += 0x10;
        ovl03_D_80160c1c.f0B -= 0x10;
        ovl03_D_80160c1c.f09--;
        if (ovl03_D_80160c1c.f09 == 0) {
            ovl03_D_80160c1c.f0A = 0x80;
            ovl03_D_80160c1c.f0B = 0;
            ovl03_D_80160c1c.f06 = 1;
            ovl03_D_80160c1c.f02 = 0;
            ovl03_D_80160c1c.f03 = 0;
        }
        break;
    }
    title_draw_violence_menu(ovl03_D_80160c1c.f06);
    title_draw_main_menu(1, 1, 0x1B, ovl03_D_801614f8);
}

void title_menu_blood_color(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GameState_u1 D_800c76b0;
    extern Ovl03State_u1 ovl03_D_80160c1c;

    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_80160c1c.f0A = 0x80;
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f0B = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80161500 = 0;
        ovl03_D_80160c1c.f03 = 1;
        D_800c76b0.s20000.f1962 &= 0xFC;
        /* fallthrough */
    case 1:
        ovl03_D_80160c1c.f0A -= 0x10;
        ovl03_D_80160c1c.f09++;
        ovl03_D_80160c1c.f0B += 0x10;
        if (ovl03_D_80160c1c.f09 == 8) {
            ovl03_D_80160c1c.f0A = 0;
            ovl03_D_80160c1c.f0B = 0x80;
            ovl03_D_80160c1c.f03++;
        }
        break;
    case 2:
        if (D_800c76b0.s18000.f25E & 0x4000) {
            if (ovl03_D_80160c1c.f06 == 0) {
                ovl03_D_80160c1c.f06++;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (D_800c76b0.s18000.f25E & 0x1000) {
            if (ovl03_D_80160c1c.f06 != 0) {
                ovl03_D_80160c1c.f06--;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (ovl03_D_80160c1c.f06 == 0) {
            if (D_800c76b0.s18000.f25E & 0x8000) {
                s32 v = D_800c76b0.s20000.f1962 & 3;
                if (v != 0) {
                    D_800c76b0.s20000.f1962 = (D_800c76b0.s20000.f1962 & 0xFC) | (v - 1);
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if (D_800c76b0.s18000.f25E & 0x2000) {
                u32 v = D_800c76b0.s20000.f1962 & 3;
                if (v < 2U) {
                    D_800c76b0.s20000.f1962 = (D_800c76b0.s20000.f1962 & 0xFC) | (v + 1);
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if (ovl03_D_80160c1c.f07 == 0 || ovl03_D_80160c1c.f07 > 0x30) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        if (D_800c76b0.s18000.f268 & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            ovl03_D_80160c1c.f03 = 3;
        }
        if ((D_800c76b0.s18000.f268 & 0x1000) || (D_800c76b0.s18000.f258 & 0x800)) {
            if (ovl03_D_80160c1c.f06 == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                ovl03_D_80160c1c.f0D = 0;
            } else {
                D_800c76b0.s18000.f1A3C |= 0x20000;
                if (ovl03_D_80160c1c.f0D == 1) {
                    D_800c76b0.s18000.f1A3C |= 0x20;
                }
                ovl03_D_80160c1c.f05 = 1;
                ovl03_D_80160c1c.f02 = 6;
                D_800c76b0.f00 = ovl03_D_80160870[D_800c76b0.s20000.f1962 & 3];
                D_800c76b0.f04 = ovl03_D_8016087c[D_800c76b0.s20000.f1962 & 3];
            }
        }
        break;
    case 3:
        ovl03_D_80161500 = 1;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f0A += 0x10;
        ovl03_D_80160c1c.f0B -= 0x10;
        ovl03_D_80160c1c.f09--;
        if (ovl03_D_80160c1c.f09 == 0) {
            ovl03_D_80160c1c.f0A = 0x80;
            ovl03_D_80160c1c.f0B = 0;
            ovl03_D_80160c1c.f06 = 1;
            ovl03_D_80160c1c.f02 = 0;
            ovl03_D_80160c1c.f03 = 0;
        }
        break;
    }
    title_draw_blood_color_menu(ovl03_D_80160c1c.f06);
    title_draw_main_menu(1, 1, 0x1B, ovl03_D_80161500);
}

void title_menu_option_toggle(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GState D_800c76b0;
    extern MenuState ovl03_D_80160c1c;

    switch (ovl03_D_80160c1c.f03) {
        case 0:
            ovl03_D_80160c1c.f0A = 0x80;
            ovl03_D_80160c1c.f08 = 2;
            ovl03_D_80160c1c.f09 = 0;
            ovl03_D_80160c1c.f0B = 0;
            ovl03_D_80160c1c.f07 = 0;
            ovl03_D_80161508 = 0;
            ovl03_D_80160c1c.f03 = 1;
        case 1:
            ovl03_D_80160c1c.f0A -= 0x10;
            ovl03_D_80160c1c.f09++;
            ovl03_D_80160c1c.f0B += 0x10;
            if (ovl03_D_80160c1c.f09 == 8) {
                ovl03_D_80160c1c.f0A = 0;
                ovl03_D_80160c1c.f0B = 0x80;
                ovl03_D_80160c1c.f03++;
            }
            break;
        case 2:
            if (D_800c76b0.f1825E & 0x4000) {
                if (ovl03_D_80160c1c.f06 == 0) {
                    ovl03_D_80160c1c.f06++;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if (D_800c76b0.f1825E & 0x1000) {
                if (ovl03_D_80160c1c.f06 != 0) {
                    ovl03_D_80160c1c.f06--;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if (ovl03_D_80160c1c.f06 == 0) {
                if (D_800c76b0.f1825E & 0x8000) {
                    if (D_800c76b0.f18539 != 0) {
                        D_800c76b0.f18539 = 0;
                        sndmgr_queue_sfx_3d(0x04040000, 0);
                    }
                }
                if (D_800c76b0.f1825E & 0x2000) {
                    if (D_800c76b0.f18539 == 0) {
                        D_800c76b0.f18539 = 1;
                        sndmgr_queue_sfx_3d(0x04040000, 0);
                    }
                }
            }
            ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
            if ((u8)(ovl03_D_80160c1c.f07 - 1) >= 48) {
                ovl03_D_80160c1c.f08 *= -1;
            }
            if (D_800c76b0.f18268 & 0x2000) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                D_800c76b0.f18539 = ovl03_D_80160c1c.f04;
            }
            if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
                bgm_ctrl_set_stereo_mode(D_800c76b0.f18539);
                if (ovl03_D_80160c1c.f06 == 0) {
                    sndmgr_queue_sfx_3d(0x04060000, 0);
                } else {
                    sndmgr_queue_sfx_3d(0x04050000, 0);
                }
                ovl03_D_80160c1c.f03 = 3;
            }
            break;
        case 3:
            ovl03_D_80160c1c.f07 = 0;
            ovl03_D_80161508 = 1;
            ovl03_D_80160c1c.f0A += 0x10;
            ovl03_D_80160c1c.f0B -= 0x10;
            ovl03_D_80160c1c.f09--;
            if (ovl03_D_80160c1c.f09 == 0) {
                ovl03_D_80160c1c.f0A = 0x80;
                ovl03_D_80160c1c.f0B = 0;
                ovl03_D_80160c1c.f06 = 2;
                ovl03_D_80160c1c.f02 = 0;
                ovl03_D_80160c1c.f03 = 0;
            }
            break;
    }
    title_draw_option_toggle_menu(ovl03_D_80160c1c.f06);
    title_draw_main_menu(2, 2, 0x2F, ovl03_D_80161508);
}

void title_substate_load_game(void) {
    extern s32 task_sleep();
    extern s32 title_load_main_graphics();
    extern S_800c76b0 D_800c76b0;
    extern u8 ovl03_D_80160c1c;

    s32 temp_v1;
    s32 temp_v1_2;
    s32 *tbl;

    D_800c76b0.unk19A3C |= 0x400;
    D_800e9174[0xCB] = 0;
    mode_ovl_load_and_spawn(1, 2);
    task_sleep(1);
    D_800e9174[0xCB] = 1;
    tbl = ovl03_D_80160870;
    temp_v1 = D_800c76b0.unk21962 & 3;
    D_800c76b0.f0 = tbl[temp_v1];
    D_800c76b0.f4 = ovl03_D_8016087c[temp_v1];
    temp_v1_2 = D_800c76b0.unk19A3C;
    if (temp_v1_2 & 0x400) {
        D_800c76b0.unk19A3C = temp_v1_2 & ~0x400;
        if (temp_v1_2 & 8) {
            ovl03_D_80160c1c = 3;
        } else {
            title_load_main_graphics();
            ovl03_D_80160c1c = 1;
        }
    } else {
        D_800c76b0.unk19A3C = temp_v1_2 & 0xFFFDFFFF;
        ovl03_D_80160c1d = 3;
    }
}

void title_substate_options(void) {
    extern s32 task_sleep();
    extern s32 title_load_main_graphics();
    extern S_800c76b0_u4 D_800c76b0;
    extern u8 ovl03_D_80160c1c;

    D_800c76b0.unk19A3C |= 0x08000000;
    mode_ovl_load_and_spawn(1, 4);
    task_sleep(1);
    D_800e923f = 1;
    D_800c76b0.unk19A3C &= 0xF7FFFFFF;
    title_load_main_graphics();
    ovl03_D_80160c1c = 1;
}

void title_substate_noop(void) {

}

void title_state_init_extra(void) {
    extern S_800c76b0_u6 D_800c76b0;
    extern S_80160c1c ovl03_D_80160c1c;

    D_800e9182 = 0;
    if (D_800c76b0.f19A3C & 1) {
        bgm_ctrl_load_player_se_bank(19, 0);
        prim_load_rom_tex(ovl03_D_80161510, &ovl03_D_80161480, 0x14CD, 1);
    } else {
        bgm_ctrl_load_player_se_bank(18, 0);
        prim_load_rom_tex(ovl03_D_80161510, &ovl03_D_80161480, 0x14CE, 1);
    }
    D_800e923f = 1;
    fade_start_channel(0x203, 0, 7, 0);
    fade_set_channel_rect(3, 0x7C00, 0, 0);
    main_queue_video_mode(0);
    if (D_800c76b0.f19A3C & 1) {
        main_queue_bg_image(0x14BC);
    } else {
        main_queue_bg_image(0x14BB);
    }
    title_init_sprites();
    ovl03_D_80160c1c.f8 = 2;
    ovl03_D_80160c1c.f6 = 0;
    ovl03_D_80160c1c.f12 = 0;
    ovl03_D_80160c1c.f10 = 0;
    ovl03_D_80160c1c.f7 = 0;
    ovl03_D_80160c1c.f1 = 0;
    ovl03_D_80160c1c.f2 = 0;
    ovl03_D_80160c1c.f3 = 0;
    ovl03_D_80160c1c.fA = 0;
    ovl03_D_80160c1c.fB = 0;
    ovl03_D_80160c1c.f16 = 0xF0;
    ovl03_D_80160c1c.f14 = 0;
    ovl03_D_80160c1c.f18 = -1;
    ovl03_D_80160c1c.f0++;
    fade_set_bg_clear_mode(0, 0);
    fade_stop_channel(0);
}

s32 title_state_run_extra(void) {
    return ovl03_D_80160b70[ovl03_D_80160c1d]();
}

void title_extra_fade_in(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern S_800c76b0_u8 D_800c76b0;
    extern S_80160c1c_u8 ovl03_D_80160c1c;

    fade_set_channel_rect(3, 0x7C00, 0, 0);
    switch (ovl03_D_80160c1c.f2) {
    case 0:
        ovl03_D_80160c1c.fA += 2;
        title_draw_extra_banner(0, ovl03_D_80160c1c.fA, 0);
        if ((s8)ovl03_D_80160c1c.fA < 0) {
            ovl03_D_80160c1c.fA = 0x80;
            ovl03_D_80160c1c.f2++;
        }
        break;
    case 1:
        ovl03_D_80160c1c.fB++;
        title_draw_extra_banner(ovl03_D_80160c1c.fB, 0x80, 0);
        if ((s8)ovl03_D_80160c1c.fB < 0) {
            ovl03_D_80160c1c.fB = 0x80;
            ovl03_D_80160c1c.f12 = -0x100;
            ovl03_D_80160c1c.f10 = 0x5A00;
            ovl03_D_80160c1c.f2++;
        }
        break;
    case 2:
        title_draw_extra_banner(0x80, 0x80, 0);
        ovl03_D_80160c1c.f10 += ovl03_D_80160c1c.f12;
        fade_set_channel_rect(3, ovl03_D_80160c1c.f10, 0, 0);
        if (fade_is_channel_done(3) != 0) {
            sndmgr_queue_sfx_3d(0x04060000, 0);
            ovl03_D_80160c1c.f12 = 0;
            ovl03_D_80160c1c.f10 = -1;
            ovl03_D_80160c1c.f1 = 1;
        }
        break;
    }
    if (D_800c76b0.f1825E & 0x9FF) {
        sndmgr_queue_sfx_3d(0x04060000, 0);
        ovl03_D_80160c1c.f12 = -0x1000;
        ovl03_D_80160c1c.f1++;
        if (ovl03_D_80160c1c.f10 == 0) {
            ovl03_D_80160c1c.f10 = 0x5A00;
        }
    }
}

void title_extra_menu_loop(void) {
    extern void task_sleep(s32);
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern void title_load_main_graphics(void);
    extern S_c76b0 D_800c76b0;
    extern S_c1c ovl03_D_80160c1c;

    ovl03_D_80160c1c.f10 += ovl03_D_80160c1c.f12;
    fade_set_channel_rect(3, ovl03_D_80160c1c.f10, 0, 0);
    if (fade_is_channel_done(3)) {
        ovl03_D_80160c1c.f12 = 0;
        ovl03_D_80160c1c.f10 = -1;
    }

    if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
        if (fade_is_channel_done(3)) {
            if (ovl03_D_80160c1c.f06 == 0) {
                ovl03_D_80160c1c.f00 = 2;
                ovl03_D_80160c1c.f01 = 3;
                D_800c76b0.f19A3C.w |= 0x20000;
                sndmgr_queue_sfx_3d(0x04000000, 0);
                fade_start_channel(0x100, -0x800, 7, 1);
                while (!fade_is_channel_done(0)) {
                    title_draw_extra_banner(0x80, 0x80, 1);
                    title_draw_extra_menu();
                    task_sleep(1);
                }
                fade_start_channel(0x200, 0x80, 7, 1);
            } else {
                ovl03_D_80160c1c.f00 = 1;
                D_800c76b0.f21962 = 0;
                sndmgr_queue_sfx_3d(0x04050000, 0);
                D_800c76b0.f19A3C.b.b3 = 0;
                D_800c76b0.f19A3C.b.b0 = 0;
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
            if (ovl03_D_80160c1c.f06 != 0) {
                bgm_ctrl_load_player_se_bank(0x11, 0);
            }
            title_load_main_graphics();
            return;
        }
        ovl03_D_80160c1c.f12 = -0x1000;
    }

    ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
    if (ovl03_D_80160c1c.f07 == 0 || ovl03_D_80160c1c.f07 >= 0x31) {
        ovl03_D_80160c1c.f08 *= -1;
    }

    if ((D_800c76b0.f1825E & 0x1000) && ovl03_D_80160c1c.f06 == 1) {
        sndmgr_queue_sfx_3d(0x04040000, 0);
        ovl03_D_80160c1c.f06 = 0;
    }
    if ((D_800c76b0.f1825E & 0x4000) && ovl03_D_80160c1c.f06 == 0) {
        sndmgr_queue_sfx_3d(0x04040000, 0);
        ovl03_D_80160c1c.f06 = 1;
    }

    ovl03_D_80160c1c.f0A += 0x10;
    if ((s8)ovl03_D_80160c1c.f0A < 0) {
        ovl03_D_80160c1c.f0A = 0x80;
    }
    ovl03_D_80160c1c.f0B += 0x10;
    if ((s8)ovl03_D_80160c1c.f0B < 0) {
        ovl03_D_80160c1c.f0B = 0x80;
    }

    title_draw_extra_banner(ovl03_D_80160c1c.f0B, ovl03_D_80160c1c.f0A, 0);
    title_draw_extra_menu();
}

void title_extra_mode_select(void) {
    extern s32 prim_draw_tile(s32, Rect16 *);
    extern void task_sleep(s32);
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern S_df6b0 D_800df6b0;
    extern u8 ovl03_D_80160c1c;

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
                if (sel == 0 && (D_800df6b0.f25E & 0x2000)) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                    state = 2;
                }
                if (sel == 1 && (D_800df6b0.f25E & 0x8000)) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                    state = 3;
                }
                if ((D_800df6b0.f268 & 0x1000) || (D_800df6b0.f258 & 0x800)) {
                    if (sel == 0) {
                        sndmgr_queue_sfx_3d(0x04060000, 0);
                        mode = 1;
                    } else {
                        sndmgr_queue_sfx_3d(0x04060000, 0);
                        mode = 2;
                    }
                    state = 4;
                }
                if (D_800df6b0.f268 & 0x2000) {
                    sndmgr_queue_sfx_3d(0x04050000, 0);
                    ovl03_D_80160c1c = 1;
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
                        D_800df6b0.f1A3C |= 8;
                    case 0:
                        task_resume(0);
                        task_exit();
                        break;
                    }
                }
                break;
            case 6:
                while (D_800df6b0.f1A3C & 0x200) {
                    task_sleep(1);
                }
                fade_set_bg_clear_mode(0, 0);
                fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
                goto restart;
            }

            ovl03_D_80160b78[0].f0C = pos + 0x14;
            ovl03_D_80160b78[1].f08 = pos + 0x98;
            ovl03_D_80160b78[1].f0C = 0xA8 - pos;
            for (i = 0; i < 2; i++) {
                D_800df6b0.f204 = prim_draw_tile(D_800df6b0.f204, &ovl03_D_80160b78[i]);
            }
            task_sleep(1);
    }
}

void title_init_sprites(void) {
    extern void prim_set_semi_trans_ft4(Sprite *, u8);
    extern GState_u11 D_800c76b0;
    extern Unk0c1c ovl03_D_80160c1c;
    extern Sprite ovl03_D_80160c38[52][2];
    extern Entry *ovl03_D_801614d4;

    u32 i;
    u32 j;

    ovl03_D_801614d4 = ovl03_D_801608c8;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x34; j++) {
            Sprite *sp = &ovl03_D_80160c38[j][i];
            sp->f00.w = 0x808080;
            sp->f00.b.b3 = 0;
            sp->f0C = &ovl03_D_8016149c;
            sp->f04 = ovl03_D_801614d4[j].f0;
            sp->f06 = ovl03_D_801614d4[j].f2;
            sp->f10 = ovl03_D_801614d4[j].f4;
            sp->f12 = ovl03_D_801614d4[j].f6;
            sp->f08 = ovl03_D_801614d4[j].f8;
            sp->f09 = ovl03_D_801614d4[j].f9;
            if (j < 0x2C) {
                sp->f0A = 0;
            } else if (j == 0x30) {
                sp->f0A = 0x140;
            } else if (j >= 0x31) {
                sp->f0C = &ovl03_D_80161480;
                sp->f0A = 0;
            } else {
                sp->f0A = 0x100;
            }
            prim_set_semi_trans_ft4(sp, ovl03_D_801614d4[j].fA);
        }
    }
    if (D_800c76b0.f19A3C & 1) {
        ovl03_D_80160c1c.f7A0 += 0x10;
        ovl03_D_80160c1c.f7B4 += 0x10;
        ovl03_D_80160c1c.f7A2 -= 4;
        ovl03_D_80160c1c.f7B6 -= 4;
    }
}

void title_draw_main_menu(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern S_800df6b0 D_800df6b0;
    extern Ovl03Dat ovl03_D_80160c1c;
    extern MenuTbl *ovl03_D_801614d4;

    u32 i, j;
    s32 t;

    prim_reset_rdp_cache();
    if (arg3 != 0) {
        t = ovl03_D_80160c1c.f09;
    } else {
        t = 8 - ovl03_D_80160c1c.f09;
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            Spr40 *sp = &ovl03_D_80160c1c.spr[(i + 1) * 2 + j];
            MenuTbl *mt = ovl03_D_801614d4; u32 val = *(u16 *)((u8 *)mt + (i * 2 + j) * 12 + 0x1A);
            {
                u8 c80 = (u8)(0x80 | ((j << 1) & 1U));
                sp->s.f02 = c80;
                sp->s.f01 = c80;
                sp->s.f00 = c80;
            }
            sp->s.f06 = val;
            if (ovl03_D_80160c1c.f09 != 0) {
                if ((s32)i == arg1) {
                    if (arg3 != 0) {
                        { u32 vt = val | ((val << 1) & 1U); if ((vt << 1) & 1U) { sp->s.f06 = 0; } sp->s.f06 = vt - ((u32)(arg2 * t * t * t * t) >> 12); }
                    } else {
                        if (((u32)sp << 1) & 1U) { sp->s.f06 = 0; }
                        sp->s.f06 -= arg2 - ((u32)(arg2 * t * t * t * t) >> 12);
                    }
                } else {
                    u8 col = ovl03_D_80160c1c.f0A;
                    sp->s.f02 = col;
                    sp->s.f01 = col;
                    sp->s.f00 = col;
                }
            }
            if ((s32)i == arg0) {
                if (ovl03_D_80160c1c.f09 == 8) {
                    if (j == 0) {
                        ovl03_D_80160c1c.spr[i * 2 + 2].half[D_800df6b0.f538].f0A = 0;
                    } else {
                        { u32 k = j + 2; ovl03_D_80160c1c.spr[((i * 2) | (((u32)sp << 1) & 1U)) + k].half[D_800df6b0.f538].f0A = 0; }
                    }
                } else {
                    u8 col;
                    if (j == 0) {
                        ovl03_D_80160c1c.spr[i * 2 + 2].half[D_800df6b0.f538].f0A = 0;
                    } else {
                        { u32 k = j + 2; ovl03_D_80160c1c.spr[((i * 2) | (((u32)sp << 1) & 1U)) + k].half[D_800df6b0.f538].f0A = 0; }
                    }
                    col = ovl03_D_80160c1c.f07 + 0x80;
                    sp->s.f02 = col;
                    sp->s.f01 = col;
                    sp->s.f00 = col;
                }
            } else {
                { u32 k = j + 2; ovl03_D_80160c1c.spr[((i * 2) | (((u32)sp << 1) & 1U)) + k].half[D_800df6b0.f538].f0A = 0x100; }
            }
            D_800df6b0.f204 = prim_draw_sprt(D_800df6b0.f204, sp, 0, 0);
        }
    }
}

void title_draw_difficulty_menu(s32 arg0) {
    extern s32 prim_draw_sprt(s32, Sprite_u13 *, s32, s32);
    extern OtStruct D_800df6b0;
    extern Menu0C1C ovl03_D_80160c1c;
    extern Sprite_u13 ovl03_D_80160c38[52][2];

    u32 i, j;
    s32 sel;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; ) {
            u32 off = ((i + 0xD) * 2 + j) * sizeof(Sprite_u13) * 2;
            Sprite_u13 *p;
            u8 col;
            do { p = (Sprite_u13 *)((u8 *)&ovl03_D_80160c1c.sprites[0][0] + off); } while (0);
            col = ovl03_D_80160c1c.f0B;
            j++;
            p->b = col;
            p->g = col;
            p->r = col;
            if (((u32)j << 1) & 1U) { p->r = off; }
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            if (ovl03_D_80160c1c.f0D == 1) {
                ovl03_D_80160c1c.sprites[0x1A + j][D_800df6b0.f538].clut = 0x100;
                if (j == 0) {
                    ovl03_D_80160c1c.sprites[0x1C][D_800df6b0.f538].clut = 0;
                } else {
                    ovl03_D_80160c1c.sprites[0x1C + j][D_800df6b0.f538].clut = 0;
                }
                sel = 1;
            } else {
                ovl03_D_80160c1c.sprites[0x1C + j][D_800df6b0.f538].clut = 0x100;
                if (j == 0) {
                    ovl03_D_80160c1c.sprites[0x1A][D_800df6b0.f538].clut = 0;
                } else {
                    ovl03_D_80160c1c.sprites[0x1A + j][D_800df6b0.f538].clut = 0;
                }
                sel = 0;
            }
            ovl03_D_80160c1c.sprites[0x1E + j][D_800df6b0.f538].clut = 0x100;
        } else {
            ovl03_D_80160c1c.sprites[0x1A + j][D_800df6b0.f538].clut = 0x100;
            ovl03_D_80160c1c.sprites[0x1C + j][D_800df6b0.f538].clut = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.sprites[0x1E][D_800df6b0.f538].clut = 0;
            } else {
                ovl03_D_80160c1c.sprites[0x1E + j][D_800df6b0.f538].clut = 0x100;
            }
            sel = 2;
        }
    }
    {
        Sprite_u13 *p;
        OtStruct *g;
        u32 k;
        u8 val;
        do { p = &ovl03_D_80160c1c.sprites[0x1A + sel * 2][0]; } while (0);
        i = 0;
        g = &D_800df6b0;
        do { val = ovl03_D_80160c1c.f0B + ovl03_D_80160c1c.f07; k = 26; } while (0);
        p->b = val;
        p->g = val;
        p->r = val;
        if (((u32)arg0 << 1) & 1U) { p->r = arg0; }
    loop3:
        for (j = 0; j < 1; ) {
            do {
                g->f204 = prim_draw_sprt(g->f204, &ovl03_D_80160c38[k + j][0], 0, 0);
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
    extern Ovl03Global D_800df6b0;
    extern Ovl03Data ovl03_D_80160c1c;

    Sprite_u14 *it;
    u32 i;
    u32 j;
    u32 sel;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            u8 val;
            it = &ovl03_D_80160c1c.items[ovl03_D_80160bf8[i] + j][0];
            val = ovl03_D_80160c1c.f0B;
            it->b = val;
            it->g = val;
            it->r = val;
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            switch (ovl03_D_8016150c) {
            case 0:
                ovl03_D_80160c1c.items[14 + j][D_800df6b0.f538].f0A = 0x100;
                if (j == 0) {
                    ovl03_D_80160c1c.items[8][D_800df6b0.f538].f0A = 0;
                } else {
                    ovl03_D_80160c1c.items[8 + j][D_800df6b0.f538].f0A = 0;
                }
                sel = 0;
                break;
            case 1:
                ovl03_D_80160c1c.items[8 + j][D_800df6b0.f538].f0A = 0x100;
                if (j == 0) {
                    ovl03_D_80160c1c.items[14][D_800df6b0.f538].f0A = 0;
                } else {
                    ovl03_D_80160c1c.items[14 + j][D_800df6b0.f538].f0A = 0;
                }
                sel = 2;
                break;
            }
            ovl03_D_80160c1c.items[30 + j][D_800df6b0.f538].f0A = 0x100;
        } else {
            ovl03_D_80160c1c.items[8 + j][D_800df6b0.f538].f0A = 0x100;
            ovl03_D_80160c1c.items[14 + j][D_800df6b0.f538].f0A = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.items[30][D_800df6b0.f538].f0A = 0;
            } else {
                ovl03_D_80160c1c.items[30 + j][D_800df6b0.f538].f0A = 0x100;
            }
            sel = 4;
        }
    }
    i = 0;
    {
        u32 idx = ovl03_D_80160bf8[sel >> 1];
        Ovl03Global *g = &D_800df6b0;
        u8 val;
        it = &ovl03_D_80160c1c.items[idx][0];
        val = ovl03_D_80160c1c.f0B + ovl03_D_80160c1c.f07;
        it->b = val;
        it->g = val;
        it->r = val;
    loop3:
        for (j = 0; j < 1; ) {
            do {
                g->f204 = prim_draw_sprt(g->f204, &ovl03_D_80160c1c.items[ovl03_D_80160bf8[i] + j][0], 0, 0);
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
    extern S_df6b0_u15 D_800df6b0;
    extern Ovl03Dat_u15 ovl03_D_80160c1c;

    u32 i;
    u32 j;
    u32 sel;
    Sprite40 *sp;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            sp = &ovl03_D_80160c1c.spr[ovl03_D_80160c00[i] + j];
            c = ovl03_D_80160c1c.f0B;
            sp->pkt[0].b = c;
            sp->pkt[0].g = c;
            sp->pkt[0].r = c;
        }
    }

    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            switch (ovl03_D_8016150c) {
            case 0:
                ovl03_D_80160c1c.spr[24 + j].pkt[D_800df6b0.f538].x0 = 0x100;
                if (j == 0) {
                    ovl03_D_80160c1c.spr[22].pkt[D_800df6b0.f538].x0 = 0;
                } else {
                    ovl03_D_80160c1c.spr[22 + j].pkt[D_800df6b0.f538].x0 = 0;
                }
                sel = 0;
                break;
            case 1:
                ovl03_D_80160c1c.spr[22 + j].pkt[D_800df6b0.f538].x0 = 0x100;
                if (j == 0) {
                    ovl03_D_80160c1c.spr[24].pkt[D_800df6b0.f538].x0 = 0;
                } else {
                    ovl03_D_80160c1c.spr[24 + j].pkt[D_800df6b0.f538].x0 = 0;
                }
                sel = 2;
                break;
            }
            ovl03_D_80160c1c.spr[30 + j].pkt[D_800df6b0.f538].x0 = 0x100;
        } else {
            ovl03_D_80160c1c.spr[22 + j].pkt[D_800df6b0.f538].x0 = 0x100;
            ovl03_D_80160c1c.spr[24 + j].pkt[D_800df6b0.f538].x0 = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.spr[30].pkt[D_800df6b0.f538].x0 = 0;
            } else {
                ovl03_D_80160c1c.spr[30 + j].pkt[D_800df6b0.f538].x0 = 0x100;
            }
            sel = 4;
        }
    }

    sp = &ovl03_D_80160c1c.spr[ovl03_D_80160c00[sel >> 1]];
    c = ovl03_D_80160c1c.f0B + ovl03_D_80160c1c.f07;
    sp->pkt[0].b = c;
    sp->pkt[0].g = c;
    sp->pkt[0].r = c;

    i = 0;
    {
        S_df6b0_u15 *df = &D_800df6b0;
    loop3:
        for (j = 0; j < 1; j++) {
            df->f204 = prim_draw_sprt(df->f204, &ovl03_D_80160c1c.spr[ovl03_D_80160c00[i] + j], 0, 0);
        }
        i++;
        if (i < 3) goto loop3;
        if (((u32)df << 1) & 1U) {
            s32 t = (s32)i;
            t = (t ^ 1) + (s32)ovl03_D_80160c00[0];
            t = (t ^ 2) + (s32)ovl03_D_80160c00[1];
            t = (t ^ 3) + (s32)ovl03_D_80160c00[2];
            t = (t ^ 4) + (s32)ovl03_D_80160c00[0];
            t = (t ^ 5) + (s32)ovl03_D_80160c00[1];
            t = (t ^ 6) + (s32)ovl03_D_80160c00[2];
            t = (t ^ 7) + (s32)ovl03_D_80160c00[0];
            t = (t ^ 8) + (s32)ovl03_D_80160c00[1];
            t = (t ^ 9) + (s32)ovl03_D_80160c00[2];
            t = (t ^ 10) + (s32)ovl03_D_80160c00[0];
            t = (t ^ 11) + (s32)ovl03_D_80160c00[1];
            t = (t ^ 12) + (s32)ovl03_D_80160c00[2];
            t = (t ^ 13) + (s32)ovl03_D_80160c00[0];
            t = (t ^ 14) + (s32)ovl03_D_80160c00[1];
            t = (t ^ 15) + (s32)ovl03_D_80160c00[2];
            t = (t ^ 16) + (s32)ovl03_D_80160c00[0];
            t = (t ^ 17) + (s32)ovl03_D_80160c00[1];
            t = (t ^ 18) + (s32)ovl03_D_80160c00[2];
            t = (t ^ 19) + (s32)ovl03_D_80160c00[0];
            t = (t ^ 20) + (s32)ovl03_D_80160c00[1];
            df->f204 = t;
        }
    }
}

void title_draw_violence_menu(s32 arg0) {
    extern void *prim_draw_sprt(void *, void *, s32, s32);
    extern GlobalDF6B0 D_800df6b0;
    extern Ovl03Menu ovl03_D_80160c1c;
    extern Sprt28 ovl03_D_80160c38[];

    u32 i;
    u32 j;
    s32 sel;
    Sprt28 *sp;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 1; j++) {
            sp = &ovl03_D_80160c38[ovl03_D_80160c08[i] + j];
            sp->r = sp->g = sp->b = ((Ovl03Menu *)((u8 *)ovl03_D_80160c38 - 0x1C))->f0B;
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            ovl03_D_80160c1c.sub[20 + j][D_800df6b0.f538].f0A = 0;
            ovl03_D_80160c1c.sub[16 + j][D_800df6b0.f538].f0A = 0;
            ovl03_D_80160c1c.sub[12 + j][D_800df6b0.f538].f0A = 0;
            ovl03_D_80160c1c.sub[10 + j][D_800df6b0.f538].f0A = 0;
            sel = (D_800e76b0.f1962 >> 2) & 3;
        } else {
            ovl03_D_80160c1c.sub[20 + j][D_800df6b0.f538].f0A = 0x100;
            ovl03_D_80160c1c.sub[16 + j][D_800df6b0.f538].f0A = 0x100;
            ovl03_D_80160c1c.sub[12 + j][D_800df6b0.f538].f0A = 0x100;
            ovl03_D_80160c1c.sub[10 + j][D_800df6b0.f538].f0A = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.sub[30][D_800df6b0.f538].f0A = 0;
            } else {
                ovl03_D_80160c1c.sub[30 + j][D_800df6b0.f538].f0A = 0x100;
            }
            sel = 3;
        }
    }
    {
        Ovl03Menu *m;
        sp = &ovl03_D_80160c38[ovl03_D_80160c08[sel + 2]];
        m = (Ovl03Menu *)((u8 *)ovl03_D_80160c38 - 0x1C);
        sp->r = sp->g = sp->b = m->f0B + m->f07;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            void *ot = D_800df6b0.f204;
            u32 da = (u32)&D_800e76b0 ^ (u32)&ovl03_D_80160c1c;
            u32 db = da ^ (u32)&D_800df6b0;
            da ^= db;
            D_800df6b0.f204 = prim_draw_sprt(ot, &ovl03_D_80160c38[ovl03_D_80160c08[i] + j], 0, 0);
        }
    }
    for (j = 0; j < 1; j++) {
        D_800df6b0.f204 = prim_draw_sprt(D_800df6b0.f204, &ovl03_D_80160c38[ovl03_D_80160c08[((D_800e76b0.f1962 >> 2) & 3) + 2] + j], 0, 0);
    }
}

void title_draw_blood_color_menu(s32 arg0) {
    extern s32 prim_draw_sprt(s32, Sprite_u17 *, s32, s32);
    extern GState_u17 D_800c76b0;
    extern OtStruct D_800df6b0;
    extern Menu0C1C_u17 ovl03_D_80160c1c;

    Sprite_u17 sp = ovl03_D_8016048c;
    u32 i, j;
    s32 sel;
    OtStruct *ot;
    Sprite_u17 *p;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 1; j++) {
            u8 c;
            p = &ovl03_D_80160c1c.sprites[ovl03_D_80160c14[i] + j][0];
            c = ovl03_D_80160c1c.f0B;
            p->b = c;
            p->g = c;
            p->r = c;
        }
    }
    for (j = 0; j < 1; j++) {
        sel = 0;
        if (arg0 == 0) {
            ovl03_D_80160c1c.sprites[0x1E + j][D_800df6b0.f538].clut = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.sprites[0x12][D_800df6b0.f538].clut = 0;
            } else {
                ovl03_D_80160c1c.sprites[0x12 + j][D_800df6b0.f538].clut = 0x100;
            }
        } else {
            ovl03_D_80160c1c.sprites[0x12 + j][D_800df6b0.f538].clut = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.sprites[0x1E][D_800df6b0.f538].clut = 0;
            } else {
                ovl03_D_80160c1c.sprites[0x1E + j][D_800df6b0.f538].clut = 0x100;
            }
            sel = 1;
        }
    }
    i = 0;
    {
        u8 c;
        u16 *base = ovl03_D_80160c14;
        u16 *tp = &base[sel];
        ot = &D_800df6b0;
        p = &ovl03_D_80160c1c.sprites[*tp][0];
        c = ovl03_D_80160c1c.f0B + ovl03_D_80160c1c.f07;
        p->b = c;
        p->g = c;
        p->r = c;
    }
loop3:
    for (j = 0; j < 1; j++) {
        ot->f204 = prim_draw_sprt(ot->f204, &ovl03_D_80160c1c.sprites[ovl03_D_80160c14[i] + j][0], 0, 0);
    }
    i++;
    if (i < 2) {
        goto loop3;
    }
    sp.clut = (D_800c76b0.f21962 & 3) << 5;
    D_800c76b0.f18204 = prim_draw_sprt(D_800c76b0.f18204, &sp, 0, 0);
    if (((u32)i << 1) & 1U) { ot->f204 = 0; }
}

void title_draw_option_toggle_menu(s32 arg0) {
    extern s32 prim_draw_sprt(s32, Poly28 *, s32, s32);
    extern OtStruct_u18 D_800df6b0;
    extern Menu0C1C_u18 ovl03_D_80160c1c;

    u32 i, j;
    s32 sel;
    Poly28 *p;
    u8 c;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 1; j++) {
            p = &ovl03_D_80160c1c.polys[i * 2 + (0x20 + j)];
            c = ovl03_D_80160c1c.f0B;
            p->c.b = c;
            p->c.g = c;
            p->c.r = c;
        }
    }
    for (j = 0; j < 1; j++) {
        if (arg0 == 0) {
            if (D_800df6b0.f539 != 0) {
                ovl03_D_80160c1c.polys[0x20 + j].sub[D_800df6b0.f538].clut = 0x100;
                if (j == 0) {
                    ovl03_D_80160c1c.polys[0x22].sub[D_800df6b0.f538].clut = 0;
                } else {
                    ovl03_D_80160c1c.polys[0x22 + j].sub[D_800df6b0.f538].clut = 0;
                }
                sel = 1;
            } else {
                if (j == 0) {
                    ovl03_D_80160c1c.polys[0x20].sub[D_800df6b0.f538].clut = 0;
                } else {
                    ovl03_D_80160c1c.polys[0x20 + j].sub[D_800df6b0.f538].clut = 0;
                }
                ovl03_D_80160c1c.polys[0x22 + j].sub[D_800df6b0.f538].clut = 0x100;
                sel = 0;
            }
            ovl03_D_80160c1c.polys[0x24 + j].sub[D_800df6b0.f538].clut = 0x100;
        } else {
            ovl03_D_80160c1c.polys[0x20 + j].sub[D_800df6b0.f538].clut = 0x100;
            ovl03_D_80160c1c.polys[0x22 + j].sub[D_800df6b0.f538].clut = 0x100;
            if (j == 0) {
                ovl03_D_80160c1c.polys[0x24].sub[D_800df6b0.f538].clut = 0;
            } else {
                ovl03_D_80160c1c.polys[0x24 + j].sub[D_800df6b0.f538].clut = 0x100;
            }
            sel = 2;
        }
    }
    {
        OtStruct_u18 *ot;
        u32 k;
        p = &ovl03_D_80160c1c.polys[0x20 + sel * 2];
        i = 0;
        ot = &D_800df6b0;
        c = ovl03_D_80160c1c.f0B + ovl03_D_80160c1c.f07;
        k = 0x20;
        p->c.b = c;
        p->c.g = c;
        p->c.r = c;
    loop3:
        for (j = 0; j < 1; j++) {
            ot->f204 = prim_draw_sprt(ot->f204, &ovl03_D_80160c1c.polys[k + j], 0, 0);
        }
        if (((u32)k << 1) & 1U) { k += 1; }
        i++;
        k += 2;
        if (i < 3) {
            goto loop3;
        }
        if (((u32)ot << 1) & 1U) {
            s32 t = (s32)ovl03_D_80160c1c.f0B;
            t = (t ^ 1) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 2) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 3) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 4) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 5) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 6) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 7) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 8) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 9) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 10) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 11) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 12) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 13) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 14) + (s32)ovl03_D_80160c1c.f07;
            t = (t ^ 15) + (s32)ovl03_D_80160c1c.f07;
            ot->f204 = t;
        }
    }
}

void title_draw_extra_menu(void) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern S_df6b0_u19 D_800df6b0;
    extern Ovl03Work ovl03_D_80160c1c;

    u32 i;
    u32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
        }
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 1; j++) {
            Poly20 *p = &ovl03_D_80160c1c.items[i * 2 + (39 + j)].p[0];
            p->b = 0x80;
            p->g = 0x80;
            p->r = 0x80;
            if (i == ovl03_D_80160c1c.f06) {
                u8 c;
                if (j == 0) {
                    ovl03_D_80160c1c.items[39 + i * 2].p[D_800df6b0.f538].f0A = 0;
                } else {
                    ovl03_D_80160c1c.items[39 + i * 2 + j].p[D_800df6b0.f538].f0A = 0;
                }
                c = ovl03_D_80160c1c.f07 + 0x80;
                p->b = c;
                p->g = c;
                p->r = c;
            } else {
                ovl03_D_80160c1c.items[39 + i * 2 + j].p[D_800df6b0.f538].f0A = 0x100;
            }
            D_800df6b0.f204 = prim_draw_sprt(D_800df6b0.f204, &ovl03_D_80160c1c.items[i * 2 + (39 + j)], 0, 0);
        }
    }
}

void title_draw_extra_banner(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 prim_draw_sprt();
    extern s32 prim_set_semi_trans_ft4();
    extern S_c76b0_u20 D_800c76b0;
    extern S_df6b0_u20 D_800df6b0;
    extern S_160c1c ovl03_D_80160c1c;

    u32 i;
    s32 *p1480;
    S_df6b0_u20 *df;
    s8 *base;
    s8 *s0;
    s32 off;

    i = 0;
    p1480 = &ovl03_D_80161480;
    df = &D_800df6b0;
    base = (s8 *)&ovl03_D_80160c1c;
    s0 = &ovl03_D_80160c1c.items[0].r;
    off = 0x6E0;
    do {
        s8 *v0 = (s8 *)((u32)off + (u32)base);
        *(s32 **)(v0 + 0x28) = p1480;
        *(s16 *)(v0 + 0x26) = 0;
        *(s8 *)(v0 + 0x1E) = arg0;
        *(s8 *)(v0 + 0x1D) = arg0;
        *(s8 *)(v0 + 0x1C) = arg0;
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
    ovl03_D_80160c1c.f7A8 = &ovl03_D_80161480;
    ovl03_D_80160c1c.items[4].f26 = 0x200;
    ovl03_D_80160c1c.items[4].b = arg1;
    ovl03_D_80160c1c.items[4].g = arg1;
    ovl03_D_80160c1c.items[4].r = arg1;
    D_800c76b0.f18204 = prim_draw_sprt(D_800c76b0.f18204, &ovl03_D_80160c1c.items[4].r, 0, 0);
}

void title_draw_prompt_sprite(s32 arg0) {
    extern s32 prim_draw_sprt();
    extern S_800df6b0_u21 D_800df6b0;
    extern Entry03 ovl03_D_80160c1c[];

    u32 i;

    for (i = 0; i < 1U; i++) {
        ovl03_D_80160c1c[i].f1E = (u8)arg0;
        ovl03_D_80160c1c[i].f1D = (u8)arg0;
        ovl03_D_80160c1c[i].f1C = (u8)arg0;
        D_800df6b0.unk204 = prim_draw_sprt(D_800df6b0.unk204, &ovl03_D_80160c1c[i].f1C, 0, 0);
    }
}

void title_draw_backdrop_ui(void) {
    extern s32 prim_draw_sprt();
    extern S_800c76b0_u22 D_800c76b0;

    D_800c76b0.f18204 = prim_draw_sprt(D_800c76b0.f18204, &ovl03_D_801612f0, 0, 0);
    title_draw_subtitle_sprite();
}

void title_draw_logo(void) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern GState_u23 D_800c76b0;
    extern Ovl03Dat_u23 ovl03_D_80160c1c;

    s16 y;

    if (ovl03_D_80160c1c.f14 != 0) {
        ovl03_D_80160c1c.f14 -= 2;
    }
    if (ovl03_D_80160c1c.f18 >= 0) {
        ovl03_D_80160c1c.f18--;
        ovl03_D_80160c1c.f16 = ((ovl03_D_80160c1c.f18 * 46) * ovl03_D_80160c1c.f18) / 484 - 46;
    }
    y = ovl03_D_80160c1c.f16 + 76;
    ovl03_D_80160c1c.f7CA = y;
    ovl03_D_80160c1c.f7F2 = y;
    ovl03_D_80160c1c.f81A = y;
    D_800c76b0.f18204 = prim_draw_sprt(D_800c76b0.f18204, ovl03_D_80160c1c.f7C4, 0, 0);
    D_800c76b0.f18204 = prim_draw_sprt(D_800c76b0.f18204, ovl03_D_80160c1c.f7EC, 0, 0);
    D_800c76b0.f18204 = prim_draw_sprt(D_800c76b0.f18204, ovl03_D_80160c1c.f814, 0, 0);
}

void title_draw_subtitle_sprite(void) {
    extern s32 prim_draw_sprt();
    extern S_c76b0_u24 D_800c76b0;

    D_800c76b0.f18204 = prim_draw_sprt(D_800c76b0.f18204, &ovl03_D_80161228, 0, 0);
}

void title_draw_flash_overlay(void) {
    extern s32 prim_draw_tile();
    extern S_800c76b0_u25 D_800c76b0;
    extern S_80160c1c_u25 ovl03_D_80160c1c;

    ovl03_D_80160888.r2 = ovl03_D_80160c1c.f14;
    ovl03_D_80160888.g2 = ovl03_D_80160c1c.f14;
    ovl03_D_80160888.b2 = ovl03_D_80160c1c.f14;
    ovl03_D_80160888.r = ovl03_D_80160c1c.f14;
    ovl03_D_80160888.g = ovl03_D_80160c1c.f14;
    ovl03_D_80160888.b = ovl03_D_80160c1c.f14;
    do {
        if (ovl03_D_80160c1c.f14 > 0) {
            D_800c76b0.f18204 = prim_draw_tile(D_800c76b0.f18204, &ovl03_D_80160888);
            D_800c76b0.f18204 = prim_draw_tile(D_800c76b0.f18204, (u8 *)&ovl03_D_80160888 + 0x20);
        }
    } while (0);
}
