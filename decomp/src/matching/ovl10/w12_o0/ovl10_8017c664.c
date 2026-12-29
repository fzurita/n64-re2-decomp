#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    s32 f1C;
} Matrix;

typedef struct {
    u8 pad0[0x38];
    Matrix mat;
    u8 pad58[0x120];
} Part;

typedef struct {
    u8 pad0[0x234];
    Part *f234;
} Work;

typedef struct {
    u8 pad0[0x19CB4];
    Part *f19CB4;
    u8 pad19CB8[0x18];
    Work *f19CD0;
    u8 pad19CD4[0x68];
    Work *f19D3C;
} GState;

typedef struct {
    u8 pad0[0x16];
    s16 f16;
    s16 f18;
} CutData;

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
} CamWork;

typedef struct {
    s16 f00;
    u8 pad02[6];
    CamWork cam;
    u8 pad24[4];
    s32 f28;
    s16 f2C;
    u16 f2E;
    s32 f30;
    u8 f34;
    u8 pad35;
    u16 f36;
    u8 pad38[4];
    CutData *f3C;
} Ovl10Work;

extern s32 func_800408c0(s32);
extern s32 func_80040968(s32);
extern void func_800428e0(s32);
extern void func_80042d60(void *);
extern void func_80042dac(void *);
extern void func_800828ac(s32 *, s32 *);
extern GState D_800c76b0;
extern s16 D_800e9134;
extern Ovl10Work ovl10_D_8017e700;

void ovl10_8017c664(void) {
    Ovl10Work *w = &ovl10_D_8017e700;
    CutData *cd = w->f3C;
    CamWork *cam = &w->cam;
    Matrix *m;
    s32 y;

    w->f28 -= w->f30;
    switch (cd->f16) {
    case 0:
        if (!(w->f34 & 1)) {
            m = &D_800c76b0.f19CB4[cd->f18].mat;
        } else {
            m = &D_800c76b0.f19D3C->f234[cd->f18].mat;
        }
        break;
    case 1:
        m = &D_800c76b0.f19CD0->f234[cd->f18].mat;
        break;
    }
    cam->f08 -= w->f00;
    w->f00 += w->f36;
    cam->f04 = m->f14 + ((w->f28 * func_800408c0(w->f2C)) >> 12);
    cam->f0C = m->f1C - ((w->f28 * func_80040968(w->f2C)) >> 12);
    w->f2C = (w->f2C - w->f2E) & 0xFFF;
    cam->f10 += (m->f14 - cam->f10) / 30;
    cam->f18 += (m->f1C - cam->f18) / 30;
    y = cam->f14 + 0x12C;
    cam->f14 += (m->f18 - y) / 5;
    func_800828ac(&cam->f04, &cam->f10);
    func_800428e0(0xD0);
    func_80042d60(&D_800e9134);
    func_80042dac(&D_800e9134);
}
