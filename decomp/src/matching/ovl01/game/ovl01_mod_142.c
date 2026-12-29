/* Merged Pure-C TU: ovl01/game/ovl01_mod_142 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 func_8004a7f4();

s32 func_8004a7a0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return func_8004a7f4(arg0, arg1, (arg2 * 0x10) | arg3, (s32) &arg4);
}

s32 func_8004a7c8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 t1 = arg2 << 4;
    s32 t2 = arg3 | 0x200;
    return func_8004a7f4(arg0, arg1, t1 | t2, (s32) &arg4);
}
