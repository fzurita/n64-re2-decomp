typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 r, g, b, a;
    s16 x0, y0, x1, y1;
    u8 padC[4];
} Line98;

typedef struct {
    u8 pad0[0xA];
    s16 fA;
    void *fC;
    u8 pad10[4];
} Spr98;

typedef struct {
    u8 pad0[0x3C];
    u16 f3C;
    u16 f3E;
    u8 pad40[0x20];
    u16 f60;
    s8 f62;
    s8 f63;
    s16 f64;
    s16 f66;
} Menu98;

typedef struct {
    u8 pad0[0x18204];
    void *f18204;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x204];
    void *f204;
} GlobalDF6B0;

typedef struct {
    u8 r, g, b, dr, dg, db;
} Color98;

extern void *func_80043988(void *, void *, s32, s32);
extern void *func_80047298(void *, void *);
extern void func_800478ac(void *, u16, u16);
extern void func_800478b8(void *, u16, u16);

extern u32 D_800c52dc;
extern GlobalC76B0 D_800c76b0;
extern GlobalDF6B0 D_800df6b0;
extern Menu98 D_8012bf98;
extern s32 D_8012f584;
extern Color98 D_8013141c[];
extern u8 *D_8013143c[];

void func_800981d8(s32 arg0) {
    u32 base;
    Spr98 *spr;
    Line98 *line;
    Menu98 *m = &D_8012bf98;
    u8 *tbl = D_8013143c[arg0];
    s32 i = 0x20;
    base = D_800c52dc;
    spr = (Spr98 *)(base + 0x3B800);
    line = (Line98 *)(base + 0x3B828);

    m->f60 = (m->f60 + 1) & 0x7F;

    switch (m->f62) {
        case 0: {
            Color98 *base = D_8013141c;
            Color98 *col = base + arg0;
            do {
                u32 x;
                i--;
                x = (s16)m->f60 - i;
                if (x < 0x50U) {
                    s16 sx, sy;
                    line->r = col->r - col->dr * i;
                    line->g = col->g - col->dg * i;
                    line->b = col->b - col->db * i;
                    sx = m->f3C + 0xC + x;
                    line->x0 = sx;
                    line->x1 = sx;
                    sy = tbl[x * 2] + (m->f3E + 2);
                    line->y0 = sy;
                    line->y1 = sy + tbl[x * 2 + 1];
                    line++;
                }
            } while (i != 0);
            break;
        }
        case 1:
            if (m->f63 == 0) {
                m->f64 += 3;
                do {
                    s32 x;
                    i--;
                    x = m->f64 - i;
                    if ((u32)(x - 0xB) < 0x52U) {
                        s16 sx;
                        s32 g = 0xFF - i * 8;
                        line->r = 0x10;
                        line->g = g;
                        line->b = 0x10;
                        sx = m->f3C + x;
                        line->x1 = sx;
                        line->x0 = sx;
                        line->y0 = m->f3E + 4;
                        line->y1 = m->f3E + 0x23;
                        line++;
                    }
                } while (i != 0);
                if (m->f64 >= 0x81) {
                    m->f63 = 1;
                }
            } else {
                m->f64 = 0xA;
                m->f62 = 0;
                m->f63 = 0;
                m->f60 = 0;
            }
            break;
        case 2:
            if (m->f63 != 0) {
                m->f66 = 0x46;
                m->f62 = 0;
                m->f63 = 0;
                m->f60 = 0;
            } else {
                m->f66 -= 3;
                do {
                    s32 y;
                    i--;
                    y = m->f66 - i;
                    if ((u32)(y - 3) < 0x21U) {
                        s16 sy;
                        line->g = 0x10;
                        line->r = 0x10;
                        line->b = i * 8;
                        line->x0 = m->f3C + 0xB;
                        line->x1 = m->f3C + 0x5C;
                        sy = m->f3E + y;
                        line->y1 = sy;
                        line->y0 = sy;
                        line++;
                    }
                } while (i != 0);
                if (m->f66 < -0x14) {
                    m->f63 = 1;
                }
            }
            break;
        case 3:
            if (m->f63 != 0) {
                m->f64 = 0xA;
                m->f62 = 0;
                m->f63 = 0;
                m->f60 = 0;
            } else {
                m->f64 += 3;
                do {
                    s32 x;
                    i--;
                    x = m->f64 - i;
                    if ((u32)(x - 0xB) < 0x52U) {
                        s16 sx;
                        s32 c = 0xFF - i * 8;
                        line->r = c;
                        line->g = c;
                        line->b = 0x10;
                        sx = m->f3C + x;
                        line->x1 = sx;
                        line->x0 = sx;
                        line->y0 = m->f3E + 4;
                        line->y1 = m->f3E + 0x23;
                        line++;
                    }
                } while (i != 0);
                if (m->f64 >= 0x81) {
                    m->f63 = 1;
                }
            }
            break;
    }

    func_800478ac(spr, arg0 * 0x2E, 0x23);
    func_800478b8(spr, m->f3C + 0x2F, m->f3E + 0x19);
    spr->fC = &D_8012f584;
    spr->fA = 0x20;
    D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, spr, 0, 0);
    spr++;
    func_800478b8(spr, m->f3C + 2, m->f3E);
    D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, spr, 0, 0);
    do {
        spr--;
        D_800c76b0.f18204 = func_80043988(D_800c76b0.f18204, spr, 0, 0);
    } while ((u32)(D_800c52dc + 0x3B814) < (u32)spr);
    while ((u32)(D_800c52dc + 0x3B828) < (u32)line) {
        line--;
        D_800df6b0.f204 = func_80047298(D_800df6b0.f204, line);
    }
}
