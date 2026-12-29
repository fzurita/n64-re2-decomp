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

void licker_state_ceiling_drop(Work *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->state.b.b2) {
    case LICKER_CEIL_INIT:
        actor->anim_seq = 0x03000000;
        actor->surface_mode = 0;
        actor->posture_mode = 0;
        actor->vel_y = 0;
        actor->combat_flags |= 2;
        actor->state.b.b2++;
    case LICKER_CEIL_WAIT_ALERT:
        skelanim_step_mtx_keyframe(actor, anim_hdr, anim_data, 0x1000);
        if (actor->alert_level == 2 || (actor->target_actor = licker_sense_target_floor(actor)) != 0) {
            actor->posture_mode = 5;
            actor->anim_seq = 0x12000000;
            actor->frame_timer = -1;
            actor->state.b.b2++;
        }
        break;
    case LICKER_CEIL_DETACH:
        actor->vel_y += 0x48;
        actor->pos_y += actor->vel_y;
        if (skelanim_step_mtx_keyframe(actor, anim_hdr, anim_data, 0x1000) != 0) {
            actor->anim_seq = 0x13000000;
            actor->state.b.b2++;
        }
        break;
    case LICKER_CEIL_ORIENT_FALL:
        {
            SVECTOR sv = k_licker_ceiling_drop_vec;
            actor->pos_y += 0xA8C;
            camutil_rotate_vec_y_mtx(actor->yaw, actor->local_rot_mtx, &sv, &sv);
            g_game_state.player_actor->yaw = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00;
            em_util_reset_local_rot_mtx(actor);
            actor->state.b.b2++;
        }
    case LICKER_CEIL_FALLING:
        actor->anim_seq = 0x13000000;
        actor->vel_y += 0x48;
        actor->pos_y += actor->vel_y;
        skelanim_step_mtx_keyframe(actor, anim_hdr, anim_data, 0x1000);
        if (actor->pos_y + actor->vel_y + 0x48 >= 0) {
            actor->anim_seq = 0x13000000;
            actor->state.b.b2++;
        }
        break;
    case LICKER_CEIL_LANDING:
        actor->posture_mode = 4;
        actor->pos_y = 0;
        if (skelanim_step_mtx_keyframe(actor, anim_hdr, anim_data, 0x1000) != 0) {
            actor->state.w = 0x01000000;
        }
        break;
    }
    actor->frame_timer++;
}

void licker_state_wall_descend(EnemyWork *actor, s32 anim_hdr, s32 anim_data) {
    s32 diff;
    s32 abs_diff;

    switch (actor->state.bytes.step) {
    case LICKER_WALL_DESC_INIT:
        actor->timer = 0;
        actor->height_delta = 0;
        actor->flags |= 0xC;
        actor->col_flags |= 0x80;
        diff = actor->wall_src_dir - actor->wall_dst_dir;
        abs_diff = diff < 0 ? -diff : diff;
        if (abs_diff >= 2) {
            diff /= -3;
        }
        if (actor->pos_y >= actor->floor_y - 0x903) {
            if (actor->pos_y > actor->floor_y - 0x631 || actor->pos_y < actor->floor_y - 0x66D) {
                s32 tmp = (u16)actor->pos_y + 0x64F;
                actor->height_delta = actor->floor_y - tmp;
                actor->step_vel_y = actor->height_delta / 22;
            } else {
                actor->step_vel_y = 0;
                actor->pos_y = actor->floor_y - 0x64F;
            }
            actor->anim_seq.word = (diff < 0 ? 0x1A000000 : 0x0C000000) | 0xF00;
            actor->state.bytes.step += 1;
        } else {
            actor->anim_seq.word = 0x1B000F00;
            if (diff < 0) {
                actor->height_delta = 1;
            }
            actor->state.bytes.step = 3;
            licker_set_floor_hitboxes(actor);
            goto case_3;
        }
    case LICKER_WALL_DESC_DROP:
        if ((u16)(actor->height_delta + 0x14) >= 0x29U) {
            actor->height_delta -= actor->step_vel_y;
            actor->pos_y += actor->step_vel_y;
        }
        if (skelanim_step_mtx_keyframe(actor, anim_hdr, anim_data, 0x100) != 0) {
            SVec drop_ofs = k_licker_wall_descend_vec;
            camutil_rotate_vec_y(actor->wall_src_dir << 10, &drop_ofs, &drop_ofs);
            actor->pos_x += drop_ofs.x;
            actor->pos_z += drop_ofs.z;
            actor->pos_y = 0;
            em_util_reset_local_rot_mtx(actor);
            actor->surface_mode = 0;
            actor->yaw = actor->wall_dst_dir << 10;
            actor->state.bytes.step += 1;
        }
        break;
    case LICKER_WALL_DESC_SETTLE:
        actor->anim_seq.bytes.anim_frame = 0;
        em_util_step_anim_sec_move_xz(actor, 3, 3, 0);
        actor->posture_mode = 4;
        actor->combat_flags |= 2;
        actor->timer++;
        actor->flags &= ~0xC;
        actor->col_flags &= 0x7F;
        if (actor->timer >= 4) {
            actor->state.word = 0x010E0000;
        }
        break;
    case LICKER_WALL_DESC_CLIMB_STEP:
    case_3:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_mtx_keyframe(actor, anim_hdr, anim_data, (actor->height_delta << 16) | 0x100) != 0) {
            actor->state.bytes.step = 0;
        }
        if (actor->height_delta != 0) {
            actor_apply_surface_vel(actor, 0x800, 0);
        } else {
            actor_apply_surface_vel(actor, 0, 0);
        }
        break;
    }
}

void licker_state_combat_select(LickerCombatActor *actor, s32 anim_hdr, s32 anim_data) {
    s32 a_zone;
    u32 d_zone;

    if (actor->target->hp < 0 || actor->state.bytes.main_state == 7) {
        actor->state.word = 0x010E0000;
    } else if ((actor->actor_flags & 0x10) && actor->hp < 0x32 && !(actor_rand_u8() & 3)) {
        actor->state.word = 0x01010000;
    } else {
        LickerCombatActor *tgt = actor->target;
        s16 ang = (actor_atan2_xz(actor->pos_x.half.lo, actor->pos_z.half.lo, tgt->pos_x.half.lo, tgt->pos_z.half.lo) - actor->yaw) & 0xFFF;

        if (ang >= 0x801) {
            ang = 0x1000 - ang;
        }
        a_zone = em_util_classify_range_4(ang, 0x100, 0x200, 0x600);
        d_zone = em_util_classify_range_4(actor->target_dist, 0x9C4, 0x1194, 0x1964);
        switch (d_zone) {
        case LICKER_DIST_POINT_BLANK:
            switch ((s16)a_zone) {
            case LICKER_ANG_FRONT:
                if (actor->attack_cooldown != 0) {
                    actor->state.word = 0x01060000;
                } else if (actor_rand_u8() & 3) {
                    actor->state.word = 0x01060000;
                } else {
                    actor->state.word = 0x01090000;
                }
                break;
            case LICKER_ANG_FRONT_SIDE:
                if (actor->attack_cooldown != 0) {
                    actor->state.word = 0x01060000;
                } else if (actor_rand_u8() & 3) {
                    actor->state.word = 0x01060000;
                } else {
                    actor->state.word = 0x01090000;
                }
                break;
            case LICKER_ANG_SIDE:
            case LICKER_ANG_REAR:
                if (actor->attack_cooldown != 0) {
                    actor->state.word = 0x01060000;
                } else if (actor_rand_u8() & 3) {
                    actor->state.word = 0x01020000;
                } else {
                    actor->state.word = 0x01090000;
                }
                break;
            }
            break;
        case LICKER_DIST_CLOSE:
            switch ((s16)a_zone) {
            case LICKER_ANG_FRONT:
                if (actor->attack_cooldown != 0) {
                    actor->state.word = 0x01130000;
                } else {
                    if (actor->target->hp >= 0x64) {
                        if ((actor_rand_u8() & 7) < 3U) {
                            actor->state.word = 0x010A0000;
                        } else if (actor_rand_u8() & 2) {
                            actor->state.word = 0x01130000;
                        } else {
                            actor->state.word = 0x01080000;
                        }
                    }
                    if (actor->target->hp < 0x64) {
                        if ((actor_rand_u8() & 7) < 2U) {
                            actor->state.word = 0x010A0000;
                        } else {
                            actor->state.word = 0x01080000;
                        }
                    }
                }
                break;
            case LICKER_ANG_FRONT_SIDE:
                if (actor->attack_cooldown == 0) {
                    actor->state.word = 0x01080000;
                } else if (actor_rand_u8() & 1) {
                    actor->state.word = 0x01060000;
                } else {
                    actor->state.word = 0x01130000;
                }
                break;
            case LICKER_ANG_SIDE:
            case LICKER_ANG_REAR:
                actor->state.word = 0x01020000;
                break;
            }
            break;
        case LICKER_DIST_MID:
            switch ((s16)a_zone) {
            case LICKER_ANG_FRONT:
                if (actor->combat_flags & 1) {
                    actor->state.word = 0x01130000;
                } else {
                    if (actor->target->hp >= 0x64) {
                        if ((actor_rand_u8() & 7) < 5U) {
                            actor->state.word = 0x010A0000;
                        } else {
                            actor->state.word = 0x01130000;
                        }
                    }
                    if (actor->target->hp < 0x64) {
                        if ((actor_rand_u8() & 7) < 2U) {
                            actor->state.word = 0x010A0000;
                        } else {
                            actor->state.word = 0x01130000;
                        }
                    }
                }
                break;
            case LICKER_ANG_FRONT_SIDE:
                if (actor_rand_u8() & 3) {
                    actor->state.word = 0x01130000;
                } else {
                    actor->state.word = 0x01020000;
                }
                break;
            case LICKER_ANG_SIDE:
            case LICKER_ANG_REAR:
                actor->state.word = 0x01140000;
                break;
            }
            break;
        case LICKER_DIST_FAR:
            if (actor->target_dist < 0x2710U || actor->alert_level != 2) {
                actor->alert_level = 2;
                switch ((s16)a_zone) {
                case LICKER_ANG_FRONT:
                case LICKER_ANG_FRONT_SIDE:
                case LICKER_ANG_SIDE:
                    if (actor->target->hp >= 0x64) {
                        if ((actor_rand_u8() & 7) < 5U) {
                            actor->state.word = 0x010A0000;
                        } else {
                            actor->state.word = 0x01140000;
                        }
                    }
                    if (actor->target->hp < 0x64) {
                        if ((actor_rand_u8() & 7) < 2U) {
                            actor->state.word = 0x010A0000;
                        } else {
                            actor->state.word = 0x01140000;
                        }
                    }
                    break;
                case LICKER_ANG_REAR:
                    actor->state.word = 0x010C0000;
                    break;
                }
            } else {
                actor->state.word = 0x010C0000;
            }
            break;
        }
    }
    if (actor->state.bytes.sub_state != 0xF) {
        k_licker_ai_state_tbl[actor->state.bytes.sub_state](actor, anim_hdr, anim_data);
    }
    actor->combat_flags &= 0xFFFE;
}
