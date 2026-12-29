typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    union {
        u32 rgba;
        struct {
            u8 r, g, b, a;
        } c;
    } u;
    u16 x0;
    u16 y0;
    u16 x1;
    u16 y1;
} Rect47;

extern s32 D_800efd94;
extern s32 D_800efda4;
extern s32 D_800efda8;
extern s32 D_800efe68;
extern f32 D_801127f8;
extern f32 D_801127fc;

#define GBI(dl, a, b) { Gfx *_g = (dl)++; _g->w0 = (a); _g->w1 = (b); }

Gfx *func_80047298(Gfx *dl, Rect47 *arg1) {
    u16 x0 = (u32)(arg1->x0 * D_801127f8) + 1;
    u16 y0 = (u32)(arg1->y0 * D_801127fc);
    u16 x1 = (u32)(arg1->x1 * D_801127f8) + 1;
    u16 y1 = (u32)(arg1->y1 * D_801127fc) + 1;
    u16 x2 = (u32)(arg1->x0 * D_801127f8);
    u16 y2 = (u32)(arg1->y0 * D_801127fc) + 1;
    u16 x3 = (u32)(arg1->x1 * D_801127f8);
    u16 y3 = (u32)(arg1->y1 * D_801127fc);

    GBI(dl, 0xE7000000, 0);

    if (D_800efda4 != 0) {
        GBI(dl, 0xD9C0F9FB, 0);
        GBI(dl, 0xD7000000, 0x80008000);
        D_800efda4 = 0;
    }

    GBI(dl, 0xDE000000, (u32)&D_800efe68);

    if (arg1->u.rgba != (u32)D_800efd94) {
        switch (arg1->u.c.a) {
        case 0:
            GBI(dl, 0xE200001C, 0x00504240);
            GBI(dl, 0xFA000000,
                (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8) | 0xFF);
            GBI(dl, 0xFCFFFFFF, 0xFFFDF6FB);
            break;
        case 4: {
            s32 sum;
            s16 alpha;
            s32 a2;
            GBI(dl, 0xE200001C, 0x00504240);
            sum = arg1->u.c.b + (arg1->u.c.r + arg1->u.c.g);
            if ((u32)sum < 0x1FFU) {
                alpha = (u32)sum >> 1;
            } else {
                alpha = 0x1FF;
            }
            {
                Gfx *_g = dl++;
                u32 rgb;
                _g->w0 = 0xFA000000;
                rgb = (arg1->u.c.r << 24) | (arg1->u.c.g << 16) | (arg1->u.c.b << 8);
                if (((u32)arg1 << 2) & 1U) rgb = 2;
                a2 = alpha;
                if (((u32)arg1 << 1) & 1U) a2 = 1;
                if ((u32)a2 >= 0x30U) {
                    rgb |= (u8)a2;
                }
                _g->w1 = rgb;
            }
            GBI(dl, 0xFCFFFFFF, 0xFFFDF6FB);
            break;
        }
        }
        D_800efd94 = arg1->u.rgba;
    }

    GBI(dl, 0x01004008, (u32)&D_800efda8);
    GBI(dl, 0x02180000, (x0 << 18) | (y0 << 2));
    GBI(dl, 0x02180002, (x1 << 18) | (y1 << 2));
    GBI(dl, 0x02180004, (x2 << 18) | (y2 << 2));
    GBI(dl, 0x02180006, (x3 << 18) | (y3 << 2));
    GBI(dl, 0x06000204, 0x00040600);

    return dl;
}
