#include "common.h"

typedef struct {
    u8 pad0[0x8];
    u8 f08;
    u8 pad9[0x1A1];
    u16 f1AA;
} SubWork;

typedef struct {
    u8 pad0[0x19A3C];
    s32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
    s32 f19A60;
    u8 pad19A64[0x26C];
    SubWork *f19CD0;
} GState;

typedef struct {
    /* 0x00 */ s16 f00;
    /* 0x02 */ u16 f02;
    /* 0x04 */ s16 f04;
    /* 0x06 */ s16 f06;
    /* 0x08 */ u8 pad08[0x2C];
    /* 0x34 */ s8 f34;
    /* 0x35 */ s8 f35;
    /* 0x36 */ s16 f36;
    /* 0x38 */ u16 f38;
} Ovl10Work;

extern GState D_800c76b0;
extern s32 D_80115440;
extern void *D_8011a718;
extern u16 ovl10_D_8017e510[];
extern u8 ovl10_D_8017e6d4[];
extern Ovl10Work ovl10_D_8017e700;

extern void func_80004a6c(s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);

void ovl10_8017b530(void) {
    s8 idx = 0xE;

    ovl10_D_8017e700.f06 = 0x400;
    ovl10_D_8017e700.f00 = 0;
    ovl10_D_8017e700.f04 = 0;
    ovl10_D_8017e700.f34 = 0;
    ovl10_D_8017e700.f36 = 0;
    ovl10_D_8017e700.f35 = 0;
    if (D_800c76b0.f19A3C & 0x100) {
        u8 c = D_800c76b0.f19CD0->f08;
        if (c == 0x34 && !(D_800c76b0.f19CD0->f1AA & 1)) {
            idx = 0xF;
        } else if (c < 0x20) {
            idx = 1;
        } else {
            if (c == 0x39) {
                c = 0x2E;
            }
            while (ovl10_D_8017e6d4[idx] != c && idx > 0) {
                idx--;
            }
        }
        ovl10_D_8017e700.f38 = ovl10_D_8017e510[idx];
    }
    D_800c76b0.f19A60 |= 0x02000000;
    D_800c76b0.f19A5C |= 0x140;
    if (D_800c76b0.f19A3C & 4) {
        D_8011a718 = &D_80115440;
        func_80004a6c(1, 0);
        D_800c76b0.f19A5C |= 0x20;
        func_80052bd0(5, 5);
        func_80052bd0(5, 0xF);
        func_80052bd0(0xA, 0x19);
        func_80052d10(0x28, 0xC8, 0xFA, 5);
    } else {
        D_800c76b0.f19A5C &= ~0x08000000;
    }
    ovl10_D_8017e700.f02 += 2;
}
