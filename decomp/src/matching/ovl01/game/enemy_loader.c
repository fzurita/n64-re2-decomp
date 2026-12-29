/* Merged Pure-C TU: ovl01/game/ovl01_mod_095 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x18284];
    s32 f18284;
    u8 pad1[4];
    s32 **f1828c;
    u8 pad2[0x19A76 - 0x18290];
    u8 f19a76;
    u8 pad3[0x19D38 - 0x19A77];
    s32 *f19d38[32];
} S31ae0G;
typedef struct { u8 pad0[0xC]; s16 vtx_offset; s16 vtx_count; } MeshPartItem;
typedef struct { s32 count; u8 pad4[4]; MeshPartItem *items; u8 padC[4]; } Group;
typedef struct { u8 pad0[4]; s32 count; Group *groups; } Header;
typedef struct { u8 pad0[0x48]; s32 f48; Header *f4C; } Arg31b80;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x28];
    u8 f19A88;
} Sys31C14;
typedef struct {
    u8 pad0[0x8];
    u8 f08;
    u8 pad09[0x6F];
    u8 f78[0x40];
    s32 fB8;
    s32 fBC;
    u8 padC0[0x4];
    s32 fC4;
    u8 padC8[0xC];
    s16 fD4;
    s16 fD6;
    u8 padD8[0x4];
    s32 fDC;
    u8 padE0[0xC4];
    s32 f1A4;
    u8 pad1A8[0x70];
    s32 f218;
    s32 f21C;
    s32 f220;
    s32 f224;
    s32 f228;
    u8 pad22C[0x2C];
    s32 f258;
} Obj31C14;
typedef struct {
    s32 w[8];
} Blk32;
typedef struct {
    u8 b[8];
} Blk8U;
typedef struct {
    s32 f_0x0;
    s32 f_0x4;
    u8 f_0x8;
    u8 f_0x9;
    u8 pad_0[2];
    s8 f_0xC;
    u8 pad_0D[7];
    u16 mat[3][3];
    u8 pad_26[2];
    s32 f_0x28;
    s32 f_0x2C;
    s32 f_0x30;
    u16 f_0x34;
    u16 f_0x36;
    u16 f_0x38;
    u8 pad_2[0x2A];
    s16 f_0x64;
    s16 f_0x66;
    s16 f_0x68;
    u8 pad_3[2];
    s32 f_0x6C;
    s32 f_0x70;
    u8 pad_4[0x50];
    s32 f_0xC4;
    u8 pad_5[4];
    s32 f_0xCC;
    u8 pad_6[0x50];
    Blk32 blk120;
    Blk32 blk140;
    Blk32 blk160;
    u8 pad_7[0x20];
    u8 f_0x1A0;
    u8 f_0x1A1;
    u8 f_0x1A2;
    u8 pad_8;
    s32 f_0x1A4;
    u8 pad_9[2];
    u16 f_0x1AA;
    u8 pad_A[0xC];
    Blk32 blk1B8;
    Blk8U blk1D8;
    u8 pad_B[6];
    s8 f_0x1E6;
    u8 pad_C[5];
    s8 f_0x1EC;
    u8 pad_D[3];
    s16 f_0x1F0;
    u8 pad_E[2];
    s16 f_0x1F4;
    s16 f_0x1F6;
    u8 pad_F[0x1A];
    u16 f_0x212;
    u8 pad_10[4];
    s32 f_0x218;
    s32 f_0x21C;
    s32 f_0x220;
    s32 f_0x224;
    s32 f_0x228;
    s32 f_0x22C;
    s32 f_0x230;
    u8 pad_11[0x24];
    s32 f_0x258;
    u8 pad_12[2];
    u16 f_0x25E;
    u8 pad_13[8];
    s16 f_0x268;
    u8 f_0x26A;
    u8 f_0x26B;
    s16 f_0x26C;
    u8 pad_14;
    s8 f_0x26F;
    s16 f_0x270;
    s16 f_0x272;
    s16 f_0x274;
    s16 f_0x276;
    s16 f_0x278;
    s16 f_0x27A;
    u8 pad_15[4];
    s32 f_0x280;
    s32 f_0x284;
    u8 pad_16[0x18];
    s32 f_0x2A0;
    s32 f_0x2A4;
} Obj31;
typedef struct {
    u8 pad0[0x18284];
    Obj31 *f_18284;
    u8 pad1[4];
    Obj31 **f_1828C;
    u8 pad2[0x19A76 - 0x18290];
    u8 f_19A76;
    u8 pad3[0x19D38 - 0x19A77];
    Obj31 *tbl[34];
} S_800c76b0;
typedef struct {
    u8 pad[0x19A76];
    u8 unk19A76;
} S_800c76b0_u5;
typedef struct {
    u8 pad_0[0x19F40];
    void *tbl1[0x60];
    void *tbl2[0x60];
    s16 f_1A240;
    s16 pad_1A242;
    s16 f_1A244;
} SysC76B0;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Arg327ecA;
typedef struct {
    u8 pad0[8];
    s32 f8;
} Arg327ecB;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 pad[16];
} Buf327ec;
typedef struct {
    u16 f0;
    u16 f2;
} S_slot;
typedef struct {
    u8 pad0[0x19DC0];
    s32 f19DC0[0x60];
    s32 f19F40[2][0x60];
    S_slot f1A240[2];
} S_800c76b0_u8;
typedef struct {
    s32 f0;
    u32 f4;
    u8 *f8;
    u8 *fC;
} S_res;
typedef struct {
    u16 off;
    u8 val;
    u8 pad;
} S_patch;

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
extern u8 *k_em_overlay_slot_tables[2];

extern s32 rom_archive_load_entry(u16, s32, s32, void *);
extern s32 rom_archive_load_entry_sync(u16, s32, s32, void *);
extern s32 rom_load_delta_stream(u16, s32);
extern s32 rom_load_chunk_table(u16, s32);
extern void mdlutil_fixup_model_ptrs(s32);
extern s32 bitflag_test(void *, s32);
extern s32 t64rq_load_texture_set(s32, s32 *, s32 *, s32, void *);
extern s32 t64rq_load_dual_texture_set(s32, s32 *, s32 *, s32, void *);
extern void t64rq_validate_mesh_tex_ids(void *, s32);
extern void morph_anim_init_actor_data(Obj31 *, s32);
extern Obj31 *mdlutil_clone_model_instance(Obj31 *, Obj31 *, void *);
extern s32 skelanim_assign_part_buffer(Obj31 *, Obj31 *);
extern Obj31 *skelanim_init_skeleton_full(Obj31 *, s32, s32, s32);
extern void skelanim_reset_bone_poses(Obj31 *, Obj31 **);
extern void z104_stream_open_at(Buf327ec *, s32, s32);
extern void z104_stream_close(Buf327ec *, s32);
extern void z104_inflate_buffer(Buf327ec *, s32, s32, s32);
extern S_res *rom_get_segment_entry(s32);

void em_mgr_alloc_work_pool(void) {
    extern S31ae0G g_game_state;

    S31ae0G *g = &g_game_state;
    s32 cnt = g->f19a76;
    s32 cur = g->f18284;
    s32 idx = -1;
    s32 stride = 0x300;

    g->f18284 = cur + cnt * stride;
    do {
        cur = (cur + 8) & ~7;
        g->f19d38[idx + 2] = (s32 *)cur;
        *(s32 *)cur = 0;
        cur += stride;
        idx++;
    } while (--cnt != 0);
    g->f1828c = &g->f19d38[idx + 2];
}

void em_mgr_post_init_noop(void) {

}

s32 em_mgr_alloc_mesh_vtx_buf(Arg31b80 *arg0, s32 arg1) {
    s32 total = 0;
    s16 off = 0;
    Header *hdr = arg0->f4C;
    s32 n = hdr->count;
    Group *g = hdr->groups;
    for (;;) {
        MeshPartItem *it;
        if (--n == -1) break;
        it = g->items;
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
        arg1 = (arg1 + 7) & ~7;
        arg0->f48 = arg1;
        arg1 += total * 0x10;
    } else {
        arg0->f48 = 0;
    }
    return arg1;
}

s32 em_mgr_load_enemy_assets(s32 arg0, Obj31C14 *arg1, s32 arg2) {
    extern Sys31C14 g_game_state;

    u8 id;
    u16 *tbl;
    s32 idx;
    u16 *entry;
    s32 s1, s4;
    s32 ptr;
    u16 i;

    id = arg1->f08;
    if ((u32)(id - 0x50) < 0xBU) {
        if (id & 1) {
            if (bitflag_test(&g_ex_costume_event_flags, 6) != 0) {
                id = 0x59;
            }
        } else {
            if (bitflag_test(&g_ex_costume_event_flags, 5) != 0) {
                id = 0x58;
            }
            if (bitflag_test(&g_ex_costume_event_flags, 0xF) != 0) {
                id = 0x5A;
            }
        }
    }
    idx = ((id - 0x10) * 4) + 2;
    if (g_game_state.f19A5C >= 0) {
        if (g_game_state.f19A88 == 0xE) {
            tbl = k_em_load_tbl_scen_a_ada;
        } else {
            tbl = k_em_load_tbl_scen_a;
        }
    } else if ((u32)(g_game_state.f19A88 - 0xC) < 2U) {
        tbl = k_em_load_tbl_scen_b_extra;
    } else {
        tbl = k_em_load_tbl_scen_b;
    }
    ptr = (arg2 + 7) & ~7;
    entry = (u16 *)((u32)(idx * 2) + (u32)tbl);
    s1 = entry[0];
    s4 = entry[1];
    arg1->fC4 = ptr;
    ptr += rom_archive_load_entry(k_em_load_asset_rom_id_table[s4 + 7], ptr, 0, &k_tag_emd);
    mdlutil_fixup_model_ptrs(arg1->fC4);
    ptr = em_mgr_alloc_mesh_vtx_buf(arg1->f78, ptr);
    t64rq_validate_mesh_tex_ids(arg1->f78, s1);
    if ((arg0 == 0x1C) || (arg0 == 0x1F) || (arg0 == 0x1E) || (arg0 == 0x21) || (arg0 == 0x22) || (arg0 == 0x24)) {
        g_em_eyeball_tex_slot = -2;
    }
    if (s1 >= 0) {
        if (arg0 == 0x4A) {
            ptr = t64rq_load_dual_texture_set(ptr, &arg1->fB8, &arg1->fBC, s1, arg1->f78);
        } else {
            ptr = t64rq_load_texture_set(ptr, &arg1->fB8, &arg1->fBC, s1, arg1->f78);
        }
    } else {
        arg1->fB8 = 0;
        arg1->fBC = 0;
        arg1->fD4 = 0;
        arg1->fD6 = 0;
    }
    ptr = (ptr + 7) & ~7;
    arg1->fDC = -1;
    arg1->f218 = ptr;
    ptr = (rom_load_delta_stream(k_em_load_asset_rom_id_table[s4 + 1], ptr) + 7) & ~7;
    arg1->f1A4 = ptr;
    ptr = (rom_load_chunk_table(k_em_load_asset_rom_id_table[s4 + 2], ptr) + 7) & ~7;
    arg1->f220 = ptr;
    ptr = (rom_load_delta_stream(k_em_load_asset_rom_id_table[s4 + 3], ptr) + 7) & ~7;
    arg1->f21C = ptr;
    ptr = (rom_load_chunk_table(k_em_load_asset_rom_id_table[s4 + 4], ptr) + 7) & ~7;
    arg1->f228 = ptr;
    ptr = (rom_load_delta_stream(k_em_load_asset_rom_id_table[s4 + 5], ptr) + 7) & ~7;
    arg1->f224 = ptr;
    ptr = (rom_load_chunk_table(k_em_load_asset_rom_id_table[s4 + 6], ptr) + 7) & ~7;

    for (i = 0; k_em_sabun_enemy_ids[i] != 0xFF; i++) {
        if (arg1->f08 == k_em_sabun_enemy_ids[i]) {
            break;
        }
    }
    if (k_em_sabun_enemy_ids[i] != 0xFF) {
        arg1->f258 = ptr;
        ptr += rom_archive_load_entry_sync(k_em_sabun_rom_ids[i], ptr, 0, &k_tag_sabun);
        ptr = (ptr + 7) & ~7;
    } else {
        arg1->f258 = 0;
    }
    return ptr;
}

Obj31 *em_mgr_spawn_enemy(u8 arg0) {
    extern S_800c76b0 g_game_state;

    S_800c76b0 *g = &g_game_state;
    Obj31 *found = NULL;
    Obj31 **p = g->tbl;
    Obj31 *obj;
    Obj31 *cand;
    Obj31 *tmp;
    s32 flags;
    s32 cnt;
    s32 i, j;
    u16 (*drow)[3];
    u16 (*srow)[3];

    do {
        obj = *p;
        if (obj->f_0x8 == arg0) {
            found = obj;
            if (!(obj->f_0x0 & 1)) {
                goto reuse;
            }
        }
        p++;
    } while (p != g->f_1828C);

    if (found == NULL) {
        return NULL;
    }

    p = &g->tbl[2];
    cand = *p;
    cnt = 0x20;
    flags = cand->f_0x0 & 1;
    obj = NULL;
    goto chk_slot;
next_slot:
    cnt--;
    p++;
    if (cnt == 0) {
        goto done_slot;
    }
    cand = *p;
    flags = cand->f_0x0 & 1;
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
    obj->f_0x4 = 0;
    skelanim_reset_bone_poses(obj, p);
    obj->f_0x0 |= 1;
    g->f_19A76++;
    return obj;

alloc_new:
    if (p >= g->f_1828C) {
        g->f_1828C = p + 1;
    }
    tmp = g->f_18284;
    *p = tmp;
    g->f_19A76++;
    obj = tmp;
    obj->f_0x258 = found->f_0x258;
    obj->f_0x218 = found->f_0x218;
    obj->f_0x1A4 = found->f_0x1A4;
    obj->f_0x220 = found->f_0x220;
    obj->f_0x21C = found->f_0x21C;
    obj->f_0x228 = found->f_0x228;
    obj->f_0x224 = found->f_0x224;
    obj->f_0x230 = found->f_0x230;
    obj->f_0x22C = found->f_0x22C;
    obj->f_0xC4 = found->f_0xC4;
    obj->f_0x6C = 0x808080;
    obj->f_0x26B = found->f_0x26B;
    obj->f_0x1A1 = found->f_0x1A1;
    obj->f_0x1A0 = found->f_0x1A0;
    obj->f_0xCC = obj->f_0xC4 + 0x1C;
    obj->f_0x8 = found->f_0x8;
    obj->f_0x1AA = found->f_0x1AA;
    obj->f_0x1A2 = found->f_0x1A2;
    obj->f_0x25E = found->f_0x25E;
    obj->f_0x2A0 = found->f_0x2A0;
    obj->f_0x2A4 = found->f_0x2A4;
    obj->f_0x9 = found->f_0x9;
    obj->blk120 = found->blk120;
    obj->blk140 = found->blk140;
    obj->blk160 = found->blk160;
    obj->blk1B8 = found->blk1B8;
    obj->blk1D8 = found->blk1D8;
    obj->f_0x70 = found->f_0x70;
    obj->f_0x34 = found->f_0x34;
    obj->f_0x36 = found->f_0x36;
    obj->f_0x38 = found->f_0x38;
    obj->f_0x212 = found->f_0x212;
    obj->f_0x26A = found->f_0x26A;
    obj->f_0x284 = found->f_0x284;
    tmp = mdlutil_clone_model_instance(found, obj, (u8 *)obj + 0x300);
    obj->f_0x28 = found->f_0x28;
    obj->f_0x2C = found->f_0x2C;
    obj->f_0x30 = found->f_0x30;
    obj->f_0x64 = 0;
    obj->f_0x66 = 0;
    obj->f_0x68 = 0;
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
    obj->f_0x0 = 1;
    obj->f_0xC = cnt;
    obj->f_0x4 = 0;
    obj->f_0x26C = 0;
    obj->f_0x26F = 0;
    obj->f_0x1F0 = 0;
    obj->f_0x1E6 = 0;
    obj->f_0x268 = 0;
    obj->f_0x278 = 0;
    obj->f_0x27A = 0x1000;
    obj->f_0x270 = 0;
    obj->f_0x272 = 0;
    obj->f_0x274 = 0;
    obj->f_0x276 = 0;
    obj->f_0x1F4 = 0;
    obj->f_0x1F6 = 0;
    obj->f_0x1EC = g->f_19A76 & 7;
    obj->f_0x2A0 = 0;
    obj->f_0x2A4 = 0;
    obj->f_0x280 = 0;
    tmp = skelanim_init_skeleton_full(obj, skelanim_assign_part_buffer(obj, tmp), obj->f_0x1A4, 0);
    morph_anim_init_actor_data(obj, obj->f_0x258);
    g->f_18284 = tmp;
    return obj;
}

void em_mgr_free_enemy(s32 *arg0) {
    extern S_800c76b0_u5 g_game_state;

    arg0[0] = 0;
    arg0[1] = 0;
    g_game_state.unk19A76 -= 1;
}

void em_mgr_init_overlay_tables(void) {
    extern SysC76B0 g_game_state;

    g_game_state.f_1A240 = 0xFF;
    g_game_state.f_1A244 = 0xFF;

    g_game_state.tbl1[0] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[1] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[2] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[3] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[4] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[5] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[6] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[7] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[8] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[9] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[10] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[11] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[12] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[13] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[14] = &g_em_slot0_zombie_entry;
    g_game_state.tbl1[15] = &g_em_slot0_zombie_entry;

    g_game_state.tbl1[16] = &g_em_slot0_cerberus_entry;
    g_game_state.tbl1[17] = &g_em_slot0_crow_entry;
    g_game_state.tbl1[18] = &g_em_slot0_licker_entry;
    g_game_state.tbl1[19] = &g_em_slot0_alligator_entry;
    g_game_state.tbl1[20] = &g_em_slot0_licker_lab_entry;
    g_game_state.tbl1[21] = &g_em_slot0_spider_entry;
    g_game_state.tbl1[22] = &g_em_slot0_spiderling_entry;
    g_game_state.tbl1[23] = &g_em_slot0_g_embryo_entry;
    g_game_state.tbl1[24] = &g_em_slot0_g_adult_entry;
    g_game_state.tbl1[25] = &g_em_slot0_roach_entry;
    g_game_state.tbl1[26] = &g_em_slot0_tyrant_entry;
    g_game_state.tbl1[27] = &g_em_slot0_super_tyrant_entry;
    g_game_state.tbl1[28] = &g_em_slot0_wall_arms_entry;
    g_game_state.tbl1[29] = &g_em_slot0_ivy_vine_entry;
    g_game_state.tbl1[30] = &g_em_slot0_ivy_entry;
    g_game_state.tbl1[31] = &g_em_slot0_ivy_tendril_entry;
    g_game_state.tbl1[32] = &g_em_slot0_birkin_g1_entry;
    g_game_state.tbl1[33] = &g_em_slot0_birkin_g2_entry;
    g_game_state.tbl1[35] = &g_em_slot0_birkin_g3_entry;
    g_game_state.tbl1[36] = &g_em_slot0_birkin_g4_entry;
    g_game_state.tbl1[38] = &g_em_slot0_birkin_g5_entry;
    g_game_state.tbl1[39] = &g_em_slot0_g5_tentacle_entry;
    g_game_state.tbl1[40] = &g_em_slot0_dummy_entry;
    g_game_state.tbl1[42] = &g_em_slot0_moth_entry;
    g_game_state.tbl1[43] = &g_em_slot0_larva_entry;
    g_game_state.tbl1[46] = &g_em_slot0_cutscene_ent_entry;
    g_game_state.tbl1[47] = &g_em_slot0_event_ent_entry;

    g_game_state.tbl2[0] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[1] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[2] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[3] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[4] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[5] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[6] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[7] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[8] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[9] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[10] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[11] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[12] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[13] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[14] = &g_em_slot1_zombie_entry;
    g_game_state.tbl2[15] = &g_em_slot1_zombie_entry;

    g_game_state.tbl2[16] = &g_em_slot1_cerberus_entry;
    g_game_state.tbl2[17] = &g_em_slot1_crow_entry;
    g_game_state.tbl2[18] = &g_em_slot1_licker_entry;
    g_game_state.tbl2[19] = &g_em_slot1_alligator_entry;
    g_game_state.tbl2[20] = &g_em_slot1_licker_lab_entry;
    g_game_state.tbl1[41] = &g_em_slot0_ivy_entry;
    g_game_state.tbl2[21] = &g_em_slot1_spider_entry;
    g_game_state.tbl2[22] = &g_em_slot1_spiderling_entry;
    g_game_state.tbl2[23] = &g_em_slot1_g_embryo_entry;
    g_game_state.tbl2[24] = &g_em_slot1_g_adult_entry;
    g_game_state.tbl2[25] = &g_em_slot1_roach_entry;
    g_game_state.tbl2[26] = &g_em_slot1_tyrant_entry;
    g_game_state.tbl2[27] = &g_em_slot1_super_tyrant_entry;
    g_game_state.tbl2[28] = &g_em_slot1_wall_arms_entry;
    g_game_state.tbl2[29] = &g_em_slot1_ivy_vine_entry;
    g_game_state.tbl2[30] = &g_em_slot1_ivy_entry;
    g_game_state.tbl2[31] = &g_em_slot1_ivy_tendril_entry;
    g_game_state.tbl2[32] = &g_em_slot1_birkin_g1_entry;
    g_game_state.tbl2[33] = &g_em_slot1_birkin_g2_entry;
    g_game_state.tbl2[35] = &g_em_slot1_birkin_g3_entry;
    g_game_state.tbl2[36] = &g_em_slot1_birkin_g4_entry;
    g_game_state.tbl2[38] = &g_em_slot1_birkin_g5_entry;
    g_game_state.tbl2[39] = &g_em_slot1_g5_tentacle_entry;
    g_game_state.tbl2[40] = &g_em_slot1_dummy_entry;
    g_game_state.tbl2[42] = &g_em_slot1_moth_entry;
    g_game_state.tbl2[43] = &g_em_slot1_larva_entry;
    g_game_state.tbl2[46] = &g_em_slot1_cutscene_ent_entry;
    g_game_state.tbl2[41] = &g_em_slot1_ivy_entry;
    g_game_state.tbl2[47] = &g_em_slot1_event_ent_entry;
}

s32 em_mgr_load_overlay_bin(Arg327ecA *arg0, Arg327ecB *arg1) {
    extern void romdma_read_sync_swapped_args(s32, s32, s32);
    extern s32 g_gfx_bg_zbuf_scratch_addr;

    Buf327ec buf;
    s32 f4 = arg0->f4;

    if (f4 != 0) {
        if (f4 != arg0->fC - arg0->f8) {
            s32 ret;
            z104_stream_open_at(&buf, g_gfx_bg_zbuf_scratch_addr, f4);
            z104_inflate_buffer(&buf, arg0->f0, arg1->f8, arg0->f4);
            ret = buf.f14;
            z104_stream_close(&buf, 2);
            return ret;
        }
        romdma_read_sync_swapped_args(arg0->f0, arg0->f8, f4);
    }
    return 0;
}

void em_mgr_load_enemy_overlay(s32 arg0) {
    extern void romdma_read_sync_swapped_args(s32, S_patch *, u32);
    extern S_800c76b0_u8 g_game_state;
    extern S_patch *g_gfx_bg_zbuf_scratch_addr;

    S_800c76b0_u8 *g = &g_game_state;
    s32 slot;
    s32 id;
    S_res *r0;
    S_res *r1;

    if (g->f19F40[0][arg0 - 0x10] == 0) {
        return;
    }
    id = arg0;
    if ((u32)(arg0 - 0x10) < 0x10U) {
        id = 0x10;
    }
    if (id == 0x10) {
        for (slot = 1; slot >= 0; slot--) {
            if (g->f1A240[slot].f0 == id) {
                g->f1A240[slot].f2 = 1;
                g->f19DC0[arg0 - 0x10] = g->f19F40[slot][arg0 - 0x10];
                return;
            }
        }
        if (g->f1A240[1].f2 == 0) {
            slot = 1;
        } else if (g->f1A240[0].f2 == 0) {
            slot = 0;
        }
    } else {
        for (slot = 0; slot < 2; slot++) {
            if (g->f1A240[slot].f0 == id) {
                g->f1A240[slot].f2 = 1;
                return;
            }
        }
        if (g->f1A240[0].f2 == 0) {
            slot = 0;
        } else if (g->f1A240[1].f2 == 0) {
            slot = 1;
        }
    }
    g->f1A240[slot].f2 = 1;
    g->f1A240[slot].f0 = id;
    g->f19DC0[arg0 - 0x10] = g->f19F40[slot][arg0 - 0x10];
    if (id == 0x39) {
        id = 0x2E;
    }
    r0 = rom_get_segment_entry(k_em_overlay_slot_tables[0][id - 0x10]);
    if (slot == 0) {
        em_mgr_load_overlay_bin(r0, r0);
        return;
    }
    r1 = rom_get_segment_entry(k_em_overlay_slot_tables[slot][id - 0x10]);
    if (r1->fC != r1->f8) {
        s32 i, cnt, pos;
        S_patch *pp;
        em_mgr_load_overlay_bin(r0, r1);
        romdma_read_sync_swapped_args(r1->f0, g_gfx_bg_zbuf_scratch_addr, r1->f4);
        pos = 0;
        cnt = r1->f4 >> 2;
        pp = g_gfx_bg_zbuf_scratch_addr;
        for (i = 0; i < cnt; i++) {
            pos += pp[i].off;
            r1->f8[pos] = pp[i].val;
        }
    }
}
