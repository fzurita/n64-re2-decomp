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
s32 func_80033024(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = (*(s32 *)(arg0)) - (*(s32 *)(arg1));
    temp_v0_2 = (*(s32 *)((s8 *)(arg0) + (8))) - (*(s32 *)((s8 *)(arg1) + (8)));
    return func_80040bb4((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) < (u32) arg2;
}
