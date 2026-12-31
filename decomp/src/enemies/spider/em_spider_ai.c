/* enemies/spider/em_spider_ai.c (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_enums.h"
#include "re2_constants.h"

/* Spider AI routine state words */
#define SPIDER_RTN_FLOOR_WALK          RE2_BE4(0x01010000)
#define SPIDER_RTN_WALL_DROP           RE2_BE4(0x01040000)
#define SPIDER_RTN_TURN_TARGET         RE2_BE4(0x01050000)
#define SPIDER_RTN_MELEE_ATTACK        RE2_BE4(0x01070000)
#define SPIDER_RTN_SPIT_ATTACK         RE2_BE4(0x01080000)
#define SPIDER_RTN_EVADE               RE2_BE4(0x01090000)
#define SPIDER_RTN_CORPSE              RE2_BE4(0x07000000)
#define SPIDER_SUB_STEP_1              RE2_BE2(0x100)

/* Spider packed animation control words & playback speeds */
#define SPIDER_ANIM_SPD_STD            0x400
#define SPIDER_ANIM_SPD_DEATH          0x200
#define SPIDER_ANIM_FLAGS_STD          0x300
#define SPIDER_ANIM_FLINCH             RE2_BE4(0x01000300)
#define SPIDER_ANIM_WALL_DROP_START    RE2_BE4(0x01090000)
#define SPIDER_ANIM_WALK_TURN          RE2_BE4(0x02000300)
#define SPIDER_ANIM_TURN_RAND          RE2_BE4(0x03000300)
#define SPIDER_ANIM_REAR_UP            RE2_BE4(0x04000300)
#define SPIDER_ANIM_LUNGE              RE2_BE4(0x05000300)
#define SPIDER_ANIM_LUNGE_RECOVER      RE2_BE4(0x07000300)
#define SPIDER_ANIM_EVADE              RE2_BE4(0x08000300)
#define SPIDER_ANIM_DROP_LAND          RE2_BE4(0x09000300)
#define SPIDER_ANIM_SPIT_FIRE          RE2_BE4(0x0A000300)
#define SPIDER_ANIM_SPIT_WINDUP        RE2_BE4(0x0B000300)
#define SPIDER_ANIM_DIE_COLLAPSE       RE2_BE4(0x0C000700)
#define SPIDER_ANIM_DIE_CEIL_FALL      RE2_BE4(0x0C090000)
#define SPIDER_ANIM_DIE_TWITCH         RE2_BE4(0x0D000700)
#define SPIDER_ANIM_SURFACE_CLIMB      RE2_BE4(0x0E000300)

/* Spider be_flg, collision, keyframe, game-state, and part flags */
#define SPIDER_GAME_PARTNER_ACTIVE_FLG 0x10000000
#define SPIDER_SND_EVT_TRANSITION_FLG  0x20
#define SPIDER_BE_FLG_AIM_CLEAR_MASK   0xE3FFFFFF
#define SPIDER_BE_FLG_HIGH_CLEAR_MASK  0xE7FFFFFF
#define SPIDER_BE_FLG_TOP_CLEAR_MASK   0xEFFFFFFF
#define SPIDER_BE_FLG_AIM_LOW          0x04000000
#define SPIDER_BE_FLG_AIM_MID          0x08000000
#define SPIDER_BE_FLG_AIM_FLOOR        0x0C000000
#define SPIDER_BE_FLG_AIM_HIGH         0x10000000
#define SPIDER_BE_FLG_AIM_CEIL         0x18000000
#define SPIDER_BE_FLG_CORPSE           0x42
#define SPIDER_BE_FLG_BLOOD_SHADOW     0x400
#define SPIDER_COL_FLG_INVULN          0x80
#define SPIDER_COL_FLG_INVULN_CLR      0x7F
#define SPIDER_KF_SPIT_FIRE_BIT        0x10000
#define SPIDER_KF_BURST_DONE_BIT       0x40000
#define SPIDER_KF_DIE_DONE_BIT         0x80000
#define SPIDER_KF_FOOTSTEP_SE_BIT      0x100000
#define SPIDER_SCA_CHECK_WALL_BIT      0x200
#define SPIDER_SCA_CHECK_CEIL_BIT      0x400
#define SPIDER_SCA_CHECK_RADIUS        0x320
#define SPIDER_PART_ABDOMEN            0x13
#define SPIDER_PART_ABDOMEN_U          0x13U
#define SPIDER_PART_COUNT_U            0x14U
#define SPIDER_PART_DETACH_FLG         0x4A
#define SPIDER_PART_ATTACHED_MASK      0x4B
#define SPIDER_PART_ACID_DETACH_FLG    0x1062
#define SPIDER_PART_DISSOLVE_FLG       0x10
#define SPIDER_LEG_STATE_DONE_IDX      0x24
#define SPIDER_LEG_STATE_DONE_VAL      0x0E

/* Spider distances, angle thresholds, speeds, timers, FX, and tints */
#define SPIDER_DIST_MASK               0x3FFFFFFF
#define SPIDER_DIST_FLAG_MASK          0xC0000000
#define SPIDER_DIST_PARTNER_VALID      0x40000000
#define SPIDER_DIST_FAR_TURN_U         0x1F40U
#define SPIDER_DIST_MELEE_MAX_U        0x1D4CU
#define SPIDER_DIST_AMBUSH_TRIG_U      0x1C20U
#define SPIDER_DIST_SPIT_MAX_U         0x1770U
#define SPIDER_DIST_MID_THRESH_U       0xBB8U
#define SPIDER_DIST_MID_THRESH         0xBB8
#define SPIDER_DIST_NEAR_MIN_U         0x3E8U
#define SPIDER_DIST_SPIT_CLOSE         3000
#define SPIDER_DIST_WALK_STOP          1500
#define SPIDER_DIST_WALL_CLEAR_MIN     2500
#define SPIDER_DIST_WALL_MARGIN        0x9C4
#define SPIDER_DIST_INF                0x270F
#define SPIDER_DIST_INF_DEC            9999
#define SPIDER_FLOOR_HEIGHT_UNIT       1800
#define SPIDER_AIM_HEIGHT_HIGH         0x1068
#define SPIDER_AIM_HEIGHT_LOW          0x834
#define SPIDER_MELEE_FLOOR_DIST        0x5DC
#define SPIDER_MELEE_WALL_DIST         0x7D0
#define SPIDER_MELEE_MAX_Y_DIFF        0x10CC
#define SPIDER_MELEE_DAMAGE            0x14
#define SPIDER_MELEE_RUMBLE_FORCE      0xC8
#define SPIDER_ATTACK_PROB_MASK        0x340
#define SPIDER_WALK_TIMER_MASK         0x2E
#define SPIDER_TURN_STEP_SLOW          0x10
#define SPIDER_TURN_STEP_RAND          0x18
#define SPIDER_TURN_STEP_WALL          0x20
#define SPIDER_TURN_STEP_MED           0x40
#define SPIDER_TURN_STEP_EVADE         0x60
#define SPIDER_SPD_WALK                0x64
#define SPIDER_SPD_LUNGE               0x12C
#define SPIDER_SPD_CLIMB_START         0x19
#define SPIDER_SPD_CLIMB_EXIT          0x1C2
#define SPIDER_SPD_WALL_DROP           0x1E0
#define SPIDER_SPD_WATER_FLOAT         140
#define SPIDER_SPD_W2F_EXIT            1225
#define SPIDER_W2F_DROP_Y_OFS          475
#define SPIDER_W2F_DROP_COOLDOWN       150
#define SPIDER_C2W_DROP_Y_OFS          0x4E2
#define SPIDER_DIE_CEIL_DROP_Y         0x320
#define SPIDER_DIE_WATER_Y_OFS         0x46
#define SPIDER_WALL_DESC_THRESH_Y      0xDAD
#define SPIDER_WALL_DESC_BASE_Y        0xDAC
#define SPIDER_WALL_DESC_ALT_OFS_Y     0x898
#define SPIDER_WALL_DESC_STEP_DIV      100
#define SPIDER_WALL_LAND_OFS_Y         0x190
#define SPIDER_DROP_GRAV_STEP          0x28
#define SPIDER_EVADE_BASE_ANGLE        0x380
#define SPIDER_EVADE_BASE_SPEED        0x190
#define SPIDER_TIMER_TURN_BASE         0x3C
#define SPIDER_TIMER_AIM_BASE          0x14
#define SPIDER_TIMER_CEIL_AIM_BASE     0x2D
#define SPIDER_TIMER_WALL_IDLE_BASE    0x1E
#define SPIDER_TIMER_SPIT_TURN         0x10
#define SPIDER_TIMER_SPARK_HIT         0x14
#define SPIDER_TIMER_SPARK_DIE         0x1E
#define SPIDER_TIMER_FLAME_TICK        0x1E
#define SPIDER_TIMER_DISSOLVE          0x5A
#define SPIDER_TIMER_BLOOD_POOL        0x5A
#define SPIDER_DISSOLVE_SCALE_INIT     0x64
#define SPIDER_GIB_LEG_ROT_Z           0x258
#define SPIDER_GIB_LEG_ROT_Y           0x78
#define SPIDER_GIB_LEG_GRAV_Y          0x64
#define SPIDER_GIB_ABDOMEN_ROT_Y       0xF0
#define SPIDER_GIB_ACID_POS_Y          0x64
#define SPIDER_GIB_ACID_POS_Z          0x400
#define SPIDER_FX_POS_Y_WORLD          (-100)
#define SPIDER_FX_CEIL_OFS_Y           0x320
#define SPIDER_FX_WALL_OFS_X           0x190
#define SPIDER_FX_WORLD_SPACE_FLG      0x80
#define SPIDER_SPIT_CLOSE_ID           0x89
#define SPIDER_SPIT_FAR_ID             0x88
#define SPIDER_SPIT_CEIL_ID            0x8A
#define SPIDER_SPIT_SCA_RAD            0x64
#define SPIDER_SPIT_OFS_X              0x3E8
#define SPIDER_SPIT_OFS_Z              0x64
#define SPIDER_SPIT_ESP_BASE           0x1D001000
#define SPIDER_WATER_SPLASH_ESP        0x1A002000
#define SPIDER_BABY_SPAWN_GROUND_FLG   0x2002
#define SPIDER_BABY_SPAWN_AIR_FLG      0x2004
#define SPIDER_TINT_GIB_DARK           0x2F2F2F
#define SPIDER_TINT_ACID_DARK          0x101F3F
#define SPIDER_TINT_ACID_LIGHT         0x102F4F
#define SPIDER_TINT_FIRE_CHAR          0x202F2F
#define SPIDER_TINT_SPARK_CHAR         0x3F3F3F
#define SPIDER_BLOOD_POOL_RGBA         0xBF10BF00
#define SPIDER_TIMER_U16_SHIFT         16
#define SPIDER_TIMER_U8_SHIFT          24
#define SPIDER_WALL_DIR_SHIFT          10
#define SPIDER_EVADE_FLIP_SHIFT        11
#define SPIDER_CEIL_SUB_CLIMB_WALL     0xA
#define SPIDER_CEIL_SUB_AVOID_PEER     0xB
#define SPIDER_TIMER_MIN_TICKS         0xA
#define SPIDER_TIMER_WALL_SHORT_BASE   0xF
#define SPIDER_ATTACK_COOLDOWN_INIT    0xF
#define SPIDER_CEIL_SPIT_COOLDOWN      0xC
#define SPIDER_FX_SPARK_SHOCK          0xA
#define SPIDER_SFX_WATER_STEP          0xA
#define SPIDER_GIB_ABDOMEN_ANG_VEL_X   0xF
#define SPIDER_GIB_LEG_ANG_VEL_X       0xA
#define SPIDER_WATER_FLOAT_GRAV        15
#define SPIDER_WATER_FLOAT_MIN_VY      (-70)
#define SPIDER_BABY_MAX_ACTIVE         17
#define SPIDER_BABY_CAP_THRESH         18

typedef enum SpiderSurfaceMode {
    SPIDER_SURFACE_FLOOR       = 0,
    SPIDER_SURFACE_CEILING     = 1,
    SPIDER_SURFACE_WALL        = 2,
    SPIDER_SURFACE_WALL_AMBUSH = 3
} SpiderSurfaceMode;

typedef enum SpiderFloorWalkStep {
    SPIDER_WALK_INIT = 0,
    SPIDER_WALK_STEP = 1
} SpiderFloorWalkStep;

typedef enum SpiderTurnRandomStep {
    SPIDER_TURN_RAND_INIT = 0,
    SPIDER_TURN_RAND_STEP = 1
} SpiderTurnRandomStep;

typedef enum SpiderTurnTargetStep {
    SPIDER_TURN_TGT_INIT = 0,
    SPIDER_TURN_TGT_STEP = 1,
    SPIDER_TURN_TGT_DONE = 2
} SpiderTurnTargetStep;

typedef enum SpiderFloorMeleeStep {
    SPIDER_MELEE_INIT         = 0,
    SPIDER_MELEE_REAR_UP      = 1,
    SPIDER_MELEE_AIM_INIT     = 2,
    SPIDER_MELEE_AIM_TURN     = 3,
    SPIDER_MELEE_LUNGE_INIT   = 4,
    SPIDER_MELEE_LUNGE_STEP   = 5,
    SPIDER_MELEE_RECOVER_INIT = 6,
    SPIDER_MELEE_RECOVER_ANIM = 7,
    SPIDER_MELEE_DONE         = 8
} SpiderFloorMeleeStep;

typedef enum SpiderSpitStateStep {
    SPIDER_SPIT_STATE_INIT = 0,
    SPIDER_SPIT_STATE_ANIM = 1,
    SPIDER_SPIT_STATE_DONE = 2,
    SPIDER_SPIT_STATE_EXEC = 3
} SpiderSpitStateStep;

typedef enum SpiderSpitExecStep {
    SPIDER_SPIT_EXEC_INIT   = 0,
    SPIDER_SPIT_EXEC_FIRE   = 1,
    SPIDER_SPIT_EXEC_FOLLOW = 2,
    SPIDER_SPIT_EXEC_DONE   = 3
} SpiderSpitExecStep;

typedef enum SpiderEvadeStep {
    SPIDER_EVADE_INIT = 0,
    SPIDER_EVADE_STEP = 1,
    SPIDER_EVADE_DONE = 2
} SpiderEvadeStep;

typedef enum SpiderCeilSpitStep {
    SPIDER_CEIL_SPIT_INIT         = 0,
    SPIDER_CEIL_SPIT_WINDUP       = 1,
    SPIDER_CEIL_SPIT_AIM_INIT     = 2,
    SPIDER_CEIL_SPIT_AIM_TURN     = 3,
    SPIDER_CEIL_SPIT_FIRE_INIT    = 4,
    SPIDER_CEIL_SPIT_FIRE_LOOP    = 5,
    SPIDER_CEIL_SPIT_RECOVER_INIT = 6,
    SPIDER_CEIL_SPIT_RECOVER_ANIM = 7,
    SPIDER_CEIL_SPIT_DONE         = 8
} SpiderCeilSpitStep;

typedef enum SpiderCeilToWallStep {
    SPIDER_C2W_INIT       = 0,
    SPIDER_C2W_ALIGN_YAW  = 1,
    SPIDER_C2W_CLIMB_INIT = 2,
    SPIDER_C2W_CLIMB_ANIM = 3
} SpiderCeilToWallStep;

typedef enum SpiderWallTurnStep {
    SPIDER_WALL_TURN_INIT      = 0,
    SPIDER_WALL_TURN_STEP_INIT = 1,
    SPIDER_WALL_TURN_ROTATE    = 2,
    SPIDER_WALL_TURN_PAUSE     = 3
} SpiderWallTurnStep;

typedef enum SpiderWallDescentStep {
    SPIDER_WALL_DESC_INIT       = 0,
    SPIDER_WALL_DESC_ROT_INIT   = 1,
    SPIDER_WALL_DESC_ROTATE     = 2,
    SPIDER_WALL_DESC_PAUSE      = 3,
    SPIDER_WALL_DESC_WAIT_SLOT  = 4,
    SPIDER_WALL_DESC_CRAWL_INIT = 5,
    SPIDER_WALL_DESC_CRAWL      = 6
} SpiderWallDescentStep;

typedef enum SpiderWallToFloorStep {
    SPIDER_W2F_INIT       = 0,
    SPIDER_W2F_WAIT_CLEAR = 1,
    SPIDER_W2F_CLIMB_DOWN = 2
} SpiderWallToFloorStep;

typedef enum SpiderWallRushStep {
    SPIDER_WALL_RUSH_INIT    = 0,
    SPIDER_WALL_RUSH_WINDUP  = 1,
    SPIDER_WALL_RUSH_CHARGE  = 2,
    SPIDER_WALL_RUSH_RECOVER = 3
} SpiderWallRushStep;

typedef enum SpiderWallSpitStep {
    SPIDER_WALL_SPIT_INIT     = 0,
    SPIDER_WALL_SPIT_AIM_FIRE = 1,
    SPIDER_WALL_SPIT_RECOVER  = 2,
    SPIDER_WALL_SPIT_EXEC     = 3
} SpiderWallSpitStep;

typedef enum SpiderFlinchStep {
    SPIDER_FLINCH_INIT    = 0,
    SPIDER_FLINCH_ANIM    = 1,
    SPIDER_FLINCH_RECOVER = 2
} SpiderFlinchStep;

typedef enum SpiderBloodPoolState {
    SPIDER_BLOOD_CHECK_WATER = 0,
    SPIDER_BLOOD_HIDE_SHADOW = 1,
    SPIDER_BLOOD_POOL_INIT   = 2,
    SPIDER_BLOOD_POOL_EXPAND = 3,
    SPIDER_BLOOD_POOL_DONE   = 4
} SpiderBloodPoolState;

typedef enum SpiderWaterFloatStep {
    SPIDER_FLOAT_SPLASH_INIT = 1,
    SPIDER_FLOAT_SINK_RISE   = 2,
    SPIDER_FLOAT_BOB_LOOP    = 3
} SpiderWaterFloatStep;

typedef struct {
    s32 be_flg;
    s16 routine_word;
    s16 routine_2;
    s16 walk_turn_spd;
    u16 walk_flags;
} SpiderFloorWalkParam;

typedef struct {
    s32 be_flg;
    s16 routine_word;
    s16 routine_2;
} SpiderTurnStepEntry;

typedef struct {
    SpiderTurnStepEntry e[2];
} SpiderTurnStepTbl;

typedef struct {
    s32 w[8];
} SpiderColBox32;

typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 d;
    u16 id;
    u16 type;
    u32 wall_height_limit;
} SpiderScaWall;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SpiderFxSvec;

typedef struct {
    u8 be_flg;
    u8 fx_part_idx;
    u16 fx_param_a;
    u16 routine_word;
} SpiderFxDesc;

typedef union {
    struct {
        s32 x;
        s32 y;
        s32 z;
    } w;
    struct {
        RE2_BE_PAIR(s16 x_hi, s16 x_lo);
        RE2_BE_PAIR(s16 y_hi, s16 y_lo);
        RE2_BE_PAIR(s16 z_hi, s16 z_lo);
    } h;
} SpiderPos3;

typedef union {
    u32 w;
    struct {
        RE2_BE_PAIR(u16 hi, u16 lo);
    } h;
} SpiderU32Split;

typedef struct SpiderActor SpiderActor;

typedef struct {
    s16 attack_cooldown;
    s16 walk_mode_idx;
    u16 reserved_04;
    s16 evade_flag;
    u8 severed_leg_mask;
    u8 leg_count;
    Re2I8 surface_mode;
    s8 knock_drop_flg;
    u8 dying_stage;
    Re2I8 surface_type;
    Re2I16 surface_timer;
    RE2_PTR_CELL(SpiderScaWall) cur_wall_hit;
    s32 ceil_target_y;
    u8 wall_dir_idx;
    u8 wall_next_state;
    u8 wall_drop_cooldown;
    u8 saved_rno_1;
    u8 saved_rno_2;
    u8 saved_rno_3;
    Re2I8 surface_active_flg;
    u8 target_is_partner;
    u8 footstep_se_idx;
    u8 acid_dissolve_flg;
    s8 corpse_water_flg;
    u8 spark_fx_timer;
    u8 hit_weapon_id;
    u8 flame_tick_timer;
    Re2I8 float_step;
    s8 float_dir;
    RE2_PTR_CELL(SpiderActor) peer_spider;
    s16 float_pos_y;
} SpiderAiSub;

struct SpiderActor {
    Re2Word32 be_flg; /* 0x0 */
    Re2RoutineState routine; /* 0x4 */
    u8 pad_08[5];
    u8 actor_slot_idx; /* 0xd */
    u8 pad_0e[6];
    u8 local_mtx[0x14]; /* 0x14 */
    SpiderPos3 pos; /* 0x28 */
    u8 pad_34[0x30];
    Re2I16 rot_x; /* 0x64 */
    Re2I16 rot_y; /* 0x66 */
    Re2I16 rot_z; /* 0x68 */
    u8 pad_6a[0xb6];
    union {
        SpiderColBox32 box;
        struct {
            s32 w[5];
            s16 z_ofs;
            s32 tail[2];
        } parts;
    } col_box; /* 0x120 */
    u8 pad_140[0x62];
    u8 floor_mask_idx; /* 0x1a2 */
    u8 pad_1a3[5];
    s16 water_y; /* 0x1a8 */
    Re2I16 status_flg; /* 0x1aa */
    Re2Word32 sca_flg; /* 0x1ac */
    u8 pad_1b0[0x30];
    union {
        Re2SVec vec;
        struct {
            Re2I16 x;
            s16 y;
            s16 z;
            s16 rot_y;
        } s;
    } spd; /* 0x1e0 */
    s32 anim_ctrl; /* 0x1e8 */
    u8 pad_1ec;
    s8 leg_hp_a; /* 0x1ed */
    s8 leg_hp_b; /* 0x1ee */
    s8 leg_hp_c; /* 0x1ef */
    u8 pad_1f0[2];
    s16 hp; /* 0x1f2 */
    s16 turn_timer; /* 0x1f4 */
    Re2I16 action_timer; /* 0x1f6 */
    u8 pad_1f8[0xe];
    Re2I8 spit_cooldown; /* 0x206 */
    s8 blood_pool_cnt; /* 0x207 */
    RE2_PTR_CELL(Re2ShadowSlot) col_obj_ptr; /* 0x208 */
    u8 pad_20c[8];
    RE2_PTR_CELL(s32) keyframe_flg_ptr; /* 0x214 */
    u8 pad_218[0x1c];
    RE2_PTR_CELL(Re2PartsWork) parts_ptr; /* 0x234 */
    u8 pad_238[0x26];
    s16 surface_base_y; /* 0x25e */
    u8 pad_260[0xe];
    u8 damage_tier; /* 0x26e */
    u8 col_flags; /* 0x26f */
    u8 pad_270[0x14];
    s32 baby_spawn_param; /* 0x284 */
    u8 pad_288[4];
    SpiderU32Split dist_player; /* 0x28c */
    SpiderU32Split dist_partner; /* 0x290 */
    u8 pad_294[0x20];
    union {
        SpiderAiSub sub;
        u8 leg_state[48];
    } ai; /* 0x2b4 */
};

typedef s32 (*SpiderStateFn)(void *, s32, s32);

extern u8 g_game_state[];
extern u8 g_game_state_save_hi[];
extern u8 g_player_actor[];
extern RE2_PTR_CELL(void) g_sca_hit_list[];
extern SpiderColBox32 k_spider_surface_hitbox_tbl[];
extern SpiderFloorWalkParam k_spider_floor_walk_params[];
extern SpiderTurnStepTbl k_spider_turn_step_tbl;
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_ceiling_state_tbl;
extern u16 k_spider_ceil_avoid_speed;
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_wall_state_tbl;
extern s16 k_spider_wall_descent_angles[];
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_wall_ambush_tbl;
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_damage_weapon_tbl[];
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_damage_light_tbl;
extern u8 k_spider_flinch_recover_tbl[];
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_damage_heavy_tbl;
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_damage_ceil_knock_tbl;
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_damage_wall_knock_tbl;
extern u8 k_spider_pierce_blood_parts[];
typedef void (*k_spider_die_weapon_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_spider_die_weapon_tbl_PcFn) k_spider_die_weapon_tbl[];
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_die_std_surface_tbl;
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_die_ceiling_tbl;
extern s32 k_gte_identity_mtx;
extern Re2SVec k_spider_water_splash_offsets[];
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_die_wall_tbl;
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_die_abdomen_tbl;
extern RE2_FPTR_CELL(SpiderStateFn) k_spider_die_wall_abdomen_tbl;
extern u8 k_spider_water_bob_offsets[];
extern SpiderFxDesc k_spider_fx_desc_tbl[];
extern u8 k_spider_footstep_se_tbl[];
extern u8 k_spider_spark_part_ids[];

extern void spider_idle_anim_step(void *, s32, s32);
extern void actor_turn_toward_xz(SpiderActor *, s32, s32, s32);
extern void actor_trigger_anim_sfx(void *);
extern s32 sca_check_actor_collision(void *, s32, s32, u32);
extern void spider_ai_dispatch(void *, void *, void *);
extern void actor_set_defeated_flag(void *);
extern void shadow_set_slot_color(Re2ShadowSlot *, u32);
extern void gte_comp_matrix_asm(Re2Matrix *, Re2Matrix *, Re2Matrix *);
extern s32 sca_get_box_edge_dir(void *, SpiderScaWall *);
extern s32 sca_query_floor_ceil_y(void *, s32, s32, s32);
extern s32 actor_same_facing_hemi(void *, void *);
extern s32 pl_apply_damage(s32, s32);
extern s32 partner_ai_apply_damage(void *, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern SpiderActor *em_mgr_spawn_enemy(s32);
extern s32 em_util_find_active_by_type(void *, void *, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern s32 aot_get_water_height_at(s32, s32);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void gte_apply_matrix_sv_asm(Re2Matrix *, void *, void *);
extern void gte_rot_matrix_yxz(void *, Re2Matrix *);
extern s32 gte_sqrt_u32(s32);
extern s32 sca_get_box_side_coord(s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);
s32 spider_spit_poison_exec(Re2Actor *work, s32 anim_data, s32 anim_work);
void spider_wall_idle(Re2Actor *work, s32 anim_data, s32 anim_work);
s32 spider_calc_wall_spit_angle(void *actor);
void spider_damage_ceiling_heavy_spawn(void *actor, s32 anim_data, s32 anim_work);
void spider_spawn_water_splash_ring(SpiderActor *actor);
s32 spider_die_burst_spawn_babies(void *actor, s32 anim_data, s32 anim_work);
s32 spider_die_abdomen_finish(void *actor, s32 anim_data, s32 anim_work);
void spider_burst_abdomen_part(Re2Actor *work);
void spider_update_water_float(SpiderActor *work);
void spider_calc_leg_stride(SpiderActor *work, s8 side_idx);
s32 spider_angle_diff_to_target(void *actor, s16 max_step);
s32 spider_find_adjacent_wall(SpiderActor *work);
void spider_rotate_on_wall(void *actor, s32 angle_step);
void spider_move_along_surface(void *actor, s32 rot_x_ofs, s32 rot_y_ofs, s32 rot_z_ofs);
s32 spider_check_wall_margin(void *actor, s16 dir_angle);
s32 spider_check_target_near_wall(Re2Actor *work, SpiderScaWall *wall_hit, s32 wall_dir);
s16 spider_wall_angle_diff_to_target(Re2Actor *work, s16 max_step);
void spider_spawn_fx(Re2Actor *work, u8 part_idx, u8 fx_id);
void spider_spawn_poison_spit(SpiderActor *work, s32 spit_type, s16 yaw);
s32 spider_check_melee_targets(Re2Actor *actor, s32 max_xz_dist, s32 max_y_diff);
s32 spider_sever_random_leg(SpiderActor *work);
void spider_spawn_spiderlings(SpiderActor *work, u16 status_flags, u8 count);
void spider_set_target_damage_state(s32 is_partner, s32 hit_dir);
void spider_set_target_death_state(s32 is_partner);
void spider_play_footstep_se(void *actor);
void spider_tint_body_parts(void *actor, s32 tint_rgb);
s32 spider_check_surface_landing(void *actor, s32 y_check_ofs, s32 floor_y_ofs, s32 water_y_ofs);

void spider_floor_idle(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s16 s2;
    u16 s1;

    spider_idle_anim_step(actor, anim_data, anim_work);
    if (actor->ai.sub.target_is_partner != 0) {
        s1 = actor->dist_partner.h.lo;
    } else {
        s1 = actor->dist_player.h.lo;
    }
    s2 = spider_angle_diff_to_target(actor, ANGLE_11_25);
    spider_angle_diff_to_target(actor, ANGLE_22_5);
    if ((s16)spider_angle_diff_to_target(actor, ANGLE_90) != 0 && s1 < SPIDER_DIST_FAR_TURN_U) {
        actor->routine.s_word = SPIDER_RTN_TURN_TARGET;
    }
    if (((Re2GameState *)g_game_state)->hud_flg & 1) {
        actor->routine.s_word = SPIDER_RTN_EVADE;
        if (actor_rand_u8() & 1) {
            actor->routine.s_word = SPIDER_RTN_TURN_TARGET;
        }
    }
    if (actor->ai.sub.attack_cooldown == 0) {
        if (s1 < SPIDER_DIST_MELEE_MAX_U && s2 == 0 && s1 > SPIDER_DIST_MID_THRESH_U) {
            actor->routine.s_word = SPIDER_RTN_MELEE_ATTACK;
        }
        if (s1 < SPIDER_DIST_SPIT_MAX_U && s2 == 0 && s1 > SPIDER_DIST_NEAR_MIN_U) {
            if ((SPIDER_ATTACK_PROB_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                s32 *rno = &actor->routine.s_word;
                *rno = SPIDER_RTN_SPIT_ATTACK;
            } else {
                s32 *rno = &actor->routine.s_word;
                *rno = SPIDER_RTN_MELEE_ATTACK;
            }
        }
    }
}

void spider_floor_walk(SpiderActor *work, s32 anim_data, s32 anim_work) {

    switch (work->routine.bytes.routine_2) {
    case SPIDER_WALK_INIT:
        {
            s32 mot = k_spider_floor_walk_params[work->routine.bytes.routine_1 - 1].be_flg;
            work->routine.bytes.routine_2 = 1;
            work->spd.s.z = 0;
            work->anim_ctrl = RE2_BE4((mot << 24) + SPIDER_ANIM_FLAGS_STD);
        }
        work->turn_timer = actor_rand_u8() & SPIDER_WALK_TIMER_MASK;
    case SPIDER_WALK_STEP:
        work->rot_y.u += spider_angle_diff_to_target(work, k_spider_floor_walk_params[work->routine.bytes.routine_1 - 1].routine_2);
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        spider_play_footstep_se(work);
        spider_calc_leg_stride(work, 1);
        work->action_timer.u = work->spd.s.x.u;
        work->spd.s.x.u += k_spider_floor_walk_params[work->routine.bytes.routine_1 - 1].walk_flags;
        if (--work->turn_timer == -1 || (work->ai.sub.surface_mode.u == 0 && (work->ai.sub.target_is_partner ? (work->dist_partner.w & SPIDER_DIST_MASK) < SPIDER_DIST_WALK_STOP : work->dist_player.w < SPIDER_DIST_WALK_STOP))) {
            work->routine.s_word = RE2_RTN_MOVE_0;
        }
        break;
    }
    actor_apply_local_vel_xz(work, work->ai.sub.walk_mode_idx);
}

void spider_turn_random(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u16 timer;

    switch (actor->routine.bytes.routine_2) {
    case SPIDER_TURN_RAND_INIT:
        actor->anim_ctrl = SPIDER_ANIM_TURN_RAND;
        actor->routine.bytes.routine_2 = 1;
        actor->turn_timer = ((actor_rand_u8() & BYTE_MASK) + SPIDER_TIMER_MIN_TICKS) & BIT_MASK_6;
        actor->action_timer.s = SPIDER_TURN_STEP_RAND;
        if (actor_rand_u8() & 1) {
            actor->action_timer.s = -SPIDER_TURN_STEP_RAND;
        }
        if (actor->ai.sub.surface_mode.u != 0) {
            actor->action_timer.s = -actor->action_timer.u;
        }

    case SPIDER_TURN_RAND_STEP:
        actor->rot_y.u += actor->action_timer.s;
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        spider_play_footstep_se(actor);
        timer = (u16)actor->turn_timer - 1;
        actor->turn_timer = timer;
        if ((s16)timer == -1) {
            actor->routine.s_word = RE2_RTN_MOVE_0;
        }
        return;
    }
}

void spider_turn_toward_target(SpiderActor *work, s32 anim_data, s32 anim_work) {

    SpiderTurnStepTbl tbl = k_spider_turn_step_tbl;
    s16 d;

    switch (work->routine.bytes.routine_2) {
    case SPIDER_TURN_TGT_INIT:
        work->anim_ctrl = RE2_BE4((tbl.e[work->routine.bytes.routine_1 - 5].be_flg << 24) + SPIDER_ANIM_FLAGS_STD);
        work->routine.bytes.routine_2 = 1;
        work->action_timer.s = (actor_rand_u8() & BIT_MASK_5) + SPIDER_TIMER_TURN_BASE;
    case SPIDER_TURN_TGT_STEP:
        d = spider_angle_diff_to_target(work, tbl.e[work->routine.bytes.routine_1 - 5].routine_2);
        work->rot_y.s += d;
        work->action_timer.s--;
        if (work->action_timer.s == -1 || d == 0) {
            work->routine.bytes.routine_2 = 2;
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        spider_play_footstep_se(work);
        break;
    case SPIDER_TURN_TGT_DONE:
        work->routine.s_word = RE2_RTN_MOVE_0;
        break;
    }
}

void spider_floor_melee_attack(SpiderActor *work, s32 anim_data, s32 anim_work) {


    SpiderActor *target;

    if (work->ai.sub.target_is_partner != 0) {
        target = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], SpiderActor);
    } else {
        target = (SpiderActor *)g_player_actor;
    }
    switch (work->routine.bytes.routine_2) {
    case SPIDER_MELEE_INIT:
        work->anim_ctrl = SPIDER_ANIM_REAR_UP;
        work->routine.bytes.routine_2 = 1;
        work->spd.s.z = 0;
    case SPIDER_MELEE_REAR_UP:
        {
            s32 r = skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
            work->spd.s.x.s = SPIDER_SPD_WALK;
            work->routine.bytes.routine_2 += r;
            actor_apply_local_vel_xz(work, 0);
        }
        break;
    case SPIDER_MELEE_AIM_INIT:
        work->anim_ctrl = SPIDER_ANIM_LUNGE;
        work->turn_timer = (actor_rand_u8() & BIT_MASK_5) + SPIDER_TIMER_AIM_BASE;
        work->routine.bytes.routine_2 = 3;
    case SPIDER_MELEE_AIM_TURN:
        {
            s16 d = actor_calc_turn_step_xz(work, target->pos.w.x, target->pos.w.z, SPIDER_TURN_STEP_MED);
            work->rot_y.s += d;
            skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
            if (d == 0) {
                work->routine.bytes.routine_2 = 4;
            }
            if (--work->turn_timer == -1) {
                work->routine.bytes.routine_2 = 6;
            }
        }
        break;
    case SPIDER_MELEE_LUNGE_INIT:
        work->anim_ctrl = SPIDER_ANIM_LUNGE;
        work->routine.bytes.routine_2 = 5;
        work->turn_timer = (actor_rand_u8() & BIT_MASK_5) + SPIDER_TIMER_MIN_TICKS;
        work->spd.s.x.s = SPIDER_SPD_LUNGE;
    case SPIDER_MELEE_LUNGE_STEP:
        {
            s32 flag = 0;
            actor_turn_toward_xz(work, target->pos.w.x, target->pos.w.z, SPIDER_TURN_STEP_SLOW);
            actor_apply_local_vel_xz(work, work->ai.sub.walk_mode_idx);
            skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
            if (--work->turn_timer == -1 || work->actor_slot_idx != INVALID_IDX_U8 || (work->sca_flg.u & 1) ||
                actor_calc_turn_step_xz(work, target->pos.w.x, target->pos.w.z, ANGLE_45) != 0) {
                flag = 1;
            }
            if (flag != 0) {
                work->routine.bytes.routine_2 = 6;
            }
            if (spider_check_melee_targets((Re2Actor *)work, SPIDER_MELEE_FLOOR_DIST, SPIDER_MELEE_MAX_Y_DIFF) != 0) {
                work->routine.bytes.routine_2 = 6;
            }
        }
        break;
    case SPIDER_MELEE_RECOVER_INIT:
        work->anim_ctrl = SPIDER_ANIM_LUNGE_RECOVER;
        work->spd.s.x.s = SPIDER_SPD_WALK;
        work->routine.bytes.routine_2 = 7;
    case SPIDER_MELEE_RECOVER_ANIM:
        actor_apply_local_vel_xz(work, work->ai.sub.walk_mode_idx);
        work->routine.bytes.routine_2 += skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_MELEE_DONE:
        work->routine.s_word = RE2_RTN_MOVE_0;
        work->ai.sub.attack_cooldown = SPIDER_ATTACK_COOLDOWN_INIT;
        break;
    }
    spider_play_footstep_se(work);
}

void spider_spit_poison_state(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u8 pad[4];
    (void)pad;
    switch (actor->routine.bytes.routine_2) {
    case SPIDER_SPIT_STATE_INIT:
        actor->routine.bytes.routine_2 = 1;
        actor->anim_ctrl = SPIDER_ANIM_SPIT_WINDUP;
        spider_spawn_poison_spit(actor, actor->ai.sub.surface_mode.u + 8, (s16)(actor->rot_y.u + (u16)actor->ai.sub.walk_mode_idx));
    case SPIDER_SPIT_STATE_ANIM:
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_SPIT_STATE_EXEC:
        if (spider_spit_poison_exec((Re2Actor *)actor, anim_data, anim_work) != 0) {
finish_spit:
            actor->routine.s_word = RE2_RTN_MOVE_0;
            actor->ai.sub.attack_cooldown = SPIDER_ATTACK_COOLDOWN_INIT;
        }
        break;
    case SPIDER_SPIT_STATE_DONE:
        goto finish_spit;
    }
    spider_play_footstep_se(actor);
    actor_trigger_anim_sfx(actor);
}

s32 spider_spit_poison_exec(Re2Actor *work, s32 anim_data, s32 anim_work) {


    s32 id;

    switch (work->routine.bytes.routine_3) {
    case SPIDER_SPIT_EXEC_INIT:
        work->routine.bytes.routine_3 = 1;
        work->anim_state.s_word = SPIDER_ANIM_SPIT_FIRE;
    case SPIDER_SPIT_EXEC_FIRE:
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        if (*RE2_PTR_GET(work->keyframe_flg_ptr, u32) & SPIDER_KF_SPIT_FIRE_BIT) {
            work->routine.bytes.routine_3 = 2;
            sndmgr_queue_actor_sfx(3, work);
            if (work->spider_ai_state < 2) {
                spider_spawn_poison_spit((SpiderActor *)work, work->spider_ai_state + 8, (s16)(work->rot_y.u + work->ai_flags));
            } else {
                if ((work->wall_edge_flg != 0) ? ((work->partner_dist_flags & SPIDER_DIST_MASK) < SPIDER_DIST_SPIT_CLOSE) : (work->dist_to_player < SPIDER_DIST_SPIT_CLOSE)) {
                    id = SPIDER_SPIT_CLOSE_ID;
                } else {
                    id = SPIDER_SPIT_FAR_ID;
                }
                spider_spawn_poison_spit((SpiderActor *)work, id, spider_calc_wall_spit_angle(work));
            }
        }
        break;
    case SPIDER_SPIT_EXEC_FOLLOW:
        if (skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
            work->routine.bytes.routine_3 = 3;
        }
        break;
    case SPIDER_SPIT_EXEC_DONE:
        return 1;
    }
    return 0;
}

void spider_sidestep_evade(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    Re2Matrix rot_mtx;
    Re2SVec move_vec;
    SpiderActor *a3;

    if (actor->ai.sub.target_is_partner != 0) {
        a3 = (SpiderActor *)RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], void);
    } else {
        a3 = (SpiderActor *)g_player_actor;
    }
    switch (actor->routine.bytes.routine_2) {
    case SPIDER_EVADE_INIT:
        actor->anim_ctrl = SPIDER_ANIM_EVADE;
        actor->routine.bytes.routine_2 = 1;
        move_vec.vy = actor_atan2_xz(
            actor->pos.h.x_lo,
            actor->pos.h.z_lo,
            a3->pos.h.x_lo,
            a3->pos.h.z_lo);
        move_vec.vx = 0;
        { s32 r1 = actor_rand_u8(); s32 r2 = actor_rand_u8(); s32 t = (r1 & BYTE_MASK) + SPIDER_EVADE_BASE_ANGLE; move_vec.vy += t + ((r2 & 1) << SPIDER_EVADE_FLIP_SHIFT); }
        move_vec.vz = 0;
        actor->turn_timer = move_vec.vy;
        gte_rot_matrix_yxz(&move_vec, &rot_mtx);
        move_vec.vx = (actor_rand_u8() & BIT_MASK_6) + SPIDER_EVADE_BASE_SPEED;
        move_vec.vy = 0;
        move_vec.vz = 0;
        gte_apply_matrix_sv_asm(&rot_mtx, &move_vec, &actor->spd.vec);
    case SPIDER_EVADE_STEP:
        actor->rot_y.u += spider_angle_diff_to_target(actor, SPIDER_TURN_STEP_EVADE);
        actor_apply_local_vel_xz(actor, actor->ai.sub.walk_mode_idx + actor->turn_timer);
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_EVADE_DONE:
        actor->routine.s_word = RE2_RTN_MOVE_0;
        actor->ai.sub.evade_flag = 0;
        break;
    }
}

void spider_ceiling_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    RE2_FPTR_GET((&k_spider_ceiling_state_tbl)[actor->routine.bytes.routine_1], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_ceiling_idle(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s16 s2;
    u16 s1;

    spider_idle_anim_step(actor, anim_data, anim_work);
    if (actor->ai.sub.target_is_partner != 0) {
        s1 = actor->dist_partner.h.lo;
    } else {
        s1 = actor->dist_player.h.lo;
    }
    s2 = spider_angle_diff_to_target(actor, ANGLE_11_25);
    spider_angle_diff_to_target(actor, ANGLE_22_5);
    spider_angle_diff_to_target(actor, ANGLE_90);
    if (((Re2GameState *)g_game_state)->hud_flg & 1) {
        actor->routine.s_word = SPIDER_RTN_EVADE;
        if (actor_rand_u8() & 1) {
            actor->routine.s_word = SPIDER_RTN_TURN_TARGET;
        }
    }
    if (actor->ai.sub.attack_cooldown == 0) {
        if (s1 > SPIDER_DIST_MID_THRESH_U && s1 < SPIDER_DIST_MELEE_MAX_U) {
            if (s2 != 0) {
                s32 *rno = &actor->routine.s_word;
                *rno = SPIDER_RTN_FLOOR_WALK;
            } else if ((SPIDER_ATTACK_PROB_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                s32 *rno = &actor->routine.s_word;
                *rno = SPIDER_RTN_MELEE_ATTACK;
            } else {
                s32 *rno = &actor->routine.s_word;
                *rno = SPIDER_RTN_FLOOR_WALK;
            }
        }
        if (s1 < SPIDER_DIST_MID_THRESH_U && s2 == 0) {
            if ((SPIDER_ATTACK_PROB_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                s32 *rno = &actor->routine.s_word;
                *rno = SPIDER_RTN_SPIT_ATTACK;
            } else {
                s32 *rno = &actor->routine.s_word;
                *rno = SPIDER_RTN_MELEE_ATTACK;
            }
        }
    }
}

void spider_ceiling_crawl(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    SpiderActor *s1;
    s32 s2;
    s32 dx;
    s32 dz;
    s32 ok;

    spider_floor_walk(actor, anim_data, anim_work);
    s1 = RE2_PTR_GET(actor->ai.sub.peer_spider, SpiderActor);
    s2 = SPIDER_DIST_INF;
    if (s1 != NULL && s1->routine.bytes.routine_0 != 7) {
        dx = actor->pos.w.x - s1->pos.w.x;
        dz = actor->pos.w.z - s1->pos.w.z;
        s2 = gte_sqrt_u32(dx * dx + dz * dz);
        if (s1->ai.sub.surface_mode.u < 2U) {
            s2 = SPIDER_DIST_INF;
        }
    }
    if (sca_check_actor_collision(&actor->pos, SPIDER_SCA_CHECK_RADIUS, 1 << actor->floor_mask_idx, SPIDER_SCA_CHECK_WALL_BIT) == 0 &&
        sca_check_actor_collision(&actor->pos, SPIDER_SCA_CHECK_RADIUS, 1 << actor->floor_mask_idx, SPIDER_SCA_CHECK_CEIL_BIT) != 0) {
        if (s2 < SPIDER_DIST_WALL_MARGIN) {
            actor->routine.bytes.routine_1 = (s1 != NULL) ? SPIDER_CEIL_SUB_AVOID_PEER : 4;
            actor->routine.s16s.lo = 0;
        } else if (actor->ai.sub.wall_drop_cooldown == 0 && !(((Re2GameState *)g_game_state)->ivy_global_flg & SPIDER_SND_EVT_TRANSITION_FLG)) {
            actor->ai.sub.wall_dir_idx = spider_find_adjacent_wall(actor);
            if (actor->ai.sub.wall_dir_idx != 0) {
                { u32 z = RE2_PTR_ADDR(actor); if ((z << 1) & 1U) { actor->ai.sub.wall_dir_idx = 0; } }
                ok = 0;
                actor->ai.sub.wall_dir_idx -= 1;
                if (spider_check_wall_margin(actor, ANGLE_90) == 0) {
                    ok = spider_check_wall_margin(actor, -ANGLE_90) == 0;
                }
                if (ok != 0 && spider_check_target_near_wall((Re2Actor *)actor, RE2_PTR_GET(actor->ai.sub.cur_wall_hit, SpiderScaWall), actor->ai.sub.wall_dir_idx) != 0) {
                    actor->routine.bytes.routine_1 = SPIDER_CEIL_SUB_CLIMB_WALL;
                    actor->routine.s16s.lo = 0;
                    actor->ai.sub.surface_active_flg.u = 1;
                    ((Re2GameState *)g_game_state)->ivy_global_flg |= SPIDER_SND_EVT_TRANSITION_FLG;
                }
            }
        } else {
            actor->routine.bytes.routine_1 = 4;
            actor->routine.s16s.lo = 0;
        }
    }
}

void spider_ceiling_spit_attack(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 anim_done;
    s32 turn_step;
    s32 should_stop;
    u16 aim_timer;
    u16 fire_timer;
    u8 spit_cd;

    switch (actor->routine.bytes.routine_2) {
    case SPIDER_CEIL_SPIT_INIT:
        actor->anim_ctrl = SPIDER_ANIM_REAR_UP;
        actor->routine.bytes.routine_2 = 1;
        actor->spd.vec.vz = 0;

    case SPIDER_CEIL_SPIT_WINDUP:
        anim_done = skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        actor->spd.vec.vx = SPIDER_SPD_WALK;
        actor->routine.bytes.routine_2 += anim_done;
        actor_apply_local_vel_xz(actor, actor->ai.sub.walk_mode_idx);
        break;
    case SPIDER_CEIL_SPIT_AIM_INIT:
        actor->anim_ctrl = SPIDER_ANIM_LUNGE;
        actor->turn_timer = (actor_rand_u8() & BIT_MASK_5) + SPIDER_TIMER_CEIL_AIM_BASE;
        actor->routine.bytes.routine_2 = 3;

    case SPIDER_CEIL_SPIT_AIM_TURN:
        turn_step = spider_angle_diff_to_target(actor, SPIDER_TURN_STEP_MED);
        actor->rot_y.u += turn_step;
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        if ((turn_step << SPIDER_TIMER_U16_SHIFT) == 0) {
            actor->routine.bytes.routine_2 = 4;
        }
        aim_timer = (u16)actor->turn_timer - 1;
        actor->turn_timer = aim_timer;
        if ((s16)aim_timer == -1) {
            actor->routine.bytes.routine_2 = 6;
        }
        break;
    case SPIDER_CEIL_SPIT_FIRE_INIT:
        actor->anim_ctrl = SPIDER_ANIM_LUNGE;
        actor->routine.bytes.routine_2 = 5;
        actor->turn_timer = (actor_rand_u8() & BIT_MASK_5) + SPIDER_TIMER_MIN_TICKS;
        actor->spit_cooldown.u = 1;
        actor->spd.vec.vx = SPIDER_SPD_LUNGE;

    case SPIDER_CEIL_SPIT_FIRE_LOOP:
        actor->rot_y.u += spider_angle_diff_to_target(actor, SPIDER_TURN_STEP_SLOW);
        actor_apply_local_vel_xz(actor, actor->ai.sub.walk_mode_idx);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        spit_cd = actor->spit_cooldown.u - 1;
        actor->spit_cooldown.u = spit_cd;
        if ((spit_cd << SPIDER_TIMER_U8_SHIFT) == 0) {
            sndmgr_queue_actor_sfx(3, actor);
            spider_spawn_poison_spit(actor, SPIDER_SPIT_CEIL_ID, actor->rot_y.s);
            actor->spit_cooldown.u = SPIDER_CEIL_SPIT_COOLDOWN;
        }
        fire_timer = (u16)actor->turn_timer - 1;
        actor->turn_timer = fire_timer;
        should_stop = 0;
        if (((s16)fire_timer == -1) || ((spider_angle_diff_to_target(actor, ANGLE_45) << SPIDER_TIMER_U16_SHIFT) != 0)) {
            should_stop = 1;
        }
        if ((should_stop != 0) || (actor->sca_flg.s & 1) || (actor->actor_slot_idx != INVALID_IDX_U8)) {
            actor->routine.bytes.routine_2 = 6;
        }
        break;
    case SPIDER_CEIL_SPIT_RECOVER_INIT:
        actor->anim_ctrl = SPIDER_ANIM_LUNGE_RECOVER;
        actor->spd.vec.vx = SPIDER_SPD_WALK;
        actor->routine.bytes.routine_2 = 7;

    case SPIDER_CEIL_SPIT_RECOVER_ANIM:
        actor_apply_local_vel_xz(actor, actor->ai.sub.walk_mode_idx);
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_CEIL_SPIT_DONE:
        actor->routine.s_word = RE2_RTN_MOVE_0;
        actor->ai.sub.attack_cooldown = SPIDER_TIMER_TURN_BASE;
        break;
    }
    spider_play_footstep_se(actor);
}

void spider_ceiling_to_wall(SpiderActor *work, s32 anim_data, s32 anim_work) {

    switch (work->routine.bytes.routine_2) {
    case SPIDER_C2W_INIT:
        work->routine.bytes.routine_2 = 1;
        work->rot_y.u &= ANGLE_MASK;
        work->turn_timer = (work->ai.sub.surface_timer.u - work->rot_y.u) & ANGLE_MASK;
        work->action_timer.s = SPIDER_TURN_STEP_RAND;
        if (work->turn_timer & ANGLE_180) {
            work->turn_timer = (work->rot_y.u - work->ai.sub.surface_timer.u) & ANGLE_MASK;
            work->action_timer.s = -work->action_timer.s;
        }
        work->anim_ctrl = SPIDER_ANIM_TURN_RAND;
    case SPIDER_C2W_ALIGN_YAW:
        if (work->turn_timer > 0) {
            work->rot_y.u += work->action_timer.s;
            work->turn_timer -= SPIDER_TURN_STEP_RAND;
        } else {
            work->routine.bytes.routine_2 = 2;
            work->rot_y.u = work->ai.sub.surface_timer.u;
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_C2W_CLIMB_INIT:
        work->routine.bytes.routine_2 = 3;
        work->spd.s.x.s = SPIDER_SPD_CLIMB_START;
        work->spd.s.z = 0;
        work->col_box.box = k_spider_surface_hitbox_tbl[1];
        work->anim_ctrl = SPIDER_ANIM_SURFACE_CLIMB;
    case SPIDER_C2W_CLIMB_ANIM:
        actor_apply_local_vel_xz(work, work->ai.sub.walk_mode_idx);
        if (skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
            work->routine.s_word = RE2_RTN_MOVE_0;
            work->ai.sub.surface_mode.s = 2;
            work->spd.s.x.s = SPIDER_SPD_CLIMB_EXIT;
            actor_apply_local_vel_xz(work, work->ai.sub.walk_mode_idx);
            work->ai.sub.surface_active_flg.s = 0;
            work->pos.w.y += SPIDER_C2W_DROP_Y_OFS;
            work->ai.sub.ceil_target_y = work->pos.w.y;
            ((Re2GameState *)g_game_state)->ivy_global_flg &= ~SPIDER_SND_EVT_TRANSITION_FLG;
            spider_wall_idle((Re2Actor *)work, anim_data, anim_work);
        }
        break;
    }
    spider_play_footstep_se(work);
}

void spider_ceiling_avoid_peer(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u16 timer;
    SpiderActor *peer;

    peer = RE2_PTR_GET(actor->ai.sub.peer_spider, SpiderActor);
    if (actor->routine.bytes.routine_2 == 0) {
        actor->routine.bytes.routine_2 = 1;
        actor->anim_ctrl = SPIDER_ANIM_WALK_TURN;
        actor->turn_timer = SPIDER_TIMER_TURN_BASE;
        actor->action_timer.s = actor_calc_turn_step_xz(actor, peer->pos.w.x, peer->pos.w.z, SPIDER_TURN_STEP_MED);
    }
    actor->rot_y.u += actor->action_timer.s;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    spider_play_footstep_se(actor);
    spider_calc_leg_stride(actor, 1);
    actor->spd.vec.vx += k_spider_ceil_avoid_speed;
    timer = (u16)actor->turn_timer - 1;
    actor->turn_timer = timer;
    if ((timer << SPIDER_TIMER_U16_SHIFT) == 0) {
        actor->routine.s_word = RE2_RTN_MOVE_0;
    }
    if (!(actor->sca_flg.s & 1)) {
        actor_apply_local_vel_xz(actor, actor->ai.sub.walk_mode_idx);
    }
}

void spider_wall_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    RE2_FPTR_GET((&k_spider_wall_state_tbl)[actor->routine.bytes.routine_1], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_wall_init_pose(void *actor, s32 anim_data, s32 anim_work) {

    if (((SpiderActor *)actor)->ai.sub.wall_dir_idx & 1) {
        ((SpiderActor *)actor)->rot_z.u = 0;
        ((SpiderActor *)actor)->rot_x.u = ((SpiderActor *)actor)->rot_y.u;
    } else {
        ((SpiderActor *)actor)->rot_x.u = 0;
        ((SpiderActor *)actor)->rot_z.u = ANGLE_90;
    }
    ((SpiderActor *)actor)->col_box.box = k_spider_surface_hitbox_tbl[2];
    ((SpiderActor *)actor)->ai.sub.surface_type.s = 1;
    ((SpiderActor *)actor)->ai.sub.surface_timer.s = 0;
    ((SpiderActor *)actor)->anim_ctrl = RE2_BE4(SPIDER_ANIM_FLAGS_STD);
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
}

void spider_wall_idle(Re2Actor *work, s32 anim_data, s32 anim_work) {


    Re2Actor *target;
    s32 dy;
    s32 h;

    spider_wall_init_pose(work, anim_data, anim_work);
    if (work->wall_edge_flg != 0) {
        target = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor);
    } else {
        target = (Re2Actor *)g_player_actor;
    }
    dy = target->pos_y.w - work->pos_y.w;
    if (dy >= SPIDER_WALL_DESC_THRESH_Y) {
        h = aot_get_water_height_at(work->pos_x.w, work->pos_z.w);
        if (h >= work->ground_y) {
            work->timer = (dy - SPIDER_WALL_DESC_BASE_Y) / SPIDER_WALL_DESC_STEP_DIV;
        } else {
            s32 base = work->pos_y.w + SPIDER_WALL_DESC_ALT_OFS_Y;
            work->timer = (h - base) / SPIDER_WALL_DESC_STEP_DIV;
            if (work->timer < 0) {
                work->timer = 0;
            }
        }
        if (work->timer != 0) {
            s32 r = actor_rand_u8();
            work->routine.sbytes.routine_1 = 1;
            work->fx_step = 2;
            work->routine.s16s.lo = 0;
            work->timer += r & 3;
            return;
        }
    }
    work->routine.sbytes.routine_1 = 2;
    work->routine.s16s.lo = SPIDER_SUB_STEP_1;
    work->timer = (actor_rand_u8() & BIT_MASK_4) + SPIDER_TIMER_WALL_IDLE_BASE;
}

void spider_wall_crawl_forward(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->routine.bytes.routine_2 == 0) {
        actor->routine.bytes.routine_2 = 1;
        actor->spd.vec.vx = SPIDER_SPD_WALK;
        actor->spd.vec.vy = 0;
        actor->spd.vec.vz = 0;
        actor->anim_ctrl = SPIDER_ANIM_WALK_TURN;
    }
    if (actor->turn_timer != 0) {
        spider_move_along_surface(actor, 0, 0, 0);
        actor->turn_timer -= 1;
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    spider_play_footstep_se(actor);
    if (actor->turn_timer == 0) {
        actor->routine.s16s.lo = 0;
        actor->routine.bytes.routine_1 = actor->ai.sub.wall_next_state;
        actor->turn_timer = (actor_rand_u8() & BIT_MASK_4) + SPIDER_TIMER_WALL_SHORT_BASE;
    }
}

void spider_wall_wait(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u16 timer;

    if (actor->routine.bytes.routine_2 == 0) {
        actor->routine.bytes.routine_2 = 1;
        actor->anim_ctrl = RE2_BE4(SPIDER_ANIM_FLAGS_STD);
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    timer = (u16)actor->turn_timer - 1;
    actor->turn_timer = timer;
    if ((timer << SPIDER_TIMER_U16_SHIFT) == 0) {
        if (actor->ai.sub.target_is_partner != 0 ? ((actor->dist_partner.w & SPIDER_DIST_MASK) < SPIDER_DIST_MID_THRESH_U) : (actor->dist_player.w < SPIDER_DIST_MID_THRESH_U)) {
            if ((SPIDER_ATTACK_PROB_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                actor->routine.bytes.routine_1 = 7;
            } else {
                actor->routine.bytes.routine_1 = 3;
            }
        } else {
            actor->routine.bytes.routine_1 = 3;
        }
        actor->routine.s16s.lo = 0;
    }
}

void spider_wall_turn_to_target(SpiderActor *work, s32 anim_data, s32 anim_work) {

    switch (work->routine.bytes.routine_2) {
    case SPIDER_WALL_TURN_INIT:
        work->routine.bytes.routine_2 = 1;
        work->action_timer.s = spider_wall_angle_diff_to_target((Re2Actor *)work, SPIDER_TURN_STEP_WALL);
        if (work->action_timer.s == 0) {
            work->routine.bytes.routine_1 = 7;
            work->routine.u16s.lo = 0;
            break;
        }
        work->turn_timer = (work->action_timer.s > 0) ? ANGLE_90 : -ANGLE_90;
        if (work->ai.sub.wall_dir_idx == 0) {
            work->turn_timer = -work->turn_timer;
        }
    case SPIDER_WALL_TURN_STEP_INIT:
        work->routine.bytes.routine_2 = 2;
        work->spit_cooldown.s = (actor_rand_u8() & BIT_MASK_4) + SPIDER_TIMER_WALL_SHORT_BASE;
        work->anim_ctrl = SPIDER_ANIM_WALK_TURN;
    case SPIDER_WALL_TURN_ROTATE:
        spider_rotate_on_wall(work, work->action_timer.s);
        if ((work->ai.sub.surface_timer.u & ANGLE_MASK) == (work->turn_timer & ANGLE_MASK)) {
            work->routine.bytes.routine_1 = 6;
            work->routine.u16s.lo = 0;
        } else if (--work->spit_cooldown.s == 0) {
            work->routine.bytes.routine_2 = 3;
            work->spit_cooldown.s = (actor_rand_u8() & BIT_MASK_4) + 1;
            work->anim_ctrl = RE2_BE4(SPIDER_ANIM_FLAGS_STD);
        }
        break;
    case SPIDER_WALL_TURN_PAUSE:
        if (--work->spit_cooldown.s == 0) {
            work->routine.bytes.routine_2 = 1;
        }
        break;
    }
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    spider_play_footstep_se(work);
}

void spider_wall_turn_for_descent(SpiderActor *work, s32 anim_data, s32 anim_work) {

    s32 v;
    u16 av;

    switch (work->routine.bytes.routine_2) {
    case SPIDER_WALL_DESC_INIT:
        work->routine.bytes.routine_2 = 1;
        if (work->ai.sub.wall_next_state == 0) {
            s16 *tbl = k_spider_wall_descent_angles;
            work->action_timer.s = tbl[actor_rand_u8() & 7];
        } else {
            work->action_timer.s = SPIDER_TURN_STEP_MED;
        }
        work->ai.sub.surface_active_flg.s = 1;
    case SPIDER_WALL_DESC_ROT_INIT:
        work->routine.bytes.routine_2 = 2;
        if (work->ai.sub.wall_next_state == 0) {
            work->spit_cooldown.s = (actor_rand_u8() & BIT_MASK_4) + SPIDER_TIMER_WALL_SHORT_BASE;
        } else {
            work->spit_cooldown.s = -1;
        }
        v = work->action_timer.s;
        if (v < 0) {
            v = -v;
        }
        if (v == SPIDER_TURN_STEP_WALL) {
            work->anim_ctrl = SPIDER_ANIM_WALK_TURN;
        } else {
            work->anim_ctrl = SPIDER_ANIM_FLINCH;
        }
    case SPIDER_WALL_DESC_ROTATE:
        spider_rotate_on_wall(work, work->action_timer.s);
        v = work->action_timer.s;
        if (v < 0) {
            v = -v;
        }
        {
            u16 ang = work->ai.sub.surface_timer.u;
            s32 off;
            av = v;
            off = av - ANGLE_180;
            if ((((ang & ANGLE_MASK) + off) & ANGLE_MASK) <= av * 2) {
                if (((Re2GameState *)g_game_state)->ivy_global_flg & SPIDER_SND_EVT_TRANSITION_FLG) {
                    work->routine.bytes.routine_2 = 4;
                    work->anim_ctrl = RE2_BE4(SPIDER_ANIM_FLAGS_STD);
                } else {
                    work->routine.bytes.routine_2 = 5;
                }
            }
        }
        if (--work->spit_cooldown.s == 0) {
            work->routine.bytes.routine_2 = 3;
            work->spit_cooldown.s = (actor_rand_u8() & BIT_MASK_4) + SPIDER_TIMER_WALL_SHORT_BASE;
            work->anim_ctrl = RE2_BE4(SPIDER_ANIM_FLAGS_STD);
        }
        break;
    case SPIDER_WALL_DESC_PAUSE:
        if (--work->spit_cooldown.s == 0) {
            work->routine.bytes.routine_2 = 1;
        }
        break;
    case SPIDER_WALL_DESC_WAIT_SLOT:
        if (((Re2GameState *)g_game_state)->ivy_global_flg & SPIDER_SND_EVT_TRANSITION_FLG) {
            break;
        }
    case SPIDER_WALL_DESC_CRAWL_INIT:
        work->routine.bytes.routine_2 = 6;
        work->ai.sub.surface_timer.u = ANGLE_180;
        work->ai.sub.surface_active_flg.s = 1;
        ((Re2GameState *)g_game_state)->ivy_global_flg |= SPIDER_SND_EVT_TRANSITION_FLG;
        work->spd.s.x.s = SPIDER_SPD_WALK;
        work->spd.s.y = 0;
        work->spd.s.z = 0;
        work->anim_ctrl = SPIDER_ANIM_WALK_TURN;
        break;
    case SPIDER_WALL_DESC_CRAWL:
        spider_move_along_surface(work, 0, 0, 0);
        if (work->pos.w.y <= work->ai.sub.ceil_target_y) {
            work->pos.w.y = work->ai.sub.ceil_target_y;
            work->routine.bytes.routine_1 = 5;
            work->routine.u16s.lo = 0;
        }
        break;
    }
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    spider_play_footstep_se(work);
}

void spider_wall_to_floor(SpiderActor *work, s32 anim_data, s32 anim_work) {

    s32 dist;
    SpiderActor *s1;
    s32 dx;
    s32 dz;

    dist = SPIDER_DIST_INF_DEC;
    switch (work->routine.bytes.routine_2) {
    case SPIDER_W2F_INIT:
        work->routine.bytes.routine_2 = 1;
        if (work->ai.sub.wall_dir_idx & 1) {
            work->spd.s.x.s = 0;
            work->spd.s.y = SPIDER_SPD_CLIMB_START;
        } else {
            work->spd.s.x.s = SPIDER_SPD_CLIMB_START;
            work->spd.s.y = 0;
        }
        work->spd.s.z = 0;
        work->col_box.box = k_spider_surface_hitbox_tbl[1];
        work->anim_ctrl = RE2_BE4(SPIDER_ANIM_FLAGS_STD);
    case SPIDER_W2F_WAIT_CLEAR:
        s1 = RE2_PTR_GET(work->ai.sub.peer_spider, SpiderActor);
        if (s1 != NULL && s1->routine.bytes.routine_0 != 7) {
            dx = work->pos.w.x - s1->pos.w.x;
            dz = work->pos.w.z - s1->pos.w.z;
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            if (s1->ai.sub.surface_mode.u != 1) {
                dist = SPIDER_DIST_INF_DEC;
            }
        }
        if (dist > SPIDER_DIST_WALL_CLEAR_MIN) {
            work->routine.bytes.routine_2 = 2;
            work->anim_ctrl = SPIDER_ANIM_SURFACE_CLIMB;
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_W2F_CLIMB_DOWN:
        actor_apply_local_vel_yz(work, 0, work->ai.sub.surface_timer.s);
        if (skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
            work->ai.sub.surface_mode.u = 1;
            work->ai.sub.walk_mode_idx = ANGLE_180;
            if (work->ai.sub.wall_dir_idx & 1) {
                work->rot_y.u = work->rot_x.u + ANGLE_180;
            } else {
                work->rot_y.u += ANGLE_180;
            }
            work->rot_z.s = ANGLE_180;
            work->ai.sub.wall_drop_cooldown = SPIDER_W2F_DROP_COOLDOWN;
            work->rot_x.u = 0;
            work->spd.s.x.s = SPIDER_SPD_W2F_EXIT;
            work->pos.w.y -= SPIDER_W2F_DROP_Y_OFS;
            actor_apply_local_vel_xz(work, work->ai.sub.walk_mode_idx);
            work->col_box.box = k_spider_surface_hitbox_tbl[0];
            work->col_box.parts.z_ofs = 0;
            work->routine.s_word = RE2_RTN_MOVE_0;
            work->ai.sub.surface_active_flg.s = 0;
            ((Re2GameState *)g_game_state)->ivy_global_flg &= ~SPIDER_SND_EVT_TRANSITION_FLG;
            work->ai.sub.surface_type.s = 0;
        }
        break;
    }
    spider_play_footstep_se(work);
}

void spider_wall_rush_attack(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    switch (actor->routine.bytes.routine_2) {
    case SPIDER_WALL_RUSH_INIT:
        actor->routine.bytes.routine_2 = 1;
        actor->turn_timer = (actor_rand_u8() & BIT_MASK_4) + SPIDER_TIMER_WALL_IDLE_BASE;
        actor->spd.vec.vx = SPIDER_SPD_LUNGE;
        actor->spd.vec.vy = 0;
        actor->spd.vec.vz = 0;
        actor->anim_ctrl = SPIDER_ANIM_REAR_UP;
    case SPIDER_WALL_RUSH_WINDUP:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
            actor->routine.bytes.routine_2 = 2;
            actor->anim_ctrl = SPIDER_ANIM_LUNGE;
        }
        break;
    case SPIDER_WALL_RUSH_CHARGE:
        spider_move_along_surface(actor, 0, 0, 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        if ((spider_check_wall_margin(actor, actor->ai.sub.surface_timer.s) != 0)
            || (actor->actor_slot_idx != INVALID_IDX_U8)
            || (actor->sca_flg.s & 1)) {
            actor->routine.bytes.routine_2 = 3;
            actor->anim_ctrl = SPIDER_ANIM_LUNGE_RECOVER;
        }
        if (spider_check_melee_targets((Re2Actor *)actor, SPIDER_MELEE_WALL_DIST, SPIDER_MELEE_MAX_Y_DIFF) != 0) {
            actor->routine.bytes.routine_2 = 3;
            actor->anim_ctrl = SPIDER_ANIM_LUNGE_RECOVER;
        }
        break;
    case SPIDER_WALL_RUSH_RECOVER:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
            actor->routine.bytes.routine_1 = 4;
            actor->routine.s16s.lo = 0;
            actor->ai.sub.wall_next_state = 0;
        }
        break;
    }
    spider_play_footstep_se(actor);
}

void spider_wall_spit_attack(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s16 turn_step;
    s32 spit_type;
    switch (actor->routine.bytes.routine_2) {
    case SPIDER_WALL_SPIT_INIT:
        actor->routine.bytes.routine_2 = 1;
        actor->turn_timer = SPIDER_TIMER_SPIT_TURN;
        actor->anim_ctrl = SPIDER_ANIM_FLINCH;
    case SPIDER_WALL_SPIT_AIM_FIRE:
        turn_step = spider_wall_angle_diff_to_target((Re2Actor *)actor, SPIDER_TURN_STEP_MED);
        spider_rotate_on_wall(actor, turn_step);
        if (turn_step == 0 || --actor->turn_timer == 0) {
            actor->routine.bytes.routine_2 = 2;
            actor->anim_ctrl = SPIDER_ANIM_SPIT_WINDUP;
            if ((actor->ai.sub.target_is_partner != 0 ? (actor->dist_partner.w & SPIDER_DIST_MASK) : actor->dist_player.w) < SPIDER_DIST_MID_THRESH_U) {
                spit_type = SPIDER_SPIT_CLOSE_ID;
            } else {
                spit_type = SPIDER_SPIT_FAR_ID;
            }
            spider_spawn_poison_spit(actor, spit_type, spider_calc_wall_spit_angle(actor));
        }
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_WALL_SPIT_RECOVER:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
            actor->routine.bytes.routine_1 = 4;
            actor->routine.s16s.lo = 0;
            actor->ai.sub.wall_next_state = 0;
        }
        break;
    case SPIDER_WALL_SPIT_EXEC:
        if (spider_spit_poison_exec((Re2Actor *)actor, anim_data, anim_work) != 0) {
            actor->routine.bytes.routine_1 = 4;
            actor->routine.s16s.lo = 0;
            actor->ai.sub.wall_next_state = 0;
        }
        break;
    }
    actor_trigger_anim_sfx(actor);
}

s32 spider_calc_wall_spit_angle(void *actor) {
    s16 wall_yaw;

    wall_yaw = ((SpiderActor *)actor)->ai.sub.surface_timer.s;
    if (((SpiderActor *)actor)->ai.sub.wall_dir_idx == 0) {
        wall_yaw = -wall_yaw;
    }
    return ((((SpiderActor *)actor)->ai.sub.wall_dir_idx << SPIDER_WALL_DIR_SHIFT) + (wall_yaw - (wall_yaw >> 2))) & ANGLE_MASK;
}

void spider_wall_ambush_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    RE2_FPTR_GET((&k_spider_wall_ambush_tbl)[actor->routine.bytes.routine_1], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_wall_ambush_init(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    spider_wall_init_pose(actor, anim_data, anim_work);
    actor->routine.bytes.routine_1 = 2;
    actor->routine.s16s.lo = 0;
}

void spider_wall_ambush_wait(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u32 target_dist;

    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    if (actor->ai.sub.target_is_partner != 0) {
        target_dist = actor->dist_partner.w & SPIDER_DIST_MASK;
    } else {
        target_dist = actor->dist_player.w;
    }
    if ((target_dist < SPIDER_DIST_AMBUSH_TRIG_U) || (spider_check_target_near_wall((Re2Actor *)actor, RE2_PTR_GET(actor->ai.sub.cur_wall_hit, SpiderScaWall), actor->ai.sub.wall_dir_idx) != 0)) {
        if (actor->ai.sub.target_is_partner != 0) {
            if ((actor->dist_partner.w & SPIDER_DIST_MASK) >= SPIDER_DIST_MID_THRESH_U) {
                actor->routine.bytes.routine_1 = 3;
            } else {
                actor->routine.bytes.routine_1 = 7;
            }
        } else {
            if (actor->dist_player.w >= SPIDER_DIST_MID_THRESH_U) {
                actor->routine.bytes.routine_1 = 3;
            } else {
                actor->routine.bytes.routine_1 = 7;
            }
        }
        actor->routine.s16s.lo = 0;
    }
}

void spider_damage_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->routine.bytes.routine_2 == 0) {
        actor->ai.sub.hit_weapon_id = actor->routine.bytes.routine_1;
    }
    if (actor->water_y == 0) {
        actor->water_y = aot_get_water_height_at(actor->pos.w.x, actor->pos.w.z);
    }
    RE2_FPTR_GET(k_spider_damage_weapon_tbl[actor->routine.bytes.routine_1 - 1], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_damage_light_dispatch(void *actor, s32 anim_data, s32 anim_work) {
    RE2_FPTR_GET((&k_spider_damage_light_tbl)[((SpiderActor *)actor)->ai.sub.surface_mode.u], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_damage_floor_flinch(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    switch (actor->routine.bytes.routine_2) {
    case SPIDER_FLINCH_INIT:
        actor->routine.bytes.routine_2 = 1;
        actor->anim_ctrl = SPIDER_ANIM_FLINCH;
        if (actor->ai.sub.hit_weapon_id != 1) {
            spider_spawn_fx((Re2Actor *)actor, 0, 0);
        }
    case SPIDER_FLINCH_ANIM:
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        return;
    case SPIDER_FLINCH_RECOVER:
        if (actor->routine.bytes.routine_1 == 1 || ((actor->damage_tier / 3) & BYTE_MASK) == 0) {
            actor->routine.s_word = SPIDER_RTN_EVADE;
        } else {
            actor->routine.s_word = (RE2_BE4((k_spider_flinch_recover_tbl[actor_rand_u8() & 7] << SPIDER_TIMER_U16_SHIFT)) + RE2_RTN_MOVE_0);
        }
        return;
    }
}

void spider_damage_ceiling_flinch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    SpiderAiSub *sub;

    sub = &actor->ai.sub;
    if (sub->surface_active_flg.u != 0) {
        actor->routine.s_word = (RE2_BE4((sub->saved_rno_1 << SPIDER_TIMER_U16_SHIFT) + (sub->saved_rno_2 << 8) + sub->saved_rno_3) + RE2_RTN_MOVE_0);
        if (actor->ai.sub.hit_weapon_id != 1) {
            spider_spawn_fx((Re2Actor *)actor, 0, 0);
        }
        spider_ai_dispatch(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work));
        return;
    }
    spider_damage_floor_flinch(actor, anim_data, anim_work);
}

void spider_damage_wall_flinch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    u8 saved_rno_3;
    SpiderAiSub *sub;

    sub = &actor->ai.sub;
    if (actor->ai.sub.hit_weapon_id != 1) {
        spider_spawn_fx((Re2Actor *)actor, 1, 0);
    }
    if (sub->surface_active_flg.u != 0) {
        saved_rno_3 = sub->saved_rno_3;
        actor->routine.s_word = (RE2_BE4((sub->saved_rno_1 << SPIDER_TIMER_U16_SHIFT) + (sub->saved_rno_2 << 8) + saved_rno_3) + RE2_RTN_MOVE_0);
        spider_ai_dispatch(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work));
        return;
    }
    sub->wall_next_state = 1;
    actor->routine.s_word = SPIDER_RTN_WALL_DROP;
}

void spider_damage_heavy_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    RE2_FPTR_GET((&k_spider_damage_heavy_tbl)[actor->ai.sub.surface_mode.u], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_damage_floor_heavy(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    switch (actor->routine.bytes.routine_2) {
    case SPIDER_FLINCH_INIT:
        actor->routine.bytes.routine_2 = 1;
        actor->anim_ctrl = SPIDER_ANIM_FLINCH;
        spider_sever_random_leg(actor);
    case SPIDER_FLINCH_ANIM:
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        return;
    case SPIDER_FLINCH_RECOVER:
        actor->routine.s_word = SPIDER_RTN_EVADE;
        return;
    }
}

void spider_damage_ceiling_knock_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    u8 saved_rno_3;
    SpiderAiSub *sub;

    sub = &actor->ai.sub;
    if (sub->surface_active_flg.u != 0) {
        spider_sever_random_leg(actor);
        saved_rno_3 = sub->saved_rno_3;
        actor->routine.s_word = (RE2_BE4((sub->saved_rno_1 << SPIDER_TIMER_U16_SHIFT) + (sub->saved_rno_2 << 8) + saved_rno_3) + RE2_RTN_MOVE_0);
        spider_ai_dispatch(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work));
        return;
    }
    if (!(actor->status_flg.u & 1)) {
        RE2_FPTR_GET((&k_spider_damage_ceil_knock_tbl)[actor->routine.bytes.routine_2], SpiderStateFn)(actor, anim_data, anim_work);
        return;
    }
    spider_damage_ceiling_heavy_spawn(actor, anim_data, anim_work);
}

void spider_damage_ceiling_drop_init(SpiderActor *actor) {

    SpiderAiSub *sub;

    sub = &actor->ai.sub;
    actor->routine.bytes.routine_2 = 1;
    actor->spd.vec.vx = 0;
    actor->spd.vec.vy = SPIDER_DROP_GRAV_STEP;
    actor->spd.vec.vz = 0;
    actor->turn_timer = ANGLE_180;
    actor->anim_ctrl = SPIDER_ANIM_FLINCH;
    sub->knock_drop_flg = 1;
    sub->walk_mode_idx = 0;
    actor->be_flg.s &= SPIDER_BE_FLG_AIM_CLEAR_MASK;
    actor->col_flags |= SPIDER_COL_FLG_INVULN;
    spider_sever_random_leg(actor);
    spider_spawn_spiderlings(actor, SPIDER_BABY_SPAWN_AIR_FLG, (actor_rand_u8() & 1) + 1);
}

s32 spider_damage_ceiling_drop_fall(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s16 ground_y;
    s32 sfx_id;

    actor_apply_local_vel_yz(actor, 0, actor->turn_timer);
    actor->spd.vec.vy += SPIDER_DROP_GRAV_STEP;
    if (actor->turn_timer != 0) {
        actor->rot_z.u += ANGLE_45;
        actor->turn_timer -= ANGLE_45;
    }
    ground_y = actor->surface_base_y;
    if (actor->pos.w.y >= ground_y) {
        actor->pos.w.y = ground_y;
        actor->be_flg.s = (actor->be_flg.s & SPIDER_BE_FLG_TOP_CLEAR_MASK) | SPIDER_BE_FLG_AIM_FLOOR;
        if (actor->turn_timer == 0) {
            actor->routine.bytes.routine_2 = 2;
            actor->anim_ctrl = SPIDER_ANIM_DROP_LAND;
        }
        sfx_id = 5;
        if (actor->ai.sub.corpse_water_flg < 0) {
            sfx_id = 6;
        }
        sndmgr_queue_actor_sfx(sfx_id, actor);
    }
    return skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
}

void spider_damage_drop_recover(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    SpiderAiSub *sub;

    sub = &actor->ai.sub;
    if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
        sub->knock_drop_flg = 0;
        sub->surface_mode.u = 0;
        actor->routine.s_word = RE2_RTN_MOVE_0;
        actor->be_flg.s |= SPIDER_BE_FLG_AIM_FLOOR;
        actor->col_flags &= SPIDER_COL_FLG_INVULN_CLR;
    }
}

void spider_damage_ceiling_heavy_spawn(void *actor, s32 anim_data, s32 anim_work) {

    if (((SpiderActor *)actor)->routine.bytes.routine_2 == 0) {
        spider_spawn_spiderlings((SpiderActor *)actor, SPIDER_BABY_SPAWN_AIR_FLG, (actor_rand_u8() & 1) + 1);
    }
    spider_damage_floor_heavy(actor, anim_data, anim_work);
}

void spider_damage_wall_knock_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u8 saved_rno_3;
    SpiderAiSub *sub;

    sub = &actor->ai.sub;
    if (sub->surface_active_flg.u != 0) {
        spider_sever_random_leg(actor);
        saved_rno_3 = sub->saved_rno_3;
        actor->routine.s_word = (RE2_BE4((sub->saved_rno_1 << SPIDER_TIMER_U16_SHIFT) + (sub->saved_rno_2 << 8) + saved_rno_3) + RE2_RTN_MOVE_0);
        spider_ai_dispatch(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work));
        return;
    }
    if (!(actor->status_flg.u & 1)) {
        RE2_FPTR_GET((&k_spider_damage_wall_knock_tbl)[actor->routine.bytes.routine_2], SpiderStateFn)(actor, anim_data, anim_work);
        return;
    }
    spider_sever_random_leg(actor);
    spider_spawn_spiderlings(actor, SPIDER_BABY_SPAWN_AIR_FLG, (actor_rand_u8() & 1) + 1);
    sub->wall_next_state = 1;
    actor->routine.s_word = SPIDER_RTN_WALL_DROP;
}

void spider_damage_wall_drop_init(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    spider_damage_ceiling_drop_init(actor);
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    actor->spd.vec.vx = SPIDER_SPD_WALL_DROP;
    actor->spd.vec.vy = 0;
    actor->spd.vec.vz = 0;
    if (actor->ai.sub.wall_dir_idx & 1) {
        actor->turn_timer = 0;
        actor->action_timer.s = (actor->ai.sub.wall_dir_idx << SPIDER_WALL_DIR_SHIFT) - actor->rot_y.u;
    } else {
        actor->action_timer.s = 0;
        actor->turn_timer = -actor->rot_x.s;
    }
    actor->be_flg.s &= SPIDER_BE_FLG_AIM_CLEAR_MASK;
}

void spider_damage_wall_drop_fall(SpiderActor *work, s32 anim_data, s32 anim_work) {


    s32 sfx_id;
    s16 unused_y;
    s32 wall_dir;

    spider_move_along_surface(work, work->turn_timer, work->action_timer.s, 0);
    work->spd.s.x.u += SPIDER_DROP_GRAV_STEP;
    if ((work->pos.w.y + SPIDER_WALL_LAND_OFS_Y) >= work->surface_base_y) {
        wall_dir = work->ai.sub.wall_dir_idx;
        work->rot_y.s = (s16) -(work->ai.sub.surface_timer.u + ((wall_dir << SPIDER_WALL_DIR_SHIFT) * (wall_dir & 1)));
        work->pos.w.y = work->surface_base_y;
        work->be_flg.s = (work->be_flg.s & SPIDER_BE_FLG_TOP_CLEAR_MASK) | SPIDER_BE_FLG_AIM_FLOOR;
        work->rot_x.s = 0;
        work->rot_z.s = 0;
        work->routine.sbytes.routine_2 = 2;
        work->anim_ctrl = SPIDER_ANIM_DROP_LAND;
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        work->col_box.box = k_spider_surface_hitbox_tbl[0];
        sfx_id = 5;
        work->ai.sub.surface_type.s = 0;
        if (work->ai.sub.corpse_water_flg < 0) {
            sfx_id = 6;
        }
        sndmgr_queue_actor_sfx(sfx_id, work);
    }
}

void spider_damage_pierce_hit(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 leg_idx;

    if (actor->routine.bytes.routine_2 == 0) {
        spider_spawn_fx((Re2Actor *)actor, k_spider_pierce_blood_parts[actor_rand_u8() & 3], 3);
        leg_idx = actor_rand_u8() & 7;
        if (!((actor->ai.sub.severed_leg_mask >> leg_idx) & 1)) {
            spider_spawn_fx((Re2Actor *)actor, (leg_idx * 2) + 3, 3);
        }
        if ((actor->leg_hp_a < 0) || (actor->leg_hp_b < 0) || (actor->leg_hp_c < 0)) {
            spider_sever_random_leg(actor);
            actor->leg_hp_a = 6;
            actor->leg_hp_b = 6;
            actor->leg_hp_c = 6;
        }
    }
    spider_damage_light_dispatch(actor, anim_data, anim_work);
}

void spider_damage_blast_hit(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 part_idx;
    u32 idx;

    actor->routine.bytes.routine_1 = 7;
    spider_damage_heavy_dispatch(actor, anim_data, anim_work);
    for (idx = 0; idx < (u32)(2 - ((actor->damage_tier / 3) & BYTE_MASK)); idx++) {
        part_idx = (actor_rand_u8() & BIT_MASK_4) + 3;
        {
            Re2PartsWork *p = RE2_PTR_GET(actor->parts_ptr, Re2PartsWork);
            p += part_idx;
            if ((p->flags & SPIDER_PART_ATTACHED_MASK) == 1) {
                spider_spawn_fx((Re2Actor *)actor, part_idx, 5);
            }
        }
    }
}

void spider_damage_fire_hit(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 part_idx;
    u32 idx;
    Re2PartsWork *p;

    idx = 0;
    do {
        part_idx = (actor_rand_u8() & BIT_MASK_4) + 3;
        p = &RE2_PTR_GET(actor->parts_ptr, Re2PartsWork)[part_idx];
        if ((p->flags & SPIDER_PART_ATTACHED_MASK) == 1) {
            spider_spawn_fx((Re2Actor *)actor, part_idx, 5);
        }
        idx += 1;
    } while (idx < 5U);
    actor->routine.bytes.routine_1 = 2;
    spider_damage_light_dispatch(actor, anim_data, anim_work);
}

void spider_damage_acid_limb_hit(SpiderActor *work, s32 anim_data, s32 anim_work) {


    s32 leg_idx;
    s32 part_idx;
    s32 part_flags;
    u8 severed_mask;
    Re2PartsWork *leg_part;
    Re2PartsWork *tip_part;
    u8 *leg_state;

    leg_state = work->ai.leg_state;
    leg_idx = actor_rand_u8() & 7;
    part_idx = (leg_idx * 2) + 3;
    if (leg_state[9] >= 3U) {
        severed_mask = leg_state[8];
        if (!(((s32) severed_mask >> leg_idx) & 1)) {
            s32 ang;
            leg_state[8] = severed_mask | (1 << leg_idx);
            leg_state[9] = leg_state[9] - 1;
            leg_part = &RE2_PTR_GET(work->parts_ptr, Re2PartsWork)[part_idx];
            part_flags = leg_part[1].flags;
            tip_part = leg_part + 1;
            if (((Re2GameState *)g_game_state)->opt_flags & 8) {
                part_flags |= SPIDER_PART_ACID_DETACH_FLG;
            }
            leg_part[1].flags = part_flags;
            tip_part->tint_color = SPIDER_TINT_ACID_DARK;
            ang = work->rot_y.u;
            tip_part->scatter_vel_y = SPIDER_GIB_ACID_POS_Y;
            tip_part->detach_state = 0;
            tip_part->scatter_pitch = 0;
            tip_part->detach_timer = SPIDER_TIMER_FLAME_TICK;
            tip_part->scatter_vel_z = 0;
            ang += ANGLE_180;
            tip_part->scatter_yaw = ang;
            ang = work->rot_y.u;
            tip_part->scatter_roll = SPIDER_GIB_ACID_POS_Z;
            tip_part->rot_y = ang;
        }
    }
    spider_spawn_fx((Re2Actor *)work, part_idx, 7);
    tip_part = &RE2_PTR_GET(work->parts_ptr, Re2PartsWork)[part_idx];
    tip_part->tint_color = SPIDER_TINT_ACID_LIGHT;
    work->routine.sbytes.routine_1 = 2;
    spider_damage_light_dispatch(work, anim_data, anim_work);
}

void spider_damage_spark_hit(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    actor->ai.sub.spark_fx_timer = SPIDER_TIMER_SPARK_HIT;
    spider_spawn_fx((Re2Actor *)actor, 0, SPIDER_FX_SPARK_SHOCK);
    actor->routine.bytes.routine_1 = 7;
    spider_damage_heavy_dispatch(actor, anim_data, anim_work);
}

void spider_damage_flame_tick(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 part_idx;
    u32 idx;
    u8 saved_rno_3;
    SpiderAiSub *sub;
    Re2PartsWork *p;

    sub = &actor->ai.sub;
    if (sub->flame_tick_timer == 0) {
        idx = 0;
        do {
            part_idx = (actor_rand_u8() & BIT_MASK_4) + 3;
            p = &RE2_PTR_GET(actor->parts_ptr, Re2PartsWork)[part_idx];
            if ((p->flags & SPIDER_PART_ATTACHED_MASK) == 1) {
                spider_spawn_fx((Re2Actor *)actor, part_idx, 5);
            }
            idx += 1;
        } while (idx < 5U);
        sub->flame_tick_timer = SPIDER_TIMER_FLAME_TICK;
    }
    saved_rno_3 = sub->saved_rno_3;
    actor->routine.s_word = (RE2_BE4((sub->saved_rno_1 << SPIDER_TIMER_U16_SHIFT) + (sub->saved_rno_2 << 8) + saved_rno_3) + RE2_RTN_MOVE_0);
    spider_ai_dispatch(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work));
}

void spider_die_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->routine.bytes.routine_2 == 0) {
        actor->ai.sub.hit_weapon_id = actor->routine.bytes.routine_1;
    }
    if (actor->water_y == 0) {
        actor->water_y = aot_get_water_height_at(actor->pos.w.x, actor->pos.w.z);
    }
    RE2_FPTR_GET(k_spider_die_weapon_tbl[actor->routine.bytes.routine_1 - 1], k_spider_die_weapon_tbl_PcFn)(actor, anim_data, anim_work);
    spider_update_water_float(actor);
    actor_set_defeated_flag(actor);
}

void spider_die_std_dispatch(void *actor, s32 anim_data, s32 anim_work) {
    if (((SpiderActor *)actor)->ai.sub.dying_stage == 0) {
        RE2_FPTR_GET((&k_spider_die_std_surface_tbl)[((SpiderActor *)actor)->ai.sub.surface_mode.u], SpiderStateFn)(actor, anim_data, anim_work);
        return;
    }
    spider_die_burst_spawn_babies(actor, anim_data, anim_work);
}

void spider_die_floor_collapse(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 weapon_id;
    SpiderAiSub *sub;

    sub = &actor->ai.sub;
    if (actor->routine.bytes.routine_2 == 0) {
        actor->routine.bytes.routine_2 = 1;
        actor->anim_ctrl = SPIDER_ANIM_DIE_COLLAPSE;
        if (actor->ai.sub.hit_weapon_id != 1) {
            spider_spawn_fx((Re2Actor *)actor, 0, 0);
        }
        actor->be_flg.s |= SPIDER_BE_FLG_CORPSE;
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH);
    if (*RE2_PTR_GET(actor->keyframe_flg_ptr, s32) & SPIDER_KF_DIE_DONE_BIT) {
        actor->be_flg.s &= SPIDER_BE_FLG_AIM_CLEAR_MASK;
        if (actor->water_y != 0) {
            weapon_id = actor->ai.sub.hit_weapon_id;
            if ((weapon_id >= WPN_GRENADE_EXPL) && ((weapon_id < WPN_GRENADE_ACID) || (weapon_id == WPN_FLAMETHROWER))) {
                spider_spawn_fx((Re2Actor *)actor, 0, 7);
            }
            actor->ai.sub.corpse_water_flg = -1;
            if (actor->ai.sub.float_step.u == 0) {
                actor->ai.sub.float_step.u = 3;
                actor->ai.sub.float_dir = 1;
            }
        }
        actor->routine.s_word = SPIDER_RTN_CORPSE;
        if (sub->acid_dissolve_flg == 0) {
            actor->hp = 1;
            sub->dying_stage = 1;
        }
    }
}

void spider_die_ceiling_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    RE2_FPTR_GET((&k_spider_die_ceiling_tbl)[actor->routine.bytes.routine_2], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_die_ceiling_init(SpiderActor *actor) {

    actor->routine.bytes.routine_2 = 1;
    actor->spd.vec.vy = SPIDER_DROP_GRAV_STEP;
    actor->spd.vec.vx = 0;
    actor->spd.vec.vz = 0;
    actor->rot_z.u = 0;
    actor->anim_ctrl = SPIDER_ANIM_DIE_CEIL_FALL;
    actor->pos.w.y += SPIDER_DIE_CEIL_DROP_Y;
    if (actor->ai.sub.hit_weapon_id != 1) { spider_spawn_fx((Re2Actor *)actor, 0, 0); }
}

void spider_die_ceiling_fall(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 sfx_id;
    SpiderAiSub *sub;

    sub = &actor->ai.sub;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH);
    actor_apply_local_vel_yz(actor, 0, 0);
    actor->spd.vec.vy += SPIDER_DROP_GRAV_STEP;
    if (spider_check_surface_landing(actor, 0, 0, 0) != 0) {
        actor->routine.bytes.routine_2 = 2;
        actor->be_flg.s = (actor->be_flg.s & SPIDER_BE_FLG_HIGH_CLEAR_MASK) | SPIDER_BE_FLG_AIM_LOW;
        sub->surface_mode.u = 0;
        actor->be_flg.s |= SPIDER_BE_FLG_CORPSE;
        sfx_id = 5;
        if (actor->ai.sub.corpse_water_flg < 0) {
            sfx_id = 6;
        }
        sndmgr_queue_actor_sfx(sfx_id, actor);
        spider_spawn_water_splash_ring(actor);
        if (sub->corpse_water_flg < 0) {
            switch (sub->hit_weapon_id) {
            case WPN_GRENADE_EXPL:
            case WPN_GRENADE_FLAME:
            case WPN_FLAMETHROWER:
                spider_spawn_fx((Re2Actor *)actor, 0, 7);
                break;
            }
        }
    }
}

void spider_spawn_water_splash_ring(SpiderActor *actor) {


    Re2SVec sv;
    u32 i;
    Re2PartsWork *p;

    if (actor->ai.sub.surface_active_flg.u != 0) {
        ((Re2GameState *)g_game_state)->ivy_global_flg &= ~SPIDER_SND_EVT_TRANSITION_FLG;
    }
    if (actor->ai.sub.corpse_water_flg <= 0) {
        p = RE2_PTR_GET(actor->parts_ptr, Re2PartsWork);
        for (i = 0; i < 8; i++) {
            sv.vx = p->world_x.s.lo + k_spider_water_splash_offsets[i].vx;
            sv.vy = actor->water_y;
            sv.vz = p->world_z.s.lo + k_spider_water_splash_offsets[i].vz;
            esp_spawn_basic(SPIDER_WATER_SPLASH_ESP, actor->rot_y.s, &k_gte_identity_mtx, &sv);
        }
        actor->ai.sub.float_step.s = 1;
        actor->ai.sub.float_dir = 1;
    }
}

void spider_die_land_finish(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    if (*RE2_PTR_GET(actor->keyframe_flg_ptr, s32) & SPIDER_KF_DIE_DONE_BIT) {
        actor->routine.s_word = SPIDER_RTN_CORPSE;
        actor->be_flg.s &= SPIDER_BE_FLG_AIM_CLEAR_MASK;
        if (actor->ai.sub.acid_dissolve_flg == 0) {
            actor->hp = 1;
            actor->ai.sub.dying_stage = 1;
        }
    }
}

void spider_die_wall_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    RE2_FPTR_GET((&k_spider_die_wall_tbl)[actor->routine.bytes.routine_2], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_die_wall_init(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    actor->routine.bytes.routine_2 = 1;
    actor->turn_timer = ANGLE_180;
    actor->anim_ctrl = SPIDER_RTN_EVADE;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    actor->ai.sub.knock_drop_flg = 1;
    actor->ai.sub.walk_mode_idx = 0;
    actor->spd.vec.vx = SPIDER_SPD_WALL_DROP;
    actor->spd.vec.vy = 0;
    actor->spd.vec.vz = 0;
    if (actor->ai.sub.wall_dir_idx & 1) {
        actor->turn_timer = 0;
        actor->action_timer.s = (actor->ai.sub.wall_dir_idx << SPIDER_WALL_DIR_SHIFT) - actor->rot_y.u;
    } else {
        actor->action_timer.s = 0;
        actor->turn_timer = -actor->rot_x.s;
    }
    if (actor->ai.sub.hit_weapon_id != 1) {
        spider_spawn_fx((Re2Actor *)actor, 0, 0);
    }
}

void spider_die_wall_fall(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    SpiderAiSub *sub;
    s32 v0;
    s32 v1;

    sub = &actor->ai.sub;
    spider_move_along_surface(actor, actor->turn_timer, actor->action_timer.s, 0);
    actor->spd.vec.vx += SPIDER_DROP_GRAV_STEP;
    if (spider_check_surface_landing(actor, SPIDER_WALL_LAND_OFS_Y, 0, 0) != 0) {
        v0 = actor->ai.sub.wall_dir_idx;
        actor->rot_x.u = 0;
        actor->rot_z.u = 0;
        actor->routine.bytes.routine_2 = 2;
        actor->rot_y.u = -(actor->ai.sub.surface_timer.u + ((v0 << 10) * (v0 & 1)));
        sub->surface_mode.u = 0;
        actor->anim_ctrl = SPIDER_ANIM_DIE_CEIL_FALL;
        actor->be_flg.s |= SPIDER_BE_FLG_CORPSE;
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH);
        actor->col_box.box = k_spider_surface_hitbox_tbl[0];
        sub->surface_type.s = 0;
        sndmgr_queue_actor_sfx((actor->ai.sub.corpse_water_flg < 0) ? 6 : 5, actor);
        spider_spawn_water_splash_ring(actor);
        if (sub->corpse_water_flg < 0) {
            v1 = sub->hit_weapon_id;
            if (v1 >= WPN_GRENADE_EXPL && (v1 < WPN_GRENADE_ACID || v1 == WPN_FLAMETHROWER)) {
                spider_spawn_fx((Re2Actor *)actor, 0, 7);
            }
        }
    }
}

s32 spider_die_burst_spawn_babies(void *actor, s32 anim_data, s32 anim_work) {

    s32 ret_val;

    ((SpiderActor *)actor)->anim_ctrl = SPIDER_ANIM_DIE_TWITCH;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH);
    spider_spawn_spiderlings(actor, SPIDER_BABY_SPAWN_GROUND_FLG, (actor_rand_u8() & 3) + 1);
    spider_spawn_fx(actor, 0, 0);
    ((SpiderActor *)actor)->routine.s_word = SPIDER_RTN_CORPSE;
    ret_val = ((SpiderActor *)actor)->be_flg.s | SPIDER_BE_FLG_CORPSE;
    ((SpiderActor *)actor)->be_flg.s = ret_val;
    if (((SpiderActor *)actor)->ai.sub.corpse_water_flg < 0) {
        ret_val = ((SpiderActor *)actor)->water_y + SPIDER_DIE_WATER_Y_OFS;
        ((SpiderActor *)actor)->pos.w.y = ret_val;
    }
    return ret_val;
}

void spider_die_abdomen_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    if (actor->ai.sub.dying_stage == 0) {
        RE2_FPTR_GET((&k_spider_die_abdomen_tbl)[actor->ai.sub.surface_mode.u], SpiderStateFn)(actor, anim_data, anim_work);
        return;
    }
    spider_die_abdomen_finish(actor, anim_data, anim_work);
}

void spider_die_floor_abdomen_burst(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 weapon_id;

    if (actor->routine.bytes.routine_2 == 0) {
        actor->routine.bytes.routine_2 = 1;
        actor->ai.sub.corpse_water_flg = 1;
        actor->anim_ctrl = SPIDER_ANIM_DIE_COLLAPSE;
        actor->be_flg.s |= 2;
        spider_spawn_fx((Re2Actor *)actor, SPIDER_PART_ABDOMEN, 1);
        spider_burst_abdomen_part((Re2Actor *)actor);
        spider_spawn_spiderlings(actor, SPIDER_BABY_SPAWN_GROUND_FLG, (actor_rand_u8() & 3) + 6);
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH);
    if (*RE2_PTR_GET(actor->keyframe_flg_ptr, s32) & SPIDER_KF_BURST_DONE_BIT) {
        if (actor->water_y != 0) {
            weapon_id = actor->ai.sub.hit_weapon_id;
            if ((weapon_id >= WPN_GRENADE_EXPL) && ((weapon_id < WPN_GRENADE_ACID) || (weapon_id == WPN_FLAMETHROWER))) {
                spider_spawn_fx((Re2Actor *)actor, 0, 7);
            }
            actor->ai.sub.corpse_water_flg = -1;
            if (actor->ai.sub.float_step.u == 0) {
                actor->ai.sub.float_step.u = 3;
                actor->ai.sub.float_dir = 1;
            }
        }
        actor->routine.s_word = SPIDER_RTN_CORPSE;
    }
}

void spider_die_ceiling_abdomen_burst(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->routine.bytes.routine_2 == 0) {
        spider_spawn_fx((Re2Actor *)actor, SPIDER_PART_ABDOMEN, 1);
        spider_burst_abdomen_part((Re2Actor *)actor);
        spider_spawn_spiderlings(actor, SPIDER_BABY_SPAWN_AIR_FLG, (actor_rand_u8() & 3) + 6);
    }
    spider_die_ceiling_dispatch(actor, anim_data, anim_work);
}

void spider_die_wall_abdomen_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    RE2_FPTR_GET((&k_spider_die_wall_abdomen_tbl)[actor->routine.bytes.routine_2], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_die_wall_abdomen_init(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    actor->routine.bytes.routine_2 = 1;
    actor->turn_timer = ANGLE_180;
    actor->anim_ctrl = SPIDER_RTN_EVADE;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    actor->ai.sub.knock_drop_flg = 1;
    actor->ai.sub.walk_mode_idx = 0;
    actor->spd.vec.vx = SPIDER_SPD_WALL_DROP;
    actor->spd.vec.vy = 0;
    actor->spd.vec.vz = 0;
    if (actor->ai.sub.wall_dir_idx & 1) {
        actor->turn_timer = 0;
        actor->action_timer.s = (actor->ai.sub.wall_dir_idx << SPIDER_WALL_DIR_SHIFT) - actor->rot_y.u;
    } else {
        actor->action_timer.s = 0;
        actor->turn_timer = -actor->rot_x.s;
    }
    spider_burst_abdomen_part((Re2Actor *)actor);
    spider_spawn_fx((Re2Actor *)actor, SPIDER_PART_ABDOMEN, 1);
    spider_spawn_spiderlings(actor, SPIDER_BABY_SPAWN_AIR_FLG, (actor_rand_u8() & 3) + 6);
}

s32 spider_die_abdomen_finish(void *actor, s32 anim_data, s32 anim_work) {

    s32 ret_val;

    ((SpiderActor *)actor)->anim_ctrl = SPIDER_ANIM_DIE_TWITCH;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH);
    spider_spawn_spiderlings(actor, SPIDER_BABY_SPAWN_GROUND_FLG, (actor_rand_u8() & 3) + 6);
    spider_spawn_fx(actor, SPIDER_PART_ABDOMEN, 1);
    spider_burst_abdomen_part(actor);
    ((SpiderActor *)actor)->routine.s_word = SPIDER_RTN_CORPSE;
    ret_val = ((SpiderActor *)actor)->be_flg.s | SPIDER_BE_FLG_CORPSE;
    ((SpiderActor *)actor)->be_flg.s = ret_val;
    if (((SpiderActor *)actor)->ai.sub.corpse_water_flg < 0) {
        ret_val = ((SpiderActor *)actor)->water_y + SPIDER_DIE_WATER_Y_OFS;
        ((SpiderActor *)actor)->pos.w.y = ret_val;
    }
    return ret_val;
}

void spider_burst_abdomen_part(Re2Actor *work) {

    Re2PartsWork *p;
    u32 flags;
    u32 i;
    work->ik_flg |= 1;
    p = &RE2_PTR_GET(work->parts, Re2PartsWork)[SPIDER_PART_ABDOMEN];
    flags = *(u32 *)p;
    if (((Re2GameState *)g_game_state)->opt_flags & 8) {
        flags |= SPIDER_PART_DETACH_FLG;
    }
    *(u32 *)p = flags;
    p->col_ofs_x = work->rot_y.u + ANGLE_180;
    p->vel_y = -SPIDER_GIB_ABDOMEN_ROT_Y;
    p->ik_limit_c = 0;
    p->cur_rot_z = 0;
    p->ang_vel_x = SPIDER_GIB_ABDOMEN_ANG_VEL_X;
    p->gravity_y = 0;
    p->tint_color = SPIDER_TINT_GIB_DARK;
    spider_spawn_fx((Re2Actor *)work, SPIDER_PART_ABDOMEN, 1);
    for (i = 0; i < 4U; i++) {
        spider_spawn_fx((Re2Actor *)work, SPIDER_PART_ABDOMEN, 2);
    }
}

void spider_die_explosive_burn(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 part_idx;
    s32 fx_id;
    u32 idx;
    Re2PartsWork *p;

    if (actor->routine.bytes.routine_2 == 0) {
        if (actor->ai.sub.dying_stage == 0) {
            fx_id = 4;
            if (actor->water_y != 0) {
                fx_id = 5;
            }
            spider_spawn_fx((Re2Actor *)actor, 0, fx_id);
            idx = 0;
            do {
                part_idx = (actor_rand_u8() & BIT_MASK_4) + 3;
                p = &RE2_PTR_GET(actor->parts_ptr, Re2PartsWork)[part_idx];
                if ((p->flags & SPIDER_PART_ATTACHED_MASK) == 1) {
                    spider_spawn_fx((Re2Actor *)actor, part_idx, fx_id);
                    spider_spawn_fx((Re2Actor *)actor, part_idx, 5);
                }
                idx += 1;
            } while (idx < 3U);
        }
    }
    spider_die_abdomen_dispatch(actor, anim_data, anim_work);
}

void spider_die_fire_char(SpiderActor *work, s32 anim_data, s32 anim_work) {


    u32 i;
    s32 id;
    s32 kind;
    Re2PartsWork *p;
    u32 flags;

    if (work->routine.bytes.routine_2 == 0) {
        if (work->ai.sub.dying_stage == 0) {
            kind = 4;
            if (work->water_y != 0) {
                kind = 5;
            }
            spider_spawn_fx((Re2Actor *)work, 0, kind);
            for (i = 0; i < 4; i++) {
                id = (actor_rand_u8() & BIT_MASK_4) + 3;
                p = RE2_PTR_GET(work->parts_ptr, Re2PartsWork);
                p += id;
                flags = p->flags;
                if ((flags & 1) && (!(((Re2GameStateSaveHi *)g_game_state_save_hi)->detach_fx_flg & 8) || !(flags & SPIDER_PART_DETACH_FLG))) {
                    spider_spawn_fx((Re2Actor *)work, id, kind);
                    spider_spawn_fx((Re2Actor *)work, id, 5);
                }
            }
            spider_tint_body_parts(work, SPIDER_TINT_FIRE_CHAR);
        }
    }
    spider_die_std_dispatch(work, anim_data, anim_work);
}

void spider_die_acid_dissolve(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    Re2PartsWork *abdomen;

    if ((actor->routine.bytes.routine_2 == 0) && (actor->ai.sub.dying_stage == 0)) {
        abdomen = &RE2_PTR_GET(actor->parts_ptr, Re2PartsWork)[SPIDER_PART_ABDOMEN];
        abdomen->flags |= SPIDER_PART_DISSOLVE_FLG;
        abdomen->ang_vel_x = SPIDER_TIMER_DISSOLVE;
        abdomen->col_ofs_x = 0;
        abdomen->vel_y = 0;
        ((s8 *)&abdomen->cur_rot_z)[0] = SPIDER_DISSOLVE_SCALE_INIT;
        ((s8 *)&abdomen->cur_rot_z)[1] = SPIDER_DISSOLVE_SCALE_INIT;
        spider_tint_body_parts(actor, SPIDER_TINT_ACID_DARK);
        spider_spawn_fx((Re2Actor *)actor, SPIDER_PART_ABDOMEN, 7);
        spider_spawn_fx((Re2Actor *)actor, 0, 6);
        spider_spawn_fx((Re2Actor *)actor, 1, 6);
        actor->ai.sub.acid_dissolve_flg = 1;
    }
    spider_die_std_dispatch(actor, anim_data, anim_work);
}

void spider_die_spark_electrocute(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->ai.sub.dying_stage == 0) {
        spider_tint_body_parts(actor, SPIDER_TINT_SPARK_CHAR);
        actor->ai.sub.spark_fx_timer = SPIDER_TIMER_SPARK_DIE;
        spider_spawn_fx((Re2Actor *)actor, SPIDER_PART_ABDOMEN, SPIDER_FX_SPARK_SHOCK);
        spider_spawn_fx((Re2Actor *)actor, 0, SPIDER_FX_SPARK_SHOCK);
    }
    actor->routine.bytes.routine_1 = 2;
    spider_die_std_dispatch(actor, anim_data, anim_work);
}

void spider_state4_noop(void) {

}

void spider_dead_corpse(SpiderActor *work, s32 anim_data, s32 anim_work) {


    u8 timer;

    if (work->routine.bytes.routine_1 == 0) {
        if (skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_data), RE2_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH) != 0) {
            work->routine.bytes.routine_1 = 1U;
            work->spit_cooldown.u = (u8) ((actor_rand_u8() & BIT_MASK_5) + SPIDER_TIMER_WALL_IDLE_BASE);
        }
    } else {
        timer = work->spit_cooldown.u - 1;
        work->spit_cooldown.u = timer;
        if ((timer << SPIDER_TIMER_U8_SHIFT) == 0) {
            work->anim_ctrl = SPIDER_ANIM_DIE_TWITCH;
            work->routine.bytes.routine_1 = 0U;
        }
    }
    if (work->routine.bytes.routine_2 == 0) {
        work->routine.bytes.routine_2 = 1U;
        work->ai.sub.surface_type.s = 2;
        work->action_timer.s = 0;
    }
    if (work->ai.sub.corpse_water_flg < 0) {
        spider_update_water_float(work);
    }
    work->be_flg.s |= SPIDER_BE_FLG_AIM_LOW;
    if (work->pos.w.y < ((Re2GameState *)g_game_state)->player_pos_y.w) {
        work->be_flg.s |= SPIDER_BE_FLG_AIM_MID;
    }
}

void spider_update_blood_pool(SpiderActor *work) {

    Re2ShadowSlot *sub = RE2_PTR_GET(work->col_obj_ptr, Re2ShadowSlot);

    switch (work->ai.sub.surface_type.u) {
    case SPIDER_BLOOD_CHECK_WATER:
        if (aot_get_water_height_at(work->pos.w.x, work->pos.w.z) == 0) {
            work->be_flg.u &= ~SPIDER_BE_FLG_BLOOD_SHADOW;
            break;
        }
    case SPIDER_BLOOD_HIDE_SHADOW:
        work->be_flg.u |= SPIDER_BE_FLG_BLOOD_SHADOW;
        break;
    case SPIDER_BLOOD_POOL_INIT:
        if (aot_get_water_height_at(work->pos.w.x, work->pos.w.z) != 0) {
            break;
        }
        work->ai.sub.surface_type.u = 3;
        shadow_set_slot_color(sub, SPIDER_BLOOD_POOL_RGBA);
        work->blood_pool_cnt = SPIDER_TIMER_BLOOD_POOL;
        work->be_flg.u &= ~SPIDER_BE_FLG_BLOOD_SHADOW;
    case SPIDER_BLOOD_POOL_EXPAND:
        sub->radius_x += 8;
        sub->radius_z += 8;
        if (--work->blood_pool_cnt == 0) {
            work->ai.sub.surface_type.u = 4;
        }
        break;
    case SPIDER_BLOOD_POOL_DONE:
        break;
    }
}

void spider_update_water_float(SpiderActor *work) {
    SpiderAiSub *sub = &work->ai.sub;
    s16 h;

    if (sub->float_step.u != 0) {
        h = work->water_y;
        if (h == 0) {
            sub->corpse_water_flg = 1;
            sub->float_dir = 0;
            work->pos.w.y = work->surface_base_y;
            return;
        }
        switch (sub->float_step.u) {
        case SPIDER_FLOAT_SPLASH_INIT:
            sub->float_step.u = 2;
            work->spd.s.y = SPIDER_SPD_WATER_FLOAT;
            sub->float_pos_y = 0;
        case SPIDER_FLOAT_SINK_RISE:
            sub->float_pos_y += work->spd.s.y;
            {
                s32 y = sub->float_pos_y + SPIDER_DIE_WATER_Y_OFS;
                work->pos.w.y = work->water_y + y;
            }
            work->spd.s.y -= SPIDER_WATER_FLOAT_GRAV;
            if (work->spd.s.y <= 0) {
                if (work->spd.s.y < SPIDER_WATER_FLOAT_MIN_VY) {
                    work->spd.s.y = SPIDER_WATER_FLOAT_MIN_VY;
                }
                if (work->pos.w.y <= work->water_y) {
                    work->pos.w.y = work->water_y;
                    sub->float_step.u = 3;
                }
            } else {
                if (work->pos.w.y >= work->surface_base_y) {
                    work->pos.w.y = work->surface_base_y;
                    work->spd.s.y = 0;
                }
            }
            break;
        case SPIDER_FLOAT_BOB_LOOP:
            {
                s32 y = k_spider_water_bob_offsets[(work->action_timer.u++ & BIT_MASK_6) >> 3] + SPIDER_DIE_WATER_Y_OFS;
                work->pos.w.y = h + y;
            }
            break;
        }
    }
}

void spider_calc_leg_stride(SpiderActor *work, s8 side_idx) {


    Re2Matrix m;
    Re2Matrix *m0;
    Re2PartsWork *p;
    s16 dx;
    s16 dz;
    u8 a;

    m0 = (Re2Matrix *)work->local_mtx;
    p = RE2_PTR_GET(work->parts_ptr, Re2PartsWork);
    gte_rot_matrix_yxz(&work->rot_x.s, m0);
    gte_comp_matrix_asm(m0, (Re2Matrix *)p->local_mtx, &m);
    a = side_idx;
    p = &p[(a << 3) + 4];
    if ((work->ai.sub.severed_leg_mask >> (u8)(side_idx << 2)) & 1) {
        work->spd.s.x.s = 0;
        return;
    }
    gte_comp_matrix_asm(&m, (Re2Matrix *)(p - 1)->local_mtx, &m);
    gte_comp_matrix_asm(&m, (Re2Matrix *)p->local_mtx, &m);
    dx = (s16)m.t[0] - p->world_x.u.lo;
    dz = (s16)m.t[2] - p->world_z.u.lo;
    work->spd.s.x.s = gte_sqrt_u32(dx * dx + dz * dz);
}

s32 spider_angle_diff_to_target(void *actor, s16 max_step) {

    SpiderActor *target;
    s32 ret;

    if (((SpiderActor *)actor)->ai.sub.target_is_partner != 0) {
        target = (SpiderActor *)RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], s32);
    } else {
        target = (SpiderActor *)g_player_actor;
    }
    if (((SpiderActor *)actor)->ai.sub.surface_mode.u != 0) {
        ret = actor_calc_turn_step_xz(actor,
            ((SpiderActor *)actor)->pos.w.x - (target->pos.w.x - ((SpiderActor *)actor)->pos.w.x),
            ((SpiderActor *)actor)->pos.w.z - (target->pos.w.z - ((SpiderActor *)actor)->pos.w.z),
            max_step);
    } else {
        ret = actor_calc_turn_step_xz(actor,
            target->pos.w.x,
            target->pos.w.z,
            max_step);
    }
    return ret;
}

s32 spider_find_adjacent_wall(SpiderActor *work) {

    RE2_PTR_CELL(SpiderScaWall) *p;
    SpiderAiSub *s;
    s32 r;
    s32 ry;

    p = (RE2_PTR_CELL(SpiderScaWall) *)g_sca_hit_list;
    s = &work->ai.sub;
    while (RE2_PTR_GET(*p, SpiderScaWall) != NULL) {
        r = sca_get_box_edge_dir(&work->pos.w.x, RE2_PTR_GET(*p, SpiderScaWall));
        RE2_PTR_SET(s->cur_wall_hit, SpiderScaWall, RE2_PTR_GET(*p++, SpiderScaWall));
        s->surface_timer.s = r << 10;
        ry = (work->rot_y.u + ANGLE_45) & ANGLE_270;
        if (s->surface_timer.s == ry && RE2_PTR_GET(s->cur_wall_hit, SpiderScaWall)->wall_height_limit >= (u32)(-work->pos.w.y / SPIDER_FLOOR_HEIGHT_UNIT)) {
            return (u16)r + 1;
        }
    }
    return 0;
}

void spider_rotate_on_wall(void *actor, s32 angle_step) {
    s16 signed_step = angle_step;
    SpiderAiSub *sub = &((SpiderActor *)actor)->ai.sub;
    u8 wall_dir = sub->wall_dir_idx;
    if (wall_dir & 1) {
        ((SpiderActor *)actor)->rot_y.u += angle_step;
    } else {
        if (!(wall_dir & 2)) {
            signed_step = -angle_step;
        }
        ((SpiderActor *)actor)->rot_x.u += signed_step;
    }
    sub->surface_timer.s += signed_step;
}

void spider_move_along_surface(void *actor, s32 rot_x_ofs, s32 rot_y_ofs, s32 rot_z_ofs) {

    Re2SVec sv;
    Re2Matrix mat;

    sv.vx = ((SpiderActor *)actor)->rot_x.u + rot_x_ofs;
    sv.vy = ((SpiderActor *)actor)->rot_y.u + rot_y_ofs;
    sv.vz = ((SpiderActor *)actor)->rot_z.u + rot_z_ofs;
    gte_rot_matrix_yxz(&sv, &mat);
    gte_apply_matrix_sv_asm(&mat, &((SpiderActor *)actor)->spd.vec, &sv);
    ((SpiderActor *)actor)->pos.w.x += sv.vx;
    ((SpiderActor *)actor)->pos.w.y += sv.vy;
    ((SpiderActor *)actor)->pos.w.z += sv.vz;
}

s32 spider_check_wall_margin(void *actor, s16 dir_angle) {

    SpiderScaWall *wall_hit;
    u8 wall_dir;

    wall_dir = ((SpiderActor *)actor)->ai.sub.wall_dir_idx;
    wall_hit = RE2_PTR_GET(((SpiderActor *)actor)->ai.sub.cur_wall_hit, SpiderScaWall);
    if (wall_dir & 1) {
        dir_angle -= ANGLE_90;
        if ((s16)(dir_angle + (wall_dir << SPIDER_WALL_DIR_SHIFT)) == ANGLE_90) {
            return sca_get_box_side_coord(2, wall_hit) + SPIDER_DIST_WALL_MARGIN > ((SpiderActor *)actor)->pos.w.x;
        } else {
            return sca_get_box_side_coord(0, wall_hit) - SPIDER_DIST_WALL_MARGIN < ((SpiderActor *)actor)->pos.w.x;
        }
    } else {
        if (dir_angle == ANGLE_90) {
            return sca_get_box_side_coord(3, wall_hit) - SPIDER_DIST_WALL_MARGIN < ((SpiderActor *)actor)->pos.w.z;
        } else {
            return sca_get_box_side_coord(1, wall_hit) + SPIDER_DIST_WALL_MARGIN > ((SpiderActor *)actor)->pos.w.z;
        }
    }
}

s32 spider_check_target_near_wall(Re2Actor *work, SpiderScaWall *wall_hit, s32 wall_dir) {

    Re2Actor *target;
    s32 val;

    if (work->wall_edge_flg != 0) {
        target = (Re2Actor *)RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], void);
    } else {
        target = (Re2Actor *)g_player_actor;
    }
    val = sca_get_box_side_coord((s16)wall_dir, wall_hit);
    if (wall_dir & 1) {
        s32 d = target->pos_z.w - val;
        if (d < 0) {
            d = -d;
        }
        if (d < SPIDER_DIST_MID_THRESH) {
            return 1;
        }
    } else {
        s32 d = target->pos_x.w - val;
        if (d < 0) {
            d = -d;
        }
        if (d < SPIDER_DIST_MID_THRESH) {
            return 1;
        }
    }
    return 0;
}

s32 spider_check_other_wall_hit(SpiderActor *actor, s16 check_radius) {

    RE2_PTR_CELL(SpiderScaWall) *p;
    if (sca_check_actor_collision(&actor->pos.w.x, check_radius, 1 << actor->floor_mask_idx, SPIDER_SCA_CHECK_CEIL_BIT) != 0) {
        for (p = (RE2_PTR_CELL(SpiderScaWall) *)g_sca_hit_list; RE2_PTR_GET(*p, SpiderScaWall) != NULL; p++) {
            if (RE2_PTR_GET(*p, SpiderScaWall) != RE2_PTR_GET(actor->ai.sub.cur_wall_hit, SpiderScaWall)) {
                if (RE2_PTR_GET(*p, SpiderScaWall)->wall_height_limit >= (u32)(-actor->pos.w.y / SPIDER_FLOOR_HEIGHT_UNIT)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s16 spider_wall_angle_diff_to_target(Re2Actor *work, s16 max_step) {

    Re2Actor *target;
    u16 s64, s66, s68;
    s16 ret;

    if (work->wall_edge_flg != 0) {
        target = (Re2Actor *)RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], void);
    } else {
        target = (Re2Actor *)g_player_actor;
    }
    s64 = work->rot_x;
    s68 = work->rot_z;
    s66 = work->rot_y.u;
    work->rot_x = 0;
    work->rot_z = 0;
    work->rot_y.u = (work->hit_weapon_id << 10) & ANGLE_MASK;
    ret = actor_calc_turn_step_xz(work, target->pos_x.w, target->pos_z.w, max_step);
    work->rot_x = s64;
    work->rot_y.u = s66;
    work->rot_z = s68;
    return ret;
}

void spider_spawn_fx(Re2Actor *work, u8 part_idx, u8 fx_id) {


    SpiderFxSvec fx_pos;
    SpiderFxSvec surface_ofs;
    Re2Matrix rot_mtx;
    s32 dir;
    s32 tmp;
    Re2PartsWork *p;
    SpiderFxDesc *e;
    s32 id;

    e = &k_spider_fx_desc_tbl[fx_id & BIT_MASK_7];
    tmp = actor_atan2_xz(work->pos_x.s.lo, work->pos_z.s.lo, work->pos_x.s.lo, work->pos_z.s.lo);
    p = RE2_PTR_GET(work->parts, Re2PartsWork);
    p += part_idx;
    dir = (s16)tmp;
    id = e->be_flg & BIT_MASK_7;
    if (e->be_flg & SPIDER_FX_WORLD_SPACE_FLG) {
        fx_pos.vx = 0;
        fx_pos.vy = SPIDER_FX_POS_Y_WORLD;
        fx_pos.vz = 0;
        esp_spawn_basic((id << 24) | (e->fx_part_idx << 16) | e->routine_word, dir, p->world_mtx, &fx_pos);
    } else {
        fx_pos.vx = 0;
        fx_pos.vy = dir;
        fx_pos.vz = 0;
        gte_rot_matrix_yxz(&fx_pos, &rot_mtx);
        surface_ofs.vz = 0;
        surface_ofs.vy = 0;
        surface_ofs.vx = 0;
        switch ((s32)work->spider_ai_state) {
        case SPIDER_SURFACE_CEILING:
            surface_ofs.vy = SPIDER_FX_CEIL_OFS_Y;
            break;
        case SPIDER_SURFACE_WALL:
        case SPIDER_SURFACE_WALL_AMBUSH:
            surface_ofs.vx = SPIDER_FX_WALL_OFS_X;
            break;
        }
        gte_apply_matrix_sv_asm(&rot_mtx, &surface_ofs, &fx_pos);
        fx_pos.vx += p->world_x.u.lo;
        fx_pos.vy += p->world_y.u.lo;
        fx_pos.vz += p->world_z.u.lo;
        if (fx_id & SPIDER_FX_WORLD_SPACE_FLG) {
            fx_pos.vy = work->water_y;
        }
        esp_spawn_basic((id << 24) | (e->fx_part_idx << 16) | e->routine_word, dir, &k_gte_identity_mtx, &fx_pos);
    }
}

void spider_spawn_poison_spit(SpiderActor *work, s32 spit_type, s16 yaw) {

    Re2SVec v1;
    Re2SVec v2;
    Re2Matrix mat;
    Re2PartsWork *p;

    p = RE2_PTR_GET(work->parts_ptr, Re2PartsWork);
    sca_query_floor_ceil_y(&work->pos.w.x, SPIDER_SPIT_SCA_RAD, SPIDER_SCA_CHECK_CEIL_BIT, 0);
    if (!(spit_type & SPIDER_FX_WORLD_SPACE_FLG)) {
        v1.vx = SPIDER_SPIT_OFS_X;
        v1.vy = 0;
        v1.vz = -SPIDER_SPIT_OFS_Z;
        esp_spawn_basic((spit_type << 16) | SPIDER_SPIT_ESP_BASE, yaw, p->world_mtx, &v1);
    } else {
        v1.vx = work->rot_x.u;
        v1.vy = work->rot_y.u;
        v1.vz = work->rot_z.u;
        gte_rot_matrix_yxz(&v1, &mat);
        v2.vx = SPIDER_SPIT_OFS_X;
        v2.vy = 0;
        v2.vz = -SPIDER_SPIT_OFS_Z;
        gte_apply_matrix_sv_asm(&mat, &v2, &v1);
        v1.vx += p->world_x.u.lo;
        v1.vy += p->world_y.u.lo;
        v1.vz += p->world_z.u.lo;
        esp_spawn_basic(((spit_type & BIT_MASK_7) << 16) | SPIDER_SPIT_ESP_BASE, yaw, &k_gte_identity_mtx, &v1);
    }
}

s32 spider_apply_melee_hit(void *actor, s32 is_partner, s32 max_xz_dist) {

    SpiderActor *target;
    s32 hit_ok;
    s32 target_dist;
    s32 dmg_res;

    if (is_partner != 0) {
        target = (SpiderActor *)RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], s32);
        target_dist = ((SpiderActor *)actor)->dist_partner.w & SPIDER_DIST_MASK;
    } else {
        target = (SpiderActor *)g_player_actor;
        target_dist = ((SpiderActor *)actor)->dist_player.w;
    }
    hit_ok = 0;
    if (target_dist < max_xz_dist) {
        hit_ok = 0;
        if (!(target->col_flags & SPIDER_COL_FLG_INVULN)) {
            if (is_partner != 0) {
                dmg_res = partner_ai_apply_damage(actor, SPIDER_MELEE_DAMAGE, 0);
            } else {
                dmg_res = pl_apply_damage(SPIDER_MELEE_DAMAGE, 0);
            }
            if (dmg_res != 2) {
                spider_set_target_damage_state(is_partner, actor_same_facing_hemi(actor, target) & BYTE_MASK);
                return 1;
            }
            spider_set_target_death_state(is_partner);
            return 1;
        }
    }
    return hit_ok;
}

s32 spider_check_melee_targets(Re2Actor *actor, s32 max_xz_dist, s32 max_y_diff) {


    s32 pl_dy;
    s32 partner_dy;

    pl_dy = actor->pos_y.w - ((Re2GameState *)g_game_state)->player_pos_y.w;
    if (pl_dy < 0) {
        pl_dy = -pl_dy;
    }
    if ((pl_dy < max_y_diff) && (spider_apply_melee_hit(actor, 0, max_xz_dist) != 0)) {
        sndmgr_queue_actor_sfx(1, actor);
        pad_rumble_add_small(2, 0);
        pad_rumble_add_large(8, SPIDER_MELEE_RUMBLE_FORCE, 0);
        return 1;
    }
    if (((Re2GameState *)g_game_state)->status_flg & SPIDER_GAME_PARTNER_ACTIVE_FLG) {
        partner_dy = actor->pos_y.w - RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor)->pos_y.w;
        if (partner_dy < 0) {
            partner_dy = -partner_dy;
        }
        if ((partner_dy < max_y_diff) && (spider_apply_melee_hit(actor, 1, max_xz_dist) != 0)) {
            sndmgr_queue_actor_sfx(1, actor);
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 spider_sever_random_leg(SpiderActor *work) {

    s32 leg_ofs;
    s32 leg_idx;
    s32 part_flags;
    u32 end_part_idx;
    u32 start_part_idx;
    u32 part_idx;
    u8 b8;
    u8 *leg_state;
    Re2PartsWork *leg_part;

    leg_state = work->ai.leg_state;
    if (leg_state[SPIDER_LEG_STATE_DONE_IDX] != SPIDER_LEG_STATE_DONE_VAL) {
        leg_idx = actor_rand_u8() & 7;
        if (leg_state[9] >= 3U) {
            b8 = leg_state[8];
            if (!(((s32) b8 >> leg_idx) & 1)) {
                leg_ofs = leg_idx * 2;
                start_part_idx = leg_ofs + 3;
                end_part_idx = leg_ofs + 4;
                leg_state[8] = b8 | (1 << leg_idx);
                leg_state[9] -= 1;
                for (part_idx = start_part_idx; part_idx <= end_part_idx; ) {
                    u16 ang;
                    leg_part = &RE2_PTR_GET(work->parts_ptr, Re2PartsWork)[part_idx];
                    part_flags = leg_part->flags;
                    if (((Re2GameStateSaveHi *)g_game_state_save_hi)->detach_fx_flg & 8) {
                        part_flags |= SPIDER_PART_DETACH_FLG;
                    }
                    leg_part->flags = part_flags;
                    ang = work->rot_y.u;
                    part_idx++;
                    leg_part->ik_limit_c = 0;
                    leg_part->cur_rot_z = SPIDER_GIB_LEG_ROT_Z;
                    leg_part->vel_y = -SPIDER_GIB_LEG_ROT_Y;
                    leg_part->ang_vel_x = SPIDER_GIB_LEG_ANG_VEL_X;
                    leg_part->gravity_y = -SPIDER_GIB_LEG_GRAV_Y;
                    leg_part->tint_color = SPIDER_TINT_GIB_DARK;
                    leg_part->col_ofs_x = ang + ANGLE_180;
                }
                spider_spawn_fx((Re2Actor *)work, start_part_idx, 1);
                return 0;
            }
        }
        spider_spawn_fx((Re2Actor *)work, SPIDER_PART_ABDOMEN_U, 1);
        return 1;
    }
    return 1;
}

void spider_spawn_spiderlings(SpiderActor *work, u16 status_flags, u8 count) {

    SpiderActor *em;
    u32 n;

    if (work->ai.sub.hit_weapon_id == SPIDER_LEG_STATE_DONE_VAL) {
        return;
    }
    n = em_util_find_active_by_type(work, NULL, EM_ID_SPIDER_BABY, 0);
    if (n + count >= SPIDER_BABY_CAP_THRESH) {
        if ((count = SPIDER_BABY_MAX_ACTIVE - n) == 0) {
            return;
        }
    }
    while (count--) {
        em = em_mgr_spawn_enemy(EM_ID_SPIDER_BABY);
        if (em == NULL) {
            break;
        }
        em->status_flg.s = status_flags | (work->water_y != 0);
        em->pos.w.x = work->pos.w.x;
        em->pos.w.y = work->pos.w.y;
        em->pos.w.z = work->pos.w.z;
        if (work->ai.sub.surface_mode.u < 2) {
            em->rot_y.s = (actor_rand_u8() & BYTE_MASK) << 4;
        } else {
            s32 r = (actor_rand_u8() & BYTE_MASK) << 2;
            s32 base = (work->ai.sub.wall_dir_idx << 10) - ANGLE_45;
            em->rot_y.s = base + r;
        }
        em->baby_spawn_param = 1;
        em->col_box.box = k_spider_surface_hitbox_tbl[3];
    }
}

void spider_set_target_damage_state(s32 is_partner, s32 hit_dir) {

    SpiderActor *p;
    if (is_partner != 0) {
        p = (SpiderActor *)RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], u8);
    } else {
        p = (SpiderActor *)g_player_actor;
    }
    p->routine.bytes.routine_0 = 2;
    p->routine.bytes.routine_1 = hit_dir + 2;
    p->routine.bytes.routine_2 = 0;
    p->routine.bytes.routine_3 = 0;
    p->col_flags |= SPIDER_COL_FLG_INVULN;
}

void spider_set_target_death_state(s32 is_partner) {

    SpiderActor *target;

    if (is_partner != 0) {
        target = (SpiderActor *)RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], s32);
    } else {
        target = (SpiderActor *)g_player_actor;
    }
    target->routine.bytes.routine_0 = 3;
    target->routine.bytes.routine_1 = 0;
    target->routine.bytes.routine_2 = 0;
    target->routine.bytes.routine_3 = 0;
}

s32 *spider_select_target(SpiderActor *actor) {

    s32 *target;
    s32 partner_dist;

    target = (void *)g_player_actor;
    actor->ai.sub.target_is_partner = 0;
    if (((Re2GameState *)g_game_state)->status_flg & SPIDER_GAME_PARTNER_ACTIVE_FLG) {
        partner_dist = actor->dist_partner.w;
        if (((partner_dist & SPIDER_DIST_FLAG_MASK) == SPIDER_DIST_PARTNER_VALID) && ((u32)(partner_dist & SPIDER_DIST_MASK) < actor->dist_player.w)) {
            target = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], s32);
            actor->ai.sub.target_is_partner = 1;
        }
    }
    return target;
}

void spider_play_footstep_se(void *actor) {

    s32 sfx_id;

    if (*RE2_PTR_GET(((SpiderActor *)actor)->keyframe_flg_ptr, s32) & SPIDER_KF_FOOTSTEP_SE_BIT) {
        sfx_id = SPIDER_SFX_WATER_STEP;
        if (((SpiderActor *)actor)->water_y == 0) {
            sfx_id = k_spider_footstep_se_tbl[((SpiderActor *)actor)->ai.sub.footstep_se_idx];
        }
        sndmgr_queue_actor_sfx(sfx_id, actor);
        ((SpiderActor *)actor)->ai.sub.footstep_se_idx = (((SpiderActor *)actor)->ai.sub.footstep_se_idx + 1) % 3;
    }
}

void spider_tint_body_parts(void *actor, s32 tint_rgb) {
    u32 i;

    i = 0;
    do {
        Re2PartsWork *p = RE2_PTR_GET(((SpiderActor *)actor)->parts_ptr, Re2PartsWork);
        p += i;
        i += 1;
        p->tint_color = tint_rgb;
    } while (i < SPIDER_PART_COUNT_U);
}

s32 spider_check_surface_landing(void *actor, s32 y_check_ofs, s32 floor_y_ofs, s32 water_y_ofs) {
    s16 water_y = ((SpiderActor *)actor)->water_y;
    s16 ground_y = ((SpiderActor *)actor)->surface_base_y;
    if (water_y < ground_y) {
        if ((((SpiderActor *)actor)->pos.w.y + y_check_ofs) >= water_y) {
            ((SpiderActor *)actor)->pos.w.y = water_y + water_y_ofs;
            ((SpiderActor *)actor)->ai.sub.corpse_water_flg = -1;
            return -1;
        }
    } else {
        if ((((SpiderActor *)actor)->pos.w.y + y_check_ofs) >= ground_y) {
            goto ret1;
        }
    }
    return 0;
ret1:
    ((SpiderActor *)actor)->pos.w.y = ground_y + floor_y_ofs;
    ((SpiderActor *)actor)->ai.sub.corpse_water_flg = 1;
    return 1;
}

void spider_update_spark_fx(SpiderActor *actor) {

    u32 idx;
    u8 part_idx;
    Re2PartsWork *p;

    if (actor->ai.sub.spark_fx_timer != 0) {
        if ((--actor->ai.sub.spark_fx_timer) & 1) {
            for (idx = 0; idx < 3U; idx++) {
                part_idx = k_spider_spark_part_ids[actor_rand_u8() & 7];
                p = &RE2_PTR_GET(actor->parts_ptr, Re2PartsWork)[part_idx];
                if ((p->flags & SPIDER_PART_ATTACHED_MASK) == 1) {
                    spider_spawn_fx((Re2Actor *)actor, part_idx, 9);
                }
            }
        }
    }
}

void spider_set_height_aim_flags(SpiderActor *actor) {

    SpiderActor *p = (SpiderActor *)g_player_actor;
    s32 diff;

    actor->be_flg.s &= SPIDER_BE_FLG_AIM_CLEAR_MASK;
    switch (actor->ai.sub.surface_mode.u) {
    case SPIDER_SURFACE_FLOOR:
        actor->be_flg.s |= SPIDER_BE_FLG_AIM_FLOOR;
        break;
    case SPIDER_SURFACE_CEILING:
        actor->be_flg.s |= SPIDER_BE_FLG_AIM_HIGH;
        break;
    case SPIDER_SURFACE_WALL:
    case SPIDER_SURFACE_WALL_AMBUSH:
        diff = p->pos.w.y - actor->pos.w.y;
        if (diff > SPIDER_AIM_HEIGHT_HIGH) {
            actor->be_flg.s |= SPIDER_BE_FLG_AIM_HIGH;
        } else {
            actor->be_flg.s |= SPIDER_BE_FLG_AIM_CEIL;
            if (diff < SPIDER_AIM_HEIGHT_LOW) {
                actor->be_flg.s |= SPIDER_BE_FLG_AIM_LOW;
            }
        }
        break;
    }
}
