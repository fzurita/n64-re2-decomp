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
    u8 pad0[3];
    s8 f3;
    u8 pad4[6];
    u8 fA;
    u8 fB;
    u8 fC;
    u8 padD[0xF];
    s16 f1C;
    s16 f1E;
    s16 f20;
    u8 pad22[4];
    s16 f26;
} S_light;

typedef struct {
    u8 pad0[0x2C];
    S_light *f2C;
} S_rdt;

typedef struct {
    u8 pad0[0x1827C];
    S_rdt *f1827C;
    u8 pad18280[0x1828];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x32];
    s16 f19AE6;
    u8 pad19AE8[0x7B14];
    s16 f215FC;
} S_800c76b0;

typedef struct {
    u8 pad0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 pad6[2];
    u8 f8[0x28];
    s32 f30;
    s32 f34;
    s32 f38;
} S_80131780;

extern void func_80082474(void *, void *, s32);
extern void func_800837d0(s16, SVECTOR *, SVECTOR *);
extern S_800c76b0 D_800c76b0;
extern S_80131780 D_80131780;
extern u8 D_80131788[];

void func_8009af70(void) {
    SVECTOR sv;
    S_light *lt;
    S_80131780 *p;

    lt = &D_800c76b0.f1827C->f2C[D_800c76b0.f215FC];
    func_80082474(D_80131788, lt, 0x28);
    p = (S_80131780 *)(D_80131788 - 8);
    lt->f3 = 0;
    lt->f26 = 1;
    if (!(p->f1 & 0x10)) {
        sv.vx = 0x4B0;
        sv.vy = 0;
        sv.vz = 0;
        func_800837d0(D_800c76b0.f19AE6, &sv, &sv);
        p->f34 = -0x960;
        p->f3 = 0xFF;
        p->f4 = 0xE6;
        p->f5 = 0xA0;
        p->f30 = D_800c76b0.f19AA8 + sv.vx;
        p->f38 = D_800c76b0.f19AB0 + sv.vz;
    }
    switch (p->f2) {
    case 0:
        if (lt->fA < p->f3) lt->fA = p->f3;
        if (lt->fB < p->f4) lt->fB = p->f4;
        if (lt->fC < p->f5) lt->fC = p->f5;
        p->f2++;
        break;
    case 1:
        if (lt->fA < (p->f3 >> 1)) lt->fA = p->f3 >> 1;
        if (lt->fB < (p->f4 >> 1)) lt->fB = p->f4 >> 1;
        if (lt->fC < (p->f5 >> 1)) lt->fC = p->f5 >> 1;
        p->f2++;
        break;
    }
    lt->f1C = D_80131780.f30;
    lt->f1E = D_80131780.f34;
    {
        s16 t = D_80131780.f38;
        lt->f26 = 0x1770;
        lt->f20 = t;
    }
}
