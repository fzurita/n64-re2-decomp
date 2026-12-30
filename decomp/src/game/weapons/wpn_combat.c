/* game/weapons/wpn_combat.c (24 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define WPN_ID_MASK                 0x0FFF
#define WPN_FLAGS_MASK              0xF000
#define WPN_MAX_ID_COUNT            20
#define WPN_TEX_BUF_SIZE_U          0x2000U
#define WPN_DEFAULT_TINT_RGB        0x808080
#define WPN_MESH_ENTRY_STRIDE       0x10
#define WPN_ARENA_EMD_LIMIT         0x3B800

#define WPN_BANK_BASE_PART_OFS      0x1028
#define WPN_BANK_MESH_DATA_OFS      0x1060
#define WPN_BANK_LEFT_MAG_OFS       0x1780
#define WPN_BANK_RIGHT_MAG_OFS      0x1D60
#define WPN_PART_STRIDE             0x178
#define WPN_PART_WEAPON_SLOT_IDX    11
#define WPN_GATLING_MESH_OFS        0x38

#define WPN_CHAR_ID_ALT_A           8
#define WPN_CHAR_ID_ALT_B           10
#define WPN_CHAR_ID_ADA             14
#define WPN_CHAR_ID_EXTRA_ALT       65

#define WPN_MAG_DEFAULT_Y           0x96
#define WPN_AIM_FLAG_ACTIVE         0x80
#define WPN_GRENADE_A_OFS_X         0x40
#define WPN_GRENADE_A_OFS_Y         0x3C0
#define WPN_GRENADE_B_OFS_X         0x87
#define WPN_GRENADE_B_OFS_Y         0x1C3
#define WPN_BOWGUN_BOLT_X           200
#define WPN_BOWGUN_BOLT_Y           912
#define WPN_BOWGUN_BOLT_Z_SPREAD    200
#define WPN_BOWGUN_TIP_Y            443
#define WPN_FLAME_TANK_X            (-0xC8)
#define WPN_FLAME_TANK_Y            0x190
#define WPN_GATLING_R_X             (-0xD6)
#define WPN_GATLING_R_Y             0x188
#define WPN_GATLING_L_X             (-0xC5)
#define WPN_GATLING_L_Y             0x18B

#define WPN_ATK_SEQ_LOOP            0xFE
#define WPN_EM_UNHITTABLE_MASK      0xC000
#define WPN_EM_LOW_PRIORITY_FLAG    0x2000
#define WPN_LOS_RAY_FLAGS           0x80
#define WPN_HIT_DIR_PRESERVE_MASK   0xFF00
#define WPN_HIT_PARAM_PROBE_ONLY    0x8000
#define WPN_DMG_FIELD_MASK          0x03FF
#define WPN_DMG_FIELD_BITS          10
#define WPN_HIT_DIR_FRONT           0x20
#define WPN_HIT_DIR_LEFT            0x40
#define WPN_HIT_DIR_RIGHT           0x80

#define WPN_AIM_ELEV_CLEAR_MASK     0x1FFFFFFF
#define WPN_AIM_ELEV_LOW            0x80000000
#define WPN_AIM_ELEV_MID            0x40000000
#define WPN_AIM_ELEV_HIGH           0x20000000

#define WPN_EJECT_ACTIVE_FLAGS      0x41
#define WPN_EJECT_GRAVITY           20
#define WPN_SFX_SHELL_BOUNCE        0x010E0001
#define WPN_GRENADE_BREAK_END_ANG   0x8000
#define WPN_GATLING_SPIN_DECEL      8
#define WPN_GATLING_SPIN_ACCEL      0x20
#define WPN_GATLING_SPIN_MAX_PLUS1  0x201
#define WPN_GATLING_SPIN_MAX_U      0x200U

#define WPN_SPLASH_ESP_FLAG         0x1A000000
#define WPN_SPLASH_RING_INNER_BASE  0x0818
#define WPN_SPLASH_RING_OUTER_BASE  0x0C00

typedef struct {
    s32 flags;
    s32 render_flags;
    s16 mat3[3][3];
    u8 pad_0x1A[2];
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    u8 pad_0x2E[0xA];
    union {
        Re2Matrix m;
        struct {
            u8 pad[0x14];
            s16 world_x_lo;
        } u;
    } m38;
    s32 rot_xy;
    s16 rot_z;
    u8 pad_0x5E[2];
    s32 tint_color;
    RE2_PTR_CELL(void) parent_mtx;
    u8 pad_0x68[0x40];
    s32 tex_handle_a;
    s32 tex_handle_b;
    u8 pad_0xB0[4];
    s32 vtx_flags_a;
    u8 pad_0xB8[4];
    s32 vtx_flags_b;
    u8 pad_0xC0[8];
    s32 mesh_ofs;
    s32 mesh_id;
    u8 pad_0xD0[0x40];
    u8 part_no;
    u8 pad_0x111[0x1B];
    s32 parent_part;
    u8 pad_0x130[0x48];
} WpnLoadPart;
typedef struct {
    u8 pad_0[0x4C];
    RE2_PTR_CELL(void) model_hdr;
    u8 pad_50[0x58];
} WpnTexValidateCtx;
typedef struct {
    s32 header_flags;
    s32 part_count;
    s32 mesh_table_ofs;
} WpnModelHeader;
typedef struct {
    u8 frame_a;
    u8 frame_b;
    u8 frame_c;
    u8 aim_flags;
} WpnAimFrameParams;
typedef struct {
    s32 m[8];
} Mat32;
typedef struct {
    WpnLoadPart parts[20];
    u8 tex_buf[0x2000];
    u8 model_buf[1];
} WpnLoadArena;
typedef struct {
    u8 header_flags;
    u8 zone0_mask;
    u8 zone1_mask;
    u8 zone2_mask;
    u8 zone0_box[4];
    u16 zone0_width;
    u16 zone0_depth;
    u8 zone1_box[6];
    u16 zone1_depth;
    u8 zone2_box[6];
    u16 zone2_depth;
} WpnAttackBoxEntry;
typedef struct {
    u8 atk_idx;
    u8 duration;
} WpnAttackSeqStep;
typedef struct {
    RE2_PTR_CELL(WpnAttackBoxEntry) entries;
    RE2_PTR_CELL(WpnAttackSeqStep) seq;
} WpnAttackTable;
typedef struct {
    u32 dmg_packed;
    u32 flinch_packed;
    s16 high_top;
    s16 high_bot;
    s16 mid_top;
    s16 mid_bot;
    s16 low_top;
    s16 low_bot;
} WpnDamageEntry;
typedef union {
    Re2SVec vec;
    struct {
        s32 xy;
        s32 zp;
    } pair;
} SvecUnion;
typedef struct {
    s32 mtx_hdr;
    Re2Matrix mtx;
} WpnObbTargetPos;
typedef struct {
    s16 ofs_x;
    s16 ofs_z;
    u16 width;
    s16 depth;
} WpnObbBox;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR;
typedef struct {
    u8 part_idx;
    u8 init_vel_y;
    u8 horiz_speed;
    u8 bounce_flags;
    u16 yaw_ofs;
} WpnEjectMotionEntry;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
} WpnSplashPos16;

typedef void (*WpnKnifeStateFn)(Re2Actor *, s32, s32, s32);

extern s32 k_tag_weapon;
extern s32 k_tag_wep_tm3;
extern u32 g_arena_asset_work_buf;
extern s16 k_gte_identity_rot3x3[3][3];
extern Re2Matrix k_gte_identity_mtx;
extern u8 g_game_state[];
extern RE2_PTR_CELL(void) g_enemy_ptr_list[];
extern RE2_PTR_CELL(s32) k_wpn_model_rom_id_ptrs[];
extern RE2_PTR_CELL(s32) k_wpn_tex_set_id_ptrs[];
extern RE2_PTR_CELL(u32) k_wpn_anim_delta_id_ptrs[];
extern RE2_PTR_CELL(u32) k_wpn_anim_chunk_id_ptrs[];
typedef void (*WpnPostLoadInitFn)(Re2Actor *);
extern RE2_FPTR_CELL(WpnPostLoadInitFn) k_wpn_post_load_init_table[];
extern u32 g_wpn_emd_area_overflow_bytes;
extern s32 g_wpn_loaded_part_count;
extern WpnAimFrameParams g_wpn_aim_frame_params;
extern u8 g_wpn_loaded_part_count_u8;
extern RE2_PTR_CELL(WpnDamageEntry) g_wpn_em_dmg_table_ptrs[];
extern u8 k_wpn_hit_zone_priority_table[];
extern s16 k_wpn_aim_elevation_limits[][4];
extern s8 k_wpn_char_height_group_table[];
extern u8 k_wpn_eject_part_type_table[];
extern WpnEjectMotionEntry k_wpn_eject_part_motion_table[];
extern u16 k_wpn_grenade_break_angles[];
extern s32 k_wpn_knife_state_table;

extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern u8 *rom_load_delta_stream(u16, u8 *);
extern u8 *rom_load_chunk_table(u16, u8 *);
extern void mdlutil_fixup_model_ptrs(void *);
extern void t64rq_unregister_tex_range(void *, void *, void *);
extern void *t64rq_load_texture_set(void *, s32 *, s32 *, s32, void *);
extern s32 t64rq_validate_mesh_tex_ids(WpnTexValidateCtx *, s32);
extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern u32 gte_sqrt_u32(s32);
extern void gte_mul_matrix0_asm(Re2Matrix *, Re2Matrix *, Re2Matrix *);
extern Re2Matrix *gte_mtx_mul_inplace(void *, void *);
extern void sndmgr_queue_sfx_3d(u32, void *);
extern s32 esp_spawn_basic(u32, s32, void *, WpnSplashPos16 *);
extern s32 sca_raycast_los(void *, void *, s32, s32);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern u32 actor_rand_u8(void);
s32 wpn_get_vertical_hit_band(WpnDamageEntry *band_entry, u8 band_mask, s32 *out_top, s32 *out_bot);
s32 wpn_test_obb_hit_entity(s32 src_mtx_addr, WpnObbTargetPos *target_pos, WpnObbBox *obb_box);

void wpn_load_model_and_anim(Re2Actor *actor) {
    WpnTexValidateCtx work;
    s32 tex_handle_a;
    s32 tex_handle_b;
    u8 *buf_start;
    WpnLoadPart *p;
    WpnLoadPart *base;
    u8 *buf;
    u8 *buf_alt;
    WpnModelHeader *hdr;
    s32 idx;
    s32 kind;
    s32 id2;
    s32 n_parts;
    s32 model_off;
    u8 part_no;
    s32 i, j;

    u16 flg;
    p = RE2_PTR(WpnLoadPart, ((Re2GameState *)g_game_state)->pl_parts_end);
    flg = actor->status_flags;
    base = p;
    buf_start = buf = ((WpnLoadArena *)base)->tex_buf;
    idx = flg & WPN_ID_MASK;
    kind = actor->id;
    if (idx >= WPN_MAX_ID_COUNT) {
        idx = 0;
        actor->status_flags = flg & WPN_FLAGS_MASK;
    }
    buf_alt = ((WpnLoadArena *)base)->model_buf;
    t64rq_unregister_tex_range(buf, buf_alt, &k_tag_weapon);

    id2 = RE2_PTR_GET(k_wpn_tex_set_id_ptrs[kind], s32)[idx];
    tex_handle_a = 0;
    tex_handle_b = 0;
    if (id2 >= 0) {
        buf = t64rq_load_texture_set(buf, &tex_handle_a, &tex_handle_b, id2, NULL);
    }
    if ((u32)(buf - buf_start) < WPN_TEX_BUF_SIZE_U) {
        buf = buf_alt;
    }

    hdr = (WpnModelHeader *)buf;
    buf += rom_archive_load_entry(RE2_PTR_GET(k_wpn_model_rom_id_ptrs[kind], s32)[idx], buf, 0, &k_tag_wep_tm3);
    buf = RE2_PTR(u8, (RE2_PTR_ADDR(buf) + 7) & ~7);
    mdlutil_fixup_model_ptrs(hdr);
    RE2_PTR_SET(work.model_hdr, void, hdr);
    t64rq_validate_mesh_tex_ids(&work, id2);

    n_parts = hdr->part_count;
    model_off = hdr->mesh_table_ofs;
    part_no = actor->part_count;
    actor->anim_data = RE2_PTR_ADDR(buf);
    actor->part_count = part_no + n_parts;
    g_wpn_loaded_part_count = n_parts;

    buf = RE2_PTR(u8, (RE2_PTR_ADDR(rom_load_delta_stream((u16)RE2_PTR_GET(k_wpn_anim_delta_id_ptrs[kind], u32)[idx], buf)) + 7) & ~7);
    actor->anim_tbl = RE2_PTR_ADDR(buf);
    buf = RE2_PTR(u8, (RE2_PTR_ADDR(rom_load_chunk_table((u16)RE2_PTR_GET(k_wpn_anim_chunk_id_ptrs[kind], u32)[idx], buf)) + 7) & ~7);

    do {
        s16 *dst_row;
        s16 *src_row;

        RE2_PTR_SET(p->parent_mtx, void, &k_gte_identity_mtx);
        p->parent_part = 0;
        p->ofs_x = 0;
        p->trans_x = 0;
        p->ofs_y = 0;
        p->trans_y = 0;
        p->ofs_z = 0;
        p->trans_z = 0;
        p->m38.m = k_gte_identity_mtx;
        dst_row = &p->mat3[0][0];
        i = 2;
        src_row = &k_gte_identity_rot3x3[0][0];
        do {
            s16 *dst = dst_row;
            s16 *src;
            j = 2;
            src = src_row;
            do {
                *dst++ = *src++;
            } while (--j != -1);
            dst_row += 3;
            src_row += 3;
        } while (--i != -1);
        p->mesh_id = -1;
        p->render_flags = 0;
        p->tint_color = WPN_DEFAULT_TINT_RGB;
        p->rot_xy = 0;
        p->rot_z = 0;
        p->flags = 0;
        p->mesh_ofs = model_off;
        model_off += WPN_MESH_ENTRY_STRIDE;
        p->part_no = part_no;
        part_no++;
        p->m38.u.world_x_lo = 0;
        p->vtx_flags_a = 0;
        p->vtx_flags_b = 0;
        p->tex_handle_a = tex_handle_a;
        p->tex_handle_b = tex_handle_b;
        p++;
    } while (--n_parts != 0);

    p = base;
    base = RE2_PTR_GET(actor->parts, WpnLoadPart) + WPN_PART_WEAPON_SLOT_IDX;
    base->tex_handle_a = p->tex_handle_a;
    base->mesh_ofs = p->mesh_ofs;
    base->vtx_flags_a = p->vtx_flags_a;
    base->vtx_flags_b = p->vtx_flags_b;
    base->tex_handle_a = p->tex_handle_a;
    base->tex_handle_b = p->tex_handle_b;

    RE2_FPTR_GET(k_wpn_post_load_init_table[actor->status_flags & WPN_ID_MASK], WpnPostLoadInitFn)(actor);
    if (g_arena_asset_work_buf + WPN_ARENA_EMD_LIMIT < RE2_PTR_ADDR(buf)) {
        u32 c = WPN_ARENA_EMD_LIMIT;
        g_wpn_emd_area_overflow_bytes = (RE2_PTR_ADDR(buf) - c) - g_arena_asset_work_buf;
    }
}

void wpn_init_default_noop(void) {

}

void wpn_init_handgun_mag(Re2Actor *actor) {
    Re2PartsWork *parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
    u8 id = actor->id;
    void *p1028 = &parts[11];
    Re2PartsWork *sub = &parts[16];

    if (id & 1) {
        sub = &parts[20];
    }
    if (id == WPN_CHAR_ID_ADA) {
        sub++;
    }
    RE2_PTR_SET(sub->parent_mtx, void, parts[11].world_mtx);
    sub->flags = 0;
    RE2_PTR_SET(sub->parent_part, void, p1028);
    sub->local_tx = 0;
    sub->local_ty = WPN_MAG_DEFAULT_Y;
    sub->local_tz = 0;
    if ((actor->status_flags & WPN_ID_MASK) == WPN_HANDGUN_LEON) {
        WpnAimFrameParams *g = &g_wpn_aim_frame_params;
        u8 id2;
        g->aim_flags |= WPN_AIM_FLAG_ACTIVE;
        id2 = actor->id;
        if (id2 == WPN_CHAR_ID_ALT_A || id2 == WPN_CHAR_ID_ALT_B) {
            g->aim_flags = 3;
        }
    }
}

void wpn_init_grenade_launcher(Re2Actor *actor) {
    Re2PartsWork *parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
    Re2PartsWork *e = &parts[20];

    e->flags = 1;
    RE2_PTR_SET(e->parent_mtx, void, parts[11].world_mtx);
    RE2_PTR_SET(e->parent_part, void, &parts[11]);
    e->local_tz = 0;
    e->local_tx = WPN_GRENADE_A_OFS_X;
    e->local_ty = WPN_GRENADE_A_OFS_Y;
    e->detach_state = INVALID_IDX_U8;

    e = &parts[21];
    e->flags = 0;
    e->local_tx = WPN_GRENADE_B_OFS_X;
    RE2_PTR_SET(e->parent_mtx, void, parts[11].world_mtx);
    RE2_PTR_SET(e->parent_part, void, &parts[11]);
    e->local_ty = WPN_GRENADE_B_OFS_Y;
    e->local_tz = 0;
}

void wpn_init_bowgun_bolts(Re2Actor *actor) {
    Re2PartsWork *parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
    Re2PartsWork *e;
    void *p1060 = parts[11].world_mtx;
    void *p1028 = &parts[11];

    e = &parts[20];
    e->flags = 0;
    RE2_PTR_SET(e->parent_mtx, void, p1060);
    RE2_PTR_SET(e->parent_part, void, p1028);
    e->local_tx = WPN_BOWGUN_BOLT_X;
    e->local_ty = WPN_BOWGUN_BOLT_Y;
    e->local_tz = 0;
    ((u8 *)&e->col_ofs_x)[0] = INVALID_IDX_U8;
    e[1].flags = 0;
    RE2_PTR_SET(e[1].parent_mtx, void, e->world_mtx);
    RE2_PTR_SET(e[1].parent_part, void, e);
    e[1].local_tx = 0;
    e[1].local_ty = WPN_BOWGUN_TIP_Y;
    e[1].local_tz = 0;

    e = &parts[22];
    RE2_PTR_SET(e->parent_mtx, void, p1060);
    RE2_PTR_SET(e->parent_part, void, p1028);
    e->local_tx = WPN_BOWGUN_BOLT_X;
    e->local_ty = WPN_BOWGUN_BOLT_Y;
    e->local_tz = -WPN_BOWGUN_BOLT_Z_SPREAD;
    ((u8 *)&e->col_ofs_x)[0] = INVALID_IDX_U8;
    RE2_PTR_SET(e[1].parent_mtx, void, e->world_mtx);
    RE2_PTR_SET(e[1].parent_part, void, e);
    e[1].local_tx = 0;
    e[1].local_ty = WPN_BOWGUN_TIP_Y;
    e[1].local_tz = 0;

    e = &parts[24];
    RE2_PTR_SET(e->parent_mtx, void, p1060);
    RE2_PTR_SET(e->parent_part, void, p1028);
    e->local_tx = WPN_BOWGUN_BOLT_X;
    e->local_ty = WPN_BOWGUN_BOLT_Y;
    e->local_tz = WPN_BOWGUN_BOLT_Z_SPREAD;
    ((u8 *)&e->col_ofs_x)[0] = INVALID_IDX_U8;
    RE2_PTR_SET(e[1].parent_mtx, void, e->world_mtx);
    RE2_PTR_SET(e[1].parent_part, void, e);
    e[1].local_tx = 0;
    e[1].local_ty = WPN_BOWGUN_TIP_Y;
    e[1].local_tz = 0;

    e = &parts[26];
    RE2_PTR_SET(e->parent_mtx, void, p1060);
    RE2_PTR_SET(e->parent_part, void, p1028);
    e->local_tx = WPN_BOWGUN_BOLT_X;
    e->local_ty = WPN_BOWGUN_BOLT_Y;
    e->local_tz = 0;
    ((u8 *)&e->col_ofs_x)[0] = INVALID_IDX_U8;
    RE2_PTR_SET(e[1].parent_mtx, void, e->world_mtx);
    RE2_PTR_SET(e[1].parent_part, void, e);
    e[1].local_tx = 0;
    e[1].local_ty = WPN_BOWGUN_TIP_Y;
    e[1].local_tz = 0;

    e = &parts[28];
    RE2_PTR_SET(e->parent_mtx, void, p1060);
    RE2_PTR_SET(e->parent_part, void, p1028);
    e->local_tx = WPN_BOWGUN_BOLT_X;
    e->local_ty = WPN_BOWGUN_BOLT_Y;
    e->local_tz = -WPN_BOWGUN_BOLT_Z_SPREAD;
    ((u8 *)&e->col_ofs_x)[0] = INVALID_IDX_U8;
    RE2_PTR_SET(e[1].parent_mtx, void, e->world_mtx);
    RE2_PTR_SET(e[1].parent_part, void, e);
    e[1].local_tx = 0;
    e[1].local_ty = WPN_BOWGUN_TIP_Y;
    e[1].local_tz = 0;

    e = &parts[30];
    RE2_PTR_SET(e->parent_mtx, void, p1060);
    RE2_PTR_SET(e->parent_part, void, p1028);
    e->local_tx = WPN_BOWGUN_BOLT_X;
    e->local_ty = WPN_BOWGUN_BOLT_Y;
    e->local_tz = WPN_BOWGUN_BOLT_Z_SPREAD;
    ((u8 *)&e->col_ofs_x)[0] = INVALID_IDX_U8;
    RE2_PTR_SET(e[1].parent_mtx, void, e->world_mtx);
    RE2_PTR_SET(e[1].parent_part, void, e);
    e[1].local_tx = 0;
    e[1].local_ty = WPN_BOWGUN_TIP_Y;
    e[1].local_tz = 0;
}

void wpn_init_smg_or_flamethrower(Re2Actor *actor) {
    Re2PartsWork *parts;
    Re2PartsWork *part;
    Re2PartsWork *p1028;

    parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
    part = &parts[16];
    p1028 = &parts[11];
    if (actor->id & 1) {
        part = &parts[20];
    }
    RE2_PTR_SET(part->parent_mtx, void, parts[11].world_mtx);
    part->flags = 0;
    RE2_PTR_SET(part->parent_part, void, p1028);
    part->local_tx = 0;
    part->local_ty = WPN_MAG_DEFAULT_Y;
    part->local_tz = 0;
    if ((actor->status_flags & WPN_ID_MASK) == WPN_FLAMETHROWER) {
        part->local_ty = WPN_FLAME_TANK_Y;
        part->local_tx = WPN_FLAME_TANK_X;
    }
}

void wpn_init_gatling_barrel(Re2Actor *actor) {
    Re2PartsWork *parts;
    Re2PartsWork *base_part;
    Re2PartsWork *part;

    parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
    part = &parts[16];
    *(Mat32 *)parts[16].local_mtx = *(Mat32 *)&k_gte_identity_mtx;
    base_part = &parts[11];
    if (actor->id & 1) {
        part = &parts[20];
        part->local_tx = WPN_GATLING_R_X;
        part->local_ty = WPN_GATLING_R_Y;
        part->local_tz = 0;
    } else {
        part->local_tx = WPN_GATLING_L_X;
        part->local_ty = WPN_GATLING_L_Y;
        part->local_tz = -1;
    }
    part->flags = 1;
    part->organ_weight = 0;
    part->detach_timer = 0;
    part->organ_dir = 0;
    part->detach_state = 0;
    RE2_PTR_SET(part->parent_mtx, void, base_part->world_mtx);
    RE2_PTR_SET(part->parent_part, void, base_part);
    part->rot_x = 0;
    part->rot_y_5a = 0;
    part->rot_z = 0;
}

void wpn_unload_parts(Re2Actor *actor) {
    actor->part_count -= g_wpn_loaded_part_count_u8;
}

void wpn_reset_hit_seq(Re2Actor *actor, WpnAttackTable *atk_tbl) {
    if (((Re2GameState *)g_game_state)->enemy_count != 0) {
        actor->atk_seq_idx = 0;
        actor->atk_seq_timer = RE2_PTR_GET(atk_tbl->seq, WpnAttackSeqStep)->duration;
    }
}

s32 wpn_check_hit_enemies(Re2Actor *actor, u32 hit_param, WpnAttackTable *atk_tbl) {
    Re2GameState *g = (Re2GameState *)g_game_state;
    s32 ray_dst[3];
    s32 saved_pos[3];
    s32 min_y;
    s32 max_y;
    s32 best_hit;
    RE2_PTR_CELL(Re2Actor) *ptr;
    WpnDamageEntry *dmg;
    WpnDamageEntry *best_dmg;
    u32 best_dist;
    u32 best_part;
    s32 saved_136;
    s32 *src_pos;
    Re2Actor *best;
    u32 part;

    best_dist = S32_MAX_VAL;
    best_hit = 0;
    best = NULL;

    if (g->enemy_count == 0) {
        return (s32)RE2_PTR_ADDR(best);
    }

    if (actor->atk_seq_timer == 0) {
        actor->atk_seq_idx++;
        actor->atk_seq_timer = RE2_PTR_GET(atk_tbl->seq, WpnAttackSeqStep)[actor->atk_seq_idx].duration;
    }
    {
        u32 idx = RE2_PTR_GET(atk_tbl->seq, WpnAttackSeqStep)[actor->atk_seq_idx].atk_idx;
        if (idx == INVALID_IDX_U8) {
            actor->atk_seq_timer--;
            return 0;
        }
        if (idx == WPN_ATK_SEQ_LOOP) {
            actor->atk_seq_idx = 0;
            actor->atk_seq_timer = RE2_PTR_GET(atk_tbl->seq, WpnAttackSeqStep)[0].duration;
            idx = RE2_PTR_GET(atk_tbl->seq, WpnAttackSeqStep)[actor->atk_seq_idx].atk_idx;
            if (idx == INVALID_IDX_U8) {
                return 0;
            }
        }
        if (actor->atk_seq_timer == INVALID_IDX_U8) {
            return 0;
        }

        ptr = (RE2_PTR_CELL(Re2Actor) *)g_enemy_ptr_list;
        {
            WpnAttackBoxEntry *atk = &RE2_PTR_GET(atk_tbl->entries, WpnAttackBoxEntry)[idx];
            src_pos = &RE2_PTR_GET(actor->parts, Re2PartsWork)[actor->head_part_idx].world_x.w;
            do {
                Re2Actor *e = RE2_PTR_GET(*ptr, Re2Actor);
                if (!(e->be_flg & 1) || e->invuln_timer != 0) {
                    ptr++;
                    continue;
                }
                if (e->hp < 0) {
                    ptr++;
                    continue;
                }
                {
                    s32 hit;
                    s32 dy;
                    s32 mask;
                    s32 off;
                    s32 row;
                    s32 flag8;
                    s32 step;
                    u32 range;

                    if ((e->status_flags & WPN_EM_UNHITTABLE_MASK) ||
                        (ray_dst[0] = e->col_x,
                         ray_dst[1] = RE2_PTR_GET(e->parts, Re2PartsWork)[e->head_part_idx].world_y.w,
                         ray_dst[2] = e->col_z,
                         sca_raycast_los(src_pos, ray_dst, WPN_LOS_RAY_FLAGS, 1) != 0)) {
                        ptr++;
                        continue;
                    }
                    hit = 0;

                    saved_136 = e->col_size_x;
                    off = saved_136 >> 2;
                    atk->zone0_depth += off;
                    atk->zone1_depth += off;
                    atk->zone2_depth += off;
                    atk->zone0_width += e->ai_dist_val >> 2;

                    saved_pos[0] = e->pos_x.w;
                    saved_pos[2] = e->pos_z.w;
                    e->pos_x.w = e->col_x;
                    e->pos_z.w = e->col_z;
                    *(u16 *)&e->init_param_c &= WPN_HIT_DIR_PRESERVE_MASK;

                    dmg = RE2_PTR_GET(g_wpn_em_dmg_table_ptrs[e->id - EM_ID_ZOMBIE_COP], WpnDamageEntry);
                    dmg += (hit_param >> 16);
                    dy = e->pos_y.w - actor->pos_y.w;
                    mask = ((u32)e->be_flg >> 26) & 7;

                    if (mask != 0) {
                        if (atk->zone0_mask != 0) {
                            step = wpn_get_vertical_hit_band(dmg, atk->zone0_mask, &min_y, &max_y);
                            range = max_y - min_y;
                            if ((u32)(dy - min_y) <= range) {
                                u32 t = atk->zone0_mask & 8;
                                flag8 = (t != 0);
                                row = 6;
                                if (dy >= max_y + step * 2) {
                                    row = 3;
                                }
                                if (dy >= max_y + step) {
                                    row = 0;
                                }
                                if (wpn_test_obb_hit_entity((s32)RE2_PTR_ADDR(actor->world_mtx), (WpnObbTargetPos *)e->world_mtx, (WpnObbBox *)atk->zone0_box) != 0) {
                                    s32 base = flag8 * 9;
                                    s32 k;
                                    u8 v;
                                    k = base + 2;
                                    v = k_wpn_hit_zone_priority_table[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 1;
                                    }
                                    k = base + 1;
                                    v = k_wpn_hit_zone_priority_table[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 1;
                                    }
                                    v = k_wpn_hit_zone_priority_table[row + base];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 1;
                                    }
                                }
                            }
                        }
                        if (atk->zone1_mask != 0) {
                            step = wpn_get_vertical_hit_band(dmg, atk->zone1_mask, &min_y, &max_y);
                            range = max_y - min_y;
                            if ((u32)(dy - min_y) <= range) {
                                u32 t = atk->zone1_mask & 8;
                                flag8 = (t != 0);
                                row = 6;
                                if (dy >= max_y + step * 2) {
                                    row = 3;
                                }
                                if (dy >= max_y + step) {
                                    row = 0;
                                }
                                if (wpn_test_obb_hit_entity((s32)RE2_PTR_ADDR(actor->world_mtx), (WpnObbTargetPos *)e->world_mtx, (WpnObbBox *)atk->zone1_box) != 0) {
                                    s32 base = flag8 * 9;
                                    s32 k;
                                    u8 v;
                                    hit = 0;
                                    k = base + 2;
                                    v = k_wpn_hit_zone_priority_table[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 2;
                                    }
                                    k = base + 1;
                                    v = k_wpn_hit_zone_priority_table[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 2;
                                    }
                                    v = k_wpn_hit_zone_priority_table[row + base];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 2;
                                    }
                                }
                            }
                        }
                        if (atk->zone2_mask != 0) {
                            step = wpn_get_vertical_hit_band(dmg, atk->zone2_mask, &min_y, &max_y);
                            range = max_y - min_y;
                            if ((u32)(dy - min_y) <= range) {
                                u32 t = atk->zone2_mask & 8;
                                flag8 = (t != 0);
                                row = 6;
                                if (dy >= max_y + step * 2) {
                                    row = 3;
                                }
                                if (dy >= max_y + step) {
                                    row = 0;
                                }
                                if (wpn_test_obb_hit_entity((s32)RE2_PTR_ADDR(actor->world_mtx), (WpnObbTargetPos *)e->world_mtx, (WpnObbBox *)atk->zone2_box) != 0) {
                                    s32 base = flag8 * 9;
                                    s32 k;
                                    u8 v;
                                    hit = 0;
                                    k = base + 2;
                                    v = k_wpn_hit_zone_priority_table[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 4;
                                    }
                                    k = base + 1;
                                    v = k_wpn_hit_zone_priority_table[row + k];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 4;
                                    }
                                    v = k_wpn_hit_zone_priority_table[row + base];
                                    if (v & mask) {
                                        part = v >> 1;
                                        hit = part * 8 + 4;
                                    }
                                }
                            }
                        }
                        *(u16 *)&e->init_param_c |= hit;
                        if (hit != 0) {
                            s32 dx = actor->pos_x.w - e->pos_x.w;
                            s32 dz = actor->pos_z.w - e->pos_z.w;
                            u32 dist = gte_sqrt_u32(dx * dx + dz * dz);
                            if (dist < best_dist) {
                                best = e;
                                best_dist = dist;
                                best_hit = hit;
                                best_part = part;
                                best_dmg = dmg;
                            }
                        }
                    }

                    off = saved_136 >> 2;
                    atk->zone0_depth -= off;
                    atk->zone1_depth -= off;
                    atk->zone2_depth -= off;
                    atk->zone0_width -= e->ai_dist_val >> 2;
                    e->pos_x.w = saved_pos[0];
                    ptr++;
                    e->pos_z.w = saved_pos[2];
                }
            } while (ptr != RE2_PTR_GET(g->enemy_list_end, RE2_PTR_CELL(Re2Actor)));
        }
    }

    actor->atk_seq_timer--;
    if (hit_param & WPN_HIT_PARAM_PROBE_ONLY) {
        return (s32)RE2_PTR_ADDR(best);
    }
    if (best != NULL) {
        u32 t = best_hit & 2;
        s32 zone = (t != 0);
        s32 ang;
        s32 old_state;
        if (best_hit & 4) {
            zone = 2;
        }
        old_state = best->routine.s_word;
        best->hp -= (best_dmg->dmg_packed >> (zone * WPN_DMG_FIELD_BITS)) & WPN_DMG_FIELD_MASK;
        best->routine.s_word = RE2_RTN_DAMAGE_0;
        best->saved_state = old_state;
        if (best->hp < 0) {
            best->routine.s_word = RE2_RTN_DEAD_0;
        }
        if (best_part == 0) {
            best->anim_aux_c -= (best_dmg->flinch_packed >> (zone * 3)) & 7;
            if (best->anim_aux_c < 0) {
                best->anim_aux_c = -1;
            }
        }
        if (best_part == 1) {
            best->anim_aux_b -= (best_dmg->flinch_packed >> (zone * 3)) & 7;
            if (best->anim_aux_b < 0) {
                best->anim_aux_b = -1;
            }
        }
        if (best_part == 2) {
            best->anim_slot -= (best_dmg->flinch_packed >> (zone * 3)) & 7;
            if (best->anim_slot < 0) {
                best->anim_slot = -1;
            }
        }
        ang = actor_atan2_xz((s16)actor->pos_x.w, (s16)actor->pos_z.w, (s16)best->pos_x.w, (s16)best->pos_z.w);
        ang -= best->rot_y.s;
        if (((ang + ANGLE_90) & ANGLE_MASK) < ANGLE_180) {
            *(u16 *)&best->init_param_c |= WPN_HIT_DIR_FRONT;
        }
        if (((ang + ANGLE_135) & ANGLE_MASK) < ANGLE_90) {
            *(u16 *)&best->init_param_c |= WPN_HIT_DIR_LEFT;
        }
        if (((ang - ANGLE_45) & ANGLE_MASK) < ANGLE_90) {
            *(u16 *)&best->init_param_c |= WPN_HIT_DIR_RIGHT;
        }
        best->hit_zone = zone * 3 + best_part;
        best->routine.sbytes.routine_1 = (hit_param >> 16) + 1;
        best->invuln_timer &= S8_SIGN_BIT;
        best->invuln_timer |= (best_dmg->flinch_packed >> (zone * 7 + 9)) & BIT_MASK_7;
        return part + 1;
    }
    return INVALID_IDX_U8;
}

enum WpnVerticalHitBand {
    WPN_VBAND_LOW_SUB2  = 0,
    WPN_VBAND_LOW_SUB1  = 1,
    WPN_VBAND_LOW       = 2,
    WPN_VBAND_MID       = 3,
    WPN_VBAND_HIGH      = 4,
    WPN_VBAND_HIGH_ADD1 = 5,
    WPN_VBAND_HIGH_ADD2 = 6
};

s32 wpn_get_vertical_hit_band(WpnDamageEntry *band_entry, u8 band_mask, s32 *out_top, s32 *out_bot) {
    s32 i = 0;
    s32 ret;

    while (!(band_mask & 1)) {
        band_mask >>= 1;
        i++;
    }
    switch (i) {
    case WPN_VBAND_LOW_SUB2:
        ret = (band_entry->low_top - band_entry->low_bot) / 3;
        *out_top = band_entry->low_top - ret * 2;
        *out_bot = band_entry->low_bot - ret * 2;
        break;
    case WPN_VBAND_LOW_SUB1:
        ret = (band_entry->low_top - band_entry->low_bot) / 3;
        *out_top = band_entry->low_top - ret;
        *out_bot = band_entry->low_bot - ret;
        break;
    case WPN_VBAND_LOW:
        ret = (band_entry->low_top - band_entry->low_bot) / 3;
        *out_top = band_entry->low_top;
        *out_bot = band_entry->low_bot;
        break;
    case WPN_VBAND_MID:
        ret = (band_entry->mid_top - band_entry->mid_bot) / 3;
        *out_top = band_entry->mid_top;
        *out_bot = band_entry->mid_bot;
        break;
    case WPN_VBAND_HIGH:
        ret = (band_entry->high_top - band_entry->high_bot) / 3;
        *out_top = band_entry->high_top;
        *out_bot = band_entry->high_bot;
        break;
    case WPN_VBAND_HIGH_ADD1:
        ret = (band_entry->high_top - band_entry->high_bot) / 3;
        *out_top = band_entry->high_top + ret;
        *out_bot = band_entry->high_bot + ret;
        break;
    case WPN_VBAND_HIGH_ADD2:
        ret = (band_entry->high_top - band_entry->high_bot) / 3;
        *out_top = band_entry->high_top + ret * 2;
        *out_bot = band_entry->high_bot + ret * 2;
        break;
    }
    return ret;
}

s32 wpn_test_obb_hit_entity(s32 src_mtx_addr, WpnObbTargetPos *target_pos, WpnObbBox *obb_box) {
    SvecUnion sv0;
    Re2SVec sv1, sv2;
    Re2SVec p0, p1, p2;
    Re2Matrix m0, m1;
    s32 base = src_mtx_addr + 4;
    u32 d;

    m0 = k_gte_identity_mtx;
    m0.t[0] = obb_box->ofs_x;
    m0.t[1] = 0;
    m0.t[2] = -obb_box->ofs_z - obb_box->depth * 4;
    gte_comp_matrix_asm(RE2_PTR(void, base), &m0, &m1);

    p0.vy = 0;
    p0.vx = m1.t[0] >> 2;
    p0.vz = m1.t[2] >> 2;

    sv0.vec.vx = obb_box->width;
    sv0.pair.zp = 0;
    sv0.vec.vy = 0;
    gte_apply_matrix_sv_asm(RE2_PTR(void, base), &sv0.vec, &sv1);

    sv0.vec.vz = (u16)obb_box->depth * 2;
    sv0.pair.xy = 0;
    sv0.vec.pad = 0;
    gte_apply_matrix_sv_asm(RE2_PTR(void, base), &sv0.vec, &sv2);

    p1.vy = 0;
    p2.vy = 0;
    p1.vx = p0.vx + sv1.vx;
    p1.vz = p0.vz + sv1.vz;
    p2.vx = p0.vx + sv2.vx;
    p2.vz = p0.vz + sv2.vz;

    d = (target_pos->mtx.t[0] >> 2) - p0.vx;
    p0.vx = d;
    p0.vy = d >> 16;
    p0.vz = (target_pos->mtx.t[2] >> 2) - p0.vz;

    d = (target_pos->mtx.t[0] >> 2) - p1.vx;
    p1.vx = d;
    p1.vy = d >> 16;
    p1.vz = (target_pos->mtx.t[2] >> 2) - p1.vz;

    d = (target_pos->mtx.t[0] >> 2) - p2.vx;
    p2.vx = d;
    p2.vy = d >> 16;
    p2.vz = (target_pos->mtx.t[2] >> 2) - p2.vz;

    m0.m[0][0] = sv1.vx;
    m0.m[0][1] = 0;
    m0.m[0][2] = sv1.vz;
    m0.m[1][0] = sv2.vx;
    m0.m[1][1] = 0;
    m0.m[1][2] = sv2.vz;

    m1.m[0][0] = p0.vx;
    m1.m[0][1] = p1.vx;
    m1.m[0][2] = p2.vx;
    m1.m[1][0] = 0;
    m1.m[1][1] = 0;
    m1.m[1][2] = 0;
    m1.m[2][0] = p0.vz;
    m1.m[2][1] = p1.vz;
    m1.m[2][2] = p2.vz;

    gte_mul_matrix0_asm(&m0, &m1, &m0);
    if ((m0.m[0][0] & S16_SIGN_BIT) != (m0.m[0][1] & S16_SIGN_BIT)) {
        if ((m0.m[1][0] & S16_SIGN_BIT) != (m0.m[1][2] & S16_SIGN_BIT)) {
            return 1;
        }
    }
    return 0;
}

s32 wpn_test_obb_hit_pos(VECTOR *origin_pos, s16 yaw, VECTOR *target_pos, WpnObbBox *obb_box) {
    Re2SVec tmp;
    Re2SVec u0;
    Re2SVec v0;
    Re2SVec v1;
    Re2SVec v2;
    Re2SVec v3;
    Re2Matrix m1;
    Re2Matrix m3;
    Re2Matrix m2;
    Re2SVec rot;
    s32 d;

    m1 = k_gte_identity_mtx;
    m1.t[0] = obb_box->ofs_x;
    m1.t[1] = 0;
    m1.t[2] = -obb_box->ofs_z - (obb_box->depth << 2);
    rot.vx = 0;
    rot.vy = yaw;
    rot.vz = 0;
    gte_rot_matrix_yxz(&rot, &m2);
    m2.t[0] = origin_pos->x;
    m2.t[1] = 0;
    m2.t[2] = origin_pos->z;
    gte_comp_matrix_asm(&m2, &m1, &m3);

    v1.vy = 0;
    v1.vx = m3.t[0] >> 2;
    v1.vz = m3.t[2] >> 2;

    tmp.vx = obb_box->width;
    tmp.vy = 0;
    tmp.vz = 0;
    tmp.pad = 0;
    gte_apply_matrix_sv_asm(&m2, &tmp, &u0);

    tmp.vx = 0;
    tmp.vy = 0;
    tmp.vz = obb_box->depth << 1;
    tmp.pad = 0;
    gte_apply_matrix_sv_asm(&m2, &tmp, &v0);

    v2.vy = 0;
    v3.vy = 0;
    v2.vx = v1.vx + u0.vx;
    v2.vz = v1.vz + u0.vz;
    v3.vx = v1.vx + v0.vx;
    v3.vz = v1.vz + v0.vz;

    d = (target_pos->x >> 2) - v1.vx;
    v1.vx = d;
    v1.vy = (u32)d >> 16;
    v1.vz = (target_pos->z >> 2) - v1.vz;

    d = (target_pos->x >> 2) - v2.vx;
    v2.vx = d;
    v2.vy = (u32)d >> 16;
    v2.vz = (target_pos->z >> 2) - v2.vz;

    d = (target_pos->x >> 2) - v3.vx;
    v3.vx = d;
    v3.vy = (u32)d >> 16;
    v3.vz = (target_pos->z >> 2) - v3.vz;

    m1.m[0][0] = u0.vx;
    m1.m[0][1] = 0;
    m1.m[0][2] = u0.vz;
    m1.m[1][0] = v0.vx;
    m1.m[1][1] = 0;
    m1.m[1][2] = v0.vz;

    m3.m[0][0] = v1.vx;
    m3.m[0][1] = v2.vx;
    m3.m[0][2] = v3.vx;
    m3.m[1][0] = 0;
    m3.m[1][1] = 0;
    m3.m[1][2] = 0;
    m3.m[2][0] = v1.vz;
    m3.m[2][1] = v2.vz;
    m3.m[2][2] = v3.vz;

    gte_mul_matrix0_asm(&m1, &m3, &m1);

    if ((m1.m[0][0] & S16_SIGN_BIT) != (m1.m[0][1] & S16_SIGN_BIT)) {
        if ((m1.m[1][0] & S16_SIGN_BIT) != (m1.m[1][2] & S16_SIGN_BIT)) {
            return 1;
        }
    }
    return 0;
}

s32 wpn_find_autoaim_target(Re2Actor *actor, u32 max_dist) {
    VECTOR vec;
    RE2_PTR_CELL(Re2Actor) *p;
    Re2Actor *best1;
    Re2Actor *best2;
    u32 min1;
    u32 min2;

    min1 = S32_MAX_VAL;
    best1 = NULL;
    min2 = S32_MAX_VAL;
    best2 = NULL;
    if (((Re2GameState *)g_game_state)->enemy_count == 0) {
        RE2_PTR_SET(actor->target_actor, void, actor);
        return 0;
    }
    if (max_dist != 0) {
        min1 = max_dist;
    }
    p = (RE2_PTR_CELL(Re2Actor) *)g_enemy_ptr_list;
    do {
        Re2Actor *cur = RE2_PTR_GET(*p, Re2Actor);
        if ((cur->be_flg & 1) && !(cur->status_flags & WPN_EM_UNHITTABLE_MASK)) {
            s32 dx = actor->pos_x.w - cur->pos_x.w;
            s32 dz = actor->pos_z.w - cur->pos_z.w;
            u32 dist = gte_sqrt_u32(dx * dx + dz * dz);
            vec.x = cur->col_x;
            vec.y = RE2_PTR_GET(cur->parts, Re2PartsWork)[actor->head_part_idx].world_y.w;
            vec.z = cur->col_z;
            if (cur->hp >= 0) {
                if (sca_raycast_los(&RE2_PTR_GET(actor->parts, Re2PartsWork)[actor->head_part_idx].world_x.w, &vec, WPN_LOS_RAY_FLAGS, 1) == 0) {
                    if (!(cur->status_flags & WPN_EM_LOW_PRIORITY_FLAG)) {
                        if (dist < min1) {
                            min1 = dist;
                            best1 = cur;
                        }
                    } else {
                        if (dist < min2) {
                            min2 = dist;
                            best2 = cur;
                        }
                    }
                }
            }
        }
        do { p++; } while (0);
    } while (p != RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, RE2_PTR_CELL(Re2Actor)));
    if (best1 != NULL) {
        RE2_PTR_SET(actor->target_actor, void, best1);
    } else if (best2 != NULL) {
        RE2_PTR_SET(actor->target_actor, void, best2);
    } else {
        RE2_PTR_SET(actor->target_actor, void, actor);
        return 0;
    }
    return 1;
}

void wpn_update_aim_elevation(Re2Actor *actor, s32 target_y, s16 weapon_id) {
    s32 v;
    actor->be_flg &= WPN_AIM_ELEV_CLEAR_MASK;
    v = k_wpn_aim_elevation_limits[weapon_id - 1][k_wpn_char_height_group_table[actor->id] + 2] + actor->pos_y.w;
    v *= actor->anim_mask_flg;
    v >>= FX_SHIFT;
    if (target_y < v + k_wpn_aim_elevation_limits[weapon_id - 1][0]) {
        actor->be_flg |= WPN_AIM_ELEV_LOW;
    } else if (target_y > v + k_wpn_aim_elevation_limits[weapon_id - 1][1]) {
        actor->be_flg |= WPN_AIM_ELEV_HIGH;
    } else {
        actor->be_flg |= WPN_AIM_ELEV_MID;
    }
}

void wpn_eject_magazine_part(Re2Actor *actor) {
    Re2Matrix mtx;
    Re2SVec sv;
    Re2SVec out;
    u32 t;
    Re2PartsWork *part;
    WpnEjectMotionEntry *tbl;
    u8 *base;
    s16 *svptr;
    u8 char_id;

    t = actor->status_flags & WPN_ID_MASK;
    if (t != 0) {
        t = k_wpn_eject_part_type_table[t - 1];
        if (t != 0) {
            t--;
            part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[k_wpn_eject_part_motion_table[t].part_idx];
            char_id = actor->id;
            if (char_id & 1) {
                part += 4;
            }
            if (char_id == WPN_CHAR_ID_ADA || char_id == WPN_CHAR_ID_EXTRA_ALT) {
                part += 1;
            }
            svptr = &part->rot_x;
            tbl = &k_wpn_eject_part_motion_table[t];
            base = RE2_PTR_GET(actor->parts, u8);
            part->flags |= WPN_EJECT_ACTIVE_FLAGS;
            part->organ_weight = (s8)tbl->init_vel_y;
            part->detach_timer = 1;
            part->organ_dir = 0;
            part->detach_state = tbl->bounce_flags;
            part->rot_x = 0;
            part->rot_y_5a = 0;
            part->rot_z = 0;
            gte_rot_matrix_yxz(svptr, part->local_mtx);
            gte_comp_matrix_asm(base + WPN_BANK_MESH_DATA_OFS, part->local_mtx, part->world_mtx);
            part->scatter_yaw = actor->ground_y;
            sv.vx = 0;
            sv.vy = tbl->yaw_ofs + actor->rot_y.u;
            sv.vz = 0;
            gte_rot_matrix_yxz(&sv, &mtx);
            sv.vx = tbl->horiz_speed;
            sv.vy = 0;
            gte_apply_matrix_sv_asm(&mtx, &sv, &out);
            part->scatter_pitch = out.vx;
            part->scatter_vel_y = out.vz;
        }
    }
}

void wpn_update_ejected_part(Re2Actor *actor) {
    u32 t;
    u8 char_id;
    Re2PartsWork *p;

    t = actor->status_flags & WPN_ID_MASK;
    if (t != 0) {
        t = k_wpn_eject_part_type_table[t - 1];
        if (t != 0) {
            t--;
            char_id = actor->id;
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[k_wpn_eject_part_motion_table[t].part_idx];
            if (char_id & 1) {
                p += 4;
            }
            if (char_id == WPN_CHAR_ID_ADA || char_id == WPN_CHAR_ID_EXTRA_ALT) {
                p += 1;
            }
            if (p->flags & 1) {
                p->organ_weight += WPN_EJECT_GRAVITY;
                p->world_y.w += p->organ_weight;
                if (p->scatter_yaw < p->world_y.w) {
                    if (p->detach_timer != 0) {
                        {
                            s32 c11c;
                            u32 c11e;
                            do {
                                c11c = p->organ_weight;
                                p->world_y.w = p->scatter_yaw;
                                c11e = (u16)p->detach_state;
                            } while (0);
                            p->organ_weight = -(c11c / 2);
                            p->detach_timer--;
                            if (c11e & 2) {
                                if (actor_rand_u8() & 1) {
                                    s32 a = p->scatter_pitch;
                                    s32 c = p->scatter_vel_y;
                                    p->scatter_pitch = -a;
                                    p->scatter_vel_y = -c;
                                }
                            }
                        }
                        sndmgr_queue_sfx_3d(WPN_SFX_SHELL_BOUNCE, &p->world_x.w);
                    } else {
                        p->flags &= ~1;
                    }
                }
                if (p->detach_timer != 0) {
                    if ((u16)p->detach_state & 1) {
                        p->rot_x = ANGLE_22_5;
                        gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
                        gte_mtx_mul_inplace(p->local_mtx, p->world_mtx);
                        p->world_x.w += p->scatter_pitch;
                        p->world_z.w += p->scatter_vel_y;
                    }
                }
                if (p->detach_timer == 0) {
                    p->rot_x = ANGLE_22_5;
                    gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
                    gte_mtx_mul_inplace(p->local_mtx, p->world_mtx);
                    p->world_x.w += p->scatter_pitch;
                    p->world_z.w += p->scatter_vel_y;
                }
            }
        }
    }
}

void wpn_reset_grenade_break_anim(Re2Actor *actor) {
    Re2PartsWork *part;

    part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[20];
    part->organ_weight = 0;
    part->organ_dir = 0;
    part->detach_state = 0;
}

void wpn_update_grenade_break_anim(Re2Actor *actor) {
    Re2PartsWork *parts;
    u16 angle;
    Re2PartsWork *part;

    if (((u32)((actor->status_flags & WPN_ID_MASK) - WPN_GRENADE_EXPL) < 3U) && (parts = RE2_PTR_GET(actor->parts, Re2PartsWork), part = &parts[20], part->detach_state != INVALID_IDX_U8)) {
        angle = k_wpn_grenade_break_angles[part->organ_dir];
        part->rot_z = angle;
        if (angle == WPN_GRENADE_BREAK_END_ANG) {
            part->rot_z = 0U;
            part->detach_state = INVALID_IDX_U8;
            return;
        }
        part->organ_dir = (s8)((u8)part->organ_dir + 1);
        gte_rot_matrix_yxz(&parts[20].rot_x, parts[20].local_mtx);
    }
}

void wpn_trigger_gatling_spin(Re2Actor *actor) {
    Re2PartsWork *part;
    Re2PartsWork *parts;

    parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
    part = &parts[16];
    if (actor->id & 1) {
        part = &parts[20];
    }
    part->organ_dir = 1;
}

void wpn_update_gatling_spin(Re2Actor *actor) {
    Re2PartsWork *parts;
    u16 speed_dec;
    u16 speed_inc;
    s16 *rot_ptr;
    Re2PartsWork *part;

    if ((actor->status_flags & WPN_ID_MASK) == WPN_GATLING_GUN) {
        parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
        part = &parts[16];
        if (actor->id & 1) {
            part = &parts[20];
        }
        if (part->organ_dir == 0) {
            speed_dec = (u16)part->detach_state - WPN_GATLING_SPIN_DECEL;
            part->detach_state = speed_dec;
            if ((s16)speed_dec < 0) {
                part->detach_state = 0U;
                goto apply_spin;
            }
            rot_ptr = &part->rot_x;
        } else {
            speed_inc = (u16)part->detach_state + WPN_GATLING_SPIN_ACCEL;
            part->detach_state = speed_inc;
            rot_ptr = &part->rot_x;
            if ((s16)speed_inc >= WPN_GATLING_SPIN_MAX_PLUS1) {
                part->detach_state = WPN_GATLING_SPIN_MAX_U;
apply_spin:
                rot_ptr = &part->rot_x;
            }
        }
        part->rot_y_5a += (u16)part->detach_state;
        gte_rot_matrix_yxz(rot_ptr, part->local_mtx);
        part->organ_dir = 0;
    }
}

static __inline__ s16 sub_ang(u16 a, s32 b) {
    return (s16)(a - b);
}

void wpn_spawn_water_splash_ring(Re2Actor *actor) {
    WpnSplashPos16 sv;
    Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);

    gte_comp_matrix_asm(actor->root_mtx, p->local_mtx, p->world_mtx);
    sv.vx = p->world_x.u.lo;
    sv.vy = actor->water_y;
    sv.vz = p->world_z.u.lo;
    esp_spawn_basic(((u8)actor_rand_u8() * 4 + WPN_SPLASH_RING_INNER_BASE) | WPN_SPLASH_ESP_FLAG, sub_ang(actor->rot_y.u, (u8)actor_rand_u8() * 4), &k_gte_identity_mtx, &sv);
    esp_spawn_basic(((u8)actor_rand_u8() * 4 + WPN_SPLASH_RING_INNER_BASE) | WPN_SPLASH_ESP_FLAG, sub_ang(actor->rot_y.u, (u8)actor_rand_u8() * 4 - ANGLE_90), &k_gte_identity_mtx, &sv);
    esp_spawn_basic(((u8)actor_rand_u8() * 4 + WPN_SPLASH_RING_OUTER_BASE) | WPN_SPLASH_ESP_FLAG, sub_ang(actor->rot_y.u, (u8)actor_rand_u8() * 4 - ANGLE_180), &k_gte_identity_mtx, &sv);
    esp_spawn_basic(((u8)actor_rand_u8() * 4 + WPN_SPLASH_RING_OUTER_BASE) | WPN_SPLASH_ESP_FLAG, sub_ang(actor->rot_y.u, (u8)actor_rand_u8() * 4 - ANGLE_270), &k_gte_identity_mtx, &sv);
}

void wpn_input_aim_noop(void) {

}

void wpn_dispatch_knife_state(Re2Actor *actor, s32 skel_data, s32 anim_data, s32 key_held) {
    RE2_FPTR_LOAD(&(&k_wpn_knife_state_table)[actor->routine.bytes.routine_2], WpnKnifeStateFn)(actor, skel_data, anim_data, key_held);
}
