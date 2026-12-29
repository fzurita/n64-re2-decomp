#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad00[0xC];
    s16 f0C;
    s16 pad0E;
    s16 f10;
} Sub120;

typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0xD9];
    s8 f111;
    s8 f112;
    u8 pad113[0x9];
    s16 f11C;
    s16 f11E;
    Sub120 *f120;
    s16 f124;
} Part;

typedef struct {
    u8 pad00[0x2B5];
    u8 f2B5;
} Work;

extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern void func_80066288(Work *, Part *);

void ovl28_80165920(Work *arg0, Part *arg1) {
    SVECTOR vec;

    switch (arg0->f2B5) {
    case 0:
        arg1->f11C = 0x1000;
        arg0->f2B5 = 1;
        arg1->f112 = 1;
        arg1->f11E = (func_80033604() & 3) + 1;
        arg1->f111 = 0x1E;
        arg1->f00 &= ~0x4000;
    case 1:
        if (--arg1->f111 == -1) {
            arg0->f2B5 = 2;
            arg1->f111 = 0x3C;
        }
        break;
    case 2:
        arg1->f124 -= 0x14;
        if (--arg1->f111 == -1) {
            arg0->f2B5 = 3;
        }
        break;
    case 3:
        arg1->f124 -= 0x200;
        if (arg1->f124 < 0) {
            arg0->f2B5 = 4;
            arg1->f00 |= 0x4000;
        }
        break;
    case 4:
        break;
    }

    arg1->f120->f0C = 0x1000 - arg1->f11C;
    arg1->f120->f10 = arg1->f11C;
    func_80066288(arg0, arg1);
    arg1->f11C += arg1->f112 * 0x400;

    vec.vx = 0x10;
    vec.vy = 0x70;
    vec.vz = 0;

    if (arg0->f2B5 < 4) {
        if (--arg1->f11E == -1) {
            arg1->f112 *= -1;
            arg1->f11E = (func_80033604() & 3) + 1;
            func_80037780(((func_80033604() & 0xFF) + 0xDDC) | 0x140000, 0, arg1->f38, &vec);
        }
        if (arg1->f11C < 0) {
            arg1->f112 = 1;
            arg1->f11E = (func_80033604() & 3) + 1;
            arg1->f11C += arg1->f112 * 0x400;
            func_80037780(((func_80033604() & 0xFF) + 0xDDC) | 0x140000, 0, arg1->f38, &vec);
        }
        if (arg1->f11C > 0x1000) {
            arg1->f112 = -1;
            arg1->f11E = (func_80033604() & 3) + 1;
            arg1->f11C += arg1->f112 * 0x400;
            func_80037780(((func_80033604() & 0xFF) + 0xDDC) | 0x140000, 0, arg1->f38, &vec);
        }
    }
}
