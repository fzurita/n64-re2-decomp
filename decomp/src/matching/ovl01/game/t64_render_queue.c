/* Merged Pure-C TU: ovl01/game/ovl01_mod_226 (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_debug.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Elem850e0;
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[8];
    s32 f10;
    s32 f14[4];
    Elem850e0 f24[128];
} S_80124858;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
} S85164Ent;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    u32 f14[4];
    S85164Ent arr[1];
} S85164Glob;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
} Ent8522c;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    u32 bits[4];
    Ent8522c ents[16];
} S80124858;
typedef struct {
    s32 f0;
    u32 f4;
    s32 f8;
    s32 fc;
} S85300Item;
typedef struct {
    s32 f00;
    u32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    u32 f14[4];
    S85300Item items[128];
} S85300;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fC;
} Node16;
typedef struct {
    u32 f0;
    u32 head;
    u32 f8;
    u32 fC;
    s32 count;
    u32 bits[4];
    Node16 nodes[128];
} S_80124858_u4;
typedef struct Sub8548cA {
    s32 count;
    u8 *list0;
    u8 *list1;
} Sub8548cA;
typedef struct Obj8548c {
    s32 flags;
    u8 pad_04[0x64];
    u8 unk_68[0x44];
    s32 *unk_ac;
    u8 pad_b0[0x18];
    Sub8548cA *unk_c8;
    s32 unk_cc;
} Obj8548c;
typedef struct Arg1_8548c {
    u8 pad_00[0x48];
    s32 unk_48;
} Arg1_8548c;
typedef struct Bucket8548c {
    s32 key;
    s32 pad_04;
    struct Node8548c *head;
    s32 pad_0c;
} Bucket8548c;
typedef struct Node8548c {
    void *unk_00;
    struct Node8548c *next;
    Arg1_8548c *unk_08;
    void *unk_0c;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
} Node8548c;
typedef struct Elem8548c {
    u8 pad_00[8];
    void *ptr_08;
    s16 unk_0c;
    s16 pad_0e;
} Elem8548c;
typedef struct Global8548c {
    u8 pad_00[8];
    s32 count;
    u8 pad_0c[0x18];
    Bucket8548c buckets[128];
} Global8548c;
typedef struct {
    u8 pad0[8];
    s32 f8;
} NodeSub;
typedef struct {
    u8 pad0[8];
    NodeSub *f8;
    u8 padC[4];
} SubElem;
typedef struct {
    s32 count;
    SubElem *items;
} GroupHdr;
typedef struct {
    u8 pad0[0x44];
    s32 *f44;
    u8 pad48[0x18];
    GroupHdr *f60;
    s32 f64;
} S_arg0;
typedef struct RenderNode {
    SubElem *f0;
    struct RenderNode *f4;
    S_arg0 *f8;
    S_arg0 *fC;
    s32 f10;
    s32 f14;
    s32 f18;
} RenderNode;
typedef struct {
    u8 pad0[8];
    RenderNode *head;
    u8 padC[4];
} Bucket10;
typedef struct {
    u8 pad0[8];
    s32 count;
    u8 padC[0x18];
    Bucket10 buckets[128];
} RenderMgr;
typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[4];
} S_Elem;
typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0x18];
    S_Elem arr[128];
} S_80124858_u7;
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
} SubElem_u8;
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
typedef struct RenderNode_u8 {
    SubElem_u8 *sub;
    struct RenderNode_u8 *next;
    LightGroup *lights;
    Obj856f0 *obj;
    u32 seg6;
    u32 flags;
    s32 f18;
} RenderNode_u8;
typedef struct {
    u32 f0;
    Tex856f0 *tex0;
    RenderNode_u8 *head;
    Tex856f0 *tex1;
} Bucket10_u8;
typedef struct {
    u8 pad0[0x14];
    u32 mask[4];
    Bucket10_u8 buckets[128];
} RenderMgr_u8;
typedef struct {
    u8 pad0[0xB0];
    u8 mtx_proj[0x130];
    s32 f1E0;
    u8 pad1E4[0x44];
    s32 f228;
} Glob131550;
typedef struct {
    u8 pad0[0x5C];
    u16 f5C;
    u16 f5E;
} Arg4_874d4;
typedef struct {
    u8 pad0[0x5C];
    u16 f5C;
    u16 f5E;
} Arg4_8769c;
typedef struct {
    s32 count;
    SubElem *items;
    u8 pad8[8];
} GroupElem;
typedef struct {
    u8 pad0[4];
    s32 count;
    GroupElem *groups;
} S_4C;
typedef struct {
    u8 pad0[0x4C];
    S_4C *f4C;
} S_arg0_u11;

extern s32 g_t64rq_cur_draw_flags;
extern s32 g_t64rq_cached_tex_id;
extern s32 g_t64rq_render_pass_count;
extern GlobalC76B0 g_game_state;
extern GlobalDF6B0 g_game_state_hi;
extern u8 g_t64rq_dual_tex_prim_alpha;
extern u32 k_t64rq_default_light_ambient[4];
extern Glob131550 g_gfx_camera_state;
extern u8 g_gfx_mirror_view_mtx[];
extern s32 k_tag_t64;
extern s32 g_em_eyeball_tex_slot;
extern u16 k_t64rq_tex_set_rom_id_table[];

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern u32 rom_archive_load_entry(u32, u32, s32, void *);

s32 t64rq_init_bucket_pool(void) {
    extern S_80124858 g_t64rq_bucket_mgr;

    s32 i;

    for (i = 0; i < 128; i++) {
        g_t64rq_bucket_mgr.f24[i].f0 = 0;
        g_t64rq_bucket_mgr.f24[i].f4 = i + 1;
        g_t64rq_bucket_mgr.f24[i].f8 = 0;
    }
    g_t64rq_bucket_mgr.f24[0].f4 = 0;
    g_t64rq_bucket_mgr.f14[0] = 1;
    for (i = 1; i < 4; i++) {
        g_t64rq_bucket_mgr.f14[i] = 0;
    }
    g_t64rq_bucket_mgr.f10 = 0;
    g_t64rq_bucket_mgr.f24[127].f4 = 0;
    g_t64rq_bucket_mgr.f0 = 0;
    g_t64rq_bucket_mgr.f4 = 1;
    return 1;
}

s32 t64rq_register_tex_single(s32 arg0) {
    extern S85164Glob g_t64rq_bucket_mgr;

    s32 mask;
    s32 idx;
    s32 gen;

    mask = os_disable_interrupts();
    idx = g_t64rq_bucket_mgr.f04;
    if (idx >= 0) {
        g_t64rq_bucket_mgr.f04 = g_t64rq_bucket_mgr.arr[idx].f04;
    }
    os_enable_interrupts(mask);
    g_t64rq_bucket_mgr.f14[idx >> 5] |= 1 << (idx & 0x1F);
    g_t64rq_bucket_mgr.arr[idx].f04 = arg0;
    g_t64rq_bucket_mgr.arr[idx].f0c = 0;
    g_t64rq_bucket_mgr.arr[idx].f08 = 0;
    gen = g_t64rq_bucket_mgr.f00;
    g_t64rq_bucket_mgr.arr[idx].f00 = idx | (gen << 8);
    g_t64rq_bucket_mgr.f00 = gen + 1;
    g_t64rq_bucket_mgr.f10++;
    return g_t64rq_bucket_mgr.arr[idx].f00;
}

s32 t64rq_register_tex_dual(s32 arg0, s32 arg1) {
    extern S80124858 g_t64rq_bucket_mgr;

    s32 mask = os_disable_interrupts();
    s32 idx = g_t64rq_bucket_mgr.f04;

    if (idx >= 0) {
        g_t64rq_bucket_mgr.f04 = g_t64rq_bucket_mgr.ents[idx].f04;
    }
    os_enable_interrupts(mask);
    g_t64rq_bucket_mgr.bits[idx >> 5] |= 1 << (idx & 0x1F);
    g_t64rq_bucket_mgr.ents[idx].f04 = arg0;
    g_t64rq_bucket_mgr.ents[idx].f0c = arg1;
    g_t64rq_bucket_mgr.ents[idx].f08 = 0;
    g_t64rq_bucket_mgr.ents[idx].f00 = idx | (g_t64rq_bucket_mgr.f00++ << 8);
    g_t64rq_bucket_mgr.f10++;
    return g_t64rq_bucket_mgr.ents[idx].f00;
}

static __inline__ S85300Item *get_item(S85300 *base, u32 idx) {
    return &base->items[idx];
}

void t64rq_unregister_tex_handle(s32 arg0) {
    extern S85300 g_t64rq_bucket_mgr;

    u32 idx;
    S85300 *base;
    S85300Item *item;
    s32 sr;

    idx = arg0 & 0x7F;
    base = &g_t64rq_bucket_mgr;
    item = get_item(base, idx);
    if (item->f0 == arg0) {
        base->f14[idx >> 5] &= ~(1 << (item->f0 & 0x1F));
        sr = os_disable_interrupts();
        item->f4 = base->f04;
        base->f04 = idx;
        base->f10 -= 1;
        os_enable_interrupts(sr);
    }
}

void t64rq_unregister_tex_range(u32 arg0, u32 arg1) {
    extern S_80124858_u4 g_t64rq_bucket_mgr;

    S_80124858_u4 *g = &g_t64rq_bucket_mgr;
    Node16 *p = g->nodes;
    Node16 *first = NULL;
    s32 head = -1;
    s32 i = 0;

    do {
        if (g->bits[i >> 5] & (1 << (i & 31))) {
            u32 v = p->f4;
            if (v >= arg0 && v < arg1) {
                p->f4 = head;
                head = i;
                p->f0 |= 0xFF;
                g->bits[i >> 5] &= ~(1 << (i & 31));
                if (first == NULL) {
                    first = p;
                }
                g_t64rq_bucket_mgr.count--;
            }
        }
        i++;
        p++;
    } while (i < 128);
    if (head >= 0) {
        s32 irq = os_disable_interrupts();
        first->f4 = g->head;
        g->head = head;
        os_enable_interrupts(irq);
    }
}

void t64rq_enqueue_skinned_part(Obj8548c *arg0, Arg1_8548c *arg1, s32 arg2) {
    extern Global8548c g_t64rq_bucket_mgr;
    extern Node8548c g_t64rq_render_node_pool[];

    Global8548c *g = &g_t64rq_bucket_mgr;
    Sub8548cA *sub = arg0->unk_c8;
    s32 count = sub->count;
    Elem8548c *elem;
    Bucket8548c *bucket;
    Node8548c *node;

    if ((arg0->flags & 8) && (sub->list1 != NULL) && (arg1->unk_48 != 0)) {
        elem = (Elem8548c *)sub->list1;
    } else {
        elem = (Elem8548c *)arg0->unk_c8->list0;
    }
    while (1) {
        s32 idx;
        if (--count == -1) {
            break;
        }
        idx = *(s32 *)((u8 *)elem->ptr_08 + 8);
        bucket = &g->buckets[0];
        if (idx >= 0) {
            s32 *tbl = arg0->unk_ac;
            if (tbl != NULL) {
                s32 key = tbl[idx];
                s32 off = ((key & 0x7F) * 0x10) + 0x24;
                bucket = (Bucket8548c *)((u8 *)g + off);
                if (key != bucket->key) {
                    RE2_BREAK0();
                }
            }
        }
        node = &g_t64rq_render_node_pool[g->count++];
        node->next = bucket->head;
        bucket->head = node;
        node->unk_00 = elem;
        node->unk_08 = arg1;
        node->unk_0c = arg0->unk_68;
        if ((arg0->flags & 8) && (arg0->unk_c8->list1 != NULL) && (arg1->unk_48 != 0)) {
            node->unk_10 = arg1->unk_48 + (elem->unk_0c * 0x10);
        } else {
            node->unk_10 = 0;
        }
        if ((u32)(arg0->unk_cc - 1) < 0xFFFFFFFEU) {
            node->unk_14 = g_t64rq_cur_draw_flags | 0x10;
        } else {
            node->unk_14 = g_t64rq_cur_draw_flags;
        }
        node->unk_18 = arg2;
        elem++;
    }
}

void t64rq_enqueue_static_model(S_arg0 *arg0) {
    extern RenderMgr g_t64rq_bucket_mgr;
    extern RenderNode g_t64rq_render_node_pool[];

    RenderMgr *mgr = &g_t64rq_bucket_mgr;
    s32 flag0 = g_t64rq_cur_draw_flags;
    GroupHdr *hdr = arg0->f60;
    s32 flag1 = flag0 | 0x10;
    s32 n = hdr->count;
    SubElem *sub = hdr->items;

    while (1) {
        s32 idx;
        Bucket10 *bkt;
        RenderNode *node;

        if (--n == -1) {
            break;
        }
        idx = sub->f8->f8;
        bkt = &mgr->buckets[0];
        if (idx >= 0 && arg0->f44 != NULL) {
            bkt = &mgr->buckets[arg0->f44[idx] & 0x7F];
        }
        node = &g_t64rq_render_node_pool[mgr->count++];
        node->f4 = bkt->head;
        bkt->head = node;
        node->f0 = sub;
        node->f8 = arg0;
        node->fC = arg0;
        node->f10 = 0;
        if ((u32)(arg0->f64 - 1) < 0xFFFFFFFEU) {
            node->f14 = flag1;
        } else {
            node->f14 = flag0;
        }
        sub++;
    }
}

void t64rq_begin_frame_queues(void) {
    extern S_80124858_u7 g_t64rq_bucket_mgr;

    S_Elem *var_a2;
    s32 var_a1;

    g_t64rq_render_pass_count = 2;
    g_t64rq_bucket_mgr.unk8 = 0;
    var_a2 = g_t64rq_bucket_mgr.arr;
    var_a1 = 0x7F;
    do {
        var_a2->unk8 = 0;
        var_a1 -= 1;
        var_a2 += 1;
    } while (var_a1 != -1);
    g_t64rq_cur_draw_flags = 0;
    g_t64rq_cached_tex_id = -1;
}

#define EMIT(a, b) { Gfx *_g = g->gdl++; _g->w0 = (a); _g->w1 = (b); }
#define EMIT_DF(a, b) { Gfx *_g = g_game_state_hi.gdl++; _g->w0 = (a); _g->w1 = (b); }
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
void t64rq_flush_display_lists(void) {
    extern RenderMgr_u8 g_t64rq_bucket_mgr;

    GlobalC76B0 *g = &g_game_state;
    RenderMgr_u8 *mgr = &g_t64rq_bucket_mgr;
    Glob131550 *g13 = &g_gfx_camera_state;
    s32 count;
    LightGroup *cur_lights = NULL;
    s32 cur_flip = 0;
    s32 lit_state;
    s32 prim_mode = 0;
    RenderNode_u8 *node;
    s32 pass;

    node = mgr->buckets[0].head;
    EMIT(0xDB020000, 0x18);
    EMIT(0xDC08060A, (u32)&k_t64rq_default_light_ambient[2]);
    EMIT(0xDC08090A, (u32)&k_t64rq_default_light_ambient[0]);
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
            Bucket10_u8 *bkt;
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
                RenderNode_u8 *rn = bkt->head;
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
                                        EMIT_DF(0xDA380005, (u32)g_gfx_mirror_view_mtx);
                                    } else {
                                        EMIT_DF(0xD9FFFDFF, 0);
                                        EMIT(0xD9FFFFFF, 0x400);
                                        EMIT_DF(0xDA380005, (u32)g_gfx_mirror_view_mtx - 0x1A8);
                                    }
                                }
                            if (rn->flags & 0x10) {
                                if (prim_mode != 3) {
                                    EMIT(0xFA0000FF, rn->obj->prim_col);
                                }
                            } else if (tex_cnt == 2) {
                                if (prim_mode != 2) {
                                    EMIT(0xFA000000 | g_t64rq_dual_tex_prim_alpha,
                                         (g_t64rq_dual_tex_prim_alpha << 24) | (g_t64rq_dual_tex_prim_alpha << 16) | (g_t64rq_dual_tex_prim_alpha << 8) | g_t64rq_dual_tex_prim_alpha);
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

u32 t64rq_load_texture_set(u32 arg0, u32 *arg1, s32 **arg2, s32 arg3, Arg4_874d4 *arg4) {
    u32 cur;
    u16 *p;
    u32 *out1;
    s32 *out2;
    u16 cnt1;
    u16 cnt2;
    s32 i, j, k;

    cur = (arg0 + 3) & ~3;
    if (arg3 < 0) {
        *arg1 = 0;
        *arg2 = NULL;
        return cur;
    }
    p = &k_t64rq_tex_set_rom_id_table[arg3];
    cnt1 = *p++;
    cnt2 = *p++;
    if (arg4 != NULL) {
        arg4->f5C = cnt1;
        arg4->f5E = cnt2;
    }
    if (cnt1 == 0) {
        *arg1 = 0;
        *arg2 = NULL;
        return cur;
    }
    out1 = (u32 *)cur;
    *arg1 = cur;
    cur += cnt1 * cnt2 * 4;
    out2 = (s32 *)cur;
    *arg2 = out2;
    cur += cnt1 * cnt2 * 4;
    j = 0;
    while (1) {
        if (j >= cnt2) {
            break;
        }
        i = 0;
        while (1) {
            u16 id;
            if (i >= cnt1) {
                break;
            }
            id = *p;
            if (id == 0x1835) {
                g_em_eyeball_tex_slot = i;
            }
            if (j > 0) {
                k = 0;
                while (1) {
                    s32 stride;
                    if (k >= j) {
                        break;
                    }
                    stride = cnt1 * (k + 1);
                    if (id == *(p - stride)) {
                        s32 neg = -stride;
                        *out1 = out1[neg];
                        *out2 = out2[neg];
                        goto next;
                    }
                    k++;
                }
            }
            cur = (cur + 7) & ~7;
            *out1 = cur;
            cur += rom_archive_load_entry(*p, cur, 1, &k_tag_t64);
            *out2 = t64rq_register_tex_single(*out1);
        next:
            p++;
            out1++;
            out2++;
            i++;
        }
        j++;
    }
    return (cur + 7) & ~7;
}

u32 t64rq_load_dual_texture_set(u32 arg0, u32 *arg1, s32 **arg2, s32 arg3, Arg4_8769c *arg4) {
    u32 cur;
    u16 *p;
    u16 *p2;
    u32 *out1;
    s32 *out2;
    u16 cnt;
    u16 typ;
    s32 i;

    cur = (arg0 + 3) & ~3;
    if (arg3 < 0) {
        *arg1 = 0;
        *arg2 = NULL;
        return cur;
    }
    p = &k_t64rq_tex_set_rom_id_table[arg3];
    cnt = *p++;
    typ = *p++;
    if (typ != 2) {
        return t64rq_load_texture_set(cur, arg1, arg2, arg3, arg4);
    }
    if (arg4 != NULL) {
        arg4->f5C = cnt;
        arg4->f5E = typ;
    }
    if (cnt == 0) {
        *arg1 = 0;
        *arg2 = NULL;
        return cur;
    }
    out1 = (u32 *)cur;
    *arg1 = cur;
    cur += cnt * 4;
    out2 = (s32 *)cur;
    *arg2 = out2;
    cur += cnt * 4;
    p2 = p + cnt;
    i = 0;
    while (1) {
        if (i >= cnt) {
            break;
        }
        if (*p == *p2) {
            cur = (cur + 7) & ~7;
            *out1 = cur;
            cur += rom_archive_load_entry(*p, cur, 1, &k_tag_t64);
            *out2 = t64rq_register_tex_single(*out1);
        } else {
            u32 second;
            cur = (cur + 7) & ~7;
            *out1 = cur;
            cur += rom_archive_load_entry(*p, cur, 1, &k_tag_t64);
            cur = (cur + 7) & ~7;
            second = cur;
            cur += rom_archive_load_entry(*p2, cur, 1, &k_tag_t64);
            *out2 = t64rq_register_tex_dual(*out1, second);
        }
        p++;
        p2++;
        out1++;
        out2++;
        i++;
    }
    return (cur + 7) & ~7;
}

s32 t64rq_validate_mesh_tex_ids(S_arg0_u11 *arg0, s32 arg1) {
    s32 max_v = 0;
    S_4C *p4c = arg0->f4C;
    s32 n_grp = p4c->count;
    GroupElem *grp = p4c->groups;
    s32 hits = 0;
    s32 thresh;
    s32 n_sub;
    SubElem *sub;

    if (arg1 < 0) {
        thresh = -1;
    } else {
        s32 off = arg1 << 1; thresh = *(u16 *)((u8 *)k_t64rq_tex_set_rom_id_table + off);
    }
    while (1) {
        if (--n_grp == -1) {
            break;
        }
        sub = grp->items;
        n_sub = grp->count;
        while (1) {
            NodeSub *ns;
            if (--n_sub == -1) {
                break;
            }
            ns = sub->f8;
            if (ns->f8 >= thresh) {
                hits++;
                ns->f8 = -1;
            }
            if (max_v < ns->f8) {
                max_v = ns->f8;
            }
            sub++;
        }
        grp++;
    }
    return hits;
}

void t64rq_bind_primary_tex_variant(void *arg0, void *arg1, s32 arg2) {
    if (arg2 < (*(s16 *)((s8 *)(arg0) + (0x5E)))) {
        (*(s32 *)((s8 *)(arg1) + (0xA8))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x40))) + (arg2 * (*(s16 *)((s8 *)(arg0) + (0x5C))) * 4));
        (*(s32 *)((s8 *)(arg1) + (0xAC))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x44))) + (arg2 * (*(s16 *)((s8 *)(arg0) + (0x5C))) * 4));
    }
}

void t64rq_bind_secondary_tex_variant(void *arg0, void *arg1, s32 arg2) {
    if (arg2 < (*(s16 *)((s8 *)(arg0) + (0xD6)))) {
        (*(s32 *)((s8 *)(arg1) + (0xA8))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0xB8))) + (arg2 * (*(s16 *)((s8 *)(arg0) + (0xD4))) * 4));
        (*(s32 *)((s8 *)(arg1) + (0xAC))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0xBC))) + (arg2 * (*(s16 *)((s8 *)(arg0) + (0xD4))) * 4));
    }
}
