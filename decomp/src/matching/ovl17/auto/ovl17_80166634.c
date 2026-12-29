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

extern s32 ovl17_8016577c();
extern s32 ovl17_8016703c();
extern s32 ovl17_801679c8();
s32 ovl17_80166634(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0) {
        ovl17_801679c8(arg0, 0x3F3F3F);
        (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 0x1E;
        ovl17_8016703c(arg0, 0x13, 0xA);
        ovl17_8016703c(arg0, 0, 0xA);
    }
    (*(s8 *)((s8 *)(arg0) + (5))) = 2;
    return ovl17_8016577c(arg0, arg1, arg2);
}
