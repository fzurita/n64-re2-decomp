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

extern f32 func_80006be0(f32);
extern f32 func_8000d050(f32);

void func_800490ec(f32 *arg0, f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
    f32 a;

    a = arg0[1];
    arg0[1] = a * c - arg0[2] * s;
    arg0[2] = a * s + arg0[2] * c;

    a = arg0[4];
    arg0[4] = a * c - arg0[5] * s;
    arg0[5] = a * s + arg0[5] * c;

    a = arg0[7];
    arg0[7] = a * c - arg0[8] * s;
    arg0[8] = a * s + arg0[8] * c;
}
