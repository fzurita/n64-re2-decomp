/* enemies/em_birkin_g5.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Birkin G5 routine words, animation IDs, and step rates */
#define G5_RTN_IDLE                 RE2_RTN_MOVE_0
#define G5_RTN_ADVANCE              RE2_RTN_MOVE_1
#define G5_RTN_RETREAT              0x01030000
#define G5_RTN_DEVOUR               0x01040000
#define G5_RTN_DEAD                 RE2_RTN_DEAD_0
#define G5_PL_RTN_DAMAGE_KB         0x02020000
#define G5_PL_RTN_GRAPPLED          0x06000000

#define G5_TENT_RTN_SLAM            0x01090000
#define G5_TENT_RTN_SWAY            0x010A0000
#define G5_TENT_RTN_FLICK           0x010A0400
#define G5_TENT_CMD_READY           0x601
#define G5_TENT_CMD_PULL            0xB01
#define G5_TENT_CMD_DEATH_THRASH    0xE01
#define G5_TENT_CMD_PUSH            0x70B01
#define G5_TENT_CMD_RELEASE         0x90B01

#define G5_ANIM_IDLE                0x1F00
#define G5_ANIM_INTRO_EMERGE_A      0x01001F00
#define G5_ANIM_CRAWL_RECOVER       0x02001F00
#define G5_ANIM_INTRO_ROAR          0x03001F00
#define G5_ANIM_INTRO_EMERGE_B      0x04001F00
#define G5_ANIM_CRAWL_PULL          0x05001F00
#define G5_ANIM_DEATH_A             0x06001F00
#define G5_ANIM_DEATH_B             0x07001F00
#define G5_ANIM_FLINCH              0x08001F00
#define G5_ANIM_DEATH_SLUMP         0x0A001F00
#define G5_ANIM_DEVOUR_GRAB         0x09000700
#define G5_ANIM_DEVOUR_CHEW         0x02000700
#define G5_ANIM_PL_DEVOUR_START     0x700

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

typedef struct {
    u8 pad00[0x8];
    u8 actor_id[0x50];
    u8 rot_xy_buf[0x2];
    s16 rot_y_5a;
    u8 pad5C[0x11C];
} BirkinG5MainPart;
typedef void (*BirkinG5ActorCbFn)(void *);

typedef struct {
    u32 be_flg;
    u8 routine_0;
    u8 pad05[0x8];
    u8 actor_slot_idx;
    u8 pad0E[0x1A];
    s32 pos_x;
    u8 pad2C[0x3A];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 ext_anim_tbl;
    u8 pad1A8[0x41];
    u8 move_cnt;
    u8 pad1EA[0x2E];
    s32 ext_anim_data;
    u8 pad21C[0x18];
    F5_PTR_CELL(BirkinG5MainPart) parts_ptr;
    u8 pad238[0x18];
    F5_PTR_CELL(void) target_actor;
    u8 pad254[0x1B];
    u8 dmg_type_flg;
    u8 pad270[0x4D];
    u8 flinch_cnt;
    u8 flinch_timer;
    u8 pad2BF[0x3];
    u16 blood_fx_timer;
    u8 pad2C4;
    u8 eye_target_idx;
} BirkinG5MainWork;
typedef struct {
    u8 pad[0x19A60];
    u32 game_status_flg1;
} BirkinG5GameStateMain;
typedef struct {
    u8 pad[0x2B8];
    F5_PTR_CELL(void) jaw_timer;
} BirkinG5PlayerSlot;
typedef struct {
    u8 pad00[0xC];
    s16 morph_frame;
    u8 pad0E[2];
    s16 morph_rate;
} BirkinG5MorphCtrl;
typedef struct BirkinG5InitPart BirkinG5InitPart;
struct BirkinG5InitPart {
    u32 be_flg;
    u8 pad04[0x18];
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    u8 pad28[0x10];
    union {
        u8 raw[0x2C];
        struct {
            u8 mat[0x14];
            s32 pos[3];
        } s;
    } world_mtx;
    F5_PTR_CELL(void) parent_mtx;
    u8 pad68[0x64];
    u32 part_aux_flg;
    u8 padD0[0x50];
    F5_PTR_CELL(BirkinG5MorphCtrl) morph_ctrl;
    u8 pad124[8];
    F5_PTR_CELL(BirkinG5InitPart) child_or_col_x;
    s16 col_z_or_rot_x;
    s16 col_w_or_rot_y;
    s16 col_h_or_rot_z;
    s16 col_d_or_vel_x;
    s16 col_ofs_x;
    s16 col_ofs_z;
    u8 pad13C[0x3C];
};
typedef struct {
    u32 be_flg;
    u32 routine_0;
    u8 actor_id;
    u8 pad09[0x5D];
    s16 rot_y;
    u8 pad68[0xC4];
    s16 child_or_col_x;
    s16 col_y;
    s16 col_z_or_rot_x;
    s16 col_w_or_rot_y;
    s16 col_h_or_rot_z;
    s16 col_d_or_vel_x;
    s16 col_ofs_x;
    s16 col_ofs_z;
    u8 pad13C[0x10];
    s16 hit_cyl_x;
    s16 hit_cyl_y;
    s16 hit_cyl_z;
    s16 hit_cyl_r;
    s16 hit_cyl_h;
    s16 hit_cyl_p0;
    s16 hit_cyl_p1;
    s16 hit_cyl_p2;
    u8 pad15C[0x8C];
    s32 anim_ctrl;
    u8 pad1EC;
    s8 anim_aux_a;
    s8 anim_aux_b;
    s8 anim_aux_c;
    u8 pad1F0[2];
    s16 hp;
    u8 pad1F4[0x14];
    u8 col_work_buf[0x2C];
    F5_PTR_CELL(BirkinG5InitPart) parts_ptr;
    u8 pad238[0x24];
    s8 boss_flg_a;
    s8 boss_flg_b;
    u8 pad25E[6];
    s16 init_param_a;
    u8 pad266[2];
    s16 init_param_b;
    u8 pad26A[2];
    s16 init_param_c;
    u8 pad26E;
    s8 dmg_type_flg;
    u8 pad270[0x14];
    s32 ai_mode_val;
    u8 pad288[2];
    s16 ai_dist_val;
    s32 phase_flags;
    u8 pad290[0x14];
    F5_FPTR_CELL(BirkinG5ActorCbFn) morph_cb;
    u8 pad2A8[0xC];
    s8 jaw_work;
    s8 jaw_sub_state;
    s8 jaw_aux_b;
    s8 jaw_phase;
    s16 jaw_timer;
    u8 pad2BA[5];
    s8 tentacle_phase;
    s8 tentacle_idx;
    s8 hit_react_cnt;
    u8 pad2C2[2];
    s8 crawl_order_idx;
    s8 eye_target_idx;
} BirkinG5InitWork;
typedef struct {
    u8 be_flg;
    u8 eye_b1;
    u8 eye_b2;
    u8 eye_b3;
    s16 routine_0;
    s16 routine_2;
    s16 actor_id;
    s16 eye_target_v;
    u8 pad0C[0x10];
} BirkinG5PartInitEntry;
typedef struct {
    u8 pad00[0x2C];
    s32 pos_y;
} BirkinG5TentacleSlot;
typedef struct {
    u8 pad0[0x18284];
    s32 evt_anim_buf;
    u8 pad18288[0x10];
    F5_FPTR_CELL(BirkinG5ActorCbFn) grab_handler_tbl[0x40];
    F5_FPTR_CELL(BirkinG5ActorCbFn) spec_death_handler_tbl[0x40];
    u8 pad18498[0x19A3C - 0x18498];
    u32 sys_flg_0;
    u8 pad19A40[0x19D44 - 0x19A40];
    F5_PTR_CELL(BirkinG5TentacleSlot) tentacle_0;
} BirkinG5GameStateInit;
typedef struct {
    u8 pad0[0x19A3C];
    s32 sys_flg_0;
    u8 pad1[0x19AA8 - 0x19A40];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
    u8 pad2[0x19C72 - 0x19AB4];
    s16 pl_hp;
    u8 pad3[0x19CEF - 0x19C74];
    u8 pl_status_flg;
} BirkinG5GameStateIdle;
typedef struct {
    u8 pad0[4];
    u8 routine_0;
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x1BC];
    s32 anim_ctrl;
    u8 pad1EC[8];
    s16 step_timer;
    u8 pad1F6[0x10];
    s8 crawl_step_a;
    u8 crawl_step_b;
    u8 pad208[0x84];
    u32 phase_flags;
    u8 pad290[0x34];
    u8 crawl_order_idx;
} BirkinG5IdleWork;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
} BirkinG5IdleHdr;
typedef struct {
    u8 b[4][4];
} BirkinG5CrawlOrderTbl;
typedef struct {
    u8 pad0[0xC];
    s16 morph_frame;
    u8 pad0E[2];
    s16 morph_rate;
    u8 pad12[2];
    s16 eye_state_flg;
    u8 pad16[2];
    s16 morph_weight;
} BirkinG5IntroMorphCtrl;
typedef struct {
    u8 pad0[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } trans_y;
    u8 pad24[0xFC];
    F5_PTR_CELL(BirkinG5IntroMorphCtrl) morph_ctrl;
    s16 morph_speed;
    u8 pad126[0x52];
} BirkinG5IntroPart;
typedef struct {
    u32 be_flg;
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } routine_0;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1B4];
    u32 anim_ctrl;
    u8 pad1EC[8];
    s16 step_timer;
    u8 pad1F6[0x3E];
    F5_PTR_CELL(BirkinG5IntroPart) parts_ptr;
    u8 pad238[0x24];
    u8 boss_flg_a;
    u8 pad25D[0x13];
    u16 turn_step;
    u8 pad272[0x42];
    s8 jaw_work;
    s8 jaw_sub_state;
} BirkinG5IntroWork;
typedef struct {
    u8 pad0[0x19D44];
    F5_PTR_CELL(BirkinG5IntroWork) tentacle_0;
    F5_PTR_CELL(BirkinG5IntroWork) tentacle_1;
    F5_PTR_CELL(BirkinG5IntroWork) tentacle_2;
    F5_PTR_CELL(BirkinG5IntroWork) tentacle_3;
} BirkinG5GameStateIntro;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0xC];
    s16 morph_frame;
} BirkinG5DevourMorphCtrl;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0xE8];
    F5_PTR_CELL(BirkinG5DevourMorphCtrl) morph_ctrl;
    u8 pad124[0x54];
} BirkinG5DevourPart;
typedef struct {
    u32 be_flg;
    u8 pad04[0x2];
    u8 routine_2;
    u8 pad07[0x5F];
    u16 rot_y;
    u8 pad68[0x180];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim_ctrl;
    u8 pad1EC[0xA];
    s16 action_timer;
    u8 pad1F8[0x2C];
    s32 sec_anim_tbl;
    s32 sec_anim_data;
    u8 pad22C[0x8];
    F5_PTR_CELL(BirkinG5DevourPart) parts_ptr;
    u8 pad238[0x37];
    u8 dmg_type_flg;
    u8 pad270[0x44];
    s8 jaw_work;
    s8 jaw_sub_state;
} BirkinG5DevourWork;
typedef struct {
    u8 pad0[0x19A80];
    u32 shadow_render_flg;
    u8 pad19A84[0x1F2];
    s16 pl_max_hp;
    u8 pad19C78[0x2C];
    s32 pl_anim_tbl;
    s32 pl_anim_data;
    u8 pad19CAC[0x24];
    F5_PTR_CELL(BirkinG5DevourWork) pl_target_ptr;
    u8 pad19CD4[0x1B];
    u8 pl_status_flg;
} BirkinG5GameStateDevour;
typedef struct {
    u8 pad0[0x19A4E];
    u16 hit_pos_x_lo;
    u8 pad19A50[0x2];
    u16 hit_pos_y_lo;
    u8 pad19A54[0x2];
    u16 hit_pos_z_lo;
} BirkinG5GameStateHitPosA;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0x16];
    u16 world_tx_lo;
    u8 pad50[0x2];
    u16 world_ty_lo;
    u8 pad54[0x2];
    u16 world_tz_lo;
    u8 pad58[0x120];
} BirkinG5BloodPartA;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(BirkinG5BloodPartA) parts_ptr;
} BirkinG5BloodWorkA;
typedef struct { s16 vx, vy, vz; } BirkinG5BloodSvecB;
typedef struct { u8 pad0[0x38]; u8 mat[0x16]; u16 world_tx_lo; u8 pad50[2]; u16 world_ty_lo; u8 pad54[2]; u16 world_tz_lo; u8 pad58[0x120]; } BirkinG5BloodPartB;
typedef struct { u8 pad0[0x66]; s16 rot_y; u8 pad68[0x1CC]; F5_PTR_CELL(BirkinG5BloodPartB) parts_ptr; } BirkinG5BloodWorkB;
typedef struct { u8 pad0[0x19A4E]; u16 hit_pos_x_lo; u8 pad19A50[2]; u16 hit_pos_y_lo; u8 pad19A54[2]; u16 hit_pos_z_lo; } BirkinG5GameStateHitPosB;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG5BloodSvecC;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x16];
    u16 world_tx_lo;
    u16 pad50;
    u16 world_ty_lo;
    u16 pad54;
    u16 world_tz_lo;
    u8 pad58[0x120];
} BirkinG5BloodPartC;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(BirkinG5BloodPartC) parts;
} BirkinG5BloodWorkC;
typedef struct {
    u8 pad00[0x19A4E];
    u16 hit_pos_x_lo;
    u16 pad1;
    u16 hit_pos_y_lo;
    u16 pad2;
    u16 hit_pos_z_lo;
} BirkinG5GameStateHitPosC;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(u8) parts_ptr;
} BirkinG5BloodWorkD;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x107E];
    s16 pl_foot_y_lo;
} BirkinG5PlayerPartRef;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } pl_pos_x;
        s32 pl_pos_y;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } pl_pos_z;
        u8 pad1AB4[0x32];
        s16 pl_rot_y;
        u8 pad1AE8[0x1CC];
        F5_PTR_CELL(BirkinG5PlayerPartRef) pl_parts_ptr;
    } s18000;
} BirkinG5GameStateDmg;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine_0;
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
    u8 pad34[0x10E];
    s16 dmg_col_a;
    u8 pad144[2];
    s16 dmg_col_b;
    u8 pad148[2];
    s16 dmg_col_c;
    u8 pad14C[0x122];
    u8 dmg_hit_zone;
    u8 pad26F[0x29];
    s32 dmg_accum;
    u8 pad29C[0x21];
    s8 flinch_cnt;
    u8 flinch_timer;
    u8 pad2BF[2];
    s8 hit_react_cnt;
    u16 blood_fx_timer;
} BirkinG5DmgWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG5DeathPathSvec;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 pl_pos_x;
        s32 pl_pos_y;
        s32 pl_pos_z;
        u8 pad1AB4[0x32];
        u16 pl_rot_y;
        u8 pad1AE8[0x1CC];
        F5_PTR_CELL(u8) pl_parts_ptr;
    } s18000;
} BirkinG5GameStateDeath;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x21];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 anim_frame;
            u8 b2;
            u8 b3;
        } b;
    } anim_ctrl;
    u8 pad1EC[0xA];
    s16 action_timer;
    u8 pad1F8[8];
    s16 grapple_ofs_x;
    u8 pad202[2];
    s16 grapple_ofs_z;
    u8 pad206[0x56];
    s8 boss_flg_a;
    u8 pad25D[0x12];
    u8 dmg_type_flg;
} BirkinG5DeathWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    u8 pad19A60[0x86];
    u16 pl_rot_y;
} BirkinG5GameStateDeathChk;
typedef struct {
    u8 pad00[0x19A3C];
    u32 sys_flg_0;
    u8 pad19A40[0x68];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
    u8 pad19AB4[0x1BE];
    s16 pl_hp;
    u8 pad19C74[0x7B];
    u8 pl_status_flg;
} BirkinG5GameStatePlHit;
typedef struct {
    u8 pad00[0xC];
    s16 morph_frame;
    u8 pad0E[0xA];
    s16 morph_weight;
} BirkinG5JawMorphCtrl;
typedef struct {
    u8 pad00[0x120];
    F5_PTR_CELL(BirkinG5JawMorphCtrl) morph_ctrl;
} BirkinG5JawPart;
typedef struct {
    u8 pad00[4];
    s32 routine_0;
    u8 pad08[0x1EA];
    s16 hp;
    u8 pad1F4[0x98];
    u32 phase_flags;
    u8 pad290[0x24];
    s8 jaw_work;
    u8 jaw_sub_state;
    u8 pad2B6;
    s8 jaw_phase;
    s16 jaw_timer;
    s16 jaw_target_frame;
    u8 pad2BC[6];
    u16 blood_fx_timer;
    u8 pad2C4;
    u8 eye_target_idx;
} BirkinG5JawWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A84];
        u8 pl_move_no;
        u8 pl_move_cnt;
        u8 pad1A86[0x1EC];
        s16 pl_hp;
        u8 pad1C74[0x40];
        F5_PTR_CELL(u8) pl_parts_ptr;
        u8 pad1CB8[0x18];
        F5_PTR_CELL(void) pl_target_ptr;
        u8 pad1CD4[0x1B];
        u8 pl_status_flg;
    } s18000;
} BirkinG5GameStateJaw;
typedef struct {
    u8 pad0[0xC];
    s16 morph_frame;
    u8 padE[0xA];
    s16 morph_weight;
} BirkinG5JawMorphCtrlB;
typedef struct {
    u8 pad0[0x120];
    F5_PTR_CELL(BirkinG5JawMorphCtrlB) morph_ctrl;
} BirkinG5JawPartB;
typedef struct {
    u8 pad0[1];
    u8 jaw_sub_state;
    u8 pad2[1];
    s8 jaw_phase;
    s16 jaw_timer;
    s16 routine_2;
    s8 jaw_flags;
} BirkinG5JawState;
typedef struct {
    u8 pad0[0x2B4];
    BirkinG5JawState jaw_work;
} BirkinG5JawWorkB;
typedef struct {
    s16 x, y, z;
} SVec;
typedef struct {
    u8 pad0[0xC];
    s16 morph_frame;
    u8 pad0E[0xA];
    s16 morph_weight;
} BirkinG5JawMorphCtrlC;
typedef struct {
    u8 pad0[0x120];
    F5_PTR_CELL(BirkinG5JawMorphCtrlC) morph_ctrl;
} BirkinG5JawPartC;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(u8) parts_ptr;
    u8 pad238[0x7D];
    u8 jaw_sub_state;
    u8 pad2B6[1];
    u8 jaw_phase;
    u16 jaw_timer;
    s16 jaw_target_frame;
} BirkinG5JawWorkC;
typedef struct {
    u8 pad0[0xC];
    s16 morph_frame;
    u8 padE[0xA];
    s16 morph_weight;
} BirkinG5JawMorphCtrlD;
typedef struct {
    u8 pad0[0x120];
    F5_PTR_CELL(BirkinG5JawMorphCtrlD) morph_ctrl;
} BirkinG5JawPartD;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(u8) parts_ptr;
    u8 pad238[0x7D];
    u8 jaw_sub_state;
    u8 pad2B6[1];
    s8 jaw_phase;
    s16 jaw_timer;
    s16 jaw_target_frame;
} BirkinG5JawWorkD;
typedef struct {
    u8 pad[0x19D44];
    F5_PTR_CELL(s32) tentacle_0;
    F5_PTR_CELL(s32) tentacle_1;
    F5_PTR_CELL(s32) tentacle_2;
    F5_PTR_CELL(s32) tentacle_3;
} BirkinG5GameStateTentacle;
typedef struct {
    u8 pad00[0x08];
    u8 local_mtx[0x30];
    u8 world_mtx[0x140];
} BirkinG5SkinPart;
typedef struct {
    u8 pad00[0x10];
    u16 morph_angle;
} BirkinG5JawRecoilMorph;
typedef struct {
    u8 pad00[0xB4];
    s32 morph_verts;
    u8 padB8[0x68];
    F5_PTR_CELL(BirkinG5JawRecoilMorph) morph_ctrl;
} BirkinG5JawPartDispatch;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 routine_0, routine_1, routine_2, routine_3;
        } b;
    } routine;
    u8 pad08[0xC];
    u8 rot_mtx[0x14];
    s32 pos_x;
    u8 pad2C[0x38];
    s16 rot[3];
    u8 pad6A[0x140];
    u16 form_flags;
    u8 pad1AC[0x34];
    s16 speed_x;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0, anim_frame, b2, b3;
        } b;
    } anim_ctrl;
    u8 pad1EC[0x48];
    F5_PTR_CELL(BirkinG5SkinPart) parts_ptr;
    u8 pad238[0x54];
    u32 dist_to_player;
    u8 pad290[0x24];
    u8 jaw_state;
    u8 jaw_sub_state;
    u8 pad2B6;
    s8 jaw_recoil_cnt;
    u16 jaw_recoil_vel;
    s16 jaw_recoil_dir;
    u8 jaw_recoil_max;
    u8 pad2BD[2];
    u8 rumble_low_flg;
    u8 rumble_high_flg;
    u8 rumble_timer;
    u16 boss_state_flg;
} BirkinG5StateWork;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
} BirkinG5TentacleWork;
typedef struct {
    u8 pad[0x19D38];
    F5_PTR_CELL(BirkinG5TentacleWork) enemy_work_ptrs[16];
} BirkinG5GameStateEnemyList;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_status_flg;
} BirkinG5GameStateRumble;
typedef struct {
    s8 be_flg;
    s8 eye_b1;
    s8 eye_b2;
    s8 eye_b3;
    s16 routine_0;
    s16 routine_2;
    s16 actor_id;
    s16 eye_target_v;
    u8 pad0C[8];
    u8 eye_state_flg;
    s8 eye_vel_u;
    s8 eye_vel_v;
    s8 eye_timer_a;
    s8 morph_weight;
    u8 pad19[3];
} BirkinG5EyeState;
typedef struct {
    u8 pad0[0x178];
} BirkinG5EyePart;
typedef struct {
    u8 pad0[0x234];
    F5_PTR_CELL(BirkinG5EyePart) parts;
} BirkinG5EyeWork;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG5DyingBloodSvec;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x140];
} BirkinG5DyingBloodPart;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x181];
    u8 move_cnt;
    u8 pad1EA[0x4A];
    F5_PTR_CELL(BirkinG5DyingBloodPart) parts_ptr;
    u8 pad238[0x8A];
    u16 blood_fx_timer;
} BirkinG5DyingBloodWork;

typedef void (*k_birkin_g5_main_state_tbl_PcFn)(BirkinG5MainWork *, s32, s32);
extern F5_FPTR_CELL(k_birkin_g5_main_state_tbl_PcFn) k_birkin_g5_main_state_tbl[];
typedef s32 (*BirkinG5VoidFn)(void);
typedef s32 (*BirkinG5WorkFn)(void *);
typedef s32 (*BirkinG5StateFn)(void *, s32, s32);

extern F5_FPTR_CELL(BirkinG5VoidFn) k_birkin_g5_ai_mode_tbl[];
extern F5_FPTR_CELL(BirkinG5WorkFn) k_birkin_g5_move_think_tbl[];
extern F5_FPTR_CELL(BirkinG5StateFn) k_birkin_g5_move_exec_tbl[];
extern s32 k_birkin_g5_tentacle_cmd_tbl[][2];
extern const BirkinG5CrawlOrderTbl k_birkin_g5_crawl_tentacle_order;
extern s16 g_birkin_g5_intro_base_x;
extern s32 g_player_state_word;
extern s32 k_gte_identity_mtx;
extern u8 k_birkin_g5_flinch_weight_tbl[];
extern BirkinG5DeathPathSvec k_birkin_g5_death_path_pts[];
extern F5_FPTR_CELL(BirkinG5VoidFn) k_birkin_g5_attack_pl_hit_tbl[];
extern F5_FPTR_CELL(BirkinG5VoidFn) k_birkin_g5_pl_dead_tbl[];
extern s32 g_birkin_g5_skin_joint_0;
extern s32 g_birkin_g5_skin_joint_1;
typedef void (*k_birkin_g5_jaw_state_tbl_PcFn)(void *, void *);
extern F5_FPTR_CELL(k_birkin_g5_jaw_state_tbl_PcFn) k_birkin_g5_jaw_state_tbl[];
extern s32 g_player_pos;
extern s16 k_birkin_g5_jaw_roar_curve[];
extern s32 g_em_eyeball_tex_slot;

extern void actor_trigger_anim_sfx(BirkinG5MainWork *);
extern void ik_calc_head_yaw_offset(BirkinG5MainWork *, s32, s16 *);
extern s32 col_actor_vs_actor(void *, BirkinG5MainWork *);
extern void col_update_actor_cylinders(BirkinG5MainWork *, void *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void morph_anim_eval_part_and_bones(BirkinG5InitWork *, BirkinG5InitPart *);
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
extern void actor_scroll_part_tex_uv(BirkinG5EyePart *, s16, s16, s32);
extern u8 g_game_state[];
extern BirkinG5PlayerSlot g_player_actor;
extern BirkinG5PartInitEntry g_birkin_g5_eye_uv_states[2];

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
typedef struct BirkinG5Actor BirkinG5Actor;
void birkin_g5_damage_flinch(BirkinG5StateWork *actor, s32 anim_chunk, s32 anim_delta);
void birkin_g5_death_collapse(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta);
void birkin_g5_player_hit_dispatch(void *actor);
void birkin_g5_player_dead_dispatch(void *actor);
s32 birkin_g5_init_morph(void *actor, s32 buf_ptr);
void birkin_g5_step_morph(void *actor);
void birkin_g5_jaw_dispatch(void *actor, void *jaw_part);
void birkin_g5_command_all_tentacles(s32 cmd_word);
void birkin_g5_command_tentacle(s32 tentacle_idx, s32 cmd_word);
void birkin_g5_update_rumble(void *actor);
void birkin_g5_set_eye_target(u8 eye_idx, s32 target_u, s32 target_v);
void birkin_g5_update_eye_uv(BirkinG5EyeWork *actor, u8 eye_idx);
void birkin_g5_spawn_dying_blood(BirkinG5DyingBloodWork *actor);

void birkin_g5_main(BirkinG5MainWork *actor) {


    s32 pad[2];
    s16 head_yaw_ofs;
    BirkinG5MainPart *p;

    if (((BirkinG5GameStateMain *)g_game_state)->game_status_flg1 & G5_GAME_STATUS_PAUSE) {
        return;
    }

    if (actor->dmg_type_flg & BIT_MASK_7) {
        actor->dmg_type_flg--;
    }

    if (actor->blood_fx_timer & 1) {
        if (--actor->flinch_cnt == INVALID_IDX_U8) {
            if (actor->flinch_timer != 0) {
                actor->flinch_timer--;
            }
            actor->flinch_cnt = G5_FLINCH_DECAY_TICKS;
            if (actor->flinch_timer == 0) {
                actor->blood_fx_timer &= G5_BLOOD_FLG_CLEAR_FLINCH;
            }
        }
    }

    F5_FPTR_GET(k_birkin_g5_main_state_tbl[actor->routine_0], k_birkin_g5_main_state_tbl_PcFn)(actor, actor->ext_anim_tbl, actor->ext_anim_data);

    if (actor->eye_target_idx != 0) {
        actor->eye_target_idx--;
    }

    if (!(actor->blood_fx_timer & 8)) {
        if (!(actor->move_cnt & BIT_MASK_4)) {
            s32 a = 7 - (u8)((actor_rand_u8() & BYTE_MASK) % G5_EYE_TARGET_SPAN_U);
            s32 b = 7 - (u8)((actor_rand_u8() & BYTE_MASK) % G5_EYE_TARGET_SPAN_U);
            birkin_g5_set_eye_target(0, a, b);
        }
        if ((actor->move_cnt & BIT_MASK_4) == 7) {
            s32 a = 7 - (u8)((actor_rand_u8() & BYTE_MASK) % G5_EYE_TARGET_SPAN_U);
            s32 b = 7 - (u8)((actor_rand_u8() & BYTE_MASK) % G5_EYE_TARGET_SPAN_U);
            birkin_g5_set_eye_target(1, a, b);
        }
    }

    birkin_g5_update_eye_uv((BirkinG5EyeWork *)actor, 0);
    birkin_g5_update_eye_uv((BirkinG5EyeWork *)actor, 1);
    birkin_g5_update_rumble(actor);
    birkin_g5_spawn_dying_blood((BirkinG5DyingBloodWork *)actor);
    actor_trigger_anim_sfx(actor);
    birkin_g5_jaw_dispatch(actor, &F5_PTR_GET(actor->parts_ptr, BirkinG5MainPart)[2]);

    head_yaw_ofs = 0;
    F5_PTR_SET(actor->target_actor, void, &g_player_actor);
    ik_calc_head_yaw_offset(actor, actor->rot_y, &head_yaw_ofs);
    head_yaw_ofs &= ANGLE_MASK;
    if (head_yaw_ofs > ANGLE_180) {
        head_yaw_ofs -= ANGLE_MASK;
    }

    p = &F5_PTR_GET(actor->parts_ptr, BirkinG5MainPart)[1];
    p->rot_y_5a += head_yaw_ofs;
    gte_rot_matrix_yxz(p->rot_xy_buf, p->actor_id);
    p->rot_y_5a -= head_yaw_ofs;

    col_update_actor_cylinders(actor, &actor->pos_x);
    actor->actor_slot_idx = INVALID_IDX_U8;
    col_actor_vs_actor(F5_PTR_GET(g_player_actor.jaw_timer, void), actor);
}

void birkin_g5_morph_callback(void *actor) {
    birkin_g5_step_morph(actor);
}

void birkin_g5_init(BirkinG5InitWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 pad[10];
    BirkinG5InitPart *p;
    BirkinG5InitPart *p2;

    actor->routine_0 = G5_RTN_IDLE;
    actor->hp = G5_HP_NORMAL;
    actor->init_param_c = 0;
    actor->init_param_b = 0;
    actor->init_param_a = 0;
    actor->dmg_type_flg = 0;
    if (((BirkinG5GameStateInit *)g_game_state)->sys_flg_0 & G5_SYSFLG_ARRANGE) {
        actor->hp = G5_HP_ARRANGE;
    }
    actor->anim_aux_a = -G5_ANIM_AUX_INIT;
    actor->anim_aux_b = -G5_ANIM_AUX_INIT;
    actor->anim_aux_c = -G5_ANIM_AUX_INIT;
    actor->boss_flg_a = 1;
    actor->boss_flg_b = 1;
    actor->rot_y = 0;
    p = &F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)[1];
    p->col_h_or_rot_z = 8;
    p->col_d_or_vel_x = 8;
    p->col_ofs_x = G5_HEAD_IK_OFS;
    p->col_ofs_z = G5_HEAD_IK_OFS;
    p->col_z_or_rot_x = 0;
    p->col_w_or_rot_y = 0;
    actor->phase_flags = G5_INIT_PLAYER_DIST;
    actor->jaw_work = 0;
    actor->jaw_sub_state = 0;
    actor->jaw_aux_b = 0;
    actor->jaw_timer = 0;
    actor->jaw_phase = 0;
    actor->tentacle_phase = 0;
    actor->tentacle_idx = 0;
    actor->hit_react_cnt = 0;
    actor->crawl_order_idx = 0;
    actor->eye_target_idx = 0;
    g_birkin_g5_eye_uv_states[0].be_flg = 0;
    g_birkin_g5_eye_uv_states[0].eye_b1 = 0;
    g_birkin_g5_eye_uv_states[0].eye_b2 = 0;
    g_birkin_g5_eye_uv_states[0].eye_b3 = 0;
    g_birkin_g5_eye_uv_states[0].routine_0 = 0;
    g_birkin_g5_eye_uv_states[0].routine_2 = 0;
    g_birkin_g5_eye_uv_states[0].actor_id = 0;
    g_birkin_g5_eye_uv_states[0].eye_target_v = 0;
    g_birkin_g5_eye_uv_states[1].be_flg = 0;
    g_birkin_g5_eye_uv_states[1].eye_b1 = 0;
    g_birkin_g5_eye_uv_states[1].eye_b2 = 0;
    g_birkin_g5_eye_uv_states[1].eye_b3 = 0;
    g_birkin_g5_eye_uv_states[1].routine_0 = 0;
    g_birkin_g5_eye_uv_states[1].routine_2 = 0;
    g_birkin_g5_eye_uv_states[1].actor_id = 0;
    g_birkin_g5_eye_uv_states[1].eye_target_v = 0;
    actor->col_z_or_rot_x = -G5_COL_Z_MIN;
    actor->col_h_or_rot_z = -G5_COL_HEIGHT_HALF;
    actor->ai_mode_val = 2;
    actor->col_w_or_rot_y = 0;
    actor->col_d_or_vel_x = G5_COL_EXTENT;
    actor->col_ofs_x = G5_COL_EXTENT;
    actor->child_or_col_x = G5_COL_EXTENT;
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
    actor->anim_ctrl = 0;
    actor->be_flg |= G5_BE_FLG_INIT;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_INIT);
    F5_FPTR_SET(((BirkinG5GameStateInit *)g_game_state)->grab_handler_tbl[actor->actor_id - G5_ACTOR_ID_BASE], BirkinG5ActorCbFn, &birkin_g5_player_hit_dispatch);
    F5_FPTR_SET(((BirkinG5GameStateInit *)g_game_state)->spec_death_handler_tbl[actor->actor_id - G5_ACTOR_ID_BASE], BirkinG5ActorCbFn, &birkin_g5_player_dead_dispatch);
    actor->be_flg |= BE_FLAG_COLLIDE;
    shadow_alloc_slot(actor->col_work_buf, 0, G5_SHADOW_SIZE_PACK, 0, F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)->world_mtx.s.pos);
    F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)->be_flg |= G5_PART_BE_SKIN_OVERLAY;
    if (F5_PTR_GET(((BirkinG5GameStateInit *)g_game_state)->tentacle_0, BirkinG5TentacleSlot)->pos_y == 0) {
        ((BirkinG5GameStateInit *)g_game_state)->evt_anim_buf = birkin_g5_init_morph(actor, ((BirkinG5GameStateInit *)g_game_state)->evt_anim_buf);
    }
    F5_FPTR_SET(actor->morph_cb, BirkinG5ActorCbFn, &birkin_g5_morph_callback);
    p = &F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)[0];
    p->part_aux_flg = G5_PART_TINT_DEFAULT;
    p = &F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)[1];
    p->part_aux_flg = G5_PART_TINT_DEFAULT;

    p = &F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)[2];
    p->part_aux_flg = G5_PART_TINT_DEFAULT;
    p2 = &F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)[0];
    p->be_flg = 1;
    p->trans_x = G5_PART2_TRANS_X;
    p->trans_y = G5_PART2_TRANS_Y;
    p->trans_z = 0;
    F5_PTR_SET(p->parent_mtx, void, p2->world_mtx.raw);
    F5_PTR_SET(p->child_or_col_x, BirkinG5InitPart, p2);

    p = &F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)[3];
    p->part_aux_flg = G5_PART_TINT_DEFAULT;
    p2 = &F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)[0];
    p->be_flg = 1;
    p->trans_x = G5_PART3_TRANS_X;
    p->trans_y = G5_PART3_TRANS_Y;
    p->trans_z = 0;
    F5_PTR_SET(p->parent_mtx, void, p2->world_mtx.raw);
    F5_PTR_SET(p->child_or_col_x, BirkinG5InitPart, p2);

    p = &F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)[4];
    p->part_aux_flg = G5_PART_TINT_DEFAULT;
    p2 = &F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)[2];
    p->be_flg = 1;
    p->trans_x = G5_PART4_TRANS_X;
    p->trans_y = -G5_PART4_TRANS_Y;
    p->trans_z = 0;
    F5_PTR_SET(p->parent_mtx, void, p2->world_mtx.raw);
    F5_PTR_SET(p->child_or_col_x, BirkinG5InitPart, p2);

    p = &F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)[5];
    p->part_aux_flg = G5_PART_TINT_DEFAULT;
    p->be_flg = 1;
    p->trans_x = G5_PART5_TRANS_X;
    p->trans_y = -G5_PART5_TRANS_Y;
    F5_PTR_SET(p->parent_mtx, void, p2->world_mtx.raw);
    F5_PTR_SET(p->child_or_col_x, BirkinG5InitPart, p2);
    p->trans_z = G5_PART5_TRANS_Z;

    p = &F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)[6];
    p->part_aux_flg = G5_PART_TINT_DEFAULT;
    p->be_flg = 1;
    p->trans_x = G5_PART6_TRANS_X;
    p->trans_y = -G5_PART6_TRANS_Y;
    F5_PTR_SET(p->parent_mtx, void, p2->world_mtx.raw);
    F5_PTR_SET(p->child_or_col_x, BirkinG5InitPart, p2);
    p->trans_z = -G5_PART6_TRANS_Z;

    p = &F5_PTR_GET(actor->parts_ptr, BirkinG5InitPart)[2];
    F5_PTR_GET(p->morph_ctrl, BirkinG5MorphCtrl)->morph_frame = 0;
    F5_PTR_GET(p->morph_ctrl, BirkinG5MorphCtrl)->morph_rate = 0;
    morph_anim_eval_part_and_bones(actor, p);
    ((u8 *)actor)[5] = 2;
}

void birkin_g5_ai_dispatch(void *actor, s32 anim_chunk, s32 anim_delta) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    u32 idx = w->form_flags & BIT_MASK_6;
    F5_FPTR_GET(k_birkin_g5_ai_mode_tbl[idx], BirkinG5VoidFn)();
}

void birkin_g5_state_dispatch(void *actor, s32 anim_chunk, s32 anim_delta) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    if ((w->boss_state_flg & 6) == 4) {
        w->routine.w = G5_RTN_DEAD;
        return;
    }
    F5_FPTR_GET(k_birkin_g5_move_think_tbl[w->routine.b.routine_1], BirkinG5WorkFn)(actor);
    F5_FPTR_GET(k_birkin_g5_move_exec_tbl[w->routine.b.routine_1], BirkinG5StateFn)(actor, anim_chunk, anim_delta);
}

void birkin_g5_idle_think(void *actor) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    u32 dist;
    s16 hit;

    dist = w->dist_to_player;
    hit = actor_calc_turn_step_xz(actor, ((BirkinG5GameStateIdle *)g_game_state)->pl_pos_x, ((BirkinG5GameStateIdle *)g_game_state)->pl_pos_z, ANGLE_11_25);
    if (w->pos_x > G5_POS_X_DEVOUR_MIN && dist < G5_DIST_DEVOUR_MAX && hit == 0 &&
        ((BirkinG5GameStateIdle *)g_game_state)->pl_status_flg == 0 && ((BirkinG5GameStateIdle *)g_game_state)->pl_hp <= 0 &&
        !(w->boss_state_flg & 4)) {
        w->routine.w = G5_RTN_DEVOUR;
        pl_apply_damage(G5_DEVOUR_DAMAGE, 0);
        ((BirkinG5GameStateIdle *)g_game_state)->pl_status_flg |= G5_PL_STATUS_LOCK;
        w->jaw_state = 4;
        w->jaw_sub_state = 0;
        ((BirkinG5GameStateIdle *)g_game_state)->sys_flg_0 |= G5_SYSFLG_DEVOUR_CAM;
    }
}

void birkin_g5_idle_command(BirkinG5IdleWork *actor, s32 anim_chunk, s32 anim_delta) {

    u8 buf[4];
    s32 i;
    s32 n;
    u8 cnt;

    switch (actor->routine_2) {
    case G5_IDLE_INIT:
        actor->anim_ctrl = G5_ANIM_IDLE;
        actor->routine_2 = 1;
        actor->step_timer = (actor_rand_u8() & BIT_MASK_5) + G5_IDLE_MIN_FRAMES;
        actor->crawl_step_b = 0;
        if (actor->pos_x < G5_POS_X_FORCE_ADV || actor->phase_flags >= G5_DIST_FORCE_ADV) {
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((actor->crawl_order_idx >> i) & 1) && !((actor->crawl_order_idx >> (i + 4)) & 1)) {
                    buf[cnt] = i;
                    cnt++;
                }
            }
            if (cnt == 4) {
                ((BirkinG5IdleHdr *)actor)->routine_word = G5_RTN_ADVANCE;
                return;
            }
            actor->crawl_step_b = 1;
            actor->step_timer = G5_IDLE_FORCE_ADV_DELAY;
        }
        actor->crawl_step_a = (((s32)actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & 7;
        if (actor->phase_flags < G5_DIST_CLOSE_MAX) {
            actor->crawl_step_a = 0;
        }
    case G5_IDLE_LOOP:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW) != 0 && (actor_rand_u8() & 3)) {
            sndmgr_queue_actor_sfx(9, actor);
        }
        if (!(actor->step_timer & BIT_MASK_4)) {
            if (!(actor->crawl_step_b & 1)) {
                for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                    if (!((actor->crawl_order_idx >> i) & 1) && !((actor->crawl_order_idx >> (i + 4)) & 1)) {
                        buf[cnt] = i;
                        cnt++;
                    }
                }
                if (cnt != 0) {
                    if (actor->phase_flags < G5_DIST_CLOSE_MAX) {
                        actor->crawl_step_a = 0;
                    }
                    birkin_g5_command_tentacle(
                        buf[(actor_rand_u8() & BYTE_MASK) % (u32)cnt],
                        k_birkin_g5_tentacle_cmd_tbl[actor->crawl_step_a][(((s32)actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1]
                    );
                }
            }
        }
        if (actor->step_timer == 0 || --actor->step_timer == 0) {
            actor->crawl_step_b |= 1;
            for (n = 4, i = 0, cnt = 0; n != 0; n--, i++) {
                if (!((actor->crawl_order_idx >> i) & 1) && ((actor->crawl_order_idx >> (i + 4)) & 1)) {
                    cnt++;
                }
            }
            if (cnt == 0) {
                ((BirkinG5IdleHdr *)actor)->routine_word = G5_RTN_RETREAT;
                if ((actor_rand_u8() & 3) && actor->pos_x < G5_POS_X_RETREAT_MIN) {
                    ((BirkinG5IdleHdr *)actor)->routine_word = G5_RTN_ADVANCE;
                }
                if (actor->phase_flags >= G5_DIST_FAR_MIN) {
                    ((BirkinG5IdleHdr *)actor)->routine_word = G5_RTN_ADVANCE;
                }
                if (actor->pos_x >= G5_POS_X_RETREAT_BIAS && !(actor_rand_u8() & 1)) {
                    ((BirkinG5IdleHdr *)actor)->routine_word = G5_RTN_RETREAT;
                }
                if (actor->pos_x < G5_POS_X_ADV_BIAS && !(actor_rand_u8() & 1)) {
                    ((BirkinG5IdleHdr *)actor)->routine_word = G5_RTN_ADVANCE;
                }
            }
        }
        break;
    }
}

void birkin_g5_advance_think_noop(void) {

}

typedef struct {
    u8 pad00[0xC];
    s16 jaw_open_w;
    u8 pad0E[6];
    s16 collapse_w;
    u8 pad16[2];
    union {
        s16 s;
        u16 u;
    } jaw_lunge_w;
} BirkinG5MorphTrack;

typedef struct {
    u32 flags;
    u8 pad04[0x1C];
    s32 trans_y;
    u8 pad24[0x14];
    union {
        u8 raw[0x28];
        struct {
            u8 pad00[0x1E];
            u16 pos_z_lo;
        } pos;
    } world_mtx;
    u32 tint_rgb;
    u8 pad64[0x68];
    u32 tint_rgba;
    u8 padD0[0x50];
    F5_PTR_CELL(BirkinG5MorphTrack) morph;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[0x4E];
} BirkinG5Part;

struct BirkinG5Actor {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 dmg_type;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad08[0x20];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
    } pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0xD8];
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } jaw_x;
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } jaw_y;
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } jaw_z;
    u8 pad14C[4];
    s16 jaw_reach;
    u8 pad152[0x8E];
    union {
        s16 s;
        u16 u;
    } vel_x;
    u8 pad1E2[6];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 flags;
            u8 step;
        } parts;
    } anim;
    u8 pad1EC[6];
    s16 hp;
    union {
        s16 s;
        u16 u;
    } timer_a;
    u16 timer_b;
    u8 pad1F8[0xE];
    s8 slither_phase;
    union {
        s8 s;
        u8 u;
    } step_idx;
    u8 pad208[0x2C];
    F5_PTR_CELL(BirkinG5Part) parts;
    u8 pad238[0x24];
    u8 status_flags;
    u8 pad25D[0x11];
    u8 hit_zone;
    u8 invuln_flags;
    u16 event_flags;
    u8 pad272[0x1A];
    u32 player_dist;
    u8 pad290[8];
    s32 saved_state;
    u8 pad29C[0x18];
    s8 jaw_state;
    u8 jaw_sub_state;
    u8 pad2B6[1];
    union {
        s8 s;
        u8 u;
    } bite_blood_timer;
    union {
        s16 s;
        u16 u;
    } jaw_speed;
    union {
        s16 s;
        u16 u;
    } jaw_hold_timer;
    u8 pad2BC[5];
    u8 rumble_timer;
    u16 boss_flags;
    u8 tentacle_busy_mask;
    s8 jaw_cooldown;
};

void birkin_g5_advance_crawl(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {

    BirkinG5CrawlOrderTbl crawl_order = k_birkin_g5_crawl_tentacle_order;

    actor->boss_flags |= 2;
    switch (actor->state.parts.sub_state) {
    case G5_CRAWL_PULL_INIT:
        actor->anim.word = G5_ANIM_CRAWL_PULL;
        actor->state.parts.sub_state = 1;
        birkin_g5_command_all_tentacles(G5_TENT_CMD_PULL);
        sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
        {
            u32 r = actor_rand_u8();
            actor->step_idx.s = ((s32)(r & BYTE_MASK) >> (actor_rand_u8() & 3)) & 3;
        }
    case G5_CRAWL_PULL:
        if (actor->anim.parts.frame == 0) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][0], G5_TENT_CMD_PULL);
        }
        if (actor->anim.parts.frame == 7) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][1], G5_TENT_CMD_PULL);
        }
        if (actor->anim.parts.frame == G5_CRAWL_PULL_TENT2_FRAME) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][2], G5_TENT_CMD_PULL);
        }
        if (actor->anim.parts.frame == G5_CRAWL_PULL_TENT3_FRAME) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][3], G5_TENT_CMD_PULL);
        }
        if (actor->anim.parts.frame == G5_CRAWL_PUSH_PAIR_A_FRAME) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][0], G5_TENT_CMD_PUSH);
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][2], G5_TENT_CMD_PUSH);
            sndmgr_queue_actor_sfx(9, actor);
        }
        if (actor->anim.parts.frame == G5_CRAWL_PUSH_PAIR_B_FRAME) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][1], G5_TENT_CMD_PUSH);
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][3], G5_TENT_CMD_PUSH);
        }
        if (actor->anim.parts.frame == G5_CRAWL_PULL_SFX_FRAME) {
            sndmgr_queue_actor_sfx(G5_SFX_SLITHER, actor);
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        actor->vel_x.s += actor->vel_x.s >> 1;
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        if (actor->pos_x.w < G5_POS_X_MAX) {
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    case G5_CRAWL_RECOVER_INIT:
        actor->anim.word = G5_ANIM_CRAWL_RECOVER;
        actor->state.parts.sub_state = 3;
        sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
    case G5_CRAWL_RECOVER:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        if (actor->anim.parts.frame == G5_CRAWL_RECOVER_END_FRAME) {
            actor->state.word = G5_RTN_IDLE;
            actor->boss_flags &= G5_BOSS_FLG_CLEAR_BUSY;
        }
        if (actor->anim.parts.frame == G5_CRAWL_REL_PAIR_A_FRAME) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][0], G5_TENT_CMD_RELEASE);
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][2], G5_TENT_CMD_RELEASE);
            sndmgr_queue_actor_sfx(9, actor);
        }
        if (actor->anim.parts.frame == G5_CRAWL_REL_PAIR_B_FRAME) {
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][1], G5_TENT_CMD_RELEASE);
            birkin_g5_command_tentacle(crawl_order.b[actor->step_idx.s][3], G5_TENT_CMD_RELEASE);
        }
        break;
    }
}

void birkin_g5_intro_think_noop(void) {

}

void birkin_g5_intro_emerge(BirkinG5IntroWork *actor, s32 anim_chunk, s32 anim_delta) {

    BirkinG5GameStateIntro *pG = (BirkinG5GameStateIntro *)g_game_state;
    BirkinG5IntroPart *p;
    BirkinG5IntroWork *w;
    s32 d;

    switch (actor->routine_0.b.b2) {
    case G5_INTRO_WAIT:
        actor->anim_ctrl = G5_ANIM_INTRO_EMERGE_A;
        p = &F5_PTR_GET(actor->parts_ptr, BirkinG5IntroPart)[2];
        actor->boss_flg_a &= ~2;
        F5_PTR_GET(p->morph_ctrl, BirkinG5IntroMorphCtrl)->morph_frame = 0;
        F5_PTR_GET(p->morph_ctrl, BirkinG5IntroMorphCtrl)->morph_rate = 0;
        F5_PTR_GET(p->morph_ctrl, BirkinG5IntroMorphCtrl)->eye_state_flg = 0;
        F5_PTR_GET(p->morph_ctrl, BirkinG5IntroMorphCtrl)->morph_weight = 0;
        if (actor->turn_step & 1) {
            p = F5_PTR_GET(actor->parts_ptr, BirkinG5IntroPart);
            actor->routine_0.b.b2 = 1;
            actor->pos_x = G5_INTRO_START_X;
            actor->pos_z = G5_INTRO_START_Z;
            actor->step_timer = 0;
            actor->be_flg &= ~2;
            g_birkin_g5_intro_base_x = p->trans_y.h.lo;
            actor->jaw_work = 3;
            actor->jaw_sub_state = 0;
            sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
        }
        break;
    case G5_INTRO_SPAWN_TENTACLES:
        actor->step_timer++;
        if (actor->step_timer == G5_INTRO_TENT0_TICK) {
            w = F5_PTR_GET(pG->tentacle_0, BirkinG5IntroWork);
            p = F5_PTR_GET(w->parts_ptr, BirkinG5IntroPart);
            w->routine_0.b.b2 = 1;
            p->morph_speed = 0;
        }
        if (actor->step_timer == G5_INTRO_TENT2_TICK) {
            w = F5_PTR_GET(pG->tentacle_2, BirkinG5IntroWork);
            p = F5_PTR_GET(w->parts_ptr, BirkinG5IntroPart);
            w->routine_0.b.b2 = 1;
            p->morph_speed = 0;
        }
        if (actor->step_timer == G5_INTRO_TENT3_TICK) {
            w = F5_PTR_GET(pG->tentacle_3, BirkinG5IntroWork);
            p = F5_PTR_GET(w->parts_ptr, BirkinG5IntroPart);
            w->routine_0.b.b2 = 1;
            p->morph_speed = 0;
            sndmgr_queue_actor_sfx(9, actor);
        }
        if (actor->step_timer == G5_INTRO_SPAWN_END_TICK) {
            actor->routine_0.b.b2 = 2;
            w = F5_PTR_GET(pG->tentacle_0, BirkinG5IntroWork); w->routine_0.b.b2 = 6;
            w = F5_PTR_GET(pG->tentacle_1, BirkinG5IntroWork); w->routine_0.b.b2 = 6;
            w = F5_PTR_GET(pG->tentacle_2, BirkinG5IntroWork); w->routine_0.b.b2 = 6;
            w = F5_PTR_GET(pG->tentacle_3, BirkinG5IntroWork); w->routine_0.b.b2 = 6;
            sndmgr_queue_actor_sfx(G5_SFX_SLITHER, actor);
            sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
        }
        break;
    case G5_INTRO_EMERGE_A:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        actor->routine_0.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        actor_apply_local_vel_xz(actor, 0);
        p = F5_PTR_GET(actor->parts_ptr, BirkinG5IntroPart);
        d = p->trans_y.w - g_birkin_g5_intro_base_x;
        d = (u32)(d * G5_INTRO_MORPH_SCALE_A) >> 11;
        F5_PTR_GET(p[2].morph_ctrl, BirkinG5IntroMorphCtrl)->morph_rate = d;
        break;
    case G5_INTRO_ROAR_A_INIT:
        actor->step_timer = 0;
        actor->routine_0.b.b2 = 4;
        actor->anim_ctrl = G5_ANIM_INTRO_ROAR;
        sndmgr_queue_actor_sfx(9, actor);
    case G5_INTRO_ROAR_A:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        if (actor->step_timer == G5_INTRO_ROAR_TENT_TICK) {
            w = F5_PTR_GET(pG->tentacle_0, BirkinG5IntroWork); w->routine_0.b.b2 = 8;
            w = F5_PTR_GET(pG->tentacle_1, BirkinG5IntroWork); w->routine_0.b.b2 = 8;
            w = F5_PTR_GET(pG->tentacle_2, BirkinG5IntroWork); w->routine_0.b.b2 = 8;
            w = F5_PTR_GET(pG->tentacle_3, BirkinG5IntroWork); w->routine_0.b.b2 = 8;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (++actor->step_timer == G5_INTRO_ROAR_END_TICK) {
            actor->routine_0.b.b2 = 5;
            actor->step_timer = 0;
            sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
        }
        break;
    case G5_INTRO_SLAM_TENTACLES:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        if (actor->step_timer == G5_INTRO_SLAM_T0_TICK) {
            w = F5_PTR_GET(pG->tentacle_0, BirkinG5IntroWork); w->routine_0.w = G5_TENT_RTN_SLAM;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->step_timer == G5_INTRO_SLAM_T1_TICK) {
            w = F5_PTR_GET(pG->tentacle_1, BirkinG5IntroWork); w->routine_0.w = G5_TENT_RTN_SLAM;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->step_timer == G5_INTRO_SLAM_T2_TICK) {
            w = F5_PTR_GET(pG->tentacle_2, BirkinG5IntroWork); w->routine_0.w = G5_TENT_RTN_SLAM;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->step_timer == G5_INTRO_SLAM_T3_TICK) {
            w = F5_PTR_GET(pG->tentacle_3, BirkinG5IntroWork); w->routine_0.w = G5_TENT_RTN_SLAM;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (++actor->step_timer == G5_INTRO_SLAM_END_TICK) {
            actor->routine_0.b.b2 = 6;
            actor->step_timer = 0;
            actor->anim_ctrl = G5_ANIM_INTRO_EMERGE_B;
            w = F5_PTR_GET(pG->tentacle_0, BirkinG5IntroWork); w->routine_0.b.b2 = 7;
            w = F5_PTR_GET(pG->tentacle_1, BirkinG5IntroWork); w->routine_0.b.b2 = 7;
            w = F5_PTR_GET(pG->tentacle_2, BirkinG5IntroWork); w->routine_0.b.b2 = 7;
            w = F5_PTR_GET(pG->tentacle_3, BirkinG5IntroWork); w->routine_0.b.b2 = 7;
            sndmgr_queue_actor_sfx(G5_SFX_SLITHER, actor);
        }
        break;
    case G5_INTRO_EMERGE_B:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        actor->routine_0.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        actor_apply_local_vel_xz(actor, 0);
        p = F5_PTR_GET(actor->parts_ptr, BirkinG5IntroPart);
        d = p->trans_y.w - g_birkin_g5_intro_base_x;
        if (d != 0) {
            d = (d * G5_INTRO_MORPH_SCALE_B) >> 12;
        }
        F5_PTR_GET(p[2].morph_ctrl, BirkinG5IntroMorphCtrl)->morph_rate = d;
        break;
    case G5_INTRO_RETRACT_INIT:
        F5_PTR_GET(F5_PTR_GET(actor->parts_ptr, BirkinG5IntroPart)[2].morph_ctrl, BirkinG5IntroMorphCtrl)->morph_rate = 0;
        actor->anim_ctrl = G5_ANIM_CRAWL_RECOVER;
        actor->routine_0.b.b2 = 8;
        w = F5_PTR_GET(pG->tentacle_0, BirkinG5IntroWork); w->routine_0.b.b2 = 9;
        w = F5_PTR_GET(pG->tentacle_1, BirkinG5IntroWork); w->routine_0.b.b2 = 9;
        w = F5_PTR_GET(pG->tentacle_2, BirkinG5IntroWork); w->routine_0.b.b2 = 9;
        w = F5_PTR_GET(pG->tentacle_3, BirkinG5IntroWork); w->routine_0.b.b2 = 9;
        sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
    case G5_INTRO_RETRACT:
        actor->routine_0.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        break;
    case G5_INTRO_SWAY_INIT:
        actor->anim_ctrl = G5_ANIM_IDLE;
        actor->routine_0.b.b2 = G5_INTRO_SWAY;
        actor->step_timer = 0;
        sndmgr_queue_actor_sfx(9, actor);
    case G5_INTRO_SWAY:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        if (actor->step_timer == G5_INTRO_SWAY_T0_TICK) {
            w = F5_PTR_GET(pG->tentacle_0, BirkinG5IntroWork); w->routine_0.w = G5_TENT_RTN_SWAY;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->step_timer == G5_INTRO_SWAY_T2_TICK) {
            w = F5_PTR_GET(pG->tentacle_2, BirkinG5IntroWork); w->routine_0.w = G5_TENT_RTN_SWAY;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->step_timer == G5_INTRO_SWAY_T1_TICK) {
            w = F5_PTR_GET(pG->tentacle_1, BirkinG5IntroWork); w->routine_0.w = G5_TENT_RTN_SWAY;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (actor->step_timer == G5_INTRO_SWAY_T3_TICK) {
            w = F5_PTR_GET(pG->tentacle_3, BirkinG5IntroWork); w->routine_0.w = G5_TENT_RTN_SWAY;
            sndmgr_queue_actor_sfx(0, actor);
        }
        if (++actor->step_timer == G5_INTRO_SWAY_END_TICK) {
            actor->routine_0.b.b2 = G5_INTRO_FLICK_INIT;
        }
        break;
    case G5_INTRO_FLICK_INIT:
        actor->anim_ctrl = G5_ANIM_CRAWL_RECOVER;
        actor->routine_0.b.b2 = G5_INTRO_FLICK;
        w = F5_PTR_GET(pG->tentacle_0, BirkinG5IntroWork); w->routine_0.w = G5_TENT_RTN_FLICK;
        w = F5_PTR_GET(pG->tentacle_2, BirkinG5IntroWork); w->routine_0.w = G5_TENT_RTN_FLICK;
        sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
    case G5_INTRO_FLICK:
        actor->routine_0.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        break;
    case G5_INTRO_READY_INIT:
        actor->anim_ctrl = G5_ANIM_IDLE;
        actor->routine_0.b.b2 = G5_INTRO_READY;
        actor->jaw_work = 0;
        actor->jaw_sub_state = 0;
        actor->step_timer = G5_INTRO_READY_TICKS;
        sndmgr_queue_actor_sfx(9, actor);
        birkin_g5_command_all_tentacles(G5_TENT_CMD_READY);
    case G5_INTRO_READY:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        if (--actor->step_timer == -1) {
            actor->routine_0.w = G5_RTN_ADVANCE;
            actor->boss_flg_a = 0;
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
    switch (actor->state.parts.sub_state) {
    case G5_RETREAT_INIT:
        actor->anim.word = G5_ANIM_CRAWL_RECOVER;
        actor->state.parts.sub_state = 1;
        actor->timer_a.u = 0;
        actor->slither_phase = 0;
        sndmgr_queue_actor_sfx(G5_SFX_SLITHER, actor);
        actor->timer_b = 0;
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
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW) != 0) {
            actor->state.word = G5_RTN_IDLE;
            actor->boss_flags &= G5_BOSS_FLG_CLEAR_BUSY;
        }
        if (!(actor->timer_b & BIT_MASK_5)) {
            s32 n = 4;
            cnt = i = 0;
            do {
                u8 v = actor->tentacle_busy_mask;
                if (!((v >> i) & 1) && !((v >> (i + 4)) & 1)) {
                    arr[cnt] = i;
                    cnt++;
                }
                i++;
            } while (--n != 0);
            if (cnt != 0) {
                if (actor->player_dist < G5_DIST_CLOSE_MAX) {
                    actor->step_idx.s = 0;
                }
                birkin_g5_command_tentacle(
                    arr[(u32)(actor_rand_u8() & BYTE_MASK) % cnt],
                    k_birkin_g5_tentacle_cmd_tbl[actor->step_idx.s][(((s32)actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1]
                );
            }
        }
        actor->timer_b += 1;
        break;
    }
}

void birkin_g5_devour_think_noop(void) {

}

void birkin_g5_devour_player(BirkinG5DevourWork *actor, s32 anim_chunk, s32 anim_delta) {


    SVECTOR fx_offset;

    switch (actor->routine_2) {
    case G5_DEVOUR_GRAB_INIT:
        actor->anim_ctrl.w = G5_ANIM_DEVOUR_GRAB;
        actor->routine_2 = 1;
        F5_PTR_SET(((BirkinG5GameStateDevour *)g_game_state)->pl_target_ptr, BirkinG5DevourWork, actor);
        actor_sync_grapple_origin(&g_player_actor, anim_chunk, anim_delta, 0);
        g_player_state_word = G5_PL_RTN_GRAPPLED;
        ((BirkinG5GameStateDevour *)g_game_state)->pl_anim_tbl = actor->sec_anim_tbl;
        ((BirkinG5GameStateDevour *)g_game_state)->pl_anim_data = actor->sec_anim_data;
        ((BirkinG5GameStateDevour *)g_game_state)->pl_status_flg |= G5_PL_STATUS_LOCK;
        actor->dmg_type_flg |= S8_SIGN_BIT;
        actor->be_flg |= G5_BE_FLG_GRAPPLE;
        ((BirkinG5GameStateDevour *)g_game_state)->shadow_render_flg |= G5_SHADOW_RENDER_DEVOUR;
        ((BirkinG5GameStateDevour *)g_game_state)->pl_max_hp = actor->rot_y + ANGLE_180;
        sndmgr_queue_actor_sfx(6, actor);
    case G5_DEVOUR_GRAB:
        if (actor->anim_ctrl.b.b1 == G5_DEVOUR_GRAB_SFX_FRAME) {
            sndmgr_queue_actor_sfx(7, actor);
        }
        if (actor->anim_ctrl.b.b1 >= G5_DEVOUR_BLOOD_START_FRAME && actor->anim_ctrl.b.b1 < G5_DEVOUR_BLOOD_END_FRAME) {
            BirkinG5DevourPart *p = F5_PTR_GET(actor->parts_ptr, BirkinG5DevourPart);
            u32 r;
            fx_offset.vx = G5_ESP_OFS_JITTER_256 - (actor_rand_u8() & BYTE_MASK) * 2;
            fx_offset.vy = G5_ESP_OFS_JITTER_256 - (actor_rand_u8() & BYTE_MASK) * 2;
            fx_offset.vz = G5_ESP_OFS_JITTER_256 - (actor_rand_u8() & BYTE_MASK) * 2;
            r = actor_rand_u8();
            esp_spawn_basic(((r & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_MED_BASE), actor->rot_y, &p[4].world_mtx, &fx_offset);
        }
        actor_apply_grapple_offset(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_FAST) != 0) {
            actor->routine_2 = 2;
        }
        break;
    case G5_DEVOUR_CHEW_INIT:
        actor->anim_ctrl.w = G5_ANIM_DEVOUR_CHEW;
        actor->routine_2 = 3;
        sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
        actor->action_timer = G5_DEVOUR_CHEW_FRAMES;
    case G5_DEVOUR_CHEW:
        {
            BirkinG5DevourPart *p;
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_FAST);
            if (actor->action_timer != 0) {
                actor->action_timer--;
            }
            p = &F5_PTR_GET(actor->parts_ptr, BirkinG5DevourPart)[2];
            if (actor->action_timer == 0 && F5_PTR_GET(p->morph_ctrl, BirkinG5DevourMorphCtrl)->morph_frame < G5_JAW_CLOSE_THRESH) {
                actor->jaw_work = 0;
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

void birkin_g5_fx_flame_hit(BirkinG5BloodWorkA *actor) {

    SVECTOR fx_offset;
    BirkinG5BloodPartA *p;
    void *m;

    p = &F5_PTR_GET(actor->parts_ptr, BirkinG5BloodPartA)[2];
    fx_offset.vx = ((BirkinG5GameStateHitPosA *)g_game_state)->hit_pos_x_lo - p->world_tx_lo;
    fx_offset.vy = ((BirkinG5GameStateHitPosA *)g_game_state)->hit_pos_y_lo - p->world_ty_lo;
    fx_offset.vz = ((BirkinG5GameStateHitPosA *)g_game_state)->hit_pos_z_lo - p->world_tz_lo;
    m = &p->world_mtx;
    esp_spawn_basic(G5_ESP_FLAME_BIG, actor->rot_y, m, &fx_offset);
    esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 4) | G5_ESP_ACID_SPARK, actor->rot_y, m, &fx_offset);
    fx_offset.vx += G5_FX_FLAME_OFS_X;
    esp_spawn_basic(G5_ESP_FLAME_BIG, actor->rot_y, m, &fx_offset);
    fx_offset.vx -= G5_FX_FLAME_OFS_X;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_8000) | G5_ESP_FLAME_GROUP, actor->rot_y, m, &fx_offset);
    fx_offset.vz -= G5_FX_FLAME_OFS_Z1;
    fx_offset.vy = (fx_offset.vy + G5_ESP_OFS_JITTER_256) - (actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_8000) | G5_ESP_FLAME_GROUP, actor->rot_y, m, &fx_offset);
    fx_offset.vz -= G5_FX_FLAME_OFS_Z2;
    fx_offset.vy = (fx_offset.vy + G5_ESP_OFS_JITTER_256) - (actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_4000) | G5_ESP_FLAME_GROUP, actor->rot_y, m, &fx_offset);
    fx_offset.vz += G5_FX_FLAME_OFS_Z3;
    fx_offset.vy = (fx_offset.vy + G5_ESP_OFS_JITTER_256) - (actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_8000) | G5_ESP_FLAME_GROUP, actor->rot_y, m, &fx_offset);
    fx_offset.vz += G5_FX_FLAME_OFS_Z2;
    fx_offset.vy = (fx_offset.vy + G5_ESP_OFS_JITTER_256) - (actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_4000) | G5_ESP_FLAME_GROUP, actor->rot_y, m, &fx_offset);
}

void birkin_g5_fx_acid_hit(BirkinG5BloodWorkB *actor) {

    BirkinG5BloodSvecB fx_offset;
    BirkinG5BloodPartB *p = &F5_PTR_GET(actor->parts_ptr, BirkinG5BloodPartB)[2];
    fx_offset.vx = ((BirkinG5GameStateHitPosB *)g_game_state)->hit_pos_x_lo - p->world_tx_lo;
    fx_offset.vy = ((BirkinG5GameStateHitPosB *)g_game_state)->hit_pos_y_lo - p->world_ty_lo;
    fx_offset.vz = ((BirkinG5GameStateHitPosB *)g_game_state)->hit_pos_z_lo - p->world_tz_lo;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_10096) | G5_ESP_ACID_GROUP, actor->rot_y, &p->mat, &fx_offset);
    fx_offset.vx += G5_FX_FLAME_OFS_X;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_10000) | G5_ESP_ACID_GROUP, actor->rot_y, &p->mat, &fx_offset);
    fx_offset.vx -= G5_FX_FLAME_OFS_X;
    fx_offset.vz -= G5_FX_ACID_OFS_Z1;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_8000) | G5_ESP_ACID_GROUP, actor->rot_y, &p->mat, &fx_offset);
    fx_offset.vz += G5_FX_ACID_OFS_Z2;
    fx_offset.vy = (s16)(fx_offset.vy + G5_ESP_OFS_JITTER_256) - (((s32)actor_rand_u8() & BYTE_MASK) * 2);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_8000) | G5_ESP_ACID_GROUP, actor->rot_y, &p->mat, &fx_offset);
    fx_offset.vz = (s16)(fx_offset.vz - G5_FX_ACID_OFS_Z3) + (((s32)actor_rand_u8() & BYTE_MASK) * 2);
    fx_offset.vy = (s16)(fx_offset.vy + G5_ESP_OFS_JITTER_256) - (((s32)actor_rand_u8() & BYTE_MASK) * 2);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_6000) | G5_ESP_ACID_GROUP, actor->rot_y, &p->mat, &fx_offset);
    fx_offset.vz = (s16)(fx_offset.vz + G5_ESP_OFS_JITTER_256) - (((s32)actor_rand_u8() & BYTE_MASK) * 2);
    fx_offset.vy = (s16)(fx_offset.vy + G5_ESP_OFS_JITTER_256) - (((s32)actor_rand_u8() & BYTE_MASK) * 2);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_6000) | G5_ESP_ACID_GROUP, actor->rot_y, &p->mat, &fx_offset);
}

void birkin_g5_fx_explosive_hit(BirkinG5BloodWorkC *actor) {

    BirkinG5BloodSvecC sv;
    BirkinG5BloodPartC *p;

    p = &F5_PTR_GET(actor->parts, BirkinG5BloodPartC)[2];
    sv.vx = ((BirkinG5GameStateHitPosC *)g_game_state)->hit_pos_x_lo - p->world_tx_lo;
    sv.vy = ((BirkinG5GameStateHitPosC *)g_game_state)->hit_pos_y_lo - p->world_ty_lo;
    sv.vz = ((BirkinG5GameStateHitPosC *)g_game_state)->hit_pos_z_lo - p->world_tz_lo;
    esp_spawn_basic(G5_ESP_FLAME_BIG, actor->rot_y, p->world_mtx, &sv);
    esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) | G5_ESP_ACID_SPARK, actor->rot_y, p->world_mtx, &sv);
}

void birkin_g5_fx_rocket_hit(BirkinG5BloodWorkD *actor) {

    SVECTOR fx_offset;
    u8 *p1;
    u8 *p2;

    p1 = F5_PTR_GET(actor->parts_ptr, u8);
    fx_offset.vx = G5_FX_RKT_P0_X1 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vy = G5_FX_RKT_P0_Y1 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vz = G5_ESP_OFS_JITTER_256 - (actor_rand_u8() & BYTE_MASK) * 2;
    p1 += G5_PARTS_ROOT_WORLD_OFF;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_10296) | G5_ESP_ROCKET_GROUP, actor->rot_y, p1, &fx_offset);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_6000) | G5_ESP_ACID_GROUP, actor->rot_y, p1, &fx_offset);

    fx_offset.vx = G5_FX_RKT_P0_X1 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vy = G5_FX_RKT_P0_Y2 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vz = G5_FX_RKT_P0_Z2 - (actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_10296) | G5_ESP_ROCKET_GROUP, actor->rot_y, p1, &fx_offset);

    fx_offset.vx = G5_FX_RKT_P0_X3 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vy = G5_FX_RKT_P0_Y3 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vz = -G5_FX_RKT_P0_Z3 - ((s32)actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_10296) | G5_ESP_ROCKET_GROUP, actor->rot_y, p1, &fx_offset);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_6000) | G5_ESP_ACID_GROUP, actor->rot_y, p1, &fx_offset);

    fx_offset.vx = G5_FX_RKT_P0_X4 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vy = G5_FX_RKT_P0_Y4 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vz = G5_FX_RKT_P0_Z4 - (actor_rand_u8() & BYTE_MASK) * 2;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_10296) | G5_ESP_ROCKET_GROUP, actor->rot_y, p1, &fx_offset);

    p2 = F5_PTR_GET(actor->parts_ptr, u8);
    fx_offset.vx = G5_FX_RKT_P1_X - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vy = G5_FX_RKT_P0_Y4 - (actor_rand_u8() & BYTE_MASK) * 2;
    fx_offset.vz = G5_FX_RKT_P0_Z4 - (actor_rand_u8() & BYTE_MASK) * 2;
    p2 += G5_PARTS_PART1_WORLD_OFF;
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_6696) | G5_ESP_ROCKET_GROUP, actor->rot_y, p2, &fx_offset);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_SCALE_4000) | G5_ESP_ACID_GROUP, actor->rot_y, p2, &fx_offset);
}

void birkin_g5_damage_dispatch(BirkinG5DmgWork *actor, s32 anim_chunk, s32 anim_delta) {


    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;

    if (actor->routine_0.b.b2 == 0) {
        s32 hit;
        s32 ang;

        sv1.vx = 0;
        sv1.vz = 0;
        sv1.vy = ((BirkinG5GameStateDmg *)g_game_state)->s18000.pl_rot_y;
        gte_rot_matrix_yxz(&sv1, &mat);
        sv1.vx = FX_ONE;
        sv1.vy = 0;
        gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
        hit = 0;
        if (sv1.vx < -G5_AIM_VX_THRESH && actor->routine_0.b.b1 != WPN_FLAMETHROWER && (actor->routine_0.b.b1 < WPN_GRENADE_EXPL || actor->routine_0.b.b1 > WPN_BOWGUN)) {
            u32 r;
            s32 px = ((BirkinG5GameStateDmg *)g_game_state)->s18000.pl_pos_x.w - G5_HIT_PLANE_OFS_X;
            sv2.vz = (sv1.vz * (actor->pos_x.w - px)) / sv1.vx;
            sv2.vx = actor->pos_x.h.lo + G5_HIT_PLANE_OFS_X;
            sv2.vy = -G5_HIT_Y_MID;
                if ((u8)(actor->dmg_hit_zone % 3) == 0) {
                    sv1.vy = -G5_HIT_Y_HIGH;
                }
                if ((u8)(actor->dmg_hit_zone % 3) == 2) {
                    sv1.vy = -G5_HIT_Y_LOW;
                }
                sv2.vz += ((BirkinG5GameStateDmg *)g_game_state)->s18000.pl_pos_z.h.lo;
                if (sv2.vz >= -G5_HIT_Z_CLAMP_CHK) {
                    sv2.vz = -G5_HIT_Z_MAX;
                }
                if (sv2.vz < -G5_HIT_Z_MIN) {
                    sv2.vz = -G5_HIT_Z_MIN;
                }
                if (actor->routine_0.b.b1 == WPN_KNIFE) {
                    sv2.vz = F5_PTR_GET(((BirkinG5GameStateDmg *)g_game_state)->s18000.pl_parts_ptr, BirkinG5PlayerPartRef)->pl_foot_y_lo;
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
        ang = actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, ((BirkinG5GameStateDmg *)g_game_state)->s18000.pl_pos_x.h.lo, ((BirkinG5GameStateDmg *)g_game_state)->s18000.pl_pos_z.h.lo);
        if (hit == 1) {
            sv2.vx = actor->dmg_col_a + G5_HIT_BLOOD_PUSH_X;
            sv2.vy = actor->dmg_col_b;
            sv2.vz = actor->dmg_col_c;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_HEAVY_BASE, (s16)ang, &k_gte_identity_mtx, &sv2);
            sv1.vx += G5_HIT_BLOOD_PUSH_X;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_HEAVY_BASE) | G5_ESP_BLOOD_ALT_BIT, (s16)ang, &k_gte_identity_mtx, &sv2);
            if (actor->routine_0.b.b1 != WPN_KNIFE) {
                sndmgr_queue_actor_sfx(8, actor);
            }
        }
        if (actor->routine_0.b.b1 == WPN_GRENADE_EXPL || actor->routine_0.b.b1 == WPN_ROCKET_LAUNCHER) {
            birkin_g5_fx_explosive_hit((BirkinG5BloodWorkC *)actor);
        }
        if (actor->routine_0.b.b1 == WPN_GRENADE_FLAME) {
            birkin_g5_fx_flame_hit((BirkinG5BloodWorkA *)actor);
        }
        if (actor->routine_0.b.b1 == WPN_GRENADE_ACID) {
            birkin_g5_fx_acid_hit((BirkinG5BloodWorkB *)actor);
        }
        if (actor->routine_0.b.b1 == WPN_SPARK_SHOT) {
            birkin_g5_fx_rocket_hit((BirkinG5BloodWorkD *)actor);
        }
        if (k_birkin_g5_flinch_weight_tbl[actor->routine_0.b.b1 - 1] >= G5_FLINCH_HEAVY_THRESH) {
            actor->hit_react_cnt = 7;
        }
        if (actor->blood_fx_timer & 2) {
            actor->routine_0.w = actor->dmg_accum;
            if (actor->routine_0.b.b0 == RE2_ROUTINE_MOVE) {
                birkin_g5_ai_dispatch(actor, anim_chunk, anim_delta);
                return;
            }
        } else {
            actor->flinch_timer += k_birkin_g5_flinch_weight_tbl[actor->routine_0.b.b1 - 1];
            if (!(actor->blood_fx_timer & 1)) {
                actor->blood_fx_timer |= 1;
                actor->flinch_cnt = G5_FLINCH_DECAY_TICKS;
            }
            if (actor->flinch_timer < G5_FLINCH_ACCUM_LIMIT) {
                actor->routine_0.w = actor->dmg_accum;
                birkin_g5_ai_dispatch(actor, anim_chunk, anim_delta);
                return;
            }
            actor->flinch_timer = 0;
            actor->flinch_cnt = 0;
            actor->blood_fx_timer &= ~1;
        }
    }
    birkin_g5_damage_flinch((BirkinG5StateWork *)actor, anim_chunk, anim_delta);
}

void birkin_g5_damage_flinch(BirkinG5StateWork *actor, s32 anim_chunk, s32 anim_delta) {
    actor->boss_state_flg |= 2;
    switch (actor->routine.b.routine_2) {
    case G5_FLINCH_INIT:
        actor->anim_ctrl.w = G5_ANIM_FLINCH;
        actor->routine.b.routine_2 = 1U;
        sndmgr_queue_actor_sfx(G5_SFX_FLINCH, actor);

    case G5_FLINCH_PLAY:
        if (actor->anim_ctrl.b.anim_frame == G5_FLINCH_SFX_FRAME) {
            sndmgr_queue_actor_sfx(9, actor);
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW) != 0) {
            actor->routine.w = G5_RTN_IDLE;
            actor->boss_state_flg &= G5_BOSS_FLG_CLEAR_BUSY;
        }
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void birkin_g5_death_dispatch(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {
    birkin_g5_death_collapse(actor, anim_chunk, anim_delta);
}

void birkin_g5_death_collapse(BirkinG5Actor *actor, s32 anim_chunk, s32 anim_delta) {


    BirkinG5DeathPathSvec fx_pos;
    BirkinG5DeathPathSvec aim_vec;
    MATRIX rot_mtx;
    u8 idle_tentacles[8];
    BirkinG5Part *p;
    s32 cnt;
    s32 tmp;
    s32 i;

    switch (actor->state.parts.sub_state) {
    case G5_DEATH_INIT: {
        s32 flag;
        aim_vec.vx = 0;
        aim_vec.vz = 0;
        aim_vec.vy = ((BirkinG5GameStateDeath *)g_game_state)->s18000.pl_rot_y;
        gte_rot_matrix_yxz(&aim_vec, &rot_mtx);
        aim_vec.vx = FX_ONE;
        aim_vec.vy = 0;
        gte_apply_matrix_sv_asm(&rot_mtx, &aim_vec, &aim_vec);
        flag = 0;
        if (aim_vec.vx < -G5_AIM_VX_THRESH) {
            u8 c = actor->state.parts.dmg_type;
            if (c != WPN_FLAMETHROWER && (c < WPN_GRENADE_EXPL || c >= WPN_COLT_SAA)) {
                s32 px = ((BirkinG5GameStateDeath *)g_game_state)->s18000.pl_pos_x - G5_HIT_PLANE_OFS_X;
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
                fx_pos.vz += (u16)((BirkinG5GameStateDeath *)g_game_state)->s18000.pl_pos_z;
                if (fx_pos.vz >= -G5_HIT_Z_CLAMP_CHK) {
                    fx_pos.vz = -G5_HIT_Z_MAX;
                }
                if (fx_pos.vz < -G5_HIT_Z_MIN) {
                    fx_pos.vz = -G5_HIT_Z_MIN;
                }
                if (actor->state.parts.dmg_type == WPN_KNIFE) {
                    fx_pos.vz = ((BirkinG5Part *)F5_PTR_GET(((BirkinG5GameStateDeath *)g_game_state)->s18000.pl_parts_ptr, u8))[11].world_mtx.pos.pos_z_lo;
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
        tmp = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, (s16)((BirkinG5GameStateDeath *)g_game_state)->s18000.pl_pos_x, (s16)((BirkinG5GameStateDeath *)g_game_state)->s18000.pl_pos_z);
        if (flag == 1) {
            fx_pos.vx = actor->jaw_x.u.lo + G5_HIT_BLOOD_PUSH_X;
            fx_pos.vy = actor->jaw_y.u.lo;
            fx_pos.vz = actor->jaw_z.u.lo;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_HEAVY_BASE, (s16)tmp, &k_gte_identity_mtx, &fx_pos);
            aim_vec.vx += G5_HIT_BLOOD_PUSH_X;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_HEAVY_BASE) | G5_ESP_BLOOD_ALT_BIT, (s16)tmp, &k_gte_identity_mtx, &fx_pos);
            if (actor->state.parts.dmg_type != WPN_KNIFE) {
                sndmgr_queue_actor_sfx(8, actor);
            }
        }
        if (actor->state.parts.dmg_type == WPN_GRENADE_EXPL || actor->state.parts.dmg_type == WPN_ROCKET_LAUNCHER) {
            birkin_g5_fx_explosive_hit((BirkinG5BloodWorkC *)actor);
        }
        if (actor->state.parts.dmg_type == WPN_GRENADE_FLAME) {
            birkin_g5_fx_flame_hit((BirkinG5BloodWorkA *)actor);
        }
        if (actor->state.parts.dmg_type == WPN_GRENADE_ACID) {
            birkin_g5_fx_acid_hit((BirkinG5BloodWorkB *)actor);
        }
        if (actor->state.parts.dmg_type == WPN_SPARK_SHOT) {
            birkin_g5_fx_rocket_hit((BirkinG5BloodWorkD *)actor);
        }
        actor->rumble_timer = G5_DEATH_RUMBLE_FRAMES;
        if (actor->boss_flags & 2) {
            actor->hp = 0;
            actor->state.word = actor->saved_state;
            actor->boss_flags |= 4;
            if (actor->state.parts.main_state == RE2_ROUTINE_MOVE) {
                birkin_g5_ai_dispatch(actor, anim_chunk, anim_delta);
                return;
            }
            birkin_g5_damage_flinch((BirkinG5StateWork *)actor, anim_chunk, anim_delta);
            return;
        }
        actor->hp = -1;
        actor->anim.word = G5_ANIM_DEATH_A;
        actor->state.parts.sub_state = 1;
        actor->event_flags |= 2;
        sndmgr_queue_actor_sfx(G5_SFX_GROAN, actor);
        p = F5_PTR_GET(actor->parts, BirkinG5Part);
        actor->invuln_flags |= S8_SIGN_BIT;
        cnt = 7;
        do {
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE), actor->yaw, p->world_mtx.raw, 0);
            p++;
        } while (--cnt != 0);
        actor->jaw_state = 5;
        actor->jaw_sub_state = 0;
        actor->step_idx.u = 0;
        actor->status_flags |= 2;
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
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW) != 0) {
            actor->state.parts.sub_state = 2;
            actor->anim.word = G5_ANIM_DEATH_B;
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
            p = F5_PTR_GET(actor->parts, BirkinG5Part);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_HEAVY_BASE), actor->yaw, p[2].world_mtx.raw, &fx_pos);
            actor->step_idx.u += 1;
        }
        if (actor->anim.parts.frame == G5_DEATH_PATH_RESET_FRAME) {
            actor->step_idx.u = 0;
        }
        if (!(actor->anim.parts.frame & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((actor->tentacle_busy_mask >> i) & 1) && !((actor->tentacle_busy_mask >> (i + 4)) & 1)) {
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
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW) != 0) {
            actor->anim.word = G5_ANIM_DEATH_A;
            if (!(actor_rand_u8() & 3)) {
                actor->anim.word = G5_ANIM_FLINCH;
            }
        }
        actor->timer_a.s -= 1;
        if (actor->timer_a.s == -1) {
            BirkinG5Part *base;
            actor->state.parts.sub_state = 3;
            actor->boss_flags |= 8;
            birkin_g5_set_eye_target(0, 0, 0);
            birkin_g5_set_eye_target(1, 0, 0);
            base = F5_PTR_GET(actor->parts, BirkinG5Part);
            base[2].flags |= G5_PART_FLG_SCALE_EN;
            p = &base[2];
            p->scale_x = FX_ONE;
            p->scale_y = FX_ONE;
            p->scale_z = FX_ONE;
            actor->anim.word = G5_ANIM_DEATH_SLUMP;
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
        if (!(actor->anim.parts.frame & 3)) {
            u8 n;
            cnt = 4;
            i = 0;
            n = 0;
            do {
                if (!((actor->tentacle_busy_mask >> i) & 1) && !((actor->tentacle_busy_mask >> (i + 4)) & 1)) {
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
            actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_SLOW);
        }
    case G5_DEATH_COLLAPSE_MORPH: {
        s16 val;
        s32 y;
        actor->timer_a.s += 1;
        if (actor->timer_a.u & 1) {
            p = F5_PTR_GET(actor->parts, BirkinG5Part);
            if ((p->tint_rgb & BYTE_MASK) != G5_TINT_DARK_R) {
                p->tint_rgb -= 1;
            }
            if ((p->tint_rgb & G5_TINT_MASK_G) != G5_TINT_DARK_G) {
                p->tint_rgb -= G5_TINT_STEP_G;
            }
            if ((p->tint_rgb & G5_TINT_MASK_B) != G5_TINT_DARK_B) {
                p->tint_rgb -= G5_TINT_STEP_B;
            }
            p->tint_rgba = camutil_bswap32(p->tint_rgb) | BYTE_MASK;
            p = &F5_PTR_GET(actor->parts, BirkinG5Part)[2];
            if ((p->tint_rgb & BYTE_MASK) != G5_TINT_DARK_R) {
                p->tint_rgb -= 1;
            }
            if ((p->tint_rgb & G5_TINT_MASK_G) != G5_TINT_DARK_G) {
                p->tint_rgb -= G5_TINT_STEP_G;
            }
            if ((p->tint_rgb & G5_TINT_MASK_B) != G5_TINT_DARK_B) {
                p->tint_rgb -= G5_TINT_STEP_B;
            }
            p->tint_rgba = camutil_bswap32(p->tint_rgb) | BYTE_MASK;
        }
        p = &F5_PTR_GET(actor->parts, BirkinG5Part)[2];
        val = F5_PTR_GET(p->morph, BirkinG5MorphTrack)->collapse_w;
        tmp = G5_COLLAPSE_STEP_PHASE0;
        if (val >= G5_COLLAPSE_PHASE3) {
            tmp = 4;
        } else if (val >= G5_COLLAPSE_PHASE2) {
            tmp = 8;
        } else if (val >= G5_COLLAPSE_PHASE1) {
            tmp = G5_COLLAPSE_STEP_PHASE1;
        }
        F5_PTR_GET(p->morph, BirkinG5MorphTrack)->collapse_w += tmp;
        if (F5_PTR_GET(p->morph, BirkinG5MorphTrack)->collapse_w >= G5_COLLAPSE_DONE) {
            actor->state.parts.sub_state = 5;
        }
        y = G5_PART2_TRANS_Y - ((s32)(F5_PTR_GET(p->morph, BirkinG5MorphTrack)->collapse_w * G5_COLLAPSE_DROP_Y) / FX_ONE);
        p->trans_y = y;
        actor->pos_y = G5_PART2_TRANS_Y - y;
        break;
    }
    case G5_DEATH_DONE:
        break;
    }
}

void birkin_g5_attack_dispatch(void *actor) {
    F5_FPTR_GET(k_birkin_g5_attack_pl_hit_tbl[((BirkinG5StateWork *)actor)->routine.b.routine_1], BirkinG5VoidFn)();
}

void birkin_g5_attack_noop(void) {

}

void birkin_g5_corpse_noop(void) {

}

void birkin_g5_player_hit_dispatch(void *actor) {
    F5_FPTR_GET(k_birkin_g5_attack_pl_hit_tbl[((BirkinG5StateWork *)actor)->routine.b.routine_1], BirkinG5VoidFn)();
}

void birkin_g5_player_hit_noop(void) {

}

void birkin_g5_player_hit_alt_noop(void) {

}

void birkin_g5_player_dead_dispatch(void *actor) {
    F5_FPTR_GET(k_birkin_g5_pl_dead_tbl[((BirkinG5StateWork *)actor)->routine.b.routine_1], BirkinG5VoidFn)();
}

void birkin_g5_player_dead_devour(BirkinG5DeathWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 pad[2];

    switch (actor->routine_2) {
    case G5_PL_DEVOUR_INIT:
        actor->anim_ctrl.w = G5_ANIM_PL_DEVOUR_START;
        actor->routine_2 = 1;
        ((BirkinG5GameStateDeathChk *)g_game_state)->game_status_flg |= G5_PL_STATUS_DEVOUR;
        actor->boss_flg_a = 1;
        actor->dmg_type_flg |= S8_SIGN_BIT;
        sndmgr_queue_sfx_3d(G5_SFX_PL_DEVOUR, &actor->pos_x);
    case G5_PL_DEVOUR_PULL:
        actor->pos_x += (actor->grapple_ofs_x - actor->pos_x) >> 1;
        actor->pos_z += (actor->grapple_ofs_z - actor->pos_z) >> 1;
        actor_turn_toward_yaw(actor, actor->action_timer, ANGLE_22_5);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_FAST);
        if (actor->anim_ctrl.b.anim_frame == 8) {
            actor->routine_2 = 2;
            actor->rot_y = actor->action_timer;
            sndmgr_queue_sfx_3d(G5_SFX_PL_DEVOUR, &actor->pos_x);
        }
        break;
    case G5_PL_DEVOUR_FINISH:
        ((BirkinG5GameStateDeathChk *)g_game_state)->pl_rot_y += ANGLE_180;
        actor_apply_grapple_offset(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        ((BirkinG5GameStateDeathChk *)g_game_state)->pl_rot_y -= ANGLE_180;
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), G5_ANIM_STEP_FAST) != 0) {
            actor->routine_2 = 3;
        }
        break;
    }
}

s32 birkin_g5_init_morph(void *actor, s32 buf_ptr) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    return F5_PTR_ADDR(skin_alloc_joint_blend_bufs(w, F5_PTR_GET(w->parts_ptr, BirkinG5SkinPart), &g_birkin_g5_skin_joint_1, skin_alloc_joint_blend_bufs(w, F5_PTR_GET(w->parts_ptr, BirkinG5SkinPart), &g_birkin_g5_skin_joint_0, F5_PTR(void, buf_ptr))));
}

void birkin_g5_step_morph(void *actor) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    s32 pad[8];
    BirkinG5SkinPart *parts;
    void *root_rot_mtx;
    void *base_world_mtx;

    root_rot_mtx = w->rot_mtx;
    parts = F5_PTR_GET(w->parts_ptr, BirkinG5SkinPart);
    gte_rot_matrix_yxz(w->rot, root_rot_mtx);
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
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    BirkinG5JawPartDispatch *p = (BirkinG5JawPartDispatch *)jaw_part;
    F5_FPTR_GET(k_birkin_g5_jaw_state_tbl[w->jaw_state], k_birkin_g5_jaw_state_tbl_PcFn)(w, p);
    morph_anim_eval_verts_only(w, p, F5_PTR(void, p->morph_verts), F5_PTR_GET(p->morph_ctrl, BirkinG5JawRecoilMorph));
}

void birkin_g5_jaw_idle_chomp(BirkinG5JawWork *actor, BirkinG5JawPart *jaw_part) {


    switch (actor->jaw_sub_state) {
    case G5_JAW_IDLE_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_timer = (actor_rand_u8() & BIT_MASK_5) + G5_JAW_IDLE_TIMER_BASE;
        actor->jaw_target_frame = 6;
        actor->jaw_phase = 0;
    case G5_JAW_IDLE_OPEN:
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrl)->morph_weight != 0) {
            F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrl)->morph_weight >>= 1;
        }
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrl)->morph_frame += actor->jaw_target_frame;
        if (actor->jaw_target_frame < G5_JAW_IDLE_OPEN_SPD_MAX && actor->jaw_phase == 0) {
            actor->jaw_target_frame += 6;
            if (actor->jaw_target_frame >= G5_JAW_IDLE_OPEN_SPD_MAX) {
                actor->jaw_phase = 1;
                actor->jaw_target_frame = G5_JAW_IDLE_OPEN_SPD_MAX;
            }
        }
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrl)->morph_frame > G5_JAW_IDLE_OPEN_MAX) {
            actor->jaw_target_frame -= 6;
            if (actor->jaw_target_frame < 0) {
                actor->jaw_sub_state = 2;
                actor->jaw_target_frame = 8;
                actor->jaw_phase = 0;
            }
        }
        break;
    case G5_JAW_IDLE_CLOSE:
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrl)->morph_frame -= actor->jaw_target_frame;
        if (actor->jaw_target_frame < G5_JAW_IDLE_CLOSE_SPD_MAX && actor->jaw_phase == 0) {
            actor->jaw_target_frame += 8;
            if (actor->jaw_target_frame >= G5_JAW_IDLE_CLOSE_SPD_MAX) {
                actor->jaw_phase = 1;
                actor->jaw_target_frame = G5_JAW_IDLE_CLOSE_SPD_MAX;
            }
        }
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrl)->morph_frame < -G5_JAW_IDLE_CLOSE_MIN) {
            actor->jaw_target_frame -= 8;
            if (actor->jaw_target_frame < 0) {
                actor->jaw_sub_state = 1;
                actor->jaw_target_frame = 6;
                actor->jaw_phase = 0;
            }
        }
        break;
    default:
        return;
    }

    if (actor->phase_flags < G5_DIST_DEVOUR_MAX && actor->eye_target_idx == 0 &&
        actor_calc_turn_step_xz(actor, ((BirkinG5GameStatePlHit *)g_game_state)->pl_pos_x, ((BirkinG5GameStatePlHit *)g_game_state)->pl_pos_z, ANGLE_11_25) == 0 &&
        ((BirkinG5GameStatePlHit *)g_game_state)->pl_status_flg == 0 && !(actor->blood_fx_timer & 4)) {
        actor->jaw_work = 1;
        actor->jaw_sub_state = 0;
        if (((BirkinG5GameStatePlHit *)g_game_state)->pl_hp <= 0 && actor->hp >= 0) {
            actor->routine_0 = G5_RTN_DEVOUR;
            pl_apply_damage(G5_DEVOUR_DAMAGE, 0);
            ((BirkinG5GameStatePlHit *)g_game_state)->pl_status_flg |= G5_PL_STATUS_LOCK;
            actor->jaw_work = 4;
            actor->jaw_sub_state = 0;
            ((BirkinG5GameStatePlHit *)g_game_state)->sys_flg_0 |= G5_SYSFLG_DEVOUR_CAM;
        }
    }
}

void birkin_g5_jaw_bite_lunge(BirkinG5Actor *actor, BirkinG5Part *jaw_part) {


    BirkinG5DeathPathSvec fx_offset;

    switch (actor->jaw_sub_state) {
    case G5_JAW_BITE_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_speed.u = 0;
        actor->jaw_hold_timer.u = 0;
        actor->bite_blood_timer.s = 0;
    case G5_JAW_BITE_WINDUP:
        if (F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_lunge_w.s != 0) {
            F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_lunge_w.s >>= 1;
        }
        F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_open_w -= actor->jaw_speed.s;
        if (F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_open_w < -G5_JAW_WIDE_OPEN_MIN) {
            actor->jaw_sub_state = 2;
        }
        F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_lunge_w.s += actor->jaw_speed.s >> 1;
        actor->jaw_speed.u += G5_JAW_WINDUP_ACCEL;
        break;
    case G5_JAW_BITE_LUNGE:
        F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_open_w += actor->jaw_speed.s;
        if (F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_open_w > 0) {
            F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_open_w = 0;
        }
        F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_lunge_w.s += actor->jaw_speed.s;
        if (F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_lunge_w.s >= G5_JAW_LUNGE_PEAK) {
            actor->jaw_sub_state = 3;
            actor->jaw_hold_timer.u = G5_JAW_BITE_HOLD_TICKS;
            sndmgr_queue_actor_sfx(6, actor);
        }
        actor->pos_x.w += actor->jaw_speed.s >> 3;
        if (actor->pos_x.w >= G5_POS_X_LUNGE_CAP) {
            actor->pos_x.w -= actor->jaw_speed.s >> 3;
        }
        if ((actor->jaw_speed.s >> 3) >= G5_JAW_LUNGE_RUMBLE_SPD) {
            actor->rumble_timer = 4;
        }
        actor->jaw_reach += G5_JAW_LUNGE_REACH_STEP;
        if (actor->jaw_reach >= G5_JAW_LUNGE_REACH_CAP) {
            actor->jaw_reach = G5_JAW_LUNGE_REACH_MAX;
        }
        actor->jaw_x.w += G5_JAW_LUNGE_HIT_OFS_X;
        if (actor_within_xz_dist(&actor->jaw_x.w, &g_player_pos, G5_JAW_LUNGE_HIT_RAD) != 0 &&
            (((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_status_flg == 0 ||
             (actor->bite_blood_timer.s == 0 && ((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_hp >= 0 &&
              ((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_move_no == 5 && ((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_move_cnt < 2))) {
            pl_apply_damage(G5_BITE_DAMAGE, 1);
            if ((F5_PTR_ADDR(jaw_part) << 1) & 1U) {
                pad_rumble_add_small(0, (s32)F5_PTR_ADDR(jaw_part));
            }
            g_player_state_word = G5_PL_RTN_DAMAGE_KB;
            F5_PTR_SET(((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_target_ptr, void, actor);
            ((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_status_flg |= G5_PL_STATUS_LOCK;
            actor->bite_blood_timer.s = G5_BITE_BLOOD_DURATION;
            sndmgr_queue_actor_sfx(G5_SFX_BITE_CRUNCH, actor);
            pad_rumble_add_small(8, 0);
            pad_rumble_add_large(G5_RUMBLE_BITE_HIT_DUR, G5_RUMBLE_POWER_MAX, 4);
        }
        actor->jaw_x.w -= G5_JAW_LUNGE_HIT_OFS_X;
        actor->jaw_speed.u += G5_JAW_LUNGE_ACCEL;
        break;
    case G5_JAW_BITE_HOLD:
        if (--actor->jaw_hold_timer.s == -1) {
            actor->jaw_sub_state = 4;
        }
        F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_lunge_w.s = (F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_lunge_w.u + G5_JAW_HOLD_JITTER) - ((actor->jaw_hold_timer.u & 1) << 8);
        break;
    case G5_JAW_BITE_RETRACT:
        F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_lunge_w.s -= G5_JAW_RETRACT_STEP;
        actor->jaw_x.w += G5_JAW_LUNGE_HIT_OFS_X;
        if (actor_within_xz_dist(&actor->jaw_x.w, &g_player_pos, G5_JAW_RETRACT_NEAR_RAD) != 0) {
            F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_lunge_w.s -= G5_JAW_RETRACT_NEAR_STEP;
        }
        actor->jaw_x.w -= G5_JAW_LUNGE_HIT_OFS_X;
        if (F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_lunge_w.s < 0) {
            F5_PTR_GET(jaw_part->morph, BirkinG5MorphTrack)->jaw_lunge_w.s = 0;
            actor->jaw_state = 0;
            actor->jaw_sub_state = 0;
            actor->jaw_cooldown = 5;
        }
        actor->jaw_reach -= G5_JAW_RETRACT_REACH_STEP;
        if (actor->jaw_reach < G5_HIT_CYL_Z) {
            actor->jaw_reach = G5_HIT_CYL_Z;
        }
        break;
    }
    if (actor->bite_blood_timer.s != 0) {
        BirkinG5Part *p1 = F5_PTR_GET(actor->parts, BirkinG5Part);
        BirkinG5Part *p2;
        actor->bite_blood_timer.u -= 1;
        fx_offset.vx = G5_FX_BITE_BLOOD_X1;
        fx_offset.vy = ((actor_rand_u8() & BYTE_MASK) * 2) + G5_FX_BITE_BLOOD_Y_BASE;
        fx_offset.vz = (actor_rand_u8() & BYTE_MASK) + G5_ESP_OFS_JITTER_128;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_BITE_BASE), actor->yaw, p1[4].world_mtx.raw, &fx_offset);
        fx_offset.vx = G5_FX_BITE_BLOOD_X2;
        fx_offset.vy = ((actor_rand_u8() & BYTE_MASK) * 2) + G5_FX_BITE_BLOOD_Y_BASE;
        fx_offset.vz = (actor_rand_u8() & BYTE_MASK) + G5_ESP_OFS_JITTER_128;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_BITE_BASE), actor->yaw, p1[4].world_mtx.raw, &fx_offset);
        p2 = (BirkinG5Part *)F5_PTR_GET(((BirkinG5GameStateJaw *)g_game_state)->s18000.pl_parts_ptr, u8);
        fx_offset.vx = G5_ESP_OFS_JITTER_256 - ((actor_rand_u8() & BYTE_MASK) * 2);
        fx_offset.vy = 0;
        fx_offset.vz = G5_ESP_OFS_JITTER_256 - ((actor_rand_u8() & BYTE_MASK) * 2);
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_MED_BASE), 0, p2->world_mtx.raw, &fx_offset);
    }
}

void birkin_g5_jaw_recoil(void *actor, void *jaw_part) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;
    BirkinG5JawPartDispatch *p = (BirkinG5JawPartDispatch *)jaw_part;
    u8 sub_state;
    BirkinG5JawRecoilMorph *morph_ctrl;

    sub_state = w->jaw_sub_state;
    switch (sub_state) {
    case G5_JAW_RECOIL_INIT:
        w->jaw_sub_state = 1U;
        w->jaw_recoil_vel = G5_JAW_RECOIL_VEL_INIT;
        w->jaw_recoil_cnt = G5_JAW_RECOIL_STEPS_U;
        w->jaw_recoil_max = G5_JAW_RECOIL_STEPS_U;
        w->jaw_recoil_dir = 1;
    case G5_JAW_RECOIL_OSCILLATE:
        morph_ctrl = F5_PTR_GET(p->morph_ctrl, BirkinG5JawRecoilMorph);
        morph_ctrl->morph_angle += w->jaw_recoil_vel;
        w->jaw_recoil_vel -= w->jaw_recoil_dir * 4;
        if (--w->jaw_recoil_cnt == -1) {
            w->jaw_recoil_cnt = w->jaw_recoil_max;
            w->jaw_recoil_max -= 1;
            w->jaw_recoil_dir *= -1;
            if (w->jaw_recoil_cnt == 0) {
                w->jaw_state = 0;
                w->jaw_sub_state = 0U;
            }
        }
        break;
    }
}

void birkin_g5_jaw_intro_roar(BirkinG5JawWorkB *actor, BirkinG5JawPartB *jaw_part) {

    switch (actor->jaw_work.jaw_sub_state) {
    case G5_JAW_ROAR_INIT:
        actor->jaw_work.jaw_sub_state = 1;
        actor->jaw_work.jaw_timer = (actor_rand_u8() & BIT_MASK_5) + G5_JAW_ROAR_TIMER_BASE;
        actor->jaw_work.routine_2 = 6;
        actor->jaw_work.jaw_phase = 0;
    case G5_JAW_ROAR_OPEN:
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlB)->morph_weight != 0) {
            F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlB)->morph_weight >>= 1;
        }
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlB)->morph_frame += actor->jaw_work.routine_2;
        if (actor->jaw_work.routine_2 < G5_JAW_IDLE_OPEN_SPD_MAX && actor->jaw_work.jaw_phase == 0) {
            actor->jaw_work.routine_2 += 6;
            if (actor->jaw_work.routine_2 >= G5_JAW_IDLE_OPEN_SPD_MAX) {
                actor->jaw_work.jaw_phase = 1;
                actor->jaw_work.routine_2 = G5_JAW_IDLE_OPEN_SPD_MAX;
            }
        }
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlB)->morph_frame >= G5_JAW_ROAR_OPEN_MAX) {
            actor->jaw_work.routine_2 -= 6;
            if (actor->jaw_work.routine_2 < 0) {
                actor->jaw_work.jaw_sub_state = 2;
                actor->jaw_work.routine_2 = 8;
                actor->jaw_work.jaw_phase = 0;
            }
        }
        break;
    case G5_JAW_ROAR_CLOSE:
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlB)->morph_frame -= actor->jaw_work.routine_2;
        if (actor->jaw_work.routine_2 < G5_JAW_IDLE_CLOSE_SPD_MAX && actor->jaw_work.jaw_phase == 0) {
            actor->jaw_work.routine_2 += 8;
            if (actor->jaw_work.routine_2 >= G5_JAW_IDLE_CLOSE_SPD_MAX) {
                actor->jaw_work.jaw_phase = 1;
                actor->jaw_work.routine_2 = G5_JAW_IDLE_CLOSE_SPD_MAX;
            }
        }
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlB)->morph_frame < -G5_JAW_ROAR_CLOSE_MIN) {
            actor->jaw_work.routine_2 -= 8;
            if (actor->jaw_work.routine_2 < 0) {
                actor->jaw_work.jaw_sub_state = 1;
                actor->jaw_work.routine_2 = 6;
                actor->jaw_work.jaw_phase = 0;
            }
        }
        if ((u16)(F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlB)->morph_frame - 1) < G5_JAW_ROAR_CURVE_TRIG) {
            actor->jaw_work.jaw_sub_state = 6;
        }
        if (actor->jaw_work.jaw_timer != 0) {
            actor->jaw_work.jaw_timer--;
        }
        break;
    case G5_JAW_ROAR_SNAP_INIT:
        actor->jaw_work.jaw_phase = (actor_rand_u8() & 3) + 7;
        actor->jaw_work.jaw_sub_state = 4;
        actor->jaw_work.routine_2 = 0;
    case G5_JAW_ROAR_SNAP_DOWN:
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlB)->morph_frame -= G5_JAW_ROAR_SNAP_DOWN_STEP;
        if (--actor->jaw_work.routine_2 == -1) {
            actor->jaw_work.routine_2 = 2;
            actor->jaw_work.jaw_sub_state = 5;
        }
        break;
    case G5_JAW_ROAR_SNAP_UP:
        {
            BirkinG5JawState *p = &actor->jaw_work;
            F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlB)->morph_frame += G5_JAW_ROAR_SNAP_UP_STEP;
            if ((p->routine_2 = actor->jaw_work.routine_2 - 1) == -1) {
                actor->jaw_work.jaw_sub_state = 4;
                actor->jaw_work.routine_2 = 0;
                if ((p->jaw_phase = actor->jaw_work.jaw_phase - 1) == -1) {
                    actor->jaw_work.jaw_sub_state = 0;
                }
            }
        }
        break;
    case G5_JAW_ROAR_CURVE_INIT:
        actor->jaw_work.jaw_flags = 0;
        actor->jaw_work.jaw_sub_state = 7;
    case G5_JAW_ROAR_CURVE_PLAY:
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlB)->morph_frame = G5_JAW_ROAR_CURVE_BASE - k_birkin_g5_jaw_roar_curve[actor->jaw_work.jaw_flags] * G5_JAW_ROAR_CURVE_SCALE;
        if (++actor->jaw_work.jaw_flags == G5_JAW_ROAR_CURVE_LEN) {
            actor->jaw_work.jaw_sub_state = 6;
        }
        break;
    }
}

void birkin_g5_jaw_devour_chew(BirkinG5JawWorkC *actor, BirkinG5JawPartC *jaw_part) {


    SVec sv;
    u8 *p234;

    switch (actor->jaw_sub_state) {
    case G5_JAW_CHEW_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_timer = 0;
        actor->jaw_target_frame = 0;
        actor->jaw_phase = 0;
        pad_rumble_add_small(G5_RUMBLE_CHEW_SM_DUR, 0);
        pad_rumble_add_large(G5_RUMBLE_CHEW_LG_DUR, G5_RUMBLE_POWER_MAX, G5_RUMBLE_CHEW_LG_DLY);
    case G5_JAW_CHEW_OPEN:
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlC)->morph_weight != 0) {
            F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlC)->morph_weight >>= 1;
            actor->jaw_timer = G5_JAW_CHEW_OPEN_SPD;
        }
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlC)->morph_frame -= actor->jaw_timer;
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlC)->morph_frame < -G5_JAW_WIDE_OPEN_MIN) {
            actor->jaw_sub_state = 2;
        }
        actor->jaw_timer += G5_JAW_WINDUP_ACCEL;
        break;
    case G5_JAW_CHEW_CHOMP:
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlC)->morph_frame += actor->jaw_timer;
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlC)->morph_frame >= G5_JAW_CHEW_CHOMP_MAX) {
            actor->jaw_sub_state = 3;
            actor->jaw_phase = (actor_rand_u8() & BIT_MASK_6) + G5_JAW_CHEW_PHASE_BASE;
            actor->jaw_timer = 0;
            actor->jaw_target_frame = (actor_rand_u8() & BYTE_MASK) + ((actor_rand_u8() & BYTE_MASK) << 1) + ((actor_rand_u8() & BYTE_MASK) << 2) + ((actor_rand_u8() & BYTE_MASK) << 3) + ((actor_rand_u8() & BYTE_MASK) << 4);
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 6 : G5_SFX_BITE_CRUNCH, actor);
            p234 = F5_PTR_GET(actor->parts_ptr, u8);
            sv.x = 0;
            sv.y = G5_ESP_OFS_JITTER_256 - ((actor_rand_u8() & BYTE_MASK) << 1);
            sv.z = G5_ESP_OFS_JITTER_256 - ((actor_rand_u8() & BYTE_MASK) << 1);
            p234 += G5_PARTS_JAW_WORLD_OFF;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 2) + G5_ESP_BLOOD_HEAVY_BASE, actor->rot_y, p234, &sv);
            sv.x = 0;
            sv.y = G5_ESP_OFS_JITTER_256 - ((actor_rand_u8() & BYTE_MASK) << 1);
            sv.z = G5_ESP_OFS_JITTER_256 - ((actor_rand_u8() & BYTE_MASK) << 1);
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 2) + G5_ESP_BLOOD_HEAVY_BASE) | G5_ESP_BLOOD_ALT_BIT, actor->rot_y, p234, &sv);
            pad_rumble_add_small((actor_rand_u8() & 3) + 2, actor_rand_u8() & 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 3, G5_RUMBLE_POWER_MAX, actor_rand_u8() & 3);
        }
        break;
    case G5_JAW_CHEW_REOPEN:
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlC)->morph_frame -= actor->jaw_timer;
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlC)->morph_frame < actor->jaw_target_frame) {
            actor->jaw_sub_state = 2;
            actor->jaw_timer = ((actor_rand_u8() & BYTE_MASK) << 2) + G5_JAW_CHEW_REOPEN_SPD;
        }
        actor->jaw_timer += (s8)actor->jaw_phase;
        break;
    }
}

void birkin_g5_jaw_death_thrash(BirkinG5JawWorkD *actor, BirkinG5JawPartD *jaw_part) {


    BirkinG5DeathPathSvec sv;
    s32 s4;
    u32 r1;
    u32 r2;
    u8 *p;

    switch (actor->jaw_sub_state) {
    case G5_JAW_DEATH_INIT:
        actor->jaw_sub_state = 1;
        actor->jaw_timer = 0;
        actor->jaw_target_frame = 0;
        actor->jaw_phase = 0;
    case G5_JAW_DEATH_WIDE_OPEN:
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_weight != 0) {
            F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_weight >>= 1;
        }
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_frame -= actor->jaw_timer;
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_frame < -G5_JAW_WIDE_OPEN_MIN) {
            actor->jaw_sub_state = 2;
        }
        actor->jaw_timer += G5_JAW_WINDUP_ACCEL;
        break;
    case G5_JAW_DEATH_THRASH:
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_frame += G5_JAW_WINDUP_ACCEL + ((s32)((actor_rand_u8() & BYTE_MASK) << 2) * (1 - ((actor->jaw_target_frame & 1) << 1)));
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_frame > G5_JAW_THRASH_MAX) {
            F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_frame = G5_JAW_THRASH_MAX;
        }
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_frame < -G5_JAW_THRASH_MIN) {
            F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_frame = -G5_JAW_THRASH_MIN;
        }
        if (++actor->jaw_target_frame > G5_JAW_THRASH_FRAMES) {
            actor->jaw_sub_state = 3;
        }
        s4 = G5_ESP_BLOOD_HEAVY_BASE;
        if (actor->jaw_target_frame > G5_JAW_THRASH_MID_FRAMES) {
            s4 = G5_ESP_BLOOD_MED_BASE;
        }
        if (actor->jaw_target_frame > G5_JAW_THRASH_LATE_FRAMES) {
            s4 = G5_ESP_BLOOD_SMALL_BASE;
        }
        if (actor->jaw_target_frame & 1) {
            p = F5_PTR_GET(actor->parts_ptr, u8);
            sv.vx = G5_ESP_OFS_JITTER_128 - (actor_rand_u8() & BYTE_MASK);
            sv.vy = G5_ESP_OFS_JITTER_128 - (actor_rand_u8() & BYTE_MASK);
            sv.vz = G5_ESP_OFS_JITTER_128 - (actor_rand_u8() & BYTE_MASK);
            r1 = actor_rand_u8();
            r2 = actor_rand_u8();
            esp_spawn_basic((((r1 & 1) + (r2 & G5_ESP_THRASH_TYPE_BIT)) << 16) | (s4 + ((actor_rand_u8() & BYTE_MASK) << 2)), actor->rot_y, p + G5_PARTS_JAW_WORLD_OFF, &sv);
        }
        break;
    case G5_JAW_DEATH_LOCK_OPEN:
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_frame += G5_JAW_RETRACT_STEP;
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_frame > G5_JAW_LOCK_OPEN_MAX) {
            actor->jaw_sub_state = 4;
        }
        break;
    case G5_JAW_DEATH_SLACK:
        F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_frame -= G5_ANIM_STEP_SLOW;
        if (F5_PTR_GET(jaw_part->morph_ctrl, BirkinG5JawMorphCtrlD)->morph_frame < 0) {
            actor->jaw_sub_state = 5;
        }
        break;
    case G5_JAW_DEATH_DONE:
        break;
    }
}

void birkin_g5_command_all_tentacles(s32 cmd_word) {

    BirkinG5GameStateTentacle *g = (BirkinG5GameStateTentacle *)g_game_state;
    s32 swapped_cmd;

    swapped_cmd = camutil_bswap32(cmd_word);
    F5_PTR_GET(g->tentacle_0, s32)[1] = swapped_cmd;
    F5_PTR_GET(g->tentacle_1, s32)[1] = swapped_cmd;
    F5_PTR_GET(g->tentacle_2, s32)[1] = swapped_cmd;
    F5_PTR_GET(g->tentacle_3, s32)[1] = swapped_cmd;
}

void birkin_g5_command_tentacle(s32 tentacle_idx, s32 cmd_word) {
    BirkinG5TentacleWork *p = F5_PTR_GET(((BirkinG5GameStateEnemyList *)g_game_state)->enemy_work_ptrs[tentacle_idx + 3], BirkinG5TentacleWork);
    p->routine_word = camutil_bswap32(cmd_word);
}

void birkin_g5_update_rumble(void *actor) {
    BirkinG5StateWork *w = (BirkinG5StateWork *)actor;

    w->rumble_low_flg &= G5_RUMBLE_FLG_CLEAR;
    w->rumble_high_flg &= G5_RUMBLE_FLG_CLEAR;
    if (w->rumble_timer != 0) {
        w->rumble_timer -= 1;
        w->rumble_low_flg |= 1;
        pad_rumble_add_large(3, G5_RUMBLE_POWER_LOW, 0);
        pad_rumble_add_ramp(G5_RUMBLE_RAMP_LOW_DUR, G5_RUMBLE_POWER_LOW, 0, 3);
    }
    if (w->speed_x >= G5_RUMBLE_SPD_HIGH) {
        w->rumble_high_flg |= 1;
        pad_rumble_add_large(3, G5_RUMBLE_POWER_HIGH, 0);
        pad_rumble_add_ramp(G5_RUMBLE_RAMP_HIGH_DUR, G5_RUMBLE_POWER_HIGH, 0, 3);
    }
    if (w->speed_x >= G5_RUMBLE_SPD_LOW) {
        w->rumble_low_flg |= 1;
        pad_rumble_add_large(3, G5_RUMBLE_POWER_LOW, 0);
        pad_rumble_add_ramp(G5_RUMBLE_RAMP_LOW_DUR, G5_RUMBLE_POWER_LOW, 0, 3);
    }
    if (w->rumble_low_flg == 0) {
        ((BirkinG5GameStateRumble *)g_game_state)->game_status_flg &= ~8;
    } else {
        ((BirkinG5GameStateRumble *)g_game_state)->game_status_flg |= 8;
    }
    if (w->rumble_high_flg == 0) {
        ((BirkinG5GameStateRumble *)g_game_state)->game_status_flg &= ~4;
    } else {
        ((BirkinG5GameStateRumble *)g_game_state)->game_status_flg |= 4;
    }
}

void birkin_g5_set_eye_target(u8 eye_idx, s32 target_u, s32 target_v) {
    BirkinG5EyeState *eye_state;

    eye_state = &((BirkinG5EyeState *)g_birkin_g5_eye_uv_states)[eye_idx];
    eye_state->eye_b2 = target_u;
    eye_state->eye_b3 = target_v;
}

static inline s32 my_abs(s32 x) {
    return x < 0 ? -x : x;
}

void birkin_g5_update_eye_uv(BirkinG5EyeWork *actor, u8 eye_idx) {

    BirkinG5EyeState *p = &((BirkinG5EyeState *)g_birkin_g5_eye_uv_states)[eye_idx];
    s16 old08 = p->actor_id;
    s16 old0A = p->eye_target_v;
    BirkinG5EyePart *part = &F5_PTR_GET(actor->parts, BirkinG5EyePart)[p->eye_state_flg];
    s16 dx;
    s16 dy;

    if (p->be_flg > p->eye_b2) {
        p->actor_id = -1;
    }
    if (p->be_flg < p->eye_b2) {
        p->actor_id = 1;
    }
    if (p->eye_b1 > p->eye_b3) {
        p->eye_target_v = -1;
    }
    if (p->eye_b1 < p->eye_b3) {
        p->eye_target_v = 1;
    }
    if (-p->actor_id == old08) {
        p->routine_0 = (p->routine_0 * 2) / 3;
    }
    if (-p->eye_target_v == old0A) {
        p->routine_2 = (p->routine_2 * 2) / 3;
    }
    if (p->be_flg == p->eye_b2) {
        if (my_abs(p->routine_0) < 3) {
            p->be_flg = p->eye_b2;
            p->actor_id = 0;
            p->routine_0 = 0;
        }
    }
    if (p->eye_b1 == p->eye_b3) {
        if (my_abs(p->routine_2) < 3) {
            p->eye_b1 = p->eye_b3;
            p->eye_target_v = 0;
            p->routine_2 = 0;
        }
    }
    { u8 t = p->be_flg; old08 = (s8)t; old0A = p->eye_b1; p->routine_0 += p->actor_id; p->routine_2 += p->eye_target_v; p->be_flg = t + p->routine_0; }
    p->eye_b1 += p->routine_2;
    if (p->be_flg > p->eye_vel_u) {
        p->be_flg = p->eye_vel_u;
    }
    if (p->be_flg < p->eye_vel_v) {
        p->be_flg = p->eye_vel_v;
    }
    if (p->eye_b1 > p->eye_timer_a) {
        p->eye_b1 = p->eye_timer_a;
    }
    if (p->eye_b1 < p->morph_weight) {
        p->eye_b1 = p->morph_weight;
    }
    dx = p->be_flg - old08;
    dy = p->eye_b1 - old0A;
    actor_scroll_part_tex_uv(part, dy, dx, g_em_eyeball_tex_slot);
}

void birkin_g5_spawn_dying_blood(BirkinG5DyingBloodWork *actor) {


    BirkinG5DyingBloodSvec sv;
    BirkinG5DyingBloodPart *p;

    if (!(actor->blood_fx_timer & 4)) {
        return;
    }
    if (!(actor->blood_fx_timer & 2)) {
        return;
    }
    sv.vx = G5_ESP_OFS_JITTER_128 - (actor_rand_u8() & BYTE_MASK);
    sv.vy = G5_ESP_OFS_JITTER_128 - (actor_rand_u8() & BYTE_MASK);
    sv.vz = G5_ESP_OFS_JITTER_128 - (actor_rand_u8() & BYTE_MASK);
    if ((actor->move_cnt & 7) == 0) {
        p = F5_PTR_GET(actor->parts_ptr, BirkinG5DyingBloodPart);
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE),
                      actor->rot_y, p[0].world_mtx, &sv);
        p = F5_PTR_GET(actor->parts_ptr, BirkinG5DyingBloodPart);
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE),
                      actor->rot_y, p[4].world_mtx, &sv);
        p = F5_PTR_GET(actor->parts_ptr, BirkinG5DyingBloodPart);
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE),
                      actor->rot_y, p[5].world_mtx, &sv);
    }
    if ((actor->move_cnt & 7) == 4) {
        p = F5_PTR_GET(actor->parts_ptr, BirkinG5DyingBloodPart);
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE),
                      actor->rot_y, p[6].world_mtx, &sv);
        p = F5_PTR_GET(actor->parts_ptr, BirkinG5DyingBloodPart);
        sv.vx += G5_FX_DYING_HEAD_OFS_X;
        sv.vy += G5_FX_DYING_HEAD_OFS_Y;
        esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G5_ESP_BLOOD_HEAVY_BASE),
                      actor->rot_y, p[1].world_mtx, &sv);
    }
}
