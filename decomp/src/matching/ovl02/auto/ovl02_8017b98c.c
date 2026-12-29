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

extern s32 ovl02_8017b8f4();
s32 ovl02_8017b98c(void) {
    s32 temp_s0;

    temp_s0 = ovl02_8017b8f4();
    return (temp_s0 << 8) | ovl02_8017b8f4();
}
