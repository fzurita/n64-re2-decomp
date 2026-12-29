/* Merged Pure-C TU: ovl01/game/ovl01_mod_244 (40 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
    void *tex_ptr;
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
    StatPickupAotEntry *cur_pickup_aot;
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
    StatItemEvtAot *cur_pickup_aot;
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
    StatFileEvtAot *cur_pickup_aot;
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
    void *ot_fg;
} StatQtyOtHi;
typedef struct {
    u8 u, v, w, h;
} StatUvRectU8;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    void *tex_ptr;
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
    void *tex_ptr;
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
    void *tex_ptr;
    u8 pad10[4];
} StatPortraitInitSprt;
typedef struct {
    u8 pad0[0x19A88];
    u8 player_id;
} StatPortraitInitGameState;
typedef struct {
    u8 pad_0[0xA];
    s16 clut_ofs;
    void *tex_ptr;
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
    void *tex_ptr;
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
    void *tex_ptr;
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
    void *tex_ptr;
    u8 pad10[4];
} StatTopBarInitSprt;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    void *tex_ptr;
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
    void *tex_ptr;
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
    void *tex_ptr;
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
    void *tex_ptr;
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
    void *ot_fg;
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
    void *tex_ptr;
    u8 pad1[4];
} StatEquipBoxInitSprt;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    void *tex_ptr;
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
    void *tex_ptr;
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
    void *tex_ptr;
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
    void *ot_top;
} StatEcgGameState;
typedef struct {
    u8 pad0[0x204];
    void *ot_fg;
} StatEcgOtHi;
typedef struct {
    u8 r, g, b, dr, dg, db;
} StatEcgHealthColor;
typedef struct {
    u8 pad0[0xA];
    s16 clut_ofs;
    void *tex_ptr;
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
typedef struct { u8 pad0[3]; s8 prim_code; u8 pad4[6]; s16 clut_ofs; void *tex_ptr; u8 pad10[4]; } StatFileArrowSprt;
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
    void *tex_ptr;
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
extern u16 *k_statdraw_file_page_rom_ids[];
extern u16 *k_statdraw_ex_file_page_rom_ids[];
extern u8 g_stat_file_is_ex_mode;
extern u8 g_mode_ovl_base[];
extern s32 k_tag_status_itp;
extern u16 k_stat_item_icon_rom_ids[];
extern u16 k_stat_item_examine_tex_ids[];
extern s32 g_stat_examine_photo_tex;
extern void (*k_statdraw_pickup_viewer_handlers[])(void);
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
extern u8 *k_statdraw_ecg_waveform_ptrs[];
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

extern s32 prim_draw_poly_ft4_quad(s32, u8 *, s32);
extern s32 prim_draw_tile(s32, StatItemboxTilePrim *);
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
extern void sndmgr_queue_sfx_3d(s32, s32);
extern u32 statcore_add_collected_file(s32);
extern s32 statcore_get_health_grade(void);
extern void msg_open_dialogue(s32, s32, s32, s32);
extern s32 statcore_is_two_slot_item(s32);
extern s32 statcore_find_or_count_empty(s32);
extern void esp_kill_by_bank_id(s32, u32, void *, u32);
extern void bitflag_set(void *, u16);
extern void statcore_set_inv_slot(s32, s32, s32, s32);
extern void statmenu_insert_item_and_icon(u8, u16, s32);
extern s32 msg_printf_small(s32, u16, s32, s32, u8 *);
extern void prim_set_semi_trans_line(StatEcgInitTile *, s32);
extern void prim_set_sprt_uv_wh(void *, s32, s32, s32, s32);
extern void gfx_cam_set_projection(s32);
extern void gfx_cam_flush_state(void);
extern void gfx_cam_emit_setup_dl(s32);
extern void camutil_set_lookat_matrix(StatFileCamEye *, void *);
extern void filemdl_transform_and_submit(void *, s32, s32);
void statdraw_render_all_qty_counts(void);
StatQtyDigitSprt *statdraw_emit_qty_digits(StatQtyDigitSprt *arg0, u32 arg1, u32 arg2, u32 arg3);
void statdraw_render_portraits(void);
void statdraw_render_msg_box_frame(void);
void statdraw_init_preview_frame(s32 arg0);
void statdraw_render_preview_frame(s32 arg0);
void statdraw_render_top_bar(void);
void statdraw_render_inv_grid_frame(void);
void statdraw_render_equip_box(void);
void statdraw_render_ecg_monitor(s32 arg0);
void statdraw_init_examine_photo(s32 arg0);
void statdraw_render_examine_photo(s32 arg0);
void statdraw_init_file_page_bg(s32 arg0);
void statdraw_file_pickup_fade_noop(void);

typedef union {
    s16 s;
    struct {
        u8 hi;
        u8 lo;
    } b;
} StatItemboxPulseVal;

extern StatItemboxPulseVal g_itembox_cursor_pulse_val;

void statdraw_render_itembox_panel(void) {
    extern void prim_reset_rdp_cache(void);
    extern s32 prim_draw_sprt(s32, StatItemboxSprtPrim *, s32, s32);
    extern s32 prim_draw_line_f2(s32, u8 *);
    extern void prim_set_rgb0_ft4(StatItemboxSprtPrim *, s32, s32, s32);
    extern void prim_set_rgb0_sprt(u8 *, s32, s32, s32);
    extern void prim_set_uv0(StatItemboxSprtPrim *, s32, s32);
    extern void prim_set_xy0(StatItemboxSprtPrim *, u16, u16);
    extern u8 *g_arena_asset_work_buf;
    extern StatItemboxGameState g_game_state;
    extern StatItemboxOtHi g_game_state_hi;
    extern StatItemboxWork g_stat_work;

    StatItemboxTilePrim *tile = (StatItemboxTilePrim *)(g_arena_asset_work_buf + 0x3B8F0);
    u8 *line = g_arena_asset_work_buf + 0x3B910;
    u8 *poly = g_arena_asset_work_buf + 0x3B800;
    u8 *poly_start = poly;
    StatItemboxSprtPrim *spr = (StatItemboxSprtPrim *)(g_arena_asset_work_buf + 0x3B970);
    StatItemboxWork *m = &g_stat_work;
    StatItemboxGameState *g = &g_game_state;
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
    if (g_itembox_cursor_pulse_val.s >= 0x3F) {
        g_itembox_cursor_pulse_val.s = 0x3F;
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
        tile->w = 0xBF;
        tile->h = 0x29;
        prim_set_rgb0_tile(tile, k_itembox_panel_tile_colors[i].r, k_itembox_panel_tile_colors[i].g, k_itembox_panel_tile_colors[i].b);
        tile++;
    } while (i != 0);
    prim_set_xy0(spr, k_itembox_panel_sprite_pos[24].x + bx, k_itembox_panel_sprite_pos[24].y + by);
    spr->tex_ptr = &g_stat_ui_cursor_tex;
    spr->clut_ofs = 0xC0;
    if (m->routine_1 == 2) {
        prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
    } else {
        prim_set_rgb0_ft4(spr, 0x40, 0x40, 0x40);
    }
    spr++;
    prim_set_xy0(spr, k_itembox_panel_sprite_pos[23].x + bx, k_itembox_panel_sprite_pos[23].y + by);
    spr->tex_ptr = &g_stat_ui_main_tex;
    spr->clut_ofs = 0;
    spr++;
    prim_set_xy0(spr, k_itembox_panel_sprite_pos[22].x + bx, k_itembox_panel_sprite_pos[22].y + by);
    if ((g->pad_held & 0x4008) && m->routine_2 != 0) {
        prim_set_uv0(spr, 0x12, 0x64);
    } else {
        prim_set_uv0(spr, 0x12, 0x78);
    }
    spr++;
    prim_set_xy0(spr, k_itembox_panel_sprite_pos[21].x + bx, k_itembox_panel_sprite_pos[21].y + by);
    if ((g->pad_held & 0x1004) && m->routine_2 != 0) {
        prim_set_uv0(spr, 0x12, 0x3C);
    } else {
        prim_set_uv0(spr, 0x12, 0x50);
    }
    spr++;
    i = 5;
    do {
        i--;
        prim_set_xy0(spr, k_itembox_panel_sprite_pos[20 - i].x + bx, k_itembox_panel_sprite_pos[20 - i].y + by + (((m->box_scroll_top + i) & 0x3F) * 2));
        spr++;
    } while (i != 0);
    i = 16;
    do {
        i--;
        prim_set_xy0(spr++, k_itembox_panel_sprite_pos[i].x + bx, k_itembox_panel_sprite_pos[i].y + by);
    } while (i != 0);
    if (m->routine_2 == 2 || m->routine_2 == 3) {
        if (m->routine_2 == 2) {
            dy = -0x14;
            idx_off = -1;
        }
        if (m->routine_2 == 3) {
            dy = 0x64;
            idx_off = 5;
        }
        if (g->box[(m->box_scroll_top + idx_off) & 0x3F].size != 0) {
            prim_set_ft4_uv_wh(poly, 0x28, 0, 0x50, 0x1E);
            w = 0x30;
        } else {
            prim_set_ft4_uv_wh(poly, 0x28, 0, 0x28, 0x1E);
            w = 0x18;
        }
        {
            s32 y0 = dy + 0x1B;
            s32 y1 = dy + 0x2E;
            prim_set_xy4(poly,
                (u16)(m->panel_x + 0x92), (s8)m->box_scroll_ofs + (m->panel_y + y0),
                m->panel_x + w + 0x93, (s8)m->box_scroll_ofs + (m->panel_y + y0),
                (u16)(m->panel_x + 0x92), (s8)m->box_scroll_ofs + (m->panel_y + y1),
                m->panel_x + w + 0x93, (s8)m->box_scroll_ofs + (m->panel_y + y1));
        }
    } else {
        poly_start += 0x28;
    }
    poly += 0x28;
    {
        s32 bx92;
        s32 by1D;
        i = 5;
        bx92 = (u16)(bx + 0x92);
        by1D = by + 0x1D;
        do {
                s32 y0;
            s32 y1;
            i--;
            if (g->box[(m->box_scroll_top + i) & 0x3F].size != 0) {
                prim_set_ft4_uv_wh(poly, 0x28, (i + 1) * 0x1E, 0x50, 0x1E);
                w = 0x30;
            } else {
                prim_set_ft4_uv_wh(poly, 0x28, (i + 1) * 0x1E, 0x28, 0x1E);
                w = 0x18;
            }
            y0 = i * 0x14 + 0x1B;
            y1 = i * 0x14 + 0x2E;
            prim_set_xy4(poly,
                bx92, (s8)m->box_scroll_ofs + (by + y0),
                bx + w + 0x93, (s8)m->box_scroll_ofs + (by + y0),
                bx92, (s8)m->box_scroll_ofs + (by + y1),
                bx + w + 0x93, (s8)m->box_scroll_ofs + (by + y1));
            poly += 0x28;
            if (g->box[(i + m->box_scroll_top) & 0x3F].id != 0) {
                statcore_draw_item_name(bx + 7, (by1D + i * 0x14) + (s8)m->box_scroll_ofs, 6, g->box[(i + m->box_scroll_top) & 0x3F].id);
            } else {
                statcore_draw_item_name(bx + 7, (i * 0x14 + by1D) + (s8)m->box_scroll_ofs, 6, 0x64);
            }
        } while (i != 0);
    }
    {
        s32 dy2 = (0x3F - ((m->box_scroll_top - 4) & 0x3F)) * 0x14 + 7;
        s32 y = by + dy2;
        u32 t;
        prim_set_tile_xy_wh(line, bx + 5, (s8)m->box_scroll_ofs + y, bx + 0xC4, (s8)m->box_scroll_ofs + y);
        t = (m->box_scroll_top + 2) & 0x3F;
        if (t < 5 || t == 0x3F) {
            line += 0x10;
        }
    }
    i = 2;
    do {
        i--;
        prim_set_tile_xy_wh(line, bx + 5, by + (i * 0x14 + 0x42), bx + 0xC4, by + (i * 0x14 + 0x42));
        if (m->routine_2 != 0) {
            prim_set_rgb0_sprt(line, (g_itembox_cursor_pulse_val.b.lo + 0x50) & 0xFF, (g_itembox_cursor_pulse_val.b.lo + 0x40) & 0xFF, g_itembox_cursor_pulse_val.b.lo & 0x1F);
        } else {
            prim_set_rgb0_sprt(line, 0x30, 0x20, 8);
        }
        line += 0x10;
    } while (i != 0);
    prim_reset_rdp_cache();
    do {
        poly -= 0x28;
        g_game_state_hi.ot_fg = prim_draw_poly_ft4_quad(g_game_state_hi.ot_fg, poly, 0);
    } while (poly > poly_start);
    do {
        spr--;
        prim_reset_rdp_cache();
        g_game_state_hi.ot_bg = prim_draw_sprt(g_game_state_hi.ot_bg, spr, 0, 0);
    } while ((u8 *)spr > g_arena_asset_work_buf + 0x3B970);
    do {
        line -= 0x10;
        g_game_state_hi.ot_fg = prim_draw_line_f2(g_game_state_hi.ot_fg, line);
    } while (line > g_arena_asset_work_buf + 0x3B910);
    prim_reset_rdp_cache();
    do {
        tile--;
        tile->prim_code = 0x60;
        g_game_state_hi.ot_bg = prim_draw_tile(g_game_state_hi.ot_bg, tile);
    } while ((u8 *)tile > g_arena_asset_work_buf + 0x3B8F0);
}

void statdraw_load_file_page_text(void) {
    extern u16 rom_archive_load_entry(u16, u8 *, s32, void *);
    extern StatFileLoadGameState g_game_state;
    extern StatFileLoadWork g_stat_work;
    extern u8 *g_statdraw_file_line_ptrs[15];

    StatFileLoadWork *bf = &g_stat_work;
    s32 i;
    u8 idx;
    u16 *entry;
    u8 *p;
    u8 *end;

    for (i = 14; i >= 0; i--) {
        g_statdraw_file_line_ptrs[i] = NULL;
    }
    if (g_stat_file_is_ex_mode == 0) {
        idx = g_game_state.file_log[bf->file_row * 8 + bf->file_col];
        entry = k_statdraw_file_page_rom_ids[idx];
    } else {
        s8 x = (u8)bf->file_col;
        u8 q = x / 2;
        u8 r = x % 2;
        if (r == 0) {
            idx = g_game_state.ex_file_nibbles[q] >> 4;
        } else {
            idx = g_game_state.ex_file_nibbles[q] & 0xF;
        }
        entry = k_statdraw_ex_file_page_rom_ids[idx];
    }
    end = g_mode_ovl_base + rom_archive_load_entry(entry[bf->file_page], g_mode_ovl_base, 0, &k_tag_file_txt);
    p = g_mode_ovl_base;
    i = 0;
    while (p < end) {
        g_statdraw_file_line_ptrs[i++] = p;
        while (p < end && *p != 0xD) {
            p++;
        }
        if (p >= end) {
            break;
        }
        if (*p == 0xD) {
            *p = 0;
            p += 2;
        }
    }
    if (i >= 15) {
        task_exit();
    }
    *p = 0;
}

void statdraw_open_pickup_viewer(void) {
    extern void rom_archive_load_entry(u32, u8 *, s32, void *);
    extern u8 *prim_load_rom_tex(u8 *, void *, u32, s32);
    extern u8 *g_arena_asset_work_buf;
    extern StatPickupOpenGameState g_game_state;
    extern StatPickupOpenWork g_stat_work;
    extern u8 *g_statdraw_pickup_icon_buf;

    StatPickupOpenWork *m = &g_stat_work;

    if (g_game_state.pickup_item_id < 104) {
        u8 *ptr;
        m->routine_0 = 1;
        m->routine_1 = 2;
        m->pickup_is_file = 0;
        ptr = prim_load_rom_tex(g_arena_asset_work_buf + 0x44800, &g_stat_examine_photo_tex, k_stat_item_examine_tex_ids[g_game_state.pickup_item_id], 1);
        g_statdraw_pickup_icon_buf = ptr;
        rom_archive_load_entry(k_stat_item_icon_rom_ids[g_game_state.pickup_item_id], ptr, 0, &k_tag_status_itp);
        if (g_game_state.pickup_item_id >= 14 && g_game_state.pickup_item_id <= 19) {
            rom_archive_load_entry(k_stat_item_icon_rom_ids[g_game_state.pickup_item_id + 86], g_statdraw_pickup_icon_buf + 0x4B0, 0, &k_tag_status_itp);
        }
        statdraw_init_examine_photo(1);
        statdraw_init_preview_frame(0);
        fade_start_channel(0x200, -0x1800, 7, 1);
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
        u32 v = statcore_add_collected_file(g_game_state.pickup_item_id - 104);
        u8 *b;
        u8 *a;
        m->file_row = v >> 3;
        m->file_col = v & 7;
        m->file_page = 0;
        m->pickup_is_file = 1;
        if ((u8)(g_game_state.pickup_item_id - 129) < 16) {
            u8 one = 1 | (((u32)m << 1) & 1U);
            m->file_row = 3;
            m->file_col = v;
            g_stat_file_is_ex_mode = one;
        } else {
            g_stat_file_is_ex_mode = 0;
        }
        statdraw_load_file_page_text();
        fade_set_bg_clear_mode(2, 1);
        b = g_arena_asset_work_buf + 0x3C004;
        a = g_arena_asset_work_buf + 0x3BB64;
        if (a < b) {
            a = b;
        }
        statdraw_init_file_page_bg(a + 0xA64);
        m->page_x = 312;
        m->routine_0 = 1;
        m->routine_1 = 4;
        m->routine_2 = 3;
        fade_start_channel(0x200, -0x1800, 7, 1);
        do {
            task_sleep(1);
            statdraw_file_pickup_fade_noop();
        } while (fade_is_channel_done(0) == 0);
        sndmgr_queue_sfx_3d(0x04080000, 0);
    }
    n64_sched_set_audio_pause(1);
}

void statdraw_update_pickup_viewer(void) {
    extern StatPickupUpdWork g_stat_work;

    k_statdraw_pickup_viewer_handlers[g_stat_work.routine_1]();
    if (g_stat_work.pickup_is_file == 0) {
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
    extern StatPickupCheckGameState g_game_state;
    extern StatPickupCheckWork g_stat_work;
    extern StatPickupItemAttr g_stat_item_attr_tbl[];

    s32 free_cnt = statcore_find_or_count_empty(1);
    u32 i = 0;
    StatPickupAotPayload *p = (g_game_state.cur_pickup_aot->sat_flags & 0x80) ? &g_game_state.cur_pickup_aot->quad_payload : &g_game_state.cur_pickup_aot->rect_payload;
    s32 special = 0x4E;

    if (g_game_state.status_flg >= 0) {
        special = 0x52;
    }
    if (g_game_state.pickup_item_id == special) {
        g_stat_work.routine_1 = 3;
        g_stat_work.routine_2 = 0x13;
        g_stat_work.stack_flag = 0;
        return;
    }
    if ((u32)(g_game_state.pickup_item_id - 20) < 12) {
        do {
            if (g_game_state.pickup_item_id == g_game_state.inv_slots[i].id) {
                if ((g_stat_item_attr_tbl[g_game_state.inv_slots[i].id].max_qty - p->quantity) >= g_game_state.inv_slots[i].qty) {
                    g_stat_work.stack_slot_idx = i;
                    g_stat_work.stack_flag = 1;
                    goto do_ok;
                }
            }
            i++;
        } while (i < g_game_state.max_inv_slots);
    }
    if (free_cnt > 0) {
        if (free_cnt == 1 && statcore_is_two_slot_item(g_game_state.pickup_item_id) != 0) {
            msg_open_dialogue(0xAF0010, 0xE400, 4, 0);
        } else {
do_ok:
            msg_open_dialogue(0xAF0010, 0xE400, 0, 0);
            g_stat_work.routine_2 = 1;
        }
    } else {
        msg_open_dialogue(0xAF0010, 0xE400, 1, 0);
    }
    g_stat_work.routine_1 = 3;
}

void statdraw_handle_item_pickup(void) {
    extern StatItemHandleGameState g_game_state;
    extern StatItemHandleWork g_stat_work;
    extern s16 g_statdraw_examine_photo_w;
    extern s16 g_statdraw_examine_photo_h;
    extern s32 g_statdraw_pickup_icon_buf;

    StatItemHandleWork *m = &g_stat_work;
    switch (m->routine_2) {
        case STAT_ITEM_PICKUP_WAIT_CLOSE:
            if (!(g_msg_work.msg_status & 0x80)) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                m->routine_1 = 0;
            }
            break;
        case STAT_ITEM_PICKUP_WAIT_CHOICE:
            if (!(g_msg_work.msg_status & 0x80)) {
                if (!(g_msg_work.msg_status & 1)) {
                    s32 idx;
                    if (m->stack_flag != 0) {
                        idx = m->stack_slot_idx;
                    } else {
                        idx = statcore_find_or_count_empty(0);
                    }
                    if (g_game_state.status_flg >= 0) {
                        if (g_game_state.pickup_item_id == 0x52) {
                            sndmgr_queue_sfx_3d(0x04060000, 0);
                            idx = 0xA;
                        }
                    } else {
                        if (g_game_state.pickup_item_id == 0x4E) {
                            sndmgr_queue_sfx_3d(0x04060000, 0);
                            idx = 0xA;
                        }
                    }
                    {
                        u8 fly_steps;
                        g_statdraw_examine_photo_x = k_statdraw_pickup_fly_targets[idx].start_x;
                        g_statdraw_examine_photo_y = k_statdraw_pickup_fly_targets[idx].start_y;
                        g_statdraw_pickup_fly_vel_x = k_statdraw_pickup_fly_targets[idx].vel_x;
                        fly_steps = k_statdraw_pickup_fly_targets[idx].fly_steps;
                        m->routine_2 = 2;
                        m->fly_timer = fly_steps;
                    }
                } else {
                    m->routine_2 = 4;
                }
            }
            break;
        case STAT_ITEM_PICKUP_FLY_ICON:
            if (m->fly_timer != 0) {
                g_statdraw_examine_photo_x += m->fly_timer + 8;
                g_statdraw_examine_photo_y += g_statdraw_pickup_fly_vel_y;
                g_statdraw_examine_photo_w -= 6;
                if (g_statdraw_examine_photo_w < 0x2E) {
                    g_statdraw_examine_photo_w = 0x2D;
                }
                g_statdraw_examine_photo_h -= 4;
                if (g_statdraw_examine_photo_h < 0x1F) {
                    g_statdraw_examine_photo_h = 0x1E;
                }
                m->fly_timer--;
            }
            g_statdraw_pickup_fly_step++;
            if (g_statdraw_pickup_fly_step == 0x12) {
                m->routine_2++;
            }
            break;
        case STAT_ITEM_PICKUP_COMMIT: {
            StatItemEvtAot *p = g_game_state.cur_pickup_aot;
            StatItemEvtPayload *s;
            u8 idx;
            u32 flg;
            p->sce_type = 0;
            if (p->sat_flags & 0x80) {
                s = (StatItemEvtPayload *)&p->quad_payload_w0;
            } else {
                s = (StatItemEvtPayload *)&p->rect_payload_w0;
            }
            if (m->stack_flag != 0) {
                g_game_state.inv[m->stack_slot_idx].qty += ((u8 *)&s->quantity)[1];
            } else {
                if (g_game_state.status_flg >= 0) {
                    if (g_game_state.pickup_item_id == 0x52) {
                        statcore_set_inv_slot(0xA, 0x52, 1, 0);
                    } else {
                        statmenu_insert_item_and_icon(g_game_state.pickup_item_id, s->quantity, g_statdraw_pickup_icon_buf);
                    }
                } else {
                    if (g_game_state.pickup_item_id == 0x4E) {
                        statcore_set_inv_slot(0xA, 0x4E, 1, 0);
                    } else {
                        statmenu_insert_item_and_icon(g_game_state.pickup_item_id, s->quantity, g_statdraw_pickup_icon_buf);
                    }
                }
            }
            g_game_state.last_pickup_arg = s->item_arg;
            if (g_game_state.stage_id >= 4) {
                bitflag_set(&g_item_picked_flags_b, s->flag_bit);
            } else {
                bitflag_set(&g_item_picked_flags_a, s->flag_bit);
            }
            idx = s->omodel_idx;
            if (idx < 0x20U) {
                g_game_state.omodel_array[idx].be_flg = 0;
            }
            flg = s->pickup_flags;
            if (flg & 0x80) {
                flg = (flg & 0x60) >> 5;
                if (flg == 0) {
                    flg = 1;
                }
                flg = (flg * 8) + 7;
                esp_kill_by_bank_id(5, flg & 0xFF, &g_omodel_item_slots[idx], idx);
            }
            msg_open_dialogue(0xAF0010, 0xE400, 6, 0);
            m->routine_2 = 0;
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
            sndmgr_queue_sfx_3d(0x04050000, 0);
            m->routine_1 = 0;
            break;
        case STAT_ITEM_PICKUP_SPECIAL_WAIT:
            if (g_stat_work.stack_flag++ >= 0x33U) {
                m->routine_2++;
            }
            break;
        case STAT_ITEM_PICKUP_SPECIAL_FLY:
            m->routine_2 = 2;
            m->stack_flag = 0;
            g_statdraw_examine_photo_x = k_statdraw_pickup_fly_targets[10].start_x;
            g_statdraw_examine_photo_y = k_statdraw_pickup_fly_targets[10].start_y;
            g_statdraw_pickup_fly_vel_x = k_statdraw_pickup_fly_targets[10].vel_x;
            m->fly_timer = k_statdraw_pickup_fly_targets[10].fly_steps;
            sndmgr_queue_sfx_3d(0x04060000, 0);
            break;
    }
}

void statdraw_render_file_page(void) {
    extern s32 prim_draw_sprt(s32, StatFileBgSprtPrim *, s32, s32);
    extern void prim_set_rgb0_ft4(StatFileBgSprtPrim *, s32, s32, s32);
    extern void prim_set_uv0(StatFileBgSprtPrim *, s32, s32);
    extern void prim_set_xy0(StatFileBgSprtPrim *, s32, s32);
    extern void prim_set_sprt_wh(StatFileBgSprtPrim *, s32, s32);
    extern u8 *g_arena_asset_work_buf;
    extern StatFileRenderGameState g_game_state;
    extern StatFileRenderWork g_stat_work;
    extern StatFileMetaEntry g_stat_file_meta_tbl[];
    extern StatFileMetaEntry k_stat_ex_file_meta_tbl[];
    extern u8 *g_statdraw_file_line_ptrs[];

    StatFileBgSprtPrim *s = (StatFileBgSprtPrim *)(g_arena_asset_work_buf + 0x3F900);
    u32 i = 0;
    StatFileRenderWork *m = &g_stat_work;
    u16 val;
    u16 y;
    s32 st, q, two_q;

    if (g_stat_file_is_ex_mode == 0) {
        val = g_stat_file_meta_tbl[g_game_state.file_log[m->file_row * 8 + m->file_col]].max_page;
    } else {
        st = (s8)(u8)m->file_col;
        q = st / 2;
        two_q = q << 1;
        st = st - two_q;
        st = st & 0xFF;
        if (st == 0) {
            val = k_stat_ex_file_meta_tbl[g_game_state.ex_file_nibbles[(u8)q] >> 4].max_page;
        } else {
            val = k_stat_ex_file_meta_tbl[g_game_state.ex_file_nibbles[(u8)q] & 0xF].max_page;
        }
    }

    y = m->page_y;
    for (; i < 15; i++, y += 0x11) {
        u8 *ptr = g_statdraw_file_line_ptrs[i];
        if (ptr != NULL && *ptr != 0) {
            msg_printf_small(m->page_x, y, 0, 0x4000, ptr);
        }
    }

    s++;
    prim_set_xy0(s, 0x64, 0x3C);
    g_game_state.ot_top = prim_draw_sprt(g_game_state.ot_top, s, 0, 0);

    s++;
    if (m->file_page == val) {
        prim_set_sprt_wh(s, 0x2A, 0xE);
        prim_set_uv0(s, 0x38, 0xC);
        prim_set_xy0(s, 0x118, 0x6E);
        s->clut_ofs = 0;
        if (m->routine_2 == 1 || m->routine_2 == 0xE) {
            prim_set_rgb0_ft4(s, 0x80, 0x80, 0x80);
        } else {
            prim_set_rgb0_ft4(s, 0x30, 0x30, 0x30);
        }
    } else {
        prim_set_sprt_wh(s, 0xC, 0xD);
        prim_set_uv0(s, 0x2A, 0xC);
        prim_set_xy0(s, m->arrow_blink_dir * 3 + 0x11A, 0x6E);
        s->clut_ofs = 0x40;
        prim_set_rgb0_ft4(s, 0x80, 0x80, 0x80);
    }

    if (m->routine_2 < 2 || (m->routine_2 >= 0xD && m->routine_2 <= 0xE)) {
        g_game_state.ot_top = prim_draw_sprt(g_game_state.ot_top, s, 0, 0);
    }

    s++;
    prim_set_rgb0_ft4(s, 0x80, 0x80, 0x80);
    prim_set_xy0(s, (u16)(0xC - m->arrow_blink_dir * 3), 0x6E);

    if (m->routine_2 == 0 && m->file_page != 0) {
        g_game_state.ot_top = prim_draw_sprt(g_game_state.ot_top, s, 0, 0);
    }
    if (m->routine_2 == 0xD && m->file_page != 0) {
        g_game_state.ot_top = prim_draw_sprt(g_game_state.ot_top, s, 0, 0);
    }

    if (((u32)s << 1) & 1U) { two_q = g_stat_file_is_ex_mode; g_stat_file_is_ex_mode = two_q; }
    if (((u32)m << 1) & 1U) { s32 b0 = g_stat_file_is_ex_mode; st = (s32)m + 3; g_stat_file_is_ex_mode = b0 + st; }
}

void statdraw_handle_file_pickup(void) {
    extern StatFileHandleGameState g_game_state;
    extern StatFileHandleWork g_stat_work;
    extern StatFileHandleMeta g_stat_file_meta_tbl[];
    extern StatFileHandleMeta k_stat_ex_file_meta_tbl[];

    StatFileHandleGameState *g = &g_game_state;
    StatFileHandleWork *m = &g_stat_work;

    switch (m->routine_2) {
        case STAT_FILE_PICKUP_READ: {
            u32 max_page;
            if (g_stat_file_is_ex_mode == 0) {
                max_page = g_stat_file_meta_tbl[g_game_state.file_log[m->file_row * 8 + m->file_col]].max_page;
            } else {
                s8 x = m->file_col;
                u8 half = x / 2;
                u8 rem = x % 2;
                if (rem == 0) {
                    max_page = k_stat_ex_file_meta_tbl[g_game_state.ex_file_nibbles[half] >> 4].max_page;
                } else {
                    max_page = k_stat_ex_file_meta_tbl[g_game_state.ex_file_nibbles[half] & 0xF].max_page;
                }
            }
            if (m->arrow_blink_dir != 0) {
                if (m->arrow_blink_val < 0xAU) {
                    m->arrow_blink_dir = 0;
                }
                m->arrow_blink_val -= 2;
            } else {
                if (m->arrow_blink_val >= 0x51U) {
                    m->arrow_blink_dir = 1;
                }
                m->arrow_blink_val += 2;
            }
            if (g->pad_trig & 0x2000) {
                m->routine_2 = 6;
                msg_open_dialogue(0xAF0010, 0xE400, 0xA, 0);
                sndmgr_queue_sfx_3d(0x04050000, 0);
            } else if (g_game_state.system_flg < 0 && (g->pad_held & 0xA000)) {
                if (g->pad_held & 0x2000) {
                    if (m->file_page < max_page) {
                        m->file_page++;
                        m->routine_2 = 2;
                        goto sfx_408;
                    }
                    m->routine_2 = 1;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                if ((g->pad_held & 0x8000) && m->file_page != 0) {
                    m->file_page--;
                    m->routine_2 = 4;
sfx_408:
                    sndmgr_queue_sfx_3d(0x04080000, 0);
                }
            }
            statdraw_render_file_page();
            break;
        }
        case STAT_FILE_PICKUP_END_PROMPT:
            if (g_game_state.system_flg < 0) {
                if (g->pad_held & 0x8000) {
                    m->routine_2 = 0;
                    m->arrow_blink_dir = 0;
                    m->arrow_blink_val = 2;
                }
            }
            if (g->pad_trig & 0x3000) {
                m->routine_2 = 6;
                msg_open_dialogue(0xAF0010, 0xE400, 0xA, 0);
                sndmgr_queue_sfx_3d(0x04060000, 0);
            }
            statdraw_render_file_page();
            break;
        case STAT_FILE_PICKUP_SLIDE_NEXT_OUT:
        case STAT_FILE_PICKUP_SLIDE_NEXT_IN:
            if (m->slide_step++ >= 0xBU) {
                if (m->routine_2 == 2) {
                    statdraw_load_file_page_text();
                    m->page_x = 0x138;
                    m->routine_2 = 3;
                } else {
                    m->routine_2 = 0;
                }
                m->slide_step = 0;
                m->arrow_blink_dir = 0;
                m->arrow_blink_val = 2;
            } else {
                if (m->routine_2 == 2) {
                    m->page_x -= k_statdraw_file_pickup_slide_steps[m->slide_step];
                } else {
                    m->page_x -= k_statdraw_file_pickup_slide_steps[0xB - m->slide_step];
                }
            }
            statdraw_render_file_page();
            break;
        case STAT_FILE_PICKUP_SLIDE_PREV_OUT:
        case STAT_FILE_PICKUP_SLIDE_PREV_IN:
            if (m->slide_step++ >= 0xBU) {
                if (m->routine_2 == 4) {
                    statdraw_load_file_page_text();
                    m->page_x = -0x106;
                    m->routine_2 = 5;
                } else {
                    m->routine_2 = 0;
                }
                m->slide_step = 0;
                m->arrow_blink_dir = 0;
                m->arrow_blink_val = 2;
            } else {
                if (m->routine_2 == 4) {
                    m->page_x += k_statdraw_file_pickup_slide_steps[m->slide_step];
                } else {
                    m->page_x += k_statdraw_file_pickup_slide_steps[0xB - m->slide_step];
                }
            }
            statdraw_render_file_page();
            break;
        case STAT_FILE_PICKUP_COMMIT:
            if (!(g_msg_work.msg_status & 0x80)) {
                StatFileEvtAot *p = g_game_state.cur_pickup_aot;
                StatFileEvtPayload *s;
                u8 idx, flg;
                p->sce_type = 0;
                if (p->sat_flags & 0x80) {
                    s = (StatFileEvtPayload *)&p->quad_payload_w0;
                } else {
                    s = (StatFileEvtPayload *)&p->rect_payload_w0;
                }
                g->last_pickup_arg = s->file_arg;
                if (g_game_state.stage_id >= 4) {
                    bitflag_set(&g_item_picked_flags_b, s->flag_bit);
                } else {
                    bitflag_set(&g_item_picked_flags_a, s->flag_bit);
                }
                idx = s->omodel_idx;
                if (idx < 0x20U) {
                    g->omodel_array[idx].be_flg = 0;
                }
                flg = s->pickup_flags;
                if (flg & 0x80) {
                    esp_kill_by_bank_id(5, ((u32)(flg & 0x60) >> 2) | 7, &g_omodel_item_slots[idx], idx);
                }
                sndmgr_queue_sfx_3d(0x04050000, 0);
                m->routine_1 = 0;
            }
            g_stat_file_is_ex_mode = 0;
            break;
    }
}

void statdraw_init_qty_digit_sprites(void) {
    extern void prim_set_rgb0_ft4();
    extern void prim_set_sprt_wh();
    extern s32 prim_set_semi_trans_ft4();
    extern s32 g_arena_asset_work_buf;

    s32 var_s1;
    u32 temp_v1;
    u32 var_s0;

    temp_v1 = g_arena_asset_work_buf + 0x3C004;
    var_s0 = g_arena_asset_work_buf + 0x3BB64;
    if (var_s0 < temp_v1) {
        var_s0 = temp_v1;
    }
    var_s1 = 0x50;
    do {
        var_s1 -= 1;
        prim_set_semi_trans_ft4((void *) var_s0, 0);
        prim_set_rgb0_ft4((void *) var_s0, 0x80, 0x80, 0x80);
        prim_set_sprt_wh((void *) var_s0, 8, 9);
        (*(s32 **)((s8 *)(var_s0) + (0xC))) = &g_stat_ui_cursor_tex;
        var_s0 += 0x14;
    } while (var_s1 != 0);
}

void statdraw_render_all_qty_counts(void) {
    extern u32 g_arena_asset_work_buf;
    extern StatQtySaveHi g_game_state_save_hi;
    extern StatQtyWork g_stat_work;
    extern StatQtyItemAttr g_stat_item_attr_tbl[];

    u32 a1;
    u32 v1;
    u32 i;
    s32 s4;
    StatQtyInvSlot *s0;
    StatQtyItemAttr *t0;
    StatQtyWork *menu;
    u32 info;
    s32 a3;
    s32 s7;
    u8 mode;

    v1 = g_arena_asset_work_buf + 0x3C004;
    a1 = g_arena_asset_work_buf + 0x3BB64;
    if (a1 < v1) {
        a1 = v1;
    }
    menu = &g_stat_work;
    info = (u32)g_stat_item_attr_tbl;
    i = 13;
    s4 = 0;
    for (; i != 0; ) {
        i--;
        s0 = &g_game_state_save_hi.slots[i];
        t0 = (StatQtyItemAttr *)((s0->id << 3) + info);
        a3 = 0;
        if (t0->display_flags & 0x80) {
            a3 = 10;
        }
        if (s0->flg == 2) {
            a1 += 0x50;
        } else if (i >= g_game_state_save_hi.max_slots) {
            a1 += 0x50;
        } else {
            a1 = statdraw_emit_qty_digits(a1, s0->cnt, ((k_statdraw_qty_digit_pos[i].x + menu->grid_x) << 16) + k_statdraw_qty_digit_pos[i].y + menu->grid_y, (a3 << 16) | t0->display_flags);
        }
    }

    s0 = &g_game_state_save_hi.slots[menu->equip_slot_idx];
    if (menu->equip_slot_idx != 0x80) {
        t0 = (StatQtyItemAttr *)((s0->id << 3) + info);
        a3 = 0;
        if (t0->display_flags & 0x80) {
            a3 = 10;
        }
        if (s0->flg == 0) {
            s4 = 0x14;
        }
        if (menu->screen_mode == 1) {
            s4 += 0x36;
        }
        a1 = statdraw_emit_qty_digits(a1, s0->cnt, ((k_statdraw_qty_digit_pos[11].x + menu->grid_x + s4) << 16) + (k_statdraw_qty_digit_pos[11].y + menu->grid_y), (a3 << 16) | t0->display_flags);
    } else {
        a1 += 0x50;
    }

    if (menu->screen_mode == 1) {
        mode = menu->routine_2;
        if (mode == 3) {
            s7 = 0x52;
            s0 = &g_game_state_save_hi.box[(menu->box_scroll_top + 5) & 0x3F];
        }
        if (mode == 2) {
            s7 = -0x26;
            s0 = &g_game_state_save_hi.box[(menu->box_scroll_top - 1) & 0x3F];
        }
        t0 = (StatQtyItemAttr *)((s0->id << 3) + info);
        a3 = 0;
        if (t0->display_flags & 0x80) {
            a3 = 10;
        }
        if (mode == 2 || mode == 3) {
            a1 = statdraw_emit_qty_digits(a1, s0->cnt, ((k_statdraw_qty_digit_pos[i + 12].x + menu->grid_x) << 16) + (menu->grid_y + menu->box_scroll_ofs + s7), (a3 << 16) | t0->display_flags);
        }
        for (i = 5; i != 0; ) {
            i--;
            s0 = &g_game_state_save_hi.box[(menu->box_scroll_top + i) & 0x3F];
            t0 = (StatQtyItemAttr *)((s0->id << 3) + info);
            a3 = 0;
            if (t0->display_flags & 0x80) {
                a3 = 10;
            }
            a1 = statdraw_emit_qty_digits(a1, s0->cnt, ((k_statdraw_qty_digit_pos[i + 13].x + menu->grid_x) << 16) + k_statdraw_qty_digit_pos[i + 13].y + menu->grid_y + menu->box_scroll_ofs, (a3 << 16) | t0->display_flags);
        }
    }
}

StatQtyDigitSprt *statdraw_emit_qty_digits(StatQtyDigitSprt *arg0, u32 arg1, u32 arg2, u32 arg3) {
    extern void *prim_draw_sprt(void *, StatQtyDigitSprt *, s32, s32);
    extern void prim_set_uv0(StatQtyDigitSprt *, u16, u16);
    extern void prim_set_xy0(StatQtyDigitSprt *, u16, u16);
    extern StatQtyOtHi g_game_state_hi;

    s32 xoff;
    s32 i;

    xoff = 0;
    if ((arg3 & 0x7F) == 4) {
        return arg0 + 4;
    }
    if (arg1 == 0xFF ||
        (g_statdraw_qty_digit_buf[0] = arg3 >> 16,
         g_statdraw_qty_digit_buf[3] = arg1 / 100,
         g_statdraw_qty_digit_buf[2] = (arg1 % 100) / 10,
         g_statdraw_qty_digit_buf[1] = (arg1 % 100) % 10,
         (arg3 & 0x10) != 0)) {
        i = 2;
        do {
            i--;
            prim_set_xy0(arg0, (arg2 >> 16) + xoff, arg2);
            prim_set_uv0(arg0, 96 - i * 8, 26);
            arg0->clut_ofs = ((arg3 & 0xF) + 2) << 5;
            g_game_state_hi.ot_fg = prim_draw_sprt(g_game_state_hi.ot_fg, arg0, 0, 0);
            xoff += 7;
            arg0++;
        } while (i != 0);
        arg0 += 2;
    } else {
        i = 4;
        do {
            i--;
            if ((g_statdraw_qty_digit_buf[3] != 0 || (i != 3 && (g_statdraw_qty_digit_buf[2] != 0 || i != 2))) &&
                (g_statdraw_qty_digit_buf[0] != 0 || i != 0)) {
                prim_set_xy0(arg0, (arg2 >> 16) + xoff, arg2);
                prim_set_uv0(arg0, g_statdraw_qty_digit_buf[i] * 8, 26);
                xoff += 7;
                arg0->clut_ofs = ((arg3 & 0xF) + 2) << 5;
                g_game_state_hi.ot_fg = prim_draw_sprt(g_game_state_hi.ot_fg, arg0, 0, 0);
            }
            { s32 da = i ^ xoff; s32 db = da ^ (s32)arg2; da ^= db; db ^= da; }
            arg0++;
        } while (i != 0);
    }
    return arg0;
}

void statdraw_init_primary_cursor(void) {
    extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
    extern void prim_set_uv0(void *, s32, s32);
    extern void prim_set_sprt_wh(void *, s32, s32);
    extern void prim_set_semi_trans_ft4(void *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern StatPrimaryCursorInitWork g_stat_work;

    u8 *b = g_arena_asset_work_buf + 0x3C004;
    u8 *a = g_arena_asset_work_buf + 0x3BB64;
    StatPrimaryCursorInitWork *g;
    StatPrimaryCursorSprt *p;
    s32 i;

    if (a < b) {
        a = b;
    }
    p = (StatPrimaryCursorSprt *)(a + 0xA00);
    g = &g_stat_work;
    i = 3;
    do {
        i--;
        prim_set_semi_trans_ft4(p, 0);
        prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
        prim_set_uv0(p, k_statdraw_primary_cursor_uvs[i].u, k_statdraw_primary_cursor_uvs[i].v);
        prim_set_sprt_wh(p, k_statdraw_primary_cursor_uvs[i].w, k_statdraw_primary_cursor_uvs[i].h);
        p->tex_ptr = &g_stat_ui_cursor_tex;
        p->clut_ofs = 0x20;
        p++;
    } while (i != 0);
    g->cursor_mode = 0;
    g->blink_dir = 0;
    g->blink_val = 0x32;
    g->cursor_y_ofs = 0;
    g->cursor_x_ofs = 0;
    g->pulse_dir = 0;
    g->pulse_val = 0;
}

void statdraw_render_primary_cursor(s32 arg0) {
    extern void prim_reset_rdp_cache(void);
    extern s32 prim_draw_sprt(s32, StatSprtRaw *, s32, s32);
    extern void prim_set_rgb0_ft4(StatSprtRaw *, s32, s32, s32);
    extern void prim_set_xy0(StatSprtRaw *, u32, u32);
    extern u32 g_arena_asset_work_buf;
    extern StatPrimaryCursorOtHi g_game_state_hi;
    extern StatPrimaryCursorWork g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    StatSprtRaw *spr;
    StatPrimaryCursorWork *bf;
    s32 i;
    s32 x, y;
    u32 c, b;

    if (base < alt) {
        base = alt;
    }
    spr = (StatSprtRaw *)(base + 0xA00);
    i = 3;
    bf = &g_stat_work;
    arg0 *= 3;
    x = bf->grid_x + bf->pulse_val;
    y = bf->grid_y + bf->pulse_dir;
    if (bf->routine_2 != 0) {
        bf->blink_val = 0x3C;
    } else if (bf->blink_dir != 0) {
        if (bf->blink_val < 50) {
            bf->blink_dir = 0;
        }
        bf->blink_val -= 3;
    } else {
        if (bf->blink_val >= 121) {
            bf->blink_dir = 1;
        }
        bf->blink_val += 3;
    }
    c = bf->cursor_slot;
    b = c & 1;
    if (c == 10) {
        x += 40;
        y -= 38;
    } else {
        x += b * 40;
        y += (c >> 1) * 30;
    }
    do {
        StatPosU16 *p;
        i--;
        p = &k_statdraw_primary_cursor_pos[i + arg0];
        prim_set_xy0(spr, (u16)(p->x + x), (u16)(p->y + y));
        prim_set_rgb0_ft4(spr, bf->blink_val, bf->blink_val, bf->blink_val);
        prim_reset_rdp_cache();
        g_game_state_hi.ot_fg = prim_draw_sprt(g_game_state_hi.ot_fg, spr, 0, 0);
        spr++;
    } while (i != 0);
}

void statdraw_init_combine_cursor(void) {
    extern void prim_set_rgb0_ft4(StatCombineCursorSprt *, s32, s32, s32);
    extern void prim_set_uv0(StatCombineCursorSprt *, u32, u32);
    extern void prim_set_sprt_wh(StatCombineCursorSprt *, u32, u32);
    extern void prim_set_semi_trans_ft4(StatCombineCursorSprt *, s32);
    extern u32 g_arena_asset_work_buf;
    extern StatCombineCursorInitWork g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    StatCombineCursorSprt *item;
    StatCombineCursorInitWork *bf;
    s32 count;

    if (base < alt) {
        base = alt;
    }
    item = (StatCombineCursorSprt *)(base + 0xA3C);
    bf = &g_stat_work;
    count = 2;
    do {
        count--;
        prim_set_semi_trans_ft4(item, 0);
        prim_set_rgb0_ft4(item, 0x80, 0x80, 0x80);
        prim_set_uv0(item, k_statdraw_combine_cursor_uvs[count].a, k_statdraw_combine_cursor_uvs[count].b);
        prim_set_sprt_wh(item, k_statdraw_combine_cursor_uvs[count].c, k_statdraw_combine_cursor_uvs[count].d);
        item->tex_ptr = &g_stat_ui_cursor_tex;
        item->clut_ofs = 0x20;
        item++;
    } while (count != 0);
    bf->blink_dir = 0;
    bf->blink_val = 0x50;
    bf->cursor_y_ofs = 0;
    bf->cursor_x_ofs = 0;
    bf->pulse_dir = 0;
    bf->pulse_val = 0;
    bf->sub_mode = bf->cursor_mode;
}

void statdraw_render_combine_cursor(s32 arg0) {
    extern void prim_reset_rdp_cache(void);
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
    extern void prim_set_xy0(void *, s32, s32);
    extern u32 g_arena_asset_work_buf;
    extern StatCombineCursorOtHi g_game_state_hi;
    extern StatCombineCursorWork g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    StatCombineCursorWork *bf;
    StatCombineSprtRaw *p;
    s32 i;
    s32 y, x;
    u32 d;
    u32 lo;

    if (base < alt) {
        base = alt;
    }
    p = (StatCombineSprtRaw *)(base + 0xA3C);
    i = 2;
    bf = &g_stat_work;
    arg0 *= 3;
    x = bf->grid_x + bf->pulse_val;
    y = bf->grid_y + bf->pulse_dir;
    if (bf->blink_dir != 0) {
        if (bf->blink_val < 70) {
            bf->blink_dir = 0;
        }
        bf->blink_val -= 3;
    } else {
        if (bf->blink_val >= 125) {
            bf->blink_dir = 1;
        }
        bf->blink_val += 3;
    }
    d = bf->combine_slot;
    lo = d & 1;
    if (d == 10) {
        x += 40;
        y -= 38;
    } else {
        x += lo * 40;
        y += (d >> 1) * 30;
    }
    if (((u32)p << 1) & 1U) {
        bf->grid_x = 1;
        bf->grid_y = 2;
        bf->pulse_val = 3;
        bf->pulse_dir = 4;
    }
    do {
        StatCoordU16 *c;
        i--;
        c = &k_statdraw_combine_cursor_pos[i + arg0];
        prim_set_xy0(p, (c->x + x) & 0xFFFF, (c->y + y) & 0xFFFF);
        prim_set_rgb0_ft4(p, bf->blink_val, bf->blink_val, bf->blink_val);
        prim_reset_rdp_cache();
        g_game_state_hi.ot_bg = prim_draw_sprt(g_game_state_hi.ot_bg, p, 0, 0);
        p++;
    } while (i != 0);
}

void statdraw_init_portrait_sprites(void) {
    extern void prim_set_rgb0_ft4(StatPortraitInitSprt *, s32, s32, s32);
    extern void prim_set_uv0(StatPortraitInitSprt *, u32, u32);
    extern void prim_set_sprt_wh(StatPortraitInitSprt *, u32, u32);
    extern void prim_set_semi_trans_ft4(StatPortraitInitSprt *, s32);
    extern u32 g_arena_asset_work_buf;
    extern StatPortraitInitGameState g_game_state;

    StatPortraitInitSprt *spr = (StatPortraitInitSprt *)(g_arena_asset_work_buf + 0x3BA28);
    s32 i = 13;
    u8 v = g_game_state.player_id;

    if (v == 13) {
        g_statdraw_player_portrait_uvs[0].a = 42;
        g_statdraw_player_portrait_uvs[2].a = 0;
        g_statdraw_player_portrait_uvs[1].a = 0;
        g_statdraw_player_portrait_uvs[2].b = 180;
        g_statdraw_player_portrait_uvs[1].b = 180;
        g_statdraw_player_portrait_uvs[0].b = 180;
    } else {
        if (v >= 14) {
            g_statdraw_player_portrait_uvs[2].a = 44;
            g_statdraw_player_portrait_uvs[1].a = 44;
            g_statdraw_player_portrait_uvs[0].a = 44;
        } else if (v == 12) {
            g_statdraw_player_portrait_uvs[2].a = 88;
            g_statdraw_player_portrait_uvs[1].a = 88;
            g_statdraw_player_portrait_uvs[0].a = 88;
        } else {
            g_statdraw_player_portrait_uvs[2].a = 0;
            g_statdraw_player_portrait_uvs[1].a = 0;
            g_statdraw_player_portrait_uvs[0].a = 0;
        }
        g_statdraw_player_portrait_uvs[0].b = 200;
        g_statdraw_player_portrait_uvs[1].b = 214;
        g_statdraw_player_portrait_uvs[2].b = 235;
    }
    do {
        i--;
        prim_set_semi_trans_ft4(spr, 0);
        prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
        prim_set_uv0(spr, g_statdraw_player_portrait_uvs[i].a, g_statdraw_player_portrait_uvs[i].b);
        prim_set_sprt_wh(spr, g_statdraw_player_portrait_uvs[i].c, g_statdraw_player_portrait_uvs[i].d);
        spr->tex_ptr = &g_stat_ui_main_tex;
        spr->clut_ofs = 0;
        spr++;
    } while (i != 0);

    spr = (StatPortraitInitSprt *)(g_arena_asset_work_buf + 0x3BB2C);
    i = 10;
    do {
        i--;
        prim_set_semi_trans_ft4(spr, 0);
        prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
        prim_set_uv0(spr, k_statdraw_partner_portrait_uvs[i].a, k_statdraw_partner_portrait_uvs[i].b);
        prim_set_sprt_wh(spr, k_statdraw_partner_portrait_uvs[i].c, k_statdraw_partner_portrait_uvs[i].d);
        spr->tex_ptr = &g_stat_ui_main_tex;
        spr->clut_ofs = 0;
        spr++;
    } while (i != 0);
}

void statdraw_render_portraits(void) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern void prim_set_xy0(void *, u16, u16);
    extern u8 *g_arena_asset_work_buf;
    extern StatPortraitGameState g_game_state;
    extern StatPortraitOtHi g_game_state_hi;
    extern StatPortraitWork g_stat_work;

    s32 sp10;
    s32 sp14;
    s32 x0, y0;
    StatPortraitSprt *p0;
    StatPortraitSprt *p1;
    u32 c0;
    u32 c1;

    p0 = (StatPortraitSprt *)(g_arena_asset_work_buf + 0x3BA28);
    p1 = (StatPortraitSprt *)(g_arena_asset_work_buf + 0x3BB2C);
    c0 = 13;
    c1 = 10;
    x0 = g_stat_work.x0 - 0x33;
    sp10 = g_stat_work.x1 + x0;
    y0 = g_stat_work.y0 - 0xD;
    sp14 = g_stat_work.y1 + y0 + 6;

    do {
        c0--;
        prim_set_xy0(p0, k_statdraw_player_portrait_pos[c0].x + x0, k_statdraw_player_portrait_pos[c0].y + y0);
        g_game_state_hi.ot = prim_draw_sprt(g_game_state_hi.ot, p0, 0, 0);
        p0++;
    } while (c0 >= 4);

    if (g_stat_work.flag_10 == 0 && (g_game_state.flags & 0x10000000)) {
        do {
            c1--;
            prim_set_xy0(p1, k_statdraw_partner_portrait_pos[c1].x + sp10, k_statdraw_partner_portrait_pos[c1].y + sp14);
            g_game_state.ot = prim_draw_sprt(g_game_state.ot, p1, 0, 0);
            p1++;
        } while (c1 >= 3);
    }

    do {
        c0--;
        prim_set_xy0(p0, k_statdraw_player_portrait_pos[c0].x + x0, k_statdraw_player_portrait_pos[c0].y + y0);
        p0->tex_ptr = &g_stat_ui_main_tex;
        p0->clut_ofs = 0x400;
        g_game_state_hi.ot = prim_draw_sprt(g_game_state_hi.ot, p0, 0, 0);
        p0++;
    } while (c0 != 0);

    if (g_stat_work.flag_10 == 0 && (g_game_state.flags & 0x10000000)) {
        do {
            c1--;
            prim_set_xy0(p1, k_statdraw_partner_portrait_pos[c1].x + sp10, k_statdraw_partner_portrait_pos[c1].y + sp14);
            p1->tex_ptr = &g_stat_ui_main_tex;
            p1->clut_ofs = 0x400;
            g_game_state.ot = prim_draw_sprt(g_game_state.ot, p1, 0, 0);
            p1++;
        } while (c1 != 0);
    }
}

void statdraw_init_msg_box_frame(void) {
    extern void prim_set_rgb0_ft4(StatMsgBoxSprt *, s32, s32, s32);
    extern void prim_set_uv0(StatMsgBoxSprt *, u8, u8);
    extern void prim_set_sprt_wh(StatMsgBoxSprt *, u8, u8);
    extern void prim_set_semi_trans_ft4(StatMsgBoxSprt *, s32);
    extern u32 g_arena_asset_work_buf;
    extern StatMsgBoxInitWork g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    StatMsgBoxSprt *p;
    s32 i;
    StatMsgBoxInitWork *g;

    if (base < alt) {
        base = alt;
    }
    p = (StatMsgBoxSprt *)(base + 0x758);
    g = &g_stat_work;
    i = 17;
    do {
        i--;
        prim_set_semi_trans_ft4(p, 0);
        prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
        prim_set_uv0(p, k_statdraw_msg_box_frame_uvs[i].u, k_statdraw_msg_box_frame_uvs[i].v);
        prim_set_sprt_wh(p, k_statdraw_msg_box_frame_uvs[i].w, k_statdraw_msg_box_frame_uvs[i].h);
        p->tex_ptr = &g_stat_ui_main_tex;
        p->clut_ofs = 0;
        p++;
    } while (i != 0);
    g->msg_box_x = 7;
    g->msg_box_y = 0xAA;
}

void statdraw_render_msg_box_frame(void) {
    extern s32 prim_draw_sprt(s32, u32, s32, s32);
    extern void prim_set_xy0(u32, u32, u32);
    extern u32 g_arena_asset_work_buf;
    extern StatMsgBoxOtHi g_game_state_hi;
    extern StatMsgBoxWork g_stat_work;

    u32 b;
    u32 a;
    u32 base;
    s32 i;
    s16 ox, oy;

    a = g_arena_asset_work_buf + 0x3C004;
    b = g_arena_asset_work_buf + 0x3BB64;
    if (b < a) {
        b = a;
    }
    base = b + 0x758;
    i = 17;
    ox = g_stat_work.msg_box_x;
    oy = g_stat_work.msg_box_y;
    do {
        i--;
        prim_set_xy0(base, (k_statdraw_msg_box_frame_pos[i].x + ox) & 0xFFFF, (k_statdraw_msg_box_frame_pos[i].y + oy) & 0xFFFF);
        g_game_state_hi.ot_fg = prim_draw_sprt(g_game_state_hi.ot_fg, base, 0, 0);
        base += 0x14;
    } while (i != 0);
}

void statdraw_init_preview_frame(s32 arg0) {
    extern void prim_set_rgb0_ft4(StatPreviewSprt *, s32, s32, s32);
    extern void prim_set_uv0(StatPreviewSprt *, u32, u32);
    extern void prim_set_sprt_wh(StatPreviewSprt *, u32, u32);
    extern void prim_set_semi_trans_ft4(StatPreviewSprt *, s32);
    extern u32 g_arena_asset_work_buf;
    extern StatPreviewInitWork g_stat_work;

    StatPreviewSprt *item = (StatPreviewSprt *)(g_arena_asset_work_buf + 0x3BBF4);
    StatPreviewInitWork *bf = &g_stat_work;
    s32 count = 6;

    if (arg0 != 0) {
        count = 17;
    }
    do {
        count--;
        prim_set_semi_trans_ft4(item, 0);
        prim_set_rgb0_ft4(item, 0x80, 0x80, 0x80);
        prim_set_uv0(item, k_statdraw_preview_frame_uvs[count].a, k_statdraw_preview_frame_uvs[count].b);
        prim_set_sprt_wh(item, k_statdraw_preview_frame_uvs[count].c, k_statdraw_preview_frame_uvs[count].d);
        item->tex_ptr = &g_stat_ui_main_tex;
        item->clut_ofs = 0;
        item++;
    } while (count != 0);
    bf->preview_x = 7;
    bf->preview_y = 0x4E;
}

void statdraw_render_preview_frame(s32 arg0) {
    extern s32 prim_reset_rdp_cache(void);
    extern s32 prim_draw_sprt(s32, s32, s32, s32);
    extern void prim_set_xy0(s32, u32, u32);
    extern s32 g_arena_asset_work_buf;
    extern StatPreviewOtHi g_game_state_hi;
    extern StatPreviewWork g_stat_work;

    s32 temp_s5;
    s32 temp_s4;
    Pos16 *var_s0;
    s32 var_s1;
    s32 var_s2;
    StatPreviewOtHi *p;
    Pos16 *base;

    prim_reset_rdp_cache();
    var_s1 = g_arena_asset_work_buf + 0x3BBF4;
    temp_s5 = g_stat_work.preview_x;
    temp_s4 = g_stat_work.preview_y;
    var_s2 = 6;
    if (arg0 != 0) {
        var_s2 = 0x11;
        g_statdraw_preview_frame_pos[3].y = 0x91;
        g_statdraw_preview_frame_pos[2].y = 0x91;
    } else {
        g_statdraw_preview_frame_pos[3].y = 0x55;
        g_statdraw_preview_frame_pos[2].y = 0x55;
    }
    p = &g_game_state_hi;
    base = g_statdraw_preview_frame_pos;
    var_s0 = &base[var_s2];
    do {
        var_s0 -= 1;
        var_s2 -= 1;
        prim_set_xy0(var_s1, (var_s0->x + temp_s5) & 0xFFFF, (var_s0->y + temp_s4) & 0xFFFF);
        p->ot_mid = prim_draw_sprt(p->ot_mid, var_s1, 0, 0);
        var_s1 += 0x14;
    } while (var_s2 != 0);
}

void statdraw_init_top_bar_sprites(void) {
    extern void prim_set_rgb0_ft4(StatTopBarInitSprt *, s32, s32, s32);
    extern void prim_set_uv0(StatTopBarInitSprt *, u8, u8);
    extern void prim_set_sprt_wh(StatTopBarInitSprt *, u8, u8);
    extern void prim_set_semi_trans_ft4(StatTopBarInitSprt *, s32);
    extern u32 g_arena_asset_work_buf;
    extern StatTopBarInitWork g_stat_work;

    u32 base = g_arena_asset_work_buf;
    u32 a = base + 0x3C004;
    u32 b = base + 0x3BB64;
    StatTopBarInitSprt *spr;
    StatTopBarInitWork *g;
    s32 i;

    if (b < a) {
        b = a;
    }
    spr = (StatTopBarInitSprt *)(b + 0x8AC);
    g = &g_stat_work;
    i = 8;
    do {
        i--;
        prim_set_semi_trans_ft4(spr, 0);
        prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
        prim_set_uv0(spr, k_statdraw_top_bar_uvs[i].u, k_statdraw_top_bar_uvs[i].v);
        prim_set_sprt_wh(spr, k_statdraw_top_bar_uvs[i].w, k_statdraw_top_bar_uvs[i].h);
        spr->tex_ptr = &g_stat_ui_main_tex;
        spr->clut_ofs = 0;
        spr++;
    } while (i != 0);
    g->topbar_x = 0x3B;
    g->topbar_y = 0x10;
    g->cursor_mode = 2;
}

void statdraw_render_top_bar(void) {
    extern s32 prim_draw_sprt(s32, StatTopBarSprt *, s32, s32);
    extern void prim_set_rgb0_ft4(StatTopBarSprt *, s32, s32, s32);
    extern void prim_set_xy0(StatTopBarSprt *, u32, u32);
    extern u32 g_arena_asset_work_buf;
    extern StatPrimaryCursorOtHi g_game_state_hi;
    extern StatTopBarWork g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    StatTopBarSprt *spr;
    u32 i;
    s32 x, y;

    if (base < alt) {
        base = alt;
    }
    spr = (StatTopBarSprt *)(base + 0x8AC);
    i = 8;
    x = g_stat_work.topbar_x;
    y = g_stat_work.topbar_y;
    do {
        i--;
        prim_set_xy0(spr++, (u16)(k_statdraw_top_bar_pos[i].x + x), (u16)(k_statdraw_top_bar_pos[i].y + y));
    } while (i >= 5U);
    do {
        i--;
        if (g_stat_work.screen_mode == 0 && g_stat_work.cursor_mode == i) {
            if (g_stat_work.routine_1 >= 3) {
                prim_set_rgb0_ft4(spr, 0x80, 0x40, 0x40);
            } else {
                prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
            }
        } else {
            prim_set_rgb0_ft4(spr, 0x28, 0x28, 0x28);
        }
        prim_set_xy0(spr, (u16)(k_statdraw_top_bar_pos[i].x + x), (u16)(k_statdraw_top_bar_pos[i].y + y));
        spr->tex_ptr = &g_stat_ui_cursor_tex;
        spr->clut_ofs = 0xC0;
        spr++;
    } while (i != 0);
    do {
        u32 a, b;
        spr--;
        g_game_state_hi.ot_fg = prim_draw_sprt(g_game_state_hi.ot_fg, spr, 0, 0);
        a = g_arena_asset_work_buf + 0x3C004;
        b = g_arena_asset_work_buf + 0x3BB64;
        if (b < a) {
            b = a;
        }
        if ((u32)spr <= b + 0x8AC) {
            break;
        }
    } while (1);
}

void statdraw_init_action_submenu(s32 arg0, s32 arg1) {
    extern void prim_set_rgb0_ft4(StatSubmenuInitSprt *, s32, s32, s32);
    extern void prim_set_uv0(StatSubmenuInitSprt *, s32, s32);
    extern void prim_set_sprt_wh(StatSubmenuInitSprt *, s32, s32);
    extern void prim_set_semi_trans_ft4(StatSubmenuInitSprt *, s32);
    extern u32 g_arena_asset_work_buf;
    extern StatSubmenuInitWork g_stat_work;

    u32 base2 = g_arena_asset_work_buf + 0x3C004;
    u32 base1 = g_arena_asset_work_buf + 0x3BB64;
    StatSubmenuInitSprt *sp;
    u32 i;
    StatSubmenuInitWork *g;
    s16 clut;

    if (base1 < base2) {
        base1 = base2;
    }
    sp = (StatSubmenuInitSprt *)(base1 + 0x94C);
    clut = 0;
    i = 8;
    g = &g_stat_work;
    if (arg1 != 0) {
        i = 9;
    }

    if (arg0 & 1) {
        g_statdraw_action_submenu_uvs[3].a = 0;
    } else {
        g_statdraw_action_submenu_uvs[3].a = 0x30;
    }
    if (arg0 & 2) {
        g_statdraw_action_submenu_uvs[0].a = 0x68;
        g_statdraw_action_submenu_uvs[0].b = 0x13;
    } else {
        g_statdraw_action_submenu_uvs[0].a = 0xC0;
        g_statdraw_action_submenu_uvs[0].b = 0x38;
    }

    do {
        i--;
        prim_set_semi_trans_ft4(sp, 0);
        prim_set_rgb0_ft4(sp, 0x80, 0x80, 0x80);
        prim_set_uv0(sp, g_statdraw_action_submenu_uvs[i].a, g_statdraw_action_submenu_uvs[i].b);
        prim_set_sprt_wh(sp, g_statdraw_action_submenu_uvs[i].c, g_statdraw_action_submenu_uvs[i].d);
        sp->tex_ptr = &g_stat_ui_main_tex;
        sp->clut_ofs = clut;
        sp++;
    } while (i >= 5);

    clut = 0;
    do {
        i--;
        prim_set_semi_trans_ft4(sp, 0);
        if (i == g->submenu_idx) {
            prim_set_rgb0_ft4(sp, 0x40, 0x40, 0x80);
        } else {
            prim_set_rgb0_ft4(sp, 0x80, 0x80, 0x80);
        }
        prim_set_uv0(sp, g_statdraw_action_submenu_uvs[i].a, g_statdraw_action_submenu_uvs[i].b);
        prim_set_sprt_wh(sp, g_statdraw_action_submenu_uvs[i].c, g_statdraw_action_submenu_uvs[i].d);
        sp->tex_ptr = &g_stat_ui_cursor_tex;
        sp->clut_ofs = clut;
        sp++;
    } while (i != 0);

    g->submenu_x = 0xA2;
    g->submenu_y = 0x46;
    g->submenu_idx = 3;
}

void statdraw_render_action_submenu(s32 arg0) {
    extern void prim_reset_rdp_cache(void);
    extern s32 prim_draw_sprt(s32, StatSubmenuSprt *, s32, s32);
    extern void prim_set_rgb0_ft4(StatSubmenuSprt *, s32, s32, s32);
    extern void prim_set_xy0(StatSubmenuSprt *, u32, u32);
    extern u32 g_arena_asset_work_buf;
    extern StatSubmenuOtHi g_game_state_hi;
    extern StatSubmenuWork g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    StatSubmenuSprt *spr;
    s32 x, y;
    u32 sel;
    u32 i;

    if (base < alt) {
        base = alt;
    }
    x = g_stat_work.submenu_x;
    y = g_stat_work.submenu_y;
    sel = g_stat_work.submenu_idx;
    spr = (StatSubmenuSprt *)(base + 0x94C);
    prim_reset_rdp_cache();
    if (arg0 != 0) {
        g_statdraw_action_submenu_pos[0].y = 0x4D;
        i = 9;
    } else {
        g_statdraw_action_submenu_pos[0].y = 0x38;
        i = 8;
    }
    do {
        i--;
        prim_set_xy0(spr++, (u16)(g_statdraw_action_submenu_pos[i].x + x), (u16)(g_statdraw_action_submenu_pos[i].y + y));
    } while (i >= 5U);
    do {
        i--;
        if (i == sel) {
            prim_set_rgb0_ft4(spr, 0x40, 0x40, 0x80);
        } else {
            prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
        }
        prim_set_xy0(spr, (u16)(g_statdraw_action_submenu_pos[i].x + x), (u16)(g_statdraw_action_submenu_pos[i].y + y));
        spr->tex_ptr = &g_stat_ui_cursor_tex;
        spr->clut_ofs = 0;
        spr++;
    } while (i != 0);
    do {
        u32 a, b;
        spr--;
        g_game_state_hi.ot_mid = prim_draw_sprt(g_game_state_hi.ot_mid, spr, 0, 0);
        a = g_arena_asset_work_buf + 0x3C004;
        b = g_arena_asset_work_buf + 0x3BB64;
        if (b < a) {
            b = a;
        }
        if ((u32)spr <= b + 0x94C) {
            break;
        }
    } while (1);
}

void statdraw_init_inv_grid_frame(void) {
    extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
    extern void prim_set_uv0(void *, s32, s32);
    extern void prim_set_sprt_wh(void *, s32, s32);
    extern void prim_set_semi_trans_ft4(void *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern StatInvGridInitGameState g_game_state;
    extern StatInvGridInitWork g_stat_work;

    u8 *b = g_arena_asset_work_buf + 0x3C004;
    u8 *a = g_arena_asset_work_buf + 0x3BB64;
    StatInvGridInitWork *g;
    StatPrimaryCursorSprt *p;
    s32 i;

    if (a < b) {
        a = b;
    }
    p = (StatPrimaryCursorSprt *)(a + 0x6CC);
    i = 7;
    g = &g_stat_work;
    if (g_game_state.player_id >= 14) {
        g_statdraw_inv_grid_frame_uvs[0].v = 60;
    } else {
        g_statdraw_inv_grid_frame_uvs[0].v = 30;
    }
    do {
        i--;
        prim_set_semi_trans_ft4(p, 0);
        prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
        prim_set_uv0(p, g_statdraw_inv_grid_frame_uvs[i].u, g_statdraw_inv_grid_frame_uvs[i].v);
        prim_set_sprt_wh(p, g_statdraw_inv_grid_frame_uvs[i].w, g_statdraw_inv_grid_frame_uvs[i].h);
        p->tex_ptr = &g_stat_ui_main_tex;
        p->clut_ofs = 0;
        p++;
    } while (i != 0);
    g->grid_x = 0xDC;
    g->grid_y = 0x46;
}

void statdraw_render_inv_grid_frame(void) {
    extern void prim_reset_rdp_cache(void);
    extern void *prim_draw_sprt(void *, StatInvGridSprt *, s32, s32);
    extern void prim_set_uv0(StatInvGridSprt *, s32, s32);
    extern void prim_set_xy0(StatInvGridSprt *, u16, u16);
    extern void prim_set_sprt_wh(StatInvGridSprt *, s32, u16);
    extern u32 g_arena_asset_work_buf;
    extern StatInvGridGameState g_game_state;
    extern StatInvGridOtHi g_game_state_hi;
    extern StatInvGridSaveHi g_game_state_save_hi;
    extern StatInvGridWork g_stat_work;

    u32 p1 = g_arena_asset_work_buf + 0x3C004;
    u32 p0 = g_arena_asset_work_buf + 0x3BB64;
    StatInvGridSprt *spr;
    u32 i;
    s32 bx;
    s32 by;
    u32 mode;

    if (p0 < p1) {
        p0 = p1;
    }
    spr = (StatInvGridSprt *)(p0 + 1740);
    i = 7;
    bx = g_stat_work.grid_x;
    by = g_stat_work.grid_y;
    mode = g_game_state.max_inv_slots;
    g_statdraw_inv_grid_frame_pos[4].y = (mode - 6) * 15 + 93;
    do {
        i--;
        prim_set_sprt_wh(spr, 5, (mode >> 1) * 30);
        prim_set_xy0(spr, g_statdraw_inv_grid_frame_pos[i].x + bx, g_statdraw_inv_grid_frame_pos[i].y + by);
        prim_reset_rdp_cache();
        g_game_state_hi.ot_fg = prim_draw_sprt(g_game_state_hi.ot_fg, spr, 0, 0);
        spr++;
    } while (i >= 6);

    do {
        i--;
        prim_set_xy0(spr, g_statdraw_inv_grid_frame_pos[i].x + bx, g_statdraw_inv_grid_frame_pos[i].y + by);
        if (g_stat_work.screen_mode != 1 || i != 2) {
            g_game_state_hi.ot_fg = prim_draw_sprt(g_game_state_hi.ot_fg, spr, 0, 0);
        }
        spr++;
    } while (i >= 3);

    do {
        i--;
        prim_set_xy0(spr, g_statdraw_inv_grid_frame_pos[i].x + bx, g_statdraw_inv_grid_frame_pos[i].y + by);
        if (i != 0) {
            prim_set_sprt_wh(spr, 80, (mode >> 1) * 30);
        } else {
            if (g_game_state_save_hi.special_item_id == 78) {
                prim_set_uv0(spr, 80, 90);
            }
            if (g_game_state_save_hi.special_item_id == 82) {
                prim_set_uv0(spr, 80, 120);
            }
        }
        spr->tex_ptr = &g_stat_ui_main_tex;
        spr->clut_ofs = 512;
        g_game_state_hi.ot_fg = prim_draw_sprt(g_game_state_hi.ot_fg, spr, 0, 0);
        spr++;
    } while (i != 0);
}

void statdraw_init_equip_box_sprites(void) {
    extern void prim_set_rgb0_ft4(StatEquipBoxInitSprt *, s32, s32, s32);
    extern void prim_set_uv0(StatEquipBoxInitSprt *, u32, u32);
    extern void prim_set_sprt_wh(StatEquipBoxInitSprt *, u32, u32);
    extern void prim_set_semi_trans_ft4(StatEquipBoxInitSprt *, s32);
    extern u32 g_arena_asset_work_buf;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
    StatEquipBoxInitSprt *item;
    s32 count;

    if (base < alt) {
        base = alt;
    }
    item = (StatEquipBoxInitSprt *)(base + 0x640);
    count = 7;
    do {
        count--;
        prim_set_semi_trans_ft4(item, 0);
        prim_set_rgb0_ft4(item, 0x80, 0x80, 0x80);
        prim_set_uv0(item, k_statdraw_equip_box_uvs[count].a, k_statdraw_equip_box_uvs[count].b);
        prim_set_sprt_wh(item, k_statdraw_equip_box_uvs[count].c, k_statdraw_equip_box_uvs[count].d);
        item->tex_ptr = &g_stat_ui_main_tex;
        item->clut_ofs = 0;
        item++;
    } while (count != 0);
}

void statdraw_render_equip_box(void) {
    extern s32 prim_draw_sprt(s32, StatEquipBoxSprt *, s32, s32);
    extern void prim_set_uv0(StatEquipBoxSprt *, u32, u32);
    extern void prim_set_xy0(StatEquipBoxSprt *, u32, u32);
    extern void prim_set_sprt_wh(StatEquipBoxSprt *, s32, s32);
    extern u32 g_arena_asset_work_buf;
    extern StatEquipBoxGameState g_game_state;
    extern StatPrimaryCursorOtHi g_game_state_hi;
    extern StatEquipBoxWork g_stat_work;

    u32 alt = g_arena_asset_work_buf + 0x3C004;
    u32 base = g_arena_asset_work_buf + 0x3BB64;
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
    spr = (StatEquipBoxSprt *)(base + 0x640);
    cnt = 7;
    bf = &g_stat_work;
    item = bf->equip_slot_idx;
    x = bf->grid_x - 52;
    y = bf->grid_y - 41;
    slot_type = g_game_state.slots[item].size_flag;
    if (bf->screen_mode == 1) {
        cnt = 6;
        x = bf->grid_x;
        spr = (StatEquipBoxSprt *)(base + 0x654);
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
        g_game_state_hi.ot_fg = prim_draw_sprt(g_game_state_hi.ot_fg, p, 0, 0);
    } while (cnt2 >= 3U);
    prim_set_xy0(spr, (u16)(k_statdraw_equip_box_pos[1].x + x), (u16)(k_statdraw_equip_box_pos[1].y + y));
    spr->tex_ptr = &g_stat_ui_main_tex;
    spr->clut_ofs = 0x200;
    g_game_state.ot_top = prim_draw_sprt(g_game_state.ot_top, spr, 0, 0);
    spr++;
    if (slot_type != 0) {
        prim_set_xy0(spr, (u16)(k_statdraw_equip_box_pos[0].x + x), (u16)(k_statdraw_equip_box_pos[0].y + y));
        prim_set_sprt_wh(spr, 80, 30);
        if (slot_type == 2) {
            item--;
        }
    } else {
        prim_set_xy0(spr, (u16)(k_statdraw_equip_box_pos[0].x + x + 20), (u16)(k_statdraw_equip_box_pos[0].y + y));
        prim_set_sprt_wh(spr, 40, 30);
    }
    prim_set_uv0(spr, (item & 1) * 40, (u16)((item >> 1) * 30));
    spr->tex_ptr = &g_stat_ui_main_tex;
    spr->clut_ofs = 0x200;
    if (bf->equip_slot_idx != 0x80) {
        g_game_state.ot_top = prim_draw_sprt(g_game_state.ot_top, spr, 0, 0);
    }
}

void statdraw_init_bg_tile_grid(void) {
    extern void prim_set_rgb0_ft4();
    extern void prim_set_uv0();
    extern void prim_set_sprt_wh();
    extern s32 prim_set_semi_trans_ft4();
    extern s32 g_arena_asset_work_buf;

    s32 var_s0;
    s32 var_s2;
    void *var_s1;

    var_s0 = g_arena_asset_work_buf + 0x3BD48;
    var_s2 = 0x23;
    var_s1 = var_s0 + 0xA;
    do {
        var_s2 -= 1;
        prim_set_semi_trans_ft4(var_s0, 0);
        prim_set_rgb0_ft4(var_s0, 0x80, 0x80, 0x80);
        prim_set_uv0(var_s0, 0x50, 0x96);
        prim_set_sprt_wh(var_s0, 0x30, 0x30);
        (*(s32 **)((s8 *)(var_s1) + (2))) = &g_stat_ui_main_tex;
        (*(s16 *)(var_s1)) = 0x200;
        var_s1 += 0x14;
        var_s0 += 0x14;
    } while (var_s2 != 0);
}

void statdraw_render_bg_tile_grid(void) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern void prim_set_xy0(void *, u16, u16);
    extern u8 *g_arena_asset_work_buf;
    extern StatBgGridOtHi g_game_state_hi;

    u8 *p = g_arena_asset_work_buf + 0x3BD48;
    StatBgGridOtHi *s = &g_game_state_hi;
    s32 i = 5;
    s32 y = 0xF0;
    do {
        s32 j;
        s32 x;
        y -= 0x30;
        i--;
        j = 7;
        x = 0x150;
        do {
            x -= 0x30;
            j--;
            prim_set_xy0(p, x, y);
            s->ot_fg = prim_draw_sprt(s->ot_fg, p, 0, 0);
            p += 0x14;
        } while (j != 0);
    } while (i != 0);
}

void statdraw_init_ecg_monitor(void) {
    extern void prim_set_rgb0_ft4(StatEcgInitSprt *, s32, s32, s32);
    extern void prim_set_rgb0_sprt(StatEcgInitTile *, s32, s32, s32);
    extern void prim_set_uv0(StatEcgInitSprt *, u8, u8);
    extern void prim_set_sprt_wh(StatEcgInitSprt *, u8, u8);
    extern void prim_set_semi_trans_ft4(StatEcgInitSprt *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern StatEcgInitWork g_stat_work;

    StatEcgInitSprt *sp = (StatEcgInitSprt *)(g_arena_asset_work_buf + 0x3B800);
    StatEcgInitWork *p = &g_stat_work;
    StatEcgInitTile *tl = (StatEcgInitTile *)(g_arena_asset_work_buf + 0x3B828);
    s32 i;

    i = 2;
    do {
        i--;
        prim_set_semi_trans_ft4(sp, 0);
        prim_set_rgb0_ft4(sp, 0x80, 0x80, 0x80);
        prim_set_uv0(sp, k_statdraw_ecg_monitor_uvs[i].u, k_statdraw_ecg_monitor_uvs[i].v);
        prim_set_sprt_wh(sp, k_statdraw_ecg_monitor_uvs[i].w, k_statdraw_ecg_monitor_uvs[i].h);
        sp->tex_ptr = &g_stat_ui_main_tex;
        sp->clut_ofs = 0;
        sp++;
    } while (i != 0);
    i = 32;
    do {
        prim_set_semi_trans_line(tl, 1);
        prim_set_rgb0_sprt(tl, 0x80, 0x80, 0x80);
        tl->prim_code = 4;
        i--;
        tl++;
    } while (i != 0);
    p->ecg_scan_x = 10;
    p->ecg_scan_y = 70;
    p->ecg_x = 58;
    p->ecg_phase = 0;
    p->ecg_scan_done = 0;
    p->ecg_mode = 0;
    p->ecg_y = 29;
}

void statdraw_render_ecg_monitor(s32 arg0) {
    extern void *prim_draw_sprt(void *, void *, s32, s32);
    extern void *prim_draw_line_f2(void *, void *);
    extern void prim_set_uv0(void *, u16, u16);
    extern void prim_set_xy0(void *, u16, u16);
    extern u32 g_arena_asset_work_buf;
    extern StatEcgGameState g_game_state;
    extern StatEcgOtHi g_game_state_hi;
    extern StatEcgWork g_stat_work;

    u32 base;
    StatEcgSprt *spr;
    StatEcgLinePrim *line;
    StatEcgWork *m = &g_stat_work;
    u8 *tbl = k_statdraw_ecg_waveform_ptrs[arg0];
    s32 i = 0x20;
    base = g_arena_asset_work_buf;
    spr = (StatEcgSprt *)(base + 0x3B800);
    line = (StatEcgLinePrim *)(base + 0x3B828);

    m->ecg_phase = (m->ecg_phase + 1) & 0x7F;

    switch (m->ecg_mode) {
        case STAT_ECG_MODE_WAVEFORM: {
            StatEcgHealthColor *base = k_statdraw_ecg_health_colors;
            StatEcgHealthColor *col = base + arg0;
            do {
                u32 x;
                i--;
                x = (s16)m->ecg_phase - i;
                if (x < 0x50U) {
                    s16 sx, sy;
                    line->r = col->r - col->dr * i;
                    line->g = col->g - col->dg * i;
                    line->b = col->b - col->db * i;
                    sx = m->ecg_x + 0xC + x;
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
                    if ((u32)(x - 0xB) < 0x52U) {
                        s16 sx;
                        s32 g = 0xFF - i * 8;
                        line->r = 0x10;
                        line->g = g;
                        line->b = 0x10;
                        sx = m->ecg_x + x;
                        line->x1 = sx;
                        line->x0 = sx;
                        line->y0 = m->ecg_y + 4;
                        line->y1 = m->ecg_y + 0x23;
                        line++;
                    }
                } while (i != 0);
                if (m->ecg_scan_x >= 0x81) {
                    m->ecg_scan_done = 1;
                }
            } else {
                m->ecg_scan_x = 0xA;
                m->ecg_mode = 0;
                m->ecg_scan_done = 0;
                m->ecg_phase = 0;
            }
            break;
        case STAT_ECG_MODE_POISON_SCAN:
            if (m->ecg_scan_done != 0) {
                m->ecg_scan_y = 0x46;
                m->ecg_mode = 0;
                m->ecg_scan_done = 0;
                m->ecg_phase = 0;
            } else {
                m->ecg_scan_y -= 3;
                do {
                    s32 y;
                    i--;
                    y = m->ecg_scan_y - i;
                    if ((u32)(y - 3) < 0x21U) {
                        s16 sy;
                        line->g = 0x10;
                        line->r = 0x10;
                        line->b = i * 8;
                        line->x0 = m->ecg_x + 0xB;
                        line->x1 = m->ecg_x + 0x5C;
                        sy = m->ecg_y + y;
                        line->y1 = sy;
                        line->y0 = sy;
                        line++;
                    }
                } while (i != 0);
                if (m->ecg_scan_y < -0x14) {
                    m->ecg_scan_done = 1;
                }
            }
            break;
        case STAT_ECG_MODE_CAUTION_SCAN:
            if (m->ecg_scan_done != 0) {
                m->ecg_scan_x = 0xA;
                m->ecg_mode = 0;
                m->ecg_scan_done = 0;
                m->ecg_phase = 0;
            } else {
                m->ecg_scan_x += 3;
                do {
                    s32 x;
                    i--;
                    x = m->ecg_scan_x - i;
                    if ((u32)(x - 0xB) < 0x52U) {
                        s16 sx;
                        s32 c = 0xFF - i * 8;
                        line->r = c;
                        line->g = c;
                        line->b = 0x10;
                        sx = m->ecg_x + x;
                        line->x1 = sx;
                        line->x0 = sx;
                        line->y0 = m->ecg_y + 4;
                        line->y1 = m->ecg_y + 0x23;
                        line++;
                    }
                } while (i != 0);
                if (m->ecg_scan_x >= 0x81) {
                    m->ecg_scan_done = 1;
                }
            }
            break;
    }

    prim_set_uv0(spr, arg0 * 0x2E, 0x23);
    prim_set_xy0(spr, m->ecg_x + 0x2F, m->ecg_y + 0x19);
    spr->tex_ptr = &g_stat_ui_cursor_tex;
    spr->clut_ofs = 0x20;
    g_game_state.ot_top = prim_draw_sprt(g_game_state.ot_top, spr, 0, 0);
    spr++;
    prim_set_xy0(spr, m->ecg_x + 2, m->ecg_y);
    g_game_state.ot_top = prim_draw_sprt(g_game_state.ot_top, spr, 0, 0);
    do {
        spr--;
        g_game_state.ot_top = prim_draw_sprt(g_game_state.ot_top, spr, 0, 0);
    } while ((u32)(g_arena_asset_work_buf + 0x3B814) < (u32)spr);
    while ((u32)(g_arena_asset_work_buf + 0x3B828) < (u32)line) {
        line--;
        g_game_state_hi.ot_fg = prim_draw_line_f2(g_game_state_hi.ot_fg, line);
    }
}

void statdraw_init_examine_photo(s32 arg0) {
    extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
    extern void prim_set_uv0(void *, u16, u16);
    extern void prim_set_sprt_wh(void *, u16, u16);
    extern void prim_set_semi_trans_ft4(void *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern u16 g_statdraw_examine_photo_w;
    extern u16 g_statdraw_examine_photo_h;

    StatExaminePhotoSprt *p1;
    StatExaminePhotoSprt *p2;
    s32 i;
    s32 j;

    p1 = (StatExaminePhotoSprt *)(g_arena_asset_work_buf + 0x3FB00);
    p2 = (StatExaminePhotoSprt *)(g_arena_asset_work_buf + 0x3F800);
    i = 2;
    j = 2;
    do {
        j--;
        prim_set_semi_trans_ft4(p1, 0);
        prim_set_rgb0_ft4(p1, 0x80, 0x80, 0x80);
        prim_set_uv0(p1, 0, 0);
        prim_set_sprt_wh(p1, 0x70, 0x48);
        p1->clut_ofs = 0;
        p1->tex_ptr = &g_stat_examine_photo_tex;
        p1++;
    } while (j != 0);
    if (arg0 != 0) {
        do {
            prim_set_semi_trans_ft4(p2, 1);
            prim_set_sprt_uv_wh(p2, 0, 0, 0x70, 0x48);
            prim_set_rgb0_ft4(p2, 0x80, 0x80, 0x80);
            p2->clut_ofs = 0;
            p2->tex_ptr = &g_stat_examine_photo_tex;
            p2++;
        } while (--i != 0);
        i = 8;
        do {
            i--;
            j = 2;
            do {
                prim_set_semi_trans_ft4(p1, 0);
                prim_set_rgb0_ft4(p1, 0x80, 0x80, 0x80);
                prim_set_uv0(p1, k_statdraw_examine_photo_uvs[i].u, k_statdraw_examine_photo_uvs[i].v);
                prim_set_sprt_wh(p1, k_statdraw_examine_photo_uvs[i].w, k_statdraw_examine_photo_uvs[i].h);
                p1->tex_ptr = &g_stat_ui_main_tex;
                p1->clut_ofs = 0;
                p1++;
            } while (--j != 0);
        } while (i != 0);
        g_statdraw_examine_photo_x = 0x10;
        g_statdraw_examine_photo_y = 0xA;
        g_statdraw_examine_photo_w = 0x70;
        g_statdraw_examine_photo_h = 0x48;
        g_statdraw_pickup_fly_step = 0;
    }
}

void statdraw_render_examine_photo(s32 arg0) {
    extern s32 prim_draw_sprt(s32, StatExamineSprtRaw *, s32, s32);
    extern void prim_set_xy0(StatExamineSprtRaw *, u16, u16);
    extern void prim_set_sprt_wh(StatExamineSprtRaw *, u16, u16);
    extern u8 *g_arena_asset_work_buf;
    extern StatExaminePhotoGameState g_game_state;
    extern StatExaminePhotoWork g_stat_work;
    extern u16 g_statdraw_examine_photo_w;
    extern u16 g_statdraw_examine_photo_h;

    StatExamineSprtRaw *spr0 = (StatExamineSprtRaw *)(g_arena_asset_work_buf + 0x3FB00);
    StatExamineSprtRaw *spr1 = (StatExamineSprtRaw *)(g_arena_asset_work_buf + 0x3F800);
    s32 x1 = g_stat_work.preview_x + g_statdraw_examine_photo_x;
    s32 y1 = g_stat_work.preview_y + g_statdraw_examine_photo_y;
    u16 y0 = g_stat_work.preview_y;
    u16 x0;
    if (g_game_state.photo_visible != 0) spr0++;
    x0 = g_stat_work.preview_x;
    if (arg0 != 0) {
        prim_set_xy0(spr0, x0 + 0x10, y0 + 0xA);
    } else {
        prim_set_xy0(spr0, x0 + 0x32, y0 + 0xA);
    }
    g_game_state.ot_top = prim_draw_sprt(g_game_state.ot_top, spr0, 0, 0);
    if (arg0 != 0) {
        if (g_game_state.photo_visible != 0) spr1++;
        prim_set_xy0(spr1, x1, y1);
        prim_set_sprt_wh(spr1, g_statdraw_examine_photo_w, g_statdraw_examine_photo_h);
        if (g_stat_work_photo_state == 2) g_game_state.ot_top = prim_draw_sprt(g_game_state.ot_top, spr1, 0x70, 0x48);
    }
}

void statdraw_init_file_arrows(s32 arg0) {
    extern void prim_set_rgb0_ft4(StatFileArrowSprt *, s32, s32, s32);
    extern void prim_set_uv0(StatFileArrowSprt *, u16, s32);
    extern void prim_set_sprt_wh(StatFileArrowSprt *, s32, s32);
    extern void prim_load_rom_tex(s32, void *, s32, s32);
    extern u8 *g_arena_asset_work_buf;

    StatFileArrowSprt *p; s32 i, j;
    if (g_n64_sched_audio_paused != 0) n64_sched_set_audio_pause(0);
    p = (StatFileArrowSprt *)(g_arena_asset_work_buf + 0x3F800);
    i = 2;
    prim_load_rom_tex((arg0 + 7) & ~7, &g_statdraw_file_ui_tex, 0x15C2, 0);
    do {
        i--;
        j = 2;
        do {
            prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
            prim_set_uv0(p, (i + 6) * 8, 0);
            prim_set_sprt_wh(p, 8, 8);
            p->clut_ofs = 0; p->prim_code = 0; p->tex_ptr = &g_statdraw_file_ui_tex;
            p++; j--;
        } while (j != 0);
    } while (i != 0);
}

void statdraw_render_file_arrows(void) {
    extern void prim_reset_rdp_cache(void);
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern void prim_set_uv0(void *, u16, u16);
    extern void prim_set_xy0(void *, u16, u16);
    extern u8 *g_arena_asset_work_buf;
    extern StatFileArrowOtHi g_game_state_hi;
    extern StatFileArrowWork g_stat_work;

    StatFileArrowRaw *p;
    s32 i;

    prim_reset_rdp_cache();
    p = (StatFileArrowRaw *)(g_arena_asset_work_buf + 0x3F800);
    i = 2;
    do {
        u16 x;
        i--;
        if (g_stat_work.routine_2 == i + 4) {
            prim_set_uv0(p, i * 16 + 16, 8);
        } else {
            prim_set_uv0(p, i * 16 + 24, 8);
        }
        x = g_stat_work.preview_x + (i * 186 + 19);
        prim_set_xy0(p, x - 10, g_stat_work.preview_y + 54);
        g_game_state_hi.ot_fg = prim_draw_sprt(g_game_state_hi.ot_fg, p, 0, 0);
        p++;
    } while (i != 0);
}

void statdraw_init_file_page_bg(s32 arg0) {
    extern void prim_set_rgb0_ft4(StatFilePageBgSprt *, s32, s32, s32);
    extern void prim_set_uv0(StatFilePageBgSprt *, u16, u16);
    extern void prim_set_sprt_wh(StatFilePageBgSprt *, u16, u16);
    extern void prim_load_rom_tex(s32, void *, u16, s32);
    extern void prim_set_semi_trans_ft4(StatFilePageBgSprt *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern StatFilePageBgGameState g_game_state;
    extern StatFilePageBgWork g_stat_work;
    extern StatFilePageMeta g_stat_file_meta_tbl[];
    extern StatFilePageMeta k_stat_ex_file_meta_tbl[];

    StatFilePageBgSprt *sp;
    u32 idx;
    u16 h;
    s32 i, j;

    n64_sched_set_audio_pause(0);
    arg0 = (arg0 + 7) & ~7;
    sp = (StatFilePageBgSprt *)(g_arena_asset_work_buf + 0x3F900);
    i = 2;
    if (g_stat_file_is_ex_mode == 0) {
        idx = g_game_state.file_log[g_stat_work.file_row * 8 + g_stat_work.file_col];
        h = g_stat_file_meta_tbl[idx].bg_height;
    } else {
        s8 v = g_stat_work_file_sub_idx;
        s32 vv = v;
        s32 half = vv / 2;
        s32 twice = half << 1;
        vv = vv - twice;
        vv = vv & 0xFF;
        if (((u32)sp << 1) & 1U) {
            sp->clut_ofs = twice;
        }
        if (vv == 0) {
            idx = g_game_state.ex_file_nibbles[(u8)half] >> 4;
        } else {
            idx = g_game_state.ex_file_nibbles[(u8)half] & 0xF;
        }
        if (((u32)sp << 1) & 1U) {
            sp->clut_ofs = vv;
        }
        h = k_stat_ex_file_meta_tbl[idx].bg_height;
        if (idx >= 11 && idx < 14) {
            idx = 1;
        }
    }
    prim_load_rom_tex(arg0, &g_statdraw_file_ui_tex, k_statdraw_file_bg_tex_ids[idx], 1);
    idx = 0x100 - h;
    do {
        prim_set_semi_trans_ft4(sp, 1);
        prim_set_rgb0_ft4(sp, 0x80, 0x80, 0x80);
        prim_set_uv0(sp, 0, 0);
        prim_set_sprt_wh(sp, 0x100, idx);
        sp->clut_ofs = 0;
        sp->tex_ptr = &g_statdraw_file_ui_tex;
        sp++;
    } while (--i != 0);
    i = 2;
    do {
        prim_set_semi_trans_ft4(sp, 1);
        prim_set_rgb0_ft4(sp, 0x80, 0x80, 0x80);
        prim_set_uv0(sp, 0, 0x100 - h);
        prim_set_sprt_wh(sp, 0x80, h);
        sp->clut_ofs = 0;
        sp->tex_ptr = &g_statdraw_file_ui_tex;
        sp++;
    } while (--i != 0);
    i = 2;
    do {
        i--;
        j = 2;
        do {
            prim_set_semi_trans_ft4(sp, 1);
            prim_set_rgb0_ft4(sp, 0x80, 0x80, 0x80);
            prim_set_uv0(sp, i * 0xE + 0x1C, 0xC);
            prim_set_sprt_wh(sp, 0xC, 0xD);
            sp->tex_ptr = &g_stat_ui_cursor_tex;
            sp->clut_ofs = 0x40;
            sp++;
        do { j--; } while (0); } while (j != 0);
    } while (i != 0);
    g_stat_work.page_x = 0x19;
    g_stat_work.page_y = 0x1E;
}

void statdraw_file_pickup_fade_noop(void) {

}

void statdraw_render_file_carousel_3d(void) {
    extern StatFileCarouselGameState g_game_state;
    extern StatFileCarouselWork g_stat_work;

    s32 i = 4;
    u32 j;

    g_gfx_camera_state.viewport_x = 0x1C8;
    g_gfx_camera_state.viewport_y = (g_stat_work.preview_y + 0x46) * 4;
    gfx_cam_set_projection(0xCF);
    camutil_set_lookat_matrix(&g_statdraw_file_cam_eye, &k_statdraw_file_cam_target);
    g_statdraw_file_cam_eye.eye_y = 0x21C - g_stat_work.cam_scroll_y;

    do {
        i--;
        gfx_cam_emit_setup_dl((((u32)&g_stat_work.cam_scroll_y << 1) & 1U));
        filemdl_transform_and_submit(&g_stat_work.arr[i], 0, i);
        j = 16; if (i != 3) { j = 8; }
        do {
            StatFileItemModelSlot *item;
            j--;
            item = &g_stat_file_item_slots[i * 10 + j];
            if (i == g_stat_work.file_row && (s32)j == g_stat_work.file_col) {
                item->model_ptr = g_stat_file_tag_selected_mdl;
            } else {
                item->model_ptr = g_stat_file_tag_unselected_mdl;
            }
            if (i != 3) {
                if (g_game_state.file_log[i * 8 + j] != 0xFF) {
                    filemdl_transform_and_submit(item, 1, j);
                }
            } else {
                if (g_game_state.ex_file_count != 0xFF && j < g_game_state.ex_file_count) {
                    filemdl_transform_and_submit(item, 2, j);
                }
            }
        } while (j != 0);
        gfx_cam_flush_state();
    } while (i != 0);
}
