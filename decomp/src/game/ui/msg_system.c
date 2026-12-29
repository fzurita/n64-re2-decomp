/* game/ui/msg_system.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"

#define MSG_COLOR_SCALE               16
#define MSG_DEC_RADIX                 10
#define MSG_DEC_RADIX_U               10U
#define MSG_VPRINTF_GUARD_SALT_LAST   10
#define MSG_DRAW_FLAG_LARGE_FONT      0x0200
#define MSG_DRAW_DEFAULT_STYLE        3
#define MSG_DRAW_FLAG_COMMON_BANK     0x0400
#define MSG_DRAW_FLAG_SYS_CHOICE_SFX  0x2000
#define MSG_DRAW_FLAG_ENGLISH         0x4000
#define MSG_DRAW_SYS_JP               0x2003
#define MSG_DRAW_SYS_EN               0x6003
#define MSG_DRAW_COMMON_JP            0x0403
#define MSG_DRAW_COMMON_EN            0x4403
#define MSG_DRAW_ROOM_JP              0x0803
#define MSG_DRAW_ROOM_EN_ALT          0x4803
#define MSG_PRESET_MASK               0x0300
#define MSG_BANK_MASK                 0x0C00
#define MSG_OPEN_FLAG_FAST_SKIP       0x8000
#define MSG_STATUS_ACTIVE             0x80
#define MSG_STATUS_PRINTED_CHAR       0x40
#define MSG_STATUS_HI_NIBBLE_MASK     0xF0
#define MSG_FAST_SKIP_ENABLED         0x80
#define MSG_SCENARIO_FLAG_OPEN        0x40
#define MSG_SYS_FLAG_ENGLISH          0x40
#define MSG_BOX_DEFAULT_X             0x22
#define MSG_BOX_SYS_Y                 0xB9
#define MSG_BOX_COMMON_Y              0xBA
#define MSG_SPR_ENTRY_SIZE            20
#define MSG_CTRL_RANGE_START          0xED
#define MSG_PAD_DIR_LEFT              0x0400
#define MSG_PAD_DIR_RIGHT             0x0800
#define MSG_PAD_CONFIRM               0x1000
#define MSG_PAD_CONFIRM_CANCEL        0x3000
#define MSG_BLINK_MASK_30FPS          0x18
#define MSG_BLINK_MASK_60FPS          0x30
#define MSG_PAGE_ARROW_COMMON_X       0x6B
#define MSG_PAGE_ARROW_COMMON_Y_OFS   0x2A
#define MSG_PAGE_ARROW_STD_X          0x99
#define MSG_PAGE_ARROW_STD_Y_OFS      0x1C
#define MSG_CHOICE_FLAG_SILENT_YES    0x20
#define MSG_CHOICE_FLAG_PLAY_SFX_MASK 0x60
#define MSG_CHOICE_FLAG_CUSTOM_POS    0x80
#define MSG_CHOICE_CURSOR_X_OFS       14
#define MSG_CHOICE_ROW_Y_OFS          16
#define MSG_SFX_CHOICE_CURSOR         0x04040000
#define MSG_SFX_CHOICE_CANCEL         0x04050000
#define MSG_SFX_CHOICE_CONFIRM        0x04060000
#define MSG_ITEM_ATTR_COUNT           100
#define MSG_ITEM_EXAMINED_NAME_BASE   0x91

typedef struct {
    u8 pad0[0xD008];
    F5_PTR_CELL(u8) printf_cursor;
} MsgPrintfWork;
typedef struct {
    u8 pad0[0x3C];
    F5_PTR_CELL(u8) msg_table;
} RoomScriptHeader;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(RoomScriptHeader) room_header;
    u8 pad18280[0x17BC];
    u32 sys_flags;
    u8 pad19A40[0x1C];
    u32 scenario_flags;
    u32 pause_flags;
} MsgOpenGameState;
typedef struct {
    u8 pad0[0xD00C];
    u8 status_flags;
    u8 script_state;
    u8 fast_skip_flag;
    u8 padD00F[5];
    F5_PTR_CELL(u8) text_ptr;
    u8 padD018[0xC];
    u16 pos_x;
    u16 pos_y;
    u16 draw_flags;
    u32 saved_pause_flags;
    s32 lock_mask;
} MsgOpenWork;
typedef struct {
    u8 a[0x2800];
    u8 b[0xA000];
    F5_PTR_CELL(u8) p0;
    F5_PTR_CELL(u8) p1;
    u8 buf[0x800];
    F5_PTR_CELL(u8) p2;
    u8 flags;
} MsgQueueWork;
typedef struct {
    u8 pad00[0xD00C];
    u8 status_flags;
    u8 script_state;
    u8 fast_skip_flag;
    u8 default_item_id;
    u8 char_speed;
    s8 char_timer;
    u8 base_color;
    u8 cur_color;
    F5_PTR_CELL(u8) text_start;
    F5_PTR_CELL(u8) text_cur;
    F5_PTR_CELL(u8) item_ret_ptr;
    u8 padD020[6];
    u16 pos_y;
    u16 draw_flags;
    u8 choice_lock_timer;
    u32 saved_pause_flags;
    u32 lock_mask;
} MsgWork;
typedef struct {
    u8 pad00[0x18264];
    u32 pad_held;
    u32 pad_trig;
    u8 pad1826C[0x17D0];
    u32 sys_flags;
    u8 pad19A40[0x1C];
    u32 scenario_flags;
    u32 pause_flags;
} MsgTickGameState;
typedef struct {
    u8 raw[6];
} ChoiceInfo;
typedef struct {
    u8 pad0[0xD00C];
    u8 status_flags;
    u8 pad1[4];
    u8 blink_timer;
    u8 pad2[0xE];
    u16 custom_x;
    u16 custom_y;
    u8 pad3[2];
    u16 pos_y;
    u16 draw_flags;
    s8 lock_timer;
    s32 saved_pause_flags;
} MsgChoiceWork;
typedef struct {
    u8 count;
    u8 x;
    u8 step;
    u16 base_idx;
} MenuDesc;
typedef struct {
    u8 pad0[0x18264];
    s32 pad_held;
    s32 pad_trig;
    u8 pad1[0x19A60 - 0x1826C];
    s32 pause_flags;
} MsgChoiceGameState;
typedef struct { u8 pad0[0x19A3C]; u32 sys_flags; } MsgLangGameState;
typedef struct { u8 type; u8 examine_flag; u8 pad[6]; } StatItemAttr;

extern u8 k_msg_hex_digits[];
extern u8 g_msg_printf_queue_end[];
extern u8 k_msg_sys_text_en[];
extern u16 k_msg_sys_offsets_en[];
extern u8 k_msg_sys_text_jp[];
extern u16 k_msg_sys_offsets_jp[];
extern u8 k_msg_common_text_jp[];
extern u16 k_msg_common_offsets_jp[];
extern u8 k_msg_common_text_en[];
extern u16 k_msg_common_offsets_en[];
extern u32 g_msg_printf_buf_high_water;
extern u32 g_msg_spr_pool_a_high_water;
extern u32 g_msg_spr_pool_b_high_water;
extern u8 g_screen_overlay_mode;
extern ChoiceInfo k_msg_choice_info_jp[];
extern ChoiceInfo k_msg_choice_info_en[];
extern u8 k_msg_choice_cursor_str[];
extern u8 k_msg_choice_labels_text[];
extern u16 k_msg_choice_labels_offsets[];
extern s32 g_msg_choice_input_active;
extern u8 g_item_examined_flags[];
extern u8 k_msg_item_names_jp[];
extern u16 k_msg_item_name_offsets_jp[];
extern u8 k_msg_item_names_en[];
extern u16 k_msg_item_name_offsets_en[];
extern StatItemAttr g_stat_item_attr_tbl[];
extern u8 g_msg_work[];
extern u8 g_game_state[];

extern s16 camutil_bswap16(s16);
extern void font_flush_printf_queue(MsgQueueWork *);
extern void font_clear_printf_queue(void);
void font_draw_msg_body(MsgWork *);
extern void font_draw_encoded_str(s32, s32, u8 *, s32);
extern void sndmgr_queue_sfx_3d(u32, s32 *);
extern s32 bitflag_test(void *, s32);
s32 msg_vprintf_queue(s32 pos_x, s32 pos_y, s32 style_flags, u32 *va_args);
void msg_tick_script(MsgWork *msg);
void msg_update_choice_menu(MsgChoiceWork *work, MenuDesc *menu_desc, s32 choice_flags, s32 is_english);
void *msg_get_item_name_ptr(u8 item_id);

s32 msg_printf_small(s32 pos_x, s32 pos_y, s32 color_idx, s32 draw_flags, void *fmt, ...) {
    return msg_vprintf_queue(pos_x, pos_y, (color_idx * MSG_COLOR_SCALE) | draw_flags, (u32 *)&fmt);
}

s32 msg_printf_large(s32 pos_x, s32 pos_y, s32 color_idx, s32 draw_flags, void *fmt, ...) {
    s32 t1 = color_idx << 4;
    s32 t2 = draw_flags | MSG_DRAW_FLAG_LARGE_FONT;
    return msg_vprintf_queue(pos_x, pos_y, t1 | t2, (u32 *)&fmt);
}

s32 msg_vprintf_queue(s32 pos_x, s32 pos_y, s32 style_flags, u32 *va_args) {
    s32 a2v;
    u8 *fmt;
    u32 *ap = va_args + 1;
    s32 arg_cnt = 0;
    u8 *out;
    u8 *start;
    u8 *tbl;
    s32 val;
    s32 width;
    s32 t_w;
    s32 t_ch;
    u8 c;

    fmt = F5_PTR(u8, va_args[0]);
    if (*fmt == 0) {
        return 0;
    }
    out = F5_PTR_GET(((MsgPrintfWork *)g_msg_work)->printf_cursor, u8);
    if (out >= g_msg_printf_queue_end) {
        return 0;
    }
    ((s16 *)out)[0] = camutil_bswap16(pos_x);
    ((s16 *)out)[1] = camutil_bswap16(pos_y);
    ((s16 *)out)[2] = camutil_bswap16(style_flags);
    out += 6;
    tbl = k_msg_hex_digits;
    do {
        if (*fmt == '%') {
            u8 *fmt_p;
            a2v = (s32)F5_PTR_ADDR(fmt);
            arg_cnt++;
            ap++;
            fmt_p = F5_PTR(u8, a2v);
            fmt = fmt_p + 1;
            c = fmt_p[1];
            val = ap[-1];
            width = 0;
            goto chk_digit;
        digit_loop:
            width *= MSG_DEC_RADIX;
            t_ch = *fmt++;
            t_w = width - '0';
            width = t_w + t_ch;
            c = *fmt;
        chk_digit:
            if ((u32)(c - '0') < MSG_DEC_RADIX_U) {
                goto digit_loop;
            }
            switch (*fmt++) {
            case 's':
                while (*F5_PTR(u8, val) != 0) {
                    *out++ = *F5_PTR(u8, val);
                    val++;
                }
                break;
            case 'd': {
                s32 sign = 1;
                s32 abs_n;
                s32 digits;
                if (val < 0) {
                    sign = -1;
                    *out++ = '-';
                }
                abs_n = val * sign;
                digits = 1;
                a2v = 1;
                while (abs_n / a2v >= MSG_DEC_RADIX) {
                    a2v *= MSG_DEC_RADIX;
                    digits++;
                }
                if (width != 0) {
                    s32 pad = width - digits;
                    if (sign == -1) {
                        pad--;
                        width--;
                        if (pad > 0) {
                            do {
                                out[0] = '-';
                                out[-1] = ' ';
                                out++;
                                pad--;
                                width--;
                            } while (pad > 0);
                        }
                    } else if (pad > 0) {
                        do {
                            *out++ = ' ';
                            pad--;
                            width--;
                        } while (pad > 0);
                    }
                    if (width != 0) {
                        do {
                            s32 q = val / a2v;
                            s32 d = (q % MSG_DEC_RADIX) * sign;
                            val %= a2v;
                            a2v /= MSG_DEC_RADIX;
                            *out++ = tbl[d];
                            width--;
                        } while (width != 0);
                    }
                } else {
                    do {
                        s32 q = val / a2v;
                        s32 d = (q % MSG_DEC_RADIX) * sign;
                        val %= a2v;
                        a2v /= MSG_DEC_RADIX;
                        *out++ = tbl[d];
                        digits--;
                    } while (digits != 0);
                }
                break;
            }
            case 'c':
                *out++ = (u8)val;
                break;
            default: {
                ap = va_args + 1;
                arg_cnt--;
                for (a2v = 0; a2v < arg_cnt; a2v++) {
                    ap++;
                }
                fmt = F5_PTR(u8, a2v);
                goto copy_ch;
            }
            }
        } else {
        copy_ch:
            *out++ = *fmt++;
        }
    } while (*fmt != 0);
    if ((F5_PTR_ADDR(va_args) << 1) & 1U) {
            val = (s32)F5_PTR_ADDR(va_args);
            do {
                val = (val ^ (s32)F5_PTR_ADDR(out)) + (val ^ 1);
            val = (val ^ (s32)F5_PTR_ADDR(out)) + (val ^ 2);
            val = (val ^ (s32)F5_PTR_ADDR(out)) + (val ^ 3);
            val = (val ^ (s32)F5_PTR_ADDR(out)) + (val ^ 4);
            val = (val ^ (s32)F5_PTR_ADDR(out)) + (val ^ 5);
            val = (val ^ (s32)F5_PTR_ADDR(out)) + (val ^ 6);
            val = (val ^ (s32)F5_PTR_ADDR(out)) + (val ^ 7);
            val = (val ^ (s32)F5_PTR_ADDR(out)) + (val ^ 8);
            val = (val ^ (s32)F5_PTR_ADDR(out)) + (val ^ 9);
            val = (val ^ (s32)F5_PTR_ADDR(out)) + (val ^ MSG_VPRINTF_GUARD_SALT_LAST);
            } while (0);
            width = val;
            width = width ^ 1;
            c = (u8)width;
            c = (u8)((c ^ (s32)F5_PTR_ADDR(out)) + 1); c = (u8)((c ^ (s32)F5_PTR_ADDR(out)) + 2); c = (u8)((c ^ (s32)F5_PTR_ADDR(out)) + 3);
            t_w = width + 1;
            t_w = (t_w ^ (s32)F5_PTR_ADDR(out)) + 1;
            t_ch = width + 2;
            a2v = width + 3;
            *out = (u8)(width ^ t_w ^ t_ch ^ c ^ a2v);
        }
    *out++ = 0;
    start = F5_PTR_GET(((MsgPrintfWork *)g_msg_work)->printf_cursor, u8);
    F5_PTR_SET(((MsgPrintfWork *)g_msg_work)->printf_cursor, u8, F5_PTR(u8, (F5_PTR_ADDR(out + 1) >> 1) << 1));
    return (s32)(out - start) - 7;
}

enum MsgOpenPreset {
    MSG_PRESET_SYS    = 0x100,
    MSG_PRESET_COMMON = 0x200,
    MSG_PRESET_ROOM   = 0x300
};

enum MsgTextBank {
    MSG_BANK_SYS    = 0x000,
    MSG_BANK_COMMON = 0x400,
    MSG_BANK_ROOM   = 0x800,
    MSG_BANK_PTR    = 0xC00
};

enum MsgScriptState {
    MSG_STATE_INIT           = 0,
    MSG_STATE_PRINT          = 1,
    MSG_STATE_WAIT_PAGE_KEY  = 2,
    MSG_STATE_WAIT_PAGE_TIME = 3,
    MSG_STATE_CHOICE_MENU    = 4,
    MSG_STATE_WAIT_END_KEY   = 5,
    MSG_STATE_WAIT_END_TIME  = 6
};

enum MsgCharSpeed {
    MSG_SPEED_INSTANT = 0,
    MSG_SPEED_FAST    = 1,
    MSG_SPEED_MEDIUM  = 2,
    MSG_SPEED_SLOW    = 3
};

enum MsgCtrlCode {
    MSG_CTRL_NULL       = 0x00,
    MSG_CTRL_KANJI_EXT0 = 0xEE,
    MSG_CTRL_KANJI_EXT1 = 0xEF,
    MSG_CTRL_KANJI_EXT2 = 0xF0,
    MSG_CTRL_SKIP_BYTE  = 0xF5,
    MSG_CTRL_ITEM_END   = 0xF7,
    MSG_CTRL_ITEM_NAME  = 0xF8,
    MSG_CTRL_SET_COLOR  = 0xF9,
    MSG_CTRL_SET_SPEED  = 0xFA,
    MSG_CTRL_CHOICE     = 0xFB,
    MSG_CTRL_NEWLINE    = 0xFC,
    MSG_CTRL_PAGE_BREAK = 0xFD,
    MSG_CTRL_END        = 0xFE
};

enum MsgChoiceOption {
    MSG_CHOICE_YES = 0,
    MSG_CHOICE_NO  = 1
};

s32 msg_open_dialogue(u32 pos_xy, u16 open_flags, s32 msg_id, s32 lock_mask) {
    MsgOpenWork *fe = (MsgOpenWork *)g_msg_work;
    MsgOpenGameState *g = (MsgOpenGameState *)g_game_state;

    if (fe->status_flags & MSG_STATUS_ACTIVE) {
        return -1;
    }

    fe->lock_mask = lock_mask;
    fe->status_flags = MSG_STATUS_ACTIVE;
    fe->script_state = MSG_STATE_INIT;
    fe->draw_flags = MSG_DRAW_DEFAULT_STYLE;
    g->scenario_flags |= MSG_SCENARIO_FLAG_OPEN;
    fe->saved_pause_flags = g->pause_flags;

    switch (open_flags & MSG_PRESET_MASK) {
    case MSG_PRESET_SYS:
        fe->pos_x = MSG_BOX_DEFAULT_X;
        fe->pos_y = MSG_BOX_SYS_Y;
        fe->fast_skip_flag = MSG_FAST_SKIP_ENABLED;
        fe->draw_flags = MSG_DRAW_SYS_JP;
        if (g->sys_flags & MSG_SYS_FLAG_ENGLISH) {
            fe->draw_flags = MSG_DRAW_SYS_EN;
            F5_PTR_SET(fe->text_ptr, u8, k_msg_sys_text_en + k_msg_sys_offsets_en[msg_id]);
        } else {
            F5_PTR_SET(fe->text_ptr, u8, k_msg_sys_text_jp + k_msg_sys_offsets_jp[msg_id]);
        }
        break;
    case MSG_PRESET_COMMON:
        fe->pos_x = MSG_BOX_DEFAULT_X;
        fe->pos_y = MSG_BOX_COMMON_Y;
        fe->fast_skip_flag = MSG_FAST_SKIP_ENABLED;
        fe->draw_flags = MSG_DRAW_COMMON_JP;
        if (g->sys_flags & MSG_SYS_FLAG_ENGLISH) {
            fe->draw_flags = MSG_DRAW_COMMON_EN;
            F5_PTR_SET(fe->text_ptr, u8, k_msg_common_text_en + k_msg_common_offsets_en[msg_id]);
        } else {
            F5_PTR_SET(fe->text_ptr, u8, k_msg_common_text_jp + k_msg_common_offsets_jp[msg_id]);
        }
        break;
    case MSG_PRESET_ROOM:
        fe->pos_x = MSG_BOX_DEFAULT_X;
        fe->pos_y = MSG_BOX_SYS_Y;
        fe->draw_flags = MSG_DRAW_ROOM_JP;
        fe->fast_skip_flag = MSG_FAST_SKIP_ENABLED;
        if (open_flags & 1) {
            fe->draw_flags = MSG_DRAW_ROOM_EN_ALT;
        }
        if (g->sys_flags & MSG_SYS_FLAG_ENGLISH) {
            fe->draw_flags |= MSG_DRAW_FLAG_ENGLISH;
            F5_PTR_SET(fe->text_ptr, u8, F5_PTR_GET(F5_PTR_GET(g->room_header, RoomScriptHeader)->msg_table, u8));
        } else {
            F5_PTR_SET(fe->text_ptr, u8, F5_PTR_GET(F5_PTR_GET(g->room_header, RoomScriptHeader)->msg_table, u8));
        }
        goto do_sub;
    default:
        fe->pos_y = pos_xy >> 16;
        fe->fast_skip_flag = (open_flags & MSG_OPEN_FLAG_FAST_SKIP) >> 8;
        fe->pos_x = pos_xy;
        fe->draw_flags = open_flags;
        switch (open_flags & MSG_BANK_MASK) {
        case MSG_BANK_SYS:
            if (((MsgOpenGameState *)g_game_state)->sys_flags & MSG_SYS_FLAG_ENGLISH) {
                fe->draw_flags = open_flags | MSG_DRAW_FLAG_ENGLISH;
                F5_PTR_SET(fe->text_ptr, u8, k_msg_sys_text_en + k_msg_sys_offsets_en[msg_id]);
            } else {
                F5_PTR_SET(fe->text_ptr, u8, k_msg_sys_text_jp + k_msg_sys_offsets_jp[msg_id]);
            }
            break;
        case MSG_BANK_COMMON:
            if (((MsgOpenGameState *)g_game_state)->sys_flags & MSG_SYS_FLAG_ENGLISH) {
                fe->draw_flags = open_flags | MSG_DRAW_FLAG_ENGLISH;
                F5_PTR_SET(fe->text_ptr, u8, k_msg_common_text_en + k_msg_common_offsets_en[msg_id]);
            } else {
                F5_PTR_SET(fe->text_ptr, u8, k_msg_common_text_jp + k_msg_common_offsets_jp[msg_id]);
            }
            break;
        case MSG_BANK_ROOM:
            if (((MsgOpenGameState *)g_game_state)->sys_flags & MSG_SYS_FLAG_ENGLISH) {
                fe->draw_flags = open_flags | MSG_DRAW_FLAG_ENGLISH;
            }
            do {
                F5_PTR_SET(fe->text_ptr, u8, F5_PTR_GET(F5_PTR_GET(g->room_header, RoomScriptHeader)->msg_table, u8));
            } while (0);
do_sub:
            {
                u32 off = (u32)msg_id * 2;
                u32 base = F5_PTR_ADDR(F5_PTR_GET(fe->text_ptr, u8));
                F5_PTR_ADD(fe->text_ptr, u8, camutil_bswap16(*F5_PTR(s16, base + off)));
            }
            break;
        case MSG_BANK_PTR:
            F5_PTR_SET(fe->text_ptr, u8, F5_PTR(u8, msg_id));
            break;
        }
        break;
    }

    return 0;
}

void msg_update_all(void) {
    MsgQueueWork *w = (MsgQueueWork *)g_msg_work;
    u32 cnt;
    u8 *p;
    u8 *end;
    u32 sz;

    if (w->flags & MSG_STATUS_ACTIVE) {
        msg_tick_script((MsgWork *)w);
    }
    font_flush_printf_queue(w);
    sz = MSG_SPR_ENTRY_SIZE;
    p = w->a;
    end = F5_PTR_GET(w->p0, u8);
    cnt = (u32)(end - p) / sz;
    if (g_msg_spr_pool_a_high_water < cnt) {
        g_msg_spr_pool_a_high_water = cnt;
    }
    p = w->b;
    end = F5_PTR_GET(w->p1, u8);
    cnt = (u32)(end - p) / sz;
    if (g_msg_spr_pool_b_high_water < cnt) {
        g_msg_spr_pool_b_high_water = cnt;
    }
    p = w->buf;
    end = F5_PTR_GET(w->p2, u8);
    cnt = (u32)(end - p);
    if (g_msg_printf_buf_high_water < cnt) {
        g_msg_printf_buf_high_water = cnt;
    }
    font_clear_printf_queue();
}

void msg_tick_script(MsgWork *msg) {
    u8 *s0 = F5_PTR_GET(msg->text_cur, u8);
    s32 s3 = (g_screen_overlay_mode == 0);
    s32 s2;

    switch (msg->script_state) {
    case MSG_STATE_INIT:
        msg->script_state = MSG_STATE_PRINT;
        msg->char_speed = msg->char_timer = 1 << s3;
        msg->base_color = 0;
        msg->cur_color = 0;
        s0 = F5_PTR_GET(msg->text_start, u8);
        ((MsgTickGameState *)g_game_state)->scenario_flags &= ~MSG_SCENARIO_FLAG_OPEN;
        ((MsgTickGameState *)g_game_state)->pause_flags |= msg->lock_mask;

    case MSG_STATE_PRINT:
        s2 = 1;
        msg->char_timer--;
        if (msg->fast_skip_flag != 0 && (((MsgTickGameState *)g_game_state)->pad_held & MSG_PAD_CONFIRM_CANCEL)) {
            msg->char_timer -= 3;
            if (msg->char_timer > 0) {
                break;
            }
            switch (msg->char_speed) {
            case MSG_SPEED_INSTANT:
            case MSG_SPEED_FAST:
                s2 = 4;
                break;
            case MSG_SPEED_MEDIUM:
                s2 = 2;
                break;
            case MSG_SPEED_SLOW:
                s2 = 2;
                break;
            default:
                s2 = 1;
                break;
            }
        }
        if (msg->char_timer > 0) {
            break;
        }
    next_char:
        while ((u8)(*s0 - 1) >= MSG_CTRL_RANGE_START) {
                switch (*s0) {
                case MSG_CTRL_END:
                    s0++;
                    if (*s0 != 0) {
                        msg->script_state = MSG_STATE_WAIT_END_TIME;
                        msg->char_timer = (*s0) << s3;
                        goto done;
                    }
                    msg->script_state = MSG_STATE_WAIT_END_KEY;
                    goto done;

                case MSG_CTRL_PAGE_BREAK:
                    s0++;
                    if (*s0 != 0) {
                        msg->script_state = MSG_STATE_WAIT_PAGE_TIME;
                        msg->char_timer = (*s0) << s3;
                    } else {
                        msg->script_state = MSG_STATE_WAIT_PAGE_KEY;
                    }
                    s0++;
                    goto done;

                case MSG_CTRL_CHOICE:
                    msg->script_state = MSG_STATE_CHOICE_MENU;
                    msg->choice_lock_timer = 8 << s3;
                    goto done;

                case MSG_CTRL_SET_SPEED:
                    {
                        u8 v;
                        s0++;
                        v = *s0;
                        if (v == 0) {
                            s0++;
                            while (*s0 != MSG_CTRL_SET_SPEED) {
                                switch (*s0) {
                                case MSG_CTRL_KANJI_EXT0:
                                case MSG_CTRL_KANJI_EXT1:
                                case MSG_CTRL_KANJI_EXT2:
                                case MSG_CTRL_ITEM_NAME:
                                case MSG_CTRL_SET_COLOR:
                                    s0++;
                                    break;
                                }
                                s0++;
                            }
                            s0++;
                            v = *s0;
                        }
                        if (v >= 2) {
                            msg->char_speed = (*s0 >> 1) << s3;
                        } else {
                            msg->char_speed = 1 << s3;
                        }
                        s0++;
                    }
                    break;

                case MSG_CTRL_SET_COLOR:
                    s0++;
                    msg->cur_color = *s0++;
                    break;

                case MSG_CTRL_ITEM_NAME:
                    F5_PTR_SET(msg->item_ret_ptr, u8, s0);
                    s0++;
                    s0 = msg_get_item_name_ptr((*s0 != 0) ? *s0 : msg->default_item_id);
                    break;

                case MSG_CTRL_ITEM_END:
                    s0 = F5_PTR_GET(msg->item_ret_ptr, u8) + 2;
                    break;

                case MSG_CTRL_SKIP_BYTE:
                case MSG_CTRL_NEWLINE:
                case MSG_CTRL_NULL:
                    s0++;
                    break;

                case MSG_CTRL_KANJI_EXT0:
                case MSG_CTRL_KANJI_EXT1:
                case MSG_CTRL_KANJI_EXT2:
                    s0++;
                    goto after_ctrl;
                }
            }
        after_ctrl:
            if (*s0 != 0) {
                msg->status_flags |= MSG_STATUS_PRINTED_CHAR;
            }
            s0++;
            if (msg->status_flags & MSG_STATUS_PRINTED_CHAR) {
                s2--;
            }
        if (s2 != 0) {
            goto next_char;
        }
        msg->char_timer = msg->char_speed;
        break;

    case MSG_STATE_WAIT_PAGE_KEY:
        if (((MsgTickGameState *)g_game_state)->pad_trig & MSG_PAD_CONFIRM) {
            ((MsgTickGameState *)g_game_state)->pad_held = HALFWORD_MASK;
            msg->script_state = MSG_STATE_PRINT;
            F5_PTR_SET(msg->text_start, u8, s0);
            msg->char_timer = 1 << s3;
            msg->base_color = msg->cur_color;
        } else {
            msg->char_timer--;
            if (msg->char_timer & (MSG_BLINK_MASK_30FPS << s3)) {
                if (msg->draw_flags & MSG_DRAW_FLAG_COMMON_BANK) {
                    msg_printf_large(MSG_PAGE_ARROW_COMMON_X, msg->pos_y + MSG_PAGE_ARROW_COMMON_Y_OFS, 0, MSG_DRAW_DEFAULT_STYLE, "/", 0);
                } else {
                    msg_printf_large(MSG_PAGE_ARROW_STD_X, msg->pos_y + MSG_PAGE_ARROW_STD_Y_OFS, 0, MSG_DRAW_DEFAULT_STYLE, "/", 0);
                }
            }
        }
        break;

    case MSG_STATE_WAIT_PAGE_TIME:
        if (--msg->char_timer == 0) {
            msg->script_state = MSG_STATE_PRINT;
            F5_PTR_SET(msg->text_start, u8, s0);
            msg->char_timer = msg->char_speed << s3;
            msg->base_color = msg->cur_color;
        }
        break;

    case MSG_STATE_CHOICE_MENU:
        {
            u32 b = s0[1];
            if (((MsgTickGameState *)g_game_state)->sys_flags & MSG_SYS_FLAG_ENGLISH) {
                msg_update_choice_menu((MsgChoiceWork *)msg, (MenuDesc *)&k_msg_choice_info_en[b & BIT_MASK_4], b, 1);
            } else {
                msg_update_choice_menu((MsgChoiceWork *)msg, (MenuDesc *)&k_msg_choice_info_jp[b & BIT_MASK_4], b, 0);
            }
        }
        break;

    case MSG_STATE_WAIT_END_KEY:
        if (((MsgTickGameState *)g_game_state)->pad_trig & MSG_PAD_CONFIRM_CANCEL) {
            ((MsgTickGameState *)g_game_state)->pad_held = HALFWORD_MASK;
            msg->status_flags &= BIT_MASK_7;
            ((MsgTickGameState *)g_game_state)->pause_flags = msg->saved_pause_flags;
            return;
        }
        break;

    case MSG_STATE_WAIT_END_TIME:
        if (--msg->char_timer == 0) {
            msg->status_flags &= BIT_MASK_7;
            if (((MsgTickGameState *)g_game_state)->pause_flags != 0) {
                ((MsgTickGameState *)g_game_state)->pause_flags = msg->saved_pause_flags;
            }
            return;
        }
        break;
    }

done:
    F5_PTR_SET(msg->text_cur, u8, s0);
    font_draw_msg_body(msg);
}

void msg_update_choice_menu(MsgChoiceWork *work, MenuDesc *menu_desc, s32 choice_flags, s32 is_english) {
    u32 x0;
    u32 x1;
    u32 y1;
    u32 count;
    u32 step;
    s32 sel;

    g_msg_choice_input_active = 1;
    count = menu_desc->count;
    step = menu_desc->step;
    x0 = menu_desc->x;
    x1 = work->custom_x;
    sel = work->status_flags & BIT_MASK_4;
    y1 = work->custom_y;
    if (work->lock_timer != 0) {
        work->lock_timer--;
    }
    if (((MsgChoiceGameState *)g_game_state)->pad_trig & MSG_PAD_CONFIRM) {
        if (work->lock_timer == 0) {
            ((MsgChoiceGameState *)g_game_state)->pad_held = HALFWORD_MASK;
            work->status_flags &= BIT_MASK_7;
            ((MsgChoiceGameState *)g_game_state)->pause_flags = work->saved_pause_flags;
            if ((work->draw_flags & MSG_DRAW_FLAG_SYS_CHOICE_SFX) || (choice_flags & MSG_CHOICE_FLAG_PLAY_SFX_MASK)) {
                switch (work->status_flags & BIT_MASK_4) {
                case MSG_CHOICE_YES:
                    if (choice_flags & MSG_CHOICE_FLAG_SILENT_YES) {
                        return;
                    }
                    sndmgr_queue_sfx_3d(MSG_SFX_CHOICE_CONFIRM, NULL);
                    break;
                case MSG_CHOICE_NO:
                    sndmgr_queue_sfx_3d(MSG_SFX_CHOICE_CANCEL, NULL);
                    break;
                default:
                    sndmgr_queue_sfx_3d(MSG_SFX_CHOICE_CONFIRM, NULL);
                    break;
                }
            }
            return;
        }
    } else {
        if (((MsgChoiceGameState *)g_game_state)->pad_trig & MSG_PAD_DIR_RIGHT) {
            sndmgr_queue_sfx_3d(MSG_SFX_CHOICE_CURSOR, NULL);
            if ((s32)count - 1 == sel) {
                sel = 0;
            } else {
                sel++;
            }
            work->blink_timer = 0;
        }
        if (((MsgChoiceGameState *)g_game_state)->pad_trig & MSG_PAD_DIR_LEFT) {
            sndmgr_queue_sfx_3d(MSG_SFX_CHOICE_CURSOR, NULL);
            if (sel == 0) {
                sel = count - 1;
            } else {
                sel--;
            }
            work->blink_timer = 0;
        }
    }
    {
        s32 blink = (s8)(--work->blink_timer);
        s32 show;
        if (g_screen_overlay_mode == 0) {
            show = ((blink & MSG_BLINK_MASK_60FPS) != 0);
        } else {
            show = ((blink & MSG_BLINK_MASK_30FPS) != 0);
        }
        if (show) {
            if (choice_flags & MSG_CHOICE_FLAG_CUSTOM_POS) {
                s32 a = (s32)step * sel - MSG_CHOICE_CURSOR_X_OFS;
                msg_printf_large(x1 + a, y1, 0, 0, k_msg_choice_cursor_str, 0);
            } else {
                s32 a = (s32)step * sel - MSG_CHOICE_CURSOR_X_OFS;
                msg_printf_large(x0 + a, work->pos_y + MSG_CHOICE_ROW_Y_OFS, 0, 0, k_msg_choice_cursor_str, 0);
            }
        }
    }
    {
        s32 base = menu_desc->base_idx * 2;
        u32 i;
        if (choice_flags & MSG_CHOICE_FLAG_CUSTOM_POS) {
            for (i = 0; i < count; i++) {
                font_draw_encoded_str(x1 + i * step, y1, k_msg_choice_labels_text + k_msg_choice_labels_offsets[base + i * 2 + is_english], (is_english << 14) | MSG_DRAW_DEFAULT_STYLE);
            }
        } else {
            for (i = 0; i < count; i++) {
                font_draw_encoded_str(x0 + i * step, work->pos_y + MSG_CHOICE_ROW_Y_OFS, k_msg_choice_labels_text + k_msg_choice_labels_offsets[base + i * 2 + is_english], (is_english << 14) | MSG_DRAW_DEFAULT_STYLE);
            }
        }
    }
    work->status_flags = (work->status_flags & MSG_STATUS_HI_NIBBLE_MASK) | sel;
}

void *msg_get_item_name_ptr(u8 item_id) {
    s32 flag = 0;
    if (item_id < MSG_ITEM_ATTR_COUNT) {
        flag = g_stat_item_attr_tbl[item_id].examine_flag;
    }
    if (((MsgLangGameState *)g_game_state)->sys_flags & MSG_SYS_FLAG_ENGLISH) {
        if (flag != 0 && bitflag_test(g_item_examined_flags, flag) != 0) {
            return &k_msg_item_names_en[k_msg_item_name_offsets_en[flag + MSG_ITEM_EXAMINED_NAME_BASE]];
        }
        return &k_msg_item_names_en[k_msg_item_name_offsets_en[item_id]];
    }
    if (flag != 0 && bitflag_test(g_item_examined_flags, flag) != 0) {
        return &k_msg_item_names_jp[k_msg_item_name_offsets_jp[flag + MSG_ITEM_EXAMINED_NAME_BASE]];
    }
    return &k_msg_item_names_jp[k_msg_item_name_offsets_jp[item_id]];
}
