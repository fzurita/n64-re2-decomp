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

s16 func_80035874(s16 arg0, s16 arg1) {
    s32 x = arg0;
    s32 bit = x & 0x80000000;
    s32 is_pos = (bit == 0);
    s32 ret = (is_pos << 11) + 0xC00;
    s32 y = -arg1;

    if (y != 0) {
        s32 v = func_80040a14((x << 12) / y);
        if (y < 0) {
            if (((u32)y << 1) & 1U) {
                v = 1;
            }
            ret = v + 0x800;
        } else {
            if (((u32)y << 2) & 1U) {
                v = 2;
            }
            ret = v;
        }
        if (((u32)y << 3) & 1U) {
            ret += v;
        }
    }
    return ret;
}
