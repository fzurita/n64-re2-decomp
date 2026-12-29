/* Merged Pure-C TU: ovl01/game/ovl01_mod_238 (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x21944];
    u8 f21944[24];
    u8 pad2195C[7];
    u8 f21963[8];
    u8 f2196B;
} S_800c76b0;
typedef struct {
    u8 pad[0x215F8];
    s16 unk215F8;
    s16 unk215FA;
} S_800c76b0_u2;
typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad1[6];
} S8c25cElem;
typedef struct {
    u8 pad[0x21818];
    struct {
        s8 a;
        s8 b;
        s8 c;
        s8 d;
    } arr[16];
} S_8008c314;
typedef struct {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
} S8c33cItem;
typedef struct {
    u8 pad[0x21818];
    S8c33cItem arr[32];
} S8c33c;
typedef struct {
    u8 pad0[0x19C72];
    s16 f19C72;
    u8 pad1[0xA];
    s16 f19C7E;
    u8 pad2[0xB4];
    u16 f19D34;
} S_800c76b0_u6;
typedef struct {
    u8 f0;
    u8 pad[3];
} S8c414Slot;
typedef struct {
    u8 pad0[0x21818];
    S8c414Slot f21818[32];
} S8c414C76b0;
typedef struct {
    u8 pad0[0xC];
    u8 f0c;
    u8 f0d;
    u8 pad1[0x26 - 0xE];
    u8 f26;
    u8 f27;
} S8c414Menu;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S8c414Pair;
typedef struct {
    u8 pad0[3];
    u8 cnt;
    S8c414Pair *pairs;
} S8c414Item;
typedef struct {
    u8 pad0[0x21818];
    struct {
        u8 f0;
        u8 pad[3];
    } arr[256];
} S8c4b8A;
typedef struct {
    u8 pad0[0x1488];
    u8 f1488;
} S8c4b8B;
typedef struct {
    u8 f0;
    u8 pad[3];
} Entry4;
typedef struct {
    u8 pad[0x21818];
    Entry4 arr[32];
} S_800c76b0_u10;
typedef struct {
    u8 pad[0x1488];
    u8 f1488;
} S_800e76b0;
typedef struct {
    u8 id;
    u8 qty;
    u8 f2;
    u8 pad;
} Item4;
typedef struct {
    u8 pad0[0x21488];
    u8 f21488;
    u8 pad21489[0x38F];
    Item4 f21818[12];
} S_800c76b0_u11;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[0x3583];
    u8 f358C;
} S_8012bf98;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S_slot4;
typedef struct {
    u8 pad0[0x21488];
    u8 f21488;
    u8 pad21489[0x38F];
    S_slot4 f21818[16];
} S_800c76b0_u12;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9;
    s8 fA;
} S_8012bf98_u12;

extern s32 D_800e8d94;
extern s32 D_800e8d98;
extern s32 D_800e8d78;

extern void func_8004cdd4(void);
extern void func_80083758(void *, s32);
extern s32 func_80091738(s32, s32);
extern void func_8004bf6c(s32, s32, s32, u32);
extern s32 func_800837ac(void *, s32);
extern void func_8008cb48(s32, s32);
extern void func_8008cc1c(s32);

void func_8008c054(void) {

}

s32 func_8008c05c(s32 arg0) {
    extern S_800c76b0 D_800c76b0;

    u32 i = 0;

    if ((u32)(arg0 - 25) < 16U) {
        u8 idx;
        u8 mod;
        if (D_800c76b0.f2196B == 0xFF) {
            D_800c76b0.f2196B = 1;
        } else {
            D_800c76b0.f2196B++;
            if (D_800c76b0.f2196B >= 17) {
                func_8004cdd4();
                return 0;
            }
        }
        idx = (D_800c76b0.f2196B - 1) / 2;
        mod = (D_800c76b0.f2196B - 1) % 2;
        if (mod == 0) {
            D_800c76b0.f21963[idx] = (D_800c76b0.f21963[idx] & 0x0F) | ((arg0 - 25) << 4);
            return D_800c76b0.f2196B - 1;
        } else {
            D_800c76b0.f21963[idx] = (D_800c76b0.f21963[idx] & 0xF0) | (arg0 - 25);
            return D_800c76b0.f2196B - 1;
        }
    }

    for (; i < 24U; i++) {
        if (D_800c76b0.f21944[i] == 0xFF) {
            D_800c76b0.f21944[i] = arg0;
            return i;
        }
    }
}

void func_8008c194(void) {
    extern S_800c76b0_u2 D_800c76b0;

    s32 var_a2;

    var_a2 = 0;
    switch (D_800c76b0.unk215F8) {
    case 0:
        break;
    case 1:
        var_a2 = 0x1E;
        break;
    case 2:
        var_a2 = 0x3A;
        break;
    case 3:
        var_a2 = 0x48;
        break;
    case 4:
        var_a2 = 0x59;
        break;
    case 5:
        var_a2 = 0x63;
        break;
    case 6:
        var_a2 = 0x7B;
        break;
    }
    var_a2 += D_800c76b0.unk215FA;
    func_80083758(&D_800e8d98, var_a2);
    func_80083758(&D_800e8d94, func_80091738(D_800c76b0.unk215F8, D_800c76b0.unk215FA));
}

void func_8008c25c(s32 arg0, s32 arg1, s32 arg2, u32 arg3) {
    extern S8c25cElem D_8012ffa8[];

    s32 v = 0;

    if (arg3 < 100U) {
        v = D_8012ffa8[arg3].f1 & 0xF;
    }
    arg2 |= 0x4000;
    if (v != 0 && func_800837ac(&D_800e8d78, v) != 0) {
        func_8004bf6c(arg0, arg1, arg2, v + 0x91);
    } else {
        func_8004bf6c(arg0, arg1, arg2, arg3);
    }
}

void func_8008c314(s32 arg0, s8 arg1, s8 arg2, s8 arg3) {
    extern S_8008c314 D_800c76b0;

    D_800c76b0.arr[arg0].a = arg1;
    D_800c76b0.arr[arg0].b = arg2;
    D_800c76b0.arr[arg0].c = arg3;
}

void func_8008c33c(s32 arg0, s8 arg1) {
    extern S8c33c D_800c76b0;

    if (D_800c76b0.arr[arg0].f2 == 1) {
        D_800c76b0.arr[arg0 + 1].f1 = arg1;
    }
    if (D_800c76b0.arr[arg0].f2 == 2) {
        D_800c76b0.arr[arg0 - 1].f1 = arg1;
    }
    D_800c76b0.arr[arg0].f1 = arg1;
}

s32 func_8008c3a0(void) {
    extern S_800c76b0_u6 D_800c76b0;

    u32 hp = D_800c76b0.f19C72;
    u32 max_hp = D_800c76b0.f19C7E;
    if (D_800c76b0.f19D34 != 0) {
        return 4;
    }
    if ((max_hp >> 1) < hp) {
        return 0;
    }
    if (hp >= 41U) {
        return 1;
    }
    if (hp >= 21U) {
        return 2;
    }
    return 3;
}

s32 func_8008c408(s32 arg0) {
    return (u32) (arg0 - 0xE) < 6U;
}

u8 func_8008c414(void) {
    extern S8c414C76b0 D_800c76b0;
    extern S8c414Menu D_8012bf98;
    extern S8c414Item D_8012ffa8[];

    S8c414Menu *m = &D_8012bf98;
    u32 c = m->f0c;
    u32 d = m->f0d;
    u32 vc = D_800c76b0.f21818[c].f0;
    u32 vd = D_800c76b0.f21818[d].f0;
    u32 i = 0;
    S8c414Pair *p;

    if (d != c && vd != 0) {
        u32 cnt = D_8012ffa8[vc].cnt;
        if (cnt != 0) {
            p = D_8012ffa8[vc].pairs;
            do {
                i++;
                if (p->f0 == vd) {
                    goto found;
                }
                p++;
            } while (i < cnt);
        }
    }
    return 0;
found:
    m->f26 = p->f2;
    m->f27 = p->f3;
    return p->f1;
}

s32 func_8008c4b8(s32 arg0) {
    extern S8c4b8A D_800c76b0;
    extern S8c4b8B D_800e76b0;

    u32 i = 0;
    u32 cnt = 0;

    do {
        if (D_800c76b0.arr[i].f0 == 0) {
            cnt++;
            if (arg0 == 0) {
                return i;
            }
        }
        i++;
    } while (i < D_800e76b0.f1488);
    return arg0 ? (s32)cnt : -1;
}

u32 func_8008c51c(s32 arg0) {
    extern S_800c76b0_u10 D_800c76b0;
    extern S_800e76b0 D_800e76b0;

    u32 i = 0;

    do {
        if (D_800c76b0.arr[i].f0 == arg0) {
            return i;
        }
        i++;
    } while (i < D_800e76b0.f1488);
    return -1U;
}

void func_8008c568(void) {
    extern S_800c76b0_u11 D_800c76b0;
    extern S_8012bf98 D_8012bf98;

    S_800c76b0_u11 *g = &D_800c76b0;
    S_8012bf98 *m = &D_8012bf98;
    s32 slot = func_8008c4b8(0);
    u32 i = slot + 1;

    if (slot == 9) {
        func_8008cc1c(13);
        g->f21818[slot].id = 0;
        g->f21818[slot].qty = 0;
        g->f21818[slot].f2 = 0;
        return;
    }
    if (slot >= 0 && i < 10) {
        do {
            func_8008cb48((i >> 1) + i, ((i - 1) >> 1) + (i - 1));
            g->f21818[i - 1].id = g->f21818[i].id;
            g->f21818[i - 1].qty = g->f21818[i].qty;
            g->f21818[i - 1].f2 = g->f21818[i].f2;
            if (m->f8 == i) {
                m->f8 = i - 1;
            }
            if (m->f358C == i) {
                m->f358C = i - 1;
            }
            i++;
        } while (i < g->f21488);
        func_8008cc1c(((i - 1) >> 1) + (i - 1));
        g->f21818[i - 1].id = 0;
        g->f21818[i - 1].qty = 0;
        g->f21818[i - 1].f2 = 0;
    }
}

void func_8008c6c8(s32 arg0) {
    extern S_800c76b0_u12 D_800c76b0;
    extern S_8012bf98_u12 D_8012bf98;

    S_800c76b0_u12 *g = &D_800c76b0;
    S_8012bf98_u12 *m = &D_8012bf98;
    u32 i;

    if (arg0 == 1) {
        i = g->f21488 - 2;
        do {
            i--;
            g->f21818[i + 2].f0 = g->f21818[i].f0;
            g->f21818[i + 2].f1 = g->f21818[i].f1;
            g->f21818[i + 2].f2 = g->f21818[i].f2;
            func_8008cb48((i >> 1) + i, (i >> 1) + i + 3);
        } while (i != 0);
        if (m->f8 < g->f21488 - 2 && m->f8 != 0x80) {
            m->f8 += 2;
            return;
        }
        m->f8 = 0x80;
        m->fA = 0;
        return;
    }
    i = 0;
    do {
        g->f21818[i].f0 = g->f21818[i + 2].f0;
        g->f21818[i].f1 = g->f21818[i + 2].f1;
        g->f21818[i].f2 = g->f21818[i + 2].f2;
        func_8008cb48((i >> 1) + i + 3, (i >> 1) + i);
        i++;
    } while (i < (u32)(g->f21488 - 2));
    func_8008c314(g->f21488 - 1, 0, 0, 0);
    func_8008cc1c(0xB);
    func_8008c314(g->f21488 - 2, 0, 0, 0);
    func_8008cc1c(0xC);
    if (m->f8 < 2 || m->f8 == 0x80) {
        m->f8 = 0x80;
        m->fA = 0;
    } else {
        m->f8 -= 2;
    }
}
