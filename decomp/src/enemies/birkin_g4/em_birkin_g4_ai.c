/* enemies/birkin_g4/em_birkin_g4_ai.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Birkin G4 packed actor routine states & sub-state indices */
#define G4_RTN_BEAST_PROWL           0x01030000
#define G4_RTN_BEAST_CHARGE          0x01040000
#define G4_RTN_LEAP_POUNCE           0x01050000
#define G4_RTN_LEAP_POUNCE_WINDUP    0x01050100
#define G4_RTN_LEAP_LAND             0x01060000
#define G4_RTN_WALL_KICK             0x01070000
#define G4_RTN_BIPED_RETREAT         0x01080000
#define G4_RTN_HOWL                  0x010A0000
#define G4_RTN_EVADE_HOP             0x010B0000
#define G4_RTN_CROUCH_LEAP           0x010C0000
#define G4_RTN_BITE_LUNGE            0x010E0000
#define G4_RTN_MAUL_GRAB             0x010F0000
#define G4_RTN_CRATE_JUMP_UP         0x01100000
#define G4_RTN_CRATE_JUMP_NEXT       0x01110000
#define G4_SUB_INTRO_DROP            13
#define G4_SUB_CRATE_JUMP_NEXT       17
#define G4_PL_RTN_GRABBED            0x05000000
#define G4_PL_RTN_DEATH_BASE         0x06000000
#define G4_PL_RTN_MAUL_DEATH         0x06020000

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
#define G4_ANIM_CHARGE               0x00000700
#define G4_ANIM_BIPED_WALK           0x02001F00
#define G4_ANIM_BEAST_PROWL          0x05000F00
#define G4_ANIM_LEAP_WINDUP          0x06000700
#define G4_ANIM_CROUCH_LAUNCH        0x06080700
#define G4_ANIM_WALL_KICK_R          0x07000F00
#define G4_ANIM_BIPED_FLINCH         0x08050700
#define G4_ANIM_ROAR_SHORT           0x09000700
#define G4_ANIM_SLASH_FOLLOWUP       0x09000F00
#define G4_ANIM_XFORM_ROAR           0x0A000700
#define G4_ANIM_ROAR_FULL            0x0A000F00
#define G4_ANIM_XFORM_KNEEL          0x0B000F00
#define G4_ANIM_XFORM_MORPH          0x0C000F00
#define G4_ANIM_LEAP_APEX            0x0D000F00
#define G4_ANIM_LEAP_FALL            0x0E000F00
#define G4_ANIM_WALL_KICK_FALL       0x0E000300
#define G4_ANIM_LEAP_LAND            0x0F020300
#define G4_ANIM_WALL_KICK_L          0x10000F00
#define G4_ANIM_HOWL                 0x12000F00
#define G4_ANIM_EVADE_HOP            0x13000F00
#define G4_ANIM_EVADE_LAND           0x14060800
#define G4_ANIM_CROUCH_DOWN          0x15000F00
#define G4_ANIM_CROUCH_HOLD          0x16000F00
#define G4_ANIM_INTRO_HANG           0x17000000
#define G4_ANIM_INTRO_LAND           0x19050300
#define G4_ANIM_BITE_LUNGE           0x1A000F00
#define G4_ANIM_MAUL_GRAB            0x1B000700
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

typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A60];
        u32 sys_flags_b;
        u8 pad1A64[0x46];
        u16 player_pos_x_lo;
        u8 pad1AAC[6];
        u16 player_pos_z_lo;
    } s18000;
} BirkinG4MainGameState;
typedef struct {
    u8 pad0[0xC];
    s16 weight_a;
    u8 pad0E[2];
    s16 weight_b;
    u8 pad12[2];
    s16 weight_c;
    u8 pad16[2];
    s16 weight_d;
    u8 pad1A[2];
    s16 weight_e;
} BirkinG4InitMorphCtrl;
typedef struct {
    u32 flags;
    u8 pad04[0x48];
    s32 world_pos[3];
    u8 pad58[0xC8];
    F5_PTR_CELL(BirkinG4InitMorphCtrl) morph_ctrl;
    u8 pad124[0xC];
    s16 ik_ofs_x;
    s16 ik_ofs_y;
    s16 ik_limit_a;
    s16 ik_limit_b;
    s16 ik_limit_c;
    s16 ik_limit_d;
    u8 pad13C[0x3C];
} BirkinG4InitPart;
typedef struct {
    u8 pad0[0xE];
    s8 mode_flag;
} BirkinG4InitShadowSlot;
typedef struct {
    u8 b0, b1, b2, b3;
    s16 h4, h6, h8, hA;
    u8 pad0C[0x10];
} BirkinG4EyeUvState;
typedef struct {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 main;
            s8 sub;
            u8 phase;
            u8 step;
        } b;
    } state;
    u8 enemy_id;
    u8 pad09[0x123];
    s16 col_half_w;
    s16 col_half_d;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    s16 col_size_x;
    s16 col_size_z;
    s16 col_size_y;
    u8 pad13C[0x10];
    s16 sec_col_half_w;
    s16 sec_col_half_d;
    s16 sec_col_ofs_x;
    s16 sec_col_ofs_z;
    s16 sec_col_ofs_y;
    s16 sec_col_size_x;
    s16 sec_col_size_z;
    s16 sec_col_size_y;
    u8 pad15C[0x4E];
    u16 form_flags;
    u8 pad1AC[0x3C];
    u32 anim_state;
    u8 pad1EC[1];
    s8 hit_cnt_high;
    s8 hit_cnt_mid;
    s8 hit_cnt_low;
    u8 pad1F0[2];
    s16 life;
    u8 pad1F4[0x14];
    F5_PTR_CELL(BirkinG4InitShadowSlot) shadow_slot;
    u8 pad20C[0x18];
    u32 grapple_anim_a;
    u32 grapple_anim_b;
    u8 pad22C[8];
    F5_PTR_CELL(BirkinG4InitPart) parts;
    u8 pad238[0x24];
    s8 hit_flags;
    s8 aim_part_idx;
    u8 pad25E[6];
    s16 col_param_a;
    u8 pad266[2];
    s16 col_param_b;
    u8 pad26A[2];
    s16 col_param_c;
    u8 pad26E[1];
    s8 damage_cnt;
    u8 pad270[0x14];
    s32 hitbox_count;
    u8 pad288[2];
    s16 hit_radius_bonus;
    u8 pad28C[0x18];
    F5_PTR_CELL(void) morph_cb;
    u8 pad2A8[0xE];
    u16 ai_flags;
    s8 flinch_decay_timer;
    s8 flinch_meter;
    s8 attack_cooldown;
    u8 pad2BB[7];
    s8 followup_mode;
    s8 jaw_pulse_idx;
    s8 jaw_state;
    s8 blood_spray_state;
    u8 pad2C6[6];
    s16 pounce_param;
    s8 charge_cooldown;
    s8 special_cooldown;
    u8 pad2D0[3];
    s8 prowl_dir;
    s16 jump_timer;
    s8 jump_stage;
    u8 pad2D7[1];
    s8 roar_cooldown;
} BirkinG4InitWork;
typedef struct {
    u8 pad0[0x18284];
    s32 morph_pool_ptr;
    u8 pad18288[0x10];
    F5_PTR_CELL(void) pl_hit_cb_tbl[0x40];
    F5_PTR_CELL(void) pl_dead_cb_tbl[0x40];
    u8 pad18498[0x15A4];
    u32 player_flags;
    u8 pad19A40[0x264];
    u32 player_grapple_anim_a;
    u32 player_grapple_anim_b;
    u8 pad19CAC[0x24];
    F5_PTR_CELL(BirkinG4InitWork) grabber_work;
} BirkinG4InitGameState;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} BirkinG4ThinkGameState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A3C];
        u32 player_flags;
    } s18000;
} BirkinG4CutsceneGameState;
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} BirkinG4ScaBox;
typedef struct {
    u8 pad[0x199B8];
    F5_PTR_CELL(BirkinG4ScaBox) last_bg_hit_box;
} BirkinG4WalkGameState;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;
typedef struct {
    u8 pad0[6];
    u8 phase;
    u8 pad7[0x119];
    Vec3 col_pos;
    u8 pad12C[0x80];
    u32 bg_hit_flags;
    u8 pad1B0[0x30];
    u16 vel_x;
    u8 pad1E2[6];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0x6A];
    s16 target_x;
    s16 target_z;
} BirkinG4WalkWork;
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
    u8 pad0[0x38];
    MATRIX mtx;
    u8 pad58[0x120];
} BirkinG4ClawPart;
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
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0x180];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    s16 timer_b;
    u8 pad1F8[0xE];
    s8 phase_a;
    s8 phase_b;
    u8 pad208[0xC];
    F5_PTR_CELL(u32) anim_flags_ptr;
    u8 pad218[0x1C];
    F5_PTR_CELL(BirkinG4ClawPart) parts;
    u8 pad238[0x37];
    u8 damage_cnt;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x26];
    u16 ai_flags;
    u8 pad2B8[2];
    u8 attack_cooldown;
    u8 pad2BB[0x13];
    u8 charge_cooldown;
} BirkinG4SlashWork;
typedef struct {
    u8 pad0[0x19A3C];
    u32 player_flags;
    u8 pad19A40[0x68];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } player_pos_x;
    u8 pad19AAC[4];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } player_pos_z;
    u8 pad19AB4[0x32];
    s16 player_yaw;
    u8 pad19AE8[0x18A];
    s16 player_life;
    u8 pad19C74[0x40];
    F5_PTR_CELL(BirkinG4ClawPart) player_parts;
    u8 pad19CB8[0x18];
    F5_PTR_CELL(BirkinG4SlashWork) grabber_work;
    u8 pad19CD4[0x1B];
    u8 player_grab_flags;
} BirkinG4SlashGameState;
typedef struct {
    u32 w;
} BirkinG4AnimWord;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A85];
        u8 player_sub_state;
        u8 pad1A86[0x22];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
        u8 pad1AB4[0x1BE];
        s16 player_life;
        u8 pad1C74[0x7B];
        u8 player_grab_flags;
    } s18000;
} BirkinG4ProwlThinkGameState;
typedef struct {
    u8 pad00[4];
    s32 state;
    u8 pad08[0x1E8];
    u16 stance_flags;
    u8 pad1F2[0x9A];
    u32 dist_to_player;
    u8 pad290[0x26];
    u16 ai_flags;
    u8 pad2B8[2];
    u8 attack_cooldown;
    u8 pad2BB[7];
    s8 followup_mode;
    u8 pad2C3[0xB];
    u8 charge_cooldown;
    u8 pad2CF[3];
    u8 prowl_timer;
    u16 jump_timer;
    u8 jump_stage;
    u8 leap_target_idx;
    u8 roar_cooldown;
} BirkinG4ProwlThinkWork;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x1D8];
    s16 vel_x;
    u8 pad1E2[6];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0x10];
    s8 phase_a;
    u8 pad207[0x59];
    s16 target_x;
    s16 target_z;
    u8 pad264[0x28];
    u32 dist_to_player;
    u8 pad290[0x26];
    u16 ai_flags;
    u8 pad2B8[0xA];
    s8 followup_mode;
    u8 pad2C3[0x10];
    u8 prowl_dir;
    u8 pad2D4[2];
    u8 jump_stage;
} BirkinG4ProwlWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x19B8];
        F5_PTR_CELL(u8) last_bg_hit_box;
        u8 pad19BC[0xEC];
        s32 player_pos_x;
        u8 pad1AAC[4];
        s32 player_pos_z;
        u8 pad1AB4[0x32];
        s16 player_yaw;
        u8 pad1AE8[0x18A];
        s16 player_life;
        u8 pad1C74[0x40];
        F5_PTR_CELL(u8) player_parts;
        u8 pad1CB8[0x18];
        F5_PTR_CELL(u8) grabber_work;
        u8 pad1CD4[0x1B];
        u8 player_grab_flags;
    } s18000;
} BirkinG4ChargeGameState;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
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
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0xB8];
    s32 col_pos_x;
    s32 col_pos_y;
    s32 col_pos_z;
    u8 pad12C[0x76];
    u8 floor_no;
    u8 pad1A3[0x3D];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0x10];
    s8 phase_a;
    s8 phase_b;
    u8 pad208[0x2C];
    F5_PTR_CELL(BirkinG4ClawPart) parts;
    u8 pad238[0x26];
    s16 floor_y;
    u8 pad260[0xF];
    u8 damage_cnt;
    u8 pad270[0x44];
    s16 turn_target_yaw;
    u16 ai_flags;
    u8 pad2B8[3];
    u8 wall_kick_flag;
    u8 pad2BC[4];
    u16 jump_gravity;
    u8 pad2C2[0x12];
    s16 jump_timer;
} BirkinG4LeapPounceWork;
typedef struct {
    u8 pad0[0x199B8];
    F5_PTR_CELL(void) last_bg_hit_box;
    u8 pad199BC[0xEC];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } player_pos_x;
    u8 pad19AAC[4];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } player_pos_z;
    u8 pad19AB4[0x32];
    s16 player_yaw;
    u8 pad19AE8[0x1CC];
    F5_PTR_CELL(BirkinG4ClawPart) player_parts;
    u8 pad19CB8[0x18];
    F5_PTR_CELL(BirkinG4LeapPounceWork) grabber_work;
    u8 pad19CD4[0x1B];
    u8 player_grab_flags;
} BirkinG4LeapPounceGameState;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0x140];
} BirkinG4WallKickPart;
typedef struct BirkinG4WallKickWork BirkinG4WallKickWork;
struct BirkinG4WallKickWork {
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
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0x13A];
    s8 floor_no;
    u8 pad1A3[0x3D];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[0x1A];
    s8 phase_a;
    s8 phase_b;
    u8 pad208[0x2C];
    F5_PTR_CELL(BirkinG4WallKickPart) parts;
    u8 pad238[0x26];
    s16 floor_y;
    u8 pad260[0xF];
    u8 damage_cnt;
    u8 pad270[0x44];
    s16 turn_target_yaw;
    u16 ai_flags;
    u8 pad2B8[3];
    u8 wall_kick_flag;
    u8 pad2BC[4];
    u16 jump_gravity;
};
typedef struct {
    u8 pad0[0x19AA8];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } player_pos_x;
    u8 pad19AAC[4];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } player_pos_z;
    u8 pad19AB4[0x32];
    s16 player_yaw;
    u8 pad19AE8[0x1CC];
    F5_PTR_CELL(BirkinG4WallKickPart) player_parts;
    u8 pad19CB8[0x18];
    F5_PTR_CELL(BirkinG4WallKickWork) grabber_work;
    u8 pad19CD4[0x1B];
    u8 player_grab_flags;
} BirkinG4WallKickGameState;
typedef struct {
    u8 pad00[4];
    u32 state;
    u8 pad08[0x1EA];
    s16 life;
    u8 pad1F4[0x7B];
    u8 damage_cnt;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x2A];
    u8 attack_cooldown;
} BirkinG4RetreatWork;
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_pos_x;
    s32 pad;
    s32 player_pos_z;
} BirkinG4RetreatGameState;
typedef struct {
    u8 pad[0x19C72];
    s16 player_life;
} BirkinG4HowlGameState;
typedef struct {
    s16 x;
    s16 z;
} BirkinG4EvadeNode;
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
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } pos_z;
    u8 pad34[0xEC];
    s32 col_pos_x;
    s32 col_pos_y;
    s32 col_pos_z;
    u8 pad12C[0x76];
    s8 floor_no;
    u8 pad1A3[0x3D];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    s16 timer_b;
    u8 pad1F8[0xF];
    s8 phase_b;
    u8 pad208[0x56];
    s16 floor_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[0x52];
    u16 ai_flags;
    u8 pad2B8[2];
    u8 attack_cooldown;
    u8 pad2BB[5];
    u16 jump_gravity;
    u8 followup_mode;
    u8 pad2C3[0xC];
    u8 special_cooldown;
} BirkinG4EvadeHopWork;
typedef struct {
    u8 pad0[0x19AA8];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } player_pos_x;
    u8 pad19AAC[4];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } player_pos_z;
} BirkinG4EvadeHopGameState;
typedef struct {
    u8 pad00[4];
    union {
        u32 w;
        u8 b[4];
    } state;
    u8 pad08[0x1E0];
    u32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0x10];
    u8 phase_a;
    u8 pad207[0xAF];
    u16 ai_flags;
    u8 pad2B8[8];
    s16 jump_gravity;
    u8 followup_mode;
} BirkinG4CrouchLeapWork;
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_pos_x;
    s32 pad;
    s32 player_pos_z;
} BirkinG4CrouchLeapGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} BirkinG4Vec3s;
typedef struct {
    u8 pad00[4];
    union {
        u32 word;
        struct {
            u8 main;
            u8 sub;
            u8 phase;
            u8 step;
        } b;
    } state;
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0x180];
    u32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0x10];
    s8 phase_a;
    s8 phase_b;
    u8 pad208[0xC];
    F5_PTR_CELL(u32) anim_flags_ptr;
    u8 pad218[0x1C];
    F5_PTR_CELL(u8) parts;
    u8 pad238[0x37];
    u8 damage_cnt;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x26];
    u16 ai_flags;
    u8 pad2B8[2];
    s8 attack_cooldown;
    u8 pad2BB[7];
    s8 followup_mode;
    u8 pad2C3[0xB];
    s8 charge_cooldown;
    u8 pad2CF[7];
    u8 jump_stage;
} BirkinG4BiteLungeWork;
typedef struct {
    u8 pad0[0x19AA8];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } player_pos_x;
    s32 player_pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } player_pos_z;
    u8 pad19AB4[0x32];
    s16 player_yaw;
    u8 pad19AE8[0x1CC];
    F5_PTR_CELL(u8) player_parts;
    u8 pad19CB8[0x18];
    F5_PTR_CELL(BirkinG4BiteLungeWork) grabber_work;
    u8 pad19CD4[0x1B];
    u8 player_grab_flags;
} BirkinG4BiteLungeGameState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A3C];
        u32 player_flags;
        u8 pad1A40[0x1A80 - 0x1A40];
        u32 player_actor_hdr;
        u8 pad1A84[0x1AA8 - 0x1A84];
        s32 player_pos_x;
        u8 pad1AAC[4];
        s32 player_pos_z;
        u8 pad1AB4[0x1C72 - 0x1AB4];
        s16 player_life;
        u8 pad1C74[2];
        s16 player_timer;
        u8 pad1C78[8];
        u16 player_anim_a;
        u8 pad1C82[2];
        u16 player_anim_b;
        u8 pad1C86[0x1CA4 - 0x1C86];
        s32 player_grapple_anim_a;
        s32 player_grapple_anim_b;
        u8 pad1CAC[0x1CD0 - 0x1CAC];
        F5_PTR_CELL(void) grabber_work;
        u8 pad1CD4[0x1CEF - 0x1CD4];
        u8 player_grab_flags;
    } s18000;
} BirkinG4MaulGameState;
typedef struct {
    s16 x;
    s16 z;
} BirkinG4CrateNode;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
    } s18000;
} BirkinG4CrateJumpGameState;
typedef struct {
    u8 pad00[0x66];
    s16 yaw;
    u8 pad68[0x1CC];
    F5_PTR_CELL(u8) parts;
} BirkinG4RocketFxWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 player_pos_x_lo;
        u8 pad1AAC[6];
        s16 player_pos_z_lo;
    } s18000;
} BirkinG4BloodGameState;
typedef struct {
    u8 pad00[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x234 - 0x34];
    F5_PTR_CELL(u8) parts;
    u8 pad238[0x26E - 0x238];
    u8 hit_zone;
    u8 pad26F[0x2BC - 0x26F];
    u8 blood_spray_state;
    s8 blood_spray_timer;
    u16 blood_spray_yaw;
} BirkinG4BloodWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 player_pos_x_lo;
        u8 pad1AAC[6];
        s16 player_pos_z_lo;
    } s18000;
} BirkinG4DamageGameState;
typedef struct {
    s32 m[8];
} BirkinG4RawMtx32;
typedef struct {
    u8 pad0[0x4E];
    u16 world_x_lo;
    u8 pad50[2];
    u16 world_y_lo;
    u8 pad54[2];
    u16 world_z_lo;
    u8 pad58[0x120];
} BirkinG4BeastDmgPart;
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
    u8 pad08[0x22];
    s16 pos_x_lo;
    s32 pos_y;
    u8 pad30[2];
    s16 pos_z_lo;
    u8 pad34[0x1AC];
    u16 vel_x;
    u8 pad1E2[0x52];
    F5_PTR_CELL(BirkinG4BeastDmgPart) parts;
    u8 pad238[0x36];
    u8 hit_zone;
    u8 pad26F[0x29];
    u32 saved_routine;
    u8 pad29C[0x1A];
    u16 ai_flags;
    u8 flinch_decay_timer;
    u8 flinch_meter;
    u8 pad2BA[2];
    s8 heavy_hit_flag;
    u8 pad2BD[5];
    s8 followup_mode;
    u8 pad2C3[0xC];
    u8 special_cooldown;
    u8 pad2D0[4];
    u16 jump_timer;
} BirkinG4BeastDmgWork;

extern s32 g_player_pos;
extern s32 g_actor_ptr_list;
typedef void (*k_birkin_g4_main_state_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_birkin_g4_main_state_tbl_PcFn) k_birkin_g4_main_state_tbl[];
extern s32 k_birkin_g4_dmg_table_base;
extern F5_PTR_CELL(void) g_wpn_em_dmg_table_ptrs[];
extern BirkinG4EyeUvState g_birkin_g4_eye_uv_states[3];
extern s16 g_birkin_g4_init_morph_param;
typedef void (*BirkinG4VoidFn)(void);
extern F5_FPTR_CELL(BirkinG4VoidFn) k_birkin_g4_ai_form_tbl[];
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
extern F5_FPTR_CELL(BirkinG4VoidFn) k_birkin_g4_damage_form_tbl[];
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
extern void morph_anim_eval_bones_only(void *, BirkinG4InitPart *);
extern void birkin_g4_player_hit_dispatch(void *);
extern void birkin_g4_player_dead_dispatch(void *);
extern s32 birkin_g4_init_morph(void *, s32);
extern void birkin_g4_get_right_claw_mtx(BirkinG4SlashWork *, MATRIX *);
extern void birkin_g4_get_left_claw_mtx(BirkinG4SlashWork *, MATRIX *);
extern s32 sca_get_box_edge_dir(void *, void *);
extern s16 birkin_g4_calc_wall_kick_yaw(BirkinG4LeapPounceWork *, s32);
extern u32 birkin_g4_calc_leap_target(BirkinG4LeapPounceWork *, SVECTOR *, s16, u16);
extern void actor_turn_toward_yaw(BirkinG4WallKickWork *, s16, s32);
extern u32 gte_sqrt_u32(s32);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void birkin_g4_death_collapse(void *, s32, s32);
void birkin_g4_stain_claw_blood(void *actor, s32 claw_side);
void birkin_g4_update_blood_spray(BirkinG4BloodWork *actor);

typedef struct {
    u8 reserved_a[4];
    s16 radius_x;
    s16 radius_z;
    u8 reserved_b[6];
    u8 mode_flag;
} BirkinShadowSlot;

typedef struct {
    u8 reserved_a[0xC];
    union {
        s16 s;
        u16 u;
    } weight;
} BirkinMorphCtrl;

typedef struct {
    u32 flags;
    u8 reserved_a[0x34];
    u8 world_mtx[0x14];
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } world_x;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } world_y;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } world_z;
    u8 reserved_b[0xC8];
    F5_PTR_CELL(BirkinMorphCtrl) morph_ctrl;
    u8 reserved_c[0xC];
    s32 stain_timer;
    s32 stain_color;
    u8 reserved_d[0x40];
} BirkinPartWork;

typedef struct {
    u16 min_x;
    u16 min_z;
    u16 width_x;
    u16 width_z;
} BirkinScaHit;

typedef struct {
    u32 flags;
    union {
        s32 s;
        u32 u;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 sub_step;
        } state;
    } routine;
    u8 actor_id;
    u8 reserved_a[4];
    u8 col_slot_mask;
    u8 reserved_b[0x1A];
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_x;
    s32 pos_y;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_z;
    u8 reserved_c[0x32];
    union {
        s16 s;
        u16 u;
    } yaw;
    u8 reserved_d[0xB8];
    s32 col_pos_x;
    s32 col_pos_y;
    s32 col_pos_z;
    u16 col_half_w;
    u16 col_half_d;
    u8 reserved_e[4];
    s16 col_ofs_y;
    u16 col_size_x;
    u16 col_size_z;
    s16 col_size_y;
    u8 reserved_f[4];
    s32 tail_col_x;
    u8 reserved_g[4];
    s32 tail_col_z;
    u8 reserved_h[8];
    s16 sec_col_ofs_y;
    u8 reserved_i[4];
    s16 sec_col_size_y;
    u8 reserved_j[0x46];
    u8 floor_no;
    u8 reserved_k;
    s32 anim_bank_a;
    u8 reserved_l[2];
    u16 form_flags;
    u32 bg_hit_flags;
    u8 reserved_m[0x30];
    union {
        s16 s;
        u16 u;
    } vel_x;
    union {
        s16 s;
        u16 u;
    } vel_y;
    s16 vel_z;
    u8 reserved_n[2];
    union {
        s32 word;
        struct {
            u8 motion;
            u8 frame;
            u8 flags;
            u8 step;
        } parts;
    } anim;
    u8 reserved_o[6];
    s16 life;
    union {
        s16 s;
        u16 u;
    } timer_a;
    union {
        s16 s;
        u16 u;
    } timer_b;
    u8 reserved_p[8];
    u16 grapple_x;
    u8 reserved_q[2];
    u16 grapple_z;
    union {
        s8 s;
        u8 u;
    } phase_a;
    union {
        s8 s;
        u8 u;
    } phase_b;
    F5_PTR_CELL(BirkinShadowSlot) shadow_slot;
    u8 reserved_r[0xC];
    s32 anim_bank_b;
    u8 reserved_s[8];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 reserved_t[8];
    F5_PTR_CELL(BirkinPartWork) parts;
    u8 reserved_u[0x24];
    u8 hit_flags;
    u8 reserved_v;
    s16 floor_y;
    union {
        s16 s;
        u16 u;
    } target_x;
    union {
        s16 s;
        u16 u;
    } target_z;
    u8 reserved_w[0xA];
    u8 hit_zone;
    u8 damage_cnt;
    u16 event_flags;
    u8 reserved_x[0x1A];
    u32 dist_to_player;
    u8 reserved_y[8];
    s32 saved_routine;
    u8 reserved_z[0x1A];
    u16 ai_flags;
    union {
        s8 s;
        u8 u;
    } flinch_decay_timer;
    u8 flinch_meter;
    union {
        s8 s;
        u8 u;
    } attack_cooldown;
    u8 reserved_aa;
    s8 heavy_hit_flag;
    u8 reserved_ab[3];
    union {
        s16 s;
        u16 u;
    } jump_gravity;
    s8 followup_mode;
    u8 jaw_pulse_idx;
    s8 jaw_state;
    s8 blood_spray_state;
    u8 reserved_ac[8];
    union {
        s8 s;
        u8 u;
    } charge_cooldown;
    u8 special_cooldown;
    u8 reserved_ad[4];
    s16 jump_timer;
    u8 reserved_ae;
    s8 jump_stage;
    union {
        s8 s;
        u8 u;
    } roar_cooldown;
} BirkinG4Work;

void birkin_g4_biped_flinch(BirkinG4Work *actor, s32 anim_a, s32 anim_b);

typedef void (*BirkinG4MoveThinkFn)(void *);
typedef void (*BirkinG4MoveExecFn)(void *, s32, s32);

extern u8 g_game_state[];
extern u32 g_player_state_word;
extern F5_FPTR_CELL(BirkinG4MoveThinkFn) k_birkin_g4_move_think_tbl[];
extern F5_FPTR_CELL(BirkinG4MoveExecFn) k_birkin_g4_move_exec_tbl[];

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
    if ((blk_path_find_zone_at_pos(actor->pos_x.half.lo, actor->pos_z.half.lo) & BYTE_MASK) == INVALID_IDX_U8) {
        actor->target_x.u = ((BirkinG4MainGameState *)g_game_state)->s18000.player_pos_x_lo;
        actor->target_z.u = ((BirkinG4MainGameState *)g_game_state)->s18000.player_pos_z_lo;
    }
    if (!(((BirkinG4MainGameState *)g_game_state)->s18000.sys_flags_b & G4_SYS_FLG_FREEZE)) {
        if (actor->damage_cnt & BIT_MASK_7) {
            actor->damage_cnt -= 1;
        }
        if (actor->ai_flags & G4_AI_FLG_FLINCH_ACTIVE) {
            if (--actor->flinch_decay_timer.u == INVALID_IDX_U8) {
                if (actor->flinch_meter != 0) {
                    actor->flinch_meter -= 1;
                }
                actor->flinch_decay_timer.u = G4_COOLDOWN_SHORT;
                if (actor->flinch_meter == 0) {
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
        if (actor->special_cooldown != 0) {
            actor->special_cooldown -= 1;
        }
        if (actor->roar_cooldown.u != 0) {
            actor->roar_cooldown.u -= 1;
        }
        if (actor->form_flags & 1) {
            BirkinShadowSlot *p = F5_PTR_GET(actor->shadow_slot, BirkinShadowSlot);
            p->radius_x = (actor->pos_y * G4_SHADOW_RAD_X_SCALE) / G4_SHADOW_RAD_DIV + G4_SHADOW_RAD_X_BASE;
            p->radius_z = (actor->pos_y * G4_SHADOW_RAD_Z_SCALE) / G4_SHADOW_RAD_DIV + G4_SHADOW_RAD_Z_BASE;
        }
        birkin_g4_update_jump_nodes(actor);
        F5_FPTR_GET(k_birkin_g4_main_state_tbl[actor->routine.state.main], k_birkin_g4_main_state_tbl_PcFn)(actor, actor->anim_bank_a, actor->anim_bank_b);
        birkin_g4_update_blood_spray((BirkinG4BloodWork *)actor);
        birkin_g4_jaw_dispatch(actor, &F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST]);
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
            BirkinPartWork *q = &F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_HEAD_AIM];
            actor->tail_col_x = q->world_x.full;
            actor->tail_col_z = q->world_z.full;
            actor->col_slot_mask = INVALID_IDX_U8;
        }
        col_actor_vs_actor(F5_PTR(void, g_actor_ptr_list), actor);
        if (actor->ai_flags & G4_AI_FLG_WIDE_BG_COL) {
            col_check_actor_bg(actor, G4_BG_COL_WIDE);
        } else {
            col_check_actor_bg(actor, FX_QUARTER);
        }
        actor->ai_flags &= G4_AI_FLG_WIDE_BG_CLR;
        if (!(actor->ai_flags & G4_AI_FLG_COL_LOCK)) {
            if (actor->col_size_x < G4_COL_SIZE_MAX_U) {
                actor->col_size_x += G4_COL_SIZE_GROW_STEP;
                actor->col_size_z += G4_COL_SIZE_GROW_STEP;
                actor->col_half_w += G4_COL_SIZE_GROW_STEP;
                actor->col_half_d += G4_COL_SIZE_GROW_STEP;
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

void birkin_g4_init(BirkinG4InitWork *actor, s32 anim_a, s32 anim_b) {
    s32 pad[2];
    BirkinG4InitPart *part;
    s32 i;

    actor->state.word = RE2_RTN_MOVE_0;
    actor->col_param_c = 0;
    actor->col_param_b = 0;
    actor->col_param_a = 0;
    actor->damage_cnt = 0;
    actor->life = G4_LIFE_NORMAL;
    if (((BirkinG4InitGameState *)g_game_state)->player_flags & G4_PL_FLG_EASY_MODE) {
        actor->life = G4_LIFE_EASY;
    }
    actor->hit_cnt_high = G4_HIT_CNT_INIT;
    actor->hit_cnt_mid = G4_HIT_CNT_INIT;
    actor->hit_cnt_low = G4_HIT_CNT_INIT;
    actor->aim_part_idx = G4_PART_HEAD_AIM;
    actor->hit_flags = 0;
    part = &F5_PTR_GET(actor->parts, BirkinG4InitPart)[G4_PART_HEAD_AIM];
    part->ik_limit_a = G4_IK_LIMIT_A;
    part->ik_limit_b = G4_IK_LIMIT_B;
    part->ik_limit_c = G4_IK_LIMIT_C;
    part->ik_limit_d = G4_IK_LIMIT_D;
    part->ik_ofs_x = 0;
    part->ik_ofs_y = 0;
    actor->hitbox_count = 2;
    actor->col_ofs_x = G4_COL_OFS_X_INIT;
    actor->flinch_decay_timer = 0;
    actor->flinch_meter = 0;
    actor->attack_cooldown = 0;
    actor->ai_flags = 0;
    actor->jaw_state = 0;
    actor->blood_spray_state = 0;
    actor->pounce_param = 0;
    actor->followup_mode = 0;
    actor->jaw_pulse_idx = 0;
    actor->charge_cooldown = 0;
    actor->special_cooldown = 0;
    actor->jump_timer = 0;
    actor->jump_stage = 0;
    actor->prowl_dir = 0;
    actor->roar_cooldown = 0;
    actor->col_ofs_y = -G4_COL_Y_BIPED;
    actor->col_ofs_z = 0;
    actor->col_size_x = G4_COL_SIZE_INIT;
    actor->col_size_y = G4_COL_Y_BIPED;
    actor->col_size_z = G4_COL_SIZE_INIT;
    actor->col_half_w = G4_COL_SIZE_INIT;
    actor->col_half_d = G4_COL_SIZE_INIT;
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
    actor->anim_state = 0;
    actor->flags |= G4_FLG_INIT_BITS;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5);
    shadow_alloc_slot(&actor->shadow_slot, 0, G4_SHADOW_INIT_SIZE, 0, F5_PTR_GET(actor->parts, BirkinG4InitPart)->world_pos);
    F5_PTR_SET(((BirkinG4InitGameState *)g_game_state)->pl_hit_cb_tbl[actor->enemy_id - G4_ENEMY_ID_BASE], void, &birkin_g4_player_hit_dispatch);
    F5_PTR_SET(((BirkinG4InitGameState *)g_game_state)->pl_dead_cb_tbl[actor->enemy_id - G4_ENEMY_ID_BASE], void, &birkin_g4_player_dead_dispatch);
    actor->flags = (actor->flags | 4) & ~G4_FLG_BEAST_MODE;
    ((BirkinG4InitGameState *)g_game_state)->morph_pool_ptr = birkin_g4_init_morph(actor, ((BirkinG4InitGameState *)g_game_state)->morph_pool_ptr);
    F5_PTR_SET(actor->morph_cb, void, &birkin_g4_morph_callback);
    F5_PTR_SET(((BirkinG4InitGameState *)g_game_state)->grabber_work, BirkinG4InitWork, actor);
    ((BirkinG4InitGameState *)g_game_state)->player_grapple_anim_a = actor->grapple_anim_a;
    ((BirkinG4InitGameState *)g_game_state)->player_grapple_anim_b = actor->grapple_anim_b;
    part = F5_PTR_GET(actor->parts, BirkinG4InitPart);
    for (i = G4_PART_COUNT; i != 0; part++, i--) {
        F5_PTR_GET(part->morph_ctrl, BirkinG4InitMorphCtrl)->weight_a = FX_ONE;
        morph_anim_eval_part_and_bones(actor, part);
    }
    morph_anim_eval_bones_only(actor, F5_PTR_GET(actor->parts, BirkinG4InitPart));
    actor->state.b.sub = 1;
    F5_PTR_GET(actor->parts, BirkinG4InitPart)[G4_PART_HEAD_AIM].flags &= ~G4_FORM_FLG_HIDDEN;
    actor->form_flags = 0;
    part = &F5_PTR_GET(actor->parts, BirkinG4InitPart)[G4_PART_JAW_CHEST];
    F5_PTR_GET(part->morph_ctrl, BirkinG4InitMorphCtrl)->weight_b = 0;
    F5_PTR_GET(part->morph_ctrl, BirkinG4InitMorphCtrl)->weight_c = 0;
    g_birkin_g4_init_morph_param = G4_INIT_MORPH_PARAM;
    F5_PTR_GET(part->morph_ctrl, BirkinG4InitMorphCtrl)->weight_d = 0;
    F5_PTR_GET(part->morph_ctrl, BirkinG4InitMorphCtrl)->weight_e = 0;
    morph_anim_eval_part_and_bones(actor, part);
    actor->state.b.sub = G4_SUB_INTRO_DROP;
    actor->ai_flags |= G4_AI_FLG_COL_LOCK;
    F5_PTR_SET(g_wpn_em_dmg_table_ptrs[(s32)actor->enemy_id - G4_ENEMY_ID_BASE], void, &k_birkin_g4_dmg_table_base);
    F5_PTR_GET(actor->shadow_slot, BirkinG4InitShadowSlot)->mode_flag = 0;
    actor->form_flags |= G4_FORM_FLG_HIDDEN;
}

void birkin_g4_ai_dispatch(void *actor, s32 anim_a, s32 anim_b) {
    BirkinG4Work *work = actor;
    F5_FPTR_GET(k_birkin_g4_ai_form_tbl[work->form_flags & BIT_MASK_6], BirkinG4VoidFn)();
    if ((work->ai_flags & G4_AI_FLG_DEAD_CHECK_MASK) == G4_AI_FLG_DEAD_PENDING) {
        work->routine.s = RE2_RTN_DEAD_0;
    }
}

void birkin_g4_biped_dispatch(void *actor, s32 anim_a, s32 anim_b) {
    BirkinG4Work *work = actor;
    F5_FPTR_GET(k_birkin_g4_move_think_tbl[work->routine.state.sub], BirkinG4MoveThinkFn)(actor);
    F5_FPTR_GET(k_birkin_g4_move_exec_tbl[work->routine.state.sub], BirkinG4MoveExecFn)(actor, anim_a, anim_b);
}

void birkin_g4_beast_dispatch(void *actor, s32 anim_a, s32 anim_b) {
    BirkinG4Work *work = actor;
    F5_FPTR_GET(k_birkin_g4_move_think_tbl[work->routine.state.sub], BirkinG4MoveThinkFn)(actor);
    F5_FPTR_GET(k_birkin_g4_move_exec_tbl[work->routine.state.sub], BirkinG4MoveExecFn)(actor, anim_a, anim_b);
}

void birkin_g4_transform_think(void *actor) {
    actor_calc_turn_step_xz(actor, ((BirkinG4ThinkGameState *)g_game_state)->player_pos_x, ((BirkinG4ThinkGameState *)g_game_state)->player_pos_z, ANGLE_90);
    actor_calc_turn_step_xz(actor, ((BirkinG4ThinkGameState *)g_game_state)->player_pos_x, ((BirkinG4ThinkGameState *)g_game_state)->player_pos_z, G4_HIT_RAD_BONUS);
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
        actor->hit_flags |= 2;
        actor->damage_cnt |= S8_SIGN_BIT;
        if (((BirkinG4CutsceneGameState *)g_game_state)->s18000.player_flags & G4_PL_FLG_EASY_MODE) {
            actor->life = G4_LIFE_BEAST_EASY;
        }
        actor->event_flags |= 2;
        break;
    case G4_XFORM_KNEEL:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G4_XFORM_PULSE_INIT:
        actor->timer_a.s = G4_XFORM_PULSE_TICKS;
        actor->routine.state.step = G4_XFORM_PULSE_LOOP;
        actor->timer_b.u = FX_ONE;
        /* fallthrough */
    case G4_XFORM_PULSE_LOOP:
        part = &F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST];
        F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.u = actor->timer_b.u + k_birkin_g4_jaw_pulse_curve[actor->jaw_pulse_idx] * 3;
        if (actor->timer_a.s < G4_XFORM_BLOOD_TICK_A) {
            F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.u += (actor_rand_u8() & BIT_MASK_6) * (1 - ((actor->timer_a.u & 1) * 2));
            if (!(actor->timer_a.u & 1)) {
                {
                    BirkinPartWork *p1 = F5_PTR_GET(actor->parts, BirkinPartWork);
                    esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_SMALL), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p1[11].world_mtx, NULL);
                }
                {
                    BirkinPartWork *p2 = F5_PTR_GET(actor->parts, BirkinPartWork);
                    part = &p2[15];
                    esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_SMALL), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p2[15].world_mtx, NULL);
                }
            }
        }
        if (actor->timer_a.s < G4_XFORM_BLOOD_TICK_B) {
            if (!(actor->timer_a.u & 1)) {
                {
                    BirkinPartWork *p1 = F5_PTR_GET(actor->parts, BirkinPartWork);
                    esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p1[11].world_mtx, NULL);
                }
                {
                    BirkinPartWork *p2 = F5_PTR_GET(actor->parts, BirkinPartWork);
                    part = &p2[15];
                    esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p2[15].world_mtx, NULL);
                }
            }
            if (actor->timer_a.s < G4_XFORM_BLOOD_TICK_B) {
                F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.u += (actor_rand_u8() & BIT_MASK_6) * (1 - ((actor->timer_a.u & 1) * 2));
                part = &F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_HEAD_AIM];
                actor->jaw_pulse_idx = (actor->jaw_pulse_idx + 1) & BIT_MASK_6;
                F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.s = actor->timer_b.u + k_birkin_g4_jaw_pulse_curve[actor->jaw_pulse_idx] * 3;
                morph_anim_eval_part_and_bones(actor, part);
                actor->timer_b.u -= G4_XFORM_WEIGHT_STEP_A;
            }
        }
        if (--actor->timer_a.s == -1) {
            actor->routine.state.step = G4_XFORM_MORPH_INIT;
        }
        actor->jaw_pulse_idx = (actor->jaw_pulse_idx + 1) & BIT_MASK_6;
        morph_anim_eval_part_and_bones(actor, &F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST]);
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
            BirkinShadowSlot *q = F5_PTR_GET(actor->shadow_slot, BirkinShadowSlot);
            q->radius_x += G4_XFORM_SHADOW_X_STEP;
            if (q->radius_x > G4_SHADOW_RAD_X_BASE) {
                q->radius_x = G4_SHADOW_RAD_X_BASE;
            }
            q->radius_z -= G4_XFORM_SHADOW_Z_STEP;
            if (q->radius_z < G4_SHADOW_RAD_Z_BASE) {
                q->radius_z = G4_SHADOW_RAD_Z_BASE;
            }
        }
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5);
        {
            BirkinPartWork *parts = F5_PTR_GET(actor->parts, BirkinPartWork);
            for (i = 0; i < G4_PART_COUNT; i++) {
                if (i == G4_PART_JAW_CHEST) continue;
                do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { if (i == G4_PART_HEAD_AIM) goto skip_part; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                F5_PTR_GET(parts[i].morph_ctrl, BirkinMorphCtrl)->weight.s -= G4_XFORM_WEIGHT_STEP_B;
                if (F5_PTR_GET(parts[i].morph_ctrl, BirkinMorphCtrl)->weight.s < 0) {
                    F5_PTR_GET(parts[i].morph_ctrl, BirkinMorphCtrl)->weight.s = 0;
                }
                morph_anim_eval_part_and_bones(actor, &parts[i]);
            skip_part:;
            }
        }
        if (actor->anim.parts.frame != 0 && !(actor->form_flags & 1)) {
            part = &F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST];
            F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.s -= actor->timer_b.u;
            F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.s += (actor_rand_u8() & BYTE_MASK) * (1 - ((actor->timer_a.u & 1) * 2));
            if (F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.s < 0) {
                F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.s = 0;
                actor->jaw_state = 4;
                actor->blood_spray_state = 0;
                actor->form_flags |= 1;
            }
            part = &F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_HEAD_AIM];
            F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.s -= actor->timer_b.u;
            do { do { do { do { do { if (F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.s < 0) {
                F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.s = 0;
            } } while (0); } while (0); } while (0); } while (0); } while (0);
            morph_anim_eval_part_and_bones(actor, part);
        }
        part = &F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST];
        actor->timer_b.u += 2;
        delta = (actor_rand_u8() & BIT_MASK_6) * (1 - ((actor->timer_a.u & 1) * 2));
        F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.s += delta;
        morph_anim_eval_part_and_bones(actor, part);
        part = &F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_HEAD_AIM];
        F5_PTR_GET(part->morph_ctrl, BirkinMorphCtrl)->weight.s += delta;
        morph_anim_eval_part_and_bones(actor, part);
        actor->timer_a.s++;
        if (actor->anim.parts.frame == G4_XFORM_JAW_FRAME_A) {
            actor->jaw_state = 3;
            actor->blood_spray_state = 0;
        }
        if (actor->anim.parts.frame == G4_XFORM_JAW_FRAME_B) {
            actor->jaw_state = 4;
            actor->blood_spray_state = 0;
            actor->flags |= G4_FLG_BEAST_MODE;
        }
        if ((actor->anim.parts.frame & 1) && actor->anim.parts.frame < G4_XFORM_SPRAY_END_FRAME) {
            {
                BirkinPartWork *p1 = F5_PTR_GET(actor->parts, BirkinPartWork);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p1[11].world_mtx, NULL);
            }
            {
                BirkinPartWork *p2 = F5_PTR_GET(actor->parts, BirkinPartWork);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_MED), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p2[15].world_mtx, NULL);
            }
            {
                BirkinPartWork *p3 = F5_PTR_GET(actor->parts, BirkinPartWork);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE), (actor_rand_u8() & BYTE_MASK) * G4_ESP_YAW_RAND_SCALE, p3[16].world_mtx, NULL);
            }
        }
        break;
    case G4_XFORM_ROAR_INIT:
        actor->anim.word = G4_ANIM_XFORM_ROAR;
        actor->routine.state.step = G4_XFORM_ROAR_PLAY;
        actor->form_flags = 1;
        F5_PTR_SET(g_wpn_em_dmg_table_ptrs[actor->actor_id - G4_ENEMY_ID_BASE], void, &k_birkin_g4_dmg_table_transformed);
        actor->flags &= G4_FLG_XFORM_DONE_CLR;
        F5_PTR_GET(F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_HEAD_AIM].morph_ctrl, BirkinMorphCtrl)->weight.s = 0;
        F5_PTR_GET(F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST].morph_ctrl, BirkinMorphCtrl)->weight.s = 0;
        /* fallthrough */
    case G4_XFORM_ROAR_PLAY:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_EIGHTH) != 0) {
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
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5) != 0) {
            sndmgr_queue_actor_sfx(G4_SFX_PROWL_STEP, actor);
        }
        if (actor->event_flags & G4_EVENT_FLG_XFORM_DONE) {
            actor->routine.u = G4_RTN_BEAST_PROWL;
            actor->jaw_state = 5;
            actor->attack_cooldown.s = G4_COOLDOWN_LONG;
            actor->roar_cooldown.s = G4_COOLDOWN_LONG;
            actor->blood_spray_state = 0;
            actor->charge_cooldown.s = 0;
            actor->vel_x.s = 0;
            actor->vel_y.s = 0;
            actor->vel_z = 0;
            actor->hit_flags &= ~2;
            actor->damage_cnt &= BIT_MASK_7;
            actor->ai_flags &= G4_AI_FLG_COL_LOCK_CLR;
            actor->col_size_x -= G4_COL_SHRINK_XFORM;
            actor->col_size_z -= G4_COL_SHRINK_XFORM;
            actor->col_half_w -= G4_COL_SHRINK_XFORM;
            actor->col_half_d -= G4_COL_SHRINK_XFORM;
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
    actor_calc_turn_step_xz(actor, ((BirkinG4ThinkGameState *)g_game_state)->player_pos_x, ((BirkinG4ThinkGameState *)g_game_state)->player_pos_z, G4_ANGLE_WIDE_FOV);
    slash_turn = actor_calc_turn_step_xz(actor, ((BirkinG4ThinkGameState *)g_game_state)->player_pos_x, ((BirkinG4ThinkGameState *)g_game_state)->player_pos_z, ANGLE_45);
    retreat_turn = actor_calc_turn_step_xz(actor, ((BirkinG4ThinkGameState *)g_game_state)->player_pos_x, ((BirkinG4ThinkGameState *)g_game_state)->player_pos_z, ANGLE_90);
    if ((slash_turn == 0) && (dist < G4_DIST_BIPED_SLASH_U) && (work->attack_cooldown.u == 0)) {
        work->routine.s = RE2_RTN_MOVE_2;
    }
    if ((retreat_turn == 0) && (dist < G4_DIST_BIPED_RETREAT_U)) {
        work->routine.s = G4_RTN_BIPED_RETREAT;
    }
    if (work->life < G4_LIFE_XFORM_THRESH) {
        work->routine.s = RE2_RTN_MOVE_0;
        work->damage_cnt |= S8_SIGN_BIT;
    }
}

void birkin_g4_biped_walk(BirkinG4WalkWork *actor, s32 anim_a, s32 anim_b) {
    Vec3 pos;
    BirkinG4ScaBox *r;

    switch (actor->phase) {
    case G4_WALK_INIT:
        actor->anim_state = G4_ANIM_BIPED_WALK;
        actor->phase = G4_WALK_LOOP;
        actor->timer_a = 0;
        g_birkin_g4_avoid_obstacle_timer = 0;
        sndmgr_queue_actor_sfx(0, actor);
    case G4_WALK_LOOP:
        if (g_birkin_g4_avoid_obstacle_timer != 0) {
            g_birkin_g4_avoid_obstacle_timer--;
            actor_turn_toward_xz(actor, g_birkin_g4_avoid_obstacle_x, g_birkin_g4_avoid_obstacle_z, -G4_TURN_SLOW);
        } else {
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, G4_TURN_SLOW);
            if (actor_calc_turn_step_xz(actor, actor->target_x, actor->target_z, G4_ANGLE_MED_FOV) != 0) {
                actor_turn_toward_xz(actor, actor->target_x, actor->target_z, G4_TURN_MED);
            }
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        actor->vel_x += G4_COL_SIZE_GROW_STEP;
        if (actor->bg_hit_flags & 1) {
            if (++actor->timer_a >= G4_CHARGE_STUCK_TICKS) {
                pos.x = actor->col_pos.x;
                pos.y = actor->col_pos.y;
                pos.z = actor->col_pos.z;
                sca_check_actor_collision(&pos, G4_OBSTACLE_CHECK_RAD, 1, G4_BG_COL_OBSTACLE);
                r = F5_PTR_GET(((BirkinG4WalkGameState *)g_game_state)->last_bg_hit_box, BirkinG4ScaBox);
                if (r != NULL) {
                    g_birkin_g4_avoid_obstacle_timer = 8;
                    g_birkin_g4_avoid_obstacle_x = r->x + (r->w >> 1);
                    g_birkin_g4_avoid_obstacle_z = r->y + (r->h >> 1);
                }
            }
        } else {
            actor->timer_a = 0;
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_11_25);
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void birkin_g4_biped_slash_think_noop(void) {
}

void birkin_g4_biped_claw_slash(BirkinG4SlashWork *actor, s32 anim_a, s32 anim_b) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;
    BirkinG4ClawPart *p;

    switch (actor->state.b.b2) {
    case G4_SLASH_INIT:
        actor->phase_a = ((s32)(actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 7)) & 1;
        if (actor->dist_to_player < G4_DIST_SLASH_CLOSE) {
            actor->phase_a = 1;
        }
        actor->phase_b = 0;
        actor->state.b.b2 = G4_SLASH_SWING;
        actor->anim_state.w = ((actor->phase_a + 3) << 24) + G4_ANIM_BLEND_0F;
        actor_turn_toward_xz(actor, ((BirkinG4SlashGameState *)g_game_state)->player_pos_x.w, ((BirkinG4SlashGameState *)g_game_state)->player_pos_z.w, G4_TURN_MED);
        actor->timer_b = 0;
        actor->timer_a = 0;
        actor->charge_cooldown = 0;
        actor->ai_flags &= ~G4_AI_FLG_HIT_LANDED;
        sndmgr_queue_actor_sfx(0, actor);
    case G4_SLASH_SWING:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5) != 0) {
            if ((actor->ai_flags & G4_AI_FLG_HIT_LANDED) || ((BirkinG4SlashGameState *)g_game_state)->player_life < 0) {
                actor->state.b.b2 = G4_SLASH_FOLLOWUP_INIT;
                return;
            }
            actor->state.w = RE2_RTN_MOVE_1;
            actor->attack_cooldown = G4_COOLDOWN_SLASH;
        }
        if (actor->timer_b == 0 && actor->dist_to_player < G4_DIST_SLASH_COMBO_MAX &&
            actor_calc_turn_step_xz(actor, ((BirkinG4SlashGameState *)g_game_state)->player_pos_x.w, ((BirkinG4SlashGameState *)g_game_state)->player_pos_z.w, ANGLE_45) == 0 &&
            actor->anim_state.b.b1 == k_birkin_g4_slash_combo_frames[actor->phase_a][0] &&
            ((BirkinG4SlashGameState *)g_game_state)->player_life >= 0) {
            actor->timer_b = 1;
            actor->phase_a = ~actor->phase_a & 1;
            actor->anim_state.w = ((actor->phase_a + 3) << 24) + (k_birkin_g4_slash_combo_frames[actor->phase_a ^ 1][1] << 16) + G4_ANIM_BLEND_0F;
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
            actor_turn_toward_xz(actor, ((BirkinG4SlashGameState *)g_game_state)->player_pos_x.w, ((BirkinG4SlashGameState *)g_game_state)->player_pos_z.w, G4_TURN_MED);
            if (((BirkinG4SlashGameState *)g_game_state)->player_life >= 0) {
                ((BirkinG4SlashGameState *)g_game_state)->player_grab_flags &= BIT_MASK_7;
            }
        }
        if (*F5_PTR_GET(actor->anim_flags_ptr, u32) & G4_ANIM_FLG_HIT_WINDOW) {
            s32 hit;
            actor_turn_toward_xz(actor, ((BirkinG4SlashGameState *)g_game_state)->player_pos_x.w, ((BirkinG4SlashGameState *)g_game_state)->player_pos_z.w, ANGLE_11_25);
            sv1.vx = 0;
            sv1.vy = 0;
            sv1.vz = 0;
            sv2.vx = 0;
            sv2.vy = G4_CLAW_HIT_UPPER_OFS_Y;
            sv2.vz = 0;
            if (actor->phase_a == 0) {
                birkin_g4_get_right_claw_mtx(actor, &mtx);
            } else {
                birkin_g4_get_left_claw_mtx(actor, &mtx);
            }
            hit = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, G4_OBSTACLE_CHECK_RAD, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mtx, &g_player_pos, G4_CHARGE_HIT_RAD, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && ((BirkinG4SlashGameState *)g_game_state)->player_grab_flags == 0) {
                u8 dir;
                s16 ang;
                ang = actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, ((BirkinG4SlashGameState *)g_game_state)->player_pos_x.h.lo, ((BirkinG4SlashGameState *)g_game_state)->player_pos_z.h.lo) - ANGLE_90;
                dir = ((((BirkinG4SlashGameState *)g_game_state)->player_yaw - ang + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
                if (actor->phase_a != 0) {
                    dir ^= 1;
                }
                if (pl_apply_damage(G4_SLASH_DMG, 0) != 2) {
                    g_player_state_word = ((dir | 2) << 16) + RE2_RTN_DAMAGE_0;
                } else {
                    g_player_state_word = (actor->phase_a << 16) + G4_PL_RTN_DEATH_BASE;
                    actor->damage_cnt |= S8_SIGN_BIT;
                    ((BirkinG4SlashGameState *)g_game_state)->player_flags |= G4_PL_FLG_DEATH_CAM;
                }
                F5_PTR_SET(((BirkinG4SlashGameState *)g_game_state)->grabber_work, BirkinG4SlashWork, actor);
                ((BirkinG4SlashGameState *)g_game_state)->player_grab_flags |= S8_SIGN_BIT;
                actor->phase_b = 6;
                actor->timer_a = actor->phase_a;
                sndmgr_queue_actor_sfx(3, actor);
                birkin_g4_stain_claw_blood(actor, actor->phase_a);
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
                p = &F5_PTR_GET(actor->parts, BirkinG4ClawPart)[G4_PART_R_CLAW_TIP - actor->phase_a * 5];
                sv1.vx = 0;
                sv1.vy = -G4_COL_SIZE_CRATE;
                sv1.vz = 0;
                esp_spawn_basic(G4_ESP_SPARK_CLAW, actor->yaw, &p->mtx, &sv1);
                sv1.vx -= (actor_rand_u8() & BIT_MASK_7) - G4_TURN_FAST;
                esp_spawn_basic(G4_ESP_SPARK_CLAW, actor->yaw, &p->mtx, &sv1);
                sv1.vy -= (actor_rand_u8() & BYTE_MASK) - ANGLE_11_25;
                esp_spawn_basic(G4_ESP_SPARK_CLAW, actor->yaw, &p->mtx, &sv1);
                sv1.vz -= (actor_rand_u8() & BIT_MASK_7) - G4_TURN_FAST;
                esp_spawn_basic(G4_ESP_SPARK_CLAW, actor->yaw, &p->mtx, &sv1);
                if (actor->charge_cooldown == 0) {
                    sndmgr_queue_actor_sfx(4, actor);
                    actor->charge_cooldown = 7;
                }
            }
        }
        if (actor->charge_cooldown != 0) {
            actor->charge_cooldown--;
        }
        if (actor->phase_b != 0) {
            actor->phase_b--;
            if (actor->timer_a == 0) {
                birkin_g4_get_right_claw_mtx(actor, &mtx);
            } else {
                birkin_g4_get_left_claw_mtx(actor, &mtx);
            }
            sv1.vx = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vy = G4_CLAW_BLOOD_VY_BASE - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vz = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
            p = &F5_PTR_GET(actor->parts, BirkinG4ClawPart)[G4_PART_R_CLAW_TIP - actor->timer_a * 5];
            p->mtx = mtx;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, actor->yaw, &p->mtx, &sv1);
            p = F5_PTR_GET(((BirkinG4SlashGameState *)g_game_state)->player_parts, BirkinG4ClawPart);
            sv1.vx = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vy = G4_BLOOD_PL_OFS_Y;
            sv1.vz = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, 0, &p->mtx, &sv1);
            p = &F5_PTR_GET(((BirkinG4SlashGameState *)g_game_state)->player_parts, BirkinG4ClawPart)[8];
            sv1.vx = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
            sv1.vy = 0;
            sv1.vz = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, 0, &p->mtx, &sv1);
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G4_SLASH_FOLLOWUP_INIT:
        actor->anim_state.w = G4_ANIM_SLASH_FOLLOWUP;
        actor->state.b.b2 = G4_SLASH_FOLLOWUP_PLAY;
    case G4_SLASH_FOLLOWUP_PLAY:
        if (actor->anim_state.b.b2 != 0) {
            actor_turn_toward_xz(actor, ((BirkinG4SlashGameState *)g_game_state)->player_pos_x.w, ((BirkinG4SlashGameState *)g_game_state)->player_pos_z.w, G4_TURN_MED);
        }
        if (actor->anim_state.b.b1 >= G4_SLASH_FOLLOWUP_FRAME &&
            (actor_calc_turn_step_xz(actor, ((BirkinG4SlashGameState *)g_game_state)->player_pos_x.w, ((BirkinG4SlashGameState *)g_game_state)->player_pos_z.w, G4_ANGLE_MED_FOV) != 0 || actor->dist_to_player > G4_DIST_SLASH_CANCEL)) {
            if (((BirkinG4SlashGameState *)g_game_state)->player_life >= 0) {
                actor->state.w = RE2_RTN_MOVE_1;
                actor->attack_cooldown = 5;
            } else {
                actor->state.b.b2 = G4_SLASH_WAIT_DEAD;
                return;
            }
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5) != 0) {
            if (((BirkinG4SlashGameState *)g_game_state)->player_life >= 0) {
                actor->state.w = RE2_RTN_MOVE_1;
                actor->attack_cooldown = G4_COOLDOWN_SLASH;
            } else {
                actor->state.b.b2 = G4_SLASH_WAIT_DEAD;
                return;
            }
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G4_SLASH_WAIT_DEAD:
        break;
    }
}

void birkin_g4_beast_prowl_think(BirkinG4ProwlThinkWork *actor) {
    s32 pad[14];
    u32 dist;
    s16 c1, c2, c3, c4;

    dist = actor->dist_to_player;
    c1 = actor_calc_turn_step_xz(actor, ((BirkinG4ProwlThinkGameState *)g_game_state)->s18000.player_pos_x, ((BirkinG4ProwlThinkGameState *)g_game_state)->s18000.player_pos_z, G4_ANGLE_WIDE_FOV);
    c2 = actor_calc_turn_step_xz(actor, ((BirkinG4ProwlThinkGameState *)g_game_state)->s18000.player_pos_x, ((BirkinG4ProwlThinkGameState *)g_game_state)->s18000.player_pos_z, G4_ANGLE_LEAP_FOV);
    c3 = actor_calc_turn_step_xz(actor, ((BirkinG4ProwlThinkGameState *)g_game_state)->s18000.player_pos_x, ((BirkinG4ProwlThinkGameState *)g_game_state)->s18000.player_pos_z, G4_ANGLE_MED_FOV);
    c4 = actor_calc_turn_step_xz(actor, ((BirkinG4ProwlThinkGameState *)g_game_state)->s18000.player_pos_x, ((BirkinG4ProwlThinkGameState *)g_game_state)->s18000.player_pos_z, ANGLE_22_5);

    if (!(actor->ai_flags & G4_AI_FLG_ON_CRATE)) {
        if (((BirkinG4ProwlThinkGameState *)g_game_state)->s18000.player_grab_flags == 0) {
            if (c3 == 0 && dist < G4_DIST_PROWL_BITE_MAX_U && actor->attack_cooldown == 0) {
                actor->state = G4_RTN_BITE_LUNGE;
                if (actor->jump_stage != 0) {
                    actor->jump_stage--;
                }
            }
            if (actor->roar_cooldown == 0 && c4 == 0 && dist < G4_DIST_PROWL_MAUL_MAX_U &&
                (actor->jump_stage == 0 || ((BirkinG4ProwlThinkGameState *)g_game_state)->s18000.player_life < G4_COOLDOWN_MED)) {
                actor->state = G4_RTN_MAUL_GRAB;
                actor->jump_stage = (actor_rand_u8() & 3) + 3;
                return;
            }
        }
        if (c3 != 0) {
            actor->jump_timer++;
        }
        if (g_birkin_g4_valid_jump_node_cnt >= 3 && c3 != 0 && actor->charge_cooldown == 0) {
            actor->state = G4_RTN_CRATE_JUMP_UP;
            actor->prowl_timer = (actor_rand_u8() & 1) + 1;
        }
        if (g_birkin_g4_valid_jump_node_cnt != 0 && c1 != 0 && actor->charge_cooldown < G4_PROWL_CRATE_CD_MAX_U && actor->jump_timer >= G4_PROWL_JUMP_TIMER_A_U) {
            actor->state = G4_RTN_CRATE_JUMP_UP;
            actor->prowl_timer = (actor_rand_u8() & 1) + 1;
        }
        if (c2 == 0 && dist >= G4_DIST_PROWL_LEAP_MIN_U && actor->charge_cooldown == 0 && (actor->stance_flags & G4_STANCE_FLG_CAN_LEAP)) {
            actor->state = G4_RTN_LEAP_POUNCE;
            actor->leap_target_idx++;
            if (((BirkinG4ProwlThinkGameState *)g_game_state)->s18000.player_sub_state == 5) {
                actor->state = G4_RTN_CROUCH_LEAP;
            }
        }
        if (actor->leap_target_idx >= 5U && g_birkin_g4_valid_jump_node_cnt != 0) {
            actor->state = G4_RTN_CRATE_JUMP_UP;
            actor->prowl_timer = (actor_rand_u8() & 3) + 1;
        }
        if (actor->jump_timer >= G4_PROWL_JUMP_TIMER_C_U) {
            if (actor->stance_flags & G4_STANCE_FLG_CAN_LEAP) {
                actor->state = G4_RTN_LEAP_POUNCE;
            } else {
                actor->state = G4_RTN_BEAST_CHARGE;
            }
            if ((actor_rand_u8() & 3) && g_birkin_g4_valid_jump_node_cnt != 0) {
                actor->state = G4_RTN_CRATE_JUMP_UP;
                actor->prowl_timer = (actor_rand_u8() & 1) + 1;
            }
        }
        if (dist >= G4_DIST_PROWL_CHARGE_MIN_U && actor->charge_cooldown == 0 && !(actor->stance_flags & G4_STANCE_FLG_CAN_LEAP)) {
            actor->state = G4_RTN_BEAST_CHARGE;
        }
        if (c3 == 0 && dist < G4_DIST_PROWL_HOWL_U && ((BirkinG4ProwlThinkGameState *)g_game_state)->s18000.player_life < 0) {
            actor->state = G4_RTN_HOWL;
        }
    } else {
        actor->jump_timer++;
        if (g_birkin_g4_valid_jump_node_cnt >= 3) {
            actor->state = G4_RTN_CRATE_JUMP_NEXT;
            actor->jump_timer = 0;
            if (actor->prowl_timer != 0) {
                actor->prowl_timer--;
            }
        }
        if (actor->prowl_timer == 0 && c2 == 0) {
            actor->state = G4_RTN_LEAP_POUNCE;
            actor->jump_timer = 0;
            if (dist >= G4_DIST_PROWL_CHARGE_MIN_U || !(actor_rand_u8() & 3)) {
                actor->state = G4_RTN_EVADE_HOP;
                actor->followup_mode = G4_EVADE_DIR_NODE;
            }
        }
        if (actor->jump_timer >= G4_PROWL_JUMP_TIMER_B_U) {
            actor->state = G4_RTN_LEAP_POUNCE;
            if (dist >= G4_DIST_PROWL_CHARGE_MIN_U) {
                actor->state = G4_RTN_EVADE_HOP;
                actor->followup_mode = G4_EVADE_DIR_NODE;
            }
            if (g_birkin_g4_valid_jump_node_cnt != 0) {
                actor->state = G4_RTN_CRATE_JUMP_NEXT;
                actor->jump_timer = 0;
                if (actor->prowl_timer != 0) {
                    actor->prowl_timer--;
                }
            }
        }
    }
}

void birkin_g4_beast_prowl(BirkinG4ProwlWork *actor, s32 anim_a, s32 anim_b) {
    s32 pad[4];

    actor->ai_flags |= G4_AI_FLG_WIDE_BG_COL;
    switch (actor->state.b.b2) {
    case G4_PROWL_INIT:
        actor->anim_state = G4_ANIM_BEAST_PROWL;
        actor->state.b.b2 = G4_PROWL_LOOP;
        actor->timer_a = 0;
        actor->phase_a = (actor_rand_u8() & BIT_MASK_4) + 1;
        g_birkin_g4_avoid_obstacle_timer = 0;
        sndmgr_queue_actor_sfx(0, actor);
    case G4_PROWL_LOOP:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        if (actor->vel_x >= G4_PROWL_VEL_TURN_LOW) {
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 4);
        }
        if (actor->vel_x >= G4_PROWL_VEL_TURN_HIGH) {
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 8);
        }
        if (actor->ai_flags & G4_AI_FLG_ON_CRATE) {
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 8);
            if (actor->phase_a != 0) {
                actor_turn_toward_xz(actor, actor->target_x, actor->target_z, actor->phase_a);
            }
        }
        if (actor->dist_to_player < G4_DIST_PROWL_EVADE_MAX_U && !(actor->ai_flags & G4_AI_FLG_ON_CRATE)) {
            if (++actor->prowl_dir >= G4_PROWL_EVADE_TICKS_U && actor->jump_stage >= 2) {
                actor->state.w = G4_RTN_EVADE_HOP;
                actor->followup_mode = G4_EVADE_DIR_BACK;
                actor->prowl_dir = 0;
            }
        }
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5) != 0) {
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
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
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
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5) != 0) {
            u32 r = actor_rand_u8();
            actor->phase_b.u = tbl[((s32)(r & BYTE_MASK) >> (actor_rand_u8() & 3)) & 7];
            if (actor->phase_a.s & S8_SIGN_BIT) {
                if (!(actor->phase_a.u & BIT_MASK_4)) {
                    actor->routine.s = G4_RTN_BEAST_PROWL;
                    if (actor_rand_u8() & 1) {
                        actor->routine.s = G4_RTN_EVADE_HOP;
                        actor->followup_mode = G4_EVADE_DIR_BACK;
                    }
                    actor->charge_cooldown.s = G4_COOLDOWN_LONG;
                    if (actor->phase_a.u & G4_CHARGE_PHASE_DECEL) {
                        actor->attack_cooldown.s = G4_COOLDOWN_MED;
                        if (((BirkinG4ChargeGameState *)g_game_state)->s18000.player_life < G4_COOLDOWN_MED) {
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
                col_pos[0] = actor->col_pos_x;
                col_pos[1] = actor->col_pos_y;
                col_pos[2] = actor->col_pos_z;
                sca_check_actor_collision(col_pos, G4_OBSTACLE_CHECK_RAD, 1, G4_BG_COL_OBSTACLE);
                if (F5_PTR_GET(((BirkinG4ChargeGameState *)g_game_state)->s18000.last_bg_hit_box, u8) != 0) {
                    BirkinScaHit *hit = (BirkinScaHit *)F5_PTR_GET(((BirkinG4ChargeGameState *)g_game_state)->s18000.last_bg_hit_box, u8);
                    g_birkin_g4_avoid_obstacle_timer = 4;
                    g_birkin_g4_avoid_obstacle_x = hit->min_x + (hit->width_x >> 1);
                    g_birkin_g4_avoid_obstacle_z = hit->min_z + (hit->width_z >> 1);
                }
            }
        } else {
            actor->timer_a.u = 0;
        }
        if (actor->vel_x.s >= G4_CHARGE_HIT_VEL_MIN && !(actor->phase_a.u & G4_CHARGE_PHASE_DECEL)) {
            u8 *p0 = F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_JAW_CHEST].world_mtx;
            hit_ofs.vx = G4_CHARGE_HIT_OFS_X;
            hit_ofs.vy = 0;
            hit_ofs.vz = 0;
            if (actor_offset_within_xz_dist(p0, &g_player_pos, G4_CHARGE_HIT_RAD, &hit_ofs) != 0 && ((BirkinG4ChargeGameState *)g_game_state)->s18000.player_grab_flags == 0) {
                s32 side = (((((BirkinG4ChargeGameState *)g_game_state)->s18000.player_yaw - (s16)actor_atan2_xz(actor->pos_x.half.lo, actor->pos_z.half.lo, (s16)((BirkinG4ChargeGameState *)g_game_state)->s18000.player_pos_x, (s16)((BirkinG4ChargeGameState *)g_game_state)->s18000.player_pos_z)) + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
                pl_apply_damage(G4_CHARGE_DMG, 1);
                F5_PTR_SET(((BirkinG4ChargeGameState *)g_game_state)->s18000.grabber_work, u8, (u8 *)actor);
                ((BirkinG4ChargeGameState *)g_game_state)->s18000.player_grab_flags |= S8_SIGN_BIT;
                actor->timer_b.s = 6;
                actor->ai_flags |= G4_AI_FLG_HIT_LANDED;
                g_player_state_word = ((side | 2) << 16) + RE2_RTN_DAMAGE_0;
                actor_turn_toward_xz(actor, ((BirkinG4ChargeGameState *)g_game_state)->s18000.player_pos_x, ((BirkinG4ChargeGameState *)g_game_state)->s18000.player_pos_z, -ANGLE_11_25);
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
        actor_turn_toward_xz(actor, ((BirkinG4ChargeGameState *)g_game_state)->s18000.player_pos_x, ((BirkinG4ChargeGameState *)g_game_state)->s18000.player_pos_z, -G4_TURN_SLOW);
        actor->timer_b.s -= 1;
        hit_ofs.vx = G4_BLOOD_OFS_X_A;
        hit_ofs.vy = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
        hit_ofs.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
        p1 = F5_PTR_GET(actor->parts, BirkinPartWork);
        p1 = ((BirkinPartWork *)p1)[G4_PART_JAW_CHEST].world_mtx;
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_MED, actor->yaw.s, p1, &hit_ofs);
        hit_ofs.vx = G4_BLOOD_OFS_X_B;
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_MED) | G4_ESP_VARIANT_BIT, actor->yaw.s, p1, &hit_ofs);
        p2 = F5_PTR_GET(((BirkinG4ChargeGameState *)g_game_state)->s18000.player_parts, u8);
        hit_ofs.vx = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
        hit_ofs.vy = G4_BLOOD_PL_OFS_Y;
        hit_ofs.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_MED, 0, p2 + G4_PL_PART0_MTX_OFS, &hit_ofs);
    }
}

void birkin_g4_leap_pounce_think_noop(void) {
}

void birkin_g4_leap_pounce(BirkinG4LeapPounceWork *actor, s32 anim_a, s32 anim_b) {
    VECTOR vec;
    SVECTOR sv1;
    SVECTOR sv2;

    actor->timer_a++;
    switch (actor->state.b.b2) {
    case G4_POUNCE_INIT:
        actor->anim_state.w = G4_ANIM_LEAP_WINDUP;
        actor->state.b.b2 = G4_POUNCE_WINDUP;
        actor->jump_gravity = 0;
        actor->phase_b = 0;
        actor->phase_a = 0;
        actor->jump_timer = 0;
        actor->ai_flags &= ~G4_AI_FLG_HIT_LANDED;
        if (actor_rand_u8() & 1) {
            actor->ai_flags |= G4_AI_FLG_LEAP_COMMIT;
        }
        pad_rumble_add_large(8, G4_RUMBLE_AMP_LAND, G4_RUMBLE_DELAY_15);
    case G4_POUNCE_WINDUP:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        actor_turn_toward_xz(actor, ((BirkinG4LeapPounceGameState *)g_game_state)->player_pos_x.w, ((BirkinG4LeapPounceGameState *)g_game_state)->player_pos_z.w, G4_TURN_SLOW);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_EIGHTH);
        if (actor->anim_state.b.b1 == G4_LEAP_TAKEOFF_FRAME) {
            u32 dist;
            actor->state.b.b2 = G4_POUNCE_TAKEOFF;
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
            birkin_g4_set_launch_vel(actor, actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, g_birkin_g4_leap_target_pos.vx, g_birkin_g4_leap_target_pos.vz), &sv1);
            actor->ai_flags |= G4_AI_FLG_AIRBORNE_LEAP;
            actor_turn_toward_xz(actor, g_birkin_g4_leap_target_pos.vx, g_birkin_g4_leap_target_pos.vz, G4_TURN_MED);
            actor->timer_a = 0;
            sndmgr_queue_actor_sfx(2, actor);
        }
        if (actor->anim_state.b.b1 >= G4_LEAP_PRE_HIT_FRAME && actor->pos_y >= G4_LEAP_PRE_HIT_MIN_Y) {
            BirkinG4ClawPart *p = &F5_PTR_GET(actor->parts, BirkinG4ClawPart)[G4_PART_JAW_CHEST];
            sv2.vx = G4_CHARGE_HIT_OFS_X;
            sv2.vy = 0;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&p->mtx, &g_player_pos, G4_CHARGE_HIT_RAD, &sv2) != 0 && ((BirkinG4LeapPounceGameState *)g_game_state)->player_grab_flags == 0) {
                s32 dir;
                dir = ((((BirkinG4LeapPounceGameState *)g_game_state)->player_yaw - actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, ((BirkinG4LeapPounceGameState *)g_game_state)->player_pos_x.h.lo, ((BirkinG4LeapPounceGameState *)g_game_state)->player_pos_z.h.lo) + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
                pl_apply_damage(G4_SLASH_DMG, 1);
                g_player_state_word = (dir << 16) + RE2_RTN_DAMAGE_0;
                F5_PTR_SET(((BirkinG4LeapPounceGameState *)g_game_state)->grabber_work, BirkinG4LeapPounceWork, actor);
                ((BirkinG4LeapPounceGameState *)g_game_state)->player_grab_flags |= S8_SIGN_BIT;
                actor->phase_a = 6;
                sndmgr_queue_actor_sfx(7, actor);
                pad_rumble_add_small(G4_RUMBLE_DUR_POUNCE, 0);
                pad_rumble_add_large(5, G4_RUMBLE_AMP_HIGH, 4);
            }
        }
        break;
    case G4_POUNCE_TAKEOFF:
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_EIGHTH);
        actor->pos_y += actor->vel_y;
        {
            u16 tmp = actor->vel_y + G4_LEAP_GRAVITY_STEP;
            actor->vel_y = tmp - actor->jump_gravity;
        }
        actor->jump_gravity += 2;
        break;
    case G4_POUNCE_APEX_INIT:
        actor->anim_state.w = G4_ANIM_LEAP_APEX;
        actor->state.b.b2 = G4_POUNCE_AIRBORNE;
    case G4_POUNCE_AIRBORNE:
        actor_turn_toward_xz(actor, ((BirkinG4LeapPounceGameState *)g_game_state)->player_pos_x.w, ((BirkinG4LeapPounceGameState *)g_game_state)->player_pos_z.w, G4_TURN_MED);
        if (actor->ai_flags & G4_AI_FLG_FALLING) {
            actor_turn_toward_xz(actor, ((BirkinG4LeapPounceGameState *)g_game_state)->player_pos_x.w, ((BirkinG4LeapPounceGameState *)g_game_state)->player_pos_z.w, ANGLE_11_25);
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5);
        actor->pos_y += actor->vel_y;
        {
            u16 tmp = actor->vel_y + G4_LEAP_GRAVITY_STEP;
            actor->vel_y = tmp - actor->jump_gravity;
        }
        actor->jump_gravity += 2;
        if (actor->vel_y > 0 && !(actor->ai_flags & G4_AI_FLG_FALLING)) {
            actor->ai_flags |= G4_AI_FLG_FALLING;
            actor->anim_state.w = G4_ANIM_LEAP_FALL;
        }
        actor->pos_x.w += actor->vel_x;
        actor->pos_z.w += actor->vel_z;
        col_check_actor_bg(actor, FX_QUARTER);
        actor->pos_x.w -= actor->vel_x;
        actor->pos_z.w -= actor->vel_z;
        if (actor->pos_y > actor->floor_y) {
            actor->pos_y = actor->floor_y;
            actor->vel_y = 0;
            actor->state.w = G4_RTN_LEAP_LAND;
        }
        vec.vx = actor->col_pos_x;
        vec.vy = actor->col_pos_y;
        vec.vz = actor->col_pos_z;
        sca_check_actor_collision(&vec, G4_OBSTACLE_CHECK_RAD, 1 << actor->floor_no, G4_BG_COL_WALL_KICK);
        if (F5_PTR_GET(((BirkinG4LeapPounceGameState *)g_game_state)->last_bg_hit_box, void) != NULL && !(actor->ai_flags & G4_AI_FLG_WALL_KICKED) && actor->pos_y < G4_WALL_KICK_MAX_Y &&
            actor_calc_turn_step_xz(actor, ((BirkinG4LeapPounceGameState *)g_game_state)->player_pos_x.w, ((BirkinG4LeapPounceGameState *)g_game_state)->player_pos_z.w, G4_TURN_FAST) != 0) {
            actor->state.w = G4_RTN_WALL_KICK;
            actor->ai_flags |= G4_AI_FLG_WALL_KICKED;
            actor->wall_kick_flag = sca_get_box_edge_dir(&actor->pos_x, F5_PTR_GET(((BirkinG4LeapPounceGameState *)g_game_state)->last_bg_hit_box, void));
            actor->turn_target_yaw = birkin_g4_calc_wall_kick_yaw(actor, actor->wall_kick_flag & 1);
        }
        if ((actor->ai_flags & G4_AI_FLG_FALLING) && actor->pos_y >= G4_LEAP_FALL_HIT_MIN_Y) {
            BirkinG4ClawPart *p = &F5_PTR_GET(actor->parts, BirkinG4ClawPart)[G4_PART_JAW_CHEST];
            sv2.vx = G4_SEC_COL_SIZE;
            sv2.vy = 0;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&p->mtx, &g_player_pos, G4_COL_Y_BIPED, &sv2) != 0 && ((BirkinG4LeapPounceGameState *)g_game_state)->player_grab_flags == 0) {
                s32 dir;
                dir = ((((BirkinG4LeapPounceGameState *)g_game_state)->player_yaw - actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, ((BirkinG4LeapPounceGameState *)g_game_state)->player_pos_x.h.lo, ((BirkinG4LeapPounceGameState *)g_game_state)->player_pos_z.h.lo) + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
                if (pl_apply_damage(G4_COOLDOWN_MED, 0) != 2) {
                    g_player_state_word = ((dir | 2) << 16) + RE2_RTN_DAMAGE_0;
                } else {
                    g_player_state_word = RE2_RTN_DEAD_0;
                    actor->damage_cnt |= S8_SIGN_BIT;
                }
                F5_PTR_SET(((BirkinG4LeapPounceGameState *)g_game_state)->grabber_work, BirkinG4LeapPounceWork, actor);
                ((BirkinG4LeapPounceGameState *)g_game_state)->player_grab_flags |= S8_SIGN_BIT;
                actor->phase_a = 6;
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
                actor->floor_no = 0;
            }
        }
        if (actor->pos_y >= G4_CRATE_FLOOR_DROP_Y) {
            actor->floor_no = 0;
        }
        break;
    }
    if (actor->phase_a != 0) {
        BirkinG4ClawPart *p;
        actor->phase_a--;
        sv2.vx = G4_BLOOD_OFS_X_A;
        sv2.vy = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
        sv2.vz = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
        p = &F5_PTR_GET(actor->parts, BirkinG4ClawPart)[G4_PART_JAW_CHEST];
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, actor->yaw, &p->mtx, &sv2);
        sv2.vx = G4_BLOOD_OFS_X_B;
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_BLOOD_HEAVY_A, actor->yaw, &p->mtx, &sv2);
        p = F5_PTR_GET(((BirkinG4LeapPounceGameState *)g_game_state)->player_parts, BirkinG4ClawPart);
        sv2.vx = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
        sv2.vy = G4_BLOOD_PL_OFS_Y;
        sv2.vz = ANGLE_22_5 - (actor_rand_u8() & BYTE_MASK) * 2;
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, 0, &p->mtx, &sv2);
    }
    actor->pos_x.w += actor->vel_x;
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
            actor->col_size_x = G4_COL_SIZE_CRATE;
            actor->col_size_z = G4_COL_SIZE_CRATE;
            actor->col_half_w = G4_COL_SIZE_CRATE;
            actor->col_half_d = G4_COL_SIZE_CRATE;
            sndmgr_queue_actor_sfx(4, actor);
        } else {
            sndmgr_queue_actor_sfx(3, actor);
        }
        pad_rumble_add_large(8, G4_RUMBLE_AMP_LAND, 0);
    case G4_LAND_RECOVER:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_QUARTER) != 0) {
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

void birkin_g4_wall_kick_leap(BirkinG4WallKickWork *actor, s32 anim_a, s32 anim_b) {
    SVECTOR vec;
    BirkinG4WallKickPart *p;

    switch (actor->state.b.b2) {
    case G4_WALLKICK_INIT:
        actor->anim_state.w = G4_ANIM_WALL_KICK_R;
        actor->phase_b = 0;
        actor->state.b.b2 = G4_WALLKICK_CLING;
        if (actor->turn_target_yaw == k_birkin_g4_wall_kick_yaw_tbl[actor->wall_kick_flag]) {
            actor->anim_state.w = G4_ANIM_WALL_KICK_L;
            actor->phase_b = 1;
        }
        actor->vel_x = G4_WALL_KICK_INIT_VEL_X;
        actor->vel_z = 0;
        actor->floor_no = 0;
        actor->phase_a = 0;
    case G4_WALLKICK_CLING:
        if (actor->anim_state.b.b1 < G4_WALLKICK_SLIDE_END_FRM) {
            actor_turn_toward_yaw(actor, actor->turn_target_yaw, ANGLE_11_25);
            actor_apply_local_vel_xz(actor, 0);
            actor->vel_x -= G4_WALLKICK_SLIDE_DECEL;
            if (actor->vel_x < 0) {
                actor->vel_x = 0;
            }
        }
        if ((u32)(actor->anim_state.b.b1 - G4_WALLKICK_DROP_START_FRM) < 8U) {
            s32 r = actor_rand_u8() & BIT_MASK_7;
            actor->pos_y += G4_WALLKICK_DROP_BASE_Y;
            actor->pos_y += r;
        }
        if (actor->anim_state.b.b1 >= G4_WALLKICK_LAUNCH_FRM) {
            s16 d = actor_calc_turn_step_xz(actor, ((BirkinG4WallKickGameState *)g_game_state)->player_pos_x.w, ((BirkinG4WallKickGameState *)g_game_state)->player_pos_z.w, ANGLE_11_25);
            if (actor->phase_b != 0) {
                if (d > 0) {
                    actor->yaw += d;
                }
            }
            if (actor->phase_b == 0) {
                if (d < 0) {
                    actor->yaw += d;
                }
            }
            actor->vel_x += G4_WALL_KICK_ACCEL_X;
        }
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5) != 0) {
            actor->state.b.b2 = G4_WALLKICK_FALL;
            actor->vel_y = G4_WALL_KICK_FALL_VEL_Y;
            actor->anim_state.w = G4_ANIM_WALL_KICK_FALL;
            actor->ai_flags &= ~G4_AI_FLG_FALLING;
        }
        break;
    case G4_WALLKICK_FALL:
        actor_turn_toward_xz(actor, ((BirkinG4WallKickGameState *)g_game_state)->player_pos_x.w, ((BirkinG4WallKickGameState *)g_game_state)->player_pos_z.w, G4_TURN_MED);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_QUARTER);
        actor->pos_y += actor->vel_y;
        {
            s16 t = actor->vel_y + G4_LEAP_GRAVITY_STEP;
            actor->vel_y = t - actor->jump_gravity;
            actor->jump_gravity += 2;
        }
        actor->pos_x.w += actor->vel_x;
        actor->pos_z.w += actor->vel_z;
        col_check_actor_bg(actor, FX_QUARTER);
        actor->pos_x.w -= actor->vel_x;
        actor->pos_z.w -= actor->vel_z;
        if (actor->floor_y < actor->pos_y) {
            actor->pos_y = actor->floor_y;
            actor->vel_y = 0;
            actor->state.w = G4_RTN_LEAP_LAND;
        }
        if (actor->pos_y >= G4_LEAP_PRE_HIT_MIN_Y) {
            p = &F5_PTR_GET(actor->parts, BirkinG4WallKickPart)[G4_PART_JAW_CHEST];
            vec.vx = G4_SEC_COL_SIZE;
            vec.vy = 0;
            vec.vz = 0;
            if (actor_offset_within_xz_dist(&p->world_mtx, &g_player_pos, G4_COL_Y_BIPED, &vec) != 0 && ((BirkinG4WallKickGameState *)g_game_state)->player_grab_flags == 0) {
                s32 back = (((((BirkinG4WallKickGameState *)g_game_state)->player_yaw - actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, ((BirkinG4WallKickGameState *)g_game_state)->player_pos_x.h.lo, ((BirkinG4WallKickGameState *)g_game_state)->player_pos_z.h.lo)) + ANGLE_90) & ANGLE_MASK) < ANGLE_180;
                if (pl_apply_damage(G4_COOLDOWN_MED, 0) != 2) {
                    g_player_state_word = ((back | 2) << 16) + RE2_RTN_DAMAGE_0;
                } else {
                    g_player_state_word = RE2_RTN_DEAD_0;
                    actor->damage_cnt |= S8_SIGN_BIT;
                }
                F5_PTR_SET(((BirkinG4WallKickGameState *)g_game_state)->grabber_work, BirkinG4WallKickWork, actor);
                ((BirkinG4WallKickGameState *)g_game_state)->player_grab_flags |= S8_SIGN_BIT;
                actor->phase_a = 6;
                sndmgr_queue_actor_sfx(6, actor);
                actor->ai_flags |= G4_AI_FLG_HIT_LANDED;
                pad_rumble_add_small(8, 0);
                pad_rumble_add_large(G4_RUMBLE_DUR_MAUL_HIT, G4_RUMBLE_AMP_MAX, 2);
            }
        }
        break;
    }
    if (actor->phase_a != 0) {
        actor->phase_a--;
        vec.vx = G4_BLOOD_OFS_X_A;
        vec.vy = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) << 1);
        vec.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) << 1);
        p = &F5_PTR_GET(actor->parts, BirkinG4WallKickPart)[G4_PART_JAW_CHEST];
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) | G4_ESP_SCALE_BASE, actor->yaw, &p->world_mtx, &vec);
        vec.vx = G4_BLOOD_OFS_X_B;
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) | G4_ESP_BLOOD_HEAVY_A, actor->yaw, &p->world_mtx, &vec);
        p = F5_PTR_GET(((BirkinG4WallKickGameState *)g_game_state)->player_parts, BirkinG4WallKickPart);
        vec.vx = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) << 1);
        vec.vy = G4_BLOOD_PL_OFS_Y;
        vec.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) << 1);
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) | G4_ESP_SCALE_BASE, 0, &p->world_mtx, &vec);
    }
}

void birkin_g4_biped_retreat_think(BirkinG4RetreatWork *actor) {
    s32 pad[14];
    u32 d;
    s16 r;

    d = actor->dist_to_player;
    actor_calc_turn_step_xz(actor, ((BirkinG4RetreatGameState *)g_game_state)->player_pos_x, ((BirkinG4RetreatGameState *)g_game_state)->player_pos_z, G4_ANGLE_WIDE_FOV);
    r = actor_calc_turn_step_xz(actor, ((BirkinG4RetreatGameState *)g_game_state)->player_pos_x, ((BirkinG4RetreatGameState *)g_game_state)->player_pos_z, ANGLE_45);
    actor_calc_turn_step_xz(actor, ((BirkinG4RetreatGameState *)g_game_state)->player_pos_x, ((BirkinG4RetreatGameState *)g_game_state)->player_pos_z, ANGLE_90);
    if (r == 0 && d >= G4_DIST_BIPED_RETREAT_SLASH && d < G4_DIST_SLASH_COMBO_MAX && actor->attack_cooldown == 0) {
        actor->state = RE2_RTN_MOVE_2;
    }
    if (actor->life < G4_LIFE_XFORM_THRESH) {
        actor->state = RE2_RTN_MOVE_0;
        actor->damage_cnt |= S8_SIGN_BIT;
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
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 1);
        if (actor->anim.parts.flags >= G4_RETREAT_DECEL_FRM_U) {
            actor->vel_x.u = (u16) ((s32) (actor->vel_x.u << 16) >> 17);
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G4_SKEL_STEP_RETREAT_BLEND);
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
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5) != 0) {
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
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5) != 0) {
            actor->routine.s = G4_RTN_BEAST_PROWL;
            if (((BirkinG4HowlGameState *)g_game_state)->player_life < 0) {
                actor->routine.s = G4_RTN_HOWL;
            }
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void birkin_g4_evade_hop_think_noop(void) {
}

void birkin_g4_evade_hop(BirkinG4EvadeHopWork *actor, s32 anim_a, s32 anim_b) {
    SVECTOR vec;
    VECTOR v;

    switch (actor->state.b.b2) {
    case G4_EVADE_INIT:
        actor->anim_state.w = G4_ANIM_EVADE_HOP;
        actor->state.b.b2 = G4_EVADE_WINDUP;
        actor->jump_gravity = 0;
        actor->phase_b = 0;
        actor->ai_flags |= G4_AI_FLG_LEAP_COMMIT;
        pad_rumble_add_large(8, G4_RUMBLE_AMP_LIGHT, G4_RUMBLE_DELAY_15);
    case G4_EVADE_WINDUP:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5);
        if (actor->anim_state.b.b1 == G4_EVADE_LAUNCH_FRAME) {
            s16 ang;
            sndmgr_queue_actor_sfx(2, actor);
            actor->state.b.b2 = G4_EVADE_LAUNCH;
            vec.vx = G4_EVADE_VEL_X_DEFAULT;
            vec.vy = G4_EVADE_VEL_Y_DEFAULT;
            vec.vz = 0;
            ang = actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, ((BirkinG4EvadeHopGameState *)g_game_state)->player_pos_x.h.lo, ((BirkinG4EvadeHopGameState *)g_game_state)->player_pos_z.h.lo);
            switch (actor->followup_mode) {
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
                    actor->phase_b = (cur + t) & 7;
                    if (g_birkin_g4_nearest_evade_node >= 8) {
                        actor->phase_b += 8;
                    }
                    dx = actor->pos_x.w - k_birkin_g4_evade_hop_nodes[actor->phase_b].x;
                    dz = actor->pos_z.w - k_birkin_g4_evade_hop_nodes[actor->phase_b].z;
                    vec.vx = gte_sqrt_u32(dx * dx + dz * dz) / 5;
                    vec.vy = G4_EVADE_VEL_Y_NODE;
                    ang = actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, k_birkin_g4_evade_hop_nodes[actor->phase_b].x, k_birkin_g4_evade_hop_nodes[actor->phase_b].z);
                }
                break;
            }
            birkin_g4_set_launch_vel(actor, ang, &vec);
            actor->timer_a = actor->vel_x / 5;
            actor->timer_a *= -1;
            actor->timer_b = actor->vel_z / 5;
            actor->timer_b *= -1;
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, ANGLE_11_25);
            actor->ai_flags |= G4_AI_FLG_AIRBORNE;
        }
        return;
    case G4_EVADE_LAUNCH:
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5);
    case G4_EVADE_AIRBORNE:
        actor_turn_toward_xz(actor, ((BirkinG4EvadeHopGameState *)g_game_state)->player_pos_x.w, ((BirkinG4EvadeHopGameState *)g_game_state)->player_pos_z.w, ANGLE_22_5);
        actor->pos_y += actor->vel_y;
        {
            s16 t = actor->vel_y + G4_EVADE_GRAVITY_STEP;
            actor->vel_y = t - actor->jump_gravity;
            actor->jump_gravity += 2;
        }
        actor->pos_x.w += actor->vel_x;
        actor->pos_z.w += actor->vel_z;
        col_check_actor_bg(actor, FX_QUARTER);
        actor->pos_x.w -= actor->vel_x;
        actor->pos_z.w -= actor->vel_z;
        {
            s32 y = actor->floor_y;
            if (actor->pos_y > y) {
                actor->state.b.b2 = G4_EVADE_LAND;
                actor->pos_y = y;
                actor->anim_state.w = G4_ANIM_EVADE_LAND;
                actor->vel_y = 0;
                actor->ai_flags &= ~G4_AI_FLG_AIRBORNE_LEAP;
                if (actor->pos_y == 0) {
                    sndmgr_queue_actor_sfx(3, actor);
                } else {
                    sndmgr_queue_actor_sfx(4, actor);
                }
                pad_rumble_add_large(8, G4_RUMBLE_AMP_LAND, 0);
            }
        }
        v.vx = actor->col_pos_x;
        v.vy = actor->col_pos_y;
        v.vz = actor->col_pos_z;
        {
            s16 h = sca_query_floor_ceil_y(&v, G4_EVADE_FLOOR_CHECK_RAD, FX_QUARTER, 0);
            if (g_sca_query_hit_flags != 0) {
                h = g_sca_query_ceil_y_s16;
            }
            if (h == 0) {
                actor->floor_no = 0;
                actor->ai_flags &= ~G4_AI_FLG_ON_CRATE;
            }
        }
        if (actor->pos_y >= G4_CRATE_FLOOR_DROP_Y) {
            actor->floor_no = 0;
            actor->ai_flags &= ~G4_AI_FLG_ON_CRATE;
        }
        break;
    case G4_EVADE_LAND:
        actor->vel_x += actor->timer_a;
        if ((actor->vel_x & S16_SIGN_BIT) == (actor->timer_a & S16_SIGN_BIT)) {
            actor->vel_x = 0;
        }
        actor->vel_z += actor->timer_b;
        if ((actor->vel_z & S16_SIGN_BIT) == (actor->timer_b & S16_SIGN_BIT)) {
            actor->vel_z = 0;
        }
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_EIGHTH) != 0) {
            actor->state.w = G4_RTN_BEAST_PROWL;
            actor->special_cooldown = G4_COOLDOWN_SPECIAL;
            actor->attack_cooldown = 0;
            if (actor->followup_mode == G4_EVADE_DIR_NODE) {
                actor->state.w = G4_RTN_BEAST_CHARGE;
            }
        }
        break;
    default:
        return;
    }

    actor->pos_x.w += actor->vel_x;
    actor->pos_z.w += actor->vel_z;
}

void birkin_g4_crouch_leap_think_noop(void) {
}

void birkin_g4_crouch_leap(BirkinG4CrouchLeapWork *actor, s32 anim_a, s32 anim_b) {
    switch (actor->state.b[2]) {
    case G4_CROUCH_INIT:
        actor->anim_state = G4_ANIM_CROUCH_DOWN;
        actor->state.b[2] = G4_CROUCH_DOWN;
        actor->ai_flags &= ~G4_AI_FLG_HIT_LANDED;
    case G4_CROUCH_DOWN:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5) != 0) {
            actor->state.b[2] = G4_CROUCH_HOLD;
            actor->anim_state = G4_ANIM_CROUCH_HOLD;
            actor->timer_a = G4_COOLDOWN_MED;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G4_CROUCH_HOLD:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5);
        actor_apply_local_vel_xz(actor, 0);
        if (--actor->timer_a == -1) {
            actor->state.b[2] = G4_CROUCH_LAUNCH;
            if (actor_calc_turn_step_xz(actor, ((BirkinG4CrouchLeapGameState *)g_game_state)->player_pos_x, ((BirkinG4CrouchLeapGameState *)g_game_state)->player_pos_z, ANGLE_90) != 0) {
                actor->state.w = G4_RTN_EVADE_HOP;
                actor->followup_mode = G4_EVADE_DIR_BACK;
            }
        }
        break;
    case G4_CROUCH_LAUNCH:
        actor->anim_state = G4_ANIM_CROUCH_LAUNCH;
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        actor->jump_gravity = 0;
        actor_turn_toward_xz(actor, ((BirkinG4CrouchLeapGameState *)g_game_state)->player_pos_x, ((BirkinG4CrouchLeapGameState *)g_game_state)->player_pos_z, G4_TURN_SLOW);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_EIGHTH);
        actor->state.w = G4_RTN_LEAP_POUNCE_WINDUP;
        actor->phase_a = 0;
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
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5);
        if (actor->event_flags & 1) {
            actor->routine.state.step = G4_INTRO_DROP_START;
            F5_PTR_GET(actor->shadow_slot, BirkinShadowSlot)->mode_flag = 7;
            actor->form_flags &= G4_FORM_FLG_HIDDEN_CLR;
        }
        actor->vel_x.s = 0;
        actor->vel_y.s = 0;
        actor->vel_z = 0;
        actor->timer_a.s = 0;
        actor->floor_no = 0;
        break;
    case G4_INTRO_DROP_START:
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5);
    case G4_INTRO_FALLING:
        actor->vel_y.s = (s16)((actor->vel_y.u + G4_INTRO_GRAVITY_STEP) - actor->timer_a.u);
        actor->pos_y += actor->vel_y.s;
        actor->timer_a.s -= 1;
        if (actor->floor_y < actor->pos_y) {
            actor->pos_y = actor->floor_y;
            actor->routine.state.step = G4_INTRO_LAND;
            actor->anim.word = G4_ANIM_INTRO_LAND;
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        }
        break;
    case G4_INTRO_LAND:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_QUARTER);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G4_INTRO_ROAR_INIT:
        actor->anim.word = G4_ANIM_ROAR_SHORT;
        actor->routine.state.step = G4_INTRO_ROAR_PLAY;
    case G4_INTRO_ROAR_PLAY:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_EIGHTH);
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

void birkin_g4_bite_lunge(BirkinG4BiteLungeWork *actor, s32 anim_a, s32 anim_b) {
    BirkinG4Vec3s hit_ofs;
    u8 side;
    u8 *pos0;
    u8 *pos1;
    u8 *pos2;

    switch (actor->state.b.phase) {
        case G4_BITE_INIT:
            actor->anim_state = G4_ANIM_BITE_LUNGE;
            actor->state.b.phase = G4_BITE_LUNGE;
            actor->phase_b = 0;
            actor->phase_a = 0;
            actor->timer_a = 0;
        case G4_BITE_LUNGE:
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
            if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5) != 0) {
                actor->state.word = G4_RTN_BEAST_PROWL;
                actor->attack_cooldown = G4_COOLDOWN_SHORT;
                if (actor->ai_flags & G4_AI_FLG_HIT_LANDED) {
                    actor->attack_cooldown = (actor_rand_u8() & BIT_MASK_4) + G4_COOLDOWN_SHORT;
                    actor->charge_cooldown = G4_COOLDOWN_LONG;
                    if ((actor_rand_u8() & 1) && actor->dist_to_player < G4_DIST_BITE_EVADE_MAX && actor->jump_stage >= 2) {
                        actor->state.word = G4_RTN_EVADE_HOP;
                        actor->followup_mode = (actor_rand_u8() & 1) + 3;
                    }
                }
            }
            if (*F5_PTR_GET(actor->anim_flags_ptr, u32) & G4_ANIM_FLG_HIT_WINDOW) {
                actor_turn_toward_xz(actor, ((BirkinG4BiteLungeGameState *)g_game_state)->player_pos_x.w, ((BirkinG4BiteLungeGameState *)g_game_state)->player_pos_z.w, G4_TURN_SLOW);
                pos0 = F5_PTR_GET(actor->parts, u8) + G4_PART_MTX_OFS(G4_PART_JAW_CHEST);
                hit_ofs.vx = G4_CHARGE_HIT_OFS_X;
                hit_ofs.vy = 0;
                hit_ofs.vz = 0;
                if (actor_offset_within_xz_dist(pos0, &g_player_pos, G4_CHARGE_HIT_RAD, &hit_ofs) != 0 &&
                    ((BirkinG4BiteLungeGameState *)g_game_state)->player_grab_flags == 0) {
                    s32 ang = ((((BirkinG4BiteLungeGameState *)g_game_state)->player_yaw - (s16)(actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, ((BirkinG4BiteLungeGameState *)g_game_state)->player_pos_x.h.lo, ((BirkinG4BiteLungeGameState *)g_game_state)->player_pos_z.h.lo) - ANGLE_90)) + ANGLE_90) & ANGLE_MASK;
                    side = (ang < ANGLE_180);
                    if (actor->phase_a != 0) {
                        side ^= 1;
                    }
                    if (pl_apply_damage(G4_CHARGE_DMG, 0) != 2) {
                        g_player_state_word = ((side | 2) << 16) + RE2_RTN_DAMAGE_0;
                    } else {
                        g_player_state_word = RE2_RTN_DEAD_0;
                        actor->damage_cnt |= S8_SIGN_BIT;
                    }
                    F5_PTR_SET(((BirkinG4BiteLungeGameState *)g_game_state)->grabber_work, BirkinG4BiteLungeWork, actor);
                    ((BirkinG4BiteLungeGameState *)g_game_state)->player_grab_flags |= S8_SIGN_BIT;
                    actor->phase_b = 6;
                    actor->timer_a = actor->phase_a;
                    sndmgr_queue_actor_sfx(6, actor);
                    pad_rumble_add_small(8, 0);
                    pad_rumble_add_large(5, G4_RUMBLE_AMP_MED, 4);
                }
            }
            if (actor->phase_b != 0) {
                actor->phase_b--;
                hit_ofs.vx = G4_BLOOD_OFS_X_A;
                hit_ofs.vy = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
                hit_ofs.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
                pos1 = F5_PTR_GET(actor->parts, u8);
                pos1 += G4_PART_MTX_OFS(G4_PART_JAW_CHEST);
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_SCALE_BASE, actor->yaw, pos1, &hit_ofs);
                hit_ofs.vx = G4_BLOOD_OFS_X_B;
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G4_ESP_BLOOD_HEAVY_A, actor->yaw, pos1, &hit_ofs);
                pos2 = F5_PTR_GET(((BirkinG4BiteLungeGameState *)g_game_state)->player_parts, u8);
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
        actor_turn_toward_xz(actor, ((BirkinG4MaulGameState *)g_game_state)->s18000.player_pos_x, ((BirkinG4MaulGameState *)g_game_state)->s18000.player_pos_z, ANGLE_180);
        F5_PTR_SET(((BirkinG4MaulGameState *)g_game_state)->s18000.grabber_work, void, actor);
        actor_sync_grapple_origin(&g_player_actor, anim_a, anim_b, 0);
        g_player_state_word = G4_PL_RTN_GRABBED;
        actor->phase_b.u = 0;
        dmg = G4_MAUL_DMG_BASE;
        if (((BirkinG4MaulGameState *)g_game_state)->s18000.player_life >= G4_MAUL_LIFE_THRESH) {
            dmg = ((BirkinG4MaulGameState *)g_game_state)->s18000.player_life - G4_MAUL_LIFE_LEAVE;
        }
        if (pl_apply_damage(dmg, 0) == 2) {
            g_player_state_word = G4_PL_RTN_MAUL_DEATH;
            actor->damage_cnt |= S8_SIGN_BIT;
            ((BirkinG4MaulGameState *)g_game_state)->s18000.player_flags |= G4_PL_FLG_DEATH_CAM;
            actor->phase_b.u = 1;
        }
        ((BirkinG4MaulGameState *)g_game_state)->s18000.player_grapple_anim_a = actor->grapple_anim_a;
        ((BirkinG4MaulGameState *)g_game_state)->s18000.player_grapple_anim_b = actor->grapple_anim_b;
        ((BirkinG4MaulGameState *)g_game_state)->s18000.player_grab_flags |= S8_SIGN_BIT;
        actor->damage_cnt |= S8_SIGN_BIT;
        actor->flags |= G4_FLG_MAUL_LOCK;
        ((BirkinG4MaulGameState *)g_game_state)->s18000.player_actor_hdr |= G4_FLG_MAUL_LOCK;
        ((BirkinG4MaulGameState *)g_game_state)->s18000.player_timer = actor->yaw.u + ANGLE_180;
        pad_rumble_add_large(G4_RUMBLE_DUR_MAUL_INIT, G4_RUMBLE_AMP_MAUL_INIT, 0);
        /* fallthrough */
    case G4_MAUL_LOOP:
        ((BirkinG4MaulGameState *)g_game_state)->s18000.player_anim_a = actor->grapple_x;
        ((BirkinG4MaulGameState *)g_game_state)->s18000.player_anim_b = actor->grapple_z;
        actor_apply_grapple_offset(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_EIGHTH) != 0) {
            actor->routine.s = G4_RTN_BEAST_PROWL;
            actor->attack_cooldown.u = G4_COOLDOWN_MAUL;
            actor->charge_cooldown.u = G4_COOLDOWN_MAUL;
            actor->roar_cooldown.u = G4_COOLDOWN_MAUL;
            if (actor->phase_b.u & 1) {
                actor->attack_cooldown.u = G4_COOLDOWN_MAUL_KILL;
                actor->charge_cooldown.u = G4_COOLDOWN_MAUL_KILL;
            }
            actor->damage_cnt &= BIT_MASK_7;
            actor->flags &= ~G4_FLG_MAUL_LOCK;
        }
        if (actor->anim.parts.frame == 8) {
            sv.vx = G4_BLOOD_OFS_X_A;
            sv.vy = ANGLE_22_5;
            sv.vz = 0;
            p = F5_PTR_GET(actor->parts, BirkinPartWork);
            p = ((BirkinPartWork *)p)[G4_PART_JAW_CHEST].world_mtx;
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
            BirkinPartWork *q = F5_PTR_GET(actor->parts, BirkinPartWork);
            q[G4_PART_JAW_CHEST].flags |= S8_SIGN_BIT;
            q = &q[G4_PART_JAW_CHEST];
            q->stain_timer = G4_MAUL_STAIN_TIMER;
            q->stain_color = G4_MAUL_STAIN_COLOR;
            sv.vx = G4_BLOOD_OFS_X_MAUL_A - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vy = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
            p = F5_PTR_GET(actor->parts, BirkinPartWork);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 2) + G4_ESP_SCALE_HUGE, actor->yaw.s, ((BirkinPartWork *)p)[G4_PART_JAW_CHEST].world_mtx, &sv);
        }
        if (actor->anim.parts.frame >= 9) {
            sv.vx = G4_BLOOD_OFS_X_MAUL_A - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vy = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vz = ANGLE_22_5 - ((actor_rand_u8() & BYTE_MASK) * 2);
            p = F5_PTR_GET(actor->parts, BirkinPartWork);
            p = ((BirkinPartWork *)p)[G4_PART_JAW_CHEST].world_mtx;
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
        actor->jump_stage = 0;
        actor->jump_timer = 0;
        actor->ai_flags &= ~G4_AI_FLG_HIT_LANDED;
        pad_rumble_add_large(8, G4_RUMBLE_AMP_LIGHT, G4_RUMBLE_DELAY_15);
    case G4_CRATE_WINDUP:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        actor_turn_toward_xz(actor, tx, tz, G4_TURN_SLOW);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_EIGHTH);
        if (actor->anim.parts.frame == G4_LEAP_TAKEOFF_FRAME) {
            actor->routine.state.step = G4_CRATE_TAKEOFF;
            actor->vel_y.s = G4_CRATE_JUMP_VEL_Y_UP;
            actor->phase_b.s = G4_CRATE_JUMP_STEPS_UP;
            if (actor->routine.state.sub == G4_SUB_CRATE_JUMP_NEXT) {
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
        actor->routine.state.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_EIGHTH);
        actor->pos_y += actor->vel_y.s;
        actor->vel_y.s = actor->vel_y.u + G4_LEAP_GRAVITY_STEP - actor->jump_gravity.u;
        actor->jump_gravity.s += 2;
        break;
    case G4_CRATE_APEX_INIT:
        actor->anim.word = G4_ANIM_LEAP_APEX;
        actor->routine.state.step = G4_CRATE_AIRBORNE;
    case G4_CRATE_AIRBORNE:
        actor_turn_toward_xz(actor, ((BirkinG4CrateJumpGameState *)g_game_state)->s18000.player_pos_x, ((BirkinG4CrateJumpGameState *)g_game_state)->s18000.player_pos_z, G4_TURN_MED);
        if (actor->ai_flags & G4_AI_FLG_FALLING) {
            actor_turn_toward_xz(actor, ((BirkinG4CrateJumpGameState *)g_game_state)->s18000.player_pos_x, ((BirkinG4CrateJumpGameState *)g_game_state)->s18000.player_pos_z, G4_TURN_MED);
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), ANGLE_22_5);
        actor->pos_y += actor->vel_y.s;
        actor->vel_y.s = actor->vel_y.u + G4_LEAP_GRAVITY_STEP - actor->jump_gravity.u;
        actor->jump_gravity.s += 2;
        if (actor->vel_y.s > 0 && !(actor->ai_flags & G4_AI_FLG_FALLING)) {
            actor->ai_flags |= G4_AI_FLG_FALLING;
            actor->anim.word = G4_ANIM_LEAP_FALL;
        }
        actor->pos_x.full += actor->vel_x.s;
        actor->pos_z.full += actor->vel_z;
        col_check_actor_bg(actor, FX_QUARTER);
        actor->pos_x.full -= actor->vel_x.s;
        actor->pos_z.full -= actor->vel_z;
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
            actor->floor_no = 2;
        }
        if (actor->pos_y >= G4_CRATE_FLOOR_DROP_Y) {
            actor->floor_no = 0;
        }
        break;
    }

    if (actor->phase_b.s != 0) {
        s32 dx = tx - actor->pos_x.full;
        s32 dz = tz - actor->pos_z.full;
        launch_vel.vx = gte_sqrt_u32(dx * dx + dz * dz) / actor->phase_b.s;
        launch_vel.vy = actor->vel_y.u;
        launch_vel.vz = 0;
        birkin_g4_set_launch_vel(actor, (s16)actor_atan2_xz(actor->pos_x.half.lo, actor->pos_z.half.lo, tx, tz), &launch_vel);
        actor->pos_x.full += actor->vel_x.s;
        actor->pos_z.full += actor->vel_z;
        actor->phase_b.s -= 1;
    }
}

void birkin_g4_stain_claw_blood(void *actor, s32 claw_side) {
    BirkinG4Work *work = actor;
    BirkinPartWork *part;

    part = &F5_PTR_GET(work->parts, BirkinPartWork)[G4_PART_R_CLAW_TIP - (claw_side * 5)];
    part->stain_timer = G4_CLAW_STAIN_TIMER;
    part->stain_color = G4_CLAW_STAIN_COLOR;
    part->flags |= S8_SIGN_BIT;
}

void birkin_g4_fx_flame_hit(void *actor) {
    BirkinG4Work *work = actor;
    BirkinPartWork *parts;

    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_XL) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_JAW_CHEST].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_ROOT].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[5].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[1].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[15].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[12].world_mtx, 0);
}

void birkin_g4_fx_acid_hit(void *actor) {
    BirkinG4Work *work = actor;
    BirkinPartWork *parts;

    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_XL) | G4_ESP_BANK_ACID, work->yaw.s, parts[G4_PART_JAW_CHEST].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_ACID, work->yaw.s, parts[G4_PART_ROOT].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, work->yaw.s, parts[5].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, work->yaw.s, parts[G4_PART_HEAD_AIM].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, work->yaw.s, parts[16].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, work->yaw.s, parts[1].world_mtx, 0);
}

void birkin_g4_fx_grenade_hit(void *actor) {
    BirkinG4Work *work = actor;
    BirkinPartWork *parts;

    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_XL) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_JAW_CHEST].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_XXL) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_ROOT].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[15].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_FLAME, work->yaw.s, parts[5].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, work->yaw.s, parts[2].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_SMALL) | G4_ESP_BANK_ACID, work->yaw.s, parts[G4_PART_ROOT].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_TINY) | G4_ESP_BANK_ACID, work->yaw.s, parts[15].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_TINY) | G4_ESP_BANK_ACID, work->yaw.s, parts[4].world_mtx, 0);
}

void birkin_g4_fx_heavy_explosive_hit(void *actor) {
    BirkinG4Work *work = actor;
    BirkinPartWork *parts;

    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_D) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_JAW_CHEST].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_C) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_ROOT].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_A) | G4_ESP_BANK_FLAME, work->yaw.s, parts[15].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_B) | G4_ESP_BANK_FLAME, work->yaw.s, parts[5].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_B) | G4_ESP_BANK_FLAME, work->yaw.s, parts[1].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_B) | G4_ESP_BANK_FLAME, work->yaw.s, parts[11].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_C) | G4_ESP_BANK_FLAME, work->yaw.s, parts[G4_PART_HEAD_AIM].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_B) | G4_ESP_BANK_FLAME, work->yaw.s, parts[23].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BLAST_B) | G4_ESP_BANK_FLAME, work->yaw.s, parts[20].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_ACID, work->yaw.s, parts[2].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_ACID, work->yaw.s, parts[G4_PART_ROOT].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_ACID, work->yaw.s, parts[15].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_ACID, work->yaw.s, parts[4].world_mtx, 0);
    parts = F5_PTR_GET(work->parts, BirkinPartWork);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_HUGE) | G4_ESP_BANK_ACID, work->yaw.s, parts[G4_PART_HEAD_AIM].world_mtx, 0);
}

void birkin_g4_fx_rocket_hit(BirkinG4RocketFxWork *actor) {
    SVECTOR pos;
    u8 *p;
    u8 *q;

    p = F5_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = G4_ESP_ROCKET_TOP_VY_BASE - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XL) | G4_ESP_BANK_ROCKET, actor->yaw, p + G4_PART_MTX_OFS(G4_PART_HEAD_AIM), &pos);

    p = F5_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XL) | G4_ESP_BANK_ROCKET, actor->yaw, p + G4_PART_MTX_OFS(G4_PART_HEAD_AIM), &pos);

    p = F5_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XXL) | G4_ESP_BANK_ROCKET, actor->yaw, p + G4_PART_MTX_OFS(G4_PART_ROOT), &pos);

    p = F5_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XXL) | G4_ESP_BANK_ROCKET, actor->yaw, p + G4_PART_MTX_OFS(1), &pos);

    p = F5_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_LARGE) | G4_ESP_BANK_ROCKET, actor->yaw, p + G4_PART_MTX_OFS(G4_PART_L_SHOULDER), &pos);

    p = F5_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_LARGE) | G4_ESP_BANK_ROCKET, actor->yaw, p + G4_PART_MTX_OFS(G4_PART_L_ARM), &pos);

    p = F5_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_LARGE) | G4_ESP_BANK_ROCKET, actor->yaw, p + G4_PART_MTX_OFS(G4_PART_JAW_CHEST), &pos);

    p = F5_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_LARGE) | G4_ESP_BANK_ROCKET, actor->yaw, p + G4_PART_MTX_OFS(4), &pos);

    p = F5_PTR_GET(actor->parts, u8);
    pos.vx = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vy = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    pos.vz = ANGLE_11_25 - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_LARGE) | G4_ESP_BANK_ROCKET, actor->yaw, p + G4_PART_MTX_OFS(G4_PART_R_SHOULDER), &pos);

    q = F5_PTR_GET(actor->parts, u8);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, actor->yaw, q + G4_PART_MTX_OFS(1), NULL);
    q = F5_PTR_GET(actor->parts, u8);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, actor->yaw, q + G4_PART_MTX_OFS(G4_PART_L_SHOULDER), NULL);
    q = F5_PTR_GET(actor->parts, u8);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SCALE_BASE) | G4_ESP_BANK_ACID, actor->yaw, q + G4_PART_MTX_OFS(4), NULL);
}

void birkin_g4_update_blood_spray(BirkinG4BloodWork *actor) {
    SVECTOR sv1;
    SVECTOR sv2;
    SVECTOR sv3;
    MATRIX mat;
    u16 ang;

    switch (actor->blood_spray_state) {
    case G4_BLOOD_IDLE:
        break;
    case G4_BLOOD_START:
        actor->blood_spray_state = G4_BLOOD_SPRAY;
        actor->blood_spray_timer = 0;
        actor->blood_spray_yaw = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, ((BirkinG4BloodGameState *)g_game_state)->s18000.player_pos_x_lo, ((BirkinG4BloodGameState *)g_game_state)->s18000.player_pos_z_lo);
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
            BirkinPartWork *parts = (BirkinPartWork *)F5_PTR_GET(actor->parts, u8);
            sv1.vx = actor->pos_x_lo + sv2.vx;
            sv1.vy = parts[G4_PART_TORSO_LOWER].world_y.half.lo + sv2.vy;
            sv1.vz = actor->pos_z_lo + sv2.vz;
        }
        esp_spawn_basic(((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)) | G4_ESP_VARIANT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_timer++;
        sv1.vx = (actor->pos_x_lo + sv2.vx + sv3.vx) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        sv1.vz = (actor->pos_z_lo + sv2.vz + sv3.vz) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)), (s16)ang, &k_gte_identity_mtx, &sv1);

        if (actor->blood_spray_timer == 1) {
            esp_spawn_basic(G4_ESP_BLOOD_SPRAY_BIG, (s16)(ang + ANGLE_180), &k_gte_identity_mtx, &sv1);
            esp_spawn_basic(G4_ESP_BLOOD_SPRAY_MED, (s16)(ang + ANGLE_180), &k_gte_identity_mtx, &sv1);
        }

        actor->blood_spray_timer++;
        sv1.vx = actor->pos_x_lo + sv2.vx + ((u16)sv3.vx << 1);
        sv1.vz = actor->pos_z_lo + sv2.vz + ((u16)sv3.vz << 1);
        esp_spawn_basic(((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)) | G4_ESP_VARIANT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_timer++;
        sv1.vx = (actor->pos_x_lo + sv2.vx + sv3.vx * 3) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        sv1.vz = (actor->pos_z_lo + sv2.vz + sv3.vz * 3) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)), (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_timer++;
        sv1.vx = actor->pos_x_lo + sv2.vx + ((u16)sv3.vx << 2);
        sv1.vz = actor->pos_z_lo + sv2.vz + ((u16)sv3.vz << 2);
        esp_spawn_basic(((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)) | G4_ESP_VARIANT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_timer++;
        sv1.vx = (actor->pos_x_lo + sv2.vx + sv3.vx * 5) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        sv1.vz = (actor->pos_z_lo + sv2.vz + sv3.vz * 5) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)), (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_timer++;
        sv1.vx = actor->pos_x_lo + sv2.vx + sv3.vx * 6;
        sv1.vz = actor->pos_z_lo + sv2.vz + sv3.vz * 6;
        esp_spawn_basic(((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_STEP)) - (actor_rand_u8() & BYTE_MASK)) | G4_ESP_VARIANT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);

        actor->blood_spray_timer++;
        sv1.vx = (actor->pos_x_lo + sv2.vx + sv3.vx * 7) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        sv1.vz = (actor->pos_z_lo + sv2.vz + sv3.vz * 7) - ((actor_rand_u8() & BYTE_MASK) - ANGLE_11_25);
        esp_spawn_basic(((1 - (actor_rand_u8() & 1)) << 16) | ((G4_ESP_BLOOD_SPRAY_BASE - (actor->blood_spray_timer * G4_ESP_BLOOD_SPRAY_END_STEP)) - (actor_rand_u8() & BYTE_MASK)), (s16)ang, &k_gte_identity_mtx, &sv1);

        if (actor->blood_spray_timer++ >= G4_BLOOD_SPRAY_MAX_TICKS) {
            actor->blood_spray_state = 0;
        }
        break;
    }
}

void birkin_g4_damage_dispatch(BirkinG4Work *actor) {
    u32 idx = actor->form_flags & 1;
    F5_FPTR_GET(k_birkin_g4_damage_form_tbl[idx], BirkinG4VoidFn)();
}

void birkin_g4_biped_damage(BirkinG4Work *actor, s32 anim_a, s32 anim_b) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    u16 ang;
    BirkinPartWork *p;

    if (actor->routine.state.step == 0) {
        p = &F5_PTR_GET(actor->parts, BirkinPartWork)[G4_PART_TORSO_LOWER];
        ang = actor_atan2_xz(actor->pos_x.half.lo, actor->pos_z.half.lo, ((BirkinG4DamageGameState *)g_game_state)->s18000.player_pos_x_lo, ((BirkinG4DamageGameState *)g_game_state)->s18000.player_pos_z_lo);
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
        sv1.vx += p->world_x.half.lo;
        sv1.vy += p->world_y.half.lo;
        sv1.vz += p->world_z.half.lo;

        gte_apply_matrix_sv_asm(&mat, &sv2, &sv2);
        sv2.vx += p->world_x.half.lo;
        sv2.vy += p->world_y.half.lo;
        sv2.vz += p->world_z.half.lo;

        if (actor->routine.state.sub != WPN_FLAMETHROWER && actor->routine.state.sub != WPN_BOWGUN) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XL) | G4_ESP_VARIANT_BIT, (s16)ang, &k_gte_identity_mtx, &sv1);
            sv1.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G4_TURN_FAST;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XL, (s16)ang, &k_gte_identity_mtx, &sv1);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XL, (s16)ang, &k_gte_identity_mtx, &sv2);
            sv1.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G4_TURN_FAST;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SCALE_XL, (s16)ang, &k_gte_identity_mtx, &sv2);
            if (actor->routine.state.sub != WPN_KNIFE) {
                sndmgr_queue_actor_sfx(2, actor);
            }
        }
        if (actor->routine.state.sub == WPN_MAGNUM || actor->routine.state.sub == WPN_MAGNUM_CUSTOM) {
            actor->heavy_hit_flag = 1;
        }
        if (actor->hit_zone < 3) {
            if (actor->routine.state.sub == WPN_GRENADE_EXPL) {
                birkin_g4_fx_grenade_hit(actor);
            }
            if (actor->routine.state.sub == WPN_ROCKET_LAUNCHER) {
                birkin_g4_fx_heavy_explosive_hit(actor);
            }
            if (actor->routine.state.sub == WPN_GRENADE_FLAME) {
                birkin_g4_fx_flame_hit(actor);
            }
            if (actor->routine.state.sub == WPN_GRENADE_ACID) {
                birkin_g4_fx_acid_hit(actor);
            }
        }
        if (actor->routine.state.sub == WPN_SPARK_SHOT) {
            birkin_g4_fx_rocket_hit((BirkinG4RocketFxWork *)actor);
        }
        if (actor->ai_flags & G4_AI_FLG_FLINCHING) {
            actor->routine.s = actor->saved_routine;
            birkin_g4_biped_flinch(actor, anim_a, anim_b);
            return;
        }
        actor->flinch_meter += k_birkin_g4_flinch_weight_tbl[actor->routine.state.sub - 1];
        if (!(actor->ai_flags & G4_AI_FLG_FLINCH_ACTIVE)) {
            actor->ai_flags |= G4_AI_FLG_FLINCH_ACTIVE;
            actor->flinch_decay_timer.s = G4_COOLDOWN_SHORT;
        }
        if (actor->flinch_meter < G4_FLINCH_METER_THRESH) {
            actor->routine.s = actor->saved_routine;
            birkin_g4_ai_dispatch(actor, anim_a, anim_b);
            return;
        }
        actor->flinch_meter = 0;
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
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_EIGHTH) != 0) {
            actor->routine.s = RE2_RTN_MOVE_1;
            actor->damage_cnt &= BIT_MASK_7;
            actor->ai_flags &= G4_AI_FLG_FLINCHING_CLR;
        }
        return;
    }
}

void birkin_g4_beast_damage(BirkinG4BeastDmgWork *actor, s32 anim_a, s32 anim_b) {
    SVECTOR v1;
    SVECTOR v2;
    BirkinG4RawMtx32 mat;
    BirkinG4BeastDmgPart *p;
    u16 ang;

    if (actor->state.b.b2 == 0) {
        p = &F5_PTR_GET(actor->parts, BirkinG4BeastDmgPart)[G4_PART_JAW_CHEST];
        ang = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, ((BirkinG4DamageGameState *)g_game_state)->s18000.player_pos_x_lo, ((BirkinG4DamageGameState *)g_game_state)->s18000.player_pos_z_lo);
        v1.vx = 0;
        v1.vy = ang;
        v1.vz = 0;
        gte_rot_matrix_yxz(&v1, &mat);
        v1.vx = G4_DMG_BLOOD_OFS_X;
        v1.vy = G4_DMG_BLOOD_OFS_Y;
        v2.vx = actor->vel_x * 4 + G4_DMG_BLOOD_VEL_BASE;
        v2.vy = 0;
        v2.vz = 0;
        if ((u8)(actor->hit_zone % 3) == 0) {
            v1.vx = G4_DMG_BLOOD_LOW_X;
            v1.vy = G4_DMG_BLOOD_LOW_Y_A;
            v2.vx = actor->vel_x * 2 + G4_DMG_BLOOD_LOW_X;
            v2.vy = G4_DMG_BLOOD_LOW_Y_B;
        }
        gte_apply_matrix_sv_asm(&mat, &v1, &v1);
        v1.vx += p->world_x_lo;
        v1.vy += p->world_y_lo;
        v1.vz += p->world_z_lo;
        gte_apply_matrix_sv_asm(&mat, &v2, &v2);
        v2.vx += p->world_x_lo;
        v2.vy += p->world_y_lo;
        v2.vz += p->world_z_lo;
        if (actor->state.b.b1 != WPN_FLAMETHROWER && actor->state.b.b1 != WPN_BOWGUN) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 3) + G4_ESP_SCALE_XL) | G4_ESP_VARIANT_BIT, (s16)ang, &k_gte_identity_mtx, &v1);
            v1.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G4_TURN_FAST;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 3) + G4_ESP_SCALE_XL, (s16)ang, &k_gte_identity_mtx, &v1);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 3) + G4_ESP_SCALE_XL, (s16)ang, &k_gte_identity_mtx, &v2);
            v1.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G4_TURN_FAST;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 3) + G4_ESP_SCALE_XL, (s16)ang, &k_gte_identity_mtx, &v2);
            if (actor->state.b.b1 != WPN_KNIFE) {
                sndmgr_queue_actor_sfx(G4_SFX_DAMAGE_HIT, actor);
            }
        }
        if (actor->state.b.b1 == WPN_MAGNUM || actor->state.b.b1 == WPN_MAGNUM_CUSTOM) {
            actor->heavy_hit_flag = 1;
        }
        if (actor->hit_zone < 3) {
            if (actor->state.b.b1 == WPN_GRENADE_EXPL) {
                birkin_g4_fx_grenade_hit(actor);
            }
            if (actor->state.b.b1 == WPN_ROCKET_LAUNCHER) {
                birkin_g4_fx_heavy_explosive_hit(actor);
            }
            if (actor->state.b.b1 == WPN_GRENADE_FLAME) {
                birkin_g4_fx_flame_hit(actor);
            }
            if (actor->state.b.b1 == WPN_GRENADE_ACID) {
                birkin_g4_fx_acid_hit(actor);
            }
        }
        if (actor->state.b.b1 == WPN_SPARK_SHOT) {
            birkin_g4_fx_rocket_hit((BirkinG4RocketFxWork *)actor);
        }
        actor->flinch_meter += k_birkin_g4_flinch_weight_tbl[actor->state.b.b1 - 1];
        if (!(actor->ai_flags & G4_AI_FLG_FLINCH_ACTIVE)) {
            actor->ai_flags |= G4_AI_FLG_FLINCH_ACTIVE;
            actor->flinch_decay_timer = G4_COOLDOWN_SHORT;
        }
        actor->jump_timer += G4_DMG_JUMP_TIMER_BONUS;
        actor->state.w = actor->saved_routine;
        if (actor->special_cooldown == 0 && actor->pos_y == 0 && !(actor_rand_u8() & 3)) {
            if (!(actor->ai_flags & G4_AI_FLG_LEAP_COMMIT)) {
                actor->state.w = G4_RTN_EVADE_HOP;
                actor->followup_mode = G4_EVADE_DIR_DIAG_FRONT;
                if (!(actor_rand_u8() & 3)) {
                    actor->followup_mode = G4_EVADE_DIR_BACK;
                }
                if (!(actor_rand_u8() & 3)) {
                    actor->state.w = G4_RTN_LEAP_POUNCE;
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
