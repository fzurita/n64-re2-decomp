#include "common.h"

typedef struct {
    s32 f00;
    u8 pad04[6];
    s16 f0A;
    u8 pad0C[0xA];
    s16 f16;
    u8 pad18[0x18];
    s32 *f30;
} Elem34;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec;

typedef struct {
    u8 pad00[2];
    s16 f02;
    s8 f04;
    s8 f05;
    u8 pad06[2];
    Elem34 elems[2][256];
    SVec sv[17][17];
    s16 dist[17][17];
    u8 pad7352[0x10F54 - 0x7352];
    s16 f10F54;
    s16 f10F56;
} Ovl10Buf;

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} GState;

extern s32 func_800408c0(s32);
extern s32 func_80040bb4(s32);
extern void func_80047914(Elem34 *, u16, u16, u16, u16, u16, u16, u16, u16);
extern GState D_800c76b0;
extern Ovl10Buf *ovl10_D_8017e8e0;
extern s32 ovl10_D_8017e8e4;

void ovl10_8017c9ec(void) {
    s16 j, i, k;
    u16 u, v;
    u16 w, h;
    Elem34 *p;
    s16 dx, dy;

    for (i = 0; i < 2; i++) {
        v = 0;
        p = ovl10_D_8017e8e0->elems[i];
        for (j = 0; j < 17; j++) {
            u = 0;
            k = 0;
            while (k < 17) {
                if (i != 0) {
                    s16 z;
                    ovl10_D_8017e8e0->sv[k][j].x = k * 30;
                    ovl10_D_8017e8e0->sv[k][j].z = j * 11;
                    ovl10_D_8017e8e0->sv[k][j].z += func_800408c0(k << 12) >> 9;
                    z = ovl10_D_8017e8e0->sv[k][j].z;
                    dx = 240 - k * 30;
                    dy = 88 - z;
                    ovl10_D_8017e8e0->sv[k][j].y = 530;
                    ovl10_D_8017e8e0->dist[k][j] = func_80040bb4(dx * dx + dy * dy);
                }
                if (j != 16 && k != 16) {
                    p->f16 = 0xB5;
                    p->f0A = 0;
                    p->f30 = &ovl10_D_8017e8e4;
                    p->f00 = 0x20202002;
                    if (k == 15) {
                        w = 15;
                    } else {
                        w = 16;
                    }
                    if (j == 15) {
                        h = 3;
                    } else {
                        h = 4;
                    }
                    func_80047914(p, u, v, (u16)(w + u), v, u, (u16)(h + v), (u16)(w + u), (u16)(h + v));
                    p++;
                    u += 16;
                }
                k++;
            }
            v += 4;
        }
    }
    ovl10_D_8017e8e0->f02 = 0;
    ovl10_D_8017e8e0->f10F56 = 0;
    ovl10_D_8017e8e0->f04 = 0xF;
    ovl10_D_8017e8e0->f05 = 1;
    ovl10_D_8017e8e0->f10F54 = (D_800c76b0.f19A3C & 0x100) ? 0x34 : 0x16;
}
