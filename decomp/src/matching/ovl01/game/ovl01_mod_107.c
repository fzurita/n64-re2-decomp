/* Merged Pure-C TU: ovl01/game/ovl01_mod_243 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S_slot4;
typedef struct {
    u8 pad0[0x21818];
    S_slot4 f21818[11];
    S_slot4 f21844[64];
} S_800c76b0;
typedef struct {
    u8 f0;
    s8 f1;
    u8 pad2[0xA];
    u8 fC;
    u8 padD[0x17];
    u8 f24;
    s8 f25;
} S_8012bf98;
typedef struct {
    u8 pad[0x21818];
    struct {
        u8 pad0[2];
        u8 f2;
        u8 pad1;
    } arr[256];
} S928ecG;
typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad1[10];
    u8 fc;
    u8 pad2[9];
    u8 f16;
} S928ecBF98;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825c;
    u8 pad1[0xA];
    s32 f18268;
} G800c76b0;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[0xA];
    u8 f0c;
} S8012bf98;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} ItemSlot;
typedef struct {
    u8 pad00[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
    u8 pad19A40[0x7A48];
    u8 f21488;
    u8 pad21489[0x38F];
    ItemSlot f21818[11];
    ItemSlot f21844[64];
} GlobalC76B0;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[8];
    u8 f0C;
    u8 pad0D[9];
    u8 f16;
    u8 pad17[0xD];
    u8 f24;
    s8 f25;
    u8 pad26[0x2A];
    s16 f50;
    s16 f52;
} BoxWork;
typedef struct {
    u8 pad00[0xD00C];
    u8 fD00C;
} MsgWork;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} Item4;
typedef struct {
    u8 pad0[0x21488];
    u8 f21488;
    u8 pad21489[0x38F];
    Item4 inv[11];
    Item4 box[64];
} GlobalC76B0_u4;
typedef struct {
    u8 pad0[2];
    s8 f2;
    u8 pad3[5];
    u8 f8;
    u8 pad9;
    s8 fA;
    u8 padB;
    u8 fC;
    u8 padD[0x17];
    u8 f24;
} Menu93;
typedef struct {
    u8 max_qty;
    u8 pad[7];
} ItemInfo8;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} S_14;
typedef struct {
    u8 pad0[0xA];
    s16 fA;
    u8 padC[0x18];
    void *f24;
} S_28;
typedef struct {
    u8 pad0[3];
    s8 f3;
    u8 pad4[0xC];
} S_10;
typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} S_uvwh;
typedef struct {
    u8 pad0[0x50];
    s16 f50;
    s16 f52;
} S_8012bf98_u5;

typedef union {
    s16 s;
    struct {
        u8 hi;
        u8 lo;
    } b;
} U_8012fb70;

extern U_8012fb70 D_8012fb70;
extern u16 D_8012fb72;
extern void (*D_8012fa90[])(void);
extern MsgWork D_800fe288;
extern s8 D_8012bfbd;
extern ItemInfo8 D_8012ffa8[];
extern s32 D_8012f54c;
extern s32 D_8012f568;
extern S_uvwh D_8012faa0[25];

extern void func_800274f8(s32, s32, s32, s32);
extern s32 func_8002767c(s32);
extern void func_80043620(void);
extern void func_8004cd88(s32);
extern void func_8006c070(s32);
extern void func_8008d2e4(u32);
extern void func_80093ddc(void);
extern void func_80095c34(void);
extern void func_800962fc(u8);
extern void func_80096d90(void);
extern void func_800978a4(void);
extern void func_80097c4c(void);
extern void func_80077adc(s32, s32);
extern void func_8004ac04(s32, s32, s32, s32);
extern s32 func_8008c4b8(s32);
extern void func_8008c568(void);
extern void func_8008c6c8(s32);
extern void func_8008c970(s32, u8 *);
extern void func_80047824(void *, s32, u16, s32, s32);
extern void func_8004786c(void *, s32, s32, s32);
extern void func_8004787c(void *, s32, s32, s32);
extern void func_8004788c(void *, s32, s32, s32);
extern void func_8004789c(void *, s32, s32, s32);
extern void func_800478ac(void *, u16, u16);
extern void func_800479bc(void *, u16, u16);
extern void func_80047b04(void *, s32);
extern void func_80047b20(void *, s32);
extern void func_80047b3c(void *, s32);
extern void func_80047b58(void *, s32);
void func_8009325c(void);
void func_80093be0(void);

#define MAX_BUF() (((D_800c52dc + 0x3BB64U) >= (D_800c52dc + 0x3C004U)) ? (D_800c52dc + 0x3BB64U) : (D_800c52dc + 0x3C004U))
void func_800926a0(void) {
    extern void func_8008c25c(s32, s32, s32, u8);
    extern void func_8008ca0c(s32, s32, u32, u32);
    extern u32 D_800c52dc;
    extern S_800c76b0 D_800c76b0;
    extern S_8012bf98 D_8012bf98;

    S_8012bf98 *m = &D_8012bf98;
    S_800c76b0 *g = &D_800c76b0;
    u32 buf;
    s32 id1;
    s32 id2;
    s32 i;

    func_8008d2e4(MAX_BUF() + 0xA64);
    m->f0 = 1;
    m->f1 = 3;
    m->f25 = 0;
    m->f24 = 0;
    func_80093be0();
    id1 = g->f21844[m->f24].f0;
    buf = MAX_BUF();
    {
        u32 off = id1 * 0x4B0 + 0xA64;
        func_8008ca0c(7, id1, buf + off, buf);
    }
    D_8012fb70.s = 1;
    D_8012fb72 = 0;
    i = 5;
    do {
        u32 off;
        i--;
        id2 = g->f21844[(m->f24 + i) & 0x3F].f0;
        buf = MAX_BUF();
        off = id2 * 0x4B0 + 0xA64;
        func_8008ca0c(i * 3 + 10, id2, buf + off, buf);
    } while (i != 0);
    func_800274f8(0x200, -0x1800, 7, 1);
    do {
        func_8004cd88(1);
        func_80043620();
        func_80096d90();
        func_800978a4();
        func_80097c4c();
        func_8008c25c(0x10, 0xAF, 2, g->f21818[m->fC].f0);
        func_80093ddc();
        func_80095c34();
        func_800962fc(g->f21818[m->fC].f2);
    } while (func_8002767c(0) == 0);
    func_8006c070(1);
}

void func_800928ec(void) {
    extern S928ecG D_800c76b0;
    extern S928ecBF98 D_8012bf98;

    S928ecG *g = &D_800c76b0;
    D_8012bf98.f16 = 1;
    func_80043620();
    func_80096d90();
    func_800978a4();
    func_80097c4c();
    D_8012fa90[D_8012bf98.f1]();
    func_80093ddc();
    func_80095c34();
    func_800962fc(g->arr[D_8012bf98.fc].f2);
}

void func_80092994(void) {
    extern G800c76b0 D_800c76b0;
    extern S8012bf98 D_8012bf98;

    if (D_800c76b0.f1825c & 0x4000) {
        D_8012bf98.f0c = 1;
        D_8012bf98.f01++;
        func_80077adc(0x04040000, 0);
        return;
    }
    if (D_800c76b0.f18268 & 0x3000) {
        func_80077adc(0x04060000, 0);
        D_8012bf98.f01 = 0;
    }
}

#define LOAD_BOX(slot, idx_expr)                                                                  \
    {                                                                                             \
        u32 _id = g->f21844[(idx_expr) & 0x3F].id;                                                \
        u8 *_base = D_800c52dc;                                                                   \
        u32 _c1 = 0x3C004;                                                                        \
        u32 _c2 = 0x3BB64;                                                                        \
        u8 *_a = _base + _c2;                                                                     \
        if (_a < _base + _c1) {                                                                   \
            _a = _base + _c1;                                                                     \
        }                                                                                         \
        func_8008ca0c((slot), _id, _a + ((_id * 0x4B0) + 0xA64));                                 \
    }
void func_80092a18(void) {
    extern u8 *D_800c52dc;
    extern GlobalC76B0 D_800c76b0;
    extern BoxWork D_8012bf98;
    extern void func_8008c25c(s32, s32, s32, s32);
    extern void func_8008ca0c(s32, s32, u8 *);

    BoxWork *work = &D_8012bf98;
    GlobalC76B0 *g = &D_800c76b0;
    s32 prev;
    s32 i;
    u8 id;

    switch (work->f02) {
    case 0:
        prev = work->f0C;
        if (D_800c76b0.f19A3C < 0) {
            if ((g->f1825C & 0x2000) && (prev < g->f21488 - 1)) {
                if (g->f21818[prev].flag == 1) {
                    work->f0C = prev + 1;
                }
                work->f0C++;
            }
            if (g->f1825C & 0x8000) {
                if (work->f0C != 0 && work->f0C != 0xA) {
                    if (g->f21818[work->f0C].flag == 2) {
                        if (work->f0C == 1) {
                            work->f0C++;
                        } else {
                            work->f0C--;
                        }
                    }
                    work->f0C--;
                }
            }
            if (g->f1825C & 0x4000) {
                if (work->f0C < g->f21488 - 2) {
                    work->f0C += 2;
                } else if (work->f0C == 0xA) {
                    work->f0C = 1;
                }
            }
            if (g->f1825C & 0x1000) {
                u8 c = work->f0C;
                if (c >= 2 && c != 0xA) {
                    work->f0C -= 2;
                } else {
                    prev = 0xA;
                    work->f01--;
                }
            }
            if (prev != work->f0C) {
                func_80077adc(0x04040000, 0);
            }
        }
        if (g->f18268 & 0x1000) {
            func_80077adc(0x04060000, 0);
            work->f02 = 1;
        } else if (g->f18268 & 0x2000) {
            func_80077adc(0x04050000, 0);
            work->f01 = 0;
        } else if (D_800c76b0.f18268 & 0x4000) {
            if (D_8012bf98.f16 == 1) {
                func_80077adc(0x04050000, 0);
                D_8012bf98.f01 = 1;
            }
        }
        break;

    case 1:
        if (D_800c76b0.f19A3C < 0) {
            if (g->f1825C & 0x1000) {
                func_80077adc(0x02140000, 0);
                work->f02 = 2;
                LOAD_BOX(7, work->f24 - 1);
                break;
            }
            if (g->f1825C & 0x4000) {
                func_80077adc(0x02140000, 0);
                work->f02 = 3;
                LOAD_BOX(7, work->f24 + 5);
                break;
            }
            if (g->f1825C & 4) {
                func_80077adc(0x04060000, 0);
                work->f24 = (work->f24 - 5) & 0x3F;
                goto reload_up;
            }
            if (g->f1825C & 8) {
                func_80077adc(0x04060000, 0);
                work->f24 = (work->f24 + 5) & 0x3F;
                goto reload_up;
            }
        }
        if (g->f18268 & 0x2000) {
            func_80077adc(0x04050000, 0);
            work->f02 = 0;
        } else if (g->f18268 & 0x1000) {
            func_80077adc(0x04060000, 0);
            work->f02 = 4;
        }
        break;

    case 2:
        work->f16 = 0;
        if (work->f03++ >= 6) {
            if (!(g->f1825C & 0x1000)) {
                work->f02 = 1;
            } else {
                func_80077adc(0x02140000, 0);
            }
            work->f25 = 0;
            work->f03 = 0;
            work->f24 = (work->f24 - 1) & 0x3F;
        reload_up:
            LOAD_BOX(7, work->f24 - 1);
            for (i = 0; i < 5; i++) {
                LOAD_BOX(i * 3 + 10, work->f24 + i);
            }
        } else {
            work->f25 += 3;
        }
        if (g->f21844[(work->f24 - 1) & 0x3F].id != 0) {
            s32 y = D_8012bfbd + 9;
            func_8008c25c(work->f50 + 7, work->f52 + y, 6, g->f21844[(work->f24 - 1) & 0x3F].id);
        } else {
            s32 y = D_8012bfbd + 9;
            func_8008c25c(work->f50 + 7, work->f52 + y, 6, 0x64);
        }
        break;

    case 3:
        work->f16 = 0;
        if (work->f03++ >= 6) {
            if (!(g->f1825C & 0x4000)) {
                work->f02 = 1;
            } else {
                func_80077adc(0x02140000, 0);
            }
            work->f25 = 0;
            work->f03 = 0;
            work->f24 = (work->f24 + 1) & 0x3F;
            LOAD_BOX(7, work->f24 + 5);
            for (i = 0; i < 5; i++) {
                LOAD_BOX(i * 3 + 10, work->f24 + i);
            }
        } else {
            work->f25 -= 3;
        }
        if (g->f21844[(work->f24 + 5) & 0x3F].id != 0) {
            s32 y = D_8012bfbd + 0x81;
            func_8008c25c(work->f50 + 7, work->f52 + y, 6, g->f21844[(work->f24 + 5) & 0x3F].id);
        } else {
            s32 y = D_8012bfbd + 0x81;
            func_8008c25c(work->f50 + 7, work->f52 + y, 6, 0x64);
        }
        break;

    case 4:
        work->f16 = 0;
        work->f02 = 0;
        func_8009325c();
        break;

    case 5:
        work->f16 = 0;
        if (!(D_800fe288.fD00C & 0x80)) {
            work->f02 = 1;
        }
        return;
    }

    func_8008c25c(0x10, 0xAF, 6, g->f21818[work->f0C].id);
}

#define ICON_BASE()                                                           \
    ({                                                                        \
        u8 *_b = D_800c52dc + 0x3C004;                                        \
        u8 *_a = D_800c52dc + 0x3BB64;                                        \
        if (_a < _b) {                                                        \
            _a = _b;                                                          \
        }                                                                     \
        _a;                                                                   \
    })
#define ICON_ADDR(id) (ICON_BASE() + ((id) * 0x4B0 + 0xA64))
void func_8009325c(void) {
    extern void func_8008ca0c(s32, u32, u8 *);
    extern u8 *D_800c52dc;
    extern GlobalC76B0_u4 D_800c76b0;
    extern Menu93 D_8012bf98;

    Menu93 *m = &D_8012bf98;
    GlobalC76B0_u4 *g = &D_800c76b0;
    Item4 saved;
    u32 slot = m->fC;
    u32 bidx;
    u32 mode;
    u32 bid, bqty;
    s32 ret;
    u32 i;

    saved.id = g->inv[slot].id;
    saved.qty = g->inv[slot].qty;
    bidx = (m->f24 + 2) & 0x3F;
    saved.flag = g->inv[slot].flag;

    mode = (g->inv[slot].flag != 0) * 2;
    if (g->box[bidx].flag != 0) {
        mode += 1;
    }

    bid = g->box[bidx].id;
    bqty = g->box[bidx].qty;
    if ((u32)(bid - 0x14) < 0xCU) {
        if (bid == g->inv[slot].id) {
            if (g->inv[slot].qty == D_8012ffa8[bid].max_qty) {
                i = g->inv[slot].qty;
                g->inv[slot].qty = bqty;
                g->box[bidx].qty = i;
                return;
            }
            i = g->inv[slot].qty + bqty;
            if (D_8012ffa8[bid].max_qty < i) {
                g->inv[slot].qty = D_8012ffa8[bid].max_qty;
                g->box[bidx].qty = i - D_8012ffa8[bid].max_qty;
                return;
            }
            goto stack_add;
        }
        if (g->inv[slot].id == 0) {
            i = 0;
            do {
                if (bid == g->inv[i].id && (u32)(D_8012ffa8[bid].max_qty - bqty) >= g->inv[i].qty) {
                    slot = i;
stack_add:
                    g->inv[slot].qty += bqty;
                    g->box[bidx].id = 0;
                    g->box[bidx].qty = 0;
                    g->box[bidx].flag = 0;
                    func_8008ca0c(0x10, g->box[bidx].id, ICON_ADDR(g->box[bidx].id));
                    return;
                }
                i++;
            } while (i < g->f21488);
        }
    }

    switch (mode) {
        case 0:
            if (m->f8 == slot) {
                m->f8 = 0x80;
                m->fA = 0;
            }
            ret = func_8008c4b8(0);
            if ((u32)ret < slot) {
                slot = ret;
            }
            g->inv[slot].id = g->box[bidx].id;
            g->inv[slot].qty = g->box[bidx].qty;
            g->inv[slot].flag = g->box[bidx].flag;
            g->box[bidx].id = saved.id;
            g->box[bidx].qty = saved.qty;
            g->box[bidx].flag = saved.flag;
            func_8008ca0c(0x10, g->box[bidx].id, ICON_ADDR(g->box[bidx].id));
            func_8008c970((slot >> 1) + slot, ICON_ADDR(g->inv[slot].id));
            func_8008c568();
            break;
        case 1:
            ret = func_8008c4b8(1);
            if (ret == 1 && g->inv[slot].id == 0) {
case1_full:
                func_8004ac04(0xAF0010, 0xE400, 8, 0);
                m->f2 = 5;
                break;
            }
            if (ret == 0) {
                goto case1_full;
            }
            if (m->f8 == slot) {
                m->f8 = 0x80;
                m->fA = 0;
            }
            g->inv[slot].id = 0;
            func_8008c568();
            func_8008c6c8(1);
            g->inv[0].id = g->inv[1].id = g->box[bidx].id;
            g->inv[0].qty = g->inv[1].qty = g->box[bidx].qty;
            g->inv[0].flag = 1;
            g->inv[1].flag = 2;
            g->box[bidx].id = saved.id;
            g->box[bidx].qty = saved.qty;
            g->box[bidx].flag = saved.flag;
            func_8008ca0c(0x10, g->box[bidx].id, ICON_ADDR(g->box[bidx].id));
            func_8008c970(0, ICON_ADDR(g->inv[0].id));
            func_8008c970(1, ICON_ADDR(g->inv[0].id + 0x56));
            break;
        case 2:
            if (g->inv[slot].flag == 2) {
                if (m->f8 == slot || m->f8 == (slot - 1)) {
                    m->f8 = 0x80;
                    m->fA = 0;
                }
                g->inv[slot].id = 0;
                func_8008c568();
                g->inv[slot - 1].id = 0;
                func_8008c568();
            } else if (g->inv[slot].flag == 1) {
                if (m->f8 == slot || m->f8 == (slot + 1)) {
                    m->f8 = 0x80;
                    m->fA = 0;
                }
                g->inv[slot].id = 0;
                func_8008c568();
                g->inv[slot].id = 0;
                func_8008c568();
            }
            ret = func_8008c4b8(0);
            g->inv[ret].id = g->box[bidx].id;
            g->inv[ret].qty = g->box[bidx].qty;
            g->inv[ret].flag = g->box[bidx].flag;
            g->box[bidx].id = saved.id;
            g->box[bidx].qty = saved.qty;
            g->box[bidx].flag = 3;
            func_8008ca0c(0x10, g->box[bidx].id, ICON_ADDR(g->box[bidx].id));
            func_8008c970((ret / 2) + ret, ICON_ADDR(g->inv[ret].id));
            break;
        case 3:
            if (g->inv[slot].flag == 1) {
                if (m->f8 == slot || m->f8 == (slot + 1)) {
                    m->f8 = 0x80;
                    m->fA = 0;
                }
                g->inv[slot].id = g->inv[slot + 1].id = g->box[bidx].id;
                g->inv[slot].qty = g->inv[slot + 1].qty = g->box[bidx].qty;
                g->inv[slot].flag = 1;
                g->inv[slot + 1].flag = 2;
                g->box[bidx].id = saved.id;
                g->box[bidx].qty = saved.qty;
                g->box[bidx].flag = 3;
                func_8008ca0c(0x10, g->box[bidx].id, ICON_ADDR(g->box[bidx].id));
                func_8008c970((slot >> 1) + slot, ICON_ADDR(g->inv[slot].id));
                func_8008c970(((slot + 1) >> 1) + slot + 1, ICON_ADDR(g->inv[slot].id + 0x56));
            } else {
                if (m->f8 == slot || m->f8 == (slot - 1)) {
                    m->f8 = 0x80;
                    m->fA = 0;
                }
                g->inv[slot].id = g->inv[slot - 1].id = g->box[bidx].id;
                g->inv[slot].qty = g->inv[slot - 1].qty = g->box[bidx].qty;
                g->inv[slot].flag = 2;
                g->inv[slot - 1].flag = 1;
                g->box[bidx].id = saved.id;
                g->box[bidx].qty = saved.qty;
                g->box[bidx].flag = 3;
                func_8008ca0c(0x10, g->box[bidx].id, ICON_ADDR(g->box[bidx].id));
                func_8008c970((slot >> 1) + slot, ICON_ADDR(g->inv[slot].id + 0x56));
                func_8008c970(((slot - 1) >> 1) + slot - 1, ICON_ADDR(g->inv[slot].id));
            }
            break;
    }
}

void func_80093be0(void) {
    extern u8 *D_800c52dc;
    extern S_8012bf98_u5 D_8012bf98;

    S_14 *p0;
    S_28 *p4;
    S_10 *p5;
    S_10 *p6;
    s32 i;
    s16 z;
    void *ref;

    p6 = (S_10 *)(D_800c52dc + 0x3B8F0);
    p5 = (S_10 *)(D_800c52dc + 0x3B910);
    p4 = (S_28 *)(D_800c52dc + 0x3B800);
    p0 = (S_14 *)(D_800c52dc + 0x3B970);
    z = (s16)(((u32)p4 << 1) & 1U);
    i = 25;
    ref = &D_8012f54c;
    do {
        i--;
        func_80047b04(p0, 0);
        func_8004786c(p0, 0x80, 0x80, 0x80);
        func_800478ac(p0, D_8012faa0[i].u, D_8012faa0[i].v);
        func_800479bc(p0, D_8012faa0[i].w, D_8012faa0[i].h);
        p0->fA = z;
        p0->fC = ref;
        p0++;
    } while (i != 0);
    if (((u32)p0 << 1) & 1U) {
        p0->fC = ref;
    }
    i = 6;
    do {
        i--;
        func_80047824(p4, 0x28, (i + 1) * 30, 0x28, 0x1E);
        p4->f24 = &D_8012f568;
        p4->fA = 0x200;
        func_80047b3c(p4, 0);
        func_8004787c(p4, 0x80, 0x80, 0x80);
        p4++;
    } while (i != 0);
    i = 2;
    do {
        i--;
        func_80047b20(p6, 0);
        func_8004789c(p6, 0x20, 0x20, 0x40);
        p6++;
    } while (i != 0);
    i = 6;
    do {
        i--;
        func_8004788c(p5, 0x80, 0x20, 0x20);
        func_80047b58(p5, 0);
        p5->f3 = 0;
        p5++;
    } while (i != 0);
    D_8012bf98.f50 = 7;
    D_8012bf98.f52 = 14;
}
