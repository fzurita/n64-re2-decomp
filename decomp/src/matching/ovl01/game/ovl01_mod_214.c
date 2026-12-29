/* Merged Pure-C TU: ovl01/game/ovl01_mod_221 (21 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
} S837d0A;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} S8_8383c;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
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
} VECTOR;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    u8 pad0[0x2A];
    u16 f2a;
    u8 pad1[0x32 - 0x2C];
    u16 f32;
    u8 pad2[0x66 - 0x34];
    s16 f66;
    u8 pad3[0x12C - 0x68];
    u16 f12c;
    u8 pad4[0x1F8 - 0x12E];
    s16 f1f8;
    u8 pad5[2];
    s16 f1fc;
} S83a4c;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[0x10];
} CamEntry;
typedef struct {
    u8 pad0[0x18294];
    CamEntry *f18294;
    u8 pad18298[0x1810];
    s32 f19AA8;
    u8 pad19AAC[0x176];
    u8 f19C22;
    u8 pad19C23[0x79D9];
    s16 f215FC;
} GlobalC76B0;
typedef struct {
    u16 f0;
    u16 f2;
    u8 f4[0xC];
    u8 f10[0x10];
} Cam83c14;
typedef struct {
    u8 pad0[0x24];
    Cam83c14 *f24;
} Sub83c14;
typedef struct {
    u8 pad0[0x1827C];
    Sub83c14 *f1827C;
    u8 pad1[0x14];
    s32 f18294;
    u8 pad2[0x9364];
    s16 f215FC;
} S_800c76b0;
typedef struct {
    u8 pad[0x28];
    void *f28;
} S83cecSub;
typedef struct {
    u8 pad[0x1827C];
    S83cecSub *f1827c;
} S83cec;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    u8 pad0[4];
    s16 x0, z0;
    s16 x1, z1;
    s16 x2, z2;
    s16 x3, z3;
} Quad16;

extern void func_80082200(void *, s32, s32);
extern void func_8004276c(void *, s32, s32);
extern s16 func_80040a58(s32, s32);
extern s32 func_80040c04(s32);
extern void func_800416bc(MATRIX *, MATRIX *);
extern void func_80041a28(MATRIX *, MATRIX *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);
extern void func_80026980(s32);
extern void func_80027148(s32);
extern void func_800428e0(s32);
extern void func_80062cfc(s32);
extern void func_80075878(void *, void *);
extern void func_800828ac(void *, void *);
extern s32 func_80083f88(void);
void func_80083c14(s32 arg0);
void *func_80083cec(s32 arg0);
s32 func_80083d2c(Vec32 *arg0, Quad16 *arg1);

void func_80083748(void) {

}

void func_80083750(void) {

}

void func_80083758(s32 arg0, u32 arg1) {
    s32 *temp_a2;

    temp_a2 = ((arg1 >> 5) * 4) + arg0;
    *temp_a2 |= 0x80000000U >> (arg1 & 0x1F);
}

void func_80083780(s32 arg0, u32 arg1) {
    s32 *temp_a2;

    temp_a2 = ((arg1 >> 5) * 4) + arg0;
    *temp_a2 &= ~(0x80000000U >> (arg1 & 0x1F));
}

s32 func_800837ac(s32 arg0, u32 arg1) {
    return (*(s32 *)((((arg1 >> 5) * 4) + arg0))) & (0x80000000U >> (arg1 & 0x1F));
}

void func_800837d0(s16 arg0, s32 arg1, s32 arg2) {
    extern void func_80040e58(void *, void *);

    S837d0A sp10;
    u8 sp18[32];

    func_80082200(&sp10, 0, 8);
    sp10.f2 = arg0;
    func_80040e58(&sp10, sp18);
    func_8004276c(sp18, arg1, arg2);
}

void func_8008383c(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void func_80040cf4(s32, void *);
    extern void func_80040e58(void *, void *);

    S8_8383c sp10;
    s32 sp18[8];

    func_80082200(&sp10, 0, sizeof(sp10));
    sp10.f2 = arg0;
    func_80040e58(&sp10, sp18);
    func_80040cf4(arg1, sp18);
    func_8004276c(sp18, arg2, arg3);
}

void func_800838c0(VECTOR *arg0, SVECTOR *arg1, MATRIX *arg2, SVECTOR *arg3) {
    extern void func_80040cf4(MATRIX *, MATRIX *);
    extern void func_80040e58(SVECTOR *, MATRIX *);

    MATRIX m1;
    MATRIX m2;
    SVECTOR sv;
    VECTOR v;
    s16 a, b, c;
    s32 d;

    m1.t[0] = arg0->vx;
    m1.t[1] = arg0->vy;
    m1.t[2] = arg0->vz;
    func_80040e58(arg3, &m1);
    func_80040cf4(&m1, arg2);
    func_80041a28(arg2, arg2);
    a = arg2->m[0][2];
    b = arg2->m[1][2];
    c = arg2->m[2][2];
    d = a * a;
    d += b * b;
    d += c * c;
    d = (a << 12) / (d / 4096);
    arg1->vx = func_80040a58(-b, c);
    arg1->vy = func_80040a58(d, func_80040c04(4096 - (d * d) / 4096));
    arg1->vz = 0;
    m1.t[0] = 0;
    m1.t[1] = 0;
    m1.t[2] = 0;
    func_80040e58(arg1, &m1);
    func_800416bc(&m1, &m2);
    sv.vx = arg2->m[0][0];
    sv.vy = arg2->m[1][0];
    sv.vz = arg2->m[2][0];
    func_80042824(&m2, &sv, &v);
    arg1->vz = func_80040a58(v.vy, v.vx);
}

void func_80083a4c(S83a4c *arg0) {
    Vec3s v;

    v.x = (s32)(arg0->f12c * 0xB3) >> 7;
    v.z = 0;
    func_800837d0(arg0->f66, &v, &v);
    arg0->f1f8 = arg0->f2a + v.x;
    arg0->f1fc = arg0->f32 + v.z;
}

void func_80083ac4(void) {

}

void func_80083acc(void) {

}

void func_80083ad4(void) {

}

void func_80083adc(void) {

}

void func_80083ae4(void) {

}

void func_80083aec(void) {

}

void func_80083af4(void) {

}

s32 func_80083afc(s32 arg0) {
    extern GlobalC76B0 D_800c76b0;

    GlobalC76B0 *g = &D_800c76b0;
    CamEntry *p = g->f18294 + 1;

    while (p->f2 == g->f215FC) {
        if (p->f0 != 0) {
            if (p->f1 == 0xFF || p->f1 == g->f19C22) {
                if (func_80083d2c(&g->f19AA8, p) != 0) {
                    func_80083c14(p->f3);
                    return 1;
                }
            }
        }
        p++;
    }
    if (arg0 != 0) {
        func_80083c14(g->f215FC);
        return 1;
    }
    return 0;
}

void func_80083c14(s32 arg0) {
    extern S_800c76b0 D_800c76b0;

    S_800c76b0 *g = &D_800c76b0;

    func_80027148(arg0);
    g->f18294 = func_80083cec(arg0);
    if (g->f1827C != (void *)0) {
        func_800828ac(g->f1827C->f24[g->f215FC].f4, g->f1827C->f24[g->f215FC].f10);
        func_80075878(g->f1827C->f24[g->f215FC].f4, g->f1827C->f24[g->f215FC].f10);
        func_800428e0(g->f1827C->f24[g->f215FC].f2 >> 7);
    }
    func_80026980(func_80083f88());
    func_80062cfc(0);
}

void *func_80083cec(s32 arg0) {
    extern S83cec D_800c76b0;

    u8 *var_v1;

    var_v1 = (u8 *)D_800c76b0.f1827c->f28;
    while (var_v1[2] != arg0) {
        var_v1 += 0x14;
    }
    return var_v1;
}

s32 func_80083d2c(Vec32 *arg0, Quad16 *arg1) {
    s32 x0, dz, e1x, dx, e1z, e3x, e3z, z0, e2z, e2x;

    x0 = arg1->x0;
    z0 = arg1->z0;
    dz = arg0->z - z0;
    e1x = arg1->x1 - x0;
    dx = arg0->x - x0;
    e1z = arg1->z1 - z0;
    e3x = arg1->x3 - x0;
    e3z = arg1->z3 - z0;
    if (e1x * dz > e1z * dx || e3x * dz < e3z * dx) {
        return 0;
    }
    e2z = arg1->z2 - z0;
    e2x = arg1->x2 - x0;
    dz -= e2z;
    e1x -= e2x;
    dx -= e2x;
    e1z -= e2z;
    e3x -= e2x;
    e3z -= e2z;
    if (e1x * dz < e1z * dx || e3x * dz > e3z * dx) {
        return 0;
    }
    return 1;
}

s32 func_80083e14(void *arg0, void *arg1) {
    if (((u16) (*(u16 *)((s8 *)(arg1) + (4))) < (u32) ((*(s32 *)(arg0)) - (*(s16 *)(arg1)))) || ((u16) (*(u16 *)((s8 *)(arg1) + (6))) < (u32) ((*(s32 *)((s8 *)(arg0) + (8))) - (*(s16 *)((s8 *)(arg1) + (2)))))) {
        return 0;
    }
    return 1;
}
