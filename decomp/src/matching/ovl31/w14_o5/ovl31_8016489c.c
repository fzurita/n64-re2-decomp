#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad0[0x38];
    MATRIX mtx;
    u8 pad58[0x120];
} Part31;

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
    u8 pad68[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x76];
    u8 f1A2;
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
    u8 pad1EC[8];
    s16 f1F4;
    u8 pad1F6[0x10];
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
    u8 pad2C2[0x12];
    s16 f2D4;
} Work31;

typedef struct {
    u8 pad0[0x199B8];
    void *f199B8;
    u8 pad199BC[0xEC];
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

typedef struct {
    u32 w;
} U32Wrap;

extern s16 func_80032d14(s16, s16, s16, s16);
extern void func_80032dbc(Work31 *, s32, s32, s32);
extern s32 func_80032e74(Work31 *, s32, s32, s32);
extern s32 func_8003307c(MATRIX *, void *, s32, SVECTOR *);
extern void func_800334c8(Work31 *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, MATRIX *, SVECTOR *);
extern void func_8004dcb8(Work31 *, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern void func_800667d4(VECTOR *, s32, s32, s32);
extern s16 func_80069f1c(VECTOR *, s32, s32, s32);
extern s32 func_8006a42c(void *, void *);
extern void func_80077d18(s32, Work31 *);
extern u32 func_80089d54(Work31 *, s32, s32, s32);
extern s16 ovl31_8016a87c(Work31 *, s32);
extern void ovl31_8016b9c8(Work31 *, s16, SVECTOR *);
extern u32 ovl31_8016bdc4(Work31 *, SVECTOR *, s16, u16);

extern GameState D_800c76b0;
extern U32Wrap D_800e1134;
extern s32 D_800e1158;
extern s32 D_8011270c;
extern s16 D_80112712;
extern SVECTOR ovl31_D_8016c280;

void ovl31_8016489c(Work31 *arg0, s32 arg1, s32 arg2) {
    VECTOR vec;
    SVECTOR sv1;
    SVECTOR sv2;

    arg0->f1F4++;
    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x06000700;
        arg0->f04.b.b2 = 1;
        arg0->f2C0 = 0;
        arg0->f207 = 0;
        arg0->f206 = 0;
        arg0->f2D4 = 0;
        arg0->f2B6 &= ~2;
        if (func_80033604() & 1) {
            arg0->f2B6 |= 4;
        }
        func_80052c6c(8, 100, 15);
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x10);
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f1E8.b.b1 == 0x13) {
            u32 dist;
            arg0->f04.b.b2 = 2;
            dist = ovl31_8016bdc4(arg0, &ovl31_D_8016c280, 1500, arg0->f2B6 & 0x20);
            sv1.vx = dist >> 4;
            if (sv1.vx < 400 && (func_80033604() & 1)) {
                sv1.vx = 400;
            }
            if (sv1.vx > 600) {
                sv1.vx = 600;
            }
            if (!(arg0->f28.w >= -20900 && arg0->f28.w <= -6200 &&
                  arg0->f30.w <= -7700 && arg0->f30.w >= -24500)) {
                if (!(func_80033604() & 3)) {
                    sv1.vx += 300;
                    func_80032dbc(arg0, ovl31_D_8016c280.vx, ovl31_D_8016c280.vz, -0x40);
                }
            }
            if (arg0->f2B6 & 0x20) {
                sv1.vx = dist / 21;
            }
            sv1.vz = 0;
            sv1.vy = -900;
            ovl31_8016b9c8(arg0, func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, ovl31_D_8016c280.vx, ovl31_D_8016c280.vz), &sv1);
            arg0->f2B6 |= 0x84;
            func_80032dbc(arg0, ovl31_D_8016c280.vx, ovl31_D_8016c280.vz, 0x20);
            arg0->f1F4 = 0;
            func_80077d18(2, arg0);
        }
        if (arg0->f1E8.b.b1 >= 0x10 && arg0->f2C >= -1499) {
            Part31 *p = &arg0->f234[10];
            sv2.vx = 1400;
            sv2.vy = 0;
            sv2.vz = 0;
            if (func_8003307c(&p->mtx, &D_800e1158, 1500, &sv2) != 0 && D_800c76b0.f19CEF == 0) {
                s32 dir;
                dir = ((D_800c76b0.f19AE6 - func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.f19AA8.h.lo, D_800c76b0.f19AB0.h.lo) + 0x400) & 0xFFF) < 0x800;
                func_80059e00(15, 1);
                D_800e1134.w = (dir << 16) + 0x02000000;
                D_800c76b0.f19CD0 = arg0;
                D_800c76b0.f19CEF |= 0x80;
                arg0->f206 = 6;
                func_80077d18(7, arg0);
                func_80052bd0(10, 0);
                func_80052c6c(5, 200, 4);
            }
        }
        break;
    case 2:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x200);
        arg0->f2C += arg0->f1E2;
        {
            u16 tmp = arg0->f1E2 + 0x78;
            arg0->f1E2 = tmp - arg0->f2C0;
        }
        arg0->f2C0 += 2;
        break;
    case 3:
        arg0->f1E8.w = 0x0D000F00;
        arg0->f04.b.b2 = 4;
    case 4:
        func_80032dbc(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x20);
        if (arg0->f2B6 & 0x10) {
            func_80032dbc(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x80);
        }
        func_80089d54(arg0, arg1, arg2, 0x100);
        arg0->f2C += arg0->f1E2;
        {
            u16 tmp = arg0->f1E2 + 0x78;
            arg0->f1E2 = tmp - arg0->f2C0;
        }
        arg0->f2C0 += 2;
        if (arg0->f1E2 > 0 && !(arg0->f2B6 & 0x10)) {
            arg0->f2B6 |= 0x10;
            arg0->f1E8.w = 0x0E000F00;
        }
        arg0->f28.w += arg0->f1E0;
        arg0->f30.w += arg0->f1E4;
        func_8004dcb8(arg0, 0x400);
        arg0->f28.w -= arg0->f1E0;
        arg0->f30.w -= arg0->f1E4;
        if (arg0->f2C > arg0->f25E) {
            arg0->f2C = arg0->f25E;
            arg0->f1E2 = 0;
            arg0->f04.w = 0x01060000;
        }
        vec.vx = arg0->f120;
        vec.vy = arg0->f124;
        vec.vz = arg0->f128;
        func_800667d4(&vec, 1700, 1 << arg0->f1A2, 0x1100);
        if (D_800c76b0.f199B8 != NULL && !(arg0->f2B6 & 8) && arg0->f2C < -3200 &&
            func_80032e74(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x40) != 0) {
            arg0->f04.w = 0x01070000;
            arg0->f2B6 |= 8;
            arg0->f2BB = func_8006a42c(&arg0->f28, D_800c76b0.f199B8);
            arg0->f2B4 = ovl31_8016a87c(arg0, arg0->f2BB & 1);
        }
        if ((arg0->f2B6 & 0x10) && arg0->f2C >= -1999) {
            Part31 *p = &arg0->f234[10];
            sv2.vx = 1000;
            sv2.vy = 0;
            sv2.vz = 0;
            if (func_8003307c(&p->mtx, &D_800e1158, 2000, &sv2) != 0 && D_800c76b0.f19CEF == 0) {
                s32 dir;
                dir = ((D_800c76b0.f19AE6 - func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.f19AA8.h.lo, D_800c76b0.f19AB0.h.lo) + 0x400) & 0xFFF) < 0x800;
                if (func_80059e00(30, 0) != 2) {
                    D_800e1134.w = ((dir | 2) << 16) + 0x02000000;
                } else {
                    D_800e1134.w = 0x03000000;
                    arg0->f26F |= 0x80;
                }
                D_800c76b0.f19CD0 = arg0;
                D_800c76b0.f19CEF |= 0x80;
                arg0->f206 = 6;
                arg0->f2B6 |= 2;
                func_80077d18(7, arg0);
                func_80052bd0(8, 0);
                func_80052c6c(13, 250, 2);
            }
        }
        {
            s16 y = func_80069f1c(&vec, 1400, 0x400, 0);
            if (D_8011270c != 0) {
                y = D_80112712;
            }
            if (y == 0) {
                arg0->f1A2 = 0;
            }
        }
        if (arg0->f2C >= -3599) {
            arg0->f1A2 = 0;
        }
        break;
    }
    if (arg0->f206 != 0) {
        Part31 *p;
        arg0->f206--;
        sv2.vx = 1900;
        sv2.vy = 0x100 - (func_80033604() & 0xFF) * 2;
        sv2.vz = 0x100 - (func_80033604() & 0xFF) * 2;
        p = &arg0->f234[10];
        func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, arg0->f66, &p->mtx, &sv2);
        sv2.vx = 2000;
        func_80037780(((func_80033604() & 0xFF) * 4) | 0x11000, arg0->f66, &p->mtx, &sv2);
        p = D_800c76b0.f19CB4;
        sv2.vx = 0x100 - (func_80033604() & 0xFF) * 2;
        sv2.vy = -200;
        sv2.vz = 0x100 - (func_80033604() & 0xFF) * 2;
        func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, 0, &p->mtx, &sv2);
    }
    arg0->f28.w += arg0->f1E0;
    arg0->f30.w += arg0->f1E4;
}
