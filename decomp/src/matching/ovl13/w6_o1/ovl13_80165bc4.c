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
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    s16 f64;
    u8 pad66[0x1CE];
    u8 *f234;
} Obj_ovl13_80165bc4;

extern void func_80040e58(void *, MATRIX *);
extern void func_800424ec(MATRIX *, void *, MATRIX *);

void ovl13_80165bc4(Obj_ovl13_80165bc4 *arg0) {
    MATRIX mat;
    MATRIX *m = &arg0->f14;
    u8 *base = arg0->f234;

    func_80040e58(&arg0->f64, m);
    func_800424ec(m, base + 8, &mat);
    func_800424ec(&mat, base + 0x1030, &mat);
    *(s32 *)((u8 *)arg0 + 0x28) -= mat.t[0] - *(s32 *)(base + 0x1074);
    *(s32 *)((u8 *)arg0 + 0x30) -= mat.t[2] - *(s32 *)(base + 0x107C);
}
