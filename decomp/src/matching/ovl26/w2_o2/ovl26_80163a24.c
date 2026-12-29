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

extern s32 ovl26_D_801672c4;
void ovl26_80163a24(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&ovl26_D_801672c4)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
    (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 1;
}
