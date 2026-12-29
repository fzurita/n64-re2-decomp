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
    s32 x;
    s32 y;
    s32 z;
} VecS32;

typedef struct {
    u8 pad0[0x4C];
    u8 f4C[0x12C];
} Part653d0;

typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
    u8 pad34[0x176];
    u16 f1AA;
    u8 pad1AC[0x40];
    u8 f1EC;
    u8 pad1ED[3];
    u16 f1F0;
    u8 pad1F2[0x42];
    Part653d0 *f234;
    u8 pad238[0x25];
    u8 f25D;
    u8 pad25E[2];
    s16 f260;
    s16 f262;
} Ent653d0;

typedef struct {
    u32 f0;
    s16 v[2][2];
} Area653d0;

typedef struct {
    u8 pad0[0x38];
    Area653d0 *f38;
} Room653d0;

typedef struct {
    u8 pad0[0x1827C];
    Room653d0 *f1827C;
    u8 pad18280[8];
    Ent653d0 *f18288;
    u8 pad1828C[0x1A28];
    Part653d0 *f19CB4;
    u8 pad19CB8[0x25];
    u8 f19CDD;
} S_c76b0;

extern u8 func_8006568c(s16, s16);
extern void func_80065730(u32, u32, s16, s16);
extern s32 func_8006ab40(void *, void *, s32, s32);

extern S_c76b0 D_800c76b0;

s32 func_800653d0(Ent653d0 *arg0, VecS32 *arg1, u8 arg2, u8 arg3) {
    u32 r1, r2;
    s32 tx, tz;

    if ((arg0->f1EC & 0x7F) == 0) {
        arg0->f1EC |= 7;
    }
    arg0->f1EC--;
    if (!(arg0->f1EC & 0x80)) {
        arg0->f1F0 &= ~0x800;
        if (func_8006ab40(arg0->f234[arg0->f25D].f4C, D_800c76b0.f19CB4[D_800c76b0.f19CDD].f4C, 0x2000, 1) == 0) {
            arg0->f1F0 |= 0x800;
        }
    }
    if (arg0->f1AA & 0x1000) {
        arg0->f260 = arg1->x;
        arg0->f262 = arg1->z;
        return 2;
    }
    if (arg0->f1AA & 0x4000) {
        return 2;
    }
    if (arg0->f1EC & 0x80) {
        return 2;
    }
    r1 = func_8006568c(arg0->f2A, arg0->f32);
    if (arg1 != NULL) {
        tx = arg1->x;
        tz = arg1->z;
    }
    r2 = func_8006568c(tx, tz);
    if (r1 == 0xFF || r2 == 0xFF) {
        if (arg3 == 0) {
            return 0;
        }
    }
    if (arg3 != 0) {
        Area653d0 *a;
        s16 *p;
        r2 = arg2;
        a = &D_800c76b0.f1827C->f38[r2];
        p = &a->v[0][0];
        tx = (a->v[0][0] + p[2]) >> 1;
        tz = (p[1] + p[3]) >> 1;
    }
    if (r1 == r2) {
        arg0->f260 = tx;
        arg0->f262 = tz;
        return 1;
    }
    if (D_800c76b0.f18288->f1EC != 0) {
        return 2;
    }
    func_80065730(r1, r2, tx, tz);
    return 1;
}
