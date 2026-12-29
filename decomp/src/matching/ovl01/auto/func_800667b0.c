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

s32 func_800667b0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return (1 << ((u32) (arg0 - arg2) >> 0x1F)) << (((u32) (arg1 - arg3) >> 0x1E) & 2);
}
