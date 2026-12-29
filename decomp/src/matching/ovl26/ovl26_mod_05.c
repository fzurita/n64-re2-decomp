/* Merged Pure-C TU: ovl26/ovl26_mod_05 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern u8 ovl26_D_80167230[];
extern void (*ovl26_D_80167344[])(void *, s32, s32);

extern s32 func_80033604();
extern s32 ovl26_80164e88();
extern s32 ovl26_80165310();
extern s32 ovl26_80166b98();
extern s32 func_800347b0();
extern s32 func_80035b84();
extern s32 ovl26_8016561c();
extern s32 ovl26_801656c0();

s32 ovl26_801653fc(s32 arg0, s32 arg1, s32 arg2) {
    ovl26_80164e88(arg0, arg1, arg2);
    (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0xC5;
    (*(s8 *)((s8 *)(arg0) + (0x2C3))) = (s8) (func_80033604() & 3);
    return ovl26_80165310(arg0, 7, 2);
}

void ovl26_80165444(void *arg0, s32 arg1, s32 arg2) {
    ovl26_80166b98(arg0, ovl26_D_80167230[func_80033604() & 0xF], 0xA);
    ovl26_80166b98(arg0, ovl26_D_80167230[func_80033604() & 0xF], 0xA);
    (*(s8 *)((s8 *)(arg0) + (0x2D8))) = 0xF;
    ovl26_80164e88(arg0, arg1, arg2);
}

s32 ovl26_801654e0(s32 arg0, s32 arg1, s32 arg2) {
    if (((*(u8 *)((s8 *)(arg0) + (6))) == 0) && ((*(u8 *)((s8 *)(arg0) + (0x2DB))) == 0)) {
        (*(u8 *)((s8 *)(arg0) + (0x2DB))) = 0x3CU;
        ovl26_80165310(arg0, 2, 6);
    }
    return ovl26_80164e88(arg0, arg1, arg2);
}

void ovl26_80165550(void *arg0, s32 arg1, s32 arg2) {
    ovl26_D_80167344[(s32)(*(u8 *)((s8 *)(arg0) + (5))) - 1](arg0, arg1, arg2);
    func_800347b0(arg0, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB)));
    func_80035b84(arg0);
}

void ovl26_801655bc(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ovl26_8016561c();
        if ((*(u8 *)((s8 *)(arg0) + (5))) != 1) {
            ovl26_80166b98(arg0, 0xA, 1);
        }
    } else {
        ovl26_801656c0(arg0);
    }
}
