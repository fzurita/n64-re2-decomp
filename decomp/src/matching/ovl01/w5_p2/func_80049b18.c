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

void func_80049b18(f32 *arg0, f32 *arg1) {
    f32 x = arg1[0];
    f32 y = arg1[1];
    f32 z = arg1[2];
    f32 rx = x * arg0[0];
    f32 ry = x * arg0[1];
    f32 rz = x * arg0[2];

    rx += y * arg0[3];
    ry += y * arg0[4];
    rz += y * arg0[5];
    rx += z * arg0[6];
    ry += z * arg0[7];
    rz += z * arg0[8];
    arg1[0] = rx;
    arg1[1] = ry;
    arg1[2] = rz;
}
