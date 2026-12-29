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

extern s32 func_8004a7f4();
s32 func_8004a7c8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 t1 = arg2 << 4;
    s32 t2 = arg3 | 0x200;
    return func_8004a7f4(arg0, arg1, t1 | t2, (s32) &arg4);
}
