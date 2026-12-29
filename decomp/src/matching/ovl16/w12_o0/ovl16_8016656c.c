#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

typedef struct {
    s32 f0;
    s32 f4;
} Table8;

typedef struct {
    u8 pad0[0x66];
    s16 f66;
} Target;

typedef struct {
    u32 f00;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    SVECTOR spd;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    u8 pad1F4[0x78];
    u16 f26C;
    u8 pad26E[0x56];
    Target *f2C4;
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
} Work;

extern void func_80032ef4(Work *, s16, s32);
extern void func_80077d18(s32, Work *);
extern void func_800837d0(s16, SVECTOR *, SVECTOR *);
extern s32 func_8008a994(Work *, s32, s32, s32);
extern void ovl16_80162ba4(Work *, Table8 *, s32);
extern void ovl16_80165a84(Work *);
extern Table8 ovl16_D_801673e8[];

void ovl16_8016656c(Work *arg0, s32 arg1, s32 arg2) {
    SVECTOR sp10;

    if (arg0->f26C & 0x20) {
        switch (arg0->f04.b.b3) {
        case 0:
            func_80077d18(7, arg0);
            ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 1);
            arg0->spd.vx = 0x64;
            arg0->spd.vz = 0;
            arg0->spd.vy = 0;
            func_80032ef4(arg0, arg0->f2C4->f66, 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->f04.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->spd.vx > 0) {
                arg0->spd.vx -= 6;
            }
            func_800837d0(arg0->f2C4->f66, &arg0->spd, &sp10);
            arg0->f28 += sp10.vx;
            arg0->f30 += sp10.vz;
            arg0->f04.b.b3 += func_8008a994(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 < 0) {
                arg0->f04.w = 0x03000000;
            } else {
                goto do_5a84;
            }
            break;
        }
    } else {
        switch (arg0->f04.b.b3) {
        case 0:
            func_80077d18(7, arg0);
            ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 0);
            arg0->spd.vx = 0x64;
            arg0->spd.vz = 0;
            arg0->spd.vy = 0;
            func_80032ef4(arg0, arg0->f2C4->f66 + 0x800, 0x80);
            arg0->f1E8 = 0x08000300;
            arg0->f04.b.b3 = 1;
            arg0->f2C8 &= ~2;
        case 1:
            if (arg0->spd.vx > 0) {
                arg0->spd.vx -= 6;
            }
            func_800837d0(arg0->f2C4->f66, &arg0->spd, &sp10);
            arg0->f28 += sp10.vx;
            arg0->f30 += sp10.vz;
            arg0->f04.b.b3 += func_8008a994(arg0, arg1, arg2, 0x400);
            break;
        case 2:
            if (arg0->f1F2 >= 0) {
                do_5a84:
                ovl16_80165a84(arg0);
            } else {
                arg0->f04.w = 0x03000000;
            }
            break;
        }
    }
}
