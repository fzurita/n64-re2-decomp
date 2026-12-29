/* Merged Pure-C TU: ovl01/game/ovl01_mod_171 (24 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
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
        MATRIX m;
        struct {
            u8 pad[0x14];
            s16 world_x_lo;
        } u;
    } m38;
    s32 rot_xy;
    s16 rot_z;
    u8 pad_0x5E[2];
    s32 tint_color;
    void *parent_mtx;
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
    u8 pad_0[8];
    u8 char_id;
    u8 pad_9[0x19A];
    u8 part_count;
    u8 pad_1A4[6];
    u16 weapon_id;
    u8 pad_1AC[0x70];
    u32 anim_chunk_ptr;
    u32 anim_delta_ptr;
    u8 pad_224[0x10];
    WpnLoadPart *parts;
} WpnLoadActor;
typedef struct {
    u8 pad_0[0x18274];
    WpnLoadPart *wpn_parts_base;
} WpnLoadGameState;
typedef struct {
    u8 pad_0[0x4C];
    void *model_hdr;
    u8 pad_50[0x58];
} WpnTexValidateCtx;
typedef struct {
    s32 header_flags;
    s32 part_count;
    s32 mesh_table_ofs;
} WpnModelHeader;
typedef struct {
    u8 pad0[8];
    u8 char_id;
    u8 pad1[0x1AA - 9];
    u16 weapon_id;
    u8 pad2[0x234 - 0x1AC];
    u8 *parts;
} WpnHandgunActor;
typedef struct {
    u32 flags;
    u8 pad0[0x1C - 4];
    u32 trans_x;
    u32 trans_y;
    u32 trans_z;
    u8 pad1[0x64 - 0x28];
    void *mesh_ptr;
    u8 pad2[0x12C - 0x68];
    void *parent_ptr;
} WpnHandgunMagPart;
typedef struct {
    u8 frame_a;
    u8 frame_b;
    u8 frame_c;
    u8 aim_flags;
} WpnAimFrameParams;
typedef struct {
    s32 status;
    u8 pad4[0x18];
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    u8 pad28[0x3C];
    void *mesh_ptr;
    u8 pad68[0xB6];
    s16 bounce_flags;
    u8 pad120[0xC];
    void *parent_ptr;
    u8 pad130[0x48];
} WpnGrenadePart;
typedef struct {
    u8 pad0[0x1028];
    u8 base_part[0x38];
    u8 mesh_data[0xD00];
    WpnGrenadePart elems[2];
} WpnGrenadeModelBank;
typedef struct {
    u8 pad[0x234];
    WpnGrenadeModelBank *parts;
} WpnGrenadeActor;
typedef struct {
    s32 flags;
    u8 pad04[0x18];
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    u8 pad28[0x10];
    u8 world_mtx[0x2C];
    void *mesh_ptr;
    u8 pad68[0xC4];
    void *parent_ptr;
    u8 bolt_flags;
    u8 pad131[0x47];
    s32 tip_status;
    u8 pad17C[0x18];
    s32 tip_trans_x;
    s32 tip_trans_y;
    s32 tip_trans_z;
    u8 pad1A0[0x3C];
    void *tip_mesh_ptr;
    u8 pad1E0[0xC4];
    void *tip_parent_ptr;
    u8 pad2A8[0x48];
} WpnBowgunBoltPair;
typedef struct {
    u8 pad0[0x1028];
    u8 base_part[0x38];
    u8 mesh_data[0xD00];
    WpnBowgunBoltPair elems[6];
} WpnBowgunModelBank;
typedef struct {
    u8 pad0[0x234];
    WpnBowgunModelBank *parts;
} WpnBowgunActor;
typedef struct {
    s32 m[8];
} Mat32;
typedef struct {
    s32 status;
    u8 reserved_a[4];
    union {
        Mat32 raw;
        struct {
            s32 rot_words[5];
            s32 trans_x;
            s32 trans_y;
            s32 trans_z;
        } mtx;
    } local;
    u8 reserved_b[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 reserved_c[6];
    void *mesh_ptr;
    u8 reserved_d[0xA9];
    s8 spin_phase;
    s8 spin_active;
    u8 reserved_e[9];
    s16 spin_angle;
    s16 spin_speed;
    u8 reserved_f[0xC];
    void *parent_ptr;
} WpnPartState;
typedef struct {
    u8 reserved_a[0x1028];
    u8 base_part[0x38];
    u8 mesh_data[0x720];
    WpnPartState left_part;
    u8 reserved_b[0x4B0];
    WpnPartState right_part;
} WpnModelBank;
typedef struct {
    u8 pad[0x19A76];
    u8 active_enemy_cnt;
} WpnSeqGameState;
typedef struct {
    u8 pad0[0x4C];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} WpnHitPart;
typedef struct {
    u32 flags;
    s32 state;
    u8 enemy_id;
    u8 pad9[7];
    u8 world_mtx[0x18];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0xB8];
    s32 col_pos_x;
    s32 col_pos_y;
    s32 col_pos_z;
    u8 pad12C[0xA];
    u16 col_size_x;
    u8 pad138[0x72];
    u16 weapon_id;
    u8 pad1AC[0x41];
    s8 hit_cnt_high;
    s8 hit_cnt_mid;
    s8 hit_cnt_low;
    u8 pad1F0[2];
    s16 life;
    u8 pad1F4[0x40];
    WpnHitPart *parts;
    u8 pad238[0x25];
    u8 aim_part_idx;
    u8 pad25E[0xE];
    u16 hit_dir_flags;
    s8 hit_zone;
    u8 damage_cnt;
    u8 pad270[0x18];
    u8 atk_seq_timer;
    u8 atk_seq_idx;
    s16 hit_radius_bonus;
    u8 pad28C[0xC];
    s32 saved_state;
} WpnHitActor;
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
    WpnAttackBoxEntry *entries;
    WpnAttackSeqStep *seq;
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
typedef struct {
    u8 pad0[0x1828C];
    WpnHitActor **enemy_list_end;
    u8 pad18290[0x17E6];
    u8 active_enemy_cnt;
} WpnHitGameState;
typedef struct {
    u8 pad_0[0x8];
    s16 high_top;
    s16 high_bot;
    s16 mid_top;
    s16 mid_bot;
    s16 low_top;
    s16 low_bot;
} WpnHeightBandEntry;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef union {
    SVECTOR vec;
    struct {
        s32 xy;
        s32 zp;
    } pair;
} SvecUnion;
typedef struct {
    u8 pad_0[0x18];
    s32 x;
    s32 y;
    s32 z;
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
    s16 x;
    s16 z;
    u16 w;
    s16 d;
} WpnObbPosBox;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} WpnRayVec3;
typedef struct {
    u8 pad0[0x4C];
    s32 world_x;
    s32 world_y;
    u8 pad54[0x124];
} WpnAutoAimPart;
typedef struct WpnAutoAimActor WpnAutoAimActor;
struct WpnAutoAimActor {
    u32 flags;
    u8 pad04[0x24];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0xEC];
    s32 col_pos_x;
    s32 col_pos_y;
    s32 col_pos_z;
    u8 pad12C[0x7E];
    u16 weapon_id;
    u8 pad1AC[0x46];
    s16 life;
    u8 pad1F4[0x40];
    WpnAutoAimPart *parts;
    u8 pad238[0x18];
    WpnAutoAimActor *autoaim_target;
    u8 pad254[9];
    u8 aim_part_idx;
};
typedef struct {
    u8 pad0[0x1828C];
    WpnAutoAimActor **end;
    u8 pad18290[0x17E6];
    u8 active_enemy_cnt;
} WpnAutoAimGameState;
typedef struct {
    u32 flags;
    u8 pad04[4];
    u8 char_id;
    u8 pad09[0x23];
    s32 pos_y;
    u8 pad30[0x24A];
    s16 aim_scale;
} WpnElevationActor;
typedef struct {
    u16 vx;
    u16 pad0;
    u16 vy;
    u16 pad1;
} WpnEjectVelOut;
typedef struct {
    u8 part_idx;
    u8 init_vel_y;
    u8 horiz_speed;
    u8 bounce_flags;
    u16 yaw_ofs;
} WpnEjectMotionEntry;
typedef struct {
    u32 flags;
    u8 pad04[4];
    u8 local_mtx[0x20];
    u16 floor_y;
    u16 vel_x;
    u16 vel_z;
    u8 pad2E[0xA];
    u8 world_mtx[0x20];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[0xB3];
    u8 bounce_cnt;
    u8 anim_step;
    u8 pad113[9];
    s16 vel_y;
    s16 bounce_flags;
    u8 pad120[0x58];
} WpnEjectInitPart;
typedef struct {
    u8 pad0[8];
    u8 char_id;
    u8 pad09[0x5D];
    u16 yaw;
    u8 pad68[0x142];
    u16 weapon_id;
    u8 pad1AC[0x88];
    u8 *parts;
    u8 pad238[0x26];
    u16 floor_y;
} WpnEjectInitActor;
typedef struct {
    u32 flags;
    u8 pad04[4];
    u8 local_mtx[0x20];
    s16 floor_y;
    s16 vel_x;
    s16 vel_z;
    u8 pad2E[0xA];
    u8 world_mtx[0x14];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    s16 rot_x;
    u8 pad5A[0xB7];
    s8 bounce_cnt;
    u8 pad112[10];
    s16 vel_y;
    u16 bounce_flags;
    u8 pad120[0x58];
} WpnEjectUpdatePart;
typedef struct {
    u8 pad0[8];
    u8 char_id;
    u8 pad09[0x1A1];
    u16 weapon_id;
    u8 pad1AC[0x88];
    u8 *parts;
} WpnEjectUpdateActor;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
} WpnSplashPos16;
typedef struct {
    u8 pad0[8];
    u8 local_mtx[0x30];
    u8 world_mtx[0x16];
    u16 world_x_lo;
    u8 pad50[6];
    u16 world_z_lo;
} WpnSplashPart;
typedef struct {
    u8 pad0[0x14];
    u8 world_mtx[0x52];
    u16 yaw;
    u8 pad68[0x140];
    u16 water_y;
    u8 pad1AA[0x8A];
    WpnSplashPart *parts;
} WpnSplashActor;

extern s32 k_tag_weapon;
extern s32 k_tag_wep_tm3;
extern u32 g_arena_asset_work_buf;
extern s16 k_gte_identity_rot3x3[3][3];
extern s32 *k_wpn_model_rom_id_ptrs[];
extern s32 *k_wpn_tex_set_id_ptrs[];
extern u32 *k_wpn_anim_delta_id_ptrs[];
extern u32 *k_wpn_anim_chunk_id_ptrs[];
extern void (*k_wpn_post_load_init_table[])(WpnLoadActor *);
extern u32 g_wpn_emd_area_overflow_bytes;
extern s32 g_wpn_loaded_part_count;
extern WpnAimFrameParams g_wpn_aim_frame_params;
extern u8 g_wpn_loaded_part_count_u8;
extern WpnDamageEntry *g_wpn_em_dmg_table_ptrs[];
extern u8 k_wpn_hit_zone_priority_table[];
extern s16 k_wpn_aim_elevation_limits[][4];
extern s8 k_wpn_char_height_group_table[];
extern u8 k_wpn_eject_part_type_table[];
extern WpnEjectMotionEntry k_wpn_eject_part_motion_table[];
extern u16 k_wpn_grenade_break_angles[];
extern s32 k_wpn_knife_state_table;

extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern u32 rom_load_delta_stream(u16, u32);
extern u32 rom_load_chunk_table(u16, u32);
extern void mdlutil_fixup_model_ptrs(void *);
extern void t64rq_unregister_tex_range(void *, void *, void *);
extern void *t64rq_load_texture_set(void *, s32 *, s32 *, s32, s32);
extern void t64rq_validate_mesh_tex_ids(WpnTexValidateCtx *, s32);
extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern u32 gte_sqrt_u32(s32);
extern void gte_mul_matrix0_asm(MATRIX *, MATRIX *, MATRIX *);
extern void gte_mtx_mul_inplace(void *, void *);
extern void sndmgr_queue_sfx_3d(u32, void *);
extern void esp_spawn_basic(u32, s32, void *, WpnSplashPos16 *);
s32 wpn_get_vertical_hit_band(WpnHeightBandEntry *arg0, u8 arg1, s32 *arg2, s32 *arg3);
s32 wpn_test_obb_hit_entity(s32 arg0, WpnObbTargetPos *arg1, WpnObbBox *arg2);

void wpn_load_model_and_anim(WpnLoadActor *arg0) {
    extern WpnLoadGameState g_game_state;
    extern MATRIX k_gte_identity_mtx;

    WpnTexValidateCtx work;
    s32 spC0;
    s32 spC4;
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
    p = g_game_state.wpn_parts_base;
    flg = arg0->weapon_id;
    base = p;
    buf_start = buf = (u8 *)base + 0x1D60;
    idx = flg & 0xFFF;
    kind = arg0->char_id;
    if (idx >= 0x14) {
        idx = 0;
        arg0->weapon_id = flg & 0xF000;
    }
    buf_alt = (u8 *)base + 0x3D60;
    t64rq_unregister_tex_range(buf, buf_alt, &k_tag_weapon);

    id2 = k_wpn_tex_set_id_ptrs[kind][idx];
    spC0 = 0;
    spC4 = 0;
    if (id2 >= 0) {
        buf = t64rq_load_texture_set(buf, &spC0, &spC4, id2, 0);
    }
    if ((u32)(buf - buf_start) < 0x2000U) {
        buf = buf_alt;
    }

    hdr = (WpnModelHeader *)buf;
    buf += rom_archive_load_entry(k_wpn_model_rom_id_ptrs[kind][idx], buf, 0, &k_tag_wep_tm3);
    buf = (u8 *)(((u32)buf + 7) & ~7);
    mdlutil_fixup_model_ptrs(hdr);
    work.model_hdr = hdr;
    t64rq_validate_mesh_tex_ids(&work, id2);

    n_parts = hdr->part_count;
    model_off = hdr->mesh_table_ofs;
    part_no = arg0->part_count;
    arg0->anim_delta_ptr = (u32)buf;
    arg0->part_count = part_no + n_parts;
    g_wpn_loaded_part_count = n_parts;

    buf = (u8 *)((rom_load_delta_stream((u16)k_wpn_anim_delta_id_ptrs[kind][idx], (u32)buf) + 7) & ~7);
    arg0->anim_chunk_ptr = (u32)buf;
    buf = (u8 *)((rom_load_chunk_table((u16)k_wpn_anim_chunk_id_ptrs[kind][idx], (u32)buf) + 7) & ~7);

    do {
        s16 *dst_row;
        s16 *src_row;

        p->parent_mtx = &k_gte_identity_mtx;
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
        p->tint_color = 0x808080;
        p->rot_xy = 0;
        p->rot_z = 0;
        p->flags = 0;
        p->mesh_ofs = model_off;
        model_off += 0x10;
        p->part_no = part_no;
        part_no++;
        p->m38.u.world_x_lo = 0;
        p->vtx_flags_a = 0;
        p->vtx_flags_b = 0;
        p->tex_handle_a = spC0;
        p->tex_handle_b = spC4;
        p++;
    } while (--n_parts != 0);

    p = base;
    base = arg0->parts + 11;
    base->tex_handle_a = p->tex_handle_a;
    base->mesh_ofs = p->mesh_ofs;
    base->vtx_flags_a = p->vtx_flags_a;
    base->vtx_flags_b = p->vtx_flags_b;
    base->tex_handle_a = p->tex_handle_a;
    base->tex_handle_b = p->tex_handle_b;

    k_wpn_post_load_init_table[arg0->weapon_id & 0xFFF](arg0);
    if (g_arena_asset_work_buf + 0x3B800 < (u32)buf) {
        u32 c = 0x3B800;
        g_wpn_emd_area_overflow_bytes = ((u32)buf - c) - g_arena_asset_work_buf;
    }
}

void wpn_init_default_noop(void) {

}

void wpn_init_handgun_mag(WpnHandgunActor *arg0) {
    u8 *base = arg0->parts;
    u8 id = arg0->char_id;
    void *p1028 = base + 0x1028;
    WpnHandgunMagPart *sub = (WpnHandgunMagPart *)(base + 0x1780);

    if (id & 1) {
        sub = (WpnHandgunMagPart *)(base + 0x1D60);
    }
    if (id == 0xE) {
        sub = (WpnHandgunMagPart *)((u8 *)sub + 0x178);
    }
    sub->mesh_ptr = base + 0x1060;
    sub->flags = 0;
    sub->parent_ptr = p1028;
    sub->trans_x = 0;
    sub->trans_y = 0x96;
    sub->trans_z = 0;
    if ((arg0->weapon_id & 0xFFF) == 2) {
        WpnAimFrameParams *g = &g_wpn_aim_frame_params;
        u8 id2;
        g->aim_flags |= 0x80;
        id2 = arg0->char_id;
        if (id2 == 8 || id2 == 0xA) {
            g->aim_flags = 3;
        }
    }
}

void wpn_init_grenade_launcher(WpnGrenadeActor *arg0) {
    WpnGrenadeModelBank *sub = arg0->parts;
    WpnGrenadePart *e = &sub->elems[0];

    e->status = 1;
    e->mesh_ptr = sub->mesh_data;
    e->parent_ptr = sub->base_part;
    e->trans_z = 0;
    e->trans_x = 0x40;
    e->trans_y = 0x3C0;
    e->bounce_flags = 0xFF;

    e = &sub->elems[1];
    e->status = 0;
    e->trans_x = 0x87;
    e->mesh_ptr = sub->mesh_data;
    e->parent_ptr = sub->base_part;
    e->trans_y = 0x1C3;
    e->trans_z = 0;
}

void wpn_init_bowgun_bolts(WpnBowgunActor *arg0) {
    WpnBowgunModelBank *b = arg0->parts;
    WpnBowgunBoltPair *e;
    void *p1060 = b->mesh_data;
    void *p1028 = b->base_part;

    e = &b->elems[0];
    e->flags = 0;
    e->mesh_ptr = p1060;
    e->parent_ptr = p1028;
    e->trans_x = 200;
    e->trans_y = 912;
    e->trans_z = 0;
    e->bolt_flags = 0xFF;
    e->tip_status = 0;
    e->tip_mesh_ptr = e->world_mtx;
    e->tip_parent_ptr = e;
    e->tip_trans_x = 0;
    e->tip_trans_y = 443;
    e->tip_trans_z = 0;

    e = &b->elems[1];
    e->mesh_ptr = p1060;
    e->parent_ptr = p1028;
    e->trans_x = 200;
    e->trans_y = 912;
    e->trans_z = -200;
    e->bolt_flags = 0xFF;
    e->tip_mesh_ptr = e->world_mtx;
    e->tip_parent_ptr = e;
    e->tip_trans_x = 0;
    e->tip_trans_y = 443;
    e->tip_trans_z = 0;

    e = &b->elems[2];
    e->mesh_ptr = p1060;
    e->parent_ptr = p1028;
    e->trans_x = 200;
    e->trans_y = 912;
    e->trans_z = 200;
    e->bolt_flags = 0xFF;
    e->tip_mesh_ptr = e->world_mtx;
    e->tip_parent_ptr = e;
    e->tip_trans_x = 0;
    e->tip_trans_y = 443;
    e->tip_trans_z = 0;

    e = &b->elems[3];
    e->mesh_ptr = p1060;
    e->parent_ptr = p1028;
    e->trans_x = 200;
    e->trans_y = 912;
    e->trans_z = 0;
    e->bolt_flags = 0xFF;
    e->tip_mesh_ptr = e->world_mtx;
    e->tip_parent_ptr = e;
    e->tip_trans_x = 0;
    e->tip_trans_y = 443;
    e->tip_trans_z = 0;

    e = &b->elems[4];
    e->mesh_ptr = p1060;
    e->parent_ptr = p1028;
    e->trans_x = 200;
    e->trans_y = 912;
    e->trans_z = -200;
    e->bolt_flags = 0xFF;
    e->tip_mesh_ptr = e->world_mtx;
    e->tip_parent_ptr = e;
    e->tip_trans_x = 0;
    e->tip_trans_y = 443;
    e->tip_trans_z = 0;

    e = &b->elems[5];
    e->mesh_ptr = p1060;
    e->parent_ptr = p1028;
    e->trans_x = 200;
    e->trans_y = 912;
    e->trans_z = 200;
    e->bolt_flags = 0xFF;
    e->tip_mesh_ptr = e->world_mtx;
    e->tip_parent_ptr = e;
    e->tip_trans_x = 0;
    e->tip_trans_y = 443;
    e->tip_trans_z = 0;
}

void wpn_init_smg_or_flamethrower(void *arg0) {
    WpnModelBank *bank;
    WpnPartState *part;
    u8 *p1028;

    bank = *(WpnModelBank **)((s8 *)(arg0) + (0x234));
    part = &bank->left_part;
    p1028 = bank->base_part;
    if ((*(u8 *)((s8 *)(arg0) + (8))) & 1) {
        part = &bank->right_part;
    }
    part->mesh_ptr = bank->mesh_data;
    part->status = 0;
    part->parent_ptr = p1028;
    part->local.mtx.trans_x = 0;
    part->local.mtx.trans_y = 0x96;
    part->local.mtx.trans_z = 0;
    if (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF) == 0x10) {
        part->local.mtx.trans_y = 0x190;
        part->local.mtx.trans_x = -0xC8;
    }
}

void wpn_init_gatling_barrel(void *arg0) {
    extern Mat32 k_gte_identity_mtx;

    WpnModelBank *bank;
    u8 *base_part;
    WpnPartState *part;

    bank = *(WpnModelBank **)((s8 *)arg0 + 0x234);
    part = &bank->left_part;
    bank->left_part.local.raw = k_gte_identity_mtx;
    base_part = bank->base_part;
    if ((*(u8 *)((s8 *)arg0 + 8)) & 1) {
        part = &bank->right_part;
        part->local.mtx.trans_x = -0xD6;
        part->local.mtx.trans_y = 0x188;
        part->local.mtx.trans_z = 0;
    } else {
        part->local.mtx.trans_x = -0xC5;
        part->local.mtx.trans_y = 0x18B;
        part->local.mtx.trans_z = -1;
    }
    part->status = 1;
    part->spin_angle = 0;
    part->spin_phase = 0;
    part->spin_active = 0;
    part->spin_speed = 0;
    part->mesh_ptr = base_part + 0x38;
    part->parent_ptr = base_part;
    part->rot_x = 0;
    part->rot_y = 0;
    part->rot_z = 0;
}

void wpn_unload_parts(void *arg0) {
    (*(u8 *)((s8 *)(arg0) + (0x1A3))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x1A3))) - g_wpn_loaded_part_count_u8);
}

void wpn_reset_hit_seq(void *arg0, void *arg1) {
    extern WpnSeqGameState g_game_state;

    if (g_game_state.active_enemy_cnt != 0) {
        (*(s8 *)((s8 *)(arg0) + (0x289))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x288))) = (u8) (*(u8 *)((s8 *)((*(s32 **)((s8 *)(arg1) + (4)))) + (1)));
    }
}

s32 wpn_check_hit_enemies(WpnHitActor *arg0, u32 arg1, WpnAttackTable *arg2) {
    extern s32 sca_raycast_los(s32 *, s32 *, s32, s32);
    extern WpnHitGameState g_game_state;
    extern WpnHitActor *g_enemy_ptr_list[];

    WpnHitGameState *g = &g_game_state;
    s32 sp10[3];
    s32 sp20[3];
    s32 min_y;
    s32 max_y;
    s32 best_hit;
    WpnHitActor **ptr;
    WpnDamageEntry *dmg;
    WpnDamageEntry *best_dmg;
    u32 best_dist;
    u32 best_part;
    s32 saved_136;
    s32 *src_pos;
    WpnHitActor *best;
    u32 part;

    best_dist = 0x7FFFFFFF;
    best_hit = 0;
    best = NULL;

    if (g->active_enemy_cnt == 0) {
        return (s32)best;
    }

    if (arg0->atk_seq_timer == 0) {
        arg0->atk_seq_idx++;
        arg0->atk_seq_timer = arg2->seq[arg0->atk_seq_idx].duration;
    }
    {
        u32 idx = arg2->seq[arg0->atk_seq_idx].atk_idx;
        if (idx == 0xFF) {
            arg0->atk_seq_timer--;
            return 0;
        }
        if (idx == 0xFE) {
            arg0->atk_seq_idx = 0;
            arg0->atk_seq_timer = arg2->seq[0].duration;
            idx = arg2->seq[arg0->atk_seq_idx].atk_idx;
            if (idx == 0xFF) {
                return 0;
            }
        }
        if (arg0->atk_seq_timer == 0xFF) {
            return 0;
        }

        ptr = g_enemy_ptr_list;
        {
            WpnAttackBoxEntry *atk = &arg2->entries[idx];
            src_pos = &arg0->parts[arg0->aim_part_idx].world_x;
            do {
                WpnHitActor *e = *ptr;
                if (!(e->flags & 1) || e->damage_cnt != 0) {
                    ptr++;
                    continue;
                }
                if (e->life < 0) {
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

                    if ((e->weapon_id & 0xC000) ||
                        (sp10[0] = e->col_pos_x,
                         sp10[1] = e->parts[e->aim_part_idx].world_y,
                         sp10[2] = e->col_pos_z,
                         sca_raycast_los(src_pos, sp10, 0x80, 1) != 0)) {
                        ptr++;
                        continue;
                    }
                    hit = 0;

                    saved_136 = e->col_size_x;
                    off = saved_136 >> 2;
                    atk->zone0_depth += off;
                    atk->zone1_depth += off;
                    atk->zone2_depth += off;
                    atk->zone0_width += e->hit_radius_bonus >> 2;

                    sp20[0] = e->pos_x;
                    sp20[2] = e->pos_z;
                    e->pos_x = e->col_pos_x;
                    e->pos_z = e->col_pos_z;
                    e->hit_dir_flags &= 0xFF00;

                    dmg = g_wpn_em_dmg_table_ptrs[e->enemy_id - 0x10];
                    dmg += (arg1 >> 16);
                    dy = e->pos_y - arg0->pos_y;
                    mask = (e->flags >> 26) & 7;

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
                                if (wpn_test_obb_hit_entity(arg0->world_mtx, e->world_mtx, atk->zone0_box) != 0) {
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
                                if (wpn_test_obb_hit_entity(arg0->world_mtx, e->world_mtx, atk->zone1_box) != 0) {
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
                                if (wpn_test_obb_hit_entity(arg0->world_mtx, e->world_mtx, atk->zone2_box) != 0) {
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
                        e->hit_dir_flags |= hit;
                        if (hit != 0) {
                            s32 dx = arg0->pos_x - e->pos_x;
                            s32 dz = arg0->pos_z - e->pos_z;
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
                    atk->zone0_width -= e->hit_radius_bonus >> 2;
                    e->pos_x = sp20[0];
                    ptr++;
                    e->pos_z = sp20[2];
                }
            } while (ptr != g->enemy_list_end);
        }
    }

    arg0->atk_seq_timer--;
    if (arg1 & 0x8000) {
        return (s32)best;
    }
    if (best != NULL) {
        u32 t = best_hit & 2;
        s32 zone = (t != 0);
        s32 ang;
        s32 old_state;
        if (best_hit & 4) {
            zone = 2;
        }
        old_state = best->state;
        best->life -= (best_dmg->dmg_packed >> (zone * 10)) & 0x3FF;
        best->state = 0x02000000;
        best->saved_state = old_state;
        if (best->life < 0) {
            best->state = 0x03000000;
        }
        if (best_part == 0) {
            best->hit_cnt_low -= (best_dmg->flinch_packed >> (zone * 3)) & 7;
            if (best->hit_cnt_low < 0) {
                best->hit_cnt_low = -1;
            }
        }
        if (best_part == 1) {
            best->hit_cnt_mid -= (best_dmg->flinch_packed >> (zone * 3)) & 7;
            if (best->hit_cnt_mid < 0) {
                best->hit_cnt_mid = -1;
            }
        }
        if (best_part == 2) {
            best->hit_cnt_high -= (best_dmg->flinch_packed >> (zone * 3)) & 7;
            if (best->hit_cnt_high < 0) {
                best->hit_cnt_high = -1;
            }
        }
        ang = actor_atan2_xz((s16)arg0->pos_x, (s16)arg0->pos_z, (s16)best->pos_x, (s16)best->pos_z);
        ang -= best->yaw;
        if (((ang + 0x400) & 0xFFF) < 0x800) {
            best->hit_dir_flags |= 0x20;
        }
        if (((ang + 0x600) & 0xFFF) < 0x400) {
            best->hit_dir_flags |= 0x40;
        }
        if (((ang - 0x200) & 0xFFF) < 0x400) {
            best->hit_dir_flags |= 0x80;
        }
        best->hit_zone = zone * 3 + best_part;
        ((s8 *)&best->state)[1] = (arg1 >> 16) + 1;
        best->damage_cnt &= 0x80;
        best->damage_cnt |= (best_dmg->flinch_packed >> (zone * 7 + 9)) & 0x7F;
        return part + 1;
    }
    return 0xFF;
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

s32 wpn_get_vertical_hit_band(WpnHeightBandEntry *arg0, u8 arg1, s32 *arg2, s32 *arg3) {
    s32 i = 0;
    s32 ret;

    while (!(arg1 & 1)) {
        arg1 >>= 1;
        i++;
    }
    switch (i) {
    case WPN_VBAND_LOW_SUB2:
        ret = (arg0->low_top - arg0->low_bot) / 3;
        *arg2 = arg0->low_top - ret * 2;
        *arg3 = arg0->low_bot - ret * 2;
        break;
    case WPN_VBAND_LOW_SUB1:
        ret = (arg0->low_top - arg0->low_bot) / 3;
        *arg2 = arg0->low_top - ret;
        *arg3 = arg0->low_bot - ret;
        break;
    case WPN_VBAND_LOW:
        ret = (arg0->low_top - arg0->low_bot) / 3;
        *arg2 = arg0->low_top;
        *arg3 = arg0->low_bot;
        break;
    case WPN_VBAND_MID:
        ret = (arg0->mid_top - arg0->mid_bot) / 3;
        *arg2 = arg0->mid_top;
        *arg3 = arg0->mid_bot;
        break;
    case WPN_VBAND_HIGH:
        ret = (arg0->high_top - arg0->high_bot) / 3;
        *arg2 = arg0->high_top;
        *arg3 = arg0->high_bot;
        break;
    case WPN_VBAND_HIGH_ADD1:
        ret = (arg0->high_top - arg0->high_bot) / 3;
        *arg2 = arg0->high_top + ret;
        *arg3 = arg0->high_bot + ret;
        break;
    case WPN_VBAND_HIGH_ADD2:
        ret = (arg0->high_top - arg0->high_bot) / 3;
        *arg2 = arg0->high_top + ret * 2;
        *arg3 = arg0->high_bot + ret * 2;
        break;
    }
    return ret;
}

s32 wpn_test_obb_hit_entity(s32 arg0, WpnObbTargetPos *arg1, WpnObbBox *arg2) {
    extern void gte_comp_matrix_asm(s32, MATRIX *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(s32, SVECTOR *, SVECTOR *);
    extern MATRIX k_gte_identity_mtx;

    SvecUnion sv0;
    SVECTOR sv1, sv2;
    SVECTOR p0, p1, p2;
    MATRIX m0, m1;
    s32 base = arg0 + 4;
    u32 d;

    m0 = k_gte_identity_mtx;
    m0.t[0] = arg2->ofs_x;
    m0.t[1] = 0;
    m0.t[2] = -arg2->ofs_z - arg2->depth * 4;
    gte_comp_matrix_asm(base, &m0, &m1);

    p0.vy = 0;
    p0.vx = m1.t[0] >> 2;
    p0.vz = m1.t[2] >> 2;

    sv0.vec.vx = arg2->width;
    sv0.pair.zp = 0;
    sv0.vec.vy = 0;
    gte_apply_matrix_sv_asm(base, &sv0.vec, &sv1);

    sv0.vec.vz = (u16)arg2->depth * 2;
    sv0.pair.xy = 0;
    sv0.vec.pad = 0;
    gte_apply_matrix_sv_asm(base, &sv0.vec, &sv2);

    p1.vy = 0;
    p2.vy = 0;
    p1.vx = p0.vx + sv1.vx;
    p1.vz = p0.vz + sv1.vz;
    p2.vx = p0.vx + sv2.vx;
    p2.vz = p0.vz + sv2.vz;

    d = (arg1->x >> 2) - p0.vx;
    p0.vx = d;
    p0.vy = d >> 16;
    p0.vz = (arg1->z >> 2) - p0.vz;

    d = (arg1->x >> 2) - p1.vx;
    p1.vx = d;
    p1.vy = d >> 16;
    p1.vz = (arg1->z >> 2) - p1.vz;

    d = (arg1->x >> 2) - p2.vx;
    p2.vx = d;
    p2.vy = d >> 16;
    p2.vz = (arg1->z >> 2) - p2.vz;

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
    if ((m0.m[0][0] & 0x8000) != (m0.m[0][1] & 0x8000)) {
        if ((m0.m[1][0] & 0x8000) != (m0.m[1][2] & 0x8000)) {
            return 1;
        }
    }
    return 0;
}

s32 wpn_test_obb_hit_pos(VECTOR *arg0, s16 arg1, VECTOR *arg2, WpnObbPosBox *arg3) {
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
    extern MATRIX k_gte_identity_mtx;

    SVECTOR tmp;
    SVECTOR u0;
    SVECTOR v0;
    SVECTOR v1;
    SVECTOR v2;
    SVECTOR v3;
    MATRIX m1;
    MATRIX m3;
    MATRIX m2;
    SVECTOR rot;
    s32 d;

    m1 = k_gte_identity_mtx;
    m1.t[0] = arg3->x;
    m1.t[1] = 0;
    m1.t[2] = -arg3->z - (arg3->d << 2);
    rot.vx = 0;
    rot.vy = arg1;
    rot.vz = 0;
    gte_rot_matrix_yxz(&rot, &m2);
    m2.t[0] = arg0->x;
    m2.t[1] = 0;
    m2.t[2] = arg0->z;
    gte_comp_matrix_asm(&m2, &m1, &m3);

    v1.vy = 0;
    v1.vx = m3.t[0] >> 2;
    v1.vz = m3.t[2] >> 2;

    tmp.vx = arg3->w;
    tmp.vy = 0;
    tmp.vz = 0;
    tmp.pad = 0;
    gte_apply_matrix_sv_asm(&m2, &tmp, &u0);

    tmp.vx = 0;
    tmp.vy = 0;
    tmp.vz = arg3->d << 1;
    tmp.pad = 0;
    gte_apply_matrix_sv_asm(&m2, &tmp, &v0);

    v2.vy = 0;
    v3.vy = 0;
    v2.vx = v1.vx + u0.vx;
    v2.vz = v1.vz + u0.vz;
    v3.vx = v1.vx + v0.vx;
    v3.vz = v1.vz + v0.vz;

    d = (arg2->x >> 2) - v1.vx;
    v1.vx = d;
    v1.vy = (u32)d >> 16;
    v1.vz = (arg2->z >> 2) - v1.vz;

    d = (arg2->x >> 2) - v2.vx;
    v2.vx = d;
    v2.vy = (u32)d >> 16;
    v2.vz = (arg2->z >> 2) - v2.vz;

    d = (arg2->x >> 2) - v3.vx;
    v3.vx = d;
    v3.vy = (u32)d >> 16;
    v3.vz = (arg2->z >> 2) - v3.vz;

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

    if ((m1.m[0][0] & 0x8000) != (m1.m[0][1] & 0x8000)) {
        if ((m1.m[1][0] & 0x8000) != (m1.m[1][2] & 0x8000)) {
            return 1;
        }
    }
    return 0;
}

s32 wpn_find_autoaim_target(WpnAutoAimActor *arg0, u32 arg1) {
    extern s32 sca_raycast_los(void *, WpnRayVec3 *, s32, s32);
    extern WpnAutoAimGameState g_game_state;
    extern WpnAutoAimActor *g_enemy_ptr_list[];

    WpnRayVec3 vec;
    WpnAutoAimActor **p;
    WpnAutoAimActor *best1;
    WpnAutoAimActor *best2;
    u32 min1;
    u32 min2;

    min1 = 0x7FFFFFFF;
    best1 = NULL;
    min2 = 0x7FFFFFFF;
    best2 = NULL;
    if (g_game_state.active_enemy_cnt == 0) {
        arg0->autoaim_target = arg0;
        return 0;
    }
    if (arg1 != 0) {
        min1 = arg1;
    }
    p = g_enemy_ptr_list;
    do {
        WpnAutoAimActor *cur = *p;
        if ((cur->flags & 1) && !(cur->weapon_id & 0xC000)) {
            s32 dx = arg0->x - cur->x;
            s32 dz = arg0->z - cur->z;
            u32 dist = gte_sqrt_u32(dx * dx + dz * dz);
            vec.vx = cur->col_pos_x;
            vec.vy = cur->parts[arg0->aim_part_idx].world_y;
            vec.vz = cur->col_pos_z;
            if (cur->life >= 0) {
                if (sca_raycast_los(&arg0->parts[arg0->aim_part_idx].world_x, &vec, 0x80, 1) == 0) {
                    if (!(cur->weapon_id & 0x2000)) {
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
    } while (p != g_game_state.end);
    if (best1 != NULL) {
        arg0->autoaim_target = best1;
    } else if (best2 != NULL) {
        arg0->autoaim_target = best2;
    } else {
        arg0->autoaim_target = arg0;
        return 0;
    }
    return 1;
}

void wpn_update_aim_elevation(WpnElevationActor *arg0, s32 arg1, s16 arg2) {
    s32 v;
    arg0->flags &= 0x1FFFFFFF;
    v = k_wpn_aim_elevation_limits[arg2 - 1][k_wpn_char_height_group_table[arg0->char_id] + 2] + arg0->pos_y;
    v *= arg0->aim_scale;
    v >>= 12;
    if (arg1 < v + k_wpn_aim_elevation_limits[arg2 - 1][0]) {
        arg0->flags |= 0x80000000;
    } else if (arg1 > v + k_wpn_aim_elevation_limits[arg2 - 1][1]) {
        arg0->flags |= 0x20000000;
    } else {
        arg0->flags |= 0x40000000;
    }
}

void wpn_eject_magazine_part(WpnEjectInitActor *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern void gte_comp_matrix_asm(void *, void *, void *);
    extern void gte_apply_matrix_sv_asm(void *, void *, void *);

    MATRIX mtx;
    SVECTOR sv;
    WpnEjectVelOut out;
    u32 t;
    WpnEjectInitPart *part;
    WpnEjectMotionEntry *tbl;
    u8 *base;
    s16 *svptr;
    u8 char_id;

    t = arg0->weapon_id & 0xFFF;
    if (t != 0) {
        t = k_wpn_eject_part_type_table[t - 1];
        if (t != 0) {
            t--;
            part = (WpnEjectInitPart *)(arg0->parts + k_wpn_eject_part_motion_table[t].part_idx * 0x178);
            char_id = arg0->char_id;
            if (char_id & 1) {
                part += 4;
            }
            if (char_id == 14 || char_id == 65) {
                part += 1;
            }
            svptr = &part->rot_x;
            tbl = &k_wpn_eject_part_motion_table[t];
            base = arg0->parts;
            part->flags |= 0x41;
            part->vel_y = (s8)tbl->init_vel_y;
            part->bounce_cnt = 1;
            part->anim_step = 0;
            part->bounce_flags = tbl->bounce_flags;
            part->rot_x = 0;
            part->rot_y = 0;
            part->rot_z = 0;
            gte_rot_matrix_yxz(svptr, part->local_mtx);
            gte_comp_matrix_asm(base + 0x1060, part->local_mtx, part->world_mtx);
            part->floor_y = arg0->floor_y;
            sv.vx = 0;
            sv.vy = tbl->yaw_ofs + arg0->yaw;
            sv.vz = 0;
            gte_rot_matrix_yxz(&sv, &mtx);
            sv.vx = tbl->horiz_speed;
            sv.vy = 0;
            gte_apply_matrix_sv_asm(&mtx, &sv, &out);
            part->vel_x = out.vx;
            part->vel_z = out.vy;
        }
    }
}

void wpn_update_ejected_part(WpnEjectUpdateActor *arg0) {
    extern u32 actor_rand_u8(void);
    extern void gte_rot_matrix_yxz(void *, void *);

    u32 t;
    u8 char_id;
    WpnEjectUpdatePart *p;

    t = arg0->weapon_id & 0xFFF;
    if (t != 0) {
        t = k_wpn_eject_part_type_table[t - 1];
        if (t != 0) {
            t--;
            char_id = arg0->char_id;
            p = (WpnEjectUpdatePart *)(arg0->parts + k_wpn_eject_part_motion_table[t].part_idx * 0x178);
            if (char_id & 1) {
                p += 4;
            }
            if (char_id == 14 || char_id == 65) {
                p += 1;
            }
            if (p->flags & 1) {
                p->vel_y += 20;
                p->world_y += p->vel_y;
                if (p->floor_y < p->world_y) {
                    if (p->bounce_cnt != 0) {
                        {
                            s32 c11c;
                            u32 c11e;
                            do {
                                c11c = p->vel_y;
                                p->world_y = p->floor_y;
                                c11e = p->bounce_flags;
                            } while (0);
                            p->vel_y = -(c11c / 2);
                            p->bounce_cnt--;
                            if (c11e & 2) {
                                if (actor_rand_u8() & 1) {
                                    s32 a = p->vel_x;
                                    s32 c = p->vel_z;
                                    p->vel_x = -a;
                                    p->vel_z = -c;
                                }
                            }
                        }
                        sndmgr_queue_sfx_3d(0x010E0001, &p->world_x);
                    } else {
                        p->flags &= ~1;
                    }
                }
                if (p->bounce_cnt != 0) {
                    if (p->bounce_flags & 1) {
                        p->rot_x = 0x100;
                        gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
                        gte_mtx_mul_inplace(p->local_mtx, p->world_mtx);
                        p->world_x += p->vel_x;
                        p->world_z += p->vel_z;
                    }
                }
                if (p->bounce_cnt == 0) {
                    p->rot_x = 0x100;
                    gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
                    gte_mtx_mul_inplace(p->local_mtx, p->world_mtx);
                    p->world_x += p->vel_x;
                    p->world_z += p->vel_z;
                }
            }
        }
    }
}

void wpn_reset_grenade_break_anim(void *arg0) {
    void *temp_v0;

    temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1D60;
    (*(s16 *)((s8 *)(temp_v0) + (0x11C))) = 0;
    (*(s8 *)((s8 *)(temp_v0) + (0x112))) = 0;
    (*(s16 *)((s8 *)(temp_v0) + (0x11E))) = 0;
}

void wpn_update_grenade_break_anim(void *arg0) {
    extern s32 gte_rot_matrix_yxz();

    s32 temp_a1;
    u16 temp_v0;
    void *temp_a0;

    if (((u32) (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF) - 9) < 3U) && (temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))), temp_a0 = (void *)(temp_a1 + 0x1D60), ((*(s16 *)((s8 *)(temp_a0) + (0x11E))) != 0xFF))) {
        temp_v0 = k_wpn_grenade_break_angles[(*(s8 *)((s8 *)(temp_a0) + (0x112)))];
        (*(u16 *)((s8 *)(temp_a0) + (0x5C))) = temp_v0;
        if (temp_v0 == 0x8000) {
            (*(u16 *)((s8 *)(temp_a0) + (0x5C))) = 0U;
            (*(s16 *)((s8 *)(temp_a0) + (0x11E))) = 0xFF;
            return;
        }
        (*(s8 *)((s8 *)(temp_a0) + (0x112))) = (s8) ((u8) (*(s8 *)((s8 *)(temp_a0) + (0x112))) + 1);
        gte_rot_matrix_yxz(temp_a1 + 0x1DB8, temp_a1 + 0x1D68, 0xFF);
    }
}

void wpn_trigger_gatling_spin(void *arg0) {
    void *var_v1;
    s32 temp_a1;

    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    var_v1 = temp_a1 + 0x1780;
    if ((*(u8 *)((s8 *)(arg0) + (8))) & 1) {
        var_v1 = temp_a1 + 0x1D60;
    }
    (*(s8 *)((s8 *)(var_v1) + (0x112))) = 1;
}

void wpn_update_gatling_spin(void *arg0) {
    extern s32 gte_rot_matrix_yxz();

    s32 temp_v1;
    u16 temp_v0;
    u16 temp_v0_2;
    void *var_a0;
    void *var_s0;

    if (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF) == 0x12) {
        temp_v1 = (*(s32 *)((s8 *)(arg0) + (0x234)));
        var_s0 = temp_v1 + 0x1780;
        if ((*(u8 *)((s8 *)(arg0) + (8))) & 1) {
            var_s0 = temp_v1 + 0x1D60;
        }
        if ((*(s8 *)((s8 *)(var_s0) + (0x112))) == 0) {
            temp_v0 = (*(u16 *)((s8 *)(var_s0) + (0x11E))) - 8;
            (*(u16 *)((s8 *)(var_s0) + (0x11E))) = temp_v0;
            if ((s16)temp_v0 < 0) {
                (*(u16 *)((s8 *)(var_s0) + (0x11E))) = 0U;
                goto apply_spin;
            }
            var_a0 = (unsigned char *)(var_s0) + 0x58;
        } else {
            temp_v0_2 = (*(u16 *)((s8 *)(var_s0) + (0x11E))) + 0x20;
            (*(u16 *)((s8 *)(var_s0) + (0x11E))) = temp_v0_2;
            var_a0 = (unsigned char *)(var_s0) + 0x58;
            if ((s16) temp_v0_2 >= 0x201) {
                (*(u16 *)((s8 *)(var_s0) + (0x11E))) = 0x200U;
apply_spin:
                var_a0 = (unsigned char *)(var_s0) + 0x58;
            }
        }
        (*(u16 *)((s8 *)(var_s0) + (0x5A))) = (u16) ((*(u16 *)((s8 *)(var_s0) + (0x5A))) + (*(u16 *)((s8 *)(var_s0) + (0x11E))));
        gte_rot_matrix_yxz(var_a0, (unsigned char *)(var_s0) + 8);
        (*(s8 *)((s8 *)(var_s0) + (0x112))) = 0;
    }
}

static __inline__ s16 sub_ang(u16 a, s32 b) {
    return (s16)(a - b);
}

void wpn_spawn_water_splash_ring(WpnSplashActor *arg0) {
    extern u8 actor_rand_u8(void);
    extern void gte_comp_matrix_asm(void *, void *, void *);
    extern s32 k_gte_identity_mtx;

    WpnSplashPos16 sv;
    WpnSplashPart *p = arg0->parts;

    gte_comp_matrix_asm(arg0->world_mtx, p->local_mtx, p->world_mtx);
    sv.vx = p->world_x_lo;
    sv.vy = arg0->water_y;
    sv.vz = p->world_z_lo;
    esp_spawn_basic((actor_rand_u8() * 4 + 0x818) | 0x1A000000, sub_ang(arg0->yaw, actor_rand_u8() * 4), &k_gte_identity_mtx, &sv);
    esp_spawn_basic((actor_rand_u8() * 4 + 0x818) | 0x1A000000, sub_ang(arg0->yaw, actor_rand_u8() * 4 - 0x400), &k_gte_identity_mtx, &sv);
    esp_spawn_basic((actor_rand_u8() * 4 + 0xC00) | 0x1A000000, sub_ang(arg0->yaw, actor_rand_u8() * 4 - 0x800), &k_gte_identity_mtx, &sv);
    esp_spawn_basic((actor_rand_u8() * 4 + 0xC00) | 0x1A000000, sub_ang(arg0->yaw, actor_rand_u8() * 4 - 0xC00), &k_gte_identity_mtx, &sv);
}

void wpn_input_aim_noop(void) {

}

void wpn_dispatch_knife_state(void *arg0) {
    ((s32 (*)()) (&k_wpn_knife_state_table)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}
