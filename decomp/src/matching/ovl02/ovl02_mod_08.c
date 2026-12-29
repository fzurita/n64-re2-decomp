/* Merged Pure-C TU: ovl02/ovl02_mod_08 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

extern s32 ovl02_D_8018576c;
extern s8 *ovl02_D_80186c94;
extern s32 ovl02_D_80185780;

extern s32 ovl02_8017f3b4(void);
extern s32 ovl02_8017f430(void);
extern s32 ovl02_8017f4ac(void);
extern s32 ovl02_8017f4dc(void);
extern s32 ovl02_8017f540(void);
extern s32 ovl02_8017f5bc(void);
extern s32 ovl02_8017f658(void);
extern s32 ovl02_8017bbcc();
s32 ovl02_8017f370(void);

s32 ovl02_8017f260(void) {
    s32 ret;

    if (*(s32 *)(ovl02_D_80186c94 + 0x420) == 3) {
        ret = ovl02_8017f658();
    } else {
        switch (ovl02_D_8018576c) {
        case 1:
            if (*(s32 *)(ovl02_D_80186c94 + 0x42C) != 0) {
                ret = ovl02_8017f4dc();
            } else {
                ret = ovl02_8017f370();
            }
            break;
        case 2:
            if (*(s32 *)(ovl02_D_80186c94 + 0x42C) != 0) {
                ret = ovl02_8017f540();
            } else {
                ret = ovl02_8017f3b4();
            }
            break;
        case 3:
            if (*(s32 *)(ovl02_D_80186c94 + 0x42C) != 0) {
                ret = ovl02_8017f5bc();
            } else {
                ret = ovl02_8017f430();
            }
            break;
        case 4:
            ret = ovl02_8017f4ac();
            break;
        }
    }
    return ret;
}

s32 ovl02_8017f370(void) {
    if (ovl02_8017bbcc() != 0) {
        return 1;
    }
    if (ovl02_8017bbcc() != 0) {
        return 0x11;
    }
    ovl02_D_80185780 = 1;
    return 0x11;
}
