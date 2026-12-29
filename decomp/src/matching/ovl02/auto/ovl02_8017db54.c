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
extern s32 ovl02_D_8018578c;
extern s32 ovl02_D_80185790;
extern s32 ovl02_D_80185794;
extern s32 ovl02_D_80185798;
extern s32 ovl02_D_8018579c;
extern s32 ovl02_D_801857a0;
extern s32 ovl02_D_801857a4;
extern s32 ovl02_D_801857a8;
extern s32 ovl02_D_801857ac;
extern s32 ovl02_D_801857b0;
extern s32 ovl02_D_801857b4;
extern s32 ovl02_D_801857b8;
extern s32 ovl02_D_80186c94;
void ovl02_8017db54(void) {
    *(s32 *)((s32)&ovl02_D_8018578c) = ovl02_8017bec8(4) - 1;
    *(s32 *)((s32)&ovl02_D_80185790) = ovl02_8017bec8(4) - 1;
    *(s32 *)((s32)&ovl02_D_80185794) = ovl02_8017bec8(4) - 1;
    *(s32 *)((s32)&ovl02_D_80185798) = ovl02_8017bec8(4) - 1;
    *(s32 *)((s32)&ovl02_D_8018579c) = ovl02_8017bec8(2);
    *(s32 *)((s32)&ovl02_D_801857a0) = ovl02_8017bec8(2);
    *(s32 *)((s32)&ovl02_D_801857a4) = ovl02_8017bec8(1);
    *(s32 *)((s32)&ovl02_D_801857a8) = ovl02_8017bec8(1);
    *(s32 *)((s32)&ovl02_D_801857ac) = ovl02_8017bec8(1);
    (*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x424))) = ovl02_8017bec8(1);
    *(s32 *)((s32)&ovl02_D_801857b0) = ovl02_8017bec8(1);
    (*(s32 *)((s8 *)(*(void **)((s32)&ovl02_D_80186c94)) + (0x428))) = ovl02_8017bec8(1);
    *(s32 *)((s32)&ovl02_D_801857b4) = ovl02_8017bec8(1);
    ovl02_8017bec8(1);
    *(s32 *)((s32)&ovl02_D_801857b8) = ovl02_8017bec8(1);
    if (ovl02_8017bec8(1) != 0) {
        ovl02_8017bec8(1);
        ovl02_8017bec8(3);
        ovl02_8017bec8(1);
        ovl02_8017bec8(7);
        ovl02_8017bec8(8);
    }
}
