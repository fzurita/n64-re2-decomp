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

void func_80049674(f32 (*arg0)[3], f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
    f32 t;

    t = arg0[0][0];
    arg0[0][0] = t * c + arg0[0][2] * s;
    arg0[0][2] = -t * s + arg0[0][2] * c;

    t = arg0[1][0];
    arg0[1][0] = t * c + arg0[1][2] * s;
    arg0[1][2] = -t * s + arg0[1][2] * c;

    t = arg0[2][0];
    arg0[2][0] = t * c + arg0[2][2] * s;
    arg0[2][2] = -t * s + arg0[2][2] * c;

    t = arg0[3][0];
    arg0[3][0] = t * c + arg0[3][2] * s;
    arg0[3][2] = -t * s + arg0[3][2] * c;
}
