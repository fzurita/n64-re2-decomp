#include "common.h"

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
    u32 f00;
    u8 pad04[0x24];
    VECTOR pos;
    u8 pad34[0x3C];
    s32 f70;
    u8 pad74[0x240];
    s8 f2B4;
    u8 pad2B5[7];
    s32 f2BC;
    u8 pad2C0[8];
    u16 f2C8;
    u8 pad2CA[6];
    u16 f2D0;
    s16 f2D2;
    u16 f2D4;
} Work;

typedef struct {
    u8 pad0[0x199B8];
    s32 f199B8;
} GState;

extern s32 func_8006a4d0(VECTOR *, s32, s32, s32);
extern s32 func_8006a75c(s32);
extern void func_8006a8f4(VECTOR *, s32, s32, VECTOR *);
extern void func_800837d0(s32, SVECTOR *, SVECTOR *);
extern GState D_800c76b0;
extern SVECTOR ovl16_D_80166f50;

void ovl16_80161e44(Work *arg0) {
    SVECTOR sp10 = ovl16_D_80166f50;
    VECTOR sp18;
    s8 dir;

    if (D_800c76b0.f199B8 != 0) {
        arg0->f2BC = D_800c76b0.f199B8;
        sp18.vx = arg0->pos.vx;
        sp18.vy = arg0->pos.vy;
        sp18.vz = arg0->pos.vz;
        func_8006a8f4(&arg0->pos, arg0->f2BC, arg0->f70, &sp18);
        dir = func_8006a4d0(&arg0->pos, arg0->f2BC, arg0->f70, 0);
        func_800837d0((s16)(dir << 10), &sp10, &sp10);
        arg0->f2D0 = (u16)sp18.vx + sp10.vx;
        arg0->f2D4 = (u16)sp18.vz + sp10.vz;
        arg0->f2C8 = (arg0->f2C8 & ~0x10) | 0x20;
    } else {
        arg0->f2D0 = arg0->pos.vx;
        arg0->f2D4 = arg0->pos.vz;
        switch (func_8006a75c(arg0->f70)) {
        case 1:
            if (arg0->pos.vy < arg0->f2D2) {
                dir = 1;
                arg0->f2D2 -= 0x898;
            } else {
                dir = 3;
                arg0->f2D2 += 0x898;
            }
            break;
        case 2:
            if (arg0->pos.vy < arg0->f2D2) {
                dir = 2;
                arg0->f2D2 -= 0x898;
            } else {
                dir = 0;
                arg0->f2D2 += 0x898;
            }
            break;
        }
        arg0->f2C8 = (arg0->f2C8 & ~0x20) | 0x10;
    }
    arg0->f2B4 = dir ^ 2;
    arg0->f00 |= 8;
}
