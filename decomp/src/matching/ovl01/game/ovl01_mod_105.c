/* Merged Pure-C TU: ovl01/game/ovl01_mod_239 (18 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect4s;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19a5c;
} S8c970Glob;
typedef struct {
    s16 x, y, w, h;
} RECT;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} S_800c76b0;
typedef struct {
    u8 pad[0x19A5C];
    s32 f19a5c;
} G800c76b0;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect8cc1c;
typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} S8ccbc;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} ItemSlot;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x7DB8];
    ItemSlot items[256];
} GlobalC76B0;
typedef struct {
    u8 pad0[8];
    u8 f08;
} Global12BF98;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} InvSlot;
typedef struct {
    u8 pad0[0x21818];
    InvSlot f21818[16];
} GlobalC76B0_u7;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09[0x23];
    s16 f2C;
} GlobalBF98;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Item8d00c;
typedef struct {
    u8 pad[0x21818];
    Item8d00c items[16];
} G800c76b0_u8;
typedef struct {
    u8 pad[8];
    u8 f8;
    u8 f9;
    u8 fa;
} S8012bf98;
typedef struct {
    s32 f0;
    u8 *f4;
} S8012ffa8;
typedef struct { u8 f0; u8 f1; u8 f2; u8 f3; } Inv8d090;
typedef struct { u8 pad0[0x21818]; Inv8d090 f21818[16]; } S_800c76b0_u9;
typedef struct { u8 f0; u8 pad1[3]; u8 *f4; } Item8d090;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S_item;
typedef struct {
    u8 pad0[0x21818];
    S_item items[16];
} S_800c76b0_u10;
typedef struct {
    u8 pad0[0xC];
    u8 fC;
    u8 fD;
    u8 padE[0xE];
    s8 f1C;
    s8 f1D;
    u8 pad1E[2];
    s8 f20;
    s8 f21;
} S_8012bf98;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
} Slot4;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x21818 - 0x19A60];
    Slot4 f21818[12];
} GlobalC76B0_u12;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[0xA];
    u8 f0C;
    u8 pad0D[0x26 - 0xD];
    u8 f26;
    u8 f27;
} S_12bf98;
typedef struct {
    u8 pad0[0x5C];
    s16 f5C;
    s16 pad5E;
    s16 f60;
} S_1302d0;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
} GlobalC76B0_u15;
typedef struct {
    u8 f00;
    s8 f01;
    s8 f02;
    s8 f03;
    s8 f04;
    s8 f05;
    s8 f06;
    s8 f07;
    u8 pad08[4];
    s8 f0C;
    u8 pad0D;
    u8 f0E;
    u8 pad0F[7];
    u8 f16;
} Global12BF98_u15;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} Item4;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
    u8 pad19A40[0x7A48];
    u8 f21488;
    u8 pad21489[0x38F];
    Item4 inv[11];
} GlobalC76B0_u16;
typedef struct {
    u8 pad0;
    s8 f1;
    u8 f2;
    u8 f3;
    s8 f4;
    u8 pad5[7];
    u8 fC;
    u8 fD;
    u8 padE;
    u8 fF;
    u8 pad10[6];
    u8 f16;
    u8 pad17[0x31];
    u16 f48;
} Menu8D;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot8def4;
typedef struct {
    u8 pad0[0x19C70];
    u16 f19C70;
    s16 f19C72;
    u8 pad19C74[0xA];
    s16 f19C7E;
    u8 pad19C80[0xB4];
    s16 f19D34;
    u8 pad19D36[0x7768];
    u16 f2149E;
    u8 pad214A0[0x12C];
    u16 f215CC;
    u8 pad215CE[0x24A];
    Slot8def4 slots[10];
} S_c76b0;
typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
} S_fe288;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 fB;
    u8 fC;
    u8 padD[9];
    u8 f16;
    u8 pad17[0x4B];
    s8 f62;
    u8 pad63[0x3525];
    s16 f3588;
} S_bf98;

extern s32 D_8012f530;
extern s32 D_8012f54c;
extern s32 D_800e8b58;
extern s32 D_8012bebc;
extern u8 D_8012bfa0;
extern s32 D_800b9ecc;
extern u16 D_8012bec0[];
extern s32 D_800e8d98[];
extern S_1302d0 D_801302d0;
extern u8 D_8012bf99;
extern s32 (*D_8012f914[])(void);
extern s32 D_800c52dc;
extern u8 D_8013a380;
extern s32 D_800e1114;
extern S_fe288 D_800fe288;

extern u32 func_8008c4b8(s32);
extern void func_8008c6c8(s32);
extern void func_8008c314(u32, s32, s32, s32);
extern s32 func_8008c51c(s32);
extern void func_8008c568(void);
extern s32 func_80004cfc(u16, s32, s32, void *);
extern void func_800274f8(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_80043620(void);
extern void func_8004cd88(s32);
extern void func_8006c070(s32);
extern s32 func_8008c3a0(void);
extern void func_80096d90(void);
extern s32 func_80085398();
extern void func_80077adc(s32, s32);
extern void func_80083758(void *, s32);
extern void func_80083780(void *, s32);
extern void func_8008e278(void);
extern void func_8008f0a8(void);
extern void func_80097364(s32, s32);
extern void func_80097578(u8);
extern void func_8004ac04(u32, u32, s32, s32);
void func_8008c970(u32 arg0, s32 arg1);
void func_8008def4(void);

void func_8008c8a8(s32 arg0, s32 arg1, s32 arg2) {
    u32 temp_s0 = func_8008c4b8(0);
    if ((u32)(arg0 - 0xE) < 6U) {
        func_8008c6c8(1);
        func_8008c314(0U, arg0, arg1, 1);
        func_8008c970(0, arg2);
        func_8008c314(1U, arg0, arg1, 2);
        func_8008c970(1, arg2 + 0x4B0);
    } else {
        func_8008c314(temp_s0, arg0, arg1, 0);
        func_8008c970((temp_s0 >> 1) + temp_s0, arg2);
    }
}

void func_8008c970(u32 arg0, s32 arg1) {
    extern void func_80047b74(void *, Rect4s *, s32, u32);
    extern S8c970Glob D_800c76b0;

    Rect4s rect;

    if (D_800c76b0.f19a5c & 0x8000) {
        rect.w = 40;
        rect.h = 30;
        rect.x = (arg0 % 3) * 40;
        rect.y = (arg0 / 3) * 30;
        func_80047b74(&D_8012f530, &rect, arg1, arg0);
    }
}

void func_8008ca0c(u32 arg0, u32 arg1, u8 *arg2) {
    extern void func_80047b74(void *, RECT *, void *);
    extern S_800c76b0 D_800c76b0;

    RECT r;

    if (D_800c76b0.f19A5C & 0x8000) {
        r.w = 40;
        r.h = 30;
        r.x = (arg0 % 3) * 40;
        r.y = (arg0 / 3) * 30;
        func_80047b74(&D_8012f54c, &r, arg2);
        if (arg1 - 14 < 6) {
            r.x = ((arg0 + 1) % 3) * 40;
            r.y = ((arg0 + 1) / 3) * 30;
            func_80047b74(&D_8012f54c, &r, arg2);
            func_80047b74(&D_8012f54c, &r, arg2 + 0x19320);
        }
    }
}

void func_8008cb48(u32 arg0, u32 arg1) {
    extern void func_80047cc8(void *, RECT *, u32, u32);
    extern S_800c76b0 D_800c76b0;

    RECT r;

    if (D_800c76b0.f19A5C & 0x8000) {
        r.w = 40;
        r.h = 30;
        r.x = (arg0 % 3U) * 40;
        r.y = (arg0 / 3U) * 30;
        func_80047cc8(&D_8012f530, &r, ((arg1 % 3U) * 40) & 0xFFF8, ((arg1 / 3U) * 30) & 0xFFFE);
    }
}

void func_8008cc1c(u32 arg0) {
    extern void func_80047cc8(void *, Rect8cc1c *, u32, u32);
    extern G800c76b0 D_800c76b0;

    Rect8cc1c r;
    if (D_800c76b0.f19a5c & 0x8000) {
        r.x = 0x50;
        r.y = 0;
        r.w = 0x28;
        r.h = 0x1E;
        {
            u32 x = ((arg0 % 3) * 0x28) & 0xFFF8;
            u32 y = ((arg0 / 3) * 0x1E) & 0xFFFE;
            func_80047cc8(&D_8012f530, &r, x, y);
        }
    }
}

void func_8008ccbc(s32 arg0) {
    S8ccbc s;
    s.a = 0x1C0;
    s.b = 0x100;
    s.c = 0x40;
    s.d = 0x100;
}

s32 func_8008cce4(s32 arg0) {
    extern s32 func_800837ac(void *, s32);
    extern GlobalC76B0 D_800c76b0;
    extern Global12BF98 D_8012bf98;

    if (D_8012bebc != 0) {
        return 1;
    }
    if (arg0 == 18 && func_800837ac(&D_800e8b58, 18) != 0) {
        D_800c76b0.f19A5C |= 0x800000;
    }
    if (arg0 == 15 && D_800c76b0.items[D_8012bf98.f08].f1 == 0xFF) {
        D_800c76b0.f19A5C |= 0x800000;
        return 1;
    }
    if (arg0 == 17 && D_800c76b0.items[D_8012bf98.f08].f1 == 0xFF) {
        D_800c76b0.f19A5C |= 0x800000;
        return 1;
    }
    if (D_8012bf98.f08 != 0x80) {
        if (func_800837ac(&D_800e8b58, arg0) != 0) {
            return 1;
        }
    }
    if (arg0 == 14) {
        if (D_8012bf98.f08 != 0x80) {
            if (D_800c76b0.items[D_8012bf98.f08].f1 >= 5) {
                return 1;
            }
        }
        return 0;
    }
    if (D_8012bf98.f08 != 0x80) {
        if (D_800c76b0.items[D_8012bf98.f08].f1 != 0) {
            return 1;
        }
    }
    return 0;
}

s32 func_8008cea0(s32 arg0, s32 arg1) {
    extern s32 func_800837ac(void *, s32);
    extern void func_8008c33c(u32, u32);
    extern GlobalC76B0_u7 D_800c76b0;
    extern GlobalBF98 D_8012bf98;

    u32 idx = D_8012bf98.f08;
    u32 cur = D_800c76b0.f21818[idx].f1;

    if (func_800837ac(&D_800e8b58, arg0) != 0) {
        return 1;
    }
    if (cur != 0xFF) {
        if (arg0 == 15 || arg0 == 19 || arg0 == 18) {
            D_8012bf98.f2C++;
            if (D_8012bf98.f2C < 8) {
                return 1;
            }
            D_8012bf98.f2C = 0;
            if (cur == 0) {
                return 0;
            }
            cur--;
            func_8008c33c(idx, cur);
        }
        if (arg0 == 16) {
            D_8012bf98.f2C++;
            if (D_8012bf98.f2C < 8) {
                return 1;
            }
            D_8012bf98.f2C = 0;
            if (cur == 0) {
                return 0;
            }
            cur--;
            func_8008c33c(idx, cur);
        }
        if (arg0 == 14) {
            if (arg1 != 0) {
                cur -= 4;
            } else {
                cur--;
            }
            func_8008c33c(idx, cur);
            return 1;
        }
        if (cur == 0) {
            return 0;
        }
        func_8008c33c(idx, cur - 1);
    }
    return 1;
}

u32 func_8008d00c(void) {
    extern G800c76b0_u8 D_800c76b0;
    extern S8012bf98 D_8012bf98;
    extern S8012ffa8 D_8012ffa8[];

    s32 res = func_8008c51c(*D_8012ffa8[D_800c76b0.items[D_8012bf98.f8].f0].f4);
    if (D_8012bf98.fa == 0x11) {
        return 0;
    }
    return ~(u32)res >> 31;
}

void func_8008d090(void) {
    extern void func_8008c33c(s32, s32);
    extern S_800c76b0_u9 D_800c76b0;
    extern Item8d090 D_8012ffa8[];

    Item8d090 *tbl = D_8012ffa8;
    S_800c76b0_u9 *g = &D_800c76b0;
    Item8d090 *item = &tbl[g->f21818[D_8012bfa0].f0];
    u32 amt = item->f0;
    s32 slot = func_8008c51c(*item->f4);
    if (amt < g->f21818[slot].f1) {
        g->f21818[slot].f1 -= amt;
    } else {
        amt = g->f21818[slot].f1;
        g->f21818[slot].f0 = 0;
        func_8008c568();
    }
    func_8008c33c(D_8012bfa0, D_800c76b0.f21818[D_8012bfa0].f1 + amt);
}

void func_8008d160(s32 arg0) {
    extern S_800c76b0_u10 D_800c76b0;
    extern S_8012bf98 D_8012bf98;

    S_8012bf98 *p = &D_8012bf98;
    u8 flag;
    u32 a, b;

    if (arg0 != 0) {
        a = p->fD;
        flag = D_800c76b0.items[a].f2;
        if (p->fC & 1) {
            if (flag != 0) {
                p->f1C = -2;
            } else if (p->fD & 1) {
                p->f1C = 0;
            } else {
                p->f1C = -4;
            }
        } else {
            if (flag != 0) {
                p->f1C = 2;
            } else if (p->fD & 1) {
                p->f1C = 4;
            } else {
                p->f1C = 0;
            }
        }
        b = p->fC;
        do { a = p->fD; } while (0);
        p->f1D = ((a >> 1) - (b >> 1)) * 3;
    } else {
        flag = D_800c76b0.items[p->fC].f2;
        if (p->fC & 1) {
            if (flag != 0) {
                if (p->fD & 1) {
                    p->f20 = -2;
                } else {
                    p->f20 = 2;
                }
            } else {
                if (p->fD & 1) {
                    p->f20 = 0;
                } else {
                    p->f20 = 4;
                }
            }
        } else {
            if (flag != 0) {
                if (p->fD & 1) {
                    p->f20 = -2;
                } else {
                    p->f20 = 2;
                }
            } else {
                if (p->fD & 1) {
                    p->f20 = -4;
                } else {
                    p->f20 = 0;
                }
            }
        }
        a = p->fC;
        b = p->fD;
        p->f21 = ((a >> 1) - (b >> 1)) * 3;
    }
}

s32 func_8008d2e4(s32 arg0) {
    s32 i;
    s32 cur = arg0;

    for (i = 0; i < 0x6A; i++) {
        cur = (cur + 7) & ~7;
        cur += func_80004cfc(D_8012bec0[i], cur, 0, &D_800b9ecc);
    }
    return cur;
}

void func_8008d370(void) {
    extern s32 func_800837ac(void *, s32);
    extern void func_8008c25c(s32, s32, s32, s32);
    extern void func_80095c34(void);
    extern void func_800962fc(s32);
    extern void func_800969a4(void);
    extern void func_80097174(void);
    extern void func_800978a4(void);
    extern void func_80097c4c(void);
    extern void func_800981d8(s32);
    extern GlobalC76B0_u12 D_800c76b0;
    extern s32 D_800e8ce0[];
    extern S_12bf98 D_8012bf98;

    S_12bf98 *m = &D_8012bf98;

    m->f00 = 1;
    m->f01 = 3;
    m->f26 = 0;
    m->f27 = 0;
    if (D_800c76b0.f19A5C >= 0) {
        if (D_800c76b0.f19A5C & 0x04000000) {
            D_801302d0.f5C = 2;
            if (func_800837ac(D_800e8ce0, 0xF) != 0) {
                D_801302d0.f5C = 3;
            }
            if (func_800837ac(D_800e8d98, 0x40) != 0) {
                D_801302d0.f5C = 5;
            }
            if (func_800837ac(D_800e8d98, 0x3C) != 0) {
                D_801302d0.f5C = 6;
            }
            if (func_800837ac(D_800e8d98, 0x4F) != 0) {
                D_801302d0.f5C = 8;
            }
            if (func_800837ac(D_800e8d98, 0x5A) != 0) {
                D_801302d0.f5C = 9;
            }
            if (func_800837ac(D_800e8d98, 0x69) != 0) {
                D_801302d0.f5C = 11;
            }
            if (func_800837ac(D_800e8d98 - 0xC, 0x2B) != 0) {
                D_801302d0.f5C = 12;
            }
            if (func_800837ac(D_800e8d98 - 0x36, 0x24) != 0) {
                D_801302d0.f5C = 14;
            }
        }
    } else if (D_800c76b0.f19A5C & 0x04000000) {
        D_801302d0.f60 = 2;
        if (func_800837ac(D_800e8ce0, 0) != 0) {
            D_801302d0.f60 = 4;
        }
        if (func_800837ac(D_800e8ce0 + 0x2E, 0x40) != 0) {
            D_801302d0.f60 = 6;
        }
        if (func_800837ac(D_800e8ce0 + 0x2E, 0x4F) != 0) {
            D_801302d0.f60 = 9;
        }
        if (func_800837ac(D_800e8ce0 + 0x22, 0x2B) != 0) {
            D_801302d0.f60 = 10;
        }
        if (func_800837ac(D_800e8ce0 - 8, 0x43) != 0) {
            D_801302d0.f60 = 14;
        }
    }
    func_800274f8(0x200, -0x1800, 7, 1);
    do {
        func_8004cd88(1);
        func_80043620();
        func_80096d90();
        func_800978a4();
        func_80097c4c();
        func_800981d8(func_8008c3a0());
        func_800969a4();
        func_80097174();
        func_8008c25c(0x10, 0xAF, 2, D_800c76b0.f21818[m->f0C].a);
        func_80095c34();
        func_800962fc(D_800c76b0.f21818[m->f0C].c);
    } while (func_8002767c(0) == 0);
    func_8006c070(1);
}

s32 func_8008d634(void) {
    extern s32 func_80095c34(void);
    extern s32 func_800969a4(void);
    extern s32 func_80097174(void);
    extern s32 func_800978a4(void);
    extern s32 func_80097c4c(void);
    extern s32 func_800981d8();

    func_80043620();
    func_80096d90();
    func_800978a4();
    func_80097c4c();
    func_800981d8(func_8008c3a0());
    func_800969a4();
    func_80097174();
    func_80095c34();
    return D_8012f914[D_8012bf99]();
}

void func_8008d6b4(void) {
    func_80085398(D_800c52dc + 0x44800, D_800c52dc + 0x53E18, 0);
    D_8012bf99 = 2;
}

void func_8008d6fc(void) {
    extern GlobalC76B0_u15 D_800c76b0;
    extern Global12BF98_u15 D_8012bf98;

    Global12BF98_u15 *p = &D_8012bf98;
    GlobalC76B0_u15 *g = &D_800c76b0;
    s32 prev;

    prev = p->f0E;
    p->f16 = 1;
    if (g->f19A3C < 0) {
        if (g->f1825C & 0x2000) {
            if (p->f0E < 3) {
                p->f0E++;
            }
        }
        if (g->f1825C & 0x8000) {
            if (p->f0E != 0) {
                p->f0E--;
            }
        }
        if (prev != p->f0E) {
            func_80077adc(0x04040000, 0);
        }
    }
    if (g->f18268 & 0x1000) {
        switch (p->f0E) {
        case 0:
        case 1:
        case 2:
            p->f01 = 5 - p->f0E;
            p->f02 = 0;
            p->f03 = 0;
            p->f04 = 0;
            p->f05 = 0;
            p->f06 = 0;
            p->f07 = 0;
            p->f0C = 0;
            func_80077adc(0x04060000, 0);
            break;
        case 3:
            p->f01 = 0;
            func_80077adc(0x04050000, 0);
            break;
        }
    }
    if (g->f18268 & 0x2000) {
        func_80077adc(0x04050000, 0);
        p->f01 = 0;
    }
    if (D_800c76b0.f18268 & 0x4000) {
        if (D_8012bf98.f16 == 1) {
            func_80077adc(0x04050000, 0);
            D_8012bf98.f01 = 0;
        }
    }
}

void func_8008d8a4(void) {
    extern s32 func_800837ac(void *, s32);
    extern void func_8008c25c(s32, s32, s32, u8);
    extern void func_800962fc(u8);
    extern GlobalC76B0_u16 D_800c76b0;
    extern s32 D_800e8ce0;
    extern Menu8D D_8012bf98;

    Menu8D *m = &D_8012bf98;
    GlobalC76B0_u16 *g = &D_800c76b0;
    s32 old_c;

    switch (m->f2) {
        case 0:
            old_c = m->fC;
            m->f16 = 1;
            if (D_800c76b0.f19A3C < 0) {
                if ((g->f1825C & 0x2000) && (m->fC < g->f21488 - 1)) {
                    if (g->inv[m->fC].flag == 1) {
                        m->fC++;
                    }
                    m->fC++;
                }
                if (g->f1825C & 0x8000) {
                    if ((m->fC != 0) && (m->fC != 0xA)) {
                        if (g->inv[m->fC].flag == 2) {
                            if (m->fC == 1) {
                                m->fC++;
                            } else {
                                m->fC--;
                            }
                        }
                        m->fC--;
                    }
                }
                if (g->f1825C & 0x4000) {
                    if (m->fC < g->f21488 - 2) {
                        m->fC += 2;
                    } else if (m->fC == 0xA) {
                        m->fC = 1;
                    }
                }
                if (g->f1825C & 0x1000) {
                    if (m->fC == 0xA) {
                        m->f1 = 2;
                        func_80077adc(0x04050000, 0);
                        goto case0_end;
                    } else if (m->fC >= 2U) {
                        m->fC -= 2;
                    } else {
                        m->fC = 0xA;
                    }
                }
                if (old_c != m->fC) {
                    func_80077adc(0x04040000, 0);
                }
            }
            if ((g->f18268 & 0x1000) && g->inv[m->fC].id != 0) {
                u8 id;
                D_8013a380 = 0;
                id = g->inv[m->fC].id;
                if (id < 0x14U) {
                    if (id == 4) {
                        s32 has = func_800837ac(&D_800e8ce0, 0x7E) != 0;
                        func_80097364((has << 1) | 1, 1);
                        D_8013a380 = 1;
                    } else {
                        func_80097364(1, 0);
                    }
                } else {
                    func_80097364(0, 0);
                }
                func_80077adc(0x04060000, 0);
                m->f2 = 3;
                m->f3 = 0;
                m->f48 += 0x41;
            } else if (g->f18268 & 0x2000) {
                func_80077adc(0x04050000, 0);
                m->f1 = 2;
            } else if (D_800c76b0.f18268 & 0x4000) {
                if (D_8012bf98.f16 == 1) {
                    func_80077adc(0x04050000, 0);
                    D_8012bf98.f1 = 0;
                }
            }
case0_end:
            func_8008c25c(0x10, 0xAF, 2, g->inv[m->fC].id);
            break;
        case 1:
            m->f16 = 1;
            if (D_800c76b0.f19A3C < 0) {
                if (D_8013a380 != 0) {
                    if (g->f1825C & 0x4000) {
                        if (m->fF == 0) {
                            m->fF = 3;
                        } else {
                            m->fF--;
                        }
                    }
                    if (g->f1825C & 0x1000) {
                        if (m->fF == 3) {
                            m->fF = 0;
                        } else {
                            m->fF++;
                        }
                    }
                } else {
                    if (g->f1825C & 0x4000) {
                        if (m->fF == 1) {
                            m->fF = 3;
                        } else {
                            m->fF--;
                        }
                    }
                    if (g->f1825C & 0x1000) {
                        if (m->fF == 3) {
                            m->fF = 1;
                        } else {
                            m->fF++;
                        }
                    }
                }
                if (g->f1825C & 0x5000) {
                    func_80077adc(0x04040000, 0);
                }
            }
            if (g->f18268 & 0x1000) {
                m->f2 = 2;
                m->f4 = 0;
                m->f3 = m->fF;
                m->fD = m->fC;
                func_80077adc(0x04060000, 0);
            } else if (g->f18268 & 0x2000) {
                m->f2 = 4;
                m->f3 = 0;
                func_80077adc(0x04050000, 0);
            }
            func_80097578(D_8013a380);
            break;
        case 2:
            func_80097578(D_8013a380);
            switch (m->f3) {
                case 0: {
                    s32 v;
                    if (func_800837ac(&D_800e8ce0, 0x7E) != 0) {
                        func_80083780(&D_800e8ce0, 0x7E);
                        v = 0;
                    } else {
                        func_80083758(&D_800e8ce0, 0x7E);
                        v = 2;
                    }
                    func_80097364(v | 1, 1);
                    m->fF = 0;
                    m->f2 = 1;
                    m->f3 = 0;
                    break;
                }
                case 1:
                    func_8008e278();
                    break;
                case 2:
                    func_8008f0a8();
                    break;
                case 3:
                    func_8008def4();
                    break;
            }
            break;
        case 3:
            if (m->f3++ >= 4U) {
                m->f2 = 1;
                m->f3 = 0;
            }
            m->f48 -= 0xD;
            func_80097578(D_8013a380);
            break;
        case 4:
            if (m->f3++ >= 4U) {
                m->f2 = 0;
                m->f3 = 0;
            }
            m->f48 += 0xD;
            func_80097578(D_8013a380);
            break;
    }
    func_800962fc(g->inv[m->fC].flag);
}

void func_8008def4(void) {
    extern s32 func_800837ac(void *, u32);
    extern S_c76b0 D_800c76b0;
    extern S_bf98 D_8012bf98;

    S_bf98 *bf = &D_8012bf98;
    S_c76b0 *g = &D_800c76b0;
    s16 heal;

    bf->f16 = 0;
    if (g->slots[bf->fC].f0 < 20) {
        bf->f2 = 4;
        bf->f3 = 0;
        if (bf->f8 == bf->fC) {
            bf->f8 = 0x80;
            bf->fA = 0;
        } else {
            bf->f8 = bf->fC;
            bf->fA = g->slots[bf->fC].f0;
        }
        return;
    }

    switch (bf->f4) {
        case 0:
            if (g->slots[bf->fC].f0 < 30) {
                func_8004ac04(0x00AF0010, 0xE400, 5, 0);
                bf->f4 = 1;
                break;
            }
            switch (g->slots[bf->fC].f0) {
                case 35:
                    g->f2149E++;
                    bf->f3588 = g->f19C7E;
                m1_f62:
                    bf->f62 = 1;
                    break;
                case 38:
                    bf->f3588 = g->f19C7E >> 2;
                    goto m1_f62;
                case 40:
                    bf->f3588 = 0;
                    g->f19D34 = 0;
                    bf->f62 = 2;
                    break;
                case 41:
                    bf->f3588 = g->f19C7E >> 1;
                    goto m1_f62;
                case 42:
                    bf->f3588 = g->f19C7E;
                    goto m1_f62;
                case 43:
                    heal = g->f19C7E >> 2;
                    goto m3;
                case 44:
                    bf->f3588 = g->f19C7E;
                    goto m1_f62;
                case 45:
                    heal = g->f19C7E >> 1;
                    goto m3;
                case 46:
                    heal = g->f19C7E;
                m3:
                    do { bf->f3588 = heal; } while (0);
                    g->f19D34 = 0;
                    bf->f62 = 3;
                    break;
                default:
                    goto do_default;
            }
            bf->f4 = 4;
            break;
        do_default:
            if (func_800837ac(&D_800e1114, g->slots[bf->fC].f0) != 0) {
                bf->f4 = 3;
            } else {
                func_8004ac04(0x00AF0010, 0xE400, 7, 0);
                bf->f4 = 1;
            }
            break;
        case 1:
            if (!(D_800fe288.fD00C & 0x80)) {
                bf->f2 = 4;
                bf->f3 = 0;
            }
            break;
        case 2:
            func_8008c314(bf->fC, 0, 0, 0);
            { u32 c = bf->fC; func_8008cc1c((c >> 1) + c); }
            bf->f3 = 1;
            bf->f4 = 2;
            bf->f6 = 0;
            bf->f5 = 0;
            break;
        case 3:
            g->f215CC = g->slots[bf->fC].f0;
            bf->f1 = 0;
            break;
        case 4:
            if (bf->f62 == 0) {
                bf->f4 = 2;
                g->f19C70 &= ~0x1000;
                g->f19C72 += bf->f3588;
                if (g->f19C72 >= g->f19C7E) {
                    g->f19C72 = g->f19C7E;
                }
            }
            break;
    }
}
