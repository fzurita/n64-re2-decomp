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

extern s32 ovl02_8017bbe8();
extern s32 ovl02_8017bec8();
extern s32 ovl02_D_80185818;
void ovl02_8017d81c(void) {
    ovl02_8017bec8(3);
    if (ovl02_8017bec8(1) != 0) {
        ovl02_8017bec8(8);
        ovl02_8017bec8(8);
        *(s32 *)((s32)&ovl02_D_80185818) = ovl02_8017bec8(8);
    }
    ovl02_8017bec8(0xE);
    ovl02_8017bbe8(1);
    ovl02_8017bec8(0xE);
}
