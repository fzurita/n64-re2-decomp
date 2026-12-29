/* Merged Pure-C TU: ovl01/game/ovl01_mod_148 (28 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 pad0C[8];
    s16 f14;
    u16 r;
    u16 f18;
    u16 h;
    u8 pad1C[4];
} Col4D3A0;
typedef struct {
    s32 flags;
    u8 pad04[8];
    u8 f0C;
    u8 f0D;
    u8 pad0E[0x1A];
    s32 x;
    s32 y;
    s32 z;
    s16 old_x;
    s16 old_y;
    s16 old_z;
    u8 pad3A[0xE6];
    Col4D3A0 col[11];
    u8 pad280[4];
    s32 count;
} Obj4D3A0;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[0xA];
    u16 f16;
    u8 pad18[2];
    u16 f1A;
    u8 pad1C[4];
} Box4d79c;
typedef struct {
    u32 flags;
    u8 pad4[0x11C];
    Box4d79c boxes[11];
    u8 pad280[4];
    s32 count;
} Ent4d79c;
typedef struct {
    u8 pad0[0x1828C];
    Ent4d79c **end;
    u8 pad18290[0x1AA8];
    Ent4d79c *list[1];
} S_c76b0;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[8];
    s16 f14;
    u16 f16;
    u16 pad18;
    u16 f1A;
    s16 f1C;
    s16 f1E;
} Sub_120;
typedef struct {
    u32 f0;
    u8 pad4[0x11C];
    Sub_120 f120;
} Obj_4d918;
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
    s32 pad;
} VECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u8 padC[4];
    s16 f10;
    s16 f12;
    s16 f14;
    u8 pad16[6];
    s16 f1C;
    s16 f1E;
} Elem_20;
typedef struct {
    u32 f0;
    u8 pad4[0x62];
    s16 f66;
    u8 pad68[8];
    s32 f70;
    u8 pad74[0xAC];
    Elem_20 arr[11];
    u8 pad280[4];
    s32 f284;
} Arg_4da40;
typedef struct {
    u32 f00;
    u8 pad0[0xD - 4];
    u8 f0d;
    u8 pad1[0x28 - 0xE];
    u8 f28;
} S4db5cObj;
typedef struct {
    u8 pad0[0x1828C];
    S4db5cObj **f1828c;
} S4db5cGlob;
typedef struct {
    u32 f00;
    u8 pad0[0xD - 4];
    u8 f0d;
    u16 f0e;
    u8 pad1[0x28 - 0x10];
    u8 f28;
} S4dbf8Obj;
typedef struct {
    u8 pad0[0x1828C];
    S4dbf8Obj **f1828c;
} S4dbf8Glob;
typedef struct {
    s32 f_0x0;
    u8 pad_0[0x11C];
    u8 f_0x120[2];
    u16 f_0x122;
    u8 pad_1[0x6];
    u16 f_0x12A;
    u16 f_0x12C;
    u8 pad_2[0x74];
    u8 f_0x1A2;
    u8 pad_3[0x9];
    s32 f_0x1AC;
    s32 f_0x1B0;
    u16 f_0x1B4;
    u16 f_0x1B6;
    u8 pad_4[0xC8];
    s32 f_0x280;
} Arg4dcb8;
typedef struct {
    u8 pad[0x199B8];
    s32 f199B8;
} S_800c76b0;
typedef struct {
    u32 flags;
    u8 pad4[6];
    s8 f0A;
    u8 pad0B;
    u8 f0C;
    u8 f0D;
    u8 pad0E[0x1A];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[6];
    s16 f3A;
    s16 f3C;
    s16 f3E;
    u8 pad40[0xE0];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
    u8 pad130[4];
    s16 f134;
    u16 f136;
    u8 pad138[2];
    u16 f13A;
    u8 pad13C[0x22C];
} Actor4D;
typedef struct {
    u32 flags;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[2];
    s16 f36;
    u8 pad38[0xE8];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 rx;
    u16 rz;
    u8 pad130[4];
    s16 f134;
    u8 pad136[4];
    u16 ry;
} Obj4e100;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2C[4];
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xB8];
    s32 f120;
    u8 pad124[4];
    s32 f128;
    u16 f12C;
    u16 f12E;
    u8 pad130[6];
    u16 f136;
} S_obj;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR_u10;
typedef struct {
    s32 f00;
    u8 pad04[0x364];
} Omodel368;
typedef struct {
    u8 pad0[5];
    s8 f05;
    s8 f06;
    s8 f07;
    u8 pad08;
    u8 f09;
    u8 pad0A[0x1E];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0xCE];
    u16 f136;
    u8 pad138[0x6A];
    u8 f1A2;
    u8 pad1A3[0xDD];
    Omodel368 *f280;
} Player800e1130;
typedef struct {
    u8 pad0[0x20F48];
    Omodel368 *f20F48;
} G800c76b0;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVEC;
typedef struct {
    s32 x;
    union {
        s32 l;
        struct {
            s16 h;
            s16 l;
        } w;
    } y;
    s32 z;
} VEC;
typedef struct {
    u32 f00;
    u8 pad04[1];
    u8 f05;
    s8 f06;
    s8 f07;
    u8 f08;
    u8 f09;
    u8 pad0A[0x1E];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0xCE];
    u16 f136;
    u8 pad138[0x6A];
    u8 f1A2;
    u8 pad1A3[0xDD];
    void *f280;
    u8 pad284[0x2C];
    u16 f2B0;
    u8 pad2B2[0xB6];
} Obj368;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x2DC];
    Obj368 *f19D3C;
    u8 pad19D40[0x7208];
    Obj368 *f20F48;
} GlobalC76B0;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u12;
typedef struct {
    u8 pad0[0x28];
    union {
        s32 l;
        struct {
            s16 hi;
            u16 lo;
        } h;
    } f28;
    s32 f2C;
    union {
        s32 l;
        struct {
            s16 hi;
            u16 lo;
        } h;
    } f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
    u8 pad130[6];
    u16 f136;
} WorkObj;
typedef struct Ent4eccc {
    s32 f0;
    u8 pad4[0x19E];
    u8 f1A2;
    u8 pad1A3[0xDD];
    struct Ent4eccc *f280;
    u8 pad284[0xE4];
} Ent4eccc;
typedef struct {
    u8 pad0[0x20F48];
    Ent4eccc *f20F48;
} S_800c76b0_u13;
typedef struct {
    u16 a[4];
} Arr4u16;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 rz;
    s16 ox;
    s16 oz;
    u8 pad14[6];
    u16 h;
} Box4ED84;
typedef struct Actor4ED84 Actor4ED84;
struct Actor4ED84 {
    u32 flags;
    u8 pad04[0x24];
    s32 px;
    u8 pad2C[4];
    s32 pz;
    u8 pad34[6];
    s16 prev_x;
    u8 pad3C[2];
    s16 prev_z;
    u8 pad40[0xE0];
    Box4ED84 box;
    u16 f13C;
    u8 pad13E[0x142];
    Actor4ED84 *f280;
    u8 pad284[0xE4];
};
typedef struct {
    u8 pad0[0x20F48];
    Actor4ED84 *end;
} Sys4ED84;
typedef struct {
    u32 f0;
    u8 pad4[0x11C];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
    u8 pad130[0xA];
    u16 f13A;
    u8 pad13C[0x22C];
} Obj_368;
typedef struct {
    u8 pad0[0x20F48];
    Obj_368 *f20F48;
} S_800c76b0_u17;
typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x250];
    Obj_368 *f280;
} Arg0_4f54c;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u16 fC;
} Arg1_4f54c;
typedef struct {
    u32 f0;
    u8 pad4[0x24];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0xEC];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
} S_obj_u18;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;
typedef struct {
    u8 pad0[0x120];
    s32 x;
    s32 y;
    s32 z;
    u16 rx;
    u16 rz;
    u8 pad130[0xA];
    u16 ry;
} BoxObj;
typedef struct {
    u8 pad[0x1828C];
    s32 **f1828C;
} S_800c76b0_u20;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u16 fC;
    u16 fE;
    u8 pad10[0xA];
    u16 f1A;
} Sub120;
typedef struct {
    u32 flags;
    u8 pad4[0x11C];
    Sub120 sub;
    u8 pad13C[0x22C];
} Obj368_u21;
typedef struct {
    u8 pad0[0x20F48];
    Obj368_u21 *f20F48;
} S_800c76b0_u21;
typedef struct {
    u8 data[8];
} S8;
typedef struct {
    u8 pad0[16];
    S8 s;
    u8 pad1[16];
} Frame;
typedef struct {
    u8 pad0[12];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Vtx10;
typedef struct {
    Vtx10 *f00;
    u8 pad04[10];
    s16 f0E;
} SubS0;
typedef struct {
    u8 pad0[4];
    SubS0 *f04;
    SubS0 *f08;
} SubC4_8;
typedef struct {
    u8 pad0[8];
    SubC4_8 *f08;
} SubC4;
typedef struct {
    u8 pad0[0x40];
    s32 f40;
    s32 f44;
    s32 f48;
    SubC4 *f4C;
    u8 pad50[0xC];
    u16 f5C;
    u16 f5E;
    void *f60;
    s32 f64;
} Arg4f9f0;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 f08;
    u8 pad09[0x6C - 9];
    u32 f6C;
    u8 pad70[8];
    u8 f78[0x40];
    s32 fB8;
    s32 fBC;
    s32 fC0;
    SubC4 *fC4;
    u8 padC8[0xC];
    u16 fD4;
    u16 fD6;
    void *fD8;
    s32 fDC;
    u8 padE0[0x290 - 0xE0];
    s32 f290;
    s32 f294;
    s32 f298;
    SubC4 *f29C;
    u8 pad2A0[0xC];
    u16 f2AC;
    u16 f2AE;
    void *f2B0;
    s32 f2B4;
    u8 pad2B8[0x364 - 0x2B8];
    s16 *f364;
} Ent368;
typedef struct {
    s16 f00;
    s16 f02;
    s16 f04[2];
} Entry8;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad18288[0x215F8 - 0x18288];
    u16 f215F8;
    u16 f215FA;
} GlobalC76B0_u23;
typedef struct {
    u8 flags;
    u8 pad[0x1B];
} Entry4FC44;
typedef struct {
    Entry4FC44 entries[0x1E];
    u8 pad_348[2];
    u8 count;
} Table4FC44;
typedef struct {
    u8 pad[0x18538];
    u8 val_18538;
} SysC76B0;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} AnimCtrl;

extern s32 D_80139b90;
extern s32 D_80139b94;
extern s32 D_80139b98;
extern s32 D_80139ba0;
extern s32 D_80139bb0;
extern Player800e1130 D_800e1130;
extern s16 D_8010ba00[];
extern s16 D_8010ba28[];
extern s32 D_80112710;
extern u16 D_8010ba78[];
extern u16 D_8010bab8[];
extern s16 D_8010bb00[];
extern Table4FC44 D_8010bc34;

extern s32 func_80040bb4(s32);
extern void func_80040cf4(s32, MATRIX *);
extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_80042824(MATRIX *, SVECTOR *, VECTOR *);
extern void func_8000de9c(s32, void *, s32);
extern s32 func_80031b80(void *, s32);
extern void func_8004fea4(void *, void *, s32);
Ent4eccc *func_8004eccc(Ent4eccc *arg0);
void func_8004f47c(void *arg0, s32 *arg1, s32 arg2, s32 arg3);
void func_8004f4e4(void *arg0, void *arg1, s32 arg2, s32 arg3);
Obj_368 *func_8004f54c(Arg0_4f54c *arg0, Arg1_4f54c *arg1);
s32 func_8004f774(Vec3i *arg0, BoxObj *arg1, s32 arg2, s32 arg3);
s32 func_8004f814(s32 arg0, s32 *arg1);
void func_8004fd1c(AnimCtrl *arg0, s16 *arg1, s32 arg2);

s32 func_8004d3a0(Obj4D3A0 *a0, Obj4D3A0 *a1) {
    Col4D3A0 *c0;
    Col4D3A0 *c1;
    s32 dist;
    s32 rsum;
    s32 dx;
    s32 dz;
    s32 dy;
    s32 hsum;
    s32 push_x;
    s32 push_z;
    s32 r0;

    if ((a0->flags | a1->flags) & 2) {
        return 0;
    }
    if ((a0->flags & a1->flags) & 0x1000) {
        return 0;
    }
    if (a1->flags & 4) {
        return 0;
    }
    c0 = a0->col;
    D_80139b90 = 0;
    D_80139b94 = a0->count;
outer_loop:
    if (--D_80139b94 < 0) {
        goto exit_outer;
    }
    c1 = a1->col;
    r0 = c0->r;
    D_80139b98 = a1->count;
inner_loop:
    if (--D_80139b98 < 0) {
        goto next_outer;
    }
    rsum = r0 + c1->r;
    dx = c1->x - c0->x;
    if ((u32)(dx + rsum) <= (u32)(rsum * 2)) {
        dz = c1->z - c0->z;
        if ((u32)(dz + rsum) <= (u32)(rsum * 2)) {
            dist = func_80040bb4(dx * dx + dz * dz);
            rsum -= dist;
            if (rsum > 0) {
                hsum = c1->h + c0->h;
                dy = c1->y - c0->y;
                if (-hsum < dy && dy < hsum) {
                    dist++;
                    push_x = (dx * rsum) / dist;
                    push_z = (dz * rsum) / dist;
                    dy = (a1->old_y + c1->f14) - c0->y;
                    if (-hsum >= dy || dy >= hsum) {
                        if ((a1->old_x < a0->x && a0->x < a1->x) || (a0->x < a1->old_x && a1->x < a0->x)) {
                            s32 s;
                            push_x = -(dx * rsum) / dist;
                            do { do { s = r0 * 2; } while (0); } while (0);
                            if (push_x <= 0) {
                                s = -s;
                            }
                            push_x = s - push_x;
                        }
                        if ((a1->old_z < a0->z && a0->z < a1->z) || (a0->z < a1->old_z && a1->z < a0->z)) {
                            s32 s;
                            push_z = -(dz * rsum) / dist;
                            s = r0 * 2;
                            if (push_z <= 0) {
                                s = -s;
                            }
                            do { do { push_z = s - push_z; } while (0); } while (0);
                        }
                    }
                    if (a0->flags & 0x100000) {
                        s32 ax = push_x < 0 ? -push_x : push_x;
                        s32 az;
                        if (ax > 100) {
                            if (push_x < 0) {
                                push_x = -100;
                            } else {
                                push_z = 100;
                            }
                        }
                        az = push_z < 0 ? -push_z : push_z;
                        if (az > 100) {
                            if (push_z < 0) {
                                push_z = -100;
                            } else {
                                push_z = 100;
                            }
                        }
                    }
                    D_80139b90 = 1;
                    a1->x += push_x;
                    a1->z += push_z;
                    c1->x += push_x;
                    c1->z += push_z;
                    a1->f0D = a0->f0C;
                }
            }
        }
    }
    c1++;
    goto inner_loop;
next_outer:
    c0++;
    goto outer_loop;
exit_outer:
    return D_80139b90;
}

s32 func_8004d79c(Vec3s *arg0, s32 arg1, s32 arg2) {
    extern S_c76b0 D_800c76b0;

    S_c76b0 *g = &D_800c76b0;
    Ent4d79c **pp = g->list;

    while (pp != g->end) {
        Ent4d79c *ent = *pp;
        if (ent->flags & 1) {
            if (!(ent->flags & 2)) {
                Box4d79c *box = ent->boxes;
                D_80139ba0 = ent->count;
loop_box:
                if (--D_80139ba0 >= 0) {
                    s32 r = arg1 + box->f16;
                    s32 dx = box->x - arg0->x;
                    if ((u32)(dx + r) <= (u32)(r * 2)) {
                        s32 dz = box->z - arg0->z;
                        if ((u32)(dz + r) <= (u32)(r * 2)) {
                            r -= func_80040bb4(dx * dx + dz * dz);
                            if (r > 0) {
                                s32 h = box->f1A + arg2;
                                s32 dy = box->y - arg0->y;
                                if (dy > -h && dy < h) {
                                    return 1;
                                }
                            }
                        }
                    }
                    box++;
                    goto loop_box;
                }
            }
        }
        pp++;
    }
    return 0;
}

s32 func_8004d918(Vec32 *arg0, Obj_4d918 *arg1, Obj_4d918 *arg2) {
    Sub_120 *s1;
    Sub_120 *s2;
    s32 r, dx, dz, hy, dy;

    if ((arg1->f0 | arg2->f0) & 2) {
        return 0;
    }
    if ((arg1->f0 & arg2->f0) & 0x1000) {
        return 0;
    }
    s1 = &arg1->f120;
    s2 = &arg2->f120;
    r = s1->f16 + s2->f16;
    dx = arg2->f120.x - (arg0->x + s1->f1C);
    dz = s2->z - (arg0->z + s1->f1E);
    if ((u32)(dx + r) > (u32)(r * 2)) {
        return 0;
    }
    if ((u32)(dz + r) > (u32)(r * 2)) {
        return 0;
    }
    if (r - func_80040bb4(dx * dx + dz * dz) <= 0) {
        return 0;
    }
    hy = s2->f1A + s1->f1A;
    dy = s2->y - (arg0->y + s1->f14);
    if (dy <= -hy || dy >= hy) {
        return 0;
    }
    return 1;
}

void func_8004da40(Arg_4da40 *arg0, VECTOR *arg1) {
    SVECTOR sv;
    VECTOR v;
    MATRIX mat;
    s32 n = arg0->f284;
    Elem_20 *p = arg0->arr;

    while (n != 0) {
        s16 y = arg0->f66;
        sv.vz = 0;
        sv.vx = 0;
        sv.vy = y;
        func_80040e58(&sv, &mat);
        if (arg0->f0 & 0x02000000) {
            func_80040cf4(arg0->f70, &mat);
        }
        sv.vx = p->f10;
        sv.vy = p->f14;
        sv.vz = p->f12;
        func_80042824(&mat, &sv, &v);
        p->f1C = v.vx;
        p->f1E = v.vz;
        p->x = arg1->vx + v.vx;
        p->y = arg1->vy + v.vy;
        p->z = arg1->vz + v.vz;
        p++;
        n--;
    }
}

void func_8004db5c(S4db5cObj *arg0) {
    extern S4db5cGlob D_800c76b0;
    extern S4db5cObj *D_800e13e8[];

    S4db5cObj **p;

    func_8004da40(arg0, &arg0->f28);
    arg0->f0d = 0xFF;
    for (p = D_800e13e8; p != D_800c76b0.f1828c; p++) {
        S4db5cObj *o = *p;
        if (arg0 != o && (o->f00 & 1)) {
            func_8004d3a0(o, arg0);
        }
    }
}

void func_8004dbf8(S4dbf8Obj *arg0) {
    extern S4dbf8Glob D_800c76b0;
    extern S4dbf8Obj *D_800e13e8[];

    S4dbf8Obj **p;
    u32 bit;
    u16 flags;

    func_8004da40(arg0, &arg0->f28);
    bit = 0x8000;
    arg0->f0d = 0xFF;
    flags = 0;
    for (p = D_800e13e8; p != D_800c76b0.f1828c; p++) {
        S4dbf8Obj *o = *p;
        if (arg0 != o && (o->f00 & 1) && func_8004d3a0(o, arg0) != 0) {
            flags |= bit;
        }
        bit >>= 1;
    }
    arg0->f0e = flags;
}

void func_8004dcb8(Arg4dcb8 *arg0, s32 arg1) {
    extern s32 func_800667d4(void *, s32, s32, s32);
    extern S_800c76b0 D_800c76b0;

    arg0->f_0x1AC = 0;
    if (!(arg0->f_0x0 & 8) && (arg0->f_0x280 == 0)) {
        arg0->f_0x0 &= ~0x4000;
        arg0->f_0x1AC = func_800667d4(arg0->f_0x120, arg0->f_0x12C, 1 << arg0->f_0x1A2, arg1 | 0x01000000);
        arg0->f_0x1B0 = D_800c76b0.f199B8;
    }
    arg0->f_0x1B4 = arg0->f_0x122;
    arg0->f_0x1B6 = arg0->f_0x12A;
}

static inline void add_x(Actor4D *p, s32 dx) {
    if (((u32)dx << 1) & 1U) {
        dx = 0;
    }
    p->f120 += dx;
    p->f28 += dx;
}

static inline void add_z(Actor4D *p, s32 dz) {
    if (((u32)dz << 1) & 1U) {
        dz = 0;
    }
    p->f128 += dz;
    p->f30 += dz;
}

s32 func_8004dd50(Actor4D *arg0, Actor4D *arg1, s32 arg2) {
    extern Actor4D D_800e18f8[];

    s32 sx, sz, dx, dz, dy, sy;
    s32 in_y;
    s32 x1, z1;

    if ((arg0->flags & 0x40) || (arg1->flags & 2)) {
        return 0;
    }
    sz = arg0->f136;
    sx = sz + arg1->f12C;
    sz += arg1->f12E;
    dx = arg1->f120 - arg0->f120;
    dz = arg1->f128 - arg0->f128;
    if ((u32)(dx + sx) > (u32)(sx * 2)) {
        return 0;
    }
    if ((u32)(dz + sz) > (u32)(sz * 2)) {
        return 0;
    }
    dy = arg1->f124 - arg0->f124;
    sy = arg0->f13A + arg1->f13A;
    in_y = (u32)(dy + sy) < (u32)(sy * 2);
    if (!in_y) {
        return 0;
    }
    if (arg2 == 2) {
        return 1;
    }
    arg0->f0A = (s8)(arg1 - D_800e18f8);
    arg1->f0D = arg0->f0C;
    {
        s32 pdy = arg1->f3C - arg0->f3C;
        D_80139bb0 = (u32)(pdy + sy) < (u32)(sy * 2);
        if ((D_80139bb0 ^ in_y) & in_y) {
            if (arg2 != 0) {
                s32 b = arg0->f124 - arg1->f134;
                s32 y = (dy < 0) ? (b - sy) : (b + sy);
                arg1->f2C = y;
                arg1->f124 = y + arg1->f134;
            } else {
                s32 b = arg1->f124 - arg0->f134;
                s32 y;
                if (dy < 0) {
                    b += 1;
                    y = b + sy;
                } else {
                    y = b - sy;
                }
                arg0->f2C = y;
                arg0->f124 = y + arg0->f134;
            }
        } else {
            s32 f3a = arg0->f3A;
            x1 = arg1->f120;
            if ((u32)((x1 - f3a) + sx) > (u32)(sx * 2)) {
                s32 x0 = arg0->f120;
                s32 d = x0 - f3a;
                sx++;
                if (arg2 != 0) {
                    add_x(arg1, ((d < 0) ? (x0 - sx) : (x0 + sx)) - x1);
                } else {
                    add_x(arg0, ((d >= 0) ? (x1 - sx) : (x1 + sx)) - x0);
                }
                return 1;
            }
            {
                s32 f3e = arg0->f3E;
                z1 = arg1->f128;
                if ((u32)((z1 - f3e) + sz) > (u32)(sz * 2)) {
                    s32 z0 = arg0->f128;
                    s32 d = z0 - f3e;
                    sz++;
                    if (arg2 != 0) {
                        add_z(arg1, ((d < 0) ? (z0 - sz) : (z0 + sz)) - z1);
                    } else {
                        add_z(arg0, ((d >= 0) ? (z1 - sz) : (z1 + sz)) - z0);
                    }
                    return 1;
                }
            }
            {
                s32 ax = dx * sz;
                s32 az;
                if (ax < 0) ax = -ax;
                az = dz * sx;
                if (az < 0) az = -az;
                if (az < ax) {
                    sx++;
                    if (arg2 != 0) {
                        s32 x0 = arg0->f120;
                        add_x(arg1, ((dx < 0) ? (x0 - sx) : (x0 + sx)) - x1);
                    } else {
                        s32 x0 = arg0->f120;
                        add_x(arg0, ((dx >= 0) ? (x1 - sx) : (x1 + sx)) - x0);
                    }
                } else {
                    sz++;
                    if (arg2 != 0) {
                        s32 z0 = arg0->f128;
                        add_z(arg1, ((dz < 0) ? (z0 - sz) : (z0 + sz)) - z1);
                    } else {
                        s32 z0 = arg0->f128;
                        add_z(arg0, ((dz >= 0) ? (z1 - sz) : (z1 + sz)) - z0);
                    }
                }
            }
        }
    }
    return 1;
}

s32 func_8004e100(Obj4e100 *arg0, Obj4e100 *arg1) {
    s32 pad[2];
    s32 dx, dz, dy;
    u32 sx, sz, sy;
    s32 in_y;
    s32 prev_in_y;
    s32 c1, c2;
    s32 old_v, b_v, n_v;
    s32 ytmp, a0_134;

    if ((arg0->flags | arg1->flags) & 0x40) {
        return 0;
    }
    if ((arg0->flags & arg1->flags) & 0x200000) {
        return 0;
    }
    dx = arg1->f120 - arg0->f120;
    dz = arg1->f128 - arg0->f128;
    sx = arg0->rx + arg1->rx;
    sz = arg0->rz + arg1->rz;
    if ((u32)(dx + sx) > sx * 2) {
        return 0;
    }
    if ((u32)(dz + sz) > sz * 2) {
        return 0;
    }
    dy = arg1->f124 - arg0->f124;
    sy = arg0->ry + arg1->ry;
    in_y = ((u32)(dy + sy) <= sy * 2);
    if (!in_y) {
        return 0;
    }
    ytmp = arg1->f36 + arg1->f134;
    ytmp -= (arg0->f36 + (a0_134 = arg0->f134));
    prev_in_y = ((u32)(ytmp + sy) <= sy * 2);
    if ((prev_in_y ^ in_y) & in_y) {
        s32 ny = arg0->y + a0_134 - arg1->f134;
        if (dy < 0) {
            ny--;
            ny -= sy;
        } else {
            ny++;
            ny += sy;
        }
        arg1->y = ny;
        if (((u32)arg1 << 1) & 1U) { arg1->x = ytmp + a0_134 + arg0->x + arg0->y + arg0->z + arg1->x; }
        return 1;
    }
    c1 = dx * (s32)sz;
    if (c1 < 0) c1 = -c1;
    c2 = dz * (s32)sx;
    if (c2 < 0) c2 = -c2;
    if (c2 < c1) {
        old_v = arg1->x;
        b_v = arg0->x;
        if (dx < 0) {
            b_v--;
            n_v = b_v - sx;
        } else {
            b_v++;
            n_v = b_v + sx;
        }
        arg1->x = n_v;
        arg1->f120 += n_v - old_v;
    } else {
        old_v = arg1->z;
        b_v = arg0->z;
        if (dz < 0) {
            b_v--;
            n_v = b_v - sz;
        } else {
            b_v++;
            n_v = b_v + sz;
        }
        arg1->z = n_v;
        arg1->f128 += n_v - old_v;
    }
    return 1;
}

s32 func_8004e2cc(S_obj *arg0, S_obj *arg1) {
    extern void func_800837d0(s16, SVECTOR *, SVECTOR *);

    SVECTOR sv;
    s32 dx, dz;
    s32 wx, wz;
    s32 adx, adz;

    sv.vx = (arg0->f136 * 120) / 100 + 128;
    sv.vz = 0;
    func_800837d0(arg0->f66, &sv, &sv);
    sv.vx += arg0->f28;
    sv.vz += arg0->f30;
    wx = arg1->f12C - 128;
    wz = arg1->f12E - 128;
    dx = arg1->f28 - arg0->f28;
    dz = arg1->f30 - arg0->f30;
    if ((u32)(dx + wx) > (u32)(wx * 2) && (u32)(dz + wz) > (u32)(wz * 2)) {
        return 0;
    }
    adx = dx < 0 ? -dx : dx;
    adz = dz < 0 ? -dz : dz;
    if (adz < adx) {
        dx = sv.vx - arg1->f120;
        dz = arg0->f30 - arg1->f128;
        wz += arg0->f12C;
    } else {
        dx = arg0->f28 - arg1->f120;
        dz = sv.vz - arg1->f128;
        wx += arg0->f12C;
    }
    if ((u32)(dx + wx) > (u32)(wx * 2)) {
        return 0;
    }
    return (u32)(dz + wz) <= (u32)(wz * 2);
}

s32 func_8004e438(s32 arg0) {
    extern s32 func_800667d4(VECTOR_u10 *, s32, s32, s32);
    extern s32 func_80069f1c(VECTOR_u10 *, s32, s32, s32);
    extern void func_800837d0(s16, SVECTOR *, SVECTOR *);
    extern G800c76b0 D_800c76b0;
    extern Omodel368 D_800e18f8[];
    extern s32 D_8011270c;

    SVECTOR sv;
    VECTOR_u10 pos;
    s16 rot;
    s32 res;
    Omodel368 *om;
    Omodel368 *om2;
    s32 flg;
    s32 h;
    Player800e1130 *pl = &D_800e1130;

    rot = (pl->f66 + 0x200) & ~0x3FF;
    if (pl->f1A2 < 0x1F) {
        sv.vx = D_8010ba00[arg0];
        sv.vz = 0;
        func_800837d0(rot, &sv, &sv);
        pos.x = sv.vx + pl->f28;
        pos.y = pl->f2C - 0x708;
        pos.z = sv.vz + pl->f30;
        res = func_800667d4(&pos, 0, 1 << pl->f1A2, 0x8000);
        om = func_8004eccc(pl);
        if ((res & 2) || om != NULL) {
            if (pos.y >= (s16)func_80069f1c(&pos, pl->f136, 0x8000, 0)) {
                if (!(D_8011270c & 1)) {
                    if (func_8004f814(&pos, pl) == 0) {
                        if (om != NULL) {
                            pl->f280 = om;
                        } else {
                            pl->f280 = NULL;
                        }
                        pl->f05 = 8;
                        pl->f07 = 0;
                        pl->f06 = 0;
                        return 1;
                    }
                }
            }
        }
    }
    sv.vx = D_8010ba28[arg0];
    sv.vz = 0;
    func_800837d0(rot, &sv, &sv);
    pos.x = sv.vx + pl->f28;
    pos.z = sv.vz + pl->f30;
    pos.y = pl->f2C;
    h = func_80069f1c(&pos, pl->f136, pl->f09 << 8, 0);
    pos.y = h;
    if (D_80112710 < pos.y) {
        pos.y = D_80112710;
    }
    flg = func_800667d4(&pos, 0, 1 << pl->f1A2, pl->f09 << 8) & 4;
    if (pos.y > pl->f2C) {
        if (flg != 0 || pl->f280 != NULL) {
            for (om2 = D_800e18f8; om2 < D_800c76b0.f20F48; om2++) {
                if (om2->f00 & 1) {
                    if (!(om2->f00 & 2) && om2 != pl->f280) {
                        if (func_8004f774(&pos, om2, pl->f136, 1) != 0) {
                            return 0;
                        }
                        {
                            s16 saved_y = pos.y;
                            pos.y = pl->f2C;
                            if (func_8004f774(&pos, om2, pl->f136, 1) != 0) {
                                return 0;
                            }
                            pos.y = saved_y;
                        }
                    }
                }
            }
            if (func_8004f814(&pos, pl) == 0) {
                if (pl->f280 != NULL) {
                    pl->f280 = NULL;
                }
                pl->f05 = 8;
                pl->f06 = 2;
                pl->f07 = 0;
                return 1;
            }
        }
    }
    return 0;
}

s32 func_8004e774(Obj368 *arg0) {
    extern s32 func_800667d4(VEC *, s32, s32, s32);
    extern s32 func_80069f1c(VEC *, u16, s32, s32);
    extern void func_800837d0(s16, SVEC *, SVEC *);
    extern GlobalC76B0 D_800c76b0;
    extern Obj368 D_800e18f8[];
    extern u32 D_8011270c;

    SVEC sv;
    VEC v;
    s16 rot;
    s32 hit;
    Obj368 *p;

    rot = (arg0->f66 + 0x200) & 0xFC00;
    if (arg0->f08 < 0x10) {
        sv.x = D_8010ba78[arg0->f08 + 0x10];
    } else {
        sv.x = D_8010ba78[arg0->f08 - 0x40];
    }
    sv.z = 0;
    func_800837d0(rot, &sv, &sv);

    v.x = sv.x + arg0->f28;
    v.y.l = arg0->f2C - 0x708;
    v.z = sv.z + arg0->f30;

    if (arg0->f08 == 0xF || arg0->f08 == 0x45 || arg0->f08 == 0x4F) {
        hit = func_800667d4(&v, 0, 1 << arg0->f1A2, 0x800);
    } else {
        hit = func_800667d4(&v, 0, 1 << arg0->f1A2, 0x1000);
    }

    if ((hit & 2) && arg0->f1A2 < 0x1F && v.y.l >= (s16)func_80069f1c(&v, arg0->f136, arg0->f09 << 8, 0) && !(D_8011270c & 1) && func_8004f814(&v, arg0) == 0) {
        if ((D_800c76b0.f19A5C & 0x10000000) && arg0 == D_800c76b0.f19D3C) {
            arg0->f05 = 8;
        } else if (arg0->f05 == 4) {
            arg0->f05 = 0x16;
        } else {
            arg0->f05 = 0x18;
        }
        arg0->f06 = 0;
        goto ret1;
    }

    if (arg0->f08 < 0x10) {
        sv.x = D_8010bab8[arg0->f08 + 0x10];
    } else {
        sv.x = D_8010bab8[arg0->f08 - 0x40];
    }
    sv.z = 0;
    func_800837d0(rot, &sv, &sv);

    v.x = sv.x + arg0->f28;
    v.z = sv.z + arg0->f30;
    v.y.l = arg0->f2C;
    v.y.l = func_80069f1c(&v, arg0->f136, arg0->f09 << 8, 0);

    if (arg0->f08 == 0xF || arg0->f08 == 0x45 || arg0->f08 == 0x4F) {
        hit = func_800667d4(&v, 0, 1 << arg0->f1A2, 0x800);
    } else {
        hit = func_800667d4(&v, 0, 1 << arg0->f1A2, 0x1000);
    }

    if (v.y.l > arg0->f2C && (hit & 4)) {
        for (p = D_800e18f8; p < D_800c76b0.f20F48; p++) {
            if (p->f00 & 1) {
                if (!(p->f00 & 2) && p != arg0->f280) {
                    s16 old_y;
                    if (func_8004f774(&v, p, arg0->f136, 1) != 0) {
                        return 0;
                    }
                    old_y = v.y.w.l;
                    v.y.l = arg0->f2C;
                    if (func_8004f774(&v, p, arg0->f136, 1) != 0) {
                        return 0;
                    }
                    v.y.l = old_y;
                }
            }
        }
        if (func_8004f814(&v, arg0) == 0) {
            if ((D_800c76b0.f19A5C & 0x10000000) && arg0 == D_800c76b0.f19D3C) {
                arg0->f05 = 8;
            } else if (arg0->f05 == 4) {
                arg0->f05 = 0x17;
            } else {
                arg0->f05 = 0x19;
            }
            arg0->f06 = 2;
ret1:
            arg0->f07 = 0;
            if (((u32)arg0 << 1) & 1U) {
                arg0->f07 = 1;
            }
            arg0->f2B0 = arg0->f66;
            return 1;
        }
    }

    return 0;
}

s32 func_8004eb74(WorkObj *arg0, WorkObj *arg1) {
    extern void func_800837d0(s32, SVECTOR_u12 *, SVECTOR_u12 *);

    SVECTOR_u12 sv;
    s32 dx, dz;
    s32 rx, rz;
    s32 ax, az;
    s32 tx, tz;

    sv.vx = (arg0->f136 * 135) / 100 + 128;
    sv.vz = 0;
    func_800837d0(arg0->f66, &sv, &sv);
    sv.vx += arg0->f28.h.lo;
    sv.vz += arg0->f30.h.lo;
    dx = arg1->f28.l - arg0->f28.l;
    dz = arg1->f30.l - arg0->f30.l;
    rx = arg1->f12C - 128;
    rz = arg1->f12E - 128;
    if ((u32)(dx + rx) > (u32)(rx * 2) && (u32)(dz + rz) > (u32)(rz * 2)) {
        return 0;
    }
    ax = dx;
    if (dx < 0) {
        ax = -dx;
    }
    az = dz;
    if (dz < 0) {
        az = -dz;
    }
    if (az < ax) {
        dx = sv.vx - arg1->f120;
        dz = arg0->f30.l - arg1->f128;
    } else {
        dx = arg0->f28.l - arg1->f120;
        dz = sv.vz - arg1->f128;
    }
    if ((u32)(dx + rx) > (u32)(rx * 2)) {
        return 0;
    }
    return (u32)(dz + rz) <= (u32)(rz * 2);
}

Ent4eccc *func_8004eccc(Ent4eccc *arg0) {
    extern S_800c76b0_u13 D_800c76b0;
    extern Ent4eccc D_800e18f8[];

    Ent4eccc *p;

    for (p = D_800e18f8; p < D_800c76b0.f20F48; p++) {
        if ((p->f0 & 0x101) == 0x101 && arg0->f1A2 == p->f1A2 && arg0->f280 != p && func_8004eb74(arg0, p) != 0) {
            return p;
        }
    }
    return (void *)0;
}

void func_8004ed84(Actor4ED84 *arg0, Actor4ED84 *arg1) {
    extern Arr4u16 D_800b8ba0;
    extern Sys4ED84 D_800c76b0;
    extern Actor4ED84 D_800e18f8[];

    Arr4u16 arr = D_800b8ba0;
    s32 unused_vec[4];
    Box4ED84 *b0;
    Box4ED84 *b1;
    s32 dx_lim;
    s32 dz_lim;
    s32 dx;
    s32 dz;
    u32 out_flags;
    u32 prev_flags;
    Actor4ED84 *p;
    s32 px, pz;
    s32 f1, f2;

    (void)unused_vec;

    arr.a[0] += *(u16 *)((u8 *)arg0 + 0x136);
    if (arg0->flags & 0x40) {
        return;
    }
    if (arg1->flags & 2) {
        return;
    }
    b0 = &arg0->box;
    arg0->f280 = func_8004f54c(arg0, b0);
    if (arg0->f280 != arg1) {
        return;
    }
    b1 = &arg1->box;
    dz_lim = -(s32)(b0->rx >> 1);
    dx_lim = dz_lim + b1->rx;
    dx = b1->x - b0->x;
    dz_lim += b1->rz;
    dz = b1->z - b0->z;
    out_flags = ((u32)(dx + dx_lim) > (u32)(dx_lim * 2));
    if ((u32)(dz + dz_lim) > (u32)(dz_lim * 2)) {
        out_flags |= 2;
    }
    {
        px = b1->x - (arg0->prev_x + b0->ox);
        pz = b1->z - (arg0->prev_z + b0->oz);
        prev_flags = ((u32)(px + dx_lim) > (u32)(dx_lim * 2));
        if ((u32)(pz + dz_lim) > (u32)(dz_lim * 2)) {
            prev_flags |= 2;
        }
    }
    if (out_flags & 1) {
        p = D_800e18f8;
        while (p < D_800c76b0.end) {
            Box4ED84 *pb;
            if (p == arg1) {
                goto next_p_1;
            }
            if ((p->flags & 0x101) != 0x101) {
                goto next_p_1;
            }
            if (p->flags & 2) {
                goto next_p_1;
            }
            pb = &p->box;
            if ((b1->y - b1->h) != (pb->y - pb->h)) {
                goto next_p_1;
            }
            {
                {
                    u16 rz1 = b1->rz;
                    u16 rz_p = pb->rz;
                    s32 l1 = (rz1 + rz_p) - b0->rx;
                    s32 z_p = pb->z;
                    s32 z1 = b1->z;
                    if ((u32)((z_p - z1) + l1) < (u32)(l1 * 2)) {
                        s32 z0 = b0->z;
                        s32 dz_p = z_p - z0;
                        l1 = rz_p;
                        if ((u32)(dz_p + l1) <= (u32)(l1 * 2)) {
                            s32 x1 = b1->x;
                            s32 x_p = pb->x;
                            s32 diff_x = (x1 - x_p) ^ dx;
                            s32 rx_sum = b1->rx + pb->rx + 0xC8;
                            if ((u32)((x_p - x1) + rx_sum) <= (u32)(rx_sum * 2) && diff_x > 0) {
                                s32 l2;
                                l2 = -(s32)(b0->rz >> 1);
                                l1 = l2 + rz1;
                                l2 += rz_p;
                                f1 = ((u32)((z1 - z0) + l1) < (u32)(l1 * 2));
                                if ((u32)(dz_p + l2) < (u32)(l2 * 2)) {
                                f1 |= 2;
                            }
                            if (f1 == 3) {
                                pz = arg0->prev_z + b0->oz;
                                f1 = ((u32)((z1 - pz) + l1) > (u32)(l1 * 2));
                                if ((u32)((z_p - pz) + l2) > (u32)(l2 * 2)) {
                                    f1 |= 2;
                                }
                                if (f1 != 0) {
                                    func_8004f47c(arg0, b1, dx, dx_lim);
                                }
                                return;
                            }
                            if (prev_flags == 0 && (f1 & 1)) {
                                func_8004f47c(arg0, b1, dx, dx_lim);
                                return;
                            }
                            out_flags = 2;
                            if (f1 == 1) {
                                b1 = pb;
                                func_8004f4e4(arg0, b1, b1->z - z0, dz_lim);
                                return;
                            }
                            {
                                pz = arg0->prev_z + b0->oz;
                                if ((u32)((z1 - pz) + l1) < (u32)(l1 * 2) && (u32)((pb->z - pz) + l2) < (u32)(l2 * 2)) {
                                    func_8004f4e4(arg0, b1, dz, dz_lim);
                                    return;
                                }
                                if ((dz ^ (z1 - pb->z)) < 0) {
                                    func_8004f47c(arg0, b1, dx, dx_lim);
                                }
                            }
                        }
                    }
                }
                }
            }
        next_p_1:; p++;
        }
    }
    if (out_flags & 2) {
        p = D_800e18f8;
        while (p < D_800c76b0.end) {
            Box4ED84 *pb;
            if (p == arg1) {
                goto next_p_2;
            }
            if ((p->flags & 0x101) != 0x101) {
                goto next_p_2;
            }
            if (p->flags & 2) {
                goto next_p_2;
            }
            pb = &p->box;
            if ((b1->y - b1->h) != (pb->y - pb->h)) {
                goto next_p_2;
            }
            {
                {
                    u16 rx1 = b1->rx;
                    u16 rx_p = pb->rx;
                    u16 rx0 = b0->rx;
                    s32 l1 = (rx1 + rx_p) - rx0;
                    s32 x_p = pb->x;
                    s32 x1 = b1->x;
                    if ((u32)((x_p - x1) + l1) < (u32)(l1 * 2)) {
                        s32 x0 = b0->x;
                        s32 dx_p = x_p - x0;
                        l1 = rx_p;
                        if ((u32)(dx_p + l1) <= (u32)(l1 * 2)) {
                            s32 z1 = b1->z;
                            s32 z_p = pb->z;
                            s32 diff_z = (z1 - z_p) ^ dz;
                            s32 rz_sum = b1->rz + pb->rz + 0xC8;
                            if ((u32)((z_p - z1) + rz_sum) <= (u32)(rz_sum * 2) && diff_z > 0) {
                                s32 l2;
                                l2 = -(s32)(rx0 >> 1);
                                l1 = l2 + rx1;
                                l2 += rx_p;
                                f2 = ((u32)((x1 - x0) + l1) < (u32)(l1 * 2));
                                if ((u32)(dx_p + l2) < (u32)(l2 * 2)) {
                                f2 |= 2;
                            }
                            if (f2 == 3) {
                                px = arg0->prev_x + b0->ox;
                                f2 = ((u32)((x1 - px) + l1) < (u32)(l1 * 2));
                                if ((u32)((x_p - px) + l2) < (u32)(l2 * 2)) {
                                    f2 |= 2;
                                }
                                if (f2 != 3) {
                                    func_8004f4e4(arg0, b1, dz, dz_lim);
                                }
                                return;
                            }
                            if (prev_flags == 0 && (f2 & 1)) {
                                func_8004f4e4(arg0, b1, dz, dz_lim);
                                return;
                            }
                            out_flags = 1;
                            if (f2 == 1) {
                                func_8004f47c(arg0, pb, pb->x - x0, dx_lim);
                                return;
                            }
                            {
                                px = arg0->prev_x + b0->ox;
                                if ((u32)((x1 - px) + l1) < (u32)(l1 * 2) && (u32)((pb->x - px) + l2) < (u32)(l2 * 2)) {
                                    func_8004f47c(arg0, b1, dx, dx_lim);
                                    return;
                                }
                                if ((dx ^ (x1 - pb->x)) < 0) {
                                    func_8004f4e4(arg0, b1, dz, dz_lim);
                                }
                            }
                        }
                    }
                }
                }
            }
        next_p_2:; p++;
        }
    }
    if (((u32)dz << 1) & 1U) {
        if (dz) { s32 t0, t1; f1 = D_800e18f8[0].flags; t0 = D_800e18f8[0].px; t1 = D_800e18f8[0].pz; D_800e18f8[0].px = (t0 ^ t1) + f1; } else { s32 t0, t1; f2 = D_800e18f8[0].flags; t0 = D_800e18f8[0].px; t1 = D_800e18f8[0].pz; D_800e18f8[0].px = (t0 ^ t1) + f2; }
    }
    out_flags &= prev_flags ^ out_flags;
    if (out_flags & 1) {
        s32 old_x = arg0->px;
        s32 base = b1->x - b0->ox;
        s32 new_x;
        if (dx >= 0) {
            new_x = base - dx_lim;
        } else {
            new_x = base + dx_lim;
        }
        arg0->px = new_x;
        b0->x += new_x - old_x;
    }
    if (out_flags & 2) {
        s32 old_z = arg0->pz;
        s32 base = b1->z - b0->oz;
        s32 new_z;
        if (dz >= 0) {
            new_z = base - dz_lim;
        } else {
            new_z = base + dz_lim;
        }
        arg0->pz = new_z;
        b0->z += new_z - old_z;
    }
    arg0->f280 = func_8004f54c(arg0, b0);
}

void func_8004f47c(void *arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 temp_a0;
    s32 temp_v0;
    s32 var_v1;
    void *temp_t0;

    temp_t0 = (unsigned char *)(arg0) + 0x120;
    temp_a0 = (*(s32 *)((s8 *)(arg0) + (0x28)));
    temp_v0 = *arg1 - (*(s16 *)((s8 *)(temp_t0) + (0x10)));
    if (arg2 >= 0) {
        var_v1 = temp_v0 - arg3;
    } else {
        var_v1 = temp_v0 + arg3;
    }
    (*(s32 *)((s8 *)(arg0) + (0x28))) = var_v1;
    (*(s32 *)(temp_t0)) = (s32) ((*(s32 *)(temp_t0)) + (var_v1 - temp_a0));
    (*(s32 *)((s8 *)(arg0) + (0x280))) = func_8004f54c(arg0, temp_t0);
}

void func_8004f4e4(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    s32 temp_a0;
    s32 temp_v0;
    s32 var_v1;
    void *temp_t0;

    temp_t0 = (unsigned char *)(arg0) + 0x120;
    temp_a0 = (*(s32 *)((s8 *)(arg0) + (0x30)));
    temp_v0 = (*(s32 *)((s8 *)(arg1) + (8))) - (*(s16 *)((s8 *)(temp_t0) + (0x12)));
    if (arg2 >= 0) {
        var_v1 = temp_v0 - arg3;
    } else {
        var_v1 = temp_v0 + arg3;
    }
    (*(s32 *)((s8 *)(arg0) + (0x30))) = var_v1;
    (*(s32 *)((s8 *)(temp_t0) + (8))) = (s32) ((*(s32 *)((s8 *)(temp_t0) + (8))) + (var_v1 - temp_a0));
    (*(s32 *)((s8 *)(arg0) + (0x280))) = func_8004f54c(arg0, temp_t0);
}

Obj_368 *func_8004f54c(Arg0_4f54c *arg0, Arg1_4f54c *arg1) {
    extern S_800c76b0_u17 D_800c76b0;
    extern Obj_368 D_800e18f8[];

    Obj_368 *p;
    s32 r, rx, flags;

    for (p = D_800e18f8; p < D_800c76b0.f20F48; p++) {
        if ((p->f0 & 0x101) != 0x101) {
            continue;
        }
        if (p->f0 & 2) {
            continue;
        }
        if (arg0->f2C != p->f124 - p->f13A) {
            continue;
        }
        r = -(s32)(arg1->fC >> 1);
        rx = r + p->f12C;
        r += p->f12E;
        flags = ((u32)((p->f120 - arg1->f0) + rx) > (u32)(rx * 2));
        if ((u32)((p->f128 - arg1->f8) + r) > (u32)(r * 2)) {
            flags |= 2;
        }
        if (flags == 0) {
            return p;
        }
    }
    return arg0->f280;
}

void func_8004f634(S_obj_u18 *arg0, S_obj_u18 *arg1, s32 arg2, u32 arg3) {
    s32 dx;
    s32 dz;
    s32 r;
    s32 rx;
    s32 flags;
    u32 d;

    if ((arg0->f0 & 0x40) || (arg1->f0 & 2)) {
        return;
    }
    dx = arg1->f120 - arg0->f120;
    dz = arg1->f128 - arg0->f128;
    r = -(s32)(arg0->f12C >> 1);
    rx = r + arg1->f12C;
    r += arg1->f12E;
    flags = ((u32)(dx + rx) > (u32)(rx * 2));
    if ((u32)(dz + r) > (u32)(r * 2)) {
        flags |= 2;
    }
    if (flags == 0) {
        return;
    }
    if (flags & 1) {
        s32 a;
        d = arg3;
        if (dx < 0) {
            a = -dx;
        } else {
            a = dx;
        }
        if ((u32)(a - rx) < arg3) {
            s32 b;
            if (dx < 0) {
                b = -dx;
            } else {
                b = dx;
            }
            d = b - rx;
        }
        {
            s32 v = d;
            if (dx >= 0) {
                v = -v;
            }
            dx = v;
        }
        arg0->f28 -= dx;
        arg0->f120 -= dx;
    }
    if (flags & 2) {
        s32 a;
        if (dz < 0) {
            a = -dz;
        } else {
            a = dz;
        }
        if ((u32)(a - r) < arg3) {
            s32 b;
            if (dz < 0) {
                b = -dz;
            } else {
                b = dz;
            }
            arg3 = b - r;
        }
        if (dz >= 0) {
            arg3 = -(s32)arg3;
        }
        dz = arg3;
        arg0->f30 -= dz;
        arg0->f128 -= dz;
    }
}

s32 func_8004f774(Vec3i *arg0, BoxObj *arg1, s32 arg2, s32 arg3) {
    s32 dx = arg0->x - arg1->x;
    s32 dz = arg0->z - arg1->z;
    s32 rx = arg1->rx + arg2;
    s32 rz = arg1->rz + arg2;

    if ((u32)(dx + rx) > (u32)(rx * 2)) {
        return 0;
    }
    if ((u32)(dz + rz) > (u32)(rz * 2)) {
        return 0;
    }
    if (arg3 != 0) {
        s32 dy = arg0->y - arg1->y;
        s32 ry = arg1->ry - 1;
        if (ry < 0) {
            return 0;
        }
        if ((u32)(dy + ry) > (u32)(ry * 2 + 1)) {
            return 0;
        }
    }
    return 1;
}

s32 func_8004f814(s32 arg0, s32 *arg1) {
    extern S_800c76b0_u20 D_800c76b0;
    extern s32 *D_800e13e8[];

    s32 **p;

    if (*arg1 & 2) {
        return 0;
    }
    for (p = D_800e13e8; p != D_800c76b0.f1828C; p++) {
        s32 *e = *p;
        if (arg1 != e && (*e & 1) && func_8004d918(arg0, arg1, e) != 0) {
            return 1;
        }
    }
    return 0;
}

Obj368_u21 *func_8004f8cc(Vec3 *arg0, Obj368_u21 *arg1) {
    extern S_800c76b0_u21 D_800c76b0;
    extern Obj368_u21 D_800e18f8[];

    Obj368_u21 *p;
    Sub120 *s1;
    s32 r0;

    if (arg1->flags & 0x40) {
        return NULL;
    }
    s1 = &arg1->sub;
    r0 = s1->fC;
    for (p = D_800e18f8; p < D_800c76b0.f20F48; p++) {
        s32 px, dy, ry, dx, dz, rx, rz;
        if (p->flags & 2) {
            continue;
        }
        px = p->sub.f0;
        dy = px - arg0->y;
        ry = s1->f1A + p->sub.f1A;
        if ((u32)(dy + ry) >= (u32)(ry * 2)) {
            continue;
        }
        dx = px - arg0->x;
        dz = p->sub.f8 - arg0->z;
        rx = r0 + p->sub.fC;
        rz = r0 + p->sub.fE;
        if ((u32)(dx + rx) < (u32)(rx * 2) && (u32)(dz + rz) < (u32)(rz * 2)) {
            return p;
        }
    }
    return NULL;
}

void func_8004f9bc(void) {
    extern S8 D_800b8ba0;

    Frame f;
    f.s = D_800b8ba0;
}

void func_8004f9f0(s32 arg0, Arg4f9f0 *arg1) {
    extern GlobalC76B0_u23 D_800c76b0;
    extern Ent368 D_800e18f8[];

    Ent368 *e = &D_800e18f8[arg0];
    s16 *p;
    s16 key;
    s32 f44;

    e->fB8 = arg1->f40;
    e->fBC = arg1->f44;
    e->fC0 = arg1->f48;
    e->fC4 = arg1->f4C;
    e->fD4 = arg1->f5C;
    e->fD6 = arg1->f5E;
    e->fDC = arg1->f64;
    e->fD8 = arg1->f60;

    e->f290 = arg1->f40;
    e->f294 = arg1->f44;
    e->f298 = arg1->f48;
    e->f29C = arg1->f4C;
    e->f2AC = arg1->f5C;
    e->f2AE = arg1->f5E;
    e->f2B4 = arg1->f64;
    e->f2B0 = arg1->f60;

    if (e->fC4 != NULL) {
        e->f2B0 = e->fC4->f08;
        D_800c76b0.f18284 = func_80031b80(e->f78, D_800c76b0.f18284);
    } else {
        e->f2B0 = NULL;
    }

    *(s32 *)((u8 *)e + 0x290) = arg1->f40;
    f44 = arg1->f44;
    *(s32 *)((u8 *)e + 4) = 0;
    e->f6C = 0x808080;
    e->fDC = -1;
    e->f294 = f44;
    p = D_8010bb00;
    key = ((D_800c76b0.f215F8 + 1) << 12) + (D_800c76b0.f215FA * 16);
    e->f364 = NULL;
    while (p[0] != -1) {
        if (p[0] == key && arg0 == p[1]) {
            e->f364 = &p[2];
            e->f08 = 1;
            break;
        }
        p += 4;
    }

    if (e->f08 == 1) {
        SubC4_8 *sub = e->fC4->f08;
        SubS0 *s0 = sub->f08;
        s32 i;
        Vtx10 *vp;

        sub->f04 = s0;
        if (e->fC0 != 0) {
            func_8000de9c(e->fC0, s0->f00, s0->f0E * 16);
        }
        i = s0->f0E;
        vp = s0->f00;
        while (--i != -1) {
            vp->r = 0xFF;
            vp->g = 0xFF;
            vp->b = 0xFF;
            vp->a = 0xFF;
            vp++;
        }
    }
}

void func_8004fc34(void) {

}

void func_8004fc3c(void) {

}

void func_8004fc44(void) {
    extern SysC76B0 D_800c76b0;

    u32 i;
    Entry4FC44 *p;
    u32 count;
    s32 off;

    count = D_8010bc34.count;
    if (count != 0) {
        off = D_800c76b0.val_18538 * 8 + 8;
        p = D_8010bc34.entries;
        i = 0;
        do {
            void *a1 = (u8 *)p + off;
            if (p->flags & 0x80) {
                func_8004fd1c(p, a1, p->flags & ~0x80);
            } else if (p->flags & 0x40) {
                func_8004fea4(p, a1, p->flags & ~0x40);
            }
            p++;
            i++;
        } while (i < count);
    }
}

void func_8004fd1c(AnimCtrl *arg0, s16 *arg1, s32 arg2) {
    switch (arg2) {
    case 0:
        *arg1 = arg0->f3 << 4;
        break;
    case 1:
        *arg1 = (arg0->f1 / arg0->f2) << 4;
        if (arg0->f1 != arg0->f3 * arg0->f2 - 1) {
            arg0->f1++;
        }
        break;
    case 2:
        *arg1 = (arg0->f1 / arg0->f2) << 4;
        arg0->f1++;
        if (arg0->f1 == arg0->f3 * arg0->f2) {
            arg0->f1 = 0;
        }
        break;
    case 3:
        *arg1 = (arg0->f1 / arg0->f2) << 4;
        arg0->f1++;
        if (arg0->f1 == arg0->f3 * arg0->f2) {
            arg0->f1 -= arg0->f2;
            arg0->f0 = 0x84;
        }
        break;
    case 4:
        arg0->f1--;
        *arg1 = (arg0->f1 / arg0->f2) << 4;
        if (arg0->f1 == 0) {
            arg0->f1 += arg0->f2;
            arg0->f0 = 0x83;
        }
        break;
    }
}
