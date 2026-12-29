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
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

extern s16 func_80040a58(s32, s32);
extern s32 func_80040c04(s32);
extern void func_80040cf4(MATRIX *, MATRIX *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_800416bc(MATRIX *, MATRIX *);
extern void func_80041a28(MATRIX *, MATRIX *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);

void func_800838c0(VECTOR *arg0, SVECTOR *arg1, MATRIX *arg2, SVECTOR *arg3) {
    MATRIX m1;
    MATRIX m2;
    SVECTOR sv;
    VECTOR v;
    s16 a, b, c;
    s32 d;

    m1.t[0] = arg0->vx;
    m1.t[1] = arg0->vy;
    m1.t[2] = arg0->vz;
    func_80040e58(arg3, &m1);
    func_80040cf4(&m1, arg2);
    func_80041a28(arg2, arg2);
    a = arg2->m[0][2];
    b = arg2->m[1][2];
    c = arg2->m[2][2];
    d = a * a;
    d += b * b;
    d += c * c;
    d = (a << 12) / (d / 4096);
    arg1->vx = func_80040a58(-b, c);
    arg1->vy = func_80040a58(d, func_80040c04(4096 - (d * d) / 4096));
    arg1->vz = 0;
    m1.t[0] = 0;
    m1.t[1] = 0;
    m1.t[2] = 0;
    func_80040e58(arg1, &m1);
    func_800416bc(&m1, &m2);
    sv.vx = arg2->m[0][0];
    sv.vy = arg2->m[1][0];
    sv.vz = arg2->m[2][0];
    func_80042824(&m2, &sv, &v);
    arg1->vz = func_80040a58(v.vy, v.vx);
}
