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
    s16 x, y, z, pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad00[0x38];
    u8 f38[0x16];
    u16 f4E;
    u16 pad50;
    u16 f52;
    u16 pad54;
    u16 f56;
} Part;

typedef struct {
    u8 pad00[0x28];
    u8 f28[0x3C];
    u16 f64;
    u16 f66;
    u16 f68;
    u8 pad6A[0x1CA];
    Part *f234;
} Work;

extern void func_80037780(s32, s16, void *, SVECTOR *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80069f1c(void *, s32, s32, s32);
extern s32 D_800e9028;

void ovl17_801671ec(Work *arg0, s32 arg1, s16 arg2) {
    SVECTOR v1;
    SVECTOR v2;
    MATRIX mat;
    Part *p;

    p = arg0->f234;
    func_80069f1c(arg0->f28, 0x64, 0x400, 0);
    if (!(arg1 & 0x80)) {
        v1.x = 0x3E8;
        v1.y = 0;
        v1.z = -0x64;
        func_80037780((arg1 << 16) | 0x1D001000, arg2, p->f38, &v1);
    } else {
        v1.x = arg0->f64;
        v1.y = arg0->f66;
        v1.z = arg0->f68;
        func_80040e58(&v1, &mat);
        v2.x = 0x3E8;
        v2.y = 0;
        v2.z = -0x64;
        func_8004276c(&mat, &v2, &v1);
        v1.x += p->f4E;
        v1.y += p->f52;
        v1.z += p->f56;
        func_80037780(((arg1 & 0x7F) << 16) | 0x1D001000, arg2, &D_800e9028, &v1);
    }
}
