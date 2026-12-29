/* game/weapons/wpn_combat.c (24 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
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
    F5_PTR_CELL(void) parent_mtx;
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
    F5_PTR_CELL(WpnLoadPart) parts;
} WpnLoadActor;
typedef struct {
    u8 pad_0[0x18274];
    F5_PTR_CELL(WpnLoadPart) wpn_parts_base;
} WpnLoadGameState;
typedef struct {
    u8 pad_0[0x4C];
    F5_PTR_CELL(void) model_hdr;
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
    F5_PTR_CELL(u8) parts;
} WpnHandgunActor;
typedef struct {
    u32 flags;
    u8 pad0[0x1C - 4];
    u32 trans_x;
    u32 trans_y;
    u32 trans_z;
    u8 pad1[0x64 - 0x28];
    F5_PTR_CELL(void) mesh_ptr;
    u8 pad2[0x12C - 0x68];
    F5_PTR_CELL(void) parent_ptr;
    u8 pad3[0x48];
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
    F5_PTR_CELL(void) mesh_ptr;
    u8 pad68[0xB6];
    s16 bounce_flags;
    u8 pad120[0xC];
    F5_PTR_CELL(void) parent_ptr;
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
    F5_PTR_CELL(WpnGrenadeModelBank) parts;
} WpnGrenadeActor;
typedef struct {
    s32 flags;
    u8 pad04[0x18];
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    u8 pad28[0x10];
    u8 world_mtx[0x2C];
    F5_PTR_CELL(void) mesh_ptr;
    u8 pad68[0xC4];
    F5_PTR_CELL(void) parent_ptr;
    u8 bolt_flags;
    u8 pad131[0x47];
    s32 tip_status;
    u8 pad17C[0x18];
    s32 tip_trans_x;
    s32 tip_trans_y;
    s32 tip_trans_z;
    u8 pad1A0[0x3C];
    F5_PTR_CELL(void) tip_mesh_ptr;
    u8 pad1E0[0xC4];
    F5_PTR_CELL(void) tip_parent_ptr;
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
    F5_PTR_CELL(WpnBowgunModelBank) parts;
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
    u16 rot_y;
    u16 rot_z;
    u8 reserved_c[6];
    F5_PTR_CELL(void) mesh_ptr;
    u8 reserved_d[0xA9];
    s8 spin_phase;
    s8 spin_active;
    u8 reserved_e[9];
    s16 spin_angle;
    union {
        s16 s;
        u16 u;
    } spin_speed;
    u8 reserved_f[0xC];
    F5_PTR_CELL(void) parent_ptr;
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
    u8 pad0[8];
    u8 char_id;
    u8 pad09[0x1A1];
    u16 weapon_id;
    u8 pad1AC[0x88];
    F5_PTR_CELL(WpnModelBank) parts;
} WpnBankActor;
typedef struct {
    WpnLoadPart parts[20];
    u8 tex_buf[0x2000];
    u8 model_buf[1];
} WpnLoadArena;
typedef struct {
    u8 pad0[6];
    u8 knife_state;
} WpnKnifeActor;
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
    F5_PTR_CELL(WpnHitPart) parts;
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
    F5_PTR_CELL(WpnAttackBoxEntry) entries;
    F5_PTR_CELL(WpnAttackSeqStep) seq;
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
    F5_PTR_CELL(F5_PTR_CELL(WpnHitActor)) enemy_list_end;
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
    F5_PTR_CELL(WpnAutoAimPart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(WpnAutoAimActor) autoaim_target;
    u8 pad254[9];
    u8 aim_part_idx;
};
typedef struct {
    u8 pad0[0x1828C];
    F5_PTR_CELL(F5_PTR_CELL(WpnAutoAimActor)) end;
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
    F5_PTR_CELL(u8) parts;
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
    F5_PTR_CELL(u8) parts;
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
    F5_PTR_CELL(WpnSplashPart) parts;
} WpnSplashActor;

typedef s32 (*WpnKnifeStateFn)();

extern s32 k_tag_weapon;
extern s32 k_tag_wep_tm3;
extern u32 g_arena_asset_work_buf;
extern s16 k_gte_identity_rot3x3[3][3];
extern MATRIX k_gte_identity_mtx;
extern u8 g_game_state[];
extern F5_PTR_CELL(void) g_enemy_ptr_list[];
extern F5_PTR_CELL(s32) k_wpn_model_rom_id_ptrs[];
extern F5_PTR_CELL(s32) k_wpn_tex_set_id_ptrs[];
extern F5_PTR_CELL(u32) k_wpn_anim_delta_id_ptrs[];
extern F5_PTR_CELL(u32) k_wpn_anim_chunk_id_ptrs[];
typedef void (*WpnPostLoadInitFn)(WpnLoadActor *);
extern F5_FPTR_CELL(WpnPostLoadInitFn) k_wpn_post_load_init_table[];
extern u32 g_wpn_emd_area_overflow_bytes;
extern s32 g_wpn_loaded_part_count;
extern WpnAimFrameParams g_wpn_aim_frame_params;
extern u8 g_wpn_loaded_part_count_u8;
extern F5_PTR_CELL(WpnDamageEntry) g_wpn_em_dmg_table_ptrs[];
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
extern void gte_mul_matrix0_asm(MATRIX *, MATRIX *, MATRIX *);
extern MATRIX *gte_mtx_mul_inplace(void *, void *);
extern void sndmgr_queue_sfx_3d(u32, void *);
extern s32 esp_spawn_basic(u32, s32, void *, WpnSplashPos16 *);
extern s32 sca_raycast_los(void *, void *, s32, s32);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern u32 actor_rand_u8(void);
s32 wpn_get_vertical_hit_band(WpnHeightBandEntry *band_entry, u8 band_mask, s32 *out_top, s32 *out_bot);
s32 wpn_test_obb_hit_entity(s32 src_mtx_addr, WpnObbTargetPos *target_pos, WpnObbBox *obb_box);

void wpn_load_model_and_anim(WpnLoadActor *actor) {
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
    p = F5_PTR_GET(((WpnLoadGameState *)g_game_state)->wpn_parts_base, WpnLoadPart);
    flg = actor->weapon_id;
    base = p;
    buf_start = buf = ((WpnLoadArena *)base)->tex_buf;
    idx = flg & WPN_ID_MASK;
    kind = actor->char_id;
    if (idx >= WPN_MAX_ID_COUNT) {
        idx = 0;
        actor->weapon_id = flg & WPN_FLAGS_MASK;
    }
    buf_alt = ((WpnLoadArena *)base)->model_buf;
    t64rq_unregister_tex_range(buf, buf_alt, &k_tag_weapon);

    id2 = F5_PTR_GET(k_wpn_tex_set_id_ptrs[kind], s32)[idx];
    tex_handle_a = 0;
    tex_handle_b = 0;
    if (id2 >= 0) {
        buf = t64rq_load_texture_set(buf, &tex_handle_a, &tex_handle_b, id2, NULL);
    }
    if ((u32)(buf - buf_start) < WPN_TEX_BUF_SIZE_U) {
        buf = buf_alt;
    }

    hdr = (WpnModelHeader *)buf;
    buf += rom_archive_load_entry(F5_PTR_GET(k_wpn_model_rom_id_ptrs[kind], s32)[idx], buf, 0, &k_tag_wep_tm3);
    buf = F5_PTR(u8, (F5_PTR_ADDR(buf) + 7) & ~7);
    mdlutil_fixup_model_ptrs(hdr);
    F5_PTR_SET(work.model_hdr, void, hdr);
    t64rq_validate_mesh_tex_ids(&work, id2);

    n_parts = hdr->part_count;
    model_off = hdr->mesh_table_ofs;
    part_no = actor->part_count;
    actor->anim_delta_ptr = F5_PTR_ADDR(buf);
    actor->part_count = part_no + n_parts;
    g_wpn_loaded_part_count = n_parts;

    buf = F5_PTR(u8, (F5_PTR_ADDR(rom_load_delta_stream((u16)F5_PTR_GET(k_wpn_anim_delta_id_ptrs[kind], u32)[idx], buf)) + 7) & ~7);
    actor->anim_chunk_ptr = F5_PTR_ADDR(buf);
    buf = F5_PTR(u8, (F5_PTR_ADDR(rom_load_chunk_table((u16)F5_PTR_GET(k_wpn_anim_chunk_id_ptrs[kind], u32)[idx], buf)) + 7) & ~7);

    do {
        s16 *dst_row;
        s16 *src_row;

        F5_PTR_SET(p->parent_mtx, void, &k_gte_identity_mtx);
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
    base = F5_PTR_GET(actor->parts, WpnLoadPart) + WPN_PART_WEAPON_SLOT_IDX;
    base->tex_handle_a = p->tex_handle_a;
    base->mesh_ofs = p->mesh_ofs;
    base->vtx_flags_a = p->vtx_flags_a;
    base->vtx_flags_b = p->vtx_flags_b;
    base->tex_handle_a = p->tex_handle_a;
    base->tex_handle_b = p->tex_handle_b;

    F5_FPTR_GET(k_wpn_post_load_init_table[actor->weapon_id & WPN_ID_MASK], WpnPostLoadInitFn)(actor);
    if (g_arena_asset_work_buf + WPN_ARENA_EMD_LIMIT < F5_PTR_ADDR(buf)) {
        u32 c = WPN_ARENA_EMD_LIMIT;
        g_wpn_emd_area_overflow_bytes = (F5_PTR_ADDR(buf) - c) - g_arena_asset_work_buf;
    }
}

void wpn_init_default_noop(void) {

}

void wpn_init_handgun_mag(WpnHandgunActor *actor) {
    u8 *base = F5_PTR_GET(actor->parts, u8);
    u8 id = actor->char_id;
    void *p1028 = base + WPN_BANK_BASE_PART_OFS;
    WpnHandgunMagPart *sub = (WpnHandgunMagPart *)(base + WPN_BANK_LEFT_MAG_OFS);

    if (id & 1) {
        sub = (WpnHandgunMagPart *)(base + WPN_BANK_RIGHT_MAG_OFS);
    }
    if (id == WPN_CHAR_ID_ADA) {
        sub++;
    }
    F5_PTR_SET(sub->mesh_ptr, void, base + WPN_BANK_MESH_DATA_OFS);
    sub->flags = 0;
    F5_PTR_SET(sub->parent_ptr, void, p1028);
    sub->trans_x = 0;
    sub->trans_y = WPN_MAG_DEFAULT_Y;
    sub->trans_z = 0;
    if ((actor->weapon_id & WPN_ID_MASK) == WPN_HANDGUN_LEON) {
        WpnAimFrameParams *g = &g_wpn_aim_frame_params;
        u8 id2;
        g->aim_flags |= WPN_AIM_FLAG_ACTIVE;
        id2 = actor->char_id;
        if (id2 == WPN_CHAR_ID_ALT_A || id2 == WPN_CHAR_ID_ALT_B) {
            g->aim_flags = 3;
        }
    }
}

void wpn_init_grenade_launcher(WpnGrenadeActor *actor) {
    WpnGrenadeModelBank *sub = F5_PTR_GET(actor->parts, WpnGrenadeModelBank);
    WpnGrenadePart *e = &sub->elems[0];

    e->status = 1;
    F5_PTR_SET(e->mesh_ptr, void, sub->mesh_data);
    F5_PTR_SET(e->parent_ptr, void, sub->base_part);
    e->trans_z = 0;
    e->trans_x = WPN_GRENADE_A_OFS_X;
    e->trans_y = WPN_GRENADE_A_OFS_Y;
    e->bounce_flags = INVALID_IDX_U8;

    e = &sub->elems[1];
    e->status = 0;
    e->trans_x = WPN_GRENADE_B_OFS_X;
    F5_PTR_SET(e->mesh_ptr, void, sub->mesh_data);
    F5_PTR_SET(e->parent_ptr, void, sub->base_part);
    e->trans_y = WPN_GRENADE_B_OFS_Y;
    e->trans_z = 0;
}

void wpn_init_bowgun_bolts(WpnBowgunActor *actor) {
    WpnBowgunModelBank *b = F5_PTR_GET(actor->parts, WpnBowgunModelBank);
    WpnBowgunBoltPair *e;
    void *p1060 = b->mesh_data;
    void *p1028 = b->base_part;

    e = &b->elems[0];
    e->flags = 0;
    F5_PTR_SET(e->mesh_ptr, void, p1060);
    F5_PTR_SET(e->parent_ptr, void, p1028);
    e->trans_x = WPN_BOWGUN_BOLT_X;
    e->trans_y = WPN_BOWGUN_BOLT_Y;
    e->trans_z = 0;
    e->bolt_flags = INVALID_IDX_U8;
    e->tip_status = 0;
    F5_PTR_SET(e->tip_mesh_ptr, void, e->world_mtx);
    F5_PTR_SET(e->tip_parent_ptr, void, e);
    e->tip_trans_x = 0;
    e->tip_trans_y = WPN_BOWGUN_TIP_Y;
    e->tip_trans_z = 0;

    e = &b->elems[1];
    F5_PTR_SET(e->mesh_ptr, void, p1060);
    F5_PTR_SET(e->parent_ptr, void, p1028);
    e->trans_x = WPN_BOWGUN_BOLT_X;
    e->trans_y = WPN_BOWGUN_BOLT_Y;
    e->trans_z = -WPN_BOWGUN_BOLT_Z_SPREAD;
    e->bolt_flags = INVALID_IDX_U8;
    F5_PTR_SET(e->tip_mesh_ptr, void, e->world_mtx);
    F5_PTR_SET(e->tip_parent_ptr, void, e);
    e->tip_trans_x = 0;
    e->tip_trans_y = WPN_BOWGUN_TIP_Y;
    e->tip_trans_z = 0;

    e = &b->elems[2];
    F5_PTR_SET(e->mesh_ptr, void, p1060);
    F5_PTR_SET(e->parent_ptr, void, p1028);
    e->trans_x = WPN_BOWGUN_BOLT_X;
    e->trans_y = WPN_BOWGUN_BOLT_Y;
    e->trans_z = WPN_BOWGUN_BOLT_Z_SPREAD;
    e->bolt_flags = INVALID_IDX_U8;
    F5_PTR_SET(e->tip_mesh_ptr, void, e->world_mtx);
    F5_PTR_SET(e->tip_parent_ptr, void, e);
    e->tip_trans_x = 0;
    e->tip_trans_y = WPN_BOWGUN_TIP_Y;
    e->tip_trans_z = 0;

    e = &b->elems[3];
    F5_PTR_SET(e->mesh_ptr, void, p1060);
    F5_PTR_SET(e->parent_ptr, void, p1028);
    e->trans_x = WPN_BOWGUN_BOLT_X;
    e->trans_y = WPN_BOWGUN_BOLT_Y;
    e->trans_z = 0;
    e->bolt_flags = INVALID_IDX_U8;
    F5_PTR_SET(e->tip_mesh_ptr, void, e->world_mtx);
    F5_PTR_SET(e->tip_parent_ptr, void, e);
    e->tip_trans_x = 0;
    e->tip_trans_y = WPN_BOWGUN_TIP_Y;
    e->tip_trans_z = 0;

    e = &b->elems[4];
    F5_PTR_SET(e->mesh_ptr, void, p1060);
    F5_PTR_SET(e->parent_ptr, void, p1028);
    e->trans_x = WPN_BOWGUN_BOLT_X;
    e->trans_y = WPN_BOWGUN_BOLT_Y;
    e->trans_z = -WPN_BOWGUN_BOLT_Z_SPREAD;
    e->bolt_flags = INVALID_IDX_U8;
    F5_PTR_SET(e->tip_mesh_ptr, void, e->world_mtx);
    F5_PTR_SET(e->tip_parent_ptr, void, e);
    e->tip_trans_x = 0;
    e->tip_trans_y = WPN_BOWGUN_TIP_Y;
    e->tip_trans_z = 0;

    e = &b->elems[5];
    F5_PTR_SET(e->mesh_ptr, void, p1060);
    F5_PTR_SET(e->parent_ptr, void, p1028);
    e->trans_x = WPN_BOWGUN_BOLT_X;
    e->trans_y = WPN_BOWGUN_BOLT_Y;
    e->trans_z = WPN_BOWGUN_BOLT_Z_SPREAD;
    e->bolt_flags = INVALID_IDX_U8;
    F5_PTR_SET(e->tip_mesh_ptr, void, e->world_mtx);
    F5_PTR_SET(e->tip_parent_ptr, void, e);
    e->tip_trans_x = 0;
    e->tip_trans_y = WPN_BOWGUN_TIP_Y;
    e->tip_trans_z = 0;
}

void wpn_init_smg_or_flamethrower(WpnBankActor *actor) {
    WpnModelBank *bank;
    WpnPartState *part;
    u8 *p1028;

    bank = F5_PTR_GET(actor->parts, WpnModelBank);
    part = &bank->left_part;
    p1028 = bank->base_part;
    if (actor->char_id & 1) {
        part = &bank->right_part;
    }
    F5_PTR_SET(part->mesh_ptr, void, bank->mesh_data);
    part->status = 0;
    F5_PTR_SET(part->parent_ptr, void, p1028);
    part->local.mtx.trans_x = 0;
    part->local.mtx.trans_y = WPN_MAG_DEFAULT_Y;
    part->local.mtx.trans_z = 0;
    if ((actor->weapon_id & WPN_ID_MASK) == WPN_FLAMETHROWER) {
        part->local.mtx.trans_y = WPN_FLAME_TANK_Y;
        part->local.mtx.trans_x = WPN_FLAME_TANK_X;
    }
}

void wpn_init_gatling_barrel(WpnBankActor *actor) {
    WpnModelBank *bank;
    u8 *base_part;
    WpnPartState *part;

    bank = F5_PTR_GET(actor->parts, WpnModelBank);
    part = &bank->left_part;
    bank->left_part.local.raw = *(Mat32 *)&k_gte_identity_mtx;
    base_part = bank->base_part;
    if (actor->char_id & 1) {
        part = &bank->right_part;
        part->local.mtx.trans_x = WPN_GATLING_R_X;
        part->local.mtx.trans_y = WPN_GATLING_R_Y;
        part->local.mtx.trans_z = 0;
    } else {
        part->local.mtx.trans_x = WPN_GATLING_L_X;
        part->local.mtx.trans_y = WPN_GATLING_L_Y;
        part->local.mtx.trans_z = -1;
    }
    part->status = 1;
    part->spin_angle = 0;
    part->spin_phase = 0;
    part->spin_active = 0;
    part->spin_speed.s = 0;
    F5_PTR_SET(part->mesh_ptr, void, base_part + WPN_GATLING_MESH_OFS);
    F5_PTR_SET(part->parent_ptr, void, base_part);
    part->rot_x = 0;
    part->rot_y = 0;
    part->rot_z = 0;
}

void wpn_unload_parts(WpnLoadActor *actor) {
    actor->part_count -= g_wpn_loaded_part_count_u8;
}

void wpn_reset_hit_seq(WpnHitActor *actor, WpnAttackTable *atk_tbl) {
    if (((WpnSeqGameState *)g_game_state)->active_enemy_cnt != 0) {
        actor->atk_seq_idx = 0;
        actor->atk_seq_timer = F5_PTR_GET(atk_tbl->seq, WpnAttackSeqStep)->duration;
    }
}

s32 wpn_check_hit_enemies(WpnHitActor *actor, u32 hit_param, WpnAttackTable *atk_tbl) {
    WpnHitGameState *g = (WpnHitGameState *)g_game_state;
    s32 ray_dst[3];
    s32 saved_pos[3];
    s32 min_y;
    s32 max_y;
    s32 best_hit;
    F5_PTR_CELL(WpnHitActor) *ptr;
    WpnDamageEntry *dmg;
    WpnDamageEntry *best_dmg;
    u32 best_dist;
    u32 best_part;
    s32 saved_136;
    s32 *src_pos;
    WpnHitActor *best;
    u32 part;

    best_dist = S32_MAX_VAL;
    best_hit = 0;
    best = NULL;

    if (g->active_enemy_cnt == 0) {
        return (s32)F5_PTR_ADDR(best);
    }

    if (actor->atk_seq_timer == 0) {
        actor->atk_seq_idx++;
        actor->atk_seq_timer = F5_PTR_GET(atk_tbl->seq, WpnAttackSeqStep)[actor->atk_seq_idx].duration;
    }
    {
        u32 idx = F5_PTR_GET(atk_tbl->seq, WpnAttackSeqStep)[actor->atk_seq_idx].atk_idx;
        if (idx == INVALID_IDX_U8) {
            actor->atk_seq_timer--;
            return 0;
        }
        if (idx == WPN_ATK_SEQ_LOOP) {
            actor->atk_seq_idx = 0;
            actor->atk_seq_timer = F5_PTR_GET(atk_tbl->seq, WpnAttackSeqStep)[0].duration;
            idx = F5_PTR_GET(atk_tbl->seq, WpnAttackSeqStep)[actor->atk_seq_idx].atk_idx;
            if (idx == INVALID_IDX_U8) {
                return 0;
            }
        }
        if (actor->atk_seq_timer == INVALID_IDX_U8) {
            return 0;
        }

        ptr = (F5_PTR_CELL(WpnHitActor) *)g_enemy_ptr_list;
        {
            WpnAttackBoxEntry *atk = &F5_PTR_GET(atk_tbl->entries, WpnAttackBoxEntry)[idx];
            src_pos = &F5_PTR_GET(actor->parts, WpnHitPart)[actor->aim_part_idx].world_x;
            do {
                WpnHitActor *e = F5_PTR_GET(*ptr, WpnHitActor);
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

                    if ((e->weapon_id & WPN_EM_UNHITTABLE_MASK) ||
                        (ray_dst[0] = e->col_pos_x,
                         ray_dst[1] = F5_PTR_GET(e->parts, WpnHitPart)[e->aim_part_idx].world_y,
                         ray_dst[2] = e->col_pos_z,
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
                    atk->zone0_width += e->hit_radius_bonus >> 2;

                    saved_pos[0] = e->pos_x;
                    saved_pos[2] = e->pos_z;
                    e->pos_x = e->col_pos_x;
                    e->pos_z = e->col_pos_z;
                    e->hit_dir_flags &= WPN_HIT_DIR_PRESERVE_MASK;

                    dmg = F5_PTR_GET(g_wpn_em_dmg_table_ptrs[e->enemy_id - EM_ID_ZOMBIE_COP], WpnDamageEntry);
                    dmg += (hit_param >> 16);
                    dy = e->pos_y - actor->pos_y;
                    mask = (e->flags >> 26) & 7;

                    if (mask != 0) {
                        if (atk->zone0_mask != 0) {
                            step = wpn_get_vertical_hit_band((WpnHeightBandEntry *)dmg, atk->zone0_mask, &min_y, &max_y);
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
                                if (wpn_test_obb_hit_entity((s32)F5_PTR_ADDR(actor->world_mtx), (WpnObbTargetPos *)e->world_mtx, (WpnObbBox *)atk->zone0_box) != 0) {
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
                            step = wpn_get_vertical_hit_band((WpnHeightBandEntry *)dmg, atk->zone1_mask, &min_y, &max_y);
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
                                if (wpn_test_obb_hit_entity((s32)F5_PTR_ADDR(actor->world_mtx), (WpnObbTargetPos *)e->world_mtx, (WpnObbBox *)atk->zone1_box) != 0) {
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
                            step = wpn_get_vertical_hit_band((WpnHeightBandEntry *)dmg, atk->zone2_mask, &min_y, &max_y);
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
                                if (wpn_test_obb_hit_entity((s32)F5_PTR_ADDR(actor->world_mtx), (WpnObbTargetPos *)e->world_mtx, (WpnObbBox *)atk->zone2_box) != 0) {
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
                            s32 dx = actor->pos_x - e->pos_x;
                            s32 dz = actor->pos_z - e->pos_z;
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
                    e->pos_x = saved_pos[0];
                    ptr++;
                    e->pos_z = saved_pos[2];
                }
            } while (ptr != F5_PTR_GET(g->enemy_list_end, F5_PTR_CELL(WpnHitActor)));
        }
    }

    actor->atk_seq_timer--;
    if (hit_param & WPN_HIT_PARAM_PROBE_ONLY) {
        return (s32)F5_PTR_ADDR(best);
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
        best->life -= (best_dmg->dmg_packed >> (zone * WPN_DMG_FIELD_BITS)) & WPN_DMG_FIELD_MASK;
        best->state = RE2_RTN_DAMAGE_0;
        best->saved_state = old_state;
        if (best->life < 0) {
            best->state = RE2_RTN_DEAD_0;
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
        ang = actor_atan2_xz((s16)actor->pos_x, (s16)actor->pos_z, (s16)best->pos_x, (s16)best->pos_z);
        ang -= best->yaw;
        if (((ang + ANGLE_90) & ANGLE_MASK) < ANGLE_180) {
            best->hit_dir_flags |= WPN_HIT_DIR_FRONT;
        }
        if (((ang + ANGLE_135) & ANGLE_MASK) < ANGLE_90) {
            best->hit_dir_flags |= WPN_HIT_DIR_LEFT;
        }
        if (((ang - ANGLE_45) & ANGLE_MASK) < ANGLE_90) {
            best->hit_dir_flags |= WPN_HIT_DIR_RIGHT;
        }
        best->hit_zone = zone * 3 + best_part;
        ((s8 *)&best->state)[1] = (hit_param >> 16) + 1;
        best->damage_cnt &= S8_SIGN_BIT;
        best->damage_cnt |= (best_dmg->flinch_packed >> (zone * 7 + 9)) & BIT_MASK_7;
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

s32 wpn_get_vertical_hit_band(WpnHeightBandEntry *band_entry, u8 band_mask, s32 *out_top, s32 *out_bot) {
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
    SVECTOR sv1, sv2;
    SVECTOR p0, p1, p2;
    MATRIX m0, m1;
    s32 base = src_mtx_addr + 4;
    u32 d;

    m0 = k_gte_identity_mtx;
    m0.t[0] = obb_box->ofs_x;
    m0.t[1] = 0;
    m0.t[2] = -obb_box->ofs_z - obb_box->depth * 4;
    gte_comp_matrix_asm(F5_PTR(void, base), &m0, &m1);

    p0.vy = 0;
    p0.vx = m1.t[0] >> 2;
    p0.vz = m1.t[2] >> 2;

    sv0.vec.vx = obb_box->width;
    sv0.pair.zp = 0;
    sv0.vec.vy = 0;
    gte_apply_matrix_sv_asm(F5_PTR(void, base), &sv0.vec, &sv1);

    sv0.vec.vz = (u16)obb_box->depth * 2;
    sv0.pair.xy = 0;
    sv0.vec.pad = 0;
    gte_apply_matrix_sv_asm(F5_PTR(void, base), &sv0.vec, &sv2);

    p1.vy = 0;
    p2.vy = 0;
    p1.vx = p0.vx + sv1.vx;
    p1.vz = p0.vz + sv1.vz;
    p2.vx = p0.vx + sv2.vx;
    p2.vz = p0.vz + sv2.vz;

    d = (target_pos->x >> 2) - p0.vx;
    p0.vx = d;
    p0.vy = d >> 16;
    p0.vz = (target_pos->z >> 2) - p0.vz;

    d = (target_pos->x >> 2) - p1.vx;
    p1.vx = d;
    p1.vy = d >> 16;
    p1.vz = (target_pos->z >> 2) - p1.vz;

    d = (target_pos->x >> 2) - p2.vx;
    p2.vx = d;
    p2.vy = d >> 16;
    p2.vz = (target_pos->z >> 2) - p2.vz;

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

s32 wpn_test_obb_hit_pos(VECTOR *origin_pos, s16 yaw, VECTOR *target_pos, WpnObbPosBox *obb_box) {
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
    m1.t[0] = obb_box->x;
    m1.t[1] = 0;
    m1.t[2] = -obb_box->z - (obb_box->d << 2);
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

    tmp.vx = obb_box->w;
    tmp.vy = 0;
    tmp.vz = 0;
    tmp.pad = 0;
    gte_apply_matrix_sv_asm(&m2, &tmp, &u0);

    tmp.vx = 0;
    tmp.vy = 0;
    tmp.vz = obb_box->d << 1;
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

s32 wpn_find_autoaim_target(WpnAutoAimActor *actor, u32 max_dist) {
    WpnRayVec3 vec;
    F5_PTR_CELL(WpnAutoAimActor) *p;
    WpnAutoAimActor *best1;
    WpnAutoAimActor *best2;
    u32 min1;
    u32 min2;

    min1 = S32_MAX_VAL;
    best1 = NULL;
    min2 = S32_MAX_VAL;
    best2 = NULL;
    if (((WpnAutoAimGameState *)g_game_state)->active_enemy_cnt == 0) {
        F5_PTR_SET(actor->autoaim_target, WpnAutoAimActor, actor);
        return 0;
    }
    if (max_dist != 0) {
        min1 = max_dist;
    }
    p = (F5_PTR_CELL(WpnAutoAimActor) *)g_enemy_ptr_list;
    do {
        WpnAutoAimActor *cur = F5_PTR_GET(*p, WpnAutoAimActor);
        if ((cur->flags & 1) && !(cur->weapon_id & WPN_EM_UNHITTABLE_MASK)) {
            s32 dx = actor->x - cur->x;
            s32 dz = actor->z - cur->z;
            u32 dist = gte_sqrt_u32(dx * dx + dz * dz);
            vec.vx = cur->col_pos_x;
            vec.vy = F5_PTR_GET(cur->parts, WpnAutoAimPart)[actor->aim_part_idx].world_y;
            vec.vz = cur->col_pos_z;
            if (cur->life >= 0) {
                if (sca_raycast_los(&F5_PTR_GET(actor->parts, WpnAutoAimPart)[actor->aim_part_idx].world_x, &vec, WPN_LOS_RAY_FLAGS, 1) == 0) {
                    if (!(cur->weapon_id & WPN_EM_LOW_PRIORITY_FLAG)) {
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
    } while (p != F5_PTR_GET(((WpnAutoAimGameState *)g_game_state)->end, F5_PTR_CELL(WpnAutoAimActor)));
    if (best1 != NULL) {
        F5_PTR_SET(actor->autoaim_target, WpnAutoAimActor, best1);
    } else if (best2 != NULL) {
        F5_PTR_SET(actor->autoaim_target, WpnAutoAimActor, best2);
    } else {
        F5_PTR_SET(actor->autoaim_target, WpnAutoAimActor, actor);
        return 0;
    }
    return 1;
}

void wpn_update_aim_elevation(WpnElevationActor *actor, s32 target_y, s16 weapon_id) {
    s32 v;
    actor->flags &= WPN_AIM_ELEV_CLEAR_MASK;
    v = k_wpn_aim_elevation_limits[weapon_id - 1][k_wpn_char_height_group_table[actor->char_id] + 2] + actor->pos_y;
    v *= actor->aim_scale;
    v >>= FX_SHIFT;
    if (target_y < v + k_wpn_aim_elevation_limits[weapon_id - 1][0]) {
        actor->flags |= WPN_AIM_ELEV_LOW;
    } else if (target_y > v + k_wpn_aim_elevation_limits[weapon_id - 1][1]) {
        actor->flags |= WPN_AIM_ELEV_HIGH;
    } else {
        actor->flags |= WPN_AIM_ELEV_MID;
    }
}

void wpn_eject_magazine_part(WpnEjectInitActor *actor) {
    MATRIX mtx;
    SVECTOR sv;
    WpnEjectVelOut out;
    u32 t;
    WpnEjectInitPart *part;
    WpnEjectMotionEntry *tbl;
    u8 *base;
    s16 *svptr;
    u8 char_id;

    t = actor->weapon_id & WPN_ID_MASK;
    if (t != 0) {
        t = k_wpn_eject_part_type_table[t - 1];
        if (t != 0) {
            t--;
            part = (WpnEjectInitPart *)(F5_PTR_GET(actor->parts, u8) + k_wpn_eject_part_motion_table[t].part_idx * WPN_PART_STRIDE);
            char_id = actor->char_id;
            if (char_id & 1) {
                part += 4;
            }
            if (char_id == WPN_CHAR_ID_ADA || char_id == WPN_CHAR_ID_EXTRA_ALT) {
                part += 1;
            }
            svptr = &part->rot_x;
            tbl = &k_wpn_eject_part_motion_table[t];
            base = F5_PTR_GET(actor->parts, u8);
            part->flags |= WPN_EJECT_ACTIVE_FLAGS;
            part->vel_y = (s8)tbl->init_vel_y;
            part->bounce_cnt = 1;
            part->anim_step = 0;
            part->bounce_flags = tbl->bounce_flags;
            part->rot_x = 0;
            part->rot_y = 0;
            part->rot_z = 0;
            gte_rot_matrix_yxz(svptr, part->local_mtx);
            gte_comp_matrix_asm(base + WPN_BANK_MESH_DATA_OFS, part->local_mtx, part->world_mtx);
            part->floor_y = actor->floor_y;
            sv.vx = 0;
            sv.vy = tbl->yaw_ofs + actor->yaw;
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

void wpn_update_ejected_part(WpnEjectUpdateActor *actor) {
    u32 t;
    u8 char_id;
    WpnEjectUpdatePart *p;

    t = actor->weapon_id & WPN_ID_MASK;
    if (t != 0) {
        t = k_wpn_eject_part_type_table[t - 1];
        if (t != 0) {
            t--;
            char_id = actor->char_id;
            p = (WpnEjectUpdatePart *)(F5_PTR_GET(actor->parts, u8) + k_wpn_eject_part_motion_table[t].part_idx * WPN_PART_STRIDE);
            if (char_id & 1) {
                p += 4;
            }
            if (char_id == WPN_CHAR_ID_ADA || char_id == WPN_CHAR_ID_EXTRA_ALT) {
                p += 1;
            }
            if (p->flags & 1) {
                p->vel_y += WPN_EJECT_GRAVITY;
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
                        sndmgr_queue_sfx_3d(WPN_SFX_SHELL_BOUNCE, &p->world_x);
                    } else {
                        p->flags &= ~1;
                    }
                }
                if (p->bounce_cnt != 0) {
                    if (p->bounce_flags & 1) {
                        p->rot_x = ANGLE_22_5;
                        gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
                        gte_mtx_mul_inplace(p->local_mtx, p->world_mtx);
                        p->world_x += p->vel_x;
                        p->world_z += p->vel_z;
                    }
                }
                if (p->bounce_cnt == 0) {
                    p->rot_x = ANGLE_22_5;
                    gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
                    gte_mtx_mul_inplace(p->local_mtx, p->world_mtx);
                    p->world_x += p->vel_x;
                    p->world_z += p->vel_z;
                }
            }
        }
    }
}

void wpn_reset_grenade_break_anim(WpnBankActor *actor) {
    WpnPartState *part;

    part = &F5_PTR_GET(actor->parts, WpnModelBank)->right_part;
    part->spin_angle = 0;
    part->spin_active = 0;
    part->spin_speed.s = 0;
}

void wpn_update_grenade_break_anim(WpnBankActor *actor) {
    WpnModelBank *bank;
    u16 angle;
    WpnPartState *part;

    if (((u32)((actor->weapon_id & WPN_ID_MASK) - WPN_GRENADE_EXPL) < 3U) && (bank = F5_PTR_GET(actor->parts, WpnModelBank), part = &bank->right_part, part->spin_speed.s != INVALID_IDX_U8)) {
        angle = k_wpn_grenade_break_angles[part->spin_active];
        part->rot_z = angle;
        if (angle == WPN_GRENADE_BREAK_END_ANG) {
            part->rot_z = 0U;
            part->spin_speed.s = INVALID_IDX_U8;
            return;
        }
        part->spin_active = (s8)((u8)part->spin_active + 1);
        gte_rot_matrix_yxz(&bank->right_part.rot_x, &bank->right_part.local);
    }
}

void wpn_trigger_gatling_spin(WpnBankActor *actor) {
    WpnPartState *part;
    WpnModelBank *bank;

    bank = F5_PTR_GET(actor->parts, WpnModelBank);
    part = &bank->left_part;
    if (actor->char_id & 1) {
        part = &bank->right_part;
    }
    part->spin_active = 1;
}

void wpn_update_gatling_spin(WpnBankActor *actor) {
    WpnModelBank *bank;
    u16 speed_dec;
    u16 speed_inc;
    s16 *rot_ptr;
    WpnPartState *part;

    if ((actor->weapon_id & WPN_ID_MASK) == WPN_GATLING_GUN) {
        bank = F5_PTR_GET(actor->parts, WpnModelBank);
        part = &bank->left_part;
        if (actor->char_id & 1) {
            part = &bank->right_part;
        }
        if (part->spin_active == 0) {
            speed_dec = part->spin_speed.u - WPN_GATLING_SPIN_DECEL;
            part->spin_speed.u = speed_dec;
            if ((s16)speed_dec < 0) {
                part->spin_speed.u = 0U;
                goto apply_spin;
            }
            rot_ptr = &part->rot_x;
        } else {
            speed_inc = part->spin_speed.u + WPN_GATLING_SPIN_ACCEL;
            part->spin_speed.u = speed_inc;
            rot_ptr = &part->rot_x;
            if ((s16)speed_inc >= WPN_GATLING_SPIN_MAX_PLUS1) {
                part->spin_speed.u = WPN_GATLING_SPIN_MAX_U;
apply_spin:
                rot_ptr = &part->rot_x;
            }
        }
        part->rot_y += part->spin_speed.u;
        gte_rot_matrix_yxz(rot_ptr, &part->local);
        part->spin_active = 0;
    }
}

static __inline__ s16 sub_ang(u16 a, s32 b) {
    return (s16)(a - b);
}

void wpn_spawn_water_splash_ring(WpnSplashActor *actor) {
    WpnSplashPos16 sv;
    WpnSplashPart *p = F5_PTR_GET(actor->parts, WpnSplashPart);

    gte_comp_matrix_asm(actor->world_mtx, p->local_mtx, p->world_mtx);
    sv.vx = p->world_x_lo;
    sv.vy = actor->water_y;
    sv.vz = p->world_z_lo;
    esp_spawn_basic(((u8)actor_rand_u8() * 4 + WPN_SPLASH_RING_INNER_BASE) | WPN_SPLASH_ESP_FLAG, sub_ang(actor->yaw, (u8)actor_rand_u8() * 4), &k_gte_identity_mtx, &sv);
    esp_spawn_basic(((u8)actor_rand_u8() * 4 + WPN_SPLASH_RING_INNER_BASE) | WPN_SPLASH_ESP_FLAG, sub_ang(actor->yaw, (u8)actor_rand_u8() * 4 - ANGLE_90), &k_gte_identity_mtx, &sv);
    esp_spawn_basic(((u8)actor_rand_u8() * 4 + WPN_SPLASH_RING_OUTER_BASE) | WPN_SPLASH_ESP_FLAG, sub_ang(actor->yaw, (u8)actor_rand_u8() * 4 - ANGLE_180), &k_gte_identity_mtx, &sv);
    esp_spawn_basic(((u8)actor_rand_u8() * 4 + WPN_SPLASH_RING_OUTER_BASE) | WPN_SPLASH_ESP_FLAG, sub_ang(actor->yaw, (u8)actor_rand_u8() * 4 - ANGLE_270), &k_gte_identity_mtx, &sv);
}

void wpn_input_aim_noop(void) {

}

void wpn_dispatch_knife_state(WpnKnifeActor *actor) {
    F5_FPTR_LOAD(&(&k_wpn_knife_state_table)[actor->knife_state], WpnKnifeStateFn)();
}
