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

extern s32 ovl12_801664d8();
extern s32 ovl12_80166980();
extern s32 ovl12_D_80166db8;
void ovl12_80162dd4(void *arg0) {
    ((s32 (*)()) (&ovl12_D_80166db8)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ovl12_801664d8(arg0);
    ovl12_80166980(arg0, 4, 0);
}
