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

extern s32 ovl33_D_80167130;
void ovl33_80162434(void *arg0) {
    ((s32 (*)()) (&ovl33_D_80167130)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}
