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

extern s16 func_80032d14();

s32 func_80032fac(void *arg0, void *arg1, s16 arg2, s16 arg3) {
    return (u32) (((func_80032d14((*(s16 *)((s8 *)(arg0) + (2))), (*(s16 *)((s8 *)(arg0) + (0xA))), (*(s16 *)((s8 *)(arg1) + (2))), (*(s16 *)((s8 *)(arg1) + (0xA)))) - arg2) + arg3) & 0xFFF) >= (u32) (arg3 * 2);
}
