/* Merged Pure-C TU: ovl01/game/ovl01_mod_133 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

f32 func_800482e0(f32 arg0) {
    extern f32 func_80048294(f32);
    extern f32 D_800f57ec[];

    f32 x;
    f32 scaled;
    s32 idx;
    f32 t;
    f32 t2;
    f32 frac;
    f32 v;
    f32 sgn;

    x = (arg0 < 0.0f) ? -arg0 : arg0;
    scaled = x * 20.0f;
    idx = (s32)scaled;
    if (idx >= 400) {
        return func_80048294(arg0);
    }
    t = D_800f57ec[idx];
    t2 = D_800f57ec[idx + 1];
    frac = scaled - (f32)idx;
    v = t + (t2 - t) * frac;
    sgn = 1.0f;
    if (arg0 < 0.0f) {
        sgn = -1.0f;
    }
    return sgn * v;
}

f32 func_80048390(f32 arg0) {
    extern f32 func_80048294();
    extern s32 D_800f57ec;

    f32 var_f0;
    f32 var_f2;
    s32 temp_f6;

    temp_f6 = (s32) (arg0 * 20.0f);
    var_f0 = (f32) temp_f6;
    if (var_f0 < 0.0f) {
        var_f0 = -var_f0;
    }
    temp_f6 = (s32) var_f0;
    if (temp_f6 >= 0x191) {
        return func_80048294();
    }
    var_f2 = 1.0f;
    if (arg0 < 0.0f) {
        var_f2 = -1.0f;
    }
    return var_f2 * (*(f32 *) &((&D_800f57ec)[temp_f6]));
}
