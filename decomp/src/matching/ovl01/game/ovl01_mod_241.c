/* Merged Pure-C TU: ovl01/game/ovl01_mod_241 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
} S_8012bf98;
typedef struct {
    u8 f_0x0;
    u8 pad_1[3];
    u16 f_0x4;
    u16 f_0x6;
    u8 pad_8[4];
    u8 f_0xC;
    u8 f_0xD;
    u8 f_0xE;
    u8 f_0xF;
} MapEnt;
typedef struct {
    MapEnt *entries;
    u8 count;
    u8 flag;
    u8 pad[2];
} MapTab;
typedef struct {
    u8 pad_0[0xA];
    s16 f_0xA;
    u8 pad_C[0x1C];
} Spr92;
typedef struct {
    u8 pad_0[0x1A];
    u8 f_0x1A;
    u8 pad_1B[0xD];
    u8 f_0x28;
    u8 f_0x29;
    u8 pad_2A[0x2E];
    u16 f_0x58;
    u16 f_0x5A;
    u8 pad_5C[0x358A - 0x5C];
    u8 f_0x358A;
} S_8012bf98_u1;
typedef struct {
    u8 pad_0[0x204];
    s32 f_0x204;
    u8 pad_208[0x1A5C - 0x208];
    s32 f_0x1A5C;
    u8 pad_1A60[0x1A88 - 0x1A60];
    u8 f_0x1A88;
} S_800df6b0;
typedef struct {
    u8 pad_0[0x19A5C];
    s32 f_0x19A5C;
    u8 pad_19A60[0x215FA - 0x19A60];
    s16 f_0x215FA;
} S_800c76b0;
typedef struct {
    s16 x, y, w, h;
} S924bcRect;
typedef struct {
    u8 f00;
    s8 f01;
    u8 pad0[0x1A - 2];
    u8 f1a;
    u8 pad1[0x28 - 0x1B];
    s8 f28;
    s8 f29;
    u8 pad2[0x58 - 0x2A];
    s16 f58;
    s16 f5a;
    u8 pad3[0x358A - 0x5C];
    u8 f358a;
} S924bcBf98;
typedef struct {
    u8 pad[6];
    u16 f06;
} S924bcEntry;
typedef struct {
    u8 pad[0x18268];
    s32 unk18268;
} S_800c76b0_u3;

extern void (*D_8012fa18[])(void);
extern S_800df6b0 D_800df6b0;
extern u32 D_800e8d98[];
extern u32 D_800e8dac[];
extern u8 D_8012fa24[];
extern s32 D_8012f5a0;
extern u16 D_8012f8ec[];
extern u8 D_8012bf99;

extern s32 func_8009109c(void);
extern void func_80097fd0(void);
extern s32 func_80043988(s32, void *, s32, s32);
extern void func_800478ac(void *, u8, s32);
extern void func_800478b8(void *, u16, u16);
extern void func_80077adc(s32, s32);
extern s32 func_800837ac(void *, u32);
extern void func_80090ca0(void);
extern s32 func_80091a70(u32, u32);
extern void func_800274f8(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_800479c8(s32, void *, u32, s32);
extern void func_8004cd88(s32);
extern void func_8006c070(s32);
extern void func_80090e10(void);

s32 func_80091fcc(void) {
    extern S_8012bf98 D_8012bf98;

    s32 ret;

    D_8012fa18[D_8012bf98.f1]();
    func_80097fd0();
    ret = D_8012bf98.f2;
    if (ret == 0) {
        ret = func_8009109c();
    }
    return ret;
}

void func_8009202c(void) {
    extern u8 *D_800c52dc;
    extern S_800c76b0 D_800c76b0;
    extern S_8012bf98_u1 D_8012bf98;
    extern MapTab D_80130cb4[];

    Spr92 *spr = (Spr92 *)(D_800c52dc + 0x40800);
    S_8012bf98_u1 *m = &D_8012bf98;
    s16 col = 0x40;
    s32 sp10;
    MapEnt *tbl;
    s32 i, x, y;
    u32 *p98;

    if (m->f_0x29 != 0) {
        if (m->f_0x28 < 10) {
            func_80077adc(0x022B0000, 0);
            m->f_0x29 = 0;
        }
        m->f_0x28 -= 4;
    } else {
        if (m->f_0x28 >= 0x51) {
            m->f_0x29 = 1;
        }
        m->f_0x28 += 4;
    }

    spr = (Spr92 *)((u8 *)spr + 0x78);
    i = 2;
    y = 0x1A;
    x = 0x1EA;
    sp10 = func_80091a70(m->f_0x1A, D_8012fa24[m->f_0x358A]);
    tbl = D_80130cb4[m->f_0x1A].entries;
    do {
        y -= 5;
        x -= 0xF0;
        i--;
        func_800478b8(spr, x, y);
        D_800df6b0.f_0x204 = func_80043988(D_800df6b0.f_0x204, spr, 0, 0);
        spr++;
    } while (i != 0);

    i = D_80130cb4[m->f_0x1A].count;
    p98 = D_800e8d98;
    do {
        i--;
        func_800478b8(spr, tbl[i].f_0x4 + m->f_0x58, tbl[i].f_0x6 + m->f_0x5A);
        if (((u32)spr << 2) & 2U) { D_800df6b0.f_0x204 = 0; }
        if (m->f_0x1A == 2 && i == 0xE) {
            if (D_800c76b0.f_0x215FA == i) {
                if (func_800837ac(D_800e8dac, 8) != 0) {
                    if (func_800837ac(D_800e8dac, 0xC) != 0) {
                        func_800478ac(spr, tbl[0xE].f_0x0, 0x50);
                        col = 0x120;
                    } else {
                        func_800478ac(spr, tbl[0xE].f_0x0, 0x98);
                        col = 0x1A0;
                    }
                }
                if (func_800837ac(D_800e8dac, 9) != 0) {
                    if (func_800837ac(D_800e8dac, 0xB) != 0) {
                        func_800478ac(spr, tbl[i].f_0x0, 0x98);
                        col = 0x120;
                    } else {
                        func_800478ac(spr, tbl[i].f_0x0, 0x50);
                        col = 0x1A0;
                    }
                }
                goto draw;
            }
            if (func_800837ac(p98, 0x2C) != 0) {
                if (func_800837ac(D_800e8dac, 0xB) != 0) {
                    func_800478ac(spr, tbl[0xE].f_0x0, 0x98);
                    col = 0x180;
                    if (func_800837ac(D_800e8dac, 0xC) != 0) {
                        col = 0x80;
                    }
                } else {
                    func_800478ac(spr, tbl[0xE].f_0x0, 0x50);
                    col = 0x20;
                    if (func_800837ac(D_800e8dac, 0xC) != 0) {
                        col = 0x180;
                    }
                }
                goto draw;
            }
        } else {
            if (func_800837ac(D_800e8dac, tbl[i].f_0xD) != 0) {
                col = 0x120;
            } else {
                col = 0x80;
            }
            if (i == sp10) {
                if (m->f_0x29 != 0) {
                    if (func_800837ac(D_800e8dac, tbl[i].f_0xD) != 0) {
                        col = 0xC0;
                    } else {
                        col = 0x20;
                    }
                    goto draw;
                }
                col += 0x20;
                goto draw;
            }
            if (func_800837ac(&D_800e8dac[1], D_80130cb4[m->f_0x1A].flag) != 0) {
                if (func_800837ac(&D_800e8dac[-5], tbl[i].f_0xC) == 0) {
                    u8 mask;
                    if (D_800df6b0.f_0x1A88 & 1) {
                        mask = tbl[i].f_0xF;
                    } else {
                        mask = tbl[i].f_0xE;
                    }
                    if (((mask & 1) == 0 || (D_800df6b0.f_0x1A5C & 0x40000000)) &&
                        ((mask & 2) == 0 || !(D_800df6b0.f_0x1A5C & 0x40000000))) {
                        if (func_800837ac(D_800e8dac, tbl[i].f_0xD) != 0) {
                            col = 0xC0;
                        } else {
                            col = 0x20;
                        }
                        goto draw;
                    }
                } else {
                    goto draw;
                }
            } else if (func_800837ac(&D_800e8dac[-5], tbl[i].f_0xC) != 0) {
            draw:
                spr->f_0xA = col;
                D_800df6b0.f_0x204 = func_80043988(D_800df6b0.f_0x204, spr, 0, 0);
            }
        }
        if (((u32)spr << 1) & 1U) { spr->f_0xA = (s16)(((u32)i ^ 1)); *(s16 *)((u8 *)spr + 10) = 2; *(s16 *)((u8 *)spr + 10) = 3; }
        spr++;
    } while (i != 0);

    if (!(D_800c76b0.f_0x19A5C & 0x02000000)) {
        func_80090ca0();
    }
}

void func_800924bc(void) {
    extern s32 D_800c52dc;
    extern S924bcBf98 D_8012bf98;
    extern S924bcEntry D_80130cb4[];

    S924bcBf98 *p = &D_8012bf98;
    S924bcRect rect;
    u32 idx;

    p->f00 = 1;
    p->f29 = 1;
    p->f01 = 2;
    p->f58 = 0;
    p->f5a = 0;
    p->f28 = 10;
    switch (p->f358a) {
    case 0:
        p->f1a = 5;
        break;
    case 2:
        p->f1a = 5;
        break;
    case 3:
        p->f1a = 16;
        break;
    case 1:
    case 4:
        p->f1a = 3;
        break;
    }
    idx = D_8012f8ec[D_80130cb4[p->f1a].f06];
    func_800479c8((D_800c52dc + 0x44807) & ~7, &D_8012f5a0, idx, 1);
    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    func_80090e10();
    func_800274f8(0x200, -0x1800, 7, 1);
    do {
        func_8004cd88(1);
        func_80097fd0();
        func_8009202c();
    } while (func_8002767c(0) == 0);
    func_80077adc(0x04090000, 0);
    func_8006c070(1);
}

void func_80092608(void) {
    extern S_800c76b0_u3 D_800c76b0;

    if ((D_800c76b0.unk18268 & 0x6000) != 0) {
        func_80077adc(0x04050000, 0);
        D_8012bf99 = 0;
    }
}
