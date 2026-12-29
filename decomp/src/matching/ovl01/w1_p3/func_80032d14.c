typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef unsigned long long u64; typedef long long s64;
typedef float f32; typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

extern s32 func_80040a14(s32);
s32 func_80032d14(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s32 temp_v1;
    s32 temp_a0;
    s32 temp_s0;
    s32 var_v0;

    var_v0 = 0x400;
    temp_s0 = arg2 - arg0;
    temp_a0 = arg3 - arg1;
    if (temp_a0 > 0) {
        var_v0 = 0xC00;
    }
    if (temp_s0 != 0) {
        temp_v1 = (s16)func_80040a14((s32)(temp_a0 << 0xC) / temp_s0);
        var_v0 = ((temp_s0 < 0 ? 0x800 : 0x1000) - temp_v1) & 0xFFF;
    }
    return var_v0;
}