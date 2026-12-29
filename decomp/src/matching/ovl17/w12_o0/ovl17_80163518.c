#include "common.h"

typedef struct {
    s32 w[8];
} Chunk32;

typedef struct {
    u32 f00;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
    u16 f66;
    u8 pad68[0xB8];
    Chunk32 f120;
    u8 pad140[0xA0];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xBE];
    s16 f2B6;
    u8 pad2B8[6];
    s8 f2BE;
    u8 pad2BF[3];
    u16 f2C2;
    u8 pad2C4[4];
    s32 f2C8;
    u8 pad2CC[6];
    s8 f2D2;
} Work;

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GState;

extern void func_80032b5c(Work *, s16);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl17_80163908(Work *, s32, s32);
extern void ovl17_80167938(Work *);
extern GState D_800c76b0;
extern Chunk32 ovl17_D_80167d10[];

void ovl17_80163518(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b2 = 1;
        arg0->f66 &= 0xFFF;
        arg0->f1F4 = (arg0->f2C2 - arg0->f66) & 0xFFF;
        arg0->f1F6 = 0x18;
        if (arg0->f1F4 & 0x800) {
            arg0->f1F4 = (arg0->f66 - arg0->f2C2) & 0xFFF;
            arg0->f1F6 = -arg0->f1F6;
        }
        arg0->f1E8 = 0x03000300;
    case 1:
        if (arg0->f1F4 > 0) {
            arg0->f66 += arg0->f1F6;
            arg0->f1F4 -= 0x18;
        } else {
            arg0->f04.b.b2 = 2;
            arg0->f66 = arg0->f2C2;
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        break;
    case 2:
        arg0->f04.b.b2 = 3;
        arg0->f1E0 = 0x19;
        arg0->f1E4 = 0;
        arg0->f120 = ovl17_D_80167d10[1];
        arg0->f1E8 = 0x0E000300;
    case 3:
        func_80032b5c(arg0, arg0->f2B6);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f04.w = 0x01000000;
            arg0->f2BE = 2;
            arg0->f1E0 = 0x1C2;
            func_80032b5c(arg0, arg0->f2B6);
            arg0->f2D2 = 0;
            arg0->f2C += 0x4E2;
            arg0->f2C8 = arg0->f2C;
            D_800c76b0.f19A78 &= ~0x20;
            ovl17_80163908(arg0, arg1, arg2);
        }
        break;
    }
    ovl17_80167938(arg0);
}
