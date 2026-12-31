/* game/world/event_actor_ctrl.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define EVTACT_PLAYER_ID_LIMIT_U   0x10U
#define EVTACT_PLAYER_ID_LIMIT     0x10
#define EVTACT_ZOMBIE_ID_RANGE_U   0x10U
#define EVTACT_SPEED_TBL_PL_OFS    0x10
#define EVTACT_SPEED_TBL_NPC_OFS   0x40

#define EVTACT_ROUTE_LOCKED_FLAG   0x1000
#define EVTACT_ROUTE_INIT_FLAG     0x4000
#define EVTACT_ROUTE_INIT_MASK     0x5000

#define EVTACT_CTRL_IK_LEFT        0x0001
#define EVTACT_CTRL_IK_RIGHT       0x0002
#define EVTACT_CTRL_LOOP           0x0004
#define EVTACT_CTRL_DOUBLE_STEP    0x0008
#define EVTACT_CTRL_HALF_RATE      0x0010
#define EVTACT_CTRL_HALF_PHASE     0x0020
#define EVTACT_CTRL_NO_BLEND       0x0040
#define EVTACT_CTRL_MIRROR         0x0080
#define EVTACT_CTRL_INIT_ROOTMOT   0x0100
#define EVTACT_CTRL_FLG_LO_OFFS    0x269

#define EVTACT_ANIM_BLEND_INIT     0x0700
#define EVTACT_ANIM_LIMP_BACK_CTRL RE2_BE4(0x01000700)
#define EVTACT_ANIM_BURN_CTRL      RE2_BE4(0x0D000F00)
#define EVTACT_SKEL_STEP_DEFAULT   0x0200
#define EVTACT_SKEL_STEP_BURN      0x0100
#define EVTACT_SCA_STAIRS_FLAG     0x0010
#define EVTACT_STAIR_TRIGGER_DIST  0x01C2

#define EVTACT_BURN_POS_Y_STEP     50
#define EVTACT_BURN_SPARK_MIN_FRM  0x29
#define EVTACT_BURN_SPARK_MAX_FRM  0x63
#define EVTACT_BURN_BLAST_MIN_FRM  0x64
#define EVTACT_BURN_BLAST_MAX_FRM  0x69
#define EVTACT_BURN_ESP_SPARK_BASE 0x0400
#define EVTACT_BURN_ESP_BLAST_A    0x1000
#define EVTACT_BURN_ESP_BLAST_B    0x1400
#define EVTACT_BURN_SHADE_LVL_BODY 0x40
#define EVTACT_BURN_SHADE_LVL_ROOT 0x80
#define EVTACT_BURN_SHADE_RGB_BODY 0x202030
#define EVTACT_BURN_SHADE_RGB_ROOT 0x101030
#define EVTACT_BURN_ANIM_ID_A      15
#define EVTACT_BURN_ANIM_ID_B      17

#define EVTACT_TURN_POINT_TOL      0x15E
#define EVTACT_ARRIVE_DIST_TOL     100
#define EVTACT_KF_FOOTSTEP_BIT     0x4000
#define EVTACT_KF_RIGHT_FOOT_BIT   0x2000

typedef enum EvtActRoutine1 {
    EVTACT_RTN_WALK       = 4,
    EVTACT_RTN_RUN        = 5,
    EVTACT_RTN_IDLE       = 6,
    EVTACT_RTN_WALK_BACK  = 7,
    EVTACT_RTN_LIMP_BACK  = 8,
    EVTACT_RTN_TURN_POINT = 9,
    EVTACT_RTN_WALK_AVOID = 18,
    EVTACT_RTN_TURN_ANGLE = 21
} EvtActRoutine1;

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
    s16 a[3];
} EvtWalkAnimIds;
typedef struct {
    u8 spd_fwd;
    u8 spd_alt;
} EvtWalkSpeedPair;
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
    u16 v[3];
} EvtIdleAnimIds;
typedef struct {
    u8 spd_val;
    u8 spd_alt;
} EvtWalkBackSpeedEntry;
typedef struct {
    u8 spd_val;
    u8 spd_alt;
} EvtLimpBackSpeedEntry;
typedef struct { s16 a[3]; } EvtTurnAnimIds;
typedef struct {
    u8 spd_val;
    u8 spd_alt;
} EvtAvoidWalkSpeedEntry;
typedef struct {
    s16 a[3];
} EvtAngleAnimIds;

typedef void (*k_evtact_action_handler_table_PcFn)(Re2Actor *, s32, s32);
extern RE2_FPTR_CELL(k_evtact_action_handler_table_PcFn) k_evtact_action_handler_table[];
extern EvtRunAnimIds k_evtact_run_anim_ids;
extern EvtRunSpeedPair k_evtact_run_speed_table[];
extern EvtIdleAnimIds k_evtact_idle_anim_ids;
extern EvtWalkBackSpeedEntry k_evtact_walk_back_speed_table[];
extern EvtLimpBackSpeedEntry k_evtact_limp_back_speed_table[];
extern s32 g_sca_last_hit_col_ptr;
extern Re2GameState g_game_state;
extern const EvtWalkAnimIds k_evtact_walk_anim_ids;
extern EvtWalkSpeedPair k_evtact_walk_speed_table[];
extern u8 g_room_flags[];

extern s32 col_em_check_climb_drop(void *);
extern void bitflag_set(void *, u32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void actor_turn_toward_xz(void *, s16, s16, s16);
extern void sndmgr_play_footstep_sfx(s32, u32, void *);

extern void actor_pin_foot_ik_anchor(Re2Actor *, s32, s32);
extern s32 blk_path_update_enemy_route(Re2Actor *, s32 *, s32, s32);
extern s32 sca_trigger_stairs(Re2Actor *, s32, void *);
extern void actor_apply_grapple_offset(Re2Actor *, void *, void *, s32);
extern u8 actor_rand_u8(void);
extern s32 esp_spawn_basic(s32, s32, void *, Re2SVec *);
extern s32 actor_calc_turn_step_xz(Re2Actor *, s16, s16, s32);
extern void actor_apply_local_vel_xz(Re2Actor *, s32);
extern s32 gte_sqrt_u32(s32);
extern void actor_turn_toward_yaw(Re2Actor *, s32, s32);
extern s32 actor_calc_turn_step_yaw(Re2Actor *, s32, s32);
extern void actor_apply_local_vel_yz(Re2Actor *, s32, s32);
extern void actor_extract_anim_root_delta(Re2Actor *, void *, void *, s32);
extern void *memcpy(void *, const void *, unsigned long);
extern u8 *arena_malloc_wrap(s32);
void evtact_step_anim(Re2Actor *actor, s32 anim_tbl, s32 anim_data);
u8 evtact_turn_toward_point(Re2Actor *actor, s32 anim_tbl, s32 anim_data);
u8 evtact_move_toward_point(Re2Actor *actor, s32 anim_tbl, s32 anim_data);
u8 evtact_rotate_toward_yaw(Re2Actor *actor, s32 anim_tbl, s32 anim_data);
void evtact_step_rootmot_anim(Re2Actor *actor, s32 anim_tbl, s32 anim_data);
s32 re2_strlen(u8 *str);

void evtact_dispatch_action(Re2Actor *actor, s32 anim_tbl, s32 anim_data) {
    s32 goal_pos[3];
    s32 cur_anim_tbl = anim_tbl;
    s32 cur_anim_data = anim_data;

    if (actor->id < EVTACT_PLAYER_ID_LIMIT_U) {
        if (!(actor->status_flags & EVTACT_ROUTE_INIT_FLAG)) {
            actor->status_flags |= EVTACT_ROUTE_INIT_MASK;
        }
        if (!(actor->status_flags & EVTACT_ROUTE_LOCKED_FLAG)) {
            s32 z;
            goal_pos[0] = actor->follow_x;
            z = actor->follow_z;
            goal_pos[1] = 0;
            goal_pos[2] = z;
            blk_path_update_enemy_route(actor, goal_pos, 0, 0);
        }
    }
    if ((u32)(actor->id - EM_ID_ZOMBIE_COP) < EVTACT_ZOMBIE_ID_RANGE_U) {
        cur_anim_tbl = actor->anim_chunk_ptr;
        cur_anim_data = actor->anim_delta_ptr;
    }
    if (actor->ctrl_flg & EVTACT_CTRL_HALF_RATE) {
        if (actor->ctrl_flg & EVTACT_CTRL_HALF_PHASE) {
            goto skip_call;
        }
    }
    RE2_FPTR_GET(k_evtact_action_handler_table[actor->routine.bytes.routine_1], k_evtact_action_handler_table_PcFn)(actor, cur_anim_tbl, cur_anim_data);
skip_call:
    actor->ctrl_flg ^= EVTACT_CTRL_HALF_PHASE;
    if (actor->ctrl_flg & EVTACT_CTRL_IK_LEFT) {
        actor_pin_foot_ik_anchor(actor, 0, 0);
    }
    if (actor->ctrl_flg & EVTACT_CTRL_IK_RIGHT) {
        actor_pin_foot_ik_anchor(actor, 0, 1);
    }
}

void evtact_play_bank_weapon(Re2Actor *actor) {
    evtact_step_anim((Re2Actor *)actor, actor->extra_anim_hdr, actor->extra_anim_bank);
}

void evtact_play_bank_direct(void *actor, s32 anim_tbl, s32 anim_data) {
    evtact_step_anim(actor, anim_tbl, anim_data);
}

void evtact_play_bank_primary(Re2Actor *actor) {
    evtact_step_anim((Re2Actor *)actor, actor->anim_tbl, actor->anim_data);
}

void evtact_play_bank_secondary(Re2Actor *actor) {
    evtact_step_anim((Re2Actor *)actor, actor->sec_anim_tbl, actor->sec_anim_data);
}

void evtact_walk_to_waypoint(Re2Actor *actor) {
    EvtWalkAnimIds s = k_evtact_walk_anim_ids;
    s32 idx;

    switch (actor->routine.bytes.routine_2) {
    case EVTACT_WP_INIT:
        if (actor->id < EVTACT_PLAYER_ID_LIMIT) {
            actor->vel_x = k_evtact_walk_speed_table[actor->id + EVTACT_SPEED_TBL_PL_OFS].spd_fwd;
        } else {
            actor->vel_x = k_evtact_walk_speed_table[actor->id - EVTACT_SPEED_TBL_NPC_OFS].spd_fwd;
        }
        actor->spd_z = 0;
        {
            s32 v = s.a[0];
            actor->routine.bytes.routine_2 = EVTACT_WP_TURN;
            actor->anim_state.s_word = RE2_BE4((v << 24) + EVTACT_ANIM_BLEND_INIT);
        }
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point((Re2Actor *)actor, actor->anim_tbl, actor->anim_data)) {
            actor->routine.bytes.routine_2 = EVTACT_WP_MOVE;
        }
        break;
    case EVTACT_WP_MOVE:
        col_em_check_climb_drop(actor);
        if (evtact_move_toward_point(actor, actor->anim_tbl, actor->anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine.bytes.routine_1 = EVTACT_RTN_IDLE;
            actor->routine.bytes.routine_2 = EVTACT_WP_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine.bytes.routine_1 = EVTACT_RTN_WALK;
                actor->routine.bytes.routine_2 = EVTACT_WP_MOVE;
            }
        }
        break;
    }
}

void evtact_run_to_waypoint(Re2Actor *actor) {
    EvtWalkAnimIds walk_ids = k_evtact_walk_anim_ids;
    EvtRunAnimIds run_ids = k_evtact_run_anim_ids;
    s32 state = actor->routine.bytes.routine_2;

    switch (state) {
    case EVTACT_WP_INIT:
        if (actor->id < EVTACT_PLAYER_ID_LIMIT) {
            actor->vel_x = k_evtact_run_speed_table[actor->id + EVTACT_SPEED_TBL_PL_OFS].a;
        } else {
            actor->vel_x = k_evtact_run_speed_table[actor->id - EVTACT_SPEED_TBL_NPC_OFS].a;
        }
        actor->spd_z = 0;
        actor->anim_state.s_word = RE2_BE4((walk_ids.a[0] << 24) + EVTACT_ANIM_BLEND_INIT);
        actor->routine.bytes.routine_2 = EVTACT_WP_TURN;
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point((Re2Actor *)actor, actor->anim_tbl, actor->anim_data)) {
            actor->anim_state.s_word = RE2_BE4((run_ids.a[0] << 24) + EVTACT_ANIM_BLEND_INIT);
            actor->routine.bytes.routine_2 = EVTACT_WP_MOVE;
        }
        break;
    case EVTACT_WP_MOVE:
        col_em_check_climb_drop(actor);
        if (evtact_move_toward_point(actor, actor->anim_tbl, actor->anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine.sbytes.routine_1 = EVTACT_RTN_IDLE;
            actor->routine.bytes.routine_2 = EVTACT_WP_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine.sbytes.routine_1 = EVTACT_RTN_RUN;
                actor->routine.bytes.routine_2 = state;
            }
        }
        break;
    }
}

void evtact_loop_idle_anim(Re2Actor *actor) {
    EvtIdleAnimIds idle_ids = k_evtact_idle_anim_ids;

    switch (actor->routine.bytes.routine_2) {
    case EVTACT_ANIM_INIT:
        actor->anim_state.s_word = RE2_BE4((idle_ids.v[0] << 24) + EVTACT_ANIM_BLEND_INIT);
        actor->routine.bytes.routine_2 = EVTACT_ANIM_ACTIVE;
    case EVTACT_ANIM_ACTIVE:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->anim_tbl), RE2_PTR(void, actor->anim_data), EVTACT_SKEL_STEP_DEFAULT);
        break;
    }
}

void evtact_walk_back_to_waypoint(Re2Actor *actor, s32 anim_tbl, s32 anim_data) {
    switch (actor->routine.bytes.routine_2) {
    case EVTACT_ANIM_INIT:
        if (actor->id < EVTACT_PLAYER_ID_LIMIT_U) {
            actor->vel_x = -k_evtact_walk_back_speed_table[actor->id + EVTACT_SPEED_TBL_PL_OFS].spd_val;
        } else {
            actor->vel_x = -k_evtact_walk_back_speed_table[actor->id - EVTACT_SPEED_TBL_NPC_OFS].spd_val;
        }
        actor->anim_state.s_word = RE2_BE4(EVTACT_ANIM_BLEND_INIT);
        actor->spd_z = 0;
        actor->routine.bytes.routine_2 = EVTACT_ANIM_ACTIVE;
    case EVTACT_ANIM_ACTIVE:
        if (evtact_move_toward_point(actor, anim_tbl, anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine.sbytes.routine_1 = EVTACT_RTN_IDLE;
            actor->routine.bytes.routine_2 = EVTACT_ANIM_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine.sbytes.routine_1 = EVTACT_RTN_WALK_BACK;
                actor->routine.bytes.routine_2 = EVTACT_ANIM_DONE;
            }
        }
        return;
    }
}

void evtact_limp_back_to_waypoint(Re2Actor *actor, s32 anim_tbl, s32 anim_data) {
    switch (actor->routine.bytes.routine_2) {
    case EVTACT_ANIM_INIT:
        if (actor->id < EVTACT_PLAYER_ID_LIMIT_U) {
            actor->vel_x = -k_evtact_limp_back_speed_table[actor->id + EVTACT_SPEED_TBL_PL_OFS].spd_val;
            actor->vel_y = (-k_evtact_limp_back_speed_table[actor->id + EVTACT_SPEED_TBL_PL_OFS].spd_val) >> 16;
        } else {
            actor->vel_x = -k_evtact_limp_back_speed_table[actor->id - EVTACT_SPEED_TBL_NPC_OFS].spd_val;
            actor->vel_y = (-k_evtact_limp_back_speed_table[actor->id - EVTACT_SPEED_TBL_NPC_OFS].spd_val) >> 16;
        }
        actor->anim_state.s_word = EVTACT_ANIM_LIMP_BACK_CTRL;
        actor->spd_z = 0;
        actor->routine.bytes.routine_2 = EVTACT_ANIM_ACTIVE;
    case EVTACT_ANIM_ACTIVE:
        if (evtact_move_toward_point(actor, anim_tbl, anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine.sbytes.routine_1 = EVTACT_RTN_IDLE;
            actor->routine.bytes.routine_2 = EVTACT_ANIM_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine.sbytes.routine_1 = EVTACT_RTN_LIMP_BACK;
                actor->routine.bytes.routine_2 = EVTACT_ANIM_DONE;
            }
        }
        return;
    }
}

void evtact_turn_to_waypoint(Re2Actor *actor) {
    EvtWalkAnimIds s = k_evtact_walk_anim_ids;
    switch (actor->routine.bytes.routine_2) {
    case EVTACT_WP_INIT:
        actor->anim_state.s_word = RE2_BE4((s.a[0] << 24) + EVTACT_ANIM_BLEND_INIT);
        actor->routine.bytes.routine_2 = EVTACT_WP_TURN;
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point((Re2Actor *)actor, actor->anim_tbl, actor->anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine.sbytes.routine_1 = EVTACT_RTN_IDLE;
            actor->routine.bytes.routine_2 = EVTACT_WP_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine.sbytes.routine_1 = EVTACT_RTN_TURN_POINT;
                actor->routine.bytes.routine_2 = EVTACT_WP_MOVE;
            }
        }
        break;
    }
}

void evtact_rootmot_bank_weapon(Re2Actor *actor) {
    evtact_step_rootmot_anim(actor, actor->extra_anim_hdr, actor->extra_anim_bank);
}

void evtact_rootmot_bank_direct(void *actor, s32 anim_tbl, s32 anim_data) {
    evtact_step_rootmot_anim(actor, anim_tbl, anim_data);
}

void evtact_rootmot_bank_primary(Re2Actor *actor) {
    evtact_step_rootmot_anim(actor, actor->anim_tbl, actor->anim_data);
}

void evtact_rootmot_bank_secondary(Re2Actor *actor) {
    evtact_step_rootmot_anim(actor, actor->sec_anim_tbl, actor->sec_anim_data);
}

void evtact_noop_slot_14(void) {

}

void evtact_noop_slot_15(void) {

}

void evtact_noop_slot_16(void) {

}

void evtact_noop_slot_17(void) {

}

void evtact_walk_avoid_obstacle(Re2Actor *actor) {
    EvtWalkAnimIds s = k_evtact_walk_anim_ids;
    s32 st = actor->routine.bytes.routine_2;

    switch (st) {
    case EVTACT_WP_INIT:
        if (actor->id < EVTACT_PLAYER_ID_LIMIT_U) {
            actor->vel_x = k_evtact_walk_speed_table[actor->id + EVTACT_SPEED_TBL_PL_OFS].spd_fwd;
        } else {
            actor->vel_x = k_evtact_walk_speed_table[actor->id - EVTACT_SPEED_TBL_NPC_OFS].spd_fwd;
        }
        actor->spd_z = 0;
        actor->anim_state.s_word = RE2_BE4((s.a[0] << 24) + EVTACT_ANIM_BLEND_INIT);
        actor->routine.bytes.routine_2 = EVTACT_WP_TURN;
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point(actor, actor->anim_tbl, actor->anim_data)) {
            actor->routine.bytes.routine_2 = EVTACT_WP_MOVE;
        }
        break;
    case EVTACT_WP_MOVE:
        if ((!(RE2_U32_HI16(&actor->move_flags_1ac) & EVTACT_SCA_STAIRS_FLAG) || sca_trigger_stairs(actor, EVTACT_STAIR_TRIGGER_DIST, RE2_PTR(void, g_sca_last_hit_col_ptr)) == 0) &&
            evtact_move_toward_point(actor, actor->anim_tbl, actor->anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine.sbytes.routine_1 = EVTACT_RTN_IDLE;
            actor->routine.bytes.routine_2 = EVTACT_WP_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine.sbytes.routine_1 = EVTACT_RTN_WALK_AVOID;
                actor->routine.bytes.routine_2 = st;
            }
        }
        break;
    }
}

void evtact_noop_slot_19(void) {

}

void evtact_noop_slot_20(void) {

}

void evtact_turn_to_angle(Re2Actor *actor) {
    EvtWalkAnimIds tbl = k_evtact_walk_anim_ids;

    switch (actor->routine.bytes.routine_2) {
    case EVTACT_WP_INIT: {
        s32 v = tbl.a[0];
        actor->routine.bytes.routine_2 = EVTACT_WP_TURN;
        actor->anim_state.s_word = RE2_BE4((v << 24) + EVTACT_ANIM_BLEND_INIT);
    }
    case EVTACT_WP_TURN:
        if (evtact_rotate_toward_yaw((Re2Actor *)actor, actor->anim_tbl, actor->anim_data) != 0) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine.sbytes.routine_1 = EVTACT_RTN_IDLE;
            actor->routine.bytes.routine_2 = EVTACT_WP_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine.sbytes.routine_1 = EVTACT_RTN_TURN_ANGLE;
                actor->routine.bytes.routine_2 = EVTACT_WP_MOVE;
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

void evtact_burn_explode_seq(Re2Actor *actor) {
    Re2SVec sv;
    s8 arr[2] = { EVTACT_BURN_ANIM_ID_A, EVTACT_BURN_ANIM_ID_B };
    u8 v;

    switch (actor->routine.bytes.routine_2) {
    case EVTACT_ANIM_INIT:
        actor->anim_state.s_word = EVTACT_ANIM_BURN_CTRL;
        actor->timer = ANGLE_180;
        actor->routine.bytes.routine_2 = EVTACT_ANIM_ACTIVE;
        actor->swing_mode = 6;
        actor->swing_hit_flg = 6;
        actor->ik_flg |= 1;
    case EVTACT_ANIM_ACTIVE:
        if (actor->swing_mode != 0) {
            actor->swing_mode--;
            actor->pos_y.w += EVTACT_BURN_POS_Y_STEP;
        }
        if (actor->swing_mode == 0 && actor->swing_hit_flg != 0) {
            actor->swing_hit_flg--;
            actor->pos_y.w -= EVTACT_BURN_POS_Y_STEP;
        }
        actor->rot_y.u += (u16)actor->timer;
        actor_apply_grapple_offset(actor, RE2_PTR(void, actor->sec_anim_tbl), RE2_PTR(void, actor->sec_anim_data), 0);
        actor->rot_y.u -= (u16)actor->timer;
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->sec_anim_tbl), RE2_PTR(void, actor->sec_anim_data), EVTACT_SKEL_STEP_BURN);
        v = actor->anim_state.bytes.routine_1;
        if (v >= EVTACT_BURN_SPARK_MIN_FRM && v < EVTACT_BURN_SPARK_MAX_FRM && (v & 1) == 0) {
            Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            esp_spawn_basic((actor_rand_u8() << 3) + EVTACT_BURN_ESP_SPARK_BASE, actor_rand_u8() << 4, p[8].world_mtx, &sv);
        }
        if (actor->anim_state.bytes.routine_1 >= EVTACT_BURN_BLAST_MIN_FRM && actor->anim_state.bytes.routine_1 < EVTACT_BURN_BLAST_MAX_FRM) {
            Re2PartsWork *q;
            {
                Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
                sv.vx = 0;
                sv.vy = 0;
                sv.vz = 0;
                esp_spawn_basic(EVTACT_BURN_ESP_BLAST_A, actor_rand_u8() << 4, p[8].world_mtx, &sv);
            }
            {
                Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
                sv.vx = 0;
                sv.vy = 0;
                sv.vz = 0;
                esp_spawn_basic(EVTACT_BURN_ESP_BLAST_B, actor_rand_u8() << 4, p[8].world_mtx, &sv);
            }
            q = &RE2_PTR_GET(actor->parts, Re2PartsWork)[8];
            RE2_PTR_GET(actor->parts, Re2PartsWork)[8].flags |= BE_FLAG_HIT_LOCK;
            *(s32 *)&q->col_ofs_x = EVTACT_BURN_SHADE_LVL_BODY;
            *(s32 *)&q->cur_rot_z = EVTACT_BURN_SHADE_RGB_BODY;
            q = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
            *(s32 *)&q->col_ofs_x = EVTACT_BURN_SHADE_LVL_ROOT;
            *(s32 *)&q->cur_rot_z = EVTACT_BURN_SHADE_RGB_ROOT;
            q->flags |= BE_FLAG_HIT_LOCK;
        }
        break;
    case EVTACT_ANIM_DONE:
        break;
    }
}

void evtact_step_anim(Re2Actor *actor, s32 anim_tbl, s32 anim_data) {
    switch (actor->routine.bytes.routine_2) {
    case EVTACT_ANIM_INIT:
        actor->routine.bytes.routine_2 = EVTACT_ANIM_ACTIVE;
        actor->anim_state.sbytes.routine_2 = 7;
        if (actor->ctrl_flg & EVTACT_CTRL_NO_BLEND) {
            actor->anim_state.sbytes.routine_2 = 0;
        }
    case EVTACT_ANIM_ACTIVE:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), ((RE2_U16_LO8(&actor->ctrl_flg) >> 7) << 16) | EVTACT_SKEL_STEP_DEFAULT) != 0) {
            actor->routine.bytes.routine_2 = EVTACT_ANIM_DONE;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine.bytes.routine_2 = EVTACT_ANIM_ACTIVE;
            }
            actor->rot_y.u += actor->move_spd_y;
        } else {
            u16 flg = actor->ctrl_flg;
            if (flg & EVTACT_CTRL_DOUBLE_STEP) {
                u32 m = flg & EVTACT_CTRL_MIRROR;
                s32 b = (m != 0);
                if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), (b << 16) | EVTACT_SKEL_STEP_DEFAULT) != 0) {
                    actor->routine.bytes.routine_2 = EVTACT_ANIM_DONE;
                    if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                        actor->routine.bytes.routine_2 = EVTACT_ANIM_ACTIVE;
                    }
                    actor->rot_y.u += actor->move_spd_y;
                }
            }
            actor->rot_y.u += actor->path_flags;
        }
        break;
    case EVTACT_ANIM_DONE:
        break;
    }
}

u8 evtact_turn_toward_point(Re2Actor *actor, s32 anim_tbl, s32 anim_data) {
    if (actor_calc_turn_step_xz(actor, actor->aim_yaw_lo, actor->aim_yaw_hi, EVTACT_TURN_POINT_TOL) != 0) {
        s32 flags;
        actor_turn_toward_xz(actor, actor->aim_yaw_lo, actor->aim_yaw_hi, actor->path_flags);
        flags = *RE2_PTR_GET(actor->keyframe_flg_ptr, s32);
        if (flags & EVTACT_KF_FOOTSTEP_BIT) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & EVTACT_KF_RIGHT_FOOT_BIT) >> 13) * 3) + 4, actor);
            g_game_state.hud_flg |= 2;
        }
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), EVTACT_SKEL_STEP_DEFAULT);
        return 0;
    }
    return 1;
}

u8 evtact_move_toward_point(Re2Actor *actor, s32 anim_tbl, s32 anim_data) {
    u32 flags;
    s32 dx;
    s32 dz;

    actor_turn_toward_xz(actor, actor->aim_yaw_lo, actor->aim_yaw_hi, (s16)((1 - (((u16)actor->vel_x >> 15) * 2)) * actor->path_flags));
    actor_apply_local_vel_xz(actor, 0);
    flags = *RE2_PTR_GET(actor->keyframe_flg_ptr, u32);
    if (flags & EVTACT_KF_FOOTSTEP_BIT) {
        if (actor->routine.bytes.routine_1 == EVTACT_RTN_RUN) {
            sndmgr_play_footstep_sfx(1, (((flags & EVTACT_KF_RIGHT_FOOT_BIT) >> 13) * 3) + 4, actor);
            g_game_state.hud_flg |= 4;
        } else {
            sndmgr_play_footstep_sfx(0, (((flags & EVTACT_KF_RIGHT_FOOT_BIT) >> 13) * 3) + 4, actor);
            g_game_state.hud_flg |= 2;
        }
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), EVTACT_SKEL_STEP_DEFAULT);
    dx = actor->pos_x.w - actor->aim_yaw_lo;
    dz = actor->pos_z.w - actor->aim_yaw_hi;
    return gte_sqrt_u32(dx * dx + dz * dz) < EVTACT_ARRIVE_DIST_TOL;
}

u8 evtact_rotate_toward_yaw(Re2Actor *actor, s32 anim_tbl, s32 anim_data) {
    s32 flags;

    if (actor_calc_turn_step_yaw(actor, actor->aim_yaw_lo, ANGLE_11_25) == 0) {
        return 1;
    }
    actor_turn_toward_yaw(actor, actor->aim_yaw_lo, actor->aim_yaw_hi);
    flags = *RE2_PTR_GET(actor->keyframe_flg_ptr, s32);
    if (flags & EVTACT_KF_FOOTSTEP_BIT) {
        sndmgr_play_footstep_sfx(0, (((u32)(flags & EVTACT_KF_RIGHT_FOOT_BIT) >> 13) * 3) + 4, actor);
        g_game_state.hud_flg |= 2;
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), EVTACT_SKEL_STEP_DEFAULT);
    return 0;
}

void evtact_step_rootmot_anim(Re2Actor *actor, s32 anim_tbl, s32 anim_data) {
    u32 flags;
    u32 f;
    switch (actor->routine.bytes.routine_2) {
    case EVTACT_ANIM_INIT:
        actor->routine.bytes.routine_2 = EVTACT_ANIM_ACTIVE;
        actor->anim_state.sbytes.routine_2 = 7;
        if (actor->ctrl_flg & EVTACT_CTRL_NO_BLEND) {
            actor->anim_state.sbytes.routine_2 = 0;
        }
        f = actor->ctrl_flg;
        if (f & EVTACT_CTRL_INIT_ROOTMOT) {
            u32 x = f & EVTACT_CTRL_MIRROR;
            actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), x != 0);
        }
    case EVTACT_ANIM_ACTIVE:
        flags = *RE2_PTR_GET(actor->keyframe_flg_ptr, u32);
        if (flags & EVTACT_KF_FOOTSTEP_BIT) {
            sndmgr_play_footstep_sfx(0, (((flags & EVTACT_KF_RIGHT_FOOT_BIT) >> 13) * 3) + 4, actor);
            g_game_state.hud_flg |= 2;
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), RE2_U16_LO8(&actor->ctrl_flg) >> 7);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), ((RE2_U16_LO8(&actor->ctrl_flg) >> 7) << 16) | EVTACT_SKEL_STEP_DEFAULT) != 0) {
            actor->routine.bytes.routine_2 = EVTACT_ANIM_DONE;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine.bytes.routine_2 = EVTACT_ANIM_ACTIVE;
            }
            actor->rot_y.u += (u16)actor->move_spd_y;
            actor_apply_local_vel_yz(actor, 0, 0);
            return;
        }
        actor_apply_local_vel_yz(actor, 0, 0);
        f = actor->ctrl_flg;
        if (f & EVTACT_CTRL_DOUBLE_STEP) {
            u32 x = f & EVTACT_CTRL_MIRROR;
            u32 b = (x != 0);
            if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), (b << 16) | EVTACT_SKEL_STEP_DEFAULT) != 0) {
                actor->routine.bytes.routine_2 = EVTACT_ANIM_DONE;
                if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                    actor->routine.bytes.routine_2 = EVTACT_ANIM_ACTIVE;
                }
                actor->rot_y.u += (u16)actor->move_spd_y;
            }
            actor_apply_local_vel_yz(actor, 0, 0);
        }
        actor->rot_y.u += (u16)actor->path_flags;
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
    memcpy(RE2_PTR(void, dst_addr), RE2_PTR(void, src_addr), len);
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
