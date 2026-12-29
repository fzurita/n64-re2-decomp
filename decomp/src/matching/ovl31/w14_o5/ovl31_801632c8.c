#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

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
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x1C];
    Part31 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
    u8 pad2B8[2];
    u8 f2BA;
    u8 pad2BB[0x13];
    u8 f2CE;
} Work31;

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x68];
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
    u8 pad19AE8[0x18A];
    s16 f19C72;
    u8 pad19C74[0x40];
    Part31 *f19CB4;
    u8 pad19CB8[0x18];
    Work31 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GameState;

typedef struct {
    u32 w;
} U32Wrap;

extern void func_80032b5c(Work31 *, s32);
extern s16 func_80032d14(s16, s16, s16, s16);
extern void func_80032dbc(Work31 *, s32, s32, s32);
extern s32 func_80032e74(Work31 *, s32, s32, s32);
extern s32 func_8003307c(MATRIX *, void *, s32, SVECTOR *);
extern void func_800334c8(Work31 *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, MATRIX *, SVECTOR *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern void func_80069f1c(s32 *, s32, s32, s32);
extern void func_80077d18(s32, Work31 *);
extern s32 func_80089d54(Work31 *, s32, s32, s32);
extern void ovl31_801671dc(Work31 *, s32);
extern void ovl31_8016a8c0(Work31 *, MATRIX *);
extern void ovl31_8016a978(Work31 *, MATRIX *);

extern GameState D_800c76b0;
extern U32Wrap D_800e1134;
extern s32 D_800e1158;
extern s32 D_8011270c;
extern u8 ovl31_D_8016c4d8[][2];

void ovl31_801632c8(Work31 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;
    Part31 *p;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f206 = ((s32)(func_80033604() & 0xFF) >> (func_80033604() & 7)) & 1;
        if (arg0->f28C < 2500) {
            arg0->f206 = 1;
        }
        arg0->f207 = 0;
        arg0->f04.b.b2 = 1;
        arg0->f1E8.w = ((arg0->f206 + 3) << 24) + 0xF00;
        func_80032dbc(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x20);
        arg0->f1F6 = 0;
        arg0->f1F4 = 0;
        arg0->f2CE = 0;
        arg0->f2B6 &= ~2;
        func_80077d18(0, arg0);
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            if ((arg0->f2B6 & 2) || D_800c76b0.f19C72 < 0) {
                arg0->f04.b.b2 = 2;
                return;
            }
            arg0->f04.w = 0x01010000;
            arg0->f2BA = 10;
        }
        if (arg0->f1F6 == 0 && arg0->f28C < 4000 &&
            func_80032e74(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x200) == 0 &&
            arg0->f1E8.b.b1 == ovl31_D_8016c4d8[arg0->f206][0] &&
            D_800c76b0.f19C72 >= 0) {
            arg0->f1F6 = 1;
            arg0->f206 = ~arg0->f206 & 1;
            arg0->f1E8.w = ((arg0->f206 + 3) << 24) + (ovl31_D_8016c4d8[arg0->f206 ^ 1][1] << 16) + 0xF00;
            func_800334c8(arg0, arg1, arg2, 0);
            func_800334c8(arg0, arg1, arg2, 0);
            func_80032dbc(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x20);
            if (D_800c76b0.f19C72 >= 0) {
                D_800c76b0.f19CEF &= 0x7F;
            }
        }
        if (*arg0->f214 & 0x10000) {
            s32 hit;
            func_80032dbc(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x80);
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            sv2.vx = 0;
            sv2.vy = 600;
            sv2.vz = 0;
            if (arg0->f206 == 0) {
                ovl31_8016a8c0(arg0, &mtx);
            } else {
                ovl31_8016a978(arg0, &mtx);
            }
            hit = 0;
            if (func_8003307c(&mtx, &D_800e1158, 1700, &sv1) != 0 ||
                func_8003307c(&mtx, &D_800e1158, 1500, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && D_800c76b0.f19CEF == 0) {
                u8 dir;
                s16 ang;
                ang = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.f19AA8.h.lo, D_800c76b0.f19AB0.h.lo) - 0x400;
                dir = ((D_800c76b0.f19AE6 - ang + 0x400) & 0xFFF) < 0x800;
                if (arg0->f206 != 0) {
                    dir ^= 1;
                }
                if (func_80059e00(15, 0) != 2) {
                    D_800e1134.w = ((dir | 2) << 16) + 0x02000000;
                } else {
                    D_800e1134.w = (arg0->f206 << 16) + 0x06000000;
                    arg0->f26F |= 0x80;
                    D_800c76b0.f19A3C |= 0x100;
                }
                D_800c76b0.f19CD0 = arg0;
                D_800c76b0.f19CEF |= 0x80;
                arg0->f207 = 6;
                arg0->f1F4 = arg0->f206;
                func_80077d18(3, arg0);
                ovl31_801671dc(arg0, arg0->f206);
                arg0->f2B6 |= 2;
                func_80052bd0(8, 0);
                func_80052c6c(8, 250, 4);
            }
            sv1.vx = 0;
            sv1.vy = -500;
            sv1.vz = 0;
            func_8004276c(&mtx, &sv1, &sv1);
            mtx.t[0] += sv1.vx;
            mtx.t[1] += sv1.vy;
            mtx.t[2] += sv1.vz;
            func_80069f1c(mtx.t, 600, 0x8000, 1);
            if (D_8011270c != 0) {
                p = &arg0->f234[19 - arg0->f206 * 5];
                sv1.vx = 0;
                sv1.vy = -500;
                sv1.vz = 0;
                func_80037780(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vx -= (func_80033604() & 0x7F) - 0x40;
                func_80037780(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vy -= (func_80033604() & 0xFF) - 0x80;
                func_80037780(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vz -= (func_80033604() & 0x7F) - 0x40;
                func_80037780(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                if (arg0->f2CE == 0) {
                    func_80077d18(4, arg0);
                    arg0->f2CE = 7;
                }
            }
        }
        if (arg0->f2CE != 0) {
            arg0->f2CE--;
        }
        if (arg0->f207 != 0) {
            arg0->f207--;
            if (arg0->f1F4 == 0) {
                ovl31_8016a8c0(arg0, &mtx);
            } else {
                ovl31_8016a978(arg0, &mtx);
            }
            sv1.vx = 0x100 - (func_80033604() & 0xFF) * 2;
            sv1.vy = 0x4E8 - (func_80033604() & 0xFF) * 2;
            sv1.vz = 0x100 - (func_80033604() & 0xFF) * 2;
            p = &arg0->f234[19 - arg0->f1F4 * 5];
            p->mtx = mtx;
            func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, arg0->f66, &p->mtx, &sv1);
            p = D_800c76b0.f19CB4;
            sv1.vx = 0x100 - (func_80033604() & 0xFF) * 2;
            sv1.vy = -200;
            sv1.vz = 0x100 - (func_80033604() & 0xFF) * 2;
            func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, 0, &p->mtx, &sv1);
            p = &D_800c76b0.f19CB4[8];
            sv1.vx = 0x100 - (func_80033604() & 0xFF) * 2;
            sv1.vy = 0;
            sv1.vz = 0x100 - (func_80033604() & 0xFF) * 2;
            func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, 0, &p->mtx, &sv1);
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        arg0->f1E8.w = 0x09000F00;
        arg0->f04.b.b2 = 3;
    case 3:
        if (arg0->f1E8.b.b2 != 0) {
            func_80032dbc(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x20);
        }
        if (arg0->f1E8.b.b1 >= 0x1A &&
            (func_80032e74(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x338) != 0 || arg0->f28C > 5000)) {
            if (D_800c76b0.f19C72 >= 0) {
                arg0->f04.w = 0x01010000;
                arg0->f2BA = 5;
            } else {
                arg0->f04.b.b2 = 4;
                return;
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            if (D_800c76b0.f19C72 >= 0) {
                arg0->f04.w = 0x01010000;
                arg0->f2BA = 10;
            } else {
                arg0->f04.b.b2 = 4;
                return;
            }
        }
        func_80032b5c(arg0, 0);
        break;
    case 4:
        break;
    }
}
