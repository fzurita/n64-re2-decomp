#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad00[0x66];
    s16 f66;
} Target;

typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x13C];
    s16 f170;
    s16 f172;
    u8 pad174[0x6C];
    SVECTOR f1E0;
    u32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x79];
    u8 f26F;
    u8 pad270[0x54];
    Target *f2C4;
    u16 f2C8;
    u8 pad2CA;
    u8 f2CB;
    u8 pad2CC[2];
    u8 f2CE;
    u8 pad2CF[7];
    s16 f2D6;
} EnemyWork;

extern void func_80032b5c(EnemyWork *, s32);
extern void func_80032ef4(EnemyWork *, s16, s32);
extern void func_800334c8(EnemyWork *, s32, s32, s32);
extern u32 func_80033604(void);
extern void func_80077d18(s32, EnemyWork *);
extern void func_800837d0(s32, SVECTOR *, SVECTOR *);
extern s32 func_8008a994(EnemyWork *, s32, s32, s32);
extern void ovl16_80162ba4(EnemyWork *, SVECTOR *, s32);
extern void ovl16_80165a84(EnemyWork *);
extern SVECTOR ovl16_D_801673e8[];

void ovl16_80166104(EnemyWork *arg0, s32 arg1, s32 arg2) {
    s32 pad[8];

    switch (arg0->f07) {
        case 0:
            arg0->f26F |= 0x80;
            func_80077d18(7, arg0);
            ovl16_80162ba4(arg0, &ovl16_D_801673e8[arg0->f2CB], 0);
            arg0->f1E0.vx = 50;
            arg0->f1E0.vz = 0;
            arg0->f1E0.vy = 0;
            func_800837d0(arg0->f2C4->f66, &arg0->f1E0, &arg0->f1E0);
            func_80032ef4(arg0, arg0->f2C4->f66 + 0x800, 0x80);
            arg0->f1F4 = func_80033604() & 0x11;
            arg0->f170 = -0x2A0;
            arg0->f172 = 0;
            arg0->f1E8 = 0x09000000;
            arg0->f07 = 1;
            arg0->f2C8 |= 2;
        case 1:
            arg0->f07 += func_8008a994(arg0, arg1, arg2, 0x1000);
            if (arg0->f2D6 >= -799) {
                arg0->f2D6 -= 40;
            }
            arg0->f2CE = 3;
            arg0->f28 += arg0->f1E0.vx;
            arg0->f30 += arg0->f1E0.vz;
            break;
        case 2:
            if (arg0->f1F2 < 0) {
                arg0->f07 = 0;
                arg0->f06++;
            } else {
                arg0->f1F4--;
                if (arg0->f1F4 <= 0) {
                    arg0->f1E8 = 0x10000300;
                    arg0->f1F4 = 0;
                    arg0->f07 = 3;
                }
            }
            break;
        case 3:
            arg0->f1F4++;
            if (arg0->f2D6 < -500) {
                arg0->f2D6 += 80;
            }
            func_800334c8(arg0, arg1, arg2, 0);
            if (func_8008a994(arg0, arg1, arg2, 0x400) != 0) {
                arg0->f2D6 = -500;
                arg0->f2CE = 3;
                arg0->f26F &= 0x7F;
                ovl16_80165a84(arg0);
            }
            func_80032b5c(arg0, 0);
            break;
    }
}
