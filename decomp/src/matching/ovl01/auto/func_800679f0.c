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

s32 func_800679f0(void *arg0, s32 arg1, void *arg2) {
    s32 temp_t0;
    u16 temp_a3;
    u16 temp_t1;

    temp_t0 = arg1 * 2;
    temp_a3 = (*(u16 *)((s8 *)(arg2) + (4)));
    temp_t1 = (*(u16 *)((s8 *)(arg2) + (6)));
    return ((s32) (((*(s32 *)(arg0)) - ((*(s16 *)(arg2)) + temp_a3 + arg1)) * -(temp_t1 + temp_t0)) / (s32) -(temp_a3 + temp_t0)) < ((*(s32 *)((s8 *)(arg0) + (8))) - ((*(s16 *)((s8 *)(arg2) + (2))) + temp_t1 + arg1));
}
