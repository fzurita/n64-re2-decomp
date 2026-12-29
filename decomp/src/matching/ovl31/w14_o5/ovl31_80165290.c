#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part31;

typedef struct Work31 Work31;
struct Work31 {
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
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13A];
    s8 f1A2;
    u8 pad1A3[0x3D];
    s16 f1E0;
    s16 f1E2;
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
    u8 pad1EC[0x1A];
    s8 f206;
    s8 f207;
    u8 pad208[0x2C];
    Part31 *f234;
    u8 pad238[0x26];
    s16 f25E;
    u8 pad260[0xF];
    u8 f26F;
    u8 pad270[0x44];
    s16 f2B4;
    u16 f2B6;
    u8 pad2B8[3];
    u8 f2BB;
    u8 pad2BC[4];
    u16 f2C0;
};

typedef struct {
    u8 pad0[0x19AA8];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AA8;
    u8 pad19AAC[4];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AB0;
    u8 pad19AB4[0x32];
    s16 f19AE6;
    u8 pad19AE8[0x1CC];
    Part31 *f19CB4;
    u8 pad19CB8[0x18];
    Work31 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GameState;

extern void func_80032b5c(Work31 *, s32);
extern s16 func_80032d14(s16, s16, s16, s16);
extern void func_80032dbc(Work31 *, s32, s32, s32);
extern s32 func_80032e74(Work31 *, s32, s32, s32);
extern void func_80032ef4(Work31 *, s16, s32);
extern s32 func_8003307c(void *, void *, s32, SVECTOR *);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_8004dcb8(Work31 *, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern void func_80077d18(s32, Work31 *);
extern s32 func_80089d54(Work31 *, s32, s32, s32);

extern GameState D_800c76b0;
extern u32 D_800e1134;
extern s32 D_800e1158;
extern s16 ovl31_D_8016c4dc[];

void ovl31_80165290(Work31 *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    Part31 *p;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x07000F00;
        arg0->f207 = 0;
        arg0->f04.b.b2 = 1;
        if (arg0->f2B4 == ovl31_D_8016c4dc[arg0->f2BB]) {
            arg0->f1E8.w = 0x10000F00;
            arg0->f207 = 1;
        }
        arg0->f1E0 = 400;
        arg0->f1E4 = 0;
        arg0->f1A2 = 0;
        arg0->f206 = 0;
    case 1:
        if (arg0->f1E8.b.b1 < 15) {
            func_80032ef4(arg0, arg0->f2B4, 0x80);
            func_80032b5c(arg0, 0);
            arg0->f1E0 -= 40;
            if (arg0->f1E0 < 0) {
                arg0->f1E0 = 0;
            }
        }
        if ((u32)(arg0->f1E8.b.b1 - 14) < 8U) {
            s32 r = func_80033604() & 0x7F;
            arg0->f2C += 20;
            arg0->f2C += r;
        }
        if (arg0->f1E8.b.b1 >= 22) {
            s16 d = func_80032e74(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x80);
            if (arg0->f207 != 0) {
                if (d > 0) {
                    arg0->f66 += d;
                }
            }
            if (arg0->f207 == 0) {
                if (d < 0) {
                    arg0->f66 += d;
                }
            }
            arg0->f1E0 += 100;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b.b2 = 2;
            arg0->f1E2 = 100;
            arg0->f1E8.w = 0x0E000300;
            arg0->f2B6 &= ~0x10;
        }
        break;
    case 2:
        func_80032dbc(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x20);
        func_80089d54(arg0, arg1, arg2, 0x400);
        arg0->f2C += arg0->f1E2;
        {
            s16 t = arg0->f1E2 + 120;
            arg0->f1E2 = t - arg0->f2C0;
            arg0->f2C0 += 2;
        }
        arg0->f28.w += arg0->f1E0;
        arg0->f30.w += arg0->f1E4;
        func_8004dcb8(arg0, 0x400);
        arg0->f28.w -= arg0->f1E0;
        arg0->f30.w -= arg0->f1E4;
        if (arg0->f25E < arg0->f2C) {
            arg0->f2C = arg0->f25E;
            arg0->f1E2 = 0;
            arg0->f04.w = 0x01060000;
        }
        if (arg0->f2C >= -1499) {
            p = &arg0->f234[10];
            vec.vx = 1000;
            vec.vy = 0;
            vec.vz = 0;
            if (func_8003307c(&p->f38, &D_800e1158, 2000, &vec) != 0 && D_800c76b0.f19CEF == 0) {
                s32 back = (((D_800c76b0.f19AE6 - func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.f19AA8.h.lo, D_800c76b0.f19AB0.h.lo)) + 0x400) & 0xFFF) < 0x800;
                if (func_80059e00(30, 0) != 2) {
                    D_800e1134 = ((back | 2) << 16) + 0x02000000;
                } else {
                    D_800e1134 = 0x03000000;
                    arg0->f26F |= 0x80;
                }
                D_800c76b0.f19CD0 = arg0;
                D_800c76b0.f19CEF |= 0x80;
                arg0->f206 = 6;
                func_80077d18(6, arg0);
                arg0->f2B6 |= 2;
                func_80052bd0(8, 0);
                func_80052c6c(13, 250, 2);
            }
        }
        break;
    }
    if (arg0->f206 != 0) {
        arg0->f206--;
        vec.vx = 1900;
        vec.vy = 0x100 - ((func_80033604() & 0xFF) << 1);
        vec.vz = 0x100 - ((func_80033604() & 0xFF) << 1);
        p = &arg0->f234[10];
        func_80037780(((func_80033604() & 0xFF) << 2) | 0x1000, arg0->f66, &p->f38, &vec);
        vec.vx = 2000;
        func_80037780(((func_80033604() & 0xFF) << 2) | 0x11000, arg0->f66, &p->f38, &vec);
        p = D_800c76b0.f19CB4;
        vec.vx = 0x100 - ((func_80033604() & 0xFF) << 1);
        vec.vy = -200;
        vec.vz = 0x100 - ((func_80033604() & 0xFF) << 1);
        func_80037780(((func_80033604() & 0xFF) << 2) | 0x1000, 0, &p->f38, &vec);
    }
}
