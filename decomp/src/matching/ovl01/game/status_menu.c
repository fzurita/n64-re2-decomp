/* Merged Pure-C TU: ovl01/game/ovl01_mod_239 (18 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect4s;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19a5c;
} S8c970Glob;
typedef struct {
    s16 x, y, w, h;
} RECT;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
} S_800c76b0;
typedef struct {
    u8 pad[0x19A5C];
    s32 f19a5c;
} G800c76b0;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect8cc1c;
typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} S8ccbc;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} ItemSlot;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u8 pad19A60[0x7DB8];
    ItemSlot items[256];
} GlobalC76B0;
typedef struct {
    u8 pad0[8];
    u8 f08;
} Global12BF98;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} InvSlot;
typedef struct {
    u8 pad0[0x21818];
    InvSlot f21818[16];
} GlobalC76B0_u7;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09[0x23];
    s16 f2C;
} GlobalBF98;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Item8d00c;
typedef struct {
    u8 pad[0x21818];
    Item8d00c items[16];
} G800c76b0_u8;
typedef struct {
    u8 pad[8];
    u8 f8;
    u8 f9;
    u8 fa;
} S8012bf98;
typedef struct {
    s32 f0;
    u8 *f4;
} S8012ffa8;
typedef struct { u8 f0; u8 f1; u8 f2; u8 f3; } Inv8d090;
typedef struct { u8 pad0[0x21818]; Inv8d090 f21818[16]; } S_800c76b0_u9;
typedef struct { u8 f0; u8 pad1[3]; u8 *f4; } Item8d090;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S_item;
typedef struct {
    u8 pad0[0x21818];
    S_item items[16];
} S_800c76b0_u10;
typedef struct {
    u8 pad0[0xC];
    u8 fC;
    u8 fD;
    u8 padE[0xE];
    s8 f1C;
    s8 f1D;
    u8 pad1E[2];
    s8 f20;
    s8 f21;
} S_8012bf98;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
} Slot4;
typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
    u8 pad19A60[0x21818 - 0x19A60];
    Slot4 f21818[12];
} GlobalC76B0_u12;
typedef struct {
    u8 f00;
    u8 f01;
    u8 pad02[0xA];
    u8 f0C;
    u8 pad0D[0x26 - 0xD];
    u8 f26;
    u8 f27;
} S_12bf98;
typedef struct {
    u8 pad0[0x5C];
    s16 f5C;
    s16 pad5E;
    s16 f60;
} S_1302d0;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
} GlobalC76B0_u15;
typedef struct {
    u8 f00;
    s8 f01;
    s8 f02;
    s8 f03;
    s8 f04;
    s8 f05;
    s8 f06;
    s8 f07;
    u8 pad08[4];
    s8 f0C;
    u8 pad0D;
    u8 f0E;
    u8 pad0F[7];
    u8 f16;
} Global12BF98_u15;
typedef struct {
    u8 id;
    u8 qty;
    u8 flag;
    u8 pad;
} Item4;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
    u8 pad19A40[0x7A48];
    u8 f21488;
    u8 pad21489[0x38F];
    Item4 inv[11];
} GlobalC76B0_u16;
typedef struct {
    u8 pad0;
    s8 f1;
    u8 f2;
    u8 f3;
    s8 f4;
    u8 pad5[7];
    u8 fC;
    u8 fD;
    u8 padE;
    u8 fF;
    u8 pad10[6];
    u8 f16;
    u8 pad17[0x31];
    u16 f48;
} Menu8D;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot8def4;
typedef struct {
    u8 pad0[0x19C70];
    u16 f19C70;
    s16 f19C72;
    u8 pad19C74[0xA];
    s16 f19C7E;
    u8 pad19C80[0xB4];
    s16 f19D34;
    u8 pad19D36[0x7768];
    u16 f2149E;
    u8 pad214A0[0x12C];
    u16 f215CC;
    u8 pad215CE[0x24A];
    Slot8def4 slots[10];
} S_c76b0;
typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
} S_fe288;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9;
    u8 fA;
    u8 fB;
    u8 fC;
    u8 padD[9];
    u8 f16;
    u8 pad17[0x4B];
    s8 f62;
    u8 pad63[0x3525];
    s16 f3588;
} S_bf98;

extern s32 g_stat_ui_main_tex;
extern s32 g_itembox_icon_atlas_tex;
extern s32 g_inf_ammo_weapon_flags;
extern s32 g_stat_cheat_inf_ammo_flag;
extern u8 g_stat_work_equipped_slot;
extern s32 k_tag_itps;
extern u16 k_stat_item_icon_rom_ids[];
extern s32 g_map_visited_room_flags[];
extern S_1302d0 g_stat_file_meta_tbl;
extern u8 g_stat_work_substate;
extern s32 (*k_statmenu_state_handlers[])(void);
extern s32 g_arena_asset_work_buf;
extern u8 g_statmenu_action_menu_open;
extern s32 g_item_equip_flags;
extern S_fe288 g_msg_work;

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
void statmenu_upload_inv_icon(u32 arg0, s32 arg1);
void statmenu_handle_use_or_equip(void);

void statmenu_insert_item_and_icon(s32 arg0, s32 arg1, s32 arg2) {
    u32 temp_s0 = statcore_find_or_count_empty(0);
    if ((u32)(arg0 - 0xE) < 6U) {
        statcore_shift_inv_two_slots(1);
        statcore_set_inv_slot(0U, arg0, arg1, 1);
        statmenu_upload_inv_icon(0, arg2);
        statcore_set_inv_slot(1U, arg0, arg1, 2);
        statmenu_upload_inv_icon(1, arg2 + 0x4B0);
    } else {
        statcore_set_inv_slot(temp_s0, arg0, arg1, 0);
        statmenu_upload_inv_icon((temp_s0 >> 1) + temp_s0, arg2);
    }
}

void statmenu_upload_inv_icon(u32 arg0, s32 arg1) {
    extern void prim_load_image_rect(void *, Rect4s *, s32, u32);
    extern S8c970Glob g_game_state;

    Rect4s rect;

    if (g_game_state.f19a5c & 0x8000) {
        rect.w = 40;
        rect.h = 30;
        rect.x = (arg0 % 3) * 40;
        rect.y = (arg0 / 3) * 30;
        prim_load_image_rect(&g_stat_ui_main_tex, &rect, arg1, arg0);
    }
}

void statmenu_upload_box_icon(u32 arg0, u32 arg1, u8 *arg2) {
    extern void prim_load_image_rect(void *, RECT *, void *);
    extern S_800c76b0 g_game_state;

    RECT r;

    if (g_game_state.f19A5C & 0x8000) {
        r.w = 40;
        r.h = 30;
        r.x = (arg0 % 3) * 40;
        r.y = (arg0 / 3) * 30;
        prim_load_image_rect(&g_itembox_icon_atlas_tex, &r, arg2);
        if (arg1 - 14 < 6) {
            r.x = ((arg0 + 1) % 3) * 40;
            r.y = ((arg0 + 1) / 3) * 30;
            prim_load_image_rect(&g_itembox_icon_atlas_tex, &r, arg2);
            prim_load_image_rect(&g_itembox_icon_atlas_tex, &r, arg2 + 0x19320);
        }
    }
}

void statmenu_copy_inv_icon_tile(u32 arg0, u32 arg1) {
    extern void prim_move_image_rect(void *, RECT *, u32, u32);
    extern S_800c76b0 g_game_state;

    RECT r;

    if (g_game_state.f19A5C & 0x8000) {
        r.w = 40;
        r.h = 30;
        r.x = (arg0 % 3U) * 40;
        r.y = (arg0 / 3U) * 30;
        prim_move_image_rect(&g_stat_ui_main_tex, &r, ((arg1 % 3U) * 40) & 0xFFF8, ((arg1 / 3U) * 30) & 0xFFFE);
    }
}

void statmenu_clear_inv_icon_tile(u32 arg0) {
    extern void prim_move_image_rect(void *, Rect8cc1c *, u32, u32);
    extern G800c76b0 g_game_state;

    Rect8cc1c r;
    if (g_game_state.f19a5c & 0x8000) {
        r.x = 0x50;
        r.y = 0;
        r.w = 0x28;
        r.h = 0x1E;
        {
            u32 x = ((arg0 % 3) * 0x28) & 0xFFF8;
            u32 y = ((arg0 / 3) * 0x1E) & 0xFFFE;
            prim_move_image_rect(&g_stat_ui_main_tex, &r, x, y);
        }
    }
}

void statmenu_vram_clear_stub(s32 arg0) {
    S8ccbc s;
    s.a = 0x1C0;
    s.b = 0x100;
    s.c = 0x40;
    s.d = 0x100;
}

s32 statmenu_has_weapon_ammo(s32 arg0) {
    extern s32 bitflag_test(void *, s32);
    extern GlobalC76B0 g_game_state;
    extern Global12BF98 g_stat_work;

    if (g_stat_cheat_inf_ammo_flag != 0) {
        return 1;
    }
    if (arg0 == 18 && bitflag_test(&g_inf_ammo_weapon_flags, 18) != 0) {
        g_game_state.f19A5C |= 0x800000;
    }
    if (arg0 == 15 && g_game_state.items[g_stat_work.f08].f1 == 0xFF) {
        g_game_state.f19A5C |= 0x800000;
        return 1;
    }
    if (arg0 == 17 && g_game_state.items[g_stat_work.f08].f1 == 0xFF) {
        g_game_state.f19A5C |= 0x800000;
        return 1;
    }
    if (g_stat_work.f08 != 0x80) {
        if (bitflag_test(&g_inf_ammo_weapon_flags, arg0) != 0) {
            return 1;
        }
    }
    if (arg0 == 14) {
        if (g_stat_work.f08 != 0x80) {
            if (g_game_state.items[g_stat_work.f08].f1 >= 5) {
                return 1;
            }
        }
        return 0;
    }
    if (g_stat_work.f08 != 0x80) {
        if (g_game_state.items[g_stat_work.f08].f1 != 0) {
            return 1;
        }
    }
    return 0;
}

s32 statmenu_consume_weapon_ammo(s32 arg0, s32 arg1) {
    extern s32 bitflag_test(void *, s32);
    extern void statcore_set_inv_slot_qty(u32, u32);
    extern GlobalC76B0_u7 g_game_state;
    extern GlobalBF98 g_stat_work;

    u32 idx = g_stat_work.f08;
    u32 cur = g_game_state.f21818[idx].f1;

    if (bitflag_test(&g_inf_ammo_weapon_flags, arg0) != 0) {
        return 1;
    }
    if (cur != 0xFF) {
        if (arg0 == 15 || arg0 == 19 || arg0 == 18) {
            g_stat_work.f2C++;
            if (g_stat_work.f2C < 8) {
                return 1;
            }
            g_stat_work.f2C = 0;
            if (cur == 0) {
                return 0;
            }
            cur--;
            statcore_set_inv_slot_qty(idx, cur);
        }
        if (arg0 == 16) {
            g_stat_work.f2C++;
            if (g_stat_work.f2C < 8) {
                return 1;
            }
            g_stat_work.f2C = 0;
            if (cur == 0) {
                return 0;
            }
            cur--;
            statcore_set_inv_slot_qty(idx, cur);
        }
        if (arg0 == 14) {
            if (arg1 != 0) {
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
    extern G800c76b0_u8 g_game_state;
    extern S8012bf98 g_stat_work;
    extern S8012ffa8 g_stat_item_attr_tbl[];

    s32 res = statcore_find_item_slot(*g_stat_item_attr_tbl[g_game_state.items[g_stat_work.f8].f0].f4);
    if (g_stat_work.fa == 0x11) {
        return 0;
    }
    return ~(u32)res >> 31;
}

void statmenu_reload_equipped_weapon(void) {
    extern void statcore_set_inv_slot_qty(s32, s32);
    extern S_800c76b0_u9 g_game_state;
    extern Item8d090 g_stat_item_attr_tbl[];

    Item8d090 *tbl = g_stat_item_attr_tbl;
    S_800c76b0_u9 *g = &g_game_state;
    Item8d090 *item = &tbl[g->f21818[g_stat_work_equipped_slot].f0];
    u32 amt = item->f0;
    s32 slot = statcore_find_item_slot(*item->f4);
    if (amt < g->f21818[slot].f1) {
        g->f21818[slot].f1 -= amt;
    } else {
        amt = g->f21818[slot].f1;
        g->f21818[slot].f0 = 0;
        statcore_compact_inventory();
    }
    statcore_set_inv_slot_qty(g_stat_work_equipped_slot, g_game_state.f21818[g_stat_work_equipped_slot].f1 + amt);
}

void statmenu_calc_combine_cursor_step(s32 arg0) {
    extern S_800c76b0_u10 g_game_state;
    extern S_8012bf98 g_stat_work;

    S_8012bf98 *p = &g_stat_work;
    u8 flag;
    u32 a, b;

    if (arg0 != 0) {
        a = p->fD;
        flag = g_game_state.items[a].f2;
        if (p->fC & 1) {
            if (flag != 0) {
                p->f1C = -2;
            } else if (p->fD & 1) {
                p->f1C = 0;
            } else {
                p->f1C = -4;
            }
        } else {
            if (flag != 0) {
                p->f1C = 2;
            } else if (p->fD & 1) {
                p->f1C = 4;
            } else {
                p->f1C = 0;
            }
        }
        b = p->fC;
        do { a = p->fD; } while (0);
        p->f1D = ((a >> 1) - (b >> 1)) * 3;
    } else {
        flag = g_game_state.items[p->fC].f2;
        if (p->fC & 1) {
            if (flag != 0) {
                if (p->fD & 1) {
                    p->f20 = -2;
                } else {
                    p->f20 = 2;
                }
            } else {
                if (p->fD & 1) {
                    p->f20 = 0;
                } else {
                    p->f20 = 4;
                }
            }
        } else {
            if (flag != 0) {
                if (p->fD & 1) {
                    p->f20 = -2;
                } else {
                    p->f20 = 2;
                }
            } else {
                if (p->fD & 1) {
                    p->f20 = -4;
                } else {
                    p->f20 = 0;
                }
            }
        }
        a = p->fC;
        b = p->fD;
        p->f21 = ((a >> 1) - (b >> 1)) * 3;
    }
}

s32 statmenu_load_all_item_icons(s32 arg0) {
    s32 i;
    s32 cur = arg0;

    for (i = 0; i < 0x6A; i++) {
        cur = (cur + 7) & ~7;
        cur += rom_archive_load_entry(k_stat_item_icon_rom_ids[i], cur, 0, &k_tag_itps);
    }
    return cur;
}

void statmenu_open_fade_in(void) {
    extern s32 bitflag_test(void *, s32);
    extern void statcore_draw_item_name(s32, s32, s32, s32);
    extern void statdraw_render_all_qty_counts(void);
    extern void statdraw_render_primary_cursor(s32);
    extern void statdraw_render_portraits(void);
    extern void statdraw_render_top_bar(void);
    extern void statdraw_render_inv_grid_frame(void);
    extern void statdraw_render_equip_box(void);
    extern void statdraw_render_ecg_monitor(s32);
    extern GlobalC76B0_u12 g_game_state;
    extern s32 g_common_flags[];
    extern S_12bf98 g_stat_work;

    S_12bf98 *m = &g_stat_work;

    m->f00 = 1;
    m->f01 = 3;
    m->f26 = 0;
    m->f27 = 0;
    if (g_game_state.f19A5C >= 0) {
        if (g_game_state.f19A5C & 0x04000000) {
            g_stat_file_meta_tbl.f5C = 2;
            if (bitflag_test(g_common_flags, 0xF) != 0) {
                g_stat_file_meta_tbl.f5C = 3;
            }
            if (bitflag_test(g_map_visited_room_flags, 0x40) != 0) {
                g_stat_file_meta_tbl.f5C = 5;
            }
            if (bitflag_test(g_map_visited_room_flags, 0x3C) != 0) {
                g_stat_file_meta_tbl.f5C = 6;
            }
            if (bitflag_test(g_map_visited_room_flags, 0x4F) != 0) {
                g_stat_file_meta_tbl.f5C = 8;
            }
            if (bitflag_test(g_map_visited_room_flags, 0x5A) != 0) {
                g_stat_file_meta_tbl.f5C = 9;
            }
            if (bitflag_test(g_map_visited_room_flags, 0x69) != 0) {
                g_stat_file_meta_tbl.f5C = 11;
            }
            if (bitflag_test(g_map_visited_room_flags - 0xC, 0x2B) != 0) {
                g_stat_file_meta_tbl.f5C = 12;
            }
            if (bitflag_test(g_map_visited_room_flags - 0x36, 0x24) != 0) {
                g_stat_file_meta_tbl.f5C = 14;
            }
        }
    } else if (g_game_state.f19A5C & 0x04000000) {
        g_stat_file_meta_tbl.f60 = 2;
        if (bitflag_test(g_common_flags, 0) != 0) {
            g_stat_file_meta_tbl.f60 = 4;
        }
        if (bitflag_test(g_common_flags + 0x2E, 0x40) != 0) {
            g_stat_file_meta_tbl.f60 = 6;
        }
        if (bitflag_test(g_common_flags + 0x2E, 0x4F) != 0) {
            g_stat_file_meta_tbl.f60 = 9;
        }
        if (bitflag_test(g_common_flags + 0x22, 0x2B) != 0) {
            g_stat_file_meta_tbl.f60 = 10;
        }
        if (bitflag_test(g_common_flags - 8, 0x43) != 0) {
            g_stat_file_meta_tbl.f60 = 14;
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
        statcore_draw_item_name(0x10, 0xAF, 2, g_game_state.f21818[m->f0C].a);
        statdraw_render_all_qty_counts();
        statdraw_render_primary_cursor(g_game_state.f21818[m->f0C].c);
    } while (fade_is_channel_done(0) == 0);
    n64_sched_set_audio_pause(1);
}

s32 statmenu_update_and_draw(void) {
    extern s32 statdraw_render_all_qty_counts(void);
    extern s32 statdraw_render_portraits(void);
    extern s32 statdraw_render_top_bar(void);
    extern s32 statdraw_render_inv_grid_frame(void);
    extern s32 statdraw_render_equip_box(void);
    extern s32 statdraw_render_ecg_monitor();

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

void statmenu_handle_top_bar(void) {
    extern GlobalC76B0_u15 g_game_state;
    extern Global12BF98_u15 g_stat_work;

    Global12BF98_u15 *p = &g_stat_work;
    GlobalC76B0_u15 *g = &g_game_state;
    s32 prev;

    prev = p->f0E;
    p->f16 = 1;
    if (g->f19A3C < 0) {
        if (g->f1825C & 0x2000) {
            if (p->f0E < 3) {
                p->f0E++;
            }
        }
        if (g->f1825C & 0x8000) {
            if (p->f0E != 0) {
                p->f0E--;
            }
        }
        if (prev != p->f0E) {
            sndmgr_queue_sfx_3d(0x04040000, 0);
        }
    }
    if (g->f18268 & 0x1000) {
        switch (p->f0E) {
        case 0:
        case 1:
        case 2:
            p->f01 = 5 - p->f0E;
            p->f02 = 0;
            p->f03 = 0;
            p->f04 = 0;
            p->f05 = 0;
            p->f06 = 0;
            p->f07 = 0;
            p->f0C = 0;
            sndmgr_queue_sfx_3d(0x04060000, 0);
            break;
        case 3:
            p->f01 = 0;
            sndmgr_queue_sfx_3d(0x04050000, 0);
            break;
        }
    }
    if (g->f18268 & 0x2000) {
        sndmgr_queue_sfx_3d(0x04050000, 0);
        p->f01 = 0;
    }
    if (g_game_state.f18268 & 0x4000) {
        if (g_stat_work.f16 == 1) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            g_stat_work.f01 = 0;
        }
    }
}

void statmenu_handle_item_grid(void) {
    extern s32 bitflag_test(void *, s32);
    extern void statcore_draw_item_name(s32, s32, s32, u8);
    extern void statdraw_render_primary_cursor(u8);
    extern GlobalC76B0_u16 g_game_state;
    extern s32 g_common_flags;
    extern Menu8D g_stat_work;

    Menu8D *m = &g_stat_work;
    GlobalC76B0_u16 *g = &g_game_state;
    s32 old_c;

    switch (m->f2) {
        case 0:
            old_c = m->fC;
            m->f16 = 1;
            if (g_game_state.f19A3C < 0) {
                if ((g->f1825C & 0x2000) && (m->fC < g->f21488 - 1)) {
                    if (g->inv[m->fC].flag == 1) {
                        m->fC++;
                    }
                    m->fC++;
                }
                if (g->f1825C & 0x8000) {
                    if ((m->fC != 0) && (m->fC != 0xA)) {
                        if (g->inv[m->fC].flag == 2) {
                            if (m->fC == 1) {
                                m->fC++;
                            } else {
                                m->fC--;
                            }
                        }
                        m->fC--;
                    }
                }
                if (g->f1825C & 0x4000) {
                    if (m->fC < g->f21488 - 2) {
                        m->fC += 2;
                    } else if (m->fC == 0xA) {
                        m->fC = 1;
                    }
                }
                if (g->f1825C & 0x1000) {
                    if (m->fC == 0xA) {
                        m->f1 = 2;
                        sndmgr_queue_sfx_3d(0x04050000, 0);
                        goto case0_end;
                    } else if (m->fC >= 2U) {
                        m->fC -= 2;
                    } else {
                        m->fC = 0xA;
                    }
                }
                if (old_c != m->fC) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if ((g->f18268 & 0x1000) && g->inv[m->fC].id != 0) {
                u8 id;
                g_statmenu_action_menu_open = 0;
                id = g->inv[m->fC].id;
                if (id < 0x14U) {
                    if (id == 4) {
                        s32 has = bitflag_test(&g_common_flags, 0x7E) != 0;
                        statdraw_init_action_submenu((has << 1) | 1, 1);
                        g_statmenu_action_menu_open = 1;
                    } else {
                        statdraw_init_action_submenu(1, 0);
                    }
                } else {
                    statdraw_init_action_submenu(0, 0);
                }
                sndmgr_queue_sfx_3d(0x04060000, 0);
                m->f2 = 3;
                m->f3 = 0;
                m->f48 += 0x41;
            } else if (g->f18268 & 0x2000) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                m->f1 = 2;
            } else if (g_game_state.f18268 & 0x4000) {
                if (g_stat_work.f16 == 1) {
                    sndmgr_queue_sfx_3d(0x04050000, 0);
                    g_stat_work.f1 = 0;
                }
            }
case0_end:
            statcore_draw_item_name(0x10, 0xAF, 2, g->inv[m->fC].id);
            break;
        case 1:
            m->f16 = 1;
            if (g_game_state.f19A3C < 0) {
                if (g_statmenu_action_menu_open != 0) {
                    if (g->f1825C & 0x4000) {
                        if (m->fF == 0) {
                            m->fF = 3;
                        } else {
                            m->fF--;
                        }
                    }
                    if (g->f1825C & 0x1000) {
                        if (m->fF == 3) {
                            m->fF = 0;
                        } else {
                            m->fF++;
                        }
                    }
                } else {
                    if (g->f1825C & 0x4000) {
                        if (m->fF == 1) {
                            m->fF = 3;
                        } else {
                            m->fF--;
                        }
                    }
                    if (g->f1825C & 0x1000) {
                        if (m->fF == 3) {
                            m->fF = 1;
                        } else {
                            m->fF++;
                        }
                    }
                }
                if (g->f1825C & 0x5000) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if (g->f18268 & 0x1000) {
                m->f2 = 2;
                m->f4 = 0;
                m->f3 = m->fF;
                m->fD = m->fC;
                sndmgr_queue_sfx_3d(0x04060000, 0);
            } else if (g->f18268 & 0x2000) {
                m->f2 = 4;
                m->f3 = 0;
                sndmgr_queue_sfx_3d(0x04050000, 0);
            }
            statdraw_render_action_submenu(g_statmenu_action_menu_open);
            break;
        case 2:
            statdraw_render_action_submenu(g_statmenu_action_menu_open);
            switch (m->f3) {
                case 0: {
                    s32 v;
                    if (bitflag_test(&g_common_flags, 0x7E) != 0) {
                        bitflag_clear(&g_common_flags, 0x7E);
                        v = 0;
                    } else {
                        bitflag_set(&g_common_flags, 0x7E);
                        v = 2;
                    }
                    statdraw_init_action_submenu(v | 1, 1);
                    m->fF = 0;
                    m->f2 = 1;
                    m->f3 = 0;
                    break;
                }
                case 1:
                    statsub_handle_combine_item();
                    break;
                case 2:
                    statsub_handle_check_item();
                    break;
                case 3:
                    statmenu_handle_use_or_equip();
                    break;
            }
            break;
        case 3:
            if (m->f3++ >= 4U) {
                m->f2 = 1;
                m->f3 = 0;
            }
            m->f48 -= 0xD;
            statdraw_render_action_submenu(g_statmenu_action_menu_open);
            break;
        case 4:
            if (m->f3++ >= 4U) {
                m->f2 = 0;
                m->f3 = 0;
            }
            m->f48 += 0xD;
            statdraw_render_action_submenu(g_statmenu_action_menu_open);
            break;
    }
    statdraw_render_primary_cursor(g->inv[m->fC].flag);
}

void statmenu_handle_use_or_equip(void) {
    extern s32 bitflag_test(void *, u32);
    extern S_c76b0 g_game_state;
    extern S_bf98 g_stat_work;

    S_bf98 *bf = &g_stat_work;
    S_c76b0 *g = &g_game_state;
    s16 heal;

    bf->f16 = 0;
    if (g->slots[bf->fC].f0 < 20) {
        bf->f2 = 4;
        bf->f3 = 0;
        if (bf->f8 == bf->fC) {
            bf->f8 = 0x80;
            bf->fA = 0;
        } else {
            bf->f8 = bf->fC;
            bf->fA = g->slots[bf->fC].f0;
        }
        return;
    }

    switch (bf->f4) {
        case 0:
            if (g->slots[bf->fC].f0 < 30) {
                msg_open_dialogue(0x00AF0010, 0xE400, 5, 0);
                bf->f4 = 1;
                break;
            }
            switch (g->slots[bf->fC].f0) {
                case 35:
                    g->f2149E++;
                    bf->f3588 = g->f19C7E;
                m1_f62:
                    bf->f62 = 1;
                    break;
                case 38:
                    bf->f3588 = g->f19C7E >> 2;
                    goto m1_f62;
                case 40:
                    bf->f3588 = 0;
                    g->f19D34 = 0;
                    bf->f62 = 2;
                    break;
                case 41:
                    bf->f3588 = g->f19C7E >> 1;
                    goto m1_f62;
                case 42:
                    bf->f3588 = g->f19C7E;
                    goto m1_f62;
                case 43:
                    heal = g->f19C7E >> 2;
                    goto m3;
                case 44:
                    bf->f3588 = g->f19C7E;
                    goto m1_f62;
                case 45:
                    heal = g->f19C7E >> 1;
                    goto m3;
                case 46:
                    heal = g->f19C7E;
                m3:
                    do { bf->f3588 = heal; } while (0);
                    g->f19D34 = 0;
                    bf->f62 = 3;
                    break;
                default:
                    goto do_default;
            }
            bf->f4 = 4;
            break;
        do_default:
            if (bitflag_test(&g_item_equip_flags, g->slots[bf->fC].f0) != 0) {
                bf->f4 = 3;
            } else {
                msg_open_dialogue(0x00AF0010, 0xE400, 7, 0);
                bf->f4 = 1;
            }
            break;
        case 1:
            if (!(g_msg_work.fD00C & 0x80)) {
                bf->f2 = 4;
                bf->f3 = 0;
            }
            break;
        case 2:
            statcore_set_inv_slot(bf->fC, 0, 0, 0);
            { u32 c = bf->fC; statmenu_clear_inv_icon_tile((c >> 1) + c); }
            bf->f3 = 1;
            bf->f4 = 2;
            bf->f6 = 0;
            bf->f5 = 0;
            break;
        case 3:
            g->f215CC = g->slots[bf->fC].f0;
            bf->f1 = 0;
            break;
        case 4:
            if (bf->f62 == 0) {
                bf->f4 = 2;
                g->f19C70 &= ~0x1000;
                g->f19C72 += bf->f3588;
                if (g->f19C72 >= g->f19C7E) {
                    g->f19C72 = g->f19C7E;
                }
            }
            break;
    }
}
