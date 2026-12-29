/* enemies/em_birkin_g3.c (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* System, player, actor, form, and part flags */
#define G3_SYS_FLAG_PAUSE           0x20000000
#define G3_DIFFICULTY_EASY_BIT      0x20
#define G3_PL_FLAG_GRAB_KILL_LOCK   0x04000100
#define G3_BE_FLAG_NO_HIT_COLLIDE   0x4A
#define G3_BE_FLAG_HIDDEN           0x400
#define G3_BE_FLAG_AIRBORNE_MASK    0x40C
#define G3_BE_FLAG_SCALE_ACTIVE     0x800
#define G3_BE_FLAG_BOSS_COL         0x1C000000
#define G3_PART_FLAG_GIB_ACTIVE     0x80
#define G3_PART_FLAG_SCALE_OVERRIDE 0x400
#define G3_PART_FLAG_INIT           0x8000
#define G3_FORM_FLAG_PERCHED        0x4400
#define G3_FORM_FLAG_PERCHED_CLR    0xBBFF
#define G3_RENDER_FLAG_LOCK_CLR     0xFE
#define G3_INVULN_LOCK_BIT          0x80

/* Boss stats, collision, and skeleton part indices */
#define G3_HP_EASY                  0x2EE
#define G3_HP_NORMAL                0x384
#define G3_LOW_HP_THRESH_EASY       0x177
#define G3_LOW_HP_THRESH_NORMAL     0x1C2
#define G3_PHASE2_HP_EASY           0x1F4
#define G3_PHASE2_HP_NORMAL         0x258
#define G3_FLINCH_METER_MAX         0x28
#define G3_PL_DANGER_HP             0x14
#define G3_DMG_LIGHT                0xA
#define G3_DMG_HEAVY                0x14
#define G3_BG_COL_RADIUS            0x400
#define G3_SHADOW_SIZE_PACKED       0x06400640
#define G3_COL_HEIGHT               0x7D0
#define G3_COL_BOX_SIZE             0x44C
#define G3_COL_HALF_EXTENT          0x4B0
#define G3_HIT_RADIUS_BONUS         0x384
#define G3_HEAD_IK_LIM_A            0x40
#define G3_HEAD_IK_LIM_B            0x10
#define G3_HEAD_IK_LIM_C            0x100
#define G3_HEAD_IK_LIM_D            0x20
#define G3_PART_ARM_L               0xA
#define G3_PART_EYE                 0xB
#define G3_PART_EYE_U               0xBU
#define G3_PART_CLAW_R_START        0xE
#define G3_PART_CLAW_R_MID          0xF
#define G3_PART_CLAW_R_END          0x10
#define G3_PART_CLAW_R_LIMIT        0x11
#define G3_PART_ARM_R               0x11
#define G3_PART_TORSO_L             0x12
#define G3_PART_TORSO_R             0x13
#define G3_PART_CLAW_L_START        0x14
#define G3_PART_CLAW_L_MID          0x15
#define G3_PART_CLAW_L_END          0x16
#define G3_PART_CLAW_L_LIMIT        0x17
#define G3_PART_CLAW_L_LIMIT_U      0x17U
#define G3_PART_COUNT               0x1D
#define G3_EXTRA_WORK_WORDS         12
#define G3_PL_HEAD_EXTRA_PART_START 15
#define G3_PL_HEAD_EXTRA_PART_END_U 19U

/* Packed routine state words and step values */
#define G3_RTN_LEAP_ATTACK          0x01070000
#define G3_RTN_STAGGER_FLINCH       0x01080000
#define G3_RTN_ENRAGE_ROAR          0x01090000
#define G3_RTN_EVENT_PERCH          0x04000000
#define G3_PL_RTN_SPECIAL_HIT       0x05000000
#define G3_PL_RTN_GRAB_DEATH        0x06000000
#define G3_STEP_PACK_1              0x100
#define G3_STEP_PACK_2              0x200
#define G3_STEP_PACK_3              0x300

/* Animation commands, speeds, and event flags */
#define G3_ANIM_FLAGS_BLEND         0xF00
#define G3_ANIM_CMD_COMBO_PAUSE     0x3F00
#define G3_ANIM_CMD_GRAB_IDLE       0xFF00
#define G3_ANIM_WALK_PERCH          0x01000F00
#define G3_ANIM_DEATH_WALK          0x02000F00
#define G3_ANIM_STAGGER             0x04000F00
#define G3_ANIM_MUTATE_TRANSFORM    0x05000F00
#define G3_ANIM_ROAR                0x06000F00
#define G3_ANIM_SLASH_RIGHT         0x07000F00
#define G3_ANIM_SLASH_R_RECOVER     0x072E0F00
#define G3_ANIM_SLASH_L_RECOVER     0x08260F00
#define G3_ANIM_COMBO_LUNGE         0x09000F00
#define G3_ANIM_MUTATE_WALK_IN      0x0A000F00
#define G3_ANIM_GRAB_REACH          0x0B000F00
#define G3_ANIM_ATTACK_MISS         0x0C000F00
#define G3_ANIM_LEAP_TAKEOFF        0x0D000F00
#define G3_ANIM_EVT_DROP_LAND       0x0E000000
#define G3_ANIM_DROP_SLAM_LAND      0x0E000300
#define G3_ANIM_DEATH_LEDGE_LAND    0x0F000100
#define G3_ANIM_EVT_PERCH_POSE      0x10130F00
#define G3_ANIM_DEATH_EDGE_ALIGN    0x11000F00
#define G3_ANIM_DEATH_THRASH        0x12000F00
#define G3_ANIM_DEATH_LEAP_START    0x13000F00
#define G3_ANIM_DEATH_JUMP_OFF      0x14000300
#define G3_ANIM_SPEED_IDLE_HOLD     0xF
#define G3_ANIM_SPEED_SLOW          0x40
#define G3_ANIM_SPEED_NORMAL        0x100
#define G3_ANIM_SPEED_FAST          0x200
#define G3_ANIM_SPEED_SLAM          0x400
#define G3_ANIM_SPEED_LEDGE         0x800
#define G3_ANIM_EVT_ACTION          0x10000
#define G3_ANIM_EVT_CHAIN           0x20000
#define G3_ANIM_EVT_SURGE           0x40000
#define G3_ANIM_EVT_COMBO_HIT       0x70000
#define G3_ANIM_EVT_LUNGE_MISS      0x80000
#define G3_ANIM_EVT_GRAB_BLOOD      0x100000
#define G3_ANIM_EVT_GRAB_CLAW_FX    0x200000
#define G3_ANIM_EVT_GRAB_TINT       0x400000
#define G3_ANIM_EVT_WALL_SPARK      0x01000000
#define G3_ANIM_EVT_SLAM_SHAKE      0x08000000

/* Mutation morph, scale, and chest breathing parameters */
#define G3_MUT_SCALE_INIT           0xD98
#define G3_MUT_PULSE_FRAMES         0x1F
#define G3_MUT_FINISH_WAIT_FRAMES   0x1E
#define G3_MUT_SCALE_JITTER         0x1E
#define G3_MUT_SCALE_SURGE_STEP     0x1F4
#define G3_MUT_SCALE_SURGE_THRESH   0x1180
#define G3_MUT_SCALE_SURGE_PEAK     0x11FF
#define G3_MORPH_WEIGHT_MAX         0xFFF
#define G3_MORPH_PULSE_ARM          0xF00
#define G3_MORPH_PULSE_ARM_L        0xE00
#define G3_MORPH_PULSE_TORSO        0xD00
#define G3_MUT_MORPH_STEP_ARM_L     0x100
#define G3_MUT_MORPH_STEP_ARM_R     0x180
#define G3_MUT_MORPH_STEP_ARMS      0x200
#define G3_MUT_MORPH_STEP_HEAD      0x400
#define G3_CHEST_INFLATE_STEP       0x200
#define G3_CHEST_DEFLATE_STEP       0x800
#define G3_CHEST_PHASE_MAX_U        0x2800U
#define G3_CHEST_PHASE_OVER         0x2801

/* Combat, navigation, leap, death, and event parameters */
#define G3_TAUNT_FRAMES_U           0x3CU
#define G3_COOLDOWN_SHORT           0x1E
#define G3_COOLDOWN_SHORT_U         0x1EU
#define G3_COOLDOWN_LONG            0x3C
#define G3_SLASH_CD_BASE            0xA
#define G3_COMBO_PAUSE_FRAMES       31
#define G3_PIVOT_MAX_FRAMES         32
#define G3_UNSTUCK_TIMER_U          0x2DU
#define G3_STUCK_THRESH_U           0x15U
#define G3_STUCK_MOVE_DELTA         12
#define G3_TURN_RATE_UNSTUCK        0x10
#define G3_TURN_RATE_WALK           0x18
#define G3_TURN_RATE_FAR            0x20
#define G3_TURN_RATE_PIVOT          0x40
#define G3_TURN_RATE_LEAP           0x80
#define G3_ATTACK_FACE_CONE         0x300
#define G3_SLASH_CHAIN_CONE         0x440
#define G3_DIST_ATTACK_MID          3000
#define G3_DIST_GRAB_RANGE          3500
#define G3_DIST_SLASH_R_RANGE       4000
#define G3_DIST_TURN_CHECK_U        0x1194U
#define G3_DIST_FAR_TURN_U          0x1389U
#define G3_CLAW_HIT_MAX_DY          3300
#define G3_RAND_MASK_LEAP_START     0x1A0
#define G3_RAND_MASK_SLASH_CHAIN    0x5A0
#define G3_RAND_MASK_TURN           0x1558
#define G3_RAND_MASK_GRAB_FX_B      0x17E4
#define G3_RAND_MASK_LEAP_CD_EXT    0x57EA
#define G3_RAND_MASK_GRAB_FX_A      0x5FFA
#define G3_RAND_MASK_DEATH_BLOOD    0x8000
#define G3_WALL_SPARK_RAD           0x64
#define G3_ARENA_SPARK_X_BIAS       0xE73
#define G3_ARENA_SPARK_X_SPAN_U     0x4A9BU
#define G3_ARENA_SPARK_Z_MIN        (-0x55EF)
#define G3_ARENA_SPARK_Z_MAX        (-0x2AF8)
#define G3_PERCH_POS_X              0x1388
#define G3_PERCH_POS_Y              (-0x1770)
#define G3_PERCH_POS_Z              (-0x40D8)
#define G3_LEAP_ASC_FRAMES          17
#define G3_LEAP_ASC_VEL_Y           (-0x54A)
#define G3_LEAP_GRAVITY             0x50
#define G3_DROP_SLAM_FRAMES         22
#define G3_DROP_SLAM_VEL_Y          0x354
#define G3_LAND_SNAP_Y_TOL          0xC8
#define G3_FLOOR_HEIGHT             1800
#define G3_LEAP_ZONE_STRIDE         0xB
#define G3_SHAKE_BIT_LIGHT          0x1C
#define G3_SHAKE_BIT_HEAVY          0x1D
#define G3_DEATH_TURN_TIMER         0x2D
#define G3_YAW_QUADRANT_MASK        0x3FF
#define G3_DEATH_LEAP_VEL_Z         0xDC
#define G3_DEATH_LEAP_VEL_Y         (-0x3E8)
#define G3_DEATH_GRAVITY            0xA0
#define G3_DEATH_LEDGE_Y_ALT        (-0x5DC)
#define G3_DEATH_LEDGE_Y_MAIN       (-0x640)
#define G3_DEATH_JUMP_VEL_Y         (-0x384)
#define G3_DEATH_ABYSS_SPEED        0xB4
#define G3_DEATH_ABYSS_END_Y        (-0x32C8)
#define G3_DEATH_BLOOD_MIN_Y        (-0x270F)
#define G3_DEATH_STEP_END           0xC
#define G3_DEATH_STEP_END_U         0xCU
#define G3_EVT_DROP_VEL_Y           0x2EE
#define G3_EVT_DROP_SFX_Y_OFS       0x3B6
#define G3_EVT_DROP_SHAKE_DUR       0xA
#define G3_EVT_LEAP_END_Y           (-0x2328)
#define G3_EYE_HOLD_STEP            0x1E

/* Hit FX, blood spray, SFX, and rumble constants */
#define G3_HIT_FX_OFS_FRONT         0x12C
#define G3_HIT_FX_OFS_BACK          (-0x64)
#define G3_ROCKET_BURST_DMG_FRAMES  0xF
#define G3_ROCKET_BURST_DIE_FRAMES  0x2D
#define G3_BLOOD_STEP_X             100
#define G3_BLOOD_STEP_Y_BASE        200
#define G3_BLOOD_SPREAD_Y           500
#define G3_BLOOD_ESP_BASE           0x65C
#define G3_BLOOD_ESP_DEC_A          0x24
#define G3_BLOOD_ESP_DEC_B          0x1E
#define G3_BLOOD_ESP_FLAG_ALT       0x10000
#define G3_BLOOD_ESP_BIG_A          0x217D0
#define G3_BLOOD_ESP_BIG_B          0x20C18
#define G3_BLOOD_SPRAY_MAX_IDX      0x11
#define G3_TINT_RGB_BLOODY          0xF0F3F
#define G3_PL_GIB_PARAM             0x40
#define G3_PL_GIB_TINT              0x101020
#define G3_PL_KB_INIT_VEL           600
#define G3_PL_KB_DECEL              90
#define G3_SFX_ROAR_A               0xA
#define G3_SFX_ROAR_B               0xB
#define G3_SFX_EDGE_GROAN           0xC
#define G3_SFX_HEAVY_HIT            0xD
#define G3_SFX_ABYSS_FALL           0xE
#define G3_SFX_PL_HIT_BASE          0x04000001
#define G3_RUMBLE_LEAP_POWER        0x64
#define G3_RUMBLE_SLAM_POWER        0x8C
#define G3_RUMBLE_HIT_POWER         0xFA
#define G3_RUMBLE_KILL_L1_DUR       0x14
#define G3_RUMBLE_KILL_R1_DUR       0x23
#define G3_RUMBLE_KILL_R1_END       0x3C
#define G3_RUMBLE_KILL_R1_DELAY     0x18
#define G3_RUMBLE_KILL_S1_DELAY     0x1E
#define G3_RUMBLE_KILL_S2_DELAY     0x28
#define G3_RUMBLE_KILL_S3_DELAY     0x3C
#define G3_RUMBLE_KILL_L2_POWER     0x50
#define G3_RUMBLE_KILL_L2_DELAY     0x44
#define G3_RUMBLE_KILL_S4_DELAY     0x4B
#define G3_RUMBLE_KILL_S5_DELAY     0x50
#define G3_RUMBLE_KILL_S6_DELAY     0x64
#define G3_RUMBLE_KILL_S7_DELAY     0x6A
#define G3_RUMBLE_KILL_L3_DELAY     0x6E
#define G3_RUMBLE_KILL_R2_DUR       0x3C
#define G3_RUMBLE_KILL_R2_DELAY     0x76

typedef enum BirkinG3SpawnForm {
    BIRKIN_G3_SPAWN_COMBAT      = 1,
    BIRKIN_G3_SPAWN_EVENT_PERCH = 0x6002
} BirkinG3SpawnForm;

typedef enum BirkinG3MutateStep {
    BIRKIN_G3_MUT_WAIT_CUE     = 0,
    BIRKIN_G3_MUT_START        = 1,
    BIRKIN_G3_MUT_PULSE_ARMS   = 2,
    BIRKIN_G3_MUT_SWELL_ARMS   = 3,
    BIRKIN_G3_MUT_MORPH_ARM_R  = 4,
    BIRKIN_G3_MUT_MORPH_ARM_L  = 5,
    BIRKIN_G3_MUT_MORPH_TORSO  = 6,
    BIRKIN_G3_MUT_EXPAND_HEAD  = 7,
    BIRKIN_G3_MUT_HOLD_GROWTH  = 8,
    BIRKIN_G3_MUT_SCALE_SURGE  = 9,
    BIRKIN_G3_MUT_SCALE_SETTLE = 10,
    BIRKIN_G3_MUT_GROW_CLAWS   = 11,
    BIRKIN_G3_MUT_FINISH_WAIT  = 12
} BirkinG3MutateStep;

typedef enum BirkinG3WalkStep {
    BIRKIN_G3_WALK_INIT         = 0,
    BIRKIN_G3_WALK_PURSUE       = 1,
    BIRKIN_G3_WALK_UNSTUCK_INIT = 2,
    BIRKIN_G3_WALK_UNSTUCK_TURN = 3
} BirkinG3WalkStep;

typedef enum BirkinG3LungeStep {
    BIRKIN_G3_LUNGE_INIT         = 0,
    BIRKIN_G3_LUNGE_CHARGE       = 1,
    BIRKIN_G3_LUNGE_MISS_RECOVER = 2
} BirkinG3LungeStep;

typedef enum BirkinG3ComboRecStep {
    BIRKIN_G3_COMBO_REC_INIT  = 0,
    BIRKIN_G3_COMBO_REC_ROAR  = 1,
    BIRKIN_G3_COMBO_REC_PAUSE = 2
} BirkinG3ComboRecStep;

typedef enum BirkinG3GrabTryStep {
    BIRKIN_G3_GRAB_TRY_INIT       = 0,
    BIRKIN_G3_GRAB_TRY_WINDUP     = 1,
    BIRKIN_G3_GRAB_TRY_REACH_INIT = 2,
    BIRKIN_G3_GRAB_TRY_REACH      = 3,
    BIRKIN_G3_GRAB_TRY_MISS_INIT  = 4,
    BIRKIN_G3_GRAB_TRY_MISS       = 5
} BirkinG3GrabTryStep;

typedef enum BirkinG3GrabRecStep {
    BIRKIN_G3_GRAB_REC_INIT = 0,
    BIRKIN_G3_GRAB_REC_ROAR = 1,
    BIRKIN_G3_GRAB_REC_IDLE = 2
} BirkinG3GrabRecStep;

typedef enum BirkinG3LeapAscStep {
    BIRKIN_G3_LEAP_ASC_INIT     = 0,
    BIRKIN_G3_LEAP_ASC_CROUCH   = 1,
    BIRKIN_G3_LEAP_ASC_AIRBORNE = 2
} BirkinG3LeapAscStep;

typedef enum BirkinG3DropSlamStep {
    BIRKIN_G3_DROP_SLAM_INIT    = 0,
    BIRKIN_G3_DROP_SLAM_LAUNCH  = 1,
    BIRKIN_G3_DROP_SLAM_FALLING = 2,
    BIRKIN_G3_DROP_SLAM_IMPACT  = 3
} BirkinG3DropSlamStep;

typedef enum BirkinG3StaggerStep {
    BIRKIN_G3_STAGGER_INIT    = 0,
    BIRKIN_G3_STAGGER_RECOIL  = 1,
    BIRKIN_G3_STAGGER_RECOVER = 2
} BirkinG3StaggerStep;

typedef enum BirkinG3BloodSprayStep {
    BIRKIN_G3_BLOOD_IDLE  = 0,
    BIRKIN_G3_BLOOD_START = 1,
    BIRKIN_G3_BLOOD_SPRAY = 2
} BirkinG3BloodSprayStep;

typedef enum BirkinG3DeathStep {
    BIRKIN_G3_DEATH_INIT         = 0,
    BIRKIN_G3_DEATH_STAGGER      = 1,
    BIRKIN_G3_DEATH_WALK_EDGE    = 2,
    BIRKIN_G3_DEATH_ALIGN_EDGE   = 3,
    BIRKIN_G3_DEATH_THRASH       = 4,
    BIRKIN_G3_DEATH_LEAP_START   = 5,
    BIRKIN_G3_DEATH_FALL_LEDGE   = 6,
    BIRKIN_G3_DEATH_LAND_LEDGE   = 7,
    BIRKIN_G3_DEATH_JUMP_OFF     = 8,
    BIRKIN_G3_DEATH_DESCENT_ANIM = 9,
    BIRKIN_G3_DEATH_DROP_ABYSS   = 10,
    BIRKIN_G3_DEATH_DONE         = 11
} BirkinG3DeathStep;

typedef enum BirkinG3EvtDropStep {
    BIRKIN_G3_EVT_DROP_INIT = 0,
    BIRKIN_G3_EVT_DROP_FALL = 1,
    BIRKIN_G3_EVT_DROP_LAND = 2,
    BIRKIN_G3_EVT_DROP_WAIT = 3
} BirkinG3EvtDropStep;

typedef enum BirkinG3EvtLeapStep {
    BIRKIN_G3_EVT_LEAP_INIT    = 0,
    BIRKIN_G3_EVT_LEAP_WAIT    = 1,
    BIRKIN_G3_EVT_LEAP_TAKEOFF = 2,
    BIRKIN_G3_EVT_LEAP_ASCEND  = 3
} BirkinG3EvtLeapStep;

typedef enum BirkinG3PlHitStep {
    BIRKIN_G3_PLHIT_INIT  = 0,
    BIRKIN_G3_PLHIT_SLIDE = 1
} BirkinG3PlHitStep;

typedef enum BirkinG3PlDeadStep {
    BIRKIN_G3_PLDEAD_INIT = 0,
    BIRKIN_G3_PLDEAD_PLAY = 1
} BirkinG3PlDeadStep;

typedef enum BirkinG3EyeTrackStep {
    BIRKIN_G3_EYE_TRACK_INIT  = 0,
    BIRKIN_G3_EYE_TRACK_RIGHT = 1,
    BIRKIN_G3_EYE_TRACK_LEFT  = 2,
    BIRKIN_G3_EYE_TRACK_HOLD  = 3
} BirkinG3EyeTrackStep;

typedef enum BirkinG3EyeBlinkStep {
    BIRKIN_G3_EYE_BLINK_INIT  = 0,
    BIRKIN_G3_EYE_BLINK_CLOSE = 1,
    BIRKIN_G3_EYE_BLINK_OPEN  = 2
} BirkinG3EyeBlinkStep;

typedef enum BirkinG3ChestMorphStep {
    BIRKIN_G3_CHEST_INIT    = 0,
    BIRKIN_G3_CHEST_INFLATE = 1,
    BIRKIN_G3_CHEST_DEFLATE = 2
} BirkinG3ChestMorphStep;

typedef struct {
    u8 pad0[0x19A60];
    s32 sys_flags_b;
} BirkinG3MainGameState;
typedef struct {
    s8 combo_flag;
    u8 fx_burst_timer;
    union {
        u16 u;
        s16 s;
    } turn_val;
    u8 cooldowns[2];
    u8 saved_sub;
    u8 saved_phase;
    u8 saved_step;
    u8 fall_phase;
    u8 pad_0A;
    u8 grab_cooldown;
    s8 turn_trigger_flag;
    u8 stuck_timer;
    s16 flinch_meter;
    u8 eye_mode;
    u8 eye_step;
    u8 eye_timer;
    u8 leap_cooldown;
    u8 chest_state;
    u8 chest_paused;
    u16 chest_phase;
    s8 grapple_flag_a;
    s8 grapple_flag_b;
    u8 shake_timer;
    u8 shake_bit;
    u8 hit_fx_type;
    u8 pad_1D;
    u16 saved_vel_x;
    u16 saved_vel_y;
    u16 saved_vel_z;
    s8 shotgun_blood_flag;
} BirkinG3SubState;
typedef struct {
    s16 weight;
    s16 pad;
} BirkinG3MorphSlot;
typedef struct {
    u8 pad_00[0xC];
    BirkinG3MorphSlot slots[4];
} BirkinG3MorphData;
typedef struct BirkinG3BodyPart BirkinG3BodyPart;
typedef struct {
    u8 pad0[0x4];
    u8 state;
    u8 pad5[0x23];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    s16 prev_x;
    s16 prev_y;
    s16 prev_z;
    u8 pad3A[0x2C];
    s16 yaw;
    u8 pad68[0x13C];
    s32 anim_bank_a;
    u8 pad1A8[0x4];
    s32 bg_hit_flags;
    u8 pad1B0[0x68];
    s32 anim_bank_b;
    u8 pad21C[0x18];
    F5_PTR_CELL(BirkinG3BodyPart) parts;
    u8 pad238[0x37];
    u8 damage_cnt;
    u8 pad270[0x44];
    BirkinG3SubState sub;
} BirkinG3MainWork;
typedef struct {
    u32 flags;
    u8 pad04[0x12C];
    s16 ik_ofs_x;
    s16 ik_ofs_y;
    s16 ik_limit_a;
    s16 ik_limit_b;
    s16 ik_limit_c;
    s16 ik_limit_d;
    u8 pad13C[0x178 - 0x13C];
} BirkinG3InitPart;
typedef struct {
    u8 pad00[0xE];
    s16 flinch_meter;
} BirkinG3InitExtraSub;
typedef union {
    s32 w[12];
    BirkinG3InitExtraSub s;
} BirkinG3InitExtra;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x20];
    u8 pos_x[0x104];
    s16 col_half_x;
    s16 col_half_z;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    s16 col_size_x;
    s16 col_size_z;
    s16 col_size_y;
    u8 pad13C[0x6E];
    u16 form_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_state;
    u8 pad1EC[6];
    s16 life;
    u8 pad1F4[0x14];
    u8 shadow_work[0x2C];
    F5_PTR_CELL(BirkinG3InitPart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(void) target_actor;
    u8 pad254[8];
    s8 shadow_flags;
    s8 aim_part_idx;
    u8 pad25E[6];
    s16 col_param_a;
    u8 pad266[2];
    s16 col_param_b;
    u8 pad26A[2];
    s16 col_param_c;
    u8 pad26E[0x16];
    s32 hitbox_count;
    u8 pad288[2];
    s16 hit_radius_bonus;
    u8 pad28C[0x28];
    BirkinG3InitExtra extra;
} BirkinG3InitWork;
typedef struct {
    u8 pad00[0x18324];
    F5_PTR_CELL(void) pl_hit_cb;
    u8 pad18328[0xFC];
    F5_PTR_CELL(void) pl_dead_cb;
    u8 pad18428[0x19A3C - 0x18428];
    u32 player_flags;
} BirkinG3InitGameState;
typedef struct {
    u8 pad00[0x126];
    s16 scale_y;
    u8 pad128[0x50];
} BirkinG3MutatePart;
typedef struct {
    u8 pad00[6];
    union {
        s16 h;
        struct { u8 b0, b1; } b;
    } phase;
    u8 pad08[0x1E0];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    s16 timer_b;
    u8 pad1F8[0xE];
    u8 phase_a;
    s8 phase_b;
    u8 pad208[0xA];
    s16 scale_factor;
    F5_PTR_CELL(u32) anim_flags_ptr;
    u8 pad218[0x1C];
    F5_PTR_CELL(BirkinG3MutatePart) parts;
    u8 pad238[0x38];
    s16 cutscene_step;
    s16 cutscene_timer;
    u8 pad274[0x50];
    s8 blood_spray_state;
    s8 blood_spray_timer;
    u8 pad2C6[3];
    s8 morph_state;
} BirkinG3MutateWork;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    u8 pad1[0x1F2 - 0x2C];
    s16 life;
} BirkinG3WalkPlayer;
typedef struct {
    u8 combo_flag;
    u8 pad1[3];
    u8 cooldowns[2];
} BirkinG3RangeSub;
typedef struct {
    u8 pad0[5];
    s8 sub_state;
    u16 step_half;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x1BE];
    s16 life;
    u8 pad1F4[0x98];
    u32 dist_to_player;
    u8 pad290[0x24];
    BirkinG3RangeSub extra;
} BirkinG3RangeWork;
typedef struct {
    u8 combo_flag;
    s16 turn_val;
    u8 pad4[8];
    s8 stuck_timer;
    u8 padD[0xB];
    s8 grapple_flag_a;
    u8 grapple_flag_b;
} BirkinG3TurnSub;
struct BirkinG3BodyPart {
    s32 flags;
    u8 pad_04[0x34];
    u8 mtx[0x14];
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
    } pos_y;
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
    } pos_z;
    u8 pad_58[8];
    u32 tint_color;
    u8 pad_64[0xBC];
    F5_PTR_CELL(BirkinG3MorphData) morph_data;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad_12A[6];
    s32 gib_param;
    s32 gib_tint;
    u8 pad_138[0x40];
};
typedef union {
    u32 w;
    struct {
        u16 hi;
        u16 lo;
    } h;
} BirkinG3AnimFlags;
typedef struct {
    s32 flags;
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_u;
            s16 step_half;
        } h;
        struct {
            u8 routine;
            s8 sub_s;
            u8 step;
            u8 sub_step;
        } b;
        struct {
            u8 routine;
            u8 sub_u;
            u16 step_half_u;
        } hu;
    } state;
    u8 pad_08[0x20];
    s16 pos_x_hi;
    s16 pos_x_lo;
    s32 pos_y;
    s16 pos_z_hi;
    s16 pos_z_lo;
    u8 pad_34[0x32];
    u16 yaw;
    u8 pad_68[0x13A];
    u8 floor_no;
    u8 pad_1A3[7];
    union {
        s16 s;
        u16 u;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } form_flags;
    u8 pad_1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad_1E6[2];
    s32 anim_state;
    u8 pad_1EC[6];
    s16 life;
    u16 timer;
    u8 pad_1F6[0x10];
    s8 side_flag;
    s8 loop_cnt;
    u8 pad_208[0xA];
    s16 scale_factor;
    F5_PTR_CELL(BirkinG3AnimFlags) anim_flags_ptr;
    u8 pad_218[0x1C];
    F5_PTR_CELL(BirkinG3BodyPart) parts;
    u8 pad_238[0x24];
    u8 render_flags;
    u8 pad_25D;
    s16 floor_y;
    s16 target_x;
    s16 target_z;
    u8 pad_264[0xA];
    u8 hit_zone;
    u8 status_flags;
    s16 cutscene_step;
    s16 cutscene_timer;
    u8 pad_274[0x18];
    u32 dist_to_player;
    u8 pad_290[0x24];
    BirkinG3SubState sub;
} BirkinG3Work;
typedef struct {
    u8 pad_00[4];
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    u8 char_id;
    u8 pad_09[0x1F];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x32];
    u16 yaw;
    u8 pad_68[0x13C];
    s32 anim_bank_a;
    u8 pad_1A8[0x40];
    s32 anim_state;
    u8 pad_1EC[6];
    s16 life;
    s16 timer;
    u8 pad_1F6[0x1E];
    F5_PTR_CELL(BirkinG3AnimFlags) anim_flags_ptr;
    s32 anim_bank_b;
    u8 pad_21C[0x18];
    F5_PTR_CELL(BirkinG3BodyPart) parts;
    u8 pad_238[0x18];
    F5_PTR_CELL(BirkinG3Work) target_actor;
    u8 pad_254[8];
    u8 render_flags;
    u8 pad_25D[0x12];
    u8 status_flags;
} BirkinG3PlayerWork;

typedef struct {
    u8 pad_00[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x1BE];
    s16 hp;
} BirkinG3PlayerTarget;

typedef struct {
    u8 pad_00[0x1E9];
    u8 anim_frame;
} BirkinG3GrappleOwner;

typedef struct {
    u32 flags;
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_u;
            s16 step_half;
        } h;
        struct {
            u8 routine;
            s8 sub_s;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    s32 header_08;
    s32 header_0C;
    s32 header_10;
    u8 pad_14[0x14];
    s16 pos_x_hi;
    s16 pos_x_lo;
    s32 pos_y;
    s16 pos_z_hi;
    s16 pos_z_lo;
    u8 pad_34[0x32];
    u16 yaw;
    u8 pad_68[0x144];
    u32 col_flags;
    u8 pad_1B0[0x30];
    s16 vel_z;
    s16 vel_y;
    u8 pad_1E4[4];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            s8 blend;
            u8 flag;
        } b;
    } anim;
    u8 pad_1EC[8];
    s16 timer;
    u8 pad_1F6[0x10];
    s8 side_flag;
    union {
        u8 u;
        s8 s;
    } loop_cnt;
    u8 pad_208[0xC];
    F5_PTR_CELL(u32) anim_flags_ptr;
    u8 pad_218[0xC];
    u32 motion_ptr_a;
    u32 motion_ptr_b;
    u8 pad_22C[8];
    F5_PTR_CELL(BirkinG3BodyPart) parts;
    u8 pad_238[0x24];
    u8 render_flags;
    u8 pad_25D[0x11];
    u8 hit_zone;
    u8 status_flags;
    u8 pad_270[0x44];
    s8 combo_flag;
    u8 pad_2B5;
    union {
        u16 u;
        s16 s;
    } turn_val;
    s8 attack_cooldown;
    u8 pad_2B9[4];
    u8 fall_phase;
    u8 pad_2BE[6];
    s8 grapple_flag_a;
    s8 grapple_flag_b;
} BirkinG3Actor;

typedef struct {
    u8 pad0[5];
    s8 sub_state;
    union {
        u16 half;
        struct {
            u8 step;
            u8 sub_step;
        } b;
    } step_state;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x32];
    u16 yaw;
    u8 pad68[0x180];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0x66];
    u8 shadow_flags;
    u8 pad25D[0x57];
    BirkinG3TurnSub extra;
} BirkinG3TurnWork;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad1[0x1BE];
    s16 player_life;
} BirkinG3CheckTurnGameState;
typedef struct {
    u8 pad00[2];
    s16 turn_val;
    u8 pad04[0x15];
    s8 grapple_flag_b;
} BirkinG3SlashStartSub;
typedef struct {
    u8 pad00[6];
    u8 phase;
    u8 step;
    u8 pad08[0x1E0];
    s32 anim_state;
    u8 pad1EC[0x0A];
    s16 timer_b;
    u8 pad1F8[0x0E];
    s8 phase_a;
    s8 phase_b;
    u8 pad208[0x54];
    u8 shadow_flags;
    u8 pad25D[0x57];
    BirkinG3SlashStartSub sub;
} BirkinG3SlashStartWork;
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_pos_x;
    s32 pad;
    s32 player_pos_z;
} BirkinG3SlashStartGameState;
typedef struct {
    s16 part_a;
    s16 part_b;
} BirkinG3ClawHitPartPair;
typedef struct {
    u8 pad00[2];
    s16 turn_val;
    s8 cooldowns[8];
    u8 stuck_timer;
    u8 pad0D[6];
    s8 leap_cooldown;
} BirkinG3SlashSwingSub;
typedef struct {
    u8 pad00[5];
    s8 sub_state;
    union {
        s16 h;
        struct {
            u8 b0, b1;
        } b;
    } phase;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1C2];
    s16 timer_b;
    u8 pad1F8[0xE];
    s8 phase_a;
    s8 phase_b;
    u8 pad208[0xC];
    F5_PTR_CELL(u32) anim_flags_ptr;
    u8 pad218[0x9C];
    BirkinG3SlashSwingSub extra;
} BirkinG3SlashSwingWork;
typedef union {
    s16 s[2];
    u8 b[4];
} BirkinG3AttackParam;
typedef struct {
    u8 pad[0x19C72];
    s16 player_life;
} BirkinG3PlayerDeadGameState;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} BirkinG3LungeGameState;
typedef struct {
    u8 pad0[0x5];
    u8 sub_state;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } phase;
    u8 pad8[0x5E];
    u16 yaw;
    u8 pad68[0x180];
    s32 anim_state;
    u8 pad1EC[0x28];
    F5_PTR_CELL(s32) anim_flags_ptr;
    u8 pad218[0x44];
    u8 shadow_flags;
    u8 pad25D[0x57];
    s8 extra;
    u8 pad2B5[0x1];
    u16 turn_val;
    s8 attack_cooldown;
    u8 pad2B9[0x14];
    s8 grapple_flag_b;
} BirkinG3LungeWork;
typedef struct {
    u8 pad0[5];
    u8 sub_state;
    union {
        u16 half;
        struct {
            u8 step;
            u8 sub_step;
        } b;
    } step_state;
    u8 pad8[0x1E0];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0xBE];
    s8 extra;
    u8 pad2B5[3];
    s8 attack_cooldown;
} BirkinG3RecoverWork;
typedef struct {
    u8 pad0[0x19A3C];
    u32 player_flags;
} BirkinG3GrabGameState;
typedef struct {
    u32 flags;
    u32 state;
    u8 pad08[0x5E];
    s16 yaw;
    u8 pad68[0x1BC];
    u32 grapple_anim_a;
    u32 grapple_anim_b;
    u8 pad22C[0x24];
    F5_PTR_CELL(void) target_actor;
    u8 pad254[0x1B];
    u8 damage_cnt;
} BirkinG3GrabPlayer;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x16E];
    s8 floor_no;
    u8 pad1A3[0x3D];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_state;
    u8 pad1EC[0x1B];
    s8 phase_b;
    u8 pad208[0xC];
    F5_PTR_CELL(u32) anim_flags_ptr;
    u8 pad218[0x44];
    u8 shadow_flags;
    u8 pad25D[0x12];
    u8 damage_cnt;
    u8 pad270[0x46];
    s16 turn_val;
    u8 pad2B8[5];
    s8 fall_phase;
    u8 pad2BE[0xF];
    s8 grapple_flag_b;
    s8 leap_zone_cur;
    s8 leap_zone_target;
} BirkinG3LeapAscendWork;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} BirkinG3PerchGameState;
typedef struct {
    u8 pad_00[4];
    s16 coords[4];
} BirkinG3ZoneRect;
typedef struct {
    u8 pad_00[0x38];
    F5_PTR_CELL(BirkinG3ZoneRect) zones;
} BirkinG3RoomHdr;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x27C];
        F5_PTR_CELL(BirkinG3RoomHdr) room_hdr;
    } s18000;
} BirkinG3DropSlamGameState;
typedef struct {
    u8 pad00[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
} BirkinG3DropSlamPlayer;
typedef struct {
    u32 flags;
    u8 pad04;
    s8 sub_state;
    union {
        s16 h;
        struct {
            u8 phase;
            u8 step;
        } b;
    } phase_step;
    u8 pad08[0x28 - 8];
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
    u8 pad34[0x66 - 0x34];
    s16 yaw;
    u8 pad68[0x1A2 - 0x68];
    s8 floor_no;
    u8 pad1A3[0x1AA - 0x1A3];
    u16 form_flags;
    u8 pad1AC[0x1E0 - 0x1AC];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[0x206 - 0x1EC];
    s8 phase_a;
    s8 phase_b;
    u8 pad208[0x214 - 0x208];
    F5_PTR_CELL(u32) anim_flags_ptr;
    u8 pad218[0x25E - 0x218];
    s16 floor_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[0x26F - 0x264];
    u8 damage_cnt;
    u8 pad270[0x2B6 - 0x270];
    s16 turn_val;
    u8 pad2B8[0x2BD - 0x2B8];
    s8 fall_phase;
    u8 pad2BE[0x2C7 - 0x2BE];
    u8 leap_cooldown;
    u8 pad2C8[0x2CE - 0x2C8];
    s8 leap_zone_cur;
    s8 leap_zone_target;
} BirkinG3DropSlamWork;
typedef struct {
    u8 pad0[0x19AAA];
    s16 player_pos_x_lo;
    u8 pad1[6];
    s16 player_pos_z_lo;
} BirkinG3LeapZoneGameState;
typedef struct {
    u8 pad0[0x19A3C];
    s32 player_flags;
    u8 pad1[0x19C72 - 0x19A40];
    s16 player_life;
} BirkinG3TryLeapGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 combo_flag;
    u8 pad01[5];
    u8 saved_sub;
    u8 saved_phase;
    u8 saved_step;
    u8 fall_phase;
    u8 pad0A[2];
    s8 turn_trigger_flag;
    s16 flinch_meter;
    s8 blood_spray_state;
    s8 blood_spray_timer;
    u8 pad12[0xA];
    u8 hit_fx_type;
    s16 saved_vel_x;
    s16 saved_vel_y;
    s16 saved_vel_z;
} BirkinG3DamageSub;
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
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[0xC];
    s16 life;
    u8 pad1F4[0x7A];
    u8 hit_zone;
    u8 pad26F[0x45];
    BirkinG3DamageSub extra;
} BirkinG3DamageWork;
typedef struct {
    u8 pad00[0x19A3C];
    u32 player_flags;
    u8 pad19A40[0x19C72 - 0x19A40];
    s16 player_life;
} BirkinG3DamageGameState;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x52];
    s16 world_y_lo;
    u8 pad54[0x124];
} BirkinG3BloodPart;
typedef struct {
    u8 pad0[0x28];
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
    u8 pad34[0x200];
    F5_PTR_CELL(BirkinG3BloodPart) parts;
    u8 pad238[0x36];
    u8 hit_zone;
    u8 pad26F[0x69];
    u8 blood_part_a;
    u8 blood_part_b;
    s16 blood_timer;
} BirkinG3BloodWork;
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
} BirkinG3BloodGameState;
typedef struct {
    u8 pad00[4];
    u32 state;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 anim_bank_a;
    u8 pad1A8[0x38];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0x22];
    s32 anim_bank_b;
    u8 pad21C[0x40];
    u8 shadow_flags;
    u8 pad25D[0x12];
    u8 damage_cnt;
} BirkinG3KnockbackWork;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} BirkinG3EyeTrackGameState;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x_lo;
    u8 pad1[6];
    s16 pos_z_lo;
} BirkinG3PartFxPlayer;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} BirkinG3PartFxEntry;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x16];
    u16 world_x_lo;
    u16 pad50;
    u16 world_y_lo;
    u16 pad54;
    u16 world_z_lo;
    u8 pad58[0x120];
} BirkinG3PartFxOffsetPart;
typedef struct {
    u8 pad00[0x2A];
    s16 x;
    u8 pad2C[6];
    s16 z;
    u8 pad34[0x200];
    F5_PTR_CELL(BirkinG3PartFxOffsetPart) parts;
} BirkinG3PartFxOffsetWork;
typedef struct {
    u8 a;
    u8 b;
    u16 c;
    u16 d;
} BirkinG3PartFxOffsetEntry;
typedef struct { u8 pad[4]; s8 routine; s8 sub; s8 phase; s8 step; } BirkinG3PlayerStateWork;
typedef struct {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x21C];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22c[0x24];
    F5_PTR_CELL(void) target_actor;
} BirkinG3PlayerSpecialWork;
typedef struct {
    u8 pad0[0x224];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
} BirkinG3SpecialSourceWork;
typedef struct {
    u8 pad00[0x4C];
    s32 world_x;
    s32 world_y;
    u8 pad54[0x124];
} BirkinG3ClawHitPart;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pos_y;
    u8 pad30[0x1C2];
    s16 life;
    u8 pad1F4[0x40];
    F5_PTR_CELL(BirkinG3ClawHitPart) parts;
    u8 pad238[0x37];
    u8 damage_cnt;
} BirkinG3ClawHitWork;
typedef struct { u8 pad[0x2A]; s16 pos_x_lo; u8 pad2[6]; s16 pos_z_lo; u8 pad3[0x1C0]; s16 timer_a; } BirkinG3SlashHitWork;
typedef struct {
    u8 pad[0x1F4];
    s16 timer_a;
} BirkinG3ComboHitPlayer;
typedef struct {
    s8 b[3];
} BirkinG3EyeUvPolyIds;
typedef struct {
    s8 b[15];
} BirkinG3EyePolyIds;
typedef struct {
    u8 pad[0x19A5C];
    u32 sys_flags_a;
} BirkinG3ShakeGameState;

extern u8 k_birkin_g3_fx_part_id_tbl[];
typedef void (*k_birkin_g3_main_state_tbl_PcFn)(BirkinG3MainWork *, s32, s32);
extern F5_FPTR_CELL(k_birkin_g3_main_state_tbl_PcFn) k_birkin_g3_main_state_tbl[];
extern s8 g_birkin_g3_eye_uv_x;
extern s8 g_birkin_g3_eye_uv_y;
extern s16 g_birkin_g3_eye_uv_vel_x;
extern s16 g_birkin_g3_eye_uv_vel_y;
extern s8 g_birkin_g3_eye_uv_target_x;
extern s8 g_birkin_g3_eye_uv_target_y;
typedef s32 (*BirkinG3StateFn)();
typedef void (*BirkinG3HitFxWeaponFn)(void *, s32, s32);

extern F5_FPTR_CELL(BirkinG3StateFn) k_birkin_g3_ai_state_tbl[];
extern F5_FPTR_CELL(BirkinG3StateFn) k_birkin_g3_mutate_state_tbl[];
extern u8 k_birkin_g3_mutate_morph_parts[];
extern u16 k_birkin_g3_zone_turn_yaw_tbl[];
typedef void (*k_birkin_g3_claw_slash_tbl_PcFn)();
extern F5_FPTR_CELL(k_birkin_g3_claw_slash_tbl_PcFn) k_birkin_g3_claw_slash_tbl[];
extern F5_FPTR_CELL(BirkinG3StateFn) k_birkin_g3_combo_attack_tbl[];
extern F5_FPTR_CELL(BirkinG3StateFn) k_birkin_g3_grab_attack_tbl[];
extern F5_FPTR_CELL(BirkinG3StateFn) k_birkin_g3_leap_attack_tbl[];
extern s8 k_birkin_g3_leap_zone_target_tbl[];
extern s8 k_birkin_g3_leap_zone_mat_a[];
extern s8 k_birkin_g3_leap_zone_mat_b[];
extern u8 k_birkin_g3_weapon_fx_type_tbl[];
extern u8 k_birkin_g3_hit_zone_part_tbl[];
extern u8 k_birkin_g3_stagger_dmg_hi_hp[];
extern u8 k_birkin_g3_stagger_dmg_lo_hp[];
extern s32 k_gte_identity_mtx;
extern F5_FPTR_CELL(BirkinG3StateFn) k_birkin_g3_event_state_tbl[];
typedef void (*k_birkin_g3_pl_hit_state_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_birkin_g3_pl_hit_state_tbl_PcFn) k_birkin_g3_pl_hit_state_tbl[];
extern u8 k_birkin_g3_pinned_part_tbl[];
typedef void (*k_birkin_g3_eye_state_tbl_PcFn)(s32, void *);
extern F5_FPTR_CELL(k_birkin_g3_eye_state_tbl_PcFn) k_birkin_g3_eye_state_tbl[];
extern s32 g_em_eyeball_tex_slot;
extern BirkinG3EyeUvPolyIds k_birkin_g3_eye_uv_poly_ids;
extern BirkinG3EyePolyIds k_birkin_g3_eye_poly_ids;

extern void ik_update_head_yaw_only(BirkinG3MainWork *, s16);
extern void col_resolve_actor_all(BirkinG3MainWork *);
extern void col_check_actor_bg(BirkinG3MainWork *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 blk_path_update_enemy_route(void *, void *, u8, u8);
extern void actor_turn_toward_xz(BirkinG3SlashSwingWork *, s32, s32, s32);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
extern void actor_set_defeated_flag(void *);
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void morph_anim_eval_part_and_bones(void *, void *);
extern s32 actor_within_xz_dist(void *, void *, s32);
extern s32 sca_check_actor_collision(void *, s32, s32, u32);
extern void actor_scroll_part_tex_uv(void *, s16, s16, s32);
s32 birkin_g3_check_attack_range(BirkinG3RangeWork *work);
void birkin_g3_check_turn_needed(BirkinG3Work *work);
void birkin_g3_try_leap_attack(BirkinG3Work *work);
void birkin_g3_damage_process(BirkinG3DamageWork *work, s32 anim_bank_a, s32 anim_bank_b);
s32 birkin_g3_damage_recover(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b);
void birkin_g3_update_blood_spray(BirkinG3BloodWork *work);
s32 birkin_g3_turn_toward_yaw(BirkinG3Work *work, s32 turn_step);
void birkin_g3_player_hit_dispatch(BirkinG3PlayerWork *pl, s32 anim_bank_a, s32 anim_bank_b);
void birkin_g3_player_dead_exec(BirkinG3PlayerWork *pl, s32 anim_bank_a, s32 anim_bank_b);
void birkin_g3_eye_dispatch(BirkinG3Work *work, BirkinG3SubState *sub);
s32 birkin_g3_eye_add_x(s32 delta);
s32 birkin_g3_eye_add_y(s32 delta);
void birkin_g3_update_chest_morph(BirkinG3Work *work, BirkinG3SubState *sub);
void birkin_g3_spawn_part_fx(BirkinG3Work *work, s32 part_idx, u8 fx_idx);
void birkin_g3_spawn_part_fx_offset(BirkinG3PartFxOffsetWork *work, u8 part_idx, u8 fx_idx, SVECTOR *offset);
void birkin_g3_set_player_damage(s32 hit_dir);
void birkin_g3_set_player_dead(void);
s32 birkin_g3_check_claw_hit(BirkinG3ClawHitWork *work, s32 attack_idx);
s32 birkin_g3_apply_slash_hit(BirkinG3Work *work, s32 attack_idx);
s32 birkin_g3_apply_combo_hit(void *work, s32 attack_idx);
s32 birkin_g3_check_part_wall(BirkinG3Work *work, s32 part_idx, s32 radius);
void birkin_g3_update_eye_uv(s32 work, s32 eye_part);
s32 birkin_g3_set_part_morph(BirkinG3Work *work, s32 part_idx, s32 slot_idx, s32 weight);
void birkin_g3_update_screen_shake(BirkinG3Work *work);
s32 birkin_g3_check_claw_wall_spark();
void birkin_g3_check_player_dead(BirkinG3Work *work);

extern s16 g_birkin_g3_eye_uv_acc_x;
extern s16 g_birkin_g3_eye_uv_acc_y;
extern u8 g_game_state[];
extern u8 g_player_actor[];
extern s16 k_birkin_g3_claw_hit_part_tbl[];
extern u8 k_birkin_g3_esp_def_tbl[];
extern F5_FPTR_CELL(BirkinG3HitFxWeaponFn) k_birkin_g3_hit_fx_weapon_tbl[];
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi(void *, void *);
extern void actor_trigger_anim_sfx(void *);
extern s32 blk_path_find_zone_at_pos(s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);

void birkin_g3_main(BirkinG3MainWork *work) {


    BirkinG3SubState *sub = &work->sub;
    s32 dx, dz;

    if (((BirkinG3MainGameState *)g_game_state)->sys_flags_b & G3_SYS_FLAG_PAUSE) {
        return;
    }
    if (work->damage_cnt & BIT_MASK_7) {
        work->damage_cnt--;
    }
    if (sub->cooldowns[0] != 0) {
        sub->cooldowns[0]--;
    }
    if (sub->cooldowns[1] != 0) {
        sub->cooldowns[1]--;
    }
    if (sub->leap_cooldown != 0) {
        sub->leap_cooldown--;
    }
    if (sub->grab_cooldown != 0) {
        sub->grab_cooldown--;
    }
    F5_FPTR_GET(k_birkin_g3_main_state_tbl[work->state], k_birkin_g3_main_state_tbl_PcFn)(work, work->anim_bank_a, work->anim_bank_b);
    ik_update_head_yaw_only(work, work->yaw);
    if (sub->fx_burst_timer != 0) {
        sub->fx_burst_timer--;
        birkin_g3_spawn_part_fx((BirkinG3Work *)work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 7) + 2], 7);
        birkin_g3_spawn_part_fx((BirkinG3Work *)work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 7) + 2], 7);
    }
    birkin_g3_eye_dispatch((BirkinG3Work *)work, sub);
    birkin_g3_update_eye_uv((s32)F5_PTR_ADDR(work), (s32)F5_PTR_ADDR(&F5_PTR_GET(work->parts, BirkinG3BodyPart)[G3_PART_EYE]));
    birkin_g3_update_chest_morph((BirkinG3Work *)work, sub);
    birkin_g3_update_blood_spray((BirkinG3BloodWork *)work);
    col_resolve_actor_all(work);
    col_check_actor_bg(work, G3_BG_COL_RADIUS);
    dx = work->pos_x - work->prev_x;
    if (dx < 0) {
        dx = -dx;
    }
    dz = work->pos_z - work->prev_z;
    if (dz < 0) {
        dz = -dz;
    }
    if (dx < G3_STUCK_MOVE_DELTA && dz < G3_STUCK_MOVE_DELTA && (work->bg_hit_flags & 1)) {
        work->sub.stuck_timer++;
    } else {
        work->sub.stuck_timer = 0;
    }
}

void birkin_g3_init(BirkinG3InitWork *work, s32 anim_bank_a, s32 anim_bank_b) {


    u32 i;
    BirkinG3InitPart *p;
    BirkinG3InitExtraSub *ex = &work->extra.s;

    work->state.w = RE2_RTN_MOVE_0;
    work->col_param_c = 0;
    work->col_param_b = 0;
    work->col_param_a = 0;
    for (i = 0; i < G3_EXTRA_WORK_WORDS; i++) {
        work->extra.w[i] = 0;
    }
    work->vel_x = 0;
    work->vel_y = 0;
    work->vel_z = 0;
    work->life = (((BirkinG3InitGameState *)g_game_state)->player_flags & G3_DIFFICULTY_EASY_BIT) ? G3_HP_EASY : G3_HP_NORMAL;
    ex->flinch_meter = G3_FLINCH_METER_MAX;
    work->flags |= G3_BE_FLAG_BOSS_COL;
    shadow_alloc_slot(work->shadow_work, 0, G3_SHADOW_SIZE_PACKED, 0, work->pos_x);
    F5_PTR_SET(work->target_actor, void, (s32 *)g_player_actor);
    work->aim_part_idx = 3;
    work->shadow_flags = 0;
    p = &F5_PTR_GET(work->parts, BirkinG3InitPart)[3];
    p->ik_limit_a = G3_HEAD_IK_LIM_A;
    p->ik_limit_b = G3_HEAD_IK_LIM_B;
    p->ik_limit_c = G3_HEAD_IK_LIM_C;
    p->ik_ofs_x = 0;
    p->ik_ofs_y = 0;
    p->ik_limit_d = G3_HEAD_IK_LIM_D;
    p = F5_PTR_GET(work->parts, BirkinG3InitPart);
    for (i = 0; i < G3_PART_COUNT; i++, p++) {
        p->flags |= G3_PART_FLAG_INIT;
    }
    work->hitbox_count = 1;
    work->col_ofs_y = -G3_COL_HEIGHT;
    work->col_size_x = G3_COL_BOX_SIZE;
    work->col_size_z = G3_COL_BOX_SIZE;
    work->col_size_y = G3_COL_HEIGHT;
    work->col_half_x = G3_COL_HALF_EXTENT;
    work->col_half_z = G3_COL_HALF_EXTENT;
    work->hit_radius_bonus = G3_HIT_RADIUS_BONUS;
    g_birkin_g3_eye_uv_x = 0;
    g_birkin_g3_eye_uv_y = 0;
    g_birkin_g3_eye_uv_vel_x = 0;
    g_birkin_g3_eye_uv_vel_y = 0;
    g_birkin_g3_eye_uv_acc_x = 0;
    g_birkin_g3_eye_uv_acc_y = 0;
    g_birkin_g3_eye_uv_target_x = 0;
    work->col_ofs_x = 0;
    work->col_ofs_z = 0;
    g_birkin_g3_eye_uv_target_y = 0;
    work->anim_state = 0;
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
    F5_PTR_SET(((BirkinG3InitGameState *)g_game_state)->pl_hit_cb, void, birkin_g3_player_hit_dispatch);
    F5_PTR_SET(((BirkinG3InitGameState *)g_game_state)->pl_dead_cb, void, birkin_g3_player_dead_exec);
    switch (work->form_flags) {
    case BIRKIN_G3_SPAWN_COMBAT:
        work->state.b.b1 = 1;
        break;
    case BIRKIN_G3_SPAWN_EVENT_PERCH:
        work->state.w = G3_RTN_EVENT_PERCH;
        break;
    }
    birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_EYE, 0, 0);
}

void birkin_g3_ai_dispatch(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {
    BirkinG3SubState *sub = &work->sub;

    F5_FPTR_GET(k_birkin_g3_ai_state_tbl[work->state.h.sub_u], BirkinG3StateFn)();
    sub->saved_sub = work->state.h.sub_u;
    sub->saved_phase = work->state.b.step;
    sub->saved_step = work->state.b.sub_step;
    sub->saved_vel_x = work->vel_x;
    sub->saved_vel_y = work->vel_y;
    sub->saved_vel_z = work->vel_z;
    birkin_g3_update_screen_shake(work);
}

void birkin_g3_mutate_dispatch(BirkinG3Work *work) {
    F5_FPTR_GET(k_birkin_g3_mutate_state_tbl[work->state.b.step], BirkinG3StateFn)();
}

void birkin_g3_mutate_setup(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    u32 i;
    BirkinG3BodyPart *part;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        work->cutscene_timer = 0;
        work->anim_state = G3_ANIM_MUTATE_WALK_IN;
        work->render_flags |= 1;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        work->sub.chest_paused = 1;
        work->scale_factor = G3_MUT_SCALE_INIT;
        work->flags |= G3_BE_FLAG_SCALE_ACTIVE;
        for (i = 0; i < 8U; i++) {
            birkin_g3_set_part_morph(work, k_birkin_g3_mutate_morph_parts[i], 0, G3_MORPH_WEIGHT_MAX);
        }
        for (i = G3_PART_CLAW_L_START; i < G3_PART_CLAW_L_LIMIT_U; i++) {
            part = &F5_PTR_GET(work->parts, BirkinG3BodyPart)[i];
            part->scale_x = FX_ONE;
            part->scale_y = 0;
            part->scale_z = FX_ONE;
            part->flags |= G3_PART_FLAG_SCALE_OVERRIDE;
        }
        birkin_g3_set_part_morph(work, G3_PART_EYE_U, 0, G3_MORPH_WEIGHT_MAX);
        work->status_flags |= G3_INVULN_LOCK_BIT;
    }
    if (work->cutscene_step == 1) {
        work->state.h.step_half = G3_STEP_PACK_1;
    }
}

s32 birkin_g3_mutate_walk_in(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
    actor_apply_local_vel_xz(work, 0);
    if (work->cutscene_step == 2) {
        work->state.h.step_half = G3_STEP_PACK_2;
    }
    actor_trigger_anim_sfx(work);
}

s32 birkin_g3_mutate_morph_step(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b, s32 timer_dec) {

    u16 next_timer;

    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
    next_timer = work->timer - timer_dec;
    work->timer = next_timer;
    if ((s16)next_timer < 0) {
        work->timer = 0U;
    }
    return (s32)F5_PTR_GET(work->anim_flags_ptr, BirkinG3AnimFlags)->h.hi;
}

void birkin_g3_mutate_morph_arms(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    u16 next_timer;

    next_timer = work->timer - G3_MUT_MORPH_STEP_ARMS;
    work->timer = next_timer;
    if ((s16)next_timer < 0) {
        work->timer = 0U;
    }
    birkin_g3_set_part_morph(work, 9, 0, (s16)work->timer);
    birkin_g3_set_part_morph(work, 6, 0, (s16)work->timer);
}

void birkin_g3_mutate_transform(BirkinG3MutateWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    u32 i;
    s32 val;

    switch (work->phase.b.b1) {
    case BIRKIN_G3_MUT_WAIT_CUE:
        if (work->cutscene_step == 3) {
            work->phase.b.b1 = 1;
        }
        break;
    case BIRKIN_G3_MUT_START:
        work->phase.b.b1 = 2;
        work->blood_spray_state = 1;
        work->blood_spray_timer = 1;
        work->anim_state.w = G3_ANIM_MUTATE_TRANSFORM;
        work->timer_a = G3_MUT_PULSE_FRAMES;
        work->phase_a = 0;
    case BIRKIN_G3_MUT_PULSE_ARMS:
        if (++work->phase_a & 1) {
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_ARM_L, 0, G3_MORPH_WEIGHT_MAX);
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_ARM_R, 0, G3_MORPH_WEIGHT_MAX);
        } else {
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_ARM_L, 0, G3_MORPH_PULSE_ARM);
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_ARM_R, 0, G3_MORPH_PULSE_ARM);
        }
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        work->anim_state.b.b1 = 0;
        if (--work->timer_a == 0) {
            work->phase.b.b1 = 3;
        }
        break;
    case BIRKIN_G3_MUT_SWELL_ARMS:
        if (++work->phase_a & 1) {
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_ARM_L, 0, G3_MORPH_WEIGHT_MAX);
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_ARM_R, 0, G3_MORPH_WEIGHT_MAX);
        } else {
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_ARM_L, 0, G3_MORPH_PULSE_ARM);
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_ARM_R, 0, G3_MORPH_PULSE_ARM);
        }
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_FAST);
        if (*F5_PTR_GET(work->anim_flags_ptr, u32) & G3_ANIM_EVT_ACTION) {
            work->phase.b.b1 = 4;
            work->timer_a = G3_MORPH_WEIGHT_MAX;
        }
        break;
    case BIRKIN_G3_MUT_MORPH_ARM_R:
        val = birkin_g3_mutate_morph_step((BirkinG3Work *)work, anim_bank_a, anim_bank_b, G3_MUT_MORPH_STEP_ARM_R);
        birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_ARM_R, 0, work->timer_a);
        if (++work->phase_a & 1) {
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_ARM_L, 0, G3_MORPH_WEIGHT_MAX);
        } else {
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_ARM_L, 0, G3_MORPH_PULSE_ARM_L);
        }
        if (val == 2) {
            work->phase.b.b1 = 5;
            work->timer_a = G3_MORPH_WEIGHT_MAX;
        }
        break;
    case BIRKIN_G3_MUT_MORPH_ARM_L:
        val = birkin_g3_mutate_morph_step((BirkinG3Work *)work, anim_bank_a, anim_bank_b, G3_MUT_MORPH_STEP_ARM_L);
        birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_ARM_L, 0, work->timer_a);
        if (val == 3) {
            work->phase.b.b1 = 6;
            work->timer_a = G3_MORPH_WEIGHT_MAX;
            work->timer_b = G3_MORPH_WEIGHT_MAX;
        }
        break;
    case BIRKIN_G3_MUT_MORPH_TORSO:
        if (++work->phase_a & 1) {
            birkin_g3_set_part_morph((BirkinG3Work *)work, 9, 0, G3_MORPH_WEIGHT_MAX);
            birkin_g3_set_part_morph((BirkinG3Work *)work, 6, 0, G3_MORPH_WEIGHT_MAX);
            birkin_g3_set_part_morph((BirkinG3Work *)work, 2, 0, G3_MORPH_WEIGHT_MAX);
            birkin_g3_set_part_morph((BirkinG3Work *)work, 3, 0, G3_MORPH_WEIGHT_MAX);
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_TORSO_L, 0, G3_MORPH_WEIGHT_MAX);
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_TORSO_R, 0, G3_MORPH_WEIGHT_MAX);
        } else {
            birkin_g3_set_part_morph((BirkinG3Work *)work, 9, 0, G3_MORPH_PULSE_TORSO);
            birkin_g3_set_part_morph((BirkinG3Work *)work, 6, 0, G3_MORPH_PULSE_TORSO);
            birkin_g3_set_part_morph((BirkinG3Work *)work, 2, 0, G3_MORPH_PULSE_TORSO);
            birkin_g3_set_part_morph((BirkinG3Work *)work, 3, 0, G3_MORPH_PULSE_TORSO);
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_TORSO_L, 0, G3_MORPH_PULSE_TORSO);
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_TORSO_R, 0, G3_MORPH_PULSE_TORSO);
        }
        work->timer_b -= G3_MUT_MORPH_STEP_ARM_L;
        if (work->timer_b < 0) {
            work->phase.b.b1 = 7;
            work->timer_b = G3_MORPH_WEIGHT_MAX;
            work->timer_a = G3_MORPH_WEIGHT_MAX;
            work->phase_b = 4;
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_EYE, 0, 0);
        } else {
            birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_EYE, 0, work->timer_b);
        }
        break;
    case BIRKIN_G3_MUT_EXPAND_HEAD:
        work->scale_factor += (++work->phase_a & 1) ? G3_MUT_SCALE_JITTER : -G3_MUT_SCALE_JITTER;
        work->timer_b -= G3_MUT_MORPH_STEP_HEAD;
        if (work->timer_b < 0) {
            work->timer_b = 0;
        }
        birkin_g3_set_part_morph((BirkinG3Work *)work, 2, 0, work->timer_b);
        birkin_g3_set_part_morph((BirkinG3Work *)work, 3, 0, work->timer_b);
        birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_TORSO_L, 0, work->timer_b);
        birkin_g3_set_part_morph((BirkinG3Work *)work, G3_PART_TORSO_R, 0, work->timer_b);
        birkin_g3_mutate_morph_arms((BirkinG3Work *)work, anim_bank_a, anim_bank_b);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        if (--work->phase_b == 0) {
            work->phase.b.b1 = 8;
        }
        break;
    case BIRKIN_G3_MUT_HOLD_GROWTH:
        work->scale_factor += (++work->phase_a & 1) ? G3_MUT_SCALE_JITTER : -G3_MUT_SCALE_JITTER;
        birkin_g3_mutate_morph_arms((BirkinG3Work *)work, anim_bank_a, anim_bank_b);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        if (*F5_PTR_GET(work->anim_flags_ptr, u32) & G3_ANIM_EVT_SURGE) {
            work->phase.b.b1 = 9;
        }
        break;
    case BIRKIN_G3_MUT_SCALE_SURGE:
        work->scale_factor += G3_MUT_SCALE_SURGE_STEP;
        if (work->scale_factor >= G3_MUT_SCALE_SURGE_THRESH) {
            work->scale_factor = G3_MUT_SCALE_SURGE_PEAK;
            work->phase.b.b1 = BIRKIN_G3_MUT_SCALE_SETTLE;
        }
        birkin_g3_mutate_morph_arms((BirkinG3Work *)work, anim_bank_a, anim_bank_b);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        break;
    case BIRKIN_G3_MUT_SCALE_SETTLE:
        work->scale_factor -= 5;
        if (work->scale_factor < G3_MORPH_WEIGHT_MAX) {
            work->scale_factor = G3_MORPH_WEIGHT_MAX;
        }
        birkin_g3_mutate_morph_arms((BirkinG3Work *)work, anim_bank_a, anim_bank_b);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
            work->phase.b.b1 = BIRKIN_G3_MUT_GROW_CLAWS;
            work->morph_state = 0;
            work->anim_state.w = G3_ANIM_ROAR;
            sndmgr_queue_actor_sfx(G3_SFX_ROAR_B, work);
        }
        break;
    case BIRKIN_G3_MUT_GROW_CLAWS:
        for (i = G3_PART_CLAW_L_START; i < G3_PART_CLAW_L_LIMIT; i++) {
            BirkinG3MutatePart *p = &F5_PTR_GET(work->parts, BirkinG3MutatePart)[i];
            if ((p->scale_y += G3_MUT_MORPH_STEP_ARM_L) >= FX_ONE) {
                p->scale_y = G3_MORPH_WEIGHT_MAX;
            }
        }
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
            work->phase.b.b1 = BIRKIN_G3_MUT_FINISH_WAIT;
            work->timer_a = G3_MUT_FINISH_WAIT_FRAMES;
        }
        break;
    case BIRKIN_G3_MUT_FINISH_WAIT:
        if (--work->timer_a == 0) {
            work->cutscene_timer = 1;
            work->phase.h = G3_STEP_PACK_3;
        }
        break;
    }
    actor_trigger_anim_sfx(work);
}

void birkin_g3_mutate_finish(BirkinG3Work *work) {

    u32 i;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1;
        return;
    }
    work->form_flags.s = work->form_flags.b.lo;
    work->flags &= ~G3_BE_FLAG_SCALE_ACTIVE;
    work->render_flags &= G3_RENDER_FLAG_LOCK_CLR;
    for (i = 0; i < 8; i++) {
        birkin_g3_set_part_morph(work, k_birkin_g3_mutate_morph_parts[i], 0, 0);
    }
    for (i = G3_PART_CLAW_L_START; i < G3_PART_CLAW_L_LIMIT; i++) {
        BirkinG3BodyPart *p = &i[F5_PTR_GET(work->parts, BirkinG3BodyPart)];
        p->flags &= ~G3_PART_FLAG_SCALE_OVERRIDE;
    }
    work->sub.eye_mode = 0;
    work->sub.eye_step = 1;
    work->state.b.sub_s = 1;
    work->state.h.step_half = 0;
    work->status_flags &= BIT_MASK_7;
}

void birkin_g3_idle_taunt(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    u16 next_timer;

    if (work->state.b.step == 0) {
        work->state.b.step = 1U;
        work->anim_state = G3_ANIM_FLAGS_BLEND;
        work->timer = G3_TAUNT_FRAMES_U;
        sndmgr_queue_actor_sfx(G3_SFX_ROAR_A, work);
        work->render_flags &= G3_RENDER_FLAG_LOCK_CLR;
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
    next_timer = work->timer - 1;
    work->timer = next_timer;
    if ((next_timer << 16) == 0) {
        work->state.b.sub_s = 2;
        work->state.hu.step_half_u = 0;
    }
}

void birkin_g3_walk_chase(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    BirkinG3WalkPlayer *p = (BirkinG3WalkPlayer *)g_player_actor;
    s32 turn_rate;
    s32 done_turning;
    u16 next_timer;
    u16 zone_yaw;

    switch (work->state.b.step) {
    case BIRKIN_G3_WALK_INIT:
        work->state.b.step = 1U;
        work->vel_y = 0;
        work->vel_z = 0;
        work->vel_x = 0;
        work->sub.turn_trigger_flag = 0;
        work->sub.stuck_timer = 0U;
        work->anim_state = (s32)((((u8)work->sub.combo_flag + 1) << 24) + G3_ANIM_FLAGS_BLEND);
        work->render_flags &= G3_RENDER_FLAG_LOCK_CLR;
    case BIRKIN_G3_WALK_PURSUE:
        blk_path_update_enemy_route(work, &p->pos_x, 0, 0);
        turn_rate = G3_TURN_RATE_WALK;
        if (work->dist_to_player >= G3_DIST_FAR_TURN_U) {
            turn_rate = G3_TURN_RATE_FAR;
        }
        if (p->life >= 0) {
            work->yaw += actor_calc_turn_step_xz(work, work->target_x, work->target_z, turn_rate);
        }
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (work->sub.stuck_timer >= G3_STUCK_THRESH_U) {
            work->state.b.step = 2U;
        }
        break;
    case BIRKIN_G3_WALK_UNSTUCK_INIT:
        work->state.b.step = 3U;
        {
            u8 idx = blk_path_find_zone_at_pos(work->pos_x_lo, work->pos_z_lo);
            zone_yaw = k_birkin_g3_zone_turn_yaw_tbl[idx];
        }
        work->timer = G3_UNSTUCK_TIMER_U;
        work->sub.turn_val.u = zone_yaw;
    case BIRKIN_G3_WALK_UNSTUCK_TURN:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        done_turning = 0;
        if ((birkin_g3_turn_toward_yaw(work, G3_TURN_RATE_UNSTUCK) != 0) || (next_timer = work->timer - 1, work->timer = next_timer, ((next_timer << 16) == 0))) {
            done_turning = 1;
        }
        if (done_turning != 0) {
            work->state.b.step = 1U;
            work->sub.stuck_timer = 0U;
        }
        break;
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
    actor_apply_local_vel_xz(work, 0);
    actor_trigger_anim_sfx(work);
    if (birkin_g3_check_attack_range((BirkinG3RangeWork *)work) == -1) {
        sndmgr_queue_actor_sfx(G3_SFX_ROAR_A, work);
    }
    birkin_g3_check_turn_needed(work);
    birkin_g3_try_leap_attack(work);
}

s32 birkin_g3_check_attack_range(BirkinG3RangeWork *work) {

    BirkinG3RangeSub *s0 = &work->extra;
    BirkinG3RangeWork *p = (BirkinG3RangeWork *)g_player_actor;
    s16 dir;
    u32 range;
    u8 flg;

    dir = actor_calc_turn_step_xz(work, p->pos_x, p->pos_z, G3_ATTACK_FACE_CONE);
    if (p->life < 0) {
        return 0;
    }
    if (p->life < G3_PL_DANGER_HP && (actor_same_facing_hemi(work, p) & BYTE_MASK) == 0) {
        if (s0->cooldowns[0] == 0 && dir == 0) {
            if (work->dist_to_player < G3_DIST_GRAB_RANGE) {
                work->sub_state = 6;
                work->step_half = 0;
                return 1;
            }
        }
        return 0;
    }
    if (s0->combo_flag == 0) {
        if (s0->cooldowns[0] != 0 && s0->cooldowns[1] != 0) {
            s0->cooldowns[actor_rand_u8() & 1] = 0;
            return -1;
        }
        if (actor_calc_turn_step_xz(work, p->pos_x, p->pos_z, 1) >= 0) {
            range = G3_DIST_SLASH_R_RANGE;
            flg = s0->cooldowns[0];
        } else {
            range = G3_DIST_ATTACK_MID;
            flg = s0->cooldowns[1];
        }
        if (flg == 0 && dir == 0) {
            if (work->dist_to_player < range) {
                work->sub_state = 4;
                work->step_half = 0;
                return 1;
            }
        }
        return 0;
    }
    if (s0->cooldowns[0] == 0 && dir == 0) {
        if (work->dist_to_player < G3_DIST_ATTACK_MID) {
            work->sub_state = 5;
            work->step_half = 0;
            return 1;
        }
    }
    return 0;
}

void birkin_g3_turn_in_place(BirkinG3TurnWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    BirkinG3TurnWork *p = (BirkinG3TurnWork *)g_player_actor;
    BirkinG3TurnSub *s0 = &work->extra;
    s16 dir;
    s16 r;

    if (work->step_state.b.step == 0) {
        work->step_state.b.step = 1;
        work->anim_state = ((work->extra.combo_flag + 1) << 24) + G3_ANIM_FLAGS_BLEND;
        s0->turn_val = actor_calc_turn_step_xz(work, p->pos_x, p->pos_z, G3_TURN_RATE_PIVOT);
        dir = (s0->turn_val > 0) ? 1 : -1;
        if (s0->grapple_flag_a == dir) {
            if (++s0->grapple_flag_b >= 3) {
                s0->grapple_flag_b = 0;
                s0->turn_val = -s0->turn_val;
            }
        }
        s0->grapple_flag_a = dir;
        work->timer_a = G3_PIVOT_MAX_FRAMES;
        s0->stuck_timer = 0;
        work->shadow_flags &= ~1;
    }
    work->yaw += s0->turn_val;
    r = actor_calc_turn_step_xz(work, p->pos_x, p->pos_z, G3_TURN_RATE_PIVOT);
    if (--work->timer_a == 0 || r == 0 || work->extra.turn_val == 0) {
        work->sub_state = 2;
        work->step_state.half = 0;
        birkin_g3_check_attack_range((BirkinG3RangeWork *)work);
        birkin_g3_try_leap_attack((BirkinG3Work *)work);
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
    actor_trigger_anim_sfx(work);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
    actor_trigger_anim_sfx(work);
}

void birkin_g3_check_turn_needed(BirkinG3Work *work) {

    if ((work->dist_to_player < G3_DIST_TURN_CHECK_U) && (((BirkinG3CheckTurnGameState *)g_game_state)->player_life >= 0) && (actor_calc_turn_step_xz(work, ((BirkinG3CheckTurnGameState *)g_game_state)->player_pos_x, ((BirkinG3CheckTurnGameState *)g_game_state)->player_pos_z, ANGLE_90) != 0) && (((G3_RAND_MASK_TURN >> (actor_rand_u8() & BIT_MASK_4)) & 1) || ((u8)work->sub.turn_trigger_flag != 0))) {
        work->state.b.sub_s = 3;
        work->state.h.step_half = 0;
    }
}

void birkin_g3_claw_slash_dispatch(BirkinG3Work *work) {

    s32 part_id;

    F5_FPTR_GET(k_birkin_g3_claw_slash_tbl[work->state.b.step], k_birkin_g3_claw_slash_tbl_PcFn)(work);
    do {
        part_id = k_birkin_g3_claw_hit_part_tbl[work->sub.turn_val.s * 2];
    } while (0);
    if (work->loop_cnt != 0) {
        u8 a = part_id + 1;
        birkin_g3_spawn_part_fx(work, a, 1);
        birkin_g3_spawn_part_fx(work, (part_id + 3) & BYTE_MASK, 1);
        do {
            do {
                do {
                    do {
                        work->loop_cnt--;
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
    }
}

void birkin_g3_claw_slash_start(BirkinG3SlashStartWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    BirkinG3SlashStartSub *s;

    work->phase = 1;
    s = &work->sub;
    if (work->step == 0) {
        if (actor_calc_turn_step_xz(work, ((BirkinG3SlashStartGameState *)g_game_state)->player_pos_x, ((BirkinG3SlashStartGameState *)g_game_state)->player_pos_z, 1) >= 0) {
            s->turn_val = 0;
        } else {
            s->turn_val = 1;
        }
        work->timer_b = (1 << (actor_rand_u8() & BIT_MASK_4)) & G3_RAND_MASK_SLASH_CHAIN;
    }
    work->anim_state = ((s->turn_val + 7) << 24) + G3_ANIM_FLAGS_BLEND;
    actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
    work->phase_a = 0;
    work->phase_b = 0;
    work->shadow_flags |= 1;
    s->grapple_flag_b = 0;
}

void birkin_g3_claw_slash_swing(BirkinG3SlashSwingWork *work, s32 anim_bank_a, s32 anim_bank_b) {


    BirkinG3SlashSwingSub *sub = &work->extra;
    BirkinG3SlashSwingWork *player = (BirkinG3SlashSwingWork *)g_player_actor;
    u32 flags;
    s32 flg;

    actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
    if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
        flags = *F5_PTR_GET(work->anim_flags_ptr, u32);
        work->sub_state = 2;
        work->phase.h = 0;
        if (sub->stuck_timer == 0) {
            sub->cooldowns[sub->turn_val] = (u8)work->phase_a + G3_SLASH_CD_BASE + (actor_rand_u8() & 7);
        }
        birkin_g3_check_turn_needed((BirkinG3Work *)work);
        birkin_g3_check_player_dead((BirkinG3Work *)work);
        sub->stuck_timer = 0;
        sub->leap_cooldown = ((u8)work->phase_a * 4) + G3_COOLDOWN_LONG;
    } else {
        flags = *F5_PTR_GET(work->anim_flags_ptr, u32);
        if (work->phase.b.b1 == 0 && work->timer_b != 0) {
            flg = 0;
            if (flags & G3_ANIM_EVT_CHAIN) {
                if (actor_calc_turn_step_xz(work, player->pos_x, player->pos_z, G3_SLASH_CHAIN_CONE) != 0) {
                    if (((G3_RAND_MASK_SLASH_CHAIN >> (actor_rand_u8() & BIT_MASK_4)) & 1) == 0) {
                        flg = 1;
                    }
                }
                if (flg != 0) {
                    work->phase.b.b1 = 1;
                    sub->stuck_timer = 1;
                } else {
                    actor_turn_toward_xz(work, player->pos_x, player->pos_z, G3_TURN_RATE_PIVOT);
                    work->phase.h = 1;
                    sub->turn_val ^= 1;
                }
            }
        }
    }
    actor_apply_local_vel_xz(work, 0);
    actor_trigger_anim_sfx(work);
    if ((flags & G3_ANIM_EVT_ACTION) && work->phase_a == 0) {
        if (birkin_g3_apply_slash_hit((BirkinG3Work *)work, sub->turn_val) != 0) {
            sndmgr_queue_actor_sfx(3, work);
            work->phase_a = G3_ROCKET_BURST_DMG_FRAMES;
            work->phase_b = 3;
            birkin_g3_spawn_part_fx((BirkinG3Work *)g_player_actor, 8, 0);
        }
    }
    birkin_g3_check_claw_wall_spark(work, (((BirkinG3ClawHitPartPair *)k_birkin_g3_claw_hit_part_tbl)[sub->turn_val].part_a + 1) & BYTE_MASK);
}

s32 birkin_g3_check_claw_wall_spark(work, part_idx)
    BirkinG3Work *work;

u8 part_idx;

{
    u16 pos_z_lo;
    BirkinG3BodyPart *part;

    if (F5_PTR_GET(work->anim_flags_ptr, BirkinG3AnimFlags)->w & G3_ANIM_EVT_WALL_SPARK) {
        if (birkin_g3_check_part_wall(work, (u8)part_idx, G3_WALL_SPARK_RAD) != 0) {
            part = &F5_PTR_GET(work->parts, BirkinG3BodyPart)[(u8)part_idx];
            pos_z_lo = part->pos_z.u.lo;
            if ((u32)((part->pos_x.u.lo + G3_ARENA_SPARK_X_BIAS) & HALFWORD_MASK) < G3_ARENA_SPARK_X_SPAN_U) {
                if ((s16)pos_z_lo >= G3_ARENA_SPARK_Z_MIN) {
                    if ((s16)pos_z_lo < G3_ARENA_SPARK_Z_MAX) {
                        sndmgr_queue_actor_sfx(5, work);
                        birkin_g3_spawn_part_fx(work, (u8)(part_idx - 1), 6);
                        birkin_g3_spawn_part_fx(work, (u8)part_idx, 6);
                        birkin_g3_spawn_part_fx(work, (u8)(part_idx + 1), 6);
                        return 1;
                    }
                    return 0;
                }
                return 0;
            }
        }
    }
    return 0;
}

void birkin_g3_claw_slash_recover(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    s32 side;
    s16 part_id;
    BirkinG3SubState *sub = &work->sub;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        side = sub->turn_val.s;
        if (side == 0) {
            work->anim_state = G3_ANIM_SLASH_R_RECOVER;
        } else {
            work->anim_state = G3_ANIM_SLASH_L_RECOVER;
        }
        part_id = ((BirkinG3AttackParam *)k_birkin_g3_claw_hit_part_tbl)[side].s[0];
        birkin_g3_spawn_part_fx(work, (part_id + 1) & BYTE_MASK, 6);
        birkin_g3_spawn_part_fx(work, (part_id + 2) & BYTE_MASK, 6);
        birkin_g3_spawn_part_fx(work, (part_id + 3) & BYTE_MASK, 6);
    }
    if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
        work->state.b.sub_s = 2;
        work->state.h.step_half = 0;
        sub->cooldowns[sub->turn_val.s] = G3_COOLDOWN_SHORT;
        birkin_g3_check_turn_needed(work);
        sub->turn_trigger_flag = 0;
    }
}

void birkin_g3_check_player_dead(BirkinG3Work *work) {

    if (((BirkinG3PlayerDeadGameState *)g_game_state)->player_life < 0) {
        work->state.b.sub_s = 1;
        work->state.h.step_half = 0;
        work->flags |= G3_BE_FLAG_NO_HIT_COLLIDE;
    }
}

void birkin_g3_combo_attack_dispatch(BirkinG3Work *work) {
    F5_FPTR_GET(k_birkin_g3_combo_attack_tbl[work->state.b.step], BirkinG3StateFn)();
}

void birkin_g3_combo_lunge(BirkinG3LungeWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    switch (work->phase.b.b1) {
    case BIRKIN_G3_LUNGE_INIT:
        work->phase.b.b1 = 1;
        work->anim_state = G3_ANIM_COMBO_LUNGE;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        work->turn_val = actor_calc_turn_step_xz(work, ((BirkinG3LungeGameState *)g_game_state)->player_pos_x, ((BirkinG3LungeGameState *)g_game_state)->player_pos_z, G3_TURN_RATE_FAR);
        work->grapple_flag_b = 0;
        work->shadow_flags |= 1;
        break;
    case BIRKIN_G3_LUNGE_CHARGE:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        actor_apply_local_vel_xz(work, 0);
        work->yaw += work->turn_val;
        if ((*F5_PTR_GET(work->anim_flags_ptr, s32) & G3_ANIM_EVT_COMBO_HIT) && birkin_g3_apply_combo_hit(work, 3) != 0) {
            sndmgr_queue_actor_sfx(G3_SFX_HEAVY_HIT, work);
            work->phase.s = G3_STEP_PACK_1;
        } else if (*F5_PTR_GET(work->anim_flags_ptr, s32) & G3_ANIM_EVT_LUNGE_MISS) {
            work->phase.b.b1 = 2;
            work->anim_state = G3_ANIM_ATTACK_MISS;
            actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
            skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        }
        break;
    case BIRKIN_G3_LUNGE_MISS_RECOVER:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
            work->sub_state = 2;
            work->phase.s = 0;
            work->extra = 0;
            work->attack_cooldown = G3_COOLDOWN_SHORT;
            sndmgr_queue_actor_sfx(G3_SFX_ROAR_A, work);
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    }
    actor_trigger_anim_sfx(work);
}

void birkin_g3_combo_flurry(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    s32 sfx_id;
    s32 part_id;
    s8 hit_idx;
    u32 hit_mask;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        work->side_flag = 4;
        work->loop_cnt = 4;
    }
    actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
    if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
        work->state.h.step_half = G3_STEP_PACK_2;
    }
    actor_apply_local_vel_xz(work, 0);
    actor_trigger_anim_sfx(work);
    hit_mask = F5_PTR_GET(work->anim_flags_ptr, BirkinG3AnimFlags)->h.hi & 7;
    if ((hit_mask != 0) && (work->side_flag != (s8)hit_mask) && (birkin_g3_apply_combo_hit(work, hit_mask - 1) != 0)) {
        sfx_id = G3_SFX_HEAVY_HIT;
        if (hit_mask < 3U) {
            sfx_id = 3;
        }
        sndmgr_queue_actor_sfx(sfx_id, work);
        work->side_flag = (s8)hit_mask;
        work->loop_cnt = 4;
    }
    if (work->loop_cnt != 0) {
        hit_idx = work->side_flag;
        part_id = k_birkin_g3_claw_hit_part_tbl[(hit_idx - 1) * 2];
        if (hit_idx < 3) {
            birkin_g3_spawn_part_fx(work, (part_id + 1) & BYTE_MASK, 1);
            birkin_g3_spawn_part_fx(work, (part_id + 3) & BYTE_MASK, 1);
        } else {
            birkin_g3_spawn_part_fx(work, part_id & BYTE_MASK, 1);
        }
        work->loop_cnt = (s8)((u8)work->loop_cnt - 1);
    }
    birkin_g3_check_claw_wall_spark(work, (((BirkinG3AttackParam *)k_birkin_g3_claw_hit_part_tbl)[work->side_flag].b[1] + 1) & BYTE_MASK);
}

void birkin_g3_combo_recover(BirkinG3RecoverWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    switch (work->step_state.b.sub_step) {
    case BIRKIN_G3_COMBO_REC_INIT:
        work->step_state.b.sub_step = 1;
        work->anim_state = G3_ANIM_ROAR;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        sndmgr_queue_actor_sfx(G3_SFX_ROAR_B, work);
        break;
    case BIRKIN_G3_COMBO_REC_ROAR:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
            work->step_state.b.sub_step = 2;
            work->timer_a = G3_COMBO_PAUSE_FRAMES;
            work->anim_state = G3_ANIM_CMD_COMBO_PAUSE;
            skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_SLOW);
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    case BIRKIN_G3_COMBO_REC_PAUSE:
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_SLOW);
        if (--work->timer_a == 0) {
            work->sub_state = 2;
            work->step_state.half = 0;
            work->extra = 0;
            work->attack_cooldown = G3_COOLDOWN_LONG;
            birkin_g3_check_player_dead((BirkinG3Work *)work);
        }
        break;
    }
}

void birkin_g3_grab_attack_dispatch(BirkinG3Work *work) {
    F5_FPTR_GET(k_birkin_g3_grab_attack_tbl[work->state.b.step], BirkinG3StateFn)();
}

void birkin_g3_grab_attempt(BirkinG3Actor *work, s32 anim_bank_a, s32 anim_bank_b) {

    BirkinG3PlayerTarget *pl = (BirkinG3PlayerTarget *)(s32 *)g_player_actor;

    switch (work->state.b.sub_step) {
    case BIRKIN_G3_GRAB_TRY_INIT:
        work->state.b.sub_step = 1;
        work->anim.word = G3_ANIM_ROAR;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        actor_apply_local_vel_xz(work, 0);
        work->render_flags |= 1;
        break;
    case BIRKIN_G3_GRAB_TRY_WINDUP:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        actor_apply_local_vel_xz(work, 0);
        if (*F5_PTR_GET(work->anim_flags_ptr, u32) & G3_ANIM_EVT_ACTION) {
            work->state.b.sub_step = 2;
            work->turn_val.u = 0;
            if (actor_calc_turn_step_xz(work, pl->pos_x, pl->pos_z, G3_TURN_RATE_PIVOT) != 0) {
                work->turn_val.u = actor_calc_turn_step_xz(work, pl->pos_x, pl->pos_z, G3_TURN_RATE_UNSTUCK);
            }
        }
        break;
    case BIRKIN_G3_GRAB_TRY_REACH_INIT:
        work->state.b.sub_step = 3;
        work->anim.word = G3_ANIM_GRAB_REACH;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        break;
    case BIRKIN_G3_GRAB_TRY_REACH:
        work->yaw += work->turn_val.u;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        actor_apply_local_vel_xz(work, 0);
        if ((*F5_PTR_GET(work->anim_flags_ptr, u32) & G3_ANIM_EVT_ACTION) && (birkin_g3_check_claw_hit((BirkinG3ClawHitWork *)work, 4) != 0)) {
            if (pl->hp < G3_PL_DANGER_HP) {
                if (!(actor_same_facing_hemi(work, pl) & BYTE_MASK)) {
                    work->state.h.step_half = G3_STEP_PACK_1;
                    sndmgr_queue_actor_sfx(4, work);
                    return;
                }
            }
            if (pl_apply_damage(G3_DMG_LIGHT, 0) != 2) {
                birkin_g3_set_player_damage(actor_same_facing_hemi(work, (s32 *)g_player_actor) & BYTE_MASK);
            } else {
                birkin_g3_set_player_dead();
            }
            sndmgr_queue_actor_sfx(G3_SFX_HEAVY_HIT, work);
            birkin_g3_spawn_part_fx((BirkinG3Work *)work, 6, 1);
        }
        if (*F5_PTR_GET(work->anim_flags_ptr, u32) & G3_ANIM_EVT_CHAIN) {
            work->state.b.sub_step = 4;
        }
        break;
    case BIRKIN_G3_GRAB_TRY_MISS_INIT:
        work->state.b.sub_step = 5;
        work->anim.word = G3_ANIM_ATTACK_MISS;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        break;
    case BIRKIN_G3_GRAB_TRY_MISS:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
            work->state.b.sub_s = 2;
            work->state.h.step_half = 0;
            work->combo_flag = 0;
            work->attack_cooldown = G3_COOLDOWN_LONG;
            sndmgr_queue_actor_sfx(G3_SFX_ROAR_A, work);
            birkin_g3_check_player_dead((BirkinG3Work *)work);
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    }
}

void birkin_g3_grab_execute(BirkinG3Actor *actor, s32 anim_bank_a, s32 anim_bank_b) {

    u32 flags;
    u32 i;

    if (actor->state.b.sub_step == 0) {
        actor->flags |= 2;
        actor->status_flags |= G3_INVULN_LOCK_BIT;
        actor->state.b.sub_step = 1;
        F5_PTR_SET(((BirkinG3GrabPlayer *)g_player_actor)->target_actor, void, actor);
        ((BirkinG3GrabPlayer *)g_player_actor)->grapple_anim_a = actor->motion_ptr_a;
        ((BirkinG3GrabPlayer *)g_player_actor)->state = G3_PL_RTN_GRAB_DEATH;
        ((BirkinG3GrabPlayer *)g_player_actor)->grapple_anim_b = actor->motion_ptr_b;
        ((BirkinG3GrabPlayer *)g_player_actor)->damage_cnt |= G3_INVULN_LOCK_BIT;
        actor_sync_grapple_origin((BirkinG3GrabPlayer *)g_player_actor, anim_bank_a, anim_bank_b, 0);
        ((BirkinG3GrabPlayer *)g_player_actor)->yaw = actor->yaw + ANGLE_180;
        ((BirkinG3GrabPlayer *)g_player_actor)->flags |= G3_BE_FLAG_NO_HIT_COLLIDE;
        actor->grapple_flag_a = 1;
        actor->grapple_flag_b = 1;
        F5_PTR_GET(actor->parts, BirkinG3BodyPart)[6].tint_color = G3_TINT_RGB_BLOODY;
        ((BirkinG3GrabGameState *)g_game_state)->player_flags |= G3_PL_FLAG_GRAB_KILL_LOCK;
    }
    actor_extract_anim_root_delta(actor, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
        actor->state.h.step_half = G3_STEP_PACK_2;
    }
    actor_apply_local_vel_xz(actor, 0);
    actor_trigger_anim_sfx(actor);
    flags = *F5_PTR_GET(actor->anim_flags_ptr, u32);
    if (flags & G3_ANIM_EVT_GRAB_BLOOD) {
        if ((G3_RAND_MASK_GRAB_FX_A >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
            birkin_g3_spawn_part_fx((BirkinG3Work *)actor, 6, actor_rand_u8() & 1);
        }
        if ((G3_RAND_MASK_GRAB_FX_B >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
            birkin_g3_spawn_part_fx((BirkinG3Work *)actor, 6, 9);
        }
    }
    if (flags & G3_ANIM_EVT_GRAB_TINT) {
        for (i = G3_PART_CLAW_R_START; i < G3_PART_CLAW_R_LIMIT; i++) {
            BirkinG3BodyPart *p = &i[F5_PTR_GET(actor->parts, BirkinG3BodyPart)];
            p->tint_color = G3_TINT_RGB_BLOODY;
        }
        for (i = G3_PART_CLAW_L_START; i < G3_PART_CLAW_L_LIMIT; i++) {
            BirkinG3BodyPart *p = &i[F5_PTR_GET(actor->parts, BirkinG3BodyPart)];
            p->tint_color = G3_TINT_RGB_BLOODY;
        }
    }
    if (flags & G3_ANIM_EVT_GRAB_CLAW_FX) {
        birkin_g3_spawn_part_fx((BirkinG3Work *)actor, G3_PART_CLAW_R_MID, 1);
        birkin_g3_spawn_part_fx((BirkinG3Work *)actor, G3_PART_CLAW_L_MID, 1);
        if ((G3_RAND_MASK_GRAB_FX_B >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
            birkin_g3_spawn_part_fx((BirkinG3Work *)actor, G3_PART_CLAW_R_START, 0);
            birkin_g3_spawn_part_fx((BirkinG3Work *)actor, G3_PART_CLAW_R_END, 0);
            birkin_g3_spawn_part_fx((BirkinG3Work *)actor, G3_PART_CLAW_L_START, 0);
            birkin_g3_spawn_part_fx((BirkinG3Work *)actor, G3_PART_CLAW_L_END, 0);
        }
    }
}

void birkin_g3_grab_recover(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    switch (work->state.b.sub_step) {                              
    case BIRKIN_G3_GRAB_REC_INIT:
        work->state.b.sub_step = 1U;
        work->anim_state = G3_ANIM_ROAR;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        sndmgr_queue_actor_sfx(G3_SFX_ROAR_A, work);
        return;
    case BIRKIN_G3_GRAB_REC_ROAR:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
            work->state.b.sub_step = 2U;
            work->anim_state = G3_ANIM_CMD_GRAB_IDLE;
        }
        actor_apply_local_vel_xz(work, 0);
        return;
    case BIRKIN_G3_GRAB_REC_IDLE:
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_IDLE_HOLD);
        return;
    }
}

void birkin_g3_leap_attack_dispatch(BirkinG3Work *work) {
    F5_FPTR_GET(k_birkin_g3_leap_attack_tbl[work->state.b.step], BirkinG3StateFn)();
}

void birkin_g3_leap_ascend(BirkinG3LeapAscendWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    s32 dx, dz;

    switch (work->state.b.b3) {
    case BIRKIN_G3_LEAP_ASC_INIT:
        dx = G3_PERCH_POS_X - work->pos_x;
        dz = G3_PERCH_POS_Z - work->pos_z;
        {
            s32 dist2 = dx * dx + dz * dz;
            work->state.b.b3 = 1;
            work->anim_state = G3_ANIM_LEAP_TAKEOFF;
            work->vel_x = gte_sqrt_u32(dist2) / G3_LEAP_ASC_FRAMES;
        }
        work->vel_y = G3_LEAP_ASC_VEL_Y;
        work->vel_z = 0;
        work->turn_val = actor_atan2_xz((s16)work->pos_x, (s16)work->pos_z, G3_PERCH_POS_X, G3_PERCH_POS_Z);
        work->grapple_flag_b = 0;
        work->shadow_flags |= 1;
    case BIRKIN_G3_LEAP_ASC_CROUCH:
        birkin_g3_turn_toward_yaw((BirkinG3Work *)work, G3_TURN_RATE_LEAP);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        if (*F5_PTR_GET(work->anim_flags_ptr, u32) & G3_ANIM_EVT_ACTION) {
            work->state.b.b3 = 2;
            work->fall_phase = 1;
            work->phase_b = 0;
            work->flags |= 8;
            work->damage_cnt |= G3_INVULN_LOCK_BIT;
            sndmgr_queue_actor_sfx(6, work);
            pad_rumble_add_large(8, G3_RUMBLE_LEAP_POWER, 0);
        }
        break;
    case BIRKIN_G3_LEAP_ASC_AIRBORNE:
        actor_apply_local_vel_yz(work, 0, 0);
        if (work->phase_b == 0 && skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
            work->phase_b = 1;
            work->flags |= G3_BE_FLAG_HIDDEN;
        }
        work->vel_y += G3_LEAP_GRAVITY;
        if (work->vel_y >= 0 && work->pos_y >= G3_PERCH_POS_Y) {
            work->state.h.h2 = G3_STEP_PACK_1;
            work->pos_x = G3_PERCH_POS_X;
            work->pos_y = G3_PERCH_POS_Y;
            work->pos_z = G3_PERCH_POS_Z;
            sndmgr_queue_actor_sfx(7, work);
            work->leap_zone_target = G3_SHAKE_BIT_LIGHT;
            work->leap_zone_cur = 7;
            pad_rumble_add_large(8, G3_RUMBLE_LEAP_POWER, 0);
        }
        break;
    }
    work->floor_no = work->pos_y / G3_FLOOR_HEIGHT;
}

void birkin_g3_leap_perch_wait(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    s32 dx;
    s32 dz;
    s32 v;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1;
        work->anim_state = G3_ANIM_WALK_PERCH;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        dx = G3_PERCH_POS_X - ((BirkinG3PerchGameState *)g_game_state)->player_pos_x;
        dz = G3_PERCH_POS_Z - ((BirkinG3PerchGameState *)g_game_state)->player_pos_z;
        work->timer = gte_sqrt_u32(dx * dx + dz * dz) >> 4;
        work->form_flags.u |= G3_FORM_FLAG_PERCHED;
    }
    actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
    v = work->vel_x;
    if (v < 0) {
        v = -v;
    }
    work->timer -= v;
    if ((s16)work->timer < 0) {
        work->state.h.step_half = G3_STEP_PACK_2;
    }
}

void birkin_g3_leap_drop_slam(BirkinG3DropSlamWork *work, s32 anim_bank_a, s32 anim_bank_b) {


    s16 *p;
    s32 dx, dz;
    BirkinG3DropSlamPlayer *pl = (BirkinG3DropSlamPlayer *)g_player_actor;
    s8 *tbl;

    switch (work->phase_step.b.step) {
    case BIRKIN_G3_DROP_SLAM_INIT:
        work->phase_step.b.step = 1;
        work->anim_state = G3_ANIM_LEAP_TAKEOFF;
        tbl = k_birkin_g3_leap_zone_target_tbl;
        {
            s32 idx = tbl[blk_path_find_zone_at_pos(pl->pos_x_lo, pl->pos_z_lo) & BYTE_MASK];
            p = F5_PTR_GET(F5_PTR_GET(((BirkinG3DropSlamGameState *)g_game_state)->s18000.room_hdr, BirkinG3RoomHdr)->zones, BirkinG3ZoneRect)[idx].coords;
        }
        work->target_x = (p[0] + p[2]) >> 1;
        work->target_z = (p[1] + p[3]) >> 1;
        dx = work->target_x - work->pos_x.w;
        dz = work->target_z - work->pos_z.w;
        work->vel_x = gte_sqrt_u32(dx * dx + dz * dz) / G3_DROP_SLAM_FRAMES;
        work->vel_y = -G3_DROP_SLAM_VEL_Y;
        work->vel_z = 0;
        work->yaw = work->turn_val = actor_atan2_xz(work->pos_x.s.lo, work->pos_z.s.lo, work->target_x, work->target_z);
        work->flags |= 4;
        /* fallthrough */
    case BIRKIN_G3_DROP_SLAM_LAUNCH:
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        if (*F5_PTR_GET(work->anim_flags_ptr, u32) & G3_ANIM_EVT_ACTION) {
            work->phase_step.b.step = 2;
            work->phase_b = 0;
            sndmgr_queue_actor_sfx(6, work);
        }
        break;
    case BIRKIN_G3_DROP_SLAM_FALLING:
        actor_apply_local_vel_yz(work, work->turn_val - work->yaw, 0);
        if (work->phase_b == 0) {
            if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
                work->phase_b = 1;
            }
        }
        {
            s16 v = work->vel_y + G3_LEAP_GRAVITY;
            work->vel_y = v;
            work->floor_no = work->pos_y / G3_FLOOR_HEIGHT;
            if (v >= G3_DROP_SLAM_VEL_Y && work->vel_x != 0) {
                work->vel_x = 0;
                work->flags &= ~G3_BE_FLAG_AIRBORNE_MASK;
                work->yaw = actor_atan2_xz(work->pos_x.s.lo, work->pos_z.s.lo, pl->pos_x_lo, pl->pos_z_lo);
                work->form_flags &= G3_FORM_FLAG_PERCHED_CLR;
            }
        }
        if (work->pos_y + G3_LAND_SNAP_Y_TOL >= work->floor_y) {
            work->phase_step.b.step = 3;
            work->anim_state = G3_ANIM_DROP_SLAM_LAND;
            work->phase_a = 1;
            work->fall_phase = 0;
            skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_SLAM);
            work->pos_x.w = work->target_x;
            work->pos_y = work->floor_y;
            work->floor_no = 0;
            work->phase_b = 0;
            work->pos_z.w = work->target_z;
            work->damage_cnt &= BIT_MASK_7;
            work->form_flags &= G3_FORM_FLAG_PERCHED_CLR;
            pad_rumble_add_large(8, G3_RUMBLE_SLAM_POWER, 0);
        }
        break;
    case BIRKIN_G3_DROP_SLAM_IMPACT:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_SLAM) != 0) {
            work->fall_phase = 0;
            work->sub_state = 2;
            work->phase_step.h = 0;
            work->leap_cooldown = G3_COOLDOWN_LONG;
            if ((G3_RAND_MASK_LEAP_CD_EXT >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                work->leap_cooldown += G3_COOLDOWN_LONG;
            }
            birkin_g3_check_player_dead((BirkinG3Work *)work);
        }
        actor_trigger_anim_sfx(work);
        if ((*F5_PTR_GET(work->anim_flags_ptr, u32) & G3_ANIM_EVT_ACTION) && (work->phase_a == 0) && (birkin_g3_apply_slash_hit((BirkinG3Work *)work, 0) != 0)) {
            work->phase_a = 1;
            work->phase_b = 3;
            sndmgr_queue_actor_sfx(3, work);
            birkin_g3_spawn_part_fx((BirkinG3Work *)g_player_actor, 8, 0);
        }
        if (*F5_PTR_GET(work->anim_flags_ptr, u32) & G3_ANIM_EVT_SLAM_SHAKE) {
            work->leap_zone_target = G3_SHAKE_BIT_HEAVY;
            work->leap_zone_cur = 7;
        }
        birkin_g3_check_claw_wall_spark(work, G3_PART_CLAW_R_START);
        if (work->phase_b != 0) {
            birkin_g3_spawn_part_fx((BirkinG3Work *)work, G3_PART_CLAW_R_START, 1);
            birkin_g3_spawn_part_fx((BirkinG3Work *)work, G3_PART_CLAW_R_END, 1);
            work->phase_b--;
        }
        break;
    }
}

s32 birkin_g3_check_leap_zone(BirkinG3Work *work, s32 is_low_hp) {

    s8 *zone_mat;
    s32 pl_zone;
    s32 self_zone;

    pl_zone = blk_path_find_zone_at_pos(((BirkinG3LeapZoneGameState *)g_game_state)->player_pos_x_lo, ((BirkinG3LeapZoneGameState *)g_game_state)->player_pos_z_lo) & BYTE_MASK;
    self_zone = blk_path_find_zone_at_pos(work->pos_x_lo, work->pos_z_lo) & BYTE_MASK;
    if (is_low_hp == 0) {
        zone_mat = k_birkin_g3_leap_zone_mat_a;
    } else {
        zone_mat = k_birkin_g3_leap_zone_mat_b;
    }
    return (zone_mat + (self_zone * G3_LEAP_ZONE_STRIDE))[pl_zone];
}

void birkin_g3_try_leap_attack(BirkinG3Work *work) {

    u32 hp_thresh;

    if (((BirkinG3TryLeapGameState *)g_game_state)->player_life >= 0) {
        hp_thresh = G3_LOW_HP_THRESH_NORMAL;
        if (((BirkinG3TryLeapGameState *)g_game_state)->player_flags & G3_DIFFICULTY_EASY_BIT) {
            hp_thresh = G3_LOW_HP_THRESH_EASY;
        }
        if ((work->sub.leap_cooldown == 0) && (birkin_g3_check_leap_zone(work, (u32)work->life < hp_thresh) == 0) && ((G3_RAND_MASK_LEAP_START >> (actor_rand_u8() & BIT_MASK_4)) & 1)) {
            work->state.b.sub_s = 7;
            work->state.h.step_half = 0;
        }
    }
}

void birkin_g3_stagger_flinch(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    BirkinG3SubState *sub = &work->sub;
    switch (work->state.b.step) {
    case BIRKIN_G3_STAGGER_INIT:
        work->state.b.step = 1;
        work->anim_state = G3_ANIM_STAGGER;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        sndmgr_queue_actor_sfx(G3_SFX_ROAR_A, work);
        return;
    case BIRKIN_G3_STAGGER_RECOIL:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        if (F5_PTR_GET(work->anim_flags_ptr, BirkinG3AnimFlags)->w & G3_ANIM_EVT_ACTION) {
            work->status_flags &= BIT_MASK_7;
            if (birkin_g3_check_leap_zone(work, 1) == 0) {
                sub->hit_fx_type = 0;
                work->state.word = G3_RTN_LEAP_ATTACK;
            } else {
                work->state.hu.step_half_u = G3_STEP_PACK_2;
            }
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    case BIRKIN_G3_STAGGER_RECOVER:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
            work->state.word = RE2_RTN_MOVE_2;
            sub->hit_fx_type = 0;
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    }
}

void birkin_g3_enrage_roar(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    BirkinG3SubState *sub = &work->sub;

    if (work->state.b.step == 0) {
        work->state.b.step = 1U;
        work->sub.combo_flag = 2;
        work->anim_state = G3_ANIM_ROAR;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        sndmgr_queue_actor_sfx(G3_SFX_ROAR_B, work);
        return;
    }
    actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
    if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
        work->state.word = RE2_RTN_MOVE_2;
        work->status_flags &= BIT_MASK_7;
        sub->hit_fx_type = 0;
    }
    actor_apply_local_vel_xz(work, 0);
}

void birkin_g3_damage_dispatch(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {
    if (work->state.b.step == 0) {
        birkin_g3_damage_process((BirkinG3DamageWork *)work, anim_bank_a, anim_bank_b);
    } else {
        birkin_g3_damage_recover(work, anim_bank_a, anim_bank_b);
    }
    birkin_g3_update_screen_shake(work);
}

void birkin_g3_damage_process(BirkinG3DamageWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    SVECTOR sv;
    BirkinG3DamageSub *sub = &work->extra;

    F5_FPTR_GET(k_birkin_g3_hit_fx_weapon_tbl[work->state.b.b1 - 1], BirkinG3HitFxWeaponFn)(work, anim_bank_a, anim_bank_b);
    sub->blood_spray_state = 2;
    sub->blood_spray_timer = 0;
    if (work->state.b.b1 != WPN_FLAMETHROWER) {
        sndmgr_queue_actor_sfx(2, work);
    }
    if (work->state.b.b1 != WPN_KNIFE) {
        u8 a = k_birkin_g3_hit_zone_part_tbl[(u8)(work->hit_zone % 3)];
        u8 b = k_birkin_g3_weapon_fx_type_tbl[work->state.b.b1 - 1];
        sv.vx = G3_HIT_FX_OFS_FRONT;
        sv.vy = 0;
        sv.vz = 0;
        birkin_g3_spawn_part_fx_offset((BirkinG3PartFxOffsetWork *)work, a, b, &sv);
        sv.vx = G3_HIT_FX_OFS_BACK;
        birkin_g3_spawn_part_fx_offset((BirkinG3PartFxOffsetWork *)work, a, b, &sv);
    }
    if (((BirkinG3DamageGameState *)g_game_state)->player_life < G3_PL_DANGER_HP) {
        work->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + RE2_RTN_MOVE_0;
        birkin_g3_ai_dispatch((BirkinG3Work *)work, anim_bank_a, anim_bank_b);
        return;
    }
    if (sub->fall_phase != 0) {
        work->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + RE2_RTN_MOVE_0;
        birkin_g3_ai_dispatch((BirkinG3Work *)work, anim_bank_a, anim_bank_b);
        return;
    }
    if (sub->hit_fx_type != 0) {
        work->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + RE2_RTN_MOVE_0;
        birkin_g3_ai_dispatch((BirkinG3Work *)work, anim_bank_a, anim_bank_b);
        return;
    }
    {
        s32 thresh = (((BirkinG3DamageGameState *)g_game_state)->player_flags & G3_DIFFICULTY_EASY_BIT) ? G3_PHASE2_HP_EASY : G3_PHASE2_HP_NORMAL;
        if (work->life >= thresh) {
            sub->flinch_meter -= k_birkin_g3_stagger_dmg_hi_hp[work->state.b.b1 - 1];
            if (sub->flinch_meter <= 0) {
                work->extra.turn_trigger_flag = 0;
                sub->flinch_meter = G3_FLINCH_METER_MAX;
                sub->hit_fx_type = 1;
                work->state.w = G3_RTN_STAGGER_FLINCH;
                work->vel_x = sub->saved_vel_x;
                work->vel_y = sub->saved_vel_y;
                work->vel_z = sub->saved_vel_z;
                sub->saved_sub = work->state.b.b1;
                sub->saved_phase = work->state.b.b2;
                sub->saved_step = work->state.b.b3;
                return;
            }
            work->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + RE2_RTN_MOVE_0;
            birkin_g3_ai_dispatch((BirkinG3Work *)work, anim_bank_a, anim_bank_b);
            return;
        } else {
            sub->flinch_meter -= k_birkin_g3_stagger_dmg_lo_hp[work->state.b.b1 - 1];
            if (sub->flinch_meter <= 0) {
                work->extra.turn_trigger_flag = 0;
                sub->flinch_meter = G3_FLINCH_METER_MAX;
                if (work->extra.combo_flag == 0) {
                    sub->hit_fx_type = 1;
                    work->state.w = G3_RTN_ENRAGE_ROAR;
                    work->vel_x = sub->saved_vel_x;
                    work->vel_y = sub->saved_vel_y;
                    work->vel_z = sub->saved_vel_z;
                    sub->saved_sub = work->state.b.b1;
                    sub->saved_phase = work->state.b.b2;
                    sub->saved_step = work->state.b.b3;
                    return;
                }
            }
            work->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + RE2_RTN_MOVE_0;
            birkin_g3_ai_dispatch((BirkinG3Work *)work, anim_bank_a, anim_bank_b);
            return;
        }
    }
}

s32 birkin_g3_damage_recover(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    BirkinG3SubState *sub = &work->sub;

    actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
    if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
        work->state.word = RE2_RTN_MOVE_2;
        work->status_flags &= BIT_MASK_7;
        sub->saved_sub = work->state.h.sub_u;
        sub->saved_phase = work->state.b.step;
        sub->saved_step = work->state.b.sub_step;
    }
    actor_apply_local_vel_xz(work, 0);
}

void birkin_g3_hit_fx_noop(void) {

}

void birkin_g3_hit_fx_shotgun(BirkinG3Work *work) {
    work->sub.shotgun_blood_flag = 1;
}

void birkin_g3_hit_fx_bullet(BirkinG3Work *work) {

    u8 *p = k_birkin_g3_fx_part_id_tbl;
    u32 r = actor_rand_u8() & 3;
    u32 idx = ((u8)(work->hit_zone % 3) * 4) + r;
    birkin_g3_spawn_part_fx(
        work,
        p[idx],
        k_birkin_g3_weapon_fx_type_tbl[work->state.h.sub_u - 1]
    );
}

void birkin_g3_hit_fx_heavy(BirkinG3Work *work) {

    s32 part_group;
    u32 i;
    u32 count;
    u8 hit_sub;

    hit_sub = work->state.h.sub_u;
    if (hit_sub == WPN_FLAMETHROWER) {
        if (work->sub.grab_cooldown == 0) {
            work->sub.grab_cooldown = G3_COOLDOWN_SHORT_U;
            goto spawn_heavy_fx;
        }
    } else {
spawn_heavy_fx:
        part_group = (((work->hit_zone % 3) & BYTE_MASK) != 0) * 4;
        if ((hit_sub == WPN_GRENADE_FLAME) || (count = 3, (hit_sub == WPN_FLAMETHROWER))) {
            count = 6;
        }
        i = 0;
        if (count != 0) {
            do {
                i += 1;
                birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[(part_group + (actor_rand_u8() & BYTE_MASK)) & 7], 2);
            } while (i < count);
        }
    }
}

void birkin_g3_hit_fx_acid(BirkinG3Work *work) {

    s32 part_group;
    u32 i;

    part_group = (((work->hit_zone % 3) & BYTE_MASK) != 0) * 4;
    if (work->state.b.routine == RE2_ROUTINE_DAMAGE) {
        for (i = 0; i < 3U; i++) {
            birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[part_group + (actor_rand_u8() & 7)], 4);
        }
    } else {
        for (i = 0; i < 4U; i++) {
            birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[part_group + (actor_rand_u8() & 7)], 5);
        }
    }
}

void birkin_g3_hit_fx_rocket(BirkinG3Work *work) {

    if (work->state.b.routine == RE2_ROUTINE_DAMAGE) {
        work->sub.fx_burst_timer = G3_ROCKET_BURST_DMG_FRAMES;
        birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
        birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
    } else {
        work->sub.fx_burst_timer = G3_ROCKET_BURST_DIE_FRAMES;
        birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
        birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
        birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 8);
    }
}

void birkin_g3_update_blood_spray(BirkinG3BloodWork *work) {

    SVECTOR sv0;
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;
    s16 ang;

    switch (work->blood_part_a) {
    case BIRKIN_G3_BLOOD_IDLE:
        break;
    case BIRKIN_G3_BLOOD_START:
        work->blood_part_a = 2;
        work->blood_part_b = 0;
        work->blood_timer = actor_atan2_xz(work->pos_x.h.lo, work->pos_z.h.lo, ((BirkinG3BloodGameState *)g_game_state)->player_pos_x.h.lo, ((BirkinG3BloodGameState *)g_game_state)->player_pos_z.h.lo);
    case BIRKIN_G3_BLOOD_SPRAY:
        sv0.vx = 0;
        ang = work->blood_timer;
        sv0.vz = 0;
        sv0.vy = ang;
        gte_rot_matrix_yxz(&sv0, &mtx);
        sv0.vx = -(work->blood_part_b * G3_BLOOD_STEP_X);
        sv0.vy = G3_BLOOD_STEP_Y_BASE;
        gte_apply_matrix_sv_asm(&mtx, &sv0, &sv1);

        sv0.vx = -G3_BLOOD_STEP_X;
        sv0.vy = -G3_BLOOD_SPREAD_Y;
        sv0.vz = 0;
        if ((u8)(work->hit_zone % 3) == 0) {
            sv0.vy = G3_BLOOD_SPREAD_Y;
        }
        gte_apply_matrix_sv_asm(&mtx, &sv0, &sv2);

        {
            BirkinG3BloodPart *p = F5_PTR_GET(work->parts, BirkinG3BloodPart);
            sv0.vx = work->pos_x.h.lo + sv1.vx;
            sv0.vy = p[9].world_y_lo + sv1.vy;
            sv0.vz = work->pos_z.h.lo + sv1.vz;
        }
        esp_spawn_basic(((G3_BLOOD_ESP_BASE - (work->blood_part_b * G3_BLOOD_ESP_DEC_A)) - (actor_rand_u8() & BYTE_MASK)) | G3_BLOOD_ESP_FLAG_ALT, ang, &k_gte_identity_mtx, &sv0);
        work->blood_part_b++;

        sv0.vx = (sv2.vx + (work->pos_x.h.lo + sv1.vx)) - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        sv0.vz = (sv2.vz + (work->pos_z.h.lo + sv1.vz)) - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((G3_BLOOD_ESP_BASE - (work->blood_part_b * G3_BLOOD_ESP_DEC_A)) - (actor_rand_u8() & BYTE_MASK)), ang, &k_gte_identity_mtx, &sv0);
        }
        if (work->blood_part_b == 1) {
            s16 ang2 = ang + ANGLE_180;
            esp_spawn_basic(G3_BLOOD_ESP_BIG_A, ang2, &k_gte_identity_mtx, &sv0);
            esp_spawn_basic(G3_BLOOD_ESP_BIG_B, ang2, &k_gte_identity_mtx, &sv0);
        }
        work->blood_part_b++;

        sv0.vx = work->pos_x.h.lo + sv1.vx + (u16)sv2.vx * 2;
        sv0.vz = work->pos_z.h.lo + sv1.vz + (u16)sv2.vz * 2;
        esp_spawn_basic(((G3_BLOOD_ESP_BASE - (work->blood_part_b * G3_BLOOD_ESP_DEC_A)) - (actor_rand_u8() & BYTE_MASK)) | G3_BLOOD_ESP_FLAG_ALT, ang, &k_gte_identity_mtx, &sv0);
        work->blood_part_b++;

        sv0.vx = (work->pos_x.h.lo + sv1.vx + sv2.vx * 3) - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        sv0.vz = (work->pos_z.h.lo + sv1.vz + sv2.vz * 3) - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((G3_BLOOD_ESP_BASE - (work->blood_part_b * G3_BLOOD_ESP_DEC_A)) - (actor_rand_u8() & BYTE_MASK)), ang, &k_gte_identity_mtx, &sv0);
        }
        work->blood_part_b++;

        sv0.vx = work->pos_x.h.lo + sv1.vx + (u16)sv2.vx * 4;
        sv0.vz = work->pos_z.h.lo + sv1.vz + (u16)sv2.vz * 4;
        esp_spawn_basic(((G3_BLOOD_ESP_BASE - (work->blood_part_b * G3_BLOOD_ESP_DEC_A)) - (actor_rand_u8() & BYTE_MASK)) | G3_BLOOD_ESP_FLAG_ALT, ang, &k_gte_identity_mtx, &sv0);
        work->blood_part_b++;

        sv0.vx = (work->pos_x.h.lo + sv1.vx + sv2.vx * 5) - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        sv0.vz = (work->pos_z.h.lo + sv1.vz + sv2.vz * 5) - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((G3_BLOOD_ESP_BASE - (work->blood_part_b * G3_BLOOD_ESP_DEC_A)) - (actor_rand_u8() & BYTE_MASK)), ang, &k_gte_identity_mtx, &sv0);
        }
        work->blood_part_b++;

        sv0.vx = work->pos_x.h.lo + sv1.vx + sv2.vx * 6;
        sv0.vz = work->pos_z.h.lo + sv1.vz + sv2.vz * 6;
        esp_spawn_basic(((G3_BLOOD_ESP_BASE - (work->blood_part_b * G3_BLOOD_ESP_DEC_A)) - (actor_rand_u8() & BYTE_MASK)) | G3_BLOOD_ESP_FLAG_ALT, ang, &k_gte_identity_mtx, &sv0);
        work->blood_part_b++;

        sv0.vx = (work->pos_x.h.lo + sv1.vx + sv2.vx * 7) - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        sv0.vz = (work->pos_z.h.lo + sv1.vz + sv2.vz * 7) - ((actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((G3_BLOOD_ESP_BASE - (work->blood_part_b * G3_BLOOD_ESP_DEC_B)) - (actor_rand_u8() & BYTE_MASK)), ang, &k_gte_identity_mtx, &sv0);
        }
        if (work->blood_part_b++ >= G3_BLOOD_SPRAY_MAX_IDX) {
            work->blood_part_a = 0;
        }
        break;
    }
}

s32 birkin_g3_turn_toward_yaw(BirkinG3Work *work, s32 turn_step) {
    s16 diff;
    s32 abs_diff;
    s16 dir_diff;
    s32 abs_wrap;
    u16 cur_yaw;
    s32 cur;
    s32 step;

    cur_yaw = work->yaw;
    diff = work->sub.turn_val.u - (cur_yaw & ANGLE_MASK);
    dir_diff = diff;
    abs_diff = diff;
    if (diff < 0) {
        abs_diff = -diff;
    }
    step = (s16)turn_step;
    if (abs_diff >= step) {
        abs_wrap = diff;
        if (abs_wrap < 0) {
            abs_wrap = -abs_wrap;
        }
        if (abs_wrap >= ANGLE_180) {
            dir_diff = -diff;
        }
        cur = (s16)cur_yaw;
        if (dir_diff > 0) {
            work->yaw = cur + step;
        } else {
            work->yaw = cur - step;
        }
        return 0;
    }
    return 1;
}

#define ABS(x) ((x) < 0 ? -(x) : (x))
void birkin_g3_death_sequence(BirkinG3Actor *work, s32 anim_bank_a, s32 anim_bank_b) {


    switch (work->state.b.step) {
    case BIRKIN_G3_DEATH_INIT: {
        s32 idx;
        u16 val;
        work->state.b.step = 1;
        work->anim.word = G3_ANIM_STAGGER;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        idx = blk_path_find_zone_at_pos(work->pos_x_lo, work->pos_z_lo);
        val = k_birkin_g3_zone_turn_yaw_tbl[idx & BYTE_MASK];
        work->timer = G3_DEATH_TURN_TIMER;
        work->loop_cnt.u = 2;
        work->turn_val.u = val;
        work->side_flag = (val & G3_YAW_QUADRANT_MASK) != 0;
        F5_FPTR_GET(k_birkin_g3_hit_fx_weapon_tbl[(s32)work->state.h.sub_u - 1], BirkinG3HitFxWeaponFn)(work, anim_bank_a, anim_bank_b);
        work->fall_phase = 0;
        sndmgr_queue_actor_sfx(G3_SFX_ROAR_A, work);
        work->render_flags |= 1;
        break;
    }
    case BIRKIN_G3_DEATH_STAGGER:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
            work->state.b.step = 2;
            work->anim.word = G3_ANIM_DEATH_WALK;
            actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
            skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
            work->flags |= 4;
        } else {
            actor_apply_local_vel_xz(work, 0);
        }
        break;
    case BIRKIN_G3_DEATH_WALK_EDGE: {
        s32 diff, ad;
        birkin_g3_turn_toward_yaw((BirkinG3Work *)work, G3_TURN_RATE_UNSTUCK);
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        diff = work->turn_val.s - (work->yaw & ANGLE_MASK);
        if ((work->col_flags & 1) && (({ if (diff < 0) { if (((u32)diff << 1) & 1U) { s32 t0 = work->state.word; s32 t1 = work->header_08; s32 t2 = work->header_0C; s32 t3 = work->header_10; work->anim.word = diff + (t0 ^ t1) + (t2 ^ t3); } ad = -diff; } else { ad = diff; } ad; }) < ANGLE_90)) {
            work->state.b.step = 3;
            work->anim.word = G3_ANIM_DEATH_EDGE_ALIGN;
            actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
            skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
            sndmgr_queue_actor_sfx(G3_SFX_EDGE_GROAN, work);
        } else {
            actor_trigger_anim_sfx(work);
            actor_apply_local_vel_xz(work, 0);
        }
        break;
    }
    case BIRKIN_G3_DEATH_ALIGN_EDGE:
        birkin_g3_turn_toward_yaw((BirkinG3Work *)work, G3_TURN_RATE_WALK);
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        actor_apply_local_vel_xz(work, 0);
        if (*F5_PTR_GET(work->anim_flags_ptr, u32) & G3_ANIM_EVT_ACTION) {
            work->state.b.step = 4;
            work->anim.word = G3_ANIM_DEATH_THRASH;
        }
        break;
    case BIRKIN_G3_DEATH_THRASH:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
            work->anim.b.blend = BIT_MASK_4;
        }
        if (*F5_PTR_GET(work->anim_flags_ptr, u32) & G3_ANIM_EVT_ACTION) {
            if (--work->loop_cnt.s == 0) {
                work->state.b.step = 5;
                work->anim.word = G3_ANIM_DEATH_LEAP_START;
                work->flags |= G3_BE_FLAG_NO_HIT_COLLIDE;
            }
        }
        break;
    case BIRKIN_G3_DEATH_LEAP_START:
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        if (*F5_PTR_GET(work->anim_flags_ptr, u32) & G3_ANIM_EVT_ACTION) {
            work->state.b.step = 6;
            work->vel_z = G3_DEATH_LEAP_VEL_Z;
            work->vel_y = G3_DEATH_LEAP_VEL_Y;
            work->loop_cnt.u = 0;
            work->fall_phase = 1;
            work->flags |= G3_BE_FLAG_HIDDEN;
        }
        break;
    case BIRKIN_G3_DEATH_FALL_LEDGE: {
        s32 lim;
        if (work->loop_cnt.s == 0) {
            if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
                work->loop_cnt.u = 1;
            }
        }
        actor_apply_local_vel_yz(work, 0, 0);
        work->vel_y += G3_DEATH_GRAVITY;
        lim = (work->side_flag != 0) ? G3_DEATH_LEDGE_Y_ALT : G3_DEATH_LEDGE_Y_MAIN;
        if (work->vel_y > 0 && lim < work->pos_y) {
            work->state.b.step = 7;
            work->pos_y = lim;
            work->anim.word = G3_ANIM_DEATH_LEDGE_LAND;
            sndmgr_queue_actor_sfx((work->side_flag != 0) ? 9 : 8, work);
        }
        break;
    }
    case BIRKIN_G3_DEATH_LAND_LEDGE:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_LEDGE) != 0) {
            work->state.b.step = 8;
            work->vel_y = G3_DEATH_JUMP_VEL_Y;
            work->anim.word = G3_ANIM_DEATH_JUMP_OFF;
            sndmgr_queue_actor_sfx(6, work);
            actor_set_defeated_flag(work);
        }
        break;
    case BIRKIN_G3_DEATH_JUMP_OFF:
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_SLAM);
        actor_apply_local_vel_yz(work, 0, 0);
        work->vel_y += G3_DEATH_GRAVITY;
        if (work->vel_y >= 0) {
            work->state.b.step = 9;
            sndmgr_queue_actor_sfx(G3_SFX_ABYSS_FALL, work);
        }
        break;
    case BIRKIN_G3_DEATH_DESCENT_ANIM:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_SLAM) != 0) {
            work->state.b.step = BIRKIN_G3_DEATH_DROP_ABYSS;
        }
        break;
    case BIRKIN_G3_DEATH_DROP_ABYSS:
        work->pos_y -= G3_DEATH_ABYSS_SPEED;
        if (work->pos_y < G3_DEATH_ABYSS_END_Y) {
            work->state.b.step = BIRKIN_G3_DEATH_DONE;
        }
        break;
    case BIRKIN_G3_DEATH_DONE:
        work->state.b.step = G3_DEATH_STEP_END;
        break;
    }
    if (work->state.b.step < G3_DEATH_STEP_END_U) {
        if (work->fall_phase == 0) {
            if ((G3_RAND_MASK_DEATH_BLOOD >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                birkin_g3_spawn_part_fx((BirkinG3Work *)work, k_birkin_g3_hit_zone_part_tbl[work->hit_zone % 3U], 0);
            }
        } else if (work->pos_y >= G3_DEATH_BLOOD_MIN_Y && ((G3_RAND_MASK_GRAB_FX_B >> (actor_rand_u8() & BIT_MASK_4)) & 1)) {
            birkin_g3_spawn_part_fx((BirkinG3Work *)work, 1, 9);
            if ((G3_RAND_MASK_GRAB_FX_B >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                birkin_g3_spawn_part_fx((BirkinG3Work *)work, 2, 9);
            }
        }
    }
    birkin_g3_update_screen_shake((BirkinG3Work *)work);
}

void birkin_g3_event_dispatch(BirkinG3Work *work) {
    F5_FPTR_GET(k_birkin_g3_event_state_tbl[work->state.h.sub_u], BirkinG3StateFn)();
}

void birkin_g3_event_perch_wait(BirkinG3Work *work) {
    if (work->state.b.step == 0) {
        work->state.b.step = 1U;
        work->sub.eye_mode = 1;
        work->sub.eye_step = 1;
        work->anim_state = G3_ANIM_EVT_PERCH_POSE;
        work->cutscene_timer = 0;
        work->flags |= G3_BE_FLAG_HIDDEN;
        work->render_flags |= 1;
    }
    if (work->cutscene_step == 1) {
        work->state.b.sub_s = 1;
        work->state.h.step_half = 0;
    }
}

void birkin_g3_event_drop_in(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    s16 floor_y;

    switch (work->state.b.step) {
    case BIRKIN_G3_EVT_DROP_INIT:
        work->vel_y = G3_EVT_DROP_VEL_Y;
        work->state.b.step = 1;
        work->vel_z = 0;
        work->vel_x = 0;
        work->loop_cnt = 0;
        work->flags &= ~G3_BE_FLAG_HIDDEN;
    case BIRKIN_G3_EVT_DROP_FALL:
        actor_apply_local_vel_yz(work, 0, 0);
        if ((work->pos_y + G3_EVT_DROP_SFX_Y_OFS) >= work->floor_y && work->loop_cnt == 0) {
            sndmgr_queue_actor_sfx(8, work);
            work->loop_cnt = 1;
            work->sub.shake_bit = G3_SHAKE_BIT_HEAVY;
            work->sub.shake_timer = G3_EVT_DROP_SHAKE_DUR;
        }
        floor_y = work->floor_y;
        if ((work->pos_y + G3_LAND_SNAP_Y_TOL) >= floor_y) {
            work->state.b.step = 2;
            work->anim_state = G3_ANIM_EVT_DROP_LAND;
            work->pos_y = floor_y;
            skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        }
        break;
    case BIRKIN_G3_EVT_DROP_LAND:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
            work->state.b.step = 3;
            work->anim_state = G3_ANIM_FLAGS_BLEND;
        }
        break;
    case BIRKIN_G3_EVT_DROP_WAIT:
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        if (work->cutscene_step == 2) {
            work->state.b.sub_s = 2;
            work->state.hu.step_half_u = 0;
        }
        break;
    }
    birkin_g3_update_screen_shake(work);
}

void birkin_g3_event_slash(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    s32 part_id;
    s32 fx_part;
    if (work->state.b.step == 0) {
        work->state.b.step = 1;
        work->anim_state = G3_ANIM_SLASH_RIGHT;
        actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        work->loop_cnt = 0;
        return;
    }
    actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
    if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
        work->state.b.sub_s = 3;
        work->state.h.step_half = 0;
    }
    actor_apply_local_vel_xz(work, 0);
    actor_trigger_anim_sfx(work);
    if ((F5_PTR_GET(work->anim_flags_ptr, BirkinG3AnimFlags)->w & G3_ANIM_EVT_ACTION) && (work->state.b.sub_step == 0)) {
        work->state.b.sub_step = 1;
        sndmgr_queue_actor_sfx(3, work);
        work->loop_cnt = G3_ROCKET_BURST_DMG_FRAMES;
    }
    part_id = ((s16 *)k_birkin_g3_claw_hit_part_tbl)[0];
    fx_part = part_id + 1;
    if (work->loop_cnt != 0) {
        birkin_g3_spawn_part_fx(work, fx_part & BYTE_MASK, 1);
        birkin_g3_spawn_part_fx(work, (part_id + 3) & BYTE_MASK, 1);
        work->loop_cnt -= 1;
    }
    birkin_g3_update_screen_shake(work);
}

void birkin_g3_event_leap_away(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    switch (work->state.b.step) {                              
    case BIRKIN_G3_EVT_LEAP_INIT:
        work->anim_state = G3_ANIM_FLAGS_BLEND;
        work->state.b.step = 1U;
        work->vel_y = -G3_EVT_DROP_VEL_Y;
        
    case BIRKIN_G3_EVT_LEAP_WAIT:
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        if (work->cutscene_step == 3) {
            work->state.b.step = 2U;
            work->anim_state = G3_ANIM_LEAP_TAKEOFF;
        }
        break;
    case BIRKIN_G3_EVT_LEAP_TAKEOFF:
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        if (F5_PTR_GET(work->anim_flags_ptr, BirkinG3AnimFlags)->w & G3_ANIM_EVT_ACTION) {
            work->state.b.step = 3U;
            work->loop_cnt = 0;
            work->sub.fall_phase = 1;
            sndmgr_queue_actor_sfx(6, work);
        }
        break;
    case BIRKIN_G3_EVT_LEAP_ASCEND:
        actor_apply_local_vel_yz(work, 0, 0);
        if ((work->loop_cnt == 0) && (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL) != 0)) {
            work->loop_cnt = 1;
            work->flags |= G3_BE_FLAG_HIDDEN;
        }
        if (work->pos_y < G3_EVT_LEAP_END_Y) {
            work->state.b.sub_s = 4;
            work->state.hu.step_half_u = 0;
        }
        break;
    }
    birkin_g3_update_screen_shake(work);
}

void birkin_g3_event_idle_end(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    if (work->state.b.step == 0) {
        work->state.b.step = 1U;
        work->anim_state = G3_ANIM_FLAGS_BLEND;
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
    work->cutscene_timer = 1;
}

void birkin_g3_player_hit_dispatch(BirkinG3PlayerWork *pl, s32 anim_bank_a, s32 anim_bank_b) {
    F5_FPTR_GET(k_birkin_g3_pl_hit_state_tbl[pl->state.b.sub], k_birkin_g3_pl_hit_state_tbl_PcFn)(pl, anim_bank_b, anim_bank_a);
}

void birkin_g3_player_hit_knockback(BirkinG3KnockbackWork *pl) {

    s32 s2 = pl->anim_bank_a;
    s32 s1 = pl->anim_bank_b;
    s32 a0;

    switch (((u8 *)pl)[6]) {
    case BIRKIN_G3_PLHIT_INIT:
        ((u8 *)pl)[6] = 1;
        pl->vel_x = G3_PL_KB_INIT_VEL;
        a0 = ((u8 *)pl)[5];
        pl->vel_z = 0;
        pl->vel_y = 0;
        pl->shadow_flags |= 1;
        pl->anim_state = ((a0 + 3) << 24) + G3_ANIM_FLAGS_BLEND;
        if (a0 == 0) {
            pl->timer_a = ANGLE_180;
        } else {
            pl->timer_a = 0;
        }
        sndmgr_queue_sfx_3d((((a0 & 1) + 1) << 16) | G3_SFX_PL_HIT_BASE, &pl->pos_x);
    case BIRKIN_G3_PLHIT_SLIDE:
        if (skelanim_step_euler_keyframe(pl, F5_PTR(void, s2), F5_PTR(void, s1), G3_ANIM_SPEED_NORMAL) != 0) {
            pl->state = RE2_RTN_MOVE_0;
            pl->shadow_flags &= ~1;
            pl->damage_cnt &= ~G3_INVULN_LOCK_BIT;
        }
        actor_apply_local_vel_xz(pl, pl->timer_a - pl->rot_y);
        pl->vel_x -= G3_PL_KB_DECEL;
        if (pl->vel_x < 0) {
            pl->vel_x = 0;
        }
        break;
    }
}

void birkin_g3_player_hit_pinned(BirkinG3PlayerWork *pl) {

    s32 bank_a;
    s32 bank_b;
    s32 pin_idx;
    BirkinG3Work *owner;

    bank_a = pl->anim_bank_a;
    bank_b = pl->anim_bank_b;
    if (pl->state.b.step != 0) {
        if (skelanim_step_euler_keyframe(pl, F5_PTR(void, bank_a), F5_PTR(void, bank_b), G3_ANIM_SPEED_NORMAL) != 0) {
            pl->state.word = RE2_RTN_MOVE_0;
            pl->render_flags &= G3_RENDER_FLAG_LOCK_CLR;
            pl->status_flags &= BIT_MASK_7;
            return;
        }
    } else {
        pl->state.b.step = 1U;
        pl->render_flags |= 1;
        pl->anim_state = ((pl->state.b.sub + 1) << 24) + G3_ANIM_FLAGS_BLEND;
        skelanim_step_euler_keyframe(pl, F5_PTR(void, bank_a), F5_PTR(void, bank_b), G3_ANIM_SPEED_NORMAL);
        sndmgr_queue_sfx_3d(((pl->timer + 1) << 16) | G3_SFX_PL_HIT_BASE, &pl->pos_x);
    }
    owner = F5_PTR_GET(pl->target_actor, BirkinG3Work);
    pin_idx = (F5_PTR_GET(owner->anim_flags_ptr, BirkinG3AnimFlags)->w >> 20) & BIT_MASK_4;
    if (pin_idx != 0) {
        BirkinG3BodyPart *part = &F5_PTR_GET(owner->parts, BirkinG3BodyPart)[k_birkin_g3_pinned_part_tbl[pin_idx - 1]];
        pl->pos_x = part->pos_x.w;
        pl->pos_z = part->pos_z.w;
    }
}

void birkin_g3_player_dead_exec(BirkinG3PlayerWork *pl, s32 anim_bank_a, s32 anim_bank_b) {


    BirkinG3GrappleOwner *owner;
    u32 i;
    BirkinG3BodyPart *parts;
    BirkinG3BodyPart *part;
    owner = (BirkinG3GrappleOwner *)F5_PTR_GET(pl->target_actor, BirkinG3Work);
    switch (pl->state.b.sub) {
    case BIRKIN_G3_PLDEAD_INIT:
        pl->state.b.sub = 1;
        pl->life = -1;
        pl->render_flags |= 1;
        pl->anim_state = ((owner->anim_frame - 1) << 16) + G3_ANIM_ROAR;
        pad_rumble_add_small(8, 0);
        pad_rumble_add_large(G3_RUMBLE_KILL_L1_DUR, G3_RUMBLE_HIT_POWER, 4);
        pad_rumble_add_ramp(G3_RUMBLE_KILL_R1_DUR, G3_RUMBLE_HIT_POWER, G3_RUMBLE_KILL_R1_END, G3_RUMBLE_KILL_R1_DELAY);
        pad_rumble_add_small(3, G3_RUMBLE_KILL_S1_DELAY);
        pad_rumble_add_small(2, G3_RUMBLE_KILL_S2_DELAY);
        pad_rumble_add_small(3, G3_RUMBLE_KILL_S3_DELAY);
        pad_rumble_add_large(8, G3_RUMBLE_HIT_POWER, G3_RUMBLE_KILL_S3_DELAY);
        pad_rumble_add_large(G3_RUMBLE_KILL_R1_DUR, G3_RUMBLE_KILL_L2_POWER, G3_RUMBLE_KILL_L2_DELAY);
        pad_rumble_add_small(2, G3_RUMBLE_KILL_L2_DELAY);
        pad_rumble_add_small(2, G3_RUMBLE_KILL_S4_DELAY);
        pad_rumble_add_small(3, G3_RUMBLE_KILL_S5_DELAY);
        pad_rumble_add_small(3, G3_RUMBLE_KILL_S6_DELAY);
        pad_rumble_add_large(6, G3_RUMBLE_HIT_POWER, G3_RUMBLE_KILL_S6_DELAY);
        pad_rumble_add_small(2, G3_RUMBLE_KILL_S7_DELAY);
        pad_rumble_add_large(8, G3_RUMBLE_HIT_POWER, G3_RUMBLE_KILL_L3_DELAY);
        pad_rumble_add_ramp(G3_RUMBLE_KILL_R2_DUR, G3_RUMBLE_HIT_POWER, 0, G3_RUMBLE_KILL_R2_DELAY);
    case BIRKIN_G3_PLDEAD_PLAY:
        pl->yaw += ANGLE_180;
        actor_apply_grapple_offset(pl, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        pl->yaw -= ANGLE_180;
        pl->state.b.sub += skelanim_step_euler_keyframe(pl, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), G3_ANIM_SPEED_NORMAL);
        break;
    }
    if (F5_PTR_GET(pl->anim_flags_ptr, BirkinG3AnimFlags)->w & G3_ANIM_EVT_ACTION) {
        birkin_g3_spawn_part_fx((BirkinG3Work *)pl, 8, 0);
        parts = F5_PTR_GET(pl->parts, BirkinG3BodyPart);
        parts[8].flags &= ~1;
        if (pl->char_id & 1) {
            for (i = G3_PL_HEAD_EXTRA_PART_START; i < G3_PL_HEAD_EXTRA_PART_END_U; i++) {
                part = &F5_PTR_GET(pl->parts, BirkinG3BodyPart)[i];
                part->flags &= ~1;
            }
        }
        part = F5_PTR_GET(pl->parts, BirkinG3BodyPart);
        part->gib_param = G3_PL_GIB_PARAM;
        part->gib_tint = G3_PL_GIB_TINT;
        part->flags |= G3_PART_FLAG_GIB_ACTIVE;
        {
            BirkinG3BodyPart *p1 = F5_PTR_GET(pl->parts, BirkinG3BodyPart);
            part = &p1[9];
            p1[9].flags |= G3_PART_FLAG_GIB_ACTIVE;
            part->gib_param = G3_PL_GIB_PARAM;
            part->gib_tint = G3_PL_GIB_TINT;
        }
        {
            BirkinG3BodyPart *p2 = F5_PTR_GET(pl->parts, BirkinG3BodyPart);
            part = &p2[13];
            p2[13].flags |= G3_PART_FLAG_GIB_ACTIVE;
            part->gib_param = G3_PL_GIB_PARAM;
            part->gib_tint = G3_PL_GIB_TINT;
        }
    }
}

void birkin_g3_corpse_noop(void) {

}

void birkin_g3_eye_dispatch(BirkinG3Work *work, BirkinG3SubState *sub) {
    F5_FPTR_GET(k_birkin_g3_eye_state_tbl[sub->eye_mode], k_birkin_g3_eye_state_tbl_PcFn)((s32)F5_PTR_ADDR(work), sub);
}

void birkin_g3_eye_track_player(BirkinG3Work *work, BirkinG3SubState *sub) {


    switch (sub->eye_step) {
    case BIRKIN_G3_EYE_TRACK_INIT:
        sub->eye_step = 1;
        g_birkin_g3_eye_uv_target_x = -7;
    case BIRKIN_G3_EYE_TRACK_RIGHT:
        if (birkin_g3_eye_add_x(actor_rand_u8() & 3) > 0) {
            sub->eye_step = 2;
        }
        break;
    case BIRKIN_G3_EYE_TRACK_LEFT:
        if (birkin_g3_eye_add_x((s16)(-(actor_rand_u8() & 3))) < 0) {
            sub->eye_step = 3;
            sub->eye_timer = (actor_rand_u8() & 3) * G3_EYE_HOLD_STEP + 1;
        }
        break;
    case BIRKIN_G3_EYE_TRACK_HOLD:
        if (--sub->eye_timer == 0) {
            sub->eye_step = 1;
        }
        break;
    }
    if (actor_calc_turn_step_xz(work, ((BirkinG3EyeTrackGameState *)g_game_state)->player_pos_x, ((BirkinG3EyeTrackGameState *)g_game_state)->player_pos_z, 1) > 0) {
        birkin_g3_eye_add_y(2);
    } else {
        birkin_g3_eye_add_y(-2);
    }
}

void birkin_g3_eye_twitch_random(BirkinG3Work *work, BirkinG3SubState *sub) {

    s16 delta;
    s32 r;
    s32 axis_mask;

    if (sub->eye_timer == 0) {
        delta = (actor_rand_u8() & 7) - 3;
        r = actor_rand_u8() & 3;
        if ((((u32)r << 1) & 1U) != 0) {
            r = r + 1;
        }
        r &= BYTE_MASK;
        axis_mask = r;
        if (axis_mask & 1) {
            birkin_g3_eye_add_x(delta);
        }
        if (axis_mask & 2) {
            birkin_g3_eye_add_y(delta);
        }
        sub->eye_timer = sub->eye_step * (actor_rand_u8() & 7);
    } else {
        sub->eye_timer -= 1;
    }
}

s32 birkin_g3_eye_blink_lid(BirkinG3Work *work, BirkinG3SubState *sub) {
    u8 next_timer;
    BirkinG3BodyPart *part;

    switch (sub->eye_step) {                              
    case BIRKIN_G3_EYE_BLINK_INIT:
        sub->eye_step = 1U;
        sub->eye_timer = 0U;
        
    case BIRKIN_G3_EYE_BLINK_CLOSE:
        next_timer = sub->eye_timer + 1;
        sub->eye_timer = next_timer;
        if ((u32)next_timer >= 9U) {
            sub->eye_step = 2U;
            sub->eye_timer = 8U;
        }
        break;
    case BIRKIN_G3_EYE_BLINK_OPEN:
        next_timer = sub->eye_timer - 1;
        sub->eye_timer = next_timer;
        if (!next_timer) {
            sub->eye_mode = 0;
            sub->eye_step = 0U;
            sub->eye_timer = 0U;
        }
        break;
    }
    part = &F5_PTR_GET(work->parts, BirkinG3BodyPart)[G3_PART_EYE];
    F5_PTR_GET(part->morph_data, BirkinG3MorphData)->slots[0].weight = (s16)(sub->eye_timer << 9);
    morph_anim_eval_part_and_bones(work, part);
}

s32 birkin_g3_eye_add_x(s32 delta) {
    g_birkin_g3_eye_uv_target_x += delta;
    if (g_birkin_g3_eye_uv_target_x > 8) {
        g_birkin_g3_eye_uv_target_x = 8;
        return 1;
    }
    if (g_birkin_g3_eye_uv_target_x < -8) {
        g_birkin_g3_eye_uv_target_x = -8;
        return -1;
    }
    return 0;
}

s32 birkin_g3_eye_add_y(s32 delta) {
    s8 next_y;

    next_y = (u8) g_birkin_g3_eye_uv_target_y + delta;
    g_birkin_g3_eye_uv_target_y = next_y;
    if (next_y >= 9) {
        g_birkin_g3_eye_uv_target_y = 8;
        return 1;
    }
    if (next_y < -8) {
        g_birkin_g3_eye_uv_target_y = -8;
        return -1;
    }
    return 0;
}

void birkin_g3_update_chest_morph(BirkinG3Work *work, BirkinG3SubState *sub) {
    u16 next_phase;
    BirkinG3BodyPart *part;

    if (sub->chest_paused == 0) {
        switch (sub->chest_state) {                          
        case BIRKIN_G3_CHEST_INIT:
            sub->chest_state = 1U;
            sub->chest_phase = 0U;
            break;
        case BIRKIN_G3_CHEST_INFLATE:
            next_phase = sub->chest_phase + G3_CHEST_INFLATE_STEP;
            sub->chest_phase = next_phase;
            if ((s16)next_phase >= G3_CHEST_PHASE_OVER) {
                sub->chest_phase = G3_CHEST_PHASE_MAX_U;
                sub->chest_state = 2U;
            }
            break;
        case BIRKIN_G3_CHEST_DEFLATE:
            next_phase = sub->chest_phase - G3_CHEST_DEFLATE_STEP;
            sub->chest_phase = next_phase;
            if ((s16)next_phase < 0) {
                sub->chest_phase = 0U;
                sub->chest_state = 1U;
            }
            break;
        }
        part = &F5_PTR_GET(work->parts, BirkinG3BodyPart)[2];
        if ((s16)sub->chest_phase < FX_ONE) {
            F5_PTR_GET(part->morph_data, BirkinG3MorphData)->slots[1].weight = 0;
            F5_PTR_GET(part->morph_data, BirkinG3MorphData)->slots[2].weight = (s16)(FX_ONE - sub->chest_phase);
        } else {
            F5_PTR_GET(part->morph_data, BirkinG3MorphData)->slots[1].weight = (s16)(sub->chest_phase - FX_ONE);
            F5_PTR_GET(part->morph_data, BirkinG3MorphData)->slots[2].weight = 0;
        }
        morph_anim_eval_part_and_bones(work, part);
    }
}

void birkin_g3_spawn_part_fx(BirkinG3Work *work, s32 part_idx, u8 fx_idx) {

    SVECTOR sv;
    s32 yaw_to_pl;
    u32 fx_flags;
    u32 hi;
    BirkinG3BodyPart *part;
    BirkinG3PartFxEntry *entry;

    entry = &((BirkinG3PartFxEntry *)k_birkin_g3_esp_def_tbl)[fx_idx];
    yaw_to_pl = (s16)actor_atan2_xz(work->pos_x_lo, work->pos_z_lo, ((BirkinG3PartFxPlayer *)g_player_actor)->pos_x_lo, ((BirkinG3PartFxPlayer *)g_player_actor)->pos_z_lo);
    part = &F5_PTR_GET(work->parts, BirkinG3BodyPart)[part_idx & BYTE_MASK];
    fx_flags = entry->b0;
    hi = fx_flags & BIT_MASK_7;
    if (!(fx_flags & S8_SIGN_BIT)) {
        sv.vx = part->pos_x.s.lo;
        sv.vy = part->pos_y.s.lo;
        sv.vz = part->pos_z.s.lo;
        esp_spawn_basic((hi << 24) | ((entry->b1 + entry->h2) << 16) | entry->h4, yaw_to_pl, &k_gte_identity_mtx, &sv);
    } else {
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = G3_HIT_FX_OFS_FRONT;
        esp_spawn_basic((hi << 24) | ((entry->b1 + entry->h2) << 16) | entry->h4, yaw_to_pl, part->mtx, &sv);
    }
}

void birkin_g3_spawn_part_fx_offset(BirkinG3PartFxOffsetWork *work, u8 part_idx, u8 fx_idx, SVECTOR *offset) {

    SVECTOR sv;
    BirkinG3PartFxOffsetEntry *e;
    s32 ang;
    BirkinG3PartFxOffsetPart *p;
    u8 fx_flags;
    s32 id;

    e = &((BirkinG3PartFxOffsetEntry *)k_birkin_g3_esp_def_tbl)[fx_idx];
    ang = (s16)actor_atan2_xz(work->x, work->z, ((BirkinG3PartFxOffsetWork *)g_player_actor)->x, ((BirkinG3PartFxOffsetWork *)g_player_actor)->z);
    p = &F5_PTR_GET(work->parts, BirkinG3PartFxOffsetPart)[part_idx];
    fx_flags = e->a;
    id = fx_flags & BIT_MASK_7;
    if (!(fx_flags & S8_SIGN_BIT)) {
        sv.vx = p->world_x_lo + offset->vx;
        sv.vy = p->world_y_lo + offset->vy;
        sv.vz = p->world_z_lo + offset->vz;
        esp_spawn_basic((id << 24) | ((e->b + e->c) << 16) | e->d, ang, &k_gte_identity_mtx, &sv);
    } else {
        esp_spawn_basic((id << 24) | ((e->b + e->c) << 16) | e->d, ang, p->world_mtx, offset);
    }
}

void birkin_g3_set_player_damage(s32 hit_dir) {

    BirkinG3PlayerStateWork *p = (BirkinG3PlayerStateWork *)g_player_actor;
    p->routine = RE2_ROUTINE_DAMAGE;
    p->sub = (s8)(hit_dir + 2);
    p->phase = 0;
    p->step = 0;
}

void birkin_g3_set_player_special_hit(BirkinG3SpecialSourceWork *work, s32 base_sub, s32 hemi_dir) {

    s32 x;
    F5_PTR_SET(((BirkinG3PlayerSpecialWork *)g_player_actor)->target_actor, void, work);
    x = work->grapple_anim_a;
    ((BirkinG3PlayerSpecialWork *)g_player_actor)->state = G3_PL_RTN_SPECIAL_HIT;
    ((BirkinG3PlayerSpecialWork *)g_player_actor)->grapple_anim_a = x;
    ((BirkinG3PlayerSpecialWork *)g_player_actor)->grapple_anim_b = work->grapple_anim_b;
    ((u8 *)(BirkinG3PlayerSpecialWork *)g_player_actor)[5] = base_sub + hemi_dir;
}

void birkin_g3_set_player_dead(void) {

    BirkinG3PlayerStateWork *p = (BirkinG3PlayerStateWork *)g_player_actor;
    p->routine = RE2_ROUTINE_DEAD;
    p->sub = 0;
    p->phase = 0;
    p->step = 0;
}

s32 birkin_g3_check_claw_hit(BirkinG3ClawHitWork *work, s32 attack_idx) {

    BirkinG3ClawHitWork *pl;
    BirkinG3ClawHitPart *p;
    s32 idx;
    s32 dy;

    pl = (BirkinG3ClawHitWork *)g_player_actor;
    idx = attack_idx * 2;
    p = &F5_PTR_GET(work->parts, BirkinG3ClawHitPart)[k_birkin_g3_claw_hit_part_tbl[idx]];
    if (!(pl->damage_cnt & G3_INVULN_LOCK_BIT) && pl->life >= 0) {
        if (actor_within_xz_dist(&pl->pos_x, &p->world_x, k_birkin_g3_claw_hit_part_tbl[idx + 1])) {
            dy = work->pos_y - p->world_y;
            if (dy < 0) {
                dy = -dy;
            }
            if (dy < G3_CLAW_HIT_MAX_DY) {
                return 1;
            }
        }
    }
    return 0;
}

s32 birkin_g3_apply_slash_hit(BirkinG3Work *work, s32 attack_idx) {


    BirkinG3BodyPart *part;

    if (birkin_g3_check_claw_hit((BirkinG3ClawHitWork *)work, attack_idx) != 0) {
        if (pl_apply_damage(G3_DMG_HEAVY, 0) != 2) {
            part = &F5_PTR_GET(work->parts, BirkinG3BodyPart)[3];
            ((BirkinG3SlashHitWork *)g_player_actor)->timer_a = actor_atan2_xz(part->pos_x.s.lo, part->pos_z.s.lo, ((BirkinG3SlashHitWork *)g_player_actor)->pos_x_lo, ((BirkinG3SlashHitWork *)g_player_actor)->pos_z_lo);
            if (work->sub.fall_phase == 0) {
                birkin_g3_set_player_special_hit((BirkinG3SpecialSourceWork *)work, 0, actor_same_facing_hemi(work, (BirkinG3SlashHitWork *)g_player_actor) & BYTE_MASK);
            } else {
                birkin_g3_set_player_damage(actor_same_facing_hemi(work, (BirkinG3SlashHitWork *)g_player_actor) & BYTE_MASK);
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_large(8, G3_RUMBLE_HIT_POWER, 4);
            return 1;
        }
        birkin_g3_set_player_dead();
        return -1;
    }
    return 0;
}

s32 birkin_g3_apply_combo_hit(void *work, s32 attack_idx) {

    if (birkin_g3_check_claw_hit(work, attack_idx) != 0) {
        if (pl_apply_damage((attack_idx & 2) ? G3_DMG_LIGHT : G3_DMG_HEAVY, 0) != 2) {
            BirkinG3ComboHitPlayer *p = (BirkinG3ComboHitPlayer *)g_player_actor;
            if (attack_idx != 0) {
                birkin_g3_set_player_special_hit(work, 2, actor_same_facing_hemi(work, p) & BYTE_MASK);
            } else {
                birkin_g3_set_player_damage((actor_same_facing_hemi(work, p) + 2) & BYTE_MASK);
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_large(8, G3_RUMBLE_HIT_POWER, 4);
            p->timer_a = attack_idx & 1;
            return 1;
        }
        birkin_g3_set_player_dead();
        return -1;
    }
    return 0;
}

s32 birkin_g3_check_part_wall(BirkinG3Work *work, s32 part_idx, s32 radius) {
    return sca_check_actor_collision(&F5_PTR_GET(work->parts, BirkinG3BodyPart)[part_idx].pos_x.w, radius, 1 << work->floor_no, G3_BG_COL_RADIUS);
}

void birkin_g3_update_eye_uv(s32 work, s32 eye_part) {

    s16 tmp1 = g_birkin_g3_eye_uv_acc_x;
    s16 tmp2 = g_birkin_g3_eye_uv_acc_y;
    BirkinG3EyeUvPolyIds a3 = k_birkin_g3_eye_uv_poly_ids;
    BirkinG3EyePolyIds a15 = k_birkin_g3_eye_poly_ids;
    s32 v;

    if (g_birkin_g3_eye_uv_x > g_birkin_g3_eye_uv_target_x) {
        g_birkin_g3_eye_uv_acc_x = -1;
    }
    if (g_birkin_g3_eye_uv_x < g_birkin_g3_eye_uv_target_x) {
        g_birkin_g3_eye_uv_acc_x = 1;
    }
    if (g_birkin_g3_eye_uv_y > g_birkin_g3_eye_uv_target_y) {
        g_birkin_g3_eye_uv_acc_y = -1;
    }
    if (g_birkin_g3_eye_uv_y < g_birkin_g3_eye_uv_target_y) {
        g_birkin_g3_eye_uv_acc_y = 1;
    }
    if (-g_birkin_g3_eye_uv_acc_x == tmp1) {
        g_birkin_g3_eye_uv_vel_x = (g_birkin_g3_eye_uv_vel_x * 2) / 3;
    }
    if (-g_birkin_g3_eye_uv_acc_y == tmp2) {
        g_birkin_g3_eye_uv_vel_y = (g_birkin_g3_eye_uv_vel_y * 2) / 3;
    }
    if (g_birkin_g3_eye_uv_x == g_birkin_g3_eye_uv_target_x) {
        v = g_birkin_g3_eye_uv_vel_x;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_birkin_g3_eye_uv_x = g_birkin_g3_eye_uv_target_x;
            g_birkin_g3_eye_uv_acc_x = 0;
            g_birkin_g3_eye_uv_vel_x = 0;
        }
    }
    if (g_birkin_g3_eye_uv_y == g_birkin_g3_eye_uv_target_y) {
        v = g_birkin_g3_eye_uv_vel_y;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_birkin_g3_eye_uv_y = g_birkin_g3_eye_uv_target_y;
            g_birkin_g3_eye_uv_acc_y = 0;
            g_birkin_g3_eye_uv_vel_y = 0;
        }
    }
    tmp1 = g_birkin_g3_eye_uv_x;
    tmp2 = g_birkin_g3_eye_uv_y;
    g_birkin_g3_eye_uv_vel_x += g_birkin_g3_eye_uv_acc_x;
    g_birkin_g3_eye_uv_vel_y += g_birkin_g3_eye_uv_acc_y;
    g_birkin_g3_eye_uv_x += (s8)g_birkin_g3_eye_uv_vel_x;
    g_birkin_g3_eye_uv_y += (s8)g_birkin_g3_eye_uv_vel_y;
    if (g_birkin_g3_eye_uv_x >= 9) {
        g_birkin_g3_eye_uv_x = 8;
    }
    if (g_birkin_g3_eye_uv_x < -8) {
        g_birkin_g3_eye_uv_x = -8;
    }
    if (g_birkin_g3_eye_uv_y >= 9) {
        g_birkin_g3_eye_uv_y = 8;
    }
    if (g_birkin_g3_eye_uv_y < -8) {
        g_birkin_g3_eye_uv_y = -8;
    }
    {
        s16 dx = g_birkin_g3_eye_uv_x - tmp1;
        s16 dy = g_birkin_g3_eye_uv_y - tmp2;
        actor_scroll_part_tex_uv(F5_PTR(void, eye_part), dy, dx, g_em_eyeball_tex_slot);
    }
}

s32 birkin_g3_set_part_morph(BirkinG3Work *work, s32 part_idx, s32 slot_idx, s32 weight) {
    BirkinG3BodyPart *part = &F5_PTR_GET(work->parts, BirkinG3BodyPart)[part_idx];

    ((BirkinG3MorphData *)(slot_idx + (BirkinG3MorphSlot *)F5_PTR_GET(part->morph_data, BirkinG3MorphData)))->slots[0].weight = (s16)weight;
    morph_anim_eval_part_and_bones(work, part);
}

void birkin_g3_update_screen_shake(BirkinG3Work *work) {

    u8 next_timer;
    BirkinG3SubState *sub = &work->sub;

    if (sub->shake_timer != 0) {
        ((BirkinG3ShakeGameState *)g_game_state)->sys_flags_a |= (S32_SIGN_BIT_U >> sub->shake_bit);
        next_timer = sub->shake_timer - 1;
        sub->shake_timer = next_timer;
        if (!next_timer) {
            ((BirkinG3ShakeGameState *)g_game_state)->sys_flags_a &= ~8;
            ((BirkinG3ShakeGameState *)g_game_state)->sys_flags_a &= ~4;
        }
    }
}
