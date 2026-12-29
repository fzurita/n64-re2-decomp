/* @rodata_f32 0x40800000=D_800b6a5c,D_800b6a68 */
/* @rodata_f64 0x41f0000000000000=D_800b6a60,D_800b6a70 */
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
    u8 pad08[0x28];
    Gfx *f30;
    s32 f34;
} Task25600;

extern Gfx *func_80024784(Gfx *, u32);
extern s32 D_800c4eb4;
extern u8 D_800c56f4;
extern Task25600 *D_800c763c;
extern s32 D_800efc60;
extern s32 D_800efd30;
extern u32 D_8010b6e0;
extern u32 D_8010b6e4;
extern u32 D_801137d8;
extern u32 D_801137dc;
extern s32 D_801344c0;

void func_80025600(void) {
    Gfx *g = D_800c763c->f30;
    u32 fb;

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
        _g->w1 = D_800c56f4 ? D_8010b6e4 : D_8010b6e0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = 0x00800000 | ((s32)((f32)D_800c4eb4 * 4.0f) & 0xFFF);
    }
    if (D_801344c0 == 0) {
        if (D_800c56f4 == 0) {
            fb = D_8010b6e0;
        } else {
            fb = D_8010b6e4;
        }
        g = func_80024784(g, fb);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137dc * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF100000 | ((D_801137d8 - 1) & 0xFFF);
        _g->w1 = D_800c56f4 ? D_8010b6e4 : D_8010b6e0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE9000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDF000000;
        _g->w1 = 0;
    }
    D_800c763c->f04 = 6;
    D_800c763c->f34 = 0;
}
