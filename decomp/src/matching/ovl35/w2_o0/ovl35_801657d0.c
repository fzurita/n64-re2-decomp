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

extern s32 ovl35_801651c0();
extern s32 ovl35_80166270();
extern s32 ovl35_D_80166830;
s32 ovl35_801657d0(s32 arg0, s32 arg1, s32 arg2) {
    u32 var_a0;
    u8 *p;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl35_80166270(arg0, 2, 0xB);
        (*(s8 *)((s8 *)(arg0) + (0x2CF))) = 0x2D;
        for (var_a0 = 0; var_a0 < 0xDU; var_a0++) {
            p = (*(u8 **)((s8 *)(arg0) + (0x234))) + var_a0 * 0x178;
            (*(s32 *)(p + 0x60)) = 0x3F3F4F;
        }
        return ovl35_801651c0(arg0, arg1, arg2);
    }
    return ((s32 (*)(s32, s32, s32)) (&ovl35_D_80166830)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
}
