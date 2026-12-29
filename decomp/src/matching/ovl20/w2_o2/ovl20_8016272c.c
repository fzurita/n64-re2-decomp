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

extern s32 ovl20_D_80167fd4;
extern s32 ovl20_D_80167ffc;
void ovl20_8016272c(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *)) (&ovl20_D_80167fd4)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
    ((s32 (*)(void *, s32, s32)) (&ovl20_D_80167ffc)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}
