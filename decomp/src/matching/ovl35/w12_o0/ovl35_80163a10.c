#include "common.h"

typedef struct {
    u8 f00;
    u8 pad01[0xA];
    s8 f0B;
    u8 pad0C[8];
    u8 f14;
} SubWork;

typedef struct {
    u8 pad00[0x28];
    s32 f28[3];
    u8 pad34[0x23B];
    u8 f26F;
} PlayerWork;

typedef struct {
    u8 pad00[5];
    s8 f05;
    union {
        u16 half;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x5C];
    u16 f64;
    u16 f66;
    u8 pad68[0x178];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 pad1E6;
    u32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x1C];
    u32 *f214;
    u8 pad218[0x48];
    s16 f260;
    s16 f262;
    u8 pad264[0xB];
    u8 f26F;
    u8 pad270[0x1C];
    s32 f28C;
    s32 f290;
    u8 pad294[0x20];
    SubWork sub;
} EnemyWork;

typedef struct {
    u8 pad0[0x19A78];
    u16 f19A78;
} GState;

extern void func_80032b5c(EnemyWork *, s32);
extern s32 func_80032e74(EnemyWork *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80033648(EnemyWork *);
extern void func_800653d0(EnemyWork *, void *, s32, s32);
extern void func_80089d54(EnemyWork *, s32, s32, s32);
extern s32 ovl35_80165fb4(EnemyWork *, s32, s32, s32);
extern GState D_800c76b0;
extern PlayerWork D_800e1130;
extern u16 ovl35_D_801666e4[];

void ovl35_80163a10(EnemyWork *arg0, s32 arg1, s32 arg2) {
    SubWork *sub;
    PlayerWork *pl;
    s32 dist;
    s32 turn;

    sub = &arg0->sub;
    pl = &D_800e1130;
    if (sub->f00 != 0) {
        dist = arg0->f290 & 0x3FFFFFFF;
    } else {
        dist = arg0->f28C;
    }
    turn = func_80032e74(arg0, arg0->f260, arg0->f262, sub->f0B);
    switch (arg0->state.b.f06) {
        case 0:
            arg0->f1E8 = 0x03000F00;
            arg0->state.b.f06 = 1;
            arg0->f1E0 = 75;
            arg0->f1F4 = dist / 75;
            arg0->f1F6 = (func_80033604() & 0xF) + 31;
            sub->f0B = 24;
            arg0->f1E4 = 0;
            arg0->f1E2 = 0;
            arg0->f64 = 0;
        case 1:
            func_800653d0(arg0, pl->f28, 0, 0);
            arg0->f66 += turn;
            arg0->f64 = ovl35_D_801666e4[(arg0->f1F4 >> 1) & 7];
            arg0->f1E0 = 75;
            if (!(*arg0->f214 & 0x10000)) {
                arg0->f1E0 = 37;
            }
            func_80032b5c(arg0, 0);
            if (--arg0->f1F6 == 0) {
                arg0->state.half = 0x200;
                arg0->f1F6 = (func_80033604() & 0x1F) + 15;
                arg0->f64 = 0;
                arg0->f1E8 = 0xF00;
            }
            if (--arg0->f1F4 == 0) {
                arg0->f05 = 4;
                arg0->state.half = 0;
            }
            break;
        case 2:
            if (--arg0->f1F6 == 0 || dist < 3000) {
                arg0->state.half = 0x100;
                arg0->f1F6 = (func_80033604() & 0x1F) + 15;
                arg0->f1E8 = 0x03000F00;
            }
            break;
    }
    if (sub->f14 == 0 && !(D_800c76b0.f19A78 & 0x20)) {
        if (ovl35_80165fb4(arg0, 0, 0x73A, 0x180) != 0) {
            arg0->f26F |= 0x80;
            pl->f26F |= 0x80;
            arg0->f05 = 3;
            arg0->state.half = 0;
            D_800c76b0.f19A78 |= 0x20;
        }
    }
    func_80089d54(arg0, arg1, arg2, 0x100);
    func_80033648(arg0);
}
