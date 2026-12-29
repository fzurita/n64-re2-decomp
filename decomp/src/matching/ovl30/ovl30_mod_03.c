/* Merged Pure-C TU: ovl30/ovl30_mod_03 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x27C];
        u8 *f27C;
    } s18000;
} GameState;
typedef struct {
    u8 pad00[0x2A];
    s16 f2A;
    u8 pad2C[6];
    s16 f32;
} Player;
typedef struct {
    u32 f00;
    u8 pad04;
    s8 f05;
    u8 f06;
    u8 f07;
    u8 pad08[0x28 - 8];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x66 - 0x34];
    s16 f66;
    u8 pad68[0x1A2 - 0x68];
    s8 f1A2;
    u8 pad1A3[0x1AA - 0x1A3];
    u16 f1AA;
    u8 pad1AC[0x1E0 - 0x1AC];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0x206 - 0x1EC];
    s8 f206;
    s8 f207;
    u8 pad208[0x214 - 0x208];
    u32 *f214;
    u8 pad218[0x25E - 0x218];
    s16 f25E;
    s16 f260;
    s16 f262;
    u8 pad264[0x26F - 0x264];
    u8 f26F;
    u8 pad270[0x2B6 - 0x270];
    s16 f2B6;
    u8 pad2B8[0x2BD - 0x2B8];
    s8 f2BD;
    u8 pad2BE[0x2C7 - 0x2BE];
    u8 f2C7;
    u8 pad2C8[0x2CE - 0x2C8];
    s8 f2CE;
    s8 f2CF;
} Enemy30;
typedef struct {
    u8 pad0[0x19AAA];
    s16 unk19AAA;
    u8 pad1[6];
    s16 unk19AB2;
} S_800c76b0;

extern Player D_800e1130;
extern s8 ovl30_D_80167e4c[];
extern s8 ovl30_D_80167e58[];
extern s8 ovl30_D_80167ed1[];

extern void func_80032bd8(void *, s32, s32);
extern s32 func_80032d14(s16, s16, s16, s16);
extern u32 func_80033604(void);
extern void func_80033648(void *);
extern s32 func_80040bb4(s32);
extern void func_80052c6c(s32, s32, s32);
extern void func_80077d18(s32, void *);
extern s32 func_80089d54(void *, s32, s32, s32);
extern void ovl30_80163620(void *, s32);
extern void ovl30_80163824(void *);
extern void ovl30_80167374(void *, s32, u8);
extern s32 ovl30_801676cc(void *, s32);

void ovl30_8016489c(Enemy30 *arg0, s32 arg1, s32 arg2) {
    extern s32 func_8006568c(s32, s32);
    extern GameState D_800c76b0;

    s16 *p;
    s32 dx, dz;
    Player *pl = &D_800e1130;
    s8 *tbl;

    switch (arg0->f07) {
    case 0:
        arg0->f07 = 1;
        arg0->f1E8 = 0x0D000F00;
        tbl = ovl30_D_80167e4c;
        {
            s32 idx = tbl[func_8006568c(pl->f2A, pl->f32) & 0xFF];
            p = (s16 *)(*(u8 **)(D_800c76b0.s18000.f27C + 0x38) + idx * 0xC + 4);
        }
        arg0->f260 = (p[0] + p[2]) >> 1;
        arg0->f262 = (p[1] + p[3]) >> 1;
        dx = arg0->f260 - arg0->f28;
        dz = arg0->f262 - arg0->f30;
        arg0->f1E0 = func_80040bb4(dx * dx + dz * dz) / 22;
        arg0->f1E2 = -0x354;
        arg0->f1E4 = 0;
        arg0->f66 = arg0->f2B6 = func_80032d14(*(s16 *)((u8 *)arg0 + 0x2A), *(s16 *)((u8 *)arg0 + 0x32), arg0->f260, arg0->f262);
        arg0->f00 |= 4;
        /* fallthrough */
    case 1:
        func_80089d54(arg0, arg1, arg2, 0x100);
        if (*arg0->f214 & 0x10000) {
            arg0->f07 = 2;
            arg0->f207 = 0;
            func_80077d18(6, arg0);
        }
        break;
    case 2:
        func_80032bd8(arg0, arg0->f2B6 - arg0->f66, 0);
        if (arg0->f207 == 0) {
            if (func_80089d54(arg0, arg1, arg2, 0x100) != 0) {
                arg0->f207 = 1;
            }
        }
        {
            s16 v = arg0->f1E2 + 0x50;
            arg0->f1E2 = v;
            arg0->f1A2 = arg0->f2C / 1800;
            if (v >= 0x354 && arg0->f1E0 != 0) {
                arg0->f1E0 = 0;
                arg0->f00 &= ~0x40C;
                arg0->f66 = func_80032d14(*(s16 *)((u8 *)arg0 + 0x2A), *(s16 *)((u8 *)arg0 + 0x32), pl->f2A, pl->f32);
                arg0->f1AA &= 0xBBFF;
            }
        }
        if (arg0->f2C + 0xC8 >= arg0->f25E) {
            arg0->f07 = 3;
            arg0->f1E8 = 0x0E000300;
            arg0->f206 = 1;
            arg0->f2BD = 0;
            func_80089d54(arg0, arg1, arg2, 0x400);
            arg0->f28 = arg0->f260;
            arg0->f2C = arg0->f25E;
            arg0->f1A2 = 0;
            arg0->f207 = 0;
            arg0->f30 = arg0->f262;
            arg0->f26F &= 0x7F;
            arg0->f1AA &= 0xBBFF;
            func_80052c6c(8, 0x8C, 0);
        }
        break;
    case 3:
        if (func_80089d54(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f2BD = 0;
            arg0->f05 = 2;
            *(s16 *)((u8 *)arg0 + 6) = 0;
            arg0->f2C7 = 0x3C;
            if ((0x57EA >> (func_80033604() & 0xF)) & 1) {
                arg0->f2C7 += 0x3C;
            }
            ovl30_80163824(arg0);
        }
        func_80033648(arg0);
        if ((*arg0->f214 & 0x10000) && (arg0->f206 == 0) && (ovl30_801676cc(arg0, 0) != 0)) {
            arg0->f206 = 1;
            arg0->f207 = 3;
            func_80077d18(3, arg0);
            ovl30_80167374(&D_800e1130, 8, 0);
        }
        if (*arg0->f214 & 0x08000000) {
            arg0->f2CF = 0x1D;
            arg0->f2CE = 7;
        }
        ovl30_80163620(arg0, 0xE);
        if (arg0->f207 != 0) {
            ovl30_80167374(arg0, 0xE, 1);
            ovl30_80167374(arg0, 0x10, 1);
            arg0->f207--;
        }
        break;
    }
}

s8 ovl30_80164d04(void *arg0, s32 arg1) {
    extern s32 func_8006568c();
    extern S_800c76b0 D_800c76b0;

    s8 *var_a0;
    s32 temp_s0;
    s32 temp_v1;

    temp_s0 = func_8006568c(D_800c76b0.unk19AAA, D_800c76b0.unk19AB2) & 0xFF;
    temp_v1 = func_8006568c((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32)))) & 0xFF;
    if (arg1 == 0) {
        var_a0 = ovl30_D_80167e58;
    } else {
        var_a0 = ovl30_D_80167ed1;
    }
    return (var_a0 + (temp_v1 * 0xB))[temp_s0];
}
