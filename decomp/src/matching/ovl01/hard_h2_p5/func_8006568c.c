typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16; typedef unsigned int u32; typedef int s32;
typedef struct { u16 x0, y0, x1, y1, p0, p1; } Rect;
typedef struct { u16 count, pad, x0, y0, x1, y1; } SRect;
typedef struct { u8 pad[0x38]; SRect *f38; } Room;
typedef struct { u8 pad[0x1827C]; Room *f1827c; } Glob;
extern Glob D_800c76b0;
s32 func_8006568c(s32 arg0, s32 arg1) {
    SRect *tbl = D_800c76b0.f1827c->f38;
    u16 i = tbl->count;
    Rect *p = (Rect *)&tbl[i].x0;
    do {
        u16 w; u32 dx, ww;
        p--;
        i--;
        w = p->x1 - p->x0;
        dx = (u16)(arg0 - p->x0);
        do { do { do { ww = w; } while (0); } while (0); } while (0);
        if (dx < ww) {
            u16 h = p->y1 - p->y0;
            u32 dy = (u16)(arg1 - p->y0);
            u32 hh;
            do { do { do { hh = h; } while (0); } while (0); } while (0);
            if (dy < hh) {
                return i;
            }
        }
    } while (i != 0);
    return 0xFF;
}