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

extern void (*ovl34_D_80162628[][9])(void *, s32, s32);
void ovl34_801621a4(void *arg0, s32 arg1, s32 arg2) {
    ovl34_D_80162628[(*(u8 *)((u8 *)arg0 + 5)) - 1][*(u8 *)((u8 *)arg0 + 0x26E)](arg0, arg1, arg2);
}
