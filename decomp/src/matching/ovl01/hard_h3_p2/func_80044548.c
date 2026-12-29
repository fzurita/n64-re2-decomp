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
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f_0;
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
    u8 pad_C[0xE];
    u16 f_1A;         /* 0x1A */
    s16 x1;           /* 0x1C */
    s16 y1;           /* 0x1E */
    u8 u1;            /* 0x20 */
    u8 v1;            /* 0x21 */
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
extern Gfx D_800efdf0[];
extern Gfx D_800efe68[];
extern f32 D_801127f8;
extern f32 D_801127fc;

#define GBI(dl, a, b) { Gfx *_g = (dl)++; _g->w0 = (a); _g->w1 = (b); }

Gfx *func_80044548(Gfx *dl, Spr44 *arg1) {
    Tex44 *tex;
    s16 sx0, sx1, sy0, sy1;
    u16 sw, sh;
    u16 tu, tv, tw, th;
    f32 scale_x;
    u16 slices;
    s32 u_rem;
    s32 load_w;

    if (dl > D_800dd4c0) {
        return dl;
    }

    tex = arg1->tex;
    D_800efd90 = 0;
    arg1->f_22 = 0;
    slices = 1;

    if (arg1->x0 > arg1->x1) {
        sx1 = arg1->x0;
        sx0 = arg1->x1;
    } else {
        sx0 = arg1->x0;
        sx1 = arg1->x1;
    }

    if (arg1->y0 > arg1->y1) {
        sy1 = arg1->y0;
        sy0 = arg1->y1;
    } else {
        sy0 = arg1->y0;
        sy1 = arg1->y1;
    }

    if (sx1 < 0 || sy1 < 0 || sx0 >= 320 || sy0 >= 240) {
        return dl;
    }

    sx0 = (s32)(sx0 * D_801127f8);
    sx1 = (s32)(sx1 * D_801127f8);
    sy0 = (s32)(sy0 * D_801127fc);
    sy1 = (s32)(sy1 * D_801127fc);
    sw = sx1 - sx0;
    sh = sy1 - sy0;
    tu = arg1->u0;
    tw = arg1->u1 - tu;
    tv = arg1->v0;
    th = arg1->v1 - tv;
    scale_x = (f32)tw / (f32)sw;
    if (sx0 < 0) {
        s16 cut = (s32)(sx0 * scale_x);
        if (-cut >= tw) {
            return dl;
        }
        tu -= cut;
        sx0 = 0;
    }
    if (sy0 < 0) {
        s16 cut = -(s32)(sy0 * scale_x);
        if (cut >= th) {
            return dl;
        }
        tv += cut;
        sy0 = 0;
    }

    u_rem = tu & 0xF;
    load_w = tw;
    load_w = (load_w + u_rem + 0xF) & 0xFFF0;
    tu &= 0xFFF0;
    if (load_w * th > 0x1000) {
        th >>= 1;
        sh >>= 1;
        sy1 = sy0 + sh;
        slices = 2;
    }

    if (D_800efd94 == -1 || D_800efda4 != 1) {
        if (D_800efd90 == 0) {
            GBI(dl, 0xE7000000, 0);
            D_800efd90 = 1;
        }
        GBI(dl, 0xDE000000, (u32)D_800efdf0);
        GBI(dl, 0xD7000002, 0x80008000);
        D_800efda4 = 1;
    } else {
        if (D_800efd90 == 0) {
            GBI(dl, 0xE7000000, 0);
            D_800efd90 = 1;
        }
        GBI(dl, 0xDE000000, (u32)D_800efe68);
    }

    if ((u32)D_800efd94 != arg1->u.rgba || (u32)D_800efd98 != tex->f_0.w) {
        u8 mode;
        if (D_800efd90 == 0) {
            GBI(dl, 0xE7000000, 0);
            D_800efd90 = 1;
        }
        mode = arg1->u.c.a;
        switch (mode & 0xF) {
        case 0:
            if (!((tex->f_0.w != 0 && !(mode & 0x10)) || (mode & 0x20))) {
                GBI(dl, 0xE200001C, 0x005049D8);
                GBI(dl, 0xFCFFFFFF, 0xFFFCF279);
            } else {
                u16 c;
                u32 a;
                u16 *p;
                GBI(dl, 0xE200001C, 0x005048D0);
                p = (u16 *)(tex->f_18 + arg1->f_A);
                c = p[tex->f_0.b.b0];
                a = tex->f_0.b.b1;
                arg1->u.c.r = (c & 0xF800) >> 8;
                arg1->u.c.g = (c & 0x07C0) >> 3;
                arg1->u.c.b = (c & 0x003E) << 2;
                GBI(dl, 0xFA000000,
                    (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | a);
                GBI(dl, 0xFC119623, 0xFF2FFFFF);
            }
            break;
        case 1:
            if (!((tex->f_0.w != 0 && !(mode & 0x10)) || (mode & 0x20))) {
                GBI(dl, 0xE200001C, 0x005049D8);
                GBI(dl, 0xFA000000, 0x3E3E3E5C);
                GBI(dl, 0xFCF197E3, 0x112FFFFF);
            } else {
                GBI(dl, 0xE200001C, 0x005048D0);
                arg1->u.c.b = 0;
                arg1->u.c.g = 0;
                arg1->u.c.r = 0;
                GBI(dl, 0xFA000000,
                    (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | 0x9E);
                GBI(dl, 0xFC119623, 0xFF2FFFFF);
            }
            break;
        case 2:
        default:
            GBI(dl, 0xE200001C, 0x005048D0);
            if (!((tex->f_0.w != 0 && !(arg1->u.c.a & 0x10)) || (arg1->u.c.a & 0x20))) {
                GBI(dl, 0xFA000000, 0x80808058);
                GBI(dl, 0xFCFF97FF, 0xFF2CFE7F);
            } else {
                u16 *p = (u16 *)(tex->f_18 + arg1->f_A);
                u16 c = p[tex->f_0.b.b0];
                u32 a = tex->f_0.b.b1;
                arg1->u.c.r = (c & 0xF800) >> 8;
                arg1->u.c.g = (c & 0x07C0) >> 3;
                arg1->u.c.b = (c & 0x003E) << 2;
                GBI(dl, 0xFA000000,
                    (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | a);
                GBI(dl, 0xFC119623, 0xFF2FFFFF);
            }
            break;
        }
        D_800efd94 = arg1->u.rgba;
        D_800efd98 = tex->f_0.w;
    }

    if (!((tex->f_0.w != 0 && !(arg1->u.c.a & 0x10)) || (arg1->u.c.a & 0x20))) {
        u32 pal = tex->f_18 + arg1->f_A;
        if (D_800efda0 != pal) {
            D_800efda0 = pal;
            GBI(dl, 0xFD100000, pal);
            GBI(dl, 0xE8000000, 0);
            GBI(dl, 0xF5000100, 0x07000000);
            GBI(dl, 0xE6000000, 0);
            GBI(dl, 0xF0000000, 0x0703C000);
            GBI(dl, 0xE7000000, 0);
        }
    } else {
        D_800efda0 = (u32)-1;
        GBI(dl, 0xE3001001, 0);
    }

    {
        while (1) {
            u32 img;
            if (slices == 0) {
                break;
            }
            if (dl > D_800dd4c0) {
                return dl;
            }
            img = tex->f_14 + (tu >> 1) + (tex->f_4 >> 1) * tv;
            if (tex->f_0.w == 0 && !(arg1->u.c.a & 0x20)) {
                GBI(dl, 0xFD480000 | (((tex->f_4 >> 1) - 1) & 0xFFF), img);
                GBI(dl, 0xF5480000 | (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9), 0x07080200);
                GBI(dl, 0xE6000000, 0);
                GBI(dl, 0xF4000000,
                    0x07000000 | ((((load_w - 1) << 1) & 0xFFF) << 12) | (((th - 1) << 2) & 0xFFF));
                GBI(dl, 0xE7000000, 0);
                GBI(dl, 0xF5400000 | (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9), 0x00080200);
                GBI(dl, 0xF2000000, ((((load_w - 1) << 2) & 0xFFF) << 12) | (((th - 1) << 2) & 0xFFF));
            } else {
                GBI(dl, 0xFD880000 | (((tex->f_4 >> 1) - 1) & 0xFFF), img);
                GBI(dl, 0xF5880000 | (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9), 0x07080200);
                GBI(dl, 0xE6000000, 0);
                GBI(dl, 0xF4000000,
                    0x07000000 | ((((load_w - 1) << 1) & 0xFFF) << 12) | (((th - 1) << 2) & 0xFFF));
                GBI(dl, 0xE7000000, 0);
                GBI(dl, 0xF5800000 | (((((load_w >> 1) + 7) >> 3) & 0x1FF) << 9), 0x00080200);
                GBI(dl, 0xF2000000, ((((load_w - 1) << 2) & 0xFFF) << 12) | (((th - 1) << 2) & 0xFFF));
            }
            D_800efd9c = img;
            if (sw != 0 && sh != 0) {
                f64 k1024 = 1024.0;
                GBI(dl, 0xEE000000, (arg1->f_1A << 16) | 1);
                GBI(dl, 0xE4000000 | (((sx1 << 2) & 0xFFC) << 12) | ((sy1 << 2) & 0xFFC),
                    (((sx0 << 2) & 0xFFC) << 12) | ((sy0 << 2) & 0xFFC));
                GBI(dl, 0xE1000000, u_rem << 21);
                GBI(dl, 0xF1000000,
                    ((s32)(((f64)tw * k1024) / (f64)sw) << 16) |
                        ((s32)(((f64)th * k1024) / (f64)sh) & 0xFFFF));
            }
            slices--;
            sy0 += sh;
            sy1 += sh;
            tv += th;
        }
    }

    return dl;
}
