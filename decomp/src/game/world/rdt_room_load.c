/* game/world/rdt_room_load.c (4 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define RDT_STATUS_FLAGS_KEEP_MASK    0xFFF00000
#define RDT_PL_ACTION_FLAGS_KEEP_MASK 0xF9FF
#define RDT_ROOM_SCRATCH_SIZE         0xAF800
#define RDT_SYS_FLAG_DOOR_TRANSITION  0x02000000
#define RDT_HIGH_BIT_CHECK            0x10000
#define RDT_VRAM_TEX_PAGE_INIT        0xD05
#define RDT_HDR_ZERO_WORDS            0x19
#define RDT_DEFAULT_CAM_FOV           0x683C
#define RDT_HDR_SIZE_FALLBACK         0x64
#define RDT_HDR_RID_OFFSET            0x60
#define RDT_HDR_NCUT_OFFSET           0x67
#define RDT_DEFAULT_LIGHT_RGB         0x80
#define RDT_DEFAULT_LIGHT_BRIGHT      0x3F
#define RDT_LIT_ENTRY_SIZE            0x28
#define RDT_SCD_STUB_OFFSETS          0x60004
#define RDT_SCD_STUB_RET_OPS          0x10001
#define RDT_E64_HDR_ALIGN_OFF         0x1B
#define RDT_E64_HDR_SIZE              0x14
#define RDT_OMD_INVALID_MIN           0xFFF0
#define RDT_GAMELOOP_ASYNC_BUSY_OFF   0x78F
#define RDT_CONFIG_RANDOMIZE_MASK     0xF0
#define RDT_SYS_FLAG_ENEMY_FREEZE     0x20000000
#define RDT_ENEMY_INIT_SUB_MASK       0xFF00
#define RDT_ENEMY_INIT_SUB_BIAS       0x100
#define RDT_ENEMY_INIT_RTN_BASE       0x04000000
#define RDT_ACTOR_PTR_SLOT_COUNT      33
#define RDT_OBJ_WORK_SLOT_COUNT       32
#define RDT_PL_ID_SPECIAL_MIN         12
#define RDT_SCEN_FLAG_COSTUME_ALT     15
#define RDT_PL_ID_LEON_ALT_COSTUME    10
#define RDT_PL_ID_PARTNER_A           14
#define RDT_PL_ID_PARTNER_B           15
#define RDT_RID_CLEAR_COUNT           30
#define RDT_MAX_FALLBACK_CUTS         16
#define RDT_FALLBACK_CAM_EYE_COORD    1000
#define RDT_FALLBACK_CAM_AT_COORD     100
#define RDT_FALLBACK_SCA_HDR_TAIL     12
#define RDT_FALLBACK_RVD_MIN_COORD    (-25000)
#define RDT_FALLBACK_RVD_MAX_COORD    (-21000)
#define RDT_FALLBACK_LIGHT_POS        1500
#define RDT_FALLBACK_LIGHT_RADIUS     2000

typedef struct {
    u8 be_flg;
    u8 floor_id;
    u8 from_cut;
    u8 to_cut;
    s16 x1;
    s16 z1;
    s16 x2;
    s16 z2;
    s16 x3;
    s16 z3;
    s16 x4;
    s16 z4;
} RvdCamZoneEntry;
typedef struct {
    s32 offsets_word;
    s32 ret_ops_word;
} ScdEmptyStub;
typedef struct {
    u16 end_flag;
    s16 fov;
    s32 v1[3];
    s32 v2[3];
    F5_PTR_CELL(u8) pPri;
} RidEntry;
typedef struct {
    u8 ambient_mode;
    u8 light_types[3];
    u8 rgb[3][3];
    u8 light_bright[3];
    s16 pos[3][3];
    u16 light_radius[3];
} LitEntry;
typedef struct {
    s32 flags;
    s32 width;
    s32 height;
    s32 clut_w;
    s32 clut_h;
    F5_PTR_CELL(u8) pixel_ptr;
    F5_PTR_CELL(u8) clut_ptr;
} E64Hdr;
typedef struct {
    s32 flags;
    s32 reserved04;
    u8 tex_info[0x40];
    s32 tex_handle_a;
    s32 tex_handle_b;
    s32 reserved50;
    s32 model_ptr;
    u8 pad58[0x14];
    s32 slot_id;
    u8 pad70[0x40];
} OmdEntry;
typedef struct {
    u8 nSprite;
    u8 nCut;
    u8 nOmodel;
    u8 pad03[3];
    u8 reverb_preset;
    F5_PTR_CELL(u8) pEdt;
    u8 pad0C[4];
    F5_PTR_CELL(u8) pEndOverride;
    u8 pad14[0x0C];
    F5_PTR_CELL(u8) pSca;
    F5_PTR_CELL(RidEntry) pRid;
    F5_PTR_CELL(u8) pRvd;
    F5_PTR_CELL(LitEntry) pLit;
    F5_PTR_CELL(OmdEntry) pOmd;
    F5_PTR_CELL(u8) pFlr;
    F5_PTR_CELL(u8) pBlk;
    F5_PTR_CELL(u8) pMsg;
    u8 pad40[8];
    F5_PTR_CELL(u8) pScdX;
    F5_PTR_CELL(u8) pScd;
    F5_PTR_CELL(u8) pEspIds;
    u8 pad54[0x14];
    RidEntry rid_buf[1];
} RdtHdr;
typedef struct {
    s32 flags;
    s32 state_word;
    u8 pl_id;
    u8 pad09[0x1E7];
    u16 action_flags;
    u16 hp;
    u8 pad1F4[0x0A];
    u16 max_hp;
    u8 pad200[0x80];
    s32 room_ptr;
    u8 pad284[0x30];
    u16 equip_item;
    u8 equip_slot;
    u8 pad2B7[5];
} RdtPlayerWork;
typedef struct {
    s32 flags;
    u8 pad04[0x364];
} RdtObjectWork;
typedef u16 RdtCamCutRow[16];
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(RdtHdr) rdt;
    F5_PTR_CELL(u8) rdt_base;
    F5_PTR_CELL(u8) rdt_end;
    F5_PTR_CELL(RdtPlayerWork) pPlayer;
    F5_PTR_CELL(F5_PTR_CELL(void)) actor_list_end;
    u8 pad18290[0x1724];
    F5_PTR_CELL(RdtCamCutRow) cam_cut_flags;
    u8 pad199B8[0x80];
    s32 model_compact_mask;
    u32 sys_flags;
    u8 pad19A40[0x1C];
    s32 status_flags;
    u8 pad19A60[0x16];
    u8 active_em_count;
    u8 pad19A77[9];
    RdtPlayerWork player;
    F5_PTR_CELL(void) actor_ptrs[33];
    u8 pad19DC0[0x482];
    s16 item_work_cnt;
    s16 pad1A244;
    s16 obj_work_cnt;
    RdtObjectWork obj_works[32];
    F5_PTR_CELL(RdtObjectWork) obj_work_cur;
    u8 pad20F4C[0x24];
    u8 dummy_actor_buf[0x51F];
    u8 saved_equip_slot;
    u16 saved_equip_item;
    u8 pad21492[8];
    u16 saved_player_hp;
    u8 pad2149C[0x15C];
    s16 stage;
    s16 room;
    s16 cut;
    u8 pad215FE[0x0A];
    s16 pl_id;
    u8 pad2160A[0x1FE];
    u32 flags[16];
    u8 pad21848[0x11A];
    u8 game_config_flags;
} RdtLoadGameState;
typedef struct {
    u8 pad[0x18280];
    s32 rdt_base;
} RdtHeapGameState;
typedef struct {
    u32 off0;
    u32 off1;
} RdtCompactEntry;
typedef struct {
    u32 table_off;
    u32 entry_cnt;
} RdtCompactHdr;
typedef struct {
    u8 pad0[0x60];
    F5_PTR_CELL(RdtCompactHdr) compact_hdr;
} RdtCompactRoot;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(RdtCompactRoot) rdt_root;
    u8 pad18280[0x17B8];
    s32 model_compact_mask;
} RdtCompactGameState;
typedef struct {
    u32 flags;
    u32 state_word;
    u8 actor_id;
    u8 pad9[0x1A1];
    u16 spawn_flags;
    u8 pad1AC[0x3C];
    s8 anim_id;
    u8 pad1E9[0xB];
    s16 init_anim_state;
    u16 init_pose_param;
    u8 pad1F8[0x70];
    u16 pose_param;
} RdtEnemyInitActor;
typedef void (*RdtEnemyInitFn)(RdtEnemyInitActor *);
typedef struct {
    u8 pad0[0x18288];
    F5_PTR_CELL(RdtEnemyInitActor) cur;
    F5_PTR_CELL(F5_PTR_CELL(RdtEnemyInitActor)) end;
    u8 pad18290[0x17D0];
    u32 sys_flags_b;
    u8 pad19A64[0x35C];
    F5_FPTR_CELL(RdtEnemyInitFn) fn_tbl[1];
} RdtEnemyInitGameState;

extern u16 g_vram_tex_page_id;
extern F5_PTR_CELL(F5_PTR_CELL(u8)) k_rdt_esp_id_list_ptrs[];
extern F5_PTR_CELL(F5_PTR_CELL(u16)) k_rdt_pr2_rom_id_ptrs[];
extern F5_PTR_CELL(u16) k_rdt_edt_rom_id_ptrs[];
extern F5_PTR_CELL(u8) k_rdt_reverb_preset_ptrs[];
extern s32 g_rdt_last_free_mem_bytes;
extern u16 k_rdt_e64_rom_id_table[];
extern s32 g_rdt_min_free_mem_bytes;
extern u8 g_rdt_load_step_counters[];
extern u8 g_rdt_load_step_depth;
extern F5_PTR_CELL(OmdEntry) g_rdt_rand_item_omd_buf;
extern s32 g_scd_col_chg_anim_timer;
extern u16 g_snd_door_edh_loaded_flag;
extern E64Hdr g_esprnd_tex_descriptors[];
extern F5_PTR_CELL(u16) k_rdt_rid_rom_id_ptrs[];
extern F5_PTR_CELL(u16) k_rdt_rvd_rom_id_ptrs[];
extern F5_PTR_CELL(u16) k_rdt_blk_rom_id_ptrs[];
extern F5_PTR_CELL(u16) k_rdt_flr_rom_id_ptrs[];
extern F5_PTR_CELL(u16) k_rdt_lit_rom_id_ptrs[];
extern F5_PTR_CELL(u16) k_rdt_sca_rom_id_ptrs[];
extern F5_PTR_CELL(u16) k_rdt_scdx_rom_id_ptrs[];
extern F5_PTR_CELL(u16) k_rdt_scd_scen_a_rom_id_ptrs[];
extern F5_PTR_CELL(u16) k_rdt_scd_scen_b_rom_id_ptrs[];
extern F5_PTR_CELL(u16) k_rdt_msg_rom_id_ptrs[];
extern F5_PTR_CELL(F5_PTR_CELL(F5_PTR_CELL(u8))) k_rdt_omd_list_ptrs[];
extern u8 k_rdt_rand_item_omd_list[];
extern u8 g_stat_work_room_entered_flag;
extern u8 g_gameloop_ctrl[];
extern u8 g_rdt_room_load_pad_flag;
extern F5_PTR_CELL(RdtEnemyInitActor) g_npc_enemy_ptr_list[];
extern F5_PTR_CELL(u8) g_arena_room_scratch_buf;
extern RdtLoadGameState g_game_state;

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
extern s32 t64rq_validate_mesh_tex_ids(void *, s32);
extern void statcore_swap_partner_inventory(s32);
extern void statcore_mark_room_visited(void);
extern void sram_clear_state_flags(void);
extern void bgm_ctrl_on_room_compact_noop(void);
extern void camutil_byte_copy(void *, void *, u32);
extern void task_sleep(s32);
void rdt_room_init_enemies(void);

#define STEP() (g_rdt_load_step_counters[g_rdt_load_step_depth]++)
void rdt_room_load_all(void) {
    RdtLoadGameState *g = &g_game_state;
    RdtPlayerWork *pl;
    u32 i;
    s32 j;
    u8 *ptr;
    s32 sz;
    F5_PTR_CELL(void) *p_arr;

    pl = &g->player;
    g_rdt_load_step_depth = 0;
    g_rdt_load_step_counters[0] = 0;
    g_rdt_load_step_counters[1] = 0;
    g_rdt_load_step_counters[2] = 0;
    g_rdt_load_step_counters[3] = 0;
    g_rdt_load_step_counters[4] = 0;
    g_rdt_load_step_counters[5] = 0;
    g_rdt_load_step_counters[0] = 1;
    g->model_compact_mask = 0;
    pl->room_ptr = 0;
    g_rdt_load_step_counters[0] = 2;
    g->status_flags &= RDT_STATUS_FLAGS_KEEP_MASK;
    pl->action_flags &= RDT_PL_ACTION_FLAGS_KEEP_MASK;
    t64rq_unregister_tex_range(F5_PTR_GET(g_arena_room_scratch_buf, u8), F5_PTR_GET(g_arena_room_scratch_buf, u8) + RDT_ROOM_SCRATCH_SIZE, "room");
    g_scd_col_chg_anim_timer = 0;
    F5_PTR_SET(g->rdt_end, u8, F5_PTR_GET(g->rdt_base, u8));
    F5_PTR_SET(g->rdt, RdtHdr, (RdtHdr *)F5_PTR_GET(g->rdt_base, u8));
    STEP();
    g_rdt_load_step_depth++;
    if (g->sys_flags & RDT_SYS_FLAG_DOOR_TRANSITION) {
        while (g_snd_door_edh_loaded_flag == 0) {
            task_sleep(1);
        }
    }
    bgm_ctrl_room_prepare_bgm();
    g_rdt_load_step_depth--;
    STEP();
    F5_PTR_SET(g->actor_list_end, F5_PTR_CELL(void), &g->actor_ptrs[1]);
    g->active_em_count = 0;
    i = RDT_ACTOR_PTR_SLOT_COUNT;
    p_arr = &g->actor_ptrs[0];
    do {
        F5_PTR_SET(*p_arr++, void, &g->dummy_actor_buf[0]);
        i--;
    } while (i != 0);
    g->item_work_cnt = 0;
    g->obj_work_cnt = 0;
    F5_PTR_SET(g->obj_work_cur, RdtObjectWork, &g->obj_works[0]);
    do {
        g->obj_works[i].flags = 0;
        i++;
    } while (i < RDT_OBJ_WORK_SLOT_COUNT);
    STEP();
    if (pl->pl_id != g->pl_id) {
        u32 old_pl;
        u32 next_pl;
        if (g->pl_id < RDT_PL_ID_SPECIAL_MIN) {
            if (g->pl_id & 1) {
                if (bitflag_test(g->flags, 6) != 0) {
                    g->pl_id = 9;
                }
            } else {
                if (bitflag_test(g->flags, 5) != 0) {
                    g->pl_id = 8;
                }
                if (bitflag_test(g->flags, RDT_SCEN_FLAG_COSTUME_ALT) != 0) {
                    g->pl_id = RDT_PL_ID_LEON_ALT_COSTUME;
                }
            }
        }
        old_pl = pl->pl_id;
        pl->pl_id = g->pl_id;
        statcore_swap_partner_inventory(g->pl_id);
        pl_init_model_and_state(pl);
        next_pl = (u16)g->pl_id;
        pl->state_word = 0;
        if (next_pl == RDT_PL_ID_PARTNER_A || next_pl == RDT_PL_ID_PARTNER_B) {
            g->saved_player_hp = g->player.hp;
            g->saved_equip_slot = g->player.equip_slot;
            g->saved_equip_item = g->player.equip_item;
            g->player.equip_slot = 0;
            g->player.equip_item = 0;
            g->player.hp = g->player.max_hp;
        } else if (old_pl >= RDT_PL_ID_SPECIAL_MIN) {
            g->player.hp = g->saved_player_hp;
            g->player.equip_slot = g->saved_equip_slot;
            g->player.equip_item = g->saved_equip_item;
        }
        g_stat_work_room_entered_flag = 1;
        bgm_ctrl_load_player_se_bank(g->pl_id, 1);
    }
    STEP();
    g_rdt_room_load_pad_flag = 0;
    task_sleep(1);
    if ((i & RDT_HIGH_BIT_CHECK) || (F5_PTR_ADDR(pl) & RDT_HIGH_BIT_CHECK)) {
        g_vram_tex_page_id = RDT_VRAM_TEX_PAGE_INIT;
    } else {
        g_vram_tex_page_id = RDT_VRAM_TEX_PAGE_INIT;
    }
    STEP();
    ptr = F5_PTR_GET(g->rdt_end, u8);
    camutil_zero_words(F5_PTR_GET(g->rdt, RdtHdr), RDT_HDR_ZERO_WORDS);
    F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pRid, RidEntry, F5_PTR_GET(g->rdt, RdtHdr)->rid_buf);
    for (i = 0; i < RDT_RID_CLEAR_COUNT; i++) {
    }
    F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pRid, RidEntry)[i].end_flag = 0;
    STEP();
    sz = rom_archive_load_entry(F5_PTR_GET(k_rdt_rid_rom_id_ptrs[g->stage], u16)[g->room], F5_PTR_GET(g->rdt, RdtHdr)->rid_buf, 1, "RID");
    if ((F5_PTR_ADDR(ptr) << 1) & 1U) { sz = sz + 1; sz = sz + 1; sz = sz + 1; sz = sz + 1; g_scd_col_chg_anim_timer = sz; }
    if (sz <= 0) {
        RidEntry *rid = F5_PTR_GET(g->rdt, RdtHdr)->rid_buf;
        RdtHdr *hdr = (RdtHdr *)ptr;
        camutil_zero_words(ptr, RDT_HDR_ZERO_WORDS);
        for (F5_PTR_GET(g->rdt, RdtHdr)->nCut = 0; F5_PTR_GET(g->rdt, RdtHdr)->nCut < RDT_MAX_FALLBACK_CUTS; F5_PTR_GET(g->rdt, RdtHdr)->nCut++) {
            if (F5_PTR_GET(g->cam_cut_flags, RdtCamCutRow)[g->room][F5_PTR_GET(g->rdt, RdtHdr)->nCut] == 8) {
                break;
            }
        }
        hdr->nCut = F5_PTR_GET(g->rdt, RdtHdr)->nCut;
        for (i = 0; i < F5_PTR_GET(g->rdt, RdtHdr)->nCut; i++) {
            rid->end_flag = 0;
            rid->fov = RDT_DEFAULT_CAM_FOV;
            for (j = 0; j < 3; j++) {
                rid->v1[j] = RDT_FALLBACK_CAM_EYE_COORD;
                rid->v2[j] = RDT_FALLBACK_CAM_AT_COORD;
            }
            rid++;
        }
        rid[-1].end_flag = 1;
        ptr += (hdr->nCut << 5) + RDT_HDR_SIZE_FALLBACK;
    } else {
        ptr += sz + RDT_HDR_RID_OFFSET;
        F5_PTR_GET(g->rdt, RdtHdr)->nCut = ((u8 *)F5_PTR_GET(g->rdt, RdtHdr))[sz + RDT_HDR_NCUT_OFFSET];
    }
    {
        RidEntry *rid = F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pRid, RidEntry);
        for (i = 0; rid[i].end_flag != 1; i++) {
        }
        if ((s32)i != F5_PTR_GET(g->rdt, RdtHdr)->nCut - 1) {
            return;
        }
    }
    if (F5_PTR_ADDR(ptr) & 7) {
        ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
    }
    STEP();
    sz = rom_archive_load_entry(F5_PTR_GET(k_rdt_flr_rom_id_ptrs[g->stage], u16)[g->room], ptr, 1, "FLR");
    F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pFlr, u8, ptr);
    if (sz >= 0) {
        ptr += sz;
    }
    if (F5_PTR_ADDR(ptr) & 7) {
        ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
    }
    STEP();
    sz = rom_archive_load_entry(F5_PTR_GET(k_rdt_sca_rom_id_ptrs[g->stage], u16)[g->room], ptr, 1, "SCA");
    F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pSca, u8, ptr);
    if (sz > 0) {
        ptr += sz;
    } else {
        ptr += 4;
        *(s32 *)ptr = 1;
        ptr += RDT_FALLBACK_SCA_HDR_TAIL;
    }
    STEP();
    if (F5_PTR_ADDR(ptr) & 7) {
        ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
    }
    sz = rom_archive_load_entry(F5_PTR_GET(k_rdt_rvd_rom_id_ptrs[g->stage], u16)[g->room], ptr, 1, "RVD");
    F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pRvd, u8, ptr);
    if (sz <= 0) {
        RvdCamZoneEntry *p = (RvdCamZoneEntry *)F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pRvd, u8);
        sz = 0;
        i = 0;
        while (1) {
            u32 k;
            if (i >= F5_PTR_GET(g->rdt, RdtHdr)->nCut) {
                break;
            }
            for (k = 0; k < 2; k++) {
                p->be_flg = 1;
                p->floor_id = INVALID_IDX_U8;
                p->from_cut = i;
                p->to_cut = k;
                p->x1 = RDT_FALLBACK_RVD_MIN_COORD;
                p->z1 = RDT_FALLBACK_RVD_MIN_COORD;
                p->x2 = RDT_FALLBACK_RVD_MIN_COORD;
                p->z2 = RDT_FALLBACK_RVD_MAX_COORD;
                p->x3 = RDT_FALLBACK_RVD_MAX_COORD;
                p->z3 = RDT_FALLBACK_RVD_MAX_COORD;
                p->x4 = RDT_FALLBACK_RVD_MAX_COORD;
                p->z4 = RDT_FALLBACK_RVD_MIN_COORD;
                p++;
                sz += sizeof(RvdCamZoneEntry);
            }
            i++;
        }
        *(s32 *)p = -1;
        sz += 4;
    }
    ptr += sz;
    F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pLit, LitEntry, (LitEntry *)ptr);
    STEP();
    sz = rom_archive_load_entry(F5_PTR_GET(k_rdt_lit_rom_id_ptrs[g->stage], u16)[g->room], ptr, 1, "LIT");
    if (sz <= 0) {
        F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pLit, LitEntry, (LitEntry *)ptr);
        i = 0;
        while (1) {
            u32 k;
            if (i >= F5_PTR_GET(g->rdt, RdtHdr)->nCut) {
                break;
            }
            F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pLit, LitEntry)[i].ambient_mode = 1;
            for (k = 0; k < 3; k++) {
                F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pLit, LitEntry)[i].light_types[k] = 1;
                F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pLit, LitEntry)[i].rgb[k][0] = RDT_DEFAULT_LIGHT_RGB;
                F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pLit, LitEntry)[i].rgb[k][1] = RDT_DEFAULT_LIGHT_RGB;
                F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pLit, LitEntry)[i].rgb[k][2] = RDT_DEFAULT_LIGHT_RGB;
                F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pLit, LitEntry)[i].pos[k][0] = RDT_FALLBACK_LIGHT_POS;
                F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pLit, LitEntry)[i].pos[k][1] = RDT_FALLBACK_LIGHT_POS;
                F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pLit, LitEntry)[i].pos[k][2] = RDT_FALLBACK_LIGHT_POS;
                F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pLit, LitEntry)[i].light_bright[k] = RDT_DEFAULT_LIGHT_BRIGHT;
                F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pLit, LitEntry)[i].light_radius[k] = RDT_FALLBACK_LIGHT_RADIUS;
            }
            ptr += RDT_LIT_ENTRY_SIZE;
            i++;
        }
    } else {
        ptr += sz;
    }
    if (F5_PTR_ADDR(ptr) & 7) {
        ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
    }
    F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pScdX, u8, ptr);
    STEP();
    sz = rom_archive_load_entry(F5_PTR_GET(k_rdt_scdx_rom_id_ptrs[g->stage], u16)[g->room], ptr, 1, "SCD (X)");
    if (sz > 0) {
        ptr += sz;
    } else {
        ScdEmptyStub *stub = (ScdEmptyStub *)ptr;
        stub->offsets_word = RDT_SCD_STUB_OFFSETS;
        stub->ret_ops_word = RDT_SCD_STUB_RET_OPS;
        ptr += 8;
    }
    if (F5_PTR_ADDR(ptr) & 7) {
        ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
    }
    STEP();
    F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pScd, u8, ptr);
    {
        s32 id;
        if (g_game_state.status_flags >= 0) {
            id = F5_PTR_GET(k_rdt_scd_scen_a_rom_id_ptrs[g->stage], u16)[g->room];
        } else {
            id = F5_PTR_GET(k_rdt_scd_scen_b_rom_id_ptrs[g->stage], u16)[g->room];
        }
        sz = rom_archive_load_entry(id, ptr, 1, "SCD");
    }
    if (sz > 0) {
        ptr += sz;
    } else {
        ScdEmptyStub *stub = (ScdEmptyStub *)ptr;
        stub->offsets_word = RDT_SCD_STUB_OFFSETS;
        stub->ret_ops_word = RDT_SCD_STUB_RET_OPS;
        ptr += 8;
    }
    if (F5_PTR_ADDR(ptr) & 7) {
        ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
    }
    STEP();
    i = 0;
    while (1) {
        if (i >= F5_PTR_GET(g->rdt, RdtHdr)->nCut) {
            break;
        }
        if (F5_PTR_GET(F5_PTR_GET(k_rdt_pr2_rom_id_ptrs[g->stage], F5_PTR_CELL(u16))[g->room], u16)[i] != INVALID_IDX_U16) {
            s32 len = rom_archive_load_entry(F5_PTR_GET(F5_PTR_GET(k_rdt_pr2_rom_id_ptrs[g->stage], F5_PTR_CELL(u16))[g->room], u16)[i], ptr, S32_SIGN_BIT, "PR2");
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pRid, RidEntry)[i].pPri, u8, ptr);
            len = bg_mask_unpack_pr2(ptr, len) + 7;
            ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + len) & ~7);
        } else {
            F5_PTR_SET(F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pRid, RidEntry)[i].pPri, u8, (u8 *)-1);
        }
        i++;
    }
    STEP();
    sz = rom_archive_load_entry(F5_PTR_GET(k_rdt_blk_rom_id_ptrs[g->stage], u16)[g->room], ptr, 1, "BLK");
    STEP();
    F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pBlk, u8, ptr);
    if (sz > 0) {
        ptr += sz;
    }
    if (F5_PTR_ADDR(ptr) & 7) {
        ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
    }
    if (F5_PTR_GET(F5_PTR_GET(k_rdt_esp_id_list_ptrs[g->stage], F5_PTR_CELL(u8))[g->room], u8) != 0) {
        F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pEspIds, u8, F5_PTR_GET(F5_PTR_GET(k_rdt_esp_id_list_ptrs[g->stage], F5_PTR_CELL(u8))[g->room], u8));
    } else {
        *(s32 *)ptr = -1;
        F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pEspIds, u8, ptr);
        ptr += 8;
    }
    if (F5_PTR_ADDR(ptr) & 7) {
        ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
    }
    STEP();
    i = 0;
    while (1) {
        if (i >= 8) {
            break;
        }
        if (k_rdt_e64_rom_id_table[i] != INVALID_IDX_U16) {
            u8 *src;
            u8 *dst;
            u32 sz1;
            s32 sz2;
            sz = rom_archive_load_entry(k_rdt_e64_rom_id_table[i], ptr, S32_SIGN_BIT, "E64");
            g_esprnd_tex_descriptors[i] = *(E64Hdr *)ptr;
            dst = F5_PTR(u8, (F5_PTR_ADDR(ptr) + RDT_E64_HDR_ALIGN_OFF) & ~7);
            F5_PTR_SET(g_esprnd_tex_descriptors[i].pixel_ptr, u8, dst);
            src = ptr + RDT_E64_HDR_SIZE;
            sz1 = (u32)(g_esprnd_tex_descriptors[i].width * g_esprnd_tex_descriptors[i].height) >> 1;
            sz2 = g_esprnd_tex_descriptors[i].clut_w * g_esprnd_tex_descriptors[i].clut_h * 2;
            if (src != dst) {
                u32 k = sz1 + sz2;
                while (--k != (u32)-1) {
                    dst[k] = src[k];
                }
            }
            src = F5_PTR_GET(g_esprnd_tex_descriptors[i].pixel_ptr, u8);
            src += sz1;
            dst = F5_PTR(u8, (F5_PTR_ADDR(src) + 7) & ~7);
            F5_PTR_SET(g_esprnd_tex_descriptors[i].clut_ptr, u8, dst);
            esp_copy_palette_with_blood_mode(dst, src, g_esprnd_tex_descriptors[i].clut_w * 2, sz2, i);
            ptr = F5_PTR_GET(g_esprnd_tex_descriptors[i].clut_ptr, u8) + sz2;
        }
        if (F5_PTR_ADDR(ptr) & 7) {
            ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
        }
        i++;
    }
    STEP();
    if (F5_PTR_GET(F5_PTR_GET(k_rdt_esp_id_list_ptrs[g->stage], F5_PTR_CELL(u8))[g->room], u8) != 0) {
        s32 idx = 0;
        while (1) {
            if (idx >= 8) {
                break;
            }
            i = F5_PTR_GET(F5_PTR_GET(k_rdt_esp_id_list_ptrs[g->stage], F5_PTR_CELL(u8))[g->room], u8)[idx];
            if (i == INVALID_IDX_U8) {
                break;
            }
            sz = rom_archive_load_entry(k_rdt_e64_rom_id_table[i], ptr, S32_SIGN_BIT, "E64");
            if (sz >= 0) {
                u8 *src;
                u8 *dst;
                u32 sz1;
            s32 sz2;
                g_esprnd_tex_descriptors[i] = *(E64Hdr *)ptr;
                dst = F5_PTR(u8, (F5_PTR_ADDR(ptr) + RDT_E64_HDR_ALIGN_OFF) & ~7);
                F5_PTR_SET(g_esprnd_tex_descriptors[i].pixel_ptr, u8, dst);
                src = ptr + RDT_E64_HDR_SIZE;
                sz1 = (u32)(g_esprnd_tex_descriptors[i].width * g_esprnd_tex_descriptors[i].height) >> 1;
                sz2 = g_esprnd_tex_descriptors[i].clut_w * g_esprnd_tex_descriptors[i].clut_h * 2;
                if (src != dst) {
                    u32 k = sz1 + sz2;
                    while (--k != (u32)-1) {
                        dst[k] = src[k];
                    }
                }
                { u8 *s2 = F5_PTR_GET(g_esprnd_tex_descriptors[i].pixel_ptr, u8);
                s2 += sz1;
                dst = F5_PTR(u8, (F5_PTR_ADDR(s2) + 7) & ~7);
                F5_PTR_SET(g_esprnd_tex_descriptors[i].clut_ptr, u8, dst);
                esp_copy_palette_with_blood_mode(dst, s2, g_esprnd_tex_descriptors[i].clut_w * 2, sz2, i); }
                ptr = F5_PTR_GET(g_esprnd_tex_descriptors[i].clut_ptr, u8) + sz2;
            }
            if (F5_PTR_ADDR(ptr) & 7) {
                ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
            }
            idx++;
        }
    }
    STEP();
    if (F5_PTR_GET(k_rdt_msg_rom_id_ptrs[g->stage], u16)[g->room] != INVALID_IDX_U16) {
        sz = rom_archive_load_entry(F5_PTR_GET(k_rdt_msg_rom_id_ptrs[g->stage], u16)[g->room], ptr, 1, "MSG");
        F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pMsg, u8, ptr);
    }
    STEP();
    if (sz >= 0) {
        ptr += sz;
    }
    {
        u16 *p_id = (u16 *)F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(k_rdt_omd_list_ptrs[(g_game_state.status_flags & S32_SIGN_BIT) != 0], F5_PTR_CELL(F5_PTR_CELL(u8)))[g->stage], F5_PTR_CELL(u8))[g->room], u8);
        F5_PTR_GET(g->rdt, RdtHdr)->nOmodel = ((u8 *)p_id)[1];
        STEP();
        p_id++;
        if (F5_PTR_GET(g->rdt, RdtHdr)->nOmodel != 0) {
            OmdEntry *omd = (OmdEntry *)ptr;
            s32 prev_48 = 0;
            s32 prev_4C = 0;
            u16 prev_id1 = INVALID_IDX_U16;
            u32 k_ffff = INVALID_IDX_U16;
            s32 prev_54 = 0;
            F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pOmd, OmdEntry, omd);
            ptr += F5_PTR_GET(g->rdt, RdtHdr)->nOmodel * sizeof(OmdEntry);
            i = 0;
            while (1) {
                u16 id1;
                u16 id2;
                if (i >= F5_PTR_GET(g->rdt, RdtHdr)->nOmodel) {
                    break;
                }
                id1 = *p_id++;
                id2 = *p_id++;
                if (id1 < RDT_OMD_INVALID_MIN) {
                    if (id1 == prev_id1) {
                        omd->model_ptr = prev_54;
                    } else {
                        ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
                        omd->model_ptr = (s32)F5_PTR_ADDR(ptr);
                        sz = rom_archive_load_entry(id1, ptr, 1, "OMD");
                        if (sz > 0) {
                            ptr += sz;
                            mdlutil_fixup_model_ptrs(F5_PTR(void, omd->model_ptr));
                            prev_id1 = id1;
                            prev_54 = omd->model_ptr;
                        } else {
                            omd->model_ptr = 0;
                        }
                    }
                } else {
                    omd->model_ptr = 0;
                }
                if (id2 < RDT_OMD_INVALID_MIN) {
                    if (id2 == (u32)k_ffff) {
                        omd->tex_handle_a = prev_48;
                        omd->tex_handle_b = prev_4C;
                    } else {
                        if (omd->model_ptr != 0) {
                            t64rq_validate_mesh_tex_ids(omd->tex_info, id2);
                        }
                        ptr = t64rq_load_texture_set(ptr, &omd->tex_handle_a, &omd->tex_handle_b, id2, omd->tex_info);
                        prev_48 = omd->tex_handle_a;
                        prev_4C = omd->tex_handle_b;
                    }
                } else {
                    omd->tex_handle_a = 0;
                    omd->tex_handle_b = 0;
                }
                omd->flags = 0;
                omd->slot_id = -1;
                omd++;
                i++;
            }
        } else {
            F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pOmd, OmdEntry, 0);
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
            u32 k_ffff = INVALID_IDX_U16;
            s32 prev_54;
            F5_PTR_SET(g_rdt_rand_item_omd_buf, OmdEntry, (OmdEntry *)ptr);
            omd = (OmdEntry *)ptr;
            ptr += cnt * sizeof(OmdEntry);
            prev_48 = 0;
            prev_4C = 0;
            prev_id1 = INVALID_IDX_U16;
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
                omd->slot_id = -1;
                if (id1 < RDT_OMD_INVALID_MIN) {
                    if (id1 == prev_id1) {
                        omd->model_ptr = prev_54;
                    } else {
                        ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
                        omd->model_ptr = (s32)F5_PTR_ADDR(ptr);
                        sz = rom_archive_load_entry(id1, ptr, 1, "OMD");
                        if (sz > 0) {
                            ptr += sz;
                            mdlutil_fixup_model_ptrs(F5_PTR(void, omd->model_ptr));
                            prev_id1 = id1;
                            prev_54 = omd->model_ptr;
                        } else {
                            omd->model_ptr = 0;
                        }
                    }
                } else {
                    omd->model_ptr = 0;
                }
                if (id2 < RDT_OMD_INVALID_MIN) {
                    if (id2 == (u32)k_ffff) {
                        omd->tex_handle_a = prev_48;
                        omd->tex_handle_b = prev_4C;
                    } else {
                        if (omd->model_ptr != 0) {
                            t64rq_validate_mesh_tex_ids(omd->tex_info, id2);
                        }
                        ptr = t64rq_load_texture_set(ptr, &omd->tex_handle_a, &omd->tex_handle_b, id2, omd->tex_info);
                        prev_48 = omd->tex_handle_a;
                        prev_4C = omd->tex_handle_b;
                    }
                } else {
                    omd->tex_handle_a = 0;
                    omd->tex_handle_b = 0;
                }
                omd->flags = 0;
                omd++;
                i++;
            }
            if ((F5_PTR_ADDR(ptr) << 1) & 1U) { g_scd_col_chg_anim_timer = (s32)F5_PTR_ADDR(omd); g_scd_col_chg_anim_timer = (s32)F5_PTR_ADDR(omd); g_scd_col_chg_anim_timer = (s32)F5_PTR_ADDR(omd); g_scd_col_chg_anim_timer = (s32)F5_PTR_ADDR(omd); g_scd_col_chg_anim_timer = (s32)F5_PTR_ADDR(omd); g_scd_col_chg_anim_timer = (s32)F5_PTR_ADDR(omd); g_scd_col_chg_anim_timer = (s32)F5_PTR_ADDR(omd); g_scd_col_chg_anim_timer = (s32)F5_PTR_ADDR(omd); g_scd_col_chg_anim_timer = (s32)F5_PTR_ADDR(omd); g_scd_col_chg_anim_timer = (s32)F5_PTR_ADDR(omd); g_scd_col_chg_anim_timer = (s32)F5_PTR_ADDR(omd); g_scd_col_chg_anim_timer = (s32)F5_PTR_ADDR(omd); }
        } else {
            F5_PTR_SET(g_rdt_rand_item_omd_buf, OmdEntry, 0);
        }
    }
    STEP();
    if (F5_PTR_ADDR(ptr) & 7) {
        ptr = F5_PTR(u8, (F5_PTR_ADDR(ptr) + 7) & ~7);
    }
    F5_PTR_SET(F5_PTR_GET(g->rdt, RdtHdr)->pEdt, u8, ptr);
    ptr += rom_archive_load_entry(F5_PTR_GET(k_rdt_edt_rom_id_ptrs[g->stage], u16)[g->room], ptr, 1, "EDT");
    F5_PTR_SET(g->rdt_end, u8, ptr);
    STEP();
    actor_load_room_event_anim();
    STEP();
    if (!(g_game_state.sys_flags & RDT_SYS_FLAG_DOOR_TRANSITION)) {
        camutil_switch_camera_cut(g->cut);
    }
    STEP();
    esp_room_init();
    STEP();
    F5_PTR_GET(g->rdt, RdtHdr)->reverb_preset = F5_PTR_GET(k_rdt_reverb_preset_ptrs[g->stage], u8)[g->room];
    bgm_ctrl_load_room_se_bank();
    STEP();
    scd_reset_room_objects();
    STEP();
    STEP();
    bgm_ctrl_room_start_bgm();
    STEP();
    if (F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pEndOverride, u8) != 0) {
        F5_PTR_SET(g->rdt_end, u8, F5_PTR_GET(F5_PTR_GET(g->rdt, RdtHdr)->pEndOverride, u8));
    }
    STEP();
    F5_PTR_SET(g->pPlayer, RdtPlayerWork, &g->player);
    g->player.state_word = 0;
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
    while (g_gameloop_ctrl[RDT_GAMELOOP_ASYNC_BUSY_OFF] != 0) {
        task_sleep(1);
    }
    STEP();
    statcore_mark_room_visited();
    STEP();
    if (g_game_state.game_config_flags & RDT_CONFIG_RANDOMIZE_MASK) {
        scd_randomize_room_items();
    }
    STEP();
    {
        s32 *p_d0 = &g_rdt_last_free_mem_bytes;
        u8 *end_adj = F5_PTR_GET(g->rdt_end, u8) - RDT_ROOM_SCRATCH_SIZE;
        s32 free_mem = F5_PTR_GET(g_arena_room_scratch_buf, u8) - end_adj;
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
    sram_clear_state_flags();
    ((RdtHeapGameState *)&g_game_state)->rdt_base = (s32)F5_PTR_ADDR(F5_PTR_GET(g_arena_room_scratch_buf, u8));
    task_sleep(1);
}

#define HDR F5_PTR_GET(F5_PTR_GET(g->rdt_root, RdtCompactRoot)->compact_hdr, RdtCompactHdr)
#define ENT(h, idx) ((RdtCompactEntry *)((u8 *)((RdtCompactEntry *)(h) + (idx)) + (h)->table_off))
void rdt_room_compact_models(void) {
    RdtCompactGameState *g = (RdtCompactGameState *)&g_game_state;
    RdtCompactHdr *h = HDR;
    u32 i;
    u32 dst_idx;
    u32 cnt;
    u32 dst_off;

    if (h == NULL) {
        return;
    }
    i = 0;
    dst_idx = 0;
    cnt = h->entry_cnt;
    dst_off = ENT(h, 0)->off0;
    for (; ; ) {
        u32 src_off;
        if (i >= cnt) {
            break;
        }
        src_off = ENT(HDR, i)->off0;
        if (g->model_compact_mask >= 0) {
            if (dst_off != src_off) {
                u32 len;
                u32 diff;
                if (i == cnt - 1) {
                    len = HDR->table_off - src_off;
                } else {
                    len = ENT(HDR, i)[1].off1 - src_off;
                }
                camutil_byte_copy((u8 *)HDR + dst_off, (u8 *)HDR + src_off, len);
                diff = src_off - dst_off;
                ENT(HDR, dst_idx)->off0 = ENT(HDR, i)->off0 - diff;
                F5_PTR(RdtCompactEntry, HDR->table_off + F5_PTR_ADDR((RdtCompactEntry *)HDR + dst_idx))->off1 =
                    F5_PTR(RdtCompactEntry, HDR->table_off + F5_PTR_ADDR((RdtCompactEntry *)HDR + i))->off1 - diff;
            }
            if (i != cnt - 1) {
                dst_off += ENT(HDR, i)[1].off0 - src_off;
            } else {
                dst_off += HDR->table_off - src_off;
            }
            dst_idx++;
        }
        g->model_compact_mask <<= 1;
        i++;
    }
    camutil_byte_copy((u8 *)HDR + dst_off, (u8 *)HDR + HDR->table_off, dst_idx * 8);
    HDR->table_off = dst_off;
    HDR->entry_cnt = dst_idx;
    bgm_ctrl_on_room_compact_noop();
}

void rdt_room_init_enemies(void) {
    F5_PTR_CELL(RdtEnemyInitActor) *pp;
    s32 flag;

    if (((RdtEnemyInitGameState *)&g_game_state)->sys_flags_b & RDT_SYS_FLAG_ENEMY_FREEZE) {
        ((RdtEnemyInitGameState *)&g_game_state)->sys_flags_b &= ~RDT_SYS_FLAG_ENEMY_FREEZE;
        flag = 1;
    } else {
        flag = 0;
    }
    pp = g_npc_enemy_ptr_list;
    if (pp != F5_PTR_GET(((RdtEnemyInitGameState *)&g_game_state)->end, F5_PTR_CELL(RdtEnemyInitActor))) {
        do {
            RdtEnemyInitActor *ent = F5_PTR_GET(*pp, RdtEnemyInitActor);
            F5_PTR_SET(((RdtEnemyInitGameState *)&g_game_state)->cur, RdtEnemyInitActor, ent);
            if (ent->flags & BE_FLAG_ALIVE) {
                u16 tmp = ent->spawn_flags;
                s32 init_anim = ent->init_anim_state;
                u32 saved;
                ent->spawn_flags = tmp & S16_MAX_VAL;
                saved = (u16)(tmp & S16_SIGN_BIT);
                F5_FPTR_GET(((RdtEnemyInitGameState *)&g_game_state)->fn_tbl[ent->actor_id - EM_ID_ZOMBIE_COP], RdtEnemyInitFn)(ent);
                if (init_anim != 0) {
                    ent->state_word = (((init_anim & RDT_ENEMY_INIT_SUB_MASK) - RDT_ENEMY_INIT_SUB_BIAS) << 8) | RDT_ENEMY_INIT_RTN_BASE;
                    ent->anim_id = init_anim;
                    ent->pose_param = ent->init_pose_param;
                    F5_FPTR_GET(((RdtEnemyInitGameState *)&g_game_state)->fn_tbl[ent->actor_id - EM_ID_ZOMBIE_COP], RdtEnemyInitFn)(ent);
                }
                ent->spawn_flags |= saved;
            }
            pp++;
        } while (pp != F5_PTR_GET(((RdtEnemyInitGameState *)&g_game_state)->end, F5_PTR_CELL(RdtEnemyInitActor)));
    }
    if (flag) {
        ((RdtEnemyInitGameState *)&g_game_state)->sys_flags_b |= RDT_SYS_FLAG_ENEMY_FREEZE;
    }
}
