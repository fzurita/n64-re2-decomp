/* enemies/spider/em_spider_ai.c (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_enums.h"
#include "re2_constants.h"

/* Spider AI routine state words */
#define SPIDER_RTN_FLOOR_WALK          0x01010000
#define SPIDER_RTN_WALL_DROP           0x01040000
#define SPIDER_RTN_TURN_TARGET         0x01050000
#define SPIDER_RTN_MELEE_ATTACK        0x01070000
#define SPIDER_RTN_SPIT_ATTACK         0x01080000
#define SPIDER_RTN_EVADE               0x01090000
#define SPIDER_RTN_CORPSE              0x07000000
#define SPIDER_SUB_STEP_1              0x100

/* Spider packed animation control words & playback speeds */
#define SPIDER_ANIM_SPD_STD            0x400
#define SPIDER_ANIM_SPD_DEATH          0x200
#define SPIDER_ANIM_FLAGS_STD          0x300
#define SPIDER_ANIM_FLINCH             0x01000300
#define SPIDER_ANIM_WALL_DROP_START    0x01090000
#define SPIDER_ANIM_WALK_TURN          0x02000300
#define SPIDER_ANIM_TURN_RAND          0x03000300
#define SPIDER_ANIM_REAR_UP            0x04000300
#define SPIDER_ANIM_LUNGE              0x05000300
#define SPIDER_ANIM_LUNGE_RECOVER      0x07000300
#define SPIDER_ANIM_EVADE              0x08000300
#define SPIDER_ANIM_DROP_LAND          0x09000300
#define SPIDER_ANIM_SPIT_FIRE          0x0A000300
#define SPIDER_ANIM_SPIT_WINDUP        0x0B000300
#define SPIDER_ANIM_DIE_COLLAPSE       0x0C000700
#define SPIDER_ANIM_DIE_CEIL_FALL      0x0C090000
#define SPIDER_ANIM_DIE_TWITCH         0x0D000700
#define SPIDER_ANIM_SURFACE_CLIMB      0x0E000300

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
    u8 pad0[0x19A7A];
    u16 footstep_snd_flg;
} SpiderGameStateFootstep;
typedef struct {
    s32 be_flg;
    s16 routine_word;
    s16 routine_2;
    s16 walk_turn_spd;
    u16 walk_flags;
} SpiderFloorWalkParam;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } routine_word;
    u8 pad8[0x5E];
    u16 rot_y;
    u8 pad68[0x178];
    u16 spd_x;
    u8 pad1E2[2];
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1EC[8];
    s16 turn_timer;
    u16 action_timer;
    u8 pad1F8[0x94];
    u32 ai_flags_a;
    u32 ai_flags_b;
    u8 pad294[0x22];
    s16 walk_mode_idx;
    u8 pad2B8[6];
    u8 spider_ai_state;
    u8 pad2BF[0x14];
    u8 wall_edge_flg;
} SpiderFloorWalkWork;
typedef struct {
    s32 be_flg;
    s16 routine_word;
    s16 routine_2;
} SpiderTurnStepEntry;
typedef struct {
    SpiderTurnStepEntry e[2];
} SpiderTurnStepTbl;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine_word;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x180];
    s32 anim_ctrl;
    u8 pad1EC[0xA];
    s16 action_timer;
} SpiderTurnWork;
typedef struct SpiderChaseWork SpiderChaseWork;
struct SpiderChaseWork {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine_word;
    u8 pad08[5];
    u8 actor_slot_idx;
    u8 pad0E[0x1A];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x144];
    u32 sca_flg;
    u8 pad1B0[0x30];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    s16 spd_rot_y;
    s32 anim_ctrl;
    u8 pad1EC[8];
    s16 turn_timer;
    u8 pad1F6[0xBE];
    s16 leg_state_a;
    s16 walk_mode_idx;
    u8 pad2B8[0x1B];
    u8 wall_edge_flg;
};
typedef struct {
    u8 pad00[0x19D3C];
    F5_PTR_CELL(SpiderChaseWork) cur_target_ptr;
} SpiderGameStateChase;
typedef struct {
    u8 pad0[7];
    u8 routine_3;
    u8 pad8[0x5E];
    u16 rot_y;
    u8 pad68[0x180];
    s32 anim_ctrl;
    u8 pad1EC[0x28];
    F5_PTR_CELL(u32) keyframe_flg_ptr;
    u8 pad218[0x74];
    u32 ai_flags_a;
    u32 ai_flags_b;
    u8 pad294[0x22];
    u16 walk_mode_idx;
    u8 pad2B8[6];
    u8 spider_ai_state;
    u8 pad2BF[0x14];
    u8 wall_edge_flg;
} SpiderAttackWork;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x19D3C];
    F5_PTR_CELL(void) cur_target_ptr;
} SpiderGameStateCeilTarget;
typedef struct {
    u8 pad0[0x19A78];
    u16 snd_evt_flg;
} SpiderGameStateCeilSfx;
typedef struct {
    s32 w[8];
} SpiderColBox32;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } routine_word;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0xB8];
    SpiderColBox32 col_box;
    u8 pad140[0xA0];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1EC[8];
    s16 turn_timer;
    s16 action_timer;
    u8 pad1F8[0xBE];
    s16 walk_mode_idx;
    u8 pad2B8[6];
    s8 spider_ai_state;
    u8 pad2BF[3];
    u16 surface_timer;
    u8 pad2C4[4];
    s32 ceil_target_y;
    u8 pad2CC[6];
    s8 surface_active_flg;
} SpiderCeilCrawlWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 snd_evt_flg;
} SpiderGameStateCeilCrawl;
typedef struct {
    s32 d[8];
} SpiderColCopy32;
typedef struct {
    u8 pad00[5];
    s8 routine_1;
    s16 routine_2;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1C0];
    s16 turn_timer;
    u8 pad1F6[0x68];
    s16 surface_base_y;
    u8 pad260[0x6D];
    s8 wall_descend_flg;
    u8 pad2CE[5];
    u8 wall_edge_flg;
} SpiderWallDescendWork;
typedef struct {
    u8 pad00[0x19D3C];
    F5_PTR_CELL(SpiderWallDescendWork) cur_target_ptr;
} SpiderGameStateWallDescend;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    union {
        u16 pair;
        struct {
            u8 sub;
            u8 step;
        } bytes;
    } sub_state;
    u8 pad8[0x1E0];
    s32 anim_ctrl;
    u8 pad1EC[8];
    s16 turn_timer;
    s16 action_timer;
    u8 pad1F8[0xE];
    s8 corpse_timer;
    u8 pad207[0xBB];
    u16 surface_timer;
    u8 pad2C4[8];
    u8 wall_dir_idx;
} SpiderWallClimbWork;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u16 h0, h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine_word;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x1B0];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    s16 spd_rot_y;
    s32 anim_ctrl;
    u8 pad1EC[0xA];
    s16 action_timer;
    u8 pad1F8[0xE];
    s8 corpse_timer;
    u8 pad207[0xBB];
    u16 surface_timer;
    u8 pad2C4[4];
    s32 ceil_target_y;
    u8 pad2CC;
    u8 wall_descend_flg;
    u8 pad2CE[4];
    s8 surface_active_flg;
} SpiderWallAmbushWork;
typedef struct {
    u8 pad00[0x19A78];
    u16 snd_evt_flg;
} SpiderGameStateWallAmbush;
typedef struct SpiderWallDropWork SpiderWallDropWork;
struct SpiderWallDropWork {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } routine_word;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    u16 rot_x;
    u16 rot_y;
    s16 rot_z;
    u8 pad6A[0xB6];
    union {
        SpiderColBox32 box;
        struct {
            s32 w[5];
            s16 z_ofs;
            s32 tail[2];
        } parts;
    } col_box;
    u8 pad140[0xA0];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1EC[0xCA];
    s16 walk_mode_idx;
    u8 pad2B8[6];
    u8 spider_ai_state;
    u8 pad2BF[2];
    s8 surface_type;
    s16 surface_timer;
    u8 pad2C4[8];
    u8 wall_dir_idx;
    u8 pad2CD[1];
    u8 wall_drop_flg;
    u8 pad2CF[3];
    s8 surface_active_flg;
    u8 pad2D3[9];
    F5_PTR_CELL(SpiderWallDropWork) wall_drop_link;
};
typedef struct {
    u8 pad0[0x19A78];
    u16 snd_evt_flg;
} SpiderGameStateWallDrop;
typedef struct {
    s32 w[8];
} SpiderDropCol32;
typedef struct {
    s32 be_flg;
    u8 pad0[2];
    s8 routine_2;
    u8 pad1[0x25];
    s32 pos_y;
    u8 pad2[0x34];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad3[0xB6];
    SpiderDropCol32 col_box;
    u8 pad4[0xA0];
    u16 spd_x;
    u8 pad5[6];
    s32 anim_ctrl;
    u8 pad6[8];
    s16 turn_timer;
    s16 action_timer;
    u8 pad7[0x66];
    s16 surface_base_y;
    u8 pad8[0x61];
    s8 surface_type;
    u16 surface_timer;
    u8 pad9[8];
    u8 wall_dir_idx;
    u8 padA[9];
    s8 corpse_flg;
} SpiderWallFallWork;
typedef struct { s32 be_flg; u8 pad[0x174]; } SpiderPartSlot;
typedef struct {
    u8 pad[0x21962];
    u8 detach_fx_flg;
} SpiderGameStateAcidLimb;
typedef struct {
    s32 be_flg;
    u8 pad0[0x24];
    s16 pos_x;
    s16 pos_x_lo;
    s16 pos_y;
    s16 rot_x_2e;
    u16 pos_z;
    s16 pos_z_lo;
    u8 pad1[0x2C];
    s32 part_world_ofs;
    u8 pad2[0xAD];
    s8 detach_timer;
    u8 pad3[0xC];
    s16 detach_state;
    u8 pad4[0x58];
} SpiderAcidLimbPart;
typedef struct {
    u8 pad0[5];
    s8 routine_1;
    u8 pad1[0x60];
    u16 rot_y;
    u8 pad2[0x1CC];
    F5_PTR_CELL(SpiderAcidLimbPart) parts_ptr;
    u8 pad3[0x7C];
    u8 leg_state_a[8];
    u8 severed_leg_mask;
    u8 severed_leg_cnt;
} SpiderAcidLimbWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 snd_evt_flg;
} SpiderGameStateDieSfx;
typedef struct {
    s16 x;
    s16 pad0;
    s16 z;
    s16 pad1;
} SpiderSplashOffset;
typedef struct {
    s32 w[8];
} SpiderSpawnCol32;
typedef struct { u8 pad[0x21962]; u8 detach_fx_flg; } SpiderGameStateAbdomen;
typedef struct {
    u8 pad0[0x60];
    s32 part_world_ofs;
    u8 pad64[0xCC];
    s16 cur_rot_x;
    s16 cur_rot_y;
    s16 cur_rot_z;
    s16 ang_vel_x;
    s16 ang_vel_y;
    s16 pad13A;
    s16 gravity_y;
    u8 pad13E[0x3A];
} SpiderAbdomenPart;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(SpiderAbdomenPart) parts_ptr;
    u8 pad238[0x24];
    u8 abdomen_flg;
} SpiderAbdomenWork;
typedef struct {
    u32 flags;
    u8 pad04[0x174];
} SpiderFireCharPart;
typedef struct {
    u8 pad00[6];
    u8 routine_2;
    u8 pad07[0x1A1];
    s16 ground_y;
    u8 pad1AA[0x8A];
    F5_PTR_CELL(SpiderFireCharPart) parts;
    u8 pad238[0x88];
    u8 char_timer;
} SpiderFireCharWork;
typedef struct {
    u8 pad00[0x1962];
    u8 detach_fx_flg;
} SpiderGameStateCorpseFx;
typedef struct SpiderCorpseWork {
    s32 be_flg;
    u8 pad_0[0x1];
    u8 routine_1;
    u8 routine_2;
    u8 pad_1[0x25];
    s32 pos_y;
    u8 pad_2[0x1B8];
    s32 anim_ctrl;
    u8 pad_3[0xA];
    s16 action_timer;
    u8 pad_4[0xE];
    u8 corpse_timer;
    u8 pad_5[0xBA];
    s8 surface_type;
    u8 pad_6[0x14];
    s8 corpse_flg;
} SpiderCorpseWork;
typedef struct {
    u8 pad[0x19AAC];
    s32 pl_pos_y;
} SpiderGameStateBloodPool;
typedef struct {
    u8 pad00[4];
    u16 routine_word;
    u16 routine_2;
} SpiderBloodPoolCol;
typedef struct {
    u32 be_flg;
    u8 pad04[0x24];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x1D3];
    s8 blood_pool_cnt;
    F5_PTR_CELL(SpiderBloodPoolCol) col_obj_ptr;
    u8 pad20C[0xB5];
    u8 surface_type;
} SpiderBloodPoolWork;
typedef struct {
    u8 pad0[0x22];
    s8 bob_phase;
    u8 pad23[3];
    u8 float_step;
    s8 float_dir;
    u8 pad28[4];
    s16 pos_y;
} SpiderWaterFloatSub;
typedef struct {
    u8 pad0[0x2C];
    s32 pos_y;
    u8 pad30[0x178];
    s16 ground_y;
    u8 pad1AA[0x38];
    s16 spd_y;
    u8 pad1E4[0x12];
    u16 action_timer;
    u8 pad1F8[0x66];
    s16 surface_base_y;
    u8 pad260[0x54];
    SpiderWaterFloatSub sub;
} SpiderWaterFloatWork;
typedef struct {
    u8 pad00[8];
    MATRIX mat;
    u8 pad28[0x26];
    u16 world_tx_lo;
    u16 pad50;
    u16 world_ty_lo;
    u16 pad54;
    u16 world_tz_lo;
    u8 pad58[0x120];
} SpiderLegStridePart;
typedef struct {
    u8 pad00[0x14];
    MATRIX mat;
    u8 pad34[0x30];
    s16 rot_x;
    u8 pad66[0x17A];
    s16 spd_x;
    u8 pad1E2[0x52];
    F5_PTR_CELL(SpiderLegStridePart) parts;
    u8 pad238[0x84];
    u8 severed_leg_mask;
} SpiderLegStrideWork;
typedef struct {
    u8 pad0[0x19D3C];
    F5_PTR_CELL(s32) cur_target_ptr;
} SpiderGameStateAngle;
typedef struct {
    u8 pad00[0x0C];
    u32 wall_height_limit;
} SpiderWallHitObj;
typedef struct {
    u8 pad00[0x0E];
    s16 wall_dir_yaw;
    F5_PTR_CELL(SpiderWallHitObj) cur_wall_hit;
} SpiderWallNavSub;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pos_y;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0x24C];
    SpiderWallNavSub sub;
} SpiderWallNavWork;
typedef struct {
    u8 pad[0x19D3C];
    F5_PTR_CELL(void) cur_target_ptr;
} SpiderGameStateWallTarget;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
} SpiderTargetPos;
typedef struct {
    u8 pad0[0x2D3];
    u8 wall_edge_flg;
} SpiderWallNearWork;
typedef struct {
    u8 pad0[0x64];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad6A[0x262];
    u8 wall_dir_idx;
    u8 pad2CD[6];
    u8 wall_edge_flg;
} SpiderWallAngleWork;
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
typedef struct {
    u8 pad0[0x38];
    union {
        MATRIX mat;
        struct {
            u8 pad00[0x16];
            u16 tx_lo;
            u16 pad18;
            u16 ty_lo;
            u16 pad1C;
            u16 tz_lo;
        } pos;
    } xform;
    u8 pad58[0x120];
} SpiderFxPart;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x174];
    s16 ground_y;
    u8 pad1AA[0x8A];
    F5_PTR_CELL(SpiderFxPart) parts_ptr;
    u8 pad238[0x86];
    u8 spider_ai_state;
} SpiderFxWork;
typedef struct {
    s16 x, y, z, pad;
} SpiderSpitSvec;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x16];
    u16 world_tx_lo;
    u16 pad50;
    u16 world_ty_lo;
    u16 pad54;
    u16 world_tz_lo;
} SpiderSpitPart;
typedef struct {
    u8 pad00[0x28];
    u8 pos_x[0x3C];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad6A[0x1CA];
    F5_PTR_CELL(SpiderSpitPart) parts_ptr;
} SpiderSpitWork;
typedef struct {
    u8 pad[0x19D3C];
    F5_PTR_CELL(s32) cur_target_ptr;
} SpiderGameStateSpit;
typedef struct {
    u8 pad0[0x4E];
    s16 world_x;
    u8 pad50[6];
    s16 world_z;
} SpiderSplashPart;
typedef struct {
    u8 pad0[0x66];
    s16 yaw;
    u8 pad68[0x140];
    s16 ground_y;
    u8 pad1AA[0x8A];
    F5_PTR_CELL(SpiderSplashPart) parts;
    u8 pad238[0x9A];
    u8 active_flag;
    u8 pad2D3[3];
    s8 splash_cooldown;
    u8 pad2D7[3];
    s8 splash_flag_a;
    s8 splash_flag_b;
} SpiderSplashActor;
typedef struct {
    u8 pad0[0xC];
    u32 height_limit;
} SpiderWallHit;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x16E];
    u8 floor_mask_idx;
    u8 pad1A3[0x121];
    F5_PTR_CELL(SpiderWallHit) cur_wall_hit;
} SpiderWallActor;
typedef struct {
    u8 pad0[0x2C];
    s32 pos_y;
} SpiderPosActor;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_status_flg;
    u8 pad1[0x19AAC - 0x19A60];
    s32 pl_pos_y;
    u8 pad2[0x19D3C - 0x19AB0];
    F5_PTR_CELL(SpiderPosActor) cur_target_ptr;
} SpiderGameStateMelee;
typedef struct {
    u8 pad[0x1962];
    u8 detach_fx_flg;
} SpiderGameStateSeverFx;
typedef struct {
    s32 be_flg;
    u8 pad0[0x5C];
    s32 part_world_ofs;
    u8 pad1[0xCC];
    s16 cur_rot_x;
    s16 cur_rot_y;
    s16 cur_rot_z;
    s16 ang_vel_x;
    s16 ang_vel_y;
    s16 ang_vel_z;
    s16 gravity_y;
    u8 pad2[0x3A];
} SpiderSeverLegPart;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u8 pad1[0x1CC];
    F5_PTR_CELL(SpiderSeverLegPart) parts_ptr;
    u8 pad2[0x7C];
    u8 leg_state_a[0x30];
} SpiderSeverLegWork;
typedef struct {
    u8 pad0[0x60];
    SpiderSpawnCol32 part_world_ofs;
} SpiderBabyInitPreset;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0xB8];
    SpiderSpawnCol32 col_box;
    u8 pad140[0x68];
    s16 ground_y;
    s16 status_flg;
    u8 pad1AC[0xD8];
    s32 baby_spawn_param;
    u8 pad288[0x36];
    u8 spider_ai_state;
    u8 pad2BF[0xD];
    u8 wall_dir_idx;
    u8 pad2CD[0xB];
    u8 baby_cnt;
} SpiderSpawnBabyWork;
typedef struct {
    u8 pad[0x19D3C];
    F5_PTR_CELL(u8) cur_target_ptr;
} SpiderGameStateBabyTarget;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_status_flg;
    u8 pad1[0x19D3C - 0x19A60];
    F5_PTR_CELL(s32) cur_target_ptr;
} SpiderGameStateSelectTgt;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
    u8 pad08[0x286];
    u16 dist_player_lo;
    u8 pad290[2];
    u16 dist_partner_lo;
    u8 pad294[0x20];
    s16 attack_cooldown;
    u8 pad2B6[0x1D];
    u8 target_is_partner;
} SpiderIdleActor;
typedef struct {
    s32 be_flg;
    u8 pad04[0x5C];
    s32 tint_color;
    u8 pad64[0xCC];
    s16 dissolve_rot_x;
    s16 dissolve_rot_y;
    s8 dissolve_scale_x;
    s8 dissolve_scale_y;
    s16 dissolve_timer;
    u8 pad138[0x40];
} SpiderPart;
typedef struct SpiderActor SpiderActor;
typedef struct {
    s16 attack_cooldown;
    s16 walk_mode_idx;
    u8 pad04[2];
    s16 evade_flag;
    u8 severed_leg_mask;
    u8 pad09;
    u8 surface_mode;
    s8 knock_drop_flg;
    u8 dying_stage;
    s8 surface_type;
    s16 surface_timer;
    s32 cur_wall_hit;
    u8 pad14[4];
    u8 wall_dir_idx;
    u8 wall_next_state;
    u8 wall_drop_cooldown;
    u8 saved_rno_1;
    u8 saved_rno_2;
    u8 saved_rno_3;
    u8 surface_active_flg;
    u8 target_is_partner;
    u8 footstep_se_idx;
    u8 acid_dissolve_flg;
    s8 corpse_water_flg;
    u8 spark_fx_timer;
    u8 hit_weapon_id;
    u8 flame_tick_timer;
    u8 float_step;
    s8 float_dir;
    F5_PTR_CELL(SpiderActor) peer_spider;
} SpiderAiSub;
struct SpiderActor {
    s32 be_flg;
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            s16 h2;
        } hl;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } routine;
    u8 pad08[5];
    u8 actor_slot_idx;
    u8 pad0E[0x1A];
    union {
        struct {
            s32 x;
            s32 y;
            s32 z;
        } w;
        struct {
            s16 x_hi;
            s16 x_lo;
            s16 y_hi;
            s16 y_lo;
            s16 z_hi;
            s16 z_lo;
        } h;
    } pos;
    u8 pad34[0x30];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad6A[0xB6];
    SpiderColBox32 col_box;
    u8 pad140[0x62];
    u8 floor_mask_idx;
    u8 pad1A3[5];
    s16 water_y;
    u16 status_flg;
    s32 sca_flg;
    u8 pad1B0[0x30];
    SVECTOR spd;
    s32 anim_ctrl;
    u8 pad1EC;
    s8 leg_hp_a;
    s8 leg_hp_b;
    s8 leg_hp_c;
    u8 pad1F0[2];
    s16 hp;
    s16 turn_timer;
    s16 action_timer;
    u8 pad1F8[0xE];
    u8 spit_cooldown;
    u8 pad207[0xD];
    F5_PTR_CELL(s32) keyframe_flg_ptr;
    u8 pad218[0x1C];
    F5_PTR_CELL(SpiderPart) parts_ptr;
    u8 pad238[0x26];
    s16 surface_base_y;
    u8 pad260[0xE];
    u8 damage_tier;
    u8 col_flags;
    u8 pad270[0x1C];
    union {
        u32 w;
        struct {
            u16 hi;
            u16 lo;
        } h;
    } dist_player;
    union {
        u32 w;
        struct {
            u16 hi;
            u16 lo;
        } h;
    } dist_partner;
    u8 pad294[0x20];
    SpiderAiSub sub;
};

typedef s32 (*SpiderFn0)(void);
typedef s32 (*SpiderStateFn)(void *, s32, s32);

extern u8 g_game_state[];
extern u8 g_game_state_save_hi[];
extern u8 g_player_actor[];
extern F5_PTR_CELL(void) g_sca_hit_list[];
extern SpiderColBox32 k_spider_surface_hitbox_tbl[];
extern SpiderFloorWalkParam k_spider_floor_walk_params[];
extern SpiderTurnStepTbl k_spider_turn_step_tbl;
extern F5_FPTR_CELL(SpiderFn0) k_spider_ceiling_state_tbl;
extern u16 k_spider_ceil_avoid_speed;
extern F5_FPTR_CELL(SpiderFn0) k_spider_wall_state_tbl;
extern s16 k_spider_wall_descent_angles[];
extern F5_FPTR_CELL(SpiderFn0) k_spider_wall_ambush_tbl;
extern F5_FPTR_CELL(SpiderStateFn) k_spider_damage_weapon_tbl[];
extern F5_FPTR_CELL(SpiderStateFn) k_spider_damage_light_tbl;
extern u8 k_spider_flinch_recover_tbl[];
extern F5_FPTR_CELL(SpiderStateFn) k_spider_damage_heavy_tbl;
extern F5_FPTR_CELL(SpiderStateFn) k_spider_damage_ceil_knock_tbl;
extern F5_FPTR_CELL(SpiderStateFn) k_spider_damage_wall_knock_tbl;
extern u8 k_spider_pierce_blood_parts[];
typedef void (*k_spider_die_weapon_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_spider_die_weapon_tbl_PcFn) k_spider_die_weapon_tbl[];
extern F5_FPTR_CELL(SpiderStateFn) k_spider_die_std_surface_tbl;
extern F5_FPTR_CELL(SpiderStateFn) k_spider_die_ceiling_tbl;
extern s32 k_gte_identity_mtx;
extern SpiderSplashOffset k_spider_water_splash_offsets[];
extern F5_FPTR_CELL(SpiderFn0) k_spider_die_wall_tbl;
extern F5_FPTR_CELL(SpiderStateFn) k_spider_die_abdomen_tbl;
extern F5_FPTR_CELL(SpiderFn0) k_spider_die_wall_abdomen_tbl;
extern u8 k_spider_water_bob_offsets[];
extern SpiderFxDesc k_spider_fx_desc_tbl[];
extern u8 k_spider_footstep_se_tbl[];
extern u8 k_spider_spark_part_ids[];

extern void spider_idle_anim_step(void *, s32, s32);
extern void actor_turn_toward_xz(SpiderChaseWork *, s32, s32, s32);
extern void actor_trigger_anim_sfx(void *);
extern s32 sca_check_actor_collision(void *, s32, s32, u32);
extern void spider_ai_dispatch(void *, void *, void *);
extern void actor_set_defeated_flag(void *);
extern void shadow_set_slot_color(SpiderBloodPoolCol *, u32);
extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);
extern s32 sca_get_box_edge_dir(void *, SpiderWallHitObj *);
extern s32 sca_query_floor_ceil_y(void *, s32, s32, s32);
extern s32 actor_same_facing_hemi(void *, void *);
extern s32 pl_apply_damage(s32, s32);
extern s32 partner_ai_apply_damage(void *, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern SpiderSpawnBabyWork *em_mgr_spawn_enemy(s32);
extern s32 em_util_find_active_by_type(void *, void *, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern s32 aot_get_water_height_at(s32, s32);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void gte_apply_matrix_sv_asm(MATRIX *, void *, void *);
extern void gte_rot_matrix_yxz(void *, MATRIX *);
extern s32 gte_sqrt_u32(s32);
extern s32 sca_get_box_side_coord(s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);
s32 spider_spit_poison_exec(SpiderAttackWork *work, s32 anim_data, s32 anim_work);
void spider_wall_idle(SpiderWallDescendWork *work, s32 anim_data, s32 anim_work);
s32 spider_calc_wall_spit_angle(void *actor);
void spider_damage_ceiling_heavy_spawn(void *actor, s32 anim_data, s32 anim_work);
void spider_spawn_water_splash_ring(SpiderSplashActor *actor);
s32 spider_die_burst_spawn_babies(void *actor, s32 anim_data, s32 anim_work);
s32 spider_die_abdomen_finish(void *actor, s32 anim_data, s32 anim_work);
void spider_burst_abdomen_part(SpiderAbdomenWork *work);
void spider_update_water_float(SpiderWaterFloatWork *work);
void spider_calc_leg_stride(SpiderLegStrideWork *work, s8 side_idx);
s32 spider_angle_diff_to_target(void *actor, s16 max_step);
s32 spider_find_adjacent_wall(SpiderWallNavWork *work);
void spider_rotate_on_wall(void *actor, s32 angle_step);
void spider_move_along_surface(void *actor, s32 rot_x_ofs, s32 rot_y_ofs, s32 rot_z_ofs);
s32 spider_check_wall_margin(void *actor, s16 dir_angle);
s32 spider_check_target_near_wall(SpiderWallNearWork *work, s32 wall_hit, s32 wall_dir);
s16 spider_wall_angle_diff_to_target(SpiderWallAngleWork *work, s16 max_step);
void spider_spawn_fx(SpiderFxWork *work, u8 part_idx, u8 fx_id);
void spider_spawn_poison_spit(SpiderSpitWork *work, s32 spit_type, s16 yaw);
s32 spider_check_melee_targets(SpiderPosActor *actor, s32 max_xz_dist, s32 max_y_diff);
s32 spider_sever_random_leg(SpiderSeverLegWork *work);
void spider_spawn_spiderlings(SpiderSpawnBabyWork *work, u16 status_flags, u8 count);
void spider_set_target_damage_state(s32 is_partner, s32 hit_dir);
void spider_set_target_death_state(s32 is_partner);
void spider_play_footstep_se(void *actor);
void spider_tint_body_parts(void *actor, s32 tint_rgb);
s32 spider_check_surface_landing(void *actor, s32 y_check_ofs, s32 floor_y_ofs, s32 water_y_ofs);

void spider_floor_idle(SpiderIdleActor *actor, s32 anim_data, s32 anim_work) {

    s16 s2;
    u16 s1;

    spider_idle_anim_step(actor, anim_data, anim_work);
    if (actor->target_is_partner != 0) {
        s1 = actor->dist_partner_lo;
    } else {
        s1 = actor->dist_player_lo;
    }
    s2 = spider_angle_diff_to_target(actor, ANGLE_11_25);
    spider_angle_diff_to_target(actor, ANGLE_22_5);
    if ((s16)spider_angle_diff_to_target(actor, ANGLE_90) != 0 && s1 < SPIDER_DIST_FAR_TURN_U) {
        actor->routine_word = SPIDER_RTN_TURN_TARGET;
    }
    if (((SpiderGameStateFootstep *)g_game_state)->footstep_snd_flg & 1) {
        actor->routine_word = SPIDER_RTN_EVADE;
        if (actor_rand_u8() & 1) {
            actor->routine_word = SPIDER_RTN_TURN_TARGET;
        }
    }
    if (actor->attack_cooldown == 0) {
        if (s1 < SPIDER_DIST_MELEE_MAX_U && s2 == 0 && s1 > SPIDER_DIST_MID_THRESH_U) {
            actor->routine_word = SPIDER_RTN_MELEE_ATTACK;
        }
        if (s1 < SPIDER_DIST_SPIT_MAX_U && s2 == 0 && s1 > SPIDER_DIST_NEAR_MIN_U) {
            if ((SPIDER_ATTACK_PROB_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                s32 *rno = &actor->routine_word;
                *rno = SPIDER_RTN_SPIT_ATTACK;
            } else {
                s32 *rno = &actor->routine_word;
                *rno = SPIDER_RTN_MELEE_ATTACK;
            }
        }
    }
}

void spider_floor_walk(SpiderFloorWalkWork *work, s32 anim_data, s32 anim_work) {

    switch (work->routine_word.b.b2) {
    case SPIDER_WALK_INIT:
        {
            s32 mot = k_spider_floor_walk_params[work->routine_word.b.b1 - 1].be_flg;
            work->routine_word.b.b2 = 1;
            work->spd_z = 0;
            work->anim_ctrl = (mot << 24) + SPIDER_ANIM_FLAGS_STD;
        }
        work->turn_timer = actor_rand_u8() & SPIDER_WALK_TIMER_MASK;
    case SPIDER_WALK_STEP:
        work->rot_y += spider_angle_diff_to_target(work, k_spider_floor_walk_params[work->routine_word.b.b1 - 1].routine_2);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        spider_play_footstep_se(work);
        spider_calc_leg_stride((SpiderLegStrideWork *)work, 1);
        work->action_timer = work->spd_x;
        work->spd_x += k_spider_floor_walk_params[work->routine_word.b.b1 - 1].walk_flags;
        if (--work->turn_timer == -1 || (work->spider_ai_state == 0 && (work->wall_edge_flg ? (work->ai_flags_b & SPIDER_DIST_MASK) < SPIDER_DIST_WALK_STOP : work->ai_flags_a < SPIDER_DIST_WALK_STOP))) {
            work->routine_word.w = RE2_RTN_MOVE_0;
        }
        break;
    }
    actor_apply_local_vel_xz(work, work->walk_mode_idx);
}

void spider_turn_random(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u16 timer;

    switch (actor->routine.b.b2) {
    case SPIDER_TURN_RAND_INIT:
        actor->anim_ctrl = SPIDER_ANIM_TURN_RAND;
        actor->routine.b.b2 = 1;
        actor->turn_timer = ((actor_rand_u8() & BYTE_MASK) + SPIDER_TIMER_MIN_TICKS) & BIT_MASK_6;
        actor->action_timer = SPIDER_TURN_STEP_RAND;
        if (actor_rand_u8() & 1) {
            actor->action_timer = -SPIDER_TURN_STEP_RAND;
        }
        if (actor->sub.surface_mode != 0) {
            actor->action_timer = -(u16)actor->action_timer;
        }

    case SPIDER_TURN_RAND_STEP:
        actor->rot_y += actor->action_timer;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        spider_play_footstep_se(actor);
        timer = (u16)actor->turn_timer - 1;
        actor->turn_timer = timer;
        if ((s16)timer == -1) {
            actor->routine.w = RE2_RTN_MOVE_0;
        }
        return;
    }
}

void spider_turn_toward_target(SpiderTurnWork *work, s32 anim_data, s32 anim_work) {

    SpiderTurnStepTbl tbl = k_spider_turn_step_tbl;
    s16 d;

    switch (work->routine_word.b.b2) {
    case SPIDER_TURN_TGT_INIT:
        work->anim_ctrl = (tbl.e[work->routine_word.b.b1 - 5].be_flg << 24) + SPIDER_ANIM_FLAGS_STD;
        work->routine_word.b.b2 = 1;
        work->action_timer = (actor_rand_u8() & BIT_MASK_5) + SPIDER_TIMER_TURN_BASE;
    case SPIDER_TURN_TGT_STEP:
        d = spider_angle_diff_to_target(work, tbl.e[work->routine_word.b.b1 - 5].routine_2);
        work->rot_y += d;
        work->action_timer--;
        if (work->action_timer == -1 || d == 0) {
            work->routine_word.b.b2 = 2;
        }
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        spider_play_footstep_se(work);
        break;
    case SPIDER_TURN_TGT_DONE:
        work->routine_word.w = RE2_RTN_MOVE_0;
        break;
    }
}

void spider_floor_melee_attack(SpiderChaseWork *work, s32 anim_data, s32 anim_work) {


    SpiderChaseWork *target;

    if (work->wall_edge_flg != 0) {
        target = F5_PTR_GET(((SpiderGameStateChase *)g_game_state)->cur_target_ptr, SpiderChaseWork);
    } else {
        target = (SpiderChaseWork *)g_player_actor;
    }
    switch (work->routine_word.b.b2) {
    case SPIDER_MELEE_INIT:
        work->anim_ctrl = SPIDER_ANIM_REAR_UP;
        work->routine_word.b.b2 = 1;
        work->spd_z = 0;
    case SPIDER_MELEE_REAR_UP:
        {
            s32 r = skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
            work->spd_x = SPIDER_SPD_WALK;
            work->routine_word.b.b2 += r;
            actor_apply_local_vel_xz(work, 0);
        }
        break;
    case SPIDER_MELEE_AIM_INIT:
        work->anim_ctrl = SPIDER_ANIM_LUNGE;
        work->turn_timer = (actor_rand_u8() & BIT_MASK_5) + SPIDER_TIMER_AIM_BASE;
        work->routine_word.b.b2 = 3;
    case SPIDER_MELEE_AIM_TURN:
        {
            s16 d = actor_calc_turn_step_xz(work, target->pos_x, target->pos_z, SPIDER_TURN_STEP_MED);
            work->rot_y += d;
            skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
            if (d == 0) {
                work->routine_word.b.b2 = 4;
            }
            if (--work->turn_timer == -1) {
                work->routine_word.b.b2 = 6;
            }
        }
        break;
    case SPIDER_MELEE_LUNGE_INIT:
        work->anim_ctrl = SPIDER_ANIM_LUNGE;
        work->routine_word.b.b2 = 5;
        work->turn_timer = (actor_rand_u8() & BIT_MASK_5) + SPIDER_TIMER_MIN_TICKS;
        work->spd_x = SPIDER_SPD_LUNGE;
    case SPIDER_MELEE_LUNGE_STEP:
        {
            s32 flag = 0;
            actor_turn_toward_xz(work, target->pos_x, target->pos_z, SPIDER_TURN_STEP_SLOW);
            actor_apply_local_vel_xz(work, work->walk_mode_idx);
            skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
            if (--work->turn_timer == -1 || work->actor_slot_idx != INVALID_IDX_U8 || (work->sca_flg & 1) ||
                actor_calc_turn_step_xz(work, target->pos_x, target->pos_z, ANGLE_45) != 0) {
                flag = 1;
            }
            if (flag != 0) {
                work->routine_word.b.b2 = 6;
            }
            if (spider_check_melee_targets((SpiderPosActor *)work, SPIDER_MELEE_FLOOR_DIST, SPIDER_MELEE_MAX_Y_DIFF) != 0) {
                work->routine_word.b.b2 = 6;
            }
        }
        break;
    case SPIDER_MELEE_RECOVER_INIT:
        work->anim_ctrl = SPIDER_ANIM_LUNGE_RECOVER;
        work->spd_x = SPIDER_SPD_WALK;
        work->routine_word.b.b2 = 7;
    case SPIDER_MELEE_RECOVER_ANIM:
        actor_apply_local_vel_xz(work, work->walk_mode_idx);
        work->routine_word.b.b2 += skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_MELEE_DONE:
        work->routine_word.w = RE2_RTN_MOVE_0;
        work->leg_state_a = SPIDER_ATTACK_COOLDOWN_INIT;
        break;
    }
    spider_play_footstep_se(work);
}

void spider_spit_poison_state(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u8 pad[4];
    (void)pad;
    switch (actor->routine.b.b2) {
    case SPIDER_SPIT_STATE_INIT:
        actor->routine.b.b2 = 1;
        actor->anim_ctrl = SPIDER_ANIM_SPIT_WINDUP;
        spider_spawn_poison_spit((SpiderSpitWork *)actor, actor->sub.surface_mode + 8, (s16)(actor->rot_y + (u16)actor->sub.walk_mode_idx));
    case SPIDER_SPIT_STATE_ANIM:
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_SPIT_STATE_EXEC:
        if (spider_spit_poison_exec((SpiderAttackWork *)actor, anim_data, anim_work) != 0) {
finish_spit:
            actor->routine.w = RE2_RTN_MOVE_0;
            actor->sub.attack_cooldown = SPIDER_ATTACK_COOLDOWN_INIT;
        }
        break;
    case SPIDER_SPIT_STATE_DONE:
        goto finish_spit;
    }
    spider_play_footstep_se(actor);
    actor_trigger_anim_sfx(actor);
}

s32 spider_spit_poison_exec(SpiderAttackWork *work, s32 anim_data, s32 anim_work) {


    s32 id;

    switch (work->routine_3) {
    case SPIDER_SPIT_EXEC_INIT:
        work->routine_3 = 1;
        work->anim_ctrl = SPIDER_ANIM_SPIT_FIRE;
    case SPIDER_SPIT_EXEC_FIRE:
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        if (*F5_PTR_GET(work->keyframe_flg_ptr, u32) & SPIDER_KF_SPIT_FIRE_BIT) {
            work->routine_3 = 2;
            sndmgr_queue_actor_sfx(3, work);
            if (work->spider_ai_state < 2) {
                spider_spawn_poison_spit((SpiderSpitWork *)work, work->spider_ai_state + 8, (s16)(work->rot_y + work->walk_mode_idx));
            } else {
                if ((work->wall_edge_flg != 0) ? ((work->ai_flags_b & SPIDER_DIST_MASK) < SPIDER_DIST_SPIT_CLOSE) : (work->ai_flags_a < SPIDER_DIST_SPIT_CLOSE)) {
                    id = SPIDER_SPIT_CLOSE_ID;
                } else {
                    id = SPIDER_SPIT_FAR_ID;
                }
                spider_spawn_poison_spit((SpiderSpitWork *)work, id, spider_calc_wall_spit_angle(work));
            }
        }
        break;
    case SPIDER_SPIT_EXEC_FOLLOW:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
            work->routine_3 = 3;
        }
        break;
    case SPIDER_SPIT_EXEC_DONE:
        return 1;
    }
    return 0;
}

void spider_sidestep_evade(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    MATRIX rot_mtx;
    SVECTOR move_vec;
    SpiderActor *a3;

    if (actor->sub.target_is_partner != 0) {
        a3 = (SpiderActor *)F5_PTR_GET(((SpiderGameStateCeilTarget *)g_game_state)->cur_target_ptr, void);
    } else {
        a3 = (SpiderActor *)g_player_actor;
    }
    switch (actor->routine.b.b2) {
    case SPIDER_EVADE_INIT:
        actor->anim_ctrl = SPIDER_ANIM_EVADE;
        actor->routine.b.b2 = 1;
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
        gte_apply_matrix_sv_asm(&rot_mtx, &move_vec, &actor->spd);
    case SPIDER_EVADE_STEP:
        actor->rot_y += spider_angle_diff_to_target(actor, SPIDER_TURN_STEP_EVADE);
        actor_apply_local_vel_xz(actor, actor->sub.walk_mode_idx + actor->turn_timer);
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_EVADE_DONE:
        actor->routine.w = RE2_RTN_MOVE_0;
        actor->sub.evade_flag = 0;
        break;
    }
}

void spider_ceiling_dispatch(SpiderActor *actor) {
    F5_FPTR_GET((&k_spider_ceiling_state_tbl)[actor->routine.b.b1], SpiderFn0)();
}

void spider_ceiling_idle(SpiderIdleActor *actor, s32 anim_data, s32 anim_work) {

    s16 s2;
    u16 s1;

    spider_idle_anim_step(actor, anim_data, anim_work);
    if (actor->target_is_partner != 0) {
        s1 = actor->dist_partner_lo;
    } else {
        s1 = actor->dist_player_lo;
    }
    s2 = spider_angle_diff_to_target(actor, ANGLE_11_25);
    spider_angle_diff_to_target(actor, ANGLE_22_5);
    spider_angle_diff_to_target(actor, ANGLE_90);
    if (((SpiderGameStateFootstep *)g_game_state)->footstep_snd_flg & 1) {
        actor->routine_word = SPIDER_RTN_EVADE;
        if (actor_rand_u8() & 1) {
            actor->routine_word = SPIDER_RTN_TURN_TARGET;
        }
    }
    if (actor->attack_cooldown == 0) {
        if (s1 > SPIDER_DIST_MID_THRESH_U && s1 < SPIDER_DIST_MELEE_MAX_U) {
            if (s2 != 0) {
                s32 *rno = &actor->routine_word;
                *rno = SPIDER_RTN_FLOOR_WALK;
            } else if ((SPIDER_ATTACK_PROB_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                s32 *rno = &actor->routine_word;
                *rno = SPIDER_RTN_MELEE_ATTACK;
            } else {
                s32 *rno = &actor->routine_word;
                *rno = SPIDER_RTN_FLOOR_WALK;
            }
        }
        if (s1 < SPIDER_DIST_MID_THRESH_U && s2 == 0) {
            if ((SPIDER_ATTACK_PROB_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                s32 *rno = &actor->routine_word;
                *rno = SPIDER_RTN_SPIT_ATTACK;
            } else {
                s32 *rno = &actor->routine_word;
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

    spider_floor_walk((SpiderFloorWalkWork *)actor, anim_data, anim_work);
    s1 = F5_PTR_GET(actor->sub.peer_spider, SpiderActor);
    s2 = SPIDER_DIST_INF;
    if (s1 != NULL && s1->routine.b.b0 != 7) {
        dx = actor->pos.w.x - s1->pos.w.x;
        dz = actor->pos.w.z - s1->pos.w.z;
        s2 = gte_sqrt_u32(dx * dx + dz * dz);
        if (s1->sub.surface_mode < 2U) {
            s2 = SPIDER_DIST_INF;
        }
    }
    if (sca_check_actor_collision(&actor->pos, SPIDER_SCA_CHECK_RADIUS, 1 << actor->floor_mask_idx, SPIDER_SCA_CHECK_WALL_BIT) == 0 &&
        sca_check_actor_collision(&actor->pos, SPIDER_SCA_CHECK_RADIUS, 1 << actor->floor_mask_idx, SPIDER_SCA_CHECK_CEIL_BIT) != 0) {
        if (s2 < SPIDER_DIST_WALL_MARGIN) {
            actor->routine.b.b1 = (s1 != NULL) ? SPIDER_CEIL_SUB_AVOID_PEER : 4;
            actor->routine.hl.h2 = 0;
        } else if (actor->sub.wall_drop_cooldown == 0 && !(((SpiderGameStateCeilSfx *)g_game_state)->snd_evt_flg & SPIDER_SND_EVT_TRANSITION_FLG)) {
            actor->sub.wall_dir_idx = spider_find_adjacent_wall((SpiderWallNavWork *)actor);
            if (actor->sub.wall_dir_idx != 0) {
                { u32 z = F5_PTR_ADDR(actor); if ((z << 1) & 1U) { actor->sub.wall_dir_idx = 0; } }
                ok = 0;
                actor->sub.wall_dir_idx -= 1;
                if (spider_check_wall_margin(actor, ANGLE_90) == 0) {
                    ok = spider_check_wall_margin(actor, -ANGLE_90) == 0;
                }
                if (ok != 0 && spider_check_target_near_wall((SpiderWallNearWork *)actor, actor->sub.cur_wall_hit, actor->sub.wall_dir_idx) != 0) {
                    actor->routine.b.b1 = SPIDER_CEIL_SUB_CLIMB_WALL;
                    actor->routine.hl.h2 = 0;
                    actor->sub.surface_active_flg = 1;
                    ((SpiderGameStateCeilSfx *)g_game_state)->snd_evt_flg |= SPIDER_SND_EVT_TRANSITION_FLG;
                }
            }
        } else {
            actor->routine.b.b1 = 4;
            actor->routine.hl.h2 = 0;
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

    switch (actor->routine.b.b2) {
    case SPIDER_CEIL_SPIT_INIT:
        actor->anim_ctrl = SPIDER_ANIM_REAR_UP;
        actor->routine.b.b2 = 1;
        actor->spd.vz = 0;

    case SPIDER_CEIL_SPIT_WINDUP:
        anim_done = skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        actor->spd.vx = SPIDER_SPD_WALK;
        actor->routine.b.b2 += anim_done;
        actor_apply_local_vel_xz(actor, actor->sub.walk_mode_idx);
        break;
    case SPIDER_CEIL_SPIT_AIM_INIT:
        actor->anim_ctrl = SPIDER_ANIM_LUNGE;
        actor->turn_timer = (actor_rand_u8() & BIT_MASK_5) + SPIDER_TIMER_CEIL_AIM_BASE;
        actor->routine.b.b2 = 3;

    case SPIDER_CEIL_SPIT_AIM_TURN:
        turn_step = spider_angle_diff_to_target(actor, SPIDER_TURN_STEP_MED);
        actor->rot_y += turn_step;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        if ((turn_step << SPIDER_TIMER_U16_SHIFT) == 0) {
            actor->routine.b.b2 = 4;
        }
        aim_timer = (u16)actor->turn_timer - 1;
        actor->turn_timer = aim_timer;
        if ((s16)aim_timer == -1) {
            actor->routine.b.b2 = 6;
        }
        break;
    case SPIDER_CEIL_SPIT_FIRE_INIT:
        actor->anim_ctrl = SPIDER_ANIM_LUNGE;
        actor->routine.b.b2 = 5;
        actor->turn_timer = (actor_rand_u8() & BIT_MASK_5) + SPIDER_TIMER_MIN_TICKS;
        actor->spit_cooldown = 1;
        actor->spd.vx = SPIDER_SPD_LUNGE;

    case SPIDER_CEIL_SPIT_FIRE_LOOP:
        actor->rot_y += spider_angle_diff_to_target(actor, SPIDER_TURN_STEP_SLOW);
        actor_apply_local_vel_xz(actor, actor->sub.walk_mode_idx);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        spit_cd = actor->spit_cooldown - 1;
        actor->spit_cooldown = spit_cd;
        if ((spit_cd << SPIDER_TIMER_U8_SHIFT) == 0) {
            sndmgr_queue_actor_sfx(3, actor);
            spider_spawn_poison_spit((SpiderSpitWork *)actor, SPIDER_SPIT_CEIL_ID, (s16)actor->rot_y);
            actor->spit_cooldown = SPIDER_CEIL_SPIT_COOLDOWN;
        }
        fire_timer = (u16)actor->turn_timer - 1;
        actor->turn_timer = fire_timer;
        should_stop = 0;
        if (((s16)fire_timer == -1) || ((spider_angle_diff_to_target(actor, ANGLE_45) << SPIDER_TIMER_U16_SHIFT) != 0)) {
            should_stop = 1;
        }
        if ((should_stop != 0) || (actor->sca_flg & 1) || (actor->actor_slot_idx != INVALID_IDX_U8)) {
            actor->routine.b.b2 = 6;
        }
        break;
    case SPIDER_CEIL_SPIT_RECOVER_INIT:
        actor->anim_ctrl = SPIDER_ANIM_LUNGE_RECOVER;
        actor->spd.vx = SPIDER_SPD_WALK;
        actor->routine.b.b2 = 7;

    case SPIDER_CEIL_SPIT_RECOVER_ANIM:
        actor_apply_local_vel_xz(actor, actor->sub.walk_mode_idx);
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_CEIL_SPIT_DONE:
        actor->routine.w = RE2_RTN_MOVE_0;
        actor->sub.attack_cooldown = SPIDER_TIMER_TURN_BASE;
        break;
    }
    spider_play_footstep_se(actor);
}

void spider_ceiling_to_wall(SpiderCeilCrawlWork *work, s32 anim_data, s32 anim_work) {

    switch (work->routine_word.b.b2) {
    case SPIDER_C2W_INIT:
        work->routine_word.b.b2 = 1;
        work->rot_y &= ANGLE_MASK;
        work->turn_timer = (work->surface_timer - work->rot_y) & ANGLE_MASK;
        work->action_timer = SPIDER_TURN_STEP_RAND;
        if (work->turn_timer & ANGLE_180) {
            work->turn_timer = (work->rot_y - work->surface_timer) & ANGLE_MASK;
            work->action_timer = -work->action_timer;
        }
        work->anim_ctrl = SPIDER_ANIM_TURN_RAND;
    case SPIDER_C2W_ALIGN_YAW:
        if (work->turn_timer > 0) {
            work->rot_y += work->action_timer;
            work->turn_timer -= SPIDER_TURN_STEP_RAND;
        } else {
            work->routine_word.b.b2 = 2;
            work->rot_y = work->surface_timer;
        }
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_C2W_CLIMB_INIT:
        work->routine_word.b.b2 = 3;
        work->spd_x = SPIDER_SPD_CLIMB_START;
        work->spd_z = 0;
        work->col_box = k_spider_surface_hitbox_tbl[1];
        work->anim_ctrl = SPIDER_ANIM_SURFACE_CLIMB;
    case SPIDER_C2W_CLIMB_ANIM:
        actor_apply_local_vel_xz(work, work->walk_mode_idx);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
            work->routine_word.w = RE2_RTN_MOVE_0;
            work->spider_ai_state = 2;
            work->spd_x = SPIDER_SPD_CLIMB_EXIT;
            actor_apply_local_vel_xz(work, work->walk_mode_idx);
            work->surface_active_flg = 0;
            work->pos_y += SPIDER_C2W_DROP_Y_OFS;
            work->ceil_target_y = work->pos_y;
            ((SpiderGameStateCeilCrawl *)g_game_state)->snd_evt_flg &= ~SPIDER_SND_EVT_TRANSITION_FLG;
            spider_wall_idle((SpiderWallDescendWork *)work, anim_data, anim_work);
        }
        break;
    }
    spider_play_footstep_se(work);
}

void spider_ceiling_avoid_peer(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u16 timer;
    SpiderActor *peer;

    peer = F5_PTR_GET(actor->sub.peer_spider, SpiderActor);
    if (actor->routine.b.b2 == 0) {
        actor->routine.b.b2 = 1;
        actor->anim_ctrl = SPIDER_ANIM_WALK_TURN;
        actor->turn_timer = SPIDER_TIMER_TURN_BASE;
        actor->action_timer = actor_calc_turn_step_xz(actor, peer->pos.w.x, peer->pos.w.z, SPIDER_TURN_STEP_MED);
    }
    actor->rot_y += actor->action_timer;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    spider_play_footstep_se(actor);
    spider_calc_leg_stride((SpiderLegStrideWork *)actor, 1);
    actor->spd.vx += k_spider_ceil_avoid_speed;
    timer = (u16)actor->turn_timer - 1;
    actor->turn_timer = timer;
    if ((timer << SPIDER_TIMER_U16_SHIFT) == 0) {
        actor->routine.w = RE2_RTN_MOVE_0;
    }
    if (!(actor->sca_flg & 1)) {
        actor_apply_local_vel_xz(actor, actor->sub.walk_mode_idx);
    }
}

void spider_wall_dispatch(SpiderActor *actor) {
    F5_FPTR_GET((&k_spider_wall_state_tbl)[actor->routine.b.b1], SpiderFn0)();
}

void spider_wall_init_pose(void *actor, s32 anim_data, s32 anim_work) {

    if (((SpiderActor *)actor)->sub.wall_dir_idx & 1) {
        ((SpiderActor *)actor)->rot_z = 0;
        ((SpiderActor *)actor)->rot_x = ((SpiderActor *)actor)->rot_y;
    } else {
        ((SpiderActor *)actor)->rot_x = 0;
        ((SpiderActor *)actor)->rot_z = ANGLE_90;
    }
    ((SpiderActor *)actor)->col_box = k_spider_surface_hitbox_tbl[2];
    ((SpiderActor *)actor)->sub.surface_type = 1;
    ((SpiderActor *)actor)->sub.surface_timer = 0;
    ((SpiderActor *)actor)->anim_ctrl = SPIDER_ANIM_FLAGS_STD;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
}

void spider_wall_idle(SpiderWallDescendWork *work, s32 anim_data, s32 anim_work) {


    SpiderWallDescendWork *target;
    s32 dy;
    s32 h;

    spider_wall_init_pose(work, anim_data, anim_work);
    if (work->wall_edge_flg != 0) {
        target = F5_PTR_GET(((SpiderGameStateWallDescend *)g_game_state)->cur_target_ptr, SpiderWallDescendWork);
    } else {
        target = (SpiderWallDescendWork *)g_player_actor;
    }
    dy = target->pos_y - work->pos_y;
    if (dy >= SPIDER_WALL_DESC_THRESH_Y) {
        h = aot_get_water_height_at(work->pos_x, work->pos_z);
        if (h >= work->surface_base_y) {
            work->turn_timer = (dy - SPIDER_WALL_DESC_BASE_Y) / SPIDER_WALL_DESC_STEP_DIV;
        } else {
            s32 base = work->pos_y + SPIDER_WALL_DESC_ALT_OFS_Y;
            work->turn_timer = (h - base) / SPIDER_WALL_DESC_STEP_DIV;
            if (work->turn_timer < 0) {
                work->turn_timer = 0;
            }
        }
        if (work->turn_timer != 0) {
            s32 r = actor_rand_u8();
            work->routine_1 = 1;
            work->wall_descend_flg = 2;
            work->routine_2 = 0;
            work->turn_timer += r & 3;
            return;
        }
    }
    work->routine_1 = 2;
    work->routine_2 = SPIDER_SUB_STEP_1;
    work->turn_timer = (actor_rand_u8() & BIT_MASK_4) + SPIDER_TIMER_WALL_IDLE_BASE;
}

void spider_wall_crawl_forward(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->routine.b.b2 == 0) {
        actor->routine.b.b2 = 1;
        actor->spd.vx = SPIDER_SPD_WALK;
        actor->spd.vy = 0;
        actor->spd.vz = 0;
        actor->anim_ctrl = SPIDER_ANIM_WALK_TURN;
    }
    if (actor->turn_timer != 0) {
        spider_move_along_surface(actor, 0, 0, 0);
        actor->turn_timer -= 1;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    spider_play_footstep_se(actor);
    if (actor->turn_timer == 0) {
        actor->routine.hl.h2 = 0;
        actor->routine.b.b1 = actor->sub.wall_next_state;
        actor->turn_timer = (actor_rand_u8() & BIT_MASK_4) + SPIDER_TIMER_WALL_SHORT_BASE;
    }
}

void spider_wall_wait(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u16 timer;

    if (actor->routine.b.b2 == 0) {
        actor->routine.b.b2 = 1;
        actor->anim_ctrl = SPIDER_ANIM_FLAGS_STD;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    timer = (u16)actor->turn_timer - 1;
    actor->turn_timer = timer;
    if ((timer << SPIDER_TIMER_U16_SHIFT) == 0) {
        if (actor->sub.target_is_partner != 0 ? ((actor->dist_partner.w & SPIDER_DIST_MASK) < SPIDER_DIST_MID_THRESH_U) : (actor->dist_player.w < SPIDER_DIST_MID_THRESH_U)) {
            if ((SPIDER_ATTACK_PROB_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                actor->routine.b.b1 = 7;
            } else {
                actor->routine.b.b1 = 3;
            }
        } else {
            actor->routine.b.b1 = 3;
        }
        actor->routine.hl.h2 = 0;
    }
}

void spider_wall_turn_to_target(SpiderWallClimbWork *work, s32 anim_data, s32 anim_work) {

    switch (work->sub_state.bytes.sub) {
    case SPIDER_WALL_TURN_INIT:
        work->sub_state.bytes.sub = 1;
        work->action_timer = spider_wall_angle_diff_to_target((SpiderWallAngleWork *)work, SPIDER_TURN_STEP_WALL);
        if (work->action_timer == 0) {
            work->routine_1 = 7;
            work->sub_state.pair = 0;
            break;
        }
        work->turn_timer = (work->action_timer > 0) ? ANGLE_90 : -ANGLE_90;
        if (work->wall_dir_idx == 0) {
            work->turn_timer = -work->turn_timer;
        }
    case SPIDER_WALL_TURN_STEP_INIT:
        work->sub_state.bytes.sub = 2;
        work->corpse_timer = (actor_rand_u8() & BIT_MASK_4) + SPIDER_TIMER_WALL_SHORT_BASE;
        work->anim_ctrl = SPIDER_ANIM_WALK_TURN;
    case SPIDER_WALL_TURN_ROTATE:
        spider_rotate_on_wall(work, work->action_timer);
        if ((work->surface_timer & ANGLE_MASK) == (work->turn_timer & ANGLE_MASK)) {
            work->routine_1 = 6;
            work->sub_state.pair = 0;
        } else if (--work->corpse_timer == 0) {
            work->sub_state.bytes.sub = 3;
            work->corpse_timer = (actor_rand_u8() & BIT_MASK_4) + 1;
            work->anim_ctrl = SPIDER_ANIM_FLAGS_STD;
        }
        break;
    case SPIDER_WALL_TURN_PAUSE:
        if (--work->corpse_timer == 0) {
            work->sub_state.bytes.sub = 1;
        }
        break;
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    spider_play_footstep_se(work);
}

void spider_wall_turn_for_descent(SpiderWallAmbushWork *work, s32 anim_data, s32 anim_work) {

    s32 v;
    u16 av;

    switch (work->routine_word.b.b2) {
    case SPIDER_WALL_DESC_INIT:
        work->routine_word.b.b2 = 1;
        if (work->wall_descend_flg == 0) {
            s16 *tbl = k_spider_wall_descent_angles;
            work->action_timer = tbl[actor_rand_u8() & 7];
        } else {
            work->action_timer = SPIDER_TURN_STEP_MED;
        }
        work->surface_active_flg = 1;
    case SPIDER_WALL_DESC_ROT_INIT:
        work->routine_word.b.b2 = 2;
        if (work->wall_descend_flg == 0) {
            work->corpse_timer = (actor_rand_u8() & BIT_MASK_4) + SPIDER_TIMER_WALL_SHORT_BASE;
        } else {
            work->corpse_timer = -1;
        }
        v = work->action_timer;
        if (v < 0) {
            v = -v;
        }
        if (v == SPIDER_TURN_STEP_WALL) {
            work->anim_ctrl = SPIDER_ANIM_WALK_TURN;
        } else {
            work->anim_ctrl = SPIDER_ANIM_FLINCH;
        }
    case SPIDER_WALL_DESC_ROTATE:
        spider_rotate_on_wall(work, work->action_timer);
        v = work->action_timer;
        if (v < 0) {
            v = -v;
        }
        {
            u16 ang = work->surface_timer;
            s32 off;
            av = v;
            off = av - ANGLE_180;
            if ((((ang & ANGLE_MASK) + off) & ANGLE_MASK) <= av * 2) {
                if (((SpiderGameStateWallAmbush *)g_game_state)->snd_evt_flg & SPIDER_SND_EVT_TRANSITION_FLG) {
                    work->routine_word.b.b2 = 4;
                    work->anim_ctrl = SPIDER_ANIM_FLAGS_STD;
                } else {
                    work->routine_word.b.b2 = 5;
                }
            }
        }
        if (--work->corpse_timer == 0) {
            work->routine_word.b.b2 = 3;
            work->corpse_timer = (actor_rand_u8() & BIT_MASK_4) + SPIDER_TIMER_WALL_SHORT_BASE;
            work->anim_ctrl = SPIDER_ANIM_FLAGS_STD;
        }
        break;
    case SPIDER_WALL_DESC_PAUSE:
        if (--work->corpse_timer == 0) {
            work->routine_word.b.b2 = 1;
        }
        break;
    case SPIDER_WALL_DESC_WAIT_SLOT:
        if (((SpiderGameStateWallAmbush *)g_game_state)->snd_evt_flg & SPIDER_SND_EVT_TRANSITION_FLG) {
            break;
        }
    case SPIDER_WALL_DESC_CRAWL_INIT:
        work->routine_word.b.b2 = 6;
        work->surface_timer = ANGLE_180;
        work->surface_active_flg = 1;
        ((SpiderGameStateWallAmbush *)g_game_state)->snd_evt_flg |= SPIDER_SND_EVT_TRANSITION_FLG;
        work->spd_x = SPIDER_SPD_WALK;
        work->spd_y = 0;
        work->spd_z = 0;
        work->anim_ctrl = SPIDER_ANIM_WALK_TURN;
        break;
    case SPIDER_WALL_DESC_CRAWL:
        spider_move_along_surface(work, 0, 0, 0);
        if (work->pos_y <= work->ceil_target_y) {
            work->pos_y = work->ceil_target_y;
            work->routine_word.b.b1 = 5;
            work->routine_word.h.h2 = 0;
        }
        break;
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    spider_play_footstep_se(work);
}

void spider_wall_to_floor(SpiderWallDropWork *work, s32 anim_data, s32 anim_work) {

    s32 dist;
    SpiderWallDropWork *s1;
    s32 dx;
    s32 dz;

    dist = SPIDER_DIST_INF_DEC;
    switch (work->routine_word.b.b2) {
    case SPIDER_W2F_INIT:
        work->routine_word.b.b2 = 1;
        if (work->wall_dir_idx & 1) {
            work->spd_x = 0;
            work->spd_y = SPIDER_SPD_CLIMB_START;
        } else {
            work->spd_x = SPIDER_SPD_CLIMB_START;
            work->spd_y = 0;
        }
        work->spd_z = 0;
        work->col_box.box = k_spider_surface_hitbox_tbl[1];
        work->anim_ctrl = SPIDER_ANIM_FLAGS_STD;
    case SPIDER_W2F_WAIT_CLEAR:
        s1 = F5_PTR_GET(work->wall_drop_link, SpiderWallDropWork);
        if (s1 != NULL && s1->routine_word.b.b0 != 7) {
            dx = work->pos_x - s1->pos_x;
            dz = work->pos_z - s1->pos_z;
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            if (s1->spider_ai_state != 1) {
                dist = SPIDER_DIST_INF_DEC;
            }
        }
        if (dist > SPIDER_DIST_WALL_CLEAR_MIN) {
            work->routine_word.b.b2 = 2;
            work->anim_ctrl = SPIDER_ANIM_SURFACE_CLIMB;
        }
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_W2F_CLIMB_DOWN:
        actor_apply_local_vel_yz(work, 0, work->surface_timer);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
            work->spider_ai_state = 1;
            work->walk_mode_idx = ANGLE_180;
            if (work->wall_dir_idx & 1) {
                work->rot_y = work->rot_x + ANGLE_180;
            } else {
                work->rot_y += ANGLE_180;
            }
            work->rot_z = ANGLE_180;
            work->wall_drop_flg = SPIDER_W2F_DROP_COOLDOWN;
            work->rot_x = 0;
            work->spd_x = SPIDER_SPD_W2F_EXIT;
            work->pos_y -= SPIDER_W2F_DROP_Y_OFS;
            actor_apply_local_vel_xz(work, work->walk_mode_idx);
            work->col_box.box = k_spider_surface_hitbox_tbl[0];
            work->col_box.parts.z_ofs = 0;
            work->routine_word.w = RE2_RTN_MOVE_0;
            work->surface_active_flg = 0;
            ((SpiderGameStateWallDrop *)g_game_state)->snd_evt_flg &= ~SPIDER_SND_EVT_TRANSITION_FLG;
            work->surface_type = 0;
        }
        break;
    }
    spider_play_footstep_se(work);
}

void spider_wall_rush_attack(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    switch (actor->routine.b.b2) {
    case SPIDER_WALL_RUSH_INIT:
        actor->routine.b.b2 = 1;
        actor->turn_timer = (actor_rand_u8() & BIT_MASK_4) + SPIDER_TIMER_WALL_IDLE_BASE;
        actor->spd.vx = SPIDER_SPD_LUNGE;
        actor->spd.vy = 0;
        actor->spd.vz = 0;
        actor->anim_ctrl = SPIDER_ANIM_REAR_UP;
    case SPIDER_WALL_RUSH_WINDUP:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
            actor->routine.b.b2 = 2;
            actor->anim_ctrl = SPIDER_ANIM_LUNGE;
        }
        break;
    case SPIDER_WALL_RUSH_CHARGE:
        spider_move_along_surface(actor, 0, 0, 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        if ((spider_check_wall_margin(actor, actor->sub.surface_timer) != 0)
            || (actor->actor_slot_idx != INVALID_IDX_U8)
            || (actor->sca_flg & 1)) {
            actor->routine.b.b2 = 3;
            actor->anim_ctrl = SPIDER_ANIM_LUNGE_RECOVER;
        }
        if (spider_check_melee_targets((SpiderPosActor *)actor, SPIDER_MELEE_WALL_DIST, SPIDER_MELEE_MAX_Y_DIFF) != 0) {
            actor->routine.b.b2 = 3;
            actor->anim_ctrl = SPIDER_ANIM_LUNGE_RECOVER;
        }
        break;
    case SPIDER_WALL_RUSH_RECOVER:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
            actor->routine.b.b1 = 4;
            actor->routine.hl.h2 = 0;
            actor->sub.wall_next_state = 0;
        }
        break;
    }
    spider_play_footstep_se(actor);
}

void spider_wall_spit_attack(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s16 turn_step;
    s32 spit_type;
    switch (actor->routine.b.b2) {
    case SPIDER_WALL_SPIT_INIT:
        actor->routine.b.b2 = 1;
        actor->turn_timer = SPIDER_TIMER_SPIT_TURN;
        actor->anim_ctrl = SPIDER_ANIM_FLINCH;
    case SPIDER_WALL_SPIT_AIM_FIRE:
        turn_step = spider_wall_angle_diff_to_target((SpiderWallAngleWork *)actor, SPIDER_TURN_STEP_MED);
        spider_rotate_on_wall(actor, turn_step);
        if (turn_step == 0 || --actor->turn_timer == 0) {
            actor->routine.b.b2 = 2;
            actor->anim_ctrl = SPIDER_ANIM_SPIT_WINDUP;
            if ((actor->sub.target_is_partner != 0 ? (actor->dist_partner.w & SPIDER_DIST_MASK) : actor->dist_player.w) < SPIDER_DIST_MID_THRESH_U) {
                spit_type = SPIDER_SPIT_CLOSE_ID;
            } else {
                spit_type = SPIDER_SPIT_FAR_ID;
            }
            spider_spawn_poison_spit((SpiderSpitWork *)actor, spit_type, spider_calc_wall_spit_angle(actor));
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        break;
    case SPIDER_WALL_SPIT_RECOVER:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
            actor->routine.b.b1 = 4;
            actor->routine.hl.h2 = 0;
            actor->sub.wall_next_state = 0;
        }
        break;
    case SPIDER_WALL_SPIT_EXEC:
        if (spider_spit_poison_exec((SpiderAttackWork *)actor, anim_data, anim_work) != 0) {
            actor->routine.b.b1 = 4;
            actor->routine.hl.h2 = 0;
            actor->sub.wall_next_state = 0;
        }
        break;
    }
    actor_trigger_anim_sfx(actor);
}

s32 spider_calc_wall_spit_angle(void *actor) {
    s16 wall_yaw;

    wall_yaw = ((SpiderActor *)actor)->sub.surface_timer;
    if (((SpiderActor *)actor)->sub.wall_dir_idx == 0) {
        wall_yaw = -wall_yaw;
    }
    return ((((SpiderActor *)actor)->sub.wall_dir_idx << SPIDER_WALL_DIR_SHIFT) + (wall_yaw - (wall_yaw >> 2))) & ANGLE_MASK;
}

void spider_wall_ambush_dispatch(SpiderActor *actor) {
    F5_FPTR_GET((&k_spider_wall_ambush_tbl)[actor->routine.b.b1], SpiderFn0)();
}

void spider_wall_ambush_init(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    spider_wall_init_pose(actor, anim_data, anim_work);
    actor->routine.b.b1 = 2;
    actor->routine.hl.h2 = 0;
}

void spider_wall_ambush_wait(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u32 target_dist;

    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    if (actor->sub.target_is_partner != 0) {
        target_dist = actor->dist_partner.w & SPIDER_DIST_MASK;
    } else {
        target_dist = actor->dist_player.w;
    }
    if ((target_dist < SPIDER_DIST_AMBUSH_TRIG_U) || (spider_check_target_near_wall((SpiderWallNearWork *)actor, actor->sub.cur_wall_hit, actor->sub.wall_dir_idx) != 0)) {
        if (actor->sub.target_is_partner != 0) {
            if ((actor->dist_partner.w & SPIDER_DIST_MASK) >= SPIDER_DIST_MID_THRESH_U) {
                actor->routine.b.b1 = 3;
            } else {
                actor->routine.b.b1 = 7;
            }
        } else {
            if (actor->dist_player.w >= SPIDER_DIST_MID_THRESH_U) {
                actor->routine.b.b1 = 3;
            } else {
                actor->routine.b.b1 = 7;
            }
        }
        actor->routine.hl.h2 = 0;
    }
}

void spider_damage_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->routine.b.b2 == 0) {
        actor->sub.hit_weapon_id = actor->routine.b.b1;
    }
    if (actor->water_y == 0) {
        actor->water_y = aot_get_water_height_at(actor->pos.w.x, actor->pos.w.z);
    }
    F5_FPTR_GET(k_spider_damage_weapon_tbl[actor->routine.b.b1 - 1], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_damage_light_dispatch(void *actor, s32 anim_data, s32 anim_work) {
    F5_FPTR_GET((&k_spider_damage_light_tbl)[((SpiderActor *)actor)->sub.surface_mode], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_damage_floor_flinch(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    switch (actor->routine.b.b2) {
    case SPIDER_FLINCH_INIT:
        actor->routine.b.b2 = 1;
        actor->anim_ctrl = SPIDER_ANIM_FLINCH;
        if (actor->sub.hit_weapon_id != 1) {
            spider_spawn_fx((SpiderFxWork *)actor, 0, 0);
        }
    case SPIDER_FLINCH_ANIM:
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        return;
    case SPIDER_FLINCH_RECOVER:
        if (actor->routine.b.b1 == 1 || ((actor->damage_tier / 3) & BYTE_MASK) == 0) {
            actor->routine.w = SPIDER_RTN_EVADE;
        } else {
            actor->routine.w = (k_spider_flinch_recover_tbl[actor_rand_u8() & 7] << SPIDER_TIMER_U16_SHIFT) + RE2_RTN_MOVE_0;
        }
        return;
    }
}

void spider_damage_ceiling_flinch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    SpiderAiSub *sub;

    sub = &actor->sub;
    if (sub->surface_active_flg != 0) {
        actor->routine.w = (sub->saved_rno_1 << SPIDER_TIMER_U16_SHIFT) + (sub->saved_rno_2 << 8) + sub->saved_rno_3 + RE2_RTN_MOVE_0;
        if (actor->sub.hit_weapon_id != 1) {
            spider_spawn_fx((SpiderFxWork *)actor, 0, 0);
        }
        spider_ai_dispatch(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work));
        return;
    }
    spider_damage_floor_flinch(actor, anim_data, anim_work);
}

void spider_damage_wall_flinch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    u8 saved_rno_3;
    SpiderAiSub *sub;

    sub = &actor->sub;
    if (actor->sub.hit_weapon_id != 1) {
        spider_spawn_fx((SpiderFxWork *)actor, 1, 0);
    }
    if (sub->surface_active_flg != 0) {
        saved_rno_3 = sub->saved_rno_3;
        actor->routine.w = (sub->saved_rno_1 << SPIDER_TIMER_U16_SHIFT) + (sub->saved_rno_2 << 8) + saved_rno_3 + RE2_RTN_MOVE_0;
        spider_ai_dispatch(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work));
        return;
    }
    sub->wall_next_state = 1;
    actor->routine.w = SPIDER_RTN_WALL_DROP;
}

void spider_damage_heavy_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    F5_FPTR_GET((&k_spider_damage_heavy_tbl)[actor->sub.surface_mode], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_damage_floor_heavy(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    switch (actor->routine.b.b2) {
    case SPIDER_FLINCH_INIT:
        actor->routine.b.b2 = 1;
        actor->anim_ctrl = SPIDER_ANIM_FLINCH;
        spider_sever_random_leg((SpiderSeverLegWork *)actor);
    case SPIDER_FLINCH_ANIM:
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        return;
    case SPIDER_FLINCH_RECOVER:
        actor->routine.w = SPIDER_RTN_EVADE;
        return;
    }
}

void spider_damage_ceiling_knock_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    u8 saved_rno_3;
    SpiderAiSub *sub;

    sub = &actor->sub;
    if (sub->surface_active_flg != 0) {
        spider_sever_random_leg((SpiderSeverLegWork *)actor);
        saved_rno_3 = sub->saved_rno_3;
        actor->routine.w = (sub->saved_rno_1 << SPIDER_TIMER_U16_SHIFT) + (sub->saved_rno_2 << 8) + saved_rno_3 + RE2_RTN_MOVE_0;
        spider_ai_dispatch(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work));
        return;
    }
    if (!(actor->status_flg & 1)) {
        F5_FPTR_GET((&k_spider_damage_ceil_knock_tbl)[actor->routine.b.b2], SpiderStateFn)(actor, anim_data, anim_work);
        return;
    }
    spider_damage_ceiling_heavy_spawn(actor, anim_data, anim_work);
}

void spider_damage_ceiling_drop_init(SpiderActor *actor) {

    SpiderAiSub *sub;

    sub = &actor->sub;
    actor->routine.b.b2 = 1;
    actor->spd.vx = 0;
    actor->spd.vy = SPIDER_DROP_GRAV_STEP;
    actor->spd.vz = 0;
    actor->turn_timer = ANGLE_180;
    actor->anim_ctrl = SPIDER_ANIM_FLINCH;
    sub->knock_drop_flg = 1;
    sub->walk_mode_idx = 0;
    actor->be_flg &= SPIDER_BE_FLG_AIM_CLEAR_MASK;
    actor->col_flags |= SPIDER_COL_FLG_INVULN;
    spider_sever_random_leg((SpiderSeverLegWork *)actor);
    spider_spawn_spiderlings((SpiderSpawnBabyWork *)actor, SPIDER_BABY_SPAWN_AIR_FLG, (actor_rand_u8() & 1) + 1);
}

s32 spider_damage_ceiling_drop_fall(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s16 ground_y;
    s32 sfx_id;

    actor_apply_local_vel_yz(actor, 0, actor->turn_timer);
    actor->spd.vy += SPIDER_DROP_GRAV_STEP;
    if (actor->turn_timer != 0) {
        actor->rot_z += ANGLE_45;
        actor->turn_timer -= ANGLE_45;
    }
    ground_y = actor->surface_base_y;
    if (actor->pos.w.y >= ground_y) {
        actor->pos.w.y = ground_y;
        actor->be_flg = (actor->be_flg & SPIDER_BE_FLG_TOP_CLEAR_MASK) | SPIDER_BE_FLG_AIM_FLOOR;
        if (actor->turn_timer == 0) {
            actor->routine.b.b2 = 2;
            actor->anim_ctrl = SPIDER_ANIM_DROP_LAND;
        }
        sfx_id = 5;
        if (actor->sub.corpse_water_flg < 0) {
            sfx_id = 6;
        }
        sndmgr_queue_actor_sfx(sfx_id, actor);
    }
    return skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
}

void spider_damage_drop_recover(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    SpiderAiSub *sub;

    sub = &actor->sub;
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD) != 0) {
        sub->knock_drop_flg = 0;
        sub->surface_mode = 0;
        actor->routine.w = RE2_RTN_MOVE_0;
        actor->be_flg |= SPIDER_BE_FLG_AIM_FLOOR;
        actor->col_flags &= SPIDER_COL_FLG_INVULN_CLR;
    }
}

void spider_damage_ceiling_heavy_spawn(void *actor, s32 anim_data, s32 anim_work) {

    if (((SpiderActor *)actor)->routine.b.b2 == 0) {
        spider_spawn_spiderlings((SpiderSpawnBabyWork *)actor, SPIDER_BABY_SPAWN_AIR_FLG, (actor_rand_u8() & 1) + 1);
    }
    spider_damage_floor_heavy(actor, anim_data, anim_work);
}

void spider_damage_wall_knock_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u8 saved_rno_3;
    SpiderAiSub *sub;

    sub = &actor->sub;
    if (sub->surface_active_flg != 0) {
        spider_sever_random_leg((SpiderSeverLegWork *)actor);
        saved_rno_3 = sub->saved_rno_3;
        actor->routine.w = (sub->saved_rno_1 << SPIDER_TIMER_U16_SHIFT) + (sub->saved_rno_2 << 8) + saved_rno_3 + RE2_RTN_MOVE_0;
        spider_ai_dispatch(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work));
        return;
    }
    if (!(actor->status_flg & 1)) {
        F5_FPTR_GET((&k_spider_damage_wall_knock_tbl)[actor->routine.b.b2], SpiderStateFn)(actor, anim_data, anim_work);
        return;
    }
    spider_sever_random_leg((SpiderSeverLegWork *)actor);
    spider_spawn_spiderlings((SpiderSpawnBabyWork *)actor, SPIDER_BABY_SPAWN_AIR_FLG, (actor_rand_u8() & 1) + 1);
    sub->wall_next_state = 1;
    actor->routine.w = SPIDER_RTN_WALL_DROP;
}

void spider_damage_wall_drop_init(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    spider_damage_ceiling_drop_init(actor);
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    actor->spd.vx = SPIDER_SPD_WALL_DROP;
    actor->spd.vy = 0;
    actor->spd.vz = 0;
    if (actor->sub.wall_dir_idx & 1) {
        actor->turn_timer = 0;
        actor->action_timer = (actor->sub.wall_dir_idx << SPIDER_WALL_DIR_SHIFT) - actor->rot_y;
    } else {
        actor->action_timer = 0;
        actor->turn_timer = -(s16)actor->rot_x;
    }
    actor->be_flg &= SPIDER_BE_FLG_AIM_CLEAR_MASK;
}

void spider_damage_wall_drop_fall(SpiderWallFallWork *work, s32 anim_data, s32 anim_work) {


    s32 sfx_id;
    s16 unused_y;
    s32 wall_dir;

    spider_move_along_surface(work, work->turn_timer, work->action_timer, 0);
    work->spd_x += SPIDER_DROP_GRAV_STEP;
    if ((work->pos_y + SPIDER_WALL_LAND_OFS_Y) >= work->surface_base_y) {
        wall_dir = work->wall_dir_idx;
        work->rot_y = (s16) -(work->surface_timer + ((wall_dir << SPIDER_WALL_DIR_SHIFT) * (wall_dir & 1)));
        work->pos_y = work->surface_base_y;
        work->be_flg = (work->be_flg & SPIDER_BE_FLG_TOP_CLEAR_MASK) | SPIDER_BE_FLG_AIM_FLOOR;
        work->rot_x = 0;
        work->rot_z = 0;
        work->routine_2 = 2;
        work->anim_ctrl = SPIDER_ANIM_DROP_LAND;
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
        work->col_box = *(SpiderDropCol32 *)k_spider_surface_hitbox_tbl;
        sfx_id = 5;
        work->surface_type = 0;
        if (work->corpse_flg < 0) {
            sfx_id = 6;
        }
        sndmgr_queue_actor_sfx(sfx_id, work);
    }
}

void spider_damage_pierce_hit(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 leg_idx;

    if (actor->routine.b.b2 == 0) {
        spider_spawn_fx((SpiderFxWork *)actor, k_spider_pierce_blood_parts[actor_rand_u8() & 3], 3);
        leg_idx = actor_rand_u8() & 7;
        if (!((actor->sub.severed_leg_mask >> leg_idx) & 1)) {
            spider_spawn_fx((SpiderFxWork *)actor, (leg_idx * 2) + 3, 3);
        }
        if ((actor->leg_hp_a < 0) || (actor->leg_hp_b < 0) || (actor->leg_hp_c < 0)) {
            spider_sever_random_leg((SpiderSeverLegWork *)actor);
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

    actor->routine.b.b1 = 7;
    spider_damage_heavy_dispatch(actor, anim_data, anim_work);
    for (idx = 0; idx < (u32)(2 - ((actor->damage_tier / 3) & BYTE_MASK)); idx++) {
        part_idx = (actor_rand_u8() & BIT_MASK_4) + 3;
        {
            SpiderPart *p = F5_PTR_GET(actor->parts_ptr, SpiderPart);
            p += part_idx;
            if ((p->be_flg & SPIDER_PART_ATTACHED_MASK) == 1) {
                spider_spawn_fx((SpiderFxWork *)actor, part_idx, 5);
            }
        }
    }
}

void spider_damage_fire_hit(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 part_idx;
    u32 idx;
    SpiderPart *p;

    idx = 0;
    do {
        part_idx = (actor_rand_u8() & BIT_MASK_4) + 3;
        p = &F5_PTR_GET(actor->parts_ptr, SpiderPart)[part_idx];
        if ((p->be_flg & SPIDER_PART_ATTACHED_MASK) == 1) {
            spider_spawn_fx((SpiderFxWork *)actor, part_idx, 5);
        }
        idx += 1;
    } while (idx < 5U);
    actor->routine.b.b1 = 2;
    spider_damage_light_dispatch(actor, anim_data, anim_work);
}

void spider_damage_acid_limb_hit(SpiderAcidLimbWork *work, s32 anim_data, s32 anim_work) {


    s32 leg_idx;
    s32 part_idx;
    s32 part_flags;
    u8 severed_mask;
    SpiderAcidLimbPart *leg_part;
    SpiderAcidLimbPart *tip_part;
    u8 *leg_state;

    leg_state = work->leg_state_a;
    leg_idx = actor_rand_u8() & 7;
    part_idx = (leg_idx * 2) + 3;
    if (leg_state[9] >= 3U) {
        severed_mask = leg_state[8];
        if (!(((s32) severed_mask >> leg_idx) & 1)) {
            s32 ang;
            leg_state[8] = severed_mask | (1 << leg_idx);
            leg_state[9] = leg_state[9] - 1;
            leg_part = &F5_PTR_GET(work->parts_ptr, SpiderAcidLimbPart)[part_idx];
            part_flags = leg_part[1].be_flg;
            tip_part = leg_part + 1;
            if (((SpiderGameStateAcidLimb *)g_game_state)->detach_fx_flg & 8) {
                part_flags |= SPIDER_PART_ACID_DETACH_FLG;
            }
            leg_part[1].be_flg = part_flags;
            tip_part->part_world_ofs = SPIDER_TINT_ACID_DARK;
            ang = work->rot_y;
            tip_part->pos_y = SPIDER_GIB_ACID_POS_Y;
            tip_part->detach_state = 0;
            tip_part->pos_x_lo = 0;
            tip_part->detach_timer = SPIDER_TIMER_FLAME_TICK;
            tip_part->rot_x_2e = 0;
            ang += ANGLE_180;
            tip_part->pos_x = ang;
            ang = work->rot_y;
            tip_part->pos_z_lo = SPIDER_GIB_ACID_POS_Z;
            tip_part->pos_z = ang;
        }
    }
    spider_spawn_fx((SpiderFxWork *)work, part_idx, 7);
    tip_part = &F5_PTR_GET(work->parts_ptr, SpiderAcidLimbPart)[part_idx];
    tip_part->part_world_ofs = SPIDER_TINT_ACID_LIGHT;
    work->routine_1 = 2;
    spider_damage_light_dispatch(work, anim_data, anim_work);
}

void spider_damage_spark_hit(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    actor->sub.spark_fx_timer = SPIDER_TIMER_SPARK_HIT;
    spider_spawn_fx((SpiderFxWork *)actor, 0, SPIDER_FX_SPARK_SHOCK);
    actor->routine.b.b1 = 7;
    spider_damage_heavy_dispatch(actor, anim_data, anim_work);
}

void spider_damage_flame_tick(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 part_idx;
    u32 idx;
    u8 saved_rno_3;
    SpiderAiSub *sub;
    SpiderPart *p;

    sub = &actor->sub;
    if (sub->flame_tick_timer == 0) {
        idx = 0;
        do {
            part_idx = (actor_rand_u8() & BIT_MASK_4) + 3;
            p = &F5_PTR_GET(actor->parts_ptr, SpiderPart)[part_idx];
            if ((p->be_flg & SPIDER_PART_ATTACHED_MASK) == 1) {
                spider_spawn_fx((SpiderFxWork *)actor, part_idx, 5);
            }
            idx += 1;
        } while (idx < 5U);
        sub->flame_tick_timer = SPIDER_TIMER_FLAME_TICK;
    }
    saved_rno_3 = sub->saved_rno_3;
    actor->routine.w = (sub->saved_rno_1 << SPIDER_TIMER_U16_SHIFT) + (sub->saved_rno_2 << 8) + saved_rno_3 + RE2_RTN_MOVE_0;
    spider_ai_dispatch(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work));
}

void spider_die_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->routine.b.b2 == 0) {
        actor->sub.hit_weapon_id = actor->routine.b.b1;
    }
    if (actor->water_y == 0) {
        actor->water_y = aot_get_water_height_at(actor->pos.w.x, actor->pos.w.z);
    }
    F5_FPTR_GET(k_spider_die_weapon_tbl[actor->routine.b.b1 - 1], k_spider_die_weapon_tbl_PcFn)(actor, anim_data, anim_work);
    spider_update_water_float((SpiderWaterFloatWork *)actor);
    actor_set_defeated_flag(actor);
}

void spider_die_std_dispatch(void *actor, s32 anim_data, s32 anim_work) {
    if (((SpiderActor *)actor)->sub.dying_stage == 0) {
        F5_FPTR_GET((&k_spider_die_std_surface_tbl)[((SpiderActor *)actor)->sub.surface_mode], SpiderStateFn)(actor, anim_data, anim_work);
        return;
    }
    spider_die_burst_spawn_babies(actor, anim_data, anim_work);
}

void spider_die_floor_collapse(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 weapon_id;
    SpiderAiSub *sub;

    sub = &actor->sub;
    if (actor->routine.b.b2 == 0) {
        actor->routine.b.b2 = 1;
        actor->anim_ctrl = SPIDER_ANIM_DIE_COLLAPSE;
        if (actor->sub.hit_weapon_id != 1) {
            spider_spawn_fx((SpiderFxWork *)actor, 0, 0);
        }
        actor->be_flg |= SPIDER_BE_FLG_CORPSE;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH);
    if (*F5_PTR_GET(actor->keyframe_flg_ptr, s32) & SPIDER_KF_DIE_DONE_BIT) {
        actor->be_flg &= SPIDER_BE_FLG_AIM_CLEAR_MASK;
        if (actor->water_y != 0) {
            weapon_id = actor->sub.hit_weapon_id;
            if ((weapon_id >= WPN_GRENADE_EXPL) && ((weapon_id < WPN_GRENADE_ACID) || (weapon_id == WPN_FLAMETHROWER))) {
                spider_spawn_fx((SpiderFxWork *)actor, 0, 7);
            }
            actor->sub.corpse_water_flg = -1;
            if (actor->sub.float_step == 0) {
                actor->sub.float_step = 3;
                actor->sub.float_dir = 1;
            }
        }
        actor->routine.w = SPIDER_RTN_CORPSE;
        if (sub->acid_dissolve_flg == 0) {
            actor->hp = 1;
            sub->dying_stage = 1;
        }
    }
}

void spider_die_ceiling_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    F5_FPTR_GET((&k_spider_die_ceiling_tbl)[actor->routine.b.b2], SpiderStateFn)(actor, anim_data, anim_work);
}

void spider_die_ceiling_init(SpiderActor *actor) {

    actor->routine.b.b2 = 1;
    actor->spd.vy = SPIDER_DROP_GRAV_STEP;
    actor->spd.vx = 0;
    actor->spd.vz = 0;
    actor->rot_z = 0;
    actor->anim_ctrl = SPIDER_ANIM_DIE_CEIL_FALL;
    actor->pos.w.y += SPIDER_DIE_CEIL_DROP_Y;
    if (actor->sub.hit_weapon_id != 1) { spider_spawn_fx((SpiderFxWork *)actor, 0, 0); }
}

void spider_die_ceiling_fall(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 sfx_id;
    SpiderAiSub *sub;

    sub = &actor->sub;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH);
    actor_apply_local_vel_yz(actor, 0, 0);
    actor->spd.vy += SPIDER_DROP_GRAV_STEP;
    if (spider_check_surface_landing(actor, 0, 0, 0) != 0) {
        actor->routine.b.b2 = 2;
        actor->be_flg = (actor->be_flg & SPIDER_BE_FLG_HIGH_CLEAR_MASK) | SPIDER_BE_FLG_AIM_LOW;
        sub->surface_mode = 0;
        actor->be_flg |= SPIDER_BE_FLG_CORPSE;
        sfx_id = 5;
        if (actor->sub.corpse_water_flg < 0) {
            sfx_id = 6;
        }
        sndmgr_queue_actor_sfx(sfx_id, actor);
        spider_spawn_water_splash_ring((SpiderSplashActor *)actor);
        if (sub->corpse_water_flg < 0) {
            switch (sub->hit_weapon_id) {
            case WPN_GRENADE_EXPL:
            case WPN_GRENADE_FLAME:
            case WPN_FLAMETHROWER:
                spider_spawn_fx((SpiderFxWork *)actor, 0, 7);
                break;
            }
        }
    }
}

void spider_spawn_water_splash_ring(SpiderSplashActor *actor) {


    SVECTOR sv;
    u32 i;
    SpiderSplashPart *p;

    if (actor->active_flag != 0) {
        ((SpiderGameStateDieSfx *)g_game_state)->snd_evt_flg &= ~SPIDER_SND_EVT_TRANSITION_FLG;
    }
    if (actor->splash_cooldown <= 0) {
        p = F5_PTR_GET(actor->parts, SpiderSplashPart);
        for (i = 0; i < 8; i++) {
            sv.vx = p->world_x + k_spider_water_splash_offsets[i].x;
            sv.vy = actor->ground_y;
            sv.vz = p->world_z + k_spider_water_splash_offsets[i].z;
            esp_spawn_basic(SPIDER_WATER_SPLASH_ESP, actor->yaw, &k_gte_identity_mtx, &sv);
        }
        actor->splash_flag_a = 1;
        actor->splash_flag_b = 1;
    }
}

void spider_die_land_finish(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    if (*F5_PTR_GET(actor->keyframe_flg_ptr, s32) & SPIDER_KF_DIE_DONE_BIT) {
        actor->routine.w = SPIDER_RTN_CORPSE;
        actor->be_flg &= SPIDER_BE_FLG_AIM_CLEAR_MASK;
        if (actor->sub.acid_dissolve_flg == 0) {
            actor->hp = 1;
            actor->sub.dying_stage = 1;
        }
    }
}

void spider_die_wall_dispatch(SpiderActor *actor) {
    F5_FPTR_GET((&k_spider_die_wall_tbl)[actor->routine.b.b2], SpiderFn0)();
}

void spider_die_wall_init(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    actor->routine.b.b2 = 1;
    actor->turn_timer = ANGLE_180;
    actor->anim_ctrl = SPIDER_RTN_EVADE;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    actor->sub.knock_drop_flg = 1;
    actor->sub.walk_mode_idx = 0;
    actor->spd.vx = SPIDER_SPD_WALL_DROP;
    actor->spd.vy = 0;
    actor->spd.vz = 0;
    if (actor->sub.wall_dir_idx & 1) {
        actor->turn_timer = 0;
        actor->action_timer = (actor->sub.wall_dir_idx << SPIDER_WALL_DIR_SHIFT) - actor->rot_y;
    } else {
        actor->action_timer = 0;
        actor->turn_timer = -(s16)actor->rot_x;
    }
    if (actor->sub.hit_weapon_id != 1) {
        spider_spawn_fx((SpiderFxWork *)actor, 0, 0);
    }
}

void spider_die_wall_fall(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    SpiderAiSub *sub;
    s32 v0;
    s32 v1;

    sub = &actor->sub;
    spider_move_along_surface(actor, actor->turn_timer, actor->action_timer, 0);
    actor->spd.vx += SPIDER_DROP_GRAV_STEP;
    if (spider_check_surface_landing(actor, SPIDER_WALL_LAND_OFS_Y, 0, 0) != 0) {
        v0 = actor->sub.wall_dir_idx;
        actor->rot_x = 0;
        actor->rot_z = 0;
        actor->routine.b.b2 = 2;
        actor->rot_y = -((u16)actor->sub.surface_timer + ((v0 << 10) * (v0 & 1)));
        sub->surface_mode = 0;
        actor->anim_ctrl = SPIDER_ANIM_DIE_CEIL_FALL;
        actor->be_flg |= SPIDER_BE_FLG_CORPSE;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH);
        actor->col_box = k_spider_surface_hitbox_tbl[0];
        sub->surface_type = 0;
        sndmgr_queue_actor_sfx((actor->sub.corpse_water_flg < 0) ? 6 : 5, actor);
        spider_spawn_water_splash_ring((SpiderSplashActor *)actor);
        if (sub->corpse_water_flg < 0) {
            v1 = sub->hit_weapon_id;
            if (v1 >= WPN_GRENADE_EXPL && (v1 < WPN_GRENADE_ACID || v1 == WPN_FLAMETHROWER)) {
                spider_spawn_fx((SpiderFxWork *)actor, 0, 7);
            }
        }
    }
}

s32 spider_die_burst_spawn_babies(void *actor, s32 anim_data, s32 anim_work) {

    s32 ret_val;

    ((SpiderActor *)actor)->anim_ctrl = SPIDER_ANIM_DIE_TWITCH;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH);
    spider_spawn_spiderlings(actor, SPIDER_BABY_SPAWN_GROUND_FLG, (actor_rand_u8() & 3) + 1);
    spider_spawn_fx(actor, 0, 0);
    ((SpiderActor *)actor)->routine.w = SPIDER_RTN_CORPSE;
    ret_val = ((SpiderActor *)actor)->be_flg | SPIDER_BE_FLG_CORPSE;
    ((SpiderActor *)actor)->be_flg = ret_val;
    if (((SpiderActor *)actor)->sub.corpse_water_flg < 0) {
        ret_val = ((SpiderActor *)actor)->water_y + SPIDER_DIE_WATER_Y_OFS;
        ((SpiderActor *)actor)->pos.w.y = ret_val;
    }
    return ret_val;
}

void spider_die_abdomen_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    if (actor->sub.dying_stage == 0) {
        F5_FPTR_GET((&k_spider_die_abdomen_tbl)[actor->sub.surface_mode], SpiderStateFn)(actor, anim_data, anim_work);
        return;
    }
    spider_die_abdomen_finish(actor, anim_data, anim_work);
}

void spider_die_floor_abdomen_burst(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 weapon_id;

    if (actor->routine.b.b2 == 0) {
        actor->routine.b.b2 = 1;
        actor->sub.corpse_water_flg = 1;
        actor->anim_ctrl = SPIDER_ANIM_DIE_COLLAPSE;
        actor->be_flg |= 2;
        spider_spawn_fx((SpiderFxWork *)actor, SPIDER_PART_ABDOMEN, 1);
        spider_burst_abdomen_part((SpiderAbdomenWork *)actor);
        spider_spawn_spiderlings((SpiderSpawnBabyWork *)actor, SPIDER_BABY_SPAWN_GROUND_FLG, (actor_rand_u8() & 3) + 6);
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH);
    if (*F5_PTR_GET(actor->keyframe_flg_ptr, s32) & SPIDER_KF_BURST_DONE_BIT) {
        if (actor->water_y != 0) {
            weapon_id = actor->sub.hit_weapon_id;
            if ((weapon_id >= WPN_GRENADE_EXPL) && ((weapon_id < WPN_GRENADE_ACID) || (weapon_id == WPN_FLAMETHROWER))) {
                spider_spawn_fx((SpiderFxWork *)actor, 0, 7);
            }
            actor->sub.corpse_water_flg = -1;
            if (actor->sub.float_step == 0) {
                actor->sub.float_step = 3;
                actor->sub.float_dir = 1;
            }
        }
        actor->routine.w = SPIDER_RTN_CORPSE;
    }
}

void spider_die_ceiling_abdomen_burst(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->routine.b.b2 == 0) {
        spider_spawn_fx((SpiderFxWork *)actor, SPIDER_PART_ABDOMEN, 1);
        spider_burst_abdomen_part((SpiderAbdomenWork *)actor);
        spider_spawn_spiderlings((SpiderSpawnBabyWork *)actor, SPIDER_BABY_SPAWN_AIR_FLG, (actor_rand_u8() & 3) + 6);
    }
    spider_die_ceiling_dispatch(actor, anim_data, anim_work);
}

void spider_die_wall_abdomen_dispatch(SpiderActor *actor) {
    F5_FPTR_GET((&k_spider_die_wall_abdomen_tbl)[actor->routine.b.b2], SpiderFn0)();
}

void spider_die_wall_abdomen_init(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    actor->routine.b.b2 = 1;
    actor->turn_timer = ANGLE_180;
    actor->anim_ctrl = SPIDER_RTN_EVADE;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_STD);
    actor->sub.knock_drop_flg = 1;
    actor->sub.walk_mode_idx = 0;
    actor->spd.vx = SPIDER_SPD_WALL_DROP;
    actor->spd.vy = 0;
    actor->spd.vz = 0;
    if (actor->sub.wall_dir_idx & 1) {
        actor->turn_timer = 0;
        actor->action_timer = (actor->sub.wall_dir_idx << SPIDER_WALL_DIR_SHIFT) - actor->rot_y;
    } else {
        actor->action_timer = 0;
        actor->turn_timer = -(s16)actor->rot_x;
    }
    spider_burst_abdomen_part((SpiderAbdomenWork *)actor);
    spider_spawn_fx((SpiderFxWork *)actor, SPIDER_PART_ABDOMEN, 1);
    spider_spawn_spiderlings((SpiderSpawnBabyWork *)actor, SPIDER_BABY_SPAWN_AIR_FLG, (actor_rand_u8() & 3) + 6);
}

s32 spider_die_abdomen_finish(void *actor, s32 anim_data, s32 anim_work) {

    s32 ret_val;

    ((SpiderActor *)actor)->anim_ctrl = SPIDER_ANIM_DIE_TWITCH;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH);
    spider_spawn_spiderlings(actor, SPIDER_BABY_SPAWN_GROUND_FLG, (actor_rand_u8() & 3) + 6);
    spider_spawn_fx(actor, SPIDER_PART_ABDOMEN, 1);
    spider_burst_abdomen_part(actor);
    ((SpiderActor *)actor)->routine.w = SPIDER_RTN_CORPSE;
    ret_val = ((SpiderActor *)actor)->be_flg | SPIDER_BE_FLG_CORPSE;
    ((SpiderActor *)actor)->be_flg = ret_val;
    if (((SpiderActor *)actor)->sub.corpse_water_flg < 0) {
        ret_val = ((SpiderActor *)actor)->water_y + SPIDER_DIE_WATER_Y_OFS;
        ((SpiderActor *)actor)->pos.w.y = ret_val;
    }
    return ret_val;
}

void spider_burst_abdomen_part(SpiderAbdomenWork *work) {

    SpiderAbdomenPart *p;
    u32 flags;
    u32 i;
    work->abdomen_flg |= 1;
    p = &F5_PTR_GET(work->parts_ptr, SpiderAbdomenPart)[SPIDER_PART_ABDOMEN];
    flags = *(u32 *)p;
    if (((SpiderGameStateAbdomen *)g_game_state)->detach_fx_flg & 8) {
        flags |= SPIDER_PART_DETACH_FLG;
    }
    *(u32 *)p = flags;
    p->cur_rot_x = work->rot_y + ANGLE_180;
    p->cur_rot_y = -SPIDER_GIB_ABDOMEN_ROT_Y;
    p->ang_vel_y = 0;
    p->cur_rot_z = 0;
    p->ang_vel_x = SPIDER_GIB_ABDOMEN_ANG_VEL_X;
    p->gravity_y = 0;
    p->part_world_ofs = SPIDER_TINT_GIB_DARK;
    spider_spawn_fx((SpiderFxWork *)work, SPIDER_PART_ABDOMEN, 1);
    for (i = 0; i < 4U; i++) {
        spider_spawn_fx((SpiderFxWork *)work, SPIDER_PART_ABDOMEN, 2);
    }
}

void spider_die_explosive_burn(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 part_idx;
    s32 fx_id;
    u32 idx;
    SpiderPart *p;

    if (actor->routine.b.b2 == 0) {
        if (actor->sub.dying_stage == 0) {
            fx_id = 4;
            if (actor->water_y != 0) {
                fx_id = 5;
            }
            spider_spawn_fx((SpiderFxWork *)actor, 0, fx_id);
            idx = 0;
            do {
                part_idx = (actor_rand_u8() & BIT_MASK_4) + 3;
                p = &F5_PTR_GET(actor->parts_ptr, SpiderPart)[part_idx];
                if ((p->be_flg & SPIDER_PART_ATTACHED_MASK) == 1) {
                    spider_spawn_fx((SpiderFxWork *)actor, part_idx, fx_id);
                    spider_spawn_fx((SpiderFxWork *)actor, part_idx, 5);
                }
                idx += 1;
            } while (idx < 3U);
        }
    }
    spider_die_abdomen_dispatch(actor, anim_data, anim_work);
}

void spider_die_fire_char(SpiderFireCharWork *work, s32 anim_data, s32 anim_work) {


    u32 i;
    s32 id;
    s32 kind;
    SpiderFireCharPart *p;
    u32 flags;

    if (work->routine_2 == 0) {
        if (work->char_timer == 0) {
            kind = 4;
            if (work->ground_y != 0) {
                kind = 5;
            }
            spider_spawn_fx((SpiderFxWork *)work, 0, kind);
            for (i = 0; i < 4; i++) {
                id = (actor_rand_u8() & BIT_MASK_4) + 3;
                p = F5_PTR_GET(work->parts, SpiderFireCharPart);
                p += id;
                flags = p->flags;
                if ((flags & 1) && (!(((SpiderGameStateCorpseFx *)g_game_state_save_hi)->detach_fx_flg & 8) || !(flags & SPIDER_PART_DETACH_FLG))) {
                    spider_spawn_fx((SpiderFxWork *)work, id, kind);
                    spider_spawn_fx((SpiderFxWork *)work, id, 5);
                }
            }
            spider_tint_body_parts(work, SPIDER_TINT_FIRE_CHAR);
        }
    }
    spider_die_std_dispatch(work, anim_data, anim_work);
}

void spider_die_acid_dissolve(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    SpiderPart *abdomen;

    if ((actor->routine.b.b2 == 0) && (actor->sub.dying_stage == 0)) {
        abdomen = &F5_PTR_GET(actor->parts_ptr, SpiderPart)[SPIDER_PART_ABDOMEN];
        abdomen->be_flg |= SPIDER_PART_DISSOLVE_FLG;
        abdomen->dissolve_timer = SPIDER_TIMER_DISSOLVE;
        abdomen->dissolve_rot_x = 0;
        abdomen->dissolve_rot_y = 0;
        abdomen->dissolve_scale_x = SPIDER_DISSOLVE_SCALE_INIT;
        abdomen->dissolve_scale_y = SPIDER_DISSOLVE_SCALE_INIT;
        spider_tint_body_parts(actor, SPIDER_TINT_ACID_DARK);
        spider_spawn_fx((SpiderFxWork *)actor, SPIDER_PART_ABDOMEN, 7);
        spider_spawn_fx((SpiderFxWork *)actor, 0, 6);
        spider_spawn_fx((SpiderFxWork *)actor, 1, 6);
        actor->sub.acid_dissolve_flg = 1;
    }
    spider_die_std_dispatch(actor, anim_data, anim_work);
}

void spider_die_spark_electrocute(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->sub.dying_stage == 0) {
        spider_tint_body_parts(actor, SPIDER_TINT_SPARK_CHAR);
        actor->sub.spark_fx_timer = SPIDER_TIMER_SPARK_DIE;
        spider_spawn_fx((SpiderFxWork *)actor, SPIDER_PART_ABDOMEN, SPIDER_FX_SPARK_SHOCK);
        spider_spawn_fx((SpiderFxWork *)actor, 0, SPIDER_FX_SPARK_SHOCK);
    }
    actor->routine.b.b1 = 2;
    spider_die_std_dispatch(actor, anim_data, anim_work);
}

void spider_state4_noop(void) {

}

void spider_dead_corpse(SpiderCorpseWork *work, s32 anim_data, s32 anim_work) {


    u8 timer;

    if (work->routine_1 == 0) {
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_data), F5_PTR(void, anim_work), SPIDER_ANIM_SPD_DEATH) != 0) {
            work->routine_1 = 1U;
            work->corpse_timer = (u8) ((actor_rand_u8() & BIT_MASK_5) + SPIDER_TIMER_WALL_IDLE_BASE);
        }
    } else {
        timer = work->corpse_timer - 1;
        work->corpse_timer = timer;
        if ((timer << SPIDER_TIMER_U8_SHIFT) == 0) {
            work->anim_ctrl = SPIDER_ANIM_DIE_TWITCH;
            work->routine_1 = 0U;
        }
    }
    if (work->routine_2 == 0) {
        work->routine_2 = 1U;
        work->surface_type = 2;
        work->action_timer = 0;
    }
    if (work->corpse_flg < 0) {
        spider_update_water_float((SpiderWaterFloatWork *)work);
    }
    work->be_flg |= SPIDER_BE_FLG_AIM_LOW;
    if (work->pos_y < ((SpiderGameStateBloodPool *)g_game_state)->pl_pos_y) {
        work->be_flg |= SPIDER_BE_FLG_AIM_MID;
    }
}

void spider_update_blood_pool(SpiderBloodPoolWork *work) {

    SpiderBloodPoolCol *sub = F5_PTR_GET(work->col_obj_ptr, SpiderBloodPoolCol);

    switch (work->surface_type) {
    case SPIDER_BLOOD_CHECK_WATER:
        if (aot_get_water_height_at(work->pos_x, work->pos_z) == 0) {
            work->be_flg &= ~SPIDER_BE_FLG_BLOOD_SHADOW;
            break;
        }
    case SPIDER_BLOOD_HIDE_SHADOW:
        work->be_flg |= SPIDER_BE_FLG_BLOOD_SHADOW;
        break;
    case SPIDER_BLOOD_POOL_INIT:
        if (aot_get_water_height_at(work->pos_x, work->pos_z) != 0) {
            break;
        }
        work->surface_type = 3;
        shadow_set_slot_color(sub, SPIDER_BLOOD_POOL_RGBA);
        work->blood_pool_cnt = SPIDER_TIMER_BLOOD_POOL;
        work->be_flg &= ~SPIDER_BE_FLG_BLOOD_SHADOW;
    case SPIDER_BLOOD_POOL_EXPAND:
        sub->routine_word += 8;
        sub->routine_2 += 8;
        if (--work->blood_pool_cnt == 0) {
            work->surface_type = 4;
        }
        break;
    case SPIDER_BLOOD_POOL_DONE:
        break;
    }
}

void spider_update_water_float(SpiderWaterFloatWork *work) {
    SpiderWaterFloatSub *sub = &work->sub;
    s16 h;

    if (sub->float_step != 0) {
        h = work->ground_y;
        if (h == 0) {
            sub->bob_phase = 1;
            sub->float_dir = 0;
            work->pos_y = work->surface_base_y;
            return;
        }
        switch (sub->float_step) {
        case SPIDER_FLOAT_SPLASH_INIT:
            sub->float_step = 2;
            work->spd_y = SPIDER_SPD_WATER_FLOAT;
            sub->pos_y = 0;
        case SPIDER_FLOAT_SINK_RISE:
            sub->pos_y += work->spd_y;
            {
                s32 y = sub->pos_y + SPIDER_DIE_WATER_Y_OFS;
                work->pos_y = work->ground_y + y;
            }
            work->spd_y -= SPIDER_WATER_FLOAT_GRAV;
            if (work->spd_y <= 0) {
                if (work->spd_y < SPIDER_WATER_FLOAT_MIN_VY) {
                    work->spd_y = SPIDER_WATER_FLOAT_MIN_VY;
                }
                if (work->pos_y <= work->ground_y) {
                    work->pos_y = work->ground_y;
                    sub->float_step = 3;
                }
            } else {
                if (work->pos_y >= work->surface_base_y) {
                    work->pos_y = work->surface_base_y;
                    work->spd_y = 0;
                }
            }
            break;
        case SPIDER_FLOAT_BOB_LOOP:
            {
                s32 y = k_spider_water_bob_offsets[(work->action_timer++ & BIT_MASK_6) >> 3] + SPIDER_DIE_WATER_Y_OFS;
                work->pos_y = h + y;
            }
            break;
        }
    }
}

void spider_calc_leg_stride(SpiderLegStrideWork *work, s8 side_idx) {


    MATRIX m;
    MATRIX *m0;
    SpiderLegStridePart *p;
    s16 dx;
    s16 dz;
    u8 a;

    m0 = &work->mat;
    p = F5_PTR_GET(work->parts, SpiderLegStridePart);
    gte_rot_matrix_yxz(&work->rot_x, m0);
    gte_comp_matrix_asm(m0, &p->mat, &m);
    a = side_idx;
    p = &p[(a << 3) + 4];
    if ((work->severed_leg_mask >> (u8)(side_idx << 2)) & 1) {
        work->spd_x = 0;
        return;
    }
    gte_comp_matrix_asm(&m, &(p - 1)->mat, &m);
    gte_comp_matrix_asm(&m, &p->mat, &m);
    dx = (s16)m.t[0] - p->world_tx_lo;
    dz = (s16)m.t[2] - p->world_tz_lo;
    work->spd_x = gte_sqrt_u32(dx * dx + dz * dz);
}

s32 spider_angle_diff_to_target(void *actor, s16 max_step) {

    SpiderActor *target;
    s32 ret;

    if (((SpiderActor *)actor)->sub.target_is_partner != 0) {
        target = (SpiderActor *)F5_PTR_GET(((SpiderGameStateAngle *)g_game_state)->cur_target_ptr, s32);
    } else {
        target = (SpiderActor *)g_player_actor;
    }
    if (((SpiderActor *)actor)->sub.surface_mode != 0) {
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

s32 spider_find_adjacent_wall(SpiderWallNavWork *work) {

    F5_PTR_CELL(SpiderWallHitObj) *p;
    SpiderWallNavSub *s;
    s32 r;
    s32 ry;

    p = (F5_PTR_CELL(SpiderWallHitObj) *)g_sca_hit_list;
    s = &work->sub;
    while (F5_PTR_GET(*p, SpiderWallHitObj) != NULL) {
        r = sca_get_box_edge_dir(&work->pos_x, F5_PTR_GET(*p, SpiderWallHitObj));
        F5_PTR_SET(s->cur_wall_hit, SpiderWallHitObj, F5_PTR_GET(*p++, SpiderWallHitObj));
        s->wall_dir_yaw = r << 10;
        ry = (work->rot_y + ANGLE_45) & ANGLE_270;
        if (s->wall_dir_yaw == ry && F5_PTR_GET(s->cur_wall_hit, SpiderWallHitObj)->wall_height_limit >= (u32)(-work->pos_y / SPIDER_FLOOR_HEIGHT_UNIT)) {
            return (u16)r + 1;
        }
    }
    return 0;
}

void spider_rotate_on_wall(void *actor, s32 angle_step) {
    s16 signed_step = angle_step;
    SpiderAiSub *sub = &((SpiderActor *)actor)->sub;
    u8 wall_dir = sub->wall_dir_idx;
    if (wall_dir & 1) {
        ((SpiderActor *)actor)->rot_y += angle_step;
    } else {
        if (!(wall_dir & 2)) {
            signed_step = -angle_step;
        }
        ((SpiderActor *)actor)->rot_x += signed_step;
    }
    sub->surface_timer += signed_step;
}

void spider_move_along_surface(void *actor, s32 rot_x_ofs, s32 rot_y_ofs, s32 rot_z_ofs) {

    SVECTOR sv;
    MATRIX mat;

    sv.vx = ((SpiderActor *)actor)->rot_x + rot_x_ofs;
    sv.vy = ((SpiderActor *)actor)->rot_y + rot_y_ofs;
    sv.vz = ((SpiderActor *)actor)->rot_z + rot_z_ofs;
    gte_rot_matrix_yxz(&sv, &mat);
    gte_apply_matrix_sv_asm(&mat, &((SpiderActor *)actor)->spd, &sv);
    ((SpiderActor *)actor)->pos.w.x += sv.vx;
    ((SpiderActor *)actor)->pos.w.y += sv.vy;
    ((SpiderActor *)actor)->pos.w.z += sv.vz;
}

s32 spider_check_wall_margin(void *actor, s16 dir_angle) {

    s32 wall_hit;
    u8 wall_dir;

    wall_dir = ((SpiderActor *)actor)->sub.wall_dir_idx;
    wall_hit = ((SpiderActor *)actor)->sub.cur_wall_hit;
    if (wall_dir & 1) {
        dir_angle -= ANGLE_90;
        if ((s16)(dir_angle + (wall_dir << SPIDER_WALL_DIR_SHIFT)) == ANGLE_90) {
            return sca_get_box_side_coord(2, F5_PTR(void, wall_hit)) + SPIDER_DIST_WALL_MARGIN > ((SpiderActor *)actor)->pos.w.x;
        } else {
            return sca_get_box_side_coord(0, F5_PTR(void, wall_hit)) - SPIDER_DIST_WALL_MARGIN < ((SpiderActor *)actor)->pos.w.x;
        }
    } else {
        if (dir_angle == ANGLE_90) {
            return sca_get_box_side_coord(3, F5_PTR(void, wall_hit)) - SPIDER_DIST_WALL_MARGIN < ((SpiderActor *)actor)->pos.w.z;
        } else {
            return sca_get_box_side_coord(1, F5_PTR(void, wall_hit)) + SPIDER_DIST_WALL_MARGIN > ((SpiderActor *)actor)->pos.w.z;
        }
    }
}

s32 spider_check_target_near_wall(SpiderWallNearWork *work, s32 wall_hit, s32 wall_dir) {

    SpiderTargetPos *target;
    s32 val;

    if (work->wall_edge_flg != 0) {
        target = (SpiderTargetPos *)F5_PTR_GET(((SpiderGameStateWallTarget *)g_game_state)->cur_target_ptr, void);
    } else {
        target = (SpiderTargetPos *)g_player_actor;
    }
    val = sca_get_box_side_coord((s16)wall_dir, F5_PTR(void, wall_hit));
    if (wall_dir & 1) {
        s32 d = target->pos_z - val;
        if (d < 0) {
            d = -d;
        }
        if (d < SPIDER_DIST_MID_THRESH) {
            return 1;
        }
    } else {
        s32 d = target->pos_x - val;
        if (d < 0) {
            d = -d;
        }
        if (d < SPIDER_DIST_MID_THRESH) {
            return 1;
        }
    }
    return 0;
}

s32 spider_check_other_wall_hit(SpiderWallActor *actor, s16 check_radius) {

    F5_PTR_CELL(SpiderWallHit) *p;
    if (sca_check_actor_collision(&actor->pos_x, check_radius, 1 << actor->floor_mask_idx, SPIDER_SCA_CHECK_CEIL_BIT) != 0) {
        for (p = (F5_PTR_CELL(SpiderWallHit) *)g_sca_hit_list; F5_PTR_GET(*p, SpiderWallHit) != NULL; p++) {
            if (F5_PTR_GET(*p, SpiderWallHit) != F5_PTR_GET(actor->cur_wall_hit, SpiderWallHit)) {
                if (F5_PTR_GET(*p, SpiderWallHit)->height_limit >= (u32)(-actor->pos_y / SPIDER_FLOOR_HEIGHT_UNIT)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s16 spider_wall_angle_diff_to_target(SpiderWallAngleWork *work, s16 max_step) {

    SpiderTargetPos *target;
    u16 s64, s66, s68;
    s16 ret;

    if (work->wall_edge_flg != 0) {
        target = (SpiderTargetPos *)F5_PTR_GET(((SpiderGameStateWallTarget *)g_game_state)->cur_target_ptr, void);
    } else {
        target = (SpiderTargetPos *)g_player_actor;
    }
    s64 = work->rot_x;
    s68 = work->rot_z;
    s66 = work->rot_y;
    work->rot_x = 0;
    work->rot_z = 0;
    work->rot_y = (work->wall_dir_idx << 10) & ANGLE_MASK;
    ret = actor_calc_turn_step_xz(work, target->pos_x, target->pos_z, max_step);
    work->rot_x = s64;
    work->rot_y = s66;
    work->rot_z = s68;
    return ret;
}

void spider_spawn_fx(SpiderFxWork *work, u8 part_idx, u8 fx_id) {


    SpiderFxSvec fx_pos;
    SpiderFxSvec surface_ofs;
    MATRIX rot_mtx;
    s32 dir;
    s32 tmp;
    SpiderFxPart *p;
    SpiderFxDesc *e;
    s32 id;

    e = &k_spider_fx_desc_tbl[fx_id & BIT_MASK_7];
    tmp = actor_atan2_xz(work->pos_x_lo, work->pos_z_lo, work->pos_x_lo, work->pos_z_lo);
    p = F5_PTR_GET(work->parts_ptr, SpiderFxPart);
    p += part_idx;
    dir = (s16)tmp;
    id = e->be_flg & BIT_MASK_7;
    if (e->be_flg & SPIDER_FX_WORLD_SPACE_FLG) {
        fx_pos.vx = 0;
        fx_pos.vy = SPIDER_FX_POS_Y_WORLD;
        fx_pos.vz = 0;
        esp_spawn_basic((id << 24) | (e->fx_part_idx << 16) | e->routine_word, dir, &p->xform.mat, &fx_pos);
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
        fx_pos.vx += p->xform.pos.tx_lo;
        fx_pos.vy += p->xform.pos.ty_lo;
        fx_pos.vz += p->xform.pos.tz_lo;
        if (fx_id & SPIDER_FX_WORLD_SPACE_FLG) {
            fx_pos.vy = work->ground_y;
        }
        esp_spawn_basic((id << 24) | (e->fx_part_idx << 16) | e->routine_word, dir, &k_gte_identity_mtx, &fx_pos);
    }
}

void spider_spawn_poison_spit(SpiderSpitWork *work, s32 spit_type, s16 yaw) {

    SpiderSpitSvec v1;
    SpiderSpitSvec v2;
    MATRIX mat;
    SpiderSpitPart *p;

    p = F5_PTR_GET(work->parts_ptr, SpiderSpitPart);
    sca_query_floor_ceil_y(work->pos_x, SPIDER_SPIT_SCA_RAD, SPIDER_SCA_CHECK_CEIL_BIT, 0);
    if (!(spit_type & SPIDER_FX_WORLD_SPACE_FLG)) {
        v1.x = SPIDER_SPIT_OFS_X;
        v1.y = 0;
        v1.z = -SPIDER_SPIT_OFS_Z;
        esp_spawn_basic((spit_type << 16) | SPIDER_SPIT_ESP_BASE, yaw, p->world_mtx, &v1);
    } else {
        v1.x = work->rot_x;
        v1.y = work->rot_y;
        v1.z = work->rot_z;
        gte_rot_matrix_yxz(&v1, &mat);
        v2.x = SPIDER_SPIT_OFS_X;
        v2.y = 0;
        v2.z = -SPIDER_SPIT_OFS_Z;
        gte_apply_matrix_sv_asm(&mat, &v2, &v1);
        v1.x += p->world_tx_lo;
        v1.y += p->world_ty_lo;
        v1.z += p->world_tz_lo;
        esp_spawn_basic(((spit_type & BIT_MASK_7) << 16) | SPIDER_SPIT_ESP_BASE, yaw, &k_gte_identity_mtx, &v1);
    }
}

s32 spider_apply_melee_hit(void *actor, s32 is_partner, s32 max_xz_dist) {

    SpiderActor *target;
    s32 hit_ok;
    s32 target_dist;
    s32 dmg_res;

    if (is_partner != 0) {
        target = (SpiderActor *)F5_PTR_GET(((SpiderGameStateSpit *)g_game_state)->cur_target_ptr, s32);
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

s32 spider_check_melee_targets(SpiderPosActor *actor, s32 max_xz_dist, s32 max_y_diff) {


    s32 pl_dy;
    s32 partner_dy;

    pl_dy = actor->pos_y - ((SpiderGameStateMelee *)g_game_state)->pl_pos_y;
    if (pl_dy < 0) {
        pl_dy = -pl_dy;
    }
    if ((pl_dy < max_y_diff) && (spider_apply_melee_hit(actor, 0, max_xz_dist) != 0)) {
        sndmgr_queue_actor_sfx(1, actor);
        pad_rumble_add_small(2, 0);
        pad_rumble_add_large(8, SPIDER_MELEE_RUMBLE_FORCE, 0);
        return 1;
    }
    if (((SpiderGameStateMelee *)g_game_state)->game_status_flg & SPIDER_GAME_PARTNER_ACTIVE_FLG) {
        partner_dy = actor->pos_y - F5_PTR_GET(((SpiderGameStateMelee *)g_game_state)->cur_target_ptr, SpiderPosActor)->pos_y;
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

s32 spider_sever_random_leg(SpiderSeverLegWork *work) {

    s32 leg_ofs;
    s32 leg_idx;
    s32 part_flags;
    u32 end_part_idx;
    u32 start_part_idx;
    u32 part_idx;
    u8 b8;
    u8 *leg_state;
    SpiderSeverLegPart *leg_part;

    leg_state = work->leg_state_a;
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
                    leg_part = &F5_PTR_GET(work->parts_ptr, SpiderSeverLegPart)[part_idx];
                    part_flags = leg_part->be_flg;
                    if (((SpiderGameStateSeverFx *)g_game_state_save_hi)->detach_fx_flg & 8) {
                        part_flags |= SPIDER_PART_DETACH_FLG;
                    }
                    leg_part->be_flg = part_flags;
                    ang = work->rot_y;
                    part_idx++;
                    leg_part->ang_vel_y = 0;
                    leg_part->cur_rot_z = SPIDER_GIB_LEG_ROT_Z;
                    leg_part->cur_rot_y = -SPIDER_GIB_LEG_ROT_Y;
                    leg_part->ang_vel_x = SPIDER_GIB_LEG_ANG_VEL_X;
                    leg_part->gravity_y = -SPIDER_GIB_LEG_GRAV_Y;
                    leg_part->part_world_ofs = SPIDER_TINT_GIB_DARK;
                    leg_part->cur_rot_x = ang + ANGLE_180;
                }
                spider_spawn_fx((SpiderFxWork *)work, start_part_idx, 1);
                return 0;
            }
        }
        spider_spawn_fx((SpiderFxWork *)work, SPIDER_PART_ABDOMEN_U, 1);
        return 1;
    }
    return 1;
}

void spider_spawn_spiderlings(SpiderSpawnBabyWork *work, u16 status_flags, u8 count) {

    SpiderSpawnBabyWork *em;
    u32 n;

    if (work->baby_cnt == SPIDER_LEG_STATE_DONE_VAL) {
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
        em->status_flg = status_flags | (work->ground_y != 0);
        em->pos_x = work->pos_x;
        em->pos_y = work->pos_y;
        em->pos_z = work->pos_z;
        if (work->spider_ai_state < 2) {
            em->rot_y = (actor_rand_u8() & BYTE_MASK) << 4;
        } else {
            s32 r = (actor_rand_u8() & BYTE_MASK) << 2;
            s32 base = (work->wall_dir_idx << 10) - ANGLE_45;
            em->rot_y = base + r;
        }
        em->baby_spawn_param = 1;
        em->col_box = ((SpiderBabyInitPreset *)k_spider_surface_hitbox_tbl)->part_world_ofs;
    }
}

void spider_set_target_damage_state(s32 is_partner, s32 hit_dir) {

    SpiderActor *p;
    if (is_partner != 0) {
        p = (SpiderActor *)F5_PTR_GET(((SpiderGameStateBabyTarget *)g_game_state)->cur_target_ptr, u8);
    } else {
        p = (SpiderActor *)g_player_actor;
    }
    p->routine.b.b0 = 2;
    p->routine.b.b1 = hit_dir + 2;
    p->routine.b.b2 = 0;
    p->routine.b.b3 = 0;
    p->col_flags |= SPIDER_COL_FLG_INVULN;
}

void spider_set_target_death_state(s32 is_partner) {

    SpiderActor *target;

    if (is_partner != 0) {
        target = (SpiderActor *)F5_PTR_GET(((SpiderGameStateSpit *)g_game_state)->cur_target_ptr, s32);
    } else {
        target = (SpiderActor *)g_player_actor;
    }
    target->routine.b.b0 = 3;
    target->routine.b.b1 = 0;
    target->routine.b.b2 = 0;
    target->routine.b.b3 = 0;
}

s32 *spider_select_target(SpiderActor *actor) {

    s32 *target;
    s32 partner_dist;

    target = (void *)g_player_actor;
    actor->sub.target_is_partner = 0;
    if (((SpiderGameStateSelectTgt *)g_game_state)->game_status_flg & SPIDER_GAME_PARTNER_ACTIVE_FLG) {
        partner_dist = actor->dist_partner.w;
        if (((partner_dist & SPIDER_DIST_FLAG_MASK) == SPIDER_DIST_PARTNER_VALID) && ((u32)(partner_dist & SPIDER_DIST_MASK) < actor->dist_player.w)) {
            target = F5_PTR_GET(((SpiderGameStateSelectTgt *)g_game_state)->cur_target_ptr, s32);
            actor->sub.target_is_partner = 1;
        }
    }
    return target;
}

void spider_play_footstep_se(void *actor) {

    s32 sfx_id;

    if (*F5_PTR_GET(((SpiderActor *)actor)->keyframe_flg_ptr, s32) & SPIDER_KF_FOOTSTEP_SE_BIT) {
        sfx_id = SPIDER_SFX_WATER_STEP;
        if (((SpiderActor *)actor)->water_y == 0) {
            sfx_id = k_spider_footstep_se_tbl[((SpiderActor *)actor)->sub.footstep_se_idx];
        }
        sndmgr_queue_actor_sfx(sfx_id, actor);
        ((SpiderActor *)actor)->sub.footstep_se_idx = (((SpiderActor *)actor)->sub.footstep_se_idx + 1) % 3;
    }
}

void spider_tint_body_parts(void *actor, s32 tint_rgb) {
    u32 i;

    i = 0;
    do {
        SpiderPart *p = F5_PTR_GET(((SpiderActor *)actor)->parts_ptr, SpiderPart);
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
            ((SpiderActor *)actor)->sub.corpse_water_flg = -1;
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
    ((SpiderActor *)actor)->sub.corpse_water_flg = 1;
    return 1;
}

void spider_update_spark_fx(SpiderActor *actor) {

    u32 idx;
    u8 part_idx;
    SpiderPart *p;

    if (actor->sub.spark_fx_timer != 0) {
        if ((--actor->sub.spark_fx_timer) & 1) {
            for (idx = 0; idx < 3U; idx++) {
                part_idx = k_spider_spark_part_ids[actor_rand_u8() & 7];
                p = &F5_PTR_GET(actor->parts_ptr, SpiderPart)[part_idx];
                if ((p->be_flg & SPIDER_PART_ATTACHED_MASK) == 1) {
                    spider_spawn_fx((SpiderFxWork *)actor, part_idx, 9);
                }
            }
        }
    }
}

void spider_set_height_aim_flags(SpiderActor *actor) {

    SpiderActor *p = (SpiderActor *)g_player_actor;
    s32 diff;

    actor->be_flg &= SPIDER_BE_FLG_AIM_CLEAR_MASK;
    switch (actor->sub.surface_mode) {
    case SPIDER_SURFACE_FLOOR:
        actor->be_flg |= SPIDER_BE_FLG_AIM_FLOOR;
        break;
    case SPIDER_SURFACE_CEILING:
        actor->be_flg |= SPIDER_BE_FLG_AIM_HIGH;
        break;
    case SPIDER_SURFACE_WALL:
    case SPIDER_SURFACE_WALL_AMBUSH:
        diff = p->pos.w.y - actor->pos.w.y;
        if (diff > SPIDER_AIM_HEIGHT_HIGH) {
            actor->be_flg |= SPIDER_BE_FLG_AIM_HIGH;
        } else {
            actor->be_flg |= SPIDER_BE_FLG_AIM_CEIL;
            if (diff < SPIDER_AIM_HEIGHT_LOW) {
                actor->be_flg |= SPIDER_BE_FLG_AIM_LOW;
            }
        }
        break;
    }
}
