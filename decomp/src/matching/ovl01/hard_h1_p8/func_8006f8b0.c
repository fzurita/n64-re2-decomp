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
    u8 pad0[0x38];
    MATRIX f38;
    u8 pad58[0x120];
} S_part;

typedef struct {
    u8 pad0[0x14];
    MATRIX f14;
    u8 pad34[0x10];
    MATRIX f44;
    s16 f64;
    s16 f66;
    s16 f68;
    u8 pad6A[0x1CA];
    S_part *f234;
    u8 pad238[0x130];
} S_ent;

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
} S_cmd;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x30];
    s16 f64;
    s16 f66;
    s16 f68;
} S_f154;

typedef struct {
    u8 pad0[0x1C];
    S_cmd *f1C;
    u8 pad20[0x134];
    S_ent *f154;
} S_arg0;

typedef struct {
    u8 pad0[0x19D38];
    S_ent *arr[64];
} S_800c76b0;

extern void func_80040e58(SVECTOR *, MATRIX *);
extern void func_800424ec(MATRIX *, MATRIX *, MATRIX *);
extern void func_8004276c(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 func_800608c8(SVECTOR *, SVECTOR *);
extern S_800c76b0 D_800c76b0;
extern S_ent D_800e1130;
extern S_part *D_800e1364;
extern S_ent D_800e18f8[];
extern MATRIX D_800e9028;

s32 func_8006f8b0(S_arg0 *arg0) {
    MATRIX m1;
    MATRIX m2;
    SVECTOR sv;
    SVECTOR v;
    MATRIX *mp;
    S_cmd *cmd;
    S_ent *ent;
    SVECTOR *svp;
    u32 a1, a2;

    cmd = arg0->f1C;
    a1 = cmd->f2;
    a2 = cmd->f3;
    switch (a1 & 0xC0) {
    case 0x00:
        mp = &D_800e9028;
        break;
    case 0x40:
        if (a2 & 0x80) {
            ent = &D_800e1130;
            mp = &ent->f234[a2 & 0x7F].f38;
        } else {
            mp = &D_800e1130.f14;
        }
        break;
    case 0x80:
        if (a2 & 0x80) {
            ent = D_800c76b0.arr[a1 - 0x80];
            mp = &ent->f234[a2 & 0x7F].f38;
        } else {
            mp = &D_800c76b0.arr[a1 - 0x80]->f14;
        }
        break;
    case 0xC0:
        mp = &D_800e18f8[a1 - 0xC0].f44;
        break;
    }
    svp = &sv;
    {
        s32 x = cmd->f4;
        s32 y = cmd->f6;
        s32 z = cmd->f8;
        m1.t[0] = x;
        m1.t[1] = y;
        m1.t[2] = z;
        x = cmd->fA;
        y = cmd->fC;
        z = cmd->fE;
        sv.vx = x;
        sv.vy = y;
        sv.vz = z;
    }
    func_80040e58(svp, &m1);
    func_800424ec(mp, &m1, &m2);
    ent = arg0->f154;
    ent->f14.t[0] = m2.t[0];
    ent->f14.t[1] = m2.t[1];
    ent->f14.t[2] = m2.t[2];
    sv.vx = 1000;
    sv.vy = 0;
    sv.vz = 0;
    func_8004276c(&m2, svp, &v);
    func_800608c8(&v, svp);
    ent->f64 = sv.vx;
    ent->f66 = sv.vy;
    ent->f68 = sv.vz + 0x400;
    arg0->f1C = cmd + 1;
    return 1;
}
