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
extern s32 ovl02_D_801857c0;
extern s32 ovl02_D_801857dc;
extern s32 ovl02_D_801857e0;
extern s32 ovl02_D_801857e4;
extern s32 ovl02_D_801857e8;
extern s32 ovl02_D_801857ec;
extern s32 ovl02_D_80186c94;
void ovl02_8017dca4(void) {
    s32 *p;

    (*(s32 *)((s8 *)(ovl02_D_80186c94) + (0x42C))) = 1;
    ovl02_D_801857dc = ovl02_8017bec8(0xA);
    ovl02_8017bbe8(1);
    p = &ovl02_D_801857e0;
    *p = ovl02_8017bec8(0xF);
    if (*p >= 0x4000) {
        *p -= 0x8000;
    }
    ovl02_8017bbe8(1);
    p = &ovl02_D_801857e4;
    *p = ovl02_8017bec8(0xF);
    if (*p >= 0x4000) {
        *p -= 0x8000;
    }
    ovl02_D_801857c0 = ovl02_8017bec8(2);
    ovl02_D_801857e8 = ovl02_8017bec8(1);
    ovl02_D_801857ec = ovl02_8017bec8(1);
}
