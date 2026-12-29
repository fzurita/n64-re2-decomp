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

extern s32 func_80007450();
extern s32 func_8000dcb0();
extern u16 D_8010b328;
extern s32 D_80139b30;
s32 func_8004ce40(s32 arg0) {
    u16 *var_v0;

    var_v0 = &D_8010b328;
    if ((*(s32 **)((s8 *)(&D_8010b328) + (0x390))) != NULL) {
        (*(s32 *)((s8 *)((*(s32 **)((s8 *)(&D_8010b328) + (0x390)))) + (0x1B8))) = arg0;
        (*(s16 *)((*(s32 **)((s8 *)(&D_8010b328) + (0x390))))) = 2;
        func_80007450((s32) &D_80139b30, 0, 0);
        var_v0 = func_8000dcb0(0);
    }
    return (s32) var_v0;
}
