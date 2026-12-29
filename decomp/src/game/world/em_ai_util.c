/* game/world/em_ai_util.c (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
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
    u8 pad0[4];
    s32 routine_state;
    u8 pad08[0x1E0];
    u8 anim_id;
} EmAnimStateActor;
typedef struct {
    u8 pad0[0x1B8];
    u8 local_rot_mtx[0x20];
    SVECTOR local_rot;
} EmLocalRotActor;
typedef struct {
    u16 rx;
    u16 ry;
    u16 rz;
} EmEulerU16;
typedef struct EmBonePart EmBonePart;
struct EmBonePart {
    u8 pad0[0x58];
    EmEulerU16 rot;
    u8 pad5E[0xCE];
    F5_PTR_CELL(EmBonePart) parent;
};
typedef struct {
    u8 pad0[0x64];
    EmEulerU16 rot;
    u8 pad6A[0x1CA];
    F5_PTR_CELL(EmBonePart) root_part;
} EmBoneChainActor;
typedef struct {
    u8 pad0[0x1A4];
    s32 anim_bank_a;
    u8 pad1[0x40];
    u8 anim_id;
    s8 anim_frame;
    s8 anim_blend;
    u8 pad2[0x2D];
    s32 anim_bank_b;
} EmAnimMoveActor;
typedef struct {
    u8 pad0[0x1A4];
    s32 anim_bank_a;
    u8 pad1[0x40];
    u8 anim_id;
    s8 anim_frame;
    s8 anim_blend;
    u8 pad2[0x2D];
    s32 anim_bank_b;
} EmAnimSurfaceActor;
typedef struct {
    s32 flags;
    u8 pad4[4];
    u8 actor_id;
} EmActorEntry;
typedef F5_PTR_CELL(EmActorEntry) EmActorPtrCell;
typedef struct {
    u8 pad[0x1828C];
    F5_PTR_CELL(EmActorPtrCell) actor_list_end;
} EmUtilGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} EmVec3sPadded;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x_lo;
    u8 pad2C[2];
    s16 pos_y_lo;
    u8 pad30[2];
    s16 pos_z_lo;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[8];
    s32 surface_mtx;
} EmSurfaceTurnActor;
typedef struct {
    u8 pad0[2];
    s16 pos_x_lo;
    u8 pad04[2];
    s16 pos_y_lo;
    u8 pad08[2];
    s16 pos_z_lo;
} EmTargetPosLo;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} EmYawVec3sPadded;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[8];
    s32 surface_mtx;
} EmSurfaceYawActor;

extern EmUtilGameState g_game_state;
extern F5_PTR_CELL(EmActorEntry) g_actor_ptr_list[];
extern EmVec3sPadded k_em_util_forward_vec;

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

s32 em_util_step_anim_primary(EmAnimMoveActor *actor, s32 anim_idx, s32 blend_frames, s32 flags) {
    if (actor->anim_id != anim_idx) {
        actor->anim_id = (u8) anim_idx;
        actor->anim_frame = 0;
        actor->anim_blend = (s8) blend_frames;
    }
    return skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->anim_bank_a), F5_PTR(void, actor->anim_bank_b), (EM_ANIM_BLEND_ONE_U / (u32) (blend_frames + 1)) | (flags << EM_ANIM_FLAGS_SHIFT)) != 0;
}

s32 em_util_step_anim_secondary(EmAnimMoveActor *actor, s32 anim_idx, s32 blend_frames, s32 flags) {
    if (actor->anim_id != anim_idx) {
        actor->anim_id = (u8) anim_idx;
        actor->anim_frame = 0;
        actor->anim_blend = (s8) blend_frames;
    }
    return skelanim_step_mtx_keyframe(actor, F5_PTR(void, actor->anim_bank_a), F5_PTR(void, actor->anim_bank_b), (EM_ANIM_BLEND_ONE_U / (u32) (blend_frames + 1)) | (flags << EM_ANIM_FLAGS_SHIFT)) != 0;
}

void em_util_reset_anim_on_state(EmAnimStateActor *actor, s32 target_state) {
    if ((actor->routine_state & ~BYTE_MASK) != (target_state & ~BYTE_MASK)) {
        actor->anim_id = INVALID_IDX_U8;
    }
}

s32 em_util_step_anim_move_xz(EmAnimMoveActor *actor, s32 anim_idx, s32 blend_frames, s32 flags) {
    if (actor->anim_id != anim_idx) {
        actor->anim_id = anim_idx;
        actor->anim_frame = 0;
        actor->anim_blend = blend_frames;
    }
    actor_extract_anim_root_delta(actor, F5_PTR(void, actor->anim_bank_a), F5_PTR(void, actor->anim_bank_b), 0);
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->anim_bank_a), F5_PTR(void, actor->anim_bank_b), (EM_ANIM_BLEND_ONE_U / (u32)(blend_frames + 1)) | (flags << EM_ANIM_FLAGS_SHIFT)) == 0) {
        actor_apply_local_vel_xz(actor, 0);
        return 0;
    }
    return 1;
}

s32 em_util_step_anim_move_surface(EmAnimSurfaceActor *actor, s32 anim_idx, s32 blend_frames, s32 flags) {
    if (actor->anim_id != anim_idx) {
        actor->anim_id = anim_idx;
        actor->anim_frame = 0;
        actor->anim_blend = blend_frames;
    }
    actor_extract_anim_root_delta(actor, F5_PTR(void, actor->anim_bank_a), F5_PTR(void, actor->anim_bank_b), 0);
    if (skelanim_step_mtx_keyframe(actor, F5_PTR(void, actor->anim_bank_a), F5_PTR(void, actor->anim_bank_b), (EM_ANIM_BLEND_ONE_U / (u32)(blend_frames + 1)) | (flags << EM_ANIM_FLAGS_SHIFT)) == 0) {
        actor_apply_surface_vel(actor, 0, 0);
        return 0;
    }
    return 1;
}

s32 em_util_step_anim_sec_move_xz(EmAnimMoveActor *actor, s32 anim_idx, s32 blend_frames, s32 flags) {
    if (actor->anim_id != anim_idx) {
        actor->anim_id = anim_idx;
        actor->anim_frame = 0;
        actor->anim_blend = blend_frames;
    }
    actor_extract_anim_root_delta(actor, F5_PTR(void, actor->anim_bank_a), F5_PTR(void, actor->anim_bank_b), 0);
    if (skelanim_step_mtx_keyframe(actor, F5_PTR(void, actor->anim_bank_a), F5_PTR(void, actor->anim_bank_b), (EM_ANIM_BLEND_ONE_U / (u32)(blend_frames + 1)) | (flags << EM_ANIM_FLAGS_SHIFT)) != 0) {
        return 1;
    }
    actor_apply_local_vel_xz(actor, 0);
    return 0;
}

void em_util_reset_local_rot_mtx(EmLocalRotActor *actor) {
    actor->local_rot.vx = 0;
    actor->local_rot.vy = 0;
    actor->local_rot.vz = 0;
    gte_rot_matrix_yxz(&actor->local_rot, actor->local_rot_mtx);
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

s32 em_util_find_active_by_type(EmActorEntry *exclude_actor, EmActorEntry **out_list, s32 target_id, s32 max_count) {
    EmActorPtrCell *p;
    s32 count = 0;

    for (p = g_actor_ptr_list; p != F5_PTR_GET(g_game_state.actor_list_end, EmActorPtrCell); p++) {
        EmActorEntry *e = F5_PTR_GET(*p, EmActorEntry);
        if ((e->flags & BE_FLAG_ALIVE) && e->actor_id == target_id && e != exclude_actor) {
            count++;
            if (out_list != NULL && max_count != 0) {
                *out_list++ = e;
                max_count--;
            }
        }
    }
    return count;
}

void em_util_turn_surface_to_pos(EmSurfaceTurnActor *actor, EmTargetPosLo *target_pos, s16 turn_step) {
    EmVec3sPadded sv;
    s32 diff;
    s32 ang;

    sv = k_em_util_forward_vec;
    camutil_rotate_vec_y_mtx(actor->rot_y, F5_PTR(void, actor->surface_mtx), &sv, &sv);
    switch (sca_get_dominant_face(F5_PTR(void, actor->surface_mtx))) {
    case SCA_FACE_FLOOR_POS_Y:
        diff = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, target_pos->pos_x_lo, target_pos->pos_z_lo);
        diff -= actor_atan2_xz(0, 0, sv.vx, sv.vz);
        break;
    case SCA_FACE_CEIL_NEG_Y:
        diff = -actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, target_pos->pos_x_lo, target_pos->pos_z_lo);
        diff += actor_atan2_xz(0, 0, sv.vx, sv.vz);
        break;
    case SCA_FACE_WALL_POS_X:
        diff = actor_atan2_xz(actor->pos_z_lo, actor->pos_y_lo, target_pos->pos_z_lo, target_pos->pos_y_lo);
        diff -= actor_atan2_xz(0, 0, sv.vz, sv.vy);
        break;
    case SCA_FACE_WALL_NEG_X:
        diff = -actor_atan2_xz(actor->pos_z_lo, actor->pos_y_lo, target_pos->pos_z_lo, target_pos->pos_y_lo);
        diff += actor_atan2_xz(0, 0, sv.vz, sv.vy);
        break;
    case SCA_FACE_WALL_POS_Z:
        diff = actor_atan2_xz(actor->pos_y_lo, actor->pos_x_lo, target_pos->pos_y_lo, target_pos->pos_x_lo);
        diff -= actor_atan2_xz(0, 0, sv.vy, sv.vx);
        break;
    case SCA_FACE_WALL_NEG_Z:
        diff = -actor_atan2_xz(actor->pos_y_lo, actor->pos_x_lo, target_pos->pos_y_lo, target_pos->pos_x_lo);
        diff += actor_atan2_xz(0, 0, sv.vy, sv.vx);
        break;
    }
    ang = (diff + turn_step) & ANGLE_MASK;
    if (ang >= turn_step * 2) {
        if (ang < (ANGLE_180 + 1)) {
            actor->rot_y += turn_step;
        } else {
            actor->rot_y -= turn_step;
        }
    }
}

void em_util_turn_surface_to_yaw(EmSurfaceYawActor *actor, s32 target_yaw, s16 turn_step) {
    EmVec3sPadded vec;
    s32 diff;

    vec = k_em_util_forward_vec;
    camutil_rotate_vec_y_mtx(actor->rot_y, F5_PTR(void, actor->surface_mtx), &vec, &vec);
    switch (sca_get_dominant_face(F5_PTR(void, actor->surface_mtx))) {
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
            actor->rot_y += turn_step;
        } else {
            actor->rot_y -= turn_step;
        }
    }
}

void em_util_sum_bone_chain_rot(EmBoneChainActor *actor, EmBonePart *start_part, EmEulerU16 *out_rot) {
    EmBonePart *cur;

    cur = start_part;
    out_rot->rx = actor->rot.rx;
    out_rot->ry = actor->rot.ry;
    out_rot->rz = actor->rot.rz;
    do {
        out_rot->rx += cur->rot.rx;
        out_rot->ry += cur->rot.ry;
        out_rot->rz += cur->rot.rz;
        if (cur == F5_PTR_GET(actor->root_part, EmBonePart)) {
            break;
        }
        cur = F5_PTR_GET(cur->parent, EmBonePart);
    } while (1);
}
