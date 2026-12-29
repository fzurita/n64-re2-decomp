#include "common.h"

typedef struct EnemyWork EnemyWork;
struct EnemyWork {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    u8 pad1E2[0x6];
    u32 f1E8;
    u8 pad1EC[0x8];
    u16 f1F4;
    u8 pad1F6[0x2E];
    u32 f224;
    u32 f228;
    u8 pad22C[0x24];
    EnemyWork *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x6];
    s16 f276;
};

typedef struct {
    u8 pad0[0x19D38];
    EnemyWork *f19D38[1];
} GState;

extern void func_80032b5c(EnemyWork *, s32);
extern void func_80032dbc(EnemyWork *, s32, s32, s32);
extern void func_800331fc(EnemyWork *, s32, s32, s32);
extern void func_8003331c(EnemyWork *, s32, s32, s32);
extern void func_800334c8(EnemyWork *, s32, s32, s32);
extern void func_80077d18(s32, EnemyWork *);
extern u32 func_80089d54(EnemyWork *, s32, s32, s32);
extern GState D_800c76b0;

void ovl11_8016b630(EnemyWork *arg0, s32 arg1, s32 arg2) {
    EnemyWork *s1 = D_800c76b0.f19D38[arg0->f276];

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E8 = 0x0A000F00;
        *((u8 *)arg0 + 6) = 1;
        func_80032dbc(arg0, s1->f28, s1->f30, 0x400);
        arg0->f1F4 = 0;
        func_80077d18(0xA, arg0);
        arg0->f26F |= 0x80;
    case 1:
        if (++arg0->f1F4 & 1) {
            func_800334c8(arg0, arg1, arg2, 0);
        } else {
            arg0->f1E0 >>= 2;
        }
        *((u8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        if (*((u8 *)arg0 + 0x1E9) == 0x11) {
            *((u8 *)arg0 + 6) = 2;
        }
        break;
    case 2:
        arg0->f1E8 = 0x18000F00;
        *((u8 *)arg0 + 6) = 3;
        func_800331fc(s1, arg1, arg2, 0);
        s1->f04 = 0x04200000;
        s1->f250 = arg0;
        s1->f224 = arg0->f224;
        s1->f228 = arg0->f228;
        arg0->f00 |= 0x1000;
        s1->f00 |= 0x1000;
    case 3:
        func_8003331c(arg0, arg1, arg2, 0);
        *((u8 *)arg0 + 6) += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 4:
        arg0->f04 = 0x08030200;
        break;
    }
}
