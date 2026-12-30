/* game/ui/font_render.c (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

#define FONT_POOL14_CAP             256
#define FONT_POOL8_CAP              1536
#define FONT_FLAG_PROPORTIONAL      0x4000
#define FONT_FLAG_LARGE_ASCII       0x200
#define FONT_ITEM_CLUT_MASK         0x30
#define FONT_STR_CLUT_MASK          0xF0
#define FONT_GLYPH_14_SIZE          14
#define FONT_GLYPH_14_HALF_ADV      7
#define FONT_LINE_HEIGHT_14         16
#define FONT_ATLAS_COLS_14          18
#define FONT_ATLAS_COLS_14_U        18U
#define FONT_ATLAS_V_OFF_BASE       28
#define FONT_ATLAS_V_OFF_EXT1       46
#define FONT_ATLAS_V_OFF_EXT3       60
#define FONT_KERN_TABLE_COUNT       87
#define FONT_ASCII_KERN_BASE        36
#define FONT_SPRT_TAG_14            0x64808080
#define FONT_SPRT_TAG_ASCII         RE2_BE4(0x80808000)
#define FONT_SPRT_TAG_8             0x74808080
#define FONT_SPRT_WH_14X14          0x000E000E
#define FONT_ASCII8_ROW_MASK        0xE0
#define FONT_ASCII8_TALL_V          0x10
#define FONT_ASCII8_CHAR_W          8
#define FONT_ASCII8_CHAR_H          8
#define FONT_ASCII8_TALL_H          11
#define FONT_PRINTF_QUEUE_WORDS     0x200
#define FONT_INIT_DELAY_ITERS       0x10
#define FONT_POOL8_WORD_OFF         0xA00
#define FONT_POOL14_INIT_COUNT      0x200
#define FONT_POOL8_INIT_COUNT       0x800
#define FONT_OT_HDR_14              0x04000000
#define FONT_OT_HDR_8               0x03000000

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
    RE2_PTR_CELL(void) tpage;
    u32 wh;
} FontGlyphSprite14;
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
    RE2_PTR_CELL(void) tpage;
    s16 w;
    s16 h;
} FontGlyphSprite8;
typedef struct {
    FontGlyphSprite14 spr14[512];
    FontGlyphSprite8 spr8[2048];
    RE2_PTR_CELL(FontGlyphSprite14) cur14;
    RE2_PTR_CELL(FontGlyphSprite8) cur8;
    s16 printf_entries[0x400];
    RE2_PTR_CELL(s16) printf_write_ptr;
    u8 msg_status;
    u8 demo_flag1;
    u8 demo_flag2;
    u8 item_id;
    s32 reserved_d010;
    RE2_PTR_CELL(u8) str_cur;
    RE2_PTR_CELL(u8) str_end;
    s32 reserved_d01c;
    u16 cursor_x;
    u16 cursor_y;
    u16 origin_x;
    u16 origin_y;
    u16 draw_flags;
} FontMsgWork;

extern s8 k_font_glyph_kern_width_table[];
extern s32 g_font_printf_queue_buf;
extern Re2GameState g_game_state;
extern u8 g_msg_work[];
extern u32 g_font_atlas_tex;

extern void *prim_draw_sprt_list(void *, void *, void *);
extern u8 *msg_get_item_name_ptr(u32);
extern s16 camutil_bswap16(s32);

u32 font_draw_ascii_8x8(u8 *entry_ptr, u32 packed_xy, FontMsgWork *queue);
u32 font_draw_ascii_14x14(u8 *entry_ptr, u32 packed_xy, FontMsgWork *queue);
void font_reset_sprite_pools(void);

void font_draw_msg_body(FontMsgWork *msg) {
    FontGlyphSprite14 *s4;
    FontGlyphSprite14 *end;
    u8 *p;
    u8 *saved_p;
    u32 s2;
    u32 flag;
    s16 clut;
    s32 adv;
    u32 c;

    s4 = RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14);
    end = &((FontMsgWork *)g_msg_work)->spr14[FONT_POOL14_CAP];
    p = RE2_PTR_GET(msg->str_cur, u8);
    clut = 0;
    msg->cursor_y = msg->origin_y;
    s2 = msg->origin_x | (msg->cursor_y << 16);
    flag = msg->draw_flags & FONT_FLAG_PROPORTIONAL;
    if (p != RE2_PTR_GET(msg->str_end, u8)) {
        do {
        u8 ch = *p;
        adv = FONT_GLYPH_14_SIZE;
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
            clut = (*p & BIT_MASK_4) << 7;
            p++;
            break;
        case FONT_CTRL_NEWLINE:
            p++;
            msg->cursor_y += FONT_LINE_HEIGHT_14;
            s2 = msg->origin_x | (msg->cursor_y << 16);
            break;
        case FONT_CTRL_PAGE_EXT1:
            p++;
            s4->v = (*p / FONT_ATLAS_COLS_14) * FONT_GLYPH_14_SIZE - FONT_ATLAS_V_OFF_EXT1;
            goto draw_char;
        case FONT_CTRL_PAGE_EXT2:
            p++;
            s4->v = (*p / FONT_ATLAS_COLS_14) * FONT_GLYPH_14_SIZE;
            goto draw_char;
        case FONT_CTRL_PAGE_EXT3:
            p++;
            s4->v = (*p / FONT_ATLAS_COLS_14) * FONT_GLYPH_14_SIZE - FONT_ATLAS_V_OFF_EXT3;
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
            s4->v = (*p / FONT_ATLAS_COLS_14) * FONT_GLYPH_14_SIZE + FONT_ATLAS_V_OFF_BASE;
draw_char:
            if (flag != 0) {
                c = *p;
                if (c < FONT_KERN_TABLE_COUNT && (u32)(p[-1] - FONT_CTRL_PAGE_EXT1) >= 3) {
                    s8 x;
                    c <<= 1;
                    x = k_font_glyph_kern_width_table[c];
                    s2 -= x;
                    adv = k_font_glyph_kern_width_table[c + 1] + x;
                }
            }
            s4->xy = RE2_IF_BE((s2 << 16) | (s2 >> 16), s2);
            s4->tag.word = FONT_SPRT_TAG_14;
            s4->u = (*p % FONT_ATLAS_COLS_14) * FONT_GLYPH_14_SIZE;
            s4->clut = clut;
            ((u8 *)s4)[3] = 0;
            RE2_PTR_SET(s4->tpage, void, &g_font_atlas_tex);
            s4->wh = FONT_SPRT_WH_14X14;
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
        } while (p != RE2_PTR_GET(msg->str_end, u8));
    }
done:
    if (RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14) != s4) {
        g_game_state.ot_cur = RE2_PTR_ADDR(prim_draw_sprt_list(RE2_PTR(void, g_game_state.ot_cur), RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14), s4));
    }
    RE2_PTR_SET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14, s4);
    msg->cursor_x = s2;
}

void font_draw_item_name(s32 pos_x, s32 pos_y, s32 draw_flags, u8 item_id) {
    FontGlyphSprite14 *p;
    FontGlyphSprite14 *end;
    s32 clut;
    u8 *str;
    u32 ch = item_id;
    u32 c;

    p = RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14);
    end = &((FontMsgWork *)g_msg_work)->spr14[FONT_POOL14_CAP];
    clut = (draw_flags & FONT_ITEM_CLUT_MASK) << 2;
    str = msg_get_item_name_ptr(ch);
    draw_flags &= FONT_FLAG_PROPORTIONAL;
    while (*str != FONT_CTRL_ITEM_END) {
        s32 adv = FONT_GLYPH_14_SIZE;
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
            do { p->v = (*str / FONT_ATLAS_COLS_14) * FONT_GLYPH_14_SIZE - FONT_ATLAS_V_OFF_EXT1; } while (0);
            break;
        case FONT_CTRL_PAGE_EXT2:
            str++;
            do { p->v = (*str / FONT_ATLAS_COLS_14) * FONT_GLYPH_14_SIZE; } while (0);
            break;
        case FONT_CTRL_PAGE_EXT3:
            str++;
            do { p->v = (*str / FONT_ATLAS_COLS_14) * FONT_GLYPH_14_SIZE - FONT_ATLAS_V_OFF_EXT3; } while (0);
            break;
        default:
            do { p->v = (*str / FONT_ATLAS_COLS_14) * FONT_GLYPH_14_SIZE + FONT_ATLAS_V_OFF_BASE; } while (0);
            if (draw_flags) {
                c = *str;
                if (c < FONT_KERN_TABLE_COUNT) {
                    s8 x;
                    c <<= 1;
                    x = k_font_glyph_kern_width_table[c];
                    pos_x -= x;
                    adv = k_font_glyph_kern_width_table[c + 1] + x;
                }
            }
            break;
        }
        p->tag.word = FONT_SPRT_TAG_14;
        p->xy = RE2_IF_BE((pos_y & HALFWORD_MASK) | (pos_x << 16), (pos_x & HALFWORD_MASK) | (pos_y << 16));
        p->wh = FONT_SPRT_WH_14X14;
        p->u = (*str % FONT_ATLAS_COLS_14) * FONT_GLYPH_14_SIZE;
        p->tag.bytes.code = 0;
        p->clut = clut;
        RE2_PTR_SET(p->tpage, void, &g_font_atlas_tex);
        p++;
        if (p == end) {
            break;
        }
        str++;
        pos_x += adv;
    }
    if (RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14) != p) {
        g_game_state.ot_cur = RE2_PTR_ADDR(prim_draw_sprt_list(RE2_PTR(void, g_game_state.ot_cur), RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14), p));
    }
    RE2_PTR_SET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14, p);
}

void font_draw_encoded_str(s32 pos_x, s32 pos_y, u8 *str, s32 draw_flags) {
    FontGlyphSprite14 *p;
    FontGlyphSprite14 *end;
    u32 raw;
    s32 clut;
    s32 prop;
    u8 c;

    raw = draw_flags & FONT_STR_CLUT_MASK;
    prop = draw_flags & FONT_FLAG_PROPORTIONAL;
    p = RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14);
    c = *str;
    end = &((FontMsgWork *)g_msg_work)->spr14[FONT_POOL14_CAP];
    clut = raw << 3;
    if (c != FONT_CTRL_END) {
        do {
            s32 adv = FONT_GLYPH_14_SIZE;
            if (c != 0) {
                switch (*str) {
                case FONT_CTRL_HALF_SPACE:
                    pos_x += FONT_GLYPH_14_HALF_ADV;
                    goto next;
                case FONT_CTRL_PAGE_EXT1:
                    str++;
                    p->v = (u8)(*str / FONT_ATLAS_COLS_14_U) * FONT_GLYPH_14_SIZE - FONT_ATLAS_V_OFF_EXT1;
                    break;
                case FONT_CTRL_PAGE_EXT2:
                    str++;
                    p->v = (u8)(*str / FONT_ATLAS_COLS_14_U) * FONT_GLYPH_14_SIZE;
                    break;
                case FONT_CTRL_PAGE_EXT3:
                    str++;
                    p->v = (u8)(*str / FONT_ATLAS_COLS_14_U) * FONT_GLYPH_14_SIZE - FONT_ATLAS_V_OFF_EXT3;
                    break;
                case FONT_CTRL_NOP:
                    goto next;
                case FONT_CTRL_ITEM_END:
                case FONT_CTRL_END:
                    return;
                default:
                    do { do { p->v = (u8)(*str / FONT_ATLAS_COLS_14_U) * FONT_GLYPH_14_SIZE + FONT_ATLAS_V_OFF_BASE; } while (0); } while (0);
                    if ((RE2_PTR_ADDR(str) << 1) & 1U) { prop = 1; }
                    if (prop != 0) {
                        raw = *str;
                        if (raw < FONT_KERN_TABLE_COUNT) {
                            raw *= 2;
                            pos_x -= k_font_glyph_kern_width_table[raw];
                            adv = k_font_glyph_kern_width_table[raw + 1] + k_font_glyph_kern_width_table[raw];
                        }
                    }
                    break;
                }
                {
                    u8 u;
                    p->tag.word = FONT_SPRT_TAG_14;
                    p->wh = FONT_SPRT_WH_14X14;
                    p->xy = RE2_IF_BE(pos_y | (pos_x << 16), (pos_x & HALFWORD_MASK) | (pos_y << 16));
                    u = (u8)(*str % FONT_ATLAS_COLS_14_U) * FONT_GLYPH_14_SIZE;
                    p->tag.bytes.code = 0;
                    p->clut = clut;
                    p->u = u;
                    RE2_PTR_SET(p->tpage, void, &g_font_atlas_tex);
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
        } while (c != FONT_CTRL_END);
    }
    if (RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14) != p) {
        g_game_state.ot_cur = RE2_PTR_ADDR(prim_draw_sprt_list(RE2_PTR(void, g_game_state.ot_cur), RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14), p));
    }
    RE2_PTR_SET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14, p);
}

void font_flush_printf_queue(FontMsgWork *queue) {
    if (RE2_PTR_GET(queue->printf_write_ptr, s16) != queue->printf_entries) {
        s16 *p = queue->printf_entries;
        s16 *end = RE2_PTR_GET(queue->printf_write_ptr, s16);
        do {
            s32 val = (s16)camutil_bswap16(*p++);
            val += camutil_bswap16(*p++) << 16;
            if (camutil_bswap16(*p) & FONT_FLAG_LARGE_ASCII) {
                p = RE2_PTR(s16, font_draw_ascii_14x14((u8 *)p, val, queue));
            } else {
                p = RE2_PTR(s16, font_draw_ascii_8x8((u8 *)p, val, queue));
            }
        } while (RE2_PTR_ADDR(p) < RE2_PTR_ADDR(end));
    }
}

u32 font_draw_ascii_8x8(u8 *entry_ptr, u32 packed_xy, FontMsgWork *queue) {
    FontGlyphSprite8 *p;
    FontGlyphSprite8 *end;
    s32 t;
    s16 clut;
    u8 *s;

    p = RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur8, FontGlyphSprite8);
    end = &((FontMsgWork *)g_msg_work)->spr8[FONT_POOL8_CAP - 512];
    if (p == end) {
        return RE2_PTR_ADDR(queue->printf_write_ptr);
    }
    t = camutil_bswap16(*(s16 *)entry_ptr);
    {
        u32 hi = ((u32)t >> 8) & 1;
        u32 lo = (u32)(t & FONT_STR_CLUT_MASK) >> 3;
        clut = (lo + hi) << 6;
    }
    s = entry_ptr + 2;
    do {
        if (*s != ' ') {
            s32 ch;
            p->tag.word = FONT_SPRT_TAG_ASCII;
            p->tag.bytes.code = 0;
            p->xy = RE2_IF_BE((packed_xy << 16) | (packed_xy >> 16), packed_xy);
            ch = *s - ' ';
            p->uv.half = camutil_bswap16(((ch & BIT_MASK_5) * FONT_ASCII8_CHAR_W) | ((ch & FONT_ASCII8_ROW_MASK) << 6));
            if (p->uv.bytes.v == FONT_ASCII8_TALL_V) {
                p->h = FONT_ASCII8_TALL_H;
            } else {
                p->h = FONT_ASCII8_CHAR_H;
            }
            p->w = FONT_ASCII8_CHAR_W;
            p->clut = clut;
            RE2_PTR_SET(p->tpage, void, &g_font_atlas_tex);
            p++;
            if (p == end) {
                break;
            }
        }
        s++;
        packed_xy += FONT_ASCII8_CHAR_W;
    } while (*s != 0);
    if (RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur8, FontGlyphSprite8) != p) {
        g_game_state.ot_cur = RE2_PTR_ADDR(prim_draw_sprt_list(RE2_PTR(void, g_game_state.ot_cur), RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur8, FontGlyphSprite8), p));
    }
    RE2_PTR_SET(((FontMsgWork *)g_msg_work)->cur8, FontGlyphSprite8, p);
    return (RE2_PTR_ADDR(s + 2) >> 1) * 2;
}

u32 font_draw_ascii_14x14(u8 *entry_ptr, u32 packed_xy, FontMsgWork *queue) {
    FontGlyphSprite14 *p;
    FontGlyphSprite14 *end;
    s32 t;
    s32 prop;
    s16 clut;
    u8 *s;

    p = RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14);
    end = &((FontMsgWork *)g_msg_work)->spr14[FONT_POOL14_CAP];
    if (p == end) {
        return RE2_PTR_ADDR(queue->printf_write_ptr);
    }
    t = camutil_bswap16(*(s16 *)entry_ptr);
    s = entry_ptr + 2;
    {
        u32 hi;
        do { hi = ((u32)t >> 8) & 1; } while (0);
        prop = t & FONT_FLAG_PROPORTIONAL;
        clut = ((((u32)t & FONT_STR_CLUT_MASK) >> 3) + hi) << 6;
    }
    do {
        s32 adv = FONT_GLYPH_14_SIZE;
        if (*s != ' ') {
            if (prop != 0) {
                u32 idx = *s - FONT_ASCII_KERN_BASE;
                if (idx < FONT_KERN_TABLE_COUNT) {
                    s8 b0, b1;
                    idx <<= 1;
                    b0 = k_font_glyph_kern_width_table[idx];
                    b1 = k_font_glyph_kern_width_table[idx + 1];
                    packed_xy -= b0;
                    adv = b1 + b0;
                }
            }
            p->tag.word = FONT_SPRT_TAG_ASCII;
            p->tag.bytes.code = 0;
            p->xy = RE2_IF_BE((packed_xy << 16) | (packed_xy >> 16), packed_xy);
            p->u = (u8)(*s % FONT_ATLAS_COLS_14_U) * FONT_GLYPH_14_SIZE;
            p->v = (u8)(*s / FONT_ATLAS_COLS_14_U) * FONT_GLYPH_14_SIZE;
            p->clut = clut;
            p->wh = FONT_SPRT_WH_14X14;
            RE2_PTR_SET(p->tpage, void, &g_font_atlas_tex);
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
    if (RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14) != p) {
        g_game_state.ot_cur = RE2_PTR_ADDR(prim_draw_sprt_list(RE2_PTR(void, g_game_state.ot_cur), RE2_PTR_GET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14), p));
    }
    RE2_PTR_SET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14, p);
    return (RE2_PTR_ADDR(s + 2) >> 1) * 2;
}

void font_clear_printf_queue(void) {
    s32 *dst;
    s32 count;

    dst = &g_font_printf_queue_buf;
    count = FONT_PRINTF_QUEUE_WORDS;
    do {
        *dst = 0;
        count -= 1;
        dst += 1;
    } while (count != 0);
    RE2_PTR_SET(((Re2MsgWork *)g_msg_work)->printf_cursor, s32, &g_font_printf_queue_buf);
}

void font_init_sprite_pools(void) {
    s32 *pool14_ptr;
    s32 *pool8_ptr;
    s32 pool14_cnt;
    s32 pool8_cnt;
    s32 delay_cnt;

    delay_cnt = FONT_INIT_DELAY_ITERS;
    do {
        delay_cnt -= 1;
    } while (delay_cnt != 0);
    pool14_ptr = (s32 *)g_msg_work;
    pool8_ptr = (s32 *)g_msg_work + FONT_POOL8_WORD_OFF;
    pool14_cnt = FONT_POOL14_INIT_COUNT;
    pool8_cnt = FONT_POOL8_INIT_COUNT;
    do {
        pool14_ptr[0] = FONT_OT_HDR_14;
        pool14_ptr[1] = FONT_SPRT_TAG_14;
        pool14_ptr += 5;
        pool14_cnt -= 1;
    } while (pool14_cnt != 0);
    do {
        pool8_ptr[0] = FONT_OT_HDR_8;
        pool8_ptr[1] = FONT_SPRT_TAG_8;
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
    RE2_PTR_SET(((FontMsgWork *)g_msg_work)->cur14, FontGlyphSprite14, &((FontMsgWork *)g_msg_work)->spr14[0]);
    RE2_PTR_SET(((FontMsgWork *)g_msg_work)->cur8, FontGlyphSprite8, &((FontMsgWork *)g_msg_work)->spr8[0]);
}
