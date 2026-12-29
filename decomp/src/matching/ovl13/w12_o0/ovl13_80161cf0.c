#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 pad5[0x23];
    VECTOR pos;
    u8 pad34[0x100];
    s16 f134;
    u8 pad136[0x6E];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x36];
    u16 f2C6;
} Work;

typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
    u8 pad19A64[0x44];
    VECTOR pos;
} GState;

extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern s32 func_8006ab40(VECTOR *, VECTOR *, s32, s32);
extern void ovl13_80161e14(Work *);
extern void ovl13_8016601c(Work *);
extern GState D_800c76b0;
extern void (*ovl13_D_80166570[])(Work *, s32, s32);

void ovl13_80161cf0(Work *arg0) {
    VECTOR sp10;
    VECTOR sp20;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    sp10.vx = arg0->pos.vx;
    sp10.vy = arg0->pos.vy;
    sp10.vz = arg0->pos.vz;
    sp20.vx = D_800c76b0.pos.vx;
    sp20.vy = D_800c76b0.pos.vy;
    sp20.vz = D_800c76b0.pos.vz;
    if (func_8006ab40(&sp10, &sp20, 0x8400, 0) != 0) {
        arg0->f2C6 &= ~2;
    } else {
        arg0->f2C6 |= 2;
    }
    if (arg0->f28C < 0x384U) {
        arg0->f134 = -0x15E;
    } else {
        arg0->f134 = 0;
    }
    ovl13_D_80166570[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    ovl13_80161e14(arg0);
    ovl13_8016601c(arg0);
    func_8004db5c(arg0);
    func_8004dcb8(arg0, 0x400);
}
