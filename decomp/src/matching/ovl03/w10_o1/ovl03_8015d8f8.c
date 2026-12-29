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
    u8 pad[0x1825E];
    u16 f1825E;
} S_800c76b0;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[7];
    u8 fA;
    u8 fB;
    u8 padC[4];
    s16 f10;
    s16 f12;
} S_80160c1c;

extern void func_800275c0(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_80077adc(s32, s32);
extern void ovl03_8015f9e4(s32, s32, s32);
extern S_800c76b0 D_800c76b0;
extern S_80160c1c ovl03_D_80160c1c;

void ovl03_8015d8f8(void) {
    func_800275c0(3, 0x7C00, 0, 0);
    switch (ovl03_D_80160c1c.f2) {
    case 0:
        ovl03_D_80160c1c.fA += 2;
        ovl03_8015f9e4(0, ovl03_D_80160c1c.fA, 0);
        if ((s8)ovl03_D_80160c1c.fA < 0) {
            ovl03_D_80160c1c.fA = 0x80;
            ovl03_D_80160c1c.f2++;
        }
        break;
    case 1:
        ovl03_D_80160c1c.fB++;
        ovl03_8015f9e4(ovl03_D_80160c1c.fB, 0x80, 0);
        if ((s8)ovl03_D_80160c1c.fB < 0) {
            ovl03_D_80160c1c.fB = 0x80;
            ovl03_D_80160c1c.f12 = -0x100;
            ovl03_D_80160c1c.f10 = 0x5A00;
            ovl03_D_80160c1c.f2++;
        }
        break;
    case 2:
        ovl03_8015f9e4(0x80, 0x80, 0);
        ovl03_D_80160c1c.f10 += ovl03_D_80160c1c.f12;
        func_800275c0(3, ovl03_D_80160c1c.f10, 0, 0);
        if (func_8002767c(3) != 0) {
            func_80077adc(0x04060000, 0);
            ovl03_D_80160c1c.f12 = 0;
            ovl03_D_80160c1c.f10 = -1;
            ovl03_D_80160c1c.f1 = 1;
        }
        break;
    }
    if (D_800c76b0.f1825E & 0x9FF) {
        func_80077adc(0x04060000, 0);
        ovl03_D_80160c1c.f12 = -0x1000;
        ovl03_D_80160c1c.f1++;
        if (ovl03_D_80160c1c.f10 == 0) {
            ovl03_D_80160c1c.f10 = 0x5A00;
        }
    }
}
