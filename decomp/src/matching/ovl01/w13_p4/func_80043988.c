typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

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
