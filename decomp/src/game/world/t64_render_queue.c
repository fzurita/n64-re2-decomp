/* game/world/t64_render_queue.c (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_debug.h"

typedef struct {
    s32 key;
    s32 next_free;
    s32 head;
    s32 tex1;
} T64TexBucketInit;
typedef struct {
    s32 gen_counter;
    s32 free_head;
    u8 pad8[8];
    s32 active_count;
    s32 used_mask[4];
    T64TexBucketInit buckets[128];
} T64BucketMgrInit;
typedef struct {
    s32 key;
    s32 tex0;
    s32 head;
    s32 tex1;
} T64TexBucketSingle;
typedef struct {
    s32 gen_counter;
    s32 free_head;
    s32 node_count;
    s32 reserved_0c;
    s32 active_count;
    u32 used_mask[4];
    T64TexBucketSingle buckets[1];
} T64BucketMgrSingle;
typedef struct {
    s32 key;
    s32 tex0;
    s32 head;
    s32 tex1;
} T64TexBucketDual;
typedef struct {
    s32 gen_counter;
    s32 free_head;
    s32 node_count;
    s32 reserved_0c;
    s32 active_count;
    u32 used_mask[4];
    T64TexBucketDual buckets[16];
} T64BucketMgrDual;
typedef struct {
    s32 key;
    u32 tex0;
    s32 head;
    s32 tex1;
} T64TexBucketUnreg;
typedef struct {
    s32 gen_counter;
    u32 free_head;
    s32 node_count;
    s32 reserved_0c;
    s32 active_count;
    u32 used_mask[4];
    T64TexBucketUnreg buckets[128];
} T64BucketMgrUnreg;
typedef struct {
    u32 key;
    u32 tex0;
    u32 head;
    u32 tex1;
} T64TexBucketRange;
typedef struct {
    u32 gen_counter;
    u32 free_head;
    u32 node_count;
    u32 reserved_0c;
    s32 active_count;
    u32 used_mask[4];
    T64TexBucketRange buckets[128];
} T64BucketMgrRange;
typedef struct SkinnedMeshPartList {
    s32 count;
    u8 *list0;
    u8 *list1;
} SkinnedMeshPartList;
typedef struct SkinnedPartObj {
    s32 flags;
    u8 pad_04[0x64];
    u8 mtx_data[0x44];
    s32 *tex_handle_tbl;
    u8 pad_b0[0x18];
    SkinnedMeshPartList *part_list;
    s32 prim_color;
} SkinnedPartObj;
typedef struct SkinnedRenderCtx {
    u8 pad_00[0x48];
    s32 vtx_seg_base;
} SkinnedRenderCtx;
typedef struct T64SkinnedBucket {
    s32 key;
    s32 pad_04;
    struct T64SkinnedNode *head;
    s32 pad_0c;
} T64SkinnedBucket;
typedef struct T64SkinnedNode {
    void *sub_elem;
    struct T64SkinnedNode *next;
    SkinnedRenderCtx *light_ctx;
    void *mtx_ptr;
    s32 seg6_addr;
    s32 draw_flags;
    s32 sort_key;
} T64SkinnedNode;
typedef struct {
    u8 pad0[8];
    s32 tex_idx;
} MeshMatInfo;
typedef struct SkinnedSubElem {
    u8 pad_00[8];
    MeshMatInfo *mat_ptr;
    s16 vtx_off_idx;
    s16 pad_0e;
} SkinnedSubElem;
typedef struct T64BucketMgrSkinned {
    u8 pad_00[8];
    s32 node_count;
    u8 pad_0c[0x18];
    T64SkinnedBucket buckets[128];
} T64BucketMgrSkinned;
typedef struct {
    u8 pad0[8];
    MeshMatInfo *mat_info;
    u8 padC[4];
} MeshSubElem;
typedef struct {
    s32 count;
    MeshSubElem *items;
} MeshGroupHdr;
typedef struct {
    u8 pad0[0x44];
    s32 *tex_handle_tbl;
    u8 pad48[0x18];
    MeshGroupHdr *group_hdr;
    s32 prim_color;
} StaticModelObj;
typedef struct T64StaticNode {
    MeshSubElem *sub_elem;
    struct T64StaticNode *next;
    StaticModelObj *light_ctx;
    StaticModelObj *model_obj;
    s32 seg6_addr;
    s32 draw_flags;
    s32 sort_key;
} T64StaticNode;
typedef struct {
    u8 pad0[8];
    T64StaticNode *head;
    u8 padC[4];
} T64StaticBucket;
typedef struct {
    u8 pad0[8];
    s32 node_count;
    u8 padC[0x18];
    T64StaticBucket buckets[128];
} T64BucketMgrStatic;
typedef struct {
    u8 pad0[8];
    s32 head;
    u8 padC[4];
} T64BucketHeadClear;
typedef struct {
    u8 pad0[8];
    s32 node_count;
    u8 padC[0x18];
    T64BucketHeadClear buckets[128];
} T64BucketMgrClear;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    u8 pad0[0x18200];
    Gfx *gdl;
} GameStateGdl;
typedef struct {
    u8 pad0[0x200];
    Gfx *gdl;
} GameStateHiGdl;
typedef struct {
    u16 magic;
    u16 w;
    u16 h;
    u16 flags;
    u16 fmt;
    u16 pal_id;
    u32 data_size;
    union {
        u8 pixels[1];
        struct {
            u16 tlut[16];
            u8 pixels[1];
        } ci4;
        struct {
            u16 tlut[256];
            u8 pixels[1];
        } ci8;
    } data;
} T64TexHeader;
typedef struct {
    u8 r, g, b, a;
    u8 er, eg, eb, ea;
} MatColor;
typedef struct {
    u32 seg_addr;
    u32 dl_addr;
    MatColor *col;
} T64DrawSubElem;
typedef struct {
    u8 pad0[8];
    u8 lights[3][0x10];
    s32 num_lights;
} LightGroup;
typedef struct {
    u8 pad0[0x64];
    u32 prim_col;
    u8 mtx[0x40];
} T64DrawObj;
typedef struct T64DrawNode {
    T64DrawSubElem *sub;
    struct T64DrawNode *next;
    LightGroup *lights;
    T64DrawObj *obj;
    u32 seg6;
    u32 flags;
    s32 sort_key;
} T64DrawNode;
typedef struct {
    u32 key;
    T64TexHeader *tex0;
    T64DrawNode *head;
    T64TexHeader *tex1;
} T64DrawBucket;
typedef struct {
    u8 pad0[0x14];
    u32 mask[4];
    T64DrawBucket buckets[128];
} T64BucketMgrDraw;
typedef struct {
    u8 pad0[0xB0];
    u8 mtx_proj[0x130];
    s32 fog_enabled;
    u8 pad1E4[0x44];
    s32 unlit_mode;
} GfxCameraState;
typedef struct {
    u8 pad0[0x5C];
    u16 tex_count;
    u16 variant_count;
} TexSetOutDims;
typedef struct {
    s32 count;
    MeshSubElem *items;
    u8 pad8[8];
} MeshGroupEntry;
typedef struct {
    u8 pad0[4];
    s32 count;
    MeshGroupEntry *groups;
} MeshModelData;
typedef struct {
    u8 pad0[0x4C];
    MeshModelData *model_data;
} MeshValidateObj;
typedef struct {
    u8 pad_00[0x40];
    s32 primary_tex_addrs;
    s32 primary_tex_handles;
    u8 pad_48[0x14];
    s16 primary_tex_count;
    s16 primary_variant_count;
    u8 pad_60[0x58];
    s32 secondary_tex_addrs;
    s32 secondary_tex_handles;
    u8 pad_c0[0x14];
    s16 secondary_tex_count;
    s16 secondary_variant_count;
} T64TexVariantSrc;
typedef struct {
    u8 pad_00[0xA8];
    s32 tex_addr_tbl;
    s32 tex_handle_tbl;
} T64TexVariantDst;

extern s32 g_t64rq_cur_draw_flags;
extern s32 g_t64rq_cached_tex_id;
extern s32 g_t64rq_render_pass_count;
extern GameStateGdl g_game_state;
extern GameStateHiGdl g_game_state_hi;
extern u8 g_t64rq_dual_tex_prim_alpha;
extern u32 k_t64rq_default_light_ambient[4];
extern GfxCameraState g_gfx_camera_state;
extern u8 g_gfx_mirror_view_mtx[];
extern s32 k_tag_t64;
extern s32 g_em_eyeball_tex_slot;
extern u16 k_t64rq_tex_set_rom_id_table[];
extern u8 g_t64rq_bucket_mgr[];
extern u8 g_t64rq_render_node_pool[];

extern s32 os_disable_interrupts(void);
extern void os_enable_interrupts(s32);
extern u32 rom_archive_load_entry(u32, u32, s32, void *);

s32 t64rq_init_bucket_pool(void) {
    s32 i;

    for (i = 0; i < 128; i++) {
        ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->buckets[i].key = 0;
        ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->buckets[i].next_free = i + 1;
        ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->buckets[i].head = 0;
    }
    ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->buckets[0].next_free = 0;
    ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->used_mask[0] = 1;
    for (i = 1; i < 4; i++) {
        ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->used_mask[i] = 0;
    }
    ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->active_count = 0;
    ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->buckets[127].next_free = 0;
    ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->gen_counter = 0;
    ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->free_head = 1;
    return 1;
}

s32 t64rq_register_tex_single(s32 tex_addr) {
    s32 mask;
    s32 idx;
    s32 gen;

    mask = os_disable_interrupts();
    idx = ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->free_head;
    if (idx >= 0) {
        ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->free_head = ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->buckets[idx].tex0;
    }
    os_enable_interrupts(mask);
    ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->used_mask[idx >> 5] |= 1 << (idx & 0x1F);
    ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->buckets[idx].tex0 = tex_addr;
    ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->buckets[idx].tex1 = 0;
    ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->buckets[idx].head = 0;
    gen = ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->gen_counter;
    ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->buckets[idx].key = idx | (gen << 8);
    ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->gen_counter = gen + 1;
    ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->active_count++;
    return ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->buckets[idx].key;
}

s32 t64rq_register_tex_dual(s32 tex0_addr, s32 tex1_addr) {
    s32 mask = os_disable_interrupts();
    s32 idx = ((T64BucketMgrDual *)g_t64rq_bucket_mgr)->free_head;

    if (idx >= 0) {
        ((T64BucketMgrDual *)g_t64rq_bucket_mgr)->free_head = ((T64BucketMgrDual *)g_t64rq_bucket_mgr)->buckets[idx].tex0;
    }
    os_enable_interrupts(mask);
    ((T64BucketMgrDual *)g_t64rq_bucket_mgr)->used_mask[idx >> 5] |= 1 << (idx & 0x1F);
    ((T64BucketMgrDual *)g_t64rq_bucket_mgr)->buckets[idx].tex0 = tex0_addr;
    ((T64BucketMgrDual *)g_t64rq_bucket_mgr)->buckets[idx].tex1 = tex1_addr;
    ((T64BucketMgrDual *)g_t64rq_bucket_mgr)->buckets[idx].head = 0;
    ((T64BucketMgrDual *)g_t64rq_bucket_mgr)->buckets[idx].key = idx | (((T64BucketMgrDual *)g_t64rq_bucket_mgr)->gen_counter++ << 8);
    ((T64BucketMgrDual *)g_t64rq_bucket_mgr)->active_count++;
    return ((T64BucketMgrDual *)g_t64rq_bucket_mgr)->buckets[idx].key;
}

static __inline__ T64TexBucketUnreg *get_item(T64BucketMgrUnreg *base, u32 idx) {
    return &base->buckets[idx];
}

void t64rq_unregister_tex_handle(s32 tex_handle) {
    u32 idx;
    T64BucketMgrUnreg *base;
    T64TexBucketUnreg *item;
    s32 sr;

    idx = tex_handle & 0x7F;
    base = (T64BucketMgrUnreg *)g_t64rq_bucket_mgr;
    item = get_item(base, idx);
    if (item->key == tex_handle) {
        base->used_mask[idx >> 5] &= ~(1 << (item->key & 0x1F));
        sr = os_disable_interrupts();
        item->tex0 = base->free_head;
        base->free_head = idx;
        base->active_count -= 1;
        os_enable_interrupts(sr);
    }
}

void t64rq_unregister_tex_range(u32 addr_start, u32 addr_end) {
    T64BucketMgrRange *g = (T64BucketMgrRange *)g_t64rq_bucket_mgr;
    T64TexBucketRange *p = g->buckets;
    T64TexBucketRange *first = NULL;
    s32 head = -1;
    s32 i = 0;

    do {
        if (g->used_mask[i >> 5] & (1 << (i & 31))) {
            u32 v = p->tex0;
            if (v >= addr_start && v < addr_end) {
                p->tex0 = head;
                head = i;
                p->key |= 0xFF;
                g->used_mask[i >> 5] &= ~(1 << (i & 31));
                if (first == NULL) {
                    first = p;
                }
                ((T64BucketMgrRange *)g_t64rq_bucket_mgr)->active_count--;
            }
        }
        i++;
        p++;
    } while (i < 128);
    if (head >= 0) {
        s32 irq = os_disable_interrupts();
        first->tex0 = g->free_head;
        g->free_head = head;
        os_enable_interrupts(irq);
    }
}

void t64rq_enqueue_skinned_part(SkinnedPartObj *part_obj, SkinnedRenderCtx *render_ctx, s32 sort_key) {
    T64BucketMgrSkinned *g = (T64BucketMgrSkinned *)g_t64rq_bucket_mgr;
    SkinnedMeshPartList *sub = part_obj->part_list;
    s32 count = sub->count;
    SkinnedSubElem *elem;
    T64SkinnedBucket *bucket;
    T64SkinnedNode *node;

    if ((part_obj->flags & 8) && (sub->list1 != NULL) && (render_ctx->vtx_seg_base != 0)) {
        elem = (SkinnedSubElem *)sub->list1;
    } else {
        elem = (SkinnedSubElem *)part_obj->part_list->list0;
    }
    while (1) {
        s32 idx;
        if (--count == -1) {
            break;
        }
        idx = elem->mat_ptr->tex_idx;
        bucket = &g->buckets[0];
        if (idx >= 0) {
            s32 *tbl = part_obj->tex_handle_tbl;
            if (tbl != NULL) {
                s32 key = tbl[idx];
                bucket = &g->buckets[key & 0x7F];
                if (key != bucket->key) {
                    RE2_BREAK0();
                }
            }
        }
        node = &((T64SkinnedNode *)g_t64rq_render_node_pool)[g->node_count++];
        node->next = bucket->head;
        bucket->head = node;
        node->sub_elem = elem;
        node->light_ctx = render_ctx;
        node->mtx_ptr = part_obj->mtx_data;
        if ((part_obj->flags & 8) && (part_obj->part_list->list1 != NULL) && (render_ctx->vtx_seg_base != 0)) {
            node->seg6_addr = render_ctx->vtx_seg_base + (elem->vtx_off_idx * 0x10);
        } else {
            node->seg6_addr = 0;
        }
        if ((u32)(part_obj->prim_color - 1) < 0xFFFFFFFEU) {
            node->draw_flags = g_t64rq_cur_draw_flags | 0x10;
        } else {
            node->draw_flags = g_t64rq_cur_draw_flags;
        }
        node->sort_key = sort_key;
        elem++;
    }
}

void t64rq_enqueue_static_model(StaticModelObj *model_obj) {
    T64BucketMgrStatic *mgr = (T64BucketMgrStatic *)g_t64rq_bucket_mgr;
    s32 flag0 = g_t64rq_cur_draw_flags;
    MeshGroupHdr *hdr = model_obj->group_hdr;
    s32 flag1 = flag0 | 0x10;
    s32 n = hdr->count;
    MeshSubElem *sub = hdr->items;

    while (1) {
        s32 idx;
        T64StaticBucket *bkt;
        T64StaticNode *node;

        if (--n == -1) {
            break;
        }
        idx = sub->mat_info->tex_idx;
        bkt = &mgr->buckets[0];
        if (idx >= 0 && model_obj->tex_handle_tbl != NULL) {
            bkt = &mgr->buckets[model_obj->tex_handle_tbl[idx] & 0x7F];
        }
        node = &((T64StaticNode *)g_t64rq_render_node_pool)[mgr->node_count++];
        node->next = bkt->head;
        bkt->head = node;
        node->sub_elem = sub;
        node->light_ctx = model_obj;
        node->model_obj = model_obj;
        node->seg6_addr = 0;
        if ((u32)(model_obj->prim_color - 1) < 0xFFFFFFFEU) {
            node->draw_flags = flag1;
        } else {
            node->draw_flags = flag0;
        }
        sub++;
    }
}

void t64rq_begin_frame_queues(void) {
    T64BucketHeadClear *bucket;
    s32 remaining;

    g_t64rq_render_pass_count = 2;
    ((T64BucketMgrClear *)g_t64rq_bucket_mgr)->node_count = 0;
    bucket = ((T64BucketMgrClear *)g_t64rq_bucket_mgr)->buckets;
    remaining = 0x7F;
    do {
        bucket->head = 0;
        remaining -= 1;
        bucket += 1;
    } while (remaining != -1);
    g_t64rq_cur_draw_flags = 0;
    g_t64rq_cached_tex_id = -1;
}

#define EMIT(a, b) { Gfx *_g = g->gdl++; _g->w0 = (a); _g->w1 = (b); }
#define EMIT_DF(a, b) { Gfx *_g = g_game_state_hi.gdl++; _g->w0 = (a); _g->w1 = (b); }
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
void t64rq_flush_display_lists(void) {
    GameStateGdl *g = &g_game_state;
    T64BucketMgrDraw *mgr = (T64BucketMgrDraw *)g_t64rq_bucket_mgr;
    GfxCameraState *g13 = &g_gfx_camera_state;
    s32 count;
    LightGroup *cur_lights = NULL;
    s32 cur_flip = 0;
    s32 lit_state;
    s32 prim_mode = 0;
    T64DrawNode *node;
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
        if (g13->fog_enabled != 0) {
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
            if (g13->unlit_mode != 0) {
                EMIT(0xFC6278C4, 0xFFF3FFFF);
            } else {
                EMIT(0xFC127E24, 0xFFFFF3F9);
            }
            if (g13->fog_enabled != 0) {
                EMIT(0xD9FFFFFF, 0x00220405);
                EMIT(0xE200001C, 0x00552230);
            } else {
                EMIT(0xD9FFFFFF, 0x00220404);
                EMIT(0xE200001C, 0x0F0A4000);
            }
        } else {
            if (g13->unlit_mode != 0) {
                EMIT(0xFC6278C4, 0xFFF3FFFF);
            } else {
                EMIT(0xFC127E24, 0xFFFFF3F9);
            }
            if (g13->fog_enabled != 0) {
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
            T64DrawBucket *bkt;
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
                T64DrawNode *rn = bkt->head;
                if (rn != NULL) {
                    s32 clamp;
                    u32 cmd_db02 = 0xDB020000;
                    T64TexHeader *tex;
                    s32 tex_cnt;
                    if (rn->flags & 2) {
                        clamp = 0;
                        if (((u32)g13 << 1) & 1U) { g13->unlit_mode = 1; }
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
                                    EMIT(0xFD100000, (u32)tex->data.ci4.tlut);
                                    EMIT(0xE8000000, 0);
                                    EMIT(0xF5000100 | ((t & 0xF) << 4), 0x07000000);
                                    EMIT(0xE6000000, 0);
                                    EMIT(0xF0000000, 0x0703C000);
                                    EMIT(0xE7000000, 0);
                                    EMIT(0xFD500000, (u32)tex->data.ci4.pixels);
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
                                    EMIT(0xFD100000, (u32)tex->data.ci8.tlut);
                                    EMIT(0xE8000000, 0);
                                    EMIT(0xF5000100, 0x07000000);
                                    EMIT(0xE6000000, 0);
                                    EMIT(0xF0000000, 0x073FC000);
                                    EMIT(0xE7000000, 0);
                                    EMIT(0xFD500000, (u32)tex->data.ci8.pixels);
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
                                    EMIT(0xFD700000, (u32)tex->data.pixels);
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
                                    EMIT(0xFD700000, (u32)tex->data.pixels);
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
                                    EMIT(0xFD180000, (u32)tex->data.pixels);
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
                                    EMIT(0xFD100000, (u32)tex->data.pixels);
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
                                    if (g13->unlit_mode != 0) {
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
                            if (g13->unlit_mode != 0) {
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
    if (((u32)pass << 1) & 1U) { g13->unlit_mode = pass; }
}

u32 t64rq_load_texture_set(u32 alloc_addr, u32 *out_tex_addrs, s32 **out_tex_handles, s32 table_offset, TexSetOutDims *out_dims) {
    u32 cur;
    u16 *p;
    u32 *out1;
    s32 *out2;
    u16 cnt1;
    u16 cnt2;
    s32 i, j, k;

    cur = (alloc_addr + 3) & ~3;
    if (table_offset < 0) {
        *out_tex_addrs = 0;
        *out_tex_handles = NULL;
        return cur;
    }
    p = &k_t64rq_tex_set_rom_id_table[table_offset];
    cnt1 = *p++;
    cnt2 = *p++;
    if (out_dims != NULL) {
        out_dims->tex_count = cnt1;
        out_dims->variant_count = cnt2;
    }
    if (cnt1 == 0) {
        *out_tex_addrs = 0;
        *out_tex_handles = NULL;
        return cur;
    }
    out1 = (u32 *)cur;
    *out_tex_addrs = cur;
    cur += cnt1 * cnt2 * 4;
    out2 = (s32 *)cur;
    *out_tex_handles = out2;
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

u32 t64rq_load_dual_texture_set(u32 alloc_addr, u32 *out_tex_addrs, s32 **out_tex_handles, s32 table_offset, TexSetOutDims *out_dims) {
    u32 cur;
    u16 *p;
    u16 *p2;
    u32 *out1;
    s32 *out2;
    u16 cnt;
    u16 typ;
    s32 i;

    cur = (alloc_addr + 3) & ~3;
    if (table_offset < 0) {
        *out_tex_addrs = 0;
        *out_tex_handles = NULL;
        return cur;
    }
    p = &k_t64rq_tex_set_rom_id_table[table_offset];
    cnt = *p++;
    typ = *p++;
    if (typ != 2) {
        return t64rq_load_texture_set(cur, out_tex_addrs, out_tex_handles, table_offset, out_dims);
    }
    if (out_dims != NULL) {
        out_dims->tex_count = cnt;
        out_dims->variant_count = typ;
    }
    if (cnt == 0) {
        *out_tex_addrs = 0;
        *out_tex_handles = NULL;
        return cur;
    }
    out1 = (u32 *)cur;
    *out_tex_addrs = cur;
    cur += cnt * 4;
    out2 = (s32 *)cur;
    *out_tex_handles = out2;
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

s32 t64rq_validate_mesh_tex_ids(MeshValidateObj *mesh_obj, s32 table_offset) {
    s32 max_v = 0;
    MeshModelData *p4c = mesh_obj->model_data;
    s32 n_grp = p4c->count;
    MeshGroupEntry *grp = p4c->groups;
    s32 hits = 0;
    s32 thresh;
    s32 n_sub;
    MeshSubElem *sub;

    if (table_offset < 0) {
        thresh = -1;
    } else {
        u16 *p = &k_t64rq_tex_set_rom_id_table[table_offset];
        thresh = *p;
    }
    while (1) {
        if (--n_grp == -1) {
            break;
        }
        sub = grp->items;
        n_sub = grp->count;
        while (1) {
            MeshMatInfo *ns;
            if (--n_sub == -1) {
                break;
            }
            ns = sub->mat_info;
            if (ns->tex_idx >= thresh) {
                hits++;
                ns->tex_idx = -1;
            }
            if (max_v < ns->tex_idx) {
                max_v = ns->tex_idx;
            }
            sub++;
        }
        grp++;
    }
    return hits;
}

void t64rq_bind_primary_tex_variant(T64TexVariantSrc *tex_src, T64TexVariantDst *tex_dst, s32 variant_idx) {
    if (variant_idx < tex_src->primary_variant_count) {
        tex_dst->tex_addr_tbl = tex_src->primary_tex_addrs + (variant_idx * tex_src->primary_tex_count * 4);
        tex_dst->tex_handle_tbl = tex_src->primary_tex_handles + (variant_idx * tex_src->primary_tex_count * 4);
    }
}

void t64rq_bind_secondary_tex_variant(T64TexVariantSrc *tex_src, T64TexVariantDst *tex_dst, s32 variant_idx) {
    if (variant_idx < tex_src->secondary_variant_count) {
        tex_dst->tex_addr_tbl = tex_src->secondary_tex_addrs + (variant_idx * tex_src->secondary_tex_count * 4);
        tex_dst->tex_handle_tbl = tex_src->secondary_tex_handles + (variant_idx * tex_src->secondary_tex_count * 4);
    }
}
