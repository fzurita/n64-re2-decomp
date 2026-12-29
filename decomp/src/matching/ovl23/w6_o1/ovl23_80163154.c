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
    u8 pad0[0x28];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x1AC];
    u8 f1E0;
} Obj_ovl23_80163154;

extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, void *, SVECTOR *);

void ovl23_80163154(Obj_ovl23_80163154 *arg0, s16 arg1) {
    SVECTOR vec;
    MATRIX mat;

    vec.y = arg1;
    vec.x = 0;
    vec.z = 0;
    func_80040e58(&vec, &mat);
    func_8004276c(&mat, &arg0->f1E0, &vec);
    arg0->f28 += vec.x;
    arg0->f30 += vec.z;
}
