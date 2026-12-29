/* Merged Pure-C TU: ovl01/game/ovl01_mod_104 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 pad0[0x19A5C];
    s32 f19A5C;
} GlobalC76B0;
typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
} Struct28;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot4;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
} Entry3;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09;
    u8 f0A;
} Global12BF98;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x1C];
    s32 f19A5C;
    u8 pad19A60[0x28];
    u8 f19A88;
    u8 pad19A89[0x79FF];
    u8 f21488;
    u8 pad21489[0x1F];
    s32 f214A8;
    u8 pad214AC[0x378];
    u8 f21824;
    u8 f21825;
    u8 f21826;
    u8 pad21827[0x11D];
    u8 f21944[24];
    u8 pad2195C[7];
    u8 f21963[8];
    u8 f2196B;
} GlobalC76B0_u1;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
} Slot4_u2;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad19A40[0x19A5C - 0x19A40];
    s32 f19A5C;
    u8 pad19A60[0x19C70 - 0x19A60];
    u16 f19C70;
    u8 pad19C72[0x2148E - 0x19C72];
    u8 f2148E;
    u8 pad2148F[0x214A8 - 0x2148F];
    u8 f214A8[0x21818 - 0x214A8];
    Slot4_u2 f21818[12];
} GlobalC76B0_u2;
typedef struct {
    u8 f00[8];
    u8 f08;
    u8 pad09[7];
    u8 f10;
    u8 pad11[0xA];
    u8 f1B;
    u8 pad1C[0x10];
    s16 f2C;
    u8 pad2E[0x358A - 0x2E];
    u8 f358A;
    u8 f358B;
} S_12bf98;
typedef struct {
    u8 pad0[0xF];
    u8 f0F;
    u8 pad10[0xF];
    u8 f1F;
    u8 pad20[0xF];
    u8 f2F;
    u8 pad30[0x50];
    u8 f80;
    u8 f81;
    u8 f82;
    u8 f83;
    s16 f84;
    s16 f86;
    u8 pad88[0x9F - 0x88];
    u8 f9F;
    u8 padA0[0xF];
    u8 fAF;
} SubCB4;
typedef struct {
    SubCB4 *arr[1];
    u8 pad04[4];
} EntCB4;
typedef void (*Fn8b794)(void);
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Slot8b794;
typedef struct {
    u8 pad0[0x2C];
    void *f2C;
} Room8b794;
typedef struct {
    u8 pad0[0x1827C];
    Room8b794 *f1827C;
    u8 pad18280[0x17DC];
    s32 f19A5C;
    u8 pad19A60[0x7A28];
    u8 f21488;
    u8 pad21489[0x173];
    union {
        u16 f215FC;
        struct {
            u8 f215FC_b;
            u8 f215FD;
        } b;
    } u215FC;
    u8 pad215FE[0x21A];
    Slot8b794 slots[10];
    u8 f21840;
} S_c76b0;
typedef struct {
    u8 pad0[0x215FD];
    u8 f215FD;
} S_c76b0_b;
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
    u8 fD;
    u8 padE[2];
    u8 f10;
    u8 pad11[5];
    u8 f16;
    u8 pad17[4];
    u8 f1B;
    u8 pad1C[0x24];
    u16 f40;
    u16 f42;
    u8 pad44[0x3547];
    u8 f358B;
    u8 f358C;
    u8 f358D;
} S_bf98;
typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[5];
} Flag8b794;
typedef struct {
    u8 f0;
} S_12f528;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S_slot4;
typedef struct {
    u8 pad0[2];
    u16 f2;
    u8 pad4[0x1C];
} S_cam;
typedef struct {
    u8 pad0[0x24];
    S_cam *f24;
    u8 pad28[4];
    s32 f2C;
} S_rdt;
typedef struct {
    u8 pad0[0x1827C];
    S_rdt *f1827C;
    u8 pad18280[0x17DC];
    u32 f19A5C;
    u8 pad19A60[0x1CA];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } f19C2A;
    u8 pad19C2C[0x44];
    u16 f19C70;
    u8 pad19C72[0x795A];
    s16 f215CC;
    u8 pad215CE[0x2E];
    s16 f215FC;
    u8 pad215FE[0x21A];
    S_slot4 f21818[16];
} S_800c76b0;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9;
    u8 fA;
    u8 fB;
    u8 padC[4];
    u8 f10;
    u8 pad11[0x357A];
    s8 f358B;
    u8 f358C;
    u8 f358D;
} S_8012bf98;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
    u8 pad;
} Slot4_u7;
typedef struct {
    u8 a;
    u8 b;
    u8 c;
} Slot3;
typedef struct {
    u8 pad0[0x1853A];
    u8 f1853A;
    u8 f1853B;
    Slot4_u7 f1853C[12];
    u8 pad1856C[0x21488 - 0x1856C];
    u8 f21488;
    u8 pad21489[0x21818 - 0x21489];
    Slot4_u7 f21818[12];
} GlobalC76B0_u7;
typedef struct {
    u8 pad0[8];
    u8 f08;
    u8 pad09;
    u8 f0A;
} S_12bf98_u7;
typedef struct {
    u8 pad0[0x21944];
    u8 f21944[24];
    u8 pad2195C[7];
    u8 f21963[8];
    u8 f2196B;
} S_800c76b0_u1;
typedef struct {
    u8 pad[0x215F8];
    s16 unk215F8;
    s16 unk215FA;
} S_800c76b0_u2;
typedef struct {
    u8 pad0[1];
    u8 f1;
    u8 pad1[6];
} S8c25cElem;
typedef struct {
    u8 pad[0x21818];
    struct {
        s8 a;
        s8 b;
        s8 c;
        s8 d;
    } arr[16];
} S_8008c314;
typedef struct {
    u8 f0;
    s8 f1;
    u8 f2;
    u8 f3;
} S8c33cItem;
typedef struct {
    u8 pad[0x21818];
    S8c33cItem arr[32];
} S8c33c;
typedef struct {
    u8 pad0[0x19C72];
    s16 f19C72;
    u8 pad1[0xA];
    s16 f19C7E;
    u8 pad2[0xB4];
    u16 f19D34;
} S_800c76b0_u6;
typedef struct {
    u8 f0;
    u8 pad[3];
} S8c414Slot;
typedef struct {
    u8 pad0[0x21818];
    S8c414Slot f21818[32];
} S8c414C76b0;
typedef struct {
    u8 pad0[0xC];
    u8 f0c;
    u8 f0d;
    u8 pad1[0x26 - 0xE];
    u8 f26;
    u8 f27;
} S8c414Menu;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} S8c414Pair;
typedef struct {
    u8 pad0[3];
    u8 cnt;
    S8c414Pair *pairs;
} S8c414Item;
typedef struct {
    u8 pad0[0x21818];
    struct {
        u8 f0;
        u8 pad[3];
    } arr[256];
} S8c4b8A;
typedef struct {
    u8 pad0[0x1488];
    u8 f1488;
} S8c4b8B;
typedef struct {
    u8 f0;
    u8 pad[3];
} Entry4;
typedef struct {
    u8 pad[0x21818];
    Entry4 arr[32];
} S_800c76b0_u10;
typedef struct {
    u8 pad[0x1488];
    u8 f1488;
} S_800e76b0;
typedef struct {
    u8 id;
    u8 qty;
    u8 f2;
    u8 pad;
} Item4;
typedef struct {
    u8 pad0[0x21488];
    u8 f21488;
    u8 pad21489[0x38F];
    Item4 f21818[12];
} S_800c76b0_u11;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9[0x3583];
    u8 f358C;
} S_8012bf98_u1;
typedef struct {
    u8 pad0[0x21488];
    u8 f21488;
    u8 pad21489[0x38F];
    S_slot4 f21818[16];
} S_800c76b0_u12;
typedef struct {
    u8 pad0[8];
    u8 f8;
    u8 pad9;
    s8 fA;
} S_8012bf98_u12;

extern s32 g_gfx_bg_color_buf_0;
extern s32 g_stat_ui_main_tex;
extern s32 k_stat_itembox_tex_pal_tag;
extern Struct28 g_itembox_icon_atlas_tex;
extern Struct28 g_itembox_slot_atlas_tex;
extern s32 g_stat_ui_cursor_tex;
extern s32 g_inf_ammo_weapon_flags;
extern s32 g_common_flags;
extern Slot4 g_item_box_slots[64];
extern Entry3 k_stat_init_inventory_table[];
extern u8 g_status_keep_files_flag;
extern s32 g_map_special_icon_flags;
extern EntCB4 g_mapui_floor_desc_tbl[];
extern u8 *g_mapui_scenario_room_ptr;
extern s32 g_scenario_flags;
extern s32 g_item_picked_flags_a;
extern u8 g_screen_overlay_mode;
extern u32 g_pad_menu_mode_stack;
extern Fn8b794 k_stat_screen_mode_handlers[][3];
extern s32 k_stat_dummy_room_header;
extern u8 g_stat_saved_cam_cut;
extern s32 k_mapui_floor_rooms_leon;
extern s32 k_mapui_floor_rooms_claire;
extern void *g_mapui_floor6_rooms_ptr;
extern s32 g_stat_saved_video_mode;
extern s32 g_player_actor;
extern s32 g_main_cached_bg0_id;
extern s32 g_main_cached_bg1_id;
extern u8 g_cam_cut_pending_flag;
extern s32 g_main_active_bg_id;
extern u8 g_stat_work_substate;
extern Slot3 k_stat_partner_inventory_table[];
extern s32 g_map_visited_area_flags;
extern s32 g_map_visited_room_flags;
extern s32 g_item_examined_flags;

extern s32 prim_load_rom_tex(s32, void *, s32, s32);
extern void statmenu_load_all_item_icons(void *);
extern void bitflag_clear(void *, s32);
extern s32 gfx_get_video_mode_idx(void);
extern void main_queue_video_mode(s32);
extern void fade_set_bg_clear_mode(s32, s32);
extern void gfx_cam_set_projection(s32);
extern void prim_reset_rdp_cache(void);
extern void task_sleep(s32);
extern void task_suspend(s32);
extern void pad_ctrl_set_repeat_config(u32, s32);
extern void statmenu_vram_clear_stub(s32);
extern void statdraw_init_qty_digit_sprites(void);
extern void statdraw_init_primary_cursor(void);
extern void statdraw_init_combine_cursor(void);
extern void statdraw_init_portrait_sprites(void);
extern void statdraw_init_msg_box_frame(void);
extern void statdraw_init_top_bar_sprites(void);
extern void statdraw_init_inv_grid_frame(void);
extern void statdraw_init_equip_box_sprites(void);
extern void statdraw_init_bg_tile_grid(void);
extern void statdraw_init_ecg_monitor(void);
extern void main_queue_bg_image(s32);
extern void main_request_bg_zbuf_clear(void);
extern void mirror_pre_pass_noop(void *);
extern void task_exit(void);
extern void task_resume(s32);
extern void wpn_load_model_and_anim(void *);
extern void wpn_unload_parts(void *);
extern void n64_sched_set_audio_pause(s32);
extern void bgm_ctrl_load_weapon_se_bank(u8);
extern s32 fade_start_channel();
extern s32 fade_set_channel_rect();
extern s32 fade_is_channel_done();
extern s32 mapui_room_to_area_index(s32, s32);
extern void font_draw_item_name(s32, s32, s32, u32);
extern void statmenu_copy_inv_icon_tile(s32, s32);
extern void statmenu_clear_inv_icon_tile(s32);
void statcore_item_use_exit_noop(void *arg0);
void statcore_compact_inventory(void);

void statcore_load_ui_textures(void) {
    extern void statmenu_upload_inv_icon(s32, void *);
    extern u8 *g_arena_asset_work_buf;
    extern GlobalC76B0 g_game_state;
    extern Slot4 g_player_inventory_slots[10];

    s32 tmp;
    s32 base;
    u32 i;
    Slot4 *p;

    base = g_gfx_bg_color_buf_0;
    if (g_game_state.f19A5C >= 0) {
        tmp = prim_load_rom_tex(base, &g_stat_ui_main_tex, 0x14D0, 1);
    } else {
        tmp = prim_load_rom_tex(base, &g_stat_ui_main_tex, 0x14D1, 1);
    }
    tmp = prim_load_rom_tex(tmp, &g_itembox_icon_atlas_tex, 0x14D5, 1);
    g_itembox_slot_atlas_tex = g_itembox_icon_atlas_tex;
    g_itembox_slot_atlas_tex.f18 = k_stat_itembox_tex_pal_tag;
    g_itembox_slot_atlas_tex.f14 += g_itembox_slot_atlas_tex.f04 * 60;
    prim_load_rom_tex(tmp, &g_stat_ui_cursor_tex, 0x14D2, 0);
    {
        u8 *buf = g_arena_asset_work_buf + 0x3B800;
        Slot4 *q = g_player_inventory_slots;
        p = q + 10;
        statmenu_load_all_item_icons(buf);
    }
    i = 10;
    do {
        p--;
        i--;
        if (p->f2 == 2) {
            statmenu_upload_inv_icon((i >> 1) + i, g_arena_asset_work_buf + ((p->f0 + 86) * 0x4B0 + 0x3B800));
        } else {
            statmenu_upload_inv_icon((i >> 1) + i, g_arena_asset_work_buf + (p->f0 * 0x4B0 + 0x3B800));
        }
    } while (i != 0);
}

void statcore_init_player_inventory(void) {
    extern void bitflag_set(void *, s32);
    extern GlobalC76B0_u1 g_game_state;
    extern Slot4 g_player_inventory_slots[11];
    extern Global12BF98 g_stat_work;

    Slot4 *slot;
    s32 i;
    s32 base;
    Global12BF98 *bf;

    slot = g_player_inventory_slots;
    i = 11;
    base = 0;
    bf = &g_stat_work;
    if (g_game_state.f19A5C < 0) {
        base = 11;
    }
    if (g_game_state.f19A88 == 12) {
        base = 22;
    }
    if (g_game_state.f19A88 == 13) {
        base = 33;
    }
    do {
        Entry3 *e;
        i--;
        e = &k_stat_init_inventory_table[i + base];
        slot[i].f0 = e->f0;
        slot[i].f1 = e->f1;
        slot[i].f2 = e->f2;
    } while (i != 0);
    i = 64;
    slot = g_item_box_slots;
    {
        u8 v = k_stat_init_inventory_table[base].f0;
        bf->f08 = 0;
        bf->f0A = v;
    }
    do {
        i--;
        slot[i].f0 = 0;
        slot[i].f1 = 0;
        slot[i].f2 = 0;
    } while (i != 0);
    g_game_state.f21488 = 8;
    g_game_state.f214A8 = 0;
    bitflag_set(&g_inf_ammo_weapon_flags, 18);
    bitflag_clear(&g_common_flags, 126);
    i = 24;
    do {
        i--;
        g_game_state.f21944[i] = 0xFF;
    } while (i != 0);
    if (g_status_keep_files_flag == 0) {
        i = 8;
        do {
            i--;
            g_game_state.f21963[i] = 0;
        } while (i != 0);
        g_game_state.f2196B = 0xFF;
    }
    if (g_game_state.f19A5C & 0x04000000) {
        if (!(g_game_state.f19A3C & 0x200000) && !(g_game_state.f19A5C & 0x40000000)) {
            if (g_game_state.f19A5C >= 0) {
                g_game_state.f21944[0] = 23;
            } else {
                g_game_state.f21944[0] = 24;
            }
        }
        g_game_state.f21824 = 20;
        g_game_state.f21825 = 120;
        g_game_state.f21826 = 0;
        slot[1].f0 = 35;
        slot[1].f1 = 1;
        slot[1].f2 = 0;
        slot[2].f0 = 35;
        slot[2].f1 = 1;
        slot[2].f2 = 0;
        slot[3].f0 = 35;
        slot[3].f1 = 1;
        slot[3].f2 = 0;
    }
}

void statcore_init_session_flags(void) {
    extern void bitflag_set(void *, s32);
    extern GlobalC76B0_u2 g_game_state;
    extern S_12bf98 g_stat_work;

    statcore_load_ui_textures();
    g_stat_work.f10 = 0;
    g_stat_work.f2C = 0;
    g_stat_work.f1B = 0;
    g_stat_work.f358A = 0;
    g_stat_work.f358B = 0;
    g_stat_work.f00[0] = 0;
    g_stat_work.f00[1] = 0;
    g_stat_work.f00[2] = 0;
    g_stat_work.f00[3] = 0;
    g_stat_work.f00[4] = 0;
    g_stat_work.f00[5] = 0;
    g_stat_work.f00[6] = 0;
    g_stat_work.f00[7] = 0;
    if (g_game_state.f21818[g_stat_work.f08].b != 0) {
        g_game_state.f19C70 |= 1;
    }
    if (g_game_state.f2148E & 1) {
        bitflag_clear(g_game_state.f214A8, 0x1F);
    } else {
        bitflag_set(g_game_state.f214A8, 0x1F);
    }
    if (g_game_state.f19A5C & 0x40000000) {
        g_mapui_scenario_room_ptr[0x42] = 0x2C;
    } else {
        g_mapui_scenario_room_ptr[0x42] = 0x5F;
    }
    if (g_game_state.f19A5C >= 0) {
        if (g_game_state.f19A5C & 0x02000000) {
            SubCB4 *p = g_mapui_floor_desc_tbl[6].arr[0];
            if ((g_game_state.f19A3C & 0x200000) == 0) {
                bitflag_set(&g_map_special_icon_flags, 4);
            }
            p->f0F = 0;
            p->f1F = 0;
            p->f2F = 0;
            p->f9F = 0;
            p = g_mapui_floor_desc_tbl[5].arr[0];
            p->f1F = 0;
            p->f9F = 0;
            p->fAF = 0;
        } else {
            SubCB4 *p = g_mapui_floor_desc_tbl[6].arr[0];
            p->f0F = 1;
            p->f1F = 1;
            p->f2F = 1;
            p->f9F = 1;
            p = g_mapui_floor_desc_tbl[5].arr[0];
            p->f1F = 1;
            p->f9F = 1;
            p->fAF = 1;
        }
    } else {
        if (g_game_state.f19A5C & 0x42000000) {
            SubCB4 *p = g_mapui_floor_desc_tbl[6].arr[0];
            p->f80 = 0x30;
            p->f81 = 0x48;
            p->f82 = 0x28;
            p->f83 = 0x21;
            p->f84 = 0x67;
            p->f86 = 0x67;
            if ((g_game_state.f19A3C & 0x200000) == 0) {
                bitflag_set(&g_map_special_icon_flags, 4);
            }
            p->f0F = 0;
            p->f1F = 0;
            p->f2F = 0;
            p->f9F = 0;
            p = g_mapui_floor_desc_tbl[5].arr[0];
            p->f1F = 0;
            p->f9F = 0;
            p->fAF = 0;
        } else {
            SubCB4 *p = g_mapui_floor_desc_tbl[6].arr[0];
            p->f80 = 0x28;
            p->f81 = 0x78;
            p->f82 = 0x14;
            p->f83 = 0x12;
            p->f84 = 0x7B;
            p->f86 = 0x66;
            p->f0F = 1;
            p->f1F = 1;
            p->f2F = 1;
            p->f9F = 1;
            p = g_mapui_floor_desc_tbl[5].arr[0];
            p->f1F = 1;
            p->f9F = 1;
            p->fAF = 1;
        }
    }
}

void statcore_main_entry(void) {
    extern Flag8b794 g_stat_item_attr_tbl[];

    extern s32 bitflag_test(void *, u32);
    extern void statmenu_upload_inv_icon(u32, void *);
    extern u32 g_arena_asset_work_buf;
    extern S_c76b0 g_game_state;
    extern S_bf98 g_stat_work;
    extern void *g_stat_saved_room_light_ptr;

    S_bf98 *bf = &g_stat_work;
    S_c76b0 *g = &g_game_state;
    u32 i;

    task_suspend(0);
    g_pad_menu_mode_stack = (g_pad_menu_mode_stack << 1) | 1;
    g_stat_saved_video_mode = gfx_get_video_mode_idx();
    main_queue_video_mode(0);
    fade_set_bg_clear_mode(4, 13);
    pad_ctrl_set_repeat_config(0xF01C, 2566);
    gfx_cam_set_projection(208);
    g_screen_overlay_mode = 0;
    statcore_load_ui_textures();
    if (g->f19A5C >= 0) {
        g_mapui_floor6_rooms_ptr = &k_mapui_floor_rooms_leon;
    } else {
        g_mapui_floor6_rooms_ptr = &k_mapui_floor_rooms_claire;
    }
    if (bf->f1B != 0) {
        statmenu_load_all_item_icons((void *)(g_arena_asset_work_buf + 0x3B800));
        i = 10;
        do {
            i--;
            if (g->slots[i].f2 == 2) {
                statmenu_upload_inv_icon((i >> 1) + i, (void *)(g_arena_asset_work_buf + 0x3B800 + (g->slots[i].f0 + 86) * 1200));
            } else {
                statmenu_upload_inv_icon((i >> 1) + i, (void *)(g_arena_asset_work_buf + 0x3B800 + g->slots[i].f0 * 1200));
            }
        } while (i != 0);
        bf->f1B = 0;
    }
    if (bitflag_test(&g_item_picked_flags_a, 63) != 0) {
        g_game_state.f21488 = 10;
    }
    if (g_game_state.f19A5C >= 0 && bitflag_test(&g_scenario_flags, 162) != 0) {
        g_game_state.f21840 = 47;
    }
    for (i = 1; i < 20U; i++) {
        if (bitflag_test(&g_inf_ammo_weapon_flags, i) != 0) {
            g_stat_item_attr_tbl[i].f2 |= 0x10;
        } else {
            g_stat_item_attr_tbl[i].f2 &= ~0x10;
        }
    }
    g_stat_saved_cam_cut = g_game_state.u215FC.b.f215FD;
    g_stat_saved_room_light_ptr = g_game_state.f1827C->f2C;
    g_game_state.u215FC.f215FC = 0;
    g_game_state.f1827C->f2C = &k_stat_dummy_room_header;
    statdraw_init_inv_grid_frame();
    statdraw_init_qty_digit_sprites();
    statdraw_init_equip_box_sprites();
    statdraw_init_ecg_monitor();
    statdraw_init_portrait_sprites();
    statdraw_init_primary_cursor();
    statdraw_init_combine_cursor();
    statdraw_init_top_bar_sprites();
    statdraw_init_bg_tile_grid();
    statdraw_init_msg_box_frame();
    bf->f0 = 0;
    bf->f1 = 0;
    bf->f2 = 0;
    bf->f3 = 0;
    bf->f4 = 0;
    bf->f5 = 0;
    bf->f6 = 0;
    bf->f7 = 0;
    bf->fC = 0;
    bf->fD = 0;
    if (bf->f358B != 0) {
        bf->f9 = 0x80;
        bf->fB = 0;
        bf->f358B = 0;
        bf->f8 = bf->f358C;
        bf->fA = bf->f358D;
    } else {
        bf->f9 = bf->f8;
        bf->fB = bf->fA;
    }
    bf->f16 = 1;
    bf->f40 = 0;
    bf->f42 = 0;
    statmenu_vram_clear_stub(0);
    statcore_compact_inventory();
    while (1) {
        prim_reset_rdp_cache();
        k_stat_screen_mode_handlers[bf->f10][bf->f0]();
        task_sleep(1);
    }
}

void statcore_exit_cleanup(void) {
    extern S_800c76b0 g_game_state;
    extern S_8012bf98 g_stat_work;
    extern s32 g_stat_saved_room_light_ptr;

    S_8012bf98 *m;

    n64_sched_set_audio_pause(0);
    m = &g_stat_work;
    statmenu_vram_clear_stub(1);
    if (g_game_state.f215CC == 0x32 || g_game_state.f215CC == 0x4B || g_game_state.f215CC == 0x43) {
        u8 t0 = m->f8;
        u8 t1 = m->fA;
        g_stat_work.f8 = 0x80;
        g_stat_work.fA = 0;
        m->f358B = 1;
        m->f358C = t0;
        m->f358D = t1;
    }
    if (m->f10 == 1) {
        statcore_item_use_exit_noop(&g_player_actor);
        wpn_unload_parts(&g_player_actor);
        wpn_load_model_and_anim(&g_player_actor);
    }
    if (m->fB != m->fA) {
        g_game_state.f19C2A.h &= 0xF000;
        if (m->fA != 0) {
            g_game_state.f19C2A.h |= g_game_state.f21818[m->f8].f0;
        } else {
            g_game_state.f19C2A.h &= 0xF000;
        }
        wpn_unload_parts(&g_player_actor);
        wpn_load_model_and_anim(&g_player_actor);
        if (g_game_state.f19A5C & 0x10000) {
            mirror_pre_pass_noop(&g_player_actor);
        }
        bgm_ctrl_load_weapon_se_bank(g_game_state.f19C2A.b.lo);
    }
    if (m->f10 == 2) {
        g_cam_cut_pending_flag = 1;
    } else {
        g_cam_cut_pending_flag = 2;
    }
    m->f10 = 0;
    if (g_game_state.f21818[m->f8].f1 != 0) {
        g_game_state.f19C70 |= 1;
    }
    g_screen_overlay_mode = 2;
    main_queue_video_mode(g_stat_saved_video_mode);
    fade_set_bg_clear_mode(0, 0);
    {
        s32 cam = g_stat_saved_cam_cut;
        g_game_state.f215FC = cam;
        gfx_cam_set_projection(g_game_state.f1827C->f24[cam].f2 >> 7);
    }
    g_game_state.f1827C->f2C = g_stat_saved_room_light_ptr;
    task_resume(0);
    g_main_cached_bg1_id = -1;
    g_main_cached_bg0_id = -1;
    g_pad_menu_mode_stack >>= 1;
    main_queue_bg_image(g_main_active_bg_id);
    main_request_bg_zbuf_clear();
    task_exit();
}

void statcore_begin_fade_out(void) {
    fade_start_channel(0x200, 0x1800, 7, 1);
    g_stat_work_substate = 1;
}

void statcore_wait_fade_out(void) {
    extern u8 g_stat_work;

    if (fade_is_channel_done(0) != 0) {
        fade_start_channel(0x200, 0, 7, 1);
        fade_set_channel_rect(0, 0x7FFF, 0xFFFF, 0);
        g_stat_work = 2;
    }
}

void statcore_swap_partner_inventory(s32 arg0) {
    extern void bitflag_set(void *, s32, u32);
    extern s32 bitflag_test(void *, s32);
    extern GlobalC76B0_u7 g_game_state;
    extern S_12bf98_u7 g_stat_work;

    GlobalC76B0_u7 *g = &g_game_state;
    S_12bf98_u7 *m = &g_stat_work;
    u32 i = 0;

    if ((u32)(arg0 - 14) < 2U) {
        u32 base;
        u32 cur;
        cur = m->f08;
        g->f1853A = cur;
        g->f1853B = g->f21488;
        bitflag_set(&g_common_flags, 0x7F, cur);
        if (arg0 == 14) {
            base = 0;
            m->f0A = 3;
            m->f08 = 0;
        } else {
            base = 11;
            m->f0A = 0;
            m->f08 = 0x80;
        }
        g->f21488 = 8;
        while (i < 11) {
            g->f1853C[i].a = g->f21818[i].a;
            g->f1853C[i].b = g->f21818[i].b;
            g->f1853C[i].c = g->f21818[i].c;
            g->f21818[i].a = k_stat_partner_inventory_table[base + i].a;
            g->f21818[i].b = k_stat_partner_inventory_table[base + i].b;
            g->f21818[i].c = k_stat_partner_inventory_table[base + i].c;
            i++;
        }
    } else {
        if (bitflag_test(&g_common_flags, 0x7F) != 0) {
            for (i = 0; i < 10; i++) {
                g->f21818[i].a = g->f1853C[i].a;
                g->f21818[i].b = g->f1853C[i].b;
                g->f21818[i].c = g->f1853C[i].c;
            }
            g->f21488 = g->f1853B;
            if ((m->f08 = g->f1853A) != 0x80) {
                m->f0A = g->f21818[g->f1853A].a;
            } else {
                m->f0A = 0;
            }
            if (arg0 & 1) {
                g->f21818[10].a = 0x30;
                g->f21818[10].b = 1;
                g->f21818[10].c = 0;
            } else {
                g->f21818[10].a = 0x2F;
                g->f21818[10].b = 1;
                g->f21818[10].c = 0;
            }
        }
        bitflag_clear(&g_common_flags, 0x7F);
    }
}

void statcore_item_use_exit_noop(void *arg0) {

}

s32 statcore_add_collected_file(s32 arg0) {
    extern S_800c76b0_u1 g_game_state;

    u32 i = 0;

    if ((u32)(arg0 - 25) < 16U) {
        u8 idx;
        u8 mod;
        if (g_game_state.f2196B == 0xFF) {
            g_game_state.f2196B = 1;
        } else {
            g_game_state.f2196B++;
            if (g_game_state.f2196B >= 17) {
                task_exit();
                return 0;
            }
        }
        idx = (g_game_state.f2196B - 1) / 2;
        mod = (g_game_state.f2196B - 1) % 2;
        if (mod == 0) {
            g_game_state.f21963[idx] = (g_game_state.f21963[idx] & 0x0F) | ((arg0 - 25) << 4);
            return g_game_state.f2196B - 1;
        } else {
            g_game_state.f21963[idx] = (g_game_state.f21963[idx] & 0xF0) | (arg0 - 25);
            return g_game_state.f2196B - 1;
        }
    }

    for (; i < 24U; i++) {
        if (g_game_state.f21944[i] == 0xFF) {
            g_game_state.f21944[i] = arg0;
            return i;
        }
    }
}

void statcore_mark_room_visited(void) {
    extern void bitflag_set(void *, s32);

    extern S_800c76b0_u2 g_game_state;

    s32 var_a2;

    var_a2 = 0;
    switch (g_game_state.unk215F8) {
    case 0:
        break;
    case 1:
        var_a2 = 0x1E;
        break;
    case 2:
        var_a2 = 0x3A;
        break;
    case 3:
        var_a2 = 0x48;
        break;
    case 4:
        var_a2 = 0x59;
        break;
    case 5:
        var_a2 = 0x63;
        break;
    case 6:
        var_a2 = 0x7B;
        break;
    }
    var_a2 += g_game_state.unk215FA;
    bitflag_set(&g_map_visited_room_flags, var_a2);
    bitflag_set(&g_map_visited_area_flags, mapui_room_to_area_index(g_game_state.unk215F8, g_game_state.unk215FA));
}

void statcore_draw_item_name(s32 arg0, s32 arg1, s32 arg2, u32 arg3) {
    extern s32 bitflag_test(void *, s32);

    extern S8c25cElem g_stat_item_attr_tbl[];

    s32 v = 0;

    if (arg3 < 100U) {
        v = g_stat_item_attr_tbl[arg3].f1 & 0xF;
    }
    arg2 |= 0x4000;
    if (v != 0 && bitflag_test(&g_item_examined_flags, v) != 0) {
        font_draw_item_name(arg0, arg1, arg2, v + 0x91);
    } else {
        font_draw_item_name(arg0, arg1, arg2, arg3);
    }
}

void statcore_set_inv_slot(s32 arg0, s8 arg1, s8 arg2, s8 arg3) {
    extern S_8008c314 g_game_state;

    g_game_state.arr[arg0].a = arg1;
    g_game_state.arr[arg0].b = arg2;
    g_game_state.arr[arg0].c = arg3;
}

void statcore_set_inv_slot_qty(s32 arg0, s8 arg1) {
    extern S8c33c g_game_state;

    if (g_game_state.arr[arg0].f2 == 1) {
        g_game_state.arr[arg0 + 1].f1 = arg1;
    }
    if (g_game_state.arr[arg0].f2 == 2) {
        g_game_state.arr[arg0 - 1].f1 = arg1;
    }
    g_game_state.arr[arg0].f1 = arg1;
}

s32 statcore_get_health_grade(void) {
    extern S_800c76b0_u6 g_game_state;

    u32 hp = g_game_state.f19C72;
    u32 max_hp = g_game_state.f19C7E;
    if (g_game_state.f19D34 != 0) {
        return 4;
    }
    if ((max_hp >> 1) < hp) {
        return 0;
    }
    if (hp >= 41U) {
        return 1;
    }
    if (hp >= 21U) {
        return 2;
    }
    return 3;
}

s32 statcore_is_two_slot_item(s32 arg0) {
    return (u32) (arg0 - 0xE) < 6U;
}

u8 statcore_find_combine_recipe(void) {
    extern S8c414C76b0 g_game_state;
    extern S8c414Menu g_stat_work;
    extern S8c414Item g_stat_item_attr_tbl[];

    S8c414Menu *m = &g_stat_work;
    u32 c = m->f0c;
    u32 d = m->f0d;
    u32 vc = g_game_state.f21818[c].f0;
    u32 vd = g_game_state.f21818[d].f0;
    u32 i = 0;
    S8c414Pair *p;

    if (d != c && vd != 0) {
        u32 cnt = g_stat_item_attr_tbl[vc].cnt;
        if (cnt != 0) {
            p = g_stat_item_attr_tbl[vc].pairs;
            do {
                i++;
                if (p->f0 == vd) {
                    goto found;
                }
                p++;
            } while (i < cnt);
        }
    }
    return 0;
found:
    m->f26 = p->f2;
    m->f27 = p->f3;
    return p->f1;
}

s32 statcore_find_or_count_empty(s32 arg0) {
    extern S8c4b8A g_game_state;
    extern S8c4b8B g_game_state_save_hi;

    u32 i = 0;
    u32 cnt = 0;

    do {
        if (g_game_state.arr[i].f0 == 0) {
            cnt++;
            if (arg0 == 0) {
                return i;
            }
        }
        i++;
    } while (i < g_game_state_save_hi.f1488);
    return arg0 ? (s32)cnt : -1;
}

u32 statcore_find_item_slot(s32 arg0) {
    extern S_800c76b0_u10 g_game_state;
    extern S_800e76b0 g_game_state_save_hi;

    u32 i = 0;

    do {
        if (g_game_state.arr[i].f0 == arg0) {
            return i;
        }
        i++;
    } while (i < g_game_state_save_hi.f1488);
    return -1U;
}

void statcore_compact_inventory(void) {
    extern S_800c76b0_u11 g_game_state;
    extern S_8012bf98_u1 g_stat_work;

    S_800c76b0_u11 *g = &g_game_state;
    S_8012bf98_u1 *m = &g_stat_work;
    s32 slot = statcore_find_or_count_empty(0);
    u32 i = slot + 1;

    if (slot == 9) {
        statmenu_clear_inv_icon_tile(13);
        g->f21818[slot].id = 0;
        g->f21818[slot].qty = 0;
        g->f21818[slot].f2 = 0;
        return;
    }
    if (slot >= 0 && i < 10) {
        do {
            statmenu_copy_inv_icon_tile((i >> 1) + i, ((i - 1) >> 1) + (i - 1));
            g->f21818[i - 1].id = g->f21818[i].id;
            g->f21818[i - 1].qty = g->f21818[i].qty;
            g->f21818[i - 1].f2 = g->f21818[i].f2;
            if (m->f8 == i) {
                m->f8 = i - 1;
            }
            if (m->f358C == i) {
                m->f358C = i - 1;
            }
            i++;
        } while (i < g->f21488);
        statmenu_clear_inv_icon_tile(((i - 1) >> 1) + (i - 1));
        g->f21818[i - 1].id = 0;
        g->f21818[i - 1].qty = 0;
        g->f21818[i - 1].f2 = 0;
    }
}

void statcore_shift_inv_two_slots(s32 arg0) {
    extern S_800c76b0_u12 g_game_state;
    extern S_8012bf98_u12 g_stat_work;

    S_800c76b0_u12 *g = &g_game_state;
    S_8012bf98_u12 *m = &g_stat_work;
    u32 i;

    if (arg0 == 1) {
        i = g->f21488 - 2;
        do {
            i--;
            g->f21818[i + 2].f0 = g->f21818[i].f0;
            g->f21818[i + 2].f1 = g->f21818[i].f1;
            g->f21818[i + 2].f2 = g->f21818[i].f2;
            statmenu_copy_inv_icon_tile((i >> 1) + i, (i >> 1) + i + 3);
        } while (i != 0);
        if (m->f8 < g->f21488 - 2 && m->f8 != 0x80) {
            m->f8 += 2;
            return;
        }
        m->f8 = 0x80;
        m->fA = 0;
        return;
    }
    i = 0;
    do {
        g->f21818[i].f0 = g->f21818[i + 2].f0;
        g->f21818[i].f1 = g->f21818[i + 2].f1;
        g->f21818[i].f2 = g->f21818[i + 2].f2;
        statmenu_copy_inv_icon_tile((i >> 1) + i + 3, (i >> 1) + i);
        i++;
    } while (i < (u32)(g->f21488 - 2));
    statcore_set_inv_slot(g->f21488 - 1, 0, 0, 0);
    statmenu_clear_inv_icon_tile(0xB);
    statcore_set_inv_slot(g->f21488 - 2, 0, 0, 0);
    statmenu_clear_inv_icon_tile(0xC);
    if (m->f8 < 2 || m->f8 == 0x80) {
        m->f8 = 0x80;
        m->fA = 0;
    } else {
        m->f8 -= 2;
    }
}
