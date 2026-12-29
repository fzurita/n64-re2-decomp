/* Merged Pure-C TU: ovl01/game/ovl01_mod_149 (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s32 f_0x0;
    u8 f_0x4;
    u8 pad_5[3];
    u8 f_0x8;
    u8 pad_9[0x1F];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f_0x28;
    s32 f_0x2C;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } f_0x30;
    u8 pad_34[0xEE];
    u16 f_0x122;
    u8 pad_124[6];
    u16 f_0x12A;
    u8 pad_12C[0x76];
    u8 f_0x1A2;
    u8 pad_1A3[5];
    s16 f_0x1A8;
    u8 pad_1AA[0xA];
    u16 f_0x1B4;
    u16 f_0x1B6;
    u8 pad_1B8[0x28];
    u8 f_0x1E0;
    u8 pad_1E1[0x187];
} Obj4F;
typedef struct {
    u8 pad_0[0x1828C];
    Obj4F **f_0x1828C;
    u8 pad_18290[0x19A5C - 0x18290];
    s32 f_0x19A5C;
    s32 f_0x19A60;
    u8 pad_19A64[0x1C];
    u8 f_0x19A80[5];
    u8 f_0x19A85;
    u8 pad_19A86[0x19C22 - 0x19A86];
    u8 f_0x19C22;
    u8 pad_19C23[0x19C70 - 0x19C23];
    u16 f_0x19C70;
    u8 pad_19C72[0x19D00 - 0x19C72];
    Obj4F *f_0x19D00;
    u8 pad_19D04[0x38];
    Obj4F *f_0x19D3C[32];
    u8 pad_19DBC[0x1A248 - 0x19DBC];
    Obj4F f_0x1A248[32];
    u8 pad_20F48[0x20F48 - (0x1A248 + 32 * 0x368)];
    Obj4F *f_0x20F48;
} S_800c76b0;
typedef struct {
    u8 pad_0[2];
    u8 count;
} S_1827C;
typedef struct {
    u8 pad_0[0x1827C];
    S_1827C *f_1827C;
    u8 pad_18280[0x215F8 - 0x18280];
    s16 f_215F8;
    s16 f_215FA;
    s16 f_215FC;
} S_800c76b0_u2;
typedef struct {
    u8 pad_0[0x290];
    s32 f_290;
} S_800df6b0;
typedef struct {
    s16 f_0;
    s16 f_2;
} S_364;
typedef struct {
    u8 pad_0[0xE];
    s16 f_E;
} S_C4_8_8;
typedef struct {
    u8 pad_0[8];
    S_C4_8_8 *f_8;
} S_C4_8;
typedef struct {
    u8 pad_0[8];
    S_C4_8 *f_8;
} S_C4;
typedef struct {
    s32 f_0;          /* 0x1E8 */
    u8 pad_4[0xD0 - 4];
    s32 f_D0;         /* 0x2B8 */
    u8 pad_D4[0x138 - 0xD4];
    u16 f_138;        /* 0x320 */
} Sub1E8;
typedef struct {
    s32 flags;        /* 0x000 */
    u8 pad_4[4];
    u8 f_8;           /* 0x008 */
    u8 pad_9[7];
    s32 f_10;         /* 0x010 */
    u8 f_14[0x16];    /* 0x014 */
    u16 f_2A;         /* 0x02A */
    u16 pad_2C;
    u16 f_2E;         /* 0x02E */
    u16 pad_30;
    u16 f_32;         /* 0x032 */
    u16 f_34;         /* 0x034 */
    u16 f_36;         /* 0x036 */
    u16 f_38;         /* 0x038 */
    u16 f_3A;         /* 0x03A */
    u16 f_3C;         /* 0x03C */
    u16 f_3E;         /* 0x03E */
    u8 pad_40[4];
    u8 f_44[0x14];    /* 0x044 */
    s32 f_58;         /* 0x058 */
    s32 f_5C;         /* 0x05C */
    u8 pad_60[4];
    u8 f_64[0xC];     /* 0x064 */
    s32 f_70;         /* 0x070 */
    u8 pad_74[4];
    u8 f_78[0x40];    /* 0x078 */
    u16 **f_B8;       /* 0x0B8 */
    u8 pad_BC[4];
    u8 *f_C0;         /* 0x0C0 */
    S_C4 *f_C4;       /* 0x0C4 */
    u8 pad_C8[0x122 - 0xC8];
    u16 f_122;        /* 0x122 */
    u16 pad_124;
    u16 f_126;        /* 0x126 */
    u16 pad_128;
    u16 f_12A;        /* 0x12A */
    u8 pad_12C[0x1E8 - 0x12C];
    Sub1E8 f_1E8;     /* 0x1E8 */
    u8 pad_324[0x360 - 0x324];
    s32 f_360;        /* 0x360 */
    S_364 *f_364;     /* 0x364 */
} Obj50364;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
typedef struct {
    u8 pad0[0x4];
    u8 f04;
    u8 f05;
    u8 pad06[0xE];
    u8 f14[0x14];
    union {
        s32 w;
        struct { s16 hi; s16 lo; } h;
    } f28;
    s32 f2C;
    union {
        s32 w;
        struct { s16 hi; s16 lo; } h;
    } f30;
    s16 f34;
    s16 f36;
    s16 f38;
    u8 pad3A[0x2A];
    u8 f64[0xBC];
    u8 f120[0x82];
    s8 f1A2;
    u8 pad1A3[0x5];
    s16 f1A8;
} Actor50964;
typedef struct {
    u8 pad[0x19AAA];
    s16 f19AAA;
    u8 pad2[6];
    s16 f19AB2;
} S_800c76b0_u4;
typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad1[6];
    s16 f32;
    u8 pad2[0x30];
    u16 f64;
    u8 pad3[2];
    u16 f68;
} Arg50e1c;
typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad1[0x32];
    u16 f66;
    u8 pad2[0xB8];
    s32 f120;
    s32 f124;
    s32 f128;
    u16 f12C;
    u16 f12E;
    u16 f130;
    u16 f132;
    s16 f134;
    u16 f136;
    u16 f138;
    u16 f13A;
    s16 f13C;
    s16 f13E;
} S50eb8;
typedef struct {
    u8 pad0[0xC];
    s8 fC;
    s8 fD;
    s8 fE;
    u8 padF[0x21];
} S_vtx;
typedef struct {
    S_vtx *vtx;
    u8 pad4[0xA];
    s16 count;
} S_mesh;
typedef struct {
    s32 count;
    u8 pad4[4];
    S_mesh *meshes;
} S_mdl;
typedef struct {
    u32 f0;
    u8 pad4[0x5C];
    s32 f60;
    u8 pad64[0x64];
    S_mdl *fC8;
    u8 padCC[0x64];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    u16 f138;
    u8 pad13A[2];
    s16 f13C;
} S_sub1E8;
typedef struct {
    u8 pad0[0x66];
    u16 f66;
    u8 pad68[0x58];
    s32 fC0;
    u8 padC4[0x124];
    S_sub1E8 f1E8;
} S_arg0;

extern s32 D_800e1130;
extern S_800df6b0 D_800df6b0;
extern Obj50364 D_800e18f8[];
extern s32 D_800e905c;
extern s32 D_8010bc28;
extern s32 D_8010bc2c;
extern s32 D_80115280;
extern s32 D_80124830;
extern s16 D_8010bf80;
extern s16 D_8010bf84;
extern s16 D_80139bc0;
extern s16 D_80139bc2;
extern s16 D_80139bc4;
extern s16 D_80139bc6;
extern s16 D_80139bc8;
extern s16 D_80139bca;
extern s16 D_80139bcc;
extern Vec3s D_80139bd0;
extern u8 D_80139bd8;
extern u16 D_8010bf88;
extern u16 D_8010bf8c;
extern s32 D_800f9e30;
extern s32 D_8010bc30;
extern s32 D_8010bf90;

extern s32 func_8004dd50(void *, Obj4F *, s32);
extern s32 func_8004e100(Obj4F *, Obj4F *);
extern s32 func_8004e2cc(void *, Obj4F *);
extern void func_8004ed84(void *, Obj4F *);
extern void func_8004f9bc(void *);
extern void func_8004fc44(void);
extern s32 func_80066c40(Obj4F *, s32, s32);
extern void func_80040e58(void *, void *);
extern void func_800411b8(void *, void *);
extern void func_8004226c(void *, void *, void *);
extern void func_800424ec(s32, void *, void *);
extern void func_8004a5bc(void *, void *);
extern void func_80083200(void *, void *);
extern s32 func_80083d2c(void *, s32);
extern void func_8008548c(void *, void *, s32);
extern void func_800878fc(void *, void *, s32);
extern s32 func_80069f1c(void *, s32, s32, s32);
extern void func_800838c0(s32 *, void *, void *, Vec3s *);
void func_80050964(Actor50964 *arg0);
void func_80050e1c(Arg50e1c *arg0);
void func_80050eb8(S50eb8 *arg0);

void func_8004fea4(void) {

}

void func_8004feac(void) {
    extern S_800c76b0 D_800c76b0;

    S_800c76b0 *g = &D_800c76b0;
    s32 hit_cnt;
    Obj4F *hit_obj;
    Obj4F *p;
    Obj4F **ep;

    if (g->f_0x19A60 & 0x08000000) {
        return;
    }
    hit_cnt = 0;
    hit_obj = NULL;
    g->f_0x19A5C &= ~0x2000;
    func_8004fc44();
    func_8004f9bc(&D_800e1130);

    for (p = g->f_0x1A248; p != g->f_0x20F48; p++) {
        if (p->f_0x0 & 1) {
            if (p->f_0x8 == 2) {
                func_80050964(p);
            }
            func_80050eb8(p);
            p->f_0x1A2 = p->f_0x2C / -1800;
            if (g->f_0x19A85 != 1 && g->f_0x19A85 != 0xA && g->f_0x19A85 != 2) {
                p->f_0x1E0 = 0;
            }
            for (ep = g->f_0x19D3C; ep != g->f_0x1828C; ep++) {
                if ((*ep)->f_0x0 & 1) {
                    func_8004dd50(*ep, p, 0);
                }
            }
            if (p->f_0x0 & 0x200) {
                func_8004dd50(g->f_0x19A80, p, 1);
            } else if (p != g->f_0x19D00) {
                if (func_8004dd50(&D_800e1130, p, 2) != 0) {
                    hit_cnt++;
                    if (g->f_0x19C22 == p->f_0x1A2) {
                        if (func_8004e2cc(&D_800e1130, p) != 0) {
                            hit_obj = p;
                        }
                    }
                }
            } else {
                func_8004ed84(g->f_0x19A80, p);
            }
            if (p->f_0x8 == 2 && p->f_0x4 == 0 && (func_80066c40(p, 0x4000, 0x100) & 4)) {
                func_80050e1c(p);
                p->f_0x4 = 1;
            }
        }
        p->f_0x1A8 = 0;
    }

    if (hit_cnt == 1 && hit_obj != NULL) {
        p = hit_obj;
        if (!(p->f_0x0 & 2)) {
            if (p->f_0x0 & 0x80) {
                s16 sx = p->f_0x28.h.lo;
                s16 sz = p->f_0x30.h.lo;
                p->f_0x1E0++;
                if (p->f_0x1E0 >= 6) {
                    Obj4F *q;
                    func_8004dd50(g->f_0x19A80, p, 1);
                    if (func_80066c40(p, 0x4000, 0) & 1) {
                        p->f_0x1E0 = 0;
                        goto restore;
                    }
                    hit_cnt = 0;
                    for (ep = g->f_0x19D3C; ep != g->f_0x1828C; ep++) {
                        if ((*ep)->f_0x0 & 1) {
                            hit_cnt += func_8004dd50(*ep, p, 1);
                        }
                    }
                    for (q = g->f_0x1A248; q != g->f_0x20F48; q++) {
                        if (p != q && (q->f_0x0 & 1)) {
                            hit_cnt += func_8004e100(q, p);
                        }
                    }
                    if (hit_cnt != 0) {
                        p->f_0x1E0 = 0;
                        goto restore;
                    }
                    D_800c76b0.f_0x19A5C |= 0x2000;
                    if (p->f_0x1E0 == 6) {
                        goto restore;
                    }
                    p->f_0x1E0 = 7;
                } else {
                restore:
                    p->f_0x28.w = sx;
                    p->f_0x30.w = sz;
                    func_80050eb8(p);
                    func_80066c40(p, 0x4000, 0);
                }
            }
        }
    }

    for (p = g->f_0x1A248; p != g->f_0x20F48; p++) {
        if (p->f_0x0 & 1) {
            func_8004dd50(g->f_0x19A80, p, 0);
        }
        p->f_0x1B4 = p->f_0x122;
        p->f_0x1B6 = p->f_0x12A;
    }

    if (g->f_0x19D00 == NULL) {
        g->f_0x19C70 &= ~0x600;
    }
}

void func_80050364(void) {
    extern S_800c76b0_u2 D_800c76b0;

    s32 sp10[8];
    u32 count;
    s32 stage_room;
    u32 i;
    count = D_800c76b0.f_1827C->count;
    stage_room = ((D_800c76b0.f_215F8 + 1) << 12) | (D_800c76b0.f_215FA << 4) | D_800c76b0.f_215FC;
    if (stage_room == 0x5076) {
        D_8010bc28 = ((u32)D_8010bc28 < 5U) ? (D_8010bc28 + 1) : 0;
    }

    i = 0;
    while (1) {
        Obj50364 *obj;
        Sub1E8 *sub;
        if (i >= count) {
            break;
        }
        obj = &D_800e18f8[i];
        i++;
        if (!(obj->flags & 1)) {
            continue;
        }
        if (obj->flags & 0x80000) {
            continue;
        }
        if (stage_room == 0x615C && D_80115280 != 0 && i == 7) {
            u16 *p0 = *obj->f_B8;
            u16 *p1;
            u16 *p2;
            s32 k;
            u32 t, inv;

            p0 += 8;
            p1 = p0 + 8;
            p2 = p0 + 0xF8;

            if (D_80115280 == 1) {
                for (k = 7; k != -1; k--) {
                    *p2++ = *p0++;
                }
                p0 -= 8;
                p2 -= 8;
            }
            t = D_80115280 << 5;
            D_80115280++;
            if (t >= 0x1001U) {
                t = 0x1000;
            }
            inv = 0x1000 - t;
            k = 0;
            while (1) {
                u16 c0, c1;
                u8 r, gr, b;
                if (k >= 8) {
                    break;
                }
                k++;
                c0 = *p2++;
                c1 = *p1++;
                r = (u32)(((c0 >> 11) * inv) + ((c1 >> 11) * t)) >> 12;
                gr = (u32)((((c0 >> 6) & 0x1F) * inv) + (((c1 >> 6) & 0x1F) * t)) >> 12;
                b = (u32)((((c0 >> 1) & 0x1F) * inv) + (((c1 >> 1) & 0x1F) * t)) >> 12;
                *p0++ = (r << 11) | (gr << 6) | (b << 1) | 1;
            }
        }

        func_80040e58(obj->f_64, obj->f_14);
        func_800424ec(obj->f_70, obj->f_14, obj->f_44);
        if (obj->f_8 == 2) {
            obj->f_5C -= 0x384;
        }
        func_80083200(obj->f_78, &obj->f_58);
        func_8004226c(&D_800e905c, obj->f_44, sp10);
        if (i == 2) {
            D_8010bc2c++;
        }
        if (obj->f_8 == 1) {
            D_80124830 |= 2;
            if (obj->f_C4 != 0) {
                S_364 *s364 = obj->f_364;
                s32 f2 = s364->f_2;
                s32 delta = s364->f_0;
                s32 draw;
                if ((f2 & 4) && i >= 2U) {
                    obj->flags |= 0x80000;
                    continue;
                }
                if (f2 & 2) {
                    delta = -delta;
                }
                if (obj->f_360 != 0) {
                    s16 *p;
                    s32 n;
                    f2 &= 1;
                    p = (s16 *)(obj->f_C0 + 8 + (f2 * 2));
                    n = obj->f_C4->f_8->f_8->f_E;
                    while (1) {
                        s32 v0, v1, v2;
                        if (n == 0) {
                            break;
                        }
                        v0 = p[0];
                        v1 = p[8];
                        v2 = p[16];
                        v0 += delta;
                        v1 += delta;
                        v2 += delta;
                        if (v0 > 0x7FFF || v1 > 0x7FFF || v2 > 0x7FFF) {
                            v0 -= 0x4000;
                            v1 -= 0x4000;
                            v2 -= 0x4000;
                        } else if (v0 < -0x7FFF || v1 < -0x7FFF || v2 < -0x7FFF) {
                            v0 += 0x4000;
                            v1 += 0x4000;
                            v2 += 0x4000;
                        }
                        p[0] = v0;
                        p[8] = v1;
                        p[16] = v2;
                        p += 24;
                        n -= 3;
                    }
                }
                draw = 0;
                if ((u32)(stage_room - 0x40A0) >= 3U) {
                    if ((stage_room & 0xFFF0) == 0x4080 || stage_room == 0x4052 || stage_room == 0x4000 ||
                        stage_room == 0x400A || stage_room == 0x4091 || stage_room == 0x40AC ||
                        func_80083d2c(&obj->f_58, D_800df6b0.f_290) != 0 || (obj->flags & 0x10)) {
                        draw = 1;
                    }
                }
                if (draw != 0) {
                    sub = &obj->f_1E8;
                    func_800411b8(obj->f_44, &obj->f_1E8.f_D0);
                    obj->f_1E8.f_0 |= 8;
                    func_8008548c(sub, obj->f_78, 0);
                    obj->f_1E8.f_0 &= ~8;
                }
            }
            D_80124830 &= ~2;
        } else {
            if (obj->f_C4 != 0 &&
                (func_80083d2c(&obj->f_58, D_800df6b0.f_290) != 0 || (obj->flags & 0x10))) {
                sub = &obj->f_1E8;
                if (stage_room == 0x5076 && i >= 4U && i < 7U) {
                    u32 arg2 = 3;
                    D_80124830 |= 8;
                    if (!(D_8010bc28 & 1)) {
                        arg2 = (u32)D_8010bc28 >> 1;
                    }
                    func_800878fc(obj->f_78, sub, arg2);
                }
                if (obj->f_10 & 0x10) {
                    D_80124830 |= 4;
                }
                if (sub->f_0 & 8) {
                    func_8004a5bc(obj->f_78, sub);
                    sub->f_138++;
                    if (sub->f_138 == 0x1E) {
                        obj->flags = 0;
                    }
                }
                func_800411b8(obj->f_44, &sub->f_D0);
                func_8008548c(sub, obj->f_78, 0);
                D_80124830 &= ~0xC;
            }
        }
        obj->f_34 = obj->f_2A;
        obj->f_36 = obj->f_2E;
        obj->f_38 = obj->f_32;
        obj->f_3A = obj->f_122;
        obj->f_3C = obj->f_126;
        obj->f_3E = obj->f_12A;
    }
}

void func_80050964(Actor50964 *arg0) {
    Vec3i pos;

    switch (arg0->f04) {
    case 0:
        return;
    case 1:
        D_80139bca = 0;
        D_80139bc2 = 0xD;
        D_80139bc0 = 0xD;
        D_80139bc4 = 0;
        D_80139bc6 = 8;
        D_80139bd0.x = 0;
        D_80139bd0.y = 0;
        D_80139bd0.z = 0;
        D_80139bc8 = 0;
        D_80139bd8 = 0;
        arg0->f04 = 2;
        arg0->f05 = 0;

    case 2:
        arg0->f28.w += D_80139bc0 * D_8010bf80;
        arg0->f30.w += D_80139bc0 * D_8010bf84;
        if (D_80139bca < 0x400) {
            D_80139bca += D_80139bc4;
            if (D_80139bca > 0x400) {
                D_80139bc4 -= D_80139bca - 0x400;
            }
            D_80139bd0.x = D_80139bc4 * -D_8010bf84;
            D_80139bd0.z = (u16)D_80139bc4 * (u16)D_8010bf80;
        } else {
            D_80139bd0.z = 0;
            D_80139bd0.x = 0;
        }
        D_80139bc4 += D_80139bc6;
        D_80139bc0 += D_80139bc2;
        if (++arg0->f05 >= 0xD) {
            D_80139bc2 = 0;
            arg0->f2C += D_80139bc8;
            D_80139bc8 += 0xA0;
            if (arg0->f05 == 0xD) {
                s32 floor_y = func_80069f1c(arg0->f120, 0x1C2, 0x4000, 0);
                D_80139bcc = floor_y;
                arg0->f34 = arg0->f28.h.lo;
                arg0->f38 = arg0->f30.h.lo;
                arg0->f1A2 = (s16)floor_y / -1800;
            }
            if (D_80139bd8 == 0) {
                if (arg0->f1A8 != 0) {
                    if (arg0->f1A8 < arg0->f2C) {
                        D_80139bd8 = 1;
                        pos.y = arg0->f2C;
                        pos.x = arg0->f28.w + 900;
                        pos.z = arg0->f30.w + 900;
                        pos.z = arg0->f30.w + 225;
                        pos.z = arg0->f30.w - 225;
                        pos.z = arg0->f30.w - 900;
                        pos.x = arg0->f28.w + 225;
                        pos.z = arg0->f30.w + 900;
                        pos.z = arg0->f30.w - 900;
                        pos.x = arg0->f28.w - 225;
                        pos.z = arg0->f30.w + 900;
                        pos.z = arg0->f30.w - 900;
                        pos.x = arg0->f28.w - 900;
                        pos.z = arg0->f30.w + 900;
                        pos.z = arg0->f30.w + 225;
                        pos.z = arg0->f30.w - 225;
                        pos.z = arg0->f30.w - 900;
                    }
                }
            }
            if (D_80139bcc < arg0->f2C) {
                arg0->f2C = D_80139bcc;
                arg0->f04 = 3;
            }
        } else {
            arg0->f2C += (s16)(D_80139bc0 / 3);
        }
        break;

    case 3:
        arg0->f2C -= 0x1E;
        arg0->f28.w += D_8010bf80 * 0x14;
        arg0->f30.w += D_8010bf84 * 0x14;
        D_80139bd0.x = -(D_8010bf84 * 0x1E);
        D_80139bd0.z = D_8010bf80 * 0x1E;
        arg0->f04++;
        break;

    case 4:
        arg0->f2C += 0x1E;
        arg0->f28.w += D_8010bf80 * 0x14;
        arg0->f30.w += D_8010bf84 * 0x14;
        D_80139bd0.x = D_8010bf84 * 0x1E;
        D_80139bd0.z = -(D_8010bf80 * 0x1E);
        arg0->f04 = 0;
        break;
    }
    func_800838c0(&arg0->f28.w, arg0->f64, arg0->f14, &D_80139bd0);
}

void func_80050e1c(Arg50e1c *arg0) {
    extern S_800c76b0_u4 D_800c76b0;

    s16 dx = arg0->f2A - D_800c76b0.f19AAA;
    s16 dy = arg0->f32 - D_800c76b0.f19AB2;
    s32 abs_dx = dx;

    if (abs_dx < 0) {
        abs_dx = -abs_dx;
    }
    if (abs_dx < 900) {
        D_8010bf80 = 0;
        D_8010bf84 = (dy >> 15) | 1;
    } else {
        D_8010bf84 = 0;
        D_8010bf80 = (dx >> 15) | 1;
    }
    D_8010bf88 = arg0->f64;
    D_8010bf8c = arg0->f68;
}

void func_80050eb8(S50eb8 *arg0) {
    if (arg0->f66 & 0x400) {
        arg0->f13C = arg0->f132;
        arg0->f13E = arg0->f130;
        arg0->f12C = arg0->f138;
        arg0->f12E = arg0->f136;
    } else {
        arg0->f13C = arg0->f130;
        arg0->f13E = arg0->f132;
        arg0->f12C = arg0->f136;
        arg0->f12E = arg0->f138;
    }
    arg0->f120 = arg0->f28 + arg0->f13C;
    arg0->f124 = arg0->f2C + arg0->f134;
    arg0->f128 = arg0->f30 + arg0->f13E;
}

void func_80050f38(S_arg0 *arg0) {
    S_sub1E8 *sub;
    S_mdl *mdl;
    S_mesh *mesh;
    S_vtx *vtx;
    s32 i;
    s32 j;
    s32 r;
    s32 val;
    u16 tmp;

    *(u32 *)((u8 *)arg0 + 0x1E8) |= 0x4A;
    tmp = arg0->f66;
    sub = &arg0->f1E8;
    sub->f134 = 0;
    sub->f136 = 0;
    sub->f13C = 0;
    sub->f60 = 0x404040;
    do { do { sub->f130 = tmp + 0x800; } while (0); } while (0);
    sub->f138 = 0x8000;
    sub->f132 = -10;
    mdl = sub->fC8;
    mesh = mdl->meshes;
    if (arg0->fC0 == 0 || mesh == NULL) {
        if (mesh != NULL) {
            mdl->meshes = NULL;
        }
    } else {
        i = mdl->count;
        for (;;) {
            i--;
            if (i == -1) {
                return;
            }
            vtx = mesh->vtx;
            j = mesh->count;
            for (;;) {
                if (j == 0) {
                    goto next_mesh;
                }
                r = D_800f9e30 * 0x41C64E6D + 0x3039;
                D_800f9e30 = r;
                val = vtx->fC + ((r >> 16) & 0xF) - 8;
                if (val >= 0x80) val = 0x80;
                else if (val < -0x80) val = -0x80;
                vtx->fC = val;

                r = D_800f9e30 * 0x41C64E6D + 0x3039;
                D_800f9e30 = r;
                val = vtx->fD + ((r >> 16) & 0xF) - 8;
                if (val >= 0x80) val = 0x80;
                else if (val < -0x80) val = -0x80;
                vtx->fD = val;

                r = D_800f9e30 * 0x41C64E6D + 0x3039;
                D_800f9e30 = r;
                val = vtx->fE + ((r >> 16) & 0xF) - 8;
                if (val >= 0x80) val = 0x80;
                else if (val < -0x80) val = -0x80;
                vtx->fE = val;

                vtx++;
                j -= 3;
            }
            return;
        next_mesh:
            mesh++;
        }
    }
}

void func_800510c4(void) {
    D_8010bc30 = 0;
}

void func_800510d0(s32 arg0) {
    if (D_8010bc30 < 5) {
        (&D_8010bf90)[D_8010bc30] = arg0;
        D_8010bc30 += 1;
    }
}

void func_80051104(void) {
    s32 var_v1;

    for (var_v1 = 0; var_v1 < D_8010bc30; var_v1++) {
    }
}

void func_80051130(void) {

}
