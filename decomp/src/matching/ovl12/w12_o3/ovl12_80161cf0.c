#include "common.h"

typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
} GState;

typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 pad5[0x8];
    u8 f0D;
    u8 padE[0x1A];
    s32 f28;
    s32 f2C;
    s32 f30;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x16A];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x5C];
    u8 f2CC;
    u8 f2CD;
    u8 f2CE;
} Work;

extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern GState D_800c76b0;
extern void (*ovl12_D_80166d08[])(Work *, s32, s32);

void ovl12_80161cf0(Work *arg0) {
    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (arg0->f2CE != 0) {
        arg0->f2CE--;
    }
    ovl12_D_80166d08[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    func_8004db5c(arg0);
    func_8004dcb8(arg0, 0x400);
    if ((arg0->f28 == arg0->f34 && arg0->f30 == arg0->f38) || arg0->f0D != 0xFF) {
        arg0->f2CC++;
    } else {
        arg0->f2CC = 0;
    }
}
