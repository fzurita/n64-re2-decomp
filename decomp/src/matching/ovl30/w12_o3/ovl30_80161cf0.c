#include "common.h"

typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
} GState;

typedef struct {
    u8 pad0[0x1];
    u8 f01;
    u8 pad2[0x2];
    u8 f04;
    u8 f05;
    u8 pad6[0x5];
    u8 f0B;
    u8 padC[0x1];
    u8 f0D;
    u8 padE[0x5];
    u8 f13;
} SubWork;

typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 pad5[0x23];
    s32 f28;
    s32 f2C;
    s32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x2C];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x4];
    s32 f1AC;
    u8 pad1B0[0x68];
    s32 f218;
    u8 pad21C[0x18];
    u8 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x44];
    SubWork sub;
} Work;

typedef struct {
    u8 pad0[2];
    u8 val;
} TblEntry;

extern s32 func_80033604(void);
extern void func_800347b0(Work *, s16);
extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern void ovl30_8016578c(Work *);
extern void ovl30_80166ef4(Work *, SubWork *);
extern void ovl30_8016726c(Work *, SubWork *);
extern void ovl30_80167374(Work *, s32, s32);
extern void ovl30_801678e4(Work *, void *);
extern GState D_800c76b0;
extern u8 ovl30_D_80167db0[];
extern void (*ovl30_D_80167dc4[])(Work *, s32, s32);

void ovl30_80161cf0(Work *arg0) {
    SubWork *sub = &arg0->sub;
    s32 dx, dz;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (sub->f04 != 0) {
        sub->f04--;
    }
    if (sub->f05 != 0) {
        sub->f05--;
    }
    if (sub->f13 != 0) {
        sub->f13--;
    }
    if (sub->f0B != 0) {
        sub->f0B--;
    }
    ovl30_D_80167dc4[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    func_800347b0(arg0, arg0->f66);
    if (sub->f01 != 0) {
        sub->f01--;
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 7) + 2], 7);
        ovl30_80167374(arg0, ovl30_D_80167db0[(func_80033604() & 7) + 2], 7);
    }
    ovl30_80166ef4(arg0, sub);
    ovl30_801678e4(arg0, arg0->f234 + 0x1028);
    ovl30_8016726c(arg0, sub);
    ovl30_8016578c(arg0);
    func_8004db5c(arg0);
    func_8004dcb8(arg0, 0x400);
    dx = arg0->f28 - arg0->f34;
    if (dx < 0) {
        dx = -dx;
    }
    dz = arg0->f30 - arg0->f38;
    if (dz < 0) {
        dz = -dz;
    }
    if (dx < 12 && dz < 12 && (arg0->f1AC & 1)) {
        arg0->sub.f0D++;
    } else {
        arg0->sub.f0D = 0;
    }
}
