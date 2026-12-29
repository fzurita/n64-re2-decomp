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
} Part28;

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
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    u8 pad1E2[6];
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
    u8 pad1F8[0xF];
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part28 *f234;
    u8 pad238[0x28];
    s16 f260;
    s16 f262;
    u8 pad264[0x28];
    u32 f28C;
    u8 pad290[0x26];
    s8 f2B6;
    u8 pad2B7;
    u16 f2B8;
} Work28;

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x68];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1BE];
    s16 f19C72;
    u8 pad19C74[0x30];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[8];
    Part28 *f19CB4;
    u8 pad19CB8[0x18];
    Work28 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GameState;

extern void func_80032b5c(Work28 *, s32);
extern void func_80032dbc(Work28 *, s32, s32, s32);
extern s32 func_80032e74(Work28 *, s32, s32, s32);
extern s32 func_8003307c(MATRIX *, void *, s32, SVECTOR *);
extern void func_800334c8(Work28 *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, MATRIX *, SVECTOR *);
extern void func_80059e00(s32, s32);
extern void func_80069f1c(s32 *, s32, s32, s32);
extern void func_80077d18(s32, Work28 *);
extern s32 func_80089d54(Work28 *, s32, s32, s32);
extern void ovl28_80168cb4(Work28 *, MATRIX *);

extern GameState D_800c76b0;
extern u32 D_800e1134;
extern s32 D_800e1158;
extern s32 D_8011270c;

void ovl28_801637b0(Work28 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x01001F00;
        if (arg0->f2B8 & 1) {
            arg0->f1E8.w = 0x0C001F00;
        }
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 60;
        arg0->f1F6 = 90;
        arg0->f207 = 0;
    case 1:
        {
            u32 dist;
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
            func_800334c8(arg0, arg1, arg2, 1);
            if (arg0->f1E8.b.b2 >= 0x15) {
                arg0->f1E0 >>= 1;
            }
            func_80089d54(arg0, arg1, arg2, 0x10080);
            dist = arg0->f28C;
            if (dist > 2400) {
                arg0->f1E0 >>= 1;
            }
            if (arg0->f1F4 == 0 || --arg0->f1F4 == 0) {
                if (dist > 2000) {
                    if (dist < 3300 &&
                        func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100) == 0) {
                        arg0->f04.b.b2 = 2;
                    }
                }
            }
            if (dist > 2000 && dist < 3300 &&
                func_80032e74(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x100) == 0) {
                arg0->f207 = 1;
            }
            if (--arg0->f1F6 == -1) {
                if (arg0->f207 == 0) {
                    arg0->f04.w = 0x01010000;
                    if (!(func_80033604() & 1)) {
                        arg0->f04.w = 0x01080000;
                    }
                } else {
                    arg0->f04.b.b2 = 2;
                }
                arg0->f2B6 = 10;
            }
            func_80032b5c(arg0, 0);
        }
        break;
    case 2:
        arg0->f1E8.w = 0x06000F00;
        if (arg0->f2B8 & 1) {
            arg0->f1E8.b.b1 = 10;
        }
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f04.b.b2 = 3;
        arg0->f207 = 0;
    case 3:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b.b2 = 4;
            if (arg0->f207 == 0) {
                arg0->f04.w = 0x01010000;
                arg0->f2B6 = 10;
                if (!(func_80033604() & 1)) {
                    arg0->f04.w = 0x01080000;
                }
            }
        }
        func_80032b5c(arg0, 0);
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            ovl28_80168cb4(arg0, &mtx);
            if (*arg0->f214 & 0x10000) {
                func_80069f1c(mtx.t, 200, 0x8000, 1);
                if (D_8011270c != 0) {
                    Part28 *p = &arg0->f234[6];
                    arg0->f04.w = 0x01060000;
                    arg0->f2B6 = 30;
                    sv1.vx = 800;
                    sv1.vy = 0x183;
                    sv1.vz = 0;
                    p->mtx = mtx;
                    func_80037780(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                    sv1.vx -= (func_80033604() & 0x7F) - 0x40;
                    func_80037780(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                    sv1.vy -= (func_80033604() & 0xFF) - 0x80;
                    func_80037780(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                    sv1.vz -= (func_80033604() & 0x7F) - 0x40;
                    func_80037780(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                    return;
                }
            }
            hit = 0;
            sv1.vx = 300;
            sv1.vy = 0x183;
            sv1.vz = 0;
            sv2.vx = 1100;
            sv2.vy = 0x183;
            sv2.vz = 0;
            if (func_8003307c(&mtx, &D_800e1158, 600, &sv1) != 0 ||
                func_8003307c(&mtx, &D_800e1158, 600, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && D_800c76b0.f19C72 >= 0) {
                func_80059e00(500, 0);
                D_800c76b0.f19CD0 = arg0;
                D_800c76b0.f19A3C |= 0x100;
                D_800c76b0.f19CEF |= 0x80;
                D_800c76b0.f19CA4 = arg0->f224;
                D_800e1134 = 0x06000000;
                D_800c76b0.f19CA8 = arg0->f228;
                arg0->f207 = 1;
                arg0->f2B8 &= ~1;
                func_80077d18(1, arg0);
            }
        }
        return;
    case 4:
        arg0->f1E8.w = 0x01001F00;
        arg0->f04.b.b2 = 5;
        arg0->f1F4 = 60;
    case 5:
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        func_800334c8(arg0, arg1, arg2, 1);
        if (arg0->f1E8.b.b2 >= 0x15) {
            arg0->f1E0 >>= 1;
        }
        func_80089d54(arg0, arg1, arg2, 0x10080);
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.b2 = 6;
        }
        func_80032b5c(arg0, 0);
        break;
    case 6:
        arg0->f1E8.w = 0x06000F00;
        arg0->f04.b.b2 = 7;
        arg0->f207 = 0;
    case 7:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b.b2 = 8;
        }
        if ((*arg0->f214 & 0x20000) && arg0->f207 == 0) {
            func_80077d18(1, arg0);
            arg0->f207 = 1;
            func_80037780(0x21000, arg0->f66, &D_800c76b0.f19CB4[0].mtx, NULL);
            func_80037780(0x21000, arg0->f66, &D_800c76b0.f19CB4[8].mtx, NULL);
        }
        func_80032b5c(arg0, 0);
        break;
    case 8:
        arg0->f04.b.b2 = 9;
        arg0->f1E8.w = 0x13001F00;
    case 9:
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f1E8.b.b2 = 0x1C;
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        break;
    case 10:
        arg0->f1E8.w = 0x01001F00;
        arg0->f04.b.b2 = 11;
    case 11:
        func_80032dbc(arg0, arg0->f260, arg0->f262, -0x20);
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x80);
        func_80032b5c(arg0, 0);
        break;
    }
}
