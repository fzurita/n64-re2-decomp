#include "common.h"

typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
} GState;

typedef struct {
    u8 pad0[0x2];
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    s8 f09;
    u8 padA[0x2];
    s8 f0C;
} Ovl03Work;

extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077adc(s32, s32);
extern void ovl03_8015e384(s32, s32, s32, s32);
extern GState D_800c76b0;
extern Ovl03Work ovl03_D_80160c1c;

void ovl03_8015bc3c(void) {
    D_800c76b0.f19A3C &= ~0x20;
    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f03 = 1;
    case 1:
        if (D_800c76b0.f19A3C < 0) {
            if ((D_800c76b0.f1825C & 0x4000) && ovl03_D_80160c1c.f06 < 2) {
                ovl03_D_80160c1c.f06++;
                func_80077adc(0x04040000, 0);
            }
            if ((D_800c76b0.f1825C & 0x1000) && ovl03_D_80160c1c.f06 != 0) {
                ovl03_D_80160c1c.f06--;
                func_80077adc(0x04040000, 0);
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if (ovl03_D_80160c1c.f07 == 0 || ovl03_D_80160c1c.f07 > 0x30) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        ovl03_8015e384(ovl03_D_80160c1c.f06, 0, 0, 0);
        if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
            switch (ovl03_D_80160c1c.f06) {
            case 0:
                ovl03_D_80160c1c.f05 = 0;
                ovl03_D_80160c1c.f02 = 6;
                ovl03_D_80160c1c.f03 = 0;
                func_80052bd0(7, 0);
                func_80052c6c(9, 0xFF, 0);
                func_80052d10(4, 0xFF, 0x3C, 0xA);
                break;
            case 1:
                func_80077adc(0x04060000, 0);
                ovl03_D_80160c1c.f06 = 0;
                ovl03_D_80160c1c.f02 = 1;
                ovl03_D_80160c1c.f03 = 0;
                ovl03_D_80160c1c.f0C = 0;
                break;
            case 2:
                ovl03_D_80160c1c.f05 = 2;
                ovl03_D_80160c1c.f02 = 6;
                ovl03_D_80160c1c.f03 = 0;
                break;
            }
        }
        break;
    }
}
