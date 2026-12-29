/* @rodata_f64 0x40dfffc000000000=ovl03_D_80160450 0x402c000000000000=ovl03_D_80160458 0x3ff0000000000000=ovl03_D_80160460 0x3fe0000000000000=ovl03_D_80160468 */
#include "common.h"

typedef struct {
    u8 pad0[0x18258];
    u32 f18258;
    u8 pad1825C[2];
    u16 f1825E;
    u8 pad18260[8];
    u32 f18268;
    u8 pad1826C[0x96F6];
    u8 f21962;
} GameState;

typedef struct {
    u8 pad0[2];
    u8 f02;
    u8 f03;
    u8 pad04[1];
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 pad0C[1];
    u8 f0D;
} Ovl03State;

extern u32 func_80007000(void);
extern void func_80077adc(s32, s32);
extern void ovl03_8015e384(s32, s32, s32, s32);
extern void ovl03_8015ec40(u8);

extern GameState D_800c76b0;
extern u32 D_800f9e30;
extern Ovl03State ovl03_D_80160c1c;
extern s32 ovl03_D_801614f0;
extern s32 ovl03_D_8016150c;

void ovl03_8015c60c(void) {
    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_8016150c = 0;
        ovl03_D_80160c1c.f0A = 0x80;
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f0B = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_801614f0 = 0;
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
            if ((D_800c76b0.f1825E & 0x8000) && ovl03_D_8016150c != 0) {
                ovl03_D_8016150c--;
                func_80077adc(0x04040000, 0);
            }
            if (D_800c76b0.f1825E & 0x2000) {
                if (ovl03_D_8016150c == 0) {
                    ovl03_D_8016150c = 1;
                    func_80077adc(0x04040000, 0);
                }
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if (ovl03_D_80160c1c.f07 == 0 || ovl03_D_80160c1c.f07 >= 0x31) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        if (D_800c76b0.f18268 & 0x2000) {
            func_80077adc(0x04050000, 0);
            ovl03_D_80160c1c.f03 = 3;
        }
        if ((D_800c76b0.f18268 & 0x1000) || (D_800c76b0.f18258 & 0x800)) {
            if (ovl03_D_80160c1c.f06 == 1) {
                func_80077adc(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                ovl03_D_80160c1c.f0D = 0;
            } else {
                ovl03_D_80160c1c.f05 = 1;
                ovl03_D_80160c1c.f02 = 4;
                D_800c76b0.f21962 &= 0xF;
                if (ovl03_D_8016150c & 1) {
                    f32 v, av, frac;
                    s32 rnd = func_80007000() * 0x41C64E6D + 0x3039;
                    s32 n;
                    D_800f9e30 = rnd;
                    v = (f32)(((f64)(((rnd >> 16) & 0x7FFF) % 32767) / 32767.0) * 14.0 + 1.0);
                    av = v;
                    if (v < 0.0f) {
                        av = -v;
                    }
                    frac = av;
                    frac = frac - (f32)(s32)frac;
                    if (frac > 0.5) {
                        if (v > 0.0) {
                            v = (f32)(v + (1.0 - frac));
                        } else {
                            v = v - frac;
                        }
                    } else if (v >= 0.0) {
                        v = v - frac;
                    } else {
                        v = (f32)(v - (1.0 - frac));
                    }
                    n = (s32)v;
                    D_800c76b0.f21962 |= n << 4;
                }
                func_80077adc(0x04060000, 0);
            }
        }
        break;
    case 3:
        ovl03_D_801614f0 = 1;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80160c1c.f0A += 0x10;
        ovl03_D_80160c1c.f0B -= 0x10;
        ovl03_D_80160c1c.f09--;
        if (ovl03_D_80160c1c.f09 == 0) {
            ovl03_D_80160c1c.f0A = 0x80;
            ovl03_D_80160c1c.f0B = 0;
            ovl03_D_80160c1c.f06 = 1;
            ovl03_D_80160c1c.f02 = 0;
            ovl03_D_80160c1c.f03 = 0;
        }
        break;
    }
    ovl03_8015ec40(ovl03_D_80160c1c.f06);
    ovl03_8015e384(1, 1, 0x1B, ovl03_D_801614f0);
}
