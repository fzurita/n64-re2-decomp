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
s32 ovl17_80166564(s32 arg0, s32 arg1, s32 arg2) {
    void *temp_v1;
    void *temp_v1_2;

    if (((*(u8 *)((s8 *)(arg0) + (6))) == 0) && ((*(u8 *)((s8 *)(arg0) + (0x2C0))) == 0)) {
        temp_v1 = (*(s32 **)((s8 *)(arg0) + (0x234)));
        (*(s32 *)((s8 *)(temp_v1) + (0x1BE8))) = (s32) ((*(s32 *)((s8 *)(temp_v1) + (0x1BE8))) | 0x10);
        temp_v1_2 = (unsigned char *)(temp_v1) + 0x1BE8;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x136))) = 0x5A;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x130))) = 0;
        (*(s16 *)((s8 *)(temp_v1_2) + (0x132))) = 0;
        (*(s8 *)((s8 *)(temp_v1_2) + (0x134))) = 0x64;
        (*(s8 *)((s8 *)(temp_v1_2) + (0x135))) = 0x64;
        ovl17_801679c8(arg0, 0x101F3F);
        ovl17_8016703c(arg0, 0x13, 7);
        ovl17_8016703c(arg0, 0, 6);
        ovl17_8016703c(arg0, 1, 6);
        (*(s8 *)((s8 *)(arg0) + (0x2D5))) = 1;
    }
    return ovl17_8016577c(arg0, arg1, arg2);
}
