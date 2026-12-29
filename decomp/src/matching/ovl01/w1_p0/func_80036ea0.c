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

s32 func_80036ea0(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    if (arg0 < arg1) {
        return 0;
    }
    if (arg0 < arg2) {
        return 1;
    }
    if (arg0 < arg3) {
        return 2;
    }
    return 3;
}
