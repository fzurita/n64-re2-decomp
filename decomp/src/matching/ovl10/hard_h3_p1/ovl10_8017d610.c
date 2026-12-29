typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    u8 pad0[0x34];
} Poly34;

typedef struct {
    u16 f00;
    s16 f02;
    u8 pad04[4];
    Poly34 polys[0x200];
    SVECTOR verts[17][17];
    s16 heights[17][17];
} WaterGrid;

extern s32 func_80040968(s32);
extern void func_80042de0(SVECTOR *);
extern void func_80042f9c(SVECTOR *, SVECTOR *, SVECTOR *);
extern void func_8004341c(void *);
extern void func_80043460(void *, void *, void *);
extern void func_80043620(void);
extern void *func_80046208(void *, void *);
extern void *ovl10_D_8017e754;
extern WaterGrid *ovl10_D_8017e8e0;

void ovl10_8017d610(void) {
    SVECTOR sp10;
    SVECTOR sp18;
    SVECTOR sp20;
    SVECTOR sp28;
    s16 x, y;
    u8 *p;
    s32 c;
    u8 out_c;

    func_80043620();
    for (x = 0; x < 17; x++) {
        for (y = 0; y < 17; y++) {
            s16 h;
            s32 s;
            s32 den;
            ovl10_D_8017e8e0->verts[y][x].vy = 0;
            h = ovl10_D_8017e8e0->heights[y][x];
            s = func_80040968((h << 6) - (ovl10_D_8017e8e0->f02 << 7)) >> 6;
            den = (h * 20) / 255 + 80;
            s = s * ovl10_D_8017e8e0->f02;
            s = (s / den) + 0x29F;
            ovl10_D_8017e8e0->verts[y][x].vy += s;
        }
    }
    p = (u8 *)ovl10_D_8017e8e0 + 8;
    for (x = 0; x < 16; x++) {
        for (y = 0; y < 16; y++) {
            s32 v;
            sp10 = (&ovl10_D_8017e8e0->verts[y][x])[0];
            sp18 = (&ovl10_D_8017e8e0->verts[y][x])[17];
            sp20 = (&ovl10_D_8017e8e0->verts[y][1])[x];
            sp28 = (&ovl10_D_8017e8e0->verts[y][18])[x];
            func_80042f9c(&sp10, &sp18, &sp20);
            func_80043460(p + 4, p + 0x10, p + 0x1C);
            func_80042de0(&sp28);
            func_8004341c(p + 0x28);
            c = *p;
            v = c - ((255 - ovl10_D_8017e8e0->heights[y][x]) >> 5);
            if (v < 40) { out_c = 40; } else { out_c = v; }
            *p = out_c;
            ovl10_D_8017e754 = func_80046208(ovl10_D_8017e754, p);
            p += 0x34;
        }
    }
    if (((u32)p << 1) & 1U) {
        if (p[0] & 1) {
            s32 t1 = p[0];
            s32 t2 = p[1];
            out_c = p[2];
            p[4] = (u8)((t1 ^ t2) + out_c);
        } else {
            c = p[1];
            p[5] = (u8)c;
        }
    }
    ovl10_D_8017e8e0->f02++;
    if (ovl10_D_8017e8e0->f02 > 200) {
        ovl10_D_8017e8e0->f02 = 0;
        ovl10_D_8017e8e0->f00++;
    }
}
