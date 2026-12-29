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

extern s32 func_80042de0();
extern s32 func_8004341c();
extern s16 D_80139a78;
s16 func_80043560(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 *arg8) {
    func_80042de0();
    func_8004341c(arg4);
    func_80042de0(arg1);
    func_8004341c(arg5);
    func_80042de0(arg2);
    func_8004341c(arg6);
    func_80042de0(arg3);
    func_8004341c(arg7);
    *arg8 = (s32) D_80139a78;
    return D_80139a78;
}
