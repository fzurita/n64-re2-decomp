#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad00[0x38];
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0xCC];
    u16 f124;
    u8 pad126[0x52];
} Part;

typedef struct Work Work;
struct Work {
    u32 f00;
    u8 f04;
    u8 pad05[0x23];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x170];
    s32 f1A4;
    u8 pad1A8[0x2];
    u16 f1AA;
    u8 pad1AC[0x6C];
    s32 f218;
    u8 pad21C[0x18];
    Part *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x44];
    u8 f2B4;
    u8 f2B5;
    u8 pad2B6[0x6];
    u16 f2BC;
};

typedef struct {
    u8 pad0[0x19A60];
    u32 f19A60;
    u8 pad1[0x19D38 - 0x19A64];
    Work *f19D38[2];
    Work *f19D40;
} S_c76b0;

extern void func_80033648(Work *);
extern void func_8004276c(void *, SVECTOR *, SVECTOR *);
extern void ovl33_801667a4(Work *);
extern void ovl33_801668ec(Work *);
extern void ovl33_80166e00(Work *);
extern S_c76b0 D_800c76b0;
extern SVECTOR ovl33_D_801670f0[];
extern void (*ovl33_D_80167110[])(Work *, s32, s32);

void ovl33_80161cf0(Work *arg0) {
    SVECTOR sv;
    Part *p;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }

    if (arg0->f1AA == 8) {
        ovl33_801668ec(arg0);
        arg0->f00 &= ~1;
        return;
    }

    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }

    if (arg0->f04 != 0) {
        switch (arg0->f2B5) {
        case 0:
            p = &D_800c76b0.f19D40->f234[2];
            sv = ovl33_D_801670f0[arg0->f2B4];
            func_8004276c(p->f38, &sv, &sv);
            arg0->f28 = p->f4C + sv.vx;
            arg0->f2C = p->f50 + sv.vy;
            arg0->f30 = p->f54 + sv.vz;
            break;
        case 1:
            break;
        case 2:
            p = &D_800c76b0.f19D40->f234[2];
            sv = ovl33_D_801670f0[arg0->f2B4];
            sv.vz /= 2;
            sv.vy = sv.vy / 2 - 0x514;
            if (arg0->f2B4 == 1 || arg0->f2B4 == 2) {
                sv.vy -= 0xC8;
            }
            func_8004276c(p->f38, &sv, &sv);
            arg0->f28 = p->f4C + sv.vx;
            arg0->f2C = p->f50 + sv.vy;
            arg0->f30 = p->f54 + sv.vz;
            break;
        }
    }

    ovl33_D_80167110[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    ovl33_80166e00(arg0);

    if (!(arg0->f2BC & 1)) {
        Part *p0 = arg0->f234;
        p0[1].f124 = p0[0].f124;
        p0[2].f124 = p0[0].f124;
        p0[3].f124 = p0[0].f124;
    }

    func_80033648(arg0);
    ovl33_801667a4(arg0);

    D_800c76b0.f19D38[arg0->f2B4 + 7]->f00 |= 1;
    D_800c76b0.f19D38[arg0->f2B4 + 7]->f00 &= ~0x100000;
    if (arg0->f00 & 0x100000) {
        D_800c76b0.f19D38[arg0->f2B4 + 7]->f00 |= 0x100000;
    }
}
