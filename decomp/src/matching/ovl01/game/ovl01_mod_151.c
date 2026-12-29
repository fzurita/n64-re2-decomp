/* Merged Pure-C TU: ovl01/game/ovl01_mod_153 (10 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x20F5B];
    u8 f20F5B;
} GlobalC76B0;
typedef struct {
    u8 pad0[0x2DC];
    u8 f2DC;
} SubD940;
typedef struct {
    u8 col;                 /* 0x000 */
    u8 row;                 /* 0x001 */
    u8 pad02[2];            /* 0x002 */
    u8 chars[360];          /* 0x004 */
    u8 colors[360];         /* 0x16C */
    u8 pad2D4;              /* 0x2D4 */
    s8 f2D5;                /* 0x2D5 */
    u8 delay;               /* 0x2D6 */
    u8 color;               /* 0x2D7 */
    u8 pad2D8[0x20];        /* 0x2D8 */
    u8 *str_start;          /* 0x2F8 */
    u8 *str_ptr;            /* 0x2FC */
} WorkD940;
typedef struct {
    u8 pad0[4];
    u8 f4[12][30];
    u8 f16c[12][30];
} S53c78;
typedef struct {
    s8 unk0;
    s8 unk1;
    u8 pad2[2];
    s8 unk4[0x168];
    s8 unk16C[0x16B];
    s8 unk2D7;
} S_8010d940;
typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
    u8 padC[3];
    s8 fF;
} Item53d7c;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    u8 arr1[360];
    u8 arr2[360];
    u8 pad2D4;
    u8 f2D5;
    u8 pad2D6;
    u8 f2D7;
    u8 pad2D8[0x48];
    s16 f320;
    s16 f322;
    u8 pad324[6];
    s16 f32A;
    u8 pad32C[3];
    s8 f32F;
    u8 pad330[0xF];
    s8 f33F;
    Item53d7c items[360];
} Obj53d7c;
typedef struct {
    u8 pad0[0x18200];
    s32 f18200;
    u8 pad18204[0x334];
    u8 f18538;
} GlobalC76B0_u7;
typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    void *f0C;
    u32 f10;
} Sprt20;
typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u8 f0C;
    u8 f0D;
    u8 f0E;
    u8 f0F;
} Entry16;

extern s32 D_8010d944;

extern void func_800537a4(s32, s32, s32, s32);
extern void func_80077adc(u32, s32);
extern void func_80082474(void *, void *, s32);
extern void func_80043620(void);
extern s32 func_800844e4(u32);
extern s32 func_80043988(s32, void *, s32, s32);
void func_80053c78(void);
s32 func_800540d4(void);

s32 func_80053844(s32 arg0, s32 arg1, u32 arg2, u32 arg3) {
    extern GlobalC76B0 D_800c76b0;
    extern SubD940 *D_8010d940;

    SubD940 *s = D_8010d940;

    switch (D_800c76b0.f20F5B) {
    case 0:
        if (s->f2DC < 13U) {
            func_800537a4(arg0, arg1, arg0 + s->f2DC * (arg2 / 12U), arg1 + s->f2DC * (arg3 / 12U));
            s->f2DC++;
            return 1;
        }
        s->f2DC = 0;
        D_800c76b0.f20F5B = 0;
        return 0;
    case 1:
        if (s->f2DC >= 13U) {
            s->f2DC = 0;
            D_800c76b0.f20F5B = 0;
            return 0;
        }
        func_800537a4(arg0, arg1, (arg0 + arg2) - ((u32)(s->f2DC * arg2) / 12U), (arg1 + arg3) - ((u32)(s->f2DC * arg3) / 12U));
        s->f2DC++;
        return 1;
    }
}

s32 func_80053994(u8 arg0) {
    return arg0 + 0x3F;
}

s32 func_800539a0(s32 arg0, u8 *arg1, s32 *arg2) {
    extern WorkD940 *D_8010d940;

    WorkD940 *w = D_8010d940;
    u8 printed;

    if (*arg2 != 0) {
        return 0;
    }

    if (w->str_start != arg1) {
        w->str_start = arg1;
        w->str_ptr = arg1;
        w->delay = 1;
    }

    w->delay--;
    if (w->delay != 0) {
        return 0;
    }

    w->delay = arg0;
    printed = 0;
    while (*w->str_ptr != 0) {
        switch (*w->str_ptr) {
            case ']':
                w->col = 0;
                w->row++;
                break;
            case '[':
                w->delay = (*++w->str_ptr - '0') * 100;
                w->delay += (*++w->str_ptr - '0') * 10;
                w->delay += *++w->str_ptr - '0';
                w->str_ptr++;
                return 0;
            case '^':
                w->str_ptr++;
                {
                    u8 n = (*w->str_ptr - '0') * 10;
                    w->str_ptr++;
                    n += *w->str_ptr - '0';
                    w->col -= n;
                }
                break;
            case '|':
                w->str_ptr++;
                w->color = *w->str_ptr - '0';
                break;
            default:
                printed = 1;
                {
                    s32 off = w->row * 30 + 4;
                    ((u8 *)w + off)[w->col] = *w->str_ptr;
                    off = w->row * 30 + 0x16C;
                    ((u8 *)w + off)[w->col] = w->color;
                }
                w->f2D5 = 0x10;
                w->col++;
                break;
        }
        if (w->col >= 30) {
            w->col = 0;
            w->row++;
        }
        if (w->row >= 12) {
            w->row--;
            func_80053c78();
        }
        func_80077adc(0x02100000, 0);
        w->str_ptr++;
        if (arg0 != 0 && printed != 0) {
            return 0;
        }
    }

    w->str_start = 0;
    *arg2 = 1;
    return 1;
}

s32 func_80053c4c(s32 arg0) {
    extern s32 D_8010d940;

    s32 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(D_8010d940) + (1))) * 0x1E;
    (*(s8 *)((s8 *)((D_8010d940 + ((*(u8 *)(D_8010d940)) + temp_v0))) + (4))) = (s8) arg0;
    return temp_v0;
}

void func_80053c78(void) {
    extern S53c78 *D_8010d940;

    u32 i;
    S53c78 *p = D_8010d940;

    for (i = 0; i < 11U; i++) {
        func_80082474(p->f4[i], p->f4[i + 1], 30);
        func_80082474(p->f16c[i], p->f16c[i + 1], 30);
    }
    for (i = 0; i < 30U; i++) {
        p->f4[11][i] = 0x20;
        p->f16c[11][i] = 0;
    }
}

void func_80053d38(void) {
    extern S_8010d940 *D_8010d940;

    S_8010d940 *p;
    s8 *var_a0;
    s8 *var_v1;
    u32 var_a1;

    p = D_8010d940;
    var_a0 = p->unk4;
    var_v1 = p->unk16C;
    for (var_a1 = 0; var_a1 < 0x168U; var_a1++) {
        *var_a0++ = 0x20;
        *var_v1++ = 0;
    }
    p->unk2D7 = 0;
    p->unk1 = 0;
    p->unk0 = 0;
}

void func_80053d7c(s32 arg0) {
    extern Obj53d7c *D_8010d940;

    Obj53d7c *s;
    Item53d7c *cur;
    Item53d7c *it;
    Item53d7c *end;
    u8 *p1;
    u8 *p2;
    u32 x;

    func_80043620();
    s = D_8010d940;
    p1 = s->arr1;
    p2 = s->arr2;
    it = s->items;
    end = &s->items[360];
    cur = s->items;
    do {
        u32 ch, r, t;
        it++;
        x = *p1++ - 0x20;
        ch = (u16)x;
        cur->f4 = 0x8000A;
        r = ch >> 5;
        t = r * 5;
        do { t <<= 9; } while (0);
        x = t | ((ch & 0x1F) * 8);
        cur->f8 = func_800844e4(x & 0xFEF8) + ((*p2++) << 5);
        cur->fF = arg0;
        cur++;
    } while (it < end);
    x = s->f0 * 8 + 16; s->f320 = x;
    s->f322 = s->f1 * 10 + 21;
    s->f2D5 = (s->f2D5 + 1) & 0x1F;
    s->f32A = s->f2D7;
    if (arg0 != 0) {
        s->f32F = s->f2D5 & 0x10;
    } else {
        s->f32F = 0;
    }
    s->f33F = arg0;
}

void func_80053eb8(s32 arg0) {
    extern GlobalC76B0_u7 D_800c76b0;
    extern u8 *D_8010d940;

    Sprt20 saved;
    u8 *base;
    Sprt20 *dst;
    Entry16 *src;
    Entry16 *end;
    Entry16 *mid;

    func_80043620();
    base = D_8010d940;
    dst = (Sprt20 *)(base + (D_800c76b0.f18538 * 0x1C70 + 0x19C0));
    src = (Entry16 *)(base + 0x300);
    end = src + arg0;
    mid = (Entry16 *)(base + 0x320);
    do {
        if (src->f0F != 0) {
            u32 d = src->f0D << 24;
            u8 c = src->f0E;
            u32 t = c + 0x64000000U;
            dst->f00 = d + t + (c << 8) + (c << 16);
            dst->f04 = src->f00;
            dst->f10 = src->f04;
            dst->f08 = src->f08;
            if (src->f0D != 0) {
                *((u8 *)dst + 3) = 2;
            } else {
                *((u8 *)dst + 3) = 0;
            }
            dst->f0C = &D_8010d944;
            if (src == mid) {
                saved = *dst;
            } else {
                D_800c76b0.f18200 = func_80043988(D_800c76b0.f18200, dst, 0, 0);
            }
            dst++;
        }
        src++;
    } while (src < end);
    if (*(u8 *)(base + 0x32F) != 0) {
        D_800c76b0.f18200 = func_80043988(D_800c76b0.f18200, &saved, 0, 0);
    }
    func_800540d4();
}

void func_80054084(void *arg0, void *arg1) {
    (*(s32 *)(arg0)) = (s32) (*(s32 *)(arg1));
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg1) + (4)));
    (*(s32 *)((s8 *)(arg0) + (8))) = (s32) ((*(s32 *)((s8 *)(arg1) + (8))) + (*(u16 *)((s8 *)(arg1) + (0xA))));
    (*(s32 *)((s8 *)(arg0) + (0xC))) = (s32) (((*(u8 *)((s8 *)(arg1) + (0xC))) << 0x18) + ((*(u8 *)((s8 *)(arg1) + (0xD))) << 0x10) + ((*(u8 *)((s8 *)(arg1) + (0xE))) << 8) + (*(u8 *)((s8 *)(arg1) + (0xF))));
}

s32 func_800540d4(void) {
    s32 var_v0;

    var_v0 = 8;
    do {
        var_v0 -= 1;
    } while (var_v0 != 0);
}
