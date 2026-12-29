/* Merged Pure-C TU: ovl05/ovl05_mod_02 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u16 v[6];
} Arr6;
typedef struct {
    u8 u, v, w, h;
} TexInfo;
typedef struct {
    u32 tag;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad1A;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad22;
    void *f24;
} PolyFT4;
typedef struct {
    u8 pad00[0x204];
    s32 f204;
} OtStruct;
typedef struct {
    u8 f0;
    u8 f1;
} S_de20;
typedef struct {
    u8 f0;
    u8 pad[7];
} S_df58;

extern OtStruct D_800df6b0;
extern Arr6 ovl05_D_8017ddf4;
extern Arr6 ovl05_D_8017de00;
extern TexInfo ovl05_D_8017de38[];
extern s32 ovl05_D_8017e55c;
extern PolyFT4 *ovl05_D_8017e5d8;
extern u8 ovl05_D_8017e5dc[];
extern s32 D_8010b6e8;
extern s32 ovl05_D_8017de0c;
extern s32 ovl05_D_8017e594;
extern s32 ovl05_D_8017e5b0;
extern u8 ovl05_D_8017e5bc;
extern u8 ovl05_D_8017e5be;
extern u8 ovl05_D_8017e5c9;
extern S_de20 ovl05_D_8017de20[];
extern S_df58 ovl05_D_8017df58[];

extern void func_80043620(void);
extern s32 func_80044fdc(s32, PolyFT4 *, s32);
extern s32 func_80004cfc();
extern void func_8002607c();
extern s32 func_800479c8();

void ovl05_8017d9a0(void) {
    s32 i = 6;
    Arr6 x = ovl05_D_8017ddf4;
    Arr6 y = ovl05_D_8017de00;

    func_80043620();
    do {
        i--;
        if (ovl05_D_8017e5dc[i] == 0xFF) {
            i -= 2;
        } else {
            TexInfo *t = &ovl05_D_8017de38[ovl05_D_8017e5dc[i]];
            PolyFT4 *p = ovl05_D_8017e5d8;
            s32 x0 = x.v[i];
            s32 y0 = y.v[i];
            s32 u = t->u;
            s32 w = t->w;
            s32 v = t->v;
            s32 h = t->h;
            s32 x1, y2, u1, v2;

            p->tag = 0x2C58A058;
            p->x0 = x.v[i];
            p->y0 = y.v[i];
            p->u0 = t->u;
            p->v0 = t->v;
            p->clut = 0;
            x1 = w + x0;
            p->x1 = x1;
            p->y1 = y.v[i];
            u1 = u + w;
            p->u1 = u1;
            p->v1 = t->v;
            p->tpage = 0x9E;
            p->x2 = x.v[i];
            y2 = h + y0;
            p->y2 = y2;
            p->u2 = t->u;
            v2 = v + h;
            p->v2 = v2;
            p->x3 = x1;
            p->y3 = y2;
            p->u3 = u1;
            p->v3 = v2;
            ((u8 *)p)[3] = 0;
            p->f24 = &ovl05_D_8017e55c;
            p->pad1A = 0;
            D_800df6b0.f204 = func_80044fdc(D_800df6b0.f204, p, 0);
            ovl05_D_8017e5d8++;
        }
    } while (i != 0);
}

void ovl05_8017db90(void) {
    u16 sp10[2] = { 0x14CA, 0x14C9 };
    s32 ret;

    ret = func_80004cfc(sp10[ovl05_D_8017e5bc], D_8010b6e8, 0x80000000, &ovl05_D_8017de0c);
    func_8002607c(D_8010b6e8);
    if (ovl05_D_8017e5bc == 0) {
        ret = func_800479c8(ovl05_D_8017e5b0, &ovl05_D_8017e594, 0x14CB, 1);
    }
    if (ret == -1) {
        ovl05_D_8017e5be |= 1;
    }
    ovl05_D_8017e5c9 = 0;
}

void ovl05_8017dc48(s32 arg0, u32 arg1, s32 arg2) {
    u32 tens;

    if (arg1 != 0) {
        if (arg1 >= 100) {
            ovl05_D_8017e5dc[arg0] = 23;
            ovl05_D_8017e5dc[arg0 + 1] = 23;
            ovl05_D_8017e5dc[arg0 + 2] = 24;
        } else {
            tens = arg1 / 10;
            if (tens != 0) {
                ovl05_D_8017e5dc[arg0 + 1] = tens + 23;
            } else {
                ovl05_D_8017e5dc[arg0 + 1] = 55;
            }
            ovl05_D_8017e5dc[arg0] = arg1 % 10 + 23;
            ovl05_D_8017e5dc[arg0 + 2] = 55;
        }
        if (arg0 != 0) {
            ovl05_D_8017df58[ovl05_D_8017de20[arg2].f0 + 6].f0 = 0;
        } else {
            ovl05_D_8017df58[ovl05_D_8017de20[arg2].f0 + 5].f0 = 0;
        }
    } else {
        ovl05_D_8017e5dc[arg0] = 0xFF;
        ovl05_D_8017e5dc[arg0 + 1] = 0xFF;
        ovl05_D_8017e5dc[arg0 + 2] = 0xFF;
        if (arg0 != 0) {
            ovl05_D_8017df58[ovl05_D_8017de20[arg2].f0 + 6].f0 = 1;
        } else {
            ovl05_D_8017df58[ovl05_D_8017de20[arg2].f0 + 5].f0 = 1;
        }
    }
}
