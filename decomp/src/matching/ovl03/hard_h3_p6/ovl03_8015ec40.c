#include "common.h"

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
} Ovl03Dat;

typedef struct {
    u8 pad00[0x204];
    s32 f204;
    u8 pad208[0x330];
    u8 f538;
} S_df6b0;

extern s32 func_80043988(s32, void *, s32, s32);
extern S_df6b0 D_800df6b0;
extern u16 ovl03_D_80160c00[];
extern Ovl03Dat ovl03_D_80160c1c;
extern s32 ovl03_D_8016150c;

void ovl03_8015ec40(s32 arg0) {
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
        S_df6b0 *df = &D_800df6b0;
    loop3:
        for (j = 0; j < 1; j++) {
            df->f204 = func_80043988(df->f204, &ovl03_D_80160c1c.spr[ovl03_D_80160c00[i] + j], 0, 0);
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
