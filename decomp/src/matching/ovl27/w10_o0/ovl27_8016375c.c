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
    u8 pad00[0x58];
    u16 f58;
    u16 f5A;
    u16 f5C;
} Part;

typedef struct Work Work;
struct Work {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    u16 f64;
    u16 f66;
    u16 f68;
    u8 pad6A[0x141];
    u8 f1AB;
    u8 pad1AC[0xA4];
    Work *f250;
    u8 pad254[0x62];
    u16 f2B6;
    u16 f2B8;
    u16 f2BA;
    u16 f2BC;
    u8 pad2BE[4];
    u16 f2C2;
};

extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern Part *ovl27_80163724(Work *, SVECTOR *, s32);

void ovl27_8016375c(Work *arg0, s32 arg1) {
    SVECTOR v1;
    SVECTOR v2;
    MATRIX mat;
    Work *parent;
    Part *part;

    parent = arg0->f250;
    part = ovl27_80163724(parent, &v1, arg0->f1AB - 1);
    arg0->f28 = v1.x;
    arg0->f2C = v1.y;
    arg0->f30 = v1.z;
    v1.x = parent->f64 + part->f58;
    v1.y = parent->f66 + part->f5A;
    v1.z = parent->f68 + part->f5C;
    func_80040e58(&v1, &mat);
    v2.x = arg0->f2B6;
    v2.y = arg0->f2B8;
    v2.z = arg0->f2BA;
    func_8004276c(&mat, &v2, &v1);
    arg0->f64 = parent->f64;
    arg0->f66 = parent->f66 + arg0->f2BC;
    arg0->f68 = parent->f68 + arg0->f2C2;
    if (arg1 != 0) {
        arg0->f64 += part->f58;
        arg0->f66 += part->f5A;
        arg0->f68 += part->f5C;
    }
}
