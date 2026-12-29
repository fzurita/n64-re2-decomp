#include "common.h"

typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 pad5[0x3];
    u8 f08;
} SubWork;

typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
    u8 pad19A60[0x28];
    u8 f19A88;
    u8 pad19A89[0x247];
    SubWork *f19CD0;
    u8 pad19CD4[0x68];
    SubWork *f19D3C;
    u8 pad19D40[0x7C22];
    u8 f21962;
} GState;

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
} Ovl10Work;

extern void func_8004cd88(s32);
extern void ovl10_8017b4f8(void);
extern GState D_800c76b0;
extern Ovl10Work ovl10_D_8017e700;
extern u8 ovl10_D_8017e758;

void ovl10_8017b410(void) {
    ovl10_D_8017e700.f02 = 0;
    ovl10_D_8017e700.f04 = 0;
    ovl10_D_8017e758 = D_800c76b0.f19CD0->f08;
    if (D_800c76b0.f19A5C & 0x10000000) {
        if (D_800c76b0.f19D3C->f04 == 3) {
            if (D_800c76b0.f19D3C->f08 & 4) {
                ovl10_D_8017e758 = 0xF;
            } else {
                ovl10_D_8017e758 = 0xE;
            }
        }
    } else {
        ovl10_D_8017e758 = D_800c76b0.f19A88;
    }
    if ((((D_800c76b0.f21962 & 0xC) >> 3) == 0) || (ovl10_D_8017e758 == 0xF)) {
        D_800c76b0.f19A3C &= ~0x100;
    }
    while (1) {
        ovl10_8017b4f8();
        func_8004cd88(1);
    }
}
