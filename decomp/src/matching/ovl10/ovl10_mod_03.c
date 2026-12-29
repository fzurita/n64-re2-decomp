/* Merged Pure-C TU: ovl10/ovl10_mod_03 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u32 hi;
    u32 lo;
} Gfx;
typedef struct {
    u8 pad0[0x18208];
    Gfx *f18208;
    u8 pad1[0x19A3C - 0x1820C];
    u32 f19A3C;
} S_800c76b0;
typedef struct {
    s32 f00;
    u8 pad04[6];
    s16 f0A;
    u8 pad0C[0xA];
    s16 f16;
    u8 pad18[0x18];
    s32 *f30;
} Elem34;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec;
typedef struct {
    u8 pad00[2];
    s16 f02;
    s8 f04;
    s8 f05;
    u8 pad06[2];
    Elem34 elems[2][256];
    SVec sv[17][17];
    s16 dist[17][17];
    u8 pad7352[0x10F54 - 0x7352];
    s16 f10F54;
    s16 f10F56;
} Ovl10Buf;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
} GState;
typedef struct {
    u8 pad00[0x7354];
    Elem34 elems[3][2][128];
} Ovl10Buf_u2;
typedef struct {
    u8 f00;
    u8 pad01[3];
    u8 f04[12];
    u8 f10[12];
    u8 f1C[12];
    u8 f28[8];
    s32 f30;
} Elem34_u3;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVec_u3;
typedef struct {
    u16 f00;
    s16 f02;
    u8 f04;
    u8 f05;
    u8 pad06[2];
    Elem34_u3 elems[2][256];
    SVec_u3 sv[17][17];
    s16 dist[17][17];
    u8 pad7352[0x10F54 - 0x7352];
    s16 f10F54;
    s16 f10F56;
} Ovl10Buf_u3;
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
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u5;
typedef struct {
    u8 pad0[0x34];
} Poly34;
typedef struct {
    u16 f00;
    s16 f02;
    u8 pad04[4];
    Poly34 polys[0x200];
    SVECTOR_u5 verts[17][17];
    s16 heights[17][17];
} WaterGrid;
typedef struct {
    u8 f00;
    u8 pad01[3];
    u8 f04[12];
    u8 f10[6];
    s16 f16;
    u8 f18[4];
    u8 f1C[12];
    u8 f28[8];
    s32 f30;
} Elem34_u7;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVec_u7;
typedef struct {
    u16 f00;
    s16 f02;
    u8 f04;
    u8 f05;
    s16 f06;
    Elem34_u7 elems[2][256];
    SVec_u7 sv[17][17];
    s16 dist[17][17];
    s16 pad7352;
    Elem34_u7 elems2[3][256];
    s16 f10F54;
    s16 f10F56;
} Ovl10Buf_u7;
typedef struct {
    u8 pad0[0x19A3C];
    s32 unk19A3C;
    u8 pad1[0x1C];
    s32 unk19A5C;
    u8 pad2[0x2DC];
    u8 *unk19D3C;
} S_800c76b0_u8;

extern s16 D_800e9134;
extern Gfx *D_8010b6f8;
extern s32 ovl10_D_8017e8b4[];
extern void (*ovl10_D_8017e8d0[])();
extern s32 D_800c52dc;
extern u8 ovl10_D_8017e734;

extern void func_800428e0();
extern void func_80042d60();
extern void func_80042dac();
extern void func_800828ac();
extern s32 func_800408c0(s32);
extern s32 func_80040bb4(s32);
extern void func_80047914(Elem34 *, u16, u16, u16, u16, u16, u16, u16, u16);
extern void func_8004341c(void *);
extern void func_80043460(void *, void *, void *);
extern void func_80043620(void);
extern u8 func_80033604(void);
extern s32 func_80040968(s32);
extern void func_80077adc(s32, s32);
extern s32 func_8003994c();
extern s32 func_800479c8();
extern s32 ovl10_8017e20c();
void ovl10_8017d9a0(void);

void ovl10_8017c8f0(void) {
    extern S_800c76b0 D_800c76b0;
    extern Gfx *ovl10_D_8017e754;
    extern u16 *ovl10_D_8017e8e0;

    Gfx *g;

    ovl10_D_8017e754 = D_8010b6f8;
    func_800828ac(&ovl10_D_8017e8b4[0], &ovl10_D_8017e8b4[3]);
    func_800428e0(0xD0);
    func_80042d60(&D_800e9134);
    func_80042dac(&D_800e9134);
    if (D_800c76b0.f19A3C & 0x100) {
        ovl10_8017d9a0();
    }
    ovl10_D_8017e8d0[*ovl10_D_8017e8e0]();
    g = ovl10_D_8017e754++;
    g->hi = 0xDF000000;
    g->lo = 0;
    g = D_800c76b0.f18208++;
    g->hi = 0xDE000000;
    g->lo = (u32)D_8010b6f8;
}

void ovl10_8017c9ec(void) {
    extern GState D_800c76b0;
    extern Ovl10Buf *ovl10_D_8017e8e0;
    extern s32 ovl10_D_8017e8e4;

    s16 j, i, k;
    u16 u, v;
    u16 w, h;
    Elem34 *p;
    s16 dx, dy;

    for (i = 0; i < 2; i++) {
        v = 0;
        p = ovl10_D_8017e8e0->elems[i];
        for (j = 0; j < 17; j++) {
            u = 0;
            k = 0;
            while (k < 17) {
                if (i != 0) {
                    s16 z;
                    ovl10_D_8017e8e0->sv[k][j].x = k * 30;
                    ovl10_D_8017e8e0->sv[k][j].z = j * 11;
                    ovl10_D_8017e8e0->sv[k][j].z += func_800408c0(k << 12) >> 9;
                    z = ovl10_D_8017e8e0->sv[k][j].z;
                    dx = 240 - k * 30;
                    dy = 88 - z;
                    ovl10_D_8017e8e0->sv[k][j].y = 530;
                    ovl10_D_8017e8e0->dist[k][j] = func_80040bb4(dx * dx + dy * dy);
                }
                if (j != 16 && k != 16) {
                    p->f16 = 0xB5;
                    p->f0A = 0;
                    p->f30 = &ovl10_D_8017e8e4;
                    p->f00 = 0x20202002;
                    if (k == 15) {
                        w = 15;
                    } else {
                        w = 16;
                    }
                    if (j == 15) {
                        h = 3;
                    } else {
                        h = 4;
                    }
                    func_80047914(p, u, v, (u16)(w + u), v, u, (u16)(h + v), (u16)(w + u), (u16)(h + v));
                    p++;
                    u += 16;
                }
                k++;
            }
            v += 4;
        }
    }
    ovl10_D_8017e8e0->f02 = 0;
    ovl10_D_8017e8e0->f10F56 = 0;
    ovl10_D_8017e8e0->f04 = 0xF;
    ovl10_D_8017e8e0->f05 = 1;
    ovl10_D_8017e8e0->f10F54 = (D_800c76b0.f19A3C & 0x100) ? 0x34 : 0x16;
}

void ovl10_8017ccec(void) {
    extern Ovl10Buf_u2 *ovl10_D_8017e8e0;
    extern s32 ovl10_D_8017e8e4;

    s16 i, j, k, l;
    u16 u, v;
    u16 w, h;
    Elem34 *p;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 2; j++) {
            v = 0x40;
            p = ovl10_D_8017e8e0->elems[i][j];
            for (k = 0; k < 16; k++) {
                u = 0;
                for (l = 0; l < 8; l++) {
                    p->f16 = 0x95;
                    p->f30 = &ovl10_D_8017e8e4;
                    p->f0A = 0;
                    p->f00 = 2;
                    if (l == 7) {
                        w = 0x1F;
                    } else {
                        w = 0x20;
                    }
                    if (k == 15) {
                        h = 7;
                    } else {
                        h = 8;
                    }
                    func_80047914(p, u, v, (u16)(w + u), v, u, (u16)(h + v), (u16)(w + u), (u16)(h + v));
                    p++;
                    u += 0x20;
                }
                v += 8;
            }
        }
    }
}

void ovl10_8017cee8(void) {
    extern void func_80042de0(SVec_u3 *);
    extern void func_80042f9c(SVec_u3 *, SVec_u3 *, SVec_u3 *);
    extern void *func_80046208(void *, Elem34_u3 *);
    extern void *ovl10_D_8017e754;
    extern Ovl10Buf_u3 *ovl10_D_8017e8e0;

    SVec_u3 v0, v1, v2, v3;
    s16 i, j;
    Elem34_u3 *p;
    s16 t, c;

    func_80043620();
    ovl10_D_8017e8e0->f02++;
    if (ovl10_D_8017e8e0->f02 >= ovl10_D_8017e8e0->f10F54) {
        for (i = 0; i < 17; i++) {
            j = 0;
            while (j < 17) {
                if (ovl10_D_8017e8e0->f04 != 0) {
                    ovl10_D_8017e8e0->sv[j][i].vy += ovl10_D_8017e8e0->f04;
                }
                j++;
            }
        }
        if (--ovl10_D_8017e8e0->f05 == 0) {
            switch (ovl10_D_8017e8e0->f04) {
            case 4:
                ovl10_D_8017e8e0->f05 = 3;
                break;
            case 3:
                ovl10_D_8017e8e0->f05 = 5;
                break;
            case 2:
                ovl10_D_8017e8e0->f05 = 8;
                break;
            default:
                ovl10_D_8017e8e0->f05 = 1;
                break;
            }
            ovl10_D_8017e8e0->f04 -= (ovl10_D_8017e8e0->f04 != 0);
        }
        p = ovl10_D_8017e8e0->elems[0];
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 16; j++) {
                v0 = (*(ovl10_D_8017e8e0->sv + j))[i];
                v1 = *(SVec_u3 *)((u8 *)&(*(ovl10_D_8017e8e0->sv + j))[i] + 136);
                v2 = (*(ovl10_D_8017e8e0->sv + j))[i + 1];
                v3 = (*(ovl10_D_8017e8e0->sv + j + 1))[i + 1];
                func_80042f9c(&v0, &v1, &v2);
                t = ovl10_D_8017e8e0->f02 - ovl10_D_8017e8e0->f10F54;
                func_80043460(p->f04, p->f10, p->f1C);
                func_80042de0(&v3);
                func_8004341c(p->f28);
                v0.vz += (t * i) >> 1;
                v1.vz += (t * i) >> 1;
                v2.vz += (t * (i + 1)) >> 1;
                v3.vz += (t * (i + 1)) >> 1;
                c = (255 - ovl10_D_8017e8e0->dist[j][i]) / 28;
                c += p->f00;
                if (c >= 251) {
                    c = 250;
                }
                p->f00 = c;
                ovl10_D_8017e754 = func_80046208(ovl10_D_8017e754, p);
                p++;
            }
        }
        if (ovl10_D_8017e8e0->f02 > ovl10_D_8017e8e0->f10F54 + 0x30) {
            ovl10_D_8017e8e0->f02 = 0;
            ovl10_D_8017e8e0->f00++;
        }
    }
}

void ovl10_8017d308(void) {
    extern void func_80042de0(SVECTOR *);
    extern void func_80042f9c(SVECTOR *, SVECTOR *, SVECTOR *);
    extern s32 func_80046208(s32, Poly52 *);
    extern s32 ovl10_D_8017e754;
    extern WaterWork *ovl10_D_8017e8e0;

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

void ovl10_8017d610(void) {
    extern void func_80042de0(SVECTOR_u5 *);
    extern void func_80042f9c(SVECTOR_u5 *, SVECTOR_u5 *, SVECTOR_u5 *);
    extern void *func_80046208(void *, void *);
    extern void *ovl10_D_8017e754;
    extern WaterGrid *ovl10_D_8017e8e0;

    SVECTOR_u5 sp10;
    SVECTOR_u5 sp18;
    SVECTOR_u5 sp20;
    SVECTOR_u5 sp28;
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

void ovl10_8017d968(void) {
    extern s32 ovl10_D_8017e8e0;

    u16 temp_v0;
    void *temp_v1;

    temp_v1 = *(void **)((s32)&ovl10_D_8017e8e0);
    temp_v0 = (*(u16 *)((s8 *)(temp_v1) + (2))) + 1;
    (*(u16 *)((s8 *)(temp_v1) + (2))) = temp_v0;
    if ((s16) temp_v0 >= 0xB5) {
        (*(u16 *)((s8 *)(temp_v1) + (2))) = 0U;
        (*(s16 *)(temp_v1)) = 0;
    }
}

void ovl10_8017d9a0(void) {
    extern void func_80042de0(SVec_u7 *);
    extern void func_80042f9c(SVec_u7 *, SVec_u7 *, SVec_u7 *);
    extern void *func_80046208(void *, Elem34_u7 *);
    extern void *ovl10_D_8017e754;
    extern Ovl10Buf_u7 *ovl10_D_8017e8e0;

    SVec_u7 v0, v1, v2, v3;
    s16 rem;
    s16 j, i, k;
    s16 y;
    Elem34_u7 *p;

    func_80043620();
    rem = 100 - ovl10_D_8017e8e0->f06;
    if (rem == 100) {
        func_80077adc(0x01000000, 0);
    }
    if (rem >= 0) {
        for (k = 0; k < 3; k++) {
            p = ovl10_D_8017e8e0->elems2[k];
            for (i = 0; i < 16; i++) {
                for (j = 0; j < 16; j += 2) {
                    v0 = (*(ovl10_D_8017e8e0->sv + j))[i];
                    v1 = *(SVec_u7 *)((u8 *)&(*(ovl10_D_8017e8e0->sv + j))[i] + 272);
                    v2 = (*(ovl10_D_8017e8e0->sv + j))[i + 1];
                    v3 = (*(ovl10_D_8017e8e0->sv + j + 2))[i + 1];

                    switch (k) {
                    case 0:
                        if (ovl10_D_8017e8e0->f06 < 5) {
                            p->f00 = ovl10_D_8017e8e0->f06 * 40;
                            y = ovl10_D_8017e8e0->f06 * ovl10_D_8017e8e0->f06 * 14 + 360;
                        } else {
                            p->f00 = 200;
                            y = 600;
                        }
                        v0.vx += 90;
                        v1.vx += 90;
                        v2.vx += 90;
                        v3.vx += 90;
                        break;
                    case 1:
                        {
                            s16 t = ovl10_D_8017e8e0->f06 - 4;
                            if (t >= 0) {
                                if (t < 5) {
                                    p->f00 = t * 40;
                                    y = t * t * 14 + 200;
                                } else {
                                    p->f00 = 200;
                                    y = 440;
                                }
                                v0.vx += 260;
                                v1.vx += 260;
                                v2.vx += 260;
                                v3.vx += 260;
                                v0.vz -= 112;
                                v1.vz -= 112;
                                v2.vz -= 112;
                                v3.vz -= 112;
                            }
                        }
                        break;
                    case 2:
                        {
                            s16 t = ovl10_D_8017e8e0->f06 - 9;
                            if (t >= 0) {
                                if (t < 3) {
                                    p->f00 = t * 40;
                                    y = t * t * 10 + 160;
                                } else {
                                    p->f00 = 200;
                                    y = 320;
                                }
                                v0.vx -= 270;
                                v1.vx -= 270;
                                v2.vx -= 270;
                                v3.vx -= 270;
                                v0.vz -= 84;
                                v1.vz -= 84;
                                v2.vz -= 84;
                                v3.vz -= 84;
                            }
                        }
                        break;
                    }

                    if (p->f00 != 0) {
                        v0.vy = y;
                        v1.vy = y;
                        v2.vy = y;
                        v3.vy = y;
                        v0.vz *= 2;
                        v1.vz *= 2;
                        v2.vz *= 2;
                        v3.vz *= 2;
                        if (ovl10_D_8017e8e0->f06 >= 21) {
                            s32 s = 0x1000 + func_800408c0((k << 16) + (j << 6)) + func_800408c0((k * 7 + j) << 8);
                            s /= 320;
                            s *= (ovl10_D_8017e8e0->f06 - 20);
                            switch ((j >> 1) & 3) {
                            case 0:
                            case 3:
                                {
                                    s32 a = ((s * (i + 1)) / 40) >> 4;
                                    s32 b = ((s * (i + 2)) / 40) >> 4;
                                    v0.vz += a;
                                    v1.vz += a;
                                    v2.vz += b;
                                    v3.vz += b;
                                }
                                break;
                            case 1:
                                {
                                    s32 a = (s * (i + 1)) / 40;
                                    s32 b = (s * (i + 2)) / 40;
                                    v0.vz += a >> 4;
                                    v1.vz += a >> 3;
                                    v2.vz += b >> 4;
                                    v3.vz += b >> 3;
                                }
                                break;
                            case 2:
                                {
                                    s32 a = (s * (i + 1)) / 40;
                                    s32 b = (s * (i + 2)) / 40;
                                    v0.vz += a >> 3;
                                    v1.vz += a >> 4;
                                    v2.vz += b >> 3;
                                    v3.vz += b >> 4;
                                }
                                break;
                            }
                            if (i == 15) {
                                v2.vz += s >> 4;
                                v3.vz += s >> 4;
                            }
                        }
                        func_80042f9c(&v0, &v1, &v2);
                        func_80043460(p->f04, p->f10, p->f1C);
                        func_80042de0(&v3);
                        if (rem < 41) {
                            p->f00 = rem * 6;
                            if (rem < 20) {
                                ovl10_D_8017e8e0->f10F56 = 1;
                                p->f16 = 0xB5;
                                p->f00 = rem * 3;
                            }
                        }
                        func_8004341c(p->f28);
                        ovl10_D_8017e754 = func_80046208(ovl10_D_8017e754, p);
                    }
                    p++;
                }
            }
        }
        ovl10_D_8017e8e0->f06++;
    }
}

void ovl10_8017e150(void) {
    extern S_800c76b0_u8 D_800c76b0;
    extern s32 ovl10_D_8017e8e4[];

    s32 temp_a0;

    if (!(D_800c76b0.unk19A3C & 0x100) && (D_800c76b0.unk19A5C & 0x10000000) && (D_800c76b0.unk19D3C[4] == 3)) {
        ovl10_D_8017e734 = 1;
    }
    func_800479c8(D_800c52dc + 0x3B800, ovl10_D_8017e8e4, 0x14CF, 0);
    temp_a0 = ovl10_D_8017e8e4[6] + 0x200;
    func_8003994c(temp_a0, temp_a0, 0x100);
    ovl10_8017e20c(0xC68);
}
