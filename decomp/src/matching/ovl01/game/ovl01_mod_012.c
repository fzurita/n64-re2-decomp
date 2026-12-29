/* Merged Pure-C TU: ovl01/game/ovl01_mod_014 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    u8 pad18[0x64];
    s32 f7c[4];
    s32 f8c[4];
    s32 f9c[4];
    u8 padac[0x68];
    s32 f114;
    u8 pad118[0x5c];
    s32 f174;
} S28450;
typedef struct { s32 f0, f4, f8, fc; s32 arr[16]; } Sub174;
typedef struct { void (*fn)(void); u8 pad[0x10]; s32 f14; s32 f18; } Err;
typedef struct { Err *err; u8 pad[0x170]; Sub174 *f174; } Ctx;

extern s32 func_8002d188();
extern s32 func_8002fc00();
extern s32 func_80030d68();
extern s32 func_800283b0();

void func_80028450(S28450 *arg0) {
    s32 temp_s0;
    s32 i;

    temp_s0 = arg0->f00;
    func_8002fc00(arg0, 0, 0x190);
    arg0->f0c = 1;
    arg0->f00 = temp_s0;
    func_80030d68(arg0);
    arg0->f08 = 0;
    arg0->f14 = 0;
    for (i = 3; i >= 0; i--) {
        arg0->f7c[i] = 0;
    }
    for (i = 0; i < 4; i++) {
        arg0->f8c[i] = 0;
        arg0->f9c[i] = 0;
    }
    arg0->f114 = 0;
    arg0->f174 = 0;
    func_8002d188(arg0);
    arg0->f10 = 0xC8;
}

void func_800284f4(void) {
    func_800283b0();
}

void func_80028510(Ctx *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0xFE) {
        arg0->f174->fc = arg2;
        return;
    }
    if ((u32)(arg1 - 0xE0) < 0x10U) {
        arg0->f174->arr[arg1 - 0xE0] = arg2;
        return;
    }
    arg0->err->f14 = 0x3C;
    arg0->err->f18 = arg1;
    arg0->err->fn();
}
