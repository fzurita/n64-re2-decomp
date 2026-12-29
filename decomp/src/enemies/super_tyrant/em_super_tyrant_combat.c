/* enemies/super_tyrant/em_super_tyrant_combat.c (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_enums.h"
#include "re2_constants.h"

/* Super Tyrant packed actor routine states */
#define ST_RTN_VICTORY_WALK        0x01060000
#define ST_RTN_FINISHER_ALIGN      0x01070000
#define ST_PL_RTN_IMPALED          0x05000000

/* Super Tyrant AI / actor / game-state bitflags */
#define ST_AI_FLG_CHARGING         0x0001
#define ST_AI_FLG_ROCKET_DEAD      0x0004
#define ST_AI_FLG_FINISHER_KILL    0x0008
#define ST_BE_FLG_CUTSCENE_LOCK    0x000A
#define ST_BE_FLG_HIDE_BODY        0x0400
#define ST_PL_BE_FLG_ROCKET_CUT    0x00080400
#define ST_ATTR_FLG_HIDDEN         0x4000
#define ST_ATTR_FLG_HIDDEN_CLEAR   0xBFFF
#define ST_HIT_FLG_HEAVY_ZONE      0x0020
#define ST_MOVE_FLG_KNOCKBACK      0x12
#define ST_MOVE_FLG_KNOCKBACK_CLR  0xED
#define ST_SYS_FLG_FINISHER_LOCK   0x04000100
#define ST_STOP_FLG_PLAYER_LOCK    0x01000000
#define ST_STOP_FLG_PLAYER_LOCK_U  0x01000000U
#define ST_STOP_FLG_ROCKET_SLOWMO  0x10000000
#define ST_STATUS_FLG_FLASH        0x0004
#define ST_STATUS_FLG_HIDE_HUD     0x0010
#define ST_STATUS_FLG_GIB_BURST    0x0020
#define ST_STATUS_FLG_CUTSCENE_CAM 0x0100
#define ST_CUT_FLG_ROCKET_AIM      0x0100
#define ST_CUT_FLG_ROCKET_WAIT     0x0140

/* Skeleton / part indices */
#define ST_PART_ROOT               0
#define ST_PART_TORSO              3
#define ST_PART_SHOULDER           5
#define ST_PART_UPPER_ARM          7
#define ST_PART_R_CLAW_BASE        8
#define ST_PART_R_CLAW_MID         9
#define ST_PART_R_CLAW_TIP         10
#define ST_PART_R_CLAW_END         11
#define ST_PART_HEAD               13
#define ST_PART_L_CLAW_TIP         16
#define ST_PART_CHEST_GIB          20

/* Animation / skeletal step & turning constants */
#define ST_ANIM_FLAGS_FULL         0x0F
#define ST_ANIM_INTRO_RISE         10
#define ST_INTRO_RISE_PAUSE_FRAME  16
#define ST_SKEL_STEP_BLEND_QUARTER 0x00010400
#define ST_TURN_RATE_FAST          0x40
#define ST_TURN_RATE_MED           0x20
#define ST_TURN_RATE_SLOW          0x10
#define ST_TURN_RATE_FINE          8

/* Double-slash & charge-dash combat parameters */
#define ST_DSLASH_HIT_START_FRAME  15
#define ST_DSLASH_HIT_END_FRAME    19
#define ST_DSLASH_CLAW_RADIUS      170
#define ST_DSLASH_DAMAGE           25
#define ST_DSLASH_COOLDOWN         48
#define ST_DSLASH_CANCEL_HP_MIN    80
#define ST_DSLASH_CANCEL_FRAME_MIN 10
#define ST_DSLASH_CANCEL_DIST_MIN  0x0B55U
#define ST_DSLASH_TURN_FRAME       30

#define ST_DASH_TURN_STOP_DIST     700
#define ST_DASH_SWING_FRAME        27
#define ST_DASH_HIT_END_FRAME      33
#define ST_DASH_SPARK_FRAME_START  22
#define ST_DASH_SPARK_FRAME_END    25
#define ST_DASH_CLAW_RADIUS        400
#define ST_DASH_DAMAGE             30
#define ST_DASH_FAST_TURN_END      20

/* Impale & finisher alignment parameters */
#define ST_IMPALE_HIT_END_FRAME    10
#define ST_IMPALE_CLAW_RADIUS      200
#define ST_IMPALE_DAMAGE           10
#define ST_IMPALE_MISS_FRAME       15
#define ST_IMPALE_MISS_COOLDOWN    30
#define ST_IMPALE_PULL_SPEED       200
#define ST_IMPALE_LIFT_TRIG_FRAME  41
#define ST_IMPALE_LIFT_START_FRAME 10
#define ST_IMPALE_SKEWER_FRAME     11
#define ST_IMPALE_OFS_START_FRAME  12U
#define ST_CLAW_BLOOD_TINT_R       0xD0
#define ST_CLAW_BLOOD_TINT_G       0x50
#define ST_CLAW_BLOOD_TINT_B       0x50
#define ST_FINISHER_PULL_SPEED     400
#define ST_FINISHER_HOLD_FRAMES    15

/* Hit blood ESP scale/variant parameters */
#define ST_BLOOD_FX_HANDGUN        0x2000
#define ST_BLOOD_FX_SHOTGUN_A      0x2400
#define ST_BLOOD_FX_SHOTGUN_B      0x2300
#define ST_BLOOD_FX_SHOTGUN_EX_A   0x2600
#define ST_BLOOD_FX_SHOTGUN_EX_B   0x2500
#define ST_BLOOD_FX_EXPLOSIVE      0x1100

/* Rumble ramp parameters (duration, start, end, delay) */
#define ST_RUMBLE_SLASH_DUR        18
#define ST_RUMBLE_SLASH_AMP        200
#define ST_RUMBLE_DASH_AMP         220
#define ST_RUMBLE_HIT_DECAY        40
#define ST_RUMBLE_IMPALE_GRAB_DUR  12
#define ST_RUMBLE_IMPALE_GRAB_AMP  180
#define ST_RUMBLE_LIFT_DUR_A       30
#define ST_RUMBLE_LIFT_AMP_A       240
#define ST_RUMBLE_LIFT_END_A       120
#define ST_RUMBLE_LIFT_DUR_B       50
#define ST_RUMBLE_LIFT_AMP_B       120
#define ST_RUMBLE_LIFT_DELAY_B     30
#define ST_RUMBLE_LIFT_DUR_C       20
#define ST_RUMBLE_LIFT_END_C       100
#define ST_RUMBLE_LIFT_DELAY_C     96
#define ST_RUMBLE_LIFT_DUR_D       17
#define ST_RUMBLE_LIFT_AMP_D       180
#define ST_RUMBLE_LIFT_END_D       50
#define ST_RUMBLE_LIFT_DELAY_D     116
#define ST_RUMBLE_ROCKET_DUR       60
#define ST_RUMBLE_ROCKET_AMP       250

/* Rocket death cutscene coordinates, camera cuts, timers, ESP & SFX IDs */
#define ST_ROCKET_TYRANT_X         (-0x38D3)
#define ST_ROCKET_TYRANT_Z         (-0x392C)
#define ST_ROCKET_TYRANT_YAW       0x0598
#define ST_ROCKET_TYRANT_ANIM      0x050A0000
#define ST_ROCKET_PLAYER_X         (-0x4A51)
#define ST_ROCKET_PLAYER_Y         200
#define ST_ROCKET_PLAYER_Z         (-0x517D)
#define ST_ROCKET_PLAYER_YAW       0x1151
#define ST_CAM_ROCKET_INIT         11
#define ST_CAM_ROCKET_FAR          8
#define ST_CAM_ROCKET_MID          9
#define ST_CAM_ROCKET_CLOSE        10
#define ST_ROCKET_DIST_FAR         10000
#define ST_ROCKET_DIST_MID         5000
#define ST_ROCKET_DIST_CLOSE       3000
#define ST_ROCKET_MUZZLE_X         600
#define ST_ROCKET_MUZZLE_Z         400
#define ST_PL_WEAPON_PART_OFS      0x1060
#define ST_ROCKET_FAR_FREEZE_T     15
#define ST_ROCKET_FAR_END_T        40
#define ST_ROCKET_MID_END_T        32
#define ST_ROCKET_IMPACT_END_T     10
#define ST_ROCKET_BURST_END_T      14
#define ST_ROCKET_GIB_HIDE_T       16
#define ST_ROCKET_EXPLODE_Y        (-1800)
#define ST_ROCKET_BURST_BASE_Y     2500
#define ST_ROCKET_BURST_SPREAD     20

#define ST_ESP_BANK_ROCKET_SMOKE   2
#define ST_ESP_ID_ROCKET_SMOKE     13
#define ST_ESP_BANK_ROCKET_TRAIL   3
#define ST_ESP_ID_ROCKET_TRAIL     10
#define ST_ESP_ROCKET_FLIGHT       0x020D1000
#define ST_ESP_ROCKET_IMPACT       0x270A1000
#define ST_ESP_EXPLOSION_BLAST     0x031F5000
#define ST_ESP_TAG_ROCKET_FAR      0x80
#define ST_ESP_TAG_ROCKET_MID      0x81
#define ST_ESP_TAG_ROCKET_CLOSE    0x82
#define ST_ESP_TAG_FIRE_BASE       0x90
#define ST_ESP_TAG_FIRE_10         (ST_ESP_TAG_FIRE_BASE + 10)
#define ST_ESP_TAG_FIRE_11         (ST_ESP_TAG_FIRE_BASE + 11)
#define ST_ESP_TAG_FIRE_12         (ST_ESP_TAG_FIRE_BASE + 12)
#define ST_ESP_TAG_FIRE_13         (ST_ESP_TAG_FIRE_BASE + 13)
#define ST_ESP_TAG_FIRE_14         (ST_ESP_TAG_FIRE_BASE + 14)

#define ST_SFX_ROCKET_FIRE         0x01000001
#define ST_SFX_ROCKET_EXPLODE_A    0x010A0001
#define ST_SFX_ROCKET_EXPLODE_B    0x020F0001
#define ST_SFX_PL_KB_LAUNCH        0x04010001
#define ST_SFX_PL_KB_IMPACT        0x04020001
#define ST_SFX_PL_WALL_SLAM        0x02290001
#define ST_SFX_PL_SLIDE            0x022A0001

/* Player impaled & knockback parameters */
#define ST_PL_IMPALED_BLOOD_Y      (-300)
#define ST_PL_IMPALED_BLOOD_X      250
#define ST_PL_IMPALED_END_FRAME    108
#define ST_PL_IMPALED_BLEED_END    80
#define ST_ESP_IMPALE_SPRAY        0x00062300
#define ST_ESP_IMPALE_DRIP_A       0x00032000
#define ST_ESP_IMPALE_DRIP_B       0x00062000

#define ST_PL_ANIM_WALL_SLAM       0x01000300
#define ST_PL_ANIM_GETUP           0x02000300
#define ST_PL_ANIM_KB_LAUNCH       0x03000300
#define ST_PL_ANIM_KB_SLIDE        0x04000300
#define ST_PL_ANIM_DOWN_LOOP       0x05000300
#define ST_PL_ANIM_STAND_BLEND     0x06000300
#define ST_PL_KBF_INIT_VEL         700
#define ST_PL_KBF_LAUNCH_DECEL     100
#define ST_PL_KBF_SLIDE_DECEL      10
#define ST_PL_KBF_DUST_Y           100
#define ST_PL_KBF_DUST_ESP_ID      0x55
#define ST_PL_KBF_DUST_SCALE       0x0448
#define ST_PL_KBB_DECEL_TICKS      10
#define ST_PL_KBB_INIT_VEL         300
#define ST_PL_KBB_DECEL_EARLY      15
#define ST_PL_KBB_DECEL_LATE       25

typedef enum SuperTyrantDoubleSlashStep {
    ST_DSLASH_INIT = 0,
    ST_DSLASH_SWING = 1,
    ST_DSLASH_DONE = 2
} SuperTyrantDoubleSlashStep;

typedef enum SuperTyrantChargeDashStep {
    ST_DASH_INIT = 0,
    ST_DASH_CHARGE = 1
} SuperTyrantChargeDashStep;

typedef enum SuperTyrantImpaleStep {
    ST_IMPALE_INIT = 0,
    ST_IMPALE_LUNGE = 1,
    ST_IMPALE_LIFT_SKEWER = 2
} SuperTyrantImpaleStep;

typedef enum SuperTyrantFinisherAlignStep {
    ST_FINISHER_ALIGN_INIT = 0,
    ST_FINISHER_ALIGN_PULL = 1,
    ST_FINISHER_ALIGN_HOLD = 2
} SuperTyrantFinisherAlignStep;

typedef enum SuperTyrantIntroStep {
    ST_INTRO_INIT = 0,
    ST_INTRO_WAIT_START = 1,
    ST_INTRO_RISE_PART1 = 2,
    ST_INTRO_RISE_PART2 = 3,
    ST_INTRO_PAUSE = 4,
    ST_INTRO_IDLE_WAIT = 5
} SuperTyrantIntroStep;

typedef enum SuperTyrantFlinchClass {
    ST_FLINCH_CLASS_STANDARD = 0,
    ST_FLINCH_CLASS_NONE = 1,
    ST_FLINCH_CLASS_HEAVY = 2
} SuperTyrantFlinchClass;

typedef enum SuperTyrantLightFlinchStep {
    ST_LIGHT_FLINCH_INIT = 0,
    ST_LIGHT_FLINCH_ANIM = 1,
    ST_LIGHT_FLINCH_DONE = 2
} SuperTyrantLightFlinchStep;

typedef enum SuperTyrantHeavyFlinchStep {
    ST_HEAVY_FLINCH_ANIM = 0,
    ST_HEAVY_FLINCH_DONE = 1
} SuperTyrantHeavyFlinchStep;

typedef enum SuperTyrantRocketCutStep {
    ST_ROCKET_CUT_INIT = 0,
    ST_ROCKET_CUT_WAIT_FIRE = 1,
    ST_ROCKET_CUT_SHOT_FAR = 2,
    ST_ROCKET_CUT_CAM_MID = 3,
    ST_ROCKET_CUT_SHOT_MID = 4,
    ST_ROCKET_CUT_CAM_CLOSE = 5,
    ST_ROCKET_CUT_SHOT_IMPACT = 6,
    ST_ROCKET_CUT_EXPLODE = 7,
    ST_ROCKET_CUT_GIB_BURST = 8,
    ST_ROCKET_CUT_FINISH = 9
} SuperTyrantRocketCutStep;

typedef enum SuperTyrantPlImpaledStep {
    ST_PL_IMPALED_INIT = 0,
    ST_PL_IMPALED_START_ANIM = 1,
    ST_PL_IMPALED_BLEED_LOOP = 2
} SuperTyrantPlImpaledStep;

typedef enum SuperTyrantPlKbFrontStep {
    ST_PL_KBF_INIT = 0,
    ST_PL_KBF_LAUNCH = 1,
    ST_PL_KBF_SLIDE_START = 2,
    ST_PL_KBF_SLIDE_ANIM = 3,
    ST_PL_KBF_DONE = 4,
    ST_PL_KBF_WALL_SLAM_START = 5,
    ST_PL_KBF_WALL_SLAM_ANIM = 6,
    ST_PL_KBF_DOWN_INIT = 7,
    ST_PL_KBF_DOWN_STRUGGLE = 8,
    ST_PL_KBF_GETUP_START = 9,
    ST_PL_KBF_GETUP_ANIM = 10,
    ST_PL_KBF_STAND_BLEND = 11
} SuperTyrantPlKbFrontStep;

typedef enum SuperTyrantPlKbBackStep {
    ST_PL_KBB_INIT = 0,
    ST_PL_KBB_LAUNCH = 1,
    ST_PL_KBB_GETUP_START = 2,
    ST_PL_KBB_GETUP_ANIM = 3,
    ST_PL_KBB_STAND_BLEND = 4
} SuperTyrantPlKbBackStep;

typedef struct {
    u32 be_flg;
    union {
        u32 w;
        struct {
            u8 routine_0;
            u8 routine_1;
            u8 routine_2;
            u8 routine_3;
        } b;
    } st;
    u8 pad08[0x1E0];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[0x8];
    s16 action_timer;
    u8 pad1F6[0x96];
    u32 dist_to_player;
    u8 pad290[0x28];
    u16 ai_flags;
    u8 pad2BA[0xC];
    u8 attack_cooldown;
    u8 pad2C7;
    s16 claw_hit_x;
    s16 claw_hit_z;
    u8 pad2CC[0x4];
    s16 idle_timer;
} TyrantSlashWork;
typedef struct {
    u8 pad0[0x19A3C];
    u32 system_flg;
    u8 pad1[0x19A60 - 0x19A40];
    u32 stop_flg;
    u8 pad2[0x19AA8 - 0x19A64];
    s32 player_pos_x;
    s32 pad3;
    s32 player_pos_z;
    u8 pad4[0x19BB6 - 0x19AB4];
    u16 player_radius;
    u8 pad5[0x19C72 - 0x19BB8];
    s16 player_hp;
} TyrantSlashGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x181];
    u8 anim_frame;
    s8 anim_subframe;
    u8 pad1EB[9];
    s16 action_timer;
    u8 pad1F6[0xC2];
    u16 ai_flags;
    u8 pad2BA[0xE];
    s16 claw_hit_x;
    s16 claw_hit_z;
    u8 pad2CC[4];
    s16 idle_timer;
} TyrantDashWork;
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x19BB6 - 0x19AB4];
    u16 player_radius;
} TyrantDashGameState;
typedef struct {
    s16 x, y, z, pad;
} SVec;
typedef struct {
    s32 x, y, z;
} Vec32;
typedef struct EnemyWork EnemyWork;
struct EnemyWork {
    u32 be_flg;
    union {
        u32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0xCE];
    u16 body_radius;
    u8 pad138[0xB0];
    s8 anim_id;
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 action_timer;
    u8 pad1F6[0x2E];
    u32 anim_bank_a;
    u32 anim_bank_b;
    u8 pad22C[0x24];
    F5_PTR_CELL(EnemyWork) grapple_actor;
    u8 pad254[0x64];
    u16 ai_flags;
    u8 pad2BA[0xC];
    s8 attack_cooldown;
};
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x23];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
} TyrantVictoryWork;
typedef struct {
    u8 pad0[0x18538];
    u8 walk_enable_flg;
    u8 pad1[0x1571];
    s16 player_pos_x_lo;
    u8 pad2[6];
    s16 player_pos_z_lo;
} TyrantVictoryGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} TyrantAlignVec16;
typedef struct {
    s32 vx, vy, vz;
} VECTOR;
typedef struct {
    u8 pad0[0x19A80];
    u32 player_be_flg;
    u8 pad19A84[0x24];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} TyrantAlignGameState;
typedef struct {
    u32 be_flg;
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x181];
    s8 anim_frame;
    u8 pad1EA[0xA];
    s16 action_timer;
    s16 align_done;
} TyrantAlignWork;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad8[0x1A2];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    s8 anim_id;
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 action_timer;
    u8 pad1F6[0x7A];
    s16 phase_step;
    u8 pad272[0x60];
    s8 intro_flag;
} TyrantIntroWork;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 routine_0, routine_1, routine_2, routine_3;
        } b;
    } routine;
    u8 pad08[0x1EC];
    s16 flinch_variant;
    u8 pad1F6[0x78];
    u8 react_type;
    u8 pad26F[0x29];
    s32 saved_routine;
    u8 pad29C[0x1F];
    u8 last_weapon_id;
} TyrantDamageDispatchWork;
typedef struct {
    u8 pad0[0x26C];
    u16 hit_flags;
    s8 react_type;
    u8 pad26F[0x49];
    u16 ai_flags;
    u8 pad2BA;
    s8 last_weapon_id;
    u8 pad2BC[8];
    s8 stagger_cnt;
    u8 pad2C5[0xB];
    s16 idle_timer;
} TyrantDamageWork;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
} TyrantFlinchGameState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x264];
        u32 cutscene_flags;
        u8 pad268[0x17F4];
        s32 status_flg;
        s32 stop_flg;
        u8 pad1A64[0x1C];
        s32 player_be_flg;
        u8 pad1A84[0x24];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
        u8 pad1AB4[0x32];
        u16 player_rot_y;
        u8 pad1AE8[0x1CC];
        F5_PTR_CELL(u8) player_parts_ptr;
    } s18000;
    u8 pad_gap[0x8000 - 0x1CB8];
    struct {
        u8 pad0[0x15FC];
        s16 cur_cam_cut;
    } s20000;
} GameState;
typedef struct {
    u8 pad[0xE];
    u8 fade_cmd;
    u8 fade_trigger;
} TyrantFadeCtrl;
typedef struct {
    s32 flags;
    u8 pad04[0x174];
} TyrantPartSlot;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 sub_state;
    u8 pad07[0x21];
    union {
        s32 l;
        struct {
            u16 hi, lo;
        } u;
    } pos_x;
    s32 pos_y;
    union {
        s32 l;
        struct {
            u16 hi, lo;
        } u;
    } pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x142];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer;
    s16 fire_flag;
    u8 pad1F8[0xE];
    s8 rocket_timer;
    u8 pad207[0x2D];
    F5_PTR_CELL(TyrantPartSlot) parts;
    u8 pad238[0x37];
    u8 invuln_flags;
    u8 pad270[2];
    s16 phase_step;
    u8 pad274[0x44];
    u16 ai_flags;
    u8 pad2BA[0x12];
    s16 saved_x;
    s16 saved_z;
    u8 pad2D0[2];
    s8 cutscene_flag;
} TyrantRocketWork;
typedef struct {
    s16 vx, vy, vz, pad;
} TyrantImpaledVec16;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx;
} TyrantImpaledPart;
typedef struct {
    u8 pad00[6];
    u8 routine_2;
    u8 pad07[0x5F];
    s16 rot_y;
    u8 pad68[0x180];
    s32 anim_state;
    u8 pad1EC[8];
    s16 blood_side_toggle;
    s16 blood_tick_cnt;
    u8 pad1F8[0x3C];
    F5_PTR_CELL(TyrantImpaledPart) parts;
} TyrantPlayerImpaledWork;
typedef struct TyrantKnockbackFrontWork TyrantKnockbackFrontWork;
struct TyrantKnockbackFrontWork {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 stand_anim_a;
    u8 pad1A8[4];
    u32 coll_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_state;
    u8 pad1EC[8];
    s16 action_timer;
    s16 anim_done;
    u8 pad1F8[0xE];
    s8 turn_active;
    u8 pad207[0x11];
    s32 stand_anim_b;
    u8 pad21C[8];
    s32 anim_bank_a;
    s32 anim_bank_b;
    u8 pad22C[0x24];
    F5_PTR_CELL(TyrantKnockbackFrontWork) attacker;
    u8 pad254[8];
    u8 move_flags;
    u8 pad25D[0x12];
    u8 invuln_flags;
};
typedef struct TyrantKnockbackBackWork TyrantKnockbackBackWork;
struct TyrantKnockbackBackWork {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos[3];
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x13C];
    s32 stand_anim_a;
    u8 pad1A8[0x38];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[0xA];
    s16 decel_timer;
    u8 pad1F8[0xE];
    s8 turn_active;
    u8 pad207[0x11];
    s32 stand_anim_b;
    u8 pad21C[8];
    s32 anim_bank_a;
    s32 anim_bank_b;
    u8 pad22C[0x24];
    F5_PTR_CELL(TyrantKnockbackBackWork) attacker;
    u8 pad254[8];
    u8 move_flags;
    u8 pad25D[0x12];
    u8 invuln_flags;
};

typedef s32 (*SuperTyrantDamageReactFn)(s32, s32, s32);
typedef s32 (*SuperTyrantDispatchFn)();

extern u8 g_game_state[];
extern u8 g_player_actor[];
extern s32 g_super_tyrant_lclaw_prev_x;
extern s32 g_super_tyrant_lclaw_prev_z;
extern s32 g_super_tyrant_rclaw_prev_x;
extern s32 g_super_tyrant_rclaw_prev_z;
extern s32 g_super_tyrant_rclaw_next_x;
extern s32 g_super_tyrant_rclaw_next_z;
extern SVec k_super_tyrant_impale_target_ofs;
extern Vec32 g_super_tyrant_impale_target_pos;
extern TyrantAlignVec16 k_super_tyrant_finisher_align_ofs;
extern s32 g_super_tyrant_flinch_bag_a_rem;
extern s32 g_super_tyrant_flinch_bag_a_bits;
extern s32 g_super_tyrant_flinch_bag_b_rem;
extern s32 g_super_tyrant_flinch_bag_b_bits;
extern F5_FPTR_CELL(SuperTyrantDamageReactFn) k_super_tyrant_damage_react_tbl[];
extern F5_FPTR_CELL(SuperTyrantDispatchFn) k_super_tyrant_move_exec_tbl[];
extern F5_FPTR_CELL(SuperTyrantDispatchFn) k_super_tyrant_death_cb;
extern s32 g_player_pos;
extern s32 k_gte_identity_mtx;
extern s32 g_pad_rumble_stop_req;
extern TyrantFadeCtrl g_screen_fade_ctrl;
extern s16 g_super_tyrant_rocket_saved_pl_x;
extern s16 g_super_tyrant_rocket_saved_pl_z;
extern u16 g_super_tyrant_rocket_saved_pl_rot;
extern s16 g_super_tyrant_rocket_saved_cut_id;
extern F5_FPTR_CELL(SuperTyrantDispatchFn) k_super_tyrant_pl_grab_tbl[];

extern void super_tyrant_damage_player(s32);
extern s32 actor_calc_turn_step_xz(TyrantDashWork *, s32, s32, s32);
extern void actor_extract_anim_root_delta(TyrantDashWork *, void *, void *, s32);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void super_tyrant_anchor_foot_pos(void *, s32);
extern void super_tyrant_set_part_tint(void *, s32, s32, s32, s32);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern void actor_turn_toward_yaw(void *, s32, s32);
extern s32 super_tyrant_roll_flinch_bag(s32, void *, void *);
extern void super_tyrant_spawn_hit_blood(TyrantDamageWork *, s32, s32, s32, s32, s32);
extern void super_tyrant_tick_bleed_fx(TyrantDamageWork *);
extern void super_tyrant_tick_spark_fx(TyrantDamageWork *);
extern void rom_voice_play(s32, s32);
extern void actor_set_defeated_flag(void *);
extern s32 esp_spawn_ext(u32, u32, void *, void *);
extern s32 esp_kill_by_bank_id(u8, u8, void *);
extern s32 esp_kill_by_tag(s32);
extern void camutil_switch_camera_cut(s32);
extern void super_tyrant_init_gibs(void *);
extern void super_tyrant_update_gibs(void *);
extern void super_tyrant_spawn_gib_blood(void *);
extern void super_tyrant_place_gibs(void *, s16, s16);
extern void super_tyrant_char_part(void *, s32);
extern void super_tyrant_position_player_front(void *, s32);
extern s32 actor_check_struggle_input(void);

extern void super_tyrant_knockback_player(void *, s32, s32, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);
extern s32 em_util_step_anim_primary(void *, s32, s32, s32);
extern s16 em_util_move_toward_xz(void *, void *, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 super_tyrant_check_claw_hit(void *, s32, s32, s32, s32, s32);
extern void super_tyrant_stagger_player(void *);
extern void super_tyrant_spawn_world_esp(void *, s32, s32, s32, s32, s32, SVECTOR *);
extern void super_tyrant_apply_knockback_vel(void *, s16);
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void camutil_rotate_vec_y(s16, void *, void *);
extern u32 actor_rand_u8(void);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);

void super_tyrant_double_slash_exec(TyrantSlashWork *work) {
    s32 hit;

    switch (work->st.b.routine_2) {
    case ST_DSLASH_INIT:
        work->action_timer = 0;
        work->anim_state.b.b1 = 0;
        work->st.b.routine_2++;
    case ST_DSLASH_SWING:
        work->claw_hit_x = g_super_tyrant_rclaw_prev_x;
        work->claw_hit_z = g_super_tyrant_rclaw_prev_z;
        hit = super_tyrant_check_claw_hit(work, ST_PART_R_CLAW_TIP, ST_DSLASH_HIT_START_FRAME, ST_DSLASH_HIT_END_FRAME, ST_DSLASH_CLAW_RADIUS, ((TyrantSlashGameState *)g_game_state)->player_radius * 3);
        g_super_tyrant_rclaw_next_x = work->claw_hit_x;
        g_super_tyrant_rclaw_next_z = work->claw_hit_z;
        work->claw_hit_x = g_super_tyrant_lclaw_prev_x;
        work->claw_hit_z = g_super_tyrant_lclaw_prev_z;
        hit |= super_tyrant_check_claw_hit(work, ST_PART_L_CLAW_TIP, ST_DSLASH_HIT_START_FRAME, ST_DSLASH_HIT_END_FRAME, ST_DSLASH_CLAW_RADIUS, ((TyrantSlashGameState *)g_game_state)->player_radius * 3) << 1;

        if (hit != 0) {
            pad_rumble_add_small(5, 0);
            pad_rumble_add_ramp(ST_RUMBLE_SLASH_DUR, ST_RUMBLE_SLASH_AMP, ST_RUMBLE_HIT_DECAY, 1);
            super_tyrant_damage_player(ST_DSLASH_DAMAGE);
            sndmgr_queue_actor_sfx(5, work);
            work->idle_timer = 0;
            work->attack_cooldown = ST_DSLASH_COOLDOWN;
            if (((TyrantSlashGameState *)g_game_state)->player_hp < 0) {
                work->ai_flags |= ST_AI_FLG_FINISHER_KILL;
                ((TyrantSlashGameState *)g_game_state)->system_flg |= ST_SYS_FLG_FINISHER_LOCK;
                work->st.w = ST_RTN_FINISHER_ALIGN;
                ((TyrantSlashGameState *)g_game_state)->stop_flg |= ST_STOP_FLG_PLAYER_LOCK;
                super_tyrant_stagger_player(work);
            } else if (hit & 1) {
                super_tyrant_knockback_player(work, (s16)g_super_tyrant_rclaw_prev_x, (s16)g_super_tyrant_rclaw_prev_z, ST_PART_R_CLAW_TIP);
            } else {
                super_tyrant_knockback_player(work, (s16)g_super_tyrant_lclaw_prev_x, (s16)g_super_tyrant_lclaw_prev_z, ST_PART_L_CLAW_TIP);
            }
        }

        g_super_tyrant_rclaw_prev_x = g_super_tyrant_rclaw_next_x;
        g_super_tyrant_rclaw_prev_z = g_super_tyrant_rclaw_next_z;
        g_super_tyrant_lclaw_prev_x = work->claw_hit_x;
        g_super_tyrant_lclaw_prev_z = work->claw_hit_z;

        if (((TyrantSlashGameState *)g_game_state)->player_hp > ST_DSLASH_CANCEL_HP_MIN && (u32)(work->anim_state.b.b1 - ST_DSLASH_CANCEL_FRAME_MIN) < 3U && work->dist_to_player >= ST_DSLASH_CANCEL_DIST_MIN) {
            work->st.w = RE2_RTN_MOVE_1;
            break;
        }
        if (work->anim_state.b.b1 == ST_DSLASH_TURN_FRAME && work->action_timer == 0) {
            actor_turn_toward_xz(work, ((TyrantSlashGameState *)g_game_state)->player_pos_x, ((TyrantSlashGameState *)g_game_state)->player_pos_z, ST_TURN_RATE_MED);
            work->st.w = RE2_RTN_MOVE_1;
            break;
        }
        work->st.b.routine_2 += em_util_step_anim_move_xz(work, 4, ST_ANIM_FLAGS_FULL, 0);
        actor_turn_toward_xz(work, ((TyrantSlashGameState *)g_game_state)->player_pos_x, ((TyrantSlashGameState *)g_game_state)->player_pos_z, ST_TURN_RATE_FINE);
        break;
    case ST_DSLASH_DONE:
        work->st.w = RE2_RTN_MOVE_1;
        break;
    }
}

void super_tyrant_charge_dash_think(void) {

}

void super_tyrant_charge_dash_exec(TyrantDashWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    SVECTOR sv;

    switch (work->routine.b.b2) {
    case ST_DASH_INIT:
        work->action_timer = 0;
        work->anim_frame = 0;
        work->ai_flags |= ST_AI_FLG_CHARGING;
        work->routine.b.b2++;
    case ST_DASH_CHARGE:
        if (work->anim_frame < ST_DASH_SWING_FRAME && actor_calc_turn_step_xz(work, ((TyrantDashGameState *)g_game_state)->player_pos_x, ((TyrantDashGameState *)g_game_state)->player_pos_z, ST_DASH_TURN_STOP_DIST) != 0) {
            work->anim_frame = ST_DASH_SWING_FRAME;
            work->anim_subframe = 0;
            work->ai_flags &= ~ST_AI_FLG_CHARGING;
            actor_extract_anim_root_delta(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        }
        if (work->anim_frame >= ST_DASH_SPARK_FRAME_START && work->anim_frame <= ST_DASH_SPARK_FRAME_END) {
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            super_tyrant_spawn_world_esp(work, 1, 6, ANGLE_180, work->rot_y, ST_PART_R_CLAW_MID, &sv);
            super_tyrant_spawn_world_esp(work, 1, 6, ANGLE_180, work->rot_y, ST_PART_R_CLAW_TIP, &sv);
            super_tyrant_spawn_world_esp(work, 1, 6, ANGLE_180, work->rot_y, ST_PART_R_CLAW_END, &sv);
        }
        if (em_util_step_anim_move_xz(work, 8, ST_ANIM_FLAGS_FULL, 0) != 0) {
            work->routine.w = RE2_RTN_MOVE_1;
            work->ai_flags &= ~ST_AI_FLG_CHARGING;
        }
        if (super_tyrant_check_claw_hit(work, ST_PART_R_CLAW_TIP, ST_DASH_SWING_FRAME, ST_DASH_HIT_END_FRAME, ST_DASH_CLAW_RADIUS, ((TyrantDashGameState *)g_game_state)->player_radius * 2) != 0) {
            super_tyrant_knockback_player(work, work->claw_hit_x, work->claw_hit_z, ST_PART_R_CLAW_TIP);
            sndmgr_queue_actor_sfx(5, work);
            work->idle_timer = 0;
            pad_rumble_add_small(4, 0);
            pad_rumble_add_ramp(ST_RUMBLE_SLASH_DUR, ST_RUMBLE_DASH_AMP, ST_RUMBLE_HIT_DECAY, 1);
            super_tyrant_damage_player(ST_DASH_DAMAGE);
        }
        if (work->anim_frame < ST_DASH_FAST_TURN_END) {
            actor_turn_toward_xz(work, ((TyrantDashGameState *)g_game_state)->player_pos_x, ((TyrantDashGameState *)g_game_state)->player_pos_z, ST_TURN_RATE_FAST);
        } else {
            actor_turn_toward_xz(work, ((TyrantDashGameState *)g_game_state)->player_pos_x, ((TyrantDashGameState *)g_game_state)->player_pos_z, ST_TURN_RATE_SLOW);
        }
        break;
    }
}

void super_tyrant_impale_think(void) {

}

void super_tyrant_impale_exec(EnemyWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    SVec target_ofs = k_super_tyrant_impale_target_ofs;
    EnemyWork *pl = (EnemyWork *)g_player_actor;
    s32 dx, dz;

    switch (work->routine.b.b2) {
    case ST_IMPALE_INIT:
        work->action_timer = 0;
        camutil_rotate_vec_y(work->rot_y, &target_ofs, &target_ofs);
        g_super_tyrant_impale_target_pos.x = work->pos_x + target_ofs.x;
        g_super_tyrant_impale_target_pos.z = work->pos_z + target_ofs.z;
        work->routine.b.b2 += 1;
    case ST_IMPALE_LUNGE:
        if (super_tyrant_check_claw_hit(work, ST_PART_R_CLAW_TIP, 6, ST_IMPALE_HIT_END_FRAME, ST_IMPALE_CLAW_RADIUS, pl->body_radius) != 0) {
            super_tyrant_stagger_player(work);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_ramp(ST_RUMBLE_IMPALE_GRAB_DUR, ST_RUMBLE_IMPALE_GRAB_AMP, ST_RUMBLE_HIT_DECAY, 0);
            sndmgr_queue_actor_sfx(5, work);
            if (!(work->ai_flags & ST_AI_FLG_FINISHER_KILL)) {
                super_tyrant_damage_player(ST_IMPALE_DAMAGE);
            }
        }
        if (work->anim_frame == ST_IMPALE_MISS_FRAME && !(work->ai_flags & ST_AI_FLG_FINISHER_KILL)) {
            work->routine.w = RE2_RTN_MOVE_1;
            work->attack_cooldown = ST_IMPALE_MISS_COOLDOWN;
        }
        em_util_step_anim_move_xz(work, 9, 3, 0);
        actor_turn_toward_xz(work, pl->pos_x, pl->pos_z, ST_TURN_RATE_MED);
        if (work->ai_flags & ST_AI_FLG_FINISHER_KILL) {
            em_util_move_toward_xz(&pl->pos_x, &g_super_tyrant_impale_target_pos, ST_IMPALE_PULL_SPEED);
        }
        dx = work->pos_x - g_super_tyrant_impale_target_pos.x;
        dz = work->pos_z - g_super_tyrant_impale_target_pos.z;
        gte_sqrt_u32(dx * dx + dz * dz);
        if (work->anim_frame == ST_IMPALE_LIFT_TRIG_FRAME && (work->ai_flags & ST_AI_FLG_FINISHER_KILL)) {
            work->anim_frame = ST_IMPALE_LIFT_START_FRAME;
            work->routine.b.b2 += 1;
        }
        break;
    case ST_IMPALE_LIFT_SKEWER:
        if (work->anim_frame == ST_IMPALE_SKEWER_FRAME) {
            pad_rumble_add_small(6, 2);
            pad_rumble_add_ramp(ST_RUMBLE_LIFT_DUR_A, ST_RUMBLE_LIFT_AMP_A, ST_RUMBLE_LIFT_END_A, 1);
            pad_rumble_add_large(ST_RUMBLE_LIFT_DUR_B, ST_RUMBLE_LIFT_AMP_B, ST_RUMBLE_LIFT_DELAY_B);
            pad_rumble_add_ramp(ST_RUMBLE_LIFT_DUR_C, BYTE_MASK, ST_RUMBLE_LIFT_END_C, ST_RUMBLE_LIFT_DELAY_C);
            pad_rumble_add_ramp(ST_RUMBLE_LIFT_DUR_D, ST_RUMBLE_LIFT_AMP_D, ST_RUMBLE_LIFT_END_D, ST_RUMBLE_LIFT_DELAY_D);
            F5_PTR_SET(pl->grapple_actor, EnemyWork, work);
            pl->rot_y = work->rot_y + ANGLE_180;
            pl->anim_bank_a = work->anim_bank_a;
            pl->anim_bank_b = work->anim_bank_b;
            pl->routine.w = ST_PL_RTN_IMPALED;
            actor_sync_grapple_origin(pl, anim_bank_a, anim_bank_b, 0);
            super_tyrant_set_part_tint(work, ST_PART_R_CLAW_BASE, ST_CLAW_BLOOD_TINT_R, ST_CLAW_BLOOD_TINT_G, ST_CLAW_BLOOD_TINT_B);
            super_tyrant_set_part_tint(work, ST_PART_R_CLAW_MID, ST_CLAW_BLOOD_TINT_R, ST_CLAW_BLOOD_TINT_G, ST_CLAW_BLOOD_TINT_B);
            super_tyrant_set_part_tint(work, ST_PART_R_CLAW_TIP, ST_CLAW_BLOOD_TINT_R, ST_CLAW_BLOOD_TINT_G, ST_CLAW_BLOOD_TINT_B);
            super_tyrant_set_part_tint(work, ST_PART_R_CLAW_END, ST_CLAW_BLOOD_TINT_R, ST_CLAW_BLOOD_TINT_G, ST_CLAW_BLOOD_TINT_B);
        }
        work->anim_id = 3;
        if (em_util_step_anim_primary(work, 3, 3, 0) != 0) {
            if (work->ai_flags & ST_AI_FLG_FINISHER_KILL) {
                work->routine.w = ST_RTN_VICTORY_WALK;
            } else {
                work->routine.w = RE2_RTN_MOVE_1;
            }
        }
        if (work->anim_frame >= ST_IMPALE_OFS_START_FRAME) {
            actor_apply_grapple_offset(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        } else {
            super_tyrant_anchor_foot_pos(work, 0);
        }
        break;
    }
}

void super_tyrant_victory_walk_think(void) {

}

void super_tyrant_victory_walk_exec(TyrantVictoryWork *work) {
    s32 away_yaw;

    away_yaw = actor_atan2_xz((s32) ((TyrantVictoryGameState *)g_game_state)->player_pos_x_lo, (s32) ((TyrantVictoryGameState *)g_game_state)->player_pos_z_lo, (s32) work->pos_x_lo, (s32) work->pos_z_lo);
    if (work->routine_2 == 0) {
        if (((TyrantVictoryGameState *)g_game_state)->walk_enable_flg != 0) {
            em_util_step_anim_move_xz((void *)work, 1, 3, 0);
        }
        actor_turn_toward_yaw(work, (s16) away_yaw, ST_TURN_RATE_FINE);
    }
}

void super_tyrant_finisher_align_think(void) {

}

void super_tyrant_finisher_align_exec(TyrantAlignWork *work) {
    TyrantAlignVec16 sv = k_super_tyrant_finisher_align_ofs;
    VECTOR pos;

    camutil_rotate_vec_y(work->rot_y, &sv, &sv);
    pos.vx = work->pos_x + sv.vx;
    pos.vz = work->pos_z + sv.vz;
    switch (work->state.b.b2) {
    case ST_FINISHER_ALIGN_INIT:
        work->action_timer = 0;
        work->align_done = 0;
        work->be_flg |= ST_BE_FLG_CUTSCENE_LOCK;
        ((TyrantAlignGameState *)g_game_state)->player_be_flg |= ST_BE_FLG_CUTSCENE_LOCK;
        work->state.b.b2++;
    case ST_FINISHER_ALIGN_PULL:
        if (++work->action_timer == 7) {
            work->action_timer = 0;
            work->state.b.b2++;
        }
        if (work->align_done == 0) {
            work->align_done = em_util_move_toward_xz(&((TyrantAlignWork *)g_player_actor)->pos_x, &pos, ST_FINISHER_PULL_SPEED);
        }
        actor_turn_toward_xz(work, ((TyrantAlignGameState *)g_game_state)->player_pos_x, ((TyrantAlignGameState *)g_game_state)->player_pos_z, ANGLE_22_5);
        actor_turn_toward_xz(g_player_actor, work->pos_x, work->pos_z, ANGLE_22_5);
        work->anim_frame = 0;
        em_util_step_anim_primary(work, 2, ST_ANIM_FLAGS_FULL, 0);
        break;
    case ST_FINISHER_ALIGN_HOLD:
        if (++work->action_timer == ST_FINISHER_HOLD_FRAMES) {
            work->state.w = RE2_RTN_MOVE_2;
        }
        work->anim_frame = 0;
        em_util_step_anim_primary(work, 2, ST_ANIM_FLAGS_FULL, 0);
        break;
    }
}

void super_tyrant_intro_think(void) {

}

void super_tyrant_intro_exec(TyrantIntroWork *work) {
    switch (work->routine.b.b2) {
    case ST_INTRO_INIT:
        work->anim_frame = 0;
        work->attr_flags |= ST_ATTR_FLG_HIDDEN;
        em_util_step_anim_move_xz(work, ST_ANIM_INTRO_RISE, 0, 0);
        work->action_timer = 0;
        work->routine.b.b2 += 1;
    case ST_INTRO_WAIT_START:
        if (work->phase_step == 1) {
            work->anim_frame = 1;
            work->intro_flag = 1;
            work->attr_flags &= ST_ATTR_FLG_HIDDEN_CLEAR;
            work->routine.b.b2 += 1;
        }
        return;
    case ST_INTRO_RISE_PART1:
        work->anim_id = ST_ANIM_INTRO_RISE;
        if (work->anim_frame < ST_INTRO_RISE_PAUSE_FRAME) {
            em_util_step_anim_move_xz(work, ST_ANIM_INTRO_RISE, 0, 0);
            return;
        }
        if (work->phase_step == 2) {
            work->routine.b.b2 += 1;
        }
        return;
    case ST_INTRO_RISE_PART2:
        work->anim_id = ST_ANIM_INTRO_RISE;
        work->routine.b.b2 += em_util_step_anim_move_xz(work, ST_ANIM_INTRO_RISE, 0, 0);
        break;
    case ST_INTRO_PAUSE:
        if (++work->action_timer >= 6) {
            work->routine.b.b2 += 1;
        }
        break;
    case ST_INTRO_IDLE_WAIT:
        em_util_step_anim_primary(work, ST_ANIM_INTRO_RISE, 3, 1);
        break;
    default:
        return;
    }
    if (work->phase_step == 3) {
        work->routine.w = RE2_RTN_MOVE_1;
    }
}

void super_tyrant_select_damage_react(TyrantDamageWork *work) {
    u32 mode = 0;

    work->idle_timer = 0;
    work->stagger_cnt = 0;
    switch (work->last_weapon_id) {
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
    case WPN_HANDGUN_CUSTOM:
        super_tyrant_spawn_hit_blood(work, 1, 0, 6, ST_BLOOD_FX_HANDGUN, 3);
        mode = ST_FLINCH_CLASS_NONE;
        break;
    case WPN_SHOTGUN:
        super_tyrant_spawn_hit_blood(work, 4, 0, 6, ST_BLOOD_FX_SHOTGUN_A, 3);
        super_tyrant_spawn_hit_blood(work, 2, 0, 6, ST_BLOOD_FX_SHOTGUN_B, 2);
        mode = ST_FLINCH_CLASS_HEAVY;
        break;
    case WPN_SHOTGUN_CUSTOM:
        super_tyrant_spawn_hit_blood(work, 4, 0, 6, ST_BLOOD_FX_SHOTGUN_EX_A, 3);
        super_tyrant_spawn_hit_blood(work, 4, 0, 6, ST_BLOOD_FX_SHOTGUN_EX_B, 2);
        mode = ST_FLINCH_CLASS_HEAVY;
        break;
    case WPN_GRENADE_EXPL:
        super_tyrant_spawn_hit_blood(work, 3, 4, 6, ST_BLOOD_FX_EXPLOSIVE, 7);
        mode = ST_FLINCH_CLASS_HEAVY;
        break;
    case WPN_GRENADE_FLAME:
        super_tyrant_spawn_hit_blood(work, 5, 4, 6, ST_BLOOD_FX_EXPLOSIVE, 7);
        mode = ST_FLINCH_CLASS_NONE;
    case WPN_FLAMETHROWER:
        work->react_type = 0;
        break;
    case WPN_GRENADE_ACID:
        super_tyrant_spawn_hit_blood(work, 3, 4, 9, ST_BLOOD_FX_EXPLOSIVE, 7);
        mode = ST_FLINCH_CLASS_HEAVY;
        break;
    case WPN_BOWGUN:
        mode = ST_FLINCH_CLASS_NONE;
        break;
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
    case WPN_COLT_SAA:
        super_tyrant_spawn_hit_blood(work, 1, 0, 6, ST_BLOOD_FX_HANDGUN, 3);
        break;
    case WPN_SPARK_SHOT:
        super_tyrant_tick_spark_fx(work);
        mode = ST_FLINCH_CLASS_HEAVY;
        break;
    case WPN_SMG:
        super_tyrant_tick_bleed_fx(work);
        mode = ST_FLINCH_CLASS_NONE;
        break;
    case WPN_GATLING_GUN:
        super_tyrant_tick_bleed_fx(work);
        break;
    case WPN_KNIFE:
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        break;
    }

    if (work->ai_flags & ST_AI_FLG_CHARGING) {
        work->react_type = 0;
        return;
    }
    switch (mode) {
    case ST_FLINCH_CLASS_STANDARD:
        if (super_tyrant_roll_flinch_bag(4, &g_super_tyrant_flinch_bag_a_rem, &g_super_tyrant_flinch_bag_a_bits) == 0) {
            work->react_type = 0;
            return;
        }
        if (work->hit_flags & ST_HIT_FLG_HEAVY_ZONE) {
            work->react_type = 2;
        } else {
            work->react_type = 1;
        }
        break;
    case ST_FLINCH_CLASS_NONE:
        work->react_type = 0;
        break;
    case ST_FLINCH_CLASS_HEAVY:
        if (super_tyrant_roll_flinch_bag(3, &g_super_tyrant_flinch_bag_b_rem, &g_super_tyrant_flinch_bag_b_bits) == 0) {
            work->react_type = 0;
            return;
        }
        if (work->hit_flags & ST_HIT_FLG_HEAVY_ZONE) {
            work->react_type = mode;
        } else {
            work->react_type = 1;
        }
        break;
    default:
        work->react_type = 0;
        break;
    }
}

s32 super_tyrant_damage(TyrantDamageDispatchWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    u8 weapon_id;

    weapon_id = work->routine.b.routine_1;
    if (weapon_id != INVALID_IDX_U8) {
        work->last_weapon_id = weapon_id;
        work->routine.b.routine_1 = BYTE_MASK_U;
        super_tyrant_select_damage_react((TyrantDamageWork *)work);
    }
    return F5_FPTR_GET(k_super_tyrant_damage_react_tbl[work->react_type], SuperTyrantDamageReactFn)((s32)F5_PTR_ADDR(work), anim_bank_a, anim_bank_b);
}

void super_tyrant_damage_ignore(TyrantDamageDispatchWork *work) {
    work->routine.w = work->saved_routine;
    if (work->routine.b.routine_0 == RE2_ROUTINE_MOVE) {
        F5_FPTR_GET(k_super_tyrant_move_exec_tbl[work->routine.b.routine_1], SuperTyrantDispatchFn)();
        return;
    }
    work->routine.w = RE2_RTN_MOVE_1;
}

void super_tyrant_damage_flinch_light(TyrantDamageDispatchWork *work) {
    switch (work->routine.b.routine_3) {
    case ST_LIGHT_FLINCH_INIT:
        work->routine.b.routine_3 = 1;
        work->flinch_variant = actor_rand_u8() & 1;
    case ST_LIGHT_FLINCH_ANIM:
        work->routine.b.routine_3 += em_util_step_anim_move_xz(work, work->flinch_variant + 6, 3, 0);
        actor_turn_toward_xz(work, ((TyrantFlinchGameState *)g_game_state)->player_pos_x, ((TyrantFlinchGameState *)g_game_state)->player_pos_z, ST_TURN_RATE_FINE);
        break;
    case ST_LIGHT_FLINCH_DONE:
        work->routine.w = RE2_RTN_MOVE_1;
        break;
    }
}

void super_tyrant_damage_flinch_heavy(TyrantDamageDispatchWork *work) {
    u8 step;

    step = work->routine.b.routine_3;
    switch (step) {
    case ST_HEAVY_FLINCH_ANIM:
        work->routine.b.routine_3 = (u8) (work->routine.b.routine_3 + em_util_step_anim_move_xz(work, 5, ST_ANIM_FLAGS_FULL, 0));
        return;
    case ST_HEAVY_FLINCH_DONE:
        work->routine.w = RE2_RTN_MOVE_1;
        return;
    }
}

void super_tyrant_die(void) {
    F5_FPTR_GET(k_super_tyrant_death_cb, SuperTyrantDispatchFn)();
}

void super_tyrant_die_rocket_cutscene(TyrantRocketWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    SVECTOR fx_pos;
    u8 *pl = F5_PTR_GET(((GameState *)g_game_state)->s18000.player_parts_ptr, u8);
    TyrantPartSlot *parts = F5_PTR_GET(work->parts, TyrantPartSlot);

    switch (work->sub_state) {
    case ST_ROCKET_CUT_INIT: {
        u16 ox = work->pos_x.u.lo;
        u16 oz = work->pos_z.u.lo;
        u16 px, pz, pr;
        work->pos_x.l = ST_ROCKET_TYRANT_X;
        work->pos_z.l = ST_ROCKET_TYRANT_Z;
        work->rot_y = ST_ROCKET_TYRANT_YAW;
        work->fire_flag = 0;
        work->rocket_timer = 0;
        work->flags |= ST_BE_FLG_CUTSCENE_LOCK;
        work->anim_state = ST_ROCKET_TYRANT_ANIM;
        work->saved_x = ox;
        work->saved_z = oz;
        work->invuln_flags |= S8_SIGN_BIT;
        work->ai_flags |= ST_AI_FLG_ROCKET_DEAD;
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), FX_ONE);
        g_pad_rumble_stop_req = 1;
        px = (u16)((GameState *)g_game_state)->s18000.player_pos_x;
        pz = (u16)((GameState *)g_game_state)->s18000.player_pos_z;
        ((GameState *)g_game_state)->s18000.player_pos_x = ST_ROCKET_PLAYER_X;
        ((GameState *)g_game_state)->s18000.player_pos_y = ST_ROCKET_PLAYER_Y;
        ((GameState *)g_game_state)->s18000.player_pos_z = ST_ROCKET_PLAYER_Z;
        pr = ((GameState *)g_game_state)->s18000.player_rot_y;
        ((GameState *)g_game_state)->s18000.player_rot_y = ST_ROCKET_PLAYER_YAW;
        ((GameState *)g_game_state)->s18000.stop_flg |= S32_SIGN_BIT_U;
        ((GameState *)g_game_state)->s18000.stop_flg |= ST_STOP_FLG_PLAYER_LOCK_U;
        ((GameState *)g_game_state)->s18000.status_flg |= ST_STATUS_FLG_HIDE_HUD;
        g_super_tyrant_rocket_saved_pl_x = px;
        g_super_tyrant_rocket_saved_pl_z = pz;
        g_super_tyrant_rocket_saved_pl_rot = pr;
        g_super_tyrant_rocket_saved_cut_id = ((GameState *)g_game_state)->s20000.cur_cam_cut;
        ((GameState *)g_game_state)->s18000.status_flg |= ST_STATUS_FLG_CUTSCENE_CAM;
        camutil_switch_camera_cut(ST_CAM_ROCKET_INIT);
        g_screen_fade_ctrl.fade_trigger = 1;
        work->phase_step = 1;
        work->timer = 0;
        work->sub_state += 1;
    }
    case ST_ROCKET_CUT_WAIT_FIRE:
        if (work->fire_flag != 0) {
            ((GameState *)g_game_state)->s18000.cutscene_flags |= ST_CUT_FLG_ROCKET_AIM;
        } else {
            ((GameState *)g_game_state)->s18000.cutscene_flags |= ST_CUT_FLG_ROCKET_WAIT;
            work->rocket_timer = 1;
        }
        if (work->rocket_timer == 8) {
            esp_kill_by_bank_id(ST_ESP_BANK_ROCKET_SMOKE, ST_ESP_ID_ROCKET_SMOKE, NULL);
        }
        if (work->rocket_timer > 0) {
            work->rocket_timer += 1;
        }
        if (work->phase_step == 2) {
            work->fire_flag = 1;
            ((GameState *)g_game_state)->s18000.stop_flg &= ~S32_SIGN_BIT_U;
        }
        if (work->phase_step != 3) {
            break;
        }
        ((GameState *)g_game_state)->s18000.stop_flg |= S32_SIGN_BIT_U;
        camutil_switch_camera_cut(ST_CAM_ROCKET_FAR);
        g_screen_fade_ctrl.fade_trigger = 1;
        ((GameState *)g_game_state)->s18000.player_be_flg |= ST_PL_BE_FLG_ROCKET_CUT;
        super_tyrant_position_player_front(work, ST_ROCKET_DIST_FAR);
        work->timer = 0;
        work->sub_state += 1;
    case ST_ROCKET_CUT_SHOT_FAR:
        fx_pos.vx = ST_ROCKET_MUZZLE_X;
        fx_pos.vz = ST_ROCKET_MUZZLE_Z;
        fx_pos.vy = 0;
        if (work->timer == 1) {
            esp_spawn_ext(ST_ESP_ROCKET_FLIGHT, ST_ESP_TAG_ROCKET_FAR, pl + ST_PL_WEAPON_PART_OFS, &fx_pos);
            sndmgr_queue_sfx_3d(ST_SFX_ROCKET_FIRE, &g_player_pos);
        }
        if (work->timer == ST_ROCKET_FAR_FREEZE_T) {
            ((GameState *)g_game_state)->s18000.stop_flg |= ST_STOP_FLG_ROCKET_SLOWMO;
        }
        work->timer += 1;
        if (work->timer == ST_ROCKET_FAR_END_T) {
            work->sub_state += 1;
        }
        break;
    case ST_ROCKET_CUT_CAM_MID:
        ((GameState *)g_game_state)->s18000.stop_flg &= ~ST_STOP_FLG_ROCKET_SLOWMO;
        esp_kill_by_bank_id(ST_ESP_BANK_ROCKET_TRAIL, ST_ESP_ID_ROCKET_TRAIL, NULL);
        esp_kill_by_tag(ST_ESP_TAG_ROCKET_FAR);
        camutil_switch_camera_cut(ST_CAM_ROCKET_MID);
        g_screen_fade_ctrl.fade_trigger = 1;
        super_tyrant_position_player_front(work, ST_ROCKET_DIST_MID);
        work->timer = 0;
        work->sub_state += 1;
    case ST_ROCKET_CUT_SHOT_MID:
        fx_pos.vx = ST_ROCKET_MUZZLE_X;
        fx_pos.vz = ST_ROCKET_MUZZLE_Z;
        fx_pos.vy = 0;
        if (work->timer == 1) {
            esp_spawn_ext(ST_ESP_ROCKET_FLIGHT, ST_ESP_TAG_ROCKET_MID, pl + ST_PL_WEAPON_PART_OFS, &fx_pos);
            sndmgr_queue_sfx_3d(ST_SFX_ROCKET_FIRE, &g_player_pos);
        }
        if (work->timer == 7) {
            ((GameState *)g_game_state)->s18000.stop_flg |= ST_STOP_FLG_ROCKET_SLOWMO;
        }
        work->timer += 1;
        if (work->timer == ST_ROCKET_MID_END_T) {
            work->sub_state += 1;
        }
        break;
    case ST_ROCKET_CUT_CAM_CLOSE:
        ((GameState *)g_game_state)->s18000.stop_flg &= ~ST_STOP_FLG_ROCKET_SLOWMO;
        esp_kill_by_bank_id(ST_ESP_BANK_ROCKET_TRAIL, ST_ESP_ID_ROCKET_TRAIL, NULL);
        esp_kill_by_tag(ST_ESP_TAG_ROCKET_MID);
        camutil_switch_camera_cut(ST_CAM_ROCKET_CLOSE);
        g_screen_fade_ctrl.fade_trigger = 1;
        super_tyrant_position_player_front(work, ST_ROCKET_DIST_CLOSE);
        work->timer = 0;
        work->sub_state += 1;
    case ST_ROCKET_CUT_SHOT_IMPACT:
        fx_pos.vx = ST_ROCKET_MUZZLE_X;
        fx_pos.vz = ST_ROCKET_MUZZLE_Z;
        fx_pos.vy = 0;
        if (work->timer == 1) {
            esp_spawn_ext(ST_ESP_ROCKET_IMPACT, ST_ESP_TAG_ROCKET_CLOSE, pl + ST_PL_WEAPON_PART_OFS, &fx_pos);
            sndmgr_queue_sfx_3d(ST_SFX_ROCKET_FIRE, &g_player_pos);
        }
        work->timer += 1;
        if (work->timer == ST_ROCKET_IMPACT_END_T) {
            work->sub_state += 1;
            esp_kill_by_tag(ST_ESP_TAG_ROCKET_CLOSE);
            pad_rumble_add_small(6, 3);
            pad_rumble_add_ramp(ST_RUMBLE_ROCKET_DUR, ST_RUMBLE_ROCKET_AMP, 0, 0);
        }
        break;
    case ST_ROCKET_CUT_EXPLODE:
        esp_kill_by_tag(ST_ESP_TAG_ROCKET_CLOSE);
        g_screen_fade_ctrl.fade_cmd = 5;
        ((GameState *)g_game_state)->s18000.status_flg |= ST_STATUS_FLG_FLASH;
        work->flags |= ST_BE_FLG_HIDE_BODY;
        fx_pos.vx = work->pos_x.u.lo;
        fx_pos.vy = ST_ROCKET_EXPLODE_Y;
        fx_pos.vz = work->pos_z.u.lo;
        esp_spawn_basic(ST_ESP_EXPLOSION_BLAST, 0, &k_gte_identity_mtx, &fx_pos);
        sndmgr_queue_sfx_3d(ST_SFX_ROCKET_EXPLODE_A, &work->pos_x);
        sndmgr_queue_sfx_3d(ST_SFX_ROCKET_EXPLODE_B, &work->pos_x);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_BASE + 0);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_BASE + 1);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_BASE + 2);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_BASE + 3);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_BASE + 4);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_BASE + 5);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_BASE + 6);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_BASE + 7);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_BASE + 8);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_BASE + 9);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_10);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_11);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_12);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_13);
        esp_kill_by_tag(ST_ESP_TAG_FIRE_14);
        rom_voice_play(0, 3);
        ((GameState *)g_game_state)->s18000.status_flg |= ST_STATUS_FLG_GIB_BURST;
        super_tyrant_init_gibs(work);
        super_tyrant_char_part(work, ST_PART_ROOT);
        super_tyrant_char_part(work, ST_PART_TORSO);
        super_tyrant_char_part(work, ST_PART_SHOULDER);
        super_tyrant_char_part(work, ST_PART_UPPER_ARM);
        super_tyrant_char_part(work, ST_PART_HEAD);
        super_tyrant_char_part(work, ST_PART_CHEST_GIB);
        work->timer = 0;
        work->attr_flags |= ST_ATTR_FLG_HIDDEN;
        work->sub_state += 1;
    case ST_ROCKET_CUT_GIB_BURST:
        super_tyrant_update_gibs(work);
        if (work->timer++ < ST_ROCKET_BURST_END_T) {
            fx_pos.vx = work->pos_x.u.lo + ((s8)actor_rand_u8() * ST_ROCKET_BURST_SPREAD);
            fx_pos.vy = ((s8)actor_rand_u8() * ST_ROCKET_BURST_SPREAD) - ST_ROCKET_BURST_BASE_Y;
            fx_pos.vz = work->pos_z.u.lo + ((s8)actor_rand_u8() * ST_ROCKET_BURST_SPREAD);
            esp_spawn_basic(ST_ESP_EXPLOSION_BLAST, 0, &k_gte_identity_mtx, &fx_pos);
        }
        if (work->timer == ST_ROCKET_GIB_HIDE_T) {
            ((GameState *)g_game_state)->s18000.status_flg &= ~ST_STATUS_FLG_FLASH;
            parts[ST_PART_ROOT].flags = 0;
            parts[ST_PART_TORSO].flags = 0;
            parts[ST_PART_SHOULDER].flags = 0;
            parts[ST_PART_UPPER_ARM].flags = 0;
            parts[ST_PART_HEAD].flags = 0;
            parts[ST_PART_CHEST_GIB].flags = 0;
            super_tyrant_spawn_gib_blood(work);
        }
        if (!(((GameState *)g_game_state)->s18000.status_flg & ST_STATUS_FLG_GIB_BURST)) {
            actor_set_defeated_flag(work);
            ((GameState *)g_game_state)->s18000.player_pos_y = 0;
            ((GameState *)g_game_state)->s18000.player_pos_x = g_super_tyrant_rocket_saved_pl_x;
            ((GameState *)g_game_state)->s18000.player_pos_z = g_super_tyrant_rocket_saved_pl_z;
            ((GameState *)g_game_state)->s18000.player_rot_y = g_super_tyrant_rocket_saved_pl_rot;
            work->cutscene_flag = 0;
            work->sub_state += 1;
        }
        break;
    case ST_ROCKET_CUT_FINISH:
        if (work->phase_step == 4) {
            s32 r;
            g_screen_fade_ctrl.fade_cmd = 2;
            super_tyrant_place_gibs(work, work->saved_x, work->saved_z);
            r = g_super_tyrant_rocket_saved_cut_id;
            work->pos_x.l = work->saved_x;
            work->pos_z.l = work->saved_z;
            camutil_switch_camera_cut(r);
            g_screen_fade_ctrl.fade_trigger = 1;
            ((GameState *)g_game_state)->s18000.stop_flg &= ~S32_SIGN_BIT_U;
            ((GameState *)g_game_state)->s18000.stop_flg &= ~ST_STOP_FLG_PLAYER_LOCK_U;
            ((GameState *)g_game_state)->s18000.player_be_flg &= ~ST_PL_BE_FLG_ROCKET_CUT;
            work->sub_state += 1;
        }
        break;
    }
}

void super_tyrant_player_grab_update(TyrantDamageDispatchWork *work) {
    F5_FPTR_GET(k_super_tyrant_pl_grab_tbl[work->routine.b.routine_1], SuperTyrantDispatchFn)();
}

void super_tyrant_player_impaled(TyrantPlayerImpaledWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    TyrantImpaledPart *parts = F5_PTR_GET(work->parts, TyrantImpaledPart);
    TyrantImpaledVec16 sv;

    sv.vy = ST_PL_IMPALED_BLOOD_Y;
    sv.vz = 0;
    switch (work->routine_2) {
    case ST_PL_IMPALED_INIT:
        work->blood_side_toggle = 0;
        work->blood_tick_cnt = 0;
        sv.vx = ST_PL_IMPALED_BLOOD_X;
        esp_spawn_basic(ST_ESP_IMPALE_SPRAY, 0, &parts->world_mtx, &sv);
        esp_spawn_basic(ST_ESP_IMPALE_SPRAY, 0, &parts->world_mtx, &sv);
        sv.vx = ST_PL_IMPALED_BLOOD_X;
        esp_spawn_basic(ST_ESP_IMPALE_SPRAY, ANGLE_180, &parts->world_mtx, &sv);
        esp_spawn_basic(ST_ESP_IMPALE_SPRAY, ANGLE_180, &parts->world_mtx, &sv);
        work->routine_2++;
    case ST_PL_IMPALED_START_ANIM:
        work->anim_state = 0;
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), FX_ONE);
        work->rot_y += ANGLE_180;
        actor_apply_grapple_offset(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        work->rot_y -= ANGLE_180;
        work->routine_2++;
        break;
    case ST_PL_IMPALED_BLEED_LOOP:
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), FX_ONE);
        if (((u8 *)&work->anim_state)[1] == ST_PL_IMPALED_END_FRAME) {
            work->routine_2++;
        }
        if (++work->blood_tick_cnt == 2) {
            if (work->blood_side_toggle != 0) {
                sv.vx = ST_PL_IMPALED_BLOOD_X;
            } else {
                sv.vx = -ST_PL_IMPALED_BLOOD_X;
            }
            work->blood_tick_cnt = 0;
            work->blood_side_toggle ^= 1;
        }
        if (((u8 *)&work->anim_state)[1] < ST_PL_IMPALED_BLEED_END) {
            esp_spawn_basic(ST_ESP_IMPALE_DRIP_A, 0, &parts->world_mtx, &sv);
            esp_spawn_basic(ST_ESP_IMPALE_DRIP_B, 0, &parts->world_mtx, &sv);
        }
        work->rot_y += ANGLE_180;
        actor_apply_grapple_offset(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), 0);
        work->rot_y -= ANGLE_180;
        break;
    }
}

void super_tyrant_player_knockback_front(TyrantKnockbackFrontWork *work) {
    SVECTOR sv;
    TyrantKnockbackFrontWork *tgt = F5_PTR_GET(work->attacker, TyrantKnockbackFrontWork);
    s16 rot = tgt->rot_y;

    switch (work->routine.b.b2) {
    case ST_PL_KBF_INIT:
        work->anim_state = ST_PL_ANIM_KB_LAUNCH;
        sndmgr_queue_sfx_3d(ST_SFX_PL_KB_LAUNCH, &work->pos_x);
        work->routine.b.b2 = ST_PL_KBF_LAUNCH;
        work->action_timer = 5;
        work->vel_x = ST_PL_KBF_INIT_VEL;
        work->invuln_flags |= S8_SIGN_BIT;
        work->turn_active = 1;
        work->anim_done = 0;
        work->vel_z = 0;
        work->move_flags |= ST_MOVE_FLG_KNOCKBACK;
    case ST_PL_KBF_LAUNCH:
        super_tyrant_apply_knockback_vel(work, rot);
        if (work->anim_done == 0) {
            work->anim_done = skelanim_step_euler_keyframe(work, F5_PTR(void, work->anim_bank_a), F5_PTR(void, work->anim_bank_b), FX_QUARTER);
            if (work->anim_done == 0) {
                work->anim_done = skelanim_step_euler_keyframe(work, F5_PTR(void, work->anim_bank_a), F5_PTR(void, work->anim_bank_b), FX_QUARTER);
            }
        }
        if (--work->action_timer == 0) {
            work->routine.b.b2++;
        }
        work->vel_x -= ST_PL_KBF_LAUNCH_DECEL;
        if (work->coll_flags & 1) {
            work->routine.b.b2 = ST_PL_KBF_WALL_SLAM_START;
            work->turn_active = 0;
        }
        break;
    case ST_PL_KBF_SLIDE_START:
        work->anim_state = ST_PL_ANIM_KB_SLIDE;
        work->action_timer = 0;
        work->turn_active = 0;
        sndmgr_queue_sfx_3d(ST_SFX_PL_SLIDE, &work->pos_x);
        work->routine.b.b2 = ST_PL_KBF_SLIDE_ANIM;
    case ST_PL_KBF_SLIDE_ANIM:
        super_tyrant_apply_knockback_vel(work, rot);
        {
            s32 r = skelanim_step_euler_keyframe(work, F5_PTR(void, work->anim_bank_a), F5_PTR(void, work->anim_bank_b), FX_QUARTER);
            r += skelanim_step_euler_keyframe(work, F5_PTR(void, work->anim_bank_a), F5_PTR(void, work->anim_bank_b), FX_QUARTER);
            work->routine.b.b2 += r;
        }
        sv.vz = 0;
        sv.vx = 0;
        sv.vy = ST_PL_KBF_DUST_Y;
        if ((u16)(work->action_timer++ - 5) < 8U) {
            super_tyrant_spawn_world_esp(work, 4, ST_PL_KBF_DUST_ESP_ID, ST_PL_KBF_DUST_SCALE, 0, 4, &sv);
            super_tyrant_spawn_world_esp(work, 4, ST_PL_KBF_DUST_ESP_ID, ST_PL_KBF_DUST_SCALE, 0, 7, &sv);
        }
        work->vel_x -= ST_PL_KBF_SLIDE_DECEL;
        if (work->vel_x < 0) {
            work->vel_x = 0;
        }
        break;
    case ST_PL_KBF_DONE:
        work->routine.w = RE2_RTN_MOVE_0;
        work->invuln_flags = 0;
        work->move_flags &= ~ST_MOVE_FLG_KNOCKBACK;
        break;
    case ST_PL_KBF_WALL_SLAM_START:
        work->anim_state = ST_PL_ANIM_WALL_SLAM;
        work->routine.b.b2++;
        sndmgr_queue_sfx_3d(ST_SFX_PL_KB_IMPACT, &work->pos_x);
        sndmgr_queue_sfx_3d(ST_SFX_PL_WALL_SLAM, &work->pos_x);
    case ST_PL_KBF_WALL_SLAM_ANIM:
        {
            s32 r = skelanim_step_euler_keyframe(work, F5_PTR(void, work->anim_bank_a), F5_PTR(void, work->anim_bank_b), FX_QUARTER);
            r += skelanim_step_euler_keyframe(work, F5_PTR(void, work->anim_bank_a), F5_PTR(void, work->anim_bank_b), FX_QUARTER);
            if (r != 0) {
                work->routine.b.b2++;
            }
        }
        break;
    case ST_PL_KBF_DOWN_INIT:
        work->anim_state = ST_PL_ANIM_DOWN_LOOP;
        work->action_timer = 0;
        work->routine.b.b2++;
    case ST_PL_KBF_DOWN_STRUGGLE:
        skelanim_step_euler_keyframe(work, F5_PTR(void, work->anim_bank_a), F5_PTR(void, work->anim_bank_b), ST_SKEL_STEP_BLEND_QUARTER);
        {
            s32 d = actor_check_struggle_input() * 5 + 1;
            work->action_timer -= d;
        }
        if (work->action_timer < 0) {
            work->routine.b.b2 = ST_PL_KBF_GETUP_START;
        }
        break;
    case ST_PL_KBF_GETUP_START:
        work->anim_state = ST_PL_ANIM_GETUP;
        work->invuln_flags = 0;
        work->routine.b.b2++;
    case ST_PL_KBF_GETUP_ANIM:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, work->anim_bank_a), F5_PTR(void, work->anim_bank_b), FX_QUARTER) != 0) {
            work->routine.b.b2 = ST_PL_KBF_STAND_BLEND;
            work->anim_state = ST_PL_ANIM_STAND_BLEND;
        }
        break;
    case ST_PL_KBF_STAND_BLEND:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, work->stand_anim_a), F5_PTR(void, work->stand_anim_b), ST_SKEL_STEP_BLEND_QUARTER) != 0 ||
            skelanim_step_euler_keyframe(work, F5_PTR(void, work->stand_anim_a), F5_PTR(void, work->stand_anim_b), ST_SKEL_STEP_BLEND_QUARTER) != 0) {
            work->routine.b.b2 = ST_PL_KBF_DONE;
        }
        break;
    }
    if (work->turn_active != 0) {
        actor_turn_toward_xz(work, tgt->pos_x, tgt->pos_z, ST_TURN_RATE_MED);
    }
}

void super_tyrant_player_knockback_back(TyrantKnockbackBackWork *work) {
    s32 r;
    u16 attacker_yaw;

    attacker_yaw = F5_PTR_GET(work->attacker, TyrantKnockbackBackWork)->rot_y;
    switch (work->routine.b.b2) {
    case ST_PL_KBB_INIT:
        sndmgr_queue_sfx_3d(ST_SFX_PL_KB_IMPACT, work->pos);
        work->anim_state = ST_PL_ANIM_STAND_BLEND;
        work->routine.b.b2 = ST_PL_KBB_LAUNCH;
        work->decel_timer = ST_PL_KBB_DECEL_TICKS;
        work->vel_x = ST_PL_KBB_INIT_VEL;
        work->vel_z = 0;
        work->invuln_flags |= S8_SIGN_BIT;
        work->move_flags |= ST_MOVE_FLG_KNOCKBACK;
        work->turn_active = 1;
    case ST_PL_KBB_LAUNCH:
        super_tyrant_apply_knockback_vel(work, (s16)attacker_yaw);
        work->routine.b.b2 += skelanim_step_euler_keyframe(work, F5_PTR(void, work->anim_bank_a), F5_PTR(void, work->anim_bank_b), FX_QUARTER);
        if (--work->decel_timer > 0) {
            work->vel_x -= ST_PL_KBB_DECEL_EARLY;
        } else {
            work->vel_x -= ST_PL_KBB_DECEL_LATE;
        }
        if (work->vel_x < 0) {
            work->vel_x = 0;
        }
        break;
    case ST_PL_KBB_GETUP_START:
        work->anim_state = ST_PL_ANIM_GETUP;
        work->turn_active = 0;
        work->invuln_flags = 0;
        work->routine.b.b2 += 1;
    case ST_PL_KBB_GETUP_ANIM:
        r = skelanim_step_euler_keyframe(work, F5_PTR(void, work->anim_bank_a), F5_PTR(void, work->anim_bank_b), FX_QUARTER);
        r += skelanim_step_euler_keyframe(work, F5_PTR(void, work->anim_bank_a), F5_PTR(void, work->anim_bank_b), FX_QUARTER);
        if (r != 0) {
            work->anim_state = ST_PL_ANIM_STAND_BLEND;
            work->routine.b.b2 += 1;
        }
        break;
    case ST_PL_KBB_STAND_BLEND:
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, work->stand_anim_a), F5_PTR(void, work->stand_anim_b), ST_SKEL_STEP_BLEND_QUARTER) != 0 ||
            skelanim_step_euler_keyframe(work, F5_PTR(void, work->stand_anim_a), F5_PTR(void, work->stand_anim_b), ST_SKEL_STEP_BLEND_QUARTER) != 0) {
            work->routine.w = RE2_RTN_MOVE_0;
            work->invuln_flags = 0;
            work->move_flags &= ST_MOVE_FLG_KNOCKBACK_CLR;
        }
        break;
    }
    if (work->turn_active != 0) {
        actor_turn_toward_yaw(work, (s16)attacker_yaw, ST_TURN_RATE_MED);
    }
}

void super_tyrant_end_stub(void) {

}
