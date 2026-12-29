/* game/ui/status_menu.c (18 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
    u8 *ammo_item_id_ptr;
} StatMenuItemAttrView;
typedef struct { u8 id; u8 qty; u8 flag; u8 pad; } StatMenuReloadSlot;
typedef struct { u8 pad0[0x21818]; StatMenuReloadSlot inv_slots[16]; } StatMenuReloadGameView;
typedef struct { u8 clip_size; u8 pad1[3]; u8 *ammo_item_id_ptr; } StatMenuReloadAttrEntry;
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
extern s32 (*k_statmenu_state_handlers[])(void);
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
extern s32 rom_archive_load_entry(u16, s32, s32, void *);
extern void fade_start_channel(s32, s32, s32, s32);
extern s32 fade_is_channel_done(s32);
extern void prim_reset_rdp_cache(void);
extern void task_sleep(s32);
extern void n64_sched_set_audio_pause(s32);
extern s32 statcore_get_health_grade(void);
extern void statdraw_render_msg_box_frame(void);
extern s32 t64rq_unregister_tex_range();
extern void sndmgr_queue_sfx_3d(s32, s32);
extern void bitflag_set(void *, s32);
extern void bitflag_clear(void *, s32);
extern void statsub_handle_combine_item(void);
extern void statsub_handle_check_item(void);
extern void statdraw_init_action_submenu(s32, s32);
extern void statdraw_render_action_submenu(u8);
extern void msg_open_dialogue(u32, u32, s32, s32);
extern void prim_load_image_rect();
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
void statmenu_upload_inv_icon(u32 tile_idx, s32 src_addr);
void statmenu_handle_use_or_equip(void);

void statmenu_insert_item_and_icon(s32 item_id, s32 qty, s32 icon_src) {
    u32 empty_slot = statcore_find_or_count_empty(0);
    if ((u32)(item_id - 0xE) < 6U) {
        statcore_shift_inv_two_slots(1);
        statcore_set_inv_slot(0U, item_id, qty, 1);
        statmenu_upload_inv_icon(0, icon_src);
        statcore_set_inv_slot(1U, item_id, qty, 2);
        statmenu_upload_inv_icon(1, icon_src + 0x4B0);
    } else {
        statcore_set_inv_slot(empty_slot, item_id, qty, 0);
        statmenu_upload_inv_icon((empty_slot >> 1) + empty_slot, icon_src);
    }
}

void statmenu_upload_inv_icon(u32 tile_idx, s32 src_addr) {
    Rect4s rect;

    if (((StatMenuGameFlagsView *)g_game_state)->game_flags & 0x8000) {
        rect.w = 40;
        rect.h = 30;
        rect.x = (tile_idx % 3) * 40;
        rect.y = (tile_idx / 3) * 30;
        prim_load_image_rect(&g_stat_ui_main_tex, &rect, src_addr, tile_idx);
    }
}

void statmenu_upload_box_icon(u32 tile_idx, u32 item_id, u8 *src_buf) {
    RECT r;

    if (((StatMenuGameFlagsU32View *)g_game_state)->game_flags & 0x8000) {
        r.w = 40;
        r.h = 30;
        r.x = (tile_idx % 3) * 40;
        r.y = (tile_idx / 3) * 30;
        prim_load_image_rect(&g_itembox_icon_atlas_tex, &r, src_buf);
        if (item_id - 14 < 6) {
            r.x = ((tile_idx + 1) % 3) * 40;
            r.y = ((tile_idx + 1) / 3) * 30;
            prim_load_image_rect(&g_itembox_icon_atlas_tex, &r, src_buf);
            prim_load_image_rect(&g_itembox_icon_atlas_tex, &r, src_buf + 0x19320);
        }
    }
}

void statmenu_copy_inv_icon_tile(u32 src_tile, u32 dst_tile) {
    RECT r;

    if (((StatMenuGameFlagsU32View *)g_game_state)->game_flags & 0x8000) {
        r.w = 40;
        r.h = 30;
        r.x = (src_tile % 3U) * 40;
        r.y = (src_tile / 3U) * 30;
        prim_move_image_rect(&g_stat_ui_main_tex, &r, ((dst_tile % 3U) * 40) & 0xFFF8, ((dst_tile / 3U) * 30) & 0xFFFE);
    }
}

void statmenu_clear_inv_icon_tile(u32 tile_idx) {
    StatMenuTileRect r;
    if (((StatMenuGameFlagsS32View *)g_game_state)->game_flags & 0x8000) {
        r.x = 0x50;
        r.y = 0;
        r.w = 0x28;
        r.h = 0x1E;
        {
            u32 x = ((tile_idx % 3) * 0x28) & 0xFFF8;
            u32 y = ((tile_idx / 3) * 0x1E) & 0xFFFE;
            prim_move_image_rect(&g_stat_ui_main_tex, &r, x, y);
        }
    }
}

void statmenu_vram_clear_stub(s32 unused_param) {
    StatMenuVramRect s;
    s.a = 0x1C0;
    s.b = 0x100;
    s.c = 0x40;
    s.d = 0x100;
}

s32 statmenu_has_weapon_ammo(s32 weapon_id) {
    if (g_stat_cheat_inf_ammo_flag != 0) {
        return 1;
    }
    if (weapon_id == 18 && bitflag_test(&g_inf_ammo_weapon_flags, 18) != 0) {
        ((StatMenuAmmoGameView *)g_game_state)->game_flags |= 0x800000;
    }
    if (weapon_id == 15 && ((StatMenuAmmoGameView *)g_game_state)->items[((StatMenuEquipSlotView *)g_stat_work)->equipped_slot].qty == 0xFF) {
        ((StatMenuAmmoGameView *)g_game_state)->game_flags |= 0x800000;
        return 1;
    }
    if (weapon_id == 17 && ((StatMenuAmmoGameView *)g_game_state)->items[((StatMenuEquipSlotView *)g_stat_work)->equipped_slot].qty == 0xFF) {
        ((StatMenuAmmoGameView *)g_game_state)->game_flags |= 0x800000;
        return 1;
    }
    if (((StatMenuEquipSlotView *)g_stat_work)->equipped_slot != 0x80) {
        if (bitflag_test(&g_inf_ammo_weapon_flags, weapon_id) != 0) {
            return 1;
        }
    }
    if (weapon_id == 14) {
        if (((StatMenuEquipSlotView *)g_stat_work)->equipped_slot != 0x80) {
            if (((StatMenuAmmoGameView *)g_game_state)->items[((StatMenuEquipSlotView *)g_stat_work)->equipped_slot].qty >= 5) {
                return 1;
            }
        }
        return 0;
    }
    if (((StatMenuEquipSlotView *)g_stat_work)->equipped_slot != 0x80) {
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
    if (cur != 0xFF) {
        if (weapon_id == 15 || weapon_id == 19 || weapon_id == 18) {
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
        if (weapon_id == 16) {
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
        if (weapon_id == 14) {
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
    s32 res = statcore_find_item_slot(*g_stat_item_attr_tbl[((StatMenuCanReloadGameView *)g_game_state)->items[((StatMenuCanReloadWorkView *)g_stat_work)->equipped_slot].id].ammo_item_id_ptr);
    if (((StatMenuCanReloadWorkView *)g_stat_work)->equipped_weapon_id == 0x11) {
        return 0;
    }
    return ~(u32)res >> 31;
}

void statmenu_reload_equipped_weapon(void) {
    StatMenuReloadAttrEntry *tbl = g_stat_item_attr_tbl;
    StatMenuReloadGameView *g = (StatMenuReloadGameView *)g_game_state;
    StatMenuReloadAttrEntry *item = &tbl[g->inv_slots[g_stat_work_equipped_slot].id];
    u32 amt = item->clip_size;
    s32 slot = statcore_find_item_slot(*item->ammo_item_id_ptr);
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

s32 statmenu_load_all_item_icons(s32 dst_addr) {
    s32 i;
    s32 cur = dst_addr;

    for (i = 0; i < 0x6A; i++) {
        cur = (cur + 7) & ~7;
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
        if (((StatMenuFadeInGameView *)g_game_state)->game_flags & 0x04000000) {
            g_stat_file_meta_tbl.leon_diary_pages = 2;
            if (bitflag_test(g_common_flags, 0xF) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 3;
            }
            if (bitflag_test(g_map_visited_room_flags, 0x40) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 5;
            }
            if (bitflag_test(g_map_visited_room_flags, 0x3C) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 6;
            }
            if (bitflag_test(g_map_visited_room_flags, 0x4F) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 8;
            }
            if (bitflag_test(g_map_visited_room_flags, 0x5A) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 9;
            }
            if (bitflag_test(g_map_visited_room_flags, 0x69) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 11;
            }
            if (bitflag_test(g_map_visited_room_flags - 0xC, 0x2B) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 12;
            }
            if (bitflag_test(g_map_visited_room_flags - 0x36, 0x24) != 0) {
                g_stat_file_meta_tbl.leon_diary_pages = 14;
            }
        }
    } else if (((StatMenuFadeInGameView *)g_game_state)->game_flags & 0x04000000) {
        g_stat_file_meta_tbl.claire_diary_pages = 2;
        if (bitflag_test(g_common_flags, 0) != 0) {
            g_stat_file_meta_tbl.claire_diary_pages = 4;
        }
        if (bitflag_test(g_common_flags + 0x2E, 0x40) != 0) {
            g_stat_file_meta_tbl.claire_diary_pages = 6;
        }
        if (bitflag_test(g_common_flags + 0x2E, 0x4F) != 0) {
            g_stat_file_meta_tbl.claire_diary_pages = 9;
        }
        if (bitflag_test(g_common_flags + 0x22, 0x2B) != 0) {
            g_stat_file_meta_tbl.claire_diary_pages = 10;
        }
        if (bitflag_test(g_common_flags - 8, 0x43) != 0) {
            g_stat_file_meta_tbl.claire_diary_pages = 14;
        }
    }
    fade_start_channel(0x200, -0x1800, 7, 1);
    do {
        task_sleep(1);
        prim_reset_rdp_cache();
        statdraw_render_msg_box_frame();
        statdraw_render_inv_grid_frame();
        statdraw_render_equip_box();
        statdraw_render_ecg_monitor(statcore_get_health_grade());
        statdraw_render_portraits();
        statdraw_render_top_bar();
        statcore_draw_item_name(0x10, 0xAF, 2, ((StatMenuFadeInGameView *)g_game_state)->inv_slots[m->cursor_slot].a);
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
    return k_statmenu_state_handlers[g_stat_work_substate]();
}

void statmenu_free_file_textures(void) {
    t64rq_unregister_tex_range(g_arena_asset_work_buf + 0x44800, g_arena_asset_work_buf + 0x53E18, 0);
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
        if (g->pad_repeat & 0x2000) {
            if (p->top_bar_idx < 3) {
                p->top_bar_idx++;
            }
        }
        if (g->pad_repeat & 0x8000) {
            if (p->top_bar_idx != 0) {
                p->top_bar_idx--;
            }
        }
        if (prev != p->top_bar_idx) {
            sndmgr_queue_sfx_3d(0x04040000, 0);
        }
    }
    if (g->pad_trg & 0x1000) {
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
            sndmgr_queue_sfx_3d(0x04060000, 0);
            break;
        case STATMENU_TOPBAR_EXIT:
            p->menu_mode = 0;
            sndmgr_queue_sfx_3d(0x04050000, 0);
            break;
        }
    }
    if (g->pad_trg & 0x2000) {
        sndmgr_queue_sfx_3d(0x04050000, 0);
        p->menu_mode = 0;
    }
    if (((StatMenuTopBarGameView *)g_game_state)->pad_trg & 0x4000) {
        if (((StatMenuTopBarWorkView *)g_stat_work)->can_close == 1) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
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
                if ((g->pad_repeat & 0x2000) && (m->cursor_slot < g->inv_capacity - 1)) {
                    if (g->inv[m->cursor_slot].flag == 1) {
                        m->cursor_slot++;
                    }
                    m->cursor_slot++;
                }
                if (g->pad_repeat & 0x8000) {
                    if ((m->cursor_slot != 0) && (m->cursor_slot != 0xA)) {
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
                if (g->pad_repeat & 0x4000) {
                    if (m->cursor_slot < g->inv_capacity - 2) {
                        m->cursor_slot += 2;
                    } else if (m->cursor_slot == 0xA) {
                        m->cursor_slot = 1;
                    }
                }
                if (g->pad_repeat & 0x1000) {
                    if (m->cursor_slot == 0xA) {
                        m->menu_mode = 2;
                        sndmgr_queue_sfx_3d(0x04050000, 0);
                        goto case0_end;
                    } else if (m->cursor_slot >= 2U) {
                        m->cursor_slot -= 2;
                    } else {
                        m->cursor_slot = 0xA;
                    }
                }
                if (old_c != m->cursor_slot) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if ((g->pad_trg & 0x1000) && g->inv[m->cursor_slot].id != 0) {
                u8 id;
                g_statmenu_action_menu_open = 0;
                id = g->inv[m->cursor_slot].id;
                if (id < 0x14U) {
                    if (id == 4) {
                        s32 has = bitflag_test(g_common_flags, 0x7E) != 0;
                        statdraw_init_action_submenu((has << 1) | 1, 1);
                        g_statmenu_action_menu_open = 1;
                    } else {
                        statdraw_init_action_submenu(1, 0);
                    }
                } else {
                    statdraw_init_action_submenu(0, 0);
                }
                sndmgr_queue_sfx_3d(0x04060000, 0);
                m->grid_state = 3;
                m->action_step = 0;
                m->submenu_slide_x += 0x41;
            } else if (g->pad_trg & 0x2000) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                m->menu_mode = 2;
            } else if (((StatMenuItemGridGameView *)g_game_state)->pad_trg & 0x4000) {
                if (((StatMenuItemGridWorkView *)g_stat_work)->can_close == 1) {
                    sndmgr_queue_sfx_3d(0x04050000, 0);
                    ((StatMenuItemGridWorkView *)g_stat_work)->menu_mode = 0;
                }
            }
case0_end:
            statcore_draw_item_name(0x10, 0xAF, 2, g->inv[m->cursor_slot].id);
            break;
        case STATMENU_GRID_SUBMENU_SELECT:
            m->can_close = 1;
            if (((StatMenuItemGridGameView *)g_game_state)->sys_flags < 0) {
                if (g_statmenu_action_menu_open != 0) {
                    if (g->pad_repeat & 0x4000) {
                        if (m->action_cursor == 0) {
                            m->action_cursor = 3;
                        } else {
                            m->action_cursor--;
                        }
                    }
                    if (g->pad_repeat & 0x1000) {
                        if (m->action_cursor == 3) {
                            m->action_cursor = 0;
                        } else {
                            m->action_cursor++;
                        }
                    }
                } else {
                    if (g->pad_repeat & 0x4000) {
                        if (m->action_cursor == 1) {
                            m->action_cursor = 3;
                        } else {
                            m->action_cursor--;
                        }
                    }
                    if (g->pad_repeat & 0x1000) {
                        if (m->action_cursor == 3) {
                            m->action_cursor = 1;
                        } else {
                            m->action_cursor++;
                        }
                    }
                }
                if (g->pad_repeat & 0x5000) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if (g->pad_trg & 0x1000) {
                m->grid_state = 2;
                m->use_step = 0;
                m->action_step = m->action_cursor;
                m->selected_slot = m->cursor_slot;
                sndmgr_queue_sfx_3d(0x04060000, 0);
            } else if (g->pad_trg & 0x2000) {
                m->grid_state = 4;
                m->action_step = 0;
                sndmgr_queue_sfx_3d(0x04050000, 0);
            }
            statdraw_render_action_submenu(g_statmenu_action_menu_open);
            break;
        case STATMENU_GRID_SUBMENU_EXEC:
            statdraw_render_action_submenu(g_statmenu_action_menu_open);
            switch (m->action_step) {
                case STATMENU_ACTION_TOGGLE_AUTO: {
                    s32 v;
                    if (bitflag_test(g_common_flags, 0x7E) != 0) {
                        bitflag_clear(g_common_flags, 0x7E);
                        v = 0;
                    } else {
                        bitflag_set(g_common_flags, 0x7E);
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
            m->submenu_slide_x -= 0xD;
            statdraw_render_action_submenu(g_statmenu_action_menu_open);
            break;
        case STATMENU_GRID_SUBMENU_CLOSE_SLIDE:
            if (m->action_step++ >= 4U) {
                m->grid_state = 0;
                m->action_step = 0;
            }
            m->submenu_slide_x += 0xD;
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
    if (g->slots[bf->cursor_slot].id < 20) {
        bf->grid_state = 4;
        bf->action_step = 0;
        if (bf->equipped_slot == bf->cursor_slot) {
            bf->equipped_slot = 0x80;
            bf->equipped_weapon_id = 0;
        } else {
            bf->equipped_slot = bf->cursor_slot;
            bf->equipped_weapon_id = g->slots[bf->cursor_slot].id;
        }
        return;
    }

    switch (bf->use_step) {
        case STATMENU_USE_EVALUATE_ITEM:
            if (g->slots[bf->cursor_slot].id < 30) {
                msg_open_dialogue(0x00AF0010, 0xE400, 5, 0);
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
                msg_open_dialogue(0x00AF0010, 0xE400, 7, 0);
                bf->use_step = 1;
            }
            break;
        case STATMENU_USE_WAIT_MSG:
            if (!(g_msg_work.msg_status_flags & 0x80)) {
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
                g->pl_status_flags &= ~0x1000;
                g->pl_hp += bf->pending_heal_hp;
                if (g->pl_hp >= g->pl_max_hp) {
                    g->pl_hp = g->pl_max_hp;
                }
            }
            break;
    }
}
