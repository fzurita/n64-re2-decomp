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
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

extern void func_800416bc(MATRIX *, MATRIX *);
extern void func_800421b4(MATRIX *, VECTOR *, VECTOR *);
extern void func_8004226c(MATRIX *, MATRIX *, MATRIX *);

void func_80049ff8(MATRIX *arg0, MATRIX *arg1, MATRIX *arg2) {
    MATRIX mat;
    VECTOR v;

    func_800416bc(arg0, &mat);
    func_8004226c(&mat, arg1, arg2);
    v.vx = arg1->t[0] - arg0->t[0];
    v.vy = arg1->t[1] - arg0->t[1];
    v.vz = arg1->t[2] - arg0->t[2];
    func_800421b4(&mat, &v, &v);
    arg2->t[0] = v.vx;
    arg2->t[1] = v.vy;
    arg2->t[2] = v.vz;
}
