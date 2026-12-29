/* enemies/licker/em_licker_ceiling.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum LickerCeilingDropStep {
    LICKER_CEIL_INIT        = 0,
    LICKER_CEIL_WAIT_ALERT  = 1,
    LICKER_CEIL_DETACH      = 2,
    LICKER_CEIL_ORIENT_FALL = 3,
    LICKER_CEIL_FALLING     = 4,
    LICKER_CEIL_LANDING     = 5
} LickerCeilingDropStep;

typedef enum LickerWallDescendStep {
    LICKER_WALL_DESC_INIT       = 0,
    LICKER_WALL_DESC_DROP       = 1,
    LICKER_WALL_DESC_SETTLE     = 2,
    LICKER_WALL_DESC_CLIMB_STEP = 3
} LickerWallDescendStep;

typedef enum LickerDistZone {
    LICKER_DIST_POINT_BLANK = 0,
    LICKER_DIST_CLOSE       = 1,
    LICKER_DIST_MID         = 2,
    LICKER_DIST_FAR         = 3
} LickerDistZone;

typedef enum LickerAngleZone {
    LICKER_ANG_FRONT      = 0,
    LICKER_ANG_FRONT_SIDE = 1,
    LICKER_ANG_SIDE       = 2,
    LICKER_ANG_REAR       = 3
} LickerAngleZone;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct Work Work;
struct Work {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x36];
    s16 yaw;
    u8 pad68[8];
    s32 local_rot_mtx;
    u8 pad74[0x16E];
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_seq;
    u8 pad1EC[8];
    s16 frame_timer;
    u8 pad1F6[0xBF];
    u8 alert_level;
    u8 pad2B6[6];
    s32 surface_mode;
    u8 pad2C0[4];
    s32 target_actor;
    u16 combat_flags;
    u8 pad2CA[4];
    s8 posture_mode;
};
typedef struct {
    u8 pad00[0x18288];
    Work *player_actor;
} GState;
typedef struct {
    s16 x, y, z, pad;
} SVec;
typedef struct {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 step;
            u8 sub_step;
        } bytes;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0x17A];
    s16 step_vel_y;
    u8 pad1E4[4];
    union {
        u32 word;
        struct {
            u8 anim_id;
            s8 anim_frame;
            u8 blend_time;
            u8 anim_flags;
        } bytes;
    } anim_seq;
    u8 pad1EC[8];
    s16 timer;
    s16 height_delta;
    u8 pad1F8[0xE];
    u8 wall_dst_dir;
    u8 wall_src_dir;
    u8 pad208[0x56];
    s16 floor_y;
    u8 pad260[0xF];
    u8 col_flags;
    u8 pad270[0x4C];
    s32 surface_mode;
    u8 pad2C0[8];
    u16 combat_flags;
    u8 pad2CA[4];
    s8 posture_mode;
} EnemyWork;
typedef struct LickerCombatActor LickerCombatActor;
struct LickerCombatActor {
    u8 pad_a[4];
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 phase;
            u8 step;
        } bytes;
    } state;
    u8 pad_b[0x20];
    union {
        s32 word;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_x;
    u8 pad_c[4];
    union {
        s32 word;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_z;
    u8 pad_d[0x32];
    u16 yaw;
    u8 pad_e[0x142];
    u16 actor_flags;
    u8 pad_f[0x46];
    s16 hp;
    u8 pad_g[0x98];
    u32 target_dist;
    u8 pad_h[0x25];
    u8 alert_level;
    u8 pad_i[0xE];
    LickerCombatActor *target;
    u16 combat_flags;
    u8 attack_cooldown;
};

extern GState g_game_state;
extern SVECTOR k_licker_ceiling_drop_vec;
extern SVec k_licker_wall_descend_vec;
extern void (*k_licker_ai_state_tbl[])(void *, s32, s32);

extern void camutil_rotate_vec_y_mtx(s16, s32, SVECTOR *, SVECTOR *);
extern s32 licker_sense_target_floor(Work *);
extern void actor_apply_surface_vel(void *, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern void em_util_step_anim_sec_move_xz(void *, s32, s32, s32);
extern void camutil_rotate_vec_y(s16, SVec *, SVec *);
extern void licker_set_floor_hitboxes(void *);
extern u32 actor_rand_u8(void);
extern s32 em_util_classify_range_4();
extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern void em_util_reset_local_rot_mtx(void *);
extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, s32);

void licker_state_ceiling_drop(Work *arg0, s32 arg1, s32 arg2) {
    switch (arg0->state.b.b2) {
    case LICKER_CEIL_INIT:
        arg0->anim_seq = 0x03000000;
        arg0->surface_mode = 0;
        arg0->posture_mode = 0;
        arg0->vel_y = 0;
        arg0->combat_flags |= 2;
        arg0->state.b.b2++;
    case LICKER_CEIL_WAIT_ALERT:
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if (arg0->alert_level == 2 || (arg0->target_actor = licker_sense_target_floor(arg0)) != 0) {
            arg0->posture_mode = 5;
            arg0->anim_seq = 0x12000000;
            arg0->frame_timer = -1;
            arg0->state.b.b2++;
        }
        break;
    case LICKER_CEIL_DETACH:
        arg0->vel_y += 0x48;
        arg0->pos_y += arg0->vel_y;
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->anim_seq = 0x13000000;
            arg0->state.b.b2++;
        }
        break;
    case LICKER_CEIL_ORIENT_FALL:
        {
            SVECTOR sv = k_licker_ceiling_drop_vec;
            arg0->pos_y += 0xA8C;
            camutil_rotate_vec_y_mtx(arg0->yaw, arg0->local_rot_mtx, &sv, &sv);
            g_game_state.player_actor->yaw = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00;
            em_util_reset_local_rot_mtx(arg0);
            arg0->state.b.b2++;
        }
    case LICKER_CEIL_FALLING:
        arg0->anim_seq = 0x13000000;
        arg0->vel_y += 0x48;
        arg0->pos_y += arg0->vel_y;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if (arg0->pos_y + arg0->vel_y + 0x48 >= 0) {
            arg0->anim_seq = 0x13000000;
            arg0->state.b.b2++;
        }
        break;
    case LICKER_CEIL_LANDING:
        arg0->posture_mode = 4;
        arg0->pos_y = 0;
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->state.w = 0x01000000;
        }
        break;
    }
    arg0->frame_timer++;
}

void licker_state_wall_descend(EnemyWork *arg0, s32 arg1, s32 arg2) {
    s32 diff;
    s32 abs_diff;

    switch (arg0->state.bytes.step) {
    case LICKER_WALL_DESC_INIT:
        arg0->timer = 0;
        arg0->height_delta = 0;
        arg0->flags |= 0xC;
        arg0->col_flags |= 0x80;
        diff = arg0->wall_src_dir - arg0->wall_dst_dir;
        abs_diff = diff < 0 ? -diff : diff;
        if (abs_diff >= 2) {
            diff /= -3;
        }
        if (arg0->pos_y >= arg0->floor_y - 0x903) {
            if (arg0->pos_y > arg0->floor_y - 0x631 || arg0->pos_y < arg0->floor_y - 0x66D) {
                s32 tmp = (u16)arg0->pos_y + 0x64F;
                arg0->height_delta = arg0->floor_y - tmp;
                arg0->step_vel_y = arg0->height_delta / 22;
            } else {
                arg0->step_vel_y = 0;
                arg0->pos_y = arg0->floor_y - 0x64F;
            }
            arg0->anim_seq.word = (diff < 0 ? 0x1A000000 : 0x0C000000) | 0xF00;
            arg0->state.bytes.step += 1;
        } else {
            arg0->anim_seq.word = 0x1B000F00;
            if (diff < 0) {
                arg0->height_delta = 1;
            }
            arg0->state.bytes.step = 3;
            licker_set_floor_hitboxes(arg0);
            goto case_3;
        }
    case LICKER_WALL_DESC_DROP:
        if ((u16)(arg0->height_delta + 0x14) >= 0x29U) {
            arg0->height_delta -= arg0->step_vel_y;
            arg0->pos_y += arg0->step_vel_y;
        }
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            SVec sp10 = k_licker_wall_descend_vec;
            camutil_rotate_vec_y(arg0->wall_src_dir << 10, &sp10, &sp10);
            arg0->pos_x += sp10.x;
            arg0->pos_z += sp10.z;
            arg0->pos_y = 0;
            em_util_reset_local_rot_mtx(arg0);
            arg0->surface_mode = 0;
            arg0->yaw = arg0->wall_dst_dir << 10;
            arg0->state.bytes.step += 1;
        }
        break;
    case LICKER_WALL_DESC_SETTLE:
        arg0->anim_seq.bytes.anim_frame = 0;
        em_util_step_anim_sec_move_xz(arg0, 3, 3, 0);
        arg0->posture_mode = 4;
        arg0->combat_flags |= 2;
        arg0->timer++;
        arg0->flags &= ~0xC;
        arg0->col_flags &= 0x7F;
        if (arg0->timer >= 4) {
            arg0->state.word = 0x010E0000;
        }
        break;
    case LICKER_WALL_DESC_CLIMB_STEP:
    case_3:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, (arg0->height_delta << 16) | 0x100) != 0) {
            arg0->state.bytes.step = 0;
        }
        if (arg0->height_delta != 0) {
            actor_apply_surface_vel(arg0, 0x800, 0);
        } else {
            actor_apply_surface_vel(arg0, 0, 0);
        }
        break;
    }
}

void licker_state_combat_select(LickerCombatActor *arg0, s32 arg1, s32 arg2) {
    s32 a_zone;
    u32 d_zone;

    if (arg0->target->hp < 0 || arg0->state.bytes.main_state == 7) {
        arg0->state.word = 0x010E0000;
    } else if ((arg0->actor_flags & 0x10) && arg0->hp < 0x32 && !(actor_rand_u8() & 3)) {
        arg0->state.word = 0x01010000;
    } else {
        LickerCombatActor *tgt = arg0->target;
        s16 ang = (actor_atan2_xz(arg0->pos_x.half.lo, arg0->pos_z.half.lo, tgt->pos_x.half.lo, tgt->pos_z.half.lo) - arg0->yaw) & 0xFFF;

        if (ang >= 0x801) {
            ang = 0x1000 - ang;
        }
        a_zone = em_util_classify_range_4(ang, 0x100, 0x200, 0x600);
        d_zone = em_util_classify_range_4(arg0->target_dist, 0x9C4, 0x1194, 0x1964);
        switch (d_zone) {
        case LICKER_DIST_POINT_BLANK:
            switch ((s16)a_zone) {
            case LICKER_ANG_FRONT:
                if (arg0->attack_cooldown != 0) {
                    arg0->state.word = 0x01060000;
                } else if (actor_rand_u8() & 3) {
                    arg0->state.word = 0x01060000;
                } else {
                    arg0->state.word = 0x01090000;
                }
                break;
            case LICKER_ANG_FRONT_SIDE:
                if (arg0->attack_cooldown != 0) {
                    arg0->state.word = 0x01060000;
                } else if (actor_rand_u8() & 3) {
                    arg0->state.word = 0x01060000;
                } else {
                    arg0->state.word = 0x01090000;
                }
                break;
            case LICKER_ANG_SIDE:
            case LICKER_ANG_REAR:
                if (arg0->attack_cooldown != 0) {
                    arg0->state.word = 0x01060000;
                } else if (actor_rand_u8() & 3) {
                    arg0->state.word = 0x01020000;
                } else {
                    arg0->state.word = 0x01090000;
                }
                break;
            }
            break;
        case LICKER_DIST_CLOSE:
            switch ((s16)a_zone) {
            case LICKER_ANG_FRONT:
                if (arg0->attack_cooldown != 0) {
                    arg0->state.word = 0x01130000;
                } else {
                    if (arg0->target->hp >= 0x64) {
                        if ((actor_rand_u8() & 7) < 3U) {
                            arg0->state.word = 0x010A0000;
                        } else if (actor_rand_u8() & 2) {
                            arg0->state.word = 0x01130000;
                        } else {
                            arg0->state.word = 0x01080000;
                        }
                    }
                    if (arg0->target->hp < 0x64) {
                        if ((actor_rand_u8() & 7) < 2U) {
                            arg0->state.word = 0x010A0000;
                        } else {
                            arg0->state.word = 0x01080000;
                        }
                    }
                }
                break;
            case LICKER_ANG_FRONT_SIDE:
                if (arg0->attack_cooldown == 0) {
                    arg0->state.word = 0x01080000;
                } else if (actor_rand_u8() & 1) {
                    arg0->state.word = 0x01060000;
                } else {
                    arg0->state.word = 0x01130000;
                }
                break;
            case LICKER_ANG_SIDE:
            case LICKER_ANG_REAR:
                arg0->state.word = 0x01020000;
                break;
            }
            break;
        case LICKER_DIST_MID:
            switch ((s16)a_zone) {
            case LICKER_ANG_FRONT:
                if (arg0->combat_flags & 1) {
                    arg0->state.word = 0x01130000;
                } else {
                    if (arg0->target->hp >= 0x64) {
                        if ((actor_rand_u8() & 7) < 5U) {
                            arg0->state.word = 0x010A0000;
                        } else {
                            arg0->state.word = 0x01130000;
                        }
                    }
                    if (arg0->target->hp < 0x64) {
                        if ((actor_rand_u8() & 7) < 2U) {
                            arg0->state.word = 0x010A0000;
                        } else {
                            arg0->state.word = 0x01130000;
                        }
                    }
                }
                break;
            case LICKER_ANG_FRONT_SIDE:
                if (actor_rand_u8() & 3) {
                    arg0->state.word = 0x01130000;
                } else {
                    arg0->state.word = 0x01020000;
                }
                break;
            case LICKER_ANG_SIDE:
            case LICKER_ANG_REAR:
                arg0->state.word = 0x01140000;
                break;
            }
            break;
        case LICKER_DIST_FAR:
            if (arg0->target_dist < 0x2710U || arg0->alert_level != 2) {
                arg0->alert_level = 2;
                switch ((s16)a_zone) {
                case LICKER_ANG_FRONT:
                case LICKER_ANG_FRONT_SIDE:
                case LICKER_ANG_SIDE:
                    if (arg0->target->hp >= 0x64) {
                        if ((actor_rand_u8() & 7) < 5U) {
                            arg0->state.word = 0x010A0000;
                        } else {
                            arg0->state.word = 0x01140000;
                        }
                    }
                    if (arg0->target->hp < 0x64) {
                        if ((actor_rand_u8() & 7) < 2U) {
                            arg0->state.word = 0x010A0000;
                        } else {
                            arg0->state.word = 0x01140000;
                        }
                    }
                    break;
                case LICKER_ANG_REAR:
                    arg0->state.word = 0x010C0000;
                    break;
                }
            } else {
                arg0->state.word = 0x010C0000;
            }
            break;
        }
    }
    if (arg0->state.bytes.sub_state != 0xF) {
        k_licker_ai_state_tbl[arg0->state.bytes.sub_state](arg0, arg1, arg2);
    }
    arg0->combat_flags &= 0xFFFE;
}
