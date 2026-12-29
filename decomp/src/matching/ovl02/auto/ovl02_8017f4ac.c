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

extern s32 ovl02_8017bbcc();
extern s32 ovl02_D_80185780;
s32 ovl02_8017f4ac(void) {
    if (ovl02_8017bbcc() == 0) {
        *(s32 *)((s32)&ovl02_D_80185780) = 1;
    }
    return 1;
}
