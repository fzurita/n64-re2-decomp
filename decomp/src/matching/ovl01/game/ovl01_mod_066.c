/* Merged Pure-C TU: ovl01/game/ovl01_mod_155 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x1825E];
    u16 f1825E;
    u8 pad18260[4];
    s32 f18264;
    u8 pad18268[0x1C];
    u8 *f18284;
    u8 pad18288[0x17B8];
    u8 f19A40;
    u8 pad19A41[0x1B];
    s32 f19A5C;
    u8 pad19A60[0x74F9];
    u8 f20F59;
    s8 f20F5A;
} Sys5497C;
typedef struct {
    u8 pad0[0x2D9];
    u8 f2D9;
    u8 pad2DA[0xA];
    u8 f2E4;
} Work5497C;
typedef struct {
    u8 pad0[0xE];
    u8 fE;
} S_800e9174;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u8 pad4[0x2D1];
    u8 f2D5;
    u8 pad2D6[2];
    u8 f2D8;
    u8 pad2D9;
    u8 f2DA;
    u8 f2DB;
    u8 f2DC;
    u8 f2DD;
    u8 pad2DE[0x22];
    u8 f300[0x16C][0x10];
} S_10d940;
typedef struct {
    u8 pad0[0x20F5B];
    u8 f20F5B;
    u8 pad20F5C[0x6A1];
    u8 f215FD;
} S_800c76b0;
typedef struct {
    u16 d[8];
} Entry16;
typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad1[0x20F58 - 0x18288];
    u8 f20f58;
    u8 f20f59;
    u8 pad2[1];
    u8 f20f5b;
} S550ecG;
typedef struct {
    u8 pad[0xE];
    u8 fe;
} S550ecE;
typedef struct {
    u8 pad[0x2DD];
    u8 f2dd;
} S550ecObj;

extern s32 D_800b8d70;
extern s32 D_800b8d8c;
extern s32 D_800b8dc4;
extern s32 D_800b8df0;
extern s32 D_800b8e18;
extern s32 D_800b8e30;
extern s32 D_800b8e38;
extern s32 D_800b8e6c;
extern s32 D_800b8e88;
extern s32 D_800b8eb0;
extern s32 D_800b8ecc;
extern s32 D_800e8ce0;
extern s32 D_8010da20;
extern s32 D_8010da24;
extern u8 D_8010da28;
extern u8 D_80139bee;
extern u8 D_80139bef;
extern u8 *D_800c52dc;
extern Entry16 D_8010c280[0x16C];
extern s32 D_8010d944;
extern s32 D_8010bfa8;

extern s32 func_80052ffc(s32, s32);
extern s32 func_8005360c(void);
extern void func_800539a0(s32, void *, s32 *);
extern void func_80053d38(void);
extern void func_80053d7c(s32);
extern void func_80053eb8(s32);
extern s32 func_80082308(void *, void *);
extern void func_80083758(void *, s32);
extern void func_80027148(s32);
extern void func_800479c8(void *, void *, s32, s32);
extern void func_8004cd88(s32);
extern s32 func_80053844(s32, s32, s32, s32);
extern void func_80054084(void *, void *);
extern void func_80077adc(s32, s32);
extern void func_8004cdd4(void);
extern void func_8004cec4(s32);
void func_80054f98(s32 arg0, s32 arg1);
void func_800550ec(s32 arg0);

void func_8005497c(void) {
    extern Sys5497C D_800c76b0;
    extern Work5497C *D_8010d940;

    Work5497C *w;
    s32 state;

    w = D_8010d940;
    if (func_8005360c() == 0) {
        switch (D_8010da28) {
        case 0:
            if (D_8010da24 != 0 && (D_800c76b0.f18264 & 0x1000)) {
                D_8010da20 = 1;
            }
            break;
        case 1:
            if (D_8010da24 != 0) {
                if (D_800c76b0.f1825E & 0xF0) {
                    D_8010da20 = 1;
                }
                if (D_800c76b0.f1825E & 0xF) {
                    D_8010da20 = 1;
                }
            }
            break;
        }
        if (D_8010da20 != 0) {
            D_80139bef = 0;
            D_80139bee = 0;
        }
        state = D_800c76b0.f20F59;
        switch (state) {
        case 0:
            D_8010d940 = (Work5497C *)D_800c76b0.f18284;
            w = D_8010d940;
            D_800c76b0.f18284 = (u8 *)w + 0x5320;
            if (D_800c76b0.f19A5C & 0x200) {
                func_80054f98(D_800c76b0.f19A40 >> 4, 0);
                func_800539a0(0, &D_800b8d70, &D_8010da24);
            } else {
                func_80054f98(D_800c76b0.f19A40 >> 4, 1);
            }
            D_8010da24 = 0;
            D_8010da20 = 0;
            if (D_800c76b0.f19A5C & 0x200) {
                D_800c76b0.f20F59 = 8;
                break;
            }
            D_800c76b0.f20F59 = 1;
            /* fallthrough */
        case 1:
            func_800539a0(1, &D_800b8d8c, &D_8010da24);
            if (D_8010da24 != 0) {
                D_800c76b0.f20F59 = 2;
            }
            break;
        case 2:
            D_80139bef = 0xC;
            func_800539a0(1, &D_800b8dc4, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f20F59 = 3;
            }
            break;
        case 3:
            D_80139bef = 2;
            func_800539a0(1, &D_800b8df0, &D_8010da24);
            if (D_8010da24 != 0) {
                D_800c76b0.f20F59 = 4;
            }
            break;
        case 4:
            D_80139bef = 3;
            func_800539a0(1, &D_800b8e18, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f20F59 = 5;
                D_800c76b0.f20F5A = 1;
            }
            break;
        case 5:
            if (func_80052ffc(8, 0) != 0) {
                D_800c76b0.f20F5A = 2;
                if (func_80082308(&w->f2E4, &D_800b8e30) == 0) {
                    D_800c76b0.f20F59 = 7;
                    func_80053d38();
                } else {
                    D_800c76b0.f20F59 = 6;
                }
            }
            break;
        case 6:
            D_80139bef = 4;
            func_800539a0(1, &D_800b8e38, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f20F59 = 4;
            }
            break;
        case 7:
            D_80139bef = 6;
            func_800539a0(1, &D_800b8e6c, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f19A5C |= 0x200;
                func_80083758(&D_800e8ce0, 0x5B);
                D_800c76b0.f20F59 = 0xC;
            }
            break;
        case 8:
            D_80139bef = 8;
            func_800539a0(1, &D_800b8e88, &D_8010da24);
            if (D_8010da24 != 0) {
                D_800c76b0.f20F59 = 9;
            }
            break;
        case 9:
            D_80139bef = 9;
            func_800539a0(1, &D_800b8eb0, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f20F59 = 0xA;
            }
            break;
        case 10:
            D_80139bee = 0xA;
            D_80139bef = 0xB;
            func_800539a0(1, &D_800b8ecc, &D_8010da24);
            if (D_8010da24 & D_8010da20) {
                D_800c76b0.f19A5C &= ~0x200;
                func_800550ec(1);
                return;
            }
            break;
        case 11:
            func_800550ec(1);
            return;
        case 12:
            func_800550ec(0);
            return;
        }
        if (w->f2D9 == 1) {
            w->f2D9 = 0;
            D_800c76b0.f20F59 = 0xB;
        }
    }
    if ((D_8010da20 & D_8010da24) || (state != D_800c76b0.f20F59)) {
        D_80139bef = 0;
        D_8010da24 = 0;
        D_8010da20 = 0;
        D_80139bee = 0;
    }
    func_80053d7c(1);
    func_80053eb8(0x16C);
}

void func_80054f98(s32 arg0, s32 arg1) {
    extern S_800c76b0 D_800c76b0;
    extern S_800e9174 D_800e9174;
    extern S_10d940 *D_8010d940;

    S_10d940 *p;
    u32 i;

    D_800e9174.fE = 0;
    p = D_8010d940;
    func_800479c8(D_800c52dc + 0x3B800, &D_8010d944, 0x14D4, 1);
    D_800e9174.fE = 0;
    func_80053d38();
    for (i = 0; i < 0x16C; i++) {
        func_80054084(p->f300[i], &D_8010c280[i]);
    }
    p->f2DA = 0x40;
    p->f2DB = 4;
    p->f3 = 0;
    p->f2 = 0;
    p->f2D5 = 0;
    p->f2D8 = 0;
    p->f2DC = 0;
    p->f2DD = D_800c76b0.f215FD;
    func_80027148(arg0);
    func_8004cd88(1);
    if (arg1 != 0) {
        func_80077adc(0x02060000, 0);
        D_800c76b0.f20F5B = 0;
        while (func_80053844(0xC, 0xA, 0xFC, 0x8B) != 0) {
            func_80053eb8(0x16C);
            func_8004cd88(1);
        }
    }
}

void func_800550ec(s32 arg0) {
    extern S550ecG D_800c76b0;
    extern S550ecE D_800e9174;
    extern S550ecObj *D_8010d940;

    S550ecObj *p = D_8010d940;

    if (arg0 != 0) {
        func_80077adc(0x02070000, 0);
        D_800c76b0.f20f5b = 1;
        while (func_80053844(0xC, 0xA, 0xFC, 0x8B) != 0) {
            func_8004cd88(1);
        }
    }
    D_800c76b0.f20f58 = 0;
    D_800c76b0.f20f59 = 0;
    D_800c76b0.f18284 -= 0x5320;
    func_80027148(p->f2dd);
    D_800e9174.fe = 2;
    D_8010bfa8 <<= 1;
    func_8004cec4(0);
    D_800e9174.fe = 2;
    func_8004cdd4();
}
