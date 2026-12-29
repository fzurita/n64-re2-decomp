/* Merged Pure-C TU: ovl01/game/ovl01_mod_250 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x18498];
    s32 f18498;
    u8 pad1[0x199B4 - 0x1849C];
    s32 f199B4;
} Unk9be80;

extern Unk9be80 D_800c76b0;

extern s32 func_8009bf04();
extern s32 func_8009c0c4();

void func_8009be80(void) {
    D_800c76b0.f199B4 = 0;
    D_800c76b0.f18498 = 0;
}

s32 func_8009bea0(void *arg0) {
    func_8009bf04();
    return (*(s32 *)((s8 *)(arg0) + (4)));
}

void func_8009bec8(s32 arg0, s32 arg1) {
    func_8009bf04(arg0);
    (*(s32 *)((s8 *)(arg0) + (4))) = arg1;
    func_8009c0c4(arg0);
}
