/* Merged Pure-C TU: ovl01/game/ovl01_mod_248 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A3C];
    u32 f_19a3c;
    u8 pad1[0x1C];
    s32 f_19a5c;
} S_800c76b0;
typedef struct {
    u16 f0;
    u16 f2;
    u8 pad4[0x10E];
} S_112;
typedef struct {
    u8 pad_0[0x2];
    u16 f_0x2;
    u8 pad_end[0x10E];
} Elem9f47c;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} S_800c76b0_u1;

extern s32 D_800e90f8;
extern s32 D_80135c9c;
extern s32 D_800e8ce0;
extern volatile s32 D_801344c0;
extern volatile s32 D_801344c4;
extern volatile s32 D_801344c8;
extern s32 D_801344dc;
extern volatile s32 D_801344f8;
extern s32 D_80134500;
extern volatile s32 D_801344cc;
extern volatile s32 D_801344d0;
extern volatile s32 D_801344d4;
extern volatile s32 D_801344d8;
extern volatile s32 D_801344fc;
extern s32 D_80184b30[];
extern volatile u8 D_80184b38;
extern s32 D_80184b3c;

extern void func_80025d60(void);
extern void func_80052df4(void);
extern void func_800274e4(s32, s32);
extern void func_800274f8(s32, s32, s32, s32);
extern void func_80083780(void *, s32);
extern s32 func_800837ac(void *, s32);
extern void func_80006d30(void *, void *, s32);
extern void func_8000ec60(s32);
extern void func_8009ec1c(void *, s32);
extern void func_8009eee0(s32, s32);
extern s32 func_80180c10(void);
extern void func_8000cb60(void *, s32, s32);

void func_8009f320(s32 arg0) {
    extern S_800c76b0 D_800c76b0;
    extern volatile s32 D_801344b0;
    extern S_112 D_80134510[];
    extern s32 D_8018547c;

    s32 mask;
    s32 flag;
    s32 da = arg0, db = mask;

    mask = (D_800c76b0.f_19a5c < 0) ? 0x2000 : 0x1000;
    D_801344b0 = 0;
    while ((da ^= db, db ^= da, da ^= db, db ^= da, D_80134510[D_801344b0].f0 != arg0) || !(D_80134510[D_801344b0].f2 & mask)) {
        D_801344b0++;
        if (D_801344b0 >= D_80135c9c) {
            break;
        }
    }
    flag = (D_8018547c != 0 && (D_80134510[D_801344b0].f2 & 0x20));
    if (!flag) {
        D_8018547c = 0;
        D_800c76b0.f_19a3c = (D_800c76b0.f_19a3c | 0x200) & ~0x8000;
        func_80025d60();
        func_80052df4();
        D_800e90f8 = 1;
    }
}

void func_8009f47c(void) {
    extern S_800c76b0_u1 D_800c76b0;
    extern s32 D_801344b0;
    extern Elem9f47c D_80134510[];

    if (D_80134510[D_801344b0].f_0x2 & 1) {
        func_800274e4(0, 0);
    }
    if (D_80134510[D_801344b0].f_0x2 & 0x40) {
        func_800274e4(2, 0);
    }
    if (D_80134510[D_801344b0].f_0x2 & 0x80) {
        func_800274e4(2, 0xFFFF);
    }
    D_800c76b0.f19A3C &= ~0x8000;
    D_800c76b0.f19A3C &= ~0x200;
    if (func_800837ac(&D_800e8ce0, 0xC3) != 0) {
        func_80083780(&D_800e8ce0, 0xC3);
        func_800274f8(0x200, -0x1800, 7, 1);
    }
}

void func_8009f5b0(void) {
    extern volatile s32 D_801344f4;

    func_80006d30(&D_801344dc, &D_80134500, 1);
    D_801344c4 = D_801344c8 = 0;
    D_801344f4 = 0;
    D_801344f8 = 0;
    D_801344c0 = 3;
}

void func_8009f60c(void) {
    extern volatile s32 D_801344f4;
    extern volatile s32 D_8018547c;

    s32 state;

    D_801344c4 = D_801344c8;
    state = D_801344c4;
    switch (state) {
    case 0:
        D_801344d4 = 0;
        D_801344d8 = 0;
        break;
    case 1:
        while (D_801344f4 != 0) {
        }
        func_8009eee0(D_80184b30[D_80184b38 ^ 1], D_80184b30[D_80184b38]);
        D_801344cc = 0;
        D_801344c8 = 2;
        D_801344d4++;
        break;
    case 2:
        D_801344cc++;
        D_80184b38 ^= 1;
        func_8000ec60(D_80184b30[D_80184b38]);
        D_801344c8 = 3;
        break;
    case 3:
        D_801344cc = 0;
        if (D_801344d8 != 0) {
            if (func_80180c10() != 0) {
                D_8018547c = 1;
                D_801344d8 = 0;
            } else {
                if (!(D_801344d8 & 1)) {
                    D_801344d4++;
                }
                D_801344d8--;
            }
        } else {
            D_801344c8 = 4;
        }
        break;
    case 4:
        D_801344cc++;
        if (D_801344d0 != 0) {
            D_801344d0 = 0;
            D_801344fc = D_80184b38 ^ 1;
            func_8009ec1c(&D_80184b3c, D_80184b30[D_80184b38 ^ 1]);
            D_801344d4++;
            D_801344c8 = 1;
        }
        break;
    }
    D_801344f8++;
}

void func_8009f834(void) {
    extern volatile u32 D_801344f4;

    switch (D_801344f4) {
    case 1:
        func_8000cb60(&D_801344dc, 0, 0);
        D_801344f4 = 0;
        break;
    case 2:
        D_801344f4 = 0;
        break;
    case 4:
        D_801344f4 = 0;
        break;
    }
}
