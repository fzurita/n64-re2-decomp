/* ovl01/game/font_render.c (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef enum FontCtrlCode {
    FONT_CTRL_SPACE      = 0x00,
    FONT_CTRL_PAGE_EXT1  = 0xEE,
    FONT_CTRL_PAGE_EXT2  = 0xEF,
    FONT_CTRL_PAGE_EXT3  = 0xF0,
    FONT_CTRL_NOP        = 0xF5,
    FONT_CTRL_HALF_SPACE = 0xF6,
    FONT_CTRL_ITEM_END   = 0xF7,
    FONT_CTRL_ITEM_NAME  = 0xF8,
    FONT_CTRL_COLOR      = 0xF9,
    FONT_CTRL_PAGE_WAIT  = 0xFA,
    FONT_CTRL_NEWLINE    = 0xFC,
    FONT_CTRL_RESET_WAIT = 0xFD,
    FONT_CTRL_END        = 0xFE
} FontCtrlCode;

typedef struct {
    u32 tag;
    s32 xy;
    u8 u;
    s8 v;
    s16 clut;
    void *tpage;
    u32 wh;
} FontMsgSprite;
typedef struct {
    u8 pad0[0xD00F];
    u8 item_id;
    u8 padD010[4];
    u8 *str_cur;
    u8 *str_end;
    u8 padD01C[4];
    u16 cursor_x;
    u16 cursor_y;
    u16 origin_x;
    u16 origin_y;
    u16 draw_flags;
} FontMsgState;
typedef struct {
    FontMsgSprite spr[256];
    u8 pad0[0xB400];
    FontMsgSprite *cur;
} FontMsgSpritePool;
typedef struct {
    u8 pad0[0x18204];
    s32 ovl0_dl_ptr;
} FontMsgGameState;
typedef struct {
    union {
        s32 w;
        struct {
            u8 b0, b1, b2;
            s8 b3;
        } b;
    } tag;
    s32 xy;
    s8 u;
    s8 v;
    s16 clut;
    void *tex;
    s32 wh;
} FontItemSprite;
typedef struct {
    FontItemSprite spr[256];
    u8 pad[0xB400];
    FontItemSprite *cur;
} FontItemSpritePool;
typedef struct {
    u8 pad[0x18204];
    s32 ot;
} FontItemGameState;
typedef struct {
    union {
        u32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 code;
        } bytes;
    } tag;
    u32 xy;
    u8 u;
    u8 v;
    s16 clut;
    void *tpage;
    u32 wh;
} FontGlyphSprite14;
typedef struct {
    FontGlyphSprite14 arr[256];
    u8 pad1400[0xB400];
    FontGlyphSprite14 *ptr;
} FontGlyphSpritePool14;
typedef struct {
    u8 pad0[0x18204];
    s32 ovl0_dl_ptr;
} FontRenderGameState;
typedef struct {
    u8 pad0[0xC808];
    s16 entries[0x400];
    s16 *write_ptr;
} FontPrintfQueue;
typedef struct {
    union {
        u32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 code;
        } bytes;
    } tag;
    u32 xy;
    union {
        s16 half;
        struct {
            u8 u;
            u8 v;
        } bytes;
    } uv;
    s16 clut;
    void *tpage;
    s16 w;
    s16 h;
} FontGlyphSprite8;
typedef struct {
    FontGlyphSprite8 arr[1536];
    u8 pad7800[0x5004];
    FontGlyphSprite8 *ptr;
} FontGlyphSpritePool8;
typedef struct {
    u8 pad0[0xD008];
    s32 write_ptr;
} FontPrintfQueue8;
typedef struct {
    u8 pad0[0xD008];
    s32 write_ptr;
} FontPrintfQueue14;
typedef struct {
    u8 pad[0xD008];
    s32 *ptr;
} FontPrintfQueueWork;
typedef struct {
    u8 buf0[0x2800];
    u8 buf1[0xA000];
    void *p0;
    void *p1;
} FontSpritePoolsReset;

extern s8 k_font_glyph_kern_width_table[];
extern s32 g_font_printf_queue_buf;
extern FontRenderGameState g_game_state;
extern u8 g_msg_work[];
extern u32 g_font_atlas_tex;

extern s32 prim_draw_sprt_list(s32, void *, void *);
extern u8 *msg_get_item_name_ptr(u32);
extern s16 camutil_bswap16(s32);

u32 font_draw_ascii_8x8(u8 *arg0, u32 arg1, FontPrintfQueue8 *arg2);
u32 font_draw_ascii_14x14(u8 *arg0, u32 arg1, FontPrintfQueue14 *arg2);
void font_reset_sprite_pools(void);

void font_draw_msg_body(FontMsgState *arg0) {
    FontMsgSprite *s4;
    FontMsgSprite *end;
    u8 *p;
    u8 *saved_p;
    u32 s2;
    u32 flag;
    s16 clut;
    s32 adv;
    u32 c;

    s4 = ((FontMsgSpritePool *)g_msg_work)->cur;
    end = &((FontMsgSpritePool *)g_msg_work)->spr[256];
    p = arg0->str_cur;
    clut = 0;
    arg0->cursor_y = arg0->origin_y;
    s2 = arg0->origin_x | (arg0->cursor_y << 16);
    flag = arg0->draw_flags & 0x4000;
    if (p != arg0->str_end) {
        do {
        u8 ch = *p;
        adv = 14;
        if (ch == 0) {
            goto case_0;
        }
        switch (ch) {
        case FONT_CTRL_RESET_WAIT:
            arg0->cursor_y = arg0->origin_y;
        case FONT_CTRL_PAGE_WAIT:
            p++;
        case FONT_CTRL_END:
            p++;
            arg0->cursor_y = arg0->origin_y;
            break;
        case FONT_CTRL_COLOR:
            p++;
            clut = (*p & 0xF) << 7;
            p++;
            break;
        case FONT_CTRL_NEWLINE:
            p++;
            arg0->cursor_y += 16;
            s2 = arg0->origin_x | (arg0->cursor_y << 16);
            break;
        case FONT_CTRL_PAGE_EXT1:
            p++;
            s4->v = (*p / 18) * 14 - 46;
            goto draw_char;
        case FONT_CTRL_PAGE_EXT2:
            p++;
            s4->v = (*p / 18) * 14;
            goto draw_char;
        case FONT_CTRL_PAGE_EXT3:
            p++;
            s4->v = (*p / 18) * 14 - 60;
            goto draw_char;
        case FONT_CTRL_ITEM_NAME:
            saved_p = p;
            p++;
            c = (*p != 0) ? *p : arg0->item_id;
            p = msg_get_item_name_ptr((u8)c);
            break;
        case FONT_CTRL_ITEM_END:
            p = saved_p + 2;
            break;
        default:
            s4->v = (*p / 18) * 14 + 28;
draw_char:
            if (flag != 0) {
                c = *p;
                if (c < 0x57 && (u32)(p[-1] - 0xEE) >= 3) {
                    s8 x;
                    c <<= 1;
                    x = k_font_glyph_kern_width_table[c];
                    s2 -= x;
                    adv = k_font_glyph_kern_width_table[c + 1] + x;
                }
            }
            s4->xy = (s2 << 16) | (s2 >> 16);
            s4->tag = 0x64808080;
            s4->u = (*p % 18) * 14;
            s4->clut = clut;
            ((u8 *)s4)[3] = 0;
            s4->tpage = &g_font_atlas_tex;
            s4->wh = 0x000E000E;
            s4++;
            if (s4 == end) {
                goto done;
            }
            goto advance;
        case FONT_CTRL_NOP:
            goto advance;
        }
        continue;
case_0:
        if (flag != 0) {
            s2 -= k_font_glyph_kern_width_table[0];
            adv = k_font_glyph_kern_width_table[1] + k_font_glyph_kern_width_table[0];
        }
advance:
            p++;
            s2 += adv;
        } while (p != arg0->str_end);
    }
done:
    if (((FontMsgSpritePool *)g_msg_work)->cur != s4) {
        g_game_state.ovl0_dl_ptr = prim_draw_sprt_list(g_game_state.ovl0_dl_ptr, ((FontMsgSpritePool *)g_msg_work)->cur, s4);
    }
    ((FontMsgSpritePool *)g_msg_work)->cur = s4;
    arg0->cursor_x = s2;
}

void font_draw_item_name(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    FontItemSprite *p;
    FontItemSprite *end;
    s32 clut;
    u8 *str;
    u32 ch = arg3;
    u32 c;

    p = ((FontItemSpritePool *)g_msg_work)->cur;
    end = &((FontItemSpritePool *)g_msg_work)->spr[256];
    clut = (arg2 & 0x30) << 2;
    str = msg_get_item_name_ptr(ch);
    arg2 &= 0x4000;
    while (*str != 0xF7) {
        s32 adv = 0xE;
        switch (*str) {
        case FONT_CTRL_SPACE:
            if (arg2) {
                arg0 -= k_font_glyph_kern_width_table[0];
                adv = k_font_glyph_kern_width_table[1] + k_font_glyph_kern_width_table[0];
            }
            str++;
            arg0 += adv;
            continue;
        case FONT_CTRL_PAGE_EXT1:
            str++;
            do { p->v = (*str / 18) * 14 - 46; } while (0);
            break;
        case FONT_CTRL_PAGE_EXT2:
            str++;
            do { p->v = (*str / 18) * 14; } while (0);
            break;
        case FONT_CTRL_PAGE_EXT3:
            str++;
            do { p->v = (*str / 18) * 14 - 60; } while (0);
            break;
        default:
            do { p->v = (*str / 18) * 14 + 28; } while (0);
            if (arg2) {
                c = *str;
                if (c < 0x57) {
                    s8 x;
                    c <<= 1;
                    x = k_font_glyph_kern_width_table[c];
                    arg0 -= x;
                    adv = k_font_glyph_kern_width_table[c + 1] + x;
                }
            }
            break;
        }
        p->tag.w = 0x64808080;
        p->xy = (arg1 & 0xFFFF) | (arg0 << 16);
        p->wh = 0xE000E;
        p->u = (*str % 18) * 14;
        p->tag.b.b3 = 0;
        p->clut = clut;
        p->tex = &g_font_atlas_tex;
        p++;
        if (p == end) {
            break;
        }
        str++;
        arg0 += adv;
    }
    if (((FontItemSpritePool *)g_msg_work)->cur != p) {
        g_game_state.ovl0_dl_ptr = prim_draw_sprt_list(g_game_state.ovl0_dl_ptr, ((FontItemSpritePool *)g_msg_work)->cur, p);
    }
    ((FontItemSpritePool *)g_msg_work)->cur = p;
}

void font_draw_encoded_str(s32 arg0, s32 arg1, u8 *arg2, s32 arg3) {
    FontGlyphSprite14 *p;
    FontGlyphSprite14 *end;
    u32 raw;
    s32 clut;
    s32 prop;
    u8 c;

    raw = arg3 & 0xF0;
    prop = arg3 & 0x4000;
    p = ((FontGlyphSpritePool14 *)g_msg_work)->ptr;
    c = *arg2;
    end = &((FontGlyphSpritePool14 *)g_msg_work)->arr[256];
    clut = raw << 3;
    if (c != 0xFE) {
        do {
            s32 adv = 14;
            if (c != 0) {
                switch (*arg2) {
                case FONT_CTRL_HALF_SPACE:
                    arg0 += 7;
                    goto next;
                case FONT_CTRL_PAGE_EXT1:
                    arg2++;
                    p->v = (u8)(*arg2 / 18U) * 14 - 0x2E;
                    break;
                case FONT_CTRL_PAGE_EXT2:
                    arg2++;
                    p->v = (u8)(*arg2 / 18U) * 14;
                    break;
                case FONT_CTRL_PAGE_EXT3:
                    arg2++;
                    p->v = (u8)(*arg2 / 18U) * 14 - 0x3C;
                    break;
                case FONT_CTRL_NOP:
                    goto next;
                case FONT_CTRL_ITEM_END:
                case FONT_CTRL_END:
                    return;
                default:
                    do { do { p->v = (u8)(*arg2 / 18U) * 14 + 0x1C; } while (0); } while (0);
                    if (((u32)arg2 << 1) & 1U) { prop = 1; }
                    if (prop != 0) {
                        raw = *arg2;
                        if (raw < 87) {
                            raw *= 2;
                            arg0 -= k_font_glyph_kern_width_table[raw];
                            adv = k_font_glyph_kern_width_table[raw + 1] + k_font_glyph_kern_width_table[raw];
                        }
                    }
                    break;
                }
                {
                    u8 u;
                    p->tag.word = 0x64808080;
                    p->wh = 0x000E000E;
                    p->xy = arg1 | (arg0 << 16);
                    u = (u8)(*arg2 % 18U) * 14;
                    p->tag.bytes.code = 0;
                    p->clut = clut;
                    p->u = u;
                    p->tpage = &g_font_atlas_tex;
                }
                p++;
                if (p == end) {
                    break;
                }
                arg0 += adv;
            } else {
                if (prop != 0) {
                    arg0 -= k_font_glyph_kern_width_table[0];
                    adv = k_font_glyph_kern_width_table[1] + k_font_glyph_kern_width_table[0];
                }
                arg0 += adv;
            }
        next:
            arg2++;
            c = *arg2;
        } while (c != 0xFE);
    }
    if (((FontGlyphSpritePool14 *)g_msg_work)->ptr != p) {
        g_game_state.ovl0_dl_ptr = prim_draw_sprt_list(g_game_state.ovl0_dl_ptr, ((FontGlyphSpritePool14 *)g_msg_work)->ptr, p);
    }
    ((FontGlyphSpritePool14 *)g_msg_work)->ptr = p;
}

void font_flush_printf_queue(FontPrintfQueue *arg0) {
    if (arg0->write_ptr != arg0->entries) {
        s16 *p = arg0->entries;
        s16 *end = arg0->write_ptr;
        do {
            s32 val = (s16)camutil_bswap16(*p++);
            val += camutil_bswap16(*p++) << 16;
            if (camutil_bswap16(*p) & 0x200) {
                p = font_draw_ascii_14x14(p, val, arg0);
            } else {
                p = font_draw_ascii_8x8(p, val, arg0);
            }
        } while ((u32)p < (u32)end);
    }
}

u32 font_draw_ascii_8x8(u8 *arg0, u32 arg1, FontPrintfQueue8 *arg2) {
    FontGlyphSprite8 *p;
    FontGlyphSprite8 *end;
    s32 t;
    s16 clut;
    u8 *s;

    p = ((FontGlyphSpritePool8 *)g_msg_work)->ptr;
    end = &((FontGlyphSpritePool8 *)g_msg_work)->arr[1536];
    if (p == end) {
        return arg2->write_ptr;
    }
    t = camutil_bswap16(*(s16 *)arg0);
    {
        u32 hi = ((u32)t >> 8) & 1;
        u32 lo = (u32)(t & 0xF0) >> 3;
        clut = (lo + hi) << 6;
    }
    s = arg0 + 2;
    do {
        if (*s != ' ') {
            s32 ch;
            p->tag.word = 0x80808000;
            p->tag.bytes.code = 0;
            p->xy = (arg1 << 16) | (arg1 >> 16);
            ch = *s - ' ';
            p->uv.half = camutil_bswap16(((ch & 0x1F) * 8) | ((ch & 0xE0) << 6));
            if (p->uv.bytes.v == 0x10) {
                p->h = 11;
            } else {
                p->h = 8;
            }
            p->w = 8;
            p->clut = clut;
            p->tpage = &g_font_atlas_tex;
            p++;
            if (p == end) {
                break;
            }
        }
        s++;
        arg1 += 8;
    } while (*s != 0);
    if (((FontGlyphSpritePool8 *)g_msg_work)->ptr != p) {
        g_game_state.ovl0_dl_ptr = prim_draw_sprt_list(g_game_state.ovl0_dl_ptr, ((FontGlyphSpritePool8 *)g_msg_work)->ptr, p);
    }
    ((FontGlyphSpritePool8 *)g_msg_work)->ptr = p;
    return ((u32)(s + 2) >> 1) * 2;
}

u32 font_draw_ascii_14x14(u8 *arg0, u32 arg1, FontPrintfQueue14 *arg2) {
    FontGlyphSprite14 *p;
    FontGlyphSprite14 *end;
    s32 t;
    s32 prop;
    s16 clut;
    u8 *s;

    p = ((FontGlyphSpritePool14 *)g_msg_work)->ptr;
    end = &((FontGlyphSpritePool14 *)g_msg_work)->arr[256];
    if (p == end) {
        return arg2->write_ptr;
    }
    t = camutil_bswap16(*(s16 *)arg0);
    s = arg0 + 2;
    {
        u32 hi;
        do { hi = ((u32)t >> 8) & 1; } while (0);
        prop = t & 0x4000;
        clut = ((((u32)t & 0xF0) >> 3) + hi) << 6;
    }
    do {
        s32 adv = 14;
        if (*s != ' ') {
            if (prop != 0) {
                u32 idx = *s - 36;
                if (idx < 87) {
                    s8 b0, b1;
                    idx <<= 1;
                    b0 = k_font_glyph_kern_width_table[idx];
                    b1 = k_font_glyph_kern_width_table[idx + 1];
                    arg1 -= b0;
                    adv = b1 + b0;
                }
            }
            p->tag.word = 0x80808000;
            p->tag.bytes.code = 0;
            p->xy = (arg1 << 16) | (arg1 >> 16);
            p->u = (u8)(*s % 18U) * 14;
            p->v = (u8)(*s / 18U) * 14;
            p->clut = clut;
            p->wh = 0x000E000E;
            p->tpage = &g_font_atlas_tex;
            p++;
            if (p == end) {
                break;
            }
        } else {
            if (prop != 0) {
                arg1 -= k_font_glyph_kern_width_table[0];
                adv = k_font_glyph_kern_width_table[1] + k_font_glyph_kern_width_table[0];
            }
        }
        s++;
        arg1 += adv;
    } while (*s != 0);
    if (((FontGlyphSpritePool14 *)g_msg_work)->ptr != p) {
        g_game_state.ovl0_dl_ptr = prim_draw_sprt_list(g_game_state.ovl0_dl_ptr, ((FontGlyphSpritePool14 *)g_msg_work)->ptr, p);
    }
    ((FontGlyphSpritePool14 *)g_msg_work)->ptr = p;
    return ((u32)(s + 2) >> 1) * 2;
}

void font_clear_printf_queue(void) {
    s32 *var_v0;
    s32 var_v1;

    var_v0 = &g_font_printf_queue_buf;
    var_v1 = 0x200;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 1;
    } while (var_v1 != 0);
    ((FontPrintfQueueWork *)g_msg_work)->ptr = &g_font_printf_queue_buf;
}

void font_init_sprite_pools(void) {
    s32 *var_v0_2;
    s32 *var_v1;
    s32 var_a0;
    s32 var_a1;
    s32 var_v0;

    var_v0 = 0x10;
    do {
        var_v0 -= 1;
    } while (var_v0 != 0);
    var_v0_2 = (s32 *)g_msg_work;
    var_v1 = (s32 *)g_msg_work + 0xA00;
    var_a0 = 0x200;
    var_a1 = 0x800;
    do {
        var_v0_2[0] = 0x04000000;
        var_v0_2[1] = 0x64808080;
        var_v0_2 += 5;
        var_a0 -= 1;
    } while (var_a0 != 0);
    do {
        var_v1[0] = 0x03000000;
        var_v1[1] = 0x74808080;
        var_v1 += 4;
        var_a1 -= 1;
    } while (var_a1 != 0);
    font_clear_printf_queue();
    font_reset_sprite_pools();
}

void font_reset_sprite_pools(void) {
    s32 i;
    for (i = 8; i != 0; i--) {
    }
    ((FontSpritePoolsReset *)g_msg_work)->p0 = &((FontSpritePoolsReset *)g_msg_work)->buf0[0];
    ((FontSpritePoolsReset *)g_msg_work)->p1 = &((FontSpritePoolsReset *)g_msg_work)->buf1[0];
}
