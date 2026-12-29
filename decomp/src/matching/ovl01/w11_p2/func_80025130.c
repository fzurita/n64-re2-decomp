/* @rodata_f32 0x40800000=D_800b6a38 */
/* @rodata_f64 0x41f0000000000000=D_800b6a30,D_800b6a40,D_800b6a48,D_800b6a50 */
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

typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[8];
    void *f10;
    u8 pad14[4];
    void *f18;
    u8 pad1C[0x14];
    Gfx *f30;
    s32 f34;
} Task25130;

typedef struct {
    u8 pad0[0x18204];
    Gfx *f18204;
    Gfx *f18208;
} GlobalC76B0;

extern s32 D_8001f7c0;
extern s32 D_800bc630;
extern Task25130 *D_800c56f0;
extern GlobalC76B0 D_800c76b0;
extern s32 D_800d0fe0;
extern s32 D_800de460;
extern s32 D_800efc60;
extern s32 D_800efcc8;
extern u32 D_8010b6fc;
extern u32 D_801137d8;
extern u32 D_801137dc;

void func_80025130(void) {
    Gfx *g;

    D_800c56f0->f10 = &D_8001f7c0;
    D_800c56f0->f18 = &D_800bc630;
    g = D_800c56f0->f30;

    {
        Gfx *_g = g++;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efcc8;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137dc * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFE000000;
        _g->w1 = D_8010b6fc;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE010000;
        _g->w1 = (u32)&D_800d0fe0;
    }
    {
        Gfx *_g = D_800c76b0.f18204++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efc60;
    }
    {
        Gfx *_g = D_800c76b0.f18204++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137dc * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = D_800c76b0.f18204++;
        _g->w0 = 0xDE010000;
        _g->w1 = (u32)&D_800de460;
    }
    {
        Gfx *_g = D_800c76b0.f18208++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = D_800c76b0.f18208++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }

    D_800c56f0->f04 = 6;
    D_800c56f0->f34 = 0;
}
