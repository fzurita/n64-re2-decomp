/* Merged Pure-C TU: ovl01/game/ovl01_mod_101 (14 TUs, profile=gcc281_o2_asn64) */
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

extern void camutil_rotate_vec_y(s16, SVECTOR *, SVECTOR *);
extern void actor_apply_surface_vel(void *, s32, s32);
extern void gte_rot_matrix_yxz();
extern u32 sca_get_dominant_face(s32);

s32 em_util_move_toward_xz(VECTOR *arg0, VECTOR *arg1, s16 arg2) {
    extern s32 actor_atan2_xz(s16, s16, s16, s16);

    SVECTOR sv;
    u32 mask;

    sv.vx = arg2;
    sv.vz = 0;
    sv.vy = 0;
    mask = ((arg0->x - arg1->x) & 0x80000000U) | (((u32)((arg0->z - arg1->z) & 0x80000000U)) >> 1);
    camutil_rotate_vec_y(actor_atan2_xz(arg0->x, arg0->z, arg1->x, arg1->z), &sv, &sv);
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

s32 em_util_step_anim_primary(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) != arg1) {
        (*(u8 *)((s8 *)(arg0) + (0x1E8))) = (u8) arg1;
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x1EA))) = (s8) arg2;
    }
    return skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), (0x1000U / (u32) (arg2 + 1)) | (arg3 << 0x10)) != 0;
}

s32 em_util_step_anim_secondary(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 skelanim_step_mtx_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) != arg1) {
        (*(u8 *)((s8 *)(arg0) + (0x1E8))) = (u8) arg1;
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x1EA))) = (s8) arg2;
    }
    return skelanim_step_mtx_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), (0x1000U / (u32) (arg2 + 1)) | (arg3 << 0x10)) != 0;
}

void em_util_reset_anim_on_state(void *arg0, s32 arg1) {
    if (((*(s32 *)((s8 *)(arg0) + (4))) & ~0xFF) != (arg1 & ~0xFF)) {
        (*(u8 *)((s8 *)(arg0) + (0x1E8))) = 0xFF;
    }
}

s32 em_util_step_anim_move_xz(EmAnimMoveActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, u32);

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
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, u32);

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

s32 em_util_step_anim_sec_move_xz(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void actor_apply_local_vel_xz(s32, s32);
    extern void actor_extract_anim_root_delta(s32, s32, s32, s32);
    extern s32 skelanim_step_mtx_keyframe(s32, s32, s32, s32);

    if (*(u8 *)((s8 *)arg0 + 0x1E8) != arg1) {
        *(u8 *)((s8 *)arg0 + 0x1E8) = arg1;
        *(s8 *)((s8 *)arg0 + 0x1E9) = 0;
        *(s8 *)((s8 *)arg0 + 0x1EA) = arg2;
    }
    actor_extract_anim_root_delta(arg0, *(s32 *)((s8 *)arg0 + 0x1A4), *(s32 *)((s8 *)arg0 + 0x218), 0);
    if (skelanim_step_mtx_keyframe(arg0, *(s32 *)((s8 *)arg0 + 0x1A4), *(s32 *)((s8 *)arg0 + 0x218), (0x1000U / (u32)(arg2 + 1)) | (arg3 << 0x10)) != 0) {
        return 1;
    }
    actor_apply_local_vel_xz(arg0, 0);
    return 0;
}

void em_util_reset_local_rot_mtx(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x1D8))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1DA))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1DC))) = 0;
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x1D8, (unsigned char *)(arg0) + 0x1B8);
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
    extern s16 actor_atan2_xz(s32, s32, s32, s32);
    extern void camutil_rotate_vec_y_mtx(s32, s32, EmVec3sPadded *, EmVec3sPadded *);
    extern EmVec3sPadded k_em_util_forward_vec;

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
    extern s16 actor_atan2_xz(s32, s32, s32, s32);
    extern void camutil_rotate_vec_y_mtx(s32, s32, EmYawVec3sPadded *, EmYawVec3sPadded *);
    extern EmYawVec3sPadded k_em_util_forward_vec;

    EmYawVec3sPadded vec;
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

void em_util_sum_bone_chain_rot(void *arg0, void *arg1, void *arg2) {
    void *var_a1;

    var_a1 = arg1;
    (*(u16 *)(arg2)) = (u16) (*(u16 *)((s8 *)(arg0) + (0x64)));
    (*(u16 *)((s8 *)(arg2) + (2))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x66)));
    (*(u16 *)((s8 *)(arg2) + (4))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x68)));
    do {
        (*(u16 *)(arg2)) = (u16) ((*(u16 *)(arg2)) + (*(u16 *)((s8 *)(var_a1) + (0x58))));
        (*(u16 *)((s8 *)(arg2) + (2))) = (u16) ((*(u16 *)((s8 *)(arg2) + (2))) + (*(u16 *)((s8 *)(var_a1) + (0x5A))));
        (*(u16 *)((s8 *)(arg2) + (4))) = (u16) ((*(u16 *)((s8 *)(arg2) + (4))) + (*(u16 *)((s8 *)(var_a1) + (0x5C))));
        if (var_a1 == (*(s32 *)((s8 *)(arg0) + (0x234)))) {
            break;
        }
        var_a1 = (*(s32 **)((s8 *)(var_a1) + (0x12C)));
    } while (1);
}
