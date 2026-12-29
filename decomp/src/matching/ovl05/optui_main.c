/* Merged Pure-C TU: ovl05/ovl05_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    u8 padC[0x5A - 0xC];
    s16 f5A;
    u8 pad5C[0x6E - 0x5C];
    s16 f6E;
    u8 pad70[0x82 - 0x70];
    s16 f82;
    u8 pad84[0x8C - 0x84];
} S_8017e300;
typedef struct {
    u8 pad0[0x538];
    u8 unk538;
} S_800df6b0;
typedef struct {
    u8 pad0[0x1827C];
    u8 *f_1827C;
    u8 pad1[0x18538 - 0x18280];
    u8 f_18538;
    u8 pad2[0x215FD - 0x18539];
    u8 f_215FD;
} GlobalC76B0;
typedef struct {
    u8 pad0[0xE];
    s8 f_E;
    u8 pad1[0xCB - 0xF];
    u8 f_CB;
} GlobalE9174;
typedef struct {
    u8 pad0[0x1827C];
    s32 *f1827C;
    u8 pad1[0x19A3C - 0x18280];
    s32 f19A3C;
    u8 pad2[0x215FC - 0x19A40];
    s16 f215FC;
} S_800c76b0;
typedef struct {
    u8 pad0[0xE];
    s8 fE;
    u8 pad1[0xCB - 0xF];
    u8 fCB;
} S_800e9174;
typedef struct {
    u8 pad[0x1825E];
    u16 unk1825E;
} S_800c76b0_u8;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x25C];
        u16 f25C;
        u8 pad25E[0xA];
        u32 f268;
        u8 pad26C[0x2CD];
        u8 f539;
        u8 pad53A[0x1502];
        s32 f1A3C;
    } s18000;
    u8 pad19A40[0x65C0];
    struct {
        u8 pad0[0x148E];
        u8 f148E;
    } s20000;
} GameState;
typedef struct {
    u8 f0;
    u8 f1;
} Pair2;
typedef struct {
    u8 f0;
    u8 pad1[7];
} Entry8;
typedef struct {
    u8 pad[0x204];
    s32 f204;
} StructDF6B0;
typedef struct {
    u8 raw[0x14];
} Elem14;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
    u8 pad19A40[0x7A4E];
    u8 f2148E;
    u8 pad2148F[0x19];
    u32 f214A8;
} GameState_u11;
typedef struct {
    u8 pad0[0x6E];
    s16 f6E;
    u8 pad70[0x12];
    s16 f82;
    u8 pad84[0x8];
} Ovl05Item;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x25C];
        u16 f25C;
        u8 pad25E[0xA];
        u32 f268;
        u8 pad26C[0x2CD];
        s8 f539;
        u8 pad53A[0x1502];
        s32 f1A3C;
    } s18000;
} GameState_u12;
typedef struct {
    u8 pad00[2];
    s8 f02;
    u8 pad03[1];
    s16 f04;
    s16 f06;
} SndEntry;
typedef struct {
    s8 f00;
    u8 pad01[7];
} MenuItem;
typedef struct {
    u8 pad[0x18268];
    s32 f18268;
} GlobalC76B0_u13;
typedef struct {
    u8 pad[0xCB];
    u8 fCB;
} StructE9174;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    s32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
} GState;
typedef struct {
    u8 f0;
    u8 f1;
} Entry2;
typedef struct {
    s8 f0;
    u8 pad[7];
} Entry8_u14;
typedef struct {
    u8 pad00[0x18539];
    u8 f18539;
    u8 pad1853A[0x8F54];
    u8 f2148E;
} GState_u15;
typedef struct {
    s8 f0;
    u8 pad[7];
} Item8;
typedef struct {
    u8 pad00[2];
    u8 f02;
} Ovl05Sub;
typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} Glyph4;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s16 x;
    s16 y;
} Item8_u16;
typedef struct {
    u32 f00;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    s16 clut;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    s16 tpage;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    s16 pad1A;
    s16 x3;
    s16 y3;
    u8 u3;
    u8 v3;
    s16 pad22;
    void *tex;
} Poly28;
typedef struct {
    u8 pad0[0x200];
    void *f200;
    u8 pad204[0x334];
    u8 f538;
} GlobalDF6B0;
typedef struct {
    u16 v[6];
} Arr6;
typedef struct {
    u8 u, v, w, h;
} TexInfo;
typedef struct {
    u32 tag;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1A;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad22;
    void *f24;
} PolyFT4;
typedef struct {
    u8 pad00[0x204];
    s32 f204;
} OtStruct;
typedef struct {
    u8 f0;
    u8 f1;
} S_de20;
typedef struct {
    u8 f0;
    u8 pad[7];
} S_df58;

extern u8 ovl05_D_8017e5cc;
extern void (*ovl05_D_8017e530[])(void);
extern u8 ovl05_D_8017e9e4[];
extern u8 ovl05_D_8017e5bf;
extern u8 ovl05_D_8017e5c2;
extern u8 ovl05_D_8017e5bc;
extern s32 D_800c52dc;
extern s32 D_800e924c;
extern s32 ovl05_D_8017e5b0;
extern s32 ovl05_D_8017e5b4;
extern s32 ovl05_D_8017e5b8;
extern u8 ovl05_D_8017e5bd;
extern u8 ovl05_D_8017e5be;
extern u8 ovl05_D_8017e5c0;
extern u8 ovl05_D_8017e5c1;
extern u8 ovl05_D_8017e5cb;
extern u8 ovl05_D_8017e5ce;
extern s32 ovl05_D_8017e5d4;
extern s32 D_800e911c;
extern s32 D_800e9120;
extern void (*ovl05_D_8017e548[])(void);
extern u8 D_80119e73;
extern u8 D_80119e74;
extern u8 ovl05_D_8017e5c3;
extern u8 ovl05_D_8017e5c5;
extern u8 D_800e923e;
extern SndEntry D_80119ee4[];
extern u8 ovl05_D_8017de22;
extern u32 ovl05_D_8017de2c[];
extern u8 ovl05_D_8017e210[];
extern Arr6 ovl05_D_8017ddf4;
extern Arr6 ovl05_D_8017de00;
extern u8 ovl05_D_8017e5dc[];
extern s32 D_8010b6e8;
extern s32 ovl05_D_8017de0c;
extern s32 ovl05_D_8017e594;

extern s32 task_sleep();
extern s32 fade_is_channel_done();
extern void fade_set_channel_rect();
extern void fade_set_bg_clear_mode();
extern s32 gfx_get_video_mode_idx();
extern void main_queue_video_mode();
extern s32 prim_load_rom_tex();
extern void task_suspend();
extern void pad_ctrl_set_repeat_config();
extern void main_queue_bg_image();
extern void main_request_bg_zbuf_clear();
extern void task_exit();
extern void task_resume();
extern s32 prim_draw_sprt(s32, Elem14 *, s32, s32);
extern void se_bank_apply_master_volume(s32);
extern void bgm_ctrl_set_stereo_mode(s32);
extern void bgmseq_set_slot_volume(s32, s32, s32);
extern void prim_reset_rdp_cache(void);
extern u32 camutil_bswap32(u32);
extern s32 rom_archive_load_entry();
extern void gfx_set_active_bg_image();
void optui_init(void);
void optui_dispatch_page(void);
void optui_draw_keycfg_sprites(void);
void optui_refresh_page_labels(void);
void optui_draw_menu_text(void);
void optui_draw_volume_digits(void *arg0);
void optui_format_volume_digits(s32 arg0, u32 arg1, s32 arg2);

void optui_update_keycfg_arrows(void) {
    extern S_8017e300 ovl05_D_8017e300[4];
    extern u8 ovl05_D_8017e5c4[];

    ovl05_D_8017e300[3].f6E = 0;
    ovl05_D_8017e300[2].f6E = 0;
    ovl05_D_8017e300[1].f6E = 0;
    ovl05_D_8017e300[0].f6E = 0;
    ovl05_D_8017e300[3].f82 = 0;
    ovl05_D_8017e300[2].f82 = 0;
    ovl05_D_8017e300[1].f82 = 0;
    ovl05_D_8017e300[0].f82 = 0;
    if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 4) {
        ovl05_D_8017e300[3].fA = 0;
        ovl05_D_8017e300[2].fA = 0;
        ovl05_D_8017e300[1].fA = 0;
        ovl05_D_8017e300[0].fA = 0;
        ovl05_D_8017e300[3].f5A = 0x20;
        ovl05_D_8017e300[2].f5A = 0x20;
        ovl05_D_8017e300[1].f5A = 0x20;
        ovl05_D_8017e300[0].f5A = 0x20;
    } else {
        ovl05_D_8017e300[3].fA = 0x20;
        ovl05_D_8017e300[2].fA = 0x20;
        ovl05_D_8017e300[1].fA = 0x20;
        ovl05_D_8017e300[0].fA = 0x20;
        ovl05_D_8017e300[3].f5A = 0;
        ovl05_D_8017e300[2].f5A = 0;
        ovl05_D_8017e300[1].f5A = 0;
        ovl05_D_8017e300[0].f5A = 0;
    }
}

void optui_main(void) {
    extern S_800df6b0 D_800df6b0;
    extern u8 ovl05_D_8017e5c9;
    extern void *ovl05_D_8017e5d8;

    s32 da = 1, db = 2;
    optui_init();
    while (1) {
        ovl05_D_8017e5d8 = &ovl05_D_8017e9e4[D_800df6b0.unk538 * 0xE10];
        ovl05_D_8017e530[ovl05_D_8017e5c9]();
        optui_refresh_page_labels();
        if (ovl05_D_8017e5cc != 1) {
            optui_draw_menu_text();
        } else {
            optui_draw_keycfg_sprites();
        }
        task_sleep(1);
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
        da ^= db; db ^= da;
    }
}

void optui_state_active(void) {
    optui_dispatch_page();
}

s32 optui_state_fade_in(void) {
    extern s32 fade_start_channel();
    extern s32 n64_sched_set_audio_pause();
    extern u8 ovl05_D_8017e5c9;

    s32 var_v0;
    s32 pad[2];

    var_v0 = fade_is_channel_done(0);
    if (var_v0 != 0) {
        fade_start_channel(0x200, 0, 7, 1);
        ovl05_D_8017e5bf &= 0xF7;
        ovl05_D_8017e5c9 = 1;
        var_v0 = n64_sched_set_audio_pause(1);
    }
    return var_v0;
}

void optui_state_start_fade_out(void) {
    extern void fade_start_channel();
    extern void n64_sched_set_audio_pause();
    extern u8 ovl05_D_8017e5c9;
    extern u8 ovl05_D_8017e5cd;

    s32 sp10[2];

    n64_sched_set_audio_pause(0);
    if (ovl05_D_8017e5bf & 8) {
        fade_start_channel(0x200, 0xC00, 7, 1);
        if (ovl05_D_8017e5cd != 3 && ovl05_D_8017e5cc != 3 && ovl05_D_8017e5cd != 1 && ovl05_D_8017e5cc != 1) {
            sp10[0] = 0x3000;
            sp10[1] = 0x40018F00;
            fade_set_channel_rect(0, 0, 0xFFFF, sp10);
        } else {
            fade_set_channel_rect(0, 0, 0xFFFF, NULL);
        }
    } else {
        fade_start_channel(0x200, 0x1800, 7, 1);
        fade_set_channel_rect(0, 0, 0xFFFF, NULL);
    }
    if (ovl05_D_8017e5c2 != 0) {
        ovl05_D_8017e5c9 = 3;
        ovl05_D_8017e5c2 = 0;
    } else {
        ovl05_D_8017e5c2 = 1;
    }
}

void optui_state_finish_fade_out(void) {
    extern void fade_start_channel();
    extern u8 ovl05_D_8017de20[];
    extern u8 ovl05_D_8017df58[];
    extern u8 ovl05_D_8017e5c4[];
    extern u8 ovl05_D_8017e5c9;
    extern u8 ovl05_D_8017e5cd;

    s32 sp10[2];

    if (fade_is_channel_done(0) != 0) {
        ovl05_D_8017df58[(ovl05_D_8017de20[ovl05_D_8017e5cc * 2] + ovl05_D_8017e5c4[ovl05_D_8017e5cc]) * 8] = 5;
        if (ovl05_D_8017e5bf & 8) {
            fade_start_channel(0x200, -0xC00, 7, 1);
            if (ovl05_D_8017e5cd == 3 || ovl05_D_8017e5cc == 3 || ovl05_D_8017e5cd == 1 || ovl05_D_8017e5cc == 1) {
                if (ovl05_D_8017e5cd == 3 || ovl05_D_8017e5cd == 1) {
                    fade_set_bg_clear_mode(4, 1);
                    ovl05_D_8017e5bf |= 1;
                    fade_set_bg_clear_mode(3, 0);
                    if (ovl05_D_8017e5cd == 3) {
                        ovl05_D_8017e5bc = 1;
                    } else {
                        ovl05_D_8017e5bc = 0;
                    }
                    ovl05_D_8017e5c9 = 5;
                } else {
                    fade_set_bg_clear_mode(4, 1);
                    ovl05_D_8017e5c9 = 0;
                    ovl05_D_8017e5bf &= ~1;
                }
                fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
            } else {
                sp10[0] = 0x3000;
                sp10[1] = 0x40018F00;
                fade_set_channel_rect(0, 0x7FFF, 0xFFFF, sp10);
                ovl05_D_8017e5c9 = 0;
            }
            ovl05_D_8017e5cc = ovl05_D_8017e5cd;
        } else {
            fade_start_channel(0x200, 0, 7, 1);
            fade_set_channel_rect(0, 0x7FFF, 1, 0);
            ovl05_D_8017e5c9 = 4;
        }
    }
}

void optui_init(void) {
    extern void fade_start_channel();
    extern GlobalC76B0 D_800c76b0;
    extern GlobalE9174 D_800e9174;
    extern s32 D_8010bfa8;
    extern s32 ovl05_D_8017e55c;
    extern u8 ovl05_D_8017e5c4[5];
    extern u8 ovl05_D_8017e5c9;
    extern u8 ovl05_D_8017e5ca;
    extern u8 ovl05_D_8017e5cd;
    extern s32 ovl05_D_8017e5d0;

    u8 saved;
    s32 pad[4];

    ovl05_D_8017e5be = 0;
    D_8010bfa8 = (D_8010bfa8 << 1) | 1;
    task_suspend(0);
    ovl05_D_8017e5b8 = D_800e924c;
    ovl05_D_8017e5b4 = gfx_get_video_mode_idx();
    main_queue_video_mode(0);
    fade_set_bg_clear_mode(4, 1);
    saved = D_800c76b0.f_18538;
    D_800c76b0.f_18538 = 0;
    fade_set_channel_rect(0, 0x7FFF, 1, 0);
    D_800c76b0.f_18538 = 1;
    fade_set_channel_rect(0, 0x7FFF, 1, 0);
    {
        u8 cb = D_800e9174.f_CB;
        D_800e9174.f_CB = 0;
        D_800c76b0.f_18538 = saved;
        ovl05_D_8017e5cb = cb;
    }
    pad_ctrl_set_repeat_config(0xF00C, 0xC04);
    D_800e9174.f_E = 0;
    ovl05_D_8017e5ce = D_800c76b0.f_215FD;
    if (D_800c76b0.f_1827C != NULL) {
        ovl05_D_8017e5d4 = *(s32 *)(D_800c76b0.f_1827C + 0x2C);
    }
    ovl05_D_8017e5c9 = 0;
    ovl05_D_8017e5ca = 0;
    ovl05_D_8017e5d0 = 0x2C808080;
    ovl05_D_8017e5bf = 0;
    ovl05_D_8017e5bc = 0;
    ovl05_D_8017e5bd = 0;
    ovl05_D_8017e5cd = 0;
    ovl05_D_8017e5cc = 0;
    ovl05_D_8017e5c4[0] = 0;
    ovl05_D_8017e5c4[1] = 0;
    ovl05_D_8017e5c4[2] = 0;
    ovl05_D_8017e5c4[3] = 0;
    ovl05_D_8017e5c4[4] = 0;
    ovl05_D_8017e5c2 = 0;
    ovl05_D_8017e5c0 = 0;
    ovl05_D_8017e5c1 = 0;
    ovl05_D_8017e5b0 = prim_load_rom_tex(D_800c52dc + 0x3B800, &ovl05_D_8017e55c, 0x14C8, 1);
    fade_start_channel(0x200, -0x1800, 7, 1);
}

void optui_exit(void) {
    extern S_800c76b0 D_800c76b0;
    extern S_800e9174 D_800e9174;
    extern u32 D_8010bfa8;

    s32 pad[2];

    D_800e9174.fCB = ovl05_D_8017e5cb;
    if (ovl05_D_8017e5bf & 0x10) {
        D_800c76b0.f19A3C |= 0x1000;
    }
    if (!(D_800c76b0.f19A3C & 0x08000000)) {
        if (D_800c76b0.f1827C != NULL) {
            (*(s32 *)((s8 *)(D_800c76b0.f1827C) + (0x2C))) = ovl05_D_8017e5d4;
        }
        D_800e9174.fE = 2;
        D_800c76b0.f215FC = ovl05_D_8017e5ce;
        fade_set_bg_clear_mode(0, 0);
    }
    task_resume(0);
    main_queue_video_mode(ovl05_D_8017e5b4);
    D_800e9120 = -1;
    D_800e911c = -1;
    D_8010bfa8 >>= 1;
    main_queue_bg_image(ovl05_D_8017e5b8);
    main_request_bg_zbuf_clear();
    task_exit();
}

void optui_dispatch_page(void) {
    extern f32 sndmgr_queue_sfx_3d();
    extern S_800c76b0_u8 D_800c76b0;
    extern u8 ovl05_D_8017e5c9;

    if ((ovl05_D_8017e5bf & 0xC) == 0) {
        if (D_800c76b0.unk1825E & 0x100) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            ovl05_D_8017e5c9 = 2;
            return;
        }
        ovl05_D_8017e548[ovl05_D_8017e5cc]();
    }
}

void optui_page_main(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GameState D_800c76b0;
    extern Pair2 ovl05_D_8017de20[];
    extern Entry8 ovl05_D_8017df58[];
    extern u8 ovl05_D_8017e5c4[];
    extern u8 ovl05_D_8017e5c9;
    extern u8 ovl05_D_8017e5ca;
    extern u8 ovl05_D_8017e5cd;
    extern u32 ovl05_D_8017e5d0;

    optui_update_keycfg_arrows();
    if (D_800c76b0.s18000.f268 & 0x2000) {
        ovl05_D_8017e5bf |= 4;
        ovl05_D_8017e5c9 = 2;
        sndmgr_queue_sfx_3d(0x04050000, 0);
    } else if (D_800c76b0.s18000.f268 & 0x1000) {
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 4) {
            ovl05_D_8017e5bf |= 4;
            ovl05_D_8017e5c9 = 2;
            sndmgr_queue_sfx_3d(0x04050000, 0);
        } else {
            ovl05_D_8017e5bf |= 8;
            ovl05_D_8017e5c9 = 2;
            sndmgr_queue_sfx_3d(0x04060000, 0);
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            ovl05_D_8017e5cd = ovl05_D_8017e5c4[ovl05_D_8017e5cc] + 1;
            switch (ovl05_D_8017e5cd) {
            case 0:
                break;
            case 1:
                ovl05_D_8017e5bd = ovl05_D_8017e5c5 = D_800c76b0.s20000.f148E;
                break;
            case 2:
                ovl05_D_8017e5c1 = 1;
                ovl05_D_8017e5c3 = 0;
                optui_format_volume_digits(0, D_80119e74, ovl05_D_8017e5cd);
                optui_format_volume_digits(3, D_80119e73, ovl05_D_8017e5cd);
                if (D_800c76b0.s18000.f539 != 0) {
                    ovl05_D_8017e5c4[ovl05_D_8017e5cd] = 4;
                } else {
                    ovl05_D_8017e5c4[ovl05_D_8017e5cd] = 0;
                }
                break;
            case 3:
            case 4:
                ovl05_D_8017e5c4[ovl05_D_8017e5cd] = 0;
                break;
            }
        }
    } else if (D_800c76b0.s18000.f1A3C < 0) {
        if (D_800c76b0.s18000.f25C & 0x1000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 = 5;
            ovl05_D_8017e5c4[ovl05_D_8017e5cc]--;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 0xFF) {
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 0;
            } else {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (D_800c76b0.s18000.f25C & 0x4000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 = 5;
            ovl05_D_8017e5c4[ovl05_D_8017e5cc]++;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 5) {
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 4;
            } else {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
    }
}

void optui_draw_keycfg_sprites(void) {
    extern StructDF6B0 D_800df6b0;
    extern Elem14 ovl05_D_8017e300[][7];

    Elem14 *p = &ovl05_D_8017e300[0][0];
    s32 i = 7;
    p += ovl05_D_8017e5bd * 7;

    do {
        D_800df6b0.f204 = prim_draw_sprt(D_800df6b0.f204, p, 0, 0);
        p++;
        i--;
    } while (i != 0);
}

void optui_page_key_config(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GameState_u11 D_800c76b0;
    extern Ovl05Item ovl05_D_8017e300[4];
    extern u8 ovl05_D_8017e5c4[];
    extern u8 ovl05_D_8017e5c9;
    extern u8 ovl05_D_8017e5ca;
    extern u8 ovl05_D_8017e5cd;
    extern u32 ovl05_D_8017e5d0;

    if (D_800c76b0.f18268 & 0x2000) {
        ovl05_D_8017e5c9 = 2;
        ovl05_D_8017e5ca = 0;
        ovl05_D_8017e5d0 = 0x2C808080;
        ovl05_D_8017e5cd = 0;
        ovl05_D_8017e5bf |= 8;
        sndmgr_queue_sfx_3d(0x04050000, 0);
        return;
    }
    if ((D_800c76b0.f18268 & 0x1000) && ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 4) {
        if (ovl05_D_8017e5bd & 1) {
            D_800c76b0.f214A8 &= ~1;
        } else {
            D_800c76b0.f214A8 |= 1;
        }
        ovl05_D_8017e5c9 = 2;
        ovl05_D_8017e5ca = 0;
        ovl05_D_8017e5d0 = 0x2C808080;
        ovl05_D_8017e5cd = 0;
        ovl05_D_8017e5bf |= 8;
        D_800c76b0.f2148E = ovl05_D_8017e5bd;
        D_800e923e = ovl05_D_8017e5bd;
        sndmgr_queue_sfx_3d(0x04050000, 0);
        return;
    }
    optui_update_keycfg_arrows();
    if (D_800c76b0.f19A3C < 0) {
        if (D_800c76b0.f1825C & 0x1000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 4) {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            ovl05_D_8017e5c4[ovl05_D_8017e5cc] = ovl05_D_8017e5bd;
        }
        if (D_800c76b0.f1825C & 0x4000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 4) {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 4;
        }
        if ((D_800c76b0.f1825C & 0x8000) && ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 4) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            sndmgr_queue_sfx_3d(0x04040000, 0);
            if (--ovl05_D_8017e5bd == 0xFF) {
                ovl05_D_8017e5bd = 3;
            }
            ovl05_D_8017e5c4[ovl05_D_8017e5cc] = ovl05_D_8017e5bd;
        }
        if ((D_800c76b0.f1825C & 0x2000) && ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 4) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            sndmgr_queue_sfx_3d(0x04040000, 0);
            if (++ovl05_D_8017e5bd == 4) {
                ovl05_D_8017e5bd = 0;
            }
            ovl05_D_8017e5c4[ovl05_D_8017e5cc] = ovl05_D_8017e5bd;
        }
    }
    if ((D_800c76b0.f1825C & 0x8000) && ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 4) {
        ovl05_D_8017e300[3].f6E = 0x20;
        ovl05_D_8017e300[2].f6E = 0x20;
        ovl05_D_8017e300[1].f6E = 0x20;
        ovl05_D_8017e300[0].f6E = 0x20;
    }
    if ((D_800c76b0.f1825C & 0x2000) && ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 4) {
        ovl05_D_8017e300[3].f82 = 0x20;
        ovl05_D_8017e300[2].f82 = 0x20;
        ovl05_D_8017e300[1].f82 = 0x20;
        ovl05_D_8017e300[0].f82 = 0x20;
    }
    optui_draw_keycfg_sprites();
}

void optui_page_sound(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GameState_u12 D_800c76b0;
    extern u8 ovl05_D_8017de20[][2];
    extern MenuItem ovl05_D_8017df58[];
    extern u8 ovl05_D_8017e5c4[];
    extern s8 ovl05_D_8017e5c9;
    extern s8 ovl05_D_8017e5ca;
    extern s8 ovl05_D_8017e5cd;
    extern s32 ovl05_D_8017e5d0;

    optui_format_volume_digits(0, D_80119e74, ovl05_D_8017e5cc);
    optui_format_volume_digits(3, D_80119e73, ovl05_D_8017e5cc);

    if ((D_800c76b0.s18000.f268 & 0x2000) ||
        ((D_800c76b0.s18000.f268 & 0x1000) && ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 3)) {
        ovl05_D_8017e5c9 = 2;
        ovl05_D_8017e5ca = 0;
        ovl05_D_8017e5d0 = 0x2C808080;
        ovl05_D_8017e5cd = 0;
        ovl05_D_8017e5bf |= 8;
        sndmgr_queue_sfx_3d(0x04050000, 0);
        return;
    }

    if (D_800c76b0.s18000.f268 & 0x1000) {
        return;
    }

    if (D_800c76b0.s18000.f25C & 0xA000) {
        if (ovl05_D_8017e5c3 >= 10) {
            ovl05_D_8017e5c3--;
            ovl05_D_8017e5c1 = 10;
        }
    } else {
        ovl05_D_8017e5c1 = 1;
        ovl05_D_8017e5c3 = 0;
    }

    if (D_800c76b0.s18000.f1A3C < 0) {
        if (D_800c76b0.s18000.f25C & 0x1000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f00 = 5;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] < 4) {
                ovl05_D_8017e5c4[ovl05_D_8017e5cc]--;
                if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 0xFF) {
                    ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 0;
                } else {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
        }
        if (D_800c76b0.s18000.f25C & 0x4000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 0 || ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 4) {
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f00 = 1;
            } else {
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f00 = 5;
            }
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] < 4) {
                ovl05_D_8017e5c4[ovl05_D_8017e5cc]++;
                if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 4) {
                    ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 3;
                } else {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            } else {
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 1;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (D_800c76b0.s18000.f25C & 0x8000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            switch (ovl05_D_8017e5c4[ovl05_D_8017e5cc]) {
            case 0:
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0]].f00 = 5;
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 4;
                D_800c76b0.s18000.f539 = 1;
                bgm_ctrl_set_stereo_mode(1);
                sndmgr_queue_sfx_3d(0x04040000, 0);
                break;
            case 1:
                ovl05_D_8017e5c3++;
                D_80119e74 -= ovl05_D_8017e5c1;
                if (D_80119e74 >= 101) {
                    D_80119e74 = 0;
                } else {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                optui_format_volume_digits(0, D_80119e74, ovl05_D_8017e5cc);
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 7].f00 = 1;
                bgmseq_set_slot_volume(D_80119ee4[0].f02, D_80119ee4[0].f04, D_80119ee4[0].f06);
                bgmseq_set_slot_volume(D_80119ee4[1].f02, D_80119ee4[1].f04, D_80119ee4[1].f06);
                bgmseq_set_slot_volume(D_80119ee4[2].f02, D_80119ee4[2].f04, D_80119ee4[2].f06);
                se_bank_apply_master_volume(1);
                break;
            case 2:
                ovl05_D_8017e5c3++;
                D_80119e73 -= ovl05_D_8017e5c1;
                if (D_80119e73 >= 101) {
                    D_80119e73 = 0;
                } else {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                optui_format_volume_digits(3, D_80119e73, ovl05_D_8017e5cc);
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 11].f00 = 1;
                se_bank_apply_master_volume(1);
                break;
            case 4:
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 4].f00 = 5;
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 0;
                D_800c76b0.s18000.f539 = 0;
                bgm_ctrl_set_stereo_mode(0);
                sndmgr_queue_sfx_3d(0x04040000, 0);
                break;
            }
        }
        if (D_800c76b0.s18000.f25C & 0x2000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            switch (ovl05_D_8017e5c4[ovl05_D_8017e5cc]) {
            case 0:
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0]].f00 = 5;
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 4;
                D_800c76b0.s18000.f539 = 1;
                bgm_ctrl_set_stereo_mode(1);
                sndmgr_queue_sfx_3d(0x04040000, 0);
                break;
            case 1:
                ovl05_D_8017e5c3++;
                D_80119e74 += ovl05_D_8017e5c1;
                if (D_80119e74 >= 101) {
                    D_80119e74 = 100;
                } else {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                optui_format_volume_digits(0, D_80119e74, ovl05_D_8017e5cc);
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 9].f00 = 1;
                bgmseq_set_slot_volume(D_80119ee4[0].f02, D_80119ee4[0].f04, D_80119ee4[0].f06);
                bgmseq_set_slot_volume(D_80119ee4[1].f02, D_80119ee4[1].f04, D_80119ee4[1].f06);
                bgmseq_set_slot_volume(D_80119ee4[2].f02, D_80119ee4[2].f04, D_80119ee4[2].f06);
                se_bank_apply_master_volume(1);
                break;
            case 2:
                ovl05_D_8017e5c3++;
                D_80119e73 += ovl05_D_8017e5c1;
                if (D_80119e73 >= 101) {
                    D_80119e73 = 100;
                } else {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                optui_format_volume_digits(3, D_80119e73, ovl05_D_8017e5cc);
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 13].f00 = 1;
                se_bank_apply_master_volume(1);
                break;
            case 4:
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 4].f00 = 5;
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 0;
                D_800c76b0.s18000.f539 = 0;
                bgm_ctrl_set_stereo_mode(0);
                sndmgr_queue_sfx_3d(0x04040000, 0);
                break;
            }
        }
    }

    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 7].f00 = 0;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 8].f00 = 1;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 9].f00 = 0;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 10].f00 = 1;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 11].f00 = 0;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 12].f00 = 1;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 13].f00 = 0;
    ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 14].f00 = 1;

    if (D_800c76b0.s18000.f25C & 0x8000) {
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 1) {
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 7].f00 = 1;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 8].f00 = 0;
        }
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 2) {
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 11].f00 = 1;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 12].f00 = 0;
        }
    }
    if (D_800c76b0.s18000.f25C & 0x2000) {
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 1) {
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 9].f00 = 1;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 10].f00 = 0;
        }
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 2) {
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 13].f00 = 1;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc][0] + 14].f00 = 0;
        }
    }
}

void optui_page_display(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GlobalC76B0_u13 D_800c76b0;
    extern StructE9174 D_800e9174;
    extern s8 ovl05_D_8017e5c9;
    extern s8 ovl05_D_8017e5ca;
    extern s8 ovl05_D_8017e5cd;
    extern s32 ovl05_D_8017e5d0;

    s32 flags = D_800c76b0.f18268;
    if (flags & 0x3000) {
        u8 tmp;
        u8 cb;
        ovl05_D_8017e5c9 = 2;
        ovl05_D_8017e5ca = 0;
        ovl05_D_8017e5d0 = 0x2C808080;
        ovl05_D_8017e5cd = 0;
        tmp = ovl05_D_8017e5bf | 8;
        cb = D_800e9174.fCB;
        ovl05_D_8017e5bf = tmp;
        D_800e9174.fCB = cb;
        if (flags & 0x1000) {
            sndmgr_queue_sfx_3d(0x04060000, 0);
        } else {
            sndmgr_queue_sfx_3d(0x04050000, 0);
        }
    }
}

void optui_page_quit_confirm(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern GState D_800c76b0;
    extern Entry2 ovl05_D_8017de20[];
    extern Entry8_u14 ovl05_D_8017df58[];
    extern u8 ovl05_D_8017e5c4[];
    extern s8 ovl05_D_8017e5c9;
    extern s8 ovl05_D_8017e5ca;
    extern s8 ovl05_D_8017e5cd;
    extern s32 ovl05_D_8017e5d0;

    if (D_800c76b0.f18268 & 0x2000) {
        ovl05_D_8017e5c9 = 2;
        ovl05_D_8017e5ca = 0;
        ovl05_D_8017e5d0 = 0x2C808080;
        ovl05_D_8017e5cd = 0;
        ovl05_D_8017e5bf |= 8;
        sndmgr_queue_sfx_3d(0x04050000, 0);
        return;
    }
    if (D_800c76b0.f18268 & 0x1000) {
        sndmgr_queue_sfx_3d(0x04060000, 0);
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 1) {
            ovl05_D_8017e5bf |= 0x10;
            ovl05_D_8017e5c9 = 2;
            return;
        }
        ovl05_D_8017e5c9 = 2;
        ovl05_D_8017e5ca = 0;
        ovl05_D_8017e5d0 = 0x2C808080;
        ovl05_D_8017e5cd = 0;
        ovl05_D_8017e5bf |= 8;
        return;
    }
    if (D_800c76b0.f19A3C < 0) {
        if (D_800c76b0.f1825C & 0x1000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 2) {
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 = 5;
                if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 0) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 0;
            }
        }
        if (D_800c76b0.f1825C & 0x4000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 = 5;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 2) {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
            ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 2;
        }
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 2) {
            if (D_800c76b0.f1825C & 0x8000) {
                ovl05_D_8017e5ca = 0;
                ovl05_D_8017e5d0 = 0x2C808080;
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 = 5;
                if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 1) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 1;
            }
            if (D_800c76b0.f1825C & 0x2000) {
                ovl05_D_8017e5ca = 0;
                ovl05_D_8017e5d0 = 0x2C808080;
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 = 5;
                if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 0) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 0;
            }
        }
    }
}

void optui_refresh_page_labels(void) {
    extern GState_u15 D_800c76b0;
    extern Item8 ovl05_D_8017df58[];
    extern Ovl05Sub ovl05_D_8017e5c4;

    s32 i;
    s32 base;
    s32 idx;
    Ovl05Sub *p;

    switch (ovl05_D_8017e5cc) {
    case 0:
        ovl05_D_8017df58[5].f0 = 0x40;
        ovl05_D_8017df58[6].f0 = 0x40;
        ovl05_D_8017df58[7].f0 = 0x40;
        ovl05_D_8017df58[8].f0 = 0x40;
        ovl05_D_8017df58[D_800c76b0.f2148E + 5].f0 = 0x41;
        ovl05_D_8017df58[9].f0 = 0x40;
        ovl05_D_8017df58[10].f0 = 0x40;
        ovl05_D_8017df58[D_800c76b0.f18539 + 9].f0 = 0x41;
        break;
    case 1:
        i = 18;
        base = ovl05_D_8017de22 + 8;
        do {
            i--;
            idx = base + i;
            ovl05_D_8017df58[idx].f0 = 0;
            ovl05_D_8017df58[idx].f0 = (ovl05_D_8017de2c[ovl05_D_8017e5bd] >> i) & 1;
        } while (i != 0);
        break;
    case 2:
        p = &ovl05_D_8017e5c4;
        if (p->f02 == 0) {
            if (D_800c76b0.f18539 != 0) {
                p->f02 = 4;
            } else {
                p->f02 = 0;
            }
        }
        optui_draw_volume_digits(p);
        break;
    }
}

void optui_draw_menu_text(void) {
    extern Glyph4 ovl05_D_8017de38[];
    extern void *prim_draw_poly_ft4_quad(void *, void *, s32);

    extern GlobalDF6B0 D_800df6b0;
    extern Entry2 ovl05_D_8017de20[];
    extern Item8_u16 ovl05_D_8017df58[87];
    extern u8 ovl05_D_8017e55c[];
    extern u8 ovl05_D_8017e5c4[];
    extern u8 ovl05_D_8017e5ca;
    extern s32 ovl05_D_8017e5d0;
    extern Poly28 *ovl05_D_8017e5d8;

    Item8_u16 *item = &ovl05_D_8017df58[87];
    u32 col;
    u16 pri;

    if (ovl05_D_8017e5ca & 0x20) {
        ovl05_D_8017e5d0 += 0x00020202;
    } else {
        ovl05_D_8017e5d0 -= 0x00020202;
    }
    ovl05_D_8017e5ca++;
    prim_reset_rdp_cache();
    do {
        item--;
        if (item->f0 & 1) {
            pri = 0;
            if (item->f1 == ovl05_D_8017e5cc) {
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 |= 0x22;
                col = 0x2C808080;
                if (item->f0 & 4) {
                    col = 0x2EA07070;
                }
                if (item->f0 & 0x20) {
                    col = ovl05_D_8017e5d0;
                }
                if (item->f0 & 0x40) {
                    col = 0x2EFF5858;
                }
                pri = (!(ovl05_D_8017e5bf & 2)) << 15;
            } else {
                if (item->f1 >= 5) {
                    col = 0x2C606060;
                    pri = 0x200;
                    if (D_800df6b0.f538 != 0) {
                        if (item->f1 == 6) {
                            item->x++;
                            if (item->x > 0x168) {
                                item->x = -0x77;
                            }
                        }
                        if (item->f1 == 7) {
                            item->x--;
                            if (item->x < -0x78) {
                                item->x = 0x167;
                            }
                        }
                    }
                }
                if (ovl05_D_8017e5bf & 1) {
                    pri = 0;
                }
            }
            if (pri != 0) {
                u8 *str = ovl05_D_8017e210;
                s32 cnt = 0;
                s16 x, y;
                while (item->f3 != cnt) {
                    if (*str == 0xFF) {
                        cnt++;
                    }
                    str++;
                }
                x = item->x;
                y = item->y;
                if (*str != 0xFF) {
                    do {
                        Glyph4 *g = &ovl05_D_8017de38[*str];
                        Poly28 *poly = ovl05_D_8017e5d8;
                        u8 u = g->u;
                        u8 w = g->w;
                        u8 v = g->v;
                        u8 h = g->h;
                        u8 u1 = u + w;
                        u8 v1 = v + h;
                        s16 x1 = x + w;
                        s16 y1 = y + h;
                        poly->f00 = camutil_bswap32(col);
                        poly->x0 = x;
                        poly->y0 = y;
                        poly->u0 = g->u;
                        poly->v0 = g->v;
                        poly->clut = 0;
                        poly->x1 = x1;
                        poly->y1 = y;
                        poly->u1 = u1;
                        poly->v1 = g->v;
                        poly->tpage = 0x9E;
                        poly->x2 = x;
                        poly->y2 = y1;
                        poly->u2 = g->u;
                        poly->v2 = v1;
                        poly->x3 = x1;
                        poly->y3 = y1;
                        poly->u3 = u1;
                        poly->v3 = v1;
                        ((u8 *)poly)[3] = 0;
                        poly->pad1A = 0;
                        if (item < &ovl05_D_8017df58[63]) {
                            poly->tex = ovl05_D_8017e55c;
                            str++;
                        } else {
                            poly->tex = ovl05_D_8017e55c;
                            str++;
                        }
                        D_800df6b0.f200 = prim_draw_poly_ft4_quad(D_800df6b0.f200, poly, 0);
                        x += g->w;
                        ovl05_D_8017e5d8++;
                    } while (*str != 0xFF);
                }
            }
        }
    } while (item != ovl05_D_8017df58);
}

void optui_draw_volume_digits(void *arg0) {
    extern OtStruct D_800df6b0;
    extern TexInfo ovl05_D_8017de38[];
    extern s32 ovl05_D_8017e55c;
    extern PolyFT4 *ovl05_D_8017e5d8;
    extern s32 prim_draw_poly_ft4_quad(s32, PolyFT4 *, s32);

    s32 i = 6;
    Arr6 x = ovl05_D_8017ddf4;
    Arr6 y = ovl05_D_8017de00;

    prim_reset_rdp_cache();
    do {
        i--;
        if (ovl05_D_8017e5dc[i] == 0xFF) {
            i -= 2;
        } else {
            TexInfo *t = &ovl05_D_8017de38[ovl05_D_8017e5dc[i]];
            PolyFT4 *p = ovl05_D_8017e5d8;
            s32 x0 = x.v[i];
            s32 y0 = y.v[i];
            s32 u = t->u;
            s32 w = t->w;
            s32 v = t->v;
            s32 h = t->h;
            s32 x1, y2, u1, v2;

            p->tag = 0x2C58A058;
            p->x0 = x.v[i];
            p->y0 = y.v[i];
            p->u0 = t->u;
            p->v0 = t->v;
            p->clut = 0;
            x1 = w + x0;
            p->x1 = x1;
            p->y1 = y.v[i];
            u1 = u + w;
            p->u1 = u1;
            p->v1 = t->v;
            p->tpage = 0x9E;
            p->x2 = x.v[i];
            y2 = h + y0;
            p->y2 = y2;
            p->u2 = t->u;
            v2 = v + h;
            p->v2 = v2;
            p->x3 = x1;
            p->y3 = y2;
            p->u3 = u1;
            p->v3 = v2;
            ((u8 *)p)[3] = 0;
            p->f24 = &ovl05_D_8017e55c;
            p->pad1A = 0;
            D_800df6b0.f204 = prim_draw_poly_ft4_quad(D_800df6b0.f204, p, 0);
            ovl05_D_8017e5d8++;
        }
    } while (i != 0);
}

void optui_load_subpage_gfx(void) {
    extern u8 ovl05_D_8017e5c9;

    u16 sp10[2] = { 0x14CA, 0x14C9 };
    s32 ret;

    ret = rom_archive_load_entry(sp10[ovl05_D_8017e5bc], D_8010b6e8, 0x80000000, &ovl05_D_8017de0c);
    gfx_set_active_bg_image(D_8010b6e8);
    if (ovl05_D_8017e5bc == 0) {
        ret = prim_load_rom_tex(ovl05_D_8017e5b0, &ovl05_D_8017e594, 0x14CB, 1);
    }
    if (ret == -1) {
        ovl05_D_8017e5be |= 1;
    }
    ovl05_D_8017e5c9 = 0;
}

void optui_format_volume_digits(s32 arg0, u32 arg1, s32 arg2) {
    extern S_de20 ovl05_D_8017de20[];
    extern S_df58 ovl05_D_8017df58[];

    u32 tens;

    if (arg1 != 0) {
        if (arg1 >= 100) {
            ovl05_D_8017e5dc[arg0] = 23;
            ovl05_D_8017e5dc[arg0 + 1] = 23;
            ovl05_D_8017e5dc[arg0 + 2] = 24;
        } else {
            tens = arg1 / 10;
            if (tens != 0) {
                ovl05_D_8017e5dc[arg0 + 1] = tens + 23;
            } else {
                ovl05_D_8017e5dc[arg0 + 1] = 55;
            }
            ovl05_D_8017e5dc[arg0] = arg1 % 10 + 23;
            ovl05_D_8017e5dc[arg0 + 2] = 55;
        }
        if (arg0 != 0) {
            ovl05_D_8017df58[ovl05_D_8017de20[arg2].f0 + 6].f0 = 0;
        } else {
            ovl05_D_8017df58[ovl05_D_8017de20[arg2].f0 + 5].f0 = 0;
        }
    } else {
        ovl05_D_8017e5dc[arg0] = 0xFF;
        ovl05_D_8017e5dc[arg0 + 1] = 0xFF;
        ovl05_D_8017e5dc[arg0 + 2] = 0xFF;
        if (arg0 != 0) {
            ovl05_D_8017df58[ovl05_D_8017de20[arg2].f0 + 6].f0 = 1;
        } else {
            ovl05_D_8017df58[ovl05_D_8017de20[arg2].f0 + 5].f0 = 1;
        }
    }
}
