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
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;

extern s32 func_80040e58();
extern s32 func_8004276c();
void ovl31_8016b9c8(s32 arg0, s16 arg1, s32 arg2) {
    SVECTOR sv;
    MATRIX mat;

    sv.vy = arg1;
    sv.vx = 0;
    sv.vz = 0;
    func_80040e58(&sv, &mat);
    func_8004276c(&mat, arg2, arg0 + 0x1E0);
}
