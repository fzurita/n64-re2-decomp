#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 f28;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x8];
    void *f70;
    u8 pad74[0x164];
    s16 f1D8;
    s16 f1DA;
    s16 f1DC;
    u8 pad1DE[0x2];
    s16 f1E0;
    u8 pad1E2[0xD2];
    s16 f2B4;
    s16 f2B6;
    s16 f2B8;
    u16 f2BA;
} Work;

extern s16 func_80032d14(s16, s16, s16, s16);
extern s16 func_80032f64(Work *, s16, s32);
extern s32 func_80033604(void);
extern s32 func_800408c0(s16);
extern s32 func_80040968(s16);
extern void func_80040e58(s16 *, void *);
extern void func_80077d18(s32, Work *);
extern void func_800837d0(s16, SVECTOR *, SVECTOR *);

void ovl21_80162338(Work *arg0) {
    SVECTOR sp10;
    s16 d;

    arg0->f2BA |= 8;
    switch (arg0->state.b.b2) {
    case 0:
        arg0->f2B4 = func_80032d14(-0x6270, -0x708, arg0->z.s.lo, arg0->y.s.lo);
        arg0->f1E0 = 0;
        arg0->state.b.b2++;
    case 1:
        if (!(func_80033604() & 3)) {
            if (arg0->y.l < -0x708 && !(func_80033604() & 3)) {
                arg0->state.w = 0x01020000;
            } else {
                arg0->state.w = 0x01000000;
            }
            return;
        }
        if ((func_80033604() & 3) == 2) {
            func_80077d18(0, arg0);
        }
        arg0->f2B8 = (s16)(arg0->f66 - 0x400) + (func_80033604() & 0xFF) * 8;
        arg0->state.b.b2++;
    case 2:
        if (arg0->f1E0 < 0x8C) {
            arg0->f1E0 += 0x14;
        }
        sp10.vz = arg0->f1E0;
        sp10.vx = 0;
        sp10.vy = 0;
        d = func_80032f64(arg0, arg0->f2B8, 0x20);
        if (d == 0) {
            arg0->state.b.b2 = 1;
        }
        arg0->f66 += d;
        func_800837d0(arg0->f66, &sp10, &sp10);
        arg0->f2B6 = (sp10.vz * 0x64000) / 1130400;
        arg0->f2B4 = (arg0->f2B4 + arg0->f2B6) & 0xFFF;
        arg0->f28 += sp10.vx;
        arg0->z.l = (func_800408c0(arg0->f2B4) * 0x708) / 4096 - 0x6270;
        arg0->y.l = (-(func_80040968(arg0->f2B4) * 0x708)) / 4096 - 0x708;
        arg0->f1DA = 0xC00;
        arg0->f1DC = 0xC00 - arg0->f2B4;
        func_80040e58(&arg0->f1D8, arg0->f70);
        break;
    }
}
