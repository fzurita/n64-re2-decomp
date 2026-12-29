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

extern s32 func_80040e58();
extern s32 func_8004276c();

void ovl17_80166cbc(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    SVECTOR sv;
    MATRIX mat;

    sv.vx = *(u16 *)((s8 *)arg0 + 0x64) + arg1;
    sv.vy = *(u16 *)((s8 *)arg0 + 0x66) + arg2;
    sv.vz = *(u16 *)((s8 *)arg0 + 0x68) + arg3;
    func_80040e58(&sv, &mat);
    func_8004276c(&mat, (s8 *)arg0 + 0x1E0, &sv);
    *(s32 *)((s8 *)arg0 + 0x28) += sv.vx;
    *(s32 *)((s8 *)arg0 + 0x2C) += sv.vy;
    *(s32 *)((s8 *)arg0 + 0x30) += sv.vz;
}
