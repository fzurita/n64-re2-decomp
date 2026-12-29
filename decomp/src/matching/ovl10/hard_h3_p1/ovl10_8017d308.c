typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;

typedef struct {
    u8 pad00[0x4];
    u8 xy0[0xC];
    u8 xy1[0xC];
    u8 xy2[0xC];
    u8 xy3[0xC];
} Poly52;

typedef struct {
    s16 f00;
    s16 f02;
    u8 pad04[0x4];
    Poly52 polys[512];
    SVECTOR grid[17][17];
} WaterWork;

extern u8 func_80033604(void);
extern void func_80042de0(SVECTOR *);
extern void func_80042f9c(SVECTOR *, SVECTOR *, SVECTOR *);
extern void func_8004341c(void *);
extern void func_80043460(void *, void *, void *);
extern void func_80043620(void);
extern s32 func_80046208(s32, Poly52 *);
extern s32 ovl10_D_8017e754;
extern WaterWork *ovl10_D_8017e8e0;

void ovl10_8017d308(void) {
    SVECTOR v0, v1, v2, v3;
    Poly52 *poly;
    s16 i, j, k;

    func_80043620();
    poly = ovl10_D_8017e8e0->polys;

    for (i = 0; i < 17; i++) {
        j = 0;
        while (j < 17) {
            if (i == 15 && (j & 1)) {
                ovl10_D_8017e8e0->grid[j][i].vz += func_80033604() & 1;
            }
            if (i == 12 && !(j & 1)) {
                if (ovl10_D_8017e8e0->f02 & 1) {
                    for (k = i; k < 17; k++) {
                        ovl10_D_8017e8e0->grid[j][k].vz += func_80033604() & 1;
                    }
                }
            }
            j++;
        }
    }

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            v0 = (&ovl10_D_8017e8e0->grid[j][i])[0];
            v1 = (&ovl10_D_8017e8e0->grid[j][i])[17];
            v2 = (&ovl10_D_8017e8e0->grid[j][1])[i];
            v3 = (&ovl10_D_8017e8e0->grid[j][18])[i];
            func_80042f9c(&v0, &v1, &v2);
            func_80043460(poly->xy0, poly->xy1, poly->xy2);
            func_80042de0(&v3);
            func_8004341c(poly->xy3);
            ovl10_D_8017e754 = func_80046208(ovl10_D_8017e754, poly++);
        }
    }

    if (++ovl10_D_8017e8e0->f02 > 60) {
        ovl10_D_8017e8e0->f02 = 0;
        ovl10_D_8017e8e0->f00++;
    }
}
