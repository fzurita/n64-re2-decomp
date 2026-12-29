#include "common.h"

extern void func_800341f4(s32, s16, s16, s32);
extern s32 D_800eb290;
extern s8 ovl29_D_801697e0;
extern s8 ovl29_D_801697e1;
extern s16 ovl29_D_801697e2;
extern s16 ovl29_D_801697e4;
extern s16 ovl29_D_801697e6;
extern s16 ovl29_D_801697e8;
extern s8 ovl29_D_801697ea;
extern s8 ovl29_D_801697eb;

void ovl29_80168ee8(s32 arg0, s32 arg1) {
    s8 arr1[3] = { 2, 46, 54 };
    s8 arr2[15] = { 14, 23, 26, 28, 29, 30, 31, 32, 41, 42, 43, 44, 45, 46, 48 };
    s16 old_x, old_y;
    s32 v;

    old_x = ovl29_D_801697e6;
    old_y = ovl29_D_801697e8;

    if (ovl29_D_801697e0 > ovl29_D_801697ea) {
        ovl29_D_801697e6 = -1;
    }
    if (ovl29_D_801697e0 < ovl29_D_801697ea) {
        ovl29_D_801697e6 = 1;
    }
    if (ovl29_D_801697e1 > ovl29_D_801697eb) {
        ovl29_D_801697e8 = -1;
    }
    if (ovl29_D_801697e1 < ovl29_D_801697eb) {
        ovl29_D_801697e8 = 1;
    }
    if (-ovl29_D_801697e6 == old_x) {
        ovl29_D_801697e2 = (ovl29_D_801697e2 * 2) / 3;
    }
    if (-ovl29_D_801697e8 == old_y) {
        ovl29_D_801697e4 = (ovl29_D_801697e4 * 2) / 3;
    }
    if (ovl29_D_801697e0 == ovl29_D_801697ea) {
        v = ovl29_D_801697e2;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            ovl29_D_801697e0 = ovl29_D_801697ea;
            ovl29_D_801697e6 = 0;
            ovl29_D_801697e2 = 0;
        }
    }
    if (ovl29_D_801697e1 == ovl29_D_801697eb) {
        v = ovl29_D_801697e4;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            ovl29_D_801697e1 = ovl29_D_801697eb;
            ovl29_D_801697e8 = 0;
            ovl29_D_801697e4 = 0;
        }
    }
    old_x = ovl29_D_801697e0;
    old_y = ovl29_D_801697e1;
    ovl29_D_801697e2 += ovl29_D_801697e6;
    ovl29_D_801697e4 += ovl29_D_801697e8;
    ovl29_D_801697e0 += *((s8 *)&ovl29_D_801697e2 + 1);
    ovl29_D_801697e1 += *((s8 *)&ovl29_D_801697e4 + 1);
    if (ovl29_D_801697e0 > 8) {
        ovl29_D_801697e0 = 8;
    }
    if (ovl29_D_801697e0 < -8) {
        ovl29_D_801697e0 = -8;
    }
    if (ovl29_D_801697e1 > 8) {
        ovl29_D_801697e1 = 8;
    }
    if (ovl29_D_801697e1 < -8) {
        ovl29_D_801697e1 = -8;
    }
    { s16 dx = ovl29_D_801697e0 - old_x; s16 dy = ovl29_D_801697e1 - old_y; func_800341f4(arg1, dy, dx, D_800eb290); }
}
