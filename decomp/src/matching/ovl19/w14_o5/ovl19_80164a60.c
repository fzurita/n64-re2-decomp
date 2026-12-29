#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x28];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f60;
    u8 pad64[0xC0];
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[0x4E];
} Part19;

typedef struct {
    u8 pad0[4];
    u16 f04;
    u16 f06;
    u8 pad08[0x10];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f18;
} Sub208;

typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f04;
    u8 pad08[0xC];
    u8 f14[0x18];
    s32 f2C;
    u8 pad30[0x36];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x11];
    s8 f207;
    Sub208 *f208;
    u8 pad20C[0x28];
    Part19 *f234;
    u8 pad238[0x26];
    s16 f25E;
} Work19;

extern void func_80032b5c(Work19 *, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80077d18(s32, Work19 *);
extern void func_80089d54(Work19 *, s32, s32, s32);

void ovl19_80164a60(Work19 *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    Sub208 *s2 = arg0->f208;
    Part19 *p;
    s32 i;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = ((func_80033604() & 7) << 16) + 0x09000F00;
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 0;
        p = arg0->f234;
        func_80037780(0x000817D0, 0, &p->f38, NULL);
        arg0->f1F2 = -1;
        arg0->f207 = 0;
        if (arg0->f04.b.b1 == 9 || arg0->f04.b.b1 == 10 || arg0->f04.b.b1 == 16 || arg0->f04.b.b1 == 17) {
            func_80037780((((func_80033604() & 0xFF) << 2) + 0xC18) | 0x05040000, arg0->f66, &arg0->f14, NULL);
            arg0->f207 = 1;
        }
        if (arg0->f04.b.b1 == 11 || arg0->f04.b.b1 == 14) {
            func_80037780((((func_80033604() & 0xFF) << 2) + 0xC18) | 0x040F0000, arg0->f66, &arg0->f14, NULL);
            arg0->f207 = 1;
        }
        if (arg0->f04.b.b1 == 12) {
            arg0->f1E0 = 0;
            arg0->f1E4 = 0;
        }
        func_80077d18(3, arg0);
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x100);
        func_80032b5c(arg0, 0);
        arg0->f1E0 -= arg0->f1F4 * 20;
        arg0->f1F4++;
        if (arg0->f1E0 < 0) {
            arg0->f04.b.b2 = 2;
            arg0->f1F4 = func_80033604() & 7;
            p = arg0->f234;
            i = 10;
            do {
                p->f00 |= 0x2000;
                p->f124 = 0x1000;
                p->f126 = 0x1000;
                p->f128 = 0x1000;
                p++;
            } while (--i);
        }
        break;
    case 2:
        if (arg0->f1F4 == 30 || arg0->f1F4 == 60) {
            arg0->f1E8.b.b2 = 7;
            arg0->f1E8.b.b0++;
        }
        if (!(++arg0->f1F4 & 0x1F) && arg0->f207 == 0) {
            p = arg0->f234;
            vec.vx = ((func_80033604() & 0xFF) >> 1) + 0x40;
            vec.vy = 200;
            vec.vz = 0x40 - ((func_80033604() & 0xFF) >> 1);
            func_80037780(0x000805F4, (func_80033604() & 0xFF) << 4, &p->f38, &vec);
        }
        p = arg0->f234;
        i = 10;
        do {
            p->f124 += 10;
            p->f126 -= 40;
            p->f128 += 10;
            p++;
        } while (--i);
        p = arg0->f234;
        if (p->f60.b.b3 != 0x20) {
            i = 10;
            do {
                p->f60.w += 0xFFFEFFFF;
                p++;
            } while (--i);
            p--;
        }
        if ((s2->f18.w & 0x00FF0000) != 0x00200000) {
            s2->f18.w -= 0x00040000;
            s2->f18.w += 0x03000300;
            s2->f18.b.b3 = 1;
            s2->f04 += 10;
            s2->f06 += 10;
        }
        if (p->f126 < 0) {
            arg0->f04.b.b2 = 3;
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 3:
        arg0->f04.w = 0x07000000;
        break;
    }

    if (arg0->f2C < arg0->f25E) {
        arg0->f2C += 100;
        if (arg0->f2C >= arg0->f25E) {
            arg0->f2C = arg0->f25E;
        }
    }
}
