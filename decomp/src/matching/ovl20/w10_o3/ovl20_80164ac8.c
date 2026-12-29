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
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1EC];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[1];
    u8 f2B9;
} Work;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x23B];
    u8 f19CEF;
} GlobalC76B0;

extern s16 func_80032e74(void *, s32, s32, s32);
extern GlobalC76B0 D_800c76b0;

void ovl20_80164ac8(Work *arg0) {
    s32 pad[14];
    u32 dist = arg0->f28C;
    s16 r1;
    s16 r2;

    r1 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 1524);
    r2 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 824);
    if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 1024) != 0) {
        arg0->f2B6 += 2;
    }
    if (r1 != 0 && dist < 5000 && arg0->f2B6 >= 91) {
        arg0->f4 = 0x01020000;
    }
    if (r2 == 0 && dist < 3500 && D_800c76b0.f19CEF == 0 && arg0->f2B9 == 0 && arg0->f1F4 < 30) {
        arg0->f4 = 0x01030000;
    }
    if (dist > 3500) {
        arg0->f4 = 0x01010000;
    }
}
