/* Merged Pure-C TU: ovl01/game/ovl01_mod_113 (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR_u7;
typedef struct {
    s16 m[3][3];
} MATRIX3;

extern f32 D_800f5e30[];

extern void func_8004226c(s32, s32, void *);
extern void func_800424bc(void *, s32);
extern s32 func_800408c0(s32);
extern s32 func_80040968(s32);

void func_80040c6c(void *arg0, void *arg1, void *arg2) {
    (*(s32 *)(arg2)) = (s32) (((*(s32 *)((s8 *)(arg0) + (4))) * (*(s32 *)((s8 *)(arg1) + (8)))) - ((*(s32 *)((s8 *)(arg0) + (8))) * (*(s32 *)((s8 *)(arg1) + (4)))));
    (*(s32 *)((s8 *)(arg2) + (4))) = (s32) (((*(s32 *)((s8 *)(arg0) + (8))) * (*(s32 *)(arg1))) - ((*(s32 *)(arg0)) * (*(s32 *)((s8 *)(arg1) + (8)))));
    (*(s32 *)((s8 *)(arg2) + (8))) = (s32) (((*(s32 *)(arg0)) * (*(s32 *)((s8 *)(arg1) + (4)))) - ((*(s32 *)((s8 *)(arg0) + (4))) * (*(s32 *)(arg1))));
}

s32 func_80040cf4(s32 arg0, s32 arg1) {
    u8 sp10[32];

    func_8004226c(arg0, arg1, sp10);
    func_800424bc(sp10, arg1);
    return arg1;
}

void func_80040d2c(void *arg0, void *arg1) {
    (*(s16 *)(arg0)) = (s16) ((s32) ((*(s16 *)(arg0)) * (*(s32 *)(arg1))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (6))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (6))) * (*(s32 *)(arg1))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (0xC))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (0xC))) * (*(s32 *)(arg1))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (2))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (2))) * (*(s32 *)((s8 *)(arg1) + (4)))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (8))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (8))) * (*(s32 *)((s8 *)(arg1) + (4)))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (0xE))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (0xE))) * (*(s32 *)((s8 *)(arg1) + (4)))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (4))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (4))) * (*(s32 *)((s8 *)(arg1) + (8)))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (0xA))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (0xA))) * (*(s32 *)((s8 *)(arg1) + (8)))) >> 0xC);
    (*(s16 *)((s8 *)(arg0) + (0x10))) = (s16) ((s32) ((*(s16 *)((s8 *)(arg0) + (0x10))) * (*(s32 *)((s8 *)(arg1) + (8)))) >> 0xC);
}

s32 func_80040e08(s32 arg0) {
    return arg0 + 0x14;
}

f32 func_80040e10(s32 arg0) {
    return D_800f5e30[arg0 & 0xFFF];
}

f32 func_80040e30(u16 arg0) {
    return D_800f5e30[(arg0 + 0x400) & 0xFFF];
}

void func_80040e58(SVECTOR *arg0, MATRIX *arg1) {
    s32 cx = func_800408c0(arg0->vx);
    s32 sx = func_80040968(arg0->vx);
    s32 cy = func_800408c0(arg0->vy);
    s32 sy = func_80040968(arg0->vy);
    s32 cz = func_800408c0(arg0->vz);
    s32 sz = func_80040968(arg0->vz);
    s32 m00, m01, m10, m11, m12, m20, m22;
    s32 sycz;
    s32 sxsy;

    m00 = (cy * cz) >> 12;
    m01 = -((cy * sz) >> 12);
    sycz = (sy * cz) >> 12;
    m10 = (cx * sz + sx * sycz) >> 12;
    sxsy = (sx * sy) >> 12;
    m11 = (cx * cz - sxsy * sz) >> 12;
    m12 = -(sx * cy) >> 12;
    m20 = (sx * sz - cx * sycz) >> 12;
    m22 = (cx * cy) >> 12;

    arg1->m[0][2] = sy;
    arg1->m[0][0] = m00;
    arg1->m[0][1] = m01;
    arg1->m[1][2] = m12;
    arg1->m[2][2] = m22;
    arg1->m[1][0] = m10;
    arg1->m[1][1] = m11;
    arg1->m[2][0] = m20;
    arg1->m[2][1] = (sx * cz + cx * ((sy * sz) >> 12)) >> 12;
}

void func_80041018(SVECTOR_u7 *r, MATRIX3 *m) {
    s32 sx = func_800408c0(r->vx);
    s32 cx = func_80040968(r->vx);
    s32 sy = func_800408c0(r->vy);
    s32 cy = func_80040968(r->vy);
    s32 sz = func_800408c0(r->vz);
    s32 cz = func_80040968(r->vz);
    s32 t = (cx * cy) >> 12;

    m->m[0][0] = (sy * sz + t * cz) >> 12;
    m->m[0][1] = (t * sz - sy * cz) >> 12;
    m->m[0][2] = (cy * sx) >> 12;
    m->m[1][0] = (sx * cz) >> 12;
    m->m[1][1] = (sx * sz) >> 12;
    m->m[1][2] = -cx;
    m->m[2][0] = (cx * ((sy * cz) >> 12) - cy * sz) >> 12;
    m->m[2][1] = (cy * cz + cx * ((sy * sz) >> 12)) >> 12;
    m->m[2][2] = (sx * sy) >> 12;
}

void func_800411b8(void *arg0, void *arg1) {
    s32 t;
    (*(s32 *)(arg1)) = (s32) ((((*(s16 *)(arg0)) * 0x10) & 0xFFFF0000) | (((s32) ((*(u16 *)((s8 *)(arg0) + (6))) << 0x10) >> 0x1C) & 0xFFFF));
    (*(s32 *)((s8 *)(arg1) + (0x20))) = (s32) ((((*(s16 *)(arg0)) << 0x14) & 0xFFFF0000) | (((s16) (*(u16 *)((s8 *)(arg0) + (6))) * 0x10) & 0xFFFF));
    (*(s32 *)((s8 *)(arg1) + (4))) = (s32) (((*(s16 *)((s8 *)(arg0) + (0xC))) * 0x10) & 0xFFFF0000);
    (*(s32 *)((s8 *)(arg1) + (0x24))) = (s32) (((*(s16 *)((s8 *)(arg0) + (0xC))) << 0x14) & 0xFFFF0000);
    (*(s32 *)((s8 *)(arg1) + (8))) = (s32) ((((*(s16 *)((s8 *)(arg0) + (2))) * 0x10) & 0xFFFF0000) | (((s32) ((*(u16 *)((s8 *)(arg0) + (8))) << 0x10) >> 0x1C) & 0xFFFF));
    (*(s32 *)((s8 *)(arg1) + (0x28))) = (s32) ((((*(s16 *)((s8 *)(arg0) + (2))) << 0x14) & 0xFFFF0000) | (((s16) (*(u16 *)((s8 *)(arg0) + (8))) * 0x10) & 0xFFFF));
    (*(s32 *)((s8 *)(arg1) + (0xC))) = (s32) (((*(s16 *)((s8 *)(arg0) + (0xE))) * 0x10) & 0xFFFF0000);
    (*(s32 *)((s8 *)(arg1) + (0x2C))) = (s32) (((*(s16 *)((s8 *)(arg0) + (0xE))) << 0x14) & 0xFFFF0000);
    (*(s32 *)((s8 *)(arg1) + (0x10))) = (s32) ((((*(s16 *)((s8 *)(arg0) + (4))) * 0x10) & 0xFFFF0000) | (((s32) ((*(u16 *)((s8 *)(arg0) + (0xA))) << 0x10) >> 0x1C) & 0xFFFF));
    (*(s32 *)((s8 *)(arg1) + (0x30))) = (s32) ((((*(s16 *)((s8 *)(arg0) + (4))) << 0x14) & 0xFFFF0000) | (((s16) (*(u16 *)((s8 *)(arg0) + (0xA))) * 0x10) & 0xFFFF));
    (*(s32 *)((s8 *)(arg1) + (0x14))) = (s32) (((*(s16 *)((s8 *)(arg0) + (0x10))) * 0x10) & 0xFFFF0000);
    (*(s32 *)((s8 *)(arg1) + (0x34))) = (s32) (((*(s16 *)((s8 *)(arg0) + (0x10))) << 0x14) & 0xFFFF0000);
    (*(s32 *)((s8 *)(arg1) + (0x18))) = (s32) ((((*(s32 *)((s8 *)(arg0) + (0x14))) << 0x10) & 0xFFFF0000) | (*(u16 *)((s8 *)(arg0) + (0x1A))));
    (*(s32 *)((s8 *)(arg1) + (0x38))) = 0;
    t = (*(s32 *)((s8 *)(arg0) + (0x1C)));
    (*(s32 *)((s8 *)(arg1) + (0x3C))) = 0;
    (*(s32 *)((s8 *)(arg1) + (0x1C))) = (s32) (((t << 0x10) & 0xFFFF0000) + 1);
}

void func_80041320(s32 arg0, s16 *m) {
    s32 c = func_800408c0(arg0);
    s32 s = func_80040968(arg0);
    s32 a;

    a = m[3];
    m[3] = (a * c - m[6] * s) >> 12;
    m[6] = (a * s + m[6] * c) >> 12;

    a = m[4];
    m[4] = (a * c - m[7] * s) >> 12;
    m[7] = (a * s + m[7] * c) >> 12;

    a = m[5];
    m[5] = (a * c - m[8] * s) >> 12;
    m[8] = (a * s + m[8] * c) >> 12;
}

void func_80041454(s32 arg0, MATRIX *arg1) {
    s32 c = func_800408c0(arg0);
    s32 s = func_80040968(arg0);
    s32 t;

    t = arg1->m[0][0];
    arg1->m[0][0] = (t * c + arg1->m[2][0] * s) >> 12;
    arg1->m[2][0] = (arg1->m[2][0] * c - t * s) >> 12;

    t = arg1->m[0][1];
    arg1->m[0][1] = (t * c + arg1->m[2][1] * s) >> 12;
    arg1->m[2][1] = (arg1->m[2][1] * c - t * s) >> 12;

    t = arg1->m[0][2];
    arg1->m[0][2] = (t * c + arg1->m[2][2] * s) >> 12;
    arg1->m[2][2] = (arg1->m[2][2] * c - t * s) >> 12;
}

void func_80041588(s32 arg0, MATRIX *arg1) {
    s32 c, s, a;
    c = func_800408c0(arg0);
    s = func_80040968(arg0);
    a = arg1->m[0][0];
    arg1->m[0][0] = (a * c - arg1->m[1][0] * s) >> 12;
    arg1->m[1][0] = (a * s + arg1->m[1][0] * c) >> 12;
    a = arg1->m[0][1];
    arg1->m[0][1] = (a * c - arg1->m[1][1] * s) >> 12;
    arg1->m[1][1] = (a * s + arg1->m[1][1] * c) >> 12;
    a = arg1->m[0][2];
    arg1->m[0][2] = (a * c - arg1->m[1][2] * s) >> 12;
    arg1->m[1][2] = (a * s + arg1->m[1][2] * c) >> 12;
}

void func_800416bc(void *arg0, void *arg1) {
    (*(u16 *)(arg1)) = (u16) (*(u16 *)(arg0));
    (*(u16 *)((s8 *)(arg1) + (2))) = (u16) (*(u16 *)((s8 *)(arg0) + (6)));
    (*(u16 *)((s8 *)(arg1) + (4))) = (u16) (*(u16 *)((s8 *)(arg0) + (0xC)));
    (*(u16 *)((s8 *)(arg1) + (6))) = (u16) (*(u16 *)((s8 *)(arg0) + (2)));
    (*(u16 *)((s8 *)(arg1) + (8))) = (u16) (*(u16 *)((s8 *)(arg0) + (8)));
    (*(u16 *)((s8 *)(arg1) + (0xA))) = (u16) (*(u16 *)((s8 *)(arg0) + (0xE)));
    (*(u16 *)((s8 *)(arg1) + (0xC))) = (u16) (*(u16 *)((s8 *)(arg0) + (4)));
    (*(u16 *)((s8 *)(arg1) + (0xE))) = (u16) (*(u16 *)((s8 *)(arg0) + (0xA)));
    (*(u16 *)((s8 *)(arg1) + (0x10))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x10)));
}
