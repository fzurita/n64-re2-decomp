/* Merged Pure-C TU: ovl01/game/ovl01_mod_095 (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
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
    u32 state;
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
extern void (*k_sherryai_act_no_enemy_table[])(void *, s32, s32);
extern s32 k_sherryai_act_one_near_front_table;
extern s32 k_sherryai_act_one_far_pl_front_table;
extern void (*k_sherryai_act_one_near_back_table[])(void *, s32, s32);
extern void (*k_sherryai_act_one_far_pl_back_table[])(void *, s32, s32);
extern s32 k_sherryai_act_multi_near_front_table;
extern s32 k_sherryai_act_multi_far_pl_front_table;
extern void (*k_sherryai_act_multi_near_back_table[])(void *, s32, s32);
extern void (*k_sherryai_act_multi_far_pl_back_table[])(void *, s32, s32);
extern s32 k_sherryai_act_multi_near_both_table;
extern s32 k_sherryai_act_multi_far_pl_both_table;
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
void sherryai_anim_idle_or_crouch(SherryCrouchActor *arg0, s32 arg1, s32 arg2);
void partner_ai_scan_nearest_enemies(PartnerScanActor *arg0);
s32 partner_ai_classify_threat_state(s32 *arg0, u32 arg1);

void partner_ai_anim_crouch_cycle(void *arg0, s32 arg1, s32 arg2) {
    extern u8 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case PARTNER_CROUCH_INIT:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x06000700;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E0) = 0;
    case PARTNER_CROUCH_DOWN_ANIM:
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case PARTNER_CROUCH_HOLD:
        *(u8 *)((s8 *)arg0 + 6) = 4;
        break;
    case PARTNER_CROUCH_STAND_INIT:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x06000700;
        *(u8 *)((s8 *)arg0 + 6) = 5;
    case PARTNER_CROUCH_STAND_ANIM:
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10200);
        break;
    case PARTNER_CROUCH_DONE:
        *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
        break;
    }
}

void partner_ai_noop_a(void) {

}

void partner_ai_climb_stairs(PartnerStairActor *arg0) {
    extern void actor_turn_toward_yaw(PartnerStairActor *, s32, s32);
    extern s32 actor_calc_turn_step_yaw(PartnerStairActor *, s32, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, PartnerStairActor *);
    extern s32 skelanim_step_euler_keyframe(PartnerStairActor *, s32, s32, s32);
    extern PartnerStairGameState g_game_state;

    u8 tbl[2] = { 0, 3 };
    s32 v1;
    s32 a0;
    s32 a1;
    s32 t;

    switch (arg0->phase) {
    case PARTNER_STAIR_INIT:
        arg0->anim_state = 0x700;
        arg0->phase = 1;
        arg0->damage_cnt |= 0x80;
    case PARTNER_STAIR_ALIGN_YAW:
        actor_turn_toward_yaw(arg0, arg0->timer, 0x50);
        if (actor_calc_turn_step_yaw(arg0, arg0->timer, 0x28) == 0) {
            arg0->phase = 2;
            actor_turn_toward_yaw(arg0, arg0->timer, 0x50);
        }
        skelanim_step_euler_keyframe(arg0, arg0->main_anim_chunk, arg0->main_anim_delta, 0x200);
        break;
    case PARTNER_STAIR_ENTER_INIT:
        {
            s32 tmp;
            t = tbl[arg0->stair_dir];
            tmp = arg0->floor_no;
            a0 = arg0->u1F6.b.step_cnt_lo;
            a1 = tmp + a0;
            arg0->phase = 3;
            arg0->floor_no = a1;
            arg0->anim_state = (t << 24) + 0x300;
            if (arg0->stair_dir != 0) {
                s32 v;
                do { do { v = a0; } while (0); } while (0);
                if (((u32)a0 << 1) & 1U) { v = 0; }
                arg0->floor_no = a1 - (v << 1);
                if (((u32)arg0 << 1) & 1U) { tmp = arg0->flags; arg0->anim_state = tmp; }
            }
        }
    case PARTNER_STAIR_ENTER_ANIM:
        actor_extract_anim_root_delta(arg0, arg0->sub_anim_chunk, arg0->sub_anim_delta, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->sub_anim_chunk, arg0->sub_anim_delta, 0x400) != 0) {
            arg0->phase = 4;
            arg0->anim_state = (tbl[arg0->stair_dir] + 1) << 24;
            if (--arg0->u1F6.step_cnt == 0) {
                arg0->phase = 5;
                arg0->anim_state = (tbl[arg0->stair_dir] + 2) << 24;
            }
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        break;
    case PARTNER_STAIR_CLIMB_LOOP:
        actor_extract_anim_root_delta(arg0, arg0->sub_anim_chunk, arg0->sub_anim_delta, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->sub_anim_chunk, arg0->sub_anim_delta, 0x200) != 0) {
            if (--arg0->u1F6.step_cnt == 0) {
                arg0->phase = 5;
                arg0->anim_state = (tbl[arg0->stair_dir] + 2) << 24;
            }
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        break;
    case PARTNER_STAIR_EXIT_ANIM:
        actor_extract_anim_root_delta(arg0, arg0->sub_anim_chunk, arg0->sub_anim_delta, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->sub_anim_chunk, arg0->sub_anim_delta, 0x200) != 0) {
            arg0->flags &= ~8;
            arg0->damage_cnt &= 0x7F;
            bitflag_set(&g_room_flags, arg0->stair_flag_id, -9 | (s32)(((u32)arg0 << 1) & 1U));
            arg0->sub_state = 6;
            arg0->phase = 0;
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        break;
    }
    v1 = *arg0->anim_ctrl_ptr;
    if (v1 & 0x4000) {
        sndmgr_play_footstep_sfx(1, (((u32)(v1 & 0x2000) >> 13) * 3) + 4, arg0);
        g_game_state.player_action_flags |= 4;
    }
}

void partner_ai_noop_b(void) {

}

void partner_ai_climb_up_ledge(PartnerClimbActor *arg0) {
    extern void actor_apply_local_vel_xz(PartnerClimbActor *, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, PartnerClimbActor *);
    extern s32 skelanim_step_euler_keyframe(PartnerClimbActor *, s32, s32, s32);
    extern PartnerClimbGameState g_game_state;

    u32 tmp;

    switch (arg0->step) {
        case PARTNER_CLIMB_INIT:
            arg0->step = 1;
            arg0->anim_state.b.b0 = 6;
            if (arg0->phase & 2) {
                arg0->anim_state.b.b0 = 7;
            }
            arg0->anim_state.b.b2 = 7;
            arg0->anim_state.b.b1 = 0;
            arg0->anim_state.w = 0x700;
            arg0->vel_x = 50;
            arg0->yaw = arg0->climb_yaw;
            arg0->flags |= 4;
        case PARTNER_CLIMB_ALIGN_YAW:
            skelanim_step_euler_keyframe(arg0, arg0->main_anim_chunk, arg0->main_anim_delta, 0x200);
            if (arg0->yaw & 0x200) {
                arg0->yaw += (arg0->yaw >> 2) & 0xFF;
            } else {
                arg0->yaw -= (arg0->yaw >> 2) & 0xFF;
            }
            if (!(arg0->yaw & 0x3E0)) {
                arg0->yaw &= 0xFF00;
                arg0->step = 2;
                if (arg0->phase & 2) {
                    arg0->step = 0;
                    arg0->sub_state++;
                }
            }
            return;
        case PARTNER_CLIMB_START_ANIM:
            arg0->step = 3;
            arg0->anim_state.b.b0 = 6;
            arg0->anim_state.b.b2 = 3;
        case PARTNER_CLIMB_STEP_ANIM:
            if (arg0->anim_state.b.b1 == 0x11) {
                arg0->damage_cnt |= 0x80;
            }
            if (arg0->char_id == 0x45 || arg0->char_id == 0x4F) {
                if (arg0->anim_state.b.b1 == 0x63) {
                    arg0->anim_state.b.b2 = 0;
                    if (arg0->char_id < 0x10) {
                        arg0->vel_x = k_omodel_em_climb_dist_table[arg0->char_id + 0x10];
                    } else {
                        arg0->vel_x = k_omodel_em_climb_dist_table[arg0->char_id - 0x40];
                    }
                    actor_apply_local_vel_xz(arg0, 0);
                    arg0->y -= 0x708;
                    arg0->floor_y -= 0x708;
                    arg0->floor_no++;
                    arg0->prev_x = arg0->col_x = arg0->x;
                    arg0->prev_z = arg0->col_z = arg0->z;
                    arg0->prev_y = arg0->y;
                }
                if (arg0->anim_state.b.b1 == 0x77) {
                    arg0->damage_cnt &= 0x7F;
                    arg0->flags &= ~4;
                }
            } else {
                if (arg0->anim_state.b.b1 == 0x1D) {
                    if (arg0->char_id < 0x10) {
                        arg0->vel_x = k_omodel_em_climb_dist_table[arg0->char_id + 0x10];
                    } else {
                        arg0->vel_x = k_omodel_em_climb_dist_table[arg0->char_id - 0x40];
                    }
                    actor_apply_local_vel_xz(arg0, 0);
                    arg0->y -= 0x708;
                    arg0->floor_y -= 0x708;
                    arg0->floor_no++;
                    arg0->prev_x = arg0->col_x = arg0->x;
                    arg0->prev_z = arg0->col_z = arg0->z;
                    arg0->prev_y = arg0->y;
                }
                if (arg0->anim_state.b.b1 == 0x31) {
                    arg0->damage_cnt &= 0x7F;
                    arg0->flags &= ~4;
                }
            }
            arg0->step += skelanim_step_euler_keyframe(arg0, arg0->sub_anim_chunk, arg0->sub_anim_delta, 0x400);
            break;
        case PARTNER_CLIMB_DONE:
            if (!(g_game_state.sys_flags_a & 0x10000000) || (arg0 != g_game_state.partner_actor)) {
                if (arg0->sub_state == 0x16) {
                    arg0->sub_state = 4;
                } else {
                    arg0->sub_state = 5;
                }
                arg0->phase = 0;
                arg0->step = 0;
                return;
            }
            arg0->sub_state = 0;
            arg0->phase = 0;
            arg0->step = 0;
            return;
    }

    tmp = *arg0->anim_ctrl_ptr;
    if (tmp & 0x4000) {
        sndmgr_play_footstep_sfx(1, (((tmp & 0x2000) >> 13) * 3) + 4, arg0);
        g_game_state.player_action_flags |= 4;
    }
}

void partner_ai_noop_c(void) {

}

void partner_ai_drop_down_ledge(PartnerDropActor *arg0) {
    extern void actor_apply_local_vel_xz(PartnerDropActor *, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, PartnerDropActor *, s32);
    extern s32 skelanim_step_euler_keyframe(PartnerDropActor *, s32, s32, s32);
    extern PartnerDropGameState g_game_state;

    s32 y;
    switch (arg0->step) {
    case PARTNER_DROP_INIT:
        arg0->step = 1;
        arg0->anim_id = 7;
        arg0->anim_flags = 7;
        arg0->anim_frame = 0;
        arg0->flags |= 4;
    case PARTNER_DROP_EDGE_ANIM:
        skelanim_step_euler_keyframe(arg0, arg0->sub_anim_chunk, arg0->sub_anim_delta, 0x200);
        if (arg0->char_id == 0x45 || arg0->char_id == 0x4F) {
            if (arg0->anim_frame == 0x1D) {
                arg0->step = 2;
            }
        } else {
            if (arg0->anim_frame == 0xE) {
                arg0->step = 2;
            }
        }
        break;
    case PARTNER_DROP_LAUNCH:
        arg0->step = 3;
        arg0->anim_id = 8;
        arg0->anim_frame = 0;
        arg0->anim_flags = 0;
        arg0->timer = 0;
        arg0->damage_cnt |= 0x80;
        if (arg0->char_id < 0x10) {
            arg0->vel_x = k_omodel_em_drop_dist_table[arg0->char_id + 0x10];
        } else {
            arg0->vel_x = k_omodel_em_drop_dist_table[arg0->char_id - 0x40];
        }
        arg0->vel_z = 0;
        actor_apply_local_vel_xz(arg0, 0);
        {
            s32 y = arg0->pos.w.y;
            u16 x_lo, z_lo, y_lo;
            arg0->timer = 5;
            x_lo = arg0->pos.h.x_lo;
            z_lo = arg0->pos.h.z_lo;
            arg0->pos.w.y = y + 0x226;
            arg0->floor_no--;
            y_lo = arg0->pos.h.y_lo;
            arg0->col_x = x_lo;
            arg0->prev_x = x_lo;
            arg0->col_z = z_lo;
            arg0->prev_z = z_lo;
            arg0->prev_y = y_lo;
        }
    case PARTNER_DROP_FALLING:
        arg0->pos.w.y += arg0->timer++ * 0x1E;
        arg0->floor_y = sca_query_floor_ceil_y(&arg0->pos, 0x190, 0x8000, 1);
        {
            u16 x = arg0->pos.h.x_lo;
            u16 z = arg0->pos.h.z_lo;
            u16 y = arg0->pos.h.y_lo;
            arg0->col_x = x;
            arg0->prev_x = x;
            arg0->col_z = z;
            arg0->prev_z = z;
            arg0->prev_y = y;
        }
        arg0->floor_no = arg0->pos.w.y / -1800;
        sca_check_actor_collision(&arg0->pos, 0x190, 1 << (arg0->pos.w.y / -1800), 0x8000);
        skelanim_step_euler_keyframe(arg0, arg0->sub_anim_chunk, arg0->sub_anim_delta, 0x200);
        if (arg0->floor_y - 0x12C < arg0->pos.w.y) {
            arg0->step = 4;
        }
        break;
    case PARTNER_DROP_LAND_INIT:
        arg0->step = 5;
        arg0->anim_id = 9;
        if ((arg0->phase & 0xC) >= 5) {
            arg0->anim_id = 7;
        }
        {
            s32 f;
            y = arg0->floor_y;
            f = arg0->damage_cnt;
            arg0->anim_frame = 4;
            arg0->anim_flags = 7;
            f &= 0x7F;
            arg0->damage_cnt = f;
            arg0->pos.w.y = y;
            arg0->flags &= ~4;
            sndmgr_play_footstep_sfx(1, 4, arg0, y);
        }
        g_game_state.player_action_flags |= 4;
    case PARTNER_DROP_LAND_ANIM:
        arg0->floor_no = arg0->pos.w.y / -1800;
        arg0->step += skelanim_step_euler_keyframe(arg0, arg0->sub_anim_chunk, arg0->sub_anim_delta, 0x200);
        break;
    case PARTNER_DROP_DONE:
        if (!(g_game_state.sys_flags_a & 0x10000000) || (arg0 != g_game_state.partner_actor)) {
            if (arg0->sub_state == 0x17) {
                arg0->sub_state = 4;
            } else {
                arg0->sub_state = 5;
            }
            arg0->phase = 0;
            arg0->step = 0;
            return;
        }
        arg0->sub_state = 0;
        arg0->phase = 0;
        arg0->step = 0;
        if (((u32)arg0 << 1) & 1U) { y = arg0->flags; arg0->flags = y; }
        break;
    }
}

void partner_ai_noop_d(void) {

}

void partner_ai_noop_e(void) {

}

void partner_ai_align_player_yaw(PartnerAlignActor *arg0) {
    extern void actor_turn_toward_yaw(PartnerAlignActor *, s32, s32);
    extern s32 actor_calc_turn_step_yaw(PartnerAlignActor *, s32, s32);
    extern PartnerAlignGameState g_game_state;

    if (actor_calc_turn_step_yaw(arg0, g_game_state.player_yaw, 0x50) == 0) {
        arg0->state = 0x01000000;
    } else {
        actor_turn_toward_yaw(arg0, g_game_state.player_yaw, 0xA0);
    }
}

void partner_ai_align_opposite_yaw(PartnerOppAlignActor *arg0) {
    extern void actor_turn_toward_yaw(PartnerOppAlignActor *, s16, s32);
    extern s32 actor_calc_turn_step_yaw(PartnerOppAlignActor *, s16, s32);
    extern PartnerOppAlignGameState g_game_state;

    if (actor_calc_turn_step_yaw(arg0, (s16)(g_game_state.player_yaw + 0x800), 0x50) == 0) {
        arg0->state = 0x01000000;
    } else {
        actor_turn_toward_yaw(arg0, (s16)(g_game_state.player_yaw + 0x800), 0xA0);
    }
}

void partner_ai_noop_f(void) {

}

void partner_ai_backstep_evade(PartnerEvadeActor *arg0) {
    extern u16 g_partner_ai_nearest_dists;

    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern PartnerEvadeGameState g_game_state;
    extern PartnerEnemyPosX *g_partner_ai_nearest_enemies;

    PartnerEnemyPosX *p = g_partner_ai_nearest_enemies;
    u32 d = g_partner_ai_nearest_dists;

    if (((u8 *)arg0)[6] == 0) {
        arg0->timer = 60;
    }
    if (arg0->timer != 0) {
        arg0->timer--;
    }
    if (arg0->dist_to_player < 200) {
        arg0->state = 0x010B0000;
        return;
    }
    if (arg0->timer < 30 && arg0->dist_to_player > 1000) {
        arg0->state = 0x010D0000;
        return;
    }
    if (arg0->dist_to_player > 700 && g_game_state.player_vel_x > 100) {
        arg0->state = 0x010D0000;
    }
    if (arg0->timer == 0) {
        arg0->state = 0x010D0000;
    }
    if (d < 1500 && !(arg0->bg_hit_flags & 1)) {
        actor_turn_toward_xz(arg0, p->pos_x, arg0->pos_z, 0x30);
    } else {
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, -0x30);
    }
}

s32 partner_ai_backstep_retreat(s32 arg0) {
    extern s32 actor_turn_toward_xz();
    extern PartnerRetreatGameState g_game_state;

    u16 temp_v1;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1);
    }
    temp_v1 = (*(u16 *)((s8 *)(arg0) + (0x2BA)));
    if (temp_v1 < 0xC8U) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x010B0000;
        return 0x010B0000;
    }
    if (((*(s16 *)((s8 *)(arg0) + (0x1F4))) < 0x1E) && (temp_v1 >= 0x3E9U)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x010D0000;
        return 0x010D0000;
    }
    if (((u16) (*(u16 *)((s8 *)(arg0) + (0x2BA))) >= 0x2BDU) && (g_game_state.player_vel_x >= 0x65)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x010D0000;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x010D0000;
    }
    return actor_turn_toward_xz(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x260))), (s32) (*(s16 *)((s8 *)(arg0) + (0x262))), -0x30);
}

void partner_ai_turn_to_goal(void *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_xz();

    if (actor_calc_turn_step_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x2B4))), (*(s16 *)((s8 *)(arg0) + (0x2B6))), 0x50) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        return;
    }
    actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x2B4))), (*(s16 *)((s8 *)(arg0) + (0x2B6))), 0xA0);
}

void sherryai_eval_tactics_and_run(SherryTacticActor *arg0, s32 arg1, s32 arg2) {
    partner_ai_scan_nearest_enemies(arg0);
    if (g_partner_ai_tactic_eval_timer == 0) {
        u8 prev = arg0->tactic_flags.b.lo & 0xF;
        arg0->tactic_flags.h &= 0xFF00;
        arg0->tactic_flags.h |= partner_ai_classify_threat_state(arg0, 0xBB8);
        arg0->ai_flags &= 0x7FFF;
        if (prev != (arg0->tactic_flags.h & 0xF)) {
            arg0->ai_flags &= ~3;
            arg0->ai_flags = (arg0->ai_flags | k_sherryai_tactic_flags_table[arg0->tactic_flags.h & 0xF]) | 0x8000;
        }
        g_partner_ai_tactic_eval_timer = 0xF;
    } else {
        g_partner_ai_tactic_eval_timer--;
    }
    k_sherryai_tactic_dispatch_table[arg0->tactic_flags.h & 0xF](arg0, arg1, arg2);
}

void sherryai_tactic_no_enemy(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(void *, s32, s32);

    k_sherryai_act_no_enemy_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    k_partner_ai_anim_state_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void sherryai_tactic_one_near_front(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_partner_ai_anim_state_table;

    ((s32 (*)(void *, s32, s32)) (&k_sherryai_act_one_near_front_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_partner_ai_anim_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void sherryai_tactic_one_far_pl_front(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_partner_ai_anim_state_table;

    ((s32 (*)(void *, s32, s32)) (&k_sherryai_act_one_far_pl_front_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_partner_ai_anim_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void sherryai_tactic_one_near_back(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(void *, s32, s32);

    k_sherryai_act_one_near_back_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    k_partner_ai_anim_state_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void sherryai_tactic_one_far_pl_back(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(void *, s32, s32);

    k_sherryai_act_one_far_pl_back_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    k_partner_ai_anim_state_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void sherryai_tactic_multi_near_front(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_partner_ai_anim_state_table;

    ((s32 (*)(void *, s32, s32)) (&k_sherryai_act_multi_near_front_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_partner_ai_anim_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void sherryai_tactic_multi_far_pl_front(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_partner_ai_anim_state_table;

    ((s32 (*)(void *, s32, s32)) (&k_sherryai_act_multi_far_pl_front_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_partner_ai_anim_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void sherryai_tactic_multi_near_back(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(void *, s32, s32);

    k_sherryai_act_multi_near_back_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    k_partner_ai_anim_state_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void sherryai_tactic_multi_far_pl_back(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_partner_ai_anim_state_table[])(void *, s32, s32);

    k_sherryai_act_multi_far_pl_back_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    k_partner_ai_anim_state_table[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void sherryai_tactic_multi_near_both(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_partner_ai_anim_state_table;

    ((s32 (*)(void *, s32, s32)) (&k_sherryai_act_multi_near_both_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_partner_ai_anim_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void sherryai_tactic_multi_far_pl_both(void *arg0, s32 arg1, s32 arg2) {
    extern s32 k_partner_ai_anim_state_table;

    ((s32 (*)(void *, s32, s32)) (&k_sherryai_act_multi_far_pl_both_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        sherryai_anim_idle_or_crouch(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_partner_ai_anim_state_table)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void sherryai_decide_idle_or_hide(SherryIdleActor *arg0) {
    extern u16 g_partner_ai_nearest_dists;

    extern s32 actor_calc_turn_step_xz(SherryIdleActor *, s32, s32, s32);
    extern SherryIdleGameState g_game_state;
    extern s32 g_partner_ai_nearest_enemies;

    s32 g1 = g_partner_ai_nearest_enemies;
    u32 g2 = g_partner_ai_nearest_dists;
    s32 res;

    res = actor_calc_turn_step_xz(arg0, arg0->goal_x, arg0->goal_z, 0x400);
    if (((SherryIdlePhaseView *)arg0)->phase == 0) {
        s32 ratio;
        arg0->injury_level = 0;
        ratio = (arg0->life << 12) / arg0->max_life;
        if (g_game_state.partner_status_flags & 1) {
            arg0->injury_level = 1;
        }
        if (ratio < 2000) {
            arg0->injury_level = 1;
        }
        if (ratio < 800) {
            arg0->injury_level = 2;
        }
    }
    if (arg0->ai_flags & 0x2000) {
        if (g1 != 0 && g2 < 6000) {
            arg0->state = 0x01010000;
        }
        if (arg0->dist_to_player < 3000) {
            if (((SherryIdlePhaseView *)arg0)->phase == 5) {
                ((SherryIdlePhaseView *)arg0)->phase = 6;
            }
            if (((SherryIdlePhaseView *)arg0)->phase == 1) {
                ((SherryIdlePhaseView *)arg0)->phase = 0;
                arg0->ai_flags &= ~0x2000;
            }
        }
        return;
    }
    if (arg0->dist_to_player < 8000) {
        if (arg0->dist_to_player > 1500) {
            {
                u32 cmd = 0x01010000;
                if (res != 0) {
                    cmd = 0x010C0000;
                }
                arg0->state = cmd;
            }
            return;
        }
        if (arg0->dist_to_player > 2000) {
            {
                u32 cmd = 0x01020000;
                if (res != 0) {
                    cmd = 0x010D0000;
                }
                arg0->state = cmd;
            }
            return;
        }
    } else {
        arg0->ai_flags |= 0x2000;
        arg0->timer = 0;
        arg0->ai_flags &= ~0x1000;
    }
    if (arg0->dist_to_player < 200 && ((SherryIdlePhaseView *)arg0)->phase < 2) {
        arg0->state = 0x01000200;
    }
    if (arg0->dist_to_player > 400 && ((SherryIdlePhaseView *)arg0)->phase >= 2) {
        arg0->state = 0x01000000;
    }
}

void sherryai_anim_idle_or_crouch(SherryCrouchActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern u32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern SherryCrouchGameState g_game_state;

    PartnerIdleAnimTable tbl;

    tbl = k_partner_idle_anim_ids;
    switch (((SherryCrouchPhaseView *)arg0)->phase) {
    case SHERRY_IDLE_INIT:
        arg0->anim_state = ((u32)tbl.a[arg0->injury_level] << 24) + 0x700;
        ((SherryCrouchPhaseView *)arg0)->phase = 1;
        arg0->shadow_flags &= 0xED;
        if (arg0->ai_flags & 0x2000) {
            arg0->anim_state = 0x06000700;
            ((SherryCrouchPhaseView *)arg0)->phase = 4;
            arg0->vel_x = 0;
            arg0->shadow_flags |= 0x12;
            if (arg0->water_y != 0 && arg0->water_y < arg0->floor_y - 500) {
                arg0->anim_state = ((u32)tbl.a[arg0->injury_level] << 24) + 0x700;
                ((SherryCrouchPhaseView *)arg0)->phase = 1;
            }
            break;
        }
    case SHERRY_IDLE_STAND_LOOP:
        skelanim_step_euler_keyframe(arg0, arg0->main_anim_chunk, arg0->main_anim_delta, 0x200);
        break;
    case SHERRY_IDLE_TURN_INIT:
        {
            s16 r = actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 1);
            arg0->anim_state = 0x09000700;
            if (r < 0) {
                arg0->anim_state = 0x0B000700;
            }
        }
        ((SherryCrouchPhaseView *)arg0)->phase = 3;
        arg0->idle_loop_done = 0;
    case SHERRY_IDLE_TURN_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg0->main_anim_chunk, arg0->main_anim_delta, 0x200) != 0) {
            if (arg0->idle_loop_done == 0) {
                arg0->idle_loop_done = 1;
                ((SherryCrouchPhaseView *)arg0)->anim_id++;
            }
        }
        break;
    case SHERRY_IDLE_CROUCH_DOWN:
        ((SherryCrouchPhaseView *)arg0)->phase += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case SHERRY_IDLE_CROUCH_HOLD:
        arg0->shadow_flags &= 0xED;
        if (arg0->dist_to_player > 6000) {
            arg0->shadow_flags |= 0x12;
        }
        arg0->anim_state = 0x06000700;
        break;
    case SHERRY_IDLE_CROUCH_STAND:
        ((SherryCrouchPhaseView *)arg0)->phase += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10200);
        break;
    case SHERRY_IDLE_CROUCH_DONE:
        ((SherryCrouchPhaseView *)arg0)->phase = 0;
        arg0->ai_flags &= ~0x2000;
        break;
    }
}

static __inline__ void split_cse2(SherryWalkActor *arg0, s32 flag) {
    s32 a = (flag != 0 && arg0 != NULL) ? 1 : 0;
    s32 b = (a != 0 && arg0 != NULL) ? 1 : 0;
    if (b) {
        arg0->timer = 1;
    }
}

void sherryai_decide_walk_or_flee(SherryWalkActor *arg0) {
    extern u16 g_partner_ai_nearest_dists;

    extern s16 actor_atan2_xz(s32, s32, s32, s32);
    extern void actor_turn_toward_xz(SherryWalkActor *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(SherryWalkActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void col_em_check_climb_drop(SherryWalkActor *);
    extern SherryWalkGameState g_game_state;
    extern SherryWalkActor *g_partner_ai_nearest_enemies;

    SherryWalkActor *target = g_partner_ai_nearest_enemies;
    u32 dist = g_partner_ai_nearest_dists;
    u16 v;

    if ((arg0->bg_hit_flags & 1) && !(arg0->ai_flags & 0x1000)) {
        if (++arg0->stuck_timer >= 61) {
            s32 r;
            arg0->ai_flags |= 0x1000;
            r = ((((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 1) << 8) - 0x880;
            arg0->stuck_timer = 15;
            arg0->evade_yaw = arg0->yaw - r;
            if (target != NULL && dist < 3000) {
                arg0->evade_yaw = actor_atan2_xz((s16)arg0->x, (s16)arg0->z, (s16)target->x, (s16)target->z);
                arg0->stuck_timer = 30;
            }
            arg0->state = 0x01020000;
            return;
        }
    }
    if (!(arg0->bg_hit_flags & 1) && !(arg0->ai_flags & 0x1000)) {
        arg0->stuck_timer = 0;
    }
    if (arg0->ai_flags & 0x2000) {
        if (target != NULL) {
            if (dist < 5000) {
                arg0->state = 0x01020000;
                return;
            }
            if (dist > 7000) {
                arg0->state = 0x01000000;
                return;
            }
            actor_turn_toward_xz(arg0, target->x, target->z, -40);
        }
        if (arg0->dist_to_player < 4000) {
            arg0->ai_flags &= ~0x2000;
        }
        return;
    }
    v = arg0->dist_to_player;
    if (v > 8000) {
        arg0->timer = 0;
        arg0->ai_flags |= 0x2000;
        split_cse2(arg0, 0);
        {
            u32 c04;
            v = arg0->ai_flags;
            do { c04 = 0x01000000; } while (0);
            do { v &= ~0x1000; } while (0);
            arg0->state = c04;
            arg0->ai_flags = v;
        }
        return;
    }
    if (v < 150) {
        arg0->state = 0x010B0000;
        return;
    }
    if (v > 2000) {
        arg0->state = 0x01020000;
        return;
    }
    if (v < 2000 && g_game_state.player_sub_state == 2 && actor_is_target_in_front(arg0, &g_player_actor) == 0) {
        arg0->state = 0x01030000;
        return;
    }
    if (target != NULL && dist < 1500 && actor_calc_turn_step_xz(arg0, target->x, target->z, 1200) == 0 && !(arg0->bg_hit_flags & 1)) {
        actor_turn_toward_xz(arg0, target->x, target->z, -40);
    } else {
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 40);
    }
    col_em_check_climb_drop(arg0);
}

void sherryai_decide_run_or_flee(SherryRunActor *arg0) {
    extern u16 g_partner_ai_nearest_dists;

    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern void actor_turn_toward_xz(SherryRunActor *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(SherryRunActor *, s32, s32, s32);
    extern void actor_turn_toward_yaw(SherryRunActor *, s16, s32);
    extern s32 actor_rand_u8(void);
    extern void col_em_check_climb_drop(SherryRunActor *);
    extern SherryTargetPos *g_partner_ai_nearest_enemies;

    SherryTargetPos *tgt;
    u32 dist;
    u8 r;
    s32 ang;
    u16 fl;
    u32 res;

    tgt = g_partner_ai_nearest_enemies;
    dist = g_partner_ai_nearest_dists;
    if ((arg0->bg_hit_flags & 1) && !(arg0->ai_flags & 0x1000)) {
        arg0->stuck_timer++;
        if (arg0->stuck_timer >= 0x3D) {
            arg0->ai_flags |= 0x1000;
            r = actor_rand_u8();
            ang = ((((s32)r >> (actor_rand_u8() & 3)) & 1) << 8) - 0x880;
            arg0->stuck_timer = 0xF;
            arg0->evade_yaw = arg0->yaw - ang;
            if (tgt != NULL && dist < 0xBB8) {
                arg0->evade_yaw = actor_atan2_xz((s16)arg0->pos_x, (s16)arg0->pos_z, (s16)tgt->pos_x, (s16)tgt->pos_z);
                arg0->stuck_timer = 0x1E;
            }
            arg0->state = 0x01020000;
            return;
        }
    }
    if (!(arg0->bg_hit_flags & 1) && !(arg0->ai_flags & 0x1000)) {
        arg0->stuck_timer = 0;
    }
    if ((arg0->ai_flags & 0x1000) && arg0->stuck_timer != 0) {
        actor_turn_toward_yaw(arg0, arg0->evade_yaw, 0x50);
        arg0->stuck_timer--;
        if (arg0->stuck_timer == 0) {
            arg0->ai_flags &= ~0x1000;
        }
        return;
    }
    if (arg0->ai_flags & 0x2000) {
        if (tgt != NULL) {
            if (dist >= 0x1B59) {
                arg0->state = 0x01000000;
                return;
            }
            actor_turn_toward_xz(arg0, tgt->pos_x, tgt->pos_z, -0x38);
        }
        if (arg0->dist_to_player < 0xBB8) {
            arg0->ai_flags &= ~0x2000;
        }
        return;
    }
    if (arg0->dist_to_player >= 0x1F41) {
        arg0->timer = 0;
        arg0->ai_flags |= 0x2000;
        arg0->state = 0x01000000;
        fl = arg0->ai_flags;
        res = fl & 0xEFFF;
        arg0->ai_flags = res;
        return;
    }
    if (arg0->dist_to_player < 0x3E8) {
        arg0->state = 0x01010000;
        return;
    }
    if (tgt != NULL && dist < 0x7D0 && actor_calc_turn_step_xz(arg0, tgt->pos_x, tgt->pos_z, 0x400) == 0 && !(arg0->bg_hit_flags & 1)) {
        actor_turn_toward_xz(arg0, tgt->pos_x, tgt->pos_z, -0x48);
    } else {
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x48);
    }
    if (((u32)arg0 << 1) & 1U) {
        u32 t = arg0->state;
        fl = arg0->ai_flags;
        res = fl & 0xEFFF;
        arg0->dist_to_player = res + t;
    }
    col_em_check_climb_drop(arg0);
}

void sherryai_noop_g(void) {

}

void sherryai_anim_crouch_alt(SherryAltCrouchActor *arg0) {
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    s32 dummy1;
    s32 dummy2;

    switch (arg0->state.b[2]) {
    case PARTNER_CROUCH_INIT:
        arg0->anim_state = 0x06000700;
        arg0->state.b[2] = 1;
        arg0->vel_x = 0;
    case PARTNER_CROUCH_DOWN_ANIM:
        arg0->state.b[2] += skelanim_step_euler_keyframe(arg0, dummy1, dummy2, 0x200);
        break;
    case PARTNER_CROUCH_HOLD:
        arg0->state.b[2] = 4;
        break;
    case PARTNER_CROUCH_STAND_INIT:
        arg0->anim_state = 0x06000700;
        arg0->state.b[2] = 5;
    case PARTNER_CROUCH_STAND_ANIM:
        arg0->state.b[2] += skelanim_step_euler_keyframe(arg0, dummy1, dummy2, 0x10200);
        break;
    case PARTNER_CROUCH_DONE:
        arg0->state.w = 0x01000000;
        break;
    }
}

void sherryai_align_player_yaw(void *arg0) {
    extern s32 actor_turn_toward_yaw();
    extern s32 actor_calc_turn_step_yaw();
    extern SherryYawGameState g_game_state;

    if (actor_calc_turn_step_yaw(arg0, g_game_state.player_yaw, 0x50) == 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    } else {
        actor_turn_toward_yaw(arg0, g_game_state.player_yaw, 0xA0);
    }
}

void sherryai_backstep_evade(SherryEvadeActor *arg0) {
    extern u16 g_partner_ai_nearest_dists;

    extern void actor_turn_toward_xz(SherryEvadeActor *, s32, s32, s32);
    extern SherryEvadeTarget *g_partner_ai_nearest_enemies;

    SherryEvadeTarget *other = g_partner_ai_nearest_enemies;
    u32 dist = g_partner_ai_nearest_dists;

    if (arg0->u04.b.phase == 0) {
        arg0->timer = 0x32;
    }
    if (arg0->timer != 0) {
        arg0->timer--;
    }
    if (arg0->dist_to_player < 100) {
        arg0->u04.state = 0x010B0000;
        return;
    }
    if (arg0->timer < 30 && arg0->dist_to_player > 1000) {
        arg0->u04.state = 0x010D0000;
        return;
    }
    if (arg0->timer == 0) {
        arg0->u04.state = 0x010D0000;
    }
    if (dist < 1500 && !(arg0->bg_hit_flags & 1)) {
        if (other != NULL) {
            actor_turn_toward_xz(arg0, other->pos_x, arg0->pos_z, 0x30);
        }
    } else {
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, -0x30);
    }
}

void partner_ai_damage_stagger(PartnerStaggerActor *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern u8 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->state.parts.sub_state) {
    case PARTNER_DMG_INIT:
        arg0->anim_state = 0x05000300;
        arg0->state.parts.sub_state = 1;
        arg0->vel_x = 0;
        arg0->vel_z = 0;
        arg0->damage_cnt |= 0x80;
        arg0->shadow_flags |= 0x12;
        sndmgr_queue_actor_sfx(0, arg0);
        arg0->flags &= ~4;
    case PARTNER_DMG_ANIM:
        arg0->state.parts.sub_state += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case PARTNER_DMG_DONE:
        arg0->state.word = 0x01000000;
        arg0->damage_cnt = 0;
        arg0->shadow_flags &= ~0x12;
        break;
    }
}

void partner_ai_damage_knockback(PartnerKnockbackActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(PartnerKnockbackActor *, s32);
    extern void sndmgr_queue_actor_sfx(u8, PartnerKnockbackActor *);
    extern s32 skelanim_step_euler_keyframe(PartnerKnockbackActor *, s32, s32, s32);

    switch (arg0->state.b[2]) {
    case PARTNER_DMG_INIT:
        arg0->state.b[2] = 1;
        arg0->vel_y = 0;
        arg0->vel_z = 0;
        arg0->anim_state.w = (((arg0->state.b[1] & 1) + 3) << 24) + 0x300;
        arg0->vel_x = ((arg0->state.b[1] & 1) * 400) - 200;
        arg0->damage_cnt |= 0x80;
        arg0->shadow_flags |= 0x12;
        sndmgr_queue_actor_sfx(arg0->state.b[2] - 1, arg0);
        arg0->flags &= ~4;
    case PARTNER_DMG_ANIM:
        if (arg0->anim_state.b[2] != 0) {
            actor_apply_local_vel_xz(arg0, 0);
        }
        arg0->state.b[2] += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case PARTNER_DMG_DONE:
        arg0->state.w = 0x01000000;
        arg0->damage_cnt = 0;
        arg0->shadow_flags &= ~0x12;
        break;
    }
}

void partner_ai_death_sequence(void *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern u8 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern PartnerDeathGameState g_game_state;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case PARTNER_DEATH_INIT:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x02000700;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E0) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s8 *)((s8 *)arg0 + 0x25C) = 1;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        sndmgr_queue_actor_sfx(3, arg0);
        g_game_state.player_flags |= 0x04000000;
    case PARTNER_DEATH_FALL:
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case PARTNER_DEATH_DONE:
        *(s32 *)((s8 *)arg0 + 4) = 0x07000000;
        break;
    }
    if (*(u8 *)((s8 *)arg0 + 0x1EA) == 0) {
        actor_pin_foot_ik_anchor(arg0, 0, 1);
    }
}

void partner_ai_pre_render_hook(void) {
    skin_update_and_draw_torso();
}

void partner_ai_post_render_noop(void) {

}

u32 partner_ai_pick_closer_offset(s16 arg0, s32 arg1, s32 arg2, SVECTOR *arg3) {
    extern PartnerOffsetGameState g_game_state;

    MATRIX mtx;
    SVECTOR rot;
    SVECTOR in;
    SVECTOR out1;
    SVECTOR out2;
    s16 dx, dz;
    u32 d1, d2;

    rot.vz = 0;
    rot.vx = 0;
    rot.vy = g_game_state.player_yaw + arg1;
    gte_rot_matrix_yxz(&rot, &mtx);
    in.vx = arg0;
    in.vz = 0;
    in.vy = 0;
    gte_apply_matrix_sv_asm(&mtx, &in, &out1);
    dx = g_game_state.active_partner_ref->pos_x_lo - (g_game_state.player_pos_x_lo + out1.vx);
    dz = g_game_state.active_partner_ref->pos_z_lo - (g_game_state.player_pos_z_lo + out1.vz);
    d1 = gte_sqrt_u32(dx * dx + dz * dz);

    rot.vy = g_game_state.player_yaw + arg2;
    gte_rot_matrix_yxz(&rot, &mtx);
    gte_apply_matrix_sv_asm(&mtx, &in, &out2);
    dx = g_game_state.active_partner_ref->pos_x_lo - (g_game_state.player_pos_x_lo + out2.vx);
    dz = g_game_state.active_partner_ref->pos_z_lo - (g_game_state.player_pos_z_lo + out2.vz);
    d2 = gte_sqrt_u32(dx * dx + dz * dz);

    arg3->vx = g_game_state.player_pos_x_lo + out1.vx;
    arg3->vz = g_game_state.player_pos_z_lo + out1.vz;
    if (d2 < d1) {
        arg3->vx = g_game_state.player_pos_x_lo + out2.vx;
        d1 = d2;
        arg3->vz = g_game_state.player_pos_z_lo + out2.vz;
    }
    return d1;
}

void partner_ai_scan_nearest_enemies(PartnerScanActor *arg0) {
    extern u16 g_partner_ai_nearest_dists[3];
    extern u16 actor_atan2_xz(s16, s16, s16, s16);

    extern PartnerScanGameState g_game_state;
    extern PartnerScanActor *g_partner_ai_nearest_enemies[3];

    PartnerScanActor *best[3];
    PartnerScanActor **pp;
    PartnerScanActor *obj;
    PartnerScanGameState *g = &g_game_state;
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
            dx = obj->x - arg0->x;
            dz = obj->z - arg0->z;
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            obj->dist_to_partner = dist;
            if (sca_raycast_los(&arg0->parts[arg0->aim_part_idx].world_x, &obj->parts[obj->aim_part_idx].world_x, 0x2080, 1) == 0 && obj->life >= 0) {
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
        g_partner_ai_nearest_angles[0] = actor_atan2_xz(arg0->x, arg0->z, best[0]->x, best[0]->z);
        best[0]->dist_to_partner |= 0x40000000;
        best[0]->angle_to_partner = (g_partner_ai_nearest_angles[0] + 0x800) & 0xFFF;
    }
    if (best[1] != 0) {
        g_partner_ai_nearest_angles[1] = actor_atan2_xz(arg0->x, arg0->z, best[1]->x, best[1]->z);
        best[1]->dist_to_partner |= 0x80000000;
        best[1]->angle_to_partner = (g_partner_ai_nearest_angles[1] + 0x800) & 0xFFF;
    }
    if (best[2] != 0) {
        g_partner_ai_nearest_angles[2] = actor_atan2_xz(arg0->x, arg0->z, best[2]->x, best[2]->z);
        best[2]->dist_to_partner |= 0xC0000000;
        best[2]->angle_to_partner = (g_partner_ai_nearest_angles[2] + 0x800) & 0xFFF;
    }
}

s32 partner_ai_classify_threat_state(s32 *arg0, u32 arg1) {
    extern u16 g_partner_ai_nearest_dists[3];
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);

    extern PartnerThreatEnemy *g_partner_ai_nearest_enemies[3];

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
        if (g_partner_ai_nearest_dists[idx] < arg1) {
            if (actor_calc_turn_step_xz(arg0, o->pos_x, o->pos_z, 0x400) == 0) {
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

PartnerFrontEnemy *partner_ai_pick_best_front_enemy(void *arg0) {
    extern u16 g_partner_ai_nearest_dists[3];
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);

    extern PartnerFrontEnemy *g_partner_ai_nearest_enemies[3];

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
        if (actor_calc_turn_step_xz(arg0, o->pos_x, o->pos_z, 0x400) == 0) {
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

s32 partner_ai_pick_alternate_enemy(s32 arg0, s32 arg1) {
    extern PartnerAltEnemyGameState g_game_state;
    extern s32 g_partner_ai_nearest_enemies[3];

    s32 found_cur = 0;
    s32 other = 0;
    s32 i = 0;
    s32 cnt;

    for (cnt = 2; cnt != -1; cnt--) {
        s32 v = g_partner_ai_nearest_enemies[i];
        if (v == 0) {
            i++;
            continue;
        }
        if (g_game_state.grabber_work == v) {
            i++;
            found_cur = 1;
            continue;
        }
        if (arg1 != v) {
            other = v;
        }
        i++;
    }
    if (other != 0) {
        return other;
    }
    if (found_cur != 0) {
        return g_game_state.grabber_work;
    }
    return 0;
}

s32 partner_ai_apply_damage(s32 arg0, s32 arg1, s32 arg2) {
    extern PartnerDamageGameState g_game_state;

    PartnerDamageActor *p = g_game_state.partner_actor;

    if (p->damage_cnt != 0) {
        return 0;
    }
    p->life -= arg1;
    g_game_state.partner_saved_hp -= arg1;
    p->state.w = 0x02000000;
    if (arg2 & 2) {
        p->state.b[1] = 2;
    }
    p->state.b[1] += actor_same_facing_hemi(arg0, p);
    if (arg2 & 1) {
        if (p->life < 0) {
            p->life = 0;
            g_game_state.partner_saved_hp = 0;
        }
        return 0;
    }
    if (arg2 == 0) {
        if (p->life < 0) {
            p->state.w = 0x03000000;
            return 2;
        }
        return 0;
    }
}
