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
    u8 pad00[8];
    MATRIX mat;
    u8 pad28[0x24];
    s32 f4C;
    s32 pad50;
    s32 f54;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad00[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    u8 f64[0x17C];
    s16 f1E0;
    u8 pad1E2[0x52];
    Part *f234;
} Work;

extern s16 func_80040bb4(s32);
extern void func_80040e58(void *, MATRIX *);
extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);

void ovl31_8016aa20(Work *arg0, s32 arg1, s32 arg2) {
    MATRIX mat;
    Part *p;

    p = arg0->f234;
    func_80040e58(arg0->f64, &arg0->f14);
    func_800424ec(&arg0->f14, &p[0].mat, &mat);
    func_800424ec(&mat, &p[9].mat, &mat);
    func_800424ec(&mat, &p[10].mat, &mat);
    if (arg2 == 0) {
        p = &p[19];
        func_800424ec(&mat, &p[-4].mat, &mat);
    } else {
        p = &p[14];
    }
    func_800424ec(&mat, &p[-3].mat, &mat);
    func_800424ec(&mat, &p[-2].mat, &mat);
    func_800424ec(&mat, &p[-1].mat, &mat);
    func_800424ec(&mat, &p[0].mat, &mat);
    if (arg1 == 0) {
        arg0->f14.t[0] -= (mat.t[0] - p->f4C);
        arg0->f14.t[2] -= (mat.t[2] - p->f54);
    } else {
        s32 dx = mat.t[0] - p->f4C;
        s32 dz = mat.t[2] - p->f54;
        arg0->f1E0 = func_80040bb4(dx * dx + dz * dz);
    }
}
