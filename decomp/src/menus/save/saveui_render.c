/* menus/save/saveui_render.c (13 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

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
    void *ot_gfx_ptr;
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
    u8 pad7[2];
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
    void *param_ptr;
} SaveUiPakMsg;
typedef struct {
    u32 device_id;
    void *result_ptr;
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
    void *data_buf;
    void *reply_mq;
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
extern void *g_saveui_fileio_reply_mq_ptr;
extern s32 g_saveui_reply_mesg_queue;
extern SaveUiSramSlot g_saveui_sram_slots[];
extern u8 g_game_state[];
extern SaveUiUnpackStatWork g_stat_work;
extern u8 *g_saveui_work_ptr;

extern void fade_set_channel_rect(s32, s32, s32, void *);
extern void *prim_draw_tile(void *, SaveUiRect *);
extern void sndmgr_queue_sfx_3d(s32, s32);
extern s16 saveui_get_text_width(s32);
extern void msg_printf_large(s32, s32, s32, s32, void *, s32);
extern void font_draw_encoded_str(s32, s32, u8 *, s32);
extern void camutil_byte_copy(void *, void *, s32);
extern s16 saveui_get_text_center_x(s32);
extern s32 saveui_read_save_file();
extern s32 saveui_filter_dir_entries();
extern s32 saveui_check_device_ready();
extern s32 saveui_read_device_dir();
extern s32 task_sleep();
extern s32 n64_sched_wait_retrace();
extern s32 se_bank_apply_master_volume();
extern void bgm_ctrl_set_stereo_mode();
extern void osRecvMesg(void *, s32, s32);
extern void osSendMesg(void *, s32, s32);
extern void memcpy(void *, void *, u32);
extern void re2_memset(void *, s32, s32);
extern void re2_strncpy(void *, void *, s32);
extern void re2_strcpy(void *, s32);
extern void sipak_send_request_msg(void *);
extern s32 sram_write_and_verify(void);
extern s32 sram_calc_checksum(void *, s32);
void saveui_draw_cursor(s32 x, s32 y);

void saveui_render_screen(s32 screen_mode, s32 is_load_mode, s32 cursor_row, s32 msg_idx) {
    u8 buf[0x48];
    SaveUiRect box;
    SaveUiWork *p = (SaveUiWork *)g_saveui_work_ptr;
    s32 fade_flag = 0;

    switch (screen_mode) {
    case SAVEUI_SCREEN_DEVICE_SELECT:
        if (is_load_mode == 0) {
            font_draw_encoded_str(saveui_get_text_center_x(5), 0x40, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[5]], 0x4002);
            font_draw_encoded_str(saveui_get_text_center_x(3), 0x90, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[0]], 0x4002);
        } else {
            font_draw_encoded_str(saveui_get_text_center_x(6), 0x40, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[6]], 0x4002);
            font_draw_encoded_str(saveui_get_text_center_x(3), 0x90, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[1]], 0x4002);
        }
        font_draw_encoded_str(saveui_get_text_center_x(3), 0x60, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[2]], 0x4002);
        font_draw_encoded_str(saveui_get_text_center_x(3), 0x78, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[3]], 0x4002);
        saveui_draw_cursor(saveui_get_text_center_x(3) - 0x10, cursor_row * 0x18 + 0x60);
        break;
    case SAVEUI_SCREEN_SLOT_CONFIRM_PROMPT:
        font_draw_encoded_str(saveui_get_text_center_x(8), 0xB2, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[8]], 0x4012);
        font_draw_encoded_str(0x8B, 0xC4, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[9]], 0x4002);
        font_draw_encoded_str(0x8B, 0xD6, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[10]], 0x4002);
        saveui_draw_cursor(0x7B, cursor_row * 0x12 + 0xC4);
        msg_printf_large(((0x68 - saveui_get_text_width(0x21)) / 2) - 7, p->selected_row * 0x14 + 0x38, 3, 0, &k_saveui_cursor_glyph_str, 0);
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
            ((SaveUiGfxGameState *)g_game_state)->ot_gfx_ptr = prim_draw_tile(((SaveUiGfxGameState *)g_game_state)->ot_gfx_ptr, &box);
            for (i = 0; i < (p->scroll_offset_y != 0 ? 6U : 5U); i++) {
                u32 slot;
                s32 y;
                s32 color = 0;
                if (screen_mode == 17) {
                    slot = i + p->scroll_top - 1;
                } else {
                    slot = i + p->scroll_top;
                }
                if (slot < 9U) {
                    buf[0] = 0;
                } else {
                    buf[0] = (slot + 1) / 10 + 12;
                }
                buf[1] = (slot + 1) % 10 + 12;
                buf[2] = 0xFE;
                {
                    s32 x = ((0x68 - saveui_get_text_width(0x21)) / 2) + 2;
                    y = i * 20 + 0x38;
                    font_draw_encoded_str(x, p->scroll_offset_y + y, buf, 0x4002);
                }
                buf[0] = 1;
                buf[1] = 0xFE;
                font_draw_encoded_str(((0x68 - saveui_get_text_width(0x21)) / 2) + 0x19, p->scroll_offset_y + y, buf, 2);
                if (p->slot_dir_map[slot] < 15U) {
                    SaveSlotHeader *s = &p->slots[slot];
                    u8 *q;
                    u8 len;
                    u32 k;
                    if (s->status_flags & 0x40000000) {
                        if (s->player_id & 1) {
                            camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[33]], 14);
                            color = 2;
                        } else {
                            camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[32]], 14);
                            color = 4;
                        }
                    } else {
                        if (s->player_id & 1) {
                            camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[31]], 14);
                            color = 2;
                        } else {
                            camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[30]], 14);
                            color = 4;
                        }
                    }
                    if (s->status_flags & 0x04000000) {
                        color = 0;
                    }
                    if (s->player_id == 12) {
                        camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[34]], 14);
                        color = 3;
                    }
                    if (s->player_id == 13) {
                        camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[35]], 14);
                        color = 0;
                    }
                    for (q = buf, len = 0; *q != 0xFE; q++, len++) {
                    }
                    k = len;
                    camutil_byte_copy(&buf[k], &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[36]], 4);
                    buf[k + 1] += s->save_count / 10;
                    buf[k + 2] += s->save_count % 10;
                    camutil_byte_copy(&buf[k + 4], &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[s->stage_id + 37]], 24);
                    if (screen_mode == 9 && i == (u32)cursor_row) {
                        u8 done = 0;
                        if (p->typewriter_delay == 1) {
                            done = (buf[p->typewriter_pos + 1] == 0xFE);
                        }
                        if (p->typewriter_pos >= 0) {
                            if ((u8)(buf[p->typewriter_pos] + 0x12) < 3U) {
                                p->typewriter_pos++;
                            }
                            if (g_saveui_prev_blink_state != p->typewriter_pos) {
                                if (buf[p->typewriter_pos] != 0) {
                                    sndmgr_queue_sfx_3d(0x02220000, 0);
                                } else {
                                    sndmgr_queue_sfx_3d(0x02240000, 0);
                                    p->typewriter_delay = 10;
                                }
                            }
                            buf[p->typewriter_pos + 1] = 0xFE;
                        } else {
                            buf[0] = 0xFE;
                        }
                        if (p->typewriter_pos >= (s32)len) {
                            s16 w1 = saveui_get_text_width(0x21);
                            s16 w2 = saveui_get_text_width(0x21);
                            s32 x = (0x68 - w1) / 2;
                            s32 x2 = w2 + 0x25;
                            s32 y0;
                            s32 y2;
                            y0 = p->scroll_offset_y;
                            y2 = i * 20 + 0x38;
                            font_draw_encoded_str(x + x2, y0 + y2, &buf[len], 0x4002);
                        }
                        if (done != 0) {
                            p->typewriter_pos = -2;
                        }
                    } else {
                        s16 w1 = saveui_get_text_width(0x21);
                        s16 w2 = saveui_get_text_width(0x21);
                        s32 x = (0x68 - w1) / 2;
                        s32 x2 = w2 + 0x25;
                        s32 y0;
                        s32 y2;
                        y0 = p->scroll_offset_y;
                        y2 = i * 20 + 0x38;
                        font_draw_encoded_str(x + x2, y0 + y2, &buf[len], 0x4002);
                    }
                    buf[len] = 0xFE;
                } else {
                    if (p->ui_state_flags == 0x1E000) {
                        color = 3;
                    }
                    camutil_byte_copy(buf, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[17]], 15);
                }
                {
                    s32 x2 = ((0x68 - saveui_get_text_width(0x21)) / 2) + 0x25;
                    s32 y2 = i * 20 + 0x38;
                    font_draw_encoded_str(x2, p->scroll_offset_y + y2, buf, (color << 4) | 0x4002);
                }
            }
            if (p->device_mode == 0) {
                font_draw_encoded_str(saveui_get_text_center_x(2), 0x14, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[2]], 0x4002);
            } else {
                font_draw_encoded_str(saveui_get_text_center_x(3), 0x14, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[3]], 0x4002);
            }
            if (screen_mode != 14 && screen_mode != 15 && screen_mode != 9) {
                saveui_draw_cursor(((0x68 - saveui_get_text_width(0x21)) / 2) - 7, cursor_row * 20 + 0x38);
            }
            if (screen_mode == 14 && (msg_idx == 2 || msg_idx == 3 || msg_idx == 7 || msg_idx == 8)) {
                msg_printf_large(((0x68 - saveui_get_text_width(0x21)) / 2) - 7, p->selected_row * 20 + 0x38, 3, 0, &k_saveui_cursor_glyph_str, 0);
            }
            fade_flag = 1;
            if (screen_mode != 9) {
                buf[0] = 0xFE;
                buf[1] = 0xFE;
                p->arrow_blink_cnt++;
                if (p->arrow_blink_cnt >= 0x20U) {
                    p->arrow_blink_cnt = 0;
                }
                if (p->arrow_blink_cnt < 0x10U || p->scroll_offset_y != 0) {
                    if (p->scroll_top != 0) {
                        buf[0] = 0x9C;
                        font_draw_encoded_str(0x99, 0x24, buf, 2);
                    }
                    if (p->scroll_top < 10U) {
                        buf[0] = 0x0B;
                        font_draw_encoded_str(0x99, 0x9C, buf, 2);
                    }
                }
            }
        }
        break;
    case SAVEUI_SCREEN_FORMAT_CONFIRM:
        if (p->device_mode == 0) {
            font_draw_encoded_str(saveui_get_text_center_x(2), 0x14, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[2]], 0x4002);
        } else {
            font_draw_encoded_str(saveui_get_text_center_x(3), 0x14, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[3]], 0x4002);
        }
        font_draw_encoded_str(saveui_get_text_center_x(11), 0x40, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[11]], 0x4012);
        font_draw_encoded_str(saveui_get_text_center_x(13), 0x60, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[12]], 0x4002);
        font_draw_encoded_str(saveui_get_text_center_x(13), 0x78, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[13]], 0x4002);
        saveui_draw_cursor(saveui_get_text_center_x(13) - 0x10, cursor_row * 0x18 + 0x60);
        break;
    case SAVEUI_SCREEN_MODE_SELECT:
        font_draw_encoded_str(saveui_get_text_center_x(15), 0x60, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[14]], 0x4002);
        font_draw_encoded_str(saveui_get_text_center_x(15), 0x78, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[15]], 0x4002);
        saveui_draw_cursor(saveui_get_text_center_x(15) - 0x10, cursor_row * 0x18 + 0x60);
        break;
    case SAVEUI_SCREEN_STATUS_MSG:
        if (msg_idx != 4) {
            if (((SaveUiWork *)g_saveui_work_ptr)->device_mode == 0) {
                font_draw_encoded_str(saveui_get_text_center_x(2), 0x14, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[2]], 0x4002);
            } else {
                font_draw_encoded_str(saveui_get_text_center_x(3), 0x14, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[3]], 0x4002);
            }
        }
        font_draw_encoded_str(saveui_get_text_center_x(msg_idx + 20), 0x60, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[msg_idx + 20]], 0x4012);
        break;
    case SAVEUI_SCREEN_CANCEL_CONFIRM:
        font_draw_encoded_str(saveui_get_text_center_x(18), 0x40, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[18]], 0x4012);
        font_draw_encoded_str(saveui_get_text_center_x(18), 0x54, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[19]], 0x4012);
        font_draw_encoded_str(saveui_get_text_center_x(10), 0x74, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[9]], 0x4002);
        font_draw_encoded_str(saveui_get_text_center_x(10), 0x8C, &k_saveui_msg_text_pool[k_saveui_msg_text_offsets[10]], 0x4002);
        saveui_draw_cursor(saveui_get_text_center_x(10) - 0x10, cursor_row * 0x18 + 0x74);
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
        if (p->bg_alpha.h > 30) {
            p->bg_alpha.h = 30;
        }
    } else {
        p->bg_alpha.h = 0;
    }
    g_saveui_prev_blink_state = p->typewriter_pos;
    fade_set_channel_rect(3, p->bg_alpha.h << 7, 0, &p->rect_x);
}

void saveui_draw_cursor(s32 x, s32 y) {
    if (g_saveui_work_ptr[1] == 0) {
        msg_printf_large(x, y, 0, 0, &k_saveui_cursor_glyph_str, 0);
    }
}

void saveui_map_slot_indices(u8 *slot_map) {
    u32 i;
    u8 *base;
    u8 *ent;

    for (i = 0; i < 0xFU; i++) {
        slot_map[i] = 0xF;
    }
    for (i = 0; i < 0xFU; i++) {
        s32 y;
        base = g_saveui_work_ptr;
        if (i >= base[0x176]) {
            break;
        }
        ent = base + i * 0x16;
        y = ent[0x3E];
        y -= 0x1A;
        slot_map[(y * 10 + ent[0x3F]) - 0x1A] = i;
    }
}

s32 saveui_load_slot_headers(u8 *slot_map) {
    u8 *s1;
    u32 i;
    s32 off;
    s32 res;

    s1 = g_saveui_work_ptr;
    g_saveui_io_progress_step = 6;
    saveui_filter_dir_entries(*s1, s1 + 0x2C, 0xFEED, 0xDEADBEEF);
    g_saveui_io_progress_step = 7;
    saveui_map_slot_indices(slot_map);
    g_saveui_io_progress_step = 8;
    if (s1[0x176] != 0) {
        g_saveui_io_progress_step = 9;
        i = 0;
        while (i < 0xFU) {
            if (slot_map[i] != 0xF) {
                g_saveui_io_progress_step = 0xA;
                res = saveui_read_save_file(s1 + 0x3F4, s1 + (slot_map[i] * 0x16 + 0x2C), 0xFEED, 0xDEADBEEF, 0x80, 0x200);
                g_saveui_io_progress_step = 0xB;
                if (res != 0) {
                    goto fail;
                }
                camutil_byte_copy(s1 + (i * 0x80 + 0x9F4), s1 + 0x3F4, 0x80);
            }
            i++;
        }
        return 0;
    }
fail:
    g_saveui_io_progress_step = 0xC;
    res = saveui_check_device_ready(*s1);
    g_saveui_io_progress_step = 0xD;
    if (res != 0) {
        if (res == 3) {
            return 3;
        }
        res = saveui_read_device_dir(*s1);
        g_saveui_io_progress_step = 0xE;
        return res;
    }
    return 0;
}

s32 saveui_check_card_removed(s32 port) {
    return 0;
}

s32 saveui_probe_devices(void) {
    s32 a;

    font_draw_encoded_str((s16)saveui_get_text_center_x(7), 0xC0, &k_saveui_msg_text_pool[k_saveui_msg_probing_offset], 0x4002);
    task_sleep(2);
    do {
        a = saveui_check_device_ready(0) & 1;
    } while (0);
    return a | ((saveui_check_device_ready(1) & 1) << 1);
}

void saveui_format_slot_label(u8 *dst_label, s32 unused_mode, u8 slot_idx) {
    SaveUiLabelGameState *g = (SaveUiLabelGameState *)g_game_state;
    u8 s2;
    u8 a0;

    s2 = slot_idx + 1;
    a0 = g->save_player_id;
    if (a0 != 0xC && a0 != 0xD) {
        if (g->save_status_flags & 0x40000000) {
            if (a0 & 1) {
                camutil_byte_copy(dst_label, k_saveui_label_claire_b, 0x2E);
            } else {
                camutil_byte_copy(dst_label, k_saveui_label_leon_b, 0x2E);
            }
        } else {
            if (a0 & 1) {
                camutil_byte_copy(dst_label, k_saveui_label_claire_a, 0x2E);
            } else {
                camutil_byte_copy(dst_label, k_saveui_label_leon_a, 0x2E);
            }
        }
    } else {
        if (a0 == 0xC) {
            camutil_byte_copy(dst_label, k_saveui_label_hunk, 0x2E);
        } else {
            camutil_byte_copy(dst_label, k_saveui_label_tofu, 0x2E);
        }
    }
    if (s2 >= 0xAU) {
        dst_label[0x13] += (u32)s2 / 10U;
    } else {
        camutil_byte_copy(dst_label + 0x12, k_saveui_label_pad_space, 2);
    }
    if (g->save_status_flags & 0x04000000) {
        camutil_byte_copy(dst_label + 0x10, k_saveui_label_arrange_tag, 2);
    }
    dst_label[0x15] += (u32)s2 % 10U;
    dst_label[0x29] += (u32)g->save_count / 10U;
    dst_label[0x2B] += (u32)g->save_count % 10U;
    camutil_byte_copy(dst_label + 0x2E, &k_saveui_stage_names[g->save_stage_id * 0x1D], 0x1B);
}

void saveui_pack_game_state(void) {
    SaveUiPackGameState *g = (SaveUiPackGameState *)g_game_state;

    g->save_player_id = g->player_id;
    g->save_pos_x = g->player_pos_x;
    g->save_pos_y = g->player_pos_y;
    g->save_pos_z = g->player_pos_z;
    g->save_rot_y = g->player_rot_y;
    if (g->system_flags & 0x200000) {
        g->save_playtime = 0;
    } else {
        g->save_playtime += n64_sched_wait_retrace(-1) - g->playtime_retrace_base;
        g->playtime_retrace_base = n64_sched_wait_retrace(-1);
    }
    g->save_inv_cursor = g_stat_work.inv_cursor;
    g->save_inv_mode = g_stat_work.inv_mode;
    if (((SaveUiPackGameState *)g_game_state)->system_flags & 0x20) {
        ((SaveUiPackGameState *)g_game_state)->status_flags |= 0x04000000;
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
    if (((SaveUiUnpackGameState *)g_game_state)->save_status_flags & 0x04000000) {
        ((SaveUiUnpackGameState *)g_game_state)->system_flags |= 0x20;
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

s32 saveui_write_save_file(u8 *data_buf, u8 device_id, u8 *note_name, u16 game_code, s32 company_code, s32 title_str, u32 data_size) {
    u8 pad[0x200];
    u8 buf[0x20];
    s32 idx;

    *(Str6 *)buf = k_saveui_note_name_prefix;
    re2_memset(buf + 6, 0, 0x1A);
    data_buf[3] = (data_size / 0x2000) + ((data_size % 0x2000) != 0);
    re2_strcpy(data_buf + 4, title_str);
    g_saveui_sipak_req.cmd_type = 7;
    g_saveui_sipak_req.param_ptr = &g_saveui_fileio_param;
    g_saveui_fileio_param.device_id = device_id;
    g_saveui_fileio_param.result_ptr = (void *)&g_saveui_pak_io_result;
    g_saveui_fileio_param.u.s.data_size = data_size;
    g_saveui_fileio_param.u.s.company_code = company_code;
    g_saveui_fileio_param.u.s.game_code = game_code;
    re2_strncpy(g_saveui_fileio_param.u.s.note_name, note_name, 0x10);
    re2_strncpy(g_saveui_fileio_param.u.s.ext_name, note_name + 0x10, 4);
    g_saveui_fileio_param.write_flag = 1;
    g_saveui_fileio_param.offset = 0;
    g_saveui_fileio_param.data_buf = data_buf;
    g_saveui_fileio_param.reply_mq = &g_saveui_reply_mesg_queue;
    if (*g_saveui_work_ptr == 0) {
        Chunk32 *hdr;
        s32 csum;
        SaveUiSramSlot *b;
        idx = (note_name[0x12] - 0x1A) * 10 + (note_name[0x13] - 0x1A);
        {
            u8 *hbase = (u8 *)&g_saveui_sram_slots[0].hdr;
            hdr = (Chunk32 *)(hbase + idx * (s32)sizeof(SaveUiSramSlot));
        }
        *hdr = g_saveui_fileio_param.u.c;
        memcpy(g_saveui_sram_slots[idx].body, g_saveui_fileio_param.data_buf, g_saveui_fileio_param.u.s.data_size);
        csum = sram_calc_checksum(hdr, 0x820);
        b = g_saveui_sram_slots;
        b[idx].checksum = csum;
        if (g_save_sram_mode_flag != 0) {
            if (((u32)b << 1) & 1U) { sipak_send_request_msg(b); }
            if (sram_write_and_verify() != 0) {
                do { g_saveui_pak_io_result = 0xB; } while (0);
            } else {
                g_saveui_pak_io_result = 0;
            }
        } else {
            g_saveui_pak_io_result = 0;
        }
        osSendMesg(g_saveui_fileio_reply_mq_ptr, 0, 0);
        return g_saveui_pak_io_result;
    }
    sipak_send_request_msg(&g_saveui_sipak_req);
    osRecvMesg(&g_saveui_reply_mesg_queue, 0, 1);
    return g_saveui_pak_io_result;
}
