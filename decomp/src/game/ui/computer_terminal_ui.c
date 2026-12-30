/* game/ui/computer_terminal_ui.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

#define PC_TERM_KBD_BOX_OFS_X        0x30
#define PC_TERM_KBD_BOX_OFS_Y        0x8E
#define PC_TERM_KBD_BOX_W            0xF7
#define PC_TERM_KBD_BOX_H            0x57
#define PC_TERM_KBD_BOX_BRIGHTNESS   0x80
#define PC_TERM_TEXT_WIN_X           0x10
#define PC_TERM_TEXT_WIN_Y           0x15
#define PC_TERM_TEXT_WIN_W           0xF0
#define PC_TERM_TEXT_WIN_H           0x78

#define PC_TERM_PAD_REPEAT_MASK      0xF000
#define PC_TERM_PAD_REPEAT_RATE      0x0A02
#define PC_TERM_PAD_UP               0x1000
#define PC_TERM_PAD_RIGHT            0x2000
#define PC_TERM_PAD_DOWN             0x4000
#define PC_TERM_PAD_LEFT             0x8000
#define PC_TERM_PAD_CONFIRM          0x1000
#define PC_TERM_PAD_CANCEL           0x2000

#define PC_TERM_SFX_OPEN             0x02060000
#define PC_TERM_SFX_CLOSE            0x02070000
#define PC_TERM_SFX_SELECT           0x02090000
#define PC_TERM_SFX_CURSOR           0x02100000

#define PC_TERM_CURSOR_ENTER_POS_XY  RE2_BE2(0x0901)
#define PC_TERM_PULSE_MIN            0x40
#define PC_TERM_PULSE_MAX            0x60
#define PC_TERM_KEY_CELL_STEP        0x18
#define PC_TERM_KEY_BASE_X           0x34
#define PC_TERM_KEY_BASE_Y           0x9A
#define PC_TERM_KEY_BASE_U           4
#define PC_TERM_KEY_BASE_V           0x2A
#define PC_TERM_KEY_CELL_H           0x17
#define PC_TERM_KEY_ENTER_Y          0xB2
#define PC_TERM_KEY_ENTER_V          0x42
#define PC_TERM_KEY_ENTER_H          0x2F
#define PC_TERM_KEY_RAW_SPACE        0x1E
#define PC_TERM_KEY_RAW_BS_SLOT      0x13
#define PC_TERM_KEY_RAW_BS_MAPPED    0x1D
#define PC_TERM_KEY_RAW_SHIFT_MIN    0x14
#define PC_TERM_BLINK_RESET_TICKS    0x10
#define PC_TERM_BLINK_VISIBLE_BIT    0x10

#define PC_TERM_BORDER_LINE_CMD      (-0x100)
#define PC_TERM_ASCII_KEY_OFFSET     0x3F
#define PC_TERM_ASCII_SPACE          0x20
#define PC_TERM_GRID_COLS            30
#define PC_TERM_GRID_COLS_U          30U
#define PC_TERM_GRID_ROWS            12
#define PC_TERM_SCROLL_ROWS_U        11U
#define PC_TERM_GRID_CELLS_U         360U
#define PC_TERM_KBD_COLS             10
#define PC_TERM_BORDER_ANIM_STEPS_U  13U
#define PC_TERM_BORDER_ANIM_DIV_U    12U
#define PC_TERM_DEC_HUNDREDS         100
#define PC_TERM_DEC_TENS             10
#define PC_TERM_GLYPH_LINE_HEIGHT    10
#define PC_TERM_GLYPH_WH_PACKED      RE2_PACK_BE_U16_PAIR(8, 10)
#define PC_TERM_GLYPH_UV_MASK        0xFEF8
#define PC_TERM_SPRT_CMD_BASE_U      0x64000000U
#define PC_TERM_SHIFT_FLAGS          24
#define PC_TERM_SHIFT_SEMI           16
#define PC_TERM_SHIFT_SHADE          8

typedef struct {
    u16 base_x;
    u16 base_y;
} PcTermSpriteDefHdr;
typedef struct {
    s32 color_cmd;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s32 extra;
} PcTermBorderLine;
typedef struct {
    union {
        u32 word;
        struct {
            u8 cmd;
            u8 r;
            u8 g;
            u8 semi_flag;
        } bytes;
    } rgba_cmd;
    u32 xy_packed;
    u32 uv_clut;
    RE2_PTR_CELL(void) tex_ptr;
    u32 wh_packed;
} PcTermSprtPrim;
typedef struct {
    union {
        u32 packed;
        s32 spacked;
        struct {
            s16 x;
            s16 y;
        } pos;
    } xy;
    union {
        u32 packed;
        s32 spacked;
        struct {
            s16 w;
            s16 h;
        } dim;
    } wh;
    union {
        u32 packed;
        s32 spacked;
        struct {
            u8 u;
            u8 v;
            s16 clut;
        } fields;
        struct {
            u16 uv;
            u16 clut;
        } half;
    } uv_clut;
    union {
        s32 flags_word;
        struct {
            u8 flags;
            u8 semi_trans;
            Re2I8 shade;
            Re2I8 visible;
        } bytes;
    } attr;
} PcTermSpriteSlot;
typedef struct {
    union {
        u8 raw[0x2D4];
        struct {
            Re2I8 col;              /* 0x000 */
            Re2I8 row;              /* 0x001 */
            union {
                u16 xy;
                struct {
                    s8 cx;
                    s8 cy;
                } pos;
            } kbd_cursor;           /* 0x002 */
            union {
                u8 grid[12][30];
                u8 flat[360];
                s8 sflat[360];
            } chars;                /* 0x004 */
            union {
                u8 grid[12][30];
                u8 flat[360];
                s8 sflat[360];
            } colors;               /* 0x16C */
        } grid;
    } buf;                          /* 0x000 */
    u8 pad_2d4;                     /* 0x2D4 */
    Re2I8 blink_timer;              /* 0x2D5 */
    u8 delay;                       /* 0x2D6 */
    Re2I8 cur_color;                /* 0x2D7 */
    u8 input_len;                   /* 0x2D8 */
    u8 last_key_code;               /* 0x2D9 */
    u8 pulse_alpha;                 /* 0x2DA */
    s8 pulse_delta;                 /* 0x2DB */
    u8 border_step;                 /* 0x2DC */
    u8 pad_2dd;                     /* 0x2DD */
    Re2I8 key_flash_flag;           /* 0x2DE */
    u8 pad_2df[5];                  /* 0x2DF */
    u8 input_buf[20];               /* 0x2E4 */
    RE2_PTR_CELL(u8) str_start;      /* 0x2F8 */
    RE2_PTR_CELL(u8) str_ptr;        /* 0x2FC */
    union {
        PcTermSpriteSlot all[364];
        struct {
            PcTermSpriteSlot kbd_box;     /* 0x300 */
            PcTermSpriteSlot kbd_cursor;  /* 0x310 */
            PcTermSpriteSlot text_cursor; /* 0x320 */
            PcTermSpriteSlot bg;          /* 0x330 */
            PcTermSpriteSlot glyphs[360]; /* 0x340 */
        } named;
    } sprites;                      /* 0x300 */
    u8 sprt_pools[2][0x1C70];       /* 0x19C0 */
    PcTermBorderLine lines[2][4];   /* 0x52A0 */
} PcTermWork;

extern Re2GameStateHi g_game_state_hi;
extern u8 g_screen_overlay_mode;
extern s32 g_pad_menu_mode_stack;
extern s32 k_pc_term_newline_str;
extern PcTermSpriteDefHdr k_pc_term_sprite_defs;
extern s32 g_pc_term_font_tex;
extern u8 g_game_state[];
extern RE2_PTR_CELL(void) g_pc_term_work_ptr;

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
extern void *prim_draw_sprt(void *, void *, u16, u16);
extern void sndmgr_queue_sfx_3d(u32, s32 *);
s32 pc_term_update_kbd_cursor(void);
s32 pc_term_step_border_anim(s32 x, s32 y, u32 width, u32 height);
s32 pc_term_key_code_to_ascii(u8 key_code);
s32 pc_term_print_stream(s32 char_delay, u8 *text, s32 *done_flag);
s32 pc_term_put_char_at_cursor(s32 ch);
void pc_term_scroll_text_up(void);
s32 pc_term_render_delay_spin(void);

enum PcTermMode {
    PC_TERM_MODE_RPD_LOCK       = 0,
    PC_TERM_MODE_RODEM_REGISTRY = 1
};

enum PcTermPromptMode {
    PC_TERM_PROMPT_YES_NO  = 0,
    PC_TERM_PROMPT_ABCD    = 1,
    PC_TERM_PROMPT_ANY_KEY = 2
};

enum PcTermSpecialKey {
    PC_TERM_KEY_N         = 15,
    PC_TERM_KEY_Y         = 26,
    PC_TERM_KEY_ENTER     = 28,
    PC_TERM_KEY_BACKSPACE = 29
};

enum PcTermWinAnimState {
    PC_TERM_WIN_KBD_OPEN_START   = 1,
    PC_TERM_WIN_KBD_CLOSE_START  = 2,
    PC_TERM_WIN_TEXT_OPEN_START  = 3,
    PC_TERM_WIN_TEXT_CLOSE_START = 4,
    PC_TERM_WIN_KBD_OPEN_STEP    = 5,
    PC_TERM_WIN_KBD_CLOSE_STEP   = 6,
    PC_TERM_WIN_TEXT_OPEN_STEP   = 7,
    PC_TERM_WIN_TEXT_CLOSE_STEP  = 8
};

enum PcTermBorderAnimDir {
    PC_TERM_BORDER_EXPAND   = 0,
    PC_TERM_BORDER_CONTRACT = 1
};

void pc_term_main_loop(void) {
    task_suspend(0);
    fade_stop_channel(0);
    g_pad_menu_mode_stack = (g_pad_menu_mode_stack << 1) | 1;
    while (1) {
        switch (g_game_state_hi.term_mode & 3) {
        case PC_TERM_MODE_RPD_LOCK:
            pc_rpd_door_lock_task();
            break;
        case PC_TERM_MODE_RODEM_REGISTRY:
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

s32 pc_term_read_input_line(u32 max_len, u32 prompt_mode) {
    s32 print_done = 0;
    PcTermWork *kbd = RE2_PTR_GET(g_pc_term_work_ptr, PcTermWork);

    if (pc_term_update_kbd_cursor() != 0) {
        kbd->key_flash_flag.u = 1;
        if (kbd->last_key_code == 1) {
            kbd->input_len = 0;
            goto submit;
        }
        if (max_len == 0) {
            switch (prompt_mode) {
                case PC_TERM_PROMPT_YES_NO:
                    kbd->input_buf[kbd->input_len] = kbd->last_key_code;
                    if (kbd->last_key_code == PC_TERM_KEY_Y) {
                        kbd->input_len = 1;
                        pc_term_put_char_at_cursor('Y');
                        goto submit;
                    } else if (kbd->last_key_code == PC_TERM_KEY_N) {
                        kbd->input_len = 1;
                        pc_term_put_char_at_cursor('N');
                        goto submit;
                    }
                    return 0;
                case PC_TERM_PROMPT_ABCD:
                    kbd->input_buf[kbd->input_len] = kbd->last_key_code;
                    if (kbd->last_key_code == 2) {
                        kbd->input_len = 1;
                        pc_term_put_char_at_cursor('A');
                        goto submit;
                    } else if (kbd->last_key_code == 3) {
                        kbd->input_len = 1;
                        pc_term_put_char_at_cursor('B');
                        goto submit;
                    } else if (kbd->last_key_code == 4) {
                        kbd->input_len = 1;
                        pc_term_put_char_at_cursor('C');
                        goto submit;
                    } else if (kbd->last_key_code == 5) {
                        kbd->input_len = 1;
                        pc_term_put_char_at_cursor('D');
                        goto submit;
                    }
                    return 0;
                case PC_TERM_PROMPT_ANY_KEY:
                    kbd->input_len = 1;
                    goto submit;
                default:
                    return 0;
            }
        } else {
            switch (kbd->last_key_code) {
                case PC_TERM_KEY_ENTER:
                submit:
                    pc_term_print_stream(0, (u8 *)&k_pc_term_newline_str, &print_done);
                    {
                        u32 i;
                        for (i = 0; i < kbd->input_len; i++) {
                            kbd->input_buf[i] = pc_term_key_code_to_ascii(kbd->input_buf[i]);
                        }
                        kbd->input_buf[i] = 0;
                        kbd->input_len = 0;
                    }
                    return 1;
                case PC_TERM_KEY_BACKSPACE:
                    if (kbd->input_len != 0) {
                        kbd->buf.grid.col.u--;
                        kbd->input_len--;
                        pc_term_put_char_at_cursor(' ');
                    }
                    break;
                default:
                    if (kbd->input_len < max_len) {
                        if (prompt_mode != 0) {
                            pc_term_put_char_at_cursor('*');
                        } else {
                            pc_term_put_char_at_cursor((u8)pc_term_key_code_to_ascii(kbd->last_key_code));
                        }
                        kbd->input_buf[kbd->input_len] = kbd->last_key_code;
                        kbd->buf.grid.col.u++;
                        kbd->input_len++;
                    }
                    break;
            }
        }
    }
    return 0;
}

void pc_term_set_keyboard_box(s32 visible, s32 width, s32 height, s32 brightness) {
    PcTermWork *p = RE2_PTR_GET(g_pc_term_work_ptr, PcTermWork);
    PcTermSpriteSlot *q = &p->sprites.named.kbd_box;
    u16 v2;

    q->attr.bytes.shade.s = brightness;
    q->attr.bytes.visible.s = visible;
    p->sprites.named.kbd_box.xy.pos.x = k_pc_term_sprite_defs.base_x + PC_TERM_KBD_BOX_OFS_X;
    v2 = k_pc_term_sprite_defs.base_y;
    do {
        q->wh.dim.w = width;
        q->wh.dim.h = height;
    } while (0);
    q->xy.pos.y = v2 + PC_TERM_KBD_BOX_OFS_Y;
    p->sprites.named.kbd_cursor.attr.bytes.visible.s = visible;
    p->buf.grid.kbd_cursor.pos.cx = 1;
    p->buf.grid.kbd_cursor.pos.cy = 0;
    p->key_flash_flag.s = 0;
}

s32 pc_term_update_kbd_cursor(void) {
    PcTermWork *w = RE2_PTR_GET(g_pc_term_work_ptr, PcTermWork);
    s32 moved = 0;

    pad_ctrl_set_repeat_config(PC_TERM_PAD_REPEAT_MASK, PC_TERM_PAD_REPEAT_RATE);

    if (((Re2GameState *)g_game_state)->sys_flags < 0) {
        if (((Re2GameState *)g_game_state)->pad_repeat & PC_TERM_PAD_UP) {
            w->buf.grid.kbd_cursor.pos.cy--;
            moved = 1;
            if (w->buf.grid.kbd_cursor.xy == PC_TERM_CURSOR_ENTER_POS_XY) {
                w->buf.grid.kbd_cursor.pos.cy = 0;
            }
            if (w->buf.grid.kbd_cursor.pos.cy < 0) {
                w->buf.grid.kbd_cursor.pos.cy = 2;
            }
        }
        if (((Re2GameState *)g_game_state)->pad_repeat & PC_TERM_PAD_DOWN) {
            moved = 1;
            w->buf.grid.kbd_cursor.pos.cy++;
            if (w->buf.grid.kbd_cursor.pos.cy >= 3) {
                w->buf.grid.kbd_cursor.pos.cy = 0;
            }
        }
        if (((Re2GameState *)g_game_state)->pad_repeat & PC_TERM_PAD_LEFT) {
            w->buf.grid.kbd_cursor.pos.cx--;
            moved = 1;
            if (w->buf.grid.kbd_cursor.pos.cx < 0) {
                w->buf.grid.kbd_cursor.pos.cx = 9;
            }
        }
        if (((Re2GameState *)g_game_state)->pad_repeat & PC_TERM_PAD_RIGHT) {
            moved = 1;
            w->buf.grid.kbd_cursor.pos.cx++;
            if (w->buf.grid.kbd_cursor.pos.cx >= PC_TERM_KBD_COLS) {
                w->buf.grid.kbd_cursor.pos.cx = 0;
            }
        }
        if (moved != 0) {
            sndmgr_queue_sfx_3d(PC_TERM_SFX_CURSOR, NULL);
        }
    }

    w->pulse_alpha += w->pulse_delta;
    if (w->pulse_alpha == PC_TERM_PULSE_MAX || w->pulse_alpha == PC_TERM_PULSE_MIN) {
        w->pulse_delta *= -1;
    }

    w->sprites.named.kbd_cursor.attr.bytes.shade.u = w->pulse_alpha;
    w->sprites.named.kbd_cursor.wh.dim.w = PC_TERM_KEY_CELL_STEP;
    w->sprites.named.kbd_cursor.xy.pos.x = w->buf.grid.kbd_cursor.pos.cx * PC_TERM_KEY_CELL_STEP + PC_TERM_KEY_BASE_X;
    w->sprites.named.kbd_cursor.xy.pos.y = w->buf.grid.kbd_cursor.pos.cy * PC_TERM_KEY_CELL_STEP + PC_TERM_KEY_BASE_Y;
    w->sprites.named.kbd_cursor.uv_clut.fields.u = w->buf.grid.kbd_cursor.pos.cx * PC_TERM_KEY_CELL_STEP + PC_TERM_KEY_BASE_U;
    w->sprites.named.kbd_cursor.uv_clut.fields.v = w->buf.grid.kbd_cursor.pos.cy * PC_TERM_KEY_CELL_STEP + PC_TERM_KEY_BASE_V - w->key_flash_flag.u;
    w->sprites.named.kbd_cursor.wh.dim.h = PC_TERM_KEY_CELL_H - w->key_flash_flag.u;
    if (w->buf.grid.kbd_cursor.pos.cx == 9 && w->buf.grid.kbd_cursor.pos.cy > 0) {
        w->sprites.named.kbd_cursor.xy.pos.y = PC_TERM_KEY_ENTER_Y;
        w->sprites.named.kbd_cursor.uv_clut.fields.v = PC_TERM_KEY_ENTER_V - w->key_flash_flag.u;
        w->sprites.named.kbd_cursor.wh.dim.h = PC_TERM_KEY_ENTER_H - w->key_flash_flag.u;
    }
    w->key_flash_flag.u = 0;

    if (((Re2GameState *)g_game_state)->pad_trig_18268 & PC_TERM_PAD_CONFIRM) {
        sndmgr_queue_sfx_3d(PC_TERM_SFX_SELECT, NULL);
        w->last_key_code = w->buf.grid.kbd_cursor.pos.cx + w->buf.grid.kbd_cursor.pos.cy * PC_TERM_KBD_COLS;
        if (w->last_key_code == 9) {
            w->last_key_code = PC_TERM_KEY_RAW_SPACE;
        }
        if (w->last_key_code < 9) {
            w->last_key_code++;
        }
        if (w->last_key_code == PC_TERM_KEY_RAW_BS_SLOT) {
            w->last_key_code = PC_TERM_KEY_RAW_BS_MAPPED;
        }
        if (w->last_key_code >= PC_TERM_KEY_RAW_SHIFT_MIN) {
            w->last_key_code--;
        }
        w->blink_timer.s = PC_TERM_BLINK_RESET_TICKS;
    } else {
        w->last_key_code = 0;
    }

    if (((Re2GameState *)g_game_state)->pad_trig_18268 & PC_TERM_PAD_CANCEL) {
        w->last_key_code = 1;
    }
    return w->last_key_code;
}

s32 pc_term_update_window_anim(void) {
    switch ((u8)((Re2GameState *)g_game_state)->pc_input_mode) {
    case PC_TERM_WIN_KBD_OPEN_START:
        sndmgr_queue_sfx_3d(PC_TERM_SFX_OPEN, NULL);
    case PC_TERM_WIN_KBD_OPEN_STEP:
        ((Re2GameState *)g_game_state)->border_anim_dir = PC_TERM_BORDER_EXPAND;
        ((Re2GameState *)g_game_state)->pc_input_mode = PC_TERM_WIN_KBD_OPEN_STEP;
        if (pc_term_step_border_anim(PC_TERM_KBD_BOX_OFS_X, PC_TERM_KBD_BOX_OFS_Y, PC_TERM_KBD_BOX_W, PC_TERM_KBD_BOX_H) != 0) {
            return 1;
        }
        pc_term_set_keyboard_box(1, PC_TERM_KBD_BOX_W, PC_TERM_KBD_BOX_H, PC_TERM_KBD_BOX_BRIGHTNESS);
        break;
    case PC_TERM_WIN_KBD_CLOSE_START:
        sndmgr_queue_sfx_3d(PC_TERM_SFX_CLOSE, NULL);
    case PC_TERM_WIN_KBD_CLOSE_STEP:
        pc_term_set_keyboard_box(0, 0, 0, PC_TERM_KBD_BOX_BRIGHTNESS);
        ((Re2GameState *)g_game_state)->border_anim_dir = PC_TERM_BORDER_CONTRACT;
        ((Re2GameState *)g_game_state)->pc_input_mode = PC_TERM_WIN_KBD_CLOSE_STEP;
        if (pc_term_step_border_anim(PC_TERM_KBD_BOX_OFS_X, PC_TERM_KBD_BOX_OFS_Y, PC_TERM_KBD_BOX_W, PC_TERM_KBD_BOX_H) != 0) {
            return 1;
        }
        break;
    case PC_TERM_WIN_TEXT_OPEN_START:
        sndmgr_queue_sfx_3d(PC_TERM_SFX_OPEN, NULL);
    case PC_TERM_WIN_TEXT_OPEN_STEP:
        ((Re2GameState *)g_game_state)->border_anim_dir = PC_TERM_BORDER_EXPAND;
        ((Re2GameState *)g_game_state)->pc_input_mode = PC_TERM_WIN_TEXT_OPEN_STEP;
        if (pc_term_step_border_anim(PC_TERM_TEXT_WIN_X, PC_TERM_TEXT_WIN_Y, PC_TERM_TEXT_WIN_W, PC_TERM_TEXT_WIN_H) != 0) {
            return 1;
        }
        break;
    case PC_TERM_WIN_TEXT_CLOSE_START:
        sndmgr_queue_sfx_3d(PC_TERM_SFX_CLOSE, NULL);
    case PC_TERM_WIN_TEXT_CLOSE_STEP:
        ((Re2GameState *)g_game_state)->border_anim_dir = PC_TERM_BORDER_CONTRACT;
        ((Re2GameState *)g_game_state)->pc_input_mode = PC_TERM_WIN_TEXT_CLOSE_STEP;
        if (pc_term_step_border_anim(PC_TERM_TEXT_WIN_X, PC_TERM_TEXT_WIN_Y, PC_TERM_TEXT_WIN_W, PC_TERM_TEXT_WIN_H) != 0) {
            return 1;
        }
        break;
    }
    ((Re2GameState *)g_game_state)->pc_input_mode = 0;
    return 0;
}

void pc_term_set_border_lines(s32 x0, s32 y0, s32 x1, s32 y1) {
    PcTermBorderLine *p = RE2_PTR_GET(g_pc_term_work_ptr, PcTermWork)->lines[((Re2GameState *)g_game_state)->frame_toggle];
    s32 val = PC_TERM_BORDER_LINE_CMD;
    s32 i;

    for (i = 3; i >= 0; i--) {
        p[i].color_cmd = val;
    }
    p[0].x0 = x0;
    p[0].x1 = x1;
    p[1].x0 = x0;
    p[1].x1 = x1;
    p[2].x0 = x0;
    p[2].x1 = x0;
    p[3].x0 = x1;
    p[3].x1 = x1;
    p[0].y0 = y0;
    p[0].y1 = y0;
    p[1].y0 = y1;
    p[1].y1 = y1;
    p[2].y0 = y0;
    p[2].y1 = y1;
    p[3].y0 = y0;
    p[3].y1 = y1;
    for (i = 3; i >= 0; i--) {
    }
}

s32 pc_term_step_border_anim(s32 x, s32 y, u32 width, u32 height) {
    PcTermWork *s = RE2_PTR_GET(g_pc_term_work_ptr, PcTermWork);

    switch (((Re2GameState *)g_game_state)->border_anim_dir) {
    case PC_TERM_BORDER_EXPAND:
        if (s->border_step < PC_TERM_BORDER_ANIM_STEPS_U) {
            pc_term_set_border_lines(x, y, x + s->border_step * (width / PC_TERM_BORDER_ANIM_DIV_U), y + s->border_step * (height / PC_TERM_BORDER_ANIM_DIV_U));
            s->border_step++;
            return 1;
        }
        s->border_step = 0;
        ((Re2GameState *)g_game_state)->border_anim_dir = 0;
        return 0;
    case PC_TERM_BORDER_CONTRACT:
        if (s->border_step >= PC_TERM_BORDER_ANIM_STEPS_U) {
            s->border_step = 0;
            ((Re2GameState *)g_game_state)->border_anim_dir = 0;
            return 0;
        }
        pc_term_set_border_lines(x, y, (x + width) - ((u32)(s->border_step * width) / PC_TERM_BORDER_ANIM_DIV_U), (y + height) - ((u32)(s->border_step * height) / PC_TERM_BORDER_ANIM_DIV_U));
        s->border_step++;
        return 1;
    }
}

s32 pc_term_key_code_to_ascii(u8 key_code) {
    return key_code + PC_TERM_ASCII_KEY_OFFSET;
}

s32 pc_term_print_stream(s32 char_delay, u8 *text, s32 *done_flag) {
    PcTermWork *w = RE2_PTR_GET(g_pc_term_work_ptr, PcTermWork);
    u8 printed;

    if (*done_flag != 0) {
        return 0;
    }

    if (RE2_PTR_GET(w->str_start, u8) != text) {
        RE2_PTR_SET(w->str_start, u8, text);
        RE2_PTR_SET(w->str_ptr, u8, text);
        w->delay = 1;
    }

    w->delay--;
    if (w->delay != 0) {
        return 0;
    }

    w->delay = char_delay;
    printed = 0;
    while (*RE2_PTR_GET(w->str_ptr, u8) != 0) {
        switch (*RE2_PTR_GET(w->str_ptr, u8)) {
            case ']':
                w->buf.grid.col.u = 0;
                w->buf.grid.row.u++;
                break;
            case '[':
                w->delay = (*RE2_PTR_ADD(w->str_ptr, u8, 1) - '0') * PC_TERM_DEC_HUNDREDS;
                w->delay += (*RE2_PTR_ADD(w->str_ptr, u8, 1) - '0') * PC_TERM_DEC_TENS;
                w->delay += *RE2_PTR_ADD(w->str_ptr, u8, 1) - '0';
                RE2_PTR_POSTINC(w->str_ptr, u8);
                return 0;
            case '^':
                RE2_PTR_POSTINC(w->str_ptr, u8);
                {
                    u8 n = (*RE2_PTR_GET(w->str_ptr, u8) - '0') * PC_TERM_DEC_TENS;
                    RE2_PTR_POSTINC(w->str_ptr, u8);
                    n += *RE2_PTR_GET(w->str_ptr, u8) - '0';
                    w->buf.grid.col.u -= n;
                }
                break;
            case '|':
                RE2_PTR_POSTINC(w->str_ptr, u8);
                w->cur_color.u = *RE2_PTR_GET(w->str_ptr, u8) - '0';
                break;
            default:
                printed = 1;
                {
                    s32 off = w->buf.grid.row.u * PC_TERM_GRID_COLS + (s32)(w->buf.grid.chars.grid[0] - w->buf.raw);
                    (w->buf.raw + off)[w->buf.grid.col.u] = *RE2_PTR_GET(w->str_ptr, u8);
                    off = w->buf.grid.row.u * PC_TERM_GRID_COLS + (s32)(w->buf.grid.colors.grid[0] - w->buf.raw);
                    (w->buf.raw + off)[w->buf.grid.col.u] = w->cur_color.u;
                }
                w->blink_timer.s = PC_TERM_BLINK_RESET_TICKS;
                w->buf.grid.col.u++;
                break;
        }
        if (w->buf.grid.col.u >= PC_TERM_GRID_COLS) {
            w->buf.grid.col.u = 0;
            w->buf.grid.row.u++;
        }
        if (w->buf.grid.row.u >= PC_TERM_GRID_ROWS) {
            w->buf.grid.row.u--;
            pc_term_scroll_text_up();
        }
        sndmgr_queue_sfx_3d(PC_TERM_SFX_CURSOR, NULL);
        RE2_PTR_POSTINC(w->str_ptr, u8);
        if (char_delay != 0 && printed != 0) {
            return 0;
        }
    }

    RE2_PTR_SET(w->str_start, u8, NULL);
    *done_flag = 1;
    return 1;
}

s32 pc_term_put_char_at_cursor(s32 ch) {
    PcTermWork *w = RE2_PTR_GET(g_pc_term_work_ptr, PcTermWork);
    s32 row_ofs;

    row_ofs = w->buf.grid.row.u * PC_TERM_GRID_COLS;
    w->buf.grid.chars.grid[0][w->buf.grid.col.u + row_ofs] = (s8) ch;
    return row_ofs;
}

void pc_term_scroll_text_up(void) {
    u32 i;
    PcTermWork *p = RE2_PTR_GET(g_pc_term_work_ptr, PcTermWork);

    for (i = 0; i < PC_TERM_SCROLL_ROWS_U; i++) {
        camutil_byte_copy(p->buf.grid.chars.grid[i], p->buf.grid.chars.grid[i + 1], PC_TERM_GRID_COLS);
        camutil_byte_copy(p->buf.grid.colors.grid[i], p->buf.grid.colors.grid[i + 1], PC_TERM_GRID_COLS);
    }
    for (i = 0; i < PC_TERM_GRID_COLS_U; i++) {
        p->buf.grid.chars.grid[11][i] = PC_TERM_ASCII_SPACE;
        p->buf.grid.colors.grid[11][i] = 0;
    }
}

void pc_term_clear_screen_buf(void) {
    PcTermWork *p;
    s8 *char_ptr;
    s8 *color_ptr;
    u32 idx;

    p = RE2_PTR_GET(g_pc_term_work_ptr, PcTermWork);
    char_ptr = p->buf.grid.chars.sflat;
    color_ptr = p->buf.grid.colors.sflat;
    for (idx = 0; idx < PC_TERM_GRID_CELLS_U; idx++) {
        *char_ptr++ = PC_TERM_ASCII_SPACE;
        *color_ptr++ = 0;
    }
    p->cur_color.s = 0;
    p->buf.grid.row.s = 0;
    p->buf.grid.col.s = 0;
}

void pc_term_build_glyph_entries(s32 visible) {
    PcTermWork *s;
    PcTermSpriteSlot *cur;
    PcTermSpriteSlot *it;
    PcTermSpriteSlot *end;
    u8 *p1;
    u8 *p2;
    u32 x;

    prim_reset_rdp_cache();
    s = RE2_PTR_GET(g_pc_term_work_ptr, PcTermWork);
    p1 = s->buf.grid.chars.flat;
    p2 = s->buf.grid.colors.flat;
    it = s->sprites.named.glyphs;
    end = &s->sprites.named.glyphs[360];
    cur = s->sprites.named.glyphs;
    do {
        u32 ch, r, t;
        it++;
        x = *p1++ - PC_TERM_ASCII_SPACE;
        ch = (u16)x;
        cur->wh.packed = PC_TERM_GLYPH_WH_PACKED;
        r = ch >> 5;
        t = r * 5;
        do { t <<= 9; } while (0);
        x = t | ((ch & BIT_MASK_5) * 8);
        cur->uv_clut.spacked = camutil_bswap32(x & PC_TERM_GLYPH_UV_MASK) + ((*p2++) << 5);
        cur->attr.bytes.visible.s = visible;
        cur++;
    } while (it < end);
    x = s->buf.grid.col.u * 8 + PC_TERM_TEXT_WIN_X; s->sprites.named.text_cursor.xy.pos.x = x;
    s->sprites.named.text_cursor.xy.pos.y = s->buf.grid.row.u * PC_TERM_GLYPH_LINE_HEIGHT + PC_TERM_TEXT_WIN_Y;
    s->blink_timer.u = (s->blink_timer.u + 1) & BIT_MASK_5;
    s->sprites.named.text_cursor.uv_clut.fields.clut = s->cur_color.u;
    if (visible != 0) {
        s->sprites.named.text_cursor.attr.bytes.visible.s = s->blink_timer.u & PC_TERM_BLINK_VISIBLE_BIT;
    } else {
        s->sprites.named.text_cursor.attr.bytes.visible.s = 0;
    }
    s->sprites.named.bg.attr.bytes.visible.s = visible;
}

void pc_term_render_sprites(s32 sprite_count) {
    PcTermSprtPrim saved;
    PcTermWork *base;
    PcTermSprtPrim *dst;
    PcTermSpriteSlot *src;
    PcTermSpriteSlot *end;
    PcTermSpriteSlot *mid;

    prim_reset_rdp_cache();
    base = RE2_PTR_GET(g_pc_term_work_ptr, PcTermWork);
    dst = (PcTermSprtPrim *)base->sprt_pools[((Re2GameState *)g_game_state)->frame_toggle];
    src = base->sprites.all;
    end = src + sprite_count;
    mid = &base->sprites.named.text_cursor;
    do {
        if (src->attr.bytes.visible.u != 0) {
            u32 d = src->attr.bytes.semi_trans << 24;
            u8 c = src->attr.bytes.shade.u;
            u32 t = c + PC_TERM_SPRT_CMD_BASE_U;
            dst->rgba_cmd.word = RE2_BE4(d + t + (c << 8) + (c << 16));
            dst->xy_packed = src->xy.packed;
            dst->wh_packed = src->wh.packed;
            dst->uv_clut = src->uv_clut.packed;
            if (src->attr.bytes.semi_trans != 0) {
                dst->rgba_cmd.bytes.semi_flag = 2;
            } else {
                dst->rgba_cmd.bytes.semi_flag = 0;
            }
            RE2_PTR_SET(dst->tex_ptr, void, &g_pc_term_font_tex);
            if (src == mid) {
                saved = *dst;
            } else {
                RE2_PTR_SET(((Re2GameState *)g_game_state)->gfx_dl_ptr, void, prim_draw_sprt(RE2_PTR_GET(((Re2GameState *)g_game_state)->gfx_dl_ptr, void), dst, 0, 0));
            }
            dst++;
        }
        src++;
    } while (src < end);
    if (base->sprites.named.text_cursor.attr.bytes.visible.u != 0) {
        RE2_PTR_SET(((Re2GameState *)g_game_state)->gfx_dl_ptr, void, prim_draw_sprt(RE2_PTR_GET(((Re2GameState *)g_game_state)->gfx_dl_ptr, void), &saved, 0, 0));
    }
    pc_term_render_delay_spin();
}

void pc_term_unpack_sprite_entry(PcTermSpriteSlot *dst, PcTermSpriteSlot *src) {
    dst->xy.spacked = src->xy.spacked;
    dst->wh.spacked = src->wh.spacked;
    dst->uv_clut.spacked = src->uv_clut.spacked + src->uv_clut.half.clut;
    dst->attr.flags_word = RE2_BE4((src->attr.bytes.flags << PC_TERM_SHIFT_FLAGS) + (src->attr.bytes.semi_trans << PC_TERM_SHIFT_SEMI) + (src->attr.bytes.shade.u << PC_TERM_SHIFT_SHADE) + src->attr.bytes.visible.u);
}

s32 pc_term_render_delay_spin(void) {
    s32 spin_cnt;

    spin_cnt = 8;
    do {
        spin_cnt -= 1;
    } while (spin_cnt != 0);
}
