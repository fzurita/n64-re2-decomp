/* Merged Pure-C TU: ovl16/ovl16_mod_02 (12 TUs, profile=gcc281_o2_asn64) */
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
    s32 state_word;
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
    u8 *parts_base;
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
    s32 state_word;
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
    s32 state_word;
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

extern const SVECTOR k_licker_lab_tongue_offset_vec;
extern u16 k_licker_lab_tongue_range_tbl[];
extern s32 g_licker_lab_active_tongue_id;
extern s32 k_gte_identity_mtx;

extern s32 gte_sqrt_u32();
extern s32 sndmgr_queue_actor_sfx();
extern s32 licker_lab_sense_target_alert(void *);

void licker_lab_state_patrol_crawl(LickerPatrolActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_apply_surface_vel(void *, s32, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, s32);
    extern s32 licker_lab_sense_target_floor(void *);
    extern void licker_lab_avoid_wall_obstacle(void *, s32, s32);

    arg0->height_aim_mode = 4;
    arg0->target_actor = licker_lab_sense_target_floor(arg0);
    if (arg0->target_actor != 0) {
        switch (arg0->alert_mode) {
        case LICKER_ALERT_LISTEN:
            arg0->state_word = 0x010E0000;
            break;
        case LICKER_ALERT_COMBAT:
            arg0->state_word = 0x010F0000;
            break;
        }
    } else {
        switch (*((u8 *)arg0 + 6)) {
        case LICKER_PATROL_INIT:
        case LICKER_PATROL_REPEAT_IDLE:
            arg0->anim_word = 0x03002F00;
            arg0->wall_turn_dir = 0;
            arg0->licker_flags |= 2;
            if (++(*((u8 *)arg0 + 7)) >= 2) {
                *(u16 *)((u8 *)arg0 + 6) = 0x0400;
                goto L_init4;
            }
            *((u8 *)arg0 + 6) = 1;
        case LICKER_PATROL_IDLE_ANIM:
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x55) != 0) {
                *((u8 *)arg0 + 6) = 3;
            }
            actor_apply_local_vel_xz(arg0, 0);
            break;
        case LICKER_PATROL_TRANSITION:
            *((u8 *)arg0 + 6) += skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x10400);
            break;
        L_init4:
            arg0->anim_word = 0x01001F00;
        case LICKER_PATROL_CRAWL:
            licker_lab_avoid_wall_obstacle(arg0, 12, 0);
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x80) != 0) {
                if ((actor_rand_u8() & 3) == 0) {
                    *(u16 *)((u8 *)arg0 + 6) = 0;
                }
            }
            actor_apply_surface_vel(arg0, 0, 0);
            break;
        }
    }
}

void licker_lab_state_turn_to_target(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_surface_vel();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_mtx_keyframe();

    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case LICKER_TURN_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);

    case LICKER_TURN_STEP:
        temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
        actor_turn_toward_xz(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x60);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) /= 4;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) /= 4;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100));
        actor_apply_surface_vel(arg0, 0, 0);
        return;
    case LICKER_TURN_PAUSE_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000F00;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;

    case LICKER_TURN_PAUSE_WAIT:
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) >= 5U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
        return;
    }
}

void licker_lab_state_crouch_ready(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_turn_toward_xz();
    extern s32 skelanim_step_mtx_keyframe();

    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case LICKER_CROUCH_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x06000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case LICKER_CROUCH_ANIM:
        temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
        if (temp_v0 != NULL) {
            actor_turn_toward_xz(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x20);
        }
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x10100) != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
        }
        return;
    }
}

void licker_lab_state_relax_to_patrol(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_mtx_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case LICKER_RELAX_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case LICKER_RELAX_ANIM:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        }
        return;
    }
}

void licker_lab_state_rush_chase(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 skelanim_step_mtx_keyframe();
    extern s32 licker_lab_sense_target_floor();

    s32 temp_lo;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_s1;
    u8 temp_v1;
    void *temp_a0;
    void *temp_v0;
    void *temp_v0_4;
    void *temp_v0_5;

    ; 
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case LICKER_RUSH_INIT:
        if ((*(s32 **)((s8 *)(arg0) + (0x2C4))) != NULL) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
            (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
            goto chase_target;
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 3;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) & 0xFFFD);
listen_for_target:
        (*(s32 **)((s8 *)(arg0) + (0x2C4))) = licker_lab_sense_target_floor(arg0);
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        if ((*(s32 **)((s8 *)(arg0) + (0x2C4))) == NULL) {
            if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) >= 0x79U) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
                (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
                return;
            }
        } else {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
chase_target:
            temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
            if (actor_calc_turn_step_xz(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x200) == 0) {
                temp_a0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                temp_v0_2 = (*(s32 *)((s8 *)(temp_a0) + (0x28))) - (*(s32 *)((s8 *)(arg0) + (0x28)));
                temp_v0_3 = (*(s32 *)((s8 *)(temp_a0) + (0x30))) - (*(s32 *)((s8 *)(arg0) + (0x30)));
                if (gte_sqrt_u32(temp_v0_2 * temp_v0_2 + temp_v0_3 * temp_v0_3) < 0xFA0) {
                    temp_v0_4 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                    var_s1 = actor_calc_turn_step_xz(arg0, (*(s32 *)((s8 *)(temp_v0_4) + (0x28))), (*(s32 *)((s8 *)(temp_v0_4) + (0x30))), 0x40);
                } else {
                    temp_v0_5 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                    var_s1 = actor_calc_turn_step_xz(arg0, (*(s32 *)((s8 *)(temp_v0_5) + (0x28))), (*(s32 *)((s8 *)(temp_v0_5) + (0x30))), 0x10);
                    (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
                }
                (*(s16 *)((s8 *)(arg0) + (0x1E0))) = -0x28;
                (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
                (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + var_s1);
                actor_apply_local_vel_xz(arg0, 0);
            } else {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01130000;
            }
            skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
            if ((var_s1 << 0x10) == 0) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
            }
            if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) >= 0x21U) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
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

void licker_lab_state_stalk_approach(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_mtx_keyframe();

    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case LICKER_STALK_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
    case LICKER_STALK_STEP:
        if ((*(u8 *)((s8 *)(arg0) + (0x2CA))) == 0) {
            if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x7D0U) {
                temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
                if (actor_calc_turn_step_xz(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x300) != 0) {
                    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
                } else {
                    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
                }
                return;
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 1);
        actor_apply_local_vel_xz(arg0, 0);
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x10100);
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0x2E) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
        return;
    }
}

void licker_lab_state_tongue_attack(LickerTongueActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_same_facing_hemi();
    extern s32 actor_extract_anim_root_delta();
    extern s32 em_util_step_anim_secondary();
    extern s32 esp_spawn_basic();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_ramp();
    extern s32 pl_apply_damage();
    extern s32 skelanim_step_mtx_keyframe();
    extern LickerTongueActor g_player_actor;

    SVECTOR sp10 = k_licker_lab_tongue_offset_vec;
    u8 *p;
    LickerTongueActor *target;
    u8 t;

    p = arg0->parts_base + 0xD38;
    switch (arg0->state.parts.sub_state) {
    case LICKER_TONGUE_UNCROUCH:
        arg0->state.parts.sub_timer = 0;
        if (arg0->licker_flags & 2) {
            actor_turn_toward_xz(arg0, arg0->target_actor->pos_x, arg0->target_actor->pos_z, 0x10);
            arg0->state.parts.sub_state += em_util_step_anim_secondary(arg0, 6, 0xF, 1);
            break;
        }
        arg0->state.parts.sub_state += 1;
    case LICKER_TONGUE_ACQUIRE_LOCK:
        if (g_licker_lab_active_tongue_id == 0) {
            s32 *anim_word = &arg0->anim.word;
            u16 *sub_word = &arg0->state.hi_lo.sub_word;
            g_licker_lab_active_tongue_id = arg0->slot_id;
            arg0->attack_hit_flag = 0;
            arg0->tongue_stage = 1;
            arg0->height_aim_mode = 3;
            *anim_word = 0x07000300;
            arg0->licker_flags &= 0xFFFD;
            *sub_word = 0x200;
        } else {
            arg0->state.word = 0x010F0000;
            break;
        }
    case LICKER_TONGUE_LASH:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_turn_toward_xz(arg0, arg0->target_actor->pos_x, arg0->target_actor->pos_z, 8);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->state.parts.sub_state += 1;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (arg0->anim.parts.frame == 0x11) {
            esp_spawn_basic(0x141800, 0, p + 0x38, &sp10);
            sndmgr_queue_actor_sfx(5, arg0);
        }
        break;
    case LICKER_TONGUE_WAIT_RETRACT:
        if (arg0->tongue_stage == 0) {
            arg0->state.word = 0x010F0000;
        }
        break;
    }
    t = arg0->state.parts.sub_timer;
    arg0->state.parts.sub_timer = t + 1;
    if ((u8)(t - 0x11) < 8) {
        if (arg0->attack_hit_flag == 0) {
            target = arg0->target_actor;
            if (target->invuln_flag == 0) {
                if ((s16)actor_calc_turn_step_xz(arg0, target->pos_x, target->pos_z, 0x100) == 0) {
                    if (arg0->dist_to_player < k_licker_lab_tongue_range_tbl[arg0->state.parts.sub_timer - 0x11]) {
                        arg0->target_actor->attacker = arg0;
                        arg0->target_actor->state.word = 0x02000000;
                        arg0->target_actor->state.parts.state_b1 += actor_same_facing_hemi(arg0, &g_player_actor);
                        pad_rumble_add_small(3, 0);
                        pad_rumble_add_ramp(4, 0xFF, 0x32, 2);
                        pad_rumble_add_ramp(0xA, 0x8C, 0x32, 2);
                        if (pl_apply_damage(0x19, 0) & 2) {
                            g_player_actor.state.word = 0x03000000;
                        }
                        arg0->attack_cooldown = 0x28;
                        arg0->attack_hit_flag = 1;
                    }
                }
            }
        }
    }
}

void licker_lab_state_claw_slash(LickerClawActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(LickerClawActor *, s32);
    extern void actor_turn_toward_xz(LickerClawActor *, s32, s32, s32);
    extern s16 actor_calc_turn_step_xz(LickerClawActor *, s32, s32, s32);
    extern s32 actor_same_facing_hemi(LickerClawActor *, LickerClawActor *);
    extern void actor_extract_anim_root_delta(LickerClawActor *, s32, s32, s32);
    extern s32 em_util_step_anim_secondary(LickerClawActor *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);
    extern s32 skelanim_step_mtx_keyframe(LickerClawActor *, s32, s32, s32);
    extern LickerClawActor g_player_actor;

    SVECTOR sv;
    LickerClawPart *part = &arg0->parts[13];

    switch (arg0->state.b.b2) {
    case LICKER_CLAW_CROUCH_PREP:
        arg0->state.b.b3 = 0;
        if (!(arg0->licker_flags & 2)) {
            arg0->state.b.b2 += em_util_step_anim_secondary(arg0, 6, 0xF, 0);
            break;
        }
        arg0->state.b.b2++;
    case LICKER_CLAW_INIT:
        arg0->anim_word = 0x0F000300;
        arg0->height_aim_mode = 4;
        arg0->attack_hit_flag = 0;
        arg0->licker_flags |= 2;
        arg0->state.b.b2++;
    case LICKER_CLAW_SWING:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_turn_toward_xz(arg0, arg0->target_actor->pos_x, arg0->target_actor->pos_z, 8);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->state.w = 0x010F0000;
        }
        actor_apply_local_vel_xz(arg0, 0);
        {
            u8 t = arg0->state.b.b3++;
            LickerClawActor *tgt = arg0->target_actor;
            if (tgt->invuln_flag == 0 && arg0->attack_hit_flag == 0 && (u8)(t - 1) < 5 &&
                actor_calc_turn_step_xz(arg0, tgt->pos_x, tgt->pos_z, 0x154) == 0 &&
                arg0->dist_to_player < 0xAF0U) {
                if (arg0->target_actor->hp >= 0) {
                    arg0->target_actor->attacker = arg0;
                    arg0->target_actor->state.w = 0x02000000;
                    arg0->target_actor->state.b.b1 += actor_same_facing_hemi(arg0, &g_player_actor);
                    sv.vx = part->world_x;
                    sv.vy = part->world_y + 0xC8;
                    sv.vz = part->world_z;
                    esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv);
                    pad_rumble_add_small(5, 0);
                    pad_rumble_add_ramp(0xB, 0xC8, 0x28, 3);
                    if (pl_apply_damage(0xF, 0) & 2) {
                        g_player_actor.state.w = 0x03000000;
                    }
                    arg0->attack_cooldown = 0x28;
                    arg0->attack_hit_flag = 1;
                }
            }
        }
        break;
    }
}

void licker_lab_state_circle_strafe(LickerStrafeActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_surface_vel(void *, s32, s32);
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, s32);

    LickerStrafeActor *tgt;

    switch (*((u8 *)arg0 + 6)) {
    case LICKER_STRAFE_INIT:
        arg0->anim_word = 0x06050300;
        arg0->height_aim_mode = 4;
        *(u16 *)((u8 *)arg0 + 6) = 0x100;
        arg0->licker_flags |= 2;
    case LICKER_STRAFE_READY_ANIM:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->anim_word = 0;
            *(u16 *)((u8 *)arg0 + 6) = 0x200;
        }
        tgt = arg0->target_actor;
        actor_turn_toward_xz(arg0, tgt->pos_x, tgt->pos_z, 0x40);
        break;
    case LICKER_STRAFE_MOVE:
        if (arg0->dist_to_player < 2500) {
            arg0->state_word = 0x010F0000;
        }
        tgt = arg0->target_actor;
        actor_turn_toward_xz(arg0, tgt->pos_x, tgt->pos_z, 0x40);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            if (arg0->dist_to_player > 8000) {
                arg0->alert_mode = 1;
                arg0->state_word = 0x01000000;
                return;
            }
            if (arg0->dist_to_player < 2000) {
                arg0->state_word = 0x010F0000;
            } else {
                if (!(actor_rand_u8() & 3)) {
                    arg0->anim_word = 0;
                    *(u16 *)((u8 *)arg0 + 6) = 0x200;
                } else {
                    *(u16 *)((u8 *)arg0 + 6) = 0x200;
                }
            }
        }
        actor_apply_surface_vel(arg0, 0, 0);
        break;
    case LICKER_STRAFE_PAUSE:
        if (++(*((u8 *)arg0 + 7)) >= 6) {
            arg0->anim_word = 0;
            *(u16 *)((u8 *)arg0 + 6) = 0x200;
        }
        break;
    }
}

void licker_lab_state_listen_alert(LickerListenActor *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, s32);

    switch (*((u8 *)arg0 + 6)) {
    case LICKER_LISTEN_INIT:
        arg0->anim_word = 0x04000F00;
        arg0->height_aim_mode = 3;
        *(u16 *)((u8 *)arg0 + 6) = 0x100;
        arg0->attack_hit_flag = 0;
        arg0->licker_flags &= 0xFFFD;
    case LICKER_LISTEN_HEAD_UP:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->anim_word = 0x04000300;
            (*((u8 *)arg0 + 6))++;
        }
        break;
    case LICKER_LISTEN_SCAN:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->state_word = 0x01040000;
        }
        break;
    }
    if (++(*((u8 *)arg0 + 7)) >= 11) {
        s32 r = licker_lab_sense_target_alert(arg0);
        arg0->target_actor = r;
        if (r != 0) {
            arg0->state_word = 0x010F0000;
        }
    }
}

void licker_lab_state_reposition_crawl(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_mtx_keyframe();

    u32 temp_v1_2;
    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case LICKER_REPOS_INIT:
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2C8))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
    case LICKER_REPOS_CRAWL:
        temp_v0 = (*(s32 **)((s8 *)(arg0) + (0x2C4)));
        actor_turn_toward_xz(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x10);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_apply_local_vel_xz(arg0, 0);
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
        temp_v1_2 = (*(u32 *)((s8 *)(arg0) + (0x28C)));
        if (temp_v1_2 >= 0xFA1U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01140000;
        } else if ((*(u8 *)((s8 *)(arg0) + (0x2CA))) == 0 && temp_v1_2 < 0x7D0U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01090000;
        }
        return;
    }
}

void licker_lab_state_evade_retreat(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_mtx_keyframe();
    extern s32 licker_lab_avoid_wall_obstacle();

    u8 temp_v1;
    void *temp_v0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case LICKER_EVADE_INIT:
        (*(s8 *)((s8 *)(arg0) + (0x2CE))) = 4;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x16000F00;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0U;
        (*(s8 *)((s8 *)(arg0) + (0x2CC))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x2C8))) |= 2;
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case LICKER_EVADE_MOVE:
        if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) += 1;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0U;
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) >= 6) {
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) += 1;
            if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) >= 0x15) {
                if ((*(s16 *)((s8 *)(arg0) + (0x1F6))) == 0x15) {
                    (*(s8 *)((s8 *)(arg0) + (0x2CC))) = 0;
                }
                licker_lab_avoid_wall_obstacle(arg0, 0x32, 0);
            } else {
                actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x32);
            }
        } else {
            if (actor_rand_u8() & 2) {
                temp_v0 = (*(void **)((s8 *)(arg0) + (0x2C4)));
                actor_turn_toward_xz(arg0, (*(s32 *)((s8 *)(temp_v0) + (0x28))), (*(s32 *)((s8 *)(temp_v0) + (0x30))), 0x32);
            } else {
                actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x32);
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) += 1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) >= 0xB4) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        } else if ((*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x898U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x010F0000;
        }
        break;
    }
}
