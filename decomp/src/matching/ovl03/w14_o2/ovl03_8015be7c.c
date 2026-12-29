#include "common.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    u8 f0D;
} S_c1c;

typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u8 pad1[0x2];
    u16 f1825E;
    u8 pad2[0x8];
    u32 f18268;
    u8 pad3[0x19A3C - 0x1826C];
    u32 f19A3C;
} S_c76b0;

extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077adc(u32, s32);
extern void ovl03_8015e384(s32, s32, s32, s32);
extern void ovl03_8015e670(s32);

extern S_c76b0 D_800c76b0;
extern S_c1c ovl03_D_80160c1c;
extern s32 ovl03_D_801614e0;
extern s32 ovl03_D_801614e4;

void ovl03_8015be7c(void) {
    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_80160c1c.f0A = 0x80;
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f0B = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_801614e0 = 0;
        ovl03_D_80160c1c.f03 = 1;
        ovl03_D_801614e4 = ovl03_D_80160c1c.f0D;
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
        if ((D_800c76b0.f1825E & 0x4000) && ovl03_D_80160c1c.f06 == 0) {
            ovl03_D_80160c1c.f06++;
            func_80077adc(0x04040000, 0);
        }
        if ((D_800c76b0.f1825E & 0x1000) && ovl03_D_80160c1c.f06 != 0) {
            ovl03_D_80160c1c.f06--;
            func_80077adc(0x04040000, 0);
        }
        if (ovl03_D_80160c1c.f06 == 0) {
            if ((D_800c76b0.f1825E & 0x8000) && ovl03_D_80160c1c.f0D == 1) {
                ovl03_D_80160c1c.f0D = 0;
                func_80077adc(0x04040000, 0);
            }
            if ((D_800c76b0.f1825E & 0x2000) && ovl03_D_80160c1c.f0D == 0) {
                ovl03_D_80160c1c.f0D = 1;
                func_80077adc(0x04040000, 0);
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if (ovl03_D_80160c1c.f07 == 0 || ovl03_D_80160c1c.f07 >= 0x31) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        if (D_800c76b0.f18268 & 0x2000) {
            func_80077adc(0x04050000, 0);
            ovl03_D_80160c1c.f03 = 3;
            ovl03_D_80160c1c.f0D = ovl03_D_801614e4;
        }
        if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
            if (ovl03_D_80160c1c.f06 == 1) {
                func_80077adc(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                ovl03_D_80160c1c.f0D = 0;
            } else {
                if (ovl03_D_80160c1c.f0D == 1) {
                    D_800c76b0.f19A3C |= 0x20;
                }
                ovl03_D_80160c1c.f05 = 1;
                ovl03_D_80160c1c.f02 = 3;
                func_80077adc(0x04060000, 0);
                func_80052bd0(7, 0);
                func_80052c6c(9, 0xFF, 0);
                func_80052d10(4, 0xFF, 0x3C, 0xA);
            }
        }
        break;
    case 3:
        ovl03_D_801614e0 = 1;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f0A += 0x10;
        ovl03_D_80160c1c.f0B -= 0x10;
        if (--ovl03_D_80160c1c.f09 == 0) {
            ovl03_D_80160c1c.f0A = 0x80;
            ovl03_D_80160c1c.f0B = 0;
            ovl03_D_80160c1c.f06 = 1;
            ovl03_D_80160c1c.f02 = 0;
            ovl03_D_80160c1c.f03 = 0;
        }
        break;
    }

    ovl03_8015e670(ovl03_D_80160c1c.f06);
    ovl03_8015e384(1, 1, 0x1B, ovl03_D_801614e0);
}
