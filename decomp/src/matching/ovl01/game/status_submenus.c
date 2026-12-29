/* Merged Pure-C TU: ovl01/game/ovl01_mod_106 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef enum StatCombinePhase {
    STAT_COMBINE_SELECT_TARGET   = 0,
    STAT_COMBINE_ANIM_MERGE      = 1,
    STAT_COMBINE_COMPACT_SLOTS   = 2,
    STAT_COMBINE_MSG_FULL        = 3,
    STAT_COMBINE_RECIPE_CRAFT    = 4,
    STAT_COMBINE_RELOAD_SRC      = 5,
    STAT_COMBINE_RELOAD_DST      = 6,
    STAT_COMBINE_SWAP_AMMO_SRC   = 7,
    STAT_COMBINE_SWAP_AMMO_DST   = 8,
    STAT_COMBINE_LOAD_ROUNDS_SRC = 9,
    STAT_COMBINE_LOAD_ROUNDS_DST = 10,
    STAT_COMBINE_CONFIRM_DIALOG  = 11
} StatCombinePhase;

typedef enum StatCheckPhase {
    STAT_CHECK_LOAD_PHOTO      = 0,
    STAT_CHECK_FRAME_OPEN_A    = 1,
    STAT_CHECK_FRAME_OPEN_B    = 2,
    STAT_CHECK_PHOTO_SLIDE_IN  = 3,
    STAT_CHECK_FRAME_ADJUST_A  = 4,
    STAT_CHECK_FRAME_ADJUST_B  = 5,
    STAT_CHECK_OPEN_MSG        = 6,
    STAT_CHECK_WAIT_MSG        = 7,
    STAT_CHECK_FRAME_CLOSE_A   = 8,
    STAT_CHECK_FRAME_CLOSE_B   = 9,
    STAT_CHECK_PHOTO_SLIDE_OUT = 10,
    STAT_CHECK_FRAME_RESTORE_A = 11,
    STAT_CHECK_FRAME_RESTORE_B = 12,
    STAT_CHECK_DONE            = 13
} StatCheckPhase;

typedef enum StatFileBrowserState {
    STAT_FILE_INIT           = 0,
    STAT_FILE_ENTER_ANIM     = 1,
    STAT_FILE_EXIT_ANIM      = 2,
    STAT_FILE_SELECT_BINDER  = 3,
    STAT_FILE_SPIN_LEFT      = 4,
    STAT_FILE_SPIN_RIGHT     = 5,
    STAT_FILE_OPEN_BINDER    = 6,
    STAT_FILE_CLOSE_BINDER   = 7,
    STAT_FILE_ZOOM_IN_FILES  = 8,
    STAT_FILE_ZOOM_OUT_FILES = 9,
    STAT_FILE_SELECT_ENTRY   = 10,
    STAT_FILE_ENTER_READER   = 11,
    STAT_FILE_EXIT_READER    = 12,
    STAT_FILE_READ_PAGE      = 13,
    STAT_FILE_END_OF_FILE    = 14,
    STAT_FILE_NEXT_PAGE_OUT  = 15,
    STAT_FILE_NEXT_PAGE_IN   = 16,
    STAT_FILE_PREV_PAGE_OUT  = 17,
    STAT_FILE_PREV_PAGE_IN   = 18
} StatFileBrowserState;

typedef enum MapUiStatusSubstate {
    MAPUI_STATUS_INIT         = 0,
    MAPUI_STATUS_OPEN_ANIM    = 1,
    MAPUI_STATUS_CLOSE_ANIM   = 2,
    MAPUI_STATUS_BROWSE       = 3,
    MAPUI_STATUS_RELOAD_FLOOR = 4
} MapUiStatusSubstate;

typedef enum MapUiStageId {
    MAPUI_STAGE_1 = 0,
    MAPUI_STAGE_2 = 1,
    MAPUI_STAGE_3 = 2,
    MAPUI_STAGE_4 = 3,
    MAPUI_STAGE_5 = 4,
    MAPUI_STAGE_6 = 5,
    MAPUI_STAGE_7 = 6
} MapUiStageId;

typedef enum MapUiAreaId {
    MAPUI_AREA_STREET_A       = 0,
    MAPUI_AREA_STREET_B       = 1,
    MAPUI_AREA_RPD_1F         = 2,
    MAPUI_AREA_RPD_2F         = 3,
    MAPUI_AREA_RPD_3F         = 4,
    MAPUI_AREA_RPD_B1         = 5,
    MAPUI_AREA_SEWER_UPPER    = 6,
    MAPUI_AREA_SEWER_MID      = 7,
    MAPUI_AREA_SEWER_LOWER    = 8,
    MAPUI_AREA_FACTORY_1F     = 9,
    MAPUI_AREA_FACTORY_B1     = 10,
    MAPUI_AREA_FACTORY_B2     = 11,
    MAPUI_AREA_FACTORY_LIFT   = 12,
    MAPUI_AREA_LAB_B4         = 13,
    MAPUI_AREA_LAB_B4_SHAFT   = 14,
    MAPUI_AREA_LAB_B4_POWER   = 15,
    MAPUI_AREA_LAB_B5         = 16,
    MAPUI_AREA_LAB_B6         = 17,
    MAPUI_AREA_TRAIN_PLATFORM = 18,
    MAPUI_AREA_TRAIN_CAR      = 19
} MapUiAreaId;

typedef enum MapUiQuickSubstate {
    MAPUI_QUICK_BROWSE       = 0,
    MAPUI_QUICK_RELOAD_FLOOR = 1
} MapUiQuickSubstate;

typedef enum MapUiObjectiveId {
    MAPUI_OBJ_RPD_B1_A = 0,
    MAPUI_OBJ_RPD_2F_A = 1,
    MAPUI_OBJ_RPD_B1_B = 2,
    MAPUI_OBJ_LAB_B5   = 3,
    MAPUI_OBJ_RPD_2F_B = 4
} MapUiObjectiveId;

typedef struct {
    u8 id;
    u8 num;
    u8 size;
    u8 pad;
} ItemSlot;
typedef struct {
    u8 pad0[0x1825C];
    u16 pad_repeat;
    u8 pad1825E[0xA];
    s32 pad_trigger;
    u8 pad1826C[0x17D0];
    s32 game_flags;
    u8 pad19A40[0x7A48];
    u8 inv_capacity;
    u8 pad21489[0x38F];
    ItemSlot items[12];
} StatCombineGameState;
typedef struct {
    u8 pad0[0xD00C];
    u8 msg_flags;
} StatCombineMsgWork;
typedef struct {
    u8 pad0[2];
    s8 substate;
    s8 step;
    u8 combine_phase;
    u8 anim_timer;
    u8 swap_target_flag;
    u8 reserved_07;
    u8 equipped_slot;
    u8 reserved_09;
    u8 equipped_item_id;
    u8 reserved_0B;
    u8 src_slot;
    u8 dst_slot;
    u8 pad0E[8];
    s8 idle_flag;
    u8 pad17[5];
    u8 src_step_x;
    u8 src_step_y;
    u8 src_ofs_x;
    u8 src_ofs_y;
    u8 dst_step_x;
    u8 dst_step_y;
    u8 dst_ofs_x;
    u8 dst_ofs_y;
    u8 pad24[2];
    u8 result_item_id;
    u8 result_icon_idx;
} StatCombineMenuWork;
typedef struct {
    u8 max;
    u8 pad[7];
} StatCombineItemAttr;
typedef struct {
    u8 id;
    u8 pad[3];
} StatCheckInvSlot;
typedef struct {
    u8 pad0[0x21818];
    StatCheckInvSlot items[32];
} StatCheckGameState;
typedef struct {
    u8 pad0[0xD00C];
    u8 msg_flags;
} StatCheckMsgWork;
typedef struct {
    u8 mode;
    u8 submode;
    u8 substate;
    u8 step;
    u8 check_phase;
    u8 anim_timer;
    u8 pad06[0x6];
    u8 cur_slot;
    u8 pad0D[0x9];
    s8 idle_flag;
    u8 pad17[0x21];
    u16 frame_x;
    u16 frame_y;
    u8 pad3C[0x4];
    u16 frame_w;
    u8 pad42[0x6];
    u16 frame_h;
    u8 pad4A[0x4];
    u16 photo_x;
} StatCheckMenuWork;
typedef struct {
    u8 max;
    u8 examine_flag_bit;
    u8 pad[6];
} StatCheckItemAttr;
typedef struct {
    s32 m[8];
} Matrix32;
typedef struct {
    u8 pad00[4];
    Matrix32 mat;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad2A[0x2A];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5A[2];
    s32 tint_rgb;
    Matrix32 *parent_mtx;
    u8 pad64[4];
    u8 tex_work[0x40];
    u32 tex_id;
    u32 tex_clut;
    u8 padB0[4];
    u8 *model_data;
    u8 padB8[0x14];
    s32 anim_frame;
    u8 padD0[0x40];
} ModelSlot;
typedef struct {
    ModelSlot header;
    ModelSlot ps[9];
} FileModelGroup;
typedef struct {
    u8 pad00[8];
    struct {
        u8 pad00[4];
        struct {
            u8 pad00[8];
            u8 *rgba;
        } *mat_hdr;
    } *mesh_hdr;
} TagObj;
typedef struct {
    u8 pad00[0x1825C];
    u16 pad_repeat;
    u8 pad1825E[0xA];
    u32 pad_trigger;
    u8 pad1826C[0x17D0];
    s32 game_flags;
    u8 pad19A40[0x7F04];
    u8 file_slots[0x1F];
    u8 ex_file_nibbles[8];
    u8 ex_file_count;
} StatFileGameState;
typedef struct {
    u8 mode;
    s8 submode;
    u8 substate;
    u8 step;
    s8 phase;
    u8 pad05[0xC];
    s8 binder_idx;
    s8 file_idx;
    u8 page_idx;
    u8 pad14[2];
    s8 idle_flag;
    u8 pad17[0x11];
    u8 blink_val;
    u8 blink_dir;
    u8 pad2A[4];
    u16 open_angle;
    u16 carousel_angle;
    s16 carousel_ang_vel;
    u16 panel_a_y;
    u8 pad36[4];
    u16 panel_b_y;
    u16 panel_a_x;
    u8 pad3E[2];
    u16 frame_w;
    u8 pad42[4];
    u16 panel_b_x;
    u8 pad48[6];
    u16 photo_x;
    u8 pad50[0xC];
    s16 page_slide_x;
} FileMenuWork;
typedef struct {
    u16 page_count;
    u16 text_ofs;
} PageEntry;
typedef struct {
    u8 pad0[0x11];
    s8 binder_idx;
    u8 file_idx;
} StatFileExitWork;
typedef struct {
    u8 pad0[0x11];
    s8 binder_idx;
    s8 file_idx;
} StatFileCursorWork;
typedef struct {
    u8 pad0[0x21944];
    u8 file_slots[32];
    u8 pad21964[7];
    u8 ex_file_count;
} StatFileCursorGameState;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} MapUiTexRect;
typedef struct {
    u8 pad0[0x1825C];
    u16 pad_repeat;
    u8 pad1825E[0xA];
    s32 pad_trigger;
    u8 pad1826C[0x17D0];
    s32 game_flags;
    u8 pad19A40[0x7BB8];
    s16 stage_no;
    s16 room_no;
} MapUiStatusGameState;
typedef struct {
    u8 mode;
    s8 submode;
    u8 substate;
    u8 step;
    u8 pad04[0x12];
    s8 idle_flag;
    u8 pad17[0x3];
    u8 area_idx;
    u8 pad1B[0xD];
    u8 blink_val;
    u8 blink_dir;
    u8 pad2A[0xA];
    u16 panel_a_y;
    u8 pad36[0x4];
    u16 panel_b_y;
    u16 panel_a_x;
    u8 pad3E[0x8];
    u16 panel_b_x;
    u8 pad48[0x10];
    s16 scroll_x;
    s16 scroll_y;
} MapUiStatusWork;
typedef struct {
    u8 pad[6];
    u16 bg_tex_idx;
} MapUiFloorBgDesc;
typedef struct {
    u8 flag_bit;
    u8 area_idx;
    u8 type_flags;
    u8 icon_bank;
    u16 pos_x;
    u16 pos_y;
} MapUiItemMarkerDef;
typedef struct {
    u8 pad0[3];
    u8 flags;
    u8 pad4[6];
    s16 clut;
    void *tex_info;
    s32 extra;
} MapUiMarkerSprt;
typedef struct {
    u8 pad[0x28];
} MapUiMarkerSprtPair;
typedef struct {
    u8 pad0[0x1A];
    u8 area_idx;
    u8 pad1B[0xE];
    u8 blink_dir;
} MapUiMarkerStatWork;
typedef struct {
    u8 pad0[0x110];
    u8 item_picked_flags[4];
} MapUiOwnedFlags;
typedef struct {
    u8 pad0[0x208];
    s32 dl_cursor;
    u8 pad20C[0x1850];
    s32 event_flags;
} MapUiMarkerGameStateHi;
typedef struct {
    u8 pad00[0xA];
    s16 clut;
    void *tex_info;
    u8 pad10[4];
} MapUiFloorSprt;
typedef struct {
    u8 u, v, w, h;
} UVWH;
typedef struct {
    u8 u, v, w, h;
    u8 pad[0xC];
} MapUiRoomUvEntry;
typedef struct {
    MapUiRoomUvEntry *ptr;
    u8 cnt;
    u8 pad[3];
} MapUiFloorUvDesc;
typedef struct {
    u8 pad_0[0x18208];
    s32 dl_cursor;      /* 0x18208 */
    u8 pad_1820C[0x19A5C - 0x1820C];
    s32 event_flags;    /* 0x19A5C */
    u8 pad_19A60[0x19AA8 - 0x19A60];
    s32 pl_pos_x;       /* 0x19AA8 */
    u8 pad_19AAC[4];
    s32 pl_pos_z;       /* 0x19AB0 */
    u8 pad_19AB4[0x19AE6 - 0x19AB4];
    s16 pl_rot_y;       /* 0x19AE6 */
    u8 pad_19AE8[0x215F8 - 0x19AE8];
    s16 stage_no;       /* 0x215F8 */
    s16 room_no;        /* 0x215FA */
} MapUiDrawGameState;
typedef struct {
    u8 pad_0[0x208];
    s32 dl_cursor;      /* 0x208 */
    u8 pad_20C[0x1A5C - 0x20C];
    s32 event_flags;    /* 0x1A5C */
    u8 pad_1A60[0x1A88 - 0x1A60];
    u8 player_char_id;  /* 0x1A88 */
} MapUiDrawGameStateHi;
typedef struct {
    u8 pad_0[0x1A];
    u8 area_idx;
    u8 pad_1B[0xD];
    u8 blink_val;
    u8 blink_dir;
    u8 pad_2A[0x2A];
    u16 pl_marker_x;
    u16 pl_marker_y;
    u16 scroll_x;
    u16 scroll_y;
} MapUiDrawStatWork;
typedef struct {
    u8 uv_x;
    u8 pad_1[3];
    u16 pos_x;
    u16 pos_y;
    u16 pl_ofs_x;
    u16 pl_ofs_y;
    u8 visited_bit;
    u8 special_bit;
    u8 leon_mask;
    u8 claire_mask;
} MapUiRoomEntry;
typedef struct {
    MapUiRoomEntry *ptr;
    u8 count;
    u8 map_flag_bit;
    u8 pad[2];
} MapUiFloorDesc;
typedef struct {
    u8 pad_0[0xA];
    u16 clut;
    u8 pad_C[0x28 - 0xC];
} MapUiDrawSprt;
typedef struct {
    u8 pad_0[0x19A5C];
    s32 event_flags;
    u8 pad_19A60[0x1C2];
    u8 pl_floor_idx;
    u8 pad_19C23[0x79DB];
    s16 prev_stage_room;
} MapUiAreaGameState;
typedef struct {
    s16 x, y, w, h;
} RECT;
typedef struct {
    u8 pad0[6];
    u16 bg_tex_idx;
} MapUiQuickFloorDesc;
typedef struct {
    u8 pad0;
    u8 submode;
    u8 substate;
    u8 pad3[0x17];
    u8 area_idx;
    u8 pad1B[0xD];
    u8 blink_val;
    u8 blink_dir;
} MapUiQuickInputWork;
typedef struct {
    u8 pad0[0x1825C];
    u16 pad_repeat;
    u8 pad1825E[0xA];
    u32 pad_trigger;
    u8 pad1826C[0x17D0];
    s32 game_flags;
} MapUiQuickInputGameState;
typedef struct {
    u8 pad0[0x215F8];
    s16 stage_no;
    s16 room_no;
} MapUiQuickOpenGameState;
typedef struct {
    u8 mode;
    s8 submode;
    u8 pad2[0x18];
    u8 area_idx;
    u8 pad1B[0x3D];
    s16 scroll_x;
    s16 scroll_y;
} MapUiQuickOpenWork;
typedef struct {
    u8 pad0[6];
    u16 bg_tex_idx;
} MapUiQuickOpenFloorDesc;
typedef struct {
    u8 mode;
    u8 submode;
    u8 substate;
} MapUiQuickUpdateWork;
typedef struct {
    u8 uv_x;
    u8 pad_1[3];
    u16 pos_x;
    u16 pos_y;
    u8 pad_8[4];
    u8 visited_bit;
    u8 special_bit;
    u8 leon_mask;
    u8 claire_mask;
} MapUiHighlightRoomEntry;
typedef struct {
    MapUiHighlightRoomEntry *entries;
    u8 count;
    u8 flag;
    u8 pad[2];
} MapUiHighlightFloorDesc;
typedef struct {
    u8 pad_0[0xA];
    s16 clut;
    u8 pad_C[0x1C];
} MapUiHighlightSprt;
typedef struct {
    u8 pad_0[0x1A];
    u8 area_idx;
    u8 pad_1B[0xD];
    u8 blink_val;
    u8 blink_dir;
    u8 pad_2A[0x2E];
    u16 scroll_x;
    u16 scroll_y;
    u8 pad_5C[0x358A - 0x5C];
    u8 objective_idx;
} MapUiHighlightWork;
typedef struct {
    u8 pad_0[0x204];
    s32 dl_cursor;
    u8 pad_208[0x1A5C - 0x208];
    s32 event_flags;
    u8 pad_1A60[0x1A88 - 0x1A60];
    u8 player_char_id;
} MapUiHighlightGameStateHi;
typedef struct {
    u8 pad_0[0x19A5C];
    s32 event_flags;
    u8 pad_19A60[0x215FA - 0x19A60];
    s16 room_no;
} MapUiHighlightGameState;
typedef struct {
    s16 x, y, w, h;
} MapUiObjTexRect;
typedef struct {
    u8 mode;
    s8 submode;
    u8 pad0[0x1A - 2];
    u8 area_idx;
    u8 pad1[0x28 - 0x1B];
    s8 blink_val;
    s8 blink_dir;
    u8 pad2[0x58 - 0x2A];
    s16 scroll_x;
    s16 scroll_y;
    u8 pad3[0x358A - 0x5C];
    u8 objective_idx;
} MapUiObjectiveWork;
typedef struct {
    u8 pad[6];
    u16 bg_tex_idx;
} MapUiObjectiveFloorDesc;
typedef struct {
    u8 pad[0x18268];
    s32 pad_trigger;
} MapUiObjInputGameState;

extern s32 k_tag_mix_itp;
extern u16 g_vram_tex_page_id;
extern s32 g_item_examined_flags;
extern u16 k_stat_item_examine_tex_ids[];
extern s32 g_stat_examine_photo_tex;
extern Matrix32 k_gte_identity_mtx;
extern ModelSlot g_stat_file_binder_slots[];
extern ModelSlot g_stat_file_item_slots[];
extern TagObj *g_stat_file_tag_selected_mdl;
extern TagObj *g_stat_file_tag_unselected_mdl;
extern u32 k_stat_file_binder_tex_ids[4];
extern u8 k_stat_file_page_slide_steps[];
extern s32 g_stat_file_saved_cam_eye;
extern s32 g_stat_file_saved_cam_target;
extern u8 g_stat_file_is_ex_mode;
extern PageEntry g_stat_file_meta_tbl[];
extern PageEntry k_stat_ex_file_meta_tbl[];
extern u8 *g_stat_file_heap_cursor;
extern s32 g_n64_sched_audio_paused;
extern s32 g_mapui_floor_bg_tex;
extern u16 k_mapui_floor_bg_tex_ids[];
extern u8 k_mapui_floor_up_lut[];
extern u8 k_mapui_floor_down_lut[];
extern s32 g_mapui_saved_audio_pause;
extern MapUiItemMarkerDef k_mapui_item_marker_defs[14];
extern s32 g_mapui_marker_icons_tex;
extern u8 g_stat_work_map_floor_idx;
extern s32 g_stat_ui_cursor_tex;
extern UVWH k_mapui_floor_sprite_uvs[2];
extern s32 g_common_flags;
extern u8 g_stat_saved_cam_cut;
extern void (*k_mapui_quick_map_handlers[])(void);
extern u8 k_mapui_highlight_room_lut[];
extern u8 g_stat_work_substate;
extern void (*k_mapui_objective_map_handlers[])(void);

extern void msg_open_dialogue(s32, s32, s32, s32);
extern void statcore_draw_item_name(s32, s32, s32, s32);
extern void statcore_set_inv_slot(s32, s32, s32, s32);
extern void statcore_set_inv_slot_qty(s32, s32);
extern u8 statcore_find_combine_recipe(void);
extern s32 statcore_find_or_count_empty(s32);
extern void statmenu_upload_inv_icon(s32, s32);
extern void statmenu_copy_inv_icon_tile(s32, s32);
extern void statmenu_clear_inv_icon_tile(s32);
extern void statmenu_calc_combine_cursor_step(s32);
extern void statdraw_render_combine_cursor(s32);
extern void bitflag_set(void *, u32);
extern void statdraw_init_preview_frame(s32);
extern void statdraw_render_preview_frame(s32);
extern void statdraw_init_examine_photo(s32);
extern void statdraw_render_examine_photo(s32);
void fade_set_bg_clear_mode(s32, s32);
void n64_sched_set_audio_pause(s32);
void mdlutil_fixup_model_ptrs(void *);
void camutil_set_lookat_matrix(s32 *, s32 *);
void camutil_get_eye_and_target(s32 *, s32 *);
void t64rq_unregister_tex_range(u8 *, u8 *, s32);
u8 *t64rq_load_texture_set(u8 *, u32 *, u32 *, u32, u8 *);
void statdraw_load_file_page_text(void);
void statdraw_render_file_page(void);
void statdraw_init_file_arrows(u8 *);
void statdraw_render_file_arrows(void);
void statdraw_init_file_page_bg(u8 *);
void statdraw_render_file_carousel_3d(void);
extern void task_exit(void *);
extern void prim_reset_rdp_cache(void);
extern void fade_start_channel(s32, s32, s32, s32);
extern s32 fade_is_channel_done(s32);
extern void task_sleep(s32);
void statsub_step_file_cursor(s32 arg0);
void mapui_init_floor_sprites(void);
void mapui_draw_current_floor(void);
s32 mapui_room_to_area_index(u32 arg0, u32 arg1);
s32 mapui_room_to_floor_slot(u32 arg0, u32 arg1);

void statsub_handle_combine_item(void) {
    extern void rom_archive_load_entry(s32, s32, s32, void *);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern s32 g_arena_asset_work_buf;
    extern StatCombineGameState g_game_state;
    extern StatCombineMsgWork g_msg_work;
    extern StatCombineMenuWork g_stat_work;
    extern StatCombineItemAttr g_stat_item_attr_tbl[];

    StatCombineMenuWork *m = &g_stat_work;
    StatCombineGameState *sys = &g_game_state;
    u32 id_c = sys->items[m->src_slot].id;
    u32 id_d = sys->items[m->dst_slot].id;
    u32 sum = sys->items[m->src_slot].num + sys->items[m->dst_slot].num;
    s32 prev;
    u8 tmp;

    m->idle_flag = 0;
    switch (m->combine_phase) {
    case STAT_COMBINE_SELECT_TARGET:
        prev = m->dst_slot;
        if (g_game_state.game_flags < 0) {
            if ((sys->pad_repeat & 0x2000) && (m->dst_slot < sys->inv_capacity - 1)) {
                if (sys->items[m->dst_slot].size == 1) {
                    m->dst_slot++;
                }
                m->dst_slot++;
            }
            if (sys->pad_repeat & 0x8000) {
                if ((m->dst_slot != 0) && (m->dst_slot != 10)) {
                    if (sys->items[m->dst_slot].size == 2) {
                        if (m->dst_slot == 1) {
                            m->dst_slot++;
                        } else {
                            m->dst_slot--;
                        }
                    }
                    m->dst_slot--;
                }
            }
            if (sys->pad_repeat & 0x4000) {
                if (m->dst_slot < sys->inv_capacity - 2) {
                    m->dst_slot += 2;
                } else if (m->dst_slot == 10) {
                    m->dst_slot = 1;
                }
            }
            if (sys->pad_repeat & 0x1000) {
                if (m->dst_slot != 10) {
                    if (m->dst_slot >= 2) {
                        m->dst_slot -= 2;
                    } else {
                        m->dst_slot = 10;
                    }
                }
            }
            if (prev != m->dst_slot) {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (sys->pad_trigger & 0x1000) {
            m->combine_phase = statcore_find_combine_recipe();
            if (m->combine_phase != 0) {
                sndmgr_queue_sfx_3d(0x04060000, 0);
            } else {
                sndmgr_queue_sfx_3d(0x04070000, 0);
            }
        } else if (sys->pad_trigger & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            m->substate = 1;
            m->step = 0;
            m->combine_phase = 0;
        }
        statdraw_render_combine_cursor(sys->items[m->dst_slot].size);
        statcore_draw_item_name(0x10, 0xAF, 2, sys->items[m->dst_slot].id);
        break;
    case STAT_COMBINE_ANIM_MERGE:
        if (m->anim_timer++ < 10) {
            m->src_ofs_x += m->src_step_x;
            m->src_ofs_y += m->src_step_y;
            m->dst_ofs_x += m->dst_step_x;
            m->dst_ofs_y += m->dst_step_y;
            statdraw_render_combine_cursor(sys->items[m->dst_slot].size);
            break;
        }
        if (m->swap_target_flag != 0) {
            m->src_slot = m->dst_slot;
        }
        m->dst_ofs_y = 0;
        m->dst_ofs_x = 0;
        m->src_ofs_y = 0;
        m->src_ofs_x = 0;
        m->dst_step_y = 0;
        m->dst_step_x = 0;
        m->src_step_y = 0;
        m->src_step_x = 0;
        m->anim_timer = 0;
        m->swap_target_flag = 0;
        m->combine_phase++;
        break;
    case STAT_COMBINE_COMPACT_SLOTS:
        m->anim_timer++;
        if (m->anim_timer >= 4) {
            s32 idx = statcore_find_or_count_empty(0);
            if ((u32)idx < 9) {
                if (idx < sys->inv_capacity - statcore_find_or_count_empty(1)) {
                    s32 next = idx + 1;
                    s32 t = (next / 2) + 1;
                    s32 slot = t + idx;
                    statmenu_copy_inv_icon_tile(slot, (idx / 2) + idx);
                    sys->items[idx].id = sys->items[next].id;
                    sys->items[idx].num = sys->items[next].num;
                    sys->items[idx].size = sys->items[next].size;
                    m->anim_timer = 0;
                    if (m->equipped_slot == next) {
                        m->equipped_slot = idx;
                    }
                    statmenu_clear_inv_icon_tile(slot);
                    statcore_set_inv_slot(next, 0, 0, 0);
                    goto check_swap_done;
                }
            }
            goto done_case2;
        }
    check_swap_done:
        if (m->swap_target_flag != 0) {
        done_case2:
            m->substate = 4;
            m->swap_target_flag = 0;
            m->anim_timer = 0;
            m->combine_phase = 0;
            m->step = 0;
        }
        break;
    case STAT_COMBINE_MSG_FULL:
        m->anim_timer++;
        if (m->anim_timer == 1) {
            msg_open_dialogue(0xAF0010, 0xE400, 2, 0);
            break;
        }
        if (!(g_msg_work.msg_flags & 0x80)) {
            m->anim_timer = 0;
            m->combine_phase = 0;
            m->step = 0;
            m->substate = 0;
        }
        break;
    case STAT_COMBINE_RECIPE_CRAFT:
        rom_archive_load_entry(0x14D6, g_arena_asset_work_buf + 0x44800, 0, &k_tag_mix_itp);
        statmenu_upload_inv_icon((m->src_slot / 2) + m->src_slot, g_arena_asset_work_buf + 0x44800 + (m->result_icon_idx * 0x4B0));
        sys->items[m->src_slot].id = m->result_item_id;
        sys->items[m->src_slot].num = g_stat_item_attr_tbl[m->result_item_id].max;
        if (m->src_slot == m->equipped_slot) {
            m->equipped_item_id = m->result_item_id;
        }
        if (m->dst_slot == m->equipped_slot) {
            m->equipped_slot = m->src_slot;
            m->equipped_item_id = m->result_item_id;
        }
        statcore_set_inv_slot(m->dst_slot, 0, 0, 0);
        statmenu_clear_inv_icon_tile((m->dst_slot / 2) + m->dst_slot);
        m->combine_phase = 1;
        m->swap_target_flag = 0;
        m->anim_timer = 0;
        statmenu_calc_combine_cursor_step(0);
        break;
    case STAT_COMBINE_RELOAD_SRC:
        if (sys->items[m->src_slot].num == g_stat_item_attr_tbl[id_c].max && sys->items[m->src_slot].id < 0x14) {
            m->combine_phase = 3;
            m->anim_timer = 0;
            break;
        }
        if (sys->items[m->src_slot].id == 0xF && sys->items[m->src_slot].num == 0xFF) {
            m->combine_phase = 3;
            m->anim_timer = 0;
            break;
        }
        if (g_stat_item_attr_tbl[id_c].max >= sum) {
            statcore_set_inv_slot_qty(m->src_slot, sum);
            statcore_set_inv_slot(m->dst_slot, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->dst_slot / 2) + m->dst_slot);
        } else {
            statcore_set_inv_slot_qty(m->src_slot, g_stat_item_attr_tbl[id_c].max);
            sys->items[m->dst_slot].num = sum - g_stat_item_attr_tbl[id_c].max;
        }
        m->combine_phase = 1;
        m->swap_target_flag = 0;
        m->anim_timer = 0;
        statmenu_calc_combine_cursor_step(0);
        break;
    case STAT_COMBINE_RELOAD_DST:
        if (sys->items[m->dst_slot].num == g_stat_item_attr_tbl[id_d].max && sys->items[m->dst_slot].id < 0x14) {
            m->combine_phase = 3;
            m->anim_timer = 0;
            break;
        }
        if (sys->items[m->dst_slot].id == 0xF && sys->items[m->dst_slot].num == 0xFF) {
            m->combine_phase = 3;
            m->anim_timer = 0;
            break;
        }
        if (g_stat_item_attr_tbl[id_d].max >= sum) {
            statcore_set_inv_slot_qty(m->dst_slot, sum);
            statcore_set_inv_slot(m->src_slot, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->src_slot / 2) + m->src_slot);
        } else {
            statcore_set_inv_slot_qty(m->dst_slot, g_stat_item_attr_tbl[id_d].max);
            sys->items[m->src_slot].num = sum - g_stat_item_attr_tbl[id_d].max;
        }
        m->combine_phase = 1;
        m->anim_timer = 0;
        m->swap_target_flag = 1;
        statmenu_calc_combine_cursor_step(1);
        break;
    case STAT_COMBINE_SWAP_AMMO_SRC:
        rom_archive_load_entry(0x14D6, g_arena_asset_work_buf + 0x44800, 0, &k_tag_mix_itp);
        tmp = sys->items[m->src_slot].id;
        sys->items[m->src_slot].id = sys->items[m->dst_slot].id - 0xF;
        if (m->equipped_slot == m->src_slot) {
            m->equipped_item_id = sys->items[m->src_slot].id;
        }
        sys->items[m->dst_slot].id = tmp + 0xF;
        tmp = sys->items[m->src_slot].num;
        sys->items[m->src_slot].num = sys->items[m->dst_slot].num;
        sys->items[m->dst_slot].num = tmp;
        if (sys->items[m->dst_slot].num != 0) {
            statmenu_upload_inv_icon((m->dst_slot / 2) + m->dst_slot, g_arena_asset_work_buf + 0x44800 + (m->result_icon_idx * 0x4B0));
        } else {
            statcore_set_inv_slot(m->dst_slot, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->dst_slot / 2) + m->dst_slot);
        }
        m->combine_phase = 1;
        m->swap_target_flag = 0;
        m->anim_timer = 0;
        statmenu_calc_combine_cursor_step(0);
        break;
    case STAT_COMBINE_SWAP_AMMO_DST:
        rom_archive_load_entry(0x14D6, g_arena_asset_work_buf + 0x44800, 0, &k_tag_mix_itp);
        statmenu_upload_inv_icon((m->src_slot / 2) + m->src_slot, g_arena_asset_work_buf + 0x44800 + (m->result_icon_idx * 0x4B0));
        tmp = sys->items[m->dst_slot].id;
        sys->items[m->dst_slot].id = sys->items[m->src_slot].id - 0xF;
        if (m->equipped_slot == m->dst_slot) {
            m->equipped_item_id = sys->items[m->dst_slot].id;
        }
        sys->items[m->src_slot].id = tmp + 0xF;
        tmp = sys->items[m->src_slot].num;
        sys->items[m->src_slot].num = sys->items[m->dst_slot].num;
        sys->items[m->dst_slot].num = tmp;
        if (sys->items[m->src_slot].num != 0) {
            statmenu_upload_inv_icon((m->src_slot / 2) + m->src_slot, g_arena_asset_work_buf + 0x44800 + (m->result_icon_idx * 0x4B0));
        } else {
            statcore_set_inv_slot(m->src_slot, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->src_slot / 2) + m->src_slot);
        }
        m->combine_phase = 1;
        m->swap_target_flag = 0;
        m->anim_timer = 0;
        statmenu_calc_combine_cursor_step(1);
        break;
    case STAT_COMBINE_LOAD_ROUNDS_SRC:
        rom_archive_load_entry(0x14D6, g_arena_asset_work_buf + 0x44800, 0, &k_tag_mix_itp);
        if (sys->items[m->dst_slot].id == 0x24) {
            tmp = 0x19;
        }
        if (sys->items[m->dst_slot].id == 0x25) {
            tmp = 0x1A;
        }
        if (sys->items[m->src_slot].num < 7) {
            sys->items[m->src_slot].id = tmp;
            statmenu_upload_inv_icon((m->src_slot / 2) + m->src_slot, g_arena_asset_work_buf + 0x44800 + (m->result_icon_idx * 0x4B0));
            statcore_set_inv_slot(m->dst_slot, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->dst_slot / 2) + m->dst_slot);
        } else {
            sys->items[m->src_slot].num -= 6;
            sys->items[m->dst_slot].id = tmp;
            sys->items[m->dst_slot].num = 6;
            statmenu_upload_inv_icon((m->dst_slot / 2) + m->dst_slot, g_arena_asset_work_buf + 0x44800 + (m->result_icon_idx * 0x4B0));
        }
        statmenu_calc_combine_cursor_step(0);
        m->combine_phase = 1;
        m->swap_target_flag = 0;
        m->anim_timer = 0;
        break;
    case STAT_COMBINE_LOAD_ROUNDS_DST:
        rom_archive_load_entry(0x14D6, g_arena_asset_work_buf + 0x44800, 0, &k_tag_mix_itp);
        if (sys->items[m->src_slot].id == 0x24) {
            tmp = 0x19;
        }
        if (sys->items[m->src_slot].id == 0x25) {
            tmp = 0x1A;
        }
        if (sys->items[m->dst_slot].num < 7) {
            sys->items[m->dst_slot].id = tmp;
            statmenu_upload_inv_icon((m->dst_slot / 2) + m->dst_slot, g_arena_asset_work_buf + 0x44800 + (m->result_icon_idx * 0x4B0));
            statcore_set_inv_slot(m->src_slot, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->src_slot / 2) + m->src_slot);
        } else {
            sys->items[m->dst_slot].num -= 6;
            sys->items[m->src_slot].id = tmp;
            sys->items[m->src_slot].num = 6;
            statmenu_upload_inv_icon((m->src_slot / 2) + m->src_slot, g_arena_asset_work_buf + 0x44800 + (m->result_icon_idx * 0x4B0));
        }
        statmenu_calc_combine_cursor_step(0);
        m->combine_phase = 1;
        m->swap_target_flag = 0;
        m->anim_timer = 0;
        break;
    case STAT_COMBINE_CONFIRM_DIALOG:
        if (m->anim_timer == 0) {
            msg_open_dialogue(0xAF0010, 0xE400, 0xB, 0);
            m->anim_timer++;
        } else if (!(g_msg_work.msg_flags & 0x80)) {
            if (!(g_msg_work.msg_flags & 1)) {
                m->combine_phase = 4;
            } else {
                m->swap_target_flag = 0;
                m->anim_timer = 0;
                m->combine_phase = 0;
            }
        }
        statdraw_render_combine_cursor(sys->items[m->dst_slot].size);
        break;
    }
}

void statsub_handle_check_item(void) {
    extern void prim_load_rom_tex(s32, void *, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void camutil_vram_sync_noop(s32);
    extern s32 g_arena_asset_work_buf;
    extern StatCheckGameState g_game_state;
    extern StatCheckMsgWork g_msg_work;
    extern StatCheckMenuWork g_stat_work;
    extern StatCheckItemAttr g_stat_item_attr_tbl[];

    StatCheckMenuWork *m = &g_stat_work;
    s32 item;
    s32 item16;

    item = g_game_state.items[m->cur_slot].id;
    m->idle_flag = 0;
    item16 = item + 0x10;
    switch (m->check_phase) {
    case STAT_CHECK_LOAD_PHOTO:
        prim_load_rom_tex(g_arena_asset_work_buf + 0x44800, &g_stat_examine_photo_tex, k_stat_item_examine_tex_ids[item], 1);
        g_vram_tex_page_id = 0x817;
        camutil_vram_sync_noop(g_arena_asset_work_buf + 0x44800);
        statdraw_init_preview_frame(0);
        statdraw_init_examine_photo(0);
        m->photo_x = 0x102;
        m->anim_timer = 0;
        m->check_phase++;

    case STAT_CHECK_FRAME_OPEN_A:
        m->frame_x -= 0xC;

    case STAT_CHECK_FRAME_OPEN_B:
        if (++m->anim_timer >= 5) {
            m->anim_timer = 0;
            m->check_phase++;
        }
        m->frame_x += 6;
        m->frame_y += 8;
        m->frame_h += 8;
        m->frame_w -= 6;
        break;

    case STAT_CHECK_PHOTO_SLIDE_IN:
        if (++m->anim_timer >= 7) {
            m->anim_timer = 0;
            m->check_phase++;
        }
        m->photo_x -= 0xF;
        break;

    case STAT_CHECK_FRAME_ADJUST_A:
        m->photo_x -= 0xF;
        m->frame_x -= 0xC;

    case STAT_CHECK_FRAME_ADJUST_B:
        if (++m->anim_timer >= 5) {
            m->anim_timer = 0;
            m->check_phase++;
        }
        m->frame_x += 6;
        m->frame_y -= 8;
        break;

    case STAT_CHECK_OPEN_MSG:
        if (++m->anim_timer >= 9) {
            msg_open_dialogue(0xAF0010, 0xE400, item16, 0);
            m->check_phase++;
        }
        break;

    case STAT_CHECK_WAIT_MSG:
        if (!(g_msg_work.msg_flags & 0x80)) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            bitflag_set(&g_item_examined_flags, g_stat_item_attr_tbl[item].examine_flag_bit);
            m->check_phase = 8;
            m->anim_timer = 0;
        }
        break;

    case STAT_CHECK_FRAME_CLOSE_A:
        m->frame_x -= 0xC;

    case STAT_CHECK_FRAME_CLOSE_B:
        if (++m->anim_timer >= 5) {
            m->anim_timer = 0;
            m->check_phase++;
        }
        m->frame_x += 6;
        m->frame_y += 8;
        break;

    case STAT_CHECK_PHOTO_SLIDE_OUT:
        if (++m->anim_timer >= 7) {
            m->anim_timer = 0;
            m->check_phase++;
        }
        m->photo_x += 0xF;
        break;

    case STAT_CHECK_FRAME_RESTORE_A:
        m->photo_x += 0xF;
        m->frame_x -= 0xC;

    case STAT_CHECK_FRAME_RESTORE_B:
        if (++m->anim_timer >= 5) {
            m->anim_timer = 0;
            m->check_phase++;
        }
        m->frame_x += 6;
        m->frame_y -= 8;
        m->frame_w += 6;
        break;

    case STAT_CHECK_DONE:
        m->check_phase = 0;
        m->step = 0;
        m->substate = 0;
        m->anim_timer = 0;
        break;
    }
    statdraw_render_examine_photo(0);
    statdraw_render_preview_frame(0);
}

static inline u8 get_file_slot_id(s8 row, s8 col) {
    extern StatFileGameState g_game_state;

    StatFileGameState *g = &g_game_state;
    s32 r = row * 8;
    return g->file_slots[r + col];
}

static inline u8 get_file_slot_first(s8 row) {
    extern StatFileGameState g_game_state;

    StatFileGameState *g = &g_game_state;
    s32 r = row * 8;
    u8 ret = g->file_slots[r];
    if (ret == 0xFF) { if (((u32)row << 1) & 1U) return 0; }
    return ret;
}

static inline u8 has_ex_file(FileMenuWork *work) {
    extern StatFileGameState g_game_state;

    u8 ret = 0;
    if (g_game_state.ex_file_count != 0xFF) {
        if (work->file_idx < g_game_state.ex_file_count) {
            if (((u32)work << 1) & 1U) ret = 2;
            ret = 1;
        }
    }
    return ret;
}

void statsub_handle_file_browser(void) {
    extern u8 *g_arena_asset_work_buf;
    extern StatFileGameState g_game_state;
    extern FileMenuWork g_stat_work;
    extern s32 rom_archive_load_entry(s32, u8 *, s32, char *);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void camutil_vram_sync_noop(u8 *);

    FileMenuWork *work = &g_stat_work;
    StatFileGameState *pad = &g_game_state;

    work->idle_flag = 0;
    switch (work->substate) {
    case STAT_FILE_INIT:
        {
            u8 *buf;
            s32 i;
            s32 j;
            u8 v;

            n64_sched_set_audio_pause(0);
            t64rq_unregister_tex_range(g_arena_asset_work_buf + 0x44800, g_arena_asset_work_buf + 0x53E18, 0);
            { u8 *p = g_arena_asset_work_buf + 0x44800; g_stat_file_heap_cursor = (u8 *)(((u32)p + 7) & ~7); buf = g_stat_file_heap_cursor; }
            g_stat_file_heap_cursor = (u8 *)(((u32)g_stat_file_heap_cursor + rom_archive_load_entry(0x1F5E, buf, 0, "FILEM") + 7) & ~7);
            mdlutil_fixup_model_ptrs(buf);

            {
                u32 base = (u32)g_stat_file_binder_slots; u32 base4 = base + 4;
                i = 4;
                do {
                    ModelSlot *p;
                    i--;
                    p = (ModelSlot *)(i * 2720 + base);
                    p->anim_frame = -1;
                    p->model_data = buf;
                    p->tint_rgb = 0x808080;
                    p->rot_y = 0xC00;
                    p->parent_mtx = &k_gte_identity_mtx;
                    p->mat.m[5] = 0;
                    p->scale_x = 0;
                    p->mat.m[6] = 0;
                    p->scale_y = 0;
                    p->mat.m[7] = 0;
                    p->scale_z = 0;
                    p->rot_x = 0;
                    p->rot_z = 0;
                    p->mat = k_gte_identity_mtx;
                    g_stat_file_heap_cursor = t64rq_load_texture_set(g_stat_file_heap_cursor, &p->tex_id, &p->tex_clut, k_stat_file_binder_tex_ids[i], p->tex_work);
                    j = (i == 3) ? 16 : 8;
                    do {
                        j--;
                        p = &g_stat_file_item_slots[i * 10 + j];
                        p->anim_frame = -1;
                        p->tint_rgb = 0x808080;
                        p->mat.m[5] = 0;
                        p->scale_x = 0;
                        p->rot_x = 0;
                        p->mat.m[6] = 0;
                        p->scale_y = 0;
                        p->rot_y = 0;
                        p->mat.m[7] = 0;
                        p->scale_z = 0;
                        p->rot_z = 0;
                        p->parent_mtx = (Matrix32 *)(base4 + i * 2720);
                        p->mat = k_gte_identity_mtx;
                    } while (j != 0);
                    if (((u32)p << 1) & 1U) { *(u32 *)0x104 = base; *(u32 **)288 = &k_stat_file_binder_tex_ids[i]; *(u32 **)292 = &k_stat_file_binder_tex_ids[i]; *(u32 **)296 = &k_stat_file_binder_tex_ids[i]; *(u32 **)300 = &k_stat_file_binder_tex_ids[i]; *(s32 *)304 = i * 10; *(s32 *)308 = i * 2720; *(u8 **)312 = (u8 *)(base4 + i * 2720); *(u8 **)316 = (u8 *)(base4 + i * 2720); *(u8 **)320 = (u8 *)(base4 + i * 2720); *(s32 *)324 = i; *(s32 *)328 = i; *(u8 **)332 = buf; *(u8 **)336 = buf; }
                } while (i != 0);
            }

            g_stat_file_tag_selected_mdl = (TagObj *)g_stat_file_heap_cursor;
            g_stat_file_heap_cursor = (u8 *)(((u32)g_stat_file_heap_cursor + rom_archive_load_entry(0x1F5A, g_stat_file_heap_cursor, 0, "TAG") + 7) & ~7);
            mdlutil_fixup_model_ptrs(g_stat_file_tag_selected_mdl);
            g_stat_file_tag_selected_mdl->mesh_hdr->mat_hdr->rgba[0] = 0xB0;
            g_stat_file_tag_selected_mdl->mesh_hdr->mat_hdr->rgba[1] = 0xC8;
            g_stat_file_tag_selected_mdl->mesh_hdr->mat_hdr->rgba[2] = 0x78;
            g_stat_file_tag_selected_mdl->mesh_hdr->mat_hdr->rgba[3] = 0;

            g_stat_file_tag_unselected_mdl = (TagObj *)g_stat_file_heap_cursor;
            g_stat_file_heap_cursor = (u8 *)(((u32)g_stat_file_heap_cursor + rom_archive_load_entry(0x1F5A, g_stat_file_heap_cursor, 0, "TAG") + 7) & ~7);
            mdlutil_fixup_model_ptrs(g_stat_file_tag_unselected_mdl);
            g_stat_file_tag_unselected_mdl->mesh_hdr->mat_hdr->rgba[0] = 0;
            g_stat_file_tag_unselected_mdl->mesh_hdr->mat_hdr->rgba[1] = 0;
            g_stat_file_tag_unselected_mdl->mesh_hdr->mat_hdr->rgba[2] = 0;
            g_stat_file_tag_unselected_mdl->mesh_hdr->mat_hdr->rgba[3] = 0;

            statdraw_init_preview_frame(1);
            statdraw_init_file_arrows(g_stat_file_heap_cursor);
            work->binder_idx = 0;
            work->photo_x = 0x11E;
            work->carousel_angle = 0x400;
            work->file_idx = 0;
            work->open_angle = 0;
            if (work->binder_idx != 3) {
                v = get_file_slot_first(work->binder_idx);
            } else {
                v = g_game_state.ex_file_count;
            }
            if (v != 0xFF) {
                work->file_idx = 0;
            } else {
                statsub_step_file_cursor(0);
            }
            camutil_get_eye_and_target(&g_stat_file_saved_cam_eye, &g_stat_file_saved_cam_target);
            work->substate = 1;
            work->step = 0;
        }
        /* fallthrough */

    case STAT_FILE_ENTER_ANIM:
        if (work->step++ >= 12) {
            work->substate = 3;
            work->step = 0;
        }
        work->panel_b_y += (work->step + 1) * 2;
        work->photo_x -= (work->step + 2) * 2;
        work->frame_w -= 6;
        statdraw_render_file_arrows();
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_EXIT_ANIM:
        if (work->step++ >= 12) {
            work->submode = 6;
            work->substate = 0;
        }
        work->panel_b_y -= 0xE;
        work->photo_x += 0xD;
        work->frame_w += 6;
        statdraw_render_file_arrows();
        statdraw_render_file_carousel_3d();
        if (work->step >= 13) {
            work->step = 0;
            camutil_set_lookat_matrix(&g_stat_file_saved_cam_eye, &g_stat_file_saved_cam_target);
        }
        break;

    case STAT_FILE_SELECT_BINDER:
        n64_sched_set_audio_pause(1);
        if (g_game_state.game_flags < 0) {
            if (pad->pad_repeat & 0x8000) {
                work->substate = 4;
                sndmgr_queue_sfx_3d(0x040A0000, 0);
            }
            if (pad->pad_repeat & 0x2000) {
                work->substate = 5;
                sndmgr_queue_sfx_3d(0x040A0000, 0);
            }
        }
        if ((pad->pad_trigger & 0x1000) && work->binder_idx != 3 && get_file_slot_id(work->binder_idx, 0) != 0xFF) {
            work->page_idx = 0;
            work->substate = 6;
            sndmgr_queue_sfx_3d(0x04060000, 0);
        } else if ((pad->pad_trigger & 0x1000) && work->binder_idx == 3 && g_game_state.ex_file_count != 0xFF) {
            work->page_idx = 0;
            work->substate = 6;
            sndmgr_queue_sfx_3d(0x04060000, 0);
        } else if (pad->pad_trigger & 0x2000) {
            work->substate = 2;
            sndmgr_queue_sfx_3d(0x04050000, 0);
        }
        statdraw_render_file_arrows();
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_SPIN_LEFT:
    case STAT_FILE_SPIN_RIGHT:
        if (work->step++ >= 10) {
            u8 v;
            if (work->substate == 4) {
                work->binder_idx--;
                if (work->binder_idx < 0) {
                    work->binder_idx = 3;
                }
            } else {
                work->binder_idx++;
                if (work->binder_idx >= 4) {
                    work->binder_idx = 0;
                }
            }
            if (work->binder_idx != 3) {
                v = get_file_slot_first(work->binder_idx);
            } else {
                v = g_game_state.ex_file_count;
            }
            if (v != 0xFF) {
                work->file_idx = 0;
            } else {
                statsub_step_file_cursor(0);
            }
            work->carousel_angle = 0x400;
            work->carousel_ang_vel = 0;
            work->substate = 3;
            work->step = 0;
            work->phase = 0;
            if (pad->pad_repeat & 0x8000) {
                work->substate = 4;
                sndmgr_queue_sfx_3d(0x040A0000, 0);
            }
            if (pad->pad_repeat & 0x2000) {
                work->substate = 5;
                sndmgr_queue_sfx_3d(0x040A0000, 0);
            }
        } else {
            if (work->substate == 4) {
                work->carousel_angle -= work->step * 0x10;
            } else {
                work->carousel_angle += work->step * 0x10;
            }
        }
        statdraw_render_file_arrows();
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_OPEN_BINDER:
        if (work->step++ >= 11) {
            work->substate = 8;
            work->step = 0;
        } else {
            work->open_angle += work->step * 4 + 0x14;
        }
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_CLOSE_BINDER:
        if (work->step++ >= 11) {
            work->substate = 3;
            work->step = 0;
        } else {
            work->open_angle -= work->step * 4 + 0x14;
        }
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_ZOOM_IN_FILES:
    case STAT_FILE_ZOOM_OUT_FILES:
        if (work->step++ >= 11) {
            if (work->substate == 8) { work->substate = 10; } else { work->substate = 7; }
            work->step = 0;
        }
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_SELECT_ENTRY:
        {
            s32 prev = work->file_idx;

            if (g_game_state.game_flags < 0) {
                if (pad->pad_repeat & 0x1000) {
                    statsub_step_file_cursor(1);
                }
                if (pad->pad_repeat & 0x4000) {
                    statsub_step_file_cursor(0);
                }
                if (prev != work->file_idx) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if ((pad->pad_trigger & 0x1000) && work->binder_idx != 3 && get_file_slot_id(work->binder_idx, work->file_idx) != 0xFF) {
                work->substate = 0xB;
                work->page_idx = 0;
                g_stat_file_is_ex_mode = 0;
                statdraw_load_file_page_text();
                statdraw_init_file_page_bg(g_stat_file_heap_cursor);
                sndmgr_queue_sfx_3d(0x04060000, 0);
            } else if ((pad->pad_trigger & 0x1000) && work->binder_idx == 3 && has_ex_file(work)) {
                work->substate = 0xB;
                work->page_idx = 0;
                g_stat_file_is_ex_mode = 1;
                statdraw_load_file_page_text();
                statdraw_init_file_page_bg(g_stat_file_heap_cursor);
                sndmgr_queue_sfx_3d(0x04060000, 0);
            } else if (pad->pad_trigger & 0x2000) {
                work->substate = 9;
                sndmgr_queue_sfx_3d(0x04050000, 0);
            }
            if (work->binder_idx != 3) {
                statcore_draw_item_name(0x10, 0xCB, 2, get_file_slot_id(work->binder_idx, work->file_idx) + 0x68);
            } else {
                s8 idx = work->file_idx;
                u8 half = idx / 2;
                u8 rem = idx % 2;
                if (rem == 0) {
                    statcore_draw_item_name(0x10, 0xCB, 2, (g_game_state.ex_file_nibbles[half] >> 4) + 0x81);
                } else {
                    statcore_draw_item_name(0x10, 0xCB, 2, (g_game_state.ex_file_nibbles[half] & 0xF) + 0x81);
                }
            }
            statdraw_render_file_carousel_3d();
        }
        break;

    case STAT_FILE_ENTER_READER:
        if (work->step++ >= 14) {
            work->substate = 16;
            work->step = 0;
            work->page_slide_x = 0x138;
            sndmgr_queue_sfx_3d(0x04080000, 0);
            fade_set_bg_clear_mode(4, 1);
        } else {
            work->photo_x += 0x16;
            work->panel_a_x -= 0x16;
            work->panel_b_x -= 0x13;
            work->panel_a_y += 0x15;
            work->panel_b_y += 0x15;
            statdraw_render_file_carousel_3d();
        }
        break;

    case STAT_FILE_EXIT_READER:
    do_case12:
        if (work->step++ >= 13) {
            fade_set_bg_clear_mode(4, 0xD);
            work->substate = 10;
            work->step = 0;
            work->photo_x -= 0x16;
            work->panel_a_x += 0x16;
            work->panel_b_x += 0x13;
            work->panel_a_y -= 0x15;
            work->panel_b_y -= 0x15;
            statdraw_init_file_arrows(g_stat_file_heap_cursor);
        } else {
            work->photo_x -= 0x16;
            work->panel_a_x += 0x16;
            work->panel_b_x += 0x13;
            work->panel_a_y -= 0x15;
            work->panel_b_y -= 0x15;
        }
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_READ_PAGE:
        {
            u16 max_page;
            if (g_stat_work.binder_idx != 3) {
                max_page = g_stat_file_meta_tbl[get_file_slot_id(g_stat_work.binder_idx, g_stat_work.file_idx)].page_count;
            } else {
                s8 idx = g_stat_work.file_idx;
                u8 half = idx / 2;
                u8 rem = idx % 2;
                if (rem == 0) {
                    max_page = k_stat_ex_file_meta_tbl[g_game_state.ex_file_nibbles[half] >> 4].page_count;
                } else {
                    max_page = k_stat_ex_file_meta_tbl[g_game_state.ex_file_nibbles[half] & 0xF].page_count;
                }
            }
            if (work->blink_dir != 0) {
                if (work->blink_val < 10) {
                    work->blink_dir = 0;
                }
                work->blink_val -= 4;
            } else {
                if (work->blink_val >= 51) {
                    work->blink_dir = 1;
                }
                work->blink_val += 4;
            }
            if (pad->pad_trigger & 0x2000) {
                work->substate = 12;
                sndmgr_queue_sfx_3d(0x04050000, 0);
                goto do_case12;
            }
            if ((g_game_state.game_flags < 0) && (pad->pad_repeat & 0xA000)) {
                if (pad->pad_repeat & 0x2000) {
                    if (work->page_idx < max_page) {
                        work->page_idx++;
                        work->substate = 15;
                        goto play_page_se;
                    }
                    work->substate = 14;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                if ((pad->pad_repeat & 0x8000) && work->page_idx != 0) {
                    work->page_idx--;
                    work->substate = 17;
                play_page_se:
                    sndmgr_queue_sfx_3d(0x04080000, 0);
                }
            }
            statdraw_render_file_page();
        }
        break;

    case STAT_FILE_END_OF_FILE:
        if (pad->pad_trigger & 0x3000) {
            g_vram_tex_page_id = 0x917;
            camutil_vram_sync_noop(g_arena_asset_work_buf + 0x44800);
            work->substate = 12;
            sndmgr_queue_sfx_3d(0x04060000, 0);
            goto do_case12;
        }
        if ((g_game_state.game_flags < 0) && (pad->pad_repeat & 0x8000)) {
            work->substate = 13;
            work->blink_dir = 0;
            work->blink_val = 4;
        }
        statdraw_render_file_page();
        break;

    case STAT_FILE_NEXT_PAGE_OUT:
    case STAT_FILE_NEXT_PAGE_IN:
        if (work->step++ >= 11) {
            if (work->substate == 15) {
                statdraw_load_file_page_text();
                work->page_slide_x = 0x138;
                work->substate = 16;
            } else {
                work->substate = 13;
            }
            work->step = 0;
            work->blink_dir = 0;
            work->blink_val = 4;
        } else {
            if (work->substate == 15) {
                work->page_slide_x -= k_stat_file_page_slide_steps[work->step];
            } else {
                work->page_slide_x -= k_stat_file_page_slide_steps[11 - work->step];
            }
        }
        statdraw_render_file_page();
        break;

    case STAT_FILE_PREV_PAGE_OUT:
    case STAT_FILE_PREV_PAGE_IN:
        if (work->step++ >= 11) {
            if (work->substate == 17) {
                statdraw_load_file_page_text();
                work->page_slide_x = -0x106;
                work->substate = 18;
            } else {
                work->substate = 13;
            }
            work->step = 0;
            work->blink_dir = 0;
            work->blink_val = 4;
        } else {
            if (work->substate == 17) {
                work->page_slide_x += k_stat_file_page_slide_steps[work->step];
            } else {
                work->page_slide_x += k_stat_file_page_slide_steps[11 - work->step];
            }
        }
        statdraw_render_file_page();
        break;
    }

    statdraw_render_preview_frame(1);
}

void statsub_file_exit_task(void) {
    extern StatFileExitWork g_stat_work;

    StatFileExitWork *p = &g_stat_work;
    if (p->binder_idx == 3) {
        s8 r = (s8)p->file_idx % 2;
        if (((u32)p << 1) & 1U) {
            p->binder_idx = r;
        }
    }
    task_exit(p);
}

void statsub_step_file_cursor(s32 arg0) {
    extern StatFileCursorGameState g_game_state;
    extern StatFileCursorWork g_stat_work;

    StatFileCursorWork *bf = &g_stat_work;
    s32 i = 8;
    s32 cnt = 0;
    s32 row8 = bf->binder_idx * 8;

    if (bf->binder_idx != 3) {
        do {
            i--;
            if (g_game_state.file_slots[row8 + i] != 0xFF) {
                cnt++;
            }
        } while (i != 0);
        if (cnt != 0) {
            if (arg0 != 0) {
loop_dec:
                bf->file_idx--;
                if (bf->file_idx < 0) {
                    bf->file_idx = 7;
                }
                if (g_game_state.file_slots[row8 + bf->file_idx] == 0xFF) {
                    goto loop_dec;
                }
            } else {
loop_inc:
                bf->file_idx++;
                if (bf->file_idx >= 8) {
                    bf->file_idx = 0;
                }
                if (g_game_state.file_slots[row8 + bf->file_idx] == 0xFF) {
                    goto loop_inc;
                }
            }
        }
    } else {
        if (g_game_state.ex_file_count != 0xFF) {
            if (arg0 != 0) {
                bf->file_idx--;
                if (bf->file_idx < 0) {
                    bf->file_idx = g_game_state.ex_file_count - 1;
                }
            } else {
                bf->file_idx++;
                if (bf->file_idx > g_game_state.ex_file_count - 1) {
                    bf->file_idx = 0;
                }
            }
        }
    }
}

s32 mapui_handle_status_map(void) {
    extern void prim_load_rom_tex(s32, void *, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern s32 bitflag_test(void *, s32);
    extern s32 statdraw_render_bg_tile_grid(void);
    extern s32 g_arena_asset_work_buf;
    extern MapUiStatusGameState g_game_state;
    extern s32 g_map_visited_area_flags;
    extern MapUiStatusWork g_stat_work;
    extern MapUiFloorBgDesc g_mapui_floor_desc_tbl[];

    MapUiStatusWork *m = &g_stat_work;
    MapUiStatusGameState *sys = &g_game_state;
    MapUiTexRect rect;
    s32 prev;

    m->idle_flag = 0;
    switch (m->substate) {
    case MAPUI_STATUS_INIT:
        g_mapui_saved_audio_pause = g_n64_sched_audio_paused;
        n64_sched_set_audio_pause(0);
        m->area_idx = mapui_room_to_area_index(g_game_state.stage_no, g_game_state.room_no);
        { s32 a2 = k_mapui_floor_bg_tex_ids[g_mapui_floor_desc_tbl[m->area_idx].bg_tex_idx]; prim_load_rom_tex((g_arena_asset_work_buf + 0x44807) & ~7, &g_mapui_floor_bg_tex, a2, 1); }
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x40;
        rect.h = 0x100;
        m->substate = 1;
        m->step = 0;
        m->scroll_x = 0;
        m->scroll_y = 0;
        mapui_init_floor_sprites();
        break;

    case MAPUI_STATUS_OPEN_ANIM:
        if (m->step++ >= 13) {
            m->substate = 3;
            m->step = 0;
            sndmgr_queue_sfx_3d(0x04090000, 0);
        }
        m->panel_a_x -= 0x16;
        m->panel_b_x -= 0x13;
        m->panel_a_y += 0x15;
        m->panel_b_y += 0x15;
        break;

    case MAPUI_STATUS_CLOSE_ANIM:
        if (m->step++ >= 13) {
            m->submode = 2;
            m->substate = 0;
            m->step = 0;
        }
        m->panel_a_x += 0x16;
        m->panel_b_x += 0x13;
        m->panel_a_y -= 0x15;
        m->panel_b_y -= 0x15;
        break;

    case MAPUI_STATUS_BROWSE:
        prev = m->area_idx;
        if (m->blink_dir != 0) {
            if (m->blink_val < 10) {
                m->blink_dir = 0;
            }
            m->blink_val -= 4;
        } else {
            if (m->blink_val >= 81) {
                m->blink_dir = 1;
            }
            m->blink_val += 4;
        }
        if ((g_game_state.game_flags < 0) && (m->area_idx >= 2)) {
            if (sys->pad_repeat & 0x1000) {
                if ((k_mapui_floor_up_lut[m->area_idx] >= 2) && (bitflag_test(&g_map_visited_area_flags, k_mapui_floor_up_lut[m->area_idx]) != 0)) {
                    m->area_idx = k_mapui_floor_up_lut[m->area_idx];
                }
            }
            if (sys->pad_repeat & 0x4000) {
                if ((k_mapui_floor_down_lut[m->area_idx] >= 2) && (bitflag_test(&g_map_visited_area_flags, k_mapui_floor_down_lut[m->area_idx]) != 0)) {
                    m->area_idx = k_mapui_floor_down_lut[m->area_idx];
                }
            }
            if (prev != m->area_idx) {
                m->substate = 4;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (sys->pad_trigger & 0x2000) {
            m->substate = 2;
            sndmgr_queue_sfx_3d(0x04050000, 0);
            n64_sched_set_audio_pause(g_mapui_saved_audio_pause);
        }
        if (m->substate == 3) {
            mapui_draw_current_floor();
        }
        break;

    case MAPUI_STATUS_RELOAD_FLOOR:
        { s32 a2 = k_mapui_floor_bg_tex_ids[g_mapui_floor_desc_tbl[m->area_idx].bg_tex_idx]; prim_load_rom_tex((g_arena_asset_work_buf + 0x44807) & ~7, &g_mapui_floor_bg_tex, a2, 1); }
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x40;
        rect.h = 0x100;
        mapui_init_floor_sprites();
        m->blink_val = 4;
        m->blink_dir = 0;
        m->substate = 3;
        break;
    }
    return statdraw_render_bg_tile_grid();
}

void mapui_init_marker_sprites(void) {
    extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
    extern void prim_set_uv0(void *, s32, s32);
    extern void prim_set_xy0(void *, u16, u16);
    extern void prim_set_sprt_wh(void *, s32, s32);
    extern void prim_load_rom_tex(void *, void *, s32, s32);
    extern void prim_set_semi_trans_ft4(void *, s32);
    extern u8 *g_arena_asset_work_buf;

    u8 *b;
    u8 *a;
    MapUiMarkerSprt *p;
    s32 i, j;

    prim_load_rom_tex((void *)(((u32)g_arena_asset_work_buf + 0x4D007) & ~7), &g_mapui_marker_icons_tex, 0x15C3, 1);
    b = g_arena_asset_work_buf + 0x3C004;
    a = g_arena_asset_work_buf + 0x3BB64;
    if (a < b) {
        a = b;
    }
    p = (MapUiMarkerSprt *)(a + 0xA64);
    i = 14;
    do {
        i--;
        j = 2;
        do {
            prim_set_semi_trans_ft4(p, 0);
            prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
            if (k_mapui_item_marker_defs[i].icon_bank != 0) {
                prim_set_uv0(p, (k_mapui_item_marker_defs[i].type_flags & 3) * 8, 0);
            } else {
                prim_set_uv0(p, ((k_mapui_item_marker_defs[i].type_flags & 3) * 8) | 0x20, 0);
            }
            j--;
            prim_set_xy0(p, k_mapui_item_marker_defs[i].pos_x, k_mapui_item_marker_defs[i].pos_y);
            prim_set_sprt_wh(p, 8, 8);
            p->tex_info = &g_mapui_marker_icons_tex;
            p->clut = 0;
            p->flags = 0;
            p++;
        } while (j != 0);
    } while (i != 0);
}

void mapui_draw_item_markers(void) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
    extern s32 bitflag_test(void *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern MapUiMarkerGameStateHi g_game_state_hi;
    extern MapUiOwnedFlags g_map_owned_flags;
    extern MapUiMarkerStatWork g_stat_work;

    u8 *b;
    u8 *a;
    MapUiMarkerSprtPair *p;
    s32 i;

    prim_reset_rdp_cache();
    b = g_arena_asset_work_buf + 0x3C004;
    a = g_arena_asset_work_buf + 0x3BB64;
    if (a < b) {
        a = b;
    }
    p = (MapUiMarkerSprtPair *)(a + 0xA64);
    i = 14;
    do {
        i--;
        if (g_stat_work.blink_dir != 0) {
            prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
        } else {
            prim_set_rgb0_ft4(p, 0x50, 0x50, 0x50);
        }
        if (bitflag_test(&g_map_owned_flags, g_stat_work.area_idx) != 0 && k_mapui_item_marker_defs[i].area_idx == g_stat_work.area_idx && bitflag_test(g_map_owned_flags.item_picked_flags, k_mapui_item_marker_defs[i].flag_bit) == 0) {
            if (!(g_game_state_hi.event_flags & 0x40000000)) {
                if (!(k_mapui_item_marker_defs[i].type_flags & 0x40)) {
                    g_game_state_hi.dl_cursor = prim_draw_sprt(g_game_state_hi.dl_cursor, p, 0, 0);
                }
            } else {
                if ((g_game_state_hi.event_flags >= 0 || !(k_mapui_item_marker_defs[i].type_flags & 0x40)) && !(k_mapui_item_marker_defs[i].type_flags & 0x80)) {
                    g_game_state_hi.dl_cursor = prim_draw_sprt(g_game_state_hi.dl_cursor, p, 0, 0);
                }
            }
        }
        p++;
    } while (i != 0);
}

void mapui_init_floor_sprites(void) {
    extern void prim_set_rgb0_ft4(MapUiFloorSprt *, s32, s32, s32);
    extern void prim_set_uv0(MapUiFloorSprt *, u16, u16);
    extern void prim_set_sprt_wh(MapUiFloorSprt *, u16, u16);
    extern void prim_set_semi_trans_ft4(MapUiFloorSprt *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern MapUiFloorUvDesc g_mapui_floor_desc_tbl[];

    s32 idx = g_stat_work_map_floor_idx;
    MapUiFloorSprt *p = (MapUiFloorSprt *)(g_arena_asset_work_buf + 0x40800);
    s32 i, j;

    for (j = 2; j != 0; j--) {
        prim_set_semi_trans_ft4(p, 0);
        prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
        prim_set_uv0(p, 0, 0);
        prim_set_sprt_wh(p, 12, 12);
        p->tex_info = &g_stat_ui_cursor_tex;
        p->clut = 32;
        p++;
    }
    for (i = 2; i != 0; ) {
        i--;
        for (j = 2; j != 0; j--) {
            prim_set_semi_trans_ft4(p, 1);
            prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
            prim_set_uv0(p, i * 14, 12);
            prim_set_sprt_wh(p, 14, 12);
            p->tex_info = &g_stat_ui_cursor_tex;
            p->clut = 64;
            p++;
        }
    }
    for (i = 2; i != 0; ) {
        i--;
        for (j = 2; j != 0; j--) {
            prim_set_semi_trans_ft4(p, 1);
            prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
            prim_set_uv0(p, k_mapui_floor_sprite_uvs[i].u, k_mapui_floor_sprite_uvs[i].v);
            prim_set_sprt_wh(p, k_mapui_floor_sprite_uvs[i].w, k_mapui_floor_sprite_uvs[i].h);
            p->tex_info = &g_mapui_floor_bg_tex;
            p->clut = 0;
            p++;
        }
    }
    {
        MapUiRoomUvEntry *tbl = g_mapui_floor_desc_tbl[idx].ptr;
        s32 cnt = g_mapui_floor_desc_tbl[idx].cnt;
        do {
            cnt--;
            for (j = 2; j != 0; j--) {
                prim_set_semi_trans_ft4(p, 1);
                prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
                prim_set_uv0(p, tbl[cnt].u, tbl[cnt].v);
                prim_set_sprt_wh(p, tbl[cnt].w, tbl[cnt].h);
                p->tex_info = &g_mapui_floor_bg_tex;
                p->clut = 32;
                p++;
            }
        } while (cnt != 0);
    }
    mapui_init_marker_sprites();
}

void mapui_draw_current_floor(void) {
    extern u8 g_map_visited_room_flags[];
    extern u8 g_map_special_icon_flags[];

    extern s32 prim_draw_sprt(s32, MapUiDrawSprt *, s32, s32);
    extern void prim_set_rgb0_ft4(MapUiDrawSprt *, s32, s32, s32);
    extern void prim_set_uv0(MapUiDrawSprt *, s32, s32);
    extern void prim_set_xy0(MapUiDrawSprt *, s32, s32);
    extern s32 bitflag_test(void *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern MapUiDrawGameState g_game_state;
    extern MapUiDrawGameStateHi g_game_state_hi;
    extern u8 g_map_visited_area_flags[];
    extern u8 g_map_owned_flags[];
    extern MapUiDrawStatWork g_stat_work;
    extern MapUiFloorDesc g_mapui_floor_desc_tbl[];

    MapUiDrawStatWork *p;
    s32 sp10;
    s32 sp14;
    MapUiDrawSprt *spr;
    s32 cnt;
    u16 col;
    MapUiRoomEntry *base;

    prim_reset_rdp_cache();
    spr = (MapUiDrawSprt *)(g_arena_asset_work_buf + 0x40800);
    cnt = 2;
    col = 0x40;
    p = &g_stat_work;
    sp14 = mapui_room_to_area_index(g_game_state.stage_no, g_game_state.room_no);
    spr++;
    sp10 = mapui_room_to_floor_slot(p->area_idx, g_game_state.room_no);
    base = g_mapui_floor_desc_tbl[p->area_idx].ptr;

    if (p->area_idx >= 2U) {
        do {
            u8 *q;
            if (((u32)spr << 1) & 1U) { g_map_visited_area_flags[0] = 0; g_game_state_hi.dl_cursor = 0; }
            cnt--;
            prim_set_xy0(spr, 0x98, (u16)(cnt * 0xC2 + 0x14));
            if (p->blink_dir != 0) {
                prim_set_rgb0_ft4(spr, 0x40, 0x40, 0x40);
            } else {
                prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
            }
            if (cnt != 0) {
                q = &k_mapui_floor_down_lut[p->area_idx];
            } else {
                q = &k_mapui_floor_up_lut[p->area_idx];
            }
            if (*q >= 2U) {
                if (bitflag_test(g_map_visited_area_flags, *q) != 0) {
                    g_game_state_hi.dl_cursor = prim_draw_sprt(g_game_state_hi.dl_cursor, spr, 0, 0);
                }
            }
            spr++;
        } while (cnt != 0);
    } else {
        spr += 2;
    }

    cnt = 2;
    do {
        cnt--;
        prim_set_xy0(spr, (u16)(cnt * 0xF0 + 0x0A), (u16)(cnt * 5 + 0x10));
        g_game_state_hi.dl_cursor = prim_draw_sprt(g_game_state_hi.dl_cursor, spr, 0, 0);
        spr++;
    } while (cnt != 0);

    {
        cnt = g_mapui_floor_desc_tbl[p->area_idx].count;
        do {
            cnt--;
            prim_set_xy0(spr, (u16)(base[cnt].pos_x + p->scroll_x), (u16)(base[cnt].pos_y + p->scroll_y));
            if (p->area_idx == 2 && cnt == 0xE) {
                if (g_game_state.room_no == 0xE) {
                    if (bitflag_test(g_map_special_icon_flags, 8) != 0) {
                        if (bitflag_test(g_map_special_icon_flags, 0xC) != 0) {
                            prim_set_uv0(spr, base[0xE].uv_x, 0x50);
                            col = 0x120;
                        } else {
                            prim_set_uv0(spr, base[0xE].uv_x, 0x98);
                            col = 0xA0;
                        }
                    }
                    if (bitflag_test(g_map_special_icon_flags, 9) != 0) {
                        if (bitflag_test(g_map_special_icon_flags, 0xB) != 0) {
                            prim_set_uv0(spr, base[cnt].uv_x, 0x98);
                            col = 0x120;
                        } else {
                            prim_set_uv0(spr, base[cnt].uv_x, 0x50);
                            col = 0xA0;
                        }
                    }
                    goto draw_spr;
                } else {
                    if (bitflag_test(g_map_visited_room_flags, 0x2C) != 0 ||
                        bitflag_test(g_map_visited_room_flags + 0x18, g_mapui_floor_desc_tbl[p->area_idx].map_flag_bit) != 0) {
                        if (bitflag_test(g_map_special_icon_flags, 0xB) != 0) {
                            prim_set_uv0(spr, base[0xE].uv_x, 0x98);
                            col = 0x80;
                            bitflag_test(g_map_special_icon_flags, 0xC);
                        } else {
                            prim_set_uv0(spr, base[0xE].uv_x, 0x50);
                            col = (bitflag_test(g_map_special_icon_flags, 0xC) != 0) ? 0x80 : 0x20;
                        }
                        goto draw_spr;
                    }
                    goto skip_spr;
                }
            } else {
                col = (bitflag_test(g_map_special_icon_flags, base[cnt].special_bit) != 0) ? 0x120 : 0x80;
                if (p->area_idx == sp14 && cnt == sp10) {
                    col += 0x20;
                }
                if (((u32)spr << 3) & 4U) { g_game_state_hi.dl_cursor = g_game_state_hi.event_flags; }
                if (bitflag_test(g_map_owned_flags, g_mapui_floor_desc_tbl[p->area_idx].map_flag_bit) != 0) {
                    if (bitflag_test(g_map_owned_flags - 0x18, base[cnt].visited_bit) == 0) {
                        u8 mask = (g_game_state_hi.player_char_id & 1) ? base[cnt].claire_mask : base[cnt].leon_mask;
                        if ((mask & 1) && !(g_game_state_hi.event_flags & 0x40000000)) {
                            goto skip_spr;
                        }
                        if ((mask & 2) && (g_game_state_hi.event_flags & 0x40000000)) {
                            goto skip_spr;
                        }
                        col = (bitflag_test(g_map_special_icon_flags, base[cnt].special_bit) != 0) ? 0xC0 : 0x20;
                    }
                } else {
                    if (bitflag_test(g_map_owned_flags - 0x18, base[cnt].visited_bit) == 0) {
                        goto skip_spr;
                    }
                }
            }
        draw_spr:
            spr->clut = col;
            g_game_state_hi.dl_cursor = prim_draw_sprt(g_game_state_hi.dl_cursor, spr, 0, 0);
        skip_spr:
            if (((u32)spr << 2) & 2U) { u32 _t = ((col ^ 1) + (col ^ 2)) + (g_game_state_hi.dl_cursor + g_game_state_hi.event_flags + g_game_state_hi.player_char_id + g_game_state_hi.dl_cursor + g_game_state_hi.event_flags + g_game_state_hi.player_char_id); g_game_state_hi.dl_cursor = (s32)_t; spr->clut = (u16)_t; *(u16 *)((u8 *)spr + 10) = 2; *(u16 *)((u8 *)spr + 10) = 3; }
            spr++;
        } while (cnt != 0);
    }

    spr = (MapUiDrawSprt *)(g_arena_asset_work_buf + 0x40800);
    sp10 = mapui_room_to_floor_slot(p->area_idx, g_game_state.room_no);
    base = g_mapui_floor_desc_tbl[p->area_idx].ptr;
    if (p->area_idx == sp14) {
        cnt = ((g_game_state.pl_rot_y + 0x100) >> 9) & 7;
        p->pl_marker_x = (g_game_state.pl_pos_x + 0x6D60) / 450;
        p->pl_marker_y = -((g_game_state.pl_pos_z + 0x6D60) / 450);
        p->pl_marker_x += p->scroll_x;
        p->pl_marker_y += p->scroll_y;
        prim_set_uv0(spr, cnt * 12, 0);
        cnt = p->blink_val + 0x28;
        prim_set_rgb0_ft4(spr, (u8)cnt, (u8)cnt, (u8)cnt);
        prim_set_xy0(spr, (u16)(g_stat_work.pl_marker_x + base[sp10].pl_ofs_x),
                      (u16)(g_stat_work.pl_marker_y + base[sp10].pl_ofs_y));
        g_game_state.dl_cursor = prim_draw_sprt(g_game_state.dl_cursor, spr, 0, 0);
    }

    if (!(g_game_state.event_flags & 0x02000000)) {
        mapui_draw_item_markers();
    }
}

s32 mapui_room_to_area_index(u32 arg0, u32 arg1) {
    extern s32 bitflag_test(void *, s32);
    extern MapUiAreaGameState g_game_state;

    u32 stage = g_game_state.pl_floor_idx;

    switch (arg0) {
    case MAPUI_STAGE_1:
        if (arg1 == 0x11 || arg1 == 0x17 || (arg1 == 0x12 && stage == 3)) {
            return 4;
        }
        if (arg1 < 4) {
            return 0;
        }
        if (arg1 < 8) {
            return 1;
        }
        if (arg1 < 0x16) {
            return 3;
        }
        if (arg1 == 0x16) {
            if (stage == 4) {
                return 3;
            }
            return 2;
        }
        return 0;
    case MAPUI_STAGE_2:
        if (arg1 == 0x1B) {
            return 3;
        }
        if (arg1 >= 0x11) {
            return 5;
        }
        return 2;
    case MAPUI_STAGE_3:
        if (arg1 < 2 || arg1 == 8) {
            return 5;
        }
        return 6;
    case MAPUI_STAGE_4:
        if (arg1 == 0 && stage >= 4) {
            return 7;
        }
        if (arg1 == 1 && stage >= 4) {
            return 7;
        }
        if (arg1 == 3 && stage >= 4) {
            return 7;
        }
        if (arg1 == 11 || arg1 == 2 || arg1 == 9) {
            return 7;
        }
        return 8;
    case MAPUI_STAGE_5:
        if (arg1 < 3 || arg1 == 8) {
            return 9;
        }
        if ((g_game_state.event_flags & 0x40000000) && arg1 == 3) {
            if (bitflag_test(&g_common_flags, 0x62) != 0) {
                return 0xA;
            }
            return 0xB;
        }
        if (arg1 == 5) {
            if (g_game_state.event_flags & 0x40000000) {
                if (bitflag_test(&g_common_flags, 0xBE) != 0) {
                    return 0xD;
                }
            } else {
                if (bitflag_test(&g_common_flags, 0xBE) != 0) {
                    return 0x10;
                }
            }
            if (bitflag_test(&g_common_flags, 0x63) != 0) {
                return 0xC;
            }
        }
        if (arg1 < 6) {
            return 0xA;
        }
        if (arg1 == 9) {
            return 0xC;
        }
        return 0xB;
    case MAPUI_STAGE_6:
        if (arg1 == 1) {
            if (g_game_state.prev_stage_room == 0x602) {
                return 0xD;
            }
            return 0x10;
        }
        if (arg1 == 3 && stage < 3) {
            return 0xE;
        }
        if (arg1 == 0xE && g_stat_saved_cam_cut == 1) {
            return 0x11;
        }
        if (arg1 < 5) {
            return 0xD;
        }
        if (arg1 == 5) {
            return 0xF;
        }
        if (arg1 < 0x12) {
            return 0x10;
        }
        return 0x11;
    case MAPUI_STAGE_7:
        if (bitflag_test(&g_common_flags, 0x89) != 0) {
            return 0x13;
        }
        return 0x12;
    default:
        return 0;
    }
}

s32 mapui_room_to_floor_slot(u32 arg0, u32 arg1) {
    switch (arg0) {
    case MAPUI_AREA_STREET_A:
        if (arg1 < 24) {
            return arg1;
        }
        return arg1 - 20;
    case MAPUI_AREA_RPD_1F:
        if (arg1 == 22) {
            return 17;
        }
        return arg1;
    case MAPUI_AREA_RPD_2F:
        if (arg1 == 27) {
            return 14;
        }
        if (arg1 >= 18) {
            arg1--;
        }
        return arg1 - 8;
    case MAPUI_AREA_RPD_3F:
        if (arg1 == 23) {
            arg1 = 16;
        }
        return arg1 - 16;
    case MAPUI_AREA_RPD_B1:
        if (arg1 == 8) {
            return 2;
        }
        if (arg1 >= 25) {
            return arg1 - 16;
        }
        if (arg1 < 17) {
            return arg1;
        }
        return arg1 - 14;
    case MAPUI_AREA_SEWER_UPPER:
        if (arg1 >= 9) {
            return arg1 - 3;
        }
        return arg1 - 2;
    case MAPUI_AREA_SEWER_MID:
        if (arg1 == 9) {
            return 4;
        }
        if (arg1 == 11) {
            return 5;
        }
        return arg1;
    case MAPUI_AREA_SEWER_LOWER:
        if (arg1 < 2) {
            return arg1;
        }
        if (arg1 < 6) {
            return arg1 - 1;
        }
        if (arg1 < 9) {
            return arg1 - 2;
        }
        if (arg1 < 11) {
            return arg1 - 3;
        }
        if (arg1 >= 17) {
            return arg1;
        }
    case MAPUI_AREA_STREET_B:
        return arg1 - 4;
    case MAPUI_AREA_FACTORY_1F:
        if (arg1 == 8) {
            return 3;
        }
        return arg1;
    case MAPUI_AREA_FACTORY_B1:
        return arg1 - 3;
    case MAPUI_AREA_FACTORY_B2:
        if (arg1 == 3) {
            return 0;
        }
        return arg1 - 5;
    case MAPUI_AREA_FACTORY_LIFT:
        return arg1 != 9;
    case MAPUI_AREA_LAB_B4:
        return arg1;
    case MAPUI_AREA_LAB_B4_SHAFT:
    case MAPUI_AREA_LAB_B4_POWER:
        return 0;
    case MAPUI_AREA_LAB_B5:
        if (arg1 == 5) {
            return 12;
        }
        if (arg1 == 1) {
            return 11;
        }
        if (arg1 == 17) {
            return 2;
        }
        return arg1 - 6;
    case MAPUI_AREA_LAB_B6:
        if (arg1 == 14) {
            return 6;
        }
        return arg1 - 18;
    case MAPUI_AREA_TRAIN_PLATFORM:
        return arg1;
    case MAPUI_AREA_TRAIN_CAR:
        return arg1 != 3;
    }
    return 0;
}

void mapui_handle_quick_map_input(void) {
    extern void prim_load_rom_tex(void *, void *, u32, s32);
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern s32 bitflag_test(void *, u32);
    extern u32 g_arena_asset_work_buf;
    extern MapUiQuickInputGameState g_game_state;
    extern s32 g_map_visited_area_flags;
    extern MapUiQuickInputWork g_stat_work;
    extern MapUiQuickFloorDesc g_mapui_floor_desc_tbl[];

    MapUiQuickInputWork *bf = &g_stat_work;
    MapUiQuickInputGameState *g = &g_game_state;

    switch (bf->substate) {
        case MAPUI_QUICK_BROWSE: {
            u32 prev = bf->area_idx;
            if (bf->blink_dir != 0) {
                if (bf->blink_val < 10) {
                    bf->blink_dir = 0;
                }
                bf->blink_val -= 4;
            } else {
                if (bf->blink_val >= 81) {
                    bf->blink_dir = 1;
                }
                bf->blink_val += 4;
            }
            if (g_game_state.game_flags < 0 && bf->area_idx >= 2) {
                if (g->pad_repeat & 0x1000) {
                    if (k_mapui_floor_up_lut[bf->area_idx] >= 2 &&
                        bitflag_test(&g_map_visited_area_flags, k_mapui_floor_up_lut[bf->area_idx]) != 0) {
                        bf->area_idx = k_mapui_floor_up_lut[bf->area_idx];
                    }
                }
                if (g->pad_repeat & 0x4000) {
                    if (k_mapui_floor_down_lut[bf->area_idx] >= 2 &&
                        bitflag_test(&g_map_visited_area_flags, k_mapui_floor_down_lut[bf->area_idx]) != 0) {
                        bf->area_idx = k_mapui_floor_down_lut[bf->area_idx];
                    }
                }
                if (prev != bf->area_idx) {
                    bf->substate = 1;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                    break;
                }
            }
            if (g_game_state.pad_trigger & 0x4000) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                bf->submode = 0;
            } else if (g->pad_trigger & 0x6000) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                bf->submode = 0;
            }
            break;
        }
        case MAPUI_QUICK_RELOAD_FLOOR: {
            RECT r;
            prim_load_rom_tex(
                (void *)((g_arena_asset_work_buf + 0x44807) & ~7),
                &g_mapui_floor_bg_tex,
                k_mapui_floor_bg_tex_ids[g_mapui_floor_desc_tbl[bf->area_idx].bg_tex_idx],
                1
            );
            r.x = 448;
            r.y = 256;
            r.w = 64;
            r.h = 256;
            mapui_init_floor_sprites();
            bf->blink_dir = 0;
            bf->blink_val = 4;
            bf->substate = 0;
            break;
        }
    }
}

void mapui_open_quick_map(void) {
    extern void prim_load_rom_tex(u32, void *, u32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void statdraw_render_bg_tile_grid(void);
    extern u32 g_arena_asset_work_buf;
    extern MapUiQuickOpenGameState g_game_state;
    extern MapUiQuickOpenWork g_stat_work;
    extern MapUiQuickOpenFloorDesc g_mapui_floor_desc_tbl[];

    MapUiQuickOpenWork *p = &g_stat_work;
    RECT r;
    u32 idx;

    p->mode = 1;
    p->submode = 2;
    p->area_idx = mapui_room_to_area_index(g_game_state.stage_no, g_game_state.room_no);
    idx = k_mapui_floor_bg_tex_ids[g_mapui_floor_desc_tbl[p->area_idx].bg_tex_idx];
    prim_load_rom_tex((g_arena_asset_work_buf + 0x44807) & ~7, &g_mapui_floor_bg_tex, idx, 1);
    r.x = 0x1C0;
    r.y = 0x100;
    r.w = 0x40;
    r.h = 0x100;
    p->scroll_x = 0;
    p->scroll_y = 0;
    mapui_init_floor_sprites();
    fade_start_channel(0x200, -0x1800, 7, 1);
    do {
        task_sleep(1);
        statdraw_render_bg_tile_grid();
        mapui_draw_current_floor();
    } while (fade_is_channel_done(0) == 0);
    sndmgr_queue_sfx_3d(0x04090000, 0);
}

void mapui_update_quick_map(void) {
    extern void statdraw_render_bg_tile_grid(void);

    extern MapUiQuickUpdateWork g_stat_work;

    k_mapui_quick_map_handlers[g_stat_work.submode]();
    statdraw_render_bg_tile_grid();
    if (g_stat_work.substate == 0) {
        mapui_draw_current_floor();
    }
}

void mapui_draw_highlight_floor(void) {
    extern MapUiHighlightGameStateHi g_game_state_hi;
    extern u32 g_map_visited_room_flags[];
    extern u32 g_map_special_icon_flags[];
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern void prim_set_uv0(void *, u8, s32);
    extern void prim_set_xy0(void *, u16, u16);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern s32 bitflag_test(void *, u32);

    extern u8 *g_arena_asset_work_buf;
    extern MapUiHighlightGameState g_game_state;
    extern MapUiHighlightWork g_stat_work;
    extern MapUiHighlightFloorDesc g_mapui_floor_desc_tbl[];

    MapUiHighlightSprt *spr = (MapUiHighlightSprt *)(g_arena_asset_work_buf + 0x40800);
    MapUiHighlightWork *m = &g_stat_work;
    s16 col = 0x40;
    s32 sp10;
    MapUiHighlightRoomEntry *tbl;
    s32 i, x, y;
    u32 *p98;

    if (m->blink_dir != 0) {
        if (m->blink_val < 10) {
            sndmgr_queue_sfx_3d(0x022B0000, 0);
            m->blink_dir = 0;
        }
        m->blink_val -= 4;
    } else {
        if (m->blink_val >= 0x51) {
            m->blink_dir = 1;
        }
        m->blink_val += 4;
    }

    spr = (MapUiHighlightSprt *)((u8 *)spr + 0x78);
    i = 2;
    y = 0x1A;
    x = 0x1EA;
    sp10 = mapui_room_to_floor_slot(m->area_idx, k_mapui_highlight_room_lut[m->objective_idx]);
    tbl = g_mapui_floor_desc_tbl[m->area_idx].entries;
    do {
        y -= 5;
        x -= 0xF0;
        i--;
        prim_set_xy0(spr, x, y);
        g_game_state_hi.dl_cursor = prim_draw_sprt(g_game_state_hi.dl_cursor, spr, 0, 0);
        spr++;
    } while (i != 0);

    i = g_mapui_floor_desc_tbl[m->area_idx].count;
    p98 = g_map_visited_room_flags;
    do {
        i--;
        prim_set_xy0(spr, tbl[i].pos_x + m->scroll_x, tbl[i].pos_y + m->scroll_y);
        if (((u32)spr << 2) & 2U) { g_game_state_hi.dl_cursor = 0; }
        if (m->area_idx == 2 && i == 0xE) {
            if (g_game_state.room_no == i) {
                if (bitflag_test(g_map_special_icon_flags, 8) != 0) {
                    if (bitflag_test(g_map_special_icon_flags, 0xC) != 0) {
                        prim_set_uv0(spr, tbl[0xE].uv_x, 0x50);
                        col = 0x120;
                    } else {
                        prim_set_uv0(spr, tbl[0xE].uv_x, 0x98);
                        col = 0x1A0;
                    }
                }
                if (bitflag_test(g_map_special_icon_flags, 9) != 0) {
                    if (bitflag_test(g_map_special_icon_flags, 0xB) != 0) {
                        prim_set_uv0(spr, tbl[i].uv_x, 0x98);
                        col = 0x120;
                    } else {
                        prim_set_uv0(spr, tbl[i].uv_x, 0x50);
                        col = 0x1A0;
                    }
                }
                goto draw;
            }
            if (bitflag_test(p98, 0x2C) != 0) {
                if (bitflag_test(g_map_special_icon_flags, 0xB) != 0) {
                    prim_set_uv0(spr, tbl[0xE].uv_x, 0x98);
                    col = 0x180;
                    if (bitflag_test(g_map_special_icon_flags, 0xC) != 0) {
                        col = 0x80;
                    }
                } else {
                    prim_set_uv0(spr, tbl[0xE].uv_x, 0x50);
                    col = 0x20;
                    if (bitflag_test(g_map_special_icon_flags, 0xC) != 0) {
                        col = 0x180;
                    }
                }
                goto draw;
            }
        } else {
            if (bitflag_test(g_map_special_icon_flags, tbl[i].special_bit) != 0) {
                col = 0x120;
            } else {
                col = 0x80;
            }
            if (i == sp10) {
                if (m->blink_dir != 0) {
                    if (bitflag_test(g_map_special_icon_flags, tbl[i].special_bit) != 0) {
                        col = 0xC0;
                    } else {
                        col = 0x20;
                    }
                    goto draw;
                }
                col += 0x20;
                goto draw;
            }
            if (bitflag_test(&g_map_special_icon_flags[1], g_mapui_floor_desc_tbl[m->area_idx].flag) != 0) {
                if (bitflag_test(&g_map_special_icon_flags[-5], tbl[i].visited_bit) == 0) {
                    u8 mask;
                    if (g_game_state_hi.player_char_id & 1) {
                        mask = tbl[i].claire_mask;
                    } else {
                        mask = tbl[i].leon_mask;
                    }
                    if (((mask & 1) == 0 || (g_game_state_hi.event_flags & 0x40000000)) &&
                        ((mask & 2) == 0 || !(g_game_state_hi.event_flags & 0x40000000))) {
                        if (bitflag_test(g_map_special_icon_flags, tbl[i].special_bit) != 0) {
                            col = 0xC0;
                        } else {
                            col = 0x20;
                        }
                        goto draw;
                    }
                } else {
                    goto draw;
                }
            } else if (bitflag_test(&g_map_special_icon_flags[-5], tbl[i].visited_bit) != 0) {
            draw:
                spr->clut = col;
                g_game_state_hi.dl_cursor = prim_draw_sprt(g_game_state_hi.dl_cursor, spr, 0, 0);
            }
        }
        if (((u32)spr << 1) & 1U) { spr->clut = (s16)(((u32)i ^ 1)); *(s16 *)((u8 *)spr + 10) = 2; *(s16 *)((u8 *)spr + 10) = 3; }
        spr++;
    } while (i != 0);

    if (!(g_game_state.event_flags & 0x02000000)) {
        mapui_draw_item_markers();
    }
}

void mapui_open_objective_map(void) {
    extern void statdraw_render_bg_tile_grid(void);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void prim_load_rom_tex(s32, void *, u32, s32);

    extern s32 g_arena_asset_work_buf;
    extern MapUiObjectiveWork g_stat_work;
    extern MapUiObjectiveFloorDesc g_mapui_floor_desc_tbl[];

    MapUiObjectiveWork *p = &g_stat_work;
    MapUiObjTexRect rect;
    u32 idx;

    p->mode = 1;
    p->blink_dir = 1;
    p->submode = 2;
    p->scroll_x = 0;
    p->scroll_y = 0;
    p->blink_val = 10;
    switch (p->objective_idx) {
    case MAPUI_OBJ_RPD_B1_A:
        p->area_idx = 5;
        break;
    case MAPUI_OBJ_RPD_B1_B:
        p->area_idx = 5;
        break;
    case MAPUI_OBJ_LAB_B5:
        p->area_idx = 16;
        break;
    case MAPUI_OBJ_RPD_2F_A:
    case MAPUI_OBJ_RPD_2F_B:
        p->area_idx = 3;
        break;
    }
    idx = k_mapui_floor_bg_tex_ids[g_mapui_floor_desc_tbl[p->area_idx].bg_tex_idx];
    prim_load_rom_tex((g_arena_asset_work_buf + 0x44807) & ~7, &g_mapui_floor_bg_tex, idx, 1);
    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    mapui_init_floor_sprites();
    fade_start_channel(0x200, -0x1800, 7, 1);
    do {
        task_sleep(1);
        statdraw_render_bg_tile_grid();
        mapui_draw_highlight_floor();
    } while (fade_is_channel_done(0) == 0);
    sndmgr_queue_sfx_3d(0x04090000, 0);
    n64_sched_set_audio_pause(1);
}

void mapui_handle_objective_input(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);

    extern MapUiObjInputGameState g_game_state;

    if ((g_game_state.pad_trigger & 0x6000) != 0) {
        sndmgr_queue_sfx_3d(0x04050000, 0);
        g_stat_work_substate = 0;
    }
}

void mapui_update_objective_map(void) {
    extern void statdraw_render_bg_tile_grid(void);

    k_mapui_objective_map_handlers[g_stat_work_substate]();
    statdraw_render_bg_tile_grid();
    mapui_draw_highlight_floor();
}
