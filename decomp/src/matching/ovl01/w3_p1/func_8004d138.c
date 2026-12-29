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

extern s32 D_8010b6c0[];
extern u8 D_80129e90;

s32 func_8004d138(s32 arg0, u32 arg1) {
    if (arg1 >= 5U) {
ret0:
        return 0;
    }
    if (!(((s32)D_80129e90 >> arg1) & 1)) {
        goto ret0;
    }
    return D_8010b6c0[arg1];
}
