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

extern void func_80043620(void);
extern s32 func_80044fdc(s32, PolyFT4 *, s32);
extern OtStruct D_800df6b0;
extern Arr6 ovl05_D_8017ddf4;
extern Arr6 ovl05_D_8017de00;
extern TexInfo ovl05_D_8017de38[];
extern s32 ovl05_D_8017e55c;
extern PolyFT4 *ovl05_D_8017e5d8;
extern u8 ovl05_D_8017e5dc[];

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
