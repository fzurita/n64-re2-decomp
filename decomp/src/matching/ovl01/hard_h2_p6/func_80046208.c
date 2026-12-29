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
extern u32 D_800efd9c;
extern u32 D_800efda0;
extern s32 D_800efda4;
extern s32 D_800efda8;
extern Gfx D_800efdf0[];
extern f32 D_801127f8;
extern f32 D_801127fc;

#define EMIT(gdl, a, b) { Gfx *_g = (gdl)++; _g->w0 = (a); _g->w1 = (b); }
#define PIPE_SYNC(gdl) { if (D_800efd90 == 0) { EMIT(gdl, 0xE7000000, 0); D_800efd90 = 1; } }

Gfx *func_80046208(Gfx *gdl, Poly46208 *poly) {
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
