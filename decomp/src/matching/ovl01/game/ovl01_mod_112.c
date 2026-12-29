/* Merged Pure-C TU: ovl01/game/ovl01_mod_112 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern f32 func_80048060(f32);

s32 func_80040bb4(s32 arg0) {
    f32 temp_f20;
    f64 var_f2;

    var_f2 = (f64) arg0;
    if (arg0 < 0) {
        var_f2 += 4294967296.0;
    }
    temp_f20 = (f32) var_f2;
    return (s32) (temp_f20 * func_80048060(temp_f20));
}

s32 func_80040c04(s32 arg0) {
    f32 temp_f20;
    f64 var_f2;

    var_f2 = (f64) arg0;
    if (arg0 < 0) {
        var_f2 += 4294967296.0;
    }
    temp_f20 = (f32) var_f2 * 0.00024414062f;
    return (s32) (temp_f20 * func_80048060(temp_f20) * 4096.0f);
}
