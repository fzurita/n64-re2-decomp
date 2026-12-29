#include "common.h"

extern void func_800341f4(s32, s16, s16, s32);
extern s32 D_800eb290;
extern s8 ovl20_D_80167fc0;
extern s8 ovl20_D_80167fc1;
extern s16 ovl20_D_80167fc2;
extern s16 ovl20_D_80167fc4;
extern s16 ovl20_D_80167fc6;
extern s16 ovl20_D_80167fc8;
extern s8 ovl20_D_80167fca;
extern s8 ovl20_D_80167fcb;

void ovl20_80167b18(s32 arg0, s32 arg1) {
    s8 arr1[17] = { 16, 12, 48, 52, 53, 54, 55, 56, 57, 58, 59, 60, 63, -110, -109, -102, -98 };
    s8 arr2[13] = { 12, 1, 9, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26 };
    s16 old_x, old_y;
    s32 v;

    old_x = ovl20_D_80167fc6;
    old_y = ovl20_D_80167fc8;

    if (ovl20_D_80167fc0 > ovl20_D_80167fca) {
        ovl20_D_80167fc6 = -1;
    }
    if (ovl20_D_80167fc0 < ovl20_D_80167fca) {
        ovl20_D_80167fc6 = 1;
    }
    if (ovl20_D_80167fc1 > ovl20_D_80167fcb) {
        ovl20_D_80167fc8 = -1;
    }
    if (ovl20_D_80167fc1 < ovl20_D_80167fcb) {
        ovl20_D_80167fc8 = 1;
    }
    if (-ovl20_D_80167fc6 == old_x) {
        ovl20_D_80167fc2 = (ovl20_D_80167fc2 * 2) / 3;
    }
    if (-ovl20_D_80167fc8 == old_y) {
        ovl20_D_80167fc4 = (ovl20_D_80167fc4 * 2) / 3;
    }
    if (ovl20_D_80167fc0 == ovl20_D_80167fca) {
        v = ovl20_D_80167fc2;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            ovl20_D_80167fc0 = ovl20_D_80167fca;
            ovl20_D_80167fc6 = 0;
            ovl20_D_80167fc2 = 0;
        }
    }
    if (ovl20_D_80167fc1 == ovl20_D_80167fcb) {
        v = ovl20_D_80167fc4;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            ovl20_D_80167fc1 = ovl20_D_80167fcb;
            ovl20_D_80167fc8 = 0;
            ovl20_D_80167fc4 = 0;
        }
    }
    old_x = ovl20_D_80167fc0;
    old_y = ovl20_D_80167fc1;
    ovl20_D_80167fc2 += ovl20_D_80167fc6;
    ovl20_D_80167fc4 += ovl20_D_80167fc8;
    ovl20_D_80167fc0 += *((s8 *)&ovl20_D_80167fc2 + 1);
    ovl20_D_80167fc1 += *((s8 *)&ovl20_D_80167fc4 + 1);
    if (ovl20_D_80167fc0 > 3) {
        ovl20_D_80167fc0 = 3;
    }
    if (ovl20_D_80167fc0 < -3) {
        ovl20_D_80167fc0 = -3;
    }
    if (ovl20_D_80167fc1 > 15) {
        ovl20_D_80167fc1 = 15;
    }
    if (ovl20_D_80167fc1 < -15) {
        ovl20_D_80167fc1 = -15;
    }
    {
        s16 dx = ovl20_D_80167fc0 - old_x;
        s16 dy = ovl20_D_80167fc1 - old_y;
        func_800341f4(arg1, dy, dx, D_800eb290);
    }
}
