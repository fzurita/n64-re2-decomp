#include "common.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[0x4];
    u8 f06;
    u8 f07;
    u8 f08;
    u8 pad09;
    u8 f0A;
    u8 f0B;
    u8 pad0C[0x4];
    s16 f10;
    s16 f12;
} S_c1c;

typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u8 pad1[0x2];
    u16 f1825E;
    u8 pad2[0x8];
    u32 f18268;
    u8 pad3[0x19A3C - 0x1826C];
    union { u32 w; struct { u32 hi:28; u32 b3:1; u32 b21:2; u32 b0:1; } b; } f19A3C;
    u8 pad4[0x21962 - 0x19A40];
    u8 f21962;
} S_c76b0;

extern void func_800274f8(s32, s32, s32, s32);
extern void func_800275c0(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_8004cd88(s32);
extern void func_8007608c(s32, s32);
extern void func_80077adc(u32, s32);
extern void ovl03_8015b26c(void);
extern void ovl03_8015f818(void);
extern void ovl03_8015f9e4(s32, s32, s32);

extern S_c76b0 D_800c76b0;
extern S_c1c ovl03_D_80160c1c;

void ovl03_8015dab0(void) {
    ovl03_D_80160c1c.f10 += ovl03_D_80160c1c.f12;
    func_800275c0(3, ovl03_D_80160c1c.f10, 0, 0);
    if (func_8002767c(3)) {
        ovl03_D_80160c1c.f12 = 0;
        ovl03_D_80160c1c.f10 = -1;
    }

    if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
        if (func_8002767c(3)) {
            if (ovl03_D_80160c1c.f06 == 0) {
                ovl03_D_80160c1c.f00 = 2;
                ovl03_D_80160c1c.f01 = 3;
                D_800c76b0.f19A3C.w |= 0x20000;
                func_80077adc(0x04000000, 0);
                func_800274f8(0x100, -0x800, 7, 1);
                while (!func_8002767c(0)) {
                    ovl03_8015f9e4(0x80, 0x80, 1);
                    ovl03_8015f818();
                    func_8004cd88(1);
                }
                func_800274f8(0x200, 0x80, 7, 1);
            } else {
                ovl03_D_80160c1c.f00 = 1;
                D_800c76b0.f21962 = 0;
                func_80077adc(0x04050000, 0);
                D_800c76b0.f19A3C.b.b3 = 0;
                D_800c76b0.f19A3C.b.b0 = 0;
                func_800274f8(0x200, 0x1800, 7, 1);
            }
            func_800275c0(0, 0x200, 0x1085, 0);
            while (!func_8002767c(0)) {
                ovl03_8015f9e4(0x80, 0x80, 1);
                ovl03_8015f818();
                func_8004cd88(1);
            }
            func_800274f8(0x200, 0, 7, 1);
            func_800275c0(0, 0x7FFF, 0xFFFF, 0);
            func_8004cd88(1);
            if (ovl03_D_80160c1c.f06 != 0) {
                func_8007608c(0x11, 0);
            }
            ovl03_8015b26c();
            return;
        }
        ovl03_D_80160c1c.f12 = -0x1000;
    }

    ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
    if (ovl03_D_80160c1c.f07 == 0 || ovl03_D_80160c1c.f07 >= 0x31) {
        ovl03_D_80160c1c.f08 *= -1;
    }

    if ((D_800c76b0.f1825E & 0x1000) && ovl03_D_80160c1c.f06 == 1) {
        func_80077adc(0x04040000, 0);
        ovl03_D_80160c1c.f06 = 0;
    }
    if ((D_800c76b0.f1825E & 0x4000) && ovl03_D_80160c1c.f06 == 0) {
        func_80077adc(0x04040000, 0);
        ovl03_D_80160c1c.f06 = 1;
    }

    ovl03_D_80160c1c.f0A += 0x10;
    if ((s8)ovl03_D_80160c1c.f0A < 0) {
        ovl03_D_80160c1c.f0A = 0x80;
    }
    ovl03_D_80160c1c.f0B += 0x10;
    if ((s8)ovl03_D_80160c1c.f0B < 0) {
        ovl03_D_80160c1c.f0B = 0x80;
    }

    ovl03_8015f9e4(ovl03_D_80160c1c.f0B, ovl03_D_80160c1c.f0A, 0);
    ovl03_8015f818();
}
