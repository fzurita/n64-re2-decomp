typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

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
} S_800c76b0;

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

extern void func_80040e58(void *, void *);
extern void func_800411b8(void *, void *);
extern void func_8004226c(void *, void *, void *);
extern void func_800424ec(s32, void *, void *);
extern void func_8004a5bc(void *, void *);
extern void func_80083200(void *, void *);
extern s32 func_80083d2c(void *, s32);
extern void func_8008548c(void *, void *, s32);
extern void func_800878fc(void *, void *, s32);

extern S_800c76b0 D_800c76b0;
extern S_800df6b0 D_800df6b0;
extern Obj50364 D_800e18f8[];
extern s32 D_800e905c;
extern s32 D_8010bc28;
extern s32 D_8010bc2c;
extern s32 D_80115280;
extern s32 D_80124830;

void func_80050364(void) {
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
