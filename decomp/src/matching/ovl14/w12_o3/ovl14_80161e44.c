#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } vx, vy, vz;
} VECTOR;

typedef struct {
    u8 pad0[0x199B8];
    s32 f199B8;
} GState;

typedef struct {
    u32 f00;
    u8 pad04[0x24];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } x;
    s32 y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x3C];
    s32 f70;
    u8 pad74[0x240];
    s8 f2B4;
    u8 pad2B5[0x7];
    s32 f2BC;
    u8 pad2C0[0x8];
    u16 f2C8;
    u8 pad2CA[0x6];
    u16 f2D0;
    s16 f2D2;
    u16 f2D4;
} Work;

extern s32 func_8006a4d0(void *, s32, s32, s32);
extern s32 func_8006a75c(s32);
extern void func_8006a8f4(void *, s32, s32, VECTOR *);
extern void func_800837d0(s16, SVECTOR *, SVECTOR *);
extern GState D_800c76b0;
extern SVECTOR ovl14_D_801686c0;

void ovl14_80161e44(Work *arg0) {
    SVECTOR sv = ovl14_D_801686c0;
    VECTOR pos;
    s8 dir;

    if (D_800c76b0.f199B8 != 0) {
        arg0->f2BC = D_800c76b0.f199B8;
        pos.vx.l = arg0->x.l;
        pos.vy.l = arg0->y;
        pos.vz.l = arg0->z.l;
        func_8006a8f4(&arg0->x.l, arg0->f2BC, arg0->f70, &pos);
        dir = func_8006a4d0(&arg0->x.l, arg0->f2BC, arg0->f70, 0);
        func_800837d0(dir << 10, &sv, &sv);
        arg0->f2D0 = pos.vx.s.lo + sv.vx;
        arg0->f2D4 = pos.vz.s.lo + sv.vz;
        arg0->f2C8 = (arg0->f2C8 & ~0x10) | 0x20;
    } else {
        arg0->f2D0 = arg0->x.s.lo;
        arg0->f2D4 = arg0->z.s.lo;
        switch (func_8006a75c(arg0->f70)) {
        case 1:
            if (arg0->y < arg0->f2D2) {
                dir = 1;
                arg0->f2D2 -= 2200;
            } else {
                dir = 3;
                arg0->f2D2 += 2200;
            }
            break;
        case 2:
            if (arg0->y < arg0->f2D2) {
                dir = 2;
                arg0->f2D2 -= 2200;
            } else {
                dir = 0;
                arg0->f2D2 += 2200;
            }
            break;
        }
        arg0->f2C8 = (arg0->f2C8 & ~0x20) | 0x10;
    }
    arg0->f2B4 = dir ^ 2;
    arg0->f00 |= 8;
}
