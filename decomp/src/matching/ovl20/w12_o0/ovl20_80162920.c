#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    SVECTOR rot;
    u8 pad6A[0x1F4];
    s16 f25E;
    u8 pad260[0x2C];
    u32 f28C;
    u8 pad290[0x24];
    u16 f2B4;
    u16 f2B6;
    u8 f2B8;
    u8 f2B9;
} Work;

typedef struct {
    u8 pad0[0x19A76];
    u8 f19A76;
    u8 pad19A77[0x31];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x23B];
    u8 f19CEF;
} GState;

extern s16 func_80032e74(Work *, s32, s32, s32);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);
extern s32 func_800667d4(VECTOR *, s32, s32, s32);
extern GState D_800c76b0;

void ovl20_80162920(Work *arg0) {
    SVECTOR sp10;
    VECTOR sp18;
    MATRIX sp28;
    u32 dist = arg0->f28C;
    s16 d1 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x4C8);
    s16 d2 = func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x338);

    if (func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x400) != 0) {
        arg0->f2B6++;
    }
    if (arg0->f2B8 != 0) {
        arg0->f2B8--;
    }
    if (d1 != 0 && dist < 0x1770U && arg0->f2B6 >= 0x3DU) {
        arg0->f04 = 0x01020000;
    }
    func_80040e58(&arg0->rot, &sp28);
    sp10.vx = 0x7D0;
    sp10.vy = 0;
    sp10.vz = 0;
    func_80042824(&sp28, &sp10, &sp18);
    sp18.vx += arg0->f28;
    sp18.vz += arg0->f30;
    if (D_800c76b0.f19A76 < 5U && arg0->f2B4 == 0 && func_800667d4(&sp18, 0x190, 1 << (s16)(arg0->f25E / -1800), 0x400) == 0) {
        arg0->f04 = 0x01060000;
    }
    if (d2 == 0 && dist < 0xDACU && D_800c76b0.f19CEF == 0 && arg0->f2B9 == 0) {
        arg0->f04 = 0x01030000;
    }
    if (d2 == 0 && dist < 0x7D0U) {
        arg0->f04 = 0x01090000;
    }
}
