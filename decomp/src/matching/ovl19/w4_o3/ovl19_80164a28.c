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

extern void (*ovl19_D_80165500[])(void *);
void ovl19_80164a28(void *arg0) {
    ovl19_D_80165500[(s32)(*(u8 *)((s8 *)(arg0) + (5))) - 1](arg0);
}
