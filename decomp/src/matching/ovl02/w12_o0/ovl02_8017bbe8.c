#include "common.h"

typedef struct {
    u8 *Rdbfr;
    u32 pad04;
    u8 *Rdptr;
    u32 Bfr;
    s32 Incnt;
    u32 pad14;
    u8 *Rdmax;
} LayerData;

extern void ovl02_8017b7e8(void);
extern s32 ovl02_8017b8f4(void);
extern void ovl02_8017b9ec(void);
extern s32 ovl02_D_8018581c;
extern LayerData *ovl02_D_80186c94;

void ovl02_8017bbe8(s32 N) {
    s32 Incnt;

    ovl02_D_80186c94->Bfr <<= N;
    Incnt = ovl02_D_80186c94->Incnt -= N;

    if (Incnt <= 24) {
        if (ovl02_D_8018581c && (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax - 4)) {
            do {
                if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdmax) {
                    ovl02_8017b9ec();
                }
                ovl02_D_80186c94->Bfr |= ovl02_8017b8f4() << (24 - Incnt);
                Incnt += 8;
            } while (Incnt <= 24);
        } else if (ovl02_D_80186c94->Rdptr < ovl02_D_80186c94->Rdbfr + 2044) {
            do {
                ovl02_D_80186c94->Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
                Incnt += 8;
            } while (Incnt <= 24);
        } else {
            do {
                if (ovl02_D_80186c94->Rdptr >= ovl02_D_80186c94->Rdbfr + 2048) {
                    ovl02_8017b7e8();
                }
                ovl02_D_80186c94->Bfr |= *ovl02_D_80186c94->Rdptr++ << (24 - Incnt);
                Incnt += 8;
            } while (Incnt <= 24);
        }
        ovl02_D_80186c94->Incnt = Incnt;
    }
}
