/* Merged Pure-C TU: ovl01/game/ovl01_mod_134 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern f32 func_800482e0(f32);
extern f32 func_80048390(f32);

f32 func_8004842c(f32 arg0, f32 arg1) {
    f32 var_f2;

    if (arg0 == 0.0f) {
        if (arg1 > 0.0f) {
            return 0.0f;
        }
        return 3.1415927f;
    }
    var_f2 = func_800482e0(arg0 / arg1);
    if (arg1 < 0.0f) {
        if (arg0 < 0.0f) {
            var_f2 -= 3.1415927f;
        } else {
            var_f2 += 3.1415927f;
        }
    }
    return var_f2;
}

f32 func_800484dc(f32 arg0, f32 arg1) {
    f32 var_f2;

    if (arg0 == 0.0f) {
        if (arg1 > 0.0f) {
            return 0.0f;
        }
        return 3.1415927f;
    }
    var_f2 = func_80048390(arg0 / arg1);
    if (arg1 < 0.0f) {
        if (arg0 < 0.0f) {
            var_f2 -= 3.1415927f;
        } else {
            var_f2 += 3.1415927f;
        }
    }
    return var_f2;
}
