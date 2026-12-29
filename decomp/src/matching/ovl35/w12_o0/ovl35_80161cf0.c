#include "common.h"

typedef struct {
    u8 pad0[0x8];
    u8 f08;
    u8 pad9[0x8];
    u8 f11;
    u8 pad12[0x8];
    u8 f1A;
    u8 f1B;
    u8 pad1C[0x6];
    s8 f22;
} SubWork;

typedef struct {
    u32 f00;
    u8 f04;
    u8 pad5[0x19F];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    u8 pad21C[0x53];
    u8 f26F;
    u8 pad270[0x44];
    SubWork sub;
} Work;

typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
} GState;

extern s32 func_80033604(void);
extern void func_8004db5c(Work *);
extern void func_8004dcb8(Work *, s32);
extern void ovl35_80165c74(Work *);
extern void ovl35_80166270(Work *, s32, s32);
extern void ovl35_801663a4(Work *, s32, s32);
extern GState D_800c76b0;
extern void (*ovl35_D_80166650[])(Work *, s32, s32);

void ovl35_80161cf0(Work *arg0) {
    SubWork *sub = &arg0->sub;

    if (D_800c76b0.f19A60 & 0x20000000) {
        return;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    } else {
        sub->f22 = 0;
    }
    if (sub->f1A != 0) {
        sub->f1A--;
    }
    ovl35_D_80166650[arg0->f04](arg0, arg0->f1A4, arg0->f218);
    ovl35_80165c74(arg0);
    if (sub->f1B != 0) {
        u8 r = func_80033604() & 3;
        if (r != 0) {
            ovl35_80166270(arg0, (u8)(r - 1), 0xA);
        } else {
            ovl35_801663a4(arg0, 0xA, func_80033604() & 3);
            ovl35_801663a4(arg0, 0xA, (func_80033604() & 3) | 4);
        }
        sub->f1B--;
    }
    arg0->f00 &= ~0x1C000000;
    arg0->f00 |= (sub->f08 != 0 || sub->f11 != 0) ? 0x18000000 : 0x0C000000;
    func_8004db5c(arg0);
    func_8004dcb8(arg0, 0x400);
}
