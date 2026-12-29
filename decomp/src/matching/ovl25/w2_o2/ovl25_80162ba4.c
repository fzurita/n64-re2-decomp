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

extern s32 ovl25_D_801630d8;
void ovl25_80162ba4(void *arg0) {
    u8 pad[4];
    ((s32 (*)()) (&ovl25_D_801630d8)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])();
}
