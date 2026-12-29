/* Merged Pure-C TU: ovl01/game/ovl01_mod_101 (14 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
    s32 f1A4;
    u8 pad1[0x40];
    u8 f1E8;
    s8 f1E9;
    s8 f1EA;
    u8 pad2[0x2D];
    s32 f218;
} Arg36c68;
typedef struct {
    u8 pad0[0x1A4];
    s32 f1A4;
    u8 pad1[0x40];
    u8 f1E8;
    s8 f1E9;
    s8 f1EA;
    u8 pad2[0x2D];
    s32 f218;
} Arg36d14;
typedef struct {
    s32 f0;
    u8 pad4[4];
    u8 f8;
} Ent36ed8;
typedef struct {
    u8 pad[0x1828C];
    Ent36ed8 **f1828C;
} S_800c76b0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u11;
typedef struct {
    u8 pad0[0x2A];
    s16 f2A;
    u8 pad2C[2];
    s16 f2E;
    u8 pad30[2];
    s16 f32;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[8];
    s32 f70;
} Obj36f64;
typedef struct {
    u8 pad0[2];
    s16 f02;
    u8 pad04[2];
    s16 f06;
    u8 pad08[2];
    s16 f0A;
} Arg136f64;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR_u12;
typedef struct {
    u8 pad0[0x66];
    s16 f66;
    u8 pad68[8];
    s32 f70;
} S_arg0;

extern S_800c76b0 g_game_state;
extern Ent36ed8 *g_actor_ptr_list[];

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

s32 em_util_step_anim_move_xz(Arg36c68 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, u32);

    if (arg0->f1E8 != arg1) {
        arg0->f1E8 = arg1;
        arg0->f1E9 = 0;
        arg0->f1EA = arg2;
    }
    actor_extract_anim_root_delta(arg0, arg0->f1A4, arg0->f218, 0);
    if (skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, (0x1000U / (u32)(arg2 + 1)) | (arg3 << 16)) == 0) {
        actor_apply_local_vel_xz(arg0, 0);
        return 0;
    }
    return 1;
}

s32 em_util_step_anim_move_surface(Arg36d14 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, u32);

    if (arg0->f1E8 != arg1) {
        arg0->f1E8 = arg1;
        arg0->f1E9 = 0;
        arg0->f1EA = arg2;
    }
    actor_extract_anim_root_delta(arg0, arg0->f1A4, arg0->f218, 0);
    if (skelanim_step_mtx_keyframe(arg0, arg0->f1A4, arg0->f218, (0x1000U / (u32)(arg2 + 1)) | (arg3 << 16)) == 0) {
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

s32 em_util_find_active_by_type(Ent36ed8 *arg0, Ent36ed8 **arg1, s32 arg2, s32 arg3) {
    Ent36ed8 **p;
    s32 count = 0;

    for (p = g_actor_ptr_list; p != g_game_state.f1828C; p++) {
        Ent36ed8 *e = *p;
        if ((e->f0 & 1) && e->f8 == arg2 && e != arg0) {
            count++;
            if (arg1 != NULL && arg3 != 0) {
                *arg1++ = e;
                arg3--;
            }
        }
    }
    return count;
}

void em_util_turn_surface_to_pos(Obj36f64 *arg0, Arg136f64 *arg1, s16 arg2) {
    extern s16 actor_atan2_xz(s32, s32, s32, s32);
    extern void camutil_rotate_vec_y_mtx(s32, s32, SVECTOR_u11 *, SVECTOR_u11 *);
    extern SVECTOR_u11 k_em_util_forward_vec;

    SVECTOR_u11 sv;
    s32 diff;
    s32 ang;

    sv = k_em_util_forward_vec;
    camutil_rotate_vec_y_mtx(arg0->f66, arg0->f70, &sv, &sv);
    switch (sca_get_dominant_face(arg0->f70)) {
    case 0:
        diff = actor_atan2_xz(arg0->f2A, arg0->f32, arg1->f02, arg1->f0A);
        diff -= actor_atan2_xz(0, 0, sv.vx, sv.vz);
        break;
    case 1:
        diff = -actor_atan2_xz(arg0->f2A, arg0->f32, arg1->f02, arg1->f0A);
        diff += actor_atan2_xz(0, 0, sv.vx, sv.vz);
        break;
    case 2:
        diff = actor_atan2_xz(arg0->f32, arg0->f2E, arg1->f0A, arg1->f06);
        diff -= actor_atan2_xz(0, 0, sv.vz, sv.vy);
        break;
    case 3:
        diff = -actor_atan2_xz(arg0->f32, arg0->f2E, arg1->f0A, arg1->f06);
        diff += actor_atan2_xz(0, 0, sv.vz, sv.vy);
        break;
    case 4:
        diff = actor_atan2_xz(arg0->f2E, arg0->f2A, arg1->f06, arg1->f02);
        diff -= actor_atan2_xz(0, 0, sv.vy, sv.vx);
        break;
    case 5:
        diff = -actor_atan2_xz(arg0->f2E, arg0->f2A, arg1->f06, arg1->f02);
        diff += actor_atan2_xz(0, 0, sv.vy, sv.vx);
        break;
    }
    ang = (diff + arg2) & 0xFFF;
    if (ang >= arg2 * 2) {
        if (ang < 0x801) {
            arg0->f66 += arg2;
        } else {
            arg0->f66 -= arg2;
        }
    }
}

void em_util_turn_surface_to_yaw(S_arg0 *arg0, s32 arg1, s16 arg2) {
    extern s16 actor_atan2_xz(s32, s32, s32, s32);
    extern void camutil_rotate_vec_y_mtx(s32, s32, SVECTOR_u12 *, SVECTOR_u12 *);
    extern SVECTOR_u12 k_em_util_forward_vec;

    SVECTOR_u12 vec;
    s32 diff;

    vec = k_em_util_forward_vec;
    camutil_rotate_vec_y_mtx(arg0->f66, arg0->f70, &vec, &vec);
    switch (sca_get_dominant_face(arg0->f70)) {
    case 0:
        arg1 -= actor_atan2_xz(0, 0, vec.vx, vec.vz);
        break;
    case 1:
        arg1 = actor_atan2_xz(0, 0, vec.vx, vec.vz) - arg1;
        break;
    case 2:
        arg1 -= actor_atan2_xz(0, 0, vec.vz, vec.vy);
        break;
    case 3:
        arg1 = actor_atan2_xz(0, 0, vec.vz, vec.vy) - arg1;
        break;
    case 4:
        arg1 -= actor_atan2_xz(0, 0, vec.vy, vec.vx);
        break;
    case 5:
        arg1 = actor_atan2_xz(0, 0, vec.vy, vec.vx) - arg1;
        break;
    }
    diff = (arg1 + arg2) & 0xFFF;
    if (diff >= arg2 * 2) {
        if (diff < 0x801) {
            arg0->f66 += arg2;
        } else {
            arg0->f66 -= arg2;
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
