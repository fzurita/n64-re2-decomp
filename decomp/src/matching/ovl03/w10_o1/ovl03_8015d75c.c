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
    u8 pad[0x19A3C];
    u32 f19A3C;
} S_800c76b0;

typedef struct {
    u8 f0;
    s8 f1;
    s8 f2;
    s8 f3;
    s8 f4;
    s8 f5;
    s8 f6;
    s8 f7;
    s8 f8;
    s8 f9;
    s8 fA;
    s8 fB;
    s8 fC;
    s8 fD;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s32 f18;
} S_80160c1c;

extern void func_80026910(s32);
extern void func_80026980(s32);
extern void func_800274e4(s32, s32);
extern void func_800274f8(s32, s32, s32, s32);
extern void func_800275c0(s32, s32, s32, s32);
extern void func_80027650(s32);
extern void func_800479c8(s32, void *, s32, s32);
extern void func_8007608c(s32, s32);
extern void ovl03_8015e1d0(void);
extern S_800c76b0 D_800c76b0;
extern u8 D_800e9182;
extern u8 D_800e923f;
extern S_80160c1c ovl03_D_80160c1c;
extern s32 ovl03_D_80161480;
extern s32 ovl03_D_80161510;

void ovl03_8015d75c(void) {
    D_800e9182 = 0;
    if (D_800c76b0.f19A3C & 1) {
        func_8007608c(19, 0);
        func_800479c8(ovl03_D_80161510, &ovl03_D_80161480, 0x14CD, 1);
    } else {
        func_8007608c(18, 0);
        func_800479c8(ovl03_D_80161510, &ovl03_D_80161480, 0x14CE, 1);
    }
    D_800e923f = 1;
    func_800274f8(0x203, 0, 7, 0);
    func_800275c0(3, 0x7C00, 0, 0);
    func_80026980(0);
    if (D_800c76b0.f19A3C & 1) {
        func_80026910(0x14BC);
    } else {
        func_80026910(0x14BB);
    }
    ovl03_8015e1d0();
    ovl03_D_80160c1c.f8 = 2;
    ovl03_D_80160c1c.f6 = 0;
    ovl03_D_80160c1c.f12 = 0;
    ovl03_D_80160c1c.f10 = 0;
    ovl03_D_80160c1c.f7 = 0;
    ovl03_D_80160c1c.f1 = 0;
    ovl03_D_80160c1c.f2 = 0;
    ovl03_D_80160c1c.f3 = 0;
    ovl03_D_80160c1c.fA = 0;
    ovl03_D_80160c1c.fB = 0;
    ovl03_D_80160c1c.f16 = 0xF0;
    ovl03_D_80160c1c.f14 = 0;
    ovl03_D_80160c1c.f18 = -1;
    ovl03_D_80160c1c.f0++;
    func_800274e4(0, 0);
    func_80027650(0);
}
