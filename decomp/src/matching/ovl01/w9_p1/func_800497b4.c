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

void func_800497b4(f32 *arg0, f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
    f32 a;

    a = arg0[0];
    arg0[0] = a * c - arg0[1] * s;
    arg0[1] = a * s + arg0[1] * c;

    a = arg0[3];
    arg0[3] = a * c - arg0[4] * s;
    arg0[4] = a * s + arg0[4] * c;

    a = arg0[6];
    arg0[6] = a * c - arg0[7] * s;
    arg0[7] = a * s + arg0[7] * c;

    a = arg0[9];
    arg0[9] = a * c - arg0[10] * s;
    arg0[10] = a * s + arg0[10] * c;
}
