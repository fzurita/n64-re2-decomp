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
    u8 pad0[0x52];
    s16 f52;
    u8 pad54[0x124];
} Part30;

typedef struct {
    u8 pad0[0x28];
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
    u8 pad34[0x200];
    Part30 *f234;
    u8 pad238[0x36];
    u8 f26E;
    u8 pad26F[0x69];
    u8 f2D8;
    u8 f2D9;
    s16 f2DA;
} Work30;

typedef struct {
    u8 pad0[0x19AA8];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AA8;
    s32 f19AAC;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f19AB0;
} GameState;

extern s16 func_80032d14(s16, s16, s16, s16);
extern u32 func_80033604(void);
extern void func_80037780(s32, s16, void *, SVECTOR *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);

extern GameState D_800c76b0;
extern s32 D_800e9028;

void ovl30_8016578c(Work30 *arg0) {
    SVECTOR sv0;
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;
    s16 ang;

    switch (arg0->f2D8) {
    case 0:
        break;
    case 1:
        arg0->f2D8 = 2;
        arg0->f2D9 = 0;
        arg0->f2DA = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.f19AA8.h.lo, D_800c76b0.f19AB0.h.lo);
    case 2:
        sv0.vx = 0;
        ang = arg0->f2DA;
        sv0.vz = 0;
        sv0.vy = ang;
        func_80040e58(&sv0, &mtx);
        sv0.vx = -(arg0->f2D9 * 100);
        sv0.vy = 200;
        func_8004276c(&mtx, &sv0, &sv1);

        sv0.vx = -100;
        sv0.vy = -500;
        sv0.vz = 0;
        if ((u8)(arg0->f26E % 3) == 0) {
            sv0.vy = 500;
        }
        func_8004276c(&mtx, &sv0, &sv2);

        {
            Part30 *p = arg0->f234;
            sv0.vx = arg0->f28.h.lo + sv1.vx;
            sv0.vy = p[9].f52 + sv1.vy;
            sv0.vz = arg0->f30.h.lo + sv1.vz;
        }
        func_80037780(((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, ang, &D_800e9028, &sv0);
        arg0->f2D9++;

        sv0.vx = (sv2.vx + (arg0->f28.h.lo + sv1.vx)) - ((func_80033604() & 0xFF) - 0x80);
        sv0.vz = (sv2.vz + (arg0->f30.h.lo + sv1.vz)) - ((func_80033604() & 0xFF) - 0x80);
        {
            s32 r = func_80033604();
            func_80037780(((1 - (r & 1)) << 16) | ((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)), ang, &D_800e9028, &sv0);
        }
        if (arg0->f2D9 == 1) {
            s16 ang2 = ang + 0x800;
            func_80037780(0x217D0, ang2, &D_800e9028, &sv0);
            func_80037780(0x20C18, ang2, &D_800e9028, &sv0);
        }
        arg0->f2D9++;

        sv0.vx = arg0->f28.h.lo + sv1.vx + (u16)sv2.vx * 2;
        sv0.vz = arg0->f30.h.lo + sv1.vz + (u16)sv2.vz * 2;
        func_80037780(((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, ang, &D_800e9028, &sv0);
        arg0->f2D9++;

        sv0.vx = (arg0->f28.h.lo + sv1.vx + sv2.vx * 3) - ((func_80033604() & 0xFF) - 0x80);
        sv0.vz = (arg0->f30.h.lo + sv1.vz + sv2.vz * 3) - ((func_80033604() & 0xFF) - 0x80);
        {
            s32 r = func_80033604();
            func_80037780(((1 - (r & 1)) << 16) | ((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)), ang, &D_800e9028, &sv0);
        }
        arg0->f2D9++;

        sv0.vx = arg0->f28.h.lo + sv1.vx + (u16)sv2.vx * 4;
        sv0.vz = arg0->f30.h.lo + sv1.vz + (u16)sv2.vz * 4;
        func_80037780(((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, ang, &D_800e9028, &sv0);
        arg0->f2D9++;

        sv0.vx = (arg0->f28.h.lo + sv1.vx + sv2.vx * 5) - ((func_80033604() & 0xFF) - 0x80);
        sv0.vz = (arg0->f30.h.lo + sv1.vz + sv2.vz * 5) - ((func_80033604() & 0xFF) - 0x80);
        {
            s32 r = func_80033604();
            func_80037780(((1 - (r & 1)) << 16) | ((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)), ang, &D_800e9028, &sv0);
        }
        arg0->f2D9++;

        sv0.vx = arg0->f28.h.lo + sv1.vx + sv2.vx * 6;
        sv0.vz = arg0->f30.h.lo + sv1.vz + sv2.vz * 6;
        func_80037780(((0x65C - (arg0->f2D9 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, ang, &D_800e9028, &sv0);
        arg0->f2D9++;

        sv0.vx = (arg0->f28.h.lo + sv1.vx + sv2.vx * 7) - ((func_80033604() & 0xFF) - 0x80);
        sv0.vz = (arg0->f30.h.lo + sv1.vz + sv2.vz * 7) - ((func_80033604() & 0xFF) - 0x80);
        {
            s32 r = func_80033604();
            func_80037780(((1 - (r & 1)) << 16) | ((0x65C - (arg0->f2D9 * 0x1E)) - (func_80033604() & 0xFF)), ang, &D_800e9028, &sv0);
        }
        if (arg0->f2D9++ >= 0x11) {
            arg0->f2D8 = 0;
        }
        break;
    }
}
