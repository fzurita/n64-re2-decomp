#include "common.h"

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
} Entry8;

extern void func_80077adc(s32, s32);
extern GState D_800c76b0;
extern Entry2 ovl05_D_8017de20[];
extern Entry8 ovl05_D_8017df58[];
extern u8 ovl05_D_8017e5bf;
extern u8 ovl05_D_8017e5c4[];
extern s8 ovl05_D_8017e5c9;
extern s8 ovl05_D_8017e5ca;
extern u8 ovl05_D_8017e5cc;
extern s8 ovl05_D_8017e5cd;
extern s32 ovl05_D_8017e5d0;

void ovl05_8017d07c(void) {
    if (D_800c76b0.f18268 & 0x2000) {
        ovl05_D_8017e5c9 = 2;
        ovl05_D_8017e5ca = 0;
        ovl05_D_8017e5d0 = 0x2C808080;
        ovl05_D_8017e5cd = 0;
        ovl05_D_8017e5bf |= 8;
        func_80077adc(0x04050000, 0);
        return;
    }
    if (D_800c76b0.f18268 & 0x1000) {
        func_80077adc(0x04060000, 0);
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
                    func_80077adc(0x04040000, 0);
                }
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 0;
            }
        }
        if (D_800c76b0.f1825C & 0x4000) {
            ovl05_D_8017e5ca = 0;
            ovl05_D_8017e5d0 = 0x2C808080;
            ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 = 5;
            if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 2) {
                func_80077adc(0x04040000, 0);
            }
            ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 2;
        }
        if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 2) {
            if (D_800c76b0.f1825C & 0x8000) {
                ovl05_D_8017e5ca = 0;
                ovl05_D_8017e5d0 = 0x2C808080;
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 = 5;
                if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 1) {
                    func_80077adc(0x04040000, 0);
                }
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 1;
            }
            if (D_800c76b0.f1825C & 0x2000) {
                ovl05_D_8017e5ca = 0;
                ovl05_D_8017e5d0 = 0x2C808080;
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 = 5;
                if (ovl05_D_8017e5c4[ovl05_D_8017e5cc] != 0) {
                    func_80077adc(0x04040000, 0);
                }
                ovl05_D_8017e5c4[ovl05_D_8017e5cc] = 0;
            }
        }
    }
}
