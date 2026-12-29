/* Merged Pure-C TU: ovl01/game/ovl01_mod_181 (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u16 end_flag;
    s16 f02;
    s32 v1[3];
    s32 v2[3];
    u8 *pPri;
} RidEntry;
typedef struct {
    u8 f00;
    u8 f01[3];
    u8 rgb[3][3];
    u8 f0D[3];
    s16 pos[3][3];
    u16 f22[3];
} LitEntry;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    u8 *f14;
    u8 *f18;
} E64Hdr;
typedef struct {
    s32 f00;
    s32 f04;
    u8 f08[0x40];
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x14];
    s32 f6C;
    u8 pad70[0x40];
} OmdEntry;
typedef struct {
    u8 f00;
    u8 nCut;
    u8 nOmodel;
    u8 pad03[3];
    u8 f06;
    u8 pad07;
    u8 *pEdt;
    u8 pad0C[4];
    u8 *p10;
    u8 pad14[0x0C];
    u8 *pSca;
    RidEntry *pRid;
    u8 *pRvd;
    LitEntry *pLit;
    OmdEntry *pOmd;
    u8 *pFlr;
    u8 *pBlk;
    u8 *pMsg;
    u8 pad40[8];
    u8 *pScdX;
    u8 *pScd;
    u8 *p50;
    u8 pad54[0x14];
    RidEntry rid_buf[1];
} RdtHdr;
typedef struct {
    s32 f00;
    s32 f04;
    u8 pl_id;
    u8 pad09[0x1E7];
    u16 f1F0;
    u16 f1F2;
    u8 pad1F4[0x0A];
    u16 f1FE;
    u8 pad200[0x80];
    s32 f280;
    u8 pad284[0x30];
    u16 f2B4;
    u8 f2B6;
    u8 pad2B7[5];
} Player635b0;
typedef struct {
    s32 f00;
    u8 pad04[0x364];
} Work32;
typedef struct {
    u8 pad0[0x1827C];
    RdtHdr *rdt;
    u8 *rdt_base;
    u8 *rdt_end;
    Player635b0 *pPlayer;
    void **f1828C;
    u8 pad18290[0x1724];
    u16 (*f199B4)[16];
    u8 pad199B8[0x80];
    s32 f19A38;
    u32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
    u8 pad19A60[0x16];
    u8 f19A76;
    u8 pad19A77[9];
    Player635b0 player;
    void *f19D3C[33];
    u8 pad19DC0[0x482];
    s16 f1A242;
    s16 pad1A244;
    s16 f1A246;
    Work32 f1A248[32];
    Work32 *f20F48;
    u8 pad20F4C[0x24];
    u8 f20F70[0x51F];
    u8 f2148F;
    u16 f21490;
    u8 pad21492[8];
    u16 f2149A;
    u8 pad2149C[0x15C];
    s16 stage;
    s16 room;
    s16 cut;
    u8 pad215FE[0x0A];
    s16 pl_id;
    u8 pad2160A[0x1FE];
    u32 flags[16];
    u8 pad21848[0x11A];
    u8 f21962;
} Sys635b0;
typedef struct {
    u8 pad[0x18280];
    s32 unk18280;
} S_800c76b0;
typedef struct {
    u32 off0;
    u32 off1;
} Pair65034;
typedef struct {
    u32 f0;
    u32 f4;
} Hdr65034;
typedef struct {
    u8 pad0[0x60];
    Hdr65034 *f60;
} Sub65034;
typedef struct {
    u8 pad0[0x1827C];
    Sub65034 *f1827C;
    u8 pad18280[0x17B8];
    s32 f19A38;
} S_c76b0;
typedef struct {
    u32 f0;
    u32 f4;
    u8 f8;
    u8 pad9[0x1A1];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s8 f1E8;
    u8 pad1E9[0xB];
    s16 f1F4;
    u16 f1F6;
    u8 pad1F8[0x70];
    u16 f268;
} Ent65220;
typedef void (*EntFn)(Ent65220 *);
typedef struct {
    u8 pad0[0x18288];
    Ent65220 *cur;
    Ent65220 **end;
    u8 pad18290[0x17D0];
    u32 f19A60;
    u8 pad19A64[0x35C];
    EntFn fn_tbl[1];
} S_c76b0_u3;

extern u16 g_vram_tex_page_id;
extern u8 **k_rdt_esp_id_list_ptrs[];
extern u16 **k_rdt_pr2_rom_id_ptrs[];
extern u16 *k_rdt_edt_rom_id_ptrs[];
extern u8 *k_rdt_reverb_preset_ptrs[];
extern s32 g_rdt_last_free_mem_bytes;
extern u16 k_rdt_e64_rom_id_table[];
extern s32 g_rdt_min_free_mem_bytes;
extern u8 g_rdt_load_step_counters[];
extern u8 g_rdt_load_step_depth;
extern OmdEntry *g_rdt_rand_item_omd_buf;
extern s32 g_scd_col_chg_anim_timer;
extern u16 g_snd_door_edh_loaded_flag;
extern E64Hdr g_esprnd_tex_descriptors[];
extern u16 *k_rdt_rid_rom_id_ptrs[];
extern u16 *k_rdt_rvd_rom_id_ptrs[];
extern u16 *k_rdt_blk_rom_id_ptrs[];
extern u16 *k_rdt_flr_rom_id_ptrs[];
extern u16 *k_rdt_lit_rom_id_ptrs[];
extern u16 *k_rdt_sca_rom_id_ptrs[];
extern u16 *k_rdt_scdx_rom_id_ptrs[];
extern u16 *k_rdt_scd_scen_a_rom_id_ptrs[];
extern u16 *k_rdt_scd_scen_b_rom_id_ptrs[];
extern u16 *k_rdt_msg_rom_id_ptrs[];
extern u8 ***k_rdt_omd_list_ptrs[];
extern u8 k_rdt_rand_item_omd_list[];
extern u8 g_stat_work_room_entered_flag;
extern u8 g_gameloop_ctrl[];
extern u8 g_rdt_room_load_pad_flag;
extern Ent65220 *g_npc_enemy_ptr_list[];

extern s32 rom_archive_load_entry(s32, void *, u32, const char *);
extern void em_mgr_post_init_noop(void);
extern void actor_load_room_event_anim(void);
extern void actor_bind_room_event_anim(void);
extern s32 esp_room_init(void);
extern void esp_copy_palette_with_blood_mode(void *, void *, u32, s32, s32);
extern void pl_init_model_and_state(void *);
extern void pl_main_update(void *);
extern s32 bg_mask_unpack_pr2(void *, s32);
extern void scd_reset_room_objects(void);
extern void scd_run_room_init_scripts(void);
extern void scd_randomize_room_items(void);
extern void bgm_ctrl_load_player_se_bank(u8, s32);
extern void bgm_ctrl_load_room_se_bank(void);
extern void bgm_ctrl_load_enemy_se_bank(void);
extern void bgm_ctrl_room_prepare_bgm(void);
extern void bgm_ctrl_room_start_bgm(void);
extern void camutil_zero_words(void *, s32);
extern void mdlutil_fixup_model_ptrs(void *);
extern s32 bitflag_test(void *, u32);
extern void camutil_switch_camera_cut(s32);
extern void t64rq_unregister_tex_range(u8 *, u8 *, const char *);
extern u8 *t64rq_load_texture_set(void *, void *, void *, s32, void *);
extern void t64rq_validate_mesh_tex_ids(void *, s32);
extern void statcore_swap_partner_inventory(s32);
extern void statcore_mark_room_visited(void);
extern void sram_clear_state_flags(void);
extern void bgm_ctrl_on_room_compact_noop(void);
extern void camutil_byte_copy(void *, void *, u32);
void rdt_room_init_enemies(void);

#define STEP() (g_rdt_load_step_counters[g_rdt_load_step_depth]++)
void rdt_room_load_all(void) {
    extern void task_sleep(s16);
    extern u8 *g_arena_room_scratch_buf;
    extern Sys635b0 g_game_state;

    Sys635b0 *g = &g_game_state;
    Player635b0 *pl;
    u32 i;
    s32 j;
    u8 *ptr;
    s32 sz;
    void **p_arr;

    pl = &g->player;
    g_rdt_load_step_depth = 0;
    g_rdt_load_step_counters[0] = 0;
    g_rdt_load_step_counters[1] = 0;
    g_rdt_load_step_counters[2] = 0;
    g_rdt_load_step_counters[3] = 0;
    g_rdt_load_step_counters[4] = 0;
    g_rdt_load_step_counters[5] = 0;
    g_rdt_load_step_counters[0] = 1;
    g->f19A38 = 0;
    pl->f280 = 0;
    g_rdt_load_step_counters[0] = 2;
    g->f19A5C &= 0xFFF00000;
    pl->f1F0 &= 0xF9FF;
    t64rq_unregister_tex_range(g_arena_room_scratch_buf, g_arena_room_scratch_buf + 0xAF800, "room");
    g_scd_col_chg_anim_timer = 0;
    g->rdt_end = g->rdt_base;
    g->rdt = (RdtHdr *)g->rdt_base;
    STEP();
    g_rdt_load_step_depth++;
    if (g->f19A3C & 0x02000000) {
        while (g_snd_door_edh_loaded_flag == 0) {
            task_sleep(1);
        }
    }
    bgm_ctrl_room_prepare_bgm();
    g_rdt_load_step_depth--;
    STEP();
    g->f1828C = &g->f19D3C[1];
    g->f19A76 = 0;
    i = 33;
    p_arr = &g->f19D3C[0];
    do {
        *p_arr++ = &g->f20F70[0];
        i--;
    } while (i != 0);
    g->f1A242 = 0;
    g->f1A246 = 0;
    g->f20F48 = &g->f1A248[0];
    do {
        g->f1A248[i].f00 = 0;
        i++;
    } while (i < 32);
    STEP();
    if (pl->pl_id != g->pl_id) {
        u32 old_pl;
        u32 next_pl;
        if (g->pl_id < 12) {
            if (g->pl_id & 1) {
                if (bitflag_test(g->flags, 6) != 0) {
                    g->pl_id = 9;
                }
            } else {
                if (bitflag_test(g->flags, 5) != 0) {
                    g->pl_id = 8;
                }
                if (bitflag_test(g->flags, 15) != 0) {
                    g->pl_id = 10;
                }
            }
        }
        old_pl = pl->pl_id;
        pl->pl_id = g->pl_id;
        statcore_swap_partner_inventory(g->pl_id);
        pl_init_model_and_state(pl);
        next_pl = (u16)g->pl_id;
        pl->f04 = 0;
        if (next_pl == 14 || next_pl == 15) {
            g->f2149A = g->player.f1F2;
            g->f2148F = g->player.f2B6;
            g->f21490 = g->player.f2B4;
            g->player.f2B6 = 0;
            g->player.f2B4 = 0;
            g->player.f1F2 = g->player.f1FE;
        } else if (old_pl >= 12) {
            g->player.f1F2 = g->f2149A;
            g->player.f2B6 = g->f2148F;
            g->player.f2B4 = g->f21490;
        }
        g_stat_work_room_entered_flag = 1;
        bgm_ctrl_load_player_se_bank(g->pl_id, 1);
    }
    STEP();
    g_rdt_room_load_pad_flag = 0;
    task_sleep(1);
    if ((i & 0x10000) || ((u32)pl & 0x10000)) {
        g_vram_tex_page_id = 0xD05;
    } else {
        g_vram_tex_page_id = 0xD05;
    }
    STEP();
    ptr = g->rdt_end;
    camutil_zero_words(g->rdt, 0x19);
    g->rdt->pRid = g->rdt->rid_buf;
    for (i = 0; i < 30; i++) {
    }
    g->rdt->pRid[i].end_flag = 0;
    STEP();
    sz = rom_archive_load_entry(k_rdt_rid_rom_id_ptrs[g->stage][g->room], g->rdt->rid_buf, 1, "RID");
    if (((u32)ptr << 1) & 1U) { sz = sz + 1; sz = sz + 1; sz = sz + 1; sz = sz + 1; g_scd_col_chg_anim_timer = sz; }
    if (sz <= 0) {
        RidEntry *rid = g->rdt->rid_buf;
        RdtHdr *hdr = (RdtHdr *)ptr;
        camutil_zero_words(ptr, 0x19);
        for (g->rdt->nCut = 0; g->rdt->nCut < 16; g->rdt->nCut++) {
            if (g->f199B4[g->room][g->rdt->nCut] == 8) {
                break;
            }
        }
        hdr->nCut = g->rdt->nCut;
        for (i = 0; i < g->rdt->nCut; i++) {
            rid->end_flag = 0;
            rid->f02 = 0x683C;
            for (j = 0; j < 3; j++) {
                rid->v1[j] = 1000;
                rid->v2[j] = 100;
            }
            rid++;
        }
        rid[-1].end_flag = 1;
        ptr += (hdr->nCut << 5) + 0x64;
    } else {
        ptr += sz + 0x60;
        g->rdt->nCut = ((u8 *)g->rdt)[sz + 0x67];
    }
    {
        RidEntry *rid = g->rdt->pRid;
        for (i = 0; rid[i].end_flag != 1; i++) {
        }
        if ((s32)i != g->rdt->nCut - 1) {
            return;
        }
    }
    if ((u32)ptr & 7) {
        ptr = (u8 *)(((u32)ptr + 7) & ~7);
    }
    STEP();
    sz = rom_archive_load_entry(k_rdt_flr_rom_id_ptrs[g->stage][g->room], ptr, 1, "FLR");
    g->rdt->pFlr = ptr;
    if (sz >= 0) {
        ptr += sz;
    }
    if ((u32)ptr & 7) {
        ptr = (u8 *)(((u32)ptr + 7) & ~7);
    }
    STEP();
    sz = rom_archive_load_entry(k_rdt_sca_rom_id_ptrs[g->stage][g->room], ptr, 1, "SCA");
    g->rdt->pSca = ptr;
    if (sz > 0) {
        ptr += sz;
    } else {
        ptr += 4;
        *(s32 *)ptr = 1;
        ptr += 12;
    }
    STEP();
    if ((u32)ptr & 7) {
        ptr = (u8 *)(((u32)ptr + 7) & ~7);
    }
    sz = rom_archive_load_entry(k_rdt_rvd_rom_id_ptrs[g->stage][g->room], ptr, 1, "RVD");
    g->rdt->pRvd = ptr;
    if (sz <= 0) {
        u8 *p = g->rdt->pRvd;
        sz = 0;
        i = 0;
        while (1) {
            u32 k;
            if (i >= g->rdt->nCut) {
                break;
            }
            for (k = 0; k < 2; k++) {
                p[0] = 1;
                p[1] = 0xFF;
                p[2] = i;
                p[3] = k;
                *(s16 *)(p + 4) = -25000;
                *(s16 *)(p + 6) = -25000;
                *(s16 *)(p + 8) = -25000;
                *(s16 *)(p + 10) = -21000;
                *(s16 *)(p + 12) = -21000;
                *(s16 *)(p + 14) = -21000;
                *(s16 *)(p + 16) = -21000;
                *(s16 *)(p + 18) = -25000;
                p += 0x14;
                sz += 0x14;
            }
            i++;
        }
        *(s32 *)p = -1;
        sz += 4;
    }
    ptr += sz;
    g->rdt->pLit = (LitEntry *)ptr;
    STEP();
    sz = rom_archive_load_entry(k_rdt_lit_rom_id_ptrs[g->stage][g->room], ptr, 1, "LIT");
    if (sz <= 0) {
        g->rdt->pLit = (LitEntry *)ptr;
        i = 0;
        while (1) {
            u32 k;
            if (i >= g->rdt->nCut) {
                break;
            }
            g->rdt->pLit[i].f00 = 1;
            for (k = 0; k < 3; k++) {
                g->rdt->pLit[i].f01[k] = 1;
                g->rdt->pLit[i].rgb[k][0] = 0x80;
                g->rdt->pLit[i].rgb[k][1] = 0x80;
                g->rdt->pLit[i].rgb[k][2] = 0x80;
                g->rdt->pLit[i].pos[k][0] = 1500;
                g->rdt->pLit[i].pos[k][1] = 1500;
                g->rdt->pLit[i].pos[k][2] = 1500;
                g->rdt->pLit[i].f0D[k] = 0x3F;
                g->rdt->pLit[i].f22[k] = 2000;
            }
            ptr += 0x28;
            i++;
        }
    } else {
        ptr += sz;
    }
    if ((u32)ptr & 7) {
        ptr = (u8 *)(((u32)ptr + 7) & ~7);
    }
    g->rdt->pScdX = ptr;
    STEP();
    sz = rom_archive_load_entry(k_rdt_scdx_rom_id_ptrs[g->stage][g->room], ptr, 1, "SCD (X)");
    if (sz > 0) {
        ptr += sz;
    } else {
        *(s32 *)ptr = 0x60004;
        *(s32 *)(ptr + 4) = 0x10001;
        ptr += 8;
    }
    if ((u32)ptr & 7) {
        ptr = (u8 *)(((u32)ptr + 7) & ~7);
    }
    STEP();
    g->rdt->pScd = ptr;
    {
        s32 id;
        if (g_game_state.f19A5C >= 0) {
            id = k_rdt_scd_scen_a_rom_id_ptrs[g->stage][g->room];
        } else {
            id = k_rdt_scd_scen_b_rom_id_ptrs[g->stage][g->room];
        }
        sz = rom_archive_load_entry(id, ptr, 1, "SCD");
    }
    if (sz > 0) {
        ptr += sz;
    } else {
        *(s32 *)ptr = 0x60004;
        *(s32 *)(ptr + 4) = 0x10001;
        ptr += 8;
    }
    if ((u32)ptr & 7) {
        ptr = (u8 *)(((u32)ptr + 7) & ~7);
    }
    STEP();
    i = 0;
    while (1) {
        if (i >= g->rdt->nCut) {
            break;
        }
        if (k_rdt_pr2_rom_id_ptrs[g->stage][g->room][i] != 0xFFFF) {
            s32 len = rom_archive_load_entry(k_rdt_pr2_rom_id_ptrs[g->stage][g->room][i], ptr, 0x80000000, "PR2");
            g->rdt->pRid[i].pPri = ptr;
            len = bg_mask_unpack_pr2(ptr, len) + 7;
            ptr = (u8 *)(((u32)ptr + len) & ~7);
        } else {
            g->rdt->pRid[i].pPri = (u8 *)-1;
        }
        i++;
    }
    STEP();
    sz = rom_archive_load_entry(k_rdt_blk_rom_id_ptrs[g->stage][g->room], ptr, 1, "BLK");
    STEP();
    g->rdt->pBlk = ptr;
    if (sz > 0) {
        ptr += sz;
    }
    if ((u32)ptr & 7) {
        ptr = (u8 *)(((u32)ptr + 7) & ~7);
    }
    if (k_rdt_esp_id_list_ptrs[g->stage][g->room] != 0) {
        g->rdt->p50 = k_rdt_esp_id_list_ptrs[g->stage][g->room];
    } else {
        *(s32 *)ptr = -1;
        g->rdt->p50 = ptr;
        ptr += 8;
    }
    if ((u32)ptr & 7) {
        ptr = (u8 *)(((u32)ptr + 7) & ~7);
    }
    STEP();
    i = 0;
    while (1) {
        if (i >= 8) {
            break;
        }
        if (k_rdt_e64_rom_id_table[i] != 0xFFFF) {
            u8 *src;
            u8 *dst;
            u32 sz1;
            s32 sz2;
            sz = rom_archive_load_entry(k_rdt_e64_rom_id_table[i], ptr, 0x80000000, "E64");
            g_esprnd_tex_descriptors[i] = *(E64Hdr *)ptr;
            dst = (u8 *)(((u32)ptr + 0x1B) & ~7);
            g_esprnd_tex_descriptors[i].f14 = dst;
            src = ptr + 0x14;
            sz1 = (u32)(g_esprnd_tex_descriptors[i].f04 * g_esprnd_tex_descriptors[i].f08) >> 1;
            sz2 = g_esprnd_tex_descriptors[i].f0C * g_esprnd_tex_descriptors[i].f10 * 2;
            if (src != dst) {
                u32 k = sz1 + sz2;
                while (--k != (u32)-1) {
                    dst[k] = src[k];
                }
            }
            src = g_esprnd_tex_descriptors[i].f14;
            src += sz1;
            dst = (u8 *)(((u32)src + 7) & ~7);
            g_esprnd_tex_descriptors[i].f18 = dst;
            esp_copy_palette_with_blood_mode(dst, src, g_esprnd_tex_descriptors[i].f0C * 2, sz2, i);
            ptr = g_esprnd_tex_descriptors[i].f18 + sz2;
        }
        if ((u32)ptr & 7) {
            ptr = (u8 *)(((u32)ptr + 7) & ~7);
        }
        i++;
    }
    STEP();
    if (k_rdt_esp_id_list_ptrs[g->stage][g->room] != 0) {
        s32 idx = 0;
        while (1) {
            if (idx >= 8) {
                break;
            }
            i = k_rdt_esp_id_list_ptrs[g->stage][g->room][idx];
            if (i == 0xFF) {
                break;
            }
            sz = rom_archive_load_entry(k_rdt_e64_rom_id_table[i], ptr, 0x80000000, "E64");
            if (sz >= 0) {
                u8 *src;
                u8 *dst;
                u32 sz1;
            s32 sz2;
                g_esprnd_tex_descriptors[i] = *(E64Hdr *)ptr;
                dst = (u8 *)(((u32)ptr + 0x1B) & ~7);
                g_esprnd_tex_descriptors[i].f14 = dst;
                src = ptr + 0x14;
                sz1 = (u32)(g_esprnd_tex_descriptors[i].f04 * g_esprnd_tex_descriptors[i].f08) >> 1;
                sz2 = g_esprnd_tex_descriptors[i].f0C * g_esprnd_tex_descriptors[i].f10 * 2;
                if (src != dst) {
                    u32 k = sz1 + sz2;
                    while (--k != (u32)-1) {
                        dst[k] = src[k];
                    }
                }
                { u8 *s2 = g_esprnd_tex_descriptors[i].f14;
                s2 += sz1;
                dst = (u8 *)(((u32)s2 + 7) & ~7);
                g_esprnd_tex_descriptors[i].f18 = dst;
                esp_copy_palette_with_blood_mode(dst, s2, g_esprnd_tex_descriptors[i].f0C * 2, sz2, i); }
                ptr = g_esprnd_tex_descriptors[i].f18 + sz2;
            }
            if ((u32)ptr & 7) {
                ptr = (u8 *)(((u32)ptr + 7) & ~7);
            }
            idx++;
        }
    }
    STEP();
    if (k_rdt_msg_rom_id_ptrs[g->stage][g->room] != 0xFFFF) {
        sz = rom_archive_load_entry(k_rdt_msg_rom_id_ptrs[g->stage][g->room], ptr, 1, "MSG");
        g->rdt->pMsg = ptr;
    }
    STEP();
    if (sz >= 0) {
        ptr += sz;
    }
    {
        u16 *p_id = (u16 *)k_rdt_omd_list_ptrs[(g_game_state.f19A5C & 0x80000000) != 0][g->stage][g->room];
        g->rdt->nOmodel = ((u8 *)p_id)[1];
        STEP();
        p_id++;
        if (g->rdt->nOmodel != 0) {
            OmdEntry *omd = (OmdEntry *)ptr;
            s32 prev_48 = 0;
            s32 prev_4C = 0;
            u16 prev_id1 = 0xFFFF;
            u32 k_ffff = 0xFFFF;
            s32 prev_54 = 0;
            g->rdt->pOmd = omd;
            ptr += g->rdt->nOmodel * sizeof(OmdEntry);
            i = 0;
            while (1) {
                u16 id1;
                u16 id2;
                if (i >= g->rdt->nOmodel) {
                    break;
                }
                id1 = *p_id++;
                id2 = *p_id++;
                if (id1 < 0xFFF0) {
                    if (id1 == prev_id1) {
                        omd->f54 = prev_54;
                    } else {
                        ptr = (u8 *)(((u32)ptr + 7) & ~7);
                        omd->f54 = (s32)ptr;
                        sz = rom_archive_load_entry(id1, ptr, 1, "OMD");
                        if (sz > 0) {
                            ptr += sz;
                            mdlutil_fixup_model_ptrs((void *)omd->f54);
                            prev_id1 = id1;
                            prev_54 = omd->f54;
                        } else {
                            omd->f54 = 0;
                        }
                    }
                } else {
                    omd->f54 = 0;
                }
                if (id2 < 0xFFF0) {
                    if (id2 == (u32)k_ffff) {
                        omd->f48 = prev_48;
                        omd->f4C = prev_4C;
                    } else {
                        if (omd->f54 != 0) {
                            t64rq_validate_mesh_tex_ids(omd->f08, id2);
                        }
                        ptr = t64rq_load_texture_set(ptr, &omd->f48, &omd->f4C, id2, omd->f08);
                        prev_48 = omd->f48;
                        prev_4C = omd->f4C;
                    }
                } else {
                    omd->f48 = 0;
                    omd->f4C = 0;
                }
                omd->f00 = 0;
                omd->f6C = -1;
                omd++;
                i++;
            }
        } else {
            g->rdt->pOmd = 0;
        }
    }
    {
        u16 *p_id;
        u8 cnt;
        STEP();
        p_id = (u16 *)k_rdt_rand_item_omd_list;
        cnt = ((u8 *)p_id)[1];
        p_id++;
        if (cnt != 0) {
            OmdEntry *omd;
            s32 prev_48;
            s32 prev_4C;
            u16 prev_id1;
            u32 k_ffff = 0xFFFF;
            s32 prev_54;
            g_rdt_rand_item_omd_buf = (OmdEntry *)ptr;
            omd = (OmdEntry *)ptr;
            ptr += cnt * sizeof(OmdEntry);
            prev_48 = 0;
            prev_4C = 0;
            prev_id1 = 0xFFFF;
            prev_54 = 0;
            i = 0;
            while (1) {
                u16 id1;
                u16 id2;
                if (i >= cnt) {
                    break;
                }
                id1 = *p_id++;
                id2 = *p_id++;
                omd->f6C = -1;
                if (id1 < 0xFFF0) {
                    if (id1 == prev_id1) {
                        omd->f54 = prev_54;
                    } else {
                        ptr = (u8 *)(((u32)ptr + 7) & ~7);
                        omd->f54 = (s32)ptr;
                        sz = rom_archive_load_entry(id1, ptr, 1, "OMD");
                        if (sz > 0) {
                            ptr += sz;
                            mdlutil_fixup_model_ptrs((void *)omd->f54);
                            prev_id1 = id1;
                            prev_54 = omd->f54;
                        } else {
                            omd->f54 = 0;
                        }
                    }
                } else {
                    omd->f54 = 0;
                }
                if (id2 < 0xFFF0) {
                    if (id2 == (u32)k_ffff) {
                        omd->f48 = prev_48;
                        omd->f4C = prev_4C;
                    } else {
                        if (omd->f54 != 0) {
                            t64rq_validate_mesh_tex_ids(omd->f08, id2);
                        }
                        ptr = t64rq_load_texture_set(ptr, &omd->f48, &omd->f4C, id2, omd->f08);
                        prev_48 = omd->f48;
                        prev_4C = omd->f4C;
                    }
                } else {
                    omd->f48 = 0;
                    omd->f4C = 0;
                }
                omd->f00 = 0;
                omd++;
                i++;
            }
            if (((u32)ptr << 1) & 1U) { g_scd_col_chg_anim_timer = (s32)omd; g_scd_col_chg_anim_timer = (s32)omd; g_scd_col_chg_anim_timer = (s32)omd; g_scd_col_chg_anim_timer = (s32)omd; g_scd_col_chg_anim_timer = (s32)omd; g_scd_col_chg_anim_timer = (s32)omd; g_scd_col_chg_anim_timer = (s32)omd; g_scd_col_chg_anim_timer = (s32)omd; g_scd_col_chg_anim_timer = (s32)omd; g_scd_col_chg_anim_timer = (s32)omd; g_scd_col_chg_anim_timer = (s32)omd; g_scd_col_chg_anim_timer = (s32)omd; }
        } else {
            g_rdt_rand_item_omd_buf = 0;
        }
    }
    STEP();
    if ((u32)ptr & 7) {
        ptr = (u8 *)(((u32)ptr + 7) & ~7);
    }
    g->rdt->pEdt = ptr;
    ptr += rom_archive_load_entry(k_rdt_edt_rom_id_ptrs[g->stage][g->room], ptr, 1, "EDT");
    g->rdt_end = ptr;
    STEP();
    actor_load_room_event_anim();
    STEP();
    if (!(g_game_state.f19A3C & 0x02000000)) {
        camutil_switch_camera_cut(g->cut);
    }
    STEP();
    esp_room_init();
    STEP();
    g->rdt->f06 = k_rdt_reverb_preset_ptrs[g->stage][g->room];
    bgm_ctrl_load_room_se_bank();
    STEP();
    scd_reset_room_objects();
    STEP();
    STEP();
    bgm_ctrl_room_start_bgm();
    STEP();
    if (g->rdt->p10 != 0) {
        g->rdt_end = g->rdt->p10;
    }
    STEP();
    g->pPlayer = &g->player;
    g->player.f04 = 0;
    pl_main_update(&g->player);
    STEP();
    scd_run_room_init_scripts();
    STEP();
    bgm_ctrl_load_enemy_se_bank();
    STEP();
    actor_bind_room_event_anim();
    STEP();
    em_mgr_post_init_noop();
    STEP();
    rdt_room_init_enemies();
    STEP();
    while (g_gameloop_ctrl[0x78F] != 0) {
        task_sleep(1);
    }
    STEP();
    statcore_mark_room_visited();
    STEP();
    if (g_game_state.f21962 & 0xF0) {
        scd_randomize_room_items();
    }
    STEP();
    {
        s32 *p_d0 = &g_rdt_last_free_mem_bytes;
        u8 *end_adj = g->rdt_end - 0xAF800;
        s32 free_mem = g_arena_room_scratch_buf - end_adj;
        *p_d0 = free_mem;
        if (free_mem > 0) {
            if (free_mem < g_rdt_min_free_mem_bytes) {
                g_rdt_min_free_mem_bytes = free_mem;
            }
        } else {
            g_rdt_min_free_mem_bytes = free_mem;
        }
    }
}

void rdt_room_reset_heap(void) {
    extern void task_sleep(s32);
    extern s32 g_arena_room_scratch_buf;
    extern S_800c76b0 g_game_state;

    sram_clear_state_flags();
    g_game_state.unk18280 = g_arena_room_scratch_buf;
    task_sleep(1);
}

#define HDR (g->f1827C->f60)
#define ENT(h, idx) ((Pair65034 *)((u8 *)((Pair65034 *)(h) + (idx)) + (h)->f0))
void rdt_room_compact_models(void) {
    extern S_c76b0 g_game_state;

    S_c76b0 *g = &g_game_state;
    Hdr65034 *h = HDR;
    u32 i;
    u32 dst_idx;
    u32 cnt;
    u32 dst_off;

    if (h == NULL) {
        return;
    }
    i = 0;
    dst_idx = 0;
    cnt = h->f4;
    dst_off = ENT(h, 0)->off0;
    for (; ; ) {
        u32 src_off;
        if (i >= cnt) {
            break;
        }
        src_off = ENT(HDR, i)->off0;
        if (g->f19A38 >= 0) {
            if (dst_off != src_off) {
                u32 len;
                u32 diff;
                if (i == cnt - 1) {
                    len = HDR->f0 - src_off;
                } else {
                    len = ENT(HDR, i)[1].off1 - src_off;
                }
                camutil_byte_copy((u8 *)HDR + dst_off, (u8 *)HDR + src_off, len);
                diff = src_off - dst_off;
                ENT(HDR, dst_idx)->off0 = ENT(HDR, i)->off0 - diff;
                ((Pair65034 *)(HDR->f0 + (u32)((Pair65034 *)HDR + dst_idx)))->off1 =
                    ((Pair65034 *)(HDR->f0 + (u32)((Pair65034 *)HDR + i)))->off1 - diff;
            }
            if (i != cnt - 1) {
                dst_off += ENT(HDR, i)[1].off0 - src_off;
            } else {
                dst_off += HDR->f0 - src_off;
            }
            dst_idx++;
        }
        g->f19A38 <<= 1;
        i++;
    }
    camutil_byte_copy((u8 *)HDR + dst_off, (u8 *)HDR + HDR->f0, dst_idx * 8);
    HDR->f0 = dst_off;
    HDR->f4 = dst_idx;
    bgm_ctrl_on_room_compact_noop();
}

void rdt_room_init_enemies(void) {
    extern S_c76b0_u3 g_game_state;

    Ent65220 **pp;
    s32 flag;

    if (g_game_state.f19A60 & 0x20000000) {
        g_game_state.f19A60 &= ~0x20000000;
        flag = 1;
    } else {
        flag = 0;
    }
    pp = g_npc_enemy_ptr_list;
    if (pp != g_game_state.end) {
        do {
            Ent65220 *ent = *pp;
            g_game_state.cur = ent;
            if (ent->f0 & 1) {
                u16 tmp = ent->f1AA;
                s32 f1f4 = ent->f1F4;
                u32 saved;
                ent->f1AA = tmp & 0x7FFF;
                saved = (u16)(tmp & 0x8000);
                g_game_state.fn_tbl[ent->f8 - 0x10](ent);
                if (f1f4 != 0) {
                    ent->f4 = (((f1f4 & 0xFF00) - 0x100) << 8) | 0x04000000;
                    ent->f1E8 = f1f4;
                    ent->f268 = ent->f1F6;
                    g_game_state.fn_tbl[ent->f8 - 0x10](ent);
                }
                ent->f1AA |= saved;
            }
            pp++;
        } while (pp != g_game_state.end);
    }
    if (flag) {
        g_game_state.f19A60 |= 0x20000000;
    }
}
