/* Merged Pure-C TU: ovl01/game/ovl01_mod_188 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 b[8];
} Unaligned8;
typedef struct {
    s16 f0;
    s16 f2;
    u16 f4;
    u16 f6;
} RectLike;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 d;
    u16 flags;
    u16 y_info;
    s32 mask;
} ColEntry;
typedef struct {
    u32 f00;
    u32 count;
    u32 f08;
    u32 f0C;
} ColHeader;
typedef struct {
    u8 pad00[0x20];
    ColEntry *f20;
} Sub27C;
typedef struct {
    u8 pad00[0x1827C];
    Sub27C *f1827C;
} GlobalC76B0;
typedef struct {
    u8 pad0[4];
    s32 count;
    u16 f8;
    u16 fA;
    s32 fC;
} CollElem;
typedef struct {
    u8 pad0[0x20];
    CollElem *f20;
} S_1827C;
typedef struct {
    u8 pad0[0x1827C];
    S_1827C *f1827C;
    u8 pad18280[0x1738];
    CollElem *f199B8[33];
} S_800c76b0;

extern Unaligned8 D_800b9338;
extern u8 D_801126f8[];
extern u32 D_80139e44;

extern u32 func_8006a75c(s32);
s32 func_8006aa50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6, s32 *arg7);
s32 func_8006b220(void *arg0);
s32 func_8006b264(void *arg0);

void func_8006a8f4(s32 *arg0, RectLike *arg1, s32 arg2, s32 *arg3) {
    Unaligned8 local = D_800b9338;
    s32 x = arg1->f0;
    s32 y = func_8006b220(arg1);
    s32 z = arg1->f2;
    s32 w = arg1->f4;
    s32 h = func_8006b264(arg1) - y;
    s32 d = arg1->f6;

    switch (func_8006a75c(arg2)) {
    case 0:
        func_8006aa50(arg0[0], arg0[2], x, z, w, d, &arg3[0], &arg3[2]);
        break;
    case 1:
        func_8006aa50(arg0[1], arg0[2], y, z, h, d, &arg3[1], &arg3[2]);
        break;
    case 2:
        func_8006aa50(arg0[0], arg0[1], x, y, w, h, &arg3[0], &arg3[1]);
        break;
    }
}

s32 func_8006aa50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 *arg6, s32 *arg7) {
    s32 temp_lo;
    s32 var_a0;

    temp_lo = (arg5 * (arg0 - arg2)) / arg4;
    var_a0 = 0;
    if (temp_lo < (arg1 - arg3)) {
        var_a0 = 2;
        if (-temp_lo < (arg1 - (arg3 + arg5))) {
            var_a0 = 3;
        }
    } else if (-temp_lo > (arg1 - (arg3 + arg5))) {
        var_a0 = 1;
    }
    switch (var_a0) {
    case 0:
        *arg6 = arg2 + arg4;
        break;
    case 1:
        *arg7 = arg3;
        break;
    case 2:
        *arg6 = arg2;
        break;
    case 3:
        *arg7 = arg3 + arg5;
        break;
    }
}

#define DIAG1(w, d, x1, y1, x2, y2, a0x, a0y, a1x, a1y, dx, dy) { \
    s32 va, vb, p1, p2, p3, p4, p5, p6, p7, p8; \
    va = (a0y) - (y1); va |= (((u32)va << 5) & 1U); p1 = (w) * va; \
    va = (a0x) - (x1); p2 = (d) * va; \
    vb = (a1y) - (y1); p3 = (w) * vb; \
    vb = (a1x) - (x1); p4 = (d) * vb; \
    va = (y1) - (a0y); p5 = (dx) * va; \
    va = (x1) - (a0x); p6 = (dy) * va; \
    vb = (y2) - (a0y); p7 = (dx) * vb; \
    vb = (x2) - (a0x); p8 = (dy) * vb; \
    vb = p1 - p2; \
    va = p3 - p4; \
    e = vb ^ va; \
    va = p5 - p6; \
    vb = p7 - p8; \
    va = va ^ vb; \
    e = e & va; \
}
#define DIAG2(w, d, x1, y1, x2, y2, a0x, a0y, a1x, a1y, dx, dy, lbl) { \
    s32 va, vb, p1, p2, p3, p4, p5, p6, p7, p8; \
    if (((u32)(x1) << 1) & 1U) { e = 0; } \
    va = (y2) - (a0y); p1 = (w) * va; \
    va = (a0x) - (x1); p2 = (d) * va; \
    va = (y2) - (a1y); p3 = (w) * va; \
    vb = (a1x) - (x1); p4 = (d) * vb; \
    va = (y2) - (a0y); p5 = (dx) * va; \
    va = (x1) - (a0x); p6 = (dy) * va; \
    vb = (y1) - (a0y); p7 = (dx) * vb; \
    vb = (x2) - (a0x); p8 = (dy) * vb; \
    vb = p1 - p2; \
    va = p3 - p4; \
    e = vb ^ va; \
    va = p5 - p6; \
    vb = p7 - p8; \
    va = va ^ vb; \
    e = e & va; \
}
s32 func_8006ab40(VECTOR *arg0, VECTOR *arg1, s32 arg2, s32 arg3) {
    extern GlobalC76B0 D_800c76b0;

    ColEntry *p = D_800c76b0.f1827C->f20;
    ColEntry *end = p + ((ColHeader *)p)->count;
    s32 e;

loop:
    p++;
    if (p == end) {
        goto ret0;
    }
    if ((p->flags & arg2) == 0) {
        goto loop;
    }
    if (D_801126f8[p->flags & 0xF] != 0) {
        goto loop;
    }

    D_80139e44 = 3;

    if ((u32)(arg0->vx - p->x) < p->w && (u32)(arg0->vz - p->z) < p->d) {
        D_80139e44 = 2;
    } else if ((u32)(arg1->vx - p->x) < p->w && (u32)(arg1->vz - p->z) < p->d) {
        D_80139e44 ^= 1;
    } else {
        s32 pz = p->z;
        s32 a0z = arg0->vz;
        s32 pw = p->w;
        s32 px = p->x;
        s32 a0x = arg0->vx;
        s32 pd = p->d;
        s32 a1z = arg1->vz;
        s32 a1x = arg1->vx;
        s32 dx = a0x - a1x;
        s32 dz = a0z - a1z;
        s32 pz2 = pz + pd;
        s32 px2 = px + pw;
        DIAG1(pw, pd, px, pz, px2, pz2, a0x, a0z, a1x, a1z, dx, dz);
        if (e >= 0) {
            DIAG2(pw, pd, px, pz, px2, pz2, a0x, a0z, a1x, a1z, dx, dz, w_xz);
            if (e >= 0) {
                goto loop;
            }
        }
    }

    if (arg3 == 0) {
        return 1;
    }

    {
        s32 mask = p->mask;
        s32 y_hi = 0;
        s32 y_lo;
        u16 yi;

        while (!(mask & 1)) {
            mask >>= 1;
            y_hi -= 1800;
        }
        yi = p->y_info;
        {
            s32 y_step = ((yi >> 6) & 0x1F) * 1800;
            y_lo = -((yi >> 11) * 100) - y_step;
        }

        if ((u32)(arg0->vy - y_lo) < (u32)(y_hi - y_lo) && (u32)(arg0->vz - p->z) < p->d) {
            goto yz_hit;
        }
        if (((u32)end << 1) & 1U) { e = 0; goto yz_a1; }
        if (((u32)end << 2) & 1U) { e = 1; goto yz_a1; }
    yz_a1:
        if ((u32)(arg1->vy - y_lo) < (u32)(y_hi - y_lo) && (u32)(arg1->vz - p->z) < p->d) {
        yz_hit:
            D_80139e44 ^= 2;
            goto check_xy;
        }
        {
            s32 a0y = arg0->vy;
            s32 pd = p->d;
            s32 pz = p->z;
            s32 a0z = arg0->vz;
            s32 dy = y_hi - y_lo;
            s32 a1y = arg1->vy;
            s32 a1z = arg1->vz;
            s32 dz = a0z - a1z;
            s32 dya = a0y - a1y;
            s32 pz2 = pz + pd;
            DIAG1(pd, dy, pz, y_lo, pz2, y_hi, a0z, a0y, a1z, a1y, dz, dya);
            if (e >= 0) {
                DIAG2(pd, dy, pz, y_lo, pz2, y_hi, a0z, a0y, a1z, a1y, dz, dya, w_yz);
                if (e >= 0) {
                    goto loop;
                }
            }
        }

    check_xy:
        if ((u32)(arg0->vy - y_lo) < (u32)(y_hi - y_lo) && (u32)(arg0->vx - p->x) < p->w) {
            goto xy_hit;
        }
        if (((u32)end << 3) & 1U) { e = 0; goto xy_a1; }
        if (((u32)end << 4) & 1U) { e = 1; goto xy_a1; }
    xy_a1:
        if ((u32)(arg1->vy - y_lo) < (u32)(y_hi - y_lo) && (u32)(arg1->vx - p->x) < p->w) {
        xy_hit:
            if (D_80139e44 == 0) {
                goto loop;
            }
            return 1;
        }
        {
            s32 a0y = arg0->vy;
            s32 pw = p->w;
            s32 px = p->x;
            s32 a0x = arg0->vx;
            s32 dy = y_hi - y_lo;
            s32 a1y = arg1->vy;
            s32 a1x = arg1->vx;
            s32 dx = a0x - a1x;
            s32 dya = a0y - a1y;
            s32 px2 = px + pw;
            DIAG1(pw, dy, px, y_lo, px2, y_hi, a0x, a0y, a1x, a1y, dx, dya);
            if (e >= 0) {
                DIAG2(pw, dy, px, y_lo, px2, y_hi, a0x, a0y, a1x, a1y, dx, dya, w_xy);
                if (e < 0) {
                    goto ret1;
                }
                goto loop;
            }
        }
        goto ret1;
    }
ret0:
    return 0;
ret1:
    return 1;
}

s32 func_8006b220(void *arg0) {
    u16 temp_a0;
    s32 v1;

    temp_a0 = (*(u16 *)((s8 *)(arg0) + (0xA)));
    v1 = ((temp_a0 >> 6) & 0x1F) * 0x708;
    return -((temp_a0 >> 0xB) * 0x64) - v1;
}

s32 func_8006b264(void *arg0) {
    s32 var_a0;
    s32 var_v1;

    var_v1 = (*(s32 *)((s8 *)(arg0) + (0xC)));
    var_a0 = 0;
    if (!(var_v1 & 1)) {
        do {
            var_v1 = var_v1 >> 1;
            var_a0 -= 0x708;
        } while (!(var_v1 & 1));
    }
    return var_a0;
}

void func_8006b28c(s32 arg0, s32 arg1, s32 arg2) {
    extern S_800c76b0 D_800c76b0;

    S_800c76b0 *g = &D_800c76b0;
    CollElem **dst = g->f199B8;
    CollElem *p;
    CollElem *end;
    s32 cnt;

    *dst = NULL;
    p = g->f1827C->f20;
    cnt = 0;
    end = p + p->count;
    goto next;
loop:
    if ((p->fA & arg0) && (p->f8 & arg1) && (p->fC & arg2)) {
        *dst++ = p;
        cnt++;
        *dst = NULL;
        if (cnt == 0x20) {
            return;
        }
    }
next:
    p++;
    if (p != end) {
        goto loop;
    }
}
