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
    u16 vx;
    u16 vy;
    u16 vz;
} SVECTOR;

typedef struct {
    u8 pad0[0x2A];
    u16 f2A;
    u8 pad2C[2];
    u16 f2E;
    u8 pad30[2];
    u16 f32;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x198];
    u16 f200;
    u16 f202;
    u16 f204;
} Obj331fc;

typedef struct {
    u8 pad0[0x18288];
    Obj331fc *f18288;
} GlobalC76B0;

extern void func_80033404(SVECTOR *, s32, s32, s32);
extern void func_80041454(s32, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern GlobalC76B0 D_800c76b0;
extern MATRIX D_800e9028;

void func_800331fc(Obj331fc *arg0, s32 arg1, s32 arg2, s32 arg3) {
    MATRIX mat;
    SVECTOR sv;
    Obj331fc *p = D_800c76b0.f18288;

    func_80033404(&sv, arg3, arg1, arg2);
    mat = D_800e9028;
    func_80041454(p->f66, &mat);
    func_8004276c(&mat, &sv, &sv);
    p->f200 = p->f2A - sv.vx;
    p->f202 = p->f2E - sv.vy;
    p->f204 = p->f32 - sv.vz;
    arg0->f200 = p->f200;
    arg0->f202 = p->f202;
    arg0->f204 = p->f204;
}
