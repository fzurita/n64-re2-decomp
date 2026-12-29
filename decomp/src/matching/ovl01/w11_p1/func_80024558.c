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

extern u8 D_800e923c;
extern s32 D_800c4f08;
extern u32 D_8010b6fc;
extern u32 D_801137d8;
extern u32 D_801137dc;

Gfx *func_80024558(Gfx *gdl) {
    switch (D_800e923c) {
        case 0:
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE3001001;
                _g->w1 = 0;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE200001C;
                _g->w1 = 0;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE3000A01;
                _g->w1 = 0x00200000;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0x0A000000;
                _g->w1 = (u32)&D_800c4f08;
            }
            break;
        case 3:
        case 4:
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xE7000000;
                _g->w1 = 0;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xFF100000 | ((D_801137d8 - 1) & 0xFFF);
                _g->w1 = D_8010b6fc;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xED000000;
                _g->w1 = (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) |
                         ((s32)((f32)D_801137dc * 4.0f) & 0xFFF);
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
                _g->w1 = 0xFFFCFFFC;
            }
            {
                Gfx *_g = gdl++;
                _g->w0 = 0xF6000000 | (((D_801137d8 - 1) & 0x3FF) << 14) |
                         (((D_801137dc - 1) & 0x3FF) << 2);
                _g->w1 = 0;
            }
            break;
        case 1:
        case 2:
        case 5:
            break;
    }
    return gdl;
}
