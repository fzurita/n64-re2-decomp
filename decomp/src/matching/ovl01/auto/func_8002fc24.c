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

extern u8 D_800c56f4;
extern s32 D_800ea270;
extern s32 D_8010b6e4;
extern s32 D_8010b6f8;
s32 func_8002fc24(s32 arg0) {
    s32 var_a0;

    if (D_800c56f4 != 0) {
        var_a0 = D_800ea270 + D_8010b6f8;
    } else {
        var_a0 = D_800ea270 + D_8010b6e4;
    }
    D_800ea270 += arg0;
    return var_a0;
}
