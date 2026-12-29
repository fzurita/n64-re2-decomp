#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x16C];
    s32 f1C4;
    s32 f1C8;
    s32 f1CC;
} Part;

typedef struct Work Work;
struct Work {
    u32 f00;
    u8 f04;
    u8 pad05[0x8];
    u8 f0D;
    u8 pad0E[0x1A];
    VECTOR f28;
    u8 pad38[0x2E];
    s16 f66;
    u8 pad68[0x8];
    s32 f70;
    u8 pad74[0xAE];
    u16 f122;
    u8 pad124[0x6];
    u16 f12A;
    u8 pad12C[0x78];
    s32 f1A4;
    u8 pad1A8[0xC];
    u16 f1B4;
    u16 f1B6;
    u8 f1B8[0x20];
    SVECTOR f1D8;
    u8 pad1E0[0x38];
    s32 f218;
    u8 pad21C[0x18];
    Part *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x58];
    u16 f2C8;
    u8 f2CA;
    u8 pad2CB[0x3];
    u8 f2CE;
    u8 pad2CF[0x7];
    u16 f2D6;
    void (*f2D8)(Work *);
};

typedef struct {
    u8 pad0[0x1828C];
    Work **f1828C;
    u8 pad1[0x19A60 - 0x18290];
    u32 f19A60;
} S_c76b0;

extern void func_80033648(Work *);
extern void func_80040e58(SVECTOR *, s32);
extern void func_8004d3a0(Work *, Work *);
extern void func_8004da40(Work *, VECTOR *);
extern void func_8004dcb8(Work *, s32);
extern void func_800653d0(Work *, void *, s32, s32);
extern void func_80082200(void *, s32, s32);
extern void func_800837d0(s32, SVECTOR *, SVECTOR *);
extern void func_800838c0(VECTOR *, SVECTOR *, void *, SVECTOR *);
extern void ovl14_8016237c(Work *);
extern void ovl14_80162e10(Work *, s32);
extern S_c76b0 D_800c76b0;
extern s32 D_800e1158;
extern Work *D_800e13e8[];
extern void (*ovl14_D_80168c94[])(Work *, s32, s32);
extern SVECTOR ovl14_D_80168d58;

void ovl14_80164694(Work *arg0) {
    VECTOR v1;
    VECTOR v2;
    SVECTOR sv1;
    SVECTOR sv2;
    Part *p;
    Work **wp;

    p = arg0->f234;
    func_800653d0(arg0, &D_800e1158, 0, 0);
    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }

    *(u32 *)&ovl14_D_80168d58 = 0;
    ovl14_D_80168d58.vz = 0;

    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (arg0->f2CA != 0) {
        arg0->f2CA--;
    }

    ovl14_D_80168c94[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    ovl14_80162e10(arg0, arg0->f2CE);

    if (ovl14_D_80168d58.vx != 0 || ovl14_D_80168d58.vy != 0 || ovl14_D_80168d58.vz != 0) {
        func_800838c0(&arg0->f28, &arg0->f1D8, arg0->f1B8, &ovl14_D_80168d58);
        arg0->f1D8.vx = (arg0->f1D8.vx + 0x40) & ~0x7F;
        arg0->f1D8.vy = (arg0->f1D8.vy + 0x40) & ~0x7F;
        arg0->f1D8.vz = (arg0->f1D8.vz + 0x40) & ~0x7F;
        func_80040e58(&arg0->f1D8, arg0->f70);
    }

    ovl14_8016237c(arg0);
    if (!(arg0->f2C8 & 4)) {
        func_80033648(arg0);
    }
    if (arg0->f2D8 != NULL) {
        arg0->f2D8(arg0);
    }

    v1.vx = p->f4C;
    v1.vy = p->f50;
    v1.vz = p->f54;
    func_8004da40(arg0, &v1);

    arg0->f0D = 0xFF;
    for (wp = D_800e13e8; wp != D_800c76b0.f1828C; wp++) {
        if (arg0 != *wp && ((*wp)->f00 & 1)) {
            func_8004d3a0(*wp, arg0);
        }
    }

    func_80082200(&sv2, 0, 8);
    sv2.vx = arg0->f2D6;
    sv1 = sv2;
    func_800837d0(arg0->f66, &sv1, &sv1);

    v2.vx = p->f1C4 + sv1.vx;
    v2.vy = p->f1C8 + sv1.vy;
    v2.vz = p->f1CC + sv1.vz;
    func_8004da40(arg0, &v2);

    if (arg0->f2C8 & 0x100) {
        arg0->f2C8 &= 0xFEFF;
        arg0->f1B4 = arg0->f122;
        arg0->f1B6 = arg0->f12A;
    } else {
        func_8004dcb8(arg0, 0x400);
    }

    func_8004da40(arg0, &v1);
}
