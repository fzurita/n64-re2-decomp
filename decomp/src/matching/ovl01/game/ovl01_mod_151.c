/* Merged Pure-C TU: ovl01/game/ovl01_mod_151 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x1A40];
    u8 f1a40;
} S52f40;
typedef struct {
    u8 f0;
    u8 pad1[0x2D7];
    u8 f2D8;
    u8 f2D9;
    u8 pad2DA[4];
    u8 f2DE;
    u8 pad2DF[5];
    u8 buf[32];
} Kbd52ffc;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    u8 pad[6];
    s8 fE;
    s8 fF;
} Sub300;
typedef struct {
    u8 pad0[2];
    s8 f2;
    s8 f3;
    u8 pad1[0x2DA];
    s8 f2DE;
    u8 pad2[0x21];
    Sub300 f300;
    u8 pad3[0xF];
    s8 f31F;
} S53260;
typedef struct {
    u16 f0;
    u16 f2;
} S_c280;

extern S52f40 D_800df6b0;
extern u8 D_800e9182;
extern s32 D_8010bfa8;
extern s32 D_800b8c00;
extern S_c280 D_8010c280;

extern void func_80027650(s32);
extern void func_8004cd88(s32);
extern void func_8004cdd4(void);
extern void func_8004ce90(s32);
extern void func_8004cec4(s32);
extern void func_800540f0(void);
extern void func_8005497c(void);
extern s32 func_800532b4(void);
extern u8 func_80053994(u8);
extern void func_800539a0(s32, void *, s32 *);
extern void func_80053c4c(u32);

void func_80052f40(void) {
    func_8004ce90(0);
    func_80027650(0);
    D_8010bfa8 = (D_8010bfa8 << 1) | 1;
    while (1) {
        switch (D_800df6b0.f1a40 & 3) {
        case 0:
            func_800540f0();
            break;
        case 1:
            func_8005497c();
            break;
        default:
            goto done;
        }
        func_8004cd88(1);
    }
done:
    D_8010bfa8 <<= 1;
    func_8004cec4(0);
    D_800e9182 = 2;
    func_8004cdd4();
}

s32 func_80052ffc(u32 arg0, u32 arg1) {
    extern Kbd52ffc *D_8010d940;

    s32 sp10 = 0;
    Kbd52ffc *kbd = D_8010d940;

    if (func_800532b4() != 0) {
        kbd->f2DE = 1;
        if (kbd->f2D9 == 1) {
            kbd->f2D8 = 0;
            goto submit;
        }
        if (arg0 == 0) {
            switch (arg1) {
                case 0:
                    kbd->buf[kbd->f2D8] = kbd->f2D9;
                    if (kbd->f2D9 == 26) {
                        kbd->f2D8 = 1;
                        func_80053c4c('Y');
                        goto submit;
                    } else if (kbd->f2D9 == 15) {
                        kbd->f2D8 = 1;
                        func_80053c4c('N');
                        goto submit;
                    }
                    return 0;
                case 1:
                    kbd->buf[kbd->f2D8] = kbd->f2D9;
                    if (kbd->f2D9 == 2) {
                        kbd->f2D8 = 1;
                        func_80053c4c('A');
                        goto submit;
                    } else if (kbd->f2D9 == 3) {
                        kbd->f2D8 = 1;
                        func_80053c4c('B');
                        goto submit;
                    } else if (kbd->f2D9 == 4) {
                        kbd->f2D8 = 1;
                        func_80053c4c('C');
                        goto submit;
                    } else if (kbd->f2D9 == 5) {
                        kbd->f2D8 = 1;
                        func_80053c4c('D');
                        goto submit;
                    }
                    return 0;
                case 2:
                    kbd->f2D8 = 1;
                    goto submit;
                default:
                    return 0;
            }
        } else {
            switch (kbd->f2D9) {
                case 28:
                submit:
                    func_800539a0(0, &D_800b8c00, &sp10);
                    {
                        u32 i;
                        for (i = 0; i < kbd->f2D8; i++) {
                            kbd->buf[i] = func_80053994(kbd->buf[i]);
                        }
                        kbd->buf[i] = 0;
                        kbd->f2D8 = 0;
                    }
                    return 1;
                case 29:
                    if (kbd->f2D8 != 0) {
                        kbd->f0--;
                        kbd->f2D8--;
                        func_80053c4c(' ');
                    }
                    break;
                default:
                    if (kbd->f2D8 < arg0) {
                        if (arg1 != 0) {
                            func_80053c4c('*');
                        } else {
                            func_80053c4c(func_80053994(kbd->f2D9));
                        }
                        kbd->buf[kbd->f2D8] = kbd->f2D9;
                        kbd->f0++;
                        kbd->f2D8++;
                    }
                    break;
            }
        }
    }
    return 0;
}

void func_80053260(s8 arg0, s16 arg1, s16 arg2, s8 arg3) {
    extern S53260 *D_8010d940;

    S53260 *p = D_8010d940;
    Sub300 *q = &p->f300;
    u16 v2;

    q->fE = arg3;
    q->fF = arg0;
    p->f300.f0 = D_8010c280.f0 + 0x30;
    v2 = D_8010c280.f2;
    do {
        q->f4 = arg1;
        q->f6 = arg2;
    } while (0);
    q->f2 = v2 + 0x8E;
    p->f31F = arg0;
    p->f2 = 1;
    p->f3 = 0;
    p->f2DE = 0;
}
