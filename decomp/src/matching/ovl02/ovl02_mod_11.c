/* Merged Pure-C TU: ovl02/ovl02_mod_11 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s16 ovl02_D_801870a0[];
extern s16 *ovl02_D_801874a0;

extern s32 ovl02_8017fa90();
extern s32 ovl02_8017fcf0();

void ovl02_8017ff78(s32 arg0) {
    ovl02_8017fa90();
    ovl02_8017fa90(arg0 + 0x10);
    ovl02_8017fa90(arg0 + 0x20);
    ovl02_8017fa90(arg0 + 0x30);
    ovl02_8017fa90(arg0 + 0x40);
    ovl02_8017fa90(arg0 + 0x50);
    ovl02_8017fa90(arg0 + 0x60);
    ovl02_8017fa90(arg0 + 0x70);
    ovl02_8017fcf0(arg0);
    ovl02_8017fcf0(arg0 + 2);
    ovl02_8017fcf0(arg0 + 4);
    ovl02_8017fcf0(arg0 + 6);
    ovl02_8017fcf0(arg0 + 8);
    ovl02_8017fcf0(arg0 + 0xA);
    ovl02_8017fcf0(arg0 + 0xC);
    ovl02_8017fcf0(arg0 + 0xE);
}

void ovl02_80180014(void) {
    s32 i;

    ovl02_D_801874a0 = ovl02_D_801870a0;
    for (i = -0x200; i < 0x200; i++) {
        ovl02_D_801870a0[i] = (i < -0x100) ? -0x100 : (i >= 0x100) ? 0xFF : i;
    }
}
