#include "common.h"

typedef struct {
    u8 b[15];
} Arr15;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
} Sub120;

typedef struct Part28 {
    u32 f00;
    u8 pad04[4];
    u8 f08[0x14];
    s32 f1C;
    s32 f20;
    s32 f24;
    u8 pad28[0x10];
    u8 f38[0x14];
    s32 f4C;
    u8 pad50[8];
    SVECTOR f58;
    u8 pad60[4];
    void *f64;
    u8 pad68[0x40];
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    u8 padB8[0xC];
    s16 fC4;
    s16 fC6;
    s32 fC8;
    s32 fCC;
    u8 padD0[0x50];
    Sub120 *f120;
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[2];
    struct Part28 *f12C;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part28;

typedef struct {
    u8 pad0[0xE];
    s8 f0E;
} Sub208;

typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 f08;
    u8 pad09[0x123];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0x3C];
    u32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x13];
    s8 f207;
    Sub208 *f208;
    u8 pad20C[0x28];
    Part28 *f234;
    u8 pad238[0x24];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E;
    s8 f26F;
    u8 pad270[0xA];
    s16 f27A;
    u8 pad27C[8];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    s8 f2B4;
    s8 f2B5;
    s8 f2B6;
    u8 pad2B7;
    s16 f2B8;
    s8 f2BA;
    u8 pad2BB;
    s8 f2BC;
    s8 f2BD;
    u8 pad2BE[5];
    s8 f2C3;
    u8 pad2C4[4];
    s8 f2C8;
} Work28;

typedef struct {
    u8 pad0[0x18298];
    void *f18298[0x40];
    void *f18398[0x40];
    u8 pad18498[0x15A4];
    u32 f19A3C;
    u8 pad19A40[0x300];
    Work28 *f19D40;
} GameState;

extern void func_800339dc(Sub208 **, s32, s32, s32, void *);
extern void func_80040e58(SVECTOR *, void *);
extern void func_80066288(Work28 *, Part28 *);
extern void func_80066554(Work28 *, Part28 *);
extern void func_80089d54(Work28 *, s32, s32, s32);
extern void ovl28_80167e68(void);
extern void ovl28_8016816c(void);

extern Arr15 ovl28_D_80168d60;
extern GameState D_800c76b0;
extern s8 ovl28_D_80168f44;
extern s8 ovl28_D_80168f45;
extern s16 ovl28_D_80168f46;
extern s16 ovl28_D_80168f48;
extern u16 ovl28_D_80168f4a;
extern u16 ovl28_D_80168f4c;
extern s8 ovl28_D_80168f4e;
extern s8 ovl28_D_80168f4f;

void ovl28_80161f88(Work28 *arg0, s32 arg1, s32 arg2) {
    s32 pad_sp[2];
    Arr15 arr = ovl28_D_80168d60;
    Part28 *p;
    Part28 *p2;
    s32 i;
    s32 tmp32;

    arg0->f04.w = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    arg0->f1F2 = 500;
    if (D_800c76b0.f19A3C & 0x20) {
        arg0->f1F2 = 400;
    }
    arg0->f1ED = -0x7E;
    arg0->f1EE = -0x7E;
    arg0->f1EF = -0x7E;
    arg0->f25D = 3;
    arg0->f25C = 0;

    p = &arg0->f234[3];
    p->f134 = 0x20;
    p->f136 = 0x20;
    p->f138 = 0x264;
    p->f13A = 0x138;
    p->f130 = 0;
    p->f132 = 0;

    arg0->f2B4 = 0;
    arg0->f2B5 = 0;
    arg0->f2B6 = 0;
    arg0->f2BA = 0;
    arg0->f2BC = 0;
    arg0->f2BD = 0;
    arg0->f2C3 = 0;
    arg0->f2C8 = 0;

    ovl28_D_80168f44 = 0;
    ovl28_D_80168f45 = 0;
    ovl28_D_80168f46 = 0;
    ovl28_D_80168f48 = 0;
    ovl28_D_80168f4a = 0;
    ovl28_D_80168f4c = 0;
    ovl28_D_80168f4e = 0;
    ovl28_D_80168f4f = 0;

    arg0->f134 = -1500;
    arg0->f2B8 = 0;
    arg0->f284 = 1;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f136 = 800;
    arg0->f13A = 1500;
    arg0->f138 = 800;
    arg0->f12C = 800;
    arg0->f12E = 800;
    arg0->f28A = 500;
    arg0->f1E8 = 0;
    arg0->f00 |= 0x0C000000;
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_800339dc(&arg0->f208, 0, 0x02BC0320, 0, &arg0->f234[0].f4C);
    D_800c76b0.f18298[arg0->f08 - 0x10] = (void *)ovl28_80167e68;
    D_800c76b0.f18398[arg0->f08 - 0x10] = (void *)ovl28_8016816c;

    arg0->f00 |= 4;
    arg0->f234[16].f00 |= 0x4000;

    {
        Part28 *base = arg0->f234;
        p = &base[17];
        p2 = &base[6];
        p->f00 = 0;
        p->f64 = base[6].f38;
        p->f20 = 0x86;
        p->f24 = 0x1E;
        p->f12C = p2;
        p->f1C = 0xC;
        p->f58.vx = -200;
        p->f58.vy = 0;
        p->f58.vz = 0;
        func_80040e58(&p->f58, p->f08);
    }
    arg0->f234[18].f00 = 0;

    if ((arg0->f1AA & 0xFFF) == 1) {
        arg0->f04.b.b1 = 1;
        return;
    }
    if ((arg0->f1AA & 0xFFF) == 3) {
        arg0->f04.b.b1 = 0xC;
        arg0->f1AA &= 0xF000;
        return;
    }

    arg0->f04.b.b1 = 0xA;
    arg0->f27A = 0xEB8;
    arg0->f1AA |= 0x4000;

    p = &arg0->f234[1];
    p->f120->f0C = 0x1000;
    func_80066288(arg0, p);

    p = &arg0->f234[2];
    p->f120->f0C = 0x1000;
    func_80066288(arg0, p);

    p = &arg0->f234[4];
    p->f120->f0C = 0x1000;
    p->f120->f10 = 0;
    func_80066288(arg0, p);
    func_80066554(arg0, p);

    p = &arg0->f234[5];
    p->f120->f0C = 0x1000;
    func_80066288(arg0, p);

    p = arg0->f234;
    i = 16;
    do {
        p->f00 |= 0x400;
        p->f124 = 0xC28;
        p->f126 = 0xEB8;
        p->f128 = 0xC28;
        p++;
    } while (--i);

    arg0->f234[1].f00 &= ~0x400;
    arg0->f234[2].f00 &= ~0x400;
    arg0->f234[4].f00 &= ~0x400;
    arg0->f234[5].f00 &= ~0x400;
    arg0->f234[6].f00 &= ~0x400;

    p = &arg0->f234[16];
    p->f00 |= 0x4000;
    p2 = &arg0->f234[6];

    tmp32 = p->fA8; p->fA8 = p2->fA8; p2->fA8 = tmp32;
    tmp32 = p->fAC; p->fAC = p2->fAC; p2->fAC = tmp32;
    tmp32 = p->fB0; p->fB0 = p2->fB0; p2->fB0 = tmp32;
    tmp32 = p->fB4; p->fB4 = p2->fB4; p2->fB4 = tmp32;
    tmp32 = p->fC4; p->fC4 = p2->fC4; p2->fC4 = tmp32;
    tmp32 = p->fC6; p->fC6 = p2->fC6; p2->fC6 = tmp32;
    tmp32 = p->fCC; p->fCC = p2->fCC; p2->fCC = tmp32;
    tmp32 = p->fC8; p->fC8 = p2->fC8; p2->fC8 = tmp32;

    if (D_800c76b0.f19D40->f00 != 0) {
        Part28 *base = D_800c76b0.f19D40->f234;
        p = &arg0->f234[18];
        p2 = &base[8];
        p->f64 = base[8].f38;
        p->f1C = 0xEB;
        p->f12C = p2;
        p->f20 = -0xB7;
        p->f24 = 0;
        if (D_800c76b0.f19D40->f08 == 0x44) {
            p->f1C = 0xF6;
            p->f20 = -0xFB;
            p->f24 = 0;
        }
    }

    if ((arg0->f1AA & 0xFFF) == 2) {
        p = &arg0->f234[17];
        p->f00 = 1;
        arg0->f04.b.b1 = 0xB;
        p->f00 |= 0x400;
        p->f124 = 0x1000;
        p->f126 = 0x1000;
        p->f128 = 0;

        p = &arg0->f234[18];
        p->f00 = 0x4401;
        p->f124 = 0x1000;
        p->f126 = 0x1000;
        p->f128 = 0x1000;
        arg0->f207 = 0;
        p->f120->f0C = 0;
        p->f120->f10 = 0x1000;
        arg0->f1E8 = 0x14000000;
        arg0->f1AA |= 0x4000;
        func_80089d54(arg0, arg1, arg2, 0x100);
    }

    if ((arg0->f1AA & 0xFFF) == 5) {
        p = &arg0->f234[18];
        p->f64 = arg0->f234[0].f38;
        p->f12C = arg0->f234;
        p->f00 = 1;
        p->f120->f0C = 0x1000;
        p->f120->f10 = 0;
        func_80066288(arg0, p);
        p->f1C = 0;
        p->f20 = 0;
        p->f24 = 0;
        arg0->f04.b.b1 = 0;
        arg0->f00 |= 0xA;
        arg0->f208->f0E = 0;
        p = arg0->f234;
        i = 16;
        do {
            p->f00 |= 0x4000;
            p++;
        } while (--i);
    }

    if ((arg0->f1AA & 0xFFF) == 4) {
        arg0->f04.b.b1 = 0xD;
        arg0->f1AA &= 0xF000;
    }
}
