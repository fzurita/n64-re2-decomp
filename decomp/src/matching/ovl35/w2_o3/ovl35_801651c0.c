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

extern f32 func_80077d18();
extern s32 ovl35_801647ac();
extern s32 ovl35_801652c8();
extern s32 ovl35_80166270();
extern s32 ovl35_801665a0();
extern u8 ovl35_D_80166780[];
s32 ovl35_801651c0(s32 arg0, s32 arg1, s32 arg2) {
    ovl35_80166270(arg0, 0, (s32) ovl35_D_80166780[(*(u8 *)((s8 *)(arg0) + (5))) - 1]);
    func_80077d18(6, arg0);
    if ((*(u8 *)((s8 *)(arg0) + (0x2BC))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        return ovl35_801652c8(arg0, arg1, arg2);
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2C5))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
        ovl35_801665a0(arg0, 0);
    }
    (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    return ovl35_801647ac(arg0, arg1, arg2);
}
