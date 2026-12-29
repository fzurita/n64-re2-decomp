/* game/ui/status_ui_draw.c (40 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Arena work buffer offsets for status UI primitive pools */
#define STATDRAW_ARENA_ITEMBOX_POLY_OFS  0x3B800
#define STATDRAW_ARENA_ECG_SPRT_OFS      0x3B800
#define STATDRAW_ARENA_ECG_SPRT_END_OFS  0x3B814
#define STATDRAW_ARENA_ECG_LINE_OFS      0x3B828
#define STATDRAW_ARENA_ITEMBOX_TILE_OFS  0x3B8F0
#define STATDRAW_ARENA_ITEMBOX_LINE_OFS  0x3B910
#define STATDRAW_ARENA_ITEMBOX_SPRT_OFS  0x3B970
#define STATDRAW_ARENA_PORTRAIT_PL_OFS   0x3BA28
#define STATDRAW_ARENA_PORTRAIT_PT_OFS   0x3BB2C
#define STATDRAW_ARENA_COMMON_BASE_A     0x3BB64
#define STATDRAW_ARENA_PREVIEW_SPRT_OFS  0x3BBF4
#define STATDRAW_ARENA_BG_GRID_SPRT_OFS  0x3BD48
#define STATDRAW_ARENA_COMMON_BASE_B     0x3C004
#define STATDRAW_ARENA_PICKUP_PHOTO_OFS  0x3F800
#define STATDRAW_ARENA_FILE_ARROW_OFS    0x3F800
#define STATDRAW_ARENA_FILE_PAGE_BG_OFS  0x3F900
#define STATDRAW_ARENA_EXAMINE_PHOTO_OFS 0x3FB00
#define STATDRAW_ARENA_PICKUP_TEX_OFS    0x44800

/* Sub-offsets relative to max(COMMON_BASE_A, COMMON_BASE_B) */
#define STATDRAW_SUB_EQUIP_BOX_OFS       0x640
#define STATDRAW_SUB_EQUIP_ITEMBOX_OFS   0x654
#define STATDRAW_SUB_INV_GRID_OFS        0x6CC
#define STATDRAW_SUB_MSG_BOX_OFS         0x758
#define STATDRAW_SUB_TOP_BAR_OFS         0x8AC
#define STATDRAW_SUB_ACTION_MENU_OFS     0x94C
#define STATDRAW_SUB_PRIMARY_CURSOR_OFS  0xA00
#define STATDRAW_SUB_COMBINE_CURSOR_OFS  0xA3C
#define STATDRAW_SUB_FILE_PAGE_TEX_OFS   0xA64

/* Primitive strides and pool counts */
#define STATDRAW_LINE_PRIM_SIZE          0x10
#define STATDRAW_SPRT_PRIM_SIZE          0x14
#define STATDRAW_FT4_PRIM_SIZE           0x28
#define STATDRAW_QTY_SLOT_STRIDE         0x50
#define STATDRAW_QTY_SPRITE_COUNT        0x50
#define STATDRAW_TILE_PRIM_CODE          0x60

/* PS1/GTE-style sprite RGB modulation levels and CLUT offsets */
#define STATDRAW_RGB_NEUTRAL             0x80
#define STATDRAW_RGB_DIM                 0x40
#define STATDRAW_RGB_DARK                0x30
#define STATDRAW_RGB_INACTIVE            0x28
#define STATDRAW_RGB_LINE_DIM_G          0x20
#define STATDRAW_RGB_LINE_PULSE_R_BASE   0x50
#define STATDRAW_RGB_LINE_PULSE_G_BASE   0x40
#define STATDRAW_CLUT_CURSOR_OFS         0x20
#define STATDRAW_CLUT_ARROW_OFS          0x40
#define STATDRAW_CLUT_HIGHLIGHT_OFS      0xC0
#define STATDRAW_CLUT_ICON_OFS           0x200
#define STATDRAW_CLUT_PORTRAIT_OFS       0x400

/* Status UI controller masks, SFX IDs, dialogue attributes, and fade params */
#define STATDRAW_PAD_SCROLL_UP           0x4008
#define STATDRAW_PAD_SCROLL_DOWN         0x1004
#define STATDRAW_PAD_FILE_NEXT           0x2000
#define STATDRAW_PAD_FILE_PREV           0x8000
#define STATDRAW_PAD_FILE_NAV            0xA000
#define STATDRAW_PAD_FILE_EXIT           0x3000

#define STATDRAW_SFX_PAGE_END            0x04040000
#define STATDRAW_SFX_CANCEL              0x04050000
#define STATDRAW_SFX_CONFIRM             0x04060000
#define STATDRAW_SFX_PAGE_TURN           0x04080000

#define STATDRAW_DLG_ATTR_PICKUP         0xAF0010
#define STATDRAW_DLG_FLAGS_PICKUP        0xE400
#define STATDRAW_FADE_SPEED_IN           0x200
#define STATDRAW_FADE_START_DARK         (-0x1800)
#define STATDRAW_STATUS_FLG_PARTNER      0x10000000

/* Item, inventory, and pickup constants */
#define STATDRAW_SPECIAL_ITEM_A          0x4E
#define STATDRAW_SPECIAL_ITEM_B          0x52
#define STATDRAW_ITEM_ID_EMPTY_NAME      0x64
#define STATDRAW_FILE_ITEM_BASE_ID       104
#define STATDRAW_EX_FILE_ITEM_BASE_ID    129
#define STATDRAW_EX_FILE_MAX_COUNT       16
#define STATDRAW_TWO_SLOT_ICON_FIRST     14
#define STATDRAW_TWO_SLOT_ICON_LAST      19
#define STATDRAW_TWO_SLOT_ICON_SEC_OFS   86
#define STATDRAW_ITEM_ICON_DATA_SIZE     0x4B0
#define STATDRAW_AMMO_ITEM_FIRST         20
#define STATDRAW_AMMO_ITEM_COUNT         12
#define STATDRAW_SPECIAL_INV_SLOT        10
#define STATDRAW_EQUIP_SLOT_NONE         0x80
#define STATDRAW_OMODEL_COUNT_U          0x20U
#define STATDRAW_AOT_FLAG_QUAD           0x80
#define STATDRAW_MSG_ACTIVE_FLAG         0x80
#define STATDRAW_PICKUP_FLAG_KILL_ESP    0x80
#define STATDRAW_PICKUP_ESP_BANK_MASK    0x60
#define STATDRAW_ITEM_ATTR_PERCENT_FLAG  0x80
#define STATDRAW_ITEM_ATTR_INF_FLAG      0x10
#define STATDRAW_ITEM_ATTR_TYPE_MASK     0x7F
#define STATDRAW_ITEM_ATTR_HIDE_QTY      4

/* Itembox panel layout & UV constants */
#define STATDRAW_BOX_SLOT_MASK           0x3F
#define STATDRAW_BOX_PULSE_MAX           0x3F
#define STATDRAW_BOX_BG_TILE_W           0xBF
#define STATDRAW_BOX_BG_TILE_H           0x29
#define STATDRAW_BOX_ARROW_U             0x12
#define STATDRAW_BOX_UP_PRESSED_V        0x64
#define STATDRAW_BOX_UP_IDLE_V           0x78
#define STATDRAW_BOX_DOWN_PRESSED_V      0x3C
#define STATDRAW_BOX_DOWN_IDLE_V         0x50
#define STATDRAW_BOX_ROW_STEP            0x14
#define STATDRAW_BOX_SCROLL_DY_UP        (-0x14)
#define STATDRAW_BOX_SCROLL_DY_DOWN      0x64
#define STATDRAW_BOX_ICON_UV_U           0x28
#define STATDRAW_BOX_ICON_UV_W_SINGLE    0x28
#define STATDRAW_BOX_ICON_UV_W_DOUBLE    0x50
#define STATDRAW_BOX_ICON_UV_H           0x1E
#define STATDRAW_BOX_ICON_DISP_W_SINGLE  0x18
#define STATDRAW_BOX_ICON_DISP_W_DOUBLE  0x30
#define STATDRAW_BOX_ICON_Y0_OFS         0x1B
#define STATDRAW_BOX_ICON_Y1_OFS         0x2E
#define STATDRAW_BOX_ICON_X0_OFS         0x92
#define STATDRAW_BOX_ICON_X1_OFS         0x93
#define STATDRAW_BOX_NAME_Y_OFS          0x1D
#define STATDRAW_BOX_LINE_X1_OFS         0xC4
#define STATDRAW_BOX_CURSOR_LINE_Y_OFS   0x42
#define STATDRAW_BOX_QTY_DY_DOWN         0x52
#define STATDRAW_BOX_QTY_DY_UP           (-0x26)
#define STATDRAW_EQUIP_QTY_SINGLE_X_OFS  0x14
#define STATDRAW_EQUIP_QTY_BOXMODE_X_OFS 0x36
#define STATDRAW_BOX_ROW_SPRT_BASE_IDX   20
#define STATDRAW_BOX_FRAME_SPRT_COUNT    16
#define STATDRAW_QTY_INV_SLOT_COUNT      13
#define STATDRAW_QTY_PERCENT_GLYPH_IDX   10
#define STATDRAW_QTY_BOX_SCROLL_POS_IDX  12
#define STATDRAW_QTY_BOX_ROW_POS_BASE    13
#define STATDRAW_DEC_HUNDREDS            100
#define STATDRAW_DEC_BASE                10
#define STATDRAW_PORTRAIT_PL_SPRT_COUNT  13
#define STATDRAW_PORTRAIT_PT_SPRT_COUNT  10
#define STATDRAW_MSG_BOX_SPRT_COUNT      17
#define STATDRAW_FILE_ARROW_UV_STEP      16
#define STATDRAW_FILE_ROW_SLOT_STRIDE    10

/* File viewer, text, slide, and 3D carousel constants */
#define STATDRAW_ASCII_CR                0xD
#define STATDRAW_FILE_MAX_LINES          15
#define STATDRAW_FILE_LINE_PITCH         0x11
#define STATDRAW_FILE_TEXT_FLAGS         0x4000
#define STATDRAW_FILE_BG_X               0x64
#define STATDRAW_FILE_BG_Y               0x3C
#define STATDRAW_FILE_END_SPRT_W         0x2A
#define STATDRAW_FILE_END_SPRT_H         0xE
#define STATDRAW_FILE_END_UV_U           0x38
#define STATDRAW_FILE_ARROW_UV_U         0x2A
#define STATDRAW_FILE_ARROW_UV_V         0xC
#define STATDRAW_FILE_ARROW_W            0xC
#define STATDRAW_FILE_ARROW_H            0xD
#define STATDRAW_FILE_ARROW_END_X        0x118
#define STATDRAW_FILE_ARROW_NEXT_X       0x11A
#define STATDRAW_FILE_ARROW_PREV_X       0xC
#define STATDRAW_FILE_ARROW_Y            0x6E
#define STATDRAW_FILE_RTN_VIEW_READ      0xD
#define STATDRAW_FILE_RTN_VIEW_END       0xE
#define STATDRAW_FILE_BLINK_MIN_U        0xAU
#define STATDRAW_FILE_BLINK_MAX_U        0x51U
#define STATDRAW_FILE_SLIDE_STEPS        0xB
#define STATDRAW_FILE_SLIDE_STEPS_U      0xBU
#define STATDRAW_FILE_PAGE_ENTER_RIGHT_X 0x138
#define STATDRAW_FILE_PAGE_ENTER_LEFT_X  (-0x106)
#define STATDRAW_FILE_PAGE_START_X       0x19
#define STATDRAW_FILE_PAGE_START_Y       0x1E
#define STATDRAW_FILE_BG_TEX_FULL_W      0x100
#define STATDRAW_FILE_BG_TEX_HALF_W      0x80
#define STATDRAW_FILE_ARROW_UV_BASE_U    0x1C
#define STATDRAW_FILE_ARROW_UV_STEP_U    0xE
#define STATDRAW_FILE_PICKUP_DIALOG_ID   0xA
#define STATDRAW_ROM_ID_FILE_ARROWS      0x15C2
#define STATDRAW_CAROUSEL_VIEWPORT_X     0x1C8
#define STATDRAW_CAROUSEL_VIEWPORT_Y_OFS 0x46
#define STATDRAW_CAROUSEL_PROJ_H         0xCF
#define STATDRAW_CAROUSEL_EYE_Y_BASE     0x21C
#define STATDRAW_CAROUSEL_EX_IDX_LO      11
#define STATDRAW_CAROUSEL_EX_IDX_HI      14

/* Pickup icon fly animation & examine photo dimensions */
#define STATDRAW_PHOTO_FULL_W            0x70
#define STATDRAW_PHOTO_FULL_H            0x48
#define STATDRAW_PHOTO_PICKUP_X_OFS      0x10
#define STATDRAW_PHOTO_EXAMINE_X_OFS     0x32
#define STATDRAW_PHOTO_Y_OFS             0xA
#define STATDRAW_PHOTO_FLY_MIN_W_CHK     0x2E
#define STATDRAW_PHOTO_FLY_MIN_W         0x2D
#define STATDRAW_PHOTO_FLY_MIN_H_CHK     0x1F
#define STATDRAW_PHOTO_FLY_MIN_H         0x1E
#define STATDRAW_PHOTO_FLY_DONE_STEPS    0x12
#define STATDRAW_SPECIAL_WAIT_FRAMES_U   0x33U

/* Cursor, portrait, frame, grid, and menu layout constants */
#define STATDRAW_QTY_DIGIT_UV_V          26
#define STATDRAW_QTY_INF_UV_BASE_U       96
#define STATDRAW_CURSOR_INIT_BLINK       0x32
#define STATDRAW_CURSOR_LOCKED_BLINK     0x3C
#define STATDRAW_CURSOR_BLINK_MIN        50
#define STATDRAW_CURSOR_BLINK_MAX        121
#define STATDRAW_COMBINE_INIT_BLINK      0x50
#define STATDRAW_COMBINE_BLINK_MIN       70
#define STATDRAW_COMBINE_BLINK_MAX       125
#define STATDRAW_INV_SLOT_STEP_X         40
#define STATDRAW_INV_SLOT_STEP_Y         30
#define STATDRAW_INV_SPECIAL_Y_OFS       38
#define STATDRAW_PORTRAIT_PL_ID_TOFU     13
#define STATDRAW_PORTRAIT_PL_ID_HUNK     12
#define STATDRAW_PORTRAIT_PL_ID_ALT_MIN  14
#define STATDRAW_PORTRAIT_UV_X_TOFU      42
#define STATDRAW_PORTRAIT_UV_X_ALT       44
#define STATDRAW_PORTRAIT_UV_X_HUNK      88
#define STATDRAW_PORTRAIT_UV_Y_TOFU      180
#define STATDRAW_PORTRAIT_UV_Y_0         200
#define STATDRAW_PORTRAIT_UV_Y_1         214
#define STATDRAW_PORTRAIT_UV_Y_2         235
#define STATDRAW_PORTRAIT_BASE_X_OFS     0x33
#define STATDRAW_PORTRAIT_BASE_Y_OFS     0xD
#define STATDRAW_MSG_BOX_INIT_Y          0xAA
#define STATDRAW_PREVIEW_INIT_Y          0x4E
#define STATDRAW_PREVIEW_EXT_COUNT       0x11
#define STATDRAW_PREVIEW_EXT_BOTTOM_Y    0x91
#define STATDRAW_PREVIEW_STD_BOTTOM_Y    0x55
#define STATDRAW_TOPBAR_INIT_X           0x3B
#define STATDRAW_TOPBAR_INIT_Y           0x10
#define STATDRAW_SUBMENU_OPT3_ALT_U      0x30
#define STATDRAW_SUBMENU_OPT0_ALT_U      0x68
#define STATDRAW_SUBMENU_OPT0_ALT_V      0x13
#define STATDRAW_SUBMENU_OPT0_STD_U      0xC0
#define STATDRAW_SUBMENU_OPT0_STD_V      0x38
#define STATDRAW_SUBMENU_INIT_X          0xA2
#define STATDRAW_SUBMENU_INIT_Y          0x46
#define STATDRAW_SUBMENU_EXTRA_Y         0x4D
#define STATDRAW_SUBMENU_STD_Y           0x38
#define STATDRAW_INV_GRID_INIT_X         0xDC
#define STATDRAW_INV_GRID_INIT_Y         0x46
#define STATDRAW_INV_GRID_ALT_UV_V       60
#define STATDRAW_INV_GRID_STD_UV_V       30
#define STATDRAW_INV_GRID_BOTTOM_BASE_Y  93
#define STATDRAW_INV_GRID_SLOT_ROW_HALF  15
#define STATDRAW_INV_GRID_FULL_W         80
#define STATDRAW_INV_GRID_SPECIAL_UV_U   80
#define STATDRAW_INV_GRID_SPECIAL_A_UV_V 90
#define STATDRAW_INV_GRID_SPECIAL_B_UV_V 120
#define STATDRAW_EQUIP_BOX_X_OFS         52
#define STATDRAW_EQUIP_BOX_Y_OFS         41
#define STATDRAW_EQUIP_ICON_SINGLE_X_OFS 20
#define STATDRAW_BG_GRID_TILE_COUNT      0x23
#define STATDRAW_BG_GRID_UV_U            0x50
#define STATDRAW_BG_GRID_UV_V            0x96
#define STATDRAW_BG_GRID_TILE_SIZE       0x30
#define STATDRAW_BG_GRID_START_Y         0xF0
#define STATDRAW_BG_GRID_START_X         0x150
#define STATDRAW_FILE_ARROW_STEP_X       186
#define STATDRAW_FILE_ARROW_BASE_X       19
#define STATDRAW_FILE_ARROW_ADJ_X        10
#define STATDRAW_FILE_ARROW_Y_OFS        54
#define STATDRAW_FILE_ARROW_UV_ACT_BASE  16
#define STATDRAW_FILE_ARROW_UV_IDLE_BASE 24

/* ECG monitor layout & scan animation constants */
#define STATDRAW_ECG_LINE_COUNT          0x20
#define STATDRAW_ECG_PHASE_MASK          0x7F
#define STATDRAW_ECG_WAVE_WIDTH_U        0x50U
#define STATDRAW_ECG_WAVE_X_OFS          0xC
#define STATDRAW_ECG_SCAN_INIT_X         0xA
#define STATDRAW_ECG_SCAN_INIT_Y         0x46
#define STATDRAW_ECG_INIT_X              58
#define STATDRAW_ECG_INIT_Y              29
#define STATDRAW_ECG_SCAN_MIN_X          0xB
#define STATDRAW_ECG_SCAN_SPAN_X_U       0x52U
#define STATDRAW_ECG_SCAN_MAX_X          0x81
#define STATDRAW_ECG_SCAN_LINE_Y1_OFS    0x23
#define STATDRAW_ECG_SCAN_RGB_BASE       0x10
#define STATDRAW_ECG_SCAN_SPAN_Y_U       0x21U
#define STATDRAW_ECG_SCAN_LINE_X1_OFS    0x5C
#define STATDRAW_ECG_SCAN_MIN_Y          (-0x14)
#define STATDRAW_ECG_LABEL_UV_STEP_U     0x2E
#define STATDRAW_ECG_LABEL_UV_V          0x23
#define STATDRAW_ECG_LABEL_X_OFS         0x2F
#define STATDRAW_ECG_LABEL_Y_OFS         0x19

typedef enum StatItemPickupStep {
    STAT_ITEM_PICKUP_WAIT_CLOSE     = 0,
    STAT_ITEM_PICKUP_WAIT_CHOICE    = 1,
    STAT_ITEM_PICKUP_FLY_ICON       = 2,
    STAT_ITEM_PICKUP_COMMIT         = 3,
    STAT_ITEM_PICKUP_CANCEL_DELAY_0 = 4,
    STAT_ITEM_PICKUP_CANCEL_DELAY_1 = 5,
    STAT_ITEM_PICKUP_CANCEL_DELAY_2 = 6,
    STAT_ITEM_PICKUP_CANCEL_DELAY_3 = 7,
    STAT_ITEM_PICKUP_CANCEL_DELAY_4 = 8,
    STAT_ITEM_PICKUP_CANCEL_DELAY_5 = 9,
    STAT_ITEM_PICKUP_CANCEL_DELAY_6 = 10,
    STAT_ITEM_PICKUP_CANCEL_DELAY_7 = 11,
    STAT_ITEM_PICKUP_CANCEL_DELAY_8 = 12,
    STAT_ITEM_PICKUP_CANCEL_DELAY_9 = 13,
    STAT_ITEM_PICKUP_CANCEL_DELAY_10 = 14,
    STAT_ITEM_PICKUP_CANCEL_DELAY_11 = 15,
    STAT_ITEM_PICKUP_CANCEL_DELAY_12 = 16,
    STAT_ITEM_PICKUP_CANCEL_DELAY_13 = 17,
    STAT_ITEM_PICKUP_CANCEL_DONE    = 18,
    STAT_ITEM_PICKUP_SPECIAL_WAIT   = 19,
    STAT_ITEM_PICKUP_SPECIAL_FLY    = 20
} StatItemPickupStep;

typedef enum StatFilePickupStep {
    STAT_FILE_PICKUP_READ           = 0,
    STAT_FILE_PICKUP_END_PROMPT     = 1,
    STAT_FILE_PICKUP_SLIDE_NEXT_OUT = 2,
    STAT_FILE_PICKUP_SLIDE_NEXT_IN  = 3,
    STAT_FILE_PICKUP_SLIDE_PREV_OUT = 4,
    STAT_FILE_PICKUP_SLIDE_PREV_IN  = 5,
    STAT_FILE_PICKUP_COMMIT         = 6
} StatFilePickupStep;

typedef enum StatEcgMonitorMode {
    STAT_ECG_MODE_WAVEFORM     = 0,
    STAT_ECG_MODE_HEAL_SCAN    = 1,
    STAT_ECG_MODE_POISON_SCAN  = 2,
    STAT_ECG_MODE_CAUTION_SCAN = 3
} StatEcgMonitorMode;

typedef struct {
    u8 id;
    u8 num;
    u8 size;
    u8 pad;
} BoxSlot;
typedef struct {
    u8 pad0[0x1825C];
    u16 pad_held;
    u8 pad1825E[0x95E6];
    BoxSlot box[64];
} StatItemboxGameState;
typedef struct {
    u8 pad0[0x204];
    s32 ot_fg;
    s32 ot_bg;
} StatItemboxOtHi;
typedef struct {
    u8 pad0[1];
    u8 routine_1;
    u8 routine_2;
    u8 pad03[0x21];
    u8 box_scroll_top;
    u8 box_scroll_ofs;
    u8 pad26[0x2A];
    s16 panel_x;
    s16 panel_y;
} StatItemboxWork;
typedef struct {
    u8 y_ofs;
    u8 r;
    u8 g;
    u8 b;
} StatItemboxTileColor;
typedef struct {
    u16 x;
    u16 y;
} Pos16;
typedef struct {
    u8 pad0[7];
    s8 prim_code;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} StatItemboxTilePrim;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad10[4];
} StatItemboxSprtPrim;
typedef struct {
    u8 pad0[0x11];
    s8 file_row;
    s8 file_col;
    u8 file_page;
} StatFileLoadWork;
typedef struct {
    u8 pad0[0x21944];
    u8 file_log[31];
    u8 ex_file_nibbles[16];
} StatFileLoadGameState;
typedef struct {
    u8 pad0[0x20F55];
    u8 pickup_item_id;
} StatPickupOpenGameState;
typedef struct {
    u8 routine_0;
    u8 routine_1;
    u8 routine_2;
    u8 pad03[0xE];
    u8 file_row;
    u8 file_col;
    u8 file_page;
    u8 pad14[5];
    u8 pickup_is_file;
    u8 pad1A[0x5C - 0x1A];
    s16 page_x;
} StatPickupOpenWork;
typedef struct {
    u8 routine_0;
    u8 routine_1;
    u8 pad2[0x17];
    u8 pickup_is_file;
} StatPickupUpdWork;
typedef struct {
    u8 item_type, item_id;
    u16 quantity;
    u8 pad4[4];
} StatPickupAotPayload;
typedef struct {
    u8 sce_type;
    u8 sat_flags;
    u8 pad2[0xA];
    StatPickupAotPayload rect_payload;
    StatPickupAotPayload quad_payload;
} StatPickupAotEntry;
typedef struct {
    u8 id;
    u8 qty;
    u8 size_flag;
    u8 pad;
} StatPickupInvSlot;
typedef struct {
    u8 pad0[0x18530];
    F5_PTR_CELL(StatPickupAotEntry) cur_pickup_aot;
    u8 pad18534[0x1528];
    s32 status_flg;
    u8 pad19A60[0x74F5];
    u8 pickup_item_id;
    u8 pad20F56[0x532];
    u8 max_inv_slots;
    u8 pad21489[0x38F];
    StatPickupInvSlot inv_slots[12];
} StatPickupCheckGameState;
typedef struct {
    u8 routine_0;
    u8 routine_1;
    u8 routine_2;
    u8 stack_flag;
    u8 pad4[0x13];
    u8 stack_slot_idx;
} StatPickupCheckWork;
typedef struct {
    u8 max_qty;
    u8 pad[7];
} StatPickupItemAttr;
typedef struct {
    u8 sce_type;
    u8 sat_flags;
    u8 pad2[0xA];
    u16 rect_payload_w0;
    u16 rect_payload_w1;
    u16 rect_payload_w2;
    u8 rect_omodel_idx;
    u8 rect_flags;
    u16 quad_payload_w0;
    u16 quad_payload_w1;
    u16 quad_payload_w2;
    u8 quad_omodel_idx;
    u8 quad_flags;
} StatItemEvtAot;
typedef struct {
    u16 item_arg;
    u16 quantity;
    u16 flag_bit;
    u8 omodel_idx;
    u8 pickup_flags;
} StatItemEvtPayload;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} StatItemHandleSlot;
typedef struct {
    u8 pad0[0x18530];
    F5_PTR_CELL(StatItemEvtAot) cur_pickup_aot;
    u8 pad18534[0x1528];
    s32 status_flg;
    u8 pad19A60[0x7E8];
    struct {
        s32 be_flg;
        u8 pad4[0x364];
    } omodel_array[32];
    u8 pad20F48[0xD];
    u8 pickup_item_id;
    u8 pad20F56[0x678];
    u16 last_pickup_arg;
    u8 pad215D0[0x28];
    s16 stage_id;
    u8 pad215FA[0x21E];
    StatItemHandleSlot inv[11];
} StatItemHandleGameState;
typedef struct {
    u8 pad0[0xD00C];
    u8 msg_status;
} StatPickupMsgWork;
typedef struct {
    u8 pad0;
    s8 routine_1;
    u8 routine_2;
    u8 stack_flag;
    u8 fly_timer;
    u8 pad5[0x12];
    u8 stack_slot_idx;
} StatItemHandleWork;
typedef struct {
    s8 start_x;
    s8 start_y;
    s8 vel_x;
    u8 fly_steps;
} StatPickupFlyTarget;
typedef struct {
    u8 pad[0x368];
} StatOmodelSlot;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    u8 padC[0x1C];
} StatFileBgSprtPrim;
typedef struct {
    u16 max_page;
    u16 bg_height;
} StatFileMetaEntry;
typedef struct {
    u8 pad0[0x18204];
    s32 ot_top;
    u8 pad18208[0x973C];
    u8 file_log[0x1F];
    u8 ex_file_nibbles[0x100];
} StatFileRenderGameState;
typedef struct {
    u8 pad0[2];
    u8 routine_2;
    u8 pad3[0xE];
    s8 file_row;
    s8 file_col;
    u8 file_page;
    u8 pad14[0x15];
    u8 arrow_blink_dir;
    u8 pad2A[0x32];
    s16 page_x;
    u16 page_y;
} StatFileRenderWork;
typedef struct {
    u8 sce_type;
    u8 sat_flags;
    u8 pad2[0xA];
    u16 rect_payload_w0;
    u16 rect_payload_w1;
    u16 rect_payload_w2;
    u8 rect_omodel_idx;
    u8 rect_flags;
    u16 quad_payload_w0;
    u16 quad_payload_w1;
    u16 quad_payload_w2;
    u8 quad_omodel_idx;
    u8 quad_flags;
} StatFileEvtAot;
typedef struct {
    u16 file_arg;
    u16 quantity;
    u16 flag_bit;
    u8 omodel_idx;
    u8 pickup_flags;
} StatFileEvtPayload;
typedef struct {
    u8 pad0[0x1825C];
    u16 pad_held;
    u8 pad1825E[0xA];
    u32 pad_trig;
    u8 pad1826C[0x2C4];
    F5_PTR_CELL(StatFileEvtAot) cur_pickup_aot;
    u8 pad18534[0x1508];
    s32 system_flg;
    u8 pad19A40[0x808];
    struct {
        s32 be_flg;
        u8 pad4[0x364];
    } omodel_array[32];
    u8 pad20F48[0x686];
    u16 last_pickup_arg;
    u8 pad215D0[0x28];
    s16 stage_id;
    u8 pad215FA[0x34A];
    u8 file_log[0x1F];
    u8 ex_file_nibbles[0x10];
} StatFileHandleGameState;
typedef struct {
    u8 pad0;
    s8 routine_1;
    u8 routine_2;
    u8 slide_step;
    u8 pad4[0xD];
    s8 file_row;
    s8 file_col;
    u8 file_page;
    u8 pad14[0x14];
    u8 arrow_blink_val;
    u8 arrow_blink_dir;
    u8 pad2A[0x32];
    s16 page_x;
} StatFileHandleWork;
typedef struct {
    u16 max_page;
    u16 bg_height;
} StatFileHandleMeta;
typedef struct {
    u8 id;
    u8 cnt;
    u8 flg;
    u8 pad;
} StatQtyInvSlot;
typedef struct {
    u8 max_qty;
    u8 examine_idx;
    u8 display_flags;
    u8 pad[5];
} StatQtyItemAttr;
typedef struct {
    s16 x;
    s16 y;
} StatQtyDigitPos;
typedef struct {
    u8 pad0[2];
    u8 routine_2;
    u8 pad3[5];
    u8 equip_slot_idx;
    u8 pad9[7];
    u8 screen_mode;
    u8 pad11[0x13];
    u8 box_scroll_top;
    s8 box_scroll_ofs;
    u8 pad26[0xE];
    s16 grid_x;
    s16 grid_y;
} StatQtyWork;
typedef struct {
    u8 pad0[0x1488];
    u8 max_slots;
    u8 pad1489[0x38F];
    StatQtyInvSlot slots[11];
    StatQtyInvSlot box[64];
} StatQtySaveHi;
typedef struct {
    u8 pad00[0xA];
    s16 clut_ofs;
    u8 pad0C[0x8];
} StatQtyDigitSprt;
typedef struct {
    u8 pad00[0x204];
    F5_PTR_CELL(void) ot_fg;
} StatQtyOtHi;
typedef struct {
    u8 u, v, w, h;
} StatUvRectU8;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    s32 prim_tail;
} StatPrimaryCursorSprt;
typedef struct {
    u8 pad0[0xE];
    s8 cursor_mode;
    u8 padF[0xD];
    s8 cursor_x_ofs;
    s8 cursor_y_ofs;
    s8 pulse_val;
    s8 pulse_dir;
    u8 pad20[0x8];
    s8 blink_val;
    s8 blink_dir;
} StatPrimaryCursorInitWork;
typedef struct {
    u16 x;
    u16 y;
} StatPosU16;
typedef struct {
    u8 raw[0x14];
} StatSprtRaw;
typedef struct {
    u8 pad0[2];
    u8 routine_2;
    u8 pad3[9];
    u8 cursor_slot;
    u8 padD[0x11];
    s8 pulse_val;
    s8 pulse_dir;
    u8 pad20[8];
    u8 blink_val;
    u8 blink_dir;
    u8 pad2A[0xA];
    s16 grid_x;
    s16 grid_y;
} StatPrimaryCursorWork;
typedef struct {
    u8 pad0[0x204];
    s32 ot_fg;
} StatPrimaryCursorOtHi;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} StatCombineCursorUv;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad1[4];
} StatCombineCursorSprt;
typedef struct {
    u8 pad0[0xE];
    u8 cursor_mode;
    u8 sub_mode;
    u8 pad10[0x10];
    s8 cursor_x_ofs;
    s8 cursor_y_ofs;
    s8 pulse_val;
    s8 pulse_dir;
    u8 pad24[6];
    s8 blink_val;
    s8 blink_dir;
} StatCombineCursorInitWork;
typedef struct {
    u8 pad[0x14];
} StatCombineSprtRaw;
typedef struct {
    u16 x;
    u16 y;
} StatCoordU16;
typedef struct {
    u8 pad0[0xD];
    u8 combine_slot;
    u8 pad0E[0x14];
    s8 pulse_val;
    s8 pulse_dir;
    u8 pad24[6];
    u8 blink_val;
    u8 blink_dir;
    u8 pad2C[8];
    s16 grid_x;
    s16 grid_y;
} StatCombineCursorWork;
typedef struct {
    u8 pad0[0x208];
    s32 ot_bg;
} StatCombineCursorOtHi;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} StatPortraitUv;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad10[4];
} StatPortraitInitSprt;
typedef struct {
    u8 pad0[0x19A88];
    u8 player_id;
} StatPortraitInitGameState;
typedef struct {
    u8 pad_0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad_10[4];
} StatPortraitSprt;
typedef struct {
    u8 pad_0[0x18204];
    s32 ot;
    u8 pad_18208[0x1854];
    s32 flags;
} StatPortraitGameState;
typedef struct {
    u8 pad_0[0x204];
    s32 ot;
} StatPortraitOtHi;
typedef struct {
    u8 pad_0[0x10];
    u8 flag_10;
    u8 pad_11[0x2B];
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
} StatPortraitWork;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad10[4];
} StatMsgBoxSprt;
typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} StatMsgBoxUv;
typedef struct {
    u8 pad0[0x38];
    s16 msg_box_x;
    s16 msg_box_y;
} StatMsgBoxInitWork;
typedef struct {
    u16 x;
    u16 y;
} StatMsgBoxPos;
typedef struct {
    u8 pad[0x204];
    s32 ot_fg;
} StatMsgBoxOtHi;
typedef struct {
    u8 pad[0x38];
    s16 msg_box_x;
    s16 msg_box_y;
} StatMsgBoxWork;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} StatPreviewUv;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad1[4];
} StatPreviewSprt;
typedef struct {
    u8 pad[0x4C];
    s16 preview_x;
    s16 preview_y;
} StatPreviewInitWork;
typedef struct {
    u8 pad[0x200];
    s32 ot_mid;
} StatPreviewOtHi;
typedef struct {
    u8 pad[0x4C];
    s16 preview_x;
    s16 preview_y;
} StatPreviewWork;
typedef struct {
    u8 pad0[0xE];
    u8 cursor_mode;
    u8 padF[0x35];
    s16 topbar_x;
    s16 topbar_y;
} StatTopBarInitWork;
typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} UvRect;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad10[4];
} StatTopBarInitSprt;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad10[4];
} StatTopBarSprt;
typedef struct {
    u8 pad0;
    u8 routine_1;
    u8 pad2[0xC];
    u8 cursor_mode;
    u8 padF;
    u8 screen_mode;
    u8 pad11[0x33];
    s16 topbar_x;
    s16 topbar_y;
} StatTopBarWork;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} StatSubmenuUv;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad10[4];
} StatSubmenuInitSprt;
typedef struct {
    u8 pad0[0xF];
    u8 submenu_idx;
    u8 pad10[0x48 - 0x10];
    s16 submenu_x;
    s16 submenu_y;
} StatSubmenuInitWork;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad10[4];
} StatSubmenuSprt;
typedef struct {
    u8 pad0[0xF];
    u8 submenu_idx;
    u8 pad10[0x38];
    s16 submenu_x;
    s16 submenu_y;
} StatSubmenuWork;
typedef struct {
    u8 pad0[0x200];
    s32 ot_mid;
} StatSubmenuOtHi;
typedef struct {
    u8 pad0[0x19A88];
    u8 player_id;
} StatInvGridInitGameState;
typedef struct {
    u8 pad0[0x34];
    s16 grid_x;
    s16 grid_y;
} StatInvGridInitWork;
typedef struct {
    u8 pad0[0xA];
    u16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u32 pad10;
} StatInvGridSprt;
typedef struct {
    s16 x;
    s16 y;
} StatInvGridPos;
typedef struct {
    u8 pad0[0x21488];
    u8 max_inv_slots;
    u8 pad21489[0x3B7];
    u8 special_item_id;
} StatInvGridGameState;
typedef struct {
    u8 pad0[0x204];
    F5_PTR_CELL(void) ot_fg;
} StatInvGridOtHi;
typedef struct {
    u8 pad0[0x1840];
    u8 special_item_id;
} StatInvGridSaveHi;
typedef struct {
    u8 pad0[0x10];
    u8 screen_mode;
    u8 pad11[0x23];
    s16 grid_x;
    s16 grid_y;
} StatInvGridWork;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 d;
} StatEquipBoxUv;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad1[4];
} StatEquipBoxInitSprt;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad10[4];
} StatEquipBoxSprt;
typedef struct {
    u8 pad0[8];
    u8 equip_slot_idx;
    u8 pad9[7];
    u8 screen_mode;
    u8 pad11[0x23];
    s16 grid_x;
    s16 grid_y;
} StatEquipBoxWork;
typedef struct {
    u8 size_flag;
    u8 pad1[3];
} StatEquipSlotRef;
typedef struct {
    u8 pad0[0x18204];
    s32 ot_top;
    u8 pad18208[0x9612];
    StatEquipSlotRef slots[1];
} StatEquipBoxGameState;
typedef struct { u8 pad0[0x204]; s32 ot_fg; } StatBgGridOtHi;
typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} StatEcgMonitorUv;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad10[4];
} StatEcgInitSprt;
typedef struct {
    u8 pad0[3];
    u8 prim_code;
    u8 pad4[0xC];
} StatEcgInitTile;
typedef struct {
    u8 pad0[0x3C];
    s16 ecg_x;
    s16 ecg_y;
    u8 pad40[0x20];
    s16 ecg_phase;
    u8 ecg_mode;
    u8 ecg_scan_done;
    s16 ecg_scan_x;
    s16 ecg_scan_y;
} StatEcgInitWork;
typedef struct {
    u8 r, g, b, a;
    s16 x0, y0, x1, y1;
    u8 padC[4];
} StatEcgLinePrim;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad10[4];
} StatEcgSprt;
typedef struct {
    u8 pad0[0x3C];
    u16 ecg_x;
    u16 ecg_y;
    u8 pad40[0x20];
    u16 ecg_phase;
    s8 ecg_mode;
    s8 ecg_scan_done;
    s16 ecg_scan_x;
    s16 ecg_scan_y;
} StatEcgWork;
typedef struct {
    u8 pad0[0x18204];
    F5_PTR_CELL(void) ot_top;
} StatEcgGameState;
typedef struct {
    u8 pad0[0x204];
    F5_PTR_CELL(void) ot_fg;
} StatEcgOtHi;
typedef struct {
    u8 r, g, b, dr, dg, db;
} StatEcgHealthColor;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad10[4];
} StatExaminePhotoSprt;
typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} StatExaminePhotoUv;
typedef struct { u8 pad0[0x18204]; s32 ot_top; u8 pad18208[0x330]; u8 photo_visible; } StatExaminePhotoGameState;
typedef struct { u8 pad0[0x4C]; s16 preview_x; s16 preview_y; } StatExaminePhotoWork;
typedef struct { u8 pad0[0x14]; } StatExamineSprtRaw;
typedef struct { u8 pad0[3]; s8 prim_code; u8 pad4[6]; s16 clut_ofs; F5_PTR_CELL(void) tex_ptr; u8 pad10[4]; } StatFileArrowSprt;
typedef struct {
    u8 pad0[0x204];
    s32 ot_fg;
} StatFileArrowOtHi;
typedef struct {
    u8 pad0[2];
    u8 routine_2;
    u8 pad3[0x49];
    u16 preview_x;
    u16 preview_y;
} StatFileArrowWork;
typedef struct {
    u8 raw[0x28];
} StatFileArrowRaw;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    F5_PTR_CELL(void) tex_ptr;
    u8 pad10[4];
} StatFilePageBgSprt;
typedef struct {
    u8 pad0[0x21944];
    u8 file_log[0x1F];
    u8 ex_file_nibbles[32];
} StatFilePageBgGameState;
typedef struct {
    u8 pad0[0x11];
    s8 file_row;
    s8 file_col;
    u8 pad13[0x49];
    s16 page_x;
    s16 page_y;
} StatFilePageBgWork;
typedef struct {
    u16 max_page;
    u16 bg_height;
} StatFilePageMeta;
typedef struct {
    u8 raw[0xAA0];
} StatFileCarouselSlot;
typedef struct {
    u8 pad0[0x11];
    s8 file_row;
    s8 file_col;
    u8 pad13[0x1B];
    s16 cam_scroll_y;
    u8 pad30[0x1E];
    u16 preview_y;
    u8 pad50[0x18];
    StatFileCarouselSlot arr[4];
} StatFileCarouselWork;
typedef struct {
    u8 pad0[0xB4];
    s32 model_ptr;
    u8 padB8[0x58];
} StatFileItemModelSlot;
typedef struct {
    u8 pad0[0xA8];
    s16 viewport_x;
    s16 viewport_y;
} StatGfxCameraState;
typedef struct {
    s32 eye_x;
    s32 eye_y;
} StatFileCamEye;
typedef struct {
    u8 pad0[0x21944];
    u8 file_log[32];
    u8 pad21964[7];
    u8 ex_file_count;
} StatFileCarouselGameState;

extern s32 g_stat_ui_main_tex;
extern s32 g_stat_ui_cursor_tex;
extern StatItemboxTileColor k_itembox_panel_tile_colors[2];
extern Pos16 k_itembox_panel_sprite_pos[25];
extern u16 g_itembox_cursor_pulse_dir;
extern s32 k_tag_file_txt;
extern F5_PTR_CELL(u16) k_statdraw_file_page_rom_ids[];
extern F5_PTR_CELL(u16) k_statdraw_ex_file_page_rom_ids[];
extern u8 g_stat_file_is_ex_mode;
extern u8 g_mode_ovl_base[];
extern s32 k_tag_status_itp;
extern u16 k_stat_item_icon_rom_ids[];
extern u16 k_stat_item_examine_tex_ids[];
extern s32 g_stat_examine_photo_tex;
typedef void (*StatPickupViewerHandler)(void);
extern F5_FPTR_CELL(StatPickupViewerHandler) k_statdraw_pickup_viewer_handlers[];
extern StatOmodelSlot g_omodel_item_slots[];
extern s32 g_item_picked_flags_a;
extern s32 g_item_picked_flags_b;
extern StatPickupMsgWork g_msg_work;
extern StatPickupFlyTarget k_statdraw_pickup_fly_targets[];
extern s16 g_statdraw_examine_photo_x;
extern s16 g_statdraw_examine_photo_y;
extern s32 g_statdraw_pickup_fly_vel_x;
extern s16 g_statdraw_pickup_fly_vel_y;
extern u8 g_statdraw_pickup_fly_step;
extern u8 k_statdraw_file_pickup_slide_steps[];
extern StatQtyDigitPos k_statdraw_qty_digit_pos[];
extern u8 g_statdraw_qty_digit_buf[4];
extern StatUvRectU8 k_statdraw_primary_cursor_uvs[3];
extern StatPosU16 k_statdraw_primary_cursor_pos[];
extern StatCombineCursorUv k_statdraw_combine_cursor_uvs[];
extern StatCoordU16 k_statdraw_combine_cursor_pos[];
extern StatPortraitUv g_statdraw_player_portrait_uvs[13];
extern StatPortraitUv k_statdraw_partner_portrait_uvs[10];
extern StatCoordU16 k_statdraw_player_portrait_pos[];
extern StatCoordU16 k_statdraw_partner_portrait_pos[];
extern StatMsgBoxUv k_statdraw_msg_box_frame_uvs[];
extern StatMsgBoxPos k_statdraw_msg_box_frame_pos[17];
extern StatPreviewUv k_statdraw_preview_frame_uvs[];
extern Pos16 g_statdraw_preview_frame_pos[];
extern UvRect k_statdraw_top_bar_uvs[8];
extern StatPosU16 k_statdraw_top_bar_pos[];
extern StatSubmenuUv g_statdraw_action_submenu_uvs[];
extern StatPosU16 g_statdraw_action_submenu_pos[];
extern StatUvRectU8 g_statdraw_inv_grid_frame_uvs[7];
extern StatInvGridPos g_statdraw_inv_grid_frame_pos[];
extern StatEquipBoxUv k_statdraw_equip_box_uvs[];
extern StatPosU16 k_statdraw_equip_box_pos[];
extern StatEcgMonitorUv k_statdraw_ecg_monitor_uvs[2];
extern StatEcgHealthColor k_statdraw_ecg_health_colors[];
extern F5_PTR_CELL(u8) k_statdraw_ecg_waveform_ptrs[];
extern StatExaminePhotoUv k_statdraw_examine_photo_uvs[8];
extern u8 g_stat_work_photo_state;
extern s32 g_n64_sched_audio_paused;
extern s32 g_statdraw_file_ui_tex;
extern s8 g_stat_work_file_sub_idx;
extern u16 k_statdraw_file_bg_tex_ids[];
extern StatFileItemModelSlot g_stat_file_item_slots[];
extern s32 g_stat_file_tag_selected_mdl;
extern s32 g_stat_file_tag_unselected_mdl;
extern StatFileCamEye g_statdraw_file_cam_eye;
extern s32 k_statdraw_file_cam_target;
extern StatGfxCameraState g_gfx_camera_state;

extern void *prim_draw_poly_ft4_quad(void *, u8 *, u8);
extern void *prim_draw_tile(void *, StatItemboxTilePrim *);
extern void prim_set_ft4_uv_wh(u8 *, s32, u16, s32, s32);
extern void prim_set_rgb0_tile(StatItemboxTilePrim *, s32, s32, s32);
extern void prim_set_tile_xy_wh(u8 *, u16, u16, u16, u16);
extern void prim_set_xy4(u8 *, s32, u16, u16, u16, s32, u16, u16, u16);
extern void statcore_draw_item_name(s32, s32, s32, s32);
extern void task_exit(void);
extern void fade_set_bg_clear_mode(s32, s32);
extern void fade_start_channel(s32, s32, s32, s32);
extern s32 fade_is_channel_done(s32);
extern void task_sleep(s32);
extern void n64_sched_set_audio_pause(s32);
extern void sndmgr_queue_sfx_3d(u32, s32 *);
extern u32 statcore_add_collected_file(s32);
extern s32 statcore_get_health_grade(void);
extern s32 msg_open_dialogue(u32, u16, s32, s32);
extern s32 statcore_is_two_slot_item(s32);
extern s32 statcore_find_or_count_empty(s32);
extern s32 esp_kill_by_bank_id(u8, u8, void *);
extern void bitflag_set(void *, u16);
extern void statcore_set_inv_slot(s32, s32, s32, s32);
extern void statmenu_insert_item_and_icon(s32, s32, void *);
extern s32 msg_printf_small(s32, u16, s32, s32, u8 *);
extern void prim_set_semi_trans_line(StatEcgInitTile *, s32);
extern void prim_set_sprt_uv_wh(void *, s32, s32, s32, s32);
extern void gfx_cam_set_projection(s32);
extern void gfx_cam_flush_state(void);
extern void *gfx_cam_emit_setup_dl(void *);
extern void camutil_set_lookat_matrix(StatFileCamEye *, void *);
extern void filemdl_transform_and_submit(void *, s32, s32);
void statdraw_render_all_qty_counts(void);
StatQtyDigitSprt *statdraw_emit_qty_digits(StatQtyDigitSprt *spr, u32 qty, u32 packed_xy, u32 attr_flags);
void statdraw_render_portraits(void);
void statdraw_render_msg_box_frame(void);
void statdraw_init_preview_frame(s32 is_extended);
void statdraw_render_preview_frame(s32 is_extended);
void statdraw_render_top_bar(void);
void statdraw_render_inv_grid_frame(void);
void statdraw_render_equip_box(void);
void statdraw_render_ecg_monitor(s32 health_grade);
void statdraw_init_examine_photo(s32 is_pickup_mode);
void statdraw_render_examine_photo(s32 is_pickup_mode);
void statdraw_init_file_page_bg(s32 tex_buf_addr);
void statdraw_file_pickup_fade_noop(void);

typedef union {
    s16 s;
    struct {
        u8 hi;
        u8 lo;
    } b;
} StatItemboxPulseVal;

extern StatItemboxPulseVal g_itembox_cursor_pulse_val;
extern F5_PTR_CELL(u8) g_arena_asset_work_buf;
extern u8 g_game_state[];
extern u8 g_game_state_hi[];
extern u8 g_game_state_save_hi[];
extern u8 g_stat_work[];
extern StatFileMetaEntry g_stat_file_meta_tbl[];
extern StatFileMetaEntry k_stat_ex_file_meta_tbl[];
extern u8 g_stat_item_attr_tbl[];
extern s16 g_statdraw_examine_photo_w;
extern s16 g_statdraw_examine_photo_h;
extern F5_PTR_CELL(u8) g_statdraw_file_line_ptrs[15];
extern F5_PTR_CELL(u8) g_statdraw_pickup_icon_buf;

extern void *prim_draw_line_f2(void *, void *);
extern void *prim_draw_sprt(void *, void *, s32, s32);
extern u8 *prim_load_rom_tex(void *, void *, u32, s32);
extern void prim_reset_rdp_cache(void);
extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
extern void prim_set_rgb0_sprt(void *, s32, s32, s32);
extern void prim_set_semi_trans_ft4(void *, s32);
extern void prim_set_sprt_wh(void *, u16, u16);
extern void prim_set_uv0(void *, u16, u16);
extern void prim_set_xy0(void *, u16, u16);
extern u16 rom_archive_load_entry(u16, u8 *, s32, void *);

void statdraw_render_itembox_panel(void) {

    StatItemboxTilePrim *tile = (StatItemboxTilePrim *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_ITEMBOX_TILE_OFS);
    u8 *line = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_ITEMBOX_LINE_OFS;
    u8 *poly = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_ITEMBOX_POLY_OFS;
    u8 *poly_start = poly;
    StatItemboxSprtPrim *spr = (StatItemboxSprtPrim *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_ITEMBOX_SPRT_OFS);
    StatItemboxWork *m = (StatItemboxWork *)g_stat_work;
    StatItemboxGameState *g = (StatItemboxGameState *)g_game_state;
    s32 bx = m->panel_x;
    s32 by = m->panel_y;
    s32 i;
    s32 dy;
    s32 idx_off;
    s32 w;

    if (g_itembox_cursor_pulse_dir != 0) {
        g_itembox_cursor_pulse_val.s -= 2;
    } else {
        g_itembox_cursor_pulse_val.s += 2;
    }
    if (g_itembox_cursor_pulse_val.s >= STATDRAW_BOX_PULSE_MAX) {
        g_itembox_cursor_pulse_val.s = STATDRAW_BOX_PULSE_MAX;
        g_itembox_cursor_pulse_dir = 1;
    }
    if (g_itembox_cursor_pulse_val.s <= 0) {
        g_itembox_cursor_pulse_val.s = 0;
        g_itembox_cursor_pulse_dir = 0;
    }
    i = 2;
    do {
        i--;
        tile->x = bx + 6;
        tile->y = k_itembox_panel_tile_colors[i].y_ofs + by;
        tile->w = STATDRAW_BOX_BG_TILE_W;
        tile->h = STATDRAW_BOX_BG_TILE_H;
        prim_set_rgb0_tile(tile, k_itembox_panel_tile_colors[i].r, k_itembox_panel_tile_colors[i].g, k_itembox_panel_tile_colors[i].b);
        tile++;
    } while (i != 0);
    prim_set_xy0(spr, k_itembox_panel_sprite_pos[24].x + bx, k_itembox_panel_sprite_pos[24].y + by);
    F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_cursor_tex);
    spr->clut_ofs = STATDRAW_CLUT_HIGHLIGHT_OFS;
    if (m->routine_1 == 2) {
        prim_set_rgb0_ft4(spr, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
    } else {
        prim_set_rgb0_ft4(spr, STATDRAW_RGB_DIM, STATDRAW_RGB_DIM, STATDRAW_RGB_DIM);
    }
    spr++;
    prim_set_xy0(spr, k_itembox_panel_sprite_pos[23].x + bx, k_itembox_panel_sprite_pos[23].y + by);
    F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_main_tex);
    spr->clut_ofs = 0;
    spr++;
    prim_set_xy0(spr, k_itembox_panel_sprite_pos[22].x + bx, k_itembox_panel_sprite_pos[22].y + by);
    if ((g->pad_held & STATDRAW_PAD_SCROLL_UP) && m->routine_2 != 0) {
        prim_set_uv0(spr, STATDRAW_BOX_ARROW_U, STATDRAW_BOX_UP_PRESSED_V);
    } else {
        prim_set_uv0(spr, STATDRAW_BOX_ARROW_U, STATDRAW_BOX_UP_IDLE_V);
    }
    spr++;
    prim_set_xy0(spr, k_itembox_panel_sprite_pos[21].x + bx, k_itembox_panel_sprite_pos[21].y + by);
    if ((g->pad_held & STATDRAW_PAD_SCROLL_DOWN) && m->routine_2 != 0) {
        prim_set_uv0(spr, STATDRAW_BOX_ARROW_U, STATDRAW_BOX_DOWN_PRESSED_V);
    } else {
        prim_set_uv0(spr, STATDRAW_BOX_ARROW_U, STATDRAW_BOX_DOWN_IDLE_V);
    }
    spr++;
    i = 5;
    do {
        i--;
        prim_set_xy0(spr, k_itembox_panel_sprite_pos[STATDRAW_BOX_ROW_SPRT_BASE_IDX - i].x + bx, k_itembox_panel_sprite_pos[STATDRAW_BOX_ROW_SPRT_BASE_IDX - i].y + by + (((m->box_scroll_top + i) & STATDRAW_BOX_SLOT_MASK) * 2));
        spr++;
    } while (i != 0);
    i = STATDRAW_BOX_FRAME_SPRT_COUNT;
    do {
        i--;
        prim_set_xy0(spr++, k_itembox_panel_sprite_pos[i].x + bx, k_itembox_panel_sprite_pos[i].y + by);
    } while (i != 0);
    if (m->routine_2 == 2 || m->routine_2 == 3) {
        if (m->routine_2 == 2) {
            dy = STATDRAW_BOX_SCROLL_DY_UP;
            idx_off = -1;
        }
        if (m->routine_2 == 3) {
            dy = STATDRAW_BOX_SCROLL_DY_DOWN;
            idx_off = 5;
        }
        if (g->box[(m->box_scroll_top + idx_off) & STATDRAW_BOX_SLOT_MASK].size != 0) {
            prim_set_ft4_uv_wh(poly, STATDRAW_BOX_ICON_UV_U, 0, STATDRAW_BOX_ICON_UV_W_DOUBLE, STATDRAW_BOX_ICON_UV_H);
            w = STATDRAW_BOX_ICON_DISP_W_DOUBLE;
        } else {
            prim_set_ft4_uv_wh(poly, STATDRAW_BOX_ICON_UV_U, 0, STATDRAW_BOX_ICON_UV_W_SINGLE, STATDRAW_BOX_ICON_UV_H);
            w = STATDRAW_BOX_ICON_DISP_W_SINGLE;
        }
        {
            s32 y0 = dy + STATDRAW_BOX_ICON_Y0_OFS;
            s32 y1 = dy + STATDRAW_BOX_ICON_Y1_OFS;
            prim_set_xy4(poly,
                (u16)(m->panel_x + STATDRAW_BOX_ICON_X0_OFS), (s8)m->box_scroll_ofs + (m->panel_y + y0),
                m->panel_x + w + STATDRAW_BOX_ICON_X1_OFS, (s8)m->box_scroll_ofs + (m->panel_y + y0),
                (u16)(m->panel_x + STATDRAW_BOX_ICON_X0_OFS), (s8)m->box_scroll_ofs + (m->panel_y + y1),
                m->panel_x + w + STATDRAW_BOX_ICON_X1_OFS, (s8)m->box_scroll_ofs + (m->panel_y + y1));
        }
    } else {
        poly_start += STATDRAW_FT4_PRIM_SIZE;
    }
    poly += STATDRAW_FT4_PRIM_SIZE;
    {
        s32 bx92;
        s32 by1D;
        i = 5;
        bx92 = (u16)(bx + STATDRAW_BOX_ICON_X0_OFS);
        by1D = by + STATDRAW_BOX_NAME_Y_OFS;
        do {
                s32 y0;
            s32 y1;
            i--;
            if (g->box[(m->box_scroll_top + i) & STATDRAW_BOX_SLOT_MASK].size != 0) {
                prim_set_ft4_uv_wh(poly, STATDRAW_BOX_ICON_UV_U, (i + 1) * STATDRAW_BOX_ICON_UV_H, STATDRAW_BOX_ICON_UV_W_DOUBLE, STATDRAW_BOX_ICON_UV_H);
                w = STATDRAW_BOX_ICON_DISP_W_DOUBLE;
            } else {
                prim_set_ft4_uv_wh(poly, STATDRAW_BOX_ICON_UV_U, (i + 1) * STATDRAW_BOX_ICON_UV_H, STATDRAW_BOX_ICON_UV_W_SINGLE, STATDRAW_BOX_ICON_UV_H);
                w = STATDRAW_BOX_ICON_DISP_W_SINGLE;
            }
            y0 = i * STATDRAW_BOX_ROW_STEP + STATDRAW_BOX_ICON_Y0_OFS;
            y1 = i * STATDRAW_BOX_ROW_STEP + STATDRAW_BOX_ICON_Y1_OFS;
            prim_set_xy4(poly,
                bx92, (s8)m->box_scroll_ofs + (by + y0),
                bx + w + STATDRAW_BOX_ICON_X1_OFS, (s8)m->box_scroll_ofs + (by + y0),
                bx92, (s8)m->box_scroll_ofs + (by + y1),
                bx + w + STATDRAW_BOX_ICON_X1_OFS, (s8)m->box_scroll_ofs + (by + y1));
            poly += STATDRAW_FT4_PRIM_SIZE;
            if (g->box[(i + m->box_scroll_top) & STATDRAW_BOX_SLOT_MASK].id != 0) {
                statcore_draw_item_name(bx + 7, (by1D + i * STATDRAW_BOX_ROW_STEP) + (s8)m->box_scroll_ofs, 6, g->box[(i + m->box_scroll_top) & STATDRAW_BOX_SLOT_MASK].id);
            } else {
                statcore_draw_item_name(bx + 7, (i * STATDRAW_BOX_ROW_STEP + by1D) + (s8)m->box_scroll_ofs, 6, STATDRAW_ITEM_ID_EMPTY_NAME);
            }
        } while (i != 0);
    }
    {
        s32 dy2 = (STATDRAW_BOX_SLOT_MASK - ((m->box_scroll_top - 4) & STATDRAW_BOX_SLOT_MASK)) * STATDRAW_BOX_ROW_STEP + 7;
        s32 y = by + dy2;
        u32 t;
        prim_set_tile_xy_wh(line, bx + 5, (s8)m->box_scroll_ofs + y, bx + STATDRAW_BOX_LINE_X1_OFS, (s8)m->box_scroll_ofs + y);
        t = (m->box_scroll_top + 2) & STATDRAW_BOX_SLOT_MASK;
        if (t < 5 || t == STATDRAW_BOX_SLOT_MASK) {
            line += STATDRAW_LINE_PRIM_SIZE;
        }
    }
    i = 2;
    do {
        i--;
        prim_set_tile_xy_wh(line, bx + 5, by + (i * STATDRAW_BOX_ROW_STEP + STATDRAW_BOX_CURSOR_LINE_Y_OFS), bx + STATDRAW_BOX_LINE_X1_OFS, by + (i * STATDRAW_BOX_ROW_STEP + STATDRAW_BOX_CURSOR_LINE_Y_OFS));
        if (m->routine_2 != 0) {
            prim_set_rgb0_sprt(line, (g_itembox_cursor_pulse_val.b.lo + STATDRAW_RGB_LINE_PULSE_R_BASE) & BYTE_MASK, (g_itembox_cursor_pulse_val.b.lo + STATDRAW_RGB_LINE_PULSE_G_BASE) & BYTE_MASK, g_itembox_cursor_pulse_val.b.lo & BIT_MASK_5);
        } else {
            prim_set_rgb0_sprt(line, STATDRAW_RGB_DARK, STATDRAW_RGB_LINE_DIM_G, 8);
        }
        line += STATDRAW_LINE_PRIM_SIZE;
    } while (i != 0);
    prim_reset_rdp_cache();
    do {
        poly -= STATDRAW_FT4_PRIM_SIZE;
        ((StatItemboxOtHi *)g_game_state_hi)->ot_fg = F5_PTR_ADDR(prim_draw_poly_ft4_quad(F5_PTR(void, ((StatItemboxOtHi *)g_game_state_hi)->ot_fg), poly, 0));
    } while (poly > poly_start);
    do {
        spr--;
        prim_reset_rdp_cache();
        ((StatItemboxOtHi *)g_game_state_hi)->ot_bg = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatItemboxOtHi *)g_game_state_hi)->ot_bg), spr, 0, 0));
    } while ((u8 *)spr > F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_ITEMBOX_SPRT_OFS);
    do {
        line -= STATDRAW_LINE_PRIM_SIZE;
        ((StatItemboxOtHi *)g_game_state_hi)->ot_fg = (s32)F5_PTR_ADDR(prim_draw_line_f2(F5_PTR(void, ((StatItemboxOtHi *)g_game_state_hi)->ot_fg), line));
    } while (line > F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_ITEMBOX_LINE_OFS);
    prim_reset_rdp_cache();
    do {
        tile--;
        tile->prim_code = STATDRAW_TILE_PRIM_CODE;
        ((StatItemboxOtHi *)g_game_state_hi)->ot_bg = F5_PTR_ADDR(prim_draw_tile(F5_PTR(void, ((StatItemboxOtHi *)g_game_state_hi)->ot_bg), tile));
    } while ((u8 *)tile > F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_ITEMBOX_TILE_OFS);
}

void statdraw_load_file_page_text(void) {

    StatFileLoadWork *bf = (StatFileLoadWork *)g_stat_work;
    s32 i;
    u8 idx;
    u16 *entry;
    u8 *p;
    u8 *end;

    for (i = STATDRAW_FILE_MAX_LINES - 1; i >= 0; i--) {
        F5_PTR_SET(g_statdraw_file_line_ptrs[i], u8, NULL);
    }
    if (g_stat_file_is_ex_mode == 0) {
        idx = ((StatFileLoadGameState *)g_game_state)->file_log[bf->file_row * 8 + bf->file_col];
        entry = F5_PTR_GET(k_statdraw_file_page_rom_ids[idx], u16);
    } else {
        s8 x = (u8)bf->file_col;
        u8 q = x / 2;
        u8 r = x % 2;
        if (r == 0) {
            idx = ((StatFileLoadGameState *)g_game_state)->ex_file_nibbles[q] >> 4;
        } else {
            idx = ((StatFileLoadGameState *)g_game_state)->ex_file_nibbles[q] & BIT_MASK_4;
        }
        entry = F5_PTR_GET(k_statdraw_ex_file_page_rom_ids[idx], u16);
    }
    end = g_mode_ovl_base + rom_archive_load_entry(entry[bf->file_page], g_mode_ovl_base, 0, &k_tag_file_txt);
    p = g_mode_ovl_base;
    i = 0;
    while (p < end) {
        F5_PTR_SET(g_statdraw_file_line_ptrs[i++], u8, p);
        while (p < end && *p != STATDRAW_ASCII_CR) {
            p++;
        }
        if (p >= end) {
            break;
        }
        if (*p == STATDRAW_ASCII_CR) {
            *p = 0;
            p += 2;
        }
    }
    if (i >= STATDRAW_FILE_MAX_LINES) {
        task_exit();
    }
    *p = 0;
}

void statdraw_open_pickup_viewer(void) {

    StatPickupOpenWork *m = (StatPickupOpenWork *)g_stat_work;

    if (((StatPickupOpenGameState *)g_game_state)->pickup_item_id < STATDRAW_FILE_ITEM_BASE_ID) {
        u8 *ptr;
        m->routine_0 = 1;
        m->routine_1 = 2;
        m->pickup_is_file = 0;
        ptr = prim_load_rom_tex(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_PICKUP_TEX_OFS, &g_stat_examine_photo_tex, k_stat_item_examine_tex_ids[((StatPickupOpenGameState *)g_game_state)->pickup_item_id], 1);
        F5_PTR_SET(g_statdraw_pickup_icon_buf, u8, ptr);
        rom_archive_load_entry(k_stat_item_icon_rom_ids[((StatPickupOpenGameState *)g_game_state)->pickup_item_id], ptr, 0, &k_tag_status_itp);
        if (((StatPickupOpenGameState *)g_game_state)->pickup_item_id >= STATDRAW_TWO_SLOT_ICON_FIRST && ((StatPickupOpenGameState *)g_game_state)->pickup_item_id <= STATDRAW_TWO_SLOT_ICON_LAST) {
            rom_archive_load_entry(k_stat_item_icon_rom_ids[((StatPickupOpenGameState *)g_game_state)->pickup_item_id + STATDRAW_TWO_SLOT_ICON_SEC_OFS], F5_PTR_GET(g_statdraw_pickup_icon_buf, u8) + STATDRAW_ITEM_ICON_DATA_SIZE, 0, &k_tag_status_itp);
        }
        statdraw_init_examine_photo(1);
        statdraw_init_preview_frame(0);
        fade_start_channel(STATDRAW_FADE_SPEED_IN, STATDRAW_FADE_START_DARK, 7, 1);
        do {
            task_sleep(1);
            statdraw_render_msg_box_frame();
            statdraw_render_inv_grid_frame();
            statdraw_render_equip_box();
            statdraw_render_ecg_monitor(statcore_get_health_grade());
            statdraw_render_portraits();
            statdraw_render_preview_frame(0);
            statdraw_render_top_bar();
            statdraw_render_all_qty_counts();
            statdraw_render_examine_photo(1);
        } while (fade_is_channel_done(0) == 0);
    } else {
        u32 v = statcore_add_collected_file(((StatPickupOpenGameState *)g_game_state)->pickup_item_id - STATDRAW_FILE_ITEM_BASE_ID);
        u8 *b;
        u8 *a;
        m->file_row = v >> 3;
        m->file_col = v & 7;
        m->file_page = 0;
        m->pickup_is_file = 1;
        if ((u8)(((StatPickupOpenGameState *)g_game_state)->pickup_item_id - STATDRAW_EX_FILE_ITEM_BASE_ID) < STATDRAW_EX_FILE_MAX_COUNT) {
            u8 one = 1 | ((F5_PTR_ADDR(m) << 1) & 1U);
            m->file_row = 3;
            m->file_col = v;
            g_stat_file_is_ex_mode = one;
        } else {
            g_stat_file_is_ex_mode = 0;
        }
        statdraw_load_file_page_text();
        fade_set_bg_clear_mode(2, 1);
        b = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
        a = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
        if (a < b) {
            a = b;
        }
        statdraw_init_file_page_bg((s32)F5_PTR_ADDR(a + STATDRAW_SUB_FILE_PAGE_TEX_OFS));
        m->page_x = STATDRAW_FILE_PAGE_ENTER_RIGHT_X;
        m->routine_0 = 1;
        m->routine_1 = 4;
        m->routine_2 = STAT_FILE_PICKUP_SLIDE_NEXT_IN;
        fade_start_channel(STATDRAW_FADE_SPEED_IN, STATDRAW_FADE_START_DARK, 7, 1);
        do {
            task_sleep(1);
            statdraw_file_pickup_fade_noop();
        } while (fade_is_channel_done(0) == 0);
        sndmgr_queue_sfx_3d(STATDRAW_SFX_PAGE_TURN, 0);
    }
    n64_sched_set_audio_pause(1);
}

void statdraw_update_pickup_viewer(void) {

    F5_FPTR_GET(k_statdraw_pickup_viewer_handlers[((StatPickupUpdWork *)g_stat_work)->routine_1], StatPickupViewerHandler)();
    if (((StatPickupUpdWork *)g_stat_work)->pickup_is_file == 0) {
        statdraw_render_msg_box_frame();
        statdraw_render_inv_grid_frame();
        statdraw_render_equip_box();
        statdraw_render_ecg_monitor(statcore_get_health_grade());
        statdraw_render_portraits();
        statdraw_render_preview_frame(0);
        statdraw_render_top_bar();
        statdraw_render_all_qty_counts();
        statdraw_render_examine_photo(1);
    }
}

void statdraw_check_pickup_space(void) {

    s32 free_cnt = statcore_find_or_count_empty(1);
    u32 i = 0;
    StatPickupAotPayload *p = (F5_PTR_GET(((StatPickupCheckGameState *)g_game_state)->cur_pickup_aot, StatPickupAotEntry)->sat_flags & STATDRAW_AOT_FLAG_QUAD) ? &F5_PTR_GET(((StatPickupCheckGameState *)g_game_state)->cur_pickup_aot, StatPickupAotEntry)->quad_payload : &F5_PTR_GET(((StatPickupCheckGameState *)g_game_state)->cur_pickup_aot, StatPickupAotEntry)->rect_payload;
    s32 special = STATDRAW_SPECIAL_ITEM_A;

    if (((StatPickupCheckGameState *)g_game_state)->status_flg >= 0) {
        special = STATDRAW_SPECIAL_ITEM_B;
    }
    if (((StatPickupCheckGameState *)g_game_state)->pickup_item_id == special) {
        ((StatPickupCheckWork *)g_stat_work)->routine_1 = 3;
        ((StatPickupCheckWork *)g_stat_work)->routine_2 = STAT_ITEM_PICKUP_SPECIAL_WAIT;
        ((StatPickupCheckWork *)g_stat_work)->stack_flag = 0;
        return;
    }
    if ((u32)(((StatPickupCheckGameState *)g_game_state)->pickup_item_id - STATDRAW_AMMO_ITEM_FIRST) < STATDRAW_AMMO_ITEM_COUNT) {
        do {
            if (((StatPickupCheckGameState *)g_game_state)->pickup_item_id == ((StatPickupCheckGameState *)g_game_state)->inv_slots[i].id) {
                if ((((StatPickupItemAttr *)g_stat_item_attr_tbl)[((StatPickupCheckGameState *)g_game_state)->inv_slots[i].id].max_qty - p->quantity) >= ((StatPickupCheckGameState *)g_game_state)->inv_slots[i].qty) {
                    ((StatPickupCheckWork *)g_stat_work)->stack_slot_idx = i;
                    ((StatPickupCheckWork *)g_stat_work)->stack_flag = 1;
                    goto do_ok;
                }
            }
            i++;
        } while (i < ((StatPickupCheckGameState *)g_game_state)->max_inv_slots);
    }
    if (free_cnt > 0) {
        if (free_cnt == 1 && statcore_is_two_slot_item(((StatPickupCheckGameState *)g_game_state)->pickup_item_id) != 0) {
            msg_open_dialogue(STATDRAW_DLG_ATTR_PICKUP, STATDRAW_DLG_FLAGS_PICKUP, 4, 0);
        } else {
do_ok:
            msg_open_dialogue(STATDRAW_DLG_ATTR_PICKUP, STATDRAW_DLG_FLAGS_PICKUP, 0, 0);
            ((StatPickupCheckWork *)g_stat_work)->routine_2 = STAT_ITEM_PICKUP_WAIT_CHOICE;
        }
    } else {
        msg_open_dialogue(STATDRAW_DLG_ATTR_PICKUP, STATDRAW_DLG_FLAGS_PICKUP, 1, 0);
    }
    ((StatPickupCheckWork *)g_stat_work)->routine_1 = 3;
}

void statdraw_handle_item_pickup(void) {

    StatItemHandleWork *m = (StatItemHandleWork *)g_stat_work;
    switch (m->routine_2) {
        case STAT_ITEM_PICKUP_WAIT_CLOSE:
            if (!(g_msg_work.msg_status & STATDRAW_MSG_ACTIVE_FLAG)) {
                sndmgr_queue_sfx_3d(STATDRAW_SFX_CANCEL, 0);
                m->routine_1 = 0;
            }
            break;
        case STAT_ITEM_PICKUP_WAIT_CHOICE:
            if (!(g_msg_work.msg_status & STATDRAW_MSG_ACTIVE_FLAG)) {
                if (!(g_msg_work.msg_status & 1)) {
                    s32 idx;
                    if (m->stack_flag != 0) {
                        idx = m->stack_slot_idx;
                    } else {
                        idx = statcore_find_or_count_empty(0);
                    }
                    if (((StatItemHandleGameState *)g_game_state)->status_flg >= 0) {
                        if (((StatItemHandleGameState *)g_game_state)->pickup_item_id == STATDRAW_SPECIAL_ITEM_B) {
                            sndmgr_queue_sfx_3d(STATDRAW_SFX_CONFIRM, 0);
                            idx = STATDRAW_SPECIAL_INV_SLOT;
                        }
                    } else {
                        if (((StatItemHandleGameState *)g_game_state)->pickup_item_id == STATDRAW_SPECIAL_ITEM_A) {
                            sndmgr_queue_sfx_3d(STATDRAW_SFX_CONFIRM, 0);
                            idx = STATDRAW_SPECIAL_INV_SLOT;
                        }
                    }
                    {
                        u8 fly_steps;
                        g_statdraw_examine_photo_x = k_statdraw_pickup_fly_targets[idx].start_x;
                        g_statdraw_examine_photo_y = k_statdraw_pickup_fly_targets[idx].start_y;
                        g_statdraw_pickup_fly_vel_x = k_statdraw_pickup_fly_targets[idx].vel_x;
                        fly_steps = k_statdraw_pickup_fly_targets[idx].fly_steps;
                        m->routine_2 = STAT_ITEM_PICKUP_FLY_ICON;
                        m->fly_timer = fly_steps;
                    }
                } else {
                    m->routine_2 = STAT_ITEM_PICKUP_CANCEL_DELAY_0;
                }
            }
            break;
        case STAT_ITEM_PICKUP_FLY_ICON:
            if (m->fly_timer != 0) {
                g_statdraw_examine_photo_x += m->fly_timer + 8;
                g_statdraw_examine_photo_y += g_statdraw_pickup_fly_vel_y;
                g_statdraw_examine_photo_w -= 6;
                if (g_statdraw_examine_photo_w < STATDRAW_PHOTO_FLY_MIN_W_CHK) {
                    g_statdraw_examine_photo_w = STATDRAW_PHOTO_FLY_MIN_W;
                }
                g_statdraw_examine_photo_h -= 4;
                if (g_statdraw_examine_photo_h < STATDRAW_PHOTO_FLY_MIN_H_CHK) {
                    g_statdraw_examine_photo_h = STATDRAW_PHOTO_FLY_MIN_H;
                }
                m->fly_timer--;
            }
            g_statdraw_pickup_fly_step++;
            if (g_statdraw_pickup_fly_step == STATDRAW_PHOTO_FLY_DONE_STEPS) {
                m->routine_2++;
            }
            break;
        case STAT_ITEM_PICKUP_COMMIT: {
            StatItemEvtAot *p = F5_PTR_GET(((StatItemHandleGameState *)g_game_state)->cur_pickup_aot, StatItemEvtAot);
            StatItemEvtPayload *s;
            u8 idx;
            u32 flg;
            p->sce_type = 0;
            if (p->sat_flags & STATDRAW_AOT_FLAG_QUAD) {
                s = (StatItemEvtPayload *)&p->quad_payload_w0;
            } else {
                s = (StatItemEvtPayload *)&p->rect_payload_w0;
            }
            if (m->stack_flag != 0) {
                ((StatItemHandleGameState *)g_game_state)->inv[m->stack_slot_idx].qty += ((u8 *)&s->quantity)[1];
            } else {
                if (((StatItemHandleGameState *)g_game_state)->status_flg >= 0) {
                    if (((StatItemHandleGameState *)g_game_state)->pickup_item_id == STATDRAW_SPECIAL_ITEM_B) {
                        statcore_set_inv_slot(STATDRAW_SPECIAL_INV_SLOT, STATDRAW_SPECIAL_ITEM_B, 1, 0);
                    } else {
                        statmenu_insert_item_and_icon(((StatItemHandleGameState *)g_game_state)->pickup_item_id, s->quantity, F5_PTR_GET(g_statdraw_pickup_icon_buf, u8));
                    }
                } else {
                    if (((StatItemHandleGameState *)g_game_state)->pickup_item_id == STATDRAW_SPECIAL_ITEM_A) {
                        statcore_set_inv_slot(STATDRAW_SPECIAL_INV_SLOT, STATDRAW_SPECIAL_ITEM_A, 1, 0);
                    } else {
                        statmenu_insert_item_and_icon(((StatItemHandleGameState *)g_game_state)->pickup_item_id, s->quantity, F5_PTR_GET(g_statdraw_pickup_icon_buf, u8));
                    }
                }
            }
            ((StatItemHandleGameState *)g_game_state)->last_pickup_arg = s->item_arg;
            if (((StatItemHandleGameState *)g_game_state)->stage_id >= 4) {
                bitflag_set(&g_item_picked_flags_b, s->flag_bit);
            } else {
                bitflag_set(&g_item_picked_flags_a, s->flag_bit);
            }
            idx = s->omodel_idx;
            if (idx < STATDRAW_OMODEL_COUNT_U) {
                ((StatItemHandleGameState *)g_game_state)->omodel_array[idx].be_flg = 0;
            }
            flg = s->pickup_flags;
            if (flg & STATDRAW_PICKUP_FLAG_KILL_ESP) {
                flg = (flg & STATDRAW_PICKUP_ESP_BANK_MASK) >> 5;
                if (flg == 0) {
                    flg = 1;
                }
                flg = (flg * 8) + 7;
                esp_kill_by_bank_id(5, flg & BYTE_MASK, &g_omodel_item_slots[idx]);
            }
            msg_open_dialogue(STATDRAW_DLG_ATTR_PICKUP, STATDRAW_DLG_FLAGS_PICKUP, 6, 0);
            m->routine_2 = STAT_ITEM_PICKUP_WAIT_CLOSE;
            break;
        }
        case STAT_ITEM_PICKUP_CANCEL_DELAY_0:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_1:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_2:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_3:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_4:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_5:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_6:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_7:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_8:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_9:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_10:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_11:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_12:
        case STAT_ITEM_PICKUP_CANCEL_DELAY_13:
            m->routine_2++;
            break;
        case STAT_ITEM_PICKUP_CANCEL_DONE:
            sndmgr_queue_sfx_3d(STATDRAW_SFX_CANCEL, 0);
            m->routine_1 = 0;
            break;
        case STAT_ITEM_PICKUP_SPECIAL_WAIT:
            if (((StatItemHandleWork *)g_stat_work)->stack_flag++ >= STATDRAW_SPECIAL_WAIT_FRAMES_U) {
                m->routine_2++;
            }
            break;
        case STAT_ITEM_PICKUP_SPECIAL_FLY:
            m->routine_2 = STAT_ITEM_PICKUP_FLY_ICON;
            m->stack_flag = 0;
            g_statdraw_examine_photo_x = k_statdraw_pickup_fly_targets[STATDRAW_SPECIAL_INV_SLOT].start_x;
            g_statdraw_examine_photo_y = k_statdraw_pickup_fly_targets[STATDRAW_SPECIAL_INV_SLOT].start_y;
            g_statdraw_pickup_fly_vel_x = k_statdraw_pickup_fly_targets[STATDRAW_SPECIAL_INV_SLOT].vel_x;
            m->fly_timer = k_statdraw_pickup_fly_targets[STATDRAW_SPECIAL_INV_SLOT].fly_steps;
            sndmgr_queue_sfx_3d(STATDRAW_SFX_CONFIRM, 0);
            break;
    }
}

void statdraw_render_file_page(void) {

    StatFileBgSprtPrim *s = (StatFileBgSprtPrim *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_FILE_PAGE_BG_OFS);
    u32 i = 0;
    StatFileRenderWork *m = (StatFileRenderWork *)g_stat_work;
    u16 val;
    u16 y;
    s32 st, q, two_q;

    if (g_stat_file_is_ex_mode == 0) {
        val = g_stat_file_meta_tbl[((StatFileRenderGameState *)g_game_state)->file_log[m->file_row * 8 + m->file_col]].max_page;
    } else {
        st = (s8)(u8)m->file_col;
        q = st / 2;
        two_q = q << 1;
        st = st - two_q;
        st = st & BYTE_MASK;
        if (st == 0) {
            val = k_stat_ex_file_meta_tbl[((StatFileRenderGameState *)g_game_state)->ex_file_nibbles[(u8)q] >> 4].max_page;
        } else {
            val = k_stat_ex_file_meta_tbl[((StatFileRenderGameState *)g_game_state)->ex_file_nibbles[(u8)q] & BIT_MASK_4].max_page;
        }
    }

    y = m->page_y;
    for (; i < STATDRAW_FILE_MAX_LINES; i++, y += STATDRAW_FILE_LINE_PITCH) {
        u8 *ptr = F5_PTR_GET(g_statdraw_file_line_ptrs[i], u8);
        if (ptr != NULL && *ptr != 0) {
            msg_printf_small(m->page_x, y, 0, STATDRAW_FILE_TEXT_FLAGS, ptr);
        }
    }

    s++;
    prim_set_xy0(s, STATDRAW_FILE_BG_X, STATDRAW_FILE_BG_Y);
    ((StatFileRenderGameState *)g_game_state)->ot_top = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatFileRenderGameState *)g_game_state)->ot_top), s, 0, 0));

    s++;
    if (m->file_page == val) {
        prim_set_sprt_wh(s, STATDRAW_FILE_END_SPRT_W, STATDRAW_FILE_END_SPRT_H);
        prim_set_uv0(s, STATDRAW_FILE_END_UV_U, STATDRAW_FILE_ARROW_UV_V);
        prim_set_xy0(s, STATDRAW_FILE_ARROW_END_X, STATDRAW_FILE_ARROW_Y);
        s->clut_ofs = 0;
        if (m->routine_2 == 1 || m->routine_2 == STATDRAW_FILE_RTN_VIEW_END) {
            prim_set_rgb0_ft4(s, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        } else {
            prim_set_rgb0_ft4(s, STATDRAW_RGB_DARK, STATDRAW_RGB_DARK, STATDRAW_RGB_DARK);
        }
    } else {
        prim_set_sprt_wh(s, STATDRAW_FILE_ARROW_W, STATDRAW_FILE_ARROW_H);
        prim_set_uv0(s, STATDRAW_FILE_ARROW_UV_U, STATDRAW_FILE_ARROW_UV_V);
        prim_set_xy0(s, m->arrow_blink_dir * 3 + STATDRAW_FILE_ARROW_NEXT_X, STATDRAW_FILE_ARROW_Y);
        s->clut_ofs = STATDRAW_CLUT_ARROW_OFS;
        prim_set_rgb0_ft4(s, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
    }

    if (m->routine_2 < 2 || (m->routine_2 >= STATDRAW_FILE_RTN_VIEW_READ && m->routine_2 <= STATDRAW_FILE_RTN_VIEW_END)) {
        ((StatFileRenderGameState *)g_game_state)->ot_top = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatFileRenderGameState *)g_game_state)->ot_top), s, 0, 0));
    }

    s++;
    prim_set_rgb0_ft4(s, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
    prim_set_xy0(s, (u16)(STATDRAW_FILE_ARROW_PREV_X - m->arrow_blink_dir * 3), STATDRAW_FILE_ARROW_Y);

    if (m->routine_2 == 0 && m->file_page != 0) {
        ((StatFileRenderGameState *)g_game_state)->ot_top = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatFileRenderGameState *)g_game_state)->ot_top), s, 0, 0));
    }
    if (m->routine_2 == STATDRAW_FILE_RTN_VIEW_READ && m->file_page != 0) {
        ((StatFileRenderGameState *)g_game_state)->ot_top = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatFileRenderGameState *)g_game_state)->ot_top), s, 0, 0));
    }

    if ((F5_PTR_ADDR(s) << 1) & 1U) { two_q = g_stat_file_is_ex_mode; g_stat_file_is_ex_mode = two_q; }
    if ((F5_PTR_ADDR(m) << 1) & 1U) { s32 b0 = g_stat_file_is_ex_mode; st = (s32)F5_PTR_ADDR(m) + 3; g_stat_file_is_ex_mode = b0 + st; }
}

void statdraw_handle_file_pickup(void) {

    StatFileHandleGameState *g = (StatFileHandleGameState *)g_game_state;
    StatFileHandleWork *m = (StatFileHandleWork *)g_stat_work;

    switch (m->routine_2) {
        case STAT_FILE_PICKUP_READ: {
            u32 max_page;
            if (g_stat_file_is_ex_mode == 0) {
                max_page = g_stat_file_meta_tbl[((StatFileHandleGameState *)g_game_state)->file_log[m->file_row * 8 + m->file_col]].max_page;
            } else {
                s8 x = m->file_col;
                u8 half = x / 2;
                u8 rem = x % 2;
                if (rem == 0) {
                    max_page = k_stat_ex_file_meta_tbl[((StatFileHandleGameState *)g_game_state)->ex_file_nibbles[half] >> 4].max_page;
                } else {
                    max_page = k_stat_ex_file_meta_tbl[((StatFileHandleGameState *)g_game_state)->ex_file_nibbles[half] & BIT_MASK_4].max_page;
                }
            }
            if (m->arrow_blink_dir != 0) {
                if (m->arrow_blink_val < STATDRAW_FILE_BLINK_MIN_U) {
                    m->arrow_blink_dir = 0;
                }
                m->arrow_blink_val -= 2;
            } else {
                if (m->arrow_blink_val >= STATDRAW_FILE_BLINK_MAX_U) {
                    m->arrow_blink_dir = 1;
                }
                m->arrow_blink_val += 2;
            }
            if (g->pad_trig & STATDRAW_PAD_FILE_NEXT) {
                m->routine_2 = STAT_FILE_PICKUP_COMMIT;
                msg_open_dialogue(STATDRAW_DLG_ATTR_PICKUP, STATDRAW_DLG_FLAGS_PICKUP, STATDRAW_FILE_PICKUP_DIALOG_ID, 0);
                sndmgr_queue_sfx_3d(STATDRAW_SFX_CANCEL, 0);
            } else if (((StatFileHandleGameState *)g_game_state)->system_flg < 0 && (g->pad_held & STATDRAW_PAD_FILE_NAV)) {
                if (g->pad_held & STATDRAW_PAD_FILE_NEXT) {
                    if (m->file_page < max_page) {
                        m->file_page++;
                        m->routine_2 = STAT_FILE_PICKUP_SLIDE_NEXT_OUT;
                        goto sfx_408;
                    }
                    m->routine_2 = STAT_FILE_PICKUP_END_PROMPT;
                    sndmgr_queue_sfx_3d(STATDRAW_SFX_PAGE_END, 0);
                }
                if ((g->pad_held & STATDRAW_PAD_FILE_PREV) && m->file_page != 0) {
                    m->file_page--;
                    m->routine_2 = STAT_FILE_PICKUP_SLIDE_PREV_OUT;
sfx_408:
                    sndmgr_queue_sfx_3d(STATDRAW_SFX_PAGE_TURN, 0);
                }
            }
            statdraw_render_file_page();
            break;
        }
        case STAT_FILE_PICKUP_END_PROMPT:
            if (((StatFileHandleGameState *)g_game_state)->system_flg < 0) {
                if (g->pad_held & STATDRAW_PAD_FILE_PREV) {
                    m->routine_2 = STAT_FILE_PICKUP_READ;
                    m->arrow_blink_dir = 0;
                    m->arrow_blink_val = 2;
                }
            }
            if (g->pad_trig & STATDRAW_PAD_FILE_EXIT) {
                m->routine_2 = STAT_FILE_PICKUP_COMMIT;
                msg_open_dialogue(STATDRAW_DLG_ATTR_PICKUP, STATDRAW_DLG_FLAGS_PICKUP, STATDRAW_FILE_PICKUP_DIALOG_ID, 0);
                sndmgr_queue_sfx_3d(STATDRAW_SFX_CONFIRM, 0);
            }
            statdraw_render_file_page();
            break;
        case STAT_FILE_PICKUP_SLIDE_NEXT_OUT:
        case STAT_FILE_PICKUP_SLIDE_NEXT_IN:
            if (m->slide_step++ >= STATDRAW_FILE_SLIDE_STEPS_U) {
                if (m->routine_2 == STAT_FILE_PICKUP_SLIDE_NEXT_OUT) {
                    statdraw_load_file_page_text();
                    m->page_x = STATDRAW_FILE_PAGE_ENTER_RIGHT_X;
                    m->routine_2 = STAT_FILE_PICKUP_SLIDE_NEXT_IN;
                } else {
                    m->routine_2 = STAT_FILE_PICKUP_READ;
                }
                m->slide_step = 0;
                m->arrow_blink_dir = 0;
                m->arrow_blink_val = 2;
            } else {
                if (m->routine_2 == STAT_FILE_PICKUP_SLIDE_NEXT_OUT) {
                    m->page_x -= k_statdraw_file_pickup_slide_steps[m->slide_step];
                } else {
                    m->page_x -= k_statdraw_file_pickup_slide_steps[STATDRAW_FILE_SLIDE_STEPS - m->slide_step];
                }
            }
            statdraw_render_file_page();
            break;
        case STAT_FILE_PICKUP_SLIDE_PREV_OUT:
        case STAT_FILE_PICKUP_SLIDE_PREV_IN:
            if (m->slide_step++ >= STATDRAW_FILE_SLIDE_STEPS_U) {
                if (m->routine_2 == STAT_FILE_PICKUP_SLIDE_PREV_OUT) {
                    statdraw_load_file_page_text();
                    m->page_x = STATDRAW_FILE_PAGE_ENTER_LEFT_X;
                    m->routine_2 = STAT_FILE_PICKUP_SLIDE_PREV_IN;
                } else {
                    m->routine_2 = STAT_FILE_PICKUP_READ;
                }
                m->slide_step = 0;
                m->arrow_blink_dir = 0;
                m->arrow_blink_val = 2;
            } else {
                if (m->routine_2 == STAT_FILE_PICKUP_SLIDE_PREV_OUT) {
                    m->page_x += k_statdraw_file_pickup_slide_steps[m->slide_step];
                } else {
                    m->page_x += k_statdraw_file_pickup_slide_steps[STATDRAW_FILE_SLIDE_STEPS - m->slide_step];
                }
            }
            statdraw_render_file_page();
            break;
        case STAT_FILE_PICKUP_COMMIT:
            if (!(g_msg_work.msg_status & STATDRAW_MSG_ACTIVE_FLAG)) {
                StatFileEvtAot *p = F5_PTR_GET(((StatFileHandleGameState *)g_game_state)->cur_pickup_aot, StatFileEvtAot);
                StatFileEvtPayload *s;
                u8 idx, flg;
                p->sce_type = 0;
                if (p->sat_flags & STATDRAW_AOT_FLAG_QUAD) {
                    s = (StatFileEvtPayload *)&p->quad_payload_w0;
                } else {
                    s = (StatFileEvtPayload *)&p->rect_payload_w0;
                }
                g->last_pickup_arg = s->file_arg;
                if (((StatFileHandleGameState *)g_game_state)->stage_id >= 4) {
                    bitflag_set(&g_item_picked_flags_b, s->flag_bit);
                } else {
                    bitflag_set(&g_item_picked_flags_a, s->flag_bit);
                }
                idx = s->omodel_idx;
                if (idx < STATDRAW_OMODEL_COUNT_U) {
                    g->omodel_array[idx].be_flg = 0;
                }
                flg = s->pickup_flags;
                if (flg & STATDRAW_PICKUP_FLAG_KILL_ESP) {
                    esp_kill_by_bank_id(5, ((u32)(flg & STATDRAW_PICKUP_ESP_BANK_MASK) >> 2) | 7, &g_omodel_item_slots[idx]);
                }
                sndmgr_queue_sfx_3d(STATDRAW_SFX_CANCEL, 0);
                m->routine_1 = 0;
            }
            g_stat_file_is_ex_mode = 0;
            break;
    }
}

void statdraw_init_qty_digit_sprites(void) {

    s32 count;
    StatFilePageBgSprt *alt_buf;
    StatFilePageBgSprt *spr;

    alt_buf = (StatFilePageBgSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B);
    spr = (StatFilePageBgSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A);
    if (spr < alt_buf) {
        spr = alt_buf;
    }
    count = STATDRAW_QTY_SPRITE_COUNT;
    do {
        count -= 1;
        prim_set_semi_trans_ft4(spr, 0);
        prim_set_rgb0_ft4(spr, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_sprt_wh(spr, 8, 9);
        F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_cursor_tex);
        spr++;
    } while (count != 0);
}

void statdraw_render_all_qty_counts(void) {

    u8 *a1;
    u8 *v1;
    u32 i;
    s32 s4;
    StatQtyInvSlot *s0;
    StatQtyItemAttr *t0;
    StatQtyWork *menu;
    u32 info;
    s32 a3;
    s32 s7;
    u8 mode;

    v1 = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    a1 = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    if (a1 < v1) {
        a1 = v1;
    }
    menu = (StatQtyWork *)g_stat_work;
    info = F5_PTR_ADDR(g_stat_item_attr_tbl);
    i = STATDRAW_QTY_INV_SLOT_COUNT;
    s4 = 0;
    for (; i != 0; ) {
        i--;
        s0 = &((StatQtySaveHi *)g_game_state_save_hi)->slots[i];
        t0 = F5_PTR(StatQtyItemAttr, (s0->id << 3) + info);
        a3 = 0;
        if (t0->display_flags & STATDRAW_ITEM_ATTR_PERCENT_FLAG) {
            a3 = STATDRAW_QTY_PERCENT_GLYPH_IDX;
        }
        if (s0->flg == 2) {
            a1 += STATDRAW_QTY_SLOT_STRIDE;
        } else if (i >= ((StatQtySaveHi *)g_game_state_save_hi)->max_slots) {
            a1 += STATDRAW_QTY_SLOT_STRIDE;
        } else {
            a1 = (u8 *)statdraw_emit_qty_digits((StatQtyDigitSprt *)a1, s0->cnt, ((k_statdraw_qty_digit_pos[i].x + menu->grid_x) << 16) + k_statdraw_qty_digit_pos[i].y + menu->grid_y, (a3 << 16) | t0->display_flags);
        }
    }

    s0 = &((StatQtySaveHi *)g_game_state_save_hi)->slots[menu->equip_slot_idx];
    if (menu->equip_slot_idx != STATDRAW_EQUIP_SLOT_NONE) {
        t0 = F5_PTR(StatQtyItemAttr, (s0->id << 3) + info);
        a3 = 0;
        if (t0->display_flags & STATDRAW_ITEM_ATTR_PERCENT_FLAG) {
            a3 = STATDRAW_QTY_PERCENT_GLYPH_IDX;
        }
        if (s0->flg == 0) {
            s4 = STATDRAW_EQUIP_QTY_SINGLE_X_OFS;
        }
        if (menu->screen_mode == 1) {
            s4 += STATDRAW_EQUIP_QTY_BOXMODE_X_OFS;
        }
        a1 = (u8 *)statdraw_emit_qty_digits((StatQtyDigitSprt *)a1, s0->cnt, ((k_statdraw_qty_digit_pos[11].x + menu->grid_x + s4) << 16) + (k_statdraw_qty_digit_pos[11].y + menu->grid_y), (a3 << 16) | t0->display_flags);
    } else {
        a1 += STATDRAW_QTY_SLOT_STRIDE;
    }

    if (menu->screen_mode == 1) {
        mode = menu->routine_2;
        if (mode == 3) {
            s7 = STATDRAW_BOX_QTY_DY_DOWN;
            s0 = &((StatQtySaveHi *)g_game_state_save_hi)->box[(menu->box_scroll_top + 5) & STATDRAW_BOX_SLOT_MASK];
        }
        if (mode == 2) {
            s7 = STATDRAW_BOX_QTY_DY_UP;
            s0 = &((StatQtySaveHi *)g_game_state_save_hi)->box[(menu->box_scroll_top - 1) & STATDRAW_BOX_SLOT_MASK];
        }
        t0 = F5_PTR(StatQtyItemAttr, (s0->id << 3) + info);
        a3 = 0;
        if (t0->display_flags & STATDRAW_ITEM_ATTR_PERCENT_FLAG) {
            a3 = STATDRAW_QTY_PERCENT_GLYPH_IDX;
        }
        if (mode == 2 || mode == 3) {
            a1 = (u8 *)statdraw_emit_qty_digits((StatQtyDigitSprt *)a1, s0->cnt, ((k_statdraw_qty_digit_pos[i + STATDRAW_QTY_BOX_SCROLL_POS_IDX].x + menu->grid_x) << 16) + (menu->grid_y + menu->box_scroll_ofs + s7), (a3 << 16) | t0->display_flags);
        }
        for (i = 5; i != 0; ) {
            i--;
            s0 = &((StatQtySaveHi *)g_game_state_save_hi)->box[(menu->box_scroll_top + i) & STATDRAW_BOX_SLOT_MASK];
            t0 = F5_PTR(StatQtyItemAttr, (s0->id << 3) + info);
            a3 = 0;
            if (t0->display_flags & STATDRAW_ITEM_ATTR_PERCENT_FLAG) {
                a3 = STATDRAW_QTY_PERCENT_GLYPH_IDX;
            }
            a1 = (u8 *)statdraw_emit_qty_digits((StatQtyDigitSprt *)a1, s0->cnt, ((k_statdraw_qty_digit_pos[i + STATDRAW_QTY_BOX_ROW_POS_BASE].x + menu->grid_x) << 16) + k_statdraw_qty_digit_pos[i + STATDRAW_QTY_BOX_ROW_POS_BASE].y + menu->grid_y + menu->box_scroll_ofs, (a3 << 16) | t0->display_flags);
        }
    }
}

StatQtyDigitSprt *statdraw_emit_qty_digits(StatQtyDigitSprt *spr, u32 qty, u32 packed_xy, u32 attr_flags) {

    s32 xoff;
    s32 i;

    xoff = 0;
    if ((attr_flags & STATDRAW_ITEM_ATTR_TYPE_MASK) == STATDRAW_ITEM_ATTR_HIDE_QTY) {
        return spr + 4;
    }
    if (qty == INVALID_IDX_U8 ||
        (g_statdraw_qty_digit_buf[0] = attr_flags >> 16,
         g_statdraw_qty_digit_buf[3] = qty / STATDRAW_DEC_HUNDREDS,
         g_statdraw_qty_digit_buf[2] = (qty % STATDRAW_DEC_HUNDREDS) / STATDRAW_DEC_BASE,
         g_statdraw_qty_digit_buf[1] = (qty % STATDRAW_DEC_HUNDREDS) % STATDRAW_DEC_BASE,
         (attr_flags & STATDRAW_ITEM_ATTR_INF_FLAG) != 0)) {
        i = 2;
        do {
            i--;
            prim_set_xy0(spr, (packed_xy >> 16) + xoff, packed_xy);
            prim_set_uv0(spr, STATDRAW_QTY_INF_UV_BASE_U - i * 8, STATDRAW_QTY_DIGIT_UV_V);
            spr->clut_ofs = ((attr_flags & BIT_MASK_4) + 2) << 5;
            F5_PTR_SET(((StatQtyOtHi *)g_game_state_hi)->ot_fg, void, prim_draw_sprt(F5_PTR_GET(((StatQtyOtHi *)g_game_state_hi)->ot_fg, void), spr, 0, 0));
            xoff += 7;
            spr++;
        } while (i != 0);
        spr += 2;
    } else {
        i = 4;
        do {
            i--;
            if ((g_statdraw_qty_digit_buf[3] != 0 || (i != 3 && (g_statdraw_qty_digit_buf[2] != 0 || i != 2))) &&
                (g_statdraw_qty_digit_buf[0] != 0 || i != 0)) {
                prim_set_xy0(spr, (packed_xy >> 16) + xoff, packed_xy);
                prim_set_uv0(spr, g_statdraw_qty_digit_buf[i] * 8, STATDRAW_QTY_DIGIT_UV_V);
                xoff += 7;
                spr->clut_ofs = ((attr_flags & BIT_MASK_4) + 2) << 5;
                F5_PTR_SET(((StatQtyOtHi *)g_game_state_hi)->ot_fg, void, prim_draw_sprt(F5_PTR_GET(((StatQtyOtHi *)g_game_state_hi)->ot_fg, void), spr, 0, 0));
            }
            { s32 da = i ^ xoff; s32 db = da ^ (s32)packed_xy; da ^= db; db ^= da; }
            spr++;
        } while (i != 0);
    }
    return spr;
}

void statdraw_init_primary_cursor(void) {

    u8 *b = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *a = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    StatPrimaryCursorInitWork *g;
    StatPrimaryCursorSprt *p;
    s32 i;

    if (a < b) {
        a = b;
    }
    p = (StatPrimaryCursorSprt *)(a + STATDRAW_SUB_PRIMARY_CURSOR_OFS);
    g = (StatPrimaryCursorInitWork *)g_stat_work;
    i = 3;
    do {
        i--;
        prim_set_semi_trans_ft4(p, 0);
        prim_set_rgb0_ft4(p, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(p, k_statdraw_primary_cursor_uvs[i].u, k_statdraw_primary_cursor_uvs[i].v);
        prim_set_sprt_wh(p, k_statdraw_primary_cursor_uvs[i].w, k_statdraw_primary_cursor_uvs[i].h);
        F5_PTR_SET(p->tex_ptr, void, &g_stat_ui_cursor_tex);
        p->clut_ofs = STATDRAW_CLUT_CURSOR_OFS;
        p++;
    } while (i != 0);
    g->cursor_mode = 0;
    g->blink_dir = 0;
    g->blink_val = STATDRAW_CURSOR_INIT_BLINK;
    g->cursor_y_ofs = 0;
    g->cursor_x_ofs = 0;
    g->pulse_dir = 0;
    g->pulse_val = 0;
}

void statdraw_render_primary_cursor(s32 cursor_style) {

    u8 *alt = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *base = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    StatSprtRaw *spr;
    StatPrimaryCursorWork *bf;
    s32 i;
    s32 x, y;
    u32 c, b;

    if (base < alt) {
        base = alt;
    }
    spr = (StatSprtRaw *)(base + STATDRAW_SUB_PRIMARY_CURSOR_OFS);
    i = 3;
    bf = (StatPrimaryCursorWork *)g_stat_work;
    cursor_style *= 3;
    x = bf->grid_x + bf->pulse_val;
    y = bf->grid_y + bf->pulse_dir;
    if (bf->routine_2 != 0) {
        bf->blink_val = STATDRAW_CURSOR_LOCKED_BLINK;
    } else if (bf->blink_dir != 0) {
        if (bf->blink_val < STATDRAW_CURSOR_BLINK_MIN) {
            bf->blink_dir = 0;
        }
        bf->blink_val -= 3;
    } else {
        if (bf->blink_val >= STATDRAW_CURSOR_BLINK_MAX) {
            bf->blink_dir = 1;
        }
        bf->blink_val += 3;
    }
    c = bf->cursor_slot;
    b = c & 1;
    if (c == STATDRAW_SPECIAL_INV_SLOT) {
        x += STATDRAW_INV_SLOT_STEP_X;
        y -= STATDRAW_INV_SPECIAL_Y_OFS;
    } else {
        x += b * STATDRAW_INV_SLOT_STEP_X;
        y += (c >> 1) * STATDRAW_INV_SLOT_STEP_Y;
    }
    do {
        StatPosU16 *p;
        i--;
        p = &k_statdraw_primary_cursor_pos[i + cursor_style];
        prim_set_xy0(spr, (u16)(p->x + x), (u16)(p->y + y));
        prim_set_rgb0_ft4(spr, bf->blink_val, bf->blink_val, bf->blink_val);
        prim_reset_rdp_cache();
        ((StatPrimaryCursorOtHi *)g_game_state_hi)->ot_fg = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatPrimaryCursorOtHi *)g_game_state_hi)->ot_fg), spr, 0, 0));
        spr++;
    } while (i != 0);
}

void statdraw_init_combine_cursor(void) {

    u8 *alt = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *base = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    StatCombineCursorSprt *item;
    StatCombineCursorInitWork *bf;
    s32 count;

    if (base < alt) {
        base = alt;
    }
    item = (StatCombineCursorSprt *)(base + STATDRAW_SUB_COMBINE_CURSOR_OFS);
    bf = (StatCombineCursorInitWork *)g_stat_work;
    count = 2;
    do {
        count--;
        prim_set_semi_trans_ft4(item, 0);
        prim_set_rgb0_ft4(item, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(item, k_statdraw_combine_cursor_uvs[count].a, k_statdraw_combine_cursor_uvs[count].b);
        prim_set_sprt_wh(item, k_statdraw_combine_cursor_uvs[count].c, k_statdraw_combine_cursor_uvs[count].d);
        F5_PTR_SET(item->tex_ptr, void, &g_stat_ui_cursor_tex);
        item->clut_ofs = STATDRAW_CLUT_CURSOR_OFS;
        item++;
    } while (count != 0);
    bf->blink_dir = 0;
    bf->blink_val = STATDRAW_COMBINE_INIT_BLINK;
    bf->cursor_y_ofs = 0;
    bf->cursor_x_ofs = 0;
    bf->pulse_dir = 0;
    bf->pulse_val = 0;
    bf->sub_mode = bf->cursor_mode;
}

void statdraw_render_combine_cursor(s32 cursor_style) {

    u8 *alt = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *base = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    StatCombineCursorWork *bf;
    StatCombineSprtRaw *p;
    s32 i;
    s32 y, x;
    u32 d;
    u32 lo;

    if (base < alt) {
        base = alt;
    }
    p = (StatCombineSprtRaw *)(base + STATDRAW_SUB_COMBINE_CURSOR_OFS);
    i = 2;
    bf = (StatCombineCursorWork *)g_stat_work;
    cursor_style *= 3;
    x = bf->grid_x + bf->pulse_val;
    y = bf->grid_y + bf->pulse_dir;
    if (bf->blink_dir != 0) {
        if (bf->blink_val < STATDRAW_COMBINE_BLINK_MIN) {
            bf->blink_dir = 0;
        }
        bf->blink_val -= 3;
    } else {
        if (bf->blink_val >= STATDRAW_COMBINE_BLINK_MAX) {
            bf->blink_dir = 1;
        }
        bf->blink_val += 3;
    }
    d = bf->combine_slot;
    lo = d & 1;
    if (d == STATDRAW_SPECIAL_INV_SLOT) {
        x += STATDRAW_INV_SLOT_STEP_X;
        y -= STATDRAW_INV_SPECIAL_Y_OFS;
    } else {
        x += lo * STATDRAW_INV_SLOT_STEP_X;
        y += (d >> 1) * STATDRAW_INV_SLOT_STEP_Y;
    }
    if ((F5_PTR_ADDR(p) << 1) & 1U) {
        bf->grid_x = 1;
        bf->grid_y = 2;
        bf->pulse_val = 3;
        bf->pulse_dir = 4;
    }
    do {
        StatCoordU16 *c;
        i--;
        c = &k_statdraw_combine_cursor_pos[i + cursor_style];
        prim_set_xy0(p, (c->x + x) & HALFWORD_MASK, (c->y + y) & HALFWORD_MASK);
        prim_set_rgb0_ft4(p, bf->blink_val, bf->blink_val, bf->blink_val);
        prim_reset_rdp_cache();
        ((StatCombineCursorOtHi *)g_game_state_hi)->ot_bg = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatCombineCursorOtHi *)g_game_state_hi)->ot_bg), p, 0, 0));
        p++;
    } while (i != 0);
}

void statdraw_init_portrait_sprites(void) {

    StatPortraitInitSprt *spr = (StatPortraitInitSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_PORTRAIT_PL_OFS);
    s32 i = STATDRAW_PORTRAIT_PL_SPRT_COUNT;
    u8 v = ((StatPortraitInitGameState *)g_game_state)->player_id;

    if (v == STATDRAW_PORTRAIT_PL_ID_TOFU) {
        g_statdraw_player_portrait_uvs[0].a = STATDRAW_PORTRAIT_UV_X_TOFU;
        g_statdraw_player_portrait_uvs[2].a = 0;
        g_statdraw_player_portrait_uvs[1].a = 0;
        g_statdraw_player_portrait_uvs[2].b = STATDRAW_PORTRAIT_UV_Y_TOFU;
        g_statdraw_player_portrait_uvs[1].b = STATDRAW_PORTRAIT_UV_Y_TOFU;
        g_statdraw_player_portrait_uvs[0].b = STATDRAW_PORTRAIT_UV_Y_TOFU;
    } else {
        if (v >= STATDRAW_PORTRAIT_PL_ID_ALT_MIN) {
            g_statdraw_player_portrait_uvs[2].a = STATDRAW_PORTRAIT_UV_X_ALT;
            g_statdraw_player_portrait_uvs[1].a = STATDRAW_PORTRAIT_UV_X_ALT;
            g_statdraw_player_portrait_uvs[0].a = STATDRAW_PORTRAIT_UV_X_ALT;
        } else if (v == STATDRAW_PORTRAIT_PL_ID_HUNK) {
            g_statdraw_player_portrait_uvs[2].a = STATDRAW_PORTRAIT_UV_X_HUNK;
            g_statdraw_player_portrait_uvs[1].a = STATDRAW_PORTRAIT_UV_X_HUNK;
            g_statdraw_player_portrait_uvs[0].a = STATDRAW_PORTRAIT_UV_X_HUNK;
        } else {
            g_statdraw_player_portrait_uvs[2].a = 0;
            g_statdraw_player_portrait_uvs[1].a = 0;
            g_statdraw_player_portrait_uvs[0].a = 0;
        }
        g_statdraw_player_portrait_uvs[0].b = STATDRAW_PORTRAIT_UV_Y_0;
        g_statdraw_player_portrait_uvs[1].b = STATDRAW_PORTRAIT_UV_Y_1;
        g_statdraw_player_portrait_uvs[2].b = STATDRAW_PORTRAIT_UV_Y_2;
    }
    do {
        i--;
        prim_set_semi_trans_ft4(spr, 0);
        prim_set_rgb0_ft4(spr, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(spr, g_statdraw_player_portrait_uvs[i].a, g_statdraw_player_portrait_uvs[i].b);
        prim_set_sprt_wh(spr, g_statdraw_player_portrait_uvs[i].c, g_statdraw_player_portrait_uvs[i].d);
        F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_main_tex);
        spr->clut_ofs = 0;
        spr++;
    } while (i != 0);

    spr = (StatPortraitInitSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_PORTRAIT_PT_OFS);
    i = STATDRAW_PORTRAIT_PT_SPRT_COUNT;
    do {
        i--;
        prim_set_semi_trans_ft4(spr, 0);
        prim_set_rgb0_ft4(spr, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(spr, k_statdraw_partner_portrait_uvs[i].a, k_statdraw_partner_portrait_uvs[i].b);
        prim_set_sprt_wh(spr, k_statdraw_partner_portrait_uvs[i].c, k_statdraw_partner_portrait_uvs[i].d);
        F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_main_tex);
        spr->clut_ofs = 0;
        spr++;
    } while (i != 0);
}

void statdraw_render_portraits(void) {

    s32 partner_x;
    s32 partner_y;
    s32 x0, y0;
    StatPortraitSprt *p0;
    StatPortraitSprt *p1;
    u32 c0;
    u32 c1;

    p0 = (StatPortraitSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_PORTRAIT_PL_OFS);
    p1 = (StatPortraitSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_PORTRAIT_PT_OFS);
    c0 = STATDRAW_PORTRAIT_PL_SPRT_COUNT;
    c1 = STATDRAW_PORTRAIT_PT_SPRT_COUNT;
    x0 = ((StatPortraitWork *)g_stat_work)->x0 - STATDRAW_PORTRAIT_BASE_X_OFS;
    partner_x = ((StatPortraitWork *)g_stat_work)->x1 + x0;
    y0 = ((StatPortraitWork *)g_stat_work)->y0 - STATDRAW_PORTRAIT_BASE_Y_OFS;
    partner_y = ((StatPortraitWork *)g_stat_work)->y1 + y0 + 6;

    do {
        c0--;
        prim_set_xy0(p0, k_statdraw_player_portrait_pos[c0].x + x0, k_statdraw_player_portrait_pos[c0].y + y0);
        ((StatPortraitOtHi *)g_game_state_hi)->ot = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatPortraitOtHi *)g_game_state_hi)->ot), p0, 0, 0));
        p0++;
    } while (c0 >= 4);

    if (((StatPortraitWork *)g_stat_work)->flag_10 == 0 && (((StatPortraitGameState *)g_game_state)->flags & STATDRAW_STATUS_FLG_PARTNER)) {
        do {
            c1--;
            prim_set_xy0(p1, k_statdraw_partner_portrait_pos[c1].x + partner_x, k_statdraw_partner_portrait_pos[c1].y + partner_y);
            ((StatPortraitGameState *)g_game_state)->ot = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatPortraitGameState *)g_game_state)->ot), p1, 0, 0));
            p1++;
        } while (c1 >= 3);
    }

    do {
        c0--;
        prim_set_xy0(p0, k_statdraw_player_portrait_pos[c0].x + x0, k_statdraw_player_portrait_pos[c0].y + y0);
        F5_PTR_SET(p0->tex_ptr, void, &g_stat_ui_main_tex);
        p0->clut_ofs = STATDRAW_CLUT_PORTRAIT_OFS;
        ((StatPortraitOtHi *)g_game_state_hi)->ot = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatPortraitOtHi *)g_game_state_hi)->ot), p0, 0, 0));
        p0++;
    } while (c0 != 0);

    if (((StatPortraitWork *)g_stat_work)->flag_10 == 0 && (((StatPortraitGameState *)g_game_state)->flags & STATDRAW_STATUS_FLG_PARTNER)) {
        do {
            c1--;
            prim_set_xy0(p1, k_statdraw_partner_portrait_pos[c1].x + partner_x, k_statdraw_partner_portrait_pos[c1].y + partner_y);
            F5_PTR_SET(p1->tex_ptr, void, &g_stat_ui_main_tex);
            p1->clut_ofs = STATDRAW_CLUT_PORTRAIT_OFS;
            ((StatPortraitGameState *)g_game_state)->ot = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatPortraitGameState *)g_game_state)->ot), p1, 0, 0));
            p1++;
        } while (c1 != 0);
    }
}

void statdraw_init_msg_box_frame(void) {

    u8 *alt = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *base = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    StatMsgBoxSprt *p;
    s32 i;
    StatMsgBoxInitWork *g;

    if (base < alt) {
        base = alt;
    }
    p = (StatMsgBoxSprt *)(base + STATDRAW_SUB_MSG_BOX_OFS);
    g = (StatMsgBoxInitWork *)g_stat_work;
    i = STATDRAW_MSG_BOX_SPRT_COUNT;
    do {
        i--;
        prim_set_semi_trans_ft4(p, 0);
        prim_set_rgb0_ft4(p, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(p, k_statdraw_msg_box_frame_uvs[i].u, k_statdraw_msg_box_frame_uvs[i].v);
        prim_set_sprt_wh(p, k_statdraw_msg_box_frame_uvs[i].w, k_statdraw_msg_box_frame_uvs[i].h);
        F5_PTR_SET(p->tex_ptr, void, &g_stat_ui_main_tex);
        p->clut_ofs = 0;
        p++;
    } while (i != 0);
    g->msg_box_x = 7;
    g->msg_box_y = STATDRAW_MSG_BOX_INIT_Y;
}

void statdraw_render_msg_box_frame(void) {

    u8 *b;
    u8 *a;
    u8 *base;
    s32 i;
    s32 ox, oy;

    a = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    b = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    if (b < a) {
        b = a;
    }
    base = b + STATDRAW_SUB_MSG_BOX_OFS;
    i = STATDRAW_MSG_BOX_SPRT_COUNT;
    ox = ((StatMsgBoxWork *)g_stat_work)->msg_box_x;
    oy = ((StatMsgBoxWork *)g_stat_work)->msg_box_y;
    do {
        i--;
        prim_set_xy0(base, (k_statdraw_msg_box_frame_pos[i].x + ox) & HALFWORD_MASK, (k_statdraw_msg_box_frame_pos[i].y + oy) & HALFWORD_MASK);
        ((StatMsgBoxOtHi *)g_game_state_hi)->ot_fg = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatMsgBoxOtHi *)g_game_state_hi)->ot_fg), base, 0, 0));
        base += STATDRAW_SPRT_PRIM_SIZE;
    } while (i != 0);
}

void statdraw_init_preview_frame(s32 is_extended) {

    StatPreviewSprt *item = (StatPreviewSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_PREVIEW_SPRT_OFS);
    StatPreviewInitWork *bf = (StatPreviewInitWork *)g_stat_work;
    s32 count = 6;

    if (is_extended != 0) {
        count = STATDRAW_PREVIEW_EXT_COUNT;
    }
    do {
        count--;
        prim_set_semi_trans_ft4(item, 0);
        prim_set_rgb0_ft4(item, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(item, k_statdraw_preview_frame_uvs[count].a, k_statdraw_preview_frame_uvs[count].b);
        prim_set_sprt_wh(item, k_statdraw_preview_frame_uvs[count].c, k_statdraw_preview_frame_uvs[count].d);
        F5_PTR_SET(item->tex_ptr, void, &g_stat_ui_main_tex);
        item->clut_ofs = 0;
        item++;
    } while (count != 0);
    bf->preview_x = 7;
    bf->preview_y = STATDRAW_PREVIEW_INIT_Y;
}

void statdraw_render_preview_frame(s32 is_extended) {

    s32 base_x;
    s32 base_y;
    Pos16 *pos_ptr;
    u8 *spr_addr;
    s32 count;
    StatPreviewOtHi *p;
    Pos16 *base;

    prim_reset_rdp_cache();
    spr_addr = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_PREVIEW_SPRT_OFS;
    base_x = ((StatPreviewWork *)g_stat_work)->preview_x;
    base_y = ((StatPreviewWork *)g_stat_work)->preview_y;
    count = 6;
    if (is_extended != 0) {
        count = STATDRAW_PREVIEW_EXT_COUNT;
        g_statdraw_preview_frame_pos[3].y = STATDRAW_PREVIEW_EXT_BOTTOM_Y;
        g_statdraw_preview_frame_pos[2].y = STATDRAW_PREVIEW_EXT_BOTTOM_Y;
    } else {
        g_statdraw_preview_frame_pos[3].y = STATDRAW_PREVIEW_STD_BOTTOM_Y;
        g_statdraw_preview_frame_pos[2].y = STATDRAW_PREVIEW_STD_BOTTOM_Y;
    }
    p = (StatPreviewOtHi *)g_game_state_hi;
    base = g_statdraw_preview_frame_pos;
    pos_ptr = &base[count];
    do {
        pos_ptr -= 1;
        count -= 1;
        prim_set_xy0(spr_addr, (pos_ptr->x + base_x) & HALFWORD_MASK, (pos_ptr->y + base_y) & HALFWORD_MASK);
        p->ot_mid = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, p->ot_mid), spr_addr, 0, 0));
        spr_addr += STATDRAW_SPRT_PRIM_SIZE;
    } while (count != 0);
}

void statdraw_init_top_bar_sprites(void) {

    u8 *base = F5_PTR_GET(g_arena_asset_work_buf, u8);
    u8 *a = base + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *b = base + STATDRAW_ARENA_COMMON_BASE_A;
    StatTopBarInitSprt *spr;
    StatTopBarInitWork *g;
    s32 i;

    if (b < a) {
        b = a;
    }
    spr = (StatTopBarInitSprt *)(b + STATDRAW_SUB_TOP_BAR_OFS);
    g = (StatTopBarInitWork *)g_stat_work;
    i = 8;
    do {
        i--;
        prim_set_semi_trans_ft4(spr, 0);
        prim_set_rgb0_ft4(spr, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(spr, k_statdraw_top_bar_uvs[i].u, k_statdraw_top_bar_uvs[i].v);
        prim_set_sprt_wh(spr, k_statdraw_top_bar_uvs[i].w, k_statdraw_top_bar_uvs[i].h);
        F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_main_tex);
        spr->clut_ofs = 0;
        spr++;
    } while (i != 0);
    g->topbar_x = STATDRAW_TOPBAR_INIT_X;
    g->topbar_y = STATDRAW_TOPBAR_INIT_Y;
    g->cursor_mode = 2;
}

void statdraw_render_top_bar(void) {

    u8 *alt = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *base = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    StatTopBarSprt *spr;
    u32 i;
    s32 x, y;

    if (base < alt) {
        base = alt;
    }
    spr = (StatTopBarSprt *)(base + STATDRAW_SUB_TOP_BAR_OFS);
    i = 8;
    x = ((StatTopBarWork *)g_stat_work)->topbar_x;
    y = ((StatTopBarWork *)g_stat_work)->topbar_y;
    do {
        i--;
        prim_set_xy0(spr++, (u16)(k_statdraw_top_bar_pos[i].x + x), (u16)(k_statdraw_top_bar_pos[i].y + y));
    } while (i >= 5U);
    do {
        i--;
        if (((StatTopBarWork *)g_stat_work)->screen_mode == 0 && ((StatTopBarWork *)g_stat_work)->cursor_mode == i) {
            if (((StatTopBarWork *)g_stat_work)->routine_1 >= 3) {
                prim_set_rgb0_ft4(spr, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_DIM, STATDRAW_RGB_DIM);
            } else {
                prim_set_rgb0_ft4(spr, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
            }
        } else {
            prim_set_rgb0_ft4(spr, STATDRAW_RGB_INACTIVE, STATDRAW_RGB_INACTIVE, STATDRAW_RGB_INACTIVE);
        }
        prim_set_xy0(spr, (u16)(k_statdraw_top_bar_pos[i].x + x), (u16)(k_statdraw_top_bar_pos[i].y + y));
        F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_cursor_tex);
        spr->clut_ofs = STATDRAW_CLUT_HIGHLIGHT_OFS;
        spr++;
    } while (i != 0);
    do {
        u8 *a, *b;
        spr--;
        ((StatPrimaryCursorOtHi *)g_game_state_hi)->ot_fg = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatPrimaryCursorOtHi *)g_game_state_hi)->ot_fg), spr, 0, 0));
        a = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
        b = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
        if (b < a) {
            b = a;
        }
        if ((u8 *)spr <= b + STATDRAW_SUB_TOP_BAR_OFS) {
            break;
        }
    } while (1);
}

void statdraw_init_action_submenu(s32 item_flags, s32 has_extra_slot) {

    u8 *base2 = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *base1 = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    StatSubmenuInitSprt *sp;
    u32 i;
    StatSubmenuInitWork *g;
    s16 clut;

    if (base1 < base2) {
        base1 = base2;
    }
    sp = (StatSubmenuInitSprt *)(base1 + STATDRAW_SUB_ACTION_MENU_OFS);
    clut = 0;
    i = 8;
    g = (StatSubmenuInitWork *)g_stat_work;
    if (has_extra_slot != 0) {
        i = 9;
    }

    if (item_flags & 1) {
        g_statdraw_action_submenu_uvs[3].a = 0;
    } else {
        g_statdraw_action_submenu_uvs[3].a = STATDRAW_SUBMENU_OPT3_ALT_U;
    }
    if (item_flags & 2) {
        g_statdraw_action_submenu_uvs[0].a = STATDRAW_SUBMENU_OPT0_ALT_U;
        g_statdraw_action_submenu_uvs[0].b = STATDRAW_SUBMENU_OPT0_ALT_V;
    } else {
        g_statdraw_action_submenu_uvs[0].a = STATDRAW_SUBMENU_OPT0_STD_U;
        g_statdraw_action_submenu_uvs[0].b = STATDRAW_SUBMENU_OPT0_STD_V;
    }

    do {
        i--;
        prim_set_semi_trans_ft4(sp, 0);
        prim_set_rgb0_ft4(sp, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(sp, g_statdraw_action_submenu_uvs[i].a, g_statdraw_action_submenu_uvs[i].b);
        prim_set_sprt_wh(sp, g_statdraw_action_submenu_uvs[i].c, g_statdraw_action_submenu_uvs[i].d);
        F5_PTR_SET(sp->tex_ptr, void, &g_stat_ui_main_tex);
        sp->clut_ofs = clut;
        sp++;
    } while (i >= 5);

    clut = 0;
    do {
        i--;
        prim_set_semi_trans_ft4(sp, 0);
        if (i == g->submenu_idx) {
            prim_set_rgb0_ft4(sp, STATDRAW_RGB_DIM, STATDRAW_RGB_DIM, STATDRAW_RGB_NEUTRAL);
        } else {
            prim_set_rgb0_ft4(sp, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        }
        prim_set_uv0(sp, g_statdraw_action_submenu_uvs[i].a, g_statdraw_action_submenu_uvs[i].b);
        prim_set_sprt_wh(sp, g_statdraw_action_submenu_uvs[i].c, g_statdraw_action_submenu_uvs[i].d);
        F5_PTR_SET(sp->tex_ptr, void, &g_stat_ui_cursor_tex);
        sp->clut_ofs = clut;
        sp++;
    } while (i != 0);

    g->submenu_x = STATDRAW_SUBMENU_INIT_X;
    g->submenu_y = STATDRAW_SUBMENU_INIT_Y;
    g->submenu_idx = 3;
}

void statdraw_render_action_submenu(s32 has_extra_slot) {

    u8 *alt = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *base = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    StatSubmenuSprt *spr;
    s32 x, y;
    u32 sel;
    u32 i;

    if (base < alt) {
        base = alt;
    }
    x = ((StatSubmenuWork *)g_stat_work)->submenu_x;
    y = ((StatSubmenuWork *)g_stat_work)->submenu_y;
    sel = ((StatSubmenuWork *)g_stat_work)->submenu_idx;
    spr = (StatSubmenuSprt *)(base + STATDRAW_SUB_ACTION_MENU_OFS);
    prim_reset_rdp_cache();
    if (has_extra_slot != 0) {
        g_statdraw_action_submenu_pos[0].y = STATDRAW_SUBMENU_EXTRA_Y;
        i = 9;
    } else {
        g_statdraw_action_submenu_pos[0].y = STATDRAW_SUBMENU_STD_Y;
        i = 8;
    }
    do {
        i--;
        prim_set_xy0(spr++, (u16)(g_statdraw_action_submenu_pos[i].x + x), (u16)(g_statdraw_action_submenu_pos[i].y + y));
    } while (i >= 5U);
    do {
        i--;
        if (i == sel) {
            prim_set_rgb0_ft4(spr, STATDRAW_RGB_DIM, STATDRAW_RGB_DIM, STATDRAW_RGB_NEUTRAL);
        } else {
            prim_set_rgb0_ft4(spr, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        }
        prim_set_xy0(spr, (u16)(g_statdraw_action_submenu_pos[i].x + x), (u16)(g_statdraw_action_submenu_pos[i].y + y));
        F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_cursor_tex);
        spr->clut_ofs = 0;
        spr++;
    } while (i != 0);
    do {
        u8 *a, *b;
        spr--;
        ((StatSubmenuOtHi *)g_game_state_hi)->ot_mid = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatSubmenuOtHi *)g_game_state_hi)->ot_mid), spr, 0, 0));
        a = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
        b = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
        if (b < a) {
            b = a;
        }
        if ((u8 *)spr <= b + STATDRAW_SUB_ACTION_MENU_OFS) {
            break;
        }
    } while (1);
}

void statdraw_init_inv_grid_frame(void) {

    u8 *b = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *a = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    StatInvGridInitWork *g;
    StatPrimaryCursorSprt *p;
    s32 i;

    if (a < b) {
        a = b;
    }
    p = (StatPrimaryCursorSprt *)(a + STATDRAW_SUB_INV_GRID_OFS);
    i = 7;
    g = (StatInvGridInitWork *)g_stat_work;
    if (((StatInvGridInitGameState *)g_game_state)->player_id >= STATDRAW_PORTRAIT_PL_ID_ALT_MIN) {
        g_statdraw_inv_grid_frame_uvs[0].v = STATDRAW_INV_GRID_ALT_UV_V;
    } else {
        g_statdraw_inv_grid_frame_uvs[0].v = STATDRAW_INV_GRID_STD_UV_V;
    }
    do {
        i--;
        prim_set_semi_trans_ft4(p, 0);
        prim_set_rgb0_ft4(p, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(p, g_statdraw_inv_grid_frame_uvs[i].u, g_statdraw_inv_grid_frame_uvs[i].v);
        prim_set_sprt_wh(p, g_statdraw_inv_grid_frame_uvs[i].w, g_statdraw_inv_grid_frame_uvs[i].h);
        F5_PTR_SET(p->tex_ptr, void, &g_stat_ui_main_tex);
        p->clut_ofs = 0;
        p++;
    } while (i != 0);
    g->grid_x = STATDRAW_INV_GRID_INIT_X;
    g->grid_y = STATDRAW_INV_GRID_INIT_Y;
}

void statdraw_render_inv_grid_frame(void) {

    u8 *p1 = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *p0 = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    StatInvGridSprt *spr;
    u32 i;
    s32 bx;
    s32 by;
    u32 mode;

    if (p0 < p1) {
        p0 = p1;
    }
    spr = (StatInvGridSprt *)(p0 + STATDRAW_SUB_INV_GRID_OFS);
    i = 7;
    bx = ((StatInvGridWork *)g_stat_work)->grid_x;
    by = ((StatInvGridWork *)g_stat_work)->grid_y;
    mode = ((StatInvGridGameState *)g_game_state)->max_inv_slots;
    g_statdraw_inv_grid_frame_pos[4].y = (mode - 6) * STATDRAW_INV_GRID_SLOT_ROW_HALF + STATDRAW_INV_GRID_BOTTOM_BASE_Y;
    do {
        i--;
        prim_set_sprt_wh(spr, 5, (mode >> 1) * STATDRAW_INV_SLOT_STEP_Y);
        prim_set_xy0(spr, g_statdraw_inv_grid_frame_pos[i].x + bx, g_statdraw_inv_grid_frame_pos[i].y + by);
        prim_reset_rdp_cache();
        F5_PTR_SET(((StatInvGridOtHi *)g_game_state_hi)->ot_fg, void, prim_draw_sprt(F5_PTR_GET(((StatInvGridOtHi *)g_game_state_hi)->ot_fg, void), spr, 0, 0));
        spr++;
    } while (i >= 6);

    do {
        i--;
        prim_set_xy0(spr, g_statdraw_inv_grid_frame_pos[i].x + bx, g_statdraw_inv_grid_frame_pos[i].y + by);
        if (((StatInvGridWork *)g_stat_work)->screen_mode != 1 || i != 2) {
            F5_PTR_SET(((StatInvGridOtHi *)g_game_state_hi)->ot_fg, void, prim_draw_sprt(F5_PTR_GET(((StatInvGridOtHi *)g_game_state_hi)->ot_fg, void), spr, 0, 0));
        }
        spr++;
    } while (i >= 3);

    do {
        i--;
        prim_set_xy0(spr, g_statdraw_inv_grid_frame_pos[i].x + bx, g_statdraw_inv_grid_frame_pos[i].y + by);
        if (i != 0) {
            prim_set_sprt_wh(spr, STATDRAW_INV_GRID_FULL_W, (mode >> 1) * STATDRAW_INV_SLOT_STEP_Y);
        } else {
            if (((StatInvGridSaveHi *)g_game_state_save_hi)->special_item_id == STATDRAW_SPECIAL_ITEM_A) {
                prim_set_uv0(spr, STATDRAW_INV_GRID_SPECIAL_UV_U, STATDRAW_INV_GRID_SPECIAL_A_UV_V);
            }
            if (((StatInvGridSaveHi *)g_game_state_save_hi)->special_item_id == STATDRAW_SPECIAL_ITEM_B) {
                prim_set_uv0(spr, STATDRAW_INV_GRID_SPECIAL_UV_U, STATDRAW_INV_GRID_SPECIAL_B_UV_V);
            }
        }
        F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_main_tex);
        spr->clut_ofs = STATDRAW_CLUT_ICON_OFS;
        F5_PTR_SET(((StatInvGridOtHi *)g_game_state_hi)->ot_fg, void, prim_draw_sprt(F5_PTR_GET(((StatInvGridOtHi *)g_game_state_hi)->ot_fg, void), spr, 0, 0));
        spr++;
    } while (i != 0);
}

void statdraw_init_equip_box_sprites(void) {

    u8 *alt = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *base = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    StatEquipBoxInitSprt *item;
    s32 count;

    if (base < alt) {
        base = alt;
    }
    item = (StatEquipBoxInitSprt *)(base + STATDRAW_SUB_EQUIP_BOX_OFS);
    count = 7;
    do {
        count--;
        prim_set_semi_trans_ft4(item, 0);
        prim_set_rgb0_ft4(item, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(item, k_statdraw_equip_box_uvs[count].a, k_statdraw_equip_box_uvs[count].b);
        prim_set_sprt_wh(item, k_statdraw_equip_box_uvs[count].c, k_statdraw_equip_box_uvs[count].d);
        F5_PTR_SET(item->tex_ptr, void, &g_stat_ui_main_tex);
        item->clut_ofs = 0;
        item++;
    } while (count != 0);
}

void statdraw_render_equip_box(void) {

    u8 *alt = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_B;
    u8 *base = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_COMMON_BASE_A;
    StatEquipBoxSprt *spr;
    StatEquipBoxSprt *p;
    u32 cnt;
    u16 cnt2;
    StatEquipBoxWork *bf;
    u32 item;
    s32 x, y;
    u32 slot_type;

    if (base < alt) {
        base = alt;
    }
    spr = (StatEquipBoxSprt *)(base + STATDRAW_SUB_EQUIP_BOX_OFS);
    cnt = 7;
    bf = (StatEquipBoxWork *)g_stat_work;
    item = bf->equip_slot_idx;
    x = bf->grid_x - STATDRAW_EQUIP_BOX_X_OFS;
    y = bf->grid_y - STATDRAW_EQUIP_BOX_Y_OFS;
    slot_type = ((StatEquipBoxGameState *)g_game_state)->slots[item].size_flag;
    if (bf->screen_mode == 1) {
        cnt = 6;
        x = bf->grid_x;
        spr = (StatEquipBoxSprt *)(base + STATDRAW_SUB_EQUIP_ITEMBOX_OFS);
    }
    cnt2 = cnt;
    do {
        cnt--;
        prim_set_xy0(spr++, (u16)(k_statdraw_equip_box_pos[cnt].x + x), (u16)(k_statdraw_equip_box_pos[cnt].y + y));
    } while (cnt >= 3U);
    p = spr;
    do {
        cnt2--;
        p--;
        ((StatPrimaryCursorOtHi *)g_game_state_hi)->ot_fg = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatPrimaryCursorOtHi *)g_game_state_hi)->ot_fg), p, 0, 0));
    } while (cnt2 >= 3U);
    prim_set_xy0(spr, (u16)(k_statdraw_equip_box_pos[1].x + x), (u16)(k_statdraw_equip_box_pos[1].y + y));
    F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_main_tex);
    spr->clut_ofs = STATDRAW_CLUT_ICON_OFS;
    ((StatEquipBoxGameState *)g_game_state)->ot_top = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatEquipBoxGameState *)g_game_state)->ot_top), spr, 0, 0));
    spr++;
    if (slot_type != 0) {
        prim_set_xy0(spr, (u16)(k_statdraw_equip_box_pos[0].x + x), (u16)(k_statdraw_equip_box_pos[0].y + y));
        prim_set_sprt_wh(spr, STATDRAW_INV_GRID_FULL_W, STATDRAW_INV_SLOT_STEP_Y);
        if (slot_type == 2) {
            item--;
        }
    } else {
        prim_set_xy0(spr, (u16)(k_statdraw_equip_box_pos[0].x + x + STATDRAW_EQUIP_ICON_SINGLE_X_OFS), (u16)(k_statdraw_equip_box_pos[0].y + y));
        prim_set_sprt_wh(spr, STATDRAW_INV_SLOT_STEP_X, STATDRAW_INV_SLOT_STEP_Y);
    }
    prim_set_uv0(spr, (item & 1) * STATDRAW_INV_SLOT_STEP_X, (u16)((item >> 1) * STATDRAW_INV_SLOT_STEP_Y));
    F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_main_tex);
    spr->clut_ofs = STATDRAW_CLUT_ICON_OFS;
    if (bf->equip_slot_idx != STATDRAW_EQUIP_SLOT_NONE) {
        ((StatEquipBoxGameState *)g_game_state)->ot_top = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatEquipBoxGameState *)g_game_state)->ot_top), spr, 0, 0));
    }
}

void statdraw_init_bg_tile_grid(void) {

    StatFilePageBgSprt *spr;
    s32 count;

    spr = (StatFilePageBgSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_BG_GRID_SPRT_OFS);
    count = STATDRAW_BG_GRID_TILE_COUNT;
    do {
        count -= 1;
        prim_set_semi_trans_ft4(spr, 0);
        prim_set_rgb0_ft4(spr, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(spr, STATDRAW_BG_GRID_UV_U, STATDRAW_BG_GRID_UV_V);
        prim_set_sprt_wh(spr, STATDRAW_BG_GRID_TILE_SIZE, STATDRAW_BG_GRID_TILE_SIZE);
        F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_main_tex);
        spr->clut_ofs = STATDRAW_CLUT_ICON_OFS;
        spr++;
    } while (count != 0);
}

void statdraw_render_bg_tile_grid(void) {

    u8 *p = F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_BG_GRID_SPRT_OFS;
    StatBgGridOtHi *s = (StatBgGridOtHi *)g_game_state_hi;
    s32 i = 5;
    s32 y = STATDRAW_BG_GRID_START_Y;
    do {
        s32 j;
        s32 x;
        y -= STATDRAW_BG_GRID_TILE_SIZE;
        i--;
        j = 7;
        x = STATDRAW_BG_GRID_START_X;
        do {
            x -= STATDRAW_BG_GRID_TILE_SIZE;
            j--;
            prim_set_xy0(p, x, y);
            s->ot_fg = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, s->ot_fg), p, 0, 0));
            p += STATDRAW_SPRT_PRIM_SIZE;
        } while (j != 0);
    } while (i != 0);
}

void statdraw_init_ecg_monitor(void) {

    StatEcgInitSprt *sp = (StatEcgInitSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_ECG_SPRT_OFS);
    StatEcgInitWork *p = (StatEcgInitWork *)g_stat_work;
    StatEcgInitTile *tl = (StatEcgInitTile *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_ECG_LINE_OFS);
    s32 i;

    i = 2;
    do {
        i--;
        prim_set_semi_trans_ft4(sp, 0);
        prim_set_rgb0_ft4(sp, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(sp, k_statdraw_ecg_monitor_uvs[i].u, k_statdraw_ecg_monitor_uvs[i].v);
        prim_set_sprt_wh(sp, k_statdraw_ecg_monitor_uvs[i].w, k_statdraw_ecg_monitor_uvs[i].h);
        F5_PTR_SET(sp->tex_ptr, void, &g_stat_ui_main_tex);
        sp->clut_ofs = 0;
        sp++;
    } while (i != 0);
    i = STATDRAW_ECG_LINE_COUNT;
    do {
        prim_set_semi_trans_line(tl, 1);
        prim_set_rgb0_sprt(tl, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        tl->prim_code = 4;
        i--;
        tl++;
    } while (i != 0);
    p->ecg_scan_x = STATDRAW_ECG_SCAN_INIT_X;
    p->ecg_scan_y = STATDRAW_ECG_SCAN_INIT_Y;
    p->ecg_x = STATDRAW_ECG_INIT_X;
    p->ecg_phase = 0;
    p->ecg_scan_done = 0;
    p->ecg_mode = STAT_ECG_MODE_WAVEFORM;
    p->ecg_y = STATDRAW_ECG_INIT_Y;
}

void statdraw_render_ecg_monitor(s32 health_grade) {

    u8 *base;
    StatEcgSprt *spr;
    StatEcgLinePrim *line;
    StatEcgWork *m = (StatEcgWork *)g_stat_work;
    u8 *tbl = F5_PTR_GET(k_statdraw_ecg_waveform_ptrs[health_grade], u8);
    s32 i = STATDRAW_ECG_LINE_COUNT;
    base = F5_PTR_GET(g_arena_asset_work_buf, u8);
    spr = (StatEcgSprt *)(base + STATDRAW_ARENA_ECG_SPRT_OFS);
    line = (StatEcgLinePrim *)(base + STATDRAW_ARENA_ECG_LINE_OFS);

    m->ecg_phase = (m->ecg_phase + 1) & STATDRAW_ECG_PHASE_MASK;

    switch (m->ecg_mode) {
        case STAT_ECG_MODE_WAVEFORM: {
            StatEcgHealthColor *base = k_statdraw_ecg_health_colors;
            StatEcgHealthColor *col = base + health_grade;
            do {
                u32 x;
                i--;
                x = (s16)m->ecg_phase - i;
                if (x < STATDRAW_ECG_WAVE_WIDTH_U) {
                    s16 sx, sy;
                    line->r = col->r - col->dr * i;
                    line->g = col->g - col->dg * i;
                    line->b = col->b - col->db * i;
                    sx = m->ecg_x + STATDRAW_ECG_WAVE_X_OFS + x;
                    line->x0 = sx;
                    line->x1 = sx;
                    sy = tbl[x * 2] + (m->ecg_y + 2);
                    line->y0 = sy;
                    line->y1 = sy + tbl[x * 2 + 1];
                    line++;
                }
            } while (i != 0);
            break;
        }
        case STAT_ECG_MODE_HEAL_SCAN:
            if (m->ecg_scan_done == 0) {
                m->ecg_scan_x += 3;
                do {
                    s32 x;
                    i--;
                    x = m->ecg_scan_x - i;
                    if ((u32)(x - STATDRAW_ECG_SCAN_MIN_X) < STATDRAW_ECG_SCAN_SPAN_X_U) {
                        s16 sx;
                        s32 g = BYTE_MASK - i * 8;
                        line->r = STATDRAW_ECG_SCAN_RGB_BASE;
                        line->g = g;
                        line->b = STATDRAW_ECG_SCAN_RGB_BASE;
                        sx = m->ecg_x + x;
                        line->x1 = sx;
                        line->x0 = sx;
                        line->y0 = m->ecg_y + 4;
                        line->y1 = m->ecg_y + STATDRAW_ECG_SCAN_LINE_Y1_OFS;
                        line++;
                    }
                } while (i != 0);
                if (m->ecg_scan_x >= STATDRAW_ECG_SCAN_MAX_X) {
                    m->ecg_scan_done = 1;
                }
            } else {
                m->ecg_scan_x = STATDRAW_ECG_SCAN_INIT_X;
                m->ecg_mode = STAT_ECG_MODE_WAVEFORM;
                m->ecg_scan_done = 0;
                m->ecg_phase = 0;
            }
            break;
        case STAT_ECG_MODE_POISON_SCAN:
            if (m->ecg_scan_done != 0) {
                m->ecg_scan_y = STATDRAW_ECG_SCAN_INIT_Y;
                m->ecg_mode = STAT_ECG_MODE_WAVEFORM;
                m->ecg_scan_done = 0;
                m->ecg_phase = 0;
            } else {
                m->ecg_scan_y -= 3;
                do {
                    s32 y;
                    i--;
                    y = m->ecg_scan_y - i;
                    if ((u32)(y - 3) < STATDRAW_ECG_SCAN_SPAN_Y_U) {
                        s16 sy;
                        line->g = STATDRAW_ECG_SCAN_RGB_BASE;
                        line->r = STATDRAW_ECG_SCAN_RGB_BASE;
                        line->b = i * 8;
                        line->x0 = m->ecg_x + STATDRAW_ECG_SCAN_MIN_X;
                        line->x1 = m->ecg_x + STATDRAW_ECG_SCAN_LINE_X1_OFS;
                        sy = m->ecg_y + y;
                        line->y1 = sy;
                        line->y0 = sy;
                        line++;
                    }
                } while (i != 0);
                if (m->ecg_scan_y < STATDRAW_ECG_SCAN_MIN_Y) {
                    m->ecg_scan_done = 1;
                }
            }
            break;
        case STAT_ECG_MODE_CAUTION_SCAN:
            if (m->ecg_scan_done != 0) {
                m->ecg_scan_x = STATDRAW_ECG_SCAN_INIT_X;
                m->ecg_mode = STAT_ECG_MODE_WAVEFORM;
                m->ecg_scan_done = 0;
                m->ecg_phase = 0;
            } else {
                m->ecg_scan_x += 3;
                do {
                    s32 x;
                    i--;
                    x = m->ecg_scan_x - i;
                    if ((u32)(x - STATDRAW_ECG_SCAN_MIN_X) < STATDRAW_ECG_SCAN_SPAN_X_U) {
                        s16 sx;
                        s32 c = BYTE_MASK - i * 8;
                        line->r = c;
                        line->g = c;
                        line->b = STATDRAW_ECG_SCAN_RGB_BASE;
                        sx = m->ecg_x + x;
                        line->x1 = sx;
                        line->x0 = sx;
                        line->y0 = m->ecg_y + 4;
                        line->y1 = m->ecg_y + STATDRAW_ECG_SCAN_LINE_Y1_OFS;
                        line++;
                    }
                } while (i != 0);
                if (m->ecg_scan_x >= STATDRAW_ECG_SCAN_MAX_X) {
                    m->ecg_scan_done = 1;
                }
            }
            break;
    }

    prim_set_uv0(spr, health_grade * STATDRAW_ECG_LABEL_UV_STEP_U, STATDRAW_ECG_LABEL_UV_V);
    prim_set_xy0(spr, m->ecg_x + STATDRAW_ECG_LABEL_X_OFS, m->ecg_y + STATDRAW_ECG_LABEL_Y_OFS);
    F5_PTR_SET(spr->tex_ptr, void, &g_stat_ui_cursor_tex);
    spr->clut_ofs = STATDRAW_CLUT_CURSOR_OFS;
    F5_PTR_SET(((StatEcgGameState *)g_game_state)->ot_top, void, prim_draw_sprt(F5_PTR_GET(((StatEcgGameState *)g_game_state)->ot_top, void), spr, 0, 0));
    spr++;
    prim_set_xy0(spr, m->ecg_x + 2, m->ecg_y);
    F5_PTR_SET(((StatEcgGameState *)g_game_state)->ot_top, void, prim_draw_sprt(F5_PTR_GET(((StatEcgGameState *)g_game_state)->ot_top, void), spr, 0, 0));
    do {
        spr--;
        F5_PTR_SET(((StatEcgGameState *)g_game_state)->ot_top, void, prim_draw_sprt(F5_PTR_GET(((StatEcgGameState *)g_game_state)->ot_top, void), spr, 0, 0));
    } while ((F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_ECG_SPRT_END_OFS) < (u8 *)spr);
    while ((F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_ECG_LINE_OFS) < (u8 *)line) {
        line--;
        F5_PTR_SET(((StatEcgOtHi *)g_game_state_hi)->ot_fg, void, prim_draw_line_f2(F5_PTR_GET(((StatEcgOtHi *)g_game_state_hi)->ot_fg, void), line));
    }
}

void statdraw_init_examine_photo(s32 is_pickup_mode) {

    StatExaminePhotoSprt *p1;
    StatExaminePhotoSprt *p2;
    s32 i;
    s32 j;

    p1 = (StatExaminePhotoSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_EXAMINE_PHOTO_OFS);
    p2 = (StatExaminePhotoSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_PICKUP_PHOTO_OFS);
    i = 2;
    j = 2;
    do {
        j--;
        prim_set_semi_trans_ft4(p1, 0);
        prim_set_rgb0_ft4(p1, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(p1, 0, 0);
        prim_set_sprt_wh(p1, STATDRAW_PHOTO_FULL_W, STATDRAW_PHOTO_FULL_H);
        p1->clut_ofs = 0;
        F5_PTR_SET(p1->tex_ptr, void, &g_stat_examine_photo_tex);
        p1++;
    } while (j != 0);
    if (is_pickup_mode != 0) {
        do {
            prim_set_semi_trans_ft4(p2, 1);
            prim_set_sprt_uv_wh(p2, 0, 0, STATDRAW_PHOTO_FULL_W, STATDRAW_PHOTO_FULL_H);
            prim_set_rgb0_ft4(p2, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
            p2->clut_ofs = 0;
            F5_PTR_SET(p2->tex_ptr, void, &g_stat_examine_photo_tex);
            p2++;
        } while (--i != 0);
        i = 8;
        do {
            i--;
            j = 2;
            do {
                prim_set_semi_trans_ft4(p1, 0);
                prim_set_rgb0_ft4(p1, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
                prim_set_uv0(p1, k_statdraw_examine_photo_uvs[i].u, k_statdraw_examine_photo_uvs[i].v);
                prim_set_sprt_wh(p1, k_statdraw_examine_photo_uvs[i].w, k_statdraw_examine_photo_uvs[i].h);
                F5_PTR_SET(p1->tex_ptr, void, &g_stat_ui_main_tex);
                p1->clut_ofs = 0;
                p1++;
            } while (--j != 0);
        } while (i != 0);
        g_statdraw_examine_photo_x = STATDRAW_PHOTO_PICKUP_X_OFS;
        g_statdraw_examine_photo_y = STATDRAW_PHOTO_Y_OFS;
        g_statdraw_examine_photo_w = STATDRAW_PHOTO_FULL_W;
        g_statdraw_examine_photo_h = STATDRAW_PHOTO_FULL_H;
        g_statdraw_pickup_fly_step = 0;
    }
}

void statdraw_render_examine_photo(s32 is_pickup_mode) {

    StatExamineSprtRaw *spr0 = (StatExamineSprtRaw *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_EXAMINE_PHOTO_OFS);
    StatExamineSprtRaw *spr1 = (StatExamineSprtRaw *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_PICKUP_PHOTO_OFS);
    s32 x1 = ((StatExaminePhotoWork *)g_stat_work)->preview_x + g_statdraw_examine_photo_x;
    s32 y1 = ((StatExaminePhotoWork *)g_stat_work)->preview_y + g_statdraw_examine_photo_y;
    u16 y0 = ((StatExaminePhotoWork *)g_stat_work)->preview_y;
    u16 x0;
    if (((StatExaminePhotoGameState *)g_game_state)->photo_visible != 0) spr0++;
    x0 = ((StatExaminePhotoWork *)g_stat_work)->preview_x;
    if (is_pickup_mode != 0) {
        prim_set_xy0(spr0, x0 + STATDRAW_PHOTO_PICKUP_X_OFS, y0 + STATDRAW_PHOTO_Y_OFS);
    } else {
        prim_set_xy0(spr0, x0 + STATDRAW_PHOTO_EXAMINE_X_OFS, y0 + STATDRAW_PHOTO_Y_OFS);
    }
    ((StatExaminePhotoGameState *)g_game_state)->ot_top = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatExaminePhotoGameState *)g_game_state)->ot_top), spr0, 0, 0));
    if (is_pickup_mode != 0) {
        if (((StatExaminePhotoGameState *)g_game_state)->photo_visible != 0) spr1++;
        prim_set_xy0(spr1, x1, y1);
        prim_set_sprt_wh(spr1, g_statdraw_examine_photo_w, g_statdraw_examine_photo_h);
        if (g_stat_work_photo_state == 2) ((StatExaminePhotoGameState *)g_game_state)->ot_top = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatExaminePhotoGameState *)g_game_state)->ot_top), spr1, STATDRAW_PHOTO_FULL_W, STATDRAW_PHOTO_FULL_H));
    }
}

void statdraw_init_file_arrows(s32 tex_buf_addr) {

    StatFileArrowSprt *p; s32 i, j;
    if (g_n64_sched_audio_paused != 0) n64_sched_set_audio_pause(0);
    p = (StatFileArrowSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_FILE_ARROW_OFS);
    i = 2;
    prim_load_rom_tex(F5_PTR(void, (tex_buf_addr + 7) & ~7), &g_statdraw_file_ui_tex, STATDRAW_ROM_ID_FILE_ARROWS, 0);
    do {
        i--;
        j = 2;
        do {
            prim_set_rgb0_ft4(p, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
            prim_set_uv0(p, (i + 6) * 8, 0);
            prim_set_sprt_wh(p, 8, 8);
            p->clut_ofs = 0; p->prim_code = 0; F5_PTR_SET(p->tex_ptr, void, &g_statdraw_file_ui_tex);
            p++; j--;
        } while (j != 0);
    } while (i != 0);
}

void statdraw_render_file_arrows(void) {

    StatFileArrowRaw *p;
    s32 i;

    prim_reset_rdp_cache();
    p = (StatFileArrowRaw *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_FILE_ARROW_OFS);
    i = 2;
    do {
        u16 x;
        i--;
        if (((StatFileArrowWork *)g_stat_work)->routine_2 == i + 4) {
            prim_set_uv0(p, i * STATDRAW_FILE_ARROW_UV_STEP + STATDRAW_FILE_ARROW_UV_ACT_BASE, 8);
        } else {
            prim_set_uv0(p, i * STATDRAW_FILE_ARROW_UV_STEP + STATDRAW_FILE_ARROW_UV_IDLE_BASE, 8);
        }
        x = ((StatFileArrowWork *)g_stat_work)->preview_x + (i * STATDRAW_FILE_ARROW_STEP_X + STATDRAW_FILE_ARROW_BASE_X);
        prim_set_xy0(p, x - STATDRAW_FILE_ARROW_ADJ_X, ((StatFileArrowWork *)g_stat_work)->preview_y + STATDRAW_FILE_ARROW_Y_OFS);
        ((StatFileArrowOtHi *)g_game_state_hi)->ot_fg = (s32)F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((StatFileArrowOtHi *)g_game_state_hi)->ot_fg), p, 0, 0));
        p++;
    } while (i != 0);
}

void statdraw_init_file_page_bg(s32 tex_buf_addr) {

    StatFilePageBgSprt *sp;
    u32 idx;
    u16 h;
    s32 i, j;

    n64_sched_set_audio_pause(0);
    tex_buf_addr = (tex_buf_addr + 7) & ~7;
    sp = (StatFilePageBgSprt *)(F5_PTR_GET(g_arena_asset_work_buf, u8) + STATDRAW_ARENA_FILE_PAGE_BG_OFS);
    i = 2;
    if (g_stat_file_is_ex_mode == 0) {
        idx = ((StatFilePageBgGameState *)g_game_state)->file_log[((StatFilePageBgWork *)g_stat_work)->file_row * 8 + ((StatFilePageBgWork *)g_stat_work)->file_col];
        h = g_stat_file_meta_tbl[idx].bg_height;
    } else {
        s8 v = g_stat_work_file_sub_idx;
        s32 vv = v;
        s32 half = vv / 2;
        s32 twice = half << 1;
        vv = vv - twice;
        vv = vv & BYTE_MASK;
        if ((F5_PTR_ADDR(sp) << 1) & 1U) {
            sp->clut_ofs = twice;
        }
        if (vv == 0) {
            idx = ((StatFilePageBgGameState *)g_game_state)->ex_file_nibbles[(u8)half] >> 4;
        } else {
            idx = ((StatFilePageBgGameState *)g_game_state)->ex_file_nibbles[(u8)half] & BIT_MASK_4;
        }
        if ((F5_PTR_ADDR(sp) << 1) & 1U) {
            sp->clut_ofs = vv;
        }
        h = k_stat_ex_file_meta_tbl[idx].bg_height;
        if (idx >= STATDRAW_CAROUSEL_EX_IDX_LO && idx < STATDRAW_CAROUSEL_EX_IDX_HI) {
            idx = 1;
        }
    }
    prim_load_rom_tex(F5_PTR(void, tex_buf_addr), &g_statdraw_file_ui_tex, k_statdraw_file_bg_tex_ids[idx], 1);
    idx = STATDRAW_FILE_BG_TEX_FULL_W - h;
    do {
        prim_set_semi_trans_ft4(sp, 1);
        prim_set_rgb0_ft4(sp, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(sp, 0, 0);
        prim_set_sprt_wh(sp, STATDRAW_FILE_BG_TEX_FULL_W, idx);
        sp->clut_ofs = 0;
        F5_PTR_SET(sp->tex_ptr, void, &g_statdraw_file_ui_tex);
        sp++;
    } while (--i != 0);
    i = 2;
    do {
        prim_set_semi_trans_ft4(sp, 1);
        prim_set_rgb0_ft4(sp, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
        prim_set_uv0(sp, 0, STATDRAW_FILE_BG_TEX_FULL_W - h);
        prim_set_sprt_wh(sp, STATDRAW_FILE_BG_TEX_HALF_W, h);
        sp->clut_ofs = 0;
        F5_PTR_SET(sp->tex_ptr, void, &g_statdraw_file_ui_tex);
        sp++;
    } while (--i != 0);
    i = 2;
    do {
        i--;
        j = 2;
        do {
            prim_set_semi_trans_ft4(sp, 1);
            prim_set_rgb0_ft4(sp, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL, STATDRAW_RGB_NEUTRAL);
            prim_set_uv0(sp, i * STATDRAW_FILE_ARROW_UV_STEP_U + STATDRAW_FILE_ARROW_UV_BASE_U, STATDRAW_FILE_ARROW_UV_V);
            prim_set_sprt_wh(sp, STATDRAW_FILE_ARROW_W, STATDRAW_FILE_ARROW_H);
            F5_PTR_SET(sp->tex_ptr, void, &g_stat_ui_cursor_tex);
            sp->clut_ofs = STATDRAW_CLUT_ARROW_OFS;
            sp++;
        do { j--; } while (0); } while (j != 0);
    } while (i != 0);
    ((StatFilePageBgWork *)g_stat_work)->page_x = STATDRAW_FILE_PAGE_START_X;
    ((StatFilePageBgWork *)g_stat_work)->page_y = STATDRAW_FILE_PAGE_START_Y;
}

void statdraw_file_pickup_fade_noop(void) {

}

void statdraw_render_file_carousel_3d(void) {

    s32 i = 4;
    u32 j;

    g_gfx_camera_state.viewport_x = STATDRAW_CAROUSEL_VIEWPORT_X;
    g_gfx_camera_state.viewport_y = (((StatFileCarouselWork *)g_stat_work)->preview_y + STATDRAW_CAROUSEL_VIEWPORT_Y_OFS) * 4;
    gfx_cam_set_projection(STATDRAW_CAROUSEL_PROJ_H);
    camutil_set_lookat_matrix(&g_statdraw_file_cam_eye, &k_statdraw_file_cam_target);
    g_statdraw_file_cam_eye.eye_y = STATDRAW_CAROUSEL_EYE_Y_BASE - ((StatFileCarouselWork *)g_stat_work)->cam_scroll_y;

    do {
        i--;
        gfx_cam_emit_setup_dl(F5_PTR(void, ((F5_PTR_ADDR(&((StatFileCarouselWork *)g_stat_work)->cam_scroll_y) << 1) & 1U)));
        filemdl_transform_and_submit(&((StatFileCarouselWork *)g_stat_work)->arr[i], 0, i);
        j = STATDRAW_EX_FILE_MAX_COUNT; if (i != 3) { j = 8; }
        do {
            StatFileItemModelSlot *item;
            j--;
            item = &g_stat_file_item_slots[i * STATDRAW_FILE_ROW_SLOT_STRIDE + j];
            if (i == ((StatFileCarouselWork *)g_stat_work)->file_row && (s32)j == ((StatFileCarouselWork *)g_stat_work)->file_col) {
                item->model_ptr = g_stat_file_tag_selected_mdl;
            } else {
                item->model_ptr = g_stat_file_tag_unselected_mdl;
            }
            if (i != 3) {
                if (((StatFileCarouselGameState *)g_game_state)->file_log[i * 8 + j] != INVALID_IDX_U8) {
                    filemdl_transform_and_submit(item, 1, j);
                }
            } else {
                if (((StatFileCarouselGameState *)g_game_state)->ex_file_count != INVALID_IDX_U8 && j < ((StatFileCarouselGameState *)g_game_state)->ex_file_count) {
                    filemdl_transform_and_submit(item, 2, j);
                }
            }
        } while (j != 0);
        gfx_cam_flush_state();
    } while (i != 0);
}
