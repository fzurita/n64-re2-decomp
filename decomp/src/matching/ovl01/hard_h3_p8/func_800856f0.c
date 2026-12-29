typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u8 pad0[0x18200];
    Gfx *gdl;
} GlobalC76B0;

typedef struct {
    u8 pad0[0x200];
    Gfx *gdl;
} GlobalDF6B0;

typedef struct {
    u16 f0;
    u16 w;
    u16 h;
    u16 f6;
    u16 fmt;
    u16 fA;
    u32 fC;
} Tex856f0;

typedef struct {
    u8 r, g, b, a;
    u8 er, eg, eb, ea;
} MatColor;

typedef struct {
    u32 seg_addr;
    u32 dl_addr;
    MatColor *col;
} SubElem;

typedef struct {
    u8 pad0[8];
    u8 lights[3][0x10];
    s32 num_lights;
} LightGroup;

typedef struct {
    u8 pad0[0x64];
    u32 prim_col;
    u8 mtx[0x40];
} Obj856f0;

typedef struct RenderNode {
    SubElem *sub;
    struct RenderNode *next;
    LightGroup *lights;
    Obj856f0 *obj;
    u32 seg6;
    u32 flags;
    s32 f18;
} RenderNode;

typedef struct {
    u32 f0;
    Tex856f0 *tex0;
    RenderNode *head;
    Tex856f0 *tex1;
} Bucket10;

typedef struct {
    u8 pad0[0x14];
    u32 mask[4];
    Bucket10 buckets[128];
} RenderMgr;

typedef struct {
    u8 pad0[0xB0];
    u8 mtx_proj[0x130];
    s32 f1E0;
    u8 pad1E4[0x44];
    s32 f228;
} Glob131550;

extern GlobalC76B0 D_800c76b0;
extern GlobalDF6B0 D_800df6b0;
extern u8 D_8012483b;
extern u32 D_80124840[4];
extern RenderMgr D_80124858;
extern Glob131550 D_80131550;
extern u8 D_80131738[];

#define EMIT(a, b) { Gfx *_g = g->gdl++; _g->w0 = (a); _g->w1 = (b); }
#define EMIT_DF(a, b) { Gfx *_g = D_800df6b0.gdl++; _g->w0 = (a); _g->w1 = (b); }
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

void func_800856f0(void) {
    GlobalC76B0 *g = &D_800c76b0;
    RenderMgr *mgr = &D_80124858;
    Glob131550 *g13 = &D_80131550;
    s32 count;
    LightGroup *cur_lights = NULL;
    s32 cur_flip = 0;
    s32 lit_state;
    s32 prim_mode = 0;
    RenderNode *node;
    s32 pass;

    node = mgr->buckets[0].head;
    EMIT(0xDB020000, 0x18);
    EMIT(0xDC08060A, (u32)&D_80124840[2]);
    EMIT(0xDC08090A, (u32)&D_80124840[0]);
    EMIT(0xDB040004, 6);
    EMIT(0xDB04000C, 6);
    EMIT(0xDB040014, 0xFFFA);
    EMIT(0xDB04001C, 0xFFFA);

    if (node != NULL) {
        EMIT(0xE7000000, 0);
        EMIT(0xD9D0F9FA, 0);
        EMIT(0xD7000000, 0);
        EMIT(0xFC327E64, 0x55FEFB7D);
        EMIT(0xD9D0F9FA, 0);
        if (g13->f1E0 != 0) {
            EMIT(0xD9FFFFFF, 0x00220405);
            EMIT(0xE200001C, 0x00552230);
        } else {
            EMIT(0xD9FFFFFF, 0x00220404);
            EMIT(0xE200001C, 0x0F0A4000);
        }
        EMIT(0xE3000A01, 0);

        while (1) {
            MatColor *col;
            if (node == NULL) {
                break;
            }
            col = node->sub->col;
            EMIT(0xE7000000, 0);
            if (node->lights != NULL && cur_lights != node->lights) {
                LightGroup *lg = node->lights;
                s32 n = lg->num_lights;
                s32 i = 1;
                u8 *lp = lg->lights[0];
                s32 off = 6;
                while (1) {
                    if (i > n) {
                        break;
                    }
                    EMIT(0xDC08000A | ((off & 0xFF) << 8), (u32)lp);
                    lp += 0x10;
                    off += 3;
                    i++;
                }
                EMIT(0xDC08000A | ((((n + 1) * 3 + 3) & 0xFF) << 8), (u32)lg);
                cur_lights = node->lights;
                EMIT(0xDB020000, n * 0x18);
            }
            EMIT(0xFA000000, (col->r << 24) | (col->g << 16) | (col->b << 8) | col->a);
            EMIT(0xFB000000, (col->er << 24) | (col->eg << 16) | (col->eb << 8) | col->ea);
            EMIT(0xDA380000, (u32)node->obj->mtx);
            if (node->seg6 != 0) {
                EMIT(0xDB060008, node->seg6);
            } else {
                EMIT(0xDB060008, node->sub->seg_addr);
            }
            EMIT(0xDE000000, node->sub->dl_addr);
            EMIT(0xD8380002, 0x40);
            node = node->next;
        }
    }

    EMIT(0xE7000000, 0);
    EMIT(0xD7000002, 0x80008000);
    EMIT(0xE3000C00, 0x00080000);
    EMIT(0xE2001E01, 0);
    EMIT(0xE3001201, 0x2000);
    EMIT(0xE3000D01, 0);
    EMIT(0xE3001402, 0xC00);
    EMIT(0xE3000F00, 0);
    EMIT(0xFC127E24, 0xFFFFF3F9);
    EMIT(0xE3000A01, 0);

    pass = 0;
    while (1) {
        if (pass >= 2) {
            break;
        }

        EMIT(0xD9D0F9FA, 0);
        if (pass == 0) {
            if (g13->f228 != 0) {
                EMIT(0xFC6278C4, 0xFFF3FFFF);
            } else {
                EMIT(0xFC127E24, 0xFFFFF3F9);
            }
            if (g13->f1E0 != 0) {
                EMIT(0xD9FFFFFF, 0x00220405);
                EMIT(0xE200001C, 0x00552230);
            } else {
                EMIT(0xD9FFFFFF, 0x00220404);
                EMIT(0xE200001C, 0x0F0A4000);
            }
        } else {
            if (g13->f228 != 0) {
                EMIT(0xFC6278C4, 0xFFF3FFFF);
            } else {
                EMIT(0xFC127E24, 0xFFFFF3F9);
            }
            if (g13->f1E0 != 0) {
                EMIT(0xD9FFFFFF, 0x00220405);
            } else {
                EMIT(0xD9FFFFFF, 0x00220404);
            }
        }

        lit_state = 1;
        {
            u32 *mask_ptr;
            u32 cur_mask;
            u32 bit;
            Bucket10 *bkt;
            count = 0x7E;
            cur_mask = mgr->mask[0];
            mask_ptr = &mgr->mask[1];
            bit = 2;
            bkt = &mgr->buckets[1];

        while (1) {
            if (--count == -1) {
                break;
            }
            if (bit == 0) {
                bit = 1;
                cur_mask = *mask_ptr++;
            }
            if (cur_mask & bit) {
                RenderNode *rn = bkt->head;
                if (rn != NULL) {
                    s32 clamp;
                    u32 cmd_db02 = 0xDB020000;
                    Tex856f0 *tex;
                    s32 tex_cnt;
                    if (rn->flags & 2) {
                        clamp = 0;
                        if (((u32)g13 << 1) & 1U) { g13->f228 = 1; }
                    } else {
                        clamp = 2;
                    }
                    if (pass == 1) {
                        EMIT(0xE200001C, 0x00404A70);
                    }
                    if (rn->flags & 8) {
                        EMIT(0xE3001201, 0);
                    } else {
                        EMIT(0xE3001201, 0x2000);
                    }
                    tex = bkt->tex0;
                    tex_cnt = 0;
                    if ((pass == 0 && tex->fmt < 5) || (pass == 1 && tex->fmt >= 5)) {
                        s32 t = 0;
                        while (1) {
                            s32 tmem;
                            if (t >= 2) {
                                break;
                            }
                            tmem = t << 7;
                            tex = (t != 0) ? bkt->tex1 : bkt->tex0;
                            if (tex != NULL) {
                                s32 mask_s;
                                s32 mask_t;
                                s32 tmp;
                                tex_cnt++;
                                tmp = tex->w;
                                mask_s = 0;
                                while ((tmp >>= 1) != 0) {
                                    mask_s++;
                                }
                                tmp = tex->h;
                                mask_t = 0;
                                while ((tmp >>= 1) != 0) {
                                    mask_t++;
                                }
                                EMIT(0xE7000000, 0);
                                if (tex->fmt == 1 || tex->fmt == 7) {
                                    EMIT(0xE3001001, 0x8000);
                                    EMIT(0xFD100000, (u32)((u8 *)tex + 0x10));
                                    EMIT(0xE8000000, 0);
                                    EMIT(0xF5000100 | ((t & 0xF) << 4), 0x07000000);
                                    EMIT(0xE6000000, 0);
                                    EMIT(0xF0000000, 0x0703C000);
                                    EMIT(0xE7000000, 0);
                                    EMIT(0xFD500000, (u32)((u8 *)tex + 0x30));
                                    EMIT(0xF5500000 | (tmem & 0x1FF),
                                         0x07000000 | ((clamp & 3) << 18) | ((mask_t & 0xF) << 14) |
                                         (((8 - mask_t) & 0xF) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & 0xF) << 4) | ((8 - mask_s) & 0xF));
                                    EMIT(0xE6000000, 0);
                                    EMIT(0xF3000000,
                                         ((MIN((((s32)(tex->w * tex->h) + 3) >> 2) - 1, 0x7FF) & 0xFFF) << 12) |
                                         0x07000000 |
                                         (((0x800 + MAX(1, (s32)tex->w / 16) - 1) / MAX(1, (s32)tex->w / 16)) & 0xFFF));
                                    EMIT(0xE7000000, 0);
                                    EMIT(0xF5400000 | ((((s32)(((u32)tex->w >> 1) + 7) >> 3) & 0x1FF) << 9) | (tmem & 0x1FF),
                                         ((t & 7) << 24) | ((t & 0xF) << 20) | ((clamp & 3) << 18) | ((mask_t & 0xF) << 14) |
                                         (((8 - mask_t) & 0xF) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & 0xF) << 4) | ((8 - mask_s) & 0xF));
                                    EMIT(0xF2000000, ((t & 7) << 24) | ((((tex->w - 1) * 4) & 0xFFF) << 12) | (((tex->h - 1) * 4) & 0xFFF));
                                } else if (tex->fmt == 2 || tex->fmt == 8) {
                                    EMIT(0xE3001001, 0x8000);
                                    EMIT(0xFD100000, (u32)((u8 *)tex + 0x10));
                                    EMIT(0xE8000000, 0);
                                    EMIT(0xF5000100, 0x07000000);
                                    EMIT(0xE6000000, 0);
                                    EMIT(0xF0000000, 0x073FC000);
                                    EMIT(0xE7000000, 0);
                                    EMIT(0xFD500000, (u32)((u8 *)tex + 0x210));
                                    EMIT(0xF5500000 | (tmem & 0x1FF),
                                         0x07000000 | ((clamp & 3) << 18) | ((mask_t & 0xF) << 14) |
                                         (((8 - mask_t) & 0xF) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & 0xF) << 4) | ((8 - mask_s) & 0xF));
                                    EMIT(0xE6000000, 0);
                                    EMIT(0xF3000000,
                                         ((MIN((((s32)(tex->w * tex->h) + 1) >> 1) - 1, 0x7FF) & 0xFFF) << 12) |
                                         0x07000000 |
                                         (((0x800 + MAX(1, (s32)tex->w / 8) - 1) / MAX(1, (s32)tex->w / 8)) & 0xFFF));
                                    EMIT(0xE7000000, 0);
                                    EMIT(0xF5480000 | ((((s32)((u32)tex->w + 7) >> 3) & 0x1FF) << 9) | (tmem & 0x1FF),
                                         ((t & 7) << 24) | ((clamp & 3) << 18) | ((mask_t & 0xF) << 14) |
                                         (((8 - mask_t) & 0xF) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & 0xF) << 4) | ((8 - mask_s) & 0xF));
                                    EMIT(0xF2000000, ((t & 7) << 24) | ((((tex->w - 1) * 4) & 0xFFF) << 12) | (((tex->h - 1) * 4) & 0xFFF));
                                } else if (tex->fmt == 6) {
                                    EMIT(0xE3001001, 0);
                                    EMIT(0xFD700000, (u32)((u8 *)tex + 0x10));
                                    EMIT(0xF5700000 | (tmem & 0x1FF),
                                         0x07000000 | ((clamp & 3) << 18) | ((mask_t & 0xF) << 14) |
                                         (((8 - mask_t) & 0xF) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & 0xF) << 4) | ((8 - mask_s) & 0xF));
                                    EMIT(0xE6000000, 0);
                                    EMIT(0xF3000000,
                                         ((MIN((((s32)(tex->w * tex->h) + 3) >> 2) - 1, 0x7FF) & 0xFFF) << 12) |
                                         0x07000000 |
                                         (((0x800 + MAX(1, (s32)tex->w / 16) - 1) / MAX(1, (s32)tex->w / 16)) & 0xFFF));
                                    EMIT(0xE7000000, 0);
                                    EMIT(0xF5600000 | ((((s32)(((u32)tex->w >> 1) + 7) >> 3) & 0x1FF) << 9) | (tmem & 0x1FF),
                                         ((t & 7) << 24) | ((clamp & 3) << 18) | ((mask_t & 0xF) << 14) |
                                         (((8 - mask_t) & 0xF) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & 0xF) << 4) | ((8 - mask_s) & 0xF));
                                    EMIT(0xF2000000, ((t & 7) << 24) | ((((tex->w - 1) * 4) & 0xFFF) << 12) | (((tex->h - 1) * 4) & 0xFFF));
                                } else if (tex->fmt == 9) {
                                    EMIT(0xE3001001, 0);
                                    EMIT(0xFD700000, (u32)((u8 *)tex + 0x10));
                                    EMIT(0xF5700000 | (tmem & 0x1FF),
                                         0x07000000 | ((clamp & 3) << 18) | ((mask_t & 0xF) << 14) |
                                         (((8 - mask_t) & 0xF) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & 0xF) << 4) | ((8 - mask_s) & 0xF));
                                    EMIT(0xE6000000, 0);
                                    EMIT(0xF3000000,
                                         ((MIN((((s32)(tex->w * tex->h) + 1) >> 1) - 1, 0x7FF) & 0xFFF) << 12) |
                                         0x07000000 |
                                         (((0x800 + MAX(1, (s32)tex->w / 8) - 1) / MAX(1, (s32)tex->w / 8)) & 0xFFF));
                                    EMIT(0xE7000000, 0);
                                    EMIT(0xF5680000 | ((((s32)((u32)tex->w + 7) >> 3) & 0x1FF) << 9) | (tmem & 0x1FF),
                                         ((t & 7) << 24) | ((clamp & 3) << 18) | ((mask_t & 0xF) << 14) |
                                         (((8 - mask_t) & 0xF) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & 0xF) << 4) | ((8 - mask_s) & 0xF));
                                    EMIT(0xF2000000, ((t & 7) << 24) | ((((tex->w - 1) * 4) & 0xFFF) << 12) | (((tex->h - 1) * 4) & 0xFFF));
                                } else if (tex->fmt == 5) {
                                    EMIT(0xE3001001, 0);
                                    EMIT(0xFD180000, (u32)((u8 *)tex + 0x10));
                                    EMIT(0xF5180000 | (tmem & 0x1FF),
                                         0x07000000 | ((clamp & 3) << 18) | ((mask_t & 0xF) << 14) |
                                         (((8 - mask_t) & 0xF) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & 0xF) << 4) | ((8 - mask_s) & 0xF));
                                    EMIT(0xE6000000, 0);
                                    EMIT(0xF3000000,
                                         ((MIN((s32)(tex->w * tex->h) - 1, 0x7FF) & 0xFFF) << 12) |
                                         0x07000000 |
                                         (((0x800 + MAX(1, ((s32)tex->w * 4) / 8) - 1) / MAX(1, ((s32)tex->w * 4) / 8)) & 0xFFF));
                                    EMIT(0xE7000000, 0);
                                    EMIT(0xF5180000 | ((((tex->w * 2 + 7) >> 3) & 0x1FF) << 9) | (tmem & 0x1FF),
                                         ((t & 7) << 24) | ((clamp & 3) << 18) | ((mask_t & 0xF) << 14) |
                                         (((8 - mask_t) & 0xF) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & 0xF) << 4) | ((8 - mask_s) & 0xF));
                                    EMIT(0xF2000000, ((t & 7) << 24) | ((((tex->w - 1) * 4) & 0xFFF) << 12) | (((tex->h - 1) * 4) & 0xFFF));
                                } else {
                                    EMIT(0xE3001001, 0);
                                    EMIT(0xFD100000, (u32)((u8 *)tex + 0x10));
                                    EMIT(0xF5100000 | (tmem & 0x1FF),
                                         0x07000000 | ((clamp & 3) << 18) | ((mask_t & 0xF) << 14) |
                                         (((8 - mask_t) & 0xF) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & 0xF) << 4) | ((8 - mask_s) & 0xF));
                                    EMIT(0xE6000000, 0);
                                    EMIT(0xF3000000,
                                         ((MIN((s32)(tex->w * tex->h) - 1, 0x7FF) & 0xFFF) << 12) |
                                         0x07000000 |
                                         (((0x800 + MAX(1, ((s32)tex->w * 2) / 8) - 1) / MAX(1, ((s32)tex->w * 2) / 8)) & 0xFFF));
                                    EMIT(0xE7000000, 0);
                                    EMIT(0xF5100000 | ((((tex->w * 2 + 7) >> 3) & 0x1FF) << 9) | (tmem & 0x1FF),
                                         ((t & 7) << 24) | ((clamp & 3) << 18) | ((mask_t & 0xF) << 14) |
                                         (((8 - mask_t) & 0xF) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & 0xF) << 4) | ((8 - mask_s) & 0xF));
                                    EMIT(0xF2000000, ((t & 7) << 24) | ((((tex->w - 1) * 4) & 0xFFF) << 12) | (((tex->h - 1) * 4) & 0xFFF));
                                }
                            }
                            t++;
                        }

                        if (tex_cnt == 2) {
                            EMIT(0xE3000A01, 0x00100000);
                            EMIT(0xFC177E04, 0x2FFD7FF9);
                            EMIT(0xE200001C, 0x0C192230);
                            EMIT(0xD7000802, 0x80008000);
                        }

                        {
                            while (1) {
                                s32 flip;
                                s32 lit;
                                if (rn == NULL) {
                                    break;
                                }
                                flip = rn->flags & 1;
                                if (cur_flip != flip) {
                                    cur_flip = flip;
                                    EMIT_DF(0xDA380007, (u32)g13->mtx_proj);
                                    if (cur_flip != 0) {
                                        EMIT_DF(0xD9FFFBFF, 0);
                                        EMIT(0xD9FFFFFF, 0x200);
                                        EMIT_DF(0xDA380005, (u32)D_80131738);
                                    } else {
                                        EMIT_DF(0xD9FFFDFF, 0);
                                        EMIT(0xD9FFFFFF, 0x400);
                                        EMIT_DF(0xDA380005, (u32)D_80131738 - 0x1A8);
                                    }
                                }
                            if (rn->flags & 0x10) {
                                if (prim_mode != 3) {
                                    EMIT(0xFA0000FF, rn->obj->prim_col);
                                }
                            } else if (tex_cnt == 2) {
                                if (prim_mode != 2) {
                                    EMIT(0xFA000000 | D_8012483b,
                                         (D_8012483b << 24) | (D_8012483b << 16) | (D_8012483b << 8) | D_8012483b);
                                }
                            } else {
                                if (prim_mode != 1) {
                                    EMIT(0xFA0000FF, 0xFFFFFFFF);
                                }
                            }
                            lit = (rn->flags & 0x16) == 0;
                            if (lit_state != lit) {
                                lit_state = lit;
                                if (lit != 0) {
                                    EMIT(0xD9FFFFFF, 0x20000);
                                    if (g13->f228 != 0) {
                                        EMIT(0xFC6278C4, 0xFFF3FFFF);
                                    } else {
                                        EMIT(0xFC127E24, 0xFFFFF3F9);
                                    }
                                } else {
                                    EMIT(0xD9FDFFFF, 0);
                                    EMIT(0xFC11FE23, 0xFFFFF3F9);
                                }
                            }
                            EMIT(0xE7000000, 0);
                            if (rn->lights != NULL) {
                                if (cur_lights != rn->lights) {
                                    LightGroup *lg = rn->lights;
                                    s32 n = lg->num_lights;
                                    s32 i = 1;
                                    u8 *lp = lg->lights[0];
                                    s32 off = 6;
                                    EMIT(cmd_db02, n * 0x18);
                                    while (1) {
                                        if (i > n) {
                                            break;
                                        }
                                        EMIT(0xDC08000A | ((off & 0xFF) << 8), (u32)lp);
                                        lp += 0x10;
                                        off += 3;
                                        i++;
                                    }
                                    EMIT(0xDC08000A | ((((n + 1) * 3 + 3) & 0xFF) << 8), (u32)lg);
                                    EMIT(cmd_db02, n * 0x18);
                                    cur_lights = rn->lights;
                                }
                            }
                            EMIT(0xDA380000, (u32)rn->obj->mtx);
                            if (rn->seg6 != 0) {
                                EMIT(0xDB060008, rn->seg6);
                            } else {
                                EMIT(0xDB060008, rn->sub->seg_addr);
                            }
                            EMIT(0xDE000000, rn->sub->dl_addr);
                            EMIT(0xD8380002, 0x40);
                            rn = rn->next;
                            }
                        }

                        if (tex_cnt == 2) {
                            EMIT(0xE7000000, 0);
                            EMIT(0xE3000A01, 0);
                            if (g13->f228 != 0) {
                                EMIT(0xFC6278C4, 0xFFF3FFFF);
                            } else {
                                EMIT(0xFC127E24, 0xFFFFF3F9);
                            }
                            EMIT(0xD7000002, 0x80008000);
                        }
                    }
                }
            }
            bkt++;
            bit <<= 1;
        }
        }
        pass++;
    }
    if (((u32)pass << 1) & 1U) { g13->f228 = pass; }
}
