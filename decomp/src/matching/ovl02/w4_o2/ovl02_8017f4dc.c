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

typedef struct { s8 a; s8 b; } Pair;
extern s32 ovl02_8017bbb0();
extern s32 ovl02_8017bbe8();
extern Pair ovl02_D_80184bc0[];
extern s32 ovl02_D_80185780;
s32 ovl02_8017f4dc(void) {
    s32 idx;
    s32 ret;
    idx = ovl02_8017bbb0(4);
    if (idx != 0) {
        ovl02_8017bbe8(ovl02_D_80184bc0[idx].b);
        ret = ovl02_D_80184bc0[idx].a;
    } else {
        ovl02_D_80185780 = 1;
        ret = 0;
    }
    return ret;
}
