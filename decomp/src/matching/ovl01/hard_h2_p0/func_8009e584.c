typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    s32 f04;
    s32 f08;
} Item9e584;

typedef struct {
    u16 f00;
    u16 f02;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
} Spr9e584;

typedef struct {
    union {
        s32 col;
        struct {
            u8 r, g, b, code;
        } c;
    } u0;
    s16 x0, y0;
    u8 u0_, v0;
    s16 clut;
    s16 x1, y1;
    u8 u1, v1;
    s16 tpage;
    s16 x2, y2;
    u8 u2, v2;
    u16 pad26;
    s16 x3, y3;
    u8 u3, v3;
    u16 pad34;
    void *tex;
} Poly9e584;

typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
    u8 pad18208[0x330];
    u8 f18538;
} Global9e584;

extern void func_80043620(void);
extern s32 func_80044fdc(s32, Poly9e584 *, s32);
extern Global9e584 D_800c76b0;
extern Spr9e584 D_801321f4[];
extern s32 D_80132708;
extern u16 D_80132730;
extern s16 D_80132732;
extern u16 D_80132734;
extern s16 D_80132736;
extern s16 D_80132738;
extern Item9e584 *D_80132748;
extern Poly9e584 D_8013274c[][32];

void func_8009e584(void) {
    Item9e584 *item;
    Poly9e584 *poly;
    s32 cnt;
    Spr9e584 *spr;
    s32 col;
    s16 x, y;
    s16 x2, y2;
    s16 u2;
    u8 v2;
    Poly9e584 *cur;

    func_80043620();
    if (D_80132730 != 0) {
        D_80132730--;
        D_80132732 = 0;
    } else {
        D_80132730 = 10;
        D_80132732 = -1;
    }
    if (D_80132734 != 0) {
        D_80132734--;
        D_80132736 = 0;
    } else {
        D_80132734 = 3;
        D_80132736 = -1;
    }
    item = D_80132748;
    cnt = D_80132738;
    poly = D_8013274c[D_800c76b0.f18538];
    do {
        cnt--;
        if (item->f01 & 0x10) {
            item->f00 = 0;
        }
        if ((item->f00 & 1) && ((item->f01 >> 4) == 2)) {
            spr = &D_801321f4[item->f03];
            if (item->f00 & 4) {
                item->f08 += 0x20202;
                if (item->f08 > 0x60605F) {
                    item->f08 = 0x606060;
                    item->f00 &= ~6;
                }
            }
            if (item->f00 & 8) {
                item->f08 -= 0x10101;
                if (item->f08 <= 0) {
                    item->f08 = 0;
                    item->f00 &= ~8;
                }
            }
            col = item->f08 + 0x2E000000;
            if (item->f00 & 0x20) {
                spr->f08 -= D_80132736 * 2;
                spr->f09 -= D_80132736 * 2;
            }
            if (item->f00 & 0x40) {
                spr->f08 += D_80132736 * 2;
                spr->f09 += D_80132736 * 2;
            }
            x = (0x140 - spr->f08) / 2;
            y = (0xF0 - spr->f09) / 2;
            x2 = x + spr->f08;
            y2 = y + spr->f09;
            u2 = spr->f04 + spr->f06;
            v2 = spr->f05 + spr->f07;
            poly->u0.col = col;
            cur = poly;
            poly->x0 = x;
            poly->y0 = y;
            poly->u0_ = spr->f04;
            poly->v0 = spr->f05;
            poly->clut = 0;
            poly->x1 = x2;
            poly->y1 = y;
            poly->u1 = u2;
            poly->v1 = spr->f05;
            poly->tpage = spr->f00 + 0xA0;
            poly->x2 = x;
            poly->y2 = y2;
            poly->u2 = spr->f04;
            poly->v2 = v2;
            poly->x3 = x2;
            poly->y3 = y2;
            poly->u3 = u2;
            poly->v3 = v2;
            poly->tex = &D_80132708;
            poly->u0.c.code = 4;
            poly++;
            D_800c76b0.f18204 = func_80044fdc(D_800c76b0.f18204, cur, 0);
        }
        item++;
    } while (cnt != 0);
}
