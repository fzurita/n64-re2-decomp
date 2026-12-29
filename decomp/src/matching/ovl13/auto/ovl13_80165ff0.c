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

extern void ovl13_80165c68();
void ovl13_80165ff0(s32 arg0) {
    if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x708U) {
        ovl13_80165c68(arg0, 7);
    }
}
