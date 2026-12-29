/* menus/save/saveui_render.c (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Save UI layout, font flags, encoded glyphs, and Pak/SRAM constants */
#define SAVEUI_STR_END              0xFE
#define SAVEUI_FONT_STYLE_PLAIN     2
#define SAVEUI_FONT_STYLE_STD       0x4002
#define SAVEUI_FONT_STYLE_HL        0x4012

#define SAVEUI_LINE_BUF_SIZE        0x48
#define SAVEUI_HEADER_Y             0x14
#define SAVEUI_UP_ARROW_Y           0x24
#define SAVEUI_SLOT_BASE_Y          0x38
#define SAVEUI_SLOT_ROW_H           0x14
#define SAVEUI_TITLE_Y              0x40
#define SAVEUI_CANCEL_LINE2_Y       0x54
#define SAVEUI_MENU_Y               0x60
#define SAVEUI_CANCEL_MENU_Y        0x74
#define SAVEUI_MENU_ITEM2_Y         0x78
#define SAVEUI_CANCEL_ITEM2_Y       0x8C
#define SAVEUI_DEVICE_HINT_Y        0x90
#define SAVEUI_DOWN_ARROW_Y         0x9C
#define SAVEUI_CONFIRM_TITLE_Y      0xB2
#define SAVEUI_PROBE_MSG_Y          0xC0
#define SAVEUI_CONFIRM_YES_Y        0xC4
#define SAVEUI_CONFIRM_NO_Y         0xD6
#define SAVEUI_MENU_STEP_Y          0x18
#define SAVEUI_CONFIRM_STEP_Y       0x12
#define SAVEUI_CURSOR_OFF_X         0x10
#define SAVEUI_CONFIRM_TEXT_X       0x8B
#define SAVEUI_CONFIRM_CURSOR_X     0x7B
#define SAVEUI_SLOT_CENTER_BASE_X   0x68
#define SAVEUI_SLOT_SEP_OFF_X       0x19
#define SAVEUI_SLOT_TEXT_OFF_X      0x25
#define SAVEUI_ARROW_X              0x99
#define SAVEUI_SLOT_WIDTH_REF_MSG   0x21

#define SAVEUI_GLYPH_UP_ARROW       0x9C
#define SAVEUI_GLYPH_DOWN_ARROW     0x0B
#define SAVEUI_GLYPH_CTRL_BIAS      0x12
#define SAVEUI_ARROW_BLINK_PERIOD   0x20U
#define SAVEUI_ARROW_BLINK_HALF     0x10U

#define SAVEUI_SFX_TYPEWRITER_KEY   0x02220000
#define SAVEUI_SFX_TYPEWRITER_SPACE 0x02240000

#define SAVEUI_STATUS_SCENARIO_B    0x40000000
#define SAVEUI_STATUS_ARRANGE_MODE  0x04000000
#define SAVEUI_SYSFLAG_ARRANGE_MODE 0x20
#define SAVEUI_SYSFLAG_RESET_TIME   0x200000
#define SAVEUI_STATE_LOAD_DIM_EMPTY 0x1E000

#define SAVEUI_PLAYER_HUNK          12
#define SAVEUI_PLAYER_TOFU          13
#define SAVEUI_MAX_SLOTS_U          15U
#define SAVEUI_SLOT_EMPTY           15

#define SAVEUI_WORK_DIR_OFF         0x2C
#define SAVEUI_WORK_DIR_COUNT_OFF   0x176
#define SAVEUI_WORK_TMP_HDR_OFF     0x3F4
#define SAVEUI_WORK_SLOTS_OFF       0x9F4
#define SAVEUI_DIR_ENTRY_STRIDE     0x16
#define SAVEUI_DIR_ENTRY_TEN_OFF    0x3E
#define SAVEUI_DIR_ENTRY_ONE_OFF    0x3F
#define SAVEUI_NOTE_DIGIT_ZERO      0x1A

#define SAVEUI_GAME_CODE            0xFEED
#define SAVEUI_COMPANY_CODE         0xDEADBEEF
#define SAVEUI_SLOT_HDR_SIZE        0x80
#define SAVEUI_SLOT_HDR_OFFSET      0x200

#define SAVEUI_LABEL_BASE_LEN       0x2E
#define SAVEUI_LABEL_ARRANGE_OFF    0x10
#define SAVEUI_LABEL_PAD_OFF        0x12
#define SAVEUI_LABEL_TEN_OFF        0x13
#define SAVEUI_LABEL_ONE_OFF        0x15
#define SAVEUI_LABEL_COUNT_TEN_OFF  0x29
#define SAVEUI_LABEL_COUNT_ONE_OFF  0x2B
#define SAVEUI_STAGE_NAME_STRIDE    0x1D
#define SAVEUI_STAGE_NAME_LEN       0x1B

#define SAVEUI_WRITE_PAD_SIZE       0x200
#define SAVEUI_NOTE_BUF_SIZE        0x20
#define SAVEUI_NOTE_PAD_LEN         0x1A
#define SAVEUI_PAK_PAGE_SIZE        0x2000
#define SAVEUI_NOTE_NAME_LEN        0x10
#define SAVEUI_NOTE_TEN_IDX         0x12
#define SAVEUI_NOTE_ONE_IDX         0x13
#define SAVEUI_SRAM_CSUM_LEN        0x820
#define SAVEUI_PAK_ERR_SRAM_VERIFY  11
#define SAVEUI_DECIMAL_BASE         10
#define SAVEUI_DECIMAL_BASE_U       10U
#define SAVEUI_GLYPH_DIGIT_ZERO     12
#define SAVEUI_CHAR_NAME_LEN        14
#define SAVEUI_STAGE_LABEL_COPY_LEN 24
#define SAVEUI_EMPTY_SLOT_STR_LEN   15
#define SAVEUI_TYPEWRITER_SPACE_DELAY 10
#define SAVEUI_MAX_SCROLL_TOP_U     10U
#define SAVEUI_BG_ALPHA_MAX         30
#define SAVEUI_IO_STEP_READ_HDR     10
#define SAVEUI_IO_STEP_READ_HDR_DONE 11
#define SAVEUI_IO_STEP_CHECK_READY  12
#define SAVEUI_IO_STEP_CHECK_READY_DONE 13
#define SAVEUI_IO_STEP_READ_DIR_DONE 14

typedef enum SaveUiMsgId {
    SAVEUI_MSG_SAVE_PROMPT     = 0,
    SAVEUI_MSG_LOAD_PROMPT     = 1,
    SAVEUI_MSG_DEVICE_SRAM     = 2,
    SAVEUI_MSG_DEVICE_PAK      = 3,
    SAVEUI_MSG_SAVE_TITLE      = 5,
    SAVEUI_MSG_LOAD_TITLE      = 6,
    SAVEUI_MSG_PROBING         = 7,
    SAVEUI_MSG_CONFIRM_PROMPT  = 8,
    SAVEUI_MSG_YES             = 9,
    SAVEUI_MSG_NO              = 10,
    SAVEUI_MSG_FORMAT_PROMPT   = 11,
    SAVEUI_MSG_FORMAT_YES      = 12,
    SAVEUI_MSG_FORMAT_NO       = 13,
    SAVEUI_MSG_MODE_SAVE       = 14,
    SAVEUI_MSG_MODE_LOAD       = 15,
    SAVEUI_MSG_EMPTY_SLOT      = 17,
    SAVEUI_MSG_CANCEL_LINE1    = 18,
    SAVEUI_MSG_CANCEL_LINE2    = 19,
    SAVEUI_MSG_STATUS_BASE     = 20,
    SAVEUI_MSG_LEON_A          = 30,
    SAVEUI_MSG_CLAIRE_A        = 31,
    SAVEUI_MSG_LEON_B          = 32,
    SAVEUI_MSG_CLAIRE_B        = 33,
    SAVEUI_MSG_HUNK            = 34,
    SAVEUI_MSG_TOFU            = 35,
    SAVEUI_MSG_SAVE_COUNT_FMT  = 36,
    SAVEUI_MSG_STAGE_BASE      = 37
} SaveUiMsgId;

typedef enum SaveUiScreenMode {
    SAVEUI_SCREEN_IDLE = 0,
    SAVEUI_SCREEN_MODE_SELECT = 1,
    SAVEUI_SCREEN_DEVICE_SELECT = 2,
    SAVEUI_SCREEN_STATUS_MSG = 3,
    SAVEUI_SCREEN_TRANSITION_A = 4,
    SAVEUI_SCREEN_TRANSITION_B = 5,
    SAVEUI_SCREEN_SLOT_LIST_INIT = 6,
    SAVEUI_SCREEN_SLOT_LIST_IDLE = 7,
    SAVEUI_SCREEN_SLOT_LIST_MOVE = 8,
    SAVEUI_SCREEN_SLOT_TYPEWRITER = 9,
    SAVEUI_SCREEN_SLOT_LIST_ACTION = 10,
    SAVEUI_SCREEN_WAIT_IO = 11,
    SAVEUI_SCREEN_FORMAT_CONFIRM = 12,
    SAVEUI_SCREEN_FORMAT_EXEC = 13,
    SAVEUI_SCREEN_SLOT_CONFIRM_HOLD = 14,
    SAVEUI_SCREEN_SLOT_CONFIRM_PROMPT = 15,
    SAVEUI_SCREEN_SLOT_SCROLL_DOWN = 16,
    SAVEUI_SCREEN_SLOT_SCROLL_UP = 17,
    SAVEUI_SCREEN_EXIT_PREP = 18,
    SAVEUI_SCREEN_EXIT_DONE = 19,
    SAVEUI_SCREEN_CANCEL_CONFIRM = 20
} SaveUiScreenMode;

typedef struct {
    u8 pad0[0xA];
    u8 player_id;
    u8 stage_id;
    u8 padC[8];
    u32 status_flags;
    u8 pad18[8];
    u16 save_count;
    u8 pad22[0x5E];
} SaveSlotHeader;
typedef struct {
    u8 device_mode;
    u8 cursor_hidden;
    u8 typewriter_delay;
    s8 typewriter_pos;
    u8 slot_dir_map[0x11];
    u8 scroll_top;
    u8 arrow_blink_cnt;
    u8 pad_17;
    union {
        s16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } bg_alpha;
    s16 scroll_offset_y;
    u8 pad1C[3];
    u8 selected_row;
    u32 ui_state_flags;
    s16 rect_x;
    s16 rect_y;
    s16 rect_w;
    s16 rect_h;
    u8 pad2C[0x9C8];
    SaveSlotHeader slots[15];
} SaveUiWork;
typedef struct {
    u8 pad0[4];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} SaveUiRect;
typedef struct {
    u8 pad0[0x18204];
    F5_PTR_CELL(void) ot_gfx_ptr;
} SaveUiGfxGameState;
typedef struct {
    u8 pad0[0x2148A];
    u8 save_player_id;
    u8 save_stage_id;
    u8 pad1[0x21494 - 0x2148C];
    s32 save_status_flags;
    u8 pad2[0x214A0 - 0x21498];
    u16 save_count;
} SaveUiLabelGameState;
typedef struct {
    u8 pad_0[0x18534];
    s32 playtime_retrace_base;
    u8 pad_18538;
    u8 audio_stereo_mode;
    u8 pad_1853A[0x19A3C - 0x1853A];
    s32 system_flags;
    u8 pad_19A40[0x19A5C - 0x19A40];
    s32 status_flags;
    u8 pad_19A60[0x19A88 - 0x19A60];
    u8 player_id;
    u8 pad_19A89[0x19AAA - 0x19A89];
    u16 player_pos_x;
    u16 pad_19AAC;
    u16 player_pos_y;
    u16 pad_19AB0;
    u16 player_pos_z;
    u8 pad_19AB4[0x19AE6 - 0x19AB4];
    u16 player_rot_y;
    u8 pad_19AE8[0x19C72 - 0x19AE8];
    u16 player_hp;
    u8 pad_19C74[0x19D34 - 0x19C74];
    u16 equip_item_id;
    u8 equip_weapon_id;
    u8 pad_19D37[0x21480 - 0x19D37];
    s32 save_playtime;
    u8 pad_21484[0x21489 - 0x21484];
    u8 save_stereo_mode;
    u8 save_player_id;
    u8 pad_2148B;
    u8 save_se_vol;
    u8 save_bgm_vol;
    u8 save_ctrl_scheme;
    u8 save_equip_weapon_id;
    u16 save_equip_item_id;
    u16 pad_21492;
    s32 save_status_flags;
    u8 save_inv_cursor;
    u8 save_inv_mode;
    u16 save_player_hp;
    u8 pad_2149C[0x214A2 - 0x2149C];
    u16 save_pos_x;
    u16 save_pos_y;
    u16 save_pos_z;
    u8 pad_214A8[0x2195C - 0x214A8];
    u16 save_rot_y;
} SaveUiPackGameState;
typedef struct {
    u8 pad[8];
    u8 inv_mode;
    u8 pad9;
    u8 inv_cursor;
} SaveUiPackStatWork;
typedef struct {
    u8 pad0[0x18539];
    u8 audio_stereo_mode;
    u8 pad1[0x1502];
    s32 system_flags;
    u8 pad2[0x1C];
    s32 status_flags;
    u8 pad3[0x212];
    u16 player_hp;
    u8 pad4[0xC0];
    u16 equip_item_id;
    u8 equip_weapon_id;
    u8 pad5[0x7752];
    u8 save_stereo_mode;
    u8 pad6[2];
    u8 save_se_vol;
    u8 save_bgm_vol;
    u8 save_ctrl_scheme;
    u8 save_equip_weapon_id;
    u16 save_equip_item_id;
    s32 save_status_flags;
    u8 save_inv_cursor;
    u8 save_inv_mode;
    u16 save_player_hp;
} SaveUiUnpackGameState;
typedef struct {
    u8 pad[8];
    u8 inv_mode;
    u8 inv_sub;
    u8 inv_cursor;
} SaveUiUnpackStatWork;
typedef struct {
    u8 b[6];
} Str6;
typedef struct {
    u32 w[8];
} Chunk32;
typedef struct {
    s32 cmd_type;
    F5_PTR_CELL(void) param_ptr;
} SaveUiPakMsg;
typedef struct {
    u32 device_id;
    F5_PTR_CELL(void) result_ptr;
    s32 offset;
    s32 write_flag;
    s32 reserved;
    union {
        Chunk32 c;
        struct {
            u32 data_size;
            s32 company_code;
            s16 game_code;
            u8 ext_name[4];
            u8 note_name[0x12];
        } s;
    } u;
    F5_PTR_CELL(void) data_buf;
    F5_PTR_CELL(void) reply_mq;
} SaveUiFileIoReq;
typedef struct {
    u8 pad00[8];
    s32 checksum;
    Chunk32 hdr;
    u8 body[0x7F8];
} SaveUiSramSlot;

extern s32 k_saveui_cursor_glyph_str;
extern u8 k_saveui_msg_text_pool[];
extern u16 k_saveui_msg_text_offsets[];
extern u8 g_saveui_prev_blink_state;
extern s32 g_saveui_io_progress_step;
extern u16 k_saveui_msg_probing_offset;
extern u8 k_saveui_label_claire_b[];
extern u8 k_saveui_label_leon_b[];
extern u8 k_saveui_label_claire_a[];
extern u8 k_saveui_label_leon_a[];
extern u8 k_saveui_label_hunk[];
extern u8 k_saveui_label_tofu[];
extern u8 k_saveui_label_pad_space[];
extern u8 k_saveui_label_arrange_tag[];
extern u8 k_saveui_stage_names[];
extern u8 g_pad_control_scheme;
extern u8 g_snd_se_master_vol;
extern u8 g_snd_bgm_master_vol;
extern s32 g_save_sram_mode_flag;
extern Str6 k_saveui_note_name_prefix;
extern volatile s32 g_saveui_pak_io_result;
extern SaveUiPakMsg g_saveui_sipak_req;
extern SaveUiFileIoReq g_saveui_fileio_param;
extern F5_PTR_CELL(void) g_saveui_fileio_reply_mq_ptr;
extern s32 g_saveui_reply_mesg_queue;
extern SaveUiSramSlot g_saveui_sram_slots[];
extern u8 g_game_state[];
extern SaveUiUnpackStatWork g_stat_work;
extern F5_PTR_CELL(u8) g_saveui_work_ptr;

typedef void *OSMesg;
extern void fade_set_channel_rect(s32, s32, s32, void *);
extern void *prim_draw_tile(void *, SaveUiRect *);
extern void sndmgr_queue_sfx_3d(u32, s32 *);
extern s16 saveui_get_text_width(s32);
extern s32 msg_printf_large(s32, s32, s32, s32, void *, ...);
extern void font_draw_encoded_str(s32, s32, u8 *, s32);
extern void camutil_byte_copy(void *, void *, s32);
extern s16 saveui_get_text_center_x(s32);
extern s32 saveui_read_save_file(void *, u8 *, u16, s32, s32, s32);
extern void saveui_filter_dir_entries(s32, void *, u16, u32);
extern s32 saveui_check_device_ready(s32);
extern s32 saveui_read_device_dir(s32);
extern void task_sleep(s16);
extern s32 n64_sched_wait_retrace(s32);
extern void se_bank_apply_master_volume(u16);
extern void bgm_ctrl_set_stereo_mode(u8);
extern s32 osRecvMesg(void *, OSMesg *, s32);
extern s32 osSendMesg(void *, OSMesg, s32);
extern void *memcpy(void *, const void *, unsigned long);
extern void re2_memset(void *, s32, s32);
extern u8 *re2_strncpy(void *, void *, u32);
extern u8 *re2_strcpy(void *, void *);
extern void sipak_send_request_msg(void *);
extern s32 sram_write_and_verify(s32 *);
extern s32 sram_calc_checksum(void *, s32);
void saveui_draw_cursor(s32 x, s32 y);

void saveui_render_screen(s32 screen_mode, s32 is_load_mode, s32 cursor_row, s32 msg_idx) {
    u8 buf[SAVEUI_LINE_BUF_SIZE];
    SaveUiRect box;
    SaveUiWork *p = F5_PTR_GET(g_saveui_work_ptr, SaveUiWork);
    s32 fade_flag = 0;

    switch (screen_mode) {
    case SAVEUI_SCREEN_DEVICE_SELECT:
        if (is_load_mode == 0) {
            font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_SAVE_TITLE), SAVEUI_TITLE_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_SAVE_TITLE]], SAVEUI_FONT_STYLE_STD);
            font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_DEVICE_PAK), SAVEUI_DEVICE_HINT_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_SAVE_PROMPT]], SAVEUI_FONT_STYLE_STD);
        } else {
            font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_LOAD_TITLE), SAVEUI_TITLE_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_LOAD_TITLE]], SAVEUI_FONT_STYLE_STD);
            font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_DEVICE_PAK), SAVEUI_DEVICE_HINT_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_LOAD_PROMPT]], SAVEUI_FONT_STYLE_STD);
        }
        font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_DEVICE_PAK), SAVEUI_MENU_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_DEVICE_SRAM]], SAVEUI_FONT_STYLE_STD);
        font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_DEVICE_PAK), SAVEUI_MENU_ITEM2_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_DEVICE_PAK]], SAVEUI_FONT_STYLE_STD);
        saveui_draw_cursor(saveui_get_text_center_x(SAVEUI_MSG_DEVICE_PAK) - SAVEUI_CURSOR_OFF_X, cursor_row * SAVEUI_MENU_STEP_Y + SAVEUI_MENU_Y);
        break;
    case SAVEUI_SCREEN_SLOT_CONFIRM_PROMPT:
        font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_CONFIRM_PROMPT), SAVEUI_CONFIRM_TITLE_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_CONFIRM_PROMPT]], SAVEUI_FONT_STYLE_HL);
        font_draw_encoded_str(SAVEUI_CONFIRM_TEXT_X, SAVEUI_CONFIRM_YES_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_YES]], SAVEUI_FONT_STYLE_STD);
        font_draw_encoded_str(SAVEUI_CONFIRM_TEXT_X, SAVEUI_CONFIRM_NO_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_NO]], SAVEUI_FONT_STYLE_STD);
        saveui_draw_cursor(SAVEUI_CONFIRM_CURSOR_X, cursor_row * SAVEUI_CONFIRM_STEP_Y + SAVEUI_CONFIRM_YES_Y);
        msg_printf_large(((SAVEUI_SLOT_CENTER_BASE_X - saveui_get_text_width(SAVEUI_SLOT_WIDTH_REF_MSG)) / 2) - 7, p->selected_row * SAVEUI_SLOT_ROW_H + SAVEUI_SLOT_BASE_Y, 3, 0, &k_saveui_cursor_glyph_str, 0);
    case SAVEUI_SCREEN_SLOT_LIST_INIT:
    case SAVEUI_SCREEN_SLOT_LIST_IDLE:
    case SAVEUI_SCREEN_SLOT_LIST_MOVE:
    case SAVEUI_SCREEN_SLOT_TYPEWRITER:
    case SAVEUI_SCREEN_SLOT_LIST_ACTION:
    case SAVEUI_SCREEN_SLOT_CONFIRM_HOLD:
    case SAVEUI_SCREEN_SLOT_SCROLL_DOWN:
    case SAVEUI_SCREEN_SLOT_SCROLL_UP:
        {
            u32 i;
            {
                u8 c = p->bg_alpha.b.lo + p->bg_alpha.b.lo * 2 + (p->bg_alpha.h >> 1);
                box.a = c;
                box.g = c;
                box.b = c;
                box.r = c;
            }
            box.x = p->rect_x;
            box.y = p->rect_y;
            box.w = p->rect_w;
            box.h = p->rect_h;
            F5_PTR_SET(((SaveUiGfxGameState *)g_game_state)->ot_gfx_ptr, void, prim_draw_tile(F5_PTR_GET(((SaveUiGfxGameState *)g_game_state)->ot_gfx_ptr, void), &box));
            for (i = 0; i < (p->scroll_offset_y != 0 ? 6U : 5U); i++) {
                u32 slot;
                s32 y;
                s32 color = 0;
                if (screen_mode == SAVEUI_SCREEN_SLOT_SCROLL_UP) {
                    slot = i + p->scroll_top - 1;
                } else {
                    slot = i + p->scroll_top;
                }
                if (slot < 9U) {
                    buf[0] = 0;
                } else {
                    buf[0] = (slot + 1) / SAVEUI_DECIMAL_BASE + SAVEUI_GLYPH_DIGIT_ZERO;
                }
                buf[1] = (slot + 1) % SAVEUI_DECIMAL_BASE + SAVEUI_GLYPH_DIGIT_ZERO;
                buf[2] = SAVEUI_STR_END;
                {
                    s32 x = ((SAVEUI_SLOT_CENTER_BASE_X - saveui_get_text_width(SAVEUI_SLOT_WIDTH_REF_MSG)) / 2) + 2;
                    y = i * SAVEUI_SLOT_ROW_H + SAVEUI_SLOT_BASE_Y;
                    font_draw_encoded_str(x, p->scroll_offset_y + y, buf, SAVEUI_FONT_STYLE_STD);
                }
                buf[0] = 1;
                buf[1] = SAVEUI_STR_END;
                font_draw_encoded_str(((SAVEUI_SLOT_CENTER_BASE_X - saveui_get_text_width(SAVEUI_SLOT_WIDTH_REF_MSG)) / 2) + SAVEUI_SLOT_SEP_OFF_X, p->scroll_offset_y + y, buf, SAVEUI_FONT_STYLE_PLAIN);
                if (p->slot_dir_map[slot] < SAVEUI_MAX_SLOTS_U) {
                    SaveSlotHeader *s = &p->slots[slot];
                    u8 *q;
                    u8 len;
                    u32 k;
                    if (s->status_flags & SAVEUI_STATUS_SCENARIO_B) {
                        if (s->player_id & 1) {
                            camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_CLAIRE_B]], SAVEUI_CHAR_NAME_LEN);
                            color = 2;
                        } else {
                            camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_LEON_B]], SAVEUI_CHAR_NAME_LEN);
                            color = 4;
                        }
                    } else {
                        if (s->player_id & 1) {
                            camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_CLAIRE_A]], SAVEUI_CHAR_NAME_LEN);
                            color = 2;
                        } else {
                            camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_LEON_A]], SAVEUI_CHAR_NAME_LEN);
                            color = 4;
                        }
                    }
                    if (s->status_flags & SAVEUI_STATUS_ARRANGE_MODE) {
                        color = 0;
                    }
                    if (s->player_id == SAVEUI_PLAYER_HUNK) {
                        camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_HUNK]], SAVEUI_CHAR_NAME_LEN);
                        color = 3;
                    }
                    if (s->player_id == SAVEUI_PLAYER_TOFU) {
                        camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_TOFU]], SAVEUI_CHAR_NAME_LEN);
                        color = 0;
                    }
                    for (q = buf, len = 0; *q != SAVEUI_STR_END; q++, len++) {
                    }
                    k = len;
                    camutil_byte_copy(&buf[k], &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_SAVE_COUNT_FMT]], 4);
                    buf[k + 1] += s->save_count / SAVEUI_DECIMAL_BASE;
                    buf[k + 2] += s->save_count % SAVEUI_DECIMAL_BASE;
                    camutil_byte_copy(&buf[k + 4], &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[s->stage_id + SAVEUI_MSG_STAGE_BASE]], SAVEUI_STAGE_LABEL_COPY_LEN);
                    if (screen_mode == SAVEUI_SCREEN_SLOT_TYPEWRITER && i == (u32)cursor_row) {
                        u8 done = 0;
                        if (p->typewriter_delay == 1) {
                            done = (buf[p->typewriter_pos + 1] == SAVEUI_STR_END);
                        }
                        if (p->typewriter_pos >= 0) {
                            if ((u8)(buf[p->typewriter_pos] + SAVEUI_GLYPH_CTRL_BIAS) < 3U) {
                                p->typewriter_pos++;
                            }
                            if (g_saveui_prev_blink_state != p->typewriter_pos) {
                                if (buf[p->typewriter_pos] != 0) {
                                    sndmgr_queue_sfx_3d(SAVEUI_SFX_TYPEWRITER_KEY, NULL);
                                } else {
                                    sndmgr_queue_sfx_3d(SAVEUI_SFX_TYPEWRITER_SPACE, NULL);
                                    p->typewriter_delay = SAVEUI_TYPEWRITER_SPACE_DELAY;
                                }
                            }
                            buf[p->typewriter_pos + 1] = SAVEUI_STR_END;
                        } else {
                            buf[0] = SAVEUI_STR_END;
                        }
                        if (p->typewriter_pos >= (s32)len) {
                            s16 w1 = saveui_get_text_width(SAVEUI_SLOT_WIDTH_REF_MSG);
                            s16 w2 = saveui_get_text_width(SAVEUI_SLOT_WIDTH_REF_MSG);
                            s32 x = (SAVEUI_SLOT_CENTER_BASE_X - w1) / 2;
                            s32 x2 = w2 + SAVEUI_SLOT_TEXT_OFF_X;
                            s32 y0;
                            s32 y2;
                            y0 = p->scroll_offset_y;
                            y2 = i * SAVEUI_SLOT_ROW_H + SAVEUI_SLOT_BASE_Y;
                            font_draw_encoded_str(x + x2, y0 + y2, &buf[len], SAVEUI_FONT_STYLE_STD);
                        }
                        if (done != 0) {
                            p->typewriter_pos = -2;
                        }
                    } else {
                        s16 w1 = saveui_get_text_width(SAVEUI_SLOT_WIDTH_REF_MSG);
                        s16 w2 = saveui_get_text_width(SAVEUI_SLOT_WIDTH_REF_MSG);
                        s32 x = (SAVEUI_SLOT_CENTER_BASE_X - w1) / 2;
                        s32 x2 = w2 + SAVEUI_SLOT_TEXT_OFF_X;
                        s32 y0;
                        s32 y2;
                        y0 = p->scroll_offset_y;
                        y2 = i * SAVEUI_SLOT_ROW_H + SAVEUI_SLOT_BASE_Y;
                        font_draw_encoded_str(x + x2, y0 + y2, &buf[len], SAVEUI_FONT_STYLE_STD);
                    }
                    buf[len] = SAVEUI_STR_END;
                } else {
                    if (p->ui_state_flags == SAVEUI_STATE_LOAD_DIM_EMPTY) {
                        color = 3;
                    }
                    camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_EMPTY_SLOT]], SAVEUI_EMPTY_SLOT_STR_LEN);
                }
                {
                    s32 x2 = ((SAVEUI_SLOT_CENTER_BASE_X - saveui_get_text_width(SAVEUI_SLOT_WIDTH_REF_MSG)) / 2) + SAVEUI_SLOT_TEXT_OFF_X;
                    s32 y2 = i * SAVEUI_SLOT_ROW_H + SAVEUI_SLOT_BASE_Y;
                    font_draw_encoded_str(x2, p->scroll_offset_y + y2, buf, (color << 4) | SAVEUI_FONT_STYLE_STD);
                }
            }
            if (p->device_mode == 0) {
                font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_DEVICE_SRAM), SAVEUI_HEADER_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_DEVICE_SRAM]], SAVEUI_FONT_STYLE_STD);
            } else {
                font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_DEVICE_PAK), SAVEUI_HEADER_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_DEVICE_PAK]], SAVEUI_FONT_STYLE_STD);
            }
            if (screen_mode != SAVEUI_SCREEN_SLOT_CONFIRM_HOLD && screen_mode != SAVEUI_SCREEN_SLOT_CONFIRM_PROMPT && screen_mode != SAVEUI_SCREEN_SLOT_TYPEWRITER) {
                saveui_draw_cursor(((SAVEUI_SLOT_CENTER_BASE_X - saveui_get_text_width(SAVEUI_SLOT_WIDTH_REF_MSG)) / 2) - 7, cursor_row * SAVEUI_SLOT_ROW_H + SAVEUI_SLOT_BASE_Y);
            }
            if (screen_mode == SAVEUI_SCREEN_SLOT_CONFIRM_HOLD && (msg_idx == 2 || msg_idx == 3 || msg_idx == 7 || msg_idx == 8)) {
                msg_printf_large(((SAVEUI_SLOT_CENTER_BASE_X - saveui_get_text_width(SAVEUI_SLOT_WIDTH_REF_MSG)) / 2) - 7, p->selected_row * SAVEUI_SLOT_ROW_H + SAVEUI_SLOT_BASE_Y, 3, 0, &k_saveui_cursor_glyph_str, 0);
            }
            fade_flag = 1;
            if (screen_mode != SAVEUI_SCREEN_SLOT_TYPEWRITER) {
                buf[0] = SAVEUI_STR_END;
                buf[1] = SAVEUI_STR_END;
                p->arrow_blink_cnt++;
                if (p->arrow_blink_cnt >= SAVEUI_ARROW_BLINK_PERIOD) {
                    p->arrow_blink_cnt = 0;
                }
                if (p->arrow_blink_cnt < SAVEUI_ARROW_BLINK_HALF || p->scroll_offset_y != 0) {
                    if (p->scroll_top != 0) {
                        buf[0] = SAVEUI_GLYPH_UP_ARROW;
                        font_draw_encoded_str(SAVEUI_ARROW_X, SAVEUI_UP_ARROW_Y, buf, SAVEUI_FONT_STYLE_PLAIN);
                    }
                    if (p->scroll_top < SAVEUI_MAX_SCROLL_TOP_U) {
                        buf[0] = SAVEUI_GLYPH_DOWN_ARROW;
                        font_draw_encoded_str(SAVEUI_ARROW_X, SAVEUI_DOWN_ARROW_Y, buf, SAVEUI_FONT_STYLE_PLAIN);
                    }
                }
            }
        }
        break;
    case SAVEUI_SCREEN_FORMAT_CONFIRM:
        if (p->device_mode == 0) {
            font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_DEVICE_SRAM), SAVEUI_HEADER_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_DEVICE_SRAM]], SAVEUI_FONT_STYLE_STD);
        } else {
            font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_DEVICE_PAK), SAVEUI_HEADER_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_DEVICE_PAK]], SAVEUI_FONT_STYLE_STD);
        }
        font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_FORMAT_PROMPT), SAVEUI_TITLE_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_FORMAT_PROMPT]], SAVEUI_FONT_STYLE_HL);
        font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_FORMAT_NO), SAVEUI_MENU_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_FORMAT_YES]], SAVEUI_FONT_STYLE_STD);
        font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_FORMAT_NO), SAVEUI_MENU_ITEM2_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_FORMAT_NO]], SAVEUI_FONT_STYLE_STD);
        saveui_draw_cursor(saveui_get_text_center_x(SAVEUI_MSG_FORMAT_NO) - SAVEUI_CURSOR_OFF_X, cursor_row * SAVEUI_MENU_STEP_Y + SAVEUI_MENU_Y);
        break;
    case SAVEUI_SCREEN_MODE_SELECT:
        font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_MODE_LOAD), SAVEUI_MENU_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_MODE_SAVE]], SAVEUI_FONT_STYLE_STD);
        font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_MODE_LOAD), SAVEUI_MENU_ITEM2_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_MODE_LOAD]], SAVEUI_FONT_STYLE_STD);
        saveui_draw_cursor(saveui_get_text_center_x(SAVEUI_MSG_MODE_LOAD) - SAVEUI_CURSOR_OFF_X, cursor_row * SAVEUI_MENU_STEP_Y + SAVEUI_MENU_Y);
        break;
    case SAVEUI_SCREEN_STATUS_MSG:
        if (msg_idx != 4) {
            if (F5_PTR_GET(g_saveui_work_ptr, SaveUiWork)->device_mode == 0) {
                font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_DEVICE_SRAM), SAVEUI_HEADER_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_DEVICE_SRAM]], SAVEUI_FONT_STYLE_STD);
            } else {
                font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_DEVICE_PAK), SAVEUI_HEADER_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_DEVICE_PAK]], SAVEUI_FONT_STYLE_STD);
            }
        }
        font_draw_encoded_str(saveui_get_text_center_x(msg_idx + SAVEUI_MSG_STATUS_BASE), SAVEUI_MENU_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[msg_idx + SAVEUI_MSG_STATUS_BASE]], SAVEUI_FONT_STYLE_HL);
        break;
    case SAVEUI_SCREEN_CANCEL_CONFIRM:
        font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_CANCEL_LINE1), SAVEUI_TITLE_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_CANCEL_LINE1]], SAVEUI_FONT_STYLE_HL);
        font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_CANCEL_LINE1), SAVEUI_CANCEL_LINE2_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_CANCEL_LINE2]], SAVEUI_FONT_STYLE_HL);
        font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_NO), SAVEUI_CANCEL_MENU_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_YES]], SAVEUI_FONT_STYLE_STD);
        font_draw_encoded_str(saveui_get_text_center_x(SAVEUI_MSG_NO), SAVEUI_CANCEL_ITEM2_Y, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[SAVEUI_MSG_NO]], SAVEUI_FONT_STYLE_STD);
        saveui_draw_cursor(saveui_get_text_center_x(SAVEUI_MSG_NO) - SAVEUI_CURSOR_OFF_X, cursor_row * SAVEUI_MENU_STEP_Y + SAVEUI_CANCEL_MENU_Y);
        break;
    case SAVEUI_SCREEN_IDLE:
    case SAVEUI_SCREEN_TRANSITION_A:
    case SAVEUI_SCREEN_TRANSITION_B:
    case SAVEUI_SCREEN_WAIT_IO:
    case SAVEUI_SCREEN_FORMAT_EXEC:
    case SAVEUI_SCREEN_EXIT_PREP:
    case SAVEUI_SCREEN_EXIT_DONE:
        break;
    }

    if (fade_flag != 0) {
        p->bg_alpha.h += 3;
        if (p->bg_alpha.h > SAVEUI_BG_ALPHA_MAX) {
            p->bg_alpha.h = SAVEUI_BG_ALPHA_MAX;
        }
    } else {
        p->bg_alpha.h = 0;
    }
    g_saveui_prev_blink_state = p->typewriter_pos;
    fade_set_channel_rect(3, p->bg_alpha.h << 7, 0, &p->rect_x);
}

void saveui_draw_cursor(s32 x, s32 y) {
    if (F5_PTR_GET(g_saveui_work_ptr, u8)[1] == 0) {
        msg_printf_large(x, y, 0, 0, &k_saveui_cursor_glyph_str, 0);
    }
}

void saveui_map_slot_indices(u8 *slot_map) {
    u32 i;
    u8 *base;
    u8 *ent;

    for (i = 0; i < SAVEUI_MAX_SLOTS_U; i++) {
        slot_map[i] = SAVEUI_SLOT_EMPTY;
    }
    for (i = 0; i < SAVEUI_MAX_SLOTS_U; i++) {
        s32 y;
        base = F5_PTR_GET(g_saveui_work_ptr, u8);
        if (i >= base[SAVEUI_WORK_DIR_COUNT_OFF]) {
            break;
        }
        ent = base + i * SAVEUI_DIR_ENTRY_STRIDE;
        y = ent[SAVEUI_DIR_ENTRY_TEN_OFF];
        y -= SAVEUI_NOTE_DIGIT_ZERO;
        slot_map[(y * SAVEUI_DECIMAL_BASE + ent[SAVEUI_DIR_ENTRY_ONE_OFF]) - SAVEUI_NOTE_DIGIT_ZERO] = i;
    }
}

s32 saveui_load_slot_headers(u8 *slot_map) {
    u8 *s1;
    u32 i;
    s32 off;
    s32 res;

    s1 = F5_PTR_GET(g_saveui_work_ptr, u8);
    g_saveui_io_progress_step = 6;
    saveui_filter_dir_entries(*s1, s1 + SAVEUI_WORK_DIR_OFF, SAVEUI_GAME_CODE, SAVEUI_COMPANY_CODE);
    g_saveui_io_progress_step = 7;
    saveui_map_slot_indices(slot_map);
    g_saveui_io_progress_step = 8;
    if (s1[SAVEUI_WORK_DIR_COUNT_OFF] != 0) {
        g_saveui_io_progress_step = 9;
        i = 0;
        while (i < SAVEUI_MAX_SLOTS_U) {
            if (slot_map[i] != SAVEUI_SLOT_EMPTY) {
                g_saveui_io_progress_step = SAVEUI_IO_STEP_READ_HDR;
                res = saveui_read_save_file(s1 + SAVEUI_WORK_TMP_HDR_OFF, s1 + (slot_map[i] * SAVEUI_DIR_ENTRY_STRIDE + SAVEUI_WORK_DIR_OFF), SAVEUI_GAME_CODE, SAVEUI_COMPANY_CODE, SAVEUI_SLOT_HDR_SIZE, SAVEUI_SLOT_HDR_OFFSET);
                g_saveui_io_progress_step = SAVEUI_IO_STEP_READ_HDR_DONE;
                if (res != 0) {
                    goto fail;
                }
                camutil_byte_copy(s1 + (i * SAVEUI_SLOT_HDR_SIZE + SAVEUI_WORK_SLOTS_OFF), s1 + SAVEUI_WORK_TMP_HDR_OFF, SAVEUI_SLOT_HDR_SIZE);
            }
            i++;
        }
        return 0;
    }
fail:
    g_saveui_io_progress_step = SAVEUI_IO_STEP_CHECK_READY;
    res = saveui_check_device_ready(*s1);
    g_saveui_io_progress_step = SAVEUI_IO_STEP_CHECK_READY_DONE;
    if (res != 0) {
        if (res == 3) {
            return 3;
        }
        res = saveui_read_device_dir(*s1);
        g_saveui_io_progress_step = SAVEUI_IO_STEP_READ_DIR_DONE;
        return res;
    }
    return 0;
}

s32 saveui_check_card_removed(s32 port) {
    return 0;
}

s32 saveui_probe_devices(void) {
    s32 a;

    font_draw_encoded_str((s16)saveui_get_text_center_x(SAVEUI_MSG_PROBING), SAVEUI_PROBE_MSG_Y, &k_saveui_msg_text_pool[k_saveui_msg_probing_offset], SAVEUI_FONT_STYLE_STD);
    task_sleep(2);
    do {
        a = saveui_check_device_ready(0) & 1;
    } while (0);
    return a | ((saveui_check_device_ready(1) & 1) << 1);
}

void saveui_format_slot_label(u8 *dst_label, void *unused_buf, u8 slot_idx) {
    SaveUiLabelGameState *g = (SaveUiLabelGameState *)g_game_state;
    u8 s2;
    u8 a0;

    s2 = slot_idx + 1;
    a0 = g->save_player_id;
    if (a0 != SAVEUI_PLAYER_HUNK && a0 != SAVEUI_PLAYER_TOFU) {
        if (g->save_status_flags & SAVEUI_STATUS_SCENARIO_B) {
            if (a0 & 1) {
                camutil_byte_copy(dst_label, k_saveui_label_claire_b, SAVEUI_LABEL_BASE_LEN);
            } else {
                camutil_byte_copy(dst_label, k_saveui_label_leon_b, SAVEUI_LABEL_BASE_LEN);
            }
        } else {
            if (a0 & 1) {
                camutil_byte_copy(dst_label, k_saveui_label_claire_a, SAVEUI_LABEL_BASE_LEN);
            } else {
                camutil_byte_copy(dst_label, k_saveui_label_leon_a, SAVEUI_LABEL_BASE_LEN);
            }
        }
    } else {
        if (a0 == SAVEUI_PLAYER_HUNK) {
            camutil_byte_copy(dst_label, k_saveui_label_hunk, SAVEUI_LABEL_BASE_LEN);
        } else {
            camutil_byte_copy(dst_label, k_saveui_label_tofu, SAVEUI_LABEL_BASE_LEN);
        }
    }
    if (s2 >= SAVEUI_DECIMAL_BASE_U) {
        dst_label[SAVEUI_LABEL_TEN_OFF] += (u32)s2 / SAVEUI_DECIMAL_BASE_U;
    } else {
        camutil_byte_copy(dst_label + SAVEUI_LABEL_PAD_OFF, k_saveui_label_pad_space, 2);
    }
    if (g->save_status_flags & SAVEUI_STATUS_ARRANGE_MODE) {
        camutil_byte_copy(dst_label + SAVEUI_LABEL_ARRANGE_OFF, k_saveui_label_arrange_tag, 2);
    }
    dst_label[SAVEUI_LABEL_ONE_OFF] += (u32)s2 % SAVEUI_DECIMAL_BASE_U;
    dst_label[SAVEUI_LABEL_COUNT_TEN_OFF] += (u32)g->save_count / SAVEUI_DECIMAL_BASE_U;
    dst_label[SAVEUI_LABEL_COUNT_ONE_OFF] += (u32)g->save_count % SAVEUI_DECIMAL_BASE_U;
    camutil_byte_copy(dst_label + SAVEUI_LABEL_BASE_LEN, &k_saveui_stage_names[g->save_stage_id * SAVEUI_STAGE_NAME_STRIDE], SAVEUI_STAGE_NAME_LEN);
}

void saveui_pack_game_state(void) {
    SaveUiPackGameState *g = (SaveUiPackGameState *)g_game_state;

    g->save_player_id = g->player_id;
    g->save_pos_x = g->player_pos_x;
    g->save_pos_y = g->player_pos_y;
    g->save_pos_z = g->player_pos_z;
    g->save_rot_y = g->player_rot_y;
    if (g->system_flags & SAVEUI_SYSFLAG_RESET_TIME) {
        g->save_playtime = 0;
    } else {
        g->save_playtime += n64_sched_wait_retrace(-1) - g->playtime_retrace_base;
        g->playtime_retrace_base = n64_sched_wait_retrace(-1);
    }
    g->save_inv_cursor = g_stat_work.inv_cursor;
    g->save_inv_mode = g_stat_work.inv_mode;
    if (((SaveUiPackGameState *)g_game_state)->system_flags & SAVEUI_SYSFLAG_ARRANGE_MODE) {
        ((SaveUiPackGameState *)g_game_state)->status_flags |= SAVEUI_STATUS_ARRANGE_MODE;
    }
    g->save_status_flags = g->status_flags;
    g->save_player_hp = g->player_hp;
    g->save_equip_weapon_id = g->equip_weapon_id;
    g->save_equip_item_id = g->equip_item_id;
    g->save_se_vol = g_snd_se_master_vol;
    g->save_bgm_vol = g_snd_bgm_master_vol;
    g->save_stereo_mode = g->audio_stereo_mode;
    g->save_ctrl_scheme = g_pad_control_scheme;
}

void saveui_unpack_game_state(void) {
    ((SaveUiUnpackGameState *)g_game_state)->status_flags = ((SaveUiUnpackGameState *)g_game_state)->save_status_flags;
    if (((SaveUiUnpackGameState *)g_game_state)->save_status_flags & SAVEUI_STATUS_ARRANGE_MODE) {
        ((SaveUiUnpackGameState *)g_game_state)->system_flags |= SAVEUI_SYSFLAG_ARRANGE_MODE;
    }
    bgm_ctrl_set_stereo_mode(((SaveUiUnpackGameState *)g_game_state)->save_stereo_mode);
    g_stat_work.inv_cursor = ((SaveUiUnpackGameState *)g_game_state)->save_inv_cursor;
    g_stat_work.inv_mode = ((SaveUiUnpackGameState *)g_game_state)->save_inv_mode;
    ((SaveUiUnpackGameState *)g_game_state)->player_hp = ((SaveUiUnpackGameState *)g_game_state)->save_player_hp;
    ((SaveUiUnpackGameState *)g_game_state)->equip_weapon_id = ((SaveUiUnpackGameState *)g_game_state)->save_equip_weapon_id;
    ((SaveUiUnpackGameState *)g_game_state)->equip_item_id = ((SaveUiUnpackGameState *)g_game_state)->save_equip_item_id;
    g_snd_se_master_vol = ((SaveUiUnpackGameState *)g_game_state)->save_se_vol;
    g_snd_bgm_master_vol = ((SaveUiUnpackGameState *)g_game_state)->save_bgm_vol;
    se_bank_apply_master_volume(1);
    ((SaveUiUnpackGameState *)g_game_state)->audio_stereo_mode = ((SaveUiUnpackGameState *)g_game_state)->save_stereo_mode;
    g_pad_control_scheme = ((SaveUiUnpackGameState *)g_game_state)->save_ctrl_scheme;
}

void saveui_clear_events_noop(void) {

}

void saveui_pak_stub_init(void) {

}

void saveui_pak_stub_close(void) {

}

s32 saveui_write_save_file(u8 *data_buf, u8 device_id, u8 *note_name, u16 game_code, s32 company_code, u8 *title_str, u32 data_size) {
    u8 pad[SAVEUI_WRITE_PAD_SIZE];
    u8 buf[SAVEUI_NOTE_BUF_SIZE];
    s32 idx;

    *(Str6 *)buf = k_saveui_note_name_prefix;
    re2_memset(buf + 6, 0, SAVEUI_NOTE_PAD_LEN);
    data_buf[3] = (data_size / SAVEUI_PAK_PAGE_SIZE) + ((data_size % SAVEUI_PAK_PAGE_SIZE) != 0);
    re2_strcpy(data_buf + 4, title_str);
    g_saveui_sipak_req.cmd_type = 7;
    F5_PTR_SET(g_saveui_sipak_req.param_ptr, void, &g_saveui_fileio_param);
    g_saveui_fileio_param.device_id = device_id;
    F5_PTR_SET(g_saveui_fileio_param.result_ptr, void, (void *)&g_saveui_pak_io_result);
    g_saveui_fileio_param.u.s.data_size = data_size;
    g_saveui_fileio_param.u.s.company_code = company_code;
    g_saveui_fileio_param.u.s.game_code = game_code;
    re2_strncpy(g_saveui_fileio_param.u.s.note_name, note_name, SAVEUI_NOTE_NAME_LEN);
    re2_strncpy(g_saveui_fileio_param.u.s.ext_name, note_name + SAVEUI_NOTE_NAME_LEN, 4);
    g_saveui_fileio_param.write_flag = 1;
    g_saveui_fileio_param.offset = 0;
    F5_PTR_SET(g_saveui_fileio_param.data_buf, void, data_buf);
    F5_PTR_SET(g_saveui_fileio_param.reply_mq, void, &g_saveui_reply_mesg_queue);
    if (*F5_PTR_GET(g_saveui_work_ptr, u8) == 0) {
        Chunk32 *hdr;
        s32 csum;
        SaveUiSramSlot *b;
        idx = (note_name[SAVEUI_NOTE_TEN_IDX] - SAVEUI_NOTE_DIGIT_ZERO) * SAVEUI_DECIMAL_BASE + (note_name[SAVEUI_NOTE_ONE_IDX] - SAVEUI_NOTE_DIGIT_ZERO);
        {
            u8 *hbase = (u8 *)&g_saveui_sram_slots[0].hdr;
            hdr = (Chunk32 *)(hbase + idx * (s32)sizeof(SaveUiSramSlot));
        }
        *hdr = g_saveui_fileio_param.u.c;
        memcpy(g_saveui_sram_slots[idx].body, F5_PTR_GET(g_saveui_fileio_param.data_buf, void), g_saveui_fileio_param.u.s.data_size);
        csum = sram_calc_checksum(hdr, SAVEUI_SRAM_CSUM_LEN);
        b = g_saveui_sram_slots;
        b[idx].checksum = csum;
        if (g_save_sram_mode_flag != 0) {
            if (sram_write_and_verify((s32 *)b) != 0) {
                do { g_saveui_pak_io_result = SAVEUI_PAK_ERR_SRAM_VERIFY; } while (0);
            } else {
                g_saveui_pak_io_result = 0;
            }
        } else {
            g_saveui_pak_io_result = 0;
        }
        osSendMesg(F5_PTR_GET(g_saveui_fileio_reply_mq_ptr, void), NULL, 0);
        return g_saveui_pak_io_result;
    }
    sipak_send_request_msg(&g_saveui_sipak_req);
    osRecvMesg(&g_saveui_reply_mesg_queue, NULL, 1);
    return g_saveui_pak_io_result;
}
