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

extern s32 func_800408c0(s32);
extern s32 func_80040968(s32);

void func_80041320(s32 arg0, s16 *m) {
    s32 c = func_800408c0(arg0);
    s32 s = func_80040968(arg0);
    s32 a;

    a = m[3];
    m[3] = (a * c - m[6] * s) >> 12;
    m[6] = (a * s + m[6] * c) >> 12;

    a = m[4];
    m[4] = (a * c - m[7] * s) >> 12;
    m[7] = (a * s + m[7] * c) >> 12;

    a = m[5];
    m[5] = (a * c - m[8] * s) >> 12;
    m[8] = (a * s + m[8] * c) >> 12;
}
