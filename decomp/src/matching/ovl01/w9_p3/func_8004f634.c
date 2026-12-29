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
    u32 f0;
    u8 pad4[0x24];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0xEC];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
} S_obj;

void func_8004f634(S_obj *arg0, S_obj *arg1, s32 arg2, u32 arg3) {
    s32 dx;
    s32 dz;
    s32 r;
    s32 rx;
    s32 flags;
    u32 d;

    if ((arg0->f0 & 0x40) || (arg1->f0 & 2)) {
        return;
    }
    dx = arg1->f120 - arg0->f120;
    dz = arg1->f128 - arg0->f128;
    r = -(s32)(arg0->f12C >> 1);
    rx = r + arg1->f12C;
    r += arg1->f12E;
    flags = ((u32)(dx + rx) > (u32)(rx * 2));
    if ((u32)(dz + r) > (u32)(r * 2)) {
        flags |= 2;
    }
    if (flags == 0) {
        return;
    }
    if (flags & 1) {
        s32 a;
        d = arg3;
        if (dx < 0) {
            a = -dx;
        } else {
            a = dx;
        }
        if ((u32)(a - rx) < arg3) {
            s32 b;
            if (dx < 0) {
                b = -dx;
            } else {
                b = dx;
            }
            d = b - rx;
        }
        {
            s32 v = d;
            if (dx >= 0) {
                v = -v;
            }
            dx = v;
        }
        arg0->f28 -= dx;
        arg0->f120 -= dx;
    }
    if (flags & 2) {
        s32 a;
        if (dz < 0) {
            a = -dz;
        } else {
            a = dz;
        }
        if ((u32)(a - r) < arg3) {
            s32 b;
            if (dz < 0) {
                b = -dz;
            } else {
                b = dz;
            }
            arg3 = b - r;
        }
        if (dz >= 0) {
            arg3 = -(s32)arg3;
        }
        dz = arg3;
        arg0->f30 -= dz;
        arg0->f128 -= dz;
    }
}
