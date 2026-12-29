#include "common.h"

typedef struct {
    u32 f00;
    u8 pad04[0x5C];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f60;
    u8 pad64[0x114];
} Part11;

typedef struct {
    u8 pad0[4];
    u16 f04;
    u16 f06;
} Sub208;

typedef struct {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x178];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[6];
    u32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    Sub208 *f208;
    u8 pad20C[0x28];
    Part11 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x59];
    u16 f2B6;
    u8 pad2B8[0x1C];
    u8 f2D4;
} Work11;

typedef struct {
    u32 f00;
} GameState;

extern u32 func_80033604(void);
extern void func_800341dc(Sub208 *, u32);
extern void func_80035b84(Work11 *);
extern u32 func_80089d54(Work11 *, s32, s32, s32);
extern GameState D_800c76b0;

void ovl11_8016bc30(Work11 *arg0, s32 arg1, s32 arg2) {
    Sub208 *s1 = arg0->f208;

    switch (arg0->f05) {
    case 0:
        arg0->f1E8 = 0x17000700;
        arg0->f25C |= 1;
        if (arg0->f2B6 & 4) {
            arg0->f1E8 = 0x16000700;
        }
        arg0->f1F2 = -1;
        arg0->f05 = 1;
        arg0->f00 |= 2;
        func_800341dc(s1, D_800c76b0.f00);
        arg0->f206 = 0x78;
        arg0->f1F4 = 40;
        arg0->f2D4 = 0;
        arg0->f1E0 = 0;
        func_80035b84(arg0);
        arg0->f234[3].f00 |= 0x8000;
        arg0->f234[4].f00 |= 0x8000;
        arg0->f234[6].f00 |= 0x8000;
        arg0->f234[7].f00 |= 0x8000;
        arg0->f234[8].f00 |= 0x8000;
        if ((u8)((func_80033604() & 0xFF) % 3) != 0) {
            arg0->f05 = 8;
            return;
        }
        arg0->f1F6 = 0;
    case 1:
        if (arg0->f206 != 0) {
            arg0->f206--;
            s1->f04 += 5;
            s1->f06 += 5;
        }
        arg0->f05 += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 2:
        arg0->f207 = (func_80033604() & 0xF) + 1;
        arg0->f05 = 3;
        if (--arg0->f1F4 == -1) {
            arg0->f05 = 4;
            arg0->f1F4 = 30;
            break;
        }
    case 3:
        if (arg0->f206 != 0) {
            arg0->f206--;
            s1->f04 += 5;
            s1->f06 += 5;
        }
        if (--arg0->f207 == -1) {
            arg0->f05 = 1;
        }
        break;
    case 4:
        if (--arg0->f207 == -1) {
            arg0->f05 = 5;
        }
        break;
    case 5:
        arg0->f05 += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 6:
        arg0->f207 = (func_80033604() & 0x3F) + 60;
        arg0->f05 = 4;
        if (--arg0->f1F4 == -1) {
            arg0->f05 = 7;
            arg0->f234[3].f00 |= 0x8000;
            arg0->f234[4].f00 |= 0x8000;
            arg0->f234[6].f00 |= 0x8000;
            arg0->f234[7].f00 |= 0x8000;
            arg0->f234[8].f00 |= 0x8000;
        }
        break;
    case 7:
        break;
    case 8:
        if (arg0->f206 != 0) {
            arg0->f206--;
            s1->f04 += 5;
            s1->f06 += 5;
        }
        if (arg0->f206 == 0) {
            arg0->f05 = 7;
        }
        break;
    case 9:
        arg0->f1E8 = 0x07000700;
        if (arg0->f2B6 & 4) {
            arg0->f1E8 = 0x16000700;
        }
        arg0->f05 = 10;
    case 10:
        arg0->f05 += func_80089d54(arg0, arg1, arg2, 0x200);
        break;
    case 11:
        arg0->f05 = 0;
        break;
    }

    arg0->f1F6++;
    if (arg0->f1AA & 0x80) {
        Part11 *p = arg0->f234;
        s32 i = 15;
        if (p->f60.b.b3 != 0x10 && !(arg0->f1F6 & 3)) {
            do {
                p->f60.w += 0xFFFEFEFF;
                p++;
            } while (--i);
        }
    }
    if (arg0->f1A8 != 0) {
        if (!(arg0->f2D4 & 0x80)) {
            arg0->f2C -= 5;
            if (arg0->f2C < arg0->f1A8 + 300) {
                arg0->f2C = arg0->f1A8 + 300;
                arg0->f2D4 = 0x80;
            }
        } else {
            if (arg0->f2D4 < 0xA0) {
                arg0->f2C -= 2;
            } else {
                arg0->f2C += 2;
                if (arg0->f2D4 == 0xBF) {
                    arg0->f2D4 = 0x80;
                }
            }
        }
        arg0->f2D4++;
    }
}
