#include "common.h"

typedef struct {
    u8 pad0[0x204];
    s32 f204;
    u8 pad208[0x330];
    u8 f538;
} S_df6b0;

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

extern s32 func_80043988(s32, void *, s32, s32);
extern S_df6b0 D_800df6b0;
extern Ovl03Work ovl03_D_80160c1c;

void ovl03_8015f818(void) {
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
            D_800df6b0.f204 = func_80043988(D_800df6b0.f204, &ovl03_D_80160c1c.items[i * 2 + (39 + j)], 0, 0);
        }
    }
}
