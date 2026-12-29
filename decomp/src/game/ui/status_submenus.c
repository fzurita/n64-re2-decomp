/* game/ui/status_submenus.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Status menu PS1-mapped controller masks (pad_repeat / pad_trigger) */
#define STAT_PAD_UP                   0x1000
#define STAT_PAD_RIGHT                0x2000
#define STAT_PAD_DOWN                 0x4000
#define STAT_PAD_LEFT                 0x8000
#define STAT_PAD_HORIZ                0xA000
#define STAT_TRIG_CONFIRM             0x1000
#define STAT_TRIG_CANCEL              0x2000
#define STAT_TRIG_CONFIRM_OR_CANCEL   0x3000
#define STAT_TRIG_MAP_CLOSE           0x4000
#define STAT_TRIG_EXIT_ANY            0x6000

/* Status / Map UI sound effect IDs */
#define STAT_SFX_CURSOR_MOVE          0x04040000
#define STAT_SFX_CANCEL               0x04050000
#define STAT_SFX_CONFIRM              0x04060000
#define STAT_SFX_ERROR                0x04070000
#define STAT_SFX_PAGE_TURN            0x04080000
#define STAT_SFX_MAP_OPEN             0x04090000
#define STAT_SFX_BINDER_SPIN          0x040A0000
#define STAT_SFX_MAP_PING             0x022B0000

/* Arena asset work buffer offsets & strides */
#define STAT_ARENA_WORK_OFS           0x44800
#define STAT_ARENA_WORK_ALIGN7_OFS    0x44807
#define STAT_ARENA_FILE_TEX_END_OFS   0x53E18
#define STAT_ARENA_MAP_FLOOR_SPR_OFS  0x40800
#define STAT_ARENA_MAP_MARKER_TEX_OFS 0x4D007
#define STAT_ARENA_MAP_MARKER_BASE_A  0x3BB64
#define STAT_ARENA_MAP_MARKER_BASE_B  0x3C004
#define STAT_ARENA_MAP_MARKER_SPR_OFS 0x0A64
#define STAT_ICON_TILE_STRIDE         0x04B0

/* ROM archive entry IDs & VRAM texture page IDs */
#define STAT_ARC_MIX_ICON_SHEET       0x14D6
#define STAT_ARC_MAP_MARKER_ICONS     0x15C3
#define STAT_ARC_FILE_TAG_MDL         0x1F5A
#define STAT_ARC_FILE_BINDER_MDL      0x1F5E
#define STAT_VRAM_TPAGE_EXAMINE       0x0817
#define STAT_VRAM_TPAGE_FILE_END      0x0917

/* Combine / Examine / File UI layout, dialogue & item IDs */
#define STAT_MSG_BOX_POS              0x00AF0010
#define STAT_MSG_BOX_FLAGS            0xE400
#define STAT_MSG_ID_CONFIRM_COMBINE   11
#define STAT_ITEM_NAME_X              16
#define STAT_ITEM_NAME_Y              175
#define STAT_FILE_NAME_Y              203
#define STAT_ITEM_WEAPON_LIMIT        20
#define STAT_ITEM_GRENADE_AMMO_OFS    15
#define STAT_ITEM_ROUNDS_SRC_A        0x24
#define STAT_ITEM_ROUNDS_SRC_B        0x25
#define STAT_ITEM_ROUNDS_DST_A        0x19
#define STAT_ITEM_ROUNDS_DST_B        0x1A
#define STAT_EXAMINE_MSG_BASE         16
#define STAT_EXAMINE_PHOTO_START_X    258
#define STAT_EXAMINE_FRAME_STEP_X     12
#define STAT_EXAMINE_PHOTO_STEP_X     15
#define STAT_INV_SPECIAL_SLOT         10
#define STAT_COMBINE_MERGE_FRAMES     10

/* File browser 3D carousel & reader parameters */
#define STAT_FILE_MODEL_GROUP_STRIDE  2720
#define STAT_FILE_BINDER_SLOT_STRIDE  10
#define STAT_FILE_EX_BINDER_SLOTS     16
#define STAT_FILE_ENTER_EXIT_FRAMES   12
#define STAT_FILE_EXIT_DONE_STEP      13
#define STAT_FILE_SPIN_FRAMES         10
#define STAT_FILE_BINDER_ANIM_FRAMES  11
#define STAT_FILE_READER_ENTER_FRAMES 14
#define STAT_FILE_READER_EXIT_FRAMES  13
#define STAT_FILE_PAGE_SLIDE_FRAMES   11
#define STAT_FILE_BLINK_VAL_MAX       51
#define STAT_BLINK_VAL_MIN            10
#define STAT_REGALLOC_HINT_A          288
#define STAT_REGALLOC_HINT_B          292
#define STAT_REGALLOC_HINT_C          296
#define STAT_REGALLOC_HINT_D          300
#define STAT_REGALLOC_HINT_E          304
#define STAT_REGALLOC_HINT_F          308
#define STAT_REGALLOC_HINT_G          312
#define STAT_REGALLOC_HINT_H          316
#define STAT_REGALLOC_HINT_I          320
#define STAT_REGALLOC_HINT_J          324
#define STAT_REGALLOC_HINT_K          328
#define STAT_REGALLOC_HINT_L          332
#define STAT_REGALLOC_HINT_M          336
#define STAT_FILE_TINT_NEUTRAL        0x00808080
#define STAT_FILE_TAG_SEL_R           0xB0
#define STAT_FILE_TAG_SEL_G           0xC8
#define STAT_FILE_TAG_SEL_B           0x78
#define STAT_FILE_PHOTO_INIT_X        286
#define STAT_FILE_EXIT_PANEL_Y_STEP   14
#define STAT_FILE_EXIT_PHOTO_X_STEP   13
#define STAT_FILE_SPIN_ANGLE_STEP     16
#define STAT_FILE_OPEN_ANGLE_BASE     20
#define STAT_FILE_TITLE_BASE_ID       0x68
#define STAT_EX_FILE_TITLE_BASE_ID    0x81
#define STAT_FILE_READER_NEXT_X       312
#define STAT_FILE_READER_PREV_X       (-262)
#define STAT_FILE_BG_CLEAR_RESTORE    13
#define STAT_PANEL_SLIDE_A_X          22
#define STAT_PANEL_SLIDE_B_X          19
#define STAT_PANEL_SLIDE_Y            21
#define STAT_REGALLOC_DUMMY_ADDR      0x0104

/* Map UI layout, colors, CLUTs, flags & coordinate conversion */
#define MAPUI_BG_RECT_X               448
#define MAPUI_BG_RECT_Y               256
#define MAPUI_BG_RECT_W               64
#define MAPUI_BG_RECT_H               256
#define MAPUI_RGB_BRIGHT              0x80
#define MAPUI_RGB_DIM_MARKER          0x50
#define MAPUI_RGB_DIM_ARROW           0x40
#define MAPUI_MARKER_UV_BANK1_BIT     0x20
#define MAPUI_EVT_SCENARIO_B          0x40000000
#define MAPUI_EVT_HIDE_MARKERS        0x02000000
#define MAPUI_MARKER_TYPE_SCENARIO_B  0x40
#define MAPUI_MARKER_TYPE_SCENARIO_A  0x80
#define MAPUI_ARROW_X                 152
#define MAPUI_ARROW_Y_STEP            194
#define MAPUI_ARROW_Y_BASE            20
#define MAPUI_HEADER_X_STEP           240
#define MAPUI_HEADER_X_BASE           10
#define MAPUI_HEADER_Y_BASE           16
#define MAPUI_HL_HEADER_START_X       490
#define MAPUI_HL_HEADER_START_Y       26
#define MAPUI_CLUT_UNVISITED          0x0020
#define MAPUI_CLUT_ACTIVE_STEP        0x0020
#define MAPUI_CLUT_DEFAULT            0x0040
#define MAPUI_CLUT_VISITED            0x0080
#define MAPUI_CLUT_RPD_CUR_ALT        0x00A0
#define MAPUI_CLUT_SPECIAL_DIM        0x00C0
#define MAPUI_CLUT_SPECIAL_VISITED    0x0120
#define MAPUI_CLUT_HL_RPD_BLINK       0x0180
#define MAPUI_CLUT_HL_RPD_ALT         0x01A0
#define MAPUI_RPD_SHUTTER_SLOT        14
#define MAPUI_RPD_SHUTTER_UV_A        0x50
#define MAPUI_RPD_SHUTTER_UV_B        0x98
#define MAPUI_RPD_SHUTTER_VIS_BIT     0x2C
#define MAPUI_FLAG_ARRAY_STRIDE       0x18
#define MAPUI_SPEC_BIT_SHUTTER_A      8
#define MAPUI_SPEC_BIT_SHUTTER_B      9
#define MAPUI_SPEC_BIT_SHUTTER_C      11
#define MAPUI_SPEC_BIT_SHUTTER_D      12
#define MAPUI_PL_POS_ORIGIN_OFS       28000
#define MAPUI_PL_POS_SCALE_DIV        450
#define MAPUI_PL_BLINK_RGB_BASE       40
#define MAPUI_BLINK_VAL_MAX           81
#define MAPUI_COMMON_FLG_FACTORY_B1   0x62
#define MAPUI_COMMON_FLG_FACTORY_LIFT 0x63
#define MAPUI_COMMON_FLG_TRAIN_CAR    0x89
#define MAPUI_COMMON_FLG_LAB_DESCENT  0xBE
#define MAPUI_PREV_ROOM_LAB_B4        0x0602
#define MAPUI_FADE_IN_START           0x0200
#define MAPUI_FADE_IN_STEP            (-0x1800)

/* Map stage room boundary constants */
#define MAPUI_STG1_ROOM_BELL_A        0x11
#define MAPUI_STG1_ROOM_CLOCK         0x12
#define MAPUI_STG1_ROOM_RPD2F_END     0x16
#define MAPUI_STG1_ROOM_BELL_B        0x17
#define MAPUI_STG2_ROOM_B1_START      0x11
#define MAPUI_STG2_ROOM_CHIEF_2F      0x1B
#define MAPUI_STG6_ROOM_SHAFT_EXIT    0x0E
#define MAPUI_STG6_ROOM_B5_END        0x12
#define MAPUI_PANEL_ANIM_FRAMES       13
#define MAPUI_ITEM_MARKER_COUNT       14
#define MAPUI_PL_ARROW_SPR_SIZE       12
#define MAPUI_FLOOR_ARROW_SPR_W       14
#define MAPUI_FLOOR_ARROW_SPR_H       12
#define MAPUI_SEWER_ROOM_MID_11       11
#define MAPUI_STREET_A_SPLIT_ROOM     24
#define MAPUI_STREET_A_HI_OFS         20
#define MAPUI_RPD_1F_ROOM_22          22
#define MAPUI_RPD_1F_SLOT_17          17
#define MAPUI_RPD_2F_CHIEF_SLOT       14
#define MAPUI_RPD_2F_SKIP_ROOM        18
#define MAPUI_RPD_3F_BASE_ROOM        16
#define MAPUI_RPD_B1_HI_SPLIT         25
#define MAPUI_RPD_B1_HI_OFS           16
#define MAPUI_RPD_B1_MID_OFS          14
#define MAPUI_SEWER_LOWER_DIRECT_MIN  17
#define MAPUI_LAB_B5_SLOT_POWER       12
#define MAPUI_LAB_B5_SLOT_LIFT        11
#define MAPUI_LAB_B5_ROOM_17          17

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
    s32 tint_rgb;
    F5_PTR_CELL(Matrix32) parent_mtx;
    u8 pad64[4];
    u8 tex_work[0x40];
    u32 tex_id;
    u32 tex_clut;
    u8 padB0[4];
    F5_PTR_CELL(u8) model_data;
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
    F5_PTR_CELL(u8) rgba;
} TagMatHdr;
typedef struct {
    u8 pad00[4];
    F5_PTR_CELL(TagMatHdr) mat_hdr;
} TagMeshHdr;
typedef struct {
    u8 pad00[8];
    F5_PTR_CELL(TagMeshHdr) mesh_hdr;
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
    F5_PTR_CELL(void) tex_info;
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
    F5_PTR_CELL(void) tex_info;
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
    F5_PTR_CELL(MapUiRoomUvEntry) ptr;
    u8 cnt;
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
    F5_PTR_CELL(MapUiRoomEntry) ptr;
    u8 count;
    u8 map_flag_bit;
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
    F5_PTR_CELL(MapUiHighlightRoomEntry) entries;
    u8 count;
    u8 flag;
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
extern F5_PTR_CELL(TagObj) g_stat_file_tag_selected_mdl;
extern F5_PTR_CELL(TagObj) g_stat_file_tag_unselected_mdl;
extern u32 k_stat_file_binder_tex_ids[4];
extern u8 k_stat_file_page_slide_steps[];
extern s32 g_stat_file_saved_cam_eye;
extern s32 g_stat_file_saved_cam_target;
extern u8 g_stat_file_is_ex_mode;
extern PageEntry g_stat_file_meta_tbl[];
extern PageEntry k_stat_ex_file_meta_tbl[];
extern F5_PTR_CELL(u8) g_stat_file_heap_cursor;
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
typedef void (*k_mapui_quick_map_handlers_PcFn)(void);
extern F5_FPTR_CELL(k_mapui_quick_map_handlers_PcFn) k_mapui_quick_map_handlers[];
extern u8 k_mapui_highlight_room_lut[];
extern u8 g_stat_work_substate;
typedef void (*k_mapui_objective_map_handlers_PcFn)(void);
extern F5_FPTR_CELL(k_mapui_objective_map_handlers_PcFn) k_mapui_objective_map_handlers[];

extern s32 msg_open_dialogue(s32, s32, s32, s32);
extern void statcore_draw_item_name(s32, s32, s32, s32);
extern void statcore_set_inv_slot(s32, s32, s32, s32);
extern void statcore_set_inv_slot_qty(s32, s32);
extern u8 statcore_find_combine_recipe(void);
extern s32 statcore_find_or_count_empty(s32);
extern void statmenu_upload_inv_icon(s32, void *);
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
extern void task_exit(void);
extern void prim_reset_rdp_cache(void);
extern void fade_start_channel(s32, s32, s32, s32);
extern s32 fade_is_channel_done(s32);
extern void task_sleep(s32);
extern s32 bitflag_test(void *, u32);
extern void camutil_vram_sync_noop(void);
extern void *prim_draw_sprt(void *, void *, s32, s32);
extern void *prim_load_rom_tex(void *, void *, u32, s32);
extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
extern void prim_set_semi_trans_ft4(void *, s32);
extern void prim_set_sprt_wh(void *, u16, u16);
extern void prim_set_uv0(void *, s32, s32);
extern void prim_set_xy0(void *, u16, u16);
extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern void sndmgr_queue_sfx_3d(s32, s32 *);
extern void statdraw_render_bg_tile_grid(void);
extern F5_PTR_CELL(u8) g_arena_asset_work_buf;
extern u8 g_game_state[];
extern u8 g_game_state_hi[];
extern u8 g_map_owned_flags[];
extern u8 g_map_special_icon_flags[];
extern u8 g_map_visited_area_flags[];
extern u8 g_map_visited_room_flags[];
extern u8 g_mapui_floor_desc_tbl[];
extern u8 g_msg_work[];
extern u8 g_stat_item_attr_tbl[];
extern u8 g_stat_work[];
void statsub_step_file_cursor(s32 move_up);
void mapui_init_floor_sprites(void);
void mapui_draw_current_floor(void);
s32 mapui_room_to_area_index(u32 stage_no, u32 room_no);
s32 mapui_room_to_floor_slot(u32 area_idx, u32 room_no);

void statsub_handle_combine_item(void) {

    StatCombineMenuWork *m = ((StatCombineMenuWork *)g_stat_work);
    StatCombineGameState *sys = ((StatCombineGameState *)g_game_state);
    u32 id_c = sys->items[m->src_slot].id;
    u32 id_d = sys->items[m->dst_slot].id;
    u32 sum = sys->items[m->src_slot].num + sys->items[m->dst_slot].num;
    s32 prev;
    u8 tmp;

    m->idle_flag = 0;
    switch (m->combine_phase) {
    case STAT_COMBINE_SELECT_TARGET:
        prev = m->dst_slot;
        if (((StatCombineGameState *)g_game_state)->game_flags < 0) {
            if ((sys->pad_repeat & STAT_PAD_RIGHT) && (m->dst_slot < sys->inv_capacity - 1)) {
                if (sys->items[m->dst_slot].size == 1) {
                    m->dst_slot++;
                }
                m->dst_slot++;
            }
            if (sys->pad_repeat & STAT_PAD_LEFT) {
                if ((m->dst_slot != 0) && (m->dst_slot != STAT_INV_SPECIAL_SLOT)) {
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
            if (sys->pad_repeat & STAT_PAD_DOWN) {
                if (m->dst_slot < sys->inv_capacity - 2) {
                    m->dst_slot += 2;
                } else if (m->dst_slot == STAT_INV_SPECIAL_SLOT) {
                    m->dst_slot = 1;
                }
            }
            if (sys->pad_repeat & STAT_PAD_UP) {
                if (m->dst_slot != STAT_INV_SPECIAL_SLOT) {
                    if (m->dst_slot >= 2) {
                        m->dst_slot -= 2;
                    } else {
                        m->dst_slot = STAT_INV_SPECIAL_SLOT;
                    }
                }
            }
            if (prev != m->dst_slot) {
                sndmgr_queue_sfx_3d(STAT_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (sys->pad_trigger & STAT_TRIG_CONFIRM) {
            m->combine_phase = statcore_find_combine_recipe();
            if (m->combine_phase != 0) {
                sndmgr_queue_sfx_3d(STAT_SFX_CONFIRM, NULL);
            } else {
                sndmgr_queue_sfx_3d(STAT_SFX_ERROR, NULL);
            }
        } else if (sys->pad_trigger & STAT_TRIG_CANCEL) {
            sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
            m->substate = 1;
            m->step = 0;
            m->combine_phase = 0;
        }
        statdraw_render_combine_cursor(sys->items[m->dst_slot].size);
        statcore_draw_item_name(STAT_ITEM_NAME_X, STAT_ITEM_NAME_Y, 2, sys->items[m->dst_slot].id);
        break;
    case STAT_COMBINE_ANIM_MERGE:
        if (m->anim_timer++ < STAT_COMBINE_MERGE_FRAMES) {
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
            msg_open_dialogue(STAT_MSG_BOX_POS, STAT_MSG_BOX_FLAGS, 2, 0);
            break;
        }
        if (!(((StatCombineMsgWork *)g_msg_work)->msg_flags & S8_SIGN_BIT)) {
            m->anim_timer = 0;
            m->combine_phase = 0;
            m->step = 0;
            m->substate = 0;
        }
        break;
    case STAT_COMBINE_RECIPE_CRAFT:
        rom_archive_load_entry(STAT_ARC_MIX_ICON_SHEET, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS, 0, &k_tag_mix_itp);
        statmenu_upload_inv_icon((m->src_slot / 2) + m->src_slot, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS + (m->result_icon_idx * STAT_ICON_TILE_STRIDE));
        sys->items[m->src_slot].id = m->result_item_id;
        sys->items[m->src_slot].num = ((StatCombineItemAttr *)g_stat_item_attr_tbl)[m->result_item_id].max;
        if (m->src_slot == m->equipped_slot) {
            m->equipped_item_id = m->result_item_id;
        }
        if (m->dst_slot == m->equipped_slot) {
            m->equipped_slot = m->src_slot;
            m->equipped_item_id = m->result_item_id;
        }
        statcore_set_inv_slot(m->dst_slot, 0, 0, 0);
        statmenu_clear_inv_icon_tile((m->dst_slot / 2) + m->dst_slot);
        m->combine_phase = STAT_COMBINE_ANIM_MERGE;
        m->swap_target_flag = 0;
        m->anim_timer = 0;
        statmenu_calc_combine_cursor_step(0);
        break;
    case STAT_COMBINE_RELOAD_SRC:
        if (sys->items[m->src_slot].num == ((StatCombineItemAttr *)g_stat_item_attr_tbl)[id_c].max && sys->items[m->src_slot].id < STAT_ITEM_WEAPON_LIMIT) {
            m->combine_phase = STAT_COMBINE_MSG_FULL;
            m->anim_timer = 0;
            break;
        }
        if (sys->items[m->src_slot].id == WPN_SMG && sys->items[m->src_slot].num == BYTE_MASK) {
            m->combine_phase = STAT_COMBINE_MSG_FULL;
            m->anim_timer = 0;
            break;
        }
        if (((StatCombineItemAttr *)g_stat_item_attr_tbl)[id_c].max >= sum) {
            statcore_set_inv_slot_qty(m->src_slot, sum);
            statcore_set_inv_slot(m->dst_slot, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->dst_slot / 2) + m->dst_slot);
        } else {
            statcore_set_inv_slot_qty(m->src_slot, ((StatCombineItemAttr *)g_stat_item_attr_tbl)[id_c].max);
            sys->items[m->dst_slot].num = sum - ((StatCombineItemAttr *)g_stat_item_attr_tbl)[id_c].max;
        }
        m->combine_phase = STAT_COMBINE_ANIM_MERGE;
        m->swap_target_flag = 0;
        m->anim_timer = 0;
        statmenu_calc_combine_cursor_step(0);
        break;
    case STAT_COMBINE_RELOAD_DST:
        if (sys->items[m->dst_slot].num == ((StatCombineItemAttr *)g_stat_item_attr_tbl)[id_d].max && sys->items[m->dst_slot].id < STAT_ITEM_WEAPON_LIMIT) {
            m->combine_phase = STAT_COMBINE_MSG_FULL;
            m->anim_timer = 0;
            break;
        }
        if (sys->items[m->dst_slot].id == WPN_SMG && sys->items[m->dst_slot].num == BYTE_MASK) {
            m->combine_phase = STAT_COMBINE_MSG_FULL;
            m->anim_timer = 0;
            break;
        }
        if (((StatCombineItemAttr *)g_stat_item_attr_tbl)[id_d].max >= sum) {
            statcore_set_inv_slot_qty(m->dst_slot, sum);
            statcore_set_inv_slot(m->src_slot, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->src_slot / 2) + m->src_slot);
        } else {
            statcore_set_inv_slot_qty(m->dst_slot, ((StatCombineItemAttr *)g_stat_item_attr_tbl)[id_d].max);
            sys->items[m->src_slot].num = sum - ((StatCombineItemAttr *)g_stat_item_attr_tbl)[id_d].max;
        }
        m->combine_phase = STAT_COMBINE_ANIM_MERGE;
        m->anim_timer = 0;
        m->swap_target_flag = 1;
        statmenu_calc_combine_cursor_step(1);
        break;
    case STAT_COMBINE_SWAP_AMMO_SRC:
        rom_archive_load_entry(STAT_ARC_MIX_ICON_SHEET, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS, 0, &k_tag_mix_itp);
        tmp = sys->items[m->src_slot].id;
        sys->items[m->src_slot].id = sys->items[m->dst_slot].id - STAT_ITEM_GRENADE_AMMO_OFS;
        if (m->equipped_slot == m->src_slot) {
            m->equipped_item_id = sys->items[m->src_slot].id;
        }
        sys->items[m->dst_slot].id = tmp + STAT_ITEM_GRENADE_AMMO_OFS;
        tmp = sys->items[m->src_slot].num;
        sys->items[m->src_slot].num = sys->items[m->dst_slot].num;
        sys->items[m->dst_slot].num = tmp;
        if (sys->items[m->dst_slot].num != 0) {
            statmenu_upload_inv_icon((m->dst_slot / 2) + m->dst_slot, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS + (m->result_icon_idx * STAT_ICON_TILE_STRIDE));
        } else {
            statcore_set_inv_slot(m->dst_slot, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->dst_slot / 2) + m->dst_slot);
        }
        m->combine_phase = STAT_COMBINE_ANIM_MERGE;
        m->swap_target_flag = 0;
        m->anim_timer = 0;
        statmenu_calc_combine_cursor_step(0);
        break;
    case STAT_COMBINE_SWAP_AMMO_DST:
        rom_archive_load_entry(STAT_ARC_MIX_ICON_SHEET, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS, 0, &k_tag_mix_itp);
        statmenu_upload_inv_icon((m->src_slot / 2) + m->src_slot, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS + (m->result_icon_idx * STAT_ICON_TILE_STRIDE));
        tmp = sys->items[m->dst_slot].id;
        sys->items[m->dst_slot].id = sys->items[m->src_slot].id - STAT_ITEM_GRENADE_AMMO_OFS;
        if (m->equipped_slot == m->dst_slot) {
            m->equipped_item_id = sys->items[m->dst_slot].id;
        }
        sys->items[m->src_slot].id = tmp + STAT_ITEM_GRENADE_AMMO_OFS;
        tmp = sys->items[m->src_slot].num;
        sys->items[m->src_slot].num = sys->items[m->dst_slot].num;
        sys->items[m->dst_slot].num = tmp;
        if (sys->items[m->src_slot].num != 0) {
            statmenu_upload_inv_icon((m->src_slot / 2) + m->src_slot, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS + (m->result_icon_idx * STAT_ICON_TILE_STRIDE));
        } else {
            statcore_set_inv_slot(m->src_slot, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->src_slot / 2) + m->src_slot);
        }
        m->combine_phase = STAT_COMBINE_ANIM_MERGE;
        m->swap_target_flag = 0;
        m->anim_timer = 0;
        statmenu_calc_combine_cursor_step(1);
        break;
    case STAT_COMBINE_LOAD_ROUNDS_SRC:
        rom_archive_load_entry(STAT_ARC_MIX_ICON_SHEET, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS, 0, &k_tag_mix_itp);
        if (sys->items[m->dst_slot].id == STAT_ITEM_ROUNDS_SRC_A) {
            tmp = STAT_ITEM_ROUNDS_DST_A;
        }
        if (sys->items[m->dst_slot].id == STAT_ITEM_ROUNDS_SRC_B) {
            tmp = STAT_ITEM_ROUNDS_DST_B;
        }
        if (sys->items[m->src_slot].num < 7) {
            sys->items[m->src_slot].id = tmp;
            statmenu_upload_inv_icon((m->src_slot / 2) + m->src_slot, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS + (m->result_icon_idx * STAT_ICON_TILE_STRIDE));
            statcore_set_inv_slot(m->dst_slot, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->dst_slot / 2) + m->dst_slot);
        } else {
            sys->items[m->src_slot].num -= 6;
            sys->items[m->dst_slot].id = tmp;
            sys->items[m->dst_slot].num = 6;
            statmenu_upload_inv_icon((m->dst_slot / 2) + m->dst_slot, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS + (m->result_icon_idx * STAT_ICON_TILE_STRIDE));
        }
        statmenu_calc_combine_cursor_step(0);
        m->combine_phase = STAT_COMBINE_ANIM_MERGE;
        m->swap_target_flag = 0;
        m->anim_timer = 0;
        break;
    case STAT_COMBINE_LOAD_ROUNDS_DST:
        rom_archive_load_entry(STAT_ARC_MIX_ICON_SHEET, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS, 0, &k_tag_mix_itp);
        if (sys->items[m->src_slot].id == STAT_ITEM_ROUNDS_SRC_A) {
            tmp = STAT_ITEM_ROUNDS_DST_A;
        }
        if (sys->items[m->src_slot].id == STAT_ITEM_ROUNDS_SRC_B) {
            tmp = STAT_ITEM_ROUNDS_DST_B;
        }
        if (sys->items[m->dst_slot].num < 7) {
            sys->items[m->dst_slot].id = tmp;
            statmenu_upload_inv_icon((m->dst_slot / 2) + m->dst_slot, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS + (m->result_icon_idx * STAT_ICON_TILE_STRIDE));
            statcore_set_inv_slot(m->src_slot, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->src_slot / 2) + m->src_slot);
        } else {
            sys->items[m->dst_slot].num -= 6;
            sys->items[m->src_slot].id = tmp;
            sys->items[m->src_slot].num = 6;
            statmenu_upload_inv_icon((m->src_slot / 2) + m->src_slot, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS + (m->result_icon_idx * STAT_ICON_TILE_STRIDE));
        }
        statmenu_calc_combine_cursor_step(0);
        m->combine_phase = STAT_COMBINE_ANIM_MERGE;
        m->swap_target_flag = 0;
        m->anim_timer = 0;
        break;
    case STAT_COMBINE_CONFIRM_DIALOG:
        if (m->anim_timer == 0) {
            msg_open_dialogue(STAT_MSG_BOX_POS, STAT_MSG_BOX_FLAGS, STAT_MSG_ID_CONFIRM_COMBINE, 0);
            m->anim_timer++;
        } else if (!(((StatCombineMsgWork *)g_msg_work)->msg_flags & S8_SIGN_BIT)) {
            if (!(((StatCombineMsgWork *)g_msg_work)->msg_flags & 1)) {
                m->combine_phase = STAT_COMBINE_RECIPE_CRAFT;
            } else {
                m->swap_target_flag = 0;
                m->anim_timer = 0;
                m->combine_phase = STAT_COMBINE_SELECT_TARGET;
            }
        }
        statdraw_render_combine_cursor(sys->items[m->dst_slot].size);
        break;
    }
}

void statsub_handle_check_item(void) {

    StatCheckMenuWork *m = ((StatCheckMenuWork *)g_stat_work);
    s32 item;
    s32 item16;

    item = ((StatCheckGameState *)g_game_state)->items[m->cur_slot].id;
    m->idle_flag = 0;
    item16 = item + STAT_EXAMINE_MSG_BASE;
    switch (m->check_phase) {
    case STAT_CHECK_LOAD_PHOTO:
        prim_load_rom_tex(F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS, &g_stat_examine_photo_tex, k_stat_item_examine_tex_ids[item], 1);
        g_vram_tex_page_id = STAT_VRAM_TPAGE_EXAMINE;
#if defined(__mips__) || defined(_MIPS_SZPTR)
        ((void (*)(void *))camutil_vram_sync_noop)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS);
#else
        camutil_vram_sync_noop();
#endif
        statdraw_init_preview_frame(0);
        statdraw_init_examine_photo(0);
        m->photo_x = STAT_EXAMINE_PHOTO_START_X;
        m->anim_timer = 0;
        m->check_phase++;

    case STAT_CHECK_FRAME_OPEN_A:
        m->frame_x -= STAT_EXAMINE_FRAME_STEP_X;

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
        m->photo_x -= STAT_EXAMINE_PHOTO_STEP_X;
        break;

    case STAT_CHECK_FRAME_ADJUST_A:
        m->photo_x -= STAT_EXAMINE_PHOTO_STEP_X;
        m->frame_x -= STAT_EXAMINE_FRAME_STEP_X;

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
            msg_open_dialogue(STAT_MSG_BOX_POS, STAT_MSG_BOX_FLAGS, item16, 0);
            m->check_phase++;
        }
        break;

    case STAT_CHECK_WAIT_MSG:
        if (!(((StatCheckMsgWork *)g_msg_work)->msg_flags & S8_SIGN_BIT)) {
            sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
            bitflag_set(&g_item_examined_flags, ((StatCheckItemAttr *)g_stat_item_attr_tbl)[item].examine_flag_bit);
            m->check_phase = STAT_CHECK_FRAME_CLOSE_A;
            m->anim_timer = 0;
        }
        break;

    case STAT_CHECK_FRAME_CLOSE_A:
        m->frame_x -= STAT_EXAMINE_FRAME_STEP_X;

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
        m->photo_x += STAT_EXAMINE_PHOTO_STEP_X;
        break;

    case STAT_CHECK_FRAME_RESTORE_A:
        m->photo_x += STAT_EXAMINE_PHOTO_STEP_X;
        m->frame_x -= STAT_EXAMINE_FRAME_STEP_X;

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

    StatFileGameState *g = ((StatFileGameState *)g_game_state);
    s32 r = row * 8;
    return g->file_slots[r + col];
}

static inline u8 get_file_slot_first(s8 row) {

    StatFileGameState *g = ((StatFileGameState *)g_game_state);
    s32 r = row * 8;
    u8 ret = g->file_slots[r];
    if (ret == INVALID_IDX_U8) { if (((u32)row << 1) & 1U) return 0; }
    return ret;
}

static inline u8 has_ex_file(FileMenuWork *work) {

    u8 ret = 0;
    if (((StatFileGameState *)g_game_state)->ex_file_count != INVALID_IDX_U8) {
        if (work->file_idx < ((StatFileGameState *)g_game_state)->ex_file_count) {
            if ((F5_PTR_ADDR(work) << 1) & 1U) ret = 2;
            ret = 1;
        }
    }
    return ret;
}

void statsub_handle_file_browser(void) {

    FileMenuWork *work = ((FileMenuWork *)g_stat_work);
    StatFileGameState *pad = ((StatFileGameState *)g_game_state);

    work->idle_flag = 0;
    switch (work->substate) {
    case STAT_FILE_INIT:
        {
            u8 *buf;
            s32 i;
            s32 j;
            u8 v;

            n64_sched_set_audio_pause(0);
            t64rq_unregister_tex_range(F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS, F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_FILE_TEX_END_OFS, 0);
            { u8 *p = F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS; F5_PTR_SET(g_stat_file_heap_cursor, u8, F5_PTR(u8, (F5_PTR_ADDR(p) + 7) & ~7)); buf = F5_PTR_GET(g_stat_file_heap_cursor, u8); }
            F5_PTR_SET(g_stat_file_heap_cursor, u8, F5_PTR(u8, (F5_PTR_ADDR(F5_PTR_GET(g_stat_file_heap_cursor, u8)) + rom_archive_load_entry(STAT_ARC_FILE_BINDER_MDL, buf, 0, "FILEM") + 7) & ~7));
            mdlutil_fixup_model_ptrs(buf);

            {
                u32 base = F5_PTR_ADDR(g_stat_file_binder_slots); u32 base4 = base + 4;
                i = 4;
                do {
                    ModelSlot *p;
                    i--;
                    p = F5_PTR(ModelSlot, i * STAT_FILE_MODEL_GROUP_STRIDE + base);
                    p->anim_frame = -1;
                    F5_PTR_SET(p->model_data, u8, buf);
                    p->tint_rgb = STAT_FILE_TINT_NEUTRAL;
                    p->rot_y = ANGLE_270;
                    F5_PTR_SET(p->parent_mtx, Matrix32, &k_gte_identity_mtx);
                    p->mat.m[5] = 0;
                    p->scale_x = 0;
                    p->mat.m[6] = 0;
                    p->scale_y = 0;
                    p->mat.m[7] = 0;
                    p->scale_z = 0;
                    p->rot_x = 0;
                    p->rot_z = 0;
                    p->mat = k_gte_identity_mtx;
                    F5_PTR_SET(g_stat_file_heap_cursor, u8, t64rq_load_texture_set(F5_PTR_GET(g_stat_file_heap_cursor, u8), &p->tex_id, &p->tex_clut, k_stat_file_binder_tex_ids[i], p->tex_work));
                    j = (i == 3) ? STAT_FILE_EX_BINDER_SLOTS : 8;
                    do {
                        j--;
                        p = &g_stat_file_item_slots[i * STAT_FILE_BINDER_SLOT_STRIDE + j];
                        p->anim_frame = -1;
                        p->tint_rgb = STAT_FILE_TINT_NEUTRAL;
                        p->mat.m[5] = 0;
                        p->scale_x = 0;
                        p->rot_x = 0;
                        p->mat.m[6] = 0;
                        p->scale_y = 0;
                        p->rot_y = 0;
                        p->mat.m[7] = 0;
                        p->scale_z = 0;
                        p->rot_z = 0;
                        F5_PTR_SET(p->parent_mtx, Matrix32, F5_PTR(Matrix32, base4 + i * STAT_FILE_MODEL_GROUP_STRIDE));
                        p->mat = k_gte_identity_mtx;
                    } while (j != 0);
                    if ((F5_PTR_ADDR(p) << 1) & 1U) { *(u32 *)STAT_REGALLOC_DUMMY_ADDR = base; F5_PTR_STORE(STAT_REGALLOC_HINT_A, u32, &k_stat_file_binder_tex_ids[i]); F5_PTR_STORE(STAT_REGALLOC_HINT_B, u32, &k_stat_file_binder_tex_ids[i]); F5_PTR_STORE(STAT_REGALLOC_HINT_C, u32, &k_stat_file_binder_tex_ids[i]); F5_PTR_STORE(STAT_REGALLOC_HINT_D, u32, &k_stat_file_binder_tex_ids[i]); *(s32 *)STAT_REGALLOC_HINT_E = i * STAT_FILE_BINDER_SLOT_STRIDE; *(s32 *)STAT_REGALLOC_HINT_F = i * STAT_FILE_MODEL_GROUP_STRIDE; F5_PTR_STORE(STAT_REGALLOC_HINT_G, u8, F5_PTR(u8, base4 + i * STAT_FILE_MODEL_GROUP_STRIDE)); F5_PTR_STORE(STAT_REGALLOC_HINT_H, u8, F5_PTR(u8, base4 + i * STAT_FILE_MODEL_GROUP_STRIDE)); F5_PTR_STORE(STAT_REGALLOC_HINT_I, u8, F5_PTR(u8, base4 + i * STAT_FILE_MODEL_GROUP_STRIDE)); *(s32 *)STAT_REGALLOC_HINT_J = i; *(s32 *)STAT_REGALLOC_HINT_K = i; F5_PTR_STORE(STAT_REGALLOC_HINT_L, u8, buf); F5_PTR_STORE(STAT_REGALLOC_HINT_M, u8, buf); }
                } while (i != 0);
            }

            F5_PTR_SET(g_stat_file_tag_selected_mdl, TagObj, (TagObj *)F5_PTR_GET(g_stat_file_heap_cursor, u8));
            F5_PTR_SET(g_stat_file_heap_cursor, u8, F5_PTR(u8, (F5_PTR_ADDR(F5_PTR_GET(g_stat_file_heap_cursor, u8)) + rom_archive_load_entry(STAT_ARC_FILE_TAG_MDL, F5_PTR_GET(g_stat_file_heap_cursor, u8), 0, "TAG") + 7) & ~7));
            mdlutil_fixup_model_ptrs(F5_PTR_GET(g_stat_file_tag_selected_mdl, TagObj));
            F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_stat_file_tag_selected_mdl, TagObj)->mesh_hdr, TagMeshHdr)->mat_hdr, TagMatHdr)->rgba, u8)[0] = STAT_FILE_TAG_SEL_R;
            F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_stat_file_tag_selected_mdl, TagObj)->mesh_hdr, TagMeshHdr)->mat_hdr, TagMatHdr)->rgba, u8)[1] = STAT_FILE_TAG_SEL_G;
            F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_stat_file_tag_selected_mdl, TagObj)->mesh_hdr, TagMeshHdr)->mat_hdr, TagMatHdr)->rgba, u8)[2] = STAT_FILE_TAG_SEL_B;
            F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_stat_file_tag_selected_mdl, TagObj)->mesh_hdr, TagMeshHdr)->mat_hdr, TagMatHdr)->rgba, u8)[3] = 0;

            F5_PTR_SET(g_stat_file_tag_unselected_mdl, TagObj, (TagObj *)F5_PTR_GET(g_stat_file_heap_cursor, u8));
            F5_PTR_SET(g_stat_file_heap_cursor, u8, F5_PTR(u8, (F5_PTR_ADDR(F5_PTR_GET(g_stat_file_heap_cursor, u8)) + rom_archive_load_entry(STAT_ARC_FILE_TAG_MDL, F5_PTR_GET(g_stat_file_heap_cursor, u8), 0, "TAG") + 7) & ~7));
            mdlutil_fixup_model_ptrs(F5_PTR_GET(g_stat_file_tag_unselected_mdl, TagObj));
            F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_stat_file_tag_unselected_mdl, TagObj)->mesh_hdr, TagMeshHdr)->mat_hdr, TagMatHdr)->rgba, u8)[0] = 0;
            F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_stat_file_tag_unselected_mdl, TagObj)->mesh_hdr, TagMeshHdr)->mat_hdr, TagMatHdr)->rgba, u8)[1] = 0;
            F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_stat_file_tag_unselected_mdl, TagObj)->mesh_hdr, TagMeshHdr)->mat_hdr, TagMatHdr)->rgba, u8)[2] = 0;
            F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(F5_PTR_GET(g_stat_file_tag_unselected_mdl, TagObj)->mesh_hdr, TagMeshHdr)->mat_hdr, TagMatHdr)->rgba, u8)[3] = 0;

            statdraw_init_preview_frame(1);
            statdraw_init_file_arrows(F5_PTR_GET(g_stat_file_heap_cursor, u8));
            work->binder_idx = 0;
            work->photo_x = STAT_FILE_PHOTO_INIT_X;
            work->carousel_angle = ANGLE_90;
            work->file_idx = 0;
            work->open_angle = 0;
            if (work->binder_idx != 3) {
                v = get_file_slot_first(work->binder_idx);
            } else {
                v = ((StatFileGameState *)g_game_state)->ex_file_count;
            }
            if (v != INVALID_IDX_U8) {
                work->file_idx = 0;
            } else {
                statsub_step_file_cursor(0);
            }
            camutil_get_eye_and_target(&g_stat_file_saved_cam_eye, &g_stat_file_saved_cam_target);
            work->substate = STAT_FILE_ENTER_ANIM;
            work->step = 0;
        }
        /* fallthrough */

    case STAT_FILE_ENTER_ANIM:
        if (work->step++ >= STAT_FILE_ENTER_EXIT_FRAMES) {
            work->substate = STAT_FILE_SELECT_BINDER;
            work->step = 0;
        }
        work->panel_b_y += (work->step + 1) * 2;
        work->photo_x -= (work->step + 2) * 2;
        work->frame_w -= 6;
        statdraw_render_file_arrows();
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_EXIT_ANIM:
        if (work->step++ >= STAT_FILE_ENTER_EXIT_FRAMES) {
            work->submode = 6;
            work->substate = STAT_FILE_INIT;
        }
        work->panel_b_y -= STAT_FILE_EXIT_PANEL_Y_STEP;
        work->photo_x += STAT_FILE_EXIT_PHOTO_X_STEP;
        work->frame_w += 6;
        statdraw_render_file_arrows();
        statdraw_render_file_carousel_3d();
        if (work->step >= STAT_FILE_EXIT_DONE_STEP) {
            work->step = 0;
            camutil_set_lookat_matrix(&g_stat_file_saved_cam_eye, &g_stat_file_saved_cam_target);
        }
        break;

    case STAT_FILE_SELECT_BINDER:
        n64_sched_set_audio_pause(1);
        if (((StatFileGameState *)g_game_state)->game_flags < 0) {
            if (pad->pad_repeat & STAT_PAD_LEFT) {
                work->substate = STAT_FILE_SPIN_LEFT;
                sndmgr_queue_sfx_3d(STAT_SFX_BINDER_SPIN, NULL);
            }
            if (pad->pad_repeat & STAT_PAD_RIGHT) {
                work->substate = STAT_FILE_SPIN_RIGHT;
                sndmgr_queue_sfx_3d(STAT_SFX_BINDER_SPIN, NULL);
            }
        }
        if ((pad->pad_trigger & STAT_TRIG_CONFIRM) && work->binder_idx != 3 && get_file_slot_id(work->binder_idx, 0) != INVALID_IDX_U8) {
            work->page_idx = 0;
            work->substate = STAT_FILE_OPEN_BINDER;
            sndmgr_queue_sfx_3d(STAT_SFX_CONFIRM, NULL);
        } else if ((pad->pad_trigger & STAT_TRIG_CONFIRM) && work->binder_idx == 3 && ((StatFileGameState *)g_game_state)->ex_file_count != INVALID_IDX_U8) {
            work->page_idx = 0;
            work->substate = STAT_FILE_OPEN_BINDER;
            sndmgr_queue_sfx_3d(STAT_SFX_CONFIRM, NULL);
        } else if (pad->pad_trigger & STAT_TRIG_CANCEL) {
            work->substate = STAT_FILE_EXIT_ANIM;
            sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
        }
        statdraw_render_file_arrows();
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_SPIN_LEFT:
    case STAT_FILE_SPIN_RIGHT:
        if (work->step++ >= STAT_FILE_SPIN_FRAMES) {
            u8 v;
            if (work->substate == STAT_FILE_SPIN_LEFT) {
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
                v = ((StatFileGameState *)g_game_state)->ex_file_count;
            }
            if (v != INVALID_IDX_U8) {
                work->file_idx = 0;
            } else {
                statsub_step_file_cursor(0);
            }
            work->carousel_angle = ANGLE_90;
            work->carousel_ang_vel = 0;
            work->substate = STAT_FILE_SELECT_BINDER;
            work->step = 0;
            work->phase = 0;
            if (pad->pad_repeat & STAT_PAD_LEFT) {
                work->substate = STAT_FILE_SPIN_LEFT;
                sndmgr_queue_sfx_3d(STAT_SFX_BINDER_SPIN, NULL);
            }
            if (pad->pad_repeat & STAT_PAD_RIGHT) {
                work->substate = STAT_FILE_SPIN_RIGHT;
                sndmgr_queue_sfx_3d(STAT_SFX_BINDER_SPIN, NULL);
            }
        } else {
            if (work->substate == STAT_FILE_SPIN_LEFT) {
                work->carousel_angle -= work->step * STAT_FILE_SPIN_ANGLE_STEP;
            } else {
                work->carousel_angle += work->step * STAT_FILE_SPIN_ANGLE_STEP;
            }
        }
        statdraw_render_file_arrows();
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_OPEN_BINDER:
        if (work->step++ >= STAT_FILE_BINDER_ANIM_FRAMES) {
            work->substate = STAT_FILE_ZOOM_IN_FILES;
            work->step = 0;
        } else {
            work->open_angle += work->step * 4 + STAT_FILE_OPEN_ANGLE_BASE;
        }
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_CLOSE_BINDER:
        if (work->step++ >= STAT_FILE_BINDER_ANIM_FRAMES) {
            work->substate = STAT_FILE_SELECT_BINDER;
            work->step = 0;
        } else {
            work->open_angle -= work->step * 4 + STAT_FILE_OPEN_ANGLE_BASE;
        }
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_ZOOM_IN_FILES:
    case STAT_FILE_ZOOM_OUT_FILES:
        if (work->step++ >= STAT_FILE_BINDER_ANIM_FRAMES) {
            if (work->substate == STAT_FILE_ZOOM_IN_FILES) { work->substate = STAT_FILE_SELECT_ENTRY; } else { work->substate = STAT_FILE_CLOSE_BINDER; }
            work->step = 0;
        }
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_SELECT_ENTRY:
        {
            s32 prev = work->file_idx;

            if (((StatFileGameState *)g_game_state)->game_flags < 0) {
                if (pad->pad_repeat & STAT_PAD_UP) {
                    statsub_step_file_cursor(1);
                }
                if (pad->pad_repeat & STAT_PAD_DOWN) {
                    statsub_step_file_cursor(0);
                }
                if (prev != work->file_idx) {
                    sndmgr_queue_sfx_3d(STAT_SFX_CURSOR_MOVE, NULL);
                }
            }
            if ((pad->pad_trigger & STAT_TRIG_CONFIRM) && work->binder_idx != 3 && get_file_slot_id(work->binder_idx, work->file_idx) != INVALID_IDX_U8) {
                work->substate = STAT_FILE_ENTER_READER;
                work->page_idx = 0;
                g_stat_file_is_ex_mode = 0;
                statdraw_load_file_page_text();
                statdraw_init_file_page_bg(F5_PTR_GET(g_stat_file_heap_cursor, u8));
                sndmgr_queue_sfx_3d(STAT_SFX_CONFIRM, NULL);
            } else if ((pad->pad_trigger & STAT_TRIG_CONFIRM) && work->binder_idx == 3 && has_ex_file(work)) {
                work->substate = STAT_FILE_ENTER_READER;
                work->page_idx = 0;
                g_stat_file_is_ex_mode = 1;
                statdraw_load_file_page_text();
                statdraw_init_file_page_bg(F5_PTR_GET(g_stat_file_heap_cursor, u8));
                sndmgr_queue_sfx_3d(STAT_SFX_CONFIRM, NULL);
            } else if (pad->pad_trigger & STAT_TRIG_CANCEL) {
                work->substate = STAT_FILE_ZOOM_OUT_FILES;
                sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
            }
            if (work->binder_idx != 3) {
                statcore_draw_item_name(STAT_ITEM_NAME_X, STAT_FILE_NAME_Y, 2, get_file_slot_id(work->binder_idx, work->file_idx) + STAT_FILE_TITLE_BASE_ID);
            } else {
                s8 idx = work->file_idx;
                u8 half = idx / 2;
                u8 rem = idx % 2;
                if (rem == 0) {
                    statcore_draw_item_name(STAT_ITEM_NAME_X, STAT_FILE_NAME_Y, 2, (((StatFileGameState *)g_game_state)->ex_file_nibbles[half] >> 4) + STAT_EX_FILE_TITLE_BASE_ID);
                } else {
                    statcore_draw_item_name(STAT_ITEM_NAME_X, STAT_FILE_NAME_Y, 2, (((StatFileGameState *)g_game_state)->ex_file_nibbles[half] & BIT_MASK_4) + STAT_EX_FILE_TITLE_BASE_ID);
                }
            }
            statdraw_render_file_carousel_3d();
        }
        break;

    case STAT_FILE_ENTER_READER:
        if (work->step++ >= STAT_FILE_READER_ENTER_FRAMES) {
            work->substate = STAT_FILE_NEXT_PAGE_IN;
            work->step = 0;
            work->page_slide_x = STAT_FILE_READER_NEXT_X;
            sndmgr_queue_sfx_3d(STAT_SFX_PAGE_TURN, NULL);
            fade_set_bg_clear_mode(4, 1);
        } else {
            work->photo_x += STAT_PANEL_SLIDE_A_X;
            work->panel_a_x -= STAT_PANEL_SLIDE_A_X;
            work->panel_b_x -= STAT_PANEL_SLIDE_B_X;
            work->panel_a_y += STAT_PANEL_SLIDE_Y;
            work->panel_b_y += STAT_PANEL_SLIDE_Y;
            statdraw_render_file_carousel_3d();
        }
        break;

    case STAT_FILE_EXIT_READER:
    do_case12:
        if (work->step++ >= STAT_FILE_READER_EXIT_FRAMES) {
            fade_set_bg_clear_mode(4, STAT_FILE_BG_CLEAR_RESTORE);
            work->substate = STAT_FILE_SELECT_ENTRY;
            work->step = 0;
            work->photo_x -= STAT_PANEL_SLIDE_A_X;
            work->panel_a_x += STAT_PANEL_SLIDE_A_X;
            work->panel_b_x += STAT_PANEL_SLIDE_B_X;
            work->panel_a_y -= STAT_PANEL_SLIDE_Y;
            work->panel_b_y -= STAT_PANEL_SLIDE_Y;
            statdraw_init_file_arrows(F5_PTR_GET(g_stat_file_heap_cursor, u8));
        } else {
            work->photo_x -= STAT_PANEL_SLIDE_A_X;
            work->panel_a_x += STAT_PANEL_SLIDE_A_X;
            work->panel_b_x += STAT_PANEL_SLIDE_B_X;
            work->panel_a_y -= STAT_PANEL_SLIDE_Y;
            work->panel_b_y -= STAT_PANEL_SLIDE_Y;
        }
        statdraw_render_file_carousel_3d();
        break;

    case STAT_FILE_READ_PAGE:
        {
            u16 max_page;
            if (((FileMenuWork *)g_stat_work)->binder_idx != 3) {
                max_page = g_stat_file_meta_tbl[get_file_slot_id(((FileMenuWork *)g_stat_work)->binder_idx, ((FileMenuWork *)g_stat_work)->file_idx)].page_count;
            } else {
                s8 idx = ((FileMenuWork *)g_stat_work)->file_idx;
                u8 half = idx / 2;
                u8 rem = idx % 2;
                if (rem == 0) {
                    max_page = k_stat_ex_file_meta_tbl[((StatFileGameState *)g_game_state)->ex_file_nibbles[half] >> 4].page_count;
                } else {
                    max_page = k_stat_ex_file_meta_tbl[((StatFileGameState *)g_game_state)->ex_file_nibbles[half] & BIT_MASK_4].page_count;
                }
            }
            if (work->blink_dir != 0) {
                if (work->blink_val < STAT_BLINK_VAL_MIN) {
                    work->blink_dir = 0;
                }
                work->blink_val -= 4;
            } else {
                if (work->blink_val >= STAT_FILE_BLINK_VAL_MAX) {
                    work->blink_dir = 1;
                }
                work->blink_val += 4;
            }
            if (pad->pad_trigger & STAT_TRIG_CANCEL) {
                work->substate = STAT_FILE_EXIT_READER;
                sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
                goto do_case12;
            }
            if ((((StatFileGameState *)g_game_state)->game_flags < 0) && (pad->pad_repeat & STAT_PAD_HORIZ)) {
                if (pad->pad_repeat & STAT_PAD_RIGHT) {
                    if (work->page_idx < max_page) {
                        work->page_idx++;
                        work->substate = STAT_FILE_NEXT_PAGE_OUT;
                        goto play_page_se;
                    }
                    work->substate = STAT_FILE_END_OF_FILE;
                    sndmgr_queue_sfx_3d(STAT_SFX_CURSOR_MOVE, NULL);
                }
                if ((pad->pad_repeat & STAT_PAD_LEFT) && work->page_idx != 0) {
                    work->page_idx--;
                    work->substate = STAT_FILE_PREV_PAGE_OUT;
                play_page_se:
                    sndmgr_queue_sfx_3d(STAT_SFX_PAGE_TURN, NULL);
                }
            }
            statdraw_render_file_page();
        }
        break;

    case STAT_FILE_END_OF_FILE:
        if (pad->pad_trigger & STAT_TRIG_CONFIRM_OR_CANCEL) {
            g_vram_tex_page_id = STAT_VRAM_TPAGE_FILE_END;
#if defined(__mips__) || defined(_MIPS_SZPTR)
            ((void (*)(void *))camutil_vram_sync_noop)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_WORK_OFS);
#else
            camutil_vram_sync_noop();
#endif
            work->substate = STAT_FILE_EXIT_READER;
            sndmgr_queue_sfx_3d(STAT_SFX_CONFIRM, NULL);
            goto do_case12;
        }
        if ((((StatFileGameState *)g_game_state)->game_flags < 0) && (pad->pad_repeat & STAT_PAD_LEFT)) {
            work->substate = STAT_FILE_READ_PAGE;
            work->blink_dir = 0;
            work->blink_val = 4;
        }
        statdraw_render_file_page();
        break;

    case STAT_FILE_NEXT_PAGE_OUT:
    case STAT_FILE_NEXT_PAGE_IN:
        if (work->step++ >= STAT_FILE_PAGE_SLIDE_FRAMES) {
            if (work->substate == STAT_FILE_NEXT_PAGE_OUT) {
                statdraw_load_file_page_text();
                work->page_slide_x = STAT_FILE_READER_NEXT_X;
                work->substate = STAT_FILE_NEXT_PAGE_IN;
            } else {
                work->substate = STAT_FILE_READ_PAGE;
            }
            work->step = 0;
            work->blink_dir = 0;
            work->blink_val = 4;
        } else {
            if (work->substate == STAT_FILE_NEXT_PAGE_OUT) {
                work->page_slide_x -= k_stat_file_page_slide_steps[work->step];
            } else {
                work->page_slide_x -= k_stat_file_page_slide_steps[STAT_FILE_PAGE_SLIDE_FRAMES - work->step];
            }
        }
        statdraw_render_file_page();
        break;

    case STAT_FILE_PREV_PAGE_OUT:
    case STAT_FILE_PREV_PAGE_IN:
        if (work->step++ >= STAT_FILE_PAGE_SLIDE_FRAMES) {
            if (work->substate == STAT_FILE_PREV_PAGE_OUT) {
                statdraw_load_file_page_text();
                work->page_slide_x = STAT_FILE_READER_PREV_X;
                work->substate = STAT_FILE_PREV_PAGE_IN;
            } else {
                work->substate = STAT_FILE_READ_PAGE;
            }
            work->step = 0;
            work->blink_dir = 0;
            work->blink_val = 4;
        } else {
            if (work->substate == STAT_FILE_PREV_PAGE_OUT) {
                work->page_slide_x += k_stat_file_page_slide_steps[work->step];
            } else {
                work->page_slide_x += k_stat_file_page_slide_steps[STAT_FILE_PAGE_SLIDE_FRAMES - work->step];
            }
        }
        statdraw_render_file_page();
        break;
    }

    statdraw_render_preview_frame(1);
}

void statsub_file_exit_task(void) {

    StatFileExitWork *p = ((StatFileExitWork *)g_stat_work);
    if (p->binder_idx == 3) {
        s8 r = (s8)p->file_idx % 2;
        if ((F5_PTR_ADDR(p) << 1) & 1U) {
            p->binder_idx = r;
        }
    }
    task_exit();
}

void statsub_step_file_cursor(s32 move_up) {

    StatFileCursorWork *bf = ((StatFileCursorWork *)g_stat_work);
    s32 i = 8;
    s32 cnt = 0;
    s32 row8 = bf->binder_idx * 8;

    if (bf->binder_idx != 3) {
        do {
            i--;
            if (((StatFileCursorGameState *)g_game_state)->file_slots[row8 + i] != INVALID_IDX_U8) {
                cnt++;
            }
        } while (i != 0);
        if (cnt != 0) {
            if (move_up != 0) {
loop_dec:
                bf->file_idx--;
                if (bf->file_idx < 0) {
                    bf->file_idx = 7;
                }
                if (((StatFileCursorGameState *)g_game_state)->file_slots[row8 + bf->file_idx] == INVALID_IDX_U8) {
                    goto loop_dec;
                }
            } else {
loop_inc:
                bf->file_idx++;
                if (bf->file_idx >= 8) {
                    bf->file_idx = 0;
                }
                if (((StatFileCursorGameState *)g_game_state)->file_slots[row8 + bf->file_idx] == INVALID_IDX_U8) {
                    goto loop_inc;
                }
            }
        }
    } else {
        if (((StatFileCursorGameState *)g_game_state)->ex_file_count != INVALID_IDX_U8) {
            if (move_up != 0) {
                bf->file_idx--;
                if (bf->file_idx < 0) {
                    bf->file_idx = ((StatFileCursorGameState *)g_game_state)->ex_file_count - 1;
                }
            } else {
                bf->file_idx++;
                if (bf->file_idx > ((StatFileCursorGameState *)g_game_state)->ex_file_count - 1) {
                    bf->file_idx = 0;
                }
            }
        }
    }
}

s32 mapui_handle_status_map(void) {

    MapUiStatusWork *m = ((MapUiStatusWork *)g_stat_work);
    MapUiStatusGameState *sys = ((MapUiStatusGameState *)g_game_state);
    MapUiTexRect rect;
    s32 prev;

    m->idle_flag = 0;
    switch (m->substate) {
    case MAPUI_STATUS_INIT:
        g_mapui_saved_audio_pause = g_n64_sched_audio_paused;
        n64_sched_set_audio_pause(0);
        m->area_idx = mapui_room_to_area_index(((MapUiStatusGameState *)g_game_state)->stage_no, ((MapUiStatusGameState *)g_game_state)->room_no);
        { s32 a2 = k_mapui_floor_bg_tex_ids[((MapUiFloorBgDesc *)g_mapui_floor_desc_tbl)[m->area_idx].bg_tex_idx]; prim_load_rom_tex(F5_PTR(void, (F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8)) + STAT_ARENA_WORK_ALIGN7_OFS) & ~7), &g_mapui_floor_bg_tex, a2, 1); }
        rect.x = MAPUI_BG_RECT_X;
        rect.y = MAPUI_BG_RECT_Y;
        rect.w = MAPUI_BG_RECT_W;
        rect.h = MAPUI_BG_RECT_H;
        m->substate = MAPUI_STATUS_OPEN_ANIM;
        m->step = 0;
        m->scroll_x = 0;
        m->scroll_y = 0;
        mapui_init_floor_sprites();
        break;

    case MAPUI_STATUS_OPEN_ANIM:
        if (m->step++ >= MAPUI_PANEL_ANIM_FRAMES) {
            m->substate = MAPUI_STATUS_BROWSE;
            m->step = 0;
            sndmgr_queue_sfx_3d(STAT_SFX_MAP_OPEN, NULL);
        }
        m->panel_a_x -= STAT_PANEL_SLIDE_A_X;
        m->panel_b_x -= STAT_PANEL_SLIDE_B_X;
        m->panel_a_y += STAT_PANEL_SLIDE_Y;
        m->panel_b_y += STAT_PANEL_SLIDE_Y;
        break;

    case MAPUI_STATUS_CLOSE_ANIM:
        if (m->step++ >= MAPUI_PANEL_ANIM_FRAMES) {
            m->submode = 2;
            m->substate = MAPUI_STATUS_INIT;
            m->step = 0;
        }
        m->panel_a_x += STAT_PANEL_SLIDE_A_X;
        m->panel_b_x += STAT_PANEL_SLIDE_B_X;
        m->panel_a_y -= STAT_PANEL_SLIDE_Y;
        m->panel_b_y -= STAT_PANEL_SLIDE_Y;
        break;

    case MAPUI_STATUS_BROWSE:
        prev = m->area_idx;
        if (m->blink_dir != 0) {
            if (m->blink_val < STAT_BLINK_VAL_MIN) {
                m->blink_dir = 0;
            }
            m->blink_val -= 4;
        } else {
            if (m->blink_val >= MAPUI_BLINK_VAL_MAX) {
                m->blink_dir = 1;
            }
            m->blink_val += 4;
        }
        if ((((MapUiStatusGameState *)g_game_state)->game_flags < 0) && (m->area_idx >= MAPUI_AREA_RPD_1F)) {
            if (sys->pad_repeat & STAT_PAD_UP) {
                if ((k_mapui_floor_up_lut[m->area_idx] >= MAPUI_AREA_RPD_1F) && (bitflag_test(g_map_visited_area_flags, k_mapui_floor_up_lut[m->area_idx]) != 0)) {
                    m->area_idx = k_mapui_floor_up_lut[m->area_idx];
                }
            }
            if (sys->pad_repeat & STAT_PAD_DOWN) {
                if ((k_mapui_floor_down_lut[m->area_idx] >= MAPUI_AREA_RPD_1F) && (bitflag_test(g_map_visited_area_flags, k_mapui_floor_down_lut[m->area_idx]) != 0)) {
                    m->area_idx = k_mapui_floor_down_lut[m->area_idx];
                }
            }
            if (prev != m->area_idx) {
                m->substate = MAPUI_STATUS_RELOAD_FLOOR;
                sndmgr_queue_sfx_3d(STAT_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (sys->pad_trigger & STAT_TRIG_CANCEL) {
            m->substate = MAPUI_STATUS_CLOSE_ANIM;
            sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
            n64_sched_set_audio_pause(g_mapui_saved_audio_pause);
        }
        if (m->substate == MAPUI_STATUS_BROWSE) {
            mapui_draw_current_floor();
        }
        break;

    case MAPUI_STATUS_RELOAD_FLOOR:
        { s32 a2 = k_mapui_floor_bg_tex_ids[((MapUiFloorBgDesc *)g_mapui_floor_desc_tbl)[m->area_idx].bg_tex_idx]; prim_load_rom_tex(F5_PTR(void, (F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8)) + STAT_ARENA_WORK_ALIGN7_OFS) & ~7), &g_mapui_floor_bg_tex, a2, 1); }
        rect.x = MAPUI_BG_RECT_X;
        rect.y = MAPUI_BG_RECT_Y;
        rect.w = MAPUI_BG_RECT_W;
        rect.h = MAPUI_BG_RECT_H;
        mapui_init_floor_sprites();
        m->blink_val = 4;
        m->blink_dir = 0;
        m->substate = MAPUI_STATUS_BROWSE;
        break;
    }
    statdraw_render_bg_tile_grid();
}

void mapui_init_marker_sprites(void) {

    u8 *b;
    u8 *a;
    MapUiMarkerSprt *p;
    s32 i, j;

    prim_load_rom_tex(F5_PTR(void, (F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8)) + STAT_ARENA_MAP_MARKER_TEX_OFS) & ~7), &g_mapui_marker_icons_tex, STAT_ARC_MAP_MARKER_ICONS, 1);
    b = F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_MAP_MARKER_BASE_B;
    a = F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_MAP_MARKER_BASE_A;
    if (a < b) {
        a = b;
    }
    p = (MapUiMarkerSprt *)(a + STAT_ARENA_MAP_MARKER_SPR_OFS);
    i = MAPUI_ITEM_MARKER_COUNT;
    do {
        i--;
        j = 2;
        do {
            prim_set_semi_trans_ft4(p, 0);
            prim_set_rgb0_ft4(p, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT);
            if (k_mapui_item_marker_defs[i].icon_bank != 0) {
                prim_set_uv0(p, (k_mapui_item_marker_defs[i].type_flags & 3) * 8, 0);
            } else {
                prim_set_uv0(p, ((k_mapui_item_marker_defs[i].type_flags & 3) * 8) | MAPUI_MARKER_UV_BANK1_BIT, 0);
            }
            j--;
            prim_set_xy0(p, k_mapui_item_marker_defs[i].pos_x, k_mapui_item_marker_defs[i].pos_y);
            prim_set_sprt_wh(p, 8, 8);
            F5_PTR_SET(p->tex_info, void, &g_mapui_marker_icons_tex);
            p->clut = 0;
            p->flags = 0;
            p++;
        } while (j != 0);
    } while (i != 0);
}

void mapui_draw_item_markers(void) {

    u8 *b;
    u8 *a;
    MapUiMarkerSprtPair *p;
    s32 i;

    prim_reset_rdp_cache();
    b = F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_MAP_MARKER_BASE_B;
    a = F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_MAP_MARKER_BASE_A;
    if (a < b) {
        a = b;
    }
    p = (MapUiMarkerSprtPair *)(a + STAT_ARENA_MAP_MARKER_SPR_OFS);
    i = MAPUI_ITEM_MARKER_COUNT;
    do {
        i--;
        if (((MapUiMarkerStatWork *)g_stat_work)->blink_dir != 0) {
            prim_set_rgb0_ft4(p, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT);
        } else {
            prim_set_rgb0_ft4(p, MAPUI_RGB_DIM_MARKER, MAPUI_RGB_DIM_MARKER, MAPUI_RGB_DIM_MARKER);
        }
        if (bitflag_test(g_map_owned_flags, ((MapUiMarkerStatWork *)g_stat_work)->area_idx) != 0 && k_mapui_item_marker_defs[i].area_idx == ((MapUiMarkerStatWork *)g_stat_work)->area_idx && bitflag_test(((MapUiOwnedFlags *)g_map_owned_flags)->item_picked_flags, k_mapui_item_marker_defs[i].flag_bit) == 0) {
            if (!(((MapUiMarkerGameStateHi *)g_game_state_hi)->event_flags & MAPUI_EVT_SCENARIO_B)) {
                if (!(k_mapui_item_marker_defs[i].type_flags & MAPUI_MARKER_TYPE_SCENARIO_B)) {
                    ((MapUiMarkerGameStateHi *)g_game_state_hi)->dl_cursor = F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((MapUiMarkerGameStateHi *)g_game_state_hi)->dl_cursor), p, 0, 0));
                }
            } else {
                if ((((MapUiMarkerGameStateHi *)g_game_state_hi)->event_flags >= 0 || !(k_mapui_item_marker_defs[i].type_flags & MAPUI_MARKER_TYPE_SCENARIO_B)) && !(k_mapui_item_marker_defs[i].type_flags & MAPUI_MARKER_TYPE_SCENARIO_A)) {
                    ((MapUiMarkerGameStateHi *)g_game_state_hi)->dl_cursor = F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((MapUiMarkerGameStateHi *)g_game_state_hi)->dl_cursor), p, 0, 0));
                }
            }
        }
        p++;
    } while (i != 0);
}

void mapui_init_floor_sprites(void) {

    s32 idx = g_stat_work_map_floor_idx;
    MapUiFloorSprt *p = (MapUiFloorSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_MAP_FLOOR_SPR_OFS);
    s32 i, j;

    for (j = 2; j != 0; j--) {
        prim_set_semi_trans_ft4(p, 0);
        prim_set_rgb0_ft4(p, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT);
        prim_set_uv0(p, 0, 0);
        prim_set_sprt_wh(p, MAPUI_PL_ARROW_SPR_SIZE, MAPUI_PL_ARROW_SPR_SIZE);
        F5_PTR_SET(p->tex_info, void, &g_stat_ui_cursor_tex);
        p->clut = MAPUI_CLUT_UNVISITED;
        p++;
    }
    for (i = 2; i != 0; ) {
        i--;
        for (j = 2; j != 0; j--) {
            prim_set_semi_trans_ft4(p, 1);
            prim_set_rgb0_ft4(p, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT);
            prim_set_uv0(p, (u16)(i * MAPUI_FLOOR_ARROW_SPR_W), MAPUI_FLOOR_ARROW_SPR_H);
            prim_set_sprt_wh(p, MAPUI_FLOOR_ARROW_SPR_W, MAPUI_FLOOR_ARROW_SPR_H);
            F5_PTR_SET(p->tex_info, void, &g_stat_ui_cursor_tex);
            p->clut = MAPUI_CLUT_DEFAULT;
            p++;
        }
    }
    for (i = 2; i != 0; ) {
        i--;
        for (j = 2; j != 0; j--) {
            prim_set_semi_trans_ft4(p, 1);
            prim_set_rgb0_ft4(p, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT);
            prim_set_uv0(p, k_mapui_floor_sprite_uvs[i].u, k_mapui_floor_sprite_uvs[i].v);
            prim_set_sprt_wh(p, k_mapui_floor_sprite_uvs[i].w, k_mapui_floor_sprite_uvs[i].h);
            F5_PTR_SET(p->tex_info, void, &g_mapui_floor_bg_tex);
            p->clut = 0;
            p++;
        }
    }
    {
        MapUiRoomUvEntry *tbl = F5_PTR_GET(((MapUiFloorUvDesc *)g_mapui_floor_desc_tbl)[idx].ptr, MapUiRoomUvEntry);
        s32 cnt = ((MapUiFloorUvDesc *)g_mapui_floor_desc_tbl)[idx].cnt;
        do {
            cnt--;
            for (j = 2; j != 0; j--) {
                prim_set_semi_trans_ft4(p, 1);
                prim_set_rgb0_ft4(p, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT);
                prim_set_uv0(p, tbl[cnt].u, tbl[cnt].v);
                prim_set_sprt_wh(p, tbl[cnt].w, tbl[cnt].h);
                F5_PTR_SET(p->tex_info, void, &g_mapui_floor_bg_tex);
                p->clut = MAPUI_CLUT_UNVISITED;
                p++;
            }
        } while (cnt != 0);
    }
    mapui_init_marker_sprites();
}

void mapui_draw_current_floor(void) {


    MapUiDrawStatWork *p;
    s32 cur_room_slot;
    s32 cur_area_idx;
    MapUiDrawSprt *spr;
    s32 cnt;
    u16 col;
    MapUiRoomEntry *base;

    prim_reset_rdp_cache();
    spr = (MapUiDrawSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_MAP_FLOOR_SPR_OFS);
    cnt = 2;
    col = MAPUI_CLUT_DEFAULT;
    p = ((MapUiDrawStatWork *)g_stat_work);
    cur_area_idx = mapui_room_to_area_index(((MapUiDrawGameState *)g_game_state)->stage_no, ((MapUiDrawGameState *)g_game_state)->room_no);
    spr++;
    cur_room_slot = mapui_room_to_floor_slot(p->area_idx, ((MapUiDrawGameState *)g_game_state)->room_no);
    base = F5_PTR_GET(((MapUiFloorDesc *)g_mapui_floor_desc_tbl)[p->area_idx].ptr, MapUiRoomEntry);

    if (p->area_idx >= 2U) {
        do {
            u8 *q;
            if ((F5_PTR_ADDR(spr) << 1) & 1U) { g_map_visited_area_flags[0] = 0; ((MapUiDrawGameStateHi *)g_game_state_hi)->dl_cursor = 0; }
            cnt--;
            prim_set_xy0(spr, MAPUI_ARROW_X, (u16)(cnt * MAPUI_ARROW_Y_STEP + MAPUI_ARROW_Y_BASE));
            if (p->blink_dir != 0) {
                prim_set_rgb0_ft4(spr, MAPUI_RGB_DIM_ARROW, MAPUI_RGB_DIM_ARROW, MAPUI_RGB_DIM_ARROW);
            } else {
                prim_set_rgb0_ft4(spr, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT, MAPUI_RGB_BRIGHT);
            }
            if (cnt != 0) {
                q = &k_mapui_floor_down_lut[p->area_idx];
            } else {
                q = &k_mapui_floor_up_lut[p->area_idx];
            }
            if (*q >= 2U) {
                if (bitflag_test(g_map_visited_area_flags, *q) != 0) {
                    ((MapUiDrawGameStateHi *)g_game_state_hi)->dl_cursor = F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((MapUiDrawGameStateHi *)g_game_state_hi)->dl_cursor), spr, 0, 0));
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
        prim_set_xy0(spr, (u16)(cnt * MAPUI_HEADER_X_STEP + MAPUI_HEADER_X_BASE), (u16)(cnt * 5 + MAPUI_HEADER_Y_BASE));
        ((MapUiDrawGameStateHi *)g_game_state_hi)->dl_cursor = F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((MapUiDrawGameStateHi *)g_game_state_hi)->dl_cursor), spr, 0, 0));
        spr++;
    } while (cnt != 0);

    {
        cnt = ((MapUiFloorDesc *)g_mapui_floor_desc_tbl)[p->area_idx].count;
        do {
            cnt--;
            prim_set_xy0(spr, (u16)(base[cnt].pos_x + p->scroll_x), (u16)(base[cnt].pos_y + p->scroll_y));
            if (p->area_idx == MAPUI_AREA_RPD_1F && cnt == MAPUI_RPD_SHUTTER_SLOT) {
                if (((MapUiDrawGameState *)g_game_state)->room_no == MAPUI_RPD_SHUTTER_SLOT) {
                    if (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_A) != 0) {
                        if (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_D) != 0) {
                            prim_set_uv0(spr, base[MAPUI_RPD_SHUTTER_SLOT].uv_x, MAPUI_RPD_SHUTTER_UV_A);
                            col = MAPUI_CLUT_SPECIAL_VISITED;
                        } else {
                            prim_set_uv0(spr, base[MAPUI_RPD_SHUTTER_SLOT].uv_x, MAPUI_RPD_SHUTTER_UV_B);
                            col = MAPUI_CLUT_RPD_CUR_ALT;
                        }
                    }
                    if (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_B) != 0) {
                        if (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_C) != 0) {
                            prim_set_uv0(spr, base[cnt].uv_x, MAPUI_RPD_SHUTTER_UV_B);
                            col = MAPUI_CLUT_SPECIAL_VISITED;
                        } else {
                            prim_set_uv0(spr, base[cnt].uv_x, MAPUI_RPD_SHUTTER_UV_A);
                            col = MAPUI_CLUT_RPD_CUR_ALT;
                        }
                    }
                    goto draw_spr;
                } else {
                    if (bitflag_test(g_map_visited_room_flags, MAPUI_RPD_SHUTTER_VIS_BIT) != 0 ||
                        bitflag_test(g_map_visited_room_flags + MAPUI_FLAG_ARRAY_STRIDE, ((MapUiFloorDesc *)g_mapui_floor_desc_tbl)[p->area_idx].map_flag_bit) != 0) {
                        if (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_C) != 0) {
                            prim_set_uv0(spr, base[MAPUI_RPD_SHUTTER_SLOT].uv_x, MAPUI_RPD_SHUTTER_UV_B);
                            col = MAPUI_CLUT_VISITED;
                            bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_D);
                        } else {
                            prim_set_uv0(spr, base[MAPUI_RPD_SHUTTER_SLOT].uv_x, MAPUI_RPD_SHUTTER_UV_A);
                            col = (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_D) != 0) ? MAPUI_CLUT_VISITED : MAPUI_CLUT_UNVISITED;
                        }
                        goto draw_spr;
                    }
                    goto skip_spr;
                }
            } else {
                col = (bitflag_test(g_map_special_icon_flags, base[cnt].special_bit) != 0) ? MAPUI_CLUT_SPECIAL_VISITED : MAPUI_CLUT_VISITED;
                if (p->area_idx == cur_area_idx && cnt == cur_room_slot) {
                    col += MAPUI_CLUT_ACTIVE_STEP;
                }
                if ((F5_PTR_ADDR(spr) << 3) & 4U) { ((MapUiDrawGameStateHi *)g_game_state_hi)->dl_cursor = ((MapUiDrawGameStateHi *)g_game_state_hi)->event_flags; }
                if (bitflag_test(g_map_owned_flags, ((MapUiFloorDesc *)g_mapui_floor_desc_tbl)[p->area_idx].map_flag_bit) != 0) {
                    if (bitflag_test(g_map_owned_flags - MAPUI_FLAG_ARRAY_STRIDE, base[cnt].visited_bit) == 0) {
                        u8 mask = (((MapUiDrawGameStateHi *)g_game_state_hi)->player_char_id & 1) ? base[cnt].claire_mask : base[cnt].leon_mask;
                        if ((mask & 1) && !(((MapUiDrawGameStateHi *)g_game_state_hi)->event_flags & MAPUI_EVT_SCENARIO_B)) {
                            goto skip_spr;
                        }
                        if ((mask & 2) && (((MapUiDrawGameStateHi *)g_game_state_hi)->event_flags & MAPUI_EVT_SCENARIO_B)) {
                            goto skip_spr;
                        }
                        col = (bitflag_test(g_map_special_icon_flags, base[cnt].special_bit) != 0) ? MAPUI_CLUT_SPECIAL_DIM : MAPUI_CLUT_UNVISITED;
                    }
                } else {
                    if (bitflag_test(g_map_owned_flags - MAPUI_FLAG_ARRAY_STRIDE, base[cnt].visited_bit) == 0) {
                        goto skip_spr;
                    }
                }
            }
        draw_spr:
            spr->clut = col;
            ((MapUiDrawGameStateHi *)g_game_state_hi)->dl_cursor = F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((MapUiDrawGameStateHi *)g_game_state_hi)->dl_cursor), spr, 0, 0));
        skip_spr:
            if ((F5_PTR_ADDR(spr) << 2) & 2U) { u32 _t = ((col ^ 1) + (col ^ 2)) + (((MapUiDrawGameStateHi *)g_game_state_hi)->dl_cursor + ((MapUiDrawGameStateHi *)g_game_state_hi)->event_flags + ((MapUiDrawGameStateHi *)g_game_state_hi)->player_char_id + ((MapUiDrawGameStateHi *)g_game_state_hi)->dl_cursor + ((MapUiDrawGameStateHi *)g_game_state_hi)->event_flags + ((MapUiDrawGameStateHi *)g_game_state_hi)->player_char_id); ((MapUiDrawGameStateHi *)g_game_state_hi)->dl_cursor = (s32)_t; spr->clut = (u16)_t; spr->clut = 2; spr->clut = 3; }
            spr++;
        } while (cnt != 0);
    }

    spr = (MapUiDrawSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_MAP_FLOOR_SPR_OFS);
    cur_room_slot = mapui_room_to_floor_slot(p->area_idx, ((MapUiDrawGameState *)g_game_state)->room_no);
    base = F5_PTR_GET(((MapUiFloorDesc *)g_mapui_floor_desc_tbl)[p->area_idx].ptr, MapUiRoomEntry);
    if (p->area_idx == cur_area_idx) {
        cnt = ((((MapUiDrawGameState *)g_game_state)->pl_rot_y + ANGLE_22_5) >> 9) & 7;
        p->pl_marker_x = (((MapUiDrawGameState *)g_game_state)->pl_pos_x + MAPUI_PL_POS_ORIGIN_OFS) / MAPUI_PL_POS_SCALE_DIV;
        p->pl_marker_y = -((((MapUiDrawGameState *)g_game_state)->pl_pos_z + MAPUI_PL_POS_ORIGIN_OFS) / MAPUI_PL_POS_SCALE_DIV);
        p->pl_marker_x += p->scroll_x;
        p->pl_marker_y += p->scroll_y;
        prim_set_uv0(spr, cnt * MAPUI_PL_ARROW_SPR_SIZE, 0);
        cnt = p->blink_val + MAPUI_PL_BLINK_RGB_BASE;
        prim_set_rgb0_ft4(spr, (u8)cnt, (u8)cnt, (u8)cnt);
        prim_set_xy0(spr, (u16)(((MapUiDrawStatWork *)g_stat_work)->pl_marker_x + base[cur_room_slot].pl_ofs_x),
                      (u16)(((MapUiDrawStatWork *)g_stat_work)->pl_marker_y + base[cur_room_slot].pl_ofs_y));
        ((MapUiDrawGameState *)g_game_state)->dl_cursor = F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((MapUiDrawGameState *)g_game_state)->dl_cursor), spr, 0, 0));
    }

    if (!(((MapUiDrawGameState *)g_game_state)->event_flags & MAPUI_EVT_HIDE_MARKERS)) {
        mapui_draw_item_markers();
    }
}

s32 mapui_room_to_area_index(u32 stage_no, u32 room_no) {

    u32 stage = ((MapUiAreaGameState *)g_game_state)->pl_floor_idx;

    switch (stage_no) {
    case MAPUI_STAGE_1:
        if (room_no == MAPUI_STG1_ROOM_BELL_A || room_no == MAPUI_STG1_ROOM_BELL_B || (room_no == MAPUI_STG1_ROOM_CLOCK && stage == 3)) {
            return MAPUI_AREA_RPD_3F;
        }
        if (room_no < 4) {
            return MAPUI_AREA_STREET_A;
        }
        if (room_no < 8) {
            return MAPUI_AREA_STREET_B;
        }
        if (room_no < MAPUI_STG1_ROOM_RPD2F_END) {
            return MAPUI_AREA_RPD_2F;
        }
        if (room_no == MAPUI_STG1_ROOM_RPD2F_END) {
            if (stage == 4) {
                return MAPUI_AREA_RPD_2F;
            }
            return MAPUI_AREA_RPD_1F;
        }
        return MAPUI_AREA_STREET_A;
    case MAPUI_STAGE_2:
        if (room_no == MAPUI_STG2_ROOM_CHIEF_2F) {
            return MAPUI_AREA_RPD_2F;
        }
        if (room_no >= MAPUI_STG2_ROOM_B1_START) {
            return MAPUI_AREA_RPD_B1;
        }
        return MAPUI_AREA_RPD_1F;
    case MAPUI_STAGE_3:
        if (room_no < 2 || room_no == 8) {
            return MAPUI_AREA_RPD_B1;
        }
        return MAPUI_AREA_SEWER_UPPER;
    case MAPUI_STAGE_4:
        if (room_no == 0 && stage >= 4) {
            return MAPUI_AREA_SEWER_MID;
        }
        if (room_no == 1 && stage >= 4) {
            return MAPUI_AREA_SEWER_MID;
        }
        if (room_no == 3 && stage >= 4) {
            return MAPUI_AREA_SEWER_MID;
        }
        if (room_no == MAPUI_SEWER_ROOM_MID_11 || room_no == 2 || room_no == 9) {
            return MAPUI_AREA_SEWER_MID;
        }
        return MAPUI_AREA_SEWER_LOWER;
    case MAPUI_STAGE_5:
        if (room_no < 3 || room_no == 8) {
            return MAPUI_AREA_FACTORY_1F;
        }
        if ((((MapUiAreaGameState *)g_game_state)->event_flags & MAPUI_EVT_SCENARIO_B) && room_no == 3) {
            if (bitflag_test(&g_common_flags, MAPUI_COMMON_FLG_FACTORY_B1) != 0) {
                return MAPUI_AREA_FACTORY_B1;
            }
            return MAPUI_AREA_FACTORY_B2;
        }
        if (room_no == 5) {
            if (((MapUiAreaGameState *)g_game_state)->event_flags & MAPUI_EVT_SCENARIO_B) {
                if (bitflag_test(&g_common_flags, MAPUI_COMMON_FLG_LAB_DESCENT) != 0) {
                    return MAPUI_AREA_LAB_B4;
                }
            } else {
                if (bitflag_test(&g_common_flags, MAPUI_COMMON_FLG_LAB_DESCENT) != 0) {
                    return MAPUI_AREA_LAB_B5;
                }
            }
            if (bitflag_test(&g_common_flags, MAPUI_COMMON_FLG_FACTORY_LIFT) != 0) {
                return MAPUI_AREA_FACTORY_LIFT;
            }
        }
        if (room_no < 6) {
            return MAPUI_AREA_FACTORY_B1;
        }
        if (room_no == 9) {
            return MAPUI_AREA_FACTORY_LIFT;
        }
        return MAPUI_AREA_FACTORY_B2;
    case MAPUI_STAGE_6:
        if (room_no == 1) {
            if (((MapUiAreaGameState *)g_game_state)->prev_stage_room == MAPUI_PREV_ROOM_LAB_B4) {
                return MAPUI_AREA_LAB_B4;
            }
            return MAPUI_AREA_LAB_B5;
        }
        if (room_no == 3 && stage < 3) {
            return MAPUI_AREA_LAB_B4_SHAFT;
        }
        if (room_no == MAPUI_STG6_ROOM_SHAFT_EXIT && g_stat_saved_cam_cut == 1) {
            return MAPUI_AREA_LAB_B6;
        }
        if (room_no < 5) {
            return MAPUI_AREA_LAB_B4;
        }
        if (room_no == 5) {
            return MAPUI_AREA_LAB_B4_POWER;
        }
        if (room_no < MAPUI_STG6_ROOM_B5_END) {
            return MAPUI_AREA_LAB_B5;
        }
        return MAPUI_AREA_LAB_B6;
    case MAPUI_STAGE_7:
        if (bitflag_test(&g_common_flags, MAPUI_COMMON_FLG_TRAIN_CAR) != 0) {
            return MAPUI_AREA_TRAIN_CAR;
        }
        return MAPUI_AREA_TRAIN_PLATFORM;
    default:
        return MAPUI_AREA_STREET_A;
    }
}

s32 mapui_room_to_floor_slot(u32 area_idx, u32 room_no) {
    switch (area_idx) {
    case MAPUI_AREA_STREET_A:
        if (room_no < MAPUI_STREET_A_SPLIT_ROOM) {
            return room_no;
        }
        return room_no - MAPUI_STREET_A_HI_OFS;
    case MAPUI_AREA_RPD_1F:
        if (room_no == MAPUI_RPD_1F_ROOM_22) {
            return MAPUI_RPD_1F_SLOT_17;
        }
        return room_no;
    case MAPUI_AREA_RPD_2F:
        if (room_no == MAPUI_STG2_ROOM_CHIEF_2F) {
            return MAPUI_RPD_2F_CHIEF_SLOT;
        }
        if (room_no >= MAPUI_RPD_2F_SKIP_ROOM) {
            room_no--;
        }
        return room_no - 8;
    case MAPUI_AREA_RPD_3F:
        if (room_no == MAPUI_STG1_ROOM_BELL_B) {
            room_no = MAPUI_RPD_3F_BASE_ROOM;
        }
        return room_no - MAPUI_RPD_3F_BASE_ROOM;
    case MAPUI_AREA_RPD_B1:
        if (room_no == 8) {
            return 2;
        }
        if (room_no >= MAPUI_RPD_B1_HI_SPLIT) {
            return room_no - MAPUI_RPD_B1_HI_OFS;
        }
        if (room_no < MAPUI_STG2_ROOM_B1_START) {
            return room_no;
        }
        return room_no - MAPUI_RPD_B1_MID_OFS;
    case MAPUI_AREA_SEWER_UPPER:
        if (room_no >= 9) {
            return room_no - 3;
        }
        return room_no - 2;
    case MAPUI_AREA_SEWER_MID:
        if (room_no == 9) {
            return 4;
        }
        if (room_no == MAPUI_SEWER_ROOM_MID_11) {
            return 5;
        }
        return room_no;
    case MAPUI_AREA_SEWER_LOWER:
        if (room_no < 2) {
            return room_no;
        }
        if (room_no < 6) {
            return room_no - 1;
        }
        if (room_no < 9) {
            return room_no - 2;
        }
        if (room_no < MAPUI_SEWER_ROOM_MID_11) {
            return room_no - 3;
        }
        if (room_no >= MAPUI_SEWER_LOWER_DIRECT_MIN) {
            return room_no;
        }
    case MAPUI_AREA_STREET_B:
        return room_no - 4;
    case MAPUI_AREA_FACTORY_1F:
        if (room_no == 8) {
            return 3;
        }
        return room_no;
    case MAPUI_AREA_FACTORY_B1:
        return room_no - 3;
    case MAPUI_AREA_FACTORY_B2:
        if (room_no == 3) {
            return 0;
        }
        return room_no - 5;
    case MAPUI_AREA_FACTORY_LIFT:
        return room_no != 9;
    case MAPUI_AREA_LAB_B4:
        return room_no;
    case MAPUI_AREA_LAB_B4_SHAFT:
    case MAPUI_AREA_LAB_B4_POWER:
        return 0;
    case MAPUI_AREA_LAB_B5:
        if (room_no == 5) {
            return MAPUI_LAB_B5_SLOT_POWER;
        }
        if (room_no == 1) {
            return MAPUI_LAB_B5_SLOT_LIFT;
        }
        if (room_no == MAPUI_LAB_B5_ROOM_17) {
            return 2;
        }
        return room_no - 6;
    case MAPUI_AREA_LAB_B6:
        if (room_no == MAPUI_STG6_ROOM_SHAFT_EXIT) {
            return 6;
        }
        return room_no - MAPUI_STG6_ROOM_B5_END;
    case MAPUI_AREA_TRAIN_PLATFORM:
        return room_no;
    case MAPUI_AREA_TRAIN_CAR:
        return room_no != 3;
    }
    return 0;
}

void mapui_handle_quick_map_input(void) {

    MapUiQuickInputWork *bf = ((MapUiQuickInputWork *)g_stat_work);
    MapUiQuickInputGameState *g = ((MapUiQuickInputGameState *)g_game_state);

    switch (bf->substate) {
        case MAPUI_QUICK_BROWSE: {
            u32 prev = bf->area_idx;
            if (bf->blink_dir != 0) {
                if (bf->blink_val < STAT_BLINK_VAL_MIN) {
                    bf->blink_dir = 0;
                }
                bf->blink_val -= 4;
            } else {
                if (bf->blink_val >= MAPUI_BLINK_VAL_MAX) {
                    bf->blink_dir = 1;
                }
                bf->blink_val += 4;
            }
            if (((MapUiQuickInputGameState *)g_game_state)->game_flags < 0 && bf->area_idx >= MAPUI_AREA_RPD_1F) {
                if (g->pad_repeat & STAT_PAD_UP) {
                    if (k_mapui_floor_up_lut[bf->area_idx] >= MAPUI_AREA_RPD_1F &&
                        bitflag_test(g_map_visited_area_flags, k_mapui_floor_up_lut[bf->area_idx]) != 0) {
                        bf->area_idx = k_mapui_floor_up_lut[bf->area_idx];
                    }
                }
                if (g->pad_repeat & STAT_PAD_DOWN) {
                    if (k_mapui_floor_down_lut[bf->area_idx] >= MAPUI_AREA_RPD_1F &&
                        bitflag_test(g_map_visited_area_flags, k_mapui_floor_down_lut[bf->area_idx]) != 0) {
                        bf->area_idx = k_mapui_floor_down_lut[bf->area_idx];
                    }
                }
                if (prev != bf->area_idx) {
                    bf->substate = MAPUI_QUICK_RELOAD_FLOOR;
                    sndmgr_queue_sfx_3d(STAT_SFX_CURSOR_MOVE, NULL);
                    break;
                }
            }
            if (((MapUiQuickInputGameState *)g_game_state)->pad_trigger & STAT_TRIG_MAP_CLOSE) {
                sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
                bf->submode = 0;
            } else if (g->pad_trigger & STAT_TRIG_EXIT_ANY) {
                sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
                bf->submode = 0;
            }
            break;
        }
        case MAPUI_QUICK_RELOAD_FLOOR: {
            RECT r;
            prim_load_rom_tex(
                F5_PTR(void, (F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8)) + STAT_ARENA_WORK_ALIGN7_OFS) & ~7),
                &g_mapui_floor_bg_tex,
                k_mapui_floor_bg_tex_ids[((MapUiQuickFloorDesc *)g_mapui_floor_desc_tbl)[bf->area_idx].bg_tex_idx],
                1
            );
            r.x = MAPUI_BG_RECT_X;
            r.y = MAPUI_BG_RECT_Y;
            r.w = MAPUI_BG_RECT_W;
            r.h = MAPUI_BG_RECT_H;
            mapui_init_floor_sprites();
            bf->blink_dir = 0;
            bf->blink_val = 4;
            bf->substate = MAPUI_QUICK_BROWSE;
            break;
        }
    }
}

void mapui_open_quick_map(void) {

    MapUiQuickOpenWork *p = ((MapUiQuickOpenWork *)g_stat_work);
    RECT r;
    u32 idx;

    p->mode = 1;
    p->submode = 2;
    p->area_idx = mapui_room_to_area_index(((MapUiQuickOpenGameState *)g_game_state)->stage_no, ((MapUiQuickOpenGameState *)g_game_state)->room_no);
    idx = k_mapui_floor_bg_tex_ids[((MapUiQuickOpenFloorDesc *)g_mapui_floor_desc_tbl)[p->area_idx].bg_tex_idx];
    prim_load_rom_tex(F5_PTR(void, (F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8)) + STAT_ARENA_WORK_ALIGN7_OFS) & ~7), &g_mapui_floor_bg_tex, idx, 1);
    r.x = MAPUI_BG_RECT_X;
    r.y = MAPUI_BG_RECT_Y;
    r.w = MAPUI_BG_RECT_W;
    r.h = MAPUI_BG_RECT_H;
    p->scroll_x = 0;
    p->scroll_y = 0;
    mapui_init_floor_sprites();
    fade_start_channel(MAPUI_FADE_IN_START, MAPUI_FADE_IN_STEP, 7, 1);
    do {
        task_sleep(1);
        statdraw_render_bg_tile_grid();
        mapui_draw_current_floor();
    } while (fade_is_channel_done(0) == 0);
    sndmgr_queue_sfx_3d(STAT_SFX_MAP_OPEN, NULL);
}

void mapui_update_quick_map(void) {


    F5_FPTR_GET(k_mapui_quick_map_handlers[((MapUiQuickUpdateWork *)g_stat_work)->submode], k_mapui_quick_map_handlers_PcFn)();
    statdraw_render_bg_tile_grid();
    if (((MapUiQuickUpdateWork *)g_stat_work)->substate == 0) {
        mapui_draw_current_floor();
    }
}

void mapui_draw_highlight_floor(void) {


    MapUiHighlightSprt *spr = (MapUiHighlightSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STAT_ARENA_MAP_FLOOR_SPR_OFS);
    MapUiHighlightWork *m = ((MapUiHighlightWork *)g_stat_work);
    s16 col = MAPUI_CLUT_DEFAULT;
    s32 target_slot;
    MapUiHighlightRoomEntry *tbl;
    s32 i, x, y;
    u32 *p98;

    if (m->blink_dir != 0) {
        if (m->blink_val < STAT_BLINK_VAL_MIN) {
            sndmgr_queue_sfx_3d(STAT_SFX_MAP_PING, NULL);
            m->blink_dir = 0;
        }
        m->blink_val -= 4;
    } else {
        if (m->blink_val >= MAPUI_BLINK_VAL_MAX) {
            m->blink_dir = 1;
        }
        m->blink_val += 4;
    }

    spr += 3;
    i = 2;
    y = MAPUI_HL_HEADER_START_Y;
    x = MAPUI_HL_HEADER_START_X;
    target_slot = mapui_room_to_floor_slot(m->area_idx, k_mapui_highlight_room_lut[m->objective_idx]);
    tbl = F5_PTR_GET(((MapUiHighlightFloorDesc *)g_mapui_floor_desc_tbl)[m->area_idx].entries, MapUiHighlightRoomEntry);
    do {
        y -= 5;
        x -= MAPUI_HEADER_X_STEP;
        i--;
        prim_set_xy0(spr, x, y);
        ((MapUiHighlightGameStateHi *)g_game_state_hi)->dl_cursor = F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((MapUiHighlightGameStateHi *)g_game_state_hi)->dl_cursor), spr, 0, 0));
        spr++;
    } while (i != 0);

    i = ((MapUiHighlightFloorDesc *)g_mapui_floor_desc_tbl)[m->area_idx].count;
    p98 = (u32 *)g_map_visited_room_flags;
    do {
        i--;
        prim_set_xy0(spr, tbl[i].pos_x + m->scroll_x, tbl[i].pos_y + m->scroll_y);
        if ((F5_PTR_ADDR(spr) << 2) & 2U) { ((MapUiHighlightGameStateHi *)g_game_state_hi)->dl_cursor = 0; }
        if (m->area_idx == MAPUI_AREA_RPD_1F && i == MAPUI_RPD_SHUTTER_SLOT) {
            if (((MapUiHighlightGameState *)g_game_state)->room_no == i) {
                if (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_A) != 0) {
                    if (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_D) != 0) {
                        prim_set_uv0(spr, tbl[MAPUI_RPD_SHUTTER_SLOT].uv_x, MAPUI_RPD_SHUTTER_UV_A);
                        col = MAPUI_CLUT_SPECIAL_VISITED;
                    } else {
                        prim_set_uv0(spr, tbl[MAPUI_RPD_SHUTTER_SLOT].uv_x, MAPUI_RPD_SHUTTER_UV_B);
                        col = MAPUI_CLUT_HL_RPD_ALT;
                    }
                }
                if (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_B) != 0) {
                    if (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_C) != 0) {
                        prim_set_uv0(spr, tbl[i].uv_x, MAPUI_RPD_SHUTTER_UV_B);
                        col = MAPUI_CLUT_SPECIAL_VISITED;
                    } else {
                        prim_set_uv0(spr, tbl[i].uv_x, MAPUI_RPD_SHUTTER_UV_A);
                        col = MAPUI_CLUT_HL_RPD_ALT;
                    }
                }
                goto draw;
            }
            if (bitflag_test(p98, MAPUI_RPD_SHUTTER_VIS_BIT) != 0) {
                if (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_C) != 0) {
                    prim_set_uv0(spr, tbl[MAPUI_RPD_SHUTTER_SLOT].uv_x, MAPUI_RPD_SHUTTER_UV_B);
                    col = MAPUI_CLUT_HL_RPD_BLINK;
                    if (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_D) != 0) {
                        col = MAPUI_CLUT_VISITED;
                    }
                } else {
                    prim_set_uv0(spr, tbl[MAPUI_RPD_SHUTTER_SLOT].uv_x, MAPUI_RPD_SHUTTER_UV_A);
                    col = MAPUI_CLUT_UNVISITED;
                    if (bitflag_test(g_map_special_icon_flags, MAPUI_SPEC_BIT_SHUTTER_D) != 0) {
                        col = MAPUI_CLUT_HL_RPD_BLINK;
                    }
                }
                goto draw;
            }
        } else {
            if (bitflag_test(g_map_special_icon_flags, tbl[i].special_bit) != 0) {
                col = MAPUI_CLUT_SPECIAL_VISITED;
            } else {
                col = MAPUI_CLUT_VISITED;
            }
            if (i == target_slot) {
                if (m->blink_dir != 0) {
                    if (bitflag_test(g_map_special_icon_flags, tbl[i].special_bit) != 0) {
                        col = MAPUI_CLUT_SPECIAL_DIM;
                    } else {
                        col = MAPUI_CLUT_UNVISITED;
                    }
                    goto draw;
                }
                col += MAPUI_CLUT_ACTIVE_STEP;
                goto draw;
            }
            if (bitflag_test(&((u32 *)g_map_special_icon_flags)[1], ((MapUiHighlightFloorDesc *)g_mapui_floor_desc_tbl)[m->area_idx].flag) != 0) {
                if (bitflag_test(&((u32 *)g_map_special_icon_flags)[-5], tbl[i].visited_bit) == 0) {
                    u8 mask;
                    if (((MapUiHighlightGameStateHi *)g_game_state_hi)->player_char_id & 1) {
                        mask = tbl[i].claire_mask;
                    } else {
                        mask = tbl[i].leon_mask;
                    }
                    if (((mask & 1) == 0 || (((MapUiHighlightGameStateHi *)g_game_state_hi)->event_flags & MAPUI_EVT_SCENARIO_B)) &&
                        ((mask & 2) == 0 || !(((MapUiHighlightGameStateHi *)g_game_state_hi)->event_flags & MAPUI_EVT_SCENARIO_B))) {
                        if (bitflag_test(g_map_special_icon_flags, tbl[i].special_bit) != 0) {
                            col = MAPUI_CLUT_SPECIAL_DIM;
                        } else {
                            col = MAPUI_CLUT_UNVISITED;
                        }
                        goto draw;
                    }
                } else {
                    goto draw;
                }
            } else if (bitflag_test(&((u32 *)g_map_special_icon_flags)[-5], tbl[i].visited_bit) != 0) {
            draw:
                spr->clut = col;
                ((MapUiHighlightGameStateHi *)g_game_state_hi)->dl_cursor = F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((MapUiHighlightGameStateHi *)g_game_state_hi)->dl_cursor), spr, 0, 0));
            }
        }
        if ((F5_PTR_ADDR(spr) << 1) & 1U) { spr->clut = (s16)(((u32)i ^ 1)); spr->clut = 2; spr->clut = 3; }
        spr++;
    } while (i != 0);

    if (!(((MapUiHighlightGameState *)g_game_state)->event_flags & MAPUI_EVT_HIDE_MARKERS)) {
        mapui_draw_item_markers();
    }
}

void mapui_open_objective_map(void) {


    MapUiObjectiveWork *p = ((MapUiObjectiveWork *)g_stat_work);
    MapUiObjTexRect rect;
    u32 idx;

    p->mode = 1;
    p->blink_dir = 1;
    p->submode = 2;
    p->scroll_x = 0;
    p->scroll_y = 0;
    p->blink_val = STAT_BLINK_VAL_MIN;
    switch (p->objective_idx) {
    case MAPUI_OBJ_RPD_B1_A:
        p->area_idx = MAPUI_AREA_RPD_B1;
        break;
    case MAPUI_OBJ_RPD_B1_B:
        p->area_idx = MAPUI_AREA_RPD_B1;
        break;
    case MAPUI_OBJ_LAB_B5:
        p->area_idx = MAPUI_AREA_LAB_B5;
        break;
    case MAPUI_OBJ_RPD_2F_A:
    case MAPUI_OBJ_RPD_2F_B:
        p->area_idx = MAPUI_AREA_RPD_2F;
        break;
    }
    idx = k_mapui_floor_bg_tex_ids[((MapUiObjectiveFloorDesc *)g_mapui_floor_desc_tbl)[p->area_idx].bg_tex_idx];
    prim_load_rom_tex(F5_PTR(void, (F5_PTR_ADDR(F5_PTR_GET(g_arena_asset_work_buf, u8)) + STAT_ARENA_WORK_ALIGN7_OFS) & ~7), &g_mapui_floor_bg_tex, idx, 1);
    rect.x = MAPUI_BG_RECT_X;
    rect.y = MAPUI_BG_RECT_Y;
    rect.w = MAPUI_BG_RECT_W;
    rect.h = MAPUI_BG_RECT_H;
    mapui_init_floor_sprites();
    fade_start_channel(MAPUI_FADE_IN_START, MAPUI_FADE_IN_STEP, 7, 1);
    do {
        task_sleep(1);
        statdraw_render_bg_tile_grid();
        mapui_draw_highlight_floor();
    } while (fade_is_channel_done(0) == 0);
    sndmgr_queue_sfx_3d(STAT_SFX_MAP_OPEN, NULL);
    n64_sched_set_audio_pause(1);
}

void mapui_handle_objective_input(void) {


    if ((((MapUiObjInputGameState *)g_game_state)->pad_trigger & STAT_TRIG_EXIT_ANY) != 0) {
        sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
        g_stat_work_substate = 0;
    }
}

void mapui_update_objective_map(void) {

    F5_FPTR_GET(k_mapui_objective_map_handlers[g_stat_work_substate], k_mapui_objective_map_handlers_PcFn)();
    statdraw_render_bg_tile_grid();
    mapui_draw_highlight_floor();
}
