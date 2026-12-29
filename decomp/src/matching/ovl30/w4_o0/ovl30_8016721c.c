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

extern s8 ovl30_D_80167d6b;
s32 ovl30_8016721c(s32 arg0) {
    s8 temp_v0;

    temp_v0 = (u8) ovl30_D_80167d6b + arg0;
    ovl30_D_80167d6b = temp_v0;
    if (temp_v0 >= 9) {
        ovl30_D_80167d6b = 8;
        return 1;
    }
    if (temp_v0 < -8) {
        ovl30_D_80167d6b = -8;
        return -1;
    }
    return 0;
}
