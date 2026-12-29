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

extern f32 D_800f5e30[];
f32 func_80040e30(u16 arg0) {
    return D_800f5e30[(arg0 + 0x400) & 0xFFF];
}
