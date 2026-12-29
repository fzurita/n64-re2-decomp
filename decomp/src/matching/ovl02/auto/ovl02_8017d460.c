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

extern s32 ovl02_8017bec8();
extern s32 ovl02_8017d61c();
extern void ovl02_8017dd78();
extern s32 ovl02_D_8018576c;
extern s32 ovl02_D_80185770;
extern s32 ovl02_D_80185774;
extern s32 ovl02_D_80185778;
extern s32 ovl02_D_8018577c;
extern s32 ovl02_D_80186c94;
void ovl02_8017d460(void) {
    (*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x42C))) = 0;
    ovl02_8017bec8(0xA);
    *(s32 *)((s32)&ovl02_D_8018576c) = ovl02_8017bec8(3);
    ovl02_8017bec8(0x10);
    if ((u32) (*(s32 *)((s32)&ovl02_D_8018576c) - 2) < 2U) {
        *(s32 *)((s32)&ovl02_D_80185778) = ovl02_8017bec8(1);
        *(s32 *)((s32)&ovl02_D_80185770) = ovl02_8017bec8(3) - 1;
    }
    if (*(s32 *)((s32)&ovl02_D_8018576c) == 3) {
        *(s32 *)((s32)&ovl02_D_8018577c) = ovl02_8017bec8(1);
        *(s32 *)((s32)&ovl02_D_80185774) = ovl02_8017bec8(3) - 1;
    }
    ovl02_8017dd78();
    ovl02_8017d61c();
}
