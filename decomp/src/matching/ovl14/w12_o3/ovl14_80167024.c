#include "common.h"

typedef struct {
    u8 raw[8];
} Entry8;

typedef struct {
    u32 f00;
    u8 pad04[0x2];
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[0x6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x10];
    u8 f206;
    u8 f207;
    u8 pad208[0x67];
    u8 f26F;
    u8 pad270[0x4C];
    s32 f2BC;
    u8 pad2C0[0x8];
    u16 f2C8;
    u8 pad2CA[0x1];
    u8 f2CB;
    u8 pad2CC[0x2];
    s8 f2CE;
} Work;

extern void func_80036e70(Work *);
extern void func_80077d18(s32, Work *);
extern s32 func_8008a994(Work *, s32, s32, s32);
extern void ovl14_801629c0(Work *);
extern void ovl14_80162ba4(Work *, Entry8 *, s32);
extern void ovl14_80166c7c(Work *);
extern Entry8 ovl14_D_80168bf4[];

void ovl14_80167024(Work *arg0, s32 arg1, s32 arg2) {
    s32 pad[2];
    u8 dir;

    switch (arg0->f07) {
    case 0:
        arg0->f26F |= 0x80;
        func_80077d18(7, arg0);
        ovl14_80162ba4(arg0, &ovl14_D_80168bf4[arg0->f2CB], 0);
        arg0->f1E4 = 0;
        arg0->f1E0 = 0;
        arg0->f1E2 = 0;
        switch (arg0->f207) {
        case 0:
            arg0->f1E0 = 0x96;
            break;
        case 1:
            arg0->f1E4 = -0x96;
            break;
        case 2:
            arg0->f1E0 = -0x96;
            break;
        case 3:
            arg0->f1E4 = 0x96;
            break;
        }
        dir = 4;
        if (arg0->f206 != 0) {
            dir = arg0->f206;
        }
        if ((s32)arg0->f207 - (s32)dir < 0) {
            arg0->f1E8 = 0x17000000;
        } else {
            arg0->f1E8 = 0x18000000;
        }
        arg0->f07 = 1;
        arg0->f1F4 = 4;
        arg0->f2C8 |= 2;
        goto do_anim;
    case 2:
        arg0->f2C += 0x4F5;
        arg0->f66 = (arg0->f206 << 10) - 0x800;
        func_80036e70(arg0);
        arg0->f07++;
    case 3:
        arg0->f1E8 = 0x19000000;
        func_8008a994(arg0, arg1, arg2, 0x400);
        if (arg0->f2C >= 0) {
            arg0->f2BC = 0;
            ovl14_801629c0(arg0);
            arg0->f1E8 = 0x19000000;
            arg0->f00 &= ~8;
            arg0->f07++;
            goto do_anim;
        }
        break;
    case 5:
        if (arg0->f1F2 < 0) {
            arg0->f2CE = 3;
            arg0->f26F &= ~0x80;
            arg0->f00 &= ~0xC;
            arg0->f06++;
        } else {
            arg0->f1E8 = 0x16000000;
            arg0->f07++;
            goto do_anim;
        }
        break;
    case 1:
    case 4:
    case 6:
    do_anim:
        arg0->f07 += func_8008a994(arg0, arg1, arg2, 0x1000);
        break;
    case 7:
        arg0->f2CE = 3;
        arg0->f26F &= ~0x80;
        arg0->f00 &= ~0xC;
        ovl14_80166c7c(arg0);
        break;
    }
    if (arg0->f2C + arg0->f1E2 + 0x48 < 0) {
        arg0->f1E2 += 0x30;
        arg0->f2C += arg0->f1E2;
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
    } else {
        arg0->f2C = 0;
    }
}
