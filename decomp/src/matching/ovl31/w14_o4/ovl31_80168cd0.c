typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad00[0x1C];
    s16 f1C;
} SubMat;

typedef struct {
    u32 f00;
    u8 pad04[0x34];
    u8 f38[0x14];
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f4C;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f50;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f54;
    u8 pad58[0xC8];
    SubMat *f120;
    s16 f124;
    s16 f126;
    s16 f128;
    u8 pad12A[6];
    s32 f130;
    s32 f134;
    u8 pad138[0x40];
} Part;

typedef struct {
    u32 f00;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f04;
    u8 pad08[0x20];
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } f30;
    u8 pad34[0x1AC];
    u16 f1E0;
    u8 pad1E2[6];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    s32 f208;
    u8 pad20C[0x28];
    Part *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x11];
    u8 f26E;
    u8 f26F;
    u16 f270;
    u8 pad272[8];
    s16 f27A;
    u8 pad27C[0x1C];
    s32 f298;
    u8 pad29C[0x1A];
    u16 f2B6;
    u8 pad2B8[4];
    s8 f2BC;
} Work;

typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        u8 pad1AAC[4];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
    } s18000;
} GameState;

extern s32 func_80032d14(s32, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_800341dc(s32, s32);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80066288(Work *, Part *);
extern void func_80066554(Work *, Part *);
extern void func_80077d18(s32, Work *);
extern s32 func_80089d54(Work *, s32, s32, s32);
extern void ovl31_8016250c(Work *, s32, s32);
extern void ovl31_80167228(Work *);
extern void ovl31_80167360(Work *);
extern void ovl31_80167498(Work *);
extern void ovl31_80167628(Work *);
extern void ovl31_801678c0(Work *);
extern void ovl31_8016baa0(s32, s32, s32);

typedef struct {
    s16 a[8];
} Tbl16;

extern GameState D_800c76b0;
extern s32 D_800e9028;
extern Tbl16 ovl31_D_8016c214;
extern u32 ovl31_D_8016c500;

void ovl31_80168cd0(Work *arg0, s32 arg1, s32 arg2) {
    Tbl16 tbl;
    SVECTOR sv0;
    SVECTOR sv1;
    MATRIX mat;
    Part *p;

    tbl = ovl31_D_8016c214;

    arg0->f2B6 |= 0x40;
    switch (arg0->f04.b.b2) {
    case 0:
        {
            s32 ang;
            p = &arg0->f234[10];
            ang = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.s18000.f1AA8.h.lo, D_800c76b0.s18000.f1AB0.h.lo);
            sv0.vx = 0;
            sv0.vy = ang;
            sv0.vz = 0;
            func_80040e58(&sv0, &mat);
            sv0.vx = 0xC8;
            sv0.vy = -0xC8;
            sv1.vx = arg0->f1E0 * 4 + 0x12C;
            sv1.vy = 0;
            sv1.vz = 0;
            if ((arg0->f26E % 3) == 0) {
                sv0.vx = 0x96;
                sv0.vy = 0x320;
                sv1.vx = arg0->f1E0 * 2 + 0x96;
                sv1.vy = 0x2BC;
            }
            func_8004276c(&mat, &sv0, &sv0);
            sv0.vx += p->f4C.h.lo;
            sv0.vy += p->f50.h.lo;
            sv0.vz += p->f54.h.lo;
            func_8004276c(&mat, &sv1, &sv1);
            sv1.vx += p->f4C.h.lo;
            sv1.vy += p->f50.h.lo;
            sv1.vz += p->f54.h.lo;
            if (arg0->f04.b.b1 != 0x10 && arg0->f04.b.b1 != 0xC) {
                func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &D_800e9028, &sv0);
                sv0.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
                func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sv0);
                func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sv1);
                sv0.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
                func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sv1);
                if (arg0->f04.b.b1 != 1) {
                    func_80077d18(0xD, arg0);
                }
            }
            if (arg0->f04.b.b1 == 5 || arg0->f04.b.b1 == 6) {
                arg0->f2BC = 1;
            }
            if (arg0->f26E < 3) {
                if (arg0->f04.b.b1 == 9) {
                    ovl31_80167498(arg0);
                }
                if (arg0->f04.b.b1 == 0x11) {
                    ovl31_80167628(arg0);
                }
                if (arg0->f04.b.b1 == 0xA) {
                    ovl31_80167228(arg0);
                }
                if (arg0->f04.b.b1 == 0xB) {
                    ovl31_80167360(arg0);
                }
            }
            if (arg0->f04.b.b1 == 0xE) {
                ovl31_801678c0(arg0);
            }
            if (arg0->f2B6 & 0x80) {
                arg0->f04.w = arg0->f298;
                ovl31_8016250c(arg0, arg1, arg2);
                arg0->f2B6 |= 0x100;
                return;
            }
            arg0->f1E8.w = 0x11000700;
            arg0->f04.b.b2 = 1;
            arg0->f270 |= 4;
            arg0->f26F |= 0x80;
            ovl31_D_8016c500 = 0x80808000;
            arg0->f2B6 |= 0x1000;
            arg0->f25C |= 2;
            arg0->f00 |= 2;
            p = &arg0->f234[0]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[9]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[5]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[6]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[7]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[1]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[2]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
            p = &arg0->f234[3]; p->f00 |= 0x400; p->f124 = 0x1000; p->f126 = 0x1000; p->f128 = 0x1000;
        }
    case 1:
        if ((u32)(arg0->f1E8.b.b1 - 0xB) < 0x4FU) {
            Part *p = arg0->f234;
            sv1.vx = 0x39D - ((func_80033604() & 0xFF) * 2);
            sv1.vy = 0x7D - ((func_80033604() & 0xFF) * 2);
            sv1.vz = 0x7D - ((func_80033604() & 0xFF) * 2);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x13E8), (func_80033604() & 0xFF) * 0x10, p[10].f38, &sv1);
            sv1.vx = 0x39D - ((func_80033604() & 0xFF) * 2);
            sv1.vy = 0x7D - ((func_80033604() & 0xFF) * 2);
            sv1.vz = 0x7D - ((func_80033604() & 0xFF) * 2);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0xC18), (func_80033604() & 0xFF) * 0x10, p[10].f38, &sv1);
        }
        {
            u32 f = arg0->f1E8.b.b1;
            if (f >= 0x5B && !(f & 3)) {
                Part *p = arg0->f234;
                sv1.vx = 0x39D - ((func_80033604() & 0xFF) * 2);
                sv1.vy = 0x7D - ((func_80033604() & 0xFF) * 2);
                sv1.vz = 0x7D - ((func_80033604() & 0xFF) * 2);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1000), (func_80033604() & 0xFF) * 0x10, p[10].f38, &sv1);
                sv1.vx = 0x39D - ((func_80033604() & 0xFF) * 2);
                sv1.vy = 0x7D - ((func_80033604() & 0xFF) * 2);
                sv1.vz = 0x7D - ((func_80033604() & 0xFF) * 2);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x830), (func_80033604() & 0xFF) * 0x10, p[10].f38, &sv1);
                f = arg0->f1E8.b.b1;
            }
            if ((u32)(f - 6) < 0x1DU || (u32)(f - 0x3D) < 0x1DU) {
            Part *p = arg0->f234;
            sv1.vx = 0x12C;
            sv1.vy = 0x19E - (func_80033604() & 0xFF);
            sv1.vz = 0x40 - (func_80033604() & 0xFF);
            func_80037780((((func_80033604() & 1) + 0x10) << 16) | (((func_80033604() & 0xFF) * 4) + 0x17D0), (func_80033604() & 0xFF) * 0x10, p[26].f38, &sv1);
        }
        }
        if (arg0->f1E8.b.b1 >= 6 && !(arg0->f1E8.b.b1 & 3)) {
            Part *p = arg0->f234;
            sv1.vx = 0xC8;
            sv1.vy = 0x19E - (func_80033604() & 0xFF);
            sv1.vz = 0x40 - (func_80033604() & 0xFF);
            func_80037780((((func_80033604() & 1) + 0x10) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1000), (func_80033604() & 0xFF) * 0x10, p[26].f38, &sv1);
        }
        if (arg0->f1E8.b.b1 == 0x32) {
            p = &arg0->f234[10];
            p->f00 |= 0x80;
            p->f130 = 0x30;
            p->f134 = 0x202020;
        }
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            arg0->f04.b.b2 = 2;
            arg0->f27A = 0x1000;
            arg0->f206 = 0;
            arg0->f207 = (func_80033604() & 0x1F) + 0xA;
            arg0->f1E8.w = 0x1C000700;
            arg0->f1F6 = 0;
        }
        if (arg0->f1E8.b.b1 >= 0x3D) {
            p = &arg0->f234[10];
            p->f120->f1C += 4;
            arg0->f27A -= 4;
            if (arg0->f27A < 0x800) {
                arg0->f27A = 0x800;
            }
            if (p->f120->f1C >= 0x801) {
                p->f120->f1C = 0x800;
            }
            func_80066288(arg0, p);
            func_80066554(arg0, p);
        }
        break;
    case 2:
        {
            ovl31_D_8016c500 += 0x00010100;
            ovl31_D_8016c500 -= 0x01000000;
            if ((ovl31_D_8016c500 & 0xFF0000) > 0xBF0000U) {
                ovl31_D_8016c500 = (ovl31_D_8016c500 & 0xFF0000FF) | 0xBFBF00;
            }
            if ((ovl31_D_8016c500 & 0xFF000000) <= 0x0FFFFFFFU) {
                ovl31_D_8016c500 = (ovl31_D_8016c500 & 0xFFFFFF) | 0x10000000;
            }
            func_800341dc(arg0->f208, ovl31_D_8016c500);
            p = &arg0->f234[0];
            if (p->f124 >= 0x81) {
                p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[9]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[5]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[6]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[7]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[1]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[2]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
                p = &arg0->f234[3]; p->f124 -= 8; p->f126 -= 8; p->f128 -= 8;
            }
            if (!(arg0->f1F6 & 7)) {
                Part *p2 = arg0->f234;
                sv1.vx = 0x39D - ((func_80033604() & 0xFF) * 2);
                sv1.vy = 0x7D - ((func_80033604() & 0xFF) * 2);
                sv1.vz = 0x7D - ((func_80033604() & 0xFF) * 2);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1000), (func_80033604() & 0xFF) * 0x10, p2[10].f38, &sv1);
                sv1.vx = 0x145 - ((func_80033604() & 0xFF) * 2);
                sv1.vy = 0x7D - ((func_80033604() & 0xFF) * 2);
                sv1.vz = 0x7D - ((func_80033604() & 0xFF) * 2);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x1000), (func_80033604() & 0xFF) * 0x10, p2[10].f38, &sv1);
            }
            if (arg0->f1F6 < 0x1E && !(arg0->f1F6 & 3)) {
                Part *p2 = arg0->f234;
                sv1.vx = 0xC8;
                sv1.vy = 0x16C - (func_80033604() & 0xFF);
                sv1.vz = 0x40 - (func_80033604() & 0xFF);
                func_80037780((((func_80033604() & 1) + 0x10) << 16) | (((func_80033604() & 0xFF) * 4) + 0x1000), (func_80033604() & 0xFF) * 0x10, p2[26].f38, &sv1);
            }
            arg0->f1F6++;
            func_80089d54(arg0, arg1, arg2, 0x200);
            p = &arg0->f234[10];
            p->f120->f1C += 2;
            if (arg0->f27A < 0x1000) {
                arg0->f27A += 0x10;
            }
            if (arg0->f207 == 0) {
                p->f120->f1C += tbl.a[arg0->f206] * 2;
                if (++arg0->f206 >= 8) {
                    arg0->f206 = 0;
                    arg0->f207 = (func_80033604() & 0x1F) + 0xA;
                }
            } else {
                arg0->f207--;
            }
            if (p->f120->f1C >= 0x13E9) {
                arg0->f04.b.b2 = 3;
                arg0->f2B6 |= 0x800;
                ovl31_8016baa0(0, 5, 0);
                ovl31_8016baa0(1, 0, 4);
                ovl31_8016baa0(2, 7, -7);
            }
            func_80066288(arg0, p);
            func_80066554(arg0, p);
        }
        break;
    case 3:
        arg0->f1E8.b.b1 = 1;
        break;
    }
}
