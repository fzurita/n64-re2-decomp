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
    s32 pad;
    s16 x0, z0;
    s16 x1, z1;
    s16 x2, z2;
    s16 x3, z3;
} Quad16;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    s16 f10;
    s16 f12;
    s16 f14;
} Entry_74d64;

typedef struct {
    u8 pad0[0x184B0];
    Entry_74d64 *f184B0[64];
    u8 pad185B0[0x89A4];
    u8 f20F54;
} S_800c76b0;

extern s32 func_80083d2c(Vec32 *, Quad16 *);
extern s32 func_80083e14(Vec32 *, s16 *);
extern S_800c76b0 D_800c76b0;

s16 func_80074d64(s32 arg0, s32 arg1) {
    Vec32 pt;
    Quad16 q;
    u32 count = D_800c76b0.f20F54;
    u32 found = 0;
    s32 idx = 0;

    pt.x = arg0;
    pt.y = 0;
    pt.z = arg1;

    while (found < count) {
        Entry_74d64 *e = D_800c76b0.f184B0[idx++];
        if (e != NULL) {
            found++;
            if (e->f0 == 7) {
                if (e->f1 & 0x80) {
                    q.x0 = e->f4;
                    q.z0 = e->f6;
                    q.x1 = e->f8;
                    q.z1 = e->fA;
                    q.x2 = e->fC;
                    q.z2 = e->fE;
                    q.x3 = e->f10;
                    q.z3 = e->f12;
                    if (func_80083d2c(&pt, &q) != 0) {
                        return e->f14;
                    }
                } else {
                    if (func_80083e14(&pt, &e->f4) != 0) {
                        return e->fC;
                    }
                }
            }
        }
    }
    return 0;
}
