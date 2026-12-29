#include "common.h"

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;

typedef struct {
    u8 pad0[0x28];
    VECTOR pos;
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
    u8 pad0[0x199B8];
    s32 f199B8;
} GState;

extern void func_800667d4(VECTOR *, s32, s32, s32);
extern s32 func_80069f1c(VECTOR *, s32, s32, s32);
extern s32 func_8006a75c(s32);
extern void func_8008383c(s16, s32, s32, SVECTOR *);
extern GState D_800c76b0;
extern s32 D_80112708;
extern s32 D_8011270c;
extern s16 D_80112712;
extern s32 D_80112714;

s32 ovl16_80161cf0(Work *arg0, s32 arg1) {
    VECTOR sp10;
    SVECTOR sp20;
    s16 y;

    func_8008383c(arg0->f66, arg0->f70, arg1, &sp20);
    sp10.vx = arg0->pos.vx + sp20.vx;
    sp10.vy = arg0->pos.vy + sp20.vy;
    sp10.vz = arg0->pos.vz + sp20.vz;
    if (func_8006a75c(arg0->f70) == 0) {
        func_800667d4(&sp10, 0xA, 1 << arg0->f1A2, 0x200);
        return D_800c76b0.f199B8 != 0;
    }
    D_800c76b0.f199B8 = 0;
    y = func_80069f1c(&sp10, 0, 0x600, 0);
    if (D_8011270c != 0) {
        y = D_80112712;
    }
    if (y < sp10.vy) {
        arg0->f2D2 = y;
        return 1;
    }
    if (D_80112714 > D_80112708) {
        D_80112708 = D_80112714;
    }
    if (sp10.vy < D_80112708) {
        arg0->f2D2 = D_80112708;
        return 1;
    }
    return 0;
}
