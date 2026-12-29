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

extern s32 ovl36_80162908();
extern s32 ovl36_D_80163068;
void ovl36_8016264c(void *arg0) {
    ((s32 (*)()) (&ovl36_D_80163068)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl36_80162908(arg0);
}
