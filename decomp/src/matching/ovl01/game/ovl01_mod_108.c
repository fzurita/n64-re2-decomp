/* Merged Pure-C TU: ovl01/game/ovl01_mod_110 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

extern f32 func_800482e0(f32);
extern f32 func_80047d70(f32, f32);

s32 func_80040a14(s32 arg0) {
    return (s32) (func_800482e0((f32) arg0 * 0.00024414062f) * 651.8986f);
}

s32 func_80040a58(s32 arg0, s32 arg1) {
    return (s32) (func_80047d70((f32) arg0 * 0.00024414062f, (f32) arg1 * 0.00024414062f) * 651.8986f);
}
