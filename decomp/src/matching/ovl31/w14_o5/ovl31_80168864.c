#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    s32 m[8];
} MATRIX;

typedef struct {
    u8 pad0[0x4E];
    u16 f4E;
    u8 pad50[2];
    u16 f52;
    u8 pad54[2];
    u16 f56;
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
    u8 pad08[0x22];
    s16 f2A;
    s32 f2C;
    u8 pad30[2];
    s16 f32;
    u8 pad34[0x1AC];
    u16 f1E0;
    u8 pad1E2[0x52];
    Part31 *f234;
    u8 pad238[0x36];
    u8 f26E;
    u8 pad26F[0x29];
    u32 f298;
    u8 pad29C[0x1A];
    u16 f2B6;
    u8 f2B8;
    u8 f2B9;
    u8 pad2BA[2];
    s8 f2BC;
    u8 pad2BD[5];
    s8 f2C2;
    u8 pad2C3[0xC];
    u8 f2CF;
    u8 pad2D0[4];
    u16 f2D4;
} Work31;

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState;

extern s32 func_80032d14(s16, s16, s16, s16);
extern u32 func_80033604(void);
extern void func_80037780(s32, s32, void *, SVECTOR *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void func_80077d18(s32, Work31 *);
extern void ovl31_8016250c(Work31 *, s32, s32);
extern void ovl31_80167228(Work31 *);
extern void ovl31_80167360(Work31 *);
extern void ovl31_80167498(Work31 *);
extern void ovl31_80167628(Work31 *);
extern void ovl31_801678c0(Work31 *);
extern GameState D_800c76b0;
extern s32 D_800e9028;
extern u8 ovl31_D_8016c4e4[];

void ovl31_80168864(Work31 *arg0, s32 arg1, s32 arg2) {
    SVECTOR v1;
    SVECTOR v2;
    MATRIX mat;
    Part31 *p;
    u16 ang;

    if (arg0->f04.b.b2 == 0) {
        p = &arg0->f234[10];
        ang = func_80032d14(arg0->f2A, arg0->f32, D_800c76b0.s18000.f1AAA, D_800c76b0.s18000.f1AB2);
        v1.vx = 0;
        v1.vy = ang;
        v1.vz = 0;
        func_80040e58(&v1, &mat);
        v1.vx = 200;
        v1.vy = -200;
        v2.vx = arg0->f1E0 * 4 + 300;
        v2.vy = 0;
        v2.vz = 0;
        if ((u8)(arg0->f26E % 3) == 0) {
            v1.vx = 150;
            v1.vy = 800;
            v2.vx = arg0->f1E0 * 2 + 150;
            v2.vy = 700;
        }
        func_8004276c(&mat, &v1, &v1);
        v1.vx += p->f4E;
        v1.vy += p->f52;
        v1.vz += p->f56;
        func_8004276c(&mat, &v2, &v2);
        v2.vx += p->f4E;
        v2.vy += p->f52;
        v2.vz += p->f56;
        if (arg0->f04.b.b1 != 0x10 && arg0->f04.b.b1 != 0xC) {
            func_80037780((((func_80033604() & 0xFF) << 3) + 0x17D0) | 0x10000, (s16)ang, &D_800e9028, &v1);
            v1.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
            func_80037780(((func_80033604() & 0xFF) << 3) + 0x17D0, (s16)ang, &D_800e9028, &v1);
            func_80037780(((func_80033604() & 0xFF) << 3) + 0x17D0, (s16)ang, &D_800e9028, &v2);
            v1.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
            func_80037780(((func_80033604() & 0xFF) << 3) + 0x17D0, (s16)ang, &D_800e9028, &v2);
            if (arg0->f04.b.b1 != 1) {
                func_80077d18(13, arg0);
            }
        }
        if (arg0->f04.b.b1 == 5 || arg0->f04.b.b1 == 6) {
            arg0->f2BC = 1;
        }
        if (arg0->f26E < 3) {
            if (arg0->f04.b.b1 == 9) {
                ovl31_80167498(arg0);
            }
            if (arg0->f04.b.b1 == 17) {
                ovl31_80167628(arg0);
            }
            if (arg0->f04.b.b1 == 10) {
                ovl31_80167228(arg0);
            }
            if (arg0->f04.b.b1 == 11) {
                ovl31_80167360(arg0);
            }
        }
        if (arg0->f04.b.b1 == 14) {
            ovl31_801678c0(arg0);
        }
        arg0->f2B9 += ovl31_D_8016c4e4[arg0->f04.b.b1 - 1];
        if (!(arg0->f2B6 & 1)) {
            arg0->f2B6 |= 1;
            arg0->f2B8 = 15;
        }
        arg0->f2D4 += 20;
        arg0->f04.w = arg0->f298;
        if (arg0->f2CF == 0 && arg0->f2C == 0 && !(func_80033604() & 3)) {
            if (!(arg0->f2B6 & 4)) {
                arg0->f04.w = 0x010B0000;
                arg0->f2C2 = 1;
                if (!(func_80033604() & 3)) {
                    arg0->f2C2 = 4;
                }
                if (!(func_80033604() & 3)) {
                    arg0->f04.w = 0x01050000;
                }
            }
        }
        arg0->f2B6 |= 0x200;
        ovl31_8016250c(arg0, arg1, arg2);
        arg0->f2B6 &= ~0x200;
    }
}
