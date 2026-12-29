/* Merged Pure-C TU: ovl12/ovl12_mod_03 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 func_80032bd8();
extern s32 func_80089d54();
extern s32 ovl12_801668fc();
extern s32 ovl12_8016313c();

s32 ovl12_80163060(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_s1;

    func_80032bd8(arg0, 0, 0);
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
    var_s1 = ovl12_801668fc(arg0) == 1;
    if (((s16) (*(u16 *)((s8 *)(arg0) + (0x1E2))) >= 0) && (var_s1 == 0)) {
        var_s1 = -1;
    } else if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) != 0) {
        func_80089d54(arg0, arg1, arg2, 0x200);
    }
    return var_s1;
}

void ovl12_80163100(void *arg0) {
    if (ovl12_8016313c() != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2BA))) = 0;
    }
}
