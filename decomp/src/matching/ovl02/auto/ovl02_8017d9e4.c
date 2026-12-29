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
extern s32 ovl02_D_801857c4;
extern s32 ovl02_D_801857c8;
extern s32 ovl02_D_801857cc;
extern s32 ovl02_D_801857d0;
extern s32 ovl02_D_801857d4;
extern s32 ovl02_D_801857d8;
extern s32 ovl02_D_80186c94;
void ovl02_8017d9e4(void) {
    (*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x420))) = (s32) (ovl02_8017bec8(2) + 1);
    ovl02_8017bec8(4);
    if ((*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x420))) == 2) {
        *(s32 *)((s32)&ovl02_D_801857c4) = ovl02_8017bec8(0xE);
        ovl02_8017bbe8(1);
        *(s32 *)((s32)&ovl02_D_801857c8) = ovl02_8017bec8(0xE);
        *(s32 *)((s32)&ovl02_D_801857cc) = ovl02_8017bec8(5);
        *(s32 *)((s32)&ovl02_D_801857d0) = ovl02_8017bec8(5);
        *(s32 *)((s32)&ovl02_D_801857d4) = ovl02_8017bec8(5);
        *(s32 *)((s32)&ovl02_D_801857d8) = ovl02_8017bec8(5);
    }
}
