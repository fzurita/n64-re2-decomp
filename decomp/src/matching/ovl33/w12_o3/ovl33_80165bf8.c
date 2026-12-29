#include "common.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x2C];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work;

typedef struct {
    u8 pad0[0x4];
    u32 f04_w;
    u8 pad8[0x20];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } f28;
    s32 f2C;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } f30;
} Work2;

typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } x;
    s32 y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x2C];
    s32 f218;
    u8 pad21C[0x40];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} EWork;

typedef struct {
    u8 pad0[0x19D40];
    EWork *f19D40;
} GState;

extern s16 func_80032d14(s16, s16, s16, s16);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, s16 *);
extern void func_80077adc(s32, void *);
extern s32 func_80089d54(EWork *, s32, s32, s32);
extern GState D_800c76b0;

void ovl33_80165bf8(EWork *arg0) {
    MATRIX mtx;
    SVECTOR sv;

    switch (arg0->state.b.b2) {
    case 0:
        arg0->state.b.b2 = 1;
        arg0->f1E8 = (((arg0->state.b.b1 & 1) + 3) << 24) + 0x300;
        arg0->f26F |= 0x80;
        func_80077adc((((arg0->state.b.b1 & 1) + 1) << 16) | 0x04000001, &arg0->x.l);
        arg0->f25C |= 0x12;
        sv.vy = func_80032d14(arg0->x.s.lo, arg0->z.s.lo, D_800c76b0.f19D40->x.s.lo, D_800c76b0.f19D40->z.s.lo);
        sv.vx = 0;
        sv.vz = 0;
        func_80040e58(&sv, &mtx);
        sv.vx = 0x320;
        sv.vy = 0;
        func_8004276c(&mtx, &sv, &arg0->f1E0);
    case 1:
        arg0->state.b.b2 += func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x200);
        arg0->x.l += arg0->f1E0;
        arg0->z.l += arg0->f1E4;
        arg0->f1E0 >>= 1;
        arg0->f1E4 >>= 1;
        break;
    case 2:
        arg0->state.w = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= ~0x12;
        break;
    }
}
