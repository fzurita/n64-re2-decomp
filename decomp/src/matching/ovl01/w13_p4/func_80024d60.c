/* @rodata_f32 0x40800000=D_800b6a10,D_800b6a14,D_800b6a20 */
/* @rodata_f64 0x41f0000000000000=D_800b6a18,D_800b6a28 */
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
    u8 pad1c[0x14];
    Gfx *f30;
    s32 f34;
} Task24d60;

typedef struct {
    u8 pad0[0x10];
    Gfx dl[0x2FFE];
    u8 pad18000[0x200];
    Gfx *f18200;
} GlobalC76B0;

extern Gfx *func_80024558(Gfx *);
extern Gfx *func_80024784(Gfx *, u32);
extern s32 D_8001b740;
extern s32 D_0001f7c0;
extern s32 D_800bb680;
extern s32 D_000bc630;
extern s32 D_800c4eb4;
extern s32 D_800c4f60;
extern s32 D_800c4f6c;
extern Task24d60 *D_800c56ec;
extern u8 D_800c56f4;
extern GlobalC76B0 D_800c76b0;
extern u8 D_800e923c;
extern s32 D_800efc60;
extern s32 D_800efd30;
extern u32 D_8010b6e0;
extern u32 D_8010b6e4;
extern u32 D_8010b6fc;
extern u32 D_801137d8;
extern u32 D_801137dc;

void func_80024d60(void) {
    Gfx *g;
    u32 fb;

    D_800c56ec->f10 = &D_8001b740;
    D_800c56ec->f18 = &D_800bb680;
    g = D_800c56ec->f30;
    {
        Gfx *_g = g++;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efc60;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efd30;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF1001FF;
        _g->w1 = D_8010b6fc;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = 0x00800000 | ((s32)((f32)D_800c4eb4 * 4.0f) & 0xFFF);
    }
    if (D_800c4f60 != 0) {
        g = func_80024558(g);
        {
            Gfx *_g = g++;
            _g->w0 = 0xE7000000;
            _g->w1 = 0;
        }
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF1001FF;
        _g->w1 = D_800c56f4 ? D_8010b6e0 : D_8010b6e4;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = 0x00800000 | ((s32)((f32)D_800c4eb4 * 4.0f) & 0xFFF);
    }
    if (D_800c4f60 != 0 || D_800e923c == 2 || D_800e923c == 3) {
        if (D_800c56f4 == 0) {
            fb = D_8010b6e4;
        } else {
            fb = D_8010b6e0;
        }
        g = func_80024784(g, fb);
        {
            Gfx *_g = g++;
            _g->w0 = 0xE7000000;
            _g->w1 = 0;
        }
        D_800c4f60 = 0;
        D_800c4f6c = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF100000 | ((D_801137d8 - 1) & 0xFFF);
        _g->w1 = D_800c56f4 ? D_8010b6e0 : D_8010b6e4;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE1000000;
        _g->w1 = (u32)&D_000bc630;
        _g = g++;
        _g->w0 = 0xDD0007FF;
        _g->w1 = (u32)&D_0001f7c0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)&D_800efc60;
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
        _g->w1 = (u32)D_800c76b0.dl;
    }
    {
        Gfx *_g = D_800c76b0.f18200++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = D_800c76b0.f18200++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }
    D_800c56ec->f04 = 6;
    D_800c56ec->f34 = 0;
}
