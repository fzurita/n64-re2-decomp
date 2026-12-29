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
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x32];
    s16 ry;
    u8 pad68[0x198];
    s16 ox;
    s16 oy;
    s16 oz;
} S_arg0;

extern void func_80033404(SVECTOR *, s32, s32, s32);
extern void func_80041454(s32, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern MATRIX D_800e9028;

void func_8003331c(S_arg0 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    MATRIX mat;
    SVECTOR vec;

    func_80033404(&vec, arg3, arg1, arg2);
    mat = D_800e9028;
    func_80041454(arg0->ry, &mat);
    func_8004276c(&mat, &vec, &vec);
    arg0->x = arg0->ox + vec.vx;
    arg0->y = arg0->oy + vec.vy;
    arg0->z = arg0->oz + vec.vz;
}
