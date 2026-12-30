/* game/ui/itembox_ui.c (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

#define ITEMBOX_WORK_BUF_OFS_A     0x3BB64U
#define ITEMBOX_WORK_BUF_OFS_B     0x3C004U
#define ITEMBOX_WORK_BUF_OFS_A_S32 0x3BB64
#define ITEMBOX_WORK_BUF_OFS_B_S32 0x3C004
#define ITEMBOX_ICON_TABLE_HDR_OFS 0xA64
#define ITEMBOX_ICON_TEX_STRIDE    0x4B0
#define ITEMBOX_FADE_SPEED         0x200
#define ITEMBOX_FADE_START_VAL     0x1800
#define ITEMBOX_NAME_X             0x10
#define ITEMBOX_NAME_Y             0xAF
#define ITEMBOX_PAD_UP             0x1000
#define ITEMBOX_PAD_RIGHT          0x2000
#define ITEMBOX_PAD_DOWN           0x4000
#define ITEMBOX_PAD_LEFT           0x8000
#define ITEMBOX_PAD_PAGE_UP        4
#define ITEMBOX_PAD_PAGE_DOWN      8
#define ITEMBOX_TRG_CONFIRM        0x1000
#define ITEMBOX_TRG_CANCEL         0x2000
#define ITEMBOX_TRG_EXIT           0x4000
#define ITEMBOX_TRG_CLOSE          0x3000
#define ITEMBOX_SFX_CURSOR_MOVE    0x04040000
#define ITEMBOX_SFX_CANCEL         0x04050000
#define ITEMBOX_SFX_CONFIRM        0x04060000
#define ITEMBOX_SFX_SCROLL         0x02140000
#define ITEMBOX_INV_CURSOR_SPECIAL 10
#define ITEMBOX_SCROLL_DOWN_Y_OFS  0x81
#define ITEMBOX_EMPTY_NAME_ID      0x64
#define ITEMBOX_MSG_ACTIVE_FLAG    0x80
#define ITEMBOX_EQUIP_SLOT_NONE    0x80
#define ITEMBOX_STACKABLE_ID_MIN   0x14
#define ITEMBOX_STACKABLE_ID_SPAN  0xCU
#define ITEMBOX_CENTER_ICON_SLOT   0x10
#define ITEMBOX_MSG_POS_PACKED     0xAF0010
#define ITEMBOX_MSG_FULL_ID        0xE400
#define ITEMBOX_TWO_SLOT_ICON_OFS  0x56
#define ITEMBOX_TILE_BG_OFS        0x3B8F0
#define ITEMBOX_TILE_LINE_OFS      0x3B910
#define ITEMBOX_FT4_SLOT_OFS       0x3B800
#define ITEMBOX_SPRT_PANEL_OFS     0x3B970
#define ITEMBOX_PRIM_RGB_NEUTRAL   0x80
#define ITEMBOX_SLOT_UV_U          0x28
#define ITEMBOX_SLOT_UV_W          0x28
#define ITEMBOX_SLOT_UV_H          0x1E
#define ITEMBOX_SLOT_OT_Z          0x200
#define ITEMBOX_BG_TILE_RG         0x20
#define ITEMBOX_BG_TILE_B          0x40
#define ITEMBOX_LINE_R             0x80
#define ITEMBOX_LINE_GB            0x20
#define ITEMBOX_ROW_ICON_SLOT_BASE 10
#define ITEMBOX_PANEL_SPRITE_COUNT 25
#define ITEMBOX_PANEL_INIT_Y       14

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
    u8 reserved;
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
    u8 max_qty;
    u8 examine_flag_idx;
    u8 attr_flags;
    u8 combine_cnt;
    RE2_PTR_CELL(void) combine_pairs;
} StatItemAttr;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 code;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    s16 ot_z;
    RE2_PTR_CELL(void) tex_ptr;
    u16 w;
    u16 h;
} UiSpritePrim;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 code;
    s16 x0;
    s16 y0;
    u8 u0;
    u8 v0;
    s16 ot_z;
    s16 x1;
    s16 y1;
    u8 u1;
    u8 v1;
    u16 clut1;
    s16 x2;
    s16 y2;
    u8 u2;
    u8 v2;
    u16 clut2;
    s16 x3;
    s16 y3;
    u8 u3;
    u8 v3;
    u16 clut3;
    RE2_PTR_CELL(void) tex_ptr;
} UiFt4Prim;
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    s8 code;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u32 reserved_0c;
} UiTilePrim;
typedef struct {
    u8 u;
    u8 v;
    u8 w;
    u8 h;
} UiSpriteUvRect;

typedef union {
    s16 s;
    struct {
        RE2_BE_PAIR(u8 hi, u8 lo);
    } b;
} CursorPulseVal;

extern RE2_PTR_CELL(u8) g_arena_asset_work_buf;
extern GameStateItemBox g_game_state;
extern Re2StatusWork g_stat_work;
extern CursorPulseVal g_itembox_cursor_pulse_val;
extern u16 g_itembox_cursor_pulse_dir;
typedef void (*ItemboxStateHandlerFn)(void);
extern RE2_FPTR_CELL(ItemboxStateHandlerFn) k_itembox_state_handlers[];
extern Re2MsgWork g_msg_work;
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
extern void *statmenu_load_all_item_icons(void *);
extern void statdraw_render_itembox_panel(void);
extern void statdraw_render_all_qty_counts(void);
extern void statdraw_render_primary_cursor(u8);
extern void statdraw_render_msg_box_frame(void);
extern void statdraw_render_inv_grid_frame(void);
extern void statdraw_render_equip_box(void);
extern void sndmgr_queue_sfx_3d(u32, s32 *);
extern s32 msg_open_dialogue(u32, u16, s32, s32);
extern s32 statcore_find_or_count_empty(s32);
extern void statcore_compact_inventory(void);
extern void statcore_shift_inv_two_slots(s32);
extern void statcore_draw_item_name(s32, s32, s32, s32);
extern void statmenu_upload_box_icon(u32, u32, u8 *);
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

#define MAX_BUF() (((RE2_PTR_ADDR(RE2_PTR_GET(g_arena_asset_work_buf, u8)) + ITEMBOX_WORK_BUF_OFS_A) >= (RE2_PTR_ADDR(RE2_PTR_GET(g_arena_asset_work_buf, u8)) + ITEMBOX_WORK_BUF_OFS_B)) ? (RE2_PTR_ADDR(RE2_PTR_GET(g_arena_asset_work_buf, u8)) + ITEMBOX_WORK_BUF_OFS_A) : (RE2_PTR_ADDR(RE2_PTR_GET(g_arena_asset_work_buf, u8)) + ITEMBOX_WORK_BUF_OFS_B))
void itembox_open_fade_in(void) {
    Re2StatusWork *m = &g_stat_work;
    GameStateItemBox *g = &g_game_state;
    u32 buf;
    s32 id1;
    s32 id2;
    s32 i;

    statmenu_load_all_item_icons(RE2_PTR(void, MAX_BUF() + ITEMBOX_ICON_TABLE_HDR_OFS));
    m->mode = 1;
    m->routine_1 = 3;
    m->box_scroll_y = 0;
    m->box_scroll_top = 0;
    itembox_init_ui_primitives();
    id1 = g->box_slots[m->box_scroll_top].id;
    buf = MAX_BUF();
    {
        u32 off = id1 * ITEMBOX_ICON_TEX_STRIDE + ITEMBOX_ICON_TABLE_HDR_OFS;
        statmenu_upload_box_icon(7, id1, RE2_PTR(u8, buf + off));
    }
    g_itembox_cursor_pulse_val.s = 1;
    g_itembox_cursor_pulse_dir = 0;
    i = 5;
    do {
        u32 off;
        i--;
        id2 = g->box_slots[(m->box_scroll_top + i) & BIT_MASK_6].id;
        buf = MAX_BUF();
        off = id2 * ITEMBOX_ICON_TEX_STRIDE + ITEMBOX_ICON_TABLE_HDR_OFS;
        statmenu_upload_box_icon(i * 3 + ITEMBOX_ROW_ICON_SLOT_BASE, id2, RE2_PTR(u8, buf + off));
    } while (i != 0);
    fade_start_channel(ITEMBOX_FADE_SPEED, -ITEMBOX_FADE_START_VAL, 7, 1);
    do {
        task_sleep(1);
        prim_reset_rdp_cache();
        statdraw_render_msg_box_frame();
        statdraw_render_inv_grid_frame();
        statdraw_render_equip_box();
        statcore_draw_item_name(ITEMBOX_NAME_X, ITEMBOX_NAME_Y, 2, g->inv_slots[m->cursor_slot].id);
        statdraw_render_itembox_panel();
        statdraw_render_all_qty_counts();
        statdraw_render_primary_cursor(g->inv_slots[m->cursor_slot].flag);
    } while (fade_is_channel_done(0) == 0);
    n64_sched_set_audio_pause(1);
}

void itembox_update_and_draw(void) {
    GameStateItemBox *g = &g_game_state;
    g_stat_work.can_close = 1;
    prim_reset_rdp_cache();
    statdraw_render_msg_box_frame();
    statdraw_render_inv_grid_frame();
    statdraw_render_equip_box();
    RE2_FPTR_GET(k_itembox_state_handlers[g_stat_work.routine_1], ItemboxStateHandlerFn)();
    statdraw_render_itembox_panel();
    statdraw_render_all_qty_counts();
    statdraw_render_primary_cursor(g->inv_slots[g_stat_work.cursor_slot].flag);
}

void itembox_handle_header_input(void) {
    if (g_game_state.pad_repeat & ITEMBOX_PAD_DOWN) {
        g_stat_work.cursor_slot = 1;
        g_stat_work.routine_1++;
        sndmgr_queue_sfx_3d(ITEMBOX_SFX_CURSOR_MOVE, NULL);
        return;
    }
    if (g_game_state.pad_trigger & ITEMBOX_TRG_CLOSE) {
        sndmgr_queue_sfx_3d(ITEMBOX_SFX_CONFIRM, NULL);
        g_stat_work.routine_1 = 0;
    }
}

#define LOAD_BOX(slot, idx_expr)                                                                  \
    {                                                                                             \
        u32 _id = g->box_slots[(idx_expr) & BIT_MASK_6].id;                                       \
        u8 *_base = RE2_PTR_GET(g_arena_asset_work_buf, u8);                                       \
        u32 _c1 = ITEMBOX_WORK_BUF_OFS_B_S32;                                                     \
        u32 _c2 = ITEMBOX_WORK_BUF_OFS_A_S32;                                                     \
        u8 *_a = _base + _c2;                                                                     \
        if (_a < _base + _c1) {                                                                   \
            _a = _base + _c1;                                                                     \
        }                                                                                         \
        statmenu_upload_box_icon((slot), _id, _a + ((_id * ITEMBOX_ICON_TEX_STRIDE) + ITEMBOX_ICON_TABLE_HDR_OFS)); \
    }
void itembox_handle_grid_and_list(void) {
    Re2StatusWork *work = &g_stat_work;
    GameStateItemBox *g = &g_game_state;
    s32 prev;
    s32 i;
    u8 id;

    switch (work->routine_2) {
    case ITEMBOX_SUB_INV_SELECT:
        prev = work->cursor_slot;
        if (g_game_state.system_flags < 0) {
            if ((g->pad_repeat & ITEMBOX_PAD_RIGHT) && (prev < g->inv_slot_count - 1)) {
                if (g->inv_slots[prev].flag == 1) {
                    work->cursor_slot = prev + 1;
                }
                work->cursor_slot++;
            }
            if (g->pad_repeat & ITEMBOX_PAD_LEFT) {
                if (work->cursor_slot != 0 && work->cursor_slot != ITEMBOX_INV_CURSOR_SPECIAL) {
                    if (g->inv_slots[work->cursor_slot].flag == 2) {
                        if (work->cursor_slot == 1) {
                            work->cursor_slot++;
                        } else {
                            work->cursor_slot--;
                        }
                    }
                    work->cursor_slot--;
                }
            }
            if (g->pad_repeat & ITEMBOX_PAD_DOWN) {
                if (work->cursor_slot < g->inv_slot_count - 2) {
                    work->cursor_slot += 2;
                } else if (work->cursor_slot == ITEMBOX_INV_CURSOR_SPECIAL) {
                    work->cursor_slot = 1;
                }
            }
            if (g->pad_repeat & ITEMBOX_PAD_UP) {
                u8 c = work->cursor_slot;
                if (c >= 2 && c != ITEMBOX_INV_CURSOR_SPECIAL) {
                    work->cursor_slot -= 2;
                } else {
                    prev = ITEMBOX_INV_CURSOR_SPECIAL;
                    work->routine_1--;
                }
            }
            if (prev != work->cursor_slot) {
                sndmgr_queue_sfx_3d(ITEMBOX_SFX_CURSOR_MOVE, NULL);
            }
        }
        if (g->pad_trigger & ITEMBOX_TRG_CONFIRM) {
            sndmgr_queue_sfx_3d(ITEMBOX_SFX_CONFIRM, NULL);
            work->routine_2 = ITEMBOX_SUB_BOX_SELECT;
        } else if (g->pad_trigger & ITEMBOX_TRG_CANCEL) {
            sndmgr_queue_sfx_3d(ITEMBOX_SFX_CANCEL, NULL);
            work->routine_1 = 0;
        } else if (g_game_state.pad_trigger & ITEMBOX_TRG_EXIT) {
            if (g_stat_work.can_close == 1) {
                sndmgr_queue_sfx_3d(ITEMBOX_SFX_CANCEL, NULL);
                g_stat_work.routine_1 = 1;
            }
        }
        break;

    case ITEMBOX_SUB_BOX_SELECT:
        if (g_game_state.system_flags < 0) {
            if (g->pad_repeat & ITEMBOX_PAD_UP) {
                sndmgr_queue_sfx_3d(ITEMBOX_SFX_SCROLL, NULL);
                work->routine_2 = ITEMBOX_SUB_SCROLL_UP;
                LOAD_BOX(7, work->box_scroll_top - 1);
                break;
            }
            if (g->pad_repeat & ITEMBOX_PAD_DOWN) {
                sndmgr_queue_sfx_3d(ITEMBOX_SFX_SCROLL, NULL);
                work->routine_2 = ITEMBOX_SUB_SCROLL_DOWN;
                LOAD_BOX(7, work->box_scroll_top + 5);
                break;
            }
            if (g->pad_repeat & ITEMBOX_PAD_PAGE_UP) {
                sndmgr_queue_sfx_3d(ITEMBOX_SFX_CONFIRM, NULL);
                work->box_scroll_top = (work->box_scroll_top - 5) & BIT_MASK_6;
                goto reload_up;
            }
            if (g->pad_repeat & ITEMBOX_PAD_PAGE_DOWN) {
                sndmgr_queue_sfx_3d(ITEMBOX_SFX_CONFIRM, NULL);
                work->box_scroll_top = (work->box_scroll_top + 5) & BIT_MASK_6;
                goto reload_up;
            }
        }
        if (g->pad_trigger & ITEMBOX_TRG_CANCEL) {
            sndmgr_queue_sfx_3d(ITEMBOX_SFX_CANCEL, NULL);
            work->routine_2 = ITEMBOX_SUB_INV_SELECT;
        } else if (g->pad_trigger & ITEMBOX_TRG_CONFIRM) {
            sndmgr_queue_sfx_3d(ITEMBOX_SFX_CONFIRM, NULL);
            work->routine_2 = ITEMBOX_SUB_TRANSFER;
        }
        break;

    case ITEMBOX_SUB_SCROLL_UP:
        work->can_close = 0;
        if (work->step++ >= 6) {
            if (!(g->pad_repeat & ITEMBOX_PAD_UP)) {
                work->routine_2 = ITEMBOX_SUB_BOX_SELECT;
            } else {
                sndmgr_queue_sfx_3d(ITEMBOX_SFX_SCROLL, NULL);
            }
            work->box_scroll_y = 0;
            work->step = 0;
            work->box_scroll_top = (work->box_scroll_top - 1) & BIT_MASK_6;
        reload_up:
            LOAD_BOX(7, work->box_scroll_top - 1);
            for (i = 0; i < 5; i++) {
                LOAD_BOX(i * 3 + ITEMBOX_ROW_ICON_SLOT_BASE, work->box_scroll_top + i);
            }
        } else {
            work->box_scroll_y += 3;
        }
        if (g->box_slots[(work->box_scroll_top - 1) & BIT_MASK_6].id != 0) {
            s32 y = g_stat_work_itembox_cursor_y + 9;
            statcore_draw_item_name(work->panel_x + 7, work->panel_y + y, 6, g->box_slots[(work->box_scroll_top - 1) & BIT_MASK_6].id);
        } else {
            s32 y = g_stat_work_itembox_cursor_y + 9;
            statcore_draw_item_name(work->panel_x + 7, work->panel_y + y, 6, ITEMBOX_EMPTY_NAME_ID);
        }
        break;

    case ITEMBOX_SUB_SCROLL_DOWN:
        work->can_close = 0;
        if (work->step++ >= 6) {
            if (!(g->pad_repeat & ITEMBOX_PAD_DOWN)) {
                work->routine_2 = ITEMBOX_SUB_BOX_SELECT;
            } else {
                sndmgr_queue_sfx_3d(ITEMBOX_SFX_SCROLL, NULL);
            }
            work->box_scroll_y = 0;
            work->step = 0;
            work->box_scroll_top = (work->box_scroll_top + 1) & BIT_MASK_6;
            LOAD_BOX(7, work->box_scroll_top + 5);
            for (i = 0; i < 5; i++) {
                LOAD_BOX(i * 3 + ITEMBOX_ROW_ICON_SLOT_BASE, work->box_scroll_top + i);
            }
        } else {
            work->box_scroll_y -= 3;
        }
        if (g->box_slots[(work->box_scroll_top + 5) & BIT_MASK_6].id != 0) {
            s32 y = g_stat_work_itembox_cursor_y + ITEMBOX_SCROLL_DOWN_Y_OFS;
            statcore_draw_item_name(work->panel_x + 7, work->panel_y + y, 6, g->box_slots[(work->box_scroll_top + 5) & BIT_MASK_6].id);
        } else {
            s32 y = g_stat_work_itembox_cursor_y + ITEMBOX_SCROLL_DOWN_Y_OFS;
            statcore_draw_item_name(work->panel_x + 7, work->panel_y + y, 6, ITEMBOX_EMPTY_NAME_ID);
        }
        break;

    case ITEMBOX_SUB_TRANSFER:
        work->can_close = 0;
        work->routine_2 = ITEMBOX_SUB_INV_SELECT;
        itembox_transfer_or_stack_item();
        break;

    case ITEMBOX_SUB_WAIT_MSG:
        work->can_close = 0;
        if (!(g_msg_work.msg_status & ITEMBOX_MSG_ACTIVE_FLAG)) {
            work->routine_2 = ITEMBOX_SUB_BOX_SELECT;
        }
        return;
    }

    statcore_draw_item_name(ITEMBOX_NAME_X, ITEMBOX_NAME_Y, 6, g->inv_slots[work->cursor_slot].id);
}

#define ICON_BASE()                                                           \
    ({                                                                        \
        u8 *_b = RE2_PTR_GET(g_arena_asset_work_buf, u8) + ITEMBOX_WORK_BUF_OFS_B_S32;         \
        u8 *_a = RE2_PTR_GET(g_arena_asset_work_buf, u8) + ITEMBOX_WORK_BUF_OFS_A_S32;         \
        if (_a < _b) {                                                        \
            _a = _b;                                                          \
        }                                                                     \
        _a;                                                                   \
    })
#define ICON_ADDR(id) (ICON_BASE() + ((id) * ITEMBOX_ICON_TEX_STRIDE + ITEMBOX_ICON_TABLE_HDR_OFS))
void itembox_transfer_or_stack_item(void) {
    Re2StatusWork *m = &g_stat_work;
    GameStateItemBox *g = &g_game_state;
    ItemSlot saved;
    u32 slot = m->cursor_slot;
    u32 bidx;
    u32 mode;
    u32 bid, bqty;
    s32 ret;
    u32 i;

    saved.id = g->inv_slots[slot].id;
    saved.qty = g->inv_slots[slot].qty;
    bidx = (m->box_scroll_top + 2) & BIT_MASK_6;
    saved.flag = g->inv_slots[slot].flag;

    mode = (g->inv_slots[slot].flag != 0) * 2;
    if (g->box_slots[bidx].flag != 0) {
        mode += 1;
    }

    bid = g->box_slots[bidx].id;
    bqty = g->box_slots[bidx].qty;
    if ((u32)(bid - ITEMBOX_STACKABLE_ID_MIN) < ITEMBOX_STACKABLE_ID_SPAN) {
        if (bid == g->inv_slots[slot].id) {
            if (g->inv_slots[slot].qty == g_stat_item_attr_tbl[bid].max_qty) {
                i = g->inv_slots[slot].qty;
                g->inv_slots[slot].qty = bqty;
                g->box_slots[bidx].qty = i;
                return;
            }
            i = g->inv_slots[slot].qty + bqty;
            if (g_stat_item_attr_tbl[bid].max_qty < i) {
                g->inv_slots[slot].qty = g_stat_item_attr_tbl[bid].max_qty;
                g->box_slots[bidx].qty = i - g_stat_item_attr_tbl[bid].max_qty;
                return;
            }
            goto stack_add;
        }
        if (g->inv_slots[slot].id == 0) {
            i = 0;
            do {
                if (bid == g->inv_slots[i].id && (u32)(g_stat_item_attr_tbl[bid].max_qty - bqty) >= g->inv_slots[i].qty) {
                    slot = i;
stack_add:
                    g->inv_slots[slot].qty += bqty;
                    g->box_slots[bidx].id = 0;
                    g->box_slots[bidx].qty = 0;
                    g->box_slots[bidx].flag = 0;
                    statmenu_upload_box_icon(ITEMBOX_CENTER_ICON_SLOT, g->box_slots[bidx].id, ICON_ADDR(g->box_slots[bidx].id));
                    return;
                }
                i++;
            } while (i < g->inv_slot_count);
        }
    }

    switch (mode) {
        case ITEMBOX_SWAP_1X1:
            if (m->equip_slot_idx == slot) {
                m->equip_slot_idx = ITEMBOX_EQUIP_SLOT_NONE;
                m->equip_item_id = 0;
            }
            ret = statcore_find_or_count_empty(0);
            if ((u32)ret < slot) {
                slot = ret;
            }
            g->inv_slots[slot].id = g->box_slots[bidx].id;
            g->inv_slots[slot].qty = g->box_slots[bidx].qty;
            g->inv_slots[slot].flag = g->box_slots[bidx].flag;
            g->box_slots[bidx].id = saved.id;
            g->box_slots[bidx].qty = saved.qty;
            g->box_slots[bidx].flag = saved.flag;
            statmenu_upload_box_icon(ITEMBOX_CENTER_ICON_SLOT, g->box_slots[bidx].id, ICON_ADDR(g->box_slots[bidx].id));
            statmenu_upload_inv_icon((slot >> 1) + slot, ICON_ADDR(g->inv_slots[slot].id));
            statcore_compact_inventory();
            break;
        case ITEMBOX_SWAP_1X2:
            ret = statcore_find_or_count_empty(1);
            if (ret == 1 && g->inv_slots[slot].id == 0) {
case1_full:
                msg_open_dialogue(ITEMBOX_MSG_POS_PACKED, ITEMBOX_MSG_FULL_ID, 8, 0);
                m->routine_2 = ITEMBOX_SUB_WAIT_MSG;
                break;
            }
            if (ret == 0) {
                goto case1_full;
            }
            if (m->equip_slot_idx == slot) {
                m->equip_slot_idx = ITEMBOX_EQUIP_SLOT_NONE;
                m->equip_item_id = 0;
            }
            g->inv_slots[slot].id = 0;
            statcore_compact_inventory();
            statcore_shift_inv_two_slots(1);
            g->inv_slots[0].id = g->inv_slots[1].id = g->box_slots[bidx].id;
            g->inv_slots[0].qty = g->inv_slots[1].qty = g->box_slots[bidx].qty;
            g->inv_slots[0].flag = 1;
            g->inv_slots[1].flag = 2;
            g->box_slots[bidx].id = saved.id;
            g->box_slots[bidx].qty = saved.qty;
            g->box_slots[bidx].flag = saved.flag;
            statmenu_upload_box_icon(ITEMBOX_CENTER_ICON_SLOT, g->box_slots[bidx].id, ICON_ADDR(g->box_slots[bidx].id));
            statmenu_upload_inv_icon(0, ICON_ADDR(g->inv_slots[0].id));
            statmenu_upload_inv_icon(1, ICON_ADDR(g->inv_slots[0].id + ITEMBOX_TWO_SLOT_ICON_OFS));
            break;
        case ITEMBOX_SWAP_2X1:
            if (g->inv_slots[slot].flag == 2) {
                if (m->equip_slot_idx == slot || m->equip_slot_idx == (slot - 1)) {
                    m->equip_slot_idx = ITEMBOX_EQUIP_SLOT_NONE;
                    m->equip_item_id = 0;
                }
                g->inv_slots[slot].id = 0;
                statcore_compact_inventory();
                g->inv_slots[slot - 1].id = 0;
                statcore_compact_inventory();
            } else if (g->inv_slots[slot].flag == 1) {
                if (m->equip_slot_idx == slot || m->equip_slot_idx == (slot + 1)) {
                    m->equip_slot_idx = ITEMBOX_EQUIP_SLOT_NONE;
                    m->equip_item_id = 0;
                }
                g->inv_slots[slot].id = 0;
                statcore_compact_inventory();
                g->inv_slots[slot].id = 0;
                statcore_compact_inventory();
            }
            ret = statcore_find_or_count_empty(0);
            g->inv_slots[ret].id = g->box_slots[bidx].id;
            g->inv_slots[ret].qty = g->box_slots[bidx].qty;
            g->inv_slots[ret].flag = g->box_slots[bidx].flag;
            g->box_slots[bidx].id = saved.id;
            g->box_slots[bidx].qty = saved.qty;
            g->box_slots[bidx].flag = 3;
            statmenu_upload_box_icon(ITEMBOX_CENTER_ICON_SLOT, g->box_slots[bidx].id, ICON_ADDR(g->box_slots[bidx].id));
            statmenu_upload_inv_icon((ret / 2) + ret, ICON_ADDR(g->inv_slots[ret].id));
            break;
        case ITEMBOX_SWAP_2X2:
            if (g->inv_slots[slot].flag == 1) {
                if (m->equip_slot_idx == slot || m->equip_slot_idx == (slot + 1)) {
                    m->equip_slot_idx = ITEMBOX_EQUIP_SLOT_NONE;
                    m->equip_item_id = 0;
                }
                g->inv_slots[slot].id = g->inv_slots[slot + 1].id = g->box_slots[bidx].id;
                g->inv_slots[slot].qty = g->inv_slots[slot + 1].qty = g->box_slots[bidx].qty;
                g->inv_slots[slot].flag = 1;
                g->inv_slots[slot + 1].flag = 2;
                g->box_slots[bidx].id = saved.id;
                g->box_slots[bidx].qty = saved.qty;
                g->box_slots[bidx].flag = 3;
                statmenu_upload_box_icon(ITEMBOX_CENTER_ICON_SLOT, g->box_slots[bidx].id, ICON_ADDR(g->box_slots[bidx].id));
                statmenu_upload_inv_icon((slot >> 1) + slot, ICON_ADDR(g->inv_slots[slot].id));
                statmenu_upload_inv_icon(((slot + 1) >> 1) + slot + 1, ICON_ADDR(g->inv_slots[slot].id + ITEMBOX_TWO_SLOT_ICON_OFS));
            } else {
                if (m->equip_slot_idx == slot || m->equip_slot_idx == (slot - 1)) {
                    m->equip_slot_idx = ITEMBOX_EQUIP_SLOT_NONE;
                    m->equip_item_id = 0;
                }
                g->inv_slots[slot].id = g->inv_slots[slot - 1].id = g->box_slots[bidx].id;
                g->inv_slots[slot].qty = g->inv_slots[slot - 1].qty = g->box_slots[bidx].qty;
                g->inv_slots[slot].flag = 2;
                g->inv_slots[slot - 1].flag = 1;
                g->box_slots[bidx].id = saved.id;
                g->box_slots[bidx].qty = saved.qty;
                g->box_slots[bidx].flag = 3;
                statmenu_upload_box_icon(ITEMBOX_CENTER_ICON_SLOT, g->box_slots[bidx].id, ICON_ADDR(g->box_slots[bidx].id));
                statmenu_upload_inv_icon((slot >> 1) + slot, ICON_ADDR(g->inv_slots[slot].id + ITEMBOX_TWO_SLOT_ICON_OFS));
                statmenu_upload_inv_icon(((slot - 1) >> 1) + slot - 1, ICON_ADDR(g->inv_slots[slot].id));
            }
            break;
    }
}

void itembox_init_ui_primitives(void) {
    UiSpritePrim *p0;
    UiFt4Prim *p4;
    UiTilePrim *p5;
    UiTilePrim *p6;
    s32 i;
    s16 z;
    void *ref;

    p6 = (UiTilePrim *)(RE2_PTR_GET(g_arena_asset_work_buf, u8) + ITEMBOX_TILE_BG_OFS);
    p5 = (UiTilePrim *)(RE2_PTR_GET(g_arena_asset_work_buf, u8) + ITEMBOX_TILE_LINE_OFS);
    p4 = (UiFt4Prim *)(RE2_PTR_GET(g_arena_asset_work_buf, u8) + ITEMBOX_FT4_SLOT_OFS);
    p0 = (UiSpritePrim *)(RE2_PTR_GET(g_arena_asset_work_buf, u8) + ITEMBOX_SPRT_PANEL_OFS);
    z = (s16)((RE2_PTR_ADDR(p4) << 1) & 1U);
    i = ITEMBOX_PANEL_SPRITE_COUNT;
    ref = &g_itembox_icon_atlas_tex;
    do {
        i--;
        prim_set_semi_trans_ft4(p0, 0);
        prim_set_rgb0_ft4(p0, ITEMBOX_PRIM_RGB_NEUTRAL, ITEMBOX_PRIM_RGB_NEUTRAL, ITEMBOX_PRIM_RGB_NEUTRAL);
        prim_set_uv0(p0, k_itembox_panel_sprite_uvs[i].u, k_itembox_panel_sprite_uvs[i].v);
        prim_set_sprt_wh(p0, k_itembox_panel_sprite_uvs[i].w, k_itembox_panel_sprite_uvs[i].h);
        p0->ot_z = z;
        RE2_PTR_SET(p0->tex_ptr, void, ref);
        p0++;
    } while (i != 0);
    if ((RE2_PTR_ADDR(p0) << 1) & 1U) {
        RE2_PTR_SET(p0->tex_ptr, void, ref);
    }
    i = 6;
    do {
        i--;
        prim_set_ft4_uv_wh(p4, ITEMBOX_SLOT_UV_U, (i + 1) * ITEMBOX_SLOT_UV_H, ITEMBOX_SLOT_UV_W, ITEMBOX_SLOT_UV_H);
        RE2_PTR_SET(p4->tex_ptr, void, &g_itembox_slot_atlas_tex);
        p4->ot_z = ITEMBOX_SLOT_OT_Z;
        prim_set_semi_trans_sprt(p4, 0);
        prim_set_rgb0_gt4(p4, ITEMBOX_PRIM_RGB_NEUTRAL, ITEMBOX_PRIM_RGB_NEUTRAL, ITEMBOX_PRIM_RGB_NEUTRAL);
        p4++;
    } while (i != 0);
    i = 2;
    do {
        i--;
        prim_set_semi_trans_tile(p6, 0);
        prim_set_rgb0_tile(p6, ITEMBOX_BG_TILE_RG, ITEMBOX_BG_TILE_RG, ITEMBOX_BG_TILE_B);
        p6++;
    } while (i != 0);
    i = 6;
    do {
        i--;
        prim_set_rgb0_sprt(p5, ITEMBOX_LINE_R, ITEMBOX_LINE_GB, ITEMBOX_LINE_GB);
        prim_set_semi_trans_line(p5, 0);
        p5->code = 0;
        p5++;
    } while (i != 0);
    g_stat_work.panel_x = 7;
    g_stat_work.panel_y = ITEMBOX_PANEL_INIT_Y;
}
