#include "common.h"

typedef struct {
    u8 pad0[0x199B8];
    s32 f199B8;
} GState;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x8];
    s32 f70;
    u8 pad74[0x12E];
    u8 f1A2;
    u8 pad1A3[0x12F];
    s16 f2D2;
} Work;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s32 vx, vy, vz;
} VECTOR;

extern void func_800667d4(VECTOR *, s32, s32, s32);
extern s16 func_80069f1c(VECTOR *, s32, s32, s32);
extern s32 func_8006a75c(s32);
extern void func_8008383c(s16, s32, s32, SVECTOR *);
extern GState D_800c76b0;
extern union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } s;
} D_80112708;
extern s32 D_8011270c;
extern s16 D_80112712;
extern s32 D_80112714;

s32 ovl14_80161cf0(Work *arg0, s32 arg1) {
    VECTOR pos;
    SVECTOR sv;
    s16 y;

    func_8008383c(arg0->f66, arg0->f70, arg1, &sv);
    pos.vx = arg0->f28 + sv.vx;
    pos.vy = arg0->f2C + sv.vy;
    pos.vz = arg0->f30 + sv.vz;
    if (func_8006a75c(arg0->f70) == 0) {
        func_800667d4(&pos, 0xA, 1 << arg0->f1A2, 0x200);
        return D_800c76b0.f199B8 != 0;
    }
    D_800c76b0.f199B8 = 0;
    y = func_80069f1c(&pos, 0, 0x600, 0);
    if (D_8011270c != 0) {
        y = D_80112712;
    }
    if (y < pos.vy) {
        arg0->f2D2 = y;
        return 1;
    }
    if (D_80112714 > D_80112708.l) {
        D_80112708.l = D_80112714;
    }
    if (pos.vy < D_80112708.l) {
        arg0->f2D2 = D_80112708.s.lo;
        return 1;
    }
    return 0;
}
