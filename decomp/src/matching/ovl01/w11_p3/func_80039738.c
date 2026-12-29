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
} SVEC3;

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
} VECTOR;

typedef struct {
    u8 pad0[0x18];
    u16 f18;
    u8 pad1A[8];
    s16 f22;
    SVECTOR f24;
    SVECTOR f2C;
    SVEC3 f34;
    u8 pad3A[2];
    SVEC3 f3C;
    u8 pad42[0xA];
    MATRIX f4C;
    MATRIX *f6C;
} S_800ebb94;

extern void func_80041454(s16, MATRIX *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);
extern MATRIX D_800e9028;
extern S_800ebb94 *D_800ebb94;

void func_80039738(void) {
    MATRIX mtx;
    SVECTOR sv;
    VECTOR v;

    if (D_800ebb94->f18 & 0x800) {
        D_800ebb94->f4C = *D_800ebb94->f6C;
    }
    mtx = D_800e9028;
    *(s32 *)&D_800ebb94->f3C = *(s32 *)&D_800ebb94->f34;
    D_800ebb94->f3C.vz = D_800ebb94->f34.vz;
    if (D_800ebb94->f18 & 0x400) {
        func_80042824(&mtx, &D_800ebb94->f24, &v);
        sv.vx = v.vx + D_800ebb94->f2C.vx;
        sv.vy = v.vy + D_800ebb94->f2C.vy;
        sv.vz = v.vz + D_800ebb94->f2C.vz;
        func_80042824(&D_800ebb94->f4C, &sv, &v);
        D_800ebb94->f34.vx = D_800ebb94->f4C.t[0] + v.vx;
        D_800ebb94->f34.vy = D_800ebb94->f4C.t[1] + v.vy;
        D_800ebb94->f34.vz = D_800ebb94->f4C.t[2] + v.vz;
    } else {
        func_80041454(D_800ebb94->f22, &mtx);
        func_80042824(&mtx, &D_800ebb94->f24, &v);
        D_800ebb94->f34.vx = v.vx;
        D_800ebb94->f34.vy = v.vy;
        D_800ebb94->f34.vz = v.vz;
        func_80042824(&D_800ebb94->f4C, &D_800ebb94->f2C, &v);
        D_800ebb94->f34.vx += D_800ebb94->f4C.t[0] + v.vx;
        D_800ebb94->f34.vy += D_800ebb94->f4C.t[1] + v.vy;
        D_800ebb94->f34.vz += D_800ebb94->f4C.t[2] + v.vz;
    }
}
