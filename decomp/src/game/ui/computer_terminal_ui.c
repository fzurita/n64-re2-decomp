/* game/ui/computer_terminal_ui.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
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

#define PC_TERM_CURSOR_ENTER_POS_XY  0x0901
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
#define PC_TERM_GLYPH_WH_PACKED      0x0008000A
#define PC_TERM_GLYPH_UV_MASK        0xFEF8
#define PC_TERM_SPRT_CMD_BASE_U      0x64000000U
#define PC_TERM_SHIFT_FLAGS          24
#define PC_TERM_SHIFT_SEMI           16
#define PC_TERM_SHIFT_SHADE          8

typedef struct {
    u8 pad[0x1A40];
    u8 term_mode;
} GameStateTermModeView;
typedef struct {
    u8 cursor_col;
    u8 pad1[0x2D7];
    u8 input_len;
    u8 last_key_code;
    u8 pad2DA[4];
    u8 key_flash_flag;
    u8 pad2DF[5];
    u8 buf[32];
} PcTermKbdInputWork;
typedef struct {
    s16 pos_x;
    s16 pos_y;
    s16 width;
    s16 height;
    u8 pad[6];
    s8 brightness;
    s8 visible;
} PcTermKbdBoxSprite;
typedef struct {
    u8 pad0[2];
    s8 kbd_cursor_x;
    s8 kbd_cursor_y;
    u8 pad1[0x2DA];
    s8 key_flash_flag;
    u8 pad2[0x21];
    PcTermKbdBoxSprite kbd_box;
    u8 pad3[0xF];
    s8 cursor_visible;
} PcTermKbdBoxWork;
typedef struct {
    u16 base_x;
    u16 base_y;
} PcTermSpriteDefHdr;
typedef struct {
    u8 pad0[0x1825C];
    u16 pad_repeat;
    u8 pad1825E[0xA];
    u32 pad_trig;
    u8 pad1826C[0x17D0];
    s32 engine_flags;
} GameStateTermKbdView;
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
    s8 blink_timer;
    u8 pad2D6[3];
    u8 selected_key;
    u8 pulse_alpha;
    s8 pulse_delta;
    u8 pad2DC[2];
    u8 key_flash_flag;
    u8 pad2DF[0x31];
    s16 cursor_x;
    s16 cursor_y;
    s16 cursor_w;
    s16 cursor_h;
    u8 cursor_u;
    u8 cursor_v;
    u8 pad31A[4];
    u8 cursor_shade;
} PcTermKbdCursorWork;
typedef struct {
    u8 pad0[0x20F5A];
    u8 win_anim_state;
    s8 border_anim_dir;
} GameStateWinAnimView;
typedef struct {
    u8 pad0[0x18538];
    u8 frame_buf_idx;
} GameStateFrameBufView;
typedef struct {
    s32 color_cmd;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s32 extra;
} PcTermBorderLine;
typedef struct {
    u8 pad0[0x52A0];
    PcTermBorderLine lines[2][4];
} PcTermBorderWork;
typedef struct {
    u8 pad0[0x20F5B];
    u8 border_anim_dir;
} GameStateBorderDirView;
typedef struct {
    u8 pad0[0x2DC];
    u8 border_step;
} PcTermBorderStepWork;
typedef struct {
    union {
        u8 raw[0x2D4];
        struct {
            u8 col;                 /* 0x000 */
            u8 row;                 /* 0x001 */
            u8 pad02[2];            /* 0x002 */
            u8 chars[12][30];       /* 0x004 */
            u8 colors[12][30];      /* 0x16C */
        } grid;
    } buf;
    u8 pad2D4;              /* 0x2D4 */
    s8 blink_timer;         /* 0x2D5 */
    u8 delay;               /* 0x2D6 */
    u8 color;               /* 0x2D7 */
    u8 pad2D8[0x20];        /* 0x2D8 */
    F5_PTR_CELL(u8) str_start;          /* 0x2F8 */
    F5_PTR_CELL(u8) str_ptr;            /* 0x2FC */
} PcTermStreamWork;
typedef struct {
    u8 pad0[4];
    u8 chars[12][30];
    u8 colors[12][30];
} PcTermTextBufWork;
typedef struct {
    s8 col;
    s8 row;
    u8 pad2[2];
    s8 chars[0x168];
    s8 colors[0x16B];
    s8 cur_color;
} PcTermClearBufWork;
typedef struct {
    u32 pos_xy;
    u32 size_wh;
    s32 uv_clut;
    u8 padC[3];
    s8 visible;
} PcTermGlyphSlot;
typedef struct {
    u8 col;
    u8 row;
    u8 pad2[2];
    u8 arr1[360];
    u8 arr2[360];
    u8 pad2D4;
    u8 blink_timer;
    u8 pad2D6;
    u8 cur_color;
    u8 pad2D8[0x48];
    s16 cursor_x;
    s16 cursor_y;
    u8 pad324[6];
    s16 cursor_clut;
    u8 pad32C[3];
    s8 cursor_visible;
    u8 pad330[0xF];
    s8 bg_visible;
    PcTermGlyphSlot items[360];
} PcTermGlyphWork;
typedef struct {
    u8 pad0[0x18200];
    s32 ot_cursor;
    u8 pad18204[0x334];
    u8 frame_buf_idx;
} GameStateTermRenderView;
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
    F5_PTR_CELL(void) tex_ptr;
    u32 wh_packed;
} PcTermSprtPrim;
typedef struct {
    s32 xy_packed;
    s32 wh_packed;
    union {
        s32 word;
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
            u8 shade;
            u8 visible;
        } bytes;
    } attr;
} PcTermSpriteUnpackEntry;
typedef struct {
    u32 xy_packed;
    u32 wh_packed;
    u32 uv_clut;
    u8 flags;
    u8 semi_trans;
    u8 shade;
    u8 visible;
} PcTermSpriteSlot;
typedef struct {
    u8 pad_head[0x300];
    PcTermSpriteSlot entries[2];
    PcTermSpriteSlot cursor_entry;
    u8 pad_mid[0x1690];
    u8 sprt_pools[2][0x1C70];
} TermRenderWork;

extern GameStateTermModeView g_game_state_hi;
extern u8 g_screen_overlay_mode;
extern s32 g_pad_menu_mode_stack;
extern s32 k_pc_term_newline_str;
extern PcTermSpriteDefHdr k_pc_term_sprite_defs;
extern s32 g_pc_term_font_tex;
extern u8 g_game_state[];
extern F5_PTR_CELL(void) g_pc_term_work_ptr;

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
    PcTermKbdInputWork *kbd = (PcTermKbdInputWork *)F5_PTR_GET(g_pc_term_work_ptr, void);

    if (pc_term_update_kbd_cursor() != 0) {
        kbd->key_flash_flag = 1;
        if (kbd->last_key_code == 1) {
            kbd->input_len = 0;
            goto submit;
        }
        if (max_len == 0) {
            switch (prompt_mode) {
                case PC_TERM_PROMPT_YES_NO:
                    kbd->buf[kbd->input_len] = kbd->last_key_code;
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
                    kbd->buf[kbd->input_len] = kbd->last_key_code;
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
                            kbd->buf[i] = pc_term_key_code_to_ascii(kbd->buf[i]);
                        }
                        kbd->buf[i] = 0;
                        kbd->input_len = 0;
                    }
                    return 1;
                case PC_TERM_KEY_BACKSPACE:
                    if (kbd->input_len != 0) {
                        kbd->cursor_col--;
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
                        kbd->buf[kbd->input_len] = kbd->last_key_code;
                        kbd->cursor_col++;
                        kbd->input_len++;
                    }
                    break;
            }
        }
    }
    return 0;
}

void pc_term_set_keyboard_box(s32 visible, s32 width, s32 height, s32 brightness) {
    PcTermKbdBoxWork *p = (PcTermKbdBoxWork *)F5_PTR_GET(g_pc_term_work_ptr, void);
    PcTermKbdBoxSprite *q = &p->kbd_box;
    u16 v2;

    q->brightness = brightness;
    q->visible = visible;
    p->kbd_box.pos_x = k_pc_term_sprite_defs.base_x + PC_TERM_KBD_BOX_OFS_X;
    v2 = k_pc_term_sprite_defs.base_y;
    do {
        q->width = width;
        q->height = height;
    } while (0);
    q->pos_y = v2 + PC_TERM_KBD_BOX_OFS_Y;
    p->cursor_visible = visible;
    p->kbd_cursor_x = 1;
    p->kbd_cursor_y = 0;
    p->key_flash_flag = 0;
}

s32 pc_term_update_kbd_cursor(void) {
    PcTermKbdCursorWork *w = (PcTermKbdCursorWork *)F5_PTR_GET(g_pc_term_work_ptr, void);
    s32 moved = 0;

    pad_ctrl_set_repeat_config(PC_TERM_PAD_REPEAT_MASK, PC_TERM_PAD_REPEAT_RATE);

    if (((GameStateTermKbdView *)g_game_state)->engine_flags < 0) {
        if (((GameStateTermKbdView *)g_game_state)->pad_repeat & PC_TERM_PAD_UP) {
            w->cursor.pos.cy--;
            moved = 1;
            if (w->cursor.xy == PC_TERM_CURSOR_ENTER_POS_XY) {
                w->cursor.pos.cy = 0;
            }
            if (w->cursor.pos.cy < 0) {
                w->cursor.pos.cy = 2;
            }
        }
        if (((GameStateTermKbdView *)g_game_state)->pad_repeat & PC_TERM_PAD_DOWN) {
            moved = 1;
            w->cursor.pos.cy++;
            if (w->cursor.pos.cy >= 3) {
                w->cursor.pos.cy = 0;
            }
        }
        if (((GameStateTermKbdView *)g_game_state)->pad_repeat & PC_TERM_PAD_LEFT) {
            w->cursor.pos.cx--;
            moved = 1;
            if (w->cursor.pos.cx < 0) {
                w->cursor.pos.cx = 9;
            }
        }
        if (((GameStateTermKbdView *)g_game_state)->pad_repeat & PC_TERM_PAD_RIGHT) {
            moved = 1;
            w->cursor.pos.cx++;
            if (w->cursor.pos.cx >= PC_TERM_KBD_COLS) {
                w->cursor.pos.cx = 0;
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

    w->cursor_shade = w->pulse_alpha;
    w->cursor_w = PC_TERM_KEY_CELL_STEP;
    w->cursor_x = w->cursor.pos.cx * PC_TERM_KEY_CELL_STEP + PC_TERM_KEY_BASE_X;
    w->cursor_y = w->cursor.pos.cy * PC_TERM_KEY_CELL_STEP + PC_TERM_KEY_BASE_Y;
    w->cursor_u = w->cursor.pos.cx * PC_TERM_KEY_CELL_STEP + PC_TERM_KEY_BASE_U;
    w->cursor_v = w->cursor.pos.cy * PC_TERM_KEY_CELL_STEP + PC_TERM_KEY_BASE_V - w->key_flash_flag;
    w->cursor_h = PC_TERM_KEY_CELL_H - w->key_flash_flag;
    if (w->cursor.pos.cx == 9 && w->cursor.pos.cy > 0) {
        w->cursor_y = PC_TERM_KEY_ENTER_Y;
        w->cursor_v = PC_TERM_KEY_ENTER_V - w->key_flash_flag;
        w->cursor_h = PC_TERM_KEY_ENTER_H - w->key_flash_flag;
    }
    w->key_flash_flag = 0;

    if (((GameStateTermKbdView *)g_game_state)->pad_trig & PC_TERM_PAD_CONFIRM) {
        sndmgr_queue_sfx_3d(PC_TERM_SFX_SELECT, NULL);
        w->selected_key = w->cursor.pos.cx + w->cursor.pos.cy * PC_TERM_KBD_COLS;
        if (w->selected_key == 9) {
            w->selected_key = PC_TERM_KEY_RAW_SPACE;
        }
        if (w->selected_key < 9) {
            w->selected_key++;
        }
        if (w->selected_key == PC_TERM_KEY_RAW_BS_SLOT) {
            w->selected_key = PC_TERM_KEY_RAW_BS_MAPPED;
        }
        if (w->selected_key >= PC_TERM_KEY_RAW_SHIFT_MIN) {
            w->selected_key--;
        }
        w->blink_timer = PC_TERM_BLINK_RESET_TICKS;
    } else {
        w->selected_key = 0;
    }

    if (((GameStateTermKbdView *)g_game_state)->pad_trig & PC_TERM_PAD_CANCEL) {
        w->selected_key = 1;
    }
    return w->selected_key;
}

s32 pc_term_update_window_anim(void) {
    switch (((GameStateWinAnimView *)g_game_state)->win_anim_state) {
    case PC_TERM_WIN_KBD_OPEN_START:
        sndmgr_queue_sfx_3d(PC_TERM_SFX_OPEN, NULL);
    case PC_TERM_WIN_KBD_OPEN_STEP:
        ((GameStateWinAnimView *)g_game_state)->border_anim_dir = PC_TERM_BORDER_EXPAND;
        ((GameStateWinAnimView *)g_game_state)->win_anim_state = PC_TERM_WIN_KBD_OPEN_STEP;
        if (pc_term_step_border_anim(PC_TERM_KBD_BOX_OFS_X, PC_TERM_KBD_BOX_OFS_Y, PC_TERM_KBD_BOX_W, PC_TERM_KBD_BOX_H) != 0) {
            return 1;
        }
        pc_term_set_keyboard_box(1, PC_TERM_KBD_BOX_W, PC_TERM_KBD_BOX_H, PC_TERM_KBD_BOX_BRIGHTNESS);
        break;
    case PC_TERM_WIN_KBD_CLOSE_START:
        sndmgr_queue_sfx_3d(PC_TERM_SFX_CLOSE, NULL);
    case PC_TERM_WIN_KBD_CLOSE_STEP:
        pc_term_set_keyboard_box(0, 0, 0, PC_TERM_KBD_BOX_BRIGHTNESS);
        ((GameStateWinAnimView *)g_game_state)->border_anim_dir = PC_TERM_BORDER_CONTRACT;
        ((GameStateWinAnimView *)g_game_state)->win_anim_state = PC_TERM_WIN_KBD_CLOSE_STEP;
        if (pc_term_step_border_anim(PC_TERM_KBD_BOX_OFS_X, PC_TERM_KBD_BOX_OFS_Y, PC_TERM_KBD_BOX_W, PC_TERM_KBD_BOX_H) != 0) {
            return 1;
        }
        break;
    case PC_TERM_WIN_TEXT_OPEN_START:
        sndmgr_queue_sfx_3d(PC_TERM_SFX_OPEN, NULL);
    case PC_TERM_WIN_TEXT_OPEN_STEP:
        ((GameStateWinAnimView *)g_game_state)->border_anim_dir = PC_TERM_BORDER_EXPAND;
        ((GameStateWinAnimView *)g_game_state)->win_anim_state = PC_TERM_WIN_TEXT_OPEN_STEP;
        if (pc_term_step_border_anim(PC_TERM_TEXT_WIN_X, PC_TERM_TEXT_WIN_Y, PC_TERM_TEXT_WIN_W, PC_TERM_TEXT_WIN_H) != 0) {
            return 1;
        }
        break;
    case PC_TERM_WIN_TEXT_CLOSE_START:
        sndmgr_queue_sfx_3d(PC_TERM_SFX_CLOSE, NULL);
    case PC_TERM_WIN_TEXT_CLOSE_STEP:
        ((GameStateWinAnimView *)g_game_state)->border_anim_dir = PC_TERM_BORDER_CONTRACT;
        ((GameStateWinAnimView *)g_game_state)->win_anim_state = PC_TERM_WIN_TEXT_CLOSE_STEP;
        if (pc_term_step_border_anim(PC_TERM_TEXT_WIN_X, PC_TERM_TEXT_WIN_Y, PC_TERM_TEXT_WIN_W, PC_TERM_TEXT_WIN_H) != 0) {
            return 1;
        }
        break;
    }
    ((GameStateWinAnimView *)g_game_state)->win_anim_state = 0;
    return 0;
}

void pc_term_set_border_lines(s32 x0, s32 y0, s32 x1, s32 y1) {
    PcTermBorderLine *p = ((PcTermBorderWork *)F5_PTR_GET(g_pc_term_work_ptr, void))->lines[((GameStateFrameBufView *)g_game_state)->frame_buf_idx];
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
    PcTermBorderStepWork *s = (PcTermBorderStepWork *)F5_PTR_GET(g_pc_term_work_ptr, void);

    switch (((GameStateBorderDirView *)g_game_state)->border_anim_dir) {
    case PC_TERM_BORDER_EXPAND:
        if (s->border_step < PC_TERM_BORDER_ANIM_STEPS_U) {
            pc_term_set_border_lines(x, y, x + s->border_step * (width / PC_TERM_BORDER_ANIM_DIV_U), y + s->border_step * (height / PC_TERM_BORDER_ANIM_DIV_U));
            s->border_step++;
            return 1;
        }
        s->border_step = 0;
        ((GameStateBorderDirView *)g_game_state)->border_anim_dir = 0;
        return 0;
    case PC_TERM_BORDER_CONTRACT:
        if (s->border_step >= PC_TERM_BORDER_ANIM_STEPS_U) {
            s->border_step = 0;
            ((GameStateBorderDirView *)g_game_state)->border_anim_dir = 0;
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
    PcTermStreamWork *w = (PcTermStreamWork *)F5_PTR_GET(g_pc_term_work_ptr, void);
    u8 printed;

    if (*done_flag != 0) {
        return 0;
    }

    if (F5_PTR_GET(w->str_start, u8) != text) {
        F5_PTR_SET(w->str_start, u8, text);
        F5_PTR_SET(w->str_ptr, u8, text);
        w->delay = 1;
    }

    w->delay--;
    if (w->delay != 0) {
        return 0;
    }

    w->delay = char_delay;
    printed = 0;
    while (*F5_PTR_GET(w->str_ptr, u8) != 0) {
        switch (*F5_PTR_GET(w->str_ptr, u8)) {
            case ']':
                w->buf.grid.col = 0;
                w->buf.grid.row++;
                break;
            case '[':
                w->delay = (*F5_PTR_ADD(w->str_ptr, u8, 1) - '0') * PC_TERM_DEC_HUNDREDS;
                w->delay += (*F5_PTR_ADD(w->str_ptr, u8, 1) - '0') * PC_TERM_DEC_TENS;
                w->delay += *F5_PTR_ADD(w->str_ptr, u8, 1) - '0';
                F5_PTR_POSTINC(w->str_ptr, u8);
                return 0;
            case '^':
                F5_PTR_POSTINC(w->str_ptr, u8);
                {
                    u8 n = (*F5_PTR_GET(w->str_ptr, u8) - '0') * PC_TERM_DEC_TENS;
                    F5_PTR_POSTINC(w->str_ptr, u8);
                    n += *F5_PTR_GET(w->str_ptr, u8) - '0';
                    w->buf.grid.col -= n;
                }
                break;
            case '|':
                F5_PTR_POSTINC(w->str_ptr, u8);
                w->color = *F5_PTR_GET(w->str_ptr, u8) - '0';
                break;
            default:
                printed = 1;
                {
                    s32 off = w->buf.grid.row * PC_TERM_GRID_COLS + (s32)(w->buf.grid.chars[0] - w->buf.raw);
                    (w->buf.raw + off)[w->buf.grid.col] = *F5_PTR_GET(w->str_ptr, u8);
                    off = w->buf.grid.row * PC_TERM_GRID_COLS + (s32)(w->buf.grid.colors[0] - w->buf.raw);
                    (w->buf.raw + off)[w->buf.grid.col] = w->color;
                }
                w->blink_timer = PC_TERM_BLINK_RESET_TICKS;
                w->buf.grid.col++;
                break;
        }
        if (w->buf.grid.col >= PC_TERM_GRID_COLS) {
            w->buf.grid.col = 0;
            w->buf.grid.row++;
        }
        if (w->buf.grid.row >= PC_TERM_GRID_ROWS) {
            w->buf.grid.row--;
            pc_term_scroll_text_up();
        }
        sndmgr_queue_sfx_3d(PC_TERM_SFX_CURSOR, NULL);
        F5_PTR_POSTINC(w->str_ptr, u8);
        if (char_delay != 0 && printed != 0) {
            return 0;
        }
    }

    F5_PTR_SET(w->str_start, u8, NULL);
    *done_flag = 1;
    return 1;
}

s32 pc_term_put_char_at_cursor(s32 ch) {
    PcTermStreamWork *w = (PcTermStreamWork *)F5_PTR_GET(g_pc_term_work_ptr, void);
    s32 row_ofs;

    row_ofs = w->buf.grid.row * PC_TERM_GRID_COLS;
    w->buf.grid.chars[0][w->buf.grid.col + row_ofs] = (s8) ch;
    return row_ofs;
}

void pc_term_scroll_text_up(void) {
    u32 i;
    PcTermTextBufWork *p = (PcTermTextBufWork *)F5_PTR_GET(g_pc_term_work_ptr, void);

    for (i = 0; i < PC_TERM_SCROLL_ROWS_U; i++) {
        camutil_byte_copy(p->chars[i], p->chars[i + 1], PC_TERM_GRID_COLS);
        camutil_byte_copy(p->colors[i], p->colors[i + 1], PC_TERM_GRID_COLS);
    }
    for (i = 0; i < PC_TERM_GRID_COLS_U; i++) {
        p->chars[11][i] = PC_TERM_ASCII_SPACE;
        p->colors[11][i] = 0;
    }
}

void pc_term_clear_screen_buf(void) {
    PcTermClearBufWork *p;
    s8 *char_ptr;
    s8 *color_ptr;
    u32 idx;

    p = (PcTermClearBufWork *)F5_PTR_GET(g_pc_term_work_ptr, void);
    char_ptr = p->chars;
    color_ptr = p->colors;
    for (idx = 0; idx < PC_TERM_GRID_CELLS_U; idx++) {
        *char_ptr++ = PC_TERM_ASCII_SPACE;
        *color_ptr++ = 0;
    }
    p->cur_color = 0;
    p->row = 0;
    p->col = 0;
}

void pc_term_build_glyph_entries(s32 visible) {
    PcTermGlyphWork *s;
    PcTermGlyphSlot *cur;
    PcTermGlyphSlot *it;
    PcTermGlyphSlot *end;
    u8 *p1;
    u8 *p2;
    u32 x;

    prim_reset_rdp_cache();
    s = (PcTermGlyphWork *)F5_PTR_GET(g_pc_term_work_ptr, void);
    p1 = s->arr1;
    p2 = s->arr2;
    it = s->items;
    end = &s->items[360];
    cur = s->items;
    do {
        u32 ch, r, t;
        it++;
        x = *p1++ - PC_TERM_ASCII_SPACE;
        ch = (u16)x;
        cur->size_wh = PC_TERM_GLYPH_WH_PACKED;
        r = ch >> 5;
        t = r * 5;
        do { t <<= 9; } while (0);
        x = t | ((ch & BIT_MASK_5) * 8);
        cur->uv_clut = camutil_bswap32(x & PC_TERM_GLYPH_UV_MASK) + ((*p2++) << 5);
        cur->visible = visible;
        cur++;
    } while (it < end);
    x = s->col * 8 + PC_TERM_TEXT_WIN_X; s->cursor_x = x;
    s->cursor_y = s->row * PC_TERM_GLYPH_LINE_HEIGHT + PC_TERM_TEXT_WIN_Y;
    s->blink_timer = (s->blink_timer + 1) & BIT_MASK_5;
    s->cursor_clut = s->cur_color;
    if (visible != 0) {
        s->cursor_visible = s->blink_timer & PC_TERM_BLINK_VISIBLE_BIT;
    } else {
        s->cursor_visible = 0;
    }
    s->bg_visible = visible;
}

void pc_term_render_sprites(s32 sprite_count) {
    PcTermSprtPrim saved;
    TermRenderWork *base;
    PcTermSprtPrim *dst;
    PcTermSpriteSlot *src;
    PcTermSpriteSlot *end;
    PcTermSpriteSlot *mid;

    prim_reset_rdp_cache();
    base = (TermRenderWork *)F5_PTR_GET(g_pc_term_work_ptr, void);
    dst = (PcTermSprtPrim *)base->sprt_pools[((GameStateTermRenderView *)g_game_state)->frame_buf_idx];
    src = base->entries;
    end = src + sprite_count;
    mid = &base->cursor_entry;
    do {
        if (src->visible != 0) {
            u32 d = src->semi_trans << 24;
            u8 c = src->shade;
            u32 t = c + PC_TERM_SPRT_CMD_BASE_U;
            dst->rgba_cmd.word = d + t + (c << 8) + (c << 16);
            dst->xy_packed = src->xy_packed;
            dst->wh_packed = src->wh_packed;
            dst->uv_clut = src->uv_clut;
            if (src->semi_trans != 0) {
                dst->rgba_cmd.bytes.semi_flag = 2;
            } else {
                dst->rgba_cmd.bytes.semi_flag = 0;
            }
            F5_PTR_SET(dst->tex_ptr, void, &g_pc_term_font_tex);
            if (src == mid) {
                saved = *dst;
            } else {
                ((GameStateTermRenderView *)g_game_state)->ot_cursor = F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((GameStateTermRenderView *)g_game_state)->ot_cursor), dst, 0, 0));
            }
            dst++;
        }
        src++;
    } while (src < end);
    if (base->cursor_entry.visible != 0) {
        ((GameStateTermRenderView *)g_game_state)->ot_cursor = F5_PTR_ADDR(prim_draw_sprt(F5_PTR(void, ((GameStateTermRenderView *)g_game_state)->ot_cursor), &saved, 0, 0));
    }
    pc_term_render_delay_spin();
}

void pc_term_unpack_sprite_entry(PcTermSpriteUnpackEntry *dst, PcTermSpriteUnpackEntry *src) {
    dst->xy_packed = src->xy_packed;
    dst->wh_packed = src->wh_packed;
    dst->uv_clut.word = src->uv_clut.word + src->uv_clut.half.clut;
    dst->attr.flags_word = (src->attr.bytes.flags << PC_TERM_SHIFT_FLAGS) + (src->attr.bytes.semi_trans << PC_TERM_SHIFT_SEMI) + (src->attr.bytes.shade << PC_TERM_SHIFT_SHADE) + src->attr.bytes.visible;
}

s32 pc_term_render_delay_spin(void) {
    s32 spin_cnt;

    spin_cnt = 8;
    do {
        spin_cnt -= 1;
    } while (spin_cnt != 0);
}
