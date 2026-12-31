/* enemies/licker_lab/em_licker_lab_actions.c (12 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"

#define LICKER_RTN_RELAX            RE2_BE4(0x01040000)
#define LICKER_RTN_RUSH             RE2_BE4(0x01050000)
#define LICKER_RTN_CLAW             RE2_BE4(0x01090000)
#define LICKER_RTN_LISTEN           RE2_BE4(0x010E0000)
#define LICKER_RTN_COMBAT_DECIDE    RE2_BE4(0x010F0000)
#define LICKER_RTN_REPOS            RE2_BE4(0x01130000)
#define LICKER_RTN_EVADE            RE2_BE4(0x01140000)
#define LICKER_ANIM_CRAWL_SLOW      RE2_BE4(0x01000F00)
#define LICKER_ANIM_CRAWL_PATROL    RE2_BE4(0x01001F00)
#define LICKER_ANIM_TURN_RUSH       RE2_BE4(0x02000F00)
#define LICKER_ANIM_PATROL_IDLE     RE2_BE4(0x03002F00)
#define LICKER_ANIM_LISTEN_SCAN     RE2_BE4(0x04000300)
#define LICKER_ANIM_LISTEN_IDLE     RE2_BE4(0x04000F00)
#define LICKER_ANIM_RELAX           RE2_BE4(0x05000F00)
#define LICKER_ANIM_CROUCH          RE2_BE4(0x06000F00)
#define LICKER_ANIM_STRAFE_READY    RE2_BE4(0x06050300)
#define LICKER_ANIM_TONGUE_LASH     RE2_BE4(0x07000300)
#define LICKER_ANIM_CLAW_SLASH      RE2_BE4(0x0F000300)
#define LICKER_ANIM_EVADE_RUN       RE2_BE4(0x16000F00)
#define LICKER_SUB_STEP_1           RE2_BE2(0x0100)
#define LICKER_SUB_STEP_2           RE2_BE2(0x0200)
#define LICKER_SUB_STEP_3           RE2_BE2(0x0300)
#define LICKER_SUB_STEP_4           RE2_BE2(0x0400)
#define LICKER_STEP_IDLE            0x55
#define LICKER_STEP_PATROL          0x80
#define LICKER_STEP_HALF            0x100
#define LICKER_STEP_FAST            0x400
#define LICKER_STEP_STRAFE          0x1000
#define LICKER_STEP_LOOP_HALF       0x10100
#define LICKER_STEP_LOOP_FAST       0x10400
#define LICKER_FLAG_CLR_CROUCH      0xFFFD
#define LICKER_TURN_RATE_FAST       0x60
#define LICKER_TURN_RATE_MED        0x40
#define LICKER_TURN_RATE_EVADE      0x32
#define LICKER_TURN_RATE_CROUCH     0x20
#define LICKER_TURN_RATE_SLOW       0x10
#define LICKER_TURN_RATE_PATROL     12
#define LICKER_LISTEN_SENSE_DELAY   11
#define LICKER_RUSH_LISTEN_MAX      0x79U
#define LICKER_RUSH_CHASE_MAX       0x21U
#define LICKER_RUSH_DIST_THRESH     0xFA0
#define LICKER_RUSH_VEL_X           (-0x28)
#define LICKER_STALK_DIST_MAX       0x7D0U
#define LICKER_STALK_ANGLE_THRESH   0x300
#define LICKER_STALK_END_FRAME      0x2E
#define LICKER_ANIM_BLEND_15        0xF
#define LICKER_TONGUE_HIT_FRAME     0x11
#define LICKER_ESP_TONGUE_LASH      0x141800
#define LICKER_TONGUE_DAMAGE        0x19
#define LICKER_ATTACK_COOLDOWN      0x28
#define LICKER_RUMBLE_TONGUE_A_HI   0xFF
#define LICKER_RUMBLE_TONGUE_END    0x32
#define LICKER_RUMBLE_TONGUE_B_DUR  0xA
#define LICKER_RUMBLE_TONGUE_B_HI   0x8C
#define LICKER_CLAW_HIT_ANGLE       0x154
#define LICKER_CLAW_HIT_DIST_MAX    0xAF0U
#define LICKER_CLAW_BLOOD_Y_OFS     0xC8
#define LICKER_ESP_CLAW_BLOOD       0x2400
#define LICKER_RUMBLE_CLAW_DUR      0xB
#define LICKER_RUMBLE_CLAW_HI       0xC8
#define LICKER_RUMBLE_CLAW_LO       0x28
#define LICKER_CLAW_DAMAGE          0xF
#define LICKER_STRAFE_CLOSE_DIST    2500
#define LICKER_STRAFE_NEAR_DIST     2000
#define LICKER_STRAFE_FAR_DIST      8000
#define LICKER_REPOS_FAR_DIST       0xFA1U
#define LICKER_OBSTACLE_AVOID_CNT   0x15
#define LICKER_EVADE_MAX_FRAMES     0xB4
#define LICKER_EVADE_REENGAGE_DIST  0x898U

typedef enum LickerLabAlertMode {
    LICKER_ALERT_LISTEN = 1,
    LICKER_ALERT_COMBAT = 2
} LickerLabAlertMode;

typedef enum LickerLabPatrolStep {
    LICKER_PATROL_INIT        = 0,
    LICKER_PATROL_IDLE_ANIM   = 1,
    LICKER_PATROL_TRANSITION  = 2,
    LICKER_PATROL_REPEAT_IDLE = 3,
    LICKER_PATROL_CRAWL       = 4
} LickerLabPatrolStep;

typedef enum LickerLabTurnStep {
    LICKER_TURN_INIT       = 0,
    LICKER_TURN_STEP       = 1,
    LICKER_TURN_PAUSE_INIT = 2,
    LICKER_TURN_PAUSE_WAIT = 3
} LickerLabTurnStep;

typedef enum LickerLabCrouchStep {
    LICKER_CROUCH_INIT = 0,
    LICKER_CROUCH_ANIM = 1
} LickerLabCrouchStep;

typedef enum LickerLabRelaxStep {
    LICKER_RELAX_INIT = 0,
    LICKER_RELAX_ANIM = 1
} LickerLabRelaxStep;

typedef enum LickerLabRushStep {
    LICKER_RUSH_INIT   = 0,
    LICKER_RUSH_LISTEN = 1,
    LICKER_RUSH_CHASE  = 2
} LickerLabRushStep;

typedef enum LickerLabStalkStep {
    LICKER_STALK_INIT = 0,
    LICKER_STALK_STEP = 1
} LickerLabStalkStep;

typedef enum LickerLabTongueStep {
    LICKER_TONGUE_UNCROUCH     = 0,
    LICKER_TONGUE_ACQUIRE_LOCK = 1,
    LICKER_TONGUE_LASH         = 2,
    LICKER_TONGUE_WAIT_RETRACT = 3
} LickerLabTongueStep;

typedef enum LickerLabClawStep {
    LICKER_CLAW_CROUCH_PREP = 0,
    LICKER_CLAW_INIT        = 1,
    LICKER_CLAW_SWING       = 2
} LickerLabClawStep;

typedef enum LickerLabStrafeStep {
    LICKER_STRAFE_INIT       = 0,
    LICKER_STRAFE_READY_ANIM = 1,
    LICKER_STRAFE_MOVE       = 2,
    LICKER_STRAFE_PAUSE      = 3
} LickerLabStrafeStep;

typedef enum LickerLabListenStep {
    LICKER_LISTEN_INIT    = 0,
    LICKER_LISTEN_HEAD_UP = 1,
    LICKER_LISTEN_SCAN    = 2
} LickerLabListenStep;

typedef enum LickerLabReposStep {
    LICKER_REPOS_INIT  = 0,
    LICKER_REPOS_CRAWL = 1
} LickerLabReposStep;

typedef enum LickerLabEvadeStep {
    LICKER_EVADE_INIT = 0,
    LICKER_EVADE_MOVE = 1
} LickerLabEvadeStep;

typedef struct {
    u8 pad0[4];
    union {
        s32 word;
        struct {
            u8 b0;
            u8 b1;
            u16 sub_word;
        } hi_lo;
        struct {
            u8 b0;
            u8 b1;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad8[0x1E0];
    s32 anim_word;
    u8 pad1EC[0xC9];
    u8 alert_mode;
    u8 pad2B6[0xE];
    s32 target_actor;
    u16 licker_flags;
    u8 pad2CA[2];
    s8 wall_turn_dir;
    u8 pad2CD[1];
    s8 height_aim_mode;
} LickerPatrolActor;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct LickerTongueActor LickerTongueActor;
struct LickerTongueActor {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 state_b0;
            u8 state_b1;
            u16 sub_word;
        } hi_lo;
        struct {
            u8 state_b0;
            u8 state_b1;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad08[4];
    u8 slot_id;
    u8 pad0D[0x1B];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1B4];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 flags;
            u8 step;
        } parts;
    } anim;
    u8 pad1EC[8];
    s16 attack_hit_flag;
    u8 pad1F6[0x3E];
    RE2_PTR_CELL(Re2PartsWork) parts;
    u8 pad238[0x18];
    RE2_PTR_CELL(LickerTongueActor) attacker;
    u8 pad254[0x1B];
    u8 invuln_flag;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x26];
    u8 tongue_stage;
    u8 pad2B7[0xD];
    RE2_PTR_CELL(LickerTongueActor) target_actor;
    u16 licker_flags;
    s8 attack_cooldown;
    u8 pad2CB[3];
    s8 height_aim_mode;
};
typedef struct LickerClawActor LickerClawActor;
struct LickerClawActor {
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
    s32 anim_word;
    u8 pad1EC[6];
    s16 hp;
    s16 attack_hit_flag;
    u8 pad1F6[0x3E];
    RE2_PTR_CELL(Re2PartsWork) parts;
    u8 pad238[0x18];
    RE2_PTR_CELL(LickerClawActor) attacker;
    u8 pad254[0x1B];
    u8 invuln_flag;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x34];
    RE2_PTR_CELL(LickerClawActor) target_actor;
    u16 licker_flags;
    s8 attack_cooldown;
    u8 pad2CB[3];
    s8 height_aim_mode;
};
typedef struct LickerStrafeActor LickerStrafeActor;
struct LickerStrafeActor {
    u8 pad0[4];
    union {
        s32 word;
        struct {
            u8 b0;
            u8 b1;
            u16 sub_word;
        } hi_lo;
        struct {
            u8 b0;
            u8 b1;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x1B4];
    s32 anim_word;
    u8 pad1EC[0xA0];
    u32 dist_to_player;
    u8 pad290[0x25];
    s8 alert_mode;
    u8 pad2B6[0xE];
    RE2_PTR_CELL(LickerStrafeActor) target_actor;
    u16 licker_flags;
    u8 pad2CA[4];
    s8 height_aim_mode;
};
typedef struct {
    u8 pad0[4];
    union {
        s32 word;
        struct {
            u8 b0;
            u8 b1;
            u16 sub_word;
        } hi_lo;
        struct {
            u8 b0;
            u8 b1;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad8[0x1E0];
    s32 anim_word;
    u8 pad1EC[8];
    s16 attack_hit_flag;
    u8 pad1F6[0xCE];
    s32 target_actor;
    u16 licker_flags;
    u8 pad2CA[4];
    s8 height_aim_mode;
} LickerListenActor;
typedef struct LickerActionActor LickerActionActor;
struct LickerActionActor {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 b0;
            u8 b1;
            u16 sub_word;
        } hi_lo;
        struct {
            u8 b0;
            u8 b1;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x144];
    s32 status_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    u8 pad1E2[2];
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 flags;
            u8 step;
        } parts;
    } anim;
    u8 pad1EC[8];
    s16 evade_timer;
    s16 obstacle_timer;
    u8 pad1F8[0x68];
    s16 home_pos_x;
    s16 home_pos_z;
    u8 pad264[0x28];
    u32 dist_to_player;
    u8 pad290[0x34];
    RE2_PTR_CELL(LickerActionActor) target_actor;
    u16 licker_flags;
    u8 attack_cooldown;
    u8 pad2CB;
    s8 wall_turn_dir;
    u8 pad2CD;
    s8 height_aim_mode;
};

extern const SVECTOR k_licker_lab_tongue_offset_vec;
extern u16 k_licker_lab_tongue_range_tbl[];
extern s32 g_licker_lab_active_tongue_id;
extern s32 k_gte_identity_mtx;

extern s32 gte_sqrt_u32(s32);
extern void sndmgr_queue_actor_sfx(u8, void *);
extern s32 *licker_lab_sense_target_alert(void *);
extern u8 g_player_actor[];
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_surface_vel(void *, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi(void *, void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 em_util_step_anim_secondary(void *, s32, s32, s32);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern s32 licker_lab_avoid_wall_obstacle(void *, s16, s32);
extern s32 *licker_lab_sense_target_floor(void *);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_mtx_keyframe(void *, void *, void *, u32);

void licker_lab_state_patrol_crawl(LickerPatrolActor *actor, s32 anim_tbl, s32 anim_data) {

    actor->height_aim_mode = 4;
    actor->target_actor = (s32)RE2_PTR_ADDR(licker_lab_sense_target_floor(actor));
    if (actor->target_actor != 0) {
        switch (actor->alert_mode) {
        case LICKER_ALERT_LISTEN:
            actor->state.word = LICKER_RTN_LISTEN;
            break;
        case LICKER_ALERT_COMBAT:
            actor->state.word = LICKER_RTN_COMBAT_DECIDE;
            break;
        }
    } else {
        switch (actor->state.parts.sub_state) {
        case LICKER_PATROL_INIT:
        case LICKER_PATROL_REPEAT_IDLE:
            actor->anim_word = LICKER_ANIM_PATROL_IDLE;
            actor->wall_turn_dir = 0;
            actor->licker_flags |= 2;
            if (++actor->state.parts.sub_timer >= 2) {
                actor->state.hi_lo.sub_word = LICKER_SUB_STEP_4;
                goto L_init4;
            }
            actor->state.parts.sub_state = 1;
        case LICKER_PATROL_IDLE_ANIM:
            actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), 0);
            if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_IDLE) != 0) {
                actor->state.parts.sub_state = 3;
            }
            actor_apply_local_vel_xz(actor, 0);
            break;
        case LICKER_PATROL_TRANSITION:
            actor->state.parts.sub_state += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_LOOP_FAST);
            break;
        L_init4:
            actor->anim_word = LICKER_ANIM_CRAWL_PATROL;
        case LICKER_PATROL_CRAWL:
            licker_lab_avoid_wall_obstacle(actor, LICKER_TURN_RATE_PATROL, 0);
            actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), 0);
            if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_PATROL) != 0) {
                if ((actor_rand_u8() & 3) == 0) {
                    actor->state.hi_lo.sub_word = 0;
                }
            }
            actor_apply_surface_vel(actor, 0, 0);
            break;
        }
    }
}

void licker_lab_state_turn_to_target(LickerActionActor *actor, s32 anim_tbl, s32 anim_data) {

    LickerActionActor *target;

    switch (actor->state.parts.sub_state) {
    case LICKER_TURN_INIT:
        actor->anim.word = LICKER_ANIM_TURN_RUSH;
        actor->height_aim_mode = 3;
        actor->state.parts.sub_state = 1;
        actor->licker_flags &= LICKER_FLAG_CLR_CROUCH;

    case LICKER_TURN_STEP:
        target = RE2_PTR_GET(actor->target_actor, LickerActionActor);
        actor_turn_toward_xz(actor, target->pos_x, target->pos_z, LICKER_TURN_RATE_FAST);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), 0);
        actor->vel_x /= 4;
        actor->vel_z /= 4;
        actor->state.parts.sub_state += skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_HALF);
        actor_apply_surface_vel(actor, 0, 0);
        return;
    case LICKER_TURN_PAUSE_INIT:
        actor->anim.word = LICKER_ANIM_LISTEN_IDLE;
        actor->state.hi_lo.sub_word = LICKER_SUB_STEP_3;

    case LICKER_TURN_PAUSE_WAIT:
        actor->state.parts.sub_timer += 1;
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_HALF);
        if (actor->state.parts.sub_timer >= 5U) {
            actor->state.word = LICKER_RTN_COMBAT_DECIDE;
        }
        return;
    }
}

void licker_lab_state_crouch_ready(LickerActionActor *actor, s32 anim_tbl, s32 anim_data) {

    LickerActionActor *target;

    switch (actor->state.parts.sub_state) {
    case LICKER_CROUCH_INIT:
        actor->anim.word = LICKER_ANIM_CROUCH;
        actor->height_aim_mode = 4;
        actor->licker_flags |= 2;
        actor->state.parts.sub_state += 1;

    case LICKER_CROUCH_ANIM:
        target = RE2_PTR_GET(actor->target_actor, LickerActionActor);
        if (target != NULL) {
            actor_turn_toward_xz(actor, target->pos_x, target->pos_z, LICKER_TURN_RATE_CROUCH);
        }
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_LOOP_HALF) != 0) {
            actor->height_aim_mode = 3;
            actor->state.word = LICKER_RTN_RUSH;
            actor->licker_flags &= LICKER_FLAG_CLR_CROUCH;
        }
        return;
    }
}

void licker_lab_state_relax_to_patrol(LickerActionActor *actor, s32 anim_tbl, s32 anim_data) {

    switch (actor->state.parts.sub_state) {
    case LICKER_RELAX_INIT:
        actor->anim.word = LICKER_ANIM_RELAX;
        actor->height_aim_mode = 4;
        actor->licker_flags |= 2;
        actor->state.parts.sub_state += 1;

    case LICKER_RELAX_ANIM:
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_HALF) != 0) {
            actor->state.word = RE2_RTN_MOVE_0;
        }
        return;
    }
}

void licker_lab_state_rush_chase(LickerActionActor *actor, s32 anim_tbl, s32 anim_data) {

    s32 dx;
    s32 dz;
    s32 turn_step;

    switch (actor->state.parts.sub_state) {
    case LICKER_RUSH_INIT:
        if (RE2_PTR_GET(actor->target_actor, LickerActionActor) != NULL) {
            actor->anim.word = LICKER_ANIM_TURN_RUSH;
            actor->height_aim_mode = 3;
            actor->state.parts.sub_state = 2;
            actor->licker_flags &= LICKER_FLAG_CLR_CROUCH;
            goto chase_target;
        }
        actor->anim.word = LICKER_ANIM_LISTEN_IDLE;
        actor->height_aim_mode = 3;
        actor->state.parts.sub_state = 1;
        actor->licker_flags &= LICKER_FLAG_CLR_CROUCH;
listen_for_target:
        RE2_PTR_SET(actor->target_actor, LickerActionActor, (LickerActionActor *)licker_lab_sense_target_floor(actor));
        actor->state.parts.sub_timer += 1;
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_HALF);
        if (RE2_PTR_GET(actor->target_actor, LickerActionActor) == NULL) {
            if (actor->state.parts.sub_timer >= LICKER_RUSH_LISTEN_MAX) {
                actor->state.word = LICKER_RTN_RELAX;
                actor->anim.word = LICKER_ANIM_TURN_RUSH;
                return;
            }
        } else {
            actor->anim.word = LICKER_ANIM_TURN_RUSH;
            actor->state.parts.sub_state = 2;
chase_target:
            if (actor_calc_turn_step_xz(actor, RE2_PTR_GET(actor->target_actor, LickerActionActor)->pos_x, RE2_PTR_GET(actor->target_actor, LickerActionActor)->pos_z, ANGLE_45) == 0) {
                dx = RE2_PTR_GET(actor->target_actor, LickerActionActor)->pos_x - actor->pos_x;
                dz = RE2_PTR_GET(actor->target_actor, LickerActionActor)->pos_z - actor->pos_z;
                if (gte_sqrt_u32(dx * dx + dz * dz) < LICKER_RUSH_DIST_THRESH) {
                    turn_step = actor_calc_turn_step_xz(actor, RE2_PTR_GET(actor->target_actor, LickerActionActor)->pos_x, RE2_PTR_GET(actor->target_actor, LickerActionActor)->pos_z, LICKER_TURN_RATE_MED);
                } else {
                    turn_step = actor_calc_turn_step_xz(actor, RE2_PTR_GET(actor->target_actor, LickerActionActor)->pos_x, RE2_PTR_GET(actor->target_actor, LickerActionActor)->pos_z, LICKER_TURN_RATE_SLOW);
                    actor->state.parts.sub_timer += 1;
                }
                actor->vel_x = LICKER_RUSH_VEL_X;
                actor->vel_z = 0;
                actor->rot_y += turn_step;
                actor_apply_local_vel_xz(actor, 0);
            } else {
                actor->state.word = LICKER_RTN_REPOS;
            }
            skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_HALF);
            if ((turn_step << 16) == 0) {
                actor->state.word = RE2_RTN_MOVE_2;
            }
            if (actor->state.parts.sub_timer >= LICKER_RUSH_CHASE_MAX) {
                actor->state.word = LICKER_RTN_RUSH;
            }
            return;
        }
        break;
    case LICKER_RUSH_LISTEN:
        goto listen_for_target;
    case LICKER_RUSH_CHASE:
        goto chase_target;
    }
}

void licker_lab_state_stalk_approach(LickerActionActor *actor, s32 anim_tbl, s32 anim_data) {

    LickerActionActor *target;

    switch (actor->state.parts.sub_state) {
    case LICKER_STALK_INIT:
        actor->anim.word = LICKER_ANIM_CRAWL_SLOW;
        actor->height_aim_mode = 4;
        actor->licker_flags |= 2;
        actor->state.parts.sub_state += 1;
    case LICKER_STALK_STEP:
        if (actor->attack_cooldown == 0) {
            if (actor->dist_to_player < LICKER_STALK_DIST_MAX) {
                target = RE2_PTR_GET(actor->target_actor, LickerActionActor);
                if (actor_calc_turn_step_xz(actor, target->pos_x, target->pos_z, LICKER_STALK_ANGLE_THRESH) != 0) {
                    actor->state.word = RE2_RTN_MOVE_2;
                } else {
                    actor->state.word = LICKER_RTN_CLAW;
                }
                return;
            }
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), 1);
        actor_apply_local_vel_xz(actor, 0);
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_LOOP_HALF);
        if (actor->anim.parts.frame == LICKER_STALK_END_FRAME) {
            actor->state.word = LICKER_RTN_COMBAT_DECIDE;
        }
        return;
    }
}

void licker_lab_state_tongue_attack(LickerTongueActor *actor, s32 anim_tbl, s32 anim_data) {

    SVECTOR tongue_offset = k_licker_lab_tongue_offset_vec;
    Re2PartsWork *part;
    LickerTongueActor *target;
    u8 t;

    part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[9];
    switch (actor->state.parts.sub_state) {
    case LICKER_TONGUE_UNCROUCH:
        actor->state.parts.sub_timer = 0;
        if (actor->licker_flags & 2) {
            actor_turn_toward_xz(actor, RE2_PTR_GET(actor->target_actor, LickerTongueActor)->pos_x, RE2_PTR_GET(actor->target_actor, LickerTongueActor)->pos_z, LICKER_TURN_RATE_SLOW);
            actor->state.parts.sub_state += em_util_step_anim_secondary(actor, 6, LICKER_ANIM_BLEND_15, 1);
            break;
        }
        actor->state.parts.sub_state += 1;
    case LICKER_TONGUE_ACQUIRE_LOCK:
        if (g_licker_lab_active_tongue_id == 0) {
            s32 *anim_word = &actor->anim.word;
            u16 *sub_word = &actor->state.hi_lo.sub_word;
            g_licker_lab_active_tongue_id = actor->slot_id;
            actor->attack_hit_flag = 0;
            actor->tongue_stage = 1;
            actor->height_aim_mode = 3;
            *anim_word = LICKER_ANIM_TONGUE_LASH;
            actor->licker_flags &= LICKER_FLAG_CLR_CROUCH;
            *sub_word = LICKER_SUB_STEP_2;
        } else {
            actor->state.word = LICKER_RTN_COMBAT_DECIDE;
            break;
        }
    case LICKER_TONGUE_LASH:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), 0);
        actor_turn_toward_xz(actor, RE2_PTR_GET(actor->target_actor, LickerTongueActor)->pos_x, RE2_PTR_GET(actor->target_actor, LickerTongueActor)->pos_z, 8);
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_FAST) != 0) {
            actor->state.parts.sub_state += 1;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim.parts.frame == LICKER_TONGUE_HIT_FRAME) {
            esp_spawn_basic(LICKER_ESP_TONGUE_LASH, 0, part->world_mtx, &tongue_offset);
            sndmgr_queue_actor_sfx(5, actor);
        }
        break;
    case LICKER_TONGUE_WAIT_RETRACT:
        if (actor->tongue_stage == 0) {
            actor->state.word = LICKER_RTN_COMBAT_DECIDE;
        }
        break;
    }
    t = actor->state.parts.sub_timer;
    actor->state.parts.sub_timer = t + 1;
    if ((u8)(t - LICKER_TONGUE_HIT_FRAME) < 8) {
        if (actor->attack_hit_flag == 0) {
            target = RE2_PTR_GET(actor->target_actor, LickerTongueActor);
            if (target->invuln_flag == 0) {
                if ((s16)actor_calc_turn_step_xz(actor, target->pos_x, target->pos_z, ANGLE_22_5) == 0) {
                    if (actor->dist_to_player < k_licker_lab_tongue_range_tbl[actor->state.parts.sub_timer - LICKER_TONGUE_HIT_FRAME]) {
                        RE2_PTR_SET(RE2_PTR_GET(actor->target_actor, LickerTongueActor)->attacker, LickerTongueActor, actor);
                        RE2_PTR_GET(actor->target_actor, LickerTongueActor)->state.word = RE2_RTN_DAMAGE_0;
                        RE2_PTR_GET(actor->target_actor, LickerTongueActor)->state.parts.state_b1 += actor_same_facing_hemi(actor, (LickerTongueActor *)g_player_actor);
                        pad_rumble_add_small(3, 0);
                        pad_rumble_add_ramp(4, LICKER_RUMBLE_TONGUE_A_HI, LICKER_RUMBLE_TONGUE_END, 2);
                        pad_rumble_add_ramp(LICKER_RUMBLE_TONGUE_B_DUR, LICKER_RUMBLE_TONGUE_B_HI, LICKER_RUMBLE_TONGUE_END, 2);
                        if (pl_apply_damage(LICKER_TONGUE_DAMAGE, 0) & 2) {
                            ((LickerTongueActor *)g_player_actor)->state.word = RE2_RTN_DEAD_0;
                        }
                        actor->attack_cooldown = LICKER_ATTACK_COOLDOWN;
                        actor->attack_hit_flag = 1;
                    }
                }
            }
        }
    }
}

void licker_lab_state_claw_slash(LickerClawActor *actor, s32 anim_tbl, s32 anim_data) {

    SVECTOR sv;
    Re2PartsWork *part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[13];

    switch (actor->state.b.b2) {
    case LICKER_CLAW_CROUCH_PREP:
        actor->state.b.b3 = 0;
        if (!(actor->licker_flags & 2)) {
            actor->state.b.b2 += em_util_step_anim_secondary(actor, 6, LICKER_ANIM_BLEND_15, 0);
            break;
        }
        actor->state.b.b2++;
    case LICKER_CLAW_INIT:
        actor->anim_word = LICKER_ANIM_CLAW_SLASH;
        actor->height_aim_mode = 4;
        actor->attack_hit_flag = 0;
        actor->licker_flags |= 2;
        actor->state.b.b2++;
    case LICKER_CLAW_SWING:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), 0);
        actor_turn_toward_xz(actor, RE2_PTR_GET(actor->target_actor, LickerClawActor)->pos_x, RE2_PTR_GET(actor->target_actor, LickerClawActor)->pos_z, 8);
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_FAST) != 0) {
            actor->state.w = LICKER_RTN_COMBAT_DECIDE;
        }
        actor_apply_local_vel_xz(actor, 0);
        {
            u8 t = actor->state.b.b3++;
            LickerClawActor *tgt = RE2_PTR_GET(actor->target_actor, LickerClawActor);
            if (tgt->invuln_flag == 0 && actor->attack_hit_flag == 0 && (u8)(t - 1) < 5 &&
                (s16)actor_calc_turn_step_xz(actor, tgt->pos_x, tgt->pos_z, LICKER_CLAW_HIT_ANGLE) == 0 &&
                actor->dist_to_player < LICKER_CLAW_HIT_DIST_MAX) {
                if (RE2_PTR_GET(actor->target_actor, LickerClawActor)->hp >= 0) {
                    RE2_PTR_SET(RE2_PTR_GET(actor->target_actor, LickerClawActor)->attacker, LickerClawActor, actor);
                    RE2_PTR_GET(actor->target_actor, LickerClawActor)->state.w = RE2_RTN_DAMAGE_0;
                    RE2_PTR_GET(actor->target_actor, LickerClawActor)->state.b.b1 += actor_same_facing_hemi(actor, (LickerClawActor *)g_player_actor);
                    sv.vx = part->world_x.u.lo;
                    sv.vy = part->world_y.u.lo + LICKER_CLAW_BLOOD_Y_OFS;
                    sv.vz = part->world_z.u.lo;
                    esp_spawn_basic(LICKER_ESP_CLAW_BLOOD, 0, &k_gte_identity_mtx, &sv);
                    pad_rumble_add_small(5, 0);
                    pad_rumble_add_ramp(LICKER_RUMBLE_CLAW_DUR, LICKER_RUMBLE_CLAW_HI, LICKER_RUMBLE_CLAW_LO, 3);
                    if (pl_apply_damage(LICKER_CLAW_DAMAGE, 0) & 2) {
                        ((LickerClawActor *)g_player_actor)->state.w = RE2_RTN_DEAD_0;
                    }
                    actor->attack_cooldown = LICKER_ATTACK_COOLDOWN;
                    actor->attack_hit_flag = 1;
                }
            }
        }
        break;
    }
}

void licker_lab_state_circle_strafe(LickerStrafeActor *actor, s32 anim_tbl, s32 anim_data) {

    LickerStrafeActor *tgt;

    switch (actor->state.parts.sub_state) {
    case LICKER_STRAFE_INIT:
        actor->anim_word = LICKER_ANIM_STRAFE_READY;
        actor->height_aim_mode = 4;
        actor->state.hi_lo.sub_word = LICKER_SUB_STEP_1;
        actor->licker_flags |= 2;
    case LICKER_STRAFE_READY_ANIM:
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_FAST) != 0) {
            actor->anim_word = 0;
            actor->state.hi_lo.sub_word = LICKER_SUB_STEP_2;
        }
        tgt = RE2_PTR_GET(actor->target_actor, LickerStrafeActor);
        actor_turn_toward_xz(actor, tgt->pos_x, tgt->pos_z, LICKER_TURN_RATE_MED);
        break;
    case LICKER_STRAFE_MOVE:
        if (actor->dist_to_player < LICKER_STRAFE_CLOSE_DIST) {
            actor->state.word = LICKER_RTN_COMBAT_DECIDE;
        }
        tgt = RE2_PTR_GET(actor->target_actor, LickerStrafeActor);
        actor_turn_toward_xz(actor, tgt->pos_x, tgt->pos_z, LICKER_TURN_RATE_MED);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_STRAFE) != 0) {
            if (actor->dist_to_player > LICKER_STRAFE_FAR_DIST) {
                actor->alert_mode = LICKER_ALERT_LISTEN;
                actor->state.word = RE2_RTN_MOVE_0;
                return;
            }
            if (actor->dist_to_player < LICKER_STRAFE_NEAR_DIST) {
                actor->state.word = LICKER_RTN_COMBAT_DECIDE;
            } else {
                if (!(actor_rand_u8() & 3)) {
                    actor->anim_word = 0;
                    actor->state.hi_lo.sub_word = LICKER_SUB_STEP_2;
                } else {
                    actor->state.hi_lo.sub_word = LICKER_SUB_STEP_2;
                }
            }
        }
        actor_apply_surface_vel(actor, 0, 0);
        break;
    case LICKER_STRAFE_PAUSE:
        if (++actor->state.parts.sub_timer >= 6) {
            actor->anim_word = 0;
            actor->state.hi_lo.sub_word = LICKER_SUB_STEP_2;
        }
        break;
    }
}

void licker_lab_state_listen_alert(LickerListenActor *actor, s32 anim_tbl, s32 anim_data) {

    switch (actor->state.parts.sub_state) {
    case LICKER_LISTEN_INIT:
        actor->anim_word = LICKER_ANIM_LISTEN_IDLE;
        actor->height_aim_mode = 3;
        actor->state.hi_lo.sub_word = LICKER_SUB_STEP_1;
        actor->attack_hit_flag = 0;
        actor->licker_flags &= LICKER_FLAG_CLR_CROUCH;
    case LICKER_LISTEN_HEAD_UP:
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_HALF) != 0) {
            actor->anim_word = LICKER_ANIM_LISTEN_SCAN;
            actor->state.parts.sub_state++;
        }
        break;
    case LICKER_LISTEN_SCAN:
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_FAST) != 0) {
            actor->state.word = LICKER_RTN_RELAX;
        }
        break;
    }
    if (++actor->state.parts.sub_timer >= LICKER_LISTEN_SENSE_DELAY) {
        s32 *r = licker_lab_sense_target_alert(actor);
        actor->target_actor = (s32)RE2_PTR_ADDR(r);
        if (r != NULL) {
            actor->state.word = LICKER_RTN_COMBAT_DECIDE;
        }
    }
}

void licker_lab_state_reposition_crawl(LickerActionActor *actor, s32 anim_tbl, s32 anim_data) {

    u32 dist;
    LickerActionActor *target;

    switch (actor->state.parts.sub_state) {
    case LICKER_REPOS_INIT:
        actor->height_aim_mode = 4;
        actor->anim.word = LICKER_ANIM_CRAWL_SLOW;
        actor->licker_flags |= 2;
        actor->state.parts.sub_state += 1;
    case LICKER_REPOS_CRAWL:
        target = RE2_PTR_GET(actor->target_actor, LickerActionActor);
        actor_turn_toward_xz(actor, target->pos_x, target->pos_z, LICKER_TURN_RATE_SLOW);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), 0);
        actor_apply_local_vel_xz(actor, 0);
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_HALF) != 0) {
            actor->state.word = LICKER_RTN_COMBAT_DECIDE;
        }
        dist = actor->dist_to_player;
        if (dist >= LICKER_REPOS_FAR_DIST) {
            actor->state.word = LICKER_RTN_EVADE;
        } else if (actor->attack_cooldown == 0 && dist < LICKER_STALK_DIST_MAX) {
            actor->state.word = LICKER_RTN_CLAW;
        }
        return;
    }
}

void licker_lab_state_evade_retreat(LickerActionActor *actor, s32 anim_tbl, s32 anim_data) {

    LickerActionActor *target;

    switch (actor->state.parts.sub_state) {
    case LICKER_EVADE_INIT:
        actor->height_aim_mode = 4;
        actor->anim.word = LICKER_ANIM_EVADE_RUN;
        actor->evade_timer = 0;
        actor->obstacle_timer = 0;
        actor->wall_turn_dir = 0;
        actor->licker_flags |= 2;
        actor->state.parts.sub_state += 1;

    case LICKER_EVADE_MOVE:
        if (actor->status_flags & 1) {
            actor->obstacle_timer += 1;
        } else {
            actor->obstacle_timer = 0;
        }
        if (actor->obstacle_timer >= 6) {
            actor->evade_timer += 1;
            if (actor->obstacle_timer >= LICKER_OBSTACLE_AVOID_CNT) {
                if (actor->obstacle_timer == LICKER_OBSTACLE_AVOID_CNT) {
                    actor->wall_turn_dir = 0;
                }
                licker_lab_avoid_wall_obstacle(actor, LICKER_TURN_RATE_EVADE, 0);
            } else {
                actor_turn_toward_xz(actor, actor->home_pos_x, actor->home_pos_z, LICKER_TURN_RATE_EVADE);
            }
        } else {
            if (actor_rand_u8() & 2) {
                target = RE2_PTR_GET(actor->target_actor, LickerActionActor);
                actor_turn_toward_xz(actor, target->pos_x, target->pos_z, LICKER_TURN_RATE_EVADE);
            } else {
                actor_turn_toward_xz(actor, actor->home_pos_x, actor->home_pos_z, LICKER_TURN_RATE_EVADE);
            }
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), 0);
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LICKER_STEP_HALF);
        actor_apply_local_vel_xz(actor, 0);
        actor->evade_timer += 1;
        if (actor->evade_timer >= LICKER_EVADE_MAX_FRAMES) {
            actor->state.word = RE2_RTN_MOVE_0;
        } else if (actor->dist_to_player < LICKER_EVADE_REENGAGE_DIST) {
            actor->state.word = LICKER_RTN_COMBAT_DECIDE;
        }
        break;
    }
}
