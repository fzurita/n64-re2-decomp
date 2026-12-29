/* game/world/event_actor_ctrl.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef enum EvtActWaypointStep {
    EVTACT_WP_INIT = 0,
    EVTACT_WP_TURN = 1,
    EVTACT_WP_MOVE = 2
} EvtActWaypointStep;

typedef enum EvtActAnimStep {
    EVTACT_ANIM_INIT   = 0,
    EVTACT_ANIM_ACTIVE = 1,
    EVTACT_ANIM_DONE   = 2
} EvtActAnimStep;

typedef struct {
    u8 pad_0[0x5];
    u8 routine_1;
    u8 pad_1[0x2];
    u8 actor_id;
    u8 pad_2[0x19B];
    s32 ext_anim_tbl;
    u8 pad_3[0x2];
    u16 route_flg;
    u8 pad_4[0x6C];
    s32 ext_anim_data;
    u8 pad_5[0x4C];
    u16 ctrl_flg;
    u8 pad_6[0xA];
    s16 goal_x;
    s16 goal_z;
} EvtActDispatchWork;
typedef struct {
    s16 a[3];
} EvtWalkAnimIds;
typedef struct {
    u8 spd_fwd;
    u8 spd_alt;
} EvtWalkSpeedPair;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 actor_id;
    u8 pad9[0x1D7];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    s16 spd_rot_y;
    s32 anim_ctrl;
    u8 pad1EC[0x30];
    s32 anim_tbl;
    s32 anim_data;
    u8 pad224[0x43];
    u8 done_flag_bit;
    u16 ctrl_flg;
} EvtActWalkWork;
typedef struct {
    s16 a[3];
} EvtRunWalkAnimIds;
typedef struct {
    u8 a[3];
} EvtRunAnimIds;
typedef struct {
    u8 a;
    u8 b;
} EvtRunSpeedPair;
typedef struct {
    u8 pad0[5];
    s8 routine_1;
    u8 routine_2;
    u8 pad7;
    u8 actor_id;
    u8 pad9[0x1D7];
    s16 spd_x;
    u8 pad1E2[2];
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1EC[0x30];
    s32 anim_tbl;
    s32 anim_data;
    u8 pad224[0x43];
    u8 done_flag_bit;
    u16 ctrl_flg;
} EvtActRunWork;
typedef struct {
    u16 v[3];
} EvtIdleAnimIds;
typedef struct {
    u8 pad0[0x21C];
    s32 primary_anim_tbl;
    s32 primary_anim_data;
    s32 secondary_anim_tbl;
    s32 secondary_anim_data;
    s32 weapon_anim_tbl;
    s32 weapon_anim_data;
} EvtActBankWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x1E1];
    s32 anim_ctrl;
    u8 pad1EC[0x30];
    s32 anim_tbl;
    s32 anim_data;
} EvtActIdleWork;
typedef struct {
    u8 spd_val;
    u8 spd_alt;
} EvtWalkBackSpeedEntry;
typedef struct {
    u8 pad0[5];
    s8 routine_1;
    u8 routine_2;
    u8 pad7;
    u8 actor_id;
    u8 pad9[0x1D7];
    s16 spd_x;
    u8 pad1E2[2];
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1EC[0x7B];
    u8 done_flag_bit;
    u16 ctrl_flg;
} EvtActWalkBackWork;
typedef struct {
    u8 spd_val;
    u8 spd_alt;
} EvtLimpBackSpeedEntry;
typedef struct {
    u8 pad0[5];
    s8 routine_1;
    u8 routine_2;
    u8 pad7;
    u8 actor_id;
    u8 pad9[0x1D7];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1EC[0x7B];
    u8 done_flag_bit;
    u16 ctrl_flg;
} EvtActLimpBackWork;
typedef struct { s16 a[3]; } EvtTurnAnimIds;
typedef struct {
    u8 pad0[5]; s8 routine_1; u8 routine_2; u8 pad7[0x1E1];
    s32 anim_ctrl; u8 pad1EC[0x30];
    s32 anim_tbl; s32 anim_data; u8 pad224[0x43];
    u8 done_flag_bit; u16 ctrl_flg;
} EvtActTurnWork;
typedef struct {
    u8 spd_val;
    u8 spd_alt;
} EvtAvoidWalkSpeedEntry;
typedef struct {
    u8 pad0[5];
    s8 routine_1;
    u8 routine_2;
    u8 pad07;
    u8 actor_id;
    u8 pad09[0x1A3];
    u16 sca_flg;
    u8 pad1AE[0x32];
    s16 spd_x;
    u8 pad1E2[2];
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1EC[0x30];
    s32 anim_tbl;
    s32 anim_data;
    u8 pad224[0x43];
    u8 done_flag_bit;
    u16 ctrl_flg;
} EvtActAvoidWalkWork;
typedef struct {
    s16 a[3];
} EvtAngleAnimIds;
typedef struct {
    u8 pad0[5];
    s8 routine_1;
    u8 routine_2;
    u8 pad7[0x1E1];
    s32 anim_ctrl;
    u8 pad1EC[0x30];
    s32 anim_tbl;
    s32 anim_data;
    u8 pad224[0x43];
    u8 done_flag_bit;
    u16 ctrl_flg;
} EvtActAngleWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 be_flg;
    u8 pad4[0x34];
    u8 world_mat_ref;
    u8 pad39[0xF7];
    s32 shade_lvl;
    s32 shade_rgb;
    u8 pad138[0x40];
} EvtBurnPartWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x25];
    s32 pos_y;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_ctrl;
    u8 pad1EC[8];
    u16 yaw_offset;
    u8 pad1F6[0x10];
    s8 rise_cnt;
    s8 fall_cnt;
    u8 pad208[0x1C];
    s32 sec_anim_tbl;
    s32 sec_anim_data;
    u8 pad22C[8];
    EvtBurnPartWork *parts;
    u8 pad238[0x24];
    u8 fx_flg;
} EvtActBurnWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x5F];
    u16 rot_y;
    u8 pad68[0x182];
    s8 blend_flg;
    u8 pad1EB[0x7D];
    u16 ctrl_flg;
    u8 pad26A[6];
    u16 turn_step;
    u16 end_yaw_delta;
} EvtActStepAnimWork;
typedef struct {
    u8 pad0[0x19A7A];
    u16 footstep_snd_flg;
} EvtGameStateFootstep;
typedef struct {
    u8 pad0[0x214];
    s32 *keyframe_flg_ptr;
    u8 pad1[0x48];
    s16 dest_x;
    s16 dest_z;
    u8 pad2[0xC];
    s16 turn_step;
} EvtActTurnPointWork;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    u8 pad6[0x22];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    u16 spd_x;
    u8 pad1E2[0x32];
    u32 *keyframe_flg_ptr;
    u8 pad218[0x48];
    s16 dest_x;
    s16 dest_z;
    u8 pad264[0xC];
    s16 turn_step;
} EvtActMovePointWork;
typedef struct {
    u8 pad0[0x214];
    s32 *keyframe_flg_ptr;
    u8 pad218[0x48];
    s16 dest_x;
    s16 dest_z;
} EvtActRotateYawWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x5F];
    u16 rot_y;
    u8 pad68[0x182];
    s8 blend_flg;
    u8 pad1EB[0x29];
    u32 *keyframe_flg_ptr;
    u8 pad218[0x50];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } ctrl_flg;
    u8 pad26A[6];
    u16 turn_step;
    u16 end_yaw_delta;
} EvtActRootmotWork;

extern void (*k_evtact_action_handler_table[])(EvtActDispatchWork *, s32, s32);
extern EvtRunAnimIds k_evtact_run_anim_ids;
extern EvtRunSpeedPair k_evtact_run_speed_table[];
extern EvtIdleAnimIds k_evtact_idle_anim_ids;
extern EvtWalkBackSpeedEntry k_evtact_walk_back_speed_table[];
extern EvtLimpBackSpeedEntry k_evtact_limp_back_speed_table[];
extern s32 g_sca_last_hit_col_ptr;
extern EvtGameStateFootstep g_game_state;
extern const EvtWalkAnimIds k_evtact_walk_anim_ids;
extern EvtWalkSpeedPair k_evtact_walk_speed_table[];
extern u8 g_room_flags[];

extern void col_em_check_climb_drop(void *);
extern void bitflag_set(void *, u32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void actor_turn_toward_xz(void *, s16, s16, s16);
extern void sndmgr_play_footstep_sfx(s32, u32, void *);

extern void actor_pin_foot_ik_anchor(EvtActDispatchWork *, s32, s32);
extern void blk_path_update_enemy_route(EvtActDispatchWork *, s32 *, s32, s32);
extern s32 sca_trigger_stairs(EvtActAvoidWalkWork *, s32, s32);
extern void actor_apply_grapple_offset(EvtActBurnWork *, s32, s32, s32);
extern u8 actor_rand_u8(void);
extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern s32 actor_calc_turn_step_xz(EvtActTurnPointWork *, s16, s16, s32);
extern void actor_apply_local_vel_xz(EvtActMovePointWork *, s32);
extern s32 gte_sqrt_u32(s32);
extern void actor_turn_toward_yaw(EvtActRotateYawWork *, s32, s32);
extern s32 actor_calc_turn_step_yaw(EvtActRotateYawWork *, s32, s32);
extern void actor_apply_local_vel_yz(EvtActRootmotWork *, s32, s32);
extern void actor_extract_anim_root_delta(EvtActRootmotWork *, s32, s32, s32);
extern void *memcpy(void *, const void *, u32);
extern u8 *arena_malloc_wrap(s32);
void evtact_step_anim(EvtActStepAnimWork *actor, s32 anim_tbl, s32 anim_data);
u8 evtact_turn_toward_point(EvtActTurnPointWork *actor, s32 anim_tbl, s32 anim_data);
u8 evtact_move_toward_point(EvtActMovePointWork *actor, s32 anim_tbl, s32 anim_data);
u8 evtact_rotate_toward_yaw(EvtActRotateYawWork *actor, s32 anim_tbl, s32 anim_data);
void evtact_step_rootmot_anim(EvtActRootmotWork *actor, s32 anim_tbl, s32 anim_data);
s32 re2_strlen(u8 *str);

void evtact_dispatch_action(EvtActDispatchWork *actor, s32 anim_tbl, s32 anim_data) {
    s32 goal_pos[3];
    s32 cur_anim_tbl = anim_tbl;
    s32 cur_anim_data = anim_data;

    if (actor->actor_id < 0x10U) {
        if (!(actor->route_flg & 0x4000)) {
            actor->route_flg |= 0x5000;
        }
        if (!(actor->route_flg & 0x1000)) {
            s32 z;
            goal_pos[0] = actor->goal_x;
            z = actor->goal_z;
            goal_pos[1] = 0;
            goal_pos[2] = z;
            blk_path_update_enemy_route(actor, goal_pos, 0, 0);
        }
    }
    if ((u32)(actor->actor_id - 0x10) < 0x10U) {
        cur_anim_tbl = actor->ext_anim_tbl;
        cur_anim_data = actor->ext_anim_data;
    }
    if (actor->ctrl_flg & 0x10) {
        if (actor->ctrl_flg & 0x20) {
            goto skip_call;
        }
    }
    k_evtact_action_handler_table[actor->routine_1](actor, cur_anim_tbl, cur_anim_data);
skip_call:
    actor->ctrl_flg ^= 0x20;
    if (actor->ctrl_flg & 1) {
        actor_pin_foot_ik_anchor(actor, 0, 0);
    }
    if (actor->ctrl_flg & 2) {
        actor_pin_foot_ik_anchor(actor, 0, 1);
    }
}

void evtact_play_bank_weapon(EvtActBankWork *actor) {
    evtact_step_anim((EvtActStepAnimWork *)actor, actor->weapon_anim_tbl, actor->weapon_anim_data);
}

void evtact_play_bank_direct(void *actor, s32 anim_tbl, s32 anim_data) {
    evtact_step_anim(actor, anim_tbl, anim_data);
}

void evtact_play_bank_primary(EvtActBankWork *actor) {
    evtact_step_anim((EvtActStepAnimWork *)actor, actor->primary_anim_tbl, actor->primary_anim_data);
}

void evtact_play_bank_secondary(EvtActBankWork *actor) {
    evtact_step_anim((EvtActStepAnimWork *)actor, actor->secondary_anim_tbl, actor->secondary_anim_data);
}

void evtact_walk_to_waypoint(EvtActWalkWork *actor) {
    EvtWalkAnimIds s = k_evtact_walk_anim_ids;
    s32 idx;

    switch (actor->routine_2) {
    case EVTACT_WP_INIT:
        if (actor->actor_id < 16) {
            actor->spd_x = k_evtact_walk_speed_table[actor->actor_id + 16].spd_fwd;
        } else {
            actor->spd_x = k_evtact_walk_speed_table[actor->actor_id - 64].spd_fwd;
        }
        actor->spd_z = 0;
        {
            s32 v = s.a[0];
            actor->routine_2 = 1;
            actor->anim_ctrl = (v << 24) + 0x700;
        }
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point(actor, actor->anim_tbl, actor->anim_data)) {
            actor->routine_2 = 2;
        }
        break;
    case EVTACT_WP_MOVE:
        col_em_check_climb_drop(actor);
        if (evtact_move_toward_point(actor, actor->anim_tbl, actor->anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = 6;
            actor->routine_2 = 0;
            if (actor->ctrl_flg & 4) {
                actor->routine_1 = 4;
                actor->routine_2 = 2;
            }
        }
        break;
    }
}

void evtact_run_to_waypoint(EvtActRunWork *actor) {
    EvtWalkAnimIds walk_ids = k_evtact_walk_anim_ids;
    EvtRunAnimIds run_ids = k_evtact_run_anim_ids;
    s32 state = actor->routine_2;

    switch (state) {
    case EVTACT_WP_INIT:
        if (actor->actor_id < 0x10) {
            actor->spd_x = k_evtact_run_speed_table[actor->actor_id + 0x10].a;
        } else {
            actor->spd_x = k_evtact_run_speed_table[actor->actor_id - 0x40].a;
        }
        actor->spd_z = 0;
        actor->anim_ctrl = (walk_ids.a[0] << 24) + 0x700;
        actor->routine_2 = 1;
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point(actor, actor->anim_tbl, actor->anim_data)) {
            actor->anim_ctrl = (run_ids.a[0] << 24) + 0x700;
            actor->routine_2 = 2;
        }
        break;
    case EVTACT_WP_MOVE:
        col_em_check_climb_drop(actor);
        if (evtact_move_toward_point(actor, actor->anim_tbl, actor->anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = 6;
            actor->routine_2 = 0;
            if (actor->ctrl_flg & 4) {
                actor->routine_1 = 5;
                actor->routine_2 = state;
            }
        }
        break;
    }
}

void evtact_loop_idle_anim(EvtActIdleWork *actor) {
    EvtIdleAnimIds idle_ids = k_evtact_idle_anim_ids;

    switch (actor->routine_2) {
    case EVTACT_ANIM_INIT:
        actor->anim_ctrl = (idle_ids.v[0] << 24) + 0x700;
        actor->routine_2 = 1;
    case EVTACT_ANIM_ACTIVE:
        skelanim_step_euler_keyframe(actor, actor->anim_tbl, actor->anim_data, 0x200);
        break;
    }
}

void evtact_walk_back_to_waypoint(EvtActWalkBackWork *actor, s32 anim_tbl, s32 anim_data) {
    switch (actor->routine_2) {
    case EVTACT_ANIM_INIT:
        if (actor->actor_id < 0x10U) {
            actor->spd_x = -k_evtact_walk_back_speed_table[actor->actor_id + 0x10].spd_val;
        } else {
            actor->spd_x = -k_evtact_walk_back_speed_table[actor->actor_id - 0x40].spd_val;
        }
        actor->anim_ctrl = 0x700;
        actor->spd_z = 0;
        actor->routine_2 = 1;
    case EVTACT_ANIM_ACTIVE:
        if (evtact_move_toward_point(actor, anim_tbl, anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = 6;
            actor->routine_2 = 0;
            if (actor->ctrl_flg & 4) {
                actor->routine_1 = 7;
                actor->routine_2 = 2;
            }
        }
        return;
    }
}

void evtact_limp_back_to_waypoint(EvtActLimpBackWork *actor, s32 anim_tbl, s32 anim_data) {
    switch (actor->routine_2) {
    case EVTACT_ANIM_INIT:
        if (actor->actor_id < 0x10U) {
            actor->spd_x = -k_evtact_limp_back_speed_table[actor->actor_id + 0x10].spd_val;
            actor->spd_y = (-k_evtact_limp_back_speed_table[actor->actor_id + 0x10].spd_val) >> 16;
        } else {
            actor->spd_x = -k_evtact_limp_back_speed_table[actor->actor_id - 0x40].spd_val;
            actor->spd_y = (-k_evtact_limp_back_speed_table[actor->actor_id - 0x40].spd_val) >> 16;
        }
        actor->anim_ctrl = 0x01000700;
        actor->spd_z = 0;
        actor->routine_2 = 1;
    case EVTACT_ANIM_ACTIVE:
        if (evtact_move_toward_point(actor, anim_tbl, anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = 6;
            actor->routine_2 = 0;
            if (actor->ctrl_flg & 4) {
                actor->routine_1 = 8;
                actor->routine_2 = 2;
            }
        }
        return;
    }
}

void evtact_turn_to_waypoint(EvtActTurnWork *actor) {
    EvtWalkAnimIds s = k_evtact_walk_anim_ids;
    switch (actor->routine_2) {
    case EVTACT_WP_INIT:
        actor->anim_ctrl = (s.a[0] << 24) + 0x700;
        actor->routine_2 = 1;
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point(actor, actor->anim_tbl, actor->anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = 6;
            actor->routine_2 = 0;
            if (actor->ctrl_flg & 4) {
                actor->routine_1 = 9;
                actor->routine_2 = 2;
            }
        }
        break;
    }
}

void evtact_rootmot_bank_weapon(EvtActBankWork *actor) {
    evtact_step_rootmot_anim((EvtActRootmotWork *)actor, actor->weapon_anim_tbl, actor->weapon_anim_data);
}

void evtact_rootmot_bank_direct(void *actor, s32 anim_tbl, s32 anim_data) {
    evtact_step_rootmot_anim(actor, anim_tbl, anim_data);
}

void evtact_rootmot_bank_primary(EvtActBankWork *actor) {
    evtact_step_rootmot_anim((EvtActRootmotWork *)actor, actor->primary_anim_tbl, actor->primary_anim_data);
}

void evtact_rootmot_bank_secondary(EvtActBankWork *actor) {
    evtact_step_rootmot_anim((EvtActRootmotWork *)actor, actor->secondary_anim_tbl, actor->secondary_anim_data);
}

void evtact_noop_slot_14(void) {

}

void evtact_noop_slot_15(void) {

}

void evtact_noop_slot_16(void) {

}

void evtact_noop_slot_17(void) {

}

void evtact_walk_avoid_obstacle(EvtActAvoidWalkWork *actor) {
    EvtWalkAnimIds s = k_evtact_walk_anim_ids;
    s32 st = actor->routine_2;

    switch (st) {
    case EVTACT_WP_INIT:
        if (actor->actor_id < 0x10U) {
            actor->spd_x = k_evtact_walk_speed_table[actor->actor_id + 0x10].spd_fwd;
        } else {
            actor->spd_x = k_evtact_walk_speed_table[actor->actor_id - 0x40].spd_fwd;
        }
        actor->spd_z = 0;
        actor->anim_ctrl = (s.a[0] << 24) + 0x700;
        actor->routine_2 = 1;
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point(actor, actor->anim_tbl, actor->anim_data)) {
            actor->routine_2 = 2;
        }
        break;
    case EVTACT_WP_MOVE:
        if ((!(actor->sca_flg & 0x10) || sca_trigger_stairs(actor, 0x1C2, g_sca_last_hit_col_ptr) == 0) &&
            evtact_move_toward_point(actor, actor->anim_tbl, actor->anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = 6;
            actor->routine_2 = 0;
            if (actor->ctrl_flg & 4) {
                actor->routine_1 = 0x12;
                actor->routine_2 = st;
            }
        }
        break;
    }
}

void evtact_noop_slot_19(void) {

}

void evtact_noop_slot_20(void) {

}

void evtact_turn_to_angle(EvtActAngleWork *actor) {
    EvtWalkAnimIds tbl = k_evtact_walk_anim_ids;

    switch (actor->routine_2) {
    case EVTACT_WP_INIT: {
        s32 v = tbl.a[0];
        actor->routine_2 = 1;
        actor->anim_ctrl = (v << 24) + 0x700;
    }
    case EVTACT_WP_TURN:
        if (evtact_rotate_toward_yaw(actor, actor->anim_tbl, actor->anim_data) != 0) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = 6;
            actor->routine_2 = 0;
            if (actor->ctrl_flg & 4) {
                actor->routine_1 = 0x15;
                actor->routine_2 = 2;
            }
        }
        break;
    }
}

void evtact_noop_slot_22(void) {

}

void evtact_noop_slot_23(void) {

}

void evtact_noop_slot_24(void) {

}

void evtact_burn_explode_seq(EvtActBurnWork *actor) {
    SVECTOR sv;
    s8 arr[2] = { 15, 17 };
    u8 v;

    switch (actor->routine_2) {
    case EVTACT_ANIM_INIT:
        actor->anim_ctrl.w = 0x0D000F00;
        actor->yaw_offset = 0x800;
        actor->routine_2 = 1;
        actor->rise_cnt = 6;
        actor->fall_cnt = 6;
        actor->fx_flg |= 1;
    case EVTACT_ANIM_ACTIVE:
        if (actor->rise_cnt != 0) {
            actor->rise_cnt--;
            actor->pos_y += 50;
        }
        if (actor->rise_cnt == 0 && actor->fall_cnt != 0) {
            actor->fall_cnt--;
            actor->pos_y -= 50;
        }
        actor->rot_y += actor->yaw_offset;
        actor_apply_grapple_offset(actor, actor->sec_anim_tbl, actor->sec_anim_data, 0);
        actor->rot_y -= actor->yaw_offset;
        actor->routine_2 += skelanim_step_euler_keyframe(actor, actor->sec_anim_tbl, actor->sec_anim_data, 0x100);
        v = actor->anim_ctrl.b.b1;
        if (v >= 0x29 && v < 0x63 && (v & 1) == 0) {
            EvtBurnPartWork *p = actor->parts;
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            esp_spawn_basic((actor_rand_u8() << 3) + 0x400, actor_rand_u8() << 4, &p[8].world_mat_ref, &sv);
        }
        if (actor->anim_ctrl.b.b1 >= 0x64 && actor->anim_ctrl.b.b1 < 0x69) {
            EvtBurnPartWork *q;
            {
                EvtBurnPartWork *p = actor->parts;
                sv.vx = 0;
                sv.vy = 0;
                sv.vz = 0;
                esp_spawn_basic(0x1000, actor_rand_u8() << 4, &p[8].world_mat_ref, &sv);
            }
            {
                EvtBurnPartWork *p = actor->parts;
                sv.vx = 0;
                sv.vy = 0;
                sv.vz = 0;
                esp_spawn_basic(0x1400, actor_rand_u8() << 4, &p[8].world_mat_ref, &sv);
            }
            q = &actor->parts[8];
            actor->parts[8].be_flg |= 0x80;
            q->shade_lvl = 0x40;
            q->shade_rgb = 0x202030;
            q = &actor->parts[0];
            q->shade_lvl = 0x80;
            q->shade_rgb = 0x101030;
            q->be_flg |= 0x80;
        }
        break;
    case EVTACT_ANIM_DONE:
        break;
    }
}

void evtact_step_anim(EvtActStepAnimWork *actor, s32 anim_tbl, s32 anim_data) {
    switch (actor->routine_2) {
    case EVTACT_ANIM_INIT:
        actor->routine_2 = 1;
        actor->blend_flg = 7;
        if (actor->ctrl_flg & 0x40) {
            actor->blend_flg = 0;
        }
    case EVTACT_ANIM_ACTIVE:
        if (skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, ((((u8 *)actor)[0x269] >> 7) << 16) | 0x200) != 0) {
            actor->routine_2 = 2;
            if (actor->ctrl_flg & 4) {
                actor->routine_2 = 1;
            }
            actor->rot_y += actor->end_yaw_delta;
        } else {
            u16 flg = actor->ctrl_flg;
            if (flg & 8) {
                u32 m = flg & 0x80;
                s32 b = (m != 0);
                if (skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, (b << 16) | 0x200) != 0) {
                    actor->routine_2 = 2;
                    if (actor->ctrl_flg & 4) {
                        actor->routine_2 = 1;
                    }
                    actor->rot_y += actor->end_yaw_delta;
                }
            }
            actor->rot_y += actor->turn_step;
        }
        break;
    case EVTACT_ANIM_DONE:
        break;
    }
}

u8 evtact_turn_toward_point(EvtActTurnPointWork *actor, s32 anim_tbl, s32 anim_data) {
    if (actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, 0x15E) != 0) {
        s32 flags;
        actor_turn_toward_xz(actor, actor->dest_x, actor->dest_z, actor->turn_step);
        flags = *actor->keyframe_flg_ptr;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, actor);
            g_game_state.footstep_snd_flg |= 2;
        }
        skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, 0x200);
        return 0;
    }
    return 1;
}

u8 evtact_move_toward_point(EvtActMovePointWork *actor, s32 anim_tbl, s32 anim_data) {
    u32 flags;
    s32 dx;
    s32 dz;

    actor_turn_toward_xz(actor, actor->dest_x, actor->dest_z, (s16)((1 - ((actor->spd_x >> 15) * 2)) * actor->turn_step));
    actor_apply_local_vel_xz(actor, 0);
    flags = *actor->keyframe_flg_ptr;
    if (flags & 0x4000) {
        if (actor->routine_1 == 5) {
            sndmgr_play_footstep_sfx(1, (((flags & 0x2000) >> 13) * 3) + 4, actor);
            g_game_state.footstep_snd_flg |= 4;
        } else {
            sndmgr_play_footstep_sfx(0, (((flags & 0x2000) >> 13) * 3) + 4, actor);
            g_game_state.footstep_snd_flg |= 2;
        }
    }
    skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, 0x200);
    dx = actor->pos_x - actor->dest_x;
    dz = actor->pos_z - actor->dest_z;
    return gte_sqrt_u32(dx * dx + dz * dz) < 100;
}

u8 evtact_rotate_toward_yaw(EvtActRotateYawWork *actor, s32 anim_tbl, s32 anim_data) {
    s32 flags;

    if (actor_calc_turn_step_yaw(actor, actor->dest_x, 0x80) == 0) {
        return 1;
    }
    actor_turn_toward_yaw(actor, actor->dest_x, actor->dest_z);
    flags = *actor->keyframe_flg_ptr;
    if (flags & 0x4000) {
        sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 0xD) * 3) + 4, actor);
        g_game_state.footstep_snd_flg |= 2;
    }
    skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, 0x200);
    return 0;
}

void evtact_step_rootmot_anim(EvtActRootmotWork *actor, s32 anim_tbl, s32 anim_data) {
    u32 flags;
    u32 f;
    switch (actor->routine_2) {
    case EVTACT_ANIM_INIT:
        actor->routine_2 = 1;
        actor->blend_flg = 7;
        if (actor->ctrl_flg.h & 0x40) {
            actor->blend_flg = 0;
        }
        f = actor->ctrl_flg.h;
        if (f & 0x100) {
            u32 x = f & 0x80;
            actor_extract_anim_root_delta(actor, anim_tbl, anim_data, x != 0);
        }
    case EVTACT_ANIM_ACTIVE:
        flags = *actor->keyframe_flg_ptr;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((flags & 0x2000) >> 13) * 3) + 4, actor);
            g_game_state.footstep_snd_flg |= 2;
        }
        actor_extract_anim_root_delta(actor, anim_tbl, anim_data, actor->ctrl_flg.b.lo >> 7);
        if (skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, ((actor->ctrl_flg.b.lo >> 7) << 16) | 0x200) != 0) {
            actor->routine_2 = 2;
            if (actor->ctrl_flg.h & 4) {
                actor->routine_2 = 1;
            }
            actor->rot_y += actor->end_yaw_delta;
            actor_apply_local_vel_yz(actor, 0, 0);
            return;
        }
        actor_apply_local_vel_yz(actor, 0, 0);
        f = actor->ctrl_flg.h;
        if (f & 8) {
            u32 x = f & 0x80;
            u32 b = (x != 0);
            if (skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, (b << 16) | 0x200) != 0) {
                actor->routine_2 = 2;
                if (actor->ctrl_flg.h & 4) {
                    actor->routine_2 = 1;
                }
                actor->rot_y += actor->end_yaw_delta;
            }
            actor_apply_local_vel_yz(actor, 0, 0);
        }
        actor->rot_y += actor->turn_step;
        break;
    case EVTACT_ANIM_DONE:
        break;
    }
}

void re2_memset(s8 *dst, s8 fill_byte, s32 len) {
    s32 rem;
    s8 *out_ptr;

    out_ptr = dst;
    rem = len - 1;
    if (len != 0) {
        do {
            *out_ptr = fill_byte;
            rem -= 1;
            out_ptr += 1;
        } while (rem != -1);
    }
}

u8 *re2_strncpy(u8 *dst, u8 *src, u32 max_len) {
    u32 idx;
    u8 *src_ptr;
    u8 *dst_ptr;

    src_ptr = src;
    dst_ptr = dst;
    idx = 0;
    if (max_len != 0) {
        do {
            *dst_ptr = *src_ptr;
            if (*src_ptr != 0) {
                src_ptr += 1;
            }
            idx += 1;
            dst_ptr += 1;
        } while (idx < max_len);
    }
    return dst;
}

s32 re2_memcpy_end(s32 dst_addr, s32 src_addr, s32 len) {
    memcpy((void *)dst_addr, (void *)src_addr, len);
    return dst_addr + len;
}

u8 *re2_strdup(u8 *src) {
    s32 len;
    u8 *dst;
    s32 i;

    if (src == NULL) {
        return NULL;
    }
    len = re2_strlen(src);
    dst = arena_malloc_wrap(len + 1);
    for (i = 0; i <= len; i++) {
        dst[i] = src[i];
    }
    return dst;
}

s32 re2_strcmp(u8 *lhs, u8 *rhs) {
    s32 diff = *lhs - *rhs;

    if (diff == 0) {
        while (*lhs != 0 && *rhs != 0) {
            diff = *lhs++ - *rhs++;
            if (diff != 0) {
                break;
            }
        }
        if (diff == 0) {
            if (*lhs != 0) {
                return *lhs;
            }
            if (*rhs != 0) {
                return -*rhs;
            }
            return 0;
        }
    }
    return diff;
}

s32 re2_strlen(u8 *str) {
    s32 len;

    if (str == NULL) {
        return 0;
    }
    len = 0;
    while (*str++ != 0) {
        len += 1;
    }
    return len;
}

u8 *re2_strcpy(u8 *dst, u8 *src) {
    u8 *ret_dst;
    u8 *dst_ptr;
    u8 *src_ptr;
    u8 ch;

    dst_ptr = dst;
    src_ptr = src;
    ch = *src_ptr;
    ret_dst = dst_ptr;
    if (ch != 0) {
        do {
            src_ptr += 1;
            *dst_ptr = ch;
            ch = *src_ptr;
            dst_ptr += 1;
        } while (ch != 0);
    }
    *dst_ptr = 0;
    return ret_dst;
}
