#include "common.h"

typedef struct {
    u8 pad0[0x41C];
    s32 MPEG2_Flag;
    s32 scalable_mode;
} LayerBase;

extern void *ovl02_80180070(s32);
extern void ovl02_80180014(void);

extern s32 ovl02_D_80185600[];
extern u8 *ovl02_D_80185710[3];
extern u8 *ovl02_D_8018571c[3];
extern u8 *ovl02_D_80185728[3];
extern u8 *ovl02_D_80185740;
extern s32 ovl02_D_80185744;
extern s32 ovl02_D_80185748;
extern s32 ovl02_D_8018574c;
extern s32 ovl02_D_80185750;
extern s32 ovl02_D_80185754;
extern s32 ovl02_D_80185758;
extern s32 ovl02_D_8018575c;
extern s32 ovl02_D_80185760;
extern s32 ovl02_D_80185764;
extern s32 ovl02_D_80185768;
extern s32 ovl02_D_80185788;
extern s32 ovl02_D_801857a0;
extern s32 ovl02_D_801857a8;
extern s32 ovl02_D_801857b8;
extern s32 ovl02_D_801857c4;
extern s32 ovl02_D_801857c8;
extern s32 ovl02_D_801857d4;
extern s32 ovl02_D_801857d8;
extern u8 *ovl02_D_801857f0[3];
extern u8 *ovl02_D_801857fc[3];
extern s16 *ovl02_D_80185808;
extern s32 ovl02_D_80185818;
extern LayerBase ovl02_D_80185824;

void ovl02_80181020(void) {
    s32 i;
    s32 cc;
    s32 size;

    do {
        ovl02_D_80185740 = (u8 *)ovl02_80180070(1024) + 384;
    } while (0);
    for (i = -384; i < 640; i++) {
        ovl02_D_80185740[i] = (i < 0) ? 0 : ((i > 255) ? 255 : i);
    }

    if (!ovl02_D_80185824.MPEG2_Flag) {
        ovl02_D_80185788 = 1;
        ovl02_D_801857b8 = 1;
        ovl02_D_801857a0 = 3;
        ovl02_D_801857a8 = 1;
        ovl02_D_8018575c = 1;
        ovl02_D_80185818 = 5;
    }

    ovl02_D_8018574c = (ovl02_D_80185744 + 15) / 16;
    ovl02_D_80185750 = (ovl02_D_80185824.MPEG2_Flag && !ovl02_D_80185788)
        ? 2 * ((ovl02_D_80185748 + 31) / 32)
        : (ovl02_D_80185748 + 15) / 16;

    ovl02_D_80185754 = 16 * ovl02_D_8018574c;
    ovl02_D_80185758 = 16 * ovl02_D_80185750;

    ovl02_D_80185760 = (ovl02_D_8018575c == 3) ? ovl02_D_80185754 : ovl02_D_80185754 >> 1;
    ovl02_D_80185764 = (ovl02_D_8018575c != 1) ? ovl02_D_80185758 : ovl02_D_80185758 >> 1;

    ovl02_D_80185768 = ovl02_D_80185600[ovl02_D_8018575c - 1];

    for (cc = 0; cc < 3; cc++) {
        if (cc == 0) {
            size = ovl02_D_80185754 * ovl02_D_80185758;
        } else {
            size = ovl02_D_80185760 * ovl02_D_80185764;
        }

        ovl02_D_80185710[cc] = (u8 *)ovl02_80180070(size);
        ovl02_D_8018571c[cc] = (u8 *)ovl02_80180070(size);
        ovl02_D_80185728[cc] = (u8 *)ovl02_80180070(size);

        if (ovl02_D_80185824.scalable_mode == 2) {
            ovl02_D_801857f0[cc] = (u8 *)ovl02_80180070(
                (ovl02_D_801857c4 * ovl02_D_801857c8) / (cc ? 4 : 1));
            ovl02_D_801857fc[cc] = (u8 *)ovl02_80180070(
                (ovl02_D_801857c4 * ovl02_D_801857c8) / (cc ? 4 : 1));
        }
    }

    if (ovl02_D_80185824.scalable_mode == 2) {
        ovl02_D_80185808 = (s16 *)ovl02_80180070(
            ovl02_D_801857c4 * ((ovl02_D_801857c8 * ovl02_D_801857d8) / ovl02_D_801857d4) * 2);
    }

    ovl02_80180014();
}
