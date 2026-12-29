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

f32 func_80083e60(f32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f0;
    f32 temp_f12;

    temp_f12 = arg2 - arg0;
    temp_f0 = arg3 - arg1;
    return (temp_f12 * temp_f12) + (temp_f0 * temp_f0);
}
