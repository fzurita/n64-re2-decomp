/* Merged Pure-C TU: ovl01/game/ovl01_mod_064 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x1A40];
    u8 f1a40;
} S52f40;
typedef struct {
    u8 f0;
    u8 pad1[0x2D7];
    u8 f2D8;
    u8 f2D9;
    u8 pad2DA[4];
    u8 f2DE;
    u8 pad2DF[5];
    u8 buf[32];
} Kbd52ffc;
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
    u8 pad[6];
    s8 fE;
    s8 fF;
} Sub300;
typedef struct {
    u8 pad0[2];
    s8 f2;
    s8 f3;
    u8 pad1[0x2DA];
    s8 f2DE;
    u8 pad2[0x21];
    Sub300 f300;
    u8 pad3[0xF];
    s8 f31F;
} S53260;
typedef struct {
    u16 f0;
    u16 f2;
} S_c280;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
} GlobalC76B0;
typedef struct {
    u8 pad0[2];
    union {
        u16 xy;
        struct {
            s8 cx;
            s8 cy;
        } pos;
    } cursor;
    u8 pad4[0x2D1];
    s8 f2D5;
    u8 pad2D6[3];
    u8 f2D9;
    u8 f2DA;
    s8 f2DB;
    u8 pad2DC[2];
    u8 f2DE;
    u8 pad2DF[0x31];
    s16 f310;
    s16 f312;
    s16 f314;
    s16 f316;
    u8 f318;
    u8 f319;
    u8 pad31A[4];
    u8 f31E;
} WorkD940;
typedef struct {
    u8 pad0[0x20F5A];
    u8 f20F5A;
    s8 f20F5B;
} S_800c76b0;
typedef struct {
    u8 pad0[0x18538];
    u8 f18538;
} S_800c76b0_u2;
typedef struct {
    s32 f0;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s32 fC;
} Line537a4;
typedef struct {
    u8 pad0[0x52A0];
    Line537a4 lines[2][4];
} Work537a4;
typedef struct {
    u8 pad0[0x20F5B];
    u8 f20F5B;
} GlobalC76B0_u2;
typedef struct {
    u8 pad0[0x2DC];
    u8 f2DC;
} SubD940;
typedef struct {
    u8 col;                 /* 0x000 */
    u8 row;                 /* 0x001 */
    u8 pad02[2];            /* 0x002 */
    u8 chars[360];          /* 0x004 */
    u8 colors[360];         /* 0x16C */
    u8 pad2D4;              /* 0x2D4 */
    s8 f2D5;                /* 0x2D5 */
    u8 delay;               /* 0x2D6 */
    u8 color;               /* 0x2D7 */
    u8 pad2D8[0x20];        /* 0x2D8 */
    u8 *str_start;          /* 0x2F8 */
    u8 *str_ptr;            /* 0x2FC */
} WorkD940_u2;
typedef struct {
    u8 pad0[4];
    u8 f4[12][30];
    u8 f16c[12][30];
} S53c78;
typedef struct {
    s8 unk0;
    s8 unk1;
    u8 pad2[2];
    s8 unk4[0x168];
    s8 unk16C[0x16B];
    s8 unk2D7;
} S_8010d940;
typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
    u8 padC[3];
    s8 fF;
} Item53d7c;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[2];
    u8 arr1[360];
    u8 arr2[360];
    u8 pad2D4;
    u8 f2D5;
    u8 pad2D6;
    u8 f2D7;
    u8 pad2D8[0x48];
    s16 f320;
    s16 f322;
    u8 pad324[6];
    s16 f32A;
    u8 pad32C[3];
    s8 f32F;
    u8 pad330[0xF];
    s8 f33F;
    Item53d7c items[360];
} Obj53d7c;
typedef struct {
    u8 pad0[0x18200];
    s32 f18200;
    u8 pad18204[0x334];
    u8 f18538;
} GlobalC76B0_u7;
typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    void *f0C;
    u32 f10;
} Sprt20;
typedef struct {
    u32 f00;
    u32 f04;
    u32 f08;
    u8 f0C;
    u8 f0D;
    u8 f0E;
    u8 f0F;
} Entry16;
typedef struct {
    u8 pad_head[0x300];
    Entry16 entries[2];
    Entry16 cursor_entry;
    u8 pad_mid[0x1690];
    u8 sprt_pools[2][0x1C70];
} TermRenderWork;

extern S52f40 g_game_state_hi;
extern u8 g_screen_overlay_mode;
extern s32 g_pad_menu_mode_stack;
extern s32 k_pc_term_newline_str;
extern S_c280 k_pc_term_sprite_defs;
extern s32 g_pc_term_font_tex;

extern void fade_stop_channel(s32);
extern void task_sleep(s32);
extern void task_exit(void);
extern void task_suspend(s32);
extern void task_resume(s32);
extern void pc_rpd_door_lock_task(void);
extern void pc_rodem_registry_task(void);
extern void pad_ctrl_set_repeat_config(s32, s32);
extern void camutil_byte_copy(void *, void *, s32);
extern void prim_reset_rdp_cache(void);
extern s32 camutil_bswap32(u32);
extern s32 prim_draw_sprt(s32, void *, s32, s32);
s32 pc_term_update_kbd_cursor(void);
s32 pc_term_step_border_anim(s32 arg0, s32 arg1, u32 arg2, u32 arg3);
s32 pc_term_key_code_to_ascii(u8 arg0);
s32 pc_term_print_stream(s32 arg0, u8 *arg1, s32 *arg2);
s32 pc_term_put_char_at_cursor(s32 arg0);
void pc_term_scroll_text_up(void);
s32 pc_term_render_delay_spin(void);

void pc_term_main_loop(void) {
    task_suspend(0);
    fade_stop_channel(0);
    g_pad_menu_mode_stack = (g_pad_menu_mode_stack << 1) | 1;
    while (1) {
        switch (g_game_state_hi.f1a40 & 3) {
        case 0:
            pc_rpd_door_lock_task();
            break;
        case 1:
            pc_rodem_registry_task();
            break;
        default:
            goto done;
        }
        task_sleep(1);
    }
done:
    g_pad_menu_mode_stack <<= 1;
    task_resume(0);
    g_screen_overlay_mode = 2;
    task_exit();
}

s32 pc_term_read_input_line(u32 arg0, u32 arg1) {
    extern Kbd52ffc *g_pc_term_work_ptr;

    s32 sp10 = 0;
    Kbd52ffc *kbd = g_pc_term_work_ptr;

    if (pc_term_update_kbd_cursor() != 0) {
        kbd->f2DE = 1;
        if (kbd->f2D9 == 1) {
            kbd->f2D8 = 0;
            goto submit;
        }
        if (arg0 == 0) {
            switch (arg1) {
                case 0:
                    kbd->buf[kbd->f2D8] = kbd->f2D9;
                    if (kbd->f2D9 == 26) {
                        kbd->f2D8 = 1;
                        pc_term_put_char_at_cursor('Y');
                        goto submit;
                    } else if (kbd->f2D9 == 15) {
                        kbd->f2D8 = 1;
                        pc_term_put_char_at_cursor('N');
                        goto submit;
                    }
                    return 0;
                case 1:
                    kbd->buf[kbd->f2D8] = kbd->f2D9;
                    if (kbd->f2D9 == 2) {
                        kbd->f2D8 = 1;
                        pc_term_put_char_at_cursor('A');
                        goto submit;
                    } else if (kbd->f2D9 == 3) {
                        kbd->f2D8 = 1;
                        pc_term_put_char_at_cursor('B');
                        goto submit;
                    } else if (kbd->f2D9 == 4) {
                        kbd->f2D8 = 1;
                        pc_term_put_char_at_cursor('C');
                        goto submit;
                    } else if (kbd->f2D9 == 5) {
                        kbd->f2D8 = 1;
                        pc_term_put_char_at_cursor('D');
                        goto submit;
                    }
                    return 0;
                case 2:
                    kbd->f2D8 = 1;
                    goto submit;
                default:
                    return 0;
            }
        } else {
            switch (kbd->f2D9) {
                case 28:
                submit:
                    pc_term_print_stream(0, &k_pc_term_newline_str, &sp10);
                    {
                        u32 i;
                        for (i = 0; i < kbd->f2D8; i++) {
                            kbd->buf[i] = pc_term_key_code_to_ascii(kbd->buf[i]);
                        }
                        kbd->buf[i] = 0;
                        kbd->f2D8 = 0;
                    }
                    return 1;
                case 29:
                    if (kbd->f2D8 != 0) {
                        kbd->f0--;
                        kbd->f2D8--;
                        pc_term_put_char_at_cursor(' ');
                    }
                    break;
                default:
                    if (kbd->f2D8 < arg0) {
                        if (arg1 != 0) {
                            pc_term_put_char_at_cursor('*');
                        } else {
                            pc_term_put_char_at_cursor((u8)pc_term_key_code_to_ascii(kbd->f2D9));
                        }
                        kbd->buf[kbd->f2D8] = kbd->f2D9;
                        kbd->f0++;
                        kbd->f2D8++;
                    }
                    break;
            }
        }
    }
    return 0;
}

void pc_term_set_keyboard_box(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern S53260 *g_pc_term_work_ptr;

    S53260 *p = g_pc_term_work_ptr;
    Sub300 *q = &p->f300;
    u16 v2;

    q->fE = arg3;
    q->fF = arg0;
    p->f300.f0 = k_pc_term_sprite_defs.f0 + 0x30;
    v2 = k_pc_term_sprite_defs.f2;
    do {
        q->f4 = arg1;
        q->f6 = arg2;
    } while (0);
    q->f2 = v2 + 0x8E;
    p->f31F = arg0;
    p->f2 = 1;
    p->f3 = 0;
    p->f2DE = 0;
}

s32 pc_term_update_kbd_cursor(void) {
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern GlobalC76B0 g_game_state;
    extern WorkD940 *g_pc_term_work_ptr;

    WorkD940 *w = g_pc_term_work_ptr;
    s32 moved = 0;

    pad_ctrl_set_repeat_config(0xF000, 0xA02);

    if (g_game_state.f19A3C < 0) {
        if (g_game_state.f1825C & 0x1000) {
            w->cursor.pos.cy--;
            moved = 1;
            if (w->cursor.xy == 0x901) {
                w->cursor.pos.cy = 0;
            }
            if (w->cursor.pos.cy < 0) {
                w->cursor.pos.cy = 2;
            }
        }
        if (g_game_state.f1825C & 0x4000) {
            moved = 1;
            w->cursor.pos.cy++;
            if (w->cursor.pos.cy >= 3) {
                w->cursor.pos.cy = 0;
            }
        }
        if (g_game_state.f1825C & 0x8000) {
            w->cursor.pos.cx--;
            moved = 1;
            if (w->cursor.pos.cx < 0) {
                w->cursor.pos.cx = 9;
            }
        }
        if (g_game_state.f1825C & 0x2000) {
            moved = 1;
            w->cursor.pos.cx++;
            if (w->cursor.pos.cx >= 10) {
                w->cursor.pos.cx = 0;
            }
        }
        if (moved != 0) {
            sndmgr_queue_sfx_3d(0x02100000, 0);
        }
    }

    w->f2DA += w->f2DB;
    if (w->f2DA == 0x60 || w->f2DA == 0x40) {
        w->f2DB *= -1;
    }

    w->f31E = w->f2DA;
    w->f314 = 0x18;
    w->f310 = w->cursor.pos.cx * 0x18 + 0x34;
    w->f312 = w->cursor.pos.cy * 0x18 + 0x9A;
    w->f318 = w->cursor.pos.cx * 0x18 + 4;
    w->f319 = w->cursor.pos.cy * 0x18 + 0x2A - w->f2DE;
    w->f316 = 0x17 - w->f2DE;
    if (w->cursor.pos.cx == 9 && w->cursor.pos.cy > 0) {
        w->f312 = 0xB2;
        w->f319 = 0x42 - w->f2DE;
        w->f316 = 0x2F - w->f2DE;
    }
    w->f2DE = 0;

    if (g_game_state.f18268 & 0x1000) {
        sndmgr_queue_sfx_3d(0x02090000, 0);
        w->f2D9 = w->cursor.pos.cx + w->cursor.pos.cy * 10;
        if (w->f2D9 == 9) {
            w->f2D9 = 0x1E;
        }
        if (w->f2D9 < 9) {
            w->f2D9++;
        }
        if (w->f2D9 == 0x13) {
            w->f2D9 = 0x1D;
        }
        if (w->f2D9 >= 0x14) {
            w->f2D9--;
        }
        w->f2D5 = 0x10;
    } else {
        w->f2D9 = 0;
    }

    if (g_game_state.f18268 & 0x2000) {
        w->f2D9 = 1;
    }
    return w->f2D9;
}

s32 pc_term_update_window_anim(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern S_800c76b0 g_game_state;

    switch (g_game_state.f20F5A) {
    case 1:
        sndmgr_queue_sfx_3d(0x02060000, 0);
    case 5:
        g_game_state.f20F5B = 0;
        g_game_state.f20F5A = 5;
        if (pc_term_step_border_anim(0x30, 0x8E, 0xF7, 0x57) != 0) {
            return 1;
        }
        pc_term_set_keyboard_box(1, 0xF7, 0x57, 0x80);
        break;
    case 2:
        sndmgr_queue_sfx_3d(0x02070000, 0);
    case 6:
        pc_term_set_keyboard_box(0, 0, 0, 0x80);
        g_game_state.f20F5B = 1;
        g_game_state.f20F5A = 6;
        if (pc_term_step_border_anim(0x30, 0x8E, 0xF7, 0x57) != 0) {
            return 1;
        }
        break;
    case 3:
        sndmgr_queue_sfx_3d(0x02060000, 0);
    case 7:
        g_game_state.f20F5B = 0;
        g_game_state.f20F5A = 7;
        if (pc_term_step_border_anim(0x10, 0x15, 0xF0, 0x78) != 0) {
            return 1;
        }
        break;
    case 4:
        sndmgr_queue_sfx_3d(0x02070000, 0);
    case 8:
        g_game_state.f20F5B = 1;
        g_game_state.f20F5A = 8;
        if (pc_term_step_border_anim(0x10, 0x15, 0xF0, 0x78) != 0) {
            return 1;
        }
        break;
    }
    g_game_state.f20F5A = 0;
    return 0;
}

void pc_term_set_border_lines(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern S_800c76b0_u2 g_game_state;
    extern Work537a4 *g_pc_term_work_ptr;

    Line537a4 *p = g_pc_term_work_ptr->lines[g_game_state.f18538];
    s32 val = -0x100;
    s32 i;

    for (i = 3; i >= 0; i--) {
        p[i].f0 = val;
    }
    p[0].x0 = arg0;
    p[0].x1 = arg2;
    p[1].x0 = arg0;
    p[1].x1 = arg2;
    p[2].x0 = arg0;
    p[2].x1 = arg0;
    p[3].x0 = arg2;
    p[3].x1 = arg2;
    p[0].y0 = arg1;
    p[0].y1 = arg1;
    p[1].y0 = arg3;
    p[1].y1 = arg3;
    p[2].y0 = arg1;
    p[2].y1 = arg3;
    p[3].y0 = arg1;
    p[3].y1 = arg3;
    for (i = 3; i >= 0; i--) {
    }
}

s32 pc_term_step_border_anim(s32 arg0, s32 arg1, u32 arg2, u32 arg3) {
    extern GlobalC76B0_u2 g_game_state;
    extern SubD940 *g_pc_term_work_ptr;

    SubD940 *s = g_pc_term_work_ptr;

    switch (g_game_state.f20F5B) {
    case 0:
        if (s->f2DC < 13U) {
            pc_term_set_border_lines(arg0, arg1, arg0 + s->f2DC * (arg2 / 12U), arg1 + s->f2DC * (arg3 / 12U));
            s->f2DC++;
            return 1;
        }
        s->f2DC = 0;
        g_game_state.f20F5B = 0;
        return 0;
    case 1:
        if (s->f2DC >= 13U) {
            s->f2DC = 0;
            g_game_state.f20F5B = 0;
            return 0;
        }
        pc_term_set_border_lines(arg0, arg1, (arg0 + arg2) - ((u32)(s->f2DC * arg2) / 12U), (arg1 + arg3) - ((u32)(s->f2DC * arg3) / 12U));
        s->f2DC++;
        return 1;
    }
}

s32 pc_term_key_code_to_ascii(u8 arg0) {
    return arg0 + 0x3F;
}

s32 pc_term_print_stream(s32 arg0, u8 *arg1, s32 *arg2) {
    extern void sndmgr_queue_sfx_3d(u32, s32);

    extern WorkD940_u2 *g_pc_term_work_ptr;

    WorkD940_u2 *w = g_pc_term_work_ptr;
    u8 printed;

    if (*arg2 != 0) {
        return 0;
    }

    if (w->str_start != arg1) {
        w->str_start = arg1;
        w->str_ptr = arg1;
        w->delay = 1;
    }

    w->delay--;
    if (w->delay != 0) {
        return 0;
    }

    w->delay = arg0;
    printed = 0;
    while (*w->str_ptr != 0) {
        switch (*w->str_ptr) {
            case ']':
                w->col = 0;
                w->row++;
                break;
            case '[':
                w->delay = (*++w->str_ptr - '0') * 100;
                w->delay += (*++w->str_ptr - '0') * 10;
                w->delay += *++w->str_ptr - '0';
                w->str_ptr++;
                return 0;
            case '^':
                w->str_ptr++;
                {
                    u8 n = (*w->str_ptr - '0') * 10;
                    w->str_ptr++;
                    n += *w->str_ptr - '0';
                    w->col -= n;
                }
                break;
            case '|':
                w->str_ptr++;
                w->color = *w->str_ptr - '0';
                break;
            default:
                printed = 1;
                {
                    s32 off = w->row * 30 + 4;
                    ((u8 *)w + off)[w->col] = *w->str_ptr;
                    off = w->row * 30 + 0x16C;
                    ((u8 *)w + off)[w->col] = w->color;
                }
                w->f2D5 = 0x10;
                w->col++;
                break;
        }
        if (w->col >= 30) {
            w->col = 0;
            w->row++;
        }
        if (w->row >= 12) {
            w->row--;
            pc_term_scroll_text_up();
        }
        sndmgr_queue_sfx_3d(0x02100000, 0);
        w->str_ptr++;
        if (arg0 != 0 && printed != 0) {
            return 0;
        }
    }

    w->str_start = 0;
    *arg2 = 1;
    return 1;
}

s32 pc_term_put_char_at_cursor(s32 arg0) {
    extern s32 g_pc_term_work_ptr;

    s32 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(g_pc_term_work_ptr) + (1))) * 0x1E;
    (*(s8 *)((s8 *)((g_pc_term_work_ptr + ((*(u8 *)(g_pc_term_work_ptr)) + temp_v0))) + (4))) = (s8) arg0;
    return temp_v0;
}

void pc_term_scroll_text_up(void) {
    extern S53c78 *g_pc_term_work_ptr;

    u32 i;
    S53c78 *p = g_pc_term_work_ptr;

    for (i = 0; i < 11U; i++) {
        camutil_byte_copy(p->f4[i], p->f4[i + 1], 30);
        camutil_byte_copy(p->f16c[i], p->f16c[i + 1], 30);
    }
    for (i = 0; i < 30U; i++) {
        p->f4[11][i] = 0x20;
        p->f16c[11][i] = 0;
    }
}

void pc_term_clear_screen_buf(void) {
    extern S_8010d940 *g_pc_term_work_ptr;

    S_8010d940 *p;
    s8 *var_a0;
    s8 *var_v1;
    u32 var_a1;

    p = g_pc_term_work_ptr;
    var_a0 = p->unk4;
    var_v1 = p->unk16C;
    for (var_a1 = 0; var_a1 < 0x168U; var_a1++) {
        *var_a0++ = 0x20;
        *var_v1++ = 0;
    }
    p->unk2D7 = 0;
    p->unk1 = 0;
    p->unk0 = 0;
}

void pc_term_build_glyph_entries(s32 arg0) {
    extern Obj53d7c *g_pc_term_work_ptr;

    Obj53d7c *s;
    Item53d7c *cur;
    Item53d7c *it;
    Item53d7c *end;
    u8 *p1;
    u8 *p2;
    u32 x;

    prim_reset_rdp_cache();
    s = g_pc_term_work_ptr;
    p1 = s->arr1;
    p2 = s->arr2;
    it = s->items;
    end = &s->items[360];
    cur = s->items;
    do {
        u32 ch, r, t;
        it++;
        x = *p1++ - 0x20;
        ch = (u16)x;
        cur->f4 = 0x8000A;
        r = ch >> 5;
        t = r * 5;
        do { t <<= 9; } while (0);
        x = t | ((ch & 0x1F) * 8);
        cur->f8 = camutil_bswap32(x & 0xFEF8) + ((*p2++) << 5);
        cur->fF = arg0;
        cur++;
    } while (it < end);
    x = s->f0 * 8 + 16; s->f320 = x;
    s->f322 = s->f1 * 10 + 21;
    s->f2D5 = (s->f2D5 + 1) & 0x1F;
    s->f32A = s->f2D7;
    if (arg0 != 0) {
        s->f32F = s->f2D5 & 0x10;
    } else {
        s->f32F = 0;
    }
    s->f33F = arg0;
}

void pc_term_render_sprites(s32 arg0) {
    extern GlobalC76B0_u7 g_game_state;
    extern TermRenderWork *g_pc_term_work_ptr;

    Sprt20 saved;
    TermRenderWork *base;
    Sprt20 *dst;
    Entry16 *src;
    Entry16 *end;
    Entry16 *mid;

    prim_reset_rdp_cache();
    base = g_pc_term_work_ptr;
    dst = (Sprt20 *)base->sprt_pools[g_game_state.f18538];
    src = base->entries;
    end = src + arg0;
    mid = &base->cursor_entry;
    do {
        if (src->f0F != 0) {
            u32 d = src->f0D << 24;
            u8 c = src->f0E;
            u32 t = c + 0x64000000U;
            dst->f00 = d + t + (c << 8) + (c << 16);
            dst->f04 = src->f00;
            dst->f10 = src->f04;
            dst->f08 = src->f08;
            if (src->f0D != 0) {
                *((u8 *)dst + 3) = 2;
            } else {
                *((u8 *)dst + 3) = 0;
            }
            dst->f0C = &g_pc_term_font_tex;
            if (src == mid) {
                saved = *dst;
            } else {
                g_game_state.f18200 = prim_draw_sprt(g_game_state.f18200, dst, 0, 0);
            }
            dst++;
        }
        src++;
    } while (src < end);
    if (base->cursor_entry.f0F != 0) {
        g_game_state.f18200 = prim_draw_sprt(g_game_state.f18200, &saved, 0, 0);
    }
    pc_term_render_delay_spin();
}

void pc_term_unpack_sprite_entry(void *arg0, void *arg1) {
    (*(s32 *)(arg0)) = (s32) (*(s32 *)(arg1));
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg1) + (4)));
    (*(s32 *)((s8 *)(arg0) + (8))) = (s32) ((*(s32 *)((s8 *)(arg1) + (8))) + (*(u16 *)((s8 *)(arg1) + (0xA))));
    (*(s32 *)((s8 *)(arg0) + (0xC))) = (s32) (((*(u8 *)((s8 *)(arg1) + (0xC))) << 0x18) + ((*(u8 *)((s8 *)(arg1) + (0xD))) << 0x10) + ((*(u8 *)((s8 *)(arg1) + (0xE))) << 8) + (*(u8 *)((s8 *)(arg1) + (0xF))));
}

s32 pc_term_render_delay_spin(void) {
    s32 var_v0;

    var_v0 = 8;
    do {
        var_v0 -= 1;
    } while (var_v0 != 0);
}
