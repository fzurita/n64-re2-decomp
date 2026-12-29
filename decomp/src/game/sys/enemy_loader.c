/* game/sys/enemy_loader.c (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define EM_WORK_STRUCT_STRIDE       0x300
#define EM_VTX_ENTRY_SIZE           0x10
#define EM_EX_COSTUME_BASE_ID       0x50
#define EM_EX_COSTUME_RANGE_U       0xBU
#define EM_ID_EX_COSTUME_EVEN       0x58
#define EM_ID_EX_COSTUME_ODD        0x59
#define EM_ID_EX_COSTUME_ALT        0x5A
#define EM_EX_COSTUME_FLAG_EVEN     5
#define EM_EX_COSTUME_FLAG_ODD      6
#define EM_EX_COSTUME_FLAG_ALT      15
#define EM_PL_ID_HUNK               12
#define EM_PL_ID_ADA_SCEN_A         14
#define EM_ID_DUAL_TEX_ACTOR        0x4A
#define EM_MAX_ACTIVE_SLOTS         32
#define EM_DEFAULT_TINT_RGB         0x808080
#define EM_EMD_BODY_OFFSET          0x1C
#define EM_ZOMBIE_VARIANT_COUNT_U   0x10U

typedef struct {
    u8 pad0[0x18284];
    s32 heap_cursor;
    u8 pad1[4];
    F5_PTR_CELL(F5_PTR_CELL(s32)) em_list_end;
    u8 pad2[0x19A76 - 0x18290];
    u8 em_active_cnt;
    u8 pad3[0x19D38 - 0x19A77];
    F5_PTR_CELL(s32) em_work_ptrs[32];
} EmPoolAllocGameState;
typedef struct { u8 pad0[0xC]; s16 vtx_offset; s16 vtx_count; } MeshPartItem;
typedef struct { s32 count; u8 pad4[4]; F5_PTR_CELL(MeshPartItem) items; u8 padC[4]; } Group;
typedef struct { u8 pad0[4]; s32 count; F5_PTR_CELL(Group) groups; } Header;
typedef struct { u8 pad0[0x48]; s32 vtx_buf_addr; F5_PTR_CELL(Header) mesh_hdr; } EmMeshVtxAllocTarget;
typedef struct {
    u8 pad0[0x19A5C];
    s32 scenario_flags;
    u8 pad19A60[0x28];
    u8 player_id;
} EmLoadGameState;
typedef struct {
    u8 pad0[0x8];
    u8 em_id;
    u8 pad09[0x6F];
    u8 mesh_desc[0x40];
    s32 tex_tlut_ptr;
    s32 tex_data_ptr;
    u8 padC0[0x4];
    s32 emd_model_ptr;
    u8 padC8[0xC];
    s16 tex_id_a;
    s16 tex_id_b;
    u8 padD8[0x4];
    s32 tex_slot_idx;
    u8 padE0[0xC4];
    s32 anim_seq_ptr_0;
    u8 pad1A8[0x70];
    s32 anim_delta_ptr_0;
    s32 anim_seq_ptr_1;
    s32 anim_delta_ptr_1;
    s32 anim_seq_ptr_2;
    s32 anim_delta_ptr_2;
    u8 pad22C[0x2C];
    s32 sabun_morph_ptr;
} EmAssetWork;
typedef struct {
    s32 w[8];
} Blk32;
typedef struct {
    u8 b[8];
} Blk8U;
typedef struct {
    s32 active_flags;
    s32 routine_word;
    u8 em_id;
    u8 em_type;
    u8 pad_0[2];
    s8 slot_idx;
    u8 pad_0D[7];
    u16 mat[3][3];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u16 scale_x;
    u16 scale_y;
    u16 scale_z;
    u8 pad_2[0x2A];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s32 tint_rgb;
    s32 shadow_cfg;
    u8 pad_4[0x50];
    s32 emd_model_ptr;
    u8 pad_5[4];
    s32 emd_body_ptr;
    u8 pad_6[0x50];
    Blk32 blk120;
    Blk32 blk140;
    Blk32 blk160;
    u8 pad_7[0x20];
    u8 room_flag_a;
    u8 room_flag_b;
    u8 floor_idx;
    s32 anim_seq_ptr_0;
    u8 pad_9[2];
    u16 spawn_params;
    u8 pad_A[0xC];
    Blk32 blk1B8;
    Blk8U blk1D8;
    u8 pad_B[6];
    s8 anim_blend_state;
    u8 pad_C[5];
    s8 update_phase;
    u8 pad_D[3];
    s16 state_flags;
    u8 pad_E[2];
    s16 ai_timer_0;
    s16 ai_timer_1;
    u8 pad_F[0x1A];
    u16 col_flags;
    u8 pad_10[4];
    s32 anim_delta_ptr_0;
    s32 anim_seq_ptr_1;
    s32 anim_delta_ptr_1;
    s32 anim_seq_ptr_2;
    s32 anim_delta_ptr_2;
    s32 anim_seq_ptr_3;
    s32 anim_delta_ptr_3;
    u8 pad_11[0x24];
    s32 sabun_morph_ptr;
    u8 pad_12[2];
    u16 ground_y;
    u8 pad_13[8];
    s16 hit_knock_x;
    u8 sound_bank;
    u8 part_sound_id;
    s16 hit_knock_z;
    u8 pad_14;
    s8 damage_timer;
    s16 dmg_accum_0;
    s16 dmg_accum_1;
    s16 dmg_accum_2;
    s16 dmg_accum_3;
    s16 target_dist;
    s16 anim_speed_scale;
    u8 pad_15[4];
    s32 event_work_ptr;
    s32 col_layer_mask;
    u8 pad_16[0x18];
    s32 extra_state_0;
    s32 extra_state_1;
    u8 pad_2A8[0x58];
    u8 model_instance_buf[4];
} EmSpawnWork;
typedef struct {
    u8 pad0[0x18284];
    F5_PTR_CELL(EmSpawnWork) heap_cursor;
    u8 pad1[4];
    F5_PTR_CELL(F5_PTR_CELL(EmSpawnWork)) em_list_end;
    u8 pad2[0x19A76 - 0x18290];
    u8 em_active_cnt;
    u8 pad3[0x19D38 - 0x19A77];
    F5_PTR_CELL(EmSpawnWork) tbl[34];
} EmSpawnGameState;
typedef struct {
    u8 pad[0x19A76];
    u8 em_active_cnt;
} EmFreeGameState;
typedef struct {
    u8 pad_0[0x19F40];
    F5_PTR_CELL(void) tbl1[0x60];
    F5_PTR_CELL(void) tbl2[0x60];
    s16 ovl_slot0_id;
    s16 pad_1A242;
    s16 ovl_slot1_id;
} EmOvlInitGameState;
typedef struct {
    s32 rom_src;
    s32 comp_size;
    s32 dst_start;
    s32 dst_end;
} EmOvlRomSeg;
typedef struct {
    u8 pad0[8];
    s32 dst_start;
} EmOvlDstSeg;
typedef struct {
    s32 hdr_w0;
    s32 hdr_w1;
    s32 hdr_w2;
    s32 hdr_w3;
    s32 hdr_w4;
    s32 out_size;
    s32 pad[16];
} EmOvlInflateStream;
typedef struct {
    u16 loaded_em_id;
    u16 in_use_flag;
} EmOvlSlotState;
typedef struct {
    u8 pad0[0x19DC0];
    s32 em_dispatch_tbl[0x60];
    s32 em_slot_entry_tbl[2][0x60];
    EmOvlSlotState ovl_slots[2];
} EmOvlLoadGameState;
typedef struct {
    s32 rom_src;
    u32 data_size;
    F5_PTR_CELL(u8) vram_start;
    F5_PTR_CELL(u8) vram_end;
} EmOvlSegEntry;
typedef struct {
    u16 off;
    u8 val;
} EmOvlRelocPatch;

extern s32 k_tag_emd;
extern s32 k_tag_sabun;
extern s32 g_ex_costume_event_flags;
extern u8 k_em_sabun_enemy_ids[];
extern u16 k_em_sabun_rom_ids[];
extern s32 g_em_eyeball_tex_slot;
extern u16 k_em_load_asset_rom_id_table[];
extern u16 k_em_load_tbl_scen_a[];
extern u16 k_em_load_tbl_scen_b[];
extern u16 k_em_load_tbl_scen_a_ada[];
extern u16 k_em_load_tbl_scen_b_extra[];
extern u16 k_gte_identity_rot3x3[3][3];
extern s32 g_em_slot0_zombie_entry;
extern s32 g_em_slot0_cerberus_entry;
extern s32 g_em_slot0_crow_entry;
extern s32 g_em_slot0_licker_entry;
extern s32 g_em_slot0_alligator_entry;
extern s32 g_em_slot0_licker_lab_entry;
extern s32 g_em_slot0_spider_entry;
extern s32 g_em_slot0_spiderling_entry;
extern s32 g_em_slot0_g_embryo_entry;
extern s32 g_em_slot0_g_adult_entry;
extern s32 g_em_slot0_roach_entry;
extern s32 g_em_slot0_tyrant_entry;
extern s32 g_em_slot0_super_tyrant_entry;
extern s32 g_em_slot0_wall_arms_entry;
extern s32 g_em_slot0_ivy_vine_entry;
extern s32 g_em_slot0_ivy_entry;
extern s32 g_em_slot0_ivy_tendril_entry;
extern s32 g_em_slot0_birkin_g1_entry;
extern s32 g_em_slot0_birkin_g2_entry;
extern s32 g_em_slot0_birkin_g3_entry;
extern s32 g_em_slot0_birkin_g4_entry;
extern s32 g_em_slot0_birkin_g5_entry;
extern s32 g_em_slot0_g5_tentacle_entry;
extern s32 g_em_slot0_dummy_entry;
extern s32 g_em_slot0_moth_entry;
extern s32 g_em_slot0_larva_entry;
extern s32 g_em_slot0_cutscene_ent_entry;
extern s32 g_em_slot0_event_ent_entry;
extern s32 g_em_slot1_zombie_entry;
extern s32 g_em_slot1_cerberus_entry;
extern s32 g_em_slot1_crow_entry;
extern s32 g_em_slot1_licker_entry;
extern s32 g_em_slot1_alligator_entry;
extern s32 g_em_slot1_licker_lab_entry;
extern s32 g_em_slot1_spider_entry;
extern s32 g_em_slot1_spiderling_entry;
extern s32 g_em_slot1_g_embryo_entry;
extern s32 g_em_slot1_g_adult_entry;
extern s32 g_em_slot1_roach_entry;
extern s32 g_em_slot1_tyrant_entry;
extern s32 g_em_slot1_super_tyrant_entry;
extern s32 g_em_slot1_wall_arms_entry;
extern s32 g_em_slot1_ivy_vine_entry;
extern s32 g_em_slot1_ivy_entry;
extern s32 g_em_slot1_ivy_tendril_entry;
extern s32 g_em_slot1_birkin_g1_entry;
extern s32 g_em_slot1_birkin_g2_entry;
extern s32 g_em_slot1_birkin_g3_entry;
extern s32 g_em_slot1_birkin_g4_entry;
extern s32 g_em_slot1_birkin_g5_entry;
extern s32 g_em_slot1_g5_tentacle_entry;
extern s32 g_em_slot1_dummy_entry;
extern s32 g_em_slot1_moth_entry;
extern s32 g_em_slot1_larva_entry;
extern s32 g_em_slot1_cutscene_ent_entry;
extern s32 g_em_slot1_event_ent_entry;
extern F5_PTR_CELL(u8) k_em_overlay_slot_tables[2];
extern u8 g_game_state[];
extern F5_PTR_CELL(EmOvlRelocPatch) g_gfx_bg_zbuf_scratch_addr;

extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern s32 rom_archive_load_entry_sync(s32, void *, s32, void *);
extern u8 *rom_load_delta_stream(u16, u8 *);
extern u8 *rom_load_chunk_table(u16, u8 *);
extern void mdlutil_fixup_model_ptrs(void *);
extern s32 bitflag_test(void *, s32);
extern void *t64rq_load_texture_set(void *, s32 *, s32 *, s32, void *);
extern s32 t64rq_load_dual_texture_set(s32, s32 *, s32 *, s32, void *);
extern s32 t64rq_validate_mesh_tex_ids(void *, s32);
extern void morph_anim_init_actor_data(EmSpawnWork *, void *);
extern EmSpawnWork *mdlutil_clone_model_instance(EmSpawnWork *, EmSpawnWork *, void *);
extern void *skelanim_assign_part_buffer(EmSpawnWork *, EmSpawnWork *);
extern EmSpawnWork *skelanim_init_skeleton_full(EmSpawnWork *, void *, void *, s32);
extern void skelanim_reset_bone_poses(EmSpawnWork *);
extern void *zlib_stream_open_at(EmOvlInflateStream *, s32);
extern void zlib_stream_close(EmOvlInflateStream *, s32);
extern s32 zlib_inflate_buffer(EmOvlInflateStream *, u32, u8 *, s32);
extern EmOvlSegEntry *rom_get_segment_entry(s32);
extern void romdma_read_sync_swapped_args(s32, void *, u32);

void em_mgr_alloc_work_pool(void) {
    EmPoolAllocGameState *g = (EmPoolAllocGameState *)g_game_state;
    s32 cnt = g->em_active_cnt;
    s32 cur = g->heap_cursor;
    s32 idx = -1;
    s32 stride = EM_WORK_STRUCT_STRIDE;

    g->heap_cursor = cur + cnt * stride;
    do {
        cur = (cur + 8) & ~7;
        F5_PTR_SET(g->em_work_ptrs[idx + 2], s32, F5_PTR(s32, cur));
        *F5_PTR(s32, cur) = 0;
        cur += stride;
        idx++;
    } while (--cnt != 0);
    F5_PTR_SET(g->em_list_end, F5_PTR_CELL(s32), &g->em_work_ptrs[idx + 2]);
}

void em_mgr_post_init_noop(void) {

}

void *em_mgr_alloc_mesh_vtx_buf(EmMeshVtxAllocTarget *target, void *heap_cursor) {
    s32 total = 0;
    s16 off = 0;
    s32 cur = (s32)F5_PTR_ADDR(heap_cursor);
    Header *hdr = F5_PTR_GET(target->mesh_hdr, Header);
    s32 n = hdr->count;
    Group *g = F5_PTR_GET(hdr->groups, Group);
    for (;;) {
        MeshPartItem *it;
        if (--n == -1) break;
        it = F5_PTR_GET(g->items, MeshPartItem);
        if (it != 0) {
            s32 m = g->count;
            m--;
            while (m != -1) {
                s32 v;
                it->vtx_offset = off;
                v = it->vtx_count;
                do { it++; } while (0);
                m--;
                total += v;
                off += v;
            }
        }
        g++;
    }
    if (total > 0) {
        cur = (cur + 7) & ~7;
        target->vtx_buf_addr = cur;
        cur += total * EM_VTX_ENTRY_SIZE;
    } else {
        target->vtx_buf_addr = 0;
    }
    return F5_PTR(void, cur);
}

s32 em_mgr_load_enemy_assets(s32 enemy_id, EmAssetWork *work, s32 heap_cursor) {
    u8 id;
    u16 *tbl;
    s32 idx;
    u16 *entry;
    s32 s1, s4;
    s32 ptr;
    u16 i;

    id = work->em_id;
    if ((u32)(id - EM_EX_COSTUME_BASE_ID) < EM_EX_COSTUME_RANGE_U) {
        if (id & 1) {
            if (bitflag_test(&g_ex_costume_event_flags, EM_EX_COSTUME_FLAG_ODD) != 0) {
                id = EM_ID_EX_COSTUME_ODD;
            }
        } else {
            if (bitflag_test(&g_ex_costume_event_flags, EM_EX_COSTUME_FLAG_EVEN) != 0) {
                id = EM_ID_EX_COSTUME_EVEN;
            }
            if (bitflag_test(&g_ex_costume_event_flags, EM_EX_COSTUME_FLAG_ALT) != 0) {
                id = EM_ID_EX_COSTUME_ALT;
            }
        }
    }
    idx = ((id - EM_ID_ZOMBIE_COP) * 4) + 2;
    if (((EmLoadGameState *)g_game_state)->scenario_flags >= 0) {
        if (((EmLoadGameState *)g_game_state)->player_id == EM_PL_ID_ADA_SCEN_A) {
            tbl = k_em_load_tbl_scen_a_ada;
        } else {
            tbl = k_em_load_tbl_scen_a;
        }
    } else if ((u32)(((EmLoadGameState *)g_game_state)->player_id - EM_PL_ID_HUNK) < 2U) {
        tbl = k_em_load_tbl_scen_b_extra;
    } else {
        tbl = k_em_load_tbl_scen_b;
    }
    ptr = (heap_cursor + 7) & ~7;
    entry = F5_PTR(u16, (u32)(idx * 2) + F5_PTR_ADDR(tbl));
    s1 = entry[0];
    s4 = entry[1];
    work->emd_model_ptr = ptr;
    ptr += rom_archive_load_entry(k_em_load_asset_rom_id_table[s4 + 7], F5_PTR(void, ptr), 0, &k_tag_emd);
    mdlutil_fixup_model_ptrs(F5_PTR(void, work->emd_model_ptr));
    ptr = (s32)F5_PTR_ADDR(em_mgr_alloc_mesh_vtx_buf((EmMeshVtxAllocTarget *)work->mesh_desc, F5_PTR(void, ptr)));
    t64rq_validate_mesh_tex_ids(work->mesh_desc, s1);
    if ((enemy_id == EM_ID_ZOMBIE_1C) || (enemy_id == EM_ID_ZOMBIE_1F) || (enemy_id == EM_ID_ZOMBIE_ARMS) || (enemy_id == EM_ID_CROW) || (enemy_id == EM_ID_LICKER_RED) || (enemy_id == EM_ID_LICKER_GREY)) {
        g_em_eyeball_tex_slot = -2;
    }
    if (s1 >= 0) {
        if (enemy_id == EM_ID_DUAL_TEX_ACTOR) {
            ptr = t64rq_load_dual_texture_set(ptr, &work->tex_tlut_ptr, &work->tex_data_ptr, s1, work->mesh_desc);
        } else {
            ptr = F5_PTR_ADDR(t64rq_load_texture_set(F5_PTR(void, ptr), &work->tex_tlut_ptr, &work->tex_data_ptr, s1, work->mesh_desc));
        }
    } else {
        work->tex_tlut_ptr = 0;
        work->tex_data_ptr = 0;
        work->tex_id_a = 0;
        work->tex_id_b = 0;
    }
    ptr = (ptr + 7) & ~7;
    work->tex_slot_idx = -1;
    work->anim_delta_ptr_0 = ptr;
    ptr = (F5_PTR_ADDR(rom_load_delta_stream(k_em_load_asset_rom_id_table[s4 + 1], F5_PTR(u8, ptr))) + 7) & ~7;
    work->anim_seq_ptr_0 = ptr;
    ptr = (F5_PTR_ADDR(rom_load_chunk_table(k_em_load_asset_rom_id_table[s4 + 2], F5_PTR(u8, ptr))) + 7) & ~7;
    work->anim_delta_ptr_1 = ptr;
    ptr = (F5_PTR_ADDR(rom_load_delta_stream(k_em_load_asset_rom_id_table[s4 + 3], F5_PTR(u8, ptr))) + 7) & ~7;
    work->anim_seq_ptr_1 = ptr;
    ptr = (F5_PTR_ADDR(rom_load_chunk_table(k_em_load_asset_rom_id_table[s4 + 4], F5_PTR(u8, ptr))) + 7) & ~7;
    work->anim_delta_ptr_2 = ptr;
    ptr = (F5_PTR_ADDR(rom_load_delta_stream(k_em_load_asset_rom_id_table[s4 + 5], F5_PTR(u8, ptr))) + 7) & ~7;
    work->anim_seq_ptr_2 = ptr;
    ptr = (F5_PTR_ADDR(rom_load_chunk_table(k_em_load_asset_rom_id_table[s4 + 6], F5_PTR(u8, ptr))) + 7) & ~7;

    for (i = 0; k_em_sabun_enemy_ids[i] != INVALID_IDX_U8; i++) {
        if (work->em_id == k_em_sabun_enemy_ids[i]) {
            break;
        }
    }
    if (k_em_sabun_enemy_ids[i] != INVALID_IDX_U8) {
        work->sabun_morph_ptr = ptr;
        ptr += rom_archive_load_entry_sync(k_em_sabun_rom_ids[i], F5_PTR(void, ptr), 0, &k_tag_sabun);
        ptr = (ptr + 7) & ~7;
    } else {
        work->sabun_morph_ptr = 0;
    }
    return ptr;
}

EmSpawnWork *em_mgr_spawn_enemy(u8 enemy_id) {
    EmSpawnGameState *g = (EmSpawnGameState *)g_game_state;
    EmSpawnWork *found = NULL;
    F5_PTR_CELL(EmSpawnWork) *p = g->tbl;
    EmSpawnWork *obj;
    EmSpawnWork *cand;
    EmSpawnWork *tmp;
    s32 flags;
    s32 cnt;
    s32 i, j;
    u16 (*drow)[3];
    u16 (*srow)[3];

    do {
        obj = F5_PTR_GET(*p, EmSpawnWork);
        if (obj->em_id == enemy_id) {
            found = obj;
            if (!(obj->active_flags & 1)) {
                goto reuse;
            }
        }
        p++;
    } while (p != F5_PTR_GET(g->em_list_end, F5_PTR_CELL(EmSpawnWork)));

    if (found == NULL) {
        return NULL;
    }

    p = &g->tbl[2];
    cand = F5_PTR_GET(*p, EmSpawnWork);
    cnt = EM_MAX_ACTIVE_SLOTS;
    flags = cand->active_flags & 1;
    obj = NULL;
    goto chk_slot;
next_slot:
    cnt--;
    p++;
    if (cnt == 0) {
        goto done_slot;
    }
    cand = F5_PTR_GET(*p, EmSpawnWork);
    flags = cand->active_flags & 1;
chk_slot:
    if (flags != 0) {
        goto next_slot;
    }
    obj = cand;
done_slot:
    if (obj != NULL) {
        goto alloc_new;
    }
    return NULL;

reuse:
    obj->routine_word = 0;
#if defined(__mips__) || defined(_MIPS_SZPTR)
    ((void (*)(EmSpawnWork *, F5_PTR_CELL(EmSpawnWork) *))skelanim_reset_bone_poses)(obj, p);
#else
    skelanim_reset_bone_poses(obj);
#endif
    obj->active_flags |= 1;
    g->em_active_cnt++;
    return obj;

alloc_new:
    if (p >= F5_PTR_GET(g->em_list_end, F5_PTR_CELL(EmSpawnWork))) {
        F5_PTR_SET(g->em_list_end, F5_PTR_CELL(EmSpawnWork), p + 1);
    }
    tmp = F5_PTR_GET(g->heap_cursor, EmSpawnWork);
    F5_PTR_SET(*p, EmSpawnWork, tmp);
    g->em_active_cnt++;
    obj = tmp;
    obj->sabun_morph_ptr = found->sabun_morph_ptr;
    obj->anim_delta_ptr_0 = found->anim_delta_ptr_0;
    obj->anim_seq_ptr_0 = found->anim_seq_ptr_0;
    obj->anim_delta_ptr_1 = found->anim_delta_ptr_1;
    obj->anim_seq_ptr_1 = found->anim_seq_ptr_1;
    obj->anim_delta_ptr_2 = found->anim_delta_ptr_2;
    obj->anim_seq_ptr_2 = found->anim_seq_ptr_2;
    obj->anim_delta_ptr_3 = found->anim_delta_ptr_3;
    obj->anim_seq_ptr_3 = found->anim_seq_ptr_3;
    obj->emd_model_ptr = found->emd_model_ptr;
    obj->tint_rgb = EM_DEFAULT_TINT_RGB;
    obj->part_sound_id = found->part_sound_id;
    obj->room_flag_b = found->room_flag_b;
    obj->room_flag_a = found->room_flag_a;
    obj->emd_body_ptr = obj->emd_model_ptr + EM_EMD_BODY_OFFSET;
    obj->em_id = found->em_id;
    obj->spawn_params = found->spawn_params;
    obj->floor_idx = found->floor_idx;
    obj->ground_y = found->ground_y;
    obj->extra_state_0 = found->extra_state_0;
    obj->extra_state_1 = found->extra_state_1;
    obj->em_type = found->em_type;
    obj->blk120 = found->blk120;
    obj->blk140 = found->blk140;
    obj->blk160 = found->blk160;
    obj->blk1B8 = found->blk1B8;
    obj->blk1D8 = found->blk1D8;
    obj->shadow_cfg = found->shadow_cfg;
    obj->scale_x = found->scale_x;
    obj->scale_y = found->scale_y;
    obj->scale_z = found->scale_z;
    obj->col_flags = found->col_flags;
    obj->sound_bank = found->sound_bank;
    obj->col_layer_mask = found->col_layer_mask;
    tmp = mdlutil_clone_model_instance(found, obj, obj->model_instance_buf);
    obj->pos_x = found->pos_x;
    obj->pos_y = found->pos_y;
    obj->pos_z = found->pos_z;
    obj->rot_x = 0;
    obj->rot_y = 0;
    obj->rot_z = 0;
    drow = obj->mat;
    for (i = 2, srow = k_gte_identity_rot3x3; i != -1; i--) {
        u16 *dp = *drow;
        u16 *sp;
        for (j = 2, sp = *srow; j != -1; j--) {
            *dp++ = *sp++;
        }
        drow++;
        srow++;
    }
    obj->active_flags = 1;
    obj->slot_idx = cnt;
    obj->routine_word = 0;
    obj->hit_knock_z = 0;
    obj->damage_timer = 0;
    obj->state_flags = 0;
    obj->anim_blend_state = 0;
    obj->hit_knock_x = 0;
    obj->target_dist = 0;
    obj->anim_speed_scale = FX_ONE;
    obj->dmg_accum_0 = 0;
    obj->dmg_accum_1 = 0;
    obj->dmg_accum_2 = 0;
    obj->dmg_accum_3 = 0;
    obj->ai_timer_0 = 0;
    obj->ai_timer_1 = 0;
    obj->update_phase = g->em_active_cnt & 7;
    obj->extra_state_0 = 0;
    obj->extra_state_1 = 0;
    obj->event_work_ptr = 0;
    tmp = skelanim_init_skeleton_full(obj, skelanim_assign_part_buffer(obj, tmp), F5_PTR(void, obj->anim_seq_ptr_0), 0);
    morph_anim_init_actor_data(obj, F5_PTR(void, obj->sabun_morph_ptr));
    F5_PTR_SET(g->heap_cursor, EmSpawnWork, tmp);
    return obj;
}

void em_mgr_free_enemy(s32 *enemy_work) {
    enemy_work[0] = 0;
    enemy_work[1] = 0;
    ((EmFreeGameState *)g_game_state)->em_active_cnt -= 1;
}

void em_mgr_init_overlay_tables(void) {
    ((EmOvlInitGameState *)g_game_state)->ovl_slot0_id = INVALID_IDX_U8;
    ((EmOvlInitGameState *)g_game_state)->ovl_slot1_id = INVALID_IDX_U8;

    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[0], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[1], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[2], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[3], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[4], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[5], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[6], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[7], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[8], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[9], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[10], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[11], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[12], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[13], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[14], void, &g_em_slot0_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[15], void, &g_em_slot0_zombie_entry);

    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[16], void, &g_em_slot0_cerberus_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[17], void, &g_em_slot0_crow_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[18], void, &g_em_slot0_licker_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[19], void, &g_em_slot0_alligator_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[20], void, &g_em_slot0_licker_lab_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[21], void, &g_em_slot0_spider_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[22], void, &g_em_slot0_spiderling_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[23], void, &g_em_slot0_g_embryo_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[24], void, &g_em_slot0_g_adult_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[25], void, &g_em_slot0_roach_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[26], void, &g_em_slot0_tyrant_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[27], void, &g_em_slot0_super_tyrant_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[28], void, &g_em_slot0_wall_arms_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[29], void, &g_em_slot0_ivy_vine_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[30], void, &g_em_slot0_ivy_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[31], void, &g_em_slot0_ivy_tendril_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[32], void, &g_em_slot0_birkin_g1_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[33], void, &g_em_slot0_birkin_g2_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[35], void, &g_em_slot0_birkin_g3_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[36], void, &g_em_slot0_birkin_g4_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[38], void, &g_em_slot0_birkin_g5_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[39], void, &g_em_slot0_g5_tentacle_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[40], void, &g_em_slot0_dummy_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[42], void, &g_em_slot0_moth_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[43], void, &g_em_slot0_larva_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[46], void, &g_em_slot0_cutscene_ent_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[47], void, &g_em_slot0_event_ent_entry);

    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[0], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[1], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[2], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[3], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[4], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[5], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[6], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[7], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[8], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[9], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[10], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[11], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[12], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[13], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[14], void, &g_em_slot1_zombie_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[15], void, &g_em_slot1_zombie_entry);

    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[16], void, &g_em_slot1_cerberus_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[17], void, &g_em_slot1_crow_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[18], void, &g_em_slot1_licker_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[19], void, &g_em_slot1_alligator_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[20], void, &g_em_slot1_licker_lab_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl1[41], void, &g_em_slot0_ivy_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[21], void, &g_em_slot1_spider_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[22], void, &g_em_slot1_spiderling_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[23], void, &g_em_slot1_g_embryo_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[24], void, &g_em_slot1_g_adult_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[25], void, &g_em_slot1_roach_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[26], void, &g_em_slot1_tyrant_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[27], void, &g_em_slot1_super_tyrant_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[28], void, &g_em_slot1_wall_arms_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[29], void, &g_em_slot1_ivy_vine_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[30], void, &g_em_slot1_ivy_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[31], void, &g_em_slot1_ivy_tendril_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[32], void, &g_em_slot1_birkin_g1_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[33], void, &g_em_slot1_birkin_g2_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[35], void, &g_em_slot1_birkin_g3_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[36], void, &g_em_slot1_birkin_g4_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[38], void, &g_em_slot1_birkin_g5_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[39], void, &g_em_slot1_g5_tentacle_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[40], void, &g_em_slot1_dummy_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[42], void, &g_em_slot1_moth_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[43], void, &g_em_slot1_larva_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[46], void, &g_em_slot1_cutscene_ent_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[41], void, &g_em_slot1_ivy_entry);
    F5_PTR_SET(((EmOvlInitGameState *)g_game_state)->tbl2[47], void, &g_em_slot1_event_ent_entry);
}

s32 em_mgr_load_overlay_bin(EmOvlRomSeg *src_seg, EmOvlDstSeg *dst_seg) {
    EmOvlInflateStream buf;
    s32 comp_size = src_seg->comp_size;

    if (comp_size != 0) {
        if (comp_size != src_seg->dst_end - src_seg->dst_start) {
            s32 ret;
            zlib_stream_open_at(&buf, (s32)F5_PTR_ADDR(F5_PTR_GET(g_gfx_bg_zbuf_scratch_addr, EmOvlRelocPatch)));
            zlib_inflate_buffer(&buf, src_seg->rom_src, F5_PTR(u8, dst_seg->dst_start), src_seg->comp_size);
            ret = buf.out_size;
            zlib_stream_close(&buf, 2);
            return ret;
        }
        romdma_read_sync_swapped_args(src_seg->rom_src, F5_PTR(void, src_seg->dst_start), comp_size);
    }
    return 0;
}

void em_mgr_load_enemy_overlay(s32 enemy_id) {
    EmOvlLoadGameState *g = (EmOvlLoadGameState *)g_game_state;
    s32 slot;
    s32 id;
    EmOvlSegEntry *r0;
    EmOvlSegEntry *r1;

    if (g->em_slot_entry_tbl[0][enemy_id - EM_ID_ZOMBIE_COP] == 0) {
        return;
    }
    id = enemy_id;
    if ((u32)(enemy_id - EM_ID_ZOMBIE_COP) < EM_ZOMBIE_VARIANT_COUNT_U) {
        id = EM_ID_ZOMBIE_COP;
    }
    if (id == EM_ID_ZOMBIE_COP) {
        for (slot = 1; slot >= 0; slot--) {
            if (g->ovl_slots[slot].loaded_em_id == id) {
                g->ovl_slots[slot].in_use_flag = 1;
                g->em_dispatch_tbl[enemy_id - EM_ID_ZOMBIE_COP] = g->em_slot_entry_tbl[slot][enemy_id - EM_ID_ZOMBIE_COP];
                return;
            }
        }
        if (g->ovl_slots[1].in_use_flag == 0) {
            slot = 1;
        } else if (g->ovl_slots[0].in_use_flag == 0) {
            slot = 0;
        }
    } else {
        for (slot = 0; slot < 2; slot++) {
            if (g->ovl_slots[slot].loaded_em_id == id) {
                g->ovl_slots[slot].in_use_flag = 1;
                return;
            }
        }
        if (g->ovl_slots[0].in_use_flag == 0) {
            slot = 0;
        } else if (g->ovl_slots[1].in_use_flag == 0) {
            slot = 1;
        }
    }
    g->ovl_slots[slot].in_use_flag = 1;
    g->ovl_slots[slot].loaded_em_id = id;
    g->em_dispatch_tbl[enemy_id - EM_ID_ZOMBIE_COP] = g->em_slot_entry_tbl[slot][enemy_id - EM_ID_ZOMBIE_COP];
    if (id == EM_ID_IVY_PURPLE) {
        id = EM_ID_IVY;
    }
    r0 = rom_get_segment_entry(F5_PTR_GET(k_em_overlay_slot_tables[0], u8)[id - EM_ID_ZOMBIE_COP]);
    if (slot == 0) {
        em_mgr_load_overlay_bin((EmOvlRomSeg *)r0, (EmOvlDstSeg *)r0);
        return;
    }
    r1 = rom_get_segment_entry(F5_PTR_GET(k_em_overlay_slot_tables[slot], u8)[id - EM_ID_ZOMBIE_COP]);
    if (F5_PTR_GET(r1->vram_end, u8) != F5_PTR_GET(r1->vram_start, u8)) {
        s32 i, cnt, pos;
        EmOvlRelocPatch *pp;
        em_mgr_load_overlay_bin((EmOvlRomSeg *)r0, (EmOvlDstSeg *)r1);
        romdma_read_sync_swapped_args(r1->rom_src, F5_PTR_GET(g_gfx_bg_zbuf_scratch_addr, EmOvlRelocPatch), r1->data_size);
        pos = 0;
        cnt = r1->data_size >> 2;
        pp = F5_PTR_GET(g_gfx_bg_zbuf_scratch_addr, EmOvlRelocPatch);
        for (i = 0; i < cnt; i++) {
            pos += pp[i].off;
            F5_PTR_GET(r1->vram_start, u8)[pos] = pp[i].val;
        }
    }
}
