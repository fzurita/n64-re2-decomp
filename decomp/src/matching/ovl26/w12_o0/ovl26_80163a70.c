#include "common.h"

typedef struct {
    u32 f00;
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x38];
    s32 f224;
    s32 f228;
    u8 pad22C[0x24];
    void *f250;
    u8 pad254[8];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x31];
    s8 f2C1;
    u8 pad2C2;
    u8 f2C3;
    u8 pad2C4[9];
    u8 f2CD;
} Work;

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GState;

extern void func_80032b5c(Work *, s32);
extern s32 func_80032d14(s32, s32, s32, s32);
extern s32 func_80032e74(Work *, s32, s32, s32);
extern void func_80077d18(s32, Work *);
extern void func_80089d54(Work *, s32, s32, s32);
extern GState D_800c76b0;
extern Work D_800e1130;

void ovl26_80163a70(Work *arg0, s32 arg1, s32 arg2) {
    Work *p_pl = &D_800e1130;
    s16 flag = 0;
    s16 dir;

    if (*((u8 *)&arg0->f04 + 3) == 0) {
        *((u8 *)&arg0->f04 + 3) = 1;
        arg0->f2C1 = 5;
        arg0->f2C3 = 3;
        arg0->f00 |= 2;
        arg0->f25C |= 2;
        arg0->f1E8 = (arg0->f2CD * 0x0D000000) + 0x3F00;
        D_800c76b0.f19A78 |= 0x40;
        arg0->f00 &= ~4;
        p_pl->f250 = arg0;
        p_pl->f224 = arg0->f224;
        p_pl->f04 = 0x06000000;
        p_pl->f228 = arg0->f228;
        p_pl->f26F |= 0x80;
        D_800e1130.f00 |= 0x42;
        p_pl->f1E0 = 0x64;
        p_pl->f1E4 = 0;
        func_80077d18(0xC, arg0);
    }
    func_80089d54(arg0, arg1, arg2, 0x40);
    dir = func_80032e74(p_pl, arg0->f28, arg0->f30, 0x100);
    if (dir != 0) {
        p_pl->f66 += dir;
    } else {
        flag |= 1;
    }
    if (arg0->f28C >= 0x5DDU) {
        func_80032b5c(p_pl, (s16)func_80032d14(*((s16 *)&p_pl->f28 + 1), *((s16 *)&p_pl->f30 + 1), *((s16 *)&arg0->f28 + 1), *((s16 *)&arg0->f30 + 1)) - (s16)p_pl->f66);
    } else {
        flag |= 2;
    }
    if (flag == 3) {
        *((s16 *)&arg0->f04 + 1) = 0x100;
        arg0->f2C3 = 0xFF;
    }
}
