#include "common.h"

typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x140];
} Part;

typedef struct Work {
    u32 f00;
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x88];
    Part *f234;
    u8 pad238[0x36];
    u8 f26E;
    u8 pad26F[0x47];
    u16 f2B6;
} Work;

typedef struct {
    u8 pad0[0x19A80];
    u32 f19A80;
    u8 f19A84;
    u8 pad19A85[0x24B];
    Work *f19CD0;
    u8 pad19CD4[0x8];
    u8 f19CDC;
    u8 pad19CDD[0x12];
    u8 f19CEF;
    u8 pad19CF0[0x77AC];
    u16 f2149C;
} GState;

extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, void *);
extern void func_80077d18(s32, Work *);
extern void ovl11_80167910(Work *);
extern void ovl11_80167abc(Work *);
extern void ovl11_80167ba4(Work *);
extern void ovl11_80167c88(Work *);
extern void ovl11_8016b1f4(Work *, s32, s32);
extern GState D_800c76b0;
extern s32 D_800e1134;
extern void (*ovl11_D_8016e568[][9])(Work *, s32, s32);
extern void (*ovl11_D_8016e7f0[])(Work *, s32, s32);

void ovl11_801699d4(Work *arg0, s32 arg1, s32 arg2) {
    if (!(arg0->f2B6 & 0x4000)) {
        D_800c76b0.f2149C++;
        arg0->f2B6 |= 0x4000;
    }
    arg0->f2B6 &= ~0x200;
    if (D_800c76b0.f19A84 == 5 && D_800c76b0.f19CD0 == arg0) {
        D_800c76b0.f19CEF &= ~0x80;
        D_800c76b0.f19CDC &= ~0x12;
        arg0->f00 &= ~0x1004;
        D_800e1134 = 0x01000000;
        D_800c76b0.f19A80 &= ~0x1004;
    }
    if (arg0->state.b.b2 == 0) {
        arg0->f234[3].f00 |= 0x8000;
        arg0->f234[4].f00 |= 0x8000;
        arg0->f234[6].f00 |= 0x8000;
        arg0->f234[7].f00 |= 0x8000;
        arg0->f234[8].f00 |= 0x8000;
    }
    if (arg0->f1AA & 1) {
        ovl11_D_8016e7f0[arg0->state.b.b1 - 1](arg0, arg1, arg2);
        return;
    }
    if (arg0->f2B6 & 0x10) {
        ovl11_8016b1f4(arg0, arg1, arg2);
        return;
    }
    if (arg0->f2B6 & 2) {
        func_80037780(0x1F40, 0, &arg0->f234[0].f38, NULL);
        func_80077d18((func_80033604() & 1) ? 0xD : 0xB, arg0);
        if (arg0->state.b.b1 == 0xA && !(arg0->f1AA & 0x80)) {
            ovl11_80167910(arg0);
        }
        if (arg0->state.b.b1 == 0xB) {
            ovl11_80167abc(arg0);
        }
        if ((arg0->state.b.b1 == 9 || arg0->state.b.b1 == 0x11) && !(arg0->f1AA & 0x80)) {
            ovl11_80167ba4(arg0);
        }
        if (arg0->state.b.b1 == 0xE) {
            ovl11_80167c88(arg0);
        }
        arg0->state.w = 0x07090000;
        return;
    }
    ovl11_D_8016e568[arg0->state.b.b1 - 1][arg0->f26E](arg0, arg1, arg2);
}
