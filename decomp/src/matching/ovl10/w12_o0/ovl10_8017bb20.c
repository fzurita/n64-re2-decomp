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
    u8 pad0[8];
    u8 f08;
    u8 pad9[0x1A1];
    u16 f1AA;
    u8 pad1AC[0x88];
    Part *f234;
} Work;

typedef struct {
    u8 pad0[0x19AE6];
    u16 f19AE6;
    u8 pad19AE8[0x1CC];
    Part *f19CB4;
    u8 pad19CB8[0x18];
    Work *f19CD0;
    u8 pad19CD4[0x68];
    Work *f19D3C;
} GState;

typedef struct {
    s32 f00;
    s32 f04;
    u16 f08;
    u16 f0A;
    u16 f0C;
    u16 f0E;
    u16 f10;
    s16 f12;
    u16 pad14;
    s16 f16;
    s16 f18;
    u16 pad1A;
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
    s16 f02;
    s16 f04;
    s16 f06;
    CamWork cam;
    u8 pad24[4];
    s32 f28;
    u16 f2C;
    u16 f2E;
    s32 f30;
    u8 f34;
    u8 pad35;
    s16 f36;
    u8 pad38[4];
    CutData *f3C;
} Ovl10Work;

extern u8 func_80033144(void *, Work *);
extern void ovl10_8017be6c(void);
extern void ovl10_8017c168(void);
extern void ovl10_8017c234(void);
extern void ovl10_8017c664(void);
extern GState D_800c76b0;
extern s32 D_800e1130;
extern CutData ovl10_D_8017e530[];
extern u8 ovl10_D_8017e6d4[];
extern Ovl10Work ovl10_D_8017e700;

void ovl10_8017bb20(void) {
    s8 idx = 0xE;
    u8 c;
    CutData *cd;
    Matrix *m;

    ovl10_D_8017e700.f04 = 0;
    ovl10_D_8017e700.f2E = 0;
    c = D_800c76b0.f19CD0->f08;
    if (c == 0x34 && !(D_800c76b0.f19CD0->f1AA & 1)) {
        c = 0x33;
    }
    if (c == 0x39) {
        c = 0x2E;
    }
    while (ovl10_D_8017e6d4[idx] != c && idx > 0) {
        idx--;
    }
    cd = &ovl10_D_8017e530[idx];
    ovl10_D_8017e700.f3C = cd;
    ovl10_D_8017e700.f28 = cd->f00;
    ovl10_D_8017e700.f30 = cd->f04;
    ovl10_D_8017e700.f2C = D_800c76b0.f19AE6 & 0xFFF;
    if (func_80033144(&D_800e1130, D_800c76b0.f19CD0)) {
        ovl10_D_8017e700.f2C += cd->f0C;
        ovl10_D_8017e700.f2E = cd->f0A;
    } else {
        ovl10_D_8017e700.f2C += cd->f10;
        ovl10_D_8017e700.f2E = cd->f0E;
    }
    switch (cd->f16) {
    case 0:
        if (!(ovl10_D_8017e700.f34 & 1)) {
            m = &D_800c76b0.f19CB4[cd->f18].mat;
        } else {
            m = &D_800c76b0.f19D3C->f234[cd->f18].mat;
        }
        break;
    case 1:
        m = &D_800c76b0.f19CD0->f234[cd->f18].mat;
        break;
    }
    {
        CamWork *cam = &ovl10_D_8017e700.cam;
        cam->f08 = m->f18 + cd->f12;
        ovl10_D_8017e700.f00 = cd->f08;
        ovl10_D_8017e700.f36 = 0;
        cam->f10 = m->f14;
        cam->f18 = m->f1C;
        cam->f14 = m->f18 - 0x12C;
    }
    ovl10_8017c234();
    ovl10_8017be6c();
    ovl10_8017c168();
    ovl10_8017c664();
}
