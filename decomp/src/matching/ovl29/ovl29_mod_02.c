/* Merged Pure-C TU: ovl29/ovl29_mod_02 (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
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
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 f1AAA;
        u8 pad1AAC[6];
        s16 f1AB2;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[0x38];
    u8 f38[0x140];
} Part29;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[0x1CC];
    Part29 *f234;
} Work29;
typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x234 - 0x34];
    u8 *f234;
    u8 pad238[0x26E - 0x238];
    u8 f26E;
    u8 pad26F[0x2C5 - 0x26F];
    u8 f2C5;
    s8 f2C6;
    u8 pad2C7;
    u16 f2C8;
} Enemy;

extern GameState D_800c76b0;
extern s32 D_800e9028;
extern u8 ovl29_D_801698b4[];
extern s32 D_800e1130;

extern s32 func_80032d14(s16, s16, s16, s16);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern void ovl29_801625b0(void *, s32, s32);
extern s32 func_80032b5c();
extern s32 func_80033144();
extern s32 func_800334c8();
extern s32 func_80089d54();
extern s32 ovl29_801683f4();
void ovl29_8016724c(void *arg0);
void ovl29_801673b4(void *arg0);
void ovl29_801674ec(void *arg0);
void ovl29_8016767c(void *arg0);
void ovl29_8016780c(Work29 *arg0);
void ovl29_80168298(void *arg0, s32 arg1, s32 arg2);

void ovl29_80166ce0(u8 *arg0, s32 arg1, s32 arg2) {
    extern u32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, void *);
    extern void func_80077d18(s32, void *);

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    s32 ang;
    u8 *p;

    if (*(u8 *)(arg0 + 6) == 0) {
        p = *(u8 **)(arg0 + 0x234) + 0x178;
        ang = func_80032d14(*(s16 *)(arg0 + 0x2A), *(s16 *)(arg0 + 0x32), D_800c76b0.s18000.f1AAA, D_800c76b0.s18000.f1AB2);
        if (*(u16 *)(arg0 + 0x1AA) != 2) {
            sv1.vx = 0;
            sv1.vy = ang;
            sv1.vz = 0;
            func_80040e58(&sv1, &mat);

            sv1.vx = 0xC8;
            sv1.vy = -0xC8;
            sv2.vx = (*(u16 *)(arg0 + 0x1E0) * 4) + 0x12C;
            sv2.vy = 0;
            sv2.vz = 0;
            if ((*(u8 *)(arg0 + 0x26E) % 3) == 0) {
                sv1.vx = 0x96;
                sv1.vy = 0x2BC;
                sv2.vx = (*(u16 *)(arg0 + 0x1E0) * 2) + 0x96;
                sv2.vy = 0x2BC;
            }
            func_8004276c(&mat, &sv1, &sv1);
            sv1.vx += *(s16 *)(p + 0x4E);
            sv1.vy += *(s16 *)(p + 0x52);
            sv1.vz += *(s16 *)(p + 0x56);

            func_8004276c(&mat, &sv2, &sv2);
            sv2.vx += *(s16 *)(p + 0x4E);
            sv2.vy += *(s16 *)(p + 0x52);
            sv2.vz += *(s16 *)(p + 0x56);

            if (*(u8 *)(arg0 + 5) != 0x10 && *(u8 *)(arg0 + 5) != 0xC) {
                func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &D_800e9028, &sv1);
                sv1.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
                func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sv1);
                func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sv2);
                sv1.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
                func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, &D_800e9028, &sv2);
                if (*(u8 *)(arg0 + 5) != 1) {
                    func_80077d18(2, arg0);
                }
            }
        } else {
            p = *(u8 **)(arg0 + 0x234);
            sv1.vx = 0x40 - ((func_80033604() & 0xFF) >> 1);
            sv1.vy = 0;
            sv1.vz = 0x40 - ((func_80033604() & 0xFF) >> 1);
            p += 0x790;
            func_80037780((((func_80033604() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, p, &sv1);
            sv1.vy -= (u8)(func_80033604() & 0x3F) - 0x40;
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, p, &sv1);
            p = *(u8 **)(arg0 + 0x234);
            func_80037780(((func_80033604() & 0xFF) * 8) + 0x17D0, (s16)ang, p + 0x908, &sv1);
            func_80077d18(4, arg0);
        }
        *(s8 *)(arg0 + 0x2BC) = 1;
        *(s8 *)(arg0 + 0x2BD) = 0;
        if (*(u8 *)(arg0 + 5) == 5 || *(u8 *)(arg0 + 5) == 6) {
            *(s8 *)(arg0 + 0x2C5) = 1;
        }
        if (*(u8 *)(arg0 + 0x26E) < 3) {
            if (*(u8 *)(arg0 + 5) == 9) {
                ovl29_801674ec(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0x11) {
                ovl29_8016767c(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xA) {
                ovl29_8016724c(arg0);
            }
            if (*(u8 *)(arg0 + 5) == 0xB) {
                ovl29_801673b4(arg0);
            }
        }
        if (*(u8 *)(arg0 + 5) == 0xE) {
            ovl29_8016780c(arg0);
        }
        if (*(u8 *)(arg0 + 5) == 0x10 && *(u8 *)(arg0 + 0x2CA) == 0) {
            ovl29_8016724c(arg0);
            *(u8 *)(arg0 + 0x2CA) = 0x2D;
        }
        if (!(*(u16 *)(arg0 + 0x2B8) & 4) && *(s16 *)(arg0 + 0x1F2) < 200) {
            *(u8 *)(arg0 + 0x2B5) = 50;
            *(u16 *)(arg0 + 0x2B8) |= 4;
        }
        if (*(u16 *)(arg0 + 0x2B8) & 0x200) {
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            ovl29_80168298(arg0, arg1, arg2);
            return;
        }
        if (!(*(u16 *)(arg0 + 0x2B8) & 1)) {
            *(u8 *)(arg0 + 0x2B5) += ovl29_D_801698b4[*(u8 *)(arg0 + 5) - 1];
            if (!(*(u16 *)(arg0 + 0x2B8) & 2)) {
                *(u16 *)(arg0 + 0x2B8) |= 2;
                *(s8 *)(arg0 + 0x2B4) = 0xF;
            }
        }
        if ((*(u16 *)(arg0 + 0x2B8) & 0x80) || *(u8 *)(arg0 + 0x2B5) < 12) {
            *(s32 *)(arg0 + 4) = *(s32 *)(arg0 + 0x298);
            ovl29_801625b0(arg0, arg1, arg2);
            return;
        }
        *(u8 *)(arg0 + 0x2B5) = 0;
        *(s8 *)(arg0 + 0x2B4) = 0;
        *(u16 *)(arg0 + 0x2B8) &= 0xFFFD;
    }
    ovl29_80168298(arg0, arg1, arg2);
}

void ovl29_8016724c(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x3AF8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x1640, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x1350, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0xEE8, 0);
    temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s1 + 0x4A0, 0);
}

void ovl29_801673b4(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x1640, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x618, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0xEE8, 0);
}

void ovl29_801674ec(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1BB8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1640, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x618, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x328, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x830) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x38, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x448) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x1640, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x448) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0x618, 0);
}

void ovl29_8016767c(void *arg0) {
    extern s32 func_80033604();
    extern s32 func_80037780();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x3AF8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1B0, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x4A0, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x790, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0xEE8, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x328, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    func_80037780((((func_80033604() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0x38, 0);
}

void ovl29_8016780c(Work29 *arg0) {
    extern u32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, SVECTOR *);

    SVECTOR vec;

    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0xFE28 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x17D0) | 0x06000000, arg0->f66, &p[2].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x17D0) | 0x06000000, arg0->f66, &p[2].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x1BB8) | 0x06000000, arg0->f66, &p[0].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x1BB8) | 0x06000000, arg0->f66, &p[1].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[12].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[13].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[10].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[4].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        vec.vx = 0x80 - (func_80033604() & 0xFF);
        vec.vy = 0x80 - (func_80033604() & 0xFF);
        vec.vz = 0x80 - (func_80033604() & 0xFF);
        func_80037780((((func_80033604() & 0xFF) << 3) + 0x13E8) | 0x06000000, arg0->f66, &p[16].f38, &vec);
    }
    {
        Part29 *p = arg0->f234;
        func_80037780((((func_80033604() & 0xFF) << 2) + 0x1000) | 0x040F0000, arg0->f66, &p[1].f38, NULL);
    }
    {
        Part29 *p = arg0->f234;
        func_80037780((((func_80033604() & 0xFF) << 2) + 0x1000) | 0x040F0000, arg0->f66, &p[12].f38, NULL);
    }
    {
        Part29 *p = arg0->f234;
        func_80037780((((func_80033604() & 0xFF) << 2) + 0x1000) | 0x040F0000, arg0->f66, &p[4].f38, NULL);
    }
}

void ovl29_80167c0c(Enemy *arg0) {
    extern u32 func_80033604(void);
    extern void func_80037780(s32, s32, void *, void *);

    SVECTOR sv1;
    SVECTOR sv2;
    SVECTOR sv3;
    MATRIX mat;
    u16 ang;

    switch (arg0->f2C5) {
    case 0:
        break;
    case 1:
        arg0->f2C5 = 2;
        arg0->f2C6 = 0;
        arg0->f2C8 = func_80032d14(arg0->f2A, arg0->f32, D_800c76b0.s18000.f1AAA, D_800c76b0.s18000.f1AB2);
        /* fallthrough */
    case 2:
        sv1.vx = 0;
        ang = arg0->f2C8;
        sv1.vy = ang;
        sv1.vz = 0;
        func_80040e58(&sv1, &mat);

        sv1.vx = -(arg0->f2C6 * 100);
        sv1.vy = 200;
        func_8004276c(&mat, &sv1, &sv2);

        sv1.vx = -100;
        sv1.vy = -500;
        sv1.vz = 0;
        if ((arg0->f26E % 3) == 0) {
            sv1.vy = 500;
        }
        func_8004276c(&mat, &sv1, &sv3);

        {
            u8 *p = arg0->f234;
            sv1.vx = arg0->f2A + sv2.vx;
            sv1.vy = *(s16 *)(p + 0x342) + sv2.vy;
            sv1.vz = arg0->f32 + sv2.vz;
        }
        func_80037780(((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, (s16)ang, &D_800e9028, &sv1);

        arg0->f2C6++;
        sv1.vx = (arg0->f2A + sv2.vx + sv3.vx) - ((func_80033604() & 0xFF) - 0x80);
        sv1.vz = (arg0->f32 + sv2.vz + sv3.vz) - ((func_80033604() & 0xFF) - 0x80);
        func_80037780(((1 - (func_80033604() & 1)) << 16) | ((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)), (s16)ang, &D_800e9028, &sv1);

        if (arg0->f2C6 == 1) {
            func_80037780(0x217D0, (s16)(ang + 0x800), &D_800e9028, &sv1);
            func_80037780(0x20C18, (s16)(ang + 0x800), &D_800e9028, &sv1);
        }

        arg0->f2C6++;
        sv1.vx = arg0->f2A + sv2.vx + ((u16)sv3.vx << 1);
        sv1.vz = arg0->f32 + sv2.vz + ((u16)sv3.vz << 1);
        func_80037780(((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, (s16)ang, &D_800e9028, &sv1);

        arg0->f2C6++;
        sv1.vx = (arg0->f2A + sv2.vx + sv3.vx * 3) - ((func_80033604() & 0xFF) - 0x80);
        sv1.vz = (arg0->f32 + sv2.vz + sv3.vz * 3) - ((func_80033604() & 0xFF) - 0x80);
        func_80037780(((1 - (func_80033604() & 1)) << 16) | ((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)), (s16)ang, &D_800e9028, &sv1);

        arg0->f2C6++;
        sv1.vx = arg0->f2A + sv2.vx + ((u16)sv3.vx << 2);
        sv1.vz = arg0->f32 + sv2.vz + ((u16)sv3.vz << 2);
        func_80037780(((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, (s16)ang, &D_800e9028, &sv1);

        arg0->f2C6++;
        sv1.vx = (arg0->f2A + sv2.vx + sv3.vx * 5) - ((func_80033604() & 0xFF) - 0x80);
        sv1.vz = (arg0->f32 + sv2.vz + sv3.vz * 5) - ((func_80033604() & 0xFF) - 0x80);
        func_80037780(((1 - (func_80033604() & 1)) << 16) | ((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)), (s16)ang, &D_800e9028, &sv1);

        arg0->f2C6++;
        sv1.vx = arg0->f2A + sv2.vx + sv3.vx * 6;
        sv1.vz = arg0->f32 + sv2.vz + sv3.vz * 6;
        func_80037780(((0x65C - (arg0->f2C6 * 0x24)) - (func_80033604() & 0xFF)) | 0x10000, (s16)ang, &D_800e9028, &sv1);

        arg0->f2C6++;
        sv1.vx = (arg0->f2A + sv2.vx + sv3.vx * 7) - ((func_80033604() & 0xFF) - 0x80);
        sv1.vz = (arg0->f32 + sv2.vz + sv3.vz * 7) - ((func_80033604() & 0xFF) - 0x80);
        func_80037780(((1 - (func_80033604() & 1)) << 16) | ((0x65C - (arg0->f2C6 * 0x1E)) - (func_80033604() & 0xFF)), (s16)ang, &D_800e9028, &sv1);

        if (arg0->f2C6++ >= 17) {
            arg0->f2C5 = 0;
        }
        break;
    }
}

void ovl29_80168298(void *arg0, s32 arg1, s32 arg2) {
    extern s32 func_80077d18();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((4 - (func_80033144(arg0, &D_800e1130) & 0xFF)) << 0x18) + 0x300);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        func_80077d18(9, arg0);
        (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B8))) | 0x200);
        
    case 1:
        func_800334c8(arg0, arg1, arg2, 0);
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        }
        func_80032b5c(arg0, 0);
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xF) {
            if ((*(u8 *)((s8 *)(arg0) + (5))) == 0xE) {
                ovl29_8016780c(arg0);
            }
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B8))) & 0xFDFF);
        }
        return;
    }
}

void ovl29_801683d0(void) {

}

void ovl29_801683d8(void) {
    u8 pad[40];
    (void)pad;
    ovl29_801683f4();
}
