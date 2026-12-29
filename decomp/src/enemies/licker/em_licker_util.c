/* enemies/licker/em_licker_util.c (19 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_enums.h"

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
    ScaData *wall_sca_box;
} Work14;
typedef struct {
    s16 val;
    s16 pad;
} Val4;
typedef struct {
    s32 flags;
    u8 pad04[0x11C];
    Val4 *morph_weights;
    u8 pad124[0x54];
} Part;
typedef struct {
    u8 pad00[0x234];
    Part *parts;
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
    s32 *partner_actors[2];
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
    void *partner_actors[2];
} GameStateAlertSense;
typedef struct {
    s16 m[3][3];
    s16 pad;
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
    LickerBonePart *parts;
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
    void *follow_pos;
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
    LickerShadowSlot *shadow_slot;
    u8 pad20C[0x28];
    LickerBloodPart *parts;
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
    LickerFxPart *parts;
    u8 pad238[0x93];
    u8 hit_weapon_id;
    u8 pad2CC[3];
    union {
        s8 s;
        u8 u;
    } spark_fx_step;
    u8 pad2D0[8];
    LickerSparkCb spark_fx_cb;
};
typedef struct {
    u8 pad0[0x60];
    u32 tint_rgba;
    u8 pad1[0x178 - 0x64];
} LickerBodyPart;
typedef struct {
    u8 pad00[0x234];
    LickerBodyPart *parts;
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
extern ScaData *g_sca_hit_list[];
extern s32 g_licker_active_tongue_id;
extern s32 g_player_actor;
extern LickerDamageFxEntry k_licker_damage_fx_tbl[];
extern LickerSparkFxEntry k_licker_spark_fx_tbl[];
extern LickerSparkFxEntry *g_licker_spark_fx_cursor;
extern LickerAvoidSVec k_licker_wall_avoid_vec;
extern u8 g_game_state[];

extern s16 sca_query_floor_ceil_y(VECTOR *, s32, s32, s32);
extern void sca_check_actor_collision(void *, s32, s32, s32);
extern s32 sca_get_box_edge_dir(void *, void *);
extern void camutil_rotate_vec_y_mtx(s16, s32, void *, void *);
extern u32 em_util_classify_range_4(s32, s32, s32, s32);
extern s32 sca_get_dominant_axis(s32);
extern s32 sca_get_box_hit_face(void *, s32, s32, s32);
extern void sca_clamp_pos_to_box_surface(void *, s32, s32, Vec3Split *);
extern void camutil_rotate_vec_y(s16, SVECTOR *, SVECTOR *);
extern s32 em_util_move_toward_xz();
extern s32 em_util_approach_s32();
extern void em_util_turn_surface_to_yaw();
extern s32 sca_get_dominant_face(s32);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern s32 sca_get_box_side_coord(u32, ScaData *);
extern void morph_anim_eval_part_and_bones(LickerTongueWork *, Part *);
extern s32 actor_rand_u8(void);
extern s32 esp_spawn_basic();
extern s32 re2_memset();
extern void gte_rot_matrix_yxz(s16 *, MATRIX *);
extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);
void licker_update_spark_fx(LickerFxWork *arg0);
void licker_tint_body_parts(LickerTintWork *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4);

extern union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } s;
} g_sca_query_floor_y;

s32 licker_probe_surface_ahead(Work *arg0, void *arg1) {
    VECTOR pos;
    SVECTOR sv;
    s16 y;

    camutil_rotate_vec_y_mtx(arg0->yaw, arg0->local_rot_mtx, arg1, &sv);
    pos.vx = arg0->pos_x + sv.vx;
    pos.vy = arg0->pos_y + sv.vy;
    pos.vz = arg0->pos_z + sv.vz;
    if (sca_get_dominant_axis(arg0->local_rot_mtx) == 0) {
        sca_check_actor_collision(&pos, 0xA, 1 << arg0->floor_level, 0x200);
        return ((GState *)g_game_state)->sca_hit_box != 0;
    }
    ((GState *)g_game_state)->sca_hit_box = 0;
    y = sca_query_floor_ceil_y(&pos, 0, 0x600, 0);
    if (g_sca_query_hit_flags != 0) {
        y = g_sca_query_ceil_y_s16;
    }
    if (y < pos.vy) {
        arg0->climb_target_y = y;
        return 1;
    }
    if (g_sca_query_slope_floor_y > g_sca_query_floor_y.l) {
        g_sca_query_floor_y.l = g_sca_query_slope_floor_y;
    }
    if (pos.vy < g_sca_query_floor_y.l) {
        arg0->climb_target_y = g_sca_query_floor_y.s.lo;
        return 1;
    }
    return 0;
}

void licker_calc_climb_target(LickerClimbWork *arg0) {
    SVECTOR sv = k_licker_climb_probe_vec;
    Vec3Split pos;
    s8 dir;

    if (((GState *)g_game_state)->sca_hit_box != 0) {
        arg0->wall_sca_box = ((GState *)g_game_state)->sca_hit_box;
        pos.vx.l = arg0->x.l;
        pos.vy.l = arg0->y;
        pos.vz.l = arg0->z.l;
        sca_clamp_pos_to_box_surface(&arg0->x.l, arg0->wall_sca_box, arg0->local_rot_mtx, &pos);
        dir = sca_get_box_hit_face(&arg0->x.l, arg0->wall_sca_box, arg0->local_rot_mtx, 0);
        camutil_rotate_vec_y(dir << 10, &sv, &sv);
        arg0->climb_target_x = pos.vx.s.lo + sv.vx;
        arg0->climb_target_z = pos.vz.s.lo + sv.vz;
        arg0->combat_flags = (arg0->combat_flags & ~0x10) | 0x20;
    } else {
        arg0->climb_target_x = arg0->x.s.lo;
        arg0->climb_target_z = arg0->z.s.lo;
        switch (sca_get_dominant_axis(arg0->local_rot_mtx)) {
        case LICKER_CLIMB_AXIS_Y:
            if (arg0->y < arg0->climb_target_y) {
                dir = 1;
                arg0->climb_target_y -= 2200;
            } else {
                dir = 3;
                arg0->climb_target_y += 2200;
            }
            break;
        case LICKER_CLIMB_AXIS_Z:
            if (arg0->y < arg0->climb_target_y) {
                dir = 2;
                arg0->climb_target_y -= 2200;
            } else {
                dir = 0;
                arg0->climb_target_y += 2200;
            }
            break;
        }
        arg0->combat_flags = (arg0->combat_flags & ~0x20) | 0x10;
    }
    arg0->climb_face_dir = dir ^ 2;
    arg0->flags |= 8;
}

void licker_step_toward_climb_anchor(LickerClimbAnchorWork *arg0) {
    s32 sp10[3];

    sp10[0] = (s32) arg0->climb_target_x;
    sp10[2] = (s32) arg0->climb_target_z;
    if (!(arg0->combat_flags & 0x10) && (em_util_move_toward_xz(&arg0->pos_x, sp10, 0x30) != 0)) {
        arg0->combat_flags |= 0x10;
    }
    if (!(arg0->combat_flags & 0x20) && (em_util_approach_s32(&arg0->pos_y, arg0->climb_target_y, 0x30) != 0)) {
        arg0->combat_flags |= 0x10;
    }
    em_util_turn_surface_to_yaw(arg0, arg0->climb_face_dir << 0xA, 0x20);
}

void licker_snap_to_climb_surface(LickerSnapWork *arg0) {
    SVec8 vec = k_licker_snap_surface_vec;
    s32 idx;

    camutil_rotate_vec_y_mtx(arg0->yaw, arg0->local_rot_mtx, &vec, &vec);
    arg0->pos_x = arg0->climb_target_x + vec.x;
    arg0->pos_y += vec.y;
    arg0->pos_z = arg0->climb_target_z + vec.z;
    idx = sca_get_dominant_face(arg0->local_rot_mtx);
    g_licker_surface_rot_delta.x = k_licker_climb_rot_tbl[idx][arg0->climb_face_dir].x;
    g_licker_surface_rot_delta.y = k_licker_climb_rot_tbl[idx][arg0->climb_face_dir].y;
    g_licker_surface_rot_delta.z = k_licker_climb_rot_tbl[idx][arg0->climb_face_dir].z;
    arg0->flags &= ~8;
}

u32 licker_check_wall_edge(Work14 *arg0, void *arg1) {
    SVEC sv;
    VEC v;
    ScaData **p;
    u32 ret;
    s32 floor;
    s32 dir;

    camutil_rotate_vec_y_mtx(arg0->cdir_y, arg0->local_rot_mtx, arg1, &sv);
    arg0->wall_dst_dir = ((actor_atan2_xz(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00) >> 10;
    v.vx = sv.vx + arg0->x;
    v.vy = sv.vy;
    v.vz = sv.vz + arg0->z;
    ret = 0x80000000;
    floor = 1 << (arg0->y / -1800);
    sca_check_actor_collision(&v, 10, floor, 0x200);
    p = g_sca_hit_list;
    if (*p == 0) {
        return 0x40000000;
    }
    sca_check_actor_collision(&v, 10, floor, 0x600);
    do {
        if ((*p)->attr & 0x200) {
            dir = sca_get_box_edge_dir(&v, *p);
            if (*p != arg0->wall_sca_box) {
                arg0->wall_sca_box = *p;
                if ((dir ^ arg0->wall_src_dir) & 1) {
                    arg0->wall_sca_box = *p;
                    return dir & 0xFF;
                }
            } else {
                if (arg0->wall_src_dir & 1) {
                    arg0->z = sca_get_box_side_coord(arg0->wall_src_dir, *p++);
                } else {
                    arg0->x = sca_get_box_side_coord(arg0->wall_src_dir, *p++);
                }
                continue;
            }
        } else {
            ret |= 0x20000000;
        }
        p++;
    } while (*p != 0);
    return ret;
}

s32 licker_update_tongue_parts(LickerTongueWork *arg0) {
    Part *p = &arg0->parts[22];

    switch (arg0->tongue_state) {
    case LICKER_TONGUE_IDLE:
        break;
    case LICKER_TONGUE_START:
        arg0->tongue_step = 0;
        arg0->tongue_state++;
    case LICKER_TONGUE_DELAY:
        if (++arg0->tongue_step == 0x11) {
            arg0->tongue_state++;
        }
        break;
    case LICKER_TONGUE_EXTEND_BASE:
        p->flags = 1;
        p->morph_weights[3].val += 0x800;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->morph_weights[3].val >= 0x1000) {
            arg0->tongue_state++;
        }
        break;
    case LICKER_TONGUE_EXTEND_MID:
        p->morph_weights[4].val += 0x400;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->morph_weights[4].val >= 0x1000) {
            arg0->tongue_step = 4;
            arg0->tongue_state++;
        }
        break;
    case LICKER_TONGUE_EXTEND_CHAIN:
        p->morph_weights[arg0->tongue_step + 1].val += 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->morph_weights[arg0->tongue_step + 1].val >= 0x1000) {
            if (++arg0->tongue_step == 0xB) {
                arg0->tongue_state++;
                p->morph_weights[3].val = 0;
                p->morph_weights[4].val = 0;
                p->morph_weights[5].val = 0;
                p->morph_weights[6].val = 0;
                p->morph_weights[7].val = 0;
                p->morph_weights[8].val = 0;
                p->morph_weights[9].val = 0;
                p->morph_weights[10].val = 0;
            }
        }
        break;
    case LICKER_TONGUE_RETRACT:
        p->morph_weights[11].val -= 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
        if (p->morph_weights[11].val <= 0) {
            arg0->tongue_state = 0;
            g_licker_active_tongue_id = 0;
            p->flags = 0;
        }
        break;
    }
    return 0;
}

void licker_update_shadow_and_blood(LickerBloodWork *arg0) {
    LickerFxVec sp10;
    s32 a1;
    LickerShadowSlot *s0;
    LickerBloodPart *s2;

    s0 = arg0->shadow_slot;
    s2 = arg0->parts;
    re2_memset(&sp10, 0, 8);
    switch (arg0->blood_pool_state) {
    case LICKER_BLOOD_SHADOW_SCALE:
        a1 = 0x2328 - (arg0->floor_y - s2->world_y);
        if (a1 < 0) {
            a1 = 0;
        }
        s0->radius_x = (arg0->shadow_base_rx * a1) / 9000;
        s0->radius_z = (arg0->shadow_base_rz * a1) / 9000;
        break;
    case LICKER_BLOOD_POOL_INIT:
        s0->follow_pos = &s2[2].world_x;
        arg0->blood_pool_timer = 0;
        arg0->flags |= 0xA;
        arg0->blood_pool_state += 1;
    case LICKER_BLOOD_POOL_GROW:
        if (arg0->blood_pool_timer < 0x70) {
            arg0->blood_pool_timer += 1;
            if (arg0->blood_pool_timer < 0x10) {
                s0->color_r = (u32)(((GameStateBloodColor *)g_game_state)->r * (arg0->blood_pool_timer + 1)) >> 4;
                s0->color_g = (u32)(((GameStateBloodColor *)g_game_state)->g * (arg0->blood_pool_timer + 1)) >> 4;
                s0->color_b = (u32)(((GameStateBloodColor *)g_game_state)->b * (arg0->blood_pool_timer + 1)) >> 4;
            }
            s0->radius_x += 4;
            s0->radius_z += 4;
        }
        break;
    }
    if (arg0->hp > 0 && !(actor_rand_u8() & 0x1F)) {
        esp_spawn_basic(0x150800, 0, s2[9].world_mtx, &sp10);
    }
}

s32 *licker_sense_target_floor(LickerAlertWork *arg0) {
    if (((GameStateFloorSense *)g_game_state)->player_hp < 0) {
        return NULL;
    }
    if (arg0->main_state == 7) {
        arg0->alert_level = 0;
        return NULL;
    }
    if (arg0->combat_flags & 1) {
        return &g_player_actor;
    }
    if (arg0->target_slot < 2) {
        arg0->alert_level = 1;
        return ((GameStateFloorSense *)g_game_state)->partner_actors[arg0->target_slot];
    }
    switch (em_util_classify_range_4(arg0->target_dist, 0xBB8, 0x2328, 0x238C)) {
    case LICKER_RANGE_CLOSE:
        if (((GameStateFloorSense *)g_game_state)->noise_flags & 0x17) {
            arg0->alert_level = 1;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_NEAR:
        if (((GameStateNoiseLo *)g_game_state)->weapon_fire_flags & 5) {
            arg0->alert_level = 1;
            return &g_player_actor;
        }
        break;
    case LICKER_RANGE_MID:
    case LICKER_RANGE_FAR:
        if (((GameStateNoiseLo *)g_game_state)->weapon_fire_flags & 5) {
            arg0->alert_level = 1;
            return &g_player_actor;
        }
        break;
    }
    return NULL;
}

void *licker_sense_target_alert(LickerAlertWork *arg0) {
    u32 cond;

    if (((GameStateAlertSense *)g_game_state)->player_hp >= 0) {
        if (arg0->main_state == 7) {
            arg0->alert_level = 0;
            return NULL;
        }
        if (arg0->combat_flags & 1) {
            arg0->alert_level = 1;
            return &g_player_actor;
        }
        if (arg0->target_slot < 2) {
            arg0->alert_level = 2;
            return ((GameStateAlertSense *)g_game_state)->partner_actors[arg0->target_slot];
        }
        switch (em_util_classify_range_4(arg0->target_dist, 3000, 5000, 7000)) {
        case LICKER_RANGE_CLOSE:
            cond = ((GameStateAlertSense *)g_game_state)->footstep_flag;
            break;
        case LICKER_RANGE_NEAR:
            cond = ((GameStateAlertSense *)g_game_state)->noise_flags.w & 0x17;
            break;
        case LICKER_RANGE_MID:
        case LICKER_RANGE_FAR:
            cond = ((GameStateAlertSense *)g_game_state)->noise_flags.h.lo & 5;
            break;
        default:
            return NULL;
        }
        if (cond != 0) {
            arg0->alert_level = 2;
            return &g_player_actor;
        }
    }
    return NULL;
}

void licker_set_floor_hitboxes(LickerHitboxWork *arg0) {
    arg0->col_cyl_count = 2;
    arg0->col_cyl[0].off_x = 0x2A0;
    arg0->col_radius = 0x2BC;
    arg0->col_cyl[0].off_y = 0;
    arg0->col_cyl[0].off_z = 0;
    arg0->col_cyl[0].width_x = 0x250;
    arg0->col_cyl[0].height = 0x258;
    arg0->col_cyl[0].radius_z = 0x3E8;
    arg0->col_cyl[0].radius_x = 0x3E8;
    arg0->col_cyl[0].width_z = 0x250;
    arg0->col_cyl[1].off_x = -0x60;
    arg0->col_cyl[1].off_y = -0x180;
    arg0->col_cyl[1].off_z = 0;
    arg0->col_cyl[1].radius_x = 0x180;
    arg0->col_cyl[1].width_x = 0x180;
    arg0->col_cyl[1].height = 0x180;
    arg0->col_cyl[1].radius_z = 0x180;
    arg0->col_cyl[1].width_z = 0x180;
}

void licker_set_wall_hitboxes(LickerHitboxWork *arg0) {
    arg0->col_cyl_count = 3;
    arg0->col_cyl[0].off_x = 0x2A0;
    arg0->col_cyl[0].off_y = -0xC8;
    arg0->col_radius = 0x1E4;
    arg0->col_cyl[0].off_z = 0;
    arg0->col_cyl[0].radius_x = 0x180;
    arg0->col_cyl[0].width_x = 0x180;
    arg0->col_cyl[0].radius_z = 0x180;
    arg0->col_cyl[0].width_z = 0x180;
    arg0->col_cyl[0].height = 0x258;
    arg0->col_cyl[1].off_x = -0x60;
    arg0->col_cyl[1].off_y = -0x180;
    arg0->col_cyl[1].off_z = 0;
    arg0->col_cyl[1].radius_x = 0x180;
    arg0->col_cyl[1].width_x = 0x180;
    arg0->col_cyl[1].height = 0x180;
    arg0->col_cyl[1].radius_z = 0x180;
    arg0->col_cyl[1].width_z = 0x180;
    arg0->col_cyl[2].off_x = 0x400;
    arg0->col_cyl[2].off_y = 0x70;
    arg0->col_cyl[2].off_z = 0;
    arg0->col_cyl[2].radius_x = 0x380;
    arg0->col_cyl[2].width_x = 0x380;
    arg0->col_cyl[2].height = 0x180;
    arg0->col_cyl[2].radius_z = 0x380;
    arg0->col_cyl[2].width_z = 0x380;
}

void licker_sync_foot_anchor(LickerFootWork *arg0, s32 arg1) {
    MATRIX m;
    LickerBonePart *p;

    p = arg0->parts;
    gte_rot_matrix_yxz(arg0->rot, &arg0->world_mtx);
    gte_comp_matrix_asm(&arg0->world_mtx, &p->local_mtx, &m);
    p += arg1 * 4 + 16;
    gte_comp_matrix_asm(&m, &p[-2].local_mtx, &m);
    gte_comp_matrix_asm(&m, &p[-1].local_mtx, &m);
    gte_comp_matrix_asm(&m, &p[0].local_mtx, &m);
    arg0->world_mtx.t[0] -= m.t[0] - p->world_x;
    arg0->world_mtx.t[2] -= m.t[2] - p->world_z;
}

s32 licker_spawn_damage_fx(LickerFxWork *arg0, LickerDamageFxDesc *arg1, s32 arg2) {
    LickerFxPart *temp_s4;
    s32 var_s0;
    s32 var_s2;
    s32 temp_s5;
    LickerDamageFxEntry *temp_a3;

    var_s0 = arg1->b0;
    temp_s4 = arg0->parts;
    temp_s5 = arg1->b3;
    if (arg2 != 0) {
        var_s2 = arg1->b2;
    } else {
        var_s2 = arg1->b1;
    }
    if (var_s0 != 0) {
        do {
            u8 idx;
            var_s0 -= 1;
            idx = actor_rand_u8() & (temp_s5 - 1);
            temp_a3 = &k_licker_damage_fx_tbl[var_s2 + idx];
            esp_spawn_basic((arg1->b4 << 0x18) | (arg1->b5 << 0x10) | arg1->h6, 0, temp_s4[temp_a3->h6].world_mtx, temp_a3);
        } while (var_s0 != 0);
    }
    arg0->spark_fx_step.s = 0;
    switch (arg0->hit_weapon_id) {
    case WPN_KNIFE:
        break;
    case WPN_GRENADE_ACID:
        if (temp_s4->tint.ch.r == 0x48) {
            break;
        }
        licker_tint_body_parts((LickerTintWork *)arg0, 0x16, 0x58, 0x58, 0x58);
        break;
    case WPN_SPARK_SHOT:
        licker_update_spark_fx(arg0);
        licker_tint_body_parts((LickerTintWork *)arg0, 0x16, 0x48, 0x48, 0x48);
        break;
    case WPN_GRENADE_FLAME:
    case WPN_FLAMETHROWER:
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        licker_tint_body_parts((LickerTintWork *)arg0, 0x16, 0x48, 0x48, 0x48);
        break;
    }
}

void licker_update_spark_fx(LickerFxWork *arg0) {
    void *temp_s0;
    LickerFxPart *temp_s3;

    temp_s3 = arg0->parts;
    if (arg0->spark_fx_step.u == 0) {
        g_licker_spark_fx_cursor = k_licker_spark_fx_tbl;
        arg0->spark_fx_cb = licker_update_spark_fx;
        arg0->spark_fx_step.u = (u8) (arg0->spark_fx_step.u + 1);
        return;
    }
    do {
        if (!(g_licker_spark_fx_cursor->flags & 2)) {
            temp_s0 = temp_s3[g_licker_spark_fx_cursor->part_idx].world_mtx;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x1000) | 0x06000000, 0, temp_s0, g_licker_spark_fx_cursor);
        }
    } while ((g_licker_spark_fx_cursor++)->flags & 1);
    if (arg0->spark_fx_step.u == 0x10) {
        arg0->spark_fx_cb = NULL;
    }
    arg0->spark_fx_step.u = (u8) (arg0->spark_fx_step.u + 1);
}

void licker_set_height_aim_flags(u32 *arg0, s32 arg1) {
    switch (arg1) {
    case LICKER_AIM_HIGH:
        *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x10000000U;
        break;
    case LICKER_AIM_HIGH_MID:
        *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x18000000U;
        break;
    case LICKER_AIM_MID:
        *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x08000000U;
        break;
    case LICKER_AIM_MID_LOW:
        *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x0C000000U;
        break;
    case LICKER_AIM_LOW:
        if (((GameStateAimHeight *)g_game_state)->player_weapon_id == 7 || ((GameStateAimHeight *)g_game_state)->player_weapon_id == 8) {
            *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x0C000000U;
        } else {
            *arg0 = (*arg0 & 0xE3FFFFFFU) | 0x04000000U;
        }
        break;
    case LICKER_AIM_NONE:
        *arg0 &= 0xE3FFFFFFU;
        break;
    }
}

void licker_tint_body_parts(LickerTintWork *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u32 i;
    LickerBodyPart *p = arg0->parts;
    for (i = 0; i < arg1; i++) {
        p[i].tint_rgba = (p[i].tint_rgba & 0xFF000000) | ((arg4 << 16) | (arg3 << 8) | arg2);
    }
}

s32 licker_avoid_wall_obstacle(LickerWallAvoidWork *arg0, s16 arg1, s32 arg2) {
    LickerAvoidSVec sv = k_licker_wall_avoid_vec;
    LickerAvoidVec pos;
    s32 diff;
    s32 abs_diff;

    camutil_rotate_vec_y_mtx(arg0->yaw, arg0->local_rot_mtx, &sv, &sv);
    pos.x = arg0->pos_x + sv.x;
    pos.z = arg0->pos_z + sv.z;
    sca_check_actor_collision(&pos, 0x190, 1 << arg0->floor_level, 0x400);
    if (((GameStateAvoidSense *)g_game_state)->sca_hit_box != 0) {
        if (arg0->avoid_turn_dir == 0) {
            s32 ang = ((((u16)sca_get_box_edge_dir(&arg0->pos_x, (void *)((GameStateAvoidSense *)g_game_state)->sca_hit_box)) << 10) + 0x800) & 0xFFF;
            diff = (arg0->yaw & 0xFFF) - ang;
            abs_diff = diff < 0 ? -diff : diff;
            if (abs_diff > 0x800) {
                diff -= 0x1000;
            }
            if (diff != 0) {
                arg0->avoid_turn_dir = arg1;
            } else {
                arg0->avoid_turn_dir = -arg1;
            }
            if (arg2 != 0) {
                arg0->avoid_turn_dir = -(s32)arg0->avoid_turn_dir;
            }
        }
        arg0->yaw += (s8)arg0->avoid_turn_dir;
        return 1;
    }
    arg0->avoid_turn_dir = 0;
    return 0;
}

void licker_disable_part_hitboxes(LickerFxWork *arg0) {
    LickerFxPart *var_v1;
    u32 var_a1;

    var_a1 = 0;
    var_v1 = arg0->parts;
    do {
        var_a1 += 1;
        var_v1->flags |= 0x8000;
        var_v1++;
    } while (var_a1 < 0x16U);
}

void licker_unused_stub(void) {

}
