typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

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

extern s32 D_800efd94;
extern s32 D_800efda4;
extern Gfx D_800efdf0[];
extern Gfx D_800efe68[];
extern f32 D_801127f8;
extern f32 D_801127fc;

Gfx *func_80046f98(Gfx *gdl, Rect46f98 *arg1) {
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
