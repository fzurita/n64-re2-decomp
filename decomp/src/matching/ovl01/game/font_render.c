/* Merged Pure-C TU: ovl01/game/ovl01_mod_144 (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u32 tag;
    s32 xy;
    u8 u;
    s8 v;
    s16 clut;
    void *tpage;
    u32 wh;
} Sprt4bbf4;
typedef struct {
    u8 pad0[0xD00F];
    u8 fD00F;
    u8 padD010[4];
    u8 *fD014;
    u8 *fD018;
    u8 padD01C[4];
    u16 fD020;
    u16 fD022;
    u16 fD024;
    u16 fD026;
    u16 fD028;
} Msg4bbf4;
typedef struct {
    Sprt4bbf4 spr[256];
    u8 pad0[0xB400];
    Sprt4bbf4 *fC800;
} GfxBuf4bbf4;
typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
} Global4bbf4;
typedef struct {
    union {
        s32 w;
        struct {
            u8 b0, b1, b2;
            s8 b3;
        } b;
    } f_0x0;
    s32 xy;
    s8 u;
    s8 v;
    s16 clut;
    void *tex;
    s32 wh;
} Sprite20;
typedef struct {
    Sprite20 spr[256];
    u8 pad[0xB400];
    Sprite20 *cur;
} SprPool;
typedef struct {
    u8 pad[0x18204];
    s32 ot;
} SysC76B0;
typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 f09;
    s16 f0A;
    void *f0C;
    u32 f10;
} Sprt20;
typedef struct {
    Sprt20 arr[256];
    u8 pad1400[0xB400];
    Sprt20 *ptr;
} GlobalFE288;
typedef struct {
    u8 pad0[0x18204];
    s32 f18204;
} GlobalC76B0;
typedef struct {
    u8 pad0[0xC808];
    s16 fC808[0x400];
    s16 *fD008;
} S_arg0;
typedef struct {
    u32 f00;
    u32 f04;
    s16 f08;
    s16 f0A;
    void *f0C;
    s16 f10;
    s16 f12;
} Sprt20_u4;
typedef struct {
    Sprt20_u4 arr[1536];
    u8 pad7800[0x5004];
    Sprt20_u4 *ptr;
} GlobalFE288_u4;
typedef struct {
    u8 pad0[0xD008];
    s32 fD008;
} Arg2C564;
typedef struct {
    u8 pad0[0xD008];
    s32 fD008;
} Arg2C70C;
typedef struct {
    u8 pad[0xD008];
    s32 *ptr;
} Unk4c910;
typedef struct {
    u8 buf0[0x2800];
    u8 buf1[0xA000];
    void *p0;
    void *p1;
} S_8004c9d4;

extern s8 k_font_glyph_kern_width_table[];
extern s32 g_font_printf_queue_buf;

u32 font_draw_ascii_8x8(u8 *arg0, u32 arg1, Arg2C564 *arg2);
u32 font_draw_ascii_14x14(u8 *arg0, u32 arg1, Arg2C70C *arg2);
void font_reset_sprite_pools(void);

void font_draw_msg_body(Msg4bbf4 *arg0) {
    extern s32 prim_draw_sprt_list(s32, Sprt4bbf4 *, Sprt4bbf4 *);
    extern u8 *msg_get_item_name_ptr(u8);
    extern Global4bbf4 g_game_state;
    extern GfxBuf4bbf4 g_msg_work;
    extern u32 g_font_atlas_tex;

    Sprt4bbf4 *s4;
    Sprt4bbf4 *end;
    u8 *p;
    u8 *saved_p;
    u32 s2;
    u32 flag;
    s16 clut;
    s32 adv;
    u32 c;

    s4 = g_msg_work.fC800;
    end = &g_msg_work.spr[256];
    p = arg0->fD014;
    clut = 0;
    arg0->fD022 = arg0->fD026;
    s2 = arg0->fD024 | (arg0->fD022 << 16);
    flag = arg0->fD028 & 0x4000;
    if (p != arg0->fD018) {
        do {
        u8 ch = *p;
        adv = 14;
        if (ch == 0) {
            goto case_0;
        }
        switch (ch) {
        case 0xFD:
            arg0->fD022 = arg0->fD026;
        case 0xFA:
            p++;
        case 0xFE:
            p++;
            arg0->fD022 = arg0->fD026;
            break;
        case 0xF9:
            p++;
            clut = (*p & 0xF) << 7;
            p++;
            break;
        case 0xFC:
            p++;
            arg0->fD022 += 16;
            s2 = arg0->fD024 | (arg0->fD022 << 16);
            break;
        case 0xEE:
            p++;
            s4->v = (*p / 18) * 14 - 46;
            goto draw_char;
        case 0xEF:
            p++;
            s4->v = (*p / 18) * 14;
            goto draw_char;
        case 0xF0:
            p++;
            s4->v = (*p / 18) * 14 - 60;
            goto draw_char;
        case 0xF8:
            saved_p = p;
            p++;
            c = (*p != 0) ? *p : arg0->fD00F;
            p = msg_get_item_name_ptr((u8)c);
            break;
        case 0xF7:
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
        case 0xF5:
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
        } while (p != arg0->fD018);
    }
done:
    if (g_msg_work.fC800 != s4) {
        g_game_state.f18204 = prim_draw_sprt_list(g_game_state.f18204, g_msg_work.fC800, s4);
    }
    g_msg_work.fC800 = s4;
    arg0->fD020 = s2;
}

void font_draw_item_name(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    extern s32 prim_draw_sprt_list(s32, Sprite20 *, Sprite20 *);
    extern u8 *msg_get_item_name_ptr(u32);
    extern SysC76B0 g_game_state;
    extern SprPool g_msg_work;
    extern s32 g_font_atlas_tex;

    Sprite20 *p;
    Sprite20 *end;
    s32 clut;
    u8 *str;
    u32 ch = arg3;
    u32 c;

    p = g_msg_work.cur;
    end = &g_msg_work.spr[256];
    clut = (arg2 & 0x30) << 2;
    str = msg_get_item_name_ptr(ch);
    arg2 &= 0x4000;
    while (*str != 0xF7) {
        s32 adv = 0xE;
        switch (*str) {
        case 0x0:
            if (arg2) {
                arg0 -= k_font_glyph_kern_width_table[0];
                adv = k_font_glyph_kern_width_table[1] + k_font_glyph_kern_width_table[0];
            }
            str++;
            arg0 += adv;
            continue;
        case 0xEE:
            str++;
            do { p->v = (*str / 18) * 14 - 46; } while (0);
            break;
        case 0xEF:
            str++;
            do { p->v = (*str / 18) * 14; } while (0);
            break;
        case 0xF0:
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
        p->f_0x0.w = 0x64808080;
        p->xy = (arg1 & 0xFFFF) | (arg0 << 16);
        p->wh = 0xE000E;
        p->u = (*str % 18) * 14;
        p->f_0x0.b.b3 = 0;
        p->clut = clut;
        p->tex = &g_font_atlas_tex;
        p++;
        if (p == end) {
            break;
        }
        str++;
        arg0 += adv;
    }
    if (g_msg_work.cur != p) {
        g_game_state.ot = prim_draw_sprt_list(g_game_state.ot, g_msg_work.cur, p);
    }
    g_msg_work.cur = p;
}

void font_draw_encoded_str(s32 arg0, s32 arg1, u8 *arg2, s32 arg3) {
    extern s32 prim_draw_sprt_list(s32, Sprt20 *, Sprt20 *);
    extern GlobalC76B0 g_game_state;
    extern GlobalFE288 g_msg_work;
    extern s32 g_font_atlas_tex;

    Sprt20 *p;
    Sprt20 *end;
    u32 raw;
    s32 clut;
    s32 prop;
    u8 c;

    raw = arg3 & 0xF0;
    prop = arg3 & 0x4000;
    p = g_msg_work.ptr;
    c = *arg2;
    end = &g_msg_work.arr[256];
    clut = raw << 3;
    if (c != 0xFE) {
        do {
            s32 adv = 14;
            if (c != 0) {
                switch (*arg2) {
                case 0xF6:
                    arg0 += 7;
                    goto next;
                case 0xEE:
                    arg2++;
                    p->f09 = (u8)(*arg2 / 18U) * 14 - 0x2E;
                    break;
                case 0xEF:
                    arg2++;
                    p->f09 = (u8)(*arg2 / 18U) * 14;
                    break;
                case 0xF0:
                    arg2++;
                    p->f09 = (u8)(*arg2 / 18U) * 14 - 0x3C;
                    break;
                case 0xF5:
                    goto next;
                case 0xF7:
                case 0xFE:
                    return;
                default:
                    do { do { p->f09 = (u8)(*arg2 / 18U) * 14 + 0x1C; } while (0); } while (0);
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
                    p->f00 = 0x64808080;
                    p->f10 = 0x000E000E;
                    p->f04 = arg1 | (arg0 << 16);
                    u = (u8)(*arg2 % 18U) * 14;
                    *((u8 *)p + 3) = 0;
                    p->f0A = clut;
                    p->f08 = u;
                    p->f0C = &g_font_atlas_tex;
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
    if (g_msg_work.ptr != p) {
        g_game_state.f18204 = prim_draw_sprt_list(g_game_state.f18204, g_msg_work.ptr, p);
    }
    g_msg_work.ptr = p;
}

void font_flush_printf_queue(S_arg0 *arg0) {
    extern s32 camutil_bswap16(s32);

    if (arg0->fD008 != arg0->fC808) {
        s16 *p = arg0->fC808;
        s16 *end = arg0->fD008;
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

u32 font_draw_ascii_8x8(u8 *arg0, u32 arg1, Arg2C564 *arg2) {
    extern s32 prim_draw_sprt_list(s32, Sprt20_u4 *, Sprt20_u4 *);
    extern s16 camutil_bswap16(s32);
    extern GlobalC76B0 g_game_state;
    extern GlobalFE288_u4 g_msg_work;
    extern s32 g_font_atlas_tex;

    Sprt20_u4 *p;
    Sprt20_u4 *end;
    s32 t;
    s16 clut;
    u8 *s;

    p = g_msg_work.ptr;
    end = &g_msg_work.arr[1536];
    if (p == end) {
        return arg2->fD008;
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
            p->f00 = 0x80808000;
            *((u8 *)p + 3) = 0;
            p->f04 = (arg1 << 16) | (arg1 >> 16);
            ch = *s - ' ';
            p->f08 = camutil_bswap16(((ch & 0x1F) * 8) | ((ch & 0xE0) << 6));
            if (*((u8 *)p + 9) == 0x10) {
                p->f12 = 11;
            } else {
                p->f12 = 8;
            }
            p->f10 = 8;
            p->f0A = clut;
            p->f0C = &g_font_atlas_tex;
            p++;
            if (p == end) {
                break;
            }
        }
        s++;
        arg1 += 8;
    } while (*s != 0);
    if (g_msg_work.ptr != p) {
        g_game_state.f18204 = prim_draw_sprt_list(g_game_state.f18204, g_msg_work.ptr, p);
    }
    g_msg_work.ptr = p;
    return ((u32)(s + 2) >> 1) * 2;
}

u32 font_draw_ascii_14x14(u8 *arg0, u32 arg1, Arg2C70C *arg2) {
    extern s32 prim_draw_sprt_list(s32, Sprt20 *, Sprt20 *);
    extern s16 camutil_bswap16(s32);
    extern GlobalC76B0 g_game_state;
    extern GlobalFE288 g_msg_work;
    extern s32 g_font_atlas_tex;

    Sprt20 *p;
    Sprt20 *end;
    s32 t;
    s32 prop;
    s16 clut;
    u8 *s;

    p = g_msg_work.ptr;
    end = &g_msg_work.arr[256];
    if (p == end) {
        return arg2->fD008;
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
            p->f00 = 0x80808000;
            *((u8 *)p + 3) = 0;
            p->f04 = (arg1 << 16) | (arg1 >> 16);
            p->f08 = (u8)(*s % 18U) * 14;
            p->f09 = (u8)(*s / 18U) * 14;
            p->f0A = clut;
            p->f10 = 0x000E000E;
            p->f0C = &g_font_atlas_tex;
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
    if (g_msg_work.ptr != p) {
        g_game_state.f18204 = prim_draw_sprt_list(g_game_state.f18204, g_msg_work.ptr, p);
    }
    g_msg_work.ptr = p;
    return ((u32)(s + 2) >> 1) * 2;
}

void font_clear_printf_queue(void) {
    extern Unk4c910 g_msg_work;

    s32 *var_v0;
    s32 var_v1;

    var_v0 = &g_font_printf_queue_buf;
    var_v1 = 0x200;
    do {
        *var_v0 = 0;
        var_v1 -= 1;
        var_v0 += 1;
    } while (var_v1 != 0);
    g_msg_work.ptr = &g_font_printf_queue_buf;
}

void font_init_sprite_pools(void) {
    extern s32 g_msg_work[];

    s32 *var_v0_2;
    s32 *var_v1;
    s32 var_a0;
    s32 var_a1;
    s32 var_v0;

    var_v0 = 0x10;
    do {
        var_v0 -= 1;
    } while (var_v0 != 0);
    var_v0_2 = g_msg_work;
    var_v1 = g_msg_work + 0xA00;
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
    extern S_8004c9d4 g_msg_work;

    s32 i;
    for (i = 8; i != 0; i--) {
    }
    g_msg_work.p0 = &g_msg_work.buf0[0];
    g_msg_work.p1 = &g_msg_work.buf1[0];
}
