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
    u8 pad0[0xE];
    s8 fE;
    u8 padF[0xBC];
    s8 fCB;
} S_800e9174;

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
    u8 pad9[3];
    s8 fC;
    s8 fD;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s32 f18;
} S_80160c1c;

extern void func_80026980(s32);
extern void func_800274e4(s32, s32);
extern void func_800274f8(s32, s32, s32, s32);
extern void func_800275c0(s32, s32, s32, s32);
extern void func_800479c8(void *, void *, s32, s32);
extern void ovl03_8015b26c(void);
extern void ovl03_8015e1d0(void);
extern S_800c76b0 D_800c76b0;
extern S_800e9174 D_800e9174;
extern S_80160c1c ovl03_D_80160c1c;
extern s32 ovl03_D_801614b8;
extern s32 ovl03_D_80161520;

void ovl03_8015b310(void) {
    func_80026980(0);
    func_800479c8(&ovl03_D_80161520, &ovl03_D_801614b8, 0x14D7, 0);
    D_800e9174.fCB = 1;
    D_800e9174.fE = 0;
    ovl03_D_80160c1c.f16 = -0x2E;
    ovl03_D_80160c1c.f5 = 0;
    ovl03_D_80160c1c.f6 = 0;
    ovl03_D_80160c1c.f7 = 0;
    ovl03_D_80160c1c.f8 = 1;
    ovl03_D_80160c1c.f1 = 0;
    ovl03_D_80160c1c.f2 = 0;
    ovl03_D_80160c1c.f3 = 0;
    ovl03_D_80160c1c.f4 = 0;
    ovl03_D_80160c1c.fE = 0;
    ovl03_D_80160c1c.fC = 0;
    ovl03_D_80160c1c.fD = 0;
    ovl03_D_80160c1c.f14 = 0;
    ovl03_D_80160c1c.f18 = -1;
    if (D_800c76b0.f19A3C & 2) {
        D_800c76b0.f19A3C &= ~2;
        ovl03_8015b26c();
        func_800274f8(0x100, 0, 7, 1);
        func_800275c0(0, 0x7F80, 0, 0);
        ovl03_D_80160c1c.f16 = 0xF0;
        ovl03_D_80160c1c.f1 = 5;
    } else {
        func_800274e4(0, 0);
        ovl03_8015b26c();
        func_800274f8(0x200, 0, 7, 1);
        func_800275c0(0, 0x7C00, 0, 0);
        ovl03_D_80160c1c.f12 = -0x400;
        ovl03_D_80160c1c.f10 = 0x7C00;
        ovl03_D_80160c1c.f1 = 1;
    }
    ovl03_8015e1d0();
    ovl03_D_80160c1c.f0++;
}
