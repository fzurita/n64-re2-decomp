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

extern s32 ovl02_8017b44c();
extern u32 ovl02_D_80184b24;
extern u32 ovl02_D_80184b28;
extern s32 ovl02_D_80184b2c;
s32 ovl02_8017b50c(s32 arg0, s32 *arg1, u32 arg2) {
    u32 var_s0;

    var_s0 = arg2;
    if (ovl02_D_80184b28 == 0) {
        ovl02_8017b44c();
    }
    *arg1 = ovl02_D_80184b24 + (0x1000 - ovl02_D_80184b28);
    ovl02_D_80184b28 -= var_s0;
    if ((u32) ovl02_D_80184b2c < var_s0) {
        var_s0 = (u32) ovl02_D_80184b2c;
    }
    ovl02_D_80184b2c -= var_s0;
    return (s32) var_s0;
}
