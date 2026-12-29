/* Merged Pure-C TU: ovl01/game/ovl01_mod_130 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern u8 D_800f0200[];
extern s32 D_800f0300;

f32 func_80048060(f32 arg0) {
    s32 sp0;
    f32 temp_f0;
    f32 temp_f12;

    temp_f12 = arg0 * 0.5f;
    sp0 = (((u32) (0x17C - (((*(u32 *) &(arg0)) >> 0x17) & 0xFF)) >> 1) << 0x17) | (D_800f0200[((*(u32 *) &(arg0)) >> 0x10) & 0xFF] << 0xF);
    if (temp_f12 == 0.0f) {
        sp0 = 0;
    }
    temp_f0 = (*(f32 *) &(sp0)) * (1.5f - ((*(f32 *) &(sp0)) * (*(f32 *) &(sp0)) * temp_f12));
    return (1.5f - (temp_f0 * temp_f0 * temp_f12)) * temp_f0;
}

f32 func_80048108(f32 arg0) {
    f32 acc = 0.0f;
    f32 ln10 = 2.302585f;

    if (arg0 < 0.0f) {
        return 0.0f;
    }
    while (arg0 > 10.0f) {
        arg0 /= 10.0f;
        acc += ln10;
    }
    while (arg0 < 1.0f) {
        arg0 *= 10.0f;
        acc -= ln10;
    }
    return acc + (*(f32 *)&((&D_800f0300)[(s32)(arg0 * 102.4f)]));
}
