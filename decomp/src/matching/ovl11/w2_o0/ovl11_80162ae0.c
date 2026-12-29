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

extern void (*ovl11_D_8016e22c[])(void *);
extern void (*ovl11_D_8016e238[])(void *, s32, s32);
void ovl11_80162ae0(void *arg0, s32 arg1, s32 arg2) {
    ovl11_D_8016e22c[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    ovl11_D_8016e238[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}
