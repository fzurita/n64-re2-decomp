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
extern s32 ovl02_D_80185788;
extern s32 ovl02_D_801857a0;
extern s32 ovl02_D_801857b4;
void ovl02_8017da9c(void) {
    s16 sp10[4];
    s16 sp18[4];
    s32 i;
    s32 n;

    if ((ovl02_D_80185788 != 0) || (ovl02_D_801857a0 != 3)) {
        n = 1;
    } else {
        n = 2;
        if (ovl02_D_801857b4 != 0) {
            n = 3;
        }
    }
    for (i = 0; i < n; i++) {
        sp10[i] = ovl02_8017bec8(0x10);
        ovl02_8017bbe8(1);
        sp18[i] = ovl02_8017bec8(0x10);
        ovl02_8017bbe8(1);
    }
}
