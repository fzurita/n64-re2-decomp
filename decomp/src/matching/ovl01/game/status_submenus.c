/* Merged Pure-C TU: ovl01/game/ovl01_mod_106 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u8 id;
    u8 num;
    u8 size;
    u8 pad;
} ItemSlot;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    s32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
    u8 pad19A40[0x7A48];
    u8 f21488;
    u8 pad21489[0x38F];
    ItemSlot items[12];
} Sys8E278;
typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
} Fe8E278;
typedef struct {
    u8 pad0[2];
    s8 f02;
    s8 f03;
    u8 f04;
    u8 f05;
    u8 f06;
    u8 f07;
    u8 f08;
    u8 f09;
    u8 f0A;
    u8 f0B;
    u8 f0C;
    u8 f0D;
    u8 pad0E[8];
    s8 f16;
    u8 pad17[5];
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 f1F;
    u8 f20;
    u8 f21;
    u8 f22;
    u8 f23;
    u8 pad24[2];
    u8 f26;
    u8 f27;
} Menu8E278;
typedef struct {
    u8 max;
    u8 pad[7];
} ItemInfo8E278;
typedef struct {
    u8 f0;
    u8 pad[3];
} Slot8F0A8;
typedef struct {
    u8 pad0[0x21818];
    Slot8F0A8 f21818[32];
} Sys8F0A8;
typedef struct {
    u8 pad0[0xD00C];
    u8 fD00C;
} Fe8F0A8;
typedef struct {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 f04;
    u8 f05;
    u8 pad06[0x6];
    u8 f0C;
    u8 pad0D[0x9];
    s8 f16;
    u8 pad17[0x21];
    u16 f38;
    u16 f3A;
    u8 pad3C[0x4];
    u16 f40;
    u8 pad42[0x6];
    u16 f48;
    u8 pad4A[0x4];
    u16 f4E;
} Menu8F0A8;
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad[6];
} Entry8F0A8;
typedef struct {
    s32 m[8];
} Matrix32;
typedef struct {
    u8 pad00[4];
    Matrix32 mat;
    s16 f24;
    s16 f26;
    s16 f28;
    u8 pad2A[0x2A];
    s16 f54;
    s16 f56;
    s16 f58;
    u8 pad5A[2];
    s32 f5C;
    Matrix32 *f60;
    u8 pad64[4];
    u8 f68[0x40];
    u32 fA8;
    u32 fAC;
    u8 padB0[4];
    u8 *fB4;
    u8 padB8[0x14];
    s32 fCC;
    u8 padD0[0x40];
} ModelSlot;
typedef struct {
    ModelSlot header;
    ModelSlot ps[9];
} FileModelGroup;
typedef struct {
    u8 pad00[8];
    struct {
        u8 pad00[4];
        struct {
            u8 pad00[8];
            u8 *rgba;
        } *f04;
    } *f08;
} TagObj;
typedef struct {
    u8 pad00[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
    u8 pad19A40[0x7F04];
    u8 f21944[0x1F];
    u8 f21963[8];
    u8 f2196B;
} GlobalC76B0;
typedef struct {
    u8 f00;
    s8 f01;
    u8 f02;
    u8 f03;
    s8 f04;
    u8 pad05[0xC];
    s8 f11;
    s8 f12;
    u8 f13;
    u8 pad14[2];
    s8 f16;
    u8 pad17[0x11];
    u8 f28;
    u8 f29;
    u8 pad2A[4];
    u16 f2E;
    u16 f30;
    s16 f32;
    u16 f34;
    u8 pad36[4];
    u16 f3A;
    u16 f3C;
    u8 pad3E[2];
    u16 f40;
    u8 pad42[4];
    u16 f46;
    u8 pad48[6];
    u16 f4E;
    u8 pad50[0xC];
    s16 f5C;
} FileMenuWork;
typedef struct {
    u16 f00;
    u16 f02;
} PageEntry;
typedef struct {
    u8 pad0[0x11];
    s8 f11;
    u8 f12;
} S_8012bf98;
typedef struct {
    u8 pad0[0x11];
    s8 f11;
    s8 f12;
} S_bf98;
typedef struct {
    u8 pad0[0x21944];
    u8 f21944[32];
    u8 pad21964[7];
    u8 f2196b;
} S_c76b0;
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect90704;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    s32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
    u8 pad19A40[0x7BB8];
    s16 f215F8;
    s16 f215FA;
} Sys90704;
typedef struct {
    u8 f00;
    s8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[0x12];
    s8 f16;
    u8 pad17[0x3];
    u8 f1A;
    u8 pad1B[0xD];
    u8 f28;
    u8 f29;
    u8 pad2A[0xA];
    u16 f34;
    u8 pad36[0x4];
    u16 f3A;
    u16 f3C;
    u8 pad3E[0x8];
    u16 f46;
    u8 pad48[0x10];
    s16 f58;
    s16 f5A;
} Menu90704;
typedef struct {
    u8 pad[6];
    u16 f6;
} Map90704;
typedef struct {
    u8 f0, f1, f2, f3;
    u16 f4, f6;
} Entry8;
typedef struct {
    u8 pad0[3];
    u8 f3;
    u8 pad4[6];
    s16 fA;
    void *fC;
    s32 f10;
} Sprt20;
typedef struct {
    u8 pad[0x28];
} Sprt40;
typedef struct {
    u8 pad0[0x1A];
    u8 f1A;
    u8 pad1B[0xE];
    u8 f29;
} S_8012bf98_u7;
typedef struct {
    u8 pad0[0x110];
    u8 f110[4];
} S_800e8db0;
typedef struct {
    u8 pad0[0x208];
    s32 f208;
    u8 pad20C[0x1850];
    s32 f1A5C;
} S_800df6b0;
typedef struct {
    u8 pad00[0xA];
    s16 f0A;
    void *f0C;
    u8 pad10[4];
} Spr;
typedef struct {
    u8 u, v, w, h;
} UVWH;
typedef struct {
    u8 u, v, w, h;
    u8 pad[0xC];
} Entry16;
typedef struct {
    Entry16 *ptr;
    u8 cnt;
    u8 pad[3];
} Table8;
typedef struct {
    u8 pad_0[0x18208];
    s32 f_18208;      /* 0x18208 */
    u8 pad_1820C[0x19A5C - 0x1820C];
    s32 f_19A5C;      /* 0x19A5C */
    u8 pad_19A60[0x19AA8 - 0x19A60];
    s32 f_19AA8;      /* 0x19AA8 */
    u8 pad_19AAC[4];
    s32 f_19AB0;      /* 0x19AB0 */
    u8 pad_19AB4[0x19AE6 - 0x19AB4];
    s16 f_19AE6;      /* 0x19AE6 */
    u8 pad_19AE8[0x215F8 - 0x19AE8];
    s16 f_215F8;      /* 0x215F8 */
    s16 f_215FA;      /* 0x215FA */
} S_800c76b0;
typedef struct {
    u8 pad_0[0x208];
    s32 f_208;        /* 0x208 */
    u8 pad_20C[0x1A5C - 0x20C];
    s32 f_1A5C;       /* 0x1A5C */
    u8 pad_1A60[0x1A88 - 0x1A60];
    u8 f_1A88;        /* 0x1A88 */
} S_800df6b0_u9;
typedef struct {
    u8 pad_0[0x1A];
    u8 f_1A;
    u8 pad_1B[0xD];
    u8 f_28;
    u8 f_29;
    u8 pad_2A[0x2A];
    u16 f_54;
    u16 f_56;
    u16 f_58;
    u16 f_5A;
} S_8012bf98_u9;
typedef struct {
    u8 f_0;
    u8 pad_1[3];
    u16 f_4;
    u16 f_6;
    u16 f_8;
    u16 f_A;
    u8 f_C;
    u8 f_D;
    u8 f_E;
    u8 f_F;
} RoomEnt;
typedef struct {
    RoomEnt *ptr;
    u8 count;
    u8 f_5;
    u8 pad[2];
} MapDesc;
typedef struct {
    u8 pad_0[0xA];
    u16 f_A;
    u8 pad_C[0x28 - 0xC];
} Spr91;
typedef struct {
    u8 pad_0[0x19A5C];
    s32 f_0x19A5C;
    u8 pad_19A60[0x1C2];
    u8 f_0x19C22;
    u8 pad_19C23[0x79DB];
    s16 f_0x215FE;
} SysC76B0;
typedef struct {
    s16 x, y, w, h;
} RECT;
typedef struct {
    u8 pad0[6];
    u16 f6;
} Entry91c34;
typedef struct {
    u8 pad0;
    u8 f1;
    u8 f2;
    u8 pad3[0x17];
    u8 f1A;
    u8 pad1B[0xD];
    u8 f28;
    u8 f29;
} S_bf98_u12;
typedef struct {
    u8 pad0[0x1825C];
    u16 f1825C;
    u8 pad1825E[0xA];
    u32 f18268;
    u8 pad1826C[0x17D0];
    s32 f19A3C;
} S_c76b0_u12;
typedef struct {
    u8 pad0[0x215F8];
    s16 f215F8;
    s16 f215FA;
} S_800c76b0_u13;
typedef struct {
    u8 f0;
    s8 f1;
    u8 pad2[0x18];
    u8 f1A;
    u8 pad1B[0x3D];
    s16 f58;
    s16 f5A;
} S_8012bf98_u13;
typedef struct {
    u8 pad0[6];
    u16 f6;
} S_80130cb4;
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
} S_8012bf98_u1_2;
typedef struct {
    u8 f_0x0;
    u8 pad_1[3];
    u16 f_0x4;
    u16 f_0x6;
    u8 pad_8[4];
    u8 f_0xC;
    u8 f_0xD;
    u8 f_0xE;
    u8 f_0xF;
} MapEnt;
typedef struct {
    MapEnt *entries;
    u8 count;
    u8 flag;
    u8 pad[2];
} MapTab;
typedef struct {
    u8 pad_0[0xA];
    s16 f_0xA;
    u8 pad_C[0x1C];
} Spr92;
typedef struct {
    u8 pad_0[0x1A];
    u8 f_0x1A;
    u8 pad_1B[0xD];
    u8 f_0x28;
    u8 f_0x29;
    u8 pad_2A[0x2E];
    u16 f_0x58;
    u16 f_0x5A;
    u8 pad_5C[0x358A - 0x5C];
    u8 f_0x358A;
} S_8012bf98_u1;
typedef struct {
    u8 pad_0[0x204];
    s32 f_0x204;
    u8 pad_208[0x1A5C - 0x208];
    s32 f_0x1A5C;
    u8 pad_1A60[0x1A88 - 0x1A60];
    u8 f_0x1A88;
} S_800df6b0_u1;
typedef struct {
    u8 pad_0[0x19A5C];
    s32 f_0x19A5C;
    u8 pad_19A60[0x215FA - 0x19A60];
    s16 f_0x215FA;
} S_800c76b0_u1;
typedef struct {
    s16 x, y, w, h;
} S924bcRect;
typedef struct {
    u8 f00;
    s8 f01;
    u8 pad0[0x1A - 2];
    u8 f1a;
    u8 pad1[0x28 - 0x1B];
    s8 f28;
    s8 f29;
    u8 pad2[0x58 - 0x2A];
    s16 f58;
    s16 f5a;
    u8 pad3[0x358A - 0x5C];
    u8 f358a;
} S924bcBf98;
typedef struct {
    u8 pad[6];
    u16 f06;
} S924bcEntry;
typedef struct {
    u8 pad[0x18268];
    s32 unk18268;
} S_800c76b0_u3;

extern s32 k_tag_mix_itp;
extern u16 g_vram_tex_page_id;
extern s32 g_item_examined_flags;
extern u16 k_stat_item_examine_tex_ids[];
extern s32 g_stat_examine_photo_tex;
extern Matrix32 k_gte_identity_mtx;
extern ModelSlot g_stat_file_binder_slots[];
extern ModelSlot g_stat_file_item_slots[];
extern TagObj *g_stat_file_tag_selected_mdl;
extern TagObj *g_stat_file_tag_unselected_mdl;
extern u32 k_stat_file_binder_tex_ids[4];
extern u8 k_stat_file_page_slide_steps[];
extern s32 g_stat_file_saved_cam_eye;
extern s32 g_stat_file_saved_cam_target;
extern u8 g_stat_file_is_ex_mode;
extern PageEntry g_stat_file_meta_tbl[];
extern PageEntry k_stat_ex_file_meta_tbl[];
extern u8 *g_stat_file_heap_cursor;
extern s32 g_n64_sched_audio_paused;
extern s32 g_mapui_floor_bg_tex;
extern u16 k_mapui_floor_bg_tex_ids[];
extern u8 k_mapui_floor_up_lut[];
extern u8 k_mapui_floor_down_lut[];
extern s32 g_mapui_saved_audio_pause;
extern Entry8 k_mapui_item_marker_defs[14];
extern s32 g_mapui_marker_icons_tex;
extern u8 g_stat_work_map_floor_idx;
extern s32 g_stat_ui_cursor_tex;
extern UVWH k_mapui_floor_sprite_uvs[2];
extern s32 g_common_flags;
extern u8 g_stat_saved_cam_cut;
extern void (*k_mapui_quick_map_handlers[])(void);
extern u8 k_mapui_highlight_room_lut[];
extern u8 g_stat_work_substate;
extern void (*k_mapui_objective_map_handlers[])(void);

extern void msg_open_dialogue(s32, s32, s32, s32);
extern void statcore_draw_item_name(s32, s32, s32, s32);
extern void statcore_set_inv_slot(s32, s32, s32, s32);
extern void statcore_set_inv_slot_qty(s32, s32);
extern u8 statcore_find_combine_recipe(void);
extern s32 statcore_find_or_count_empty(s32);
extern void statmenu_upload_inv_icon(s32, s32);
extern void statmenu_copy_inv_icon_tile(s32, s32);
extern void statmenu_clear_inv_icon_tile(s32);
extern void statmenu_calc_combine_cursor_step(s32);
extern void statdraw_render_combine_cursor(s32);
extern void bitflag_set(void *, u32);
extern void statdraw_init_preview_frame(s32);
extern void statdraw_render_preview_frame(s32);
extern void statdraw_init_examine_photo(s32);
extern void statdraw_render_examine_photo(s32);
void fade_set_bg_clear_mode(s32, s32);
void n64_sched_set_audio_pause(s32);
void mdlutil_fixup_model_ptrs(void *);
void camutil_set_lookat_matrix(s32 *, s32 *);
void camutil_get_eye_and_target(s32 *, s32 *);
void t64rq_unregister_tex_range(u8 *, u8 *, s32);
u8 *t64rq_load_texture_set(u8 *, u32 *, u32 *, u32, u8 *);
void statdraw_load_file_page_text(void);
void statdraw_render_file_page(void);
void statdraw_init_file_arrows(u8 *);
void statdraw_render_file_arrows(void);
void statdraw_init_file_page_bg(u8 *);
void statdraw_render_file_carousel_3d(void);
extern void task_exit(void *);
extern void prim_reset_rdp_cache(void);
extern void fade_start_channel(s32, s32, s32, s32);
extern s32 fade_is_channel_done(s32);
extern void task_sleep(s32);
void statsub_step_file_cursor(s32 arg0);
void mapui_init_floor_sprites(void);
void mapui_draw_current_floor(void);
s32 mapui_room_to_area_index(u32 arg0, u32 arg1);
s32 mapui_room_to_floor_slot(u32 arg0, u32 arg1);

void statsub_handle_combine_item(void) {
    extern void rom_archive_load_entry(s32, s32, s32, void *);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern s32 g_arena_asset_work_buf;
    extern Sys8E278 g_game_state;
    extern Fe8E278 g_msg_work;
    extern Menu8E278 g_stat_work;
    extern ItemInfo8E278 g_stat_item_attr_tbl[];

    Menu8E278 *m = &g_stat_work;
    Sys8E278 *sys = &g_game_state;
    u32 id_c = sys->items[m->f0C].id;
    u32 id_d = sys->items[m->f0D].id;
    u32 sum = sys->items[m->f0C].num + sys->items[m->f0D].num;
    s32 prev;
    u8 tmp;

    m->f16 = 0;
    switch (m->f04) {
    case 0:
        prev = m->f0D;
        if (g_game_state.f19A3C < 0) {
            if ((sys->f1825C & 0x2000) && (m->f0D < sys->f21488 - 1)) {
                if (sys->items[m->f0D].size == 1) {
                    m->f0D++;
                }
                m->f0D++;
            }
            if (sys->f1825C & 0x8000) {
                if ((m->f0D != 0) && (m->f0D != 10)) {
                    if (sys->items[m->f0D].size == 2) {
                        if (m->f0D == 1) {
                            m->f0D++;
                        } else {
                            m->f0D--;
                        }
                    }
                    m->f0D--;
                }
            }
            if (sys->f1825C & 0x4000) {
                if (m->f0D < sys->f21488 - 2) {
                    m->f0D += 2;
                } else if (m->f0D == 10) {
                    m->f0D = 1;
                }
            }
            if (sys->f1825C & 0x1000) {
                if (m->f0D != 10) {
                    if (m->f0D >= 2) {
                        m->f0D -= 2;
                    } else {
                        m->f0D = 10;
                    }
                }
            }
            if (prev != m->f0D) {
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (sys->f18268 & 0x1000) {
            m->f04 = statcore_find_combine_recipe();
            if (m->f04 != 0) {
                sndmgr_queue_sfx_3d(0x04060000, 0);
            } else {
                sndmgr_queue_sfx_3d(0x04070000, 0);
            }
        } else if (sys->f18268 & 0x2000) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            m->f02 = 1;
            m->f03 = 0;
            m->f04 = 0;
        }
        statdraw_render_combine_cursor(sys->items[m->f0D].size);
        statcore_draw_item_name(0x10, 0xAF, 2, sys->items[m->f0D].id);
        break;
    case 1:
        if (m->f05++ < 10) {
            m->f1E += m->f1C;
            m->f1F += m->f1D;
            m->f22 += m->f20;
            m->f23 += m->f21;
            statdraw_render_combine_cursor(sys->items[m->f0D].size);
            break;
        }
        if (m->f06 != 0) {
            m->f0C = m->f0D;
        }
        m->f23 = 0;
        m->f22 = 0;
        m->f1F = 0;
        m->f1E = 0;
        m->f21 = 0;
        m->f20 = 0;
        m->f1D = 0;
        m->f1C = 0;
        m->f05 = 0;
        m->f06 = 0;
        m->f04++;
        break;
    case 2:
        m->f05++;
        if (m->f05 >= 4) {
            s32 idx = statcore_find_or_count_empty(0);
            if ((u32)idx < 9) {
                if (idx < sys->f21488 - statcore_find_or_count_empty(1)) {
                    s32 next = idx + 1;
                    s32 t = (next / 2) + 1;
                    s32 slot = t + idx;
                    statmenu_copy_inv_icon_tile(slot, (idx / 2) + idx);
                    sys->items[idx].id = sys->items[next].id;
                    sys->items[idx].num = sys->items[next].num;
                    sys->items[idx].size = sys->items[next].size;
                    m->f05 = 0;
                    if (m->f08 == next) {
                        m->f08 = idx;
                    }
                    statmenu_clear_inv_icon_tile(slot);
                    statcore_set_inv_slot(next, 0, 0, 0);
                    goto check_f06;
                }
            }
            goto done_case2;
        }
    check_f06:
        if (m->f06 != 0) {
        done_case2:
            m->f02 = 4;
            m->f06 = 0;
            m->f05 = 0;
            m->f04 = 0;
            m->f03 = 0;
        }
        break;
    case 3:
        m->f05++;
        if (m->f05 == 1) {
            msg_open_dialogue(0xAF0010, 0xE400, 2, 0);
            break;
        }
        if (!(g_msg_work.fD00C & 0x80)) {
            m->f05 = 0;
            m->f04 = 0;
            m->f03 = 0;
            m->f02 = 0;
        }
        break;
    case 4:
        rom_archive_load_entry(0x14D6, g_arena_asset_work_buf + 0x44800, 0, &k_tag_mix_itp);
        statmenu_upload_inv_icon((m->f0C / 2) + m->f0C, g_arena_asset_work_buf + 0x44800 + (m->f27 * 0x4B0));
        sys->items[m->f0C].id = m->f26;
        sys->items[m->f0C].num = g_stat_item_attr_tbl[m->f26].max;
        if (m->f0C == m->f08) {
            m->f0A = m->f26;
        }
        if (m->f0D == m->f08) {
            m->f08 = m->f0C;
            m->f0A = m->f26;
        }
        statcore_set_inv_slot(m->f0D, 0, 0, 0);
        statmenu_clear_inv_icon_tile((m->f0D / 2) + m->f0D);
        m->f04 = 1;
        m->f06 = 0;
        m->f05 = 0;
        statmenu_calc_combine_cursor_step(0);
        break;
    case 5:
        if (sys->items[m->f0C].num == g_stat_item_attr_tbl[id_c].max && sys->items[m->f0C].id < 0x14) {
            m->f04 = 3;
            m->f05 = 0;
            break;
        }
        if (sys->items[m->f0C].id == 0xF && sys->items[m->f0C].num == 0xFF) {
            m->f04 = 3;
            m->f05 = 0;
            break;
        }
        if (g_stat_item_attr_tbl[id_c].max >= sum) {
            statcore_set_inv_slot_qty(m->f0C, sum);
            statcore_set_inv_slot(m->f0D, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->f0D / 2) + m->f0D);
        } else {
            statcore_set_inv_slot_qty(m->f0C, g_stat_item_attr_tbl[id_c].max);
            sys->items[m->f0D].num = sum - g_stat_item_attr_tbl[id_c].max;
        }
        m->f04 = 1;
        m->f06 = 0;
        m->f05 = 0;
        statmenu_calc_combine_cursor_step(0);
        break;
    case 6:
        if (sys->items[m->f0D].num == g_stat_item_attr_tbl[id_d].max && sys->items[m->f0D].id < 0x14) {
            m->f04 = 3;
            m->f05 = 0;
            break;
        }
        if (sys->items[m->f0D].id == 0xF && sys->items[m->f0D].num == 0xFF) {
            m->f04 = 3;
            m->f05 = 0;
            break;
        }
        if (g_stat_item_attr_tbl[id_d].max >= sum) {
            statcore_set_inv_slot_qty(m->f0D, sum);
            statcore_set_inv_slot(m->f0C, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->f0C / 2) + m->f0C);
        } else {
            statcore_set_inv_slot_qty(m->f0D, g_stat_item_attr_tbl[id_d].max);
            sys->items[m->f0C].num = sum - g_stat_item_attr_tbl[id_d].max;
        }
        m->f04 = 1;
        m->f05 = 0;
        m->f06 = 1;
        statmenu_calc_combine_cursor_step(1);
        break;
    case 7:
        rom_archive_load_entry(0x14D6, g_arena_asset_work_buf + 0x44800, 0, &k_tag_mix_itp);
        tmp = sys->items[m->f0C].id;
        sys->items[m->f0C].id = sys->items[m->f0D].id - 0xF;
        if (m->f08 == m->f0C) {
            m->f0A = sys->items[m->f0C].id;
        }
        sys->items[m->f0D].id = tmp + 0xF;
        tmp = sys->items[m->f0C].num;
        sys->items[m->f0C].num = sys->items[m->f0D].num;
        sys->items[m->f0D].num = tmp;
        if (sys->items[m->f0D].num != 0) {
            statmenu_upload_inv_icon((m->f0D / 2) + m->f0D, g_arena_asset_work_buf + 0x44800 + (m->f27 * 0x4B0));
        } else {
            statcore_set_inv_slot(m->f0D, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->f0D / 2) + m->f0D);
        }
        m->f04 = 1;
        m->f06 = 0;
        m->f05 = 0;
        statmenu_calc_combine_cursor_step(0);
        break;
    case 8:
        rom_archive_load_entry(0x14D6, g_arena_asset_work_buf + 0x44800, 0, &k_tag_mix_itp);
        statmenu_upload_inv_icon((m->f0C / 2) + m->f0C, g_arena_asset_work_buf + 0x44800 + (m->f27 * 0x4B0));
        tmp = sys->items[m->f0D].id;
        sys->items[m->f0D].id = sys->items[m->f0C].id - 0xF;
        if (m->f08 == m->f0D) {
            m->f0A = sys->items[m->f0D].id;
        }
        sys->items[m->f0C].id = tmp + 0xF;
        tmp = sys->items[m->f0C].num;
        sys->items[m->f0C].num = sys->items[m->f0D].num;
        sys->items[m->f0D].num = tmp;
        if (sys->items[m->f0C].num != 0) {
            statmenu_upload_inv_icon((m->f0C / 2) + m->f0C, g_arena_asset_work_buf + 0x44800 + (m->f27 * 0x4B0));
        } else {
            statcore_set_inv_slot(m->f0C, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->f0C / 2) + m->f0C);
        }
        m->f04 = 1;
        m->f06 = 0;
        m->f05 = 0;
        statmenu_calc_combine_cursor_step(1);
        break;
    case 9:
        rom_archive_load_entry(0x14D6, g_arena_asset_work_buf + 0x44800, 0, &k_tag_mix_itp);
        if (sys->items[m->f0D].id == 0x24) {
            tmp = 0x19;
        }
        if (sys->items[m->f0D].id == 0x25) {
            tmp = 0x1A;
        }
        if (sys->items[m->f0C].num < 7) {
            sys->items[m->f0C].id = tmp;
            statmenu_upload_inv_icon((m->f0C / 2) + m->f0C, g_arena_asset_work_buf + 0x44800 + (m->f27 * 0x4B0));
            statcore_set_inv_slot(m->f0D, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->f0D / 2) + m->f0D);
        } else {
            sys->items[m->f0C].num -= 6;
            sys->items[m->f0D].id = tmp;
            sys->items[m->f0D].num = 6;
            statmenu_upload_inv_icon((m->f0D / 2) + m->f0D, g_arena_asset_work_buf + 0x44800 + (m->f27 * 0x4B0));
        }
        statmenu_calc_combine_cursor_step(0);
        m->f04 = 1;
        m->f06 = 0;
        m->f05 = 0;
        break;
    case 10:
        rom_archive_load_entry(0x14D6, g_arena_asset_work_buf + 0x44800, 0, &k_tag_mix_itp);
        if (sys->items[m->f0C].id == 0x24) {
            tmp = 0x19;
        }
        if (sys->items[m->f0C].id == 0x25) {
            tmp = 0x1A;
        }
        if (sys->items[m->f0D].num < 7) {
            sys->items[m->f0D].id = tmp;
            statmenu_upload_inv_icon((m->f0D / 2) + m->f0D, g_arena_asset_work_buf + 0x44800 + (m->f27 * 0x4B0));
            statcore_set_inv_slot(m->f0C, 0, 0, 0);
            statmenu_clear_inv_icon_tile((m->f0C / 2) + m->f0C);
        } else {
            sys->items[m->f0D].num -= 6;
            sys->items[m->f0C].id = tmp;
            sys->items[m->f0C].num = 6;
            statmenu_upload_inv_icon((m->f0C / 2) + m->f0C, g_arena_asset_work_buf + 0x44800 + (m->f27 * 0x4B0));
        }
        statmenu_calc_combine_cursor_step(0);
        m->f04 = 1;
        m->f06 = 0;
        m->f05 = 0;
        break;
    case 11:
        if (m->f05 == 0) {
            msg_open_dialogue(0xAF0010, 0xE400, 0xB, 0);
            m->f05++;
        } else if (!(g_msg_work.fD00C & 0x80)) {
            if (!(g_msg_work.fD00C & 1)) {
                m->f04 = 4;
            } else {
                m->f06 = 0;
                m->f05 = 0;
                m->f04 = 0;
            }
        }
        statdraw_render_combine_cursor(sys->items[m->f0D].size);
        break;
    }
}

void statsub_handle_check_item(void) {
    extern void prim_load_rom_tex(s32, void *, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void camutil_vram_sync_noop(s32);
    extern s32 g_arena_asset_work_buf;
    extern Sys8F0A8 g_game_state;
    extern Fe8F0A8 g_msg_work;
    extern Menu8F0A8 g_stat_work;
    extern Entry8F0A8 g_stat_item_attr_tbl[];

    Menu8F0A8 *m = &g_stat_work;
    s32 item;
    s32 item16;

    item = g_game_state.f21818[m->f0C].f0;
    m->f16 = 0;
    item16 = item + 0x10;
    switch (m->f04) {
    case 0:
        prim_load_rom_tex(g_arena_asset_work_buf + 0x44800, &g_stat_examine_photo_tex, k_stat_item_examine_tex_ids[item], 1);
        g_vram_tex_page_id = 0x817;
        camutil_vram_sync_noop(g_arena_asset_work_buf + 0x44800);
        statdraw_init_preview_frame(0);
        statdraw_init_examine_photo(0);
        m->f4E = 0x102;
        m->f05 = 0;
        m->f04++;

    case 1:
        m->f38 -= 0xC;

    case 2:
        if (++m->f05 >= 5) {
            m->f05 = 0;
            m->f04++;
        }
        m->f38 += 6;
        m->f3A += 8;
        m->f48 += 8;
        m->f40 -= 6;
        break;

    case 3:
        if (++m->f05 >= 7) {
            m->f05 = 0;
            m->f04++;
        }
        m->f4E -= 0xF;
        break;

    case 4:
        m->f4E -= 0xF;
        m->f38 -= 0xC;

    case 5:
        if (++m->f05 >= 5) {
            m->f05 = 0;
            m->f04++;
        }
        m->f38 += 6;
        m->f3A -= 8;
        break;

    case 6:
        if (++m->f05 >= 9) {
            msg_open_dialogue(0xAF0010, 0xE400, item16, 0);
            m->f04++;
        }
        break;

    case 7:
        if (!(g_msg_work.fD00C & 0x80)) {
            sndmgr_queue_sfx_3d(0x04050000, 0);
            bitflag_set(&g_item_examined_flags, g_stat_item_attr_tbl[item].f1);
            m->f04 = 8;
            m->f05 = 0;
        }
        break;

    case 8:
        m->f38 -= 0xC;

    case 9:
        if (++m->f05 >= 5) {
            m->f05 = 0;
            m->f04++;
        }
        m->f38 += 6;
        m->f3A += 8;
        break;

    case 10:
        if (++m->f05 >= 7) {
            m->f05 = 0;
            m->f04++;
        }
        m->f4E += 0xF;
        break;

    case 11:
        m->f4E += 0xF;
        m->f38 -= 0xC;

    case 12:
        if (++m->f05 >= 5) {
            m->f05 = 0;
            m->f04++;
        }
        m->f38 += 6;
        m->f3A -= 8;
        m->f40 += 6;
        break;

    case 13:
        m->f04 = 0;
        m->f03 = 0;
        m->f02 = 0;
        m->f05 = 0;
        break;
    }
    statdraw_render_examine_photo(0);
    statdraw_render_preview_frame(0);
}

static inline u8 get_f21944(s8 row, s8 col) {
    extern GlobalC76B0 g_game_state;

    GlobalC76B0 *g = &g_game_state;
    s32 r = row * 8;
    return g->f21944[r + col];
}

static inline u8 get_f21944_0(s8 row) {
    extern GlobalC76B0 g_game_state;

    GlobalC76B0 *g = &g_game_state;
    s32 r = row * 8;
    u8 ret = g->f21944[r];
    if (ret == 0xFF) { if (((u32)row << 1) & 1U) return 0; }
    return ret;
}

static inline u8 has_ex_file(FileMenuWork *work) {
    extern GlobalC76B0 g_game_state;

    u8 ret = 0;
    if (g_game_state.f2196B != 0xFF) {
        if (work->f12 < g_game_state.f2196B) {
            if (((u32)work << 1) & 1U) ret = 2;
            ret = 1;
        }
    }
    return ret;
}

void statsub_handle_file_browser(void) {
    extern u8 *g_arena_asset_work_buf;
    extern GlobalC76B0 g_game_state;
    extern FileMenuWork g_stat_work;
    extern s32 rom_archive_load_entry(s32, u8 *, s32, char *);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void camutil_vram_sync_noop(u8 *);

    FileMenuWork *work = &g_stat_work;
    GlobalC76B0 *pad = &g_game_state;

    work->f16 = 0;
    switch (work->f02) {
    case 0:
        {
            u8 *buf;
            s32 i;
            s32 j;
            u8 v;

            n64_sched_set_audio_pause(0);
            t64rq_unregister_tex_range(g_arena_asset_work_buf + 0x44800, g_arena_asset_work_buf + 0x53E18, 0);
            { u8 *p = g_arena_asset_work_buf + 0x44800; g_stat_file_heap_cursor = (u8 *)(((u32)p + 7) & ~7); buf = g_stat_file_heap_cursor; }
            g_stat_file_heap_cursor = (u8 *)(((u32)g_stat_file_heap_cursor + rom_archive_load_entry(0x1F5E, buf, 0, "FILEM") + 7) & ~7);
            mdlutil_fixup_model_ptrs(buf);

            {
                u32 base = (u32)g_stat_file_binder_slots; u32 base4 = base + 4;
                i = 4;
                do {
                    ModelSlot *p;
                    i--;
                    p = (ModelSlot *)(i * 2720 + base);
                    p->fCC = -1;
                    p->fB4 = buf;
                    p->f5C = 0x808080;
                    p->f56 = 0xC00;
                    p->f60 = &k_gte_identity_mtx;
                    p->mat.m[5] = 0;
                    p->f24 = 0;
                    p->mat.m[6] = 0;
                    p->f26 = 0;
                    p->mat.m[7] = 0;
                    p->f28 = 0;
                    p->f54 = 0;
                    p->f58 = 0;
                    p->mat = k_gte_identity_mtx;
                    g_stat_file_heap_cursor = t64rq_load_texture_set(g_stat_file_heap_cursor, &p->fA8, &p->fAC, k_stat_file_binder_tex_ids[i], p->f68);
                    j = (i == 3) ? 16 : 8;
                    do {
                        j--;
                        p = &g_stat_file_item_slots[i * 10 + j];
                        p->fCC = -1;
                        p->f5C = 0x808080;
                        p->mat.m[5] = 0;
                        p->f24 = 0;
                        p->f54 = 0;
                        p->mat.m[6] = 0;
                        p->f26 = 0;
                        p->f56 = 0;
                        p->mat.m[7] = 0;
                        p->f28 = 0;
                        p->f58 = 0;
                        p->f60 = (Matrix32 *)(base4 + i * 2720);
                        p->mat = k_gte_identity_mtx;
                    } while (j != 0);
                    if (((u32)p << 1) & 1U) { *(u32 *)0x104 = base; *(u32 **)288 = &k_stat_file_binder_tex_ids[i]; *(u32 **)292 = &k_stat_file_binder_tex_ids[i]; *(u32 **)296 = &k_stat_file_binder_tex_ids[i]; *(u32 **)300 = &k_stat_file_binder_tex_ids[i]; *(s32 *)304 = i * 10; *(s32 *)308 = i * 2720; *(u8 **)312 = (u8 *)(base4 + i * 2720); *(u8 **)316 = (u8 *)(base4 + i * 2720); *(u8 **)320 = (u8 *)(base4 + i * 2720); *(s32 *)324 = i; *(s32 *)328 = i; *(u8 **)332 = buf; *(u8 **)336 = buf; }
                } while (i != 0);
            }

            g_stat_file_tag_selected_mdl = (TagObj *)g_stat_file_heap_cursor;
            g_stat_file_heap_cursor = (u8 *)(((u32)g_stat_file_heap_cursor + rom_archive_load_entry(0x1F5A, g_stat_file_heap_cursor, 0, "TAG") + 7) & ~7);
            mdlutil_fixup_model_ptrs(g_stat_file_tag_selected_mdl);
            g_stat_file_tag_selected_mdl->f08->f04->rgba[0] = 0xB0;
            g_stat_file_tag_selected_mdl->f08->f04->rgba[1] = 0xC8;
            g_stat_file_tag_selected_mdl->f08->f04->rgba[2] = 0x78;
            g_stat_file_tag_selected_mdl->f08->f04->rgba[3] = 0;

            g_stat_file_tag_unselected_mdl = (TagObj *)g_stat_file_heap_cursor;
            g_stat_file_heap_cursor = (u8 *)(((u32)g_stat_file_heap_cursor + rom_archive_load_entry(0x1F5A, g_stat_file_heap_cursor, 0, "TAG") + 7) & ~7);
            mdlutil_fixup_model_ptrs(g_stat_file_tag_unselected_mdl);
            g_stat_file_tag_unselected_mdl->f08->f04->rgba[0] = 0;
            g_stat_file_tag_unselected_mdl->f08->f04->rgba[1] = 0;
            g_stat_file_tag_unselected_mdl->f08->f04->rgba[2] = 0;
            g_stat_file_tag_unselected_mdl->f08->f04->rgba[3] = 0;

            statdraw_init_preview_frame(1);
            statdraw_init_file_arrows(g_stat_file_heap_cursor);
            work->f11 = 0;
            work->f4E = 0x11E;
            work->f30 = 0x400;
            work->f12 = 0;
            work->f2E = 0;
            if (work->f11 != 3) {
                v = get_f21944_0(work->f11);
            } else {
                v = g_game_state.f2196B;
            }
            if (v != 0xFF) {
                work->f12 = 0;
            } else {
                statsub_step_file_cursor(0);
            }
            camutil_get_eye_and_target(&g_stat_file_saved_cam_eye, &g_stat_file_saved_cam_target);
            work->f02 = 1;
            work->f03 = 0;
        }
        /* fallthrough */

    case 1:
        if (work->f03++ >= 12) {
            work->f02 = 3;
            work->f03 = 0;
        }
        work->f3A += (work->f03 + 1) * 2;
        work->f4E -= (work->f03 + 2) * 2;
        work->f40 -= 6;
        statdraw_render_file_arrows();
        statdraw_render_file_carousel_3d();
        break;

    case 2:
        if (work->f03++ >= 12) {
            work->f01 = 6;
            work->f02 = 0;
        }
        work->f3A -= 0xE;
        work->f4E += 0xD;
        work->f40 += 6;
        statdraw_render_file_arrows();
        statdraw_render_file_carousel_3d();
        if (work->f03 >= 13) {
            work->f03 = 0;
            camutil_set_lookat_matrix(&g_stat_file_saved_cam_eye, &g_stat_file_saved_cam_target);
        }
        break;

    case 3:
        n64_sched_set_audio_pause(1);
        if (g_game_state.f19A3C < 0) {
            if (pad->f1825C & 0x8000) {
                work->f02 = 4;
                sndmgr_queue_sfx_3d(0x040A0000, 0);
            }
            if (pad->f1825C & 0x2000) {
                work->f02 = 5;
                sndmgr_queue_sfx_3d(0x040A0000, 0);
            }
        }
        if ((pad->f18268 & 0x1000) && work->f11 != 3 && get_f21944(work->f11, 0) != 0xFF) {
            work->f13 = 0;
            work->f02 = 6;
            sndmgr_queue_sfx_3d(0x04060000, 0);
        } else if ((pad->f18268 & 0x1000) && work->f11 == 3 && g_game_state.f2196B != 0xFF) {
            work->f13 = 0;
            work->f02 = 6;
            sndmgr_queue_sfx_3d(0x04060000, 0);
        } else if (pad->f18268 & 0x2000) {
            work->f02 = 2;
            sndmgr_queue_sfx_3d(0x04050000, 0);
        }
        statdraw_render_file_arrows();
        statdraw_render_file_carousel_3d();
        break;

    case 4:
    case 5:
        if (work->f03++ >= 10) {
            u8 v;
            if (work->f02 == 4) {
                work->f11--;
                if (work->f11 < 0) {
                    work->f11 = 3;
                }
            } else {
                work->f11++;
                if (work->f11 >= 4) {
                    work->f11 = 0;
                }
            }
            if (work->f11 != 3) {
                v = get_f21944_0(work->f11);
            } else {
                v = g_game_state.f2196B;
            }
            if (v != 0xFF) {
                work->f12 = 0;
            } else {
                statsub_step_file_cursor(0);
            }
            work->f30 = 0x400;
            work->f32 = 0;
            work->f02 = 3;
            work->f03 = 0;
            work->f04 = 0;
            if (pad->f1825C & 0x8000) {
                work->f02 = 4;
                sndmgr_queue_sfx_3d(0x040A0000, 0);
            }
            if (pad->f1825C & 0x2000) {
                work->f02 = 5;
                sndmgr_queue_sfx_3d(0x040A0000, 0);
            }
        } else {
            if (work->f02 == 4) {
                work->f30 -= work->f03 * 0x10;
            } else {
                work->f30 += work->f03 * 0x10;
            }
        }
        statdraw_render_file_arrows();
        statdraw_render_file_carousel_3d();
        break;

    case 6:
        if (work->f03++ >= 11) {
            work->f02 = 8;
            work->f03 = 0;
        } else {
            work->f2E += work->f03 * 4 + 0x14;
        }
        statdraw_render_file_carousel_3d();
        break;

    case 7:
        if (work->f03++ >= 11) {
            work->f02 = 3;
            work->f03 = 0;
        } else {
            work->f2E -= work->f03 * 4 + 0x14;
        }
        statdraw_render_file_carousel_3d();
        break;

    case 8:
    case 9:
        if (work->f03++ >= 11) {
            if (work->f02 == 8) { work->f02 = 10; } else { work->f02 = 7; }
            work->f03 = 0;
        }
        statdraw_render_file_carousel_3d();
        break;

    case 10:
        {
            s32 prev = work->f12;

            if (g_game_state.f19A3C < 0) {
                if (pad->f1825C & 0x1000) {
                    statsub_step_file_cursor(1);
                }
                if (pad->f1825C & 0x4000) {
                    statsub_step_file_cursor(0);
                }
                if (prev != work->f12) {
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
            }
            if ((pad->f18268 & 0x1000) && work->f11 != 3 && get_f21944(work->f11, work->f12) != 0xFF) {
                work->f02 = 0xB;
                work->f13 = 0;
                g_stat_file_is_ex_mode = 0;
                statdraw_load_file_page_text();
                statdraw_init_file_page_bg(g_stat_file_heap_cursor);
                sndmgr_queue_sfx_3d(0x04060000, 0);
            } else if ((pad->f18268 & 0x1000) && work->f11 == 3 && has_ex_file(work)) {
                work->f02 = 0xB;
                work->f13 = 0;
                g_stat_file_is_ex_mode = 1;
                statdraw_load_file_page_text();
                statdraw_init_file_page_bg(g_stat_file_heap_cursor);
                sndmgr_queue_sfx_3d(0x04060000, 0);
            } else if (pad->f18268 & 0x2000) {
                work->f02 = 9;
                sndmgr_queue_sfx_3d(0x04050000, 0);
            }
            if (work->f11 != 3) {
                statcore_draw_item_name(0x10, 0xCB, 2, get_f21944(work->f11, work->f12) + 0x68);
            } else {
                s8 idx = work->f12;
                u8 half = idx / 2;
                u8 rem = idx % 2;
                if (rem == 0) {
                    statcore_draw_item_name(0x10, 0xCB, 2, (g_game_state.f21963[half] >> 4) + 0x81);
                } else {
                    statcore_draw_item_name(0x10, 0xCB, 2, (g_game_state.f21963[half] & 0xF) + 0x81);
                }
            }
            statdraw_render_file_carousel_3d();
        }
        break;

    case 11:
        if (work->f03++ >= 14) {
            work->f02 = 16;
            work->f03 = 0;
            work->f5C = 0x138;
            sndmgr_queue_sfx_3d(0x04080000, 0);
            fade_set_bg_clear_mode(4, 1);
        } else {
            work->f4E += 0x16;
            work->f3C -= 0x16;
            work->f46 -= 0x13;
            work->f34 += 0x15;
            work->f3A += 0x15;
            statdraw_render_file_carousel_3d();
        }
        break;

    case 12:
    do_case12:
        if (work->f03++ >= 13) {
            fade_set_bg_clear_mode(4, 0xD);
            work->f02 = 10;
            work->f03 = 0;
            work->f4E -= 0x16;
            work->f3C += 0x16;
            work->f46 += 0x13;
            work->f34 -= 0x15;
            work->f3A -= 0x15;
            statdraw_init_file_arrows(g_stat_file_heap_cursor);
        } else {
            work->f4E -= 0x16;
            work->f3C += 0x16;
            work->f46 += 0x13;
            work->f34 -= 0x15;
            work->f3A -= 0x15;
        }
        statdraw_render_file_carousel_3d();
        break;

    case 13:
        {
            u16 max_page;
            if (g_stat_work.f11 != 3) {
                max_page = g_stat_file_meta_tbl[get_f21944(g_stat_work.f11, g_stat_work.f12)].f00;
            } else {
                s8 idx = g_stat_work.f12;
                u8 half = idx / 2;
                u8 rem = idx % 2;
                if (rem == 0) {
                    max_page = k_stat_ex_file_meta_tbl[g_game_state.f21963[half] >> 4].f00;
                } else {
                    max_page = k_stat_ex_file_meta_tbl[g_game_state.f21963[half] & 0xF].f00;
                }
            }
            if (work->f29 != 0) {
                if (work->f28 < 10) {
                    work->f29 = 0;
                }
                work->f28 -= 4;
            } else {
                if (work->f28 >= 51) {
                    work->f29 = 1;
                }
                work->f28 += 4;
            }
            if (pad->f18268 & 0x2000) {
                work->f02 = 12;
                sndmgr_queue_sfx_3d(0x04050000, 0);
                goto do_case12;
            }
            if ((g_game_state.f19A3C < 0) && (pad->f1825C & 0xA000)) {
                if (pad->f1825C & 0x2000) {
                    if (work->f13 < max_page) {
                        work->f13++;
                        work->f02 = 15;
                        goto play_page_se;
                    }
                    work->f02 = 14;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                }
                if ((pad->f1825C & 0x8000) && work->f13 != 0) {
                    work->f13--;
                    work->f02 = 17;
                play_page_se:
                    sndmgr_queue_sfx_3d(0x04080000, 0);
                }
            }
            statdraw_render_file_page();
        }
        break;

    case 14:
        if (pad->f18268 & 0x3000) {
            g_vram_tex_page_id = 0x917;
            camutil_vram_sync_noop(g_arena_asset_work_buf + 0x44800);
            work->f02 = 12;
            sndmgr_queue_sfx_3d(0x04060000, 0);
            goto do_case12;
        }
        if ((g_game_state.f19A3C < 0) && (pad->f1825C & 0x8000)) {
            work->f02 = 13;
            work->f29 = 0;
            work->f28 = 4;
        }
        statdraw_render_file_page();
        break;

    case 15:
    case 16:
        if (work->f03++ >= 11) {
            if (work->f02 == 15) {
                statdraw_load_file_page_text();
                work->f5C = 0x138;
                work->f02 = 16;
            } else {
                work->f02 = 13;
            }
            work->f03 = 0;
            work->f29 = 0;
            work->f28 = 4;
        } else {
            if (work->f02 == 15) {
                work->f5C -= k_stat_file_page_slide_steps[work->f03];
            } else {
                work->f5C -= k_stat_file_page_slide_steps[11 - work->f03];
            }
        }
        statdraw_render_file_page();
        break;

    case 17:
    case 18:
        if (work->f03++ >= 11) {
            if (work->f02 == 17) {
                statdraw_load_file_page_text();
                work->f5C = -0x106;
                work->f02 = 18;
            } else {
                work->f02 = 13;
            }
            work->f03 = 0;
            work->f29 = 0;
            work->f28 = 4;
        } else {
            if (work->f02 == 17) {
                work->f5C += k_stat_file_page_slide_steps[work->f03];
            } else {
                work->f5C += k_stat_file_page_slide_steps[11 - work->f03];
            }
        }
        statdraw_render_file_page();
        break;
    }

    statdraw_render_preview_frame(1);
}

void statsub_file_exit_task(void) {
    extern S_8012bf98 g_stat_work;

    S_8012bf98 *p = &g_stat_work;
    if (p->f11 == 3) {
        s8 r = (s8)p->f12 % 2;
        if (((u32)p << 1) & 1U) {
            p->f11 = r;
        }
    }
    task_exit(p);
}

void statsub_step_file_cursor(s32 arg0) {
    extern S_c76b0 g_game_state;
    extern S_bf98 g_stat_work;

    S_bf98 *bf = &g_stat_work;
    s32 i = 8;
    s32 cnt = 0;
    s32 row8 = bf->f11 * 8;

    if (bf->f11 != 3) {
        do {
            i--;
            if (g_game_state.f21944[row8 + i] != 0xFF) {
                cnt++;
            }
        } while (i != 0);
        if (cnt != 0) {
            if (arg0 != 0) {
loop_dec:
                bf->f12--;
                if (bf->f12 < 0) {
                    bf->f12 = 7;
                }
                if (g_game_state.f21944[row8 + bf->f12] == 0xFF) {
                    goto loop_dec;
                }
            } else {
loop_inc:
                bf->f12++;
                if (bf->f12 >= 8) {
                    bf->f12 = 0;
                }
                if (g_game_state.f21944[row8 + bf->f12] == 0xFF) {
                    goto loop_inc;
                }
            }
        }
    } else {
        if (g_game_state.f2196b != 0xFF) {
            if (arg0 != 0) {
                bf->f12--;
                if (bf->f12 < 0) {
                    bf->f12 = g_game_state.f2196b - 1;
                }
            } else {
                bf->f12++;
                if (bf->f12 > g_game_state.f2196b - 1) {
                    bf->f12 = 0;
                }
            }
        }
    }
}

s32 mapui_handle_status_map(void) {
    extern void prim_load_rom_tex(s32, void *, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern s32 bitflag_test(void *, s32);
    extern s32 statdraw_render_bg_tile_grid(void);
    extern s32 g_arena_asset_work_buf;
    extern Sys90704 g_game_state;
    extern s32 g_map_visited_area_flags;
    extern Menu90704 g_stat_work;
    extern Map90704 g_mapui_floor_desc_tbl[];

    Menu90704 *m = &g_stat_work;
    Sys90704 *sys = &g_game_state;
    Rect90704 rect;
    s32 prev;

    m->f16 = 0;
    switch (m->f02) {
    case 0:
        g_mapui_saved_audio_pause = g_n64_sched_audio_paused;
        n64_sched_set_audio_pause(0);
        m->f1A = mapui_room_to_area_index(g_game_state.f215F8, g_game_state.f215FA);
        { s32 a2 = k_mapui_floor_bg_tex_ids[g_mapui_floor_desc_tbl[m->f1A].f6]; prim_load_rom_tex((g_arena_asset_work_buf + 0x44807) & ~7, &g_mapui_floor_bg_tex, a2, 1); }
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x40;
        rect.h = 0x100;
        m->f02 = 1;
        m->f03 = 0;
        m->f58 = 0;
        m->f5A = 0;
        mapui_init_floor_sprites();
        break;

    case 1:
        if (m->f03++ >= 13) {
            m->f02 = 3;
            m->f03 = 0;
            sndmgr_queue_sfx_3d(0x04090000, 0);
        }
        m->f3C -= 0x16;
        m->f46 -= 0x13;
        m->f34 += 0x15;
        m->f3A += 0x15;
        break;

    case 2:
        if (m->f03++ >= 13) {
            m->f01 = 2;
            m->f02 = 0;
            m->f03 = 0;
        }
        m->f3C += 0x16;
        m->f46 += 0x13;
        m->f34 -= 0x15;
        m->f3A -= 0x15;
        break;

    case 3:
        prev = m->f1A;
        if (m->f29 != 0) {
            if (m->f28 < 10) {
                m->f29 = 0;
            }
            m->f28 -= 4;
        } else {
            if (m->f28 >= 81) {
                m->f29 = 1;
            }
            m->f28 += 4;
        }
        if ((g_game_state.f19A3C < 0) && (m->f1A >= 2)) {
            if (sys->f1825C & 0x1000) {
                if ((k_mapui_floor_up_lut[m->f1A] >= 2) && (bitflag_test(&g_map_visited_area_flags, k_mapui_floor_up_lut[m->f1A]) != 0)) {
                    m->f1A = k_mapui_floor_up_lut[m->f1A];
                }
            }
            if (sys->f1825C & 0x4000) {
                if ((k_mapui_floor_down_lut[m->f1A] >= 2) && (bitflag_test(&g_map_visited_area_flags, k_mapui_floor_down_lut[m->f1A]) != 0)) {
                    m->f1A = k_mapui_floor_down_lut[m->f1A];
                }
            }
            if (prev != m->f1A) {
                m->f02 = 4;
                sndmgr_queue_sfx_3d(0x04040000, 0);
            }
        }
        if (sys->f18268 & 0x2000) {
            m->f02 = 2;
            sndmgr_queue_sfx_3d(0x04050000, 0);
            n64_sched_set_audio_pause(g_mapui_saved_audio_pause);
        }
        if (m->f02 == 3) {
            mapui_draw_current_floor();
        }
        break;

    case 4:
        { s32 a2 = k_mapui_floor_bg_tex_ids[g_mapui_floor_desc_tbl[m->f1A].f6]; prim_load_rom_tex((g_arena_asset_work_buf + 0x44807) & ~7, &g_mapui_floor_bg_tex, a2, 1); }
        rect.x = 0x1C0;
        rect.y = 0x100;
        rect.w = 0x40;
        rect.h = 0x100;
        mapui_init_floor_sprites();
        m->f28 = 4;
        m->f29 = 0;
        m->f02 = 3;
        break;
    }
    return statdraw_render_bg_tile_grid();
}

void mapui_init_marker_sprites(void) {
    extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
    extern void prim_set_uv0(void *, s32, s32);
    extern void prim_set_xy0(void *, u16, u16);
    extern void prim_set_sprt_wh(void *, s32, s32);
    extern void prim_load_rom_tex(void *, void *, s32, s32);
    extern void prim_set_semi_trans_ft4(void *, s32);
    extern u8 *g_arena_asset_work_buf;

    u8 *b;
    u8 *a;
    Sprt20 *p;
    s32 i, j;

    prim_load_rom_tex((void *)(((u32)g_arena_asset_work_buf + 0x4D007) & ~7), &g_mapui_marker_icons_tex, 0x15C3, 1);
    b = g_arena_asset_work_buf + 0x3C004;
    a = g_arena_asset_work_buf + 0x3BB64;
    if (a < b) {
        a = b;
    }
    p = (Sprt20 *)(a + 0xA64);
    i = 14;
    do {
        i--;
        j = 2;
        do {
            prim_set_semi_trans_ft4(p, 0);
            prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
            if (k_mapui_item_marker_defs[i].f3 != 0) {
                prim_set_uv0(p, (k_mapui_item_marker_defs[i].f2 & 3) * 8, 0);
            } else {
                prim_set_uv0(p, ((k_mapui_item_marker_defs[i].f2 & 3) * 8) | 0x20, 0);
            }
            j--;
            prim_set_xy0(p, k_mapui_item_marker_defs[i].f4, k_mapui_item_marker_defs[i].f6);
            prim_set_sprt_wh(p, 8, 8);
            p->fC = &g_mapui_marker_icons_tex;
            p->fA = 0;
            p->f3 = 0;
            p++;
        } while (j != 0);
    } while (i != 0);
}

void mapui_draw_item_markers(void) {
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern void prim_set_rgb0_ft4(void *, s32, s32, s32);
    extern s32 bitflag_test(void *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern S_800df6b0 g_game_state_hi;
    extern S_800e8db0 g_map_owned_flags;
    extern S_8012bf98_u7 g_stat_work;

    u8 *b;
    u8 *a;
    Sprt40 *p;
    s32 i;

    prim_reset_rdp_cache();
    b = g_arena_asset_work_buf + 0x3C004;
    a = g_arena_asset_work_buf + 0x3BB64;
    if (a < b) {
        a = b;
    }
    p = (Sprt40 *)(a + 0xA64);
    i = 14;
    do {
        i--;
        if (g_stat_work.f29 != 0) {
            prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
        } else {
            prim_set_rgb0_ft4(p, 0x50, 0x50, 0x50);
        }
        if (bitflag_test(&g_map_owned_flags, g_stat_work.f1A) != 0 && k_mapui_item_marker_defs[i].f1 == g_stat_work.f1A && bitflag_test(g_map_owned_flags.f110, k_mapui_item_marker_defs[i].f0) == 0) {
            if (!(g_game_state_hi.f1A5C & 0x40000000)) {
                if (!(k_mapui_item_marker_defs[i].f2 & 0x40)) {
                    g_game_state_hi.f208 = prim_draw_sprt(g_game_state_hi.f208, p, 0, 0);
                }
            } else {
                if ((g_game_state_hi.f1A5C >= 0 || !(k_mapui_item_marker_defs[i].f2 & 0x40)) && !(k_mapui_item_marker_defs[i].f2 & 0x80)) {
                    g_game_state_hi.f208 = prim_draw_sprt(g_game_state_hi.f208, p, 0, 0);
                }
            }
        }
        p++;
    } while (i != 0);
}

void mapui_init_floor_sprites(void) {
    extern void prim_set_rgb0_ft4(Spr *, s32, s32, s32);
    extern void prim_set_uv0(Spr *, u16, u16);
    extern void prim_set_sprt_wh(Spr *, u16, u16);
    extern void prim_set_semi_trans_ft4(Spr *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern Table8 g_mapui_floor_desc_tbl[];

    s32 idx = g_stat_work_map_floor_idx;
    Spr *p = (Spr *)(g_arena_asset_work_buf + 0x40800);
    s32 i, j;

    for (j = 2; j != 0; j--) {
        prim_set_semi_trans_ft4(p, 0);
        prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
        prim_set_uv0(p, 0, 0);
        prim_set_sprt_wh(p, 12, 12);
        p->f0C = &g_stat_ui_cursor_tex;
        p->f0A = 32;
        p++;
    }
    for (i = 2; i != 0; ) {
        i--;
        for (j = 2; j != 0; j--) {
            prim_set_semi_trans_ft4(p, 1);
            prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
            prim_set_uv0(p, i * 14, 12);
            prim_set_sprt_wh(p, 14, 12);
            p->f0C = &g_stat_ui_cursor_tex;
            p->f0A = 64;
            p++;
        }
    }
    for (i = 2; i != 0; ) {
        i--;
        for (j = 2; j != 0; j--) {
            prim_set_semi_trans_ft4(p, 1);
            prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
            prim_set_uv0(p, k_mapui_floor_sprite_uvs[i].u, k_mapui_floor_sprite_uvs[i].v);
            prim_set_sprt_wh(p, k_mapui_floor_sprite_uvs[i].w, k_mapui_floor_sprite_uvs[i].h);
            p->f0C = &g_mapui_floor_bg_tex;
            p->f0A = 0;
            p++;
        }
    }
    {
        Entry16 *tbl = g_mapui_floor_desc_tbl[idx].ptr;
        s32 cnt = g_mapui_floor_desc_tbl[idx].cnt;
        do {
            cnt--;
            for (j = 2; j != 0; j--) {
                prim_set_semi_trans_ft4(p, 1);
                prim_set_rgb0_ft4(p, 0x80, 0x80, 0x80);
                prim_set_uv0(p, tbl[cnt].u, tbl[cnt].v);
                prim_set_sprt_wh(p, tbl[cnt].w, tbl[cnt].h);
                p->f0C = &g_mapui_floor_bg_tex;
                p->f0A = 32;
                p++;
            }
        } while (cnt != 0);
    }
    mapui_init_marker_sprites();
}

void mapui_draw_current_floor(void) {
    extern u8 g_map_visited_room_flags[];
    extern u8 g_map_special_icon_flags[];

    extern s32 prim_draw_sprt(s32, Spr91 *, s32, s32);
    extern void prim_set_rgb0_ft4(Spr91 *, s32, s32, s32);
    extern void prim_set_uv0(Spr91 *, s32, s32);
    extern void prim_set_xy0(Spr91 *, s32, s32);
    extern s32 bitflag_test(void *, s32);
    extern u8 *g_arena_asset_work_buf;
    extern S_800c76b0 g_game_state;
    extern S_800df6b0_u9 g_game_state_hi;
    extern u8 g_map_visited_area_flags[];
    extern u8 g_map_owned_flags[];
    extern S_8012bf98_u9 g_stat_work;
    extern MapDesc g_mapui_floor_desc_tbl[];

    S_8012bf98_u9 *p;
    s32 sp10;
    s32 sp14;
    Spr91 *spr;
    s32 cnt;
    u16 col;
    RoomEnt *base;

    prim_reset_rdp_cache();
    spr = (Spr91 *)(g_arena_asset_work_buf + 0x40800);
    cnt = 2;
    col = 0x40;
    p = &g_stat_work;
    sp14 = mapui_room_to_area_index(g_game_state.f_215F8, g_game_state.f_215FA);
    spr++;
    sp10 = mapui_room_to_floor_slot(p->f_1A, g_game_state.f_215FA);
    base = g_mapui_floor_desc_tbl[p->f_1A].ptr;

    if (p->f_1A >= 2U) {
        do {
            u8 *q;
            if (((u32)spr << 1) & 1U) { g_map_visited_area_flags[0] = 0; g_game_state_hi.f_208 = 0; }
            cnt--;
            prim_set_xy0(spr, 0x98, (u16)(cnt * 0xC2 + 0x14));
            if (p->f_29 != 0) {
                prim_set_rgb0_ft4(spr, 0x40, 0x40, 0x40);
            } else {
                prim_set_rgb0_ft4(spr, 0x80, 0x80, 0x80);
            }
            if (cnt != 0) {
                q = &k_mapui_floor_down_lut[p->f_1A];
            } else {
                q = &k_mapui_floor_up_lut[p->f_1A];
            }
            if (*q >= 2U) {
                if (bitflag_test(g_map_visited_area_flags, *q) != 0) {
                    g_game_state_hi.f_208 = prim_draw_sprt(g_game_state_hi.f_208, spr, 0, 0);
                }
            }
            spr++;
        } while (cnt != 0);
    } else {
        spr += 2;
    }

    cnt = 2;
    do {
        cnt--;
        prim_set_xy0(spr, (u16)(cnt * 0xF0 + 0x0A), (u16)(cnt * 5 + 0x10));
        g_game_state_hi.f_208 = prim_draw_sprt(g_game_state_hi.f_208, spr, 0, 0);
        spr++;
    } while (cnt != 0);

    {
        cnt = g_mapui_floor_desc_tbl[p->f_1A].count;
        do {
            cnt--;
            prim_set_xy0(spr, (u16)(base[cnt].f_4 + p->f_58), (u16)(base[cnt].f_6 + p->f_5A));
            if (p->f_1A == 2 && cnt == 0xE) {
                if (g_game_state.f_215FA == 0xE) {
                    if (bitflag_test(g_map_special_icon_flags, 8) != 0) {
                        if (bitflag_test(g_map_special_icon_flags, 0xC) != 0) {
                            prim_set_uv0(spr, base[0xE].f_0, 0x50);
                            col = 0x120;
                        } else {
                            prim_set_uv0(spr, base[0xE].f_0, 0x98);
                            col = 0xA0;
                        }
                    }
                    if (bitflag_test(g_map_special_icon_flags, 9) != 0) {
                        if (bitflag_test(g_map_special_icon_flags, 0xB) != 0) {
                            prim_set_uv0(spr, base[cnt].f_0, 0x98);
                            col = 0x120;
                        } else {
                            prim_set_uv0(spr, base[cnt].f_0, 0x50);
                            col = 0xA0;
                        }
                    }
                    goto draw_spr;
                } else {
                    if (bitflag_test(g_map_visited_room_flags, 0x2C) != 0 ||
                        bitflag_test(g_map_visited_room_flags + 0x18, g_mapui_floor_desc_tbl[p->f_1A].f_5) != 0) {
                        if (bitflag_test(g_map_special_icon_flags, 0xB) != 0) {
                            prim_set_uv0(spr, base[0xE].f_0, 0x98);
                            col = 0x80;
                            bitflag_test(g_map_special_icon_flags, 0xC);
                        } else {
                            prim_set_uv0(spr, base[0xE].f_0, 0x50);
                            col = (bitflag_test(g_map_special_icon_flags, 0xC) != 0) ? 0x80 : 0x20;
                        }
                        goto draw_spr;
                    }
                    goto skip_spr;
                }
            } else {
                col = (bitflag_test(g_map_special_icon_flags, base[cnt].f_D) != 0) ? 0x120 : 0x80;
                if (p->f_1A == sp14 && cnt == sp10) {
                    col += 0x20;
                }
                if (((u32)spr << 3) & 4U) { g_game_state_hi.f_208 = g_game_state_hi.f_1A5C; }
                if (bitflag_test(g_map_owned_flags, g_mapui_floor_desc_tbl[p->f_1A].f_5) != 0) {
                    if (bitflag_test(g_map_owned_flags - 0x18, base[cnt].f_C) == 0) {
                        u8 mask = (g_game_state_hi.f_1A88 & 1) ? base[cnt].f_F : base[cnt].f_E;
                        if ((mask & 1) && !(g_game_state_hi.f_1A5C & 0x40000000)) {
                            goto skip_spr;
                        }
                        if ((mask & 2) && (g_game_state_hi.f_1A5C & 0x40000000)) {
                            goto skip_spr;
                        }
                        col = (bitflag_test(g_map_special_icon_flags, base[cnt].f_D) != 0) ? 0xC0 : 0x20;
                    }
                } else {
                    if (bitflag_test(g_map_owned_flags - 0x18, base[cnt].f_C) == 0) {
                        goto skip_spr;
                    }
                }
            }
        draw_spr:
            spr->f_A = col;
            g_game_state_hi.f_208 = prim_draw_sprt(g_game_state_hi.f_208, spr, 0, 0);
        skip_spr:
            if (((u32)spr << 2) & 2U) { u32 _t = ((col ^ 1) + (col ^ 2)) + (g_game_state_hi.f_208 + g_game_state_hi.f_1A5C + g_game_state_hi.f_1A88 + g_game_state_hi.f_208 + g_game_state_hi.f_1A5C + g_game_state_hi.f_1A88); g_game_state_hi.f_208 = (s32)_t; spr->f_A = (u16)_t; *(u16 *)((u8 *)spr + 10) = 2; *(u16 *)((u8 *)spr + 10) = 3; }
            spr++;
        } while (cnt != 0);
    }

    spr = (Spr91 *)(g_arena_asset_work_buf + 0x40800);
    sp10 = mapui_room_to_floor_slot(p->f_1A, g_game_state.f_215FA);
    base = g_mapui_floor_desc_tbl[p->f_1A].ptr;
    if (p->f_1A == sp14) {
        cnt = ((g_game_state.f_19AE6 + 0x100) >> 9) & 7;
        p->f_54 = (g_game_state.f_19AA8 + 0x6D60) / 450;
        p->f_56 = -((g_game_state.f_19AB0 + 0x6D60) / 450);
        p->f_54 += p->f_58;
        p->f_56 += p->f_5A;
        prim_set_uv0(spr, cnt * 12, 0);
        cnt = p->f_28 + 0x28;
        prim_set_rgb0_ft4(spr, (u8)cnt, (u8)cnt, (u8)cnt);
        prim_set_xy0(spr, (u16)(g_stat_work.f_54 + base[sp10].f_8),
                      (u16)(g_stat_work.f_56 + base[sp10].f_A));
        g_game_state.f_18208 = prim_draw_sprt(g_game_state.f_18208, spr, 0, 0);
    }

    if (!(g_game_state.f_19A5C & 0x02000000)) {
        mapui_draw_item_markers();
    }
}

s32 mapui_room_to_area_index(u32 arg0, u32 arg1) {
    extern s32 bitflag_test(void *, s32);
    extern SysC76B0 g_game_state;

    u32 stage = g_game_state.f_0x19C22;

    switch (arg0) {
    case 0:
        if (arg1 == 0x11 || arg1 == 0x17 || (arg1 == 0x12 && stage == 3)) {
            return 4;
        }
        if (arg1 < 4) {
            return 0;
        }
        if (arg1 < 8) {
            return 1;
        }
        if (arg1 < 0x16) {
            return 3;
        }
        if (arg1 == 0x16) {
            if (stage == 4) {
                return 3;
            }
            return 2;
        }
        return 0;
    case 1:
        if (arg1 == 0x1B) {
            return 3;
        }
        if (arg1 >= 0x11) {
            return 5;
        }
        return 2;
    case 2:
        if (arg1 < 2 || arg1 == 8) {
            return 5;
        }
        return 6;
    case 3:
        if (arg1 == 0 && stage >= 4) {
            return 7;
        }
        if (arg1 == 1 && stage >= 4) {
            return 7;
        }
        if (arg1 == 3 && stage >= 4) {
            return 7;
        }
        if (arg1 == 11 || arg1 == 2 || arg1 == 9) {
            return 7;
        }
        return 8;
    case 4:
        if (arg1 < 3 || arg1 == 8) {
            return 9;
        }
        if ((g_game_state.f_0x19A5C & 0x40000000) && arg1 == 3) {
            if (bitflag_test(&g_common_flags, 0x62) != 0) {
                return 0xA;
            }
            return 0xB;
        }
        if (arg1 == 5) {
            if (g_game_state.f_0x19A5C & 0x40000000) {
                if (bitflag_test(&g_common_flags, 0xBE) != 0) {
                    return 0xD;
                }
            } else {
                if (bitflag_test(&g_common_flags, 0xBE) != 0) {
                    return 0x10;
                }
            }
            if (bitflag_test(&g_common_flags, 0x63) != 0) {
                return 0xC;
            }
        }
        if (arg1 < 6) {
            return 0xA;
        }
        if (arg1 == 9) {
            return 0xC;
        }
        return 0xB;
    case 5:
        if (arg1 == 1) {
            if (g_game_state.f_0x215FE == 0x602) {
                return 0xD;
            }
            return 0x10;
        }
        if (arg1 == 3 && stage < 3) {
            return 0xE;
        }
        if (arg1 == 0xE && g_stat_saved_cam_cut == 1) {
            return 0x11;
        }
        if (arg1 < 5) {
            return 0xD;
        }
        if (arg1 == 5) {
            return 0xF;
        }
        if (arg1 < 0x12) {
            return 0x10;
        }
        return 0x11;
    case 6:
        if (bitflag_test(&g_common_flags, 0x89) != 0) {
            return 0x13;
        }
        return 0x12;
    default:
        return 0;
    }
}

s32 mapui_room_to_floor_slot(u32 arg0, u32 arg1) {
    switch (arg0) {
    case 0:
        if (arg1 < 24) {
            return arg1;
        }
        return arg1 - 20;
    case 2:
        if (arg1 == 22) {
            return 17;
        }
        return arg1;
    case 3:
        if (arg1 == 27) {
            return 14;
        }
        if (arg1 >= 18) {
            arg1--;
        }
        return arg1 - 8;
    case 4:
        if (arg1 == 23) {
            arg1 = 16;
        }
        return arg1 - 16;
    case 5:
        if (arg1 == 8) {
            return 2;
        }
        if (arg1 >= 25) {
            return arg1 - 16;
        }
        if (arg1 < 17) {
            return arg1;
        }
        return arg1 - 14;
    case 6:
        if (arg1 >= 9) {
            return arg1 - 3;
        }
        return arg1 - 2;
    case 7:
        if (arg1 == 9) {
            return 4;
        }
        if (arg1 == 11) {
            return 5;
        }
        return arg1;
    case 8:
        if (arg1 < 2) {
            return arg1;
        }
        if (arg1 < 6) {
            return arg1 - 1;
        }
        if (arg1 < 9) {
            return arg1 - 2;
        }
        if (arg1 < 11) {
            return arg1 - 3;
        }
        if (arg1 >= 17) {
            return arg1;
        }
    case 1:
        return arg1 - 4;
    case 9:
        if (arg1 == 8) {
            return 3;
        }
        return arg1;
    case 10:
        return arg1 - 3;
    case 11:
        if (arg1 == 3) {
            return 0;
        }
        return arg1 - 5;
    case 12:
        return arg1 != 9;
    case 13:
        return arg1;
    case 14:
    case 15:
        return 0;
    case 16:
        if (arg1 == 5) {
            return 12;
        }
        if (arg1 == 1) {
            return 11;
        }
        if (arg1 == 17) {
            return 2;
        }
        return arg1 - 6;
    case 17:
        if (arg1 == 14) {
            return 6;
        }
        return arg1 - 18;
    case 18:
        return arg1;
    case 19:
        return arg1 != 3;
    }
    return 0;
}

void mapui_handle_quick_map_input(void) {
    extern void prim_load_rom_tex(void *, void *, u32, s32);
    extern void sndmgr_queue_sfx_3d(u32, s32);
    extern s32 bitflag_test(void *, u32);
    extern u32 g_arena_asset_work_buf;
    extern S_c76b0_u12 g_game_state;
    extern s32 g_map_visited_area_flags;
    extern S_bf98_u12 g_stat_work;
    extern Entry91c34 g_mapui_floor_desc_tbl[];

    S_bf98_u12 *bf = &g_stat_work;
    S_c76b0_u12 *g = &g_game_state;

    switch (bf->f2) {
        case 0: {
            u32 prev = bf->f1A;
            if (bf->f29 != 0) {
                if (bf->f28 < 10) {
                    bf->f29 = 0;
                }
                bf->f28 -= 4;
            } else {
                if (bf->f28 >= 81) {
                    bf->f29 = 1;
                }
                bf->f28 += 4;
            }
            if (g_game_state.f19A3C < 0 && bf->f1A >= 2) {
                if (g->f1825C & 0x1000) {
                    if (k_mapui_floor_up_lut[bf->f1A] >= 2 &&
                        bitflag_test(&g_map_visited_area_flags, k_mapui_floor_up_lut[bf->f1A]) != 0) {
                        bf->f1A = k_mapui_floor_up_lut[bf->f1A];
                    }
                }
                if (g->f1825C & 0x4000) {
                    if (k_mapui_floor_down_lut[bf->f1A] >= 2 &&
                        bitflag_test(&g_map_visited_area_flags, k_mapui_floor_down_lut[bf->f1A]) != 0) {
                        bf->f1A = k_mapui_floor_down_lut[bf->f1A];
                    }
                }
                if (prev != bf->f1A) {
                    bf->f2 = 1;
                    sndmgr_queue_sfx_3d(0x04040000, 0);
                    break;
                }
            }
            if (g_game_state.f18268 & 0x4000) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                bf->f1 = 0;
            } else if (g->f18268 & 0x6000) {
                sndmgr_queue_sfx_3d(0x04050000, 0);
                bf->f1 = 0;
            }
            break;
        }
        case 1: {
            RECT r;
            prim_load_rom_tex(
                (void *)((g_arena_asset_work_buf + 0x44807) & ~7),
                &g_mapui_floor_bg_tex,
                k_mapui_floor_bg_tex_ids[g_mapui_floor_desc_tbl[bf->f1A].f6],
                1
            );
            r.x = 448;
            r.y = 256;
            r.w = 64;
            r.h = 256;
            mapui_init_floor_sprites();
            bf->f29 = 0;
            bf->f28 = 4;
            bf->f2 = 0;
            break;
        }
    }
}

void mapui_open_quick_map(void) {
    extern void prim_load_rom_tex(u32, void *, u32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void statdraw_render_bg_tile_grid(void);
    extern u32 g_arena_asset_work_buf;
    extern S_800c76b0_u13 g_game_state;
    extern S_8012bf98_u13 g_stat_work;
    extern S_80130cb4 g_mapui_floor_desc_tbl[];

    S_8012bf98_u13 *p = &g_stat_work;
    RECT r;
    u32 idx;

    p->f0 = 1;
    p->f1 = 2;
    p->f1A = mapui_room_to_area_index(g_game_state.f215F8, g_game_state.f215FA);
    idx = k_mapui_floor_bg_tex_ids[g_mapui_floor_desc_tbl[p->f1A].f6];
    prim_load_rom_tex((g_arena_asset_work_buf + 0x44807) & ~7, &g_mapui_floor_bg_tex, idx, 1);
    r.x = 0x1C0;
    r.y = 0x100;
    r.w = 0x40;
    r.h = 0x100;
    p->f58 = 0;
    p->f5A = 0;
    mapui_init_floor_sprites();
    fade_start_channel(0x200, -0x1800, 7, 1);
    do {
        task_sleep(1);
        statdraw_render_bg_tile_grid();
        mapui_draw_current_floor();
    } while (fade_is_channel_done(0) == 0);
    sndmgr_queue_sfx_3d(0x04090000, 0);
}

void mapui_update_quick_map(void) {
    extern void statdraw_render_bg_tile_grid(void);

    extern S_8012bf98_u1_2 g_stat_work;

    k_mapui_quick_map_handlers[g_stat_work.f1]();
    statdraw_render_bg_tile_grid();
    if (g_stat_work.f2 == 0) {
        mapui_draw_current_floor();
    }
}

void mapui_draw_highlight_floor(void) {
    extern S_800df6b0_u1 g_game_state_hi;
    extern u32 g_map_visited_room_flags[];
    extern u32 g_map_special_icon_flags[];
    extern s32 prim_draw_sprt(s32, void *, s32, s32);
    extern void prim_set_uv0(void *, u8, s32);
    extern void prim_set_xy0(void *, u16, u16);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern s32 bitflag_test(void *, u32);

    extern u8 *g_arena_asset_work_buf;
    extern S_800c76b0_u1 g_game_state;
    extern S_8012bf98_u1 g_stat_work;
    extern MapTab g_mapui_floor_desc_tbl[];

    Spr92 *spr = (Spr92 *)(g_arena_asset_work_buf + 0x40800);
    S_8012bf98_u1 *m = &g_stat_work;
    s16 col = 0x40;
    s32 sp10;
    MapEnt *tbl;
    s32 i, x, y;
    u32 *p98;

    if (m->f_0x29 != 0) {
        if (m->f_0x28 < 10) {
            sndmgr_queue_sfx_3d(0x022B0000, 0);
            m->f_0x29 = 0;
        }
        m->f_0x28 -= 4;
    } else {
        if (m->f_0x28 >= 0x51) {
            m->f_0x29 = 1;
        }
        m->f_0x28 += 4;
    }

    spr = (Spr92 *)((u8 *)spr + 0x78);
    i = 2;
    y = 0x1A;
    x = 0x1EA;
    sp10 = mapui_room_to_floor_slot(m->f_0x1A, k_mapui_highlight_room_lut[m->f_0x358A]);
    tbl = g_mapui_floor_desc_tbl[m->f_0x1A].entries;
    do {
        y -= 5;
        x -= 0xF0;
        i--;
        prim_set_xy0(spr, x, y);
        g_game_state_hi.f_0x204 = prim_draw_sprt(g_game_state_hi.f_0x204, spr, 0, 0);
        spr++;
    } while (i != 0);

    i = g_mapui_floor_desc_tbl[m->f_0x1A].count;
    p98 = g_map_visited_room_flags;
    do {
        i--;
        prim_set_xy0(spr, tbl[i].f_0x4 + m->f_0x58, tbl[i].f_0x6 + m->f_0x5A);
        if (((u32)spr << 2) & 2U) { g_game_state_hi.f_0x204 = 0; }
        if (m->f_0x1A == 2 && i == 0xE) {
            if (g_game_state.f_0x215FA == i) {
                if (bitflag_test(g_map_special_icon_flags, 8) != 0) {
                    if (bitflag_test(g_map_special_icon_flags, 0xC) != 0) {
                        prim_set_uv0(spr, tbl[0xE].f_0x0, 0x50);
                        col = 0x120;
                    } else {
                        prim_set_uv0(spr, tbl[0xE].f_0x0, 0x98);
                        col = 0x1A0;
                    }
                }
                if (bitflag_test(g_map_special_icon_flags, 9) != 0) {
                    if (bitflag_test(g_map_special_icon_flags, 0xB) != 0) {
                        prim_set_uv0(spr, tbl[i].f_0x0, 0x98);
                        col = 0x120;
                    } else {
                        prim_set_uv0(spr, tbl[i].f_0x0, 0x50);
                        col = 0x1A0;
                    }
                }
                goto draw;
            }
            if (bitflag_test(p98, 0x2C) != 0) {
                if (bitflag_test(g_map_special_icon_flags, 0xB) != 0) {
                    prim_set_uv0(spr, tbl[0xE].f_0x0, 0x98);
                    col = 0x180;
                    if (bitflag_test(g_map_special_icon_flags, 0xC) != 0) {
                        col = 0x80;
                    }
                } else {
                    prim_set_uv0(spr, tbl[0xE].f_0x0, 0x50);
                    col = 0x20;
                    if (bitflag_test(g_map_special_icon_flags, 0xC) != 0) {
                        col = 0x180;
                    }
                }
                goto draw;
            }
        } else {
            if (bitflag_test(g_map_special_icon_flags, tbl[i].f_0xD) != 0) {
                col = 0x120;
            } else {
                col = 0x80;
            }
            if (i == sp10) {
                if (m->f_0x29 != 0) {
                    if (bitflag_test(g_map_special_icon_flags, tbl[i].f_0xD) != 0) {
                        col = 0xC0;
                    } else {
                        col = 0x20;
                    }
                    goto draw;
                }
                col += 0x20;
                goto draw;
            }
            if (bitflag_test(&g_map_special_icon_flags[1], g_mapui_floor_desc_tbl[m->f_0x1A].flag) != 0) {
                if (bitflag_test(&g_map_special_icon_flags[-5], tbl[i].f_0xC) == 0) {
                    u8 mask;
                    if (g_game_state_hi.f_0x1A88 & 1) {
                        mask = tbl[i].f_0xF;
                    } else {
                        mask = tbl[i].f_0xE;
                    }
                    if (((mask & 1) == 0 || (g_game_state_hi.f_0x1A5C & 0x40000000)) &&
                        ((mask & 2) == 0 || !(g_game_state_hi.f_0x1A5C & 0x40000000))) {
                        if (bitflag_test(g_map_special_icon_flags, tbl[i].f_0xD) != 0) {
                            col = 0xC0;
                        } else {
                            col = 0x20;
                        }
                        goto draw;
                    }
                } else {
                    goto draw;
                }
            } else if (bitflag_test(&g_map_special_icon_flags[-5], tbl[i].f_0xC) != 0) {
            draw:
                spr->f_0xA = col;
                g_game_state_hi.f_0x204 = prim_draw_sprt(g_game_state_hi.f_0x204, spr, 0, 0);
            }
        }
        if (((u32)spr << 1) & 1U) { spr->f_0xA = (s16)(((u32)i ^ 1)); *(s16 *)((u8 *)spr + 10) = 2; *(s16 *)((u8 *)spr + 10) = 3; }
        spr++;
    } while (i != 0);

    if (!(g_game_state.f_0x19A5C & 0x02000000)) {
        mapui_draw_item_markers();
    }
}

void mapui_open_objective_map(void) {
    extern void statdraw_render_bg_tile_grid(void);
    extern void sndmgr_queue_sfx_3d(s32, s32);
    extern void prim_load_rom_tex(s32, void *, u32, s32);

    extern s32 g_arena_asset_work_buf;
    extern S924bcBf98 g_stat_work;
    extern S924bcEntry g_mapui_floor_desc_tbl[];

    S924bcBf98 *p = &g_stat_work;
    S924bcRect rect;
    u32 idx;

    p->f00 = 1;
    p->f29 = 1;
    p->f01 = 2;
    p->f58 = 0;
    p->f5a = 0;
    p->f28 = 10;
    switch (p->f358a) {
    case 0:
        p->f1a = 5;
        break;
    case 2:
        p->f1a = 5;
        break;
    case 3:
        p->f1a = 16;
        break;
    case 1:
    case 4:
        p->f1a = 3;
        break;
    }
    idx = k_mapui_floor_bg_tex_ids[g_mapui_floor_desc_tbl[p->f1a].f06];
    prim_load_rom_tex((g_arena_asset_work_buf + 0x44807) & ~7, &g_mapui_floor_bg_tex, idx, 1);
    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    mapui_init_floor_sprites();
    fade_start_channel(0x200, -0x1800, 7, 1);
    do {
        task_sleep(1);
        statdraw_render_bg_tile_grid();
        mapui_draw_highlight_floor();
    } while (fade_is_channel_done(0) == 0);
    sndmgr_queue_sfx_3d(0x04090000, 0);
    n64_sched_set_audio_pause(1);
}

void mapui_handle_objective_input(void) {
    extern void sndmgr_queue_sfx_3d(s32, s32);

    extern S_800c76b0_u3 g_game_state;

    if ((g_game_state.unk18268 & 0x6000) != 0) {
        sndmgr_queue_sfx_3d(0x04050000, 0);
        g_stat_work_substate = 0;
    }
}

void mapui_update_objective_map(void) {
    extern void statdraw_render_bg_tile_grid(void);

    k_mapui_objective_map_handlers[g_stat_work_substate]();
    statdraw_render_bg_tile_grid();
    mapui_draw_highlight_floor();
}
