/* Merged Pure-C TU: ovl26/ovl26_mod_04 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern u8 ovl26_D_80167230[];

extern s32 ovl26_80164e88();
extern s32 ovl26_80166b98();
extern s32 func_80033604();

s32 ovl26_80165278(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        if ((((u8)((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3)) != 0) || ((*(u8 *)((s8 *)(arg0) + (0x2D9))) != 0)) {
            ovl26_80166b98(arg0, 0xB, 2);
        } else {
            ovl26_80166b98(arg0, 5, 2);
        }
    }
    return ovl26_80164e88(arg0, arg1, arg2);
}

void ovl26_80165310(s32 arg0, s32 arg1, u32 arg2) {
    u32 var_s0;
    s32 temp_s2;

    var_s0 = 0;
    temp_s2 = func_80033604() & 7;
    if (arg2 != 0) {
        do {
            ovl26_80166b98(arg0, ovl26_D_80167230[temp_s2 + var_s0], arg1 & 0xFF);
            var_s0 += 1;
        } while (var_s0 < arg2);
    }
}

s32 ovl26_801653a0(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl26_80165310(arg0, 2, 6);
    }
    return ovl26_80164e88(arg0, arg1, arg2);
}
