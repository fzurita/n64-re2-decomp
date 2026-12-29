/* Merged Pure-C TU: ovl02/ovl02_mod_06 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct { u8 *p; } PtrBox;

extern u8 *ovl02_D_8018571c[3];
extern u8 *ovl02_D_80185728[3];
extern PtrBox ovl02_D_80185734[3];
extern s32 ovl02_D_80185754;
extern s32 ovl02_D_80185760;
extern s32 ovl02_D_8018576c;
extern s32 ovl02_D_801857a0;
extern s32 ovl02_D_801857bc;
extern s32 ovl02_D_80185820;

extern void ovl02_8017df6c(s32);

void ovl02_8017ddb0(s32 arg0) {
    extern void ovl02_8017b5e8(u8 **);
    extern u8 *ovl02_D_80185710[3];

    s32 cc;
    u8 *tmp;

    if (ovl02_D_801857a0 == 3 && ovl02_D_801857bc) {
        ovl02_D_801857bc = 0;
    }

    for (cc = 0; cc < 3; cc++) {
        if (ovl02_D_8018576c == 3) {
            ovl02_D_80185734[cc].p = ovl02_D_80185728[cc];
        } else {
            if (!ovl02_D_801857bc) {
                tmp = ovl02_D_8018571c[cc];
                ovl02_D_8018571c[cc] = ovl02_D_80185710[cc];
                ovl02_D_80185710[cc] = tmp;
            }
            ovl02_D_80185734[cc].p = ovl02_D_80185710[cc];
        }
        if (ovl02_D_801857a0 == 2) {
            PtrBox *b = &ovl02_D_80185734[cc]; u8 *v = b->p; if (cc == 0) v += ovl02_D_80185754; else v += ovl02_D_80185760; b->p = v;
        }
    }

    ovl02_8017df6c(arg0);

    if (arg0 != 0) {
        if ((ovl02_D_801857a0 == 3 || ovl02_D_801857bc) && !ovl02_D_80185820) {
            if (ovl02_D_8018576c == 3) {
                ovl02_8017b5e8(ovl02_D_80185728);
            } else {
                ovl02_8017b5e8(ovl02_D_8018571c);
            }
        }
    }

    if (ovl02_D_801857a0 != 3) {
        ovl02_D_801857bc = !ovl02_D_801857bc;
    }
}

void ovl02_8017df4c(void) {
    extern s32 ovl02_8017b5e8();
    extern s32 ovl02_D_80185710;

    ovl02_8017b5e8(((s32)&ovl02_D_80185710));
}
