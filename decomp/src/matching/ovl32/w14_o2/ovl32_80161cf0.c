#include "common.h"

typedef struct {
    u8 pad00[0x8];
    u8 f08[0x50];
    u8 f58[0x2];
    s16 f5A;
    u8 pad5C[0x11C];
} Part;

typedef struct {
    u32 f00;
    u8 f04;
    u8 pad05[0x8];
    u8 f0D;
    u8 pad0E[0x1A];
    s32 f28;
    u8 pad2C[0x3A];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x41];
    u8 f1E9;
    u8 pad1EA[0x2E];
    s32 f218;
    u8 pad21C[0x18];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x4D];
    u8 f2BD;
    u8 f2BE;
    u8 pad2BF[0x3];
    u16 f2C2;
    u8 pad2C4;
    u8 f2C5;
} Work;

typedef struct {
    u8 pad[0x19A60];
    u32 f19A60;
} S_c76b0;

typedef struct {
    u8 pad[0x2B8];
    void *f2B8;
} S_e1130;

extern u32 func_80033604(void);
extern void func_80033648(Work *);
extern void func_800349d0(Work *, s32, s16 *);
extern void func_80040e58(void *, void *);
extern void func_8004d3a0(void *, Work *);
extern void func_8004da40(Work *, void *);
extern void ovl32_80165670(Work *, Part *);
extern void ovl32_8016680c(Work *);
extern void ovl32_8016698c(s32, s32, s32);
extern void ovl32_801669b4(Work *, s32);
extern void ovl32_80166c40(Work *);
extern S_c76b0 D_800c76b0;
extern S_e1130 D_800e1130;
extern void (*ovl32_D_80166f10[])(Work *, s32, s32);

void ovl32_80161cf0(Work *arg0) {
    s32 pad[2];
    s16 sp18;
    Part *p;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }

    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }

    if (arg0->f2C2 & 1) {
        if (--arg0->f2BD == 0xFF) {
            if (arg0->f2BE != 0) {
                arg0->f2BE--;
            }
            arg0->f2BD = 0xF;
            if (arg0->f2BE == 0) {
                arg0->f2C2 &= 0xFFFE;
            }
        }
    }

    ovl32_D_80166f10[arg0->f04](arg0, arg0->f1A4, arg0->f218);

    if (arg0->f2C5 != 0) {
        arg0->f2C5--;
    }

    if (!(arg0->f2C2 & 8)) {
        if (!(arg0->f1E9 & 0xF)) {
            s32 a = 7 - (u8)((func_80033604() & 0xFF) % 15U);
            s32 b = 7 - (u8)((func_80033604() & 0xFF) % 15U);
            ovl32_8016698c(0, a, b);
        }
        if ((arg0->f1E9 & 0xF) == 7) {
            s32 a = 7 - (u8)((func_80033604() & 0xFF) % 15U);
            s32 b = 7 - (u8)((func_80033604() & 0xFF) % 15U);
            ovl32_8016698c(1, a, b);
        }
    }

    ovl32_801669b4(arg0, 0);
    ovl32_801669b4(arg0, 1);
    ovl32_8016680c(arg0);
    ovl32_80166c40(arg0);
    func_80033648(arg0);
    ovl32_80165670(arg0, &arg0->f234[2]);

    sp18 = 0;
    arg0->f250 = &D_800e1130;
    func_800349d0(arg0, arg0->f66, &sp18);
    sp18 &= 0xFFF;
    if (sp18 > 0x800) {
        sp18 -= 0xFFF;
    }

    p = &arg0->f234[1];
    p->f5A += sp18;
    func_80040e58(p->f58, p->f08);
    p->f5A -= sp18;

    func_8004da40(arg0, &arg0->f28);
    arg0->f0D = 0xFF;
    func_8004d3a0(D_800e1130.f2B8, arg0);
}
