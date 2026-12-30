/* enemies/licker/em_licker_util.c (19 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define LICKER_PROBE_COL_RADIUS     10
#define LICKER_PROBE_WALL_MASK      0x200
#define LICKER_PROBE_WALL_ALL_MASK  0x600
#define LICKER_PROBE_CEIL_RANGE     0x600
#define LICKER_COMBAT_CLIMB_XZ_DONE 0x10
#define LICKER_COMBAT_CLIMB_Y_DONE  0x20
#define LICKER_CLIMB_TARGET_Y_OFS   2200
#define LICKER_CLIMB_MOVE_STEP      0x30
#define LICKER_CLIMB_TURN_STEP      0x20
#define LICKER_CLIMB_DIR_SHIFT      10
#define LICKER_WALL_FLOOR_HEIGHT    1800
#define LICKER_WALL_EDGE_NONE       0x80000000
#define LICKER_WALL_EDGE_DROP       0x40000000
#define LICKER_WALL_EDGE_BLOCKED    0x20000000
#define LICKER_TONGUE_PART_IDX      22
#define LICKER_TONGUE_DELAY_FRAMES  0x11
#define LICKER_TONGUE_CHAIN_END     0x0B
#define LICKER_SHADOW_MAX_DIST      9000
#define LICKER_BLOOD_POOL_MAX_TICKS 0x70
#define LICKER_BLOOD_FADE_TICKS     0x10
#define LICKER_BLOOD_DRIP_FX        0x150800
#define LICKER_BLOOD_POOL_FLAGS     (BE_FLAG_VISIBLE | BE_FLAG_DAMAGEABLE)
#define LICKER_SENSE_FLOOR_R0       3000
#define LICKER_SENSE_FLOOR_R1       9000
#define LICKER_SENSE_FLOOR_R2       9100
#define LICKER_SENSE_ALERT_R0       3000
#define LICKER_SENSE_ALERT_R1       5000
#define LICKER_SENSE_ALERT_R2       7000
#define LICKER_NOISE_ALL_MASK       0x17
#define LICKER_NOISE_GUN_MASK       5
#define LICKER_COL_FLOOR_RADIUS     0x2BC
#define LICKER_COL_WALL_RADIUS      0x1E4
#define LICKER_COL_C0_OFF_X         0x2A0
#define LICKER_COL_C0_WALL_OFF_Y    (-0xC8)
#define LICKER_COL_C0_FLOOR_W       0x250
#define LICKER_COL_C0_HEIGHT        0x258
#define LICKER_COL_C0_FLOOR_R       0x3E8
#define LICKER_COL_C1_OFF_X         (-0x60)
#define LICKER_COL_C1_OFF_Y         (-0x180)
#define LICKER_COL_C1_SIZE          0x180
#define LICKER_COL_C2_OFF_X         0x400
#define LICKER_COL_C2_OFF_Y         0x70
#define LICKER_COL_C2_SIZE          0x380
#define LICKER_FOOT_BONE_BASE       16
#define LICKER_PART_COUNT           22
#define LICKER_PART_COUNT_U         0x16U
#define LICKER_TINT_CHARRED         0x48
#define LICKER_TINT_ACID            0x58
#define LICKER_TINT_ALPHA_MASK      0xFF000000
#define LICKER_SPARK_FX_BASE        0x06000000
#define LICKER_SPARK_FX_STEPS       0x10
#define LICKER_AIM_FLAG_CLEAR_MASK  0xE3FFFFFFU
#define LICKER_AIM_FLAG_HIGH        0x10000000U
#define LICKER_AIM_FLAG_HIGH_MID    0x18000000U
#define LICKER_AIM_FLAG_MID         0x08000000U
#define LICKER_AIM_FLAG_MID_LOW     0x0C000000U
#define LICKER_AIM_FLAG_LOW         0x04000000U
#define LICKER_AVOID_COL_RADIUS     0x190
#define LICKER_AVOID_COL_MASK       0x400
#define LICKER_PART_NO_HITBOX       0x8000

typedef enum LickerClimbAxis {
    LICKER_CLIMB_AXIS_Y = 1,
    LICKER_CLIMB_AXIS_Z = 2
} LickerClimbAxis;

typedef enum LickerTongueState {
    LICKER_TONGUE_IDLE = 0,
    LICKER_TONGUE_START = 1,
    LICKER_TONGUE_DELAY = 2,
    LICKER_TONGUE_EXTEND_BASE = 3,
    LICKER_TONGUE_EXTEND_MID = 4,
    LICKER_TONGUE_EXTEND_CHAIN = 5,
    LICKER_TONGUE_RETRACT = 6
} LickerTongueState;

typedef enum LickerBloodPoolState {
    LICKER_BLOOD_SHADOW_SCALE = 0,
    LICKER_BLOOD_POOL_INIT = 1,
    LICKER_BLOOD_POOL_GROW = 2
} LickerBloodPoolState;

typedef enum LickerSenseRangeBand {
    LICKER_RANGE_CLOSE = 0,
    LICKER_RANGE_NEAR = 1,
    LICKER_RANGE_MID = 2,
    LICKER_RANGE_FAR = 3
} LickerSenseRangeBand;

typedef enum LickerAimHeightZone {
    LICKER_AIM_HIGH = 0,
    LICKER_AIM_HIGH_MID = 1,
    LICKER_AIM_MID = 2,
    LICKER_AIM_MID_LOW = 3,
    LICKER_AIM_LOW = 4,
    LICKER_AIM_NONE = 5
} LickerAimHeightZone;

typedef union {
    s32 l;
    struct { RE2_BE_PAIR(s16 hi, s16 lo); } s;
} LickerSplit32;
typedef struct {
    s32 vx, vy, vz;
} Vec3;
typedef struct {
    s16 x, y, z;
} SVec3;
typedef struct {
    LickerSplit32 vx, vy, vz;
} Vec3Split;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 d;
    u16 attr;
} ScaData;
typedef struct {
    s16 val;
    s16 param;
} LickerMorphWeight;
typedef struct {
    RE2_BE_QUAD(u32 r : 8, u32 g : 8, u32 b : 8, u32 a : 8);
} GameStateBloodColor;
typedef union {
    Re2GameState gs;
    s32 words[0x7000];
} LickerGameStateWords;
typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
    u16 h6;
} LickerDamageFxDesc;
typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
} LickerDamageFxEntry;
typedef struct {
    Re2SVec ofs;
    u16 part_idx;
    u16 flags;
} LickerSparkFxEntry;
typedef struct {
    s16 radius_x;
    s16 radius_z;
    s16 off_x;
    s16 off_z;
    s16 off_y;
    s16 width_x;
    s16 width_z;
    s16 height;
    s32 runtime_bounds[4];
} LickerColCyl;
typedef struct LickerUtilActor LickerUtilActor;
typedef void (*LickerSparkCb)(LickerUtilActor *);
struct LickerUtilActor {
    Re2Word32 flags; /* 0x0 */
    u8 pad_4[0x10];
    union {
        Re2Matrix mtx;
        struct {
            s16 m[3][3];
            s16 align;
            LickerSplit32 x;
            LickerSplit32 y;
            LickerSplit32 z;
        } pos;
    } world; /* 0x14 */
    u8 pad_34[0x30];
    union {
        s16 arr[3];
        struct {
            s16 x;
            s16 y;
            s16 z;
        } s;
    } rot; /* 0x64 */
    u8 pad_6a[0x6];
    s32 local_rot_mtx; /* 0x70 */
    u8 pad_74[0xb8];
    LickerColCyl col_cyl[3]; /* 0x12c */
    u8 pad_18c[0x16];
    u8 floor_level; /* 0x1a2 */
    u8 pad_1a3[0x4f];
    s16 hp; /* 0x1f2 */
    u8 pad_1f4[0x2];
    s16 blood_pool_timer; /* 0x1f6 */
    u8 pad_1f8[0xe];
    s8 wall_dst_dir; /* 0x206 */
    u8 wall_src_dir; /* 0x207 */
    RE2_PTR_CELL(void) shadow_slot; /* 0x208 */
    u8 pad_20c[0x28];
    RE2_PTR_CELL(Re2PartsWork) parts; /* 0x234 */
    u8 pad_238[0x26];
    s16 floor_y; /* 0x25e */
    u8 pad_260[0x24];
    s32 col_cyl_count; /* 0x284 */
    u8 pad_288[0x2];
    s16 col_radius; /* 0x28a */
    u8 pad_28c[0x28];
    Re2I8 climb_face_dir; /* 0x2b4 */
    u8 pad_2b5[0x1];
    u8 tongue_state; /* 0x2b6 */
    u8 blood_pool_state; /* 0x2b7 */
    u16 shadow_base_rx; /* 0x2b8 */
    u16 shadow_base_rz; /* 0x2ba */
    Re2Word32 wall_sca_box; /* 0x2bc */
    u8 pad_2c0[0x8];
    u16 combat_flags; /* 0x2c8 */
    u8 pad_2ca[0x1];
    u8 hit_weapon_id; /* 0x2cb */
    u8 pad_2cc[0x3];
    Re2I8 spark_fx_step; /* 0x2cf */
    Re2I16 climb_target_x; /* 0x2d0 */
    s16 climb_target_y; /* 0x2d2 */
    Re2I16 climb_target_z; /* 0x2d4 */
    u8 pad_2d6[0x2];
    RE2_FPTR_CELL(LickerSparkCb) spark_fx_cb; /* 0x2d8 */
    u8 tongue_step; /* 0x2dc */
};

extern s32 g_sca_query_hit_flags;
extern s16 g_sca_query_ceil_y_s16;
extern s32 g_sca_query_slope_floor_y;
extern Re2SVec k_licker_climb_probe_vec;
extern Re2SVec k_licker_snap_surface_vec;
extern SVec3 k_licker_climb_rot_tbl[][4];
extern SVec3 g_licker_surface_rot_delta;
extern RE2_PTR_CELL(ScaData) g_sca_hit_list[];
extern s32 g_licker_active_tongue_id;
extern s32 g_player_actor;
extern LickerDamageFxEntry k_licker_damage_fx_tbl[];
extern LickerSparkFxEntry k_licker_spark_fx_tbl[];
extern RE2_PTR_CELL(LickerSparkFxEntry) g_licker_spark_fx_cursor;
extern Re2SVec k_licker_wall_avoid_vec;
extern u8 g_game_state[];

extern s16 sca_query_floor_ceil_y(Vec3 *, s32, s32, s32);
extern s16 sca_check_actor_collision(void *, s32, s32, u32);
extern s32 sca_get_box_edge_dir(void *, void *);
extern void camutil_rotate_vec_y_mtx(s32, void *, void *, void *);
extern u32 em_util_classify_range_4(s32, s32, s32, s32);
extern u32 sca_get_dominant_axis(void *);
extern s32 sca_get_box_hit_face(void *, void *, void *, s32);
extern void sca_clamp_pos_to_box_surface(void *, void *, void *, Vec3Split *);
extern void camutil_rotate_vec_y(s16, Re2SVec *, Re2SVec *);
extern s32 em_util_move_toward_xz(void *, void *, s16);
extern s32 em_util_approach_s32(s32 *, s32, s16);
extern void em_util_turn_surface_to_yaw(void *, s32, s16);
extern u32 sca_get_dominant_face(void *);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern s32 sca_get_box_side_coord(u32, ScaData *);
extern void morph_anim_eval_part_and_bones(LickerUtilActor *, Re2PartsWork *);
extern s32 actor_rand_u8(void);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void re2_memset(void *, s8, s32);
extern void gte_rot_matrix_yxz(s16 *, Re2Matrix *);
extern void gte_comp_matrix_asm(Re2Matrix *, void *, Re2Matrix *);
void licker_update_spark_fx(LickerUtilActor *work);
void licker_tint_body_parts(Re2Actor *work, u32 part_count, s32 r, s32 g, s32 b);

extern LickerSplit32 g_sca_query_floor_y;

s32 licker_probe_surface_ahead(LickerUtilActor *work, void *probe_ofs) {
    Vec3 pos;
    Re2SVec sv;
    s16 y;

    camutil_rotate_vec_y_mtx(work->rot.s.y, RE2_PTR(void, work->local_rot_mtx), probe_ofs, &sv);
    pos.vx = work->world.pos.x.l + sv.vx;
    pos.vy = work->world.pos.y.l + sv.vy;
    pos.vz = work->world.pos.z.l + sv.vz;
    if (sca_get_dominant_axis(RE2_PTR(void, work->local_rot_mtx)) == 0) {
        sca_check_actor_collision(&pos, LICKER_PROBE_COL_RADIUS, 1 << work->floor_level, LICKER_PROBE_WALL_MASK);
        return ((Re2GameState *)g_game_state)->sca_hit_box != 0;
    }
    ((Re2GameState *)g_game_state)->sca_hit_box = 0;
    y = sca_query_floor_ceil_y(&pos, 0, LICKER_PROBE_CEIL_RANGE, 0);
    if (g_sca_query_hit_flags != 0) {
        y = g_sca_query_ceil_y_s16;
    }
    if (y < pos.vy) {
        work->climb_target_y = y;
        return 1;
    }
    if (g_sca_query_slope_floor_y > g_sca_query_floor_y.l) {
        g_sca_query_floor_y.l = g_sca_query_slope_floor_y;
    }
    if (pos.vy < g_sca_query_floor_y.l) {
        work->climb_target_y = g_sca_query_floor_y.s.lo;
        return 1;
    }
    return 0;
}

void licker_calc_climb_target(LickerUtilActor *work) {
    Re2SVec sv = k_licker_climb_probe_vec;
    Vec3Split pos;
    s8 dir;

    if (((Re2GameState *)g_game_state)->sca_hit_box != 0) {
        work->wall_sca_box.s = ((Re2GameState *)g_game_state)->sca_hit_box;
        pos.vx.l = work->world.pos.x.l;
        pos.vy.l = work->world.pos.y.l;
        pos.vz.l = work->world.pos.z.l;
        sca_clamp_pos_to_box_surface(&work->world.pos.x.l, RE2_PTR(void, work->wall_sca_box.s), RE2_PTR(void, work->local_rot_mtx), &pos);
        dir = sca_get_box_hit_face(&work->world.pos.x.l, RE2_PTR(void, work->wall_sca_box.s), RE2_PTR(void, work->local_rot_mtx), 0);
        camutil_rotate_vec_y(dir << LICKER_CLIMB_DIR_SHIFT, &sv, &sv);
        work->climb_target_x.u = pos.vx.s.lo + sv.vx;
        work->climb_target_z.u = pos.vz.s.lo + sv.vz;
        work->combat_flags = (work->combat_flags & ~LICKER_COMBAT_CLIMB_XZ_DONE) | LICKER_COMBAT_CLIMB_Y_DONE;
    } else {
        work->climb_target_x.u = work->world.pos.x.s.lo;
        work->climb_target_z.u = work->world.pos.z.s.lo;
        switch (sca_get_dominant_axis(RE2_PTR(void, work->local_rot_mtx))) {
        case LICKER_CLIMB_AXIS_Y:
            if (work->world.pos.y.l < work->climb_target_y) {
                dir = DIR_SOUTH;
                work->climb_target_y -= LICKER_CLIMB_TARGET_Y_OFS;
            } else {
                dir = DIR_NORTH;
                work->climb_target_y += LICKER_CLIMB_TARGET_Y_OFS;
            }
            break;
        case LICKER_CLIMB_AXIS_Z:
            if (work->world.pos.y.l < work->climb_target_y) {
                dir = DIR_WEST;
                work->climb_target_y -= LICKER_CLIMB_TARGET_Y_OFS;
            } else {
                dir = DIR_EAST;
                work->climb_target_y += LICKER_CLIMB_TARGET_Y_OFS;
            }
            break;
        }
        work->combat_flags = (work->combat_flags & ~LICKER_COMBAT_CLIMB_Y_DONE) | LICKER_COMBAT_CLIMB_XZ_DONE;
    }
    work->climb_face_dir.s = dir ^ 2;
    work->flags.u |= BE_FLAG_DAMAGEABLE;
}

void licker_step_toward_climb_anchor(LickerUtilActor *work) {
    s32 target_pos[3];

    target_pos[0] = (s32) work->climb_target_x.s;
    target_pos[2] = (s32) work->climb_target_z.s;
    if (!(work->combat_flags & LICKER_COMBAT_CLIMB_XZ_DONE) && (em_util_move_toward_xz(&work->world.pos.x.l, target_pos, LICKER_CLIMB_MOVE_STEP) != 0)) {
        work->combat_flags |= LICKER_COMBAT_CLIMB_XZ_DONE;
    }
    if (!(work->combat_flags & LICKER_COMBAT_CLIMB_Y_DONE) && (em_util_approach_s32(&work->world.pos.y.l, work->climb_target_y, LICKER_CLIMB_MOVE_STEP) != 0)) {
        work->combat_flags |= LICKER_COMBAT_CLIMB_XZ_DONE;
    }
    em_util_turn_surface_to_yaw(work, work->climb_face_dir.u << LICKER_CLIMB_DIR_SHIFT, LICKER_CLIMB_TURN_STEP);
}

void licker_snap_to_climb_surface(LickerUtilActor *work) {
    Re2SVec vec = k_licker_snap_surface_vec;
    s32 idx;

    camutil_rotate_vec_y_mtx(work->rot.s.y, RE2_PTR(void, work->local_rot_mtx), &vec, &vec);
    work->world.pos.x.l = work->climb_target_x.s + vec.vx;
    work->world.pos.y.l += vec.vy;
    work->world.pos.z.l = work->climb_target_z.s + vec.vz;
    idx = sca_get_dominant_face(RE2_PTR(void, work->local_rot_mtx));
    g_licker_surface_rot_delta.x = k_licker_climb_rot_tbl[idx][work->climb_face_dir.u].x;
    g_licker_surface_rot_delta.y = k_licker_climb_rot_tbl[idx][work->climb_face_dir.u].y;
    g_licker_surface_rot_delta.z = k_licker_climb_rot_tbl[idx][work->climb_face_dir.u].z;
    work->flags.u &= ~BE_FLAG_DAMAGEABLE;
}

u32 licker_check_wall_edge(LickerUtilActor *work, void *probe_ofs) {
    SVec3 sv;
    Vec3 v;
    RE2_PTR_CELL(ScaData) *p;
    u32 ret;
    s32 floor;
    s32 dir;

    camutil_rotate_vec_y_mtx(work->rot.s.y, RE2_PTR(void, work->local_rot_mtx), probe_ofs, &sv);
    work->wall_dst_dir = ((actor_atan2_xz(0, 0, sv.x, sv.z) + ANGLE_22_5) & ANGLE_270) >> LICKER_CLIMB_DIR_SHIFT;
    v.vx = sv.x + work->world.pos.x.l;
    v.vy = sv.y;
    v.vz = sv.z + work->world.pos.z.l;
    ret = LICKER_WALL_EDGE_NONE;
    floor = 1 << (work->world.pos.y.l / -LICKER_WALL_FLOOR_HEIGHT);
    sca_check_actor_collision(&v, LICKER_PROBE_COL_RADIUS, floor, LICKER_PROBE_WALL_MASK);
    p = g_sca_hit_list;
    if (RE2_PTR_GET(*p, ScaData) == 0) {
        return LICKER_WALL_EDGE_DROP;
    }
    sca_check_actor_collision(&v, LICKER_PROBE_COL_RADIUS, floor, LICKER_PROBE_WALL_ALL_MASK);
    do {
        if (RE2_PTR_GET(*p, ScaData)->attr & LICKER_PROBE_WALL_MASK) {
            dir = sca_get_box_edge_dir(&v, RE2_PTR_GET(*p, ScaData));
            if (RE2_PTR_GET(*p, ScaData) != RE2_PTR_GET(work->wall_sca_box.p, ScaData)) {
                RE2_PTR_SET(work->wall_sca_box.p, ScaData, RE2_PTR_GET(*p, ScaData));
                if ((dir ^ work->wall_src_dir) & 1) {
                    RE2_PTR_SET(work->wall_sca_box.p, ScaData, RE2_PTR_GET(*p, ScaData));
                    return dir & BYTE_MASK;
                }
            } else {
                if (work->wall_src_dir & 1) {
                    work->world.pos.z.l = sca_get_box_side_coord(work->wall_src_dir, RE2_PTR_GET(*p++, ScaData));
                } else {
                    work->world.pos.x.l = sca_get_box_side_coord(work->wall_src_dir, RE2_PTR_GET(*p++, ScaData));
                }
                continue;
            }
        } else {
            ret |= LICKER_WALL_EDGE_BLOCKED;
        }
        p++;
    } while (RE2_PTR_GET(*p, ScaData) != 0);
    return ret;
}

s32 licker_update_tongue_parts(LickerUtilActor *work) {
    Re2PartsWork *p = &RE2_PTR_GET(work->parts, Re2PartsWork)[LICKER_TONGUE_PART_IDX];

    switch (work->tongue_state) {
    case LICKER_TONGUE_IDLE:
        break;
    case LICKER_TONGUE_START:
        work->tongue_step = 0;
        work->tongue_state++;
    case LICKER_TONGUE_DELAY:
        if (++work->tongue_step == LICKER_TONGUE_DELAY_FRAMES) {
            work->tongue_state++;
        }
        break;
    case LICKER_TONGUE_EXTEND_BASE:
        p->flags = 1;
        RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[3].val += FX_HALF;
        morph_anim_eval_part_and_bones(work, p);
        if (RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[3].val >= FX_ONE) {
            work->tongue_state++;
        }
        break;
    case LICKER_TONGUE_EXTEND_MID:
        RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[4].val += FX_QUARTER;
        morph_anim_eval_part_and_bones(work, p);
        if (RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[4].val >= FX_ONE) {
            work->tongue_step = 4;
            work->tongue_state++;
        }
        break;
    case LICKER_TONGUE_EXTEND_CHAIN:
        RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[work->tongue_step + 1].val += FX_ONE;
        morph_anim_eval_part_and_bones(work, p);
        if (RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[work->tongue_step + 1].val >= FX_ONE) {
            if (++work->tongue_step == LICKER_TONGUE_CHAIN_END) {
                work->tongue_state++;
                RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[3].val = 0;
                RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[4].val = 0;
                RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[5].val = 0;
                RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[6].val = 0;
                RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[7].val = 0;
                RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[8].val = 0;
                RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[9].val = 0;
                RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[10].val = 0;
            }
        }
        break;
    case LICKER_TONGUE_RETRACT:
        RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[11].val -= FX_ONE;
        morph_anim_eval_part_and_bones(work, p);
        if (RE2_PTR_GET(p->morph_weights, LickerMorphWeight)[11].val <= 0) {
            work->tongue_state = 0;
            g_licker_active_tongue_id = 0;
            p->flags = 0;
        }
        break;
    }
    return 0;
}

void licker_update_shadow_and_blood(LickerUtilActor *work) {
    Re2SVec fx_ofs;
    s32 a1;
    Re2ShadowSlot *s0;
    Re2PartsWork *s2;

    s0 = RE2_PTR_GET(work->shadow_slot, Re2ShadowSlot);
    s2 = RE2_PTR_GET(work->parts, Re2PartsWork);
    re2_memset(&fx_ofs, 0, sizeof(fx_ofs));
    switch (work->blood_pool_state) {
    case LICKER_BLOOD_SHADOW_SCALE:
        a1 = LICKER_SHADOW_MAX_DIST - (work->floor_y - s2->world_y.w);
        if (a1 < 0) {
            a1 = 0;
        }
        s0->radius_x = (work->shadow_base_rx * a1) / LICKER_SHADOW_MAX_DIST;
        s0->radius_z = (work->shadow_base_rz * a1) / LICKER_SHADOW_MAX_DIST;
        break;
    case LICKER_BLOOD_POOL_INIT:
        RE2_PTR_SET(s0->follow_pos, void, &s2[2].world_x.w);
        work->blood_pool_timer = 0;
        work->flags.s |= LICKER_BLOOD_POOL_FLAGS;
        work->blood_pool_state += 1;
    case LICKER_BLOOD_POOL_GROW:
        if (work->blood_pool_timer < LICKER_BLOOD_POOL_MAX_TICKS) {
            work->blood_pool_timer += 1;
            if (work->blood_pool_timer < LICKER_BLOOD_FADE_TICKS) {
                s0->color_r = (u32)(((GameStateBloodColor *)g_game_state)->r * (work->blood_pool_timer + 1)) >> 4;
                s0->color_g = (u32)(((GameStateBloodColor *)g_game_state)->g * (work->blood_pool_timer + 1)) >> 4;
                s0->color_b = (u32)(((GameStateBloodColor *)g_game_state)->b * (work->blood_pool_timer + 1)) >> 4;
            }
            s0->radius_x += 4;
            s0->radius_z += 4;
        }
        break;
    }
    if (work->hp > 0 && !(actor_rand_u8() & BIT_MASK_5)) {
        esp_spawn_basic(LICKER_BLOOD_DRIP_FX, 0, s2[9].world_mtx, &fx_ofs);
    }
}

s32 *licker_sense_target_floor(Re2Actor *work) {
    if (((Re2GameState *)g_game_state)->pl_hp < 0) {
        return NULL;
    }
    if (work->routine.bytes.routine_0 == RE2_ROUTINE_SPECIAL) {
        work->action_timer = 0;
        return NULL;
    }
    if (work->licker_flags & 1) {
        return &g_player_actor;
    }
    if (work->last_hit_actor < 2) {
        work->action_timer = 1;
        return RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[work->last_hit_actor], s32);
    }
    switch (em_util_classify_range_4(work->dist_to_player, LICKER_SENSE_FLOOR_R0, LICKER_SENSE_FLOOR_R1, LICKER_SENSE_FLOOR_R2)) {
    case LICKER_RANGE_CLOSE:
        if (((LickerGameStateWords *)g_game_state)->words[0x19a78 / 4] & LICKER_NOISE_ALL_MASK) {
            work->action_timer = 1;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_NEAR:
        if (((Re2GameState *)g_game_state)->hud_flg & LICKER_NOISE_GUN_MASK) {
            work->action_timer = 1;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_MID:
    case LICKER_RANGE_FAR:
        if (((Re2GameState *)g_game_state)->hud_flg & LICKER_NOISE_GUN_MASK) {
            work->action_timer = 1;
            return &g_player_actor;
        }
        break;
    }
    return NULL;
}

void *licker_sense_target_alert(Re2Actor *work) {
    u32 cond;

    if (((Re2GameState *)g_game_state)->pl_hp >= 0) {
        if (work->routine.bytes.routine_0 == RE2_ROUTINE_SPECIAL) {
            work->action_timer = 0;
            return NULL;
        }
        if (work->licker_flags & 1) {
            work->action_timer = 1;
            return &g_player_actor;
        }
        if (work->last_hit_actor < 2) {
            work->action_timer = 2;
            return RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[work->last_hit_actor], void);
        }
        switch (em_util_classify_range_4(work->dist_to_player, LICKER_SENSE_ALERT_R0, LICKER_SENSE_ALERT_R1, LICKER_SENSE_ALERT_R2)) {
        case LICKER_RANGE_CLOSE:
            cond = ((Re2GameState *)g_game_state)->pl_r_no_1;
            break;
        case LICKER_RANGE_NEAR:
            cond = ((LickerGameStateWords *)g_game_state)->words[0x19a78 / 4] & LICKER_NOISE_ALL_MASK;
            break;
        case LICKER_RANGE_MID:
        case LICKER_RANGE_FAR:
            cond = ((Re2GameState *)g_game_state)->hud_flg & LICKER_NOISE_GUN_MASK;
            break;
        default:
            return NULL;
        }
        if (cond != 0) {
            work->action_timer = 2;
            return &g_player_actor;
        }
    }
    return NULL;
}

void licker_set_floor_hitboxes(LickerUtilActor *work) {
    work->col_cyl_count = 2;
    work->col_cyl[0].off_x = LICKER_COL_C0_OFF_X;
    work->col_radius = LICKER_COL_FLOOR_RADIUS;
    work->col_cyl[0].off_y = 0;
    work->col_cyl[0].off_z = 0;
    work->col_cyl[0].width_x = LICKER_COL_C0_FLOOR_W;
    work->col_cyl[0].height = LICKER_COL_C0_HEIGHT;
    work->col_cyl[0].radius_z = LICKER_COL_C0_FLOOR_R;
    work->col_cyl[0].radius_x = LICKER_COL_C0_FLOOR_R;
    work->col_cyl[0].width_z = LICKER_COL_C0_FLOOR_W;
    work->col_cyl[1].off_x = LICKER_COL_C1_OFF_X;
    work->col_cyl[1].off_y = LICKER_COL_C1_OFF_Y;
    work->col_cyl[1].off_z = 0;
    work->col_cyl[1].radius_x = LICKER_COL_C1_SIZE;
    work->col_cyl[1].width_x = LICKER_COL_C1_SIZE;
    work->col_cyl[1].height = LICKER_COL_C1_SIZE;
    work->col_cyl[1].radius_z = LICKER_COL_C1_SIZE;
    work->col_cyl[1].width_z = LICKER_COL_C1_SIZE;
}

void licker_set_wall_hitboxes(LickerUtilActor *work) {
    work->col_cyl_count = 3;
    work->col_cyl[0].off_x = LICKER_COL_C0_OFF_X;
    work->col_cyl[0].off_y = LICKER_COL_C0_WALL_OFF_Y;
    work->col_radius = LICKER_COL_WALL_RADIUS;
    work->col_cyl[0].off_z = 0;
    work->col_cyl[0].radius_x = LICKER_COL_C1_SIZE;
    work->col_cyl[0].width_x = LICKER_COL_C1_SIZE;
    work->col_cyl[0].radius_z = LICKER_COL_C1_SIZE;
    work->col_cyl[0].width_z = LICKER_COL_C1_SIZE;
    work->col_cyl[0].height = LICKER_COL_C0_HEIGHT;
    work->col_cyl[1].off_x = LICKER_COL_C1_OFF_X;
    work->col_cyl[1].off_y = LICKER_COL_C1_OFF_Y;
    work->col_cyl[1].off_z = 0;
    work->col_cyl[1].radius_x = LICKER_COL_C1_SIZE;
    work->col_cyl[1].width_x = LICKER_COL_C1_SIZE;
    work->col_cyl[1].height = LICKER_COL_C1_SIZE;
    work->col_cyl[1].radius_z = LICKER_COL_C1_SIZE;
    work->col_cyl[1].width_z = LICKER_COL_C1_SIZE;
    work->col_cyl[2].off_x = LICKER_COL_C2_OFF_X;
    work->col_cyl[2].off_y = LICKER_COL_C2_OFF_Y;
    work->col_cyl[2].off_z = 0;
    work->col_cyl[2].radius_x = LICKER_COL_C2_SIZE;
    work->col_cyl[2].width_x = LICKER_COL_C2_SIZE;
    work->col_cyl[2].height = LICKER_COL_C1_SIZE;
    work->col_cyl[2].radius_z = LICKER_COL_C2_SIZE;
    work->col_cyl[2].width_z = LICKER_COL_C2_SIZE;
}

void licker_sync_foot_anchor(LickerUtilActor *work, s32 foot_idx) {
    Re2Matrix m;
    Re2PartsWork *p;

    p = RE2_PTR_GET(work->parts, Re2PartsWork);
    gte_rot_matrix_yxz(work->rot.arr, &work->world.mtx);
    gte_comp_matrix_asm(&work->world.mtx, p->local_mtx, &m);
    p += foot_idx * 4 + LICKER_FOOT_BONE_BASE;
    gte_comp_matrix_asm(&m, p[-2].local_mtx, &m);
    gte_comp_matrix_asm(&m, p[-1].local_mtx, &m);
    gte_comp_matrix_asm(&m, p[0].local_mtx, &m);
    work->world.mtx.t[0] -= m.t[0] - p->world_x.w;
    work->world.mtx.t[2] -= m.t[2] - p->world_z.w;
}

s32 licker_spawn_damage_fx(LickerUtilActor *work, LickerDamageFxDesc *desc, s32 use_alt_tbl) {
    Re2PartsWork *parts;
    s32 spawn_cnt;
    s32 base_idx;
    s32 rand_range;
    LickerDamageFxEntry *entry;

    spawn_cnt = desc->b0;
    parts = RE2_PTR_GET(work->parts, Re2PartsWork);
    rand_range = desc->b3;
    if (use_alt_tbl != 0) {
        base_idx = desc->b2;
    } else {
        base_idx = desc->b1;
    }
    if (spawn_cnt != 0) {
        do {
            u8 idx;
            spawn_cnt -= 1;
            idx = actor_rand_u8() & (rand_range - 1);
            entry = &k_licker_damage_fx_tbl[base_idx + idx];
            esp_spawn_basic((desc->b4 << 24) | (desc->b5 << 16) | desc->h6, 0, parts[entry->h6].world_mtx, entry);
        } while (spawn_cnt != 0);
    }
    work->spark_fx_step.s = 0;
    switch (work->hit_weapon_id) {
    case WPN_KNIFE:
        break;
    case WPN_GRENADE_ACID:
        if (((u8 *)&parts->tint_color)[3] == LICKER_TINT_CHARRED) {
            break;
        }
        licker_tint_body_parts((Re2Actor *)work, LICKER_PART_COUNT, LICKER_TINT_ACID, LICKER_TINT_ACID, LICKER_TINT_ACID);
        break;
    case WPN_SPARK_SHOT:
        licker_update_spark_fx(work);
        licker_tint_body_parts((Re2Actor *)work, LICKER_PART_COUNT, LICKER_TINT_CHARRED, LICKER_TINT_CHARRED, LICKER_TINT_CHARRED);
        break;
    case WPN_GRENADE_FLAME:
    case WPN_FLAMETHROWER:
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        licker_tint_body_parts((Re2Actor *)work, LICKER_PART_COUNT, LICKER_TINT_CHARRED, LICKER_TINT_CHARRED, LICKER_TINT_CHARRED);
        break;
    }
}

void licker_update_spark_fx(LickerUtilActor *work) {
    void *part_mtx;
    Re2PartsWork *parts;

    parts = RE2_PTR_GET(work->parts, Re2PartsWork);
    if (work->spark_fx_step.u == 0) {
        RE2_PTR_SET(g_licker_spark_fx_cursor, LickerSparkFxEntry, k_licker_spark_fx_tbl);
        RE2_FPTR_SET(work->spark_fx_cb, LickerSparkCb, licker_update_spark_fx);
        work->spark_fx_step.u = (u8) (work->spark_fx_step.u + 1);
        return;
    }
    do {
        if (!(RE2_PTR_GET(g_licker_spark_fx_cursor, LickerSparkFxEntry)->flags & 2)) {
            part_mtx = parts[RE2_PTR_GET(g_licker_spark_fx_cursor, LickerSparkFxEntry)->part_idx].world_mtx;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + FX_ONE) | LICKER_SPARK_FX_BASE, 0, part_mtx, RE2_PTR_GET(g_licker_spark_fx_cursor, LickerSparkFxEntry));
        }
    } while (RE2_PTR_POSTINC(g_licker_spark_fx_cursor, LickerSparkFxEntry)->flags & 1);
    if (work->spark_fx_step.u == LICKER_SPARK_FX_STEPS) {
        RE2_FPTR_SET(work->spark_fx_cb, LickerSparkCb, NULL);
    }
    work->spark_fx_step.u = (u8) (work->spark_fx_step.u + 1);
}

void licker_set_height_aim_flags(u32 *flags, s32 height_zone) {
    switch (height_zone) {
    case LICKER_AIM_HIGH:
        *flags = (*flags & LICKER_AIM_FLAG_CLEAR_MASK) | LICKER_AIM_FLAG_HIGH;
        break;
    case LICKER_AIM_HIGH_MID:
        *flags = (*flags & LICKER_AIM_FLAG_CLEAR_MASK) | LICKER_AIM_FLAG_HIGH_MID;
        break;
    case LICKER_AIM_MID:
        *flags = (*flags & LICKER_AIM_FLAG_CLEAR_MASK) | LICKER_AIM_FLAG_MID;
        break;
    case LICKER_AIM_MID_LOW:
        *flags = (*flags & LICKER_AIM_FLAG_CLEAR_MASK) | LICKER_AIM_FLAG_MID_LOW;
        break;
    case LICKER_AIM_LOW:
        if (((Re2GameState *)g_game_state)->player_weapon_id == WPN_SHOTGUN || ((Re2GameState *)g_game_state)->player_weapon_id == WPN_SHOTGUN_CUSTOM) {
            *flags = (*flags & LICKER_AIM_FLAG_CLEAR_MASK) | LICKER_AIM_FLAG_MID_LOW;
        } else {
            *flags = (*flags & LICKER_AIM_FLAG_CLEAR_MASK) | LICKER_AIM_FLAG_LOW;
        }
        break;
    case LICKER_AIM_NONE:
        *flags &= LICKER_AIM_FLAG_CLEAR_MASK;
        break;
    }
}

void licker_tint_body_parts(Re2Actor *work, u32 part_count, s32 r, s32 g, s32 b) {
    u32 i;
    Re2PartsWork *p = RE2_PTR_GET(work->parts, Re2PartsWork);
    for (i = 0; i < part_count; i++) {
        p[i].tint_color = (p[i].tint_color & LICKER_TINT_ALPHA_MASK) | ((b << 16) | (g << 8) | r);
    }
}

s32 licker_avoid_wall_obstacle(Re2Actor *work, s16 turn_step, s32 invert_dir) {
    Re2SVec sv = k_licker_wall_avoid_vec;
    Vec3 pos;
    s32 diff;
    s32 abs_diff;

    camutil_rotate_vec_y_mtx(work->rot_y.s, RE2_PTR(void, work->surface_mtx), &sv, &sv);
    pos.vx = work->pos_x.w + sv.vx;
    pos.vz = work->pos_z.w + sv.vz;
    sca_check_actor_collision(&pos, LICKER_AVOID_COL_RADIUS, 1 << work->floor_no, LICKER_AVOID_COL_MASK);
    if (((Re2GameState *)g_game_state)->sca_hit_box != 0) {
        if (work->hit_weapon_id == 0) {
            s32 ang = ((((u16)sca_get_box_edge_dir(&work->pos_x.w, RE2_PTR(void, ((Re2GameState *)g_game_state)->sca_hit_box))) << LICKER_CLIMB_DIR_SHIFT) + ANGLE_180) & ANGLE_MASK;
            diff = (work->rot_y.s & ANGLE_MASK) - ang;
            abs_diff = diff < 0 ? -diff : diff;
            if (abs_diff > ANGLE_180) {
                diff -= ANGLE_360;
            }
            if (diff != 0) {
                work->hit_weapon_id = turn_step;
            } else {
                work->hit_weapon_id = -turn_step;
            }
            if (invert_dir != 0) {
                work->hit_weapon_id = -(s32)work->hit_weapon_id;
            }
        }
        work->rot_y.s += (s8)work->hit_weapon_id;
        return 1;
    }
    work->hit_weapon_id = 0;
    return 0;
}

void licker_disable_part_hitboxes(LickerUtilActor *work) {
    Re2PartsWork *part;
    u32 idx;

    idx = 0;
    part = RE2_PTR_GET(work->parts, Re2PartsWork);
    do {
        idx += 1;
        part->flags |= LICKER_PART_NO_HITBOX;
        part++;
    } while (idx < LICKER_PART_COUNT_U);
}

void licker_unused_stub(void) {

}
