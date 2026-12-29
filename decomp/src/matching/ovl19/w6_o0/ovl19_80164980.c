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
    u8 pad0[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
} S_800c76b0;

extern s32 func_80040e58();
extern s32 func_8004276c();
extern S_800c76b0 D_800c76b0;
void ovl19_80164980(void *arg0, s16 arg1, s16 arg2) {
    SVECTOR sv;
    MATRIX mat;

    sv.vx = 0;
    sv.vy = arg2;
    sv.vz = 0;
    func_80040e58(&sv, &mat);
    sv.vx = arg1;
    sv.vy = 0;
    sv.vz = 0;
    func_8004276c(&mat, &sv, &sv);
    (*(s32 *)((s8 *)(arg0) + (0x28))) = sv.vx + D_800c76b0.unk19AA8;
    (*(s32 *)((s8 *)(arg0) + (0x30))) = sv.vz + D_800c76b0.unk19AB0;
}
