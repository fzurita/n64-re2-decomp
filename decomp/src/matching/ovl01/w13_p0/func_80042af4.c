typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u8 pad0[0x18200];
    Gfx *f18200;
} G800c76b0;

typedef struct {
    u8 pad0[0x40];
    u8 f40[0x60];
    u8 fA0[0x10];
    u8 fB0[0x40];
    u8 fF0[0xC0];
    s32 f1B0;
    f32 f1B4;
    f32 f1B8;
    s32 f1BC;
    u16 f1C0;
    u8 pad1C2[0x1E];
    s32 f1E0;
} S80131550;

extern void func_80009470(void *, u16 *, s32, s32, f32, f32, f32);
extern void func_800856a4(void);
extern G800c76b0 D_800c76b0;
extern f32 D_800efc44;
extern S80131550 D_80131550;

Gfx *func_80042af4(Gfx *gdl) {
    Gfx *saved = NULL;
    S80131550 *s = &D_80131550;

    if (gdl == NULL) {
        gdl = D_800c76b0.f18200;
        saved = gdl;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDC080008;
        _g->w1 = (u32)&s->fA0;
    }
    func_80009470(&s->fB0, &s->f1C0, s->f1B0, s->f1BC, s->f1B4, s->f1B8, D_800efc44);
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDA380007;
        _g->w1 = (u32)&s->fB0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDB0E0000;
        _g->w1 = s->f1C0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDA380003;
        _g->w1 = (u32)&s->fF0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xFCFFFFFF;
        _g->w1 = 0xFFFE793C;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xDA380005;
        _g->w1 = (u32)&s->f40;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xD7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE3000C00;
        _g->w1 = 0x00080000;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xD9D0F9FA;
        _g->w1 = 0;
    }
    if (s->f1E0 != 0) {
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xD9FFFFFF;
            _g->w1 = 0x00220405;
        }
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xE200001C;
            _g->w1 = 0x00552230;
        }
    } else {
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xD9FFFFFF;
            _g->w1 = 0x00220404;
        }
        {
            Gfx *_g = gdl++;
            _g->w0 = 0xE200001C;
            _g->w1 = 0x0F0A4000;
        }
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE2001D00;
        _g->w1 = 0;
    }
    {
        Gfx *_g = gdl++;
        _g->w0 = 0xE3000A01;
        _g->w1 = 0;
    }
    if (saved != NULL) {
        D_800c76b0.f18200 = gdl;
        func_800856a4();
    }
    return gdl;
}
