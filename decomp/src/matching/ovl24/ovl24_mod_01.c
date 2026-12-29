/* Merged Pure-C TU: ovl24/ovl24_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 ovl24_80161db0();
extern s32 func_800339dc();
extern s32 func_80089d54();
extern s32 ovl24_80161e1c();
s32 ovl24_80161d48(s32 arg0, s32 arg1, s32 arg2);

s32 ovl24_80161cf0(s32 arg0) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (4)));
    switch (temp_v1) {                              
    case 0:
        return ovl24_80161d48(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))));
    case 1:
        return ovl24_80161db0(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))));
    default:
        return 1;
    }
}

s32 ovl24_80161d48(s32 arg0, s32 arg1, s32 arg2) {
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    func_80089d54(arg0, arg1, arg2, 0x1000);
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0x80;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x44A);
    func_800339dc(arg0 + 0x208, 0, 0, 0,  (arg0 + 0x28));
    return ovl24_80161e1c(arg0);
}
