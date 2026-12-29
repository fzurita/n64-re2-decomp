/* game/ui/font_render.c (9 TUs, profile=gcc281_o2_asn64) */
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

u32 font_draw_ascii_8x8(u8 *entry_ptr, u32 packed_xy, FontPrintfQueue8 *queue);
u32 font_draw_ascii_14x14(u8 *entry_ptr, u32 packed_xy, FontPrintfQueue14 *queue);
void font_reset_sprite_pools(void);

void font_draw_msg_body(FontMsgState *msg) {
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
    p = msg->str_cur;
    clut = 0;
    msg->cursor_y = msg->origin_y;
    s2 = msg->origin_x | (msg->cursor_y << 16);
    flag = msg->draw_flags & 0x4000;
    if (p != msg->str_end) {
        do {
        u8 ch = *p;
        adv = 14;
        if (ch == 0) {
            goto case_0;
        }
        switch (ch) {
        case FONT_CTRL_RESET_WAIT:
            msg->cursor_y = msg->origin_y;
        case FONT_CTRL_PAGE_WAIT:
            p++;
        case FONT_CTRL_END:
            p++;
            msg->cursor_y = msg->origin_y;
            break;
        case FONT_CTRL_COLOR:
            p++;
            clut = (*p & 0xF) << 7;
            p++;
            break;
        case FONT_CTRL_NEWLINE:
            p++;
            msg->cursor_y += 16;
            s2 = msg->origin_x | (msg->cursor_y << 16);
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
            c = (*p != 0) ? *p : msg->item_id;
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
        } while (p != msg->str_end);
    }
done:
    if (((FontMsgSpritePool *)g_msg_work)->cur != s4) {
        g_game_state.ovl0_dl_ptr = prim_draw_sprt_list(g_game_state.ovl0_dl_ptr, ((FontMsgSpritePool *)g_msg_work)->cur, s4);
    }
    ((FontMsgSpritePool *)g_msg_work)->cur = s4;
    msg->cursor_x = s2;
}

void font_draw_item_name(s32 pos_x, s32 pos_y, s32 draw_flags, u8 item_id) {
    FontItemSprite *p;
    FontItemSprite *end;
    s32 clut;
    u8 *str;
    u32 ch = item_id;
    u32 c;

    p = ((FontItemSpritePool *)g_msg_work)->cur;
    end = &((FontItemSpritePool *)g_msg_work)->spr[256];
    clut = (draw_flags & 0x30) << 2;
    str = msg_get_item_name_ptr(ch);
    draw_flags &= 0x4000;
    while (*str != 0xF7) {
        s32 adv = 0xE;
        switch (*str) {
        case FONT_CTRL_SPACE:
            if (draw_flags) {
                pos_x -= k_font_glyph_kern_width_table[0];
                adv = k_font_glyph_kern_width_table[1] + k_font_glyph_kern_width_table[0];
            }
            str++;
            pos_x += adv;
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
            if (draw_flags) {
                c = *str;
                if (c < 0x57) {
                    s8 x;
                    c <<= 1;
                    x = k_font_glyph_kern_width_table[c];
                    pos_x -= x;
                    adv = k_font_glyph_kern_width_table[c + 1] + x;
                }
            }
            break;
        }
        p->tag.w = 0x64808080;
        p->xy = (pos_y & 0xFFFF) | (pos_x << 16);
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
        pos_x += adv;
    }
    if (((FontItemSpritePool *)g_msg_work)->cur != p) {
        g_game_state.ovl0_dl_ptr = prim_draw_sprt_list(g_game_state.ovl0_dl_ptr, ((FontItemSpritePool *)g_msg_work)->cur, p);
    }
    ((FontItemSpritePool *)g_msg_work)->cur = p;
}

void font_draw_encoded_str(s32 pos_x, s32 pos_y, u8 *str, s32 draw_flags) {
    FontGlyphSprite14 *p;
    FontGlyphSprite14 *end;
    u32 raw;
    s32 clut;
    s32 prop;
    u8 c;

    raw = draw_flags & 0xF0;
    prop = draw_flags & 0x4000;
    p = ((FontGlyphSpritePool14 *)g_msg_work)->ptr;
    c = *str;
    end = &((FontGlyphSpritePool14 *)g_msg_work)->arr[256];
    clut = raw << 3;
    if (c != 0xFE) {
        do {
            s32 adv = 14;
            if (c != 0) {
                switch (*str) {
                case FONT_CTRL_HALF_SPACE:
                    pos_x += 7;
                    goto next;
                case FONT_CTRL_PAGE_EXT1:
                    str++;
                    p->v = (u8)(*str / 18U) * 14 - 0x2E;
                    break;
                case FONT_CTRL_PAGE_EXT2:
                    str++;
                    p->v = (u8)(*str / 18U) * 14;
                    break;
                case FONT_CTRL_PAGE_EXT3:
                    str++;
                    p->v = (u8)(*str / 18U) * 14 - 0x3C;
                    break;
                case FONT_CTRL_NOP:
                    goto next;
                case FONT_CTRL_ITEM_END:
                case FONT_CTRL_END:
                    return;
                default:
                    do { do { p->v = (u8)(*str / 18U) * 14 + 0x1C; } while (0); } while (0);
                    if (((u32)str << 1) & 1U) { prop = 1; }
                    if (prop != 0) {
                        raw = *str;
                        if (raw < 87) {
                            raw *= 2;
                            pos_x -= k_font_glyph_kern_width_table[raw];
                            adv = k_font_glyph_kern_width_table[raw + 1] + k_font_glyph_kern_width_table[raw];
                        }
                    }
                    break;
                }
                {
                    u8 u;
                    p->tag.word = 0x64808080;
                    p->wh = 0x000E000E;
                    p->xy = pos_y | (pos_x << 16);
                    u = (u8)(*str % 18U) * 14;
                    p->tag.bytes.code = 0;
                    p->clut = clut;
                    p->u = u;
                    p->tpage = &g_font_atlas_tex;
                }
                p++;
                if (p == end) {
                    break;
                }
                pos_x += adv;
            } else {
                if (prop != 0) {
                    pos_x -= k_font_glyph_kern_width_table[0];
                    adv = k_font_glyph_kern_width_table[1] + k_font_glyph_kern_width_table[0];
                }
                pos_x += adv;
            }
        next:
            str++;
            c = *str;
        } while (c != 0xFE);
    }
    if (((FontGlyphSpritePool14 *)g_msg_work)->ptr != p) {
        g_game_state.ovl0_dl_ptr = prim_draw_sprt_list(g_game_state.ovl0_dl_ptr, ((FontGlyphSpritePool14 *)g_msg_work)->ptr, p);
    }
    ((FontGlyphSpritePool14 *)g_msg_work)->ptr = p;
}

void font_flush_printf_queue(FontPrintfQueue *queue) {
    if (queue->write_ptr != queue->entries) {
        s16 *p = queue->entries;
        s16 *end = queue->write_ptr;
        do {
            s32 val = (s16)camutil_bswap16(*p++);
            val += camutil_bswap16(*p++) << 16;
            if (camutil_bswap16(*p) & 0x200) {
                p = font_draw_ascii_14x14(p, val, queue);
            } else {
                p = font_draw_ascii_8x8(p, val, queue);
            }
        } while ((u32)p < (u32)end);
    }
}

u32 font_draw_ascii_8x8(u8 *entry_ptr, u32 packed_xy, FontPrintfQueue8 *queue) {
    FontGlyphSprite8 *p;
    FontGlyphSprite8 *end;
    s32 t;
    s16 clut;
    u8 *s;

    p = ((FontGlyphSpritePool8 *)g_msg_work)->ptr;
    end = &((FontGlyphSpritePool8 *)g_msg_work)->arr[1536];
    if (p == end) {
        return queue->write_ptr;
    }
    t = camutil_bswap16(*(s16 *)entry_ptr);
    {
        u32 hi = ((u32)t >> 8) & 1;
        u32 lo = (u32)(t & 0xF0) >> 3;
        clut = (lo + hi) << 6;
    }
    s = entry_ptr + 2;
    do {
        if (*s != ' ') {
            s32 ch;
            p->tag.word = 0x80808000;
            p->tag.bytes.code = 0;
            p->xy = (packed_xy << 16) | (packed_xy >> 16);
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
        packed_xy += 8;
    } while (*s != 0);
    if (((FontGlyphSpritePool8 *)g_msg_work)->ptr != p) {
        g_game_state.ovl0_dl_ptr = prim_draw_sprt_list(g_game_state.ovl0_dl_ptr, ((FontGlyphSpritePool8 *)g_msg_work)->ptr, p);
    }
    ((FontGlyphSpritePool8 *)g_msg_work)->ptr = p;
    return ((u32)(s + 2) >> 1) * 2;
}

u32 font_draw_ascii_14x14(u8 *entry_ptr, u32 packed_xy, FontPrintfQueue14 *queue) {
    FontGlyphSprite14 *p;
    FontGlyphSprite14 *end;
    s32 t;
    s32 prop;
    s16 clut;
    u8 *s;

    p = ((FontGlyphSpritePool14 *)g_msg_work)->ptr;
    end = &((FontGlyphSpritePool14 *)g_msg_work)->arr[256];
    if (p == end) {
        return queue->write_ptr;
    }
    t = camutil_bswap16(*(s16 *)entry_ptr);
    s = entry_ptr + 2;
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
                    packed_xy -= b0;
                    adv = b1 + b0;
                }
            }
            p->tag.word = 0x80808000;
            p->tag.bytes.code = 0;
            p->xy = (packed_xy << 16) | (packed_xy >> 16);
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
                packed_xy -= k_font_glyph_kern_width_table[0];
                adv = k_font_glyph_kern_width_table[1] + k_font_glyph_kern_width_table[0];
            }
        }
        s++;
        packed_xy += adv;
    } while (*s != 0);
    if (((FontGlyphSpritePool14 *)g_msg_work)->ptr != p) {
        g_game_state.ovl0_dl_ptr = prim_draw_sprt_list(g_game_state.ovl0_dl_ptr, ((FontGlyphSpritePool14 *)g_msg_work)->ptr, p);
    }
    ((FontGlyphSpritePool14 *)g_msg_work)->ptr = p;
    return ((u32)(s + 2) >> 1) * 2;
}

void font_clear_printf_queue(void) {
    s32 *dst;
    s32 count;

    dst = &g_font_printf_queue_buf;
    count = 0x200;
    do {
        *dst = 0;
        count -= 1;
        dst += 1;
    } while (count != 0);
    ((FontPrintfQueueWork *)g_msg_work)->ptr = &g_font_printf_queue_buf;
}

void font_init_sprite_pools(void) {
    s32 *pool14_ptr;
    s32 *pool8_ptr;
    s32 pool14_cnt;
    s32 pool8_cnt;
    s32 delay_cnt;

    delay_cnt = 0x10;
    do {
        delay_cnt -= 1;
    } while (delay_cnt != 0);
    pool14_ptr = (s32 *)g_msg_work;
    pool8_ptr = (s32 *)g_msg_work + 0xA00;
    pool14_cnt = 0x200;
    pool8_cnt = 0x800;
    do {
        pool14_ptr[0] = 0x04000000;
        pool14_ptr[1] = 0x64808080;
        pool14_ptr += 5;
        pool14_cnt -= 1;
    } while (pool14_cnt != 0);
    do {
        pool8_ptr[0] = 0x03000000;
        pool8_ptr[1] = 0x74808080;
        pool8_ptr += 4;
        pool8_cnt -= 1;
    } while (pool8_cnt != 0);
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
