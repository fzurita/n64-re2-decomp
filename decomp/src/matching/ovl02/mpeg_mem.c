/* Merged Pure-C TU: ovl02/ovl02_mod_12 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 ovl02_D_80185464;
extern s32 ovl02_D_80185468;
extern s32 D_8010b6fc;

s32 mpeg_arena_alloc(s32 arg0) {
    extern s32 ovl02_D_80185460[];

    s32 ret;
    s32 var_a1;

    var_a1 = arg0;
    if (var_a1 & 0x3F) {
        var_a1 = (var_a1 + 0x40) & ~0xBF;
    }
    if ((u32)(var_a1 + ovl02_D_80185464) > 0x25800U) {
        ovl02_D_80185464 = 0;
        ovl02_D_80185468 += 1;
    }
    ret = ovl02_D_80185460[ovl02_D_80185468] + ovl02_D_80185464;
    ovl02_D_80185464 += var_a1;
    return ret;
}

void mpeg_arena_free_noop(void) {

}

void mpeg_arena_init(void) {
    extern s32 ovl02_D_80185460;

    u32 var_a2;
    u32 *var_a1;

    var_a2 = 0;
    var_a1 = (u32 *)&ovl02_D_80185460;
    ovl02_D_80185464 = 0;
    ovl02_D_80185468 = 0;
    ovl02_D_80185460 = D_8010b6fc;
    do {
        u32 v = *var_a1;
        u32 rem = v & 0x3F;
        if (rem != 0) {
            v += 0x40;
            v -= rem;
        }
        *var_a1 = v;
        var_a2 += 1;
        var_a1 += 1;
    } while (var_a2 < 1);
}
