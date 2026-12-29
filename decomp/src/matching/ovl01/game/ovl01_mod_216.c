/* Merged Pure-C TU: ovl01/game/ovl01_mod_223 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad1[0x7BB8];
    s16 f215F8;
    s16 f215FA;
    s16 f215FC;
} S_800c76b0;

extern S_800c76b0 D_800c76b0;
extern u8 D_800e9183;
extern u16 **D_8011c3b0[];

extern void func_80026910(u16);
extern void func_80026a88(void);

void func_80084420(void) {
    S_800c76b0 *g = &D_800c76b0;

    if (D_800e9183 != 2) {
        if (g->f19A3C & 0x20000000) {
            g->f19A3C &= ~0x20000000;
            return;
        }
        func_80026910(D_8011c3b0[g->f215F8][g->f215FA][g->f215FC]);
        func_80026a88();
    }
}

s32 func_800844cc(s32 arg0) {
    return ((arg0 & 0xFF) << 8) | ((u32) (arg0 << 0x10) >> 0x18);
}

s32 func_800844e4(u32 arg0) {
    return (arg0 << 0x18) | ((arg0 & 0xFF00) << 8) | ((arg0 >> 8) & 0xFF00) | (arg0 >> 0x18);
}
