/* game/ui/status_core.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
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
    u8 pad0[0x19A5C];
    s32 status_flg;
} StatTexLoadGameState;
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
typedef struct {
    u8 pad0[8];
    u8 equip_slot_idx;
    u8 pad09;
    u8 equip_item_id;
} StatInitWork;
typedef struct {
    u8 pad0[0x19A3C];
    u32 system_flg;
    u8 pad19A40[0x1C];
    s32 status_flg;
    u8 pad19A60[0x28];
    u8 player_id;
    u8 pad19A89[0x79FF];
    u8 max_inv_slots;
    u8 pad21489[0x1F];
    s32 map_flags;
    u8 pad214AC[0x378];
    u8 bonus_slot_item;
    u8 bonus_slot_qty;
    u8 bonus_slot_size;
    u8 pad21827[0x11D];
    u8 file_log[24];
    u8 pad2195C[7];
    u8 ex_file_nibbles[8];
    u8 ex_file_count;
} StatInitInvGameState;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
} StatSessionInvSlot;
typedef struct {
    u8 pad0[0x19A3C];
    u32 system_flg;
    u8 pad19A40[0x19A5C - 0x19A40];
    s32 status_flg;
    u8 pad19A60[0x19C70 - 0x19A60];
    u16 weapon_ready_flg;
    u8 pad19C72[0x2148E - 0x19C72];
    u8 map_init_flg;
    u8 pad2148F[0x214A8 - 0x2148F];
    u8 map_flags[0x21818 - 0x214A8];
    StatSessionInvSlot inv_slots[12];
} StatSessionGameState;
typedef struct {
    u8 mode_substates[8];
    u8 equip_slot_idx;
    u8 pad09[7];
    u8 screen_mode;
    u8 pad11[0xA];
    u8 icon_reload_req;
    u8 pad1C[0x10];
    s16 cursor_timer;
    u8 pad2E[0x358A - 0x2E];
    u8 sub_menu_flag;
    u8 saved_equip_flag;
} StatSessionWork;
typedef struct {
    u8 pad0[0xF];
    u8 room0_hidden;
    u8 pad10[0xF];
    u8 room1_hidden;
    u8 pad20[0xF];
    u8 room2_hidden;
    u8 pad30[0x50];
    u8 room8_x;
    u8 room8_y;
    u8 room8_w;
    u8 room8_h;
    s16 room8_u;
    s16 room8_v;
    u8 pad88[0x9F - 0x88];
    u8 room9_hidden;
    u8 padA0[0xF];
    u8 room10_hidden;
} MapFloorRoomDesc;
typedef struct {
    F5_PTR_CELL(MapFloorRoomDesc) arr[1];
    u8 pad04[4];
} MapFloorDescEntry;
typedef void (*StatModeHandlerFn)(void);
typedef struct {
    u8 item_id;
    u8 quantity;
    u8 size_flag;
    u8 reserved;
} StatMainInvSlot;
typedef struct {
    u8 pad0[0x2C];
    F5_PTR_CELL(void) room_light_ptr;
} StatMainRdtHeader;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(StatMainRdtHeader) rdt_hdr;
    u8 pad18280[0x17DC];
    s32 status_flg;
    u8 pad19A60[0x7A28];
    u8 max_inv_slots;
    u8 pad21489[0x173];
    union {
        u16 cam_cut_word;
        struct {
            u8 cam_cut_hi;
            u8 cam_cut_lo;
        } b;
    } cam_cut_union;
    u8 pad215FE[0x21A];
    StatMainInvSlot slots[10];
    u8 special_item_id;
} StatMainGameState;
typedef struct {
    u8 pad0[0x215FD];
    u8 cam_cut_lo;
} StatMainCamCutState;
typedef struct {
    u8 routine_0;
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 routine_4;
    u8 routine_5;
    u8 routine_6;
    u8 routine_7;
    u8 equip_slot_idx;
    u8 prev_equip_slot;
    u8 equip_item_id;
    u8 prev_equip_item;
    u8 cursor_slot;
    u8 combine_slot;
    u8 padE[2];
    u8 screen_mode;
    u8 pad11[5];
    u8 redraw_req;
    u8 pad17[4];
    u8 icon_reload_req;
    u8 pad1C[0x24];
    u16 anim_timer_a;
    u16 anim_timer_b;
    u8 pad44[0x3547];
    u8 saved_equip_flag;
    u8 saved_equip_slot;
    u8 saved_equip_item;
} StatMainWork;
typedef struct {
    u8 pad0[2];
    u8 attr_flags;
    u8 pad3[5];
} StatItemAttrEntry;
typedef struct {
    u8 value;
} StatUnusedFlagByte;
typedef struct {
    u8 item_id;
    u8 quantity;
    u8 size_flag;
    u8 reserved;
} StatExitInvSlot;
typedef struct {
    u8 pad0[2];
    u16 fov_fixed;
    u8 pad4[0x1C];
} StatRdtCamEntry;
typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(StatRdtCamEntry) cam_list;
    u8 pad28[4];
    F5_PTR_CELL(void) room_light_ptr;
} StatExitRdtHeader;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(StatExitRdtHeader) rdt_hdr;
    u8 pad18280[0x17DC];
    u32 status_flg;
    u8 pad19A60[0x1CA];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } equip_wpn_word;
    u8 pad19C2C[0x44];
    u16 weapon_ready_flg;
    u8 pad19C72[0x795A];
    s16 cur_room_id;
    u8 pad215CE[0x2E];
    s16 cur_cam_cut;
    u8 pad215FE[0x21A];
    StatExitInvSlot inv_slots[16];
} StatExitGameState;
typedef struct {
    u8 pad0[8];
    u8 equip_slot_idx;
    u8 pad9;
    u8 equip_item_id;
    u8 prev_equip_item;
    u8 padC[4];
    u8 screen_mode;
    u8 pad11[0x357A];
    s8 saved_equip_flag;
    u8 saved_equip_slot;
    u8 saved_equip_item;
} StatExitWork;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
} StatPartnerInvSlot;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
} StatPartnerInitSlot;
typedef struct {
    u8 pad0[0x1853A];
    u8 saved_equip_slot;
    u8 saved_max_slots;
    StatPartnerInvSlot saved_inv_slots[12];
    u8 pad1856C[0x21488 - 0x1856C];
    u8 max_inv_slots;
    u8 pad21489[0x21818 - 0x21489];
    StatPartnerInvSlot inv_slots[12];
} StatPartnerGameState;
typedef struct {
    u8 pad0[8];
    u8 equip_slot_idx;
    u8 pad09;
    u8 equip_item_id;
} StatPartnerWork;
typedef struct {
    u8 pad0[0x21944];
    u8 file_log[24];
    u8 pad2195C[7];
    u8 ex_file_nibbles[8];
    u8 ex_file_count;
} StatFileLogGameState;
typedef struct {
    u8 pad[0x215F8];
    s16 stage_id;
    s16 room_id;
} StatVisitedRoomGameState;
typedef struct {
    u8 pad0[1];
    u8 examine_flag_idx;
    u8 pad1[6];
} StatItemNameAttr;
typedef struct {
    u8 pad[0x21818];
    struct {
        s8 a;
        s8 b;
        s8 c;
        s8 d;
    } arr[16];
} StatSetSlotGameState;
typedef struct {
    u8 item_id;
    s8 quantity;
    u8 size_flag;
    u8 reserved;
} StatQtyInvSlot;
typedef struct {
    u8 pad[0x21818];
    StatQtyInvSlot arr[32];
} StatSetQtyGameState;
typedef struct {
    u8 pad0[0x19C72];
    s16 hp;
    u8 pad1[0xA];
    s16 max_hp;
    u8 pad2[0xB4];
    u16 poison_flag;
} StatHealthGameState;
typedef struct {
    u8 item_id;
    u8 pad[3];
} StatCombineInvSlot;
typedef struct {
    u8 pad0[0x21818];
    StatCombineInvSlot inv_slots[32];
} StatCombineGameState;
typedef struct {
    u8 pad0[0xC];
    u8 cursor_slot;
    u8 combine_slot;
    u8 pad1[0x26 - 0xE];
    u8 result_qty;
    u8 result_size;
} StatCombineWork;
typedef struct {
    u8 partner_item_id;
    u8 result_item_id;
    u8 result_qty;
    u8 result_size;
} StatCombineRecipePair;
typedef struct {
    u8 pad0[3];
    u8 cnt;
    F5_PTR_CELL(StatCombineRecipePair) pairs;
} StatCombineAttrEntry;
typedef struct {
    u8 pad0[0x21818];
    struct {
        u8 item_id;
        u8 pad[3];
    } arr[256];
} StatEmptySlotGameState;
typedef struct {
    u8 pad0[0x1488];
    u8 max_inv_slots;
} StatEmptySlotSaveHi;
typedef struct {
    u8 item_id;
    u8 pad[3];
} StatFindInvSlot;
typedef struct {
    u8 pad[0x21818];
    StatFindInvSlot arr[32];
} StatFindItemGameState;
typedef struct {
    u8 pad[0x1488];
    u8 max_inv_slots;
} StatFindItemSaveHi;
typedef struct {
    u8 id;
    u8 qty;
    u8 size_flag;
    u8 pad;
} StatCompactInvSlot;
typedef struct {
    u8 pad0[0x21488];
    u8 max_inv_slots;
    u8 pad21489[0x38F];
    StatCompactInvSlot inv_slots[12];
} StatCompactGameState;
typedef struct {
    u8 pad0[8];
    u8 equip_slot_idx;
    u8 pad9[0x3583];
    u8 saved_equip_slot;
} StatCompactWork;
typedef struct {
    u8 pad0[0x21488];
    u8 max_inv_slots;
    u8 pad21489[0x38F];
    StatExitInvSlot inv_slots[16];
} StatShiftGameState;
typedef struct {
    u8 pad0[8];
    u8 equip_slot_idx;
    u8 pad9;
    s8 equip_item_id;
} StatShiftWork;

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
extern F5_PTR_CELL(u8) g_mapui_scenario_room_ptr;
extern s32 g_scenario_flags;
extern s32 g_item_picked_flags_a;
extern u8 g_screen_overlay_mode;
extern u32 g_pad_menu_mode_stack;
extern F5_FPTR_CELL(StatModeHandlerFn) k_stat_screen_mode_handlers[][3];
extern s32 k_stat_dummy_room_header;
extern u8 g_stat_saved_cam_cut;
extern s32 k_mapui_floor_rooms_leon;
extern s32 k_mapui_floor_rooms_claire;
extern F5_PTR_CELL(void) g_mapui_floor6_rooms_ptr;
extern s32 g_stat_saved_video_mode;
extern s32 g_player_actor;
extern s32 g_main_cached_bg0_id;
extern s32 g_main_cached_bg1_id;
extern u8 g_cam_cut_pending_flag;
extern s32 g_main_active_bg_id;
extern u8 g_stat_work_substate;
extern StatPartnerInitSlot k_stat_partner_inventory_table[];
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
extern F5_PTR_CELL(u8) g_arena_asset_work_buf;
extern u8 g_game_state[];
extern u8 g_game_state_save_hi[];
extern StatInvSlot g_player_inventory_slots[];
extern u8 g_stat_item_attr_tbl[];
extern F5_PTR_CELL(void) g_stat_saved_room_light_ptr;
extern u8 g_stat_work[];
void statcore_item_use_exit_noop(void *actor);
void statcore_compact_inventory(void);

void statcore_load_ui_textures(void) {

    void *tmp;
    void *base;
    u32 i;
    StatInvSlot *p;

    base = F5_PTR(void, g_gfx_bg_color_buf_0);
    if (((StatTexLoadGameState *)g_game_state)->status_flg >= 0) {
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
        u8 *buf = F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ICON_WORK_BUF_OFS;
        StatInvSlot *q = g_player_inventory_slots;
        p = q + STAT_MAX_INV_SLOTS;
        statmenu_load_all_item_icons(buf);
    }
    i = STAT_MAX_INV_SLOTS;
    do {
        p--;
        i--;
        if (p->size_flag == 2) {
            statmenu_upload_inv_icon((i >> 1) + i, F5_PTR_GET(g_arena_asset_work_buf, u8) + ((p->item_id + STAT_TWO_SLOT_ICON_OFFSET) * STAT_ICON_TILE_BYTES + STAT_ICON_WORK_BUF_OFS));
        } else {
            statmenu_upload_inv_icon((i >> 1) + i, F5_PTR_GET(g_arena_asset_work_buf, u8) + (p->item_id * STAT_ICON_TILE_BYTES + STAT_ICON_WORK_BUF_OFS));
        }
    } while (i != 0);
}

void statcore_init_player_inventory(void) {

    StatInvSlot *slot;
    s32 i;
    s32 base;
    StatInitWork *bf;

    slot = g_player_inventory_slots;
    i = STAT_INIT_INV_STRIDE;
    base = 0;
    bf = (StatInitWork *)g_stat_work;
    if (((StatInitInvGameState *)g_game_state)->status_flg < 0) {
        base = STAT_INIT_INV_STRIDE;
    }
    if (((StatInitInvGameState *)g_game_state)->player_id == STAT_PLAYER_ID_HUNK) {
        base = STAT_INIT_INV_STRIDE * 2;
    }
    if (((StatInitInvGameState *)g_game_state)->player_id == STAT_PLAYER_ID_TOFU) {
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
    ((StatInitInvGameState *)g_game_state)->max_inv_slots = 8;
    ((StatInitInvGameState *)g_game_state)->map_flags = 0;
    bitflag_set(&g_inf_ammo_weapon_flags, WPN_GATLING_GUN);
    bitflag_clear(&g_common_flags, STAT_COMMON_FLAG_INIT_CLR);
    i = STAT_FILE_LOG_MAX;
    do {
        i--;
        ((StatInitInvGameState *)g_game_state)->file_log[i] = INVALID_IDX_U8;
    } while (i != 0);
    if (g_status_keep_files_flag == 0) {
        i = 8;
        do {
            i--;
            ((StatInitInvGameState *)g_game_state)->ex_file_nibbles[i] = 0;
        } while (i != 0);
        ((StatInitInvGameState *)g_game_state)->ex_file_count = INVALID_IDX_U8;
    }
    if (((StatInitInvGameState *)g_game_state)->status_flg & STAT_STATUS_FLAG_ARRANGE_MODE) {
        if (!(((StatInitInvGameState *)g_game_state)->system_flg & STAT_SYS_FLAG_ALT_FILES) && !(((StatInitInvGameState *)g_game_state)->status_flg & STAT_STATUS_FLAG_SCENARIO_B)) {
            if (((StatInitInvGameState *)g_game_state)->status_flg >= 0) {
                ((StatInitInvGameState *)g_game_state)->file_log[0] = STAT_FILE_ID_LEON_MEMO;
            } else {
                ((StatInitInvGameState *)g_game_state)->file_log[0] = STAT_FILE_ID_CLAIRE_MEMO;
            }
        }
        ((StatInitInvGameState *)g_game_state)->bonus_slot_item = STAT_BONUS_ITEM_SMG_ID;
        ((StatInitInvGameState *)g_game_state)->bonus_slot_qty = STAT_BONUS_ITEM_SMG_QTY;
        ((StatInitInvGameState *)g_game_state)->bonus_slot_size = 0;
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
    ((StatSessionWork *)g_stat_work)->screen_mode = 0;
    ((StatSessionWork *)g_stat_work)->cursor_timer = 0;
    ((StatSessionWork *)g_stat_work)->icon_reload_req = 0;
    ((StatSessionWork *)g_stat_work)->sub_menu_flag = 0;
    ((StatSessionWork *)g_stat_work)->saved_equip_flag = 0;
    ((StatSessionWork *)g_stat_work)->mode_substates[0] = 0;
    ((StatSessionWork *)g_stat_work)->mode_substates[1] = 0;
    ((StatSessionWork *)g_stat_work)->mode_substates[2] = 0;
    ((StatSessionWork *)g_stat_work)->mode_substates[3] = 0;
    ((StatSessionWork *)g_stat_work)->mode_substates[4] = 0;
    ((StatSessionWork *)g_stat_work)->mode_substates[5] = 0;
    ((StatSessionWork *)g_stat_work)->mode_substates[6] = 0;
    ((StatSessionWork *)g_stat_work)->mode_substates[7] = 0;
    if (((StatSessionGameState *)g_game_state)->inv_slots[((StatSessionWork *)g_stat_work)->equip_slot_idx].b != 0) {
        ((StatSessionGameState *)g_game_state)->weapon_ready_flg |= 1;
    }
    if (((StatSessionGameState *)g_game_state)->map_init_flg & 1) {
        bitflag_clear(((StatSessionGameState *)g_game_state)->map_flags, STAT_MAP_FLAG_INIT_BIT);
    } else {
        bitflag_set(((StatSessionGameState *)g_game_state)->map_flags, STAT_MAP_FLAG_INIT_BIT);
    }
    if (((StatSessionGameState *)g_game_state)->status_flg & STAT_STATUS_FLAG_SCENARIO_B) {
        F5_PTR_GET(g_mapui_scenario_room_ptr, u8)[STAT_MAP_SCENARIO_ROOM_IDX] = STAT_MAP_ROOM_SCENARIO_B;
    } else {
        F5_PTR_GET(g_mapui_scenario_room_ptr, u8)[STAT_MAP_SCENARIO_ROOM_IDX] = STAT_MAP_ROOM_SCENARIO_A;
    }
    if (((StatSessionGameState *)g_game_state)->status_flg >= 0) {
        if (((StatSessionGameState *)g_game_state)->status_flg & STAT_STATUS_FLAG_EXTRA_MAP) {
            MapFloorRoomDesc *p = F5_PTR_GET(g_mapui_floor_desc_tbl[6].arr[0], MapFloorRoomDesc);
            if ((((StatSessionGameState *)g_game_state)->system_flg & STAT_SYS_FLAG_ALT_FILES) == 0) {
                bitflag_set(&g_map_special_icon_flags, 4);
            }
            p->room0_hidden = 0;
            p->room1_hidden = 0;
            p->room2_hidden = 0;
            p->room9_hidden = 0;
            p = F5_PTR_GET(g_mapui_floor_desc_tbl[5].arr[0], MapFloorRoomDesc);
            p->room1_hidden = 0;
            p->room9_hidden = 0;
            p->room10_hidden = 0;
        } else {
            MapFloorRoomDesc *p = F5_PTR_GET(g_mapui_floor_desc_tbl[6].arr[0], MapFloorRoomDesc);
            p->room0_hidden = 1;
            p->room1_hidden = 1;
            p->room2_hidden = 1;
            p->room9_hidden = 1;
            p = F5_PTR_GET(g_mapui_floor_desc_tbl[5].arr[0], MapFloorRoomDesc);
            p->room1_hidden = 1;
            p->room9_hidden = 1;
            p->room10_hidden = 1;
        }
    } else {
        if (((StatSessionGameState *)g_game_state)->status_flg & (STAT_STATUS_FLAG_SCENARIO_B | STAT_STATUS_FLAG_EXTRA_MAP)) {
            MapFloorRoomDesc *p = F5_PTR_GET(g_mapui_floor_desc_tbl[6].arr[0], MapFloorRoomDesc);
            p->room8_x = STAT_MAP_ROOM8_CLAIRE_B_X;
            p->room8_y = STAT_MAP_ROOM8_CLAIRE_B_Y;
            p->room8_w = STAT_MAP_ROOM8_CLAIRE_B_W;
            p->room8_h = STAT_MAP_ROOM8_CLAIRE_B_H;
            p->room8_u = STAT_MAP_ROOM8_CLAIRE_B_U;
            p->room8_v = STAT_MAP_ROOM8_CLAIRE_B_V;
            if ((((StatSessionGameState *)g_game_state)->system_flg & STAT_SYS_FLAG_ALT_FILES) == 0) {
                bitflag_set(&g_map_special_icon_flags, 4);
            }
            p->room0_hidden = 0;
            p->room1_hidden = 0;
            p->room2_hidden = 0;
            p->room9_hidden = 0;
            p = F5_PTR_GET(g_mapui_floor_desc_tbl[5].arr[0], MapFloorRoomDesc);
            p->room1_hidden = 0;
            p->room9_hidden = 0;
            p->room10_hidden = 0;
        } else {
            MapFloorRoomDesc *p = F5_PTR_GET(g_mapui_floor_desc_tbl[6].arr[0], MapFloorRoomDesc);
            p->room8_x = STAT_MAP_ROOM8_CLAIRE_A_X;
            p->room8_y = STAT_MAP_ROOM8_CLAIRE_A_Y;
            p->room8_w = STAT_MAP_ROOM8_CLAIRE_A_W;
            p->room8_h = STAT_MAP_ROOM8_CLAIRE_A_H;
            p->room8_u = STAT_MAP_ROOM8_CLAIRE_A_U;
            p->room8_v = STAT_MAP_ROOM8_CLAIRE_A_V;
            p->room0_hidden = 1;
            p->room1_hidden = 1;
            p->room2_hidden = 1;
            p->room9_hidden = 1;
            p = F5_PTR_GET(g_mapui_floor_desc_tbl[5].arr[0], MapFloorRoomDesc);
            p->room1_hidden = 1;
            p->room9_hidden = 1;
            p->room10_hidden = 1;
        }
    }
}

void statcore_main_entry(void) {


    StatMainWork *bf = (StatMainWork *)g_stat_work;
    StatMainGameState *g = (StatMainGameState *)g_game_state;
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
        F5_PTR_SET(g_mapui_floor6_rooms_ptr, void, &k_mapui_floor_rooms_leon);
    } else {
        F5_PTR_SET(g_mapui_floor6_rooms_ptr, void, &k_mapui_floor_rooms_claire);
    }
    if (bf->icon_reload_req != 0) {
        statmenu_load_all_item_icons((void *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ICON_WORK_BUF_OFS));
        i = STAT_MAX_INV_SLOTS;
        do {
            i--;
            if (g->slots[i].size_flag == 2) {
                statmenu_upload_inv_icon((i >> 1) + i, (void *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ICON_WORK_BUF_OFS + (g->slots[i].item_id + STAT_TWO_SLOT_ICON_OFFSET) * STAT_ICON_TILE_BYTES));
            } else {
                statmenu_upload_inv_icon((i >> 1) + i, (void *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ICON_WORK_BUF_OFS + g->slots[i].item_id * STAT_ICON_TILE_BYTES));
            }
        } while (i != 0);
        bf->icon_reload_req = 0;
    }
    if (bitflag_test(&g_item_picked_flags_a, STAT_PICKED_FLAG_SIDE_PACK) != 0) {
        ((StatMainGameState *)g_game_state)->max_inv_slots = STAT_MAX_INV_SLOTS;
    }
    if (((StatMainGameState *)g_game_state)->status_flg >= 0 && bitflag_test(&g_scenario_flags, STAT_SCENARIO_FLAG_LIGHTER) != 0) {
        ((StatMainGameState *)g_game_state)->special_item_id = STAT_ITEM_ID_LIGHTER;
    }
    for (i = 1; i < STAT_WEAPON_TABLE_COUNT_U; i++) {
        if (bitflag_test(&g_inf_ammo_weapon_flags, i) != 0) {
            ((StatItemAttrEntry *)g_stat_item_attr_tbl)[i].attr_flags |= STAT_ITEM_ATTR_INF_AMMO;
        } else {
            ((StatItemAttrEntry *)g_stat_item_attr_tbl)[i].attr_flags &= ~STAT_ITEM_ATTR_INF_AMMO;
        }
    }
    g_stat_saved_cam_cut = ((StatMainGameState *)g_game_state)->cam_cut_union.b.cam_cut_lo;
    F5_PTR_SET(g_stat_saved_room_light_ptr, void, F5_PTR_GET(F5_PTR_GET(((StatMainGameState *)g_game_state)->rdt_hdr, StatMainRdtHeader)->room_light_ptr, void));
    ((StatMainGameState *)g_game_state)->cam_cut_union.cam_cut_word = 0;
    F5_PTR_SET(F5_PTR_GET(((StatMainGameState *)g_game_state)->rdt_hdr, StatMainRdtHeader)->room_light_ptr, void, &k_stat_dummy_room_header);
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
    bf->routine_0 = 0;
    bf->routine_1 = 0;
    bf->routine_2 = 0;
    bf->routine_3 = 0;
    bf->routine_4 = 0;
    bf->routine_5 = 0;
    bf->routine_6 = 0;
    bf->routine_7 = 0;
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
        F5_FPTR_GET(k_stat_screen_mode_handlers[bf->screen_mode][bf->routine_0], StatModeHandlerFn)();
        task_sleep(1);
    }
}

void statcore_exit_cleanup(void) {

    StatExitWork *m;

    n64_sched_set_audio_pause(0);
    m = (StatExitWork *)g_stat_work;
    statmenu_vram_clear_stub(1);
    if (((StatExitGameState *)g_game_state)->cur_room_id == STAT_NO_EQUIP_ROOM_A || ((StatExitGameState *)g_game_state)->cur_room_id == STAT_NO_EQUIP_ROOM_B || ((StatExitGameState *)g_game_state)->cur_room_id == STAT_NO_EQUIP_ROOM_C) {
        u8 t0 = m->equip_slot_idx;
        u8 t1 = m->equip_item_id;
        ((StatExitWork *)g_stat_work)->equip_slot_idx = STAT_EQUIP_SLOT_NONE;
        ((StatExitWork *)g_stat_work)->equip_item_id = 0;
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
        ((StatExitGameState *)g_game_state)->equip_wpn_word.h &= STAT_EQUIP_WPN_FLAGS_MASK;
        if (m->equip_item_id != 0) {
            ((StatExitGameState *)g_game_state)->equip_wpn_word.h |= ((StatExitGameState *)g_game_state)->inv_slots[m->equip_slot_idx].item_id;
        } else {
            ((StatExitGameState *)g_game_state)->equip_wpn_word.h &= STAT_EQUIP_WPN_FLAGS_MASK;
        }
        wpn_unload_parts(&g_player_actor);
        wpn_load_model_and_anim(&g_player_actor);
        if (((StatExitGameState *)g_game_state)->status_flg & STAT_STATUS_FLAG_MIRROR_ROOM) {
#if defined(__mips__) || defined(_MIPS_SZPTR)
            ((void (*)(void *))mirror_pre_pass_noop)(&g_player_actor);
#else
            mirror_pre_pass_noop();
#endif
        }
        bgm_ctrl_load_weapon_se_bank(((StatExitGameState *)g_game_state)->equip_wpn_word.b.lo);
    }
    if (m->screen_mode == 2) {
        g_cam_cut_pending_flag = 1;
    } else {
        g_cam_cut_pending_flag = 2;
    }
    m->screen_mode = 0;
    if (((StatExitGameState *)g_game_state)->inv_slots[m->equip_slot_idx].quantity != 0) {
        ((StatExitGameState *)g_game_state)->weapon_ready_flg |= 1;
    }
    g_screen_overlay_mode = 2;
    main_queue_video_mode(g_stat_saved_video_mode);
    fade_set_bg_clear_mode(0, 0);
    {
        s32 cam = g_stat_saved_cam_cut;
        ((StatExitGameState *)g_game_state)->cur_cam_cut = cam;
        gfx_cam_set_projection(F5_PTR_GET(F5_PTR_GET(((StatExitGameState *)g_game_state)->rdt_hdr, StatExitRdtHeader)->cam_list, StatRdtCamEntry)[cam].fov_fixed >> 7);
    }
    F5_PTR_SET(F5_PTR_GET(((StatExitGameState *)g_game_state)->rdt_hdr, StatExitRdtHeader)->room_light_ptr, void, F5_PTR_GET(g_stat_saved_room_light_ptr, void));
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

    StatPartnerGameState *g = (StatPartnerGameState *)g_game_state;
    StatPartnerWork *m = (StatPartnerWork *)g_stat_work;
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
            g->saved_inv_slots[i].a = g->inv_slots[i].a;
            g->saved_inv_slots[i].b = g->inv_slots[i].b;
            g->saved_inv_slots[i].c = g->inv_slots[i].c;
            g->inv_slots[i].a = k_stat_partner_inventory_table[base + i].a;
            g->inv_slots[i].b = k_stat_partner_inventory_table[base + i].b;
            g->inv_slots[i].c = k_stat_partner_inventory_table[base + i].c;
            i++;
        }
    } else {
        if (bitflag_test(&g_common_flags, STAT_COMMON_FLAG_PARTNER_SWAP) != 0) {
            for (i = 0; i < STAT_MAX_INV_SLOTS; i++) {
                g->inv_slots[i].a = g->saved_inv_slots[i].a;
                g->inv_slots[i].b = g->saved_inv_slots[i].b;
                g->inv_slots[i].c = g->saved_inv_slots[i].c;
            }
            g->max_inv_slots = g->saved_max_slots;
            if ((m->equip_slot_idx = g->saved_equip_slot) != STAT_EQUIP_SLOT_NONE) {
                m->equip_item_id = g->inv_slots[g->saved_equip_slot].a;
            } else {
                m->equip_item_id = 0;
            }
            if (partner_id & 1) {
                g->inv_slots[10].a = STAT_ITEM_ID_LOCKPICK;
                g->inv_slots[10].b = 1;
                g->inv_slots[10].c = 0;
            } else {
                g->inv_slots[10].a = STAT_ITEM_ID_LIGHTER;
                g->inv_slots[10].b = 1;
                g->inv_slots[10].c = 0;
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
        if (((StatFileLogGameState *)g_game_state)->ex_file_count == INVALID_IDX_U8) {
            ((StatFileLogGameState *)g_game_state)->ex_file_count = 1;
        } else {
            ((StatFileLogGameState *)g_game_state)->ex_file_count++;
            if (((StatFileLogGameState *)g_game_state)->ex_file_count >= STAT_EX_FILE_MAX_COUNT) {
                task_exit();
                return 0;
            }
        }
        idx = (((StatFileLogGameState *)g_game_state)->ex_file_count - 1) / 2;
        mod = (((StatFileLogGameState *)g_game_state)->ex_file_count - 1) % 2;
        if (mod == 0) {
            ((StatFileLogGameState *)g_game_state)->ex_file_nibbles[idx] = (((StatFileLogGameState *)g_game_state)->ex_file_nibbles[idx] & BIT_MASK_4) | ((file_id - STAT_EX_FILE_BASE_ID) << 4);
            return ((StatFileLogGameState *)g_game_state)->ex_file_count - 1;
        } else {
            ((StatFileLogGameState *)g_game_state)->ex_file_nibbles[idx] = (((StatFileLogGameState *)g_game_state)->ex_file_nibbles[idx] & STAT_HI_NIBBLE_MASK) | (file_id - STAT_EX_FILE_BASE_ID);
            return ((StatFileLogGameState *)g_game_state)->ex_file_count - 1;
        }
    }

    for (; i < STAT_FILE_LOG_MAX_U; i++) {
        if (((StatFileLogGameState *)g_game_state)->file_log[i] == INVALID_IDX_U8) {
            ((StatFileLogGameState *)g_game_state)->file_log[i] = file_id;
            return i;
        }
    }
}

void statcore_mark_room_visited(void) {


    s32 room_bit_idx;

    room_bit_idx = 0;
    switch (((StatVisitedRoomGameState *)g_game_state)->stage_id) {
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
    room_bit_idx += ((StatVisitedRoomGameState *)g_game_state)->room_id;
    bitflag_set(&g_map_visited_room_flags, room_bit_idx);
    bitflag_set(&g_map_visited_area_flags, mapui_room_to_area_index(((StatVisitedRoomGameState *)g_game_state)->stage_id, ((StatVisitedRoomGameState *)g_game_state)->room_id));
}

void statcore_draw_item_name(s32 pos_x, s32 pos_y, s32 color_flags, u32 item_id) {


    s32 v = 0;

    if (item_id < STAT_ITEM_ATTR_COUNT_U) {
        v = ((StatItemNameAttr *)g_stat_item_attr_tbl)[item_id].examine_flag_idx & BIT_MASK_4;
    }
    color_flags |= STAT_FONT_FLAG_ENGLISH;
    if (v != 0 && bitflag_test(&g_item_examined_flags, v) != 0) {
        font_draw_item_name(pos_x, pos_y, color_flags, v + STAT_ITEM_EXAMINED_NAME_BASE);
    } else {
        font_draw_item_name(pos_x, pos_y, color_flags, item_id);
    }
}

void statcore_set_inv_slot(s32 slot_idx, s8 item_id, s8 quantity, s8 size_flag) {

    ((StatSetSlotGameState *)g_game_state)->arr[slot_idx].a = item_id;
    ((StatSetSlotGameState *)g_game_state)->arr[slot_idx].b = quantity;
    ((StatSetSlotGameState *)g_game_state)->arr[slot_idx].c = size_flag;
}

void statcore_set_inv_slot_qty(s32 slot_idx, s8 quantity) {

    if (((StatSetQtyGameState *)g_game_state)->arr[slot_idx].size_flag == 1) {
        ((StatSetQtyGameState *)g_game_state)->arr[slot_idx + 1].quantity = quantity;
    }
    if (((StatSetQtyGameState *)g_game_state)->arr[slot_idx].size_flag == 2) {
        ((StatSetQtyGameState *)g_game_state)->arr[slot_idx - 1].quantity = quantity;
    }
    ((StatSetQtyGameState *)g_game_state)->arr[slot_idx].quantity = quantity;
}

s32 statcore_get_health_grade(void) {

    u32 hp = ((StatHealthGameState *)g_game_state)->hp;
    u32 max_hp = ((StatHealthGameState *)g_game_state)->max_hp;
    if (((StatHealthGameState *)g_game_state)->poison_flag != 0) {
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

    StatCombineWork *m = (StatCombineWork *)g_stat_work;
    u32 c = m->cursor_slot;
    u32 d = m->combine_slot;
    u32 vc = ((StatCombineGameState *)g_game_state)->inv_slots[c].item_id;
    u32 vd = ((StatCombineGameState *)g_game_state)->inv_slots[d].item_id;
    u32 i = 0;
    StatCombineRecipePair *p;

    if (d != c && vd != 0) {
        u32 cnt = ((StatCombineAttrEntry *)g_stat_item_attr_tbl)[vc].cnt;
        if (cnt != 0) {
            p = F5_PTR_GET(((StatCombineAttrEntry *)g_stat_item_attr_tbl)[vc].pairs, StatCombineRecipePair);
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
        if (((StatEmptySlotGameState *)g_game_state)->arr[i].item_id == 0) {
            cnt++;
            if (count_all == 0) {
                return i;
            }
        }
        i++;
    } while (i < ((StatEmptySlotSaveHi *)g_game_state_save_hi)->max_inv_slots);
    return count_all ? (s32)cnt : -1;
}

u32 statcore_find_item_slot(s32 item_id) {

    u32 i = 0;

    do {
        if (((StatFindItemGameState *)g_game_state)->arr[i].item_id == item_id) {
            return i;
        }
        i++;
    } while (i < ((StatFindItemSaveHi *)g_game_state_save_hi)->max_inv_slots);
    return -1U;
}

void statcore_compact_inventory(void) {

    StatCompactGameState *g = (StatCompactGameState *)g_game_state;
    StatCompactWork *m = (StatCompactWork *)g_stat_work;
    s32 slot = statcore_find_or_count_empty(0);
    u32 i = slot + 1;

    if (slot == 9) {
        statmenu_clear_inv_icon_tile(STAT_ICON_TILE_LAST_SLOT);
        g->inv_slots[slot].id = 0;
        g->inv_slots[slot].qty = 0;
        g->inv_slots[slot].size_flag = 0;
        return;
    }
    if (slot >= 0 && i < STAT_MAX_INV_SLOTS) {
        do {
            statmenu_copy_inv_icon_tile((i >> 1) + i, ((i - 1) >> 1) + (i - 1));
            g->inv_slots[i - 1].id = g->inv_slots[i].id;
            g->inv_slots[i - 1].qty = g->inv_slots[i].qty;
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
        g->inv_slots[i - 1].id = 0;
        g->inv_slots[i - 1].qty = 0;
        g->inv_slots[i - 1].size_flag = 0;
    }
}

void statcore_shift_inv_two_slots(s32 shift_down) {

    StatShiftGameState *g = (StatShiftGameState *)g_game_state;
    StatShiftWork *m = (StatShiftWork *)g_stat_work;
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
