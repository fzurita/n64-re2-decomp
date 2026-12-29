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

extern s8 ovl30_D_80167d6a;
s32 ovl30_801671cc(s32 arg0) {
    ovl30_D_80167d6a += arg0;
    if (ovl30_D_80167d6a > 8) {
        ovl30_D_80167d6a = 8;
        return 1;
    }
    if (ovl30_D_80167d6a < -8) {
        ovl30_D_80167d6a = -8;
        return -1;
    }
    return 0;
}
