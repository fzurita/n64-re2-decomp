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

s32 func_80036b2c(s32 *arg0, s32 arg1, s16 arg2) {
    s32 temp_t0;

    temp_t0 = (*arg0 - arg1) & 0x80000000;
    if (temp_t0 != 0) {
        *arg0 += arg2;
    } else {
        *arg0 -= arg2;
    }
    if (temp_t0 != ((*arg0 - arg1) & 0x80000000)) {
        *arg0 = arg1;
        return 1;
    }
    return 0;
}
