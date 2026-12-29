typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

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
} GlobalC76B0;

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

extern void func_8004ac04(s32, s32, s32, s32);
extern s32 func_8008c4b8(s32);
extern void func_8008c568(void);
extern void func_8008c6c8(s32);
extern void func_8008c970(s32, u8 *);
extern void func_8008ca0c(s32, u32, u8 *);

extern u8 *D_800c52dc;
extern GlobalC76B0 D_800c76b0;
extern Menu93 D_8012bf98;
extern ItemInfo8 D_8012ffa8[];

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
    Menu93 *m = &D_8012bf98;
    GlobalC76B0 *g = &D_800c76b0;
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
