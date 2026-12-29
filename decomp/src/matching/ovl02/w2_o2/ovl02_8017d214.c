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
extern s32 ovl02_D_80186c94;
s32 ovl02_8017d214(void) {
    s32 temp_v0;
    s32 var_a0;

    var_a0 = (*(s32 *)((s8 *)(ovl02_D_80186c94) + (0x10)));
    var_a0 &= 7;
    do {
        ovl02_8017bbe8(var_a0);
        temp_v0 = ovl02_8017bbb0(0x18);
        var_a0 = 8;
    } while (temp_v0 != 1);
    return temp_v0;
}
