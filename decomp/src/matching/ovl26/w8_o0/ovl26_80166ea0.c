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
    u8 pad0[0x5A];
    u16 f5A;
    u8 pad1[0xD4];
    u16 f130;
    u8 pad2[0x46];
} Sub26;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad1[0x30];
    s16 f64;
    u16 f66;
    s16 f68;
    u8 pad2[0x1CA];
    Sub26 *f234;
    u8 pad3[0x25];
    u8 f25D;
    u8 pad4[0x6F];
    u8 f2CD;
} Work26;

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
void ovl26_80166ea0(Work26 *arg0, Work26 *arg1, s16 arg2) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    Sub26 *base;
    Sub26 *temp_a2;

    temp_a2 = &arg1->f234[arg1->f25D];
    sv1.vx = arg1->f64;
    sv1.vy = ((arg1->f66 + temp_a2->f5A) + temp_a2->f130 + (arg1->f2CD << 0xB)) & 0xFFF;
    sv1.vz = arg1->f68;
    func_80040e58(&sv1, &mat);
    sv2.vx = arg2;
    sv2.vz = 0;
    sv2.vy = 0;
    func_8004276c(&mat, &sv2, &sv1);
    arg0->f28 = arg1->f28 + sv1.vx;
    arg0->f30 = arg1->f30 + sv1.vz;
}
