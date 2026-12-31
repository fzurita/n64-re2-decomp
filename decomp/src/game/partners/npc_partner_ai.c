/* game/partners/npc_partner_ai.c (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* NPC overlay IDs (em_id >= 0x40) */
#define NPC_EM_ID_BASE              0x40
#define NPC_EM_ID_ADA               0x41
#define NPC_EM_ID_ADA_ALT           0x43
#define NPC_EM_ID_SHERRY            0x45
#define NPC_EM_ID_PROP              0x4B
#define NPC_EM_ID_SHERRY_ALT        0x4F

/* Game, room, scenario, costume, and option bitflags */
#define NPC_ROOM_FLAG_ENEMY_PAUSE   0x20000000
#define NPC_ROOM_FLAG_PARTNER_PAUSE 0x40000000
#define NPC_GAME_FLAG_PARTNER_ACTIVE 0x10000000
#define NPC_COMMON_FLAG_PENDANT     0xFF
#define NPC_EX_COSTUME_FLAG_ALT     0xF
#define NPC_SCEN_FLAG_ADA_BADGE     0x50
#define NPC_OPT_GORE_TEX_MASK       0xC

/* NPC status, actor, and part flags */
#define NPC_STATUS_SKIN_INIT        0x80
#define NPC_STATUS_TEX_SWAP_A       0x100
#define NPC_STATUS_TEX_SWAP_A_CLR   0xFEFF
#define NPC_STATUS_TEX_SWAP_B       0x200
#define NPC_STATUS_TEX_SWAP_B_CLR   0xFDFF
#define NPC_STATUS_FADE_INIT_MASK   0x300
#define NPC_STATUS_FADE_INIT_CLR    0xFCFF
#define NPC_STATUS_IS_PARTNER       0x400
#define NPC_STATUS_WEAPON_SWAP      0x800
#define NPC_STATUS_WEAPON_SWAP_CLR  0xF7FF
#define NPC_STATUS_NO_COLLIDE       0x1000
#define NPC_STATUS_CUTSCENE_IDLE    0x4000
#define NPC_STATUS_TACTIC_CLR       0xFF00
#define NPC_TARGET_STATUS_PRONE     0x2000
#define NPC_TARGET_BE_FLAG_LOW      0x04000000
#define NPC_PART_FLAG_PENDANT_IK    0x40
#define NPC_PART_FLAG_HAIR_CHAIN    0x41
#define NPC_PART_FLAG_SKIN_ROOT     0x4000
#define NPC_PART_FLAG_BURST_LOCK    0x8000
#define NPC_PROP_BE_FLAG_INIT       0xA
#define NPC_PROP_SUB_IDLE           0x14
#define NPC_ACTION_FLAG_HEAD_COL    0x92
#define NPC_MOVE_FLAG_BLOCKED       0x8000
#define NPC_AI_SUB_STUCK_BIT        0x80
#define NPC_STUCK_COUNT_THRESH_U    0x3DU

/* Collision, attachment, and visual parameters */
#define NPC_BG_COL_RAD_SHERRY       0x800
#define NPC_BG_COL_RAD_DEFAULT      0x1000
#define NPC_HEAD_COL_SIZE           0x60
#define NPC_HEAD_COL_DEPTH          0x200
#define NPC_HEAD_COL_HEIGHT         0x138
#define NPC_COL_HEIGHT_SCALE        0x12
#define NPC_PARTNER_MAX_HP          200
#define NPC_ADA_EXTRA_PART_X        0x42
#define NPC_ADA_EXTRA_PART_Y        (-0x28E)
#define NPC_SHERRY_PENDANT_Y        (-0x1AD)
#define NPC_CLAIRE_TAIL0_X          (-0x28)
#define NPC_CLAIRE_TAIL0_Y          (-0x170)
#define NPC_CLAIRE_TAIL1_X          (-0x30)
#define NPC_CLAIRE_TAIL1_Y          (-0x20)
#define NPC_CLAIRE_TAIL2_X          (-0x5B)
#define NPC_CLAIRE_TAIL2_Y          0x61
#define NPC_CLAIRE_TAIL3_Y          0x7F
#define NPC_FADE_RGB_INC            0x10101
#define NPC_FADE_RGB_PEAK           0x404040
#define NPC_FADE_RGB_DEC            0xFFFEFEFF
#define NPC_FADE_RGB_MASK           0xFFFFFF

/* Animation speeds, flags, and event bits */
#define NPC_ANIM_SPEED_NORMAL       0x100
#define NPC_ANIM_SPEED_PARTNER      0x200
#define NPC_ANIM_FLAGS_NORMAL       0x700
#define NPC_ANIM_FLAGS_BLEND        RE2_BE4(0xF00)
#define NPC_ANIM_EVT_FOOT_SIDE      0x2000
#define NPC_ANIM_EVT_FOOTSTEP       0x4000

/* Irons / Ben chestburst morph, ESP, and timing constants */
#define NPC_BURST_MORPH_INIT        0x200
#define NPC_BURST_MORPH_STEP_SUB    0x50
#define NPC_BURST_MORPH_HOLD_INC    0x64
#define NPC_BURST_MORPH_HOLD_DEC    0xA0
#define NPC_BURST_MORPH_STEP_BIG    0xC8
#define NPC_BURST_MORPH_OVER_MAX    0x1001
#define NPC_BURST_ESP_X_A           0xC8
#define NPC_BURST_ESP_Y_A           0x190
#define NPC_BURST_ESP_Z             0xC8
#define NPC_BURST_ESP_X_B           0x96
#define NPC_BURST_ESP_X_C           0x64
#define NPC_BURST_ESP_Y_B           0x15E
#define NPC_BURST_ESP_Y_STEP_A      0x1E
#define NPC_BURST_ESP_Y_STEP_B      0x19
#define NPC_BURST_ESP_Z_STEP        0xF
#define NPC_ESP_BURST_SPRAY_B       0x1388
#define NPC_ESP_BURST_BLOOD_A       0x1770
#define NPC_ESP_BURST_SPRAY_A       0x10BB8
#define NPC_ESP_BURST_DRIP          0x20FA0
#define NPC_ESP_BURST_GUSH          0x21770
#define NPC_BURST_FRAME_GUSH_START  0x24
#define NPC_BURST_FRAME_GUSH_START_U 0x24U
#define NPC_BURST_FRAME_TEX_TORSO   0x28
#define NPC_BURST_FRAME_SPRAY_END   0x2A
#define NPC_BURST_FRAME_SPRAY_END_U 0x2AU
#define NPC_BURST_FRAME_TEX_LIMBS   0x32
#define NPC_BURST_FRAME_MORPH_END   0x33
#define NPC_BURST_FRAME_MORPH_END_U 0x33U
#define NPC_BURST_FRAME_GUSH_LAST   0x36
#define NPC_BURST_FRAME_GUSH_END_U  0x37U
#define NPC_BURST_FRAME_EVT_ADV     0x46
#define NPC_BURST_HOLD_INIT         0x96
#define NPC_BURST_HOLD_EVT_TICK     0x82
#define NPC_BURST_HOLD_PULSE1_LO    0x78
#define NPC_BURST_HOLD_PULSE2_LO    0x72
#define NPC_BURST_HOLD_PULSE2_HI    0x77
#define NPC_BURST_HOLD_PULSE3_LO    0x67
#define NPC_BURST_HOLD_PULSE3_HI    0x71
#define NPC_BURST_HOLD_PULSE4_LO    0x61
#define NPC_BURST_HOLD_PULSE4_HI    0x66
#define NPC_BURST_HOLD_DRIP_LO_U    0x74U
#define NPC_BURST_HOLD_DRIP_HI_U    0x8CU

/* Ada partner AI tactic, routine, combat, and movement constants */
#define ADA_TACTIC_EVAL_INTERVAL    0xF
#define ADA_TACTIC_MULTI_FAR_BOTH   0xA
#define ADA_THREAT_SCAN_RANGE       0xBB8
#define ADA_THREAT_SCAN_RANGE_U     0xBB8U
#define ADA_PFLAG_EVADING           0x1000
#define ADA_PFLAG_EVADING_CLR       0xEFFF
#define ADA_PFLAG_GOAL_AND_CHG_CLR  0x7FFC
#define ADA_PFLAG_CHANGED_CLR       0x7FFF
#define ADA_PFLAG_TACTIC_CHANGED    0x8000
#define ADA_RTN_SIDESTEP            RE2_BE4(0x01030000)
#define ADA_RTN_FACE_PLAYER         RE2_BE4(0x01040000)
#define ADA_RTN_AIM_SHOOT           RE2_BE4(0x01050000)
#define ADA_RTN_STOP_IDLE           RE2_BE4(0x010B0000)
#define ADA_RTN_TURN_WALK           RE2_BE4(0x010C0000)
#define ADA_RTN_TURN_RUN            RE2_BE4(0x010D0000)
#define ADA_AIM_PITCH_MASK_CLR      0x1FFF
#define ADA_AIM_PITCH_DOWN          0x2000
#define ADA_AIM_PITCH_LEVEL         0x4000
#define ADA_AIM_PITCH_UP            0x8000
#define ADA_HP_RATIO_CAUTION        2000
#define ADA_HP_RATIO_DANGER         800
#define ADA_DIST_ARRIVED            300
#define ADA_DIST_ARRIVED_U          0x12CU
#define ADA_DIST_TIGHT_FOLLOW       500
#define ADA_DIST_PL_WALK_SIDESTEP   1000
#define ADA_DIST_EVADE_NEAR         1500
#define ADA_DIST_AIM_NEAR           2000
#define ADA_DIST_AIM_NEAR_U         0x7D0U
#define ADA_DIST_AIM_CLOSE          2500
#define ADA_DIST_FOLLOW_WALK        3000
#define ADA_DIST_PL_RUN_SIDESTEP    4000
#define ADA_DIST_FOLLOW_RUN         5000
#define ADA_DIST_FOLLOW_RUN_U       0x1389U
#define ADA_DIST_IDLE_RUN           6000
#define ADA_ELEV_DY_MIN             (-5000)
#define ADA_ELEV_DY_UP_MAX          (-2000)
#define ADA_ELEV_DY_DOWN_MIN        (-500)
#define ADA_ELEV_DY_MAX             2000
#define ADA_EVADE_CONE_ANGLE        1200
#define ADA_STUCK_EVADE_LIMIT       60
#define ADA_STUCK_EVADE_THRESH      0x3D
#define ADA_EVADE_ANGLE_BASE        0x880
#define ADA_WALK_EVADE_FRAMES       30
#define ADA_WALK_EVADE_FRAMES_U     0x1EU
#define ADA_RUN_EVADE_FRAMES        15
#define ADA_RUN_EVADE_FRAMES_U      0xFU
#define ADA_WALK_TURN_SPEED         0x28
#define ADA_RUN_TURN_SPEED          0x38
#define ADA_RUN_EVADE_TURN_SPEED    0x50
#define ADA_FACE_PL_TURN_SPEED      0x50
#define ADA_WALK_STOP_TIMEOUT       60
#define ADA_SLOPE_SLOW_DY           500
#define ADA_SIDESTEP_TURN_STEP      0x60
#define ADA_SIDESTEP_TURN_STEP_U    0x60U
#define ADA_SIDESTEP_TURN_CHECK     0x600000
#define ADA_SIDESTEP_MAX_STEPS      0x79
#define ADA_SIDESTEP_DEFAULT_TURN   0x80
#define ADA_SIDESTEP_TIMER_INIT     0x3C

typedef struct {
    s32 m[8];
} Mat32;
typedef struct {
    u16 v[28];
} Arr28;
typedef struct {
    u16 v[2][28];
} Arr2x28u;
typedef struct {
    s16 v[2][28];
} Arr2x28s;
typedef void (*NpcRenderCbFn)(void);
typedef struct {
    u8 part_idx;
    u8 pair_flags;
} Pair2;
typedef void (*NpcUpdateHandlerFn)(Re2Actor *);
typedef struct {
    s16 x, y, z;
} Vec3s;
typedef struct {
    s16 x, y, z;
} Vec16;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec32;
typedef struct {
    s16 a0, a1, a2;
    s16 b0, b1, b2;
} NpcFollowOffsetEntry;
typedef struct NpcPartnerAiActor {
    u32 be_flag;
    Re2RoutineState routine;
    u8 em_id;
    u8 pad_09[0x1f];
    s32 x;
    s32 y;
    s32 z;
    u8 pad_34[0xf8];
    u16 col_rx;
    u16 col_rz;
    s16 col_ofs_x;
    s16 col_ofs_y;
    s16 col_ofs_z;
    u16 col_half_x;
    u16 col_half_y;
    s16 col_half_z;
    u8 pad_13c[0x6c];
    union {
        s32 status_word;
        struct {
            u16 floor_y;
            union { u16 h; struct { RE2_BE_PAIR(u8 hi, u8 lo); } b; } status_flags;
        } fields;
    } status;
    u8 pad_1ac[0x34];
    s32 move_speed;
    s16 turn_speed;
    Re2RoutineState anim_state;
    u8 pad_1ec[0x1];
    Re2I8 anim_slot;
    u8 pad_1ee[0x4];
    s16 hp;
    u8 pad_1f4[0xa];
    s16 max_hp;
    u8 pad_200[0x8];
    RE2_PTR_CELL(Re2ShadowSlot) shadow_slot;
    u8 pad_20c[0x8];
    RE2_PTR_CELL(s32) anim_event_ptr;
    u8 pad_218[0x4];
    s32 goal_x;
    s32 goal_z;
    u8 pad_224[0x10];
    RE2_PTR_CELL(Re2PartsWork) parts;
    u8 pad_238[0x18];
    RE2_PTR_CELL(void) lock_target;
    RE2_PTR_CELL(void) hit_col_ptr;
    u8 pad_258[0x4];
    u8 action_flags;
    s8 aim_part_idx;
    u8 pad_25e[0x6];
    s16 dmg_scale_a;
    u8 pad_266[0x2];
    s16 dmg_scale_b;
    u8 pad_26a[0x2];
    s16 dmg_scale_c;
    u8 pad_26e[0x1];
    s8 invuln_flags;
    u8 pad_270[0x4];
    s16 follow_x;
    s16 follow_z;
    s16 aux_timer;
    u16 init_scale;
    u8 pad_27c[0x8];
    s32 ai_param;
    u8 pad_288[0x4];
    u32 tactic_timer;
    u8 pad_290[0x24];
    s16 follow_goal_x;
    s16 follow_goal_z;
    Re2I16 partner_flags;
    Re2I16 tactic_state;
} NpcPartnerAiActor;
typedef void (*Fn3)(void *, s32, s32);
typedef void (*Fn1)(void *);
typedef struct {
    u16 a[3];
} AdaIdleAnimIdTbl;
typedef struct {
    s16 a[3];
} S16x3;
typedef struct {
    s8 a[3];
} AdaRunAnimIdTbl;
typedef struct {
    u8 a[3];
} Byte3;
typedef struct {
    s16 a[3];
} AdaTurnAnimIdTbl;

typedef void (*k_npcai_main_state_table_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_npcai_main_state_table_PcFn) k_npcai_main_state_table[];
typedef void (*k_npcai_post_update_table_PcFn)(void *);
extern RE2_FPTR_CELL(k_npcai_post_update_table_PcFn) k_npcai_post_update_table[];
extern s32 g_common_flags;
extern s32 g_ex_costume_event_flags;
extern const Arr28 k_npc_init_scale_table;
extern const Arr2x28u k_npc_init_speed_table;
extern const Arr2x28s k_npc_init_radius_table;
typedef void (*k_npcai_init_actor_table_PcFn)(NpcPartnerAiActor *);
extern RE2_FPTR_CELL(k_npcai_init_actor_table_PcFn) k_npcai_init_actor_table[];
extern s32 g_player_actor;
extern s32 g_scenario_flags;
extern Pair2 k_npcai_fade_part_pairs[];
extern s32 g_npcai_fade_prim_alpha;
typedef void (*NpcStateFn)(Re2Actor *, s32, s32);
extern RE2_FPTR_CELL(NpcStateFn) k_npcai_damage_state_table[];
extern RE2_FPTR_CELL(NpcStateFn) k_npcai_death_state_table[];
extern RE2_FPTR_CELL(NpcStateFn) k_npcai_dead_loop_state_table[];
typedef s32 (*k_npcai_special_event_table_PcFn)(Re2Actor *, s32, s32);
extern RE2_FPTR_CELL(k_npcai_special_event_table_PcFn) k_npcai_special_event_table[][8];
extern NpcFollowOffsetEntry k_npcai_follow_goal_offsets[];
typedef void (*k_adaai_tactic_dispatch_table_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_adaai_tactic_dispatch_table_PcFn) k_adaai_tactic_dispatch_table[];
extern u8 k_adaai_tactic_flags_table[];
extern u8 g_partner_ai_tactic_eval_timer;
typedef void (*k_adaai_act_no_enemy_table_PcFn)(Re2Actor *);
extern RE2_FPTR_CELL(k_adaai_act_no_enemy_table_PcFn) k_adaai_act_no_enemy_table[];
typedef void (*k_adaai_act_one_near_front_table_PcFn)(Re2Actor *);
extern RE2_FPTR_CELL(k_adaai_act_one_near_front_table_PcFn) k_adaai_act_one_near_front_table[];
typedef void (*k_adaai_act_one_far_pl_front_table_PcFn)(Re2Actor *);
extern RE2_FPTR_CELL(k_adaai_act_one_far_pl_front_table_PcFn) k_adaai_act_one_far_pl_front_table[];
extern RE2_FPTR_CELL(Fn1) k_adaai_act_one_near_back_table[];
typedef void (*k_adaai_act_one_far_pl_back_table_PcFn)(void *);
extern RE2_FPTR_CELL(k_adaai_act_one_far_pl_back_table_PcFn) k_adaai_act_one_far_pl_back_table[];
typedef void (*k_adaai_act_multi_near_front_table_PcFn)(Re2Actor *);
extern RE2_FPTR_CELL(k_adaai_act_multi_near_front_table_PcFn) k_adaai_act_multi_near_front_table[];
typedef void (*k_adaai_act_multi_far_pl_front_table_PcFn)(Re2Actor *);
extern RE2_FPTR_CELL(k_adaai_act_multi_far_pl_front_table_PcFn) k_adaai_act_multi_far_pl_front_table[];
extern RE2_FPTR_CELL(Fn1) k_adaai_act_multi_near_back_table[];
typedef void (*k_adaai_act_multi_far_pl_back_table_PcFn)(void *);
extern RE2_FPTR_CELL(k_adaai_act_multi_far_pl_back_table_PcFn) k_adaai_act_multi_far_pl_back_table[];
typedef void (*k_adaai_act_multi_near_both_table_PcFn)(Re2Actor *);
extern RE2_FPTR_CELL(k_adaai_act_multi_near_both_table_PcFn) k_adaai_act_multi_near_both_table[];
typedef void (*k_adaai_act_multi_far_pl_both_table_PcFn)(Re2Actor *);
extern RE2_FPTR_CELL(k_adaai_act_multi_far_pl_both_table_PcFn) k_adaai_act_multi_far_pl_both_table[];
extern u16 g_partner_ai_second_enemy_dist;
extern u16 g_partner_ai_nearest_dists;
extern u8 k_adaai_enemy_class_table[];
typedef void (*k_adaai_idle_cautious_aim_table_PcFn)(void *, u16);
extern RE2_FPTR_CELL(k_adaai_idle_cautious_aim_table_PcFn) k_adaai_idle_cautious_aim_table[];
typedef void (*k_adaai_idle_alert_aim_table_PcFn)(NpcPartnerAiActor *, u16);
extern RE2_FPTR_CELL(k_adaai_idle_alert_aim_table_PcFn) k_adaai_idle_alert_aim_table[];
extern AdaIdleAnimIdTbl k_partner_idle_anim_ids;
typedef void (*k_adaai_walk_evade_aim_table_PcFn)(void *, u16);
extern RE2_FPTR_CELL(k_adaai_walk_evade_aim_table_PcFn) k_adaai_walk_evade_aim_table[];
extern AdaRunAnimIdTbl k_partner_run_anim_ids;
extern Byte3 k_partner_sidestep_anim_ids;
typedef void (*k_adaai_aim_substate_table_PcFn)(void *);
extern RE2_FPTR_CELL(k_adaai_aim_substate_table_PcFn) k_adaai_aim_substate_table[];

extern void ik_update_head_look_at(void *, s32);
extern void col_resolve_actor_all(void *);
extern void col_check_actor_bg(void *, s32);
extern void ik_update_coat_tail_part(void *);
extern void ik_update_hair_chain_all(void *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void *skin_init_torso_limb_joints(Re2Actor *, void *);
extern void partner_ai_pre_render_hook(void *);
extern void partner_ai_post_render_noop(void);
extern void mirror_post_pass_noop(void);
extern s32 skin_init_passthrough(s32, s32);
extern void skin_draw_with_mirror_check(void *);
extern s32 gte_sqrt_u32(s32);
extern s32 blk_path_update_enemy_route(NpcPartnerAiActor *, Vec32 *, s32, s32);
extern u8 blk_path_find_zone_at_pos(s32, s32);
extern u32 partner_ai_pick_closer_offset(s32, s32, s32, Re2SVec *);
extern void sherryai_eval_tactics_and_run(void *, s32, s32);
extern void partner_ai_scan_nearest_enemies(void *);
extern u32 partner_ai_classify_threat_state(void *, s32);
extern s32 actor_calc_turn_step_yaw(void *, s32, s32);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern void partner_gun_dispatch_state(void *, s32, s32);
void npcai_update_fade_parts(NpcPartnerAiActor *actor);
void npcai_kendo_clear_flag(Re2Actor *actor);
void npcai_irons_alt_bloody_swap(Re2Actor *actor);
void npcai_ben_bloody_tex_swap(Re2Actor *actor);
void npcai_annette_bloody_tex_swap(Re2Actor *actor);
void npcai_marvin_bloody_tex_swap(Re2Actor *actor);
void npcai_irons_gore_tex_swap(Re2Actor *actor);
void npcai_ada_tex_swap_flag100(Re2Actor *actor);
void npcai_ada_tex_swap_flag200(Re2Actor *actor);
void npcai_update_follow_goal(NpcPartnerAiActor *actor);
void adaai_eval_tactics_and_run(NpcPartnerAiActor *actor, s32 anim_table, s32 anim_data);

extern RE2_FPTR_CELL(Fn3) k_partner_ai_anim_state_table[];
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u8 actor_is_target_in_front(void *, void *);
extern u32 actor_rand_u8(void);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_turn_toward_yaw(void *, s32, s32);
extern s32 bitflag_test(void *, s32);
extern s32 col_em_check_climb_drop(void *);
extern s32 esp_spawn_basic(s32, s16, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void morph_anim_eval_part_and_bones(void *, void *);
extern void *partner_ai_pick_alternate_enemy(void *, void *);
extern void *partner_ai_pick_best_front_enemy(void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_play_footstep_sfx(s32, s32, void *);
extern void t64rq_bind_secondary_tex_variant(void *, void *, s32);
extern u8 g_game_state[];
extern RE2_PTR_CELL(void) g_partner_ai_nearest_enemies;
extern RE2_PTR_CELL(void) g_partner_ai_second_enemy_ptr;
extern const u8 k_partner_walk_anim_ids[];

void npcai_update_actor(Re2Actor *actor) {

    u8 pad[24];
    npcai_update_follow_goal((NpcPartnerAiActor *)actor);
    if (actor == RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], void)) {
        if (((Re2GameState *)g_game_state)->scenario_flags & NPC_ROOM_FLAG_PARTNER_PAUSE) {
            return;
        }
    } else {
        if (((Re2GameState *)g_game_state)->scenario_flags & NPC_ROOM_FLAG_ENEMY_PAUSE) {
            return;
        }
    }
    RE2_FPTR_GET(k_npcai_main_state_table[actor->routine.bytes.routine_0], k_npcai_main_state_table_PcFn)(actor, actor->anim_chunk_ptr, actor->anim_delta_ptr);
    ik_update_head_look_at(actor, actor->rot_y.s);
    RE2_FPTR_GET(k_npcai_post_update_table[actor->id - NPC_EM_ID_BASE], k_npcai_post_update_table_PcFn)(actor);
    col_resolve_actor_all(actor);
    if (actor->id == NPC_EM_ID_SHERRY || actor->id == NPC_EM_ID_SHERRY_ALT) {
        col_check_actor_bg(actor, NPC_BG_COL_RAD_SHERRY);
    } else {
        col_check_actor_bg(actor, NPC_BG_COL_RAD_DEFAULT);
    }
}

void npcai_post_irons_copy_part(Re2Actor *actor) {
    Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
    *(Mat32 *)p[16].local_mtx = *(Mat32 *)p[0].local_mtx;
}

void npcai_post_irons_alt(void *actor) {
    npcai_irons_alt_bloody_swap(actor);
}

void npcai_post_ada_swap_part(Re2Actor *actor, void *unused_ctx) {
    u16 status_flags;
    Re2PartsWork *src;
    Re2PartsWork *dst;
    Re2PartsWork *parts;

    (void)unused_ctx;
    status_flags = actor->status_flags;
    if (status_flags & NPC_STATUS_WEAPON_SWAP) {
        parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
        actor->status_flags = (u16)(status_flags & NPC_STATUS_WEAPON_SWAP_CLR);
        src = &parts[15];
        dst = &parts[11];
        dst->tex_param_0 = src->tex_param_0;
        dst->tex_param_1 = src->tex_param_1;
        dst->tex_param_2 = src->tex_param_2;
        dst->tex_param_3 = src->tex_param_3;
        dst->clut_x = src->clut_x;
        dst->clut_y = src->clut_y;
        dst->prim_ptr = src->prim_ptr;
        dst->vtx_ptr = src->vtx_ptr;
        parts[11].flags = 1;
        parts[15].flags = 0;
    }
    npcai_ada_tex_swap_flag100((Re2Actor *)actor);
    npcai_ada_tex_swap_flag200((Re2Actor *)actor);
}

void npcai_post_ben_copy_part(Re2Actor *actor) {
    Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
    *(Mat32 *)p[15].local_mtx = *(Mat32 *)p[0].local_mtx;
    npcai_ben_bloody_tex_swap((Re2Actor *)actor);
}

void npcai_post_sherry_pendant(void *actor) {

    if (bitflag_test(&g_common_flags, NPC_COMMON_FLAG_PENDANT) != 0) {
        ik_update_coat_tail_part(actor);
    }
}

void npcai_post_annette(void *actor) {
    npcai_annette_bloody_tex_swap(actor);
}

void npcai_post_marvin(void *actor) {
    npcai_marvin_bloody_tex_swap(actor);
}

void npcai_post_kendo(void *actor) {
    npcai_kendo_clear_flag(actor);
}

void npcai_post_fade_npc(void *actor) {
    npcai_update_fade_parts(actor);
}

void npcai_post_prop_noop(void) {

}

void npcai_post_leon_tex_swap(Re2Actor *actor) {

    u16 status_flags;

    if ((bitflag_test(&g_ex_costume_event_flags, 5) == 0) && (bitflag_test(&g_ex_costume_event_flags, NPC_EX_COSTUME_FLAG_ALT) == 0)) {
        status_flags = actor->status_flags;
        if (status_flags & NPC_STATUS_TEX_SWAP_A) {
            actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_A_CLR);
            t64rq_bind_secondary_tex_variant(actor, RE2_PTR_GET(actor->parts, Re2PartsWork), 1);
        }
    }
}

void npcai_post_claire_hair(void *actor) {
    ik_update_hair_chain_all(actor);
}

void npcai_post_static_noop(void) {

}

void npcai_init_actor(NpcPartnerAiActor *e, s32 anim_table, s32 anim_data) {


    Arr28 t1 = k_npc_init_scale_table;
    Arr2x28u t2 = k_npc_init_speed_table;
    Arr2x28s t3 = k_npc_init_radius_table;
    u16 hp;

    e->routine.s_word = RE2_RTN_MOVE_0;
    hp = t1.v[e->em_id - NPC_EM_ID_BASE];
    e->dmg_scale_c = 0;
    e->dmg_scale_b = 0;
    e->aux_timer = 0;
    e->dmg_scale_a = 0;
    e->invuln_flags = 0;
    RE2_PTR_SET(e->lock_target, void, e);
    RE2_PTR_SET(e->hit_col_ptr, void, e);
    e->anim_state.s_word = 0;
    e->init_scale = hp;
    skelanim_step_euler_keyframe(e, RE2_PTR(void, anim_table), RE2_PTR(void, anim_data), NPC_ANIM_SPEED_NORMAL);
    if (e->em_id != NPC_EM_ID_PROP) {
        Re2PartsWork *sub;
        e->aim_part_idx = 8;
        e->action_flags = 0;
        sub = &RE2_PTR_GET(e->parts, Re2PartsWork)[8];
        sub->cur_rot_z = NPC_HEAD_COL_SIZE;
        sub->ang_vel_x = NPC_HEAD_COL_SIZE;
        sub->ik_limit_c = NPC_HEAD_COL_DEPTH;
        sub->col_ofs_x = 0;
        sub->vel_y = 0;
        sub->ik_limit_d = NPC_HEAD_COL_HEIGHT;
        e->action_flags |= NPC_ACTION_FLAG_HEAD_COL;
    }
    e->ai_param = 1;
    e->col_ofs_x = 0;
    {
        s32 w = t2.v[0][e->em_id - NPC_EM_ID_BASE];
        e->col_ofs_y = 0;
        e->col_ofs_z = -w * NPC_COL_HEIGHT_SCALE;
    }
    e->col_half_x = t2.v[1][e->em_id - NPC_EM_ID_BASE];
    e->col_half_z = t2.v[0][e->em_id - NPC_EM_ID_BASE] * NPC_COL_HEIGHT_SCALE;
    e->col_half_y = t2.v[1][e->em_id - NPC_EM_ID_BASE];
    e->col_rx = t2.v[1][e->em_id - NPC_EM_ID_BASE];
    e->col_rz = t2.v[1][e->em_id - NPC_EM_ID_BASE];
    shadow_alloc_slot(&e->shadow_slot, 0, t3.v[0][e->em_id - NPC_EM_ID_BASE] | (t3.v[1][e->em_id - NPC_EM_ID_BASE] << 16), 0, &RE2_PTR_GET(e->parts, Re2PartsWork)->world_x.w);
    e->status.fields.status_flags.h |= NPC_STATUS_NO_COLLIDE;
    if (e->status.fields.status_flags.h & NPC_STATUS_IS_PARTNER) {
        ((Re2GameState *)g_game_state)->status_flg |= NPC_GAME_FLAG_PARTNER_ACTIVE;
        e->status.fields.status_flags.h &= ~NPC_STATUS_NO_COLLIDE;
    } else {
        e->status.fields.status_flags.h |= NPC_STATUS_CUTSCENE_IDLE;
        e->hp = -1;
        e->max_hp = -1;
        if (e->em_id == NPC_EM_ID_ADA || e->em_id == NPC_EM_ID_ADA_ALT || e->em_id == NPC_EM_ID_SHERRY || e->em_id == NPC_EM_ID_SHERRY_ALT) {
            ((Re2GameState *)g_game_state)->status_flg &= ~NPC_GAME_FLAG_PARTNER_ACTIVE;
        }
    }
    if (e->status.fields.status_flags.h & NPC_STATUS_CUTSCENE_IDLE) {
        e->routine.bytes.routine_0 = RE2_ROUTINE_FALL;
        e->routine.sbytes.routine_1 = 6;
    }
    RE2_FPTR_GET(k_npcai_init_actor_table[e->em_id - NPC_EM_ID_BASE], k_npcai_init_actor_table_PcFn)(e);
}

void npcai_init_irons(Re2Actor *actor) {

    Re2PartsWork *p;

    RE2_PTR_GET(actor->parts, Re2PartsWork)[15].flags = 0;
    if (actor->status_flags & NPC_STATUS_WEAPON_SWAP) {
        Re2PartsWork *base = RE2_PTR_GET(actor->parts, Re2PartsWork);
        Re2PartsWork *src = &base[15];
        p = &base[11];
        p->tex_param_0 = src->tex_param_0;
        p->tex_param_1 = src->tex_param_1;
        p->tex_param_2 = src->tex_param_2;
        p->tex_param_3 = src->tex_param_3;
        p->clut_x = src->clut_x;
        p->clut_y = src->clut_y;
        p->prim_ptr = src->prim_ptr;
        p->vtx_ptr = src->vtx_ptr;
        base[15].flags = 0;
        base[11].flags = 1;
    }
    {
        Re2PartsWork *base = RE2_PTR_GET(actor->parts, Re2PartsWork);
        p = &base[16];
        base[16].flags = 0;
        p->parent_mtx = base->parent_mtx;
        p->parent_part = base->parent_part;
        p->local_tx = base->local_tx;
        p->local_ty = base->local_ty;
        p->local_tz = base->local_tz;
        p->rot_x = 0;
        p->rot_y_5a = 0;
        p->rot_z = 0;
        gte_rot_matrix_yxz(&base[16].rot_x, &base[16].local_mtx);
    }
    t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0], 0);
    t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[9], 0);
    t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[10], 0);
    t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[12], 0);
    t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[13], 0);
    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b = 0;
    morph_anim_eval_part_and_bones(actor, p);
    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[16];
    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b = 0;
    morph_anim_eval_part_and_bones(actor, p);
    if (actor->status_flags & NPC_STATUS_TEX_SWAP_B) {
        if (((Re2GameState *)g_game_state)->opt_flags & 8) {
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b = FX_ONE;
            morph_anim_eval_part_and_bones(actor, p);
            {
                Re2PartsWork *base = RE2_PTR_GET(actor->parts, Re2PartsWork);
                base[16].flags |= 1;
                p = &base[16];
                RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b = FX_ONE;
                morph_anim_eval_part_and_bones(actor, p);
            }
        }
        npcai_irons_gore_tex_swap((Re2Actor *)actor);
    }
}

void npcai_init_irons_alt(Re2Actor *actor) {
    Re2PartsWork *src;
    Re2PartsWork *parts;
    Re2PartsWork *dst;

    RE2_PTR_GET(actor->parts, Re2PartsWork)[15].flags = 0;
    if (actor->status_flags & NPC_STATUS_WEAPON_SWAP) {
        parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
        src = &parts[15];
        dst = &parts[11];
        dst->tex_param_0 = src->tex_param_0;
        dst->tex_param_1 = src->tex_param_1;
        dst->tex_param_2 = src->tex_param_2;
        dst->tex_param_3 = src->tex_param_3;
        dst->clut_x = src->clut_x;
        dst->clut_y = src->clut_y;
        dst->prim_ptr = src->prim_ptr;
        dst->vtx_ptr = src->vtx_ptr;
        parts[15].flags = 0;
        parts[11].flags = 1;
    }
}

void npcai_init_ada(Re2Actor *actor) {

    Re2PartsWork *s;
    Re2PartsWork *p;

    if (actor->status_flags & NPC_STATUS_IS_PARTNER) {
        actor->status_flags |= NPC_STATUS_WEAPON_SWAP;
    }
    RE2_PTR_GET(actor->parts, Re2PartsWork)[15].flags = 0;
    if (actor->status_flags & NPC_STATUS_WEAPON_SWAP) {
        Re2PartsWork *v = RE2_PTR_GET(actor->parts, Re2PartsWork);
        actor->status_flags &= ~NPC_STATUS_WEAPON_SWAP;
        s = &v[15];
        p = &v[11];
        p->tex_param_0 = s->tex_param_0;
        p->tex_param_1 = s->tex_param_1;
        p->tex_param_2 = s->tex_param_2;
        p->tex_param_3 = s->tex_param_3;
        p->clut_x = s->clut_x;
        p->clut_y = s->clut_y;
        p->prim_ptr = s->prim_ptr;
        p->vtx_ptr = s->vtx_ptr;
        v[11].flags = 1;
        v[15].flags = 0;
    }
    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[16];
    s = RE2_PTR_GET(actor->parts, Re2PartsWork);
    s[16].flags = 0;
    RE2_PTR_SET(p->parent_mtx, void, s->world_mtx);
    p->local_tx = NPC_ADA_EXTRA_PART_X;
    RE2_PTR_SET(p->parent_part, void, s);
    p->local_ty = NPC_ADA_EXTRA_PART_Y;
    p->local_tz = 0;
    p->rot_x = 0;
    p->rot_y_5a = 0;
    p->rot_z = 0;
    p->col_ofs_x = 0;
    p->vel_y = 0;
    if (bitflag_test(&g_scenario_flags, NPC_SCEN_FLAG_ADA_BADGE) != 0) {
        s[16].flags = 1;
    }
    RE2_PTR_GET(actor->parts, Re2PartsWork)->flags |= NPC_PART_FLAG_SKIN_ROOT;
    RE2_FPTR_SET(actor->pre_render_cb, NpcRenderCbFn, (NpcRenderCbFn)partner_ai_pre_render_hook);
    RE2_FPTR_SET(actor->morph_cb, NpcRenderCbFn, partner_ai_post_render_noop);
    if (!(actor->status_flags & NPC_STATUS_SKIN_INIT)) {
        ((Re2GameState *)g_game_state)->morph_pool_ptr = RE2_PTR_ADDR(skin_init_torso_limb_joints(actor, RE2_PTR(void, ((Re2GameState *)g_game_state)->morph_pool_ptr)));
    }
    actor->status_flags |= NPC_STATUS_SKIN_INIT;
    if (((Re2GameState *)g_game_state)->status_flg & NPC_GAME_FLAG_PARTNER_ACTIVE) {
        RE2_PTR_SET(actor->hit_col_ptr, void, &g_player_actor);
        actor->routine.bytes.routine_0 = RE2_ROUTINE_MOVE;
        actor->ik_flg = 0;
        actor->routine.bytes.routine_1 = 0;
        actor->hp = ((Re2GameState *)g_game_state)->extra_flags;
        actor->max_hp = NPC_PARTNER_MAX_HP;
    }
    actor->ai_flags_2b8 = 0;
    actor->combat_timer = 0;
    actor->evade_angle = 0;
    actor->ai_sub_id = 0;
    actor->shoot_cooldown = 0;
    actor->anim_slot = 0;
}

void npcai_init_ben(Re2Actor *actor) {

    Re2PartsWork *base = RE2_PTR_GET(actor->parts, Re2PartsWork);
    Re2PartsWork *p = &base[15];
    Re2MorphWork *sub;

    p->flags = 0;
    p->parent_mtx = base->parent_mtx;
    p->parent_part = base->parent_part;
    p->local_tx = base->local_tx;
    p->local_ty = base->local_ty;
    p->local_tz = base->local_tz;
    p->rot_x = 0;
    p->rot_y_5a = 0;
    p->rot_z = 0;
    gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
    t64rq_bind_secondary_tex_variant(actor, RE2_PTR_GET(actor->parts, Re2PartsWork), 0);
    t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[9], 0);
    t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[12], 0);
    p = RE2_PTR_GET(actor->parts, Re2PartsWork);
    sub = RE2_PTR_GET(p->morph_weights, Re2MorphWork);
    sub->weight_a = 0;
    morph_anim_eval_part_and_bones(actor, p);
    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[15];
    sub = RE2_PTR_GET(p->morph_weights, Re2MorphWork);
    sub->weight_a = 0;
    morph_anim_eval_part_and_bones(actor, p);
    if (actor->status_flags & NPC_STATUS_TEX_SWAP_B) {
        if (((Re2GameState *)g_game_state)->opt_flags & 8) {
            p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            sub = RE2_PTR_GET(p->morph_weights, Re2MorphWork);
            sub->weight_a = FX_ONE;
            morph_anim_eval_part_and_bones(actor, p);
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[15];
            p->flags |= 1;
            sub = RE2_PTR_GET(p->morph_weights, Re2MorphWork);
            sub->weight_a = FX_ONE;
            morph_anim_eval_part_and_bones(actor, p);
        }
        actor->status_flags |= NPC_STATUS_TEX_SWAP_A;
    }
}

void npcai_init_sherry(Re2Actor *actor) {

    Re2PartsWork *s1;
    Re2PartsWork *s0;

    if (((Re2GameState *)g_game_state)->status_flg & NPC_GAME_FLAG_PARTNER_ACTIVE) {
        u16 hp;
        RE2_PTR_SET(actor->hit_col_ptr, void, &g_player_actor);
        actor->routine.bytes.routine_0 = RE2_ROUTINE_MOVE;
        actor->ik_flg = 0;
        actor->routine.bytes.routine_1 = 0;
        hp = ((Re2GameState *)g_game_state)->extra_flags;
        actor->max_hp = NPC_PARTNER_MAX_HP;
        actor->hp = hp;
    }
    s1 = RE2_PTR_GET(actor->parts, Re2PartsWork);
    actor->ai_flags_2b8 = 0;
    actor->combat_timer = 0;
    actor->evade_angle = 0;
    actor->ai_sub_id = 0;
    actor->shoot_cooldown = 0;
    actor->anim_slot = 0;
    s0 = &s1[15];
    s1[15].flags = 0;
    RE2_PTR_SET(s0->parent_mtx, void, s1->world_mtx);
    s0->local_tx = 8;
    RE2_PTR_SET(s0->parent_part, void, s1);
    s0->local_ty = NPC_SHERRY_PENDANT_Y;
    s0->local_tz = 0;
    s0->rot_x = 0;
    s0->rot_y_5a = 0;
    s0->rot_z = 0;
    gte_rot_matrix_yxz(&s1[15].rot_x, s1[15].local_mtx);
    s0->col_ofs_x = 0;
    s0->vel_y = 0;
    s1[15].flags |= NPC_PART_FLAG_PENDANT_IK;
    if (bitflag_test(&g_common_flags, NPC_COMMON_FLAG_PENDANT) != 0) {
        s1[15].flags |= 1;
    }
}

void npcai_init_annette_marvin(Re2Actor *actor) {
    Re2PartsWork *src;
    Re2PartsWork *parts;
    Re2PartsWork *dst;

    RE2_PTR_GET(actor->parts, Re2PartsWork)[15].flags = 0;
    if (actor->status_flags & NPC_STATUS_WEAPON_SWAP) {
        parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
        src = &parts[15];
        dst = &parts[11];
        dst->tex_param_0 = src->tex_param_0;
        dst->tex_param_1 = src->tex_param_1;
        dst->tex_param_2 = src->tex_param_2;
        dst->tex_param_3 = src->tex_param_3;
        dst->clut_x = src->clut_x;
        dst->clut_y = src->clut_y;
        dst->prim_ptr = src->prim_ptr;
        dst->vtx_ptr = src->vtx_ptr;
        parts[15].flags = 0;
        parts[11].flags = 1;
    }
}

void npcai_init_kendo_noop(void) {

}

void npcai_init_fade_npc(NpcPartnerAiActor *actor) {
    s32 i;
    Re2PartsWork *p;

    g_npcai_fade_prim_alpha = BYTE_MASK;
    RE2_PTR_GET(actor->shadow_slot, Re2ShadowSlot)->active = 0;
    if (actor->status.fields.status_flags.h & NPC_STATUS_WEAPON_SWAP) {
        Re2PartsWork *base = RE2_PTR_GET(actor->parts, Re2PartsWork);
        Re2PartsWork *src = &base[15];
        p = &base[11];
        p->tex_param_0 = src->tex_param_0;
        p->tex_param_1 = src->tex_param_1;
        p->tex_param_2 = src->tex_param_2;
        p->tex_param_3 = src->tex_param_3;
        p->clut_x = src->clut_x;
        p->clut_y = src->clut_y;
        p->prim_ptr = src->prim_ptr;
        p->vtx_ptr = src->vtx_ptr;
        src->flags = 0;
        p->flags = 1;
    }
    i = 7;
    if (actor->status.status_word & NPC_STATUS_FADE_INIT_MASK) {
        g_npcai_fade_prim_alpha = 0;
        actor->status.fields.status_flags.h &= NPC_STATUS_FADE_INIT_CLR;
        return;
    }
    do {
        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[k_npcai_fade_part_pairs[i - 1].part_idx];
#if defined(__mips__) || defined(_MIPS_SZPTR)
        ((void (*)(void *, s32))mirror_post_pass_noop)(&p->render_flags, 1);
#else
        mirror_post_pass_noop();
#endif
        p->organ_weight = 0;
        p->tint_color = 0;
        p->render_flags |= 2;
        i--;
    } while (i != 0);
}

void npcai_init_prop_actor(Re2Actor *actor) {
    RE2_PTR_GET(actor->parts, Re2PartsWork)->local_ty = 0;
    actor->ik_flg = 1;
    actor->routine.sbytes.routine_0 = RE2_ROUTINE_FALL;
    actor->head_part_idx = 0;
    actor->routine.sbytes.routine_1 = NPC_PROP_SUB_IDLE;
    actor->be_flg |= NPC_PROP_BE_FLAG_INIT;
}

void npcai_init_leon_noop(void) {

}

void npcai_init_leon_special(Re2Actor *actor) {

    RE2_PTR_GET(actor->parts, Re2PartsWork)->flags |= NPC_PART_FLAG_SKIN_ROOT;
    RE2_FPTR_SET(actor->pre_render_cb, NpcRenderCbFn, (NpcRenderCbFn)skin_draw_with_mirror_check);
    RE2_FPTR_SET(actor->morph_cb, NpcRenderCbFn, partner_ai_post_render_noop);
    if (!(actor->status_flags & NPC_STATUS_SKIN_INIT)) {
        ((Re2GameState *)g_game_state)->morph_pool_ptr = skin_init_passthrough(RE2_PTR_ADDR(actor), ((Re2GameState *)g_game_state)->morph_pool_ptr);
    }
    actor->ai_flags_2b8 = 0;
    actor->combat_timer = 0;
    actor->evade_angle = 0;
    actor->ai_sub_id = 0;
    actor->anim_slot = 0;
    actor->status_flags |= NPC_STATUS_SKIN_INIT;
}

void npcai_init_claire_ponytail(Re2Actor *actor) {
    Re2PartsWork *base = RE2_PTR_GET(actor->parts, Re2PartsWork);
    Re2PartsWork *tail = &base[15];

    tail[0].local_tx = NPC_CLAIRE_TAIL0_X;
    tail[0].local_ty = NPC_CLAIRE_TAIL0_Y;
    tail[0].local_tz = 0;
    tail[0].col_ofs_x = 0;
    tail[0].vel_y = 0;
    tail[0].rot_y_5a = 0;
    base[15].flags |= NPC_PART_FLAG_HAIR_CHAIN;
    tail[1].local_tx = NPC_CLAIRE_TAIL1_X;
    tail[1].local_ty = NPC_CLAIRE_TAIL1_Y;
    tail[2].local_tx = NPC_CLAIRE_TAIL2_X;
    tail[2].local_ty = NPC_CLAIRE_TAIL2_Y;
    tail[3].local_tx = -1;
    tail[3].local_ty = NPC_CLAIRE_TAIL3_Y;
    tail[1].local_tz = 0;
    tail[1].col_ofs_x = 0;
    tail[1].vel_y = 0;
    tail[1].rot_y_5a = 0;
    tail[2].local_tz = 0;
    tail[2].col_ofs_x = 0;
    tail[2].vel_y = 0;
    tail[2].rot_y_5a = 0;
    tail[3].local_tz = 0;
    tail[3].col_ofs_x = 0;
    tail[3].vel_y = 0;
    tail[3].rot_y_5a = 0;
    tail[1].flags |= NPC_PART_FLAG_HAIR_CHAIN;
    tail[2].flags |= NPC_PART_FLAG_HAIR_CHAIN;
    tail[3].flags |= NPC_PART_FLAG_HAIR_CHAIN;
}

void npcai_init_static_noop(void) {

}

void npcai_dispatch_damage_state(Re2Actor *actor, s32 anim_chunk, s32 anim_delta) {
    RE2_FPTR_GET(k_npcai_damage_state_table[actor->routine.bytes.routine_1], NpcStateFn)(actor, anim_chunk, anim_delta);
}

void npcai_dispatch_death_state(Re2Actor *actor, s32 anim_chunk, s32 anim_delta) {
    RE2_FPTR_GET(k_npcai_death_state_table[actor->routine.bytes.routine_1], NpcStateFn)(actor, anim_chunk, anim_delta);
}

void npcai_dispatch_dead_loop_state(Re2Actor *actor, s32 anim_chunk, s32 anim_delta) {
    RE2_FPTR_GET(k_npcai_dead_loop_state_table[actor->routine.bytes.routine_1], NpcStateFn)(actor, anim_chunk, anim_delta);
}

void npcai_unused_stub_a(void) {

}

void npcai_register_all_handlers(void) {

    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[0], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[1], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[2], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[3], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[4], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[5], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[6], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[7], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[8], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[9], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[10], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[11], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[12], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[13], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[14], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[15], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[16], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[17], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[18], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[19], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[20], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[21], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[22], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[23], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[24], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[25], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[26], NpcUpdateHandlerFn, npcai_update_actor);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->npc_handler_ptrs[27], NpcUpdateHandlerFn, npcai_update_actor);
}

void npcai_update_fade_parts(NpcPartnerAiActor *actor) {
    s32 fade_val;
    s32 alpha_val;
    s32 idx;
    Re2PartsWork *part;

    idx = 7;
    if (actor->status.fields.status_flags.h & NPC_STATUS_TEX_SWAP_B) {
        do {
            part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[k_npcai_fade_part_pairs[idx - 1].part_idx];
            if (part->organ_weight == 0) {
                fade_val = part->tint_color + NPC_FADE_RGB_INC;
                part->tint_color = fade_val;
                if ((fade_val & NPC_FADE_RGB_MASK) == NPC_FADE_RGB_PEAK) {
                    part->organ_weight = 1;
                }
            }
            if (part->organ_weight == 1) {
                fade_val = part->tint_color + NPC_FADE_RGB_DEC;
                part->tint_color = fade_val;
                if (!(fade_val & NPC_FADE_RGB_MASK)) {
                    part->organ_weight = 2;
                    actor->status.fields.status_flags.h &= NPC_STATUS_TEX_SWAP_B_CLR;
                    part->render_flags &= ~2;
                }
            }
            idx -= 1;
        } while (idx != 0);
        alpha_val = g_npcai_fade_prim_alpha - 2;
        g_npcai_fade_prim_alpha = alpha_val;
        if (alpha_val < 0) {
            g_npcai_fade_prim_alpha = 0;
        }
    }
}

void npcai_unused_stub_b(void) {

}

void npcai_kendo_clear_flag(Re2Actor *actor) {
    u16 status_flags = actor->status_flags;

    if (status_flags & NPC_STATUS_TEX_SWAP_A) {
        actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_A_CLR);
    }
}

void npcai_irons_alt_bloody_swap(Re2Actor *actor) {

    if (actor->status_flags & NPC_STATUS_TEX_SWAP_A) {
        Re2PartsWork *arr = RE2_PTR_GET(actor->parts, Re2PartsWork);
        Re2PartsWork *src = &arr[16];
        Re2PartsWork *dst = &arr[1];
        actor->status_flags &= NPC_STATUS_TEX_SWAP_A_CLR;
        dst->tex_param_0 = src->tex_param_0;
        dst->tex_param_1 = src->tex_param_1;
        dst->tex_param_2 = src->tex_param_2;
        dst->tex_param_3 = src->tex_param_3;
        dst->clut_x = src->clut_x;
        dst->clut_y = src->clut_y;
        dst->prim_ptr = src->prim_ptr;
        dst->vtx_ptr = src->vtx_ptr;
        if ((RE2_PTR_ADDR(dst) << 1) & 1U) { dst->flags = 0; }
        arr[16].flags = 0;
        RE2_PTR_GET(actor->parts, Re2PartsWork)[2].flags = 0;
        RE2_PTR_GET(actor->parts, Re2PartsWork)[3].flags = 0;
        RE2_PTR_GET(actor->parts, Re2PartsWork)[4].flags = 0;
        RE2_PTR_GET(actor->parts, Re2PartsWork)[5].flags = 0;
        do { RE2_PTR_GET(actor->parts, Re2PartsWork)[6].flags = 0; } while (0);
        RE2_PTR_GET(actor->parts, Re2PartsWork)[7].flags = 0;
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[8], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[9], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[10], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[12], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[13], 1);
    }
}

void npcai_ben_bloody_tex_swap(Re2Actor *actor) {

    u16 status_flags = actor->status_flags;

    if (status_flags & NPC_STATUS_TEX_SWAP_A) {
        actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_A_CLR);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[9], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[8], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[12], 1);
    }
}

void npcai_annette_bloody_tex_swap(Re2Actor *actor) {

    u16 status_flags = actor->status_flags;

    if (status_flags & NPC_STATUS_TEX_SWAP_A) {
        actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_A_CLR);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[12], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[9], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[8], 1);
    }
}

void npcai_marvin_bloody_tex_swap(Re2Actor *actor) {

    u16 status_flags = actor->status_flags;

    if (status_flags & NPC_STATUS_TEX_SWAP_A) {
        actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_A_CLR);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[12], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[9], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[1], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[2], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[5], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[10], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[13], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[8], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0], 1);
    }
}

void npcai_irons_gore_tex_swap(Re2Actor *actor) {


    if (((Re2GameState *)g_game_state)->opt_flags & NPC_OPT_GORE_TEX_MASK) {
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[8], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[9], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[10], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[12], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[13], 1);
    }
}

void npcai_ada_tex_swap_flag100(Re2Actor *actor) {

    u16 status_flags = actor->status_flags;

    if (status_flags & NPC_STATUS_TEX_SWAP_A) {
        actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_A_CLR);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[8], 1);
    }
}

void npcai_ada_tex_swap_flag200(Re2Actor *actor) {

    u16 status_flags = actor->status_flags;

    if (status_flags & NPC_STATUS_TEX_SWAP_B) {
        actor->status_flags = (u16)(status_flags & NPC_STATUS_TEX_SWAP_B_CLR);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0], 1);
        t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[8], 1);
    }
}

void npcai_unused_stub_c(void) {

}

s32 npcai_dispatch_special_event(Re2Actor *actor, s32 anim_table, s32 anim_data) {
    return RE2_FPTR_GET(k_npcai_special_event_table[actor->id - NPC_EM_ID_BASE][actor->routine.bytes.routine_1], k_npcai_special_event_table_PcFn)(actor, anim_table, anim_data);
}

extern __inline__ void call_66288(Re2Actor *actor, Re2PartsWork *p) {
    call_66288(actor, p);
}

enum NpcChestburstStep {
    NPC_CHESTBURST_INIT      = 0,
    NPC_CHESTBURST_PLAY_ANIM = 1,
    NPC_CHESTBURST_HOLD_INIT = 2,
    NPC_CHESTBURST_HOLD_WAIT = 3,
    NPC_CHESTBURST_DONE      = 4
};

void npcai_irons_chestburst_seq(Re2Actor *actor) {

    Vec3s fx_ofs;
    s32 s3 = actor->extra_anim_hdr;
    s32 s4 = actor->extra_anim_bank;
    Re2PartsWork *p;

    switch (actor->routine.bytes.routine_2) {
        case NPC_CHESTBURST_INIT:
            actor->anim_state.s_word = NPC_ANIM_FLAGS_BLEND;
            actor->routine.bytes.routine_2 = 1;
            if (((Re2GameState *)g_game_state)->opt_flags & 8) {
                RE2_PTR_GET(actor->parts, Re2PartsWork)[16].flags |= 1;
                p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
                RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b = NPC_BURST_MORPH_INIT;
                call_66288(actor, p);
                p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[16];
                RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b = NPC_BURST_MORPH_INIT;
                call_66288(actor, p);
            }
            {
                void *pos;
                p = RE2_PTR_GET(actor->parts, Re2PartsWork);
                fx_ofs.x = NPC_BURST_ESP_X_A;
                fx_ofs.y = -NPC_BURST_ESP_Y_A;
                fx_ofs.z = -NPC_BURST_ESP_Z;
                pos = p->world_mtx;
                esp_spawn_basic(NPC_ESP_BURST_BLOOD_A, actor->rot_y.s, pos, &fx_ofs);
                fx_ofs.x = NPC_BURST_ESP_X_B;
                fx_ofs.y = -NPC_BURST_ESP_Y_B;
                fx_ofs.z = -NPC_BURST_ESP_Z;
                esp_spawn_basic(NPC_ESP_BURST_BLOOD_A, actor->rot_y.s + ANGLE_180, pos, &fx_ofs);
            }
            actor->timer = 0;
            actor->swing_mode = 5;
            actor->swing_hit_flg = 0;
            RE2_PTR_GET(actor->parts, Re2PartsWork)[9].flags |= NPC_PART_FLAG_BURST_LOCK;
            RE2_PTR_GET(actor->parts, Re2PartsWork)[10].flags |= NPC_PART_FLAG_BURST_LOCK;
            RE2_PTR_GET(actor->parts, Re2PartsWork)[11].flags |= NPC_PART_FLAG_BURST_LOCK;
        case NPC_CHESTBURST_PLAY_ANIM:
            if (actor->anim_state.bytes.routine_1 < NPC_BURST_FRAME_SPRAY_END_U) {
                if (!(actor->anim_state.bytes.routine_1 & 3)) {
                    void *pos;
                    p = RE2_PTR_GET(actor->parts, Re2PartsWork);
                    fx_ofs.x = NPC_BURST_ESP_X_A;
                    fx_ofs.y = actor->timer * NPC_BURST_ESP_Y_STEP_A - NPC_BURST_ESP_Y_A;
                    fx_ofs.z = actor->timer * NPC_BURST_ESP_Z_STEP - NPC_BURST_ESP_Z;
                    pos = p->world_mtx;
                    esp_spawn_basic(NPC_ESP_BURST_SPRAY_A, actor->rot_y.s, pos, &fx_ofs);
                    fx_ofs.x = NPC_BURST_ESP_X_C;
                    fx_ofs.y = actor->timer * NPC_BURST_ESP_Y_STEP_B - NPC_BURST_ESP_Y_B;
                    fx_ofs.z = actor->timer * NPC_BURST_ESP_Z_STEP - NPC_BURST_ESP_Z;
                    esp_spawn_basic(NPC_ESP_BURST_SPRAY_B, actor->rot_y.s + ANGLE_180, pos, &fx_ofs);
                    actor->timer++;
                }
                if (actor->anim_state.bytes.routine_1 < NPC_BURST_FRAME_SPRAY_END_U) {
                    if (((Re2GameState *)g_game_state)->opt_flags & 8) {
                        if (actor->swing_mode >= 4) {
                            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
                            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b += NPC_BURST_MORPH_STEP_BIG;
                            call_66288(actor, p);
                            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[16];
                            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b += NPC_BURST_MORPH_STEP_BIG;
                            call_66288(actor, p);
                        } else {
                            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
                            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b -= NPC_BURST_MORPH_STEP_SUB;
                            call_66288(actor, p);
                            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[16];
                            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b -= NPC_BURST_MORPH_STEP_SUB;
                            call_66288(actor, p);
                        }
                    }
                    actor->swing_mode--;
                    if (actor->swing_mode == -1) {
                        actor->swing_mode = 5;
                    }
                }
            }
            if (actor->anim_state.bytes.routine_1 == NPC_BURST_FRAME_TEX_TORSO) {
                if (((Re2GameState *)g_game_state)->opt_flags & NPC_OPT_GORE_TEX_MASK) {
                    t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0], 1);
                }
            }
            if (actor->anim_state.bytes.routine_1 == NPC_BURST_FRAME_TEX_LIMBS && (((Re2GameState *)g_game_state)->opt_flags & NPC_OPT_GORE_TEX_MASK)) {
                t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[8], 1);
                t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[9], 1);
                t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[10], 1);
                t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[12], 1);
                t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[13], 1);
            }
            if (actor->anim_state.bytes.routine_1 >= NPC_BURST_FRAME_MORPH_END_U && actor->swing_hit_flg == 0 && (((Re2GameState *)g_game_state)->opt_flags & 8)) {
                p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
                RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b += NPC_BURST_MORPH_STEP_BIG;
                if (RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b >= NPC_BURST_MORPH_OVER_MAX) {
                    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b = FX_ONE;
                    actor->swing_hit_flg = 1;
                }
                call_66288(actor, p);
                p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[16];
                RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b += NPC_BURST_MORPH_STEP_BIG;
                if (RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b >= NPC_BURST_MORPH_OVER_MAX) {
                    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b = FX_ONE;
                }
                call_66288(actor, p);
            }
            if (actor->anim_state.bytes.routine_1 >= NPC_BURST_FRAME_GUSH_START_U && actor->anim_state.bytes.routine_1 < NPC_BURST_FRAME_GUSH_END_U && !(actor->anim_state.bytes.routine_1 & 3)) {
                esp_spawn_basic(NPC_ESP_BURST_GUSH, actor->rot_y.s, RE2_PTR_GET(actor->parts, Re2PartsWork)[0].world_mtx, NULL);
            }
            if (actor->anim_state.bytes.routine_1 == NPC_BURST_FRAME_EVT_ADV) {
                RE2_PTR_GET(((Re2GameState *)g_game_state)->tentacle_0, Re2Actor)->routine.bytes.routine_2 = 5;
            }
            actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, s3), RE2_PTR(void, s4), NPC_ANIM_SPEED_NORMAL);
            break;
        case NPC_CHESTBURST_HOLD_INIT:
            actor->timer = NPC_BURST_HOLD_INIT;
            actor->routine.bytes.routine_2 = 3;
        case NPC_CHESTBURST_HOLD_WAIT:
            if (actor->timer == NPC_BURST_HOLD_EVT_TICK) {
                RE2_PTR_GET(((Re2GameState *)g_game_state)->tentacle_0, Re2Actor)->routine.bytes.routine_2++;
            }
            if (((Re2GameState *)g_game_state)->opt_flags & 8) {
                if (actor->timer >= NPC_BURST_HOLD_PULSE1_LO && actor->timer < NPC_BURST_HOLD_EVT_TICK) {
                    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
                    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b += NPC_BURST_MORPH_HOLD_INC;
                    call_66288(actor, p);
                    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[16];
                    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b += NPC_BURST_MORPH_HOLD_INC;
                    call_66288(actor, p);
                }
                if (actor->timer >= NPC_BURST_HOLD_PULSE2_LO && actor->timer < NPC_BURST_HOLD_PULSE2_HI) {
                    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
                    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b -= NPC_BURST_MORPH_STEP_BIG;
                    call_66288(actor, p);
                    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[16];
                    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b -= NPC_BURST_MORPH_STEP_BIG;
                    call_66288(actor, p);
                }
                if (actor->timer >= NPC_BURST_HOLD_PULSE3_LO && actor->timer < NPC_BURST_HOLD_PULSE3_HI) {
                    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
                    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b += NPC_BURST_MORPH_STEP_SUB;
                    call_66288(actor, p);
                    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[16];
                    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b += NPC_BURST_MORPH_STEP_SUB;
                    call_66288(actor, p);
                }
                if (actor->timer >= NPC_BURST_HOLD_PULSE4_LO && actor->timer < NPC_BURST_HOLD_PULSE4_HI) {
                    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
                    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b -= NPC_BURST_MORPH_HOLD_DEC;
                    call_66288(actor, p);
                    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[16];
                    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b -= NPC_BURST_MORPH_HOLD_DEC;
                    call_66288(actor, p);
                }
            }
            if ((u16)actor->timer >= NPC_BURST_HOLD_DRIP_LO_U && (u16)actor->timer < NPC_BURST_HOLD_DRIP_HI_U && !(actor->timer & 7)) {
                esp_spawn_basic(NPC_ESP_BURST_DRIP, actor->rot_y.s, RE2_PTR_GET(actor->parts, Re2PartsWork)[0].world_mtx, NULL);
            }
            actor->timer--;
            if (actor->timer == -1) {
                actor->routine.bytes.routine_2 = 4;
                RE2_PTR_GET(((Re2GameState *)g_game_state)->tentacle_0, Re2Actor)->routine.bytes.routine_2++;
            }
            break;
        case NPC_CHESTBURST_DONE:
            break;
    }
}

void npcai_ben_chestburst_seq(Re2Actor *actor) {

    Vec16 v;
    s32 s3 = actor->extra_anim_hdr;
    s32 s4 = actor->extra_anim_bank;
    Re2PartsWork *p;

    switch (actor->routine.bytes.routine_2) {
    case NPC_CHESTBURST_INIT: {
        void *p38;
        actor->anim_state.s_word = NPC_ANIM_FLAGS_BLEND;
        actor->routine.bytes.routine_2 = 1;
        if (((Re2GameState *)g_game_state)->opt_flags & 8) {
            RE2_PTR_GET(actor->parts, Re2PartsWork)[15].flags |= 1;
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a = NPC_BURST_MORPH_INIT;
            morph_anim_eval_part_and_bones(actor, p);
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[15];
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a = NPC_BURST_MORPH_INIT;
            morph_anim_eval_part_and_bones(actor, p);
        }
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        p38 = p->world_mtx;
        v.x = NPC_BURST_ESP_X_A;
        v.y = -NPC_BURST_ESP_Y_A;
        v.z = -NPC_BURST_ESP_Z;
        esp_spawn_basic(NPC_ESP_BURST_BLOOD_A, actor->rot_y.s, p38, &v);
        v.x = NPC_BURST_ESP_X_B;
        v.y = -NPC_BURST_ESP_Y_B;
        v.z = -NPC_BURST_ESP_Z;
        esp_spawn_basic(NPC_ESP_BURST_BLOOD_A, actor->rot_y.s + ANGLE_180, p38, &v);
        actor->timer = 0;
        actor->swing_mode = 5;
        actor->swing_hit_flg = 0;
    }
    case NPC_CHESTBURST_PLAY_ANIM:
        if (actor->anim_state.bytes.routine_1 < NPC_BURST_FRAME_SPRAY_END) {
            if (!(actor->anim_state.bytes.routine_1 & 3)) {
                void *p38;
                p = RE2_PTR_GET(actor->parts, Re2PartsWork);
                p38 = p->world_mtx;
                v.x = NPC_BURST_ESP_X_A;
                v.y = actor->timer * NPC_BURST_ESP_Y_STEP_A - NPC_BURST_ESP_Y_A;
                v.z = actor->timer * NPC_BURST_ESP_Z_STEP - NPC_BURST_ESP_Z;
                esp_spawn_basic(NPC_ESP_BURST_SPRAY_A, actor->rot_y.s, p38, &v);
                v.x = NPC_BURST_ESP_X_C;
                v.y = actor->timer * NPC_BURST_ESP_Y_STEP_B - NPC_BURST_ESP_Y_B;
                v.z = actor->timer * NPC_BURST_ESP_Z_STEP - NPC_BURST_ESP_Z;
                esp_spawn_basic(NPC_ESP_BURST_SPRAY_B, actor->rot_y.s + ANGLE_180, p38, &v);
                actor->timer++;
            }
            if (actor->anim_state.bytes.routine_1 < NPC_BURST_FRAME_SPRAY_END) {
                if (((Re2GameState *)g_game_state)->opt_flags & 8) {
                    if (actor->swing_mode >= 4) {
                        Re2MorphWork *s;
                        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
                        RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a += NPC_BURST_MORPH_STEP_BIG;
                        morph_anim_eval_part_and_bones(actor, p);
                        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[15];
                        s = RE2_PTR_GET(p->morph_weights, Re2MorphWork);
                        s->weight_a += NPC_BURST_MORPH_STEP_BIG;
                        morph_anim_eval_part_and_bones(actor, p);
                    } else {
                        Re2MorphWork *s;
                        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
                        RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a -= NPC_BURST_MORPH_STEP_SUB;
                        morph_anim_eval_part_and_bones(actor, p);
                        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[15];
                        s = RE2_PTR_GET(p->morph_weights, Re2MorphWork);
                        s->weight_a -= NPC_BURST_MORPH_STEP_SUB;
                        morph_anim_eval_part_and_bones(actor, p);
                    }
                }
                if (--actor->swing_mode == -1) {
                    actor->swing_mode = 5;
                }
            }
        }
        if (actor->anim_state.bytes.routine_1 == NPC_BURST_FRAME_TEX_TORSO) {
            if (((Re2GameState *)g_game_state)->opt_flags & NPC_OPT_GORE_TEX_MASK) {
                t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[9], 1);
                t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[0], 1);
            }
        }
        if (actor->anim_state.bytes.routine_1 == NPC_BURST_FRAME_TEX_LIMBS && (((Re2GameState *)g_game_state)->opt_flags & NPC_OPT_GORE_TEX_MASK)) {
            t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[8], 1);
            t64rq_bind_secondary_tex_variant(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[12], 1);
        }
        if (actor->anim_state.bytes.routine_1 >= NPC_BURST_FRAME_MORPH_END && actor->swing_hit_flg == 0 && (((Re2GameState *)g_game_state)->opt_flags & 8)) {
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a += NPC_BURST_MORPH_STEP_BIG;
            if (RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a > FX_ONE) {
                RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a = FX_ONE;
                actor->swing_hit_flg = 1;
            }
            morph_anim_eval_part_and_bones(actor, p);
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[15];
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a += NPC_BURST_MORPH_STEP_BIG;
            if (RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a > FX_ONE) {
                RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a = FX_ONE;
            }
            morph_anim_eval_part_and_bones(actor, p);
        }
        if (actor->anim_state.bytes.routine_1 >= NPC_BURST_FRAME_GUSH_START && actor->anim_state.bytes.routine_1 <= NPC_BURST_FRAME_GUSH_LAST && !(actor->anim_state.bytes.routine_1 & 3)) {
            esp_spawn_basic(NPC_ESP_BURST_GUSH, actor->rot_y.s, RE2_PTR_GET(actor->parts, Re2PartsWork)[0].world_mtx, NULL);
        }
        if (actor->anim_state.bytes.routine_1 == NPC_BURST_FRAME_EVT_ADV) {
            RE2_PTR_GET(((Re2GameState *)g_game_state)->tentacle_0, Re2Actor)->routine.bytes.routine_2 = 5;
        }
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, s3), RE2_PTR(void, s4), NPC_ANIM_SPEED_NORMAL);
        break;
    case NPC_CHESTBURST_HOLD_INIT:
        actor->timer = NPC_BURST_HOLD_INIT;
        actor->routine.bytes.routine_2 = 3;
    case NPC_CHESTBURST_HOLD_WAIT:
    case NPC_CHESTBURST_DONE:
        break;
    }
}

enum NpcFollowGoalMode {
    NPC_FOLLOW_GOAL_NEAR_OFFSET = 0,
    NPC_FOLLOW_GOAL_KEEP_SAVED  = 1,
    NPC_FOLLOW_GOAL_ALT_OFFSET  = 2
};

void npcai_update_follow_goal(NpcPartnerAiActor *actor) {

    Vec32 route_goal;
    Re2SVec offset_pos;
    s32 idx;
    s32 dx, dz;

    idx = 0;
    if (actor->em_id == NPC_EM_ID_SHERRY || actor->em_id == NPC_EM_ID_SHERRY_ALT) {
        idx = 1;
    }
    if (!(((Re2GameState *)g_game_state)->status_flg & NPC_GAME_FLAG_PARTNER_ACTIVE) || actor != RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], NpcPartnerAiActor)) {
        route_goal.x = actor->follow_x;
        route_goal.z = actor->follow_z;
        route_goal.y = 0;
        blk_path_update_enemy_route(actor, &route_goal, 0, 0);
        return;
    }
    switch (actor->partner_flags.u & 3) {
    case NPC_FOLLOW_GOAL_NEAR_OFFSET:
        partner_ai_pick_closer_offset(k_npcai_follow_goal_offsets[idx].a0, k_npcai_follow_goal_offsets[idx].a1, k_npcai_follow_goal_offsets[idx].a2, &offset_pos);
        actor->follow_goal_x = route_goal.x = offset_pos.vx;
        route_goal.y = offset_pos.vy;
        actor->follow_goal_z = route_goal.z = offset_pos.vz;
        break;
    case NPC_FOLLOW_GOAL_KEEP_SAVED:
        route_goal.x = actor->follow_goal_x;
        route_goal.y = 0;
        route_goal.z = actor->follow_goal_z;
        break;
    case NPC_FOLLOW_GOAL_ALT_OFFSET:
        partner_ai_pick_closer_offset(k_npcai_follow_goal_offsets[idx].b0, k_npcai_follow_goal_offsets[idx].b1, k_npcai_follow_goal_offsets[idx].b2, &offset_pos);
        actor->follow_goal_x = route_goal.x = offset_pos.vx;
        route_goal.y = offset_pos.vy;
        actor->follow_goal_z = route_goal.z = offset_pos.vz;
        break;
    }
    if (blk_path_find_zone_at_pos((s16)route_goal.x, (s16)route_goal.z) == INVALID_IDX_U8) {
        actor->follow_goal_x = ((Re2GameState *)g_game_state)->player_pos_x.w;
        actor->follow_goal_z = ((Re2GameState *)g_game_state)->player_pos_z.w;
        route_goal.x = ((Re2GameState *)g_game_state)->player_pos_x.w;
        route_goal.z = ((Re2GameState *)g_game_state)->player_pos_z.w;
    }
    blk_path_update_enemy_route(actor, &route_goal, 0, 0);
    dx = actor->x - actor->follow_goal_x;
    dz = actor->z - actor->follow_goal_z;
    RE2_PTR_SET(actor->hit_col_ptr, void, &g_player_actor);
    actor->tactic_state.s = gte_sqrt_u32(dx * dx + dz * dz);
}

void npcai_dispatch_partner_ai(Re2Actor *actor, s32 anim_table, s32 anim_data) {
    u8 cooldown;
    u8 sub_id;
    u8 em_id;

    if (actor->move_flags & NPC_MOVE_FLAG_BLOCKED) {
        sub_id = (actor->ai_sub_id + 1) & BIT_MASK_7;
        actor->ai_sub_id = sub_id;
        if (sub_id >= NPC_STUCK_COUNT_THRESH_U) {
            actor->ai_sub_id = (u8)(sub_id | NPC_AI_SUB_STUCK_BIT);
        }
    } else {
        actor->ai_sub_id = 0U;
    }
    cooldown = actor->shoot_cooldown;
    if (cooldown != 0) {
        actor->shoot_cooldown = (u8)(cooldown - 1);
    }
    em_id = actor->id;
    if ((em_id == NPC_EM_ID_SHERRY) || (em_id == NPC_EM_ID_SHERRY_ALT)) {
        sherryai_eval_tactics_and_run(actor, anim_table, anim_data);
        return;
    }
    adaai_eval_tactics_and_run((NpcPartnerAiActor *)actor, anim_table, anim_data);
}

void npcai_unused_stub_d(void) {

}

void adaai_eval_tactics_and_run(NpcPartnerAiActor *actor, s32 anim_table, s32 anim_data) {
    u8 prev;
    partner_ai_scan_nearest_enemies(actor);
    if (g_partner_ai_tactic_eval_timer == 0) {
        prev = actor->status.fields.status_flags.b.lo & BIT_MASK_4;
        actor->status.fields.status_flags.h &= NPC_STATUS_TACTIC_CLR;
        actor->status.fields.status_flags.h |= partner_ai_classify_threat_state(actor, ADA_THREAT_SCAN_RANGE);
        actor->partner_flags.u &= ADA_PFLAG_CHANGED_CLR;
        if (prev != (actor->status.fields.status_flags.h & BIT_MASK_4)) {
            actor->partner_flags.u &= ADA_PFLAG_GOAL_AND_CHG_CLR;
            actor->partner_flags.u = (actor->partner_flags.u | k_adaai_tactic_flags_table[actor->status.fields.status_flags.h & BIT_MASK_4]) | ADA_PFLAG_TACTIC_CHANGED;
        }
        g_partner_ai_tactic_eval_timer = ADA_TACTIC_EVAL_INTERVAL;
    } else {
        g_partner_ai_tactic_eval_timer--;
    }
    RE2_FPTR_GET(k_adaai_tactic_dispatch_table[actor->status.fields.status_flags.h & BIT_MASK_4], k_adaai_tactic_dispatch_table_PcFn)(actor, anim_table, anim_data);
}

void adaai_tactic_no_enemy(Re2Actor *actor, s32 anim_table, s32 anim_data) {

    RE2_FPTR_GET(k_adaai_act_no_enemy_table[actor->routine.bytes.routine_1], k_adaai_act_no_enemy_table_PcFn)(actor);
    RE2_FPTR_GET(k_partner_ai_anim_state_table[actor->routine.bytes.routine_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_one_near_front(Re2Actor *actor, s32 anim_table, s32 anim_data) {

    RE2_FPTR_GET(k_adaai_act_one_near_front_table[actor->routine.bytes.routine_1], k_adaai_act_one_near_front_table_PcFn)(actor);
    RE2_FPTR_GET(k_partner_ai_anim_state_table[actor->routine.bytes.routine_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_one_far_pl_front(Re2Actor *actor, s32 anim_table, s32 anim_data) {

    RE2_FPTR_GET(k_adaai_act_one_far_pl_front_table[actor->routine.bytes.routine_1], k_adaai_act_one_far_pl_front_table_PcFn)(actor);
    RE2_FPTR_GET(k_partner_ai_anim_state_table[actor->routine.bytes.routine_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_one_near_back(Re2Actor *actor, s32 anim_table, s32 anim_data) {

    RE2_FPTR_GET(k_adaai_act_one_near_back_table[actor->routine.bytes.routine_1], Fn1)(actor);
    RE2_FPTR_GET(k_partner_ai_anim_state_table[actor->routine.bytes.routine_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_one_far_pl_back(Re2Actor *actor, s32 anim_table, s32 anim_data) {

    RE2_FPTR_GET(k_adaai_act_one_far_pl_back_table[actor->routine.bytes.routine_1], k_adaai_act_one_far_pl_back_table_PcFn)(actor);
    RE2_FPTR_GET(k_partner_ai_anim_state_table[actor->routine.bytes.routine_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_multi_near_front(Re2Actor *actor, s32 anim_table, s32 anim_data) {

    RE2_FPTR_GET(k_adaai_act_multi_near_front_table[actor->routine.bytes.routine_1], k_adaai_act_multi_near_front_table_PcFn)(actor);
    RE2_FPTR_GET(k_partner_ai_anim_state_table[actor->routine.bytes.routine_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_multi_far_pl_front(Re2Actor *actor, s32 anim_table, s32 anim_data) {

    RE2_FPTR_GET(k_adaai_act_multi_far_pl_front_table[actor->routine.bytes.routine_1], k_adaai_act_multi_far_pl_front_table_PcFn)(actor);
    RE2_FPTR_GET(k_partner_ai_anim_state_table[actor->routine.bytes.routine_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_multi_near_back(Re2Actor *actor, s32 anim_table, s32 anim_data) {

    RE2_FPTR_GET(k_adaai_act_multi_near_back_table[actor->routine.bytes.routine_1], Fn1)(actor);
    RE2_FPTR_GET(k_partner_ai_anim_state_table[actor->routine.bytes.routine_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_multi_far_pl_back(Re2Actor *actor, s32 anim_table, s32 anim_data) {

    RE2_FPTR_GET(k_adaai_act_multi_far_pl_back_table[actor->routine.bytes.routine_1], k_adaai_act_multi_far_pl_back_table_PcFn)(actor);
    RE2_FPTR_GET(k_partner_ai_anim_state_table[actor->routine.bytes.routine_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_multi_near_both(Re2Actor *actor, s32 anim_table, s32 anim_data) {

    RE2_FPTR_GET(k_adaai_act_multi_near_both_table[actor->routine.bytes.routine_1], k_adaai_act_multi_near_both_table_PcFn)(actor);
    RE2_FPTR_GET(k_partner_ai_anim_state_table[actor->routine.bytes.routine_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_tactic_multi_far_pl_both(Re2Actor *actor, s32 anim_table, s32 anim_data) {

    RE2_FPTR_GET(k_adaai_act_multi_far_pl_both_table[actor->routine.bytes.routine_1], k_adaai_act_multi_far_pl_both_table_PcFn)(actor);
    RE2_FPTR_GET(k_partner_ai_anim_state_table[actor->routine.bytes.routine_1], Fn3)(actor, anim_table, anim_data);
}

void adaai_try_aim_ground_target(Re2Actor *actor, s32 tactic_flags) {

    Re2Actor *target;
    u16 status_flags;

    target = RE2_PTR_GET(g_partner_ai_nearest_enemies, void);
    if (actor->shoot_cooldown == 0) {
        if ((tactic_flags & BIT_MASK_4) == ADA_TACTIC_MULTI_FAR_BOTH) {
            target = partner_ai_pick_best_front_enemy(actor);
            if (target == NULL) {
                return;
            }
            if ((target->hp < 0) || (target->status_flags & NPC_TARGET_STATUS_PRONE)) {
                target = partner_ai_pick_alternate_enemy(actor, target);
            }
        }
        if ((target != NULL) && (target->hp >= 0)) {
            status_flags = target->status_flags;
            if (!(status_flags & NPC_TARGET_STATUS_PRONE)) {
                actor->routine.s_word = ADA_RTN_AIM_SHOOT;
                RE2_PTR_SET(actor->target_actor, void, target);
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL;
            } else if ((status_flags & 1) && (target->be_flg & NPC_TARGET_BE_FLAG_LOW)) {
                actor->routine.s_word = ADA_RTN_AIM_SHOOT;
                RE2_PTR_SET(actor->target_actor, void, target);
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN;
            }
        }
    }
}

void adaai_try_aim_primary_or_second(Re2Actor *actor) {

    Re2Actor *target;
    u16 status_flags;
    u16 dist;

    target = RE2_PTR_GET(g_partner_ai_nearest_enemies, void);
    if (actor->shoot_cooldown == 0) {
        if ((target != NULL) && (target->hp >= 0)) {
            status_flags = target->status_flags;
            if (status_flags & NPC_TARGET_STATUS_PRONE) {
                if ((status_flags & 1) && (target->be_flg & NPC_TARGET_BE_FLAG_LOW)) {
                    actor->routine.s_word = ADA_RTN_AIM_SHOOT;
                    RE2_PTR_SET(actor->target_actor, void, target);
                    actor->target_dist = (u16)((actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN);
                }
                goto check_second_enemy;
            }
            goto engage_enemy;
        }
check_second_enemy:
        target = RE2_PTR_GET(g_partner_ai_second_enemy_ptr, void);
        dist = g_partner_ai_second_enemy_dist;
        if ((target != NULL) && (target->hp >= 0) && !(target->status_flags & NPC_TARGET_STATUS_PRONE) && (dist < ADA_THREAT_SCAN_RANGE_U)) {
engage_enemy:
            actor->routine.s_word = ADA_RTN_AIM_SHOOT;
            RE2_PTR_SET(actor->target_actor, void, target);
            actor->target_dist = (u16)((actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL);
        }
    }
}

void adaai_try_aim_elevated_target(Re2Actor *actor, s32 tactic_flags) {

    Re2Actor *target = RE2_PTR_GET(g_partner_ai_nearest_enemies, void);
    u32 dist = g_partner_ai_nearest_dists;

    if ((tactic_flags & BIT_MASK_4) == ADA_TACTIC_MULTI_FAR_BOTH) {
        target = partner_ai_pick_best_front_enemy(actor);
        if (target != NULL && target->hp < 0) {
            target = partner_ai_pick_alternate_enemy(actor, target);
        }
    }
    if (target != NULL) {
        s16 dy = target->pos_y.u.lo - actor->pos_y.u.lo;
        if (target->hp >= 0 && dist < ADA_DIST_EVADE_NEAR) {
            if (dy > ADA_ELEV_DY_MIN) {
                if (dy < ADA_ELEV_DY_MAX) {
                    actor->routine.s_word = ADA_RTN_AIM_SHOOT;
                    RE2_PTR_SET(actor->target_actor, struct Re2Actor, target);
                    actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL;
                    if (dy < ADA_ELEV_DY_UP_MAX && dy > ADA_ELEV_DY_MIN) {
                        actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_UP;
                    }
                    if (dy > ADA_ELEV_DY_DOWN_MIN && dy < ADA_ELEV_DY_MAX) {
                        actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN;
                    }
                }
            }
        }
    }
}

void adaai_try_aim_elevated_pair(Re2Actor *actor) {

    Re2Actor *p;
    s16 dy;
    u16 dist;

    p = RE2_PTR_GET(g_partner_ai_nearest_enemies, void);
    if (p != (void *)0) {
        dy = p->pos_y.s.lo - actor->pos_y.s.lo;
        if (p->hp >= 0 && !(p->status_flags & NPC_TARGET_STATUS_PRONE) && dy > ADA_ELEV_DY_MIN && dy < ADA_ELEV_DY_MAX) {
            actor->routine.s_word = ADA_RTN_AIM_SHOOT;
            RE2_PTR_SET(actor->target_actor, struct Re2Actor, p);
            actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL;
            dy = p->pos_y.s.lo - actor->pos_y.s.lo;
            if (dy < ADA_ELEV_DY_UP_MAX && dy > ADA_ELEV_DY_MIN) {
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_UP;
            }
            if (dy > ADA_ELEV_DY_DOWN_MIN && dy < ADA_ELEV_DY_MAX) {
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN;
            }
            return;
        }
    }
    p = RE2_PTR_GET(g_partner_ai_second_enemy_ptr, void);
    dist = g_partner_ai_second_enemy_dist;
    if (p != (void *)0) {
        dy = p->pos_y.s.lo - actor->pos_y.s.lo;
        if (p->hp >= 0 && !(p->status_flags & NPC_TARGET_STATUS_PRONE) && dist < ADA_DIST_AIM_NEAR && dy > ADA_ELEV_DY_MIN && dy < ADA_ELEV_DY_MAX) {
            actor->routine.s_word = ADA_RTN_AIM_SHOOT;
            RE2_PTR_SET(actor->target_actor, struct Re2Actor, p);
            actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL;
            if (dy < ADA_ELEV_DY_UP_MAX && dy > ADA_ELEV_DY_MIN) {
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_UP;
            }
            if (dy > ADA_ELEV_DY_DOWN_MIN && dy < ADA_ELEV_DY_MAX) {
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN;
            }
        }
    }
}

void adaai_target_noop_a(void) {

}

void adaai_target_noop_b(void) {

}

void adaai_decide_idle_cautious(NpcPartnerAiActor *actor) {

    s32 res;
    s32 ok;

    if (((Re2Actor *)actor)->routine.bytes.routine_2 == 0) {
        s32 ratio;
        actor->anim_slot.u = 0;
        ratio = (actor->hp << FX_SHIFT) / actor->max_hp;
        if (((Re2GameState *)g_game_state)->partner_poison_flg & 1) {
            actor->anim_slot.u = 1;
        }
        if (ratio < ADA_HP_RATIO_CAUTION) {
            actor->anim_slot.u = 1;
        }
        if (ratio < ADA_HP_RATIO_DANGER) {
            actor->anim_slot.u = 2;
        }
    }
    if (RE2_PTR_GET(g_partner_ai_nearest_enemies, void) != NULL && (((Re2GameState *)g_game_state)->hud_flg & 1)) {
        RE2_FPTR_GET(k_adaai_idle_cautious_aim_table[k_adaai_enemy_class_table[RE2_PTR_GET(g_partner_ai_nearest_enemies, Re2Actor)->id - EM_ID_ZOMBIE_COP]], k_adaai_idle_cautious_aim_table_PcFn)(actor, actor->status.fields.status_flags.h);
    }
    res = actor_calc_turn_step_xz(actor, actor->follow_goal_x, actor->follow_goal_z, ANGLE_90);
    if (actor->partner_flags.u & ADA_PFLAG_TACTIC_CHANGED) {
        u32 cmd = RE2_RTN_MOVE_1;
        if (res != 0) cmd = ADA_RTN_TURN_WALK;
        actor->routine.word = cmd;
        return;
    }
    if ((actor->status.fields.status_flags.h & BIT_MASK_4) == ADA_TACTIC_MULTI_FAR_BOTH && actor->tactic_state.u > ADA_DIST_TIGHT_FOLLOW) {
        u32 cmd = RE2_RTN_MOVE_1;
        if (res != 0) cmd = ADA_RTN_TURN_WALK;
        actor->routine.word = cmd;
        return;
    }
    if (actor->tactic_state.u > ADA_DIST_FOLLOW_WALK) {
        u32 cmd = RE2_RTN_MOVE_1;
        if (res != 0) cmd = ADA_RTN_TURN_WALK;
        actor->routine.word = cmd;
        return;
    }
    if (actor->tactic_state.u > ADA_DIST_IDLE_RUN) {
        u32 cmd = RE2_RTN_MOVE_2;
        if (res != 0) cmd = ADA_RTN_TURN_RUN;
        actor->routine.word = cmd;
        return;
    }
    ok = 0;
    if (actor->tactic_timer < ADA_DIST_PL_RUN_SIDESTEP && ((Re2GameState *)g_game_state)->pl_r_no_1 == 2 && !(actor_is_target_in_front(actor, &g_player_actor) & BYTE_MASK)) {
        ok = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_45) == 0;
    }
    if (ok) {
        actor->routine.word = ADA_RTN_SIDESTEP;
        return;
    }
    {
        s32 ok2 = 0;
        if (actor->tactic_timer < ADA_DIST_PL_WALK_SIDESTEP && ((Re2GameState *)g_game_state)->pl_r_no_1 == 1 && !(actor_is_target_in_front(actor, &g_player_actor) & BYTE_MASK)) {
            ok2 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_45) == 0;
        }
        if (ok2) {
            actor->routine.word = ADA_RTN_SIDESTEP;
        }
    }
}

void adaai_decide_idle_alert(NpcPartnerAiActor *actor) {

    Re2Actor *p = RE2_PTR_GET(g_partner_ai_nearest_enemies, Re2Actor);
    s32 res;
    u16 d;

    if (((u8 *)actor)[6] == 0) {
        s32 val;
        actor->anim_slot.u = 0;
        val = (actor->hp << FX_SHIFT) / actor->max_hp;
        if (((Re2GameState *)g_game_state)->partner_poison_flg & 1) {
            actor->anim_slot.u = 1;
        }
        if (val < ADA_HP_RATIO_CAUTION) {
            actor->anim_slot.u = 1;
        }
        if (val < ADA_HP_RATIO_DANGER) {
            actor->anim_slot.u = 2;
        }
    }
    if (p != NULL) {
        RE2_FPTR_GET(k_adaai_idle_alert_aim_table[k_adaai_enemy_class_table[p->id - EM_ID_ZOMBIE_COP]], k_adaai_idle_alert_aim_table_PcFn)(actor, actor->status.fields.status_flags.h);
    }
    res = actor_calc_turn_step_xz(actor, actor->follow_goal_x, actor->follow_goal_z, ANGLE_90);
    d = actor->tactic_state.u;
    if (d > ADA_DIST_FOLLOW_WALK) {
        u32 val = RE2_RTN_MOVE_1;
        if (res != 0) {
            val = ADA_RTN_TURN_WALK;
        }
        actor->routine.word = val;
    } else if (d > ADA_DIST_IDLE_RUN) {
        if (res != 0) {
            actor->routine.word = ADA_RTN_TURN_RUN;
        } else {
            actor->routine.word = RE2_RTN_MOVE_2;
        }
    }
}

enum PartnerAnimStep {
    PARTNER_ANIM_INIT = 0,
    PARTNER_ANIM_STEP = 1
};

void adaai_anim_idle_stance(Re2Actor *actor) {

    AdaIdleAnimIdTbl anim_ids = k_partner_idle_anim_ids;
    u32 v;

    switch (actor->routine.bytes.routine_2) {
    case PARTNER_ANIM_INIT:
        v = anim_ids.a[actor->anim_slot];
        actor->routine.bytes.routine_2 = 1;
        actor->anim_state.s_word = RE2_BE4((v << 24) + NPC_ANIM_FLAGS_NORMAL);
    case PARTNER_ANIM_STEP:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->anim_tbl), RE2_PTR(void, actor->anim_data), NPC_ANIM_SPEED_PARTNER);
        break;
    }
}

void adaai_try_aim_close_target(Re2Actor *actor) {

    Re2Actor *p = RE2_PTR_GET(g_partner_ai_nearest_enemies, void);
    u16 dist = g_partner_ai_nearest_dists;
    if (actor->shoot_cooldown != 0) {
        return;
    }
    if (p == NULL) {
        return;
    }
    if (p->hp >= 0 && !(p->status_flags & NPC_TARGET_STATUS_PRONE) && dist < ADA_DIST_AIM_CLOSE) {
        actor->routine.s_word = ADA_RTN_AIM_SHOOT;
        RE2_PTR_SET(actor->target_actor, void, p);
        actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL;
        return;
    }
    if (p->hp >= 0 && (p->status_flags & 1) && (p->be_flg & NPC_TARGET_BE_FLAG_LOW)) {
        actor->routine.s_word = ADA_RTN_AIM_SHOOT;
        RE2_PTR_SET(actor->target_actor, void, p);
        actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN;
    }
}

void adaai_try_aim_close_elevated(Re2Actor *actor) {

    Re2Actor *p = RE2_PTR_GET(g_partner_ai_nearest_enemies, void);
    u16 dist = g_partner_ai_nearest_dists;
    s16 dy;

    if (p != (void *)0) {
        dy = p->pos_y.s.lo - actor->pos_y.s.lo;
        if (p->hp >= 0 && !(p->status_flags & NPC_TARGET_STATUS_PRONE) && dist < ADA_DIST_AIM_CLOSE && dy > ADA_ELEV_DY_MIN && dy < ADA_ELEV_DY_MAX) {
            actor->routine.s_word = ADA_RTN_AIM_SHOOT;
            RE2_PTR_SET(actor->target_actor, struct Re2Actor, p);
            actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_LEVEL;
            if (dy < ADA_ELEV_DY_UP_MAX && dy > ADA_ELEV_DY_MIN) {
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_UP;
            }
            if (dy > ADA_ELEV_DY_DOWN_MIN && dy < ADA_ELEV_DY_MAX) {
                actor->target_dist = (actor->target_dist & ADA_AIM_PITCH_MASK_CLR) | ADA_AIM_PITCH_DOWN;
            }
        }
    }
}

void adaai_unused_stub_e(void) {

}

void adaai_decide_walk_evade(Re2Actor *actor) {

    Re2Actor *p = RE2_PTR_GET(g_partner_ai_nearest_enemies, Re2Actor);
    u32 dist = g_partner_ai_nearest_dists;

    if (actor->move_flags_1ac & 1) {
        if (!(actor->ai_flags_2b8 & ADA_PFLAG_EVADING)) {
            if (++actor->combat_timer > ADA_STUCK_EVADE_LIMIT) {
                s32 r1;
                s32 r2;
                s32 off;
                actor->ai_flags_2b8 |= ADA_PFLAG_EVADING;
                r1 = actor_rand_u8();
                r2 = actor_rand_u8();
                off = ((((s32)(r1 & BYTE_MASK) >> (r2 & 3)) & 1) << 8) - ADA_EVADE_ANGLE_BASE;
                actor->combat_timer = ADA_WALK_EVADE_FRAMES;
                actor->evade_angle = actor->rot_y.u - off;
                return;
            }
        }
    }
    if (!(actor->move_flags_1ac & 1) && !(actor->ai_flags_2b8 & ADA_PFLAG_EVADING)) {
        actor->combat_timer = 0;
    }
    if ((actor->ai_flags_2b8 & ADA_PFLAG_EVADING) && actor->combat_timer != 0) {
        actor_turn_toward_yaw(actor, actor->evade_angle, ADA_WALK_TURN_SPEED);
        if (--actor->combat_timer == 0) {
            actor->ai_flags_2b8 &= ~ADA_PFLAG_EVADING;
        }
        return;
    }
    if (p != NULL) {
        if (actor->anim_slot != 0) {
            RE2_FPTR_GET(k_adaai_walk_evade_aim_table[k_adaai_enemy_class_table[p->id - EM_ID_ZOMBIE_COP]], k_adaai_walk_evade_aim_table_PcFn)(actor, actor->status_flags);
        }
        if (dist < ADA_DIST_AIM_NEAR && dist < actor->dist_to_player) {
            RE2_FPTR_GET(k_adaai_walk_evade_aim_table[k_adaai_enemy_class_table[p->id - EM_ID_ZOMBIE_COP]], k_adaai_walk_evade_aim_table_PcFn)(actor, actor->status_flags);
        }
    }
    if (actor->tactic_state < ADA_DIST_ARRIVED) {
        actor->routine.word = ADA_RTN_STOP_IDLE;
        return;
    }
    if (actor->tactic_state > ADA_DIST_FOLLOW_RUN) {
        actor->routine.word = RE2_RTN_MOVE_2;
        return;
    }
    if (actor->tactic_state < ADA_DIST_AIM_NEAR && ((Re2GameState *)g_game_state)->pl_r_no_1 == 2 && !actor_is_target_in_front(actor, &g_player_actor)) {
        actor->routine.word = ADA_RTN_SIDESTEP;
        return;
    }
    if (dist < ADA_DIST_EVADE_NEAR && actor_calc_turn_step_xz(actor, p->pos_x.w, p->pos_z.w, ADA_EVADE_CONE_ANGLE) == 0 && !(actor->move_flags_1ac & 1)) {
        actor_turn_toward_xz(actor, p->pos_x.w, p->pos_z.w, -ADA_WALK_TURN_SPEED);
    } else {
        actor_turn_toward_xz(actor, actor->aim_yaw_lo, actor->aim_yaw_hi, ADA_WALK_TURN_SPEED);
    }
    col_em_check_climb_drop(actor);
}

void adaai_decide_walk_follow(Re2Actor *actor) {

    s32 rand_val;
    s32 evade_ofs;
    u16 stuck_timer;
    u16 evade_timer;
    u16 goal_dist;

    if (actor->move_flags_1ac & 1) {
        if (!(actor->ai_flags_2b8 & ADA_PFLAG_EVADING)) {
            stuck_timer = actor->combat_timer + 1;
            actor->combat_timer = stuck_timer;
            if ((s16) stuck_timer >= ADA_STUCK_EVADE_THRESH) {
                actor->ai_flags_2b8 = (u16) (actor->ai_flags_2b8 | ADA_PFLAG_EVADING);
                rand_val = actor_rand_u8();
                evade_ofs = ((((s32) (rand_val & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1) << 8) - ADA_EVADE_ANGLE_BASE;
                actor->combat_timer = ADA_WALK_EVADE_FRAMES_U;
                actor->evade_angle = (s16) (actor->rot_y.u - evade_ofs);
                return;
            }
        }
        if (!(actor->move_flags_1ac & 1)) {
            goto reset_stuck_timer;
        }
        goto check_evade_mode;
    }
reset_stuck_timer:
    if (!(actor->ai_flags_2b8 & ADA_PFLAG_EVADING)) {
        actor->combat_timer = 0U;
check_evade_mode:
        if (actor->ai_flags_2b8 & ADA_PFLAG_EVADING) {
            goto step_evade_turn;
        }
        goto follow_player;
    }
step_evade_turn:
    if ((s16) actor->combat_timer != 0) {
        actor_turn_toward_yaw(actor, actor->evade_angle, ADA_WALK_TURN_SPEED);
        evade_timer = actor->combat_timer - 1;
        actor->combat_timer = evade_timer;
        if ((evade_timer << 16) == 0) {
            actor->ai_flags_2b8 = (u16) (actor->ai_flags_2b8 & ADA_PFLAG_EVADING_CLR);
        }
    } else {
follow_player:
        goal_dist = actor->tactic_state;
        if (goal_dist < ADA_DIST_ARRIVED_U) {
            actor->routine.s_word = ADA_RTN_STOP_IDLE;
            return;
        }
        if (goal_dist >= ADA_DIST_FOLLOW_RUN_U) {
            actor->routine.s_word = RE2_RTN_MOVE_2;
            return;
        }
        if (goal_dist < ADA_DIST_AIM_NEAR_U) {
            if ((((Re2GameState *)g_game_state)->pl_r_no_1 == 2) && !(actor_is_target_in_front(actor, &g_player_actor) & BYTE_MASK)) {
                actor->routine.s_word = ADA_RTN_SIDESTEP;
                return;
            }
        }
        actor_turn_toward_xz(actor, actor->aim_yaw_lo, actor->aim_yaw_hi, ADA_WALK_TURN_SPEED);
        col_em_check_climb_drop(actor);
    }
}

void adaai_anim_walk_step(Re2Actor *actor) {

    S16x3 tbl;
    s32 flags;

    tbl = *(const S16x3 *)k_partner_walk_anim_ids;
    switch (((Re2Actor *)actor)->routine.bytes.routine_2) {
    case PARTNER_ANIM_INIT:
        actor->anim_state.s_word = RE2_BE4((tbl.a[actor->anim_slot] << 24) + NPC_ANIM_FLAGS_NORMAL);
        ((Re2Actor *)actor)->routine.bytes.routine_2 = 1;
        actor->timer = ADA_WALK_STOP_TIMEOUT;
        actor->turn_step = ADA_WALK_STOP_TIMEOUT;
    case PARTNER_ANIM_STEP:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_tbl), RE2_PTR(void, actor->anim_data), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->anim_tbl), RE2_PTR(void, actor->anim_data), NPC_ANIM_SPEED_PARTNER);
        flags = *RE2_PTR_GET(actor->keyframe_flg_ptr, s32);
        if (flags & NPC_ANIM_EVT_FOOTSTEP) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & NPC_ANIM_EVT_FOOT_SIDE) >> 13) * 3) + 4, actor);
        }
        if (actor->tactic_state < ADA_DIST_EVADE_NEAR && (actor->move_flags_1ac & 1)) {
            if (--actor->timer == 0) {
                actor->routine.word = ADA_RTN_FACE_PLAYER;
            }
        } else {
            actor->timer = ADA_WALK_STOP_TIMEOUT;
        }
        if (actor->dist_to_player < ADA_DIST_EVADE_NEAR) {
            if (--actor->turn_step == 0) {
                actor->routine.word = ADA_RTN_FACE_PLAYER;
            }
        } else {
            actor->turn_step = ADA_WALK_STOP_TIMEOUT;
        }
        break;
    }
    if (actor->water_y < actor->ground_y - ADA_SLOPE_SLOW_DY) {
        actor->vel_x -= actor->vel_x / 3;
    }
    actor_apply_local_vel_xz(actor, 0);
}

void adaai_decide_run_evade(Re2Actor *actor) {

    Re2Actor *tgt = RE2_PTR_GET(g_partner_ai_nearest_enemies, Re2Actor);
    u32 dist = g_partner_ai_nearest_dists;

    if ((actor->move_flags_1ac & 1) && !(actor->ai_flags_2b8 & ADA_PFLAG_EVADING)) {
        actor->combat_timer++;
        if (actor->combat_timer >= ADA_STUCK_EVADE_THRESH) {
            s32 r1, r2, d;
            actor->ai_flags_2b8 |= ADA_PFLAG_EVADING;
            r1 = actor_rand_u8();
            r2 = actor_rand_u8();
            d = ((((r1 & BYTE_MASK) >> (r2 & 3)) & 1) << 8) - ADA_EVADE_ANGLE_BASE;
            actor->combat_timer = ADA_RUN_EVADE_FRAMES;
            actor->evade_angle = actor->rot_y.u - d;
            return;
        }
    }
    if (!(actor->move_flags_1ac & 1) && !(actor->ai_flags_2b8 & ADA_PFLAG_EVADING)) {
        actor->combat_timer = 0;
    }
    if ((actor->ai_flags_2b8 & ADA_PFLAG_EVADING) && actor->combat_timer != 0) {
        actor_turn_toward_yaw(actor, actor->evade_angle, ADA_RUN_EVADE_TURN_SPEED);
        if (--actor->combat_timer == 0) {
            actor->ai_flags_2b8 &= ~ADA_PFLAG_EVADING;
        }
        return;
    }
    if (actor->tactic_state < ADA_DIST_FOLLOW_WALK) {
        actor->routine.s_word = RE2_RTN_MOVE_1;
        return;
    }
    if (dist < ADA_DIST_AIM_NEAR && actor_calc_turn_step_xz(actor, tgt->pos_x.w, tgt->pos_z.w, ANGLE_90) == 0 && !(actor->move_flags_1ac & 1)) {
        actor_turn_toward_xz(actor, tgt->pos_x.w, tgt->pos_z.w, -ADA_RUN_TURN_SPEED);
    } else {
        actor_turn_toward_xz(actor, actor->aim_yaw_lo, actor->aim_yaw_hi, ADA_RUN_TURN_SPEED);
    }
    col_em_check_climb_drop(actor);
}

void adaai_decide_run_follow(Re2Actor *actor) {

    s32 rand_val;
    s32 evade_ofs;
    u16 stuck_timer;
    u16 evade_timer;

    if (actor->move_flags_1ac & 1) {
        if (!(actor->ai_flags_2b8 & ADA_PFLAG_EVADING)) {
            stuck_timer = actor->combat_timer + 1;
            actor->combat_timer = stuck_timer;
            if ((s16) stuck_timer >= ADA_STUCK_EVADE_THRESH) {
                actor->ai_flags_2b8 = (u16) (actor->ai_flags_2b8 | ADA_PFLAG_EVADING);
                rand_val = actor_rand_u8();
                evade_ofs = ((((s32) (rand_val & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1) << 8) - ADA_EVADE_ANGLE_BASE;
                actor->combat_timer = ADA_RUN_EVADE_FRAMES_U;
                actor->evade_angle = (s16) (actor->rot_y.u - evade_ofs);
                return;
            }
        }
        if (!(actor->move_flags_1ac & 1)) {
            goto reset_stuck_timer;
        }
        goto check_evade_mode;
    }
reset_stuck_timer:
    if (!(actor->ai_flags_2b8 & ADA_PFLAG_EVADING)) {
        actor->combat_timer = 0U;
check_evade_mode:
        if (actor->ai_flags_2b8 & ADA_PFLAG_EVADING) {
            goto step_evade_turn;
        }
        goto follow_player;
    }
step_evade_turn:
    if ((s16) actor->combat_timer != 0) {
        actor_turn_toward_yaw(actor, actor->evade_angle, ADA_RUN_EVADE_TURN_SPEED);
        evade_timer = actor->combat_timer - 1;
        actor->combat_timer = evade_timer;
        if ((evade_timer << 16) == 0) {
            actor->ai_flags_2b8 = (u16) (actor->ai_flags_2b8 & ADA_PFLAG_EVADING_CLR);
        }
    } else {
follow_player:
        if ((u16) actor->tactic_state < ADA_THREAT_SCAN_RANGE_U) {
            actor->routine.s_word = RE2_RTN_MOVE_1;
            return;
        }
        actor_turn_toward_xz(actor, actor->aim_yaw_lo, actor->aim_yaw_hi, ADA_RUN_TURN_SPEED);
        col_em_check_climb_drop(actor);
    }
}

void adaai_anim_run_step(Re2Actor *actor) {

    AdaRunAnimIdTbl tab = k_partner_run_anim_ids;
    u32 flags;

    switch (actor->routine.bytes.routine_2) {
    case PARTNER_ANIM_INIT: {
        u8 b = tab.a[actor->anim_slot];
        actor->routine.bytes.routine_2 = 1;
        actor->anim_state.s_word = RE2_BE4((b << 24) + NPC_ANIM_FLAGS_NORMAL);
    }
    case PARTNER_ANIM_STEP:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_tbl), RE2_PTR(void, actor->anim_data), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->anim_tbl), RE2_PTR(void, actor->anim_data), NPC_ANIM_SPEED_PARTNER);
        flags = *RE2_PTR_GET(actor->keyframe_flg_ptr, u32);
        if (flags & NPC_ANIM_EVT_FOOTSTEP) {
            sndmgr_play_footstep_sfx(1, (((flags & NPC_ANIM_EVT_FOOT_SIDE) >> 13) * 3) + 4, actor);
        }
        break;
    }
    if (actor->anim_state.bytes.routine_2 != 0) {
        actor->vel_x >>= 1;
    }
    if (actor->water_y < actor->ground_y - ADA_SLOPE_SLOW_DY) {
        actor->vel_x -= actor->vel_x / 3;
    }
    actor_apply_local_vel_xz(actor, 0);
}

void adaai_decide_sidestep_turn(Re2Actor *actor) {

    s32 turn_dir;

    if (actor->routine.bytes.routine_2 == 0) {
        turn_dir = actor_calc_turn_step_xz(&g_player_actor, actor->pos_x.w, actor->pos_z.w, 1);
        actor->turn_step = (u16)(turn_dir * ADA_SIDESTEP_TURN_STEP);
        if ((turn_dir * ADA_SIDESTEP_TURN_CHECK) == 0) {
            actor->turn_step = ADA_SIDESTEP_TURN_STEP_U;
        }
        actor->swing_mode = 0;
    }
    if ((actor_calc_turn_step_yaw(actor, (s32)(s16)((Re2GameState *)g_game_state)->pl_rot_y, ANGLE_45) == 0) && (actor->swing_mode >= 6)) {
        actor->routine.s_word = RE2_RTN_MOVE_0;
    }
    if (actor->swing_mode >= ADA_SIDESTEP_MAX_STEPS) {
        actor->routine.s_word = RE2_RTN_MOVE_0;
    }
    actor->rot_y.u += (u16)actor->turn_step;
}

void adaai_anim_sidestep_step(Re2Actor *actor, s32 anim_table, s32 anim_data) {

    Byte3 tbl;
    s32 v;
    s32 flags;

    tbl = k_partner_sidestep_anim_ids;
    switch (actor->routine.bytes.routine_2) {
    case PARTNER_ANIM_INIT:
        actor->anim_state.s_word = RE2_BE4(((u32)tbl.a[actor->anim_slot] << 24) + NPC_ANIM_FLAGS_NORMAL);
        actor->routine.bytes.routine_2 = 1;
        actor->swing_mode = 0;
        v = actor_calc_turn_step_xz(&g_player_actor, actor->pos_x.w, actor->pos_z.w, 1);
        actor->turn_step = (s16)(v << 7);
        if (actor->turn_step == 0) {
            actor->turn_step = ADA_SIDESTEP_DEFAULT_TURN;
        }
        actor->timer = ADA_SIDESTEP_TIMER_INIT;
    case PARTNER_ANIM_STEP:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_table), RE2_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_table), RE2_PTR(void, anim_data), NPC_ANIM_SPEED_PARTNER);
        flags = *RE2_PTR_GET(actor->keyframe_flg_ptr, s32);
        if (flags & NPC_ANIM_EVT_FOOTSTEP) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & NPC_ANIM_EVT_FOOT_SIDE) >> 13) * 3) + 4, actor);
        }
        actor->swing_mode++;
        break;
    }
    if (((Re2Actor *)actor)->anim_state.bytes.routine_2 != 0) {
        actor->vel_x >>= 1;
    }
    actor_apply_local_vel_xz(actor, 0);
}

void adaai_decide_face_player(Re2Actor *actor) {

    if (actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ADA_FACE_PL_TURN_SPEED) == 0) {
        actor->routine.s_word = RE2_RTN_MOVE_0;
    } else {
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ADA_FACE_PL_TURN_SPEED);
    }
}

void adaai_anim_turn_in_place(NpcPartnerAiActor *actor) {

    AdaTurnAnimIdTbl tbl = *(const AdaTurnAnimIdTbl *)k_partner_walk_anim_ids;
    s32 flags;
    s32 v;

    switch (actor->routine.bytes.routine_2) {
    case PARTNER_ANIM_INIT:
        v = tbl.a[actor->anim_slot.s];
        actor->routine.bytes.routine_2 = 1;
        actor->move_speed = 0;
        actor->turn_speed = 0;
        actor->anim_state.s_word = RE2_BE4((v << 24) + NPC_ANIM_FLAGS_NORMAL);
    case PARTNER_ANIM_STEP:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->goal_x), RE2_PTR(void, actor->goal_z), NPC_ANIM_SPEED_PARTNER);
        flags = *RE2_PTR_GET(actor->anim_event_ptr, s32);
        if (flags & NPC_ANIM_EVT_FOOTSTEP) {
            sndmgr_play_footstep_sfx(0, (((u32)(flags & NPC_ANIM_EVT_FOOT_SIDE) >> 13) * 3) + 4, actor);
        }
        break;
    }
}

void adaai_dispatch_aim_substate(Re2Actor *actor) {
    RE2_FPTR_GET(k_adaai_aim_substate_table[actor->routine.bytes.routine_2], k_adaai_aim_substate_table_PcFn)(actor);
}

void adaai_run_gun_combat(Re2Actor *actor) {
    partner_gun_dispatch_state(actor, actor->anim_tbl, actor->anim_data);
    if ((actor->routine.bytes.routine_2 != 0) || (actor->anim_state.bytes.routine_2 == 0)) {
        actor_pin_foot_ik_anchor(actor, 0, 1);
    }
}
