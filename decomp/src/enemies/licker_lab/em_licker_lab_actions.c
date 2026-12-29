/* enemies/licker_lab/em_licker_lab_actions.c (12 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x16];
    u8 pad4E[0x12A];
} LickerTonguePart;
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
    LickerTonguePart *parts;
    u8 pad238[0x18];
    LickerTongueActor *attacker;
    u8 pad254[0x1B];
    u8 invuln_flag;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x26];
    u8 tongue_stage;
    u8 pad2B7[0xD];
    LickerTongueActor *target_actor;
    u16 licker_flags;
    s8 attack_cooldown;
    u8 pad2CB[3];
    s8 height_aim_mode;
};
typedef struct {
    u8 pad00[0x4E];
    u16 world_x;
    u16 world_pad0;
    u16 world_y;
    u16 world_pad1;
    u16 world_z;
    u8 pad58[0x120];
} LickerClawPart;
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
    LickerClawPart *parts;
    u8 pad238[0x18];
    LickerClawActor *attacker;
    u8 pad254[0x1B];
    u8 invuln_flag;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x34];
    LickerClawActor *target_actor;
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
    LickerStrafeActor *target_actor;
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
    LickerActionActor *target_actor;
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

extern s32 gte_sqrt_u32();
extern s32 sndmgr_queue_actor_sfx();
extern s32 licker_lab_sense_target_alert(void *);
extern u8 g_player_actor[];
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_surface_vel(void *, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi(void *, void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 em_util_step_anim_secondary(void *, s32, s32, s32);
extern void esp_spawn_basic(s32, s32, void *, const SVECTOR *);
extern void licker_lab_avoid_wall_obstacle(void *, s32, s32);
extern s32 licker_lab_sense_target_floor(void *);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, s32);

void licker_lab_state_patrol_crawl(LickerPatrolActor *actor, s32 anim_tbl, s32 anim_data) {

    actor->height_aim_mode = 4;
    actor->target_actor = licker_lab_sense_target_floor(actor);
    if (actor->target_actor != 0) {
        switch (actor->alert_mode) {
        case LICKER_ALERT_LISTEN:
            actor->state.word = 0x010E0000;
            break;
        case LICKER_ALERT_COMBAT:
            actor->state.word = 0x010F0000;
            break;
        }
    } else {
        switch (actor->state.parts.sub_state) {
        case LICKER_PATROL_INIT:
        case LICKER_PATROL_REPEAT_IDLE:
            actor->anim_word = 0x03002F00;
            actor->wall_turn_dir = 0;
            actor->licker_flags |= 2;
            if (++actor->state.parts.sub_timer >= 2) {
                actor->state.hi_lo.sub_word = 0x0400;
                goto L_init4;
            }
            actor->state.parts.sub_state = 1;
        case LICKER_PATROL_IDLE_ANIM:
            actor_extract_anim_root_delta(actor, anim_tbl, anim_data, 0);
            if (skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x55) != 0) {
                actor->state.parts.sub_state = 3;
            }
            actor_apply_local_vel_xz(actor, 0);
            break;
        case LICKER_PATROL_TRANSITION:
            actor->state.parts.sub_state += skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x10400);
            break;
        L_init4:
            actor->anim_word = 0x01001F00;
        case LICKER_PATROL_CRAWL:
            licker_lab_avoid_wall_obstacle(actor, 12, 0);
            actor_extract_anim_root_delta(actor, anim_tbl, anim_data, 0);
            if (skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x80) != 0) {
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
        actor->anim.word = 0x02000F00;
        actor->height_aim_mode = 3;
        actor->state.parts.sub_state = 1;
        actor->licker_flags &= 0xFFFD;

    case LICKER_TURN_STEP:
        target = actor->target_actor;
        actor_turn_toward_xz(actor, target->pos_x, target->pos_z, 0x60);
        actor_extract_anim_root_delta(actor, anim_tbl, anim_data, 0);
        actor->vel_x /= 4;
        actor->vel_z /= 4;
        actor->state.parts.sub_state += skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x100);
        actor_apply_surface_vel(actor, 0, 0);
        return;
    case LICKER_TURN_PAUSE_INIT:
        actor->anim.word = 0x04000F00;
        actor->state.hi_lo.sub_word = 0x300;

    case LICKER_TURN_PAUSE_WAIT:
        actor->state.parts.sub_timer += 1;
        skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x100);
        if (actor->state.parts.sub_timer >= 5U) {
            actor->state.word = 0x010F0000;
        }
        return;
    }
}

void licker_lab_state_crouch_ready(LickerActionActor *actor, s32 anim_tbl, s32 anim_data) {

    LickerActionActor *target;

    switch (actor->state.parts.sub_state) {
    case LICKER_CROUCH_INIT:
        actor->anim.word = 0x06000F00;
        actor->height_aim_mode = 4;
        actor->licker_flags |= 2;
        actor->state.parts.sub_state += 1;

    case LICKER_CROUCH_ANIM:
        target = actor->target_actor;
        if (target != NULL) {
            actor_turn_toward_xz(actor, target->pos_x, target->pos_z, 0x20);
        }
        if (skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x10100) != 0) {
            actor->height_aim_mode = 3;
            actor->state.word = 0x01050000;
            actor->licker_flags &= 0xFFFD;
        }
        return;
    }
}

void licker_lab_state_relax_to_patrol(LickerActionActor *actor, s32 anim_tbl, s32 anim_data) {

    switch (actor->state.parts.sub_state) {
    case LICKER_RELAX_INIT:
        actor->anim.word = 0x05000F00;
        actor->height_aim_mode = 4;
        actor->licker_flags |= 2;
        actor->state.parts.sub_state += 1;

    case LICKER_RELAX_ANIM:
        if (skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x100) != 0) {
            actor->state.word = 0x01000000;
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
        if (actor->target_actor != NULL) {
            actor->anim.word = 0x02000F00;
            actor->height_aim_mode = 3;
            actor->state.parts.sub_state = 2;
            actor->licker_flags &= 0xFFFD;
            goto chase_target;
        }
        actor->anim.word = 0x04000F00;
        actor->height_aim_mode = 3;
        actor->state.parts.sub_state = 1;
        actor->licker_flags &= 0xFFFD;
listen_for_target:
        actor->target_actor = (LickerActionActor *)licker_lab_sense_target_floor(actor);
        actor->state.parts.sub_timer += 1;
        skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x100);
        if (actor->target_actor == NULL) {
            if (actor->state.parts.sub_timer >= 0x79U) {
                actor->state.word = 0x01040000;
                actor->anim.word = 0x02000F00;
                return;
            }
        } else {
            actor->anim.word = 0x02000F00;
            actor->state.parts.sub_state = 2;
chase_target:
            if (actor_calc_turn_step_xz(actor, actor->target_actor->pos_x, actor->target_actor->pos_z, 0x200) == 0) {
                dx = actor->target_actor->pos_x - actor->pos_x;
                dz = actor->target_actor->pos_z - actor->pos_z;
                if (gte_sqrt_u32(dx * dx + dz * dz) < 0xFA0) {
                    turn_step = actor_calc_turn_step_xz(actor, actor->target_actor->pos_x, actor->target_actor->pos_z, 0x40);
                } else {
                    turn_step = actor_calc_turn_step_xz(actor, actor->target_actor->pos_x, actor->target_actor->pos_z, 0x10);
                    actor->state.parts.sub_timer += 1;
                }
                actor->vel_x = -0x28;
                actor->vel_z = 0;
                actor->rot_y += turn_step;
                actor_apply_local_vel_xz(actor, 0);
            } else {
                actor->state.word = 0x01130000;
            }
            skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x100);
            if ((turn_step << 0x10) == 0) {
                actor->state.word = 0x01020000;
            }
            if (actor->state.parts.sub_timer >= 0x21U) {
                actor->state.word = 0x01050000;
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
        actor->anim.word = 0x01000F00;
        actor->height_aim_mode = 4;
        actor->licker_flags |= 2;
        actor->state.parts.sub_state += 1;
    case LICKER_STALK_STEP:
        if (actor->attack_cooldown == 0) {
            if (actor->dist_to_player < 0x7D0U) {
                target = actor->target_actor;
                if (actor_calc_turn_step_xz(actor, target->pos_x, target->pos_z, 0x300) != 0) {
                    actor->state.word = 0x01020000;
                } else {
                    actor->state.word = 0x01090000;
                }
                return;
            }
        }
        actor_extract_anim_root_delta(actor, anim_tbl, anim_data, 1);
        actor_apply_local_vel_xz(actor, 0);
        skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x10100);
        if (actor->anim.parts.frame == 0x2E) {
            actor->state.word = 0x010F0000;
        }
        return;
    }
}

void licker_lab_state_tongue_attack(LickerTongueActor *actor, s32 anim_tbl, s32 anim_data) {

    SVECTOR tongue_offset = k_licker_lab_tongue_offset_vec;
    LickerTonguePart *part;
    LickerTongueActor *target;
    u8 t;

    part = &actor->parts[9];
    switch (actor->state.parts.sub_state) {
    case LICKER_TONGUE_UNCROUCH:
        actor->state.parts.sub_timer = 0;
        if (actor->licker_flags & 2) {
            actor_turn_toward_xz(actor, actor->target_actor->pos_x, actor->target_actor->pos_z, 0x10);
            actor->state.parts.sub_state += em_util_step_anim_secondary(actor, 6, 0xF, 1);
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
            *anim_word = 0x07000300;
            actor->licker_flags &= 0xFFFD;
            *sub_word = 0x200;
        } else {
            actor->state.word = 0x010F0000;
            break;
        }
    case LICKER_TONGUE_LASH:
        actor_extract_anim_root_delta(actor, anim_tbl, anim_data, 0);
        actor_turn_toward_xz(actor, actor->target_actor->pos_x, actor->target_actor->pos_z, 8);
        if (skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x400) != 0) {
            actor->state.parts.sub_state += 1;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim.parts.frame == 0x11) {
            esp_spawn_basic(0x141800, 0, part->world_mtx, &tongue_offset);
            sndmgr_queue_actor_sfx(5, actor);
        }
        break;
    case LICKER_TONGUE_WAIT_RETRACT:
        if (actor->tongue_stage == 0) {
            actor->state.word = 0x010F0000;
        }
        break;
    }
    t = actor->state.parts.sub_timer;
    actor->state.parts.sub_timer = t + 1;
    if ((u8)(t - 0x11) < 8) {
        if (actor->attack_hit_flag == 0) {
            target = actor->target_actor;
            if (target->invuln_flag == 0) {
                if ((s16)actor_calc_turn_step_xz(actor, target->pos_x, target->pos_z, 0x100) == 0) {
                    if (actor->dist_to_player < k_licker_lab_tongue_range_tbl[actor->state.parts.sub_timer - 0x11]) {
                        actor->target_actor->attacker = actor;
                        actor->target_actor->state.word = 0x02000000;
                        actor->target_actor->state.parts.state_b1 += actor_same_facing_hemi(actor, (LickerTongueActor *)g_player_actor);
                        pad_rumble_add_small(3, 0);
                        pad_rumble_add_ramp(4, 0xFF, 0x32, 2);
                        pad_rumble_add_ramp(0xA, 0x8C, 0x32, 2);
                        if (pl_apply_damage(0x19, 0) & 2) {
                            ((LickerTongueActor *)g_player_actor)->state.word = 0x03000000;
                        }
                        actor->attack_cooldown = 0x28;
                        actor->attack_hit_flag = 1;
                    }
                }
            }
        }
    }
}

void licker_lab_state_claw_slash(LickerClawActor *actor, s32 anim_tbl, s32 anim_data) {

    SVECTOR sv;
    LickerClawPart *part = &actor->parts[13];

    switch (actor->state.b.b2) {
    case LICKER_CLAW_CROUCH_PREP:
        actor->state.b.b3 = 0;
        if (!(actor->licker_flags & 2)) {
            actor->state.b.b2 += em_util_step_anim_secondary(actor, 6, 0xF, 0);
            break;
        }
        actor->state.b.b2++;
    case LICKER_CLAW_INIT:
        actor->anim_word = 0x0F000300;
        actor->height_aim_mode = 4;
        actor->attack_hit_flag = 0;
        actor->licker_flags |= 2;
        actor->state.b.b2++;
    case LICKER_CLAW_SWING:
        actor_extract_anim_root_delta(actor, anim_tbl, anim_data, 0);
        actor_turn_toward_xz(actor, actor->target_actor->pos_x, actor->target_actor->pos_z, 8);
        if (skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x400) != 0) {
            actor->state.w = 0x010F0000;
        }
        actor_apply_local_vel_xz(actor, 0);
        {
            u8 t = actor->state.b.b3++;
            LickerClawActor *tgt = actor->target_actor;
            if (tgt->invuln_flag == 0 && actor->attack_hit_flag == 0 && (u8)(t - 1) < 5 &&
                (s16)actor_calc_turn_step_xz(actor, tgt->pos_x, tgt->pos_z, 0x154) == 0 &&
                actor->dist_to_player < 0xAF0U) {
                if (actor->target_actor->hp >= 0) {
                    actor->target_actor->attacker = actor;
                    actor->target_actor->state.w = 0x02000000;
                    actor->target_actor->state.b.b1 += actor_same_facing_hemi(actor, (LickerClawActor *)g_player_actor);
                    sv.vx = part->world_x;
                    sv.vy = part->world_y + 0xC8;
                    sv.vz = part->world_z;
                    esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv);
                    pad_rumble_add_small(5, 0);
                    pad_rumble_add_ramp(0xB, 0xC8, 0x28, 3);
                    if (pl_apply_damage(0xF, 0) & 2) {
                        ((LickerClawActor *)g_player_actor)->state.w = 0x03000000;
                    }
                    actor->attack_cooldown = 0x28;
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
        actor->anim_word = 0x06050300;
        actor->height_aim_mode = 4;
        actor->state.hi_lo.sub_word = 0x100;
        actor->licker_flags |= 2;
    case LICKER_STRAFE_READY_ANIM:
        if (skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x400) != 0) {
            actor->anim_word = 0;
            actor->state.hi_lo.sub_word = 0x200;
        }
        tgt = actor->target_actor;
        actor_turn_toward_xz(actor, tgt->pos_x, tgt->pos_z, 0x40);
        break;
    case LICKER_STRAFE_MOVE:
        if (actor->dist_to_player < 2500) {
            actor->state.word = 0x010F0000;
        }
        tgt = actor->target_actor;
        actor_turn_toward_xz(actor, tgt->pos_x, tgt->pos_z, 0x40);
        actor_extract_anim_root_delta(actor, anim_tbl, anim_data, 0);
        if (skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x1000) != 0) {
            if (actor->dist_to_player > 8000) {
                actor->alert_mode = 1;
                actor->state.word = 0x01000000;
                return;
            }
            if (actor->dist_to_player < 2000) {
                actor->state.word = 0x010F0000;
            } else {
                if (!(actor_rand_u8() & 3)) {
                    actor->anim_word = 0;
                    actor->state.hi_lo.sub_word = 0x200;
                } else {
                    actor->state.hi_lo.sub_word = 0x200;
                }
            }
        }
        actor_apply_surface_vel(actor, 0, 0);
        break;
    case LICKER_STRAFE_PAUSE:
        if (++actor->state.parts.sub_timer >= 6) {
            actor->anim_word = 0;
            actor->state.hi_lo.sub_word = 0x200;
        }
        break;
    }
}

void licker_lab_state_listen_alert(LickerListenActor *actor, s32 anim_tbl, s32 anim_data) {

    switch (actor->state.parts.sub_state) {
    case LICKER_LISTEN_INIT:
        actor->anim_word = 0x04000F00;
        actor->height_aim_mode = 3;
        actor->state.hi_lo.sub_word = 0x100;
        actor->attack_hit_flag = 0;
        actor->licker_flags &= 0xFFFD;
    case LICKER_LISTEN_HEAD_UP:
        if (skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x100) != 0) {
            actor->anim_word = 0x04000300;
            actor->state.parts.sub_state++;
        }
        break;
    case LICKER_LISTEN_SCAN:
        if (skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x400) != 0) {
            actor->state.word = 0x01040000;
        }
        break;
    }
    if (++actor->state.parts.sub_timer >= 11) {
        s32 r = licker_lab_sense_target_alert(actor);
        actor->target_actor = r;
        if (r != 0) {
            actor->state.word = 0x010F0000;
        }
    }
}

void licker_lab_state_reposition_crawl(LickerActionActor *actor, s32 anim_tbl, s32 anim_data) {

    u32 dist;
    LickerActionActor *target;

    switch (actor->state.parts.sub_state) {
    case LICKER_REPOS_INIT:
        actor->height_aim_mode = 4;
        actor->anim.word = 0x01000F00;
        actor->licker_flags |= 2;
        actor->state.parts.sub_state += 1;
    case LICKER_REPOS_CRAWL:
        target = actor->target_actor;
        actor_turn_toward_xz(actor, target->pos_x, target->pos_z, 0x10);
        actor_extract_anim_root_delta(actor, anim_tbl, anim_data, 0);
        actor_apply_local_vel_xz(actor, 0);
        if (skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x100) != 0) {
            actor->state.word = 0x010F0000;
        }
        dist = actor->dist_to_player;
        if (dist >= 0xFA1U) {
            actor->state.word = 0x01140000;
        } else if (actor->attack_cooldown == 0 && dist < 0x7D0U) {
            actor->state.word = 0x01090000;
        }
        return;
    }
}

void licker_lab_state_evade_retreat(LickerActionActor *actor, s32 anim_tbl, s32 anim_data) {

    LickerActionActor *target;

    switch (actor->state.parts.sub_state) {
    case LICKER_EVADE_INIT:
        actor->height_aim_mode = 4;
        actor->anim.word = 0x16000F00;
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
            if (actor->obstacle_timer >= 0x15) {
                if (actor->obstacle_timer == 0x15) {
                    actor->wall_turn_dir = 0;
                }
                licker_lab_avoid_wall_obstacle(actor, 0x32, 0);
            } else {
                actor_turn_toward_xz(actor, actor->home_pos_x, actor->home_pos_z, 0x32);
            }
        } else {
            if (actor_rand_u8() & 2) {
                target = actor->target_actor;
                actor_turn_toward_xz(actor, target->pos_x, target->pos_z, 0x32);
            } else {
                actor_turn_toward_xz(actor, actor->home_pos_x, actor->home_pos_z, 0x32);
            }
        }
        actor_extract_anim_root_delta(actor, anim_tbl, anim_data, 0);
        skelanim_step_mtx_keyframe(actor, anim_tbl, anim_data, 0x100);
        actor_apply_local_vel_xz(actor, 0);
        actor->evade_timer += 1;
        if (actor->evade_timer >= 0xB4) {
            actor->state.word = 0x01000000;
        } else if (actor->dist_to_player < 0x898U) {
            actor->state.word = 0x010F0000;
        }
        break;
    }
}
