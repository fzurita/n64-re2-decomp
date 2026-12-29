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
    u8 f38[0xF8];
    u32 f130;
    u32 f134;
    u8 pad138[0x40];
} Part29;

typedef struct {
    u8 pad0[6];
    u8 f06;
    u8 pad07[0x21];
    u8 f28[0x3E];
    s16 f66;
    u8 pad68[0x180];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x3E];
    Part29 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work29;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x86];
        u16 f1AE6;
    } s18000;
} GameState;

extern void func_8003331c(Work29 *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80077adc(s32, void *);
extern void func_80077f30(s32, s32, Work29 *);
extern u32 func_80089d54(Work29 *, s32, s32, s32);
extern GameState D_800c76b0;

void ovl29_80168ae4(Work29 *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    Part29 *p;

    switch (arg0->f06) {
    case 0:
        arg0->f1E8.w = 0x700;
        D_800c76b0.s18000.f1A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f06 = 1;
        arg0->f26F |= 0x80;
        func_80052bd0(30, 0);
        func_80052c6c(15, 120, 15);
    case 1:
        if (arg0->f1E8.b.b1 == 10) {
            func_80077adc(0x04030001, &arg0->f28);
            p = &arg0->f234[8];
            p->f00 |= 0x80;
            p->f130 = 0x30;
            p->f134 = 0x101030;
            p = arg0->f234;
            p->f130 = 0x60;
            p->f134 = 0x101030;
            p->f00 |= 0x80;
            func_80052c6c(10, 250, 0);
            func_80052d10(30, 250, 110, 10);
            func_80052c6c(40, 110, 40);
            func_80052bd0(8, 10);
            func_80052bd0(3, 20);
            func_80052bd0(2, 25);
            func_80052bd0(3, 30);
            func_80052bd0(3, 35);
            func_80052bd0(5, 40);
            func_80052bd0(3, 55);
            func_80052bd0(3, 70);
        }
        D_800c76b0.s18000.f1AE6 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        D_800c76b0.s18000.f1AE6 -= 0x800;
        arg0->f06 += func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f1E8.b.b1 >= 7 && !(arg0->f1E8.b.b1 & 3)) {
            p = arg0->f234;
            vec.vx = 200;
            vec.vy = 0x148 - (func_80033604() & 0xFF);
            vec.vz = 0x100 - ((func_80033604() & 0xFF) << 1);
            func_80037780(((func_80033604() & 0xFF) << 2) | 0x1000, arg0->f66, &p->f38, &vec);
        }
        if (arg0->f1E8.b.b1 == 0x59 || arg0->f1E8.b.b1 == 0x62) {
            func_80077f30(2, 0, arg0);
            p = arg0->f234;
            vec.vx = 0x80 - (func_80033604() & 0xFF);
            vec.vy = 0x148 - (func_80033604() & 0xFF);
            vec.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780(((func_80033604() & 0xFF) << 2) + 0x1000,
                          (func_80033604() & 0xFF) << 4,
                          &p->f38, &vec);
            vec.vx = 0x80 - (func_80033604() & 0xFF);
            vec.vy = 0x148 - (func_80033604() & 0xFF);
            vec.vz = 0x80 - (func_80033604() & 0xFF);
            func_80037780(((func_80033604() & 0xFF) << 2) | 0x11000,
                          (func_80033604() & 0xFF) << 4,
                          &p->f38, &vec);
            func_80052bd0(3, 0);
            func_80052c6c(6, 250, 0);
            if (arg0->f1E8.b.b1 == 0x62) {
                func_80052d10(60, 250, 0, 6);
            }
        }
        break;
    case 2:
        arg0->f1F4 = 30;
        arg0->f06 = 3;
    case 3:
        if (--arg0->f1F4 == -1) {
            arg0->f06 = 4;
        }
        break;
    case 4:
        break;
    }
}
