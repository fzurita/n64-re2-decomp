/* Merged Pure-C TU: ovl10/ovl10_mod_02 (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct { s16 a, b; } Elem19;
typedef struct { s32 hdr; Elem19 arr[4]; } Table19;
typedef struct { u8 pad[0x18290]; Table19 *ptr; } Global19;
typedef struct {
    u8 pad[0x14];
    u16 f14;
} Sub3C;
typedef struct {
    s16 f0;
    u16 f2;
    s16 f4;
    u8 pad6[0x28];
    s16 f2E;
    s32 f30;
    u8 pad34;
    u8 f35;
    u8 pad36[6];
    Sub3C *f3C;
} StructE700;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 f6;
    u8 pad7[3];
    u8 fA;
    u8 fB;
    u8 fC;
    u8 padD[0x19];
    u16 f26;
} Light;
typedef struct {
    u8 pad0[0x2C];
    Light *f2C;
} Sub1827C;
typedef struct {
    u8 pad0[0x1827C];
    Sub1827C *f1827C;
    u8 pad18280[0x17BC];
    u32 f19A3C;
    u8 pad19A40[0x7BBC];
    s16 f215FC;
} GlobalC76B0;
typedef struct {
    s16 f0;
    u16 f2;
    s16 f4;
    u8 pad6[0x28];
    s16 f2E;
    u8 pad30[5];
    u8 f35;
    s16 f36;
} State10;
typedef struct {
    u8 pad0[0x10F56];
    s16 f10F56;
} BigBuf;
typedef struct { u8 pad0[0x1827C]; void *f1827C; u8 pad1[0x215FC - 0x18280]; s16 f215FC; } S_c76b0;
typedef struct { u8 pad[0x27C]; void *f27C; } S_off;
typedef struct { u16 f0; u16 f2; s16 f4; } S_17e700;
typedef struct {
    u8 pad[0x19A3C];
    u32 unk19A3C;
} S_800c76b0;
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
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} S_e8e0;

extern Table19 ovl10_D_8017e740;
extern s32 ovl10_D_8017e900;
extern s16 ovl10_D_8017e702;
extern s16 D_800e9134;
extern u8 *D_800c52dc;
extern u16 D_800e1124;

extern void ovl10_8017e20c(s32);
extern s32 func_80025b0c(void);
extern s32 func_800274f8();
extern s32 func_8004cdd4();
extern s32 func_80075c9c();
extern s32 func_800408c0(s32);
extern s32 func_80040968(s32);
extern void func_800428e0(s32);
extern void func_80042d60(void *);
extern void func_80042dac(void *);
extern void func_800828ac(s32 *, s32 *);
extern s32 ovl10_8017c9ec();
extern s32 ovl10_8017ccec();
void ovl10_8017c664(void);
void ovl10_8017c8a0(void);

void ovl10_8017c234(void) {
    extern Global19 D_800c76b0;

    Table19 *p;
    s16 i;

    p = &ovl10_D_8017e740;
    for (i = 0; i < 4; i++) {
        p->arr[i].a = 0;
        p->arr[i].b = 0;
    }
    D_800c76b0.ptr = p;
}

void ovl10_8017c288(void) {
    extern StructE700 ovl10_D_8017e700;

    if (ovl10_D_8017e700.f35 == 0) {
        ovl10_8017e20c(0xC68);
        ovl10_D_8017e700.f35 = 1;
    }
    ovl10_8017c664();
    ovl10_D_8017e700.f4++;
    if (ovl10_D_8017e700.f4 > ovl10_D_8017e700.f3C->f14) {
        ovl10_D_8017e700.f30 = 0;
        ovl10_D_8017e700.f2E = 0;
        ovl10_D_8017e700.f0 = 0;
        ovl10_D_8017e700.f4 = 0;
        ovl10_D_8017e700.f2++;
    }
}

void ovl10_8017c31c(void) {
    extern void func_80026980(s32);
    extern void ovl10_8017c8f0(void);
    extern GlobalC76B0 D_800c76b0;
    extern State10 ovl10_D_8017e700;
    extern BigBuf *ovl10_D_8017e8e0;

    Light *s0 = &D_800c76b0.f1827C->f2C[D_800c76b0.f215FC];

    if (D_800c76b0.f19A3C & 0x100) {
        u16 t = ovl10_D_8017e700.f4;
        if ((u32)(t - 6) < 4U) {
            s0->fA = 255;
            s0->fB = 0;
            s0->fC = 0;
            s0->f26 = 20000;
        } else if ((u16)(t - 10) < 11U) {
            s0->fA -= 12;
            s0->fB += 13;
            s0->fC += 13;
            s0->f26 -= 1200;
        }
    }
    if (ovl10_D_8017e700.f4 == 0) {
        if ((D_800c76b0.f19A3C & 0x100) && ovl10_D_8017e700.f35 == 0) {
            ovl10_8017e20c(3176);
            ovl10_D_8017e700.f35 = 1;
        }
        ovl10_8017c8a0();
    }
    ovl10_D_8017e900 = func_80025b0c();
    func_80026980(0);
    ovl10_8017c8f0();
    ovl10_8017c664();
    if (++ovl10_D_8017e700.f4 == 170) {
        ovl10_D_8017e700.f0 = 10;
        ovl10_D_8017e700.f36 = 2;
        ovl10_D_8017e700.f2E = 16;
        ovl10_D_8017e700.f4 = 0;
        ovl10_D_8017e700.f2++;
    }
    ovl10_D_8017e8e0->f10F56 = 1;
    s0->f4 = 60;
    s0->f5 = 60;
    s0->f6 = 60;
}

void ovl10_8017c4f0(void) {
    extern s32 ovl10_8017c8f0();
    extern S_c76b0 D_800c76b0;
    extern S_17e700 ovl10_D_8017e700;

    u8 *p;
    u8 *q;
    s16 idx;
    u32 var_a1;
    u32 off;
    idx = D_800c76b0.f215FC;
    off = 0x18000;
    q = (u8 *)((S_off *)((u8 *)&D_800c76b0 + off))->f27C;
    q = *(u8 **)(q + 0x2C);
    p = (idx * 0x28) + q;
    ovl10_8017c8f0(idx);
    ovl10_8017c664();
    if (++ovl10_D_8017e700.f4 == 0x6E) {
        func_800274f8(0x200, 0x200, 7, 3);
    }
    if (ovl10_D_8017e700.f4 >= 0xA3) {
        ovl10_D_8017e700.f2 += 1;
    }
    var_a1 = *(u16 *)(p + 0x22);
    p[4] -= (p[4] != 0);
    p[5] -= (p[5] != 0);
    p[6] -= (p[6] != 0);
    if (var_a1 >= 0x65U) {
        var_a1 -= 0x64;
    }
    *(u16 *)(p + 0x22) = var_a1;
    if (((u32)p << 1) & 1U) {
        u32 d0 = p[0], d1 = p[1], d2 = p[2];
        off = p[3];
        p[0] = d0 + d1 + d2 + off;
    }
}

void ovl10_8017c5f0(void) {
    extern s32 func_80026980();
    extern S_800c76b0 D_800c76b0;

    ovl10_D_8017e702 = 0;
    D_800c76b0.unk19A3C &= ~0x100;
    D_800c76b0.unk19A3C &= ~0x00100000;
    D_800c76b0.unk19A3C &= ~0x40000000;
    func_80026980(ovl10_D_8017e900);
    func_80075c9c();
    func_8004cdd4();
}

void ovl10_8017c664(void) {
    extern GState D_800c76b0;
    extern Ovl10Work ovl10_D_8017e700;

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

void ovl10_8017c8a0(void) {
    extern S_e8e0 *ovl10_D_8017e8e0;

    D_800e1124 = 0x1F15;
    ovl10_D_8017e8e0 = (S_e8e0 *)(D_800c52dc + 0x47A60);
    ovl10_D_8017e8e0->f0 = 0;
    ovl10_D_8017e8e0->f6 = 0;
    ovl10_8017c9ec();
    ovl10_8017ccec();
}
