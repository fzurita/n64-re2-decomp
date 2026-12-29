/* Merged Pure-C TU: ovl01/game/ovl01_mod_001 (7 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x21270];
    s16 f21270;
} Sys24784;
typedef struct {
    u8 pad0[0x10];
    s16 f10;
    u8 pad12[0x82];
    s16 f94;
} Cam24784;
typedef struct {
    u8 pad0[0x16];
    u8 f16;
} Tex24784;
typedef struct {
    u16 v;
} WrapU16;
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
} GlobalC76B0_u5;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[0x28];
    Gfx *f30;
    s32 f34;
} Task25350;

extern u32 D_8010b6e0;
extern u32 D_8010b6e4;
extern u32 D_801137f0;
extern u32 D_801137f4;
extern u32 D_800c4f18[1];
extern u32 D_801137d8;
extern u32 D_801137dc;
extern u8 D_800e923c;
extern u32 D_8010b6fc;
extern Tex24784 D_800c4eb8;
extern s32 D_800c4ec8;
extern s32 D_800c4f30;
extern s32 D_800c4f48;
extern s32 D_800c56e8;
extern Cam24784 D_800e9174;
extern WrapU16 D_800e924a;
extern s32 D_8001b740;
extern s32 D_0001f7c0;
extern s32 D_800bb680;
extern s32 D_000bc630;
extern s32 D_800c4eb4;
extern s32 D_800c4f60;
extern s32 D_800c4f6c;
extern Task24d60 *D_800c56ec;
extern u8 D_800c56f4;
extern s32 D_8001f7c0;
extern s32 D_800bc630;
extern Task25130 *D_800c56f0;
extern s32 D_800d0fe0;
extern s32 D_800de460;
extern s32 D_800efcc8;
extern Task25350 *D_800c7648;
extern s32 D_801344c0;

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

Gfx *func_800243d0(Gfx *g) {
    {
        Gfx *_g = g++;
        _g->w0 = 0xE7000000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF100000 | ((D_801137d8 - 1) & 0xFFF);
        _g->w1 = D_800c4f18[0];
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137dc * 4.0f) & 0xFFF);
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE3000A01;
        _g->w1 = 0x00300000;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFCFFFFFF;
        _g->w1 = 0xFFFE793C;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xE200001C;
        _g->w1 = 0x0F0A4000;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xF7000000;
        _g->w1 = 0xFFFDFFFD;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xF6000000 | (((D_801137d8 - 1) & 0x3FF) << 14) | (((D_801137dc - 1) & 0x3FF) << 2);
        _g->w1 = 0;
    }
    return g;
}

Gfx *func_80024558(Gfx *gdl) {
    extern s32 D_800c4f08;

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

#define GBI(pkt, a, b) { Gfx *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }
Gfx *func_80024784(Gfx *gdl, u32 arg1) {
    extern Tex24784 D_800c4f08;
    extern Sys24784 D_800c76b0;

    D_800c4ec8 = D_800c56e8 - (D_800c76b0.f21270 * (s32)(D_801137d8 << 1));
    switch (D_800e923c) {
    case 2:
    case 4:
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xFF100000 | ((D_801137d8 - 1) & 0xFFF), arg1);
        GBI(gdl++, 0xED000000, (((s32)((f32)D_801137d8 * 4.0f) & 0xFFF) << 12) | ((s32)((f32)D_801137dc * 4.0f) & 0xFFF));
        GBI(gdl++, 0xE3000A01, 0x300000);
        GBI(gdl++, 0xFCFFFFFF, 0xFFFE793C);
        GBI(gdl++, 0xE200001C, 0x0F0A4000);
        GBI(gdl++, 0xF7000000, (D_800e924a.v << 16) | D_800e924a.v);
        GBI(gdl++, 0xF6000000 | (((D_801137d8 - 1) & 0x3FF) << 14) | (((D_801137dc - 1) & 0x3FF) << 2), 0);
        break;
    case 0:
    case 3:
        GBI(gdl++, 0xE200001C, 0);
        GBI(gdl++, 0xE3000A01, 0x200000);
        GBI(gdl++, 0x0A000000, (u32)&D_800c4eb8);
        break;
    case 5:
        GBI(gdl++, 0xED000000, 0x5003C0);
        GBI(gdl++, 0xFF10013F, arg1);
        GBI(gdl++, 0xE3000A01, 0x300000);
        GBI(gdl++, 0xFCFFFFFF, 0xFFFE793C);
        GBI(gdl++, 0xE200001C, 0x0F0A4000);
        GBI(gdl++, 0xF7000000, 0);
        GBI(gdl++, 0xF6000000 | (((D_801137d8 - 1) & 0x3FF) << 14) | (((D_801137dc - 1) & 0x3FF) << 2), 0);
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xE7000000, 0);
        GBI(gdl++, 0xE200001C, 0x504240);
        GBI(gdl++, 0xFCFF97FF, 0xFF2CFE7F);
        GBI(gdl++, 0xE3000A01, 0);
        if (D_800e9174.f10 != -32768 && D_800e9174.f10 != 32767) {
            if (D_800e9174.f10 == -256) {
                GBI(gdl++, 0xFA000000, 0xFE);
            } else {
                GBI(gdl++, 0xFA000000, (0xFE - (D_800e9174.f10 >> 7)) & 0xFF);
            }
            if (D_800c4eb8.f16 == 2) {
                GBI(gdl++, 0xE3001001, 0x8000);
                GBI(gdl++, 0x05000017, (u32)&D_800c4f30);
                GBI(gdl++, 0xE7000000, 0);
            }
            GBI(gdl++, 0x09000000, (u32)&D_800c4eb8);
        }
        GBI(gdl++, 0xE7000000, 0);
        if (D_800e9174.f94 != -32768 && D_800e9174.f94 != 32767) {
            if (D_800e9174.f94 == -256) {
                GBI(gdl++, 0xFA000000, 0xFE);
            } else {
                GBI(gdl++, 0xFA000000, (0xFE - (D_800e9174.f94 >> 7)) & 0xFF);
            }
            if (D_800c4f08.f16 == 2) {
                GBI(gdl++, 0xE3001001, 0x8000);
                GBI(gdl++, 0x05000017, (u32)&D_800c4f48);
                GBI(gdl++, 0xE7000000, 0);
            }
            GBI(gdl++, 0x09000000, (u32)&D_800c4f08);
        }
        GBI(gdl++, 0xE7000000, 0);
        break;
    }
    return gdl;
}

void func_80024d60(void) {
    extern GlobalC76B0 D_800c76b0;
    extern s32 D_800efc60;
    extern s32 D_800efd30;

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

void func_80025130(void) {
    extern GlobalC76B0_u5 D_800c76b0;
    extern s32 D_800efc60;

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

void func_80025350(void) {
    extern Gfx D_800efc60[];
    extern Gfx D_800efd30[];

    Gfx *g = D_800c7648->f30;

    {
        Gfx *_g = g;
        _g->w0 = 0xDB060000;
        _g->w1 = 0;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)D_800efc60;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xDE000000;
        _g->w1 = (u32)D_800efd30;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xFF1001FF;
        _g->w1 = D_8010b6fc;
    }
    {
        Gfx *_g = g++;
        _g->w0 = 0xED000000;
        _g->w1 = (((s32)((f32)D_800c4eb4 * 4.0f) & 0xFFF) | 0x800000);
    }

    if (D_801344c0 == 0) {
        g = func_80024558(g);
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

    D_800c7648->f04 = 6;
    D_800c7648->f34 = 0;
}
