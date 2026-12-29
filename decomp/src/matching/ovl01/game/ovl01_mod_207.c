/* Merged Pure-C TU: ovl01/game/ovl01_mod_214 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x4C];
    s32 f4C;
    u8 pad50[0x128];
} Part178;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x24];
    s32 x;              /* 0x028 */
    s32 y;              /* 0x02C */
    s32 z;              /* 0x030 */
    u8 pad34[0x176];
    u16 f1AA;           /* 0x1AA */
    u8 pad1AC[0x46];
    s16 f1F2;           /* 0x1F2 */
    u8 pad1F4[0x40];
    Part178 *f234;      /* 0x234 */
    u8 pad238[0x25];
    u8 f25D;            /* 0x25D */
    u8 pad25E[0x32];
    u32 f290;           /* 0x290 */
    s16 f294;           /* 0x294 */
} Obj807cc;
typedef struct {
    u8 pad0[0x1828C];
    Obj807cc **f1828C;
    u8 pad18290[0x17E6];
    u8 f19A76;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2c[4];
    s32 f30;
} Obj80af4;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    u8 pad2c[4];
    s32 f30;
} Obj80c68;
typedef struct {
    u8 pad0[0x19CD0];
    s32 f19cd0;
} S80d64Glob;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } f4;
    u8 pad8[0x1EA];
    s16 f1F2;
    u8 pad1F4[0x7B];
    u8 f26F;
} PlayerObj;
typedef struct {
    u8 pad0[0x19D3C];
    PlayerObj *f19D3C;
    u8 pad19D40[0x7C20];
    u16 f21960;
} S_800c76b0;

extern Obj807cc *D_800e13f0[];
extern u16 D_8011b558[3];
extern u16 D_8011b560[3];
extern s32 D_800e1130;

extern u16 func_80032d14(s16, s16, s16, s16);
extern u32 func_80040bb4(s32);
extern s32 func_8006ab40(s32 *, s32 *, s32, s32);
extern void func_80082200(void *, s32, s32);
extern s32 func_80032e74(void *, s32, s32, s32);
extern s32 func_80033144(s32, PlayerObj *);

void func_800807cc(Obj807cc *arg0) {
    extern GlobalC76B0 D_800c76b0;
    extern Obj807cc *D_8011b54c[3];

    Obj807cc *best[3];
    Obj807cc **pp;
    Obj807cc *obj;
    GlobalC76B0 *g = &D_800c76b0;
    u32 d0 = 0x7FFFFFFF;
    u32 d1 = 0x7FFFFFFF;
    u32 d2 = 0x7FFFFFFF;
    s32 dx;
    s32 dz;
    u32 dist;

    func_80082200(best, 0, sizeof(best));
    D_8011b54c[0] = 0;
    D_8011b54c[1] = 0;
    D_8011b54c[2] = 0;

    if (g->f19A76 == 0) {
        return;
    }

    pp = D_800e13f0;
    do {
        obj = *pp;
        if (!(obj->flags & 1)) {
            pp++;
            continue;
        }
        if (obj->f1AA & 0xC000) { pp++; continue; }
        {
            dx = obj->x - arg0->x;
            dz = obj->z - arg0->z;
            dist = func_80040bb4(dx * dx + dz * dz);
            obj->f290 = dist;
            if (func_8006ab40(&arg0->f234[arg0->f25D].f4C, &obj->f234[obj->f25D].f4C, 0x2080, 1) == 0 && obj->f1F2 >= 0) {
                if (dist < d0) {
                    d2 = d1;
                    d1 = d0;
                    pp++;
                    best[2] = best[1];
                    best[1] = best[0];
                    d0 = dist;
                    best[0] = obj;
                    continue;
                }
                if (dist < d1) {
                    d2 = d1;
                    pp++;
                    best[2] = best[1];
                    d1 = dist;
                    best[1] = obj;
                    continue;
                }
                if (dist < d2) {
                    pp++;
                    best[2] = obj;
                    d2 = dist;
                    continue;
                }
            }
        }
        pp++;
    } while (pp != g->f1828C);

    D_8011b560[0] = d0;
    D_8011b560[1] = d1;
    D_8011b560[2] = d2;
    D_8011b54c[0] = best[0];
    D_8011b54c[1] = best[1];
    D_8011b54c[2] = best[2];

    if (best[0] != 0) {
        D_8011b558[0] = func_80032d14(arg0->x, arg0->z, best[0]->x, best[0]->z);
        best[0]->f290 |= 0x40000000;
        best[0]->f294 = (D_8011b558[0] + 0x800) & 0xFFF;
    }
    if (best[1] != 0) {
        D_8011b558[1] = func_80032d14(arg0->x, arg0->z, best[1]->x, best[1]->z);
        best[1]->f290 |= 0x80000000;
        best[1]->f294 = (D_8011b558[1] + 0x800) & 0xFFF;
    }
    if (best[2] != 0) {
        D_8011b558[2] = func_80032d14(arg0->x, arg0->z, best[2]->x, best[2]->z);
        best[2]->f290 |= 0xC0000000;
        best[2]->f294 = (D_8011b558[2] + 0x800) & 0xFFF;
    }
}

s32 func_80080af4(s32 *arg0, u32 arg1) {
    extern Obj80af4 *D_8011b54c[3];

    u32 flags = 0;
    u32 count = 0;
    s32 i = 3;
    u32 hits;
    u32 idx;
    void *player = &D_800e1130;

    do {
        s32 next = i - 1;
        if (D_8011b54c[next] != NULL) {
            count++;
        }
        i = next;
    } while (i != 0);
    hits = 0;
    idx = 0;
    for (i = count - 1; i != -1; i--) {
        Obj80af4 *o = D_8011b54c[idx];
        if (D_8011b560[idx] < arg1) {
            if (func_80032e74(arg0, o->f28, o->f30, 0x400) == 0) {
                flags |= 0x10000;
            } else {
                flags |= 0x20000;
            }
            hits++;
        }
        if (func_80032e74(player, o->f28, o->f30, 0x400) == 0) {
            flags |= 1;
        } else {
            flags |= 2;
        }
        idx++;
    }
    if (count == 0) {
        return 0;
    }
    if (flags & 0xFFFF0000) {
        if (hits >= 2U) {
            return (flags >> 15) + 3;
        }
        return (flags >> 15) - 1;
    }
    if (count >= 2U) {
        return flags * 2 + 4;
    }
    return flags * 2;
}

Obj80c68 *func_80080c68(void *arg0) {
    extern Obj80c68 *D_8011b54c[3];

    u32 min0 = 0x7FFFFFFF;
    u32 min1 = 0x7FFFFFFF;
    Obj80c68 *best0 = NULL;
    Obj80c68 *best1 = NULL;
    s32 cnt;
    s32 idx = 0;

    for (cnt = 2; cnt != -1; cnt--) {
        Obj80c68 *o = D_8011b54c[idx];
        if (o == NULL) {
            break;
        }
        if (func_80032e74(arg0, o->f28, o->f30, 0x400) == 0) {
            if (D_8011b560[idx] < min0) {
                best0 = o;
            }
        } else {
            if (D_8011b560[idx] < min1) {
                best1 = o;
            }
        }
        idx++;
    }

    if (best0 != NULL) {
        return best0;
    }
    return best1;
}

s32 func_80080d64(s32 arg0, s32 arg1) {
    extern S80d64Glob D_800c76b0;
    extern s32 D_8011b54c[3];

    s32 found_cur = 0;
    s32 other = 0;
    s32 i = 0;
    s32 cnt;

    for (cnt = 2; cnt != -1; cnt--) {
        s32 v = D_8011b54c[i];
        if (v == 0) {
            i++;
            continue;
        }
        if (D_800c76b0.f19cd0 == v) {
            i++;
            found_cur = 1;
            continue;
        }
        if (arg1 != v) {
            other = v;
        }
        i++;
    }
    if (other != 0) {
        return other;
    }
    if (found_cur != 0) {
        return D_800c76b0.f19cd0;
    }
    return 0;
}

s32 func_80080e00(s32 arg0, s32 arg1, s32 arg2) {
    extern S_800c76b0 D_800c76b0;

    PlayerObj *p = D_800c76b0.f19D3C;

    if (p->f26F != 0) {
        return 0;
    }
    p->f1F2 -= arg1;
    D_800c76b0.f21960 -= arg1;
    p->f4.w = 0x02000000;
    if (arg2 & 2) {
        p->f4.b[1] = 2;
    }
    p->f4.b[1] += func_80033144(arg0, p);
    if (arg2 & 1) {
        if (p->f1F2 < 0) {
            p->f1F2 = 0;
            D_800c76b0.f21960 = 0;
        }
        return 0;
    }
    if (arg2 == 0) {
        if (p->f1F2 < 0) {
            p->f4.w = 0x03000000;
            return 2;
        }
        return 0;
    }
}
