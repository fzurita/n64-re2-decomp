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

extern s32 ovl32_D_80166f90;
extern s32 ovl32_D_80166fa4;
void ovl32_801623e8(void *arg0, s32 arg1, s32 arg2) {
    if (((*(u16 *)((s8 *)(arg0) + (0x2C2))) & 6) == 4) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x03000000;
        return;
    }
    ((s32 (*)(void *)) (&ovl32_D_80166f90)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
    ((s32 (*)(void *, s32, s32)) (&ovl32_D_80166fa4)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}
