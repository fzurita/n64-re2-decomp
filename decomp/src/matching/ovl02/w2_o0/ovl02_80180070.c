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

extern s32 ovl02_D_80185460[];
extern s32 ovl02_D_80185464;
extern s32 ovl02_D_80185468;
s32 ovl02_80180070(s32 arg0) {
    s32 ret;
    s32 var_a1;

    var_a1 = arg0;
    if (var_a1 & 0x3F) {
        var_a1 = (var_a1 + 0x40) & ~0xBF;
    }
    if ((u32)(var_a1 + ovl02_D_80185464) > 0x25800U) {
        ovl02_D_80185464 = 0;
        ovl02_D_80185468 += 1;
    }
    ret = ovl02_D_80185460[ovl02_D_80185468] + ovl02_D_80185464;
    ovl02_D_80185464 += var_a1;
    return ret;
}
