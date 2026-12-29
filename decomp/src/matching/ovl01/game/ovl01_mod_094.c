/* Merged Pure-C TU: ovl01/game/ovl01_mod_096 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad1[0x32];
    u16 f66;
    u8 pad2[0x178];
    s32 f1e0[3];
} Arg32b5c;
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
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x32];
    u16 ry;
    u16 rz;
    u8 pad6A[0x176];
    SVECTOR f1E0;
} S_arg0;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    s32 m[8];
} Mat32;
typedef struct {
    u8 pad0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x32];
    u16 f66;
    u16 f68;
    u8 pad6A[6];
    s32 f70;
    u8 pad74[0x16C];
    u8 f1E0[0x10];
} Obj_32c6c;
typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x32];
    u16 f66;
} Obj32;
typedef struct {
    u8 pad[0x66];
    u16 f66;
} Arg;

extern void func_800424ec(s32, Mat32 *, Mat32 *);
extern s32 func_80040a14(s32);

s32 func_80032b10(void *arg0, void *arg1) {
    if (((u32) (*(s16 *)((s8 *)(arg1) + (4))) < (u32) ((*(s32 *)(arg0)) - (*(s16 *)(arg1)))) || ((u32) (*(s16 *)((s8 *)(arg1) + (6))) < (u32) ((*(s32 *)((s8 *)(arg0) + (8))) - (*(s16 *)((s8 *)(arg1) + (2)))))) {
        return 0;
    }
    return 1;
}

void func_80032b5c(Arg32b5c *arg0, s32 arg1) {
    extern void func_80040e58(s16 *, s32 *);
    extern void func_8004276c(s32 *, s32 *, s16 *);

    s16 sp10[4];
    s32 sp18[8];

    sp10[0] = 0;
    sp10[1] = arg0->f66 + arg1;
    sp10[2] = 0;
    func_80040e58(sp10, sp18);
    func_8004276c(sp18, arg0->f1e0, sp10);
    arg0->x += sp10[0];
    arg0->z += sp10[2];
}

void func_80032bd8(S_arg0 *arg0, s32 arg1, s32 arg2) {
    extern void func_80040e58(SVECTOR *, MATRIX *);
    extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);

    SVECTOR rot;
    MATRIX mat;

    rot.vx = 0;
    rot.vy = arg0->ry + arg1;
    rot.vz = arg0->rz + arg2;
    func_80040e58(&rot, &mat);
    func_8004276c(&mat, &arg0->f1E0, &rot);
    arg0->x += rot.vx;
    arg0->y += rot.vy;
    arg0->z += rot.vz;
}

void func_80032c6c(Obj_32c6c *arg0, s32 arg1, s32 arg2) {
    extern void func_80040e58(SVec *, Mat32 *);
    extern void func_8004276c(Mat32 *, void *, SVec *);

    SVec v;
    Mat32 m1;
    Mat32 m2;
    v.x = 0;
    v.y = arg0->f66 + arg1;
    v.z = arg0->f68 + arg2;
    func_80040e58(&v, &m1);
    func_800424ec(arg0->f70, &m1, &m2);
    func_8004276c(&m2, arg0->f1E0, &v);
    arg0->x += v.x;
    arg0->y += v.y;
    arg0->z += v.z;
}

s32 func_80032d14(s16 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s32 temp_v1;
    s32 temp_a0;
    s32 temp_s0;
    s32 var_v0;

    var_v0 = 0x400;
    temp_s0 = arg2 - arg0;
    temp_a0 = arg3 - arg1;
    if (temp_a0 > 0) {
        var_v0 = 0xC00;
    }
    if (temp_s0 != 0) {
        temp_v1 = (s16)func_80040a14((s32)(temp_a0 << 0xC) / temp_s0);
        var_v0 = ((temp_s0 < 0 ? 0x800 : 0x1000) - temp_v1) & 0xFFF;
    }
    return var_v0;
}

void func_80032dbc(Obj32 *arg0, s16 arg1, s16 arg2, s32 arg3) {
    u16 step;
    s32 tgt;
    u16 cur;
    s32 diff;

    step = arg3;
    tgt = func_80032d14(arg0->f2A, arg0->f32, arg1, arg2);
    arg3 <<= 16;
    arg3 >>= 16;
    if (arg3 & 0x8000) {
        step = -arg3;
        tgt = (tgt + 0x800) & 0xFFF;
    }
    cur = arg0->f66;
    diff = (u16)(step + (u16)(tgt - cur)) & 0xFFF;
    if (diff < ((s32)((s16)step) * 2)) {
        arg0->f66 = tgt;
    } else {
        u16 nv = cur - step;
        arg0->f66 = nv;
        if ((u32)diff < 0x801U) {
            arg0->f66 = (u16)(nv + (u16)(step << 1));
        }
    }
}

s32 func_80032e74(void *arg0, s16 arg1, s16 arg2, s32 arg3) {
    s32 temp_v1;
    s32 a3;

    temp_v1 = (arg3 + (func_80032d14((s32) (*(s16 *)((s8 *)(arg0) + (0x2A))), (s32) (*(s16 *)((s8 *)(arg0) + (0x32))), (s32) arg1, (s32) arg2) - (*(u16 *)((s8 *)(arg0) + (0x66))))) & 0xFFF;
    a3 = (s16) arg3;
    if (temp_v1 < (a3 * 2)) {
        return 0;
    }
    if ((u32) temp_v1 < 0x801U) {
        return a3;
    }
    return -a3;
}

void func_80032ef4(Arg *arg0, s32 arg1, s32 arg2) {
    s32 spd = (s32)((u32)arg2 | (((u32)arg2 << 1) & 1U));
    s32 target = (s32)((u32)arg1 | (((u32)arg1 << 1) & 1U));
    u16 cur;
    s32 diff;

    arg2 <<= 16;
    arg2 >>= 16;
    if (arg2 & 0x8000) {
        spd = -arg2;
        target = (arg1 + 0x800) & 0xFFF;
    }
    cur = arg0->f66;
    diff = (spd + (target - cur)) & 0xFFF;
    if (diff < ((s16)spd * 2)) {
        arg0->f66 = target;
        return;
    }
    arg0->f66 = cur - spd;
    if ((u32)diff < 0x801U) {
        arg0->f66 = (cur - spd) + (spd * 2);
    }
}

s32 func_80032f64(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a1;

    temp_a1 = (arg2 + (arg1 - (*(u16 *)((s8 *)(arg0) + (0x66))))) & 0xFFF;
    if (temp_a1 < ((s16) arg2 * 2)) {
        return 0;
    }
    if ((u32) temp_a1 < 0x801U) {
        return (s16) arg2;
    }
    return (s32) -(s16) arg2;
}
