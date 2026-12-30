/* enemies/em_birkin_g2.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Birkin G2 flags, routine states, animations, combat tuning, and VFX constants */
#define G2_EVENT_FLAG_PAUSE             0x20000000
#define G2_SYS_FLAG_HARD_MODE           0x0020
#define G2_SYS_FLAG_IMPALE_LOCK         0x0100
#define G2_STATUS_FLAG_SPARK_HIT        0x0008
#define G2_STATUS_FLAG_GRAPPLE          0x0040
#define G2_HUD_FLAG_AIMING              0x0004
#define G2_PL_IK_FLAG_HIT               0x12
#define G2_BE_FLAG_ROOF_HIDE_INIT       0x000A
#define G2_BE_FLAG_GRAPPLE_LOCK         0x1000
#define G2_BE_FLAG_INIT_MASK            0x0C000000

#define G2_BOSS_FLAG_NO_FLINCH_ACCUM    0x0001
#define G2_BOSS_FLAG_FLINCH_DECAY       0x0002
#define G2_BOSS_FLAG_LOW_HP_STUN        0x0004
#define G2_BOSS_FLAG_DEAD_LOCK          0x0011
#define G2_BOSS_FLAG_BODY_PULSE         0x0020
#define G2_BOSS_FLAG_CLAW_STAINED       0x0040
#define G2_BOSS_FLAG_SUPER_ARMOR        0x0080
#define G2_BOSS_FLAG_EVOLVED            0x0100
#define G2_BOSS_FLAG_IN_FLINCH          0x0200
#define G2_BOSS_FLAG_CLR_FLINCH_DECAY   0xFFFD
#define G2_BOSS_FLAG_CLR_BODY_PULSE     0xFFDF
#define G2_BOSS_FLAG_CLR_SUPER_ARMOR    0xFF7F
#define G2_BOSS_FLAG_CLR_IN_FLINCH      0xFDFF

#define G2_GRAPPLE_FLAG_LOCK            0x02
#define G2_GRAPPLE_FLAG_CLR_LOCK        0xFD
#define G2_MODE_ID_MASK                 0x0FFF
#define G2_MODE_FLAG_ROOF_HIDDEN        0x4000
#define G2_MODE_ROOF_AMBUSH             2
#define G2_MODE_CEILING_SCENE           3

#define G2_EVENT_MUTATE_START           0x01
#define G2_EVENT_MUTATE_READY           0x02
#define G2_EVENT_MUTATE_JUMP            0x04
#define G2_EVENT_ROOF_TRIGGER           0x10
#define G2_EVENT_ROOF_FINAL             0x20

#define G2_PART_COUNT                   18
#define G2_PART_WORLD_MTX_OFF           0x38
#define G2_PART_FLAG_STAINED            0x0080
#define G2_PART_FLAG_SCALED             0x0400
#define G2_PART_FLAG_MORPH_LOCK         0x0800
#define G2_PART_FLAG_SCALED_MORPH       0x0C00
#define G2_PART_FLAG_HIDDEN             0x4000
#define G2_PART_FLAG_HIDDEN_MORPH       0x4800
#define G2_ANIM_EVT_ATTACK_HIT          0x00030000

/* Packed 4-byte actor routine words */
#define G2_RTN_ROOF_HIDE                RE2_BE4(0x01000200)
#define G2_RTN_STALK                    RE2_BE4(0x01030000)
#define G2_RTN_GRAB_IMPALE              RE2_BE4(0x01040000)
#define G2_RTN_BACKSTEP                 RE2_BE4(0x01050000)
#define G2_RTN_EVOLVE_RAGE              RE2_BE4(0x01060000)
#define G2_RTN_FAST_CLAW                RE2_BE4(0x01080000)
#define G2_PL_RTN_SLASH_KNOCKBACK       RE2_BE4(0x02020000)
#define G2_PL_RTN_GRABBED               RE2_BE4(0x05000000)
#define G2_PL_RTN_IMPALE_DEATH          RE2_BE4(0x06000000)

/* Animation sequence words and playback step speeds */
#define G2_ANIM_IDLE                    RE2_BE4(0x00001F00)
#define G2_ANIM_WALK_P1                 RE2_BE4(0x01001F00)
#define G2_ANIM_WALK_P2                 RE2_BE4(0x02001F00)
#define G2_ANIM_GRAB_REACH              RE2_BE4(0x05000F00)
#define G2_ANIM_CLAW_COMBO_A            RE2_BE4(0x06000F00)
#define G2_ANIM_CLAW_COMBO_B            RE2_BE4(0x07000F00)
#define G2_ANIM_IMPALE                  RE2_BE4(0x09000700)
#define G2_ANIM_LUNGE_SLASH             RE2_BE4(0x09010700)
#define G2_ANIM_DIE_COLLAPSE            RE2_BE4(0x0A000300)
#define G2_ANIM_SLASH_RECOVER           RE2_BE4(0x0B000700)
#define G2_ANIM_FAST_CLAW_BASE          12
#define G2_ANIM_BLEND_SHORT             0x0300
#define G2_ANIM_BLEND_MED               0x0700
#define G2_ANIM_BLEND_LONG              0x0F00
#define G2_ANIM_BLEND_HOLD              RE2_BE4(0xFF00)
#define G2_ANIM_EVOLVE_RAGE             RE2_BE4(0x0E000F00)
#define G2_ANIM_MUTATE_JUMP             RE2_BE4(0x0F000000)
#define G2_ANIM_ROOF_DESCEND            RE2_BE4(0x10000000)
#define G2_ANIM_ROOF_RETRACT            RE2_BE4(0x11000000)
#define G2_ANIM_ROOF_SWEEP              RE2_BE4(0x12000000)
#define G2_ANIM_MUTATE_BODY             RE2_BE4(0x13000000)
#define G2_ANIM_MUTATE_HEAD             RE2_BE4(0x14000F00)
#define G2_ANIM_MUTATE_ROAR             RE2_BE4(0x15000F00)
#define G2_ANIM_MUTATE_EYE              RE2_BE4(0x16000F00)
#define G2_ANIM_STALK                   RE2_BE4(0x17000F00)
#define G2_ANIM_CEIL_INIT               RE2_BE4(0x00000700)
#define G2_ANIM_CEIL_HOLD               RE2_BE4(0x01000700)
#define G2_ANIM_PL_HELD                 RE2_BE4(0x00000300)
#define G2_ANIM_PL_IMPALE               RE2_BE4(0x00000700)
#define G2_ANIM_STEP_TINY               0x0010
#define G2_ANIM_STEP_WALK               0x0080
#define G2_ANIM_STEP_NORMAL             0x0100
#define G2_ANIM_STEP_DOUBLE             0x0200
#define G2_ANIM_STEP_FAST               0x0400
#define G2_ANIM_STEP_BACKSTEP           RE2_BE4(0x00010080)

/* HP, timers, collision bounds, tint, and stain constants */
#define G2_HP_NORMAL                    700
#define G2_HP_HARD                      600
#define G2_HP_ROOF_EVENT                5000
#define G2_HP_EVOLVE_INVULN             9000
#define G2_HP_EVOLVE_CAP                100
#define G2_HP_SURVIVE_FLOOR             10
#define G2_HP_REGEN_LIMIT               500
#define G2_HP_LOW_STUN_THRESH           200
#define G2_EVOLVE_TIMER_INIT            2000
#define G2_COL_Y_HALF                   1500
#define G2_COL_RADIUS_INIT              900
#define G2_COL_RADIUS_EVOLVED_U         1100U
#define G2_SHADOW_RADIUS_INIT           800
#define G2_SHADOW_INIT_PACKED           0x03200384
#define G2_BG_COL_RADIUS                0x0400
#define G2_HEAD_YAW_HALF_PLUS_ONE       0x0801
#define G2_PART_TINT_DEFAULT            0x00808080
#define G2_PART_TINT_ROOF_ARM           0x00404040
#define G2_PART_TINT_ROOF_HAND          0x00606060
#define G2_STAIN_HEAD_A2                0x20
#define G2_STAIN_HEAD_A4                0x0264
#define G2_STAIN_HEAD_A5                0x0138
#define G2_STAIN_CLAW_RATE              0x40
#define G2_STAIN_CLAW_COLOR             0x30
#define G2_STAIN_EVOLVE_P2_RATE         0x00101030
#define G2_STAIN_EVOLVE_P1_RATE         0x00101040
#define G2_STAIN_EVOLVE_COLOR           0x00101020
#define G2_STAIN_PL_IMPALE_RATE_A       0x30
#define G2_STAIN_PL_IMPALE_RATE_B       0x60
#define G2_STAIN_PL_IMPALE_COLOR        0x00101030
#define G2_SHADOW_BLOOD_POOL_INC        0x00010100
#define G2_SHADOW_BLOOD_RED_MIN         0x10
#define G2_BLOOD_POOL_GROW_FRAMES       210

/* Turn cones, turn speeds, AI distances, hitbox and combat tuning */
#define G2_TURN_CONE_NARROW             0x0270
#define G2_TURN_CONE_IDLE               0x0320
#define G2_TURN_CONE_WALK               0x0338
#define G2_TURN_CONE_WIDE               0x04C8
#define G2_TURN_CONE_SWING              0x0590
#define G2_TURN_CONE_P2_WIDE            0x05F4
#define G2_TURN_SPEED_SLOW              16
#define G2_TURN_SPEED_WALK              32
#define G2_TURN_SPEED_FAST_WALK         48
#define G2_TURN_SPEED_GRAB              64
#define G2_TURN_SPEED_TRACK             128
#define G2_TURN_SPEED_PL_HELD           256
#define G2_DIST_BACKSTEP_U              1500U
#define G2_DIST_BACKSTEP_GRAB_U         2500U
#define G2_DIST_RESUME_WALK_U           2501U
#define G2_DIST_ATTACK_MID_U            3000U
#define G2_DIST_COMBO_ABORT_U           3801U
#define G2_CLAW_HIT_RADIUS_COMBO        1200
#define G2_CLAW_HIT_RADIUS_SHORT        800
#define G2_CLAW_HIT_OFS_Y_LOW           300
#define G2_CLAW_HIT_OFS_Y_MID           400
#define G2_CLAW_HIT_OFS_Y_HIGH          500
#define G2_CLAW_WALL_CHECK_Y            1000
#define G2_CLAW_WALL_CHECK_RAD          600
#define G2_CLAW_WALL_CHECK_H            0x8000
#define G2_CLAW_BLOOD_OFS_XZ            0x0100
#define G2_CLAW_BLOOD_OFS_Y_LONG        0x04E8
#define G2_CLAW_BLOOD_OFS_Y_SHORT       0x0274
#define G2_CLAW_BLOOD_OFS_Y_IMPALE      0x0148
#define G2_WALK_QUAD_VEL_BONUS          20
#define G2_WALK_BLEND_SLOW_THRESH       16
#define G2_BACKSTEP_BLEND_THRESH        21
#define G2_BACKSTEP_TIMER_INIT          40
#define G2_ROOF_INIT_TIMER              60
#define G2_COMBO_SKIP_PL_HP             61
#define G2_COMBO_SKIP_FRAME             15
#define G2_COMBO_TRACK_LEN_U            13U
#define G2_COMBO_CHAIN_FRAME            40
#define G2_COMBO_COOLDOWN               20
#define G2_COMBO_ABORT_COOLDOWN         10
#define G2_DMG_COMBO_SLASH              20
#define G2_DMG_IMPALE_KILL              500
#define G2_RUMBLE_POWER_HIGH            250
#define G2_RUMBLE_POWER_MED             150
#define G2_FIRE_FX_COOLDOWN             45

/* SFX, ESP VFX, mutation sequence, ceiling scene, and eyelid morph constants */
#define G2_SFX_WALK_P2                  9
#define G2_SFX_EVOLVE_ROAR              12
#define G2_SFX_WALK_P1                  13
#define G2_SFX_PL_HELD                  0x04000001
#define G2_SFX_PL_IMPALE                0x04030001

#define G2_ESP_WALL_SPARK               0x01061FA0
#define G2_ESP_GRAB_DUST                0x030B17D0
#define G2_ESP_BLOOD_ALT_BIT            0x00010000
#define G2_ESP_BLOOD_SPRAY_A            0x000217D0
#define G2_ESP_BLOOD_SPRAY_B            0x00020C18
#define G2_ESP_EVOLVE_STEAM             0x000013D0
#define G2_ESP_EVOLVE_BLOOD_A           0x000017B8
#define G2_ESP_EVOLVE_BLOOD_B           0x000117B8
#define G2_ESP_MUTATE_HEAD_BURST        0x00031FA0
#define G2_ESP_MUTATE_CLAW_GROW         0x00140800
#define G2_ESP_FIRE_TYPE                0x05040000
#define G2_ESP_ACID_TYPE                0x040F0000
#define G2_ESP_SPARK_TYPE               0x06000000
#define G2_ESP_IMPALE_BLOOD_ALT         0x00011000
#define G2_ESP_SCALE_448                0x0448
#define G2_ESP_SCALE_830                0x0830
#define G2_ESP_SCALE_C00                0x0C00
#define G2_ESP_SCALE_C18                0x0C18
#define G2_ESP_SCALE_1000               0x1000
#define G2_ESP_SCALE_13E8               0x13E8
#define G2_ESP_SCALE_17D0               0x17D0
#define G2_ESP_SCALE_1BB8               0x1BB8
#define G2_ESP_SCALE_1FA0               0x1FA0
#define G2_ESP_SCALE_2770               0x2770
#define G2_ESP_SCALE_3AF8               0x3AF8
#define G2_ESP_SPRAY_BASE               0x065C
#define G2_ESP_SPRAY_STEP_A             0x24
#define G2_ESP_SPRAY_STEP_B             0x1E
#define G2_SPARK_TORSO_Y_BASE           0xFE28
#define G2_SPARK_JITTER_HALF            0x80
#define G2_SPARK_JITTER_QUARTER         0x40
#define G2_SPARK_JITTER_QUARTER_U       0x40U
#define G2_SPARK_JITTER_HALF_U          0x80U
#define G2_EVOLVE_BLOOD_OFS_X           400
#define G2_EVOLVE_BLOOD_OFS_Y           44
#define G2_EVOLVE_STEAM_OFS_X           300
#define G2_EVOLVE_STEAM_OFS_Y           100
#define G2_EVOLVE_DRIP_X_BASE           0x016C
#define G2_EVOLVE_DRIP_Y_BASE           200
#define G2_EVOLVE_DRIP_Z_NEG            0x00EC
#define G2_DMG_BLOOD_OFS_X_HIGH         200
#define G2_DMG_BLOOD_OFS_X2_HIGH        300
#define G2_DMG_BLOOD_OFS_X_LOW          150
#define G2_DMG_BLOOD_OFS_Y_LOW          700
#define G2_DIE_BLOOD_OFS_X              100
#define G2_DIE_TORSO_BLOOD_Y            0x00D4
#define G2_DIE_PHASE2_START_FRAME       81
#define G2_DIE_PHASE2_LEN_U             28U
#define G2_PL_IMPALE_DROP_FRAME_A       89
#define G2_PL_IMPALE_DROP_FRAME_B       98
#define G2_MUTATE_INIT_TIMER            150
#define G2_MUTATE_MORPH_JITTER          0x3C
#define G2_MUTATE_HEAD_JITTER           0x78
#define G2_MUTATE_CLAW_OFS              100
#define G2_MUTATE_JUMP_VEL_X            200
#define G2_MUTATE_FALL_ACCEL            30
#define G2_MUTATE_LAND_START_Y          0x07CF
#define G2_MUTATE_LAND_SNAP_Y           0x018F
#define G2_CEIL_THRUST_VEL_ACCEL        70
#define G2_CEIL_SHAKE_HALF              16
#define G2_CEIL_HOLD_FRAMES_U           10U
#define G2_EYELID_TWITCH_MAX            0x0C00
#define G2_EYELID_TWITCH_STEP           500
#define G2_EYELID_TIMER_STEP            100

/* Additional combat, animation, mutation, rumble, and eye-UV tuning */
#define G2_FLINCH_DECAY_TICKS           15
#define G2_FLINCH_LOW_HP_ACCUM          50
#define G2_FLINCH_TRIGGER_THRESH        12
#define G2_BODY_PULSE_WEIGHT_SCALE      16
#define G2_BODY_PULSE_EYE_BIT           16
#define G2_EYE_UV_RAND_SPAN             15
#define G2_EYE_UV_RAND_SPAN_U           15U
#define G2_EYE_UV_BLINK_SPAN_U          14U
#define G2_ROOF_PATTERN_ALT_BIT         16
#define G2_RAND_YAW_STEP                16

#define G2_DIST_CLOSE_CHASE             1500
#define G2_DIST_GRAB_RANGE              2500
#define G2_DIST_CLAW_RANGE              3400
#define G2_DIST_STALK_ABORT             5000
#define G2_ATK_CD_GRAB_READY            10
#define G2_ATK_CD_SHORT                 15
#define G2_ATK_CD_SLASH_MISS            30
#define G2_ATK_CD_SLASH_HIT_BASE        10
#define G2_PL_HP_STALK_THRESH           60
#define G2_PL_HP_IMPALE_SURVIVE         21
#define G2_STALK_GRAB_MIN_FRAME         11
#define G2_STALK_ABORT_FRAME            26
#define G2_STALK_FOLLOWUP_END_FRAME     18
#define G2_IMPALE_HOLD_BLEND            15
#define G2_DMG_GRAB_SLASH               15
#define G2_DMG_FAST_CLAW                30
#define G2_SLASH_RECOVER_FRAME          10
#define G2_BACKSTEP_GRAB_TIMER          10

#define G2_EVOLVE_STEAM_FRAME_A         30
#define G2_EVOLVE_STEAM_FRAME_B         35
#define G2_EVOLVE_STEAM_FRAME_C         50
#define G2_EVOLVE_BLOOD_END_FRAME       25
#define G2_EVOLVE_STAIN_P2_FRAME        15
#define G2_EVOLVE_MORPH_P2_START        61
#define G2_EVOLVE_MORPH_P2_END          92
#define G2_EVOLVE_MORPH_STEP_SM         64
#define G2_EVOLVE_MORPH_STEP_LG         128
#define G2_EVOLVE_MORPH_P1_START        21
#define G2_EVOLVE_DRIP_END_FRAME        62
#define G2_EVOLVE_STAIN_P1_FRAME        40

#define G2_ROOF_REPOS_TIMER_BASE        15
#define G2_ROOF_READY_TIMER             10
#define G2_ROOF_DESCEND_END_FRAME       10
#define G2_ROOF_DESCEND_STEP_Y          300
#define G2_ROOF_SWEEP_TIMER             20
#define G2_ROOF_SWEEP_TRACK_START       21
#define G2_ROOF_SWEEP_TRACK_END         34
#define G2_ROOF_SWEEP_HIT_RADIUS        500
#define G2_ROOF_FINAL_RETRACT_STEP_Y    10

#define G2_MUTATE_BODY_SEG1_BASE        10
#define G2_MUTATE_BODY_SEG1_END         35
#define G2_MUTATE_BODY_SEG2_START       36
#define G2_MUTATE_BODY_SEG2_END         60
#define G2_MUTATE_BODY_SEG3_START       61
#define G2_MUTATE_BODY_SEG3_END         75
#define G2_MUTATE_BODY_SEG4_START       76
#define G2_MUTATE_HEAD_BLEND            15
#define G2_MUTATE_HEAD_MORPH_BASE       30
#define G2_MUTATE_HEAD_MORPH_START      31
#define G2_MUTATE_HEAD_BURST_TIME       41
#define G2_MUTATE_HEAD_GROW_BASE        45
#define G2_MUTATE_HEAD_GROW_START       46
#define G2_MUTATE_EYE_LOOK_A_TIME       20
#define G2_MUTATE_EYE_LOOK_B_TIME       30
#define G2_MUTATE_EYE_DONE_TIME         46
#define G2_MUTATE_EYE_OPEN_RATE         16
#define G2_MUTATE_CLAW_A_BASE           15
#define G2_MUTATE_CLAW_A_START          16
#define G2_MUTATE_CLAW_B_BASE           20
#define G2_MUTATE_CLAW_B_START          21
#define G2_MUTATE_CLAW_C_BASE           40
#define G2_MUTATE_CLAW_C_START          41
#define G2_MUTATE_WAIT_CREEP_TIME       31
#define G2_MUTATE_LAND_SLIDE_END        12

#define G2_CEIL_SHOW_ARM_FRAME          17
#define G2_CEIL_SHOW_HAND_FRAME         14
#define G2_CEIL_SHOW_CLAW_FRAME         11
#define G2_CEIL_THRUST_ACCEL_FRAME_U    11U
#define G2_CEIL_HIDE_ARM_FRAME          25
#define G2_CEIL_HIDE_HAND_FRAME         30

#define G2_SPRAY_ORIGIN_STEP_X          100
#define G2_SPRAY_ORIGIN_OFS_Y           200
#define G2_SPRAY_TRAIL_STEP_X           100
#define G2_SPRAY_TRAIL_STEP_Y           500
#define G2_SPRAY_MAX_STEPS              17
#define G2_FLINCH_CANCEL_FRAME          15
#define G2_DIE_PHASE1_END_FRAME_U       15U

#define G2_RUMBLE_POWER_LOW             120
#define G2_RUMBLE_GRAB_DUR              15
#define G2_RUMBLE_IMPALE_INIT_S_DUR     30
#define G2_RUMBLE_IMPALE_INIT_L_DUR     15
#define G2_RUMBLE_IMPALE_INIT_L_DLY     15
#define G2_PL_IMPALE_PIERCE_FRAME       10
#define G2_RUMBLE_IMPALE_PIERCE_DUR     10
#define G2_RUMBLE_IMPALE_RAMP_DUR       30
#define G2_RUMBLE_IMPALE_HOLD_MAG       110
#define G2_RUMBLE_IMPALE_RAMP_DLY       10
#define G2_RUMBLE_IMPALE_HOLD_DUR       40
#define G2_RUMBLE_IMPALE_HOLD_DLY       40
#define G2_RUMBLE_IMPALE_PULSE_1_DLY    10
#define G2_RUMBLE_IMPALE_PULSE_2_DLY    20
#define G2_RUMBLE_IMPALE_PULSE_3_DLY    25
#define G2_RUMBLE_IMPALE_PULSE_4_DLY    30
#define G2_RUMBLE_IMPALE_PULSE_5_DLY    35
#define G2_RUMBLE_IMPALE_PULSE_6_DLY    40
#define G2_RUMBLE_IMPALE_PULSE_7_DLY    55
#define G2_RUMBLE_IMPALE_PULSE_8_DLY    70
#define G2_PL_IMPALE_BLOOD_OFS_X        200
#define G2_RUMBLE_IMPALE_DROP_DUR       60
#define G2_PL_IMPALE_POST_WAIT          30

#define G2_EYE_POLY_REF_B               46
#define G2_EYE_POLY_REF_C               54
#define G2_EYE_UV_POLY_0                14
#define G2_EYE_UV_POLY_1                23
#define G2_EYE_UV_POLY_2                26
#define G2_EYE_UV_POLY_3                28
#define G2_EYE_UV_POLY_4                29
#define G2_EYE_UV_POLY_5                30
#define G2_EYE_UV_POLY_6                31
#define G2_EYE_UV_POLY_7                32
#define G2_EYE_UV_POLY_8                41
#define G2_EYE_UV_POLY_9                42
#define G2_EYE_UV_POLY_10               43
#define G2_EYE_UV_POLY_11               44
#define G2_EYE_UV_POLY_12               45
#define G2_EYE_UV_POLY_13               46
#define G2_EYE_UV_POLY_14               48

typedef enum BirkinG2IdleStep {
    G2_IDLE_INIT = 0,
    G2_IDLE_ANIM = 1
} BirkinG2IdleStep;

typedef enum BirkinG2WalkStep {
    G2_WALK_INIT = 0,
    G2_WALK_STEP = 1
} BirkinG2WalkStep;

typedef enum BirkinG2ClawComboStep {
    G2_CLAW_COMBO_INIT  = 0,
    G2_CLAW_COMBO_SWING = 1
} BirkinG2ClawComboStep;

typedef enum BirkinG2StalkStep {
    G2_STALK_INIT     = 0,
    G2_STALK_ADVANCE  = 1,
    G2_STALK_FOLLOWUP = 3
} BirkinG2StalkStep;

typedef enum BirkinG2GrabImpaleStep {
    G2_GRAB_INIT        = 0,
    G2_GRAB_REACH       = 1,
    G2_GRAB_IMPALE_INIT = 2,
    G2_GRAB_IMPALE_ANIM = 3,
    G2_GRAB_IMPALE_HOLD = 4,
    G2_GRAB_SLASH_INIT  = 5,
    G2_GRAB_SLASH_SWING = 6
} BirkinG2GrabImpaleStep;

typedef enum BirkinG2BackstepStep {
    G2_BACKSTEP_INIT = 0,
    G2_BACKSTEP_STEP = 1
} BirkinG2BackstepStep;

typedef enum BirkinG2FastClawStep {
    G2_FAST_CLAW_INIT  = 0,
    G2_FAST_CLAW_SWING = 1
} BirkinG2FastClawStep;

typedef enum BirkinG2EvolveStep {
    G2_EVOLVE_INIT = 0,
    G2_EVOLVE_ANIM = 1
} BirkinG2EvolveStep;

typedef enum BirkinG2RoofWaitStep {
    G2_ROOF_WAIT_INIT  = 0,
    G2_ROOF_WAIT_STALK = 1,
    G2_ROOF_WAIT_HIDE  = 2,
    G2_ROOF_WAIT_READY = 3
} BirkinG2RoofWaitStep;

typedef enum BirkinG2RoofSlashStep {
    G2_ROOF_SLASH_INIT         = 0,
    G2_ROOF_SLASH_DESCEND      = 1,
    G2_ROOF_SLASH_SWEEP_INIT   = 2,
    G2_ROOF_SLASH_SWEEP_ANIM   = 3,
    G2_ROOF_SLASH_RETRACT_INIT = 4,
    G2_ROOF_SLASH_RETRACT_ANIM = 5,
    G2_ROOF_SLASH_DONE         = 6,
    G2_ROOF_SLASH_STUN_INIT    = 7,
    G2_ROOF_SLASH_STUN_WAIT    = 8
} BirkinG2RoofSlashStep;

typedef enum BirkinG2MutateDropStep {
    G2_MUTATE_INIT         = 0,
    G2_MUTATE_WAIT_TRIGGER = 1,
    G2_MUTATE_MORPH_BODY   = 2,
    G2_MUTATE_GROW_HEAD    = 3,
    G2_MUTATE_ROAR_ANIM    = 4,
    G2_MUTATE_OPEN_EYE     = 5,
    G2_MUTATE_GROW_CLAWS   = 6,
    G2_MUTATE_WAIT_JUMP    = 7,
    G2_MUTATE_FALL_AIR     = 8,
    G2_MUTATE_LAND_ANIM    = 9,
    G2_MUTATE_DONE         = 10
} BirkinG2MutateDropStep;

typedef enum BirkinG2LungeStep {
    G2_LUNGE_INIT  = 0,
    G2_LUNGE_SWING = 1
} BirkinG2LungeStep;

typedef enum BirkinG2CeilingSceneStep {
    G2_CEIL_WAIT_TRIGGER = 0,
    G2_CEIL_THRUST_IN    = 1,
    G2_CEIL_SHAKE_HOLD   = 2,
    G2_CEIL_PULL_OUT     = 3,
    G2_CEIL_HIDE_RESET   = 4
} BirkinG2CeilingSceneStep;

typedef enum BirkinG2BloodSprayState {
    G2_SPRAY_IDLE  = 0,
    G2_SPRAY_START = 1,
    G2_SPRAY_EMIT  = 2
} BirkinG2BloodSprayState;

typedef enum BirkinG2FlinchStep {
    G2_FLINCH_INIT = 0,
    G2_FLINCH_ANIM = 1
} BirkinG2FlinchStep;

typedef enum BirkinG2DieStep {
    G2_DIE_INIT          = 0,
    G2_DIE_COLLAPSE_ANIM = 1,
    G2_DIE_BLOOD_POOL    = 2
} BirkinG2DieStep;

typedef enum BirkinG2PlayerHeldStep {
    G2_PL_HELD_INIT = 0,
    G2_PL_HELD_LOOP = 1
} BirkinG2PlayerHeldStep;

typedef enum BirkinG2PlayerImpaleStep {
    G2_PL_IMPALE_INIT      = 0,
    G2_PL_IMPALE_ANIM      = 1,
    G2_PL_IMPALE_WAIT_INIT = 2,
    G2_PL_IMPALE_WAIT      = 3,
    G2_PL_IMPALE_DONE      = 4
} BirkinG2PlayerImpaleStep;

typedef enum BirkinG2EyelidBlinkStep {
    G2_BLINK_CLOSE = 0,
    G2_BLINK_OPEN  = 1
} BirkinG2EyelidBlinkStep;

typedef enum BirkinG2EyelidTwitchStep {
    G2_TWITCH_CLOSE      = 0,
    G2_TWITCH_OPEN_STEP  = 1,
    G2_TWITCH_CLOSE_STEP = 2
} BirkinG2EyelidTwitchStep;

typedef struct {
    s32 w[4];
} BirkinG2Vec4s32;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef union {
    s32 w;
    u32 uw;
    struct {
        RE2_BE_PAIR(s16 hi, s16 lo);
    } s;
    struct {
        RE2_BE_PAIR(s16 hi, u16 lo);
    } u;
} BirkinG2Split32;
typedef void (*BirkinG2PlayerCbFn)(void *);
typedef struct {
    u8 b[15];
} BirkinG2EyePolyIds;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u32 w;
} BirkinG2WordWrap;
typedef struct {
    s32 m[8];
} BirkinG2GrabMatrix;
typedef struct { s16 a; s16 b; } BirkinG2Pos16;
typedef struct {
    s16 x;
    s16 z;
} BirkinG2XZPair;
typedef union {
    s16 full;
    struct {
        RE2_BE_PAIR(s8 hi, s8 lo);
    } bytes;
} BirkinG2EyeUvVel;
typedef struct {
    u32 flags;
    u8 pad_04[4];
    union {
        u8 part_mat[0x50];
        struct {
            u8 local_mtx[0x30];
            union {
                MATRIX mtx;
                BirkinG2GrabMatrix raw_mtx;
                struct {
                    u8 rot[0x14];
                    BirkinG2Split32 tx;
                    BirkinG2Split32 ty;
                    BirkinG2Split32 tz;
                } tr;
            } world;
        } s;
    } xform;
    u8 rot_x_bytes[2];
    u16 rot_y;
    u8 pad_5C[4];
    s32 color;
    u8 pad_64[0xBC];
    RE2_PTR_CELL(Re2MorphWork) morph_weights;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad_12A[6];
    union {
        struct {
            s32 rate;
            s32 color;
        } w;
        struct {
            u32 rate;
            u32 color;
        } uw;
        struct {
            s16 a0;
            s16 a1;
            s16 a2;
            s16 a3;
            s16 a4;
            s16 a5;
        } h;
    } stain;
    u8 pad_13C[0x3C];
} BirkinG2ModelPart;
typedef struct {
    u8 pad_a[4];
    u16 width;
    u16 height;
    u8 pad_b[6];
    s8 active;
    u8 pad_c[9];
    union {
        u32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            s8 mode;
        } bytes;
    } color_a;
    u8 pad_d[0x24];
    union {
        u32 word;
        struct {
            u8 r;
            u8 g;
            u8 b;
            u8 a;
        } bytes;
    } color_b;
} BirkinG2ShadowSlot;
typedef struct {
    u32 flags;
    union {
        s32 s;
        u32 u;
        struct { u8 main; u8 sub; u8 phase; u8 step; } b;
        struct { s8 smain; s8 ssub; s8 sphase; s8 sstep; } sb;
    } state;
    u8 actor_id;
    u8 pad_09[0x0B];
    u8 rot_mtx[0x14];
    BirkinG2Split32 pos_x;
    s32 pos_y;
    BirkinG2Split32 pos_z;
    u8 pad_34[0x30];
    s16 rot_x;
    Re2I16 yaw;
    u8 pad_68[0xC4];
    Re2I16 col_rx0;
    Re2I16 col_rz0;
    s16 col_cx;
    s16 col_cz;
    s16 col_ymin;
    Re2I16 col_rx1;
    Re2I16 col_rz1;
    s16 col_ymax;
    u8 pad_13C[0x68];
    s32 anim_chunk_ptr;
    u8 pad_1A8[2];
    Re2I16 mode_flags;
    u8 pad_1AC[0x34];
    Re2I16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad_1E6[2];
    union {
        s32 w;
        u32 uw;
        struct { u8 id; u8 frame; u8 blend; u8 mode; } b;
        struct { s8 sid; s8 sframe; s8 sblend; s8 smode; } sb;
    } anim;
    u8 pad_1EC;
    s8 anim_aux_a;
    s8 anim_aux_b;
    s8 anim_aux_c;
    u8 pad_1F0[2];
    Re2I16 hp;
    Re2I16 timer;
    Re2I16 aux_counter;
    u8 pad_1F8[0x0E];
    Re2I8 blood_timer;
    Re2I8 phase_flags;
    RE2_PTR_CELL(BirkinG2ShadowSlot) shadow;
    u8 pad_20C[8];
    RE2_PTR_CELL(u32) anim_event_flags;
    s32 anim_delta_ptr;
    u8 pad_21C[8];
    s32 grapple_data_a;
    s32 grapple_data_b;
    s32 ceil_anim_a;
    s32 ceil_anim_b;
    RE2_PTR_CELL(BirkinG2ModelPart) parts;
    u8 pad_238[0x18];
    RE2_PTR_CELL(void) target_actor;
    u8 pad_254[8];
    Re2I8 grapple_flags;
    s8 hit_zone_count;
    u8 pad_25E[2];
    s16 dest_x;
    s16 dest_z;
    s16 rot_ofs_x;
    u8 pad_266[2];
    s16 rot_ofs_y;
    u8 pad_26A[2];
    s16 rot_ofs_z;
    u8 hit_part_idx;
    Re2I8 invuln_flags;
    u16 event_flags;
    u8 pad_272[0x12];
    s32 ai_mode;
    u8 pad_288[2];
    s16 shadow_radius;
    u32 target_dist;
    u8 pad_290[8];
    s32 saved_state;
    u8 pad_29C[0x18];
    Re2I8 flinch_decay_timer;
    Re2I8 flinch_accum;
    Re2I8 attack_cooldown;
    Re2I8 regen_timer;
    Re2I16 boss_flags;
    s8 pulse_phase;
    s8 eyelid_pad;
    Re2I8 eyelid_mode;
    Re2I8 eyelid_step;
    u16 eyelid_timer;
    Re2I16 evolve_timer;
    s8 init_2c2;
    u8 roof_pattern_flags;
    Re2I8 rage_count;
    Re2I8 blood_spray_state;
    s8 blood_spray_step;
    u8 pad_2C7;
    u16 blood_spray_yaw;
    u8 fire_fx_cooldown;
} BirkinG2Actor;

extern s32 g_player_actor;
typedef void (*k_birkin_g2_main_state_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_birkin_g2_main_state_tbl_PcFn) k_birkin_g2_main_state_tbl[];
extern s8 g_birkin_g2_eye_uv_target_x;
extern s8 g_birkin_g2_eye_uv_target_y;
extern BirkinG2EyePolyIds k_birkin_g2_eye_poly_ids;
extern s8 g_birkin_g2_eye_uv_x;
extern s8 g_birkin_g2_eye_uv_y;
extern BirkinG2EyeUvVel g_birkin_g2_eye_uv_vel_x;
extern BirkinG2EyeUvVel g_birkin_g2_eye_uv_vel_y;
typedef void (*BirkinG2State3Fn)(void *, s32, s32);
typedef s32 (*BirkinG2ThinkFn)(Re2Actor *);
typedef s32 (*BirkinG2ExecFn)(Re2Actor *, s32, s32);
extern RE2_FPTR_CELL(BirkinG2State3Fn) k_birkin_g2_move_mode_tbl[];
typedef void (*k_birkin_g2_phase1_think_tbl_PcFn)(void *);
extern RE2_FPTR_CELL(k_birkin_g2_phase1_think_tbl_PcFn) k_birkin_g2_phase1_think_tbl[];
typedef void (*k_birkin_g2_phase1_exec_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_birkin_g2_phase1_exec_tbl_PcFn) k_birkin_g2_phase1_exec_tbl[];
typedef void (*k_birkin_g2_phase2_think_tbl_PcFn)(void *);
extern RE2_FPTR_CELL(k_birkin_g2_phase2_think_tbl_PcFn) k_birkin_g2_phase2_think_tbl[];
typedef void (*k_birkin_g2_phase2_exec_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_birkin_g2_phase2_exec_tbl_PcFn) k_birkin_g2_phase2_exec_tbl[];
extern RE2_FPTR_CELL(BirkinG2ThinkFn) k_birkin_g2_roof_think_tbl[];
extern RE2_FPTR_CELL(BirkinG2ExecFn) k_birkin_g2_roof_exec_tbl[];
extern s32 g_sca_query_hit_flags;
extern s32 k_gte_identity_mtx;
extern u8 k_birkin_g2_flinch_weight_tbl[];
extern RE2_FPTR_CELL(BirkinG2State3Fn) k_birkin_g2_event_grab_tbl[];
extern RE2_FPTR_CELL(BirkinG2State3Fn) k_birkin_g2_pl_death_tbl[];
extern s32 g_em_eyeball_tex_slot;
typedef void (*k_birkin_g2_eyelid_morph_tbl_PcFn)(void *, void *);
extern RE2_FPTR_CELL(k_birkin_g2_eyelid_morph_tbl_PcFn) k_birkin_g2_eyelid_morph_tbl[];

extern void actor_trigger_anim_sfx(void *);
extern void ik_calc_head_yaw_offset(void *, s32, s16 *);
extern void col_resolve_actor_all(void *);
extern void col_check_actor_bg(void *, s32);
extern s32 blk_path_update_enemy_route(void *, BirkinG2Vec4s32 *, u8, u8);
extern void shadow_alloc_slot(void *, s32, u32, s32, void *);
extern s32 geom2d_point_in_quad(void *, void *);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern void actor_set_defeated_flag(void *);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void sndmgr_play_footstep_sfx(s32, s32, BirkinG2Actor *);
extern void actor_scroll_part_tex_uv(void *, s32, s32, s32);
extern void gte_comp_matrix_asm(void *, void *, void *);
s32 birkin_g2_stain_claws_blood(void *actor_ptr);
void birkin_g2_spawn_fire_fx(void *actor_ptr);
void birkin_g2_spawn_acid_fx(void *actor_ptr);
void birkin_g2_spawn_grenade_fx(void *actor_ptr);
void birkin_g2_spawn_rocket_fx(void *actor_ptr);
void birkin_g2_spawn_spark_fx(BirkinG2Actor *actor);
void birkin_g2_update_blood_spray(BirkinG2Actor *actor);
void birkin_g2_damage_flinch(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data);
void birkin_g2_die_collapse(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data);
void birkin_g2_player_grab_update(void *player_ptr, s32 anim_bank, s32 anim_data);
void birkin_g2_player_death_update(void *player_ptr, s32 anim_bank, s32 anim_data);
void birkin_g2_update_eyeball_uv(s32 actor_ptr, s32 eye_part_ptr);
void birkin_g2_update_eyelid_morph(void *actor_ptr, void *eye_part_ptr);
void birkin_g2_get_right_claw_matrix(void *actor_ptr, s32 out_mtx);
void birkin_g2_get_left_hand_matrix(void *actor_ptr, s32 out_mtx);

extern u8 g_game_state[];
extern u8 k_birkin_g2_roof_ambush_pts[];
extern s16 g_birkin_g2_eye_uv_acc_x;
extern s16 g_birkin_g2_eye_uv_acc_y;
extern BirkinG2Vec4s32 g_player_pos;
extern u32 g_player_state_word;
extern s8 k_birkin_g2_body_pulse_curve[];
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern s32 actor_offset_within_xz_dist(void *, void *, s32, SVECTOR *);
extern u32 actor_rand_u8(void);
extern u8 actor_same_facing_hemi(void *, void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void morph_anim_eval_part_and_bones(void *, void *);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);

void birkin_g2_update(BirkinG2Actor *actor) {

    s32 pad[2];
    BirkinG2Vec4s32 vec;
    s16 lim[2] = { G2_HP_REGEN_LIMIT, 0 };
    s16 head_yaw_ofs;
    BirkinG2ModelPart *p;
    vec = g_player_pos;
    blk_path_update_enemy_route(actor, &vec, 0, 0);
    if (!(((Re2GameState *)g_game_state)->scenario_flags & G2_EVENT_FLAG_PAUSE)) {
        if (actor->invuln_flags.u & BIT_MASK_7) {
            actor->invuln_flags.u--;
        }
        if (actor->boss_flags.u & G2_BOSS_FLAG_FLINCH_DECAY) {
            actor->flinch_decay_timer.u--;
            if (actor->flinch_decay_timer.u == INVALID_IDX_U8) {
                if (actor->flinch_accum.u != 0) {
                    actor->flinch_accum.u--;
                }
                actor->flinch_decay_timer.u = G2_FLINCH_DECAY_TICKS;
                if (actor->flinch_accum.u == 0) {
                    actor->boss_flags.u &= ~G2_BOSS_FLAG_FLINCH_DECAY;
                }
            }
        }
        if (actor->hp.s < G2_HP_REGEN_LIMIT + 1) {
            if (actor->evolve_timer.u != 0) {
                actor->evolve_timer.u--;
            }
        }
        if (!(((Re2GameState *)g_game_state)->sys_flags & G2_SYS_FLAG_HARD_MODE)) {
            actor->regen_timer.u--;
            if (actor->regen_timer.u == INVALID_IDX_U8 && actor->evolve_timer.u != 0) {
                actor->regen_timer.u = 7;
                if (actor->hp.s > 0 && actor->hp.s < lim[actor->mode_flags.u & 1]) {
                    actor->hp.s++;
                }
            }
        }
        if (actor->attack_cooldown.u != 0) {
            actor->attack_cooldown.u--;
        }
        if (actor->fire_fx_cooldown != 0) {
            actor->fire_fx_cooldown--;
        }
        if (actor->boss_flags.u & G2_BOSS_FLAG_BODY_PULSE) {
            p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[1];
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a = FX_ONE - (k_birkin_g2_body_pulse_curve[actor->pulse_phase] * G2_BODY_PULSE_WEIGHT_SCALE);
            morph_anim_eval_part_and_bones(actor, p);
            p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[2];
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a -= (1 - ((actor->pulse_phase & 1) * 2)) << 7;
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b += (1 - ((actor->pulse_phase & 1) * 2)) << 7;
            morph_anim_eval_part_and_bones(actor, p);
            actor->pulse_phase = (actor->pulse_phase + 1) & BIT_MASK_6;
            if ((actor->pulse_phase) & G2_BODY_PULSE_EYE_BIT) {
                g_birkin_g2_eye_uv_target_x = 7 - ((actor_rand_u8() & BYTE_MASK) % G2_EYE_UV_RAND_SPAN);
                g_birkin_g2_eye_uv_target_y = 7 - ((actor_rand_u8() & BYTE_MASK) % G2_EYE_UV_RAND_SPAN);
            }
        }
        RE2_FPTR_GET(k_birkin_g2_main_state_tbl[actor->state.b.main], k_birkin_g2_main_state_tbl_PcFn)(actor, actor->anim_chunk_ptr, actor->anim_delta_ptr);
        birkin_g2_update_blood_spray((BirkinG2Actor *)actor);
        RE2_PTR_SET(actor->target_actor, void, &g_player_actor);
        ik_calc_head_yaw_offset(actor, actor->yaw.s, &head_yaw_ofs);
        head_yaw_ofs &= ANGLE_MASK;
        if (head_yaw_ofs >= G2_HEAD_YAW_HALF_PLUS_ONE) {
            head_yaw_ofs -= ANGLE_MASK;
        }
        p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[3];
        p->rot_y += head_yaw_ofs;
        gte_rot_matrix_yxz(p->rot_x_bytes, p->xform.part_mat);
        p->rot_y -= head_yaw_ofs;
        birkin_g2_update_eyeball_uv(RE2_PTR_ADDR(actor), RE2_PTR_ADDR(&RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[4]));
        birkin_g2_update_eyelid_morph(actor, &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[4]);
        actor_trigger_anim_sfx(actor);
        col_resolve_actor_all(actor);
        col_check_actor_bg(actor, G2_BG_COL_RADIUS);
    }
}

void birkin_g2_unused_stub(void) {

}

void birkin_g2_init(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {

    s32 pad[2];
    BirkinG2EyePolyIds eye_poly_ids = k_birkin_g2_eye_poly_ids;
    BirkinG2ModelPart *p;
    s32 i;

    actor->state.s = RE2_RTN_MOVE_0;
    actor->hp.s = G2_HP_NORMAL;
    actor->rot_ofs_z = 0;
    actor->rot_ofs_y = 0;
    actor->rot_ofs_x = 0;
    actor->invuln_flags.s = 0;
    if (((Re2GameState *)g_game_state)->sys_flags & G2_SYS_FLAG_HARD_MODE) {
        actor->hp.s = G2_HP_HARD;
    }
    actor->hit_zone_count = 3;
    actor->anim_aux_a = 0;
    actor->anim_aux_b = 0;
    actor->anim_aux_c = 0;
    actor->grapple_flags.s = 0;

    p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[3];
    p->stain.h.a2 = G2_STAIN_HEAD_A2;
    p->stain.h.a3 = G2_STAIN_HEAD_A2;
    p->stain.h.a4 = G2_STAIN_HEAD_A4;
    p->stain.h.a5 = G2_STAIN_HEAD_A5;
    p->stain.h.a0 = 0;
    p->stain.h.a1 = 0;

    actor->regen_timer.s = 5;
    actor->evolve_timer.s = G2_EVOLVE_TIMER_INIT;
    actor->flinch_decay_timer.s = 0;
    actor->flinch_accum.s = 0;
    actor->attack_cooldown.s = 0;
    actor->pulse_phase = 0;
    actor->eyelid_mode.s = 0;
    actor->eyelid_step.s = 0;
    actor->init_2c2 = 0;
    actor->roof_pattern_flags = 0;
    actor->rage_count.s = 0;
    g_birkin_g2_eye_uv_x = 0;
    g_birkin_g2_eye_uv_y = 0;
    g_birkin_g2_eye_uv_vel_x.full = 0;
    g_birkin_g2_eye_uv_vel_y.full = 0;
    g_birkin_g2_eye_uv_acc_x = 0;
    g_birkin_g2_eye_uv_acc_y = 0;
    g_birkin_g2_eye_uv_target_x = 0;
    g_birkin_g2_eye_uv_target_y = 0;
    actor->ai_mode = 1;
    actor->boss_flags.s = 0;
    actor->col_cx = 0;
    actor->col_ymin = -G2_COL_Y_HALF;
    actor->col_rx1.s = G2_COL_RADIUS_INIT;
    actor->col_ymax = G2_COL_Y_HALF;
    actor->shadow_radius = G2_SHADOW_RADIUS_INIT;
    actor->flags |= G2_BE_FLAG_INIT_MASK;
    actor->col_rz1.s = G2_COL_RADIUS_INIT;
    actor->col_rx0.s = G2_COL_RADIUS_INIT;
    actor->col_rz0.s = G2_COL_RADIUS_INIT;
    actor->col_cz = 0;
    actor->anim.w = 0;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL);
    shadow_alloc_slot(&actor->shadow, 0, G2_SHADOW_INIT_PACKED, 0, &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[0].xform.s.world.tr.tx);
    i = G2_PART_COUNT;
    RE2_PTR_SET(((Re2GameState *)g_game_state)->pl_hit_cb_tbl[actor->actor_id - EM_ID_ZOMBIE_COP], void, (void *)birkin_g2_player_grab_update);
    RE2_PTR_SET(((Re2GameState *)g_game_state)->em_pl_death_tbl[actor->actor_id - EM_ID_ZOMBIE_COP], void, (void *)birkin_g2_player_death_update);
    p = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
    actor->flags |= BE_FLAG_COLLIDE;
    do {
        p->color = G2_PART_TINT_DEFAULT;
        p++;
        i--;
    } while (i != 0);

    p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[1];
    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a = 0;
    morph_anim_eval_part_and_bones(actor, p);

    p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[2];
    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a = 0;
    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b = 0;
    morph_anim_eval_part_and_bones(actor, p);

    actor->state.sb.ssub = 7;
    actor->anim.w = G2_ANIM_MUTATE_BODY;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL);

    p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[2];
    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a = FX_ONE;
    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b = 0;
    morph_anim_eval_part_and_bones(actor, p);

    p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[4];
    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a = FX_ONE;
    morph_anim_eval_part_and_bones(actor, p);

    p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6];
    p->flags |= G2_PART_FLAG_SCALED;
    p->scale_x = FX_HALF;
    p->scale_y = FX_EIGHTH;
    p->scale_z = FX_HALF;

    p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[7];
    p->flags |= G2_PART_FLAG_SCALED;
    p->scale_x = FX_HALF;
    p->scale_y = FX_EIGHTH;
    p->scale_z = FX_HALF;

    p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[8];
    p->flags |= G2_PART_FLAG_SCALED;
    p->scale_x = FX_HALF;
    p->scale_y = FX_EIGHTH;
    p->scale_z = FX_HALF;

    p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[3];
    p->flags |= G2_PART_FLAG_SCALED;
    p->scale_x = FX_ONE;
    p->scale_y = FX_EIGHTH;
    p->scale_z = FX_ONE;

    if ((actor->mode_flags.u & G2_MODE_ID_MASK) == G2_MODE_ROOF_AMBUSH) {
        actor->timer.s = G2_ROOF_INIT_TIMER;
        actor->hp.s = G2_HP_ROOF_EVENT;
        actor->flags |= BE_FLAG_VISIBLE;
        actor->roof_pattern_flags |= (actor_rand_u8() & 1) * G2_ROOF_PATTERN_ALT_BIT;
        RE2_PTR_GET(actor->shadow, BirkinG2ShadowSlot)->active = 0;
        i = G2_PART_COUNT;
        p = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
        actor->state.sb.ssub = 0;
        actor->state.sb.sphase = 3;
        do {
            i--;
            p->flags |= G2_PART_FLAG_HIDDEN;
            p++;
        } while (i != 0);
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6].flags &= ~G2_PART_FLAG_SCALED;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[7].flags &= ~G2_PART_FLAG_SCALED;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[8].flags &= ~G2_PART_FLAG_SCALED;
    }
    if ((actor->mode_flags.u & G2_MODE_ID_MASK) == G2_MODE_CEILING_SCENE) {
        actor->hp.s = G2_HP_ROOF_EVENT;
        actor->flags |= G2_BE_FLAG_ROOF_HIDE_INIT;
        RE2_PTR_GET(actor->shadow, BirkinG2ShadowSlot)->active = 0;
        i = G2_PART_COUNT;
        p = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
        actor->state.sb.ssub = 9;
        actor->state.sb.sphase = 0;
        do {
            i--;
            p->flags |= G2_PART_FLAG_HIDDEN;
            p++;
        } while (i != 0);
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6].flags &= ~G2_PART_FLAG_SCALED;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[7].flags &= ~G2_PART_FLAG_SCALED;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[8].flags &= ~G2_PART_FLAG_SCALED;
    }
}

void birkin_g2_move(void *actor_ptr, s32 anim_bank, s32 anim_data) {
    BirkinG2Actor *work = actor_ptr;
    u32 idx = work->mode_flags.u & BIT_MASK_6;
    RE2_FPTR_GET(k_birkin_g2_move_mode_tbl[idx], BirkinG2State3Fn)(actor_ptr, anim_bank, anim_data);
}

void birkin_g2_move_phase1(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    RE2_FPTR_GET(k_birkin_g2_phase1_think_tbl[actor->state.b.sub], k_birkin_g2_phase1_think_tbl_PcFn)(actor);
    RE2_FPTR_GET(k_birkin_g2_phase1_exec_tbl[actor->state.b.sub], k_birkin_g2_phase1_exec_tbl_PcFn)(actor, anim_bank, anim_data);
}

void birkin_g2_move_phase2(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    RE2_FPTR_GET(k_birkin_g2_phase2_think_tbl[actor->state.b.sub], k_birkin_g2_phase2_think_tbl_PcFn)(actor);
    RE2_FPTR_GET(k_birkin_g2_phase2_exec_tbl[actor->state.b.sub], k_birkin_g2_phase2_exec_tbl_PcFn)(actor, anim_bank, anim_data);
}

void birkin_g2_move_roof_ambush(Re2Actor *actor, s32 anim_bank, s32 anim_data) {
    RE2_FPTR_GET(k_birkin_g2_roof_think_tbl[actor->routine.bytes.routine_1], BirkinG2ThinkFn)(actor);
    RE2_FPTR_GET(k_birkin_g2_roof_exec_tbl[actor->routine.bytes.routine_1], BirkinG2ExecFn)(actor, anim_bank, anim_data);
}

void birkin_g2_idle_think(BirkinG2Actor *actor) {
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_CONE_IDLE);
    actor->state.sb.ssub = 1;
}

s32 birkin_g2_idle_exec(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    u8 step;

    step = actor->state.b.phase;
    switch (step) {                              
    case G2_IDLE_INIT:
        actor->anim.w = G2_ANIM_IDLE;
        actor->state.b.phase = 1U;
        actor->phase_flags.s = 1;
        actor->blood_timer.s = 1;
        actor->grapple_flags.u &= G2_GRAPPLE_FLAG_CLR_LOCK;
        
    case G2_IDLE_ANIM:
        return skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_WALK);
    default:
        return 1;
    }
}

void birkin_g2_walk_phase1_think(BirkinG2Actor *actor) {
    s32 pad[14];
    s32 flag = 0;
    u32 dist = actor->target_dist;
    s16 r1, r2, r3;

    r1 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_CONE_WIDE);
    r2 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_CONE_NARROW);
    r3 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);

    if (actor->evolve_timer.u == 0 || actor->hp.s < G2_HP_EVOLVE_CAP) {
        actor->mode_flags.s = 1;
        actor->state.s = G2_RTN_EVOLVE_RAGE;
        return;
    }
    if (r3 == 0 && dist < G2_DIST_CLOSE_CHASE) {
        actor->state.s = G2_RTN_BACKSTEP;
        actor->timer.s = G2_BACKSTEP_TIMER_INIT;
        return;
    }
    if (actor->attack_cooldown.u == 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0 && r3 == 0 && dist < G2_DIST_CLAW_RANGE && dist > G2_DIST_GRAB_RANGE) {
        actor->state.s = RE2_RTN_MOVE_2;
        flag = 1;
    }
    if (dist < G2_DIST_GRAB_RANGE && r1 == 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0 && actor->attack_cooldown.u < G2_ATK_CD_GRAB_READY) {
        actor->state.s = G2_RTN_GRAB_IMPALE;
        flag = 1;
    }
    if (actor->attack_cooldown.u != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0 && r2 == 0 && dist < G2_DIST_CLAW_RANGE) {
        if ((((Re2GameState *)g_game_state)->hud_flg & G2_HUD_FLAG_AIMING) && !(actor_rand_u8() & 3)) {
            actor->state.s = G2_RTN_FAST_CLAW;
            flag = 1;
        }
    }
    if (((Re2GameState *)g_game_state)->pl_hp != 0 && ((Re2GameState *)g_game_state)->pl_hp < G2_PL_HP_STALK_THRESH && flag == 1) {
        if (++actor->rage_count.u < 3) {
            actor->state.s = G2_RTN_STALK;
        } else {
            actor->rage_count.u = 0;
        }
    }
}

void birkin_g2_walk_phase2_think(BirkinG2Actor *actor) {
    u8 pad[56];
    s16 turn_step_narrow;
    u32 dist;

    dist = actor->target_dist;
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_CONE_P2_WIDE);
    turn_step_narrow = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_CONE_NARROW);
    if (((s16) actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90) == 0) && (dist < G2_DIST_BACKSTEP_U)) {
        actor->state.s = G2_RTN_BACKSTEP;
    }
    if (actor->attack_cooldown.u == 0) {
        if (((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
            if ((turn_step_narrow == 0) && (dist < G2_DIST_ATTACK_MID_U)) {
                actor->state.s = RE2_RTN_MOVE_2;
            }
        }
    }
}

void birkin_g2_walk_exec(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    switch (actor->state.b.phase) {
    case G2_WALK_INIT:
        actor->anim.w = G2_ANIM_WALK_P1;
        if (actor->mode_flags.u & 1) {
            actor->anim.w = G2_ANIM_WALK_P2;
        }
        actor->state.b.phase = G2_WALK_STEP;
        actor->timer.u = 0;
    case G2_WALK_STEP:
        if (!(actor->mode_flags.u & 1)) {
            actor_turn_toward_xz(actor, actor->dest_x, actor->dest_z, G2_TURN_SPEED_WALK);
            if (actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, G2_TURN_CONE_WALK) != 0) {
                actor_turn_toward_xz(actor, actor->dest_x, actor->dest_z, G2_TURN_SPEED_FAST_WALK);
            }
        } else {
            actor_turn_toward_xz(actor, actor->dest_x, actor->dest_z, 8);
            if (actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, G2_TURN_CONE_WALK) != 0) {
                actor_turn_toward_xz(actor, actor->dest_x, actor->dest_z, G2_TURN_SPEED_SLOW);
            }
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (actor->anim.b.blend >= G2_WALK_BLEND_SLOW_THRESH) {
            actor->vel_x.s >>= 1;
        }
        if (geom2d_point_in_quad(&actor->pos_x.w, RE2_PTR(void, ((Re2GameState *)g_game_state)->room_light_ptr)) == 0) {
            actor->vel_x.s += G2_WALK_QUAD_VEL_BONUS;
        }
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_WALK) != 0) {
            actor->timer.u++;
            if (actor->mode_flags.u & 1) {
                if (actor_rand_u8() & 1) {
                    sndmgr_queue_actor_sfx(G2_SFX_WALK_P2, actor);
                }
            }
            if (!(actor->mode_flags.u & 1) && !(actor->timer.u & 1)) {
                sndmgr_queue_actor_sfx(G2_SFX_WALK_P1, actor);
            }
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void birkin_g2_claw_combo_think(void) {

}

void birkin_g2_claw_combo_exec(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {

    SVECTOR hit_ofs_a;
    SVECTOR hit_ofs_b;
    MATRIX claw_mtx;
    s32 r;

    switch (actor->state.b.phase) {
    case G2_CLAW_COMBO_INIT:
        actor->anim.w = G2_ANIM_CLAW_COMBO_A;
        actor->state.b.phase = G2_CLAW_COMBO_SWING;
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        actor->phase_flags.s = 0;
        actor->blood_timer.s = 0;
        actor->aux_counter.s = 0;
        if (((Re2GameState *)g_game_state)->pl_hp >= G2_COMBO_SKIP_PL_HP) {
            actor->anim.b.frame = G2_COMBO_SKIP_FRAME;
            actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        }
    case G2_CLAW_COMBO_SWING:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (actor->anim.b.blend != 0) {
            actor->vel_x.s >>= 1;
            actor->vel_z >>= 1;
        }
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL) != 0) {
            actor->state.s = RE2_RTN_MOVE_1;
            actor->attack_cooldown.s = G2_COMBO_COOLDOWN;
            actor->boss_flags.u &= G2_BOSS_FLAG_CLR_SUPER_ARMOR;
        }
        actor_apply_local_vel_xz(actor, 0);
        if ((u32)(actor->anim.b.frame - 6) < G2_COMBO_TRACK_LEN_U && actor->phase_flags.s == 0) {
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, 8);
            if (actor->target_dist >= G2_DIST_COMBO_ABORT_U || actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_CONE_SWING) != 0) {
                actor->state.s = RE2_RTN_MOVE_1;
                actor->attack_cooldown.s = G2_COMBO_ABORT_COOLDOWN;
            }
        }
        if (actor->anim.b.frame == G2_COMBO_CHAIN_FRAME && actor->target_dist < G2_DIST_ATTACK_MID_U && actor->phase_flags.s == 0) {
            actor->anim.w = G2_ANIM_CLAW_COMBO_B;
            actor->phase_flags.s = 1;
            if ((((Re2GameState *)g_game_state)->player_invuln_flg & S8_SIGN_BIT) && ((Re2GameState *)g_game_state)->pl_hp > 0) {
                ((Re2GameState *)g_game_state)->player_invuln_flg = 0;
            }
        }
        if (*RE2_PTR_GET(actor->anim_event_flags, u32) & G2_ANIM_EVT_ATTACK_HIT) {
            s32 hit;
            actor->boss_flags.u |= G2_BOSS_FLAG_SUPER_ARMOR;
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_WALK);
            if (actor->phase_flags.s != 0) {
                if (actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90) != 0) {
                    actor->yaw.u += ANGLE_11_25;
                }
            }
            hit_ofs_a.vy = -G2_CLAW_HIT_OFS_Y_LOW;
            hit_ofs_a.vx = 0;
            hit_ofs_a.vz = 0;
            hit_ofs_b.vx = 0;
            hit_ofs_b.vy = G2_CLAW_HIT_OFS_Y_MID;
            hit_ofs_b.vz = 0;
            birkin_g2_get_right_claw_matrix(actor, RE2_PTR_ADDR(&claw_mtx));
            hit = 0;
            if (actor_offset_within_xz_dist(&claw_mtx, &g_player_pos, G2_CLAW_HIT_RADIUS_COMBO, &hit_ofs_a) != 0 || actor_offset_within_xz_dist(&claw_mtx, &g_player_pos, G2_CLAW_HIT_RADIUS_COMBO, &hit_ofs_b) != 0) {
                hit = 1;
            }
            if (hit != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                s32 ang;
                s32 cond;
                s32 side;
                do {
                    do {
                        ang = (((s16)((Re2GameState *)g_game_state)->pl_rot_y - (s16)(actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, (s16)((Re2GameState *)g_game_state)->player_pos_x.w, (s16)((Re2GameState *)g_game_state)->player_pos_z.w) - ANGLE_90)) + ANGLE_90) & ANGLE_MASK;
                    } while (0);
                } while (0);
                cond = (ang < ANGLE_180);
                side = cond;
                if ((((u32)side) << 1) & 1U) {
                    side = 0;
                }
                if (actor->phase_flags.s != 0) {
                    side = cond ^ 1;
                }
                pl_apply_damage(G2_DMG_COMBO_SLASH, 1);
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, void, actor);
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->grapple_data_a;
                ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->grapple_data_b;
                g_player_state_word = (RE2_BE4(((side | 2) << 16)) + RE2_RTN_DAMAGE_0);
                actor->blood_timer.s = 6;
                actor->boss_flags.u &= ~G2_BOSS_FLAG_NO_FLINCH_ACCUM;
                sndmgr_queue_actor_sfx(3, actor);
                birkin_g2_stain_claws_blood(actor);
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(8, G2_RUMBLE_POWER_HIGH, 4);
            }
            hit_ofs_a.vx = 0;
            hit_ofs_a.vy = G2_CLAW_WALL_CHECK_Y;
            hit_ofs_a.vz = 0;
            gte_apply_matrix_sv_asm(&claw_mtx, &hit_ofs_a, &hit_ofs_a);
            claw_mtx.t[0] += hit_ofs_a.vx;
            claw_mtx.t[1] += hit_ofs_a.vy;
            claw_mtx.t[2] += hit_ofs_a.vz;
            sca_query_floor_ceil_y(claw_mtx.t, G2_CLAW_WALL_CHECK_RAD, G2_CLAW_WALL_CHECK_H, 1);
            if (g_sca_query_hit_flags != 0) {
                BirkinG2ModelPart *p0 = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
                MATRIX *p0b;
                hit_ofs_a.vx = 0;
                hit_ofs_a.vy = G2_CLAW_WALL_CHECK_Y;
                hit_ofs_a.vz = 0;
                p0[6].xform.s.world.mtx = claw_mtx;
                p0b = &p0[6].xform.s.world.mtx;
                esp_spawn_basic(G2_ESP_WALL_SPARK, actor->yaw.s, p0b, &hit_ofs_a);
                hit_ofs_a.vx = (u16)hit_ofs_a.vx - ((actor_rand_u8() & BIT_MASK_7) - G2_SPARK_JITTER_QUARTER_U);
                esp_spawn_basic(G2_ESP_WALL_SPARK, actor->yaw.s, p0b, &hit_ofs_a);
                hit_ofs_a.vy = (u16)hit_ofs_a.vy - ((actor_rand_u8() & BYTE_MASK) - G2_SPARK_JITTER_HALF_U);
                esp_spawn_basic(G2_ESP_WALL_SPARK, actor->yaw.s, p0b, &hit_ofs_a);
                hit_ofs_a.vz = (u16)hit_ofs_a.vz - ((actor_rand_u8() & BIT_MASK_7) - G2_SPARK_JITTER_QUARTER_U);
                esp_spawn_basic(G2_ESP_WALL_SPARK, actor->yaw.s, p0b, &hit_ofs_a);
                if (actor->aux_counter.s == 0) {
                    sndmgr_queue_actor_sfx(7, actor);
                    actor->aux_counter.s = 7;
                }
            }
        }
        ((Re2GameState *)g_game_state)->status_flg &= ~G2_STATUS_FLAG_SPARK_HIT;
        if (actor->aux_counter.s != 0) {
            actor->aux_counter.s -= 1;
            ((Re2GameState *)g_game_state)->status_flg |= G2_STATUS_FLAG_SPARK_HIT;
        }
        if (actor->blood_timer.s != 0) {
            BirkinG2ModelPart *p1;
            MATRIX *p1b;
            u8 *p2;
            actor->blood_timer.s -= 1;
            birkin_g2_get_right_claw_matrix(actor, RE2_PTR_ADDR(&claw_mtx));
            hit_ofs_a.vx = G2_CLAW_BLOOD_OFS_XZ - ((actor_rand_u8() & BYTE_MASK) * 2);
            hit_ofs_a.vy = G2_CLAW_BLOOD_OFS_Y_LONG - ((actor_rand_u8() & BYTE_MASK) * 2);
            hit_ofs_a.vz = G2_CLAW_BLOOD_OFS_XZ - ((actor_rand_u8() & BYTE_MASK) * 2);
            p1 = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
            p1[6].xform.s.world.mtx = claw_mtx;
            p1b = &p1[6].xform.s.world.mtx;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G2_ESP_SCALE_1000, actor->yaw.s, p1b, &hit_ofs_a);
            p2 = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, u8);
            hit_ofs_a.vx = G2_CLAW_BLOOD_OFS_XZ - ((actor_rand_u8() & BYTE_MASK) * 2);
            hit_ofs_a.vy = 0;
            hit_ofs_a.vz = G2_CLAW_BLOOD_OFS_XZ - ((actor_rand_u8() & BYTE_MASK) * 2);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G2_ESP_SCALE_1000, 0, p2 + G2_PART_WORLD_MTX_OFF, &hit_ofs_a);
        }
        break;
    }
}

void birkin_g2_stalk_think(BirkinG2Actor *actor) {

    u32 dist;
    s16 ang;

    if (actor->evolve_timer.u == 0 || actor->hp.s < G2_HP_EVOLVE_CAP) {
        actor->mode_flags.s = 1;
        actor->state.s = G2_RTN_EVOLVE_RAGE;
        return;
    }
    dist = actor->target_dist;
    ang = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    if (((Re2GameState *)g_game_state)->player_invuln_flg == 0 && actor->anim.b.frame >= G2_STALK_GRAB_MIN_FRAME) {
        if (ang == 0) {
            if (dist < G2_DIST_CLOSE_CHASE) {
                if (((Re2GameState *)g_game_state)->player_vel_x > 0) {
                    if (!actor_same_facing_hemi(actor, &g_player_actor)) {
                        actor->state.s = G2_RTN_GRAB_IMPALE;
                        actor->rage_count.u = 0;
                    }
                }
                if (((Re2GameState *)g_game_state)->player_vel_x < 0) {
                    if (actor_same_facing_hemi(actor, &g_player_actor)) {
                        actor->state.s = G2_RTN_GRAB_IMPALE;
                        actor->rage_count.u = 0;
                    }
                }
            }
        }
    }
    if (ang != 0 || dist > G2_DIST_STALK_ABORT) {
        if (actor->anim.b.frame >= G2_STALK_ABORT_FRAME) {
            actor->state.s = RE2_RTN_MOVE_1;
            actor->attack_cooldown.u = G2_COMBO_ABORT_COOLDOWN;
        }
    }
}

void birkin_g2_stalk_exec(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    s32 pad[4];

    switch (actor->state.b.phase) {
    case G2_STALK_INIT:
        actor->anim.w = G2_ANIM_STALK;
        actor->state.b.phase = G2_STALK_ADVANCE;
        actor->timer.s = G2_ROOF_INIT_TIMER;
    case G2_STALK_ADVANCE:
        if (actor->anim.b.blend != 0) {
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_WALK);
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL) != 0) {
            if (actor->target_dist < G2_DIST_CLAW_RANGE) {
                if (!(actor_rand_u8() & 3)) {
                    actor->anim.w = G2_ANIM_CLAW_COMBO_A;
                    actor->state.b.phase = G2_STALK_FOLLOWUP;
                    return;
                }
                actor->state.s = RE2_RTN_MOVE_2;
                return;
            }
            actor->state.s = RE2_RTN_MOVE_1;
            actor->attack_cooldown.s = G2_ATK_CD_SHORT;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G2_STALK_FOLLOWUP:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim.b.frame == G2_STALK_FOLLOWUP_END_FRAME) {
            actor->state.s = RE2_RTN_MOVE_1;
            actor->attack_cooldown.s = G2_ATK_CD_SHORT;
        }
        break;
    }
}

void birkin_g2_grab_impale_think(void) {

}

void birkin_g2_grab_impale_exec(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;

    actor->boss_flags.u |= G2_BOSS_FLAG_SUPER_ARMOR;
    switch (actor->state.b.phase) {
    case G2_GRAB_INIT:
        actor->anim.uw = G2_ANIM_GRAB_REACH;
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        actor->state.b.phase = G2_GRAB_REACH;
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_WALK);
        actor->phase_flags.s = 0;
        actor->blood_timer.s = 0;
    case G2_GRAB_REACH:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL) != 0) {
            ((Re2GameState *)g_game_state)->player_invuln_flg &= BIT_MASK_7;
            actor->state.b.phase = G2_GRAB_IMPALE_INIT;
            if (((Re2GameState *)g_game_state)->pl_hp >= G2_PL_HP_IMPALE_SURVIVE) {
                actor->state.b.phase = G2_GRAB_SLASH_INIT;
                actor->blood_timer.s = 0;
                if (!(((s32)(actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & 3)) {
                    actor->state.u = RE2_RTN_MOVE_2;
                }
            }
            if (actor->phase_flags.s == 0) {
                actor->state.u = RE2_RTN_MOVE_1;
                actor->attack_cooldown.s = G2_ATK_CD_SHORT;
            }
        }
        actor_apply_local_vel_xz(actor, 0);
        birkin_g2_get_left_hand_matrix(actor, RE2_PTR_ADDR(&mtx));
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[9].xform.s.world.mtx = mtx;
        if ((*RE2_PTR_GET(actor->anim_event_flags, u32) & G2_ANIM_EVT_ATTACK_HIT) && actor->phase_flags.s == 0) {
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_TRACK);
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, G2_CLAW_HIT_RADIUS_SHORT, &sv1) != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG2Actor, actor);
                ((Re2GameState *)g_game_state)->pl_ik_flg |= G2_PL_IK_FLAG_HIT;
                ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->grapple_data_a;
                ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->grapple_data_b;
                g_player_state_word = G2_PL_RTN_GRABBED;
                actor->phase_flags.s = 1;
                actor->boss_flags.u &= ~G2_BOSS_FLAG_NO_FLINCH_ACCUM;
                sndmgr_queue_actor_sfx(8, actor);
                pad_rumble_add_small(2, 0);
                pad_rumble_add_large(G2_RUMBLE_GRAB_DUR, G2_RUMBLE_POWER_LOW, 0);
            }
        }
        if (actor->phase_flags.s != 0 && (*RE2_PTR_GET(actor->anim_event_flags, u32) & G2_ANIM_EVT_ATTACK_HIT)) {
            ((Re2GameState *)g_game_state)->player_pos_x.w = mtx.t[0];
            ((Re2GameState *)g_game_state)->player_pos_z.w = mtx.t[2];
            if (!(actor->anim.b.frame & 3)) {
                esp_spawn_basic(G2_ESP_GRAB_DUST, actor->yaw.s, &RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, BirkinG2ModelPart)[4].xform.s.world.mtx, NULL);
                esp_spawn_basic(G2_ESP_GRAB_DUST, actor->yaw.s, &RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, BirkinG2ModelPart)[7].xform.s.world.mtx, NULL);
            }
        }
        if (!(*RE2_PTR_GET(actor->anim_event_flags, u32) & G2_ANIM_EVT_ATTACK_HIT)) {
            if (actor->phase_flags.s != 0 && actor->blood_timer.s == 0) {
                ((Re2GameState *)g_game_state)->player_invuln_flg &= BIT_MASK_7;
                actor->flags &= ~G2_BE_FLAG_GRAPPLE_LOCK;
                g_player_state_word = RE2_RTN_MOVE_0;
                ((Re2GameState *)g_game_state)->pl_be_flag &= ~G2_BE_FLAG_GRAPPLE_LOCK;
            }
            if (!(*RE2_PTR_GET(actor->anim_event_flags, u32) & G2_ANIM_EVT_ATTACK_HIT) && actor->phase_flags.s != 0) {
                actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_GRAB);
            }
        }
        break;
    case G2_GRAB_IMPALE_INIT:
        actor->anim.uw = G2_ANIM_IMPALE;
        actor->state.b.phase = G2_GRAB_IMPALE_ANIM;
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_180);
        RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG2Actor, actor);
        actor_sync_grapple_origin(&g_player_actor, anim_bank, anim_data, 0);
        ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->grapple_data_a;
        g_player_state_word = G2_PL_RTN_IMPALE_DEATH;
        ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->grapple_data_b;
        ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
        actor->invuln_flags.u |= S8_SIGN_BIT;
        actor->flags |= G2_BE_FLAG_GRAPPLE_LOCK;
        ((Re2GameState *)g_game_state)->pl_be_flag |= G2_BE_FLAG_GRAPPLE_LOCK;
        ((Re2GameState *)g_game_state)->pl_rot_y = actor->yaw.s + ANGLE_180;
        ((Re2GameState *)g_game_state)->sys_flags |= G2_SYS_FLAG_IMPALE_LOCK;
        pl_apply_damage(G2_DMG_IMPALE_KILL, 0);
    case G2_GRAB_IMPALE_ANIM:
        {
            BirkinG2ModelPart *p;
            actor_apply_grapple_offset(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
            if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_DOUBLE) != 0) {
                actor->anim.uw = G2_ANIM_STALK;
                actor->state.b.phase = G2_GRAB_IMPALE_HOLD;
            }
            if (actor->anim.b.frame == 6) {
                sndmgr_queue_actor_sfx(5, actor);
                birkin_g2_stain_claws_blood(actor);
            }
            birkin_g2_get_right_claw_matrix(actor, RE2_PTR_ADDR(&mtx));
            p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6];
            p->xform.s.world.mtx = mtx;
            if (actor->anim.b.frame >= 7 && !(actor->anim.b.frame & 3)) {
                sv1.vx = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
                sv1.vy = G2_CLAW_BLOOD_OFS_Y_IMPALE - (actor_rand_u8() & BYTE_MASK);
                sv1.vz = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G2_ESP_SCALE_1000, actor->yaw.s, &p->xform.s.world.mtx, &sv1);
            }
        }
        break;
    case G2_GRAB_IMPALE_HOLD:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL) != 0) {
            actor->anim.b.blend = G2_IMPALE_HOLD_BLEND;
        }
        break;
    case G2_GRAB_SLASH_INIT:
        actor->anim.uw = G2_ANIM_LUNGE_SLASH;
        actor->state.b.phase = G2_GRAB_SLASH_SWING;
        actor->phase_flags.s = 0;
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_WALK);
        actor->blood_timer.s = 0;
        actor->aux_counter.s = 0;
    case G2_GRAB_SLASH_SWING:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_DOUBLE) != 0) {
            actor->state.u = RE2_RTN_MOVE_1;
            actor->attack_cooldown.s = G2_ATK_CD_SLASH_MISS;
            actor->boss_flags.u &= ~G2_BOSS_FLAG_SUPER_ARMOR;
            if (actor->phase_flags.s != 0) {
                actor->attack_cooldown.s = (actor_rand_u8() & 7) + G2_ATK_CD_SLASH_HIT_BASE;
            }
            actor->invuln_flags.u &= BIT_MASK_7;
        }
        actor_apply_local_vel_xz(actor, 0);
        birkin_g2_get_right_claw_matrix(actor, RE2_PTR_ADDR(&mtx));
        if (*RE2_PTR_GET(actor->anim_event_flags, u32) & G2_ANIM_EVT_ATTACK_HIT) {
            s32 hit;
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_WALK);
            hit = 0;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            sv2.vx = 0;
            sv2.vy = G2_CLAW_HIT_OFS_Y_HIGH;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, G2_CLAW_HIT_RADIUS_SHORT, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mtx, &g_player_pos, G2_CLAW_HIT_RADIUS_SHORT, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                pl_apply_damage(G2_DMG_GRAB_SLASH, 1);
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG2Actor, actor);
                ((Re2GameState *)g_game_state)->pl_ik_flg |= G2_PL_IK_FLAG_HIT;
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->grapple_data_a;
                ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->grapple_data_b;
                g_player_state_word = G2_PL_RTN_SLASH_KNOCKBACK;
                actor->blood_timer.s = 5;
                actor->boss_flags.u &= ~G2_BOSS_FLAG_NO_FLINCH_ACCUM;
                sndmgr_queue_actor_sfx(4, actor);
                birkin_g2_stain_claws_blood(actor);
                actor->phase_flags.s = 1;
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(8, G2_RUMBLE_POWER_HIGH, 4);
            }
            sv1.vx = 0;
            sv1.vy = G2_CLAW_WALL_CHECK_Y;
            sv1.vz = 0;
            gte_apply_matrix_sv_asm(&mtx, &sv1, &sv1);
            mtx.t[0] += sv1.vx;
            mtx.t[1] += sv1.vy;
            mtx.t[2] += sv1.vz;
            sca_query_floor_ceil_y(mtx.t, G2_CLAW_WALL_CHECK_RAD, G2_CLAW_WALL_CHECK_H, 1);
            if (g_sca_query_hit_flags != 0) {
                BirkinG2ModelPart *p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6];
                sv1.vx = 0;
                sv1.vy = G2_CLAW_WALL_CHECK_Y;
                sv1.vz = 0;
                p->xform.s.world.mtx = mtx;
                esp_spawn_basic(G2_ESP_WALL_SPARK, actor->yaw.s, &p->xform.s.world.mtx, &sv1);
                sv1.vx -= (actor_rand_u8() & BIT_MASK_7) - G2_SPARK_JITTER_QUARTER;
                esp_spawn_basic(G2_ESP_WALL_SPARK, actor->yaw.s, &p->xform.s.world.mtx, &sv1);
                sv1.vy -= (actor_rand_u8() & BYTE_MASK) - G2_SPARK_JITTER_HALF;
                esp_spawn_basic(G2_ESP_WALL_SPARK, actor->yaw.s, &p->xform.s.world.mtx, &sv1);
                sv1.vz -= (actor_rand_u8() & BIT_MASK_7) - G2_SPARK_JITTER_QUARTER;
                esp_spawn_basic(G2_ESP_WALL_SPARK, actor->yaw.s, &p->xform.s.world.mtx, &sv1);
                if (actor->aux_counter.s == 0) {
                    sndmgr_queue_actor_sfx(7, actor);
                    actor->aux_counter.s = 7;
                }
            }
        }
        ((Re2GameState *)g_game_state)->status_flg &= ~G2_STATUS_FLAG_SPARK_HIT;
        if (actor->aux_counter.s != 0) {
            actor->aux_counter.s--;
            ((Re2GameState *)g_game_state)->status_flg |= G2_STATUS_FLAG_SPARK_HIT;
        }
        if (actor->blood_timer.s != 0) {
            BirkinG2ModelPart *p;
            actor->blood_timer.s--;
            birkin_g2_get_right_claw_matrix(actor, RE2_PTR_ADDR(&mtx));
            sv1.vx = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vy = G2_CLAW_BLOOD_OFS_Y_LONG - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vz = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
            p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6];
            p->xform.s.world.mtx = mtx;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G2_ESP_SCALE_1000, actor->yaw.s, &p->xform.s.world.mtx, &sv1);
            p = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, BirkinG2ModelPart);
            sv1.vx = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vy = 0;
            sv1.vz = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G2_ESP_SCALE_1000, 0, &p->xform.s.world.mtx, &sv1);
        }
        if (actor->anim.b.frame == G2_SLASH_RECOVER_FRAME && actor->phase_flags.s == 0) {
            actor->anim.uw = G2_ANIM_SLASH_RECOVER;
            actor->phase_flags.s = 1;
        }
        break;
    }
}

void birkin_g2_backstep_phase1_think(BirkinG2Actor *actor) {
    s32 pad[14];
    u32 s2;
    s16 v1;

    s2 = actor->target_dist;
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_CONE_P2_WIDE);
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_CONE_WALK);
    v1 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    if (actor->evolve_timer.u == 0) {
        actor->mode_flags.s = 1;
        actor->state.s = G2_RTN_EVOLVE_RAGE;
    } else if (actor->hp.s < G2_HP_EVOLVE_CAP) {
        actor->mode_flags.s = 1;
        actor->state.s = G2_RTN_EVOLVE_RAGE;
    } else {
        if (v1 == 0 && s2 >= G2_DIST_RESUME_WALK_U) {
            actor->state.s = RE2_RTN_MOVE_1;
        }
        if (((Re2GameState *)g_game_state)->player_invuln_flg == 0 && actor->timer.s < G2_BACKSTEP_GRAB_TIMER && v1 == 0 && s2 < G2_DIST_BACKSTEP_GRAB_U) {
            if (((Re2GameState *)g_game_state)->hud_flg & G2_HUD_FLAG_AIMING) {
                actor->state.s = G2_RTN_GRAB_IMPALE;
            }
        }
    }
}

void birkin_g2_backstep_phase2_think(BirkinG2Actor *actor) {
    s32 pad[14];
    u32 dist;

    dist = actor->target_dist;
    if (((s16)actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90) == 0) && (dist >= G2_DIST_RESUME_WALK_U)) {
        actor->state.s = RE2_RTN_MOVE_1;
    }
}

void birkin_g2_backstep_exec(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    switch (actor->state.b.phase) {
    case G2_BACKSTEP_INIT:
        actor->anim.w = G2_ANIM_WALK_P1;
        if (actor->mode_flags.u & 1) {
            actor->anim.w = G2_ANIM_WALK_P2;
        }
        actor->state.b.phase = G2_BACKSTEP_STEP;
        actor->timer.s = G2_BACKSTEP_TIMER_INIT;
    case G2_BACKSTEP_STEP:
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_WALK);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 1);
        if (actor->anim.b.blend >= G2_BACKSTEP_BLEND_THRESH) {
            actor->vel_x.s >>= 1;
        }
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_BACKSTEP);
        actor_apply_local_vel_xz(actor, 0);
        if (--actor->timer.s == -1) {
            actor->state.s = RE2_RTN_MOVE_1;
            if (actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90) == 0 && actor->target_dist < G2_DIST_ATTACK_MID_U) {
                actor->state.s = RE2_RTN_MOVE_2;
                if ((actor_rand_u8() & 1) || ((Re2GameState *)g_game_state)->pl_hp <= 0) {
                    actor->state.s = G2_RTN_GRAB_IMPALE;
                }
            }
        }
        break;
    }
}

void birkin_g2_fast_claw_think(void) {

}

void birkin_g2_fast_claw_exec(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    SVECTOR v1;
    SVECTOR v2;
    BirkinG2GrabMatrix mtx;

    switch (actor->state.b.phase) {
    case G2_FAST_CLAW_INIT:
        actor->anim.uw = RE2_BE4((((actor_rand_u8() & 1) + G2_ANIM_FAST_CLAW_BASE) << 24) + G2_ANIM_BLEND_LONG);
        actor->state.b.phase = G2_FAST_CLAW_SWING;
        actor->blood_timer.s = 0;
    case G2_FAST_CLAW_SWING:
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, 8);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL)) {
            actor->state.u = RE2_RTN_MOVE_1;
            actor->attack_cooldown.u = G2_COMBO_COOLDOWN;
            actor->boss_flags.u &= ~G2_BOSS_FLAG_SUPER_ARMOR;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (*RE2_PTR_GET(actor->anim_event_flags, u32) & G2_ANIM_EVT_ATTACK_HIT) {
            s32 hit;
            BirkinG2GrabMatrix *pm;
            actor->boss_flags.u |= G2_BOSS_FLAG_SUPER_ARMOR;
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_SLOW);
            hit = 0;
            v1.vx = 0;
            v1.vy = 0;
            v1.vz = 0;
            v2.vx = 0;
            v2.vy = G2_CLAW_HIT_OFS_Y_HIGH;
            v2.vz = 0;
            pm = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6].xform.s.world.raw_mtx;
            if (actor_offset_within_xz_dist(pm, &g_player_pos, G2_CLAW_HIT_RADIUS_SHORT, &v1)) {
                hit = 1;
            } else if (actor_offset_within_xz_dist(pm, &g_player_pos, G2_CLAW_HIT_RADIUS_SHORT, &v2)) {
                hit = 1;
            }
            if (hit != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                pl_apply_damage(5, 0);
                if (pl_apply_damage(5, 0) == 2) {
                    g_player_state_word = RE2_RTN_DEAD_0;
                } else {
                    g_player_state_word = RE2_RTN_DAMAGE_0;
                }
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG2Actor, actor);
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->grapple_data_a;
                ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->grapple_data_b;
                actor->blood_timer.s = 2;
                sndmgr_queue_actor_sfx(6, actor);
                birkin_g2_stain_claws_blood(actor);
                pad_rumble_add_small(6, 0);
                pad_rumble_add_large(8, G2_RUMBLE_POWER_MED, 4);
            }
        }
        if (actor->blood_timer.s != 0) {
            BirkinG2GrabMatrix *pm;
            u8 *p;
            actor->blood_timer.s--;
            birkin_g2_get_right_claw_matrix(actor, RE2_PTR_ADDR(&mtx));
            v1.vx = G2_CLAW_BLOOD_OFS_XZ - ((actor_rand_u8() & BYTE_MASK) << 1);
            v1.vy = G2_CLAW_BLOOD_OFS_Y_SHORT - (actor_rand_u8() & BYTE_MASK);
            v1.vz = G2_CLAW_BLOOD_OFS_XZ - ((actor_rand_u8() & BYTE_MASK) << 1);
            pm = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6].xform.s.world.raw_mtx;
            *pm = mtx;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) + G2_ESP_SCALE_C18, actor->yaw.s, pm, &v1);
            p = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, u8);
            v1.vx = G2_CLAW_BLOOD_OFS_XZ - ((actor_rand_u8() & BYTE_MASK) << 1);
            v1.vy = 0;
            v1.vz = G2_CLAW_BLOOD_OFS_XZ - ((actor_rand_u8() & BYTE_MASK) << 1);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) | G2_ESP_SCALE_1000, 0, p + G2_PART_WORLD_MTX_OFF, &v1);
        }
        break;
    }
}

void birkin_g2_evolve_rage_think(void) {

}

void birkin_g2_evolve_rage_exec(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    SVECTOR sv;
    BirkinG2ModelPart *p;
    BirkinG2ModelPart *p2;

    actor->flinch_accum.s = 0;
    actor->boss_flags.u |= G2_BOSS_FLAG_SUPER_ARMOR;
    switch (actor->state.b.phase) {
    case G2_EVOLVE_INIT:
        actor->anim.w = G2_ANIM_EVOLVE_RAGE;
        actor->state.b.phase = G2_EVOLVE_ANIM;
        {
            BirkinG2ModelPart *q = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
            sv.vx = G2_EVOLVE_BLOOD_OFS_X;
            sv.vy = G2_EVOLVE_STEAM_OFS_Y;
            sv.vz = 0;
            esp_spawn_basic(G2_ESP_EVOLVE_STEAM, actor->yaw.s, &q[3].xform.s.world.mtx, &sv);
        }
        actor->grapple_flags.u |= G2_GRAPPLE_FLAG_LOCK;
        actor->aux_counter.u = actor->hp.u;
        sndmgr_queue_actor_sfx(G2_SFX_EVOLVE_ROAR, actor);
        ((Re2GameState *)g_game_state)->status_flg &= ~G2_STATUS_FLAG_SPARK_HIT;
        /* fallthrough */
    case G2_EVOLVE_ANIM:
        if (actor->anim.b.frame == G2_EVOLVE_STEAM_FRAME_A || actor->anim.b.frame == G2_EVOLVE_STEAM_FRAME_B || actor->anim.b.frame == G2_EVOLVE_STEAM_FRAME_C) {
            BirkinG2ModelPart *q = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
            sv.vx = G2_EVOLVE_STEAM_OFS_X;
            sv.vy = 0;
            sv.vz = 0;
            esp_spawn_basic(G2_ESP_EVOLVE_STEAM, actor->yaw.s, &q[3].xform.s.world.mtx, &sv);
        }
        if (actor->anim.b.frame >= 6 && actor->anim.b.frame < G2_EVOLVE_BLOOD_END_FRAME) {
            p2 = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
            sv.vx = G2_EVOLVE_BLOOD_OFS_X;
            sv.vy = -G2_EVOLVE_BLOOD_OFS_Y - (s32)((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
            p = &p2[2];
            esp_spawn_basic(G2_ESP_EVOLVE_BLOOD_A, (actor_rand_u8() & BYTE_MASK) * G2_RAND_YAW_STEP, &p2[2].xform.s.world.mtx, &sv);
            sv.vy = -G2_EVOLVE_BLOOD_OFS_Y - (s32)((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic(G2_ESP_EVOLVE_BLOOD_B, (actor_rand_u8() & BYTE_MASK) * G2_RAND_YAW_STEP, &p2[2].xform.s.world.mtx, &sv);
            if (actor->anim.b.frame == G2_EVOLVE_STAIN_P2_FRAME) {
                p->flags |= G2_PART_FLAG_STAINED;
                p->stain.w.rate = G2_STAIN_EVOLVE_P2_RATE;
                p->stain.w.color = G2_STAIN_EVOLVE_COLOR;
            }
        }
        if (actor->col_rx1.u < G2_COL_RADIUS_EVOLVED_U) {
            actor->col_rx1.u += 5;
            actor->col_rz1.u += 5;
            actor->col_rx0.u += 5;
            actor->col_rz0.u += 5;
        }
        p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[2];
        RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b -= (actor->anim.b.frame & 1) << 7;
        if (actor->anim.b.frame >= G2_EVOLVE_MORPH_P2_START && actor->anim.b.frame < G2_EVOLVE_MORPH_P2_END) {
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b += G2_EVOLVE_MORPH_STEP_SM;
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a += G2_EVOLVE_MORPH_STEP_LG;
        }
        morph_anim_eval_part_and_bones(actor, p);
        RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b += (actor->anim.b.frame & 1) << 7;
        if (actor->anim.b.frame >= G2_EVOLVE_MORPH_P1_START) {
            p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[1];
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a += G2_EVOLVE_MORPH_STEP_SM;
            if (RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a > FX_ONE) {
                RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a = FX_ONE;
                actor->boss_flags.u |= G2_BOSS_FLAG_BODY_PULSE;
            }
            morph_anim_eval_part_and_bones(actor, p);
        }
        if (actor->anim.b.frame >= G2_EVOLVE_MORPH_P1_START && actor->anim.b.frame < G2_EVOLVE_DRIP_END_FRAME && !(actor->anim.b.frame & 3)) {
            BirkinG2ModelPart *q = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
            MATRIX *mtx;
            sv.vx = G2_EVOLVE_DRIP_X_BASE - (actor_rand_u8() & BIT_MASK_7);
            sv.vy = G2_EVOLVE_DRIP_Y_BASE;
            sv.vz = G2_EVOLVE_DRIP_X_BASE - (actor_rand_u8() & BIT_MASK_7);
            mtx = &q[2].xform.s.world.mtx;
            esp_spawn_basic(G2_ESP_EVOLVE_STEAM, actor->yaw.s, mtx, &sv);
            sv.vz = -G2_EVOLVE_DRIP_Z_NEG - (actor_rand_u8() & BIT_MASK_7);
            esp_spawn_basic(G2_ESP_EVOLVE_STEAM, actor->yaw.s, mtx, &sv);
        }
        if (actor->anim.b.frame == G2_EVOLVE_STAIN_P1_FRAME) {
            p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[1];
            p->flags |= G2_PART_FLAG_STAINED;
            p->stain.w.rate = G2_STAIN_EVOLVE_P1_RATE;
            p->stain.w.color = G2_STAIN_EVOLVE_COLOR;
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL) != 0) {
            actor->state.s = RE2_RTN_MOVE_1;
            actor->attack_cooldown.s = G2_COMBO_ABORT_COOLDOWN;
            actor->grapple_flags.u &= G2_GRAPPLE_FLAG_CLR_LOCK;
            actor->boss_flags.u = (actor->boss_flags.u & G2_BOSS_FLAG_CLR_SUPER_ARMOR) | G2_BOSS_FLAG_EVOLVED;
            actor->hp.u = actor->aux_counter.u;
            if (actor->hp.s > G2_HP_EVOLVE_CAP) {
                actor->hp.u = G2_HP_EVOLVE_CAP;
            }
            return;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
    actor->hp.u = G2_HP_EVOLVE_INVULN;
}

void birkin_g2_roof_wait_think(BirkinG2Actor *actor) {
    if (actor->event_flags & G2_EVENT_ROOF_TRIGGER) {
        BirkinG2Pos16 *tbl = (BirkinG2Pos16 *)k_birkin_g2_roof_ambush_pts;
        BirkinG2Pos16 *p;
        actor->state.s = RE2_RTN_MOVE_1;
        p = &tbl[actor->event_flags & BIT_MASK_4];
        actor->pos_x.w = p->a;
        actor->pos_z.w = p->b;
    }
}

void birkin_g2_roof_wait_exec(Re2Actor *actor, s32 anim_bank, s32 anim_data) {
    s32 idx;

    actor->invuln_timer |= S8_SIGN_BIT;
    switch (actor->routine.bytes.routine_2) {
    case G2_ROOF_WAIT_INIT:
        actor->anim_state.s_word = G2_ANIM_ROOF_DESCEND;
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL);
        actor->turn_step = 5;
        actor->routine.bytes.routine_2 = G2_ROOF_WAIT_STALK;
        actor->ai_flags_2b8 |= G2_BOSS_FLAG_NO_FLINCH_ACCUM;
        actor->status_flags &= ~G2_MODE_FLAG_ROOF_HIDDEN;
    case G2_ROOF_WAIT_STALK:
        if (--actor->turn_step == -1) {
            idx = ((u8)actor_rand_u8() % 3) & BYTE_MASK;
            actor->pos_x.w = ((BirkinG2XZPair *)k_birkin_g2_roof_ambush_pts)[idx].x;
            actor->pos_z.w = ((BirkinG2XZPair *)k_birkin_g2_roof_ambush_pts)[idx].z;
            actor->turn_step = (actor_rand_u8() & BIT_MASK_4) + G2_ROOF_REPOS_TIMER_BASE;
            actor->rot_y.s = (actor_rand_u8() & BYTE_MASK) << 4;
        }
        break;
    case G2_ROOF_WAIT_HIDE:
        actor->hp = -1;
        actor->status_flags |= G2_MODE_FLAG_ROOF_HIDDEN;
        break;
    case G2_ROOF_WAIT_READY:
        actor->timer = G2_ROOF_READY_TIMER;
        break;
    }
}

void birkin_g2_roof_slash_think(void) {

}

void birkin_g2_roof_slash_exec(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    SVECTOR sv;
    MATRIX mtx;

    if ((actor->invuln_flags.u & BIT_MASK_7) && actor->state.b.phase < 4 && actor->state.b.phase >= 2) {
        actor->state.b.phase = G2_ROOF_SLASH_RETRACT_INIT;
    }

    switch (actor->state.b.phase) {
    case G2_ROOF_SLASH_INIT:
        actor->anim.uw = G2_ANIM_ROOF_DESCEND;
        actor->state.b.phase = G2_ROOF_SLASH_DESCEND;
        actor->blood_timer.s = 0;
        actor->invuln_flags.u &= BIT_MASK_7;
        sndmgr_queue_actor_sfx(3, actor);
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[4].color = G2_PART_TINT_ROOF_ARM;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[5].color = G2_PART_TINT_ROOF_HAND;
    case G2_ROOF_SLASH_DESCEND:
        actor->yaw.s -= ANGLE_180;
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_TRACK);
        actor->yaw.s += ANGLE_180;
        actor->state.b.phase += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL);
        if (actor->anim.b.frame == 4) {
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[4].flags &= ~G2_PART_FLAG_HIDDEN;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[5].flags &= ~G2_PART_FLAG_HIDDEN;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6].flags &= ~G2_PART_FLAG_HIDDEN;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[7].flags &= ~G2_PART_FLAG_HIDDEN;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[8].flags &= ~G2_PART_FLAG_HIDDEN;
        }
        if (actor->anim.b.frame >= 5 && actor->anim.b.frame < G2_ROOF_DESCEND_END_FRAME) {
            actor->pos_y += G2_ROOF_DESCEND_STEP_Y;
        }
        if (actor->anim.b.frame == 8) {
            sndmgr_queue_actor_sfx(1, actor);
        }
        birkin_g2_get_right_claw_matrix(actor, RE2_PTR_ADDR(&mtx));
        if (*RE2_PTR_GET(actor->anim_event_flags, u32) & G2_ANIM_EVT_ATTACK_HIT) {
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, G2_CLAW_HIT_RADIUS_SHORT, &sv) != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                pl_apply_damage(5, 0);
                if (pl_apply_damage(5, 0) == 2) {
                    g_player_state_word = RE2_RTN_DEAD_0;
                } else {
                    g_player_state_word = G2_PL_RTN_SLASH_KNOCKBACK;
                }
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG2Actor, actor);
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                actor->blood_timer.s = 5;
                birkin_g2_stain_claws_blood(actor);
                sndmgr_queue_actor_sfx(2, actor);
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(6, G2_RUMBLE_POWER_MED, 4);
            }
        }
        if (actor->blood_timer.s != 0) {
            BirkinG2ModelPart *p;
            actor->blood_timer.s--;
            birkin_g2_get_right_claw_matrix(actor, RE2_PTR_ADDR(&mtx));
            sv.vx = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
            sv.vy = G2_CLAW_BLOOD_OFS_Y_SHORT - (actor_rand_u8() & BYTE_MASK);
            sv.vz = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
            p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6];
            p->xform.s.world.mtx = mtx;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_C18, actor->yaw.s, &p->xform.s.world.mtx, &sv);
            p = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, BirkinG2ModelPart);
            sv.vx = G2_SPARK_JITTER_QUARTER - ((actor_rand_u8() & BYTE_MASK) >> 1);
            sv.vy = G2_SPARK_JITTER_QUARTER - ((actor_rand_u8() & BYTE_MASK) >> 1);
            sv.vz = G2_SPARK_JITTER_QUARTER - ((actor_rand_u8() & BYTE_MASK) >> 1);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G2_ESP_SCALE_1000, 0, &p[8].xform.s.world.mtx, &sv);
        }
        break;
    case G2_ROOF_SLASH_SWEEP_INIT:
        actor->timer.s = G2_ROOF_SWEEP_TIMER;
        actor->state.b.phase = G2_ROOF_SLASH_SWEEP_ANIM;
        actor->anim.uw = G2_ANIM_ROOF_SWEEP;
        actor->blood_timer.s = 0;
    case G2_ROOF_SLASH_SWEEP_ANIM:
        if (actor->anim.b.frame >= G2_ROOF_SWEEP_TRACK_START && actor->anim.b.frame < G2_ROOF_SWEEP_TRACK_END) {
            actor->yaw.s -= ANGLE_180;
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, 8);
            actor->yaw.s += ANGLE_180;
        }
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL) != 0) {
            actor->state.b.phase = G2_ROOF_SLASH_RETRACT_INIT;
            if (actor->event_flags & G2_EVENT_ROOF_FINAL) {
                actor->state.b.phase = G2_ROOF_SLASH_STUN_INIT;
            }
        }
        birkin_g2_get_right_claw_matrix(actor, RE2_PTR_ADDR(&mtx));
        if (*RE2_PTR_GET(actor->anim_event_flags, u32) & G2_ANIM_EVT_ATTACK_HIT) {
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, G2_ROOF_SWEEP_HIT_RADIUS, &sv) != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                pl_apply_damage(5, 0);
                if (pl_apply_damage(2, 0) == 2) {
                    g_player_state_word = RE2_RTN_DEAD_0;
                } else {
                    g_player_state_word = G2_PL_RTN_SLASH_KNOCKBACK;
                }
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG2Actor, actor);
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                actor->blood_timer.s = 5;
                birkin_g2_stain_claws_blood(actor);
                sndmgr_queue_actor_sfx(2, actor);
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(6, G2_RUMBLE_POWER_MED, 4);
            }
        }
        if (actor->blood_timer.s != 0) {
            BirkinG2ModelPart *p;
            actor->blood_timer.s--;
            birkin_g2_get_right_claw_matrix(actor, RE2_PTR_ADDR(&mtx));
            sv.vx = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
            sv.vy = G2_CLAW_BLOOD_OFS_Y_SHORT - (actor_rand_u8() & BYTE_MASK);
            sv.vz = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
            p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6];
            p->xform.s.world.mtx = mtx;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_C18, actor->yaw.s, &p->xform.s.world.mtx, &sv);
            p = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, BirkinG2ModelPart);
            sv.vx = G2_SPARK_JITTER_QUARTER - ((actor_rand_u8() & BYTE_MASK) >> 1);
            sv.vy = G2_SPARK_JITTER_QUARTER - ((actor_rand_u8() & BYTE_MASK) >> 1);
            sv.vz = G2_SPARK_JITTER_QUARTER - ((actor_rand_u8() & BYTE_MASK) >> 1);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G2_ESP_SCALE_1000, 0, &p[8].xform.s.world.mtx, &sv);
        }
        break;
    case G2_ROOF_SLASH_RETRACT_INIT:
        actor->anim.uw = G2_ANIM_ROOF_RETRACT;
        actor->state.b.phase = G2_ROOF_SLASH_RETRACT_ANIM;
        actor->phase_flags.s = 5;
        actor->invuln_flags.u |= S8_SIGN_BIT;
    case G2_ROOF_SLASH_RETRACT_ANIM:
        if (actor->phase_flags.s != 0) {
            actor->phase_flags.s--;
            if (!(actor->event_flags & G2_EVENT_ROOF_FINAL)) {
                actor->pos_y -= G2_ROOF_DESCEND_STEP_Y;
            }
        }
        if (actor->event_flags & G2_EVENT_ROOF_FINAL) {
            actor->pos_y -= G2_ROOF_FINAL_RETRACT_STEP_Y;
        }
        actor->state.b.phase += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL);
        break;
    case G2_ROOF_SLASH_DONE:
        actor->state.u = RE2_RTN_MOVE_0;
        actor->event_flags &= ~G2_EVENT_ROOF_TRIGGER;
        if (actor->event_flags & G2_EVENT_ROOF_FINAL) {
            actor->state.u = G2_RTN_ROOF_HIDE;
        }
        actor->timer.s = G2_ROOF_INIT_TIMER;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[4].flags |= G2_PART_FLAG_HIDDEN;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[5].flags |= G2_PART_FLAG_HIDDEN;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6].flags |= G2_PART_FLAG_HIDDEN;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[7].flags |= G2_PART_FLAG_HIDDEN;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[8].flags |= G2_PART_FLAG_HIDDEN;
        break;
    case G2_ROOF_SLASH_STUN_INIT:
        actor->state.b.phase = G2_ROOF_SLASH_STUN_WAIT;
        actor->timer.s = G2_ROOF_SWEEP_TIMER;
    case G2_ROOF_SLASH_STUN_WAIT:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL);
        if (--actor->timer.s == -1) {
            actor->state.b.phase = G2_ROOF_SLASH_RETRACT_INIT;
        }
        break;
    }
}

void birkin_g2_mutate_drop_think(void) {

}

void birkin_g2_mutate_drop_exec(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    SVECTOR sv;
    BirkinG2ModelPart *p;
    BirkinG2ModelPart *part;

    switch (actor->state.b.phase) {
    case G2_MUTATE_INIT:
        actor->anim.w = G2_ANIM_MUTATE_BODY;
        actor->state.b.phase = G2_MUTATE_WAIT_TRIGGER;
        actor->phase_flags.u = 0;
        actor->grapple_flags.u |= G2_GRAPPLE_FLAG_LOCK;
        {
            part = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[2];
            part->flags |= G2_PART_FLAG_SCALED_MORPH;
            part->scale_x = FX_ONE;
            part->scale_y = FX_ONE;
            part->scale_z = FX_ONE;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[4].flags |= G2_PART_FLAG_MORPH_LOCK;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[3].flags |= G2_PART_FLAG_HIDDEN_MORPH;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[9].flags |= G2_PART_FLAG_MORPH_LOCK;
            part = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[1];
            part->flags |= G2_PART_FLAG_SCALED_MORPH;
            part->scale_x = FX_ONE;
            part->scale_y = FX_ONE;
            part->scale_z = FX_ONE;
            part = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[0];
            part->scale_x = FX_ONE;
            part->scale_y = FX_ONE;
            part->scale_z = FX_ONE;
            part->flags |= G2_PART_FLAG_SCALED;
        }
        actor->timer.s = G2_MUTATE_INIT_TIMER;
        actor->blood_timer.s = 0;
        /* fallthrough */
    case G2_MUTATE_WAIT_TRIGGER:
        if (actor->event_flags & G2_EVENT_MUTATE_START) {
            actor->state.b.phase = G2_MUTATE_MORPH_BODY;
        }
        break;
    case G2_MUTATE_MORPH_BODY:
        part = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[2];
        if (actor->anim.b.frame >= 6 && actor->anim.b.frame < G2_MUTATE_BODY_SEG1_END) {
            RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a -= (actor->anim.b.frame - G2_MUTATE_BODY_SEG1_BASE) * 8;
            RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_b += (actor->anim.b.frame - G2_MUTATE_BODY_SEG1_BASE) * 8;
        }
        if (actor->anim.b.frame >= G2_MUTATE_BODY_SEG2_START && actor->anim.b.frame < G2_MUTATE_BODY_SEG2_END) {
            RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a += (actor->anim.b.frame - G2_MUTATE_BODY_SEG1_END) * 4;
            RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_b -= (actor->anim.b.frame - G2_MUTATE_BODY_SEG1_END) * 4;
        }
        if (actor->anim.b.frame >= G2_MUTATE_BODY_SEG3_START && actor->anim.b.frame < G2_MUTATE_BODY_SEG3_END) {
            RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a -= (actor->anim.b.frame - G2_MUTATE_BODY_SEG2_END) * 8;
            RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_b += (actor->anim.b.frame - G2_MUTATE_BODY_SEG2_END) * 8;
        }
        if (actor->anim.b.frame >= G2_MUTATE_BODY_SEG4_START) {
            RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a += (actor->anim.b.frame - G2_MUTATE_BODY_SEG3_END) * 2;
            RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_b -= (actor->anim.b.frame - G2_MUTATE_BODY_SEG3_END) * 2;
        }
        RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a -= (((actor->anim.b.frame & 1) * 2) - 1) * G2_MUTATE_MORPH_JITTER;
        RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_b += (((actor->anim.b.frame & 1) * 2) - 1) * G2_MUTATE_MORPH_JITTER;
        morph_anim_eval_part_and_bones(actor, part);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL) != 0) {
            actor->anim.w = G2_ANIM_MUTATE_HEAD;
            actor->state.b.phase = G2_MUTATE_GROW_HEAD;
            actor->phase_flags.u = 0;
            actor->timer.s = 0;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G2_MUTATE_GROW_HEAD:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (actor->anim.b.frame == 0) {
            actor->anim.b.frame++;
            actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
            actor->anim.sb.sblend = G2_MUTATE_HEAD_BLEND;
            actor->anim.b.frame--;
        }
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL);
        actor_apply_local_vel_xz(actor, 0);
        part = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[2];
        if (actor->timer.s >= G2_MUTATE_HEAD_MORPH_START && !(actor->phase_flags.u & 1)) {
            RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a -= (actor->timer.s - G2_MUTATE_HEAD_MORPH_BASE) * 4;
            RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_b += (actor->timer.s - G2_MUTATE_HEAD_MORPH_BASE) * 4;
            if (RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_b > FX_ONE) {
                RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_b = FX_ONE;
                RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a = 0;
                actor->phase_flags.u |= 1;
            }
        }
        if ((actor->phase_flags.u & 1) && !(actor->phase_flags.u & 4)) {
            RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_b -= G2_EVOLVE_MORPH_STEP_LG;
            if (RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_b < 0) {
                RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_b = 0;
                actor->phase_flags.u |= 4;
            }
        }
        RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a += (((actor->anim.b.frame & 1) * 2) - 1) * G2_MUTATE_HEAD_JITTER;
        RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_b -= (((actor->anim.b.frame & 1) * 2) - 1) * G2_MUTATE_HEAD_JITTER;
        morph_anim_eval_part_and_bones(actor, part);
        if (actor->timer.s == G2_MUTATE_HEAD_BURST_TIME) {
            esp_spawn_basic(G2_ESP_MUTATE_HEAD_BURST, actor->yaw.s, &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[3].xform.s.world.mtx, NULL);
        }
        if (actor->timer.s >= G2_MUTATE_HEAD_GROW_START) {
            BirkinG2ModelPart *q = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
            part = &q[3];
            if (q[3].flags & G2_PART_FLAG_SCALED) {
                q[3].flags &= ~G2_PART_FLAG_HIDDEN;
                part->scale_y += (actor->timer.s - G2_MUTATE_HEAD_GROW_BASE) * 2;
                if (part->scale_y >= FX_ONE) {
                    q[3].flags &= ~G2_PART_FLAG_SCALED;
                    actor->anim.w = G2_ANIM_MUTATE_ROAR;
                    actor->state.b.phase = G2_MUTATE_ROAR_ANIM;
                    actor->phase_flags.u = 0;
                }
            }
        }
        actor->timer.s++;
        break;
    case G2_MUTATE_ROAR_ANIM:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (actor->anim.b.frame == 0) {
            actor->anim.b.frame++;
            actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
            actor->anim.b.frame--;
        }
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL) != 0) {
            actor->anim.w = G2_ANIM_MUTATE_EYE;
            actor->state.b.phase = G2_MUTATE_OPEN_EYE;
            actor->phase_flags.u = 0;
            actor->timer.s = 0;
            actor->grapple_flags.u &= ~G2_GRAPPLE_FLAG_LOCK;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G2_MUTATE_OPEN_EYE:
        if (++actor->timer.s == G2_MUTATE_EYE_DONE_TIME) {
            actor->phase_flags.u = 0;
            actor->state.b.phase = G2_MUTATE_GROW_CLAWS;
            actor->grapple_flags.u |= G2_GRAPPLE_FLAG_LOCK;
            g_birkin_g2_eye_uv_target_x = 0;
            g_birkin_g2_eye_uv_target_y = 0;
        }
        if (actor->timer.s == G2_MUTATE_EYE_LOOK_A_TIME) {
            g_birkin_g2_eye_uv_target_x = -7;
            g_birkin_g2_eye_uv_target_y = 0;
        }
        if (actor->timer.s == G2_MUTATE_EYE_LOOK_B_TIME) {
            g_birkin_g2_eye_uv_target_x = -7;
            g_birkin_g2_eye_uv_target_y = 7;
        }
        part = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[4];
        if (actor->timer.s > 0 && !(actor->phase_flags.u & 1)) {
            RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a -= actor->timer.s * G2_MUTATE_EYE_OPEN_RATE;
            if (RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a < 0) {
                RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a = 0;
                actor->phase_flags.u |= 1;
            }
        }
        morph_anim_eval_part_and_bones(actor, part);
        break;
    case G2_MUTATE_GROW_CLAWS:
        sv.vx = -G2_MUTATE_CLAW_OFS;
        sv.vy = G2_MUTATE_CLAW_OFS;
        sv.vz = 0;
        p = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
        part = &p[8];
        if (actor->anim.b.frame >= G2_MUTATE_CLAW_A_START && (p[8].flags & G2_PART_FLAG_SCALED)) {
            part->scale_y += (actor->anim.b.frame - G2_MUTATE_CLAW_A_BASE) << 5;
            if (part->scale_y >= FX_ONE) {
                p[8].flags &= ~G2_PART_FLAG_SCALED;
            }
            part->scale_x += (actor->anim.b.frame - G2_MUTATE_CLAW_A_BASE) << 5;
            part->scale_z += (actor->anim.b.frame - G2_MUTATE_CLAW_A_BASE) << 5;
            if (part->scale_y >= FX_ONE) {
                part->scale_x = FX_ONE;
                part->scale_z = FX_ONE;
            }
            if (actor->anim.b.frame & 1) {
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) | G2_ESP_MUTATE_CLAW_GROW, 0, &p[8].xform.s.world.mtx, &sv);
            }
        }
        p = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
        part = &p[6];
        if (actor->anim.b.frame >= G2_MUTATE_CLAW_B_START && (p[6].flags & G2_PART_FLAG_SCALED)) {
            part->scale_y += (actor->anim.b.frame - G2_MUTATE_CLAW_B_BASE) << 5;
            if (part->scale_y >= FX_ONE) {
                p[6].flags &= ~G2_PART_FLAG_SCALED;
            }
            part->scale_x += (actor->anim.b.frame - G2_MUTATE_CLAW_B_BASE) << 5;
            part->scale_z += (actor->anim.b.frame - G2_MUTATE_CLAW_B_BASE) << 5;
            if (part->scale_y >= FX_ONE) {
                part->scale_x = FX_ONE;
                part->scale_z = FX_ONE;
            }
            if (actor->anim.b.frame & 1) {
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) | G2_ESP_MUTATE_CLAW_GROW, 0, &p[6].xform.s.world.mtx, &sv);
            }
        }
        p = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
        part = &p[7];
        if (actor->anim.b.frame >= G2_MUTATE_CLAW_C_START && (p[7].flags & G2_PART_FLAG_SCALED)) {
            part->scale_y += (actor->anim.b.frame - G2_MUTATE_CLAW_C_BASE) << 5;
            if (part->scale_y >= FX_ONE) {
                p[7].flags &= ~G2_PART_FLAG_SCALED;
            }
            part->scale_x += (actor->anim.b.frame - G2_MUTATE_CLAW_C_BASE) << 5;
            part->scale_z += (actor->anim.b.frame - G2_MUTATE_CLAW_C_BASE) << 5;
            if (part->scale_y >= FX_ONE) {
                part->scale_x = FX_ONE;
                part->scale_z = FX_ONE;
            }
            if (actor->anim.b.frame & 1) {
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) | G2_ESP_MUTATE_CLAW_GROW, 0, &p[7].xform.s.world.mtx, &sv);
            }
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL) != 0) {
            actor->state.b.phase = G2_MUTATE_WAIT_JUMP;
            actor->timer.s = 0;
            actor->anim.w = G2_ANIM_BLEND_HOLD;
            actor->event_flags |= G2_EVENT_MUTATE_READY;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G2_MUTATE_WAIT_JUMP:
        if (actor->timer.s >= G2_MUTATE_WAIT_CREEP_TIME) {
            skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_TINY);
        }
        actor->timer.s++;
        if (actor->event_flags & G2_EVENT_MUTATE_JUMP) {
            actor->state.b.phase = G2_MUTATE_FALL_AIR;
            actor->vel_x.s = G2_MUTATE_JUMP_VEL_X;
            actor->vel_y = 0;
            actor->vel_z = 0;
            actor->timer.s = 0;
            actor->anim.w = G2_ANIM_MUTATE_JUMP;
            skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL);
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[2].flags &= ~G2_PART_FLAG_SCALED_MORPH;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[4].flags &= ~G2_PART_FLAG_MORPH_LOCK;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[3].flags &= ~G2_PART_FLAG_HIDDEN_MORPH;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[9].flags &= ~G2_PART_FLAG_MORPH_LOCK;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[1].flags &= ~G2_PART_FLAG_SCALED_MORPH;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[0].flags &= ~G2_PART_FLAG_SCALED;
            sndmgr_queue_actor_sfx(G2_SFX_WALK_P2, actor);
        }
        break;
    case G2_MUTATE_FALL_AIR:
        actor->pos_y += actor->timer.s * G2_MUTATE_FALL_ACCEL;
        actor->timer.s++;
        if (actor->pos_y >= -G2_MUTATE_LAND_START_Y) {
            actor->state.b.phase = G2_MUTATE_LAND_ANIM;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G2_MUTATE_LAND_ANIM:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_NORMAL) != 0) {
            actor->state.b.phase = G2_MUTATE_DONE;
            actor->grapple_flags.u &= ~G2_GRAPPLE_FLAG_LOCK;
        }
        actor->pos_y += actor->timer.s * G2_MUTATE_FALL_ACCEL;
        actor->timer.s++;
        if (actor->pos_y >= -G2_MUTATE_LAND_SNAP_Y) {
            actor->pos_y = 0;
        }
        if (actor->anim.b.frame < G2_MUTATE_LAND_SLIDE_END) {
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    case G2_MUTATE_DONE:
        actor->state.u = RE2_RTN_MOVE_1;
        actor->attack_cooldown.s = G2_COMBO_ABORT_COOLDOWN;
        actor->grapple_flags.u &= ~G2_GRAPPLE_FLAG_LOCK;
        break;
    }

    part = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[2];
    part->scale_x = FX_ONE - (s8)k_birkin_g2_body_pulse_curve[actor->blood_timer.s];
    part->scale_y = FX_ONE - (s8)k_birkin_g2_body_pulse_curve[actor->blood_timer.s];
    part->scale_z = FX_ONE - (s8)k_birkin_g2_body_pulse_curve[actor->blood_timer.s];
    part = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[1];
    part->scale_x = FX_ONE - (s8)k_birkin_g2_body_pulse_curve[actor->blood_timer.s];
    part->scale_y = FX_ONE - (s8)k_birkin_g2_body_pulse_curve[actor->blood_timer.s];
    part->scale_z = FX_ONE - (s8)k_birkin_g2_body_pulse_curve[actor->blood_timer.s];
    part = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[0];
    part->scale_x = FX_ONE - (s8)k_birkin_g2_body_pulse_curve[actor->blood_timer.s];
    part->scale_y = FX_ONE - (s8)k_birkin_g2_body_pulse_curve[actor->blood_timer.s];
    part->scale_z = FX_ONE - (s8)k_birkin_g2_body_pulse_curve[actor->blood_timer.s];
    actor->blood_timer.u = (actor->blood_timer.u + 1) & BIT_MASK_6;
}

void birkin_g2_claw_lunge_think(void) {

}

void birkin_g2_claw_lunge_exec(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;

    switch (actor->state.b.phase) {
    case G2_LUNGE_INIT:
        actor->anim.uw = G2_ANIM_LUNGE_SLASH;
        actor->state.b.phase = G2_LUNGE_SWING;
        actor->phase_flags.s = 0;
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_WALK);
        actor->blood_timer.s = 0;
        actor->aux_counter.s = 0;
    case G2_LUNGE_SWING:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_DOUBLE) != 0) {
            actor->state.u = RE2_RTN_MOVE_1;
            actor->attack_cooldown.s = G2_COMBO_ABORT_COOLDOWN;
            actor->boss_flags.u &= ~G2_BOSS_FLAG_SUPER_ARMOR;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (actor->phase_flags.s == 0) {
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_WALK);
        }
        birkin_g2_get_right_claw_matrix(actor, RE2_PTR_ADDR(&mtx));
        if (*RE2_PTR_GET(actor->anim_event_flags, u32) & G2_ANIM_EVT_ATTACK_HIT) {
            s32 hit;
            actor->boss_flags.u |= G2_BOSS_FLAG_SUPER_ARMOR;
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G2_TURN_SPEED_WALK);
            hit = 0;
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            sv2.vx = 0;
            sv2.vy = G2_CLAW_HIT_OFS_Y_HIGH;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, G2_CLAW_HIT_RADIUS_SHORT, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mtx, &g_player_pos, G2_CLAW_HIT_RADIUS_SHORT, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                pl_apply_damage(G2_DMG_FAST_CLAW, 1);
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG2Actor, actor);
                ((Re2GameState *)g_game_state)->pl_ik_flg |= G2_PL_IK_FLAG_HIT;
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->grapple_data_a;
                g_player_state_word = G2_PL_RTN_SLASH_KNOCKBACK;
                ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->grapple_data_b;
                actor->blood_timer.s = 5;
                actor->boss_flags.u &= ~G2_BOSS_FLAG_NO_FLINCH_ACCUM;
                sndmgr_queue_actor_sfx(4, actor);
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(8, G2_RUMBLE_POWER_HIGH, 4);
            }
            sv1.vx = 0;
            sv1.vy = G2_CLAW_WALL_CHECK_Y;
            sv1.vz = 0;
            gte_apply_matrix_sv_asm(&mtx, &sv1, &sv1);
            mtx.t[0] += sv1.vx;
            mtx.t[1] += sv1.vy;
            mtx.t[2] += sv1.vz;
            sca_query_floor_ceil_y(mtx.t, G2_CLAW_WALL_CHECK_RAD, G2_CLAW_WALL_CHECK_H, 1);
            if (g_sca_query_hit_flags != 0) {
                BirkinG2ModelPart *p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6];
                sv1.vx = 0;
                sv1.vy = G2_CLAW_WALL_CHECK_Y;
                sv1.vz = 0;
                p->xform.s.world.mtx = mtx;
                esp_spawn_basic(G2_ESP_WALL_SPARK, actor->yaw.s, &p->xform.s.world.mtx, &sv1);
                sv1.vx -= (actor_rand_u8() & BIT_MASK_7) - G2_SPARK_JITTER_QUARTER;
                esp_spawn_basic(G2_ESP_WALL_SPARK, actor->yaw.s, &p->xform.s.world.mtx, &sv1);
                sv1.vy -= (actor_rand_u8() & BYTE_MASK) - G2_SPARK_JITTER_HALF;
                esp_spawn_basic(G2_ESP_WALL_SPARK, actor->yaw.s, &p->xform.s.world.mtx, &sv1);
                sv1.vz -= (actor_rand_u8() & BIT_MASK_7) - G2_SPARK_JITTER_QUARTER;
                esp_spawn_basic(G2_ESP_WALL_SPARK, actor->yaw.s, &p->xform.s.world.mtx, &sv1);
                if (actor->aux_counter.s == 0) {
                    sndmgr_queue_actor_sfx(7, actor);
                    actor->aux_counter.s = 7;
                }
            }
        }
        ((Re2GameState *)g_game_state)->status_flg &= ~G2_STATUS_FLAG_SPARK_HIT;
        if (actor->aux_counter.s != 0) {
            actor->aux_counter.s--;
            ((Re2GameState *)g_game_state)->status_flg |= G2_STATUS_FLAG_SPARK_HIT;
        }
        if (actor->blood_timer.s != 0) {
            BirkinG2ModelPart *p;
            actor->blood_timer.s--;
            birkin_g2_get_right_claw_matrix(actor, RE2_PTR_ADDR(&mtx));
            sv1.vx = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vy = G2_CLAW_BLOOD_OFS_Y_LONG - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vz = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
            p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6];
            p->xform.s.world.mtx = mtx;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G2_ESP_SCALE_1000, actor->yaw.s, &p->xform.s.world.mtx, &sv1);
            p = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, BirkinG2ModelPart);
            sv1.vx = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vy = 0;
            sv1.vz = G2_CLAW_BLOOD_OFS_XZ - (actor_rand_u8() & BYTE_MASK) * 2;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G2_ESP_SCALE_1000, 0, &p->xform.s.world.mtx, &sv1);
        }
        if (actor->anim.b.frame == G2_SLASH_RECOVER_FRAME && actor->phase_flags.s == 0) {
            actor->anim.uw = G2_ANIM_SLASH_RECOVER;
            actor->phase_flags.s = 1;
        }
        break;
    }
}

void birkin_g2_ceiling_scene_think(void) {

}

void birkin_g2_ceiling_scene_exec(BirkinG2Actor *actor) {
    s32 pad[12];
    u16 rem_timer;
    u8 step;
    s32 r;

    step = actor->state.b.phase;
    switch (step) {
    case G2_CEIL_WAIT_TRIGGER:
        actor->anim.w = G2_ANIM_CEIL_INIT;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[4].color = G2_PART_TINT_ROOF_ARM;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[5].color = G2_PART_TINT_ROOF_HAND;
        actor->vel_x.u = 0U;
        actor->vel_z = 0;
        actor->aux_counter.s = 5;
        if (actor->event_flags & G2_EVENT_MUTATE_START) {
            actor->state.b.phase = 1U;
            return;
        }
        return;
    case G2_CEIL_THRUST_IN:
        if (actor->anim.b.frame == G2_CEIL_SHOW_ARM_FRAME) {
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[4].flags &= ~G2_PART_FLAG_HIDDEN;
        }
        if (actor->anim.b.frame == G2_CEIL_SHOW_HAND_FRAME) {
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[5].flags &= ~G2_PART_FLAG_HIDDEN;
        }
        if (actor->anim.b.frame == G2_CEIL_SHOW_CLAW_FRAME) {
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6].flags &= ~G2_PART_FLAG_HIDDEN;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[7].flags &= ~G2_PART_FLAG_HIDDEN;
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[8].flags &= ~G2_PART_FLAG_HIDDEN;
        }
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->ceil_anim_a), RE2_PTR(void, actor->ceil_anim_b), G2_ANIM_STEP_DOUBLE) != 0) {
            actor->state.b.phase = 2U;
            actor->timer.u = G2_CEIL_HOLD_FRAMES_U;
            actor->anim.w = G2_ANIM_CEIL_HOLD;
            actor->aux_counter.s = 5;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim.b.frame >= G2_CEIL_THRUST_ACCEL_FRAME_U) {
            actor->vel_x.u = (u16) (actor->vel_x.u + G2_CEIL_THRUST_VEL_ACCEL);
            return;
        }
        break;
    case G2_CEIL_SHAKE_HOLD:
        rem_timer = actor->timer.u - 1;
        actor->timer.u = rem_timer;
        if ((s16) rem_timer == -1) {
            actor->state.b.phase = 3U;
            actor->vel_x.u = 0U;
        }
        r = actor_rand_u8() & BIT_MASK_5;
        actor->pos_x.w = actor->pos_x.w + G2_CEIL_SHAKE_HALF;
        actor->pos_x.w -= r;
        r = actor_rand_u8() & BIT_MASK_5;
        actor->pos_z.w = actor->pos_z.w + G2_CEIL_SHAKE_HALF;
        actor->pos_z.w -= r;
        return;
    case G2_CEIL_PULL_OUT:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->ceil_anim_a), RE2_PTR(void, actor->ceil_anim_b), G2_ANIM_STEP_DOUBLE) != 0) {
            actor->state.b.phase = 4U;
            actor->anim.w = G2_ANIM_CEIL_HOLD;
        }
        actor_apply_local_vel_xz(actor, 0);
        actor->vel_x.u = (u16) (actor->vel_x.u - 4);
        if (actor->anim.b.frame == G2_CEIL_HIDE_ARM_FRAME) {
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[4].flags |= G2_PART_FLAG_HIDDEN;
        }
        if (actor->anim.b.frame == G2_CEIL_HIDE_HAND_FRAME) {
            RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[5].flags |= G2_PART_FLAG_HIDDEN;
            return;
        }
        break;
    case G2_CEIL_HIDE_RESET:
        actor->state.b.phase = 0U;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[6].flags |= G2_PART_FLAG_HIDDEN;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[7].flags |= G2_PART_FLAG_HIDDEN;
        RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[8].flags |= G2_PART_FLAG_HIDDEN;
        break;
    default:
        return;
    }
}

s32 birkin_g2_stain_claws_blood(void *actor_ptr) {
    BirkinG2ModelPart *parts;
    BirkinG2ModelPart *p;

    if (!(((BirkinG2Actor *)actor_ptr)->boss_flags.u & G2_BOSS_FLAG_CLAW_STAINED)) {
        parts = RE2_PTR_GET(((BirkinG2Actor *)actor_ptr)->parts, BirkinG2ModelPart);
        p = &parts[6];
        p->flags |= G2_PART_FLAG_STAINED;
        p->stain.w.rate = G2_STAIN_CLAW_RATE;
        p->stain.w.color = G2_STAIN_CLAW_COLOR;
        p = &parts[7];
        p->flags |= G2_PART_FLAG_STAINED;
        p->stain.w.rate = G2_STAIN_CLAW_RATE;
        p->stain.w.color = G2_STAIN_CLAW_COLOR;
        p = &parts[8];
        p->flags |= G2_PART_FLAG_STAINED;
        p->stain.w.rate = G2_STAIN_CLAW_RATE;
        p->stain.w.color = G2_STAIN_CLAW_COLOR;
        return ((BirkinG2Actor *)actor_ptr)->boss_flags.u |= G2_BOSS_FLAG_CLAW_STAINED;
    } else {
        return 0;
    }
}

void birkin_g2_damage(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    s32 ang;
    BirkinG2ModelPart *p;

    if (actor->state.b.phase == 0) {
        p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[1];
        ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo);
        if (actor->mode_flags.u != G2_MODE_ROOF_AMBUSH) {
            sv1.vx = 0;
            sv1.vy = ang;
            sv1.vz = 0;
            gte_rot_matrix_yxz(&sv1, &mat);

            sv1.vx = G2_DMG_BLOOD_OFS_X_HIGH;
            sv1.vy = -G2_DMG_BLOOD_OFS_X_HIGH;
            sv2.vx = (actor->vel_x.u * 4) + G2_DMG_BLOOD_OFS_X2_HIGH;
            sv2.vy = 0;
            sv2.vz = 0;
            if ((actor->hit_part_idx % 3) == 0) {
                sv1.vx = G2_DMG_BLOOD_OFS_X_LOW;
                sv1.vy = G2_DMG_BLOOD_OFS_Y_LOW;
                sv2.vx = (actor->vel_x.u * 2) + G2_DMG_BLOOD_OFS_X_LOW;
                sv2.vy = G2_DMG_BLOOD_OFS_Y_LOW;
            }
            gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
            sv1.vx += p->xform.s.world.tr.tx.s.lo;
            sv1.vy += p->xform.s.world.tr.ty.s.lo;
            sv1.vz += p->xform.s.world.tr.tz.s.lo;

            gte_apply_matrix_sv_asm(&mat, &sv2, &sv2);
            sv2.vx += p->xform.s.world.tr.tx.s.lo;
            sv2.vy += p->xform.s.world.tr.ty.s.lo;
            sv2.vz += p->xform.s.world.tr.tz.s.lo;

            if (actor->state.b.sub != WPN_FLAMETHROWER && actor->state.b.sub != WPN_BOWGUN) {
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G2_ESP_SCALE_17D0) | G2_ESP_BLOOD_ALT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);
                sv1.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G2_SPARK_JITTER_QUARTER;
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G2_ESP_SCALE_17D0, (s16)ang, &k_gte_identity_mtx, &sv1);
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G2_ESP_SCALE_17D0, (s16)ang, &k_gte_identity_mtx, &sv2);
                sv1.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G2_SPARK_JITTER_QUARTER;
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G2_ESP_SCALE_17D0, (s16)ang, &k_gte_identity_mtx, &sv2);
                if (actor->state.b.sub != WPN_KNIFE) {
                    sndmgr_queue_actor_sfx(2, actor);
                }
            }
        } else {
            MATRIX *mtx_p;
            p = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
            sv1.vx = G2_SPARK_JITTER_QUARTER - ((actor_rand_u8() & BYTE_MASK) >> 1);
            sv1.vy = 0;
            sv1.vz = G2_SPARK_JITTER_QUARTER - ((actor_rand_u8() & BYTE_MASK) >> 1);
            mtx_p = &p[5].xform.s.world.mtx;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G2_ESP_SCALE_17D0) | G2_ESP_BLOOD_ALT_BIT, (s16)ang, mtx_p, &sv1);
            sv1.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G2_SPARK_JITTER_QUARTER;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G2_ESP_SCALE_17D0, (s16)ang, mtx_p, &sv1);
            p = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G2_ESP_SCALE_17D0, (s16)ang, &p[6].xform.s.world.mtx, &sv1);
            sndmgr_queue_actor_sfx(4, actor);
        }
        actor->eyelid_mode.s = 1;
        actor->eyelid_step.s = 0;
        if (actor->state.b.sub == WPN_MAGNUM || actor->state.b.sub == WPN_MAGNUM_CUSTOM) {
            actor->blood_spray_state.s = 1;
        }
        if (actor->hit_part_idx < 3) {
            if (actor->state.b.sub == WPN_GRENADE_EXPL) {
                birkin_g2_spawn_grenade_fx(actor);
            }
            if (actor->state.b.sub == WPN_ROCKET_LAUNCHER) {
                birkin_g2_spawn_rocket_fx(actor);
            }
            if (actor->state.b.sub == WPN_GRENADE_FLAME) {
                birkin_g2_spawn_fire_fx(actor);
            }
            if (actor->state.b.sub == WPN_GRENADE_ACID) {
                birkin_g2_spawn_acid_fx(actor);
            }
        }
        if (actor->state.b.sub == WPN_SPARK_SHOT) {
            birkin_g2_spawn_spark_fx(actor);
        }
        if (actor->state.b.sub == WPN_FLAMETHROWER && actor->fire_fx_cooldown == 0) {
            birkin_g2_spawn_fire_fx(actor);
            actor->fire_fx_cooldown = G2_FIRE_FX_COOLDOWN;
        }
        if (!(actor->boss_flags.u & G2_BOSS_FLAG_LOW_HP_STUN) && actor->hp.s < G2_HP_LOW_STUN_THRESH) {
            actor->flinch_accum.u = G2_FLINCH_LOW_HP_ACCUM;
            actor->boss_flags.u |= G2_BOSS_FLAG_LOW_HP_STUN;
        }
        if (actor->boss_flags.u & G2_BOSS_FLAG_IN_FLINCH) {
            actor->state.s = actor->saved_state;
            birkin_g2_damage_flinch(actor, anim_bank, anim_data);
            return;
        }
        if (!(actor->boss_flags.u & G2_BOSS_FLAG_NO_FLINCH_ACCUM)) {
            actor->flinch_accum.u += k_birkin_g2_flinch_weight_tbl[actor->state.b.sub - 1];
            if (!(actor->boss_flags.u & G2_BOSS_FLAG_FLINCH_DECAY)) {
                actor->boss_flags.u |= G2_BOSS_FLAG_FLINCH_DECAY;
                actor->flinch_decay_timer.s = G2_FLINCH_DECAY_TICKS;
            }
        }
        if ((actor->boss_flags.u & G2_BOSS_FLAG_SUPER_ARMOR) || actor->flinch_accum.u < G2_FLINCH_TRIGGER_THRESH) {
            actor->state.s = actor->saved_state;
            birkin_g2_move(actor, anim_bank, anim_data);
            return;
        }
        actor->flinch_accum.u = 0;
        actor->flinch_decay_timer.s = 0;
        actor->boss_flags.u &= G2_BOSS_FLAG_CLR_FLINCH_DECAY;
    }
    birkin_g2_damage_flinch(actor, anim_bank, anim_data);
}

void birkin_g2_spawn_fire_fx(void *actor_ptr) {
    BirkinG2Actor *work = actor_ptr;
    BirkinG2ModelPart *parts;
    BirkinG2ModelPart *parts_last;

    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_3AF8) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[2].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_2770) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[0].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1000) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[5].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1FA0) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[15].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_17D0) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[13].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1000) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[10].xform.s.world.mtx, 0);
    parts_last = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_17D0) | G2_ESP_ACID_TYPE, work->yaw.s, &parts_last[3].xform.s.world.mtx, 0);
}

void birkin_g2_spawn_acid_fx(void *actor_ptr) {
    BirkinG2Actor *work = actor_ptr;
    BirkinG2ModelPart *parts;

    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_17D0) | G2_ESP_ACID_TYPE, work->yaw.s, &parts[2].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1FA0) | G2_ESP_ACID_TYPE, work->yaw.s, &parts[0].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1000) | G2_ESP_ACID_TYPE, work->yaw.s, &parts[5].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1000) | G2_ESP_ACID_TYPE, work->yaw.s, &parts[15].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1000) | G2_ESP_ACID_TYPE, work->yaw.s, &parts[4].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1000) | G2_ESP_ACID_TYPE, work->yaw.s, &parts[10].xform.s.world.mtx, 0);
}

void birkin_g2_spawn_grenade_fx(void *actor_ptr) {
    BirkinG2Actor *work = actor_ptr;
    BirkinG2ModelPart *parts;

    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_17D0) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[2].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1BB8) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[0].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1000) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[15].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1000) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[4].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1000) | G2_ESP_ACID_TYPE, work->yaw.s, &parts[2].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_830) | G2_ESP_ACID_TYPE, work->yaw.s, &parts[0].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_448) | G2_ESP_ACID_TYPE, work->yaw.s, &parts[15].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_448) | G2_ESP_ACID_TYPE, work->yaw.s, &parts[4].xform.s.world.mtx, 0);
}

void birkin_g2_spawn_rocket_fx(void *actor_ptr) {
    BirkinG2Actor *work = actor_ptr;
    BirkinG2ModelPart *parts;

    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_3AF8) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[2].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_2770) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[0].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1FA0) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[1].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1FA0) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[3].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1FA0) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[5].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_1FA0) | G2_ESP_FIRE_TYPE, work->yaw.s, &parts[10].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_17D0) | G2_ESP_ACID_TYPE, work->yaw.s, &parts[2].xform.s.world.mtx, 0);
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G2_ESP_SCALE_17D0) | G2_ESP_ACID_TYPE, work->yaw.s, &parts[0].xform.s.world.mtx, 0);
}

void birkin_g2_spawn_spark_fx(BirkinG2Actor *actor) {
    SVECTOR vec;

    {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        vec.vx = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vy = G2_SPARK_TORSO_Y_BASE - (actor_rand_u8() & BYTE_MASK);
        vec.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G2_ESP_SCALE_17D0) | G2_ESP_SPARK_TYPE, actor->yaw.s, &p[2].world_mtx, &vec);
    }
    {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        vec.vx = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vy = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G2_ESP_SCALE_17D0) | G2_ESP_SPARK_TYPE, actor->yaw.s, &p[2].world_mtx, &vec);
    }
    {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        vec.vx = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vy = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G2_ESP_SCALE_1BB8) | G2_ESP_SPARK_TYPE, actor->yaw.s, &p[0].world_mtx, &vec);
    }
    {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        vec.vx = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vy = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G2_ESP_SCALE_1BB8) | G2_ESP_SPARK_TYPE, actor->yaw.s, &p[1].world_mtx, &vec);
    }
    {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        vec.vx = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vy = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G2_ESP_SCALE_13E8) | G2_ESP_SPARK_TYPE, actor->yaw.s, &p[12].world_mtx, &vec);
    }
    {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        vec.vx = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vy = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G2_ESP_SCALE_13E8) | G2_ESP_SPARK_TYPE, actor->yaw.s, &p[13].world_mtx, &vec);
    }
    {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        vec.vx = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vy = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G2_ESP_SCALE_13E8) | G2_ESP_SPARK_TYPE, actor->yaw.s, &p[10].world_mtx, &vec);
    }
    {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        vec.vx = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vy = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G2_ESP_SCALE_13E8) | G2_ESP_SPARK_TYPE, actor->yaw.s, &p[4].world_mtx, &vec);
    }
    {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        vec.vx = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vy = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        vec.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G2_ESP_SCALE_13E8) | G2_ESP_SPARK_TYPE, actor->yaw.s, &p[16].world_mtx, &vec);
    }
    {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 2) + G2_ESP_SCALE_1000) | G2_ESP_ACID_TYPE, actor->yaw.s, &p[1].world_mtx, NULL);
    }
    {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 2) + G2_ESP_SCALE_1000) | G2_ESP_ACID_TYPE, actor->yaw.s, &p[12].world_mtx, NULL);
    }
    {
        Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 2) + G2_ESP_SCALE_1000) | G2_ESP_ACID_TYPE, actor->yaw.s, &p[4].world_mtx, NULL);
    }
}

void birkin_g2_update_blood_spray(BirkinG2Actor *actor) {

    SVECTOR sv1;
    SVECTOR sv2;
    SVECTOR sv3;
    MATRIX mat;
    u16 ang;

    switch (actor->blood_spray_state.u) {
    case G2_SPRAY_IDLE:
        break;
    case G2_SPRAY_START:
        actor->blood_spray_state.u = G2_SPRAY_EMIT;
        actor->blood_spray_step = 0;
        actor->blood_spray_yaw = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo);
        /* fallthrough */
    case G2_SPRAY_EMIT:
        sv1.vx = 0;
        ang = actor->blood_spray_yaw;
        sv1.vy = ang;
        sv1.vz = 0;
        gte_rot_matrix_yxz(&sv1, &mat);

        sv1.vx = -(actor->blood_spray_step * G2_SPRAY_ORIGIN_STEP_X);
        sv1.vy = G2_SPRAY_ORIGIN_OFS_Y;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv2);

        sv1.vx = -G2_SPRAY_TRAIL_STEP_X;
        sv1.vy = -G2_SPRAY_TRAIL_STEP_Y;
        sv1.vz = 0;
        if ((actor->hit_part_idx % 3) == 0) {
            sv1.vy = G2_SPRAY_TRAIL_STEP_Y;
        }
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv3);

        {
            BirkinG2ModelPart *p = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
            sv1.vx = actor->pos_x.s.lo + sv2.vx;
            sv1.vy = p[2].xform.s.world.tr.ty.s.lo + sv2.vy;
            sv1.vz = actor->pos_z.s.lo + sv2.vz;
        }
        esp_spawn_basic(((G2_ESP_SPRAY_BASE - (actor->blood_spray_step * G2_ESP_SPRAY_STEP_A)) - (actor_rand_u8() & BYTE_MASK)) | G2_ESP_BLOOD_ALT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_step++;
        sv1.vx = (actor->pos_x.s.lo + sv2.vx + sv3.vx) - ((actor_rand_u8() & BYTE_MASK) - G2_SPARK_JITTER_HALF);
        sv1.vz = (actor->pos_z.s.lo + sv2.vz + sv3.vz) - ((actor_rand_u8() & BYTE_MASK) - G2_SPARK_JITTER_HALF);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((G2_ESP_SPRAY_BASE - (actor->blood_spray_step * G2_ESP_SPRAY_STEP_A)) - (actor_rand_u8() & BYTE_MASK)), (s16)ang, &k_gte_identity_mtx, &sv1);

        if (actor->blood_spray_step == 1) {
            esp_spawn_basic(G2_ESP_BLOOD_SPRAY_A, (s16)(ang + ANGLE_180), &k_gte_identity_mtx, &sv1);
            esp_spawn_basic(G2_ESP_BLOOD_SPRAY_B, (s16)(ang + ANGLE_180), &k_gte_identity_mtx, &sv1);
        }

        actor->blood_spray_step++;
        sv1.vx = actor->pos_x.s.lo + sv2.vx + ((u16)sv3.vx << 1);
        sv1.vz = actor->pos_z.s.lo + sv2.vz + ((u16)sv3.vz << 1);
        esp_spawn_basic(((G2_ESP_SPRAY_BASE - (actor->blood_spray_step * G2_ESP_SPRAY_STEP_A)) - (actor_rand_u8() & BYTE_MASK)) | G2_ESP_BLOOD_ALT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_step++;
        sv1.vx = (actor->pos_x.s.lo + sv2.vx + sv3.vx * 3) - ((actor_rand_u8() & BYTE_MASK) - G2_SPARK_JITTER_HALF);
        sv1.vz = (actor->pos_z.s.lo + sv2.vz + sv3.vz * 3) - ((actor_rand_u8() & BYTE_MASK) - G2_SPARK_JITTER_HALF);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((G2_ESP_SPRAY_BASE - (actor->blood_spray_step * G2_ESP_SPRAY_STEP_A)) - (actor_rand_u8() & BYTE_MASK)), (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_step++;
        sv1.vx = actor->pos_x.s.lo + sv2.vx + ((u16)sv3.vx << 2);
        sv1.vz = actor->pos_z.s.lo + sv2.vz + ((u16)sv3.vz << 2);
        esp_spawn_basic(((G2_ESP_SPRAY_BASE - (actor->blood_spray_step * G2_ESP_SPRAY_STEP_A)) - (actor_rand_u8() & BYTE_MASK)) | G2_ESP_BLOOD_ALT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_step++;
        sv1.vx = (actor->pos_x.s.lo + sv2.vx + sv3.vx * 5) - ((actor_rand_u8() & BYTE_MASK) - G2_SPARK_JITTER_HALF);
        sv1.vz = (actor->pos_z.s.lo + sv2.vz + sv3.vz * 5) - ((actor_rand_u8() & BYTE_MASK) - G2_SPARK_JITTER_HALF);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((G2_ESP_SPRAY_BASE - (actor->blood_spray_step * G2_ESP_SPRAY_STEP_A)) - (actor_rand_u8() & BYTE_MASK)), (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_step++;
        sv1.vx = actor->pos_x.s.lo + sv2.vx + sv3.vx * 6;
        sv1.vz = actor->pos_z.s.lo + sv2.vz + sv3.vz * 6;
        esp_spawn_basic(((G2_ESP_SPRAY_BASE - (actor->blood_spray_step * G2_ESP_SPRAY_STEP_A)) - (actor_rand_u8() & BYTE_MASK)) | G2_ESP_BLOOD_ALT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_step++;
        sv1.vx = (actor->pos_x.s.lo + sv2.vx + sv3.vx * 7) - ((actor_rand_u8() & BYTE_MASK) - G2_SPARK_JITTER_HALF);
        sv1.vz = (actor->pos_z.s.lo + sv2.vz + sv3.vz * 7) - ((actor_rand_u8() & BYTE_MASK) - G2_SPARK_JITTER_HALF);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((G2_ESP_SPRAY_BASE - (actor->blood_spray_step * G2_ESP_SPRAY_STEP_B)) - (actor_rand_u8() & BYTE_MASK)), (s16)ang, &k_gte_identity_mtx, &sv1);

        if (actor->blood_spray_step++ >= G2_SPRAY_MAX_STEPS) {
            actor->blood_spray_state.u = 0;
        }
        break;
    }
}

void birkin_g2_damage_flinch(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    u8 step;

    step = actor->state.b.phase;
    switch (step) {                              
    case G2_FLINCH_INIT:
        actor->anim.w = (s32)RE2_BE4(((4 - (actor_same_facing_hemi(actor, &g_player_actor) & BYTE_MASK)) << 24) + G2_ANIM_BLEND_SHORT);
        actor->state.b.phase = 1U;
        sndmgr_queue_actor_sfx(G2_SFX_WALK_P2, actor);
        actor->rage_count.u += 1;
        actor->boss_flags.u |= G2_BOSS_FLAG_IN_FLINCH;
        
    case G2_FLINCH_ANIM:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_FAST) != 0) {
            actor->state.s = RE2_RTN_MOVE_1;
            actor->invuln_flags.u &= BIT_MASK_7;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim.b.frame == G2_FLINCH_CANCEL_FRAME) {
            if (actor->state.b.sub == WPN_SPARK_SHOT) {
                birkin_g2_spawn_spark_fx((BirkinG2Actor *)actor);
            }
            actor->state.s = RE2_RTN_MOVE_1;
            actor->invuln_flags.u &= BIT_MASK_7;
            actor->boss_flags.u &= G2_BOSS_FLAG_CLR_IN_FLINCH;
        }
        return;
    }
}

void birkin_g2_stub_a(void) {

}

void birkin_g2_die(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    u8 pad[40];
    (void)pad;
    birkin_g2_die_collapse(actor, anim_bank, anim_data);
}

void birkin_g2_die_collapse(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {

    s32 pad[4];
    MATRIX hit_mtx;
    SVECTOR fx_pos;
    BirkinG2ShadowSlot *p208 = RE2_PTR_GET(actor->shadow, BirkinG2ShadowSlot);

    switch (actor->state.b.phase) {
    case G2_DIE_INIT: {
        BirkinG2ModelPart *p = &RE2_PTR_GET(actor->parts, BirkinG2ModelPart)[1];
        s16 ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo) & BYTE_MASK;
        fx_pos.vx = 0;
        fx_pos.vy = ang;
        fx_pos.vz = 0;
        gte_rot_matrix_yxz(&fx_pos, &hit_mtx);
        {
            s16 vx = G2_DIE_BLOOD_OFS_X;
            fx_pos.vx = vx;
            fx_pos.vy = 0;
            if ((u8)(actor->hit_part_idx % 3U) == 0) {
                fx_pos.vy = G2_DMG_BLOOD_OFS_Y_LOW;
            }
            if ((RE2_PTR_ADDR(actor) << 1) & 1U) {
                actor->pos_x.s.lo = vx;
            }
        }
        gte_apply_matrix_sv_asm(&hit_mtx, &fx_pos, &fx_pos);
        fx_pos.vx += p->xform.s.world.tr.tx.u.lo;
        fx_pos.vy += p->xform.s.world.tr.ty.u.lo;
        fx_pos.vz += p->xform.s.world.tr.tz.u.lo;
        if (actor->state.b.sub != WPN_FLAMETHROWER) {
            u8 r;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G2_ESP_SCALE_17D0) | G2_ESP_BLOOD_ALT_BIT, ang, &k_gte_identity_mtx, &fx_pos);
            r = actor_rand_u8() & BIT_MASK_6;
            fx_pos.vy -= (s32)r - G2_SPARK_JITTER_QUARTER;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G2_ESP_SCALE_17D0, ang, &k_gte_identity_mtx, &fx_pos);
        }
        if ((u32)(actor->state.b.sub - WPN_MAGNUM) < 2U) {
            actor->blood_spray_state.s = 1;
        }
        if (actor->hit_part_idx < 3U) {
            if (actor->state.b.sub == WPN_GRENADE_EXPL) {
                birkin_g2_spawn_grenade_fx(actor);
            }
            if (actor->state.b.sub == WPN_ROCKET_LAUNCHER) {
                birkin_g2_spawn_rocket_fx(actor);
            }
            if (actor->state.b.sub == WPN_GRENADE_FLAME) {
                birkin_g2_spawn_fire_fx(actor);
            }
            if (actor->state.b.sub == WPN_GRENADE_ACID) {
                birkin_g2_spawn_acid_fx(actor);
            }
        }
        if (actor->state.b.sub == WPN_SPARK_SHOT) {
            birkin_g2_spawn_spark_fx(actor);
        }
        if (actor->state.b.sub == WPN_FLAMETHROWER) {
            birkin_g2_spawn_fire_fx(actor);
        }
        if (!(actor->boss_flags.u & G2_BOSS_FLAG_EVOLVED)) {
            actor->hp.s = G2_HP_SURVIVE_FLOOR;
            actor->state.s = actor->saved_state;
            break;
        }
        actor->anim.w = G2_ANIM_DIE_COLLAPSE;
        actor->state.b.phase = G2_DIE_COLLAPSE_ANIM;
        actor->eyelid_mode.s = 2;
        actor->eyelid_step.s = 0;
        actor->invuln_flags.u |= S8_SIGN_BIT;
        actor->boss_flags.u |= G2_BOSS_FLAG_DEAD_LOCK;
        actor_set_defeated_flag(actor);
        actor->grapple_flags.u |= G2_GRAPPLE_FLAG_LOCK;
    }
    case G2_DIE_COLLAPSE_ANIM:
        if (actor->anim.b.frame < G2_DIE_PHASE1_END_FRAME_U) {
            BirkinG2ModelPart *p = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
            fx_pos.vx = G2_SPARK_JITTER_QUARTER - ((actor_rand_u8() & BYTE_MASK) >> 1);
            fx_pos.vy = 0;
            fx_pos.vz = G2_SPARK_JITTER_QUARTER - ((actor_rand_u8() & BYTE_MASK) >> 1);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | G2_ESP_SCALE_C00, (actor_rand_u8() & BYTE_MASK) * G2_RAND_YAW_STEP, &p[3].xform.s.world.mtx, &fx_pos);
        }
        if ((u32)(actor->anim.b.frame - G2_DIE_PHASE2_START_FRAME) < G2_DIE_PHASE2_LEN_U) {
            if (actor->anim.b.frame == G2_DIE_PHASE2_START_FRAME) {
                sndmgr_queue_actor_sfx(G2_SFX_WALK_P2, actor);
            }
            {
                BirkinG2ModelPart *p1 = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
                fx_pos.vx = G2_SPARK_JITTER_QUARTER - ((actor_rand_u8() & BYTE_MASK) >> 1);
                fx_pos.vy = -G2_DMG_BLOOD_OFS_X_HIGH;
                fx_pos.vz = G2_SPARK_JITTER_QUARTER - ((actor_rand_u8() & BYTE_MASK) >> 1);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | G2_ESP_SCALE_C00, (actor_rand_u8() & BYTE_MASK) * G2_RAND_YAW_STEP, &p1[3].xform.s.world.mtx, &fx_pos);
            }
            {
                BirkinG2ModelPart *p2 = RE2_PTR_GET(actor->parts, BirkinG2ModelPart);
                fx_pos.vx = G2_CLAW_BLOOD_OFS_XZ - ((actor_rand_u8() & BYTE_MASK) * 2);
                fx_pos.vy = G2_DIE_TORSO_BLOOD_Y - ((actor_rand_u8() & BYTE_MASK) * 4);
                fx_pos.vz = G2_CLAW_BLOOD_OFS_XZ - ((actor_rand_u8() & BYTE_MASK) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | G2_ESP_EVOLVE_BLOOD_A, (actor_rand_u8() & BYTE_MASK) * G2_RAND_YAW_STEP, &p2[2].xform.s.world.mtx, &fx_pos);
            }
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_FAST) != 0) {
            actor->state.b.phase = G2_DIE_BLOOD_POOL;
            actor->timer.s = G2_BLOOD_POOL_GROW_FRAMES;
            actor->eyelid_mode.s = 0;
            actor->eyelid_step.s = 0;
            actor->boss_flags.u &= G2_BOSS_FLAG_CLR_BODY_PULSE;
            actor->flags |= BE_FLAG_VISIBLE;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G2_DIE_BLOOD_POOL:
        if (p208->color_a.bytes.r != G2_SHADOW_BLOOD_RED_MIN) {
            p208->color_a.bytes.r -= 1;
            p208->color_b.bytes.r -= 1;
        }
        if (p208->color_b.word & 1) {
            p208->color_a.word += G2_SHADOW_BLOOD_POOL_INC;
            p208->color_b.word += G2_SHADOW_BLOOD_POOL_INC;
            p208->color_a.bytes.mode = 1;
        }
        if (actor->timer.s != 0) {
            p208->width += 5;
            p208->height += 5;
            actor->timer.s -= 1;
        }
        break;
    }
}

void birkin_g2_event(BirkinG2Actor *actor, s32 anim_bank, s32 anim_data) {
    RE2_FPTR_GET(k_birkin_g2_event_grab_tbl[actor->state.b.sub], BirkinG2State3Fn)(actor, anim_bank, anim_data);
}

void birkin_g2_stub_b(void) {

}

void birkin_g2_stub_c(void) {

}

void birkin_g2_player_grab_update(void *player_ptr, s32 anim_bank, s32 anim_data) {
    BirkinG2Actor *work = player_ptr;
    RE2_FPTR_GET(k_birkin_g2_event_grab_tbl[work->state.b.sub], BirkinG2State3Fn)(work, anim_bank, anim_data);
}

void birkin_g2_player_held(BirkinG2Actor *player, s32 anim_bank, s32 anim_data) {
    u8 step;

    step = player->state.b.phase;
    switch (step) {
    case G2_PL_HELD_INIT:
        player->anim.w = G2_ANIM_PL_HELD;
        player->state.b.phase = 1U;
        ((Re2GameState *)g_game_state)->status_flg |= G2_STATUS_FLAG_GRAPPLE;
        player->grapple_flags.s = 1;
        sndmgr_queue_sfx_3d(G2_SFX_PL_HELD, &player->pos_x.w);
    case G2_PL_HELD_LOOP:
        player->anim.sb.sframe = 0;
        skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_FAST);
        actor_turn_toward_xz(player, RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, BirkinG2Actor)->pos_x.w, RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, BirkinG2Actor)->pos_z.w, G2_TURN_SPEED_PL_HELD);
        return;
    }
}

void birkin_g2_player_death_update(void *player_ptr, s32 anim_bank, s32 anim_data) {
    BirkinG2Actor *work = player_ptr;
    RE2_FPTR_GET(k_birkin_g2_pl_death_tbl[work->state.b.sub], BirkinG2State3Fn)(work, anim_bank, anim_data);
}

void birkin_g2_player_impale_death(BirkinG2Actor *player, s32 anim_bank, s32 anim_data) {

    SVECTOR vec;
    BirkinG2ModelPart *p;

    switch (player->state.b.phase) {
    case G2_PL_IMPALE_INIT:
        player->anim.uw = G2_ANIM_PL_IMPALE;
        ((Re2GameState *)g_game_state)->status_flg |= G2_STATUS_FLAG_GRAPPLE;
        player->grapple_flags.u = 1;
        player->state.b.phase = G2_PL_IMPALE_ANIM;
        player->invuln_flags.u |= S8_SIGN_BIT;
        pad_rumble_add_small(G2_RUMBLE_IMPALE_INIT_S_DUR, 0);
        pad_rumble_add_large(G2_RUMBLE_IMPALE_INIT_L_DUR, G2_RUMBLE_POWER_LOW, G2_RUMBLE_IMPALE_INIT_L_DLY);
    case G2_PL_IMPALE_ANIM:
        if (player->anim.b.frame == G2_PL_IMPALE_PIERCE_FRAME) {
            sndmgr_queue_sfx_3d(G2_SFX_PL_IMPALE, &player->pos_x.w);
            p = &RE2_PTR_GET(player->parts, BirkinG2ModelPart)[8];
            p->flags |= G2_PART_FLAG_STAINED;
            p->stain.uw.rate = G2_STAIN_PL_IMPALE_RATE_A;
            p->stain.uw.color = G2_STAIN_PL_IMPALE_COLOR;
            p = RE2_PTR_GET(player->parts, BirkinG2ModelPart);
            p->stain.uw.rate = G2_STAIN_PL_IMPALE_RATE_B;
            p->stain.uw.color = G2_STAIN_PL_IMPALE_COLOR;
            p->flags |= G2_PART_FLAG_STAINED;
            pad_rumble_add_large(G2_RUMBLE_IMPALE_PIERCE_DUR, G2_RUMBLE_POWER_HIGH, 0);
            pad_rumble_add_ramp(G2_RUMBLE_IMPALE_RAMP_DUR, G2_RUMBLE_POWER_HIGH, G2_RUMBLE_IMPALE_HOLD_MAG, G2_RUMBLE_IMPALE_RAMP_DLY);
            pad_rumble_add_large(G2_RUMBLE_IMPALE_HOLD_DUR, G2_RUMBLE_IMPALE_HOLD_MAG, G2_RUMBLE_IMPALE_HOLD_DLY);
            pad_rumble_add_small(8, G2_RUMBLE_IMPALE_PULSE_1_DLY);
            pad_rumble_add_small(3, G2_RUMBLE_IMPALE_PULSE_2_DLY);
            pad_rumble_add_small(2, G2_RUMBLE_IMPALE_PULSE_3_DLY);
            pad_rumble_add_small(3, G2_RUMBLE_IMPALE_PULSE_4_DLY);
            pad_rumble_add_small(3, G2_RUMBLE_IMPALE_PULSE_5_DLY);
            pad_rumble_add_small(5, G2_RUMBLE_IMPALE_PULSE_6_DLY);
            pad_rumble_add_small(3, G2_RUMBLE_IMPALE_PULSE_7_DLY);
            pad_rumble_add_small(3, G2_RUMBLE_IMPALE_PULSE_8_DLY);
        }
        ((Re2GameState *)g_game_state)->pl_rot_y += ANGLE_180;
        actor_apply_grapple_offset(player, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), 0);
        ((Re2GameState *)g_game_state)->pl_rot_y -= ANGLE_180;
        player->state.b.phase += skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), G2_ANIM_STEP_DOUBLE);
        if (player->anim.b.frame >= 7 && !(player->anim.b.frame & 3)) {
            p = RE2_PTR_GET(player->parts, BirkinG2ModelPart);
            vec.vx = G2_PL_IMPALE_BLOOD_OFS_X;
            vec.vy = G2_CLAW_BLOOD_OFS_Y_IMPALE - (actor_rand_u8() & BYTE_MASK);
            vec.vz = G2_CLAW_BLOOD_OFS_XZ - ((actor_rand_u8() & BYTE_MASK) << 1);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) | G2_ESP_SCALE_1000, player->yaw.s, &p->xform.s.world.mtx, &vec);
        }
        if (player->anim.b.frame == G2_PL_IMPALE_DROP_FRAME_A || player->anim.b.frame == G2_PL_IMPALE_DROP_FRAME_B) {
            sndmgr_play_footstep_sfx(2, 0, player);
            p = RE2_PTR_GET(player->parts, BirkinG2ModelPart);
            vec.vx = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
            vec.vy = G2_CLAW_BLOOD_OFS_Y_IMPALE - (actor_rand_u8() & BYTE_MASK);
            vec.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) + G2_ESP_SCALE_1000,
                          (actor_rand_u8() & BYTE_MASK) << 4,
                          &p->xform.s.world.mtx, &vec);
            vec.vx = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
            vec.vy = G2_CLAW_BLOOD_OFS_Y_IMPALE - (actor_rand_u8() & BYTE_MASK);
            vec.vz = G2_SPARK_JITTER_HALF - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) | G2_ESP_IMPALE_BLOOD_ALT,
                          (actor_rand_u8() & BYTE_MASK) << 4,
                          &p->xform.s.world.mtx, &vec);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, G2_RUMBLE_POWER_HIGH, 0);
            if (player->anim.b.frame == G2_PL_IMPALE_DROP_FRAME_B) {
                pad_rumble_add_ramp(G2_RUMBLE_IMPALE_DROP_DUR, G2_RUMBLE_POWER_HIGH, 0, 6);
            }
        }
        break;
    case G2_PL_IMPALE_WAIT_INIT:
        player->timer.s = G2_PL_IMPALE_POST_WAIT;
        player->state.b.phase = G2_PL_IMPALE_WAIT;
    case G2_PL_IMPALE_WAIT:
        if (--player->timer.s == -1) {
            player->state.b.phase = G2_PL_IMPALE_DONE;
        }
        break;
    case G2_PL_IMPALE_DONE:
        break;
    }
}

void birkin_g2_update_eyeball_uv(s32 actor_ptr, s32 eye_part_ptr) {
    s8 arr1[3] = { 2, G2_EYE_POLY_REF_B, G2_EYE_POLY_REF_C };
    s8 arr2[15] = {
        G2_EYE_UV_POLY_0, G2_EYE_UV_POLY_1, G2_EYE_UV_POLY_2, G2_EYE_UV_POLY_3, G2_EYE_UV_POLY_4,
        G2_EYE_UV_POLY_5, G2_EYE_UV_POLY_6, G2_EYE_UV_POLY_7, G2_EYE_UV_POLY_8, G2_EYE_UV_POLY_9,
        G2_EYE_UV_POLY_10, G2_EYE_UV_POLY_11, G2_EYE_UV_POLY_12, G2_EYE_UV_POLY_13, G2_EYE_UV_POLY_14
    };
    s16 old_x, old_y;
    s32 v;

    old_x = g_birkin_g2_eye_uv_acc_x;
    old_y = g_birkin_g2_eye_uv_acc_y;

    if (g_birkin_g2_eye_uv_x > g_birkin_g2_eye_uv_target_x) {
        g_birkin_g2_eye_uv_acc_x = -1;
    }
    if (g_birkin_g2_eye_uv_x < g_birkin_g2_eye_uv_target_x) {
        g_birkin_g2_eye_uv_acc_x = 1;
    }
    if (g_birkin_g2_eye_uv_y > g_birkin_g2_eye_uv_target_y) {
        g_birkin_g2_eye_uv_acc_y = -1;
    }
    if (g_birkin_g2_eye_uv_y < g_birkin_g2_eye_uv_target_y) {
        g_birkin_g2_eye_uv_acc_y = 1;
    }
    if (-g_birkin_g2_eye_uv_acc_x == old_x) {
        g_birkin_g2_eye_uv_vel_x.full = (g_birkin_g2_eye_uv_vel_x.full * 2) / 3;
    }
    if (-g_birkin_g2_eye_uv_acc_y == old_y) {
        g_birkin_g2_eye_uv_vel_y.full = (g_birkin_g2_eye_uv_vel_y.full * 2) / 3;
    }
    if (g_birkin_g2_eye_uv_x == g_birkin_g2_eye_uv_target_x) {
        v = g_birkin_g2_eye_uv_vel_x.full;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_birkin_g2_eye_uv_x = g_birkin_g2_eye_uv_target_x;
            g_birkin_g2_eye_uv_acc_x = 0;
            g_birkin_g2_eye_uv_vel_x.full = 0;
        }
    }
    if (g_birkin_g2_eye_uv_y == g_birkin_g2_eye_uv_target_y) {
        v = g_birkin_g2_eye_uv_vel_y.full;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_birkin_g2_eye_uv_y = g_birkin_g2_eye_uv_target_y;
            g_birkin_g2_eye_uv_acc_y = 0;
            g_birkin_g2_eye_uv_vel_y.full = 0;
        }
    }
    old_x = g_birkin_g2_eye_uv_x;
    old_y = g_birkin_g2_eye_uv_y;
    g_birkin_g2_eye_uv_vel_x.full += g_birkin_g2_eye_uv_acc_x;
    g_birkin_g2_eye_uv_vel_y.full += g_birkin_g2_eye_uv_acc_y;
    g_birkin_g2_eye_uv_x += g_birkin_g2_eye_uv_vel_x.bytes.lo;
    g_birkin_g2_eye_uv_y += g_birkin_g2_eye_uv_vel_y.bytes.lo;
    if (g_birkin_g2_eye_uv_x > 8) {
        g_birkin_g2_eye_uv_x = 8;
    }
    if (g_birkin_g2_eye_uv_x < -8) {
        g_birkin_g2_eye_uv_x = -8;
    }
    if (g_birkin_g2_eye_uv_y > 8) {
        g_birkin_g2_eye_uv_y = 8;
    }
    if (g_birkin_g2_eye_uv_y < -8) {
        g_birkin_g2_eye_uv_y = -8;
    }
    { s16 dx = g_birkin_g2_eye_uv_x - old_x; s16 dy = g_birkin_g2_eye_uv_y - old_y; actor_scroll_part_tex_uv(RE2_PTR(void, eye_part_ptr), dy, dx, g_em_eyeball_tex_slot); }
}

void birkin_g2_update_eyelid_morph(void *actor_ptr, void *eye_part_ptr) {
    BirkinG2Actor *work = actor_ptr;
    RE2_FPTR_GET(k_birkin_g2_eyelid_morph_tbl[work->eyelid_mode.u], k_birkin_g2_eyelid_morph_tbl_PcFn)(work, eye_part_ptr);
}

void birkin_g2_eyelid_idle(void) {

}

void birkin_g2_eyelid_blink(BirkinG2Actor *actor, Re2PartsWork *eye_part) {
    switch (actor->eyelid_step.u) {
    case G2_BLINK_CLOSE:
        RE2_PTR_GET(eye_part->morph_weights, Re2MorphWork)->weight_a += FX_QUARTER;
        if (RE2_PTR_GET(eye_part->morph_weights, Re2MorphWork)->weight_a > FX_ONE) {
            RE2_PTR_GET(eye_part->morph_weights, Re2MorphWork)->weight_a = FX_ONE;
            actor->eyelid_step.u = G2_BLINK_OPEN;
            actor->eyelid_timer = 0;
            g_birkin_g2_eye_uv_target_y = 7 - (actor_rand_u8() & BYTE_MASK) % G2_EYE_UV_BLINK_SPAN_U;
            g_birkin_g2_eye_uv_target_x = 7 - (actor_rand_u8() & BYTE_MASK) % G2_EYE_UV_BLINK_SPAN_U;
        }
        break;
    case G2_BLINK_OPEN:
        RE2_PTR_GET(eye_part->morph_weights, Re2MorphWork)->weight_a -= actor->eyelid_timer;
        actor->eyelid_timer += G2_EYELID_TIMER_STEP;
        if (RE2_PTR_GET(eye_part->morph_weights, Re2MorphWork)->weight_a < 0) {
            RE2_PTR_GET(eye_part->morph_weights, Re2MorphWork)->weight_a = 0;
            actor->eyelid_mode.s = 0;
            actor->eyelid_step.u = 0;
            g_birkin_g2_eye_uv_target_y = 0;
            g_birkin_g2_eye_uv_target_x = 0;
        }
        break;
    }
    morph_anim_eval_part_and_bones(actor, eye_part);
}

void birkin_g2_eyelid_twitch(BirkinG2Actor *actor, Re2PartsWork *eye_part) {
    switch (actor->eyelid_step.u) {
    case G2_TWITCH_CLOSE:
        RE2_PTR_GET(eye_part->morph_weights, Re2MorphWork)->weight_a += FX_QUARTER;
        if (RE2_PTR_GET(eye_part->morph_weights, Re2MorphWork)->weight_a > G2_EYELID_TWITCH_MAX) {
            RE2_PTR_GET(eye_part->morph_weights, Re2MorphWork)->weight_a = G2_EYELID_TWITCH_MAX;
            actor->eyelid_step.u = G2_TWITCH_OPEN_STEP;
            actor->eyelid_timer = 0;
            actor->eyelid_pad = 3;
        }
        break;
    case G2_TWITCH_OPEN_STEP:
        RE2_PTR_GET(eye_part->morph_weights, Re2MorphWork)->weight_a -= G2_EYELID_TWITCH_STEP;
        actor->eyelid_timer += G2_EYELID_TIMER_STEP;
        if (--actor->eyelid_pad == -1) {
            actor->eyelid_pad = 3;
            actor->eyelid_step.u = G2_TWITCH_CLOSE_STEP;
        }
        break;
    case G2_TWITCH_CLOSE_STEP:
        RE2_PTR_GET(eye_part->morph_weights, Re2MorphWork)->weight_a += G2_EYELID_TWITCH_STEP;
        actor->eyelid_timer -= G2_EYELID_TIMER_STEP;
        if (--actor->eyelid_pad == -1) {
            actor->eyelid_pad = 3;
            actor->eyelid_step.u = G2_TWITCH_OPEN_STEP;
        }
        break;
    }
    g_birkin_g2_eye_uv_target_y = 7 - ((u8)actor_rand_u8() % G2_EYE_UV_RAND_SPAN_U);
    g_birkin_g2_eye_uv_target_x = 7 - ((u8)actor_rand_u8() % G2_EYE_UV_RAND_SPAN_U);
    morph_anim_eval_part_and_bones(actor, eye_part);
}

void birkin_g2_get_right_claw_matrix(void *actor_ptr, s32 out_mtx) {
    BirkinG2Actor *work = actor_ptr;
    u8 *rot_mtx;
    BirkinG2ModelPart *parts;

    rot_mtx = work->rot_mtx;
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    gte_rot_matrix_yxz(&work->rot_x, rot_mtx);
    gte_comp_matrix_asm(rot_mtx, parts[0].xform.s.local_mtx, RE2_PTR(void, out_mtx));
    gte_comp_matrix_asm(RE2_PTR(void, out_mtx), parts[1].xform.s.local_mtx, RE2_PTR(void, out_mtx));
    gte_comp_matrix_asm(RE2_PTR(void, out_mtx), parts[2].xform.s.local_mtx, RE2_PTR(void, out_mtx));
    gte_comp_matrix_asm(RE2_PTR(void, out_mtx), parts[4].xform.s.local_mtx, RE2_PTR(void, out_mtx));
    gte_comp_matrix_asm(RE2_PTR(void, out_mtx), parts[5].xform.s.local_mtx, RE2_PTR(void, out_mtx));
    gte_comp_matrix_asm(RE2_PTR(void, out_mtx), parts[6].xform.s.local_mtx, RE2_PTR(void, out_mtx));
}

void birkin_g2_get_left_hand_matrix(void *actor_ptr, s32 out_mtx) {
    BirkinG2Actor *work = actor_ptr;
    u8 *rot_mtx;
    BirkinG2ModelPart *parts;

    rot_mtx = work->rot_mtx;
    parts = RE2_PTR_GET(work->parts, BirkinG2ModelPart);
    gte_rot_matrix_yxz(&work->rot_x, rot_mtx);
    gte_comp_matrix_asm(rot_mtx, parts[0].xform.s.local_mtx, RE2_PTR(void, out_mtx));
    gte_comp_matrix_asm(RE2_PTR(void, out_mtx), parts[1].xform.s.local_mtx, RE2_PTR(void, out_mtx));
    gte_comp_matrix_asm(RE2_PTR(void, out_mtx), parts[2].xform.s.local_mtx, RE2_PTR(void, out_mtx));
    gte_comp_matrix_asm(RE2_PTR(void, out_mtx), parts[9].xform.s.local_mtx, RE2_PTR(void, out_mtx));
    gte_comp_matrix_asm(RE2_PTR(void, out_mtx), parts[10].xform.s.local_mtx, RE2_PTR(void, out_mtx));
    gte_comp_matrix_asm(RE2_PTR(void, out_mtx), parts[11].xform.s.local_mtx, RE2_PTR(void, out_mtx));
}
