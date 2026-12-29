/* Merged Pure-C TU: ovl01/game/ovl01_mod_096 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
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
void evtact_step_anim(EvtActStepAnimWork *arg0, s32 arg1, s32 arg2);
u8 evtact_turn_toward_point(EvtActTurnPointWork *arg0, s32 arg1, s32 arg2);
u8 evtact_move_toward_point(EvtActMovePointWork *arg0, s32 arg1, s32 arg2);
u8 evtact_rotate_toward_yaw(EvtActRotateYawWork *arg0, s32 arg1, s32 arg2);
void evtact_step_rootmot_anim(EvtActRootmotWork *arg0, s32 arg1, s32 arg2);
s32 re2_strlen(u8 *arg0);

void evtact_dispatch_action(EvtActDispatchWork *arg0, s32 arg1, s32 arg2) {
    s32 sp10[3];
    s32 var_s1 = arg1;
    s32 var_s2 = arg2;

    if (arg0->actor_id < 0x10U) {
        if (!(arg0->route_flg & 0x4000)) {
            arg0->route_flg |= 0x5000;
        }
        if (!(arg0->route_flg & 0x1000)) {
            s32 z;
            sp10[0] = arg0->goal_x;
            z = arg0->goal_z;
            sp10[1] = 0;
            sp10[2] = z;
            blk_path_update_enemy_route(arg0, sp10, 0, 0);
        }
    }
    if ((u32)(arg0->actor_id - 0x10) < 0x10U) {
        var_s1 = arg0->ext_anim_tbl;
        var_s2 = arg0->ext_anim_data;
    }
    if (arg0->ctrl_flg & 0x10) {
        if (arg0->ctrl_flg & 0x20) {
            goto skip_call;
        }
    }
    k_evtact_action_handler_table[arg0->routine_1](arg0, var_s1, var_s2);
skip_call:
    arg0->ctrl_flg ^= 0x20;
    if (arg0->ctrl_flg & 1) {
        actor_pin_foot_ik_anchor(arg0, 0, 0);
    }
    if (arg0->ctrl_flg & 2) {
        actor_pin_foot_ik_anchor(arg0, 0, 1);
    }
}

void evtact_play_bank_weapon(s32 arg0) {
    evtact_step_anim(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))));
}

void evtact_play_bank_direct(void *arg0, s32 arg1, s32 arg2) {
    evtact_step_anim(arg0, arg1, arg2);
}

void evtact_play_bank_primary(s32 arg0) {
    evtact_step_anim(arg0, (*(s32 *)((s8 *)(arg0) + (0x21C))), (*(s32 *)((s8 *)(arg0) + (0x220))));
}

void evtact_play_bank_secondary(s32 arg0) {
    evtact_step_anim(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))));
}

void evtact_walk_to_waypoint(EvtActWalkWork *arg0) {
    extern void col_em_check_climb_drop(EvtActWalkWork *);
    extern void bitflag_set(void *, u8);
    extern EvtWalkAnimIds k_evtact_walk_anim_ids;
    extern s32 g_room_flags;
    extern EvtWalkSpeedPair k_evtact_walk_speed_table[];

    EvtWalkAnimIds s = k_evtact_walk_anim_ids;
    s32 idx;

    switch (arg0->routine_2) {
    case EVTACT_WP_INIT:
        if (arg0->actor_id < 16) {
            arg0->spd_x = k_evtact_walk_speed_table[arg0->actor_id + 16].spd_fwd;
        } else {
            arg0->spd_x = k_evtact_walk_speed_table[arg0->actor_id - 64].spd_fwd;
        }
        arg0->spd_z = 0;
        {
            s32 v = s.a[0];
            arg0->routine_2 = 1;
            arg0->anim_ctrl = (v << 24) + 0x700;
        }
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point(arg0, arg0->anim_tbl, arg0->anim_data)) {
            arg0->routine_2 = 2;
        }
        break;
    case EVTACT_WP_MOVE:
        col_em_check_climb_drop(arg0);
        if (evtact_move_toward_point(arg0, arg0->anim_tbl, arg0->anim_data)) {
            bitflag_set(&g_room_flags, arg0->done_flag_bit);
            arg0->routine_1 = 6;
            arg0->routine_2 = 0;
            if (arg0->ctrl_flg & 4) {
                arg0->routine_1 = 4;
                arg0->routine_2 = 2;
            }
        }
        break;
    }
}

void evtact_run_to_waypoint(EvtActRunWork *arg0) {
    extern void col_em_check_climb_drop(EvtActRunWork *);
    extern void bitflag_set(void *, u32);
    extern EvtRunWalkAnimIds k_evtact_walk_anim_ids;
    extern s32 g_room_flags;

    EvtRunWalkAnimIds sp10 = k_evtact_walk_anim_ids;
    EvtRunAnimIds sp18 = k_evtact_run_anim_ids;
    s32 state = arg0->routine_2;

    switch (state) {
    case EVTACT_WP_INIT:
        if (arg0->actor_id < 0x10) {
            arg0->spd_x = k_evtact_run_speed_table[arg0->actor_id + 0x10].a;
        } else {
            arg0->spd_x = k_evtact_run_speed_table[arg0->actor_id - 0x40].a;
        }
        arg0->spd_z = 0;
        arg0->anim_ctrl = (sp10.a[0] << 24) + 0x700;
        arg0->routine_2 = 1;
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point(arg0, arg0->anim_tbl, arg0->anim_data)) {
            arg0->anim_ctrl = (sp18.a[0] << 24) + 0x700;
            arg0->routine_2 = 2;
        }
        break;
    case EVTACT_WP_MOVE:
        col_em_check_climb_drop(arg0);
        if (evtact_move_toward_point(arg0, arg0->anim_tbl, arg0->anim_data)) {
            bitflag_set(&g_room_flags, arg0->done_flag_bit);
            arg0->routine_1 = 6;
            arg0->routine_2 = 0;
            if (arg0->ctrl_flg & 4) {
                arg0->routine_1 = 5;
                arg0->routine_2 = state;
            }
        }
        break;
    }
}

void evtact_loop_idle_anim(EvtActIdleWork *arg0) {
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    EvtIdleAnimIds sp10 = k_evtact_idle_anim_ids;

    switch (arg0->routine_2) {
    case EVTACT_ANIM_INIT:
        arg0->anim_ctrl = (sp10.v[0] << 24) + 0x700;
        arg0->routine_2 = 1;
    case EVTACT_ANIM_ACTIVE:
        skelanim_step_euler_keyframe(arg0, arg0->anim_tbl, arg0->anim_data, 0x200);
        break;
    }
}

void evtact_walk_back_to_waypoint(EvtActWalkBackWork *arg0, s32 arg1, s32 arg2) {
    extern void bitflag_set(void *, u32);
    extern s32 g_room_flags;

    switch (arg0->routine_2) {
    case EVTACT_ANIM_INIT:
        if (arg0->actor_id < 0x10U) {
            arg0->spd_x = -k_evtact_walk_back_speed_table[arg0->actor_id + 0x10].spd_val;
        } else {
            arg0->spd_x = -k_evtact_walk_back_speed_table[arg0->actor_id - 0x40].spd_val;
        }
        arg0->anim_ctrl = 0x700;
        arg0->spd_z = 0;
        arg0->routine_2 = 1;
    case EVTACT_ANIM_ACTIVE:
        if (evtact_move_toward_point(arg0, arg1, arg2)) {
            bitflag_set(&g_room_flags, arg0->done_flag_bit);
            arg0->routine_1 = 6;
            arg0->routine_2 = 0;
            if (arg0->ctrl_flg & 4) {
                arg0->routine_1 = 7;
                arg0->routine_2 = 2;
            }
        }
        return;
    }
}

void evtact_limp_back_to_waypoint(EvtActLimpBackWork *arg0, s32 arg1, s32 arg2) {
    extern void bitflag_set(void *, u32);
    extern s32 g_room_flags;

    switch (arg0->routine_2) {
    case EVTACT_ANIM_INIT:
        if (arg0->actor_id < 0x10U) {
            arg0->spd_x = -k_evtact_limp_back_speed_table[arg0->actor_id + 0x10].spd_val;
            arg0->spd_y = (-k_evtact_limp_back_speed_table[arg0->actor_id + 0x10].spd_val) >> 16;
        } else {
            arg0->spd_x = -k_evtact_limp_back_speed_table[arg0->actor_id - 0x40].spd_val;
            arg0->spd_y = (-k_evtact_limp_back_speed_table[arg0->actor_id - 0x40].spd_val) >> 16;
        }
        arg0->anim_ctrl = 0x01000700;
        arg0->spd_z = 0;
        arg0->routine_2 = 1;
    case EVTACT_ANIM_ACTIVE:
        if (evtact_move_toward_point(arg0, arg1, arg2)) {
            bitflag_set(&g_room_flags, arg0->done_flag_bit);
            arg0->routine_1 = 6;
            arg0->routine_2 = 0;
            if (arg0->ctrl_flg & 4) {
                arg0->routine_1 = 8;
                arg0->routine_2 = 2;
            }
        }
        return;
    }
}

void evtact_turn_to_waypoint(EvtActTurnWork *arg0) {
    extern void bitflag_set(void *, u8);
    extern const EvtTurnAnimIds k_evtact_walk_anim_ids;
    extern u8 g_room_flags[];

    EvtTurnAnimIds s = k_evtact_walk_anim_ids;
    switch (arg0->routine_2) {
    case EVTACT_WP_INIT:
        arg0->anim_ctrl = (s.a[0] << 24) + 0x700;
        arg0->routine_2 = 1;
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point(arg0, arg0->anim_tbl, arg0->anim_data)) {
            bitflag_set(g_room_flags, arg0->done_flag_bit);
            arg0->routine_1 = 6;
            arg0->routine_2 = 0;
            if (arg0->ctrl_flg & 4) {
                arg0->routine_1 = 9;
                arg0->routine_2 = 2;
            }
        }
        break;
    }
}

void evtact_rootmot_bank_weapon(s32 arg0) {
    evtact_step_rootmot_anim(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))));
}

void evtact_rootmot_bank_direct(void *arg0, s32 arg1, s32 arg2) {
    evtact_step_rootmot_anim(arg0, arg1, arg2);
}

void evtact_rootmot_bank_primary(s32 arg0) {
    evtact_step_rootmot_anim(arg0, (*(s32 *)((s8 *)(arg0) + (0x21C))), (*(s32 *)((s8 *)(arg0) + (0x220))));
}

void evtact_rootmot_bank_secondary(s32 arg0) {
    evtact_step_rootmot_anim(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))));
}

void evtact_noop_slot_14(void) {

}

void evtact_noop_slot_15(void) {

}

void evtact_noop_slot_16(void) {

}

void evtact_noop_slot_17(void) {

}

void evtact_walk_avoid_obstacle(EvtActAvoidWalkWork *arg0) {
    extern void bitflag_set(void *, u8);
    extern const EvtTurnAnimIds k_evtact_walk_anim_ids;
    extern u8 g_room_flags[];
    extern EvtAvoidWalkSpeedEntry k_evtact_walk_speed_table[];

    EvtTurnAnimIds s = k_evtact_walk_anim_ids;
    s32 st = arg0->routine_2;

    switch (st) {
    case EVTACT_WP_INIT:
        if (arg0->actor_id < 0x10U) {
            arg0->spd_x = k_evtact_walk_speed_table[arg0->actor_id + 0x10].spd_val;
        } else {
            arg0->spd_x = k_evtact_walk_speed_table[arg0->actor_id - 0x40].spd_val;
        }
        arg0->spd_z = 0;
        arg0->anim_ctrl = (s.a[0] << 24) + 0x700;
        arg0->routine_2 = 1;
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point(arg0, arg0->anim_tbl, arg0->anim_data)) {
            arg0->routine_2 = 2;
        }
        break;
    case EVTACT_WP_MOVE:
        if ((!(arg0->sca_flg & 0x10) || sca_trigger_stairs(arg0, 0x1C2, g_sca_last_hit_col_ptr) == 0) &&
            evtact_move_toward_point(arg0, arg0->anim_tbl, arg0->anim_data)) {
            bitflag_set(g_room_flags, arg0->done_flag_bit);
            arg0->routine_1 = 6;
            arg0->routine_2 = 0;
            if (arg0->ctrl_flg & 4) {
                arg0->routine_1 = 0x12;
                arg0->routine_2 = st;
            }
        }
        break;
    }
}

void evtact_noop_slot_19(void) {

}

void evtact_noop_slot_20(void) {

}

void evtact_turn_to_angle(EvtActAngleWork *arg0) {
    extern void bitflag_set(void *, u8);
    extern EvtAngleAnimIds k_evtact_walk_anim_ids;
    extern s32 g_room_flags;

    EvtAngleAnimIds tbl = k_evtact_walk_anim_ids;

    switch (arg0->routine_2) {
    case EVTACT_WP_INIT: {
        s32 v = tbl.a[0];
        arg0->routine_2 = 1;
        arg0->anim_ctrl = (v << 24) + 0x700;
    }
    case EVTACT_WP_TURN:
        if (evtact_rotate_toward_yaw(arg0, arg0->anim_tbl, arg0->anim_data) != 0) {
            bitflag_set(&g_room_flags, arg0->done_flag_bit);
            arg0->routine_1 = 6;
            arg0->routine_2 = 0;
            if (arg0->ctrl_flg & 4) {
                arg0->routine_1 = 0x15;
                arg0->routine_2 = 2;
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

void evtact_burn_explode_seq(EvtActBurnWork *arg0) {
    extern u8 skelanim_step_euler_keyframe(EvtActBurnWork *, s32, s32, s32);

    SVECTOR sv;
    s8 arr[2] = { 15, 17 };
    u8 v;

    switch (arg0->routine_2) {
    case EVTACT_ANIM_INIT:
        arg0->anim_ctrl.w = 0x0D000F00;
        arg0->yaw_offset = 0x800;
        arg0->routine_2 = 1;
        arg0->rise_cnt = 6;
        arg0->fall_cnt = 6;
        arg0->fx_flg |= 1;
    case EVTACT_ANIM_ACTIVE:
        if (arg0->rise_cnt != 0) {
            arg0->rise_cnt--;
            arg0->pos_y += 50;
        }
        if (arg0->rise_cnt == 0 && arg0->fall_cnt != 0) {
            arg0->fall_cnt--;
            arg0->pos_y -= 50;
        }
        arg0->rot_y += arg0->yaw_offset;
        actor_apply_grapple_offset(arg0, arg0->sec_anim_tbl, arg0->sec_anim_data, 0);
        arg0->rot_y -= arg0->yaw_offset;
        arg0->routine_2 += skelanim_step_euler_keyframe(arg0, arg0->sec_anim_tbl, arg0->sec_anim_data, 0x100);
        v = arg0->anim_ctrl.b.b1;
        if (v >= 0x29 && v < 0x63 && (v & 1) == 0) {
            EvtBurnPartWork *p = arg0->parts;
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            esp_spawn_basic((actor_rand_u8() << 3) + 0x400, actor_rand_u8() << 4, &p[8].world_mat_ref, &sv);
        }
        if (arg0->anim_ctrl.b.b1 >= 0x64 && arg0->anim_ctrl.b.b1 < 0x69) {
            EvtBurnPartWork *q;
            {
                EvtBurnPartWork *p = arg0->parts;
                sv.vx = 0;
                sv.vy = 0;
                sv.vz = 0;
                esp_spawn_basic(0x1000, actor_rand_u8() << 4, &p[8].world_mat_ref, &sv);
            }
            {
                EvtBurnPartWork *p = arg0->parts;
                sv.vx = 0;
                sv.vy = 0;
                sv.vz = 0;
                esp_spawn_basic(0x1400, actor_rand_u8() << 4, &p[8].world_mat_ref, &sv);
            }
            q = &arg0->parts[8];
            arg0->parts[8].be_flg |= 0x80;
            q->shade_lvl = 0x40;
            q->shade_rgb = 0x202030;
            q = &arg0->parts[0];
            q->shade_lvl = 0x80;
            q->shade_rgb = 0x101030;
            q->be_flg |= 0x80;
        }
        break;
    case EVTACT_ANIM_DONE:
        break;
    }
}

void evtact_step_anim(EvtActStepAnimWork *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->routine_2) {
    case EVTACT_ANIM_INIT:
        arg0->routine_2 = 1;
        arg0->blend_flg = 7;
        if (arg0->ctrl_flg & 0x40) {
            arg0->blend_flg = 0;
        }
    case EVTACT_ANIM_ACTIVE:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, ((((u8 *)arg0)[0x269] >> 7) << 16) | 0x200) != 0) {
            arg0->routine_2 = 2;
            if (arg0->ctrl_flg & 4) {
                arg0->routine_2 = 1;
            }
            arg0->rot_y += arg0->end_yaw_delta;
        } else {
            u16 flg = arg0->ctrl_flg;
            if (flg & 8) {
                u32 m = flg & 0x80;
                s32 b = (m != 0);
                if (skelanim_step_euler_keyframe(arg0, arg1, arg2, (b << 16) | 0x200) != 0) {
                    arg0->routine_2 = 2;
                    if (arg0->ctrl_flg & 4) {
                        arg0->routine_2 = 1;
                    }
                    arg0->rot_y += arg0->end_yaw_delta;
                }
            }
            arg0->rot_y += arg0->turn_step;
        }
        break;
    case EVTACT_ANIM_DONE:
        break;
    }
}

u8 evtact_turn_toward_point(EvtActTurnPointWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(EvtActTurnPointWork *, s16, s16, s16);
    extern void sndmgr_play_footstep_sfx(s32, u32, EvtActTurnPointWork *);
    extern void skelanim_step_euler_keyframe(EvtActTurnPointWork *, s32, s32, s32);

    if (actor_calc_turn_step_xz(arg0, arg0->dest_x, arg0->dest_z, 0x15E) != 0) {
        s32 flags;
        actor_turn_toward_xz(arg0, arg0->dest_x, arg0->dest_z, arg0->turn_step);
        flags = *arg0->keyframe_flg_ptr;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
            g_game_state.footstep_snd_flg |= 2;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        return 0;
    }
    return 1;
}

u8 evtact_move_toward_point(EvtActMovePointWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(EvtActMovePointWork *, s32, s32, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, EvtActMovePointWork *);
    extern void skelanim_step_euler_keyframe(EvtActMovePointWork *, s32, s32, s32);

    u32 flags;
    s32 dx;
    s32 dz;

    actor_turn_toward_xz(arg0, arg0->dest_x, arg0->dest_z, (s16)((1 - ((arg0->spd_x >> 15) * 2)) * arg0->turn_step));
    actor_apply_local_vel_xz(arg0, 0);
    flags = *arg0->keyframe_flg_ptr;
    if (flags & 0x4000) {
        if (arg0->routine_1 == 5) {
            sndmgr_play_footstep_sfx(1, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            g_game_state.footstep_snd_flg |= 4;
        } else {
            sndmgr_play_footstep_sfx(0, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            g_game_state.footstep_snd_flg |= 2;
        }
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    dx = arg0->pos_x - arg0->dest_x;
    dz = arg0->pos_z - arg0->dest_z;
    return gte_sqrt_u32(dx * dx + dz * dz) < 100;
}

u8 evtact_rotate_toward_yaw(EvtActRotateYawWork *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_play_footstep_sfx(s32, s32, EvtActRotateYawWork *);
    extern void skelanim_step_euler_keyframe(EvtActRotateYawWork *, s32, s32, s32);

    s32 flags;

    if (actor_calc_turn_step_yaw(arg0, arg0->dest_x, 0x80) == 0) {
        return 1;
    }
    actor_turn_toward_yaw(arg0, arg0->dest_x, arg0->dest_z);
    flags = *arg0->keyframe_flg_ptr;
    if (flags & 0x4000) {
        sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 0xD) * 3) + 4, arg0);
        g_game_state.footstep_snd_flg |= 2;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    return 0;
}

void evtact_step_rootmot_anim(EvtActRootmotWork *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_play_footstep_sfx(s32, s32, EvtActRootmotWork *);
    extern s32 skelanim_step_euler_keyframe(EvtActRootmotWork *, s32, s32, s32);

    u32 flags;
    u32 f;
    switch (arg0->routine_2) {
    case EVTACT_ANIM_INIT:
        arg0->routine_2 = 1;
        arg0->blend_flg = 7;
        if (arg0->ctrl_flg.h & 0x40) {
            arg0->blend_flg = 0;
        }
        f = arg0->ctrl_flg.h;
        if (f & 0x100) {
            u32 x = f & 0x80;
            actor_extract_anim_root_delta(arg0, arg1, arg2, x != 0);
        }
    case EVTACT_ANIM_ACTIVE:
        flags = *arg0->keyframe_flg_ptr;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((flags & 0x2000) >> 13) * 3) + 4, arg0);
            g_game_state.footstep_snd_flg |= 2;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, arg0->ctrl_flg.b.lo >> 7);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, ((arg0->ctrl_flg.b.lo >> 7) << 16) | 0x200) != 0) {
            arg0->routine_2 = 2;
            if (arg0->ctrl_flg.h & 4) {
                arg0->routine_2 = 1;
            }
            arg0->rot_y += arg0->end_yaw_delta;
            actor_apply_local_vel_yz(arg0, 0, 0);
            return;
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        f = arg0->ctrl_flg.h;
        if (f & 8) {
            u32 x = f & 0x80;
            u32 b = (x != 0);
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, (b << 16) | 0x200) != 0) {
                arg0->routine_2 = 2;
                if (arg0->ctrl_flg.h & 4) {
                    arg0->routine_2 = 1;
                }
                arg0->rot_y += arg0->end_yaw_delta;
            }
            actor_apply_local_vel_yz(arg0, 0, 0);
        }
        arg0->rot_y += arg0->turn_step;
        break;
    case EVTACT_ANIM_DONE:
        break;
    }
}

void re2_memset(s8 *arg0, s8 arg1, s32 arg2) {
    s32 var_v0;
    s8 *var_a0;

    var_a0 = arg0;
    var_v0 = arg2 - 1;
    if (arg2 != 0) {
        do {
            *var_a0 = arg1;
            var_v0 -= 1;
            var_a0 += 1;
        } while (var_v0 != -1);
    }
}

u8 *re2_strncpy(u8 *arg0, u8 *arg1, u32 arg2) {
    u32 var_v1;
    u8 *var_a1;
    u8 *var_a3;

    var_a1 = arg1;
    var_a3 = arg0;
    var_v1 = 0;
    if (arg2 != 0) {
        do {
            *var_a3 = *var_a1;
            if (*var_a1 != 0) {
                var_a1 += 1;
            }
            var_v1 += 1;
            var_a3 += 1;
        } while (var_v1 < arg2);
    }
    return arg0;
}

s32 re2_memcpy_end(s32 arg0, s32 arg1, s32 arg2) {
    memcpy((void *)arg0, (void *)arg1, arg2);
    return arg0 + arg2;
}

u8 *re2_strdup(u8 *arg0) {
    s32 len;
    u8 *dst;
    s32 i;

    if (arg0 == NULL) {
        return NULL;
    }
    len = re2_strlen(arg0);
    dst = arena_malloc_wrap(len + 1);
    for (i = 0; i <= len; i++) {
        dst[i] = arg0[i];
    }
    return dst;
}

s32 re2_strcmp(u8 *arg0, u8 *arg1) {
    s32 diff = *arg0 - *arg1;

    if (diff == 0) {
        while (*arg0 != 0 && *arg1 != 0) {
            diff = *arg0++ - *arg1++;
            if (diff != 0) {
                break;
            }
        }
        if (diff == 0) {
            if (*arg0 != 0) {
                return *arg0;
            }
            if (*arg1 != 0) {
                return -*arg1;
            }
            return 0;
        }
    }
    return diff;
}

s32 re2_strlen(u8 *arg0) {
    s32 var_v1;

    if (arg0 == NULL) {
        return 0;
    }
    var_v1 = 0;
    while (*arg0++ != 0) {
        var_v1 += 1;
    }
    return var_v1;
}

u8 *re2_strcpy(u8 *arg0, u8 *arg1) {
    u8 *temp_v0;
    u8 *var_a0;
    u8 *var_a1;
    u8 var_v1;

    var_a0 = arg0;
    var_a1 = arg1;
    var_v1 = *var_a1;
    temp_v0 = var_a0;
    if (var_v1 != 0) {
        do {
            var_a1 += 1;
            *var_a0 = var_v1;
            var_v1 = *var_a1;
            var_a0 += 1;
        } while (var_v1 != 0);
    }
    *var_a0 = 0;
    return temp_v0;
}
