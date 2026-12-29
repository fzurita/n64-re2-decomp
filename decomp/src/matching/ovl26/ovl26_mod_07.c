/* Merged Pure-C TU: ovl26/ovl26_mod_07 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad00[5]; u8 f05; u8 f06;
    u8 pad07[0x255]; u8 f25C;
    u8 pad25D[0x11]; u8 f26E;
    u8 pad26F[0x6A]; u8 f2D9;
} Work;

extern void ovl26_8016561c(Work *);
extern void ovl26_80165770(Work *, s32, s32);
extern void ovl26_80166b98(Work *, u8, s32);
extern u8 func_80033604();
extern s32 ovl26_80165980();

void ovl26_80165810(Work *arg0) {
    extern void ovl26_801656c0(Work *);

    s32 s1;
    s32 s2;
    s32 f05;
    u8 rem;

    f05 = arg0->f05;
    if (arg0->f06 == 0) {
        ovl26_8016561c(arg0);
        rem = arg0->f26E % 3;
        arg0->f25C |= 1;
        if (rem != 0 || arg0->f2D9 != 0) {
            s1 = 12;
            s2 = 14;
        } else {
            s1 = 6;
            s2 = 9;
        }
        ovl26_80166b98(arg0, s1 - 1, 0);
        if (arg0->f26E < 3 || f05 == 6 || f05 == 8) {
            ovl26_80165770(arg0, s1, s2);
        }
    } else {
        ovl26_801656c0(arg0);
    }
}

void ovl26_80165908(void *arg0, s32 arg1, s32 arg2) {
    extern s32 ovl26_801656c0();

    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        ovl26_80165980(arg0, arg1, arg2);
        *(s8 *)((u8 *)arg0 + 0x2C1) = 0x46;
        *(u8 *)((u8 *)arg0 + 0x2C3) = (u8)((func_80033604() % 3U) | 0x80);
        return;
    }
    ovl26_801656c0(arg0);
}
