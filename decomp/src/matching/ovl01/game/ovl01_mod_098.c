/* Merged Pure-C TU: ovl01/game/ovl01_mod_098 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[8];
    s32 f08[8];
    u8 pad1[0x32];
    u16 f5a;
    u16 f5c;
    u8 pad2[0x11A];
} Part34d3c;
typedef struct {
    u8 pad0[0x14];
    s32 f14[8];
    u8 pad1[0x30];
    s16 f64;
    u16 f66;
    u8 pad2[0x1CC];
    Part34d3c *f234;
} Arg34d3c;
typedef struct {
    s32 pad0[8];
    s32 mat[8];
    s32 pad1[16];
} Stack34d3c;

extern s32 func_80040a14(s32);
extern s32 func_80040bb4(s32);
extern void func_800352c4(void *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_80040e58(s16 *, s32 *);
extern void func_800424ec(s32 *, s32 *, s32 *);

void func_80034bdc(VECTOR *arg0, VECTOR *arg1, SVECTOR *arg2) {
    s32 dx = arg1->vx - arg0->vx;
    s32 dz = arg1->vz - arg0->vz;
    s32 dy = arg0->vy - arg1->vy;
    s32 dist = func_80040bb4(dx * dx + dz * dz);

    if (dz != 0) {
        u32 m = dz & 0x80000000;
        s32 b = (m == 0);
        arg2->vy = (b << 11) + 0x400;
    }
    if (dx != 0) {
        s32 a = 0x1000 - func_80040a14((dz << 12) / dx);
        arg2->vy = (a - (((u32)dx >> 20) & 0x800)) & 0xFFF;
    }
    if (dy != 0) {
        u32 m = dy & 0x80000000;
        s32 b = (m == 0);
        arg2->vz = (b << 11) + 0xC00;
    }
    if (dist != 0) {
        arg2->vz = (0x1000 - func_80040a14((dy << 12) / dist)) & 0xFFF;
    }
}

void func_80034d3c(Arg34d3c *arg0) {
    Stack34d3c st;
    Part34d3c *p;
    Part34d3c *p1;
    s16 ang;

    p = arg0->f234;
    func_80040e58(&arg0->f64, arg0->f14);
    p1 = p;
    p += 9;
    func_800424ec(arg0->f14, p1->f08, st.mat);
    ang = arg0->f66 + p1->f5a;
    p1->f5c &= 0xFFF;
    func_800352c4(p, st.mat, 0x190, 0, 0x28, 4, 0, 0x190, 0, 0x18, 4, 0, ang);
}
