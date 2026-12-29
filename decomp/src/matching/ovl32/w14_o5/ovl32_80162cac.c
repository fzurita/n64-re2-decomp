#include "common.h"

typedef struct {
    u8 pad0[0xC];
    s16 f0C;
    u8 pad0E[2];
    s16 f10;
    u8 pad12[2];
    s16 f14;
    u8 pad16[2];
    s16 f18;
} Sub120;

typedef struct {
    u8 pad0[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f20;
    u8 pad24[0xFC];
    Sub120 *f120;
    s16 f124;
    u8 pad126[0x52];
} Part32;

typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1B4];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part32 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x13];
    u16 f270;
    u8 pad272[0x42];
    s8 f2B4;
    s8 f2B5;
} Work32;

typedef struct {
    u8 pad0[0x19D44];
    Work32 *f19D44;
    Work32 *f19D48;
    Work32 *f19D4C;
    Work32 *f19D50;
} GameState;

extern void func_80032b5c(Work32 *, s32);
extern void func_800334c8(Work32 *, s32, s32, s32);
extern void func_80077d18(s32, Work32 *);
extern s32 func_80089d54(Work32 *, s32, s32, s32);
extern void ovl32_8016676c(s32);

extern GameState D_800c76b0;
extern s16 ovl32_D_80167500;

void ovl32_80162cac(Work32 *arg0, s32 arg1, s32 arg2) {
    GameState *pG = &D_800c76b0;
    Part32 *p;
    Work32 *w;
    s32 d;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x01001F00;
        p = &arg0->f234[2];
        arg0->f25C &= ~2;
        p->f120->f0C = 0;
        p->f120->f10 = 0;
        p->f120->f14 = 0;
        p->f120->f18 = 0;
        if (arg0->f270 & 1) {
            p = arg0->f234;
            arg0->f04.b.b2 = 1;
            arg0->f28 = -9000;
            arg0->f30 = -23400;
            arg0->f1F4 = 0;
            arg0->f00 &= ~2;
            ovl32_D_80167500 = p->f20.h.lo;
            arg0->f2B4 = 3;
            arg0->f2B5 = 0;
            func_80077d18(10, arg0);
        }
        break;
    case 1:
        arg0->f1F4++;
        if (arg0->f1F4 == 10) {
            w = pG->f19D44;
            p = w->f234;
            w->f04.b.b2 = 1;
            p->f124 = 0;
        }
        if (arg0->f1F4 == 30) {
            w = pG->f19D4C;
            p = w->f234;
            w->f04.b.b2 = 1;
            p->f124 = 0;
        }
        if (arg0->f1F4 == 40) {
            w = pG->f19D50;
            p = w->f234;
            w->f04.b.b2 = 1;
            p->f124 = 0;
            func_80077d18(9, arg0);
        }
        if (arg0->f1F4 == 90) {
            arg0->f04.b.b2 = 2;
            w = pG->f19D44; w->f04.b.b2 = 6;
            w = pG->f19D48; w->f04.b.b2 = 6;
            w = pG->f19D4C; w->f04.b.b2 = 6;
            w = pG->f19D50; w->f04.b.b2 = 6;
            func_80077d18(11, arg0);
            func_80077d18(10, arg0);
        }
        break;
    case 2:
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        p = arg0->f234;
        d = p->f20.w - ovl32_D_80167500;
        d = (u32)(d * 0x113F) >> 11;
        p[2].f120->f10 = d;
        break;
    case 3:
        arg0->f1F4 = 0;
        arg0->f04.b.b2 = 4;
        arg0->f1E8 = 0x03001F00;
        func_80077d18(9, arg0);
    case 4:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (arg0->f1F4 == 30) {
            w = pG->f19D44; w->f04.b.b2 = 8;
            w = pG->f19D48; w->f04.b.b2 = 8;
            w = pG->f19D4C; w->f04.b.b2 = 8;
            w = pG->f19D50; w->f04.b.b2 = 8;
            func_80077d18(0, arg0);
        }
        if (++arg0->f1F4 == 90) {
            arg0->f04.b.b2 = 5;
            arg0->f1F4 = 0;
            func_80077d18(10, arg0);
        }
        break;
    case 5:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (arg0->f1F4 == 20) {
            w = pG->f19D44; w->f04.w = 0x01090000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 40) {
            w = pG->f19D48; w->f04.w = 0x01090000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 45) {
            w = pG->f19D4C; w->f04.w = 0x01090000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 56) {
            w = pG->f19D50; w->f04.w = 0x01090000;
            func_80077d18(0, arg0);
        }
        if (++arg0->f1F4 == 110) {
            arg0->f04.b.b2 = 6;
            arg0->f1F4 = 0;
            arg0->f1E8 = 0x04001F00;
            w = pG->f19D44; w->f04.b.b2 = 7;
            w = pG->f19D48; w->f04.b.b2 = 7;
            w = pG->f19D4C; w->f04.b.b2 = 7;
            w = pG->f19D50; w->f04.b.b2 = 7;
            func_80077d18(11, arg0);
        }
        break;
    case 6:
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        p = arg0->f234;
        d = p->f20.w - ovl32_D_80167500;
        if (d != 0) {
            d = (d * 0x227E) >> 12;
        }
        p[2].f120->f10 = d;
        break;
    case 7:
        arg0->f234[2].f120->f10 = 0;
        arg0->f1E8 = 0x02001F00;
        arg0->f04.b.b2 = 8;
        w = pG->f19D44; w->f04.b.b2 = 9;
        w = pG->f19D48; w->f04.b.b2 = 9;
        w = pG->f19D4C; w->f04.b.b2 = 9;
        w = pG->f19D50; w->f04.b.b2 = 9;
        func_80077d18(10, arg0);
    case 8:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        break;
    case 9:
        arg0->f1E8 = 0x1F00;
        arg0->f04.b.b2 = 10;
        arg0->f1F4 = 0;
        func_80077d18(9, arg0);
    case 10:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (arg0->f1F4 == 20) {
            w = pG->f19D44; w->f04.w = 0x010A0000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 35) {
            w = pG->f19D4C; w->f04.w = 0x010A0000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 40) {
            w = pG->f19D48; w->f04.w = 0x010A0000;
            func_80077d18(0, arg0);
        }
        if (arg0->f1F4 == 50) {
            w = pG->f19D50; w->f04.w = 0x010A0000;
            func_80077d18(0, arg0);
        }
        if (++arg0->f1F4 == 110) {
            arg0->f04.b.b2 = 11;
        }
        break;
    case 11:
        arg0->f1E8 = 0x02001F00;
        arg0->f04.b.b2 = 12;
        w = pG->f19D44; w->f04.w = 0x010A0400;
        w = pG->f19D4C; w->f04.w = 0x010A0400;
        func_80077d18(10, arg0);
    case 12:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        break;
    case 13:
        arg0->f1E8 = 0x1F00;
        arg0->f04.b.b2 = 14;
        arg0->f2B4 = 0;
        arg0->f2B5 = 0;
        arg0->f1F4 = 60;
        func_80077d18(9, arg0);
        ovl32_8016676c(0x601);
    case 14:
        func_80089d54(arg0, arg1, arg2, 0x80);
        if (--arg0->f1F4 == -1) {
            arg0->f04.w = 0x01010000;
            arg0->f25C = 0;
            func_80077d18(10, arg0);
            func_80077d18(9, arg0);
        }
        break;
    }
}
