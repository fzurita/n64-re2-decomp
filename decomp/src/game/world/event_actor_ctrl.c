/* game/world/event_actor_ctrl.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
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
#define EVTACT_ANIM_LIMP_BACK_CTRL 0x01000700
#define EVTACT_ANIM_BURN_CTRL      0x0D000F00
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
    F5_PTR_CELL(EvtBurnPartWork) parts;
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
    F5_PTR_CELL(s32) keyframe_flg_ptr;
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
    F5_PTR_CELL(u32) keyframe_flg_ptr;
    u8 pad218[0x48];
    s16 dest_x;
    s16 dest_z;
    u8 pad264[0xC];
    s16 turn_step;
} EvtActMovePointWork;
typedef struct {
    u8 pad0[0x214];
    F5_PTR_CELL(s32) keyframe_flg_ptr;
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
    F5_PTR_CELL(u32) keyframe_flg_ptr;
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

typedef void (*k_evtact_action_handler_table_PcFn)(EvtActDispatchWork *, s32, s32);
extern F5_FPTR_CELL(k_evtact_action_handler_table_PcFn) k_evtact_action_handler_table[];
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

extern s32 col_em_check_climb_drop(void *);
extern void bitflag_set(void *, u32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void actor_turn_toward_xz(void *, s16, s16, s16);
extern void sndmgr_play_footstep_sfx(s32, u32, void *);

extern void actor_pin_foot_ik_anchor(EvtActDispatchWork *, s32, s32);
extern s32 blk_path_update_enemy_route(EvtActDispatchWork *, s32 *, s32, s32);
extern s32 sca_trigger_stairs(EvtActAvoidWalkWork *, s32, void *);
extern void actor_apply_grapple_offset(EvtActBurnWork *, void *, void *, s32);
extern u8 actor_rand_u8(void);
extern s32 esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern s32 actor_calc_turn_step_xz(EvtActTurnPointWork *, s16, s16, s32);
extern void actor_apply_local_vel_xz(EvtActMovePointWork *, s32);
extern s32 gte_sqrt_u32(s32);
extern void actor_turn_toward_yaw(EvtActRotateYawWork *, s32, s32);
extern s32 actor_calc_turn_step_yaw(EvtActRotateYawWork *, s32, s32);
extern void actor_apply_local_vel_yz(EvtActRootmotWork *, s32, s32);
extern void actor_extract_anim_root_delta(EvtActRootmotWork *, void *, void *, s32);
extern void *memcpy(void *, const void *, unsigned long);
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

    if (actor->actor_id < EVTACT_PLAYER_ID_LIMIT_U) {
        if (!(actor->route_flg & EVTACT_ROUTE_INIT_FLAG)) {
            actor->route_flg |= EVTACT_ROUTE_INIT_MASK;
        }
        if (!(actor->route_flg & EVTACT_ROUTE_LOCKED_FLAG)) {
            s32 z;
            goal_pos[0] = actor->goal_x;
            z = actor->goal_z;
            goal_pos[1] = 0;
            goal_pos[2] = z;
            blk_path_update_enemy_route(actor, goal_pos, 0, 0);
        }
    }
    if ((u32)(actor->actor_id - EM_ID_ZOMBIE_COP) < EVTACT_ZOMBIE_ID_RANGE_U) {
        cur_anim_tbl = actor->ext_anim_tbl;
        cur_anim_data = actor->ext_anim_data;
    }
    if (actor->ctrl_flg & EVTACT_CTRL_HALF_RATE) {
        if (actor->ctrl_flg & EVTACT_CTRL_HALF_PHASE) {
            goto skip_call;
        }
    }
    F5_FPTR_GET(k_evtact_action_handler_table[actor->routine_1], k_evtact_action_handler_table_PcFn)(actor, cur_anim_tbl, cur_anim_data);
skip_call:
    actor->ctrl_flg ^= EVTACT_CTRL_HALF_PHASE;
    if (actor->ctrl_flg & EVTACT_CTRL_IK_LEFT) {
        actor_pin_foot_ik_anchor(actor, 0, 0);
    }
    if (actor->ctrl_flg & EVTACT_CTRL_IK_RIGHT) {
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
        if (actor->actor_id < EVTACT_PLAYER_ID_LIMIT) {
            actor->spd_x = k_evtact_walk_speed_table[actor->actor_id + EVTACT_SPEED_TBL_PL_OFS].spd_fwd;
        } else {
            actor->spd_x = k_evtact_walk_speed_table[actor->actor_id - EVTACT_SPEED_TBL_NPC_OFS].spd_fwd;
        }
        actor->spd_z = 0;
        {
            s32 v = s.a[0];
            actor->routine_2 = EVTACT_WP_TURN;
            actor->anim_ctrl = (v << 24) + EVTACT_ANIM_BLEND_INIT;
        }
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point((EvtActTurnPointWork *)actor, actor->anim_tbl, actor->anim_data)) {
            actor->routine_2 = EVTACT_WP_MOVE;
        }
        break;
    case EVTACT_WP_MOVE:
        col_em_check_climb_drop(actor);
        if (evtact_move_toward_point((EvtActMovePointWork *)actor, actor->anim_tbl, actor->anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = EVTACT_RTN_IDLE;
            actor->routine_2 = EVTACT_WP_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine_1 = EVTACT_RTN_WALK;
                actor->routine_2 = EVTACT_WP_MOVE;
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
        if (actor->actor_id < EVTACT_PLAYER_ID_LIMIT) {
            actor->spd_x = k_evtact_run_speed_table[actor->actor_id + EVTACT_SPEED_TBL_PL_OFS].a;
        } else {
            actor->spd_x = k_evtact_run_speed_table[actor->actor_id - EVTACT_SPEED_TBL_NPC_OFS].a;
        }
        actor->spd_z = 0;
        actor->anim_ctrl = (walk_ids.a[0] << 24) + EVTACT_ANIM_BLEND_INIT;
        actor->routine_2 = EVTACT_WP_TURN;
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point((EvtActTurnPointWork *)actor, actor->anim_tbl, actor->anim_data)) {
            actor->anim_ctrl = (run_ids.a[0] << 24) + EVTACT_ANIM_BLEND_INIT;
            actor->routine_2 = EVTACT_WP_MOVE;
        }
        break;
    case EVTACT_WP_MOVE:
        col_em_check_climb_drop(actor);
        if (evtact_move_toward_point((EvtActMovePointWork *)actor, actor->anim_tbl, actor->anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = EVTACT_RTN_IDLE;
            actor->routine_2 = EVTACT_WP_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine_1 = EVTACT_RTN_RUN;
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
        actor->anim_ctrl = (idle_ids.v[0] << 24) + EVTACT_ANIM_BLEND_INIT;
        actor->routine_2 = EVTACT_ANIM_ACTIVE;
    case EVTACT_ANIM_ACTIVE:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->anim_tbl), F5_PTR(void, actor->anim_data), EVTACT_SKEL_STEP_DEFAULT);
        break;
    }
}

void evtact_walk_back_to_waypoint(EvtActWalkBackWork *actor, s32 anim_tbl, s32 anim_data) {
    switch (actor->routine_2) {
    case EVTACT_ANIM_INIT:
        if (actor->actor_id < EVTACT_PLAYER_ID_LIMIT_U) {
            actor->spd_x = -k_evtact_walk_back_speed_table[actor->actor_id + EVTACT_SPEED_TBL_PL_OFS].spd_val;
        } else {
            actor->spd_x = -k_evtact_walk_back_speed_table[actor->actor_id - EVTACT_SPEED_TBL_NPC_OFS].spd_val;
        }
        actor->anim_ctrl = EVTACT_ANIM_BLEND_INIT;
        actor->spd_z = 0;
        actor->routine_2 = EVTACT_ANIM_ACTIVE;
    case EVTACT_ANIM_ACTIVE:
        if (evtact_move_toward_point((EvtActMovePointWork *)actor, anim_tbl, anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = EVTACT_RTN_IDLE;
            actor->routine_2 = EVTACT_ANIM_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine_1 = EVTACT_RTN_WALK_BACK;
                actor->routine_2 = EVTACT_ANIM_DONE;
            }
        }
        return;
    }
}

void evtact_limp_back_to_waypoint(EvtActLimpBackWork *actor, s32 anim_tbl, s32 anim_data) {
    switch (actor->routine_2) {
    case EVTACT_ANIM_INIT:
        if (actor->actor_id < EVTACT_PLAYER_ID_LIMIT_U) {
            actor->spd_x = -k_evtact_limp_back_speed_table[actor->actor_id + EVTACT_SPEED_TBL_PL_OFS].spd_val;
            actor->spd_y = (-k_evtact_limp_back_speed_table[actor->actor_id + EVTACT_SPEED_TBL_PL_OFS].spd_val) >> 16;
        } else {
            actor->spd_x = -k_evtact_limp_back_speed_table[actor->actor_id - EVTACT_SPEED_TBL_NPC_OFS].spd_val;
            actor->spd_y = (-k_evtact_limp_back_speed_table[actor->actor_id - EVTACT_SPEED_TBL_NPC_OFS].spd_val) >> 16;
        }
        actor->anim_ctrl = EVTACT_ANIM_LIMP_BACK_CTRL;
        actor->spd_z = 0;
        actor->routine_2 = EVTACT_ANIM_ACTIVE;
    case EVTACT_ANIM_ACTIVE:
        if (evtact_move_toward_point((EvtActMovePointWork *)actor, anim_tbl, anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = EVTACT_RTN_IDLE;
            actor->routine_2 = EVTACT_ANIM_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine_1 = EVTACT_RTN_LIMP_BACK;
                actor->routine_2 = EVTACT_ANIM_DONE;
            }
        }
        return;
    }
}

void evtact_turn_to_waypoint(EvtActTurnWork *actor) {
    EvtWalkAnimIds s = k_evtact_walk_anim_ids;
    switch (actor->routine_2) {
    case EVTACT_WP_INIT:
        actor->anim_ctrl = (s.a[0] << 24) + EVTACT_ANIM_BLEND_INIT;
        actor->routine_2 = EVTACT_WP_TURN;
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point((EvtActTurnPointWork *)actor, actor->anim_tbl, actor->anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = EVTACT_RTN_IDLE;
            actor->routine_2 = EVTACT_WP_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine_1 = EVTACT_RTN_TURN_POINT;
                actor->routine_2 = EVTACT_WP_MOVE;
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
        if (actor->actor_id < EVTACT_PLAYER_ID_LIMIT_U) {
            actor->spd_x = k_evtact_walk_speed_table[actor->actor_id + EVTACT_SPEED_TBL_PL_OFS].spd_fwd;
        } else {
            actor->spd_x = k_evtact_walk_speed_table[actor->actor_id - EVTACT_SPEED_TBL_NPC_OFS].spd_fwd;
        }
        actor->spd_z = 0;
        actor->anim_ctrl = (s.a[0] << 24) + EVTACT_ANIM_BLEND_INIT;
        actor->routine_2 = EVTACT_WP_TURN;
    case EVTACT_WP_TURN:
        if (evtact_turn_toward_point((EvtActTurnPointWork *)actor, actor->anim_tbl, actor->anim_data)) {
            actor->routine_2 = EVTACT_WP_MOVE;
        }
        break;
    case EVTACT_WP_MOVE:
        if ((!(actor->sca_flg & EVTACT_SCA_STAIRS_FLAG) || sca_trigger_stairs(actor, EVTACT_STAIR_TRIGGER_DIST, F5_PTR(void, g_sca_last_hit_col_ptr)) == 0) &&
            evtact_move_toward_point((EvtActMovePointWork *)actor, actor->anim_tbl, actor->anim_data)) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = EVTACT_RTN_IDLE;
            actor->routine_2 = EVTACT_WP_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine_1 = EVTACT_RTN_WALK_AVOID;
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
        actor->routine_2 = EVTACT_WP_TURN;
        actor->anim_ctrl = (v << 24) + EVTACT_ANIM_BLEND_INIT;
    }
    case EVTACT_WP_TURN:
        if (evtact_rotate_toward_yaw((EvtActRotateYawWork *)actor, actor->anim_tbl, actor->anim_data) != 0) {
            bitflag_set(g_room_flags, actor->done_flag_bit);
            actor->routine_1 = EVTACT_RTN_IDLE;
            actor->routine_2 = EVTACT_WP_INIT;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine_1 = EVTACT_RTN_TURN_ANGLE;
                actor->routine_2 = EVTACT_WP_MOVE;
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
    s8 arr[2] = { EVTACT_BURN_ANIM_ID_A, EVTACT_BURN_ANIM_ID_B };
    u8 v;

    switch (actor->routine_2) {
    case EVTACT_ANIM_INIT:
        actor->anim_ctrl.w = EVTACT_ANIM_BURN_CTRL;
        actor->yaw_offset = ANGLE_180;
        actor->routine_2 = EVTACT_ANIM_ACTIVE;
        actor->rise_cnt = 6;
        actor->fall_cnt = 6;
        actor->fx_flg |= 1;
    case EVTACT_ANIM_ACTIVE:
        if (actor->rise_cnt != 0) {
            actor->rise_cnt--;
            actor->pos_y += EVTACT_BURN_POS_Y_STEP;
        }
        if (actor->rise_cnt == 0 && actor->fall_cnt != 0) {
            actor->fall_cnt--;
            actor->pos_y -= EVTACT_BURN_POS_Y_STEP;
        }
        actor->rot_y += actor->yaw_offset;
        actor_apply_grapple_offset(actor, F5_PTR(void, actor->sec_anim_tbl), F5_PTR(void, actor->sec_anim_data), 0);
        actor->rot_y -= actor->yaw_offset;
        actor->routine_2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->sec_anim_tbl), F5_PTR(void, actor->sec_anim_data), EVTACT_SKEL_STEP_BURN);
        v = actor->anim_ctrl.b.b1;
        if (v >= EVTACT_BURN_SPARK_MIN_FRM && v < EVTACT_BURN_SPARK_MAX_FRM && (v & 1) == 0) {
            EvtBurnPartWork *p = F5_PTR_GET(actor->parts, EvtBurnPartWork);
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            esp_spawn_basic((actor_rand_u8() << 3) + EVTACT_BURN_ESP_SPARK_BASE, actor_rand_u8() << 4, &p[8].world_mat_ref, &sv);
        }
        if (actor->anim_ctrl.b.b1 >= EVTACT_BURN_BLAST_MIN_FRM && actor->anim_ctrl.b.b1 < EVTACT_BURN_BLAST_MAX_FRM) {
            EvtBurnPartWork *q;
            {
                EvtBurnPartWork *p = F5_PTR_GET(actor->parts, EvtBurnPartWork);
                sv.vx = 0;
                sv.vy = 0;
                sv.vz = 0;
                esp_spawn_basic(EVTACT_BURN_ESP_BLAST_A, actor_rand_u8() << 4, &p[8].world_mat_ref, &sv);
            }
            {
                EvtBurnPartWork *p = F5_PTR_GET(actor->parts, EvtBurnPartWork);
                sv.vx = 0;
                sv.vy = 0;
                sv.vz = 0;
                esp_spawn_basic(EVTACT_BURN_ESP_BLAST_B, actor_rand_u8() << 4, &p[8].world_mat_ref, &sv);
            }
            q = &F5_PTR_GET(actor->parts, EvtBurnPartWork)[8];
            F5_PTR_GET(actor->parts, EvtBurnPartWork)[8].be_flg |= BE_FLAG_HIT_LOCK;
            q->shade_lvl = EVTACT_BURN_SHADE_LVL_BODY;
            q->shade_rgb = EVTACT_BURN_SHADE_RGB_BODY;
            q = &F5_PTR_GET(actor->parts, EvtBurnPartWork)[0];
            q->shade_lvl = EVTACT_BURN_SHADE_LVL_ROOT;
            q->shade_rgb = EVTACT_BURN_SHADE_RGB_ROOT;
            q->be_flg |= BE_FLAG_HIT_LOCK;
        }
        break;
    case EVTACT_ANIM_DONE:
        break;
    }
}

void evtact_step_anim(EvtActStepAnimWork *actor, s32 anim_tbl, s32 anim_data) {
    switch (actor->routine_2) {
    case EVTACT_ANIM_INIT:
        actor->routine_2 = EVTACT_ANIM_ACTIVE;
        actor->blend_flg = 7;
        if (actor->ctrl_flg & EVTACT_CTRL_NO_BLEND) {
            actor->blend_flg = 0;
        }
    case EVTACT_ANIM_ACTIVE:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), ((((u8 *)actor)[EVTACT_CTRL_FLG_LO_OFFS] >> 7) << 16) | EVTACT_SKEL_STEP_DEFAULT) != 0) {
            actor->routine_2 = EVTACT_ANIM_DONE;
            if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                actor->routine_2 = EVTACT_ANIM_ACTIVE;
            }
            actor->rot_y += actor->end_yaw_delta;
        } else {
            u16 flg = actor->ctrl_flg;
            if (flg & EVTACT_CTRL_DOUBLE_STEP) {
                u32 m = flg & EVTACT_CTRL_MIRROR;
                s32 b = (m != 0);
                if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), (b << 16) | EVTACT_SKEL_STEP_DEFAULT) != 0) {
                    actor->routine_2 = EVTACT_ANIM_DONE;
                    if (actor->ctrl_flg & EVTACT_CTRL_LOOP) {
                        actor->routine_2 = EVTACT_ANIM_ACTIVE;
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
    if (actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, EVTACT_TURN_POINT_TOL) != 0) {
        s32 flags;
        actor_turn_toward_xz(actor, actor->dest_x, actor->dest_z, actor->turn_step);
        flags = *F5_PTR_GET(actor->keyframe_flg_ptr, s32);
        if (flags & EVTACT_KF_FOOTSTEP_BIT) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & EVTACT_KF_RIGHT_FOOT_BIT) >> 13) * 3) + 4, actor);
            g_game_state.footstep_snd_flg |= 2;
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), EVTACT_SKEL_STEP_DEFAULT);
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
    flags = *F5_PTR_GET(actor->keyframe_flg_ptr, u32);
    if (flags & EVTACT_KF_FOOTSTEP_BIT) {
        if (actor->routine_1 == EVTACT_RTN_RUN) {
            sndmgr_play_footstep_sfx(1, (((flags & EVTACT_KF_RIGHT_FOOT_BIT) >> 13) * 3) + 4, actor);
            g_game_state.footstep_snd_flg |= 4;
        } else {
            sndmgr_play_footstep_sfx(0, (((flags & EVTACT_KF_RIGHT_FOOT_BIT) >> 13) * 3) + 4, actor);
            g_game_state.footstep_snd_flg |= 2;
        }
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), EVTACT_SKEL_STEP_DEFAULT);
    dx = actor->pos_x - actor->dest_x;
    dz = actor->pos_z - actor->dest_z;
    return gte_sqrt_u32(dx * dx + dz * dz) < EVTACT_ARRIVE_DIST_TOL;
}

u8 evtact_rotate_toward_yaw(EvtActRotateYawWork *actor, s32 anim_tbl, s32 anim_data) {
    s32 flags;

    if (actor_calc_turn_step_yaw(actor, actor->dest_x, ANGLE_11_25) == 0) {
        return 1;
    }
    actor_turn_toward_yaw(actor, actor->dest_x, actor->dest_z);
    flags = *F5_PTR_GET(actor->keyframe_flg_ptr, s32);
    if (flags & EVTACT_KF_FOOTSTEP_BIT) {
        sndmgr_play_footstep_sfx(0, (((u32)(flags & EVTACT_KF_RIGHT_FOOT_BIT) >> 13) * 3) + 4, actor);
        g_game_state.footstep_snd_flg |= 2;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), EVTACT_SKEL_STEP_DEFAULT);
    return 0;
}

void evtact_step_rootmot_anim(EvtActRootmotWork *actor, s32 anim_tbl, s32 anim_data) {
    u32 flags;
    u32 f;
    switch (actor->routine_2) {
    case EVTACT_ANIM_INIT:
        actor->routine_2 = EVTACT_ANIM_ACTIVE;
        actor->blend_flg = 7;
        if (actor->ctrl_flg.h & EVTACT_CTRL_NO_BLEND) {
            actor->blend_flg = 0;
        }
        f = actor->ctrl_flg.h;
        if (f & EVTACT_CTRL_INIT_ROOTMOT) {
            u32 x = f & EVTACT_CTRL_MIRROR;
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), x != 0);
        }
    case EVTACT_ANIM_ACTIVE:
        flags = *F5_PTR_GET(actor->keyframe_flg_ptr, u32);
        if (flags & EVTACT_KF_FOOTSTEP_BIT) {
            sndmgr_play_footstep_sfx(0, (((flags & EVTACT_KF_RIGHT_FOOT_BIT) >> 13) * 3) + 4, actor);
            g_game_state.footstep_snd_flg |= 2;
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), actor->ctrl_flg.b.lo >> 7);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), ((actor->ctrl_flg.b.lo >> 7) << 16) | EVTACT_SKEL_STEP_DEFAULT) != 0) {
            actor->routine_2 = EVTACT_ANIM_DONE;
            if (actor->ctrl_flg.h & EVTACT_CTRL_LOOP) {
                actor->routine_2 = EVTACT_ANIM_ACTIVE;
            }
            actor->rot_y += actor->end_yaw_delta;
            actor_apply_local_vel_yz(actor, 0, 0);
            return;
        }
        actor_apply_local_vel_yz(actor, 0, 0);
        f = actor->ctrl_flg.h;
        if (f & EVTACT_CTRL_DOUBLE_STEP) {
            u32 x = f & EVTACT_CTRL_MIRROR;
            u32 b = (x != 0);
            if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), (b << 16) | EVTACT_SKEL_STEP_DEFAULT) != 0) {
                actor->routine_2 = EVTACT_ANIM_DONE;
                if (actor->ctrl_flg.h & EVTACT_CTRL_LOOP) {
                    actor->routine_2 = EVTACT_ANIM_ACTIVE;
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
    memcpy(F5_PTR(void, dst_addr), F5_PTR(void, src_addr), len);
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
