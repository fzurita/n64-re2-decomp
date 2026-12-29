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
    s16 x;
    s16 z;
} Point16;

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
    u8 pad34[0xEC];
    s32 f120;
    s32 f124;
    s32 f128;
    u8 pad12C[0x76];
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
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xF];
    s8 f207;
    u8 pad208[0x56];
    s16 f25E;
    s16 f260;
    s16 f262;
    u8 pad264[0x52];
    u16 f2B6;
    u8 pad2B8[2];
    u8 f2BA;
    u8 pad2BB[5];
    u16 f2C0;
    u8 f2C2;
    u8 pad2C3[0xC];
    u8 f2CF;
} Work31;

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
} GameState;

extern s16 func_80032d14(s16, s16, s16, s16);
extern void func_80032dbc(Work31 *, s32, s32, s32);
extern u32 func_80033604(void);
extern u32 func_80040bb4(s32);
extern void func_8004dcb8(Work31 *, s32);
extern void func_80052c6c(s32, s32, s32);
extern s16 func_80069f1c(VECTOR *, s32, s32, s32);
extern void func_80077d18(s32, Work31 *);
extern u32 func_80089d54(Work31 *, s32, s32, s32);
extern void ovl31_8016b9c8(Work31 *, s16, SVECTOR *);

extern GameState D_800c76b0;
extern s32 D_8011270c;
extern s16 D_80112712;
extern Point16 ovl31_D_8016c2d8[];
extern u8 ovl31_D_8016c318;

void ovl31_80165b34(Work31 *arg0, s32 arg1, s32 arg2) {
    SVECTOR vec;
    VECTOR v;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8.w = 0x13000F00;
        arg0->f04.b.b2 = 1;
        arg0->f2C0 = 0;
        arg0->f207 = 0;
        arg0->f2B6 |= 4;
        func_80052c6c(8, 80, 15);
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (arg0->f1E8.b.b1 == 0x12) {
            s16 ang;
            func_80077d18(2, arg0);
            arg0->f04.b.b2 = 2;
            vec.vx = 550;
            vec.vy = -400;
            vec.vz = 0;
            ang = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.f19AA8.h.lo, D_800c76b0.f19AB0.h.lo);
            switch (arg0->f2C2) {
            case 0:
                break;
            case 1:
                {
                    s32 r = func_80033604();
                    s32 r2 = func_80033604();
                    ang += 0x200;
                    ang -= (((r & 0xFF) >> (r2 & 3)) & 1) << 10;
                }
                break;
            case 2:
                {
                    s32 r = func_80033604();
                    s32 r2 = func_80033604();
                    ang += 0x400;
                    ang -= (((r & 0xFF) >> (r2 & 3)) & 1) << 11;
                }
                break;
            case 3:
                {
                    s32 r = func_80033604();
                    s32 r2 = func_80033604();
                    ang += 0xA00;
                    ang -= (((r & 0xFF) >> (r2 & 3)) & 1) << 10;
                }
                break;
            case 4:
                ang += 0x800;
                break;
            case 5:
                {
                    s32 dx, dz;
                    u32 r = func_80033604();
                    u8 cur = ovl31_D_8016c318;
                    s32 t = ((r & 0xFF) % 3) + 3;
                    arg0->f207 = (cur + t) & 7;
                    if (ovl31_D_8016c318 >= 8) {
                        arg0->f207 += 8;
                    }
                    dx = arg0->f28.w - ovl31_D_8016c2d8[arg0->f207].x;
                    dz = arg0->f30.w - ovl31_D_8016c2d8[arg0->f207].z;
                    vec.vx = func_80040bb4(dx * dx + dz * dz) / 5;
                    vec.vy = -600;
                    ang = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, ovl31_D_8016c2d8[arg0->f207].x, ovl31_D_8016c2d8[arg0->f207].z);
                }
                break;
            }
            ovl31_8016b9c8(arg0, ang, &vec);
            arg0->f1F4 = arg0->f1E0 / 5;
            arg0->f1F4 *= -1;
            arg0->f1F6 = arg0->f1E4 / 5;
            arg0->f1F6 *= -1;
            func_80032dbc(arg0, arg0->f260, arg0->f262, 0x80);
            arg0->f2B6 |= 0x80;
        }
        return;
    case 2:
        arg0->f04.b.b2 += func_80089d54(arg0, arg1, arg2, 0x100);
    case 3:
        func_80032dbc(arg0, D_800c76b0.f19AA8.w, D_800c76b0.f19AB0.w, 0x100);
        arg0->f2C += arg0->f1E2;
        {
            s16 t = arg0->f1E2 + 0x8C;
            arg0->f1E2 = t - arg0->f2C0;
            arg0->f2C0 += 2;
        }
        arg0->f28.w += arg0->f1E0;
        arg0->f30.w += arg0->f1E4;
        func_8004dcb8(arg0, 0x400);
        arg0->f28.w -= arg0->f1E0;
        arg0->f30.w -= arg0->f1E4;
        {
            s32 y = arg0->f25E;
            if (arg0->f2C > y) {
                arg0->f04.b.b2 = 4;
                arg0->f2C = y;
                arg0->f1E8.w = 0x14060800;
                arg0->f1E2 = 0;
                arg0->f2B6 &= ~0x84;
                if (arg0->f2C == 0) {
                    func_80077d18(3, arg0);
                } else {
                    func_80077d18(4, arg0);
                }
                func_80052c6c(8, 100, 0);
            }
        }
        v.vx = arg0->f120;
        v.vy = arg0->f124;
        v.vz = arg0->f128;
        {
            s16 h = func_80069f1c(&v, 0x578, 0x400, 0);
            if (D_8011270c != 0) {
                h = D_80112712;
            }
            if (h == 0) {
                arg0->f1A2 = 0;
                arg0->f2B6 &= ~0x20;
            }
        }
        if (arg0->f2C >= -3599) {
            arg0->f1A2 = 0;
            arg0->f2B6 &= ~0x20;
        }
        break;
    case 4:
        arg0->f1E0 += arg0->f1F4;
        if ((arg0->f1E0 & 0x8000) == (arg0->f1F4 & 0x8000)) {
            arg0->f1E0 = 0;
        }
        arg0->f1E4 += arg0->f1F6;
        if ((arg0->f1E4 & 0x8000) == (arg0->f1F6 & 0x8000)) {
            arg0->f1E4 = 0;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f04.w = 0x01030000;
            arg0->f2CF = 60;
            arg0->f2BA = 0;
            if (arg0->f2C2 == 5) {
                arg0->f04.w = 0x01040000;
            }
        }
        break;
    default:
        return;
    }

    arg0->f28.w += arg0->f1E0;
    arg0->f30.w += arg0->f1E4;
}
