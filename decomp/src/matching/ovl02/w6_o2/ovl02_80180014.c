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

extern s16 ovl02_D_801870a0[];
extern s16 *ovl02_D_801874a0;
void ovl02_80180014(void) {
    s32 i;

    ovl02_D_801874a0 = ovl02_D_801870a0;
    for (i = -0x200; i < 0x200; i++) {
        ovl02_D_801870a0[i] = (i < -0x100) ? -0x100 : (i >= 0x100) ? 0xFF : i;
    }
}
