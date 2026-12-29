#include "common.h"

typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
} GState;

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
    u8 pad3A[0x16A];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x46];
    u8 f2B6;
    u8 pad2B7[0xA];
    u8 f2C1;
    u8 f2C2;
    s8 f2C3;
    u8 pad2C4[0x5];
    u8 f2C9;
    u8 pad2CA[0xE];
    u8 f2D8;
    u8 pad2D9[0x2];
    u8 f2DB;
} Work;

extern s32 func_80033604(void);
extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern void ovl26_80166b98(Work *, s32, s32);
extern void ovl26_80166db8(Work *);
extern void ovl26_801670b8(Work *);
extern GState D_800c76b0;
extern u8 ovl26_D_80167230[];
extern void (*ovl26_D_80167240[])(Work *, s32, s32);

void ovl26_80161cf0(Work *arg0) {
    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f2C1 != 0) {
        arg0->f2C1 = 0;
        arg0->f2C3 = 0;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (arg0->f2DB != 0) {
        arg0->f2DB--;
    }
    ovl26_D_80167240[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    if (arg0->f2D8 != 0) {
        arg0->f2D8--;
        ovl26_80166b98(arg0, ovl26_D_80167230[func_80033604() & 0xF], 9);
    }
    if (arg0->f2B6 != 0) {
        ovl26_801670b8(arg0);
    } else {
        func_8004db5c(arg0);
    }
    func_8004dcb8(arg0, 0x400);
    ovl26_80166db8(arg0);
    if (arg0->f28 == arg0->f34 && arg0->f30 == arg0->f38) {
        arg0->f2C9++;
    } else {
        arg0->f2C9 = 0;
    }
}
