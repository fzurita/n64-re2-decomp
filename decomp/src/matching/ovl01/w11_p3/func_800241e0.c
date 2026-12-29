/* @rodata_f32 0x40800000=D_800b6988 */
/* @rodata_f64 0x41f0000000000000=D_800b6980,D_800b6990 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

extern u32 D_8010b6e0;
extern u32 D_8010b6e4;
extern u32 D_801137f0;
extern u32 D_801137f4;

Gfx *func_800241e0(Gfx *gdl) {
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFF100000 | ((D_801137f0 - 1) & 0xFFF);
        _g->w1 = D_8010b6e0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_801137f0 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137f4 * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE3000A01;
        _g->w1 = 0x00300000;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFCFFFFFF;
        _g->w1 = 0xFFFE793C;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE200001C;
        _g->w1 = 0x0F0A4000;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xF7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xF6000000 | (((D_801137f0 - 1) & 0x3FF) << 14) | (((D_801137f4 - 1) & 0x3FF) << 2);
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFF100000 | ((D_801137f0 - 1) & 0xFFF);
        _g->w1 = D_8010b6e4;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xF6000000 | (((D_801137f0 - 1) & 0x3FF) << 14) | (((D_801137f4 - 1) & 0x3FF) << 2);
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    return gdl;
}
