/* enemies/licker/em_licker_ceiling.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define LICKER_ANIM_CEIL_IDLE       RE2_BE4(0x03000000)
#define LICKER_ANIM_CEIL_DETACH     RE2_BE4(0x12000000)
#define LICKER_ANIM_CEIL_FALL       RE2_BE4(0x13000000)
#define LICKER_ANIM_WALL_DROP_L     RE2_BE4(0x1A000000)
#define LICKER_ANIM_WALL_DROP_R     RE2_BE4(0x0C000000)
#define LICKER_ANIM_WALL_CLIMB_STEP RE2_BE4(0x1B000F00)
#define LICKER_ANIM_BLEND_15        RE2_BE4(0x0F00)
#define LICKER_ANIM_STEP_FAST       0x0100
#define LICKER_CEIL_GRAVITY         0x48
#define LICKER_CEIL_DETACH_DROP_Y   0xA8C
#define LICKER_WALL_DROP_MAX_H      0x903
#define LICKER_WALL_DROP_SNAP_LO    0x631
#define LICKER_WALL_DROP_SNAP_HI    0x66D
#define LICKER_WALL_DROP_NOMINAL_H  0x64F
#define LICKER_WALL_DROP_FRAMES     22
#define LICKER_WALL_DELTA_TOL_OFF   0x14
#define LICKER_WALL_DELTA_TOL_SPAN  0x29U
#define LICKER_WALL_MOVE_FLAGS      (BE_FLAG_COLLIDE | BE_FLAG_DAMAGEABLE)
#define LICKER_WALL_COL_LOCK_BIT    S8_SIGN_BIT
#define LICKER_WALL_COL_UNLOCK_MASK BIT_MASK_7
#define LICKER_COMBAT_FLAG_LOCK     0x0001
#define LICKER_COMBAT_FLAG_AIR      0x0002
#define LICKER_COMBAT_CLEAR_LOCK    0xFFFE
#define LICKER_ACTOR_FLAG_FLEEABLE  0x0010
#define LICKER_HP_FLEE_THRESH       0x32
#define LICKER_TARGET_HP_HIGH       0x64
#define LICKER_ANG_WRAP_HALF_PLUS1  0x801
#define LICKER_DIST_THRESH_CLOSE    0x9C4
#define LICKER_DIST_THRESH_MID      0x1194
#define LICKER_DIST_THRESH_FAR      0x1964
#define LICKER_DIST_MAX_CHASE       0x2710U
#define LICKER_SUB_COMBAT_SELECT    0x0F

#define LICKER_RTN_FLOOR_IDLE       RE2_RTN_MOVE_0
#define LICKER_RTN_RETREAT          RE2_RTN_MOVE_1
#define LICKER_RTN_TURN             RE2_RTN_MOVE_2
#define LICKER_RTN_CLAW_SLASH       RE2_BE4(0x01060000)
#define LICKER_RTN_TONGUE_STAB      RE2_BE4(0x01080000)
#define LICKER_RTN_BACKSTEP         RE2_BE4(0x01090000)
#define LICKER_RTN_LEAP_ATTACK      RE2_BE4(0x010A0000)
#define LICKER_RTN_STALK            RE2_BE4(0x010C0000)
#define LICKER_RTN_SEARCH           RE2_BE4(0x010E0000)
#define LICKER_RTN_STRAFE           RE2_BE4(0x01130000)
#define LICKER_RTN_RUN_PURSUIT      RE2_BE4(0x01140000)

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
            RE2_BE_PAIR(s16 hi, s16 lo);
        } half;
    } pos_x;
    u8 pad_c[4];
    union {
        s32 word;
        struct {
            RE2_BE_PAIR(s16 hi, s16 lo);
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
    RE2_PTR_CELL(LickerCombatActor) target;
    u16 combat_flags;
    u8 attack_cooldown;
};

extern Re2GameState g_game_state;
extern SVECTOR k_licker_ceiling_drop_vec;
extern SVec k_licker_wall_descend_vec;
typedef void (*k_licker_ai_state_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_licker_ai_state_tbl_PcFn) k_licker_ai_state_tbl[];

extern void camutil_rotate_vec_y_mtx(s32, void *, void *, void *);
extern s32 *licker_sense_target_floor(Work *);
extern void actor_apply_surface_vel(void *, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern s32 em_util_step_anim_sec_move_xz(void *, s32, s32, s32);
extern void camutil_rotate_vec_y(s16, SVec *, SVec *);
extern void licker_set_floor_hitboxes(void *);
extern u32 actor_rand_u8(void);
extern s32 em_util_classify_range_4(u32, u32, u32, u32);
extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern void em_util_reset_local_rot_mtx(void *);
extern s32 skelanim_step_mtx_keyframe(void *, void *, void *, u32);

void licker_state_ceiling_drop(Work *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->state.b.b2) {
    case LICKER_CEIL_INIT:
        actor->anim_seq = LICKER_ANIM_CEIL_IDLE;
        actor->surface_mode = 0;
        actor->posture_mode = 0;
        actor->vel_y = 0;
        actor->combat_flags |= LICKER_COMBAT_FLAG_AIR;
        actor->state.b.b2++;
    case LICKER_CEIL_WAIT_ALERT:
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), FX_ONE);
        if (actor->alert_level == 2 || (actor->target_actor = (s32)RE2_PTR_ADDR(licker_sense_target_floor(actor))) != 0) {
            actor->posture_mode = 5;
            actor->anim_seq = LICKER_ANIM_CEIL_DETACH;
            actor->frame_timer = -1;
            actor->state.b.b2++;
        }
        break;
    case LICKER_CEIL_DETACH:
        actor->vel_y += LICKER_CEIL_GRAVITY;
        actor->pos_y += actor->vel_y;
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), FX_ONE) != 0) {
            actor->anim_seq = LICKER_ANIM_CEIL_FALL;
            actor->state.b.b2++;
        }
        break;
    case LICKER_CEIL_ORIENT_FALL:
        {
            SVECTOR sv = k_licker_ceiling_drop_vec;
            actor->pos_y += LICKER_CEIL_DETACH_DROP_Y;
            camutil_rotate_vec_y_mtx(actor->yaw, RE2_PTR(void, actor->local_rot_mtx), &sv, &sv);
            RE2_PTR_GET(g_game_state.cur_actor_ptr, Work)->yaw = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + ANGLE_22_5) & ANGLE_270;
            em_util_reset_local_rot_mtx(actor);
            actor->state.b.b2++;
        }
    case LICKER_CEIL_FALLING:
        actor->anim_seq = LICKER_ANIM_CEIL_FALL;
        actor->vel_y += LICKER_CEIL_GRAVITY;
        actor->pos_y += actor->vel_y;
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), FX_ONE);
        if (actor->pos_y + actor->vel_y + LICKER_CEIL_GRAVITY >= 0) {
            actor->anim_seq = LICKER_ANIM_CEIL_FALL;
            actor->state.b.b2++;
        }
        break;
    case LICKER_CEIL_LANDING:
        actor->posture_mode = 4;
        actor->pos_y = 0;
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), FX_ONE) != 0) {
            actor->state.w = LICKER_RTN_FLOOR_IDLE;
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
        actor->flags |= LICKER_WALL_MOVE_FLAGS;
        actor->col_flags |= LICKER_WALL_COL_LOCK_BIT;
        diff = actor->wall_src_dir - actor->wall_dst_dir;
        abs_diff = diff < 0 ? -diff : diff;
        if (abs_diff >= 2) {
            diff /= -3;
        }
        if (actor->pos_y >= actor->floor_y - LICKER_WALL_DROP_MAX_H) {
            if (actor->pos_y > actor->floor_y - LICKER_WALL_DROP_SNAP_LO || actor->pos_y < actor->floor_y - LICKER_WALL_DROP_SNAP_HI) {
                s32 tmp = (u16)actor->pos_y + LICKER_WALL_DROP_NOMINAL_H;
                actor->height_delta = actor->floor_y - tmp;
                actor->step_vel_y = actor->height_delta / LICKER_WALL_DROP_FRAMES;
            } else {
                actor->step_vel_y = 0;
                actor->pos_y = actor->floor_y - LICKER_WALL_DROP_NOMINAL_H;
            }
            actor->anim_seq.word = (diff < 0 ? LICKER_ANIM_WALL_DROP_L : LICKER_ANIM_WALL_DROP_R) | LICKER_ANIM_BLEND_15;
            actor->state.bytes.step += 1;
        } else {
            actor->anim_seq.word = LICKER_ANIM_WALL_CLIMB_STEP;
            if (diff < 0) {
                actor->height_delta = 1;
            }
            actor->state.bytes.step = LICKER_WALL_DESC_CLIMB_STEP;
            licker_set_floor_hitboxes(actor);
            goto case_3;
        }
    case LICKER_WALL_DESC_DROP:
        if ((u16)(actor->height_delta + LICKER_WALL_DELTA_TOL_OFF) >= LICKER_WALL_DELTA_TOL_SPAN) {
            actor->height_delta -= actor->step_vel_y;
            actor->pos_y += actor->step_vel_y;
        }
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_FAST) != 0) {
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
        actor->combat_flags |= LICKER_COMBAT_FLAG_AIR;
        actor->timer++;
        actor->flags &= ~LICKER_WALL_MOVE_FLAGS;
        actor->col_flags &= LICKER_WALL_COL_UNLOCK_MASK;
        if (actor->timer >= 4) {
            actor->state.word = LICKER_RTN_SEARCH;
        }
        break;
    case LICKER_WALL_DESC_CLIMB_STEP:
    case_3:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), (actor->height_delta << 16) | LICKER_ANIM_STEP_FAST) != 0) {
            actor->state.bytes.step = 0;
        }
        if (actor->height_delta != 0) {
            actor_apply_surface_vel(actor, ANGLE_180, 0);
        } else {
            actor_apply_surface_vel(actor, 0, 0);
        }
        break;
    }
}

void licker_state_combat_select(LickerCombatActor *actor, s32 anim_hdr, s32 anim_data) {
    s32 a_zone;
    u32 d_zone;

    if (RE2_PTR_GET(actor->target, LickerCombatActor)->hp < 0 || actor->state.bytes.main_state == RE2_ROUTINE_SPECIAL) {
        actor->state.word = LICKER_RTN_SEARCH;
    } else if ((actor->actor_flags & LICKER_ACTOR_FLAG_FLEEABLE) && actor->hp < LICKER_HP_FLEE_THRESH && !(actor_rand_u8() & 3)) {
        actor->state.word = LICKER_RTN_RETREAT;
    } else {
        LickerCombatActor *tgt = RE2_PTR_GET(actor->target, LickerCombatActor);
        s16 ang = (actor_atan2_xz(actor->pos_x.half.lo, actor->pos_z.half.lo, tgt->pos_x.half.lo, tgt->pos_z.half.lo) - actor->yaw) & ANGLE_MASK;

        if (ang >= LICKER_ANG_WRAP_HALF_PLUS1) {
            ang = ANGLE_360 - ang;
        }
        a_zone = em_util_classify_range_4(ang, ANGLE_22_5, ANGLE_45, ANGLE_135);
        d_zone = em_util_classify_range_4(actor->target_dist, LICKER_DIST_THRESH_CLOSE, LICKER_DIST_THRESH_MID, LICKER_DIST_THRESH_FAR);
        switch (d_zone) {
        case LICKER_DIST_POINT_BLANK:
            switch ((s16)a_zone) {
            case LICKER_ANG_FRONT:
                if (actor->attack_cooldown != 0) {
                    actor->state.word = LICKER_RTN_CLAW_SLASH;
                } else if (actor_rand_u8() & 3) {
                    actor->state.word = LICKER_RTN_CLAW_SLASH;
                } else {
                    actor->state.word = LICKER_RTN_BACKSTEP;
                }
                break;
            case LICKER_ANG_FRONT_SIDE:
                if (actor->attack_cooldown != 0) {
                    actor->state.word = LICKER_RTN_CLAW_SLASH;
                } else if (actor_rand_u8() & 3) {
                    actor->state.word = LICKER_RTN_CLAW_SLASH;
                } else {
                    actor->state.word = LICKER_RTN_BACKSTEP;
                }
                break;
            case LICKER_ANG_SIDE:
            case LICKER_ANG_REAR:
                if (actor->attack_cooldown != 0) {
                    actor->state.word = LICKER_RTN_CLAW_SLASH;
                } else if (actor_rand_u8() & 3) {
                    actor->state.word = LICKER_RTN_TURN;
                } else {
                    actor->state.word = LICKER_RTN_BACKSTEP;
                }
                break;
            }
            break;
        case LICKER_DIST_CLOSE:
            switch ((s16)a_zone) {
            case LICKER_ANG_FRONT:
                if (actor->attack_cooldown != 0) {
                    actor->state.word = LICKER_RTN_STRAFE;
                } else {
                    if (RE2_PTR_GET(actor->target, LickerCombatActor)->hp >= LICKER_TARGET_HP_HIGH) {
                        if ((actor_rand_u8() & 7) < 3U) {
                            actor->state.word = LICKER_RTN_LEAP_ATTACK;
                        } else if (actor_rand_u8() & 2) {
                            actor->state.word = LICKER_RTN_STRAFE;
                        } else {
                            actor->state.word = LICKER_RTN_TONGUE_STAB;
                        }
                    }
                    if (RE2_PTR_GET(actor->target, LickerCombatActor)->hp < LICKER_TARGET_HP_HIGH) {
                        if ((actor_rand_u8() & 7) < 2U) {
                            actor->state.word = LICKER_RTN_LEAP_ATTACK;
                        } else {
                            actor->state.word = LICKER_RTN_TONGUE_STAB;
                        }
                    }
                }
                break;
            case LICKER_ANG_FRONT_SIDE:
                if (actor->attack_cooldown == 0) {
                    actor->state.word = LICKER_RTN_TONGUE_STAB;
                } else if (actor_rand_u8() & 1) {
                    actor->state.word = LICKER_RTN_CLAW_SLASH;
                } else {
                    actor->state.word = LICKER_RTN_STRAFE;
                }
                break;
            case LICKER_ANG_SIDE:
            case LICKER_ANG_REAR:
                actor->state.word = LICKER_RTN_TURN;
                break;
            }
            break;
        case LICKER_DIST_MID:
            switch ((s16)a_zone) {
            case LICKER_ANG_FRONT:
                if (actor->combat_flags & LICKER_COMBAT_FLAG_LOCK) {
                    actor->state.word = LICKER_RTN_STRAFE;
                } else {
                    if (RE2_PTR_GET(actor->target, LickerCombatActor)->hp >= LICKER_TARGET_HP_HIGH) {
                        if ((actor_rand_u8() & 7) < 5U) {
                            actor->state.word = LICKER_RTN_LEAP_ATTACK;
                        } else {
                            actor->state.word = LICKER_RTN_STRAFE;
                        }
                    }
                    if (RE2_PTR_GET(actor->target, LickerCombatActor)->hp < LICKER_TARGET_HP_HIGH) {
                        if ((actor_rand_u8() & 7) < 2U) {
                            actor->state.word = LICKER_RTN_LEAP_ATTACK;
                        } else {
                            actor->state.word = LICKER_RTN_STRAFE;
                        }
                    }
                }
                break;
            case LICKER_ANG_FRONT_SIDE:
                if (actor_rand_u8() & 3) {
                    actor->state.word = LICKER_RTN_STRAFE;
                } else {
                    actor->state.word = LICKER_RTN_TURN;
                }
                break;
            case LICKER_ANG_SIDE:
            case LICKER_ANG_REAR:
                actor->state.word = LICKER_RTN_RUN_PURSUIT;
                break;
            }
            break;
        case LICKER_DIST_FAR:
            if (actor->target_dist < LICKER_DIST_MAX_CHASE || actor->alert_level != 2) {
                actor->alert_level = 2;
                switch ((s16)a_zone) {
                case LICKER_ANG_FRONT:
                case LICKER_ANG_FRONT_SIDE:
                case LICKER_ANG_SIDE:
                    if (RE2_PTR_GET(actor->target, LickerCombatActor)->hp >= LICKER_TARGET_HP_HIGH) {
                        if ((actor_rand_u8() & 7) < 5U) {
                            actor->state.word = LICKER_RTN_LEAP_ATTACK;
                        } else {
                            actor->state.word = LICKER_RTN_RUN_PURSUIT;
                        }
                    }
                    if (RE2_PTR_GET(actor->target, LickerCombatActor)->hp < LICKER_TARGET_HP_HIGH) {
                        if ((actor_rand_u8() & 7) < 2U) {
                            actor->state.word = LICKER_RTN_LEAP_ATTACK;
                        } else {
                            actor->state.word = LICKER_RTN_RUN_PURSUIT;
                        }
                    }
                    break;
                case LICKER_ANG_REAR:
                    actor->state.word = LICKER_RTN_STALK;
                    break;
                }
            } else {
                actor->state.word = LICKER_RTN_STALK;
            }
            break;
        }
    }
    if (actor->state.bytes.sub_state != LICKER_SUB_COMBAT_SELECT) {
        RE2_FPTR_GET(k_licker_ai_state_tbl[actor->state.bytes.sub_state], k_licker_ai_state_tbl_PcFn)(actor, anim_hdr, anim_data);
    }
    actor->combat_flags &= LICKER_COMBAT_CLEAR_LOCK;
}
