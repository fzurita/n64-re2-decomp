/* Merged Pure-C TU: ovl01/game/ovl01_mod_205 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { u8 unk0; u8 unk1; } Entry;
typedef struct {
    u8 f0;
    u8 f1;
    s8 f2;
    u8 f3;
    s16 f4;
    s16 f6;
} Entry8;
typedef struct {
    u8 pad0[0xC];
    u8 fC;
} S_184a8;
typedef struct {
    u8 pad0[0x184A8];
    S_184a8 *f_184a8;
} S_800c76b0;

extern Entry D_80119efc[];
extern s32 D_80119d84;
extern Entry8 D_80119ee4[3];
extern s32 D_800b9a68;
extern s32 D_800c52dc;
extern S_800c76b0 D_800c76b0;
extern u16 D_80116000[];
extern s32 D_80116070[];
extern u16 D_8011614c[];
extern s8 D_80119ea8;
extern s32 D_80119ecc;
extern s32 *D_8011a294;
extern u16 D_8011a378;
extern u8 D_80119e50[];
extern u8 D_80119e5c[];

extern s32 func_80040a14(s32);
extern void func_80078fc0(s8);
extern void func_80079194(s8);
extern void func_80079344(s8, s16, s16);
extern s16 func_80079418(s8, s32);
extern void func_80004cfc(s32, s32, s32, void *);
extern s8 func_800752dc(s32, s32, s32);
extern void func_80075608(s32, s32);

s32 func_800787dc(u8 arg0, s32 arg1) {
    u8 val = D_80119efc[arg0].unk0;
    u32 bits = arg1 & 7;
    if (bits < val) {
        return 1;
    }
    if (val == bits && (arg1 & 8)) {
        return 1;
    }
    return 0;
}

s32 func_80078824(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 dx = arg2 - arg0;
    s32 dy = arg3 - arg1;
    s32 ang;

    if (dx != 0) {
        ang = func_80040a14((dy << 0xC) / dx);
        if (dx < 0) {
            return (0x800 - ang) & 0xFFF;
        }
        return (0x1000 - ang) & 0xFFF;
    }
    if (dy <= 0) {
        return 0x400;
    }
    return 0xC00;
}

void func_800788ac(s32 arg0) {
    s32 i = 3;

    do {
        i--;
        if (arg0 != 0) {
            if (D_80119ee4[i].f0 == 5) {
                func_80079344(D_80119ee4[i].f2, D_80119ee4[i].f4, D_80119ee4[i].f4);
                if (D_80119d84 != 0) {
                    func_80078fc0(D_80119ee4[i].f2);
                }
                D_80119ee4[i].f0 = 1;
            }
        } else {
            if (D_80119ee4[i].f0 == 1 && func_80079418(D_80119ee4[i].f2, 0) != 0) {
                func_80079344(D_80119ee4[i].f2, 0, 0);
                func_80079194(D_80119ee4[i].f2);
                D_80119ee4[i].f0 = 5;
            }
        }
    } while (i != 0);
}

void func_8007898c(void) {
    s32 buf;
    s32 idx;

    buf = (D_800c52dc + 0x300F) & ~0xF;
    idx = D_800c76b0.f_184a8->fC;
    if (D_80119ea8 >= 0) {
        func_80075608(0, 1);
        D_80119ea8 = -1;
        D_80119ecc = buf;
    }
    do {
        func_80004cfc(D_80116000[idx], buf, 1, &D_800b9a68);
        D_80119ea8 = func_800752dc(D_8011614c[idx], 0, 1);
        D_8011a294 = &D_80116070[idx];
    } while (D_80119ea8 == -1);
    D_8011a378 = 1;
}

s32 func_80078ab8(s32 arg0) {
    s32 i;
    for (i = 0; D_80119e50[i] != 0xFF; i++) {
        if (D_80119e50[i] == arg0) {
            return 1;
        }
    }
    return 0;
}

s32 func_80078af8(s32 arg0) {
    s32 i;

    for (i = 0; D_80119e5c[i] != 0xFF; i++) {
        if (D_80119e5c[i] == arg0) {
            return 1;
        }
    }
    return 0;
}
