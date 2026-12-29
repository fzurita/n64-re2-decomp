/* ovl01/game/msg_system.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0xD008];
    u8 *printf_cursor;
} MsgPrintfWork;
typedef struct {
    u8 pad0[0x3C];
    u8 *msg_table;
} RoomScriptHeader;
typedef struct {
    u8 pad0[0x1827C];
    RoomScriptHeader *room_header;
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
    u8 *text_ptr;
    u8 padD018[0xC];
    u16 pos_x;
    u16 pos_y;
    u16 draw_flags;
    u8 padD02A[2];
    u32 saved_pause_flags;
    s32 lock_mask;
} MsgOpenWork;
typedef struct {
    u8 a[0x2800];
    u8 b[0xA000];
    u8 *p0;
    u8 *p1;
    u8 buf[0x800];
    u8 *p2;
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
    u8 *text_start;
    u8 *text_cur;
    u8 *item_ret_ptr;
    u8 padD020[6];
    u16 pos_y;
    u16 draw_flags;
    u8 choice_lock_timer;
    u8 padD02B;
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
    u8 pad4;
    s32 saved_pause_flags;
} MsgChoiceWork;
typedef struct {
    u8 count;
    u8 x;
    u8 step;
    u8 pad3;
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
extern void sndmgr_queue_sfx_3d(s32, s32);
extern s32 bitflag_test(void *, s32);
s32 msg_vprintf_queue(s32 arg0, s32 arg1, s32 arg2, u32 *arg3);
void msg_tick_script(MsgWork *arg0);
void msg_update_choice_menu(MsgChoiceWork *arg0, MenuDesc *arg1, s32 arg2, s32 arg3);
void *msg_get_item_name_ptr(u8 arg0);

s32 msg_printf_small(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    return msg_vprintf_queue(arg0, arg1, (arg2 * 0x10) | arg3, (s32) &arg4);
}

s32 msg_printf_large(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void *arg4, ...) {
    s32 t1 = arg2 << 4;
    s32 t2 = arg3 | 0x200;
    return msg_vprintf_queue(arg0, arg1, t1 | t2, (s32) &arg4);
}

s32 msg_vprintf_queue(s32 arg0, s32 arg1, s32 arg2, u32 *arg3) {
    s32 a2v;
    u8 *fmt;
    u32 *ap = arg3 + 1;
    s32 arg_cnt = 0;
    u8 *out;
    u8 *start;
    u8 *tbl;
    s32 val;
    s32 width;
    s32 t_w;
    s32 t_ch;
    u8 c;

    fmt = (u8 *)arg3[0];
    if (*fmt == 0) {
        return 0;
    }
    out = ((MsgPrintfWork *)g_msg_work)->printf_cursor;
    if (out >= g_msg_printf_queue_end) {
        return 0;
    }
    ((s16 *)out)[0] = camutil_bswap16(arg0);
    ((s16 *)out)[1] = camutil_bswap16(arg1);
    ((s16 *)out)[2] = camutil_bswap16(arg2);
    out += 6;
    tbl = k_msg_hex_digits;
    do {
        if (*fmt == '%') {
            u8 *fmt_p;
            a2v = (s32)fmt;
            arg_cnt++;
            ap++;
            fmt_p = (u8 *)a2v;
            fmt = fmt_p + 1;
            c = fmt_p[1];
            val = ap[-1];
            width = 0;
            goto chk_digit;
        digit_loop:
            width *= 10;
            t_ch = *fmt++;
            t_w = width - '0';
            width = t_w + t_ch;
            c = *fmt;
        chk_digit:
            if ((u32)(c - '0') < 10U) {
                goto digit_loop;
            }
            switch (*fmt++) {
            case 's':
                while (*(u8 *)val != 0) {
                    *out++ = *(u8 *)val;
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
                while (abs_n / a2v >= 10) {
                    a2v *= 10;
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
                            s32 d = (q % 10) * sign;
                            val %= a2v;
                            a2v /= 10;
                            *out++ = tbl[d];
                            width--;
                        } while (width != 0);
                    }
                } else {
                    do {
                        s32 q = val / a2v;
                        s32 d = (q % 10) * sign;
                        val %= a2v;
                        a2v /= 10;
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
                ap = arg3 + 1;
                arg_cnt--;
                for (a2v = 0; a2v < arg_cnt; a2v++) {
                    ap++;
                }
                fmt = (u8 *)a2v;
                goto copy_ch;
            }
            }
        } else {
        copy_ch:
            *out++ = *fmt++;
        }
    } while (*fmt != 0);
    if (((u32)arg3 << 1) & 1U) {
            val = (s32)arg3;
            do {
                val = (val ^ (s32)out) + (val ^ 1);
            val = (val ^ (s32)out) + (val ^ 2);
            val = (val ^ (s32)out) + (val ^ 3);
            val = (val ^ (s32)out) + (val ^ 4);
            val = (val ^ (s32)out) + (val ^ 5);
            val = (val ^ (s32)out) + (val ^ 6);
            val = (val ^ (s32)out) + (val ^ 7);
            val = (val ^ (s32)out) + (val ^ 8);
            val = (val ^ (s32)out) + (val ^ 9);
            val = (val ^ (s32)out) + (val ^ 10);
            } while (0);
            width = val;
            width = width ^ 1;
            c = (u8)width;
            c = (u8)((c ^ (s32)out) + 1); c = (u8)((c ^ (s32)out) + 2); c = (u8)((c ^ (s32)out) + 3);
            t_w = width + 1;
            t_w = (t_w ^ (s32)out) + 1;
            t_ch = width + 2;
            a2v = width + 3;
            *out = (u8)(width ^ t_w ^ t_ch ^ c ^ a2v);
        }
    *out++ = 0;
    start = ((MsgPrintfWork *)g_msg_work)->printf_cursor;
    ((MsgPrintfWork *)g_msg_work)->printf_cursor = (u8 *)(((u32)(out + 1) >> 1) << 1);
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

s32 msg_open_dialogue(u32 arg0, u16 arg1, s32 arg2, s32 arg3) {
    MsgOpenWork *fe = (MsgOpenWork *)g_msg_work;
    MsgOpenGameState *g = (MsgOpenGameState *)g_game_state;

    if (fe->status_flags & 0x80) {
        return -1;
    }

    fe->lock_mask = arg3;
    fe->status_flags = 0x80;
    fe->script_state = 0;
    fe->draw_flags = 3;
    g->scenario_flags |= 0x40;
    fe->saved_pause_flags = g->pause_flags;

    switch (arg1 & 0x300) {
    case MSG_PRESET_SYS:
        fe->pos_x = 0x22;
        fe->pos_y = 0xB9;
        fe->fast_skip_flag = 0x80;
        fe->draw_flags = 0x2003;
        if (g->sys_flags & 0x40) {
            fe->draw_flags = 0x6003;
            fe->text_ptr = k_msg_sys_text_en + k_msg_sys_offsets_en[arg2];
        } else {
            fe->text_ptr = k_msg_sys_text_jp + k_msg_sys_offsets_jp[arg2];
        }
        break;
    case MSG_PRESET_COMMON:
        fe->pos_x = 0x22;
        fe->pos_y = 0xBA;
        fe->fast_skip_flag = 0x80;
        fe->draw_flags = 0x403;
        if (g->sys_flags & 0x40) {
            fe->draw_flags = 0x4403;
            fe->text_ptr = k_msg_common_text_en + k_msg_common_offsets_en[arg2];
        } else {
            fe->text_ptr = k_msg_common_text_jp + k_msg_common_offsets_jp[arg2];
        }
        break;
    case MSG_PRESET_ROOM:
        fe->pos_x = 0x22;
        fe->pos_y = 0xB9;
        fe->draw_flags = 0x803;
        fe->fast_skip_flag = 0x80;
        if (arg1 & 1) {
            fe->draw_flags = 0x4803;
        }
        if (g->sys_flags & 0x40) {
            fe->draw_flags |= 0x4000;
            fe->text_ptr = g->room_header->msg_table;
        } else {
            fe->text_ptr = g->room_header->msg_table;
        }
        goto do_sub;
    default:
        fe->pos_y = arg0 >> 16;
        fe->fast_skip_flag = (arg1 & 0x8000) >> 8;
        fe->pos_x = arg0;
        fe->draw_flags = arg1;
        switch (arg1 & 0xC00) {
        case MSG_BANK_SYS:
            if (((MsgOpenGameState *)g_game_state)->sys_flags & 0x40) {
                fe->draw_flags = arg1 | 0x4000;
                fe->text_ptr = k_msg_sys_text_en + k_msg_sys_offsets_en[arg2];
            } else {
                fe->text_ptr = k_msg_sys_text_jp + k_msg_sys_offsets_jp[arg2];
            }
            break;
        case MSG_BANK_COMMON:
            if (((MsgOpenGameState *)g_game_state)->sys_flags & 0x40) {
                fe->draw_flags = arg1 | 0x4000;
                fe->text_ptr = k_msg_common_text_en + k_msg_common_offsets_en[arg2];
            } else {
                fe->text_ptr = k_msg_common_text_jp + k_msg_common_offsets_jp[arg2];
            }
            break;
        case MSG_BANK_ROOM:
            if (((MsgOpenGameState *)g_game_state)->sys_flags & 0x40) {
                fe->draw_flags = arg1 | 0x4000;
            }
            do {
                fe->text_ptr = g->room_header->msg_table;
            } while (0);
do_sub:
            {
                u32 off = (u32)arg2 * 2;
                u32 base = (u32)fe->text_ptr;
                fe->text_ptr += camutil_bswap16(*(s16 *)(base + off));
            }
            break;
        case MSG_BANK_PTR:
            fe->text_ptr = (u8 *)arg2;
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

    if (w->flags & 0x80) {
        msg_tick_script(w);
    }
    font_flush_printf_queue(w);
    sz = 20;
    p = w->a;
    end = w->p0;
    cnt = (u32)(end - p) / sz;
    if (g_msg_spr_pool_a_high_water < cnt) {
        g_msg_spr_pool_a_high_water = cnt;
    }
    p = w->b;
    end = w->p1;
    cnt = (u32)(end - p) / sz;
    if (g_msg_spr_pool_b_high_water < cnt) {
        g_msg_spr_pool_b_high_water = cnt;
    }
    p = w->buf;
    end = w->p2;
    cnt = (u32)(end - p);
    if (g_msg_printf_buf_high_water < cnt) {
        g_msg_printf_buf_high_water = cnt;
    }
    font_clear_printf_queue();
}

void msg_tick_script(MsgWork *arg0) {
    u8 *s0 = arg0->text_cur;
    s32 s3 = (g_screen_overlay_mode == 0);
    s32 s2;

    switch (arg0->script_state) {
    case MSG_STATE_INIT:
        arg0->script_state = 1;
        arg0->char_speed = arg0->char_timer = 1 << s3;
        arg0->base_color = 0;
        arg0->cur_color = 0;
        s0 = arg0->text_start;
        ((MsgTickGameState *)g_game_state)->scenario_flags &= ~0x40;
        ((MsgTickGameState *)g_game_state)->pause_flags |= arg0->lock_mask;

    case MSG_STATE_PRINT:
        s2 = 1;
        arg0->char_timer--;
        if (arg0->fast_skip_flag != 0 && (((MsgTickGameState *)g_game_state)->pad_held & 0x3000)) {
            arg0->char_timer -= 3;
            if (arg0->char_timer > 0) {
                break;
            }
            switch (arg0->char_speed) {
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
        if (arg0->char_timer > 0) {
            break;
        }
    next_char:
        while ((u8)(*s0 - 1) >= 0xED) {
                switch (*s0) {
                case MSG_CTRL_END:
                    s0++;
                    if (*s0 != 0) {
                        arg0->script_state = 6;
                        arg0->char_timer = (*s0) << s3;
                        goto done;
                    }
                    arg0->script_state = 5;
                    goto done;

                case MSG_CTRL_PAGE_BREAK:
                    s0++;
                    if (*s0 != 0) {
                        arg0->script_state = 3;
                        arg0->char_timer = (*s0) << s3;
                    } else {
                        arg0->script_state = 2;
                    }
                    s0++;
                    goto done;

                case MSG_CTRL_CHOICE:
                    arg0->script_state = 4;
                    arg0->choice_lock_timer = 8 << s3;
                    goto done;

                case MSG_CTRL_SET_SPEED:
                    {
                        u8 v;
                        s0++;
                        v = *s0;
                        if (v == 0) {
                            s0++;
                            while (*s0 != 0xFA) {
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
                            arg0->char_speed = (*s0 >> 1) << s3;
                        } else {
                            arg0->char_speed = 1 << s3;
                        }
                        s0++;
                    }
                    break;

                case MSG_CTRL_SET_COLOR:
                    s0++;
                    arg0->cur_color = *s0++;
                    break;

                case MSG_CTRL_ITEM_NAME:
                    arg0->item_ret_ptr = s0;
                    s0++;
                    s0 = msg_get_item_name_ptr((*s0 != 0) ? *s0 : arg0->default_item_id);
                    break;

                case MSG_CTRL_ITEM_END:
                    s0 = arg0->item_ret_ptr + 2;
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
                arg0->status_flags |= 0x40;
            }
            s0++;
            if (arg0->status_flags & 0x40) {
                s2--;
            }
        if (s2 != 0) {
            goto next_char;
        }
        arg0->char_timer = arg0->char_speed;
        break;

    case MSG_STATE_WAIT_PAGE_KEY:
        if (((MsgTickGameState *)g_game_state)->pad_trig & 0x1000) {
            ((MsgTickGameState *)g_game_state)->pad_held = 0xFFFF;
            arg0->script_state = 1;
            arg0->text_start = s0;
            arg0->char_timer = 1 << s3;
            arg0->base_color = arg0->cur_color;
        } else {
            arg0->char_timer--;
            if (arg0->char_timer & (0x18 << s3)) {
                if (arg0->draw_flags & 0x400) {
                    msg_printf_large(0x6B, arg0->pos_y + 0x2A, 0, 3, "/", 0);
                } else {
                    msg_printf_large(0x99, arg0->pos_y + 0x1C, 0, 3, "/", 0);
                }
            }
        }
        break;

    case MSG_STATE_WAIT_PAGE_TIME:
        if (--arg0->char_timer == 0) {
            arg0->script_state = 1;
            arg0->text_start = s0;
            arg0->char_timer = arg0->char_speed << s3;
            arg0->base_color = arg0->cur_color;
        }
        break;

    case MSG_STATE_CHOICE_MENU:
        {
            u32 b = s0[1];
            if (((MsgTickGameState *)g_game_state)->sys_flags & 0x40) {
                msg_update_choice_menu(arg0, &k_msg_choice_info_en[b & 0xF], b, 1);
            } else {
                msg_update_choice_menu(arg0, &k_msg_choice_info_jp[b & 0xF], b, 0);
            }
        }
        break;

    case MSG_STATE_WAIT_END_KEY:
        if (((MsgTickGameState *)g_game_state)->pad_trig & 0x3000) {
            ((MsgTickGameState *)g_game_state)->pad_held = 0xFFFF;
            arg0->status_flags &= 0x7F;
            ((MsgTickGameState *)g_game_state)->pause_flags = arg0->saved_pause_flags;
            return;
        }
        break;

    case MSG_STATE_WAIT_END_TIME:
        if (--arg0->char_timer == 0) {
            arg0->status_flags &= 0x7F;
            if (((MsgTickGameState *)g_game_state)->pause_flags != 0) {
                ((MsgTickGameState *)g_game_state)->pause_flags = arg0->saved_pause_flags;
            }
            return;
        }
        break;
    }

done:
    arg0->text_cur = s0;
    font_draw_msg_body(arg0);
}

void msg_update_choice_menu(MsgChoiceWork *arg0, MenuDesc *arg1, s32 arg2, s32 arg3) {
    u32 x0;
    u32 x1;
    u32 y1;
    u32 count;
    u32 step;
    s32 sel;

    g_msg_choice_input_active = 1;
    count = arg1->count;
    step = arg1->step;
    x0 = arg1->x;
    x1 = arg0->custom_x;
    sel = arg0->status_flags & 0xF;
    y1 = arg0->custom_y;
    if (arg0->lock_timer != 0) {
        arg0->lock_timer--;
    }
    if (((MsgChoiceGameState *)g_game_state)->pad_trig & 0x1000) {
        if (arg0->lock_timer == 0) {
            ((MsgChoiceGameState *)g_game_state)->pad_held = 0xFFFF;
            arg0->status_flags &= 0x7F;
            ((MsgChoiceGameState *)g_game_state)->pause_flags = arg0->saved_pause_flags;
            if ((arg0->draw_flags & 0x2000) || (arg2 & 0x60)) {
                switch (arg0->status_flags & 0xF) {
                case MSG_CHOICE_YES:
                    if (arg2 & 0x20) {
                        return;
                    }
                    sndmgr_queue_sfx_3d(0x04060000, 0);
                    break;
                case MSG_CHOICE_NO:
                    sndmgr_queue_sfx_3d(0x04050000, 0);
                    break;
                default:
                    sndmgr_queue_sfx_3d(0x04060000, 0);
                    break;
                }
            }
            return;
        }
    } else {
        if (((MsgChoiceGameState *)g_game_state)->pad_trig & 0x800) {
            sndmgr_queue_sfx_3d(0x04040000, 0);
            if ((s32)count - 1 == sel) {
                sel = 0;
            } else {
                sel++;
            }
            arg0->blink_timer = 0;
        }
        if (((MsgChoiceGameState *)g_game_state)->pad_trig & 0x400) {
            sndmgr_queue_sfx_3d(0x04040000, 0);
            if (sel == 0) {
                sel = count - 1;
            } else {
                sel--;
            }
            arg0->blink_timer = 0;
        }
    }
    {
        s32 blink = (s8)(--arg0->blink_timer);
        s32 show;
        if (g_screen_overlay_mode == 0) {
            show = ((blink & 0x30) != 0);
        } else {
            show = ((blink & 0x18) != 0);
        }
        if (show) {
            if (arg2 & 0x80) {
                s32 a = (s32)step * sel - 0xE;
                msg_printf_large(x1 + a, y1, 0, 0, k_msg_choice_cursor_str, 0);
            } else {
                s32 a = (s32)step * sel - 0xE;
                msg_printf_large(x0 + a, arg0->pos_y + 0x10, 0, 0, k_msg_choice_cursor_str, 0);
            }
        }
    }
    {
        s32 base = arg1->base_idx * 2;
        u32 i;
        if (arg2 & 0x80) {
            for (i = 0; i < count; i++) {
                font_draw_encoded_str(x1 + i * step, y1, k_msg_choice_labels_text + k_msg_choice_labels_offsets[base + i * 2 + arg3], (arg3 << 14) | 3);
            }
        } else {
            for (i = 0; i < count; i++) {
                font_draw_encoded_str(x0 + i * step, arg0->pos_y + 0x10, k_msg_choice_labels_text + k_msg_choice_labels_offsets[base + i * 2 + arg3], (arg3 << 14) | 3);
            }
        }
    }
    arg0->status_flags = (arg0->status_flags & 0xF0) | sel;
}

void *msg_get_item_name_ptr(u8 arg0) {
    s32 flag = 0;
    if (arg0 < 100) {
        flag = g_stat_item_attr_tbl[arg0].examine_flag;
    }
    if (((MsgLangGameState *)g_game_state)->sys_flags & 0x40) {
        if (flag != 0 && bitflag_test(g_item_examined_flags, flag) != 0) {
            return &k_msg_item_names_en[k_msg_item_name_offsets_en[flag + 0x91]];
        }
        return &k_msg_item_names_en[k_msg_item_name_offsets_en[arg0]];
    }
    if (flag != 0 && bitflag_test(g_item_examined_flags, flag) != 0) {
        return &k_msg_item_names_jp[k_msg_item_name_offsets_jp[flag + 0x91]];
    }
    return &k_msg_item_names_jp[k_msg_item_name_offsets_jp[arg0]];
}
