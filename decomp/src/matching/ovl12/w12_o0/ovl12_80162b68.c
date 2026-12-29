#include "common.h"

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
} Target;

typedef struct {
    u8 f00;
    u8 pad01[0x16];
    u8 f17;
} SubWork;

typedef struct {
    u8 pad00[5];
    s8 f05;
    union {
        s16 half;
        struct {
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x18E];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x59];
    s16 f260;
    s16 f262;
    u8 pad264[0x50];
    SubWork sub;
    u8 f2CC;
} EnemyWork;

typedef struct {
    u8 pad0[0x38];
    s16 *f38;
} RoomData;

typedef struct {
    u8 pad0[0x1827C];
    RoomData *f1827C;
    u8 pad18280[0x1ABC];
    Target *f19D3C;
} GState;

extern void func_80032b5c(EnemyWork *, s32);
extern s32 func_80032e74(EnemyWork *, s32, s32, s32);
extern u32 func_80033604(void);
extern s32 func_80040bb4(s32);
extern s32 func_800653d0(EnemyWork *, s32, s32, s32);
extern u8 func_80065628(void);
extern void ovl12_80166528(EnemyWork *, s32, s32);
extern void ovl12_80166590(EnemyWork *, s16);
extern s32 ovl12_801665e8(EnemyWork *);
extern GState D_800c76b0;
extern Target D_800e1130;
extern u8 ovl12_D_80166c90[];

void ovl12_80162b68(EnemyWork *arg0) {
    SubWork *sub;
    Target *tgt;
    s32 res;
    s32 turn;
    s32 turn2;
    s32 dx;
    s32 dz;

    sub = &arg0->sub;
    if (*((u8 *)arg0 + 0x2C3) != 0) {
        tgt = D_800c76b0.f19D3C;
    } else {
        tgt = &D_800e1130;
    }
    if (sub->f17 != 0) {
        sub->f17--;
    }
    ovl12_80166528(arg0, 0x28, 0xF0);
    res = func_800653d0(arg0, 0, sub->f00, 1) & 0xFF;
    turn = func_80032e74(arg0, arg0->f260, arg0->f262, 0x40);
    turn2 = func_80032e74(arg0, tgt->f28, tgt->f2C, 0x80);
    if (arg0->f1F6 != 0) {
        turn = arg0->f206;
        arg0->f1F6--;
    } else if (arg0->f2CC >= 0x10) {
        arg0->f1F6 = 0x1E;
        if (turn != 0) {
            arg0->f206 = -turn;
        } else {
            arg0->f206 = -(turn2 >> 1);
        }
    }
    arg0->f66 += turn;
    func_80032b5c(arg0, 0);
    ovl12_80166590(arg0, turn);
    if (arg0->state.b.f07 == 0 ||
        (res == 1 && (dx = arg0->f28 - arg0->f260, dz = arg0->f30 - arg0->f262,
                      func_80040bb4(dx * dx + dz * dz) < 1000))) {
        arg0->state.b.f07 = 1;
        res = sub->f00;
        sub->f00 = func_80065628();
        if (res == sub->f00) {
            sub->f00 = res + 1;
        }
        sub->f00 = (s32)sub->f00 % *D_800c76b0.f1827C->f38;
    }
    if (sub->f17 == 0 && (ovl12_801665e8(arg0) != 0 || turn2 == 0)) {
        arg0->f05 = 3;
        arg0->state.half = 0;
        sub->f17 = ovl12_D_80166c90[func_80033604() & 7] + 0x1E;
    }
}
