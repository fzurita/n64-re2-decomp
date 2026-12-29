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

void func_80049a84(f32 *m, f32 *v) {
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];
    f32 rx, ry, rz;

    rx = x * m[0];
    ry = x * m[1];
    rz = x * m[2];
    rx += y * m[3];
    ry += y * m[4];
    rz += y * m[5];
    rx += z * m[6];
    ry += z * m[7];
    rz += z * m[8];
    rx += m[9];
    ry += m[10];
    rz += m[11];
    v[0] = rx;
    v[1] = ry;
    v[2] = rz;
}
