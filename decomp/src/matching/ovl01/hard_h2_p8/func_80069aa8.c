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
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0xF8];
    s32 f128;
    u8 pad12C[0x12];
    s16 f13E;
} Arg069aa8;

typedef struct {
    s16 f00;
    s16 f02;
    u16 f04;
    u16 f06;
} Arg269aa8;

extern s32 func_80040bb4(s32);
extern s32 func_8006b264(Arg269aa8 *, s32);

s32 func_80069aa8(Arg069aa8 *arg0, s32 arg1, Arg269aa8 *arg2) {
    s32 r;
    s32 d;
    s32 dx;
    s32 dy;
    s32 dist;
    s32 adiff;

    if (((u32)arg0 << 1) & 1U) {
        arg0->f2C = arg1;
    }
    r = arg2->f06 >> 1;
    d = (arg2->f02 + r) - arg0->f128;
    if (d < 0) {
        d = -d;
    }
    if (r / 2 < d) {
        arg0->f2C += ((d * 2 - r) * 160) / r;
    }
    dx = (arg0->f128 + arg0->f13E) - (arg2->f02 + r);
    dy = arg0->f2C - (func_8006b264(arg2, arg0->f13E) - r);
    dist = func_80040bb4(dx * dx + dy * dy);
    r -= dist;
    adiff = r;
    if (r < 0) {
        adiff = -r;
    }
    if (adiff >= 11) {
        dist++;
        arg1 = dx * r;
        arg0->f128 += arg1 / dist;
        arg1 = dy * r;
        arg0->f2C += arg1 / dist;
    }
    return 1;
}
