#include "common.h"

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
} GameState;

typedef struct {
    u8 pad0[0x6E];
    s16 f6E;
    u8 pad70[0x12];
    s16 f82;
    u8 pad84[0x8];
} Ovl05Item;

extern void func_80077adc(s32, s32);
extern void ovl05_8017b410(void);
extern void ovl05_8017bf9c(void);

extern GameState D_800c76b0;
extern u8 D_800e923e;
extern Ovl05Item ovl05_D_8017e300[4];
extern u8 ovl05_D_8017e5bd;
extern u8 ovl05_D_8017e5bf;
extern u8 ovl05_D_8017e5c4[];
extern u8 ovl05_D_8017e5c9;
extern u8 ovl05_D_8017e5ca;
extern u8 ovl05_D_8017e5cc;
extern u8 ovl05_D_8017e5cd;
extern u32 ovl05_D_8017e5d0;

void ovl05_8017c020(void) {
    if (D_800c76b0.f18268 & 0x2000) {
        ovl05_D_8017e5c9 = 2;
        ovl05_D_8017e5ca = 0;
        ovl05_D_8017e5d0 = 0x2C808080;
        ovl05_D_8017e5cd = 0;
        ovl05_D_8017e5bf |= 8;
        func_80077adc(0x04050000, 0);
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
        func_80077adc(0x04050000, 0);
        return;
    }
    ovl05_8017b410();
    if (D_800c76b0.f19A3C < 0) {
        if (D_800c76b0.f1825C & 0x1000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] == 4) {
                func_80077adc(0x04040000, 0);
            }
            ovl05_D_8017e5c4[ovl05_D_8017e5cc] = ovl05_D_8017e5bd;
        }
        if (D_800c76b0.f1825C & 0x4000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 4) {
                func_80077adc(0x04040000, 0);
            }
            ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 4;
        }
        if ((D_800c76b0.f1825C & 0x8000) && ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 4) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            func_80077adc(0x04040000, 0);
            if (--ovl05_D_8017e5bd == 0xFF) {
                ovl05_D_8017e5bd = 3;
            }
            ovl05_D_8017e5c4[ovl05_D_8017e5cc] = ovl05_D_8017e5bd;
        }
        if ((D_800c76b0.f1825C & 0x2000) && ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 4) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            func_80077adc(0x04040000, 0);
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
    ovl05_8017bf9c();
}
