/* enemies/em_birkin_g5.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Birkin G5 routine words, animation IDs, and step rates */
#define G5_RTN_IDLE                 RE2_RTN_MOVE_0
#define G5_RTN_ADVANCE              RE2_RTN_MOVE_1
#define G5_RTN_RETREAT              RE2_BE4(0x01030000)
#define G5_RTN_DEVOUR               RE2_BE4(0x01040000)
#define G5_RTN_DEAD                 RE2_RTN_DEAD_0
#define G5_PL_RTN_DAMAGE_KB         RE2_BE4(0x02020000)
#define G5_PL_RTN_GRAPPLED          RE2_BE4(0x06000000)
#define G5_TENT_RTN_SLAM            RE2_BE4(0x01090000)
#define G5_TENT_RTN_SWAY            RE2_BE4(0x010A0000)
#define G5_TENT_RTN_FLICK           RE2_BE4(0x010A0400)
#define G5_TENT_CMD_READY           0x601
#define G5_TENT_CMD_PULL            0xB01
#define G5_TENT_CMD_DEATH_THRASH    0xE01
#define G5_TENT_CMD_PUSH            0x70B01
#define G5_TENT_CMD_RELEASE         0x90B01

#define G5_ANIM_IDLE                RE2_BE4(0x1F00)
#define G5_ANIM_INTRO_EMERGE_A      RE2_BE4(0x01001F00)
#define G5_ANIM_CRAWL_RECOVER       RE2_BE4(0x02001F00)
#define G5_ANIM_INTRO_ROAR          RE2_BE4(0x03001F00)
#define G5_ANIM_INTRO_EMERGE_B      RE2_BE4(0x04001F00)
#define G5_ANIM_CRAWL_PULL          RE2_BE4(0x05001F00)
#define G5_ANIM_DEATH_A             RE2_BE4(0x06001F00)
#define G5_ANIM_DEATH_B             RE2_BE4(0x07001F00)
#define G5_ANIM_FLINCH              RE2_BE4(0x08001F00)
#define G5_ANIM_DEATH_SLUMP         RE2_BE4(0x0A001F00)
#define G5_ANIM_DEVOUR_GRAB         RE2_BE4(0x09000700)
#define G5_ANIM_DEVOUR_CHEW         RE2_BE4(0x02000700)
#define G5_ANIM_PL_DEVOUR_START     RE2_BE4(0x700)

#define G5_ANIM_STEP_SLOW           0x80
#define G5_ANIM_STEP_INIT           0x100
#define G5_ANIM_STEP_FAST           0x200

/* Status, system, and actor flags */
#define G5_GAME_STATUS_PAUSE        0x20000000
#define G5_SYSFLG_ARRANGE           0x20
#define G5_SYSFLG_DEVOUR_CAM        0x100
#define G5_PL_STATUS_DEVOUR         0x40
#define G5_PL_STATUS_LOCK           0x80
#define G5_SHADOW_RENDER_DEVOUR     0x1002
#define G5_BE_FLG_INIT              0x0C000000
#define G5_BE_FLG_GRAPPLE           0x1000
#define G5_PART_BE_SKIN_OVERLAY     0x4000
#define G5_PART_FLG_SCALE_EN        0x400
#define G5_PART_TINT_DEFAULT        0x808080FF
#define G5_BOSS_FLG_CLEAR_BUSY      0xFFFD
#define G5_BLOOD_FLG_CLEAR_FLINCH   0xFFFE
#define G5_RUMBLE_FLG_CLEAR         0xFE
#define G5_SHADOW_SIZE_PACK         0x0FA00FA0
#define G5_ACTOR_ID_BASE            0x10
#define G5_PARTS_JAW_WORLD_OFF      0x618
#define G5_PARTS_ROOT_WORLD_OFF     0x38
#define G5_PARTS_PART1_WORLD_OFF    0x1B0

/* Stats, collision geometry, part offsets, and AI thresholds */
#define G5_HP_NORMAL                600
#define G5_HP_ARRANGE               400
#define G5_ANIM_AUX_INIT            0x7E
#define G5_HEAD_IK_OFS              0xD4
#define G5_INIT_PLAYER_DIST         30000
#define G5_COL_Z_MIN                0x7D0
#define G5_COL_HEIGHT_HALF          0x5DC
#define G5_COL_EXTENT               0x1770
#define G5_HIT_CYL_Z                0x898
#define G5_HIT_CYL_PARAM            0x514
#define G5_AI_DIST_INIT             0x1644

#define G5_PART2_TRANS_X            0x708
#define G5_PART2_TRANS_Y            0x1194
#define G5_PART3_TRANS_X            0x320
#define G5_PART3_TRANS_Y            0x1F4
#define G5_PART4_TRANS_X            0x6A2
#define G5_PART4_TRANS_Y            0x576
#define G5_PART5_TRANS_X            0x598
#define G5_PART5_TRANS_Y            0xA83
#define G5_PART5_TRANS_Z            0x3FF
#define G5_PART6_TRANS_X            0x596
#define G5_PART6_TRANS_Y            0x8EC
#define G5_PART6_TRANS_Z            0x81E

#define G5_POS_X_MIN                4000
#define G5_POS_X_ADV_BIAS           7000
#define G5_POS_X_FORCE_ADV          8000
#define G5_POS_X_DEVOUR_MIN         9000
#define G5_POS_X_RETREAT_BIAS       9001
#define G5_POS_X_RETREAT_MIN        10000
#define G5_POS_X_MAX                12000
#define G5_POS_X_LUNGE_CAP          12001
#define G5_DIST_DEVOUR_MAX          6000U
#define G5_DIST_CLOSE_MAX           7000U
#define G5_DIST_FAR_MIN             10001U
#define G5_DIST_FORCE_ADV           11001U
#define G5_IDLE_MIN_FRAMES          120
#define G5_IDLE_FORCE_ADV_DELAY     10
#define G5_EYE_TARGET_SPAN_U        15U
#define G5_CRAWL_PULL_TENT2_FRAME   10
#define G5_CRAWL_PULL_TENT3_FRAME   15
#define G5_CRAWL_PUSH_PAIR_A_FRAME  55
#define G5_CRAWL_PUSH_PAIR_B_FRAME  61
#define G5_CRAWL_PULL_SFX_FRAME     90
#define G5_CRAWL_RECOVER_END_FRAME  85
#define G5_CRAWL_REL_PAIR_A_FRAME   25
#define G5_CRAWL_REL_PAIR_B_FRAME   15
#define G5_INTRO_TENT0_TICK         10
#define G5_INTRO_TENT2_TICK         30
#define G5_INTRO_TENT3_TICK         40
#define G5_INTRO_SPAWN_END_TICK     90
#define G5_INTRO_ROAR_TENT_TICK     30
#define G5_INTRO_ROAR_END_TICK      90
#define G5_INTRO_SLAM_T0_TICK       20
#define G5_INTRO_SLAM_T1_TICK       40
#define G5_INTRO_SLAM_T2_TICK       45
#define G5_INTRO_SLAM_T3_TICK       56
#define G5_INTRO_SLAM_END_TICK      110
#define G5_INTRO_SWAY_T0_TICK       20
#define G5_INTRO_SWAY_T2_TICK       35
#define G5_INTRO_SWAY_T1_TICK       40
#define G5_INTRO_SWAY_T3_TICK       50
#define G5_INTRO_SWAY_END_TICK      110
#define G5_INTRO_READY_TICKS        60
#define G5_DEVOUR_GRAB_SFX_FRAME    10
#define G5_DEVOUR_BLOOD_START_FRAME 16
#define G5_DEVOUR_BLOOD_END_FRAME   30
#define G5_FLINCH_SFX_FRAME         15
#define G5_DEATH_PATH_SUBSTEPS      16
#define G5_DEATH_PATH_RESET_FRAME   60
#define G5_INTRO_START_X            (-9000)
#define G5_INTRO_START_Z            (-23400)
#define G5_INTRO_MORPH_SCALE_A      0x113F
#define G5_INTRO_MORPH_SCALE_B      0x227E
#define G5_RETREAT_PEAK_SPEED       50
#define G5_DEVOUR_DAMAGE            500
#define G5_DEVOUR_CHEW_FRAMES       150
#define G5_BITE_DAMAGE              40
#define G5_FLINCH_HEAVY_THRESH      11
#define G5_FLINCH_ACCUM_LIMIT       15
#define G5_FLINCH_DECAY_TICKS       15
#define G5_DEATH_RUMBLE_FRAMES      240
#define G5_DEATH_AGONY_B_FRAMES     250

/* Hit projection, death collapse, and tint fade constants */
#define G5_AIM_VX_THRESH            0x40
#define G5_HIT_PLANE_OFS_X          0xC6F
#define G5_HIT_Y_HIGH               0x2BC
#define G5_HIT_Y_MID                0x578
#define G5_HIT_Y_LOW                0x7D0
#define G5_HIT_Z_CLAMP_CHK          0x5013
#define G5_HIT_Z_MAX                0x5014
#define G5_HIT_Z_MIN                0x6590
#define G5_HIT_EYE_Z_MAX            0x57E4
#define G5_HIT_EYE_Z_MIN            0x5DBF
#define G5_HIT_BLOOD_PUSH_X         0x1F4

#define G5_TINT_DARK_R              0x30
#define G5_TINT_DARK_G              0x3000
#define G5_TINT_DARK_B              0x400000
#define G5_TINT_MASK_G              0xFF00
#define G5_TINT_MASK_B              0xFF0000
#define G5_TINT_STEP_G              0x100
#define G5_TINT_STEP_B              0x10000
#define G5_COLLAPSE_PHASE1          0x401
#define G5_COLLAPSE_PHASE2          0x801
#define G5_COLLAPSE_PHASE3          0xC01
#define G5_COLLAPSE_DONE            0x1001
#define G5_COLLAPSE_DROP_Y          0xB86
#define G5_COLLAPSE_STEP_PHASE0     16
#define G5_COLLAPSE_STEP_PHASE1     12

/* Jaw morph and bite lunge parameters */
#define G5_JAW_IDLE_TIMER_BASE      180
#define G5_JAW_IDLE_OPEN_SPD_MAX    0xA2
#define G5_JAW_IDLE_OPEN_MAX        8000
#define G5_JAW_IDLE_CLOSE_SPD_MAX   0xC0
#define G5_JAW_IDLE_CLOSE_MIN       0x224
#define G5_JAW_CLOSE_THRESH         6000
#define G5_JAW_WIDE_OPEN_MIN        0xFD0
#define G5_JAW_LUNGE_PEAK           0x15C5
#define G5_JAW_LUNGE_REACH_STEP     500
#define G5_JAW_LUNGE_REACH_MAX      0xE74
#define G5_JAW_LUNGE_REACH_CAP      0xE75
#define G5_JAW_LUNGE_HIT_OFS_X      900
#define G5_JAW_LUNGE_HIT_RAD        1500
#define G5_JAW_RETRACT_NEAR_RAD     3000
#define G5_JAW_LUNGE_ACCEL          0x100
#define G5_JAW_WINDUP_ACCEL         0x20
#define G5_JAW_HOLD_JITTER          0x40
#define G5_JAW_BITE_HOLD_TICKS      15
#define G5_JAW_LUNGE_RUMBLE_SPD     11
#define G5_BITE_BLOOD_DURATION      10
#define G5_JAW_RETRACT_REACH_STEP   15
#define G5_JAW_RETRACT_STEP         0x40
#define G5_JAW_RETRACT_NEAR_STEP    0x20
#define G5_JAW_RECOIL_VEL_INIT      0x24U
#define G5_JAW_RECOIL_STEPS_U       10U
#define G5_JAW_ROAR_TIMER_BASE      30
#define G5_JAW_ROAR_OPEN_MAX        0x2135
#define G5_JAW_ROAR_CLOSE_MIN       0x418
#define G5_JAW_ROAR_CURVE_TRIG      0x7FFU
#define G5_JAW_ROAR_SNAP_DOWN_STEP  0x858
#define G5_JAW_ROAR_SNAP_UP_STEP    0x2C8
#define G5_JAW_ROAR_CURVE_BASE      0x1F40
#define G5_JAW_ROAR_CURVE_SCALE     0x18
#define G5_JAW_ROAR_CURVE_LEN       110
#define G5_JAW_CHEW_OPEN_SPD        0x400
#define G5_JAW_CHEW_CHOMP_MAX       0x2711
#define G5_JAW_CHEW_PHASE_BASE      0x40
#define G5_JAW_CHEW_REOPEN_SPD      0x800
#define G5_JAW_THRASH_MAX           0x1F40
#define G5_JAW_THRASH_MIN           0x1388
#define G5_JAW_THRASH_FRAMES        300
#define G5_JAW_THRASH_MID_FRAMES    150
#define G5_JAW_THRASH_LATE_FRAMES   250
#define G5_JAW_LOCK_OPEN_MAX        12000

/* Rumble & SFX constants */
#define G5_SFX_PL_DEVOUR            0x04010001
#define G5_RUMBLE_POWER_LOW         100
#define G5_RUMBLE_POWER_HIGH        150
#define G5_RUMBLE_POWER_AGONY       180
#define G5_RUMBLE_POWER_SLUMP       200
#define G5_RUMBLE_POWER_PULSE       220
#define G5_RUMBLE_POWER_MAX         250
#define G5_RUMBLE_SPD_LOW           21
#define G5_RUMBLE_SPD_HIGH          121
#define G5_RUMBLE_DEATH_HOLD_DUR    250
#define G5_RUMBLE_DEATH_FADE_DUR    150
#define G5_RUMBLE_DEATH_PULSE_DUR   10
#define G5_RUMBLE_DEATH_P1_DLY      20
#define G5_RUMBLE_DEATH_P2_DLY      30
#define G5_RUMBLE_DEATH_P3_DLY      40
#define G5_RUMBLE_DEATH_P4_DLY      50
#define G5_RUMBLE_DEATH_P5_DLY      65
#define G5_RUMBLE_DEATH_P6_DLY      75
#define G5_RUMBLE_DEATH_P7_DLY      230
#define G5_RUMBLE_DEATH_P8_DLY      240
#define G5_RUMBLE_THRASH_DUR        15
#define G5_RUMBLE_SLUMP_DLY_2       15
#define G5_RUMBLE_SLUMP_DLY_3       60
#define G5_RUMBLE_SLUMP_DLY_4       65
#define G5_RUMBLE_SLUMP_DLY_5       75
#define G5_RUMBLE_SLUMP_DLY_6       90
#define G5_RUMBLE_SLUMP_DLY_7       95
#define G5_RUMBLE_SLUMP_DLY_8       105
#define G5_RUMBLE_SLUMP_DLY_9       110
#define G5_RUMBLE_SLUMP_DLY_10      115
#define G5_RUMBLE_SLUMP_DLY_11      120
#define G5_RUMBLE_BITE_HIT_DUR      10
#define G5_RUMBLE_CHEW_SM_DUR       30
#define G5_RUMBLE_CHEW_LG_DUR       35
#define G5_RUMBLE_CHEW_LG_DLY       15
#define G5_RUMBLE_RAMP_LOW_DUR      20
#define G5_RUMBLE_RAMP_HIGH_DUR     30

enum BirkinG5SfxId {
    G5_SFX_GROAN       = 10,
    G5_SFX_SLITHER     = 11,
    G5_SFX_FLINCH      = 12,
    G5_SFX_DEATH_ROAR  = 13,
    G5_SFX_BITE_CRUNCH = 14
};

/* ESP effect IDs and spawn offsets */
#define G5_ESP_BLOOD_ALT_BIT        0x10000
#define G5_ESP_THRASH_TYPE_BIT      16
#define G5_ESP_BLOOD_SMALL_BASE     0xFD0
#define G5_ESP_BLOOD_MED_BASE       0x17D0
#define G5_ESP_BLOOD_HEAVY_BASE     0x1FA0
#define G5_ESP_BLOOD_BITE_BASE      0x2770
#define G5_ESP_FLAME_BIG            0x05042710
#define G5_ESP_FLAME_GROUP          0x05040000
#define G5_ESP_ACID_GROUP           0x040F0000
#define G5_ESP_ACID_SPARK           0x040F1000
#define G5_ESP_ROCKET_GROUP         0x06000000
#define G5_ESP_SCALE_4000           0xFA0
#define G5_ESP_SCALE_6000           0x1770
#define G5_ESP_SCALE_6696           0x1A28
#define G5_ESP_SCALE_8000           0x1F40
#define G5_ESP_SCALE_10000          0x2710
#define G5_ESP_SCALE_10096          0x2770
#define G5_ESP_SCALE_10296          0x2838
#define G5_ESP_OFS_JITTER_256       0x100
#define G5_ESP_OFS_JITTER_128       0x80
#define G5_FX_FLAME_OFS_X           0x320
#define G5_FX_FLAME_OFS_Z1          0x32C
#define G5_FX_FLAME_OFS_Z2          0x19C
#define G5_FX_FLAME_OFS_Z3          0x7F4
#define G5_FX_ACID_OFS_Z1           0x264
#define G5_FX_ACID_OFS_Z2           0x4C8
#define G5_FX_ACID_OFS_Z3           0x364
#define G5_FX_RKT_P0_X1             0x1091
#define G5_FX_RKT_P0_Y1             0x934
#define G5_FX_RKT_P0_Y2             0xEAC
#define G5_FX_RKT_P0_Z2             0x510
#define G5_FX_RKT_P0_X3             0xD71
#define G5_FX_RKT_P0_Y3             0xB28
#define G5_FX_RKT_P0_Z3             0x450
#define G5_FX_RKT_P0_X4             0x6CD
#define G5_FX_RKT_P0_Y4             0x2F4
#define G5_FX_RKT_P0_Z4             0xC4
#define G5_FX_RKT_P1_X              0x6B8
#define G5_FX_BITE_BLOOD_X1         0x4B0
#define G5_FX_BITE_BLOOD_X2         0x578
#define G5_FX_BITE_BLOOD_Y_BASE     0x38
#define G5_FX_DYING_HEAD_OFS_X      0x4B0
#define G5_FX_DYING_HEAD_OFS_Y      0x190

typedef enum BirkinG5IdleStep {
    G5_IDLE_INIT = 0,
    G5_IDLE_LOOP = 1
} BirkinG5IdleStep;

typedef enum BirkinG5CrawlStep {
    G5_CRAWL_PULL_INIT    = 0,
    G5_CRAWL_PULL         = 1,
    G5_CRAWL_RECOVER_INIT = 2,
    G5_CRAWL_RECOVER      = 3
} BirkinG5CrawlStep;

typedef enum BirkinG5IntroStep {
    G5_INTRO_WAIT            = 0,
    G5_INTRO_SPAWN_TENTACLES = 1,
    G5_INTRO_EMERGE_A        = 2,
    G5_INTRO_ROAR_A_INIT     = 3,
    G5_INTRO_ROAR_A          = 4,
    G5_INTRO_SLAM_TENTACLES  = 5,
    G5_INTRO_EMERGE_B        = 6,
    G5_INTRO_RETRACT_INIT    = 7,
    G5_INTRO_RETRACT         = 8,
    G5_INTRO_SWAY_INIT       = 9,
    G5_INTRO_SWAY            = 10,
    G5_INTRO_FLICK_INIT      = 11,
    G5_INTRO_FLICK           = 12,
    G5_INTRO_READY_INIT      = 13,
    G5_INTRO_READY           = 14
} BirkinG5IntroStep;

typedef enum BirkinG5RetreatStep {
    G5_RETREAT_INIT    = 0,
    G5_RETREAT_SLITHER = 1
} BirkinG5RetreatStep;

typedef enum BirkinG5DevourStep {
    G5_DEVOUR_GRAB_INIT = 0,
    G5_DEVOUR_GRAB      = 1,
    G5_DEVOUR_CHEW_INIT = 2,
    G5_DEVOUR_CHEW      = 3
} BirkinG5DevourStep;

typedef enum BirkinG5FlinchStep {
    G5_FLINCH_INIT = 0,
    G5_FLINCH_PLAY = 1
} BirkinG5FlinchStep;

typedef enum BirkinG5DeathStep {
    G5_DEATH_INIT           = 0,
    G5_DEATH_AGONY_A        = 1,
    G5_DEATH_AGONY_B        = 2,
    G5_DEATH_SLUMP_ANIM     = 3,
    G5_DEATH_COLLAPSE_MORPH = 4,
    G5_DEATH_DONE           = 5
} BirkinG5DeathStep;

typedef enum BirkinG5PlDevourStep {
    G5_PL_DEVOUR_INIT   = 0,
    G5_PL_DEVOUR_PULL   = 1,
    G5_PL_DEVOUR_FINISH = 2
} BirkinG5PlDevourStep;

typedef enum BirkinG5JawIdleStep {
    G5_JAW_IDLE_INIT  = 0,
    G5_JAW_IDLE_OPEN  = 1,
    G5_JAW_IDLE_CLOSE = 2
} BirkinG5JawIdleStep;

typedef enum BirkinG5JawBiteStep {
    G5_JAW_BITE_INIT    = 0,
    G5_JAW_BITE_WINDUP  = 1,
    G5_JAW_BITE_LUNGE   = 2,
    G5_JAW_BITE_HOLD    = 3,
    G5_JAW_BITE_RETRACT = 4
} BirkinG5JawBiteStep;

typedef enum BirkinG5JawRecoilStep {
    G5_JAW_RECOIL_INIT      = 0,
    G5_JAW_RECOIL_OSCILLATE = 1
} BirkinG5JawRecoilStep;

typedef enum BirkinG5JawRoarStep {
    G5_JAW_ROAR_INIT       = 0,
    G5_JAW_ROAR_OPEN       = 1,
    G5_JAW_ROAR_CLOSE      = 2,
    G5_JAW_ROAR_SNAP_INIT  = 3,
    G5_JAW_ROAR_SNAP_DOWN  = 4,
    G5_JAW_ROAR_SNAP_UP    = 5,
    G5_JAW_ROAR_CURVE_INIT = 6,
    G5_JAW_ROAR_CURVE_PLAY = 7
} BirkinG5JawRoarStep;

typedef enum BirkinG5JawChewStep {
    G5_JAW_CHEW_INIT   = 0,
    G5_JAW_CHEW_OPEN   = 1,
    G5_JAW_CHEW_CHOMP  = 2,
    G5_JAW_CHEW_REOPEN = 3
} BirkinG5JawChewStep;

typedef enum BirkinG5JawDeathStep {
    G5_JAW_DEATH_INIT      = 0,
    G5_JAW_DEATH_WIDE_OPEN = 1,
    G5_JAW_DEATH_THRASH    = 2,
    G5_JAW_DEATH_LOCK_OPEN = 3,
    G5_JAW_DEATH_SLACK     = 4,
    G5_JAW_DEATH_DONE      = 5
} BirkinG5JawDeathStep;

typedef void (*BirkinG5ActorCbFn)(void *);
typedef void (*BirkinG5PlCbFn)(void *, s32, s32);

typedef union BirkinG5Split32 {
    s32 w;
    struct {
        RE2_BE_PAIR(s16 hi, s16 lo);
    } s;
    struct {
        RE2_BE_PAIR(u16 hi, u16 lo);
    } u;
} BirkinG5Split32;

typedef struct BirkinG5CrawlOrderTbl {
    u8 b[4][4];
} BirkinG5CrawlOrderTbl;

typedef struct BirkinG5EyeState {
    s8 cur_u;
    s8 cur_v;
    s8 target_u;
    s8 target_v;
    s16 vel_u;
    s16 vel_v;
    s16 dir_u;
    s16 dir_v;
    RE2_PTR_CELL(void) uv_tbl_a;
    RE2_PTR_CELL(void) uv_tbl_b;
    u8 part_idx;
    s8 max_u;
    s8 min_u;
    s8 max_v;
    s8 min_v;
} BirkinG5EyeState;

typedef struct BirkinG5JawSnap {
    s8 state;
    u8 sub_state;
    s8 aux_b;
    s8 phase;
    s16 speed;
    s16 hold;
} BirkinG5JawSnap;

typedef struct BirkinG5Actor {
    u32 be_flg;                                 /* 0x000 */
    Re2RoutineState routine;                    /* 0x004 */
    u8 actor_id;                                /* 0x008 */
    u8 pad_09[4];                               /* 0x009 */
    u8 actor_slot_idx;                          /* 0x00D */
    u8 pad_0e[6];                               /* 0x00E */
    u8 rot_mtx[0x14];                           /* 0x014 */
    BirkinG5Split32 pos_x;                      /* 0x028 */
    s32 pos_y;                                  /* 0x02C */
    BirkinG5Split32 pos_z;                      /* 0x030 */
    u8 pad_34[0x30];                            /* 0x034 */
    union {
        s16 rot[3];
        struct {
            s16 rot_x;
            Re2I16 rot_y;
            s16 rot_z;
        } s;
    } rot_u;                                    /* 0x064 */
    u8 pad_6a[0xC2];                            /* 0x06A */
    s16 col_x;                                  /* 0x12C */
    s16 col_y;                                  /* 0x12E */
    s16 col_z;                                  /* 0x130 */
    s16 col_w;                                  /* 0x132 */
    s16 col_h;                                  /* 0x134 */
    s16 col_d;                                  /* 0x136 */
    s16 col_ofs_x;                              /* 0x138 */
    s16 col_ofs_z;                              /* 0x13A */
    u8 pad_13c[4];                              /* 0x13C */
    BirkinG5Split32 jaw_x;                      /* 0x140 */
    BirkinG5Split32 jaw_y;                      /* 0x144 */
    BirkinG5Split32 jaw_z;                      /* 0x148 */
    s16 hit_cyl_x;                              /* 0x14C */
    s16 hit_cyl_y;                              /* 0x14E */
    s16 hit_cyl_z;                              /* 0x150 (also jaw_reach) */
    s16 hit_cyl_r;                              /* 0x152 */
    s16 hit_cyl_h;                              /* 0x154 */
    s16 hit_cyl_p0;                             /* 0x156 */
    s16 hit_cyl_p1;                             /* 0x158 */
    s16 hit_cyl_p2;                             /* 0x15A */
    u8 pad_15c[0x48];                           /* 0x15C */
    s32 ext_anim_tbl;                           /* 0x1A4 */
    u8 pad_1a8[2];                              /* 0x1A8 */
    u16 form_flags;                             /* 0x1AA */
    u8 pad_1ac[0x34];                           /* 0x1AC */
    Re2I16 vel_x;                               /* 0x1E0 */
    u8 pad_1e2[6];                              /* 0x1E2 */
    Re2RoutineState anim_ctrl;                  /* 0x1E8 */
    u8 pad_1ec;                                 /* 0x1EC */
    s8 anim_aux_a;                              /* 0x1ED */
    s8 anim_aux_b;                              /* 0x1EE */
    s8 anim_aux_c;                              /* 0x1EF */
    u8 pad_1f0[2];                              /* 0x1F0 */
    s16 hp;                                     /* 0x1F2 */
    Re2I16 timer_a;                             /* 0x1F4 */
    Re2I16 timer_b;                             /* 0x1F6 */
    u8 pad_1f8[8];                              /* 0x1F8 */
    s16 grapple_ofs_x;                          /* 0x200 */
    u8 pad_202[2];                              /* 0x202 */
    s16 grapple_ofs_z;                          /* 0x204 */
    s8 slither_phase;                           /* 0x206 */
    Re2I8 step_idx;                             /* 0x207 */
    union {
        u8 col_work_buf[44];
        struct {
            u8 pad_208[0x10];
            s32 ext_anim_data;                  /* 0x218 */
            u8 pad_21c[8];
            s32 sec_anim_tbl;                   /* 0x224 */
            s32 sec_anim_data;                  /* 0x228 */
            u8 pad_22c[8];
        } s;
    } u208;                                     /* 0x208 */
    RE2_PTR_CELL(Re2PartsWork) parts;            /* 0x234 */
    u8 pad_238[0x18];                           /* 0x238 */
    RE2_PTR_CELL(void) target_actor;             /* 0x250 */
    u8 pad_254[8];                              /* 0x254 */
    Re2I8 boss_flg_a;                           /* 0x25C */
    s8 boss_flg_b;                              /* 0x25D */
    u8 pad_25e[6];                              /* 0x25E */
    s16 init_param_a;                           /* 0x264 */
    u8 pad_266[2];                              /* 0x266 */
    s16 init_param_b;                           /* 0x268 */
    u8 pad_26a[2];                              /* 0x26A */
    s16 init_param_c;                           /* 0x26C */
    u8 hit_zone;                                /* 0x26E */
    u8 dmg_type_flg;                            /* 0x26F */
    u16 event_flags;                            /* 0x270 */
    u8 pad_272[0x12];                           /* 0x272 */
    s32 ai_mode_val;                            /* 0x284 */
    u8 pad_288[2];                              /* 0x288 */
    s16 ai_dist_val;                            /* 0x28A */
    union {
        s32 s;
        u32 u;
    } player_dist;                              /* 0x28C */
    u8 pad_290[8];                              /* 0x290 */
    s32 saved_state;                            /* 0x298 */
    u8 pad_29c[8];                              /* 0x29C */
    RE2_PTR_CELL(void) morph_cb;                 /* 0x2A4 */
    u8 pad_2a8[0xC];                            /* 0x2A8 */
    Re2I8 jaw_state;                            /* 0x2B4 */
    u8 jaw_sub_state;                           /* 0x2B5 */
    s8 jaw_aux_b;                               /* 0x2B6 */
    Re2I8 jaw_phase;                            /* 0x2B7 */
    union {
        struct {
            Re2I16 speed;                       /* 0x2B8 */
            Re2I16 hold;                        /* 0x2BA */
        } s;
        RE2_PTR_CELL(void) col_partner;          /* 0x2B8 */
    } jaw_u;                                    /* 0x2B8 */
    Re2I8 jaw_flags;                            /* 0x2BC */
    Re2I8 flinch_cnt;                           /* 0x2BD */
    u8 flinch_timer;                            /* 0x2BE */
    Re2I8 tentacle_phase;                       /* 0x2BF (also rumble_low_flg) */
    Re2I8 tentacle_idx;                         /* 0x2C0 (also rumble_high_flg) */
    Re2I8 hit_react_cnt;                        /* 0x2C1 (also rumble_timer) */
    u16 boss_flags;                             /* 0x2C2 (also blood_fx_timer) */
    Re2I8 crawl_order_idx;                      /* 0x2C4 (also tentacle_busy_mask) */
    Re2I8 eye_target_idx;                       /* 0x2C5 (also jaw_cooldown) */
} BirkinG5Actor;

typedef void (*k_birkin_g5_main_state_tbl_PcFn)(BirkinG5Actor *, s32, s32);
extern RE2_FPTR_CELL(k_birkin_g5_main_state_tbl_PcFn) k_birkin_g5_main_state_tbl[];
typedef s32 (*BirkinG5WorkFn)(void *);
typedef s32 (*BirkinG5StateFn)(void *, s32, s32);

extern RE2_FPTR_CELL(BirkinG5StateFn) k_birkin_g5_ai_mode_tbl[];
extern RE2_FPTR_CELL(BirkinG5WorkFn) k_birkin_g5_move_think_tbl[];
extern RE2_FPTR_CELL(BirkinG5StateFn) k_birkin_g5_move_exec_tbl[];
extern s32 k_birkin_g5_tentacle_cmd_tbl[][2];
extern const BirkinG5CrawlOrderTbl k_birkin_g5_crawl_tentacle_order;
extern s16 g_birkin_g5_intro_base_x;
extern s32 g_player_state_word;
extern s32 k_gte_identity_mtx;
extern u8 k_birkin_g5_flinch_weight_tbl[];
extern Re2SVec k_birkin_g5_death_path_pts[];
extern RE2_FPTR_CELL(BirkinG5StateFn) k_birkin_g5_attack_pl_hit_tbl[];
extern RE2_FPTR_CELL(BirkinG5StateFn) k_birkin_g5_pl_dead_tbl[];
extern s32 g_birkin_g5_skin_joint_0;
extern s32 g_birkin_g5_skin_joint_1;
typedef void (*k_birkin_g5_jaw_state_tbl_PcFn)(void *, void *);
extern RE2_FPTR_CELL(k_birkin_g5_jaw_state_tbl_PcFn) k_birkin_g5_jaw_state_tbl[];
extern s32 g_player_pos;
extern s16 k_birkin_g5_jaw_roar_curve[];
extern s32 g_em_eyeball_tex_slot;

extern void actor_trigger_anim_sfx(BirkinG5Actor *);
extern void ik_calc_head_yaw_offset(BirkinG5Actor *, s32, s16 *);
extern s32 col_actor_vs_actor(void *, BirkinG5Actor *);
extern void col_update_actor_cylinders(BirkinG5Actor *, void *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void morph_anim_eval_part_and_bones(BirkinG5Actor *, Re2PartsWork *);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void actor_turn_toward_yaw(void *, s32, s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern void *skin_alloc_joint_blend_bufs(void *, void *, void *, void *);
extern void skin_blend_joint_vertices(void *, void *, void *);
extern void skin_submit_scaled_part_dl(void *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void morph_anim_eval_verts_only(void *, void *, void *, void *);
extern s32 actor_within_xz_dist(void *, void *, s32);
extern void actor_scroll_part_tex_uv(Re2PartsWork *, s16, s16, s32);
extern u8 g_game_state[];
extern BirkinG5Actor g_player_actor;
extern BirkinG5EyeState g_birkin_g5_eye_uv_states[2];

extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u32 actor_rand_u8(void);
extern u32 camutil_bswap32(u32);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);
void birkin_g5_damage_flinch(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta);
void birkin_g5_death_collapse(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta);
void birkin_g5_player_hit_dispatch(void *actor, s32 anim_chunk, s32 anim_delta);
void birkin_g5_player_dead_dispatch(void *actor, s32 anim_chunk, s32 anim_delta);
s32 birkin_g5_init_morph(void *actor, s32 buf_ptr);
void birkin_g5_step_morph(void *actor);
void birkin_g5_jaw_dispatch(void *actor, void *jaw_part);
void birkin_g5_command_all_tentacles(s32 cmd_word);
void birkin_g5_command_tentacle(s32 tentacle_idx, s32 cmd_word);
void birkin_g5_update_rumble(void *actor);
void birkin_g5_set_eye_target(u8 eye_idx, s32 target_u, s32 target_v);
void birkin_g5_update_eye_uv(Re2Actor *actor, u8 eye_idx);
void birkin_g5_spawn_dying_blood(BirkinG5Actor *actor);

void birkin_g5_main(BirkinG5Actor *actor) {


    s32 pad[2];
    s16 head_yaw_ofs;
    Re2PartsWork *p;

    if (((Re2GameState *)g_game_state)->scenario_flags & G5_GAME_STATUS_PAUSE) {
        return;
    }

    if (actor->dmg_type_flg & BIT_MASK_7) {
        actor->dmg_type_flg--;
    }

    if (actor->boss_flags & 1) {
        if (--actor->flinch_cnt.u == INVALID_IDX_U8) {
            if (actor->flinch_timer != 0) {
                actor->flinch_timer--;
            }
            actor->flinch_cnt.u = G5_FLINCH_DECAY_TICKS;
            if (actor->flinch_timer == 0) {
                actor->boss_flags &= G5_BLOOD_FLG_CLEAR_FLINCH;
            }
        }
    }

    RE2_FPTR_GET(k_birkin_g5_main_state_tbl[actor->routine.bytes.routine_0], k_birkin_g5_main_state_tbl_PcFn)(actor, actor->ext_anim_tbl, actor->u208.s.ext_anim_data);

    if (actor->eye_target_idx.u != 0) {
        actor->eye_target_idx.u--;
    }

    if (!(actor->boss_flags & 8)) {
        if (!(actor->anim_ctrl.bytes.routine_1 & BIT_MASK_4)) {
            s32 a = 7 - (u8)((actor_rand_u8() & BYTE_MASK) % G5_EYE_TARGET_SPAN_U);
            s32 b = 7 - (u8)((actor_rand_u8() & BYTE_MASK) % G5_EYE_TARGET_SPAN_U);
            birkin_g5_set_eye_target(0, a, b);
        }
        if ((actor->anim_ctrl.bytes.routine_1 & BIT_MASK_4) == 7) {
            s32 a = 7 - (u8)((actor_rand_u8() & BYTE_MASK) % G5_EYE_TARGET_SPAN_U);
            s32 b = 7 - (u8)((actor_rand_u8() & BYTE_MASK) % G5_EYE_TARGET_SPAN_U);
            birkin_g5_set_eye_target(1, a, b);
        }
    }

    birkin_g5_update_eye_uv((Re2Actor *)actor, 0);
    birkin_g5_update_eye_uv((Re2Actor *)actor, 1);
    birkin_g5_update_rumble(actor);
    birkin_g5_spawn_dying_blood(actor);
    actor_trigger_anim_sfx(actor);
    birkin_g5_jaw_dispatch(actor, &RE2_PTR_GET(actor->parts, Re2PartsWork)[2]);

    head_yaw_ofs = 0;
    RE2_PTR_SET(actor->target_actor, void, &g_player_actor);
    ik_calc_head_yaw_offset(actor, actor->rot_u.s.rot_y.s, &head_yaw_ofs);
    head_yaw_ofs &= ANGLE_MASK;
    if (head_yaw_ofs > ANGLE_180) {
        head_yaw_ofs -= ANGLE_MASK;
    }

    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[1];
    p->rot_y_5a += head_yaw_ofs;
    gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
    p->rot_y_5a -= head_yaw_ofs;

    col_update_actor_cylinders(actor, &actor->pos_x);
    actor->actor_slot_idx = INVALID_IDX_U8;
    col_actor_vs_actor(RE2_PTR_GET(g_player_actor.jaw_u.col_partner, void), actor);
}

void birkin_g5_morph_callback(void *actor) {
    birkin_g5_step_morph(actor);
}

void birkin_g5_init(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {


    s32 pad[10];
    Re2PartsWork *p;
    Re2PartsWork *p2;

    actor->routine.word = G5_RTN_IDLE;
    actor->hp = G5_HP_NORMAL;
    actor->init_param_c = 0;
    actor->init_param_b = 0;
    actor->init_param_a = 0;
    actor->dmg_type_flg = 0;
    if (((Re2GameState *)g_game_state)->sys_flags & G5_SYSFLG_ARRANGE) {
        actor->hp = G5_HP_ARRANGE;
    }
    actor->anim_aux_a = -G5_ANIM_AUX_INIT;
    actor->anim_aux_b = -G5_ANIM_AUX_INIT;
    actor->anim_aux_c = -G5_ANIM_AUX_INIT;
    actor->boss_flg_a.s = 1;
    actor->boss_flg_b = 1;
    actor->rot_u.s.rot_y.s = 0;
    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[1];
    p->cur_rot_z = 8;
    p->ang_vel_x = 8;
    p->ik_limit_c = G5_HEAD_IK_OFS;
    p->ik_limit_d = G5_HEAD_IK_OFS;
    p->col_ofs_x = 0;
    p->vel_y = 0;
    actor->player_dist.s = G5_INIT_PLAYER_DIST;
    actor->jaw_state.s = 0;
    actor->jaw_sub_state = 0;
    actor->jaw_aux_b = 0;
    actor->jaw_u.s.speed.s = 0;
    actor->jaw_phase.s = 0;
    actor->tentacle_phase.s = 0;
    actor->tentacle_idx.s = 0;
    actor->hit_react_cnt.s = 0;
    actor->crawl_order_idx.s = 0;
    actor->eye_target_idx.u = 0;
    g_birkin_g5_eye_uv_states[0].cur_u = 0;
    g_birkin_g5_eye_uv_states[0].cur_v = 0;
    g_birkin_g5_eye_uv_states[0].target_u = 0;
    g_birkin_g5_eye_uv_states[0].target_v = 0;
    g_birkin_g5_eye_uv_states[0].vel_u = 0;
    g_birkin_g5_eye_uv_states[0].vel_v = 0;
    g_birkin_g5_eye_uv_states[0].dir_u = 0;
    g_birkin_g5_eye_uv_states[0].dir_v = 0;
    g_birkin_g5_eye_uv_states[1].cur_u = 0;
    g_birkin_g5_eye_uv_states[1].cur_v = 0;
    g_birkin_g5_eye_uv_states[1].target_u = 0;
    g_birkin_g5_eye_uv_states[1].target_v = 0;
    g_birkin_g5_eye_uv_states[1].vel_u = 0;
    g_birkin_g5_eye_uv_states[1].vel_v = 0;
    g_birkin_g5_eye_uv_states[1].dir_u = 0;
    g_birkin_g5_eye_uv_states[1].dir_v = 0;
    actor->col_z = -G5_COL_Z_MIN;
    actor->col_h = -G5_COL_HEIGHT_HALF;
    actor->ai_mode_val = 2;
    actor->col_w = 0;
    actor->col_d = G5_COL_EXTENT;
    actor->col_ofs_x = G5_COL_EXTENT;
    actor->col_x = G5_COL_EXTENT;
    actor->hit_cyl_h = -G5_COL_HEIGHT_HALF;
    actor->col_ofs_z = G5_COL_HEIGHT_HALF;
    actor->col_y = G5_COL_EXTENT;
    actor->hit_cyl_r = 0;
    actor->hit_cyl_z = G5_HIT_CYL_Z;
    actor->hit_cyl_p0 = G5_HIT_CYL_PARAM;
    actor->hit_cyl_p1 = G5_HIT_CYL_PARAM;
    actor->hit_cyl_x = G5_HIT_CYL_PARAM;
    actor->hit_cyl_y = G5_HIT_CYL_PARAM;
    actor->be_flg |= BE_FLAG_DAMAGEABLE;
    actor->hit_cyl_p2 = G5_COL_HEIGHT_HALF;
    actor->be_flg |= BE_FLAG_VISIBLE;
    actor->ai_dist_val = G5_AI_DIST_INIT;
    actor->anim_ctrl.s_word = 0;
    actor->be_flg |= G5_BE_FLG_INIT;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_INIT);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->pl_hit_cb_tbl[actor->actor_id - G5_ACTOR_ID_BASE], BirkinG5PlCbFn, &birkin_g5_player_hit_dispatch);
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->em_pl_death_tbl[actor->actor_id - G5_ACTOR_ID_BASE], BirkinG5PlCbFn, &birkin_g5_player_dead_dispatch);
    actor->be_flg |= BE_FLAG_COLLIDE;
    shadow_alloc_slot(actor->u208.col_work_buf, 0, G5_SHADOW_SIZE_PACK, 0, &RE2_PTR_GET(actor->parts, Re2PartsWork)->world_x);
    RE2_PTR_GET(actor->parts, Re2PartsWork)->flags |= G5_PART_BE_SKIN_OVERLAY;
    if (RE2_PTR_GET(((Re2GameState *)g_game_state)->tentacle_0, BirkinG5Actor)->pos_y == 0) {
        ((Re2GameState *)g_game_state)->morph_pool_ptr = birkin_g5_init_morph(actor, ((Re2GameState *)g_game_state)->morph_pool_ptr);
    }
    RE2_FPTR_SET(actor->morph_cb, BirkinG5ActorCbFn, &birkin_g5_morph_callback);
    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
    p->prim_ptr = G5_PART_TINT_DEFAULT;
    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[1];
    p->prim_ptr = G5_PART_TINT_DEFAULT;

    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[2];
    p->prim_ptr = G5_PART_TINT_DEFAULT;
    p2 = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
    p->flags = 1;
    p->local_tx = G5_PART2_TRANS_X;
    p->local_ty = G5_PART2_TRANS_Y;
    p->local_tz = 0;
    RE2_PTR_SET(p->parent_mtx, void, p2->world_mtx);
    RE2_PTR_SET(p->parent_part, Re2PartsWork, p2);

    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[3];
    p->prim_ptr = G5_PART_TINT_DEFAULT;
    p2 = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
    p->flags = 1;
    p->local_tx = G5_PART3_TRANS_X;
    p->local_ty = G5_PART3_TRANS_Y;
    p->local_tz = 0;
    RE2_PTR_SET(p->parent_mtx, void, p2->world_mtx);
    RE2_PTR_SET(p->parent_part, Re2PartsWork, p2);

    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[4];
    p->prim_ptr = G5_PART_TINT_DEFAULT;
    p2 = &RE2_PTR_GET(actor->parts, Re2PartsWork)[2];
    p->flags = 1;
    p->local_tx = G5_PART4_TRANS_X;
    p->local_ty = -G5_PART4_TRANS_Y;
    p->local_tz = 0;
    RE2_PTR_SET(p->parent_mtx, void, p2->world_mtx);
    RE2_PTR_SET(p->parent_part, Re2PartsWork, p2);

    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[5];
    p->prim_ptr = G5_PART_TINT_DEFAULT;
    p->flags = 1;
    p->local_tx = G5_PART5_TRANS_X;
    p->local_ty = -G5_PART5_TRANS_Y;
    RE2_PTR_SET(p->parent_mtx, void, p2->world_mtx);
    RE2_PTR_SET(p->parent_part, Re2PartsWork, p2);
    p->local_tz = G5_PART5_TRANS_Z;

    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[6];
    p->prim_ptr = G5_PART_TINT_DEFAULT;
    p->flags = 1;
    p->local_tx = G5_PART6_TRANS_X;
    p->local_ty = -G5_PART6_TRANS_Y;
    RE2_PTR_SET(p->parent_mtx, void, p2->world_mtx);
    RE2_PTR_SET(p->parent_part, Re2PartsWork, p2);
    p->local_tz = -G5_PART6_TRANS_Z;

    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[2];
    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a = 0;
    RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b = 0;
    morph_anim_eval_part_and_bones(actor, p);
    ((u8 *)actor)[5] = 2;
}

void birkin_g5_ai_dispatch(void *actor, s32 anim_chunk, s32 anim_delta) {
    BirkinG5Actor *w = (BirkinG5Actor *)actor;
    u32 idx = w->form_flags & BIT_MASK_6;
    RE2_FPTR_GET(k_birkin_g5_ai_mode_tbl[idx], BirkinG5StateFn)(actor, anim_chunk, anim_delta);
}

void birkin_g5_state_dispatch(void *actor, s32 anim_chunk, s32 anim_delta) {
    BirkinG5Actor *w = (BirkinG5Actor *)actor;
    if ((w->boss_flags & 6) == 4) {
        w->routine.s_word = G5_RTN_DEAD;
        return;
    }
    RE2_FPTR_GET(k_birkin_g5_move_think_tbl[w->routine.bytes.routine_1], BirkinG5WorkFn)(actor);
    RE2_FPTR_GET(k_birkin_g5_move_exec_tbl[w->routine.bytes.routine_1], BirkinG5StateFn)(actor, anim_chunk, anim_delta);
}

void birkin_g5_idle_think(void *actor) {
    BirkinG5Actor *w = (BirkinG5Actor *)actor;
    u32 dist;
    s16 hit;

    dist = w->player_dist.u;
    hit = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_11_25);
    if (w->pos_x.w > G5_POS_X_DEVOUR_MIN && dist < G5_DIST_DEVOUR_MAX && hit == 0 &&
        ((Re2GameState *)g_game_state)->player_invuln_flg == 0 && ((Re2GameState *)g_game_state)->pl_hp <= 0 &&
        !(w->boss_flags & 4)) {
        w->routine.s_word = G5_RTN_DEVOUR;
        pl_apply_damage(G5_DEVOUR_DAMAGE, 0);
        ((Re2GameState *)g_game_state)->player_invuln_flg |= G5_PL_STATUS_LOCK;
        w->jaw_state.u = 4;
        w->jaw_sub_state = 0;
        ((Re2GameState *)g_game_state)->sys_flags |= G5_SYSFLG_DEVOUR_CAM;
    }
}

void birkin_g5_idle_command(Re2Actor *actor, s32 anim_chunk, s32 anim_delta) {

    u8 buf[4];
    s32 i;
    s32 n;
    u8 cnt;

    switch (actor->routine.bytes.routine_2) {
    case G5_IDLE_INIT:
        actor->anim_state.s_word = G5_ANIM_IDLE;
        actor->routine.bytes.routine_2 = 1;
        actor->timer = (actor_rand_u8() & BIT_MASK_5) + G5_IDLE_MIN_FRAMES;
        actor->swing_hit_flg = 0;
        if (actor->pos_x.w < G5_POS_X_FORCE_ADV || actor->dist_to_player >= G5_DIST_FORCE_ADV) {
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((actor->jaw_state >> i) & 1) && !((actor->jaw_state >> (i + 4)) & 1)) {
                    buf[cnt] = i;
                    cnt++;
                }
            }
            if (cnt == 4) {
                ((Re2Actor *)actor)->routine.s_word = G5_RTN_ADVANCE;
                return;
            }
            actor->swing_hit_flg = 1;
            actor->timer = G5_IDLE_FORCE_ADV_DELAY;
        }
        actor->swing_mode = (((s32)actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & 7;
        if (actor->dist_to_player < G5_DIST_CLOSE_MAX) {
            actor->swing_mode = 0;
        }
    case G5_IDLE_LOOP:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW) != 0 && (actor_rand_u8() & 3)) {
            sndmgr_queue_actor_sfx(9, actor);
        }
        if (!(actor->timer & BIT_MASK_4)) {
            if (!(actor->swing_hit_flg & 1)) {
                for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                    if (!((actor->jaw_state >> i) & 1) && !((actor->jaw_state >> (i + 4)) & 1)) {
                        buf[cnt] = i;
                        cnt++;
                    }
                }
                if (cnt != 0) {
                    if (actor->dist_to_player < G5_DIST_CLOSE_MAX) {
                        actor->swing_mode = 0;
                    }
                    birkin_g5_command_tentacle(
                        buf[(actor_rand_u8() & BYTE_MASK) % (u32)cnt],
                        k_birkin_g5_tentacle_cmd_tbl[actor->swing_mode][(((s32)actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1]
                    );
                }
            }
        }
        if (actor->timer == 0 || --actor->timer == 0) {
            actor->swing_hit_flg |= 1;
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((actor->jaw_state >> i) & 1) && ((actor->jaw_state >> (i + 4)) & 1)) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                ((Re2Actor *)actor)->routine.s_word = G5_RTN_RETREAT;
                if ((actor_rand_u8() & 3) && actor->pos_x.w < G5_POS_X_RETREAT_MIN) {
                    ((Re2Actor *)actor)->routine.s_word = G5_RTN_ADVANCE;
                }
                if (actor->dist_to_player >= G5_DIST_FAR_MIN) {
                    ((Re2Actor *)actor)->routine.s_word = G5_RTN_ADVANCE;
                }
                if (actor->pos_x.w >= G5_POS_X_RETREAT_BIAS && !(actor_rand_u8() & 1)) {
                    ((Re2Actor *)actor)->routine.s_word = G5_RTN_RETREAT;
                }
                if (actor->pos_x.w < G5_POS_X_ADV_BIAS && !(actor_rand_u8() & 1)) {
                    ((Re2Actor *)actor)->routine.s_word = G5_RTN_ADVANCE;
                }
            }
        }
        break;
    }
}

void birkin_g5_advance_think_noop(void) {

}

void birkin_g5_advance_crawl(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {

    BirkinG5CrawlOrderTbl crawl_order = k_birkin_g5_crawl_tentacle_order;

    actor->boss_flags |= 2;
    switch (actor->routine.bytes.routine_2) {
    case G5_CRAWL_PULL_INIT:
        actor->anim_ctrl.s_word = G5_ANIM_CRAWL_PULL;
        actor->routine.bytes.routine_2 = 1;
        birkin_g5_command_all_tentacles(G5_TENT_CMD_PULL);
        sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
        {
            u32 r = actor_rand_u8();
            actor->step_idx.s = ((s32)(r & BYTE_MASK) >> (actor_rand_u8() & 3)) & 3;
        }
    case G5_CRAWL_PULL:
        if (actor->anim_ctrl.bytes.routine_1 == 0) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][0], G5_TENT_CMD_PULL);
        }
        if (actor->anim_ctrl.bytes.routine_1 == 7) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][1], G5_TENT_CMD_PULL);
        }
        if (actor->anim_ctrl.bytes.routine_1 == G5_CRAWL_PULL_TENT2_FRAME) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][2], G5_TENT_CMD_PULL);
        }
        if (actor->anim_ctrl.bytes.routine_1 == G5_CRAWL_PULL_TENT3_FRAME) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][3], G5_TENT_CMD_PULL);
        }
        if (actor->anim_ctrl.bytes.routine_1 == G5_CRAWL_PUSH_PAIR_A_FRAME) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][0], G5_TENT_CMD_PUSH);
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][2], G5_TENT_CMD_PUSH);
            sndmgr_queue_actor_sfx(9, actor);
        }
        if (actor->anim_ctrl.bytes.routine_1 == G5_CRAWL_PUSH_PAIR_B_FRAME) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][1], G5_TENT_CMD_PUSH);
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][3], G5_TENT_CMD_PUSH);
        }
        if (actor->anim_ctrl.bytes.routine_1 == G5_CRAWL_PULL_SFX_FRAME) {
            sndmgr_queue_actor_sfx(G5_SFX_SLITHER, actor);
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), 0);
        actor->vel_x.s += actor->vel_x.s >> 1;
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        if (actor->pos_x.w < G5_POS_X_MAX) {
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    case G5_CRAWL_RECOVER_INIT:
        actor->anim_ctrl.s_word = G5_ANIM_CRAWL_RECOVER;
        actor->routine.bytes.routine_2 = 3;
        sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
    case G5_CRAWL_RECOVER:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        if (actor->anim_ctrl.bytes.routine_1 == G5_CRAWL_RECOVER_END_FRAME) {
            actor->routine.s_word = G5_RTN_IDLE;
            actor->boss_flags &= G5_BOSS_FLG_CLEAR_BUSY;
        }
        if (actor->anim_ctrl.bytes.routine_1 == G5_CRAWL_REL_PAIR_A_FRAME) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][0], G5_TENT_CMD_RELEASE);
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][2], G5_TENT_CMD_RELEASE);
            sndmgr_queue_actor_sfx(9, actor);
        }
        if (actor->anim_ctrl.bytes.routine_1 == G5_CRAWL_REL_PAIR_B_FRAME) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][1], G5_TENT_CMD_RELEASE);
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][3], G5_TENT_CMD_RELEASE);
        }
        break;
    }
}

void birkin_g5_intro_think_noop(void) {

}

void birkin_g5_intro_emerge(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {

    Re2GameState *pG = (Re2GameState *)g_game_state;
    Re2PartsWork *p;
    BirkinG5Actor *w;
    s32 d;

    switch (actor->routine.bytes.routine_2) {
    case G5_INTRO_WAIT:
        actor->anim_ctrl.word = G5_ANIM_INTRO_EMERGE_A;
        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[2];
        actor->boss_flg_a.u &= ~2;
        RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a = 0;
        RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_b = 0;
        RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_c = 0;
        RE2_PTR_GET(p->morph_weights, Re2MorphWork)->morph_weight = 0;
        if (actor->event_flags & 1) {
            p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            actor->routine.bytes.routine_2 = 1;
            actor->pos_x.w = G5_INTRO_START_X;
            actor->pos_z.w = G5_INTRO_START_Z;
            actor->timer_a.s = 0;
            actor->be_flg &= ~2;
            g_birkin_g5_intro_base_x = ((BirkinG5Split32 *)&p->local_ty)->s.lo;
            actor->jaw_state.s = 3;
            actor->jaw_sub_state = 0;
            sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
        }
        break;
    case G5_INTRO_SPAWN_TENTACLES:
        actor->timer_a.s++;
        if (actor->timer_a.s == G5_INTRO_TENT0_TICK) {
            w = RE2_PTR_GET(pG->tentacle_0, BirkinG5Actor);
            p = RE2_PTR_GET(w->parts, Re2PartsWork);
            w->routine.bytes.routine_2 = 1;
            p->scale_x = 0;
        }
        if (actor->timer_a.s == G5_INTRO_TENT2_TICK) {
            w = RE2_PTR_GET(pG->tentacle_2, BirkinG5Actor);
            p = RE2_PTR_GET(w->parts, Re2PartsWork);
            w->routine.bytes.routine_2 = 1;
            p->scale_x = 0;
        }
        if (actor->timer_a.s == G5_INTRO_TENT3_TICK) {
            w = RE2_PTR_GET(pG->tentacle_3, BirkinG5Actor);
            p = RE2_PTR_GET(w->parts, Re2PartsWork);
            w->routine.bytes.routine_2 = 1;
            p->scale_x = 0;
            sndmgr_queue_actor_sfx(9, actor);
        }
        if (actor->timer_a.s == G5_INTRO_SPAWN_END_TICK) {
            actor->routine.bytes.routine_2 = 2;
            w = RE2_PTR_GET(pG->tentacle_0, BirkinG5Actor); w->routine.bytes.routine_2 = 6;
            w = RE2_PTR_GET(pG->tentacle_1, BirkinG5Actor); w->routine.bytes.routine_2 = 6;
            w = RE2_PTR_GET(pG->tentacle_2, BirkinG5Actor); w->routine.bytes.routine_2 = 6;
            w = RE2_PTR_GET(pG->tentacle_3, BirkinG5Actor); w->routine.bytes.routine_2 = 6;
            sndmgr_queue_actor_sfx(G5_SFX_SLITHER, actor);
            sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
        }
        break;
    case G5_INTRO_EMERGE_A:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), 0);
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        actor_apply_local_vel_xz(actor, 0);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        d = p->local_ty - g_birkin_g5_intro_base_x;
        d = (u32)(d * G5_INTRO_MORPH_SCALE_A) >> 11;
        RE2_PTR_GET(p[2].morph_weights, Re2MorphWork)->weight_b = d;
        break;
    case G5_INTRO_ROAR_A_INIT:
        actor->timer_a.s = 0;
        actor->routine.bytes.routine_2 = 4;
        actor->anim_ctrl.word = G5_ANIM_INTRO_ROAR;
        sndmgr_queue_actor_sfx(9, actor);
    case G5_INTRO_ROAR_A:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        if (actor->timer_a.s == G5_INTRO_ROAR_TENT_TICK) {
            w = RE2_PTR_GET(pG->tentacle_0, BirkinG5Actor); w->routine.bytes.routine_2 = 8;
            w = RE2_PTR_GET(pG->tentacle_1, BirkinG5Actor); w->routine.bytes.routine_2 = 8;
            w = RE2_PTR_GET(pG->tentacle_2, BirkinG5Actor); w->routine.bytes.routine_2 = 8;
            w = RE2_PTR_GET(pG->tentacle_3, BirkinG5Actor); w->routine.bytes.routine_2 = 8;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (++actor->timer_a.s == G5_INTRO_ROAR_END_TICK) {
            actor->routine.bytes.routine_2 = 5;
            actor->timer_a.s = 0;
            sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
        }
        break;
    case G5_INTRO_SLAM_TENTACLES:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        if (actor->timer_a.s == G5_INTRO_SLAM_T0_TICK) {
            w = RE2_PTR_GET(pG->tentacle_0, BirkinG5Actor); w->routine.word = G5_TENT_RTN_SLAM;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->timer_a.s == G5_INTRO_SLAM_T1_TICK) {
            w = RE2_PTR_GET(pG->tentacle_1, BirkinG5Actor); w->routine.word = G5_TENT_RTN_SLAM;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->timer_a.s == G5_INTRO_SLAM_T2_TICK) {
            w = RE2_PTR_GET(pG->tentacle_2, BirkinG5Actor); w->routine.word = G5_TENT_RTN_SLAM;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->timer_a.s == G5_INTRO_SLAM_T3_TICK) {
            w = RE2_PTR_GET(pG->tentacle_3, BirkinG5Actor); w->routine.word = G5_TENT_RTN_SLAM;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (++actor->timer_a.s == G5_INTRO_SLAM_END_TICK) {
            actor->routine.bytes.routine_2 = 6;
            actor->timer_a.s = 0;
            actor->anim_ctrl.word = G5_ANIM_INTRO_EMERGE_B;
            w = RE2_PTR_GET(pG->tentacle_0, BirkinG5Actor); w->routine.bytes.routine_2 = 7;
            w = RE2_PTR_GET(pG->tentacle_1, BirkinG5Actor); w->routine.bytes.routine_2 = 7;
            w = RE2_PTR_GET(pG->tentacle_2, BirkinG5Actor); w->routine.bytes.routine_2 = 7;
            w = RE2_PTR_GET(pG->tentacle_3, BirkinG5Actor); w->routine.bytes.routine_2 = 7;
            sndmgr_queue_actor_sfx(G5_SFX_SLITHER, actor);
        }
        break;
    case G5_INTRO_EMERGE_B:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), 0);
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        actor_apply_local_vel_xz(actor, 0);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        d = p->local_ty - g_birkin_g5_intro_base_x;
        if (d != 0) {
            d = (d * G5_INTRO_MORPH_SCALE_B) >> 12;
        }
        RE2_PTR_GET(p[2].morph_weights, Re2MorphWork)->weight_b = d;
        break;
    case G5_INTRO_RETRACT_INIT:
        RE2_PTR_GET(RE2_PTR_GET(actor->parts, Re2PartsWork)[2].morph_weights, Re2MorphWork)->weight_b = 0;
        actor->anim_ctrl.word = G5_ANIM_CRAWL_RECOVER;
        actor->routine.bytes.routine_2 = 8;
        w = RE2_PTR_GET(pG->tentacle_0, BirkinG5Actor); w->routine.bytes.routine_2 = 9;
        w = RE2_PTR_GET(pG->tentacle_1, BirkinG5Actor); w->routine.bytes.routine_2 = 9;
        w = RE2_PTR_GET(pG->tentacle_2, BirkinG5Actor); w->routine.bytes.routine_2 = 9;
        w = RE2_PTR_GET(pG->tentacle_3, BirkinG5Actor); w->routine.bytes.routine_2 = 9;
        sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
    case G5_INTRO_RETRACT:
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        break;
    case G5_INTRO_SWAY_INIT:
        actor->anim_ctrl.word = G5_ANIM_IDLE;
        actor->routine.bytes.routine_2 = G5_INTRO_SWAY;
        actor->timer_a.s = 0;
        sndmgr_queue_actor_sfx(9, actor);
    case G5_INTRO_SWAY:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        if (actor->timer_a.s == G5_INTRO_SWAY_T0_TICK) {
            w = RE2_PTR_GET(pG->tentacle_0, BirkinG5Actor); w->routine.word = G5_TENT_RTN_SWAY;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->timer_a.s == G5_INTRO_SWAY_T2_TICK) {
            w = RE2_PTR_GET(pG->tentacle_2, BirkinG5Actor); w->routine.word = G5_TENT_RTN_SWAY;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->timer_a.s == G5_INTRO_SWAY_T1_TICK) {
            w = RE2_PTR_GET(pG->tentacle_1, BirkinG5Actor); w->routine.word = G5_TENT_RTN_SWAY;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->timer_a.s == G5_INTRO_SWAY_T3_TICK) {
            w = RE2_PTR_GET(pG->tentacle_3, BirkinG5Actor); w->routine.word = G5_TENT_RTN_SWAY;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (++actor->timer_a.s == G5_INTRO_SWAY_END_TICK) {
            actor->routine.bytes.routine_2 = G5_INTRO_FLICK_INIT;
        }
        break;
    case G5_INTRO_FLICK_INIT:
        actor->anim_ctrl.word = G5_ANIM_CRAWL_RECOVER;
        actor->routine.bytes.routine_2 = G5_INTRO_FLICK;
        w = RE2_PTR_GET(pG->tentacle_0, BirkinG5Actor); w->routine.word = G5_TENT_RTN_FLICK;
        w = RE2_PTR_GET(pG->tentacle_2, BirkinG5Actor); w->routine.word = G5_TENT_RTN_FLICK;
        sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
    case G5_INTRO_FLICK:
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        break;
    case G5_INTRO_READY_INIT:
        actor->anim_ctrl.word = G5_ANIM_IDLE;
        actor->routine.bytes.routine_2 = G5_INTRO_READY;
        actor->jaw_state.s = 0;
        actor->jaw_sub_state = 0;
        actor->timer_a.s = G5_INTRO_READY_TICKS;
        sndmgr_queue_actor_sfx(9, actor);
        birkin_g5_command_all_tentacles(G5_TENT_CMD_READY);
    case G5_INTRO_READY:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        if (--actor->timer_a.s == -1) {
            actor->routine.word = G5_RTN_ADVANCE;
            actor->boss_flg_a.u = 0;
            sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
            sndmgr_queue_actor_sfx(9, actor);
        }
        break;
    }
}

void birkin_g5_retreat_think_noop(void) {

}

void birkin_g5_retreat_slither(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {

    u8 arr[4];
    s32 i;
    u8 cnt;

    actor->boss_flags |= 2;
    switch (actor->routine.bytes.routine_2) {
    case G5_RETREAT_INIT:
        actor->anim_ctrl.s_word = G5_ANIM_CRAWL_RECOVER;
        actor->routine.bytes.routine_2 = 1;
        actor->timer_a.u = 0;
        actor->slither_phase = 0;
        sndmgr_queue_actor_sfx(G5_SFX_SLITHER, actor);
        actor->timer_b.u = 0;
        actor->step_idx.s = (((s32)actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & 7;
    case G5_RETREAT_SLITHER:
        if (actor->slither_phase == 0) {
            actor->timer_a.s += 1;
            if (actor->timer_a.s == G5_RETREAT_PEAK_SPEED) {
                actor->slither_phase |= 1;
                sndmgr_queue_actor_sfx(G5_SFX_SLITHER, actor);
            }
        }
        if (actor->slither_phase == 1) {
            actor->timer_a.s -= 1;
            if (actor->timer_a.s == 0) {
                actor->slither_phase = 2;
                sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
            }
        }
        actor->vel_x.u = actor->timer_a.u;
        if (actor->pos_x.w > G5_POS_X_MIN) {
            actor->pos_x.w -= actor->timer_a.s;
        }
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW) != 0) {
            actor->routine.s_word = G5_RTN_IDLE;
            actor->boss_flags &= G5_BOSS_FLG_CLEAR_BUSY;
        }
        if (!(actor->timer_b.u & BIT_MASK_5)) {
            s32 n = 4;
            cnt = i = 0;
            do {
                u8 v = actor->crawl_order_idx.u;
                if (!((v >> i) & 1) && !((v >> (i + 4)) & 1)) {
                    arr[cnt] = i;
                    cnt++;
                }
                i++;
            } while (--n != 0);
            if (cnt != 0) {
                if (actor->player_dist.u < G5_DIST_CLOSE_MAX) {
                    actor->step_idx.s = 0;
                }
                birkin_g5_command_tentacle(
                    arr[(u32)(actor_rand_u8() & BYTE_MASK) % cnt],
                    k_birkin_g5_tentacle_cmd_tbl[actor->step_idx.s][(((s32)actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1]
                );
            }
        }
        actor->timer_b.u += 1;
        break;
    }
}

void birkin_g5_devour_think_noop(void) {

}

void birkin_g5_devour_player(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {


    Re2SVec fx_offset;

    switch (actor->routine.bytes.routine_2) {
    case G5_DEVOUR_GRAB_INIT:
        actor->anim_ctrl.s_word = G5_ANIM_DEVOUR_GRAB;
        actor->routine.bytes.routine_2 = 1;
        RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, BirkinG5Actor, actor);
        actor_sync_grapple_origin(&g_player_actor, anim_chunk, anim_delta, 0);
        g_player_state_word = G5_PL_RTN_GRAPPLED;
        ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->u208.s.sec_anim_tbl;
        ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->u208.s.sec_anim_data;
        ((Re2GameState *)g_game_state)->player_invuln_flg |= G5_PL_STATUS_LOCK;
        actor->dmg_type_flg |= S8_SIGN_BIT;
        actor->be_flg |= G5_BE_FLG_GRAPPLE;
        ((Re2GameState *)g_game_state)->pl_be_flag |= G5_SHADOW_RENDER_DEVOUR;
        ((Re2GameState *)g_game_state)->player_timer = actor->rot_u.s.rot_y.u + ANGLE_180;
        sndmgr_queue_actor_sfx(6, actor);
    case G5_DEVOUR_GRAB:
        if (actor->anim_ctrl.bytes.routine_1 == G5_DEVOUR_GRAB_SFX_FRAME) {
            sndmgr_queue_actor_sfx(7, actor);
        }
        if (actor->anim_ctrl.bytes.routine_1 >= G5_DEVOUR_BLOOD_START_FRAME && actor->anim_ctrl.bytes.routine_1 < G5_DEVOUR_BLOOD_END_FRAME) {
            Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            u32 r;
            fx_offset.vx = G5_ESP_OFS_JITTER_256 - (actor_rand_u8() & BYTE_MASK) * 2;
            fx_offset.vy = G5_ESP_OFS_JITTER_256 - (actor_rand_u8() & BYTE_MASK) * 2;
            fx_offset.vz = G5_ESP_OFS_JITTER_256 - (actor_rand_u8() & BYTE_MASK) * 2;
            r = actor_rand_u8();
            esp_spawn_basic(((r & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_MED_BASE), actor->rot_u.s.rot_y.u, &p[4].world_mtx, &fx_offset);
        }
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_FAST) != 0) {
            actor->routine.bytes.routine_2 = 2;
        }
        break;
    case G5_DEVOUR_CHEW_INIT:
        actor->anim_ctrl.s_word = G5_ANIM_DEVOUR_CHEW;
        actor->routine.bytes.routine_2 = 3;
        sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
        actor->timer_b.s = G5_DEVOUR_CHEW_FRAMES;
    case G5_DEVOUR_CHEW:
        {
            Re2PartsWork *p;
            skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_FAST);
            if (actor->timer_b.s != 0) {
                actor->timer_b.s--;
            }
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[2];
            if (actor->timer_b.s == 0 && RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_a < G5_JAW_CLOSE_THRESH) {
                actor->jaw_state.s = 0;
                actor->jaw_sub_state = 0;
            }
        }
        break;
    }
}

void birkin_g5_unused_01_noop(void) {

}

void birkin_g5_unused_02_noop(void) {

}

void birkin_g5_unused_03_noop(void) {

}

void birkin_g5_unused_04_noop(void) {

}

void birkin_g5_unused_05_noop(void) {

}

void birkin_g5_unused_06_noop(void) {

}

void birkin_g5_unused_07_noop(void) {

}

void birkin_g5_unused_08_noop(void) {

}

void birkin_g5_unused_09_noop(void) {

}

void birkin_g5_unused_10_noop(void) {

}

void birkin_g5_fx_flame_hit(Re2Actor *actor) {

    Re2SVec fx_offset;
    Re2PartsWork *p;
    void *m;

    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[2];
    fx_offset.vx = (u16)((Re2GameState *)g_game_state)->hit_pos_x - p->world_x.u.lo;
    fx_offset.vy = (u16)((Re2GameState *)g_game_state)->hit_pos_y - p->world_y.u.lo;
    fx_offset.vz = (u16)((Re2GameState *)g_game_state)->hit_pos_z - p->world_z.u.lo;
    m = &p->world_mtx;
    esp_spawn_basic(G5_ESP_FLAME_BIG, actor->rot_y.s, m, &fx_offset);
    esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G5_ESP_ACID_SPARK, actor->rot_y.s, m, &fx_offset);
    fx_offset.vx += G5_FX_FLAME_OFS_X;
    esp_spawn_basic(G5_ESP_FLAME_BIG, actor->rot_y.s, m, &fx_offset);
    fx_offset.vx -= G5_FX_FLAME_OFS_X;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_8000) | G5_ESP_FLAME_GROUP, actor->rot_y.s, m, &fx_offset);
    fx_offset.vz -= G5_FX_FLAME_OFS_Z1;
    fx_offset.vy = (fx_offset.vy + G5_ESP_OFS_JITTER_256) - (actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_8000) | G5_ESP_FLAME_GROUP, actor->rot_y.s, m, &fx_offset);
    fx_offset.vz -= G5_FX_FLAME_OFS_Z2;
    fx_offset.vy = (fx_offset.vy + G5_ESP_OFS_JITTER_256) - (actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_4000) | G5_ESP_FLAME_GROUP, actor->rot_y.s, m, &fx_offset);
    fx_offset.vz += G5_FX_FLAME_OFS_Z3;
    fx_offset.vy = (fx_offset.vy + G5_ESP_OFS_JITTER_256) - (actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_8000) | G5_ESP_FLAME_GROUP, actor->rot_y.s, m, &fx_offset);
    fx_offset.vz += G5_FX_FLAME_OFS_Z2;
    fx_offset.vy = (fx_offset.vy + G5_ESP_OFS_JITTER_256) - (actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_4000) | G5_ESP_FLAME_GROUP, actor->rot_y.s, m, &fx_offset);
}

void birkin_g5_fx_acid_hit(Re2Actor *actor) {

    Re2SVec fx_offset;
    Re2PartsWork *p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[2];
    fx_offset.vx = (u16)((Re2GameState *)g_game_state)->hit_pos_x - p->world_x.u.lo;
    fx_offset.vy = (u16)((Re2GameState *)g_game_state)->hit_pos_y - p->world_y.u.lo;
    fx_offset.vz = (u16)((Re2GameState *)g_game_state)->hit_pos_z - p->world_z.u.lo;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_10096) | G5_ESP_ACID_GROUP, actor->rot_y.s, &p->world_mtx, &fx_offset);
    fx_offset.vx += G5_FX_FLAME_OFS_X;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_10000) | G5_ESP_ACID_GROUP, actor->rot_y.s, &p->world_mtx, &fx_offset);
    fx_offset.vx -= G5_FX_FLAME_OFS_X;
    fx_offset.vz -= G5_FX_ACID_OFS_Z1;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_8000) | G5_ESP_ACID_GROUP, actor->rot_y.s, &p->world_mtx, &fx_offset);
    fx_offset.vz += G5_FX_ACID_OFS_Z2;
    fx_offset.vy = (s16)(fx_offset.vy + G5_ESP_OFS_JITTER_256) - (((s32)actor_rand_u8() & BYTE_MASK) * 2);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_8000) | G5_ESP_ACID_GROUP, actor->rot_y.s, &p->world_mtx, &fx_offset);
    fx_offset.vz = (s16)(fx_offset.vz - G5_FX_ACID_OFS_Z3) + (((s32)actor_rand_u8() & BYTE_MASK) * 2);
    fx_offset.vy = (s16)(fx_offset.vy + G5_ESP_OFS_JITTER_256) - (((s32)actor_rand_u8() & BYTE_MASK) * 2);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_6000) | G5_ESP_ACID_GROUP, actor->rot_y.s, &p->world_mtx, &fx_offset);
    fx_offset.vz = (s16)(fx_offset.vz + G5_ESP_OFS_JITTER_256) - (((s32)actor_rand_u8() & BYTE_MASK) * 2);
    fx_offset.vy = (s16)(fx_offset.vy + G5_ESP_OFS_JITTER_256) - (((s32)actor_rand_u8() & BYTE_MASK) * 2);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_6000) | G5_ESP_ACID_GROUP, actor->rot_y.s, &p->world_mtx, &fx_offset);
}

void birkin_g5_fx_explosive_hit(Re2Actor *actor) {

    Re2SVec sv;
    Re2PartsWork *p;

    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[2];
    sv.vx = (u16)((Re2GameState *)g_game_state)->hit_pos_x - p->world_x.u.lo;
    sv.vy = (u16)((Re2GameState *)g_game_state)->hit_pos_y - p->world_y.u.lo;
    sv.vz = (u16)((Re2GameState *)g_game_state)->hit_pos_z - p->world_z.u.lo;
    esp_spawn_basic(G5_ESP_FLAME_BIG, actor->rot_y.s, p->world_mtx, &sv);
    esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) | G5_ESP_ACID_SPARK, actor->rot_y.s, p->world_mtx, &sv);
}

void birkin_g5_fx_rocket_hit(Re2Actor *actor) {

    Re2SVec fx_offset;
    u8 *p1;
    u8 *p2;

    p1 = RE2_PTR_GET(actor->parts, u8);
    fx_offset.vx = G5_FX_RKT_P0_X1 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vy = G5_FX_RKT_P0_Y1 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vz = G5_ESP_OFS_JITTER_256 - (actor_rand_u8() & BYTE_MASK) * 2;
    p1 += G5_PARTS_ROOT_WORLD_OFF;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_10296) | G5_ESP_ROCKET_GROUP, actor->rot_y.s, p1, &fx_offset);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_6000) | G5_ESP_ACID_GROUP, actor->rot_y.s, p1, &fx_offset);

    fx_offset.vx = G5_FX_RKT_P0_X1 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vy = G5_FX_RKT_P0_Y2 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vz = G5_FX_RKT_P0_Z2 - (actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_10296) | G5_ESP_ROCKET_GROUP, actor->rot_y.s, p1, &fx_offset);

    fx_offset.vx = G5_FX_RKT_P0_X3 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vy = G5_FX_RKT_P0_Y3 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vz = -G5_FX_RKT_P0_Z3 - ((s32)actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_10296) | G5_ESP_ROCKET_GROUP, actor->rot_y.s, p1, &fx_offset);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_6000) | G5_ESP_ACID_GROUP, actor->rot_y.s, p1, &fx_offset);

    fx_offset.vx = G5_FX_RKT_P0_X4 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vy = G5_FX_RKT_P0_Y4 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vz = G5_FX_RKT_P0_Z4 - (actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_10296) | G5_ESP_ROCKET_GROUP, actor->rot_y.s, p1, &fx_offset);

    p2 = RE2_PTR_GET(actor->parts, u8);
    fx_offset.vx = G5_FX_RKT_P1_X - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vy = G5_FX_RKT_P0_Y4 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vz = G5_FX_RKT_P0_Z4 - (actor_rand_u8() & BYTE_MASK) * 2;
    p2 += G5_PARTS_PART1_WORLD_OFF;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_6696) | G5_ESP_ROCKET_GROUP, actor->rot_y.s, p2, &fx_offset);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_4000) | G5_ESP_ACID_GROUP, actor->rot_y.s, p2, &fx_offset);
}

void birkin_g5_damage_dispatch(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {


    Re2SVec sv1;
    Re2SVec sv2;
    Re2Matrix mat;

    if (actor->routine.bytes.routine_2 == 0) {
        s32 hit;
        s32 ang;

        sv1.vx = 0;
        sv1.vz = 0;
        sv1.vy = ((Re2GameState *)g_game_state)->pl_rot_y;
        gte_rot_matrix_yxz(&sv1, &mat);
        sv1.vx = FX_ONE;
        sv1.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
        hit = 0;
        if (sv1.vx < -G5_AIM_VX_THRESH && actor->routine.bytes.routine_1 != WPN_FLAMETHROWER && (actor->routine.bytes.routine_1 < WPN_GRENADE_EXPL || actor->routine.bytes.routine_1 > WPN_BOWGUN)) {
            u32 r;
            s32 px = ((Re2GameState *)g_game_state)->player_pos_x.w - G5_HIT_PLANE_OFS_X;
            sv2.vz = (sv1.vz * (actor->pos_x.w - px)) / sv1.vx;
            sv2.vx = actor->pos_x.s.lo + G5_HIT_PLANE_OFS_X;
            sv2.vy = -G5_HIT_Y_MID;
                if ((u8)(actor->hit_zone % 3) == 0) {
                    sv1.vy = -G5_HIT_Y_HIGH;
                }
                if ((u8)(actor->hit_zone % 3) == 2) {
                    sv1.vy = -G5_HIT_Y_LOW;
                }
                sv2.vz += ((Re2GameState *)g_game_state)->player_pos_z.s.lo;
                if (sv2.vz >= -G5_HIT_Z_CLAMP_CHK) {
                    sv2.vz = -G5_HIT_Z_MAX;
                }
                if (sv2.vz < -G5_HIT_Z_MIN) {
                    sv2.vz = -G5_HIT_Z_MIN;
                }
                if (actor->routine.bytes.routine_1 == WPN_KNIFE) {
                    sv2.vz = ((BirkinG5Split32 *)&RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork)[11].world_z)->s.lo;
                }
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_HEAVY_BASE), 0, &k_gte_identity_mtx, &sv2);
                sv2.vx += G5_HIT_BLOOD_PUSH_X;
                sv2.vz -= (actor_rand_u8() & BYTE_MASK) - G5_ESP_OFS_JITTER_128;
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE), 0, &k_gte_identity_mtx, &sv2);
                if (sv2.vz < -G5_HIT_EYE_Z_MAX) {
                    if (sv2.vz >= -G5_HIT_EYE_Z_MIN) {
                        hit = 1;
                    }
                }
        }
        ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo);
        if (hit == 1) {
            sv2.vx = actor->jaw_x.s.lo + G5_HIT_BLOOD_PUSH_X;
            sv2.vy = actor->jaw_y.s.lo;
            sv2.vz = actor->jaw_z.s.lo;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_HEAVY_BASE, (s16)ang, &k_gte_identity_mtx, &sv2);
            sv1.vx += G5_HIT_BLOOD_PUSH_X;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_HEAVY_BASE) | G5_ESP_BLOOD_ALT_BIT, (s16)ang, &k_gte_identity_mtx, &sv2);
            if (actor->routine.bytes.routine_1 != WPN_KNIFE) {
                sndmgr_queue_actor_sfx(8, actor);
            }
        }
        if (actor->routine.bytes.routine_1 == WPN_GRENADE_EXPL || actor->routine.bytes.routine_1 == WPN_ROCKET_LAUNCHER) {
            birkin_g5_fx_explosive_hit((Re2Actor *)actor);
        }
        if (actor->routine.bytes.routine_1 == WPN_GRENADE_FLAME) {
            birkin_g5_fx_flame_hit((Re2Actor *)actor);
        }
        if (actor->routine.bytes.routine_1 == WPN_GRENADE_ACID) {
            birkin_g5_fx_acid_hit((Re2Actor *)actor);
        }
        if (actor->routine.bytes.routine_1 == WPN_SPARK_SHOT) {
            birkin_g5_fx_rocket_hit((Re2Actor *)actor);
        }
        if (k_birkin_g5_flinch_weight_tbl[actor->routine.bytes.routine_1 - 1] >= G5_FLINCH_HEAVY_THRESH) {
            actor->hit_react_cnt.s = 7;
        }
        if (actor->boss_flags & 2) {
            actor->routine.s_word = actor->saved_state;
            if (actor->routine.bytes.routine_0 == RE2_ROUTINE_MOVE) {
                birkin_g5_ai_dispatch(actor, anim_chunk, anim_delta);
                return;
            }
        } else {
            actor->flinch_timer += k_birkin_g5_flinch_weight_tbl[actor->routine.bytes.routine_1 - 1];
            if (!(actor->boss_flags & 1)) {
                actor->boss_flags |= 1;
                actor->flinch_cnt.s = G5_FLINCH_DECAY_TICKS;
            }
            if (actor->flinch_timer < G5_FLINCH_ACCUM_LIMIT) {
                actor->routine.s_word = actor->saved_state;
                birkin_g5_ai_dispatch(actor, anim_chunk, anim_delta);
                return;
            }
            actor->flinch_timer = 0;
            actor->flinch_cnt.s = 0;
            actor->boss_flags &= ~1;
        }
    }
    birkin_g5_damage_flinch(actor, anim_chunk, anim_delta);
}

void birkin_g5_damage_flinch(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {
    actor->boss_flags |= 2;
    switch (actor->routine.bytes.routine_2) {
    case G5_FLINCH_INIT:
        actor->anim_ctrl.s_word = G5_ANIM_FLINCH;
        actor->routine.bytes.routine_2 = 1U;
        sndmgr_queue_actor_sfx(G5_SFX_FLINCH, actor);

    case G5_FLINCH_PLAY:
        if (actor->anim_ctrl.bytes.routine_1 == G5_FLINCH_SFX_FRAME) {
            sndmgr_queue_actor_sfx(9, actor);
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), 0);
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW) != 0) {
            actor->routine.s_word = G5_RTN_IDLE;
            actor->boss_flags &= G5_BOSS_FLG_CLEAR_BUSY;
        }
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void birkin_g5_death_dispatch(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {
    birkin_g5_death_collapse(actor, anim_chunk, anim_delta);
}

void birkin_g5_death_collapse(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {


    Re2SVec fx_pos;
    Re2SVec aim_vec;
    Re2Matrix rot_mtx;
    u8 idle_tentacles[8];
    Re2PartsWork *p;
    s32 cnt;
    s32 tmp;
    s32 i;

    switch (actor->routine.bytes.routine_2) {
    case G5_DEATH_INIT: {
        s32 flag;
        aim_vec.vx = 0;
        aim_vec.vz = 0;
        aim_vec.vy = ((Re2GameState *)g_game_state)->pl_rot_y;
        gte_rot_matrix_yxz(&aim_vec, &rot_mtx);
        aim_vec.vx = FX_ONE;
        aim_vec.vy = 0;
        gte_apply_matrix_sv_asm(&rot_mtx, &aim_vec, &aim_vec);
        flag = 0;
        if (aim_vec.vx < -G5_AIM_VX_THRESH) {
            u8 c = actor->routine.bytes.routine_1;
            if (c != WPN_FLAMETHROWER && (c < WPN_GRENADE_EXPL || c >= WPN_COLT_SAA)) {
                s32 px = ((Re2GameState *)g_game_state)->player_pos_x.w - G5_HIT_PLANE_OFS_X;
                s32 dz = (s32)(aim_vec.vz * (actor->pos_x.w - px)) / aim_vec.vx;
                fx_pos.vz = dz;
                fx_pos.vx = actor->pos_x.u.lo + G5_HIT_PLANE_OFS_X;
                fx_pos.vy = -G5_HIT_Y_MID;
                if ((u8)(actor->hit_zone % 3U) == 0) {
                    aim_vec.vy = -G5_HIT_Y_HIGH;
                }
                if ((u8)(actor->hit_zone % 3U) == 2) {
                    aim_vec.vy = -G5_HIT_Y_LOW;
                }
                fx_pos.vz += (u16)((Re2GameState *)g_game_state)->player_pos_z.w;
                if (fx_pos.vz >= -G5_HIT_Z_CLAMP_CHK) {
                    fx_pos.vz = -G5_HIT_Z_MAX;
                }
                if (fx_pos.vz < -G5_HIT_Z_MIN) {
                    fx_pos.vz = -G5_HIT_Z_MIN;
                }
                if (actor->routine.bytes.routine_1 == WPN_KNIFE) {
                    fx_pos.vz = ((BirkinG5Split32 *)&RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork)[11].world_z)->u.lo;
                }
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_HEAVY_BASE), 0, &k_gte_identity_mtx, &fx_pos);
                fx_pos.vx += G5_HIT_BLOOD_PUSH_X;
                fx_pos.vz = (u16)fx_pos.vz - ((actor_rand_u8() & BYTE_MASK) - (u32)G5_ESP_OFS_JITTER_128);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE), 0, &k_gte_identity_mtx, &fx_pos);
                if (fx_pos.vz < -G5_HIT_EYE_Z_MAX) {
                    if (fx_pos.vz >= -G5_HIT_EYE_Z_MIN) {
                        flag = 1;
                    }
                }
            }
        }
        tmp = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, (s16)((Re2GameState *)g_game_state)->player_pos_x.w, (s16)((Re2GameState *)g_game_state)->player_pos_z.w);
        if (flag == 1) {
            fx_pos.vx = actor->jaw_x.u.lo + G5_HIT_BLOOD_PUSH_X;
            fx_pos.vy = actor->jaw_y.u.lo;
            fx_pos.vz = actor->jaw_z.u.lo;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_HEAVY_BASE, (s16)tmp, &k_gte_identity_mtx, &fx_pos);
            aim_vec.vx += G5_HIT_BLOOD_PUSH_X;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_HEAVY_BASE) | G5_ESP_BLOOD_ALT_BIT, (s16)tmp, &k_gte_identity_mtx, &fx_pos);
            if (actor->routine.bytes.routine_1 != WPN_KNIFE) {
                sndmgr_queue_actor_sfx(8, actor);
            }
        }
        if (actor->routine.bytes.routine_1 == WPN_GRENADE_EXPL || actor->routine.bytes.routine_1 == WPN_ROCKET_LAUNCHER) {
            birkin_g5_fx_explosive_hit((Re2Actor *)actor);
        }
        if (actor->routine.bytes.routine_1 == WPN_GRENADE_FLAME) {
            birkin_g5_fx_flame_hit((Re2Actor *)actor);
        }
        if (actor->routine.bytes.routine_1 == WPN_GRENADE_ACID) {
            birkin_g5_fx_acid_hit((Re2Actor *)actor);
        }
        if (actor->routine.bytes.routine_1 == WPN_SPARK_SHOT) {
            birkin_g5_fx_rocket_hit((Re2Actor *)actor);
        }
        actor->hit_react_cnt.u = G5_DEATH_RUMBLE_FRAMES;
        if (actor->boss_flags & 2) {
            actor->hp = 0;
            actor->routine.s_word = actor->saved_state;
            actor->boss_flags |= 4;
            if (actor->routine.bytes.routine_0 == RE2_ROUTINE_MOVE) {
                birkin_g5_ai_dispatch(actor, anim_chunk, anim_delta);
                return;
            }
            birkin_g5_damage_flinch(actor, anim_chunk, anim_delta);
            return;
        }
        actor->hp = -1;
        actor->anim_ctrl.s_word = G5_ANIM_DEATH_A;
        actor->routine.bytes.routine_2 = 1;
        actor->event_flags |= 2;
        sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        actor->dmg_type_flg |= S8_SIGN_BIT;
        cnt = 7;
        do {
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE), actor->rot_u.s.rot_y.s, p->world_mtx, 0);
            p++;
        } while (--cnt != 0);
        actor->jaw_state.s = 5;
        actor->jaw_sub_state = 0;
        actor->step_idx.u = 0;
        actor->boss_flg_a.u |= 2;
        sndmgr_queue_actor_sfx(G5_SFX_DEATH_ROAR, actor);
        pad_rumble_add_large(G5_RUMBLE_DEATH_HOLD_DUR, G5_RUMBLE_POWER_AGONY, 0);
        pad_rumble_add_ramp(G5_RUMBLE_DEATH_FADE_DUR, G5_RUMBLE_POWER_AGONY, 0, G5_RUMBLE_DEATH_HOLD_DUR);
        pad_rumble_add_ramp(G5_RUMBLE_DEATH_PULSE_DUR, G5_RUMBLE_POWER_AGONY, G5_RUMBLE_POWER_PULSE, G5_RUMBLE_DEATH_P1_DLY);
        pad_rumble_add_ramp(G5_RUMBLE_DEATH_PULSE_DUR, G5_RUMBLE_POWER_PULSE, G5_RUMBLE_POWER_AGONY, G5_RUMBLE_DEATH_P2_DLY);
        pad_rumble_add_ramp(G5_RUMBLE_DEATH_PULSE_DUR, G5_RUMBLE_POWER_AGONY, G5_RUMBLE_POWER_PULSE, G5_RUMBLE_DEATH_P3_DLY);
        pad_rumble_add_ramp(G5_RUMBLE_DEATH_PULSE_DUR, G5_RUMBLE_POWER_PULSE, G5_RUMBLE_POWER_AGONY, G5_RUMBLE_DEATH_P4_DLY);
        pad_rumble_add_ramp(G5_RUMBLE_DEATH_PULSE_DUR, G5_RUMBLE_POWER_AGONY, G5_RUMBLE_POWER_PULSE, G5_RUMBLE_DEATH_P5_DLY);
        pad_rumble_add_ramp(G5_RUMBLE_DEATH_PULSE_DUR, G5_RUMBLE_POWER_PULSE, G5_RUMBLE_POWER_AGONY, G5_RUMBLE_DEATH_P6_DLY);
        pad_rumble_add_ramp(G5_RUMBLE_DEATH_PULSE_DUR, G5_RUMBLE_POWER_AGONY, G5_RUMBLE_POWER_PULSE, G5_RUMBLE_DEATH_P7_DLY);
        pad_rumble_add_ramp(G5_RUMBLE_DEATH_PULSE_DUR, G5_RUMBLE_POWER_PULSE, G5_RUMBLE_POWER_AGONY, G5_RUMBLE_DEATH_P8_DLY);
    }
    case G5_DEATH_AGONY_A: {
        s32 idx;
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW) != 0) {
            actor->routine.bytes.routine_2 = 2;
            actor->anim_ctrl.s_word = G5_ANIM_DEATH_B;
            actor->timer_a.u = G5_DEATH_AGONY_B_FRAMES;
        }
        idx = actor->step_idx.s >> 4;
        if (idx < 3) {
            s32 next = idx + 1;
            s32 d0, d1, d2;
            fx_pos.vx = k_birkin_g5_death_path_pts[idx].vx;
            fx_pos.vy = k_birkin_g5_death_path_pts[idx].vy;
            fx_pos.vz = k_birkin_g5_death_path_pts[idx].vz;
            aim_vec.vx = k_birkin_g5_death_path_pts[next].vx - k_birkin_g5_death_path_pts[idx].vx;
            aim_vec.vy = k_birkin_g5_death_path_pts[next].vy - k_birkin_g5_death_path_pts[idx].vy;
            aim_vec.vz = k_birkin_g5_death_path_pts[next].vz - k_birkin_g5_death_path_pts[idx].vz;
            d0 = aim_vec.vx / G5_DEATH_PATH_SUBSTEPS;
            aim_vec.vx = (actor->step_idx.u & BIT_MASK_4) * d0;
            d1 = aim_vec.vy / G5_DEATH_PATH_SUBSTEPS;
            aim_vec.vy = (actor->step_idx.u & BIT_MASK_4) * d1;
            d2 = aim_vec.vz / G5_DEATH_PATH_SUBSTEPS;
            aim_vec.vz = (actor->step_idx.u & BIT_MASK_4) * d2;
            fx_pos.vx += aim_vec.vx;
            fx_pos.vy += aim_vec.vy;
            fx_pos.vz += aim_vec.vz;
            p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_HEAVY_BASE), actor->rot_u.s.rot_y.s, p[2].world_mtx, &fx_pos);
            actor->step_idx.u += 1;
        }
        if (actor->anim_ctrl.bytes.routine_1 == G5_DEATH_PATH_RESET_FRAME) {
            actor->step_idx.u = 0;
        }
        if (!(actor->anim_ctrl.bytes.routine_1 & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((actor->crawl_order_idx.u >> i) & 1) && !((actor->crawl_order_idx.u >> (i + 4)) & 1)) {
                    idle_tentacles[n] = i;
                    n++;
                }
                i++;
            } while (--cnt != 0);
            if (n != 0) {
                birkin_g5_command_tentacle(idle_tentacles[(actor_rand_u8() & BYTE_MASK) % n], G5_TENT_CMD_DEATH_THRASH);
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(G5_RUMBLE_THRASH_DUR, G5_RUMBLE_POWER_MAX, 0);
            }
        }
        break;
    }
    case G5_DEATH_AGONY_B:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW) != 0) {
            actor->anim_ctrl.s_word = G5_ANIM_DEATH_A;
            if (!(actor_rand_u8() & 3)) {
                actor->anim_ctrl.s_word = G5_ANIM_FLINCH;
            }
        }
        actor->timer_a.s -= 1;
        if (actor->timer_a.s == -1) {
            Re2PartsWork *base;
            actor->routine.bytes.routine_2 = 3;
            actor->boss_flags |= 8;
            birkin_g5_set_eye_target(0, 0, 0);
            birkin_g5_set_eye_target(1, 0, 0);
            base = RE2_PTR_GET(actor->parts, Re2PartsWork);
            base[2].flags |= G5_PART_FLG_SCALE_EN;
            p = &base[2];
            p->scale_x = FX_ONE;
            p->scale_y = FX_ONE;
            p->scale_z = FX_ONE;
            actor->anim_ctrl.s_word = G5_ANIM_DEATH_SLUMP;
            pad_rumble_add_large(5, G5_RUMBLE_POWER_SLUMP, 0);
            pad_rumble_add_ramp(G5_RUMBLE_POWER_SLUMP, G5_RUMBLE_POWER_SLUMP, 0, 5);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_small(3, 5);
            pad_rumble_add_small(2, G5_RUMBLE_SLUMP_DLY_2);
            pad_rumble_add_small(3, G5_RUMBLE_SLUMP_DLY_3);
            pad_rumble_add_small(3, G5_RUMBLE_SLUMP_DLY_4);
            pad_rumble_add_small(2, G5_RUMBLE_SLUMP_DLY_5);
            pad_rumble_add_small(3, G5_RUMBLE_SLUMP_DLY_6);
            pad_rumble_add_small(3, G5_RUMBLE_SLUMP_DLY_7);
            pad_rumble_add_small(2, G5_RUMBLE_SLUMP_DLY_8);
            pad_rumble_add_small(2, G5_RUMBLE_SLUMP_DLY_9);
            pad_rumble_add_small(2, G5_RUMBLE_SLUMP_DLY_10);
            pad_rumble_add_small(1, G5_RUMBLE_SLUMP_DLY_11);
        }
        if (!(actor->anim_ctrl.bytes.routine_1 & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((actor->crawl_order_idx.u >> i) & 1) && !((actor->crawl_order_idx.u >> (i + 4)) & 1)) {
                    idle_tentacles[n] = i;
                    n++;
                }
                i++;
            } while (--cnt != 0);
            if (n != 0) {
                birkin_g5_command_tentacle(idle_tentacles[(actor_rand_u8() & BYTE_MASK) % n], G5_TENT_CMD_DEATH_THRASH);
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(G5_RUMBLE_THRASH_DUR, G5_RUMBLE_POWER_MAX, 0);
            }
        }
        break;
    case G5_DEATH_SLUMP_ANIM:
        if (!(actor->timer_a.u & 1)) {
            actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        }
    case G5_DEATH_COLLAPSE_MORPH: {
        s16 val;
        s32 y;
        actor->timer_a.s += 1;
        if (actor->timer_a.u & 1) {
            p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            if ((p->tint_color & BYTE_MASK) != G5_TINT_DARK_R) {
                p->tint_color -= 1;
            }
            if ((p->tint_color & G5_TINT_MASK_G) != G5_TINT_DARK_G) {
                p->tint_color -= G5_TINT_STEP_G;
            }
            if ((p->tint_color & G5_TINT_MASK_B) != G5_TINT_DARK_B) {
                p->tint_color -= G5_TINT_STEP_B;
            }
            p->prim_ptr = RE2_BE32(camutil_bswap32(p->tint_color)) | BYTE_MASK;
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[2];
            if ((p->tint_color & BYTE_MASK) != G5_TINT_DARK_R) {
                p->tint_color -= 1;
            }
            if ((p->tint_color & G5_TINT_MASK_G) != G5_TINT_DARK_G) {
                p->tint_color -= G5_TINT_STEP_G;
            }
            if ((p->tint_color & G5_TINT_MASK_B) != G5_TINT_DARK_B) {
                p->tint_color -= G5_TINT_STEP_B;
            }
            p->prim_ptr = RE2_BE32(camutil_bswap32(p->tint_color)) | BYTE_MASK;
        }
        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[2];
        val = RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_c;
        tmp = G5_COLLAPSE_STEP_PHASE0;
        if (val >= G5_COLLAPSE_PHASE3) {
            tmp = 4;
        } else if (val >= G5_COLLAPSE_PHASE2) {
            tmp = 8;
        } else if (val >= G5_COLLAPSE_PHASE1) {
            tmp = G5_COLLAPSE_STEP_PHASE1;
        }
        RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_c += tmp;
        if (RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_c >= G5_COLLAPSE_DONE) {
            actor->routine.bytes.routine_2 = 5;
        }
        y = G5_PART2_TRANS_Y - ((s32)(RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_c * G5_COLLAPSE_DROP_Y) / FX_ONE);
        p->local_ty = y;
        actor->pos_y = G5_PART2_TRANS_Y - y;
        break;
    }
    case G5_DEATH_DONE:
        break;
    }
}

void birkin_g5_attack_dispatch(void *actor, s32 anim_chunk, s32 anim_delta) {
    RE2_FPTR_GET(k_birkin_g5_attack_pl_hit_tbl[((BirkinG5Actor *)actor)->routine.bytes.routine_1], BirkinG5StateFn)(actor, anim_chunk, anim_delta);
}

void birkin_g5_attack_noop(void) {

}

void birkin_g5_corpse_noop(void) {

}

void birkin_g5_player_hit_dispatch(void *actor, s32 anim_chunk, s32 anim_delta) {
    RE2_FPTR_GET(k_birkin_g5_attack_pl_hit_tbl[((BirkinG5Actor *)actor)->routine.bytes.routine_1], BirkinG5StateFn)(actor, anim_chunk, anim_delta);
}

void birkin_g5_player_hit_noop(void) {

}

void birkin_g5_player_hit_alt_noop(void) {

}

void birkin_g5_player_dead_dispatch(void *actor, s32 anim_chunk, s32 anim_delta) {
    RE2_FPTR_GET(k_birkin_g5_pl_dead_tbl[((BirkinG5Actor *)actor)->routine.bytes.routine_1], BirkinG5StateFn)(actor, anim_chunk, anim_delta);
}

void birkin_g5_player_dead_devour(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {


    s32 pad[2];

    switch (actor->routine.bytes.routine_2) {
    case G5_PL_DEVOUR_INIT:
        actor->anim_ctrl.s_word = G5_ANIM_PL_DEVOUR_START;
        actor->routine.bytes.routine_2 = 1;
        ((Re2GameState *)g_game_state)->status_flg |= G5_PL_STATUS_DEVOUR;
        actor->boss_flg_a.s = 1;
        actor->dmg_type_flg |= S8_SIGN_BIT;
        sndmgr_queue_sfx_3d(G5_SFX_PL_DEVOUR, &actor->pos_x);
    case G5_PL_DEVOUR_PULL:
        actor->pos_x.w += (actor->grapple_ofs_x - actor->pos_x.w) >> 1;
        actor->pos_z.w += (actor->grapple_ofs_z - actor->pos_z.w) >> 1;
        actor_turn_toward_yaw(actor, actor->timer_b.s, ANGLE_22_5);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_FAST);
        if (actor->anim_ctrl.bytes.routine_1 == 8) {
            actor->routine.bytes.routine_2 = 2;
            actor->rot_u.s.rot_y.u = actor->timer_b.s;
            sndmgr_queue_sfx_3d(G5_SFX_PL_DEVOUR, &actor->pos_x);
        }
        break;
    case G5_PL_DEVOUR_FINISH:
        ((Re2GameState *)g_game_state)->pl_rot_y += ANGLE_180;
        actor_apply_grapple_offset(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), 0);
        ((Re2GameState *)g_game_state)->pl_rot_y -= ANGLE_180;
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_chunk), RE2_PTR(void, anim_delta), G5_ANIM_STEP_FAST) != 0) {
            actor->routine.bytes.routine_2 = 3;
        }
        break;
    }
}

s32 birkin_g5_init_morph(void *actor, s32 buf_ptr) {
    BirkinG5Actor *w = (BirkinG5Actor *)actor;
    return RE2_PTR_ADDR(skin_alloc_joint_blend_bufs(w, RE2_PTR_GET(w->parts, Re2PartsWork), &g_birkin_g5_skin_joint_1, skin_alloc_joint_blend_bufs(w, RE2_PTR_GET(w->parts, Re2PartsWork), &g_birkin_g5_skin_joint_0, RE2_PTR(void, buf_ptr))));
}

void birkin_g5_step_morph(void *actor) {
    BirkinG5Actor *w = (BirkinG5Actor *)actor;
    s32 pad[8];
    Re2PartsWork *parts;
    void *root_rot_mtx;
    void *base_world_mtx;

    root_rot_mtx = w->rot_mtx;
    parts = RE2_PTR_GET(w->parts, Re2PartsWork);
    gte_rot_matrix_yxz(w->rot_u.rot, root_rot_mtx);
    base_world_mtx = parts[0].world_mtx;
    gte_comp_matrix_asm(root_rot_mtx, parts[0].local_mtx, base_world_mtx);
    gte_comp_matrix_asm(base_world_mtx, parts[1].local_mtx, parts[1].world_mtx);
    gte_comp_matrix_asm(base_world_mtx, parts[2].local_mtx, parts[2].world_mtx);
    gte_comp_matrix_asm(base_world_mtx, parts[3].local_mtx, parts[3].world_mtx);
    skin_blend_joint_vertices(w, parts, &g_birkin_g5_skin_joint_0);
    skin_blend_joint_vertices(w, parts, &g_birkin_g5_skin_joint_1);
    skin_submit_scaled_part_dl(w, parts);
}

void birkin_g5_jaw_dispatch(void *actor, void *jaw_part) {
    BirkinG5Actor *w = (BirkinG5Actor *)actor;
    Re2PartsWork *p = (Re2PartsWork *)jaw_part;
    RE2_FPTR_GET(k_birkin_g5_jaw_state_tbl[w->jaw_state.u], k_birkin_g5_jaw_state_tbl_PcFn)(w, p);
    morph_anim_eval_verts_only(w, p, RE2_PTR(void, p->tex_param_3), RE2_PTR_GET(p->morph_weights, Re2MorphWork));
}

void birkin_g5_jaw_idle_chomp(BirkinG5Actor *actor, Re2PartsWork *jaw_part) {


    switch (actor->jaw_sub_state) {
    case G5_JAW_IDLE_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_u.s.speed.s = (actor_rand_u8() & BIT_MASK_5) + G5_JAW_IDLE_TIMER_BASE;
        actor->jaw_u.s.hold.s = 6;
        actor->jaw_phase.s = 0;
    case G5_JAW_IDLE_OPEN:
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight != 0) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight >>= 1;
        }
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a += actor->jaw_u.s.hold.s;
        if (actor->jaw_u.s.hold.s < G5_JAW_IDLE_OPEN_SPD_MAX && actor->jaw_phase.s == 0) {
            actor->jaw_u.s.hold.s += 6;
            if (actor->jaw_u.s.hold.s >= G5_JAW_IDLE_OPEN_SPD_MAX) {
                actor->jaw_phase.s = 1;
                actor->jaw_u.s.hold.s = G5_JAW_IDLE_OPEN_SPD_MAX;
            }
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a > G5_JAW_IDLE_OPEN_MAX) {
            actor->jaw_u.s.hold.s -= 6;
            if (actor->jaw_u.s.hold.s < 0) {
                actor->jaw_sub_state = 2;
                actor->jaw_u.s.hold.s = 8;
                actor->jaw_phase.s = 0;
            }
        }
        break;
    case G5_JAW_IDLE_CLOSE:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a -= actor->jaw_u.s.hold.s;
        if (actor->jaw_u.s.hold.s < G5_JAW_IDLE_CLOSE_SPD_MAX && actor->jaw_phase.s == 0) {
            actor->jaw_u.s.hold.s += 8;
            if (actor->jaw_u.s.hold.s >= G5_JAW_IDLE_CLOSE_SPD_MAX) {
                actor->jaw_phase.s = 1;
                actor->jaw_u.s.hold.s = G5_JAW_IDLE_CLOSE_SPD_MAX;
            }
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a < -G5_JAW_IDLE_CLOSE_MIN) {
            actor->jaw_u.s.hold.s -= 8;
            if (actor->jaw_u.s.hold.s < 0) {
                actor->jaw_sub_state = 1;
                actor->jaw_u.s.hold.s = 6;
                actor->jaw_phase.s = 0;
            }
        }
        break;
    default:
        return;
    }

    if (actor->player_dist.s < G5_DIST_DEVOUR_MAX && actor->eye_target_idx.u == 0 &&
        actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_11_25) == 0 &&
        ((Re2GameState *)g_game_state)->player_invuln_flg == 0 && !(actor->boss_flags & 4)) {
        actor->jaw_state.s = 1;
        actor->jaw_sub_state = 0;
        if (((Re2GameState *)g_game_state)->pl_hp <= 0 && actor->hp >= 0) {
            actor->routine.s_word = G5_RTN_DEVOUR;
            pl_apply_damage(G5_DEVOUR_DAMAGE, 0);
            ((Re2GameState *)g_game_state)->player_invuln_flg |= G5_PL_STATUS_LOCK;
            actor->jaw_state.s = 4;
            actor->jaw_sub_state = 0;
            ((Re2GameState *)g_game_state)->sys_flags |= G5_SYSFLG_DEVOUR_CAM;
        }
    }
}

void birkin_g5_jaw_bite_lunge(BirkinG5Actor *actor, Re2PartsWork *jaw_part) {


    Re2SVec fx_offset;

    switch (actor->jaw_sub_state) {
    case G5_JAW_BITE_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_u.s.speed.u = 0;
        actor->jaw_u.s.hold.u = 0;
        actor->jaw_phase.s = 0;
    case G5_JAW_BITE_WINDUP:
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight != 0) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight >>= 1;
        }
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a -= actor->jaw_u.s.speed.s;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a < -G5_JAW_WIDE_OPEN_MIN) {
            actor->jaw_sub_state = 2;
        }
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight += actor->jaw_u.s.speed.s >> 1;
        actor->jaw_u.s.speed.u += G5_JAW_WINDUP_ACCEL;
        break;
    case G5_JAW_BITE_LUNGE:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a += actor->jaw_u.s.speed.s;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a > 0) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a = 0;
        }
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight += actor->jaw_u.s.speed.s;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight >= G5_JAW_LUNGE_PEAK) {
            actor->jaw_sub_state = 3;
            actor->jaw_u.s.hold.u = G5_JAW_BITE_HOLD_TICKS;
            sndmgr_queue_actor_sfx(6, actor);
        }
        actor->pos_x.w += actor->jaw_u.s.speed.s >> 3;
        if (actor->pos_x.w >= G5_POS_X_LUNGE_CAP) {
            actor->pos_x.w -= actor->jaw_u.s.speed.s >> 3;
        }
        if ((actor->jaw_u.s.speed.s >> 3) >= G5_JAW_LUNGE_RUMBLE_SPD) {
            actor->hit_react_cnt.u = 4;
        }
        actor->hit_cyl_z += G5_JAW_LUNGE_REACH_STEP;
        if (actor->hit_cyl_z >= G5_JAW_LUNGE_REACH_CAP) {
            actor->hit_cyl_z = G5_JAW_LUNGE_REACH_MAX;
        }
        actor->jaw_x.w += G5_JAW_LUNGE_HIT_OFS_X;
        if (actor_within_xz_dist(&actor->jaw_x.w, &g_player_pos, G5_JAW_LUNGE_HIT_RAD) != 0 &&
            (((Re2GameState *)g_game_state)->player_invuln_flg == 0 ||
             (actor->jaw_phase.s == 0 && ((Re2GameState *)g_game_state)->pl_hp >= 0 &&
              (u8)((Re2GameState *)g_game_state)->pl_routine_0 == 5 && ((Re2GameState *)g_game_state)->pl_r_no_1 < 2))) {
            pl_apply_damage(G5_BITE_DAMAGE, 1);
            if ((RE2_PTR_ADDR(jaw_part) << 1) & 1U) {
                pad_rumble_add_small(0, (s32)RE2_PTR_ADDR(jaw_part));
            }
            g_player_state_word = G5_PL_RTN_DAMAGE_KB;
            RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, void, actor);
            ((Re2GameState *)g_game_state)->player_invuln_flg |= G5_PL_STATUS_LOCK;
            actor->jaw_phase.s = G5_BITE_BLOOD_DURATION;
            sndmgr_queue_actor_sfx(G5_SFX_BITE_CRUNCH, actor);
            pad_rumble_add_small(8, 0);
            pad_rumble_add_large(G5_RUMBLE_BITE_HIT_DUR, G5_RUMBLE_POWER_MAX, 4);
        }
        actor->jaw_x.w -= G5_JAW_LUNGE_HIT_OFS_X;
        actor->jaw_u.s.speed.u += G5_JAW_LUNGE_ACCEL;
        break;
    case G5_JAW_BITE_HOLD:
        if (--actor->jaw_u.s.hold.s == -1) {
            actor->jaw_sub_state = 4;
        }
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight = ((u16)RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight + G5_JAW_HOLD_JITTER) - ((actor->jaw_u.s.hold.u & 1) << 8);
        break;
    case G5_JAW_BITE_RETRACT:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight -= G5_JAW_RETRACT_STEP;
        actor->jaw_x.w += G5_JAW_LUNGE_HIT_OFS_X;
        if (actor_within_xz_dist(&actor->jaw_x.w, &g_player_pos, G5_JAW_RETRACT_NEAR_RAD) != 0) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight -= G5_JAW_RETRACT_NEAR_STEP;
        }
        actor->jaw_x.w -= G5_JAW_LUNGE_HIT_OFS_X;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight < 0) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight = 0;
            actor->jaw_state.s = 0;
            actor->jaw_sub_state = 0;
            actor->eye_target_idx.s = 5;
        }
        actor->hit_cyl_z -= G5_JAW_RETRACT_REACH_STEP;
        if (actor->hit_cyl_z < G5_HIT_CYL_Z) {
            actor->hit_cyl_z = G5_HIT_CYL_Z;
        }
        break;
    }
    if (actor->jaw_phase.s != 0) {
        Re2PartsWork *p1 = RE2_PTR_GET(actor->parts, Re2PartsWork);
        Re2PartsWork *p2;
        actor->jaw_phase.u -= 1;
        fx_offset.vx = G5_FX_BITE_BLOOD_X1;
        fx_offset.vy = ((actor_rand_u8() & BYTE_MASK) * 2) + G5_FX_BITE_BLOOD_Y_BASE;
        fx_offset.vz = (actor_rand_u8() & BYTE_MASK) + G5_ESP_OFS_JITTER_128;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_BITE_BASE), actor->rot_u.s.rot_y.s, p1[4].world_mtx, &fx_offset);
        fx_offset.vx = G5_FX_BITE_BLOOD_X2;
        fx_offset.vy = ((actor_rand_u8() & BYTE_MASK) * 2) + G5_FX_BITE_BLOOD_Y_BASE;
        fx_offset.vz = (actor_rand_u8() & BYTE_MASK) + G5_ESP_OFS_JITTER_128;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_BITE_BASE), actor->rot_u.s.rot_y.s, p1[4].world_mtx, &fx_offset);
        p2 = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork);
        fx_offset.vx = G5_ESP_OFS_JITTER_256 - ((actor_rand_u8() & BYTE_MASK) * 2);
        fx_offset.vy = 0;
        fx_offset.vz = G5_ESP_OFS_JITTER_256 - ((actor_rand_u8() & BYTE_MASK) * 2);
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_MED_BASE), 0, p2->world_mtx, &fx_offset);
    }
}

void birkin_g5_jaw_recoil(void *actor, void *jaw_part) {
    BirkinG5Actor *w = (BirkinG5Actor *)actor;
    Re2PartsWork *p = (Re2PartsWork *)jaw_part;
    u8 sub_state;
    Re2MorphWork *morph_ctrl;

    sub_state = w->jaw_sub_state;
    switch (sub_state) {
    case G5_JAW_RECOIL_INIT:
        w->jaw_sub_state = 1U;
        w->jaw_u.s.speed.u = G5_JAW_RECOIL_VEL_INIT;
        w->jaw_phase.s = G5_JAW_RECOIL_STEPS_U;
        w->jaw_flags.u = G5_JAW_RECOIL_STEPS_U;
        w->jaw_u.s.hold.s = 1;
    case G5_JAW_RECOIL_OSCILLATE:
        morph_ctrl = RE2_PTR_GET(p->morph_weights, Re2MorphWork);
        morph_ctrl->weight_b += w->jaw_u.s.speed.u;
        w->jaw_u.s.speed.u -= w->jaw_u.s.hold.s * 4;
        if (--w->jaw_phase.s == -1) {
            w->jaw_phase.s = w->jaw_flags.u;
            w->jaw_flags.u -= 1;
            w->jaw_u.s.hold.s *= -1;
            if (w->jaw_phase.s == 0) {
                w->jaw_state.u = 0;
                w->jaw_sub_state = 0U;
            }
        }
        break;
    }
}

void birkin_g5_jaw_intro_roar(BirkinG5Actor *actor, Re2PartsWork *jaw_part) {

    switch (actor->jaw_sub_state) {
    case G5_JAW_ROAR_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_u.s.speed.s = (actor_rand_u8() & BIT_MASK_5) + G5_JAW_ROAR_TIMER_BASE;
        actor->jaw_u.s.hold.s = 6;
        actor->jaw_phase.s = 0;
    case G5_JAW_ROAR_OPEN:
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight != 0) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight >>= 1;
        }
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a += actor->jaw_u.s.hold.s;
        if (actor->jaw_u.s.hold.s < G5_JAW_IDLE_OPEN_SPD_MAX && actor->jaw_phase.s == 0) {
            actor->jaw_u.s.hold.s += 6;
            if (actor->jaw_u.s.hold.s >= G5_JAW_IDLE_OPEN_SPD_MAX) {
                actor->jaw_phase.s = 1;
                actor->jaw_u.s.hold.s = G5_JAW_IDLE_OPEN_SPD_MAX;
            }
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a >= G5_JAW_ROAR_OPEN_MAX) {
            actor->jaw_u.s.hold.s -= 6;
            if (actor->jaw_u.s.hold.s < 0) {
                actor->jaw_sub_state = 2;
                actor->jaw_u.s.hold.s = 8;
                actor->jaw_phase.s = 0;
            }
        }
        break;
    case G5_JAW_ROAR_CLOSE:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a -= actor->jaw_u.s.hold.s;
        if (actor->jaw_u.s.hold.s < G5_JAW_IDLE_CLOSE_SPD_MAX && actor->jaw_phase.s == 0) {
            actor->jaw_u.s.hold.s += 8;
            if (actor->jaw_u.s.hold.s >= G5_JAW_IDLE_CLOSE_SPD_MAX) {
                actor->jaw_phase.s = 1;
                actor->jaw_u.s.hold.s = G5_JAW_IDLE_CLOSE_SPD_MAX;
            }
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a < -G5_JAW_ROAR_CLOSE_MIN) {
            actor->jaw_u.s.hold.s -= 8;
            if (actor->jaw_u.s.hold.s < 0) {
                actor->jaw_sub_state = 1;
                actor->jaw_u.s.hold.s = 6;
                actor->jaw_phase.s = 0;
            }
        }
        if ((u16)(RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a - 1) < G5_JAW_ROAR_CURVE_TRIG) {
            actor->jaw_sub_state = 6;
        }
        if (actor->jaw_u.s.speed.s != 0) {
            actor->jaw_u.s.speed.s--;
        }
        break;
    case G5_JAW_ROAR_SNAP_INIT:
        actor->jaw_phase.s = (actor_rand_u8() & 3) + 7;
        actor->jaw_sub_state = 4;
        actor->jaw_u.s.hold.s = 0;
    case G5_JAW_ROAR_SNAP_DOWN:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a -= G5_JAW_ROAR_SNAP_DOWN_STEP;
        if (--actor->jaw_u.s.hold.s == -1) {
            actor->jaw_u.s.hold.s = 2;
            actor->jaw_sub_state = 5;
        }
        break;
    case G5_JAW_ROAR_SNAP_UP:
        {
            BirkinG5JawSnap *p = (BirkinG5JawSnap *)&actor->jaw_state;
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a += G5_JAW_ROAR_SNAP_UP_STEP;
            if ((p->hold = actor->jaw_u.s.hold.s - 1) == -1) {
                actor->jaw_sub_state = 4;
                actor->jaw_u.s.hold.s = 0;
                if ((p->phase = actor->jaw_phase.s - 1) == -1) {
                    actor->jaw_sub_state = 0;
                }
            }
        }
        break;
    case G5_JAW_ROAR_CURVE_INIT:
        actor->jaw_flags.s = 0;
        actor->jaw_sub_state = 7;
    case G5_JAW_ROAR_CURVE_PLAY:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a = G5_JAW_ROAR_CURVE_BASE - k_birkin_g5_jaw_roar_curve[actor->jaw_flags.s] * G5_JAW_ROAR_CURVE_SCALE;
        if (++actor->jaw_flags.s == G5_JAW_ROAR_CURVE_LEN) {
            actor->jaw_sub_state = 6;
        }
        break;
    }
}

void birkin_g5_jaw_devour_chew(BirkinG5Actor *actor, Re2PartsWork *jaw_part) {


    Re2SVec sv;
    u8 *p234;

    switch (actor->jaw_sub_state) {
    case G5_JAW_CHEW_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_u.s.speed.s = 0;
        actor->jaw_u.s.hold.s = 0;
        actor->jaw_phase.s = 0;
        pad_rumble_add_small(G5_RUMBLE_CHEW_SM_DUR, 0);
        pad_rumble_add_large(G5_RUMBLE_CHEW_LG_DUR, G5_RUMBLE_POWER_MAX, G5_RUMBLE_CHEW_LG_DLY);
    case G5_JAW_CHEW_OPEN:
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight != 0) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight >>= 1;
            actor->jaw_u.s.speed.s = G5_JAW_CHEW_OPEN_SPD;
        }
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a -= actor->jaw_u.s.speed.s;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a < -G5_JAW_WIDE_OPEN_MIN) {
            actor->jaw_sub_state = 2;
        }
        actor->jaw_u.s.speed.s += G5_JAW_WINDUP_ACCEL;
        break;
    case G5_JAW_CHEW_CHOMP:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a += actor->jaw_u.s.speed.s;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a >= G5_JAW_CHEW_CHOMP_MAX) {
            actor->jaw_sub_state = 3;
            actor->jaw_phase.s = (actor_rand_u8() & BIT_MASK_6) + G5_JAW_CHEW_PHASE_BASE;
            actor->jaw_u.s.speed.s = 0;
            actor->jaw_u.s.hold.s = (actor_rand_u8() & BYTE_MASK) + ((actor_rand_u8() & BYTE_MASK) << 1) + ((actor_rand_u8() & BYTE_MASK) << 2) + ((actor_rand_u8() & BYTE_MASK) << 3) + ((actor_rand_u8() & BYTE_MASK) << 4);
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 6 : G5_SFX_BITE_CRUNCH, actor);
            p234 = RE2_PTR_GET(actor->parts, u8);
            sv.vx = 0;
            sv.vy = G5_ESP_OFS_JITTER_256 - ((actor_rand_u8() & BYTE_MASK) << 1);
            sv.vz = G5_ESP_OFS_JITTER_256 - ((actor_rand_u8() & BYTE_MASK) << 1);
            p234 += G5_PARTS_JAW_WORLD_OFF;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) + G5_ESP_BLOOD_HEAVY_BASE, actor->rot_u.s.rot_y.s, p234, &sv);
            sv.vx = 0;
            sv.vy = G5_ESP_OFS_JITTER_256 - ((actor_rand_u8() & BYTE_MASK) << 1);
            sv.vz = G5_ESP_OFS_JITTER_256 - ((actor_rand_u8() & BYTE_MASK) << 1);
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 2) + G5_ESP_BLOOD_HEAVY_BASE) | G5_ESP_BLOOD_ALT_BIT, actor->rot_u.s.rot_y.s, p234, &sv);
            pad_rumble_add_small((actor_rand_u8() & 3) + 2, actor_rand_u8() & 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 3, G5_RUMBLE_POWER_MAX, actor_rand_u8() & 3);
        }
        break;
    case G5_JAW_CHEW_REOPEN:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a -= actor->jaw_u.s.speed.s;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a < actor->jaw_u.s.hold.s) {
            actor->jaw_sub_state = 2;
            actor->jaw_u.s.speed.s = ((actor_rand_u8() & BYTE_MASK) << 2) + G5_JAW_CHEW_REOPEN_SPD;
        }
        actor->jaw_u.s.speed.s += (s8)actor->jaw_phase.s;
        break;
    }
}

void birkin_g5_jaw_death_thrash(BirkinG5Actor *actor, Re2PartsWork *jaw_part) {


    Re2SVec sv;
    s32 s4;
    u32 r1;
    u32 r2;
    u8 *p;

    switch (actor->jaw_sub_state) {
    case G5_JAW_DEATH_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_u.s.speed.s = 0;
        actor->jaw_u.s.hold.s = 0;
        actor->jaw_phase.s = 0;
    case G5_JAW_DEATH_WIDE_OPEN:
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight != 0) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight >>= 1;
        }
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a -= actor->jaw_u.s.speed.s;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a < -G5_JAW_WIDE_OPEN_MIN) {
            actor->jaw_sub_state = 2;
        }
        actor->jaw_u.s.speed.s += G5_JAW_WINDUP_ACCEL;
        break;
    case G5_JAW_DEATH_THRASH:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a += G5_JAW_WINDUP_ACCEL + ((s32)((actor_rand_u8() & BYTE_MASK) << 2) * (1 - ((actor->jaw_u.s.hold.s & 1) << 1)));
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a > G5_JAW_THRASH_MAX) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a = G5_JAW_THRASH_MAX;
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a < -G5_JAW_THRASH_MIN) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a = -G5_JAW_THRASH_MIN;
        }
        if (++actor->jaw_u.s.hold.s > G5_JAW_THRASH_FRAMES) {
            actor->jaw_sub_state = 3;
        }
        s4 = G5_ESP_BLOOD_HEAVY_BASE;
        if (actor->jaw_u.s.hold.s > G5_JAW_THRASH_MID_FRAMES) {
            s4 = G5_ESP_BLOOD_MED_BASE;
        }
        if (actor->jaw_u.s.hold.s > G5_JAW_THRASH_LATE_FRAMES) {
            s4 = G5_ESP_BLOOD_SMALL_BASE;
        }
        if (actor->jaw_u.s.hold.s & 1) {
            p = RE2_PTR_GET(actor->parts, u8);
            sv.vx = G5_ESP_OFS_JITTER_128 - (actor_rand_u8() & BYTE_MASK);
            sv.vy = G5_ESP_OFS_JITTER_128 - (actor_rand_u8() & BYTE_MASK);
            sv.vz = G5_ESP_OFS_JITTER_128 - (actor_rand_u8() & BYTE_MASK);
            r1 = actor_rand_u8();
            r2 = actor_rand_u8();
            esp_spawn_basic((((r1 & 1) + (r2 & G5_ESP_THRASH_TYPE_BIT)) << 16) | (s4 + ((actor_rand_u8() & BYTE_MASK) << 2)), actor->rot_u.s.rot_y.s, p + G5_PARTS_JAW_WORLD_OFF, &sv);
        }
        break;
    case G5_JAW_DEATH_LOCK_OPEN:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a += G5_JAW_RETRACT_STEP;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a > G5_JAW_LOCK_OPEN_MAX) {
            actor->jaw_sub_state = 4;
        }
        break;
    case G5_JAW_DEATH_SLACK:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a -= G5_ANIM_STEP_SLOW;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_a < 0) {
            actor->jaw_sub_state = 5;
        }
        break;
    case G5_JAW_DEATH_DONE:
        break;
    }
}

void birkin_g5_command_all_tentacles(s32 cmd_word) {

    Re2GameState *g = (Re2GameState *)g_game_state;
    s32 swapped_cmd;

    swapped_cmd = camutil_bswap32(cmd_word);
    RE2_PTR_GET(g->tentacle_0, s32)[1] = swapped_cmd;
    RE2_PTR_GET(g->tentacle_1, s32)[1] = swapped_cmd;
    RE2_PTR_GET(g->tentacle_2, s32)[1] = swapped_cmd;
    RE2_PTR_GET(g->tentacle_3, s32)[1] = swapped_cmd;
}

void birkin_g5_command_tentacle(s32 tentacle_idx, s32 cmd_word) {
    Re2Actor *p = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[tentacle_idx + 3], Re2Actor);
    p->routine.s_word = camutil_bswap32(cmd_word);
}

void birkin_g5_update_rumble(void *actor) {
    BirkinG5Actor *w = (BirkinG5Actor *)actor;

    w->tentacle_phase.u &= G5_RUMBLE_FLG_CLEAR;
    w->tentacle_idx.u &= G5_RUMBLE_FLG_CLEAR;
    if (w->hit_react_cnt.u != 0) {
        w->hit_react_cnt.u -= 1;
        w->tentacle_phase.u |= 1;
        pad_rumble_add_large(3, G5_RUMBLE_POWER_LOW, 0);
        pad_rumble_add_ramp(G5_RUMBLE_RAMP_LOW_DUR, G5_RUMBLE_POWER_LOW, 0, 3);
    }
    if (w->vel_x.s >= G5_RUMBLE_SPD_HIGH) {
        w->tentacle_idx.u |= 1;
        pad_rumble_add_large(3, G5_RUMBLE_POWER_HIGH, 0);
        pad_rumble_add_ramp(G5_RUMBLE_RAMP_HIGH_DUR, G5_RUMBLE_POWER_HIGH, 0, 3);
    }
    if (w->vel_x.s >= G5_RUMBLE_SPD_LOW) {
        w->tentacle_phase.u |= 1;
        pad_rumble_add_large(3, G5_RUMBLE_POWER_LOW, 0);
        pad_rumble_add_ramp(G5_RUMBLE_RAMP_LOW_DUR, G5_RUMBLE_POWER_LOW, 0, 3);
    }
    if (w->tentacle_phase.u == 0) {
        ((Re2GameState *)g_game_state)->status_flg &= ~8;
    } else {
        ((Re2GameState *)g_game_state)->status_flg |= 8;
    }
    if (w->tentacle_idx.u == 0) {
        ((Re2GameState *)g_game_state)->status_flg &= ~4;
    } else {
        ((Re2GameState *)g_game_state)->status_flg |= 4;
    }
}

void birkin_g5_set_eye_target(u8 eye_idx, s32 target_u, s32 target_v) {
    BirkinG5EyeState *eye_state;

    eye_state = &g_birkin_g5_eye_uv_states[eye_idx];
    eye_state->target_u = target_u;
    eye_state->target_v = target_v;
}

static inline s32 my_abs(s32 x) {
    return x < 0 ? -x : x;
}

void birkin_g5_update_eye_uv(Re2Actor *actor, u8 eye_idx) {

    BirkinG5EyeState *p = &g_birkin_g5_eye_uv_states[eye_idx];
    s16 old08 = p->dir_u;
    s16 old0A = p->dir_v;
    Re2PartsWork *part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[p->part_idx];
    s16 dx;
    s16 dy;

    if (p->cur_u > p->target_u) {
        p->dir_u = -1;
    }
    if (p->cur_u < p->target_u) {
        p->dir_u = 1;
    }
    if (p->cur_v > p->target_v) {
        p->dir_v = -1;
    }
    if (p->cur_v < p->target_v) {
        p->dir_v = 1;
    }
    if (-p->dir_u == old08) {
        p->vel_u = (p->vel_u * 2) / 3;
    }
    if (-p->dir_v == old0A) {
        p->vel_v = (p->vel_v * 2) / 3;
    }
    if (p->cur_u == p->target_u) {
        if (my_abs(p->vel_u) < 3) {
            p->cur_u = p->target_u;
            p->dir_u = 0;
            p->vel_u = 0;
        }
    }
    if (p->cur_v == p->target_v) {
        if (my_abs(p->vel_v) < 3) {
            p->cur_v = p->target_v;
            p->dir_v = 0;
            p->vel_v = 0;
        }
    }
    { u8 t = p->cur_u; old08 = (s8)t; old0A = p->cur_v; p->vel_u += p->dir_u; p->vel_v += p->dir_v; p->cur_u = t + p->vel_u; }
    p->cur_v += p->vel_v;
    if (p->cur_u > p->max_u) {
        p->cur_u = p->max_u;
    }
    if (p->cur_u < p->min_u) {
        p->cur_u = p->min_u;
    }
    if (p->cur_v > p->max_v) {
        p->cur_v = p->max_v;
    }
    if (p->cur_v < p->min_v) {
        p->cur_v = p->min_v;
    }
    dx = p->cur_u - old08;
    dy = p->cur_v - old0A;
    actor_scroll_part_tex_uv(part, dy, dx, g_em_eyeball_tex_slot);
}

void birkin_g5_spawn_dying_blood(BirkinG5Actor *actor) {


    Re2SVec sv;
    Re2PartsWork *p;

    if (!(actor->boss_flags & 4)) {
        return;
    }
    if (!(actor->boss_flags & 2)) {
        return;
    }
    sv.vx = G5_ESP_OFS_JITTER_128 - (actor_rand_u8() & BYTE_MASK);
    sv.vy = G5_ESP_OFS_JITTER_128 - (actor_rand_u8() & BYTE_MASK);
    sv.vz = G5_ESP_OFS_JITTER_128 - (actor_rand_u8() & BYTE_MASK);
    if ((actor->anim_ctrl.bytes.routine_1 & 7) == 0) {
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE),
                      actor->rot_u.s.rot_y.s, p[0].world_mtx, &sv);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE),
                      actor->rot_u.s.rot_y.s, p[4].world_mtx, &sv);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE),
                      actor->rot_u.s.rot_y.s, p[5].world_mtx, &sv);
    }
    if ((actor->anim_ctrl.bytes.routine_1 & 7) == 4) {
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE),
                      actor->rot_u.s.rot_y.s, p[6].world_mtx, &sv);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        sv.vx += G5_FX_DYING_HEAD_OFS_X;
        sv.vy += G5_FX_DYING_HEAD_OFS_Y;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE),
                      actor->rot_u.s.rot_y.s, p[1].world_mtx, &sv);
    }
}
