/* Merged Pure-C TU: ovl01/game/ovl01_mod_126 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u32 tag;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s16 x;
    u16 y;
    u16 w;
    u16 h;
} Rect46f98;
typedef struct {
    union {
        u32 rgba;
        struct {
            u8 r, g, b, a;
        } c;
    } u;
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
} Rect47;

extern s32 D_800efd94;
extern s32 D_800efda4;
extern Gfx D_800efdf0[];
extern f32 D_801127f8;
extern f32 D_801127fc;
extern s32 D_800efda8;

Gfx *func_80046f98(Gfx *gdl, Rect46f98 *arg1) {
    extern Gfx D_800efe68[];

    s16 x0;
    u16 x1;
    u16 y0;
    u16 y1;
    u16 w;

    x0 = arg1->x;
    y0 = arg1->y;
    w = arg1->w;
    if (x0 < 0) {
        if (-x0 >= w) {
            return gdl;
        }
        x0 = 0;
    }
    x1 = arg1->x + arg1->w;
    y1 = arg1->y + arg1->h;
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    if (D_800efd94 == -1 || D_800efda4 != 0) {
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xDE000000;
            _g->w1 = (u32)D_800efdf0;
        }
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xD7000000;
            _g->w1 = 0x80008000;
        }
        D_800efda4 = 0;
    } else {
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xDE000000;
            _g->w1 = (u32)D_800efe68;
        }
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE200001C;
        _g->w1 = 0x00504240;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFA000000;
        _g->w1 = (arg1->r << 24) | (arg1->g << 16) | (arg1->b << 8) | arg1->a;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFCFFFFFF;
        _g->w1 = 0xFFFDF6FB;
    }
    x0 = (u32)((f32)(u16)x0 * D_801127f8);
    x1 = (u32)((f32)x1 * D_801127f8);
    y0 = (u32)((f32)y0 * D_801127fc);
    y1 = (u32)((f32)y1 * D_801127fc);
    if (arg1->w != 0 && arg1->h != 0) {
        Gfx *_g = gdl++;
        _g->w0 = 0xF6000000 | ((x1 & 0x3FF) << 14) | ((y1 & 0x3FF) << 2);
        _g->w1 = ((x0 & 0x3FF) << 14) | ((y0 & 0x3FF) << 2);
    }
    return gdl;
}

#define GBI(dl, a, b) { Gfx *_g = (dl)++; _g->w0 = (a); _g->w1 = (b); }
Gfx *func_80047298(Gfx *dl, Rect47 *arg1) {
    extern s32 D_800efe68;

    u16 x0 = (u32)(arg1->x0 * D_801127f8) + 1;
    u16 y0 = (u32)(arg1->y0 * D_801127fc);
    u16 x1 = (u32)(arg1->x1 * D_801127f8) + 1;
    u16 y1 = (u32)(arg1->y1 * D_801127fc) + 1;
    u16 x2 = (u32)(arg1->x0 * D_801127f8);
    u16 y2 = (u32)(arg1->y0 * D_801127fc) + 1;
    u16 x3 = (u32)(arg1->x1 * D_801127f8);
    u16 y3 = (u32)(arg1->y1 * D_801127fc);

    GBI(dl, 0xE7000000, 0);

    if (D_800efda4 != 0) {
        GBI(dl, 0xD9C0F9FB, 0);
        GBI(dl, 0xD7000000, 0x80008000);
        D_800efda4 = 0;
    }

    GBI(dl, 0xDE000000, (u32)&D_800efe68);

    if (arg1->u.rgba != (u32)D_800efd94) {
        switch (arg1->u.c.a) {
        case 0:
            GBI(dl, 0xE200001C, 0x00504240);
            GBI(dl, 0xFA000000,
                (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | 0xFF);
            GBI(dl, 0xFCFFFFFF, 0xFFFDF6FB);
            break;
        case 4: {
            s32 sum;
            s16 alpha;
            s32 a2;
            GBI(dl, 0xE200001C, 0x00504240);
            sum = arg1->u.c.b + (arg1->u.c.r + arg1->u.c.g);
            if ((u32)sum < 0x1FFU) {
                alpha = (u32)sum >> 1;
            } else {
                alpha = 0x1FF;
            }
            {
                Gfx *_g = dl++;
                u32 rgb;
                _g->w0 = 0xFA000000;
                rgb = (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8);
                if (((u32)arg1 << 2) & 1U) rgb = 2;
                a2 = alpha;
                if (((u32)arg1 << 1) & 1U) a2 = 1;
                if ((u32)a2 >= 0x30U) {
                    rgb |= (u8)a2;
                }
                _g->w1 = rgb;
            }
            GBI(dl, 0xFCFFFFFF, 0xFFFDF6FB);
            break;
        }
        }
        D_800efd94 = arg1->u.rgba;
    }

    GBI(dl, 0x01004008, (u32)&D_800efda8);
    GBI(dl, 0x02180000, (x0 << 18) | (y0 << 2));
    GBI(dl, 0x02180002, (x1 << 18) | (y1 << 2));
    GBI(dl, 0x02180004, (x2 << 18) | (y2 << 2));
    GBI(dl, 0x02180006, (x3 << 18) | (y3 << 2));
    GBI(dl, 0x06000204, 0x00040600);

    return dl;
}
