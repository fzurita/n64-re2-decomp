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
    u32 f00;
    u8 pad04[0x34];
    MATRIX mtx;
    u8 pad58[8];
    s32 f60;
    u8 pad64[0x114];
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
    u8 pad08[0x24];
    s32 f2C;
    u8 pad30[0x36];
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
    u8 pad1F6[0x10];
    s8 f206;
    s8 f207;
    u8 pad208[0xC];
    u32 *f214;
    u8 pad218[0x1C];
    Part29 *f234;
    u8 pad238[0x37];
    u8 f26F;
    u16 f270;
} Work29;

typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x200];
    Part29 *f19CB4;
    u8 pad19CB8[0x18];
    Work29 *f19CD0;
    u8 pad19CD4[0x1B];
    u8 f19CEF;
} GameState;

extern void func_80032dbc(Work29 *, s32, s32, s32);
extern s32 func_8003307c(MATRIX *, void *, s32, SVECTOR *);
extern u32 func_80033604(void);
extern void func_80037780(s32, s16, MATRIX *, SVECTOR *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern s32 func_80059e00(s32, s32);
extern void func_80077d18(s32, Work29 *);
extern s32 func_80089d54(Work29 *, s32, s32, s32);
extern void ovl29_80166c64(Work29 *);
extern void ovl29_80169528(Work29 *, MATRIX *);

extern GameState D_800c76b0;
extern u32 D_800e1134;
extern s32 D_800e1158;

void ovl29_80164ff4(Work29 *arg0, s32 arg1, s32 arg2) {
    SVECTOR sv;
    MATRIX mtx;

    if ((arg0->f26F & 0x7F) && arg0->f04.b.b2 < 4 && arg0->f04.b.b2 >= 2) {
        arg0->f04.b.b2 = 4;
    }

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x10000000;
        arg0->f04.b.b2 = 1;
        arg0->f206 = 0;
        arg0->f26F &= 0x7F;
        func_80077d18(3, arg0);
        arg0->f234[4].f60 = 0x404040;
        arg0->f234[5].f60 = 0x606060;
    case 1:
        arg0->f66 -= 0x800;
        func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 0x80);
        arg0->f66 += 0x800;
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x100);
        if (arg0->f1E8.b.b1 == 4) {
            arg0->f234[4].f00 &= ~0x4000;
            arg0->f234[5].f00 &= ~0x4000;
            arg0->f234[6].f00 &= ~0x4000;
            arg0->f234[7].f00 &= ~0x4000;
            arg0->f234[8].f00 &= ~0x4000;
        }
        if (arg0->f1E8.b.b1 >= 5 && arg0->f1E8.b.b1 < 10) {
            arg0->f2C += 300;
        }
        if (arg0->f1E8.b.b1 == 8) {
            func_80077d18(1, arg0);
        }
        ovl29_80169528(arg0, &mtx);
        if (*arg0->f214 & 0x30000) {
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            if (func_8003307c(&mtx, &D_800e1158, 800, &sv) != 0 && D_800c76b0.f19CEF == 0) {
                func_80059e00(5, 0);
                if (func_80059e00(5, 0) == 2) {
                    D_800e1134 = 0x03000000;
                } else {
                    D_800e1134 = 0x02020000;
                }
                D_800c76b0.f19CD0 = arg0;
                D_800c76b0.f19CEF |= 0x80;
                arg0->f206 = 5;
                ovl29_80166c64(arg0);
                func_80077d18(2, arg0);
                func_80052bd0(8, 0);
                func_80052c6c(6, 150, 4);
            }
        }
        if (arg0->f206 != 0) {
            Part29 *p;
            arg0->f206--;
            ovl29_80169528(arg0, &mtx);
            sv.vx = 0x100 - (func_80033604() & 0xFF) * 2;
            sv.vy = 0x274 - (func_80033604() & 0xFF);
            sv.vz = 0x100 - (func_80033604() & 0xFF) * 2;
            p = &arg0->f234[6];
            p->mtx = mtx;
            func_80037780(((func_80033604() & 0xFF) * 4) + 0xC18, arg0->f66, &p->mtx, &sv);
            p = D_800c76b0.f19CB4;
            sv.vx = 0x40 - ((func_80033604() & 0xFF) >> 1);
            sv.vy = 0x40 - ((func_80033604() & 0xFF) >> 1);
            sv.vz = 0x40 - ((func_80033604() & 0xFF) >> 1);
            func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, 0, &p[8].mtx, &sv);
        }
        break;
    case 2:
        arg0->f1F4 = 20;
        arg0->f04.b.b2 = 3;
        arg0->f1E8.w = 0x12000000;
        arg0->f206 = 0;
    case 3:
        if (arg0->f1E8.b.b1 >= 0x15 && arg0->f1E8.b.b1 < 0x22) {
            arg0->f66 -= 0x800;
            func_80032dbc(arg0, D_800c76b0.f19AA8, D_800c76b0.f19AB0, 8);
            arg0->f66 += 0x800;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
            arg0->f04.b.b2 = 4;
            if (arg0->f270 & 0x20) {
                arg0->f04.b.b2 = 7;
            }
        }
        ovl29_80169528(arg0, &mtx);
        if (*arg0->f214 & 0x30000) {
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            if (func_8003307c(&mtx, &D_800e1158, 500, &sv) != 0 && D_800c76b0.f19CEF == 0) {
                func_80059e00(5, 0);
                if (func_80059e00(2, 0) == 2) {
                    D_800e1134 = 0x03000000;
                } else {
                    D_800e1134 = 0x02020000;
                }
                D_800c76b0.f19CD0 = arg0;
                D_800c76b0.f19CEF |= 0x80;
                arg0->f206 = 5;
                ovl29_80166c64(arg0);
                func_80077d18(2, arg0);
                func_80052bd0(8, 0);
                func_80052c6c(6, 150, 4);
            }
        }
        if (arg0->f206 != 0) {
            Part29 *p;
            arg0->f206--;
            ovl29_80169528(arg0, &mtx);
            sv.vx = 0x100 - (func_80033604() & 0xFF) * 2;
            sv.vy = 0x274 - (func_80033604() & 0xFF);
            sv.vz = 0x100 - (func_80033604() & 0xFF) * 2;
            p = &arg0->f234[6];
            p->mtx = mtx;
            func_80037780(((func_80033604() & 0xFF) * 4) + 0xC18, arg0->f66, &p->mtx, &sv);
            p = D_800c76b0.f19CB4;
            sv.vx = 0x40 - ((func_80033604() & 0xFF) >> 1);
            sv.vy = 0x40 - ((func_80033604() & 0xFF) >> 1);
            sv.vz = 0x40 - ((func_80033604() & 0xFF) >> 1);
            func_80037780(((func_80033604() & 0xFF) * 4) | 0x1000, 0, &p[8].mtx, &sv);
        }
        break;
    case 4:
        arg0->f1E8.w = 0x11000000;
        arg0->f04.b.b2 = 5;
        arg0->f207 = 5;
        arg0->f26F |= 0x80;
    case 5:
        if (arg0->f207 != 0) {
            arg0->f207--;
            if (!(arg0->f270 & 0x20)) {
                arg0->f2C -= 300;
            }
        }
        if (arg0->f270 & 0x20) {
            arg0->f2C -= 10;
        }
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x100);
        break;
    case 6:
        arg0->f04.w = 0x01000000;
        arg0->f270 &= ~0x10;
        if (arg0->f270 & 0x20) {
            arg0->f04.w = 0x01000200;
        }
        arg0->f1F4 = 60;
        arg0->f234[4].f00 |= 0x4000;
        arg0->f234[5].f00 |= 0x4000;
        arg0->f234[6].f00 |= 0x4000;
        arg0->f234[7].f00 |= 0x4000;
        arg0->f234[8].f00 |= 0x4000;
        break;
    case 7:
        arg0->f04.b.b2 = 8;
        arg0->f1F4 = 20;
    case 8:
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (--arg0->f1F4 == -1) {
            arg0->f04.b.b2 = 4;
        }
        break;
    }
}
