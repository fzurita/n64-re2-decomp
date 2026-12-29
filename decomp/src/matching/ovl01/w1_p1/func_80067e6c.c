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

s32 func_80067e6c(void *arg0, s32 arg1, void *arg2) {
    return ((*(s32 *)((s8 *)(arg0) + (8))) - ((*(s16 *)((s8 *)(arg2) + (2))) - arg1)) < ((s32) (((*(s32 *)(arg0)) - ((*(s16 *)(arg2)) - arg1)) * ((*(u16 *)((s8 *)(arg2) + (6))) + (arg1 * 2))) / (s32) ((*(u16 *)((s8 *)(arg2) + (4))) + (arg1 * 2)));
}
