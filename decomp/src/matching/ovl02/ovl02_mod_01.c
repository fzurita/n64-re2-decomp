/* Merged Pure-C TU: ovl02/ovl02_mod_01 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 ovl02_D_80184b20;
extern s32 ovl02_D_80184b24;
extern s32 ovl02_D_80184b28;
extern s32 ovl02_D_80184ac0;
extern s32 ovl02_D_80184b2c;

extern void *ovl02_80180070();
extern s32 func_80004ee0();
extern s32 func_80007320();
extern s32 func_80004c9c();

void ovl02_8017b410(void) {
    ovl02_D_80184b20 = 0;
    ovl02_D_80184b28 = 0;
    ovl02_D_80184b24 = ovl02_80180070(0x1000);
}

void ovl02_8017b44c(s32 arg0) {
    if (*(s32 *)((s32)&ovl02_D_80184b28) == 0) {
        func_80007320(*(s32 *)((s32)&ovl02_D_80184b24), 0x1000);
        func_80004ee0(arg0, *(s32 *)((s32)&ovl02_D_80184b24), *(s32 *)((s32)&ovl02_D_80184b20), 0x1000, 0, ((s32)&ovl02_D_80184ac0));
        *(s32 *)((s32)&ovl02_D_80184b28) = 0x1000;
        *(s32 *)((s32)&ovl02_D_80184b20) += 0x1000;
    }
}

s32 ovl02_8017b4d4(s32 arg0) {
    *(s32 *)((s32)&ovl02_D_80184b2c) = func_80004c9c();
    ovl02_8017b44c(arg0);
    return arg0;
}
