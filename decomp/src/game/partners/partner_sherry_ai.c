/* game/partners/partner_sherry_ai.c (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef enum PartnerCrouchCycleStep {
    PARTNER_CROUCH_INIT       = 0,
    PARTNER_CROUCH_DOWN_ANIM  = 1,
    PARTNER_CROUCH_HOLD       = 2,
    PARTNER_CROUCH_STAND_INIT = 4,
    PARTNER_CROUCH_STAND_ANIM = 5,
    PARTNER_CROUCH_DONE       = 6
} PartnerCrouchCycleStep;

typedef enum PartnerStairPhase {
    PARTNER_STAIR_INIT       = 0,
    PARTNER_STAIR_ALIGN_YAW  = 1,
    PARTNER_STAIR_ENTER_INIT = 2,
    PARTNER_STAIR_ENTER_ANIM = 3,
    PARTNER_STAIR_CLIMB_LOOP = 4,
    PARTNER_STAIR_EXIT_ANIM  = 5
} PartnerStairPhase;

typedef enum PartnerClimbLedgeStep {
    PARTNER_CLIMB_INIT       = 0,
    PARTNER_CLIMB_ALIGN_YAW  = 1,
    PARTNER_CLIMB_START_ANIM = 2,
    PARTNER_CLIMB_STEP_ANIM  = 3,
    PARTNER_CLIMB_DONE       = 4
} PartnerClimbLedgeStep;

typedef enum PartnerDropLedgeStep {
    PARTNER_DROP_INIT      = 0,
    PARTNER_DROP_EDGE_ANIM = 1,
    PARTNER_DROP_LAUNCH    = 2,
    PARTNER_DROP_FALLING   = 3,
    PARTNER_DROP_LAND_INIT = 4,
    PARTNER_DROP_LAND_ANIM = 5,
    PARTNER_DROP_DONE      = 6
} PartnerDropLedgeStep;

typedef enum SherryIdleCrouchPhase {
    SHERRY_IDLE_INIT         = 0,
    SHERRY_IDLE_STAND_LOOP   = 1,
    SHERRY_IDLE_TURN_INIT    = 2,
    SHERRY_IDLE_TURN_ANIM    = 3,
    SHERRY_IDLE_CROUCH_DOWN  = 4,
    SHERRY_IDLE_CROUCH_HOLD  = 5,
    SHERRY_IDLE_CROUCH_STAND = 6,
    SHERRY_IDLE_CROUCH_DONE  = 7
} SherryIdleCrouchPhase;

typedef enum PartnerDamageStep {
    PARTNER_DMG_INIT = 0,
    PARTNER_DMG_ANIM = 1,
    PARTNER_DMG_DONE = 2
} PartnerDamageStep;

typedef enum PartnerDeathStep {
    PARTNER_DEATH_INIT = 0,
    PARTNER_DEATH_FALL = 1,
    PARTNER_DEATH_DONE = 2
} PartnerDeathStep;

typedef struct {
    s32 flags;
    u8 pad04[1];
    s8 sub_state;
    u8 phase;
    u8 pad07[0x19B];
    u8 floor_no;
    u8 pad1A3[0x45];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer;
    union {
        s16 step_cnt;
        struct {
            u8 step_cnt_hi;
            u8 step_cnt_lo;
        } b;
    } u1F6;
    u8 pad1F8[0xE];
    s8 stair_dir;
    u8 pad207[0xD];
    s32 *anim_ctrl_ptr;
    u8 pad218[4];
    s32 main_anim_chunk;
    s32 main_anim_delta;
    u8 pad224[8];
    s32 sub_anim_chunk;
    s32 sub_anim_delta;
    u8 pad234[0x33];
    u8 stair_flag_id;
    u8 pad268[7];
    u8 damage_cnt;
} PartnerStairActor;
typedef struct {
    u8 pad0[0x19A7A];
    u16 player_action_flags;
} PartnerStairGameState;
typedef struct {
    u8 pad0[0x19A5C];
    u32 sys_flags_a;
    u8 pad19A60[0x1A];
    u16 player_action_flags;
    u8 pad19A7C[0x2C0];
    void *partner_actor;
} PartnerClimbGameState;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04;
    u8 sub_state;             /* 0x005 */
    u8 phase;             /* 0x006 */
    u8 step;             /* 0x007 */
    u8 char_id;             /* 0x008 */
    u8 pad09[0x1F];
    s32 x;              /* 0x028 */
    s32 y;              /* 0x02C */
    s32 z;              /* 0x030 */
    u16 prev_x;            /* 0x034 */
    u16 prev_y;            /* 0x036 */
    u16 prev_z;            /* 0x038 */
    u8 pad3A[0x2C];
    u16 yaw;            /* 0x066 */
    u8 pad68[0x13A];
    u8 floor_no;            /* 0x1A2 */
    u8 pad1A3[0x11];
    u16 col_x;           /* 0x1B4 */
    u16 col_z;           /* 0x1B6 */
    u8 pad1B8[0x28];
    u16 vel_x;           /* 0x1E0 */
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;             /* 0x1E8 */
    u8 pad1EC[0x28];
    u32 *anim_ctrl_ptr;          /* 0x214 */
    u8 pad218[4];
    s32 main_anim_chunk;           /* 0x21C */
    s32 main_anim_delta;           /* 0x220 */
    u8 pad224[8];
    s32 sub_anim_chunk;           /* 0x22C */
    s32 sub_anim_delta;           /* 0x230 */
    u8 pad234[0x2A];
    s16 floor_y;           /* 0x25E */
    u8 pad260[0xF];
    u8 damage_cnt;            /* 0x26F */
    u8 pad270[0x40];
    u16 climb_yaw;           /* 0x2B0 */
} PartnerClimbActor;
typedef struct {
    s32 flags;
    u8 pad_04;
    u8 sub_state;
    u8 phase;
    u8 step;
    u8 char_id;
    u8 pad_09[0x1F];
    union {
        struct {
            s32 x;
            s32 y;
            s32 z;
        } w;
        struct {
            u16 x_hi;
            u16 x_lo;
            u16 y_hi;
            u16 y_lo;
            u16 z_hi;
            u16 z_lo;
        } h;
    } pos;
    u16 prev_x;
    u16 prev_y;
    u16 prev_z;
    u8 pad_3A[0x168];
    u8 floor_no;
    u8 pad_1A3[0x11];
    u16 col_x;
    u16 col_z;
    u8 pad_1B8[0x28];
    u16 vel_x;
    u8 pad_1E2[2];
    s16 vel_z;
    u8 pad_1E6[2];
    s8 anim_id;
    u8 anim_frame;
    s8 anim_flags;
    u8 pad_1EB[9];
    s16 timer;
    u8 pad_1F6[0x36];
    s32 sub_anim_chunk;
    s32 sub_anim_delta;
    u8 pad_234[0x2A];
    s16 floor_y;
    u8 pad_260[0xF];
    u8 damage_cnt;
} PartnerDropActor;
typedef struct {
    u8 pad_0[0x19A5C];
    s32 sys_flags_a;
    u8 pad_19A60[0x1A];
    u16 player_action_flags;
    u8 pad_19A7C[0x2C0];
    PartnerDropActor *partner_actor;
} PartnerDropGameState;
typedef struct {
    u8 pad[0x19AE6];
    s16 player_yaw;
} PartnerAlignGameState;
typedef struct {
    s32 flags;
    s32 state;
} PartnerAlignActor;
typedef struct {
    u8 pad[0x19AE6];
    u16 player_yaw;
} PartnerOppAlignGameState;
typedef struct {
    u8 pad[4];
    s32 state;
} PartnerOppAlignActor;
typedef struct {
    u8 pad0[0x19C60];
    s16 player_vel_x;
} PartnerEvadeGameState;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
} PartnerEnemyPosX;
typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 routine_0;
            u8 routine_1;
            u8 phase;
            u8 step;
        } b;
    } state;
    u8 pad8[0x28];
    s32 pos_z;
    u8 pad34[0x178];
    u32 bg_hit_flags;
    u8 pad1B0[0x44];
    s16 timer;
    u8 pad1F6[0x6A];
    s16 target_x;
    s16 target_z;
    u8 pad264[0x56];
    u16 dist_to_player;
} PartnerEvadeActor;
typedef struct {
    u8 pad0[5];
    u8 sub_state;
} SherryTacticDispatchActor;
typedef struct {
    u8 pad[0x19C60];
    s16 player_vel_x;
} PartnerRetreatGameState;
typedef struct {
    u8 pad0[0x1AA];
    union {
        u16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } tactic_flags;
    u8 pad1[0x10C];
    u16 ai_flags;
} SherryTacticActor;
typedef struct {
    u8 pad0[4];
    u32 state;
    u8 pad08[0x1E5];
    u8 injury_level;
    u8 pad1EE[4];
    s16 life;
    s16 timer;
    u8 pad1F6[8];
    s16 max_life;
    u8 pad200[0xB4];
    s16 goal_x;
    s16 goal_z;
    u16 ai_flags;
    u16 dist_to_player;
} SherryIdleActor;
typedef struct {
    u8 pad0[6];
    u8 phase;
} SherryIdlePhaseView;
typedef struct {
    u8 pad0[0x2195F];
    u8 partner_status_flags;
} SherryIdleGameState;
typedef struct {
    u16 a[3];
} PartnerIdleAnimTable;
typedef struct {
    u8 pad0[0x1A8];
    s16 water_y;
    u8 pad1AA[0x36];
    s32 vel_x;
    u8 pad1E4[4];
    u32 anim_state;
    u8 pad1EC[1];
    s8 injury_level;
    u8 pad1EE[0x19];
    s8 idle_loop_done;
    u8 pad208[0x14];
    s32 main_anim_chunk;
    s32 main_anim_delta;
    u8 pad224[0x38];
    u8 shadow_flags;
    u8 pad25D[1];
    s16 floor_y;
    u8 pad260[0x58];
    u16 ai_flags;
    u16 dist_to_player;
} SherryCrouchActor;
typedef struct {
    u8 pad0[6];
    u8 phase;
    u8 pad07[0x1E1];
    u8 anim_id;
} SherryCrouchPhaseView;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} SherryCrouchGameState;
typedef struct {
    u8 pad0[4];
    u32 state;
    u8 pad08[0x20];
    s32 x;
    s32 y;
    s32 z;
    u8 pad34[0x66 - 0x34];
    u16 yaw;
    u8 pad68[0x1AC - 0x68];
    u32 bg_hit_flags;
    u8 pad1B0[0x1F4 - 0x1B0];
    s16 timer;
    u8 pad1F6[0x260 - 0x1F6];
    s16 target_x;
    s16 target_z;
    u8 pad264[0x2B8 - 0x264];
    u16 ai_flags;
    u16 dist_to_player;
    s16 evade_yaw;
    u16 pad2BE;
    s16 stuck_timer;
} SherryWalkActor;
typedef struct {
    u8 pad0[0x19A85];
    u8 player_sub_state;
} SherryWalkGameState;
typedef struct {
    u8 pad0[4];
    u32 state;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    u16 yaw;
    u8 pad68[0x144];
    u32 bg_hit_flags;
    u8 pad1B0[0x44];
    s16 timer;
    u8 pad1F6[0x6A];
    s16 target_x;
    s16 target_z;
    u8 pad264[0x54];
    u16 ai_flags;
    u16 dist_to_player;
    s16 evade_yaw;
    u8 pad2BE[2];
    s16 stuck_timer;
} SherryRunActor;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} SherryTargetPos;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } state;
    u8 pad8[0x1D8];
    s32 vel_x;
    u8 pad1E4[4];
    s32 anim_state;
} SherryAltCrouchActor;
typedef struct {
    u8 pad[0x19AE6];
    s16 player_yaw;
} SherryYawGameState;
typedef struct {
    u8 pad[0x28];
    s32 pos_x;
} SherryEvadeTarget;
typedef struct {
    s32 flags;
    union {
        s32 state;
        struct {
            u8 pad[2];
            u8 phase;
            u8 step;
        } b;
    } u04;
    u8 pad1[0x30 - 8];
    s32 pos_z;
    u8 pad2[0x1AC - 0x34];
    s32 bg_hit_flags;
    u8 pad3[0x1F4 - 0x1B0];
    s16 timer;
    u8 pad4[0x260 - 0x1F6];
    s16 target_x;
    s16 target_z;
    u8 pad5[0x2BA - 0x264];
    u16 dist_to_player;
} SherryEvadeActor;
typedef struct {
    u32 flags;
    union {
        s32 word;
        struct {
            s16 state_hi;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad8[0x1D8];
    s32 vel_x;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[0x70];
    u8 shadow_flags;
    u8 pad25D[0x12];
    u8 damage_cnt;
} PartnerStaggerActor;
typedef struct {
    u32 flags;
    union {
        s32 w;
        u8 b[4];
    } state;
    u8 pad8[0x1D8];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    union {
        s32 w;
        u8 b[4];
    } anim_state;
    u8 pad1EC[0x70];
    u8 shadow_flags;
    u8 pad25D[0x12];
    u8 damage_cnt;
} PartnerKnockbackActor;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } state;
    u8 pad8[0x1D8];
    s32 vel_xy;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 w;
        u8 b[4];
    } anim_state;
    u8 pad1EC[0x70];
    s8 shadow_flags;
    u8 pad25D[0x12];
    u8 damage_cnt;
} PartnerDeathActor;
typedef struct {
    u8 pad[0x19A3C];
    s32 player_flags;
} PartnerDeathGameState;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
} PartnerOffsetRefActor;
typedef struct {
    u8 pad0[0x18288];
    PartnerOffsetRefActor *active_partner_ref;
    u8 pad1828C[0x181E];
    s16 player_pos_x_lo;
    u8 pad19AAC[6];
    s16 player_pos_z_lo;
    u8 pad19AB4[0x32];
    s16 player_yaw;
} PartnerOffsetGameState;
typedef struct {
    u8 pad0[0x4C];
    s32 world_x;
    u8 pad50[0x128];
} PartnerScanPart;
typedef struct {
    u32 flags;          /* 0x000 */
    u8 pad04[0x24];
    s32 x;              /* 0x028 */
    s32 y;              /* 0x02C */
    s32 z;              /* 0x030 */
    u8 pad34[0x176];
    u16 form_flags;           /* 0x1AA */
    u8 pad1AC[0x46];
    s16 life;           /* 0x1F2 */
    u8 pad1F4[0x40];
    PartnerScanPart *parts;      /* 0x234 */
    u8 pad238[0x25];
    u8 aim_part_idx;            /* 0x25D */
    u8 pad25E[0x32];
    u32 dist_to_partner;           /* 0x290 */
    s16 angle_to_partner;           /* 0x294 */
} PartnerScanActor;
typedef struct {
    u8 pad0[0x1828C];
    PartnerScanActor **enemy_list_end;
    u8 pad18290[0x17E6];
    u8 active_enemy_cnt;
} PartnerScanGameState;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    u8 pad2c[4];
    s32 pos_z;
} PartnerThreatEnemy;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    u8 pad2c[4];
    s32 pos_z;
} PartnerFrontEnemy;
typedef struct {
    u8 pad0[0x19CD0];
    s32 grabber_work;
} PartnerAltEnemyGameState;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } state;
    u8 pad8[0x1EA];
    s16 life;
    u8 pad1F4[0x7B];
    u8 damage_cnt;
} PartnerDamageActor;
typedef struct {
    u8 pad0[0x19D3C];
    PartnerDamageActor *partner_actor;
    u8 pad19D40[0x7C20];
    u16 partner_saved_hp;
} PartnerDamageGameState;

extern s32 g_room_flags;
extern u16 k_omodel_em_climb_dist_table[];
extern u16 k_omodel_em_drop_dist_table[];
extern u8 g_partner_ai_tactic_eval_timer;
extern void (*k_sherryai_tactic_dispatch_table[])(SherryTacticActor *, s32, s32);
extern u8 k_sherryai_tactic_flags_table[];
typedef void (*PartnerAiStateFn)(void *, s32, s32);

extern PartnerAiStateFn k_sherryai_act_no_enemy_table[];
extern PartnerAiStateFn k_sherryai_act_one_near_front_table[];
extern PartnerAiStateFn k_sherryai_act_one_far_pl_front_table[];
extern PartnerAiStateFn k_sherryai_act_one_near_back_table[];
extern PartnerAiStateFn k_sherryai_act_one_far_pl_back_table[];
extern PartnerAiStateFn k_sherryai_act_multi_near_front_table[];
extern PartnerAiStateFn k_sherryai_act_multi_far_pl_front_table[];
extern PartnerAiStateFn k_sherryai_act_multi_near_back_table[];
extern PartnerAiStateFn k_sherryai_act_multi_far_pl_back_table[];
extern PartnerAiStateFn k_sherryai_act_multi_near_both_table[];
extern PartnerAiStateFn k_sherryai_act_multi_far_pl_both_table[];
extern PartnerIdleAnimTable k_partner_idle_anim_ids;
extern s32 g_player_actor;
extern PartnerScanActor *g_enemy_ptr_list[];
extern u16 g_partner_ai_nearest_angles[3];

extern void actor_apply_local_vel_yz(PartnerStairActor *, s32, s32);
extern void actor_extract_anim_root_delta(PartnerStairActor *, s32, s32, s32);
extern void bitflag_set(void *, s32, s8);
extern void sca_check_actor_collision(void *, s32, s32, s32);
extern s16 sca_query_floor_ceil_y(void *, s32, s32, s32);
extern u8 actor_is_target_in_front(SherryWalkActor *, void *);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern void skin_update_and_draw_torso();
extern u32 gte_sqrt_u32(s32);
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
extern s32 sca_raycast_los(s32 *, s32 *, s32, s32);
extern void re2_memset(void *, s32, s32);
extern s32 actor_same_facing_hemi(s32, PartnerDamageActor *);
void sherryai_anim_idle_or_crouch(SherryCrouchActor *actor, s32 anim_chunk, s32 anim_delta);
void partner_ai_scan_nearest_enemies(PartnerScanActor *actor);
s32 partner_ai_classify_threat_state(s32 *actor, u32 threat_dist);

extern PartnerAiStateFn k_partner_ai_anim_state_table[];
extern u8 g_game_state[];
extern u16 g_partner_ai_nearest_dists[3];
extern void *g_partner_ai_nearest_enemies[3];

extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern s32 actor_calc_turn_step_yaw(void *, s16, s32);
extern u32 actor_rand_u8(void);
extern s32 actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_turn_toward_yaw(void *, s16, s32);
extern void col_em_check_climb_drop(void *);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_play_footstep_sfx(s32, s32, void *);
extern void sndmgr_queue_actor_sfx(s32, void *);

void partner_ai_anim_crouch_cycle(SherryAltCrouchActor *actor, s32 anim_chunk, s32 anim_delta) {

    switch (actor->state.b[2]) {
    case PARTNER_CROUCH_INIT:
        actor->anim_state = 0x06000700;
        actor->state.b[2] = 1;
        actor->vel_x = 0;
    case PARTNER_CROUCH_DOWN_ANIM:
        actor->state.b[2] += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
        break;
    case PARTNER_CROUCH_HOLD:
        actor->state.b[2] = 4;
        break;
    case PARTNER_CROUCH_STAND_INIT:
        actor->anim_state = 0x06000700;
        actor->state.b[2] = 5;
    case PARTNER_CROUCH_STAND_ANIM:
        actor->state.b[2] += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x10200);
        break;
    case PARTNER_CROUCH_DONE:
        actor->state.w = 0x01000000;
        break;
    }
}

void partner_ai_noop_a(void) {

}

void partner_ai_climb_stairs(PartnerStairActor *actor) {

    u8 tbl[2] = { 0, 3 };
    s32 v1;
    s32 a0;
    s32 a1;
    s32 t;

    switch (actor->phase) {
    case PARTNER_STAIR_INIT:
        actor->anim_state = 0x700;
        actor->phase = 1;
        actor->damage_cnt |= 0x80;
    case PARTNER_STAIR_ALIGN_YAW:
        actor_turn_toward_yaw(actor, actor->timer, 0x50);
        if (actor_calc_turn_step_yaw(actor, actor->timer, 0x28) == 0) {
            actor->phase = 2;
            actor_turn_toward_yaw(actor, actor->timer, 0x50);
        }
        skelanim_step_euler_keyframe(actor, actor->main_anim_chunk, actor->main_anim_delta, 0x200);
        break;
    case PARTNER_STAIR_ENTER_INIT:
        {
            s32 tmp;
            t = tbl[actor->stair_dir];
            tmp = actor->floor_no;
            a0 = actor->u1F6.b.step_cnt_lo;
            a1 = tmp + a0;
            actor->phase = 3;
            actor->floor_no = a1;
            actor->anim_state = (t << 24) + 0x300;
            if (actor->stair_dir != 0) {
                s32 v;
                do { do { v = a0; } while (0); } while (0);
                if (((u32)a0 << 1) & 1U) { v = 0; }
                actor->floor_no = a1 - (v << 1);
                if (((u32)actor << 1) & 1U) { tmp = actor->flags; actor->anim_state = tmp; }
            }
        }
    case PARTNER_STAIR_ENTER_ANIM:
        actor_extract_anim_root_delta(actor, actor->sub_anim_chunk, actor->sub_anim_delta, 0);
        if (skelanim_step_euler_keyframe(actor, actor->sub_anim_chunk, actor->sub_anim_delta, 0x400) != 0) {
            actor->phase = 4;
            actor->anim_state = (tbl[actor->stair_dir] + 1) << 24;
            if (--actor->u1F6.step_cnt == 0) {
                actor->phase = 5;
                actor->anim_state = (tbl[actor->stair_dir] + 2) << 24;
            }
        }
        actor_apply_local_vel_yz(actor, 0, 0);
        break;
    case PARTNER_STAIR_CLIMB_LOOP:
        actor_extract_anim_root_delta(actor, actor->sub_anim_chunk, actor->sub_anim_delta, 0);
        if (skelanim_step_euler_keyframe(actor, actor->sub_anim_chunk, actor->sub_anim_delta, 0x200) != 0) {
            if (--actor->u1F6.step_cnt == 0) {
                actor->phase = 5;
                actor->anim_state = (tbl[actor->stair_dir] + 2) << 24;
            }
        }
        actor_apply_local_vel_yz(actor, 0, 0);
        break;
    case PARTNER_STAIR_EXIT_ANIM:
        actor_extract_anim_root_delta(actor, actor->sub_anim_chunk, actor->sub_anim_delta, 0);
        if (skelanim_step_euler_keyframe(actor, actor->sub_anim_chunk, actor->sub_anim_delta, 0x200) != 0) {
            actor->flags &= ~8;
            actor->damage_cnt &= 0x7F;
            bitflag_set(&g_room_flags, actor->stair_flag_id, -9 | (s32)(((u32)actor << 1) & 1U));
            actor->sub_state = 6;
            actor->phase = 0;
        }
        actor_apply_local_vel_yz(actor, 0, 0);
        break;
    }
    v1 = *actor->anim_ctrl_ptr;
    if (v1 & 0x4000) {
        sndmgr_play_footstep_sfx(1, (((u32)(v1 & 0x2000) >> 13) * 3) + 4, actor);
        ((PartnerStairGameState *)g_game_state)->player_action_flags |= 4;
    }
}

void partner_ai_noop_b(void) {

}

void partner_ai_climb_up_ledge(PartnerClimbActor *actor) {

    u32 tmp;

    switch (actor->step) {
        case PARTNER_CLIMB_INIT:
            actor->step = 1;
            actor->anim_state.b.b0 = 6;
            if (actor->phase & 2) {
                actor->anim_state.b.b0 = 7;
            }
            actor->anim_state.b.b2 = 7;
            actor->anim_state.b.b1 = 0;
            actor->anim_state.w = 0x700;
            actor->vel_x = 50;
            actor->yaw = actor->climb_yaw;
            actor->flags |= 4;
        case PARTNER_CLIMB_ALIGN_YAW:
            skelanim_step_euler_keyframe(actor, actor->main_anim_chunk, actor->main_anim_delta, 0x200);
            if (actor->yaw & 0x200) {
                actor->yaw += (actor->yaw >> 2) & 0xFF;
            } else {
                actor->yaw -= (actor->yaw >> 2) & 0xFF;
            }
            if (!(actor->yaw & 0x3E0)) {
                actor->yaw &= 0xFF00;
                actor->step = 2;
                if (actor->phase & 2) {
                    actor->step = 0;
                    actor->sub_state++;
                }
            }
            return;
        case PARTNER_CLIMB_START_ANIM:
            actor->step = 3;
            actor->anim_state.b.b0 = 6;
            actor->anim_state.b.b2 = 3;
        case PARTNER_CLIMB_STEP_ANIM:
            if (actor->anim_state.b.b1 == 0x11) {
                actor->damage_cnt |= 0x80;
            }
            if (actor->char_id == 0x45 || actor->char_id == 0x4F) {
                if (actor->anim_state.b.b1 == 0x63) {
                    actor->anim_state.b.b2 = 0;
                    if (actor->char_id < 0x10) {
                        actor->vel_x = k_omodel_em_climb_dist_table[actor->char_id + 0x10];
                    } else {
                        actor->vel_x = k_omodel_em_climb_dist_table[actor->char_id - 0x40];
                    }
                    actor_apply_local_vel_xz(actor, 0);
                    actor->y -= 0x708;
                    actor->floor_y -= 0x708;
                    actor->floor_no++;
                    actor->prev_x = actor->col_x = actor->x;
                    actor->prev_z = actor->col_z = actor->z;
                    actor->prev_y = actor->y;
                }
                if (actor->anim_state.b.b1 == 0x77) {
                    actor->damage_cnt &= 0x7F;
                    actor->flags &= ~4;
                }
            } else {
                if (actor->anim_state.b.b1 == 0x1D) {
                    if (actor->char_id < 0x10) {
                        actor->vel_x = k_omodel_em_climb_dist_table[actor->char_id + 0x10];
                    } else {
                        actor->vel_x = k_omodel_em_climb_dist_table[actor->char_id - 0x40];
                    }
                    actor_apply_local_vel_xz(actor, 0);
                    actor->y -= 0x708;
                    actor->floor_y -= 0x708;
                    actor->floor_no++;
                    actor->prev_x = actor->col_x = actor->x;
                    actor->prev_z = actor->col_z = actor->z;
                    actor->prev_y = actor->y;
                }
                if (actor->anim_state.b.b1 == 0x31) {
                    actor->damage_cnt &= 0x7F;
                    actor->flags &= ~4;
                }
            }
            actor->step += skelanim_step_euler_keyframe(actor, actor->sub_anim_chunk, actor->sub_anim_delta, 0x400);
            break;
        case PARTNER_CLIMB_DONE:
            if (!(((PartnerClimbGameState *)g_game_state)->sys_flags_a & 0x10000000) || (actor != ((PartnerClimbGameState *)g_game_state)->partner_actor)) {
                if (actor->sub_state == 0x16) {
                    actor->sub_state = 4;
                } else {
                    actor->sub_state = 5;
                }
                actor->phase = 0;
                actor->step = 0;
                return;
            }
            actor->sub_state = 0;
            actor->phase = 0;
            actor->step = 0;
            return;
    }

    tmp = *actor->anim_ctrl_ptr;
    if (tmp & 0x4000) {
        sndmgr_play_footstep_sfx(1, (((tmp & 0x2000) >> 13) * 3) + 4, actor);
        ((PartnerClimbGameState *)g_game_state)->player_action_flags |= 4;
    }
}

void partner_ai_noop_c(void) {

}

void partner_ai_drop_down_ledge(PartnerDropActor *actor) {

    s32 y;
    switch (actor->step) {
    case PARTNER_DROP_INIT:
        actor->step = 1;
        actor->anim_id = 7;
        actor->anim_flags = 7;
        actor->anim_frame = 0;
        actor->flags |= 4;
    case PARTNER_DROP_EDGE_ANIM:
        skelanim_step_euler_keyframe(actor, actor->sub_anim_chunk, actor->sub_anim_delta, 0x200);
        if (actor->char_id == 0x45 || actor->char_id == 0x4F) {
            if (actor->anim_frame == 0x1D) {
                actor->step = 2;
            }
        } else {
            if (actor->anim_frame == 0xE) {
                actor->step = 2;
            }
        }
        break;
    case PARTNER_DROP_LAUNCH:
        actor->step = 3;
        actor->anim_id = 8;
        actor->anim_frame = 0;
        actor->anim_flags = 0;
        actor->timer = 0;
        actor->damage_cnt |= 0x80;
        if (actor->char_id < 0x10) {
            actor->vel_x = k_omodel_em_drop_dist_table[actor->char_id + 0x10];
        } else {
            actor->vel_x = k_omodel_em_drop_dist_table[actor->char_id - 0x40];
        }
        actor->vel_z = 0;
        actor_apply_local_vel_xz(actor, 0);
        {
            s32 y = actor->pos.w.y;
            u16 x_lo, z_lo, y_lo;
            actor->timer = 5;
            x_lo = actor->pos.h.x_lo;
            z_lo = actor->pos.h.z_lo;
            actor->pos.w.y = y + 0x226;
            actor->floor_no--;
            y_lo = actor->pos.h.y_lo;
            actor->col_x = x_lo;
            actor->prev_x = x_lo;
            actor->col_z = z_lo;
            actor->prev_z = z_lo;
            actor->prev_y = y_lo;
        }
    case PARTNER_DROP_FALLING:
        actor->pos.w.y += actor->timer++ * 0x1E;
        actor->floor_y = sca_query_floor_ceil_y(&actor->pos, 0x190, 0x8000, 1);
        {
            u16 x = actor->pos.h.x_lo;
            u16 z = actor->pos.h.z_lo;
            u16 y = actor->pos.h.y_lo;
            actor->col_x = x;
            actor->prev_x = x;
            actor->col_z = z;
            actor->prev_z = z;
            actor->prev_y = y;
        }
        actor->floor_no = actor->pos.w.y / -1800;
        sca_check_actor_collision(&actor->pos, 0x190, 1 << (actor->pos.w.y / -1800), 0x8000);
        skelanim_step_euler_keyframe(actor, actor->sub_anim_chunk, actor->sub_anim_delta, 0x200);
        if (actor->floor_y - 0x12C < actor->pos.w.y) {
            actor->step = 4;
        }
        break;
    case PARTNER_DROP_LAND_INIT:
        actor->step = 5;
        actor->anim_id = 9;
        if ((actor->phase & 0xC) >= 5) {
            actor->anim_id = 7;
        }
        {
            s32 f;
            y = actor->floor_y;
            f = actor->damage_cnt;
            actor->anim_frame = 4;
            actor->anim_flags = 7;
            f &= 0x7F;
            actor->damage_cnt = f;
            actor->pos.w.y = y;
            actor->flags &= ~4;
            sndmgr_play_footstep_sfx(1, 4, actor);
        }
        ((PartnerDropGameState *)g_game_state)->player_action_flags |= 4;
    case PARTNER_DROP_LAND_ANIM:
        actor->floor_no = actor->pos.w.y / -1800;
        actor->step += skelanim_step_euler_keyframe(actor, actor->sub_anim_chunk, actor->sub_anim_delta, 0x200);
        break;
    case PARTNER_DROP_DONE:
        if (!(((PartnerDropGameState *)g_game_state)->sys_flags_a & 0x10000000) || (actor != ((PartnerDropGameState *)g_game_state)->partner_actor)) {
            if (actor->sub_state == 0x17) {
                actor->sub_state = 4;
            } else {
                actor->sub_state = 5;
            }
            actor->phase = 0;
            actor->step = 0;
            return;
        }
        actor->sub_state = 0;
        actor->phase = 0;
        actor->step = 0;
        if (((u32)actor << 1) & 1U) { y = actor->flags; actor->flags = y; }
        break;
    }
}

void partner_ai_noop_d(void) {

}

void partner_ai_noop_e(void) {

}

void partner_ai_align_player_yaw(PartnerAlignActor *actor) {

    if (actor_calc_turn_step_yaw(actor, ((PartnerAlignGameState *)g_game_state)->player_yaw, 0x50) == 0) {
        actor->state = 0x01000000;
    } else {
        actor_turn_toward_yaw(actor, ((PartnerAlignGameState *)g_game_state)->player_yaw, 0xA0);
    }
}

void partner_ai_align_opposite_yaw(PartnerOppAlignActor *actor) {

    if (actor_calc_turn_step_yaw(actor, (s16)(((PartnerOppAlignGameState *)g_game_state)->player_yaw + 0x800), 0x50) == 0) {
        actor->state = 0x01000000;
    } else {
        actor_turn_toward_yaw(actor, (s16)(((PartnerOppAlignGameState *)g_game_state)->player_yaw + 0x800), 0xA0);
    }
}

void partner_ai_noop_f(void) {

}

void partner_ai_backstep_evade(PartnerEvadeActor *actor) {


    PartnerEnemyPosX *p = g_partner_ai_nearest_enemies[0];
    u32 d = g_partner_ai_nearest_dists[0];

    if (actor->state.b.phase == 0) {
        actor->timer = 60;
    }
    if (actor->timer != 0) {
        actor->timer--;
    }
    if (actor->dist_to_player < 200) {
        actor->state.w = 0x010B0000;
        return;
    }
    if (actor->timer < 30 && actor->dist_to_player > 1000) {
        actor->state.w = 0x010D0000;
        return;
    }
    if (actor->dist_to_player > 700 && ((PartnerEvadeGameState *)g_game_state)->player_vel_x > 100) {
        actor->state.w = 0x010D0000;
    }
    if (actor->timer == 0) {
        actor->state.w = 0x010D0000;
    }
    if (d < 1500 && !(actor->bg_hit_flags & 1)) {
        actor_turn_toward_xz(actor, p->pos_x, actor->pos_z, 0x30);
    } else {
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, -0x30);
    }
}

s32 partner_ai_backstep_retreat(PartnerEvadeActor *actor) {

    u16 dist;

    if (actor->state.b.phase == 0) {
        actor->timer = 0x3C;
    }
    if (actor->timer != 0) {
        actor->timer = (s16)((u16)actor->timer - 1);
    }
    dist = actor->dist_to_player;
    if (dist < 0xC8U) {
        actor->state.w = 0x010B0000;
        return 0x010B0000;
    }
    if ((actor->timer < 0x1E) && (dist >= 0x3E9U)) {
        actor->state.w = 0x010D0000;
        return 0x010D0000;
    }
    if ((actor->dist_to_player >= 0x2BDU) && (((PartnerRetreatGameState *)g_game_state)->player_vel_x >= 0x65)) {
        actor->state.w = 0x010D0000;
    }
    if (actor->timer == 0) {
        actor->state.w = 0x010D0000;
    }
    return actor_turn_toward_xz(actor, actor->target_x, actor->target_z, -0x30);
}

void partner_ai_turn_to_goal(SherryIdleActor *actor) {

    if (actor_calc_turn_step_xz(actor, actor->goal_x, actor->goal_z, 0x50) == 0) {
        actor->state = 0x01010000;
        return;
    }
    actor_turn_toward_xz(actor, actor->goal_x, actor->goal_z, 0xA0);
}

void sherryai_eval_tactics_and_run(SherryTacticActor *actor, s32 anim_chunk, s32 anim_delta) {
    partner_ai_scan_nearest_enemies(actor);
    if (g_partner_ai_tactic_eval_timer == 0) {
        u8 prev = actor->tactic_flags.b.lo & 0xF;
        actor->tactic_flags.h &= 0xFF00;
        actor->tactic_flags.h |= partner_ai_classify_threat_state(actor, 0xBB8);
        actor->ai_flags &= 0x7FFF;
        if (prev != (actor->tactic_flags.h & 0xF)) {
            actor->ai_flags &= ~3;
            actor->ai_flags = (actor->ai_flags | k_sherryai_tactic_flags_table[actor->tactic_flags.h & 0xF]) | 0x8000;
        }
        g_partner_ai_tactic_eval_timer = 0xF;
    } else {
        g_partner_ai_tactic_eval_timer--;
    }
    k_sherryai_tactic_dispatch_table[actor->tactic_flags.h & 0xF](actor, anim_chunk, anim_delta);
}

void sherryai_tactic_no_enemy(SherryTacticDispatchActor *actor, s32 anim_chunk, s32 anim_delta) {

    k_sherryai_act_no_enemy_table[actor->sub_state](actor, anim_chunk, anim_delta);
    if (actor->sub_state == 0) {
        sherryai_anim_idle_or_crouch(actor, anim_chunk, anim_delta);
        return;
    }
    k_partner_ai_anim_state_table[actor->sub_state](actor, anim_chunk, anim_delta);
}

void sherryai_tactic_one_near_front(SherryTacticDispatchActor *actor, s32 anim_chunk, s32 anim_delta) {

    k_sherryai_act_one_near_front_table[actor->sub_state](actor, anim_chunk, anim_delta);
    if (actor->sub_state == 0) {
        sherryai_anim_idle_or_crouch(actor, anim_chunk, anim_delta);
        return;
    }
    k_partner_ai_anim_state_table[actor->sub_state](actor, anim_chunk, anim_delta);
}

void sherryai_tactic_one_far_pl_front(SherryTacticDispatchActor *actor, s32 anim_chunk, s32 anim_delta) {

    k_sherryai_act_one_far_pl_front_table[actor->sub_state](actor, anim_chunk, anim_delta);
    if (actor->sub_state == 0) {
        sherryai_anim_idle_or_crouch(actor, anim_chunk, anim_delta);
        return;
    }
    k_partner_ai_anim_state_table[actor->sub_state](actor, anim_chunk, anim_delta);
}

void sherryai_tactic_one_near_back(SherryTacticDispatchActor *actor, s32 anim_chunk, s32 anim_delta) {

    k_sherryai_act_one_near_back_table[actor->sub_state](actor, anim_chunk, anim_delta);
    if (actor->sub_state == 0) {
        sherryai_anim_idle_or_crouch(actor, anim_chunk, anim_delta);
        return;
    }
    k_partner_ai_anim_state_table[actor->sub_state](actor, anim_chunk, anim_delta);
}

void sherryai_tactic_one_far_pl_back(SherryTacticDispatchActor *actor, s32 anim_chunk, s32 anim_delta) {

    k_sherryai_act_one_far_pl_back_table[actor->sub_state](actor, anim_chunk, anim_delta);
    if (actor->sub_state == 0) {
        sherryai_anim_idle_or_crouch(actor, anim_chunk, anim_delta);
        return;
    }
    k_partner_ai_anim_state_table[actor->sub_state](actor, anim_chunk, anim_delta);
}

void sherryai_tactic_multi_near_front(SherryTacticDispatchActor *actor, s32 anim_chunk, s32 anim_delta) {

    k_sherryai_act_multi_near_front_table[actor->sub_state](actor, anim_chunk, anim_delta);
    if (actor->sub_state == 0) {
        sherryai_anim_idle_or_crouch(actor, anim_chunk, anim_delta);
        return;
    }
    k_partner_ai_anim_state_table[actor->sub_state](actor, anim_chunk, anim_delta);
}

void sherryai_tactic_multi_far_pl_front(SherryTacticDispatchActor *actor, s32 anim_chunk, s32 anim_delta) {

    k_sherryai_act_multi_far_pl_front_table[actor->sub_state](actor, anim_chunk, anim_delta);
    if (actor->sub_state == 0) {
        sherryai_anim_idle_or_crouch(actor, anim_chunk, anim_delta);
        return;
    }
    k_partner_ai_anim_state_table[actor->sub_state](actor, anim_chunk, anim_delta);
}

void sherryai_tactic_multi_near_back(SherryTacticDispatchActor *actor, s32 anim_chunk, s32 anim_delta) {

    k_sherryai_act_multi_near_back_table[actor->sub_state](actor, anim_chunk, anim_delta);
    if (actor->sub_state == 0) {
        sherryai_anim_idle_or_crouch(actor, anim_chunk, anim_delta);
        return;
    }
    k_partner_ai_anim_state_table[actor->sub_state](actor, anim_chunk, anim_delta);
}

void sherryai_tactic_multi_far_pl_back(SherryTacticDispatchActor *actor, s32 anim_chunk, s32 anim_delta) {

    k_sherryai_act_multi_far_pl_back_table[actor->sub_state](actor, anim_chunk, anim_delta);
    if (actor->sub_state == 0) {
        sherryai_anim_idle_or_crouch(actor, anim_chunk, anim_delta);
        return;
    }
    k_partner_ai_anim_state_table[actor->sub_state](actor, anim_chunk, anim_delta);
}

void sherryai_tactic_multi_near_both(SherryTacticDispatchActor *actor, s32 anim_chunk, s32 anim_delta) {

    k_sherryai_act_multi_near_both_table[actor->sub_state](actor, anim_chunk, anim_delta);
    if (actor->sub_state == 0) {
        sherryai_anim_idle_or_crouch(actor, anim_chunk, anim_delta);
        return;
    }
    k_partner_ai_anim_state_table[actor->sub_state](actor, anim_chunk, anim_delta);
}

void sherryai_tactic_multi_far_pl_both(SherryTacticDispatchActor *actor, s32 anim_chunk, s32 anim_delta) {

    k_sherryai_act_multi_far_pl_both_table[actor->sub_state](actor, anim_chunk, anim_delta);
    if (actor->sub_state == 0) {
        sherryai_anim_idle_or_crouch(actor, anim_chunk, anim_delta);
        return;
    }
    k_partner_ai_anim_state_table[actor->sub_state](actor, anim_chunk, anim_delta);
}

void sherryai_decide_idle_or_hide(SherryIdleActor *actor) {


    s32 g1 = (s32)g_partner_ai_nearest_enemies[0];
    u32 g2 = g_partner_ai_nearest_dists[0];
    s32 res;

    res = actor_calc_turn_step_xz(actor, actor->goal_x, actor->goal_z, 0x400);
    if (((SherryIdlePhaseView *)actor)->phase == 0) {
        s32 ratio;
        actor->injury_level = 0;
        ratio = (actor->life << 12) / actor->max_life;
        if (((SherryIdleGameState *)g_game_state)->partner_status_flags & 1) {
            actor->injury_level = 1;
        }
        if (ratio < 2000) {
            actor->injury_level = 1;
        }
        if (ratio < 800) {
            actor->injury_level = 2;
        }
    }
    if (actor->ai_flags & 0x2000) {
        if (g1 != 0 && g2 < 6000) {
            actor->state = 0x01010000;
        }
        if (actor->dist_to_player < 3000) {
            if (((SherryIdlePhaseView *)actor)->phase == 5) {
                ((SherryIdlePhaseView *)actor)->phase = 6;
            }
            if (((SherryIdlePhaseView *)actor)->phase == 1) {
                ((SherryIdlePhaseView *)actor)->phase = 0;
                actor->ai_flags &= ~0x2000;
            }
        }
        return;
    }
    if (actor->dist_to_player < 8000) {
        if (actor->dist_to_player > 1500) {
            {
                u32 cmd = 0x01010000;
                if (res != 0) {
                    cmd = 0x010C0000;
                }
                actor->state = cmd;
            }
            return;
        }
        if (actor->dist_to_player > 2000) {
            {
                u32 cmd = 0x01020000;
                if (res != 0) {
                    cmd = 0x010D0000;
                }
                actor->state = cmd;
            }
            return;
        }
    } else {
        actor->ai_flags |= 0x2000;
        actor->timer = 0;
        actor->ai_flags &= ~0x1000;
    }
    if (actor->dist_to_player < 200 && ((SherryIdlePhaseView *)actor)->phase < 2) {
        actor->state = 0x01000200;
    }
    if (actor->dist_to_player > 400 && ((SherryIdlePhaseView *)actor)->phase >= 2) {
        actor->state = 0x01000000;
    }
}

void sherryai_anim_idle_or_crouch(SherryCrouchActor *actor, s32 anim_chunk, s32 anim_delta) {

    PartnerIdleAnimTable tbl;

    tbl = k_partner_idle_anim_ids;
    switch (((SherryCrouchPhaseView *)actor)->phase) {
    case SHERRY_IDLE_INIT:
        actor->anim_state = ((u32)tbl.a[actor->injury_level] << 24) + 0x700;
        ((SherryCrouchPhaseView *)actor)->phase = 1;
        actor->shadow_flags &= 0xED;
        if (actor->ai_flags & 0x2000) {
            actor->anim_state = 0x06000700;
            ((SherryCrouchPhaseView *)actor)->phase = 4;
            actor->vel_x = 0;
            actor->shadow_flags |= 0x12;
            if (actor->water_y != 0 && actor->water_y < actor->floor_y - 500) {
                actor->anim_state = ((u32)tbl.a[actor->injury_level] << 24) + 0x700;
                ((SherryCrouchPhaseView *)actor)->phase = 1;
            }
            break;
        }
    case SHERRY_IDLE_STAND_LOOP:
        skelanim_step_euler_keyframe(actor, actor->main_anim_chunk, actor->main_anim_delta, 0x200);
        break;
    case SHERRY_IDLE_TURN_INIT:
        {
            s16 r = actor_calc_turn_step_xz(actor, ((SherryCrouchGameState *)g_game_state)->player_pos_x, ((SherryCrouchGameState *)g_game_state)->player_pos_z, 1);
            actor->anim_state = 0x09000700;
            if (r < 0) {
                actor->anim_state = 0x0B000700;
            }
        }
        ((SherryCrouchPhaseView *)actor)->phase = 3;
        actor->idle_loop_done = 0;
    case SHERRY_IDLE_TURN_ANIM:
        if (skelanim_step_euler_keyframe(actor, actor->main_anim_chunk, actor->main_anim_delta, 0x200) != 0) {
            if (actor->idle_loop_done == 0) {
                actor->idle_loop_done = 1;
                ((SherryCrouchPhaseView *)actor)->anim_id++;
            }
        }
        break;
    case SHERRY_IDLE_CROUCH_DOWN:
        ((SherryCrouchPhaseView *)actor)->phase += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
        break;
    case SHERRY_IDLE_CROUCH_HOLD:
        actor->shadow_flags &= 0xED;
        if (actor->dist_to_player > 6000) {
            actor->shadow_flags |= 0x12;
        }
        actor->anim_state = 0x06000700;
        break;
    case SHERRY_IDLE_CROUCH_STAND:
        ((SherryCrouchPhaseView *)actor)->phase += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x10200);
        break;
    case SHERRY_IDLE_CROUCH_DONE:
        ((SherryCrouchPhaseView *)actor)->phase = 0;
        actor->ai_flags &= ~0x2000;
        break;
    }
}

static __inline__ void split_cse2(SherryWalkActor *actor, s32 flag) {
    s32 a = (flag != 0 && actor != NULL) ? 1 : 0;
    s32 b = (a != 0 && actor != NULL) ? 1 : 0;
    if (b) {
        actor->timer = 1;
    }
}

void sherryai_decide_walk_or_flee(SherryWalkActor *actor) {


    SherryWalkActor *target = g_partner_ai_nearest_enemies[0];
    u32 dist = g_partner_ai_nearest_dists[0];
    u16 v;

    if ((actor->bg_hit_flags & 1) && !(actor->ai_flags & 0x1000)) {
        if (++actor->stuck_timer >= 61) {
            s32 r;
            actor->ai_flags |= 0x1000;
            r = ((((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 1) << 8) - 0x880;
            actor->stuck_timer = 15;
            actor->evade_yaw = actor->yaw - r;
            if (target != NULL && dist < 3000) {
                actor->evade_yaw = actor_atan2_xz((s16)actor->x, (s16)actor->z, (s16)target->x, (s16)target->z);
                actor->stuck_timer = 30;
            }
            actor->state = 0x01020000;
            return;
        }
    }
    if (!(actor->bg_hit_flags & 1) && !(actor->ai_flags & 0x1000)) {
        actor->stuck_timer = 0;
    }
    if (actor->ai_flags & 0x2000) {
        if (target != NULL) {
            if (dist < 5000) {
                actor->state = 0x01020000;
                return;
            }
            if (dist > 7000) {
                actor->state = 0x01000000;
                return;
            }
            actor_turn_toward_xz(actor, target->x, target->z, -40);
        }
        if (actor->dist_to_player < 4000) {
            actor->ai_flags &= ~0x2000;
        }
        return;
    }
    v = actor->dist_to_player;
    if (v > 8000) {
        actor->timer = 0;
        actor->ai_flags |= 0x2000;
        split_cse2(actor, 0);
        {
            u32 c04;
            v = actor->ai_flags;
            do { c04 = 0x01000000; } while (0);
            do { v &= ~0x1000; } while (0);
            actor->state = c04;
            actor->ai_flags = v;
        }
        return;
    }
    if (v < 150) {
        actor->state = 0x010B0000;
        return;
    }
    if (v > 2000) {
        actor->state = 0x01020000;
        return;
    }
    if (v < 2000 && ((SherryWalkGameState *)g_game_state)->player_sub_state == 2 && actor_is_target_in_front(actor, &g_player_actor) == 0) {
        actor->state = 0x01030000;
        return;
    }
    if (target != NULL && dist < 1500 && actor_calc_turn_step_xz(actor, target->x, target->z, 1200) == 0 && !(actor->bg_hit_flags & 1)) {
        actor_turn_toward_xz(actor, target->x, target->z, -40);
    } else {
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 40);
    }
    col_em_check_climb_drop(actor);
}

void sherryai_decide_run_or_flee(SherryRunActor *actor) {


    SherryTargetPos *tgt;
    u32 dist;
    u8 r;
    s32 ang;
    u16 fl;
    u32 res;

    tgt = g_partner_ai_nearest_enemies[0];
    dist = g_partner_ai_nearest_dists[0];
    if ((actor->bg_hit_flags & 1) && !(actor->ai_flags & 0x1000)) {
        actor->stuck_timer++;
        if (actor->stuck_timer >= 0x3D) {
            actor->ai_flags |= 0x1000;
            r = actor_rand_u8();
            ang = ((((s32)r >> (actor_rand_u8() & 3)) & 1) << 8) - 0x880;
            actor->stuck_timer = 0xF;
            actor->evade_yaw = actor->yaw - ang;
            if (tgt != NULL && dist < 0xBB8) {
                actor->evade_yaw = actor_atan2_xz((s16)actor->pos_x, (s16)actor->pos_z, (s16)tgt->pos_x, (s16)tgt->pos_z);
                actor->stuck_timer = 0x1E;
            }
            actor->state = 0x01020000;
            return;
        }
    }
    if (!(actor->bg_hit_flags & 1) && !(actor->ai_flags & 0x1000)) {
        actor->stuck_timer = 0;
    }
    if ((actor->ai_flags & 0x1000) && actor->stuck_timer != 0) {
        actor_turn_toward_yaw(actor, actor->evade_yaw, 0x50);
        actor->stuck_timer--;
        if (actor->stuck_timer == 0) {
            actor->ai_flags &= ~0x1000;
        }
        return;
    }
    if (actor->ai_flags & 0x2000) {
        if (tgt != NULL) {
            if (dist >= 0x1B59) {
                actor->state = 0x01000000;
                return;
            }
            actor_turn_toward_xz(actor, tgt->pos_x, tgt->pos_z, -0x38);
        }
        if (actor->dist_to_player < 0xBB8) {
            actor->ai_flags &= ~0x2000;
        }
        return;
    }
    if (actor->dist_to_player >= 0x1F41) {
        actor->timer = 0;
        actor->ai_flags |= 0x2000;
        actor->state = 0x01000000;
        fl = actor->ai_flags;
        res = fl & 0xEFFF;
        actor->ai_flags = res;
        return;
    }
    if (actor->dist_to_player < 0x3E8) {
        actor->state = 0x01010000;
        return;
    }
    if (tgt != NULL && dist < 0x7D0 && actor_calc_turn_step_xz(actor, tgt->pos_x, tgt->pos_z, 0x400) == 0 && !(actor->bg_hit_flags & 1)) {
        actor_turn_toward_xz(actor, tgt->pos_x, tgt->pos_z, -0x48);
    } else {
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 0x48);
    }
    if (((u32)actor << 1) & 1U) {
        u32 t = actor->state;
        fl = actor->ai_flags;
        res = fl & 0xEFFF;
        actor->dist_to_player = res + t;
    }
    col_em_check_climb_drop(actor);
}

void sherryai_noop_g(void) {

}

void sherryai_anim_crouch_alt(SherryAltCrouchActor *actor) {

    s32 dummy1;
    s32 dummy2;

    switch (actor->state.b[2]) {
    case PARTNER_CROUCH_INIT:
        actor->anim_state = 0x06000700;
        actor->state.b[2] = 1;
        actor->vel_x = 0;
    case PARTNER_CROUCH_DOWN_ANIM:
        actor->state.b[2] += skelanim_step_euler_keyframe(actor, dummy1, dummy2, 0x200);
        break;
    case PARTNER_CROUCH_HOLD:
        actor->state.b[2] = 4;
        break;
    case PARTNER_CROUCH_STAND_INIT:
        actor->anim_state = 0x06000700;
        actor->state.b[2] = 5;
    case PARTNER_CROUCH_STAND_ANIM:
        actor->state.b[2] += skelanim_step_euler_keyframe(actor, dummy1, dummy2, 0x10200);
        break;
    case PARTNER_CROUCH_DONE:
        actor->state.w = 0x01000000;
        break;
    }
}

void sherryai_align_player_yaw(PartnerOppAlignActor *actor) {

    if (actor_calc_turn_step_yaw(actor, ((SherryYawGameState *)g_game_state)->player_yaw, 0x50) == 0) {
        actor->state = 0x01000000;
    } else {
        actor_turn_toward_yaw(actor, ((SherryYawGameState *)g_game_state)->player_yaw, 0xA0);
    }
}

void sherryai_backstep_evade(SherryEvadeActor *actor) {


    SherryEvadeTarget *other = g_partner_ai_nearest_enemies[0];
    u32 dist = g_partner_ai_nearest_dists[0];

    if (actor->u04.b.phase == 0) {
        actor->timer = 0x32;
    }
    if (actor->timer != 0) {
        actor->timer--;
    }
    if (actor->dist_to_player < 100) {
        actor->u04.state = 0x010B0000;
        return;
    }
    if (actor->timer < 30 && actor->dist_to_player > 1000) {
        actor->u04.state = 0x010D0000;
        return;
    }
    if (actor->timer == 0) {
        actor->u04.state = 0x010D0000;
    }
    if (dist < 1500 && !(actor->bg_hit_flags & 1)) {
        if (other != NULL) {
            actor_turn_toward_xz(actor, other->pos_x, actor->pos_z, 0x30);
        }
    } else {
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, -0x30);
    }
}

void partner_ai_damage_stagger(PartnerStaggerActor *actor, s32 anim_chunk, s32 anim_delta) {

    switch (actor->state.parts.sub_state) {
    case PARTNER_DMG_INIT:
        actor->anim_state = 0x05000300;
        actor->state.parts.sub_state = 1;
        actor->vel_x = 0;
        actor->vel_z = 0;
        actor->damage_cnt |= 0x80;
        actor->shadow_flags |= 0x12;
        sndmgr_queue_actor_sfx(0, actor);
        actor->flags &= ~4;
    case PARTNER_DMG_ANIM:
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x400);
        break;
    case PARTNER_DMG_DONE:
        actor->state.word = 0x01000000;
        actor->damage_cnt = 0;
        actor->shadow_flags &= ~0x12;
        break;
    }
}

void partner_ai_damage_knockback(PartnerKnockbackActor *actor, s32 anim_chunk, s32 anim_delta) {

    switch (actor->state.b[2]) {
    case PARTNER_DMG_INIT:
        actor->state.b[2] = 1;
        actor->vel_y = 0;
        actor->vel_z = 0;
        actor->anim_state.w = (((actor->state.b[1] & 1) + 3) << 24) + 0x300;
        actor->vel_x = ((actor->state.b[1] & 1) * 400) - 200;
        actor->damage_cnt |= 0x80;
        actor->shadow_flags |= 0x12;
        sndmgr_queue_actor_sfx((u8)(actor->state.b[2] - 1), actor);
        actor->flags &= ~4;
    case PARTNER_DMG_ANIM:
        if (actor->anim_state.b[2] != 0) {
            actor_apply_local_vel_xz(actor, 0);
        }
        actor->state.b[2] += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x400);
        break;
    case PARTNER_DMG_DONE:
        actor->state.w = 0x01000000;
        actor->damage_cnt = 0;
        actor->shadow_flags &= ~0x12;
        break;
    }
}

void partner_ai_death_sequence(PartnerDeathActor *actor, s32 anim_chunk, s32 anim_delta) {

    switch (actor->state.b[2]) {
    case PARTNER_DEATH_INIT:
        actor->anim_state.w = 0x02000700;
        actor->state.b[2] = 1;
        actor->vel_xy = 0;
        actor->vel_z = 0;
        actor->shadow_flags = 1;
        actor->damage_cnt |= 0x80;
        sndmgr_queue_actor_sfx(3, actor);
        ((PartnerDeathGameState *)g_game_state)->player_flags |= 0x04000000;
    case PARTNER_DEATH_FALL:
        actor->state.b[2] += skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
        break;
    case PARTNER_DEATH_DONE:
        actor->state.w = 0x07000000;
        break;
    }
    if (actor->anim_state.b[2] == 0) {
        actor_pin_foot_ik_anchor(actor, 0, 1);
    }
}

void partner_ai_pre_render_hook(void) {
    skin_update_and_draw_torso();
}

void partner_ai_post_render_noop(void) {

}

u32 partner_ai_pick_closer_offset(s16 radius, s32 yaw_ofs_a, s32 yaw_ofs_b, SVECTOR *out_pos) {

    MATRIX mtx;
    SVECTOR rot;
    SVECTOR in;
    SVECTOR out1;
    SVECTOR out2;
    s16 dx, dz;
    u32 d1, d2;

    rot.vz = 0;
    rot.vx = 0;
    rot.vy = ((PartnerOffsetGameState *)g_game_state)->player_yaw + yaw_ofs_a;
    gte_rot_matrix_yxz(&rot, &mtx);
    in.vx = radius;
    in.vz = 0;
    in.vy = 0;
    gte_apply_matrix_sv_asm(&mtx, &in, &out1);
    dx = ((PartnerOffsetGameState *)g_game_state)->active_partner_ref->pos_x_lo - (((PartnerOffsetGameState *)g_game_state)->player_pos_x_lo + out1.vx);
    dz = ((PartnerOffsetGameState *)g_game_state)->active_partner_ref->pos_z_lo - (((PartnerOffsetGameState *)g_game_state)->player_pos_z_lo + out1.vz);
    d1 = gte_sqrt_u32(dx * dx + dz * dz);

    rot.vy = ((PartnerOffsetGameState *)g_game_state)->player_yaw + yaw_ofs_b;
    gte_rot_matrix_yxz(&rot, &mtx);
    gte_apply_matrix_sv_asm(&mtx, &in, &out2);
    dx = ((PartnerOffsetGameState *)g_game_state)->active_partner_ref->pos_x_lo - (((PartnerOffsetGameState *)g_game_state)->player_pos_x_lo + out2.vx);
    dz = ((PartnerOffsetGameState *)g_game_state)->active_partner_ref->pos_z_lo - (((PartnerOffsetGameState *)g_game_state)->player_pos_z_lo + out2.vz);
    d2 = gte_sqrt_u32(dx * dx + dz * dz);

    out_pos->vx = ((PartnerOffsetGameState *)g_game_state)->player_pos_x_lo + out1.vx;
    out_pos->vz = ((PartnerOffsetGameState *)g_game_state)->player_pos_z_lo + out1.vz;
    if (d2 < d1) {
        out_pos->vx = ((PartnerOffsetGameState *)g_game_state)->player_pos_x_lo + out2.vx;
        d1 = d2;
        out_pos->vz = ((PartnerOffsetGameState *)g_game_state)->player_pos_z_lo + out2.vz;
    }
    return d1;
}

void partner_ai_scan_nearest_enemies(PartnerScanActor *actor) {


    PartnerScanActor *best[3];
    PartnerScanActor **pp;
    PartnerScanActor *obj;
    PartnerScanGameState *g = (PartnerScanGameState *)g_game_state;
    u32 d0 = 0x7FFFFFFF;
    u32 d1 = 0x7FFFFFFF;
    u32 d2 = 0x7FFFFFFF;
    s32 dx;
    s32 dz;
    u32 dist;

    re2_memset(best, 0, sizeof(best));
    g_partner_ai_nearest_enemies[0] = 0;
    g_partner_ai_nearest_enemies[1] = 0;
    g_partner_ai_nearest_enemies[2] = 0;

    if (g->active_enemy_cnt == 0) {
        return;
    }

    pp = g_enemy_ptr_list;
    do {
        obj = *pp;
        if (!(obj->flags & 1)) {
            pp++;
            continue;
        }
        if (obj->form_flags & 0xC000) { pp++; continue; }
        {
            dx = obj->x - actor->x;
            dz = obj->z - actor->z;
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            obj->dist_to_partner = dist;
            if (sca_raycast_los(&actor->parts[actor->aim_part_idx].world_x, &obj->parts[obj->aim_part_idx].world_x, 0x2080, 1) == 0 && obj->life >= 0) {
                if (dist < d0) {
                    d2 = d1;
                    d1 = d0;
                    pp++;
                    best[2] = best[1];
                    best[1] = best[0];
                    d0 = dist;
                    best[0] = obj;
                    continue;
                }
                if (dist < d1) {
                    d2 = d1;
                    pp++;
                    best[2] = best[1];
                    d1 = dist;
                    best[1] = obj;
                    continue;
                }
                if (dist < d2) {
                    pp++;
                    best[2] = obj;
                    d2 = dist;
                    continue;
                }
            }
        }
        pp++;
    } while (pp != g->enemy_list_end);

    g_partner_ai_nearest_dists[0] = d0;
    g_partner_ai_nearest_dists[1] = d1;
    g_partner_ai_nearest_dists[2] = d2;
    g_partner_ai_nearest_enemies[0] = best[0];
    g_partner_ai_nearest_enemies[1] = best[1];
    g_partner_ai_nearest_enemies[2] = best[2];

    if (best[0] != 0) {
        g_partner_ai_nearest_angles[0] = actor_atan2_xz(actor->x, actor->z, best[0]->x, best[0]->z);
        best[0]->dist_to_partner |= 0x40000000;
        best[0]->angle_to_partner = (g_partner_ai_nearest_angles[0] + 0x800) & 0xFFF;
    }
    if (best[1] != 0) {
        g_partner_ai_nearest_angles[1] = actor_atan2_xz(actor->x, actor->z, best[1]->x, best[1]->z);
        best[1]->dist_to_partner |= 0x80000000;
        best[1]->angle_to_partner = (g_partner_ai_nearest_angles[1] + 0x800) & 0xFFF;
    }
    if (best[2] != 0) {
        g_partner_ai_nearest_angles[2] = actor_atan2_xz(actor->x, actor->z, best[2]->x, best[2]->z);
        best[2]->dist_to_partner |= 0xC0000000;
        best[2]->angle_to_partner = (g_partner_ai_nearest_angles[2] + 0x800) & 0xFFF;
    }
}

s32 partner_ai_classify_threat_state(s32 *actor, u32 threat_dist) {


    u32 flags = 0;
    u32 count = 0;
    s32 i = 3;
    u32 hits;
    u32 idx;
    void *player = &g_player_actor;

    do {
        s32 next = i - 1;
        if (g_partner_ai_nearest_enemies[next] != NULL) {
            count++;
        }
        i = next;
    } while (i != 0);
    hits = 0;
    idx = 0;
    for (i = count - 1; i != -1; i--) {
        PartnerThreatEnemy *o = g_partner_ai_nearest_enemies[idx];
        if (g_partner_ai_nearest_dists[idx] < threat_dist) {
            if (actor_calc_turn_step_xz(actor, o->pos_x, o->pos_z, 0x400) == 0) {
                flags |= 0x10000;
            } else {
                flags |= 0x20000;
            }
            hits++;
        }
        if (actor_calc_turn_step_xz(player, o->pos_x, o->pos_z, 0x400) == 0) {
            flags |= 1;
        } else {
            flags |= 2;
        }
        idx++;
    }
    if (count == 0) {
        return 0;
    }
    if (flags & 0xFFFF0000) {
        if (hits >= 2U) {
            return (flags >> 15) + 3;
        }
        return (flags >> 15) - 1;
    }
    if (count >= 2U) {
        return flags * 2 + 4;
    }
    return flags * 2;
}

PartnerFrontEnemy *partner_ai_pick_best_front_enemy(void *actor) {


    u32 min0 = 0x7FFFFFFF;
    u32 min1 = 0x7FFFFFFF;
    PartnerFrontEnemy *best0 = NULL;
    PartnerFrontEnemy *best1 = NULL;
    s32 cnt;
    s32 idx = 0;

    for (cnt = 2; cnt != -1; cnt--) {
        PartnerFrontEnemy *o = g_partner_ai_nearest_enemies[idx];
        if (o == NULL) {
            break;
        }
        if (actor_calc_turn_step_xz(actor, o->pos_x, o->pos_z, 0x400) == 0) {
            if (g_partner_ai_nearest_dists[idx] < min0) {
                best0 = o;
            }
        } else {
            if (g_partner_ai_nearest_dists[idx] < min1) {
                best1 = o;
            }
        }
        idx++;
    }

    if (best0 != NULL) {
        return best0;
    }
    return best1;
}

s32 partner_ai_pick_alternate_enemy(s32 actor, s32 exclude_enemy) {

    s32 found_cur = 0;
    s32 other = 0;
    s32 i = 0;
    s32 cnt;

    for (cnt = 2; cnt != -1; cnt--) {
        s32 v = (s32)g_partner_ai_nearest_enemies[i];
        if (v == 0) {
            i++;
            continue;
        }
        if (((PartnerAltEnemyGameState *)g_game_state)->grabber_work == v) {
            i++;
            found_cur = 1;
            continue;
        }
        if (exclude_enemy != v) {
            other = v;
        }
        i++;
    }
    if (other != 0) {
        return other;
    }
    if (found_cur != 0) {
        return ((PartnerAltEnemyGameState *)g_game_state)->grabber_work;
    }
    return 0;
}

s32 partner_ai_apply_damage(s32 attacker, s32 damage, s32 dmg_flags) {

    PartnerDamageActor *p = ((PartnerDamageGameState *)g_game_state)->partner_actor;

    if (p->damage_cnt != 0) {
        return 0;
    }
    p->life -= damage;
    ((PartnerDamageGameState *)g_game_state)->partner_saved_hp -= damage;
    p->state.w = 0x02000000;
    if (dmg_flags & 2) {
        p->state.b[1] = 2;
    }
    p->state.b[1] += actor_same_facing_hemi(attacker, p);
    if (dmg_flags & 1) {
        if (p->life < 0) {
            p->life = 0;
            ((PartnerDamageGameState *)g_game_state)->partner_saved_hp = 0;
        }
        return 0;
    }
    if (dmg_flags == 0) {
        if (p->life < 0) {
            p->state.w = 0x03000000;
            return 2;
        }
        return 0;
    }
}
