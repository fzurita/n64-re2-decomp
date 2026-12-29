#include "common.h"

typedef struct {
    u8 raw[7];
} Chunk7;

typedef struct {
    u8 raw[15];
} Chunk15;

typedef union {
    s16 s;
    struct {
        s8 hi;
        s8 lo;
    } b;
} S16Split;

extern void func_800341f4(s32, s16, s16, s32);
extern s32 D_800eb290;
extern Chunk7 ovl28_D_80168e7c;
extern Chunk15 ovl28_D_80168d60;
extern s8 ovl28_D_80168f44;
extern s8 ovl28_D_80168f45;
extern S16Split ovl28_D_80168f46;
extern S16Split ovl28_D_80168f48;
extern s16 ovl28_D_80168f4a;
extern s16 ovl28_D_80168f4c;
extern s8 ovl28_D_80168f4e;
extern s8 ovl28_D_80168f4f;

void ovl28_8016841c(s32 arg0, s32 arg1) {
    s16 old_x = ovl28_D_80168f4a;
    s16 old_y = ovl28_D_80168f4c;
    Chunk7 c7 = ovl28_D_80168e7c;
    Chunk15 c15 = ovl28_D_80168d60;
    s32 v;
    s16 dx, dy;

    if (ovl28_D_80168f44 > ovl28_D_80168f4e) {
        ovl28_D_80168f4a = -1;
    }
    if (ovl28_D_80168f44 < ovl28_D_80168f4e) {
        ovl28_D_80168f4a = 1;
    }
    if (ovl28_D_80168f45 > ovl28_D_80168f4f) {
        ovl28_D_80168f4c = -1;
    }
    if (ovl28_D_80168f45 < ovl28_D_80168f4f) {
        ovl28_D_80168f4c = 1;
    }
    if (-ovl28_D_80168f4a == old_x) {
        ovl28_D_80168f46.s = (ovl28_D_80168f46.s * 2) / 3;
    }
    if (-ovl28_D_80168f4c == old_y) {
        ovl28_D_80168f48.s = (ovl28_D_80168f48.s * 2) / 3;
    }
    if (ovl28_D_80168f44 == ovl28_D_80168f4e) {
        v = ovl28_D_80168f46.s;
        if (v < 0) v = -v;
        if (v < 3) {
            ovl28_D_80168f44 = ovl28_D_80168f4e;
            ovl28_D_80168f4a = 0;
            ovl28_D_80168f46.s = 0;
        }
    }
    if (ovl28_D_80168f45 == ovl28_D_80168f4f) {
        v = ovl28_D_80168f48.s;
        if (v < 0) v = -v;
        if (v < 3) {
            ovl28_D_80168f45 = ovl28_D_80168f4f;
            ovl28_D_80168f4c = 0;
            ovl28_D_80168f48.s = 0;
        }
    }
    old_x = ovl28_D_80168f44;
    old_y = ovl28_D_80168f45;
    ovl28_D_80168f46.s += ovl28_D_80168f4a;
    ovl28_D_80168f48.s += ovl28_D_80168f4c;
    ovl28_D_80168f44 += ovl28_D_80168f46.b.lo;
    ovl28_D_80168f45 += ovl28_D_80168f48.b.lo;
    if (ovl28_D_80168f44 > 20) {
        ovl28_D_80168f44 = 20;
    }
    if (ovl28_D_80168f44 < -17) {
        ovl28_D_80168f44 = -17;
    }
    if (ovl28_D_80168f45 > 20) {
        ovl28_D_80168f45 = 20;
    }
    if (ovl28_D_80168f45 < -17) {
        ovl28_D_80168f45 = -17;
    }
    dx = ovl28_D_80168f44 - old_x;
    dy = ovl28_D_80168f45 - old_y;
    func_800341f4(arg1, dy, dx, D_800eb290);
}
