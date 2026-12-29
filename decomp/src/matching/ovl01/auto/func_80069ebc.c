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

extern s32 func_80040bb4();
s32 func_80069ebc(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    s32 temp_lo;
    s32 temp_v0;
    u32 temp_s0;

    temp_s0 = (u16) (*(u16 *)((s8 *)(arg3) + (6))) >> 1;
    temp_lo = temp_s0 * temp_s0;
    temp_v0 = ((*(s16 *)((s8 *)(arg3) + (2))) + temp_s0) - (*(s32 *)((s8 *)(arg0) + (8)));
    return (arg1 - temp_s0) + func_80040bb4(temp_lo - (temp_v0 * temp_v0), temp_lo);
}
