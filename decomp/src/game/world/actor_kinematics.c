/* game/world/actor_kinematics.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

/* Kinematics / angle / animation / struggle constants */
#define ANGLE_HALF_TURN_EXCL_U        0x801U
#define STRUGGLE_PAD_BTN_MASK         0x34F
#define STRUGGLE_STICK_DIR_MASK       0xF000
#define ANIM_SEQ_SKIP_FLAG            0x8000
#define ANIM_FRAME_IDX_MASK           0xFFF
#define ANIM_SFX_TRIGGER_FLAG         0x08000000
#define ANIM_SFX_ID_SHIFT             28
#define KIN_S16_SIGN_EXT_SHIFT        16
#define RAD_TO_ANGLE_SCALE_F          651.89862060546875f

/* Shadow pool, color banding, and F3DEX2/RDP GBI command constants */
#define SHADOW_ROM_TEX_ID             0x1EC2
#define SHADOW_DEFAULT_RGBA           RE2_BE4(0x80808000)
#define SHADOW_SLOT_COUNT             50
#define SHADOW_PACKED_HI_SHIFT        16
#define SHADOW_TEX_DATA_ALIGN_OFS     27
#define SHADOW_SLOT_MTX_BYTES         40
#define N64_MTX_BYTES                 0x40
#define GAME_FLG_SHADOW_SKIP          0x80000
#define SYS_FLG0_SHADOW_FORCE         0x100
#define SHADOW_COL_BAND_HI            0xC0
#define SHADOW_COL_BAND_LO            0x80
#define SHADOW_COL_MAX                0xFF
#define SHADOW_COL_ALT_BASE           0xC8
#define SHADOW_ALPHA_HALF             0x80
#define SHADOW_ALPHA_OPAQUE           0xFF
#define GBI_RDPPIPESYNC_HI            0xE7000000
#define GBI_RDPLOADSYNC_HI            0xE6000000
#define GBI_GEOMMODE_CLEAR_SHADOW     0xD9FDFFFF
#define GBI_SETOTHERMODE_L_SHADOW_CLR 0xE2001D00
#define GBI_TEXTURE_SCALE_HALF_HI     0xD7000002
#define GBI_TEXTURE_SCALE_HALF_LO     0x80008000
#define GBI_SETOTHERMODE_L_RM_HI      0xE200001C
#define GBI_SETOTHERMODE_L_RM_SHADOW  0x504A50
#define GBI_SETCOMBINE_SHADOW_HI      0xFC119623
#define GBI_SETCOMBINE_SHADOW_LO      0xFF2FFFFF
#define GBI_SETOTHERMODE_H_SHADOW_HI  0xE3001001
#define GBI_SETTIMG_I4_HI             0xFD900000
#define GBI_SETTILE_LOAD_HI           0xF5900000
#define GBI_SETTILE_LOAD_LO           0x07080200
#define GBI_LOADBLOCK_HI              0xF3000000
#define GBI_LOADBLOCK_TILE_MASK       0x07000000
#define GBI_LOADBLOCK_TEXEL_MAX       0x7FF
#define GBI_LOADBLOCK_TEXEL_LIMIT     0x800
#define GBI_LOADBLOCK_FIELD_MASK      0xFFF
#define GBI_SETTILE_RENDER_HI         0xF5880000
#define GBI_SETTILE_LINE_MASK         0x1FF
#define GBI_SETTILE_RENDER_LO         0x80200
#define GBI_SETTILESIZE_HI            0xF2000000
#define GBI_SETTILESIZE_COORD_MASK    0xFFF
#define GBI_SETPRIMCOLOR_HI           0xFA000000
#define GBI_MTX_PUSH_MODELVIEW        0xDA380003
#define GBI_VTX_QUAD_4                0x01004008
#define GBI_TRI2_QUAD_HI              0x07000204
#define GBI_TRI2_QUAD_LO              0x406

/* Head / hair / pendulum IK flags and part byte offsets */
#define IK_FLAG_DISABLED              0x01
#define IK_FLAG_LOCK_YAW              0x02
#define IK_FLAG_CUSTOM_TARGET         0x04
#define IK_FLAG_DIRECT_ANGLE          0x08
#define IK_FLAG_LOCK_PITCH            0x10
#define IK_FLAG_NOD_PITCH             0x20
#define IK_FLAG_SHAKE_YAW             0x40
#define IK_FLAG_FAST_STEP             0x80
#define IK_FLAG_LOCK_BOTH             (IK_FLAG_LOCK_YAW | IK_FLAG_LOCK_PITCH)
#define IK_TARGET_ACTOR_SENTINEL      0x8000
#define IK_TARGET_SELF_IDX            0x15
#define IK_PONYTAIL_LEN               0x190
#define IK_PONYTAIL_STIFF_A           0x28
#define IK_PONYTAIL_STIFF_B           0x18
#define IK_COAT_LEN_A                 400
#define IK_COAT_GRAV_A                100
#define IK_COAT_STIFF_A               48
#define IK_COAT_LEN_B                 50
#define IK_COAT_STIFF_B               48
#define IK_HAIR_CHAIN_BASE_PART       15
#define IK_HAIR_CHAIN_PREV_PART       14
#define IK_GTE_VEC_PRESCALE           16
#define IK_HAIR_PART_OFS              0xBC0
#define IK_COAT_PART_OFS              0x1608
#define IK_PENDULUM_LOCAL_MTX_OFS     0xBC8
#define IK_PENDULUM_WORLD_MTX_OFS     0xBF8
#define IK_ACTOR_SKIP_ROOT_MTX_FLAG   0x40000

/* Event animation, mirror, and joint skinning constants */
#define GAME_STATUS_ALT_FLAG          0x02000000
#define GAME_STATUS_MIRROR_ROOM_FLAG  0x10000
#define SKIN_PART_STRIDE              0x178
#define SKIN_PART_WORLD_MTX_OFS       0x38
#define SKIN_VTX_STRIDE               0x10
#define SKIN_SUB_LIGHT_OFS            0x4C
#define SKIN_SUB_MTX_OFS              0xD0
#define SKIN_ACTOR_HIDE_FLAG          0x80000
#define SKIN_BONE_SCALE_LOCAL_FLAG    0x400
#define SKIN_BONE_SCALE_WORLD_FLAG    0x2000
#define SKIN_NORMAL_SHIFT_SCALE       256
#define SKIN_BLEND_SCHED_GUARD(dst_ptr, idx) if (((u32)(idx) << 1) & 1U) { *(dst_ptr) = ((idx) ^ 5) + ((idx) ^ 7) + ((idx) ^ 9) + ((idx) ^ 11) + ((idx) ^ 13) + ((idx) ^ 15) + ((idx) ^ 17) + ((idx) ^ 19) + ((idx) ^ 21) + ((idx) ^ 23) + ((idx) ^ 25) + ((idx) ^ 27) + ((idx) ^ 29) + ((idx) ^ 31) + ((idx) ^ 33) + ((idx) ^ 35); }

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} KinSVec3;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} KinVec3i;
typedef struct {
    s32 m[8];
} Mat32;
typedef struct {
    s16 m[3][3];
    s16 pad;
    Re2Split32 t[3];
} KinSplitMatrix;
typedef struct {
    s16 x;
    s16 z;
    s16 width;
    s16 depth;
} KinXzRect;
typedef struct {
    Re2Split32 x;
    Re2Split32 y;
    Re2Split32 z;
} KinSplitPos3;
typedef struct {
    s32 xy_packed;
    s16 z;
} KinDistOffset;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
} KinGrappleSvec;
typedef struct { u16 hdr_a; u16 hdr_b; u16 hdr_c; } KinRootSampleOut;
typedef struct { RE2_BE_PAIR(u16 hdr_a, u16 hdr_b); RE2_BE_PAIR(u16 hdr_c, u16 hdr_d); } KinRootSampleIn;
typedef struct {
    u16 frame_data_off;
    u32 stride_word;
} KinRootDeltaDataHdr;
typedef struct {
    RE2_BE_PAIR(u32 off : 16, u32 cnt : 16);
} KinRootDeltaHdr;
typedef struct {
    RE2_BE_PAIR(u16 hdr_a, u16 hdr_b);
    RE2_BE_PAIR(u16 hdr_c, u16 hdr_d);
    RE2_BE_PAIR(u16 hdr_e, u16 hdr_f);
} KinRootDeltaFrame;
typedef struct {
    union {
        s32 xy_word;
        struct {
            s16 x;
            s16 y;
        } xy;
    } u;
    s16 z;
} KinRootPrev;
typedef union {
    s32 w;
    struct {
        RE2_BE_PAIR(u16 hi, u16 lo);
    } h;
} KinRngSeed;
typedef union {
    Re2GameState gs;
    RE2_PTR_CELL(Gfx) gdl_cells[0x18208 / 4];
    KinRngSeed rng_cells[0x18274 / 4];
} KinGameStateView;
typedef struct {
    Re2RdtHeader hdr;
    Re2Word32 room_anim_ptr;
} KinRdtHeader;
typedef struct {
    u32 hdr_a;
    u32 hdr_c;
    s32 hdr_e;
    u32 hdr_g;
    u32 slot_param;
    Re2Word32 world_mtx;
    RE2_PTR_CELL(u8) tex_or_mtx;
} ShadowTexHeader;
typedef struct ShadowSlot {
    s16 ofs_x;
    s16 ofs_z;
    u16 half_w;
    u16 half_h;
    s16 x;
    s16 y;
    s16 z;
    u8 flags;
    u8 pad_0f;
    s16 ry;
    u16 pad_12;
    RE2_PTR_CELL(void) anchor_ptr;
    union {
        s32 color_word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 mode;
        } rgba;
    } color;
    u8 extra_data[0x24];
    u8 mtx_buf[0x28];
} ShadowSlot;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
    s16 tc0;
    s16 tc1;
    union {
        u32 col;
        struct {
            s8 nx;
            s8 ny;
            s8 nz;
            s8 pad;
        } n;
    } cn;
} KinN64Vtx;
typedef struct {
    s32 hdr_a;
    s16 hdr_c;
    s16 hdr_d;
} ShadowLocalOfs;
typedef struct {
    u16 hdr_a;
    u16 hdr_b;
    u16 hdr_c;
    u16 hdr_d;
    u16 hdr_e;
    u16 hdr_f;
} ShadowAnchorBone;
typedef struct {
    s32 m[5];
    Re2Vec t;
} ShadowMtxSlot;
typedef struct {
    u8 prim_rgba[4];
    u8 env_rgba[4];
    s32 hdr_e;
} TexScrollMat;
typedef struct {
    RE2_PTR_CELL(KinN64Vtx) hdr_a;
    s32 hdr_c;
    RE2_PTR_CELL(TexScrollMat) hdr_e;
    s16 hdr_g;
    s16 slot_flg;
} TexScrollPart;
typedef struct {
    s32 hdr_a;
    RE2_PTR_CELL(TexScrollPart) hdr_c;
} TexScrollModel;
typedef struct {
    u16 seg_len_x;
    u16 seg_len_y;
    s16 rest_ang;
    s16 max_ang;
    s16 local_mtx;
    s16 param_a;
    s16 param_c;
} IkHairChainParam;
typedef struct {
    union {
        s32 xy;
        struct {
            s16 x;
            s16 y;
        } s;
    } u;
    s16 z;
    s16 pad;
} IkPendulumSvec;
typedef struct {
    s32 a;
    s32 b;
} Pair8;
typedef struct {
    RE2_PTR_CELL(KinN64Vtx) verts;
    s32 vert_cnt;
    s32 local_mtx;
    s32 param_c;
} SkinSrcPart;
typedef struct {
    u32 count;
    RE2_PTR_CELL(SkinSrcPart) parts;
    u32 local_mtx;
    RE2_PTR_CELL(u32) morph;
} SkinSrcModel;
typedef struct {
    u8 bone_a;
    u8 bone_b;
    u16 count;
    RE2_PTR_CELL(Re2SVec) pos_buf_a;
    RE2_PTR_CELL(Re2SVec) local_mtx;
    RE2_PTR_CELL(Re2SVec) param_c;
    RE2_PTR_CELL(Re2SVec) slot_param;
    Re2SVec world_mtx;
    RE2_PTR_CELL(Re2SVec) trans_x;
    RE2_PTR_CELL(Re2SVec) trans_y;
    RE2_PTR_CELL(Re2SVec) trans_z;
    s32 pos_x;
    Re2SVec pos_y;
    RE2_PTR_CELL(u16) blend_idx_tbl;
} SkinJointBlendBuf;
typedef struct {
    s16 part_idx;
    s16 vtx_idx;
} SkinGroupPair;
typedef struct {
    u16 count;
    s16 off;
} VtxGrp;
typedef struct {
    u16 grp_idx;
    u16 weight;
} BlendEntry;

extern s32 g_pad_stick_dir_pressed;
extern s32 k_tag_e64;
extern ShadowSlot g_shadow_slot_pool[50];
extern ShadowTexHeader g_shadow_tex_buf;
extern s32 g_shadow_rot_x;
extern s32 g_shadow_rot_y;
extern s32 g_shadow_rot_z;
extern u8 g_shadow_mtx_pool[50][0x40];
extern RE2_PTR_CELL(IkHairChainParam) k_ik_hair_chain_tables[];
extern Re2Matrix g_player_world_mtx;
extern RE2_PTR_CELL(RE2_PTR_CELL(u16)) k_actor_room_event_anim_scen_a;
extern RE2_PTR_CELL(RE2_PTR_CELL(u16)) k_actor_room_event_anim_scen_b;
extern s32 g_enemy_defeated_flags_a;
extern s32 g_enemy_defeated_flags_b;
extern s32 k_skin_joint_pelvis_torso;
extern s32 k_skin_joint_torso_r_arm;
extern s32 k_skin_joint_torso_l_arm;
extern s32 k_skin_joint_pelvis_r_leg;
extern s32 k_skin_joint_pelvis_l_leg;
extern s32 k_skin_joint_r_elbow;
extern Re2Matrix g_cam_view_mtx;
extern Re2Matrix g_cam_mirror_view_mtx;
extern s32 k_skin_joint_mirror_torso;

extern s32 gte_ratan(s32);
extern void sndmgr_queue_actor_sfx(u8, void *);
extern s32 rom_archive_load_entry(s32, void *, s32, void *);
extern void camutil_byte_copy(void *, void *, s32);
extern void gte_rot_matrix_x(s32, ShadowMtxSlot *);
extern Gfx *gfx_cam_emit_setup_dl(Gfx *);
extern f32 fmath_atan2f(f32, f32);
extern s32 gte_rsin(s32);
extern void mirror_calc_rel_matrix(void *, Re2Matrix *, Re2Matrix *);
extern u32 *rom_load_paired_bundle(u16, u32 *);
extern void bitflag_set(void *, u32);
extern void mirror_clone_actor_parts(Re2Actor *);
extern u8 mirror_is_point_visible(void *, u32, void *);
extern void camutil_noop_d(void *);
extern void gte_mtx_scale(Re2Matrix *, Re2Vec *);
extern void gte_mtx_transpose(Re2Matrix *, Re2Matrix *);
extern u8 g_game_state[];
extern ShadowSlot g_shadow_slots[50];
extern ShadowTexHeader g_shadow_tex_hdr;
extern KinN64Vtx g_shadow_vtx_pool[50][4];
extern Re2Matrix k_gte_identity_mtx;

extern s32 geom2d_point_in_quad(void *, void *);
extern void gte_apply_matrix_asm(void *, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_mtx_to_n64_mtx(void *, void *);
extern void gte_mul_matrix2_asm(void *, void *);
extern void gte_rot_matrix_y(s32, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void gte_rot_matrix_z(s32, void *);
extern void gte_rot_matrix_zyx(void *, void *);
extern u32 gte_sqrt_u32(s32);
extern void t64rq_enqueue_skinned_part(void *, void *, void *);
void actor_sample_player_root_pos(KinRootSampleOut *out_pos, s32 reverse_flg, KinRootSampleIn *anim_data, u32 *anim_tbl);
void ik_calc_aim_yaw_pitch(void *src_ptr, void *dst_ptr, void *out_ptr, s16 base_yaw);
void ik_step_pendulum_spring(Re2PartsWork *bone, Re2Matrix *parent_mtx, s16 len_a, s16 grav_a, s16 stiff_a, s16 damp_a, s16 rest_a, s16 len_b, s16 grav_b, s16 stiff_b, s16 damp_b, s16 rest_b, s16 base_yaw);
s16 ik_atan2_pitch(s16 dx, s16 dy);
s16 ik_atan2_roll(s16 dz, s16 dy);
Re2SVec *skin_alloc_joint_blend_bufs(void *actor_unused, Re2PartsWork *part_actor, SkinJointBlendBuf *blend_buf, Re2SVec *out_cursor);
void skin_blend_joint_vertices(Re2Actor *actor, Re2PartsWork *model_actor, SkinJointBlendBuf *blend_cfg);
void skin_submit_root_part_dl(Re2Actor *actor);
void skin_submit_scaled_part_dl(Re2Actor *actor, Re2PartsWork *bone);

s32 actor_point_in_xz_rect(KinVec3i *pos, KinXzRect *rect) {
    if (((u32)rect->width < (u32)(pos->x - rect->x)) || ((u32)rect->depth < (u32)(pos->z - rect->z))) {
        return 0;
    }
    return 1;
}

void actor_apply_local_vel_xz(Re2Actor *actor, s32 yaw_ofs) {

    s16 rot_vec[4];
    s32 rot_mtx[8];

    rot_vec[0] = 0;
    rot_vec[1] = actor->rot_y.u + yaw_ofs;
    rot_vec[2] = 0;
    gte_rot_matrix_yxz(rot_vec, rot_mtx);
    gte_apply_matrix_sv_asm(rot_mtx, &actor->vel_x, rot_vec);
    actor->pos_x.w += rot_vec[0];
    actor->pos_z.w += rot_vec[2];
}

void actor_apply_local_vel_yz(Re2Actor *actor, s32 yaw_ofs, s32 roll_ofs) {

    Re2SVec rot;
    Re2Matrix mat;

    rot.vx = 0;
    rot.vy = actor->rot_y.u + yaw_ofs;
    rot.vz = (u16)actor->rot_z + roll_ofs;
    gte_rot_matrix_yxz(&rot, &mat);
    gte_apply_matrix_sv_asm(&mat, &actor->vel_x, &rot);
    actor->pos_x.w += rot.vx;
    actor->pos_y.w += rot.vy;
    actor->pos_z.w += rot.vz;
}

void actor_apply_surface_vel(Re2Actor *actor, s32 yaw_ofs, s32 roll_ofs) {


    KinSVec3 v;
    Mat32 m1;
    Mat32 m2;
    v.x = 0;
    v.y = actor->rot_y.u + yaw_ofs;
    v.z = (u16)actor->rot_z + roll_ofs;
    gte_rot_matrix_yxz(&v, &m1);
    gte_comp_matrix_asm(RE2_PTR(void, actor->surface_mtx), &m1, &m2);
    gte_apply_matrix_sv_asm(&m2, &actor->vel_x, &v);
    actor->pos_x.w += v.x;
    actor->pos_y.w += v.y;
    actor->pos_z.w += v.z;
}

s32 actor_atan2_xz(s16 src_x, s16 src_z, s16 dst_x, s16 dst_z) {
    s32 atan_val;
    s32 dz;
    s32 dx;
    s32 angle;

    angle = ANGLE_90;
    dx = dst_x - src_x;
    dz = dst_z - src_z;
    if (dz > 0) {
        angle = ANGLE_270;
    }
    if (dx != 0) {
        atan_val = (s16)gte_ratan((s32)(dz << FX_SHIFT) / dx);
        angle = ((dx < 0 ? ANGLE_180 : ANGLE_360) - atan_val) & ANGLE_MASK;
    }
    return angle;
}

void actor_turn_toward_xz(Re2Actor *actor, s16 dst_x, s16 dst_z, s32 turn_spd) {
    u16 step;
    s32 tgt;
    u16 cur;
    s32 diff;

    step = turn_spd;
    tgt = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, dst_x, dst_z);
    turn_spd <<= KIN_S16_SIGN_EXT_SHIFT;
    turn_spd >>= KIN_S16_SIGN_EXT_SHIFT;
    if (turn_spd & S16_SIGN_BIT) {
        step = -turn_spd;
        tgt = (tgt + ANGLE_180) & ANGLE_MASK;
    }
    cur = actor->rot_y.u;
    diff = (u16)(step + (u16)(tgt - cur)) & ANGLE_MASK;
    if (diff < ((s32)((s16)step) * 2)) {
        actor->rot_y.u = tgt;
    } else {
        u16 nv = cur - step;
        actor->rot_y.u = nv;
        if ((u32)diff < ANGLE_HALF_TURN_EXCL_U) {
            actor->rot_y.u = (u16)(nv + (u16)(step << 1));
        }
    }
}

s32 actor_calc_turn_step_xz(Re2Actor *actor, s16 dst_x, s16 dst_z, s32 turn_spd) {
    s32 diff;
    s32 step_s16;

    diff = (turn_spd + (actor_atan2_xz((s32)actor->pos_x.s.lo, (s32)actor->pos_z.s.lo, (s32)dst_x, (s32)dst_z) - actor->rot_y.u)) & ANGLE_MASK;
    step_s16 = (s16)turn_spd;
    if (diff < (step_s16 * 2)) {
        return 0;
    }
    if ((u32)diff < ANGLE_HALF_TURN_EXCL_U) {
        return step_s16;
    }
    return -step_s16;
}

void actor_turn_toward_yaw(Re2Actor *actor, s32 target_yaw, s32 turn_spd) {
    s32 spd = (s32)((u32)turn_spd | (((u32)turn_spd << 1) & 1U));
    s32 target = (s32)((u32)target_yaw | (((u32)target_yaw << 1) & 1U));
    u16 cur;
    s32 diff;

    turn_spd <<= KIN_S16_SIGN_EXT_SHIFT;
    turn_spd >>= KIN_S16_SIGN_EXT_SHIFT;
    if (turn_spd & S16_SIGN_BIT) {
        spd = -turn_spd;
        target = (target_yaw + ANGLE_180) & ANGLE_MASK;
    }
    cur = actor->rot_y.u;
    diff = (spd + (target - cur)) & ANGLE_MASK;
    if (diff < ((s16)spd * 2)) {
        actor->rot_y.u = target;
        return;
    }
    actor->rot_y.u = cur - spd;
    if ((u32)diff < ANGLE_HALF_TURN_EXCL_U) {
        actor->rot_y.u = (cur - spd) + (spd * 2);
    }
}

s32 actor_calc_turn_step_yaw(Re2Actor *actor, s32 target_yaw, s32 turn_spd) {
    s32 diff;

    diff = (turn_spd + (target_yaw - actor->rot_y.u)) & ANGLE_MASK;
    if (diff < ((s16)turn_spd * 2)) {
        return 0;
    }
    if ((u32)diff < ANGLE_HALF_TURN_EXCL_U) {
        return (s16)turn_spd;
    }
    return (s32)-(s16)turn_spd;
}

s32 actor_is_outside_yaw_cone(KinSplitPos3 *src, KinSplitPos3 *dst, s16 base_yaw, s16 half_cone) {
    return (u32)((((s16)actor_atan2_xz(src->x.s.lo, src->z.s.lo, dst->x.s.lo, dst->z.s.lo) - base_yaw) + half_cone) & ANGLE_MASK) >= (u32)(half_cone * 2);
}

s32 actor_within_xz_dist(KinVec3i *pos_a, KinVec3i *pos_b, s32 max_dist) {

    s32 dx;
    s32 dz;

    dx = pos_a->x - pos_b->x;
    dz = pos_a->z - pos_b->z;
    return gte_sqrt_u32((dx * dx) + (dz * dz)) < (u32)max_dist;
}

s32 actor_offset_within_xz_dist(Re2Matrix *origin, KinVec3i *target, u32 max_dist, KinDistOffset *ofs) {


    KinDistOffset off;
    KinVec3i pos;
    s32 dx;
    s32 dz;

    if (ofs == NULL) {
        off.xy_packed = 0;
        off.z = 0;
    } else {
        s32 t0 = ofs->xy_packed;
        u16 t1 = ofs->z;
        off.xy_packed = t0;
        off.z = t1;
    }
    gte_apply_matrix_asm(origin, &off, &pos);
    pos.x += origin->t[0];
    pos.y += origin->t[1];
    pos.z += origin->t[2];
    dx = pos.x - target->x;
    dz = pos.z - target->z;
    return gte_sqrt_u32(dx * dx + dz * dz) < max_dist;
}

s32 actor_same_facing_hemi(Re2Actor *actor_a, Re2Actor *actor_b) {
    return (((actor_b->rot_y.s - actor_a->rot_y.s) + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
}

s32 actor_is_target_in_front(Re2Actor *actor, Re2Actor *target) {
    return (((target->rot_y.s - (s16)actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, target->pos_x.s.lo, target->pos_z.s.lo)) + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
}

s32 actor_check_struggle_input(void) {

    if ((((Re2GameState *)g_game_state)->pad_trig_18268 & STRUGGLE_PAD_BTN_MASK) || (g_pad_stick_dir_pressed & STRUGGLE_STICK_DIR_MASK)) {
        return 1;
    }
    return 0;
}

void actor_sync_grapple_origin(Re2Actor *actor, s32 anim_data, s32 anim_tbl, s32 reverse_flg) {

    Re2Matrix mat;
    KinGrappleSvec sv;
    Re2Actor *p = RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor);

    actor_sample_player_root_pos((KinRootSampleOut *)&sv, reverse_flg, RE2_PTR(KinRootSampleIn, anim_data), RE2_PTR(u32, anim_tbl));
    mat = k_gte_identity_mtx;
    gte_rot_matrix_y(p->rot_y.s, &mat);
    gte_apply_matrix_sv_asm(&mat, &sv, &sv);
    p->grapple_ofs_x = p->pos_x.u.lo - sv.vx;
    p->grapple_ofs_y = p->pos_y.u.lo - sv.vy;
    p->grapple_ofs_z = p->pos_z.u.lo - sv.vz;
    actor->grapple_ofs_x = p->grapple_ofs_x;
    actor->grapple_ofs_y = p->grapple_ofs_y;
    actor->grapple_ofs_z = p->grapple_ofs_z;
}

void actor_apply_grapple_offset(Re2Actor *actor, KinRootSampleIn *anim_data, u32 *anim_tbl, s32 reverse_flg) {

    Re2Matrix mat;
    Re2SVec vec;

    actor_sample_player_root_pos((KinRootSampleOut *)&vec, reverse_flg, anim_data, anim_tbl);
    mat = k_gte_identity_mtx;
    gte_rot_matrix_y(actor->rot_y.s, &mat);
    gte_apply_matrix_sv_asm(&mat, &vec, &vec);
    actor->pos_x.w = (s16)actor->grapple_ofs_x + vec.vx;
    actor->pos_y.w = (s16)actor->grapple_ofs_y + vec.vy;
    actor->pos_z.w = (s16)actor->grapple_ofs_z + vec.vz;
}

void actor_sample_player_root_pos(KinRootSampleOut *out_pos, s32 reverse_flg, KinRootSampleIn *anim_data, u32 *anim_tbl) {

    u32 *p;
    u32 entry;
    u32 cnt;
    u8 *base;
    s32 idx;
    u8 *fr_base;
    u16 hdr_c;
    u32 off;
    p = &anim_tbl[RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->anim_state.bytes.routine_0];
    entry = *p;
    cnt = entry & HALFWORD_MASK;
    if (reverse_flg != 0) {
        off = entry >> 16;
        idx = cnt - RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->anim_state.bytes.routine_1 - 1;
        base = (u8 *)anim_tbl + off;
    } else {
        off = entry >> 16;
        idx = RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->anim_state.bytes.routine_1;
        base = (u8 *)anim_tbl + off;
    }
    p = (u32 *)(base + idx * 4);
    fr_base = (u8 *)anim_data + anim_data->hdr_a;
    hdr_c = anim_data->hdr_c;
    if (*p & ANIM_SEQ_SKIP_FLAG) {
        do {
            p++;
        } while (*p & ANIM_SEQ_SKIP_FLAG);
    }
    fr_base += (hdr_c >> 2) * (*p & ANIM_FRAME_IDX_MASK) * 4;
    out_pos->hdr_a = ((KinRootDeltaFrame *)fr_base)->hdr_c;
    out_pos->hdr_b = ((KinRootDeltaFrame *)fr_base)->hdr_f;
    out_pos->hdr_c = ((KinRootDeltaFrame *)fr_base)->hdr_e;
    if ((RE2_PTR_ADDR(out_pos) << 1) & 1U) {
        do { do { do { out_pos->hdr_a = *(u16 *)((u8 *)anim_tbl + RE2_PTR_ADDR(out_pos)); } while (0); } while (0); } while (0);
    }
}

void actor_extract_anim_root_delta(Re2Actor *actor, u8 *anim_data, u8 *anim_tbl, s32 reverse_flg) {
    u32 off0 = actor->anim_state.bytes.routine_0 * 4;
    KinRootDeltaHdr hdr = *(KinRootDeltaHdr *)(anim_tbl + off0);
    u8 *base;
    u32 cnt;
    u32 off;
    u32 idx;
    u32 stride;
    u32 mul;
    KinRootDeltaFrame *frame;
    u32 x, z;
    u16 y;
    s16 vx, vz;
    s16 old0, old1, old2;

    cnt = hdr.cnt;
    if (reverse_flg != 0) {
        off = hdr.off;
        idx = cnt - actor->anim_state.bytes.routine_1 - 1;
        base = anim_tbl + off;
    } else {
        off = hdr.off;
        idx = actor->anim_state.bytes.routine_1;
        base = anim_tbl + off;
    }
    stride = ((KinRootDeltaDataHdr *)anim_data)->stride_word >> 18;
    {
        u32 off1 = idx * 4;
        mul = stride * (*(u32 *)(base + off1) & ANIM_FRAME_IDX_MASK);
        frame = (KinRootDeltaFrame *)(anim_data + ((u16 *)anim_data)[RE2_BE_XOR1(1)]);
        frame = (KinRootDeltaFrame *)((u8 *)frame + mul * 4);
    }
    x = frame->hdr_c;
    z = frame->hdr_e;
    y = frame->hdr_f;
    vx = x;
    vz = z;
    if (actor->anim_state.bytes.routine_1 == 0) {
        ((KinRootPrev *)actor->pad_2a8)->u.xy_word = 0;
        ((KinRootPrev *)actor->pad_2a8)->z = 0;
        if (reverse_flg != 0) {
            u32 off2;
            ((KinRootPrev *)actor->pad_2a8)->u.xy.x = x;
            ((KinRootPrev *)actor->pad_2a8)->u.xy.y = y;
            ((KinRootPrev *)actor->pad_2a8)->z = z;
            off2 = actor->anim_state.bytes.routine_0 * 4;
            mul = stride * (*(u32 *)(anim_tbl + ((KinRootDeltaHdr *)(anim_tbl + off2))->off) & ANIM_FRAME_IDX_MASK);
            frame = (KinRootDeltaFrame *)(anim_data + ((u16 *)anim_data)[RE2_BE_XOR1(1)]);
            frame = (KinRootDeltaFrame *)((u8 *)frame + mul * 4);
            ((KinRootPrev *)actor->pad_2a8)->u.xy.x += frame->hdr_c;
            ((KinRootPrev *)actor->pad_2a8)->u.xy.y += frame->hdr_f;
            ((KinRootPrev *)actor->pad_2a8)->z += frame->hdr_e;
        }
    }
    old0 = ((KinRootPrev *)actor->pad_2a8)->u.xy.x;
    old1 = ((KinRootPrev *)actor->pad_2a8)->u.xy.y;
    old2 = ((KinRootPrev *)actor->pad_2a8)->z;
    ((KinRootPrev *)actor->pad_2a8)->u.xy.x = vx;
    ((KinRootPrev *)actor->pad_2a8)->u.xy.y = y;
    ((KinRootPrev *)actor->pad_2a8)->z = vz;
    actor->vel_x = vx - old0;
    actor->vel_y = y - old1;
    actor->spd_z = vz - old2;
}

s32 actor_rand_u8(void) {

    u8 pad[4];
    u32 v0 = ((KinGameStateView *)g_game_state)->rng_cells[0x18270 / 4].h.lo;
    u32 v1 = (v0 >> 7) & BYTE_MASK;

    (void)pad;
    do {
        v0 = ((v0 + v1) & BYTE_MASK) | (v1 << 8);
    } while (0);
    ((KinGameStateView *)g_game_state)->rng_cells[0x18270 / 4].w = v0;
    return v0 & BYTE_MASK;
}

void actor_trigger_anim_sfx(Re2Actor *actor) {
    u32 sfx_word;

    sfx_word = *RE2_PTR_GET(actor->keyframe_flg_ptr, u32);
    if (sfx_word & ANIM_SFX_TRIGGER_FLAG) {
        sndmgr_queue_actor_sfx(sfx_word >> ANIM_SFX_ID_SHIFT, actor);
    }
}

void actor_pin_foot_ik_anchor(Re2Actor *actor, s32 mode, s32 side_idx) {


    Re2Matrix mat;
    Re2PartsWork *parts = RE2_PTR_GET(actor->parts, Re2PartsWork);

    gte_rot_matrix_yxz(&actor->rot_x, actor->root_mtx);
    gte_comp_matrix_asm(actor->root_mtx, parts[0].local_mtx, &mat);
    gte_comp_matrix_asm(&mat, parts[1].local_mtx, &mat);
    parts = &parts[side_idx * 3 + 4];
    gte_comp_matrix_asm(&mat, parts[-2].local_mtx, &mat);
    gte_comp_matrix_asm(&mat, parts[-1].local_mtx, &mat);
    gte_comp_matrix_asm(&mat, parts[0].local_mtx, &mat);
    if (mode == 0) {
        actor->pos_x.w -= mat.t[0] - parts->world_x.w;
        actor->pos_z.w -= mat.t[2] - parts->world_z.w;
    } else {
        s32 dx = mat.t[0] - parts->world_x.w;
        s32 dz = mat.t[2] - parts->world_z.w;
        actor->vel_x = gte_sqrt_u32(dx * dx + dz * dz);
    }
}

void shadow_system_init(void) {

    u32 sz1, sz2;
    u8 *src1, *dst1;
    u8 *src2;
    s32 i;

    rom_archive_load_entry(SHADOW_ROM_TEX_ID, &g_shadow_tex_buf, 1, &k_tag_e64);
    g_shadow_tex_hdr = g_shadow_tex_buf;
    {
        u32 p1 = g_shadow_tex_hdr.hdr_c * g_shadow_tex_hdr.hdr_e;
        u32 p2 = g_shadow_tex_hdr.hdr_g * g_shadow_tex_hdr.slot_param;
        dst1 = RE2_PTR(u8, (RE2_PTR_ADDR(&g_shadow_tex_buf) + SHADOW_TEX_DATA_ALIGN_OFS) & ~7);
        src1 = (u8 *)&g_shadow_tex_buf.world_mtx;
        RE2_PTR_SET(g_shadow_tex_hdr.world_mtx.p, void, dst1);
        sz1 = p1 >> 1;
        sz2 = p2 << 1;
    }
    if (dst1 != src1) {
        u32 n = sz1 + sz2;
        while (n-- != 0) {
            *(dst1 + n - 1) = *(src1 + n - 1);
        }
    }
    src2 = RE2_PTR_GET(g_shadow_tex_hdr.world_mtx.p, u8) + sz1;
    dst1 = RE2_PTR(u8, (RE2_PTR_ADDR(src2) + 7) & ~7);
    RE2_PTR_SET(g_shadow_tex_hdr.tex_or_mtx, u8, dst1);
    if (src2 != dst1) {
        u32 n = sz2;
        while (n-- != 0) {
            *(dst1 + n - 1) = *(src2 + n - 1);
        }
    }
    {
        ShadowSlot *ep = g_shadow_slot_pool;
        KinN64Vtx *vp = g_shadow_vtx_pool[0];
        i = SHADOW_SLOT_COUNT;
        do {
            ep->flags = 0;
            ep->color.color_word = SHADOW_DEFAULT_RGBA;
            vp[0].tc0 = (g_shadow_tex_hdr.hdr_c - 1) << 6;
            vp[0].tc1 = (g_shadow_tex_hdr.hdr_e - 1) << 6;
            vp[1].tc0 = 0;
            vp[1].tc1 = (g_shadow_tex_hdr.hdr_e - 1) << 6;
            vp[2].tc0 = 0;
            vp[2].tc1 = 0;
            vp[3].tc0 = (g_shadow_tex_hdr.hdr_c - 1) << 6;
            vp[3].tc1 = 0;
            vp[0].y = 0;
            vp[1].y = 0;
            vp[2].y = 0;
            vp[3].y = 0;
            camutil_byte_copy(ep->mtx_buf, &ep->color.color_word, SHADOW_SLOT_MTX_BYTES);
            vp += 4;
            ep++;
        } while (--i != 0);
    }
}

void shadow_alloc_slot(RE2_PTR_CELL(ShadowSlot) *out_slot, u32 packed_ofs, u32 packed_size, s32 color_rgb, void *anchor_ptr) {

    ShadowSlot *slot;
    s32 rem;
    s32 color_word;

    slot = g_shadow_slots;
    rem = SHADOW_SLOT_COUNT;
    if (g_shadow_slots[0].flags != 0) {
        do {
            rem -= 1;
            slot++;
            if (rem == 0) {
                RE2_PTR_SET(*out_slot, ShadowSlot, NULL);
                return;
            }
        } while (slot->flags != 0);
    }
    if (rem == 0) {
        RE2_PTR_SET(*out_slot, ShadowSlot, NULL);
        return;
    }
    RE2_PTR_SET(*out_slot, ShadowSlot, slot);
    slot->flags = 5;
    RE2_PTR_SET(slot->anchor_ptr, void, anchor_ptr);
    if (color_rgb != 0) {
        color_word = RE2_BE4(slot->color.rgba.mode | color_rgb);
    } else {
        color_word = SHADOW_DEFAULT_RGBA;
    }
    slot->color.color_word = color_word;
    slot->ofs_z = (s16)(packed_ofs >> SHADOW_PACKED_HI_SHIFT);
    slot->ofs_x = packed_ofs;
    slot->half_w = packed_size;
    slot->half_h = (s16)(packed_size >> SHADOW_PACKED_HI_SHIFT);
}

void shadow_update_slot_pos(ShadowSlot *slot, s16 floor_y, s16 rot_y, s32 hide_flg) {

    Re2Matrix mtx;
    ShadowLocalOfs v1;
    Re2SVec v2;

    if (slot != NULL && slot->flags != 0) {
        mtx = k_gte_identity_mtx;
        gte_rot_matrix_y(rot_y, &mtx);
        {
            s32 x = slot->ofs_x;
            u16 y = (u16)slot->ofs_z;
            v1.hdr_a = x;
            v1.hdr_c = y;
        }
        gte_apply_matrix_sv_asm(&mtx, &v1, &v2);
        slot->ry = rot_y;
        slot->x = v2.vx + RE2_PTR_GET(slot->anchor_ptr, ShadowAnchorBone)->hdr_b;
        slot->y = floor_y;
        slot->z = v2.vz + RE2_PTR_GET(slot->anchor_ptr, ShadowAnchorBone)->hdr_f;
        slot->flags |= 4;
        if (hide_flg != 0) {
            slot->flags &= ~4;
        }
    }
}

#define GBI(pkt, a, b) { Gfx *_g = (pkt); _g->w0 = (a); _g->w1 = (b); }
void shadow_render_all(void) {


    ShadowMtxSlot mat;
    s32 pad_stack[5];
    Re2Vec pos;
    s32 room_light;
    s32 i;
    ShadowSlot *e;
    u8 (*mtx)[N64_MTX_BYTES];
    KinN64Vtx (*vtx)[4];

    if (!(((Re2GameState *)g_game_state)->pl_be_flag & GAME_FLG_SHADOW_SKIP) || (((Re2GameState *)g_game_state)->sys_flags & SYS_FLG0_SHADOW_FORCE)) {
        mtx = g_shadow_mtx_pool;
        vtx = g_shadow_vtx_pool;
        room_light = ((Re2GameState *)g_game_state)->room_light_ptr;
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_RDPPIPESYNC_HI, 0);
        e = g_shadow_slots;
        RE2_PTR_SET(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx, gfx_cam_emit_setup_dl(RE2_PTR_GET(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx)));
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_GEOMMODE_CLEAR_SHADOW, 0);
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_SETOTHERMODE_L_SHADOW_CLR, 0);
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_TEXTURE_SCALE_HALF_HI, GBI_TEXTURE_SCALE_HALF_LO);
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_SETOTHERMODE_L_RM_HI, GBI_SETOTHERMODE_L_RM_SHADOW);
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_SETCOMBINE_SHADOW_HI, GBI_SETCOMBINE_SHADOW_LO);
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_SETOTHERMODE_H_SHADOW_HI, 0);
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_SETTIMG_I4_HI, g_shadow_tex_hdr.world_mtx.u);
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_SETTILE_LOAD_HI, GBI_SETTILE_LOAD_LO);
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_RDPLOADSYNC_HI, 0);
        {
            Gfx *_g = RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx);
            u32 _l;
            u32 _n;
            u32 _t;
            i = SHADOW_SLOT_COUNT;
            _g->w0 = GBI_LOADBLOCK_HI;
            _l = g_shadow_tex_hdr.hdr_c >> 3;
            _n = _l ? (_l + GBI_LOADBLOCK_TEXEL_MAX) : GBI_LOADBLOCK_TEXEL_LIMIT;
            _t = ((g_shadow_tex_hdr.hdr_c * g_shadow_tex_hdr.hdr_e + 1) >> 1) - 1;
            if (_t >= GBI_LOADBLOCK_TEXEL_LIMIT) {
                _t = GBI_LOADBLOCK_TEXEL_MAX;
            }
            {
                u32 _w1 = GBI_LOADBLOCK_TILE_MASK | ((_t & GBI_LOADBLOCK_FIELD_MASK) << 12);
                u32 _w2 = _l ? (_w1 | ((_n / _l) & GBI_LOADBLOCK_FIELD_MASK)) : (_w1 | (_n & GBI_LOADBLOCK_FIELD_MASK));
                _g->w1 = _w2;
            }
        }
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_RDPPIPESYNC_HI, 0);
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_SETTILE_RENDER_HI | ((((g_shadow_tex_hdr.hdr_c + 7) >> 3) & GBI_SETTILE_LINE_MASK) << 9), GBI_SETTILE_RENDER_LO);
        GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_SETTILESIZE_HI, ((((g_shadow_tex_hdr.hdr_c - 1) * 4) & GBI_SETTILESIZE_COORD_MASK) << 12) | ((((g_shadow_tex_hdr.hdr_e - 1) * 4) & GBI_SETTILESIZE_COORD_MASK)));

        do {
            u8 fl = e->flags;
            if (!(fl & 4)) {
                goto skip;
            }
            if (fl & 8) {
            skip:
                do { mtx++; } while (0);
                do { vtx++; } while (0);
                e++;
            } else {
                s32 r, b, gv;
                u32 col, col2;
                u16 hw;
                *(Mat32 *)&mat = *(Mat32 *)&k_gte_identity_mtx;
                gte_rot_matrix_x(g_shadow_rot_x, &mat);
                gte_rot_matrix_y(g_shadow_rot_y, &mat);
                gte_rot_matrix_z(g_shadow_rot_z, &mat);
                gte_rot_matrix_y(e->ry, &mat);
                mat.t.vx = e->x;
                mat.t.vy = e->y - 6;
                mat.t.vz = e->z;
                hw = e->half_w;
                do { (*vtx)[0].x = -hw; } while (0);
                (*vtx)[1].x = hw;
                (*vtx)[2].x = hw;
                (*vtx)[3].x = -hw;
                (*vtx)[0].z = -e->half_h;
                (*vtx)[1].z = -e->half_h;
                (*vtx)[2].z = e->half_h;
                (*vtx)[3].z = e->half_h;
                if (e->color.rgba.mode == 0) {
                    s32 c;
                    c = e->color.rgba.r;
                    if ((u8)c > SHADOW_COL_BAND_HI) {
                        r = SHADOW_COL_MAX - c;
                    } else if ((u8)c > SHADOW_COL_BAND_LO) {
                        r = SHADOW_COL_BAND_HI - c;
                    } else {
                        r = SHADOW_COL_BAND_LO - c;
                    }
                    c = e->color.rgba.g;
                    if ((u8)c > SHADOW_COL_BAND_HI) {
                        gv = SHADOW_COL_MAX - c;
                    } else if ((u8)c > SHADOW_COL_BAND_LO) {
                        gv = SHADOW_COL_BAND_HI - c;
                    } else {
                        gv = SHADOW_COL_BAND_LO - c;
                    }
                    c = e->color.rgba.b;
                    if ((u8)c > SHADOW_COL_BAND_HI) {
                        b = SHADOW_COL_MAX - c;
                    } else if ((u8)c > SHADOW_COL_BAND_LO) {
                        b = SHADOW_COL_BAND_HI - c;
                    } else {
                        b = SHADOW_COL_BAND_LO - c;
                    }
                } else {
                    r = SHADOW_COL_ALT_BASE - e->color.rgba.r;
                    gv = SHADOW_COL_ALT_BASE - e->color.rgba.g;
                    b = SHADOW_COL_ALT_BASE - e->color.rgba.b;
                }
                col = (r << 24) | ((gv & BYTE_MASK) << 16) | ((b & BYTE_MASK) << 8);
                col2 = col | SHADOW_ALPHA_OPAQUE;
                if (e->color.rgba.mode == 0) {
                    GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_SETPRIMCOLOR_HI, col | SHADOW_ALPHA_HALF);
                } else {
                    GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_SETPRIMCOLOR_HI, col | e->color.rgba.r);
                }
                (*vtx)[0].cn.col = col2;
                (*vtx)[1].cn.col = col2;
                (*vtx)[2].cn.col = col2;
                (*vtx)[3].cn.col = col2;
                pos = mat.t;
                if (geom2d_point_in_quad(&pos, RE2_PTR(void, room_light)) != 0) {
                    gte_mtx_to_n64_mtx(&mat, mtx);
                    GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_MTX_PUSH_MODELVIEW, RE2_PTR_ADDR(mtx));
                    GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_VTX_QUAD_4, RE2_PTR_ADDR(vtx));
                    GBI(RE2_PTR_POSTINC(((KinGameStateView *)g_game_state)->gdl_cells[0x18204 / 4], Gfx), GBI_TRI2_QUAD_HI, GBI_TRI2_QUAD_LO);
                }
                e++;
                mtx++;
                vtx++;
            }
            i--;
        } while (i != 0);
    }
}

void shadow_set_slot_color(ShadowSlot *slot, s32 color_rgb) {
    slot->color.color_word = slot->color.rgba.mode | color_rgb;
}

void shadow_post_render_noop(void *tex_slot, s32 tex_page, s32 flags, s32 clut_id) {
    (void)tex_slot;
    (void)tex_page;
    (void)flags;
    (void)clut_id;
}

void actor_scroll_part_tex_uv(Re2Actor *actor, s32 du, s32 dv, s32 mat_id) {
    if (mat_id >= 0) {
        TexScrollModel *s = RE2_PTR_GET(actor->model, TexScrollModel);
        TexScrollPart *e = RE2_PTR_GET(s->hdr_c, TexScrollPart);
        s32 cnt = s->hdr_a;
        for (;;) {
            cnt--;
            if (cnt == -1) {
                return;
            }
            if (RE2_PTR_GET(e->hdr_e, TexScrollMat)->hdr_e == mat_id) {
                s32 n = e->slot_flg;
                KinN64Vtx *v = RE2_PTR_GET(e->hdr_a, KinN64Vtx);
                while (--n != -1) {
                    v->tc0 += du << 8;
                    v->tc1 += dv << 8;
                    v++;
                }
            }
            e++;
        }
    }
}

void ik_update_head_look_at(Re2Actor *actor, s16 actor_yaw) {

    Re2SVec aim_rot;
    Re2Vec target_pos;
    Re2Actor *target;
    Re2PartsWork *p;
    s16 s2;
    s16 lim;
    s16 step;
    s16 *cur;

    if (actor->ik_flg & IK_FLAG_DISABLED) {
        return;
    }

    target = RE2_PTR_GET(actor->hit_col_ptr, Re2Actor);
    {
        Re2PartsWork *tp;
        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[actor->head_part_idx];
        s2 = RE2_PTR_GET(actor->parts, Re2PartsWork)[0].rot_y_5a;
        tp = &RE2_PTR_GET(target->parts, Re2PartsWork)[target->head_part_idx];
        target_pos = *(Re2Vec *)&tp->world_x;
    }

    if (actor->ik_flg & IK_FLAG_CUSTOM_TARGET) {
        s32 vx, vy;
        vy = actor->neck_y;
        target_pos.vy = vy;
        vx = actor->neck_x;
        target_pos.vx = vx;
        target_pos.vz = actor->neck_z;
        if ((u16)vy == IK_TARGET_ACTOR_SENTINEL) {
            Re2Actor *o = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[vx], Re2Actor);
            Re2PartsWork *tp = &RE2_PTR_GET(o->parts, Re2PartsWork)[o->head_part_idx];
            if (vx == IK_TARGET_SELF_IDX) {
                tp = &RE2_PTR_GET(actor->parts, Re2PartsWork)[actor->head_part_idx];
            }
            target_pos = *(Re2Vec *)&tp->world_x;
        }
    }

    ik_calc_aim_yaw_pitch(&p->world_x, &target_pos, &aim_rot, actor_yaw + s2);

    if (actor->ik_flg & IK_FLAG_DIRECT_ANGLE) {
        aim_rot.vx = 0;
        aim_rot.vy = s2 + (actor->neck_y + actor_yaw);
        aim_rot.vz = actor->neck_z;
    }

    if (actor->ik_flg & IK_FLAG_SHAKE_YAW) {
        if (actor->neck_z == 0) {
            s16 tmp = actor_yaw - ANGLE_11_25;
            actor->neck_z = 1;
            actor->neck_y = s2 + (p->ik_limit_c + tmp);
        }
        aim_rot.vy = actor->neck_y;
    }

    if (actor->ik_flg & IK_FLAG_LOCK_YAW) {
        aim_rot.vy = s2 + (actor_yaw + p->rot_y_5a);
    }

    if (actor->ik_flg & IK_FLAG_LOCK_PITCH) {
        aim_rot.vz = p->rot_z;
    }

    if (actor == target && !(actor->ik_flg & IK_FLAG_FAST_STEP)) {
        aim_rot.vy = s2 + (actor_yaw + p->rot_y_5a);
        aim_rot.vz = p->rot_z;
    }

    step = p->cur_rot_z;
    lim = p->ik_limit_c;
    if (actor->ik_flg & IK_FLAG_FAST_STEP) {
        step = ((u8 *)&p->gravity_y)[0];
    }

    {
        s32 diff = aim_rot.vy - actor_yaw - s2;
        if (((diff + lim) & ANGLE_MASK) > (lim * 2)) {
            if (diff & ANGLE_180) {
                aim_rot.vy = (actor_yaw + s2) - lim;
            } else {
                aim_rot.vy = lim + (actor_yaw + s2);
            }
        }
    }

    cur = &p->col_ofs_x;
    {
        s16 d = ((aim_rot.vy - (p->col_ofs_x + (s2 + (actor_yaw + p->rot_y_5a)))) + step) & ANGLE_MASK;
        p->col_ofs_x -= step;
        if (!(d & ANGLE_180)) {
            p->col_ofs_x += (u16)(step << 1);
        }
        if (d < (step * 2)) {
            p->col_ofs_x = aim_rot.vy - (s2 + (actor_yaw + p->rot_y_5a));
            if (actor->ik_flg & IK_FLAG_SHAKE_YAW) {
                s32 t, u, r;
                actor->neck_x--;
                if (actor->neck_x == 0) {
                    actor->ik_flg = IK_FLAG_LOCK_BOTH;
                }
                t = actor_yaw + ANGLE_11_25;
                u = actor->neck_y - t;
                r = s2 - u;
                actor->neck_y = s2 + (actor_yaw + r);
            }
        }
    }
    p->rot_y_5a += *cur;

    if (actor->ik_flg & IK_FLAG_NOD_PITCH) {
        if (actor->neck_z == 0) {
            actor->neck_z = 1;
            actor->neck_y = p->ik_limit_d;
        }
        aim_rot.vz = actor->neck_y;
    }

    step = p->ang_vel_x;
    lim = p->ik_limit_d;
    if (actor->ik_flg & IK_FLAG_FAST_STEP) {
        step = ((u8 *)&p->gravity_y)[1];
    }

    if (((aim_rot.vz + lim) & ANGLE_MASK) > (lim * 2)) {
        if (aim_rot.vz & ANGLE_180) {
            aim_rot.vz = -lim;
        } else {
            aim_rot.vz = lim;
        }
    }

    cur = &p->vel_y;
    {
        s16 d = ((aim_rot.vz - (p->rot_z + p->vel_y)) + step) & ANGLE_MASK;
        p->vel_y -= step;
        if (!(d & ANGLE_180)) {
            p->vel_y += (u16)(step << 1);
        }
        if (d < (step * 2)) {
            p->vel_y = aim_rot.vz - p->rot_z;
            if (actor->ik_flg & IK_FLAG_NOD_PITCH) {
                if (aim_rot.vz != 0) {
                    actor->neck_x--;
                    if (actor->neck_x == 0) {
                        actor->ik_flg = IK_FLAG_LOCK_BOTH;
                    }
                    actor->neck_y = 0;
                }
                if ((actor->ik_flg & IK_FLAG_NOD_PITCH) && aim_rot.vz == 0) {
                    actor->neck_y = p->ik_limit_d;
                }
            }
        }
    }

    p->rot_z += *cur;
    gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
    p->rot_y_5a -= p->col_ofs_x;
    p->rot_z -= *cur;
}

void ik_update_head_yaw_only(Re2Actor *actor, s16 actor_yaw) {

    Re2SVec aim_rot;
    Re2Vec target_pos;
    Re2Actor *other;
    Re2PartsWork *base;
    Re2PartsWork *p;
    Re2PartsWork *op;
    s16 base_y;
    s16 sum_y;
    u16 spd;
    s16 lim;
    s32 diff;
    u16 cur;
    s16 next_cur;
    s16 delta;
    s32 delta_mod;

    if (actor->ik_flg & IK_FLAG_DISABLED) {
        return;
    }
    base = RE2_PTR_GET(actor->parts, Re2PartsWork);
    p = &base[actor->head_part_idx];
    other = RE2_PTR_GET(actor->target_actor, Re2Actor);
    base_y = (u16)base->rot_y_5a;
    sum_y = actor_yaw + base_y;
    op = &RE2_PTR_GET(other->parts, Re2PartsWork)[other->head_part_idx];
    target_pos = *(Re2Vec *)&op->world_x;
    ik_calc_aim_yaw_pitch(&p->world_x, &target_pos, &aim_rot, sum_y);
    if (actor->ik_flg & IK_FLAG_LOCK_YAW) {
        aim_rot.vy = base_y + (actor_yaw + (u16)p->rot_y_5a);
    }
    if (actor == other) {
        s16 y = base_y + (actor_yaw + (u16)p->rot_y_5a);
        aim_rot.vz = 0;
        aim_rot.vy = y;
    }
    spd = (u16)p->cur_rot_z;
    lim = (u16)p->ik_limit_c;
    if (actor->ik_flg & IK_FLAG_FAST_STEP) {
        spd = ((u8 *)&p->gravity_y)[0];
    }
    diff = (aim_rot.vy - actor_yaw) - base_y;
    if (((diff + lim) & ANGLE_MASK) > lim * 2) {
        if (diff & ANGLE_180) {
            aim_rot.vy = sum_y - lim;
        } else {
            aim_rot.vy = lim + sum_y;
        }
    }
    {
        u16 py = (u16)p->rot_y_5a;
        cur = (u16)p->col_ofs_x;
        next_cur = cur - spd;
        delta = spd + (aim_rot.vy - (cur + (base_y + (actor_yaw + py))));
        delta_mod = delta & ANGLE_MASK;
        p->col_ofs_x = next_cur;
        if (!(delta & ANGLE_180)) {
            p->col_ofs_x = next_cur + spd * 2;
        }
        if (delta_mod < ((s16)spd * 2)) {
            p->col_ofs_x = aim_rot.vy - (base_y + (actor_yaw + (u16)p->rot_y_5a));
        }
    }
    p->rot_y_5a += (u16)p->col_ofs_x;
    gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
    p->rot_y_5a -= (u16)p->col_ofs_x;
}

void ik_calc_head_yaw_offset(Re2Actor *actor, s16 actor_yaw, u16 *out_yaw_ofs) {

    Re2SVec aim_rot;
    Re2Vec target_pos;
    Re2Actor *other;
    Re2PartsWork *base;
    Re2PartsWork *p;
    Re2PartsWork *op;
    s16 base_y;
    u16 spd;
    s16 lim;
    s32 diff;
    u16 cur;
    s16 next_cur;
    s16 delta;
    s32 delta_mod;
    u32 idx;

    if (actor->ik_flg & IK_FLAG_DISABLED) {
        return;
    }
    other = RE2_PTR_GET(actor->target_actor, Re2Actor);
    idx = actor->head_part_idx;
    base = RE2_PTR_GET(actor->parts, Re2PartsWork);
    base_y = (u16)base->rot_y_5a;
    op = &RE2_PTR_GET(other->parts, Re2PartsWork)[other->head_part_idx];
    p = &base[idx];
    target_pos = *(Re2Vec *)&op->world_x;
    ik_calc_aim_yaw_pitch(&p->world_x, &target_pos, &aim_rot, (s16)(actor_yaw + base_y));
    if (actor->ik_flg & IK_FLAG_LOCK_YAW) {
        aim_rot.vy = base_y + (actor_yaw + (u16)p->rot_y_5a);
    }
    if (actor == other) {
        s16 y = base_y + (actor_yaw + (u16)p->rot_y_5a);
        aim_rot.vz = 0;
        aim_rot.vy = y;
    }
    spd = (u16)p->cur_rot_z;
    lim = (u16)p->ik_limit_c;
    if (actor->ik_flg & IK_FLAG_FAST_STEP) {
        spd = ((u8 *)&p->gravity_y)[0];
    }
    diff = (aim_rot.vy - actor_yaw) - base_y;
    if (((diff + lim) & ANGLE_MASK) > lim * 2) {
        if (diff & ANGLE_180) {
            aim_rot.vy = (actor_yaw + base_y) - lim;
        } else {
            aim_rot.vy = lim + (actor_yaw + base_y);
        }
    }
    {
        u16 py = (u16)p->rot_y_5a;
        cur = (u16)p->col_ofs_x;
        next_cur = cur - spd;
        delta = spd + (aim_rot.vy - (cur + (base_y + (actor_yaw + py))));
        delta_mod = delta & ANGLE_MASK;
        p->col_ofs_x = next_cur;
        if (!(delta & ANGLE_180)) {
            p->col_ofs_x = next_cur + spd * 2;
        }
        if (delta_mod < ((s16)spd * 2)) {
            p->col_ofs_x = aim_rot.vy - (base_y + (actor_yaw + (u16)p->rot_y_5a));
        }
    }
    *out_yaw_ofs = (u16)p->col_ofs_x;
}

void ik_calc_aim_yaw_pitch(void *src_ptr, void *dst_ptr, void *out_ptr, s16 base_yaw) {

    KinVec3i *src = src_ptr;
    KinVec3i *dst = dst_ptr;
    Re2SVec *out_rot = out_ptr;
    s32 dx = dst->x - src->x;
    s32 dz = dst->z - src->z;
    s32 dy = src->y - dst->y;
    s32 dist = gte_sqrt_u32(dx * dx + dz * dz);

    if (dz != 0) {
        u32 m = dz & S32_SIGN_BIT;
        s32 b = (m == 0);
        out_rot->vy = (b << 11) + ANGLE_90;
    }
    if (dx != 0) {
        s32 a = ANGLE_360 - gte_ratan((dz << FX_SHIFT) / dx);
        out_rot->vy = (a - (((u32)dx >> 20) & ANGLE_180)) & ANGLE_MASK;
    }
    if (dy != 0) {
        u32 m = dy & S32_SIGN_BIT;
        s32 b = (m == 0);
        out_rot->vz = (b << 11) + ANGLE_270;
    }
    if (dist != 0) {
        out_rot->vz = (ANGLE_360 - gte_ratan((dy << FX_SHIFT) / dist)) & ANGLE_MASK;
    }
}

void ik_update_ponytail_part9(Re2Actor *actor) {

    Re2Matrix st[4];
    Re2PartsWork *p;
    Re2PartsWork *p1;
    s16 ang;

    p = RE2_PTR_GET(actor->parts, Re2PartsWork);
    gte_rot_matrix_yxz(&actor->rot_x, actor->root_mtx);
    p1 = p;
    p += 9;
    gte_comp_matrix_asm(actor->root_mtx, p1->local_mtx, &st[1]);
    ang = actor->rot_y.u + (u16)p1->rot_y_5a;
    p1->rot_z &= ANGLE_MASK;
    ik_step_pendulum_spring(p, &st[1], IK_PONYTAIL_LEN, 0, IK_PONYTAIL_STIFF_A, 4, 0, IK_PONYTAIL_LEN, 0, IK_PONYTAIL_STIFF_B, 4, 0, ang);
}

void ik_step_hair_chain_segment(Re2Actor *actor, s32 seg_idx, s16 base_yaw) {

    Re2Vec pad_v;
    Re2Vec v0;
    Re2SVec sv0;
    Re2SVec pad_sv;
    Re2Matrix mat;
    Re2SVec sv1;
    Re2Vec v1;
    Re2SVec sv2;
    Re2Vec v2;
    IkHairChainParam *tbl;
    Re2PartsWork *parts;
    Re2PartsWork *cur;
    Re2PartsWork *prev;
    Re2Matrix *m_cur;
    Re2Matrix *m_prev;
    s32 *t_cur;
    u16 base_rot;
    s32 ang;

    tbl = RE2_PTR_GET(k_ik_hair_chain_tables[seg_idx], IkHairChainParam);
    parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
    cur = &parts[seg_idx + IK_HAIR_CHAIN_BASE_PART];
    if (tbl->param_c == 0) {
        prev = &parts[8];
        base_rot = parts[0].rot_z + prev->rot_z;
    } else {
        prev = &parts[seg_idx + IK_HAIR_CHAIN_PREV_PART];
        base_rot = prev->rot_z;
    }

    m_cur = (Re2Matrix *)cur->world_mtx;
    m_prev = (Re2Matrix *)prev->world_mtx;
    sv1.vx = tbl->seg_len_x * IK_GTE_VEC_PRESCALE;
    sv1.vy = tbl->seg_len_y * IK_GTE_VEC_PRESCALE;
    sv1.vz = 0;
    gte_apply_matrix_asm(m_cur, &sv1, &v1);
    t_cur = m_cur->t;
    v1.vx = (v1.vx >> 4) + t_cur[0];
    v1.vy = (v1.vy >> 4) + t_cur[1];
    v1.vz = (v1.vz >> 4) + t_cur[2];

    sv0.vx = (u16)cur->local_tx * IK_GTE_VEC_PRESCALE;
    sv0.vy = (u16)cur->local_ty * IK_GTE_VEC_PRESCALE;
    sv0.vz = (u16)cur->local_tz * IK_GTE_VEC_PRESCALE;
    gte_apply_matrix_asm(m_prev, &sv0, &v0);
    t_cur[0] = v0.vx = (v0.vx >> 4) + m_prev->t[0];
    t_cur[1] = v0.vy = (v0.vy >> 4) + m_prev->t[1];
    t_cur[2] = v0.vz = (v0.vz >> 4) + m_prev->t[2];

    sv2.vx = ((u16)v1.vx - (u16)v0.vx) * IK_GTE_VEC_PRESCALE;
    sv2.vy = ((u16)v1.vy - (u16)v0.vy) * IK_GTE_VEC_PRESCALE;
    sv2.vz = ((u16)v1.vz - (u16)v0.vz) * IK_GTE_VEC_PRESCALE;
    mat = k_gte_identity_mtx;
    gte_rot_matrix_y(-base_yaw, &mat);
    gte_apply_matrix_asm(&mat, &sv2, &v2);

    {
        s32 tmp = (s32)(fmath_atan2f((f32)v2.vy, (f32)v2.vx) * RAD_TO_ANGLE_SCALE_F);
        ang = ((tbl->rest_ang + (s16)base_rot) - tmp) & ANGLE_MASK;
    }
    if (ang > ANGLE_180) {
        ang -= ANGLE_360;
    }
    if (ang > tbl->max_ang) {
        ang = tbl->max_ang;
    }
    if (ang < tbl->local_mtx) {
        ang = tbl->local_mtx;
    }
    cur->rot_z = (base_rot - ang) + (ang >> 4);
    cur->rot_x = 0;
    cur->rot_y_5a = base_yaw;
    gte_rot_matrix_zyx(&cur->rot_x, m_cur);
}

void ik_update_hair_chain_all(Re2Actor *actor) {

    Re2Matrix st[4];
    Re2PartsWork *p1;
    Re2PartsWork *p2;
    s16 ang;

    p1 = RE2_PTR_GET(actor->parts, Re2PartsWork);
    p2 = (Re2PartsWork *)((u8 *)p1 + (IK_HAIR_PART_OFS | ((RE2_PTR_ADDR(p1) << 1) & 1U)));
    if (!(actor->be_flg & IK_ACTOR_SKIP_ROOT_MTX_FLAG)) {
        gte_rot_matrix_yxz(&actor->rot_x, actor->root_mtx);
    }
    gte_comp_matrix_asm(actor->root_mtx, p1->local_mtx, &st[1]);
    do {
        gte_comp_matrix_asm(&st[1], p2->local_mtx, p2->world_mtx);
    } while (0);
    ang = (u16)p2->rot_y_5a + (actor->rot_y.u + (u16)p1->rot_y_5a);
    p1->rot_z &= ANGLE_MASK;
    if (!(actor->ik_flg & IK_FLAG_DISABLED)) {
        ang += (u16)p2->col_ofs_x;
    }
    ik_step_hair_chain_segment(actor, 0, ang);
    ik_step_hair_chain_segment(actor, 1, ang);
    ik_step_hair_chain_segment(actor, 2, ang);
    ik_step_hair_chain_segment(actor, 3, ang);
}

void ik_update_coat_tail_part(Re2Actor *actor) {

    u8 pad[128];
    u8 *s1;
    Re2PartsWork *s2;
    u8 *s0;
    s16 ang;

    s2 = RE2_PTR_GET(actor->parts, Re2PartsWork);
    s1 = (u8 *)s2;
    s1 += IK_COAT_PART_OFS;
    if (!(actor->be_flg & IK_ACTOR_SKIP_ROOT_MTX_FLAG)) {
        gte_rot_matrix_yxz(&actor->rot_x, actor->root_mtx);
    }
    s0 = s2->world_mtx;
    gte_comp_matrix_asm(actor->root_mtx, s2->local_mtx, s0);
    ang = actor->rot_y.u + s2->rot_y_5a;
    s2->rot_z &= ANGLE_MASK;
    ik_step_pendulum_spring((Re2PartsWork *)s1, (Re2Matrix *)s0, IK_COAT_LEN_A, IK_COAT_GRAV_A, IK_COAT_STIFF_A, 4, 0, IK_COAT_LEN_B, 0, IK_COAT_STIFF_B, 6, 0, ang);
}

void ik_step_pendulum_spring(Re2PartsWork *bone, Re2Matrix *parent_mtx, s16 len_a, s16 grav_a, s16 stiff_a, s16 damp_a, s16 rest_a, s16 len_b, s16 grav_b, s16 stiff_b, s16 damp_b, s16 rest_b, s16 base_yaw) {



    Re2Matrix m1;
    IkPendulumSvec sv;
    Re2Vec v1;
    Re2Vec v2;
    Re2Vec v3;
    Re2Matrix m2;
    Re2Matrix m3;
    Re2Matrix *mat;
    s16 d;
    u8 *base;
    s16 ang1;
    s16 ang2;
    s32 tmp;

    RE2_BE_SET_SXY(sv.u, (s32)((u16)((IkPendulumSvec *)&bone->rot_x)->u.s.x + (u16)bone->vel_y) << 16,
                   (u16)((IkPendulumSvec *)&bone->rot_x)->u.s.x + (u16)bone->vel_y, 0);
    sv.z = (u16)((IkPendulumSvec *)&bone->rot_x)->z + (u16)bone->col_ofs_x;
    gte_rot_matrix_zyx(&sv, &m1);
    gte_rot_matrix_y(((IkPendulumSvec *)&bone->rot_x)->u.s.y, &m1);
    mat = (Re2Matrix *)bone->world_mtx;
    RE2_BE_SET_SXY(sv.u, (u16)len_a, 0, len_a);
    sv.z = 0;
    gte_apply_matrix_asm(&m1, &sv, &v1);
    d = len_b - len_a;
    v1.vx += mat->t[0];
    v2.vx = v1.vx + ((d * m1.m[0][1]) >> 12);
    v1.vy += mat->t[1];
    v2.vy = v1.vy + grav_b + ((d * m1.m[1][1]) >> 12);
    v1.vy += grav_a;
    v1.vz += mat->t[2];
    v2.vz = v1.vz + ((d * m1.m[2][1]) >> 12);
    sv.u.s.y = len_b;
    base = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, u8);
    gte_comp_matrix_asm(&g_player_world_mtx, base + 8, &m2);
    gte_comp_matrix_asm(&m2, base + IK_PENDULUM_LOCAL_MTX_OFS, base + IK_PENDULUM_WORLD_MTX_OFS);
    m2 = k_gte_identity_mtx;
    m2.t[0] = v1.vx;
    m2.t[1] = v1.vy;
    m2.t[2] = v1.vz;
    mirror_calc_rel_matrix(base + IK_PENDULUM_WORLD_MTX_OFS, &m2, &m3);
    sv.u.s.x = ((u16 *)&bone->local_tx)[1] * IK_GTE_VEC_PRESCALE;
    sv.u.s.y = ((u16 *)&bone->local_ty)[1] * IK_GTE_VEC_PRESCALE;
    sv.z = ((u16 *)&bone->local_tz)[1] * IK_GTE_VEC_PRESCALE;
    gte_apply_matrix_asm(parent_mtx, &sv, &v3);
    mat->t[0] = (v3.vx >> 4) + parent_mtx->t[0];
    mat->t[1] = (v3.vy >> 4) + parent_mtx->t[1];
    mat->t[2] = (v3.vz >> 4) + parent_mtx->t[2];
    m1 = k_gte_identity_mtx;
    gte_rot_matrix_y(-((IkPendulumSvec *)&bone->rot_x)->u.s.y, &m1);
    sv.u.s.x = ((u16)mat->t[0] - (u16)v1.vx) * 4;
    sv.u.s.y = ((u16)mat->t[1] - (u16)v1.vy) * 4;
    sv.z = ((u16)mat->t[2] - (u16)v1.vz) * 4;
    gte_apply_matrix_asm(&m1, &sv, &v3);
    ang1 = ik_atan2_pitch(v3.vx, v3.vy);
    sv.u.s.x = ((u16)mat->t[0] - (u16)v2.vx) * 4;
    sv.u.s.x = ((u16)mat->t[1] - (u16)v2.vy) * 4;
    sv.z = ((u16)mat->t[2] - (u16)v2.vz) * 4;
    gte_rot_matrix_z(-(((IkPendulumSvec *)&bone->rot_x)->z + bone->col_ofs_x), &m1);
    gte_apply_matrix_asm(&m1, &sv, &v3);
    ang2 = ik_atan2_roll(v3.vz * -1, v3.vy);
    {
        s32 s = gte_rsin(ang1 - rest_a);
        s32 q = bone->col_ofs_x / damp_a;
        s32 d1 = (stiff_a * s) >> FX_SHIFT;
        tmp = (u16)bone->col_ofs_x - q - d1;
    }
    bone->col_ofs_x = tmp & ANGLE_MASK;
    if (tmp & ANGLE_180) {
        bone->col_ofs_x -= ANGLE_360;
    }
    tmp = ((u16)bone->vel_y - (bone->vel_y / damp_b)) - ((stiff_b * gte_rsin(ang2 - rest_b)) >> FX_SHIFT);
    bone->vel_y = tmp & ANGLE_MASK;
    if (tmp & ANGLE_180) {
        bone->vel_y -= ANGLE_360;
    }
    ((IkPendulumSvec *)&bone->rot_x)->z = ang1;
    RE2_BE_SET_SXY(((IkPendulumSvec *)&bone->rot_x)->u, (s32)ang2 << 16, ang2, 0);
    m1 = k_gte_identity_mtx;
    gte_rot_matrix_zyx(&bone->rot_x, mat);
    ((IkPendulumSvec *)&bone->rot_x)->u.s.y = base_yaw;
    gte_rot_matrix_y(base_yaw, mat);
}

s16 ik_atan2_pitch(s16 dx, s16 dy) {
    s32 x = dx;
    s32 bit = x & S32_SIGN_BIT;
    s32 is_pos = (bit == 0);
    s32 ret = (is_pos << 11) + ANGLE_270;
    s32 y = -dy;

    if (y != 0) {
        s32 v = gte_ratan((x << FX_SHIFT) / y);
        if (y < 0) {
            if (((u32)y << 1) & 1U) {
                v = 1;
            }
            ret = v + ANGLE_180;
        } else {
            if (((u32)y << 2) & 1U) {
                v = 2;
            }
            ret = v;
        }
        if (((u32)y << 3) & 1U) {
            ret += v;
        }
    }
    return ret;
}

static inline s32 sext16(s32 a) { return (s16)a; }

s16 ik_atan2_roll(s16 dz, s16 dy) {
    s32 x = dz;
    s32 t = (((u32)x & (S32_SIGN_BIT_U | (((u32)x << 1) & 1U))) == 0);
    s16 r = (t << 11) | ANGLE_90;
    s32 s0 = -dy;
    if (s0 != 0) {
        s32 v = gte_ratan((x << FX_SHIFT) / s0);
        r = v;
        if (s0 < 0) {
            r = -sext16(v);
        }
    }
    return r;
}

void actor_load_room_event_anim(void) {

    RE2_PTR_CELL(u16) *tbl;

    if (((Re2GameState *)g_game_state)->status_flg < 0) {
        tbl = RE2_PTR_GET(k_actor_room_event_anim_scen_b, RE2_PTR_CELL(u16));
    } else {
        tbl = RE2_PTR_GET(k_actor_room_event_anim_scen_a, RE2_PTR_CELL(u16));
    }
    if (RE2_PTR_GET(tbl[((Re2GameState *)g_game_state)->stage_no], u16)[((Re2GameState *)g_game_state)->room_no] != INVALID_IDX_U16) {
        RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, KinRdtHeader)->room_anim_ptr.s = ((Re2GameState *)g_game_state)->morph_pool_ptr;
        ((Re2GameState *)g_game_state)->morph_pool_ptr = RE2_PTR_ADDR(rom_load_paired_bundle(RE2_PTR_GET(tbl[((Re2GameState *)g_game_state)->stage_no], u16)[((Re2GameState *)g_game_state)->room_no], RE2_PTR(u32, ((Re2GameState *)g_game_state)->morph_pool_ptr)));
    }
}

void actor_bind_room_event_anim(void) {

    u8 *base = RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, KinRdtHeader)->room_anim_ptr.p, u8);

    if (base != NULL) {
        Pair8 *tbl = (Pair8 *)(base + *(s32 *)base);
        u8 cnt = RE2_U32_B3(base + 4);
        u8 idx = 0;
        do {
            u32 *entry = (u32 *)(base + tbl->a);
            u32 mask = *entry;

            if (((Re2GameState *)g_game_state)->status_flg & GAME_STATUS_ALT_FLAG) {
                if (mask & S32_SIGN_BIT_U) {
                    RE2_PTR_SET(((Re2GameState *)g_game_state)->evt_anim_tbl, void, entry + 1);
                    RE2_PTR_SET(((Re2GameState *)g_game_state)->evt_anim_data, void, base + tbl->b);
                }
            } else {
                if (mask & 1) {
                    RE2_PTR_SET(((Re2GameState *)g_game_state)->evt_anim_tbl, void, entry + 1);
                    RE2_PTR_SET(((Re2GameState *)g_game_state)->evt_anim_data, void, base + tbl->b);
                }
            }
            mask >>= 1;
            while (mask != 0) {
                if (mask & 1) {
                    if (RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[idx + 1], Re2Actor)->be_flg & 1) {
                        RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[idx + 1], Re2Actor)->extra_anim_hdr = RE2_PTR_ADDR(entry + 1);
                        RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[idx + 1], Re2Actor)->extra_anim_bank = RE2_PTR_ADDR(base + tbl->b);
                    }
                }
                mask >>= 1;
                idx++;
            }
            tbl++;
            idx = 0;
        } while (--cnt != 0);
    }
}

void actor_set_defeated_flag(Re2Actor *actor) {

    if (((Re2GameState *)g_game_state)->stage_no >= 3) {
        bitflag_set(&g_enemy_defeated_flags_b, actor->defeated_bit_idx);
    } else if (((Re2GameState *)g_game_state)->status_flg & GAME_STATUS_ALT_FLAG) {
        bitflag_set(&g_enemy_defeated_flags_b, actor->defeated_bit_idx);
    } else {
        bitflag_set(&g_enemy_defeated_flags_a, actor->defeated_bit_idx);
    }
}

Re2SVec *skin_init_torso_limb_joints(Re2Actor *actor, Re2SVec *buf_cursor) {
    return skin_alloc_joint_blend_bufs(actor, RE2_PTR_GET(actor->parts, Re2PartsWork), (SkinJointBlendBuf *)&k_skin_joint_pelvis_l_leg,
        skin_alloc_joint_blend_bufs(actor, RE2_PTR_GET(actor->parts, Re2PartsWork), (SkinJointBlendBuf *)&k_skin_joint_pelvis_r_leg,
        skin_alloc_joint_blend_bufs(actor, RE2_PTR_GET(actor->parts, Re2PartsWork), (SkinJointBlendBuf *)&k_skin_joint_torso_l_arm,
        skin_alloc_joint_blend_bufs(actor, RE2_PTR_GET(actor->parts, Re2PartsWork), (SkinJointBlendBuf *)&k_skin_joint_torso_r_arm,
        skin_alloc_joint_blend_bufs(actor, RE2_PTR_GET(actor->parts, Re2PartsWork), (SkinJointBlendBuf *)&k_skin_joint_pelvis_torso, buf_cursor)))));
}

void skin_update_and_draw_torso(Re2Actor *actor) {

    u8 pad[32];
    Re2PartsWork *parts;
    u8 *actor_mtx;
    u8 *torso_mtx;
    u8 *root_mtx;

    actor_mtx = actor->root_mtx;
    parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
    gte_rot_matrix_yxz(&actor->rot_x, actor_mtx);
    root_mtx = parts[0].world_mtx;
    gte_comp_matrix_asm(actor_mtx, parts[0].local_mtx, root_mtx);
    torso_mtx = parts[1].world_mtx;
    gte_comp_matrix_asm(root_mtx, parts[1].local_mtx, torso_mtx);
    gte_comp_matrix_asm(torso_mtx, parts[2].local_mtx, parts[2].world_mtx);
    gte_comp_matrix_asm(torso_mtx, parts[5].local_mtx, parts[5].world_mtx);
    gte_comp_matrix_asm(root_mtx, parts[9].local_mtx, parts[9].world_mtx);
    gte_comp_matrix_asm(root_mtx, parts[12].local_mtx, parts[12].world_mtx);
    skin_blend_joint_vertices(actor, parts, (SkinJointBlendBuf *)&k_skin_joint_pelvis_torso);
    skin_blend_joint_vertices(actor, parts, (SkinJointBlendBuf *)&k_skin_joint_torso_r_arm);
    skin_blend_joint_vertices(actor, parts, (SkinJointBlendBuf *)&k_skin_joint_torso_l_arm);
    skin_blend_joint_vertices(actor, parts, (SkinJointBlendBuf *)&k_skin_joint_pelvis_r_leg);
    skin_blend_joint_vertices(actor, parts, (SkinJointBlendBuf *)&k_skin_joint_pelvis_l_leg);
    skin_submit_root_part_dl(actor);
}

Re2SVec *skin_init_single_joint_part(Re2Actor *actor, Re2SVec *buf_cursor) {
    return skin_alloc_joint_blend_bufs(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[2], (SkinJointBlendBuf *)&k_skin_joint_r_elbow, buf_cursor);
}

void skin_update_and_draw_part(Re2Actor *actor) {
    Re2PartsWork *part;

    part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[2];
    skin_blend_joint_vertices(actor, part, (SkinJointBlendBuf *)&k_skin_joint_r_elbow);
    skin_submit_scaled_part_dl(actor, part);
}

s32 skin_init_passthrough(s32 actor_unused, s32 buf_cursor) {
    return buf_cursor;
}

void skin_draw_with_mirror_check(Re2Actor *actor) {

    Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);

    skin_blend_joint_vertices(actor, p, (SkinJointBlendBuf *)&k_skin_joint_mirror_torso);
    skin_submit_scaled_part_dl(actor, p);
    if ((((Re2GameState *)g_game_state)->status_flg & GAME_STATUS_MIRROR_ROOM_FLAG) &&
        (((Re2GameState *)g_game_state)->mirror_axis == 2 || mirror_is_point_visible(RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->cam_list, u8) + (((Re2GameState *)g_game_state)->cam_id << 5), ((Re2GameState *)g_game_state)->mirror_axis, &actor->pos_x))) {
        Re2Matrix saved;
        void *old_p;

        mirror_clone_actor_parts(actor);
        old_p = RE2_PTR_GET(actor->parts, void);
        RE2_PTR_SET(actor->parts, void, RE2_PTR_GET(actor->skin_buf_ptr, void));
        skin_blend_joint_vertices(actor, p, (SkinJointBlendBuf *)&k_skin_joint_mirror_torso);
        saved = g_cam_view_mtx;
        g_cam_view_mtx = g_cam_mirror_view_mtx;
        skin_submit_scaled_part_dl(actor, RE2_PTR_GET(actor->parts, Re2PartsWork));
        g_cam_view_mtx = saved;
        RE2_PTR_SET(actor->parts, void, old_p);
    }
}

Re2SVec *skin_alloc_joint_blend_bufs(void *actor_unused, Re2PartsWork *part_actor, SkinJointBlendBuf *blend_buf, Re2SVec *out_cursor) {
    KinN64Vtx *sp[8];
    u32 cnt;
    SkinSrcModel *mdl;
    SkinSrcPart *p;
    u32 i;
    s32 *p1;
    s32 *p2;
    Re2SVec *dst;
    Re2SVec *off;
    u16 *idxp;

    cnt = blend_buf->count;
    RE2_PTR_SET(blend_buf->pos_buf_a, Re2SVec, out_cursor);
    out_cursor += cnt;
    RE2_PTR_SET(blend_buf->local_mtx, Re2SVec, out_cursor);
    out_cursor += cnt;
    RE2_PTR_SET(blend_buf->trans_x, Re2SVec, out_cursor);
    out_cursor += cnt;
    RE2_PTR_SET(blend_buf->trans_y, Re2SVec, out_cursor);
    out_cursor += cnt;
    mdl = RE2_PTR(SkinSrcModel, part_actor->vtx_ptr);
    if (RE2_PTR_GET(mdl->morph, s32) != NULL) {
        p1 = RE2_PTR_GET(mdl->morph, s32);
        p2 = p1;
        p = RE2_PTR_GET(mdl->parts, SkinSrcPart);
        for (i = 0; i < mdl->count; i++) {
            sp[i] = RE2_PTR_GET(p->verts, KinN64Vtx);
            p++;
        }
        for (; i < 8; i++) {
            sp[i] = NULL;
        }
        i = *p2++;
        dst = out_cursor;
        off = &blend_buf->world_mtx;
        idxp = RE2_PTR_GET(blend_buf->blend_idx_tbl, u16);
        RE2_PTR_SET(blend_buf->param_c, Re2SVec, out_cursor);
        p1 += i + 1;
        i = cnt;
        out_cursor += i;
        do {
            SkinGroupPair *e2 = RE2_PTR(SkinGroupPair, (u32)(((SkinGroupPair *)p2)[*idxp].vtx_idx * 4) + RE2_PTR_ADDR(p1));
            KinN64Vtx *v = &sp[e2->part_idx][e2->vtx_idx];
            idxp += 2;
            dst->vx = v->x + off->vx;
            dst->vy = v->y + off->vy;
            dst->vz = v->z + off->vz;
            dst++;
        } while (--i != 0);

        i = cnt;
        dst = out_cursor;
        off = &blend_buf->pos_y;
        RE2_PTR_SET(blend_buf->trans_z, Re2SVec, out_cursor);
        out_cursor += i;
        idxp = RE2_PTR_GET(blend_buf->blend_idx_tbl, u16);
        do {
            SkinGroupPair *e2 = RE2_PTR(SkinGroupPair, (u32)(((SkinGroupPair *)p2)[*idxp].vtx_idx * 4) + RE2_PTR_ADDR(p1));
            KinN64Vtx *v = &sp[e2->part_idx][e2->vtx_idx];
            idxp += 2;
            dst->vx = v->x + off->vx;
            dst->vy = v->y + off->vy;
            dst->vz = v->z + off->vz;
            dst++;
        } while (--i != 0);

        i = cnt;
        dst = out_cursor;
        RE2_PTR_SET(blend_buf->slot_param, Re2SVec, out_cursor);
        out_cursor += i;
        idxp = RE2_PTR_GET(blend_buf->blend_idx_tbl, u16);
        do {
            SkinGroupPair *e2 = RE2_PTR(SkinGroupPair, (u32)(((SkinGroupPair *)p2)[*idxp].vtx_idx * 4) + RE2_PTR_ADDR(p1));
            KinN64Vtx *v = &sp[e2->part_idx][e2->vtx_idx];
            idxp += 2;
            dst->vx = off->vx + (v->cn.n.nx * SKIN_NORMAL_SHIFT_SCALE);
            dst->vy = off->vy + (v->cn.n.ny * SKIN_NORMAL_SHIFT_SCALE);
            dst->vz = off->vz + (v->cn.n.nz * SKIN_NORMAL_SHIFT_SCALE);
            dst++;
        } while (--i != 0);
    }
    return out_cursor;
}

void skin_blend_joint_vertices(Re2Actor *actor, Re2PartsWork *model_actor, SkinJointBlendBuf *blend_cfg) {

    RE2_PTR_CELL(u8) bufs[8];
    Re2SVec pos0;
    Re2SVec norm0;
    Re2SVec pos1;
    Re2SVec norm1;
    u32 *base;
    u8 *src0;
    SkinSrcModel *info;
    u32 *hdr;
    u32 i;

    info = RE2_PTR(SkinSrcModel, model_actor->vtx_ptr);
    if (RE2_PTR_GET(info->morph, u32) != NULL) {
        u32 *src_ptrs = (u32 *)RE2_PTR_GET(info->parts, SkinSrcPart);
        base = RE2_PTR_GET(info->morph, u32);
        hdr = RE2_PTR_GET(info->morph, u32);
        i = 0;
        if (info->count != 0) {
            do {
                RE2_PTR_SET(bufs[i], u8, RE2_PTR(u8, *src_ptrs));
                src_ptrs += 4;
                i++;
            } while (i < info->count);
        }
        SKIN_BLEND_SCHED_GUARD(base, i)
        while (i < 8) {
            RE2_PTR_SET(bufs[i], u8, NULL);
            i++;
        }
        {
            BlendEntry *ent;
            u8 *src2;
            u8 *src1;
            KinSplitMatrix *m0;
            KinSplitMatrix *m1;
            u8 *parts;
            s16 p1x;
            s16 m1tx;

            i = *hdr++;
            ent = (BlendEntry *)RE2_PTR_GET(blend_cfg->blend_idx_tbl, u16);
            src0 = (u8 *)RE2_PTR_GET(blend_cfg->param_c, Re2SVec);
            src2 = (u8 *)RE2_PTR_GET(blend_cfg->trans_z, Re2SVec);
            src1 = (u8 *)RE2_PTR_GET(blend_cfg->slot_param, Re2SVec);
            base += i + 1;
            parts = RE2_PTR_GET(actor->parts, u8);
            m0 = (KinSplitMatrix *)(parts + blend_cfg->bone_a * SKIN_PART_STRIDE + SKIN_PART_WORLD_MTX_OFS);
            m1 = (KinSplitMatrix *)(parts + blend_cfg->bone_b * SKIN_PART_STRIDE + SKIN_PART_WORLD_MTX_OFS);
            i = blend_cfg->count;
            do {
                u16 w = ent->weight;
                u32 w32 = w;
                if (w32 != 0) {
                    gte_apply_matrix_sv_asm(m0, src0, &pos0);
                    gte_apply_matrix_sv_asm(m0, src1, &norm0);
                    pos0.vx += m0->t[0].s.lo;
                    pos0.vy += m0->t[1].s.lo;
                    pos0.vz += m0->t[2].s.lo;
                }
                if (w32 == 0) {
                    gte_apply_matrix_sv_asm(m1, src2, &pos0);
                    gte_apply_matrix_sv_asm(m1, src1, &norm0);
                    pos0.vx += m1->t[0].s.lo;
                    pos0.vy += m1->t[1].s.lo;
                    pos0.vz += m1->t[2].s.lo;
                } else if (w32 < FX_ONE) {
                    s32 iw;
                    gte_apply_matrix_sv_asm(m1, src2, &pos1);
                    gte_apply_matrix_sv_asm(m1, src1, &norm1);
                    iw = (u16)(FX_ONE - w);
                    p1x = pos1.vx;
                    m1tx = m1->t[0].s.lo;
                    pos1.vx = p1x + m1tx;
                    pos1.vy += m1->t[1].s.lo;
                    pos1.vz += m1->t[2].s.lo;
                    pos0.vx = (pos0.vx * (s32)w32 + pos1.vx * iw) >> FX_SHIFT;
                    pos0.vy = (pos0.vy * (s32)w32 + pos1.vy * iw) >> FX_SHIFT;
                    pos0.vz = (pos0.vz * (s32)w32 + pos1.vz * iw) >> FX_SHIFT;
                    norm0.vx = (norm0.vx * (s32)w32 + norm1.vx * iw) >> FX_SHIFT;
                    norm0.vy = (norm0.vy * (s32)w32 + norm1.vy * iw) >> FX_SHIFT;
                    norm0.vz = (norm0.vz * (s32)w32 + norm1.vz * iw) >> FX_SHIFT;
                }
            L_apply:
                {
                    RE2_PTR_CELL(u8) *bp = bufs;
                    VtxGrp *g = RE2_PTR(VtxGrp, (u32)(ent->grp_idx * 4) + RE2_PTR_ADDR(hdr));
                    u16 n = g->count;
                    u16 *idxp = (u16 *)(base + g->off);
                L_inner:
                    if (n != 0) {
                        u16 bi;
                        u16 vi;
                        KinN64Vtx *vo;
                        bi = *idxp++;
                        vi = *idxp;
                        vo = (KinN64Vtx *)(RE2_PTR_LOAD((u8 *)bp + ((u32)bi << 2), u8) + vi * SKIN_VTX_STRIDE);
                        vo->x = pos0.vx;
                        vo->y = pos0.vy;
                        vo->z = pos0.vz;
                        idxp++;
                        vo->cn.n.nx = (s8)((u16)norm0.vx >> 8);
                        vo->cn.n.ny = (s8)((u16)norm0.vy >> 8);
                        vo->cn.n.nz = (s8)((u16)norm0.vz >> 8);
                        n--;
                        goto L_inner;
                    }
                }
                src1 += 8;
                src2 += 8;
                i--;
                ent++;
                src0 += 8;
            } while (i != 0);
            if ((RE2_PTR_ADDR(hdr) << 1) & 1U) { u32 a = hdr[1]; p1x = ((s16 *)hdr)[6]; m1tx = ((s16 *)hdr)[4]; base[1] = a; base[2] = p1x; *base = RE2_PTR_ADDR(hdr) + m1tx; }
        }
    }
}

void skin_submit_root_part_dl(Re2Actor *actor) {


    s32 tmp_mtx[16];
    u8 *sub = RE2_PTR_GET(actor->parts, u8);

    camutil_noop_d(sub + SKIN_SUB_LIGHT_OFS);
    gte_mul_matrix2_asm(&k_gte_identity_mtx, tmp_mtx);
    if (geom2d_point_in_quad(&actor->pos_x, RE2_PTR(void, ((Re2GameState *)g_game_state)->room_light_ptr)) != 0) {
        if (!(actor->be_flg & SKIN_ACTOR_HIDE_FLAG)) {
            gte_mtx_to_n64_mtx(&k_gte_identity_mtx, sub + SKIN_SUB_MTX_OFS);
            t64rq_enqueue_skinned_part(sub, &actor->actor_work_buf, NULL);
        }
    }
}

void skin_submit_scaled_part_dl(Re2Actor *actor, Re2PartsWork *bone) {


    u8 m0[N64_MTX_BYTES];
    Re2Matrix m1;
    Re2Matrix m2;
    Re2Matrix m3;
    u8 pad_b0[N64_MTX_BYTES];
    Re2Vec v;

    if (bone->flags & 1) {
        camutil_noop_d(&RE2_PTR_GET(actor->parts, Re2PartsWork)->world_x.w);
        gte_mul_matrix2_asm(&k_gte_identity_mtx, m0);

        if (bone->flags & SKIN_BONE_SCALE_LOCAL_FLAG) {
            m1 = *(Re2Matrix *)bone->world_mtx;
            v.vx = bone->scale_x;
            v.vy = bone->scale_y;
            v.vz = bone->scale_z;
            gte_mtx_scale(&m1, &v);
            gte_mtx_transpose((Re2Matrix *)bone->world_mtx, &m2);
            m2.t[0] = 0;
            m2.t[1] = 0;
            m2.t[2] = 0;
            m3 = k_gte_identity_mtx;
            m3.t[0] = -m1.t[0];
            m3.t[1] = -m1.t[1];
            m3.t[2] = -m1.t[2];
            gte_comp_matrix_asm(&m2, &m3, &m2);
            gte_comp_matrix_asm(&m1, &m2, &m1);
            gte_mul_matrix2_asm(&m1, m0);
        }

        if (bone->flags & SKIN_BONE_SCALE_WORLD_FLAG) {
            m1 = k_gte_identity_mtx;
            m1.t[0] = ((Re2Matrix *)bone->world_mtx)->t[0];
            m1.t[1] = ((Re2Matrix *)bone->world_mtx)->t[1];
            m1.t[2] = ((Re2Matrix *)bone->world_mtx)->t[2];
            v.vx = bone->scale_x;
            v.vy = bone->scale_y;
            v.vz = bone->scale_z;
            gte_mtx_scale(&m1, &v);
            m2 = k_gte_identity_mtx;
            m2.t[0] = -m1.t[0];
            m2.t[1] = -m1.t[1];
            m2.t[2] = -m1.t[2];
            gte_comp_matrix_asm(&m1, &m2, &m1);
            gte_mul_matrix2_asm(&m1, m0);
        }

        if (geom2d_point_in_quad(&actor->pos_x, RE2_PTR(void, ((Re2GameState *)g_game_state)->room_light_ptr)) != 0) {
            if (!(actor->be_flg & SKIN_ACTOR_HIDE_FLAG)) {
                gte_mtx_to_n64_mtx(m0, bone->pad_d0);
                t64rq_enqueue_skinned_part(bone, &actor->actor_work_buf, NULL);
            }
        }
    }
    (void)pad_b0;
}
