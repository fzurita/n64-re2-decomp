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

extern s32 ovl02_8017bbb0();
extern s32 ovl02_8017bbe8();
s32 ovl02_8017bec8(s32 arg0) {
    s32 temp_s0;

    temp_s0 = ovl02_8017bbb0(arg0);
    ovl02_8017bbe8(arg0);
    return temp_s0;
}
