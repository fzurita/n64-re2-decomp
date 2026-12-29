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

extern s32 func_80040bb4(s32);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[8];
    s16 f14;
    u16 f16;
    u16 pad18;
    u16 f1A;
    s16 f1C;
    s16 f1E;
} Sub_120;

typedef struct {
    u32 f0;
    u8 pad4[0x11C];
    Sub_120 f120;
} Obj_4d918;

s32 func_8004d918(Vec32 *arg0, Obj_4d918 *arg1, Obj_4d918 *arg2) {
    Sub_120 *s1;
    Sub_120 *s2;
    s32 r, dx, dz, hy, dy;

    if ((arg1->f0 | arg2->f0) & 2) {
        return 0;
    }
    if ((arg1->f0 & arg2->f0) & 0x1000) {
        return 0;
    }
    s1 = &arg1->f120;
    s2 = &arg2->f120;
    r = s1->f16 + s2->f16;
    dx = arg2->f120.x - (arg0->x + s1->f1C);
    dz = s2->z - (arg0->z + s1->f1E);
    if ((u32)(dx + r) > (u32)(r * 2)) {
        return 0;
    }
    if ((u32)(dz + r) > (u32)(r * 2)) {
        return 0;
    }
    if (r - func_80040bb4(dx * dx + dz * dz) <= 0) {
        return 0;
    }
    hy = s2->f1A + s1->f1A;
    dy = s2->y - (arg0->y + s1->f14);
    if (dy <= -hy || dy >= hy) {
        return 0;
    }
    return 1;
}
