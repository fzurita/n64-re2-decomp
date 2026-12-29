/* game/world/t64_render_queue.c (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_debug.h"

/* T64 render queue pool, bucket, draw-flag, and texture-format constants */
#define T64RQ_MAX_BUCKETS                128
#define T64RQ_LAST_BUCKET_IDX            127
#define T64RQ_USED_MASK_WORDS            4
#define T64RQ_ACTIVE_BUCKET_COUNT        126
#define T64RQ_RENDER_PASS_COUNT          2
#define T64RQ_PART_FLAG_SKINNED_VTX      8
#define T64RQ_VTX_STRIDE                 16
#define T64RQ_PRIM_COLOR_CUSTOM_MAX_U    0xFFFFFFFEU
#define T64RQ_DRAW_FLAG_MIRROR_FLIP      0x01
#define T64RQ_DRAW_FLAG_WRAP_UV          0x02
#define T64RQ_DRAW_FLAG_POINT_FILTER     0x08
#define T64RQ_DRAW_FLAG_PRIM_COLOR       0x10
#define T64RQ_DRAW_FLAG_UNLIT_MASK       0x16
#define T64RQ_EYEBALL_TEX_ROM_ID         0x1835
#define T64RQ_VIEW_MTX_MIRROR_OFFSET     0x01A8
#define T64RQ_LIGHT_STRUCT_SIZE          0x10
#define T64RQ_NUMLIGHT_STRIDE            0x18
#define T64RQ_LIGHT_DMEM_BASE_OFF        6

#define T64_FMT_CI4_OPAQUE               1
#define T64_FMT_CI8_OPAQUE               2
#define T64_FMT_XLU_THRESHOLD            5
#define T64_FMT_RGBA32                   5
#define T64_FMT_IA4                      6
#define T64_FMT_CI4_XLU                  7
#define T64_FMT_CI8_XLU                  8
#define T64_FMT_IA8                      9

/* N64 F3DEX2 GBI opcodes and RDP/RSP state words */
#define GBI_CMD_TEXTURE_OFF_W0               0xD7000000
#define GBI_CMD_TEXTURE_T0_ON_W0             0xD7000002
#define GBI_CMD_TEXTURE_T1_ON_W0             0xD7000802
#define GBI_TEXTURE_SCALE_HALF_W1            0x80008000
#define GBI_CMD_POPMTX_W0                    0xD8380002
#define GBI_MTX_SIZE                         0x40
#define GBI_CMD_GEOMODE_CLR_BASE_W0          0xD9D0F9FA
#define GBI_CMD_GEOMODE_CLR_LIGHT_W0         0xD9FDFFFF
#define GBI_CMD_GEOMODE_CLR_CULL_BACK_W0     0xD9FFFBFF
#define GBI_CMD_GEOMODE_CLR_CULL_FRONT_W0    0xD9FFFDFF
#define GBI_CMD_GEOMODE_SET_W0               0xD9FFFFFF
#define GBI_GEOMODE_CULL_FRONT_W1            0x00000200
#define GBI_GEOMODE_CULL_BACK_W1             0x00000400
#define GBI_GEOMODE_LIGHTING_W1              0x00020000
#define GBI_GEOMODE_SHADE_ZBUF_W1            0x00220404
#define GBI_GEOMODE_SHADE_ZBUF_FOG_W1        0x00220405
#define GBI_CMD_MTX_MODEL_PUSH_W0            0xDA380000
#define GBI_CMD_MTX_PROJ_MUL_W0              0xDA380005
#define GBI_CMD_MTX_PROJ_LOAD_W0             0xDA380007
#define GBI_CMD_MW_NUMLIGHT_W0               0xDB020000
#define GBI_CMD_MW_CLIP_RNX_W0               0xDB040004
#define GBI_CMD_MW_CLIP_RNY_W0               0xDB04000C
#define GBI_CMD_MW_CLIP_RPX_W0               0xDB040014
#define GBI_CMD_MW_CLIP_RPY_W0               0xDB04001C
#define GBI_CLIP_RATIO_POS                   6
#define GBI_CLIP_RATIO_NEG                   0xFFFA
#define GBI_CMD_MW_SEG2_W0                   0xDB060008
#define GBI_CMD_MOVEMEM_LIGHT_BASE_W0        0xDC08000A
#define GBI_CMD_MOVEMEM_LIGHT1_W0            0xDC08060A
#define GBI_CMD_MOVEMEM_LIGHT2_W0            0xDC08090A
#define GBI_CMD_DL_PUSH_W0                   0xDE000000
#define GBI_CMD_SETOTHERMODE_L_RM_W0         0xE200001C
#define GBI_CMD_SETOTHERMODE_L_ALPHACOMP_W0  0xE2001E01
#define GBI_RM_OPA_SURF_W1                   0x0F0A4000
#define GBI_RM_FOG_OPA_W1                    0x00552230
#define GBI_RM_XLU_SURF_W1                   0x00404A70
#define GBI_RM_2CYC_DUAL_TEX_W1              0x0C192230
#define GBI_CMD_SETOTHERMODE_H_CYCLETYPE_W0  0xE3000A01
#define GBI_CMD_SETOTHERMODE_H_TEXTPERSP_W0  0xE3000C00
#define GBI_CMD_SETOTHERMODE_H_TEXTDETAIL_W0 0xE3000D01
#define GBI_CMD_SETOTHERMODE_H_TEXTLOD_W0    0xE3000F00
#define GBI_CMD_SETOTHERMODE_H_TEXTLUT_W0    0xE3001001
#define GBI_CMD_SETOTHERMODE_H_TEXTFILT_W0   0xE3001201
#define GBI_CMD_SETOTHERMODE_H_TEXTCONV_W0   0xE3001402
#define GBI_CYCLE_2CYCLE_W1                  0x00100000
#define GBI_TEXTPERSP_ON_W1                  0x00080000
#define GBI_TEXTLUT_RGBA16_W1                0x00008000
#define GBI_TEXTFILT_BILERP_W1               0x00002000
#define GBI_TEXTCONV_FILT_W1                 0x00000C00
#define GBI_CMD_RDPLOADSYNC_W0               0xE6000000
#define GBI_CMD_RDPPIPESYNC_W0               0xE7000000
#define GBI_CMD_RDPTILESYNC_W0               0xE8000000
#define GBI_CMD_LOADTLUT_W0                  0xF0000000
#define GBI_LOADTLUT_CI4_W1                  0x0703C000
#define GBI_LOADTLUT_CI8_W1                  0x073FC000
#define GBI_CMD_SETTILESIZE_W0               0xF2000000
#define GBI_CMD_LOADBLOCK_W0                 0xF3000000
#define GBI_CMD_SETTILE_TLUT_W0              0xF5000100
#define GBI_CMD_SETTILE_RGBA16_W0            0xF5100000
#define GBI_CMD_SETTILE_RGBA32_W0            0xF5180000
#define GBI_CMD_SETTILE_CI4_W0               0xF5400000
#define GBI_CMD_SETTILE_CI8_W0               0xF5480000
#define GBI_CMD_SETTILE_CI_LOAD_W0           0xF5500000
#define GBI_CMD_SETTILE_IA4_W0               0xF5600000
#define GBI_CMD_SETTILE_IA8_W0               0xF5680000
#define GBI_CMD_SETTILE_IA_LOAD_W0           0xF5700000
#define GBI_TILE_LOAD_W1                     0x07000000
#define GBI_TMEM_MASK                        0x01FF
#define GBI_LOADBLOCK_MAX_TEXELS             0x07FF
#define GBI_LOADBLOCK_DXT_ONE                0x0800
#define GBI_LOADBLOCK_TEXELS_PER_WORD_4B     16
#define GBI_COORD_12BIT_MASK                 0x0FFF
#define GBI_CMD_SETPRIMCOLOR_W0              0xFA000000
#define GBI_CMD_SETPRIMCOLOR_MINLOD_W0       0xFA0000FF
#define GBI_PRIMCOLOR_WHITE_W1               0xFFFFFFFF
#define GBI_CMD_SETENVCOLOR_W0               0xFB000000
#define GBI_CMD_SETCOMBINE_FLAT_W0           0xFC327E64
#define GBI_COMBINE_FLAT_W1                  0x55FEFB7D
#define GBI_CMD_SETCOMBINE_MODULATE_W0       0xFC127E24
#define GBI_COMBINE_MODULATE_W1              0xFFFFF3F9
#define GBI_CMD_SETCOMBINE_UNLIT_W0          0xFC6278C4
#define GBI_COMBINE_UNLIT_W1                 0xFFF3FFFF
#define GBI_CMD_SETCOMBINE_DUALTEX_W0        0xFC177E04
#define GBI_COMBINE_DUALTEX_W1               0x2FFD7FF9
#define GBI_CMD_SETCOMBINE_SHADEPRIM_W0      0xFC11FE23
#define GBI_CMD_SETTIMG_RGBA16_W0            0xFD100000
#define GBI_CMD_SETTIMG_RGBA32_W0            0xFD180000
#define GBI_CMD_SETTIMG_CI_W0                0xFD500000
#define GBI_CMD_SETTIMG_IA_W0                0xFD700000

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
    F5_PTR_CELL(u8) list0;
    F5_PTR_CELL(u8) list1;
} SkinnedMeshPartList;
typedef struct SkinnedPartObj {
    s32 flags;
    u8 pad_04[0x64];
    u8 mtx_data[0x44];
    F5_PTR_CELL(s32) tex_handle_tbl;
    u8 pad_b0[0x18];
    F5_PTR_CELL(SkinnedMeshPartList) part_list;
    s32 prim_color;
} SkinnedPartObj;
typedef struct SkinnedRenderCtx {
    u8 pad_00[0x48];
    s32 vtx_seg_base;
} SkinnedRenderCtx;
typedef struct T64SkinnedBucket {
    s32 key;
    s32 pad_04;
    F5_PTR_CELL(struct T64SkinnedNode) head;
    s32 pad_0c;
} T64SkinnedBucket;
typedef struct T64SkinnedNode {
    F5_PTR_CELL(void) sub_elem;
    F5_PTR_CELL(struct T64SkinnedNode) next;
    F5_PTR_CELL(SkinnedRenderCtx) light_ctx;
    F5_PTR_CELL(void) mtx_ptr;
    s32 seg6_addr;
    s32 draw_flags;
    F5_PTR_CELL(void) sort_key;
} T64SkinnedNode;
typedef struct {
    u8 pad0[8];
    s32 tex_idx;
} MeshMatInfo;
typedef struct SkinnedSubElem {
    u8 pad_00[8];
    F5_PTR_CELL(MeshMatInfo) mat_ptr;
    s16 vtx_off_idx;
} SkinnedSubElem;
typedef struct T64BucketMgrSkinned {
    u8 pad_00[8];
    s32 node_count;
    u8 pad_0c[0x18];
    T64SkinnedBucket buckets[128];
} T64BucketMgrSkinned;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(MeshMatInfo) mat_info;
    u8 padC[4];
} MeshSubElem;
typedef struct {
    s32 count;
    F5_PTR_CELL(MeshSubElem) items;
} MeshGroupHdr;
typedef struct {
    u8 pad0[0x44];
    F5_PTR_CELL(s32) tex_handle_tbl;
    u8 pad48[0x18];
    F5_PTR_CELL(MeshGroupHdr) group_hdr;
    s32 prim_color;
} StaticModelObj;
typedef struct T64StaticNode {
    F5_PTR_CELL(MeshSubElem) sub_elem;
    F5_PTR_CELL(struct T64StaticNode) next;
    F5_PTR_CELL(StaticModelObj) light_ctx;
    F5_PTR_CELL(StaticModelObj) model_obj;
    s32 seg6_addr;
    s32 draw_flags;
    s32 sort_key;
} T64StaticNode;
typedef struct {
    u8 pad0[8];
    F5_PTR_CELL(T64StaticNode) head;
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
    F5_PTR_CELL(Gfx) gdl;
} GameStateGdl;
typedef struct {
    u8 pad0[0x200];
    F5_PTR_CELL(Gfx) gdl;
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
    F5_PTR_CELL(MatColor) col;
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
    F5_PTR_CELL(T64DrawSubElem) sub;
    F5_PTR_CELL(struct T64DrawNode) next;
    F5_PTR_CELL(LightGroup) lights;
    F5_PTR_CELL(T64DrawObj) obj;
    u32 seg6;
    u32 flags;
    s32 sort_key;
} T64DrawNode;
typedef struct {
    u32 key;
    F5_PTR_CELL(T64TexHeader) tex0;
    F5_PTR_CELL(T64DrawNode) head;
    F5_PTR_CELL(T64TexHeader) tex1;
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
    F5_PTR_CELL(MeshSubElem) items;
    u8 pad8[8];
} MeshGroupEntry;
typedef struct {
    u8 pad0[4];
    s32 count;
    F5_PTR_CELL(MeshGroupEntry) groups;
} MeshModelData;
typedef struct {
    u8 pad0[0x4C];
    F5_PTR_CELL(MeshModelData) model_data;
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
extern s32 rom_archive_load_entry(s32, void *, s32, void *);

void t64rq_init_bucket_pool(void) {
    s32 i;

    for (i = 0; i < T64RQ_MAX_BUCKETS; i++) {
        ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->buckets[i].key = 0;
        ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->buckets[i].next_free = i + 1;
        ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->buckets[i].head = 0;
    }
    ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->buckets[0].next_free = 0;
    ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->used_mask[0] = 1;
    for (i = 1; i < T64RQ_USED_MASK_WORDS; i++) {
        ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->used_mask[i] = 0;
    }
    ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->active_count = 0;
    ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->buckets[T64RQ_LAST_BUCKET_IDX].next_free = 0;
    ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->gen_counter = 0;
    ((T64BucketMgrInit *)g_t64rq_bucket_mgr)->free_head = 1;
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
    ((T64BucketMgrSingle *)g_t64rq_bucket_mgr)->used_mask[idx >> 5] |= 1 << (idx & BIT_MASK_5);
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
    ((T64BucketMgrDual *)g_t64rq_bucket_mgr)->used_mask[idx >> 5] |= 1 << (idx & BIT_MASK_5);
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

    idx = tex_handle & BIT_MASK_7;
    base = (T64BucketMgrUnreg *)g_t64rq_bucket_mgr;
    item = get_item(base, idx);
    if (item->key == tex_handle) {
        base->used_mask[idx >> 5] &= ~(1 << (item->key & BIT_MASK_5));
        sr = os_disable_interrupts();
        item->tex0 = base->free_head;
        base->free_head = idx;
        base->active_count -= 1;
        os_enable_interrupts(sr);
    }
}

void t64rq_unregister_tex_range(void *addr_start, void *addr_end, const void *tag) {
    T64BucketMgrRange *g = (T64BucketMgrRange *)g_t64rq_bucket_mgr;
    T64TexBucketRange *p = g->buckets;
    T64TexBucketRange *first = NULL;
    s32 head = -1;
    s32 i = 0;

    do {
        if (g->used_mask[i >> 5] & (1 << (i & BIT_MASK_5))) {
            u32 v = p->tex0;
            if (v >= F5_PTR_ADDR(addr_start) && v < F5_PTR_ADDR(addr_end)) {
                p->tex0 = head;
                head = i;
                p->key |= BYTE_MASK;
                g->used_mask[i >> 5] &= ~(1 << (i & BIT_MASK_5));
                if (first == NULL) {
                    first = p;
                }
                ((T64BucketMgrRange *)g_t64rq_bucket_mgr)->active_count--;
            }
        }
        i++;
        p++;
    } while (i < T64RQ_MAX_BUCKETS);
    if (head >= 0) {
        s32 irq = os_disable_interrupts();
        first->tex0 = g->free_head;
        g->free_head = head;
        os_enable_interrupts(irq);
    }
}

void t64rq_enqueue_skinned_part(SkinnedPartObj *part_obj, SkinnedRenderCtx *render_ctx, void *sort_key) {
    T64BucketMgrSkinned *g = (T64BucketMgrSkinned *)g_t64rq_bucket_mgr;
    SkinnedMeshPartList *sub = F5_PTR_GET(part_obj->part_list, SkinnedMeshPartList);
    s32 count = sub->count;
    SkinnedSubElem *elem;
    T64SkinnedBucket *bucket;
    T64SkinnedNode *node;

    if ((part_obj->flags & T64RQ_PART_FLAG_SKINNED_VTX) && (F5_PTR_GET(sub->list1, u8) != NULL) && (render_ctx->vtx_seg_base != 0)) {
        elem = (SkinnedSubElem *)F5_PTR_GET(sub->list1, u8);
    } else {
        elem = (SkinnedSubElem *)F5_PTR_GET(F5_PTR_GET(part_obj->part_list, SkinnedMeshPartList)->list0, u8);
    }
    while (1) {
        s32 idx;
        if (--count == -1) {
            break;
        }
        idx = F5_PTR_GET(elem->mat_ptr, MeshMatInfo)->tex_idx;
        bucket = &g->buckets[0];
        if (idx >= 0) {
            s32 *tbl = F5_PTR_GET(part_obj->tex_handle_tbl, s32);
            if (tbl != NULL) {
                s32 key = tbl[idx];
                bucket = &g->buckets[key & BIT_MASK_7];
                if (key != bucket->key) {
                    RE2_BREAK0();
                }
            }
        }
        node = &((T64SkinnedNode *)g_t64rq_render_node_pool)[g->node_count++];
        F5_PTR_SET(node->next, struct T64SkinnedNode, F5_PTR_GET(bucket->head, struct T64SkinnedNode));
        F5_PTR_SET(bucket->head, struct T64SkinnedNode, node);
        F5_PTR_SET(node->sub_elem, void, elem);
        F5_PTR_SET(node->light_ctx, SkinnedRenderCtx, render_ctx);
        F5_PTR_SET(node->mtx_ptr, void, part_obj->mtx_data);
        if ((part_obj->flags & T64RQ_PART_FLAG_SKINNED_VTX) && (F5_PTR_GET(F5_PTR_GET(part_obj->part_list, SkinnedMeshPartList)->list1, u8) != NULL) && (render_ctx->vtx_seg_base != 0)) {
            node->seg6_addr = render_ctx->vtx_seg_base + (elem->vtx_off_idx * T64RQ_VTX_STRIDE);
        } else {
            node->seg6_addr = 0;
        }
        if ((u32)(part_obj->prim_color - 1) < T64RQ_PRIM_COLOR_CUSTOM_MAX_U) {
            node->draw_flags = g_t64rq_cur_draw_flags | T64RQ_DRAW_FLAG_PRIM_COLOR;
        } else {
            node->draw_flags = g_t64rq_cur_draw_flags;
        }
        F5_PTR_SET(node->sort_key, void, sort_key);
        elem++;
    }
}

void t64rq_enqueue_static_model(StaticModelObj *model_obj) {
    T64BucketMgrStatic *mgr = (T64BucketMgrStatic *)g_t64rq_bucket_mgr;
    s32 flag0 = g_t64rq_cur_draw_flags;
    MeshGroupHdr *hdr = F5_PTR_GET(model_obj->group_hdr, MeshGroupHdr);
    s32 flag1 = flag0 | T64RQ_DRAW_FLAG_PRIM_COLOR;
    s32 n = hdr->count;
    MeshSubElem *sub = F5_PTR_GET(hdr->items, MeshSubElem);

    while (1) {
        s32 idx;
        T64StaticBucket *bkt;
        T64StaticNode *node;

        if (--n == -1) {
            break;
        }
        idx = F5_PTR_GET(sub->mat_info, MeshMatInfo)->tex_idx;
        bkt = &mgr->buckets[0];
        if (idx >= 0 && F5_PTR_GET(model_obj->tex_handle_tbl, s32) != NULL) {
            bkt = &mgr->buckets[F5_PTR_GET(model_obj->tex_handle_tbl, s32)[idx] & BIT_MASK_7];
        }
        node = &((T64StaticNode *)g_t64rq_render_node_pool)[mgr->node_count++];
        F5_PTR_SET(node->next, struct T64StaticNode, F5_PTR_GET(bkt->head, T64StaticNode));
        F5_PTR_SET(bkt->head, T64StaticNode, node);
        F5_PTR_SET(node->sub_elem, MeshSubElem, sub);
        F5_PTR_SET(node->light_ctx, StaticModelObj, model_obj);
        F5_PTR_SET(node->model_obj, StaticModelObj, model_obj);
        node->seg6_addr = 0;
        if ((u32)(model_obj->prim_color - 1) < T64RQ_PRIM_COLOR_CUSTOM_MAX_U) {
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

    g_t64rq_render_pass_count = T64RQ_RENDER_PASS_COUNT;
    ((T64BucketMgrClear *)g_t64rq_bucket_mgr)->node_count = 0;
    bucket = ((T64BucketMgrClear *)g_t64rq_bucket_mgr)->buckets;
    remaining = T64RQ_LAST_BUCKET_IDX;
    do {
        bucket->head = 0;
        remaining -= 1;
        bucket += 1;
    } while (remaining != -1);
    g_t64rq_cur_draw_flags = 0;
    g_t64rq_cached_tex_id = -1;
}

#define EMIT(a, b) { Gfx *_g = F5_PTR_POSTINC(g->gdl, Gfx); _g->w0 = (a); _g->w1 = (b); }
#define EMIT_DF(a, b) { Gfx *_g = F5_PTR_POSTINC(g_game_state_hi.gdl, Gfx); _g->w0 = (a); _g->w1 = (b); }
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

    node = F5_PTR_GET(mgr->buckets[0].head, T64DrawNode);
    EMIT(GBI_CMD_MW_NUMLIGHT_W0, T64RQ_NUMLIGHT_STRIDE);
    EMIT(GBI_CMD_MOVEMEM_LIGHT1_W0, F5_PTR_ADDR(&k_t64rq_default_light_ambient[2]));
    EMIT(GBI_CMD_MOVEMEM_LIGHT2_W0, F5_PTR_ADDR(&k_t64rq_default_light_ambient[0]));
    EMIT(GBI_CMD_MW_CLIP_RNX_W0, GBI_CLIP_RATIO_POS);
    EMIT(GBI_CMD_MW_CLIP_RNY_W0, GBI_CLIP_RATIO_POS);
    EMIT(GBI_CMD_MW_CLIP_RPX_W0, GBI_CLIP_RATIO_NEG);
    EMIT(GBI_CMD_MW_CLIP_RPY_W0, GBI_CLIP_RATIO_NEG);

    if (node != NULL) {
        EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
        EMIT(GBI_CMD_GEOMODE_CLR_BASE_W0, 0);
        EMIT(GBI_CMD_TEXTURE_OFF_W0, 0);
        EMIT(GBI_CMD_SETCOMBINE_FLAT_W0, GBI_COMBINE_FLAT_W1);
        EMIT(GBI_CMD_GEOMODE_CLR_BASE_W0, 0);
        if (g13->fog_enabled != 0) {
            EMIT(GBI_CMD_GEOMODE_SET_W0, GBI_GEOMODE_SHADE_ZBUF_FOG_W1);
            EMIT(GBI_CMD_SETOTHERMODE_L_RM_W0, GBI_RM_FOG_OPA_W1);
        } else {
            EMIT(GBI_CMD_GEOMODE_SET_W0, GBI_GEOMODE_SHADE_ZBUF_W1);
            EMIT(GBI_CMD_SETOTHERMODE_L_RM_W0, GBI_RM_OPA_SURF_W1);
        }
        EMIT(GBI_CMD_SETOTHERMODE_H_CYCLETYPE_W0, 0);

        while (1) {
            MatColor *col;
            if (node == NULL) {
                break;
            }
            col = F5_PTR_GET(F5_PTR_GET(node->sub, T64DrawSubElem)->col, MatColor);
            EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
            if (F5_PTR_GET(node->lights, LightGroup) != NULL && cur_lights != F5_PTR_GET(node->lights, LightGroup)) {
                LightGroup *lg = F5_PTR_GET(node->lights, LightGroup);
                s32 n = lg->num_lights;
                s32 i = 1;
                u8 *lp = lg->lights[0];
                s32 off = T64RQ_LIGHT_DMEM_BASE_OFF;
                while (1) {
                    if (i > n) {
                        break;
                    }
                    EMIT(GBI_CMD_MOVEMEM_LIGHT_BASE_W0 | ((off & BYTE_MASK) << 8), F5_PTR_ADDR(lp));
                    lp += T64RQ_LIGHT_STRUCT_SIZE;
                    off += 3;
                    i++;
                }
                EMIT(GBI_CMD_MOVEMEM_LIGHT_BASE_W0 | ((((n + 1) * 3 + 3) & BYTE_MASK) << 8), F5_PTR_ADDR(lg));
                cur_lights = F5_PTR_GET(node->lights, LightGroup);
                EMIT(GBI_CMD_MW_NUMLIGHT_W0, n * T64RQ_NUMLIGHT_STRIDE);
            }
            EMIT(GBI_CMD_SETPRIMCOLOR_W0, (col->r << 24) | (col->g << 16) | (col->b << 8) | col->a);
            EMIT(GBI_CMD_SETENVCOLOR_W0, (col->er << 24) | (col->eg << 16) | (col->eb << 8) | col->ea);
            EMIT(GBI_CMD_MTX_MODEL_PUSH_W0, F5_PTR_ADDR(F5_PTR_GET(node->obj, T64DrawObj)->mtx));
            if (node->seg6 != 0) {
                EMIT(GBI_CMD_MW_SEG2_W0, node->seg6);
            } else {
                EMIT(GBI_CMD_MW_SEG2_W0, F5_PTR_GET(node->sub, T64DrawSubElem)->seg_addr);
            }
            EMIT(GBI_CMD_DL_PUSH_W0, F5_PTR_GET(node->sub, T64DrawSubElem)->dl_addr);
            EMIT(GBI_CMD_POPMTX_W0, GBI_MTX_SIZE);
            node = F5_PTR_GET(node->next, T64DrawNode);
        }
    }

    EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
    EMIT(GBI_CMD_TEXTURE_T0_ON_W0, GBI_TEXTURE_SCALE_HALF_W1);
    EMIT(GBI_CMD_SETOTHERMODE_H_TEXTPERSP_W0, GBI_TEXTPERSP_ON_W1);
    EMIT(GBI_CMD_SETOTHERMODE_L_ALPHACOMP_W0, 0);
    EMIT(GBI_CMD_SETOTHERMODE_H_TEXTFILT_W0, GBI_TEXTFILT_BILERP_W1);
    EMIT(GBI_CMD_SETOTHERMODE_H_TEXTDETAIL_W0, 0);
    EMIT(GBI_CMD_SETOTHERMODE_H_TEXTCONV_W0, GBI_TEXTCONV_FILT_W1);
    EMIT(GBI_CMD_SETOTHERMODE_H_TEXTLOD_W0, 0);
    EMIT(GBI_CMD_SETCOMBINE_MODULATE_W0, GBI_COMBINE_MODULATE_W1);
    EMIT(GBI_CMD_SETOTHERMODE_H_CYCLETYPE_W0, 0);

    pass = 0;
    while (1) {
        if (pass >= T64RQ_RENDER_PASS_COUNT) {
            break;
        }

        EMIT(GBI_CMD_GEOMODE_CLR_BASE_W0, 0);
        if (pass == 0) {
            if (g13->unlit_mode != 0) {
                EMIT(GBI_CMD_SETCOMBINE_UNLIT_W0, GBI_COMBINE_UNLIT_W1);
            } else {
                EMIT(GBI_CMD_SETCOMBINE_MODULATE_W0, GBI_COMBINE_MODULATE_W1);
            }
            if (g13->fog_enabled != 0) {
                EMIT(GBI_CMD_GEOMODE_SET_W0, GBI_GEOMODE_SHADE_ZBUF_FOG_W1);
                EMIT(GBI_CMD_SETOTHERMODE_L_RM_W0, GBI_RM_FOG_OPA_W1);
            } else {
                EMIT(GBI_CMD_GEOMODE_SET_W0, GBI_GEOMODE_SHADE_ZBUF_W1);
                EMIT(GBI_CMD_SETOTHERMODE_L_RM_W0, GBI_RM_OPA_SURF_W1);
            }
        } else {
            if (g13->unlit_mode != 0) {
                EMIT(GBI_CMD_SETCOMBINE_UNLIT_W0, GBI_COMBINE_UNLIT_W1);
            } else {
                EMIT(GBI_CMD_SETCOMBINE_MODULATE_W0, GBI_COMBINE_MODULATE_W1);
            }
            if (g13->fog_enabled != 0) {
                EMIT(GBI_CMD_GEOMODE_SET_W0, GBI_GEOMODE_SHADE_ZBUF_FOG_W1);
            } else {
                EMIT(GBI_CMD_GEOMODE_SET_W0, GBI_GEOMODE_SHADE_ZBUF_W1);
            }
        }

        lit_state = 1;
        {
            u32 *mask_ptr;
            u32 cur_mask;
            u32 bit;
            T64DrawBucket *bkt;
            count = T64RQ_ACTIVE_BUCKET_COUNT;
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
                T64DrawNode *rn = F5_PTR_GET(bkt->head, T64DrawNode);
                if (rn != NULL) {
                    s32 clamp;
                    u32 cmd_numlight = GBI_CMD_MW_NUMLIGHT_W0;
                    T64TexHeader *tex;
                    s32 tex_cnt;
                    if (rn->flags & T64RQ_DRAW_FLAG_WRAP_UV) {
                        clamp = 0;
                        if ((F5_PTR_ADDR(g13) << 1) & 1U) { g13->unlit_mode = 1; }
                    } else {
                        clamp = 2;
                    }
                    if (pass == 1) {
                        EMIT(GBI_CMD_SETOTHERMODE_L_RM_W0, GBI_RM_XLU_SURF_W1);
                    }
                    if (rn->flags & T64RQ_DRAW_FLAG_POINT_FILTER) {
                        EMIT(GBI_CMD_SETOTHERMODE_H_TEXTFILT_W0, 0);
                    } else {
                        EMIT(GBI_CMD_SETOTHERMODE_H_TEXTFILT_W0, GBI_TEXTFILT_BILERP_W1);
                    }
                    tex = F5_PTR_GET(bkt->tex0, T64TexHeader);
                    tex_cnt = 0;
                    if ((pass == 0 && tex->fmt < T64_FMT_XLU_THRESHOLD) || (pass == 1 && tex->fmt >= T64_FMT_XLU_THRESHOLD)) {
                        s32 t = 0;
                        while (1) {
                            s32 tmem;
                            if (t >= 2) {
                                break;
                            }
                            tmem = t << 7;
                            tex = (t != 0) ? F5_PTR_GET(bkt->tex1, T64TexHeader) : F5_PTR_GET(bkt->tex0, T64TexHeader);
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
                                EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
                                if (tex->fmt == T64_FMT_CI4_OPAQUE || tex->fmt == T64_FMT_CI4_XLU) {
                                    EMIT(GBI_CMD_SETOTHERMODE_H_TEXTLUT_W0, GBI_TEXTLUT_RGBA16_W1);
                                    EMIT(GBI_CMD_SETTIMG_RGBA16_W0, F5_PTR_ADDR(tex->data.ci4.tlut));
                                    EMIT(GBI_CMD_RDPTILESYNC_W0, 0);
                                    EMIT(GBI_CMD_SETTILE_TLUT_W0 | ((t & BIT_MASK_4) << 4), GBI_TILE_LOAD_W1);
                                    EMIT(GBI_CMD_RDPLOADSYNC_W0, 0);
                                    EMIT(GBI_CMD_LOADTLUT_W0, GBI_LOADTLUT_CI4_W1);
                                    EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
                                    EMIT(GBI_CMD_SETTIMG_CI_W0, F5_PTR_ADDR(tex->data.ci4.pixels));
                                    EMIT(GBI_CMD_SETTILE_CI_LOAD_W0 | (tmem & GBI_TMEM_MASK),
                                         GBI_TILE_LOAD_W1 | ((clamp & 3) << 18) | ((mask_t & BIT_MASK_4) << 14) |
                                         (((8 - mask_t) & BIT_MASK_4) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & BIT_MASK_4) << 4) | ((8 - mask_s) & BIT_MASK_4));
                                    EMIT(GBI_CMD_RDPLOADSYNC_W0, 0);
                                    EMIT(GBI_CMD_LOADBLOCK_W0,
                                         ((MIN((((s32)(tex->w * tex->h) + 3) >> 2) - 1, GBI_LOADBLOCK_MAX_TEXELS) & GBI_COORD_12BIT_MASK) << 12) |
                                         GBI_TILE_LOAD_W1 |
                                         (((GBI_LOADBLOCK_DXT_ONE + MAX(1, (s32)tex->w / GBI_LOADBLOCK_TEXELS_PER_WORD_4B) - 1) / MAX(1, (s32)tex->w / GBI_LOADBLOCK_TEXELS_PER_WORD_4B)) & GBI_COORD_12BIT_MASK));
                                    EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
                                    EMIT(GBI_CMD_SETTILE_CI4_W0 | ((((s32)(((u32)tex->w >> 1) + 7) >> 3) & GBI_TMEM_MASK) << 9) | (tmem & GBI_TMEM_MASK),
                                         ((t & 7) << 24) | ((t & BIT_MASK_4) << 20) | ((clamp & 3) << 18) | ((mask_t & BIT_MASK_4) << 14) |
                                         (((8 - mask_t) & BIT_MASK_4) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & BIT_MASK_4) << 4) | ((8 - mask_s) & BIT_MASK_4));
                                    EMIT(GBI_CMD_SETTILESIZE_W0, ((t & 7) << 24) | ((((tex->w - 1) * 4) & GBI_COORD_12BIT_MASK) << 12) | (((tex->h - 1) * 4) & GBI_COORD_12BIT_MASK));
                                } else if (tex->fmt == T64_FMT_CI8_OPAQUE || tex->fmt == T64_FMT_CI8_XLU) {
                                    EMIT(GBI_CMD_SETOTHERMODE_H_TEXTLUT_W0, GBI_TEXTLUT_RGBA16_W1);
                                    EMIT(GBI_CMD_SETTIMG_RGBA16_W0, F5_PTR_ADDR(tex->data.ci8.tlut));
                                    EMIT(GBI_CMD_RDPTILESYNC_W0, 0);
                                    EMIT(GBI_CMD_SETTILE_TLUT_W0, GBI_TILE_LOAD_W1);
                                    EMIT(GBI_CMD_RDPLOADSYNC_W0, 0);
                                    EMIT(GBI_CMD_LOADTLUT_W0, GBI_LOADTLUT_CI8_W1);
                                    EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
                                    EMIT(GBI_CMD_SETTIMG_CI_W0, F5_PTR_ADDR(tex->data.ci8.pixels));
                                    EMIT(GBI_CMD_SETTILE_CI_LOAD_W0 | (tmem & GBI_TMEM_MASK),
                                         GBI_TILE_LOAD_W1 | ((clamp & 3) << 18) | ((mask_t & BIT_MASK_4) << 14) |
                                         (((8 - mask_t) & BIT_MASK_4) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & BIT_MASK_4) << 4) | ((8 - mask_s) & BIT_MASK_4));
                                    EMIT(GBI_CMD_RDPLOADSYNC_W0, 0);
                                    EMIT(GBI_CMD_LOADBLOCK_W0,
                                         ((MIN((((s32)(tex->w * tex->h) + 1) >> 1) - 1, GBI_LOADBLOCK_MAX_TEXELS) & GBI_COORD_12BIT_MASK) << 12) |
                                         GBI_TILE_LOAD_W1 |
                                         (((GBI_LOADBLOCK_DXT_ONE + MAX(1, (s32)tex->w / 8) - 1) / MAX(1, (s32)tex->w / 8)) & GBI_COORD_12BIT_MASK));
                                    EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
                                    EMIT(GBI_CMD_SETTILE_CI8_W0 | ((((s32)((u32)tex->w + 7) >> 3) & GBI_TMEM_MASK) << 9) | (tmem & GBI_TMEM_MASK),
                                         ((t & 7) << 24) | ((clamp & 3) << 18) | ((mask_t & BIT_MASK_4) << 14) |
                                         (((8 - mask_t) & BIT_MASK_4) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & BIT_MASK_4) << 4) | ((8 - mask_s) & BIT_MASK_4));
                                    EMIT(GBI_CMD_SETTILESIZE_W0, ((t & 7) << 24) | ((((tex->w - 1) * 4) & GBI_COORD_12BIT_MASK) << 12) | (((tex->h - 1) * 4) & GBI_COORD_12BIT_MASK));
                                } else if (tex->fmt == T64_FMT_IA4) {
                                    EMIT(GBI_CMD_SETOTHERMODE_H_TEXTLUT_W0, 0);
                                    EMIT(GBI_CMD_SETTIMG_IA_W0, F5_PTR_ADDR(tex->data.pixels));
                                    EMIT(GBI_CMD_SETTILE_IA_LOAD_W0 | (tmem & GBI_TMEM_MASK),
                                         GBI_TILE_LOAD_W1 | ((clamp & 3) << 18) | ((mask_t & BIT_MASK_4) << 14) |
                                         (((8 - mask_t) & BIT_MASK_4) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & BIT_MASK_4) << 4) | ((8 - mask_s) & BIT_MASK_4));
                                    EMIT(GBI_CMD_RDPLOADSYNC_W0, 0);
                                    EMIT(GBI_CMD_LOADBLOCK_W0,
                                         ((MIN((((s32)(tex->w * tex->h) + 3) >> 2) - 1, GBI_LOADBLOCK_MAX_TEXELS) & GBI_COORD_12BIT_MASK) << 12) |
                                         GBI_TILE_LOAD_W1 |
                                         (((GBI_LOADBLOCK_DXT_ONE + MAX(1, (s32)tex->w / GBI_LOADBLOCK_TEXELS_PER_WORD_4B) - 1) / MAX(1, (s32)tex->w / GBI_LOADBLOCK_TEXELS_PER_WORD_4B)) & GBI_COORD_12BIT_MASK));
                                    EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
                                    EMIT(GBI_CMD_SETTILE_IA4_W0 | ((((s32)(((u32)tex->w >> 1) + 7) >> 3) & GBI_TMEM_MASK) << 9) | (tmem & GBI_TMEM_MASK),
                                         ((t & 7) << 24) | ((clamp & 3) << 18) | ((mask_t & BIT_MASK_4) << 14) |
                                         (((8 - mask_t) & BIT_MASK_4) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & BIT_MASK_4) << 4) | ((8 - mask_s) & BIT_MASK_4));
                                    EMIT(GBI_CMD_SETTILESIZE_W0, ((t & 7) << 24) | ((((tex->w - 1) * 4) & GBI_COORD_12BIT_MASK) << 12) | (((tex->h - 1) * 4) & GBI_COORD_12BIT_MASK));
                                } else if (tex->fmt == T64_FMT_IA8) {
                                    EMIT(GBI_CMD_SETOTHERMODE_H_TEXTLUT_W0, 0);
                                    EMIT(GBI_CMD_SETTIMG_IA_W0, F5_PTR_ADDR(tex->data.pixels));
                                    EMIT(GBI_CMD_SETTILE_IA_LOAD_W0 | (tmem & GBI_TMEM_MASK),
                                         GBI_TILE_LOAD_W1 | ((clamp & 3) << 18) | ((mask_t & BIT_MASK_4) << 14) |
                                         (((8 - mask_t) & BIT_MASK_4) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & BIT_MASK_4) << 4) | ((8 - mask_s) & BIT_MASK_4));
                                    EMIT(GBI_CMD_RDPLOADSYNC_W0, 0);
                                    EMIT(GBI_CMD_LOADBLOCK_W0,
                                         ((MIN((((s32)(tex->w * tex->h) + 1) >> 1) - 1, GBI_LOADBLOCK_MAX_TEXELS) & GBI_COORD_12BIT_MASK) << 12) |
                                         GBI_TILE_LOAD_W1 |
                                         (((GBI_LOADBLOCK_DXT_ONE + MAX(1, (s32)tex->w / 8) - 1) / MAX(1, (s32)tex->w / 8)) & GBI_COORD_12BIT_MASK));
                                    EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
                                    EMIT(GBI_CMD_SETTILE_IA8_W0 | ((((s32)((u32)tex->w + 7) >> 3) & GBI_TMEM_MASK) << 9) | (tmem & GBI_TMEM_MASK),
                                         ((t & 7) << 24) | ((clamp & 3) << 18) | ((mask_t & BIT_MASK_4) << 14) |
                                         (((8 - mask_t) & BIT_MASK_4) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & BIT_MASK_4) << 4) | ((8 - mask_s) & BIT_MASK_4));
                                    EMIT(GBI_CMD_SETTILESIZE_W0, ((t & 7) << 24) | ((((tex->w - 1) * 4) & GBI_COORD_12BIT_MASK) << 12) | (((tex->h - 1) * 4) & GBI_COORD_12BIT_MASK));
                                } else if (tex->fmt == T64_FMT_RGBA32) {
                                    EMIT(GBI_CMD_SETOTHERMODE_H_TEXTLUT_W0, 0);
                                    EMIT(GBI_CMD_SETTIMG_RGBA32_W0, F5_PTR_ADDR(tex->data.pixels));
                                    EMIT(GBI_CMD_SETTILE_RGBA32_W0 | (tmem & GBI_TMEM_MASK),
                                         GBI_TILE_LOAD_W1 | ((clamp & 3) << 18) | ((mask_t & BIT_MASK_4) << 14) |
                                         (((8 - mask_t) & BIT_MASK_4) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & BIT_MASK_4) << 4) | ((8 - mask_s) & BIT_MASK_4));
                                    EMIT(GBI_CMD_RDPLOADSYNC_W0, 0);
                                    EMIT(GBI_CMD_LOADBLOCK_W0,
                                         ((MIN((s32)(tex->w * tex->h) - 1, GBI_LOADBLOCK_MAX_TEXELS) & GBI_COORD_12BIT_MASK) << 12) |
                                         GBI_TILE_LOAD_W1 |
                                         (((GBI_LOADBLOCK_DXT_ONE + MAX(1, ((s32)tex->w * 4) / 8) - 1) / MAX(1, ((s32)tex->w * 4) / 8)) & GBI_COORD_12BIT_MASK));
                                    EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
                                    EMIT(GBI_CMD_SETTILE_RGBA32_W0 | ((((tex->w * 2 + 7) >> 3) & GBI_TMEM_MASK) << 9) | (tmem & GBI_TMEM_MASK),
                                         ((t & 7) << 24) | ((clamp & 3) << 18) | ((mask_t & BIT_MASK_4) << 14) |
                                         (((8 - mask_t) & BIT_MASK_4) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & BIT_MASK_4) << 4) | ((8 - mask_s) & BIT_MASK_4));
                                    EMIT(GBI_CMD_SETTILESIZE_W0, ((t & 7) << 24) | ((((tex->w - 1) * 4) & GBI_COORD_12BIT_MASK) << 12) | (((tex->h - 1) * 4) & GBI_COORD_12BIT_MASK));
                                } else {
                                    EMIT(GBI_CMD_SETOTHERMODE_H_TEXTLUT_W0, 0);
                                    EMIT(GBI_CMD_SETTIMG_RGBA16_W0, F5_PTR_ADDR(tex->data.pixels));
                                    EMIT(GBI_CMD_SETTILE_RGBA16_W0 | (tmem & GBI_TMEM_MASK),
                                         GBI_TILE_LOAD_W1 | ((clamp & 3) << 18) | ((mask_t & BIT_MASK_4) << 14) |
                                         (((8 - mask_t) & BIT_MASK_4) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & BIT_MASK_4) << 4) | ((8 - mask_s) & BIT_MASK_4));
                                    EMIT(GBI_CMD_RDPLOADSYNC_W0, 0);
                                    EMIT(GBI_CMD_LOADBLOCK_W0,
                                         ((MIN((s32)(tex->w * tex->h) - 1, GBI_LOADBLOCK_MAX_TEXELS) & GBI_COORD_12BIT_MASK) << 12) |
                                         GBI_TILE_LOAD_W1 |
                                         (((GBI_LOADBLOCK_DXT_ONE + MAX(1, ((s32)tex->w * 2) / 8) - 1) / MAX(1, ((s32)tex->w * 2) / 8)) & GBI_COORD_12BIT_MASK));
                                    EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
                                    EMIT(GBI_CMD_SETTILE_RGBA16_W0 | ((((tex->w * 2 + 7) >> 3) & GBI_TMEM_MASK) << 9) | (tmem & GBI_TMEM_MASK),
                                         ((t & 7) << 24) | ((clamp & 3) << 18) | ((mask_t & BIT_MASK_4) << 14) |
                                         (((8 - mask_t) & BIT_MASK_4) << 10) | ((clamp & 3) << 8) |
                                         ((mask_s & BIT_MASK_4) << 4) | ((8 - mask_s) & BIT_MASK_4));
                                    EMIT(GBI_CMD_SETTILESIZE_W0, ((t & 7) << 24) | ((((tex->w - 1) * 4) & GBI_COORD_12BIT_MASK) << 12) | (((tex->h - 1) * 4) & GBI_COORD_12BIT_MASK));
                                }
                            }
                            t++;
                        }

                        if (tex_cnt == 2) {
                            EMIT(GBI_CMD_SETOTHERMODE_H_CYCLETYPE_W0, GBI_CYCLE_2CYCLE_W1);
                            EMIT(GBI_CMD_SETCOMBINE_DUALTEX_W0, GBI_COMBINE_DUALTEX_W1);
                            EMIT(GBI_CMD_SETOTHERMODE_L_RM_W0, GBI_RM_2CYC_DUAL_TEX_W1);
                            EMIT(GBI_CMD_TEXTURE_T1_ON_W0, GBI_TEXTURE_SCALE_HALF_W1);
                        }

                        {
                            while (1) {
                                s32 flip;
                                s32 lit;
                                if (rn == NULL) {
                                    break;
                                }
                                flip = rn->flags & T64RQ_DRAW_FLAG_MIRROR_FLIP;
                                if (cur_flip != flip) {
                                    cur_flip = flip;
                                    EMIT_DF(GBI_CMD_MTX_PROJ_LOAD_W0, F5_PTR_ADDR(g13->mtx_proj));
                                    if (cur_flip != 0) {
                                        EMIT_DF(GBI_CMD_GEOMODE_CLR_CULL_BACK_W0, 0);
                                        EMIT(GBI_CMD_GEOMODE_SET_W0, GBI_GEOMODE_CULL_FRONT_W1);
                                        EMIT_DF(GBI_CMD_MTX_PROJ_MUL_W0, F5_PTR_ADDR(g_gfx_mirror_view_mtx));
                                    } else {
                                        EMIT_DF(GBI_CMD_GEOMODE_CLR_CULL_FRONT_W0, 0);
                                        EMIT(GBI_CMD_GEOMODE_SET_W0, GBI_GEOMODE_CULL_BACK_W1);
                                        EMIT_DF(GBI_CMD_MTX_PROJ_MUL_W0, F5_PTR_ADDR(g_gfx_mirror_view_mtx) - T64RQ_VIEW_MTX_MIRROR_OFFSET);
                                    }
                                }
                            if (rn->flags & T64RQ_DRAW_FLAG_PRIM_COLOR) {
                                if (prim_mode != 3) {
                                    EMIT(GBI_CMD_SETPRIMCOLOR_MINLOD_W0, F5_PTR_GET(rn->obj, T64DrawObj)->prim_col);
                                }
                            } else if (tex_cnt == 2) {
                                if (prim_mode != 2) {
                                    EMIT(GBI_CMD_SETPRIMCOLOR_W0 | g_t64rq_dual_tex_prim_alpha,
                                         (g_t64rq_dual_tex_prim_alpha << 24) | (g_t64rq_dual_tex_prim_alpha << 16) | (g_t64rq_dual_tex_prim_alpha << 8) | g_t64rq_dual_tex_prim_alpha);
                                }
                            } else {
                                if (prim_mode != 1) {
                                    EMIT(GBI_CMD_SETPRIMCOLOR_MINLOD_W0, GBI_PRIMCOLOR_WHITE_W1);
                                }
                            }
                            lit = (rn->flags & T64RQ_DRAW_FLAG_UNLIT_MASK) == 0;
                            if (lit_state != lit) {
                                lit_state = lit;
                                if (lit != 0) {
                                    EMIT(GBI_CMD_GEOMODE_SET_W0, GBI_GEOMODE_LIGHTING_W1);
                                    if (g13->unlit_mode != 0) {
                                        EMIT(GBI_CMD_SETCOMBINE_UNLIT_W0, GBI_COMBINE_UNLIT_W1);
                                    } else {
                                        EMIT(GBI_CMD_SETCOMBINE_MODULATE_W0, GBI_COMBINE_MODULATE_W1);
                                    }
                                } else {
                                    EMIT(GBI_CMD_GEOMODE_CLR_LIGHT_W0, 0);
                                    EMIT(GBI_CMD_SETCOMBINE_SHADEPRIM_W0, GBI_COMBINE_MODULATE_W1);
                                }
                            }
                            EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
                            if (F5_PTR_GET(rn->lights, LightGroup) != NULL) {
                                if (cur_lights != F5_PTR_GET(rn->lights, LightGroup)) {
                                    LightGroup *lg = F5_PTR_GET(rn->lights, LightGroup);
                                    s32 n = lg->num_lights;
                                    s32 i = 1;
                                    u8 *lp = lg->lights[0];
                                    s32 off = T64RQ_LIGHT_DMEM_BASE_OFF;
                                    EMIT(cmd_numlight, n * T64RQ_NUMLIGHT_STRIDE);
                                    while (1) {
                                        if (i > n) {
                                            break;
                                        }
                                        EMIT(GBI_CMD_MOVEMEM_LIGHT_BASE_W0 | ((off & BYTE_MASK) << 8), F5_PTR_ADDR(lp));
                                        lp += T64RQ_LIGHT_STRUCT_SIZE;
                                        off += 3;
                                        i++;
                                    }
                                    EMIT(GBI_CMD_MOVEMEM_LIGHT_BASE_W0 | ((((n + 1) * 3 + 3) & BYTE_MASK) << 8), F5_PTR_ADDR(lg));
                                    EMIT(cmd_numlight, n * T64RQ_NUMLIGHT_STRIDE);
                                    cur_lights = F5_PTR_GET(rn->lights, LightGroup);
                                }
                            }
                            EMIT(GBI_CMD_MTX_MODEL_PUSH_W0, F5_PTR_ADDR(F5_PTR_GET(rn->obj, T64DrawObj)->mtx));
                            if (rn->seg6 != 0) {
                                EMIT(GBI_CMD_MW_SEG2_W0, rn->seg6);
                            } else {
                                EMIT(GBI_CMD_MW_SEG2_W0, F5_PTR_GET(rn->sub, T64DrawSubElem)->seg_addr);
                            }
                            EMIT(GBI_CMD_DL_PUSH_W0, F5_PTR_GET(rn->sub, T64DrawSubElem)->dl_addr);
                            EMIT(GBI_CMD_POPMTX_W0, GBI_MTX_SIZE);
                            rn = F5_PTR_GET(rn->next, T64DrawNode);
                            }
                        }

                        if (tex_cnt == 2) {
                            EMIT(GBI_CMD_RDPPIPESYNC_W0, 0);
                            EMIT(GBI_CMD_SETOTHERMODE_H_CYCLETYPE_W0, 0);
                            if (g13->unlit_mode != 0) {
                                EMIT(GBI_CMD_SETCOMBINE_UNLIT_W0, GBI_COMBINE_UNLIT_W1);
                            } else {
                                EMIT(GBI_CMD_SETCOMBINE_MODULATE_W0, GBI_COMBINE_MODULATE_W1);
                            }
                            EMIT(GBI_CMD_TEXTURE_T0_ON_W0, GBI_TEXTURE_SCALE_HALF_W1);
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

void *t64rq_load_texture_set(void *alloc_addr, u32 *out_tex_addrs, s32 **out_tex_handles, s32 table_offset, TexSetOutDims *out_dims) {
    u32 cur;
    u16 *p;
    u32 *out1;
    s32 *out2;
    u16 cnt1;
    u16 cnt2;
    s32 i, j, k;

    cur = (F5_PTR_ADDR(alloc_addr) + 3) & ~3;
    if (table_offset < 0) {
        *out_tex_addrs = 0;
        *out_tex_handles = NULL;
        return F5_PTR(void, cur);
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
        return F5_PTR(void, cur);
    }
    out1 = F5_PTR(u32, cur);
    *out_tex_addrs = cur;
    cur += cnt1 * cnt2 * 4;
    out2 = F5_PTR(s32, cur);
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
            if (id == T64RQ_EYEBALL_TEX_ROM_ID) {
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
            cur += rom_archive_load_entry(*p, F5_PTR(void, cur), 1, &k_tag_t64);
            *out2 = t64rq_register_tex_single(*out1);
        next:
            p++;
            out1++;
            out2++;
            i++;
        }
        j++;
    }
    return F5_PTR(void, (cur + 7) & ~7);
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
        return F5_PTR_ADDR(t64rq_load_texture_set(F5_PTR(void, cur), out_tex_addrs, out_tex_handles, table_offset, out_dims));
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
    out1 = F5_PTR(u32, cur);
    *out_tex_addrs = cur;
    cur += cnt * 4;
    out2 = F5_PTR(s32, cur);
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
            cur += rom_archive_load_entry(*p, F5_PTR(void, cur), 1, &k_tag_t64);
            *out2 = t64rq_register_tex_single(*out1);
        } else {
            u32 second;
            cur = (cur + 7) & ~7;
            *out1 = cur;
            cur += rom_archive_load_entry(*p, F5_PTR(void, cur), 1, &k_tag_t64);
            cur = (cur + 7) & ~7;
            second = cur;
            cur += rom_archive_load_entry(*p2, F5_PTR(void, cur), 1, &k_tag_t64);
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
    MeshModelData *p4c = F5_PTR_GET(mesh_obj->model_data, MeshModelData);
    s32 n_grp = p4c->count;
    MeshGroupEntry *grp = F5_PTR_GET(p4c->groups, MeshGroupEntry);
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
        sub = F5_PTR_GET(grp->items, MeshSubElem);
        n_sub = grp->count;
        while (1) {
            MeshMatInfo *ns;
            if (--n_sub == -1) {
                break;
            }
            ns = F5_PTR_GET(sub->mat_info, MeshMatInfo);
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
