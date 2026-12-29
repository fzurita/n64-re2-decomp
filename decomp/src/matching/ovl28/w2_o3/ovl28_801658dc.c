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

extern void (*ovl28_D_80169040[])(void *);
void ovl28_801658dc(void *arg0) {
    ovl28_D_80169040[(*(u8 *)((s8 *)(arg0) + (0x2B4)))](arg0);
}
