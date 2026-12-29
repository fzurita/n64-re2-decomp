#include "common.h"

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

extern void func_8007604c(s32);
extern void func_80077adc(s32, s32);
extern void ovl03_8015e384(s32, s32, s32, s32);
extern void ovl03_8015f550(s32);
extern GState D_800c76b0;
extern MenuState ovl03_D_80160c1c;
extern s32 ovl03_D_80161508;

void ovl03_8015d268(void) {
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
                    func_80077adc(0x04040000, 0);
                }
            }
            if (D_800c76b0.f1825E & 0x1000) {
                if (ovl03_D_80160c1c.f06 != 0) {
                    ovl03_D_80160c1c.f06--;
                    func_80077adc(0x04040000, 0);
                }
            }
            if (ovl03_D_80160c1c.f06 == 0) {
                if (D_800c76b0.f1825E & 0x8000) {
                    if (D_800c76b0.f18539 != 0) {
                        D_800c76b0.f18539 = 0;
                        func_80077adc(0x04040000, 0);
                    }
                }
                if (D_800c76b0.f1825E & 0x2000) {
                    if (D_800c76b0.f18539 == 0) {
                        D_800c76b0.f18539 = 1;
                        func_80077adc(0x04040000, 0);
                    }
                }
            }
            ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
            if ((u8)(ovl03_D_80160c1c.f07 - 1) >= 48) {
                ovl03_D_80160c1c.f08 *= -1;
            }
            if (D_800c76b0.f18268 & 0x2000) {
                func_80077adc(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                D_800c76b0.f18539 = ovl03_D_80160c1c.f04;
            }
            if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
                func_8007604c(D_800c76b0.f18539);
                if (ovl03_D_80160c1c.f06 == 0) {
                    func_80077adc(0x04060000, 0);
                } else {
                    func_80077adc(0x04050000, 0);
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
    ovl03_8015f550(ovl03_D_80160c1c.f06);
    ovl03_8015e384(2, 2, 0x2F, ovl03_D_80161508);
}
