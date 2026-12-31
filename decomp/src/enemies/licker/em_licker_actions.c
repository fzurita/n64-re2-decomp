/* enemies/licker/em_licker_actions.c (12 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"

#define LICKER_RTN_RELAX            RE2_BE4(0x01040000)
#define LICKER_RTN_RUSH             RE2_BE4(0x01050000)
#define LICKER_RTN_LEAP             RE2_BE4(0x01080000)
#define LICKER_RTN_MELEE            RE2_BE4(0x01090000)
#define LICKER_RTN_JUMP_ATK         RE2_BE4(0x010A0000)
#define LICKER_RTN_LISTEN_ALERT     RE2_BE4(0x010E0000)
#define LICKER_RTN_DECIDE_COMBAT    RE2_BE4(0x010F0000)
#define LICKER_RTN_EVADE            RE2_BE4(0x01130000)
#define LICKER_RTN_CHASE_FAST       RE2_BE4(0x01140000)

#define LICKER_ANIM_CRAWL_SLOW      RE2_BE4(0x01001F00)
#define LICKER_ANIM_CRAWL_FAST      RE2_BE4(0x01000F00)
#define LICKER_ANIM_TURN            RE2_BE4(0x02000F00)
#define LICKER_ANIM_IDLE_PATROL     RE2_BE4(0x03002F00)
#define LICKER_ANIM_LISTEN          RE2_BE4(0x04000F00)
#define LICKER_ANIM_LISTEN_END      RE2_BE4(0x04000300)
#define LICKER_ANIM_RELAX           RE2_BE4(0x05000F00)
#define LICKER_ANIM_CROUCH          RE2_BE4(0x06000F00)
#define LICKER_ANIM_STRAFE_START    RE2_BE4(0x06050300)
#define LICKER_ANIM_TONGUE          RE2_BE4(0x07000300)
#define LICKER_ANIM_CLAW            RE2_BE4(0x15000300)
#define LICKER_ANIM_EVADE           RE2_BE4(0x1E000F00)

#define LICKER_SUBSTEP_1            RE2_BE2(0x100)
#define LICKER_SUBSTEP_2            RE2_BE2(0x200)
#define LICKER_SUBSTEP_3            RE2_BE2(0x300)
#define LICKER_SUBSTEP_4            RE2_BE2(0x400)

#define LICKER_ANIM_RATE_IDLE       0x55
#define LICKER_ANIM_RATE_PATROL     0x80
#define LICKER_ANIM_RATE_NORMAL     0x100
#define LICKER_ANIM_RATE_FAST       0x400
#define LICKER_ANIM_RATE_BLEND_NORM 0x10100
#define LICKER_ANIM_RATE_BLEND_FAST 0x10400

#define LICKER_AI_FLG_ACTIVE_CLR    0xFFFD
#define LICKER_ANIM_INTERP_DEFAULT  0xF
#define LICKER_TURN_STEP_WALL_AVOID 0xC
#define LICKER_TURN_STEP_SLOW       0x10
#define LICKER_TURN_STEP_CROUCH     0x20
#define LICKER_TURN_STEP_EVADE      0x32
#define LICKER_TURN_STEP_STRAFE     0x40
#define LICKER_TURN_STEP_TURN       0x60
#define LICKER_ANGLE_CONE_CLAW      0x154
#define LICKER_ANGLE_CONE_STALK     0x300

#define LICKER_DIST_MELEE_U         0x7D0U
#define LICKER_DIST_EVADE_ABORT_U   0x898U
#define LICKER_DIST_STRAFE_CLOSE_U  0x9C4U
#define LICKER_DIST_CLAW_REACH_U    0xAF0U
#define LICKER_DIST_RUSH_MID        0xFA0
#define LICKER_DIST_RUSH_MID_U      0xFA0U
#define LICKER_DIST_STALK_FAR_U     0xFA1U
#define LICKER_DIST_STRAFE_MAX_U    0x1F41U

#define LICKER_RUSH_VEL_X           0x28
#define LICKER_RUSH_SEARCH_LIMIT_U  0x79U
#define LICKER_RUSH_CHASE_LIMIT_U   0x21U
#define LICKER_STALK_PL_LOW_HP      0x64
#define LICKER_STALK_END_FRAME      0x2E
#define LICKER_TONGUE_HIT_START     0x11
#define LICKER_ESP_TONGUE_SPIT      0x141800
#define LICKER_ESP_CLAW_BLOOD       0x2400
#define LICKER_CLAW_BLOOD_Y_OFS     0xC8
#define LICKER_DMG_TONGUE           0x19
#define LICKER_DMG_CLAW             0xF
#define LICKER_ATK_COOLDOWN         0x28
#define LICKER_RUMBLE_TONGUE_DUR    0x32
#define LICKER_RUMBLE_TONGUE_CH_B   0xA
#define LICKER_RUMBLE_TONGUE_AMP_B  0x8C
#define LICKER_RUMBLE_CLAW_CH       0xB
#define LICKER_RUMBLE_CLAW_AMP      0xC8
#define LICKER_RUMBLE_CLAW_DUR      0x28
#define LICKER_LISTEN_SENSE_DELAY_U 0xBU
#define LICKER_EVADE_WALL_LIMIT     0x15
#define LICKER_EVADE_TIMEOUT        0xB4

typedef enum LickerAlertMode {
    LICKER_ALERT_LISTEN  = 1,
    LICKER_ALERT_SPOTTED = 2
} LickerAlertMode;

typedef enum LickerPatrolStep {
    LICKER_PATROL_IDLE_INIT  = 0,
    LICKER_PATROL_IDLE       = 1,
    LICKER_PATROL_TRANSITION = 2,
    LICKER_PATROL_IDLE_AGAIN = 3,
    LICKER_PATROL_CRAWL      = 4
} LickerPatrolStep;

typedef enum LickerTurnStep {
    LICKER_TURN_INIT       = 0,
    LICKER_TURN_ACTIVE     = 1,
    LICKER_TURN_PAUSE_INIT = 2,
    LICKER_TURN_PAUSE      = 3
} LickerTurnStep;

typedef enum LickerCrouchStep {
    LICKER_CROUCH_INIT = 0,
    LICKER_CROUCH_PLAY = 1
} LickerCrouchStep;

typedef enum LickerRelaxStep {
    LICKER_RELAX_INIT = 0,
    LICKER_RELAX_PLAY = 1
} LickerRelaxStep;

typedef enum LickerRushStep {
    LICKER_RUSH_INIT   = 0,
    LICKER_RUSH_SEARCH = 1,
    LICKER_RUSH_CHASE  = 2
} LickerRushStep;

typedef enum LickerStalkStep {
    LICKER_STALK_INIT = 0,
    LICKER_STALK_MOVE = 1
} LickerStalkStep;

typedef enum LickerTongueStep {
    LICKER_TONGUE_PREPARE = 0,
    LICKER_TONGUE_START   = 1,
    LICKER_TONGUE_STRIKE  = 2,
    LICKER_TONGUE_RETRACT = 3
} LickerTongueStep;

typedef enum LickerClawStep {
    LICKER_CLAW_PREPARE = 0,
    LICKER_CLAW_START   = 1,
    LICKER_CLAW_SWING   = 2
} LickerClawStep;

typedef enum LickerStrafeStep {
    LICKER_STRAFE_INIT   = 0,
    LICKER_STRAFE_ENTER  = 1,
    LICKER_STRAFE_CIRCLE = 2,
    LICKER_STRAFE_PAUSE  = 3
} LickerStrafeStep;

typedef enum LickerListenStep {
    LICKER_LISTEN_INIT = 0,
    LICKER_LISTEN_WAIT = 1,
    LICKER_LISTEN_END  = 2
} LickerListenStep;

typedef enum LickerReposStep {
    LICKER_REPOS_INIT  = 0,
    LICKER_REPOS_CRAWL = 1
} LickerReposStep;

typedef enum LickerEvadeStep {
    LICKER_EVADE_INIT = 0,
    LICKER_EVADE_RUN  = 1
} LickerEvadeStep;

typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x1E0];
    s32 anim_state;
    u8 pad1EC[0xC9];
    u8 alert_mode;
    u8 pad2B6[0xE];
    s32 target_actor;
    u16 ai_flags;
    u8 pad2CA[2];
    s8 wall_avoid_dir;
    u8 pad2CD;
    s8 posture_mode;
} Work;
typedef union {
    u32 w;
    struct {
        u8 b0;
        u8 b1;
        u8 b2;
        u8 b3;
    } b;
} U32Parts;
typedef struct {
    /* 0x000 */ u32 flags;
    /* 0x004 */ U32Parts state;
    /* 0x008 */ u8 pad08[0x1E0];
    /* 0x1E8 */ U32Parts anim_state;
    /* 0x1EC */ u8 pad1EC[0xA0];
    /* 0x28C */ u32 target_dist;
    /* 0x290 */ u8 pad290[0x34];
    /* 0x2C4 */ RE2_PTR_CELL(Re2Actor) target_actor;
    /* 0x2C8 */ u16 ai_flags;
    /* 0x2CA */ u8 attack_cooldown;
    /* 0x2CB */ u8 pad2CB[0x3];
    /* 0x2CE */ u8 posture_mode;
} LickerStalkWork;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u16 h0;
            s16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x144];
    s32 col_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    u8 pad1E2[2];
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[8];
    s16 action_timer;
    s16 wall_contact_timer;
    u8 pad1F8[0x68];
    s16 home_x;
    s16 home_z;
    u8 pad264[0x28];
    u32 target_dist;
    u8 pad290[0x25];
    s8 alert_mode;
    u8 pad2B6[0xE];
    RE2_PTR_CELL(Re2Actor) target_actor;
    u16 ai_flags;
    u8 attack_cooldown;
    u8 pad2CB;
    s8 wall_avoid_dir;
    u8 pad2CD;
    s8 posture_mode;
} LickerActionWork;
typedef struct {
    s16 x, y, z, pad;
} SVec;
typedef struct EnemyWork EnemyWork;
struct EnemyWork {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            union {
                s16 half;
                struct {
                    u8 b2;
                    u8 b3;
                } b;
            } s;
        } p;
    } state;
    u8 pad08[4];
    u8 actor_id;
    u8 pad0D[0x1B];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1B4];
    U32Parts anim_state;
    u8 pad1EC[8];
    s16 hit_applied;
    u8 pad1F6[0x3E];
    RE2_PTR_CELL(Re2PartsWork) parts_work;
    u8 pad238[0x18];
    RE2_PTR_CELL(EnemyWork) attacker_actor;
    u8 pad254[0x1B];
    u8 invuln_timer;
    u8 pad270[0x1C];
    u32 target_dist;
    u8 pad290[0x26];
    u8 tongue_active;
    u8 pad2B7[0xD];
    RE2_PTR_CELL(EnemyWork) target_actor;
    u16 ai_flags;
    s8 attack_cooldown;
    u8 pad2CB[3];
    s8 posture_mode;
};
typedef struct {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            union {
                s16 half;
                struct {
                    u8 b2;
                    u8 b3;
                } b;
            } s;
        } p;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} PlayerWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct LickerClawWork LickerClawWork;
struct LickerClawWork {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1B4];
    s32 anim_state;
    u8 pad1EC[6];
    s16 hp;
    s16 hit_applied;
    u8 pad1F6[0x3E];
    RE2_PTR_CELL(Re2PartsWork) parts_work;
    u8 pad238[0x18];
    RE2_PTR_CELL(LickerClawWork) attacker_actor;
    u8 pad254[0x1B];
    u8 invuln_timer;
    u8 pad270[0x1C];
    u32 target_dist;
    u8 pad290[0x34];
    RE2_PTR_CELL(LickerClawWork) target_actor;
    u16 ai_flags;
    s8 attack_cooldown;
    u8 pad2CB[3];
    s8 posture_mode;
};

extern u8 g_player_actor[];
extern SVec k_licker_tongue_offset_vec;
extern u16 k_licker_tongue_range_tbl[];
extern s32 g_licker_active_tongue_id[1];
extern s32 k_gte_identity_mtx;

extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_surface_vel(void *, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern s32 actor_rand_u8(void);
extern u32 actor_same_facing_hemi(void *, void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern u32 em_util_step_anim_secondary(void *, s32, s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern s32 gte_sqrt_u32(s32);
extern s32 licker_avoid_wall_obstacle(void *, s32, s32);
extern s32 *licker_sense_target_floor(void *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern u32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_mtx_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern void *licker_sense_target_alert(void *);

void licker_state_patrol_crawl(Work *actor, s32 anim_seq, s32 skel_data) {
    actor->posture_mode = 4;
    actor->target_actor = RE2_PTR_ADDR(licker_sense_target_floor(actor));
    if (actor->target_actor != 0) {
        switch (actor->alert_mode) {
        case LICKER_ALERT_LISTEN:
            actor->state.w = LICKER_RTN_LISTEN_ALERT;
            break;
        case LICKER_ALERT_SPOTTED:
            actor->state.w = LICKER_RTN_DECIDE_COMBAT;
            break;
        }
        return;
    }

    switch (actor->state.b.b2) {
    case LICKER_PATROL_IDLE_INIT:
    case LICKER_PATROL_IDLE_AGAIN:
        actor->anim_state = LICKER_ANIM_IDLE_PATROL;
        actor->wall_avoid_dir = 0;
        actor->ai_flags |= 2;
        if (++actor->state.b.b3 >= 2) {
            actor->state.h.h2 = LICKER_SUBSTEP_4;
            goto L_to_4;
        }
        actor->state.b.b2 = 1;
    case LICKER_PATROL_IDLE:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_IDLE) != 0) {
            actor->state.b.b2 = 3;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case LICKER_PATROL_TRANSITION:
        actor->state.b.b2 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_BLEND_FAST);
        break;
    L_to_4:
        actor->anim_state = LICKER_ANIM_CRAWL_SLOW;
    case LICKER_PATROL_CRAWL:
        licker_avoid_wall_obstacle(actor, LICKER_TURN_STEP_WALL_AVOID, 0);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_PATROL) != 0) {
            if ((actor_rand_u8() & 3) == 0) {
                actor->state.h.h2 = 0;
            }
        }
        actor_apply_surface_vel(actor, 0, 0);
        break;
    }
}

void licker_state_turn_to_target(LickerActionWork *actor, s32 anim_seq, s32 skel_data) {
    Re2Actor *target;

    switch (actor->state.b.b2) {
    case LICKER_TURN_INIT:
        actor->anim_state = LICKER_ANIM_TURN;
        actor->posture_mode = 3;
        actor->state.b.b2 = 1;
        actor->ai_flags &= ~2;
    case LICKER_TURN_ACTIVE:
        target = RE2_PTR_GET(actor->target_actor, Re2Actor);
        actor_turn_toward_xz(actor, target->pos_x.w, target->pos_z.w, LICKER_TURN_STEP_TURN);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        actor->vel_x /= 4;
        actor->vel_z /= 4;
        actor->state.b.b2 += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_NORMAL);
        actor_apply_surface_vel(actor, 0, 0);
        break;
    case LICKER_TURN_PAUSE_INIT:
        actor->anim_state = LICKER_ANIM_LISTEN;
        actor->state.h.h2 = LICKER_SUBSTEP_3;
    case LICKER_TURN_PAUSE:
        actor->state.b.b3 += 1;
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_NORMAL);
        if (actor->state.b.b3 >= 5) {
            actor->state.w = LICKER_RTN_DECIDE_COMBAT;
        }
        break;
    }
}

void licker_state_crouch_ready(LickerActionWork *actor, s32 anim_seq, s32 skel_data) {
    u8 step;
    Re2Actor *target;

    step = actor->state.b.b2;
    switch (step) {
    case LICKER_CROUCH_INIT:
        actor->anim_state = LICKER_ANIM_CROUCH;
        actor->posture_mode = 4;
        actor->ai_flags |= 2;
        actor->state.b.b2 += 1;
    case LICKER_CROUCH_PLAY:
        target = RE2_PTR_GET(actor->target_actor, Re2Actor);
        if (target != NULL) {
            actor_turn_toward_xz(actor, target->pos_x.w, target->pos_z.w, LICKER_TURN_STEP_CROUCH);
        }
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_BLEND_NORM) != 0) {
            actor->posture_mode = 3;
            actor->state.w = LICKER_RTN_RUSH;
            actor->ai_flags &= LICKER_AI_FLG_ACTIVE_CLR;
        }
        return;
    }
}

void licker_state_relax_to_patrol(LickerActionWork *actor, s32 anim_seq, s32 skel_data) {
    u8 step;

    step = actor->state.b.b2;
    switch (step) {
    case LICKER_RELAX_INIT:
        actor->anim_state = LICKER_ANIM_RELAX;
        actor->posture_mode = 4;
        actor->ai_flags |= 2;
        actor->state.b.b2 += 1;
    case LICKER_RELAX_PLAY:
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_NORMAL) != 0) {
            actor->state.w = RE2_RTN_MOVE_0;
        }
        return;
    }
}

void licker_state_rush_chase(LickerActionWork *actor, s32 anim_seq, s32 skel_data) {
    s32 dx_sq;
    s32 dx;
    s32 dz;
    s32 turn_step;
    u8 step;
    Re2Actor *target_dist_ref;
    Re2Actor *target_check;
    Re2Actor *target_near;
    Re2Actor *target_far;

    step = actor->state.b.b2;
    switch (step) {
    case LICKER_RUSH_INIT:
        if (RE2_PTR_GET(actor->target_actor, Re2Actor) != NULL) {
            actor->anim_state = LICKER_ANIM_TURN;
            actor->posture_mode = 3;
            actor->state.b.b2 = 2U;
            actor->ai_flags &= LICKER_AI_FLG_ACTIVE_CLR;
            goto chase_active;
        }
        actor->anim_state = LICKER_ANIM_LISTEN;
        actor->posture_mode = 3;
        actor->state.b.b2 = 1U;
        actor->ai_flags &= LICKER_AI_FLG_ACTIVE_CLR;
search_target:
        RE2_PTR_SET(actor->target_actor, Re2Actor, (Re2Actor *)licker_sense_target_floor(actor));
        actor->state.b.b3 += 1;
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_NORMAL);
        if (RE2_PTR_GET(actor->target_actor, Re2Actor) == NULL) {
            if (actor->state.b.b3 >= LICKER_RUSH_SEARCH_LIMIT_U) {
                actor->state.w = LICKER_RTN_RELAX;
                actor->anim_state = LICKER_ANIM_TURN;
                return;
            }
        } else {
            actor->anim_state = LICKER_ANIM_TURN;
            actor->state.b.b2 = 2U;
chase_active:
            target_check = RE2_PTR_GET(actor->target_actor, Re2Actor);
            if (actor_calc_turn_step_xz(actor, target_check->pos_x.w, target_check->pos_z.w, ANGLE_45) == 0) {
                target_dist_ref = RE2_PTR_GET(actor->target_actor, Re2Actor);
                dx = target_dist_ref->pos_x.w - actor->pos_x;
                dx_sq = dx * dx;
                dz = target_dist_ref->pos_z.w - actor->pos_z;
                if (gte_sqrt_u32(dx_sq + (dz * dz)) < LICKER_DIST_RUSH_MID) {
                    target_near = RE2_PTR_GET(actor->target_actor, Re2Actor);
                    turn_step = actor_calc_turn_step_xz(actor, target_near->pos_x.w, target_near->pos_z.w, LICKER_TURN_STEP_STRAFE);
                } else {
                    target_far = RE2_PTR_GET(actor->target_actor, Re2Actor);
                    turn_step = actor_calc_turn_step_xz(actor, target_far->pos_x.w, target_far->pos_z.w, LICKER_TURN_STEP_SLOW);
                    actor->state.b.b3 += 1;
                }
                actor->vel_x = -LICKER_RUSH_VEL_X;
                actor->vel_z = 0;
                actor->rot_y += turn_step;
                actor_apply_local_vel_xz(actor, 0);
            } else {
                actor->state.w = LICKER_RTN_EVADE;
            }
            skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_NORMAL);
            if ((turn_step << 16) == 0) {
                actor->state.w = RE2_RTN_MOVE_2;
            }
            if (actor->state.b.b3 >= LICKER_RUSH_CHASE_LIMIT_U) {
                actor->state.w = LICKER_RTN_RUSH;
            }
            return;
        }
        break;
    case LICKER_RUSH_SEARCH:
        goto search_target;
    case LICKER_RUSH_CHASE:
        goto chase_active;
    }
}

void licker_state_stalk_approach(LickerStalkWork *actor, s32 anim_seq, s32 skel_data) {
    switch (actor->state.b.b2) {
    case LICKER_STALK_INIT:
        actor->anim_state.w = LICKER_ANIM_CRAWL_FAST;
        actor->posture_mode = 4;
        actor->ai_flags |= 2;
        actor->state.b.b2++;
    case LICKER_STALK_MOVE:
        if (actor->attack_cooldown == 0 && actor->target_dist < LICKER_DIST_MELEE_U) {
            if (actor_calc_turn_step_xz(actor, RE2_PTR_GET(actor->target_actor, Re2Actor)->pos_x.w, RE2_PTR_GET(actor->target_actor, Re2Actor)->pos_z.w, LICKER_ANGLE_CONE_STALK) == 0) {
                actor->state.w = LICKER_RTN_MELEE;
            } else {
                actor->state.w = RE2_RTN_MOVE_2;
            }
            break;
        }
        if (actor->target_dist >= LICKER_DIST_STALK_FAR_U) {
            if (RE2_PTR_GET(actor->target_actor, Re2Actor)->hp >= LICKER_STALK_PL_LOW_HP) {
                if ((u32)(actor_rand_u8() & 7) < 3U) {
                    actor->state.w = LICKER_RTN_JUMP_ATK;
                } else if (actor_rand_u8() & 2) {
                    actor->state.w = LICKER_RTN_CHASE_FAST;
                } else {
                    actor->state.w = LICKER_RTN_LEAP;
                }
            }
            if (RE2_PTR_GET(actor->target_actor, Re2Actor)->hp < LICKER_STALK_PL_LOW_HP) {
                if ((u32)(actor_rand_u8() & 7) < 2U) {
                    actor->state.w = LICKER_RTN_JUMP_ATK;
                } else {
                    actor->state.w = LICKER_RTN_CHASE_FAST;
                }
            }
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 1);
        actor_apply_local_vel_xz(actor, 0);
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_BLEND_NORM);
        if (actor->anim_state.b.b1 == LICKER_STALK_END_FRAME) {
            actor->state.w = LICKER_RTN_DECIDE_COMBAT;
        }
        break;
    }
}

void licker_state_tongue_attack(EnemyWork *actor, s32 anim_seq, s32 skel_data) {
    SVec tongue_offset = k_licker_tongue_offset_vec;
    Re2PartsWork *p234 = &RE2_PTR_GET(actor->parts_work, Re2PartsWork)[9];
    u8 cnt;
    u32 c8;
    u32 e8;

    switch (actor->state.p.s.b.b2) {
    case LICKER_TONGUE_PREPARE:
        actor->state.p.s.b.b3 = 0;
        if (actor->ai_flags & 2) {
            actor_turn_toward_xz(actor, RE2_PTR_GET(actor->target_actor, EnemyWork)->pos_x, RE2_PTR_GET(actor->target_actor, EnemyWork)->pos_z, LICKER_TURN_STEP_SLOW);
            actor->state.p.s.b.b2 += em_util_step_anim_secondary(actor, 6, LICKER_ANIM_INTERP_DEFAULT, 1);
            break;
        }
        actor->state.p.s.b.b2 += 1;
    case LICKER_TONGUE_START:
        if (g_licker_active_tongue_id[0] == 0) {
            e8 = LICKER_ANIM_TONGUE;
            actor->hit_applied = 0;
            g_licker_active_tongue_id[0] = actor->actor_id;
            c8 = actor->ai_flags;
            actor->tongue_active = 1;
            actor->posture_mode = 3;
            actor->anim_state.w = e8;
            actor->state.p.s.half = LICKER_SUBSTEP_2;
            c8 &= LICKER_AI_FLG_ACTIVE_CLR;
            actor->ai_flags = c8;
        } else {
            actor->state.word = LICKER_RTN_DECIDE_COMBAT;
            break;
        }
    case LICKER_TONGUE_STRIKE:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        actor_turn_toward_xz(actor, RE2_PTR_GET(actor->target_actor, EnemyWork)->pos_x, RE2_PTR_GET(actor->target_actor, EnemyWork)->pos_z, 8);
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_FAST) != 0) {
            actor->state.p.s.b.b2 += 1;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim_state.b.b1 == LICKER_TONGUE_HIT_START) {
            esp_spawn_basic(LICKER_ESP_TONGUE_SPIT, 0, p234->world_mtx, &tongue_offset);
            sndmgr_queue_actor_sfx(5, actor);
        }
        break;
    case LICKER_TONGUE_RETRACT:
        if (actor->tongue_active == 0) {
            actor->state.word = LICKER_RTN_DECIDE_COMBAT;
        }
        break;
    }

    cnt = actor->state.p.s.b.b3++;
    if ((u8)(cnt - LICKER_TONGUE_HIT_START) < 8 && actor->hit_applied == 0 && RE2_PTR_GET(actor->target_actor, EnemyWork)->invuln_timer == 0 &&
        (s16)actor_calc_turn_step_xz(actor, RE2_PTR_GET(actor->target_actor, EnemyWork)->pos_x, RE2_PTR_GET(actor->target_actor, EnemyWork)->pos_z, ANGLE_22_5) == 0 &&
        actor->target_dist < k_licker_tongue_range_tbl[actor->state.p.s.b.b3 - LICKER_TONGUE_HIT_START]) {
        RE2_PTR_SET(RE2_PTR_GET(actor->target_actor, EnemyWork)->attacker_actor, EnemyWork, actor);
        RE2_PTR_GET(actor->target_actor, EnemyWork)->state.word = RE2_RTN_DAMAGE_0;
        RE2_PTR_GET(actor->target_actor, EnemyWork)->state.p.b1 += actor_same_facing_hemi(actor, g_player_actor);
        pad_rumble_add_small(3, 0);
        pad_rumble_add_ramp(4, BYTE_MASK, LICKER_RUMBLE_TONGUE_DUR, 2);
        pad_rumble_add_ramp(LICKER_RUMBLE_TONGUE_CH_B, LICKER_RUMBLE_TONGUE_AMP_B, LICKER_RUMBLE_TONGUE_DUR, 2);
        if (pl_apply_damage(LICKER_DMG_TONGUE, 0) & 2) {
            ((PlayerWork *)g_player_actor)->state.word = RE2_RTN_DEAD_0;
        }
        actor->attack_cooldown = LICKER_ATK_COOLDOWN;
        actor->hit_applied = 1;
    }
    if ((RE2_PTR_ADDR(actor) << 1) & 1U) {
        c8 = actor->ai_flags;
        actor->ai_flags = c8;
    }
    if ((RE2_PTR_ADDR(actor) << 1) & 1U) {
        e8 = actor->anim_state.w;
        actor->anim_state.w = e8;
    }

}

void licker_state_claw_slash(LickerClawWork *actor, s32 anim_seq, s32 skel_data) {
    SVECTOR sv;
    Re2PartsWork *part = &RE2_PTR_GET(actor->parts_work, Re2PartsWork)[13];
    u8 t;
    LickerClawWork *tgt;

    switch (actor->state.b.b2) {
    case LICKER_CLAW_PREPARE:
        actor->state.b.b3 = 0;
        if (!(actor->ai_flags & 2)) {
            actor->state.b.b2 += em_util_step_anim_secondary(actor, 6, LICKER_ANIM_INTERP_DEFAULT, 0);
            break;
        }
        actor->state.b.b2++;
    case LICKER_CLAW_START:
        actor->anim_state = LICKER_ANIM_CLAW;
        actor->posture_mode = 4;
        actor->hit_applied = 0;
        actor->ai_flags |= 2;
        actor->state.b.b2++;
    case LICKER_CLAW_SWING:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        actor_turn_toward_xz(actor, RE2_PTR_GET(actor->target_actor, LickerClawWork)->pos_x, RE2_PTR_GET(actor->target_actor, LickerClawWork)->pos_z, 8);
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_FAST) != 0) {
            actor->state.w = LICKER_RTN_DECIDE_COMBAT;
        }
        actor_apply_local_vel_xz(actor, 0);
        t = actor->state.b.b3++;
        tgt = RE2_PTR_GET(actor->target_actor, LickerClawWork);
        if (tgt->invuln_timer == 0 && actor->hit_applied == 0 && (u8)(t - 1) < 5 &&
            (s16)actor_calc_turn_step_xz(actor, tgt->pos_x, tgt->pos_z, LICKER_ANGLE_CONE_CLAW) == 0 &&
            actor->target_dist < LICKER_DIST_CLAW_REACH_U) {
            if (RE2_PTR_GET(actor->target_actor, LickerClawWork)->hp >= 0) {
                RE2_PTR_SET(RE2_PTR_GET(actor->target_actor, LickerClawWork)->attacker_actor, LickerClawWork, actor);
                RE2_PTR_GET(actor->target_actor, LickerClawWork)->state.w = RE2_RTN_DAMAGE_0;
                RE2_PTR_GET(actor->target_actor, LickerClawWork)->state.b.b1 += actor_same_facing_hemi(actor, g_player_actor);
                sv.vx = part->world_x.u.lo;
                sv.vy = part->world_y.u.lo + LICKER_CLAW_BLOOD_Y_OFS;
                sv.vz = part->world_z.u.lo;
                esp_spawn_basic(LICKER_ESP_CLAW_BLOOD, 0, &k_gte_identity_mtx, &sv);
                pad_rumble_add_small(5, 0);
                pad_rumble_add_ramp(LICKER_RUMBLE_CLAW_CH, LICKER_RUMBLE_CLAW_AMP, LICKER_RUMBLE_CLAW_DUR, 3);
                if (pl_apply_damage(LICKER_DMG_CLAW, 0) & 2) {
                    ((LickerClawWork *)g_player_actor)->state.w = RE2_RTN_DEAD_0;
                }
                actor->attack_cooldown = LICKER_ATK_COOLDOWN;
                actor->hit_applied = 1;
            }
        }
        break;
    }
}

void licker_state_circle_strafe(LickerActionWork *actor, s32 anim_seq, s32 skel_data) {
    Re2Actor *v0;
    u32 dist;

    switch (actor->state.b.b2) {
    case LICKER_STRAFE_INIT:
        actor->anim_state = LICKER_ANIM_STRAFE_START;
        actor->posture_mode = 4;
        actor->state.h.h2 = LICKER_SUBSTEP_1;
        actor->ai_flags |= 2;
    case LICKER_STRAFE_ENTER:
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_FAST) != 0) {
            actor->anim_state = 0;
            actor->state.h.h2 = LICKER_SUBSTEP_2;
        }
        v0 = RE2_PTR_GET(actor->target_actor, Re2Actor);
        actor_turn_toward_xz(actor, v0->pos_x.w, v0->pos_z.w, LICKER_TURN_STEP_STRAFE);
        break;
    case LICKER_STRAFE_CIRCLE:
        if (actor->target_dist < LICKER_DIST_STRAFE_CLOSE_U) {
            actor->state.w = LICKER_RTN_DECIDE_COMBAT;
        }
        v0 = RE2_PTR_GET(actor->target_actor, Re2Actor);
        actor_turn_toward_xz(actor, v0->pos_x.w, v0->pos_z.w, LICKER_TURN_STEP_STRAFE);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), FX_ONE) != 0) {
            dist = actor->target_dist;
            if (dist >= LICKER_DIST_STRAFE_MAX_U) {
                actor->alert_mode = 1;
                actor->state.w = RE2_RTN_MOVE_0;
                return;
            }
            if (dist < LICKER_DIST_MELEE_U) {
                actor->state.w = LICKER_RTN_DECIDE_COMBAT;
            } else {
                if (actor_rand_u8() & 3) {
                    actor->state.h.h2 = LICKER_SUBSTEP_2;
                } else {
                    actor->anim_state = 0;
                    actor->state.h.h2 = LICKER_SUBSTEP_2;
                }
            }
        }
        actor_apply_surface_vel(actor, 0, 0);
        break;
    case LICKER_STRAFE_PAUSE:
        actor->state.b.b3 += 1;
        if (actor->state.b.b3 >= 6U) {
            actor->anim_state = 0;
            actor->state.h.h2 = LICKER_SUBSTEP_2;
        }
        break;
    }
}

void licker_state_listen_alert(LickerActionWork *actor, s32 anim_seq, s32 skel_data) {
    Re2Actor *sensed_target;
    u8 wait_frames;
    u8 step;

    step = actor->state.b.b2;
    switch (step) {
    case LICKER_LISTEN_INIT:
        actor->anim_state = LICKER_ANIM_LISTEN;
        actor->posture_mode = 3;
        actor->state.h.h2 = LICKER_SUBSTEP_1;
        actor->action_timer = 0;
        actor->ai_flags &= LICKER_AI_FLG_ACTIVE_CLR;
    case LICKER_LISTEN_WAIT:
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_NORMAL) != 0) {
            actor->anim_state = LICKER_ANIM_LISTEN_END;
            actor->state.b.b2 += 1;
        }
        break;
    case LICKER_LISTEN_END:
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_FAST) != 0) {
            actor->state.w = LICKER_RTN_RELAX;
        }
        break;
    }
    wait_frames = actor->state.b.b3 + 1;
    actor->state.b.b3 = wait_frames;
    if ((u32)wait_frames >= LICKER_LISTEN_SENSE_DELAY_U) {
        sensed_target = (Re2Actor *)licker_sense_target_alert(actor);
        RE2_PTR_SET(actor->target_actor, Re2Actor, sensed_target);
        if (sensed_target != NULL) {
            actor->state.w = LICKER_RTN_DECIDE_COMBAT;
        }
    }
}

void licker_state_reposition_crawl(LickerActionWork *actor, s32 anim_seq, s32 skel_data) {
    u32 dist;
    u8 step;
    Re2Actor *target;

    step = actor->state.b.b2;
    switch (step) {
    case LICKER_REPOS_INIT:
        actor->posture_mode = 4;
        actor->anim_state = LICKER_ANIM_CRAWL_FAST;
        actor->ai_flags |= 2;
        actor->state.b.b2 += 1;
    case LICKER_REPOS_CRAWL:
        target = RE2_PTR_GET(actor->target_actor, Re2Actor);
        actor_turn_toward_xz(actor, target->pos_x.w, target->pos_z.w, LICKER_TURN_STEP_SLOW);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        actor_apply_local_vel_xz(actor, 0);
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_NORMAL) != 0) {
            actor->state.w = LICKER_RTN_DECIDE_COMBAT;
        }
        dist = actor->target_dist;
        if (dist > LICKER_DIST_RUSH_MID_U) {
            actor->state.w = LICKER_RTN_CHASE_FAST;
        } else if ((actor->attack_cooldown == 0) && (dist < LICKER_DIST_MELEE_U)) {
            actor->state.w = LICKER_RTN_MELEE;
        }
        return;
    }
}

void licker_state_evade_retreat(LickerActionWork *actor, s32 anim_seq, s32 skel_data) {
    Re2Actor *target;

    switch (actor->state.b.b2) {
    case LICKER_EVADE_INIT:
        actor->posture_mode = 4;
        actor->anim_state = LICKER_ANIM_EVADE;
        actor->action_timer = 0;
        actor->wall_contact_timer = 0;
        actor->wall_avoid_dir = 0;
        actor->ai_flags |= 2;
        actor->state.b.b2 += 1;
    case LICKER_EVADE_RUN:
        if (actor->col_flags & 1) {
            actor->wall_contact_timer += 1;
        } else {
            actor->wall_contact_timer = 0;
        }
        if (actor->wall_contact_timer >= 6) {
            actor->action_timer += 1;
            if (actor->wall_contact_timer >= LICKER_EVADE_WALL_LIMIT) {
                if (actor->wall_contact_timer == LICKER_EVADE_WALL_LIMIT) {
                    actor->wall_avoid_dir = 0;
                }
                licker_avoid_wall_obstacle(actor, LICKER_TURN_STEP_EVADE, 0);
            } else {
                actor_turn_toward_xz(actor, actor->home_x, actor->home_z, LICKER_TURN_STEP_EVADE);
            }
        } else {
            if (actor_rand_u8() & 2) {
                target = RE2_PTR_GET(actor->target_actor, Re2Actor);
                actor_turn_toward_xz(actor, target->pos_x.w, target->pos_z.w, LICKER_TURN_STEP_EVADE);
            } else {
                actor_turn_toward_xz(actor, actor->home_x, actor->home_z, LICKER_TURN_STEP_EVADE);
            }
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), LICKER_ANIM_RATE_NORMAL);
        actor_apply_local_vel_xz(actor, 0);
        if (++actor->action_timer >= LICKER_EVADE_TIMEOUT) {
            actor->state.w = RE2_RTN_MOVE_0;
        } else if (actor->target_dist < LICKER_DIST_EVADE_ABORT_U) {
            actor->state.w = LICKER_RTN_DECIDE_COMBAT;
        }
        break;
    }
}
