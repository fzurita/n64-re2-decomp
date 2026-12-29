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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s16 x;
    s16 z;
} Pair16;

typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} Work;

typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState;

extern s16 func_80032d14(s16, s16, s16, s16);
extern s32 func_80040bb4(s32);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);
extern s32 func_800667d4(VECTOR *, s32, s32, s32);
extern GState D_800c76b0;
extern Pair16 ovl31_D_8016c28c[];

s32 ovl31_8016bdc4(Work *arg0, SVECTOR *arg1, s16 arg2, u16 arg3) {
    SVECTOR sv;
    MATRIX m;
    VECTOR v;
    s16 i;
    s32 dx, dz;

    sv.vy = func_80032d14(D_800c76b0.f19AA8, D_800c76b0.f19AB0, arg0->f28, arg0->f30);
    sv.vx = 0;
    sv.vz = 0;
    func_80040e58(&sv, &m);
    sv.vx = arg2;
    sv.vy = 0;
    func_80042824(&m, &sv, &v);
    v.vx += D_800c76b0.f19AA8;
    v.vz += D_800c76b0.f19AB0;
    if (arg3 != 0) {
        if (func_800667d4(&v, 0x578, 1, 0x500) != 0) {
            for (i = 0; i < 9; i++) {
                v.vx = D_800c76b0.f19AA8 + ovl31_D_8016c28c[i].x;
                v.vz = D_800c76b0.f19AB0 + ovl31_D_8016c28c[i].z;
                if (func_800667d4(&v, 0x578, 1, 0x500) == 0) {
                    break;
                }
            }
        }
    }
    dx = v.vx - arg0->f28;
    dz = v.vz - arg0->f30;
    arg1->vx = v.vx;
    arg1->vz = v.vz;
    return func_80040bb4(dx * dx + dz * dz);
}
