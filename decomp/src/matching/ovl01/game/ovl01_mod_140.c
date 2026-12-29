/* Merged Pure-C TU: ovl01/game/ovl01_mod_140 (8 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
} S49fa0Ent;
typedef struct {
    u32 f00;
    s32 f04;
    S49fa0Ent arr[1];
} S49fa0Hdr;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 b[8];
} Unaligned8;
typedef struct {
    u32 f0;
    u32 pad4;
    MATRIX f8;
    Unaligned8 f28;
    u8 pad30[8];
    MATRIX f38;
    Unaligned8 f58;
    u8 pad60[4];
    u32 f64;
    u8 pad68[0xA9];
    u8 f111;
    u8 f112;
    u8 pad113;
    Unaligned8 f114;
    u16 f11C;
    u16 f11E;
    u8 pad120[4];
    Unaligned8 f124;
    u32 f12C;
    u32 f130;
    u32 f134;
    u32 f138;
    u32 f13C;
    u32 f140;
    u8 pad144[0x34];
} Part4a0a8;
typedef struct {
    u8 pad0[0x1A3];
    u8 f1A3;
    u8 pad1A4[0x90];
    Part4a0a8 *f234;
    u8 pad238[8];
    Part4a0a8 *f240;
} Obj4a0a8;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Mat32;
typedef struct {
    u8 pad0[0x19A42];
    s16 f19A42;
    s16 f19A44;
    s16 f19A46;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;

extern void func_800416bc(MATRIX *, MATRIX *);
extern void func_800421b4(MATRIX *, VECTOR *, VECTOR *);
extern void func_8004226c(MATRIX *, MATRIX *, MATRIX *);

s32 func_80049f90(s32 arg0, s32 arg1) {
    return arg1;
}

s32 func_80049f98(s32 arg0, s32 arg1) {
    return arg1;
}

void func_80049fa0(S49fa0Hdr *arg0) {
    s32 cnt = arg0->f04;
    S49fa0Ent *p = arg0->arr;
    u32 base = (u32)p;

    do {
        p->f00 += base;
        p->f08 += base;
        p->f10 += base;
        p->f18 += base;
        p++;
        cnt--;
    } while (cnt != 0);
}

void func_80049ff8(MATRIX *arg0, MATRIX *arg1, MATRIX *arg2) {
    MATRIX mat;
    VECTOR v;

    func_800416bc(arg0, &mat);
    func_8004226c(&mat, arg1, arg2);
    v.vx = arg1->t[0] - arg0->t[0];
    v.vy = arg1->t[1] - arg0->t[1];
    v.vz = arg1->t[2] - arg0->t[2];
    func_800421b4(&mat, &v, &v);
    arg2->t[0] = v.vx;
    arg2->t[1] = v.vy;
    arg2->t[2] = v.vz;
}

void func_8004a0a0(void) {

}

void func_8004a0a8(Obj4a0a8 *arg0) {
    Part4a0a8 *src = arg0->f234;
    Part4a0a8 *dst = arg0->f240;
    s32 cnt = arg0->f1A3;

    do {
        dst->f0 = src->f0;
        dst->f8 = src->f8;
        dst->f38 = src->f38;
        dst->f64 = src->f64;
        dst->f12C = src->f12C;
        dst->f11C = src->f11C;
        dst->f111 = src->f111;
        dst->f112 = src->f112;
        dst->f11E = src->f11E;
        dst->f124 = src->f124;
        dst->f114 = src->f114;
        dst->f58 = src->f58;
        dst->f28 = src->f28;
        dst->f130 = src->f130;
        dst->f134 = src->f134;
        dst->f138 = src->f138;
        dst->f13C = src->f13C;
        dst->f140 = src->f140;
        src++;
        dst++;
        cnt--;
    } while (cnt != 0);
}

void func_8004a23c(Mat32 *arg0, Mat32 *arg1, u8 arg2, s16 arg3) {
    *arg1 = *arg0;
    if (arg2 == 1) {
        arg1->f4 = arg0->f4 + (arg3 - arg0->f4) * 2;
        arg1->f10 = arg0->f10 + (arg3 - arg0->f10) * 2;
    } else if (arg2 == 0) {
        arg1->fC = arg0->fC + (arg3 - arg0->fC) * 2;
        arg1->f18 = arg0->f18 + (arg3 - arg0->f18) * 2;
    } else {
        arg1->f8 = arg0->f8 + (arg3 - arg0->f8) * 2;
        arg1->f14 = arg0->f14 + (arg3 - arg0->f14) * 2;
    }
}

s32 func_8004a328(s32 arg0, s32 arg1, s32 arg2) {
    S_800c76b0 *g = &D_800c76b0;
    s32 off = (arg1 * 8) & 0x3F8;
    s32 a = *(s32 *)(arg2 - off + 8) - g->f19A42;
    s32 b = *(s32 *)(arg0 - off + 0xC) - g->f19A42;

    if ((a ^ b) < 0) {
        return 0;
    }
    {
        s32 v0 = *(s32 *)(off + arg2);
        s32 v1 = *(s32 *)(off + arg0 + 4);
        return (u32)((((v0 - v1) * b) / (a + b) + v1) - g->f19A46) < (u32)(g->f19A44 - g->f19A46);
    }
}
