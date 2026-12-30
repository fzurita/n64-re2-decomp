/* game/ui/status_core.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define STAT_TEX_MAIN_LEON            0x14D0
#define STAT_TEX_MAIN_CLAIRE          0x14D1
#define STAT_TEX_CURSOR               0x14D2
#define STAT_TEX_ITEMBOX_ATLAS        0x14D5
#define STAT_ITEMBOX_SLOT_ROW_OFS     60
#define STAT_ICON_WORK_BUF_OFS        0x3B800
#define STAT_ICON_TILE_BYTES          1200
#define STAT_TWO_SLOT_ICON_OFFSET     86
#define STAT_INIT_INV_STRIDE          11
#define STAT_MAX_INV_SLOTS            10
#define STAT_FADE_BG_CLEAR_MODE       13
#define STAT_ICON_TILE_LAST_SLOT      13
#define STAT_PLAYER_ID_HUNK           12
#define STAT_PLAYER_ID_TOFU           13
#define STAT_ITEM_BOX_CAPACITY        64
#define STAT_COMMON_FLAG_INIT_CLR     126
#define STAT_FILE_LOG_MAX             24
#define STAT_FILE_LOG_MAX_U           24U
#define STAT_STATUS_FLAG_MIRROR_ROOM  0x00010000
#define STAT_STATUS_FLAG_EXTRA_MAP    0x02000000
#define STAT_STATUS_FLAG_ARRANGE_MODE 0x04000000
#define STAT_STATUS_FLAG_SCENARIO_B   0x40000000
#define STAT_SYS_FLAG_ALT_FILES       0x00200000
#define STAT_FILE_ID_LEON_MEMO        23
#define STAT_FILE_ID_CLAIRE_MEMO      24
#define STAT_BONUS_ITEM_SMG_ID        20
#define STAT_BONUS_ITEM_SMG_QTY       120
#define STAT_BONUS_ITEM_SPRAY_ID      35
#define STAT_MAP_FLAG_INIT_BIT        0x1F
#define STAT_MAP_SCENARIO_ROOM_IDX    0x42
#define STAT_MAP_ROOM_SCENARIO_B      0x2C
#define STAT_MAP_ROOM_SCENARIO_A      0x5F
#define STAT_MAP_ROOM8_CLAIRE_B_X     0x30
#define STAT_MAP_ROOM8_CLAIRE_B_Y     0x48
#define STAT_MAP_ROOM8_CLAIRE_B_W     0x28
#define STAT_MAP_ROOM8_CLAIRE_B_H     0x21
#define STAT_MAP_ROOM8_CLAIRE_B_U     0x67
#define STAT_MAP_ROOM8_CLAIRE_B_V     0x67
#define STAT_MAP_ROOM8_CLAIRE_A_X     0x28
#define STAT_MAP_ROOM8_CLAIRE_A_Y     0x78
#define STAT_MAP_ROOM8_CLAIRE_A_W     0x14
#define STAT_MAP_ROOM8_CLAIRE_A_H     0x12
#define STAT_MAP_ROOM8_CLAIRE_A_U     0x7B
#define STAT_MAP_ROOM8_CLAIRE_A_V     0x66
#define STAT_PAD_REPEAT_MASK          0xF01C
#define STAT_PAD_REPEAT_TIMING        2566
#define STAT_CAM_PROJECTION_DIST      208
#define STAT_PICKED_FLAG_SIDE_PACK    63
#define STAT_SCENARIO_FLAG_LIGHTER    162
#define STAT_ITEM_ID_LIGHTER          0x2F
#define STAT_ITEM_ID_LOCKPICK         0x30
#define STAT_WEAPON_TABLE_COUNT_U     20U
#define STAT_ITEM_ATTR_INF_AMMO       0x10
#define STAT_EQUIP_SLOT_NONE          0x80
#define STAT_NO_EQUIP_ROOM_A          0x32
#define STAT_NO_EQUIP_ROOM_B          0x4B
#define STAT_NO_EQUIP_ROOM_C          0x43
#define STAT_EQUIP_WPN_FLAGS_MASK     0xF000
#define STAT_FADE_START_ALPHA         0x0200
#define STAT_FADE_OUT_SPEED           0x1800
#define STAT_PARTNER_ID_ADA           14
#define STAT_COMMON_FLAG_PARTNER_SWAP 0x7F
#define STAT_EX_FILE_BASE_ID          25
#define STAT_EX_FILE_COUNT_U          16U
#define STAT_EX_FILE_MAX_COUNT        17
#define STAT_HI_NIBBLE_MASK           0xF0
#define STAT_STAGE2_ROOM_BIT_BASE     0x1E
#define STAT_STAGE3_ROOM_BIT_BASE     0x3A
#define STAT_STAGE4_ROOM_BIT_BASE     0x48
#define STAT_STAGE5_ROOM_BIT_BASE     0x59
#define STAT_STAGE6_ROOM_BIT_BASE     0x63
#define STAT_STAGE7_ROOM_BIT_BASE     0x7B
#define STAT_ITEM_ATTR_COUNT_U        100U
#define STAT_FONT_FLAG_ENGLISH        0x4000
#define STAT_ITEM_EXAMINED_NAME_BASE  0x91
#define STAT_HP_CAUTION_MIN_U         41U
#define STAT_HP_ORANGE_MIN_U          21U
#define STAT_ICON_TILE_TAIL_A         11
#define STAT_ICON_TILE_TAIL_B         12

enum StatStageId {
    STAT_STAGE_1 = 0,
    STAT_STAGE_2 = 1,
    STAT_STAGE_3 = 2,
    STAT_STAGE_4 = 3,
    STAT_STAGE_5 = 4,
    STAT_STAGE_6 = 5,
    STAT_STAGE_7 = 6
};

typedef struct {
    s32 tex_id;
    s32 stride;
    s32 width;
    s32 height;
    s32 flags;
    s32 data_ptr;
    s32 pal_tag;
} StatTexAtlasHeader;
typedef struct {
    u8 item_id;
    u8 quantity;
    u8 size_flag;
    u8 reserved;
} StatInvSlot;
typedef struct {
    u8 item_id;
    u8 quantity;
    u8 size_flag;
} StatInitInvEntry;
typedef struct StatusCoreGameState {
    u8 pad0[0x1827C];
    RE2_PTR_CELL(Re2RdtHeader) rdt_hdr;
    u8 pad18280[0x1853A - 0x18280];
    u8 saved_equip_slot;
    u8 saved_max_slots;
    StatInvSlot saved_inv_slots[12];
    u8 pad1856C[0x19A3C - 0x1856C];
    u32 system_flg;
    u8 pad19A40[0x19A5C - 0x19A40];
    s32 status_flg;
    u8 pad19A60[0x19C2A - 0x19A60];
    union {
        u16 h;
        struct {
            RE2_BE_PAIR(u8 hi, u8 lo);
        } b;
    } equip_wpn_word;
    u8 pad19C2C[0x19C70 - 0x19C2C];
    u16 weapon_ready_flg;
    s16 hp;
    u8 pad19C74[0x19C7E - 0x19C74];
    s16 max_hp;
    u8 pad19C80[0x19D34 - 0x19C80];
    u16 poison_flag;
    u8 pad19D36[0x21488 - 0x19D36];
    u8 max_inv_slots;
    u8 pad21489[0x2148E - 0x21489];
    u8 map_init_flg;
    u8 pad2148F[0x214A8 - 0x2148F];
    u8 map_flags[0x215CC - 0x214A8];
    s16 cur_room_id;
    u8 pad215CE[0x215FC - 0x215CE];
    union {
        u16 cam_cut_word;
        struct {
            RE2_BE_PAIR(u8 cam_cut_hi, u8 cam_cut_lo);
        } b;
    } cam_cut_union;
    u8 pad215FE[0x21818 - 0x215FE];
    StatInvSlot inv_slots[12];
} StatusCoreGameState;
typedef struct StatusCoreStatusWork {
    u8 mode_substates[8];
    u8 equip_slot_idx;
    u8 prev_equip_slot;
    u8 equip_item_id;
    u8 prev_equip_item;
    u8 cursor_slot;
    u8 combine_slot;
    u8 pad_e[0x2];
    u8 screen_mode;
    u8 pad_11[0x5];
    u8 redraw_req;
    u8 pad_17[0x4];
    u8 icon_reload_req;
    u8 pad_1c[0x10];
    s16 cursor_timer;
    u8 pad_2e[0x12];
    u16 anim_timer_a;
    u16 anim_timer_b;
    u8 pad_44[0x3546];
    u8 sub_menu_flag;
    u8 saved_equip_flag;
    u8 saved_equip_slot;
    u8 saved_equip_item;
} StatusCoreStatusWork;
typedef struct {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
    s16 u;
    s16 v;
    u8 pad08[7];
    u8 hidden;
} MapRoomEntry;
typedef struct {
    RE2_PTR_CELL(MapRoomEntry) arr[1];
    u8 pad04[4];
} MapFloorDescEntry;
typedef void (*StatModeHandlerFn)(void);
typedef struct {
    u8 partner_item_id;
    u8 result_item_id;
    u8 result_qty;
    u8 result_size;
} StatCombineRecipePair;
typedef struct {
    u8 type_id;
    u8 examine_flag_idx;
    u8 attr_flags;
    u8 combine_cnt;
    RE2_PTR_CELL(StatCombineRecipePair) combine_pairs;
} StatItemAttrEntry;
typedef struct {
    u16 end_flg;
    u16 fov_fixed;
    s32 eye[3];
    s32 at[3];
    u32 mask_ofs;
} StatRdtCamEntry;

extern s32 g_gfx_bg_color_buf_0;
extern s32 g_stat_ui_main_tex;
extern s32 k_stat_itembox_tex_pal_tag;
extern StatTexAtlasHeader g_itembox_icon_atlas_tex;
extern StatTexAtlasHeader g_itembox_slot_atlas_tex;
extern s32 g_stat_ui_cursor_tex;
extern s32 g_inf_ammo_weapon_flags;
extern s32 g_common_flags;
extern StatInvSlot g_item_box_slots[64];
extern StatInitInvEntry k_stat_init_inventory_table[];
extern u8 g_status_keep_files_flag;
extern s32 g_map_special_icon_flags;
extern MapFloorDescEntry g_mapui_floor_desc_tbl[];
extern RE2_PTR_CELL(u8) g_mapui_scenario_room_ptr;
extern s32 g_scenario_flags;
extern s32 g_item_picked_flags_a;
extern u8 g_screen_overlay_mode;
extern u32 g_pad_menu_mode_stack;
extern RE2_FPTR_CELL(StatModeHandlerFn) k_stat_screen_mode_handlers[][3];
extern s32 k_stat_dummy_room_header;
extern u8 g_stat_saved_cam_cut;
extern s32 k_mapui_floor_rooms_leon;
extern s32 k_mapui_floor_rooms_claire;
extern RE2_PTR_CELL(void) g_mapui_floor6_rooms_ptr;
extern s32 g_stat_saved_video_mode;
extern s32 g_player_actor;
extern s32 g_main_cached_bg0_id;
extern s32 g_main_cached_bg1_id;
extern u8 g_cam_cut_pending_flag;
extern s32 g_main_active_bg_id;
extern u8 g_stat_work_substate;
extern StatInitInvEntry k_stat_partner_inventory_table[];
extern s32 g_map_visited_area_flags;
extern s32 g_map_visited_room_flags;
extern s32 g_item_examined_flags;

extern void *prim_load_rom_tex(void *, void *, s32, s32);
extern void *statmenu_load_all_item_icons(void *);
extern void bitflag_clear(void *, s32);
extern s32 gfx_get_video_mode_idx(void);
extern void main_queue_video_mode(s32);
extern void fade_set_bg_clear_mode(s32, s32);
extern void gfx_cam_set_projection(s32);
extern void prim_reset_rdp_cache(void);
extern void task_sleep(s32);
extern void task_suspend(s32);
extern void pad_ctrl_set_repeat_config(u32, s32);
extern void statmenu_vram_clear_stub(s32);
extern void statdraw_init_qty_digit_sprites(void);
extern void statdraw_init_primary_cursor(void);
extern void statdraw_init_combine_cursor(void);
extern void statdraw_init_portrait_sprites(void);
extern void statdraw_init_msg_box_frame(void);
extern void statdraw_init_top_bar_sprites(void);
extern void statdraw_init_inv_grid_frame(void);
extern void statdraw_init_equip_box_sprites(void);
extern void statdraw_init_bg_tile_grid(void);
extern void statdraw_init_ecg_monitor(void);
extern void main_queue_bg_image(s32);
extern void main_request_bg_zbuf_clear(void);
extern void mirror_pre_pass_noop(void);
extern void task_exit(void);
extern void task_resume(s32);
extern void wpn_load_model_and_anim(void *);
extern void wpn_unload_parts(void *);
extern void n64_sched_set_audio_pause(s32);
extern void bgm_ctrl_load_weapon_se_bank(u8);
extern void fade_start_channel(s32, s32, s32, s32);
extern void fade_set_channel_rect(s32, s16, s32, u16 *);
extern u32 fade_is_channel_done(s32);
extern s32 mapui_room_to_area_index(s32, s32);
extern void font_draw_item_name(s32, s32, s32, u32);
extern void statmenu_copy_inv_icon_tile(s32, s32);
extern void statmenu_clear_inv_icon_tile(s32);
extern void bitflag_set(void *, u32);
extern s32 bitflag_test(void *, u32);
extern void statmenu_upload_inv_icon(s32, void *);
extern RE2_PTR_CELL(u8) g_arena_asset_work_buf;
extern u8 g_game_state[];
extern u8 g_game_state_save_hi[];
extern StatInvSlot g_player_inventory_slots[];
extern u8 g_stat_item_attr_tbl[];
extern RE2_PTR_CELL(void) g_stat_saved_room_light_ptr;
extern u8 g_stat_work[];
void statcore_item_use_exit_noop(void *actor);
void statcore_compact_inventory(void);

void statcore_load_ui_textures(void) {

    void *tmp;
    void *base;
    u32 i;
    StatInvSlot *p;

    base = RE2_PTR(void, g_gfx_bg_color_buf_0);
    if (((Re2GameState *)g_game_state)->status_flg >= 0) {
        tmp = prim_load_rom_tex(base, &g_stat_ui_main_tex, STAT_TEX_MAIN_LEON, 1);
    } else {
        tmp = prim_load_rom_tex(base, &g_stat_ui_main_tex, STAT_TEX_MAIN_CLAIRE, 1);
    }
    tmp = prim_load_rom_tex(tmp, &g_itembox_icon_atlas_tex, STAT_TEX_ITEMBOX_ATLAS, 1);
    g_itembox_slot_atlas_tex = g_itembox_icon_atlas_tex;
    g_itembox_slot_atlas_tex.pal_tag = k_stat_itembox_tex_pal_tag;
    g_itembox_slot_atlas_tex.data_ptr += g_itembox_slot_atlas_tex.stride * STAT_ITEMBOX_SLOT_ROW_OFS;
    prim_load_rom_tex(tmp, &g_stat_ui_cursor_tex, STAT_TEX_CURSOR, 0);
    {
        u8 *buf = RE2_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ICON_WORK_BUF_OFS;
        StatInvSlot *q = g_player_inventory_slots;
        p = q + STAT_MAX_INV_SLOTS;
        statmenu_load_all_item_icons(buf);
    }
    i = STAT_MAX_INV_SLOTS;
    do {
        p--;
        i--;
        if (p->size_flag == 2) {
            statmenu_upload_inv_icon((i >> 1) + i, RE2_PTR_GET(g_arena_asset_work_buf, u8) + ((p->item_id + STAT_TWO_SLOT_ICON_OFFSET) * STAT_ICON_TILE_BYTES + STAT_ICON_WORK_BUF_OFS));
        } else {
            statmenu_upload_inv_icon((i >> 1) + i, RE2_PTR_GET(g_arena_asset_work_buf, u8) + (p->item_id * STAT_ICON_TILE_BYTES + STAT_ICON_WORK_BUF_OFS));
        }
    } while (i != 0);
}

void statcore_init_player_inventory(void) {

    StatInvSlot *slot;
    s32 i;
    s32 base;
    Re2StatusWork *bf;

    slot = g_player_inventory_slots;
    i = STAT_INIT_INV_STRIDE;
    base = 0;
    bf = (Re2StatusWork *)g_stat_work;
    if (((Re2GameState *)g_game_state)->status_flg < 0) {
        base = STAT_INIT_INV_STRIDE;
    }
    if (((Re2GameState *)g_game_state)->player_char_id == STAT_PLAYER_ID_HUNK) {
        base = STAT_INIT_INV_STRIDE * 2;
    }
    if (((Re2GameState *)g_game_state)->player_char_id == STAT_PLAYER_ID_TOFU) {
        base = STAT_INIT_INV_STRIDE * 3;
    }
    do {
        StatInitInvEntry *e;
        i--;
        e = &k_stat_init_inventory_table[i + base];
        slot[i].item_id = e->item_id;
        slot[i].quantity = e->quantity;
        slot[i].size_flag = e->size_flag;
    } while (i != 0);
    i = STAT_ITEM_BOX_CAPACITY;
    slot = g_item_box_slots;
    {
        u8 v = k_stat_init_inventory_table[base].item_id;
        bf->equip_slot_idx = 0;
        bf->equip_item_id = v;
    }
    do {
        i--;
        slot[i].item_id = 0;
        slot[i].quantity = 0;
        slot[i].size_flag = 0;
    } while (i != 0);
    ((Re2GameState *)g_game_state)->max_inv_slots = 8;
    ((Re2GameState *)g_game_state)->ctrl_flg = 0;
    bitflag_set(&g_inf_ammo_weapon_flags, WPN_GATLING_GUN);
    bitflag_clear(&g_common_flags, STAT_COMMON_FLAG_INIT_CLR);
    i = STAT_FILE_LOG_MAX;
    do {
        i--;
        ((Re2GameState *)g_game_state)->file_log[i] = INVALID_IDX_U8;
    } while (i != 0);
    if (g_status_keep_files_flag == 0) {
        i = 8;
        do {
            i--;
            ((Re2GameState *)g_game_state)->ex_file_nibbles[i] = 0;
        } while (i != 0);
        ((Re2GameState *)g_game_state)->ex_file_count = INVALID_IDX_U8;
    }
    if (((Re2GameState *)g_game_state)->status_flg & STAT_STATUS_FLAG_ARRANGE_MODE) {
        if (!(((Re2GameState *)g_game_state)->sys_flags & STAT_SYS_FLAG_ALT_FILES) && !(((Re2GameState *)g_game_state)->status_flg & STAT_STATUS_FLAG_SCENARIO_B)) {
            if (((Re2GameState *)g_game_state)->status_flg >= 0) {
                ((Re2GameState *)g_game_state)->file_log[0] = STAT_FILE_ID_LEON_MEMO;
            } else {
                ((Re2GameState *)g_game_state)->file_log[0] = STAT_FILE_ID_CLAIRE_MEMO;
            }
        }
        ((Re2GameState *)g_game_state)->bonus_slot_item = STAT_BONUS_ITEM_SMG_ID;
        ((Re2GameState *)g_game_state)->bonus_slot_qty = STAT_BONUS_ITEM_SMG_QTY;
        ((Re2GameState *)g_game_state)->bonus_slot_size = 0;
        slot[1].item_id = STAT_BONUS_ITEM_SPRAY_ID;
        slot[1].quantity = 1;
        slot[1].size_flag = 0;
        slot[2].item_id = STAT_BONUS_ITEM_SPRAY_ID;
        slot[2].quantity = 1;
        slot[2].size_flag = 0;
        slot[3].item_id = STAT_BONUS_ITEM_SPRAY_ID;
        slot[3].quantity = 1;
        slot[3].size_flag = 0;
    }
}

void statcore_init_session_flags(void) {

    statcore_load_ui_textures();
    ((StatusCoreStatusWork *)g_stat_work)->screen_mode = 0;
    ((StatusCoreStatusWork *)g_stat_work)->cursor_timer = 0;
    ((StatusCoreStatusWork *)g_stat_work)->icon_reload_req = 0;
    ((StatusCoreStatusWork *)g_stat_work)->sub_menu_flag = 0;
    ((StatusCoreStatusWork *)g_stat_work)->saved_equip_flag = 0;
    ((StatusCoreStatusWork *)g_stat_work)->mode_substates[0] = 0;
    ((StatusCoreStatusWork *)g_stat_work)->mode_substates[1] = 0;
    ((StatusCoreStatusWork *)g_stat_work)->mode_substates[2] = 0;
    ((StatusCoreStatusWork *)g_stat_work)->mode_substates[3] = 0;
    ((StatusCoreStatusWork *)g_stat_work)->mode_substates[4] = 0;
    ((StatusCoreStatusWork *)g_stat_work)->mode_substates[5] = 0;
    ((StatusCoreStatusWork *)g_stat_work)->mode_substates[6] = 0;
    ((StatusCoreStatusWork *)g_stat_work)->mode_substates[7] = 0;
    if (((StatusCoreGameState *)g_game_state)->inv_slots[((StatusCoreStatusWork *)g_stat_work)->equip_slot_idx].quantity != 0) {
        ((StatusCoreGameState *)g_game_state)->weapon_ready_flg |= 1;
    }
    if (((StatusCoreGameState *)g_game_state)->map_init_flg & 1) {
        bitflag_clear(((StatusCoreGameState *)g_game_state)->map_flags, STAT_MAP_FLAG_INIT_BIT);
    } else {
        bitflag_set(((StatusCoreGameState *)g_game_state)->map_flags, STAT_MAP_FLAG_INIT_BIT);
    }
    if (((StatusCoreGameState *)g_game_state)->status_flg & STAT_STATUS_FLAG_SCENARIO_B) {
        RE2_PTR_GET(g_mapui_scenario_room_ptr, u8)[STAT_MAP_SCENARIO_ROOM_IDX] = STAT_MAP_ROOM_SCENARIO_B;
    } else {
        RE2_PTR_GET(g_mapui_scenario_room_ptr, u8)[STAT_MAP_SCENARIO_ROOM_IDX] = STAT_MAP_ROOM_SCENARIO_A;
    }
    if (((StatusCoreGameState *)g_game_state)->status_flg >= 0) {
        if (((StatusCoreGameState *)g_game_state)->status_flg & STAT_STATUS_FLAG_EXTRA_MAP) {
            MapRoomEntry *p = RE2_PTR_GET(g_mapui_floor_desc_tbl[6].arr[0], MapRoomEntry);
            if ((((StatusCoreGameState *)g_game_state)->system_flg & STAT_SYS_FLAG_ALT_FILES) == 0) {
                bitflag_set(&g_map_special_icon_flags, 4);
            }
            p[0].hidden = 0;
            p[1].hidden = 0;
            p[2].hidden = 0;
            p[9].hidden = 0;
            p = RE2_PTR_GET(g_mapui_floor_desc_tbl[5].arr[0], MapRoomEntry);
            p[1].hidden = 0;
            p[9].hidden = 0;
            p[10].hidden = 0;
        } else {
            MapRoomEntry *p = RE2_PTR_GET(g_mapui_floor_desc_tbl[6].arr[0], MapRoomEntry);
            p[0].hidden = 1;
            p[1].hidden = 1;
            p[2].hidden = 1;
            p[9].hidden = 1;
            p = RE2_PTR_GET(g_mapui_floor_desc_tbl[5].arr[0], MapRoomEntry);
            p[1].hidden = 1;
            p[9].hidden = 1;
            p[10].hidden = 1;
        }
    } else {
        if (((StatusCoreGameState *)g_game_state)->status_flg & (STAT_STATUS_FLAG_SCENARIO_B | STAT_STATUS_FLAG_EXTRA_MAP)) {
            MapRoomEntry *p = RE2_PTR_GET(g_mapui_floor_desc_tbl[6].arr[0], MapRoomEntry);
            p[8].x = STAT_MAP_ROOM8_CLAIRE_B_X;
            p[8].y = STAT_MAP_ROOM8_CLAIRE_B_Y;
            p[8].w = STAT_MAP_ROOM8_CLAIRE_B_W;
            p[8].h = STAT_MAP_ROOM8_CLAIRE_B_H;
            p[8].u = STAT_MAP_ROOM8_CLAIRE_B_U;
            p[8].v = STAT_MAP_ROOM8_CLAIRE_B_V;
            if ((((StatusCoreGameState *)g_game_state)->system_flg & STAT_SYS_FLAG_ALT_FILES) == 0) {
                bitflag_set(&g_map_special_icon_flags, 4);
            }
            p[0].hidden = 0;
            p[1].hidden = 0;
            p[2].hidden = 0;
            p[9].hidden = 0;
            p = RE2_PTR_GET(g_mapui_floor_desc_tbl[5].arr[0], MapRoomEntry);
            p[1].hidden = 0;
            p[9].hidden = 0;
            p[10].hidden = 0;
        } else {
            MapRoomEntry *p = RE2_PTR_GET(g_mapui_floor_desc_tbl[6].arr[0], MapRoomEntry);
            p[8].x = STAT_MAP_ROOM8_CLAIRE_A_X;
            p[8].y = STAT_MAP_ROOM8_CLAIRE_A_Y;
            p[8].w = STAT_MAP_ROOM8_CLAIRE_A_W;
            p[8].h = STAT_MAP_ROOM8_CLAIRE_A_H;
            p[8].u = STAT_MAP_ROOM8_CLAIRE_A_U;
            p[8].v = STAT_MAP_ROOM8_CLAIRE_A_V;
            p[0].hidden = 1;
            p[1].hidden = 1;
            p[2].hidden = 1;
            p[9].hidden = 1;
            p = RE2_PTR_GET(g_mapui_floor_desc_tbl[5].arr[0], MapRoomEntry);
            p[1].hidden = 1;
            p[9].hidden = 1;
            p[10].hidden = 1;
        }
    }
}

void statcore_main_entry(void) {


    StatusCoreStatusWork *bf = (StatusCoreStatusWork *)g_stat_work;
    StatusCoreGameState *g = (StatusCoreGameState *)g_game_state;
    u32 i;

    task_suspend(0);
    g_pad_menu_mode_stack = (g_pad_menu_mode_stack << 1) | 1;
    g_stat_saved_video_mode = gfx_get_video_mode_idx();
    main_queue_video_mode(0);
    fade_set_bg_clear_mode(4, STAT_FADE_BG_CLEAR_MODE);
    pad_ctrl_set_repeat_config(STAT_PAD_REPEAT_MASK, STAT_PAD_REPEAT_TIMING);
    gfx_cam_set_projection(STAT_CAM_PROJECTION_DIST);
    g_screen_overlay_mode = 0;
    statcore_load_ui_textures();
    if (g->status_flg >= 0) {
        RE2_PTR_SET(g_mapui_floor6_rooms_ptr, void, &k_mapui_floor_rooms_leon);
    } else {
        RE2_PTR_SET(g_mapui_floor6_rooms_ptr, void, &k_mapui_floor_rooms_claire);
    }
    if (bf->icon_reload_req != 0) {
        statmenu_load_all_item_icons((void *)(RE2_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ICON_WORK_BUF_OFS));
        i = STAT_MAX_INV_SLOTS;
        do {
            i--;
            if (g->inv_slots[i].size_flag == 2) {
                statmenu_upload_inv_icon((i >> 1) + i, (void *)(RE2_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ICON_WORK_BUF_OFS + (g->inv_slots[i].item_id + STAT_TWO_SLOT_ICON_OFFSET) * STAT_ICON_TILE_BYTES));
            } else {
                statmenu_upload_inv_icon((i >> 1) + i, (void *)(RE2_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ICON_WORK_BUF_OFS + g->inv_slots[i].item_id * STAT_ICON_TILE_BYTES));
            }
        } while (i != 0);
        bf->icon_reload_req = 0;
    }
    if (bitflag_test(&g_item_picked_flags_a, STAT_PICKED_FLAG_SIDE_PACK) != 0) {
        ((StatusCoreGameState *)g_game_state)->max_inv_slots = STAT_MAX_INV_SLOTS;
    }
    if (((StatusCoreGameState *)g_game_state)->status_flg >= 0 && bitflag_test(&g_scenario_flags, STAT_SCENARIO_FLAG_LIGHTER) != 0) {
        ((StatusCoreGameState *)g_game_state)->inv_slots[10].item_id = STAT_ITEM_ID_LIGHTER;
    }
    for (i = 1; i < STAT_WEAPON_TABLE_COUNT_U; i++) {
        if (bitflag_test(&g_inf_ammo_weapon_flags, i) != 0) {
            ((StatItemAttrEntry *)g_stat_item_attr_tbl)[i].attr_flags |= STAT_ITEM_ATTR_INF_AMMO;
        } else {
            ((StatItemAttrEntry *)g_stat_item_attr_tbl)[i].attr_flags &= ~STAT_ITEM_ATTR_INF_AMMO;
        }
    }
    g_stat_saved_cam_cut = ((StatusCoreGameState *)g_game_state)->cam_cut_union.b.cam_cut_lo;
    RE2_PTR_SET(g_stat_saved_room_light_ptr, void, RE2_PTR_GET(RE2_PTR_GET(((StatusCoreGameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, void));
    ((StatusCoreGameState *)g_game_state)->cam_cut_union.cam_cut_word = 0;
    RE2_PTR_SET(RE2_PTR_GET(((StatusCoreGameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, void, &k_stat_dummy_room_header);
    statdraw_init_inv_grid_frame();
    statdraw_init_qty_digit_sprites();
    statdraw_init_equip_box_sprites();
    statdraw_init_ecg_monitor();
    statdraw_init_portrait_sprites();
    statdraw_init_primary_cursor();
    statdraw_init_combine_cursor();
    statdraw_init_top_bar_sprites();
    statdraw_init_bg_tile_grid();
    statdraw_init_msg_box_frame();
    bf->mode_substates[0] = 0;
    bf->mode_substates[1] = 0;
    bf->mode_substates[2] = 0;
    bf->mode_substates[3] = 0;
    bf->mode_substates[4] = 0;
    bf->mode_substates[5] = 0;
    bf->mode_substates[6] = 0;
    bf->mode_substates[7] = 0;
    bf->cursor_slot = 0;
    bf->combine_slot = 0;
    if (bf->saved_equip_flag != 0) {
        bf->prev_equip_slot = STAT_EQUIP_SLOT_NONE;
        bf->prev_equip_item = 0;
        bf->saved_equip_flag = 0;
        bf->equip_slot_idx = bf->saved_equip_slot;
        bf->equip_item_id = bf->saved_equip_item;
    } else {
        bf->prev_equip_slot = bf->equip_slot_idx;
        bf->prev_equip_item = bf->equip_item_id;
    }
    bf->redraw_req = 1;
    bf->anim_timer_a = 0;
    bf->anim_timer_b = 0;
    statmenu_vram_clear_stub(0);
    statcore_compact_inventory();
    while (1) {
        prim_reset_rdp_cache();
        RE2_FPTR_GET(k_stat_screen_mode_handlers[bf->screen_mode][bf->mode_substates[0]], StatModeHandlerFn)();
        task_sleep(1);
    }
}

void statcore_exit_cleanup(void) {

    StatusCoreStatusWork *m;

    n64_sched_set_audio_pause(0);
    m = (StatusCoreStatusWork *)g_stat_work;
    statmenu_vram_clear_stub(1);
    if (((StatusCoreGameState *)g_game_state)->cur_room_id == STAT_NO_EQUIP_ROOM_A || ((StatusCoreGameState *)g_game_state)->cur_room_id == STAT_NO_EQUIP_ROOM_B || ((StatusCoreGameState *)g_game_state)->cur_room_id == STAT_NO_EQUIP_ROOM_C) {
        u8 t0 = m->equip_slot_idx;
        u8 t1 = m->equip_item_id;
        ((StatusCoreStatusWork *)g_stat_work)->equip_slot_idx = STAT_EQUIP_SLOT_NONE;
        ((StatusCoreStatusWork *)g_stat_work)->equip_item_id = 0;
        m->saved_equip_flag = 1;
        m->saved_equip_slot = t0;
        m->saved_equip_item = t1;
    }
    if (m->screen_mode == 1) {
        statcore_item_use_exit_noop(&g_player_actor);
        wpn_unload_parts(&g_player_actor);
        wpn_load_model_and_anim(&g_player_actor);
    }
    if (m->prev_equip_item != m->equip_item_id) {
        ((StatusCoreGameState *)g_game_state)->equip_wpn_word.h &= STAT_EQUIP_WPN_FLAGS_MASK;
        if (m->equip_item_id != 0) {
            ((StatusCoreGameState *)g_game_state)->equip_wpn_word.h |= ((StatusCoreGameState *)g_game_state)->inv_slots[m->equip_slot_idx].item_id;
        } else {
            ((StatusCoreGameState *)g_game_state)->equip_wpn_word.h &= STAT_EQUIP_WPN_FLAGS_MASK;
        }
        wpn_unload_parts(&g_player_actor);
        wpn_load_model_and_anim(&g_player_actor);
        if (((StatusCoreGameState *)g_game_state)->status_flg & STAT_STATUS_FLAG_MIRROR_ROOM) {
#if defined(__mips__) || defined(_MIPS_SZPTR)
            ((void (*)(void *))mirror_pre_pass_noop)(&g_player_actor);
#else
            mirror_pre_pass_noop();
#endif
        }
        bgm_ctrl_load_weapon_se_bank(((StatusCoreGameState *)g_game_state)->equip_wpn_word.b.lo);
    }
    if (m->screen_mode == 2) {
        g_cam_cut_pending_flag = 1;
    } else {
        g_cam_cut_pending_flag = 2;
    }
    m->screen_mode = 0;
    if (((StatusCoreGameState *)g_game_state)->inv_slots[m->equip_slot_idx].quantity != 0) {
        ((StatusCoreGameState *)g_game_state)->weapon_ready_flg |= 1;
    }
    g_screen_overlay_mode = 2;
    main_queue_video_mode(g_stat_saved_video_mode);
    fade_set_bg_clear_mode(0, 0);
    {
        s32 cam = g_stat_saved_cam_cut;
        ((StatusCoreGameState *)g_game_state)->cam_cut_union.cam_cut_word = cam;
        gfx_cam_set_projection(RE2_PTR_GET(RE2_PTR_GET(((StatusCoreGameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->cam_list, StatRdtCamEntry)[cam].fov_fixed >> 7);
    }
    RE2_PTR_SET(RE2_PTR_GET(((StatusCoreGameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, void, RE2_PTR_GET(g_stat_saved_room_light_ptr, void));
    task_resume(0);
    g_main_cached_bg1_id = -1;
    g_main_cached_bg0_id = -1;
    g_pad_menu_mode_stack >>= 1;
    main_queue_bg_image(g_main_active_bg_id);
    main_request_bg_zbuf_clear();
    task_exit();
}

void statcore_begin_fade_out(void) {
    fade_start_channel(STAT_FADE_START_ALPHA, STAT_FADE_OUT_SPEED, 7, 1);
    g_stat_work_substate = 1;
}

void statcore_wait_fade_out(void) {

    if (fade_is_channel_done(0) != 0) {
        fade_start_channel(STAT_FADE_START_ALPHA, 0, 7, 1);
        fade_set_channel_rect(0, S16_MAX_VAL, HALFWORD_MASK, NULL);
        g_stat_work[0] = 2;
    }
}

void statcore_swap_partner_inventory(s32 partner_id) {

    StatusCoreGameState *g = (StatusCoreGameState *)g_game_state;
    Re2StatusWork *m = (Re2StatusWork *)g_stat_work;
    u32 i = 0;

    if ((u32)(partner_id - STAT_PARTNER_ID_ADA) < 2U) {
        u32 base;
        u32 cur;
        cur = m->equip_slot_idx;
        g->saved_equip_slot = cur;
        g->saved_max_slots = g->max_inv_slots;
        bitflag_set(&g_common_flags, STAT_COMMON_FLAG_PARTNER_SWAP);
        if (partner_id == STAT_PARTNER_ID_ADA) {
            base = 0;
            m->equip_item_id = WPN_HANDGUN_CLAIRE;
            m->equip_slot_idx = 0;
        } else {
            base = STAT_INIT_INV_STRIDE;
            m->equip_item_id = 0;
            m->equip_slot_idx = STAT_EQUIP_SLOT_NONE;
        }
        g->max_inv_slots = 8;
        while (i < STAT_INIT_INV_STRIDE) {
            g->saved_inv_slots[i].item_id = g->inv_slots[i].item_id;
            g->saved_inv_slots[i].quantity = g->inv_slots[i].quantity;
            g->saved_inv_slots[i].size_flag = g->inv_slots[i].size_flag;
            g->inv_slots[i].item_id = k_stat_partner_inventory_table[base + i].item_id;
            g->inv_slots[i].quantity = k_stat_partner_inventory_table[base + i].quantity;
            g->inv_slots[i].size_flag = k_stat_partner_inventory_table[base + i].size_flag;
            i++;
        }
    } else {
        if (bitflag_test(&g_common_flags, STAT_COMMON_FLAG_PARTNER_SWAP) != 0) {
            for (i = 0; i < STAT_MAX_INV_SLOTS; i++) {
                g->inv_slots[i].item_id = g->saved_inv_slots[i].item_id;
                g->inv_slots[i].quantity = g->saved_inv_slots[i].quantity;
                g->inv_slots[i].size_flag = g->saved_inv_slots[i].size_flag;
            }
            g->max_inv_slots = g->saved_max_slots;
            if ((m->equip_slot_idx = g->saved_equip_slot) != STAT_EQUIP_SLOT_NONE) {
                m->equip_item_id = g->inv_slots[g->saved_equip_slot].item_id;
            } else {
                m->equip_item_id = 0;
            }
            if (partner_id & 1) {
                g->inv_slots[10].item_id = STAT_ITEM_ID_LOCKPICK;
                g->inv_slots[10].quantity = 1;
                g->inv_slots[10].size_flag = 0;
            } else {
                g->inv_slots[10].item_id = STAT_ITEM_ID_LIGHTER;
                g->inv_slots[10].quantity = 1;
                g->inv_slots[10].size_flag = 0;
            }
        }
        bitflag_clear(&g_common_flags, STAT_COMMON_FLAG_PARTNER_SWAP);
    }
}

void statcore_item_use_exit_noop(void *actor) {

}

s32 statcore_add_collected_file(s32 file_id) {

    u32 i = 0;

    if ((u32)(file_id - STAT_EX_FILE_BASE_ID) < STAT_EX_FILE_COUNT_U) {
        u8 idx;
        u8 mod;
        if (((Re2GameState *)g_game_state)->ex_file_count == INVALID_IDX_U8) {
            ((Re2GameState *)g_game_state)->ex_file_count = 1;
        } else {
            ((Re2GameState *)g_game_state)->ex_file_count++;
            if (((Re2GameState *)g_game_state)->ex_file_count >= STAT_EX_FILE_MAX_COUNT) {
                task_exit();
                return 0;
            }
        }
        idx = (((Re2GameState *)g_game_state)->ex_file_count - 1) / 2;
        mod = (((Re2GameState *)g_game_state)->ex_file_count - 1) % 2;
        if (mod == 0) {
            ((Re2GameState *)g_game_state)->ex_file_nibbles[idx] = (((Re2GameState *)g_game_state)->ex_file_nibbles[idx] & BIT_MASK_4) | ((file_id - STAT_EX_FILE_BASE_ID) << 4);
            return ((Re2GameState *)g_game_state)->ex_file_count - 1;
        } else {
            ((Re2GameState *)g_game_state)->ex_file_nibbles[idx] = (((Re2GameState *)g_game_state)->ex_file_nibbles[idx] & STAT_HI_NIBBLE_MASK) | (file_id - STAT_EX_FILE_BASE_ID);
            return ((Re2GameState *)g_game_state)->ex_file_count - 1;
        }
    }

    for (; i < STAT_FILE_LOG_MAX_U; i++) {
        if (((Re2GameState *)g_game_state)->file_log[i] == INVALID_IDX_U8) {
            ((Re2GameState *)g_game_state)->file_log[i] = file_id;
            return i;
        }
    }
}

void statcore_mark_room_visited(void) {


    s32 room_bit_idx;

    room_bit_idx = 0;
    switch (((Re2GameState *)g_game_state)->stage_no) {
    case STAT_STAGE_1:
        break;
    case STAT_STAGE_2:
        room_bit_idx = STAT_STAGE2_ROOM_BIT_BASE;
        break;
    case STAT_STAGE_3:
        room_bit_idx = STAT_STAGE3_ROOM_BIT_BASE;
        break;
    case STAT_STAGE_4:
        room_bit_idx = STAT_STAGE4_ROOM_BIT_BASE;
        break;
    case STAT_STAGE_5:
        room_bit_idx = STAT_STAGE5_ROOM_BIT_BASE;
        break;
    case STAT_STAGE_6:
        room_bit_idx = STAT_STAGE6_ROOM_BIT_BASE;
        break;
    case STAT_STAGE_7:
        room_bit_idx = STAT_STAGE7_ROOM_BIT_BASE;
        break;
    }
    room_bit_idx += ((Re2GameState *)g_game_state)->room_no;
    bitflag_set(&g_map_visited_room_flags, room_bit_idx);
    bitflag_set(&g_map_visited_area_flags, mapui_room_to_area_index(((Re2GameState *)g_game_state)->stage_no, ((Re2GameState *)g_game_state)->room_no));
}

void statcore_draw_item_name(s32 pos_x, s32 pos_y, s32 color_flags, u32 item_id) {


    s32 v = 0;

    if (item_id < STAT_ITEM_ATTR_COUNT_U) {
        v = ((StatItemAttrEntry *)g_stat_item_attr_tbl)[item_id].examine_flag_idx & BIT_MASK_4;
    }
    color_flags |= STAT_FONT_FLAG_ENGLISH;
    if (v != 0 && bitflag_test(&g_item_examined_flags, v) != 0) {
        font_draw_item_name(pos_x, pos_y, color_flags, v + STAT_ITEM_EXAMINED_NAME_BASE);
    } else {
        font_draw_item_name(pos_x, pos_y, color_flags, item_id);
    }
}

void statcore_set_inv_slot(s32 slot_idx, s8 item_id, s8 quantity, s8 size_flag) {

    ((StatusCoreGameState *)g_game_state)->inv_slots[slot_idx].item_id = item_id;
    ((StatusCoreGameState *)g_game_state)->inv_slots[slot_idx].quantity = quantity;
    ((StatusCoreGameState *)g_game_state)->inv_slots[slot_idx].size_flag = size_flag;
}

void statcore_set_inv_slot_qty(s32 slot_idx, s8 quantity) {

    if (((StatusCoreGameState *)g_game_state)->inv_slots[slot_idx].size_flag == 1) {
        ((StatusCoreGameState *)g_game_state)->inv_slots[slot_idx + 1].quantity = quantity;
    }
    if (((StatusCoreGameState *)g_game_state)->inv_slots[slot_idx].size_flag == 2) {
        ((StatusCoreGameState *)g_game_state)->inv_slots[slot_idx - 1].quantity = quantity;
    }
    ((StatusCoreGameState *)g_game_state)->inv_slots[slot_idx].quantity = quantity;
}

s32 statcore_get_health_grade(void) {

    u32 hp = ((StatusCoreGameState *)g_game_state)->hp;
    u32 max_hp = ((StatusCoreGameState *)g_game_state)->max_hp;
    if (((StatusCoreGameState *)g_game_state)->poison_flag != 0) {
        return 4;
    }
    if ((max_hp >> 1) < hp) {
        return 0;
    }
    if (hp >= STAT_HP_CAUTION_MIN_U) {
        return 1;
    }
    if (hp >= STAT_HP_ORANGE_MIN_U) {
        return 2;
    }
    return 3;
}

s32 statcore_is_two_slot_item(s32 item_id) {
    return (u32) (item_id - WPN_SPARK_SHOT) < 6U;
}

u8 statcore_find_combine_recipe(void) {

    Re2StatusWork *m = (Re2StatusWork *)g_stat_work;
    u32 c = m->cursor_slot;
    u32 d = m->combine_slot;
    u32 vc = ((StatusCoreGameState *)g_game_state)->inv_slots[c].item_id;
    u32 vd = ((StatusCoreGameState *)g_game_state)->inv_slots[d].item_id;
    u32 i = 0;
    StatCombineRecipePair *p;

    if (d != c && vd != 0) {
        u32 cnt = ((StatItemAttrEntry *)g_stat_item_attr_tbl)[vc].combine_cnt;
        if (cnt != 0) {
            p = RE2_PTR_GET(((StatItemAttrEntry *)g_stat_item_attr_tbl)[vc].combine_pairs, StatCombineRecipePair);
            do {
                i++;
                if (p->partner_item_id == vd) {
                    goto found;
                }
                p++;
            } while (i < cnt);
        }
    }
    return 0;
found:
    m->result_qty = p->result_qty;
    m->result_size = p->result_size;
    return p->result_item_id;
}

s32 statcore_find_or_count_empty(s32 count_all) {

    u32 i = 0;
    u32 cnt = 0;

    do {
        if (((StatusCoreGameState *)g_game_state)->inv_slots[i].item_id == 0) {
            cnt++;
            if (count_all == 0) {
                return i;
            }
        }
        i++;
    } while (i < ((Re2GameStateSaveHi *)g_game_state_save_hi)->max_inv_slots);
    return count_all ? (s32)cnt : -1;
}

u32 statcore_find_item_slot(s32 item_id) {

    u32 i = 0;

    do {
        if (((StatusCoreGameState *)g_game_state)->inv_slots[i].item_id == item_id) {
            return i;
        }
        i++;
    } while (i < ((Re2GameStateSaveHi *)g_game_state_save_hi)->max_inv_slots);
    return -1U;
}

void statcore_compact_inventory(void) {

    StatusCoreGameState *g = (StatusCoreGameState *)g_game_state;
    StatusCoreStatusWork *m = (StatusCoreStatusWork *)g_stat_work;
    s32 slot = statcore_find_or_count_empty(0);
    u32 i = slot + 1;

    if (slot == 9) {
        statmenu_clear_inv_icon_tile(STAT_ICON_TILE_LAST_SLOT);
        g->inv_slots[slot].item_id = 0;
        g->inv_slots[slot].quantity = 0;
        g->inv_slots[slot].size_flag = 0;
        return;
    }
    if (slot >= 0 && i < STAT_MAX_INV_SLOTS) {
        do {
            statmenu_copy_inv_icon_tile((i >> 1) + i, ((i - 1) >> 1) + (i - 1));
            g->inv_slots[i - 1].item_id = g->inv_slots[i].item_id;
            g->inv_slots[i - 1].quantity = g->inv_slots[i].quantity;
            g->inv_slots[i - 1].size_flag = g->inv_slots[i].size_flag;
            if (m->equip_slot_idx == i) {
                m->equip_slot_idx = i - 1;
            }
            if (m->saved_equip_slot == i) {
                m->saved_equip_slot = i - 1;
            }
            i++;
        } while (i < g->max_inv_slots);
        statmenu_clear_inv_icon_tile(((i - 1) >> 1) + (i - 1));
        g->inv_slots[i - 1].item_id = 0;
        g->inv_slots[i - 1].quantity = 0;
        g->inv_slots[i - 1].size_flag = 0;
    }
}

void statcore_shift_inv_two_slots(s32 shift_down) {

    StatusCoreGameState *g = (StatusCoreGameState *)g_game_state;
    Re2StatusWork *m = (Re2StatusWork *)g_stat_work;
    u32 i;

    if (shift_down == 1) {
        i = g->max_inv_slots - 2;
        do {
            i--;
            g->inv_slots[i + 2].item_id = g->inv_slots[i].item_id;
            g->inv_slots[i + 2].quantity = g->inv_slots[i].quantity;
            g->inv_slots[i + 2].size_flag = g->inv_slots[i].size_flag;
            statmenu_copy_inv_icon_tile((i >> 1) + i, (i >> 1) + i + 3);
        } while (i != 0);
        if (m->equip_slot_idx < g->max_inv_slots - 2 && m->equip_slot_idx != STAT_EQUIP_SLOT_NONE) {
            m->equip_slot_idx += 2;
            return;
        }
        m->equip_slot_idx = STAT_EQUIP_SLOT_NONE;
        m->equip_item_id = 0;
        return;
    }
    i = 0;
    do {
        g->inv_slots[i].item_id = g->inv_slots[i + 2].item_id;
        g->inv_slots[i].quantity = g->inv_slots[i + 2].quantity;
        g->inv_slots[i].size_flag = g->inv_slots[i + 2].size_flag;
        statmenu_copy_inv_icon_tile((i >> 1) + i + 3, (i >> 1) + i);
        i++;
    } while (i < (u32)(g->max_inv_slots - 2));
    statcore_set_inv_slot(g->max_inv_slots - 1, 0, 0, 0);
    statmenu_clear_inv_icon_tile(STAT_ICON_TILE_TAIL_A);
    statcore_set_inv_slot(g->max_inv_slots - 2, 0, 0, 0);
    statmenu_clear_inv_icon_tile(STAT_ICON_TILE_TAIL_B);
    if (m->equip_slot_idx < 2 || m->equip_slot_idx == STAT_EQUIP_SLOT_NONE) {
        m->equip_slot_idx = STAT_EQUIP_SLOT_NONE;
        m->equip_item_id = 0;
    } else {
        m->equip_slot_idx -= 2;
    }
}
