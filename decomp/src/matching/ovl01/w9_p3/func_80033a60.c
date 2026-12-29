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
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 f0;
    s16 f4;
    s16 f6;
} S_sp30;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fA;
} S_f14;

typedef struct {
    s16 f0;
    u16 f2;
    u8 pad4[4];
    s16 f8;
    s16 fA;
    s16 fC;
    u8 fE;
    u8 padF;
    s16 f10;
    u16 pad12;
    S_f14 *f14;
} S_arg0;

extern void func_80041454(s32, MATRIX *);
extern void func_8004276c(MATRIX *, S_sp30 *, SVECTOR *);
extern MATRIX D_800e9028;

void func_80033a60(S_arg0 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    MATRIX mtx;
    S_sp30 v1;
    SVECTOR v2;

    if (arg0 != NULL && arg0->fE != 0) {
        mtx = D_800e9028;
        func_80041454(arg2, &mtx);
        {
            s32 x = arg0->f0;
            u16 y = arg0->f2;
            v1.f0 = x;
            v1.f4 = y;
        }
        func_8004276c(&mtx, &v1, &v2);
        arg0->f10 = arg2;
        arg0->f8 = v2.vx + arg0->f14->f2;
        arg0->fA = arg1;
        arg0->fC = v2.vz + arg0->f14->fA;
        arg0->fE |= 4;
        if (arg3 != 0) {
            arg0->fE &= ~4;
        }
    }
}
