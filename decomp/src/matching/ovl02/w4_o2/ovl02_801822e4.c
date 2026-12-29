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

extern s32 ovl02_801824c0();
extern s32 ovl02_D_8018575c;
void ovl02_801822e4(s32 *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12) {
    s32 var_a0;
    s32 var_a1;

    var_a0 = arg0[0];
    if (arg1 != 0) {
        var_a0 += arg5 >> 1;
    }
    var_a1 = arg2[0];
    if (arg3 != 0) {
        var_a1 += arg5 >> 1;
    }
    ovl02_801824c0(var_a0, var_a1, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12);
    if (ovl02_D_8018575c != 3) {
        arg4 >>= 1;
        arg5 >>= 1;
        arg6 >>= 1;
        arg8 >>= 1;
        arg10 /= 2;
    }
    if (ovl02_D_8018575c == 1) {
        arg7 >>= 1;
        arg9 >>= 1;
        arg11 /= 2;
    }
    var_a0 = arg0[1];
    if (arg1 != 0) {
        var_a0 += arg5 >> 1;
    }
    var_a1 = arg2[1];
    if (arg3 != 0) {
        var_a1 += arg5 >> 1;
    }
    ovl02_801824c0(var_a0, var_a1, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12);
    var_a0 = arg0[2];
    if (arg1 != 0) {
        var_a0 += arg5 >> 1;
    }
    var_a1 = arg2[2];
    if (arg3 != 0) {
        var_a1 += arg5 >> 1;
    }
    ovl02_801824c0(var_a0, var_a1, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12);
}
