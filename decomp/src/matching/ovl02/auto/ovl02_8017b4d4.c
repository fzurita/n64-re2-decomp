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

extern s32 func_80004c9c();
extern s32 ovl02_8017b44c();
extern s32 ovl02_D_80184b2c;
s32 ovl02_8017b4d4(s32 arg0) {
    *(s32 *)((s32)&ovl02_D_80184b2c) = func_80004c9c();
    ovl02_8017b44c(arg0);
    return arg0;
}
