/* Merged Pure-C TU: ovl01/game/ovl01_mod_080 (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern u8 D_800c56f4;
extern s32 D_800ea270;
extern s32 D_8010b6e4;
extern s32 D_8010b6f8;

void func_8002fc00(s32 arg0, s8 arg1, s32 arg2) {
    s32 var_v1;
    s8 *temp_v0;

    var_v1 = arg2 - 1;
    if (arg2 != 0) {
        do {
            temp_v0 = arg0 + var_v1;
            var_v1 -= 1;
            *temp_v0 = arg1;
        } while (var_v1 != -1);
    }
}

s32 func_8002fc24(s32 arg0) {
    s32 var_a0;

    if (D_800c56f4 != 0) {
        var_a0 = D_800ea270 + D_8010b6f8;
    } else {
        var_a0 = D_800ea270 + D_8010b6e4;
    }
    D_800ea270 += arg0;
    return var_a0;
}

void func_8002fc78(s32 arg0, s32 arg1) {
    func_8002fc24(arg1);
}

void func_8002fc94(void) {

}

void func_8002fc9c(s32 arg0, s32 arg1) {
    func_8002fc24(arg1);
}

void func_8002fcb8(void) {

}

s32 func_8002fcc0(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    return (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (4)))) + (0x2C))) - arg3;
}

void func_8002fcd0(void) {

}

s32 func_8002fcd8(void) {
    D_800ea270 = 0;
    return 0xF4240;
}

void func_8002fcec(void) {

}
