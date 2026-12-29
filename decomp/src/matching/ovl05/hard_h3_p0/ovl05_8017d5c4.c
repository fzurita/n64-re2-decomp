typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f0;
    u8 f1;
} Entry2;

typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} Glyph4;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s16 x;
    s16 y;
} Item8;

typedef struct {
    u32 f00;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    s16 clut;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    s16 tpage;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    s16 pad1A;
    s16 x3;
    s16 y3;
    u8 u3;
    u8 v3;
    s16 pad22;
    void *tex;
} Poly28;

typedef struct {
    u8 pad0[0x200];
    void *f200;
    u8 pad204[0x334];
    u8 f538;
} GlobalDF6B0;

extern void func_80043620(void);
extern void *func_80044fdc(void *, void *, s32);
extern u32 func_800844e4(u32);
extern GlobalDF6B0 D_800df6b0;
extern Entry2 ovl05_D_8017de20[];
extern Glyph4 ovl05_D_8017de38[];
extern Item8 ovl05_D_8017df58[87];
extern u8 ovl05_D_8017e210[];
extern u8 ovl05_D_8017e55c[];
extern u8 ovl05_D_8017e5bf;
extern u8 ovl05_D_8017e5c4[];
extern u8 ovl05_D_8017e5ca;
extern u8 ovl05_D_8017e5cc;
extern s32 ovl05_D_8017e5d0;
extern Poly28 *ovl05_D_8017e5d8;

void ovl05_8017d5c4(void) {
    Item8 *item = &ovl05_D_8017df58[87];
    u32 col;
    u16 pri;

    if (ovl05_D_8017e5ca & 0x20) {
        ovl05_D_8017e5d0 += 0x00020202;
    } else {
        ovl05_D_8017e5d0 -= 0x00020202;
    }
    ovl05_D_8017e5ca++;
    func_80043620();
    do {
        item--;
        if (item->f0 & 1) {
            pri = 0;
            if (item->f1 == ovl05_D_8017e5cc) {
                ovl05_D_8017df58[ovl05_D_8017de20[ovl05_D_8017e5cc].f0 + ovl05_D_8017e5c4[ovl05_D_8017e5cc]].f0 |= 0x22;
                col = 0x2C808080;
                if (item->f0 & 4) {
                    col = 0x2EA07070;
                }
                if (item->f0 & 0x20) {
                    col = ovl05_D_8017e5d0;
                }
                if (item->f0 & 0x40) {
                    col = 0x2EFF5858;
                }
                pri = (!(ovl05_D_8017e5bf & 2)) << 15;
            } else {
                if (item->f1 >= 5) {
                    col = 0x2C606060;
                    pri = 0x200;
                    if (D_800df6b0.f538 != 0) {
                        if (item->f1 == 6) {
                            item->x++;
                            if (item->x > 0x168) {
                                item->x = -0x77;
                            }
                        }
                        if (item->f1 == 7) {
                            item->x--;
                            if (item->x < -0x78) {
                                item->x = 0x167;
                            }
                        }
                    }
                }
                if (ovl05_D_8017e5bf & 1) {
                    pri = 0;
                }
            }
            if (pri != 0) {
                u8 *str = ovl05_D_8017e210;
                s32 cnt = 0;
                s16 x, y;
                while (item->f3 != cnt) {
                    if (*str == 0xFF) {
                        cnt++;
                    }
                    str++;
                }
                x = item->x;
                y = item->y;
                if (*str != 0xFF) {
                    do {
                        Glyph4 *g = &ovl05_D_8017de38[*str];
                        Poly28 *poly = ovl05_D_8017e5d8;
                        u8 u = g->u;
                        u8 w = g->w;
                        u8 v = g->v;
                        u8 h = g->h;
                        u8 u1 = u + w;
                        u8 v1 = v + h;
                        s16 x1 = x + w;
                        s16 y1 = y + h;
                        poly->f00 = func_800844e4(col);
                        poly->x0 = x;
                        poly->y0 = y;
                        poly->u0 = g->u;
                        poly->v0 = g->v;
                        poly->clut = 0;
                        poly->x1 = x1;
                        poly->y1 = y;
                        poly->u1 = u1;
                        poly->v1 = g->v;
                        poly->tpage = 0x9E;
                        poly->x2 = x;
                        poly->y2 = y1;
                        poly->u2 = g->u;
                        poly->v2 = v1;
                        poly->x3 = x1;
                        poly->y3 = y1;
                        poly->u3 = u1;
                        poly->v3 = v1;
                        ((u8 *)poly)[3] = 0;
                        poly->pad1A = 0;
                        if (item < &ovl05_D_8017df58[63]) {
                            poly->tex = ovl05_D_8017e55c;
                            str++;
                        } else {
                            poly->tex = ovl05_D_8017e55c;
                            str++;
                        }
                        D_800df6b0.f200 = func_80044fdc(D_800df6b0.f200, poly, 0);
                        x += g->w;
                        ovl05_D_8017e5d8++;
                    } while (*str != 0xFF);
                }
            }
        }
    } while (item != ovl05_D_8017df58);
}
