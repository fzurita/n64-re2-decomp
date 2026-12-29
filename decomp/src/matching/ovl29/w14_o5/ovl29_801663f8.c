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
} Part29;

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
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0xC];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part29 *f234;
    u8 pad238[0x7E];
    s8 f2B6;
    u8 pad2B7;
    u16 f2B8;
} Work29;

typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x48];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x1F0];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[8];
    Part29 *f19CB4;
    u8 pad19CB8[0x18];
    Work29 *f19CD0;
    u8 pad19CD4[8];
    u8 f19CDC;
    u8 pad19CDD[0x12];
    u8 f19CEF;
} GameState;

extern void func_80032b5c(Work29 *, s32);
extern void func_80032dbc(Work29 *, s32, s32, s32);
extern s32 func_8003307c(MATRIX *, void *, s32, SVECTOR *);
extern void func_800334c8(Work29 *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, MATRIX *, SVECTOR *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80059e00(s32, s32);
extern void func_80069f1c(s32 *, s32, s32, s32);
extern void func_80077d18(s32, Work29 *);
extern s32 func_80089d54(Work29 *, s32, s32, s32);
extern void ovl29_80169528(Work29 *, MATRIX *);

extern GameState D_800c76b0;
extern u32 D_800e1134;
extern s32 D_800e1158;
extern s32 D_8011270c;

void ovl29_801663f8(Work29 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x09010700;
        arg0->f04.b.b2 = 1;
        arg0->f207 = 0;
        func_800334c8(arg0, arg1, arg2, 0);
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        arg0->f206 = 0;
        arg0->f1F6 = 0;
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f2B6 = 10;
            arg0->f2B8 &= ~0x80;
        }
        func_80032b5c(arg0, 0);
        if (arg0->f207 == 0) {
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
        }
        ovl29_80169528(arg0, &mtx);
        if (*arg0->f214 & 0x30000) {
            s32 hit;
            arg0->f2B8 |= 0x80;
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x20);
            hit = 0;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            sv2.vx = 0;
            sv2.vy = 500;
            sv2.vz = 0;
            if (func_8003307c(&mtx, &D_800e1158, 0x320, &sv1) != 0 ||
                func_8003307c(&mtx, &D_800e1158, 0x320, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && D_800c76b0.f19CEF == 0) {
                func_80059e00(30, 1);
                D_800c76b0.f19CD0 = arg0;
                D_800c76b0.f19CDC |= 0x12;
                D_800c76b0.f19CEF |= 0x80;
                D_800c76b0.f19CA4 = arg0->f224;
                D_800e1134 = 0x02020000;
                D_800c76b0.f19CA8 = arg0->f228;
                arg0->f206 = 5;
                arg0->f2B8 &= ~1;
                func_80077d18(4, arg0);
                func_80052bd0(8, 0);
                func_80052c6c(8, 250, 4);
            }
            sv1.vx = 0;
            sv1.vy = 1000;
            sv1.vz = 0;
            func_8004276c(&mtx, &sv1, &sv1);
            mtx.t[0] += sv1.vx;
            mtx.t[1] += sv1.vy;
            mtx.t[2] += sv1.vz;
            func_80069f1c(mtx.t, 600, 0x8000, 1);
            if (D_8011270c != 0) {
                Part29 *p = &arg0->f234[6];
                sv1.vx = 0;
                sv1.vy = 1000;
                sv1.vz = 0;
                p->mtx = mtx;
                func_80037780(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vx -= (func_80033604() & 0x7F) - 0x40;
                func_80037780(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vy -= (func_80033604() & 0xFF) - 0x80;
                func_80037780(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                sv1.vz -= (func_80033604() & 0x7F) - 0x40;
                func_80037780(0x01061FA0, arg0->f66, &p->mtx, &sv1);
                if (arg0->f1F6 == 0) {
                    func_80077d18(7, arg0);
                    arg0->f1F6 = 7;
                }
            }
        }
        D_800c76b0.f19A5C &= ~8;
        if (arg0->f1F6 != 0) {
            arg0->f1F6--;
            D_800c76b0.f19A5C |= 8;
        }
        if (arg0->f206 != 0) {
            Part29 *p;
            arg0->f206--;
            ovl29_80169528(arg0, &mtx);
            sv1.vx = 0x100 - (func_80033604() & 0xFF) * 2;
            sv1.vy = 0x4E8 - (func_80033604() & 0xFF) * 2;
            sv1.vz = 0x100 - (func_80033604() & 0xFF) * 2;
            p = &arg0->f234[6];
            p->mtx = mtx;
            func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, arg0->f66, &p->mtx, &sv1);
            p = D_800c76b0.f19CB4;
            sv1.vx = 0x100 - (func_80033604() & 0xFF) * 2;
            sv1.vy = 0;
            sv1.vz = 0x100 - (func_80033604() & 0xFF) * 2;
            func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, 0, &p->mtx, &sv1);
        }
        if (arg0->f1E8.b.b1 == 10 && arg0->f207 == 0) {
            arg0->f1E8.w = 0x0B000700;
            arg0->f207 = 1;
        }
        break;
    }
}
