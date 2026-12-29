/* enemies/licker_lab/em_licker_lab_util.c (19 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"
#include "common.h"

#define LICKER_WALL_PROBE_RADIUS      10
#define LICKER_COL_MASK_WALL          0x200
#define LICKER_COL_MASK_FLOOR_OBST    0x400
#define LICKER_COL_MASK_WALL_CEIL     0x600
#define LICKER_FLG_CLIMB_XZ_DONE      0x10
#define LICKER_FLG_CLIMB_Y_DONE       0x20
#define LICKER_CLIMB_ANCHOR_Y_OFS     0x898
#define LICKER_CLIMB_STEP_SPEED       0x30
#define LICKER_CLIMB_TURN_SPEED       0x20

#define LICKER_FLOOR_HEIGHT_DIV       (-1800)
#define LICKER_EDGE_NO_CORNER         0x80000000
#define LICKER_EDGE_NO_SURFACE        0x40000000
#define LICKER_EDGE_NON_WALL_HIT      0x20000000

#define LICKER_TONGUE_DELAY_FRAMES    17
#define LICKER_TONGUE_MAX_BONE        11

#define LICKER_SHADOW_MAX_HEIGHT      9000
#define LICKER_BE_FLG_BLOOD_POOL      0x0A
#define LICKER_BLOOD_GROW_MAX_TICKS   0x70
#define LICKER_BLOOD_FADE_IN_TICKS    0x10
#define LICKER_ESP_DROOL_DROP         0x00150800

#define LICKER_SENSE_DIST_NEAR        3000
#define LICKER_SENSE_DIST_FLOOR_MID   9000
#define LICKER_SENSE_DIST_FLOOR_FAR   9100
#define LICKER_SENSE_DIST_ALERT_MID   5000
#define LICKER_SENSE_DIST_ALERT_FAR   7000
#define LICKER_PL_SND_MASK_ALL        0x17
#define LICKER_PL_NOISE_MASK_LOUD     5

#define LICKER_HB_BODY_OFF_X          0x2A0
#define LICKER_HB_FLOOR_RADIUS        0x2BC
#define LICKER_HB_FLOOR_SIZE_XZ       0x250
#define LICKER_HB_BODY_SIZE_Y         0x258
#define LICKER_HB_FLOOR_HALF_XZ       0x3E8
#define LICKER_HB_TAIL_OFF_X          (-0x60)
#define LICKER_HB_TAIL_OFF_Z          (-0x180)
#define LICKER_HB_SMALL_EXTENT        0x180
#define LICKER_HB_WALL_OFF_Z          (-0xC8)
#define LICKER_HB_WALL_RADIUS         0x1E4
#define LICKER_HB_WALL_HEAD_OFF_X     0x400
#define LICKER_HB_WALL_HEAD_OFF_Z     0x70
#define LICKER_HB_WALL_HEAD_EXTENT    0x380

#define LICKER_BODY_PART_COUNT        22
#define LICKER_BODY_PART_COUNT_U      22U
#define LICKER_TINT_CHARRED           0x48
#define LICKER_TINT_ACID              0x58
#define LICKER_TINT_ALPHA_MASK        0xFF000000
#define LICKER_ESP_SPARK_BASE         0x1000
#define LICKER_ESP_SPARK_BANK         0x06000000
#define LICKER_SPARK_FX_MAX_STEPS     16

#define LICKER_AIM_ZONE_CLEAR_MASK    0xE3FFFFFF
#define LICKER_AIM_BIT_LOW            0x04000000
#define LICKER_AIM_BIT_MID            0x08000000
#define LICKER_AIM_BIT_HIGH           0x10000000
#define LICKER_AIM_BIT_HIGH_MID       (LICKER_AIM_BIT_HIGH | LICKER_AIM_BIT_MID)
#define LICKER_AIM_BIT_MID_LOW        (LICKER_AIM_BIT_MID | LICKER_AIM_BIT_LOW)

#define LICKER_WALL_AVOID_RADIUS      400
#define LICKER_PART_FLG_NO_HITBOX     0x8000
#define LICKER_LEG_ANKLE_PART_BASE    16

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    u8 pad0[0x28];
    VECTOR pos;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x8];
    s32 surface_mtx;
    u8 pad74[0x12E];
    u8 floor_idx;
    u8 pad1A3[0x12F];
    s16 climb_anchor_y;
} LickerProbeActor;
typedef struct {
    u8 pad0[0x199B8];
    s32 last_hit_col;
} LickerColGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} LickerClimbVec3s;
typedef struct {
    u32 flags;
    u8 pad04[0x24];
    VECTOR pos;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[8];
    s32 surface_mtx;
    u8 pad74[0x240];
    u8 climb_dir;
    u8 pad2B5[7];
    s32 climb_col_ptr;
    u8 pad2C0[8];
    u16 licker_flags;
    u8 pad2CA[6];
    s16 climb_anchor_x;
    s16 climb_anchor_y;
    s16 climb_anchor_z;
} LickerClimbActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} LickerSnapVec3s;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;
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
    s32 surface_mtx;
    u8 pad_3[0x192];
    s8 probe_dir;
    u8 wall_face_dir;
    u8 pad_4[0xB4];
    F5_PTR_CELL(ScaData) wall_col_ptr;
} LickerWallEdgeActor;
typedef struct {
    u8 pad0[0x4];
    struct {
        s16 weight;
        s16 param;
    } arr[11];
} LickerTongueMorph;
typedef struct {
    s32 flags;
    u8 pad04[0x11C];
    F5_PTR_CELL(LickerTongueMorph) morph;
    u8 pad124[0x54];
} LickerTonguePart;
typedef struct {
    u8 pad0[0x234];
    F5_PTR_CELL(LickerTonguePart) parts;
    u8 pad238[0x7E];
    u8 tongue_stage;
    u8 pad2B7[0x25];
    u8 tongue_step;
} LickerTongueActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} LickerBloodVec3s;
typedef struct {
    u8 pad0[4];
    u16 scale_x;
    u16 scale_z;
    u8 pad8[0xC];
    F5_PTR_CELL(void) anchor_mtx;
    u8 tint_r;
    u8 tint_g;
    u8 tint_b;
} LickerShadowSlot;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0x14];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} LickerRootPart;
typedef struct {
    u32 flags;
    u8 pad4[0x1EE];
    s16 hp;
    u8 pad1F4[2];
    s16 blood_grow_timer;
    u8 pad1F8[0x10];
    F5_PTR_CELL(LickerShadowSlot) shadow_slot;
    u8 pad20C[0x28];
    F5_PTR_CELL(LickerRootPart) root_part;
    u8 pad238[0x26];
    s16 floor_y;
    u8 pad260[0x57];
    u8 blood_pool_state;
    u16 shadow_base_x;
    u16 shadow_base_z;
} LickerShadowActor;
typedef struct {
    u32 r : 8;
    u32 g : 8;
    u32 b : 8;
    u32 a : 8;
} LickerBloodColorState;
typedef struct {
    u8 pad0[0x19A78];
    s32 player_sound_flags;
    u8 pad1[0x19C72 - 0x19A7C];
    s16 player_hp;
    u8 pad2[0x19D38 - 0x19C74];
    F5_PTR_CELL(s32) target_actor_ptrs[2];
} LickerFloorSenseState;
typedef struct {
    u8 pad0[0x19A7A];
    u16 player_noise_flags;
} LickerNoiseFlagsState;
typedef struct {
    u8 pad0[0x19A78];
    s32 player_sound_flags;
    u8 pad1[0x19A85 - 0x19A7C];
    u8 player_state_b1;
    u8 pad2[0x19C72 - 0x19A86];
    s16 player_hp;
    u8 pad3[0x19D38 - 0x19C74];
    F5_PTR_CELL(s32) target_actor_ptrs[2];
} LickerAlertSenseState;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x8];
    MATRIX local_mtx;
    u8 pad28[0x24];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} LickerFootPart;
typedef struct {
    u8 pad0[0x14];
    MATRIX local_mtx;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    F5_PTR_CELL(LickerFootPart) parts;
} LickerFootActorA;
typedef struct {
    u8 pad0[0x14];
    MATRIX local_mtx;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    F5_PTR_CELL(LickerFootPart) parts;
} LickerFootActorB;
typedef struct {
    u8 pad0[0x14];
    MATRIX mtx;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    F5_PTR_CELL(LickerFootPart) parts;
} EnemyWork;
typedef struct {
    u8 pad0[0x14];
    s16 m[3][3];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    F5_PTR_CELL(LickerFootPart) parts;
} EWork;
typedef struct { u8 count, base_a, base_b, rand_cnt, fx_id, fx_sub; u16 fx_param; } LickerDamageFxDesc;
typedef struct { s16 x, y, z, part; } LickerDamageFxEntry;
typedef struct {
    u8 pad0[4];
    u8 state_main;
    u8 pad5[8];
    u8 target_slot_idx;
    u8 padE[0x27E];
    s32 target_dist;
    u8 pad290[0x25];
    s8 alert_mode;
    u8 pad2B6[0x12];
    u16 licker_flags;
} LickerSenseActor;
typedef struct {
    s16 half_x;
    s16 half_z;
    s16 off_x;
    s16 off_y;
    s16 off_z;
    s16 size_x;
    s16 size_z;
    s16 size_y;
    u8 pad10[0x10];
} LickerHitbox;
typedef struct {
    u8 pad0[0x12C];
    LickerHitbox hitboxes[3];
    u8 pad18C[0xF8];
    s32 hitbox_count;
    u8 pad288[2];
    s16 body_radius;
} LickerHitboxActor;
typedef struct {
    s32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0x28];
    union {
        s32 rgb_word;
        struct {
            u8 flags;
            u8 b;
            u8 g;
            u8 r;
        } ch;
    } tint;
    u8 pad64[0x114];
} LickerBodyPart;
typedef struct LickerFxActor LickerFxActor;
typedef void (*LickerFxCallback)(LickerFxActor *);
struct LickerFxActor {
    u8 flags_b0;
    s8 flags_b1;
    s8 flags_b2;
    s8 flags_b3;
    u8 pad04[0x230];
    F5_PTR_CELL(LickerBodyPart) parts;
    u8 pad238[0x93];
    u8 hit_weapon_id;
    u8 pad2CC[3];
    u8 spark_fx_step;
    u8 pad2D0[8];
    F5_FPTR_CELL(LickerFxCallback) spark_fx_cb;
};
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad06;
    u16 part_idx;
    u16 flags;
} LickerSparkFxEntry;
typedef struct {
    u8 pad0[0x19C2A];
    u16 player_weapon_id;
} LickerWeaponGameState;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
} SVec8;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;
typedef struct {
    u8 pad[0x199B8];
    F5_PTR_CELL(void) last_hit_col;
} LickerWallAvoidGameState;
typedef struct {
    u8 pad0[0x28];
    Vec3 pos;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[8];
    s32 surface_mtx;
    u8 pad74[0x12E];
    u8 floor_idx;
    u8 pad1A3[0x129];
    u8 wall_turn_dir;
} LickerWallAvoidActor;

extern s32 g_sca_query_floor_y;
extern s32 g_sca_query_hit_flags;
extern s16 g_sca_query_ceil_y_s16;
extern s32 g_sca_query_slope_floor_y;
extern LickerClimbVec3s k_licker_lab_climb_probe_vec;
extern LickerSnapVec3s k_licker_lab_snap_surface_vec;
extern Vec3s k_licker_lab_climb_rot_tbl[][4];
extern Vec3s g_licker_lab_surface_rot_delta;
extern F5_PTR_CELL(ScaData) g_sca_hit_list[];
extern s32 g_licker_lab_active_tongue_id;
extern s32 g_player_actor;
extern LickerDamageFxEntry k_licker_lab_damage_fx_tbl[];
extern LickerSparkFxEntry k_licker_lab_spark_fx_tbl[];
extern F5_PTR_CELL(LickerSparkFxEntry) g_licker_lab_spark_fx_cursor;
extern SVec8 k_licker_lab_wall_avoid_vec;
extern u8 g_game_state[];

extern s32 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
extern u32 sca_get_dominant_axis(void *);
extern s32 sca_get_box_hit_face(VECTOR *, void *, void *, s32);
extern void sca_clamp_pos_to_box_surface(VECTOR *, void *, void *, VECTOR *);
extern void camutil_rotate_vec_y(s32, LickerClimbVec3s *, LickerClimbVec3s *);
extern s32 em_util_move_toward_xz(VECTOR *, VECTOR *, s16);
extern s32 em_util_approach_s32(s32 *, s32, s16);
extern void em_util_turn_surface_to_yaw(void *, s32, s16);
extern u32 sca_get_dominant_face(void *);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern s32 sca_get_box_side_coord(u32, ScaData *);
extern void morph_anim_eval_part_and_bones(LickerTongueActor *, LickerTonguePart *);
extern void re2_memset(void *, s32, s32);
extern u32 em_util_classify_range_4(u32, u32, u32, u32);
extern void gte_rot_matrix_yxz(void *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern s16 sca_check_actor_collision(void *, s32, s32, s32);
extern void camutil_rotate_vec_y_mtx(s32, void *, void *, void *);
extern s32 sca_get_box_edge_dir(void *, void *);
extern u32 actor_rand_u8(void);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
void licker_lab_update_spark_fx(LickerFxActor *actor);
void licker_lab_tint_body_parts(LickerFxActor *actor, u32 part_count, s32 red, s32 green, s32 blue);

s32 licker_lab_probe_surface_ahead(LickerProbeActor *actor, s32 probe_vec) {
    VECTOR probe_pos;
    SVECTOR rotated_ofs;
    s16 y;

    camutil_rotate_vec_y_mtx(actor->rot_y, F5_PTR(void, actor->surface_mtx), F5_PTR(void, probe_vec), &rotated_ofs);
    probe_pos.vx = actor->pos.vx + rotated_ofs.vx;
    probe_pos.vy = actor->pos.vy + rotated_ofs.vy;
    probe_pos.vz = actor->pos.vz + rotated_ofs.vz;
    if (sca_get_dominant_axis(F5_PTR(void, actor->surface_mtx)) == 0) {
        sca_check_actor_collision(&probe_pos, LICKER_WALL_PROBE_RADIUS, 1 << actor->floor_idx, LICKER_COL_MASK_WALL);
        return ((LickerColGameState *)g_game_state)->last_hit_col != 0;
    }
    ((LickerColGameState *)g_game_state)->last_hit_col = 0;
    y = sca_query_floor_ceil_y(&probe_pos, 0, LICKER_COL_MASK_WALL_CEIL, 0);
    if (g_sca_query_hit_flags != 0) {
        y = g_sca_query_ceil_y_s16;
    }
    if (y < probe_pos.vy) {
        actor->climb_anchor_y = y;
        return 1;
    }
    if (g_sca_query_slope_floor_y > g_sca_query_floor_y) {
        g_sca_query_floor_y = g_sca_query_slope_floor_y;
    }
    if (probe_pos.vy < g_sca_query_floor_y) {
        actor->climb_anchor_y = g_sca_query_floor_y;
        return 1;
    }
    return 0;
}

void licker_lab_calc_climb_target(LickerClimbActor *actor) {
    LickerClimbVec3s probe_vec = k_licker_lab_climb_probe_vec;
    VECTOR clamped_pos;
    s8 dir;

    if (((LickerColGameState *)g_game_state)->last_hit_col != 0) {
        actor->climb_col_ptr = ((LickerColGameState *)g_game_state)->last_hit_col;
        clamped_pos.vx = actor->pos.vx;
        clamped_pos.vy = actor->pos.vy;
        clamped_pos.vz = actor->pos.vz;
        sca_clamp_pos_to_box_surface(&actor->pos, F5_PTR(void, actor->climb_col_ptr), F5_PTR(void, actor->surface_mtx), &clamped_pos);
        dir = sca_get_box_hit_face(&actor->pos, F5_PTR(void, actor->climb_col_ptr), F5_PTR(void, actor->surface_mtx), 0);
        camutil_rotate_vec_y((s16)(dir << 10), &probe_vec, &probe_vec);
        actor->climb_anchor_x = (u16)clamped_pos.vx + probe_vec.vx;
        actor->climb_anchor_z = (u16)clamped_pos.vz + probe_vec.vz;
        actor->licker_flags = (actor->licker_flags & ~LICKER_FLG_CLIMB_XZ_DONE) | LICKER_FLG_CLIMB_Y_DONE;
    } else {
        actor->climb_anchor_x = actor->pos.vx;
        actor->climb_anchor_z = actor->pos.vz;
        {
        enum LickerDominantAxis {
            LICKER_DOM_AXIS_Y = 1,
            LICKER_DOM_AXIS_Z = 2
        };
        switch (sca_get_dominant_axis(F5_PTR(void, actor->surface_mtx))) {
        case LICKER_DOM_AXIS_Y:
            if (actor->pos.vy < actor->climb_anchor_y) {
                dir = 1;
                actor->climb_anchor_y -= LICKER_CLIMB_ANCHOR_Y_OFS;
            } else {
                dir = 3;
                actor->climb_anchor_y += LICKER_CLIMB_ANCHOR_Y_OFS;
            }
            break;
        case LICKER_DOM_AXIS_Z:
            if (actor->pos.vy < actor->climb_anchor_y) {
                dir = 2;
                actor->climb_anchor_y -= LICKER_CLIMB_ANCHOR_Y_OFS;
            } else {
                dir = 0;
                actor->climb_anchor_y += LICKER_CLIMB_ANCHOR_Y_OFS;
            }
            break;
        }
        }
        actor->licker_flags = (actor->licker_flags & ~LICKER_FLG_CLIMB_Y_DONE) | LICKER_FLG_CLIMB_XZ_DONE;
    }
    actor->climb_dir = dir ^ 2;
    actor->flags |= 8;
}

void licker_lab_step_toward_climb_anchor(LickerClimbActor *actor) {
    VECTOR v;

    v.vx = (s32)actor->climb_anchor_x;
    v.vz = (s32)actor->climb_anchor_z;
    if (!(actor->licker_flags & LICKER_FLG_CLIMB_XZ_DONE) && (em_util_move_toward_xz(&actor->pos, &v, LICKER_CLIMB_STEP_SPEED) != 0)) {
        actor->licker_flags |= LICKER_FLG_CLIMB_XZ_DONE;
    }
    if (!(actor->licker_flags & LICKER_FLG_CLIMB_Y_DONE) && (em_util_approach_s32(&actor->pos.vy, actor->climb_anchor_y, LICKER_CLIMB_STEP_SPEED) != 0)) {
        actor->licker_flags |= LICKER_FLG_CLIMB_XZ_DONE;
    }
    em_util_turn_surface_to_yaw(actor, actor->climb_dir << 10, LICKER_CLIMB_TURN_SPEED);
}

void licker_lab_snap_to_climb_surface(LickerClimbActor *actor) {
    LickerSnapVec3s sv;
    s32 row;

    sv = k_licker_lab_snap_surface_vec;
    camutil_rotate_vec_y_mtx(actor->rot_y, F5_PTR(void, actor->surface_mtx), &sv, &sv);
    actor->pos.vx = actor->climb_anchor_x + sv.vx;
    actor->pos.vy += sv.vy;
    actor->pos.vz = actor->climb_anchor_z + sv.vz;
    row = sca_get_dominant_face(F5_PTR(void, actor->surface_mtx));
    g_licker_lab_surface_rot_delta.x = k_licker_lab_climb_rot_tbl[row][actor->climb_dir].x;
    g_licker_lab_surface_rot_delta.y = k_licker_lab_climb_rot_tbl[row][actor->climb_dir].y;
    g_licker_lab_surface_rot_delta.z = k_licker_lab_climb_rot_tbl[row][actor->climb_dir].z;
    actor->flags &= ~8;
}

u32 licker_lab_check_wall_edge(LickerWallEdgeActor *actor, s32 probe_vec) {
    SVEC sv;
    VEC v;
    F5_PTR_CELL(ScaData) *p;
    u32 ret;
    s32 floor;
    s32 dir;

    camutil_rotate_vec_y_mtx(actor->cdir_y, F5_PTR(void, actor->surface_mtx), F5_PTR(void, probe_vec), &sv);
    actor->probe_dir = ((actor_atan2_xz(0, 0, sv.vx, sv.vz) + ANGLE_22_5) & ANGLE_270) >> 10;
    v.vx = sv.vx + actor->x;
    v.vy = sv.vy;
    v.vz = sv.vz + actor->z;
    ret = LICKER_EDGE_NO_CORNER;
    floor = 1 << (actor->y / LICKER_FLOOR_HEIGHT_DIV);
    sca_check_actor_collision(&v, LICKER_WALL_PROBE_RADIUS, floor, LICKER_COL_MASK_WALL);
    p = g_sca_hit_list;
    if (F5_PTR_GET(*p, ScaData) == 0) {
        return LICKER_EDGE_NO_SURFACE;
    }
    sca_check_actor_collision(&v, LICKER_WALL_PROBE_RADIUS, floor, LICKER_COL_MASK_WALL_CEIL);
    do {
        if (F5_PTR_GET(*p, ScaData)->attr & LICKER_COL_MASK_WALL) {
            dir = sca_get_box_edge_dir(&v, F5_PTR_GET(*p, ScaData));
            if (F5_PTR_GET(*p, ScaData) != F5_PTR_GET(actor->wall_col_ptr, ScaData)) {
                F5_PTR_SET(actor->wall_col_ptr, ScaData, F5_PTR_GET(*p, ScaData));
                if ((dir ^ actor->wall_face_dir) & 1) {
                    F5_PTR_SET(actor->wall_col_ptr, ScaData, F5_PTR_GET(*p, ScaData));
                    return dir & BYTE_MASK;
                }
            } else {
                if (actor->wall_face_dir & 1) {
                    actor->z = sca_get_box_side_coord(actor->wall_face_dir, F5_PTR_GET(*p++, ScaData));
                } else {
                    actor->x = sca_get_box_side_coord(actor->wall_face_dir, F5_PTR_GET(*p++, ScaData));
                }
                continue;
            }
        } else {
            ret |= LICKER_EDGE_NON_WALL_HIT;
        }
        p++;
    } while (F5_PTR_GET(*p, ScaData) != 0);
    return ret;
}

enum LickerTongueStage {
    LICKER_TONGUE_IDLE          = 0,
    LICKER_TONGUE_DELAY_INIT    = 1,
    LICKER_TONGUE_DELAY_WAIT    = 2,
    LICKER_TONGUE_MORPH_BASE    = 3,
    LICKER_TONGUE_MORPH_MID     = 4,
    LICKER_TONGUE_MORPH_EXTEND  = 5,
    LICKER_TONGUE_MORPH_RETRACT = 6
};

s32 licker_lab_update_tongue_parts(LickerTongueActor *actor) {
    LickerTonguePart *p = &F5_PTR_GET(actor->parts, LickerTonguePart)[22];

    switch (actor->tongue_stage) {
    case LICKER_TONGUE_IDLE:
        break;
    case LICKER_TONGUE_DELAY_INIT:
        actor->tongue_step = 0;
        actor->tongue_stage++;
    case LICKER_TONGUE_DELAY_WAIT:
        if (++actor->tongue_step == LICKER_TONGUE_DELAY_FRAMES) {
            actor->tongue_stage++;
        }
        break;
    case LICKER_TONGUE_MORPH_BASE:
        p->flags = 1;
        F5_PTR_GET(p->morph, LickerTongueMorph)->arr[2].weight += FX_HALF;
        morph_anim_eval_part_and_bones(actor, p);
        if (F5_PTR_GET(p->morph, LickerTongueMorph)->arr[2].weight >= FX_ONE) {
            actor->tongue_stage++;
        }
        break;
    case LICKER_TONGUE_MORPH_MID:
        F5_PTR_GET(p->morph, LickerTongueMorph)->arr[3].weight += FX_QUARTER;
        morph_anim_eval_part_and_bones(actor, p);
        if (F5_PTR_GET(p->morph, LickerTongueMorph)->arr[3].weight >= FX_ONE) {
            actor->tongue_step = 4;
            actor->tongue_stage++;
        }
        break;
    case LICKER_TONGUE_MORPH_EXTEND:
        actor->tongue_step[F5_PTR_GET(p->morph, LickerTongueMorph)->arr].weight += FX_ONE;
        morph_anim_eval_part_and_bones(actor, p);
        if (actor->tongue_step[F5_PTR_GET(p->morph, LickerTongueMorph)->arr].weight >= FX_ONE) {
            if (++actor->tongue_step == LICKER_TONGUE_MAX_BONE) {
                actor->tongue_stage++;
                F5_PTR_GET(p->morph, LickerTongueMorph)->arr[2].weight = 0;
                F5_PTR_GET(p->morph, LickerTongueMorph)->arr[3].weight = 0;
                F5_PTR_GET(p->morph, LickerTongueMorph)->arr[4].weight = 0;
                F5_PTR_GET(p->morph, LickerTongueMorph)->arr[5].weight = 0;
                F5_PTR_GET(p->morph, LickerTongueMorph)->arr[6].weight = 0;
                F5_PTR_GET(p->morph, LickerTongueMorph)->arr[7].weight = 0;
                F5_PTR_GET(p->morph, LickerTongueMorph)->arr[8].weight = 0;
                F5_PTR_GET(p->morph, LickerTongueMorph)->arr[9].weight = 0;
            }
        }
        break;
    case LICKER_TONGUE_MORPH_RETRACT:
        F5_PTR_GET(p->morph, LickerTongueMorph)->arr[10].weight -= FX_ONE;
        morph_anim_eval_part_and_bones(actor, p);
        if (F5_PTR_GET(p->morph, LickerTongueMorph)->arr[10].weight <= 0) {
            actor->tongue_stage = 0;
            g_licker_lab_active_tongue_id = 0;
            p->flags = 0;
        }
        break;
    }
    return 0;
}

enum LickerBloodPoolState {
    LICKER_BLOOD_SHADOW_SCALE = 0,
    LICKER_BLOOD_POOL_INIT    = 1,
    LICKER_BLOOD_POOL_GROW    = 2
};

enum LickerSenseRangeBand {
    LICKER_RANGE_NEAR     = 0,
    LICKER_RANGE_MID      = 1,
    LICKER_RANGE_FAR      = 2,
    LICKER_RANGE_VERY_FAR = 3
};

void licker_lab_update_shadow_and_blood(LickerShadowActor *actor) {
    LickerBloodVec3s sv;
    LickerShadowSlot *s0 = F5_PTR_GET(actor->shadow_slot, LickerShadowSlot);
    LickerRootPart *s2 = F5_PTR_GET(actor->root_part, LickerRootPart);
    s32 d;

    re2_memset(&sv, 0, sizeof(LickerBloodVec3s));
    switch (actor->blood_pool_state) {
    case LICKER_BLOOD_SHADOW_SCALE:
        d = LICKER_SHADOW_MAX_HEIGHT - (actor->floor_y - s2->world_y);
        if (d < 0) {
            d = 0;
        }
        s0->scale_x = (actor->shadow_base_x * d) / LICKER_SHADOW_MAX_HEIGHT;
        s0->scale_z = (actor->shadow_base_z * d) / LICKER_SHADOW_MAX_HEIGHT;
        break;
    case LICKER_BLOOD_POOL_INIT:
        F5_PTR_SET(s0->anchor_mtx, void, &s2[2].world_x);
        actor->blood_grow_timer = 0;
        actor->flags |= LICKER_BE_FLG_BLOOD_POOL;
        actor->blood_pool_state++;
    case LICKER_BLOOD_POOL_GROW:
        if (actor->blood_grow_timer < LICKER_BLOOD_GROW_MAX_TICKS) {
            actor->blood_grow_timer++;
            if (actor->blood_grow_timer < LICKER_BLOOD_FADE_IN_TICKS) {
                s0->tint_r = (u32)(((LickerBloodColorState *)g_game_state)->r * (actor->blood_grow_timer + 1)) >> 4;
                s0->tint_g = (u32)(((LickerBloodColorState *)g_game_state)->g * (actor->blood_grow_timer + 1)) >> 4;
                s0->tint_b = (u32)(((LickerBloodColorState *)g_game_state)->b * (actor->blood_grow_timer + 1)) >> 4;
            }
            s0->scale_x += 4;
            s0->scale_z += 4;
        }
        break;
    }
    if (actor->hp > 0 && !(actor_rand_u8() & BIT_MASK_5)) {
        esp_spawn_basic(LICKER_ESP_DROOL_DROP, 0, s2[9].world_mtx, &sv);
    }
}

s32 *licker_lab_sense_target_floor(LickerSenseActor *actor) {
    if (((LickerFloorSenseState *)g_game_state)->player_hp < 0) {
        return NULL;
    }
    if (actor->state_main == RE2_ROUTINE_SPECIAL) {
        actor->alert_mode = 0;
        return NULL;
    }
    if (actor->licker_flags & 1) {
        return &g_player_actor;
    }
    if (actor->target_slot_idx < 2) {
        actor->alert_mode = 1;
        return F5_PTR_GET(((LickerFloorSenseState *)g_game_state)->target_actor_ptrs[actor->target_slot_idx], s32);
    }
    switch (em_util_classify_range_4(actor->target_dist, LICKER_SENSE_DIST_NEAR, LICKER_SENSE_DIST_FLOOR_MID, LICKER_SENSE_DIST_FLOOR_FAR)) {
    case LICKER_RANGE_NEAR:
        if (((LickerFloorSenseState *)g_game_state)->player_sound_flags & LICKER_PL_SND_MASK_ALL) {
            actor->alert_mode = 1;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_MID:
        if (((LickerNoiseFlagsState *)g_game_state)->player_noise_flags & LICKER_PL_NOISE_MASK_LOUD) {
            actor->alert_mode = 1;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_FAR:
    case LICKER_RANGE_VERY_FAR:
        if (((LickerNoiseFlagsState *)g_game_state)->player_noise_flags & LICKER_PL_NOISE_MASK_LOUD) {
            actor->alert_mode = 1;
            return &g_player_actor;
        }
        break;
    }
    return NULL;
}

s32 *licker_lab_sense_target_alert(LickerSenseActor *actor) {
    if (((LickerAlertSenseState *)g_game_state)->player_hp < 0) {
        return NULL;
    }
    if (actor->state_main == RE2_ROUTINE_SPECIAL) {
        actor->alert_mode = 0;
        return NULL;
    }
    if (actor->licker_flags & 1) {
        actor->alert_mode = 1;
        return &g_player_actor;
    }
    if (actor->target_slot_idx < 2) {
        actor->alert_mode = 2;
        return F5_PTR_GET(((LickerAlertSenseState *)g_game_state)->target_actor_ptrs[actor->target_slot_idx], s32);
    }
    switch (em_util_classify_range_4(actor->target_dist, LICKER_SENSE_DIST_NEAR, LICKER_SENSE_DIST_ALERT_MID, LICKER_SENSE_DIST_ALERT_FAR)) {
    case LICKER_RANGE_NEAR:
        if (((LickerAlertSenseState *)g_game_state)->player_state_b1 != 0) {
            actor->alert_mode = 2;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_MID:
        if (((LickerAlertSenseState *)g_game_state)->player_sound_flags & LICKER_PL_SND_MASK_ALL) {
            actor->alert_mode = 2;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_FAR:
    case LICKER_RANGE_VERY_FAR:
        if (((LickerNoiseFlagsState *)g_game_state)->player_noise_flags & LICKER_PL_NOISE_MASK_LOUD) {
            actor->alert_mode = 2;
            return &g_player_actor;
        }
        break;
    }
    return NULL;
}

void licker_lab_set_floor_hitboxes(LickerHitboxActor *actor) {
    actor->hitboxes[0].off_z = 0;
    actor->hitboxes[0].off_y = 0;
    actor->hitbox_count = 2;
    actor->hitboxes[0].off_x = LICKER_HB_BODY_OFF_X;
    actor->body_radius = LICKER_HB_FLOOR_RADIUS;
    actor->hitboxes[0].size_x = LICKER_HB_FLOOR_SIZE_XZ;
    actor->hitboxes[0].size_y = LICKER_HB_BODY_SIZE_Y;
    actor->hitboxes[0].size_z = LICKER_HB_FLOOR_SIZE_XZ;
    actor->hitboxes[0].half_z = LICKER_HB_FLOOR_HALF_XZ;
    actor->hitboxes[0].half_x = LICKER_HB_FLOOR_HALF_XZ;
    actor->hitboxes[1].off_x = LICKER_HB_TAIL_OFF_X;
    actor->hitboxes[1].off_z = LICKER_HB_TAIL_OFF_Z;
    actor->hitboxes[1].off_y = 0;
    actor->hitboxes[1].half_x = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[1].size_x = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[1].size_y = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[1].half_z = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[1].size_z = LICKER_HB_SMALL_EXTENT;
}

void licker_lab_set_wall_hitboxes(LickerHitboxActor *actor) {
    actor->hitbox_count = 3;
    actor->hitboxes[0].off_x = LICKER_HB_BODY_OFF_X;
    actor->hitboxes[0].off_y = 0;
    actor->hitboxes[0].off_z = LICKER_HB_WALL_OFF_Z;
    actor->body_radius = LICKER_HB_WALL_RADIUS;
    actor->hitboxes[0].half_x = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[0].size_x = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[0].size_y = LICKER_HB_BODY_SIZE_Y;
    actor->hitboxes[0].half_z = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[0].size_z = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[1].off_x = LICKER_HB_TAIL_OFF_X;
    actor->hitboxes[1].off_y = 0;
    actor->hitboxes[1].off_z = LICKER_HB_TAIL_OFF_Z;
    actor->hitboxes[1].half_x = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[1].size_x = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[1].size_y = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[1].half_z = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[1].size_z = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[2].off_x = LICKER_HB_WALL_HEAD_OFF_X;
    actor->hitboxes[2].off_y = 0;
    actor->hitboxes[2].off_z = LICKER_HB_WALL_HEAD_OFF_Z;
    actor->hitboxes[2].half_x = LICKER_HB_WALL_HEAD_EXTENT;
    actor->hitboxes[2].size_x = LICKER_HB_WALL_HEAD_EXTENT;
    actor->hitboxes[2].size_y = LICKER_HB_SMALL_EXTENT;
    actor->hitboxes[2].half_z = LICKER_HB_WALL_HEAD_EXTENT;
    actor->hitboxes[2].size_z = LICKER_HB_WALL_HEAD_EXTENT;
}

void licker_lab_sync_foot_anchor(EWork *actor, s32 leg_idx) {
    MATRIX world_mtx;
    LickerFootPart *p;
    void *m;

    m = &actor->m;
    p = F5_PTR_GET(actor->parts, LickerFootPart);
    gte_rot_matrix_yxz(actor->rot, m);
    gte_comp_matrix_asm(m, &p->local_mtx, &world_mtx);
    p = &p[leg_idx * 4 + LICKER_LEG_ANKLE_PART_BASE];
    gte_comp_matrix_asm(&world_mtx, &p[-2].local_mtx, &world_mtx);
    gte_comp_matrix_asm(&world_mtx, &p[-1].local_mtx, &world_mtx);
    gte_comp_matrix_asm(&world_mtx, &p[0].local_mtx, &world_mtx);
    actor->x -= world_mtx.t[0] - p->world_x;
    actor->z -= world_mtx.t[2] - p->world_z;
}

s32 licker_lab_spawn_damage_fx(LickerFxActor *actor, LickerDamageFxDesc *fx_desc, s32 use_alt_base) {
    s32 remaining;
    s32 base_idx;
    LickerBodyPart *parts;
    s32 rand_mask;
    LickerDamageFxEntry *fx_entry;
    u32 n3;

    remaining = fx_desc->count;
    parts = F5_PTR_GET(actor->parts, LickerBodyPart);
    n3 = fx_desc->rand_cnt;
    if (use_alt_base != 0) {
        base_idx = fx_desc->base_b;
    } else {
        base_idx = fx_desc->base_a;
    }
    if (remaining != 0) {
        rand_mask = n3 - 1;
        do {
            u8 idx;
            remaining -= 1;
            idx = actor_rand_u8() & rand_mask;
            fx_entry = &k_licker_lab_damage_fx_tbl[base_idx + idx];
            esp_spawn_basic((fx_desc->fx_id << 24) | (fx_desc->fx_sub << 16) | fx_desc->fx_param, 0, parts[fx_entry->part].world_mtx, fx_entry);
        } while (remaining != 0);
    }
    actor->spark_fx_step = 0;
    switch (actor->hit_weapon_id) {
    case WPN_KNIFE:
        break;
    case WPN_GRENADE_ACID:
        if (parts->tint.ch.r != LICKER_TINT_CHARRED) {
            licker_lab_tint_body_parts(actor, LICKER_BODY_PART_COUNT, LICKER_TINT_ACID, LICKER_TINT_ACID, LICKER_TINT_ACID);
        }
        break;
    case WPN_SPARK_SHOT:
        licker_lab_update_spark_fx(actor);
    case WPN_GRENADE_FLAME:
    case WPN_FLAMETHROWER:
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        licker_lab_tint_body_parts(actor, LICKER_BODY_PART_COUNT, LICKER_TINT_CHARRED, LICKER_TINT_CHARRED, LICKER_TINT_CHARRED);
        break;
    }
    if ((F5_PTR_ADDR(actor) << 1) & 1U) {
        actor->spark_fx_step = actor->flags_b1 + actor->flags_b2 + actor->flags_b3;
    }
}

void licker_lab_update_spark_fx(LickerFxActor *actor) {
    LickerBodyPart *parts;
    u16 flags;

    parts = F5_PTR_GET(actor->parts, LickerBodyPart);
    if (actor->spark_fx_step == 0) {
        F5_PTR_SET(g_licker_lab_spark_fx_cursor, LickerSparkFxEntry, k_licker_lab_spark_fx_tbl);
        F5_FPTR_SET(actor->spark_fx_cb, LickerFxCallback, licker_lab_update_spark_fx);
        actor->spark_fx_step += 1;
        return;
    }
    do {
        if (!(F5_PTR_GET(g_licker_lab_spark_fx_cursor, LickerSparkFxEntry)->flags & 2)) {
            void *mtx = parts[F5_PTR_GET(g_licker_lab_spark_fx_cursor, LickerSparkFxEntry)->part_idx].world_mtx;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + LICKER_ESP_SPARK_BASE) | LICKER_ESP_SPARK_BANK, 0, mtx, F5_PTR_GET(g_licker_lab_spark_fx_cursor, LickerSparkFxEntry));
        }
        flags = F5_PTR_GET(g_licker_lab_spark_fx_cursor, LickerSparkFxEntry)->flags;
        F5_PTR_ADD(g_licker_lab_spark_fx_cursor, LickerSparkFxEntry, 1);
    } while (flags & 1);
    if (actor->spark_fx_step == LICKER_SPARK_FX_MAX_STEPS) {
        F5_FPTR_SET(actor->spark_fx_cb, LickerFxCallback, NULL);
    }
    actor->spark_fx_step += 1;
}

enum LickerAimHeightZone {
    LICKER_AIM_ZONE_HIGH_ONLY      = 0,
    LICKER_AIM_ZONE_HIGH_MID       = 1,
    LICKER_AIM_ZONE_MID_ONLY       = 2,
    LICKER_AIM_ZONE_MID_LOW        = 3,
    LICKER_AIM_ZONE_LOW_OR_SHOTGUN = 4,
    LICKER_AIM_ZONE_NONE           = 5
};

void licker_lab_set_height_aim_flags(s32 *flags_ptr, u32 aim_zone) {
    switch (aim_zone) {
    case LICKER_AIM_ZONE_HIGH_ONLY:
        *flags_ptr = (*flags_ptr & LICKER_AIM_ZONE_CLEAR_MASK) | LICKER_AIM_BIT_HIGH;
        break;
    case LICKER_AIM_ZONE_HIGH_MID:
        *flags_ptr = (*flags_ptr & LICKER_AIM_ZONE_CLEAR_MASK) | LICKER_AIM_BIT_HIGH_MID;
        break;
    case LICKER_AIM_ZONE_MID_ONLY:
        *flags_ptr = (*flags_ptr & LICKER_AIM_ZONE_CLEAR_MASK) | LICKER_AIM_BIT_MID;
        break;
    case LICKER_AIM_ZONE_MID_LOW:
        *flags_ptr = (*flags_ptr & LICKER_AIM_ZONE_CLEAR_MASK) | LICKER_AIM_BIT_MID_LOW;
        break;
    case LICKER_AIM_ZONE_LOW_OR_SHOTGUN:
        if ((u16)(((LickerWeaponGameState *)g_game_state)->player_weapon_id - WPN_SHOTGUN) < 2U) {
            *flags_ptr = (*flags_ptr & LICKER_AIM_ZONE_CLEAR_MASK) | LICKER_AIM_BIT_MID_LOW;
        } else {
            *flags_ptr = (*flags_ptr & LICKER_AIM_ZONE_CLEAR_MASK) | LICKER_AIM_BIT_LOW;
        }
        break;
    case LICKER_AIM_ZONE_NONE:
        *flags_ptr &= LICKER_AIM_ZONE_CLEAR_MASK;
        break;
    }
}

void licker_lab_tint_body_parts(LickerFxActor *actor, u32 part_count, s32 red, s32 green, s32 blue) {
    u32 i;
    LickerBodyPart *base = F5_PTR_GET(actor->parts, LickerBodyPart);

    for (i = 0; i < part_count; i++) {
        LickerBodyPart *part = &base[i];
        part->tint.rgb_word = (part->tint.rgb_word & LICKER_TINT_ALPHA_MASK) | ((blue << 16) | (green << 8) | red);
    }
}

s32 licker_lab_avoid_wall_obstacle(LickerWallAvoidActor *actor, s16 turn_step, s32 reverse_dir) {
    SVec8 vec = k_licker_lab_wall_avoid_vec;
    Vec3 pos;
    void *hit;

    camutil_rotate_vec_y_mtx(actor->rot_y, F5_PTR(void, actor->surface_mtx), &vec, &vec);
    pos.x = actor->pos.x + vec.x;
    pos.z = actor->pos.z + vec.z;
    sca_check_actor_collision(&pos, LICKER_WALL_AVOID_RADIUS, 1 << actor->floor_idx, LICKER_COL_MASK_FLOOR_OBST);
    hit = F5_PTR_GET(((LickerWallAvoidGameState *)g_game_state)->last_hit_col, void);
    if (hit != NULL) {
        if (actor->wall_turn_dir == 0) {
            s32 ang = (((u16)sca_get_box_edge_dir(&actor->pos, hit) << 10) + ANGLE_180) & ANGLE_MASK;
            s32 diff = (actor->rot_y & ANGLE_MASK) - ang;
            s32 adiff = diff;
            if (diff < 0) {
                adiff = -diff;
            }
            if (adiff > ANGLE_180) {
                diff -= ANGLE_360;
            }
            if (diff != 0) {
                actor->wall_turn_dir = turn_step;
            } else {
                actor->wall_turn_dir = -turn_step;
            }
            if (reverse_dir != 0) {
                actor->wall_turn_dir = -actor->wall_turn_dir;
            }
        }
        actor->rot_y += (s8)actor->wall_turn_dir;
        return 1;
    }
    actor->wall_turn_dir = 0;
    return 0;
}

void licker_lab_disable_part_hitboxes(LickerFxActor *actor) {
    LickerBodyPart *part;
    u32 i;

    i = 0;
    part = F5_PTR_GET(actor->parts, LickerBodyPart);
    do {
        i += 1;
        part->flags |= LICKER_PART_FLG_NO_HITBOX;
        part += 1;
    } while (i < LICKER_BODY_PART_COUNT_U);
}

void licker_lab_unused_stub(void) {

}
