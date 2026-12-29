/* Merged Pure-C TU: ovl14/ovl14_mod_04 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct Work14 Work14;
struct Work14 {
    u8 pad0[4];
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    u32 f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x5A];
    Work14 *f250;
    u8 pad254[0x1B];
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x34];
    Work14 *f2C4;
    u16 f2C8;
    u8 pad2CA[4];
    s8 f2CE;
    s8 f2CF;
    u8 pad2D0[8];
    void *f2D8;
    u8 pad2DC[1];
    s8 f2DD;
    s16 f2DE;
    s16 f2E0;
};
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x234];
    s16 f19C74;
} GameState;
typedef struct {
    u32 f00;
} PlWork4;
typedef struct {
    u8 pad0[0x1A3C];
    u32 f1A3C;
    u8 pad1[0x234];
    s16 f1C74;
} GOff18;
typedef struct { s16 vx, vy, vz, pad; } SVECTOR_u1;
typedef struct { SVECTOR_u1 v[4]; } Svec4;
typedef struct { u8 pad0[0x19C74]; s16 unk_19C74; } GlobalC76B0;
typedef struct { u8 pad0[0x2CF]; u8 unk_2CF; u8 pad1[8]; s32 unk_2D8; } Work14_u1;

extern s32 D_800e1130;
extern PlWork4 D_800e1134;
extern SVECTOR ovl14_D_801687f4;
extern Svec4 ovl14_D_80168820;

extern void func_80032b5c(Work14 *, s32);
extern void func_80032dbc(Work14 *, s32, s32, s32);
extern s32 func_80033144(Work14 *, void *);
extern u32 func_80036be4(Work14 *, s32, s32, s32);
extern void func_80052bd0(s32, s32);
extern void func_80052d10(s32, s32, s32, s32);
extern void func_80059e00(s32, s32);
extern void func_80077d18(s32, Work14 *);
extern u32 func_8008a994(Work14 *, s32, s32, s32);
extern s32 ovl14_80168654(Work14 *);
extern void func_800837d0();
extern s32 ovl14_80168600();
void ovl14_801658cc(Work14_u1 *arg0);

void ovl14_801654b4(Work14 *arg0, s32 arg1, s32 arg2) {
    extern GameState D_800c76b0;

    SVECTOR vec = ovl14_D_801687f4;
    Work14 *p;
    u32 off18;
    u32 mask;

    switch (arg0->f06) {
    case 0:
        arg0->f1E0 = 0;
        arg0->f1E4 = 0;
        arg0->f1E2 = 0;
        arg0->f2DD = 0;
        arg0->f2DE = 0;
        arg0->f1F4 = 0;
        arg0->f2E0 = *((u16 *)arg0 + 0x17);
        if (arg0->f2C8 & 2) {
            arg0->f1E8 = 0x06000300;
            arg0->f06++;
        } else {
            arg0->f06 = 2;
            goto case_2;
        }
    case 1:
        arg0->f06 += func_8008a994(arg0, arg1, arg2, 0x10400);
        break;
    case 2:
    case_2:
        arg0->f2CE = 3;
        arg0->f2DD = -10;
        arg0->f2DE = 0;
        arg0->f2C8 &= ~2;
        func_80077d18(8, arg0);
        arg0->f06++;
    case 3:
        arg0->f06 += func_80036be4(arg0, 0x1F, 0, 0);
        func_80032dbc(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 6);
        break;
    case 4:
        arg0->f1E0 = 550;
        arg0->f1E2 = -245;
        arg0->f2DD = -8;
        arg0->f2DE = 35;
        arg0->f2C -= 0x72F;
        arg0->f2C8 |= 0x200;
        arg0->f06++;
    case 5:
        arg0->f06 += func_80036be4(arg0, 0x20, 0, 0);
        func_80032dbc(arg0, arg0->f2C4->f28, arg0->f2C4->f30, 0x20);
        if (arg0->f2C4->f26F == 0 && (u32)(*((u8 *)arg0 + 0x1E9) - 0xB) < 4U) {
            if ((u32)(ovl14_80168654(arg0) + 0xC7) < 0x38FU && arg0->f28C < 0x898U && arg0->f1F4 == 0) {
                arg0->f2D8 = ovl14_801658cc;
                arg0->f2CF = 0;
                arg0->f1F4 = 1;
                arg0->f2C4->f250 = arg0;
                func_80052bd0(10, 0);
                func_80052d10(22, 255, 50, 3);
                func_80052d10(12, 55, 40, 22);
                func_80059e00((arg0->f2C4->f1F2 >= 111) ? 100 : 80, 0);
                func_80077d18(10, arg0);
                p = arg0->f2C4;
                if (p->f1F2 < 0) {
                    p->f1F2 = -1;
                    off18 = 0x18000;
                    mask = 0x04000100;
                    {
                        GOff18 *g18;
                        D_800e1134.f00 = 0x03000000;
                        g18 = (GOff18 *)((u8 *)&D_800c76b0 + off18);
                        g18->f1A3C |= mask;
                        g18->f1C74 = (u8)func_80033144(arg0, &D_800e1130);
                    }
                } else {
                    if (p->f1F2 < 40) {
                        p->f1F2 = 40;
                    }
                    *(u32 *)&arg0->f2C4->f04 = 0x02020000;
                    arg0->f2C4->f05 += func_80033144(arg0, &D_800e1130);
                }
            }
        }
        break;
    case 6:
        arg0->f1E8 = 0x201C0000;
        if (arg0->f2E0 - 0x60F < arg0->f2C) {
            arg0->f2DD = -60;
            arg0->f1E2 = 0;
            arg0->f2DE = 0;
            arg0->f2C = arg0->f2E0;
            arg0->f2C8 &= ~0x200;
            arg0->f06++;
            goto case_7;
        }
        break;
    case 7:
    case_7:
        if (func_80036be4(arg0, 0x21, 0, 0) != 0) {
            *(u32 *)&arg0->f04 = 0x010F0000;
        }
        break;
    }

    arg0->f2C += arg0->f1E2;
    func_80032b5c(arg0, 0);
    arg0->f1E0 += arg0->f2DD;
    arg0->f1E2 += arg0->f2DE;
    if (arg0->f1E0 < 0) {
        arg0->f2DD = 0;
        arg0->f1E0 = 0;
    }

    if (((u32)arg0 << 1) & 1U) {
        u32 d0 = ((u32 *)arg0)[10];
        u32 d1 = ((u32 *)arg0)[11];
        u32 d2 = ((u32 *)arg0)[12];
        u32 d3 = ((u32 *)arg0)[13];
        off18 = arg0->f28C;
        mask = arg0->f1E8;
        ((u32 *)arg0)[30] = off18 ^ mask;
        ((u32 *)arg0)[20] = d0;
        ((u32 *)arg0)[21] = d1;
        ((u32 *)arg0)[22] = d2;
        ((u32 *)arg0)[23] = d3;
        return;
    }
}

static __inline__ void split_cse(s32 flag) { if (flag) { func_800837d0(); } }

void ovl14_801658cc(Work14_u1 *arg0) {
    extern GlobalC76B0 D_800c76b0;

    Svec4 sp20;
    sp20 = ovl14_D_80168820;
    if (!(arg0->unk_2CF & 1)) {
        s32 ang;
        if ((((u32)arg0 << 1) & 1U)) { arg0->unk_2CF = 0; }
        ang = (s16)(D_800c76b0.unk_19C74 * 0x800);
        func_800837d0(ang, &sp20.v[arg0->unk_2CF >> 1], &sp20.v[arg0->unk_2CF >> 1]);
        ovl14_80168600(&D_800e1130, 0, 2, 0x2400, 0, 0, &sp20.v[arg0->unk_2CF >> 1]);
    }
    arg0->unk_2CF += 1;
    if (arg0->unk_2CF == 7) {
        arg0->unk_2D8 = 0;
    }
}
