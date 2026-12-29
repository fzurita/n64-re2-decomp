#include "common.h"

typedef struct {
    u32 f00;
    u8 pad04[2];
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
    u8 pad270[0x4C];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
    u8 pad2CC[2];
    s8 f2CE;
    u8 pad2CF[0x11];
    s16 f2E0;
} Work;

typedef struct {
    s32 f0;
    s32 f4;
} Table8;

extern void func_80077d18(s32, Work *);
extern s32 func_8008a994(Work *, s32, s32, s32);
extern void ovl14_801629c0(Work *);
extern void ovl14_80162ba4(Work *, Table8 *, s32);
extern void ovl14_80166c7c(Work *);
extern Table8 ovl14_D_80168bf4[];

void ovl14_80167c6c(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];

    switch (arg0->f07) {
    case 0:
        arg0->f26F |= 0x80;
        func_80077d18(7, arg0);
        ovl14_80162ba4(arg0, &ovl14_D_80168bf4[arg0->f2CB], 0);
        arg0->f1E4 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        arg0->f2C8 |= 2;
        arg0->f1E8 = 0x19000000;
        arg0->f2C += 0x546;
        arg0->f07++;
    case 1:
        func_8008a994(arg0, arg1, arg2, 0x1000);
        *((s8 *)&arg0->f1E8 + 1) = 0;
        if (arg0->f2C < arg0->f2E0) {
            break;
        }
        arg0->f2BC = 0;
        ovl14_801629c0(arg0);
        arg0->f1E8 = 0x19000000;
        arg0->f00 &= ~8;
        arg0->f07++;
    case 2:
        arg0->f07 += func_8008a994(arg0, arg1, arg2, 0x400);
        break;
    case 3:
        if (arg0->f1F2 < 0) {
            arg0->f2CE = 3;
            arg0->f26F &= ~0x80;
            arg0->f00 &= ~0xC;
            arg0->f06++;
            break;
        }
        arg0->f1E8 = 0x16000000;
        arg0->f07++;
    case 4:
        arg0->f07 += func_8008a994(arg0, arg1, arg2, 0x1000);
        break;
    case 5:
        arg0->f2CE = 3;
        arg0->f26F &= ~0x80;
        arg0->f00 &= ~0xC;
        ovl14_80166c7c(arg0);
        break;
    }

    if (arg0->f2C + arg0->f1E2 + 0x48 < arg0->f2E0) {
        arg0->f1E2 += 0x30;
        arg0->f2C += arg0->f1E2;
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
    } else {
        arg0->f2C = arg0->f2E0;
    }
}
