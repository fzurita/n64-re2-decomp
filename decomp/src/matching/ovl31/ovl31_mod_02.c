/* Merged Pure-C TU: ovl31/ovl31_mod_03 (30 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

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
typedef struct {
    s16 a[8];
} Tbl16;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u5;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[0x38];
    s16 f1E0;
    u8 pad1E2[0x6];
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
    u8 pad1F8[0x8];
    s16 f200;
    u8 pad202[0x2];
    s16 f204;
    u8 pad206[0xE];
    u32 *f214;
    s32 f218;
    u8 pad21C[0x18];
    u8 *f234;
    u8 pad238[0x24];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u5;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad1[0x19AE6 - 0x19A60];
    s16 f19AE6;
} S_c76b0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u8;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x1D40 - 0x1A60];
        u8 *f1D40;
    } s18000;
} GameState_u8;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u9;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 f1A5C;
        u8 pad1A60[0x1AE6 - 0x1A60];
        u16 f1AE6;
    } s18000;
} GameState_u9;
typedef struct {
    u8 pad00[8];
    MATRIX mat;
    u8 pad28[0x24];
    s32 f4C;
    s32 pad50;
    s32 f54;
    u8 pad58[0x120];
} Part_u13;
typedef struct {
    u8 pad00[0x14];
    MATRIX f14;
    u8 pad34[0x30];
    u8 f64[0x17C];
    s16 f1E0;
    u8 pad1E2[0x52];
    Part_u13 *f234;
} Work_u13;
typedef struct {
    u8 pad0[0x10];
    s16 f10;
    u8 pad12[2];
    s16 f14;
    u8 pad16[2];
    s16 f18;
} PartSub;
typedef struct {
    u8 pad0[0x120];
    PartSub *f120;
} Part_u16;
typedef struct {
    u8 pad0[0x2C4];
    u8 f2C4;
    u8 f2C5;
    s16 f2C6;
    s16 f2C8;
    s8 f2CA;
} EnemyWork;
typedef struct {
    s16 f0;
    s16 f2;
} Elem4;
typedef struct {
    u8 pad0[0x120];
    Elem4 *f120;
} Work2;
typedef struct {
    u8 pad0[0x2C4];
    s8 f2C4;
    u8 f2C5;
    s16 f2C6;
    s16 f2C8;
    u8 pad2CA[6];
    u8 f2D0;
    u8 f2D1;
} Work_u17;
typedef struct {
    s16 x;
    s16 y;
} Pair;
typedef struct {
    u8 pad00[0x120];
    Pair *f120;
} Sub;
typedef struct {
    u8 pad00[0x2C4];
    s8 f2C4;
    u8 f2C5;
    s16 f2C6;
    s16 f2C8;
    u8 pad2CA[6];
    u8 f2D0;
    u8 f2D1;
} Work_u19;
typedef struct {
    u8 pad00[0x2C4];
    s8 f2C4;
    u8 f2C5;
    u16 f2C6;
    u8 pad2C8[8];
    u8 f2D0;
    u8 f2D1;
} Work_u20;
typedef struct {
    s16 f00;
    s16 f02;
} Item4;
typedef struct {
    u8 pad00[0x120];
    Item4 *f120;
} Work2_u21;
typedef struct {
    u8 pad00[0x2C3];
    u8 f2C3;
    u8 pad2C4;
    u8 f2C5;
    s16 f2C6;
    s16 f2C8;
    s8 f2CA;
    s8 f2CB;
    u8 pad2CC[4];
    u8 f2D0;
    u8 f2D1;
} Work_u21;
typedef struct { s16 x, y, z, pad; } SVECTOR_u22;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x88];
    u8 *f234;
    u8 pad238[0x18];
    void *f250;
} Obj_ovl31_8016b8d4;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u23;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX_u23;
typedef struct {
    u8 pad[0x178];
} Part_u27;
typedef struct {
    u8 pad00[0x234];
    Part_u27 *f234;
} Work_u27;
typedef struct {
    s8 f00;
    s8 f01;
    s8 f02;
    s8 f03;
    union {
        s16 w;
        struct {
            s8 hi;
            u8 lo;
        } b;
    } f04;
    union {
        s16 w;
        struct {
            s8 hi;
            u8 lo;
        } b;
    } f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[0x8];
    u8 f14;
    s8 f15;
    s8 f16;
    s8 f17;
    s8 f18;
    u8 pad19[0x3];
} Entry;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u28;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 x;
    s16 z;
} Pair16;
typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} Work_u28;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState;
typedef struct {
    s16 x;
    s16 z;
} Point2s;
typedef struct {
    u8 pad0[0x1AA8];
    s32 unk_1AA8;
    s32 pad1;
    s32 unk_1AB0;
} GlobalDF6B0;

extern s32 D_800e9028;
extern Tbl16 ovl31_D_8016c214;
extern u32 ovl31_D_8016c500;
extern s32 ovl31_D_8016c504;
extern s32 ovl31_D_8016c50c;
extern s32 ovl31_D_8016c518;
extern s32 ovl31_D_8016c498;
extern u16 ovl31_D_8016c53c[];
extern s32 D_800e1130;
extern s32 ovl31_D_8016c57c[];
extern s32 ovl31_D_8016c680;
extern s32 D_800eb290;
extern Pair16 ovl31_D_8016c28c[];
extern GlobalDF6B0 D_800df6b0;
extern Point2s ovl31_D_8016c2b0[];
extern u8 ovl31_D_8016c2d0;
extern u8 ovl31_D_8016c2d4[];
extern Point2s ovl31_D_8016c2d8[];
extern u8 ovl31_D_8016c318;

extern void func_800341dc(s32, s32);
extern void func_80066554(Work *, Part *);
extern void func_80077d18(s32, Work *);
extern void ovl31_8016250c(Work *, s32, s32);
extern void ovl31_80167228(Work *);
extern void ovl31_80167360(Work *);
extern void ovl31_80167498(Work *);
extern void ovl31_80167628(Work *);
extern void ovl31_801678c0(Work *);
extern void func_80052bd0(s32, s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_800349d0(void *, s32, u16 *);
extern s32 func_80036008();
extern s32 func_80036290();
extern s32 func_80036734();
extern void func_800341f4(Part_u27 *, s16, s16, s32);
extern void func_80042824(MATRIX *, SVECTOR_u28 *, VECTOR *);
extern s32 func_800667d4(VECTOR *, s32, s32, s32);
extern s32 func_80032e74();
void ovl31_8016baa0(u8 arg0, s32 arg1, s32 arg2);

void ovl31_80168cd0(Work *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80032d14(s32, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, SVECTOR *);
    extern void func_80040e58(SVECTOR *, MATRIX *);
    extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
    extern void func_80066288(Work *, Part *);
    extern s32 func_80089d54(Work *, s32, s32, s32);
    extern GameState D_800c76b0;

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

void ovl31_80169b88(void *arg0) {
    (*(s32 (**)())((((s32)&ovl31_D_8016c504) + ((*(u8 *)((s8 *)(arg0) + (5))) * 4))))();
}

void ovl31_80169bbc(void) {

}

void ovl31_80169bc4(void) {

}

void ovl31_80169bcc(void *arg0) {
    (*(s32 (**)())((((s32)&ovl31_D_8016c504) + ((*(u8 *)((s8 *)(arg0) + (5))) * 4))))();
}

void ovl31_80169c00(Work_u5 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(Work_u5 *, s32);
    extern void func_80032ef4(Work_u5 *, s32, s32);
    extern void func_8003331c(Work_u5 *, s32, s32, s32);
    extern void func_800334c8(Work_u5 *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80037780(u32, s32, void *, SVECTOR_u5 *);
    extern void func_80077adc(u32, void *);
    extern void func_80077f30(s32, s32, Work_u5 *);
    extern s32 func_80089d54(Work_u5 *, s32, s32, s32);
    extern S_c76b0 D_800c76b0;

    SVECTOR_u5 vec;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8.w = 0x01000700;
        arg0->st.b.f06 = 1;
        D_800c76b0.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
    case 1:
        arg0->f28 += (arg0->f200 - arg0->f28) >> 1;
        arg0->f30 += (arg0->f204 - arg0->f30) >> 1;
        func_80032ef4(arg0, arg0->f1F6, 0x100);
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (arg0->f1E8.b.b1 == 8) {
            arg0->st.b.f06 = 2;
            arg0->f66 = arg0->f1F6;
            func_80077adc(0x04010001, &arg0->f28);
        }
        break;
    case 2:
        D_800c76b0.f19AE6 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        D_800c76b0.f19AE6 -= 0x800;
        if (func_80089d54(arg0, arg1, arg2, 0x200)) {
            arg0->st.b.f06 = 3;
        }
        break;
    case 3:
        arg0->f1E8.w = 0x02000000;
        arg0->st.b.f06 = 4;
        arg0->f66 += 0x12C;
        arg0->f00 &= ~8;
    case 4:
        if (arg0->f1E8.b.b1 < 10) {
            u8 *p;
            vec.vx = 0x100 - ((func_80033604() & 0xFF) << 1);
            vec.vy = 0x100 - ((func_80033604() & 0xFF) << 1);
            vec.vz = 0x100 - ((func_80033604() & 0xFF) << 1);
            p = arg0->f234;
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) << 1) + 0x830), arg0->f66, p + 0x38, &vec);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        arg0->f1E0 += arg0->f1E0 >> 1;
        arg0->st.b.f06 += func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032b5c(arg0, 0x800);
        if (arg0->f1E8.b.b1 == 3) {
            func_80077adc(0x04020001, &arg0->f28);
        }
        if (*arg0->f214 & 0x10000) {
            func_80077f30(2, 0, arg0);
            func_80052bd0(3, 0);
            func_80052c6c(6, 0xFA, 0);
        }
        break;
    case 5:
        arg0->st.b.f06 = 6;
        arg0->f1E8.w = 0x06000700;
    case 6:
        if (func_80089d54(arg0, arg0->f1A4, arg0->f218, 0x10200)) {
            arg0->st.w = 0x01000000;
            arg0->f25C = 0;
            arg0->f26F &= 0x7F;
            D_800c76b0.f19A5C &= ~0x40;
        }
        break;
    }
}

void ovl31_80169f7c(void) {

}

void ovl31_80169f84(void *arg0) {
    (*(s32 (**)())((((s32)&ovl31_D_8016c50c) + ((*(u8 *)((s8 *)(arg0) + (5))) * 4))))();
}

void ovl31_80169fb8(u8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern void func_800334c8(void *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, void *);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GameState_u8 D_800c76b0;

    SVECTOR_u8 sv;
    u8 *p;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x700;
        *(u8 *)(arg0 + 6) = 1;
        D_800c76b0.s18000.f1A5C |= 0x40;
        *(s8 *)(arg0 + 0x25C) = 1;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        if (*(u8 *)(arg0 + 5) == 0) {
            u8 *p3;
            p = *(u8 **)(arg0 + 0x234) + 0xBC0;
            sv.vx = *(s16 *)(p + 0x1E);
            sv.vy = *(s16 *)(p + 0x22);
            sv.vz = *(s16 *)(p + 0x26);
            p = *(u8 **)(arg0 + 0x234);
            func_80037780(0x1F40, *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
            func_80037780(0x21F40, *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
            func_80037780(0x21F40, (s16)(*(s16 *)(arg0 + 0x66) + 0x800), p + 0x38, &sv);
            *(s32 *)(p + 0x130) = 0x40;
            *(s32 *)(p + 0x134) = 0x30;
            *(u32 *)(p) |= 0x80;
            p3 = *(u8 **)(D_800c76b0.s18000.f1D40 + 0x234) + (0x12 - *(u8 *)(arg0 + 5) * 5) * 0x178;
            p = *(u8 **)(arg0 + 0x234) + 0xBC0;
            *(u32 *)(p) |= 0x4000;
            *(void **)(p + 0x64) = p3 + 0x38;
            *(void **)(p + 0x12C) = p3;
            *(s32 *)(p + 0x1C) = 0;
            *(s32 *)(p + 0x20) = 0x258;
            *(s32 *)(p + 0x24) = 0x12C - *(u8 *)(arg0 + 5) * 0x258;
        } else {
            u8 *base = *(u8 **)(arg0 + 0x234);
            u8 *p0 = base + 0x1B0;
            sv.vx = 0;
            sv.vy = -0x12C;
            sv.vz = 0;
            p = base + 0x178;
            func_80037780(0x1F40, *(s16 *)(arg0 + 0x66), p0, &sv);
            func_80037780(0x21F40, *(s16 *)(arg0 + 0x66), p0, NULL);
            func_80037780(0x21F40, (s16)(*(s16 *)(arg0 + 0x66) + 0x800), p0, NULL);
            *(u32 *)(base + 0x178) |= 0x80;
            *(s32 *)(p + 0x130) = 0x40;
            *(s32 *)(p + 0x134) = 0x30;
            func_80037780(0x1F40, *(s16 *)(arg0 + 0x66), *(u8 **)(arg0 + 0x234) + 0xBF8, NULL);
            func_80037780(0x1F40, *(s16 *)(arg0 + 0x66), *(u8 **)(arg0 + 0x234) + 0xD70, NULL);
            func_80037780(0x1F40, *(s16 *)(arg0 + 0x66), *(u8 **)(arg0 + 0x234) + 0x11D8, NULL);
        }
        func_80052bd0(2, 0);
        func_80052bd0(6, 0xA);
        func_80052bd0(0xA, 0x17);
        func_80052bd0(6, 0x28);
        func_80052c6c(0x1E, 0xFA, 0);
        func_80052d10(0x78, 0xFA, 0, 0x1E);
        func_80052bd0(3, 0x48);
        func_80052c6c(8, 0xFA, 0x48);
        /* fallthrough */
    case 1:
        if (*(u8 *)(arg0 + 5) == 0) {
            if (*(u8 *)(arg0 + 0x1E9) < 0x3C && (*(u8 *)(arg0 + 0x1E9) & 1)) {
                u8 *base = *(u8 **)(arg0 + 0x234);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 4) + 0x7D0), 0, base + 0xBF8, NULL);
                sv.vx = 0;
                sv.vy = -0x258;
                sv.vz = 0;
                p = *(u8 **)(arg0 + 0x234);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0x7D0), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
            }
        } else {
            if (*(u8 *)(arg0 + 0x1E9) < 0x3C && (*(u8 *)(arg0 + 0x1E9) & 1)) {
                u8 *base = *(u8 **)(arg0 + 0x234);
                func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 8) + 0xFA0), *(s16 *)(arg0 + 0x66), base + 0x1B0, NULL);
            }
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *(u8 *)(arg0 + 6) = 2;
        }
        func_80032b5c(arg0, 0);
        break;
    case 2:
        break;
    }
}

void ovl31_8016a408(u8 *arg0, s32 arg1, s32 arg2) {
    extern void func_80032b5c(void *, s32);
    extern void func_80032ef4(void *, s32, s32);
    extern void func_8003331c(void *, s32, s32, s32);
    extern void func_800334c8(void *, s32, s32, s32);
    extern u32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, void *);
    extern void func_80077adc(s32, void *);
    extern void func_80077f30(s32, s32, void *);
    extern s32 func_80089d54(void *, s32, s32, s32);
    extern GameState_u9 D_800c76b0;

    SVECTOR_u9 sv;
    u8 *p;

    switch (*(u8 *)(arg0 + 6)) {
    case 0:
        *(s32 *)(arg0 + 0x1E8) = 0x01000700;
        *(u8 *)(arg0 + 6) = 1;
        D_800c76b0.s18000.f1A5C |= 0x40;
        *(u8 *)(arg0 + 0x25C) = 1;
        *(u8 *)(arg0 + 0x26F) |= 0x80;
        func_80077adc(0x04010001, arg0 + 0x28);
        *(u32 *)(arg0) |= 2;
        func_80052c6c(0x1E, 0x78, 5);
        /* fallthrough */
    case 1:
        *(s32 *)(arg0 + 0x28) += (*(s16 *)(arg0 + 0x200) - *(s32 *)(arg0 + 0x28)) >> 1;
        *(s32 *)(arg0 + 0x30) += (*(s16 *)(arg0 + 0x204) - *(s32 *)(arg0 + 0x30)) >> 1;
        func_80032ef4(arg0, *(s16 *)(arg0 + 0x1F6), 0x100);
        func_80089d54(arg0, arg1, arg2, 0x200);
        if (*(u8 *)(arg0 + 0x1E9) == 8) {
            *(u8 *)(arg0 + 6) = 2;
            *(u16 *)(arg0 + 0x66) = *(u16 *)(arg0 + 0x1F6);
            func_80077adc(0x04010001, arg0 + 0x28);
        }
        break;
    case 2:
        D_800c76b0.s18000.f1AE6 += 0x800;
        func_8003331c(arg0, arg1, arg2, 0);
        D_800c76b0.s18000.f1AE6 -= 0x800;
        if (func_80089d54(arg0, arg1, arg2, 0x200) != 0) {
            *(u8 *)(arg0 + 6) = 3;
        }
        if (*(u8 *)(arg0 + 0x1E9) == 0x1E) {
            func_80077adc(0x04000001, arg0 + 0x28);
            p = *(u8 **)(arg0 + 0x234);
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
            *(u32 *)(p) |= 0x80;
            p = *(u8 **)(arg0 + 0x234) + 0x178;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
            p = *(u8 **)(arg0 + 0x234) + 0x2F0;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
            p = *(u8 **)(arg0 + 0x234) + 0x758;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
            p = *(u8 **)(arg0 + 0x234) + 0xBC0;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
            p = *(u8 **)(arg0 + 0x234) + 0xD38;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
            p = *(u8 **)(arg0 + 0x234) + 0x11A0;
            *(u32 *)(p) |= 0x80;
            *(s32 *)(p + 0x130) = 0x30;
            *(s32 *)(p + 0x134) = 0x202020;
        }
        break;
    case 3:
        *(s32 *)(arg0 + 0x1E8) = 0x02000000;
        *(u8 *)(arg0 + 6) = 4;
        *(u16 *)(arg0 + 0x66) += 0x64;
        *(u32 *)(arg0) &= ~8;
        /* fallthrough */
    case 4:
        if (*(u8 *)(arg0 + 0x1E9) < 0xA) {
            sv.vx = 0x100 - ((func_80033604() & 0xFF) * 2);
            sv.vy = 0x100 - ((func_80033604() & 0xFF) * 2);
            sv.vz = 0x100 - ((func_80033604() & 0xFF) * 2);
            p = *(u8 **)(arg0 + 0x234);
            func_80037780(((func_80033604() & 1) << 16) | (((func_80033604() & 0xFF) * 2) + 0x830), *(s16 *)(arg0 + 0x66), p + 0x38, &sv);
        }
        if (*(u8 *)(arg0 + 0x1E9) == 3) {
            func_80077adc(0x04020001, arg0 + 0x28);
        }
        if (**(u32 **)(arg0 + 0x214) & 0x10000) {
            func_80077f30(2, 0, arg0);
            func_80052bd0(3, 0);
            func_80052c6c(6, 0xFA, 0);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        func_80089d54(arg0, arg1, arg2, 0x400);
        func_80032b5c(arg0, 0x800);
        if (*(u8 *)(arg0 + 0x1E9) == 0x23) {
            *(u8 *)(arg0 + 6) = 5;
            *(s32 *)(arg0 + 0x1E8) = 0x02550F00;
            func_80052bd0(5, 0);
            func_80052c6c(5, 0x78, 0);
            func_80052d10(0x3C, 0xFA, 0, 5);
        }
        break;
    case 5:
        *(u8 *)(arg0 + 6) += func_80089d54(arg0, *(s32 *)(arg0 + 0x1A4), *(s32 *)(arg0 + 0x218), 0x100);
        break;
    case 6:
        break;
    }
}

s32 ovl31_8016a87c(void *arg0, s16 arg1) {
    s32 a = (~arg1 & 1) << 10;
    u32 h = *(u16 *)((u8 *)arg0 + 0x66);
    s32 b = a;

    if (((u32)arg0 << 1) & 1U) {
        a = 1;
        b = 2;
        *(u16 *)((u8 *)arg0 + 0x68) = h;
        *(u16 *)((u8 *)arg0 + 0x6a) = h;
        h = 3;
    }
    if (((u32)arg0 << 2) & 1U) {
        return h;
    }
    a = a - h;
    a = a + 0x400;
    a = a & 0xFFF;
    a = (u32)a < 0x800U;
    if (a) {
        return b;
    }
    return b | 0x800;
}

void ovl31_8016a8c0(void *arg0, s32 arg1) {
    extern s32 func_80040e58();
    extern s32 func_800424ec();

    s32 temp_s1;
    s32 temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x14;
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s2);
    temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_800424ec(temp_s2, temp_s1 + 8, arg1);
    func_800424ec(arg1, temp_s1 + 0xD40, arg1);
    func_800424ec(arg1, temp_s1 + 0xEB8, arg1);
    func_800424ec(arg1, temp_s1 + 0x1610, arg1);
    func_800424ec(arg1, temp_s1 + 0x1788, arg1);
    func_800424ec(arg1, temp_s1 + 0x1900, arg1);
    func_800424ec(arg1, temp_s1 + 0x1A78, arg1);
}

void ovl31_8016a978(void *arg0, s32 arg1) {
    extern s32 func_80040e58();
    extern s32 func_800424ec();

    s32 temp_s1;
    s32 temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x14;
    func_80040e58((unsigned char *)(arg0) + 0x64, temp_s2);
    temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_800424ec(temp_s2, temp_s1 + 8, arg1);
    func_800424ec(arg1, temp_s1 + 0xD40, arg1);
    func_800424ec(arg1, temp_s1 + 0xEB8, arg1);
    func_800424ec(arg1, temp_s1 + 0x1030, arg1);
    func_800424ec(arg1, temp_s1 + 0x11A8, arg1);
    func_800424ec(arg1, temp_s1 + 0x1320, arg1);
}

void ovl31_8016aa20(Work_u13 *arg0, s32 arg1, s32 arg2) {
    extern s16 func_80040bb4(s32);
    extern void func_80040e58(void *, MATRIX *);
    extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);

    MATRIX mat;
    Part_u13 *p;

    p = arg0->f234;
    func_80040e58(arg0->f64, &arg0->f14);
    func_800424ec(&arg0->f14, &p[0].mat, &mat);
    func_800424ec(&mat, &p[9].mat, &mat);
    func_800424ec(&mat, &p[10].mat, &mat);
    if (arg2 == 0) {
        p = &p[19];
        func_800424ec(&mat, &p[-4].mat, &mat);
    } else {
        p = &p[14];
    }
    func_800424ec(&mat, &p[-3].mat, &mat);
    func_800424ec(&mat, &p[-2].mat, &mat);
    func_800424ec(&mat, &p[-1].mat, &mat);
    func_800424ec(&mat, &p[0].mat, &mat);
    if (arg1 == 0) {
        arg0->f14.t[0] -= (mat.t[0] - p->f4C);
        arg0->f14.t[2] -= (mat.t[2] - p->f54);
    } else {
        s32 dx = mat.t[0] - p->f4C;
        s32 dz = mat.t[2] - p->f54;
        arg0->f1E0 = func_80040bb4(dx * dx + dz * dz);
    }
}

void ovl31_8016ab84(void *arg0, s32 arg1) {
    extern s32 func_80066288();

    if ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1) {
        (*(s32 (**)())((((s32)&ovl31_D_8016c518) + ((*(u8 *)((s8 *)(arg0) + (0x2C4))) * 4))))();
        func_80066288(arg0, arg1);
    }
}

void ovl31_8016abe8(void *arg0, void *arg1) {
    u8 temp_v1;
    void *temp_v1_2;
    void *temp_v1_3;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2C5)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (0x2C3))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x2C6))) = 0x78;
        
    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C3))) == 0x3F) {
            (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 2U;
        }
        temp_v1_2 = (*(s32 **)((s8 *)(arg1) + (0x120)));
        (*(u16 *)((s8 *)(temp_v1_2) + (0x10))) = (u16) ((s32) ((*(u16 *)((s8 *)(temp_v1_2) + (0x10))) << 0x10) >> 0x11);
        temp_v1_3 = (*(s32 **)((s8 *)(arg1) + (0x120)));
        (*(u16 *)((s8 *)(temp_v1_3) + (0x14))) = (u16) ((s32) ((*(u16 *)((s8 *)(temp_v1_3) + (0x14))) << 0x10) >> 0x11);
        (*(s16 *)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x120)))) + (0x18))) = (s16) ((*(s8 *)((((s32)&ovl31_D_8016c498) + (*(u8 *)((s8 *)(arg0) + (0x2C3)))))) * 0x10);
        break;
    case 2:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C3))) == 0x3F) {
            (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 3U;
        }
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x120)))) + (0x10))) = (u16) ((*(s8 *)((((s32)&ovl31_D_8016c498) + (s32) (void *) (*(u8 *)((s8 *)(arg0) + (0x2C3)))))) * 0x10);
        break;
    case 3:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C3))) == 0x3F) {
            (*(u8 *)((s8 *)(arg0) + (0x2C5))) = 1U;
        }
        (*(u16 *)((s8 *)((*(s32 **)((s8 *)(arg1) + (0x120)))) + (0x14))) = (u16) ((*(s8 *)((((s32)&ovl31_D_8016c498) + (*(u8 *)((s8 *)(arg0) + (0x2C3)))))) * 0x10);
        break;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2C3))) = (u8) (((*(u8 *)((s8 *)(arg0) + (0x2C3))) + 1) & 0x3F);
}

void ovl31_8016ad10(EnemyWork *arg0, Part_u16 *arg1) {
    extern u32 func_80033604(void);

    s32 pad[2];

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
    case 1:
        arg1->f120->f10 += arg0->f2C6;
        arg1->f120->f14 += arg0->f2C6 / 4;
        arg0->f2C6 += 4;
        arg1->f120->f18 >>= 1;
        if (arg1->f120->f14 > 0x400) {
            arg1->f120->f14 = 0x400;
        }
        if (arg1->f120->f10 > 0xC00) {
            arg1->f120->f10 = 0xC00;
            arg0->f2C5 = 2;
        }
        break;
    case 2:
        arg1->f120->f10 -= arg0->f2C6;
        arg1->f120->f14 += arg0->f2C6;
        arg0->f2C6 += 8;
        if (arg1->f120->f14 > 0x1000) {
            arg1->f120->f14 = 0x1000;
            arg0->f2C5 = 3;
            arg0->f2C6 = 0;
            arg0->f2CA = 0xA;
            {
                u32 a = func_80033604();
                u32 b = func_80033604();
                u32 c = func_80033604();
                a &= 0xFF; a <<= 1; a += 0x400;
                b &= 0xFF; b += a;
                c &= 0xFF; c += b;
                arg0->f2C8 = c;
            }
        }
        break;
    case 3:
        arg1->f120->f10 >>= 1;
        arg1->f120->f14 -= arg0->f2C6;
        arg1->f120->f18 += arg0->f2C6;
        arg0->f2C6 += 0x20;
        if (arg0->f2C6 > 0x100) {
            arg0->f2C6 = 0x100;
        }
        if (arg1->f120->f18 > arg0->f2C8) {
            arg1->f120->f18 = arg0->f2C8;
            arg1->f120->f14 = 0x1000 - arg0->f2C8;
            arg0->f2C5 = 4;
            arg0->f2C6 = 0;
            arg0->f2C8 -= (func_80033604() & 0xFF) + 0x264;
            if (--arg0->f2CA == -1) {
                arg0->f2C5 = 5;
            }
        }
        break;
    case 4:
        arg1->f120->f14 += arg0->f2C6;
        arg1->f120->f18 -= arg0->f2C6;
        arg0->f2C6 += 8;
        if (arg0->f2C6 > 0x40) {
            arg0->f2C6 = 0x40;
        }
        if (arg1->f120->f18 < arg0->f2C8) {
            arg1->f120->f14 = 0x1000 - arg0->f2C8;
            arg1->f120->f18 = arg0->f2C8;
            arg0->f2C5 = 3;
            arg0->f2C6 = 0;
            arg0->f2C8 += (func_80033604() & 0xFF) + 0x2C8;
        }
        break;
    case 5:
        arg1->f120->f14 -= 0x20;
        arg1->f120->f18 -= 0x20;
        if (arg1->f120->f18 < 0) {
            arg1->f120->f18 = 0;
        }
        if (arg1->f120->f14 < 0) {
            arg1->f120->f14 = 0;
        }
        if (arg1->f120->f14 == 0 && arg1->f120->f18 == 0) {
            arg0->f2C4 = 0;
            arg0->f2C5 = 0;
        }
        break;
    }
}

void ovl31_8016b080(Work_u17 *arg0, Work2 *arg1) {
    extern u32 func_80033604(void);

    s32 pad[2];
    s32 r;
    u8 idx;

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
        r = func_80033604();
        idx = (((r & 0xFF) >> (func_80033604() & 3)) & 1) + 5;
        arg0->f2D0 = idx;
        arg0->f2D1 = 11 - idx;
        arg0->f2C8 = ovl31_D_8016c53c[func_80033604() & 0x1F] + 0x800;
    case 1:
        arg1->f120[arg0->f2D0].f0 += arg0->f2C6;
        arg0->f2C6++;
        arg1->f120[arg0->f2D1].f0 += arg0->f2C6 / 3;
        if (arg1->f120[arg0->f2D1].f0 > 0x1000 - arg0->f2C8) {
            arg1->f120[arg0->f2D1].f0 = 0x1000 - arg0->f2C8;
        }
        arg1->f120[4].f0 >>= 1;
        if (arg1->f120[arg0->f2D0].f0 > arg0->f2C8) {
            arg1->f120[arg0->f2D0].f0 = arg0->f2C8;
            arg0->f2C4 = 6;
            arg0->f2C5 = 0;
        }
        break;
    }
}

void ovl31_8016b214(void *arg0, void *arg1) {
    s32 pad[2];

    switch (*(u8 *)((u8 *)arg0 + 0x2C5)) {
    case 0:
        *(u8 *)((u8 *)arg0 + 0x2C5) = 1;
        *(s16 *)((u8 *)arg0 + 0x2C6) = 8;
    case 1:
        (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 -= *(s16 *)((u8 *)arg0 + 0x2C6);
        (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D1)].f0 -= *(s16 *)((u8 *)arg0 + 0x2C6);
        if ((*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D1)].f0 < 0) {
            (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D1)].f0 = 0;
        }
        *(s16 *)((u8 *)arg0 + 0x2C6) *= 2;
        *(s16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) >>= 1;
        if ((*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 < -0x338) {
            (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 = -0x338;
        }
        if ((*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 == -0x338 &&
            (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D1)].f0 == 0) {
            *(u8 *)((u8 *)arg0 + 0x2C5) = 2;
            *(s16 *)((u8 *)arg0 + 0x2C6) = 0;
        }
        break;
    case 2:
        (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 += *(s16 *)((u8 *)arg0 + 0x2C6);
        *(s16 *)((u8 *)arg0 + 0x2C6) += 1;
        if ((*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 > 0) {
            (*(Elem4 **)((u8 *)arg1 + 0x120))[*(u8 *)((u8 *)arg0 + 0x2D0)].f0 = 0;
            *(u8 *)((u8 *)arg0 + 0x2C5) = 3;
        }
        break;
    case 3:
        *(s8 *)((u8 *)arg0 + 0x2C4) = 0;
        *(u8 *)((u8 *)arg0 + 0x2C5) = 0;
        break;
    }
}

void ovl31_8016b3a8(Work_u19 *arg0, Sub *arg1) {
    extern s32 func_80033604(void);

    s32 pad[2];
    u8 r;
    u8 idx;

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
        r = func_80033604();
        idx = ((r >> (func_80033604() & 3)) & 1) + 5;
        arg0->f2D0 = idx;
        arg0->f2D1 = 11 - idx;
        arg0->f2C8 = ovl31_D_8016c53c[func_80033604() & 0x1F] + 0x800;
    case 1:
        arg1->f120[arg0->f2D0].x += arg0->f2C6;
        arg0->f2C6 += 8;
        arg1->f120[arg0->f2D1].x += arg0->f2C6 / 3;
        if (arg1->f120[arg0->f2D1].x > 0x1000 - arg0->f2C8) {
            arg1->f120[arg0->f2D1].x = 0x1000 - arg0->f2C8;
        }
        arg1->f120[4].x >>= 1;
        if (arg1->f120[arg0->f2D0].x > arg0->f2C8) {
            arg1->f120[arg0->f2D0].x = arg0->f2C8;
            arg0->f2C4 = 6;
            arg0->f2C5 = 0;
        }
        break;
    }
}

void ovl31_8016b53c(Work_u20 *arg0, Sub *arg1) {
    s32 pad[2];

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
    case 1:
        arg1->f120[arg0->f2D0].x -= arg0->f2C6;
        arg1->f120[arg0->f2D1].x -= arg0->f2C6;
        if (arg1->f120[arg0->f2D1].x < 0) {
            arg1->f120[arg0->f2D1].x = 0;
        }
        if (arg1->f120[arg0->f2D0].x < 0) {
            arg1->f120[arg0->f2D0].x = 0;
        }
        arg0->f2C6 += 2;
        arg1->f120[4].x >>= 1;
        if (arg1->f120[arg0->f2D0].x == 0 && arg1->f120[arg0->f2D1].x == 0) {
            arg0->f2C4 = 0;
            arg0->f2C5 = 0;
        }
        break;
    }
}

void ovl31_8016b648(Work_u21 *arg0, Work2_u21 *arg1) {
    extern u32 func_80033604(void);

    switch (arg0->f2C5) {
    case 0:
        arg0->f2C3 = 0;
        arg0->f2C5 = 1;
        arg0->f2C6 = 0;
        arg0->f2CA = 0x78;
        arg0->f2C8 = ((func_80033604() & 0xFF) >> 1) + 0x80;
        arg0->f2CB = 0;
    case 1:
        arg1->f120[4].f00 >>= 1;
        arg1->f120[arg0->f2D0].f00 -= arg0->f2C6;
        arg1->f120[arg0->f2D1].f00 += arg0->f2C6;
        if (arg0->f2CB != 0) {
            arg0->f2C6 -= 8;
            if (arg0->f2C6 < 0) {
                arg0->f2C5 = 2;
                arg0->f2C6 = 0;
                {
                    s32 r = ((func_80033604() & 0xFF) >> 1) + 0x138;
                    s16 val = arg1->f120[arg0->f2D1].f00;
                    arg0->f2CB = 0;
                    arg0->f2C8 = val - r;
                }
                break;
            }
        } else {
            arg0->f2C6 += 4;
            if (arg0->f2C6 > 0x100) {
                arg0->f2C6 = 0x100;
            }
        }
        if (arg1->f120[arg0->f2D1].f00 > arg0->f2C8 && arg0->f2CB == 0) {
            arg0->f2CB = 1;
        }
        break;
    case 2:
        arg1->f120[arg0->f2D0].f00 += arg0->f2C6;
        arg1->f120[arg0->f2D1].f00 -= arg0->f2C6;
        if (arg0->f2CB != 0) {
            arg0->f2C6 -= 4;
            if (arg0->f2C6 < 0) {
                arg0->f2C5 = 1;
                arg0->f2C6 = 0;
                {
                    s32 r = ((func_80033604() & 0xFF) >> 1) + 0x178;
                    s16 val = arg1->f120[arg0->f2D1].f00;
                    arg0->f2CB = 0;
                    arg0->f2C8 = val + r;
                }
                break;
            }
        } else {
            arg0->f2C6 += 2;
            if (arg0->f2C6 > 0x100) {
                arg0->f2C6 = 0x100;
            }
        }
        if (arg1->f120[arg0->f2D1].f00 < arg0->f2C8 && arg0->f2CB == 0) {
            arg0->f2CB = 1;
        }
        break;
    }
    arg0->f2C3 = (arg0->f2C3 + 1) & 0x3F;
}

void ovl31_8016b8d4(Obj_ovl31_8016b8d4 *arg0) {
    extern void func_80040e58(SVECTOR_u22 *, void *);

    SVECTOR_u22 vec;
    u16 ang;
    s32 v;
    s32 i;
    s32 sum;
    u8 *base;

    arg0->f250 = &D_800e1130;
    func_800349d0(arg0, arg0->f66, &ang);
    v = ang & 0xFFF;
    ang = v;
    if (v >= 0x801) {
        ang = v - 0xFFF;
    }
    i = 0;
    sum = 0;
    if (arg0->f1AA & 1) {
        s32 *p1 = ovl31_D_8016c57c;
        u8 *p0 = *(u8 **)(arg0->f234 + 0xFD0);
        do {
            sum += ((*p1 << 4) * *(s16 *)(p0 + 0xC)) >> 16;
            p1++;
            i++;
            p0 += 4;
        } while (i < 4);
        if (sum < -0x2C8) {
            sum = -0x2C8;
        }
        if (sum > 0) {
            sum = 0;
        }
    }
    base = arg0->f234;
    i = (s32)(base + 0x2630);
    vec.x = *(u16 *)(i + 0x58);
    vec.y = *(u16 *)(i + 0x5A) + ang;
    vec.z = *(u16 *)(i + 0x5C) + sum;
    func_80040e58(&vec, base + 0x2638);
}

void ovl31_8016b9c8(s32 arg0, s16 arg1, s32 arg2) {
    extern s32 func_80040e58();
    extern s32 func_8004276c();

    SVECTOR_u23 sv;
    MATRIX_u23 mat;

    sv.vy = arg1;
    sv.vx = 0;
    sv.vz = 0;
    func_80040e58(&sv, &mat);
    func_8004276c(&mat, arg2, arg0 + 0x1E0);
}

s32 ovl31_8016ba28(s32 arg0, s32 arg1) {
    return func_80036008(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2630, ((s32)&ovl31_D_8016c680), arg1);
}

void ovl31_8016ba54(s32 arg0) {
    s32 temp_s0;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2630;
    func_80036290(arg0, temp_s0, ((s32)&ovl31_D_8016c680));
    func_80036734(arg0, temp_s0);
}

void ovl31_8016baa0(u8 arg0, s32 arg1, s32 arg2) {
    extern u8 ovl31_D_8016c3ac;

    void *temp_v1;

    temp_v1 = (arg0 * 0x1C) + ((s32)&ovl31_D_8016c3ac);
    (*(s8 *)((s8 *)(temp_v1) + (2))) = arg1;
    (*(s8 *)((s8 *)(temp_v1) + (3))) = arg2;
}

void ovl31_8016bac8(Work_u27 *arg0, u8 arg1) {
    extern Entry ovl31_D_8016c3ac[];

    Entry *e = &ovl31_D_8016c3ac[arg1];
    s16 old0 = e->f08;
    s16 old1 = e->f0A;
    Part_u27 *part = &arg0->f234[e->f14];

    if (e->f00 > e->f02) {
        e->f08 = -1;
    }
    if (e->f00 < e->f02) {
        e->f08 = 1;
    }
    if (e->f01 > e->f03) {
        e->f0A = -1;
    }
    if (e->f01 < e->f03) {
        e->f0A = 1;
    }

    if (-e->f08 == old0) {
        e->f04.w = (e->f04.w * 2) / 3;
    }
    if (-e->f0A == old1) {
        e->f06.w = (e->f06.w * 2) / 3;
    }

    if (e->f00 == e->f02) {
        s32 v = e->f04.w;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            e->f00 = e->f02;
            e->f08 = 0;
            e->f04.w = 0;
        }
    }
    if (e->f01 == e->f03) {
        s32 v = e->f06.w;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            e->f01 = e->f03;
            e->f0A = 0;
            e->f06.w = 0;
        }
    }

    if (e->f00 == e->f02 && (e->f00 >= e->f15 || e->f00 <= e->f16)) {
        e->f04.w = 0;
        e->f08 = 0;
    }
    if (e->f01 == e->f03 && (e->f01 >= e->f17 || e->f01 <= e->f18)) {
        e->f06.w = 0;
        e->f0A = 0;
    }

    {
        s8 tmp0 = e->f00;
        old0 = tmp0;
        old1 = e->f01;
        e->f04.w += e->f08;
        e->f00 = tmp0 + e->f04.b.lo;
        e->f06.w += e->f0A;
        e->f01 += e->f06.b.lo;
    }

    if (e->f00 > e->f15) {
        e->f00 = e->f15;
    }
    if (e->f00 < e->f16) {
        e->f00 = e->f16;
    }
    if (e->f01 > e->f17) {
        e->f01 = e->f17;
    }
    if (e->f01 < e->f18) {
        e->f01 = e->f18;
    }

    { s16 d0 = e->f00 - old0; s16 d1 = e->f01 - old1; func_800341f4(part, d1, d0, D_800eb290); }
}

s32 ovl31_8016bdc4(Work_u28 *arg0, SVECTOR_u28 *arg1, s16 arg2, u16 arg3) {
    extern s16 func_80032d14(s16, s16, s16, s16);
    extern s32 func_80040bb4(s32);
    extern void func_80040e58(SVECTOR_u28 *, MATRIX *);
    extern GState D_800c76b0;

    SVECTOR_u28 sv;
    MATRIX m;
    VECTOR v;
    s16 i;
    s32 dx, dz;

    sv.vy = func_80032d14(D_800c76b0.f19AA8, D_800c76b0.f19AB0, arg0->f28, arg0->f30);
    sv.vx = 0;
    sv.vz = 0;
    func_80040e58(&sv, &m);
    sv.vx = arg2;
    sv.vy = 0;
    func_80042824(&m, &sv, &v);
    v.vx += D_800c76b0.f19AA8;
    v.vz += D_800c76b0.f19AB0;
    if (arg3 != 0) {
        if (func_800667d4(&v, 0x578, 1, 0x500) != 0) {
            for (i = 0; i < 9; i++) {
                v.vx = D_800c76b0.f19AA8 + ovl31_D_8016c28c[i].x;
                v.vz = D_800c76b0.f19AB0 + ovl31_D_8016c28c[i].z;
                if (func_800667d4(&v, 0x578, 1, 0x500) == 0) {
                    break;
                }
            }
        }
    }
    dx = v.vx - arg0->f28;
    dz = v.vz - arg0->f30;
    arg1->vx = v.vx;
    arg1->vz = v.vz;
    return func_80040bb4(dx * dx + dz * dz);
}

void ovl31_8016bf68(void *arg0) {
    extern s32 func_80033604(void);
    extern s32 func_80040bb4();

    u32 best;
    s32 r;
    s32 x;
    s32 side;
    u8 i;
    u8 base;
    u8 cnt;
    u16 flg;

    best = 0x7FFFFFFF;
    r = func_80033604();
    side = ((r & 0xFF) >> (func_80033604() & 3)) & 1;
    x = *(s32 *)((s8 *)arg0 + 0x28);
    if (x < -0x3A98) {
        side = 0;
    }
    if (x >= -0x2E17) {
        side = 1;
    }
    i = 0;
    base = (side & 0xFF) * 4;
    cnt = 0;
    flg = *(u16 *)((s8 *)arg0 + 0x2B6);
    ovl31_D_8016c2d0 = 0;
    if (flg & 0x20) {
        base = ((side & 0xFF) ^ 1) * 4;
    }
    do {
        if (func_80032e74(arg0, ovl31_D_8016c2b0[base + i].x, ovl31_D_8016c2b0[base + i].z, 0x270) == 0) {
            ovl31_D_8016c2d0 += 1;
            ovl31_D_8016c2d4[cnt] = base + i;
            cnt++;
        }
    } while (++i < 4);
    i = 0;
    base = side * 8;
    ovl31_D_8016c318 = 0;
    do {
        s32 dx = D_800df6b0.unk_1AA8 - ovl31_D_8016c2d8[base + i].x;
        s32 dz = D_800df6b0.unk_1AB0 - ovl31_D_8016c2d8[base + i].z;
        u32 d = func_80040bb4(dx * dx + dz * dz);
        if (d < best) {
            ovl31_D_8016c318 = base + i;
            best = d;
        }
    } while (++i < 8);
}
