/* Merged Pure-C TU: ovl01/game/ovl01_mod_230 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 D_800c4ea0;
extern s32 D_8012bb00;
extern s32 D_8012bcc0;
extern s32 D_8012bcd8;

extern s32 func_80088764();
extern s32 func_80006d60();
extern s32 func_8000be60();
extern s32 func_8000db90();
extern s32 func_80088668();

void func_800888ec(s32 arg0, s32 arg1) {
    func_80088764(arg1, arg0);
}

void func_80088910(void) {
    func_8000be60(0x96, &D_8012bcc0, &D_8012bcd8, 8);
    func_80006d60(&D_8012bb00, 9, &func_80088668, 0, &D_800c4ea0, 0x3C);
    func_8000db90(&D_8012bb00);
}
