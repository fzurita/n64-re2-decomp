/* Merged Pure-C TU: ovl01/game/ovl01_mod_119 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0xF0];
    s32 f0f0;
    u8 padf4[0xD0];
    s32 f1c4;
    s32 f1c8;
    s32 f1cc;
    f32 f1d0;
    s32 f1d4;
    s32 f1d8;
    f32 f1dc;
    s32 f1e0;
    s32 f1e4;
    u8 pad1e8[0x40];
    s32 f228;
} S42a24;
typedef struct {
    u8 pad[0xA0];
    s16 a0;
    s16 a2;
    s16 a4;
    s16 a6;
    s16 a8;
    s16 aa;
    s16 ac;
    s16 ae;
} S_80131550;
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

extern u16 D_801137da;
extern u16 D_801137de;
extern G800c76b0 D_800c76b0;
extern f32 D_800efc44;

extern f32 func_80009170();
extern s32 func_800856f0();
extern void func_80009470(void *, u16 *, s32, s32, f32, f32, f32);
extern void func_800856a4(void);
void func_80042a90(void);

static __inline__ s32 *get_f0f0(S42a24 *p) {
    return &p->f0f0;
}

void func_80042a24(void) {
    extern S42a24 D_80131550;

    S42a24 *p = &D_80131550;
    func_80042a90();
    func_80009170(get_f0f0(p));
    p->f1c4 = 0;
    p->f1c8 = 0;
    p->f1cc = 0;
    p->f1d4 = 0;
    p->f1d8 = 0;
    p->f228 = 0;
    p->f1e4 = 0;
    p->f1e0 = 1;
    p->f1d0 = 1.0f;
    p->f1dc = -300.0f;
}

void func_80042a90(void) {
    extern S_80131550 D_80131550;

    S_80131550 *p = &D_80131550;
    s16 temp_v1;
    s16 temp_a0;

    p->a4 = 0x1FF;
    p->ac = 0x1FF;
    p->a6 = 0;
    p->ae = 0;
    temp_v1 = D_801137da * 2;
    temp_a0 = D_801137de * 2;
    p->a0 = temp_v1;
    p->a2 = temp_a0;
    p->a8 = temp_v1;
    p->aa = temp_a0;
}

void func_80042ad8(void) {
    func_800856f0();
}

Gfx *func_80042af4(Gfx *gdl) {
    extern S80131550 D_80131550;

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
