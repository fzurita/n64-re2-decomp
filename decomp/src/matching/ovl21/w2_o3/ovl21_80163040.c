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

extern s32 ovl21_80163020();
extern s32 ovl21_80163638();
extern s32 ovl21_D_80163934;
s32 ovl21_80163040(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
        ovl21_80163638(arg0, (*(u8 *)((s8 *)(arg0) + (5))));
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        ovl21_80163020(arg0);
    }
    return ((s32 (*)(s32, s32, s32)) (&ovl21_D_80163934)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}
