/* game/world/em_ai_util.c (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

#define EM_ANIM_BLEND_ONE_U 0x1000U
#define EM_ANIM_FLAGS_SHIFT 16

enum ScaDominantFace {
    SCA_FACE_FLOOR_POS_Y = 0,
    SCA_FACE_CEIL_NEG_Y  = 1,
    SCA_FACE_WALL_POS_X  = 2,
    SCA_FACE_WALL_NEG_X  = 3,
    SCA_FACE_WALL_POS_Z  = 4,
    SCA_FACE_WALL_NEG_Z  = 5
};

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VECTOR;
typedef struct {
    u16 rx;
    u16 ry;
    u16 rz;
} EmEulerU16;
typedef RE2_PTR_CELL(Re2Actor) EmActorPtrCell;
typedef struct {
    Re2Split32 pos_x;
    Re2Split32 pos_y;
    Re2Split32 pos_z;
} EmTargetPosLo;

extern Re2GameState g_game_state;
extern RE2_PTR_CELL(Re2Actor) g_actor_ptr_list[];
extern Re2SVec k_em_util_forward_vec;

extern void camutil_rotate_vec_y(s16, SVECTOR *, SVECTOR *);
extern void camutil_rotate_vec_y_mtx(s32, void *, void *, void *);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern s32 skelanim_step_mtx_keyframe(void *, void *, void *, u32);
extern void actor_apply_surface_vel(void *, s32, s32);
extern void gte_rot_matrix_yxz(void *, void *);
extern u32 sca_get_dominant_face(void *);

s32 em_util_move_toward_xz(VECTOR *pos, VECTOR *target, s16 step) {
    SVECTOR sv;
    u32 mask;

    sv.vx = step;
    sv.vz = 0;
    sv.vy = 0;
    mask = ((pos->x - target->x) & S32_SIGN_BIT_U) | (((u32)((pos->z - target->z) & S32_SIGN_BIT_U)) >> 1);
    camutil_rotate_vec_y(actor_atan2_xz((s16)pos->x, (s16)pos->z, (s16)target->x, (s16)target->z), &sv, &sv);
    pos->x += sv.vx;
    pos->z += sv.vz;
    if ((mask ^ ((pos->x - target->x) & S32_SIGN_BIT_U)) != (((u32)((pos->z - target->z) & S32_SIGN_BIT_U)) >> 1)) {
        pos->x = target->x;
        pos->z = target->z;
        return 1;
    }
    return 0;
}

s32 em_util_approach_s32(s32 *val, s32 target, s16 step) {
    s32 orig_sign;

    orig_sign = (*val - target) & S32_SIGN_BIT;
    if (orig_sign != 0) {
        *val += step;
    } else {
        *val -= step;
    }
    if (orig_sign != ((*val - target) & S32_SIGN_BIT)) {
        *val = target;
        return 1;
    }
    return 0;
}

s32 em_util_step_anim_primary(Re2Actor *actor, s32 anim_idx, s32 blend_frames, s32 flags) {
    if (actor->anim_state.bytes.routine_0 != anim_idx) {
        actor->anim_state.bytes.routine_0 = (u8) anim_idx;
        actor->anim_state.sbytes.routine_1 = 0;
        actor->anim_state.sbytes.routine_2 = (s8) blend_frames;
    }
    return skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->anim_chunk_ptr), RE2_PTR(void, actor->anim_delta_ptr), (EM_ANIM_BLEND_ONE_U / (u32) (blend_frames + 1)) | (flags << EM_ANIM_FLAGS_SHIFT)) != 0;
}

s32 em_util_step_anim_secondary(Re2Actor *actor, s32 anim_idx, s32 blend_frames, s32 flags) {
    if (actor->anim_state.bytes.routine_0 != anim_idx) {
        actor->anim_state.bytes.routine_0 = (u8) anim_idx;
        actor->anim_state.sbytes.routine_1 = 0;
        actor->anim_state.sbytes.routine_2 = (s8) blend_frames;
    }
    return skelanim_step_mtx_keyframe(actor, RE2_PTR(void, actor->anim_chunk_ptr), RE2_PTR(void, actor->anim_delta_ptr), (EM_ANIM_BLEND_ONE_U / (u32) (blend_frames + 1)) | (flags << EM_ANIM_FLAGS_SHIFT)) != 0;
}

void em_util_reset_anim_on_state(Re2Actor *actor, s32 target_state) {
    if ((actor->routine.s_word & RE2_BE4(~BYTE_MASK)) != (target_state & RE2_BE4(~BYTE_MASK))) {
        actor->anim_state.bytes.routine_0 = INVALID_IDX_U8;
    }
}

s32 em_util_step_anim_move_xz(Re2Actor *actor, s32 anim_idx, s32 blend_frames, s32 flags) {
    if (actor->anim_state.bytes.routine_0 != anim_idx) {
        actor->anim_state.bytes.routine_0 = anim_idx;
        actor->anim_state.sbytes.routine_1 = 0;
        actor->anim_state.sbytes.routine_2 = blend_frames;
    }
    actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_chunk_ptr), RE2_PTR(void, actor->anim_delta_ptr), 0);
    if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->anim_chunk_ptr), RE2_PTR(void, actor->anim_delta_ptr), (EM_ANIM_BLEND_ONE_U / (u32)(blend_frames + 1)) | (flags << EM_ANIM_FLAGS_SHIFT)) == 0) {
        actor_apply_local_vel_xz(actor, 0);
        return 0;
    }
    return 1;
}

s32 em_util_step_anim_move_surface(Re2Actor *actor, s32 anim_idx, s32 blend_frames, s32 flags) {
    if (actor->anim_state.bytes.routine_0 != anim_idx) {
        actor->anim_state.bytes.routine_0 = anim_idx;
        actor->anim_state.sbytes.routine_1 = 0;
        actor->anim_state.sbytes.routine_2 = blend_frames;
    }
    actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_chunk_ptr), RE2_PTR(void, actor->anim_delta_ptr), 0);
    if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, actor->anim_chunk_ptr), RE2_PTR(void, actor->anim_delta_ptr), (EM_ANIM_BLEND_ONE_U / (u32)(blend_frames + 1)) | (flags << EM_ANIM_FLAGS_SHIFT)) == 0) {
        actor_apply_surface_vel(actor, 0, 0);
        return 0;
    }
    return 1;
}

s32 em_util_step_anim_sec_move_xz(Re2Actor *actor, s32 anim_idx, s32 blend_frames, s32 flags) {
    if (actor->anim_state.bytes.routine_0 != anim_idx) {
        actor->anim_state.bytes.routine_0 = anim_idx;
        actor->anim_state.sbytes.routine_1 = 0;
        actor->anim_state.sbytes.routine_2 = blend_frames;
    }
    actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_chunk_ptr), RE2_PTR(void, actor->anim_delta_ptr), 0);
    if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, actor->anim_chunk_ptr), RE2_PTR(void, actor->anim_delta_ptr), (EM_ANIM_BLEND_ONE_U / (u32)(blend_frames + 1)) | (flags << EM_ANIM_FLAGS_SHIFT)) != 0) {
        return 1;
    }
    actor_apply_local_vel_xz(actor, 0);
    return 0;
}

void em_util_reset_local_rot_mtx(Re2Actor *actor) {
    actor->local_rot_x = 0;
    actor->local_rot_y = 0;
    actor->local_rot_z = 0;
    gte_rot_matrix_yxz(&actor->local_rot_x, actor->pad_1b8);
}

s32 em_util_classify_range_4(u32 value, u32 thresh0, u32 thresh1, u32 thresh2) {
    if (value < thresh0) {
        return 0;
    }
    if (value < thresh1) {
        return 1;
    }
    if (value < thresh2) {
        return 2;
    }
    return 3;
}

s32 em_util_find_active_by_type(Re2Actor *exclude_actor, RE2_PTR_CELL(Re2Actor) *out_list, s32 target_id, s32 max_count) {
    EmActorPtrCell *p;
    s32 count = 0;

    for (p = g_actor_ptr_list; p != RE2_PTR_GET(g_game_state.enemy_list_end, EmActorPtrCell); p++) {
        Re2Actor *e = RE2_PTR_GET(*p, Re2Actor);
        if ((e->be_flg & BE_FLAG_ALIVE) && e->id == target_id && e != exclude_actor) {
            count++;
            if (out_list != NULL && max_count != 0) {
                RE2_PTR_SET(*out_list, Re2Actor, e);
                out_list++;
                max_count--;
            }
        }
    }
    return count;
}

void em_util_turn_surface_to_pos(Re2Actor *actor, EmTargetPosLo *target_pos, s16 turn_step) {
    Re2SVec sv;
    s32 diff;
    s32 ang;

    sv = k_em_util_forward_vec;
    camutil_rotate_vec_y_mtx(actor->rot_y.s, RE2_PTR(void, actor->surface_mtx), &sv, &sv);
    switch (sca_get_dominant_face(RE2_PTR(void, actor->surface_mtx))) {
    case SCA_FACE_FLOOR_POS_Y:
        diff = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, target_pos->pos_x.s.lo, target_pos->pos_z.s.lo);
        diff -= actor_atan2_xz(0, 0, sv.vx, sv.vz);
        break;
    case SCA_FACE_CEIL_NEG_Y:
        diff = -actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, target_pos->pos_x.s.lo, target_pos->pos_z.s.lo);
        diff += actor_atan2_xz(0, 0, sv.vx, sv.vz);
        break;
    case SCA_FACE_WALL_POS_X:
        diff = actor_atan2_xz(actor->pos_z.s.lo, actor->pos_y.s.lo, target_pos->pos_z.s.lo, target_pos->pos_y.s.lo);
        diff -= actor_atan2_xz(0, 0, sv.vz, sv.vy);
        break;
    case SCA_FACE_WALL_NEG_X:
        diff = -actor_atan2_xz(actor->pos_z.s.lo, actor->pos_y.s.lo, target_pos->pos_z.s.lo, target_pos->pos_y.s.lo);
        diff += actor_atan2_xz(0, 0, sv.vz, sv.vy);
        break;
    case SCA_FACE_WALL_POS_Z:
        diff = actor_atan2_xz(actor->pos_y.s.lo, actor->pos_x.s.lo, target_pos->pos_y.s.lo, target_pos->pos_x.s.lo);
        diff -= actor_atan2_xz(0, 0, sv.vy, sv.vx);
        break;
    case SCA_FACE_WALL_NEG_Z:
        diff = -actor_atan2_xz(actor->pos_y.s.lo, actor->pos_x.s.lo, target_pos->pos_y.s.lo, target_pos->pos_x.s.lo);
        diff += actor_atan2_xz(0, 0, sv.vy, sv.vx);
        break;
    }
    ang = (diff + turn_step) & ANGLE_MASK;
    if (ang >= turn_step * 2) {
        if (ang < (ANGLE_180 + 1)) {
            actor->rot_y.s += turn_step;
        } else {
            actor->rot_y.s -= turn_step;
        }
    }
}

void em_util_turn_surface_to_yaw(Re2Actor *actor, s32 target_yaw, s16 turn_step) {
    Re2SVec vec;
    s32 diff;

    vec = k_em_util_forward_vec;
    camutil_rotate_vec_y_mtx(actor->rot_y.s, RE2_PTR(void, actor->surface_mtx), &vec, &vec);
    switch (sca_get_dominant_face(RE2_PTR(void, actor->surface_mtx))) {
    case SCA_FACE_FLOOR_POS_Y:
        target_yaw -= actor_atan2_xz(0, 0, vec.vx, vec.vz);
        break;
    case SCA_FACE_CEIL_NEG_Y:
        target_yaw = actor_atan2_xz(0, 0, vec.vx, vec.vz) - target_yaw;
        break;
    case SCA_FACE_WALL_POS_X:
        target_yaw -= actor_atan2_xz(0, 0, vec.vz, vec.vy);
        break;
    case SCA_FACE_WALL_NEG_X:
        target_yaw = actor_atan2_xz(0, 0, vec.vz, vec.vy) - target_yaw;
        break;
    case SCA_FACE_WALL_POS_Z:
        target_yaw -= actor_atan2_xz(0, 0, vec.vy, vec.vx);
        break;
    case SCA_FACE_WALL_NEG_Z:
        target_yaw = actor_atan2_xz(0, 0, vec.vy, vec.vx) - target_yaw;
        break;
    }
    diff = (target_yaw + turn_step) & ANGLE_MASK;
    if (diff >= turn_step * 2) {
        if (diff < (ANGLE_180 + 1)) {
            actor->rot_y.s += turn_step;
        } else {
            actor->rot_y.s -= turn_step;
        }
    }
}

void em_util_sum_bone_chain_rot(Re2Actor *actor, Re2PartsWork *start_part, EmEulerU16 *out_rot) {
    Re2PartsWork *cur;

    cur = start_part;
    out_rot->rx = (u16)actor->rot_x;
    out_rot->ry = actor->rot_y.u;
    out_rot->rz = (u16)actor->rot_z;
    do {
        out_rot->rx += (u16)cur->rot_x;
        out_rot->ry += (u16)cur->rot_y_5a;
        out_rot->rz += (u16)cur->rot_z;
        if (cur == RE2_PTR_GET(actor->parts, Re2PartsWork)) {
            break;
        }
        cur = RE2_PTR_GET(cur->parent_part, Re2PartsWork);
    } while (1);
}
