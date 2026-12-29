/* enemies/em_birkin_g1.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Birkin G1 game flags, actor flags, and collision constants */
#define G1_GAME_STOP_FLG               0x20000000
#define G1_GAME_EASY_FLG               0x20
#define G1_GAME_SMASH_KILL_FLG         0x100
#define G1_GAME_EVENT_LOCK_FLG         0x40
#define G1_BE_FLG_INIT                 0x0C000000
#define G1_BE_FLG_EMBRYO_ONLY          0xA
#define G1_BODY_PART_COUNT             16
#define G1_PART_PIPE_LOCAL_TX          0xC
#define G1_SUB_MUTATE_INTRO            0xA
#define G1_SUB_IMPLANT_SCENE           0xB
#define G1_SUB_SCRIPT_WALK_A           0xC
#define G1_SUB_SCRIPT_WALK_B           0xD
#define G1_ANIM_ID_FLINCH_FRONT        10
#define G1_FLINCH_DECAY_FRAMES         15
#define G1_FLINCH_RAGE_TRIGGER         50
#define G1_FLINCH_THRESH               12
#define G1_IDLE_PULSE_SCALE_STEP       35
#define G1_IDLE_PULSE_Y_BASE_STEP      16
#define G1_JAB_COOLDOWN_THRESH         10
#define G1_TIMER_COOLDOWN_SHORT        10
#define G1_TIMER_COOLDOWN_JAB          15
#define G1_TIMER_COOLDOWN_CLANG        40
#define G1_SWING_HIT_COOLDOWN_BONUS    15
#define G1_TIMER_APPROACH_HOLD         60
#define G1_TIMER_SMASH_APPROACH_MAX    90
#define G1_SMASH_RAGE_START_FRAME      10
#define G1_MUTATE_SCALE_Y_STEP         10
#define G1_MUTATE_BLOOD_BURST_FRAME    15
#define G1_MUTATE_EYE_OPEN_INIT_RATE   10
#define G1_MUTATE_CONVULSE_DECAY       10
#define G1_EYELID_MORPH_ACCEL_STEP     10
#define G1_TIMER_MUTATE_EYE_LOOK_DOWN  10
#define G1_EYE_UV_TARGET_SIDE_X        10
#define G1_EYE_UV_TARGET_VERT_Y        14
#define G1_EYE_UV_CLAMP_MAX            20
#define G1_EYE_UV_CLAMP_MIN            17
#define G1_EYE_UV_RAND_HALF            14
#define G1_EYE_UV_RAND_SPAN_U          28U
#define G1_PL_DEATH_BLOOD_END_FRAME    10
#define G1_RUMBLE_SMASH_INIT_DUR       10
#define G1_RUMBLE_SMASH_RAMP1_DUR      30
#define G1_RUMBLE_SMASH_RAMP1_END      80
#define G1_RUMBLE_SMASH_RAMP1_DELAY    10
#define G1_RUMBLE_SMASH_PULSE1_DELAY   55
#define G1_RUMBLE_SMASH_PULSE2_DELAY   60
#define G1_RUMBLE_SMASH_PULSE3_DELAY   66
#define G1_RUMBLE_SMASH_PULSE4_DELAY   75
#define G1_RUMBLE_SMASH_MID_DUR        30
#define G1_RUMBLE_SMASH_MID_DELAY      45
#define G1_RUMBLE_SMASH_RAMP2_DELAY    75
#define G1_RUMBLE_SMASH_FINAL_DUR      60
#define G1_BG_COL_MASK                 0x400
#define G1_SCA_WALL_QUERY_MASK         0x8000
#define G1_INVULN_FLG                  0x80
#define G1_INVULN_CLEAR_MASK           0x7F
#define G1_AI_FLG_RAGE_BIT             0x01
#define G1_AI_FLG_RAGE_CLR             0xFFFE
#define G1_AI_FLG_FLINCH_CLR           0xFFFD
#define G1_AI_FLG_RETREAT_READY        0x10
#define G1_AI_FLG_COUNTER_RETREAT      0x11
#define G1_AI_FLG_PIPE_CLANG           0x20
#define G1_AI_FLG_PIPE_CLANG_CLR       0xFFDF
#define G1_AI_FLG_SKIP_COL             0x40
#define G1_AI_FLG_SKIP_COL_CLR         0xFFBF
#define G1_AI_FLG_IN_FLINCH            0x80
#define G1_AI_FLG_IN_FLINCH_CLR        0xFF7F
#define G1_ATTR_MODE_MASK              0xFFF
#define G1_ATTR_HI_MASK                0xF000
#define G1_ATTR_CUTSCENE_FLG           0x4000
#define G1_ATTR_CUTSCENE_CLR           0xBFFF
#define G1_ROOM_FLG_CLEAR_BIT1         0xFD
#define G1_PL_ROOM_FLG_JAB_HIT         0x12
#define G1_PART_SCALE_ENABLE_FLG       0x400
#define G1_PART_HIDE_FLG               0x4000
#define G1_PART_IMPLANT_HIDE_FLG       0x4401
#define G1_PART_EMBRYO_ATTACH_FLG      0x8040
#define G1_PART_BLOOD_STAIN_FLG        0x80
#define G1_ANIM_EVT_HIT_ACTIVE         0x30000
#define G1_ANIM_EVT_WALL_CHECK         0x10000
#define G1_ANIM_EVT_KILL_BLOOD         0x20000
#define G1_SCRIPT_FLG_STEP_DONE        0x10
#define G1_SCRIPT_FLG_EYE_A            0x20
#define G1_SCRIPT_FLG_EYE_B            0x40
#define G1_SCRIPT_FLG_EYE_C            0x80
#define G1_SCRIPT_FLG_EYE_D            0x100
#define G1_HOST_ACTOR_ID_ALT           0x44
#define G1_EM_ID_BASE                  0x10

/* Birkin G1 HP, dimensions, shadow, distances, and attack ranges */
#define G1_HP_NORMAL                   500
#define G1_HP_EASY                     400
#define G1_HP_RAGE_THRESH              200
#define G1_NECK_BONE_INIT_Y            0x7E
#define G1_PART_COL_XY                 0x20
#define G1_PART_COL_DEPTH              0x264
#define G1_PART_COL_HEIGHT             0x138
#define G1_ACTOR_COL_OFS_Y             (-1500)
#define G1_ACTOR_COL_WIDTH             800
#define G1_ACTOR_COL_HEIGHT            1500
#define G1_ACTOR_ATTACK_POWER          500
#define G1_SHADOW_PACKED_SIZE          0x02BC0320
#define G1_PART_PIPE_LOCAL_TY          0x86
#define G1_PART_PIPE_LOCAL_TZ          0x1E
#define G1_PART_PIPE_ROT_X             (-200)
#define G1_PART_SCALE_XZ_INIT          0xC28
#define G1_PART_SCALE_Y_INIT           0xEB8
#define G1_EMBRYO_HOST_TX_A            0xEB
#define G1_EMBRYO_HOST_TY_A            0xB7
#define G1_EMBRYO_HOST_TX_B            0xF6
#define G1_EMBRYO_HOST_TY_B            0xFB
#define G1_EMBRYO_DROP_X_A             0x3543
#define G1_EMBRYO_DROP_Z_A             0x4450
#define G1_EMBRYO_DROP_X_B             0x51BA
#define G1_EMBRYO_DROP_Z_B             0x61BC
#define G1_EMBRYO_DROP_Y_OFS           0x7D0
#define G1_EMBRYO_DROP_ROT_X           0x258
#define G1_EMBRYO_FLOOR_Y              0x96
#define G1_DIST_JAB_MAX_U              0x5DCU
#define G1_DIST_MELEE_NEAR_U           0x708U
#define G1_DIST_SMASH_MAX_U            0x9C4U
#define G1_DIST_BACKSTEP_END_U         0x9C5U
#define G1_DIST_SWING_MAX_U            0xBB8U
#define G1_DIST_SWING_ABORT_U          0xED9U
#define G1_DIST_SMASH_APPROACH_FAR     2400
#define G1_DIST_SMASH_APPROACH_MIN     2000
#define G1_DIST_SMASH_APPROACH_MAX     3300
#define G1_RETREAT_MIN_POS_X           0x2133
#define G1_CONE_WIDE                   0x5F4
#define G1_CONE_SWING_ABORT            0x52C
#define G1_CONE_MED                    0x338
#define G1_CONE_IDLE_NEAR              0x320
#define G1_CONE_NARROW                 0x270
#define G1_PIPE_OFS_Y                  0x183
#define G1_PIPE_MID_X                  0x1F4
#define G1_PIPE_SWING_TIP_X            0x44C
#define G1_PIPE_JAB_TIP_X              0x3E8
#define G1_PIPE_SPARK_X                0x320
#define G1_PIPE_SWING_HIT_RAD          0x384
#define G1_PIPE_SWING_HIT_RAD_U        0x384U
#define G1_PIPE_JAB_HIT_RAD            0x320
#define G1_PIPE_WALL_CHECK_RAD         0x190
#define G1_PIPE_WALL_CHECK_Y_OFS       0x96
#define G1_SMASH_WALL_CHECK_RAD        200
#define G1_SMASH_SPARK_X               800
#define G1_SMASH_HIT_OFS_A_X           300
#define G1_SMASH_HIT_OFS_B_X           1100
#define G1_SMASH_HIT_RAD               600
#define G1_SMASH_KILL_DAMAGE           500
#define G1_SWING_DAMAGE                0x1E
#define G1_JAB_DAMAGE                  0x14
#define G1_HIT_KNOCKBACK_VEL           0x96
#define G1_PL_SLIDE_VEL_INIT           0x320
#define G1_PL_SLIDE_VEL_DEC            0x96
#define G1_PL_SLIDE_VEL_MIN            0x12C
#define G1_PL_SLIDE_VEL_STOP_DEC       0x14

/* Birkin G1 AI routine words & packed animation command words */
#define G1_RTN_WALK                    0x01010000
#define G1_RTN_PIPE_SWING              0x01020000
#define G1_RTN_PIPE_JAB                0x01030000
#define G1_RTN_BACKSTEP                0x01040000
#define G1_RTN_BACKSTEP_ALT            0x01040200
#define G1_RTN_OVERHEAD_SMASH          0x01050000
#define G1_RTN_PIPE_CLANG              0x01060000
#define G1_RTN_SMASH_START             0x01070000
#define G1_RTN_RAGE_ROAR               0x01080000
#define G1_RTN_RETREAT_JUMP            0x01090000
#define G1_RTN_PAIR_RETREAT_JUMP       0x109
#define G1_PL_RTN_KNOCKBACK_SLIDE      0x02050100
#define G1_PL_RTN_SMASH_DEATH          0x06000000

#define G1_ANIM_SPD_HALF               0x80
#define G1_ANIM_SPD_1X                 0x100
#define G1_ANIM_SPD_2X                 0x200
#define G1_ANIM_SPD_4X                 0x400
#define G1_ANIM_SPD_REV_HALF           0x10080

#define G1_ANIM_FLAGS_STD              0x300
#define G1_ANIM_IDLE                   0x1F00
#define G1_ANIM_WALK_NORM              0x01001F00
#define G1_ANIM_PL_SLIDE_A             0x01060300
#define G1_ANIM_PL_SLIDE_B             0x02000300
#define G1_ANIM_JAB_A                  0x02000F00
#define G1_ANIM_JAB_B                  0x020A0F00
#define G1_ANIM_SWING_BASE             0x04000000
#define G1_ANIM_COUNTER_SWING          0x04210300
#define G1_ANIM_SMASH                  0x06000F00
#define G1_ANIM_CLANG_RECOIL           0x07000200
#define G1_ANIM_PL_SMASH_DEATH         0x07000300
#define G1_ANIM_SWING_FOLLOW_BASE      0x08000000
#define G1_ANIM_COUNTER_FOLLOW         0x08000300
#define G1_ANIM_SWING_RAGE_BASE        0x0B000000
#define G1_ANIM_WALK_RAGE              0x0C001F00
#define G1_ANIM_RETREAT_WALK           0x0E001F00
#define G1_ANIM_MUTATE_TRANSFORM       0x0F001F00
#define G1_ANIM_RETREAT_JUMP           0x10001F00
#define G1_ANIM_ROAR_RAGE              0x11000700
#define G1_ANIM_MUTATE_PIPE_GRAB       0x12001F00
#define G1_ANIM_MUTATE_ROAR            0x13001F00
#define G1_ANIM_IMPLANT_POSE           0x14000000

/* Birkin G1 movement, timers, morph weights, FX, SFX, and rumble */
#define G1_TURN_SPD_SLOW               0x10
#define G1_TURN_SPD_MED                0x20
#define G1_TURN_SPD_FAST               0x40
#define G1_WALK_VEL_ACCEL              0x28
#define G1_WALK_ACCEL_FRAME_U          0x10U
#define G1_SMASH_ACCEL_FRAME           0x15
#define G1_SWING_FOLLOW_FRAME_A        0x2E
#define G1_SWING_FOLLOW_FRAME_B        0x1E
#define G1_SWING_LIM_NORM              0x1E
#define G1_SWING_LIM_RAGE              0x14
#define G1_ROAR_START_FRAME            0x1C
#define G1_MUTATE_CONVULSE_FRAME       0x76
#define G1_MUTATE_MORPH_FRAME          0x15
#define G1_MUTATE_ROAR_SWITCH_FRAME    0x32
#define G1_PL_DEATH_SFX_FRAME          0x17
#define G1_TIMER_COOLDOWN_BASE         0x1E
#define G1_TIMER_MUTATE_WAIT           0x78
#define G1_TIMER_MUTATE_GRAB           0x50
#define G1_TIMER_MUTATE_PHASE          0x5A
#define G1_TIMER_MUTATE_SCALE          0x28
#define G1_TIMER_MUTATE_EYE            0x46
#define G1_TIMER_IMPLANT_EXTEND        0x3C
#define G1_TIMER_IMPLANT_HOLD          0x2D
#define G1_TIMER_IMPLANT_SUB           0x80
#define G1_TIMER_IMPLANT_PULSE_MID     0x10
#define G1_TIMER_IMPLANT_NEXT          0x1E
#define G1_TIMER_IMPLANT_SWING_MAX     0x5A
#define G1_TIMER_EMBRYO_INIT           0x1E
#define G1_TIMER_EMBRYO_CYCLE          0x3C
#define G1_TIMER_FIRE_FX_COOLDOWN      0x2D
#define G1_MORPH_STEP_IDLE             200
#define G1_MORPH_STEP_MUTATE_FAST      0xC8
#define G1_MORPH_STEP_MUTATE_SLOW      0x64
#define G1_MORPH_STEP_IMPLANT_EXT      0x199
#define G1_MORPH_STEP_IMPLANT_PULSE    0x14
#define G1_MORPH_STEP_IMPLANT_FAST     0x200
#define G1_MORPH_STEP_IMPLANT_MED      0x100
#define G1_MORPH_STEP_IMPLANT_SLOW     0x40
#define G1_MORPH_STEP_EMBRYO_SCALE     0x14
#define G1_MORPH_STEP_EMBRYO_SHRINK    0x200
#define G1_MORPH_STEP_EMBRYO_WEIGHT    0x400
#define G1_MORPH_MAX_EXCL              0x1001
#define G1_MUTATE_SCALE_STEP           0x1E
#define G1_EYELID_STEP_OPEN            0x400
#define G1_EYELID_TWITCH_MAX_EXCL      0xC01
#define G1_EYELID_TWITCH_MAX           0xC00
#define G1_EYELID_TWITCH_STEP          0x1F4
#define G1_EYELID_SPEED_STEP           0x64
#define G1_ORGAN_PULSE_INIT_RATE       0x200
#define G1_ORGAN_PULSE_HI_THRESH       0x624
#define G1_ORGAN_PULSE_LO_THRESH       0x200
#define G1_ORGAN_PULSE_HI_STEP         0x40
#define G1_ORGAN_PULSE_HI_MIN          0xC0
#define G1_ORGAN_PULSE_HI_MAX          0x180
#define G1_ORGAN_PULSE_LO_STEP         0x30
#define G1_ORGAN_PULSE_LO_MIN          0x90
#define G1_ORGAN_PULSE_LO_MAX          0x100

/* Birkin G1 ESP effect IDs, scale bases, and offsets */
#define G1_ESP_FIRE_BASE               0x05040000
#define G1_ESP_ACID_BASE               0x040F0000
#define G1_ESP_SPARK_BASE              0x06000000
#define G1_ESP_PIPE_SPARK              0x01061FA0
#define G1_ESP_SMASH_BLOOD             0x21000
#define G1_ESP_BLOOD_ALT_FLG           0x10000
#define G1_ESP_EMBRYO_BLOOD_BASE       0x140000
#define G1_ESP_EMBRYO_SCALE_BASE       0xDDC
#define G1_ESP_MUTATE_A                0x1000
#define G1_ESP_MUTATE_B                0x11000
#define G1_ESP_MUTATE_C                0xC18
#define G1_ESP_MUTATE_D                0x830
#define G1_ESP_MUTATE_E                0x10830
#define G1_ESP_SPRAY_SPLASH_A          0x217D0
#define G1_ESP_SPRAY_SPLASH_B          0x20C18
#define G1_ESP_SCALE_TINY              0x448
#define G1_ESP_SCALE_SMALL             0x830
#define G1_ESP_SCALE_BASE              0x1000
#define G1_ESP_SCALE_MED               0x13E8
#define G1_ESP_SCALE_LARGE             0x17D0
#define G1_ESP_SCALE_XLARGE            0x1BB8
#define G1_ESP_SCALE_HUGE              0x1FA0
#define G1_ESP_SCALE_ROCKET_A          0x3AF8
#define G1_ESP_SCALE_ROCKET_B          0x2770
#define G1_ESP_SPRAY_SCALE_BASE        0x65C
#define G1_ESP_SPRAY_SCALE_DEC         0x24
#define G1_ESP_SPRAY_SCALE_DEC_LAST    0x1E
#define G1_ESP_SPRAY_MAX_STEPS         0x11
#define G1_FX_MUTATE_OFS_X             0x64
#define G1_FX_MUTATE_OFS_Z             0xC8
#define G1_FX_MUTATE_OFS_Y_A           0xC8
#define G1_FX_MUTATE_OFS_Y_B           0x190
#define G1_FX_MUTATE_OFS_Y_C           0x258
#define G1_FX_EMBRYO_OFS_X             0x10
#define G1_FX_EMBRYO_OFS_Y             0x70
#define G1_FX_DMG_OFS_X                100
#define G1_FX_DMG_OFS_X_HEX            0x64
#define G1_FX_DMG_OFS_Y_STD            0x100
#define G1_FX_DMG_OFS_Y_HEAD           0x3BC
#define G1_FX_DMG_OFS_Z                0x80
#define G1_FX_DMG_JITTER_Y             0x40
#define G1_FX_SPARK_OFS_CENTER         0x80
#define G1_FX_SPARK_OFS_Y_HEAD         0xFE28
#define G1_FX_SPRAY_STEP_X             0x64
#define G1_FX_SPRAY_OFS_Y              0xC8
#define G1_FX_SPRAY_SWING_Y            0x1F4
#define G1_FX_SPRAY_JITTER_U           0x80U
#define G1_FX_RAND_CENTER_7F           0x40
#define G1_FX_RAND_CENTER_FF           0x80
#define G1_PL_BLOOD_DELAY_A            0x40
#define G1_PL_BLOOD_DELAY_B            0x80
#define G1_PL_BLOOD_COL_A              0x202030
#define G1_PL_BLOOD_COL_B              0x101030
#define G1_SFX_PL_HIT_A                0x04000001
#define G1_SFX_PL_HIT_B                0x04010001
#define G1_SFX_PL_SMASH_A              0x04020001
#define G1_SFX_PL_SMASH_B              0x04030001
#define G1_RUMBLE_PIPE_HIT             0xFA
#define G1_RUMBLE_SMASH_HEAVY          250
#define G1_RUMBLE_SMASH_MED            120
#define G1_RUMBLE_SMASH_DELAY_A        170
#define G1_RUMBLE_SMASH_DELAY_B        175
#define G1_ANIM_ID_SHIFT               24
#define G1_STATE_SUB_SHIFT             16

typedef enum BirkinG1IdleStep {
    G1_IDLE_INIT  = 0,
    G1_IDLE_PULSE = 1
} BirkinG1IdleStep;

typedef enum BirkinG1WalkStep {
    G1_WALK_INIT = 0,
    G1_WALK_LOOP = 1
} BirkinG1WalkStep;

typedef enum BirkinG1SwingStep {
    G1_SWING_INIT = 0,
    G1_SWING_EXEC = 1
} BirkinG1SwingStep;

typedef enum BirkinG1JabStep {
    G1_JAB_INIT = 0,
    G1_JAB_EXEC = 1
} BirkinG1JabStep;

typedef enum BirkinG1OverheadSmashStep {
    G1_SMASH_APPROACH_INIT    = 0,
    G1_SMASH_APPROACH         = 1,
    G1_SMASH_STRIKE_INIT      = 2,
    G1_SMASH_STRIKE           = 3,
    G1_SMASH_KILL_STEP_INIT   = 4,
    G1_SMASH_KILL_STEP        = 5,
    G1_SMASH_KILL_STRIKE_INIT = 6,
    G1_SMASH_KILL_STRIKE      = 7,
    G1_SMASH_KILL_ROAR_INIT   = 8,
    G1_SMASH_KILL_ROAR        = 9,
    G1_SMASH_KILL_WALK_INIT   = 10,
    G1_SMASH_KILL_WALK        = 11
} BirkinG1OverheadSmashStep;

typedef enum BirkinG1BackstepStep {
    G1_BACKSTEP_INIT = 0,
    G1_BACKSTEP_MOVE = 1
} BirkinG1BackstepStep;

typedef enum BirkinG1PipeClangStep {
    G1_CLANG_INIT   = 0,
    G1_CLANG_RECOIL = 1
} BirkinG1PipeClangStep;

typedef enum BirkinG1RageRoarStep {
    G1_ROAR_INIT = 0,
    G1_ROAR_PLAY = 1
} BirkinG1RageRoarStep;

typedef enum BirkinG1RetreatJumpStep {
    G1_RETREAT_FIND_TARGET = 0,
    G1_RETREAT_WALK        = 1,
    G1_RETREAT_ALIGN_LEDGE = 2,
    G1_RETREAT_JUMP_INIT   = 3,
    G1_RETREAT_JUMP        = 4,
    G1_RETREAT_DONE        = 5
} BirkinG1RetreatJumpStep;

typedef enum BirkinG1MutateIntroStep {
    G1_MUTATE_WAIT      = 0,
    G1_MUTATE_WALK_IN   = 1,
    G1_MUTATE_GRAB_PIPE = 2,
    G1_MUTATE_CONVULSE  = 3,
    G1_MUTATE_TRANSFORM = 4,
    G1_MUTATE_EYE_OPEN  = 5,
    G1_MUTATE_ROAR_A    = 6,
    G1_MUTATE_ROAR_B    = 7
} BirkinG1MutateIntroStep;

typedef enum BirkinG1ImplantSceneStep {
    G1_IMPLANT_INIT        = 0,
    G1_IMPLANT_WAIT        = 1,
    G1_IMPLANT_EXTEND      = 2,
    G1_IMPLANT_PULSE_INIT  = 3,
    G1_IMPLANT_PULSE       = 4,
    G1_IMPLANT_INJECT      = 5,
    G1_IMPLANT_DETACH      = 6,
    G1_IMPLANT_DROP_BOUNCE = 7,
    G1_IMPLANT_WRITHE_UP   = 8,
    G1_IMPLANT_WRITHE_DOWN = 9
} BirkinG1ImplantSceneStep;

typedef enum BirkinG1EmbryoWritheStep {
    G1_EMBRYO_INIT   = 0,
    G1_EMBRYO_PULSE  = 1,
    G1_EMBRYO_SHRINK = 2,
    G1_EMBRYO_VANISH = 3,
    G1_EMBRYO_DONE   = 4
} BirkinG1EmbryoWritheStep;

typedef enum BirkinG1ScriptWalkAStep {
    G1_SCWALK_A_WAIT        = 0,
    G1_SCWALK_A_WALK_1      = 1,
    G1_SCWALK_A_PAUSE_INIT  = 2,
    G1_SCWALK_A_PAUSE       = 3,
    G1_SCWALK_A_WALK_2_INIT = 4,
    G1_SCWALK_A_WALK_2      = 5
} BirkinG1ScriptWalkAStep;

typedef enum BirkinG1ScriptWalkBStep {
    G1_SCWALK_B_WAIT        = 0,
    G1_SCWALK_B_WALK_1      = 1,
    G1_SCWALK_B_ACTION_INIT = 2,
    G1_SCWALK_B_ACTION      = 3,
    G1_SCWALK_B_WAIT_2      = 4,
    G1_SCWALK_B_WALK_2      = 5,
    G1_SCWALK_B_DONE        = 6
} BirkinG1ScriptWalkBStep;

typedef enum BirkinG1FlinchStep {
    G1_FLINCH_INIT = 0,
    G1_FLINCH_PLAY = 1
} BirkinG1FlinchStep;

typedef enum BirkinG1BloodSprayState {
    G1_SPRAY_IDLE   = 0,
    G1_SPRAY_START  = 1,
    G1_SPRAY_ACTIVE = 2
} BirkinG1BloodSprayState;

typedef enum BirkinG1DieCounterStep {
    G1_DIE_COUNTER_INIT   = 0,
    G1_DIE_COUNTER_FLINCH = 1,
    G1_DIE_COUNTER_ROAR   = 2,
    G1_DIE_COUNTER_SWING  = 3
} BirkinG1DieCounterStep;

typedef enum BirkinG1PlKnockbackStep {
    G1_PL_KNOCKBACK_INIT = 0,
    G1_PL_KNOCKBACK_PLAY = 1
} BirkinG1PlKnockbackStep;

typedef enum BirkinG1PlSlideStep {
    G1_PL_SLIDE_INIT      = 0,
    G1_PL_SLIDE_FLY       = 1,
    G1_PL_SLIDE_LAND_INIT = 2,
    G1_PL_SLIDE_LAND      = 3,
    G1_PL_SLIDE_RECOVER   = 4
} BirkinG1PlSlideStep;

typedef enum BirkinG1PlSmashDeathStep {
    G1_PL_SMASH_DEATH_INIT = 0,
    G1_PL_SMASH_DEATH_PLAY = 1,
    G1_PL_SMASH_DEATH_DONE = 2
} BirkinG1PlSmashDeathStep;

typedef enum BirkinG1EyelidBlinkStep {
    G1_EYELID_BLINK_CLOSE = 0,
    G1_EYELID_BLINK_OPEN  = 1
} BirkinG1EyelidBlinkStep;

typedef enum BirkinG1EyelidTwitchStep {
    G1_EYELID_TWITCH_CLOSE = 0,
    G1_EYELID_TWITCH_OPEN  = 1,
    G1_EYELID_TWITCH_SHUT  = 2
} BirkinG1EyelidTwitchStep;

typedef enum BirkinG1OrganPulseStep {
    G1_ORGAN_PULSE_INIT     = 0,
    G1_ORGAN_PULSE_EXPAND   = 1,
    G1_ORGAN_PULSE_CONTRACT = 2
} BirkinG1OrganPulseStep;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 x;
    s16 z;
} BirkinG1Pos2s;
typedef struct {
    u8 pad00[8];
    u8 local_mtx_raw[0x50];
    u8 rot_raw[2];
    s16 rot_y;
    u8 pad5C[0x11C];
} BirkinG1HeadPart;
typedef struct {
    u8 pad00[4];
    u8 state_word;
    u8 pad05[0x61];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 anim_ptr_a;
    u8 pad1A8[0x70];
    s32 anim_ptr_b;
    u8 pad21C[0x18];
    F5_PTR_CELL(BirkinG1HeadPart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(void) target_actor;
    u8 pad254[0x1B];
    u8 invuln_timer;
    u8 pad270[0x44];
    u8 flinch_decay_timer;
    u8 flinch_accum;
    u8 attack_cooldown;
    u8 retreat_pt_idx;
    u16 ai_flags;
    u8 pulse_phase;
    u8 pad2BB[0xD];
    u8 fire_fx_cooldown;
} BirkinG1UpdateActor;
typedef struct {
    u8 pad0[0x19A60];
    u32 game_status_flg;
    u8 pad19A64[0x7B96];
    s16 room_no;
} BirkinG1UpdateGameState;
typedef struct {
    u8 b[15];
} BirkinG1EyePolyIds;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0xC];
    s16 weight_a;
    u8 pad0E[2];
    s16 weight_b;
} BirkinG1InitMorphWeights;
typedef struct BirkinG1InitPart {
    u32 flags;
    u8 pad04[4];
    u8 local_mtx_raw[0x14];
    s32 local_tx;
    s32 local_ty;
    s32 local_tz;
    u8 pad28[0x10];
    u8 world_mtx_raw[0x14];
    s32 world_x;
    u8 pad50[8];
    SVECTOR rot;
    u8 pad60[4];
    F5_PTR_CELL(void) parent_mtx_ptr;
    u8 pad68[0x40];
    s32 mesh_ptr_0;
    s32 mesh_ptr_1;
    s32 mesh_ptr_2;
    s32 mesh_ptr_3;
    u8 padB8[0xC];
    s16 vtx_cnt;
    s16 nrm_cnt;
    s32 prim_ptr_a;
    s32 prim_ptr_b;
    u8 padD0[0x50];
    F5_PTR_CELL(BirkinG1InitMorphWeights) morph;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    F5_PTR_CELL(struct BirkinG1InitPart) parent_part;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    s16 col_w;
    s16 col_d;
    s16 col_h;
    u8 pad13C[0x3C];
} BirkinG1InitPart;
typedef struct {
    u8 pad0[0xE];
    s8 flags;
} BirkinG1ShadowSlot;
typedef struct {
    u32 flags;
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } state;
    u8 actor_id;
    u8 pad09[0x123];
    s16 col_rad_x;
    s16 col_rad_z;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    s16 col_w;
    s16 col_d;
    s16 col_h;
    u8 pad13C[0x6E];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    u32 anim_cmd;
    u8 pad1EC;
    s8 neck_bone_a;
    s8 neck_bone_b;
    s8 neck_bone_c;
    u8 pad1F0[2];
    s16 hp;
    u8 pad1F4[0x13];
    s8 swing_hit_flg;
    F5_PTR_CELL(BirkinG1ShadowSlot) shadow_slot;
    u8 pad20C[0x28];
    F5_PTR_CELL(BirkinG1InitPart) parts;
    u8 pad238[0x24];
    s8 room_flags;
    s8 head_part_idx;
    u8 pad25E[6];
    s16 ofs_x;
    u8 pad266[2];
    s16 ofs_y;
    u8 pad26A[2];
    s16 ofs_z;
    u8 pad26E;
    s8 invuln_timer;
    u8 pad270[0xA];
    s16 scale_y_base;
    u8 pad27C[8];
    s32 active_flg;
    u8 pad288[2];
    s16 attack_power;
    u8 pad28C[0x28];
    s8 flinch_decay_timer;
    s8 flinch_accum;
    s8 attack_cooldown;
    u8 pad2B7;
    s16 ai_flags;
    s8 pulse_phase;
    u8 pad2BB;
    s8 eyelid_state;
    s8 eyelid_step;
    u8 pad2BE[5];
    s8 spray_state;
    u8 pad2C4[4];
    s8 fire_fx_cooldown;
} BirkinG1InitActor;
typedef struct {
    u8 pad0[0x18298];
    F5_PTR_CELL(void) em_pl_grab_tbl[0x40];
    F5_PTR_CELL(void) em_pl_death_tbl[0x40];
    u8 pad18498[0x15A4];
    u32 difficulty_flg;
    u8 pad19A40[0x300];
    F5_PTR_CELL(BirkinG1InitActor) host_actor;
} BirkinG1InitGameState;
typedef struct { u8 pad[5]; u8 sub_routine; } BirkinG1AltMoveActor;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad2;
    s32 player_pos_z;
} BirkinG1IdleGameState;
typedef struct {
    u8 pad00[0xC];
    s16 weight_a;
    s16 weight_pad;
    s16 weight_b;
} BirkinG1IdleMorphWeights;
typedef struct {
    u8 pad00[0x120];
    F5_PTR_CELL(BirkinG1IdleMorphWeights) morph;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[0x4E];
} BirkinG1IdlePart;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x1E1];
    u32 anim_cmd;
    u8 pad1EC[0x1A];
    s8 swing_mode;
    s8 swing_hit_flg;
    u8 pad208[0x2C];
    F5_PTR_CELL(BirkinG1IdlePart) parts;
    u8 pad238[0x24];
    u8 room_flags;
    u8 pad25D[0x1D];
    s16 scale_y_base;
} BirkinG1IdleActor;
typedef struct {
    u32 flags;
    u32 state_word;
    u8 pad08[0x284];
    u32 dist_to_player;
    u8 pad290[0x26];
    u8 attack_cooldown;
    u16 ai_flags;
} BirkinG1WalkThinkActor;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad2;
    s32 player_pos_z;
    u8 pad3[0x19CEF - 0x19AB4];
    u8 player_invuln_flg;
} BirkinG1WalkThinkGameState;
typedef struct {
    u8 pad[0x18290];
    s32 walk_quad_ptr;
} BirkinG1WalkExecGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG1SwingVec3s;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u16 anim_blend;
    u16 start_frame;
    u16 anim_speed;
} BirkinG1PipeSwingEntry;
typedef struct {
    BirkinG1PipeSwingEntry e[4];
} BirkinG1PipeSwingTable;
typedef struct {
    u8 pad00[0x908];
    MATRIX pipe_world_mtx;
} BirkinG1PipePartBuf;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad08[0x20];
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x178];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim_cmd;
    u8 pad1EC[0xA];
    s16 sub_timer;
    u8 pad1F8[0xE];
    s8 swing_mode;
    s8 swing_hit_flg;
    u8 pad208[0xC];
    F5_PTR_CELL(u32) anim_event_ptr;
    u8 pad218[0xC];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22C[8];
    F5_PTR_CELL(BirkinG1PipePartBuf) parts;
    u8 pad238[0x54];
    u32 dist_to_player;
    u8 pad290[0x26];
    s8 attack_cooldown;
    u8 pad2B7[1];
    u16 ai_flags;
} BirkinG1PipeSwingActor;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } player_pos_x;
        u8 pad1AAC[4];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } player_pos_z;
        u8 pad1AB4[0x32];
        s16 player_rot_y;
        u8 pad1AE8[0x178];
        s16 player_vel_x;
        s16 player_vel_y;
        s16 player_vel_z;
        u8 pad1C66[2];
        s8 player_anim_id;
        s8 player_anim_frame;
        s8 player_anim_blend;
        u8 pad1C6B[0x39];
        s32 player_grapple_anim_a;
        s32 player_grapple_anim_b;
        u8 pad1CAC[0x24];
        F5_PTR_CELL(BirkinG1PipeSwingActor) player_grabber_actor;
        u8 pad1CD4[0x1B];
        u8 player_invuln_flg;
    } game_block;
} BirkinG1PipeSwingGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG1JabVec3s;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx_raw[0x140];
} BirkinG1JabPart;
typedef struct BirkinG1PipeJabActor {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x1E0];
    s32 anim_cmd;
    u8 pad1EC[0x28];
    F5_PTR_CELL(s32) anim_event_ptr;
    u8 pad218[0xC];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22C[0x8];
    F5_PTR_CELL(BirkinG1JabPart) parts;
    u8 pad238[0x7E];
    s8 attack_cooldown;
    u8 pad2B7[0x1];
    u16 ai_flags;
} BirkinG1PipeJabActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x1AC];
    s16 player_vel_x;
    s16 player_vel_y;
    s16 player_vel_z;
    u8 pad19C66[0x2];
    s8 player_anim_id;
    s8 player_anim_frame;
    s8 player_anim_blend;
    u8 pad19C6B[0x39];
    s32 player_grapple_anim_a;
    s32 player_grapple_anim_b;
    u8 pad19CAC[0x24];
    F5_PTR_CELL(BirkinG1PipeJabActor) player_grabber_actor;
    u8 pad19CD4[0x8];
    u8 player_room_flags;
    u8 pad19CDD[0x12];
    u8 player_invuln_flg;
} BirkinG1PipeJabGameState;
typedef struct {
    u8 pad0[0x38];
    MATRIX mtx;
    u8 pad58[0x120];
} BirkinG1SmashPart;
typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } state;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x178];
    s16 vel_x;
    u8 pad1E2[6];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    s16 sub_timer;
    u8 pad1F8[0xF];
    s8 swing_hit_flg;
    u8 pad208[0xC];
    F5_PTR_CELL(u32) anim_event_ptr;
    u8 pad218[0xC];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22C[8];
    F5_PTR_CELL(BirkinG1SmashPart) parts;
    u8 pad238[0x28];
    s16 nav_target_x;
    s16 nav_target_z;
    u8 pad264[0x28];
    u32 dist_to_player;
    u8 pad290[0x26];
    s8 attack_cooldown;
    u8 pad2B7;
    u16 ai_flags;
} BirkinG1OverheadSmashActor;
typedef struct {
    u8 pad0[0x19A3C];
    u32 difficulty_flg;
    u8 pad19A40[0x68];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x1BE];
    s16 player_hp_state;
    u8 pad19C74[0x30];
    s32 player_grapple_anim_a;
    s32 player_grapple_anim_b;
    u8 pad19CAC[8];
    F5_PTR_CELL(BirkinG1SmashPart) player_parts;
    u8 pad19CB8[0x18];
    F5_PTR_CELL(BirkinG1OverheadSmashActor) player_grabber_actor;
    u8 pad19CD4[0x1B];
    u8 player_invuln_flg;
} BirkinG1OverheadSmashGameState;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} BirkinG1BackstepThinkGameState;
typedef struct {
    u8 pad0[4];
    s32 state_word;
    u8 pad8[0x284];
    u32 dist_to_player;
} BirkinG1BackstepThinkActor;
typedef struct {
    u8 pad00[4];
    union {
        u32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x1D8];
    s16 vel_x;
    u8 pad1E2[6];
    union {
        u32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    u8 pad1F6[0xC2];
    u16 ai_flags;
} BirkinG1BackstepExecActor;
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_pos_x;
    s32 pad;
    s32 player_pos_z;
} BirkinG1BackstepExecGameState;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad8[0x1E0];
    s32 anim_cmd;
    u8 pad1EC[0xCA];
    s8 attack_cooldown;
    u8 pad2B7[1];
    u16 ai_flags;
} BirkinG1PipeClangActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    u8 pad19AAC[4];
    s32 player_pos_z;
    u8 pad19AB4[0x23B];
    u8 player_invuln_flg;
} BirkinG1PipeClangGameState;
typedef struct {
    s16 x;
    s16 z;
} BirkinG1Point2s;
typedef struct {
    s16 a, b, c, d;
} BirkinG1RetreatZone;
typedef struct {
    u8 pad0[0x215FA];
    s16 room_no;
} BirkinG1RetreatGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG1MutateVec3s;
typedef struct {
    u8 pad00[0xC];
    s16 weight_a;
    u8 pad0E[2];
    s16 weight_b;
} BirkinG1MutateMorphWeights;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx_raw[0x20];
    u8 pad58[0x50];
    s32 mesh_ptr_0;
    s32 mesh_ptr_1;
    s32 mesh_ptr_2;
    s32 mesh_ptr_3;
    u8 padB8[0xC];
    s16 vtx_cnt;
    s16 nrm_cnt;
    s32 prim_ptr_a;
    s32 prim_ptr_b;
    u8 padD0[0x50];
    F5_PTR_CELL(BirkinG1MutateMorphWeights) morph;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[0x4E];
} BirkinG1MutatePart;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x142];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    s16 sub_timer;
    u8 pad1F8[0xE];
    s8 swing_mode;
    s8 swing_hit_flg;
    u8 pad208[0x2C];
    F5_PTR_CELL(BirkinG1MutatePart) parts;
    u8 pad238[0x24];
    u8 room_flags;
    u8 pad25D[0x13];
    u16 script_flags;
    u8 pad272[8];
    s16 scale_y_base;
    u8 pad27C[0x3C];
    u16 ai_flags;
    s8 pulse_phase;
    u8 pad2BB[5];
    s8 face_anim_timer;
    s8 face_anim_idx;
    s8 face_anim_pose;
} BirkinG1MutateIntroActor;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG1ImplantVec3s;
typedef struct {
    u32 flags;
    u8 pad04[4];
    MATRIX local_mtx;
    u8 pad28[0x10];
    MATRIX world_mtx;
    BirkinG1ImplantVec3s rot;
    u8 pad60[0xB1];
    s8 organ_timer;
    u8 pad112[0xA];
    s16 organ_weight;
    u8 pad11E[2];
    F5_PTR_CELL(BirkinG1MutateMorphWeights) morph;
    u8 pad124[4];
    s16 scale_z;
    u8 pad12A[0x4E];
} BirkinG1ImplantPart;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[1];
    u8 actor_id;
    u8 pad09[0x1D7];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s32 anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    s16 sub_timer;
    u8 pad1F8[0xE];
    s8 swing_mode;
    s8 swing_hit_flg;
    u8 pad208[0x2C];
    F5_PTR_CELL(BirkinG1ImplantPart) parts;
    u8 pad238[0x38];
    u16 script_flags;
    u8 pad272[0x42];
    s8 flinch_decay_timer;
    s8 flinch_accum;
    u8 pad2B6[4];
    s8 pulse_phase;
} BirkinG1ImplantSceneActor;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1D40];
        F5_PTR_CELL(BirkinG1ImplantSceneActor) host_actor;
    } game_block;
} BirkinG1ImplantGameState;
typedef struct {
    u8 pad00[0xC];
    s16 weight_a;
    s16 pad0E;
    s16 weight_b;
} BirkinG1EmbryoMorphWeights;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx_raw[0xD9];
    s8 organ_timer;
    s8 organ_dir;
    u8 pad113[0x9];
    s16 organ_weight;
    s16 organ_fx_timer;
    F5_PTR_CELL(BirkinG1EmbryoMorphWeights) morph;
    s16 scale_x;
} BirkinG1EmbryoPart;
typedef struct {
    u8 pad00[0x2B5];
    u8 flinch_accum;
} BirkinG1EmbryoActor;
typedef struct {
    u8 pad0[0x120];
    F5_PTR_CELL(s16) morph;
    u8 pad124[0x54];
} BirkinG1PulsePart;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 player_pos_x_lo;
        u8 pad1AAC[6];
        s16 player_pos_z_lo;
    } game_block;
} BirkinG1DamageGameState;
typedef struct {
    u8 pad_00[0xC];
    union {
        u16 u;
        s16 s;
    } weight_a;
    u16 pad_0E;
    union {
        u16 u;
        s16 s;
    } weight_b;
} BirkinG1MorphWeights;

typedef struct {
    s32 flags;
    u8 pad04[4];
    u8 local_mtx[0x30];
    u8 world_mtx[0xE8];
    F5_PTR_CELL(BirkinG1MorphWeights) morph;
    u8 pad124[0x54];
} BirkinG1Part;

typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0xC];
    u8 local_mtx[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x140];
    u16 attr_flags;
    u8 pad1AC[0x34];
    union {
        s16 s;
        u16 u;
    } vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[8];
    union {
        s16 s;
        u16 u;
    } phase_timer;
    u8 pad1F6[0x10];
    s8 swing_mode;
    s8 swing_hit_flg;
    u8 pad208[0x24];
    s32 scene_anim_a;
    s32 scene_anim_b;
    F5_PTR_CELL(BirkinG1Part) parts;
    u8 pad238[0x24];
    s8 room_flags;
    u8 pad25D[3];
    s16 nav_target_x;
    s16 nav_target_z;
    u8 pad264[0xB];
    u8 invuln_timer;
    u16 script_flags;
    u8 pad272[0x42];
    u8 flinch_decay_timer;
    u8 flinch_accum;
    s8 attack_cooldown;
    u8 pad2B7;
    u16 ai_flags;
    s8 pulse_phase;
    s8 eyelid_counter;
    u8 eyelid_state;
    u8 eyelid_step;
    u16 eyelid_speed;
    u8 face_anim_timer;
    u8 face_anim_idx;
    u8 face_anim_pose;
} BirkinG1Work;

typedef struct {
    u8 pose;
    u8 duration;
} BirkinG1FaceAnimKey;

typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(BirkinG1Part) parts;
} BirkinG1SparkFxActor;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} USVECTOR;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG1DieVec3s;
typedef struct {
    u8 pad0[0x19AAA];
    s16 player_pos_x_lo;
    u8 pad19AAC[6];
    s16 player_pos_z_lo;
} BirkinG1DieGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG1CounterVec3s;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } player_pos_x;
        s32 player_pos_y;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } player_pos_z;
        u8 pad1AB4[0x32];
        s16 player_rot_y;
        u8 pad1AE8[0x1BC];
        s32 player_grapple_anim_a;
        s32 player_grapple_anim_b;
        u8 pad1CAC[0x24];
        F5_PTR_CELL(void) player_grabber_actor;
        u8 pad1CD4[0x1B];
        u8 player_invuln_flg;
    } game_block;
} BirkinG1CounterGameState;
typedef struct {
    u8 pad_00[0x4C];
    s16 pos_x_hi;
    s16 pos_x_lo;
    union {
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_y;
    s16 pos_z_hi;
    s16 pos_z_lo;
    u8 pad_58[0xC8];
    F5_PTR_CELL(BirkinG1MorphWeights) morph;
    u8 pad_124[0x54];
} BirkinG1BodyPart;

typedef struct {
    s32 flags;
    union {
        s32 word;
        struct {
            u16 id_pair;
            u8 step;
            u8 sub_step;
        } h;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    u8 pad_08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
    } pos_z;
    u8 pad_34[0x178];
    s32 col_flags;
    u8 pad_1B0[0x38];
    s32 anim_word;
    u8 pad_1EC[6];
    s16 hp;
    s16 pad_1F4;
    union {
        u16 u;
        s16 s;
    } target_yaw;
    u8 pad_1F8[0x3C];
    F5_PTR_CELL(BirkinG1BodyPart) parts;
    u8 pad_238[0x28];
    s16 nav_target_x;
    s16 nav_target_z;
    u8 pad_264[0xA];
    u8 hit_zone;
    u8 pad_26F[0x29];
    s32 saved_state_word;
    u8 pad_29C[0x18];
    s8 flinch_decay_timer;
    u8 flinch_accum;
    u8 pad_2B6;
    s8 retreat_pt_idx;
    u16 ai_flags;
    u8 pad_2BA[2];
    s8 hit_reaction_flag;
    s8 hit_reaction_timer;
    u8 pad_2BE[5];
    union {
        u8 u;
        s8 s;
    } spray_state;
    s8 spray_step;
    u8 pad_2C5;
    u16 spray_angle;
    u8 fire_fx_cooldown;
} BirkinG1Actor;

typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    u8 pad08[0x22];
    s16 pos_x_lo;
    s32 pos_y;
    u8 pad30[2];
    s16 pos_z_lo;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x13];
    s8 swing_hit_flg;
    u8 pad208[0xC];
    F5_PTR_CELL(u32) anim_event_ptr;
    u8 pad218[0xC];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22C[0x42];
    u8 hit_zone;
    u8 invuln_timer;
    u8 pad270[0x48];
    u16 ai_flags;
    u8 pad2BA[2];
    s8 eyelid_state;
    s8 eyelid_step;
    u8 pad2BE[5];
    s8 spray_state;
} BirkinG1CounterRetreatActor;
typedef struct { u8 pad[0x19A5C]; s32 event_flags; } BirkinG1PlayerHitGameState;
typedef struct {
    u8 pad0[0x19A5C];
    s32 event_flags;
} BirkinG1PlayerSlideGameState;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx_raw[0xF8];
    s32 blood_delay;
    s32 blood_color;
    u8 pad138[0x40];
} BirkinG1DeathBloodPart;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x21];
    s32 pos[3];
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x180];
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } bytes;
    } anim_cmd;
    u8 pad1EC[0x48];
    F5_PTR_CELL(BirkinG1DeathBloodPart) parts;
    u8 pad238[0x24];
    s8 room_flags;
    u8 pad25D[0x12];
    u8 invuln_timer;
} BirkinG1PlayerDeathActor;
typedef struct {
    u8 pad0[0x19A5C];
    u32 event_flags;
    u8 pad19A60[0x212];
    s16 player_hp_state;
} BirkinG1PlayerDeathGameState;
typedef struct {
    u8 raw[7];
} BirkinG1EyeUvPolyIds;
typedef struct {
    u8 raw[15];
} BirkinG1EyeAllPolyIds;
typedef union {
    s16 s;
    struct {
        s8 hi;
        s8 lo;
    } b;
} BirkinG1S16Split;
typedef struct { u8 b[5]; } BirkinG1FacePolyGrpA;
typedef struct { u8 b[3]; } BirkinG1FacePolyGrpB;
typedef struct { u8 b[6]; } BirkinG1FacePolyGrpC;

extern s32 g_player_actor;
typedef void (*k_birkin_g1_main_state_tbl_PcFn)(BirkinG1UpdateActor *, s32, s32);
extern F5_FPTR_CELL(k_birkin_g1_main_state_tbl_PcFn) k_birkin_g1_main_state_tbl[];
extern s8 g_birkin_g1_eye_uv_x;
extern s8 g_birkin_g1_eye_uv_y;
extern s8 g_birkin_g1_eye_uv_target_x;
extern s8 g_birkin_g1_eye_uv_target_y;
extern s32 k_birkin_g1_move_mode_tbl;
extern s32 k_birkin_g1_move_think_tbl;
extern s32 k_birkin_g1_move_exec_tbl;
extern s32 g_sca_query_hit_flags;
extern BirkinG1PipeSwingTable k_birkin_g1_pipe_swing_tbl;
extern BirkinG1RetreatZone k_birkin_g1_retreat_zones_room_a[];
extern BirkinG1RetreatZone k_birkin_g1_retreat_zones_room_b[];
extern u16 k_birkin_g1_retreat_yaw_room_b[];
extern s8 k_birkin_g1_body_pulse_curve[];
extern s32 k_birkin_g1_face_anim_roar;
extern s32 k_birkin_g1_face_anim_mutate;
typedef void (*k_birkin_g1_embryo_organ_tbl_PcFn)(void *);
extern F5_FPTR_CELL(k_birkin_g1_embryo_organ_tbl_PcFn) k_birkin_g1_embryo_organ_tbl[];
extern s32 k_gte_identity_mtx;
extern u8 k_birkin_g1_flinch_weight_tbl[];
extern s32 k_birkin_g1_event_grab_tbl;
extern s32 k_birkin_g1_pl_death_tbl;
extern s32 g_em_eyeball_tex_slot;
extern BirkinG1EyeUvPolyIds k_birkin_g1_eye_uv_poly_ids;
extern BirkinG1FacePolyGrpA k_birkin_g1_face_poly_grp_a;
extern BirkinG1FacePolyGrpB k_birkin_g1_face_poly_grp_b;
extern BirkinG1FacePolyGrpC k_birkin_g1_face_poly_grp_c;
typedef void (*k_birkin_g1_eyelid_morph_tbl_PcFn)(void *);
extern F5_FPTR_CELL(k_birkin_g1_eyelid_morph_tbl_PcFn) k_birkin_g1_eyelid_morph_tbl[];

extern void actor_trigger_anim_sfx(BirkinG1UpdateActor *);
extern void ik_calc_head_yaw_offset(BirkinG1UpdateActor *, s32, s16 *);
extern void col_resolve_actor_all(BirkinG1UpdateActor *);
extern void col_check_actor_bg(BirkinG1UpdateActor *, s32);
extern s32 blk_path_update_enemy_route(BirkinG1UpdateActor *, VECTOR *, u8, u8);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 geom2d_point_in_quad(void *, void *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s16 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s32 actor_point_in_xz_rect(void *, void *);
extern void actor_turn_toward_yaw(void *, s32, s32);
extern s32 actor_calc_turn_step_yaw(void *, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern MATRIX *gte_mtx_mul_inplace(MATRIX *, MATRIX *);
extern void gte_mul_matrix_asm(MATRIX *, MATRIX *);
extern void actor_set_defeated_flag(BirkinG1CounterRetreatActor *);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void actor_scroll_part_tex_uv(void *, s32, s32, s32);
extern void gte_comp_matrix_asm(void *, void *, void *);
void birkin_g1_update_embryo_organ(BirkinG1Work *actor, void *part);
void birkin_g1_damage_flinch(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data);
void birkin_g1_spawn_fire_fx(BirkinG1Work *actor);
void birkin_g1_spawn_acid_fx(BirkinG1Work *actor);
void birkin_g1_spawn_grenade_fx(BirkinG1Work *actor);
void birkin_g1_spawn_rocket_fx(BirkinG1Work *actor);
void birkin_g1_spawn_spark_fx(BirkinG1SparkFxActor *actor);
void birkin_g1_update_blood_spray(BirkinG1Actor *actor);
void birkin_g1_die_counter_retreat(BirkinG1CounterRetreatActor *actor, s32 anim_hdr, s32 anim_data);
void birkin_g1_player_grab_update(BirkinG1Work *actor);
void birkin_g1_player_death_update(BirkinG1Work *actor);
void birkin_g1_update_eyeball_uv(void *actor, void *eye_part);
void birkin_g1_step_face_anim(BirkinG1Work *actor, void *head_part, BirkinG1FaceAnimKey *anim_keys);
void birkin_g1_update_eyelid_morph(BirkinG1Work *actor, void *eye_part);
void birkin_g1_pulse_organ_morph(BirkinG1Work *actor, BirkinG1Part *organ_part);
void birkin_g1_get_pipe_matrix(BirkinG1Work *actor, void *out_mtx);

extern u16 k_birkin_g1_retreat_yaw_room_a[];

typedef s32 (*BirkinG1VoidFn)(void);
typedef s32 (*BirkinG1ThinkFn)(void *);
typedef s32 (*BirkinG1ExecFn)(void *, s32, s32);
typedef void (*BirkinG1AltThinkFn)(BirkinG1AltMoveActor *);
typedef void (*BirkinG1AltExecFn)(BirkinG1AltMoveActor *, s32, s32);

extern u8 g_game_state[];
extern VECTOR g_player_pos;
extern u32 g_player_state_word;
extern s16 g_birkin_g1_eye_uv_acc_x;
extern s16 g_birkin_g1_eye_uv_acc_y;
extern BirkinG1S16Split g_birkin_g1_eye_uv_vel_x;
extern BirkinG1S16Split g_birkin_g1_eye_uv_vel_y;
extern u8 k_birkin_g1_eye_poly_ids[];
extern BirkinG1Pos2s k_birkin_g1_retreat_pts_room_a[];
extern BirkinG1Pos2s k_birkin_g1_retreat_pts_room_b[];

extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern s32 actor_offset_within_xz_dist(void *, void *, u32, void *);
extern u32 actor_rand_u8(void);
extern u32 actor_same_facing_hemi(void *, void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void morph_anim_eval_bones_only(void *, void *);
extern void morph_anim_eval_part_and_bones(void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern void sndmgr_queue_sfx_3d(u32, s32 *);

void birkin_g1_update(BirkinG1UpdateActor *actor) {
    s32 pad[2];
    VECTOR route_target;
    s16 head_yaw_ofs;
    BirkinG1HeadPart *p;

    route_target = g_player_pos;
    if (actor->ai_flags & 8) {
        if (((BirkinG1UpdateGameState *)g_game_state)->room_no != 3) {
            route_target.vx = k_birkin_g1_retreat_pts_room_a[actor->retreat_pt_idx & BIT_MASK_4].x;
            route_target.vz = k_birkin_g1_retreat_pts_room_a[actor->retreat_pt_idx & BIT_MASK_4].z;
        } else {
            route_target.vx = k_birkin_g1_retreat_pts_room_b[actor->retreat_pt_idx & BIT_MASK_4].x;
            route_target.vz = k_birkin_g1_retreat_pts_room_b[actor->retreat_pt_idx & BIT_MASK_4].z;
        }
    }
    blk_path_update_enemy_route(actor, &route_target, 0, 0);
    if (!(((BirkinG1UpdateGameState *)g_game_state)->game_status_flg & G1_GAME_STOP_FLG)) {
        if (actor->invuln_timer & G1_INVULN_CLEAR_MASK) {
            actor->invuln_timer--;
        }
        if (actor->ai_flags & 2) {
            actor->flinch_decay_timer--;
            if (actor->flinch_decay_timer == INVALID_IDX_U8) {
                if (actor->flinch_accum != 0) {
                    actor->flinch_accum--;
                }
                actor->flinch_decay_timer = G1_FLINCH_DECAY_FRAMES;
                if (actor->flinch_accum == 0) {
                    actor->ai_flags &= ~2;
                }
            }
        }
        if (actor->ai_flags & 4) {
            actor->ai_flags |= 1;
        }
        if (actor->attack_cooldown != 0) {
            actor->attack_cooldown--;
        }
        if (actor->fire_fx_cooldown != 0) {
            actor->fire_fx_cooldown--;
        }
        actor->pulse_phase = (actor->pulse_phase + 1) & BIT_MASK_6;
        F5_FPTR_GET(k_birkin_g1_main_state_tbl[actor->state_word], k_birkin_g1_main_state_tbl_PcFn)(actor, actor->anim_ptr_a, actor->anim_ptr_b);
        birkin_g1_update_blood_spray((BirkinG1Actor *)actor);
        F5_PTR_SET(actor->target_actor, void, &g_player_actor);
        ik_calc_head_yaw_offset(actor, actor->rot_y, &head_yaw_ofs);
        head_yaw_ofs &= ANGLE_MASK;
        if (head_yaw_ofs > ANGLE_180) {
            head_yaw_ofs -= ANGLE_MASK;
        }
        p = &F5_PTR_GET(actor->parts, BirkinG1HeadPart)[3];
        p->rot_y += head_yaw_ofs;
        gte_rot_matrix_yxz(p->rot_raw, p->local_mtx_raw);
        p->rot_y -= head_yaw_ofs;
        birkin_g1_update_eyeball_uv(actor, &F5_PTR_GET(actor->parts, BirkinG1HeadPart)[4]);
        birkin_g1_update_eyelid_morph((BirkinG1Work *)actor, &F5_PTR_GET(actor->parts, BirkinG1HeadPart)[4]);
        if (!(actor->ai_flags & G1_AI_FLG_SKIP_COL)) {
            actor_trigger_anim_sfx(actor);
        }
        col_resolve_actor_all(actor);
        col_check_actor_bg(actor, G1_BG_COL_MASK);
    }
}

void birkin_g1_unused_stub(void) {
}

void birkin_g1_init(BirkinG1InitActor *actor, s32 anim_hdr, s32 anim_data) {
    s32 pad_sp[2];
    BirkinG1EyePolyIds arr = *(BirkinG1EyePolyIds *)k_birkin_g1_eye_poly_ids;
    BirkinG1InitPart *p;
    BirkinG1InitPart *p2;
    s32 i;
    s32 tmp32;

    actor->state.w = RE2_RTN_MOVE_0;
    actor->ofs_z = 0;
    actor->ofs_y = 0;
    actor->ofs_x = 0;
    actor->invuln_timer = 0;
    actor->hp = G1_HP_NORMAL;
    if (((BirkinG1InitGameState *)g_game_state)->difficulty_flg & G1_GAME_EASY_FLG) {
        actor->hp = G1_HP_EASY;
    }
    actor->neck_bone_a = -G1_NECK_BONE_INIT_Y;
    actor->neck_bone_b = -G1_NECK_BONE_INIT_Y;
    actor->neck_bone_c = -G1_NECK_BONE_INIT_Y;
    actor->head_part_idx = 3;
    actor->room_flags = 0;

    p = &F5_PTR_GET(actor->parts, BirkinG1InitPart)[3];
    p->col_ofs_y = G1_PART_COL_XY;
    p->col_w = G1_PART_COL_XY;
    p->col_d = G1_PART_COL_DEPTH;
    p->col_h = G1_PART_COL_HEIGHT;
    p->col_ofs_x = 0;
    p->col_ofs_z = 0;

    actor->flinch_decay_timer = 0;
    actor->flinch_accum = 0;
    actor->attack_cooldown = 0;
    actor->pulse_phase = 0;
    actor->eyelid_state = 0;
    actor->eyelid_step = 0;
    actor->spray_state = 0;
    actor->fire_fx_cooldown = 0;

    g_birkin_g1_eye_uv_x = 0;
    g_birkin_g1_eye_uv_y = 0;
    g_birkin_g1_eye_uv_vel_x.s = 0;
    g_birkin_g1_eye_uv_vel_y.s = 0;
    g_birkin_g1_eye_uv_acc_x = 0;
    g_birkin_g1_eye_uv_acc_y = 0;
    g_birkin_g1_eye_uv_target_x = 0;
    g_birkin_g1_eye_uv_target_y = 0;

    actor->col_ofs_y = G1_ACTOR_COL_OFS_Y;
    actor->ai_flags = 0;
    actor->active_flg = 1;
    actor->col_ofs_x = 0;
    actor->col_ofs_z = 0;
    actor->col_w = G1_ACTOR_COL_WIDTH;
    actor->col_h = G1_ACTOR_COL_HEIGHT;
    actor->col_d = G1_ACTOR_COL_WIDTH;
    actor->col_rad_x = G1_ACTOR_COL_WIDTH;
    actor->col_rad_z = G1_ACTOR_COL_WIDTH;
    actor->attack_power = G1_ACTOR_ATTACK_POWER;
    actor->anim_cmd = 0;
    actor->flags |= G1_BE_FLG_INIT;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_1X);
    shadow_alloc_slot(&actor->shadow_slot, 0, G1_SHADOW_PACKED_SIZE, 0, &F5_PTR_GET(actor->parts, BirkinG1InitPart)[0].world_x);
    F5_PTR_SET(((BirkinG1InitGameState *)g_game_state)->em_pl_grab_tbl[actor->actor_id - G1_EM_ID_BASE], void, (void *)birkin_g1_player_grab_update);
    F5_PTR_SET(((BirkinG1InitGameState *)g_game_state)->em_pl_death_tbl[actor->actor_id - G1_EM_ID_BASE], void, (void *)birkin_g1_player_death_update);

    actor->flags |= 4;
    F5_PTR_GET(actor->parts, BirkinG1InitPart)[16].flags |= G1_PART_HIDE_FLG;

    {
        BirkinG1InitPart *base = F5_PTR_GET(actor->parts, BirkinG1InitPart);
        p = &base[17];
        p2 = &base[6];
        p->flags = 0;
        F5_PTR_SET(p->parent_mtx_ptr, void, base[6].world_mtx_raw);
        p->local_ty = G1_PART_PIPE_LOCAL_TY;
        p->local_tz = G1_PART_PIPE_LOCAL_TZ;
        F5_PTR_SET(p->parent_part, struct BirkinG1InitPart, p2);
        p->local_tx = G1_PART_PIPE_LOCAL_TX;
        p->rot.vx = G1_PART_PIPE_ROT_X;
        p->rot.vy = 0;
        p->rot.vz = 0;
        gte_rot_matrix_yxz(&p->rot, p->local_mtx_raw);
    }
    F5_PTR_GET(actor->parts, BirkinG1InitPart)[18].flags = 0;

    if ((actor->attr_flags & G1_ATTR_MODE_MASK) == 1) {
        actor->state.b.b1 = 1;
        return;
    }
    if ((actor->attr_flags & G1_ATTR_MODE_MASK) == 3) {
        actor->state.b.b1 = G1_SUB_SCRIPT_WALK_A;
        actor->attr_flags &= G1_ATTR_HI_MASK;
        return;
    }

    actor->state.b.b1 = G1_SUB_MUTATE_INTRO;
    actor->scale_y_base = G1_PART_SCALE_Y_INIT;
    actor->attr_flags |= G1_ATTR_CUTSCENE_FLG;

    p = &F5_PTR_GET(actor->parts, BirkinG1InitPart)[1];
    F5_PTR_GET(p->morph, BirkinG1InitMorphWeights)->weight_a = FX_ONE;
    morph_anim_eval_part_and_bones(actor, p);

    p = &F5_PTR_GET(actor->parts, BirkinG1InitPart)[2];
    F5_PTR_GET(p->morph, BirkinG1InitMorphWeights)->weight_a = FX_ONE;
    morph_anim_eval_part_and_bones(actor, p);

    p = &F5_PTR_GET(actor->parts, BirkinG1InitPart)[4];
    F5_PTR_GET(p->morph, BirkinG1InitMorphWeights)->weight_a = FX_ONE;
    F5_PTR_GET(p->morph, BirkinG1InitMorphWeights)->weight_b = 0;
    morph_anim_eval_part_and_bones(actor, p);
    morph_anim_eval_bones_only(actor, p);

    p = &F5_PTR_GET(actor->parts, BirkinG1InitPart)[5];
    F5_PTR_GET(p->morph, BirkinG1InitMorphWeights)->weight_a = FX_ONE;
    morph_anim_eval_part_and_bones(actor, p);

    p = F5_PTR_GET(actor->parts, BirkinG1InitPart);
    i = G1_BODY_PART_COUNT;
    do {
        p->flags |= G1_PART_SCALE_ENABLE_FLG;
        p->scale_x = G1_PART_SCALE_XZ_INIT;
        p->scale_y = G1_PART_SCALE_Y_INIT;
        p->scale_z = G1_PART_SCALE_XZ_INIT;
        p++;
    } while (--i);

    F5_PTR_GET(actor->parts, BirkinG1InitPart)[1].flags &= ~G1_PART_SCALE_ENABLE_FLG;
    F5_PTR_GET(actor->parts, BirkinG1InitPart)[2].flags &= ~G1_PART_SCALE_ENABLE_FLG;
    F5_PTR_GET(actor->parts, BirkinG1InitPart)[4].flags &= ~G1_PART_SCALE_ENABLE_FLG;
    F5_PTR_GET(actor->parts, BirkinG1InitPart)[5].flags &= ~G1_PART_SCALE_ENABLE_FLG;
    F5_PTR_GET(actor->parts, BirkinG1InitPart)[6].flags &= ~G1_PART_SCALE_ENABLE_FLG;

    p = &F5_PTR_GET(actor->parts, BirkinG1InitPart)[16];
    p->flags |= G1_PART_HIDE_FLG;
    p2 = &F5_PTR_GET(actor->parts, BirkinG1InitPart)[6];

    tmp32 = p->mesh_ptr_0; p->mesh_ptr_0 = p2->mesh_ptr_0; p2->mesh_ptr_0 = tmp32;
    tmp32 = p->mesh_ptr_1; p->mesh_ptr_1 = p2->mesh_ptr_1; p2->mesh_ptr_1 = tmp32;
    tmp32 = p->mesh_ptr_2; p->mesh_ptr_2 = p2->mesh_ptr_2; p2->mesh_ptr_2 = tmp32;
    tmp32 = p->mesh_ptr_3; p->mesh_ptr_3 = p2->mesh_ptr_3; p2->mesh_ptr_3 = tmp32;
    tmp32 = p->vtx_cnt; p->vtx_cnt = p2->vtx_cnt; p2->vtx_cnt = tmp32;
    tmp32 = p->nrm_cnt; p->nrm_cnt = p2->nrm_cnt; p2->nrm_cnt = tmp32;
    tmp32 = p->prim_ptr_b; p->prim_ptr_b = p2->prim_ptr_b; p2->prim_ptr_b = tmp32;
    tmp32 = p->prim_ptr_a; p->prim_ptr_a = p2->prim_ptr_a; p2->prim_ptr_a = tmp32;

    if (F5_PTR_GET(((BirkinG1InitGameState *)g_game_state)->host_actor, BirkinG1InitActor)->flags != 0) {
        BirkinG1InitPart *base = F5_PTR_GET(F5_PTR_GET(((BirkinG1InitGameState *)g_game_state)->host_actor, BirkinG1InitActor)->parts, BirkinG1InitPart);
        p = &F5_PTR_GET(actor->parts, BirkinG1InitPart)[18];
        p2 = &base[8];
        F5_PTR_SET(p->parent_mtx_ptr, void, base[8].world_mtx_raw);
        p->local_tx = G1_EMBRYO_HOST_TX_A;
        F5_PTR_SET(p->parent_part, struct BirkinG1InitPart, p2);
        p->local_ty = -G1_EMBRYO_HOST_TY_A;
        p->local_tz = 0;
        if (F5_PTR_GET(((BirkinG1InitGameState *)g_game_state)->host_actor, BirkinG1InitActor)->actor_id == G1_HOST_ACTOR_ID_ALT) {
            p->local_tx = G1_EMBRYO_HOST_TX_B;
            p->local_ty = -G1_EMBRYO_HOST_TY_B;
            p->local_tz = 0;
        }
    }

    if ((actor->attr_flags & G1_ATTR_MODE_MASK) == 2) {
        p = &F5_PTR_GET(actor->parts, BirkinG1InitPart)[17];
        p->flags = 1;
        actor->state.b.b1 = G1_SUB_IMPLANT_SCENE;
        p->flags |= G1_PART_SCALE_ENABLE_FLG;
        p->scale_x = FX_ONE;
        p->scale_y = FX_ONE;
        p->scale_z = 0;

        p = &F5_PTR_GET(actor->parts, BirkinG1InitPart)[18];
        p->flags = G1_PART_IMPLANT_HIDE_FLG;
        p->scale_x = FX_ONE;
        p->scale_y = FX_ONE;
        p->scale_z = FX_ONE;
        actor->swing_hit_flg = 0;
        F5_PTR_GET(p->morph, BirkinG1InitMorphWeights)->weight_a = 0;
        F5_PTR_GET(p->morph, BirkinG1InitMorphWeights)->weight_b = FX_ONE;
        actor->anim_cmd = G1_ANIM_IMPLANT_POSE;
        actor->attr_flags |= G1_ATTR_CUTSCENE_FLG;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_1X);
    }

    if ((actor->attr_flags & G1_ATTR_MODE_MASK) == 5) {
        p = &F5_PTR_GET(actor->parts, BirkinG1InitPart)[18];
        F5_PTR_SET(p->parent_mtx_ptr, void, F5_PTR_GET(actor->parts, BirkinG1InitPart)[0].world_mtx_raw);
        F5_PTR_SET(p->parent_part, struct BirkinG1InitPart, F5_PTR_GET(actor->parts, BirkinG1InitPart));
        p->flags = 1;
        F5_PTR_GET(p->morph, BirkinG1InitMorphWeights)->weight_a = FX_ONE;
        F5_PTR_GET(p->morph, BirkinG1InitMorphWeights)->weight_b = 0;
        morph_anim_eval_part_and_bones(actor, p);
        p->local_tx = 0;
        p->local_ty = 0;
        p->local_tz = 0;
        actor->state.b.b1 = 0;
        actor->flags |= G1_BE_FLG_EMBRYO_ONLY;
        F5_PTR_GET(actor->shadow_slot, BirkinG1ShadowSlot)->flags = 0;
        p = F5_PTR_GET(actor->parts, BirkinG1InitPart);
        i = G1_BODY_PART_COUNT;
        do {
            p->flags |= G1_PART_HIDE_FLG;
            p++;
        } while (--i);
    }

    if ((actor->attr_flags & G1_ATTR_MODE_MASK) == 4) {
        actor->state.b.b1 = G1_SUB_SCRIPT_WALK_B;
        actor->attr_flags &= G1_ATTR_HI_MASK;
    }
}

void birkin_g1_move(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    F5_FPTR_LOAD(&(&k_birkin_g1_move_mode_tbl)[actor->attr_flags & BIT_MASK_6], BirkinG1VoidFn)();
}

void birkin_g1_move_normal(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    F5_FPTR_LOAD(&(&k_birkin_g1_move_think_tbl)[actor->state.b.b1], BirkinG1ThinkFn)(actor);
    F5_FPTR_LOAD(&(&k_birkin_g1_move_exec_tbl)[actor->state.b.b1], BirkinG1ExecFn)(actor, anim_hdr, anim_data);
}

static __inline__ void barrier_cse(BirkinG1AltMoveActor *actor, s32 cond, s32 live) {
    s32 a = 0;
    s32 b = 0;
    if (cond != 0 && live != 0) a = 1;
    if (a != 0 && live != 0) b = 1;
    if (b != 0 && live != 0) actor->sub_routine = 1;
}

void birkin_g1_move_alt(BirkinG1AltMoveActor *actor, s32 anim_hdr, s32 anim_data) {
    ((BirkinG1AltThinkFn)((BirkinG1AltExecFn *)k_birkin_g1_retreat_yaw_room_a)[actor->sub_routine])(actor);
    barrier_cse(actor, 0, (s32)F5_PTR_ADDR(actor));
    ((BirkinG1AltExecFn *)k_birkin_g1_retreat_yaw_room_a)[actor->sub_routine](actor, anim_hdr, anim_data);
}

void birkin_g1_move_heart_pulse(BirkinG1Work *actor) {
    birkin_g1_pulse_organ_morph(actor, &F5_PTR_GET(actor->parts, BirkinG1Part)[18]);
}

void birkin_g1_idle_think(void *actor) {
    actor_calc_turn_step_xz(actor, ((BirkinG1IdleGameState *)g_game_state)->player_pos_x, ((BirkinG1IdleGameState *)g_game_state)->player_pos_z, ANGLE_90);
    actor_calc_turn_step_xz(actor, ((BirkinG1IdleGameState *)g_game_state)->player_pos_x, ((BirkinG1IdleGameState *)g_game_state)->player_pos_z, G1_CONE_IDLE_NEAR);
}

void birkin_g1_idle_exec(BirkinG1IdleActor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1IdlePart *p;
    s32 i;

    switch (actor->step) {
        case G1_IDLE_INIT:
            actor->anim_cmd = G1_ANIM_IDLE;
            actor->step = 1;
            actor->swing_hit_flg = 1;
            actor->swing_mode = 1;
            actor->room_flags &= G1_ROOM_FLG_CLEAR_BIT1;
        case G1_IDLE_PULSE:
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
            p = F5_PTR_GET(actor->parts, BirkinG1IdlePart);
            i = G1_BODY_PART_COUNT;
            do {
                i--;
                p->scale_x += actor->swing_hit_flg * G1_IDLE_PULSE_SCALE_STEP;
                p->scale_y += actor->swing_hit_flg * G1_IDLE_PULSE_SCALE_STEP;
                p->scale_z += actor->swing_hit_flg * G1_IDLE_PULSE_SCALE_STEP;
                p++;
            } while (i != 0);
            actor->scale_y_base += actor->swing_hit_flg * G1_IDLE_PULSE_Y_BASE_STEP;

            p = &F5_PTR_GET(actor->parts, BirkinG1IdlePart)[1];
            F5_PTR_GET(p->morph, BirkinG1IdleMorphWeights)->weight_a -= actor->swing_hit_flg * G1_MORPH_STEP_IDLE;
            morph_anim_eval_part_and_bones(actor, p);

            p = &F5_PTR_GET(actor->parts, BirkinG1IdlePart)[2];
            F5_PTR_GET(p->morph, BirkinG1IdleMorphWeights)->weight_a -= actor->swing_hit_flg * G1_MORPH_STEP_IDLE;
            morph_anim_eval_part_and_bones(actor, p);

            p = &F5_PTR_GET(actor->parts, BirkinG1IdlePart)[5];
            F5_PTR_GET(p->morph, BirkinG1IdleMorphWeights)->weight_a -= actor->swing_hit_flg * G1_MORPH_STEP_IDLE;
            morph_anim_eval_part_and_bones(actor, p);

            p = &F5_PTR_GET(actor->parts, BirkinG1IdlePart)[4];
            F5_PTR_GET(p->morph, BirkinG1IdleMorphWeights)->weight_a -= actor->swing_hit_flg * G1_MORPH_STEP_IDLE;
            F5_PTR_GET(p->morph, BirkinG1IdleMorphWeights)->weight_b += actor->swing_hit_flg * G1_MORPH_STEP_IDLE;
            if (F5_PTR_GET(p->morph, BirkinG1IdleMorphWeights)->weight_a < 0) {
                actor->swing_hit_flg *= -1;
            }
            if (F5_PTR_GET(p->morph, BirkinG1IdleMorphWeights)->weight_a > FX_ONE) {
                actor->swing_hit_flg *= -1;
            }
            morph_anim_eval_part_and_bones(actor, p);
            morph_anim_eval_bones_only(actor, p);

            p = &F5_PTR_GET(actor->parts, BirkinG1IdlePart)[1];
            F5_PTR_GET(p->morph, BirkinG1IdleMorphWeights)->weight_a -= actor->swing_hit_flg * G1_MORPH_STEP_IDLE;
            morph_anim_eval_part_and_bones(actor, p);
            break;
    }
}

void birkin_g1_walk_think(BirkinG1WalkThinkActor *actor) {
    s32 pad[14];
    u32 dist;
    s16 r1, r2;

    dist = actor->dist_to_player;
    actor_calc_turn_step_xz(actor, ((BirkinG1WalkThinkGameState *)g_game_state)->player_pos_x, ((BirkinG1WalkThinkGameState *)g_game_state)->player_pos_z, G1_CONE_WIDE);
    r1 = actor_calc_turn_step_xz(actor, ((BirkinG1WalkThinkGameState *)g_game_state)->player_pos_x, ((BirkinG1WalkThinkGameState *)g_game_state)->player_pos_z, G1_CONE_NARROW);
    r2 = actor_calc_turn_step_xz(actor, ((BirkinG1WalkThinkGameState *)g_game_state)->player_pos_x, ((BirkinG1WalkThinkGameState *)g_game_state)->player_pos_z, G1_CONE_MED);

    if (r2 == 0 && dist < G1_DIST_JAB_MAX_U) {
        actor->state_word = G1_RTN_OVERHEAD_SMASH;
        if (actor->attack_cooldown < G1_JAB_COOLDOWN_THRESH && (actor_rand_u8() & 1)) {
            actor->state_word = G1_RTN_PIPE_JAB;
        }
    }

    if (actor->attack_cooldown == 0 &&((BirkinG1WalkThinkGameState *)g_game_state)->player_invuln_flg == 0) {
        if (r2 == 0 && dist < G1_DIST_SWING_MAX_U && dist > G1_DIST_MELEE_NEAR_U) {
            actor->state_word = G1_RTN_PIPE_SWING;
            if ((actor->ai_flags & 1) && (actor_rand_u8() & 3)) {
                actor->state_word = G1_RTN_SMASH_START;
            }
            if (actor->ai_flags & G1_AI_FLG_PIPE_CLANG) {
                actor->state_word = G1_RTN_SMASH_START;
            }
        }
        if (r1 == 0 && dist < G1_DIST_SMASH_MAX_U && dist > G1_DIST_MELEE_NEAR_U && !(actor_rand_u8() & 3)) {
            actor->state_word = G1_RTN_SMASH_START;
        }
        if (r2 == 0 && dist < G1_DIST_MELEE_NEAR_U) {
            actor->state_word = G1_RTN_PIPE_JAB;
        }
    }

    if (((BirkinG1WalkThinkGameState *)g_game_state)->player_invuln_flg != 0 && dist < G1_DIST_SWING_MAX_U) {
        actor->state_word = G1_RTN_BACKSTEP;
    }
}

void birkin_g1_walk_exec(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    u8 step;

    step = actor->state.b.b2;
    switch (step) {
    case G1_WALK_INIT:
        actor->anim_cmd.w = G1_ANIM_WALK_NORM;
        if (actor->ai_flags & 1) {
            actor->anim_cmd.w = G1_ANIM_WALK_RAGE;
        }
        actor->state.b.b2 = 1U;
    case G1_WALK_LOOP:
        actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, G1_TURN_SPD_SLOW);
        if (actor_calc_turn_step_xz(actor, actor->nav_target_x, actor->nav_target_z, G1_CONE_MED) != 0) {
            actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, G1_TURN_SPD_MED);
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (actor->anim_cmd.b.b2 >= G1_WALK_ACCEL_FRAME_U) {
            actor->vel_x.s >>= 1;
        }
        if (geom2d_point_in_quad(&actor->pos_x, F5_PTR(void, ((BirkinG1WalkExecGameState *)g_game_state)->walk_quad_ptr)) == 0) {
            actor->vel_x.u += G1_WALK_VEL_ACCEL;
        }
        if ((skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF) != 0) && !(actor_rand_u8() & 3)) {
            sndmgr_queue_actor_sfx(7, actor);
        }
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void birkin_g1_pipe_swing_think(void) {
}

void birkin_g1_pipe_swing_exec(BirkinG1PipeSwingActor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1SwingVec3s sv0;
    BirkinG1SwingVec3s sv1;
    MATRIX mat;
    u8 lim[2] = { G1_SWING_LIM_NORM, G1_SWING_LIM_RAGE };
    BirkinG1PipeSwingTable tbl;

    tbl = k_birkin_g1_pipe_swing_tbl;
    switch (actor->state.b.b2) {
    case G1_SWING_INIT:
        {
            BirkinG1PipeSwingEntry *e = &tbl.e[actor->ai_flags & 1];
            s32 hi = e->start_frame << 16;
            s32 lo = (e->anim_blend << 8) + G1_ANIM_SWING_BASE;
            actor->anim_cmd.w = hi + lo;
        }
        if (actor->ai_flags & 1) {
            sndmgr_queue_actor_sfx(3, actor);
        }
        actor->state.b.b2 = 1;
        actor->swing_mode = 0;
        if (actor->state.b.b1 == 7) {
            s32 idx = (actor->ai_flags & 1) + 2;
            s32 hi = tbl.e[idx].start_frame << 16;
            s32 lo = (tbl.e[idx].anim_blend << 8) + G1_ANIM_SWING_RAGE_BASE;
            actor->swing_mode = 1;
            actor->ai_flags &= G1_AI_FLG_PIPE_CLANG_CLR;
            actor->anim_cmd.w = hi + lo;
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        actor->swing_hit_flg = 0;
        actor->sub_timer = 0;
    case G1_SWING_EXEC:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (actor->anim_cmd.b.b2 != 0) {
            actor->vel_x >>= 1;
            actor->vel_z >>= 1;
        }
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), tbl.e[actor->ai_flags & 1].anim_speed) != 0) {
            actor->state.w = G1_RTN_WALK;
            actor->attack_cooldown = (actor->sub_timer & BYTE_MASK) + G1_TIMER_COOLDOWN_BASE;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim_cmd.b.b1 >= 6 && actor->anim_cmd.b.b1 < lim[actor->swing_mode] && actor->swing_hit_flg == 0) {
            actor_turn_toward_xz(actor, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_z.w, G1_TURN_SPD_MED);
            if (actor->dist_to_player >= G1_DIST_SWING_ABORT_U || actor_calc_turn_step_xz(actor, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_z.w, G1_CONE_SWING_ABORT) != 0) {
                actor->state.w = G1_RTN_WALK;
                actor->attack_cooldown = G1_TIMER_COOLDOWN_SHORT;
                if (!(actor_rand_u8() & 3)) {
                    actor->state.w = G1_RTN_RAGE_ROAR;
                }
            }
        }
        if (actor->swing_mode == 0) {
            if (actor->anim_cmd.b.b1 == G1_SWING_FOLLOW_FRAME_A) {
                if (actor->swing_hit_flg == 0 || !(actor_rand_u8() & 3)) {
                    actor->anim_cmd.w = (tbl.e[actor->ai_flags & 1].anim_blend << 8) + G1_ANIM_SWING_FOLLOW_BASE;
                    actor->swing_hit_flg = 1;
                }
            }
        } else {
            if (actor->anim_cmd.b.b1 == G1_SWING_FOLLOW_FRAME_B && actor->swing_hit_flg == 0) {
                actor->anim_cmd.w = (tbl.e[actor->ai_flags & 1].anim_blend << 8) + G1_ANIM_SWING_FOLLOW_BASE;
                actor->swing_hit_flg = 1;
            }
        }
        if (*F5_PTR_GET(actor->anim_event_ptr, u32) & G1_ANIM_EVT_HIT_ACTIVE) {
            s32 hit;
            actor_turn_toward_xz(actor, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_z.w, G1_TURN_SPD_MED);
            if (actor->swing_hit_flg != 0) {
                if (actor_calc_turn_step_xz(actor, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_z.w, ANGLE_90) != 0) {
                    actor->rot_y += ANGLE_11_25;
                }
            }
            sv0.vx = G1_PIPE_MID_X;
            sv0.vy = G1_PIPE_OFS_Y;
            sv0.vz = 0;
            sv1.vx = G1_PIPE_SWING_TIP_X;
            sv1.vy = G1_PIPE_OFS_Y;
            sv1.vz = 0;
            birkin_g1_get_pipe_matrix((BirkinG1Work *)actor, &mat);
            hit = 0;
            if (actor_offset_within_xz_dist(&mat, &g_player_pos, G1_PIPE_SWING_HIT_RAD, &sv0) != 0 || actor_offset_within_xz_dist(&mat, &g_player_pos, G1_PIPE_SWING_HIT_RAD, &sv1) != 0) {
                hit = 1;
            }
            if (hit != 0) {
                if (((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_invuln_flg == 0) {
                    s32 ang = actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_x.h.lo, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_z.h.lo);
                    s16 dir = ang - ANGLE_90;
                    s32 diff = ((((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_rot_y - dir) + ANGLE_90) & ANGLE_MASK;
                    u8 back = (diff < ANGLE_180);
                    if (actor->swing_hit_flg != 0) {
                        back = (diff >= ANGLE_180);
                        dir = ang - ANGLE_270;
                    }
                    pl_apply_damage(G1_SWING_DAMAGE, 1);
                    if (actor->swing_mode == 0) {
                        g_player_state_word = ((back + 4) << 16) + RE2_RTN_DAMAGE_0;
                        if (back == 0) {
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_rot_y = dir + ANGLE_180;
                        }
                    } else {
                        g_player_state_word = ((back + 4) << 16) + RE2_RTN_DAMAGE_0;
                        if (back == 0 && actor->swing_hit_flg == 0) {
                            g_player_state_word = G1_PL_RTN_KNOCKBACK_SLIDE;
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_anim_id = 5;
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_anim_frame = 5;
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_anim_blend = 3;
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_vel_x = G1_HIT_KNOCKBACK_VEL;
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_vel_y = 0;
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_vel_z = 0;
                        } else if (actor->swing_hit_flg != 0) {
                            if (back == 0) {
                                ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_rot_y = dir + ANGLE_180;
                            }
                        }
                    }
                    F5_PTR_SET(((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_grabber_actor, BirkinG1PipeSwingActor, actor);
                    ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_invuln_flg |= G1_INVULN_FLG;
                    ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_grapple_anim_a = actor->grapple_anim_a;
                    ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_grapple_anim_b = actor->grapple_anim_b;
                    actor->swing_hit_flg = 1;
                    actor->ai_flags &= G1_AI_FLG_RAGE_CLR;
                    sndmgr_queue_actor_sfx(6, actor);
                    actor->sub_timer = G1_SWING_HIT_COOLDOWN_BONUS;
                    pad_rumble_add_small(2, 0);
                    pad_rumble_add_large(6, G1_RUMBLE_PIPE_HIT, 0);
                }
            }
            sv0.vx = G1_PIPE_SPARK_X;
            sv0.vy = G1_PIPE_OFS_Y;
            sv0.vz = 0;
            gte_apply_matrix_sv_asm(&mat, &sv0, &sv0);
            mat.t[0] += sv0.vx;
            mat.t[1] += G1_PIPE_WALL_CHECK_Y_OFS + sv0.vy;
            mat.t[2] += sv0.vz;
            sca_query_floor_ceil_y(mat.t, G1_PIPE_WALL_CHECK_RAD, G1_SCA_WALL_QUERY_MASK, 1);
            if (g_sca_query_hit_flags != 0) {
                MATRIX *pm = &F5_PTR_GET(actor->parts, BirkinG1PipePartBuf)->pipe_world_mtx;
                actor->state.w = G1_RTN_PIPE_CLANG;
                actor->attack_cooldown = G1_TIMER_COOLDOWN_BASE;
                sv0.vx = G1_PIPE_SPARK_X;
                sv0.vy = G1_PIPE_OFS_Y;
                sv0.vz = 0;
                *pm = mat;
                esp_spawn_basic(G1_ESP_PIPE_SPARK, actor->rot_y, pm, &sv0);
                sv0.vx -= (actor_rand_u8() & BIT_MASK_7) - G1_FX_RAND_CENTER_7F;
                esp_spawn_basic(G1_ESP_PIPE_SPARK, actor->rot_y, pm, &sv0);
                sv0.vy -= (actor_rand_u8() & BYTE_MASK) - G1_FX_RAND_CENTER_FF;
                esp_spawn_basic(G1_ESP_PIPE_SPARK, actor->rot_y, pm, &sv0);
                sv0.vz -= (actor_rand_u8() & BIT_MASK_7) - G1_FX_RAND_CENTER_7F;
                esp_spawn_basic(G1_ESP_PIPE_SPARK, actor->rot_y, pm, &sv0);
            }
        }
        break;
    }
}

void birkin_g1_pipe_jab_think(void) {
}

void birkin_g1_pipe_jab_exec(BirkinG1PipeJabActor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1JabVec3s pipe_mid_ofs;
    BirkinG1JabVec3s pipe_tip_ofs;

    switch (actor->state.b.b2) {
    case G1_JAB_INIT:
        actor->anim_cmd = G1_ANIM_JAB_A;
        if (actor->ai_flags & 1) {
            actor->anim_cmd = G1_ANIM_JAB_B;
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        actor->state.b.b2 = 1;
    case G1_JAB_EXEC:
        actor_turn_toward_xz(actor, ((BirkinG1PipeJabGameState *)g_game_state)->player_pos_x, ((BirkinG1PipeJabGameState *)g_game_state)->player_pos_z, 8);
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_1X) != 0) {
            actor->state.w = G1_RTN_WALK;
            actor->attack_cooldown = G1_TIMER_COOLDOWN_JAB;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (*F5_PTR_GET(actor->anim_event_ptr, s32) & G1_ANIM_EVT_HIT_ACTIVE) {
            s32 hit;
            void *m;
            actor_turn_toward_xz(actor, ((BirkinG1PipeJabGameState *)g_game_state)->player_pos_x, ((BirkinG1PipeJabGameState *)g_game_state)->player_pos_z, G1_TURN_SPD_SLOW);
            hit = 0;
            pipe_mid_ofs.vx = G1_PIPE_MID_X;
            pipe_mid_ofs.vy = G1_PIPE_OFS_Y;
            pipe_mid_ofs.vz = 0;
            pipe_tip_ofs.vx = G1_PIPE_JAB_TIP_X;
            pipe_tip_ofs.vy = G1_PIPE_OFS_Y;
            pipe_tip_ofs.vz = 0;
            m = &F5_PTR_GET(actor->parts, BirkinG1JabPart)[6].world_mtx_raw;
            if (actor_offset_within_xz_dist(m, &g_player_pos, G1_PIPE_JAB_HIT_RAD, &pipe_mid_ofs) != 0 ||
                actor_offset_within_xz_dist(m, &g_player_pos, G1_PIPE_JAB_HIT_RAD, &pipe_tip_ofs) != 0) {
                hit = 1;
            }
            if (hit != 0 &&((BirkinG1PipeJabGameState *)g_game_state)->player_invuln_flg == 0) {
                pl_apply_damage(G1_JAB_DAMAGE, 1);
                ((BirkinG1PipeJabGameState *)g_game_state)->player_anim_id = 5;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_anim_frame = 5;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_anim_blend = 3;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_vel_x = G1_HIT_KNOCKBACK_VEL;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_vel_y = 0;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_vel_z = 0;
                F5_PTR_SET(((BirkinG1PipeJabGameState *)g_game_state)->player_grabber_actor, BirkinG1PipeJabActor, actor);
                ((BirkinG1PipeJabGameState *)g_game_state)->player_room_flags |= G1_PL_ROOM_FLG_JAB_HIT;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_invuln_flg |= G1_INVULN_FLG;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_grapple_anim_a = actor->grapple_anim_a;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_grapple_anim_b = actor->grapple_anim_b;
                g_player_state_word = G1_PL_RTN_KNOCKBACK_SLIDE;
                actor->ai_flags &= ~1;
                sndmgr_queue_actor_sfx(6, actor);
                pad_rumble_add_small(2, 0);
                pad_rumble_add_large(6, G1_RUMBLE_PIPE_HIT, 0);
            }
        }
        break;
    }
}

void birkin_g1_overhead_smash_think(void) {
}

void birkin_g1_overhead_smash_exec(BirkinG1OverheadSmashActor *actor, s32 anim_hdr, s32 anim_data) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;

    switch (actor->state.b.b2) {
    case G1_SMASH_APPROACH_INIT:
        actor->anim_cmd.w = G1_ANIM_WALK_NORM;
        if (actor->ai_flags & 1) {
            actor->anim_cmd.w = G1_ANIM_WALK_RAGE;
        }
        actor->state.b.b2 = 1;
        actor->phase_timer = G1_TIMER_APPROACH_HOLD;
        actor->sub_timer = G1_TIMER_SMASH_APPROACH_MAX;
        actor->swing_hit_flg = 0;
    case G1_SMASH_APPROACH:
        {
            u32 dist;
            actor_turn_toward_xz(actor, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_x, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_z, G1_TURN_SPD_MED);
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 1);
            if (actor->anim_cmd.b.b2 >= G1_SMASH_ACCEL_FRAME) {
                actor->vel_x >>= 1;
            }
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_REV_HALF);
            dist = actor->dist_to_player;
            if (dist > G1_DIST_SMASH_APPROACH_FAR) {
                actor->vel_x >>= 1;
            }
            if (actor->phase_timer == 0 || --actor->phase_timer == 0) {
                if (dist > G1_DIST_SMASH_APPROACH_MIN) {
                    if (dist < G1_DIST_SMASH_APPROACH_MAX &&
                        actor_calc_turn_step_xz(actor, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_x, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_z, ANGLE_22_5) == 0) {
                        actor->state.b.b2 = 2;
                    }
                }
            }
            if (dist > G1_DIST_SMASH_APPROACH_MIN && dist < G1_DIST_SMASH_APPROACH_MAX &&
                actor_calc_turn_step_xz(actor, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_x, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_z, ANGLE_22_5) == 0) {
                actor->swing_hit_flg = 1;
            }
            if (--actor->sub_timer == -1) {
                if (actor->swing_hit_flg == 0) {
                    actor->state.w = G1_RTN_WALK;
                    if (!(actor_rand_u8() & 1)) {
                        actor->state.w = G1_RTN_RAGE_ROAR;
                    }
                } else {
                    actor->state.b.b2 = 2;
                }
                actor->attack_cooldown = G1_TIMER_COOLDOWN_SHORT;
            }
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    case G1_SMASH_STRIKE_INIT:
        actor->anim_cmd.w = G1_ANIM_SMASH;
        if (actor->ai_flags & 1) {
            actor->anim_cmd.b.b1 = G1_SMASH_RAGE_START_FRAME;
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        actor->state.b.b2 = 3;
        actor->swing_hit_flg = 0;
    case G1_SMASH_STRIKE:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_1X) != 0) {
            actor->state.b.b2 = 4;
            if (actor->swing_hit_flg == 0) {
                actor->state.w = G1_RTN_WALK;
                actor->attack_cooldown = G1_TIMER_COOLDOWN_SHORT;
                if (!(actor_rand_u8() & 1)) {
                    actor->state.w = G1_RTN_RAGE_ROAR;
                }
            }
        }
        actor_apply_local_vel_xz(actor, 0);
        if (*F5_PTR_GET(actor->anim_event_ptr, u32) & G1_ANIM_EVT_HIT_ACTIVE) {
            s32 hit;
            birkin_g1_get_pipe_matrix((BirkinG1Work *)actor, &mtx);
            if (*F5_PTR_GET(actor->anim_event_ptr, u32) & G1_ANIM_EVT_WALL_CHECK) {
                sca_query_floor_ceil_y(mtx.t, G1_SMASH_WALL_CHECK_RAD, G1_SCA_WALL_QUERY_MASK, 1);
                if (g_sca_query_hit_flags != 0) {
                    BirkinG1SmashPart *p = &F5_PTR_GET(actor->parts, BirkinG1SmashPart)[6];
                    actor->state.w = G1_RTN_PIPE_CLANG;
                    actor->attack_cooldown = G1_TIMER_COOLDOWN_BASE;
                    sv1.vx = G1_SMASH_SPARK_X;
                    sv1.vy = G1_PIPE_OFS_Y;
                    sv1.vz = 0;
                    p->mtx = mtx;
                    esp_spawn_basic(G1_ESP_PIPE_SPARK, actor->rot_y, &p->mtx, &sv1);
                    sv1.vx -= (actor_rand_u8() & BIT_MASK_7) - G1_FX_RAND_CENTER_7F;
                    esp_spawn_basic(G1_ESP_PIPE_SPARK, actor->rot_y, &p->mtx, &sv1);
                    sv1.vy -= (actor_rand_u8() & BYTE_MASK) - G1_FX_RAND_CENTER_FF;
                    esp_spawn_basic(G1_ESP_PIPE_SPARK, actor->rot_y, &p->mtx, &sv1);
                    sv1.vz -= (actor_rand_u8() & BIT_MASK_7) - G1_FX_RAND_CENTER_7F;
                    esp_spawn_basic(G1_ESP_PIPE_SPARK, actor->rot_y, &p->mtx, &sv1);
                    return;
                }
            }
            hit = 0;
            sv1.vx = G1_SMASH_HIT_OFS_A_X;
            sv1.vy = G1_PIPE_OFS_Y;
            sv1.vz = 0;
            sv2.vx = G1_SMASH_HIT_OFS_B_X;
            sv2.vy = G1_PIPE_OFS_Y;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, G1_SMASH_HIT_RAD, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mtx, &g_player_pos, G1_SMASH_HIT_RAD, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 &&((BirkinG1OverheadSmashGameState *)g_game_state)->player_hp_state >= 0) {
                pl_apply_damage(G1_SMASH_KILL_DAMAGE, 0);
                F5_PTR_SET(((BirkinG1OverheadSmashGameState *)g_game_state)->player_grabber_actor, BirkinG1OverheadSmashActor, actor);
                ((BirkinG1OverheadSmashGameState *)g_game_state)->difficulty_flg |= G1_GAME_SMASH_KILL_FLG;
                ((BirkinG1OverheadSmashGameState *)g_game_state)->player_invuln_flg |= G1_INVULN_FLG;
                ((BirkinG1OverheadSmashGameState *)g_game_state)->player_grapple_anim_a = actor->grapple_anim_a;
                g_player_state_word = G1_PL_RTN_SMASH_DEATH;
                ((BirkinG1OverheadSmashGameState *)g_game_state)->player_grapple_anim_b = actor->grapple_anim_b;
                actor->swing_hit_flg = 1;
                actor->ai_flags &= ~1;
                sndmgr_queue_actor_sfx(1, actor);
            }
        }
        return;
    case G1_SMASH_KILL_STEP_INIT:
        actor->anim_cmd.w = G1_ANIM_WALK_NORM;
        actor->state.b.b2 = 5;
        actor->phase_timer = G1_TIMER_APPROACH_HOLD;
    case G1_SMASH_KILL_STEP:
        actor_turn_toward_xz(actor, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_x, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_z, G1_TURN_SPD_MED);
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 1);
        if (actor->anim_cmd.b.b2 >= G1_SMASH_ACCEL_FRAME) {
            actor->vel_x >>= 1;
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_REV_HALF);
        if (--actor->phase_timer == -1) {
            actor->state.b.b2 = 6;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_SMASH_KILL_STRIKE_INIT:
        actor->anim_cmd.w = G1_ANIM_SMASH;
        actor->state.b.b2 = 7;
        actor->swing_hit_flg = 0;
    case G1_SMASH_KILL_STRIKE:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_1X) != 0) {
            actor->state.b.b2 = 8;
        }
        if ((*F5_PTR_GET(actor->anim_event_ptr, u32) & G1_ANIM_EVT_KILL_BLOOD) && actor->swing_hit_flg == 0) {
            sndmgr_queue_actor_sfx(1, actor);
            actor->swing_hit_flg = 1;
            esp_spawn_basic(G1_ESP_SMASH_BLOOD, actor->rot_y, &F5_PTR_GET(((BirkinG1OverheadSmashGameState *)g_game_state)->player_parts, BirkinG1SmashPart)[0].mtx, NULL);
            esp_spawn_basic(G1_ESP_SMASH_BLOOD, actor->rot_y, &F5_PTR_GET(((BirkinG1OverheadSmashGameState *)g_game_state)->player_parts, BirkinG1SmashPart)[8].mtx, NULL);
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_SMASH_KILL_ROAR_INIT:
        actor->state.b.b2 = 9;
        actor->anim_cmd.w = G1_ANIM_MUTATE_ROAR;
    case G1_SMASH_KILL_ROAR:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        actor->anim_cmd.b.b2 = G1_ROAR_START_FRAME;
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_SMASH_KILL_WALK_INIT:
        actor->anim_cmd.w = G1_ANIM_WALK_NORM;
        actor->state.b.b2 = G1_SMASH_KILL_WALK;
    case G1_SMASH_KILL_WALK:
        actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, -G1_TURN_SPD_MED);
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void birkin_g1_backstep_think(BirkinG1BackstepThinkActor *actor) {
    s32 pad[14];
    u32 dist = actor->dist_to_player;

    actor_calc_turn_step_xz(actor, ((BirkinG1BackstepThinkGameState *)g_game_state)->player_pos_x, ((BirkinG1BackstepThinkGameState *)g_game_state)->player_pos_z, G1_CONE_WIDE);
    actor_calc_turn_step_xz(actor, ((BirkinG1BackstepThinkGameState *)g_game_state)->player_pos_x, ((BirkinG1BackstepThinkGameState *)g_game_state)->player_pos_z, G1_CONE_MED);
    if ((s16)actor_calc_turn_step_xz(actor, ((BirkinG1BackstepThinkGameState *)g_game_state)->player_pos_x, ((BirkinG1BackstepThinkGameState *)g_game_state)->player_pos_z, ANGLE_90) == 0) {
        if (dist >= G1_DIST_BACKSTEP_END_U) {
            actor->state_word = G1_RTN_WALK;
        }
    }
}

void birkin_g1_backstep_exec(BirkinG1BackstepExecActor *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->state.b.b2) {
    case G1_BACKSTEP_INIT:
        actor->anim_cmd.w = G1_ANIM_WALK_NORM;
        if (actor->ai_flags & 1) {
            actor->anim_cmd.w = G1_ANIM_WALK_RAGE;
        }
        actor->state.b.b2 = 1;
        actor->phase_timer = G1_TIMER_APPROACH_HOLD;
    case G1_BACKSTEP_MOVE:
        actor_turn_toward_xz(actor, ((BirkinG1BackstepExecGameState *)g_game_state)->player_pos_x, ((BirkinG1BackstepExecGameState *)g_game_state)->player_pos_z, G1_TURN_SPD_MED);
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 1);
        if (actor->anim_cmd.b.b2 >= G1_SMASH_ACCEL_FRAME) {
            actor->vel_x >>= 1;
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_REV_HALF);
        actor_apply_local_vel_xz(actor, 0);
        if (--actor->phase_timer == -1) {
            actor->state.w = G1_RTN_WALK;
        }
        break;
    }
}

void birkin_g1_pipe_clang_think(void) {
}

void birkin_g1_pipe_clang_exec(BirkinG1PipeClangActor *actor, s32 anim_hdr, s32 anim_data) {
    s32 ok;

    switch (actor->state.b.b2) {
    case G1_CLANG_INIT:
        actor->anim_cmd = G1_ANIM_CLANG_RECOIL;
        actor->state.b.b2 = 1;
        actor->ai_flags |= G1_AI_FLG_PIPE_CLANG;
    case G1_CLANG_RECOIL:
        actor_turn_toward_xz(actor, ((BirkinG1PipeClangGameState *)g_game_state)->player_pos_x, ((BirkinG1PipeClangGameState *)g_game_state)->player_pos_z, G1_TURN_SPD_SLOW);
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_4X) != 0) {
            actor->state.w = G1_RTN_WALK;
            actor->attack_cooldown = G1_TIMER_COOLDOWN_CLANG;
            if (!(actor_rand_u8() & 1)) {
                actor->state.w = G1_RTN_RAGE_ROAR;
            }
            ok = 0;
            if (!(actor_rand_u8() & 1) &&((BirkinG1PipeClangGameState *)g_game_state)->player_invuln_flg == 0) {
                ok = actor_calc_turn_step_xz(actor, ((BirkinG1PipeClangGameState *)g_game_state)->player_pos_x, ((BirkinG1PipeClangGameState *)g_game_state)->player_pos_z, ANGLE_22_5) == 0;
            }
            if (ok != 0) {
                actor->state.w = G1_RTN_BACKSTEP_ALT;
            }
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void birkin_g1_rage_roar_think(void) {
}

void birkin_g1_rage_roar_exec(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    u8 step;

    step = actor->state.b.b2;
    switch (step) {
    case G1_ROAR_INIT:
        actor->anim_cmd.w = G1_ANIM_ROAR_RAGE;
        actor->state.b.b2 = 1U;
        actor_turn_toward_xz(actor, ((BirkinG1IdleGameState *)g_game_state)->player_pos_x, ((BirkinG1IdleGameState *)g_game_state)->player_pos_z, G1_TURN_SPD_FAST);
        actor->ai_flags |= 1;
    case G1_ROAR_PLAY:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_2X) != 0) {
            actor->state.w = G1_RTN_WALK;
            actor->attack_cooldown = G1_TIMER_COOLDOWN_SHORT;
            actor->ai_flags |= 1;
        }
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void birkin_g1_retreat_jump_think(void) {
}

void birkin_g1_retreat_jump_exec(BirkinG1Actor *actor, s32 anim_hdr, s32 anim_data) {
    s32 i;

    switch (actor->state.b.step) {
    case G1_RETREAT_FIND_TARGET:
        actor->anim_word = G1_ANIM_RETREAT_WALK;
        actor->state.b.step = 1;
        if (((BirkinG1RetreatGameState *)g_game_state)->room_no != 3) {
            u32 best;
            i = 2;
            best = S32_MAX_VAL;
            do {
                s32 dx;
                s32 dz;
                u32 d;
                i--;
                dx = actor->pos_x.w - k_birkin_g1_retreat_pts_room_a[i | (((u32)i << 1) & 1U)].x;
                dz = actor->pos_z.w - k_birkin_g1_retreat_pts_room_a[i | (((u32)i << 1) & 1U)].z;
                d = gte_sqrt_u32(dx * dx + dz * dz);
                if (d < best) {
                    best = d;
                    actor->retreat_pt_idx = i;
                }
            } while (i != 0);
        } else {
            u32 best;
            i = 5;
            best = S32_MAX_VAL;
            do {
                s32 dx;
                s32 dz;
                u32 d;
                i--;
                dx = actor->pos_x.w - k_birkin_g1_retreat_pts_room_b[i | (((u32)i << 1) & 1U)].x;
                dz = actor->pos_z.w - k_birkin_g1_retreat_pts_room_b[i | (((u32)i << 1) & 1U)].z;
                d = gte_sqrt_u32(dx * dx + dz * dz);
                if (d < best) {
                    best = d;
                    actor->retreat_pt_idx = i;
                }
            } while (i != 0);
        }
        actor->ai_flags |= 8;
    case G1_RETREAT_WALK:
        if (((BirkinG1RetreatGameState *)g_game_state)->room_no != 3) {
            i = 2;
            do {
                if (actor_point_in_xz_rect(&actor->pos_x, &k_birkin_g1_retreat_zones_room_a[i]) != 0) {
                    actor->state.b.step = 2;
                    actor->target_yaw.u = k_birkin_g1_retreat_yaw_room_a[i - 1];
                }
            } while (--i != 0);
        } else {
            i = 5;
            do {
                if (actor_point_in_xz_rect(&actor->pos_x, &k_birkin_g1_retreat_zones_room_b[i]) != 0) {
                    actor->state.b.step = 2;
                    actor->target_yaw.u = k_birkin_g1_retreat_yaw_room_b[i - 1];
                }
            } while (--i != 0);
        }
        actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, G1_TURN_SPD_SLOW);
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
        actor_apply_local_vel_xz(actor, 0);
        actor->hp = 0;
        break;
    case G1_RETREAT_ALIGN_LEDGE:
        actor_turn_toward_yaw(actor, actor->target_yaw.s, G1_TURN_SPD_MED);
        if (((BirkinG1RetreatGameState *)g_game_state)->room_no == 3) {
            if (actor_calc_turn_step_yaw(actor, actor->target_yaw.s, G1_TURN_SPD_SLOW) == 0 && (actor->col_flags & 1)) {
                actor->state.b.step = 3;
                actor->flags |= 8;
            }
        } else {
            if (actor_calc_turn_step_yaw(actor, actor->target_yaw.s, G1_TURN_SPD_SLOW) == 0 && (actor->col_flags & 1) && actor->pos_x.w >= -G1_RETREAT_MIN_POS_X) {
                actor->state.b.step = 3;
                actor->flags |= 8;
            }
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
        actor_apply_local_vel_xz(actor, 0);
        actor->hp = 0;
        break;
    case G1_RETREAT_JUMP_INIT:
        actor->anim_word = G1_ANIM_RETREAT_JUMP;
        actor->state.b.step = 4;
        actor->hp = -1;
    case G1_RETREAT_JUMP:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF) != 0) {
            actor->state.b.step = 5;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_RETREAT_DONE:
        break;
    }
}

void birkin_g1_mutate_intro_think(void) {
}

void birkin_g1_mutate_intro_exec(BirkinG1MutateIntroActor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1MutateVec3s sv;
    s32 i;
    BirkinG1MutatePart *p;

    if (actor->state.b.b2 < 4) {
        p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[1];
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a = FX_ONE - (k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5);
        morph_anim_eval_part_and_bones(actor, p);
        p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[2];
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a = FX_ONE - (k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5);
        morph_anim_eval_part_and_bones(actor, p);
    }

    switch (actor->state.b.b2) {
    case G1_MUTATE_WAIT:
        actor->anim_cmd.w = G1_ANIM_RETREAT_WALK;
        actor->phase_timer = G1_TIMER_MUTATE_WAIT;
        actor->room_flags |= 2;
        if (actor->script_flags & 1) {
            actor->state.b.b2 = 1;
        }
        break;
    case G1_MUTATE_WALK_IN:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
        actor_apply_local_vel_xz(actor, 0);
        if (--actor->phase_timer == -1) {
            actor->state.b.b2 = 2;
            actor->phase_timer = G1_TIMER_MUTATE_GRAB;
            actor->sub_timer = 5;
            actor->anim_cmd.w = G1_ANIM_MUTATE_PIPE_GRAB;
            actor->swing_hit_flg = 0;
            actor->swing_mode = 1;
        }
        break;
    case G1_MUTATE_GRAB_PIPE:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF) != 0) {
            actor->state.b.b2 = 3;
            actor->phase_timer = G1_TIMER_MUTATE_PHASE;
            actor->sub_timer = 5;
            actor->anim_cmd.w = G1_ANIM_MUTATE_TRANSFORM;
            actor->swing_mode = 1;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim_cmd.b.b1 == G1_MUTATE_CONVULSE_FRAME) {
            BirkinG1MutatePart *p2;
            s32 t;
            p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[16];
            p2 = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[6];
            t = p->mesh_ptr_0; p->mesh_ptr_0 = p2->mesh_ptr_0; p2->mesh_ptr_0 = t;
            t = p->mesh_ptr_1; p->mesh_ptr_1 = p2->mesh_ptr_1; p2->mesh_ptr_1 = t;
            t = p->mesh_ptr_2; p->mesh_ptr_2 = p2->mesh_ptr_2; p2->mesh_ptr_2 = t;
            t = p->mesh_ptr_3; p->mesh_ptr_3 = p2->mesh_ptr_3; p2->mesh_ptr_3 = t;
            t = p->vtx_cnt; p->vtx_cnt = p2->vtx_cnt; p2->vtx_cnt = t;
            t = p->nrm_cnt; p->nrm_cnt = p2->nrm_cnt; p2->nrm_cnt = t;
            t = p->prim_ptr_b; p->prim_ptr_b = p2->prim_ptr_b; p2->prim_ptr_b = t;
            t = p->prim_ptr_a; p->prim_ptr_a = p2->prim_ptr_a; p2->prim_ptr_a = t;
        }
        break;
    case G1_MUTATE_CONVULSE:
        if (--actor->phase_timer == -1) {
            actor->state.b.b2 = 4;
            actor->face_anim_timer = 0;
            actor->face_anim_idx = 0;
            actor->face_anim_pose = 0;
        }
        if (actor->phase_timer < G1_TIMER_MUTATE_SCALE) {
            p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[2];
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a += actor->sub_timer * (s32)actor->swing_mode;
            actor->sub_timer += 5;
            actor->swing_mode *= -1;
            morph_anim_eval_part_and_bones(actor, p);
        }
        break;
    case G1_MUTATE_TRANSFORM:
        actor->scale_y_base = FX_ONE;
        p = F5_PTR_GET(actor->parts, BirkinG1MutatePart);
        for (i = G1_BODY_PART_COUNT; i != 0; i--) {
            p->scale_x += G1_MUTATE_SCALE_STEP;
            p->scale_y += G1_MUTATE_SCALE_Y_STEP;
            p->scale_z += G1_MUTATE_SCALE_STEP;
            if (p->scale_z >= G1_MORPH_MAX_EXCL) {
                p->flags &= ~G1_PART_SCALE_ENABLE_FLG;
            }
            p++;
        }
        if (actor->anim_cmd.b.b1 == G1_MUTATE_BLOOD_BURST_FRAME) {
            void *m = F5_PTR_GET(actor->parts, BirkinG1MutatePart)[2].world_mtx_raw;
            sv.vx = G1_FX_MUTATE_OFS_X;
            sv.vy = 0;
            sv.vz = -G1_FX_MUTATE_OFS_Z;
            esp_spawn_basic(G1_ESP_MUTATE_A, actor->rot_y, m, &sv);
            sv.vy = -G1_FX_MUTATE_OFS_Y_A;
            esp_spawn_basic(G1_ESP_MUTATE_B, actor->rot_y, m, &sv);
            sv.vy = -G1_FX_MUTATE_OFS_Y_B;
            esp_spawn_basic(G1_ESP_MUTATE_C, actor->rot_y, m, &sv);
            sv.vy = -G1_FX_MUTATE_OFS_Y_C;
            esp_spawn_basic(G1_ESP_MUTATE_D, actor->rot_y, m, &sv);
            sv.vy = G1_FX_MUTATE_OFS_Y_A;
            esp_spawn_basic(G1_ESP_MUTATE_E, actor->rot_y, m, &sv);
        }
        if (actor->anim_cmd.b.b1 >= G1_MUTATE_MORPH_FRAME) {
            p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[1];
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a -= G1_MORPH_STEP_MUTATE_FAST;
            if (F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a < 0) {
                F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a = 0;
            }
            morph_anim_eval_part_and_bones(actor, p);
            p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[2];
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a -= G1_MORPH_STEP_MUTATE_FAST;
            if (F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a < 0) {
                F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a = 0;
            }
            morph_anim_eval_part_and_bones(actor, p);
            p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[4];
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a -= G1_MORPH_STEP_MUTATE_FAST;
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b += G1_MORPH_STEP_MUTATE_FAST;
            if (F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a < 0) {
                F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a = 0;
                F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b = FX_ONE;
            }
            morph_anim_eval_part_and_bones(actor, p);
        }
        p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[2];
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a += actor->sub_timer * (s32)actor->swing_mode;
        actor->swing_mode *= -1;
        morph_anim_eval_part_and_bones(actor, p);
        p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[5];
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a -= G1_MORPH_STEP_MUTATE_SLOW;
        if (F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a < 0) {
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a = 0;
        }
        morph_anim_eval_part_and_bones(actor, p);
        morph_anim_eval_bones_only(actor, p);
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF) != 0) {
            actor->state.b.b2 = 5;
            actor->anim_cmd.w = G1_ANIM_MUTATE_ROAR;
            actor->phase_timer = G1_TIMER_MUTATE_PHASE;
            actor->swing_hit_flg = G1_MUTATE_EYE_OPEN_INIT_RATE;
            actor->pulse_phase = 0;
            actor->room_flags &= G1_ROOM_FLG_CLEAR_BIT1;
        }
        actor_apply_local_vel_xz(actor, 0);
        birkin_g1_step_face_anim((BirkinG1Work *)actor, &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[3], (BirkinG1FaceAnimKey *)&k_birkin_g1_face_anim_mutate);
        break;
    case G1_MUTATE_EYE_OPEN:
        if (--actor->phase_timer == -1) {
            actor->state.b.b2 = 6;
            g_birkin_g1_eye_uv_target_x = 0;
            g_birkin_g1_eye_uv_target_y = 0;
            actor->face_anim_timer = 0;
            actor->face_anim_idx = 0;
            actor->face_anim_pose = 0;
            actor->ai_flags |= G1_AI_FLG_SKIP_COL;
        }
        p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[1];
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a = -(s32)k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5;
        morph_anim_eval_part_and_bones(actor, p);
        p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[2];
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a = -(s32)k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5;
        morph_anim_eval_part_and_bones(actor, p);
        if (actor->sub_timer > 0) {
            p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[2];
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a += actor->sub_timer * (s32)actor->swing_mode;
            actor->sub_timer -= G1_MUTATE_CONVULSE_DECAY;
            actor->swing_mode *= -1;
            morph_anim_eval_part_and_bones(actor, p);
        }
        if (actor->phase_timer < G1_TIMER_MUTATE_EYE) {
            p = &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[4];
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b -= actor->swing_hit_flg * G1_EYELID_MORPH_ACCEL_STEP;
            actor->swing_hit_flg++;
            if (F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b < 0) {
                F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b = 0;
            }
            morph_anim_eval_part_and_bones(actor, p);
        }
        if (actor->phase_timer == G1_TIMER_MUTATE_SCALE) {
            g_birkin_g1_eye_uv_target_x = -G1_EYE_UV_TARGET_SIDE_X;
            g_birkin_g1_eye_uv_target_y = G1_EYE_UV_TARGET_VERT_Y;
        }
        if (actor->phase_timer == G1_TIMER_MUTATE_EYE_LOOK_DOWN) {
            g_birkin_g1_eye_uv_target_x = -G1_EYE_UV_TARGET_SIDE_X;
            g_birkin_g1_eye_uv_target_y = -G1_EYE_UV_TARGET_VERT_Y;
        }
        break;
    case G1_MUTATE_ROAR_A:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        actor->anim_cmd.b.b2 = G1_ROAR_START_FRAME;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
        if (actor->anim_cmd.b.b1 == G1_MUTATE_ROAR_SWITCH_FRAME) {
            actor->state.b.b2 = 7;
            actor->anim_cmd.w = G1_ANIM_MUTATE_ROAR;
            actor->face_anim_timer = 0;
            actor->face_anim_idx = 0;
        }
        actor_apply_local_vel_xz(actor, 0);
        morph_anim_eval_bones_only(actor, &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[5]);
        birkin_g1_step_face_anim((BirkinG1Work *)actor, &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[3], (BirkinG1FaceAnimKey *)&k_birkin_g1_face_anim_roar);
        break;
    case G1_MUTATE_ROAR_B:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF) != 0) {
            actor->state.w = G1_RTN_WALK;
            actor->attr_flags &= G1_ATTR_CUTSCENE_CLR;
            actor->ai_flags &= G1_AI_FLG_SKIP_COL_CLR;
        }
        actor_apply_local_vel_xz(actor, 0);
        morph_anim_eval_bones_only(actor, &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[5]);
        birkin_g1_step_face_anim((BirkinG1Work *)actor, &F5_PTR_GET(actor->parts, BirkinG1MutatePart)[3], (BirkinG1FaceAnimKey *)&k_birkin_g1_face_anim_roar);
        break;
    }
}

void birkin_g1_implant_scene_think(void) {
}

void birkin_g1_implant_scene_exec(BirkinG1ImplantSceneActor *actor, s32 anim_hdr, s32 anim_data) {
    s32 i;
    BirkinG1ImplantPart *p;
    s32 floor_y;

    switch (actor->step) {
    case G1_IMPLANT_INIT:
        actor->anim_cmd = G1_ANIM_IMPLANT_POSE;
        actor->swing_mode = G1_TIMER_IMPLANT_EXTEND;
        actor->step = 1;
        actor->flinch_decay_timer = 0;
        actor->flinch_accum = 0;
        p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[18];
        p->organ_weight = 0;
        p->organ_timer = 0;
        p = F5_PTR_GET(actor->parts, BirkinG1ImplantPart);
        for (i = G1_BODY_PART_COUNT; i != 0; i--) {
            p->flags |= G1_PART_HIDE_FLG;
            p++;
        }
        F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[4].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[5].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[6].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[10].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[11].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[12].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[13].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[14].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[15].flags &= ~G1_PART_HIDE_FLG;
        p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[4];
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a = 0;
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b = FX_ONE;
        morph_anim_eval_part_and_bones(actor, p);
    case G1_IMPLANT_WAIT:
        actor->vel_z = 0;
        actor->vel_x = actor->swing_mode >> 2;
        if (actor->script_flags & 1) {
            actor->step = 2;
            actor->swing_hit_flg = 1;
        }
        break;
    case G1_IMPLANT_EXTEND:
        actor->step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_1X);
        p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[17];
        p->scale_z += G1_MORPH_STEP_IMPLANT_EXT;
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a = FX_ONE - (actor->swing_hit_flg * FX_ONE);
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b = actor->swing_hit_flg * FX_ONE;
        morph_anim_eval_part_and_bones(actor, p);
        actor->swing_hit_flg = (actor->swing_hit_flg + 1) & 1;
        break;
    case G1_IMPLANT_PULSE_INIT:
        actor->phase_timer = G1_TIMER_IMPLANT_HOLD;
        actor->step = 4;
        actor->sub_timer = G1_TIMER_IMPLANT_SUB;
        actor->swing_mode = 6;
        actor->phase_timer = 0;
    case G1_IMPLANT_PULSE:
        p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[17];
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a -= actor->sub_timer;
        morph_anim_eval_part_and_bones(actor, p);
        if (--actor->swing_mode == -1) {
            actor->swing_mode = 6;
            actor->sub_timer *= -1;
        }
        if (--actor->phase_timer == -1) {
            actor->step = 5;
            actor->phase_timer = 0;
        }
        break;
    case G1_IMPLANT_INJECT:
        p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[17];
        if (actor->phase_timer >= G1_TIMER_IMPLANT_PULSE_MID) {
            p->scale_z += G1_MORPH_STEP_IMPLANT_PULSE;
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a -= G1_MORPH_STEP_IMPLANT_FAST;
            morph_anim_eval_part_and_bones(actor, p);
        } else {
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a += G1_MORPH_STEP_IMPLANT_MED;
            morph_anim_eval_part_and_bones(actor, p);
            p->scale_z -= G1_MORPH_STEP_IMPLANT_PULSE;
        }
        if (--actor->phase_timer == -1) {
            actor->step = 6;
            actor->phase_timer = G1_TIMER_IMPLANT_NEXT;
            actor->sub_timer = 0;
            actor->flinch_decay_timer = 1;
            actor->flinch_accum = 0;
            p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[18];
            p->organ_weight = 0;
            p->organ_timer = 0;
        }
        break;
    case G1_IMPLANT_DETACH:
        {
            BirkinG1ImplantPart *base = F5_PTR_GET(actor->parts, BirkinG1ImplantPart);
            s16 tmp;
            p = &base[17];
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b += G1_MORPH_STEP_IMPLANT_MED;
            morph_anim_eval_part_and_bones(actor, p);
            p->rot.vx += actor->sub_timer;
            tmp = actor->sub_timer;
            actor->sub_timer = tmp + 3;
            if (actor->phase_timer < 5) {
                actor->sub_timer = tmp - 3;
            }
            gte_rot_matrix_yxz(&base[17].rot, &base[17].local_mtx);
        }
        if (--actor->phase_timer == -1) {
            p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[17];
            p->flags |= G1_PART_EMBRYO_ATTACH_FLG;
            p->rot.vx = G1_EMBRYO_DROP_ROT_X;
            p->rot.vy = 0;
            p->rot.vz = ANGLE_90;
            gte_rot_matrix_yxz(&p->rot, &p->local_mtx);
            gte_mul_matrix_asm(&p->world_mtx, &p->local_mtx);
            p->world_mtx.t[0] = -G1_EMBRYO_DROP_X_A;
            p->world_mtx.t[2] = -G1_EMBRYO_DROP_Z_A;
            actor->swing_hit_flg = 1;
            if (F5_PTR_GET(((BirkinG1ImplantGameState *)g_game_state)->game_block.host_actor, BirkinG1ImplantSceneActor)->actor_id == G1_HOST_ACTOR_ID_ALT) {
                p->world_mtx.t[0] = -G1_EMBRYO_DROP_X_B;
                p->world_mtx.t[2] = -G1_EMBRYO_DROP_Z_B;
                actor->swing_hit_flg = 0;
            }
            actor->step = 7;
            actor->phase_timer = G1_TIMER_IMPLANT_NEXT;
            actor->swing_mode = 3;
            actor->anim_cmd = G1_ANIM_IDLE;
            if (actor->swing_hit_flg != 0) {
                p->world_mtx.t[1] -= G1_EMBRYO_DROP_Y_OFS;
            }
        }
        break;
    case G1_IMPLANT_DROP_BOUNCE:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
        p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[17];
        p->rot.vx = actor->sub_timer;
        p->rot.vy = 0;
        p->rot.vz = 0;
        actor->sub_timer -= 2;
        gte_rot_matrix_yxz(&p->rot, &p->local_mtx);
        gte_mtx_mul_inplace(&p->local_mtx, &p->world_mtx);
        floor_y = 0;
        p->world_mtx.t[1] += actor->phase_timer;
        actor->phase_timer += 9;
        if (actor->swing_hit_flg != 0) {
            floor_y = G1_EMBRYO_FLOOR_Y;
        }
        {
            s32 lim = (s32)((u32)floor_y | (((u32)floor_y << 1) & 1U));
            if (lim < p->world_mtx.t[1]) {
                p->world_mtx.t[1] = lim;
            actor->phase_timer = -(actor->phase_timer >> 3);
            if (--actor->swing_mode == -1) {
                actor->step = 8;
                actor->phase_timer = 8;
                actor->anim_cmd = G1_ANIM_WALK_NORM;
                actor->swing_hit_flg = 0;
                actor->swing_mode = 0;
            }
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b -= G1_MORPH_STEP_IMPLANT_MED;
        }
        }
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b -= G1_MORPH_STEP_IMPLANT_MED;
        morph_anim_eval_part_and_bones(actor, p);
        actor->vel_x = -G1_PL_SLIDE_VEL_STOP_DEC;
        actor->vel_z = 0;
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_IMPLANT_WRITHE_UP:
        p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[17];
        if (--actor->phase_timer == -1) {
            actor->step = 9;
            actor->phase_timer = 8;
        }
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b += G1_MORPH_STEP_IMPLANT_SLOW;
        morph_anim_eval_part_and_bones(actor, p);
        if (actor->script_flags & 2) {
            p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[4];
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b -= actor->swing_hit_flg * G1_EYELID_MORPH_ACCEL_STEP;
            if (actor->swing_hit_flg < G1_TIMER_IMPLANT_SWING_MAX) {
                actor->swing_hit_flg++;
            }
            if (F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b < 0) {
                F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b = 0;
            }
            morph_anim_eval_part_and_bones(actor, p);
        }
        if (actor->script_flags & 4) {
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    case G1_IMPLANT_WRITHE_DOWN:
        p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[17];
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b -= G1_MORPH_STEP_IMPLANT_SLOW;
        if (--actor->phase_timer == -1) {
            actor->step = 8;
            actor->phase_timer = 8;
        }
        morph_anim_eval_part_and_bones(actor, p);
        if (actor->script_flags & 2) {
            p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[4];
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b -= actor->swing_hit_flg * G1_EYELID_MORPH_ACCEL_STEP;
            if (actor->swing_hit_flg < G1_TIMER_IMPLANT_SWING_MAX) {
                actor->swing_hit_flg++;
            }
            if (F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b < 0) {
                F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b = 0;
            }
            morph_anim_eval_part_and_bones(actor, p);
        }
        if (actor->script_flags & 4) {
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    }

    if (actor->script_flags & G1_SCRIPT_FLG_EYE_A) {
        g_birkin_g1_eye_uv_target_x = -G1_EYE_UV_TARGET_SIDE_X;
        g_birkin_g1_eye_uv_target_y = G1_EYE_UV_TARGET_VERT_Y;
    }
    if (actor->script_flags & G1_SCRIPT_FLG_EYE_B) {
        g_birkin_g1_eye_uv_target_x = -G1_EYE_UV_TARGET_SIDE_X;
        g_birkin_g1_eye_uv_target_y = -G1_EYE_UV_TARGET_VERT_Y;
    }
    if (actor->script_flags & G1_SCRIPT_FLG_EYE_C) {
        g_birkin_g1_eye_uv_target_x = 0;
        g_birkin_g1_eye_uv_target_y = 0;
    }
    if (actor->script_flags & G1_SCRIPT_FLG_EYE_D) {
        p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[4];
        F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b += actor->swing_mode * G1_EYELID_MORPH_ACCEL_STEP;
        if (actor->swing_mode < G1_TIMER_IMPLANT_SWING_MAX) {
            actor->swing_mode++;
        }
        if (F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b >= G1_MORPH_MAX_EXCL) {
            F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_b = FX_ONE;
        }
        morph_anim_eval_part_and_bones(actor, p);
    }
    birkin_g1_update_embryo_organ((BirkinG1Work *)actor, &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[18]);
    p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[1];
    F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a = FX_ONE - (k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5);
    morph_anim_eval_part_and_bones(actor, p);
    p = &F5_PTR_GET(actor->parts, BirkinG1ImplantPart)[2];
    F5_PTR_GET(p->morph, BirkinG1MutateMorphWeights)->weight_a = FX_ONE - (k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5);
    morph_anim_eval_part_and_bones(actor, p);
}

void birkin_g1_update_embryo_organ(BirkinG1Work *actor, void *part) {
    F5_FPTR_GET(k_birkin_g1_embryo_organ_tbl[actor->flinch_decay_timer], k_birkin_g1_embryo_organ_tbl_PcFn)(actor);
}

void birkin_g1_embryo_hide(s32 actor, s32 *part_flags) {
    *part_flags |= G1_PART_HIDE_FLG;
}

void birkin_g1_embryo_writhe(BirkinG1EmbryoActor *actor, BirkinG1EmbryoPart *organ_part) {
    SVECTOR vec;

    switch (actor->flinch_accum) {
    case G1_EMBRYO_INIT:
        organ_part->organ_weight = FX_ONE;
        actor->flinch_accum = 1;
        organ_part->organ_dir = 1;
        organ_part->organ_fx_timer = (actor_rand_u8() & 3) + 1;
        organ_part->organ_timer = G1_TIMER_EMBRYO_INIT;
        organ_part->flags &= ~G1_PART_HIDE_FLG;
    case G1_EMBRYO_PULSE:
        if (--organ_part->organ_timer == -1) {
            actor->flinch_accum = 2;
            organ_part->organ_timer = G1_TIMER_EMBRYO_CYCLE;
        }
        break;
    case G1_EMBRYO_SHRINK:
        organ_part->scale_x -= G1_MORPH_STEP_EMBRYO_SCALE;
        if (--organ_part->organ_timer == -1) {
            actor->flinch_accum = 3;
        }
        break;
    case G1_EMBRYO_VANISH:
        organ_part->scale_x -= G1_MORPH_STEP_EMBRYO_SHRINK;
        if (organ_part->scale_x < 0) {
            actor->flinch_accum = 4;
            organ_part->flags |= G1_PART_HIDE_FLG;
        }
        break;
    case G1_EMBRYO_DONE:
        break;
    }

    F5_PTR_GET(organ_part->morph, BirkinG1EmbryoMorphWeights)->weight_a = FX_ONE - organ_part->organ_weight;
    F5_PTR_GET(organ_part->morph, BirkinG1EmbryoMorphWeights)->weight_b = organ_part->organ_weight;
    morph_anim_eval_part_and_bones(actor, organ_part);
    organ_part->organ_weight += organ_part->organ_dir * G1_MORPH_STEP_EMBRYO_WEIGHT;

    vec.vx = G1_FX_EMBRYO_OFS_X;
    vec.vy = G1_FX_EMBRYO_OFS_Y;
    vec.vz = 0;

    if (actor->flinch_accum < 4) {
        if (--organ_part->organ_fx_timer == -1) {
            organ_part->organ_dir *= -1;
            organ_part->organ_fx_timer = (actor_rand_u8() & 3) + 1;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) + G1_ESP_EMBRYO_SCALE_BASE) | G1_ESP_EMBRYO_BLOOD_BASE, 0, organ_part->world_mtx_raw, &vec);
        }
        if (organ_part->organ_weight < 0) {
            organ_part->organ_dir = 1;
            organ_part->organ_fx_timer = (actor_rand_u8() & 3) + 1;
            organ_part->organ_weight += organ_part->organ_dir * G1_MORPH_STEP_EMBRYO_WEIGHT;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) + G1_ESP_EMBRYO_SCALE_BASE) | G1_ESP_EMBRYO_BLOOD_BASE, 0, organ_part->world_mtx_raw, &vec);
        }
        if (organ_part->organ_weight > FX_ONE) {
            organ_part->organ_dir = -1;
            organ_part->organ_fx_timer = (actor_rand_u8() & 3) + 1;
            organ_part->organ_weight += organ_part->organ_dir * G1_MORPH_STEP_EMBRYO_WEIGHT;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) + G1_ESP_EMBRYO_SCALE_BASE) | G1_ESP_EMBRYO_BLOOD_BASE, 0, organ_part->world_mtx_raw, &vec);
        }
    }
}

void birkin_g1_embryo_done(void) {
}

void birkin_g1_script_walk_a_think(void) {
}

void birkin_g1_script_walk_a_exec(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    s32 scene_anim_hdr;
    s32 scene_anim_data;
    u8 step;
    BirkinG1Part *p;

    step = actor->state.b.b2;
    switch (step) {
    case G1_SCWALK_A_WAIT:
        actor->anim_cmd.w = G1_ANIM_WALK_NORM;
        actor->phase_timer.s = G1_TIMER_IMPLANT_EXTEND;
        actor->room_flags = 0;
        if (actor->script_flags & 1) {
            actor->state.b.b2 = 1U;
        }
        break;
    case G1_SCWALK_A_WALK_1:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->script_flags & 2) {
            actor->state.b.b2 = 2U;
        }
        break;
    case G1_SCWALK_A_PAUSE_INIT:
        actor->anim_cmd.w = G1_ANIM_IDLE;
        actor->state.b.b2 = 3U;

    case G1_SCWALK_A_PAUSE:
        scene_anim_hdr = actor->scene_anim_a;
        scene_anim_data = actor->scene_anim_b;
        actor_extract_anim_root_delta(actor, F5_PTR(void, scene_anim_hdr), F5_PTR(void, scene_anim_data), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, scene_anim_hdr), F5_PTR(void, scene_anim_data), G1_ANIM_SPD_HALF);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->script_flags & 4) {
            actor->state.b.b2 = 4U;
        }
        break;
    case G1_SCWALK_A_WALK_2_INIT:
        actor->anim_cmd.w = G1_ANIM_WALK_NORM;
        actor->phase_timer.s = G1_TIMER_IMPLANT_EXTEND;
        actor->state.b.b2 = 5U;

    case G1_SCWALK_A_WALK_2:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
    p = &F5_PTR_GET(actor->parts, BirkinG1Part)[1];
    F5_PTR_GET(p->morph, BirkinG1MorphWeights)->weight_a.s = FX_ONE - k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5;
    morph_anim_eval_part_and_bones(actor, p);
    p = &F5_PTR_GET(actor->parts, BirkinG1Part)[2];
    F5_PTR_GET(p->morph, BirkinG1MorphWeights)->weight_a.s = FX_ONE - k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5;
    morph_anim_eval_part_and_bones(actor, p);
}

void birkin_g1_script_walk_b_think(void) {
}

void birkin_g1_script_walk_b_exec(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1Part *p;
    s32 i;
    s32 scene_anim_hdr;
    s32 scene_anim_data;

    switch (actor->state.b.b2) {
    case G1_SCWALK_B_WAIT:
        actor->anim_cmd.w = G1_ANIM_WALK_NORM;
        actor->phase_timer.s = G1_TIMER_IMPLANT_EXTEND;
        actor->room_flags = 0;
        actor->swing_hit_flg = 0;
        actor->swing_mode = 0;
        if (actor->script_flags & 1) {
            actor->state.b.b2 = 1U;
        }
        i = G1_BODY_PART_COUNT;
        p = F5_PTR_GET(actor->parts, BirkinG1Part);
        do {
            i -= 1;
            p->flags |= G1_PART_HIDE_FLG;
            p += 1;
        } while (i != 0);
        F5_PTR_GET(actor->parts, BirkinG1Part)[4].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1Part)[5].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1Part)[6].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1Part)[10].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1Part)[11].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1Part)[12].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1Part)[13].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1Part)[14].flags &= ~G1_PART_HIDE_FLG;
        F5_PTR_GET(actor->parts, BirkinG1Part)[15].flags &= ~G1_PART_HIDE_FLG;
        p = &F5_PTR_GET(actor->parts, BirkinG1Part)[4];
        F5_PTR_GET(p->morph, BirkinG1MorphWeights)->weight_a.s = 0;
        F5_PTR_GET(p->morph, BirkinG1MorphWeights)->weight_b.s = FX_ONE;
        morph_anim_eval_part_and_bones(actor, p);
        break;
    case G1_SCWALK_B_WALK_1:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->script_flags & 2) {
            actor->state.b.b2 = 2U;
        }
        break;
    case G1_SCWALK_B_ACTION_INIT:
        actor->anim_cmd.w = G1_ANIM_IDLE;
        actor->state.b.b2 = 3U;
    case G1_SCWALK_B_ACTION:
        scene_anim_hdr = actor->scene_anim_a;
        scene_anim_data = actor->scene_anim_b;
        actor_extract_anim_root_delta(actor, F5_PTR(void, scene_anim_hdr), F5_PTR(void, scene_anim_data), 0);
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, scene_anim_hdr), F5_PTR(void, scene_anim_data), G1_ANIM_SPD_HALF);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_SCWALK_B_WAIT_2:
        actor->anim_cmd.w = G1_ANIM_WALK_NORM;
        actor->phase_timer.s = G1_TIMER_IMPLANT_EXTEND;
        if (actor->script_flags & 4) {
            actor->state.b.b2 = 5U;
        }
        break;
    case G1_SCWALK_B_WALK_2:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->script_flags & G1_SCRIPT_FLG_STEP_DONE) {
            actor->state.b.b2 = 6U;
            actor->anim_cmd.w = 0;
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_HALF);
        }
        break;
    case G1_SCWALK_B_DONE:
        break;
    }
    if (actor->script_flags & 8) {
        BirkinG1MorphWeights *m;
        p = &F5_PTR_GET(actor->parts, BirkinG1Part)[4];
        m = F5_PTR_GET(p->morph, BirkinG1MorphWeights);
        m->weight_b.u = (u16)(m->weight_b.u - (actor->swing_hit_flg * G1_EYELID_MORPH_ACCEL_STEP));
        if (actor->swing_hit_flg < G1_TIMER_IMPLANT_SWING_MAX) {
            actor->swing_hit_flg += 1;
        }
        if (F5_PTR_GET(p->morph, BirkinG1MorphWeights)->weight_b.s < 0) {
            F5_PTR_GET(p->morph, BirkinG1MorphWeights)->weight_b.s = 0;
        }
        morph_anim_eval_part_and_bones(actor, p);
    }
    if (actor->script_flags & G1_SCRIPT_FLG_EYE_A) {
        g_birkin_g1_eye_uv_target_x = -G1_EYE_UV_TARGET_SIDE_X;
        g_birkin_g1_eye_uv_target_y = G1_EYE_UV_TARGET_VERT_Y;
    }
    if (actor->script_flags & G1_SCRIPT_FLG_EYE_B) {
        g_birkin_g1_eye_uv_target_x = -G1_EYE_UV_TARGET_SIDE_X;
        g_birkin_g1_eye_uv_target_y = -G1_EYE_UV_TARGET_VERT_Y;
    }
    if (actor->script_flags & G1_SCRIPT_FLG_EYE_C) {
        g_birkin_g1_eye_uv_target_x = 0;
        g_birkin_g1_eye_uv_target_y = 0;
    }
    if (actor->script_flags & G1_SCRIPT_FLG_EYE_D) {
        BirkinG1MorphWeights *m;
        p = &F5_PTR_GET(actor->parts, BirkinG1Part)[4];
        m = F5_PTR_GET(p->morph, BirkinG1MorphWeights);
        m->weight_b.u = (u16)(m->weight_b.u + (actor->swing_mode * G1_EYELID_MORPH_ACCEL_STEP));
        if (actor->swing_mode < G1_TIMER_IMPLANT_SWING_MAX) {
            actor->swing_mode += 1;
        }
        if (F5_PTR_GET(p->morph, BirkinG1MorphWeights)->weight_b.s >= G1_MORPH_MAX_EXCL) {
            F5_PTR_GET(p->morph, BirkinG1MorphWeights)->weight_b.s = FX_ONE;
        }
        morph_anim_eval_part_and_bones(actor, p);
    }
    p = &F5_PTR_GET(actor->parts, BirkinG1Part)[1];
    F5_PTR_GET(p->morph, BirkinG1MorphWeights)->weight_a.s = (s16)(FX_ONE - (k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5));
    morph_anim_eval_part_and_bones(actor, p);
    p = &F5_PTR_GET(actor->parts, BirkinG1Part)[2];
    F5_PTR_GET(p->morph, BirkinG1MorphWeights)->weight_a.s = (s16)(FX_ONE - (k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5));
    morph_anim_eval_part_and_bones(actor, p);
}

void birkin_g1_damage(BirkinG1Actor *actor, s32 anim_hdr, s32 anim_data) {
    SVECTOR sv;
    MATRIX mat;
    s32 ang;
    BirkinG1BodyPart *p;

    if (actor->state.b.step == 0) {
        p = &F5_PTR_GET(actor->parts, BirkinG1BodyPart)[1];
        ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((BirkinG1DamageGameState *)g_game_state)->game_block.player_pos_x_lo, ((BirkinG1DamageGameState *)g_game_state)->game_block.player_pos_z_lo);
        sv.vx = 0;
        sv.vy = ang;
        sv.vz = 0;
        gte_rot_matrix_yxz(&sv, &mat);

        sv.vx = G1_FX_DMG_OFS_X;
        sv.vy = G1_FX_DMG_OFS_Y_STD - ((actor_rand_u8() & BYTE_MASK) * 2);
        sv.vz = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
        if ((actor->hit_zone % 3) == 0) {
            sv.vx = G1_FX_DMG_OFS_X;
            sv.vy = G1_FX_DMG_OFS_Y_HEAD - ((actor_rand_u8() & BYTE_MASK) * 2);
        }
        gte_apply_matrix_sv_asm(&mat, &sv, &sv);

        sv.vx += p->pos_x_lo;
        sv.vy += p->pos_y.s.lo;
        sv.vz += p->pos_z_lo;

        if (actor->state.b.sub_routine != WPN_FLAMETHROWER) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G1_ESP_SCALE_LARGE) | G1_ESP_BLOOD_ALT_FLG, (s16)ang, &k_gte_identity_mtx, &sv);
            sv.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G1_FX_DMG_JITTER_Y;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G1_ESP_SCALE_LARGE, (s16)ang, &k_gte_identity_mtx, &sv);
            if (actor->state.b.sub_routine != 1) {
                sndmgr_queue_actor_sfx(8, actor);
            }
        }

        actor->hit_reaction_flag = 1;
        actor->hit_reaction_timer = 0;

        if (actor->hit_zone < 3) {
            if (actor->state.b.sub_routine == 9) {
                birkin_g1_spawn_grenade_fx((BirkinG1Work *)actor);
            }
            if (actor->state.b.sub_routine == WPN_ROCKET_LAUNCHER) {
                birkin_g1_spawn_rocket_fx((BirkinG1Work *)actor);
            }
            if (actor->state.b.sub_routine == WPN_GRENADE_FLAME) {
                birkin_g1_spawn_fire_fx((BirkinG1Work *)actor);
            }
            if (actor->state.b.sub_routine == WPN_GRENADE_ACID) {
                birkin_g1_spawn_acid_fx((BirkinG1Work *)actor);
            }
        }
        if (actor->state.b.sub_routine == WPN_FLAMETHROWER && actor->fire_fx_cooldown == 0) {
            birkin_g1_spawn_fire_fx((BirkinG1Work *)actor);
            actor->fire_fx_cooldown = G1_TIMER_FIRE_FX_COOLDOWN;
        }
        if (actor->state.b.sub_routine == 5 || actor->state.b.sub_routine == 6) {
            actor->spray_state.s = 1;
        }
        if (actor->state.b.sub_routine == WPN_SPARK_SHOT) {
            birkin_g1_spawn_spark_fx((BirkinG1SparkFxActor *)actor);
        }
        if (!(actor->ai_flags & 4) && actor->hp < G1_HP_RAGE_THRESH) {
            actor->flinch_accum = G1_FLINCH_RAGE_TRIGGER;
            actor->ai_flags |= 4;
        }
        if (actor->ai_flags & G1_AI_FLG_IN_FLINCH) {
            actor->state.word = actor->saved_state_word;
            birkin_g1_damage_flinch((BirkinG1Work *)actor, anim_hdr, anim_data);
            return;
        }
        if (!(actor->ai_flags & 1)) {
            if (actor->state.b.sub_routine == 9) {
                actor->flinch_accum += k_birkin_g1_flinch_weight_tbl[actor->state.b.sub_routine - 1] >> 1;
                if (actor->hit_zone < 3) {
                    actor->flinch_accum += k_birkin_g1_flinch_weight_tbl[actor->state.b.sub_routine - 1] >> 1;
                }
            } else {
                actor->flinch_accum += k_birkin_g1_flinch_weight_tbl[actor->state.b.sub_routine - 1];
            }
            if (!(actor->ai_flags & 2)) {
                actor->ai_flags |= 2;
                actor->flinch_decay_timer = G1_FLINCH_DECAY_FRAMES;
            }
        }
        if (actor->flinch_accum < G1_FLINCH_THRESH) {
            actor->state.word = actor->saved_state_word;
            birkin_g1_move((BirkinG1Work *)actor, anim_hdr, anim_data);
            return;
        }
        actor->flinch_accum = 0;
        actor->flinch_decay_timer = 0;
        actor->ai_flags &= G1_AI_FLG_FLINCH_CLR;
    }
    birkin_g1_damage_flinch((BirkinG1Work *)actor, anim_hdr, anim_data);
}

void birkin_g1_damage_flinch(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    u8 step;

    step = actor->state.b.b2;
    switch (step) {
    case G1_FLINCH_INIT:
        actor->anim_cmd.w = (s32)(((G1_ANIM_ID_FLINCH_FRONT - (actor_same_facing_hemi(actor, &g_player_actor) & BYTE_MASK)) << G1_ANIM_ID_SHIFT) + G1_ANIM_FLAGS_STD);
        actor->state.b.b2 = 1U;
        actor->ai_flags |= G1_AI_FLG_IN_FLINCH;
        if (actor->state.b.b1 == WPN_GRENADE_ACID) {
            sndmgr_queue_actor_sfx(0, actor);
        }
    case G1_FLINCH_PLAY:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_4X) != 0) {
            actor->state.w = G1_RTN_RAGE_ROAR;
            actor->invuln_timer &= G1_INVULN_CLEAR_MASK;
            actor->ai_flags &= G1_AI_FLG_IN_FLINCH_CLR;
            sndmgr_queue_actor_sfx(7, actor);
        }
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void birkin_g1_spawn_fire_fx(BirkinG1Work *actor) {
    BirkinG1Part *parts;

    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_LARGE) | G1_ESP_FIRE_BASE, actor->rot_y, parts[2].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_HUGE) | G1_ESP_FIRE_BASE, actor->rot_y, parts[0].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_BASE) | G1_ESP_FIRE_BASE, actor->rot_y, parts[5].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_BASE) | G1_ESP_FIRE_BASE, actor->rot_y, parts[15].world_mtx, NULL);
}

void birkin_g1_spawn_acid_fx(BirkinG1Work *actor) {
    BirkinG1Part *parts;

    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_LARGE) | G1_ESP_ACID_BASE, actor->rot_y, parts[2].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_HUGE) | G1_ESP_ACID_BASE, actor->rot_y, parts[0].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_BASE) | G1_ESP_ACID_BASE, actor->rot_y, parts[5].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_BASE) | G1_ESP_ACID_BASE, actor->rot_y, parts[15].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_LARGE) | G1_ESP_ACID_BASE, actor->rot_y, parts[10].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_BASE) | G1_ESP_ACID_BASE, actor->rot_y, parts[3].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_BASE) | G1_ESP_ACID_BASE, actor->rot_y, parts[3].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_BASE) | G1_ESP_ACID_BASE, actor->rot_y, parts[7].world_mtx, NULL);
}

void birkin_g1_spawn_grenade_fx(BirkinG1Work *actor) {
    BirkinG1Part *parts;

    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_BASE) | G1_ESP_FIRE_BASE, actor->rot_y, parts[2].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_MED) | G1_ESP_FIRE_BASE, actor->rot_y, parts[0].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_SMALL) | G1_ESP_FIRE_BASE, actor->rot_y, parts[15].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_BASE) | G1_ESP_ACID_BASE, actor->rot_y, parts[2].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_SMALL) | G1_ESP_ACID_BASE, actor->rot_y, parts[0].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_TINY) | G1_ESP_ACID_BASE, actor->rot_y, parts[15].world_mtx, NULL);
}

void birkin_g1_spawn_rocket_fx(BirkinG1Work *actor) {
    BirkinG1Part *parts;

    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_ROCKET_A) | G1_ESP_FIRE_BASE, actor->rot_y, parts[2].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_ROCKET_B) | G1_ESP_FIRE_BASE, actor->rot_y, parts[0].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_HUGE) | G1_ESP_FIRE_BASE, actor->rot_y, parts[1].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_HUGE) | G1_ESP_FIRE_BASE, actor->rot_y, parts[3].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_HUGE) | G1_ESP_FIRE_BASE, actor->rot_y, parts[5].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_HUGE) | G1_ESP_FIRE_BASE, actor->rot_y, parts[8].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_LARGE) | G1_ESP_ACID_BASE, actor->rot_y, parts[2].world_mtx, NULL);
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_LARGE) | G1_ESP_ACID_BASE, actor->rot_y, parts[0].world_mtx, NULL);
}

void birkin_g1_spawn_spark_fx(BirkinG1SparkFxActor *actor) {
    SVECTOR sv;
    BirkinG1Part *p;
    BirkinG1Part *q;

    p = F5_PTR_GET(actor->parts, BirkinG1Part);
    sv.vx = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vy = G1_FX_SPARK_OFS_Y_HEAD - (actor_rand_u8() & BYTE_MASK);
    sv.vz = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G1_ESP_SCALE_LARGE) | G1_ESP_SPARK_BASE, actor->rot_y, p[2].world_mtx, &sv);

    p = F5_PTR_GET(actor->parts, BirkinG1Part);
    sv.vx = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vy = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vz = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G1_ESP_SCALE_LARGE) | G1_ESP_SPARK_BASE, actor->rot_y, p[2].world_mtx, &sv);

    p = F5_PTR_GET(actor->parts, BirkinG1Part);
    sv.vx = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vy = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vz = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G1_ESP_SCALE_XLARGE) | G1_ESP_SPARK_BASE, actor->rot_y, p[0].world_mtx, &sv);

    p = F5_PTR_GET(actor->parts, BirkinG1Part);
    sv.vx = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vy = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vz = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G1_ESP_SCALE_XLARGE) | G1_ESP_SPARK_BASE, actor->rot_y, p[1].world_mtx, &sv);

    p = F5_PTR_GET(actor->parts, BirkinG1Part);
    sv.vx = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vy = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vz = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G1_ESP_SCALE_MED) | G1_ESP_SPARK_BASE, actor->rot_y, p[13].world_mtx, &sv);

    p = F5_PTR_GET(actor->parts, BirkinG1Part);
    sv.vx = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vy = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vz = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G1_ESP_SCALE_MED) | G1_ESP_SPARK_BASE, actor->rot_y, p[7].world_mtx, &sv);

    p = F5_PTR_GET(actor->parts, BirkinG1Part);
    sv.vx = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vy = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    sv.vz = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G1_ESP_SCALE_MED) | G1_ESP_SPARK_BASE, actor->rot_y, p[4].world_mtx, &sv);

    q = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_BASE) | G1_ESP_ACID_BASE, actor->rot_y, q[1].world_mtx, (SVECTOR *)0);

    q = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_BASE) | G1_ESP_ACID_BASE, actor->rot_y, q[10].world_mtx, (SVECTOR *)0);

    q = F5_PTR_GET(actor->parts, BirkinG1Part);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G1_ESP_SCALE_BASE) | G1_ESP_ACID_BASE, actor->rot_y, q[4].world_mtx, (SVECTOR *)0);
}

void birkin_g1_update_blood_spray(BirkinG1Actor *actor) {
    SVECTOR spawn_pos;
    SVECTOR base_ofs;
    USVECTOR step_ofs;
    MATRIX rot_mtx;
    u16 ang;

    switch (actor->spray_state.u) {
    case G1_SPRAY_IDLE:
        break;
    case G1_SPRAY_START:
        actor->spray_state.u = 2;
        actor->spray_step = 0;
        actor->spray_angle = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((BirkinG1DamageGameState *)g_game_state)->game_block.player_pos_x_lo, ((BirkinG1DamageGameState *)g_game_state)->game_block.player_pos_z_lo);
    case G1_SPRAY_ACTIVE:
        spawn_pos.vx = 0;
        ang = actor->spray_angle;
        spawn_pos.vz = 0;
        spawn_pos.vy = ang;
        gte_rot_matrix_yxz(&spawn_pos, &rot_mtx);
        spawn_pos.vx = -(actor->spray_step * G1_FX_SPRAY_STEP_X);
        spawn_pos.vy = G1_FX_SPRAY_OFS_Y;
        gte_apply_matrix_sv_asm(&rot_mtx, &spawn_pos, &base_ofs);
        spawn_pos.vx = -G1_FX_SPRAY_STEP_X;
        spawn_pos.vy = -G1_FX_SPRAY_SWING_Y;
        spawn_pos.vz = 0;
        if ((u8)(actor->hit_zone % 3U) == 0) {
            spawn_pos.vy = G1_FX_SPRAY_SWING_Y;
        }
        gte_apply_matrix_sv_asm(&rot_mtx, &spawn_pos, &step_ofs);
        {
            BirkinG1BodyPart *p = F5_PTR_GET(actor->parts, BirkinG1BodyPart);
            spawn_pos.vx = actor->pos_x.s.lo + base_ofs.vx;
            spawn_pos.vy = p[2].pos_y.u.lo + base_ofs.vy;
            spawn_pos.vz = actor->pos_z.s.lo + base_ofs.vz;
        }
        {
            s32 d = G1_ESP_SPRAY_SCALE_BASE - (s32)(actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((d - (actor->spray_step * G1_ESP_SPRAY_SCALE_DEC)) | G1_ESP_BLOOD_ALT_FLG, (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = (u16)(step_ofs.vx + (actor->pos_x.s.lo + base_ofs.vx)) - ((actor_rand_u8() & BYTE_MASK) - G1_FX_SPRAY_JITTER_U);
        spawn_pos.vz = (u16)(step_ofs.vz + (actor->pos_z.s.lo + base_ofs.vz)) - ((actor_rand_u8() & BYTE_MASK) - G1_FX_SPRAY_JITTER_U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = G1_ESP_SPRAY_SCALE_BASE - (s32)(r2 & BYTE_MASK);
            esp_spawn_basic(hi | (d - (actor->spray_step * G1_ESP_SPRAY_SCALE_DEC)), (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        if (actor->spray_step == 1) {
            s16 ang2 = ang + ANGLE_180;
            esp_spawn_basic(G1_ESP_SPRAY_SPLASH_A, ang2, &k_gte_identity_mtx, &spawn_pos);
            esp_spawn_basic(G1_ESP_SPRAY_SPLASH_B, ang2, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = actor->pos_x.s.lo + base_ofs.vx + (step_ofs.vx * 2);
        spawn_pos.vz = actor->pos_z.s.lo + base_ofs.vz + (step_ofs.vz * 2);
        {
            s32 d = G1_ESP_SPRAY_SCALE_BASE - (s32)(actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((d - (actor->spray_step * G1_ESP_SPRAY_SCALE_DEC)) | G1_ESP_BLOOD_ALT_FLG, (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = (u16)(actor->pos_x.s.lo + base_ofs.vx + ((s16)step_ofs.vx * 3)) - ((actor_rand_u8() & BYTE_MASK) - G1_FX_SPRAY_JITTER_U);
        spawn_pos.vz = (u16)(actor->pos_z.s.lo + base_ofs.vz + ((s16)step_ofs.vz * 3)) - ((actor_rand_u8() & BYTE_MASK) - G1_FX_SPRAY_JITTER_U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = G1_ESP_SPRAY_SCALE_BASE - (s32)(r2 & BYTE_MASK);
            esp_spawn_basic(hi | (d - (actor->spray_step * G1_ESP_SPRAY_SCALE_DEC)), (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = actor->pos_x.s.lo + base_ofs.vx + (step_ofs.vx * 4);
        spawn_pos.vz = actor->pos_z.s.lo + base_ofs.vz + (step_ofs.vz * 4);
        {
            s32 d = G1_ESP_SPRAY_SCALE_BASE - (s32)(actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((d - (actor->spray_step * G1_ESP_SPRAY_SCALE_DEC)) | G1_ESP_BLOOD_ALT_FLG, (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = (u16)(actor->pos_x.s.lo + base_ofs.vx + ((s16)step_ofs.vx * 5)) - ((actor_rand_u8() & BYTE_MASK) - G1_FX_SPRAY_JITTER_U);
        spawn_pos.vz = (u16)(actor->pos_z.s.lo + base_ofs.vz + ((s16)step_ofs.vz * 5)) - ((actor_rand_u8() & BYTE_MASK) - G1_FX_SPRAY_JITTER_U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = G1_ESP_SPRAY_SCALE_BASE - (s32)(r2 & BYTE_MASK);
            esp_spawn_basic(hi | (d - (actor->spray_step * G1_ESP_SPRAY_SCALE_DEC)), (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = actor->pos_x.s.lo + base_ofs.vx + ((s16)step_ofs.vx * 6);
        spawn_pos.vz = actor->pos_z.s.lo + base_ofs.vz + ((s16)step_ofs.vz * 6);
        {
            s32 d = G1_ESP_SPRAY_SCALE_BASE - (s32)(actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((d - (actor->spray_step * G1_ESP_SPRAY_SCALE_DEC)) | G1_ESP_BLOOD_ALT_FLG, (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = (u16)(actor->pos_x.s.lo + base_ofs.vx + ((s16)step_ofs.vx * 7)) - ((actor_rand_u8() & BYTE_MASK) - G1_FX_SPRAY_JITTER_U);
        spawn_pos.vz = (u16)(actor->pos_z.s.lo + base_ofs.vz + ((s16)step_ofs.vz * 7)) - ((actor_rand_u8() & BYTE_MASK) - G1_FX_SPRAY_JITTER_U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = G1_ESP_SPRAY_SCALE_BASE - (s32)(r2 & BYTE_MASK);
            esp_spawn_basic(hi | (d - (actor->spray_step * G1_ESP_SPRAY_SCALE_DEC_LAST)), (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        if (actor->spray_step++ >= G1_ESP_SPRAY_MAX_STEPS) {
            actor->spray_state.u = 0;
        }
        break;
    }
}

void birkin_g1_stub_a(void) {
}

void birkin_g1_die(BirkinG1Actor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1DieVec3s fx_pos;
    MATRIX rot_mtx;
    u16 ang;
    BirkinG1BodyPart *p;

    if ((actor->ai_flags & G1_AI_FLG_RETREAT_READY) && (actor->state.b.step == 0)) {
        p = &F5_PTR_GET(actor->parts, BirkinG1BodyPart)[1];
        ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((BirkinG1DieGameState *)g_game_state)->player_pos_x_lo, ((BirkinG1DieGameState *)g_game_state)->player_pos_z_lo);
        fx_pos.vx = 0;
        fx_pos.vy = ang;
        fx_pos.vz = 0;
        gte_rot_matrix_yxz(&fx_pos, &rot_mtx);
        fx_pos.vx = G1_FX_DMG_OFS_X_HEX;
        fx_pos.vy = G1_FX_DMG_OFS_Y_STD - ((actor_rand_u8() & BYTE_MASK) * 2);
        fx_pos.vz = G1_FX_SPARK_OFS_CENTER - (actor_rand_u8() & BYTE_MASK);
        if (!((actor->hit_zone % 3U) & BYTE_MASK)) {
            fx_pos.vx = G1_FX_DMG_OFS_X_HEX;
            fx_pos.vy = G1_FX_DMG_OFS_Y_HEAD - ((actor_rand_u8() & BYTE_MASK) * 2);
        }
        gte_apply_matrix_sv_asm(&rot_mtx, &fx_pos, &fx_pos);
        fx_pos.vx += p->pos_x_lo;
        fx_pos.vy += p->pos_y.s.lo;
        fx_pos.vz += p->pos_z_lo;
        if (actor->state.b.sub_routine != WPN_FLAMETHROWER) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G1_ESP_SCALE_LARGE) | G1_ESP_BLOOD_ALT_FLG, (s16)ang, &k_gte_identity_mtx, &fx_pos);
            fx_pos.vy -= ((u8)(actor_rand_u8() & BIT_MASK_6)) - G1_FX_DMG_JITTER_Y;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G1_ESP_SCALE_LARGE, (s16)ang, &k_gte_identity_mtx, &fx_pos);
            if (actor->state.b.sub_routine != 1) {
                sndmgr_queue_actor_sfx(8, actor);
            }
        }
        if (actor->hit_zone < 3) {
            if (actor->state.b.sub_routine == 9) {
                birkin_g1_spawn_grenade_fx((BirkinG1Work *)actor);
            }
            if (actor->state.b.sub_routine == WPN_ROCKET_LAUNCHER) {
                birkin_g1_spawn_rocket_fx((BirkinG1Work *)actor);
            }
            if (actor->state.b.sub_routine == WPN_GRENADE_FLAME) {
                birkin_g1_spawn_fire_fx((BirkinG1Work *)actor);
            }
            if (actor->state.b.sub_routine == WPN_GRENADE_ACID) {
                birkin_g1_spawn_acid_fx((BirkinG1Work *)actor);
            }
        }
        if (actor->state.b.sub_routine == WPN_SPARK_SHOT) {
            birkin_g1_spawn_spark_fx((BirkinG1SparkFxActor *)actor);
        }
        if (actor->state.b.sub_routine == 5 || actor->state.b.sub_routine == 6) {
            actor->spray_state.s = 1;
        }
        if (actor->state.b.sub_routine == WPN_FLAMETHROWER) {
            birkin_g1_spawn_fire_fx((BirkinG1Work *)actor);
        }
        actor->state.word = actor->saved_state_word;
        if (actor->state.h.id_pair == G1_RTN_PAIR_RETREAT_JUMP) {
            birkin_g1_retreat_jump_exec(actor, anim_hdr, anim_data);
            return;
        }
    }
    birkin_g1_die_counter_retreat((BirkinG1CounterRetreatActor *)actor, anim_hdr, anim_data);
}

void birkin_g1_die_counter_retreat(BirkinG1CounterRetreatActor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1CounterVec3s sv1;
    BirkinG1CounterVec3s sv2;
    MATRIX mat;

    actor->hp = 0;
    switch (actor->state.b.step) {
    case G1_DIE_COUNTER_INIT:
        actor->anim_cmd.w = ((G1_ANIM_ID_FLINCH_FRONT - (actor_same_facing_hemi(actor, &g_player_actor) & BYTE_MASK)) << G1_ANIM_ID_SHIFT) + G1_ANIM_FLAGS_STD;
        actor->eyelid_state = 2;
        actor->state.b.step = 1;
        actor->eyelid_step = 0;
        actor->invuln_timer |= G1_INVULN_FLG;
        actor->ai_flags |= G1_AI_FLG_COUNTER_RETREAT;
        actor_set_defeated_flag(actor);
        if (actor->hit_zone < 3) {
            if (actor->state.b.sub_routine == 9) {
                birkin_g1_spawn_grenade_fx((BirkinG1Work *)actor);
            }
            if (actor->state.b.sub_routine == WPN_ROCKET_LAUNCHER) {
                birkin_g1_spawn_rocket_fx((BirkinG1Work *)actor);
            }
            if (actor->state.b.sub_routine == WPN_GRENADE_FLAME) {
                birkin_g1_spawn_fire_fx((BirkinG1Work *)actor);
            }
            if (actor->state.b.sub_routine == WPN_GRENADE_ACID) {
                birkin_g1_spawn_acid_fx((BirkinG1Work *)actor);
            }
        }
        if (actor->state.b.sub_routine == WPN_SPARK_SHOT) {
            birkin_g1_spawn_spark_fx((BirkinG1SparkFxActor *)actor);
        }
        if ((u32)(actor->state.b.sub_routine - 5) < 2U) {
            actor->spray_state = 1;
        }
    case G1_DIE_COUNTER_FLINCH:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_4X) != 0) {
            actor->anim_cmd.w = G1_ANIM_ROAR_RAGE;
            actor->state.b.step = 2;
            actor->invuln_timer &= G1_INVULN_CLEAR_MASK;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_DIE_COUNTER_ROAR:
        actor_turn_toward_xz(actor, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_z.w, G1_TURN_SPD_SLOW);
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        actor_apply_local_vel_xz(actor, 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_2X) != 0) {
            actor->anim_cmd.w = G1_ANIM_COUNTER_SWING;
            actor->state.b.step = 3;
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
            actor->swing_hit_flg = 0;
            sndmgr_queue_actor_sfx(3, actor);
        }
        break;
    case G1_DIE_COUNTER_SWING:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_4X) != 0) {
            actor->state.word = G1_RTN_RETREAT_JUMP;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim_cmd.b.b1 == G1_SWING_FOLLOW_FRAME_A && actor->swing_hit_flg == 0) {
            actor->anim_cmd.w = G1_ANIM_COUNTER_FOLLOW;
            actor->swing_hit_flg = 1;
        }
        if (*F5_PTR_GET(actor->anim_event_ptr, u32) & G1_ANIM_EVT_HIT_ACTIVE) {
            s32 hit;
            actor_turn_toward_xz(actor, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_z.w, G1_TURN_SPD_SLOW);
            if (actor->swing_hit_flg != 0) {
                if (actor_calc_turn_step_xz(actor, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_z.w, ANGLE_90) != 0) {
                    actor->rot_y += ANGLE_11_25;
                }
            }
            sv1.vx = G1_PIPE_MID_X;
            sv1.vy = G1_PIPE_OFS_Y;
            sv1.vz = 0;
            sv2.vx = G1_PIPE_SWING_TIP_X;
            sv2.vy = G1_PIPE_OFS_Y;
            sv2.vz = 0;
            birkin_g1_get_pipe_matrix((BirkinG1Work *)actor, &mat);
            hit = 0;
            if (actor_offset_within_xz_dist(&mat, &g_player_pos, G1_PIPE_SWING_HIT_RAD_U, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mat, &g_player_pos, G1_PIPE_SWING_HIT_RAD_U, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 &&((BirkinG1CounterGameState *)g_game_state)->game_block.player_invuln_flg == 0) {
                s32 ang = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_x.h.lo, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_z.h.lo);
                s16 dir = ang - ANGLE_90;
                s32 diff = ((((BirkinG1CounterGameState *)g_game_state)->game_block.player_rot_y - dir) + ANGLE_90) & ANGLE_MASK;
                u8 back = diff < ANGLE_180;
                if (actor->swing_hit_flg != 0) {
                    back = diff >= ANGLE_180;
                    dir = ang - ANGLE_270;
                }
                pl_apply_damage(G1_SWING_DAMAGE, 1);
                g_player_state_word = ((back + 4) << G1_STATE_SUB_SHIFT) + RE2_RTN_DAMAGE_0;
                if (back == 0) {
                    ((BirkinG1CounterGameState *)g_game_state)->game_block.player_rot_y = dir + ANGLE_180;
                }
                F5_PTR_SET(((BirkinG1CounterGameState *)g_game_state)->game_block.player_grabber_actor, void, actor);
                ((BirkinG1CounterGameState *)g_game_state)->game_block.player_invuln_flg |= G1_INVULN_FLG;
                ((BirkinG1CounterGameState *)g_game_state)->game_block.player_grapple_anim_a = actor->grapple_anim_a;
                ((BirkinG1CounterGameState *)g_game_state)->game_block.player_grapple_anim_b = actor->grapple_anim_b;
                sndmgr_queue_actor_sfx(6, actor);
            }
        }
        break;
    }
}

void birkin_g1_event(BirkinG1Work *actor) {
    F5_FPTR_LOAD(&(&k_birkin_g1_event_grab_tbl)[actor->state.b.b1], BirkinG1VoidFn)();
}

void birkin_g1_stub_b(void) {
}

void birkin_g1_stub_c(void) {
}

void birkin_g1_player_grab_update(BirkinG1Work *actor) {
    F5_FPTR_LOAD(&(&k_birkin_g1_event_grab_tbl)[actor->state.b.b1], BirkinG1VoidFn)();
}

void birkin_g1_player_hit_knockback(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->state.b.b2) {
    case G1_PL_KNOCKBACK_INIT:
        actor->state.b.b2 = 1;
        actor->anim_cmd.w = (actor->state.b.b1 << G1_ANIM_ID_SHIFT) + G1_ANIM_FLAGS_STD;
        ((BirkinG1PlayerHitGameState *)g_game_state)->event_flags |= G1_GAME_EVENT_LOCK_FLG;
        actor->room_flags = 1;
        actor->invuln_timer |= G1_INVULN_FLG;
        if (actor->state.b.b1 == 0) {
            sndmgr_queue_sfx_3d(G1_SFX_PL_HIT_A, &actor->pos_x);
        } else {
            sndmgr_queue_sfx_3d(G1_SFX_PL_HIT_B, &actor->pos_x);
        }
    case G1_PL_KNOCKBACK_PLAY:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_4X) != 0) {
            actor->state.w = RE2_RTN_MOVE_0;
            actor->room_flags = 0;
            actor->invuln_timer &= G1_INVULN_CLEAR_MASK;
            ((BirkinG1PlayerHitGameState *)g_game_state)->event_flags &= ~G1_GAME_EVENT_LOCK_FLG;
        }
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void birkin_g1_player_slam_slide(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->state.b.b2) {
    case G1_PL_SLIDE_INIT: {
        actor->anim_cmd.w = G1_ANIM_PL_SLIDE_A;
        actor->state.b.b2 = 1;
        actor->vel_x.s = G1_PL_SLIDE_VEL_INIT;
        actor->vel_z = 0;
        ((BirkinG1PlayerSlideGameState *)g_game_state)->event_flags |= G1_GAME_EVENT_LOCK_FLG;
        actor->room_flags = 1;
        actor->invuln_timer |= G1_INVULN_FLG;
        sndmgr_queue_sfx_3d(G1_SFX_PL_HIT_B, &actor->pos_x);
    }
    case G1_PL_SLIDE_FLY:
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_4X);
        actor->vel_x.s -= G1_PL_SLIDE_VEL_DEC;
        if (actor->vel_x.s < G1_PL_SLIDE_VEL_MIN) {
            actor->vel_x.s = G1_PL_SLIDE_VEL_MIN;
        }
        break;
    case G1_PL_SLIDE_LAND_INIT:
        actor->anim_cmd.w = G1_ANIM_PL_SLIDE_B;
        actor->state.b.b2 = 3;
    case G1_PL_SLIDE_LAND:
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_4X);
        actor->vel_x.s -= G1_PL_SLIDE_VEL_STOP_DEC;
        if (actor->vel_x.s < 0) {
            actor->vel_x.s = 0;
        }
        break;
    case G1_PL_SLIDE_RECOVER:
        actor->state.w = RE2_RTN_MOVE_0;
        actor->room_flags = 1;
        actor->invuln_timer &= G1_INVULN_CLEAR_MASK;
        ((BirkinG1PlayerSlideGameState *)g_game_state)->event_flags &= ~G1_GAME_EVENT_LOCK_FLG;
        break;
    }
    actor_apply_local_vel_xz(actor, ANGLE_180);
}

void birkin_g1_player_death_update(BirkinG1Work *actor) {
    F5_FPTR_LOAD(&(&k_birkin_g1_pl_death_tbl)[actor->state.b.b1], BirkinG1VoidFn)();
}

void birkin_g1_player_smash_death(BirkinG1PlayerDeathActor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1DeathBloodPart *p;

    switch (actor->step) {
        case G1_PL_SMASH_DEATH_INIT:
            actor->anim_cmd.word = G1_ANIM_PL_SMASH_DEATH;
            actor->step = 1;
            ((BirkinG1PlayerDeathGameState *)g_game_state)->event_flags |= G1_GAME_EVENT_LOCK_FLG;
            actor->room_flags = 1;
            actor->invuln_timer |= G1_INVULN_FLG;
            ((BirkinG1PlayerDeathGameState *)g_game_state)->player_hp_state = -1;
            esp_spawn_basic(G1_ESP_SMASH_BLOOD, actor->rot_y, F5_PTR_GET(actor->parts, BirkinG1DeathBloodPart)[8].world_mtx_raw, 0);
            sndmgr_queue_sfx_3d(G1_SFX_PL_SMASH_A, actor->pos);
            pad_rumble_add_small(2, 0);
            pad_rumble_add_large(G1_RUMBLE_SMASH_INIT_DUR, G1_RUMBLE_SMASH_HEAVY, 0);
            pad_rumble_add_ramp(G1_RUMBLE_SMASH_RAMP1_DUR, G1_RUMBLE_SMASH_HEAVY, G1_RUMBLE_SMASH_RAMP1_END, G1_RUMBLE_SMASH_RAMP1_DELAY);
            pad_rumble_add_small(2, G1_RUMBLE_SMASH_PULSE1_DELAY);
            pad_rumble_add_small(3, G1_RUMBLE_SMASH_PULSE2_DELAY);
            pad_rumble_add_small(3, G1_RUMBLE_SMASH_PULSE3_DELAY);
            pad_rumble_add_small(8, G1_RUMBLE_SMASH_PULSE4_DELAY);
            pad_rumble_add_large(G1_RUMBLE_SMASH_MID_DUR, G1_RUMBLE_SMASH_MED, G1_RUMBLE_SMASH_MID_DELAY);
            pad_rumble_add_ramp(G1_RUMBLE_SMASH_MID_DUR, G1_RUMBLE_SMASH_MED, 0, G1_RUMBLE_SMASH_RAMP2_DELAY);
            pad_rumble_add_large(5, G1_RUMBLE_SMASH_HEAVY, G1_RUMBLE_SMASH_DELAY_A);
            pad_rumble_add_ramp(G1_RUMBLE_SMASH_FINAL_DUR, G1_RUMBLE_SMASH_HEAVY, 0, G1_RUMBLE_SMASH_DELAY_B);
        case G1_PL_SMASH_DEATH_PLAY:
            if (actor->anim_cmd.bytes.b1 == G1_PL_DEATH_SFX_FRAME) {
                sndmgr_queue_sfx_3d(G1_SFX_PL_SMASH_B, actor->pos);
            }
            if (actor->anim_cmd.bytes.b1 < G1_PL_DEATH_BLOOD_END_FRAME) {
                p = &F5_PTR_GET(actor->parts, BirkinG1DeathBloodPart)[0];
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | G1_ESP_SCALE_BASE, actor->rot_y, p->world_mtx_raw, 0);
                p = &F5_PTR_GET(actor->parts, BirkinG1DeathBloodPart)[0];
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | G1_ESP_SCALE_BASE, actor->rot_y, p[8].world_mtx_raw, 0);
            }
            if (actor->anim_cmd.bytes.b1 == 5) {
                p = &F5_PTR_GET(actor->parts, BirkinG1DeathBloodPart)[8];
                p->flags |= G1_PART_BLOOD_STAIN_FLG;
                p->blood_delay = G1_PL_BLOOD_DELAY_A;
                p->blood_color = G1_PL_BLOOD_COL_A;
                p = &F5_PTR_GET(actor->parts, BirkinG1DeathBloodPart)[0];
                p->blood_delay = G1_PL_BLOOD_DELAY_B;
                p->blood_color = G1_PL_BLOOD_COL_B;
                p->flags |= G1_PART_BLOOD_STAIN_FLG;
            }
            if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), G1_ANIM_SPD_4X) != 0) {
                actor->step = 2;
                actor->flags |= 2;
            }
            break;
        case G1_PL_SMASH_DEATH_DONE:
            break;
    }
}

void birkin_g1_update_eyeball_uv(void *actor, void *eye_part) {
    s16 old_x = g_birkin_g1_eye_uv_acc_x;
    s16 old_y = g_birkin_g1_eye_uv_acc_y;
    BirkinG1EyeUvPolyIds c7 = k_birkin_g1_eye_uv_poly_ids;
    BirkinG1EyeAllPolyIds c15 = *(BirkinG1EyeAllPolyIds *)k_birkin_g1_eye_poly_ids;
    s32 v;
    s16 dx, dy;

    if (g_birkin_g1_eye_uv_x > g_birkin_g1_eye_uv_target_x) {
        g_birkin_g1_eye_uv_acc_x = -1;
    }
    if (g_birkin_g1_eye_uv_x < g_birkin_g1_eye_uv_target_x) {
        g_birkin_g1_eye_uv_acc_x = 1;
    }
    if (g_birkin_g1_eye_uv_y > g_birkin_g1_eye_uv_target_y) {
        g_birkin_g1_eye_uv_acc_y = -1;
    }
    if (g_birkin_g1_eye_uv_y < g_birkin_g1_eye_uv_target_y) {
        g_birkin_g1_eye_uv_acc_y = 1;
    }
    if (-g_birkin_g1_eye_uv_acc_x == old_x) {
        g_birkin_g1_eye_uv_vel_x.s = (g_birkin_g1_eye_uv_vel_x.s * 2) / 3;
    }
    if (-g_birkin_g1_eye_uv_acc_y == old_y) {
        g_birkin_g1_eye_uv_vel_y.s = (g_birkin_g1_eye_uv_vel_y.s * 2) / 3;
    }
    if (g_birkin_g1_eye_uv_x == g_birkin_g1_eye_uv_target_x) {
        v = g_birkin_g1_eye_uv_vel_x.s;
        if (v < 0) v = -v;
        if (v < 3) {
            g_birkin_g1_eye_uv_x = g_birkin_g1_eye_uv_target_x;
            g_birkin_g1_eye_uv_acc_x = 0;
            g_birkin_g1_eye_uv_vel_x.s = 0;
        }
    }
    if (g_birkin_g1_eye_uv_y == g_birkin_g1_eye_uv_target_y) {
        v = g_birkin_g1_eye_uv_vel_y.s;
        if (v < 0) v = -v;
        if (v < 3) {
            g_birkin_g1_eye_uv_y = g_birkin_g1_eye_uv_target_y;
            g_birkin_g1_eye_uv_acc_y = 0;
            g_birkin_g1_eye_uv_vel_y.s = 0;
        }
    }
    old_x = g_birkin_g1_eye_uv_x;
    old_y = g_birkin_g1_eye_uv_y;
    g_birkin_g1_eye_uv_vel_x.s += g_birkin_g1_eye_uv_acc_x;
    g_birkin_g1_eye_uv_vel_y.s += g_birkin_g1_eye_uv_acc_y;
    g_birkin_g1_eye_uv_x += g_birkin_g1_eye_uv_vel_x.b.lo;
    g_birkin_g1_eye_uv_y += g_birkin_g1_eye_uv_vel_y.b.lo;
    if (g_birkin_g1_eye_uv_x > G1_EYE_UV_CLAMP_MAX) {
        g_birkin_g1_eye_uv_x = G1_EYE_UV_CLAMP_MAX;
    }
    if (g_birkin_g1_eye_uv_x < -G1_EYE_UV_CLAMP_MIN) {
        g_birkin_g1_eye_uv_x = -G1_EYE_UV_CLAMP_MIN;
    }
    if (g_birkin_g1_eye_uv_y > G1_EYE_UV_CLAMP_MAX) {
        g_birkin_g1_eye_uv_y = G1_EYE_UV_CLAMP_MAX;
    }
    if (g_birkin_g1_eye_uv_y < -G1_EYE_UV_CLAMP_MIN) {
        g_birkin_g1_eye_uv_y = -G1_EYE_UV_CLAMP_MIN;
    }
    dx = g_birkin_g1_eye_uv_x - old_x;
    dy = g_birkin_g1_eye_uv_y - old_y;
    actor_scroll_part_tex_uv(eye_part, dy, dx, g_em_eyeball_tex_slot);
}

void birkin_g1_step_face_anim(BirkinG1Work *actor, void *head_part, BirkinG1FaceAnimKey *anim_keys) {
    BirkinG1FacePolyGrpA poly_grp_a = k_birkin_g1_face_poly_grp_a;
    BirkinG1FacePolyGrpB poly_grp_b = k_birkin_g1_face_poly_grp_b;
    BirkinG1FacePolyGrpC poly_grp_c = k_birkin_g1_face_poly_grp_c;
    u8 pose_id;
    u8 duration;
    BirkinG1FaceAnimKey *key;

    key = F5_PTR(BirkinG1FaceAnimKey, (u32)(actor->face_anim_idx * sizeof(BirkinG1FaceAnimKey)) + F5_PTR_ADDR(anim_keys));
    pose_id = key->pose;
    if (pose_id != INVALID_IDX_U8) {
        duration = key->duration;
        if (duration == INVALID_IDX_U8) {
            actor->face_anim_timer = 0U;
            actor->face_anim_idx = 0U;
            return;
        }
        if (actor->face_anim_timer != 0) {
            actor->face_anim_timer -= 1;
            return;
        }
        actor->face_anim_timer = duration;
        actor->face_anim_pose = pose_id;
        actor->face_anim_idx += 1;
    }
}

void birkin_g1_update_eyelid_morph(BirkinG1Work *actor, void *eye_part) {
    F5_FPTR_GET(k_birkin_g1_eyelid_morph_tbl[actor->eyelid_state], k_birkin_g1_eyelid_morph_tbl_PcFn)(actor);
}

void birkin_g1_eyelid_idle(void) {
}

void birkin_g1_eyelid_blink(BirkinG1Work *actor, BirkinG1Part *eye_part) {
    BirkinG1MorphWeights *p;

    switch (actor->eyelid_step) {
    case G1_EYELID_BLINK_CLOSE:
        F5_PTR_GET(eye_part->morph, BirkinG1MorphWeights)->weight_b.u += G1_EYELID_STEP_OPEN;
        if (F5_PTR_GET(eye_part->morph, BirkinG1MorphWeights)->weight_b.s >= G1_MORPH_MAX_EXCL) {
            F5_PTR_GET(eye_part->morph, BirkinG1MorphWeights)->weight_b.u = FX_ONE;
            actor->eyelid_step = 1;
            actor->eyelid_speed = 0;
            g_birkin_g1_eye_uv_target_y = G1_EYE_UV_RAND_HALF - ((u32)(actor_rand_u8() & BYTE_MASK) % G1_EYE_UV_RAND_SPAN_U);
            g_birkin_g1_eye_uv_target_x = G1_EYE_UV_RAND_HALF - ((u32)(actor_rand_u8() & BYTE_MASK) % G1_EYE_UV_RAND_SPAN_U);
        }
        break;
    case G1_EYELID_BLINK_OPEN:
        p = F5_PTR_GET(eye_part->morph, BirkinG1MorphWeights);
        p->weight_b.u -= actor->eyelid_speed;
        actor->eyelid_speed += G1_EYELID_SPEED_STEP;
        if (F5_PTR_GET(eye_part->morph, BirkinG1MorphWeights)->weight_b.s < 0) {
            F5_PTR_GET(eye_part->morph, BirkinG1MorphWeights)->weight_b.u = 0;
            actor->eyelid_state = 0;
            actor->eyelid_step = 0;
            g_birkin_g1_eye_uv_target_y = 0;
            g_birkin_g1_eye_uv_target_x = 0;
        }
        break;
    }
    morph_anim_eval_part_and_bones(actor, eye_part);
}

void birkin_g1_eyelid_twitch(BirkinG1Work *actor, BirkinG1Part *eye_part) {
    BirkinG1MorphWeights *p;

    switch (actor->eyelid_step) {
    case G1_EYELID_TWITCH_CLOSE:
        F5_PTR_GET(eye_part->morph, BirkinG1MorphWeights)->weight_b.u += G1_EYELID_STEP_OPEN;
        if (F5_PTR_GET(eye_part->morph, BirkinG1MorphWeights)->weight_b.s >= G1_EYELID_TWITCH_MAX_EXCL) {
            F5_PTR_GET(eye_part->morph, BirkinG1MorphWeights)->weight_b.u = G1_EYELID_TWITCH_MAX;
            actor->eyelid_step = 1;
            actor->eyelid_speed = 0;
            actor->eyelid_counter = 3;
        }
        break;
    case G1_EYELID_TWITCH_OPEN:
        p = F5_PTR_GET(eye_part->morph, BirkinG1MorphWeights);
        p->weight_b.u -= G1_EYELID_TWITCH_STEP;
        actor->eyelid_speed += G1_EYELID_SPEED_STEP;
        if (--actor->eyelid_counter == -1) {
            actor->eyelid_counter = 3;
            actor->eyelid_step = 2;
        }
        break;
    case G1_EYELID_TWITCH_SHUT:
        p = F5_PTR_GET(eye_part->morph, BirkinG1MorphWeights);
        p->weight_b.u += G1_EYELID_TWITCH_STEP;
        actor->eyelid_speed -= G1_EYELID_SPEED_STEP;
        if (--actor->eyelid_counter == -1) {
            actor->eyelid_counter = 3;
            actor->eyelid_step = 1;
        }
        break;
    }
    g_birkin_g1_eye_uv_target_y = G1_EYE_UV_RAND_HALF - ((u32)(actor_rand_u8() & BYTE_MASK) % G1_EYE_UV_RAND_SPAN_U);
    g_birkin_g1_eye_uv_target_x = G1_EYE_UV_RAND_HALF - ((u32)(actor_rand_u8() & BYTE_MASK) % G1_EYE_UV_RAND_SPAN_U);
    morph_anim_eval_part_and_bones(actor, eye_part);
}

void birkin_g1_pulse_organ_morph(BirkinG1Work *actor, BirkinG1Part *organ_part) {
    switch (actor->state.b.b1) {
    case G1_ORGAN_PULSE_INIT:
        actor->phase_timer.s = G1_ORGAN_PULSE_INIT_RATE;
        actor->state.b.b1 = 1;
    case G1_ORGAN_PULSE_EXPAND:
        F5_PTR_GET(organ_part->morph, BirkinG1MorphWeights)->weight_a.u -= actor->phase_timer.u;
        F5_PTR_GET(organ_part->morph, BirkinG1MorphWeights)->weight_b.u += actor->phase_timer.u;
        if (F5_PTR_GET(organ_part->morph, BirkinG1MorphWeights)->weight_b.s > G1_ORGAN_PULSE_HI_THRESH) {
            actor->phase_timer.s -= G1_ORGAN_PULSE_HI_STEP;
            if (actor->phase_timer.s < G1_ORGAN_PULSE_HI_MIN) {
                actor->state.b.b1 = 2;
                actor->phase_timer.s = G1_ORGAN_PULSE_HI_MIN;
            }
        } else {
            actor->phase_timer.s += G1_ORGAN_PULSE_HI_STEP;
            if (actor->phase_timer.s > G1_ORGAN_PULSE_HI_MAX) {
                actor->phase_timer.s = G1_ORGAN_PULSE_HI_MAX;
            }
        }
        break;
    case G1_ORGAN_PULSE_CONTRACT:
        F5_PTR_GET(organ_part->morph, BirkinG1MorphWeights)->weight_a.u += actor->phase_timer.u;
        F5_PTR_GET(organ_part->morph, BirkinG1MorphWeights)->weight_b.u -= actor->phase_timer.u;
        if (F5_PTR_GET(organ_part->morph, BirkinG1MorphWeights)->weight_b.s < G1_ORGAN_PULSE_LO_THRESH) {
            actor->phase_timer.s -= G1_ORGAN_PULSE_LO_STEP;
            if (actor->phase_timer.s < G1_ORGAN_PULSE_LO_MIN) {
                actor->state.b.b1 = 1;
                actor->phase_timer.s = G1_ORGAN_PULSE_LO_MAX;
            }
        } else {
            actor->phase_timer.s += G1_ORGAN_PULSE_LO_STEP;
            if (actor->phase_timer.s > G1_ORGAN_PULSE_LO_MAX) {
                actor->phase_timer.s = G1_ORGAN_PULSE_LO_MAX;
            }
        }
        break;
    }
    morph_anim_eval_part_and_bones(actor, organ_part);
}

void birkin_g1_get_pipe_matrix(BirkinG1Work *actor, void *out_mtx) {
    u8 *local_mtx;
    BirkinG1Part *parts;

    local_mtx = actor->local_mtx;
    parts = F5_PTR_GET(actor->parts, BirkinG1Part);
    gte_rot_matrix_yxz(&actor->rot_x, local_mtx);
    gte_comp_matrix_asm(local_mtx, parts[0].local_mtx, out_mtx);
    gte_comp_matrix_asm(out_mtx, parts[1].local_mtx, out_mtx);
    gte_comp_matrix_asm(out_mtx, parts[2].local_mtx, out_mtx);
    gte_comp_matrix_asm(out_mtx, parts[4].local_mtx, out_mtx);
    gte_comp_matrix_asm(out_mtx, parts[5].local_mtx, out_mtx);
    gte_comp_matrix_asm(out_mtx, parts[6].local_mtx, out_mtx);
}
