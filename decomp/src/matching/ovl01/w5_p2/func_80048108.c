/* @rodata_f32 0x40135d8d=D_800b896c 0x41200000=D_800b8970,D_800b8978 0x3f800000=D_800b8974 0x42cccccd=D_800b897c */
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

extern s32 D_800f0300;

f32 func_80048108(f32 arg0) {
    f32 acc = 0.0f;
    f32 ln10 = 2.302585f;

    if (arg0 < 0.0f) {
        return 0.0f;
    }
    while (arg0 > 10.0f) {
        arg0 /= 10.0f;
        acc += ln10;
    }
    while (arg0 < 1.0f) {
        arg0 *= 10.0f;
        acc -= ln10;
    }
    return acc + (*(f32 *)&((&D_800f0300)[(s32)(arg0 * 102.4f)]));
}
