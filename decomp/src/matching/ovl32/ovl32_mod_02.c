/* Merged Pure-C TU: ovl32/ovl32_mod_02 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x107E];
    s16 f107E;
} SubWork;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AA8;
        s32 f1AAC;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } f1AB0;
        u8 pad1AB4[0x32];
        s16 f1AE6;
        u8 pad1AE8[0x1CC];
        SubWork *f1CB4;
    } s18000;
} GameState;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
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
    u8 pad34[0x10E];
    s16 f142;
    u8 pad144[2];
    s16 f146;
    u8 pad148[2];
    s16 f14A;
    u8 pad14C[0x122];
    u8 f26E;
    u8 pad26F[0x29];
    s32 f298;
    u8 pad29C[0x21];
    s8 f2BD;
    u8 f2BE;
    u8 pad2BF[2];
    s8 f2C1;
    u16 f2C2;
} Work;

extern GameState D_800c76b0;
extern s32 D_800e9028;
extern u8 ovl32_D_80166ff8[];

extern s32 func_80032d14(s32, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80037780(u32, s32, void *, SVECTOR *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void ovl32_801623b0(Work *, s32, s32);
extern void ovl32_80163974(Work *);
extern void ovl32_80163bbc(Work *);
extern void ovl32_80163ddc(Work *);
extern void ovl32_80163e98(Work *);
extern s32 func_80032b5c();
extern s32 func_800334c8();
extern s32 func_80089d54();
extern s32 ovl32_80164750();
void ovl32_8016464c(void *arg0, s32 arg1, s32 arg2);

void ovl32_80164180(Work *arg0, s32 arg1, s32 arg2) {
    extern void func_80077d18(s32, Work *);

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;

    if (arg0->f04.b.b2 == 0) {
        s32 hit;
        s32 ang;

        sv1.vx = 0;
        sv1.vz = 0;
        sv1.vy = D_800c76b0.s18000.f1AE6;
        func_80040e58(&sv1, &mat);
        sv1.vx = 0x1000;
        sv1.vy = 0;
        func_8004276c(&mat, &sv1, &sv1);
        hit = 0;
        if (sv1.vx < -0x40 && arg0->f04.b.b1 != 0x10 && (arg0->f04.b.b1 < 9 || arg0->f04.b.b1 > 0xC)) {
            u32 r;
            s32 px = D_800c76b0.s18000.f1AA8.w - 0xC6F;
            sv2.vz = (sv1.vz * (arg0->f28.w - px)) / sv1.vx;
            sv2.vx = arg0->f28.h.lo + 0xC6F;
            sv2.vy = -0x578;
                if ((u8)(arg0->f26E % 3) == 0) {
                    sv1.vy = -0x2BC;
                }
                if ((u8)(arg0->f26E % 3) == 2) {
                    sv1.vy = -0x7D0;
                }
                sv2.vz += D_800c76b0.s18000.f1AB0.h.lo;
                if (sv2.vz >= -0x5013) {
                    sv2.vz = -0x5014;
                }
                if (sv2.vz < -0x6590) {
                    sv2.vz = -0x6590;
                }
                if (arg0->f04.b.b1 == 1) {
                    sv2.vz = D_800c76b0.s18000.f1CB4->f107E;
                }
                func_80037780(((func_80033604() & 1) << 0x10) | (((func_80033604() & 0xFF) * 8) + 0x1FA0), 0, &D_800e9028, &sv2);
                sv2.vx += 0x1F4;
                sv2.vz -= (func_80033604() & 0xFF) - 0x80;
                func_80037780(((func_80033604() & 1) << 0x10) | (((func_80033604() & 0xFF) * 4) + 0x1FA0), 0, &D_800e9028, &sv2);
                if (sv2.vz < -0x57E4) {
                    if (sv2.vz >= -0x5DBF) {
                        hit = 1;
                    }
                }
        }
        ang = func_80032d14(arg0->f28.h.lo, arg0->f30.h.lo, D_800c76b0.s18000.f1AA8.h.lo, D_800c76b0.s18000.f1AB0.h.lo);
        if (hit == 1) {
            sv2.vx = arg0->f142 + 0x1F4;
            sv2.vy = arg0->f146;
            sv2.vz = arg0->f14A;
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x1FA0, (s16)ang, &D_800e9028, &sv2);
            sv1.vx += 0x1F4;
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x1FA0) | 0x10000, (s16)ang, &D_800e9028, &sv2);
            if (arg0->f04.b.b1 != 1) {
                func_80077d18(8, arg0);
            }
        }
        if (arg0->f04.b.b1 == 9 || arg0->f04.b.b1 == 0x11) {
            ovl32_80163ddc(arg0);
        }
        if (arg0->f04.b.b1 == 0xA) {
            ovl32_80163974(arg0);
        }
        if (arg0->f04.b.b1 == 0xB) {
            ovl32_80163bbc(arg0);
        }
        if (arg0->f04.b.b1 == 0xE) {
            ovl32_80163e98(arg0);
        }
        if (ovl32_D_80166ff8[arg0->f04.b.b1 - 1] >= 0xB) {
            arg0->f2C1 = 7;
        }
        if (arg0->f2C2 & 2) {
            arg0->f04.w = arg0->f298;
            if (arg0->f04.b.b0 == 1) {
                ovl32_801623b0(arg0, arg1, arg2);
                return;
            }
        } else {
            arg0->f2BE += ovl32_D_80166ff8[arg0->f04.b.b1 - 1];
            if (!(arg0->f2C2 & 1)) {
                arg0->f2C2 |= 1;
                arg0->f2BD = 0xF;
            }
            if (arg0->f2BE < 0xF) {
                arg0->f04.w = arg0->f298;
                ovl32_801623b0(arg0, arg1, arg2);
                return;
            }
            arg0->f2BE = 0;
            arg0->f2BD = 0;
            arg0->f2C2 &= ~1;
        }
    }
    ovl32_8016464c(arg0, arg1, arg2);
}

void ovl32_8016464c(void *arg0, s32 arg1, s32 arg2) {
    extern f32 func_80077d18();

    (*(u16 *)((s8 *)(arg0) + (0x2C2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C2))) | 2);
    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08001F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        func_80077d18(0xC, arg0);

    case 1:
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xF) {
            func_80077d18(9, arg0);
        }
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x80) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(u16 *)((s8 *)(arg0) + (0x2C2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C2))) & 0xFFFD);
        }
        func_80032b5c(arg0, 0);
        return;
    }
}

void ovl32_80164734(void) {
    ovl32_80164750();
}
