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

s32 func_800844cc(s32 arg0) {
    return ((arg0 & 0xFF) << 8) | ((u32) (arg0 << 0x10) >> 0x18);
}
