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

void func_8004953c(f32 (*m)[3], f32 arg1) {
    f32 s = func_8000d050(arg1);
    f32 c = func_80006be0(arg1);
    f32 t;

    t = m[0][1];
    m[0][1] = t * c - m[0][2] * s;
    m[0][2] = t * s + m[0][2] * c;

    t = m[1][1];
    m[1][1] = t * c - m[1][2] * s;
    m[1][2] = t * s + m[1][2] * c;

    t = m[2][1];
    m[2][1] = t * c - m[2][2] * s;
    m[2][2] = t * s + m[2][2] * c;

    t = m[3][1];
    m[3][1] = t * c - m[3][2] * s;
    m[3][2] = t * s + m[3][2] * c;
}
