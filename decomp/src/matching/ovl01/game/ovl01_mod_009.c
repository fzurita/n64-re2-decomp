/* Merged Pure-C TU: ovl01/game/ovl01_mod_011 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 D_800c76b0;

extern s32 func_8002616c();
extern s32 func_80026524();

void func_800282e8(void) {
    func_80026524();
    do {
        func_8002616c();
    } while (1);
}

s32 func_80028308(s32 arg0) {
    s32 var_v1;

    var_v1 = 0x1F;
    do {
        var_v1 -= 1;
    } while (var_v1 != -1);
    return arg0;
}

void func_80028328(void) {
    func_80028308(&D_800c76b0);
}
