typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u32 f_0;          /* 0x00 */
    u32 f_4;          /* 0x04 */
    u8 pad_8[0xC];
    u32 f_14;         /* 0x14 */
    u32 f_18;         /* 0x18 */
} Tex44;

typedef struct {
    union {
        u32 rgba;
        struct {
            u8 r, g, b, a;
        } c;
    } u;
    s16 x0;           /* 0x04 */
    s16 y0;           /* 0x06 */
    u8 u0;            /* 0x08 */
    u8 v0;            /* 0x09 */
    u16 f_A;          /* 0x0A */
    s16 x1;           /* 0x0C */
    s16 y1;           /* 0x0E */
    u8 u1;            /* 0x10 */
    u8 v1;            /* 0x11 */
    u16 f_12;         /* 0x12 */
    s16 x2;           /* 0x14 */
    s16 y2;           /* 0x16 */
    u8 u2;            /* 0x18 */
    u8 v2;            /* 0x19 */
    u16 f_1A;         /* 0x1A */
    s16 x3;           /* 0x1C */
    s16 y3;           /* 0x1E */
    u8 u3;            /* 0x20 */
    u8 v3;            /* 0x21 */
    u16 f_22;         /* 0x22 */
    Tex44 *tex;       /* 0x24 */
} Spr44;

extern Gfx D_800dd4c0[];
extern u16 D_800efd90;
extern s32 D_800efd94;
extern s32 D_800efd98;
extern u32 D_800efd9c;
extern u32 D_800efda0;
extern s32 D_800efda4;
extern u8 D_800efda8[];
extern Gfx D_800efdf0[];
extern Gfx D_800efe68[];
extern Gfx D_800efec8[];
extern Gfx D_800eff40[];
extern f32 D_801127f8;
extern f32 D_801127fc;

#define GBI(dl, a, b) { Gfx *_g = (dl)++; _g->w0 = (a); _g->w1 = (b); }

Gfx *func_80044fdc(Gfx *dl, Spr44 *arg1, u8 arg2) {
    s16 x0, y0, x1, y1, x2, y2, x3, y3;
    s16 u0, v0;
    s16 tw, th;
    s16 dx, dy;
    Tex44 *tex;
    f32 scale_y;
    u16 u_rem;
    u16 load_w;
    s16 strip_h;
    u16 sx0, sx1, sx2, sx3;
    u16 sy0, sy1, sy2, sy3;
    s16 cur_v;
    u16 v_off0, v_off1;

    if (dl > D_800dd4c0) {
        return dl;
    }

    D_800efd90 = 0;
    y0 = arg1->y0;
    x0 = arg1->x0;
    x1 = arg1->x1;
    x2 = arg1->x2;
    x3 = arg1->x3;
    y1 = arg1->y1;
    y2 = arg1->y2;
    y3 = arg1->y3;

    if (x0 >= 320 && x1 >= 320 && x2 >= 320 && x3 >= 320) {
        return dl;
    }
    if (y0 >= 240 && y1 >= 240 && y2 >= 240 && y3 >= 240) {
        return dl;
    }
    if (x0 < 0 && x1 < 0 && x2 < 0 && x3 < 0) {
        return dl;
    }
    if (y0 < 0 && y1 < 0 && y2 < 0 && y3 < 0) {
        return dl;
    }

    {
        u8 u3, v3;
        u0 = arg1->u0;
        u3 = arg1->u3;
        v0 = arg1->v0;
        v3 = arg1->v3;
        tex = arg1->tex;
        tw = (u0 < u3) ? (u3 - u0) : (u0 - u3);
        if (tw == 0) {
            return dl;
        }
        th = (v0 < v3) ? (v3 - v0) : (v0 - v3);
        if (th == 0) {
            return dl;
        }
    }

    dx = (x3 > x0) ? (x3 - x0) : (x0 - x3);
    if (dx == 0) {
        x0 = x3 + 1;
    }
    dy = (y3 > y0) ? (y3 - y0) : (y0 - y3);
    if (dy == 0) {
        dy = 1;
        y0 = y3 + 1;
    }

    scale_y = (D_801127fc * (f32)dy) / (f32)th;

    if (tex->f_0 == 1) {
        u_rem = u0 & 7;
        u0 &= ~7;
        load_w = (tw + (u_rem + 15)) & ~7;
        if (load_w * th > 0x800) {
            strip_h = 0x800 / load_w;
        } else {
            strip_h = th;
        }
    } else if (tex->f_0 == 0 || (tex->f_0 & 0xFF) == 0xFF) {
        u_rem = u0 & 0xF;
        u0 &= ~0xF;
        load_w = (tw + (u_rem + 15)) & ~0xF;
        if (load_w * th > 0x1000) {
            strip_h = 0x1000 / load_w;
        } else {
            strip_h = th;
        }
    }

    sy0 = (u16)(y0 * D_801127fc);
    sy1 = (u16)(y1 * D_801127fc);
    sy2 = (u16)(y2 * D_801127fc);
    sy3 = (u16)(y3 * D_801127fc);
    sx0 = (u16)(x0 * D_801127f8);
    sx1 = (u16)(x1 * D_801127f8);
    sx2 = (u16)(x2 * D_801127f8);
    sx3 = (u16)(x3 * D_801127f8);

    cur_v = 0;
    v_off0 = 0;
    v_off1 = strip_h;

    if (D_800efd90 == 0) {
        GBI(dl, 0xE7000000, 0);
        D_800efd90 = 1;
    }

    if (D_800efd94 == -1 || D_800efda4 != 1) {
        if (arg2 != 0) {
            GBI(dl, 0xDE000000, (u32)D_800efec8);
        } else {
            GBI(dl, 0xDE000000, (u32)D_800efdf0);
        }
        GBI(dl, 0xD7000002, 0x80008000);
        D_800efda4 = 1;
    } else {
        if (arg2 != 0) {
            GBI(dl, 0xDE000000, (u32)D_800eff40);
        } else {
            GBI(dl, 0xDE000000, (u32)D_800efe68);
        }
    }

    if ((u32)D_800efd94 != arg1->u.rgba || (u32)D_800efd98 != tex->f_0) {
        GBI(dl, 0xE7000000, 0);
        switch (arg1->u.c.a) {
        case 0:
            if (arg1->f_1A != 0) {
                if (arg2 != 0) {
                    GBI(dl, 0xE200001C, 0x00504A70);
                } else {
                    GBI(dl, 0xE200001C, 0x00504A50);
                }
            } else {
                GBI(dl, 0xE200001C, 0x00504240);
            }
            GBI(dl, 0xFA000000,
                (((arg1->u.c.r * 2 - 1) & 0xFF) << 24) |
                (((arg1->u.c.g * 2 - 1) & 0xFF) << 16) |
                (((arg1->u.c.b * 2 - 1) & 0xFF) << 8));
            GBI(dl, 0xFC11FE23, 0xFFFFF3F9);
            break;
        case 1:
            if (arg1->f_1A != 0) {
                GBI(dl, 0xE200001C, 0x00504A50);
            } else {
                GBI(dl, 0xE200001C, 0x00504240);
            }
            GBI(dl, 0xFA000000, 0xFFFFFF5C);
            GBI(dl, 0xFC6196C3, 0x112FFFFF);
            break;
        case 4:
            if (arg1->f_1A != 0) {
                GBI(dl, 0xE200001C, 0x00504A50);
            } else {
                GBI(dl, 0xE200001C, 0x00504240);
            }
            GBI(dl, 0xFA000000, arg1->u.c.b);
            GBI(dl, 0xFCFF97FF, 0xFF2CFE7F);
            break;
        case 2:
        default:
            if (arg2 != 0) {
                GBI(dl, 0xE200001C, 0x00504A70);
            } else {
                GBI(dl, 0xE200001C, 0x005048D0);
            }
            if ((tex->f_0 & 0xFF) == 0xFF) {
                u32 p = tex->f_18 + arg1->f_A;
                u16 c = *(u16 *)(((tex->f_0 >> 24) << 1) + p);
                u32 a = (tex->f_0 >> 16) & 0xFF;
                arg1->u.c.r = ((c & 0xF800) >> 8) + 1;
                arg1->u.c.g = ((c & 0x07C0) >> 3) + 1;
                arg1->u.c.b = ((c & 0x003E) << 2) + 1;
                GBI(dl, 0xFA000000,
                    (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | a);
            } else {
                GBI(dl, 0xFA000000,
                    (((arg1->u.c.r * 2 - 1) & 0xFF) << 24) |
                    (((arg1->u.c.g * 2 - 1) & 0xFF) << 16) |
                    (((arg1->u.c.b * 2 - 1) & 0xFF) << 8) | 0x8A);
            }
            GBI(dl, 0xFC119623, 0xFF2FFFFF);
            break;
        }
        D_800efd94 = arg1->u.rgba;
        D_800efd98 = tex->f_0;
    }

    {
        s32 th_i = th;
        while (1) {
            u16 py0, py1, py2, py3;
            u16 u_shift;
            if (cur_v >= th_i) {
                break;
            }
            if (dl > D_800dd4c0) {
                return dl;
            }
            if (v_off0 != 0) {
                u16 dy0 = sy0 + (u16)(v_off0 * scale_y);
                py1 = dy0;
                py0 = dy0;
            } else {
                py0 = sy0;
                py1 = sy1;
            }
            if (cur_v + strip_h < th_i) {
                u16 dy1;
                cur_v += strip_h;
                dy1 = sy0 + (u16)(v_off1 * scale_y);
                py3 = dy1;
                py2 = dy1;
            } else {
                strip_h = th - cur_v;
                cur_v += strip_h;
                py2 = sy2;
                py3 = sy3;
            }

            if (tex->f_0 == 1) {
                u32 addr = tex->f_14 + u0 + tex->f_4 * v0;
                u_shift = (u_rem + addr) & 7;
                addr &= ~7;
                if (D_800efd9c != (addr | ((u32)load_w << 16))) {
                    u32 line = ((((load_w) + 7) >> 3) & 0x1FF) << 9;
                    u32 lrs, lrt, lrt7;
                    GBI(dl, 0xFD480000 | ((tex->f_4 - 1) & 0xFFF), addr);
                    GBI(dl, 0xF5480000 | line, 0x07080200);
                    D_800efd9c = addr | ((u32)load_w << 16);
                    GBI(dl, 0xE6000000, 0);
                    lrs = (((load_w - 1) << 2) & 0xFFF) << 12;
                    lrt = ((strip_h - 1) << 2) & 0xFFF;
                    lrt7 = lrt | 0x07000000;
                    GBI(dl, 0xF4000000, lrs | lrt7);
                    GBI(dl, 0xE7000000, 0);
                    GBI(dl, 0xF5480000 | line, 0x00080200);
                    GBI(dl, 0xF2000000,
                        ((((load_w - 1) << 2) & 0xFFF) << 12) | lrt);
                }
                if (D_800efda0 != tex->f_18 + arg1->f_A) {
                    GBI(dl, 0xFD100000, tex->f_18 + arg1->f_A);
                    GBI(dl, 0xE8000000, 0);
                    GBI(dl, 0xF5000100, 0x07000000);
                    GBI(dl, 0xE6000000, 0);
                    GBI(dl, 0xF0000000, 0x073FC000);
                    GBI(dl, 0xE7000000, 0);
                    D_800efda0 = tex->f_18 + arg1->f_A;
                }
            } else if (tex->f_0 == 0) {
                u32 addr = tex->f_14 + (u0 >> 1) + (tex->f_4 >> 1) * v0;
                u_shift = u_rem + ((addr & 7) << 1);
                addr &= ~7;
                if (D_800efd9c != (addr | ((u32)load_w << 16))) {
                    u32 line = (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9);
                    u32 lrs, lrt, lrt7;
                    GBI(dl, 0xFD480000 | (((tex->f_4 >> 1) - 1) & 0xFFF), addr);
                    GBI(dl, 0xF5480000 | line, 0x07080200);
                    D_800efd9c = addr | ((u32)load_w << 16);
                    GBI(dl, 0xE6000000, 0);
                    lrs = (((load_w - 1) << 1) & 0xFFF) << 12;
                    lrt = ((strip_h - 1) << 2) & 0xFFF;
                    lrt7 = lrt | 0x07000000;
                    GBI(dl, 0xF4000000, lrs | lrt7);
                    GBI(dl, 0xE7000000, 0);
                    GBI(dl, 0xF5400000 | line, 0x00F80200);
                    GBI(dl, 0xF2000000,
                        ((((load_w - 1) << 2) & 0xFFF) << 12) | lrt);
                }
                if (D_800efda0 != tex->f_18 + arg1->f_A) {
                    GBI(dl, 0xFD100000, tex->f_18 + arg1->f_A);
                    GBI(dl, 0xE8000000, 0);
                    GBI(dl, 0xF50001F0, 0x07000000);
                    GBI(dl, 0xE6000000, 0);
                    GBI(dl, 0xF0000000, 0x0703C000);
                    GBI(dl, 0xE7000000, 0);
                    D_800efda0 = tex->f_18 + arg1->f_A;
                }
            } else if ((tex->f_0 & 0xFF) == 0xFF) {
                u32 raw = tex->f_14 + (u0 >> 1) + (tex->f_4 >> 1) * v0;
                u32 addr;
                GBI(dl, 0xE3001001, 0);
                D_800efda0 = (u32)-1;
                u_shift = u_rem + ((raw & 7) << 1);
                addr = raw & ~7;
                if (D_800efd9c != (addr | ((u32)load_w << 16))) {
                    u32 line = (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9);
                    u32 lrs, lrt, lrt7;
                    D_800efd9c = addr | ((u32)load_w << 16);
                    GBI(dl, 0xFD880000 | (((tex->f_4 >> 1) - 1) & 0xFFF), addr);
                    lrs = (((load_w - 1) << 1) & 0xFFF) << 12;
                    lrt = ((strip_h - 1) << 2) & 0xFFF;
                    GBI(dl, 0xF5880000 | line, 0x07080200);
                    GBI(dl, 0xE6000000, 0);
                    lrt7 = lrt | 0x07000000;
                    GBI(dl, 0xF4000000, lrs | lrt7);
                    GBI(dl, 0xE7000000, 0);
                    GBI(dl, 0xF5800000 | line, 0x00F80200);
                    GBI(dl, 0xF2000000,
                        ((((load_w - 1) << 2) & 0xFFF) << 12) | lrt);
                }
            }

            GBI(dl, 0x01004008, (u32)D_800efda8);
            py0 <<= 2;
            py1 <<= 2;
            py2 <<= 2;
            py3 <<= 2;
            GBI(dl, 0x02180000, ((u32)sx0 << 18) | py0);
            GBI(dl, 0x02180002, ((u32)sx1 << 18) | py1);
            GBI(dl, 0x02180004, ((u32)sx2 << 18) | py2);
            GBI(dl, 0x02180006, ((u32)sx3 << 18) | py3);
            GBI(dl, 0xEE000000, (arg1->f_1A << 16) | 1);
            GBI(dl, 0x02140000, (u32)u_shift << 22);
            GBI(dl, 0x02140002, (u32)(u_shift + tw) << 22);
            GBI(dl, 0x02140004, ((u32)u_shift << 22) | ((s32)strip_h << 6));
            GBI(dl, 0x02140006, ((u32)(u_shift + tw) << 22) | ((s32)strip_h << 6));
            GBI(dl, 0x07000406, 0x00000602);

            v0 += strip_h;
            v_off0 += strip_h;
            v_off1 += strip_h;
        }
    }

    GBI(dl, 0xE7000000, 0);
    if (arg2 != 0) {
        GBI(dl, 0xE3001201, 0x2000);
        GBI(dl, 0xE3001801, 0xC0);
    }
    return dl;
}
