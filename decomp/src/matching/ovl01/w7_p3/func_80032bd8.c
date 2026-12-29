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
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x32];
    u16 ry;
    u16 rz;
    u8 pad6A[0x176];
    SVECTOR f1E0;
} S_arg0;

extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);

void func_80032bd8(S_arg0 *arg0, s32 arg1, s32 arg2) {
    SVECTOR rot;
    MATRIX mat;

    rot.vx = 0;
    rot.vy = arg0->ry + arg1;
    rot.vz = arg0->rz + arg2;
    func_80040e58(&rot, &mat);
    func_8004276c(&mat, &arg0->f1E0, &rot);
    arg0->x += rot.vx;
    arg0->y += rot.vy;
    arg0->z += rot.vz;
}
