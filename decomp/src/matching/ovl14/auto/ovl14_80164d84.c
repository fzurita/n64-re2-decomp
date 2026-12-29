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

extern s32 ovl14_D_80168cb4;
void ovl14_80164d84(void *arg0) {
    ((s32 (*)()) (&ovl14_D_80168cb4)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}
