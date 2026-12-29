/* game/world/em_ai_util.c (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
    EmBonePart *parent;
};
typedef struct {
    u8 pad0[0x64];
    EmEulerU16 rot;
    u8 pad6A[0x1CA];
    EmBonePart *root_part;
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
typedef struct {
    u8 pad[0x1828C];
    EmActorEntry **actor_list_end;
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
extern EmActorEntry *g_actor_ptr_list[];
extern EmVec3sPadded k_em_util_forward_vec;

extern void camutil_rotate_vec_y(s16, SVECTOR *, SVECTOR *);
extern void camutil_rotate_vec_y_mtx(s32, s32, void *, void *);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, u32);
extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, u32);
extern void actor_apply_surface_vel(void *, s32, s32);
extern void gte_rot_matrix_yxz();
extern u32 sca_get_dominant_face(s32);

s32 em_util_move_toward_xz(VECTOR *arg0, VECTOR *arg1, s16 arg2) {
    SVECTOR sv;
    u32 mask;

    sv.vx = arg2;
    sv.vz = 0;
    sv.vy = 0;
    mask = ((arg0->x - arg1->x) & 0x80000000U) | (((u32)((arg0->z - arg1->z) & 0x80000000U)) >> 1);
    camutil_rotate_vec_y(actor_atan2_xz((s16)arg0->x, (s16)arg0->z, (s16)arg1->x, (s16)arg1->z), &sv, &sv);
    arg0->x += sv.vx;
    arg0->z += sv.vz;
    if ((mask ^ ((arg0->x - arg1->x) & 0x80000000U)) != (((u32)((arg0->z - arg1->z) & 0x80000000U)) >> 1)) {
        arg0->x = arg1->x;
        arg0->z = arg1->z;
        return 1;
    }
    return 0;
}

s32 em_util_approach_s32(s32 *arg0, s32 arg1, s16 arg2) {
    s32 temp_t0;

    temp_t0 = (*arg0 - arg1) & 0x80000000;
    if (temp_t0 != 0) {
        *arg0 += arg2;
    } else {
        *arg0 -= arg2;
    }
    if (temp_t0 != ((*arg0 - arg1) & 0x80000000)) {
        *arg0 = arg1;
        return 1;
    }
    return 0;
}

s32 em_util_step_anim_primary(EmAnimMoveActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0->anim_id != arg1) {
        arg0->anim_id = (u8) arg1;
        arg0->anim_frame = 0;
        arg0->anim_blend = (s8) arg2;
    }
    return skelanim_step_euler_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, (0x1000U / (u32) (arg2 + 1)) | (arg3 << 0x10)) != 0;
}

s32 em_util_step_anim_secondary(EmAnimMoveActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0->anim_id != arg1) {
        arg0->anim_id = (u8) arg1;
        arg0->anim_frame = 0;
        arg0->anim_blend = (s8) arg2;
    }
    return skelanim_step_mtx_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, (0x1000U / (u32) (arg2 + 1)) | (arg3 << 0x10)) != 0;
}

void em_util_reset_anim_on_state(EmAnimStateActor *arg0, s32 arg1) {
    if ((arg0->routine_state & ~0xFF) != (arg1 & ~0xFF)) {
        arg0->anim_id = 0xFF;
    }
}

s32 em_util_step_anim_move_xz(EmAnimMoveActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0->anim_id != arg1) {
        arg0->anim_id = arg1;
        arg0->anim_frame = 0;
        arg0->anim_blend = arg2;
    }
    actor_extract_anim_root_delta(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0);
    if (skelanim_step_euler_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, (0x1000U / (u32)(arg2 + 1)) | (arg3 << 16)) == 0) {
        actor_apply_local_vel_xz(arg0, 0);
        return 0;
    }
    return 1;
}

s32 em_util_step_anim_move_surface(EmAnimSurfaceActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0->anim_id != arg1) {
        arg0->anim_id = arg1;
        arg0->anim_frame = 0;
        arg0->anim_blend = arg2;
    }
    actor_extract_anim_root_delta(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0);
    if (skelanim_step_mtx_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, (0x1000U / (u32)(arg2 + 1)) | (arg3 << 16)) == 0) {
        actor_apply_surface_vel(arg0, 0, 0);
        return 0;
    }
    return 1;
}

s32 em_util_step_anim_sec_move_xz(EmAnimMoveActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0->anim_id != arg1) {
        arg0->anim_id = arg1;
        arg0->anim_frame = 0;
        arg0->anim_blend = arg2;
    }
    actor_extract_anim_root_delta(arg0, arg0->anim_bank_a, arg0->anim_bank_b, 0);
    if (skelanim_step_mtx_keyframe(arg0, arg0->anim_bank_a, arg0->anim_bank_b, (0x1000U / (u32)(arg2 + 1)) | (arg3 << 0x10)) != 0) {
        return 1;
    }
    actor_apply_local_vel_xz(arg0, 0);
    return 0;
}

void em_util_reset_local_rot_mtx(EmLocalRotActor *arg0) {
    arg0->local_rot.vx = 0;
    arg0->local_rot.vy = 0;
    arg0->local_rot.vz = 0;
    gte_rot_matrix_yxz(&arg0->local_rot, arg0->local_rot_mtx);
}

s32 em_util_classify_range_4(u32 arg0, u32 arg1, u32 arg2, u32 arg3) {
    if (arg0 < arg1) {
        return 0;
    }
    if (arg0 < arg2) {
        return 1;
    }
    if (arg0 < arg3) {
        return 2;
    }
    return 3;
}

s32 em_util_find_active_by_type(EmActorEntry *arg0, EmActorEntry **arg1, s32 arg2, s32 arg3) {
    EmActorEntry **p;
    s32 count = 0;

    for (p = g_actor_ptr_list; p != g_game_state.actor_list_end; p++) {
        EmActorEntry *e = *p;
        if ((e->flags & 1) && e->actor_id == arg2 && e != arg0) {
            count++;
            if (arg1 != NULL && arg3 != 0) {
                *arg1++ = e;
                arg3--;
            }
        }
    }
    return count;
}

void em_util_turn_surface_to_pos(EmSurfaceTurnActor *arg0, EmTargetPosLo *arg1, s16 arg2) {
    EmVec3sPadded sv;
    s32 diff;
    s32 ang;

    sv = k_em_util_forward_vec;
    camutil_rotate_vec_y_mtx(arg0->rot_y, arg0->surface_mtx, &sv, &sv);
    switch (sca_get_dominant_face(arg0->surface_mtx)) {
    case SCA_FACE_FLOOR_POS_Y:
        diff = actor_atan2_xz(arg0->pos_x_lo, arg0->pos_z_lo, arg1->pos_x_lo, arg1->pos_z_lo);
        diff -= actor_atan2_xz(0, 0, sv.vx, sv.vz);
        break;
    case SCA_FACE_CEIL_NEG_Y:
        diff = -actor_atan2_xz(arg0->pos_x_lo, arg0->pos_z_lo, arg1->pos_x_lo, arg1->pos_z_lo);
        diff += actor_atan2_xz(0, 0, sv.vx, sv.vz);
        break;
    case SCA_FACE_WALL_POS_X:
        diff = actor_atan2_xz(arg0->pos_z_lo, arg0->pos_y_lo, arg1->pos_z_lo, arg1->pos_y_lo);
        diff -= actor_atan2_xz(0, 0, sv.vz, sv.vy);
        break;
    case SCA_FACE_WALL_NEG_X:
        diff = -actor_atan2_xz(arg0->pos_z_lo, arg0->pos_y_lo, arg1->pos_z_lo, arg1->pos_y_lo);
        diff += actor_atan2_xz(0, 0, sv.vz, sv.vy);
        break;
    case SCA_FACE_WALL_POS_Z:
        diff = actor_atan2_xz(arg0->pos_y_lo, arg0->pos_x_lo, arg1->pos_y_lo, arg1->pos_x_lo);
        diff -= actor_atan2_xz(0, 0, sv.vy, sv.vx);
        break;
    case SCA_FACE_WALL_NEG_Z:
        diff = -actor_atan2_xz(arg0->pos_y_lo, arg0->pos_x_lo, arg1->pos_y_lo, arg1->pos_x_lo);
        diff += actor_atan2_xz(0, 0, sv.vy, sv.vx);
        break;
    }
    ang = (diff + arg2) & 0xFFF;
    if (ang >= arg2 * 2) {
        if (ang < 0x801) {
            arg0->rot_y += arg2;
        } else {
            arg0->rot_y -= arg2;
        }
    }
}

void em_util_turn_surface_to_yaw(EmSurfaceYawActor *arg0, s32 arg1, s16 arg2) {
    EmVec3sPadded vec;
    s32 diff;

    vec = k_em_util_forward_vec;
    camutil_rotate_vec_y_mtx(arg0->rot_y, arg0->surface_mtx, &vec, &vec);
    switch (sca_get_dominant_face(arg0->surface_mtx)) {
    case SCA_FACE_FLOOR_POS_Y:
        arg1 -= actor_atan2_xz(0, 0, vec.vx, vec.vz);
        break;
    case SCA_FACE_CEIL_NEG_Y:
        arg1 = actor_atan2_xz(0, 0, vec.vx, vec.vz) - arg1;
        break;
    case SCA_FACE_WALL_POS_X:
        arg1 -= actor_atan2_xz(0, 0, vec.vz, vec.vy);
        break;
    case SCA_FACE_WALL_NEG_X:
        arg1 = actor_atan2_xz(0, 0, vec.vz, vec.vy) - arg1;
        break;
    case SCA_FACE_WALL_POS_Z:
        arg1 -= actor_atan2_xz(0, 0, vec.vy, vec.vx);
        break;
    case SCA_FACE_WALL_NEG_Z:
        arg1 = actor_atan2_xz(0, 0, vec.vy, vec.vx) - arg1;
        break;
    }
    diff = (arg1 + arg2) & 0xFFF;
    if (diff >= arg2 * 2) {
        if (diff < 0x801) {
            arg0->rot_y += arg2;
        } else {
            arg0->rot_y -= arg2;
        }
    }
}

void em_util_sum_bone_chain_rot(EmBoneChainActor *arg0, EmBonePart *arg1, EmEulerU16 *arg2) {
    EmBonePart *cur;

    cur = arg1;
    arg2->rx = arg0->rot.rx;
    arg2->ry = arg0->rot.ry;
    arg2->rz = arg0->rot.rz;
    do {
        arg2->rx += cur->rot.rx;
        arg2->ry += cur->rot.ry;
        arg2->rz += cur->rot.rz;
        if (cur == arg0->root_part) {
            break;
        }
        cur = cur->parent;
    } while (1);
}
