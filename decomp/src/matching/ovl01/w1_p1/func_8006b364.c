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

u32 func_8006b364(u32 arg0, u32 arg1) {
    if (arg0 < arg1) {
        return arg1 - arg0;
    }
    return (0xFFFFFFFFU - arg0) + arg1 + 1;
}
