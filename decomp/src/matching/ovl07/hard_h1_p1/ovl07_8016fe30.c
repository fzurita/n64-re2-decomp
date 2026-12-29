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
    u16 v[10];
} Arr10;

typedef struct {
    u16 f00;
    u16 f02;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
} EntryA;

typedef struct {
    u8 pad00[0x9C];
    u8 f9C;
    u8 pad9D[7];
    u32 fA4;
} State1AAC;

typedef struct {
    union {
        u32 w;
        struct { u8 r, g, b, code; } c;
    } f00;
    s16 x0, y0;
    u8 u0, v0;
    s16 clut;
    s16 x1, y1;
    u8 u1, v1;
    u16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    s16 pad1A;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad22;
    s32 f24;
} PolyFT4;

typedef struct {
    u8 pad00[0x204];
    s32 f204;
} OtStruct;

extern void func_80043620(void);
extern s32 func_80044fdc(s32, PolyFT4 *, s32);
extern OtStruct D_800df6b0;
extern Arr10 ovl07_D_801717cc;
extern Arr10 ovl07_D_801717e0;
extern EntryA ovl07_D_80171870[];
extern State1AAC ovl07_D_80171aac;
extern s32 ovl07_D_80171cc8[];
extern u8 ovl07_D_8017236c[];

void ovl07_8016fe30(void) {
    PolyFT4 poly;
    Arr10 x_arr = ovl07_D_801717cc;
    Arr10 y_arr = ovl07_D_801717e0;
    PolyFT4 *p = &poly;
    u32 color = ovl07_D_80171aac.fA4;
    s32 i;

    if (ovl07_D_80171aac.f9C & 0xC) {
        color |= 0x2E;
    } else {
        color |= 0x2C;
    }

    i = 10;
    p->pad1A = 0;
    do {
        EntryA *e;
        u8 u1, v1;
        s16 x1, y1;
        s32 b;

        i--;
        func_80043620();
        e = &ovl07_D_80171870[ovl07_D_8017236c[i]];
        {
        u32 f8 = e->f08;
        u32 tx = x_arr.v[i];
        u32 f9 = e->f09;
        u32 ty = y_arr.v[i];
        u32 f4 = e->f04;
        u32 f6 = e->f06;
        u32 f5 = e->f05;
        u32 f7 = e->f07;
        p->f00.w = color;
        u1 = f4 + f6;
        v1 = f5 + f7;
        x1 = tx + f8;
        y1 = ty + f9;
        }
        b = p->f00.c.b;
        if (b != 0) {
            p->f00.c.b = (b - 1) * 2;
        }
        p->x0 = x_arr.v[i];
        p->y0 = y_arr.v[i];
        p->u0 = e->f04;
        p->v0 = e->f05;
        p->clut = e->f02 * 8;
        p->x1 = x1;
        p->y1 = y_arr.v[i];
        p->u1 = u1;
        p->v1 = e->f05;
        p->tpage = e->f00 + 0x80;
        p->x2 = x_arr.v[i];
        p->y2 = y1;
        p->u2 = e->f04;
        p->u3 = u1;
        p->v2 = v1;
        p->x3 = x1;
        p->y3 = y1;
        p->v3 = v1;
        p->f24 = ovl07_D_80171cc8[(p->tpage - 0x88) >> 1];
        p->f00.c.code = 4;
        D_800df6b0.f204 = func_80044fdc(D_800df6b0.f204, p, 0);
    } while (i != 0);
}
