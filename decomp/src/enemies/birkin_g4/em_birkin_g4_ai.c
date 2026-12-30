/* enemies/birkin_g4/em_birkin_g4_ai.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Birkin G4 packed actor routine states & sub-state indices */
#define G4_RTN_BEAST_PROWL           RE2_BE4(0x01030000)
#define G4_RTN_BEAST_CHARGE          RE2_BE4(0x01040000)
#define G4_RTN_LEAP_POUNCE           RE2_BE4(0x01050000)
#define G4_RTN_LEAP_POUNCE_WINDUP    RE2_BE4(0x01050100)
#define G4_RTN_LEAP_LAND             RE2_BE4(0x01060000)
#define G4_RTN_WALL_KICK             RE2_BE4(0x01070000)
#define G4_RTN_BIPED_RETREAT         RE2_BE4(0x01080000)
#define G4_RTN_HOWL                  RE2_BE4(0x010A0000)
#define G4_RTN_EVADE_HOP             RE2_BE4(0x010B0000)
#define G4_RTN_CROUCH_LEAP           RE2_BE4(0x010C0000)
#define G4_RTN_BITE_LUNGE            RE2_BE4(0x010E0000)
#define G4_RTN_MAUL_GRAB             RE2_BE4(0x010F0000)
#define G4_RTN_CRATE_JUMP_UP         RE2_BE4(0x01100000)
#define G4_RTN_CRATE_JUMP_NEXT       RE2_BE4(0x01110000)
#define G4_SUB_INTRO_DROP            13
#define G4_SUB_CRATE_JUMP_NEXT       17
#define G4_PL_RTN_GRABBED            RE2_BE4(0x05000000)
#define G4_PL_RTN_DEATH_BASE         RE2_BE4(0x06000000)
#define G4_PL_RTN_MAUL_DEATH         RE2_BE4(0x06020000)

/* Birkin G4 system, player, actor, form & AI bitflags */
#define G4_SYS_FLG_FREEZE            0x20000000
#define G4_PL_FLG_EASY_MODE          0x0020
#define G4_PL_FLG_DEATH_CAM          0x0100
#define G4_FLG_AIR_ELEVATED          0x0400
#define G4_FLG_MAUL_LOCK             0x1000
#define G4_FLG_BEAST_MODE            0x2000
#define G4_FLG_INIT_BITS             0x1C000000
#define G4_FLG_XFORM_DONE_CLR        0xEFFFFFFF
#define G4_FORM_FLG_HIDDEN           0x4000
#define G4_FORM_FLG_HIDDEN_CLR       0xBFFF
#define G4_STANCE_FLG_CAN_LEAP       0x0800
#define G4_EVENT_FLG_XFORM_DONE      0x0010
#define G4_AI_FLG_FLINCH_ACTIVE      0x0001
#define G4_AI_FLG_FLINCH_CLR         0xFFFE
#define G4_AI_FLG_HIT_LANDED         0x0002
#define G4_AI_FLG_LEAP_COMMIT        0x0004
#define G4_AI_FLG_WALL_KICKED        0x0008
#define G4_AI_FLG_FALLING            0x0010
#define G4_AI_FLG_ON_CRATE           0x0020
#define G4_AI_FLG_WIDE_BG_COL        0x0040
#define G4_AI_FLG_WIDE_BG_CLR        0xFFBF
#define G4_AI_FLG_AIRBORNE           0x0080
#define G4_AI_FLG_AIRBORNE_LEAP      0x0084
#define G4_AI_FLG_DEAD_PENDING       0x0100
#define G4_AI_FLG_DEAD_CHECK_MASK    0x0180
#define G4_AI_FLG_DAMAGE_INTERRUPT   0x0200
#define G4_AI_FLG_FLINCHING          0x0400
#define G4_AI_FLG_FLINCHING_CLR      0xFBFF
#define G4_AI_FLG_EYE_LOCK           0x0800
#define G4_AI_FLG_COL_LOCK           0x1000
#define G4_AI_FLG_COL_LOCK_CLR       0xEFFF
#define G4_AI_FLG_LAND_CLR           0xFF43
#define G4_BG_COL_OBSTACLE           0x0500
#define G4_BG_COL_WIDE               0x0600
#define G4_BG_COL_WALL_KICK          0x1100
#define G4_CHARGE_PHASE_DECEL        0x40
#define G4_CHARGE_PHASE_STOP_START   (-0x7F)
#define G4_CHARGE_PHASE_INTERRUPT    (-0x40)

/* Birkin G4 packed animation state words & step flags */
#define G4_ANIM_BLEND_0F             0x0F00
#define G4_ANIM_CHARGE               RE2_BE4(0x00000700)
#define G4_ANIM_BIPED_WALK           RE2_BE4(0x02001F00)
#define G4_ANIM_BEAST_PROWL          RE2_BE4(0x05000F00)
#define G4_ANIM_LEAP_WINDUP          RE2_BE4(0x06000700)
#define G4_ANIM_CROUCH_LAUNCH        RE2_BE4(0x06080700)
#define G4_ANIM_WALL_KICK_R          RE2_BE4(0x07000F00)
#define G4_ANIM_BIPED_FLINCH         RE2_BE4(0x08050700)
#define G4_ANIM_ROAR_SHORT           RE2_BE4(0x09000700)
#define G4_ANIM_SLASH_FOLLOWUP       RE2_BE4(0x09000F00)
#define G4_ANIM_XFORM_ROAR           RE2_BE4(0x0A000700)
#define G4_ANIM_ROAR_FULL            RE2_BE4(0x0A000F00)
#define G4_ANIM_XFORM_KNEEL          RE2_BE4(0x0B000F00)
#define G4_ANIM_XFORM_MORPH          RE2_BE4(0x0C000F00)
#define G4_ANIM_LEAP_APEX            RE2_BE4(0x0D000F00)
#define G4_ANIM_LEAP_FALL            RE2_BE4(0x0E000F00)
#define G4_ANIM_WALL_KICK_FALL       RE2_BE4(0x0E000300)
#define G4_ANIM_LEAP_LAND            RE2_BE4(0x0F020300)
#define G4_ANIM_WALL_KICK_L          RE2_BE4(0x10000F00)
#define G4_ANIM_HOWL                 RE2_BE4(0x12000F00)
#define G4_ANIM_EVADE_HOP            RE2_BE4(0x13000F00)
#define G4_ANIM_EVADE_LAND           RE2_BE4(0x14060800)
#define G4_ANIM_CROUCH_DOWN          RE2_BE4(0x15000F00)
#define G4_ANIM_CROUCH_HOLD          RE2_BE4(0x16000F00)
#define G4_ANIM_INTRO_HANG           RE2_BE4(0x17000000)
#define G4_ANIM_INTRO_LAND           RE2_BE4(0x19050300)
#define G4_ANIM_BITE_LUNGE           RE2_BE4(0x1A000F00)
#define G4_ANIM_MAUL_GRAB            RE2_BE4(0x1B000700)
#define G4_ANIM_FLG_HIT_WINDOW       0x00010000
#define G4_SKEL_STEP_RETREAT_BLEND   0x00010080

/* Birkin G4 skeleton part indices, matrix byte offsets & IK limits */
#define G4_PART_COUNT                27
#define G4_PART_ROOT                 0
#define G4_PART_TORSO_LOWER          9
#define G4_PART_JAW_CHEST            10
#define G4_PART_L_SHOULDER           12
#define G4_PART_L_ARM                13
#define G4_PART_R_SHOULDER           16
#define G4_PART_R_CLAW_TIP           19
#define G4_PART_HEAD_AIM             26
#define G4_PART_MTX_OFS(idx)         ((idx) * 0x178 + 0x38)
#define G4_PL_PART0_MTX_OFS          0x0038
#define G4_ENEMY_ID_BASE             0x10
#define G4_IK_LIMIT_A                0x10
#define G4_IK_LIMIT_B                0x20
#define G4_IK_LIMIT_C                0xE4
#define G4_IK_LIMIT_D                0xD4

/* Birkin G4 HP, collision, shadows, FOV angles, ranges, timers & physics */
#define G4_LIFE_NORMAL               1000
#define G4_LIFE_EASY                 900
#define G4_LIFE_XFORM_THRESH         700
#define G4_LIFE_BEAST_NORMAL         700
#define G4_LIFE_BEAST_EASY           500
#define G4_HIT_CNT_INIT              (-126)
#define G4_INIT_MORPH_PARAM          100
#define G4_SHADOW_RAD_X_BASE         2300
#define G4_SHADOW_RAD_Z_BASE         1300
#define G4_SHADOW_RAD_X_SCALE        23
#define G4_SHADOW_RAD_Z_SCALE        13
#define G4_SHADOW_RAD_DIV            100
#define G4_EYE_RAND_SPAN_U           14U
#define G4_SHADOW_INIT_SIZE          0x070805DC
#define G4_COL_OFS_X_INIT            400
#define G4_COL_Y_BIPED               2000
#define G4_COL_Y_BEAST               1500
#define G4_COL_SIZE_INIT             1100
#define G4_COL_SIZE_MAX_U            1400U
#define G4_COL_SIZE_CRATE            500
#define G4_COL_SIZE_GROW_STEP        10
#define G4_COL_SHRINK_XFORM          50
#define G4_SEC_COL_SIZE              1000
#define G4_HIT_RAD_BONUS             800
#define G4_OBSTACLE_CHECK_RAD        1700

#define G4_ANGLE_WIDE_FOV            0x05F4
#define G4_ANGLE_MED_FOV             0x0338
#define G4_ANGLE_LEAP_FOV            0x02C8
#define G4_ANGLE_DIAG_BACK           0x0A00
#define G4_TURN_FAST                 0x0040
#define G4_TURN_MED                  0x0020
#define G4_TURN_SLOW                 0x0010

#define G4_DIST_BIPED_RETREAT_U      2000U
#define G4_DIST_BIPED_RETREAT_SLASH  2501
#define G4_DIST_BIPED_SLASH_U        4000U
#define G4_DIST_SLASH_CLOSE          2500
#define G4_DIST_SLASH_COMBO_MAX      4000
#define G4_DIST_SLASH_CANCEL         5000
#define G4_DIST_PROWL_HOWL_U         2500U
#define G4_DIST_PROWL_LEAP_MIN_U     3001U
#define G4_DIST_PROWL_BITE_MAX_U     3300U
#define G4_DIST_PROWL_EVADE_MAX_U    3500U
#define G4_DIST_PROWL_MAUL_MAX_U     3800U
#define G4_DIST_PROWL_CHARGE_MIN_U   8001U
#define G4_DIST_CHARGE_DECEL_U       4500U
#define G4_DIST_BITE_EVADE_MAX       3600
#define G4_ARENA_MIN_X               (-20900)
#define G4_ARENA_MAX_X               (-6200)
#define G4_ARENA_MIN_Z               (-24500)
#define G4_ARENA_MAX_Z               (-7700)
#define G4_CRATE_FLOOR_Y             (-3600)
#define G4_CRATE_FLOOR_HIGH_Y        (-3800)
#define G4_CRATE_FLOOR_DROP_Y        (-3599)
#define G4_LEAP_PRE_HIT_MIN_Y        (-1499)
#define G4_LEAP_FALL_HIT_MIN_Y       (-1999)
#define G4_WALL_KICK_MAX_Y           (-3200)
#define G4_LEAP_VEL_X_MIN            400
#define G4_LEAP_VEL_X_MAX            600
#define G4_LEAP_VEL_X_OUTER_BONUS    300
#define G4_LEAP_VEL_Y_INIT           (-900)
#define G4_WALL_KICK_INIT_VEL_X      400
#define G4_WALL_KICK_ACCEL_X         100
#define G4_WALL_KICK_FALL_VEL_Y      100
#define G4_EVADE_VEL_X_DEFAULT       550
#define G4_EVADE_VEL_Y_DEFAULT       (-400)
#define G4_EVADE_VEL_Y_NODE          (-600)
#define G4_CLAW_HIT_UPPER_OFS_Y      600
#define G4_CLAW_FLOOR_QUERY_RAD      600
#define G4_BLOOD_SPRAY_STEP_X        100
#define G4_BLOOD_SPRAY_BASE_Y        200
#define G4_BLOOD_SPRAY_DELTA_X       (-100)
#define G4_RUMBLE_AMP_MED            150
#define G4_RUMBLE_AMP_HIGH           200

#define G4_XFORM_PULSE_TICKS         150
#define G4_XFORM_BLOOD_TICK_A        80
#define G4_XFORM_BLOOD_TICK_B        30
#define G4_XFORM_WEIGHT_STEP_A       48
#define G4_XFORM_WEIGHT_STEP_B       64
#define G4_XFORM_SHADOW_X_STEP       100
#define G4_XFORM_SHADOW_Z_STEP       10
#define G4_XFORM_JAW_FRAME_A         120
#define G4_XFORM_JAW_FRAME_B         140
#define G4_XFORM_SPRAY_END_FRAME     45
#define G4_COOLDOWN_SLASH            10
#define G4_COOLDOWN_SHORT            15
#define G4_COOLDOWN_MED              30
#define G4_COOLDOWN_SPECIAL          60
#define G4_COOLDOWN_LONG             90
#define G4_COOLDOWN_MAUL             150
#define G4_COOLDOWN_MAUL_KILL        250
#define G4_RETREAT_TICKS             40U
#define G4_PROWL_CRATE_CD_MAX_U      45U
#define G4_PROWL_JUMP_TIMER_A_U      101U
#define G4_PROWL_JUMP_TIMER_B_U      151U
#define G4_PROWL_JUMP_TIMER_C_U      201U
#define G4_PROWL_EVADE_TICKS_U       151U
#define G4_PROWL_VEL_TURN_LOW        21
#define G4_PROWL_VEL_TURN_HIGH       31
#define G4_CHARGE_STUCK_TICKS        91
#define G4_CHARGE_HIT_VEL_MIN        201
#define G4_CHARGE_HIT_OFS_X          1400
#define G4_CHARGE_HIT_RAD            1500
#define G4_CHARGE_DMG                20
#define G4_SLASH_DMG                 15
#define G4_SLASH_FOLLOWUP_FRAME      26
#define G4_LEAP_TAKEOFF_FRAME        19
#define G4_LEAP_PRE_HIT_FRAME        16
#define G4_LEAP_GRAVITY_STEP         120
#define G4_EVADE_LAUNCH_FRAME        18
#define G4_EVADE_GRAVITY_STEP        140
#define G4_EVADE_FLOOR_CHECK_RAD     1400
#define G4_CRATE_JUMP_VEL_Y_UP       (-1100)
#define G4_CRATE_JUMP_VEL_Y_NEXT     (-800)
#define G4_CRATE_JUMP_STEPS_UP       18
#define G4_CRATE_JUMP_STEPS_NEXT     16
#define G4_INTRO_GRAVITY_STEP        30
#define G4_MAUL_DMG_BASE             70
#define G4_MAUL_LIFE_THRESH          171
#define G4_MAUL_LIFE_LEAVE           100
#define G4_MAUL_STAIN_FRAME          30
#define G4_MAUL_STAIN_TIMER          48
#define G4_MAUL_STAIN_COLOR          0x00202020
#define G4_CLAW_STAIN_TIMER          64
#define G4_CLAW_STAIN_COLOR          0x00000030
#define G4_CLAW_BLOOD_VY_BASE        0x04E8
#define G4_SFX_PROWL_STEP            11
#define G4_SFX_CHARGE_ROAR           10
#define G4_SFX_DAMAGE_HIT            13
#define G4_ESP_YAW_RAND_SCALE        16
#define G4_CHARGE_SWERVE_MED_POS     50
#define G4_CHARGE_SWERVE_MED_NEG     206
#define G4_CHARGE_SWERVE_LOW_POS     40
#define G4_CHARGE_SWERVE_LOW_NEG     216
#define G4_CHARGE_SWERVE_HIGH_POS    80
#define G4_CHARGE_SWERVE_HIGH_NEG    176
#define G4_CRATE_LEAP_VEL_DIV        21
#define G4_RUMBLE_DUR_POUNCE         10
#define G4_WALLKICK_SLIDE_END_FRM    15
#define G4_WALLKICK_SLIDE_DECEL      40
#define G4_WALLKICK_DROP_START_FRM   14
#define G4_WALLKICK_DROP_BASE_Y      20
#define G4_WALLKICK_LAUNCH_FRM       22
#define G4_RETREAT_DECEL_FRM_U       21U
#define G4_BLOOD_SPRAY_MAX_TICKS     17
#define G4_FLINCH_METER_THRESH       12
#define G4_DMG_JUMP_TIMER_BONUS      20

/* Birkin G4 ESP effect IDs, scale bases & blood spray parameters */
#define G4_ESP_VARIANT_BIT           0x00010000
#define G4_ESP_BLOOD_HEAVY_A         0x00011000
#define G4_ESP_BLOOD_MAUL_BURST      0x00011FA0
#define G4_ESP_BLOOD_SPRAY_BIG       0x000217D0
#define G4_ESP_BLOOD_SPRAY_MED       0x00020C18
#define G4_ESP_SPARK_CLAW            0x01061FA0
#define G4_ESP_BANK_ACID             0x040F0000
#define G4_ESP_BANK_FLAME            0x05040000
#define G4_ESP_BANK_ROCKET           0x06000000
#define G4_ESP_SCALE_TINY            0x0448
#define G4_ESP_SCALE_SMALL           0x0830
#define G4_ESP_SCALE_MED             0x0C18
#define G4_ESP_SCALE_BASE            0x1000
#define G4_ESP_SCALE_LARGE           0x13E8
#define G4_ESP_SCALE_XL              0x17D0
#define G4_ESP_SCALE_XXL             0x1BB8
#define G4_ESP_SCALE_HUGE            0x1FA0
#define G4_ESP_SCALE_BLAST_A         0x2388
#define G4_ESP_SCALE_BLAST_B         0x2770
#define G4_ESP_SCALE_BLAST_C         0x3AF8
#define G4_ESP_SCALE_BLAST_D         0x46B0
#define G4_ESP_ROCKET_TOP_VY_BASE    0xFE28
#define G4_ESP_BLOOD_SPRAY_BASE      0x065C
#define G4_ESP_BLOOD_SPRAY_STEP      0x0024
#define G4_ESP_BLOOD_SPRAY_END_STEP  0x001E
#define G4_BLOOD_OFS_X_A             1900
#define G4_BLOOD_OFS_X_B             2000
#define G4_BLOOD_OFS_X_MAUL_A        2156
#define G4_BLOOD_OFS_X_MAUL_B        2256
#define G4_BLOOD_PL_OFS_Y            (-200)
#define G4_DMG_BLOOD_OFS_X           200
#define G4_DMG_BLOOD_OFS_Y           (-200)
#define G4_DMG_BLOOD_VEL_BASE        300
#define G4_DMG_BLOOD_LOW_X           150
#define G4_DMG_BLOOD_LOW_Y_A         800
#define G4_DMG_BLOOD_LOW_Y_B         700
#define G4_DMG_BLOOD_HIGH_Y          (-700)

/* Birkin G4 controller rumble presets */
#define G4_RUMBLE_AMP_LIGHT          80
#define G4_RUMBLE_AMP_LAND           100
#define G4_RUMBLE_AMP_MAUL_INIT      120
#define G4_RUMBLE_AMP_MAX            250
#define G4_RUMBLE_DUR_CHARGE         15
#define G4_RUMBLE_DUR_MAUL_INIT      20
#define G4_RUMBLE_DUR_MAUL_HOLD      70
#define G4_RUMBLE_DUR_MAUL_HIT       13
#define G4_RUMBLE_DUR_MAUL_END       10
#define G4_RUMBLE_DELAY_11           11
#define G4_RUMBLE_DELAY_15           15
#define G4_RUMBLE_DELAY_20           20
#define G4_RUMBLE_DELAY_25           25
#define G4_RUMBLE_DELAY_40           40
#define G4_RUMBLE_DELAY_45           45
#define G4_RUMBLE_DELAY_50           50
#define G4_RUMBLE_DELAY_65           65
#define G4_RUMBLE_DELAY_70           70

enum BirkinG4TransformStep {
    G4_XFORM_INIT       = 0,
    G4_XFORM_KNEEL      = 1,
    G4_XFORM_PULSE_INIT = 2,
    G4_XFORM_PULSE_LOOP = 3,
    G4_XFORM_MORPH_INIT = 4,
    G4_XFORM_MORPH_PLAY = 5,
    G4_XFORM_ROAR_INIT  = 6,
    G4_XFORM_ROAR_PLAY  = 7,
    G4_XFORM_PROWL_INIT = 8,
    G4_XFORM_PROWL_WAIT = 9
};

enum BirkinG4WalkStep {
    G4_WALK_INIT = 0,
    G4_WALK_LOOP = 1
};

enum BirkinG4SlashStep {
    G4_SLASH_INIT          = 0,
    G4_SLASH_SWING         = 1,
    G4_SLASH_FOLLOWUP_INIT = 2,
    G4_SLASH_FOLLOWUP_PLAY = 3,
    G4_SLASH_WAIT_DEAD     = 4
};

enum BirkinG4ProwlStep {
    G4_PROWL_INIT = 0,
    G4_PROWL_LOOP = 1
};

enum BirkinG4ChargeStep {
    G4_CHARGE_INIT = 0,
    G4_CHARGE_RUN  = 1
};

enum BirkinG4PounceStep {
    G4_POUNCE_INIT      = 0,
    G4_POUNCE_WINDUP    = 1,
    G4_POUNCE_TAKEOFF   = 2,
    G4_POUNCE_APEX_INIT = 3,
    G4_POUNCE_AIRBORNE  = 4
};

enum BirkinG4LandStep {
    G4_LAND_INIT    = 0,
    G4_LAND_RECOVER = 1,
    G4_LAND_FINISH  = 2
};

enum BirkinG4WallKickStep {
    G4_WALLKICK_INIT  = 0,
    G4_WALLKICK_CLING = 1,
    G4_WALLKICK_FALL  = 2
};

enum BirkinG4RetreatStep {
    G4_RETREAT_INIT = 0,
    G4_RETREAT_WALK = 1
};

enum BirkinG4RoarStep {
    G4_ROAR_INIT = 0,
    G4_ROAR_PLAY = 1
};

enum BirkinG4HowlStep {
    G4_HOWL_INIT = 0,
    G4_HOWL_PLAY = 1
};

enum BirkinG4EvadeStep {
    G4_EVADE_INIT     = 0,
    G4_EVADE_WINDUP   = 1,
    G4_EVADE_LAUNCH   = 2,
    G4_EVADE_AIRBORNE = 3,
    G4_EVADE_LAND     = 4
};

enum BirkinG4EvadeDir {
    G4_EVADE_DIR_TOWARD     = 0,
    G4_EVADE_DIR_DIAG_FRONT = 1,
    G4_EVADE_DIR_SIDE       = 2,
    G4_EVADE_DIR_DIAG_BACK  = 3,
    G4_EVADE_DIR_BACK       = 4,
    G4_EVADE_DIR_NODE       = 5
};

enum BirkinG4CrouchStep {
    G4_CROUCH_INIT   = 0,
    G4_CROUCH_DOWN   = 1,
    G4_CROUCH_HOLD   = 2,
    G4_CROUCH_LAUNCH = 3
};

enum BirkinG4IntroStep {
    G4_INTRO_WAIT       = 0,
    G4_INTRO_DROP_START = 1,
    G4_INTRO_FALLING    = 2,
    G4_INTRO_LAND       = 3,
    G4_INTRO_ROAR_INIT  = 4,
    G4_INTRO_ROAR_PLAY  = 5,
    G4_INTRO_DONE       = 6
};

enum BirkinG4BiteStep {
    G4_BITE_INIT  = 0,
    G4_BITE_LUNGE = 1
};

enum BirkinG4MaulStep {
    G4_MAUL_INIT = 0,
    G4_MAUL_LOOP = 1
};

enum BirkinG4CrateJumpStep {
    G4_CRATE_INIT      = 0,
    G4_CRATE_WINDUP    = 1,
    G4_CRATE_TAKEOFF   = 2,
    G4_CRATE_APEX_INIT = 3,
    G4_CRATE_AIRBORNE  = 4
};

enum BirkinG4BloodSprayState {
    G4_BLOOD_IDLE  = 0,
    G4_BLOOD_START = 1,
    G4_BLOOD_SPRAY = 2
};

enum BirkinG4FlinchStep {
    G4_FLINCH_INIT = 0,
    G4_FLINCH_PLAY = 1
};

typedef union {
    s32 w;
    u32 uw;
    struct {
        RE2_BE_PAIR(s16 hi, s16 lo);
    } s;
    struct {
        RE2_BE_PAIR(s16 hi, u16 lo);
    } u;
} BirkinG4Split32;
typedef struct {
    u8 b0, b1, b2, b3;
    s16 h4, h6, h8, hA;
    u8 pad0C[0x10];
} BirkinG4EyeUvState;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} BirkinG4ScaBox;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u32 w;
} BirkinG4AnimWord;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 x;
    s16 z;
} BirkinG4EvadeNode;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} BirkinG4Vec3s;
typedef struct {
    s16 x;
    s16 z;
} BirkinG4CrateNode;
typedef struct {
    s32 m[8];
} BirkinG4RawMtx32;
typedef struct {
    u16 min_x;
    u16 min_z;
    u16 width_x;
    u16 width_z;
} BirkinScaHit;
typedef struct {
    u32 flags;
    u8 pad_04[0x34];
    union {
        MATRIX mtx;
        struct {
            u8 rot[0x14];
            union {
                s32 pos[3];
                struct {
                    BirkinG4Split32 x;
                    BirkinG4Split32 y;
                    BirkinG4Split32 z;
                } s;
            } tr;
        } w;
    } world;
    u8 pad_58[0xC8];
    RE2_PTR_CELL(Re2MorphWork) morph_ctrl;
    u8 pad_124[0xC];
    union {
        struct {
            s32 stain_timer;
            s32 stain_color;
        } stain;
        struct {
            s16 ofs_x;
            s16 ofs_y;
            s16 limit_a;
            s16 limit_b;
            s16 limit_c;
            s16 limit_d;
        } ik;
    } u130;
    u8 pad_13C[0x3C];
} BirkinPartWork;
typedef struct BirkinG4Work {
    u32 flags;
    union {
        s32 s;
        u32 u;
        u8 arr[4];
        struct {
            u8 main;
            Re2I8 sub;
            u8 step;
            u8 sub_step;
        } state;
    } routine;
    u8 actor_id;
    u8 pad_09[4];
    u8 col_slot_mask;
    u8 pad_0E[0x1A];
    BirkinG4Split32 pos_x;
    s32 pos_y;
    BirkinG4Split32 pos_z;
    u8 pad_34[0x32];
    Re2I16 yaw;
    u8 pad_68[0xB8];
    union {
        Vec3 vec;
        struct {
            s32 x;
            s32 y;
            s32 z;
        } s;
    } col_pos;
    Re2I16 col_half_w;
    Re2I16 col_half_d;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    Re2I16 col_size_x;
    Re2I16 col_size_z;
    s16 col_size_y;
    u8 pad_13C[4];
    s32 tail_col_x;
    u8 pad_144[4];
    s32 tail_col_z;
    s16 sec_col_half_w;
    s16 sec_col_half_d;
    s16 sec_col_ofs_x;
    s16 sec_col_ofs_z;
    s16 sec_col_ofs_y;
    s16 sec_col_size_x;
    s16 sec_col_size_z;
    s16 sec_col_size_y;
    u8 pad_15C[0x46];
    Re2I8 floor_no;
    u8 pad_1A3;
    s32 anim_bank_a;
    u8 pad_1A8[2];
    u16 form_flags;
    u32 bg_hit_flags;
    u8 pad_1B0[0x30];
    Re2I16 vel_x;
    Re2I16 vel_y;
    s16 vel_z;
    u8 pad_1E6[2];
    union {
        s32 word;
        u32 uword;
        struct {
            u8 motion;
            u8 frame;
            u8 flags;
            u8 step;
        } parts;
    } anim;
    u8 pad_1EC;
    s8 hit_cnt_high;
    s8 hit_cnt_mid;
    s8 hit_cnt_low;
    u16 stance_flags;
    s16 life;
    Re2I16 timer_a;
    Re2I16 timer_b;
    u8 pad_1F8[8];
    u16 grapple_x;
    u8 pad_202[2];
    u16 grapple_z;
    Re2I8 phase_a;
    Re2I8 phase_b;
    RE2_PTR_CELL(Re2ShadowSlot) shadow_slot;
    u8 pad_20C[8];
    RE2_PTR_CELL(u32) anim_flags_ptr;
    s32 anim_bank_b;
    u8 pad_21C[8];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad_22C[8];
    RE2_PTR_CELL(BirkinPartWork) parts;
    u8 pad_238[0x24];
    Re2I8 hit_flags;
    s8 aim_part_idx;
    s16 floor_y;
    Re2I16 target_x;
    Re2I16 target_z;
    s16 col_param_a;
    u8 pad_266[2];
    s16 col_param_b;
    u8 pad_26A[2];
    s16 col_param_c;
    u8 hit_zone;
    Re2I8 damage_cnt;
    u16 event_flags;
    u8 pad_272[0x12];
    s32 hitbox_count;
    u8 pad_288[2];
    s16 hit_radius_bonus;
    u32 dist_to_player;
    u8 pad_290[8];
    union {
        s32 s;
        u32 u;
    } saved_routine;
    u8 pad_29C[8];
    RE2_PTR_CELL(void) morph_cb;
    u8 pad_2A8[0xC];
    s16 turn_target_yaw;
    u16 ai_flags;
    Re2I8 flinch_decay_timer;
    Re2I8 flinch_meter;
    Re2I8 attack_cooldown;
    u8 wall_kick_flag;
    Re2I8 heavy_hit_flag;
    s8 blood_spray_timer;
    u16 blood_spray_yaw;
    Re2I16 jump_gravity;
    Re2I8 followup_mode;
    u8 jaw_pulse_idx;
    s8 jaw_state;
    s8 jaw_substate;
    u8 pad_2C6[6];
    s16 pounce_param;
    Re2I8 charge_cooldown;
    Re2I8 special_cooldown;
    u8 pad_2D0[2];
    u8 prowl_timer;
    Re2I8 prowl_dir;
    Re2I16 jump_timer;
    Re2I8 jump_stage;
    Re2I8 leap_target_idx;
    Re2I8 roar_cooldown;
} BirkinG4Work;

extern s32 g_player_pos;
extern s32 g_actor_ptr_list;
typedef void (*k_birkin_g4_main_state_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_birkin_g4_main_state_tbl_PcFn) k_birkin_g4_main_state_tbl[];
extern s32 k_birkin_g4_dmg_table_base;
extern RE2_PTR_CELL(void) g_wpn_em_dmg_table_ptrs[];
extern BirkinG4EyeUvState g_birkin_g4_eye_uv_states[3];
extern s16 g_birkin_g4_init_morph_param;
typedef void (*BirkinG4FormFn)(void *, s32, s32);
extern RE2_FPTR_CELL(BirkinG4FormFn) k_birkin_g4_ai_form_tbl[];
extern s32 k_birkin_g4_dmg_table_transformed;
extern s16 g_birkin_g4_avoid_obstacle_timer;
extern s8 k_birkin_g4_jaw_pulse_curve[];
extern s16 g_birkin_g4_avoid_obstacle_x;
extern s16 g_birkin_g4_avoid_obstacle_z;
extern s32 g_sca_query_hit_flags;
extern u8 k_birkin_g4_slash_combo_frames[][2];
extern u8 g_birkin_g4_valid_jump_node_cnt;
extern s16 g_sca_query_ceil_y_s16;
extern SVECTOR g_birkin_g4_leap_target_pos;
extern s16 k_birkin_g4_wall_kick_yaw_tbl[];
extern BirkinG4EvadeNode k_birkin_g4_evade_hop_nodes[];
extern u8 g_birkin_g4_nearest_evade_node;
extern s32 g_player_actor;
extern BirkinG4CrateNode k_birkin_g4_crate_jump_nodes[];
extern u8 g_birkin_g4_valid_jump_node_ids[];
extern s32 k_gte_identity_mtx;
extern RE2_FPTR_CELL(BirkinG4FormFn) k_birkin_g4_damage_form_tbl[];
extern u8 k_birkin_g4_flinch_weight_tbl[];

extern void actor_trigger_anim_sfx(void *);
extern s32 col_actor_vs_actor(void *, void *);
extern void col_update_actor_cylinders(void *, void *);
extern s32 blk_path_update_enemy_route(void *, void *, u8, u8);
extern s32 blk_path_find_zone_at_pos(s16, s16);
extern void birkin_g4_jaw_dispatch(void *, void *);
extern void birkin_g4_update_head_aim(void *);
extern void birkin_g4_set_eye_target(u8, s32, s32);
extern void birkin_g4_update_eye_uv(void *, u8);
extern void birkin_g4_update_jump_nodes(void *);
extern void birkin_g4_step_morph(void *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void morph_anim_eval_bones_only(void *, BirkinPartWork *);
extern void birkin_g4_player_hit_dispatch(void *, s32, s32);
extern void birkin_g4_player_dead_dispatch(void *, s32, s32);
extern s32 birkin_g4_init_morph(void *, s32);
extern void birkin_g4_get_right_claw_mtx(BirkinG4Work *, MATRIX *);
extern void birkin_g4_get_left_claw_mtx(BirkinG4Work *, MATRIX *);
extern s32 sca_get_box_edge_dir(void *, void *);
extern s16 birkin_g4_calc_wall_kick_yaw(BirkinG4Work *, s32);
extern u32 birkin_g4_calc_leap_target(BirkinG4Work *, SVECTOR *, s16, u16);
extern void actor_turn_toward_yaw(BirkinG4Work *, s16, s32);
extern u32 gte_sqrt_u32(s32);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void birkin_g4_death_collapse(void *, s32, s32);
void birkin_g4_stain_claw_blood(void *actor, s32 claw_side);
void birkin_g4_update_blood_spray(BirkinG4Work *actor);


void birkin_g4_biped_flinch(BirkinG4Work *actor, s32 anim_a, s32 anim_b);

typedef void (*BirkinG4MoveThinkFn)(void *);
typedef void (*BirkinG4MoveExecFn)(void *, s32, s32);

extern u8 g_game_state[];
extern u32 g_player_state_word;
extern RE2_FPTR_CELL(BirkinG4MoveThinkFn) k_birkin_g4_move_think_tbl[];
extern RE2_FPTR_CELL(BirkinG4MoveExecFn) k_birkin_g4_move_exec_tbl[];

extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern s32 actor_offset_within_xz_dist(void *, void *, s32, void *);
extern u32 actor_rand_u8(void);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void birkin_g4_set_launch_vel(void *, s16, SVECTOR *);
extern void col_check_actor_bg(void *, s32);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, SVECTOR *, SVECTOR *);
extern void gte_rot_matrix_yxz(SVECTOR *, void *);
extern void morph_anim_eval_part_and_bones(void *, void *);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 sca_check_actor_collision(void *, s32, s32, s32);
extern s16 sca_query_floor_ceil_y(void *, s32, s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void birkin_g4_main(BirkinG4Work *actor) {
    s32 pad[2];

    blk_path_update_enemy_route(actor, &g_player_pos, 0, 0);
    if ((blk_path_find_zone_at_pos(actor->pos_x.s.lo, actor->pos_z.s.lo) & BYTE_MASK) == INVALID_IDX_U8) {
        actor->target_x.u = ((Re2GameState *)g_game_state)->player_pos_x.u.lo;
        actor->target_z.u = ((Re2GameState *)g_game_state)->player_pos_z.u.lo;
    }
    if (!(((Re2GameState *)g_game_state)->scenario_flags & G4_SYS_FLG_FREEZE)) {
        if (actor->damage_cnt.u & BIT_MASK_7) {
            actor->damage_cnt.u -= 1;
        }
        if (actor->ai_flags & G4_AI_FLG_FLINCH_ACTIVE) {
            if (--actor->flinch_decay_timer.u == INVALID_IDX_U8) {
                if (actor->flinch_meter.u != 0) {
                    actor->flinch_meter.u -= 1;
                }
                actor->flinch_decay_timer.u = G4_COOLDOWN_SHORT;
                if (actor->flinch_meter.u == 0) {
                    actor->ai_flags &= G4_AI_FLG_FLINCH_CLR;
                }
            }
        }
        if (actor->attack_cooldown.u != 0) {
            actor->attack_cooldown.u -= 1;
        }
        if (actor->charge_cooldown.u != 0) {
            actor->charge_cooldown.u -= 1;
        }
        if (actor->special_cooldown.u != 0) {
            actor->special_cooldown.u -= 1;
        }
        if (actor->roar_cooldown.u != 0) {
            actor->roar_cooldown.u -= 1;
        }
        if (actor->form_flags & 1) {
            Re2ShadowSlot *p = RE2_PTR_GET(actor->shadow_slot, Re2ShadowSlot);
            p->radius_x = (actor->pos_y * G4_SHADOW_RAD_X_SCALE) / G4_SHADOW_RAD_DIV + G4_SHADOW_RAD_X_BASE;
            p->radius_z = (actor->pos_y * G4_SHADOW_RAD_Z_SCALE) / G4_SHADOW_RAD_DIV + G4_SHADOW_RAD_Z_BASE;
        }
        birkin_g4_update_jump_nodes(actor);
        RE2_FPTR_GET(k_birkin_g4_main_state_tbl[actor->routine.state.main], k_birkin_g4_main_state_tbl_PcFn)(actor, actor->anim_bank_a, actor->anim_bank_b);
        birkin_g4_update_blood_spray(actor);
        birkin_g4_jaw_dispatch(actor, &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST]);
        birkin_g4_update_head_aim(actor);
        if (!(actor->anim.parts.frame & BIT_MASK_5) && !(actor->ai_flags & G4_AI_FLG_EYE_LOCK)) {
            birkin_g4_set_eye_target(0, 7 - (u8)((actor_rand_u8() & BYTE_MASK) % G4_EYE_RAND_SPAN_U), 7 - (u8)((actor_rand_u8() & BYTE_MASK) % G4_EYE_RAND_SPAN_U));
            birkin_g4_set_eye_target(1, (s16)(4 - (actor_rand_u8() & 7)), (s16)(4 - (actor_rand_u8() & 7)));
            birkin_g4_set_eye_target(2, 7 - (u8)((actor_rand_u8() & BYTE_MASK) % G4_EYE_RAND_SPAN_U), 7 - (u8)((actor_rand_u8() & BYTE_MASK) % G4_EYE_RAND_SPAN_U));
        }
        birkin_g4_update_eye_uv(actor, 0);
        birkin_g4_update_eye_uv(actor, 1);
        birkin_g4_update_eye_uv(actor, 2);
        actor_trigger_anim_sfx(actor);
        col_update_actor_cylinders(actor, &actor->pos_x);
        {
            BirkinPartWork *q = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_HEAD_AIM];
            actor->tail_col_x = q->world.w.tr.s.x.w;
            actor->tail_col_z = q->world.w.tr.s.z.w;
            actor->col_slot_mask = INVALID_IDX_U8;
        }
        col_actor_vs_actor(RE2_PTR(void, g_actor_ptr_list), actor);
        if (actor->ai_flags & G4_AI_FLG_WIDE_BG_COL) {
            col_check_actor_bg(actor, G4_BG_COL_WIDE);
        } else {
            col_check_actor_bg(actor, FX_QUARTER);
        }
        actor->ai_flags &= G4_AI_FLG_WIDE_BG_CLR;
        if (!(actor->ai_flags & G4_AI_FLG_COL_LOCK)) {
            if (actor->col_size_x.u < G4_COL_SIZE_MAX_U) {
                actor->col_size_x.u += G4_COL_SIZE_GROW_STEP;
                actor->col_size_z.u += G4_COL_SIZE_GROW_STEP;
                actor->col_half_w.u += G4_COL_SIZE_GROW_STEP;
                actor->col_half_d.u += G4_COL_SIZE_GROW_STEP;
            }
        }
        actor->flags &= ~G4_FLG_AIR_ELEVATED;
        if (actor->floor_y != 0) {
            actor->flags |= G4_FLG_AIR_ELEVATED;
        }
    }
}

void birkin_g4_morph_callback(void *actor) {
    BirkinG4Work *work = actor;
    if (work->form_flags & 1) {
        birkin_g4_step_morph(actor);
    }
}

void birkin_g4_init(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    s32 pad[2];
    BirkinPartWork *part;
    s32 i;

    actor->routine.u = RE2_RTN_MOVE_0;
    actor->col_param_c = 0;
    actor->col_param_b = 0;
    actor->col_param_a = 0;
    actor->damage_cnt.s = 0;
    actor->life = G4_LIFE_NORMAL;
    if (((Re2GameState *)g_game_state)->sys_flags & G4_PL_FLG_EASY_MODE) {
        actor->life = G4_LIFE_EASY;
    }
    actor->hit_cnt_high = G4_HIT_CNT_INIT;
    actor->hit_cnt_mid = G4_HIT_CNT_INIT;
    actor->hit_cnt_low = G4_HIT_CNT_INIT;
    actor->aim_part_idx = G4_PART_HEAD_AIM;
    actor->hit_flags.s = 0;
    part = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_HEAD_AIM];
    part->u130.ik.limit_a = G4_IK_LIMIT_A;
    part->u130.ik.limit_b = G4_IK_LIMIT_B;
    part->u130.ik.limit_c = G4_IK_LIMIT_C;
    part->u130.ik.limit_d = G4_IK_LIMIT_D;
    part->u130.ik.ofs_x = 0;
    part->u130.ik.ofs_y = 0;
    actor->hitbox_count = 2;
    actor->col_ofs_x = G4_COL_OFS_X_INIT;
    actor->flinch_decay_timer.s = 0;
    actor->flinch_meter.s = 0;
    actor->attack_cooldown.s = 0;
    actor->ai_flags = 0;
    actor->jaw_state = 0;
    actor->jaw_substate = 0;
    actor->pounce_param = 0;
    actor->followup_mode.s = 0;
    actor->jaw_pulse_idx = 0;
    actor->charge_cooldown.s = 0;
    actor->special_cooldown.s = 0;
    actor->jump_timer.s = 0;
    actor->jump_stage.s = 0;
    actor->prowl_dir.s = 0;
    actor->roar_cooldown.s = 0;
    actor->col_ofs_y = -G4_COL_Y_BIPED;
    actor->col_ofs_z = 0;
    actor->col_size_x.s = G4_COL_SIZE_INIT;
    actor->col_size_y = G4_COL_Y_BIPED;
    actor->col_size_z.s = G4_COL_SIZE_INIT;
    actor->col_half_w.s = G4_COL_SIZE_INIT;
    actor->col_half_d.s = G4_COL_SIZE_INIT;
    actor->sec_col_ofs_x = 0;
    actor->sec_col_ofs_y = -G4_COL_Y_BIPED;
    actor->sec_col_ofs_z = 0;
    actor->sec_col_size_x = G4_SEC_COL_SIZE;
    actor->sec_col_size_y = G4_COL_Y_BIPED;
    actor->sec_col_size_z = G4_SEC_COL_SIZE;
    actor->sec_col_half_w = G4_SEC_COL_SIZE;
    actor->sec_col_half_d = G4_SEC_COL_SIZE;
    g_birkin_g4_eye_uv_states[0].b0 = 0;
    g_birkin_g4_eye_uv_states[0].b1 = 0;
    g_birkin_g4_eye_uv_states[0].b2 = 0;
    g_birkin_g4_eye_uv_states[0].b3 = 0;
    g_birkin_g4_eye_uv_states[0].h4 = 0;
    g_birkin_g4_eye_uv_states[0].h6 = 0;
    g_birkin_g4_eye_uv_states[0].h8 = 0;
    g_birkin_g4_eye_uv_states[0].hA = 0;
    g_birkin_g4_eye_uv_states[1].b0 = 0;
    g_birkin_g4_eye_uv_states[1].b1 = 0;
    g_birkin_g4_eye_uv_states[1].b2 = 0;
    g_birkin_g4_eye_uv_states[1].b3 = 0;
    g_birkin_g4_eye_uv_states[1].h4 = 0;
    g_birkin_g4_eye_uv_states[1].h6 = 0;
    g_birkin_g4_eye_uv_states[1].h8 = 0;
    g_birkin_g4_eye_uv_states[1].hA = 0;
    g_birkin_g4_eye_uv_states[2].b0 = 0;
    g_birkin_g4_eye_uv_states[2].b1 = 0;
    g_birkin_g4_eye_uv_states[2].b2 = 0;
    g_birkin_g4_eye_uv_states[2].b3 = 0;
    g_birkin_g4_eye_uv_states[2].h4 = 0;
    g_birkin_g4_eye_uv_states[2].h6 = 0;
    g_birkin_g4_eye_uv_states[2].h8 = 0;
    g_birkin_g4_eye_uv_states[2].hA = 0;
    actor->hit_radius_bonus = G4_HIT_RAD_BONUS;
    actor->anim.uword = 0;
    actor->flags |= G4_FLG_INIT_BITS;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5);
    shadow_alloc_slot(&actor->shadow_slot, 0, G4_SHADOW_INIT_SIZE, 0, RE2_PTR_GET(actor->parts, BirkinPartWork)->world.w.tr.pos);
    RE2_PTR_SET(((Re2GameState *)g_game_state)->pl_hit_cb_tbl[actor->actor_id - G4_ENEMY_ID_BASE], void, &birkin_g4_player_hit_dispatch);
    RE2_PTR_SET(((Re2GameState *)g_game_state)->em_pl_death_tbl[actor->actor_id - G4_ENEMY_ID_BASE], void, &birkin_g4_player_dead_dispatch);
    actor->flags = (actor->flags | 4) & ~G4_FLG_BEAST_MODE;
    ((Re2GameState *)g_game_state)->morph_pool_ptr = birkin_g4_init_morph(actor, ((Re2GameState *)g_game_state)->morph_pool_ptr);
    RE2_PTR_SET(actor->morph_cb, void, &birkin_g4_morph_callback);
    RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG4Work, actor);
    ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->grapple_anim_a;
    ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->grapple_anim_b;
    part = RE2_PTR_GET(actor->parts, BirkinPartWork);
    for (i = G4_PART_COUNT; i != 0; part++, i--) {
        RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a = FX_ONE;
        morph_anim_eval_part_and_bones(actor, part);
    }
    morph_anim_eval_bones_only(actor, RE2_PTR_GET(actor->parts, BirkinPartWork));
    actor->routine.state.sub.s = 1;
    RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_HEAD_AIM].flags &= ~G4_FORM_FLG_HIDDEN;
    actor->form_flags = 0;
    part = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST];
    RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_b = 0;
    RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_c = 0;
    g_birkin_g4_init_morph_param = G4_INIT_MORPH_PARAM;
    RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->morph_weight = 0;
    RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_e = 0;
    morph_anim_eval_part_and_bones(actor, part);
    actor->routine.state.sub.s = G4_SUB_INTRO_DROP;
    actor->ai_flags |= G4_AI_FLG_COL_LOCK;
    RE2_PTR_SET(g_wpn_em_dmg_table_ptrs[(s32)actor->actor_id - G4_ENEMY_ID_BASE], void, &k_birkin_g4_dmg_table_base);
    RE2_PTR_GET(actor->shadow_slot, Re2ShadowSlot)->active = 0;
    actor->form_flags |= G4_FORM_FLG_HIDDEN;
}

void birkin_g4_ai_dispatch(void *actor, s32 anim_a, s32 anim_b) {
    BirkinG4Work *work = actor;
    RE2_FPTR_GET(k_birkin_g4_ai_form_tbl[work->form_flags & BIT_MASK_6], BirkinG4FormFn)(actor, anim_a, anim_b);
    if ((work->ai_flags & G4_AI_FLG_DEAD_CHECK_MASK) == G4_AI_FLG_DEAD_PENDING) {
        work->routine.s = RE2_RTN_DEAD_0;
    }
}

void birkin_g4_biped_dispatch(void *actor, s32 anim_a, s32 anim_b) {
    BirkinG4Work *work = actor;
    RE2_FPTR_GET(k_birkin_g4_move_think_tbl[work->routine.state.sub.u], BirkinG4MoveThinkFn)(actor);
    RE2_FPTR_GET(k_birkin_g4_move_exec_tbl[work->routine.state.sub.u], BirkinG4MoveExecFn)(actor, anim_a, anim_b);
}

void birkin_g4_beast_dispatch(void *actor, s32 anim_a, s32 anim_b) {
    BirkinG4Work *work = actor;
    RE2_FPTR_GET(k_birkin_g4_move_think_tbl[work->routine.state.sub.u], BirkinG4MoveThinkFn)(actor);
    RE2_FPTR_GET(k_birkin_g4_move_exec_tbl[work->routine.state.sub.u], BirkinG4MoveExecFn)(actor, anim_a, anim_b);
}

void birkin_g4_transform_think(void *actor) {
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_HIT_RAD_BONUS);
}

void birkin_g4_transform_cutscene(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    s32 pad[2];
    BirkinPartWork *part;
    u32 i;
    s32 delta;

    switch (actor->routine.state.step) {
    case G4_XFORM_INIT:
        actor->anim.word = G4_ANIM_XFORM_KNEEL;
        actor->routine.state.step = G4_XFORM_KNEEL;
        actor->life = G4_LIFE_BEAST_NORMAL;
        actor->hit_flags.u |= 2;
        actor->damage_cnt.u |= S8_SIGN_BIT;
        if (((Re2GameState *)g_game_state)->sys_flags & G4_PL_FLG_EASY_MODE) {
            actor->life = G4_LIFE_BEAST_EASY;
        }
        actor->event_flags |= 2;
        break;
    case G4_XFORM_KNEEL:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G4_XFORM_PULSE_INIT:
        actor->timer_a.s = G4_XFORM_PULSE_TICKS;
        actor->routine.state.step = G4_XFORM_PULSE_LOOP;
        actor->timer_b.u = FX_ONE;
        /* fallthrough */
    case G4_XFORM_PULSE_LOOP:
        part = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST];
        RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a = actor->timer_b.u + k_birkin_g4_jaw_pulse_curve[actor->jaw_pulse_idx] * 3;
        if (actor->timer_a.s < G4_XFORM_BLOOD_TICK_A) {
            RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a += (actor_rand_u8() & BIT_MASK_6) * (1 - ((actor->timer_a.u & 1) * 2));
            if (!(actor->timer_a.u & 1)) {
                {
                    BirkinPartWork *p1 = RE2_PTR_GET(actor->parts, BirkinPartWork);
                    esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_SMALL), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p1[11].world.w.rot, NULL);
                }
                {
                    BirkinPartWork *p2 = RE2_PTR_GET(actor->parts, BirkinPartWork);
                    part = &p2[15];
                    esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_SMALL), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p2[15].world.w.rot, NULL);
                }
            }
        }
        if (actor->timer_a.s < G4_XFORM_BLOOD_TICK_B) {
            if (!(actor->timer_a.u & 1)) {
                {
                    BirkinPartWork *p1 = RE2_PTR_GET(actor->parts, BirkinPartWork);
                    esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p1[11].world.w.rot, NULL);
                }
                {
                    BirkinPartWork *p2 = RE2_PTR_GET(actor->parts, BirkinPartWork);
                    part = &p2[15];
                    esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p2[15].world.w.rot, NULL);
                }
            }
            if (actor->timer_a.s < G4_XFORM_BLOOD_TICK_B) {
                RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a += (actor_rand_u8() & BIT_MASK_6) * (1 - ((actor->timer_a.u & 1) * 2));
                part = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_HEAD_AIM];
                actor->jaw_pulse_idx = (actor->jaw_pulse_idx + 1) & BIT_MASK_6;
                RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a = actor->timer_b.u + k_birkin_g4_jaw_pulse_curve[actor->jaw_pulse_idx] * 3;
                morph_anim_eval_part_and_bones(actor, part);
                actor->timer_b.u -= G4_XFORM_WEIGHT_STEP_A;
            }
        }
        if (--actor->timer_a.s == -1) {
            actor->routine.state.step = G4_XFORM_MORPH_INIT;
        }
        actor->jaw_pulse_idx = (actor->jaw_pulse_idx + 1) & BIT_MASK_6;
        morph_anim_eval_part_and_bones(actor, &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST]);
        break;
    case G4_XFORM_MORPH_INIT:
        actor->anim.word = G4_ANIM_XFORM_MORPH;
        actor->routine.state.step = G4_XFORM_MORPH_PLAY;
        actor->col_ofs_y = -G4_COL_Y_BEAST;
        actor->col_size_y = G4_COL_Y_BEAST;
        actor->sec_col_ofs_y = -G4_COL_Y_BEAST;
        actor->sec_col_size_y = G4_COL_Y_BEAST;
        actor->timer_b.u = 0;
        /* fallthrough */
    case G4_XFORM_MORPH_PLAY:
        {
            Re2ShadowSlot *q = RE2_PTR_GET(actor->shadow_slot, Re2ShadowSlot);
            q->radius_x += G4_XFORM_SHADOW_X_STEP;
            if ((s16)q->radius_x > G4_SHADOW_RAD_X_BASE) {
                q->radius_x = G4_SHADOW_RAD_X_BASE;
            }
            q->radius_z -= G4_XFORM_SHADOW_Z_STEP;
            if ((s16)q->radius_z < G4_SHADOW_RAD_Z_BASE) {
                q->radius_z = G4_SHADOW_RAD_Z_BASE;
            }
        }
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5);
        {
            BirkinPartWork *parts = RE2_PTR_GET(actor->parts, BirkinPartWork);
            for (i = 0; i < G4_PART_COUNT; i++) {
                if (i == G4_PART_JAW_CHEST) continue;
                do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { if (i == G4_PART_HEAD_AIM) goto skip_part; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                RE2_PTR_GET(parts[i].morph_ctrl, Re2MorphWork)->weight_a -= G4_XFORM_WEIGHT_STEP_B;
                if (RE2_PTR_GET(parts[i].morph_ctrl, Re2MorphWork)->weight_a < 0) {
                    RE2_PTR_GET(parts[i].morph_ctrl, Re2MorphWork)->weight_a = 0;
                }
                morph_anim_eval_part_and_bones(actor, &parts[i]);
            skip_part:;
            }
        }
        if (actor->anim.parts.frame != 0 && !(actor->form_flags & 1)) {
            part = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST];
            RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a -= actor->timer_b.u;
            RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a += (actor_rand_u8() & BYTE_MASK) * (1 - ((actor->timer_a.u & 1) * 2));
            if (RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a < 0) {
                RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a = 0;
                actor->jaw_state = 4;
                actor->jaw_substate = 0;
                actor->form_flags |= 1;
            }
            part = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_HEAD_AIM];
            RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a -= actor->timer_b.u;
            do { do { do { do { do { if (RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a < 0) {
                RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a = 0;
            } } while (0); } while (0); } while (0); } while (0); } while (0);
            morph_anim_eval_part_and_bones(actor, part);
        }
        part = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST];
        actor->timer_b.u += 2;
        delta = (actor_rand_u8() & BIT_MASK_6) * (1 - ((actor->timer_a.u & 1) * 2));
        RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a += delta;
        morph_anim_eval_part_and_bones(actor, part);
        part = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_HEAD_AIM];
        RE2_PTR_GET(part->morph_ctrl, Re2MorphWork)->weight_a += delta;
        morph_anim_eval_part_and_bones(actor, part);
        actor->timer_a.s++;
        if (actor->anim.parts.frame == G4_XFORM_JAW_FRAME_A) {
            actor->jaw_state = 3;
            actor->jaw_substate = 0;
        }
        if (actor->anim.parts.frame == G4_XFORM_JAW_FRAME_B) {
            actor->jaw_state = 4;
            actor->jaw_substate = 0;
            actor->flags |= G4_FLG_BEAST_MODE;
        }
        if ((actor->anim.parts.frame & 1) && actor->anim.parts.frame < G4_XFORM_SPRAY_END_FRAME) {
            {
                BirkinPartWork *p1 = RE2_PTR_GET(actor->parts, BirkinPartWork);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p1[11].world.w.rot, NULL);
            }
            {
                BirkinPartWork *p2 = RE2_PTR_GET(actor->parts, BirkinPartWork);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_MED), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p2[15].world.w.rot, NULL);
            }
            {
                BirkinPartWork *p3 = RE2_PTR_GET(actor->parts, BirkinPartWork);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p3[16].world.w.rot, NULL);
            }
        }
        break;
    case G4_XFORM_ROAR_INIT:
        actor->anim.word = G4_ANIM_XFORM_ROAR;
        actor->routine.state.step = G4_XFORM_ROAR_PLAY;
        actor->form_flags = 1;
        RE2_PTR_SET(g_wpn_em_dmg_table_ptrs[actor->actor_id - G4_ENEMY_ID_BASE], void, &k_birkin_g4_dmg_table_transformed);
        actor->flags &= G4_FLG_XFORM_DONE_CLR;
        RE2_PTR_GET(RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_HEAD_AIM].morph_ctrl, Re2MorphWork)->weight_a = 0;
        RE2_PTR_GET(RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST].morph_ctrl, Re2MorphWork)->weight_a = 0;
        /* fallthrough */
    case G4_XFORM_ROAR_PLAY:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_EIGHTH) != 0) {
            actor->routine.state.step = G4_XFORM_PROWL_INIT;
            actor->event_flags |= 8;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G4_XFORM_PROWL_INIT:
        actor->anim.word = G4_ANIM_BEAST_PROWL;
        actor->routine.state.step = G4_XFORM_PROWL_WAIT;
        actor->timer_a.s = 0;
        actor->phase_a.s = (actor_rand_u8() & BIT_MASK_4) + 1;
        g_birkin_g4_avoid_obstacle_timer = 0;
        sndmgr_queue_actor_sfx(0, actor);
        /* fallthrough */
    case G4_XFORM_PROWL_WAIT:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5) != 0) {
            sndmgr_queue_actor_sfx(G4_SFX_PROWL_STEP, actor);
        }
        if (actor->event_flags & G4_EVENT_FLG_XFORM_DONE) {
            actor->routine.u = G4_RTN_BEAST_PROWL;
            actor->jaw_state = 5;
            actor->attack_cooldown.s = G4_COOLDOWN_LONG;
            actor->roar_cooldown.s = G4_COOLDOWN_LONG;
            actor->jaw_substate = 0;
            actor->charge_cooldown.s = 0;
            actor->vel_x.s = 0;
            actor->vel_y.s = 0;
            actor->vel_z = 0;
            actor->hit_flags.u &= ~2;
            actor->damage_cnt.u &= BIT_MASK_7;
            actor->ai_flags &= G4_AI_FLG_COL_LOCK_CLR;
            actor->col_size_x.u -= G4_COL_SHRINK_XFORM;
            actor->col_size_z.u -= G4_COL_SHRINK_XFORM;
            actor->col_half_w.u -= G4_COL_SHRINK_XFORM;
            actor->col_half_d.u -= G4_COL_SHRINK_XFORM;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void birkin_g4_biped_walk_think(void *actor) {
    BirkinG4Work *work = actor;
    u8 pad[56];
    s16 slash_turn;
    s16 retreat_turn;
    u32 dist;

    dist = work->dist_to_player;
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_ANGLE_WIDE_FOV);
    slash_turn = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_45);
    retreat_turn = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    if ((slash_turn == 0) && (dist < G4_DIST_BIPED_SLASH_U) && (work->attack_cooldown.u == 0)) {
        work->routine.s = RE2_RTN_MOVE_2;
    }
    if ((retreat_turn == 0) && (dist < G4_DIST_BIPED_RETREAT_U)) {
        work->routine.s = G4_RTN_BIPED_RETREAT;
    }
    if (work->life < G4_LIFE_XFORM_THRESH) {
        work->routine.s = RE2_RTN_MOVE_0;
        work->damage_cnt.u |= S8_SIGN_BIT;
    }
}

void birkin_g4_biped_walk(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    Vec3 pos;
    BirkinG4ScaBox *r;

    switch (actor->routine.state.step) {
    case G4_WALK_INIT:
        actor->anim.word = G4_ANIM_BIPED_WALK;
        actor->routine.state.step = G4_WALK_LOOP;
        actor->timer_a.s = 0;
        g_birkin_g4_avoid_obstacle_timer = 0;
        sndmgr_queue_actor_sfx(0, actor);
    case G4_WALK_LOOP:
        if (g_birkin_g4_avoid_obstacle_timer != 0) {
            g_birkin_g4_avoid_obstacle_timer--;
            actor_turn_toward_xz(actor, g_birkin_g4_avoid_obstacle_x, g_birkin_g4_avoid_obstacle_z, -G4_TURN_SLOW);
        } else {
            actor_turn_toward_xz(actor, actor->target_x.s, actor->target_z.s, G4_TURN_SLOW);
            if (actor_calc_turn_step_xz(actor, actor->target_x.s, actor->target_z.s, G4_ANGLE_MED_FOV) != 0) {
                actor_turn_toward_xz(actor, actor->target_x.s, actor->target_z.s, G4_TURN_MED);
            }
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        actor->vel_x.u += G4_COL_SIZE_GROW_STEP;
        if (actor->bg_hit_flags & 1) {
            if (++actor->timer_a.s >= G4_CHARGE_STUCK_TICKS) {
                pos.x = actor->col_pos.vec.x;
                pos.y = actor->col_pos.vec.y;
                pos.z = actor->col_pos.vec.z;
                sca_check_actor_collision(&pos, G4_OBSTACLE_CHECK_RAD, 1, G4_BG_COL_OBSTACLE);
                r = RE2_PTR(BirkinG4ScaBox, ((Re2GameState *)g_game_state)->sca_hit_box);
                if (r != NULL) {
                    g_birkin_g4_avoid_obstacle_timer = 8;
                    g_birkin_g4_avoid_obstacle_x = r->x + (r->w >> 1);
                    g_birkin_g4_avoid_obstacle_z = r->y + (r->h >> 1);
                }
            }
        } else {
            actor->timer_a.s = 0;
        }
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_11_25);
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void birkin_g4_biped_slash_think_noop(void) {
}

void birkin_g4_biped_claw_slash(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;
    BirkinPartWork *p;

    switch (actor->routine.state.step) {
    case G4_SLASH_INIT:
        actor->phase_a.s = ((s32)(actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 7)) & 1;
        if (actor->dist_to_player < G4_DIST_SLASH_CLOSE) {
            actor->phase_a.s = 1;
        }
        actor->phase_b.s = 0;
        actor->routine.state.step = G4_SLASH_SWING;
        actor->anim.uword = RE2_BE4(((actor->phase_a.s + 3) << 24) + G4_ANIM_BLEND_0F);
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_TURN_MED);
        actor->timer_b.s = 0;
        actor->timer_a.s = 0;
        actor->charge_cooldown.u = 0;
        actor->ai_flags &= ~G4_AI_FLG_HIT_LANDED;
        sndmgr_queue_actor_sfx(0, actor);
    case G4_SLASH_SWING:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5) != 0) {
            if ((actor->ai_flags & G4_AI_FLG_HIT_LANDED) || ((Re2GameState *)g_game_state)->pl_hp < 0) {
                actor->routine.state.step = G4_SLASH_FOLLOWUP_INIT;
                return;
            }
            actor->routine.u = RE2_RTN_MOVE_1;
            actor->attack_cooldown.u = G4_COOLDOWN_SLASH;
        }
        if (actor->timer_b.s == 0 && actor->dist_to_player < G4_DIST_SLASH_COMBO_MAX &&
            actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_45) == 0 &&
            actor->anim.parts.frame == k_birkin_g4_slash_combo_frames[actor->phase_a.s][0] &&
            ((Re2GameState *)g_game_state)->pl_hp >= 0) {
            actor->timer_b.s = 1;
            actor->phase_a.s = ~actor->phase_a.s & 1;
            actor->anim.uword = RE2_BE4(((actor->phase_a.s + 3) << 24) + (k_birkin_g4_slash_combo_frames[actor->phase_a.s ^ 1][1] << 16) + G4_ANIM_BLEND_0F);
            actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
            actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_TURN_MED);
            if (((Re2GameState *)g_game_state)->pl_hp >= 0) {
                ((Re2GameState *)g_game_state)->player_invuln_flg &= BIT_MASK_7;
            }
        }
        if (*RE2_PTR_GET(actor->anim_flags_ptr, u32) & G4_ANIM_FLG_HIT_WINDOW) {
            s32 hit;
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_11_25);
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            sv2.vx = 0;
            sv2.vy = G4_CLAW_HIT_UPPER_OFS_Y;
            sv2.vz = 0;
            if (actor->phase_a.s == 0) {
                birkin_g4_get_right_claw_mtx(actor, &mtx);
            } else {
                birkin_g4_get_left_claw_mtx(actor, &mtx);
            }
            hit = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, G4_OBSTACLE_CHECK_RAD, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mtx, &g_player_pos, G4_CHARGE_HIT_RAD, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                u8 dir;
                s16 ang;
                ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo) - ANGLE_90;
                dir = (((s16)((Re2GameState *)g_game_state)->pl_rot_y - ang + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
                if (actor->phase_a.s != 0) {
                    dir ^= 1;
                }
                if (pl_apply_damage(G4_SLASH_DMG, 0) != 2) {
                    g_player_state_word = (RE2_BE4(((dir | 2) << 16)) + RE2_RTN_DAMAGE_0);
                } else {
                    g_player_state_word = (RE2_BE4((actor->phase_a.s << 16)) + G4_PL_RTN_DEATH_BASE);
                    actor->damage_cnt.u |= S8_SIGN_BIT;
                    ((Re2GameState *)g_game_state)->sys_flags |= G4_PL_FLG_DEATH_CAM;
                }
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG4Work, actor);
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                actor->phase_b.s = 6;
                actor->timer_a.s = actor->phase_a.s;
                sndmgr_queue_actor_sfx(3, actor);
                birkin_g4_stain_claw_blood(actor, actor->phase_a.s);
                actor->ai_flags |= G4_AI_FLG_HIT_LANDED;
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(8, G4_RUMBLE_AMP_MAX, 4);
            }
            sv1.vx = 0;
            sv1.vy = -G4_COL_SIZE_CRATE;
            sv1.vz = 0;
            gte_apply_matrix_sv_asm(&mtx, &sv1, &sv1);
            mtx.t[0] += sv1.vx;
            mtx.t[1] += sv1.vy;
            mtx.t[2] += sv1.vz;
            sca_query_floor_ceil_y(mtx.t, G4_CLAW_FLOOR_QUERY_RAD, S16_SIGN_BIT, 1);
            if (g_sca_query_hit_flags != 0) {
                p = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_R_CLAW_TIP - actor->phase_a.s * 5];
                sv1.vx = 0;
                sv1.vy = -G4_COL_SIZE_CRATE;
                sv1.vz = 0;
                esp_spawn_basic(G4_ESP_SPARK_CLAW, actor->yaw.s, &p->world.mtx, &sv1);
                sv1.vx -= (actor_rand_u8() & BIT_MASK_7) - G4_TURN_FAST;
                esp_spawn_basic(G4_ESP_SPARK_CLAW, actor->yaw.s, &p->world.mtx, &sv1);
                sv1.vy -= (actor_rand_u8() & BYTE_MASK) - ANGLE_11_25;
                esp_spawn_basic(G4_ESP_SPARK_CLAW, actor->yaw.s, &p->world.mtx, &sv1);
                sv1.vz -= (actor_rand_u8() & BIT_MASK_7) - G4_TURN_FAST;
                esp_spawn_basic(G4_ESP_SPARK_CLAW, actor->yaw.s, &p->world.mtx, &sv1);
                if (actor->charge_cooldown.u == 0) {
                    sndmgr_queue_actor_sfx(4, actor);
                    actor->charge_cooldown.u = 7;
                }
            }
        }
        if (actor->charge_cooldown.u != 0) {
            actor->charge_cooldown.u--;
        }
        if (actor->phase_b.s != 0) {
            actor->phase_b.s--;
            if (actor->timer_a.s == 0) {
                birkin_g4_get_right_claw_mtx(actor, &mtx);
            } else {
                birkin_g4_get_left_claw_mtx(actor, &mtx);
            }
            sv1.vx = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vy = G4_CLAW_BLOOD_VY_BASE - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vz = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
            p = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_R_CLAW_TIP - actor->timer_a.s * 5];
            p->world.mtx = mtx;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, actor->yaw.s, &p->world.mtx, &sv1);
            p = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, BirkinPartWork);
            sv1.vx = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vy = G4_BLOOD_PL_OFS_Y;
            sv1.vz = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, 0, &p->world.mtx, &sv1);
            p = &RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, BirkinPartWork)[8];
            sv1.vx = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vy = 0;
            sv1.vz = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, 0, &p->world.mtx, &sv1);
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G4_SLASH_FOLLOWUP_INIT:
        actor->anim.uword = G4_ANIM_SLASH_FOLLOWUP;
        actor->routine.state.step = G4_SLASH_FOLLOWUP_PLAY;
    case G4_SLASH_FOLLOWUP_PLAY:
        if (actor->anim.parts.flags != 0) {
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_TURN_MED);
        }
        if (actor->anim.parts.frame >= G4_SLASH_FOLLOWUP_FRAME &&
            (actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_ANGLE_MED_FOV) != 0 || actor->dist_to_player > G4_DIST_SLASH_CANCEL)) {
            if (((Re2GameState *)g_game_state)->pl_hp >= 0) {
                actor->routine.u = RE2_RTN_MOVE_1;
                actor->attack_cooldown.u = 5;
            } else {
                actor->routine.state.step = G4_SLASH_WAIT_DEAD;
                return;
            }
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5) != 0) {
            if (((Re2GameState *)g_game_state)->pl_hp >= 0) {
                actor->routine.u = RE2_RTN_MOVE_1;
                actor->attack_cooldown.u = G4_COOLDOWN_SLASH;
            } else {
                actor->routine.state.step = G4_SLASH_WAIT_DEAD;
                return;
            }
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G4_SLASH_WAIT_DEAD:
        break;
    }
}

void birkin_g4_beast_prowl_think(BirkinG4Work *actor) {
    s32 pad[14];
    u32 dist;
    s16 c1, c2, c3, c4;

    dist = actor->dist_to_player;
    c1 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_ANGLE_WIDE_FOV);
    c2 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_ANGLE_LEAP_FOV);
    c3 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_ANGLE_MED_FOV);
    c4 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_22_5);

    if (!(actor->ai_flags & G4_AI_FLG_ON_CRATE)) {
        if (((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
            if (c3 == 0 && dist < G4_DIST_PROWL_BITE_MAX_U && actor->attack_cooldown.u == 0) {
                actor->routine.s = G4_RTN_BITE_LUNGE;
                if (actor->jump_stage.u != 0) {
                    actor->jump_stage.u--;
                }
            }
            if (actor->roar_cooldown.u == 0 && c4 == 0 && dist < G4_DIST_PROWL_MAUL_MAX_U &&
                (actor->jump_stage.u == 0 || ((Re2GameState *)g_game_state)->pl_hp < G4_COOLDOWN_MED)) {
                actor->routine.s = G4_RTN_MAUL_GRAB;
                actor->jump_stage.u = (actor_rand_u8() & 3) + 3;
                return;
            }
        }
        if (c3 != 0) {
            actor->jump_timer.u++;
        }
        if (g_birkin_g4_valid_jump_node_cnt >= 3 && c3 != 0 && actor->charge_cooldown.u == 0) {
            actor->routine.s = G4_RTN_CRATE_JUMP_UP;
            actor->prowl_timer = (actor_rand_u8() & 1) + 1;
        }
        if (g_birkin_g4_valid_jump_node_cnt != 0 && c1 != 0 && actor->charge_cooldown.u < G4_PROWL_CRATE_CD_MAX_U && actor->jump_timer.u >= G4_PROWL_JUMP_TIMER_A_U) {
            actor->routine.s = G4_RTN_CRATE_JUMP_UP;
            actor->prowl_timer = (actor_rand_u8() & 1) + 1;
        }
        if (c2 == 0 && dist >= G4_DIST_PROWL_LEAP_MIN_U && actor->charge_cooldown.u == 0 && (actor->stance_flags & G4_STANCE_FLG_CAN_LEAP)) {
            actor->routine.s = G4_RTN_LEAP_POUNCE;
            actor->leap_target_idx.u++;
            if (((Re2GameState *)g_game_state)->pl_r_no_1 == 5) {
                actor->routine.s = G4_RTN_CROUCH_LEAP;
            }
        }
        if (actor->leap_target_idx.u >= 5U && g_birkin_g4_valid_jump_node_cnt != 0) {
            actor->routine.s = G4_RTN_CRATE_JUMP_UP;
            actor->prowl_timer = (actor_rand_u8() & 3) + 1;
        }
        if (actor->jump_timer.u >= G4_PROWL_JUMP_TIMER_C_U) {
            if (actor->stance_flags & G4_STANCE_FLG_CAN_LEAP) {
                actor->routine.s = G4_RTN_LEAP_POUNCE;
            } else {
                actor->routine.s = G4_RTN_BEAST_CHARGE;
            }
            if ((actor_rand_u8() & 3) && g_birkin_g4_valid_jump_node_cnt != 0) {
                actor->routine.s = G4_RTN_CRATE_JUMP_UP;
                actor->prowl_timer = (actor_rand_u8() & 1) + 1;
            }
        }
        if (dist >= G4_DIST_PROWL_CHARGE_MIN_U && actor->charge_cooldown.u == 0 && !(actor->stance_flags & G4_STANCE_FLG_CAN_LEAP)) {
            actor->routine.s = G4_RTN_BEAST_CHARGE;
        }
        if (c3 == 0 && dist < G4_DIST_PROWL_HOWL_U && ((Re2GameState *)g_game_state)->pl_hp < 0) {
            actor->routine.s = G4_RTN_HOWL;
        }
    } else {
        actor->jump_timer.u++;
        if (g_birkin_g4_valid_jump_node_cnt >= 3) {
            actor->routine.s = G4_RTN_CRATE_JUMP_NEXT;
            actor->jump_timer.u = 0;
            if (actor->prowl_timer != 0) {
                actor->prowl_timer--;
            }
        }
        if (actor->prowl_timer == 0 && c2 == 0) {
            actor->routine.s = G4_RTN_LEAP_POUNCE;
            actor->jump_timer.u = 0;
            if (dist >= G4_DIST_PROWL_CHARGE_MIN_U || !(actor_rand_u8() & 3)) {
                actor->routine.s = G4_RTN_EVADE_HOP;
                actor->followup_mode.s = G4_EVADE_DIR_NODE;
            }
        }
        if (actor->jump_timer.u >= G4_PROWL_JUMP_TIMER_B_U) {
            actor->routine.s = G4_RTN_LEAP_POUNCE;
            if (dist >= G4_DIST_PROWL_CHARGE_MIN_U) {
                actor->routine.s = G4_RTN_EVADE_HOP;
                actor->followup_mode.s = G4_EVADE_DIR_NODE;
            }
            if (g_birkin_g4_valid_jump_node_cnt != 0) {
                actor->routine.s = G4_RTN_CRATE_JUMP_NEXT;
                actor->jump_timer.u = 0;
                if (actor->prowl_timer != 0) {
                    actor->prowl_timer--;
                }
            }
        }
    }
}

void birkin_g4_beast_prowl(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    s32 pad[4];

    actor->ai_flags |= G4_AI_FLG_WIDE_BG_COL;
    switch (actor->routine.state.step) {
    case G4_PROWL_INIT:
        actor->anim.word = G4_ANIM_BEAST_PROWL;
        actor->routine.state.step = G4_PROWL_LOOP;
        actor->timer_a.s = 0;
        actor->phase_a.s = (actor_rand_u8() & BIT_MASK_4) + 1;
        g_birkin_g4_avoid_obstacle_timer = 0;
        sndmgr_queue_actor_sfx(0, actor);
    case G4_PROWL_LOOP:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        if (actor->vel_x.s >= G4_PROWL_VEL_TURN_LOW) {
            actor_turn_toward_xz(actor, actor->target_x.s, actor->target_z.s, 4);
        }
        if (actor->vel_x.s >= G4_PROWL_VEL_TURN_HIGH) {
            actor_turn_toward_xz(actor, actor->target_x.s, actor->target_z.s, 8);
        }
        if (actor->ai_flags & G4_AI_FLG_ON_CRATE) {
            actor_turn_toward_xz(actor, actor->target_x.s, actor->target_z.s, 8);
            if (actor->phase_a.s != 0) {
                actor_turn_toward_xz(actor, actor->target_x.s, actor->target_z.s, actor->phase_a.s);
            }
        }
        if (actor->dist_to_player < G4_DIST_PROWL_EVADE_MAX_U && !(actor->ai_flags & G4_AI_FLG_ON_CRATE)) {
            if (++actor->prowl_dir.u >= G4_PROWL_EVADE_TICKS_U && actor->jump_stage.u >= 2) {
                actor->routine.s = G4_RTN_EVADE_HOP;
                actor->followup_mode.s = G4_EVADE_DIR_BACK;
                actor->prowl_dir.u = 0;
            }
        }
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5) != 0) {
            sndmgr_queue_actor_sfx(G4_SFX_PROWL_STEP, actor);
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void birkin_g4_beast_charge_think_noop(void) {
}

void birkin_g4_beast_charge(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    u8 tbl[8] = {
        G4_CHARGE_SWERVE_MED_POS, G4_CHARGE_SWERVE_MED_NEG,
        G4_CHARGE_SWERVE_LOW_POS, G4_CHARGE_SWERVE_LOW_NEG,
        0, 0,
        G4_CHARGE_SWERVE_HIGH_POS, G4_CHARGE_SWERVE_HIGH_NEG
    };
    SVECTOR hit_ofs;
    s32 col_pos[3];
    s16 sx, sz;

    actor->ai_flags |= G4_AI_FLG_WIDE_BG_COL;
    switch (actor->routine.state.step) {
    case G4_CHARGE_INIT: {
        u32 r;
        u8 v;
        actor->anim.word = G4_ANIM_CHARGE;
        actor->routine.state.step = G4_CHARGE_RUN;
        actor->phase_a.u = 0;
        actor->timer_a.u = 0;
        actor->timer_b.s = 0;
        actor_turn_toward_xz(actor, actor->target_x.s, actor->target_z.s, G4_TURN_FAST);
        r = actor_rand_u8();
        v = tbl[((s32)(r & BYTE_MASK) >> (actor_rand_u8() & 3)) & 7];
        actor->ai_flags &= ~G4_AI_FLG_HIT_LANDED;
        actor->phase_b.u = v;
        g_birkin_g4_avoid_obstacle_timer = 0;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(G4_SFX_CHARGE_ROAR, actor);
        }
    }
    case G4_CHARGE_RUN:
        if (!(actor->ai_flags & G4_AI_FLG_HIT_LANDED)) {
            if (g_birkin_g4_avoid_obstacle_timer != 0) {
                g_birkin_g4_avoid_obstacle_timer--;
                actor_turn_toward_xz(actor, g_birkin_g4_avoid_obstacle_x, g_birkin_g4_avoid_obstacle_z, -G4_TURN_MED);
            } else {
                actor_turn_toward_xz(actor, actor->target_x.s, actor->target_z.s, G4_TURN_FAST);
            }
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        if (actor_calc_turn_step_xz(actor, actor->target_x.s, actor->target_z.s, ANGLE_45) != 0 || (actor->phase_a.u & G4_CHARGE_PHASE_DECEL)) {
            sx = (((s32)actor->vel_x.s << 4) / 3) >> 4;
            sz = (((s32)actor->vel_z << 4) / 3) >> 4;
            actor->vel_x.s -= sx;
            actor->vel_z -= sz;
        }
        if (actor_calc_turn_step_xz(actor, actor->target_x.s, actor->target_z.s, ANGLE_90) != 0 || (actor->phase_a.u & G4_CHARGE_PHASE_DECEL)) {
            actor->vel_x.s -= sx;
            actor->vel_z -= sz;
        }
        if (actor->ai_flags & G4_AI_FLG_DAMAGE_INTERRUPT) {
            actor->phase_a.s = G4_CHARGE_PHASE_INTERRUPT;
            sndmgr_queue_actor_sfx(G4_SFX_PROWL_STEP, actor);
        }
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5) != 0) {
            u32 r = actor_rand_u8();
            actor->phase_b.u = tbl[((s32)(r & BYTE_MASK) >> (actor_rand_u8() & 3)) & 7];
            if (actor->phase_a.s & S8_SIGN_BIT) {
                if (!(actor->phase_a.u & BIT_MASK_4)) {
                    actor->routine.s = G4_RTN_BEAST_PROWL;
                    if (actor_rand_u8() & 1) {
                        actor->routine.s = G4_RTN_EVADE_HOP;
                        actor->followup_mode.s = G4_EVADE_DIR_BACK;
                    }
                    actor->charge_cooldown.s = G4_COOLDOWN_LONG;
                    if (actor->phase_a.u & G4_CHARGE_PHASE_DECEL) {
                        actor->attack_cooldown.s = G4_COOLDOWN_MED;
                        if (((Re2GameState *)g_game_state)->pl_hp < G4_COOLDOWN_MED) {
                            actor->attack_cooldown.s = 0;
                        }
                    }
                }
                actor->phase_a.u -= 1;
            }
        }
        actor->vel_x.s += G4_COL_SIZE_GROW_STEP;
        if (actor->bg_hit_flags & 1) {
            actor->timer_a.u += 1;
            if (actor->timer_a.s >= G4_CHARGE_STUCK_TICKS) {
                col_pos[0] = actor->col_pos.s.x;
                col_pos[1] = actor->col_pos.s.y;
                col_pos[2] = actor->col_pos.s.z;
                sca_check_actor_collision(col_pos, G4_OBSTACLE_CHECK_RAD, 1, G4_BG_COL_OBSTACLE);
                if (RE2_PTR(u8, ((Re2GameState *)g_game_state)->sca_hit_box) != 0) {
                    BirkinScaHit *hit = (BirkinScaHit *)RE2_PTR(u8, ((Re2GameState *)g_game_state)->sca_hit_box);
                    g_birkin_g4_avoid_obstacle_timer = 4;
                    g_birkin_g4_avoid_obstacle_x = hit->min_x + (hit->width_x >> 1);
                    g_birkin_g4_avoid_obstacle_z = hit->min_z + (hit->width_z >> 1);
                }
            }
        } else {
            actor->timer_a.u = 0;
        }
        if (actor->vel_x.s >= G4_CHARGE_HIT_VEL_MIN && !(actor->phase_a.u & G4_CHARGE_PHASE_DECEL)) {
            u8 *p0 = RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST].world.w.rot;
            hit_ofs.vx = G4_CHARGE_HIT_OFS_X;
            hit_ofs.vy = 0;
            hit_ofs.vz = 0;
            if (actor_offset_within_xz_dist(p0, &g_player_pos, G4_CHARGE_HIT_RAD, &hit_ofs) != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                s32 side = ((((s16)((Re2GameState *)g_game_state)->pl_rot_y - (s16)actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, (s16)((Re2GameState *)g_game_state)->player_pos_x.w, (s16)((Re2GameState *)g_game_state)->player_pos_z.w)) + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
                pl_apply_damage(G4_CHARGE_DMG, 1);
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, u8, (u8 *)actor);
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                actor->timer_b.s = 6;
                actor->ai_flags |= G4_AI_FLG_HIT_LANDED;
                g_player_state_word = (RE2_BE4(((side | 2) << 16)) + RE2_RTN_DAMAGE_0);
                actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, -ANGLE_11_25);
                sndmgr_queue_actor_sfx(7, actor);
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(G4_RUMBLE_DUR_CHARGE, G4_RUMBLE_AMP_MAX, 0);
            }
        }
        if (actor->dist_to_player < G4_DIST_CHARGE_DECEL_U && !(actor->phase_a.s & S8_SIGN_BIT)) {
            actor->phase_a.s = G4_CHARGE_PHASE_STOP_START;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
    if (actor->timer_b.s != 0) {
        void *p1;
        u8 *p2;
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, -G4_TURN_SLOW);
        actor->timer_b.s -= 1;
        hit_ofs.vx = G4_BLOOD_OFS_X_A;
        hit_ofs.vy = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
        hit_ofs.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
        p1 = RE2_PTR_GET(actor->parts, BirkinPartWork);
        p1 = ((BirkinPartWork *)p1)[G4_PART_JAW_CHEST].world.w.rot;
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_MED, actor->yaw.s, p1, &hit_ofs);
        hit_ofs.vx = G4_BLOOD_OFS_X_B;
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_MED) | G4_ESP_VARIANT_BIT, actor->yaw.s, p1, &hit_ofs);
        p2 = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, u8);
        hit_ofs.vx = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
        hit_ofs.vy = G4_BLOOD_PL_OFS_Y;
        hit_ofs.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_MED, 0, p2 + G4_PL_PART0_MTX_OFS, &hit_ofs);
    }
}

void birkin_g4_leap_pounce_think_noop(void) {
}

void birkin_g4_leap_pounce(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    VECTOR vec;
    SVECTOR sv1;
    SVECTOR sv2;

    actor->timer_a.s++;
    switch (actor->routine.state.step) {
    case G4_POUNCE_INIT:
        actor->anim.uword = G4_ANIM_LEAP_WINDUP;
        actor->routine.state.step = G4_POUNCE_WINDUP;
        actor->jump_gravity.u = 0;
        actor->phase_b.s = 0;
        actor->phase_a.s = 0;
        actor->jump_timer.s = 0;
        actor->ai_flags &= ~G4_AI_FLG_HIT_LANDED;
        if (actor_rand_u8() & 1) {
            actor->ai_flags |= G4_AI_FLG_LEAP_COMMIT;
        }
        pad_rumble_add_large(8, G4_RUMBLE_AMP_LAND, G4_RUMBLE_DELAY_15);
    case G4_POUNCE_WINDUP:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_TURN_SLOW);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_EIGHTH);
        if (actor->anim.parts.frame == G4_LEAP_TAKEOFF_FRAME) {
            u32 dist;
            actor->routine.state.step = G4_POUNCE_TAKEOFF;
            dist = birkin_g4_calc_leap_target(actor, &g_birkin_g4_leap_target_pos, G4_CHARGE_HIT_RAD, actor->ai_flags & G4_AI_FLG_ON_CRATE);
            sv1.vx = dist >> 4;
            if (sv1.vx < G4_LEAP_VEL_X_MIN && (actor_rand_u8() & 1)) {
                sv1.vx = G4_LEAP_VEL_X_MIN;
            }
            if (sv1.vx > G4_LEAP_VEL_X_MAX) {
                sv1.vx = G4_LEAP_VEL_X_MAX;
            }
            if (!(actor->pos_x.w >= G4_ARENA_MIN_X && actor->pos_x.w <= G4_ARENA_MAX_X &&
                  actor->pos_z.w <= G4_ARENA_MAX_Z && actor->pos_z.w >= G4_ARENA_MIN_Z)) {
                if (!(actor_rand_u8() & 3)) {
                    sv1.vx += G4_LEAP_VEL_X_OUTER_BONUS;
                    actor_turn_toward_xz(actor, g_birkin_g4_leap_target_pos.vx, g_birkin_g4_leap_target_pos.vz, -G4_TURN_FAST);
                }
            }
            if (actor->ai_flags & G4_AI_FLG_ON_CRATE) {
                sv1.vx = dist / G4_CRATE_LEAP_VEL_DIV;
            }
            sv1.vz = 0;
            sv1.vy = G4_LEAP_VEL_Y_INIT;
            birkin_g4_set_launch_vel(actor, actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, g_birkin_g4_leap_target_pos.vx, g_birkin_g4_leap_target_pos.vz), &sv1);
            actor->ai_flags |= G4_AI_FLG_AIRBORNE_LEAP;
            actor_turn_toward_xz(actor, g_birkin_g4_leap_target_pos.vx, g_birkin_g4_leap_target_pos.vz, G4_TURN_MED);
            actor->timer_a.s = 0;
            sndmgr_queue_actor_sfx(2, actor);
        }
        if (actor->anim.parts.frame >= G4_LEAP_PRE_HIT_FRAME && actor->pos_y >= G4_LEAP_PRE_HIT_MIN_Y) {
            BirkinPartWork *p = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST];
            sv2.vx = G4_CHARGE_HIT_OFS_X;
            sv2.vy = 0;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&p->world.mtx, &g_player_pos, G4_CHARGE_HIT_RAD, &sv2) != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                s32 dir;
                dir = (((s16)((Re2GameState *)g_game_state)->pl_rot_y - actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo) + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
                pl_apply_damage(G4_SLASH_DMG, 1);
                g_player_state_word = (RE2_BE4((dir << 16)) + RE2_RTN_DAMAGE_0);
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG4Work, actor);
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                actor->phase_a.s = 6;
                sndmgr_queue_actor_sfx(7, actor);
                pad_rumble_add_small(G4_RUMBLE_DUR_POUNCE, 0);
                pad_rumble_add_large(5, G4_RUMBLE_AMP_HIGH, 4);
            }
        }
        break;
    case G4_POUNCE_TAKEOFF:
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_EIGHTH);
        actor->pos_y += actor->vel_y.s;
        {
            u16 tmp = actor->vel_y.s + G4_LEAP_GRAVITY_STEP;
            actor->vel_y.s = tmp - actor->jump_gravity.u;
        }
        actor->jump_gravity.u += 2;
        break;
    case G4_POUNCE_APEX_INIT:
        actor->anim.uword = G4_ANIM_LEAP_APEX;
        actor->routine.state.step = G4_POUNCE_AIRBORNE;
    case G4_POUNCE_AIRBORNE:
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_TURN_MED);
        if (actor->ai_flags & G4_AI_FLG_FALLING) {
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_11_25);
        }
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5);
        actor->pos_y += actor->vel_y.s;
        {
            u16 tmp = actor->vel_y.s + G4_LEAP_GRAVITY_STEP;
            actor->vel_y.s = tmp - actor->jump_gravity.u;
        }
        actor->jump_gravity.u += 2;
        if (actor->vel_y.s > 0 && !(actor->ai_flags & G4_AI_FLG_FALLING)) {
            actor->ai_flags |= G4_AI_FLG_FALLING;
            actor->anim.uword = G4_ANIM_LEAP_FALL;
        }
        actor->pos_x.w += actor->vel_x.s;
        actor->pos_z.w += actor->vel_z;
        col_check_actor_bg(actor, FX_QUARTER);
        actor->pos_x.w -= actor->vel_x.s;
        actor->pos_z.w -= actor->vel_z;
        if (actor->pos_y > actor->floor_y) {
            actor->pos_y = actor->floor_y;
            actor->vel_y.s = 0;
            actor->routine.u = G4_RTN_LEAP_LAND;
        }
        vec.vx = actor->col_pos.s.x;
        vec.vy = actor->col_pos.s.y;
        vec.vz = actor->col_pos.s.z;
        sca_check_actor_collision(&vec, G4_OBSTACLE_CHECK_RAD, 1 << actor->floor_no.u, G4_BG_COL_WALL_KICK);
        if (RE2_PTR(void, ((Re2GameState *)g_game_state)->sca_hit_box) != NULL && !(actor->ai_flags & G4_AI_FLG_WALL_KICKED) && actor->pos_y < G4_WALL_KICK_MAX_Y &&
            actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_TURN_FAST) != 0) {
            actor->routine.u = G4_RTN_WALL_KICK;
            actor->ai_flags |= G4_AI_FLG_WALL_KICKED;
            actor->wall_kick_flag = sca_get_box_edge_dir(&actor->pos_x, RE2_PTR(void, ((Re2GameState *)g_game_state)->sca_hit_box));
            actor->turn_target_yaw = birkin_g4_calc_wall_kick_yaw(actor, actor->wall_kick_flag & 1);
        }
        if ((actor->ai_flags & G4_AI_FLG_FALLING) && actor->pos_y >= G4_LEAP_FALL_HIT_MIN_Y) {
            BirkinPartWork *p = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST];
            sv2.vx = G4_SEC_COL_SIZE;
            sv2.vy = 0;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&p->world.mtx, &g_player_pos, G4_COL_Y_BIPED, &sv2) != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                s32 dir;
                dir = (((s16)((Re2GameState *)g_game_state)->pl_rot_y - actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo) + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
                if (pl_apply_damage(G4_COOLDOWN_MED, 0) != 2) {
                    g_player_state_word = (RE2_BE4(((dir | 2) << 16)) + RE2_RTN_DAMAGE_0);
                } else {
                    g_player_state_word = RE2_RTN_DEAD_0;
                    actor->damage_cnt.u |= S8_SIGN_BIT;
                }
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG4Work, actor);
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                actor->phase_a.s = 6;
                actor->ai_flags |= G4_AI_FLG_HIT_LANDED;
                sndmgr_queue_actor_sfx(7, actor);
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(G4_RUMBLE_DUR_MAUL_HIT, G4_RUMBLE_AMP_MAX, 2);
            }
        }
        {
            s16 y = sca_query_floor_ceil_y(&vec, G4_EVADE_FLOOR_CHECK_RAD, FX_QUARTER, 0);
            if (g_sca_query_hit_flags != 0) {
                y = g_sca_query_ceil_y_s16;
            }
            if (y == 0) {
                actor->floor_no.u = 0;
            }
        }
        if (actor->pos_y >= G4_CRATE_FLOOR_DROP_Y) {
            actor->floor_no.u = 0;
        }
        break;
    }
    if (actor->phase_a.s != 0) {
        BirkinPartWork *p;
        actor->phase_a.s--;
        sv2.vx = G4_BLOOD_OFS_X_A;
        sv2.vy = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
        sv2.vz = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
        p = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST];
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, actor->yaw.s, &p->world.mtx, &sv2);
        sv2.vx = G4_BLOOD_OFS_X_B;
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_BLOOD_HEAVY_A, actor->yaw.s, &p->world.mtx, &sv2);
        p = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, BirkinPartWork);
        sv2.vx = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
        sv2.vy = G4_BLOOD_PL_OFS_Y;
        sv2.vz = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, 0, &p->world.mtx, &sv2);
    }
    actor->pos_x.w += actor->vel_x.s;
    actor->pos_z.w += actor->vel_z;
}

void birkin_g4_leap_land_think_noop(void) {
}

void birkin_g4_leap_land(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    switch (actor->routine.state.step) {
    case G4_LAND_INIT:
        actor->anim.word = G4_ANIM_LEAP_LAND;
        actor->routine.state.step = G4_LAND_RECOVER;
        actor->ai_flags &= G4_AI_FLG_LAND_CLR;
        if (actor->floor_y == G4_CRATE_FLOOR_Y) {
            actor->ai_flags |= G4_AI_FLG_ON_CRATE;
            actor->col_size_x.u = G4_COL_SIZE_CRATE;
            actor->col_size_z.u = G4_COL_SIZE_CRATE;
            actor->col_half_w.u = G4_COL_SIZE_CRATE;
            actor->col_half_d.u = G4_COL_SIZE_CRATE;
            sndmgr_queue_actor_sfx(4, actor);
        } else {
            sndmgr_queue_actor_sfx(3, actor);
        }
        pad_rumble_add_large(8, G4_RUMBLE_AMP_LAND, 0);
    case G4_LAND_RECOVER:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_QUARTER) != 0) {
            actor->routine.state.step = G4_LAND_FINISH;
        }
        break;
    case G4_LAND_FINISH:
        actor->routine.s = G4_RTN_BEAST_PROWL;
        actor->charge_cooldown.s = G4_COOLDOWN_LONG;
        if ((actor->ai_flags & G4_AI_FLG_HIT_LANDED) && !(actor_rand_u8() & 3)) {
            actor->routine.s = G4_RTN_HOWL;
        }
        break;
    }
}

void birkin_g4_wall_kick_think_noop(void) {
}

void birkin_g4_wall_kick_leap(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    SVECTOR vec;
    Re2PartsWork *p;

    switch (actor->routine.state.step) {
    case G4_WALLKICK_INIT:
        actor->anim.uword = G4_ANIM_WALL_KICK_R;
        actor->phase_b.s = 0;
        actor->routine.state.step = G4_WALLKICK_CLING;
        if (actor->turn_target_yaw == k_birkin_g4_wall_kick_yaw_tbl[actor->wall_kick_flag]) {
            actor->anim.uword = G4_ANIM_WALL_KICK_L;
            actor->phase_b.s = 1;
        }
        actor->vel_x.s = G4_WALL_KICK_INIT_VEL_X;
        actor->vel_z = 0;
        actor->floor_no.s = 0;
        actor->phase_a.s = 0;
    case G4_WALLKICK_CLING:
        if (actor->anim.parts.frame < G4_WALLKICK_SLIDE_END_FRM) {
            actor_turn_toward_yaw(actor, actor->turn_target_yaw, ANGLE_11_25);
            actor_apply_local_vel_xz(actor, 0);
            actor->vel_x.s -= G4_WALLKICK_SLIDE_DECEL;
            if (actor->vel_x.s < 0) {
                actor->vel_x.s = 0;
            }
        }
        if ((u32)(actor->anim.parts.frame - G4_WALLKICK_DROP_START_FRM) < 8U) {
            s32 r = actor_rand_u8() & BIT_MASK_7;
            actor->pos_y += G4_WALLKICK_DROP_BASE_Y;
            actor->pos_y += r;
        }
        if (actor->anim.parts.frame >= G4_WALLKICK_LAUNCH_FRM) {
            s16 d = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_11_25);
            if (actor->phase_b.s != 0) {
                if (d > 0) {
                    actor->yaw.s += d;
                }
            }
            if (actor->phase_b.s == 0) {
                if (d < 0) {
                    actor->yaw.s += d;
                }
            }
            actor->vel_x.s += G4_WALL_KICK_ACCEL_X;
        }
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5) != 0) {
            actor->routine.state.step = G4_WALLKICK_FALL;
            actor->vel_y.s = G4_WALL_KICK_FALL_VEL_Y;
            actor->anim.uword = G4_ANIM_WALL_KICK_FALL;
            actor->ai_flags &= ~G4_AI_FLG_FALLING;
        }
        break;
    case G4_WALLKICK_FALL:
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_TURN_MED);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_QUARTER);
        actor->pos_y += actor->vel_y.s;
        {
            s16 t = actor->vel_y.s + G4_LEAP_GRAVITY_STEP;
            actor->vel_y.s = t - actor->jump_gravity.u;
            actor->jump_gravity.u += 2;
        }
        actor->pos_x.w += actor->vel_x.s;
        actor->pos_z.w += actor->vel_z;
        col_check_actor_bg(actor, FX_QUARTER);
        actor->pos_x.w -= actor->vel_x.s;
        actor->pos_z.w -= actor->vel_z;
        if (actor->floor_y < actor->pos_y) {
            actor->pos_y = actor->floor_y;
            actor->vel_y.s = 0;
            actor->routine.u = G4_RTN_LEAP_LAND;
        }
        if (actor->pos_y >= G4_LEAP_PRE_HIT_MIN_Y) {
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[G4_PART_JAW_CHEST];
            vec.vx = G4_SEC_COL_SIZE;
            vec.vy = 0;
            vec.vz = 0;
            if (actor_offset_within_xz_dist(&p->world_mtx, &g_player_pos, G4_COL_Y_BIPED, &vec) != 0 && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                s32 back = ((((s16)((Re2GameState *)g_game_state)->pl_rot_y - actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo)) + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
                if (pl_apply_damage(G4_COOLDOWN_MED, 0) != 2) {
                    g_player_state_word = (RE2_BE4(((back | 2) << 16)) + RE2_RTN_DAMAGE_0);
                } else {
                    g_player_state_word = RE2_RTN_DEAD_0;
                    actor->damage_cnt.u |= S8_SIGN_BIT;
                }
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG4Work, actor);
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                actor->phase_a.s = 6;
                sndmgr_queue_actor_sfx(6, actor);
                actor->ai_flags |= G4_AI_FLG_HIT_LANDED;
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(G4_RUMBLE_DUR_MAUL_HIT, G4_RUMBLE_AMP_MAX, 2);
            }
        }
        break;
    }
    if (actor->phase_a.s != 0) {
        actor->phase_a.s--;
        vec.vx = G4_BLOOD_OFS_X_A;
        vec.vy = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) << 1);
        vec.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) << 1);
        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[G4_PART_JAW_CHEST];
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) | G4_ESP_SCALE_BASE, actor->yaw.s, &p->world_mtx, &vec);
        vec.vx = G4_BLOOD_OFS_X_B;
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) | G4_ESP_BLOOD_HEAVY_A, actor->yaw.s, &p->world_mtx, &vec);
        p = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork);
        vec.vx = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) << 1);
        vec.vy = G4_BLOOD_PL_OFS_Y;
        vec.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) << 1);
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) | G4_ESP_SCALE_BASE, 0, &p->world_mtx, &vec);
    }
}

void birkin_g4_biped_retreat_think(BirkinG4Work *actor) {
    s32 pad[14];
    u32 d;
    s16 r;

    d = actor->dist_to_player;
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_ANGLE_WIDE_FOV);
    r = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_45);
    actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    if (r == 0 && d >= G4_DIST_BIPED_RETREAT_SLASH && d < G4_DIST_SLASH_COMBO_MAX && actor->attack_cooldown.u == 0) {
        actor->routine.s = RE2_RTN_MOVE_2;
    }
    if (actor->life < G4_LIFE_XFORM_THRESH) {
        actor->routine.s = RE2_RTN_MOVE_0;
        actor->damage_cnt.u |= S8_SIGN_BIT;
    }
}

void birkin_g4_biped_retreat(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    u16 timer;
    u8 step;

    step = actor->routine.state.step;
    switch (step) {
    case G4_RETREAT_INIT:
        actor->anim.word = G4_ANIM_BIPED_WALK;
        actor->routine.state.step = 1U;
        actor->timer_a.u = G4_RETREAT_TICKS;

    case G4_RETREAT_WALK:
        actor_turn_toward_xz(actor, actor->target_x.s, actor->target_z.s, G4_TURN_MED);
        if (actor_calc_turn_step_xz(actor, actor->target_x.s, actor->target_z.s, G4_ANGLE_MED_FOV) != 0) {
            actor_turn_toward_xz(actor, actor->target_x.s, actor->target_z.s, G4_TURN_MED);
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 1);
        if (actor->anim.parts.flags >= G4_RETREAT_DECEL_FRM_U) {
            actor->vel_x.u = (u16) ((s32) (actor->vel_x.u << 16) >> 17);
        }
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G4_SKEL_STEP_RETREAT_BLEND);
        actor_apply_local_vel_xz(actor, 0);
        timer = actor->timer_a.u - 1;
        actor->timer_a.u = timer;
        if ((s16) timer == -1) {
            actor->routine.s = RE2_RTN_MOVE_1;
        }
        return;
    }
}

void birkin_g4_roar_think_noop(void) {
}

void birkin_g4_roar(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    u8 step;

    step = actor->routine.state.step;
    switch (step) {
    case G4_ROAR_INIT:
        actor->anim.word = G4_ANIM_ROAR_FULL;
        actor->routine.state.step = 1U;

    case G4_ROAR_PLAY:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5) != 0) {
            actor->routine.s = G4_RTN_BEAST_PROWL;
        }
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void birkin_g4_howl_think_noop(void) {
}

void birkin_g4_howl_taunt(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    switch (actor->routine.state.step) {
    case G4_HOWL_INIT:
        actor->anim.word = G4_ANIM_HOWL;
        actor->routine.state.step = G4_HOWL_PLAY;
    case G4_HOWL_PLAY:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5) != 0) {
            actor->routine.s = G4_RTN_BEAST_PROWL;
            if (((Re2GameState *)g_game_state)->pl_hp < 0) {
                actor->routine.s = G4_RTN_HOWL;
            }
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void birkin_g4_evade_hop_think_noop(void) {
}

void birkin_g4_evade_hop(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    SVECTOR vec;
    VECTOR v;

    switch (actor->routine.state.step) {
    case G4_EVADE_INIT:
        actor->anim.uword = G4_ANIM_EVADE_HOP;
        actor->routine.state.step = G4_EVADE_WINDUP;
        actor->jump_gravity.u = 0;
        actor->phase_b.s = 0;
        actor->ai_flags |= G4_AI_FLG_LEAP_COMMIT;
        pad_rumble_add_large(8, G4_RUMBLE_AMP_LIGHT, G4_RUMBLE_DELAY_15);
    case G4_EVADE_WINDUP:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5);
        if (actor->anim.parts.frame == G4_EVADE_LAUNCH_FRAME) {
            s16 ang;
            sndmgr_queue_actor_sfx(2, actor);
            actor->routine.state.step = G4_EVADE_LAUNCH;
            vec.vx = G4_EVADE_VEL_X_DEFAULT;
            vec.vy = G4_EVADE_VEL_Y_DEFAULT;
            vec.vz = 0;
            ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo);
            switch (actor->followup_mode.u) {
            case G4_EVADE_DIR_TOWARD:
                break;
            case G4_EVADE_DIR_DIAG_FRONT:
                {
                    s32 r = actor_rand_u8();
                    s32 r2 = actor_rand_u8();
                    ang += ANGLE_45;
                    ang -= (((r & BYTE_MASK) >> (r2 & 3)) & 1) << 10;
                }
                break;
            case G4_EVADE_DIR_SIDE:
                {
                    s32 r = actor_rand_u8();
                    s32 r2 = actor_rand_u8();
                    ang += ANGLE_90;
                    ang -= (((r & BYTE_MASK) >> (r2 & 3)) & 1) << 11;
                }
                break;
            case G4_EVADE_DIR_DIAG_BACK:
                {
                    s32 r = actor_rand_u8();
                    s32 r2 = actor_rand_u8();
                    ang += G4_ANGLE_DIAG_BACK;
                    ang -= (((r & BYTE_MASK) >> (r2 & 3)) & 1) << 10;
                }
                break;
            case G4_EVADE_DIR_BACK:
                ang += ANGLE_180;
                break;
            case G4_EVADE_DIR_NODE:
                {
                    s32 dx, dz;
                    u32 r = actor_rand_u8();
                    u8 cur = g_birkin_g4_nearest_evade_node;
                    s32 t = ((r & BYTE_MASK) % 3) + 3;
                    actor->phase_b.s = (cur + t) & 7;
                    if (g_birkin_g4_nearest_evade_node >= 8) {
                        actor->phase_b.s += 8;
                    }
                    dx = actor->pos_x.w - k_birkin_g4_evade_hop_nodes[actor->phase_b.s].x;
                    dz = actor->pos_z.w - k_birkin_g4_evade_hop_nodes[actor->phase_b.s].z;
                    vec.vx = gte_sqrt_u32(dx * dx + dz * dz) / 5;
                    vec.vy = G4_EVADE_VEL_Y_NODE;
                    ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, k_birkin_g4_evade_hop_nodes[actor->phase_b.s].x, k_birkin_g4_evade_hop_nodes[actor->phase_b.s].z);
                }
                break;
            }
            birkin_g4_set_launch_vel(actor, ang, &vec);
            actor->timer_a.s = actor->vel_x.s / 5;
            actor->timer_a.s *= -1;
            actor->timer_b.s = actor->vel_z / 5;
            actor->timer_b.s *= -1;
            actor_turn_toward_xz(actor, actor->target_x.s, actor->target_z.s, ANGLE_11_25);
            actor->ai_flags |= G4_AI_FLG_AIRBORNE;
        }
        return;
    case G4_EVADE_LAUNCH:
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5);
    case G4_EVADE_AIRBORNE:
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_22_5);
        actor->pos_y += actor->vel_y.s;
        {
            s16 t = actor->vel_y.s + G4_EVADE_GRAVITY_STEP;
            actor->vel_y.s = t - actor->jump_gravity.u;
            actor->jump_gravity.u += 2;
        }
        actor->pos_x.w += actor->vel_x.s;
        actor->pos_z.w += actor->vel_z;
        col_check_actor_bg(actor, FX_QUARTER);
        actor->pos_x.w -= actor->vel_x.s;
        actor->pos_z.w -= actor->vel_z;
        {
            s32 y = actor->floor_y;
            if (actor->pos_y > y) {
                actor->routine.state.step = G4_EVADE_LAND;
                actor->pos_y = y;
                actor->anim.uword = G4_ANIM_EVADE_LAND;
                actor->vel_y.s = 0;
                actor->ai_flags &= ~G4_AI_FLG_AIRBORNE_LEAP;
                if (actor->pos_y == 0) {
                    sndmgr_queue_actor_sfx(3, actor);
                } else {
                    sndmgr_queue_actor_sfx(4, actor);
                }
                pad_rumble_add_large(8, G4_RUMBLE_AMP_LAND, 0);
            }
        }
        v.vx = actor->col_pos.s.x;
        v.vy = actor->col_pos.s.y;
        v.vz = actor->col_pos.s.z;
        {
            s16 h = sca_query_floor_ceil_y(&v, G4_EVADE_FLOOR_CHECK_RAD, FX_QUARTER, 0);
            if (g_sca_query_hit_flags != 0) {
                h = g_sca_query_ceil_y_s16;
            }
            if (h == 0) {
                actor->floor_no.s = 0;
                actor->ai_flags &= ~G4_AI_FLG_ON_CRATE;
            }
        }
        if (actor->pos_y >= G4_CRATE_FLOOR_DROP_Y) {
            actor->floor_no.s = 0;
            actor->ai_flags &= ~G4_AI_FLG_ON_CRATE;
        }
        break;
    case G4_EVADE_LAND:
        actor->vel_x.s += actor->timer_a.s;
        if ((actor->vel_x.s & S16_SIGN_BIT) == (actor->timer_a.s & S16_SIGN_BIT)) {
            actor->vel_x.s = 0;
        }
        actor->vel_z += actor->timer_b.s;
        if ((actor->vel_z & S16_SIGN_BIT) == (actor->timer_b.s & S16_SIGN_BIT)) {
            actor->vel_z = 0;
        }
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_EIGHTH) != 0) {
            actor->routine.u = G4_RTN_BEAST_PROWL;
            actor->special_cooldown.u = G4_COOLDOWN_SPECIAL;
            actor->attack_cooldown.u = 0;
            if (actor->followup_mode.u == G4_EVADE_DIR_NODE) {
                actor->routine.u = G4_RTN_BEAST_CHARGE;
            }
        }
        break;
    default:
        return;
    }

    actor->pos_x.w += actor->vel_x.s;
    actor->pos_z.w += actor->vel_z;
}

void birkin_g4_crouch_leap_think_noop(void) {
}

void birkin_g4_crouch_leap(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    switch (actor->routine.arr[2]) {
    case G4_CROUCH_INIT:
        actor->anim.uword = G4_ANIM_CROUCH_DOWN;
        actor->routine.arr[2] = G4_CROUCH_DOWN;
        actor->ai_flags &= ~G4_AI_FLG_HIT_LANDED;
    case G4_CROUCH_DOWN:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5) != 0) {
            actor->routine.arr[2] = G4_CROUCH_HOLD;
            actor->anim.uword = G4_ANIM_CROUCH_HOLD;
            actor->timer_a.s = G4_COOLDOWN_MED;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G4_CROUCH_HOLD:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5);
        actor_apply_local_vel_xz(actor, 0);
        if (--actor->timer_a.s == -1) {
            actor->routine.arr[2] = G4_CROUCH_LAUNCH;
            if (actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90) != 0) {
                actor->routine.u = G4_RTN_EVADE_HOP;
                actor->followup_mode.u = G4_EVADE_DIR_BACK;
            }
        }
        break;
    case G4_CROUCH_LAUNCH:
        actor->anim.uword = G4_ANIM_CROUCH_LAUNCH;
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        actor->jump_gravity.s = 0;
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_TURN_SLOW);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_EIGHTH);
        actor->routine.u = G4_RTN_LEAP_POUNCE_WINDUP;
        actor->phase_a.u = 0;
        actor->ai_flags |= G4_AI_FLG_AIRBORNE;
        sndmgr_queue_actor_sfx(2, actor);
        pad_rumble_add_large(8, G4_RUMBLE_AMP_LIGHT, 0);
        break;
    }
}

void birkin_g4_intro_drop_think_noop(void) {
}

void birkin_g4_intro_drop(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    switch (actor->routine.state.step) {
    case G4_INTRO_WAIT:
        actor->anim.word = G4_ANIM_INTRO_HANG;
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5);
        if (actor->event_flags & 1) {
            actor->routine.state.step = G4_INTRO_DROP_START;
            RE2_PTR_GET(actor->shadow_slot, Re2ShadowSlot)->active = 7;
            actor->form_flags &= G4_FORM_FLG_HIDDEN_CLR;
        }
        actor->vel_x.s = 0;
        actor->vel_y.s = 0;
        actor->vel_z = 0;
        actor->timer_a.s = 0;
        actor->floor_no.u = 0;
        break;
    case G4_INTRO_DROP_START:
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5);
    case G4_INTRO_FALLING:
        actor->vel_y.s = (s16)((actor->vel_y.u + G4_INTRO_GRAVITY_STEP) - actor->timer_a.u);
        actor->pos_y += actor->vel_y.s;
        actor->timer_a.s -= 1;
        if (actor->floor_y < actor->pos_y) {
            actor->pos_y = actor->floor_y;
            actor->routine.state.step = G4_INTRO_LAND;
            actor->anim.word = G4_ANIM_INTRO_LAND;
            actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        }
        break;
    case G4_INTRO_LAND:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_QUARTER);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G4_INTRO_ROAR_INIT:
        actor->anim.word = G4_ANIM_ROAR_SHORT;
        actor->routine.state.step = G4_INTRO_ROAR_PLAY;
    case G4_INTRO_ROAR_PLAY:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_EIGHTH);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G4_INTRO_DONE:
        actor->routine.s = RE2_RTN_MOVE_1;
        actor->attack_cooldown.u = G4_COOLDOWN_MED;
        break;
    }
}

void birkin_g4_bite_lunge_think_noop(void) {
}

void birkin_g4_bite_lunge(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    BirkinG4Vec3s hit_ofs;
    u8 side;
    u8 *pos0;
    u8 *pos1;
    u8 *pos2;

    switch (actor->routine.state.step) {
        case G4_BITE_INIT:
            actor->anim.uword = G4_ANIM_BITE_LUNGE;
            actor->routine.state.step = G4_BITE_LUNGE;
            actor->phase_b.s = 0;
            actor->phase_a.s = 0;
            actor->timer_a.s = 0;
        case G4_BITE_LUNGE:
            actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
            if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5) != 0) {
                actor->routine.u = G4_RTN_BEAST_PROWL;
                actor->attack_cooldown.s = G4_COOLDOWN_SHORT;
                if (actor->ai_flags & G4_AI_FLG_HIT_LANDED) {
                    actor->attack_cooldown.s = (actor_rand_u8() & BIT_MASK_4) + G4_COOLDOWN_SHORT;
                    actor->charge_cooldown.s = G4_COOLDOWN_LONG;
                    if ((actor_rand_u8() & 1) && actor->dist_to_player < G4_DIST_BITE_EVADE_MAX && actor->jump_stage.u >= 2) {
                        actor->routine.u = G4_RTN_EVADE_HOP;
                        actor->followup_mode.s = (actor_rand_u8() & 1) + 3;
                    }
                }
            }
            if (*RE2_PTR_GET(actor->anim_flags_ptr, u32) & G4_ANIM_FLG_HIT_WINDOW) {
                actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_TURN_SLOW);
                pos0 = RE2_PTR_GET(actor->parts, u8) + G4_PART_MTX_OFS(G4_PART_JAW_CHEST);
                hit_ofs.vx = G4_CHARGE_HIT_OFS_X;
                hit_ofs.vy = 0;
                hit_ofs.vz = 0;
                if (actor_offset_within_xz_dist(pos0, &g_player_pos, G4_CHARGE_HIT_RAD, &hit_ofs) != 0 &&
                    ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                    s32 ang = (((s16)((Re2GameState *)g_game_state)->pl_rot_y - (s16)(actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo) - ANGLE_90)) + ANGLE_90) & ANGLE_MASK;
                    side = (ang < ANGLE_180);
                    if (actor->phase_a.s != 0) {
                        side ^= 1;
                    }
                    if (pl_apply_damage(G4_CHARGE_DMG, 0) != 2) {
                        g_player_state_word = (RE2_BE4(((side | 2) << 16)) + RE2_RTN_DAMAGE_0);
                    } else {
                        g_player_state_word = RE2_RTN_DEAD_0;
                        actor->damage_cnt.u |= S8_SIGN_BIT;
                    }
                    RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG4Work, actor);
                    ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                    actor->phase_b.s = 6;
                    actor->timer_a.s = actor->phase_a.s;
                    sndmgr_queue_actor_sfx(6, actor);
                    pad_rumble_add_small(8, 0);
                    pad_rumble_add_large(5, G4_RUMBLE_AMP_MED, 4);
                }
            }
            if (actor->phase_b.s != 0) {
                actor->phase_b.s--;
                hit_ofs.vx = G4_BLOOD_OFS_X_A;
                hit_ofs.vy = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
                hit_ofs.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
                pos1 = RE2_PTR_GET(actor->parts, u8);
                pos1 += G4_PART_MTX_OFS(G4_PART_JAW_CHEST);
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, actor->yaw.s, pos1, &hit_ofs);
                hit_ofs.vx = G4_BLOOD_OFS_X_B;
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_BLOOD_HEAVY_A, actor->yaw.s, pos1, &hit_ofs);
                pos2 = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, u8);
                hit_ofs.vx = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
                hit_ofs.vy = G4_BLOOD_PL_OFS_Y;
                hit_ofs.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, 0, pos2 + G4_PL_PART0_MTX_OFS, &hit_ofs);
            }
            actor_apply_local_vel_xz(actor, 0);
            break;
    }
}

void birkin_g4_maul_grab_think_noop(void) {
}

void birkin_g4_maul_grab(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    SVECTOR sv;
    void *p;
    s32 dmg;

    switch (actor->routine.state.step) {
    case G4_MAUL_INIT:
        actor->anim.word = G4_ANIM_MAUL_GRAB;
        actor->routine.state.step = G4_MAUL_LOOP;
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_180);
        RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, void, actor);
        actor_sync_grapple_origin(&g_player_actor, anim_a, anim_b, 0);
        g_player_state_word = G4_PL_RTN_GRABBED;
        actor->phase_b.u = 0;
        dmg = G4_MAUL_DMG_BASE;
        if (((Re2GameState *)g_game_state)->pl_hp >= G4_MAUL_LIFE_THRESH) {
            dmg = ((Re2GameState *)g_game_state)->pl_hp - G4_MAUL_LIFE_LEAVE;
        }
        if (pl_apply_damage(dmg, 0) == 2) {
            g_player_state_word = G4_PL_RTN_MAUL_DEATH;
            actor->damage_cnt.u |= S8_SIGN_BIT;
            ((Re2GameState *)g_game_state)->sys_flags |= G4_PL_FLG_DEATH_CAM;
            actor->phase_b.u = 1;
        }
        ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->grapple_anim_a;
        ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->grapple_anim_b;
        ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
        actor->damage_cnt.u |= S8_SIGN_BIT;
        actor->flags |= G4_FLG_MAUL_LOCK;
        ((Re2GameState *)g_game_state)->pl_be_flag |= G4_FLG_MAUL_LOCK;
        ((Re2GameState *)g_game_state)->player_timer = actor->yaw.u + ANGLE_180;
        pad_rumble_add_large(G4_RUMBLE_DUR_MAUL_INIT, G4_RUMBLE_AMP_MAUL_INIT, 0);
        /* fallthrough */
    case G4_MAUL_LOOP:
        ((Re2GameState *)g_game_state)->player_anim_a = actor->grapple_x;
        ((Re2GameState *)g_game_state)->player_anim_b = actor->grapple_z;
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_EIGHTH) != 0) {
            actor->routine.s = G4_RTN_BEAST_PROWL;
            actor->attack_cooldown.u = G4_COOLDOWN_MAUL;
            actor->charge_cooldown.u = G4_COOLDOWN_MAUL;
            actor->roar_cooldown.u = G4_COOLDOWN_MAUL;
            if (actor->phase_b.u & 1) {
                actor->attack_cooldown.u = G4_COOLDOWN_MAUL_KILL;
                actor->charge_cooldown.u = G4_COOLDOWN_MAUL_KILL;
            }
            actor->damage_cnt.u &= BIT_MASK_7;
            actor->flags &= ~G4_FLG_MAUL_LOCK;
        }
        if (actor->anim.parts.frame == 8) {
            sv.vx = G4_BLOOD_OFS_X_A;
            sv.vy = ANGLE_22_5;
            sv.vz = 0;
            p = RE2_PTR_GET(actor->parts, BirkinPartWork);
            p = ((BirkinPartWork *)p)[G4_PART_JAW_CHEST].world.w.rot;
            esp_spawn_basic(G4_ESP_SCALE_XXL, actor->yaw.s, p, &sv);
            sv.vx = G4_BLOOD_OFS_X_B;
            sv.vy = 0;
            esp_spawn_basic(G4_ESP_BLOOD_MAUL_BURST, actor->yaw.s, p, &sv);
            pad_rumble_add_small(6, 0);
            pad_rumble_add_large(8, G4_RUMBLE_AMP_MAX, 3);
            pad_rumble_add_small(3, G4_RUMBLE_DELAY_15);
            pad_rumble_add_small(2, G4_RUMBLE_DELAY_20);
            pad_rumble_add_large(G4_RUMBLE_DUR_MAUL_HOLD, G4_RUMBLE_AMP_LAND, G4_RUMBLE_DELAY_11);
            pad_rumble_add_small(3, G4_RUMBLE_DELAY_25);
            pad_rumble_add_large(G4_RUMBLE_DUR_MAUL_HIT, G4_RUMBLE_AMP_MAX, G4_RUMBLE_DELAY_25);
            pad_rumble_add_small(3, G4_RUMBLE_DELAY_40);
            pad_rumble_add_small(3, G4_RUMBLE_DELAY_45);
            pad_rumble_add_small(3, G4_RUMBLE_DELAY_50);
            pad_rumble_add_large(G4_RUMBLE_DUR_MAUL_HIT, G4_RUMBLE_AMP_MAX, G4_RUMBLE_DELAY_50);
            pad_rumble_add_small(3, G4_RUMBLE_DELAY_65);
            pad_rumble_add_small(G4_RUMBLE_DUR_MAUL_END, G4_RUMBLE_DELAY_70);
            pad_rumble_add_large(8, G4_RUMBLE_AMP_MAX, G4_RUMBLE_DELAY_70);
        }
        if ((actor->phase_b.u & 1) && (actor->anim.parts.frame == G4_MAUL_STAIN_FRAME)) {
            BirkinPartWork *q = RE2_PTR_GET(actor->parts, BirkinPartWork);
            q[G4_PART_JAW_CHEST].flags |= S8_SIGN_BIT;
            q = &q[G4_PART_JAW_CHEST];
            q->u130.stain.stain_timer = G4_MAUL_STAIN_TIMER;
            q->u130.stain.stain_color = G4_MAUL_STAIN_COLOR;
            sv.vx = G4_BLOOD_OFS_X_MAUL_A - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vy = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
            p = RE2_PTR_GET(actor->parts, BirkinPartWork);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 2) + G4_ESP_SCALE_HUGE, actor->yaw.s, ((BirkinPartWork *)p)[G4_PART_JAW_CHEST].world.w.rot, &sv);
        }
        if (actor->anim.parts.frame >= 9) {
            sv.vx = G4_BLOOD_OFS_X_MAUL_A - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vy = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
            p = RE2_PTR_GET(actor->parts, BirkinPartWork);
            p = ((BirkinPartWork *)p)[G4_PART_JAW_CHEST].world.w.rot;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 2) + G4_ESP_SCALE_SMALL, actor->yaw.s, p, &sv);
            sv.vx = G4_BLOOD_OFS_X_MAUL_B - ((actor_rand_u8() & BYTE_MASK) * 2);
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + G4_ESP_SCALE_SMALL) | G4_ESP_VARIANT_BIT, actor->yaw.s, p, &sv);
        }
        break;
    }
}

void birkin_g4_crate_jump_think_noop(void) {
}

void birkin_g4_crate_jump(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    s32 pad1[4];
    SVECTOR launch_vel;
    s32 pad2[2];
    s16 tx;
    s16 tz;

    if (actor->routine.state.step == 0) {
        actor->phase_a.u = g_birkin_g4_valid_jump_node_ids[(actor_rand_u8() & BYTE_MASK) % g_birkin_g4_valid_jump_node_cnt];
    }
    tx = k_birkin_g4_crate_jump_nodes[actor->phase_a.s].x;
    tz = k_birkin_g4_crate_jump_nodes[actor->phase_a.s].z;
    actor->timer_a.u += 1;

    switch (actor->routine.state.step) {
    case G4_CRATE_INIT:
        actor->anim.word = G4_ANIM_LEAP_WINDUP;
        actor->routine.state.step = G4_CRATE_WINDUP;
        actor->jump_gravity.s = 0;
        actor->phase_b.s = 0;
        actor->leap_target_idx.s = 0;
        actor->jump_timer.s = 0;
        actor->ai_flags &= ~G4_AI_FLG_HIT_LANDED;
        pad_rumble_add_large(8, G4_RUMBLE_AMP_LIGHT, G4_RUMBLE_DELAY_15);
    case G4_CRATE_WINDUP:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), 0);
        actor_turn_toward_xz(actor, tx, tz, G4_TURN_SLOW);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_EIGHTH);
        if (actor->anim.parts.frame == G4_LEAP_TAKEOFF_FRAME) {
            actor->routine.state.step = G4_CRATE_TAKEOFF;
            actor->vel_y.s = G4_CRATE_JUMP_VEL_Y_UP;
            actor->phase_b.s = G4_CRATE_JUMP_STEPS_UP;
            if (actor->routine.state.sub.u == G4_SUB_CRATE_JUMP_NEXT) {
                actor->vel_y.s = G4_CRATE_JUMP_VEL_Y_NEXT;
                actor->phase_b.s = G4_CRATE_JUMP_STEPS_NEXT;
            }
            actor->vel_z = 0;
            actor->timer_a.s = 0;
            actor->ai_flags |= G4_AI_FLG_LEAP_COMMIT;
            actor_turn_toward_xz(actor, tx, tz, G4_TURN_MED);
            actor->ai_flags |= G4_AI_FLG_AIRBORNE;
            sndmgr_queue_actor_sfx(2, actor);
        }
        break;
    case G4_CRATE_TAKEOFF:
        actor_turn_toward_xz(actor, tx, tz, G4_TURN_FAST);
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_EIGHTH);
        actor->pos_y += actor->vel_y.s;
        actor->vel_y.s = actor->vel_y.u + G4_LEAP_GRAVITY_STEP - actor->jump_gravity.u;
        actor->jump_gravity.s += 2;
        break;
    case G4_CRATE_APEX_INIT:
        actor->anim.word = G4_ANIM_LEAP_APEX;
        actor->routine.state.step = G4_CRATE_AIRBORNE;
    case G4_CRATE_AIRBORNE:
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_TURN_MED);
        if (actor->ai_flags & G4_AI_FLG_FALLING) {
            actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G4_TURN_MED);
        }
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), ANGLE_22_5);
        actor->pos_y += actor->vel_y.s;
        actor->vel_y.s = actor->vel_y.u + G4_LEAP_GRAVITY_STEP - actor->jump_gravity.u;
        actor->jump_gravity.s += 2;
        if (actor->vel_y.s > 0 && !(actor->ai_flags & G4_AI_FLG_FALLING)) {
            actor->ai_flags |= G4_AI_FLG_FALLING;
            actor->anim.word = G4_ANIM_LEAP_FALL;
        }
        actor->pos_x.w += actor->vel_x.s;
        actor->pos_z.w += actor->vel_z;
        col_check_actor_bg(actor, FX_QUARTER);
        actor->pos_x.w -= actor->vel_x.s;
        actor->pos_z.w -= actor->vel_z;
        {
            s32 fy = actor->floor_y;
            if (fy < actor->pos_y) {
                actor->routine.s = G4_RTN_LEAP_LAND;
                actor->pos_y = fy;
                actor->vel_y.s = 0;
                if (actor->floor_y == G4_CRATE_FLOOR_Y) {
                    actor->ai_flags |= G4_AI_FLG_ON_CRATE;
                }
                pad_rumble_add_large(8, G4_RUMBLE_AMP_LAND, 0);
            }
        }
        if (actor->pos_y < G4_CRATE_FLOOR_HIGH_Y) {
            actor->floor_no.u = 2;
        }
        if (actor->pos_y >= G4_CRATE_FLOOR_DROP_Y) {
            actor->floor_no.u = 0;
        }
        break;
    }

    if (actor->phase_b.s != 0) {
        s32 dx = tx - actor->pos_x.w;
        s32 dz = tz - actor->pos_z.w;
        launch_vel.vx = gte_sqrt_u32(dx * dx + dz * dz) / actor->phase_b.s;
        launch_vel.vy = actor->vel_y.u;
        launch_vel.vz = 0;
        birkin_g4_set_launch_vel(actor, (s16)actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, tx, tz), &launch_vel);
        actor->pos_x.w += actor->vel_x.s;
        actor->pos_z.w += actor->vel_z;
        actor->phase_b.s -= 1;
    }
}

void birkin_g4_stain_claw_blood(void *actor, s32 claw_side) {
    BirkinG4Work *work = actor;
    BirkinPartWork *part;

    part = &RE2_PTR_GET(work->parts, BirkinPartWork)[G4_PART_R_CLAW_TIP - (claw_side * 5)];
    part->u130.stain.stain_timer = G4_CLAW_STAIN_TIMER;
    part->u130.stain.stain_color = G4_CLAW_STAIN_COLOR;
    part->flags |= S8_SIGN_BIT;
}

void birkin_g4_fx_flame_hit(void *actor) {
    BirkinG4Work *work = actor;
    BirkinPartWork *parts;

    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_XL) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_JAW_CHEST].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_ROOT].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[5].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[1].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[15].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[12].world.w.rot, 0);
}

void birkin_g4_fx_acid_hit(void *actor) {
    BirkinG4Work *work = actor;
    BirkinPartWork *parts;

    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_XL) | G4_ESP_BANK_ACID, work->yaw.s, parts[G4_PART_JAW_CHEST].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_ACID, work->yaw.s, parts[G4_PART_ROOT].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, work->yaw.s, parts[5].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, work->yaw.s, parts[G4_PART_HEAD_AIM].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, work->yaw.s, parts[16].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, work->yaw.s, parts[1].world.w.rot, 0);
}

void birkin_g4_fx_grenade_hit(void *actor) {
    BirkinG4Work *work = actor;
    BirkinPartWork *parts;

    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_XL) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_JAW_CHEST].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_XXL) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_ROOT].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[15].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[5].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, work->yaw.s, parts[2].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_SMALL) | G4_ESP_BANK_ACID, work->yaw.s, parts[G4_PART_ROOT].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_TINY) | G4_ESP_BANK_ACID, work->yaw.s, parts[15].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_TINY) | G4_ESP_BANK_ACID, work->yaw.s, parts[4].world.w.rot, 0);
}

void birkin_g4_fx_heavy_explosive_hit(void *actor) {
    BirkinG4Work *work = actor;
    BirkinPartWork *parts;

    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_D) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_JAW_CHEST].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_C) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_ROOT].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_A) | G4_ESP_BANK_FLAME, work->yaw.s, parts[15].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_B) | G4_ESP_BANK_FLAME, work->yaw.s, parts[5].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_B) | G4_ESP_BANK_FLAME, work->yaw.s, parts[1].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_B) | G4_ESP_BANK_FLAME, work->yaw.s, parts[11].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_C) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_HEAD_AIM].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_B) | G4_ESP_BANK_FLAME, work->yaw.s, parts[23].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_B) | G4_ESP_BANK_FLAME, work->yaw.s, parts[20].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_ACID, work->yaw.s, parts[2].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_ACID, work->yaw.s, parts[G4_PART_ROOT].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_ACID, work->yaw.s, parts[15].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_ACID, work->yaw.s, parts[4].world.w.rot, 0);
    parts = RE2_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_ACID, work->yaw.s, parts[G4_PART_HEAD_AIM].world.w.rot, 0);
}

void birkin_g4_fx_rocket_hit(Re2Actor *actor) {
    SVECTOR pos;
    u8 *p;
    u8 *q;

    p = RE2_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = G4_ESP_ROCKET_TOP_VY_BASE - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XL) | G4_ESP_BANK_ROCKET, actor->rot_y.s, p + G4_PART_MTX_OFS(G4_PART_HEAD_AIM), &pos);

    p = RE2_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XL) | G4_ESP_BANK_ROCKET, actor->rot_y.s, p + G4_PART_MTX_OFS(G4_PART_HEAD_AIM), &pos);

    p = RE2_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XXL) | G4_ESP_BANK_ROCKET, actor->rot_y.s, p + G4_PART_MTX_OFS(G4_PART_ROOT), &pos);

    p = RE2_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XXL) | G4_ESP_BANK_ROCKET, actor->rot_y.s, p + G4_PART_MTX_OFS(1), &pos);

    p = RE2_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_LARGE) | G4_ESP_BANK_ROCKET, actor->rot_y.s, p + G4_PART_MTX_OFS(G4_PART_L_SHOULDER), &pos);

    p = RE2_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_LARGE) | G4_ESP_BANK_ROCKET, actor->rot_y.s, p + G4_PART_MTX_OFS(G4_PART_L_ARM), &pos);

    p = RE2_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_LARGE) | G4_ESP_BANK_ROCKET, actor->rot_y.s, p + G4_PART_MTX_OFS(G4_PART_JAW_CHEST), &pos);

    p = RE2_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_LARGE) | G4_ESP_BANK_ROCKET, actor->rot_y.s, p + G4_PART_MTX_OFS(4), &pos);

    p = RE2_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_LARGE) | G4_ESP_BANK_ROCKET, actor->rot_y.s, p + G4_PART_MTX_OFS(G4_PART_R_SHOULDER), &pos);

    q = RE2_PTR_GET(actor->parts, u8);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, actor->rot_y.s, q + G4_PART_MTX_OFS(1), NULL);
    q = RE2_PTR_GET(actor->parts, u8);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, actor->rot_y.s, q + G4_PART_MTX_OFS(G4_PART_L_SHOULDER), NULL);
    q = RE2_PTR_GET(actor->parts, u8);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, actor->rot_y.s, q + G4_PART_MTX_OFS(4), NULL);
}

void birkin_g4_update_blood_spray(BirkinG4Work *actor) {
    SVECTOR sv1;
    SVECTOR sv2;
    SVECTOR sv3;
    MATRIX mat;
    u16 ang;

    switch (actor->heavy_hit_flag.u) {
    case G4_BLOOD_IDLE:
        break;
    case G4_BLOOD_START:
        actor->heavy_hit_flag.u = G4_BLOOD_SPRAY;
        actor->blood_spray_timer = 0;
        actor->blood_spray_yaw = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo);
        /* fallthrough */
    case G4_BLOOD_SPRAY:
        sv1.vx = 0;
        ang = actor->blood_spray_yaw;
        sv1.vy = ang;
        sv1.vz = 0;
        gte_rot_matrix_yxz(&sv1, &mat);

        sv1.vx = -(actor->blood_spray_timer * G4_BLOOD_SPRAY_STEP_X);
        sv1.vy = G4_BLOOD_SPRAY_BASE_Y;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv2);

        sv1.vx = G4_BLOOD_SPRAY_DELTA_X;
        sv1.vy = -G4_COL_SIZE_CRATE;
        sv1.vz = 0;
        if ((actor->hit_zone % 3) == 0) {
            sv1.vy = G4_COL_SIZE_CRATE;
        }
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv3);

        {
            BirkinPartWork *parts = (BirkinPartWork *)RE2_PTR_GET(actor->parts, u8);
            sv1.vx = actor->pos_x.s.lo + sv2.vx;
            sv1.vy = parts[G4_PART_TORSO_LOWER].world.w.tr.s.y.s.lo + sv2.vy;
            sv1.vz = actor->pos_z.s.lo + sv2.vz;
        }
        esp_spawn_basic(((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)) | G4_ESP_VARIANT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_timer++;
        sv1.vx = (actor->pos_x.s.lo + sv2.vx + sv3.vx) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        sv1.vz = (actor->pos_z.s.lo + sv2.vz + sv3.vz) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)), (s16)ang, &k_gte_identity_mtx, &sv1);

        if (actor->blood_spray_timer == 1) {
            esp_spawn_basic(G4_ESP_BLOOD_SPRAY_BIG, (s16)(ang + ANGLE_180), &k_gte_identity_mtx, &sv1);
            esp_spawn_basic(G4_ESP_BLOOD_SPRAY_MED, (s16)(ang + ANGLE_180), &k_gte_identity_mtx, &sv1);
        }

        actor->blood_spray_timer++;
        sv1.vx = actor->pos_x.s.lo + sv2.vx + ((u16)sv3.vx << 1);
        sv1.vz = actor->pos_z.s.lo + sv2.vz + ((u16)sv3.vz << 1);
        esp_spawn_basic(((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)) | G4_ESP_VARIANT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_timer++;
        sv1.vx = (actor->pos_x.s.lo + sv2.vx + sv3.vx * 3) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        sv1.vz = (actor->pos_z.s.lo + sv2.vz + sv3.vz * 3) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)), (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_timer++;
        sv1.vx = actor->pos_x.s.lo + sv2.vx + ((u16)sv3.vx << 2);
        sv1.vz = actor->pos_z.s.lo + sv2.vz + ((u16)sv3.vz << 2);
        esp_spawn_basic(((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)) | G4_ESP_VARIANT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_timer++;
        sv1.vx = (actor->pos_x.s.lo + sv2.vx + sv3.vx * 5) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        sv1.vz = (actor->pos_z.s.lo + sv2.vz + sv3.vz * 5) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)), (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_timer++;
        sv1.vx = actor->pos_x.s.lo + sv2.vx + sv3.vx * 6;
        sv1.vz = actor->pos_z.s.lo + sv2.vz + sv3.vz * 6;
        esp_spawn_basic(((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)) | G4_ESP_VARIANT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_timer++;
        sv1.vx = (actor->pos_x.s.lo + sv2.vx + sv3.vx * 7) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        sv1.vz = (actor->pos_z.s.lo + sv2.vz + sv3.vz * 7) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_END_STEP)) - (actor_rand_u8() & BYTE_MASK)), (s16)ang, &k_gte_identity_mtx, &sv1);

        if (actor->blood_spray_timer++ >= G4_BLOOD_SPRAY_MAX_TICKS) {
            actor->heavy_hit_flag.u = 0;
        }
        break;
    }
}

void birkin_g4_damage_dispatch(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    u32 idx = actor->form_flags & 1;
    RE2_FPTR_GET(k_birkin_g4_damage_form_tbl[idx], BirkinG4FormFn)(actor, anim_a, anim_b);
}

void birkin_g4_biped_damage(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    u16 ang;
    BirkinPartWork *p;

    if (actor->routine.state.step == 0) {
        p = &RE2_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_TORSO_LOWER];
        ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo);
        sv1.vx = 0;
        sv1.vy = ang;
        sv1.vz = 0;
        gte_rot_matrix_yxz(&sv1, &mat);

        sv1.vx = G4_DMG_BLOOD_OFS_X;
        sv1.vy = G4_DMG_BLOOD_OFS_Y;
        sv2.vx = (actor->vel_x.u * 4) + G4_DMG_BLOOD_VEL_BASE;
        sv2.vy = 0;
        sv2.vz = 0;
        if ((actor->hit_zone % 3) == 0) {
            sv1.vx = G4_DMG_BLOOD_LOW_X;
            sv1.vy = G4_DMG_BLOOD_LOW_Y_A;
            sv2.vx = (actor->vel_x.u * 2) + G4_DMG_BLOOD_LOW_X;
            sv2.vy = G4_DMG_BLOOD_LOW_Y_B;
        }
        if ((actor->hit_zone % 3) == 2) {
            sv1.vx = G4_DMG_BLOOD_OFS_X;
            sv1.vy = G4_DMG_BLOOD_HIGH_Y;
            sv2.vx = (actor->vel_x.u * 2) + G4_DMG_BLOOD_OFS_X;
            sv2.vy = G4_DMG_BLOOD_HIGH_Y;
        }
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
        sv1.vx += p->world.w.tr.s.x.s.lo;
        sv1.vy += p->world.w.tr.s.y.s.lo;
        sv1.vz += p->world.w.tr.s.z.s.lo;

        gte_apply_matrix_sv_asm(&mat, &sv2, &sv2);
        sv2.vx += p->world.w.tr.s.x.s.lo;
        sv2.vy += p->world.w.tr.s.y.s.lo;
        sv2.vz += p->world.w.tr.s.z.s.lo;

        if (actor->routine.state.sub.u != WPN_FLAMETHROWER && actor->routine.state.sub.u != WPN_BOWGUN) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XL) | G4_ESP_VARIANT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);
            sv1.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G4_TURN_FAST;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XL, (s16)ang, &k_gte_identity_mtx, &sv1);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XL, (s16)ang, &k_gte_identity_mtx, &sv2);
            sv1.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G4_TURN_FAST;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XL, (s16)ang, &k_gte_identity_mtx, &sv2);
            if (actor->routine.state.sub.u != WPN_KNIFE) {
                sndmgr_queue_actor_sfx(2, actor);
            }
        }
        if (actor->routine.state.sub.u == WPN_MAGNUM || actor->routine.state.sub.u == WPN_MAGNUM_CUSTOM) {
            actor->heavy_hit_flag.s = 1;
        }
        if (actor->hit_zone < 3) {
            if (actor->routine.state.sub.u == WPN_GRENADE_EXPL) {
                birkin_g4_fx_grenade_hit(actor);
            }
            if (actor->routine.state.sub.u == WPN_ROCKET_LAUNCHER) {
                birkin_g4_fx_heavy_explosive_hit(actor);
            }
            if (actor->routine.state.sub.u == WPN_GRENADE_FLAME) {
                birkin_g4_fx_flame_hit(actor);
            }
            if (actor->routine.state.sub.u == WPN_GRENADE_ACID) {
                birkin_g4_fx_acid_hit(actor);
            }
        }
        if (actor->routine.state.sub.u == WPN_SPARK_SHOT) {
            birkin_g4_fx_rocket_hit((Re2Actor *)actor);
        }
        if (actor->ai_flags & G4_AI_FLG_FLINCHING) {
            actor->routine.s = actor->saved_routine.s;
            birkin_g4_biped_flinch(actor, anim_a, anim_b);
            return;
        }
        actor->flinch_meter.u += k_birkin_g4_flinch_weight_tbl[actor->routine.state.sub.u - 1];
        if (!(actor->ai_flags & G4_AI_FLG_FLINCH_ACTIVE)) {
            actor->ai_flags |= G4_AI_FLG_FLINCH_ACTIVE;
            actor->flinch_decay_timer.s = G4_COOLDOWN_SHORT;
        }
        if (actor->flinch_meter.u < G4_FLINCH_METER_THRESH) {
            actor->routine.s = actor->saved_routine.s;
            birkin_g4_ai_dispatch(actor, anim_a, anim_b);
            return;
        }
        actor->flinch_meter.u = 0;
        actor->flinch_decay_timer.s = 0;
        actor->ai_flags &= G4_AI_FLG_FLINCH_CLR;
    }
    birkin_g4_biped_flinch(actor, anim_a, anim_b);
}

void birkin_g4_biped_flinch(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    u8 step;

    step = actor->routine.state.step;
    switch (step) {
    case G4_FLINCH_INIT:
        actor->anim.word = G4_ANIM_BIPED_FLINCH;
        actor->routine.state.step = 1U;
        actor->ai_flags |= G4_AI_FLG_FLINCHING;

    case G4_FLINCH_PLAY:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), FX_EIGHTH) != 0) {
            actor->routine.s = RE2_RTN_MOVE_1;
            actor->damage_cnt.u &= BIT_MASK_7;
            actor->ai_flags &= G4_AI_FLG_FLINCHING_CLR;
        }
        return;
    }
}

void birkin_g4_beast_damage(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    SVECTOR v1;
    SVECTOR v2;
    BirkinG4RawMtx32 mat;
    Re2PartsWork *p;
    u16 ang;

    if (actor->routine.state.step == 0) {
        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[G4_PART_JAW_CHEST];
        ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo);
        v1.vx = 0;
        v1.vy = ang;
        v1.vz = 0;
        gte_rot_matrix_yxz(&v1, &mat);
        v1.vx = G4_DMG_BLOOD_OFS_X;
        v1.vy = G4_DMG_BLOOD_OFS_Y;
        v2.vx = actor->vel_x.u * 4 + G4_DMG_BLOOD_VEL_BASE;
        v2.vy = 0;
        v2.vz = 0;
        if ((u8)(actor->hit_zone % 3) == 0) {
            v1.vx = G4_DMG_BLOOD_LOW_X;
            v1.vy = G4_DMG_BLOOD_LOW_Y_A;
            v2.vx = actor->vel_x.u * 2 + G4_DMG_BLOOD_LOW_X;
            v2.vy = G4_DMG_BLOOD_LOW_Y_B;
        }
        gte_apply_matrix_sv_asm(&mat, &v1, &v1);
        v1.vx += p->world_x.u.lo;
        v1.vy += p->world_y.u.lo;
        v1.vz += p->world_z.u.lo;
        gte_apply_matrix_sv_asm(&mat, &v2, &v2);
        v2.vx += p->world_x.u.lo;
        v2.vy += p->world_y.u.lo;
        v2.vz += p->world_z.u.lo;
        if (actor->routine.state.sub.u != WPN_FLAMETHROWER && actor->routine.state.sub.u != WPN_BOWGUN) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G4_ESP_SCALE_XL) | G4_ESP_VARIANT_BIT, (s16)ang, &k_gte_identity_mtx, &v1);
            v1.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G4_TURN_FAST;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 3) + G4_ESP_SCALE_XL, (s16)ang, &k_gte_identity_mtx, &v1);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 3) + G4_ESP_SCALE_XL, (s16)ang, &k_gte_identity_mtx, &v2);
            v1.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G4_TURN_FAST;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 3) + G4_ESP_SCALE_XL, (s16)ang, &k_gte_identity_mtx, &v2);
            if (actor->routine.state.sub.u != WPN_KNIFE) {
                sndmgr_queue_actor_sfx(G4_SFX_DAMAGE_HIT, actor);
            }
        }
        if (actor->routine.state.sub.u == WPN_MAGNUM || actor->routine.state.sub.u == WPN_MAGNUM_CUSTOM) {
            actor->heavy_hit_flag.s = 1;
        }
        if (actor->hit_zone < 3) {
            if (actor->routine.state.sub.u == WPN_GRENADE_EXPL) {
                birkin_g4_fx_grenade_hit(actor);
            }
            if (actor->routine.state.sub.u == WPN_ROCKET_LAUNCHER) {
                birkin_g4_fx_heavy_explosive_hit(actor);
            }
            if (actor->routine.state.sub.u == WPN_GRENADE_FLAME) {
                birkin_g4_fx_flame_hit(actor);
            }
            if (actor->routine.state.sub.u == WPN_GRENADE_ACID) {
                birkin_g4_fx_acid_hit(actor);
            }
        }
        if (actor->routine.state.sub.u == WPN_SPARK_SHOT) {
            birkin_g4_fx_rocket_hit((Re2Actor *)actor);
        }
        actor->flinch_meter.u += k_birkin_g4_flinch_weight_tbl[actor->routine.state.sub.u - 1];
        if (!(actor->ai_flags & G4_AI_FLG_FLINCH_ACTIVE)) {
            actor->ai_flags |= G4_AI_FLG_FLINCH_ACTIVE;
            actor->flinch_decay_timer.u = G4_COOLDOWN_SHORT;
        }
        actor->jump_timer.u += G4_DMG_JUMP_TIMER_BONUS;
        actor->routine.u = actor->saved_routine.u;
        if (actor->special_cooldown.u == 0 && actor->pos_y == 0 && !(actor_rand_u8() & 3)) {
            if (!(actor->ai_flags & G4_AI_FLG_LEAP_COMMIT)) {
                actor->routine.u = G4_RTN_EVADE_HOP;
                actor->followup_mode.s = G4_EVADE_DIR_DIAG_FRONT;
                if (!(actor_rand_u8() & 3)) {
                    actor->followup_mode.s = G4_EVADE_DIR_BACK;
                }
                if (!(actor_rand_u8() & 3)) {
                    actor->routine.u = G4_RTN_LEAP_POUNCE;
                }
            }
        }
        actor->ai_flags |= G4_AI_FLG_DAMAGE_INTERRUPT;
        birkin_g4_ai_dispatch(actor, anim_a, anim_b);
        actor->ai_flags &= ~G4_AI_FLG_DAMAGE_INTERRUPT;
    }
}

void birkin_g4_damage_unused_noop(void) {
}

void birkin_g4_death_dispatch(void *actor, s32 anim_a, s32 anim_b) {
    birkin_g4_death_collapse(actor, anim_a, anim_b);
}
