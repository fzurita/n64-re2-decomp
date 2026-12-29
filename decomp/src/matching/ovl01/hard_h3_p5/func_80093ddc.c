typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 id;
    u8 num;
    u8 size;
    u8 pad;
} BoxSlot;

typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0x95E6];
    BoxSlot box[64];
} Sys93DDC;

typedef struct {
    u8 pad0[0x204];
    s32 f204;
    s32 f208;
} Ot93DDC;

typedef struct {
    u8 pad0[1];
    u8 f01;
    u8 f02;
    u8 pad03[0x21];
    u8 f24;
    u8 f25;
    u8 pad26[0x2A];
    s16 f50;
    s16 f52;
} Menu93DDC;

typedef struct {
    u8 f00;
    u8 r;
    u8 g;
    u8 b;
} TileCol93DDC;

typedef struct {
    u16 x;
    u16 y;
} Pos16;

typedef struct {
    u8 pad0[7];
    s8 f07;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Tile93DDC;

typedef struct {
    u8 pad0[0xA];
    s16 f0A;
    void *f0C;
    u8 pad10[4];
} Spr93DDC;

extern void func_80043620(void);
extern s32 func_80043988(s32, Spr93DDC *, s32, s32);
extern s32 func_80044fdc(s32, u8 *, s32);
extern s32 func_80046f98(s32, Tile93DDC *);
extern s32 func_80047298(s32, u8 *);
extern void func_80047824(u8 *, s32, u16, s32, s32);
extern void func_8004786c(Spr93DDC *, s32, s32, s32);
extern void func_8004788c(u8 *, s32, s32, s32);
extern void func_8004789c(Tile93DDC *, s32, s32, s32);
extern void func_800478ac(Spr93DDC *, s32, s32);
extern void func_800478b8(Spr93DDC *, u16, u16);
extern void func_800478c4(u8 *, u16, u16, u16, u16);
extern void func_800478dc(u8 *, s32, u16, u16, u16, s32, u16, u16, u16);
extern void func_8008c25c(s32, s32, s32, s32);

extern u8 *D_800c52dc;
extern Sys93DDC D_800c76b0;
extern Ot93DDC D_800df6b0;
extern Menu93DDC D_8012bf98;
extern s32 D_8012f530;
extern s32 D_8012f584;
extern TileCol93DDC D_8012fb04[2];
extern Pos16 D_8012fb0c[25];
extern union { s16 s; struct { u8 hi; u8 lo; } b; } D_8012fb70;
extern u16 D_8012fb72;

void func_80093ddc(void) {
    Tile93DDC *tile = (Tile93DDC *)(D_800c52dc + 0x3B8F0);
    u8 *line = D_800c52dc + 0x3B910;
    u8 *poly = D_800c52dc + 0x3B800;
    u8 *poly_start = poly;
    Spr93DDC *spr = (Spr93DDC *)(D_800c52dc + 0x3B970);
    Menu93DDC *m = &D_8012bf98;
    Sys93DDC *g = &D_800c76b0;
    s32 bx = m->f50;
    s32 by = m->f52;
    s32 i;
    s32 dy;
    s32 idx_off;
    s32 w;

    if (D_8012fb72 != 0) {
        D_8012fb70.s -= 2;
    } else {
        D_8012fb70.s += 2;
    }
    if (D_8012fb70.s >= 0x3F) {
        D_8012fb70.s = 0x3F;
        D_8012fb72 = 1;
    }
    if (D_8012fb70.s <= 0) {
        D_8012fb70.s = 0;
        D_8012fb72 = 0;
    }
    i = 2;
    do {
        i--;
        tile->x = bx + 6;
        tile->y = D_8012fb04[i].f00 + by;
        tile->w = 0xBF;
        tile->h = 0x29;
        func_8004789c(tile, D_8012fb04[i].r, D_8012fb04[i].g, D_8012fb04[i].b);
        tile++;
    } while (i != 0);
    func_800478b8(spr, D_8012fb0c[24].x + bx, D_8012fb0c[24].y + by);
    spr->f0C = &D_8012f584;
    spr->f0A = 0xC0;
    if (m->f01 == 2) {
        func_8004786c(spr, 0x80, 0x80, 0x80);
    } else {
        func_8004786c(spr, 0x40, 0x40, 0x40);
    }
    spr++;
    func_800478b8(spr, D_8012fb0c[23].x + bx, D_8012fb0c[23].y + by);
    spr->f0C = &D_8012f530;
    spr->f0A = 0;
    spr++;
    func_800478b8(spr, D_8012fb0c[22].x + bx, D_8012fb0c[22].y + by);
    if ((g->f1825C & 0x4008) && m->f02 != 0) {
        func_800478ac(spr, 0x12, 0x64);
    } else {
        func_800478ac(spr, 0x12, 0x78);
    }
    spr++;
    func_800478b8(spr, D_8012fb0c[21].x + bx, D_8012fb0c[21].y + by);
    if ((g->f1825C & 0x1004) && m->f02 != 0) {
        func_800478ac(spr, 0x12, 0x3C);
    } else {
        func_800478ac(spr, 0x12, 0x50);
    }
    spr++;
    i = 5;
    do {
        i--;
        func_800478b8(spr, D_8012fb0c[20 - i].x + bx, D_8012fb0c[20 - i].y + by + (((m->f24 + i) & 0x3F) * 2));
        spr++;
    } while (i != 0);
    i = 16;
    do {
        i--;
        func_800478b8(spr++, D_8012fb0c[i].x + bx, D_8012fb0c[i].y + by);
    } while (i != 0);
    if (m->f02 == 2 || m->f02 == 3) {
        if (m->f02 == 2) {
            dy = -0x14;
            idx_off = -1;
        }
        if (m->f02 == 3) {
            dy = 0x64;
            idx_off = 5;
        }
        if (g->box[(m->f24 + idx_off) & 0x3F].size != 0) {
            func_80047824(poly, 0x28, 0, 0x50, 0x1E);
            w = 0x30;
        } else {
            func_80047824(poly, 0x28, 0, 0x28, 0x1E);
            w = 0x18;
        }
        {
            s32 y0 = dy + 0x1B;
            s32 y1 = dy + 0x2E;
            func_800478dc(poly,
                (u16)(m->f50 + 0x92), (s8)m->f25 + (m->f52 + y0),
                m->f50 + w + 0x93, (s8)m->f25 + (m->f52 + y0),
                (u16)(m->f50 + 0x92), (s8)m->f25 + (m->f52 + y1),
                m->f50 + w + 0x93, (s8)m->f25 + (m->f52 + y1));
        }
    } else {
        poly_start += 0x28;
    }
    poly += 0x28;
    {
        s32 bx92;
        s32 by1D;
        i = 5;
        bx92 = (u16)(bx + 0x92);
        by1D = by + 0x1D;
        do {
                s32 y0;
            s32 y1;
            i--;
            if (g->box[(m->f24 + i) & 0x3F].size != 0) {
                func_80047824(poly, 0x28, (i + 1) * 0x1E, 0x50, 0x1E);
                w = 0x30;
            } else {
                func_80047824(poly, 0x28, (i + 1) * 0x1E, 0x28, 0x1E);
                w = 0x18;
            }
            y0 = i * 0x14 + 0x1B;
            y1 = i * 0x14 + 0x2E;
            func_800478dc(poly,
                bx92, (s8)m->f25 + (by + y0),
                bx + w + 0x93, (s8)m->f25 + (by + y0),
                bx92, (s8)m->f25 + (by + y1),
                bx + w + 0x93, (s8)m->f25 + (by + y1));
            poly += 0x28;
            if (g->box[(i + m->f24) & 0x3F].id != 0) {
                func_8008c25c(bx + 7, (by1D + i * 0x14) + (s8)m->f25, 6, g->box[(i + m->f24) & 0x3F].id);
            } else {
                func_8008c25c(bx + 7, (i * 0x14 + by1D) + (s8)m->f25, 6, 0x64);
            }
        } while (i != 0);
    }
    {
        s32 dy2 = (0x3F - ((m->f24 - 4) & 0x3F)) * 0x14 + 7;
        s32 y = by + dy2;
        u32 t;
        func_800478c4(line, bx + 5, (s8)m->f25 + y, bx + 0xC4, (s8)m->f25 + y);
        t = (m->f24 + 2) & 0x3F;
        if (t < 5 || t == 0x3F) {
            line += 0x10;
        }
    }
    i = 2;
    do {
        i--;
        func_800478c4(line, bx + 5, by + (i * 0x14 + 0x42), bx + 0xC4, by + (i * 0x14 + 0x42));
        if (m->f02 != 0) {
            func_8004788c(line, (D_8012fb70.b.lo + 0x50) & 0xFF, (D_8012fb70.b.lo + 0x40) & 0xFF, D_8012fb70.b.lo & 0x1F);
        } else {
            func_8004788c(line, 0x30, 0x20, 8);
        }
        line += 0x10;
    } while (i != 0);
    func_80043620();
    do {
        poly -= 0x28;
        D_800df6b0.f204 = func_80044fdc(D_800df6b0.f204, poly, 0);
    } while (poly > poly_start);
    do {
        spr--;
        func_80043620();
        D_800df6b0.f208 = func_80043988(D_800df6b0.f208, spr, 0, 0);
    } while ((u8 *)spr > D_800c52dc + 0x3B970);
    do {
        line -= 0x10;
        D_800df6b0.f204 = func_80047298(D_800df6b0.f204, line);
    } while (line > D_800c52dc + 0x3B910);
    func_80043620();
    do {
        tile--;
        tile->f07 = 0x60;
        D_800df6b0.f208 = func_80046f98(D_800df6b0.f208, tile);
    } while ((u8 *)tile > D_800c52dc + 0x3B8F0);
}
