#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s16 f10;
    u8 pad12[2];
    s16 f14;
    u8 pad16[2];
    s16 f18;
} PartSub;

typedef struct {
    u8 pad0[0x120];
    PartSub *f120;
} Part;

typedef struct {
    u8 pad0[0x2C4];
    u8 f2C4;
    u8 f2C5;
    s16 f2C6;
    s16 f2C8;
    s8 f2CA;
} EnemyWork;

extern u32 func_80033604(void);

void ovl31_8016ad10(EnemyWork *arg0, Part *arg1) {
    s32 pad[2];

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
    case 1:
        arg1->f120->f10 += arg0->f2C6;
        arg1->f120->f14 += arg0->f2C6 / 4;
        arg0->f2C6 += 4;
        arg1->f120->f18 >>= 1;
        if (arg1->f120->f14 > 0x400) {
            arg1->f120->f14 = 0x400;
        }
        if (arg1->f120->f10 > 0xC00) {
            arg1->f120->f10 = 0xC00;
            arg0->f2C5 = 2;
        }
        break;
    case 2:
        arg1->f120->f10 -= arg0->f2C6;
        arg1->f120->f14 += arg0->f2C6;
        arg0->f2C6 += 8;
        if (arg1->f120->f14 > 0x1000) {
            arg1->f120->f14 = 0x1000;
            arg0->f2C5 = 3;
            arg0->f2C6 = 0;
            arg0->f2CA = 0xA;
            {
                u32 a = func_80033604();
                u32 b = func_80033604();
                u32 c = func_80033604();
                a &= 0xFF; a <<= 1; a += 0x400;
                b &= 0xFF; b += a;
                c &= 0xFF; c += b;
                arg0->f2C8 = c;
            }
        }
        break;
    case 3:
        arg1->f120->f10 >>= 1;
        arg1->f120->f14 -= arg0->f2C6;
        arg1->f120->f18 += arg0->f2C6;
        arg0->f2C6 += 0x20;
        if (arg0->f2C6 > 0x100) {
            arg0->f2C6 = 0x100;
        }
        if (arg1->f120->f18 > arg0->f2C8) {
            arg1->f120->f18 = arg0->f2C8;
            arg1->f120->f14 = 0x1000 - arg0->f2C8;
            arg0->f2C5 = 4;
            arg0->f2C6 = 0;
            arg0->f2C8 -= (func_80033604() & 0xFF) + 0x264;
            if (--arg0->f2CA == -1) {
                arg0->f2C5 = 5;
            }
        }
        break;
    case 4:
        arg1->f120->f14 += arg0->f2C6;
        arg1->f120->f18 -= arg0->f2C6;
        arg0->f2C6 += 8;
        if (arg0->f2C6 > 0x40) {
            arg0->f2C6 = 0x40;
        }
        if (arg1->f120->f18 < arg0->f2C8) {
            arg1->f120->f14 = 0x1000 - arg0->f2C8;
            arg1->f120->f18 = arg0->f2C8;
            arg0->f2C5 = 3;
            arg0->f2C6 = 0;
            arg0->f2C8 += (func_80033604() & 0xFF) + 0x2C8;
        }
        break;
    case 5:
        arg1->f120->f14 -= 0x20;
        arg1->f120->f18 -= 0x20;
        if (arg1->f120->f18 < 0) {
            arg1->f120->f18 = 0;
        }
        if (arg1->f120->f14 < 0) {
            arg1->f120->f14 = 0;
        }
        if (arg1->f120->f14 == 0 && arg1->f120->f18 == 0) {
            arg0->f2C4 = 0;
            arg0->f2C5 = 0;
        }
        break;
    }
}
