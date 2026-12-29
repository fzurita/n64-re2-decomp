/* Merged Pure-C TU: ovl01/game/ovl01_mod_243 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

enum ItemBoxSubState {
    ITEMBOX_SUB_INV_SELECT  = 0,
    ITEMBOX_SUB_BOX_SELECT  = 1,
    ITEMBOX_SUB_SCROLL_UP   = 2,
    ITEMBOX_SUB_SCROLL_DOWN = 3,
    ITEMBOX_SUB_TRANSFER    = 4,
    ITEMBOX_SUB_WAIT_MSG    = 5
};

enum ItemBoxSwapMode {
    ITEMBOX_SWAP_1X1 = 0,
    ITEMBOX_SWAP_1X2 = 1,
    ITEMBOX_SWAP_2X1 = 2,
    ITEMBOX_SWAP_2X2 = 3
};

typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} BoxSlotRaw;
typedef struct {
    u8 pad0[0x21818];
    BoxSlotRaw inv_slots[11];
    BoxSlotRaw box_slots[64];
} GameStateBoxInit;
typedef struct {
    u8 mode;
    s8 state;
    u8 pad2[0xA];
    u8 inv_cursor;
    u8 padD[0x17];
    u8 box_top_idx;
    s8 box_scroll_y;
} StatWorkBoxInit;
typedef struct {
    u8 pad[0x21818];
    struct {
        u8 pad0[2];
        u8 flag;
        u8 pad1;
    } inv_slots[256];
} GameStateBoxDraw;
typedef struct {
    u8 pad0[1];
    u8 state;
    u8 pad1[10];
    u8 inv_cursor;
    u8 pad2[9];
    u8 can_exit;
} StatWorkBoxDraw;
typedef struct {
    u8 pad0[0x1825C];
    u16 pad_repeat;
    u8 pad1[0xA];
    s32 pad_trigger;
} GameStatePad;
typedef struct {
    u8 mode;
    u8 state;
    u8 pad02[0xA];
    u8 inv_cursor;
} StatWorkHeader;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} ItemSlot;
typedef struct {
    u8 pad00[0x1825C];
    u16 pad_repeat;
    u8 pad1825E[0xA];
    u32 pad_trigger;
    u8 pad1826C[0x17D0];
    s32 system_flags;
    u8 pad19A40[0x7A48];
    u8 inv_slot_count;
    u8 pad21489[0x38F];
    ItemSlot inv_slots[11];
    ItemSlot box_slots[64];
} GameStateItemBox;
typedef struct {
    u8 mode;
    u8 state;
    u8 sub_state;
    u8 scroll_timer;
    u8 pad04[8];
    u8 inv_cursor;
    u8 pad0D[9];
    u8 can_exit;
    u8 pad17[0xD];
    u8 box_top_idx;
    s8 box_scroll_y;
    u8 pad26[0x2A];
    s16 panel_x;
    s16 panel_y;
} BoxWork;
typedef struct {
    u8 pad00[0xD00C];
    u8 msg_status_flags;
} MsgWork;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} ItemSlotEntry;
typedef struct {
    u8 pad0[0x21488];
    u8 inv_slot_count;
    u8 pad21489[0x38F];
    ItemSlotEntry inv[11];
    ItemSlotEntry box[64];
} GameStateBoxTransfer;
typedef struct {
    u8 pad0[2];
    s8 sub_state;
    u8 pad3[5];
    u8 equip_slot_idx;
    u8 pad9;
    s8 equip_weapon_id;
    u8 padB;
    u8 inv_cursor;
    u8 padD[0x17];
    u8 box_top_idx;
} StatWorkBoxTransfer;
typedef struct {
    u8 max_qty;
    u8 pad[7];
} StatItemAttr;
typedef struct {
    u8 pad0[0xA];
    s16 ot_z;
    void *tex_ptr;
    u8 pad10[4];
} UiSpritePrim;
typedef struct {
    u8 pad0[0xA];
    s16 ot_z;
    u8 padC[0x18];
    void *tex_ptr;
} UiFt4Prim;
typedef struct {
    u8 pad0[3];
    s8 code;
    u8 pad4[0xC];
} UiTilePrim;
typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} UiSpriteUvRect;
typedef struct {
    u8 pad0[0x50];
    s16 panel_x;
    s16 panel_y;
} StatWorkPanelPos;

typedef union {
    s16 s;
    struct {
        u8 hi;
        u8 lo;
    } b;
} CursorPulseVal;

extern CursorPulseVal g_itembox_cursor_pulse_val;
extern u16 g_itembox_cursor_pulse_dir;
extern void (*k_itembox_state_handlers[])(void);
extern MsgWork g_msg_work;
extern s8 g_stat_work_itembox_cursor_y;
extern StatItemAttr g_stat_item_attr_tbl[];
extern s32 g_itembox_icon_atlas_tex;
extern s32 g_itembox_slot_atlas_tex;
extern UiSpriteUvRect k_itembox_panel_sprite_uvs[25];

extern void fade_start_channel(s32, s32, s32, s32);
extern s32 fade_is_channel_done(s32);
extern void prim_reset_rdp_cache(void);
extern void task_sleep(s32);
extern void n64_sched_set_audio_pause(s32);
extern void statmenu_load_all_item_icons(u32);
extern void statdraw_render_itembox_panel(void);
extern void statdraw_render_all_qty_counts(void);
extern void statdraw_render_primary_cursor(u8);
extern void statdraw_render_msg_box_frame(void);
extern void statdraw_render_inv_grid_frame(void);
extern void statdraw_render_equip_box(void);
extern void sndmgr_queue_sfx_3d(s32, s32);
extern void msg_open_dialogue(s32, s32, s32, s32);
extern s32 statcore_find_or_count_empty(s32);
extern void statcore_compact_inventory(void);
extern void statcore_shift_inv_two_slots(s32);
extern void statmenu_upload_inv_icon(s32, u8 *);
extern void prim_set_ft4_uv_wh(void *, s32, u16, s32, s32);
extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
extern void prim_set_rgb0_gt4(void *, s32, s32, s32);
extern void prim_set_rgb0_sprt(void *, s32, s32, s32);
extern void prim_set_rgb0_tile(void *, s32, s32, s32);
extern void prim_set_uv0(void *, u16, u16);
extern void prim_set_sprt_wh(void *, u16, u16);
extern void prim_set_semi_trans_ft4(void *, s32);
extern void prim_set_semi_trans_tile(void *, s32);
extern void prim_set_semi_trans_sprt(void *, s32);
extern void prim_set_semi_trans_line(void *, s32);
void itembox_transfer_or_stack_item(void);
void itembox_init_ui_primitives(void);

#define MAX_BUF() (((g_arena_asset_work_buf + 0x3BB64U) >= (g_arena_asset_work_buf + 0x3C004U)) ? (g_arena_asset_work_buf + 0x3BB64U) : (g_arena_asset_work_buf + 0x3C004U))
void itembox_open_fade_in(void) {
    extern void statcore_draw_item_name(s32, s32, s32, u8);
    extern void statmenu_upload_box_icon(s32, s32, u32, u32);
    extern u32 g_arena_asset_work_buf;
    extern GameStateBoxInit g_game_state;
    extern StatWorkBoxInit g_stat_work;

    StatWorkBoxInit *m = &g_stat_work;
    GameStateBoxInit *g = &g_game_state;
    u32 buf;
    s32 id1;
    s32 id2;
    s32 i;

    statmenu_load_all_item_icons(MAX_BUF() + 0xA64);
    m->mode = 1;
    m->state = 3;
    m->box_scroll_y = 0;
    m->box_top_idx = 0;
    itembox_init_ui_primitives();
    id1 = g->box_slots[m->box_top_idx].id;
    buf = MAX_BUF();
    {
        u32 off = id1 * 0x4B0 + 0xA64;
        statmenu_upload_box_icon(7, id1, buf + off, buf);
    }
    g_itembox_cursor_pulse_val.s = 1;
    g_itembox_cursor_pulse_dir = 0;
    i = 5;
    do {
        u32 off;
        i--;
        id2 = g->box_slots[(m->box_top_idx + i) & 0x3F].id;
        buf = MAX_BUF();
        off = id2 * 0x4B0 + 0xA64;
        statmenu_upload_box_icon(i * 3 + 10, id2, buf + off, buf);
    } while (i != 0);
    fade_start_channel(0x200, -0x1800, 7, 1);
    do {
        task_sleep(1);
        prim_reset_rdp_cache();
        statdraw_render_msg_box_frame();
        statdraw_render_inv_grid_frame();
        statdraw_render_equip_box();
        statcore_draw_item_name(0x10, 0xAF, 2, g->inv_slots[m->inv_cursor].id);
        statdraw_render_itembox_panel();
        statdraw_render_all_qty_counts();
        statdraw_render_primary_cursor(g->inv_slots[m->inv_cursor].flag);
    } while (fade_is_channel_done(0) == 0);
    n64_sched_set_audio_pause(1);
}

void itembox_update_and_draw(void) {
    extern GameStateBoxDraw g_game_state;
    extern StatWorkBoxDraw g_stat_work;

    GameStateBoxDraw *g = &g_game_state;
    g_stat_work.can_exit = 1;
    prim_reset_rdp_cache();
    statdraw_render_msg_box_frame();
    statdraw_render_inv_grid_frame();
    statdraw_render_equip_box();
    k_itembox_state_handlers[g_stat_work.state]();
    statdraw_render_itembox_panel();
    statdraw_render_all_qty_counts();
    statdraw_render_primary_cursor(g->inv_slots[g_stat_work.inv_cursor].flag);
}

void itembox_handle_header_input(void) {
    extern GameStatePad g_game_state;
    extern StatWorkHeader g_stat_work;

    if (g_game_state.pad_repeat & 0x4000) {
        g_stat_work.inv_cursor = 1;
        g_stat_work.state++;
        sndmgr_queue_sfx_3d(0x04040000, 0);
        return;
    }
    if (g_game_state.pad_trigger & 0x3000) {
        sndmgr_queue_sfx_3d(0x04060000, 0);
        g_stat_work.state = 0;
    }
}

#define LOAD_BOX(slot, idx_expr)                                                                  \
    {                                                                                             \
        u32 _id = g->box_slots[(idx_expr) & 0x3F].id;                                             \
        u8 *_base = g_arena_asset_work_buf;                                                                   \
        u32 _c1 = 0x3C004;                                                                        \
        u32 _c2 = 0x3BB64;                                                                        \
        u8 *_a = _base + _c2;                                                                     \
        if (_a < _base + _c1) {                                                                   \
            _a = _base + _c1;                                                                     \
        }                                                                                         \
        statmenu_upload_box_icon((slot), _id, _a + ((_id * 0x4B0) + 0xA64));                                 \
    }
void itembox_handle_grid_and_list(void) {
    extern u8 *g_arena_asset_work_buf;
    extern GameStateItemBox g_game_state;
    extern BoxWork g_stat_work;
    extern void statcore_draw_item_name(s32, s32, s32, s32);
    extern void statmenu_upload_box_icon(s32, s32, u8 *);

    BoxWork *work = &g_stat_work;
    GameStateItemBox *g = &g_game_state;
    s32 prev;
    s32 i;
    u8 id;

    switch (work->sub_state) {
    case ITEMBOX_SUB_INV_SELECT:
        prev = work->inv_cursor;
        if (g_game_state.system_flags < 0) {
            if ((g->pad_repeat & 0x2000) && (prev < g->inv_slot_count - 1)) {
                if (g->inv_slots[prev].flag == 1) {
                    work->inv_cursor = prev + 1;
                }
                work->inv_cursor++;
            }
            if (g->pad_repeat & 0x8000) {
                if (work->inv_cursor != 0 && work->inv_cursor != 0xA) {
                    if (g->inv_slots[work->inv_cursor].flag == 2) {
                        if (work->inv_cursor == 1) {
                            work->inv_cursor++;
                        } else {
                            work->inv_cursor--;
                        }
                    }
                    work->inv_cursor--;
                }
            }
            if (g->pad_repeat & 0x4000) {
                if (work->inv_cursor < g->inv_slot_count - 2) {
                    work->inv_cursor += 2;
                } else if (work->inv_cursor == 0xA) {
                    work->inv_cursor = 1;
                }
            }
            if (g->pad_repeat & 0x1000) {
                u8 c = work->inv_cursor;
                if (c >= 2 && c != 0xA) {
                    work->inv_cursor -= 2;
                } else {
                    prev = 0xA;
                    work->state--;
                }
            }
            if (prev != work->inv_cursor) {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (g->pad_trigger & 0x1000) {
            sndmgr_queue_sfx_3d(0x04060000, 0);
            work->sub_state = 1;
        } else if (g->pad_trigger & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            work->state = 0;
        } else if (g_game_state.pad_trigger & 0x4000) {
            if (g_stat_work.can_exit == 1) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                g_stat_work.state = 1;
            }
        }
        break;

    case ITEMBOX_SUB_BOX_SELECT:
        if (g_game_state.system_flags < 0) {
            if (g->pad_repeat & 0x1000) {
                sndmgr_queue_sfx_3d(0x02140000, 0);
                work->sub_state = 2;
                LOAD_BOX(7, work->box_top_idx - 1);
                break;
            }
            if (g->pad_repeat & 0x4000) {
                sndmgr_queue_sfx_3d(0x02140000, 0);
                work->sub_state = 3;
                LOAD_BOX(7, work->box_top_idx + 5);
                break;
            }
            if (g->pad_repeat & 4) {
                sndmgr_queue_sfx_3d(0x04060000, 0);
                work->box_top_idx = (work->box_top_idx - 5) & 0x3F;
                goto reload_up;
            }
            if (g->pad_repeat & 8) {
                sndmgr_queue_sfx_3d(0x04060000, 0);
                work->box_top_idx = (work->box_top_idx + 5) & 0x3F;
                goto reload_up;
            }
        }
        if (g->pad_trigger & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            work->sub_state = 0;
        } else if (g->pad_trigger & 0x1000) {
            sndmgr_queue_sfx_3d(0x04060000, 0);
            work->sub_state = 4;
        }
        break;

    case ITEMBOX_SUB_SCROLL_UP:
        work->can_exit = 0;
        if (work->scroll_timer++ >= 6) {
            if (!(g->pad_repeat & 0x1000)) {
                work->sub_state = 1;
            } else {
                sndmgr_queue_sfx_3d(0x02140000, 0);
            }
            work->box_scroll_y = 0;
            work->scroll_timer = 0;
            work->box_top_idx = (work->box_top_idx - 1) & 0x3F;
        reload_up:
            LOAD_BOX(7, work->box_top_idx - 1);
            for (i = 0; i < 5; i++) {
                LOAD_BOX(i * 3 + 10, work->box_top_idx + i);
            }
        } else {
            work->box_scroll_y += 3;
        }
        if (g->box_slots[(work->box_top_idx - 1) & 0x3F].id != 0) {
            s32 y = g_stat_work_itembox_cursor_y + 9;
            statcore_draw_item_name(work->panel_x + 7, work->panel_y + y, 6, g->box_slots[(work->box_top_idx - 1) & 0x3F].id);
        } else {
            s32 y = g_stat_work_itembox_cursor_y + 9;
            statcore_draw_item_name(work->panel_x + 7, work->panel_y + y, 6, 0x64);
        }
        break;

    case ITEMBOX_SUB_SCROLL_DOWN:
        work->can_exit = 0;
        if (work->scroll_timer++ >= 6) {
            if (!(g->pad_repeat & 0x4000)) {
                work->sub_state = 1;
            } else {
                sndmgr_queue_sfx_3d(0x02140000, 0);
            }
            work->box_scroll_y = 0;
            work->scroll_timer = 0;
            work->box_top_idx = (work->box_top_idx + 1) & 0x3F;
            LOAD_BOX(7, work->box_top_idx + 5);
            for (i = 0; i < 5; i++) {
                LOAD_BOX(i * 3 + 10, work->box_top_idx + i);
            }
        } else {
            work->box_scroll_y -= 3;
        }
        if (g->box_slots[(work->box_top_idx + 5) & 0x3F].id != 0) {
            s32 y = g_stat_work_itembox_cursor_y + 0x81;
            statcore_draw_item_name(work->panel_x + 7, work->panel_y + y, 6, g->box_slots[(work->box_top_idx + 5) & 0x3F].id);
        } else {
            s32 y = g_stat_work_itembox_cursor_y + 0x81;
            statcore_draw_item_name(work->panel_x + 7, work->panel_y + y, 6, 0x64);
        }
        break;

    case ITEMBOX_SUB_TRANSFER:
        work->can_exit = 0;
        work->sub_state = 0;
        itembox_transfer_or_stack_item();
        break;

    case ITEMBOX_SUB_WAIT_MSG:
        work->can_exit = 0;
        if (!(g_msg_work.msg_status_flags & 0x80)) {
            work->sub_state = 1;
        }
        return;
    }

    statcore_draw_item_name(0x10, 0xAF, 6, g->inv_slots[work->inv_cursor].id);
}

#define ICON_BASE()                                                           \
    ({                                                                        \
        u8 *_b = g_arena_asset_work_buf + 0x3C004;                                        \
        u8 *_a = g_arena_asset_work_buf + 0x3BB64;                                        \
        if (_a < _b) {                                                        \
            _a = _b;                                                          \
        }                                                                     \
        _a;                                                                   \
    })
#define ICON_ADDR(id) (ICON_BASE() + ((id) * 0x4B0 + 0xA64))
void itembox_transfer_or_stack_item(void) {
    extern void statmenu_upload_box_icon(s32, u32, u8 *);
    extern u8 *g_arena_asset_work_buf;
    extern GameStateBoxTransfer g_game_state;
    extern StatWorkBoxTransfer g_stat_work;

    StatWorkBoxTransfer *m = &g_stat_work;
    GameStateBoxTransfer *g = &g_game_state;
    ItemSlotEntry saved;
    u32 slot = m->inv_cursor;
    u32 bidx;
    u32 mode;
    u32 bid, bqty;
    s32 ret;
    u32 i;

    saved.id = g->inv[slot].id;
    saved.qty = g->inv[slot].qty;
    bidx = (m->box_top_idx + 2) & 0x3F;
    saved.flag = g->inv[slot].flag;

    mode = (g->inv[slot].flag != 0) * 2;
    if (g->box[bidx].flag != 0) {
        mode += 1;
    }

    bid = g->box[bidx].id;
    bqty = g->box[bidx].qty;
    if ((u32)(bid - 0x14) < 0xCU) {
        if (bid == g->inv[slot].id) {
            if (g->inv[slot].qty == g_stat_item_attr_tbl[bid].max_qty) {
                i = g->inv[slot].qty;
                g->inv[slot].qty = bqty;
                g->box[bidx].qty = i;
                return;
            }
            i = g->inv[slot].qty + bqty;
            if (g_stat_item_attr_tbl[bid].max_qty < i) {
                g->inv[slot].qty = g_stat_item_attr_tbl[bid].max_qty;
                g->box[bidx].qty = i - g_stat_item_attr_tbl[bid].max_qty;
                return;
            }
            goto stack_add;
        }
        if (g->inv[slot].id == 0) {
            i = 0;
            do {
                if (bid == g->inv[i].id && (u32)(g_stat_item_attr_tbl[bid].max_qty - bqty) >= g->inv[i].qty) {
                    slot = i;
stack_add:
                    g->inv[slot].qty += bqty;
                    g->box[bidx].id = 0;
                    g->box[bidx].qty = 0;
                    g->box[bidx].flag = 0;
                    statmenu_upload_box_icon(0x10, g->box[bidx].id, ICON_ADDR(g->box[bidx].id));
                    return;
                }
                i++;
            } while (i < g->inv_slot_count);
        }
    }

    switch (mode) {
        case ITEMBOX_SWAP_1X1:
            if (m->equip_slot_idx == slot) {
                m->equip_slot_idx = 0x80;
                m->equip_weapon_id = 0;
            }
            ret = statcore_find_or_count_empty(0);
            if ((u32)ret < slot) {
                slot = ret;
            }
            g->inv[slot].id = g->box[bidx].id;
            g->inv[slot].qty = g->box[bidx].qty;
            g->inv[slot].flag = g->box[bidx].flag;
            g->box[bidx].id = saved.id;
            g->box[bidx].qty = saved.qty;
            g->box[bidx].flag = saved.flag;
            statmenu_upload_box_icon(0x10, g->box[bidx].id, ICON_ADDR(g->box[bidx].id));
            statmenu_upload_inv_icon((slot >> 1) + slot, ICON_ADDR(g->inv[slot].id));
            statcore_compact_inventory();
            break;
        case ITEMBOX_SWAP_1X2:
            ret = statcore_find_or_count_empty(1);
            if (ret == 1 && g->inv[slot].id == 0) {
case1_full:
                msg_open_dialogue(0xAF0010, 0xE400, 8, 0);
                m->sub_state = 5;
                break;
            }
            if (ret == 0) {
                goto case1_full;
            }
            if (m->equip_slot_idx == slot) {
                m->equip_slot_idx = 0x80;
                m->equip_weapon_id = 0;
            }
            g->inv[slot].id = 0;
            statcore_compact_inventory();
            statcore_shift_inv_two_slots(1);
            g->inv[0].id = g->inv[1].id = g->box[bidx].id;
            g->inv[0].qty = g->inv[1].qty = g->box[bidx].qty;
            g->inv[0].flag = 1;
            g->inv[1].flag = 2;
            g->box[bidx].id = saved.id;
            g->box[bidx].qty = saved.qty;
            g->box[bidx].flag = saved.flag;
            statmenu_upload_box_icon(0x10, g->box[bidx].id, ICON_ADDR(g->box[bidx].id));
            statmenu_upload_inv_icon(0, ICON_ADDR(g->inv[0].id));
            statmenu_upload_inv_icon(1, ICON_ADDR(g->inv[0].id + 0x56));
            break;
        case ITEMBOX_SWAP_2X1:
            if (g->inv[slot].flag == 2) {
                if (m->equip_slot_idx == slot || m->equip_slot_idx == (slot - 1)) {
                    m->equip_slot_idx = 0x80;
                    m->equip_weapon_id = 0;
                }
                g->inv[slot].id = 0;
                statcore_compact_inventory();
                g->inv[slot - 1].id = 0;
                statcore_compact_inventory();
            } else if (g->inv[slot].flag == 1) {
                if (m->equip_slot_idx == slot || m->equip_slot_idx == (slot + 1)) {
                    m->equip_slot_idx = 0x80;
                    m->equip_weapon_id = 0;
                }
                g->inv[slot].id = 0;
                statcore_compact_inventory();
                g->inv[slot].id = 0;
                statcore_compact_inventory();
            }
            ret = statcore_find_or_count_empty(0);
            g->inv[ret].id = g->box[bidx].id;
            g->inv[ret].qty = g->box[bidx].qty;
            g->inv[ret].flag = g->box[bidx].flag;
            g->box[bidx].id = saved.id;
            g->box[bidx].qty = saved.qty;
            g->box[bidx].flag = 3;
            statmenu_upload_box_icon(0x10, g->box[bidx].id, ICON_ADDR(g->box[bidx].id));
            statmenu_upload_inv_icon((ret / 2) + ret, ICON_ADDR(g->inv[ret].id));
            break;
        case ITEMBOX_SWAP_2X2:
            if (g->inv[slot].flag == 1) {
                if (m->equip_slot_idx == slot || m->equip_slot_idx == (slot + 1)) {
                    m->equip_slot_idx = 0x80;
                    m->equip_weapon_id = 0;
                }
                g->inv[slot].id = g->inv[slot + 1].id = g->box[bidx].id;
                g->inv[slot].qty = g->inv[slot + 1].qty = g->box[bidx].qty;
                g->inv[slot].flag = 1;
                g->inv[slot + 1].flag = 2;
                g->box[bidx].id = saved.id;
                g->box[bidx].qty = saved.qty;
                g->box[bidx].flag = 3;
                statmenu_upload_box_icon(0x10, g->box[bidx].id, ICON_ADDR(g->box[bidx].id));
                statmenu_upload_inv_icon((slot >> 1) + slot, ICON_ADDR(g->inv[slot].id));
                statmenu_upload_inv_icon(((slot + 1) >> 1) + slot + 1, ICON_ADDR(g->inv[slot].id + 0x56));
            } else {
                if (m->equip_slot_idx == slot || m->equip_slot_idx == (slot - 1)) {
                    m->equip_slot_idx = 0x80;
                    m->equip_weapon_id = 0;
                }
                g->inv[slot].id = g->inv[slot - 1].id = g->box[bidx].id;
                g->inv[slot].qty = g->inv[slot - 1].qty = g->box[bidx].qty;
                g->inv[slot].flag = 2;
                g->inv[slot - 1].flag = 1;
                g->box[bidx].id = saved.id;
                g->box[bidx].qty = saved.qty;
                g->box[bidx].flag = 3;
                statmenu_upload_box_icon(0x10, g->box[bidx].id, ICON_ADDR(g->box[bidx].id));
                statmenu_upload_inv_icon((slot >> 1) + slot, ICON_ADDR(g->inv[slot].id + 0x56));
                statmenu_upload_inv_icon(((slot - 1) >> 1) + slot - 1, ICON_ADDR(g->inv[slot].id));
            }
            break;
    }
}

void itembox_init_ui_primitives(void) {
    extern u8 *g_arena_asset_work_buf;
    extern StatWorkPanelPos g_stat_work;

    UiSpritePrim *p0;
    UiFt4Prim *p4;
    UiTilePrim *p5;
    UiTilePrim *p6;
    s32 i;
    s16 z;
    void *ref;

    p6 = (UiTilePrim *)(g_arena_asset_work_buf + 0x3B8F0);
    p5 = (UiTilePrim *)(g_arena_asset_work_buf + 0x3B910);
    p4 = (UiFt4Prim *)(g_arena_asset_work_buf + 0x3B800);
    p0 = (UiSpritePrim *)(g_arena_asset_work_buf + 0x3B970);
    z = (s16)(((u32)p4 << 1) & 1U);
    i = 25;
    ref = &g_itembox_icon_atlas_tex;
    do {
        i--;
        prim_set_semi_trans_ft4(p0, 0);
        prim_set_rgb0_ft4(p0, 0x80, 0x80, 0x80);
        prim_set_uv0(p0, k_itembox_panel_sprite_uvs[i].u, k_itembox_panel_sprite_uvs[i].v);
        prim_set_sprt_wh(p0, k_itembox_panel_sprite_uvs[i].w, k_itembox_panel_sprite_uvs[i].h);
        p0->ot_z = z;
        p0->tex_ptr = ref;
        p0++;
    } while (i != 0);
    if (((u32)p0 << 1) & 1U) {
        p0->tex_ptr = ref;
    }
    i = 6;
    do {
        i--;
        prim_set_ft4_uv_wh(p4, 0x28, (i + 1) * 30, 0x28, 0x1E);
        p4->tex_ptr = &g_itembox_slot_atlas_tex;
        p4->ot_z = 0x200;
        prim_set_semi_trans_sprt(p4, 0);
        prim_set_rgb0_gt4(p4, 0x80, 0x80, 0x80);
        p4++;
    } while (i != 0);
    i = 2;
    do {
        i--;
        prim_set_semi_trans_tile(p6, 0);
        prim_set_rgb0_tile(p6, 0x20, 0x20, 0x40);
        p6++;
    } while (i != 0);
    i = 6;
    do {
        i--;
        prim_set_rgb0_sprt(p5, 0x80, 0x20, 0x20);
        prim_set_semi_trans_line(p5, 0);
        p5->code = 0;
        p5++;
    } while (i != 0);
    g_stat_work.panel_x = 7;
    g_stat_work.panel_y = 14;
}
