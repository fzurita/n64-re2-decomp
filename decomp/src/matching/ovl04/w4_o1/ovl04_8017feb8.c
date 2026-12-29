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

extern s32 ovl04_8017ff80();

s32 ovl04_8017feb8(s32 arg0) {
    char buf[] = "bu00:";
    buf[2] += arg0;
    return ovl04_8017ff80(buf) ^ 1;
}
