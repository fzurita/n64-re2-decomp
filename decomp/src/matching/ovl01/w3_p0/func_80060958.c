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

extern s32 func_80040a14(s32);

s32 func_80060958(s32 arg0, s32 arg1) {
    s32 ret;
    s32 ang;

    ret = 0x400;
    if (arg1 > 0) {
        ret = 0xC00;
    }
    if (arg0 != 0) {
        ang = func_80040a14((arg1 << 0xC) / arg0);
        if (arg0 < 0) {
            return (0x800 - ang) & 0xFFF;
        }
        return (0x1000 - ang) & 0xFFF;
    }
    if ((((u32)arg1) << 1) & 1U) {
        s32 d0 = arg1 ^ 3;
        ret += d0;
    }
    return ret;
}
