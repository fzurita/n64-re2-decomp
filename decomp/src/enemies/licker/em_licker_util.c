/* enemies/licker/em_licker_util.c (19 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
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

typedef struct {
    u8 pad0[0x199B8];
    s32 sca_hit_box;
} GState;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0x8];
    s32 local_rot_mtx;
    u8 pad74[0x12E];
    u8 floor_level;
    u8 pad1A3[0x12F];
    s16 climb_target_y;
} Work;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s32 vx, vy, vz;
} VECTOR;
typedef struct {
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } vx, vy, vz;
} Vec3Split;
typedef struct {
    u32 flags;
    u8 pad04[0x24];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } x;
    s32 y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x3C];
    s32 local_rot_mtx;
    u8 pad74[0x240];
    s8 climb_face_dir;
    u8 pad2B5[0x7];
    s32 wall_sca_box;
    u8 pad2C0[0x8];
    u16 combat_flags;
    u8 pad2CA[0x6];
    u16 climb_target_x;
    s16 climb_target_y;
    u16 climb_target_z;
} LickerClimbWork;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec8;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec6;
typedef struct {
    u32 flags;
    u8 pad4[0x24];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[8];
    s32 local_rot_mtx;
    u8 pad74[0x240];
    u8 climb_face_dir;
    u8 pad2B5[0x1B];
    s16 climb_target_x;
    s16 climb_target_y;
    s16 climb_target_z;
} LickerSnapWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVEC;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VEC;
typedef struct {
    u8 pad0[8];
    u16 attr;
} ScaData;
typedef struct {
    u8 pad_0[0x28];
    s32 x;
    s32 y;
    s32 z;
    u8 pad_1[0x32];
    s16 cdir_y;
    u8 pad_2[0x8];
    s32 local_rot_mtx;
    u8 pad_3[0x192];
    s8 wall_dst_dir;
    u8 wall_src_dir;
    u8 pad_4[0xB4];
    F5_PTR_CELL(ScaData) wall_sca_box;
} Work14;
typedef struct {
    s16 val;
    s16 pad;
} Val4;
typedef struct {
    s32 flags;
    u8 pad04[0x11C];
    F5_PTR_CELL(Val4) morph_weights;
    u8 pad124[0x54];
} Part;
typedef struct {
    u8 pad00[0x234];
    F5_PTR_CELL(Part) parts;
    u8 pad238[0x7E];
    u8 tongue_state;
    u8 pad2B7[0x25];
    u8 tongue_step;
} LickerTongueWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} LickerFxVec;
typedef struct {
    u32 r : 8;
    u32 g : 8;
    u32 b : 8;
    u32 a : 8;
} GameStateBloodColor;
typedef struct {
    u8 pad0[0x19A78];
    s32 noise_flags;
    u8 pad1[0x19C72 - 0x19A7C];
    s16 player_hp;
    u8 pad2[0x19D38 - 0x19C74];
    F5_PTR_CELL(s32) partner_actors[2];
} GameStateFloorSense;
typedef struct {
    u8 pad0[0x19A7A];
    u16 weapon_fire_flags;
} GameStateNoiseLo;
typedef struct {
    u8 pad00[4];
    u8 main_state;
    u8 pad05[8];
    u8 target_slot;
    u8 pad0E[0x27E];
    s32 target_dist;
    u8 pad290[0x25];
    s8 alert_level;
    u8 pad2B6[0x12];
    u16 combat_flags;
} LickerAlertWork;
typedef struct {
    u8 pad00[0x19A78];
    union {
        u32 w;
        struct {
            u16 hi;
            u16 lo;
        } h;
    } noise_flags;
    u8 pad19A7C[9];
    u8 footstep_flag;
    u8 pad19A86[0x1EC];
    s16 player_hp;
    u8 pad19C74[0xC4];
    F5_PTR_CELL(void) partner_actors[2];
} GameStateAlertSense;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x08];
    MATRIX local_mtx;
    u8 pad28[0x24];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} LickerBonePart;
typedef struct {
    u8 pad00[0x14];
    MATRIX world_mtx;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    F5_PTR_CELL(LickerBonePart) parts;
} LickerFootWork;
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
typedef struct { u8 pad[8]; u16 part_idx; u16 flags; } LickerSparkFxEntry;
typedef struct {
    u8 pad00[0x19C2A];
    u16 player_weapon_id;
} GameStateAimHeight;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pos_y;
    u8 pad30[0x284];
    u8 climb_face_dir;
    u8 pad2B5[0x13];
    u16 combat_flags;
    u8 pad2CA[6];
    s16 climb_target_x;
    s16 climb_target_y;
    s16 climb_target_z;
} LickerClimbAnchorWork;
typedef struct {
    u8 pad00[4];
    u16 radius_x;
    u16 radius_z;
    u8 pad08[0xC];
    F5_PTR_CELL(void) follow_pos;
    u8 color_r;
    u8 color_g;
    u8 color_b;
} LickerShadowSlot;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x14];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} LickerBloodPart;
typedef struct {
    s32 flags;
    u8 pad04[0x1EE];
    s16 hp;
    u8 pad1F4[2];
    s16 blood_pool_timer;
    u8 pad1F8[0x10];
    F5_PTR_CELL(LickerShadowSlot) shadow_slot;
    u8 pad20C[0x28];
    F5_PTR_CELL(LickerBloodPart) parts;
    u8 pad238[0x26];
    s16 floor_y;
    u8 pad260[0x57];
    u8 blood_pool_state;
    u16 shadow_base_rx;
    u16 shadow_base_rz;
} LickerBloodWork;
typedef struct {
    s16 radius_x;
    s16 radius_z;
    s16 off_x;
    s16 off_z;
    s16 off_y;
    s16 width_x;
    s16 width_z;
    s16 height;
    u8 pad10[0x10];
} LickerColCyl;
typedef struct {
    u8 pad00[0x12C];
    LickerColCyl col_cyl[3];
    u8 pad18C[0xF8];
    s32 col_cyl_count;
    u8 pad288[2];
    s16 col_radius;
} LickerHitboxWork;
typedef struct {
    s32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0x28];
    union {
        u32 rgba;
        struct {
            u8 a;
            u8 b;
            u8 g;
            u8 r;
        } ch;
    } tint;
    u8 pad64[0x114];
} LickerFxPart;
typedef struct LickerFxWork LickerFxWork;
typedef void (*LickerSparkCb)(LickerFxWork *);
struct LickerFxWork {
    u8 pad00[0x234];
    F5_PTR_CELL(LickerFxPart) parts;
    u8 pad238[0x93];
    u8 hit_weapon_id;
    u8 pad2CC[3];
    union {
        s8 s;
        u8 u;
    } spark_fx_step;
    u8 pad2D0[8];
    F5_FPTR_CELL(LickerSparkCb) spark_fx_cb;
};
typedef struct {
    u8 pad0[0x60];
    u32 tint_rgba;
    u8 pad1[0x178 - 0x64];
} LickerBodyPart;
typedef struct {
    u8 pad00[0x234];
    F5_PTR_CELL(LickerBodyPart) parts;
} LickerTintWork;
typedef struct {
    s16 x, y, z, pad;
} LickerAvoidSVec;
typedef struct {
    s32 x, y, z;
} LickerAvoidVec;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[8];
    s32 local_rot_mtx;
    u8 pad74[0x12E];
    u8 floor_level;
    u8 pad1A3[0x129];
    u8 avoid_turn_dir;
} LickerWallAvoidWork;
typedef struct {
    u8 pad00[0x199B8];
    s32 sca_hit_box;
} GameStateAvoidSense;

extern s32 g_sca_query_hit_flags;
extern s16 g_sca_query_ceil_y_s16;
extern s32 g_sca_query_slope_floor_y;
extern SVECTOR k_licker_climb_probe_vec;
extern SVec8 k_licker_snap_surface_vec;
extern SVec6 k_licker_climb_rot_tbl[][4];
extern SVec6 g_licker_surface_rot_delta;
extern F5_PTR_CELL(ScaData) g_sca_hit_list[];
extern s32 g_licker_active_tongue_id;
extern s32 g_player_actor;
extern LickerDamageFxEntry k_licker_damage_fx_tbl[];
extern LickerSparkFxEntry k_licker_spark_fx_tbl[];
extern F5_PTR_CELL(LickerSparkFxEntry) g_licker_spark_fx_cursor;
extern LickerAvoidSVec k_licker_wall_avoid_vec;
extern u8 g_game_state[];

extern s16 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
extern s16 sca_check_actor_collision(void *, s32, s32, u32);
extern s32 sca_get_box_edge_dir(void *, void *);
extern void camutil_rotate_vec_y_mtx(s32, void *, void *, void *);
extern u32 em_util_classify_range_4(s32, s32, s32, s32);
extern u32 sca_get_dominant_axis(void *);
extern s32 sca_get_box_hit_face(void *, void *, void *, s32);
extern void sca_clamp_pos_to_box_surface(void *, void *, void *, Vec3Split *);
extern void camutil_rotate_vec_y(s16, SVECTOR *, SVECTOR *);
extern s32 em_util_move_toward_xz(void *, void *, s16);
extern s32 em_util_approach_s32(s32 *, s32, s16);
extern void em_util_turn_surface_to_yaw(void *, s32, s16);
extern u32 sca_get_dominant_face(void *);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern s32 sca_get_box_side_coord(u32, ScaData *);
extern void morph_anim_eval_part_and_bones(LickerTongueWork *, Part *);
extern s32 actor_rand_u8(void);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void re2_memset(void *, s8, s32);
extern void gte_rot_matrix_yxz(s16 *, MATRIX *);
extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);
void licker_update_spark_fx(LickerFxWork *work);
void licker_tint_body_parts(LickerTintWork *work, u32 part_count, s32 r, s32 g, s32 b);

extern union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } s;
} g_sca_query_floor_y;

s32 licker_probe_surface_ahead(Work *work, void *probe_ofs) {
    VECTOR pos;
    SVECTOR sv;
    s16 y;

    camutil_rotate_vec_y_mtx(work->yaw, F5_PTR(void, work->local_rot_mtx), probe_ofs, &sv);
    pos.vx = work->pos_x + sv.vx;
    pos.vy = work->pos_y + sv.vy;
    pos.vz = work->pos_z + sv.vz;
    if (sca_get_dominant_axis(F5_PTR(void, work->local_rot_mtx)) == 0) {
        sca_check_actor_collision(&pos, LICKER_PROBE_COL_RADIUS, 1 << work->floor_level, LICKER_PROBE_WALL_MASK);
        return ((GState *)g_game_state)->sca_hit_box != 0;
    }
    ((GState *)g_game_state)->sca_hit_box = 0;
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

void licker_calc_climb_target(LickerClimbWork *work) {
    SVECTOR sv = k_licker_climb_probe_vec;
    Vec3Split pos;
    s8 dir;

    if (((GState *)g_game_state)->sca_hit_box != 0) {
        work->wall_sca_box = ((GState *)g_game_state)->sca_hit_box;
        pos.vx.l = work->x.l;
        pos.vy.l = work->y;
        pos.vz.l = work->z.l;
        sca_clamp_pos_to_box_surface(&work->x.l, F5_PTR(void, work->wall_sca_box), F5_PTR(void, work->local_rot_mtx), &pos);
        dir = sca_get_box_hit_face(&work->x.l, F5_PTR(void, work->wall_sca_box), F5_PTR(void, work->local_rot_mtx), 0);
        camutil_rotate_vec_y(dir << LICKER_CLIMB_DIR_SHIFT, &sv, &sv);
        work->climb_target_x = pos.vx.s.lo + sv.vx;
        work->climb_target_z = pos.vz.s.lo + sv.vz;
        work->combat_flags = (work->combat_flags & ~LICKER_COMBAT_CLIMB_XZ_DONE) | LICKER_COMBAT_CLIMB_Y_DONE;
    } else {
        work->climb_target_x = work->x.s.lo;
        work->climb_target_z = work->z.s.lo;
        switch (sca_get_dominant_axis(F5_PTR(void, work->local_rot_mtx))) {
        case LICKER_CLIMB_AXIS_Y:
            if (work->y < work->climb_target_y) {
                dir = DIR_SOUTH;
                work->climb_target_y -= LICKER_CLIMB_TARGET_Y_OFS;
            } else {
                dir = DIR_NORTH;
                work->climb_target_y += LICKER_CLIMB_TARGET_Y_OFS;
            }
            break;
        case LICKER_CLIMB_AXIS_Z:
            if (work->y < work->climb_target_y) {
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
    work->climb_face_dir = dir ^ 2;
    work->flags |= BE_FLAG_DAMAGEABLE;
}

void licker_step_toward_climb_anchor(LickerClimbAnchorWork *work) {
    s32 target_pos[3];

    target_pos[0] = (s32) work->climb_target_x;
    target_pos[2] = (s32) work->climb_target_z;
    if (!(work->combat_flags & LICKER_COMBAT_CLIMB_XZ_DONE) && (em_util_move_toward_xz(&work->pos_x, target_pos, LICKER_CLIMB_MOVE_STEP) != 0)) {
        work->combat_flags |= LICKER_COMBAT_CLIMB_XZ_DONE;
    }
    if (!(work->combat_flags & LICKER_COMBAT_CLIMB_Y_DONE) && (em_util_approach_s32(&work->pos_y, work->climb_target_y, LICKER_CLIMB_MOVE_STEP) != 0)) {
        work->combat_flags |= LICKER_COMBAT_CLIMB_XZ_DONE;
    }
    em_util_turn_surface_to_yaw(work, work->climb_face_dir << LICKER_CLIMB_DIR_SHIFT, LICKER_CLIMB_TURN_STEP);
}

void licker_snap_to_climb_surface(LickerSnapWork *work) {
    SVec8 vec = k_licker_snap_surface_vec;
    s32 idx;

    camutil_rotate_vec_y_mtx(work->yaw, F5_PTR(void, work->local_rot_mtx), &vec, &vec);
    work->pos_x = work->climb_target_x + vec.x;
    work->pos_y += vec.y;
    work->pos_z = work->climb_target_z + vec.z;
    idx = sca_get_dominant_face(F5_PTR(void, work->local_rot_mtx));
    g_licker_surface_rot_delta.x = k_licker_climb_rot_tbl[idx][work->climb_face_dir].x;
    g_licker_surface_rot_delta.y = k_licker_climb_rot_tbl[idx][work->climb_face_dir].y;
    g_licker_surface_rot_delta.z = k_licker_climb_rot_tbl[idx][work->climb_face_dir].z;
    work->flags &= ~BE_FLAG_DAMAGEABLE;
}

u32 licker_check_wall_edge(Work14 *work, void *probe_ofs) {
    SVEC sv;
    VEC v;
    F5_PTR_CELL(ScaData) *p;
    u32 ret;
    s32 floor;
    s32 dir;

    camutil_rotate_vec_y_mtx(work->cdir_y, F5_PTR(void, work->local_rot_mtx), probe_ofs, &sv);
    work->wall_dst_dir = ((actor_atan2_xz(0, 0, sv.vx, sv.vz) + ANGLE_22_5) & ANGLE_270) >> LICKER_CLIMB_DIR_SHIFT;
    v.vx = sv.vx + work->x;
    v.vy = sv.vy;
    v.vz = sv.vz + work->z;
    ret = LICKER_WALL_EDGE_NONE;
    floor = 1 << (work->y / -LICKER_WALL_FLOOR_HEIGHT);
    sca_check_actor_collision(&v, LICKER_PROBE_COL_RADIUS, floor, LICKER_PROBE_WALL_MASK);
    p = g_sca_hit_list;
    if (F5_PTR_GET(*p, ScaData) == 0) {
        return LICKER_WALL_EDGE_DROP;
    }
    sca_check_actor_collision(&v, LICKER_PROBE_COL_RADIUS, floor, LICKER_PROBE_WALL_ALL_MASK);
    do {
        if (F5_PTR_GET(*p, ScaData)->attr & LICKER_PROBE_WALL_MASK) {
            dir = sca_get_box_edge_dir(&v, F5_PTR_GET(*p, ScaData));
            if (F5_PTR_GET(*p, ScaData) != F5_PTR_GET(work->wall_sca_box, ScaData)) {
                F5_PTR_SET(work->wall_sca_box, ScaData, F5_PTR_GET(*p, ScaData));
                if ((dir ^ work->wall_src_dir) & 1) {
                    F5_PTR_SET(work->wall_sca_box, ScaData, F5_PTR_GET(*p, ScaData));
                    return dir & BYTE_MASK;
                }
            } else {
                if (work->wall_src_dir & 1) {
                    work->z = sca_get_box_side_coord(work->wall_src_dir, F5_PTR_GET(*p++, ScaData));
                } else {
                    work->x = sca_get_box_side_coord(work->wall_src_dir, F5_PTR_GET(*p++, ScaData));
                }
                continue;
            }
        } else {
            ret |= LICKER_WALL_EDGE_BLOCKED;
        }
        p++;
    } while (F5_PTR_GET(*p, ScaData) != 0);
    return ret;
}

s32 licker_update_tongue_parts(LickerTongueWork *work) {
    Part *p = &F5_PTR_GET(work->parts, Part)[LICKER_TONGUE_PART_IDX];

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
        F5_PTR_GET(p->morph_weights, Val4)[3].val += FX_HALF;
        morph_anim_eval_part_and_bones(work, p);
        if (F5_PTR_GET(p->morph_weights, Val4)[3].val >= FX_ONE) {
            work->tongue_state++;
        }
        break;
    case LICKER_TONGUE_EXTEND_MID:
        F5_PTR_GET(p->morph_weights, Val4)[4].val += FX_QUARTER;
        morph_anim_eval_part_and_bones(work, p);
        if (F5_PTR_GET(p->morph_weights, Val4)[4].val >= FX_ONE) {
            work->tongue_step = 4;
            work->tongue_state++;
        }
        break;
    case LICKER_TONGUE_EXTEND_CHAIN:
        F5_PTR_GET(p->morph_weights, Val4)[work->tongue_step + 1].val += FX_ONE;
        morph_anim_eval_part_and_bones(work, p);
        if (F5_PTR_GET(p->morph_weights, Val4)[work->tongue_step + 1].val >= FX_ONE) {
            if (++work->tongue_step == LICKER_TONGUE_CHAIN_END) {
                work->tongue_state++;
                F5_PTR_GET(p->morph_weights, Val4)[3].val = 0;
                F5_PTR_GET(p->morph_weights, Val4)[4].val = 0;
                F5_PTR_GET(p->morph_weights, Val4)[5].val = 0;
                F5_PTR_GET(p->morph_weights, Val4)[6].val = 0;
                F5_PTR_GET(p->morph_weights, Val4)[7].val = 0;
                F5_PTR_GET(p->morph_weights, Val4)[8].val = 0;
                F5_PTR_GET(p->morph_weights, Val4)[9].val = 0;
                F5_PTR_GET(p->morph_weights, Val4)[10].val = 0;
            }
        }
        break;
    case LICKER_TONGUE_RETRACT:
        F5_PTR_GET(p->morph_weights, Val4)[11].val -= FX_ONE;
        morph_anim_eval_part_and_bones(work, p);
        if (F5_PTR_GET(p->morph_weights, Val4)[11].val <= 0) {
            work->tongue_state = 0;
            g_licker_active_tongue_id = 0;
            p->flags = 0;
        }
        break;
    }
    return 0;
}

void licker_update_shadow_and_blood(LickerBloodWork *work) {
    LickerFxVec fx_ofs;
    s32 a1;
    LickerShadowSlot *s0;
    LickerBloodPart *s2;

    s0 = F5_PTR_GET(work->shadow_slot, LickerShadowSlot);
    s2 = F5_PTR_GET(work->parts, LickerBloodPart);
    re2_memset(&fx_ofs, 0, sizeof(fx_ofs));
    switch (work->blood_pool_state) {
    case LICKER_BLOOD_SHADOW_SCALE:
        a1 = LICKER_SHADOW_MAX_DIST - (work->floor_y - s2->world_y);
        if (a1 < 0) {
            a1 = 0;
        }
        s0->radius_x = (work->shadow_base_rx * a1) / LICKER_SHADOW_MAX_DIST;
        s0->radius_z = (work->shadow_base_rz * a1) / LICKER_SHADOW_MAX_DIST;
        break;
    case LICKER_BLOOD_POOL_INIT:
        F5_PTR_SET(s0->follow_pos, void, &s2[2].world_x);
        work->blood_pool_timer = 0;
        work->flags |= LICKER_BLOOD_POOL_FLAGS;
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

s32 *licker_sense_target_floor(LickerAlertWork *work) {
    if (((GameStateFloorSense *)g_game_state)->player_hp < 0) {
        return NULL;
    }
    if (work->main_state == RE2_ROUTINE_SPECIAL) {
        work->alert_level = 0;
        return NULL;
    }
    if (work->combat_flags & 1) {
        return &g_player_actor;
    }
    if (work->target_slot < 2) {
        work->alert_level = 1;
        return F5_PTR_GET(((GameStateFloorSense *)g_game_state)->partner_actors[work->target_slot], s32);
    }
    switch (em_util_classify_range_4(work->target_dist, LICKER_SENSE_FLOOR_R0, LICKER_SENSE_FLOOR_R1, LICKER_SENSE_FLOOR_R2)) {
    case LICKER_RANGE_CLOSE:
        if (((GameStateFloorSense *)g_game_state)->noise_flags & LICKER_NOISE_ALL_MASK) {
            work->alert_level = 1;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_NEAR:
        if (((GameStateNoiseLo *)g_game_state)->weapon_fire_flags & LICKER_NOISE_GUN_MASK) {
            work->alert_level = 1;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_MID:
    case LICKER_RANGE_FAR:
        if (((GameStateNoiseLo *)g_game_state)->weapon_fire_flags & LICKER_NOISE_GUN_MASK) {
            work->alert_level = 1;
            return &g_player_actor;
        }
        break;
    }
    return NULL;
}

void *licker_sense_target_alert(LickerAlertWork *work) {
    u32 cond;

    if (((GameStateAlertSense *)g_game_state)->player_hp >= 0) {
        if (work->main_state == RE2_ROUTINE_SPECIAL) {
            work->alert_level = 0;
            return NULL;
        }
        if (work->combat_flags & 1) {
            work->alert_level = 1;
            return &g_player_actor;
        }
        if (work->target_slot < 2) {
            work->alert_level = 2;
            return F5_PTR_GET(((GameStateAlertSense *)g_game_state)->partner_actors[work->target_slot], void);
        }
        switch (em_util_classify_range_4(work->target_dist, LICKER_SENSE_ALERT_R0, LICKER_SENSE_ALERT_R1, LICKER_SENSE_ALERT_R2)) {
        case LICKER_RANGE_CLOSE:
            cond = ((GameStateAlertSense *)g_game_state)->footstep_flag;
            break;
        case LICKER_RANGE_NEAR:
            cond = ((GameStateAlertSense *)g_game_state)->noise_flags.w & LICKER_NOISE_ALL_MASK;
            break;
        case LICKER_RANGE_MID:
        case LICKER_RANGE_FAR:
            cond = ((GameStateAlertSense *)g_game_state)->noise_flags.h.lo & LICKER_NOISE_GUN_MASK;
            break;
        default:
            return NULL;
        }
        if (cond != 0) {
            work->alert_level = 2;
            return &g_player_actor;
        }
    }
    return NULL;
}

void licker_set_floor_hitboxes(LickerHitboxWork *work) {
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

void licker_set_wall_hitboxes(LickerHitboxWork *work) {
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

void licker_sync_foot_anchor(LickerFootWork *work, s32 foot_idx) {
    MATRIX m;
    LickerBonePart *p;

    p = F5_PTR_GET(work->parts, LickerBonePart);
    gte_rot_matrix_yxz(work->rot, &work->world_mtx);
    gte_comp_matrix_asm(&work->world_mtx, &p->local_mtx, &m);
    p += foot_idx * 4 + LICKER_FOOT_BONE_BASE;
    gte_comp_matrix_asm(&m, &p[-2].local_mtx, &m);
    gte_comp_matrix_asm(&m, &p[-1].local_mtx, &m);
    gte_comp_matrix_asm(&m, &p[0].local_mtx, &m);
    work->world_mtx.t[0] -= m.t[0] - p->world_x;
    work->world_mtx.t[2] -= m.t[2] - p->world_z;
}

s32 licker_spawn_damage_fx(LickerFxWork *work, LickerDamageFxDesc *desc, s32 use_alt_tbl) {
    LickerFxPart *parts;
    s32 spawn_cnt;
    s32 base_idx;
    s32 rand_range;
    LickerDamageFxEntry *entry;

    spawn_cnt = desc->b0;
    parts = F5_PTR_GET(work->parts, LickerFxPart);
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
        if (parts->tint.ch.r == LICKER_TINT_CHARRED) {
            break;
        }
        licker_tint_body_parts((LickerTintWork *)work, LICKER_PART_COUNT, LICKER_TINT_ACID, LICKER_TINT_ACID, LICKER_TINT_ACID);
        break;
    case WPN_SPARK_SHOT:
        licker_update_spark_fx(work);
        licker_tint_body_parts((LickerTintWork *)work, LICKER_PART_COUNT, LICKER_TINT_CHARRED, LICKER_TINT_CHARRED, LICKER_TINT_CHARRED);
        break;
    case WPN_GRENADE_FLAME:
    case WPN_FLAMETHROWER:
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        licker_tint_body_parts((LickerTintWork *)work, LICKER_PART_COUNT, LICKER_TINT_CHARRED, LICKER_TINT_CHARRED, LICKER_TINT_CHARRED);
        break;
    }
}

void licker_update_spark_fx(LickerFxWork *work) {
    void *part_mtx;
    LickerFxPart *parts;

    parts = F5_PTR_GET(work->parts, LickerFxPart);
    if (work->spark_fx_step.u == 0) {
        F5_PTR_SET(g_licker_spark_fx_cursor, LickerSparkFxEntry, k_licker_spark_fx_tbl);
        F5_FPTR_SET(work->spark_fx_cb, LickerSparkCb, licker_update_spark_fx);
        work->spark_fx_step.u = (u8) (work->spark_fx_step.u + 1);
        return;
    }
    do {
        if (!(F5_PTR_GET(g_licker_spark_fx_cursor, LickerSparkFxEntry)->flags & 2)) {
            part_mtx = parts[F5_PTR_GET(g_licker_spark_fx_cursor, LickerSparkFxEntry)->part_idx].world_mtx;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + FX_ONE) | LICKER_SPARK_FX_BASE, 0, part_mtx, F5_PTR_GET(g_licker_spark_fx_cursor, LickerSparkFxEntry));
        }
    } while (F5_PTR_POSTINC(g_licker_spark_fx_cursor, LickerSparkFxEntry)->flags & 1);
    if (work->spark_fx_step.u == LICKER_SPARK_FX_STEPS) {
        F5_FPTR_SET(work->spark_fx_cb, LickerSparkCb, NULL);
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
        if (((GameStateAimHeight *)g_game_state)->player_weapon_id == WPN_SHOTGUN || ((GameStateAimHeight *)g_game_state)->player_weapon_id == WPN_SHOTGUN_CUSTOM) {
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

void licker_tint_body_parts(LickerTintWork *work, u32 part_count, s32 r, s32 g, s32 b) {
    u32 i;
    LickerBodyPart *p = F5_PTR_GET(work->parts, LickerBodyPart);
    for (i = 0; i < part_count; i++) {
        p[i].tint_rgba = (p[i].tint_rgba & LICKER_TINT_ALPHA_MASK) | ((b << 16) | (g << 8) | r);
    }
}

s32 licker_avoid_wall_obstacle(LickerWallAvoidWork *work, s16 turn_step, s32 invert_dir) {
    LickerAvoidSVec sv = k_licker_wall_avoid_vec;
    LickerAvoidVec pos;
    s32 diff;
    s32 abs_diff;

    camutil_rotate_vec_y_mtx(work->yaw, F5_PTR(void, work->local_rot_mtx), &sv, &sv);
    pos.x = work->pos_x + sv.x;
    pos.z = work->pos_z + sv.z;
    sca_check_actor_collision(&pos, LICKER_AVOID_COL_RADIUS, 1 << work->floor_level, LICKER_AVOID_COL_MASK);
    if (((GameStateAvoidSense *)g_game_state)->sca_hit_box != 0) {
        if (work->avoid_turn_dir == 0) {
            s32 ang = ((((u16)sca_get_box_edge_dir(&work->pos_x, F5_PTR(void, ((GameStateAvoidSense *)g_game_state)->sca_hit_box))) << LICKER_CLIMB_DIR_SHIFT) + ANGLE_180) & ANGLE_MASK;
            diff = (work->yaw & ANGLE_MASK) - ang;
            abs_diff = diff < 0 ? -diff : diff;
            if (abs_diff > ANGLE_180) {
                diff -= ANGLE_360;
            }
            if (diff != 0) {
                work->avoid_turn_dir = turn_step;
            } else {
                work->avoid_turn_dir = -turn_step;
            }
            if (invert_dir != 0) {
                work->avoid_turn_dir = -(s32)work->avoid_turn_dir;
            }
        }
        work->yaw += (s8)work->avoid_turn_dir;
        return 1;
    }
    work->avoid_turn_dir = 0;
    return 0;
}

void licker_disable_part_hitboxes(LickerFxWork *work) {
    LickerFxPart *part;
    u32 idx;

    idx = 0;
    part = F5_PTR_GET(work->parts, LickerFxPart);
    do {
        idx += 1;
        part->flags |= LICKER_PART_NO_HITBOX;
        part++;
    } while (idx < LICKER_PART_COUNT_U);
}

void licker_unused_stub(void) {

}
