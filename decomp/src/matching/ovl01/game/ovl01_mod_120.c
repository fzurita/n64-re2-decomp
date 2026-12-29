/* Merged Pure-C TU: ovl01/game/ovl01_mod_120 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern u16 D_80139a50[];
extern s32 D_80139a64;

void func_80042d60(u16 *arg0) {
    u16 *dst = D_80139a50;
    u16 *src = arg0;
    s32 i;
    for (i = 2; i != -1; i--) {
        u16 *d = dst;
        s32 j;
        u16 *s;
        for (j = 2, s = src; j != -1; j--) {
            *d++ = *s++;
        }
        dst += 3;
        src += 3;
    }
}

void func_80042dac(s32 arg0) {
    s32 *var_a0;
    s32 *var_a1;
    s32 temp_v0;
    s32 var_v1;

    var_a1 = &D_80139a64;
    var_v1 = 2;
    var_a0 = arg0 + 0x14;
    do {
        temp_v0 = *var_a0;
        var_a0 += 1;
        var_v1 -= 1;
        *var_a1 = temp_v0;
        var_a1 += 1;
    } while (var_v1 != -1);
}
