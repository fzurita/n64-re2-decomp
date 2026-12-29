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

extern s32 ovl02_8017bbb0();
extern s32 ovl02_8017bbe8();
extern s32 ovl02_D_80184b70;
extern s32 ovl02_D_80184b80;
extern s32 ovl02_D_80185780;
s8 ovl02_8017f3b4(void) {
    s32 var_s0;
    s32 var_v0;
    void *temp_s0;

    var_s0 = ovl02_8017bbb0(6);
    if (var_s0 >= 8) {
        var_s0 = var_s0 >> 3;
        var_v0 = ((s32)&ovl02_D_80184b70);
        goto block_4;
    }
    if (var_s0 != 0) {
        var_v0 = ((s32)&ovl02_D_80184b80);
block_4:
        temp_s0 = (var_s0 * 2) + var_v0;
        ovl02_8017bbe8((*(s8 *)((s8 *)(temp_s0) + (1))));
        return (*(s8 *)(temp_s0));
    }
    *(s32 *)((s32)&ovl02_D_80185780) = 1;
    return 0;
}
