typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s32 f00;
    s32 f04;
    u8 pad08[0x18000 - 8];
    struct {
        u8 pad0[0x258];
        u32 f258;
        u8 pad25C[2];
        u16 f25E;
        u8 pad260[8];
        u32 f268;
        u8 pad26C[0x19A3C - 0x1826C];
        u32 f1A3C;
        u8 pad1A40[0x20000 - 0x19A40];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 f1962;
    } s20000;
} GameState;

typedef struct {
    u8 pad00[2];
    s8 f02;
    u8 f03;
    u8 pad04;
    s8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 pad0C;
    u8 f0D;
} Ovl03State;

extern void func_80077adc(s32, s32);
extern void ovl03_8015e384(s32, s32, s32, s32);
extern void ovl03_8015f298(s32);
extern GameState D_800c76b0;
extern s32 ovl03_D_80160870[];
extern s32 ovl03_D_8016087c[];
extern Ovl03State ovl03_D_80160c1c;
extern s32 ovl03_D_80161500;

void ovl03_8015ce7c(void) {
    switch (ovl03_D_80160c1c.f03) {
    case 0:
        ovl03_D_80160c1c.f0A = 0x80;
        ovl03_D_80160c1c.f08 = 2;
        ovl03_D_80160c1c.f09 = 0;
        ovl03_D_80160c1c.f0B = 0;
        ovl03_D_80160c1c.f07 = 0;
        ovl03_D_80161500 = 0;
        ovl03_D_80160c1c.f03 = 1;
        D_800c76b0.s20000.f1962 &= 0xFC;
        /* fallthrough */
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
        if (D_800c76b0.s18000.f25E & 0x4000) {
            if (ovl03_D_80160c1c.f06 == 0) {
                ovl03_D_80160c1c.f06++;
                func_80077adc(0x04040000, 0);
            }
        }
        if (D_800c76b0.s18000.f25E & 0x1000) {
            if (ovl03_D_80160c1c.f06 != 0) {
                ovl03_D_80160c1c.f06--;
                func_80077adc(0x04040000, 0);
            }
        }
        if (ovl03_D_80160c1c.f06 == 0) {
            if (D_800c76b0.s18000.f25E & 0x8000) {
                s32 v = D_800c76b0.s20000.f1962 & 3;
                if (v != 0) {
                    D_800c76b0.s20000.f1962 = (D_800c76b0.s20000.f1962 & 0xFC) | (v - 1);
                    func_80077adc(0x04040000, 0);
                }
            }
            if (D_800c76b0.s18000.f25E & 0x2000) {
                u32 v = D_800c76b0.s20000.f1962 & 3;
                if (v < 2U) {
                    D_800c76b0.s20000.f1962 = (D_800c76b0.s20000.f1962 & 0xFC) | (v + 1);
                    func_80077adc(0x04040000, 0);
                }
            }
        }
        ovl03_D_80160c1c.f07 += ovl03_D_80160c1c.f08;
        if (ovl03_D_80160c1c.f07 == 0 || ovl03_D_80160c1c.f07 > 0x30) {
            ovl03_D_80160c1c.f08 *= -1;
        }
        if (D_800c76b0.s18000.f268 & 0x2000) {
            func_80077adc(0x04050000, 0);
            ovl03_D_80160c1c.f03 = 3;
        }
        if ((D_800c76b0.s18000.f268 & 0x1000) || (D_800c76b0.s18000.f258 & 0x800)) {
            if (ovl03_D_80160c1c.f06 == 1) {
                func_80077adc(0x04050000, 0);
                ovl03_D_80160c1c.f03 = 3;
                ovl03_D_80160c1c.f0D = 0;
            } else {
                D_800c76b0.s18000.f1A3C |= 0x20000;
                if (ovl03_D_80160c1c.f0D == 1) {
                    D_800c76b0.s18000.f1A3C |= 0x20;
                }
                ovl03_D_80160c1c.f05 = 1;
                ovl03_D_80160c1c.f02 = 6;
                D_800c76b0.f00 = ovl03_D_80160870[D_800c76b0.s20000.f1962 & 3];
                D_800c76b0.f04 = ovl03_D_8016087c[D_800c76b0.s20000.f1962 & 3];
            }
        }
        break;
    case 3:
        ovl03_D_80161500 = 1;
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
    ovl03_8015f298(ovl03_D_80160c1c.f06);
    ovl03_8015e384(1, 1, 0x1B, ovl03_D_80161500);
}
