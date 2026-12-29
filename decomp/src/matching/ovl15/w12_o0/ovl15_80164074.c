#include "common.h"

typedef struct {
    u8 pad0[0x6];
    u8 f06;
    u8 pad7[0x21];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x5B];
    s8 f207;
    u8 pad208[0x67];
    u8 f26F;
    u8 pad270[0x44];
    u16 f2B4;
    u8 pad2B6[0xB];
    s8 f2C1;
} Work;

typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    s32 f19A60;
    u8 pad19A64[0x1C];
    s32 f19A80;
} GState;

extern s32 func_80036c68(Work *, s32, s32, s32);
extern void func_80077adc(s32, void *);
extern void func_80083c14(s32);
extern GState D_800c76b0;
extern s32 D_800e90f8;
extern u8 D_800e9183[1];

void ovl15_80164074(Work *arg0) {
    switch (arg0->f06) {
    case 0:
        D_800c76b0.f19A5C |= 0x10;
        D_800e90f8 = 1;
        D_800c76b0.f19A60 |= 0x01000000;
        D_800c76b0.f19A5C |= 0x100;
        arg0->f26F |= 0x80;
        arg0->f2B4 |= 2;
        arg0->f06++;
        break;
    case 1:
        if (D_800c76b0.f19A5C & 0x80) {
            break;
        }
        D_800c76b0.f19A80 |= 0x80400;
        func_80083c14(9);
        D_800e9183[0] = 1;
        if (arg0->f2C1 != 0) {
            arg0->f28 = -0x4E9D;
            arg0->f30 = -0x388;
            arg0->f66 = 0xC00;
        } else {
            arg0->f66 -= 0x400;
        }
        arg0->f06++;
    case 2:
        if (func_80036c68(arg0, 7, 0, 0) != 0) {
            arg0->f207 = 0;
            arg0->f06++;
            func_80077adc(0x020E0001, &arg0->f28);
        }
        break;
    case 3:
        arg0->f207 += func_80036c68(arg0, 1, 7, 0);
        if (arg0->f207 == 4) {
            arg0->f2B4 |= 8;
        }
        if (arg0->f207 == 5) {
            arg0->f06++;
            func_80083c14(8);
            D_800e9183[0] = 1;
            D_800c76b0.f19A5C &= ~0x100;
            D_800c76b0.f19A5C &= ~0x10;
            D_800c76b0.f19A60 &= ~0x01000000;
            arg0->f1AA |= 0x4000;
            D_800e90f8 = 1;
            D_800c76b0.f19A80 &= ~0x80400;
            func_80036c68(arg0, 8, 0, 0);
        }
        break;
    case 4:
        break;
    }
}
