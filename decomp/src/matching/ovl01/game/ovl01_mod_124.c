/* Merged Pure-C TU: ovl01/game/ovl01_mod_124 (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    s32 fmt;
    u32 pitch;
    u8 pad8[0xC];
    u32 img;
    u32 tlut;
} Tex43988;
typedef struct {
    union {
        s32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 mode;
        } c;
    } tag;
    u16 x;
    u16 y;
    u8 u;
    u8 v;
    u16 tlut_off;
    Tex43988 *tex;
    u16 w;
    u16 h;
} Spr43988;
typedef struct {
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f_0;
    u32 f_4;          /* 0x04 */
    u8 pad_8[0xC];
    u32 f_14;         /* 0x14 */
    u32 f_18;         /* 0x18 */
} Tex44;
typedef struct {
    union {
        u32 rgba;
        struct {
            u8 r, g, b, a;
        } c;
    } u;
    s16 x0;           /* 0x04 */
    s16 y0;           /* 0x06 */
    u8 u0;            /* 0x08 */
    u8 v0;            /* 0x09 */
    u16 f_A;          /* 0x0A */
    u8 pad_C[0xE];
    u16 f_1A;         /* 0x1A */
    s16 x1;           /* 0x1C */
    s16 y1;           /* 0x1E */
    u8 u1;            /* 0x20 */
    u8 v1;            /* 0x21 */
    u16 f_22;         /* 0x22 */
    Tex44 *tex;       /* 0x24 */
} Spr44;
typedef struct {
    u32 f_0;          /* 0x00 */
    u32 f_4;          /* 0x04 */
    u8 pad_8[0xC];
    u32 f_14;         /* 0x14 */
    u32 f_18;         /* 0x18 */
} Tex44_u2;
typedef struct {
    union {
        u32 rgba;
        struct {
            u8 r, g, b, a;
        } c;
    } u;
    s16 x0;           /* 0x04 */
    s16 y0;           /* 0x06 */
    u8 u0;            /* 0x08 */
    u8 v0;            /* 0x09 */
    u16 f_A;          /* 0x0A */
    s16 x1;           /* 0x0C */
    s16 y1;           /* 0x0E */
    u8 u1;            /* 0x10 */
    u8 v1;            /* 0x11 */
    u16 f_12;         /* 0x12 */
    s16 x2;           /* 0x14 */
    s16 y2;           /* 0x16 */
    u8 u2;            /* 0x18 */
    u8 v2;            /* 0x19 */
    u16 f_1A;         /* 0x1A */
    s16 x3;           /* 0x1C */
    s16 y3;           /* 0x1E */
    u8 u3;            /* 0x20 */
    u8 v3;            /* 0x21 */
    u16 f_22;         /* 0x22 */
    Tex44_u2 *tex;       /* 0x24 */
} Spr44_u2;
typedef struct {
    s32 fmt;
    u32 pitch;
    u8 pad8[0xC];
    u8 *img;
    u32 tlut;
} Tex46208;
typedef struct {
    union {
        s32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 mode;
        } c;
    } tag;
    s16 x0;
    u16 y0;
    u8 u0;
    u8 v0;
    u16 tlut_off;
    u8 padC[4];
    s16 x1;
    u16 y1;
    u8 pad14[8];
    s16 x2;
    u16 y2;
    u8 pad20[8];
    s16 x3;
    u16 y3;
    u8 u3;
    u8 v3;
    u16 pad2E;
    Tex46208 *tex;
} Poly46208;

extern u16 D_800efd90;
extern s32 D_800efd94;
extern s32 D_800efd98;
extern u32 D_800efd9c;
extern u32 D_800efda0;
extern s32 D_800efda4;
extern Gfx D_800efdf0[];
extern Gfx D_800efe68[];
extern f32 D_801127f8;
extern f32 D_801127fc;
extern Gfx D_800dd4c0[];
extern Gfx D_800efec8[];
extern Gfx D_800eff40[];

#define EMIT(gdl, a, b) { Gfx *_g = (gdl)++; _g->w0 = (a); _g->w1 = (b); }
Gfx *func_80043988(Gfx *gdl, Spr43988 *spr, u16 arg2, u16 arg3) {
    u16 cur_y = 0;
    u16 h;
    u16 y;
    u8 v;
    u16 x1;
    u16 x;
    u16 w;
    u8 u;
    u16 u_rem;
    u16 tile_w;
    u16 tile_h;
    u16 dst_h;
    f32 sx;
    f32 sy;
    Tex43988 *tex;

    D_800efd90 = 0;
    v = spr->v;
    w = arg2;
    if (w == 0) {
        w = spr->w;
    }
    h = arg3;
    if (h == 0) {
        h = spr->h;
    }
    if (w != 0 && h != 0) {
        x = spr->x;
        y = spr->y;
        if (arg2 != 0) {
            sx = (f32)arg2 / (f32)spr->w;
        } else {
            sx = 1.0f;
        }
        if (arg3 != 0) {
            sy = (f32)arg3 / (f32)spr->h;
        } else {
            sy = 1.0f;
        }
        tex = spr->tex;
        if ((s16)x < 0) {
            if (w <= -(s16)x) {
                return gdl;
            }
            w += x;
            u = spr->u - x;
            x = 0;
        } else {
            u = spr->u;
        }

        if (tex->fmt == 1) {
            u_rem = u & 7;
            tile_w = (u_rem + w + 7) & ~7;
            u &= ~7;
            if (tile_w * h > 0x800) {
                tile_h = 0x800 / tile_w;
                dst_h = (u32)((f32)tile_h / sy);
            } else {
                tile_h = dst_h = h;
            }
        } else if (tex->fmt == 0 || (tex->fmt & 0xFF) == 0xFF) {
            u_rem = u & 0xF;
            tile_w = (u_rem + w + 0xF) & ~0xF;
            u &= ~0xF;
            if (tile_w * h > 0x1000) {
                tile_h = (0x1000 / tile_w) & ~0xF;
                dst_h = (u32)((f32)tile_h / sy);
            } else {
                tile_h = dst_h = h;
            }
        }

        x1 = x + spr->w;
        if (D_800efd94 == -1 || D_800efda4 != 1) {
            if (D_800efd90 == 0) {
                EMIT(gdl, 0xE7000000, 0);
                D_800efd90 = 1;
            }
            EMIT(gdl, 0xDE000000, (u32)D_800efdf0);
            EMIT(gdl, 0xD7000002, 0x80008000);
            D_800efda4 = 1;
        } else {
            if (D_800efd90 == 0) {
                EMIT(gdl, 0xE7000000, 0);
                D_800efd90 = 1;
            }
            EMIT(gdl, 0xDE000000, (u32)D_800efe68);
        }

        if (D_800efd94 != spr->tag.word || D_800efd98 != tex->fmt) {
            switch (spr->tag.c.mode) {
                case 3:
                    EMIT(gdl, 0xE200001C, 0x0F0A4000);
                    EMIT(gdl, 0xFA000000,
                         (((spr->tag.c.r * 2 - 1) & 0xFF) << 24) |
                         (((spr->tag.c.g * 2 - 1) & 0xFF) << 16) |
                         (((spr->tag.c.b * 2 - 1) & 0xFF) << 8));
                    EMIT(gdl, 0xFC11FE23, 0xFFFFF3F9);
                    break;
                case 0:
                    EMIT(gdl, 0xE200001C, 0x005041C8);
                    EMIT(gdl, 0xFA000000,
                         (((spr->tag.c.r * 2 - 1) & 0xFF) << 24) |
                         (((spr->tag.c.g * 2 - 1) & 0xFF) << 16) |
                         (((spr->tag.c.b * 2 - 1) & 0xFF) << 8));
                    EMIT(gdl, 0xFC11FE23, 0xFFFFF3F9);
                    break;
                case 1:
                    EMIT(gdl, 0xE200001C, 0x00504240);
                    EMIT(gdl, 0xFA000000, 0x3E3E3E5C);
                    EMIT(gdl, 0xFCF197E3, 0x112FFFFF);
                    break;
                case 2:
                default: {
                    u32 alpha;
                    EMIT(gdl, 0xE200001C, 0x00504240);
                    alpha = spr->tag.c.r + (spr->tag.c.r >> 1);
                    EMIT(gdl, 0xFA000000, (alpha < 0xFFU) ? ((alpha & 0xFF) | 0xBCBCBC00) : 0xBCBCBCFF);
                    EMIT(gdl, 0xFCFF97FF, 0xFF2CFE7F);
                    break;
                }
            }
            D_800efd94 = spr->tag.word;
            D_800efd98 = tex->fmt;
        }

        for (;;) {
            u16 y1;
            u16 sx0, sx1;
            u16 sy0, sy1;
            if (cur_y >= h) {
                break;
            }
            if (cur_y + tile_h < h) {
                cur_y += tile_h;
            } else {
                tile_h = h - cur_y;
                dst_h = (u32)((f32)tile_h / sy);
                cur_y += tile_h;
            }
            y1 = y + dst_h;

            if (tex->fmt == 1) {
                u32 addr = tex->img + u + tex->pitch * v;
                if (D_800efd9c != (addr | ((u32)tile_w << 16))) {
                    EMIT(gdl, 0xFD480000 | ((tex->pitch - 1) & 0xFFF), addr);
                    EMIT(gdl, ((((s32)(tile_w + 7) >> 3) & 0x1FF) << 9) | 0xF5480000, 0x07080200);
                    EMIT(gdl, 0xE6000000, 0);
                    EMIT(gdl, 0xF4000000, 0x07000000 | ((((tile_w - 1) * 4) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
                    EMIT(gdl, 0xE7000000, 0);
                    EMIT(gdl, ((((s32)(tile_w + 7) >> 3) & 0x1FF) << 9) | 0xF5480000, 0x00080200);
                    EMIT(gdl, 0xF2000000, ((((tile_w - 1) * 4) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
                }
                if (D_800efda0 != tex->tlut + spr->tlut_off) {
                    EMIT(gdl, 0xFD100000, tex->tlut + spr->tlut_off);
                    EMIT(gdl, 0xE8000000, 0);
                    EMIT(gdl, 0xF5000100, 0x07000000);
                    EMIT(gdl, 0xE6000000, 0);
                    EMIT(gdl, 0xF0000000, 0x073FC000);
                    EMIT(gdl, 0xE7000000, 0);
                    D_800efda0 = tex->tlut + spr->tlut_off;
                }
            } else if (tex->fmt == 0) {
                u32 addr = tex->img + ((u32)u >> 1) + (tex->pitch >> 1) * v;
                if (D_800efd9c != (addr | ((u32)tile_w << 16))) {
                    EMIT(gdl, 0xFD480000 | (((tex->pitch >> 1) - 1) & 0xFFF), addr);
                    EMIT(gdl, ((((s32)(((u32)tile_w >> 1) + 7) >> 3) & 0x1FF) << 9) | 0xF5480000, 0x07080200);
                    EMIT(gdl, 0xE6000000, 0);
                    EMIT(gdl, 0xF4000000, 0x07000000 | ((((tile_w - 1) * 2) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
                    EMIT(gdl, 0xE7000000, 0);
                    EMIT(gdl, ((((s32)(((u32)tile_w >> 1) + 7) >> 3) & 0x1FF) << 9) | 0xF5400000, 0x00F80200);
                    EMIT(gdl, 0xF2000000, ((((tile_w - 1) * 4) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
                }
                if (D_800efda0 != tex->tlut + spr->tlut_off) {
                    EMIT(gdl, 0xFD100000, tex->tlut + spr->tlut_off);
                    EMIT(gdl, 0xE8000000, 0);
                    EMIT(gdl, 0xF50001F0, 0x07000000);
                    EMIT(gdl, 0xE6000000, 0);
                    EMIT(gdl, 0xF0000000, 0x0703C000);
                    EMIT(gdl, 0xE7000000, 0);
                    D_800efda0 = tex->tlut + spr->tlut_off;
                }
            }

            sx0 = (u32)((f32)x * D_801127f8);
            sx1 = (u32)((f32)x1 * D_801127f8);
            sy0 = (u32)((f32)y * D_801127fc);
            sy1 = (u32)((f32)y1 * D_801127fc);

            if (spr->w != 0 && spr->h != 0 && sy0 != sy1) {
                EMIT(gdl, 0xE4000000 | (((sx1 * 4) & 0xFFC) << 12) | ((sy1 * 4) & 0xFFF),
                          (((sx0 * 4) & 0xFFC) << 12) | ((sy0 * 4) & 0xFFF));
                EMIT(gdl, 0xE1000000, (u32)u_rem << 21);
                EMIT(gdl, 0xF1000000,
                     ((u32)(((f64)sx * 1024.0) / (f64)D_801127f8) << 16) |
                     ((u32)((f64)((f32)tile_h / (f32)(sy1 - sy0)) * 1024.0) & 0xFFFF));
            }
            v += tile_h;
            y += dst_h;
        }
    }
    return gdl;
}

#define GBI(dl, a, b) { Gfx *_g = (dl)++; _g->w0 = (a); _g->w1 = (b); }
Gfx *func_80044548(Gfx *dl, Spr44 *arg1) {
    Tex44 *tex;
    s16 sx0, sx1, sy0, sy1;
    u16 sw, sh;
    u16 tu, tv, tw, th;
    f32 scale_x;
    u16 slices;
    s32 u_rem;
    s32 load_w;

    if (dl > D_800dd4c0) {
        return dl;
    }

    tex = arg1->tex;
    D_800efd90 = 0;
    arg1->f_22 = 0;
    slices = 1;

    if (arg1->x0 > arg1->x1) {
        sx1 = arg1->x0;
        sx0 = arg1->x1;
    } else {
        sx0 = arg1->x0;
        sx1 = arg1->x1;
    }

    if (arg1->y0 > arg1->y1) {
        sy1 = arg1->y0;
        sy0 = arg1->y1;
    } else {
        sy0 = arg1->y0;
        sy1 = arg1->y1;
    }

    if (sx1 < 0 || sy1 < 0 || sx0 >= 320 || sy0 >= 240) {
        return dl;
    }

    sx0 = (s32)(sx0 * D_801127f8);
    sx1 = (s32)(sx1 * D_801127f8);
    sy0 = (s32)(sy0 * D_801127fc);
    sy1 = (s32)(sy1 * D_801127fc);
    sw = sx1 - sx0;
    sh = sy1 - sy0;
    tu = arg1->u0;
    tw = arg1->u1 - tu;
    tv = arg1->v0;
    th = arg1->v1 - tv;
    scale_x = (f32)tw / (f32)sw;
    if (sx0 < 0) {
        s16 cut = (s32)(sx0 * scale_x);
        if (-cut >= tw) {
            return dl;
        }
        tu -= cut;
        sx0 = 0;
    }
    if (sy0 < 0) {
        s16 cut = -(s32)(sy0 * scale_x);
        if (cut >= th) {
            return dl;
        }
        tv += cut;
        sy0 = 0;
    }

    u_rem = tu & 0xF;
    load_w = tw;
    load_w = (load_w + u_rem + 0xF) & 0xFFF0;
    tu &= 0xFFF0;
    if (load_w * th > 0x1000) {
        th >>= 1;
        sh >>= 1;
        sy1 = sy0 + sh;
        slices = 2;
    }

    if (D_800efd94 == -1 || D_800efda4 != 1) {
        if (D_800efd90 == 0) {
            GBI(dl, 0xE7000000, 0);
            D_800efd90 = 1;
        }
        GBI(dl, 0xDE000000, (u32)D_800efdf0);
        GBI(dl, 0xD7000002, 0x80008000);
        D_800efda4 = 1;
    } else {
        if (D_800efd90 == 0) {
            GBI(dl, 0xE7000000, 0);
            D_800efd90 = 1;
        }
        GBI(dl, 0xDE000000, (u32)D_800efe68);
    }

    if ((u32)D_800efd94 != arg1->u.rgba || (u32)D_800efd98 != tex->f_0.w) {
        u8 mode;
        if (D_800efd90 == 0) {
            GBI(dl, 0xE7000000, 0);
            D_800efd90 = 1;
        }
        mode = arg1->u.c.a;
        switch (mode & 0xF) {
        case 0:
            if (!((tex->f_0.w != 0 && !(mode & 0x10)) || (mode & 0x20))) {
                GBI(dl, 0xE200001C, 0x005049D8);
                GBI(dl, 0xFCFFFFFF, 0xFFFCF279);
            } else {
                u16 c;
                u32 a;
                u16 *p;
                GBI(dl, 0xE200001C, 0x005048D0);
                p = (u16 *)(tex->f_18 + arg1->f_A);
                c = p[tex->f_0.b.b0];
                a = tex->f_0.b.b1;
                arg1->u.c.r = (c & 0xF800) >> 8;
                arg1->u.c.g = (c & 0x07C0) >> 3;
                arg1->u.c.b = (c & 0x003E) << 2;
                GBI(dl, 0xFA000000,
                    (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | a);
                GBI(dl, 0xFC119623, 0xFF2FFFFF);
            }
            break;
        case 1:
            if (!((tex->f_0.w != 0 && !(mode & 0x10)) || (mode & 0x20))) {
                GBI(dl, 0xE200001C, 0x005049D8);
                GBI(dl, 0xFA000000, 0x3E3E3E5C);
                GBI(dl, 0xFCF197E3, 0x112FFFFF);
            } else {
                GBI(dl, 0xE200001C, 0x005048D0);
                arg1->u.c.b = 0;
                arg1->u.c.g = 0;
                arg1->u.c.r = 0;
                GBI(dl, 0xFA000000,
                    (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | 0x9E);
                GBI(dl, 0xFC119623, 0xFF2FFFFF);
            }
            break;
        case 2:
        default:
            GBI(dl, 0xE200001C, 0x005048D0);
            if (!((tex->f_0.w != 0 && !(arg1->u.c.a & 0x10)) || (arg1->u.c.a & 0x20))) {
                GBI(dl, 0xFA000000, 0x80808058);
                GBI(dl, 0xFCFF97FF, 0xFF2CFE7F);
            } else {
                u16 *p = (u16 *)(tex->f_18 + arg1->f_A);
                u16 c = p[tex->f_0.b.b0];
                u32 a = tex->f_0.b.b1;
                arg1->u.c.r = (c & 0xF800) >> 8;
                arg1->u.c.g = (c & 0x07C0) >> 3;
                arg1->u.c.b = (c & 0x003E) << 2;
                GBI(dl, 0xFA000000,
                    (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | a);
                GBI(dl, 0xFC119623, 0xFF2FFFFF);
            }
            break;
        }
        D_800efd94 = arg1->u.rgba;
        D_800efd98 = tex->f_0.w;
    }

    if (!((tex->f_0.w != 0 && !(arg1->u.c.a & 0x10)) || (arg1->u.c.a & 0x20))) {
        u32 pal = tex->f_18 + arg1->f_A;
        if (D_800efda0 != pal) {
            D_800efda0 = pal;
            GBI(dl, 0xFD100000, pal);
            GBI(dl, 0xE8000000, 0);
            GBI(dl, 0xF5000100, 0x07000000);
            GBI(dl, 0xE6000000, 0);
            GBI(dl, 0xF0000000, 0x0703C000);
            GBI(dl, 0xE7000000, 0);
        }
    } else {
        D_800efda0 = (u32)-1;
        GBI(dl, 0xE3001001, 0);
    }

    {
        while (1) {
            u32 img;
            if (slices == 0) {
                break;
            }
            if (dl > D_800dd4c0) {
                return dl;
            }
            img = tex->f_14 + (tu >> 1) + (tex->f_4 >> 1) * tv;
            if (tex->f_0.w == 0 && !(arg1->u.c.a & 0x20)) {
                GBI(dl, 0xFD480000 | (((tex->f_4 >> 1) - 1) & 0xFFF), img);
                GBI(dl, 0xF5480000 | (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9), 0x07080200);
                GBI(dl, 0xE6000000, 0);
                GBI(dl, 0xF4000000,
                    0x07000000 | ((((load_w - 1) << 1) & 0xFFF) << 12) | (((th - 1) << 2) & 0xFFF));
                GBI(dl, 0xE7000000, 0);
                GBI(dl, 0xF5400000 | (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9), 0x00080200);
                GBI(dl, 0xF2000000, ((((load_w - 1) << 2) & 0xFFF) << 12) | (((th - 1) << 2) & 0xFFF));
            } else {
                GBI(dl, 0xFD880000 | (((tex->f_4 >> 1) - 1) & 0xFFF), img);
                GBI(dl, 0xF5880000 | (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9), 0x07080200);
                GBI(dl, 0xE6000000, 0);
                GBI(dl, 0xF4000000,
                    0x07000000 | ((((load_w - 1) << 1) & 0xFFF) << 12) | (((th - 1) << 2) & 0xFFF));
                GBI(dl, 0xE7000000, 0);
                GBI(dl, 0xF5800000 | (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9), 0x00080200);
                GBI(dl, 0xF2000000, ((((load_w - 1) << 2) & 0xFFF) << 12) | (((th - 1) << 2) & 0xFFF));
            }
            D_800efd9c = img;
            if (sw != 0 && sh != 0) {
                f64 k1024 = 1024.0;
                GBI(dl, 0xEE000000, (arg1->f_1A << 16) | 1);
                GBI(dl, 0xE4000000 | (((sx1 << 2) & 0xFFC) << 12) | ((sy1 << 2) & 0xFFC),
                    (((sx0 << 2) & 0xFFC) << 12) | ((sy0 << 2) & 0xFFC));
                GBI(dl, 0xE1000000, u_rem << 21);
                GBI(dl, 0xF1000000,
                    ((s32)(((f64)tw * k1024) / (f64)sw) << 16) |
                        ((s32)(((f64)th * k1024) / (f64)sh) & 0xFFFF));
            }
            slices--;
            sy0 += sh;
            sy1 += sh;
            tv += th;
        }
    }

    return dl;
}

Gfx *func_80044fdc(Gfx *dl, Spr44_u2 *arg1, u8 arg2) {
    extern u8 D_800efda8[];

    s16 x0, y0, x1, y1, x2, y2, x3, y3;
    s16 u0, v0;
    s16 tw, th;
    s16 dx, dy;
    Tex44_u2 *tex;
    f32 scale_y;
    u16 u_rem;
    u16 load_w;
    s16 strip_h;
    u16 sx0, sx1, sx2, sx3;
    u16 sy0, sy1, sy2, sy3;
    s16 cur_v;
    u16 v_off0, v_off1;

    if (dl > D_800dd4c0) {
        return dl;
    }

    D_800efd90 = 0;
    y0 = arg1->y0;
    x0 = arg1->x0;
    x1 = arg1->x1;
    x2 = arg1->x2;
    x3 = arg1->x3;
    y1 = arg1->y1;
    y2 = arg1->y2;
    y3 = arg1->y3;

    if (x0 >= 320 && x1 >= 320 && x2 >= 320 && x3 >= 320) {
        return dl;
    }
    if (y0 >= 240 && y1 >= 240 && y2 >= 240 && y3 >= 240) {
        return dl;
    }
    if (x0 < 0 && x1 < 0 && x2 < 0 && x3 < 0) {
        return dl;
    }
    if (y0 < 0 && y1 < 0 && y2 < 0 && y3 < 0) {
        return dl;
    }

    {
        u8 u3, v3;
        u0 = arg1->u0;
        u3 = arg1->u3;
        v0 = arg1->v0;
        v3 = arg1->v3;
        tex = arg1->tex;
        tw = (u0 < u3) ? (u3 - u0) : (u0 - u3);
        if (tw == 0) {
            return dl;
        }
        th = (v0 < v3) ? (v3 - v0) : (v0 - v3);
        if (th == 0) {
            return dl;
        }
    }

    dx = (x3 > x0) ? (x3 - x0) : (x0 - x3);
    if (dx == 0) {
        x0 = x3 + 1;
    }
    dy = (y3 > y0) ? (y3 - y0) : (y0 - y3);
    if (dy == 0) {
        dy = 1;
        y0 = y3 + 1;
    }

    scale_y = (D_801127fc * (f32)dy) / (f32)th;

    if (tex->f_0 == 1) {
        u_rem = u0 & 7;
        u0 &= ~7;
        load_w = (tw + (u_rem + 15)) & ~7;
        if (load_w * th > 0x800) {
            strip_h = 0x800 / load_w;
        } else {
            strip_h = th;
        }
    } else if (tex->f_0 == 0 || (tex->f_0 & 0xFF) == 0xFF) {
        u_rem = u0 & 0xF;
        u0 &= ~0xF;
        load_w = (tw + (u_rem + 15)) & ~0xF;
        if (load_w * th > 0x1000) {
            strip_h = 0x1000 / load_w;
        } else {
            strip_h = th;
        }
    }

    sy0 = (u16)(y0 * D_801127fc);
    sy1 = (u16)(y1 * D_801127fc);
    sy2 = (u16)(y2 * D_801127fc);
    sy3 = (u16)(y3 * D_801127fc);
    sx0 = (u16)(x0 * D_801127f8);
    sx1 = (u16)(x1 * D_801127f8);
    sx2 = (u16)(x2 * D_801127f8);
    sx3 = (u16)(x3 * D_801127f8);

    cur_v = 0;
    v_off0 = 0;
    v_off1 = strip_h;

    if (D_800efd90 == 0) {
        GBI(dl, 0xE7000000, 0);
        D_800efd90 = 1;
    }

    if (D_800efd94 == -1 || D_800efda4 != 1) {
        if (arg2 != 0) {
            GBI(dl, 0xDE000000, (u32)D_800efec8);
        } else {
            GBI(dl, 0xDE000000, (u32)D_800efdf0);
        }
        GBI(dl, 0xD7000002, 0x80008000);
        D_800efda4 = 1;
    } else {
        if (arg2 != 0) {
            GBI(dl, 0xDE000000, (u32)D_800eff40);
        } else {
            GBI(dl, 0xDE000000, (u32)D_800efe68);
        }
    }

    if ((u32)D_800efd94 != arg1->u.rgba || (u32)D_800efd98 != tex->f_0) {
        GBI(dl, 0xE7000000, 0);
        switch (arg1->u.c.a) {
        case 0:
            if (arg1->f_1A != 0) {
                if (arg2 != 0) {
                    GBI(dl, 0xE200001C, 0x00504A70);
                } else {
                    GBI(dl, 0xE200001C, 0x00504A50);
                }
            } else {
                GBI(dl, 0xE200001C, 0x00504240);
            }
            GBI(dl, 0xFA000000,
                (((arg1->u.c.r * 2 - 1) & 0xFF) << 24) |
                (((arg1->u.c.g * 2 - 1) & 0xFF) << 16) |
                (((arg1->u.c.b * 2 - 1) & 0xFF) << 8));
            GBI(dl, 0xFC11FE23, 0xFFFFF3F9);
            break;
        case 1:
            if (arg1->f_1A != 0) {
                GBI(dl, 0xE200001C, 0x00504A50);
            } else {
                GBI(dl, 0xE200001C, 0x00504240);
            }
            GBI(dl, 0xFA000000, 0xFFFFFF5C);
            GBI(dl, 0xFC6196C3, 0x112FFFFF);
            break;
        case 4:
            if (arg1->f_1A != 0) {
                GBI(dl, 0xE200001C, 0x00504A50);
            } else {
                GBI(dl, 0xE200001C, 0x00504240);
            }
            GBI(dl, 0xFA000000, arg1->u.c.b);
            GBI(dl, 0xFCFF97FF, 0xFF2CFE7F);
            break;
        case 2:
        default:
            if (arg2 != 0) {
                GBI(dl, 0xE200001C, 0x00504A70);
            } else {
                GBI(dl, 0xE200001C, 0x005048D0);
            }
            if ((tex->f_0 & 0xFF) == 0xFF) {
                u32 p = tex->f_18 + arg1->f_A;
                u16 c = *(u16 *)(((tex->f_0 >> 24) << 1) + p);
                u32 a = (tex->f_0 >> 16) & 0xFF;
                arg1->u.c.r = ((c & 0xF800) >> 8) + 1;
                arg1->u.c.g = ((c & 0x07C0) >> 3) + 1;
                arg1->u.c.b = ((c & 0x003E) << 2) + 1;
                GBI(dl, 0xFA000000,
                    (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | a);
            } else {
                GBI(dl, 0xFA000000,
                    (((arg1->u.c.r * 2 - 1) & 0xFF) << 24) |
                    (((arg1->u.c.g * 2 - 1) & 0xFF) << 16) |
                    (((arg1->u.c.b * 2 - 1) & 0xFF) << 8) | 0x8A);
            }
            GBI(dl, 0xFC119623, 0xFF2FFFFF);
            break;
        }
        D_800efd94 = arg1->u.rgba;
        D_800efd98 = tex->f_0;
    }

    {
        s32 th_i = th;
        while (1) {
            u16 py0, py1, py2, py3;
            u16 u_shift;
            if (cur_v >= th_i) {
                break;
            }
            if (dl > D_800dd4c0) {
                return dl;
            }
            if (v_off0 != 0) {
                u16 dy0 = sy0 + (u16)(v_off0 * scale_y);
                py1 = dy0;
                py0 = dy0;
            } else {
                py0 = sy0;
                py1 = sy1;
            }
            if (cur_v + strip_h < th_i) {
                u16 dy1;
                cur_v += strip_h;
                dy1 = sy0 + (u16)(v_off1 * scale_y);
                py3 = dy1;
                py2 = dy1;
            } else {
                strip_h = th - cur_v;
                cur_v += strip_h;
                py2 = sy2;
                py3 = sy3;
            }

            if (tex->f_0 == 1) {
                u32 addr = tex->f_14 + u0 + tex->f_4 * v0;
                u_shift = (u_rem + addr) & 7;
                addr &= ~7;
                if (D_800efd9c != (addr | ((u32)load_w << 16))) {
                    u32 line = ((((load_w) + 7) >> 3) & 0x1FF) << 9;
                    u32 lrs, lrt, lrt7;
                    GBI(dl, 0xFD480000 | ((tex->f_4 - 1) & 0xFFF), addr);
                    GBI(dl, 0xF5480000 | line, 0x07080200);
                    D_800efd9c = addr | ((u32)load_w << 16);
                    GBI(dl, 0xE6000000, 0);
                    lrs = (((load_w - 1) << 2) & 0xFFF) << 12;
                    lrt = ((strip_h - 1) << 2) & 0xFFF;
                    lrt7 = lrt | 0x07000000;
                    GBI(dl, 0xF4000000, lrs | lrt7);
                    GBI(dl, 0xE7000000, 0);
                    GBI(dl, 0xF5480000 | line, 0x00080200);
                    GBI(dl, 0xF2000000,
                        ((((load_w - 1) << 2) & 0xFFF) << 12) | lrt);
                }
                if (D_800efda0 != tex->f_18 + arg1->f_A) {
                    GBI(dl, 0xFD100000, tex->f_18 + arg1->f_A);
                    GBI(dl, 0xE8000000, 0);
                    GBI(dl, 0xF5000100, 0x07000000);
                    GBI(dl, 0xE6000000, 0);
                    GBI(dl, 0xF0000000, 0x073FC000);
                    GBI(dl, 0xE7000000, 0);
                    D_800efda0 = tex->f_18 + arg1->f_A;
                }
            } else if (tex->f_0 == 0) {
                u32 addr = tex->f_14 + (u0 >> 1) + (tex->f_4 >> 1) * v0;
                u_shift = u_rem + ((addr & 7) << 1);
                addr &= ~7;
                if (D_800efd9c != (addr | ((u32)load_w << 16))) {
                    u32 line = (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9);
                    u32 lrs, lrt, lrt7;
                    GBI(dl, 0xFD480000 | (((tex->f_4 >> 1) - 1) & 0xFFF), addr);
                    GBI(dl, 0xF5480000 | line, 0x07080200);
                    D_800efd9c = addr | ((u32)load_w << 16);
                    GBI(dl, 0xE6000000, 0);
                    lrs = (((load_w - 1) << 1) & 0xFFF) << 12;
                    lrt = ((strip_h - 1) << 2) & 0xFFF;
                    lrt7 = lrt | 0x07000000;
                    GBI(dl, 0xF4000000, lrs | lrt7);
                    GBI(dl, 0xE7000000, 0);
                    GBI(dl, 0xF5400000 | line, 0x00F80200);
                    GBI(dl, 0xF2000000,
                        ((((load_w - 1) << 2) & 0xFFF) << 12) | lrt);
                }
                if (D_800efda0 != tex->f_18 + arg1->f_A) {
                    GBI(dl, 0xFD100000, tex->f_18 + arg1->f_A);
                    GBI(dl, 0xE8000000, 0);
                    GBI(dl, 0xF50001F0, 0x07000000);
                    GBI(dl, 0xE6000000, 0);
                    GBI(dl, 0xF0000000, 0x0703C000);
                    GBI(dl, 0xE7000000, 0);
                    D_800efda0 = tex->f_18 + arg1->f_A;
                }
            } else if ((tex->f_0 & 0xFF) == 0xFF) {
                u32 raw = tex->f_14 + (u0 >> 1) + (tex->f_4 >> 1) * v0;
                u32 addr;
                GBI(dl, 0xE3001001, 0);
                D_800efda0 = (u32)-1;
                u_shift = u_rem + ((raw & 7) << 1);
                addr = raw & ~7;
                if (D_800efd9c != (addr | ((u32)load_w << 16))) {
                    u32 line = (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9);
                    u32 lrs, lrt, lrt7;
                    D_800efd9c = addr | ((u32)load_w << 16);
                    GBI(dl, 0xFD880000 | (((tex->f_4 >> 1) - 1) & 0xFFF), addr);
                    lrs = (((load_w - 1) << 1) & 0xFFF) << 12;
                    lrt = ((strip_h - 1) << 2) & 0xFFF;
                    GBI(dl, 0xF5880000 | line, 0x07080200);
                    GBI(dl, 0xE6000000, 0);
                    lrt7 = lrt | 0x07000000;
                    GBI(dl, 0xF4000000, lrs | lrt7);
                    GBI(dl, 0xE7000000, 0);
                    GBI(dl, 0xF5800000 | line, 0x00F80200);
                    GBI(dl, 0xF2000000,
                        ((((load_w - 1) << 2) & 0xFFF) << 12) | lrt);
                }
            }

            GBI(dl, 0x01004008, (u32)D_800efda8);
            py0 <<= 2;
            py1 <<= 2;
            py2 <<= 2;
            py3 <<= 2;
            GBI(dl, 0x02180000, ((u32)sx0 << 18) | py0);
            GBI(dl, 0x02180002, ((u32)sx1 << 18) | py1);
            GBI(dl, 0x02180004, ((u32)sx2 << 18) | py2);
            GBI(dl, 0x02180006, ((u32)sx3 << 18) | py3);
            GBI(dl, 0xEE000000, (arg1->f_1A << 16) | 1);
            GBI(dl, 0x02140000, (u32)u_shift << 22);
            GBI(dl, 0x02140002, (u32)(u_shift + tw) << 22);
            GBI(dl, 0x02140004, ((u32)u_shift << 22) | ((s32)strip_h << 6));
            GBI(dl, 0x02140006, ((u32)(u_shift + tw) << 22) | ((s32)strip_h << 6));
            GBI(dl, 0x07000406, 0x00000602);

            v0 += strip_h;
            v_off0 += strip_h;
            v_off1 += strip_h;
        }
    }

    GBI(dl, 0xE7000000, 0);
    if (arg2 != 0) {
        GBI(dl, 0xE3001201, 0x2000);
        GBI(dl, 0xE3001801, 0xC0);
    }
    return dl;
}

#define PIPE_SYNC(gdl) { if (D_800efd90 == 0) { EMIT(gdl, 0xE7000000, 0); D_800efd90 = 1; } }
Gfx *func_80046208(Gfx *gdl, Poly46208 *poly) {
    extern s32 D_800efda8;

    u16 w;
    u16 h;
    u16 tile_h;
    u8 u;
    u16 x0;
    u16 tile_w;
    u16 cur_x;
    u32 w_aligned;
    u16 sx0, sx1, sx2, sx3;
    u16 sy0, sy1, sy2, sy3;
    Tex46208 *tex;

    D_800efd90 = 0;
    cur_x = 0;
    w = poly->u3 - poly->u0;
    if (poly->v3 > poly->v0) {
        h = poly->v3 - poly->v0;
    } else {
        h = poly->v0 - poly->v3;
    }
    tex = poly->tex;
    x0 = poly->x0;
    if (poly->x0 < 0) {
        if (w <= -poly->x0) {
            return gdl;
        }
        w += x0;
        u = poly->u0 - x0;
    } else {
        u = poly->u0;
    }

    if (((w + 7) & 0xFFF8) * h > 0x800) {
        tile_w = (0x800 / h) & 0xFF8;
    } else {
        tile_w = (w + 7) & 0xFFF8;
    }
    tile_h = h;

    sx0 = 0;
    if (poly->x0 > 0) {
        sx0 = poly->x0;
    }
    sx0 = (u32)((f32)sx0 * D_801127f8);
    sx1 = 0;
    if (poly->x1 > 0) {
        sx1 = poly->x1;
    }
    sx1 = (u32)((f32)sx1 * D_801127f8);
    sx2 = 0;
    if (poly->x2 > 0) {
        sx2 = poly->x2;
    }
    sx2 = (u32)((f32)sx2 * D_801127f8);
    sx3 = 0;
    if (poly->x3 > 0) {
        sx3 = poly->x3;
    }
    sx3 = (u32)((f32)sx3 * D_801127f8);
    sy0 = poly->y0;
    sy0 = (u32)((f32)sy0 * D_801127fc);
    sy1 = poly->y1;
    sy1 = (u32)((f32)sy1 * D_801127fc);
    sy2 = poly->y2;
    sy2 = (u32)((f32)sy2 * D_801127fc);
    sy3 = poly->y3;
    sy3 = (u32)((f32)sy3 * D_801127fc);

    if (sx0 == sx1 || sx0 == sx3 || sx2 == sx1 || sx2 == sx3) {
        return gdl;
    }

    if (cur_x + tile_w >= w) {
        tile_w = w - cur_x;
    }
    w_aligned = (u16)(tile_w + 3) & 0xFFFC;

    if (D_800efd94 == -1 || D_800efda4 != 1) {
        PIPE_SYNC(gdl);
        EMIT(gdl, 0xDE000000, (u32)D_800efdf0);
        EMIT(gdl, 0xD7000002, 0x80008000);
        D_800efda4 = 1;
        EMIT(gdl, 0xD9FFFFFE, 0);
    }

    if (poly->tag.word != D_800efd94) {
        PIPE_SYNC(gdl);
        switch (poly->tag.c.mode) {
            case 0:
                EMIT(gdl, 0xE200001C, 0x00504240);
                EMIT(gdl, 0xFA000000,
                     (((poly->tag.c.r * 2 - 1) & 0xFF) << 24) |
                     (((poly->tag.c.g * 2 - 1) & 0xFF) << 16) |
                     (((poly->tag.c.b * 2 - 1) & 0xFF) << 8));
                EMIT(gdl, 0xFCFFFFFF, 0xFFFCF279);
                break;
            case 1:
                EMIT(gdl, 0xE200001C, 0x00504240);
                EMIT(gdl, 0xFA000000, 0x3E3E3E5C);
                EMIT(gdl, 0xFCF197E3, 0x112FFFFF);
                break;
            case 2:
            default:
                EMIT(gdl, 0xE200001C, 0x00504240);
                EMIT(gdl, 0xFA000000, poly->tag.c.r | 0xBCBCBC00);
                EMIT(gdl, 0xFCFF97FF, 0xFF2CFE7F);
                break;
        }
        D_800efd94 = poly->tag.word;
    }

    if (tex->fmt == 1) {
        u8 *addr = tex->img + (u & ~7) + tex->pitch * poly->v0;
        u32 tw = (w_aligned + (u & 7) + 3) & 0xFFFC;
        if (D_800efd9c != ((u32)addr | (tw << 16))) {
            PIPE_SYNC(gdl);
            D_800efd9c = (u32)addr | (tw << 16);
            EMIT(gdl, 0xFD480000 | ((tex->pitch - 1) & 0xFFF), (u32)addr);
            EMIT(gdl, ((((s32)(tw + 7) >> 3) & 0x1FF) << 9) | 0xF5480000, 0x07080200);
            EMIT(gdl, 0xE6000000, 0);
            EMIT(gdl, 0xF4000000, 0x07000000 | ((((tw - 1) * 4) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
            EMIT(gdl, 0xE7000000, 0);
            EMIT(gdl, ((((s32)(tw + 7) >> 3) & 0x1FF) << 9) | 0xF5480000, 0x00080200);
            EMIT(gdl, 0xF2000000, ((((tw - 1) * 4) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
        }
        if ((((u32)addr) << 1) & 1U) { D_800efd90 = (u16)(u32)addr; D_800efd94 = (s32)addr; D_800efda4 = (s32)addr; }
        if (D_800efda0 != tex->tlut + poly->tlut_off) {
            PIPE_SYNC(gdl);
            EMIT(gdl, 0xFD100000, tex->tlut + poly->tlut_off);
            EMIT(gdl, 0xE8000000, 0);
            EMIT(gdl, 0xF5000100, 0x07000000);
            EMIT(gdl, 0xE6000000, 0);
            EMIT(gdl, 0xF0000000, 0x073FC000);
            EMIT(gdl, 0xE7000000, 0);
            D_800efda0 = tex->tlut + poly->tlut_off;
        }
    } else if (tex->fmt == 0) {
        u8 *addr = tex->img + ((u32)(u & ~0xF) >> 1) + (tex->pitch >> 1) * poly->v0;
        u32 tw = (w_aligned + (u & 0xF) + 3) & 0xFFFC;
        if (D_800efd9c != ((u32)addr | (tw << 16))) {
            PIPE_SYNC(gdl);
            D_800efd9c = (u32)addr | (tw << 16);
            EMIT(gdl, 0xFD480000 | (((tex->pitch >> 1) - 1) & 0xFFF), (u32)addr);
            EMIT(gdl, ((((s32)((tw >> 1) + 7) >> 3) & 0x1FF) << 9) | 0xF5480000, 0x07080200);
            EMIT(gdl, 0xE6000000, 0);
            EMIT(gdl, 0xF4000000, 0x07000000 | ((((tw - 1) * 2) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
            EMIT(gdl, 0xE7000000, 0);
            EMIT(gdl, ((((s32)((tw >> 1) + 7) >> 3) & 0x1FF) << 9) | 0xF5400000, 0x00F80200);
            EMIT(gdl, 0xF2000000, ((((tw - 1) * 4) & 0xFFF) << 12) | (((tile_h - 1) * 4) & 0xFFF));
        }
        if ((((u32)addr) << 1) & 1U) { D_800efd90 = (u16)(u32)addr; D_800efd94 = (s32)addr; D_800efda4 = (s32)addr; }
        if (D_800efda0 != tex->tlut + poly->tlut_off) {
            PIPE_SYNC(gdl);
            EMIT(gdl, 0xFD100000, tex->tlut + poly->tlut_off);
            EMIT(gdl, 0xE8000000, 0);
            EMIT(gdl, 0xF50001F0, 0x07000000);
            EMIT(gdl, 0xE6000000, 0);
            EMIT(gdl, 0xF0000000, 0x0703C000);
            EMIT(gdl, 0xE7000000, 0);
            D_800efda0 = tex->tlut + poly->tlut_off;
        }
    }

    EMIT(gdl, 0x01004008, (u32)&D_800efda8);
    EMIT(gdl, 0x02180000, ((u32)sx0 << 18) | ((u32)sy0 << 2));
    EMIT(gdl, 0x02180002, ((u32)sx1 << 18) | ((u32)sy1 << 2));
    EMIT(gdl, 0x02180004, ((u32)sx2 << 18) | ((u32)sy2 << 2));
    EMIT(gdl, 0x02180006, ((u32)sx3 << 18) | ((u32)sy3 << 2));
    EMIT(gdl, 0x02140000, 0);
    EMIT(gdl, 0x02140002, (u32)(poly->u3 - poly->u0) << 22);
    EMIT(gdl, 0x02140004, (u32)(poly->v3 - poly->v0) << 6);
    EMIT(gdl, 0x02140006, ((u32)(poly->u3 - poly->u0) << 22) | ((u32)(poly->v3 - poly->v0) << 6));
    EMIT(gdl, 0x07000406, 0x00000602);
    EMIT(gdl, 0xE7000000, 0);
    return gdl;
}
