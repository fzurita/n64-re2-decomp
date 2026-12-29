#include "common.h"

typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02;
    u8 f03;
    u16 f04;
    u16 f06;
    u32 f08;
} SlotC;

typedef struct {
    u16 tpage;
    u16 clut;
    u8 u;
    u8 v;
    u8 uw;
    u8 vh;
    u8 w;
    u8 h;
} GlyphA;

typedef struct {
    union {
        u32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 code;
        } c;
    } color;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    u16 clut;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    u16 tpage;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    u16 pad1A;
    s16 x3;
    s16 y3;
    u8 u3;
    u8 v3;
    u16 pad22;
    u32 tex;
} PolyFT4;

typedef struct {
    u8 pad0[0x204];
    s32 f204;
} Ovl07Disp;

extern void func_80043620(void);
extern s32 func_80044fdc(s32, PolyFT4 *, s32);
extern void ovl07_8016fe30(void);
extern Ovl07Disp D_800df6b0;
extern GlyphA ovl07_D_80171870[];
extern SlotC ovl07_D_80171aac[31];
extern u8 ovl07_D_80171b48;
extern u8 ovl07_D_80171c20[];
extern u32 ovl07_D_80171cc8[];
extern u32 ovl07_D_80171df0;

void ovl07_8016fb54(void) {
    PolyFT4 poly;
    PolyFT4 *p = &poly;
    SlotC *sp;
    u8 *txt;
    s32 i;
    s32 k;
    u32 col;
    u16 x, y;
    u16 tp_base = 0x80;
    GlyphA *g;

    p->pad1A = 0;
    sp = ovl07_D_80171aac;
    i = 31;
    do {
        i--;
        if (sp->f01 & 0x20) {
            sp->f00 = 0;
        }
        if (sp->f00 & 1) {
            txt = ovl07_D_80171c20;
            for (k = 0; sp->f03 != k; txt++) {
                if (*txt == 0xFF) {
                    k++;
                }
            }
            col = 0x2C;
            if (sp->f00 & 8) {
                col = 0x2E;
                sp->f08 -= ovl07_D_80171df0;
                if (sp->f08 > 0x80807FFFU) {
                    sp->f00 = 0;
                    sp->f08 = 0;
                }
            }
            if (sp->f00 & 4) {
                col = 0x2E;
                sp->f08 += ovl07_D_80171df0;
                if (sp->f08 > 0x80807FFFU) {
                    sp->f00 &= ~4;
                    sp->f08 = 0x80808000U;
                    col = 0x2C;
                }
            }
            col += sp->f08;
            x = sp->f04;
            y = sp->f06;
            while (*txt != 0xFF) {
                u8 u1, v1;
                s16 x1, y1;
                s32 w, h;
                s32 b;
                func_80043620();
                g = &ovl07_D_80171870[*txt];
                w = g->w;
                h = g->h;
                u1 = g->u + g->uw;
                v1 = g->v + g->vh;
                p->color.word = col;
                x1 = x + w;
                y1 = y + h;
                b = p->color.c.b;
                if (b != 0) {
                    p->color.c.b = (b - 1) * 2;
                }
                p->x0 = x;
                p->y0 = y;
                p->u0 = g->u;
                p->v0 = g->v;
                p->clut = g->clut * 8;
                p->x1 = x1;
                p->y1 = y;
                p->u1 = u1;
                p->v1 = g->v;
                p->tpage = tp_base + g->tpage;
                txt++;
                p->x2 = x;
                p->y2 = y1;
                p->u2 = g->u;
                p->v2 = v1;
                p->x3 = x1;
                p->y3 = y1;
                p->u3 = u1;
                p->v3 = v1;
                p->tex = ovl07_D_80171cc8[(p->tpage - 0x88) >> 1];
                p->color.c.code = 4;
                D_800df6b0.f204 = func_80044fdc(D_800df6b0.f204, p, 0);
                x += g->w;
            }
        }
        sp++;
    } while (i != 0);
    if (ovl07_D_80171b48 & 1) {
        ovl07_8016fe30();
    }
}
