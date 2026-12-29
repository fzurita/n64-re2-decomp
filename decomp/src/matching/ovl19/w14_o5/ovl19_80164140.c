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
    u8 f38[0x14];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[8];
    u32 f60;
    u8 pad64[0x114];
} Part19;

typedef struct Work19 Work19;
struct Work19 {
    u32 f00;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0xC];
    u8 f14[0x14];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13A];
    s8 f1A2;
    u8 pad1A3[0x3D];
    s16 f1E0;
    u8 pad1E2[2];
    s16 f1E4;
    u8 pad1E6[2];
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0xB];
    s16 f212;
    u8 pad214[0x20];
    Part19 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xE];
    u8 f26E;
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
};

typedef struct {
    u8 pad0[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[0x2C4];
    Work19 *f19D40;
} GameState;

extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_8004276c(void *, SVECTOR *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80077d18(s32, Work19 *);
extern void func_80089d54(Work19 *, s32, s32, s32);

extern GameState D_800c76b0;

void ovl19_80164140(Work19 *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    Part19 *p;
    Part19 *base;
    s32 i;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8 = 0x0C000000;
        arg0->f06 = 1;
        arg0->f1F4 = 30;
        arg0->f206 = 90;
        p = arg0->f234;
        i = 10;
        do {
            p->f60 = 0xC0C0C0;
            p++;
        } while (--i);
        func_80077d18(7, arg0);
    case 1:
        if (arg0->f206 == 60) {
            arg0->f234[1].f00 &= ~0x4000;
        }
        base = D_800c76b0.f19D40->f234;
        p = &base[4];
        vec.vx = arg0->f1F4;
        vec.vy = arg0->f1F4 / 5 + 60;
        vec.vz = 0x40 - (func_80033604() & 0x7F);
        func_8004276c(&base[4].f38, &vec, &vec);
        arg0->f28 = vec.vx + p->f4C;
        arg0->f2C = vec.vy + p->f50;
        arg0->f30 = vec.vz + p->f54;
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f1F4 += 5;
        if (--arg0->f206 == -1) {
            arg0->f06 = 2;
        }
        break;
    case 2:
        arg0->f1F4 = 0;
        arg0->f06 = 3;
        arg0->f234[4].f00 &= ~0x4000;
        arg0->f234[5].f00 &= ~0x4000;
        arg0->f234[6].f00 &= ~0x4000;
        arg0->f234[7].f00 &= ~0x4000;
        arg0->f234[8].f00 &= ~0x4000;
        arg0->f234[9].f00 &= ~0x4000;
        func_80077d18(7, arg0);
    case 3:
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f2C += arg0->f1F4;
        arg0->f1F4 += 30;
        if (arg0->f25E < arg0->f2C) {
            arg0->f06 = 4;
            arg0->f1A2 = 3;
            arg0->f2C = arg0->f25E;
            arg0->f26F &= 0x7F;
        }
        break;
    case 4:
        arg0->f1E8 = 0x0B000300;
        arg0->f1F4 = (func_80033604() & 0x1F) + 120;
        arg0->f06 = 5;
        arg0->f1F6 = 1;
        arg0->f00 |= 0x04000000;
        func_80077d18(5, arg0);
    case 5:
        arg0->f212 += 18 + arg0->f1F6 * 30;
        arg0->f1F6 *= -1;
        if (arg0->f212 > 0x1000) {
            arg0->f212 = 0x1000;
        }
        if (arg0->f1F4 == 60) {
            arg0->f1E8 = 0x09000300;
        }
        if ((arg0->f1F4 & 0x3F) && !(func_80033604() & 0x1F)) {
            func_80077d18(5, arg0);
        }
        arg0->f1E0 = 16 - (func_80033604() & 0x1F);
        arg0->f1E4 = 16 - (func_80033604() & 0x1F);
        arg0->f28 += arg0->f1E0;
        arg0->f30 += arg0->f1E4;
        arg0->f66 -= (func_80033604() & 0xFF) - 0x80;
        if (arg0->f1F4 < 90) {
            i = 10;
            p = arg0->f234;
            do {
                p->f60 += 0xFFFEFEFF;
                p++;
            } while (--i);
        }
        func_80089d54(arg0, arg1, arg2, 0x400);
        if (--arg0->f1F4 == -1) {
            *(u32 *)&arg0->f04 = 0x01010000;
            arg0->f1E0 = 80;
            arg0->f00 &= ~0x800;
        }
        if (arg0->f28C < 400U && (D_800c76b0.f19A7A & 6)) {
            *(u32 *)&arg0->f04 = 0x03010100;
            arg0->f26E = 0;
            arg0->f1E0 = 0;
            func_80037780(0x00081FA0, (func_80033604() & 0xFF) << 4, &arg0->f14, NULL);
            func_80037780(0x000817D0, (func_80033604() & 0xFF) << 4, &arg0->f14, NULL);
            func_80037780(0x000817D0, (func_80033604() & 0xFF) << 4, &arg0->f14, NULL);
            arg0->f1E8 = ((func_80033604() & 7) << 16) + 0x09000000;
            arg0->f1F4 = 0;
            func_80052bd0(1, 0);
            func_80052c6c(5, 80, 0);
        }
        break;
    }
}
