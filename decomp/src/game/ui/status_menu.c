/* game/ui/status_menu.c (18 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define STAT_DOUBLE_SLOT_ITEM_MIN    0xE
#define STAT_DOUBLE_SLOT_ITEM_CNT_U  6U
#define STAT_DOUBLE_SLOT_ICON_BYTES  0x4B0
#define STAT_BOX_DOUBLE_SLOT_OFS     0x19320
#define STAT_ICON_TILE_W             40
#define STAT_ICON_TILE_H             30
#define STAT_ICON_CLEAR_SRC_X        0x50
#define STAT_ICON_ALIGN_X_MASK       0xFFF8
#define STAT_ICON_ALIGN_Y_MASK       0xFFFE
#define STAT_VRAM_CLEAR_X            0x1C0
#define STAT_VRAM_CLEAR_Y            0x100
#define STAT_VRAM_CLEAR_W            0x40
#define STAT_VRAM_CLEAR_H            0x100

#define GAME_FLG_STATUS_ACTIVE       0x8000
#define GAME_FLG_INF_AMMO_USED       0x800000
#define GAME_FLG_SCENARIO_B          0x04000000
#define STAT_EQUIP_SLOT_NONE         0x80
#define STAT_WPN_ID_LIMIT            20
#define STAT_WPN_ID_LIMIT_U          0x14U
#define STAT_AMMO_ITEM_ID_LIMIT      30
#define STAT_ICON_TOTAL_COUNT        0x6A

#define STAT_DIARY_FLAG_LEON_1       0xF
#define STAT_DIARY_FLAG_ROOM_40      0x40
#define STAT_DIARY_FLAG_ROOM_3C      0x3C
#define STAT_DIARY_FLAG_ROOM_4F      0x4F
#define STAT_DIARY_FLAG_ROOM_5A      0x5A
#define STAT_DIARY_FLAG_ROOM_69      0x69
#define STAT_DIARY_FLAG_OFS_A        0xC
#define STAT_DIARY_FLAG_BIT_2B       0x2B
#define STAT_DIARY_FLAG_OFS_B        0x36
#define STAT_DIARY_FLAG_BIT_24       0x24
#define STAT_DIARY_FLAG_CLAIRE_OFS_A 0x2E
#define STAT_DIARY_FLAG_CLAIRE_OFS_B 0x22
#define STAT_DIARY_FLAG_CLAIRE_43    0x43
#define STAT_DIARY_LEON_PAGES_A      11
#define STAT_DIARY_LEON_PAGES_B      12
#define STAT_DIARY_LEON_PAGES_FINAL  14
#define STAT_DIARY_CLAIRE_PAGES_A    10
#define STAT_DIARY_CLAIRE_PAGES_FINAL 14

#define STAT_FADE_IN_SPEED           0x200
#define STAT_FADE_IN_STEP            0x1800
#define STAT_ITEM_NAME_X             0x10
#define STAT_ITEM_NAME_Y             0xAF
#define STAT_FILE_TEX_START_OFS      0x44800
#define STAT_FILE_TEX_END_OFS        0x53E18

#define STAT_PAD_UP                  0x1000
#define STAT_PAD_RIGHT               0x2000
#define STAT_PAD_DOWN                0x4000
#define STAT_PAD_LEFT                0x8000
#define STAT_PAD_VERT_MASK           0x5000
#define STAT_PAD_CONFIRM             0x1000
#define STAT_PAD_CANCEL              0x2000
#define STAT_PAD_CLOSE               0x4000

#define STAT_SFX_CURSOR_MOVE         0x04040000
#define STAT_SFX_CANCEL              0x04050000
#define STAT_SFX_CONFIRM             0x04060000

#define STAT_EQUIP_BOX_CURSOR_IDX    0xA
#define STAT_AUTO_AIM_COMMON_FLAG    0x7E
#define STAT_SUBMENU_SLIDE_START     0x41
#define STAT_SUBMENU_SLIDE_STEP      0xD
#define STAT_MSG_DLG_POS             0x00AF0010
#define STAT_MSG_DLG_FLAGS           0xE400
#define MSG_STATUS_ACTIVE_FLAG       0x80
#define PL_STATUS_POISON_FLAG        0x1000

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect4s;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_flags;
} StatMenuGameFlagsView;
typedef struct {
    s16 x, y, w, h;
} RECT;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_flags;
} StatMenuGameFlagsU32View;
typedef struct {
    u8 pad[0x19A5C];
    s32 game_flags;
} StatMenuGameFlagsS32View;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} StatMenuTileRect;
typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} StatMenuVramRect;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} ItemSlot;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_flags;
    u8 pad19A60[0x7DB8];
    ItemSlot items[256];
} StatMenuAmmoGameView;
typedef struct {
    u8 pad0[8];
    u8 equipped_slot;
} StatMenuEquipSlotView;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} InvSlot;
typedef struct {
    u8 pad0[0x21818];
    InvSlot inv_slots[16];
} StatMenuInvConsumeView;
typedef struct {
    u8 pad0[8];
    u8 equipped_slot;
    u8 pad09[0x23];
    s16 ammo_burst_cnt;
} StatMenuBurstAmmoView;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} StatMenuReloadInvItem;
typedef struct {
    u8 pad[0x21818];
    StatMenuReloadInvItem items[16];
} StatMenuCanReloadGameView;
typedef struct {
    u8 pad[8];
    u8 equipped_slot;
    u8 equip_reserved;
    u8 equipped_weapon_id;
} StatMenuCanReloadWorkView;
typedef struct {
    s32 attr_word;
    F5_PTR_CELL(u8) ammo_item_id_ptr;
} StatMenuItemAttrView;
typedef struct { u8 id; u8 qty; u8 flag; u8 pad; } StatMenuReloadSlot;
typedef struct { u8 pad0[0x21818]; StatMenuReloadSlot inv_slots[16]; } StatMenuReloadGameView;
typedef struct { u8 clip_size; u8 pad1[3]; F5_PTR_CELL(u8) ammo_item_id_ptr; } StatMenuReloadAttrEntry;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} StatMenuCombineSlot;
typedef struct {
    u8 pad0[0x21818];
    StatMenuCombineSlot items[16];
} StatMenuCombineGameView;
typedef struct {
    u8 pad0[0xC];
    u8 cursor_slot;
    u8 selected_slot;
    u8 padE[0xE];
    s8 combine_src_dx;
    s8 combine_src_dy;
    u8 pad1E[2];
    s8 combine_dst_dx;
    s8 combine_dst_dy;
} StatMenuCombineWorkView;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
} Slot4;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_flags;
    u8 pad19A60[0x21818 - 0x19A60];
    Slot4 inv_slots[12];
} StatMenuFadeInGameView;
typedef struct {
    u8 active_flag;
    u8 menu_mode;
    u8 pad02[0xA];
    u8 cursor_slot;
    u8 pad0D[0x26 - 0xD];
    u8 fade_timer_a;
    u8 fade_timer_b;
} StatMenuFadeInWorkView;
typedef struct {
    u8 pad0[0x5C];
    s16 leon_diary_pages;
    s16 pad5E;
    s16 claire_diary_pages;
} StatMenuFileMetaTbl;
typedef struct {
    u8 pad0[0x1825C];
    u16 pad_repeat;
    u8 pad1825E[0xA];
    u32 pad_trg;
    u8 pad1826C[0x17D0];
    s32 sys_flags;
} StatMenuTopBarGameView;
typedef struct {
    u8 active_flag;
    s8 menu_mode;
    s8 grid_state;
    s8 action_step;
    s8 use_step;
    s8 sub_step_a;
    s8 sub_step_b;
    s8 sub_step_c;
    u8 pad08[4];
    s8 cursor_slot;
    u8 pad0D;
    u8 top_bar_idx;
    u8 pad0F[7];
    u8 can_close;
} StatMenuTopBarWorkView;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} StatMenuGridInvItem;
typedef struct {
    u8 pad0[0x1825C];
    u16 pad_repeat;
    u8 pad1825E[0xA];
    u32 pad_trg;
    u8 pad1826C[0x17D0];
    s32 sys_flags;
    u8 pad19A40[0x7A48];
    u8 inv_capacity;
    u8 pad21489[0x38F];
    StatMenuGridInvItem inv[11];
} StatMenuItemGridGameView;
typedef struct {
    u8 pad0;
    s8 menu_mode;
    u8 grid_state;
    u8 action_step;
    s8 use_step;
    u8 pad5[7];
    u8 cursor_slot;
    u8 selected_slot;
    u8 padE;
    u8 action_cursor;
    u8 pad10[6];
    u8 can_close;
    u8 pad17[0x31];
    u16 submenu_slide_x;
} StatMenuItemGridWorkView;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} StatMenuUseInvSlot;
typedef struct {
    u8 pad0[0x19C70];
    u16 pl_status_flags;
    s16 pl_hp;
    u8 pad19C74[0xA];
    s16 pl_max_hp;
    u8 pad19C80[0xB4];
    s16 pl_poison_timer;
    u8 pad19D36[0x7768];
    u16 spray_use_count;
    u8 pad214A0[0x12C];
    u16 used_key_item_id;
    u8 pad215CE[0x24A];
    StatMenuUseInvSlot slots[10];
} StatMenuUseItemGameView;
typedef struct {
    u8 pad0[0xD00C];
    u8 msg_status_flags;
} StatMenuMsgWorkView;
typedef struct {
    u8 active_flag;
    u8 menu_mode;
    u8 grid_state;
    u8 action_step;
    u8 use_step;
    u8 sub_step_a;
    u8 sub_step_b;
    u8 sub_step_c;
    u8 equipped_slot;
    u8 equip_reserved;
    u8 equipped_weapon_id;
    u8 equip_sub_flag;
    u8 cursor_slot;
    u8 padD[9];
    u8 can_close;
    u8 pad17[0x4B];
    s8 heal_fx_type;
    u8 pad63[0x3525];
    s16 pending_heal_hp;
} StatMenuUseItemWorkView;

extern s32 g_stat_ui_main_tex;
extern s32 g_itembox_icon_atlas_tex;
extern s32 g_inf_ammo_weapon_flags;
extern s32 g_stat_cheat_inf_ammo_flag;
extern u8 g_stat_work_equipped_slot;
extern s32 k_tag_itps;
extern u16 k_stat_item_icon_rom_ids[];
extern s32 g_map_visited_room_flags[];
extern StatMenuFileMetaTbl g_stat_file_meta_tbl;
extern u8 g_stat_work_substate;
typedef s32 (*k_statmenu_state_handlers_PcFn)(void);
extern F5_FPTR_CELL(k_statmenu_state_handlers_PcFn) k_statmenu_state_handlers[];
extern s32 g_arena_asset_work_buf;
extern u8 g_statmenu_action_menu_open;
extern s32 g_item_equip_flags;
extern StatMenuMsgWorkView g_msg_work;
extern u8 g_game_state[];
extern u8 g_stat_work[];
extern s32 g_common_flags[];
extern StatMenuReloadAttrEntry g_stat_item_attr_tbl[];

extern u32 statcore_find_or_count_empty(s32);
extern void statcore_shift_inv_two_slots(s32);
extern void statcore_set_inv_slot(u32, s32, s32, s32);
extern s32 statcore_find_item_slot(s32);
extern void statcore_compact_inventory(void);
extern s32 rom_archive_load_entry(u16, void *, s32, void *);
extern void fade_start_channel(s32, s32, s32, s32);
extern s32 fade_is_channel_done(s32);
extern void prim_reset_rdp_cache(void);
extern void task_sleep(s32);
extern void n64_sched_set_audio_pause(s32);
extern s32 statcore_get_health_grade(void);
extern void statdraw_render_msg_box_frame(void);
extern void t64rq_unregister_tex_range(void *, void *, const void *);
extern void sndmgr_queue_sfx_3d(u32, void *);
extern void bitflag_set(void *, s32);
extern void bitflag_clear(void *, s32);
extern void statsub_handle_combine_item(void);
extern void statsub_handle_check_item(void);
extern void statdraw_init_action_submenu(s32, s32);
extern void statdraw_render_action_submenu(u8);
extern s32 msg_open_dialogue(u32, u32, s32, s32);
extern void prim_load_image_rect(void *, void *, void *);
extern void prim_move_image_rect(void *, void *, u32, u32);
extern s32 bitflag_test(void *, s32);
extern void statcore_set_inv_slot_qty(u32, u32);
extern void statcore_draw_item_name(s32, s32, s32, s32);
extern void statdraw_render_all_qty_counts(void);
extern void statdraw_render_primary_cursor(s32);
extern void statdraw_render_portraits(void);
extern void statdraw_render_top_bar(void);
extern void statdraw_render_inv_grid_frame(void);
extern void statdraw_render_equip_box(void);
extern void statdraw_render_ecg_monitor(s32);
void statmenu_upload_inv_icon(u32 tile_idx, void *src_buf);
void statmenu_handle_use_or_equip(void);

void statmenu_insert_item_and_icon(s32 item_id, s32 qty, void *icon_src) {
    u32 empty_slot = statcore_find_or_count_empty(0);
    if ((u32)(item_id - STAT_DOUBLE_SLOT_ITEM_MIN) < STAT_DOUBLE_SLOT_ITEM_CNT_U) {
        statcore_shift_inv_two_slots(1);
        statcore_set_inv_slot(0U, item_id, qty, 1);
        statmenu_upload_inv_icon(0, icon_src);
        statcore_set_inv_slot(1U, item_id, qty, 2);
        statmenu_upload_inv_icon(1, (u8 *)icon_src + STAT_DOUBLE_SLOT_ICON_BYTES);
    } else {
        statcore_set_inv_slot(empty_slot, item_id, qty, 0);
        statmenu_upload_inv_icon((empty_slot >> 1) + empty_slot, icon_src);
    }
}

void statmenu_upload_inv_icon(u32 tile_idx, void *src_buf) {
    Rect4s rect;

    if (((StatMenuGameFlagsView *)g_game_state)->game_flags & GAME_FLG_STATUS_ACTIVE) {
        rect.w = STAT_ICON_TILE_W;
        rect.h = STAT_ICON_TILE_H;
        rect.x = (tile_idx % 3) * STAT_ICON_TILE_W;
        rect.y = (tile_idx / 3) * STAT_ICON_TILE_H;
        prim_load_image_rect(&g_stat_ui_main_tex, &rect, src_buf);
    }
}

void statmenu_upload_box_icon(u32 tile_idx, u32 item_id, u8 *src_buf) {
    RECT r;

    if (((StatMenuGameFlagsU32View *)g_game_state)->game_flags & GAME_FLG_STATUS_ACTIVE) {
        r.w = STAT_ICON_TILE_W;
        r.h = STAT_ICON_TILE_H;
        r.x = (tile_idx % 3) * STAT_ICON_TILE_W;
        r.y = (tile_idx / 3) * STAT_ICON_TILE_H;
        prim_load_image_rect(&g_itembox_icon_atlas_tex, &r, src_buf);
        if (item_id - STAT_DOUBLE_SLOT_ITEM_MIN < STAT_DOUBLE_SLOT_ITEM_CNT_U) {
            r.x = ((tile_idx + 1) % 3) * STAT_ICON_TILE_W;
            r.y = ((tile_idx + 1) / 3) * STAT_ICON_TILE_H;
            prim_load_image_rect(&g_itembox_icon_atlas_tex, &r, src_buf);
            prim_load_image_rect(&g_itembox_icon_atlas_tex, &r, src_buf + STAT_BOX_DOUBLE_SLOT_OFS);
        }
    }
}

void statmenu_copy_inv_icon_tile(u32 src_tile, u32 dst_tile) {
    RECT r;

    if (((StatMenuGameFlagsU32View *)g_game_state)->game_flags & GAME_FLG_STATUS_ACTIVE) {
        r.w = STAT_ICON_TILE_W;
        r.h = STAT_ICON_TILE_H;
        r.x = (src_tile % 3U) * STAT_ICON_TILE_W;
        r.y = (src_tile / 3U) * STAT_ICON_TILE_H;
        prim_move_image_rect(&g_stat_ui_main_tex, &r, ((dst_tile % 3U) * STAT_ICON_TILE_W) & STAT_ICON_ALIGN_X_MASK, ((dst_tile / 3U) * STAT_ICON_TILE_H) & STAT_ICON_ALIGN_Y_MASK);
    }
}

void statmenu_clear_inv_icon_tile(u32 tile_idx) {
    StatMenuTileRect r;
    if (((StatMenuGameFlagsS32View *)g_game_state)->game_flags & GAME_FLG_STATUS_ACTIVE) {
        r.x = STAT_ICON_CLEAR_SRC_X;
        r.y = 0;
        r.w = STAT_ICON_TILE_W;
        r.h = STAT_ICON_TILE_H;
        {
            u32 x = ((tile_idx % 3) * STAT_ICON_TILE_W) & STAT_ICON_ALIGN_X_MASK;
            u32 y = ((tile_idx / 3) * STAT_ICON_TILE_H) & STAT_ICON_ALIGN_Y_MASK;
            prim_move_image_rect(&g_stat_ui_main_tex, &r, x, y);
        }
    }
}

void statmenu_vram_clear_stub(s32 unused_param) {
    StatMenuVramRect s;
    s.a = STAT_VRAM_CLEAR_X;
    s.b = STAT_VRAM_CLEAR_Y;
    s.c = STAT_VRAM_CLEAR_W;
    s.d = STAT_VRAM_CLEAR_H;
}

s32 statmenu_has_weapon_ammo(s32 weapon_id) {
    if (g_stat_cheat_inf_ammo_flag != 0) {
        return 1;
    }
    if (weapon_id == WPN_GATLING_GUN && bitflag_test(&g_inf_ammo_weapon_flags, WPN_GATLING_GUN) != 0) {
        ((StatMenuAmmoGameView *)g_game_state)->game_flags |= GAME_FLG_INF_AMMO_USED;
    }
    if (weapon_id == WPN_SMG && ((StatMenuAmmoGameView *)g_game_state)->items[((StatMenuEquipSlotView *)g_stat_work)->equipped_slot].qty == INVALID_IDX_U8) {
        ((StatMenuAmmoGameView *)g_game_state)->game_flags |= GAME_FLG_INF_AMMO_USED;
        return 1;
    }
    if (weapon_id == WPN_ROCKET_LAUNCHER && ((StatMenuAmmoGameView *)g_game_state)->items[((StatMenuEquipSlotView *)g_stat_work)->equipped_slot].qty == INVALID_IDX_U8) {
        ((StatMenuAmmoGameView *)g_game_state)->game_flags |= GAME_FLG_INF_AMMO_USED;
        return 1;
    }
    if (((StatMenuEquipSlotView *)g_stat_work)->equipped_slot != STAT_EQUIP_SLOT_NONE) {
        if (bitflag_test(&g_inf_ammo_weapon_flags, weapon_id) != 0) {
            return 1;
        }
    }
    if (weapon_id == WPN_SPARK_SHOT) {
        if (((StatMenuEquipSlotView *)g_stat_work)->equipped_slot != STAT_EQUIP_SLOT_NONE) {
            if (((StatMenuAmmoGameView *)g_game_state)->items[((StatMenuEquipSlotView *)g_stat_work)->equipped_slot].qty >= 5) {
                return 1;
            }
        }
        return 0;
    }
    if (((StatMenuEquipSlotView *)g_stat_work)->equipped_slot != STAT_EQUIP_SLOT_NONE) {
        if (((StatMenuAmmoGameView *)g_game_state)->items[((StatMenuEquipSlotView *)g_stat_work)->equipped_slot].qty != 0) {
            return 1;
        }
    }
    return 0;
}

s32 statmenu_consume_weapon_ammo(s32 weapon_id, s32 burst_mode) {
    u32 idx = ((StatMenuBurstAmmoView *)g_stat_work)->equipped_slot;
    u32 cur = ((StatMenuInvConsumeView *)g_game_state)->inv_slots[idx].qty;

    if (bitflag_test(&g_inf_ammo_weapon_flags, weapon_id) != 0) {
        return 1;
    }
    if (cur != INVALID_IDX_U8) {
        if (weapon_id == WPN_SMG || weapon_id == WPN_BERETTA || weapon_id == WPN_GATLING_GUN) {
            ((StatMenuBurstAmmoView *)g_stat_work)->ammo_burst_cnt++;
            if (((StatMenuBurstAmmoView *)g_stat_work)->ammo_burst_cnt < 8) {
                return 1;
            }
            ((StatMenuBurstAmmoView *)g_stat_work)->ammo_burst_cnt = 0;
            if (cur == 0) {
                return 0;
            }
            cur--;
            statcore_set_inv_slot_qty(idx, cur);
        }
        if (weapon_id == WPN_FLAMETHROWER) {
            ((StatMenuBurstAmmoView *)g_stat_work)->ammo_burst_cnt++;
            if (((StatMenuBurstAmmoView *)g_stat_work)->ammo_burst_cnt < 8) {
                return 1;
            }
            ((StatMenuBurstAmmoView *)g_stat_work)->ammo_burst_cnt = 0;
            if (cur == 0) {
                return 0;
            }
            cur--;
            statcore_set_inv_slot_qty(idx, cur);
        }
        if (weapon_id == WPN_SPARK_SHOT) {
            if (burst_mode != 0) {
                cur -= 4;
            } else {
                cur--;
            }
            statcore_set_inv_slot_qty(idx, cur);
            return 1;
        }
        if (cur == 0) {
            return 0;
        }
        statcore_set_inv_slot_qty(idx, cur - 1);
    }
    return 1;
}

u32 statmenu_can_reload_equipped(void) {
    s32 res = statcore_find_item_slot(*F5_PTR_GET(g_stat_item_attr_tbl[((StatMenuCanReloadGameView *)g_game_state)->items[((StatMenuCanReloadWorkView *)g_stat_work)->equipped_slot].id].ammo_item_id_ptr, u8));
    if (((StatMenuCanReloadWorkView *)g_stat_work)->equipped_weapon_id == WPN_ROCKET_LAUNCHER) {
        return 0;
    }
    return ~(u32)res >> 31;
}

void statmenu_reload_equipped_weapon(void) {
    StatMenuReloadAttrEntry *tbl = g_stat_item_attr_tbl;
    StatMenuReloadGameView *g = (StatMenuReloadGameView *)g_game_state;
    StatMenuReloadAttrEntry *item = &tbl[g->inv_slots[g_stat_work_equipped_slot].id];
    u32 amt = item->clip_size;
    s32 slot = statcore_find_item_slot(*F5_PTR_GET(item->ammo_item_id_ptr, u8));
    if (amt < g->inv_slots[slot].qty) {
        g->inv_slots[slot].qty -= amt;
    } else {
        amt = g->inv_slots[slot].qty;
        g->inv_slots[slot].id = 0;
        statcore_compact_inventory();
    }
    statcore_set_inv_slot_qty(g_stat_work_equipped_slot, ((StatMenuReloadGameView *)g_game_state)->inv_slots[g_stat_work_equipped_slot].qty + amt);
}

void statmenu_calc_combine_cursor_step(s32 is_src) {
    StatMenuCombineWorkView *p = (StatMenuCombineWorkView *)g_stat_work;
    u8 flag;
    u32 a, b;

    if (is_src != 0) {
        a = p->selected_slot;
        flag = ((StatMenuCombineGameView *)g_game_state)->items[a].flag;
        if (p->cursor_slot & 1) {
            if (flag != 0) {
                p->combine_src_dx = -2;
            } else if (p->selected_slot & 1) {
                p->combine_src_dx = 0;
            } else {
                p->combine_src_dx = -4;
            }
        } else {
            if (flag != 0) {
                p->combine_src_dx = 2;
            } else if (p->selected_slot & 1) {
                p->combine_src_dx = 4;
            } else {
                p->combine_src_dx = 0;
            }
        }
        b = p->cursor_slot;
        do { a = p->selected_slot; } while (0);
        p->combine_src_dy = ((a >> 1) - (b >> 1)) * 3;
    } else {
        flag = ((StatMenuCombineGameView *)g_game_state)->items[p->cursor_slot].flag;
        if (p->cursor_slot & 1) {
            if (flag != 0) {
                if (p->selected_slot & 1) {
                    p->combine_dst_dx = -2;
                } else {
                    p->combine_dst_dx = 2;
                }
            } else {
                if (p->selected_slot & 1) {
                    p->combine_dst_dx = 0;
                } else {
                    p->combine_dst_dx = 4;
                }
            }
        } else {
            if (flag != 0) {
                if (p->selected_slot & 1) {
                    p->combine_dst_dx = -2;
                } else {
                    p->combine_dst_dx = 2;
                }
            } else {
                if (p->selected_slot & 1) {
                    p->combine_dst_dx = -4;
                } else {
                    p->combine_dst_dx = 0;
                }
            }
        }
        a = p->cursor_slot;
        b = p->selected_slot;
        p->combine_dst_dy = ((a >> 1) - (b >> 1)) * 3;
    }
}

void *statmenu_load_all_item_icons(void *dst_buf) {
    s32 i;
    u8 *cur = dst_buf;

    for (i = 0; i < STAT_ICON_TOTAL_COUNT; i++) {
        cur = F5_PTR(u8, (F5_PTR_ADDR(cur) + 7) & ~7);
        cur += rom_archive_load_entry(k_stat_item_icon_rom_ids[i], cur, 0, &k_tag_itps);
    }
    return cur;
}

void statmenu_open_fade_in(void) {
    StatMenuFadeInWorkView *m = (StatMenuFadeInWorkView *)g_stat_work;

    m->active_flag = 1;
    m->menu_mode = 3;
    m->fade_timer_a = 0;
    m->fade_timer_b = 0;
    if (((StatMenuFadeInGameView *)g_game_state)->game_flags >= 0) {
        if (((StatMenuFadeInGameView *)g_game_state)->game_flags & GAME_FLG_SCENARIO_B) {
            g_stat_file_meta_tbl.leon_diary_pages = 2;
            if (bitflag_test(g_common_flags, STAT_DIARY_FLAG_LEON_1) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 3;
            }
            if (bitflag_test(g_map_visited_room_flags, STAT_DIARY_FLAG_ROOM_40) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 5;
            }
            if (bitflag_test(g_map_visited_room_flags, STAT_DIARY_FLAG_ROOM_3C) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 6;
            }
            if (bitflag_test(g_map_visited_room_flags, STAT_DIARY_FLAG_ROOM_4F) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 8;
            }
            if (bitflag_test(g_map_visited_room_flags, STAT_DIARY_FLAG_ROOM_5A) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 9;
            }
            if (bitflag_test(g_map_visited_room_flags, STAT_DIARY_FLAG_ROOM_69) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = STAT_DIARY_LEON_PAGES_A;
            }
            if (bitflag_test(g_map_visited_room_flags - STAT_DIARY_FLAG_OFS_A, STAT_DIARY_FLAG_BIT_2B) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = STAT_DIARY_LEON_PAGES_B;
            }
            if (bitflag_test(g_map_visited_room_flags - STAT_DIARY_FLAG_OFS_B, STAT_DIARY_FLAG_BIT_24) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = STAT_DIARY_LEON_PAGES_FINAL;
            }
        }
    } else if (((StatMenuFadeInGameView *)g_game_state)->game_flags & GAME_FLG_SCENARIO_B) {
        g_stat_file_meta_tbl.claire_diary_pages = 2;
        if (bitflag_test(g_common_flags, 0) != 0) {
            g_stat_file_meta_tbl.claire_diary_pages = 4;
        }
        if (bitflag_test(g_common_flags + STAT_DIARY_FLAG_CLAIRE_OFS_A, STAT_DIARY_FLAG_ROOM_40) != 0) {
            g_stat_file_meta_tbl.claire_diary_pages = 6;
        }
        if (bitflag_test(g_common_flags + STAT_DIARY_FLAG_CLAIRE_OFS_A, STAT_DIARY_FLAG_ROOM_4F) != 0) {
            g_stat_file_meta_tbl.claire_diary_pages = 9;
        }
        if (bitflag_test(g_common_flags + STAT_DIARY_FLAG_CLAIRE_OFS_B, STAT_DIARY_FLAG_BIT_2B) != 0) {
            g_stat_file_meta_tbl.claire_diary_pages = STAT_DIARY_CLAIRE_PAGES_A;
        }
        if (bitflag_test(g_common_flags - 8, STAT_DIARY_FLAG_CLAIRE_43) != 0) {
            g_stat_file_meta_tbl.claire_diary_pages = STAT_DIARY_CLAIRE_PAGES_FINAL;
        }
    }
    fade_start_channel(STAT_FADE_IN_SPEED, -STAT_FADE_IN_STEP, 7, 1);
    do {
        task_sleep(1);
        prim_reset_rdp_cache();
        statdraw_render_msg_box_frame();
        statdraw_render_inv_grid_frame();
        statdraw_render_equip_box();
        statdraw_render_ecg_monitor(statcore_get_health_grade());
        statdraw_render_portraits();
        statdraw_render_top_bar();
        statcore_draw_item_name(STAT_ITEM_NAME_X, STAT_ITEM_NAME_Y, 2, ((StatMenuFadeInGameView *)g_game_state)->inv_slots[m->cursor_slot].a);
        statdraw_render_all_qty_counts();
        statdraw_render_primary_cursor(((StatMenuFadeInGameView *)g_game_state)->inv_slots[m->cursor_slot].c);
    } while (fade_is_channel_done(0) == 0);
    n64_sched_set_audio_pause(1);
}

s32 statmenu_update_and_draw(void) {
    prim_reset_rdp_cache();
    statdraw_render_msg_box_frame();
    statdraw_render_inv_grid_frame();
    statdraw_render_equip_box();
    statdraw_render_ecg_monitor(statcore_get_health_grade());
    statdraw_render_portraits();
    statdraw_render_top_bar();
    statdraw_render_all_qty_counts();
    return F5_FPTR_GET(k_statmenu_state_handlers[g_stat_work_substate], k_statmenu_state_handlers_PcFn)();
}

void statmenu_free_file_textures(void) {
    t64rq_unregister_tex_range(F5_PTR(void, g_arena_asset_work_buf + STAT_FILE_TEX_START_OFS), F5_PTR(void, g_arena_asset_work_buf + STAT_FILE_TEX_END_OFS), NULL);
    g_stat_work_substate = 2;
}

enum StatMenuTopBarTab {
    STATMENU_TOPBAR_MODE5 = 0,
    STATMENU_TOPBAR_MODE4 = 1,
    STATMENU_TOPBAR_MODE3 = 2,
    STATMENU_TOPBAR_EXIT  = 3
};

void statmenu_handle_top_bar(void) {
    StatMenuTopBarWorkView *p = (StatMenuTopBarWorkView *)g_stat_work;
    StatMenuTopBarGameView *g = (StatMenuTopBarGameView *)g_game_state;
    s32 prev;

    prev = p->top_bar_idx;
    p->can_close = 1;
    if (g->sys_flags < 0) {
        if (g->pad_repeat & STAT_PAD_RIGHT) {
            if (p->top_bar_idx < 3) {
                p->top_bar_idx++;
            }
        }
        if (g->pad_repeat & STAT_PAD_LEFT) {
            if (p->top_bar_idx != 0) {
                p->top_bar_idx--;
            }
        }
        if (prev != p->top_bar_idx) {
            sndmgr_queue_sfx_3d(STAT_SFX_CURSOR_MOVE, NULL);
        }
    }
    if (g->pad_trg & STAT_PAD_CONFIRM) {
        switch (p->top_bar_idx) {
        case STATMENU_TOPBAR_MODE5:
        case STATMENU_TOPBAR_MODE4:
        case STATMENU_TOPBAR_MODE3:
            p->menu_mode = 5 - p->top_bar_idx;
            p->grid_state = 0;
            p->action_step = 0;
            p->use_step = 0;
            p->sub_step_a = 0;
            p->sub_step_b = 0;
            p->sub_step_c = 0;
            p->cursor_slot = 0;
            sndmgr_queue_sfx_3d(STAT_SFX_CONFIRM, NULL);
            break;
        case STATMENU_TOPBAR_EXIT:
            p->menu_mode = 0;
            sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
            break;
        }
    }
    if (g->pad_trg & STAT_PAD_CANCEL) {
        sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
        p->menu_mode = 0;
    }
    if (((StatMenuTopBarGameView *)g_game_state)->pad_trg & STAT_PAD_CLOSE) {
        if (((StatMenuTopBarWorkView *)g_stat_work)->can_close == 1) {
            sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
            ((StatMenuTopBarWorkView *)g_stat_work)->menu_mode = 0;
        }
    }
}

enum StatMenuGridState {
    STATMENU_GRID_SELECT_SLOT         = 0,
    STATMENU_GRID_SUBMENU_SELECT      = 1,
    STATMENU_GRID_SUBMENU_EXEC        = 2,
    STATMENU_GRID_SUBMENU_OPEN_SLIDE  = 3,
    STATMENU_GRID_SUBMENU_CLOSE_SLIDE = 4
};

enum StatMenuActionStep {
    STATMENU_ACTION_TOGGLE_AUTO  = 0,
    STATMENU_ACTION_COMBINE      = 1,
    STATMENU_ACTION_CHECK        = 2,
    STATMENU_ACTION_USE_OR_EQUIP = 3
};

void statmenu_handle_item_grid(void) {
    StatMenuItemGridWorkView *m = (StatMenuItemGridWorkView *)g_stat_work;
    StatMenuItemGridGameView *g = (StatMenuItemGridGameView *)g_game_state;
    s32 old_c;

    switch (m->grid_state) {
        case STATMENU_GRID_SELECT_SLOT:
            old_c = m->cursor_slot;
            m->can_close = 1;
            if (((StatMenuItemGridGameView *)g_game_state)->sys_flags < 0) {
                if ((g->pad_repeat & STAT_PAD_RIGHT) && (m->cursor_slot < g->inv_capacity - 1)) {
                    if (g->inv[m->cursor_slot].flag == 1) {
                        m->cursor_slot++;
                    }
                    m->cursor_slot++;
                }
                if (g->pad_repeat & STAT_PAD_LEFT) {
                    if ((m->cursor_slot != 0) && (m->cursor_slot != STAT_EQUIP_BOX_CURSOR_IDX)) {
                        if (g->inv[m->cursor_slot].flag == 2) {
                            if (m->cursor_slot == 1) {
                                m->cursor_slot++;
                            } else {
                                m->cursor_slot--;
                            }
                        }
                        m->cursor_slot--;
                    }
                }
                if (g->pad_repeat & STAT_PAD_DOWN) {
                    if (m->cursor_slot < g->inv_capacity - 2) {
                        m->cursor_slot += 2;
                    } else if (m->cursor_slot == STAT_EQUIP_BOX_CURSOR_IDX) {
                        m->cursor_slot = 1;
                    }
                }
                if (g->pad_repeat & STAT_PAD_UP) {
                    if (m->cursor_slot == STAT_EQUIP_BOX_CURSOR_IDX) {
                        m->menu_mode = 2;
                        sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
                        goto case0_end;
                    } else if (m->cursor_slot >= 2U) {
                        m->cursor_slot -= 2;
                    } else {
                        m->cursor_slot = STAT_EQUIP_BOX_CURSOR_IDX;
                    }
                }
                if (old_c != m->cursor_slot) {
                    sndmgr_queue_sfx_3d(STAT_SFX_CURSOR_MOVE, NULL);
                }
            }
            if ((g->pad_trg & STAT_PAD_CONFIRM) && g->inv[m->cursor_slot].id != 0) {
                u8 id;
                g_statmenu_action_menu_open = 0;
                id = g->inv[m->cursor_slot].id;
                if (id < STAT_WPN_ID_LIMIT_U) {
                    if (id == WPN_HANDGUN_CUSTOM) {
                        s32 has = bitflag_test(g_common_flags, STAT_AUTO_AIM_COMMON_FLAG) != 0;
                        statdraw_init_action_submenu((has << 1) | 1, 1);
                        g_statmenu_action_menu_open = 1;
                    } else {
                        statdraw_init_action_submenu(1, 0);
                    }
                } else {
                    statdraw_init_action_submenu(0, 0);
                }
                sndmgr_queue_sfx_3d(STAT_SFX_CONFIRM, NULL);
                m->grid_state = 3;
                m->action_step = 0;
                m->submenu_slide_x += STAT_SUBMENU_SLIDE_START;
            } else if (g->pad_trg & STAT_PAD_CANCEL) {
                sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
                m->menu_mode = 2;
            } else if (((StatMenuItemGridGameView *)g_game_state)->pad_trg & STAT_PAD_CLOSE) {
                if (((StatMenuItemGridWorkView *)g_stat_work)->can_close == 1) {
                    sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
                    ((StatMenuItemGridWorkView *)g_stat_work)->menu_mode = 0;
                }
            }
case0_end:
            statcore_draw_item_name(STAT_ITEM_NAME_X, STAT_ITEM_NAME_Y, 2, g->inv[m->cursor_slot].id);
            break;
        case STATMENU_GRID_SUBMENU_SELECT:
            m->can_close = 1;
            if (((StatMenuItemGridGameView *)g_game_state)->sys_flags < 0) {
                if (g_statmenu_action_menu_open != 0) {
                    if (g->pad_repeat & STAT_PAD_DOWN) {
                        if (m->action_cursor == 0) {
                            m->action_cursor = 3;
                        } else {
                            m->action_cursor--;
                        }
                    }
                    if (g->pad_repeat & STAT_PAD_UP) {
                        if (m->action_cursor == 3) {
                            m->action_cursor = 0;
                        } else {
                            m->action_cursor++;
                        }
                    }
                } else {
                    if (g->pad_repeat & STAT_PAD_DOWN) {
                        if (m->action_cursor == 1) {
                            m->action_cursor = 3;
                        } else {
                            m->action_cursor--;
                        }
                    }
                    if (g->pad_repeat & STAT_PAD_UP) {
                        if (m->action_cursor == 3) {
                            m->action_cursor = 1;
                        } else {
                            m->action_cursor++;
                        }
                    }
                }
                if (g->pad_repeat & STAT_PAD_VERT_MASK) {
                    sndmgr_queue_sfx_3d(STAT_SFX_CURSOR_MOVE, NULL);
                }
            }
            if (g->pad_trg & STAT_PAD_CONFIRM) {
                m->grid_state = 2;
                m->use_step = 0;
                m->action_step = m->action_cursor;
                m->selected_slot = m->cursor_slot;
                sndmgr_queue_sfx_3d(STAT_SFX_CONFIRM, NULL);
            } else if (g->pad_trg & STAT_PAD_CANCEL) {
                m->grid_state = 4;
                m->action_step = 0;
                sndmgr_queue_sfx_3d(STAT_SFX_CANCEL, NULL);
            }
            statdraw_render_action_submenu(g_statmenu_action_menu_open);
            break;
        case STATMENU_GRID_SUBMENU_EXEC:
            statdraw_render_action_submenu(g_statmenu_action_menu_open);
            switch (m->action_step) {
                case STATMENU_ACTION_TOGGLE_AUTO: {
                    s32 v;
                    if (bitflag_test(g_common_flags, STAT_AUTO_AIM_COMMON_FLAG) != 0) {
                        bitflag_clear(g_common_flags, STAT_AUTO_AIM_COMMON_FLAG);
                        v = 0;
                    } else {
                        bitflag_set(g_common_flags, STAT_AUTO_AIM_COMMON_FLAG);
                        v = 2;
                    }
                    statdraw_init_action_submenu(v | 1, 1);
                    m->action_cursor = 0;
                    m->grid_state = 1;
                    m->action_step = 0;
                    break;
                }
                case STATMENU_ACTION_COMBINE:
                    statsub_handle_combine_item();
                    break;
                case STATMENU_ACTION_CHECK:
                    statsub_handle_check_item();
                    break;
                case STATMENU_ACTION_USE_OR_EQUIP:
                    statmenu_handle_use_or_equip();
                    break;
            }
            break;
        case STATMENU_GRID_SUBMENU_OPEN_SLIDE:
            if (m->action_step++ >= 4U) {
                m->grid_state = 1;
                m->action_step = 0;
            }
            m->submenu_slide_x -= STAT_SUBMENU_SLIDE_STEP;
            statdraw_render_action_submenu(g_statmenu_action_menu_open);
            break;
        case STATMENU_GRID_SUBMENU_CLOSE_SLIDE:
            if (m->action_step++ >= 4U) {
                m->grid_state = 0;
                m->action_step = 0;
            }
            m->submenu_slide_x += STAT_SUBMENU_SLIDE_STEP;
            statdraw_render_action_submenu(g_statmenu_action_menu_open);
            break;
    }
    statdraw_render_primary_cursor(g->inv[m->cursor_slot].flag);
}

enum StatMenuUseStep {
    STATMENU_USE_EVALUATE_ITEM    = 0,
    STATMENU_USE_WAIT_MSG         = 1,
    STATMENU_USE_CONSUME_SLOT     = 2,
    STATMENU_USE_TRIGGER_KEY_ITEM = 3,
    STATMENU_USE_WAIT_HEAL_FX     = 4
};

enum StatMenuRecoveryItemId {
    STATMENU_ITEM_FIRST_AID_SPRAY = 35,
    STATMENU_ITEM_GREEN_HERB      = 38,
    STATMENU_ITEM_BLUE_HERB       = 40,
    STATMENU_ITEM_MIX_GG          = 41,
    STATMENU_ITEM_MIX_GR          = 42,
    STATMENU_ITEM_MIX_GB          = 43,
    STATMENU_ITEM_MIX_GGG         = 44,
    STATMENU_ITEM_MIX_GGB         = 45,
    STATMENU_ITEM_MIX_GRB         = 46
};

void statmenu_handle_use_or_equip(void) {
    StatMenuUseItemWorkView *bf = (StatMenuUseItemWorkView *)g_stat_work;
    StatMenuUseItemGameView *g = (StatMenuUseItemGameView *)g_game_state;
    s16 heal;

    bf->can_close = 0;
    if (g->slots[bf->cursor_slot].id < STAT_WPN_ID_LIMIT) {
        bf->grid_state = 4;
        bf->action_step = 0;
        if (bf->equipped_slot == bf->cursor_slot) {
            bf->equipped_slot = STAT_EQUIP_SLOT_NONE;
            bf->equipped_weapon_id = 0;
        } else {
            bf->equipped_slot = bf->cursor_slot;
            bf->equipped_weapon_id = g->slots[bf->cursor_slot].id;
        }
        return;
    }

    switch (bf->use_step) {
        case STATMENU_USE_EVALUATE_ITEM:
            if (g->slots[bf->cursor_slot].id < STAT_AMMO_ITEM_ID_LIMIT) {
                msg_open_dialogue(STAT_MSG_DLG_POS, STAT_MSG_DLG_FLAGS, 5, 0);
                bf->use_step = 1;
                break;
            }
            switch (g->slots[bf->cursor_slot].id) {
                case STATMENU_ITEM_FIRST_AID_SPRAY:
                    g->spray_use_count++;
                    bf->pending_heal_hp = g->pl_max_hp;
                m1_f62:
                    bf->heal_fx_type = 1;
                    break;
                case STATMENU_ITEM_GREEN_HERB:
                    bf->pending_heal_hp = g->pl_max_hp >> 2;
                    goto m1_f62;
                case STATMENU_ITEM_BLUE_HERB:
                    bf->pending_heal_hp = 0;
                    g->pl_poison_timer = 0;
                    bf->heal_fx_type = 2;
                    break;
                case STATMENU_ITEM_MIX_GG:
                    bf->pending_heal_hp = g->pl_max_hp >> 1;
                    goto m1_f62;
                case STATMENU_ITEM_MIX_GR:
                    bf->pending_heal_hp = g->pl_max_hp;
                    goto m1_f62;
                case STATMENU_ITEM_MIX_GB:
                    heal = g->pl_max_hp >> 2;
                    goto m3;
                case STATMENU_ITEM_MIX_GGG:
                    bf->pending_heal_hp = g->pl_max_hp;
                    goto m1_f62;
                case STATMENU_ITEM_MIX_GGB:
                    heal = g->pl_max_hp >> 1;
                    goto m3;
                case STATMENU_ITEM_MIX_GRB:
                    heal = g->pl_max_hp;
                m3:
                    do { bf->pending_heal_hp = heal; } while (0);
                    g->pl_poison_timer = 0;
                    bf->heal_fx_type = 3;
                    break;
                default:
                    goto do_default;
            }
            bf->use_step = 4;
            break;
        do_default:
            if (bitflag_test(&g_item_equip_flags, g->slots[bf->cursor_slot].id) != 0) {
                bf->use_step = 3;
            } else {
                msg_open_dialogue(STAT_MSG_DLG_POS, STAT_MSG_DLG_FLAGS, 7, 0);
                bf->use_step = 1;
            }
            break;
        case STATMENU_USE_WAIT_MSG:
            if (!(g_msg_work.msg_status_flags & MSG_STATUS_ACTIVE_FLAG)) {
                bf->grid_state = 4;
                bf->action_step = 0;
            }
            break;
        case STATMENU_USE_CONSUME_SLOT:
            statcore_set_inv_slot(bf->cursor_slot, 0, 0, 0);
            { u32 c = bf->cursor_slot; statmenu_clear_inv_icon_tile((c >> 1) + c); }
            bf->action_step = 1;
            bf->use_step = 2;
            bf->sub_step_b = 0;
            bf->sub_step_a = 0;
            break;
        case STATMENU_USE_TRIGGER_KEY_ITEM:
            g->used_key_item_id = g->slots[bf->cursor_slot].id;
            bf->menu_mode = 0;
            break;
        case STATMENU_USE_WAIT_HEAL_FX:
            if (bf->heal_fx_type == 0) {
                bf->use_step = 2;
                g->pl_status_flags &= ~PL_STATUS_POISON_FLAG;
                g->pl_hp += bf->pending_heal_hp;
                if (g->pl_hp >= g->pl_max_hp) {
                    g->pl_hp = g->pl_max_hp;
                }
            }
            break;
    }
}
