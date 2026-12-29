/* @rodata_f32 0x3f800000=D_800b8980,D_800b8990 0x46ac14ee=D_800b8984 0x41200000=D_800b8988,D_800b898c */
/* @rodata_f64 0x3ff0000000000000=D_800b8998 */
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

extern f32 D_800f1328[];

f32 func_800481bc(f32 arg0) {
    f32 x;
    f32 res;
    f32 e10;
    f32 frac;
    f64 dx;
    s32 idx;

    dx = (f64) arg0;
    res = 1.0f;
    e10 = 22026.465f;
    if (dx < 0.0) {
        dx = -dx;
    }
    x = (f32) dx;
    while (x > 10.0f) {
        res *= e10;
        x -= 10.0f;
    }
    idx = (s32) (x * 10.0f);
    frac = (x - ((f32) idx / 10.0f)) + 1.0f;
    res *= D_800f1328[idx] * frac;
    if (arg0 < 0.0f) {
        return (f32) (1.0 / (f64) res);
    }
    return res;
}
