/* Merged Pure-C TU: ovl01/game/ovl01_mod_057 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0xD008];
    u8 *f_D008;
} S_800fe288;
typedef struct {
    u8 pad0[0x3C];
    u8 *f3C;
} StagePtr;
typedef struct {
    u8 pad0[0x1827C];
    StagePtr *f1827C;
    u8 pad18280[0x17BC];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
} GlobalC76B0;
typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
    u8 fD00D;
    u8 fD00E;
    u8 padD00F[5];
    u8 *fD014;
    u8 padD018[0xC];
    u16 fD024;
    u16 fD026;
    u16 fD028;
    u8 padD02A[2];
    u32 fD02C;
    s32 fD030;
} GlobalFE288;
typedef struct {
    u8 a[0x2800];
    u8 b[0xA000];
    u8 *p0;
    u8 *p1;
    u8 buf[0x800];
    u8 *p2;
    u8 flags;
} Work4afbc;
typedef struct {
    u8 pad00[0xD00C];
    u8 fD00C;
    u8 fD00D;
    u8 fD00E;
    u8 fD00F;
    u8 fD010;
    s8 fD011;
    u8 fD012;
    u8 fD013;
    u8 *fD014;
    u8 *fD018;
    u8 *fD01C;
    u8 padD020[6];
    u16 fD026;
    u16 fD028;
    u8 fD02A;
    u8 padD02B;
    u32 fD02C;
    u32 fD030;
} MsgWork;
typedef struct {
    u8 pad00[0x18264];
    u32 f18264;
    u32 f18268;
    u8 pad1826C[0x17D0];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    u32 f19A5C;
    u32 f19A60;
} GlobalC76B0_u3;
typedef struct {
    u8 f00[6];
} ChoiceInfo;
typedef struct {
    u8 pad0[0xD00C];
    u8 f_D00C;
    u8 pad1[4];
    u8 f_D011;
    u8 pad2[0xE];
    u16 f_D020;
    u16 f_D022;
    u8 pad3[2];
    u16 f_D026;
    u16 f_D028;
    s8 f_D02A;
    u8 pad4;
    s32 f_D02C;
} MenuCtx;
typedef struct {
    u8 count;
    u8 x;
    u8 step;
    u8 pad3;
    u16 base_idx;
} MenuDesc;
typedef struct {
    u8 pad0[0x18264];
    s32 f_18264;
    s32 f_18268;
    u8 pad1[0x19A60 - 0x1826C];
    s32 f_19A60;
} S_800c76b0;
typedef struct { u8 pad0[0x19A3C]; u32 f19A3C; } S_800c76b0_u5;
typedef struct { u8 f0; u8 f1; u8 pad[6]; } Entry_ffa8;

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
extern Entry_ffa8 g_stat_item_attr_tbl[];

extern s16 camutil_bswap16(s16);
extern void font_flush_printf_queue(Work4afbc *);
extern void font_clear_printf_queue(void);
void font_draw_msg_body(MsgWork *);
extern void font_draw_encoded_str(s32, s32, u8 *, s32);
extern void sndmgr_queue_sfx_3d(s32, s32);
extern s32 bitflag_test(void *, s32);
s32 msg_vprintf_queue(s32 arg0, s32 arg1, s32 arg2, u32 *arg3);
void msg_tick_script(MsgWork *arg0);
void msg_update_choice_menu(MenuCtx *arg0, MenuDesc *arg1, s32 arg2, s32 arg3);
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
    extern S_800fe288 g_msg_work;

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
    out = g_msg_work.f_D008;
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
            a2v = (s32)fmt;
            arg_cnt++;
            ap++;
            fmt = (u8 *)a2v + 1;
            c = ((u8 *)a2v)[1];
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
    start = g_msg_work.f_D008;
    g_msg_work.f_D008 = (u8 *)(((u32)(out + 1) >> 1) << 1);
    return (s32)(out - start) - 7;
}

s32 msg_open_dialogue(u32 arg0, u16 arg1, s32 arg2, s32 arg3) {
    extern GlobalC76B0 g_game_state;
    extern GlobalFE288 g_msg_work;

    GlobalFE288 *fe = &g_msg_work;
    GlobalC76B0 *g = &g_game_state;

    if (fe->fD00C & 0x80) {
        return -1;
    }

    fe->fD030 = arg3;
    fe->fD00C = 0x80;
    fe->fD00D = 0;
    fe->fD028 = 3;
    g->f19A5C |= 0x40;
    fe->fD02C = g->f19A60;

    switch (arg1 & 0x300) {
    case 0x100:
        fe->fD024 = 0x22;
        fe->fD026 = 0xB9;
        fe->fD00E = 0x80;
        fe->fD028 = 0x2003;
        if (g->f19A3C & 0x40) {
            fe->fD028 = 0x6003;
            fe->fD014 = k_msg_sys_text_en + k_msg_sys_offsets_en[arg2];
        } else {
            fe->fD014 = k_msg_sys_text_jp + k_msg_sys_offsets_jp[arg2];
        }
        break;
    case 0x200:
        fe->fD024 = 0x22;
        fe->fD026 = 0xBA;
        fe->fD00E = 0x80;
        fe->fD028 = 0x403;
        if (g->f19A3C & 0x40) {
            fe->fD028 = 0x4403;
            fe->fD014 = k_msg_common_text_en + k_msg_common_offsets_en[arg2];
        } else {
            fe->fD014 = k_msg_common_text_jp + k_msg_common_offsets_jp[arg2];
        }
        break;
    case 0x300:
        fe->fD024 = 0x22;
        fe->fD026 = 0xB9;
        fe->fD028 = 0x803;
        fe->fD00E = 0x80;
        if (arg1 & 1) {
            fe->fD028 = 0x4803;
        }
        if (g->f19A3C & 0x40) {
            fe->fD028 |= 0x4000;
            fe->fD014 = g->f1827C->f3C;
        } else {
            fe->fD014 = g->f1827C->f3C;
        }
        goto do_sub;
    default:
        fe->fD026 = arg0 >> 16;
        fe->fD00E = (arg1 & 0x8000) >> 8;
        fe->fD024 = arg0;
        fe->fD028 = arg1;
        switch (arg1 & 0xC00) {
        case 0:
            if (g_game_state.f19A3C & 0x40) {
                fe->fD028 = arg1 | 0x4000;
                fe->fD014 = k_msg_sys_text_en + k_msg_sys_offsets_en[arg2];
            } else {
                fe->fD014 = k_msg_sys_text_jp + k_msg_sys_offsets_jp[arg2];
            }
            break;
        case 0x400:
            if (g_game_state.f19A3C & 0x40) {
                fe->fD028 = arg1 | 0x4000;
                fe->fD014 = k_msg_common_text_en + k_msg_common_offsets_en[arg2];
            } else {
                fe->fD014 = k_msg_common_text_jp + k_msg_common_offsets_jp[arg2];
            }
            break;
        case 0x800:
            if (g_game_state.f19A3C & 0x40) {
                fe->fD028 = arg1 | 0x4000;
            }
            do {
                fe->fD014 = g->f1827C->f3C;
            } while (0);
do_sub:
            {
                u32 off = (u32)arg2 * 2;
                u32 base = (u32)fe->fD014;
                fe->fD014 += camutil_bswap16(*(s16 *)(base + off));
            }
            break;
        case 0xC00:
            fe->fD014 = (u8 *)arg2;
            break;
        }
        break;
    }

    return 0;
}

void msg_update_all(void) {
    extern Work4afbc g_msg_work;

    Work4afbc *w = &g_msg_work;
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
    extern GlobalC76B0_u3 g_game_state;

    u8 *s0 = arg0->fD018;
    s32 s3 = (g_screen_overlay_mode == 0);
    s32 s2;

    switch (arg0->fD00D) {
    case 0:
        arg0->fD00D = 1;
        arg0->fD010 = arg0->fD011 = 1 << s3;
        arg0->fD012 = 0;
        arg0->fD013 = 0;
        s0 = arg0->fD014;
        g_game_state.f19A5C &= ~0x40;
        g_game_state.f19A60 |= arg0->fD030;

    case 1:
        s2 = 1;
        arg0->fD011--;
        if (arg0->fD00E != 0 && (g_game_state.f18264 & 0x3000)) {
            arg0->fD011 -= 3;
            if (arg0->fD011 > 0) {
                break;
            }
            switch (arg0->fD010) {
            case 0:
            case 1:
                s2 = 4;
                break;
            case 2:
                s2 = 2;
                break;
            case 3:
                s2 = 2;
                break;
            default:
                s2 = 1;
                break;
            }
        }
        if (arg0->fD011 > 0) {
            break;
        }
    next_char:
        while ((u8)(*s0 - 1) >= 0xED) {
                switch (*s0) {
                case 0xFE:
                    s0++;
                    if (*s0 != 0) {
                        arg0->fD00D = 6;
                        arg0->fD011 = (*s0) << s3;
                        goto done;
                    }
                    arg0->fD00D = 5;
                    goto done;

                case 0xFD:
                    s0++;
                    if (*s0 != 0) {
                        arg0->fD00D = 3;
                        arg0->fD011 = (*s0) << s3;
                    } else {
                        arg0->fD00D = 2;
                    }
                    s0++;
                    goto done;

                case 0xFB:
                    arg0->fD00D = 4;
                    arg0->fD02A = 8 << s3;
                    goto done;

                case 0xFA:
                    {
                        u8 v;
                        s0++;
                        v = *s0;
                        if (v == 0) {
                            s0++;
                            while (*s0 != 0xFA) {
                                switch (*s0) {
                                case 0xEE:
                                case 0xEF:
                                case 0xF0:
                                case 0xF8:
                                case 0xF9:
                                    s0++;
                                    break;
                                }
                                s0++;
                            }
                            s0++;
                            v = *s0;
                        }
                        if (v >= 2) {
                            arg0->fD010 = (*s0 >> 1) << s3;
                        } else {
                            arg0->fD010 = 1 << s3;
                        }
                        s0++;
                    }
                    break;

                case 0xF9:
                    s0++;
                    arg0->fD013 = *s0++;
                    break;

                case 0xF8:
                    arg0->fD01C = s0;
                    s0++;
                    s0 = msg_get_item_name_ptr((*s0 != 0) ? *s0 : arg0->fD00F);
                    break;

                case 0xF7:
                    s0 = arg0->fD01C + 2;
                    break;

                case 0xF5:
                case 0xFC:
                case 0x00:
                    s0++;
                    break;

                case 0xEE:
                case 0xEF:
                case 0xF0:
                    s0++;
                    goto after_ctrl;
                }
            }
        after_ctrl:
            if (*s0 != 0) {
                arg0->fD00C |= 0x40;
            }
            s0++;
            if (arg0->fD00C & 0x40) {
                s2--;
            }
        if (s2 != 0) {
            goto next_char;
        }
        arg0->fD011 = arg0->fD010;
        break;

    case 2:
        if (g_game_state.f18268 & 0x1000) {
            g_game_state.f18264 = 0xFFFF;
            arg0->fD00D = 1;
            arg0->fD014 = s0;
            arg0->fD011 = 1 << s3;
            arg0->fD012 = arg0->fD013;
        } else {
            arg0->fD011--;
            if (arg0->fD011 & (0x18 << s3)) {
                if (arg0->fD028 & 0x400) {
                    msg_printf_large(0x6B, arg0->fD026 + 0x2A, 0, 3, "/", 0);
                } else {
                    msg_printf_large(0x99, arg0->fD026 + 0x1C, 0, 3, "/", 0);
                }
            }
        }
        break;

    case 3:
        if (--arg0->fD011 == 0) {
            arg0->fD00D = 1;
            arg0->fD014 = s0;
            arg0->fD011 = arg0->fD010 << s3;
            arg0->fD012 = arg0->fD013;
        }
        break;

    case 4:
        {
            u32 b = s0[1];
            if (g_game_state.f19A3C & 0x40) {
                msg_update_choice_menu(arg0, &k_msg_choice_info_en[b & 0xF], b, 1);
            } else {
                msg_update_choice_menu(arg0, &k_msg_choice_info_jp[b & 0xF], b, 0);
            }
        }
        break;

    case 5:
        if (g_game_state.f18268 & 0x3000) {
            g_game_state.f18264 = 0xFFFF;
            arg0->fD00C &= 0x7F;
            g_game_state.f19A60 = arg0->fD02C;
            return;
        }
        break;

    case 6:
        if (--arg0->fD011 == 0) {
            arg0->fD00C &= 0x7F;
            if (g_game_state.f19A60 != 0) {
                g_game_state.f19A60 = arg0->fD02C;
            }
            return;
        }
        break;
    }

done:
    arg0->fD018 = s0;
    font_draw_msg_body(arg0);
}

void msg_update_choice_menu(MenuCtx *arg0, MenuDesc *arg1, s32 arg2, s32 arg3) {
    extern S_800c76b0 g_game_state;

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
    x1 = arg0->f_D020;
    sel = arg0->f_D00C & 0xF;
    y1 = arg0->f_D022;
    if (arg0->f_D02A != 0) {
        arg0->f_D02A--;
    }
    if (g_game_state.f_18268 & 0x1000) {
        if (arg0->f_D02A == 0) {
            g_game_state.f_18264 = 0xFFFF;
            arg0->f_D00C &= 0x7F;
            g_game_state.f_19A60 = arg0->f_D02C;
            if ((arg0->f_D028 & 0x2000) || (arg2 & 0x60)) {
                switch (arg0->f_D00C & 0xF) {
                case 0:
                    if (arg2 & 0x20) {
                        return;
                    }
                    sndmgr_queue_sfx_3d(0x04060000, 0);
                    break;
                case 1:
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
        if (g_game_state.f_18268 & 0x800) {
            sndmgr_queue_sfx_3d(0x04040000, 0);
            if ((s32)count - 1 == sel) {
                sel = 0;
            } else {
                sel++;
            }
            arg0->f_D011 = 0;
        }
        if (g_game_state.f_18268 & 0x400) {
            sndmgr_queue_sfx_3d(0x04040000, 0);
            if (sel == 0) {
                sel = count - 1;
            } else {
                sel--;
            }
            arg0->f_D011 = 0;
        }
    }
    {
        s32 blink = (s8)(--arg0->f_D011);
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
                msg_printf_large(x0 + a, arg0->f_D026 + 0x10, 0, 0, k_msg_choice_cursor_str, 0);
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
                font_draw_encoded_str(x0 + i * step, arg0->f_D026 + 0x10, k_msg_choice_labels_text + k_msg_choice_labels_offsets[base + i * 2 + arg3], (arg3 << 14) | 3);
            }
        }
    }
    arg0->f_D00C = (arg0->f_D00C & 0xF0) | sel;
}

void *msg_get_item_name_ptr(u8 arg0) {
    extern S_800c76b0_u5 g_game_state;

    s32 flag = 0;
    if (arg0 < 100) {
        flag = g_stat_item_attr_tbl[arg0].f1;
    }
    if (g_game_state.f19A3C & 0x40) {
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
