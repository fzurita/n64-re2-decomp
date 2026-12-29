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

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;

typedef struct {
    u8 pad0[4];
    s16 x0, z0;
    s16 x1, z1;
    s16 x2, z2;
    s16 x3, z3;
} Quad16;

s32 func_80083d2c(Vec32 *arg0, Quad16 *arg1) {
    s32 x0, dz, e1x, dx, e1z, e3x, e3z, z0, e2z, e2x;

    x0 = arg1->x0;
    z0 = arg1->z0;
    dz = arg0->z - z0;
    e1x = arg1->x1 - x0;
    dx = arg0->x - x0;
    e1z = arg1->z1 - z0;
    e3x = arg1->x3 - x0;
    e3z = arg1->z3 - z0;
    if (e1x * dz > e1z * dx || e3x * dz < e3z * dx) {
        return 0;
    }
    e2z = arg1->z2 - z0;
    e2x = arg1->x2 - x0;
    dz -= e2z;
    e1x -= e2x;
    dx -= e2x;
    e1z -= e2z;
    e3x -= e2x;
    e3z -= e2z;
    if (e1x * dz < e1z * dx || e3x * dz > e3z * dx) {
        return 0;
    }
    return 1;
}
