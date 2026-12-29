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

extern s32 ovl26_80164e88();
extern s32 ovl26_80165310();
s32 ovl26_801654e0(s32 arg0, s32 arg1, s32 arg2) {
    if (((*(u8 *)((s8 *)(arg0) + (6))) == 0) && ((*(u8 *)((s8 *)(arg0) + (0x2DB))) == 0)) {
        (*(u8 *)((s8 *)(arg0) + (0x2DB))) = 0x3CU;
        ovl26_80165310(arg0, 2, 6);
    }
    return ovl26_80164e88(arg0, arg1, arg2);
}
