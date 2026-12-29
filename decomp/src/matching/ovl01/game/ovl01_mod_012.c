/* Merged Pure-C TU: ovl01/game/ovl01_mod_012 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

void func_80028350(void *arg0) {
    s32 var_a1;
    s32 var_s0;
    s32 var_v1;

    var_s0 = 1;
    do { var_a1 = 1; } while (0);
    do {
        var_s0 -= 1;
        (*(s32 (**)(void *, s32))((s8 *)((*(s32 **)((s8 *)(arg0) + (4)))) + (0x24)))(arg0, var_a1);
        var_a1 = var_s0;
    } while (var_s0 > 0);
    var_v1 = 0x64;
    if ((*(s32 *)((s8 *)(arg0) + (0xC))) != 0) {
        var_v1 = 0xC8;
    }
    (*(s32 *)((s8 *)(arg0) + (0x10))) = var_v1;
}

void func_800283b0(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 **)((s8 *)(arg0) + (4)));
    if (temp_v0 != NULL) {
        (*(s32 (**)())((s8 *)(temp_v0) + (0x28)))();
    }
    (*(s32 **)((s8 *)(arg0) + (4))) = NULL;
    (*(s32 *)((s8 *)(arg0) + (0x10))) = 0;
}
