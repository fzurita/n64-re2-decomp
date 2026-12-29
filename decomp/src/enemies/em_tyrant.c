/* enemies/em_tyrant.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* 12-bit angle helpers & bit shifts */
#define ANGLE_SIGN_EXT_MASK            0xF000
#define ANGLE_OVER_180                 (ANGLE_180 + 1)
#define TYRANT_ESP_TYPE_SHIFT          24
#define TYRANT_ESP_SEQ_SHIFT           16
#define TYRANT_U32_MSB_SHIFT           31
#define TYRANT_HALFWORD_SHIFT          16

/* Packed routine state words */
#define TYRANT_RTN_HEAVY_SMASH         0x01030000
#define TYRANT_RTN_RIGHT_HOOK          0x01040000
#define TYRANT_RTN_LEFT_HOOK           0x01050000
#define TYRANT_RTN_CORNER_SLAM         0x01060000
#define TYRANT_RTN_LUNGE_PUNCH         0x01080000
#define TYRANT_RTN_FINISHER            0x01100000
#define PL_RTN_EVENT_0                 0x05000000
#define PL_RTN_EVENT_FINISHER          0x05020000

/* Skeleton part indices & geometry bounds */
#define TYRANT_PART_TORSO              9
#define TYRANT_PART_RIGHT_HAND         12
#define TYRANT_PART_LEFT_HAND          15
#define TYRANT_TORSO_HALF_XZ           0x14
#define TYRANT_TORSO_HEIGHT            0x230
#define TYRANT_TORSO_DEPTH             0x138
#define TYRANT_COL_RADIUS              0x2BC
#define TYRANT_COL_HEIGHT              0x6A4
#define TYRANT_SIGHT_RANGE             0x320
#define TYRANT_BG_COL_RADIUS           0x400
#define TYRANT_GROUND_CLAMP_OFS        3000
#define TYRANT_INIT_BE_FLAGS           0x1C000000
#define TYRANT_SHADOW_PACKED_SIZE      0x02EE0226
#define TYRANT_PART_FLAG_SKINNED       0x4000

/* Encounter HP thresholds, flags, and room IDs */
#define TYRANT_HP_BASE_OFFSET          0x4E20
#define TYRANT_HP_TIER0                0x4F1A
#define TYRANT_GAME_FLAG_HARD          0x20
#define TYRANT_SCENARIO_PAUSE_FLAG     0x20000000
#define TYRANT_BLEED_STATUS_FLAG       0x40
#define TYRANT_EVENT_FLAG_HELI         0x100
#define TYRANT_FINISHER_GAME_FLAGS     0x04000100
#define TYRANT_SCA_WALL_MASK           0x8000
#define TYRANT_TYPE_TIER_MASK          0x300
#define TYRANT_TYPE_TIER_CLEAR         0xFCFF
#define TYRANT_TYPE_TIER_1             0x100
#define TYRANT_TYPE_TIER_2             0x200
#define TYRANT_TYPE_FLAG_SCRIPTED      0x4000
#define TYRANT_TYPE_FLAG_SCRIPTED_CLR  0xBFFF
#define TYRANT_AI_FLAG_TIER1           0x06
#define TYRANT_AI_FLAG_TIER2           0x4B
#define TYRANT_AI_FLAG_TIER3           0x1A
#define TYRANT_AI_FLAG_COMBO_READY     0x20
#define TYRANT_AI_FLAG_COMBO_CLEAR     0xFFDF
#define TYRANT_AI_FLAG_ALLOW_COMBO     0x40
#define TYRANT_AI_FLAG_MUTE_SFX        0x80
#define TYRANT_DMG_FLAG_HEAVY          0x20
#define TYRANT_BE_FLAG_HELI            0x408
#define TYRANT_BE_FLAG_CUTSCENE        0x0A
#define TYRANT_DISP_FLAG_STAND         0x80
#define TYRANT_PL_SUB_FLAG_GRABBED     0x12
#define TYRANT_PL_SUB_FLAG_GRAB_CLR    0xED

#define TYRANT_ROOM_1_17               0x117
#define TYRANT_ROOM_1_0D               0x10D
#define TYRANT_ROOM_5_07               0x507
#define TYRANT_ROOM_1_09               0x109
#define TYRANT_ROOM_2_0D               0x20D
#define TYRANT_ROOM_2_0C               0x20C
#define TYRANT_ROOM_6_02               0x602

/* Hit FX, blood, flame, spark, and SFX parameters */
#define TYRANT_FLINCH_BAG_MAX_REM_U    0x21U
#define TYRANT_BLOOD_TBL_TOTAL         0x24
#define TYRANT_BLOOD_TBL_HALF          0x12
#define TYRANT_BLOOD_SCALE_STD         0x1000
#define TYRANT_BLOOD_SCALE_SHOTGUN_2   0x1400
#define TYRANT_BLOOD_SCALE_SHOTGUN_1   0x1500
#define TYRANT_BLOOD_SCALE_MAGNUM      0x1600
#define TYRANT_FLAME_ESP_BASE          0x05040000
#define TYRANT_SPARK_ESP_BASE          0x06000000
#define TYRANT_SPARK_FX_END_STEP       0x18
#define TYRANT_HIT_ESP_IMPACT          0x2400
#define TYRANT_HIT_ESP_CRUSH           0x2800
#define TYRANT_HIT_ESP_SLAM_EXTRA      0x2B00
#define TYRANT_SLAM_EXTRA_VY_OFS       100
#define TYRANT_PL_SFX_DEATH_BASE       0x04000001
#define TYRANT_PL_SFX_KB_FRONT         0x04010001
#define TYRANT_PL_SFX_KB_BACK          0x04020001

/* Combat ranges, angles, timers, hit windows, damages, and rumble */
#define TYRANT_SWEEP_EXTRA_BASE        0x1F4
#define TYRANT_SEL_SLAM_ANG            0x2AA
#define TYRANT_SEL_SLAM_DIST_U         0x7D0U
#define TYRANT_SEL_SLAM_HP             0x47
#define TYRANT_SEL_SLAM_PROBE_PAD      0x12C
#define TYRANT_SEL_SMASH_HP            0x33
#define TYRANT_SEL_CLOSE_DIST_U        0x898U
#define TYRANT_SEL_HOOK_HP_HIGH        0x29
#define TYRANT_SEL_HOOK_ANG_WIDE       0x320
#define TYRANT_SEL_HOOK_ANG_MIN        0x24
#define TYRANT_SEL_HOOK_DIST_NEAR_U    0x640U
#define TYRANT_SEL_HOOK_ANG_LOW        0x1F4
#define TYRANT_SEL_TURN_SPEED          0x20
#define TYRANT_SEL_LUNGE_HP            0x51
#define TYRANT_SEL_LUNGE_DIST_MIN_U    0xC80U
#define TYRANT_SEL_LUNGE_DIST_MAX_U    0xE74U
#define TYRANT_SEL_LUNGE_ANG           0xC8

#define TYRANT_WALK_MAX_DIST_T1_U      0x1965U
#define TYRANT_WALK_MAX_DIST_STD_U     0x157DU
#define TYRANT_APPROACH_STOP_DIST_U    0xED8U
#define TYRANT_AVOID_YAW_STEP          0x50
#define TYRANT_AVOID_RESET_TICKS       0x10
#define TYRANT_AVOID_TURN_TICKS        0x3D
#define TYRANT_AVOID_WALK_WRAP_TICKS   0x5D
#define TYRANT_AVOID_APPR_WRAP_TICKS   0x31
#define TYRANT_WALK_TURN_SPEED         0x30

#define TYRANT_SMASH_ABORT_FRAMES_U    0x33U
#define TYRANT_SMASH_ABORT_ANG         0x353
#define TYRANT_SMASH_ABORT_DIST_U      0x1068U
#define TYRANT_SMASH_ABORT_CD          0x1E
#define TYRANT_SMASH_HIT_MIN_FRAME     0x38
#define TYRANT_SMASH_HIT_MAX_FRAME     0x3B
#define TYRANT_SMASH_HIT_RADIUS        0x352
#define TYRANT_SMASH_DAMAGE            0x32

#define TYRANT_HOOK_COOLDOWN           35
#define TYRANT_HOOK_SWEEP_MAX_FRAME    14
#define TYRANT_HOOK_SWEEP_ARC_PAD      600
#define TYRANT_HOOK_DAMAGE             20
#define TYRANT_HOOK_VEL_Z              0x64
#define TYRANT_RUMBLE_HOOK_MAG         220
#define TYRANT_RUMBLE_RAMP_END         40
#define TYRANT_RUMBLE_COMBO2_FRAMES    0x0C
#define TYRANT_RUMBLE_COMBO2_MAG       0xA0

#define TYRANT_SLAM_HIT_MIN_FRAME      47
#define TYRANT_SLAM_HIT_MAX_FRAME      50
#define TYRANT_SLAM_HIT_RADIUS         550
#define TYRANT_SLAM_DAMAGE             40
#define TYRANT_SLAM_COOLDOWN           50

#define TYRANT_COMBO_HIT_MIN_FRAME     0x0E
#define TYRANT_COMBO_HIT_MAX_FRAME     0x13
#define TYRANT_COMBO_HIT_RADIUS        0x3B6
#define TYRANT_COMBO_DAMAGE            10
#define TYRANT_COMBO_FOLLOWUP_FRAME    0x16

#define TYRANT_LUNGE_COOLDOWN          0xC8
#define TYRANT_LUNGE_TURN_SPEED        0x18
#define TYRANT_LUNGE_HIT_MIN_FRAME     0x15
#define TYRANT_LUNGE_HIT_MAX_FRAME     0x19
#define TYRANT_LUNGE_HIT_RADIUS        0x2EE
#define TYRANT_LUNGE_DAMAGE            0x1E

/* Scripted scenes, drops, finisher, and knockback constants */
#define TYRANT_HELI_START_X            (-23867)
#define TYRANT_HELI_START_Y            (-11400)
#define TYRANT_HELI_START_Z            504
#define TYRANT_HELI_DESCEND_Y_STEP     1000
#define TYRANT_HELI_HOLD_FRAME         51
#define TYRANT_HELI_LOOP_FRAME         50
#define TYRANT_HELI_HOLD_TICKS         10
#define TYRANT_HELI_LAND_X             (-25650)
#define TYRANT_HELI_LAND_Y             (-14401)
#define TYRANT_HELI_LAND_Z             (-4200)
#define TYRANT_HELI_LAND_YAW           3104

#define TYRANT_CEIL_START_Y            (-0xFA0)
#define TYRANT_DROP_FALL_Y_STEP        0x3E8
#define TYRANT_DROP_FRAME_HOLD         0x33
#define TYRANT_FA_INIT_Y               (-0x61A8)
#define TYRANT_FA_DROP_START_Y         (-0x5DC0)
#define TYRANT_FA_LAND_Y               (-0x4650)
#define TYRANT_FA_GRAB_LOOP_FRAME      0x19
#define TYRANT_WALL_BURST_START_FRAME  0x1A

#define TYRANT_FINISH_FRONT_OFS_X      0x640
#define TYRANT_FINISH_FRONT_OFS_Z      0x12C
#define TYRANT_FINISH_BACK_OFS_X       0x7D0
#define TYRANT_FINISH_BACK_OFS_Z       0x10E
#define TYRANT_FINISH_BACK_OFS_Y       0x82
#define TYRANT_FINISH_MOVE_SPEED_ALIGN 0x12C
#define TYRANT_FINISH_MOVE_SPEED_CRUSH 0xFA
#define TYRANT_FINISH_YAW_OFS          0x60
#define TYRANT_FINISH_YAW_SPEED        0x30
#define TYRANT_FINISH_CRUSH_END_FRAME  0x3F
#define TYRANT_FINISH_CRUSH_ESP_FRAME  0x32
#define TYRANT_FINISH_CRUSH_RMB_FRAME  0x2D
#define TYRANT_FINISH_RMB_L_FRAMES     0x0A
#define TYRANT_FINISH_RMB_DELAY_1      0x2E
#define TYRANT_FINISH_RMB_DUR_1        0x10
#define TYRANT_FINISH_RMB_MAG_1        0xC8
#define TYRANT_FINISH_RMB_END_1        0x5A
#define TYRANT_FINISH_RMB_DUR_2        0x28
#define TYRANT_FINISH_RMB_MAG_2        0x64
#define TYRANT_FINISH_RMB_DELAY_2      0x3E
#define TYRANT_FINISH_HOLD_END_FRAME   0x95
#define TYRANT_FINISH_HOLD_LOOP_FRAME  0x74

#define TYRANT_PLDEATH_TURN_FAST       0x40
#define TYRANT_PLDEATH_TURN_SLOW       0x10
#define TYRANT_PLDEATH_FALL_END_FRAME  0x1A
#define TYRANT_PLDEATH_HOLD_TICKS      0x24
#define TYRANT_PLDEATH_DROP_END_FRAME  0x0C

#define TYRANT_KB_FRONT_INIT_VEL_X     (-0x258)
#define TYRANT_KB_FRONT_FLY_ACCEL_X    0x70
#define TYRANT_KB_FRONT_SLIDE_ACCEL_X  0x0F
#define TYRANT_KB_BACK_INIT_VEL_X      0x1F4
#define TYRANT_KB_BACK_DECEL_AIR       0x1E
#define TYRANT_KB_BACK_DECEL_GND       0x3C

/* Animation IDs, packed states, and skelanim playback flags */
#define TYRANT_ANIM_ID_SMASH_SCRIPT    0x0C
#define TYRANT_ANIM_ID_FINISHER_HOLD   0x0D
#define TYRANT_ANIM_ID_DROP            0x0E
#define TYRANT_ANIM_ID_COMBO           0x0F
#define TYRANT_ANIM_ID_WALL_BURST      0x10
#define TYRANT_ANIM_ID_KNEEL_FALL      0x0A
#define TYRANT_ANIM_ID_KNEEL_RISE      0x0B

#define TYRANT_ANIM_STATE_UNSET        0xFF000000
#define TYRANT_ANIM_STATE_INIT         0x01000000
#define TYRANT_ANIM_STATE_DROP_HOLD    0x0E330000
#define TYRANT_ANIM_STATE_SWALK_POSE   0x1F00
#define TYRANT_ANIM_STATE_FA_RISE      0x01000F00
#define TYRANT_ANIM_STATE_FA_GRAB      0x02000300
#define TYRANT_ANIM_STATE_FA_THROW     0x03000300
#define TYRANT_ANIM_STATE_FA_FALL      0x04000000
#define TYRANT_ANIM_STATE_FA_END       0x300
#define TYRANT_ANIM_STATE_FB_GRAB      0x01000700
#define TYRANT_ANIM_STATE_FB_END       0x000A0000
#define TYRANT_ANIM_STATE_PL_LIFT      0x00100300
#define TYRANT_ANIM_STATE_PL_DROP      0x05000300
#define TYRANT_ANIM_STATE_KB_FRONT     0x02000300
#define TYRANT_ANIM_STATE_KB_SLIDE     0x03000300
#define TYRANT_ANIM_STATE_KB_BACK      0x04000300
#define TYRANT_ANIM_STATE_KB_ROLL      0x01000300
#define TYRANT_ANIM_STATE_KB_GETUP     0x06000300

#define TYRANT_SKEL_FLAG_POSE          0x80
#define TYRANT_SKEL_FLAG_INIT          0x100
#define TYRANT_SKEL_FLAG_FB_GRAB       0x200
#define TYRANT_SKEL_FLAG_STD           0x400
#define TYRANT_SKEL_FLAG_FAST          0x1000
#define TYRANT_SKEL_FLAG_PL_GETUP      0x10400
#define TYRANT_ANIM_BLEND_STD          0x0F
#define TYRANT_ANIM_BLEND_LONG         0x1F

enum TyrantBleedStep {
    TYRANT_BLEED_START  = 0,
    TYRANT_BLEED_TICK_1 = 4,
    TYRANT_BLEED_TICK_2 = 7,
    TYRANT_BLEED_END    = 10
};

enum TyrantEncounterTier {
    TYRANT_TIER_BASE        = 0,
    TYRANT_TIER_ENCOUNTER_1 = 1,
    TYRANT_TIER_ENCOUNTER_2 = 2,
    TYRANT_TIER_ENCOUNTER_3 = 3
};

enum TyrantWalkStep {
    TYRANT_WALK_INIT = 0,
    TYRANT_WALK_LOOP = 1
};

enum TyrantApproachStep {
    TYRANT_APPROACH_INIT = 0,
    TYRANT_APPROACH_LOOP = 1
};

enum TyrantSmashStep {
    TYRANT_SMASH_INIT   = 0,
    TYRANT_SMASH_SWING  = 1,
    TYRANT_SMASH_FINISH = 2,
    TYRANT_SMASH_ABORT  = 3
};

enum TyrantHookStep {
    TYRANT_HOOK_INIT  = 0,
    TYRANT_HOOK_SWING = 1
};

enum TyrantCornerSlamStep {
    TYRANT_SLAM_INIT    = 0,
    TYRANT_SLAM_STRIKE  = 1,
    TYRANT_SLAM_RECOVER = 2
};

enum TyrantComboPunchStep {
    TYRANT_COMBO_INIT      = 0,
    TYRANT_COMBO_FIRST_HIT = 1,
    TYRANT_COMBO_FOLLOWUP  = 2
};

enum TyrantLungePunchStep {
    TYRANT_LUNGE_INIT   = 0,
    TYRANT_LUNGE_STRIKE = 1,
    TYRANT_LUNGE_FINISH = 2
};

enum TyrantHeliDropStep {
    TYRANT_HELI_INIT         = 0,
    TYRANT_HELI_WAIT_TRIGGER = 1,
    TYRANT_HELI_DESCEND      = 2
};

enum TyrantScriptWalkStep {
    TYRANT_SWALK_INIT       = 0,
    TYRANT_SWALK_WAIT_START = 1,
    TYRANT_SWALK_WALK_IN    = 2,
    TYRANT_SWALK_SCENE_POSE = 3,
    TYRANT_SWALK_WALK_OUT   = 4
};

enum TyrantCeilingDropStep {
    TYRANT_CEIL_INIT         = 0,
    TYRANT_CEIL_WAIT_TRIGGER = 1,
    TYRANT_CEIL_DESCEND      = 2,
    TYRANT_CEIL_LAND         = 3,
    TYRANT_CEIL_WAIT_RESUME  = 4
};

enum TyrantScriptSmashStep {
    TYRANT_SSMASH_INIT   = 0,
    TYRANT_SSMASH_WAIT   = 1,
    TYRANT_SSMASH_WALK   = 2,
    TYRANT_SSMASH_WINDUP = 3,
    TYRANT_SSMASH_STRIKE = 4,
    TYRANT_SSMASH_FINISH = 5
};

enum TyrantFoundryAStep {
    TYRANT_FA_INIT       = 0,
    TYRANT_FA_WAIT_DROP  = 1,
    TYRANT_FA_DESCEND    = 2,
    TYRANT_FA_LAND       = 3,
    TYRANT_FA_WAIT_WALK  = 4,
    TYRANT_FA_WALK       = 5,
    TYRANT_FA_STAGGER    = 6,
    TYRANT_FA_WAIT_RISE  = 7,
    TYRANT_FA_RISE       = 8,
    TYRANT_FA_WAIT_TURN  = 9,
    TYRANT_FA_APPROACH   = 10,
    TYRANT_FA_GRAB_HOLD  = 11,
    TYRANT_FA_THROW      = 12,
    TYRANT_FA_WAIT_PUSH  = 13,
    TYRANT_FA_PREP_FALL  = 14,
    TYRANT_FA_DELAY_FALL = 15,
    TYRANT_FA_FALL_OVER  = 16,
    TYRANT_FA_FALL_END   = 17
};

enum TyrantFoundryBStep {
    TYRANT_FB_INIT        = 0,
    TYRANT_FB_WAIT_WALK   = 1,
    TYRANT_FB_WALK_1      = 2,
    TYRANT_FB_SMASH       = 3,
    TYRANT_FB_WAIT_WALK_2 = 4,
    TYRANT_FB_WALK_2      = 5,
    TYRANT_FB_GRAB        = 6,
    TYRANT_FB_WAIT_TURN   = 7,
    TYRANT_FB_WALK_3      = 8,
    TYRANT_FB_FALL_BACK   = 9,
    TYRANT_FB_ROTATE      = 10,
    TYRANT_FB_FALL_END    = 11
};

enum TyrantWallBurstStep {
    TYRANT_WALL_INIT  = 0,
    TYRANT_WALL_WAIT  = 1,
    TYRANT_WALL_BURST = 2,
    TYRANT_WALL_DONE  = 3
};

enum TyrantFinisherStep {
    TYRANT_FINISH_INIT  = 0,
    TYRANT_FINISH_ALIGN = 1,
    TYRANT_FINISH_CRUSH = 2,
    TYRANT_FINISH_HOLD  = 3
};

enum TyrantScriptStandStep {
    TYRANT_STAND_INIT = 0,
    TYRANT_STAND_WAIT = 1,
    TYRANT_STAND_IDLE = 2
};

enum TyrantPlayerDeathStep {
    TYRANT_PLDEATH_INIT       = 0,
    TYRANT_PLDEATH_FALL       = 1,
    TYRANT_PLDEATH_GRAB_START = 2,
    TYRANT_PLDEATH_LIFT       = 3,
    TYRANT_PLDEATH_HOLD       = 4,
    TYRANT_PLDEATH_DROP_START = 5,
    TYRANT_PLDEATH_DROP_PLAY  = 6
};

enum TyrantFlinchLightStep {
    TYRANT_FLINCH_LT_INIT = 0,
    TYRANT_FLINCH_LT_PLAY = 1,
    TYRANT_FLINCH_LT_DONE = 2
};

enum TyrantFlinchHeavyStep {
    TYRANT_FLINCH_HV_PLAY = 0,
    TYRANT_FLINCH_HV_DONE = 1
};

enum TyrantKneelDownStep {
    TYRANT_KNEEL_INIT      = 0,
    TYRANT_KNEEL_FALL      = 1,
    TYRANT_KNEEL_DOWN_WAIT = 2,
    TYRANT_KNEEL_RISE_WAIT = 3,
    TYRANT_KNEEL_RISE_PLAY = 4,
    TYRANT_KNEEL_DONE      = 5
};

enum TyrantKnockbackFrontStep {
    TYRANT_KB_FRONT_INIT       = 0,
    TYRANT_KB_FRONT_FLY        = 1,
    TYRANT_KB_FRONT_SLIDE_INIT = 2,
    TYRANT_KB_FRONT_SLIDE      = 3,
    TYRANT_KB_FRONT_RECOVER    = 4
};

enum TyrantKnockbackBackStep {
    TYRANT_KB_BACK_INIT     = 0,
    TYRANT_KB_BACK_FLY      = 1,
    TYRANT_KB_BACK_LAND     = 2,
    TYRANT_KB_BACK_LAND_ALT = 4,
    TYRANT_KB_BACK_ROLL     = 5,
    TYRANT_KB_BACK_GETUP    = 6
};

typedef union {
    s32 w;
    struct { s16 hi, lo; } h;
} WordHalf;
typedef union {
    u32 w;
    struct {
        u8 b0;
        u8 b1;
        u8 b2;
        u8 b3;
    } b;
} U32Parts;
typedef void (*TyrantFxCb)(void *);
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0x14];
    WordHalf world_x;
    WordHalf world_y;
    WordHalf world_z;
    u8 pad58[0xD8];
    s16 off_x;
    s16 off_z;
    s16 half_x;
    s16 half_z;
    s16 height;
    s16 depth;
    u8 pad13C[0x3C];
} TyrantPart;
typedef struct {
    s32 be_flg;
    U32Parts routine;
    u8 pad08[8];
    s32 disp_flags;
    u8 pad14[0x14];
    WordHalf pos_x;
    s32 pos_y;
    WordHalf pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x13C];
    s32 anim_data_ptr;
    u8 pad1A8[2];
    u16 type_flags;
    u8 pad1AC[4];
    F5_PTR_CELL(void) avoid_rect;
    u8 pad1B4[0x2C];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    U32Parts anim_state;
    u8 pad1EC[6];
    s16 hp;
    s16 state_timer;
    s16 walk_timer;
    u8 pad1F8[0x20];
    s32 bone_data_ptr;
    u8 pad21C[8];
    s32 grab_anim_a;
    s32 grab_anim_b;
    u8 pad22C[8];
    F5_PTR_CELL(TyrantPart) parts;
    u8 pad238[0x24];
    u8 sub_flags;
    u8 pad25D;
    s16 ground_y;
    s16 nav_target_x;
    s16 nav_target_z;
    u8 pad264[8];
    u16 damage_flags;
    u8 hit_zone;
    u8 hit_cooldown;
    union {
        s16 s;
        u16 u;
    } script_trigger;
    s16 script_done;
    u8 pad274[0x18];
    u32 player_dist;
    u8 pad290[8];
    s32 saved_routine;
    u8 pad29C[0x18];
    s32 prev_state_word;
    s16 prev_hand_x;
    s16 prev_hand_z;
    F5_FPTR_CELL(TyrantFxCb) fx_cb;
    u8 pad2C0[4];
    u8 fx_step;
    u8 hit_weapon_id;
    s8 punch_cooldown;
    u8 charge_cooldown;
} TyrantActor;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 yaw_ofs;
    s32 part_idx;
} TyrantEspEntry;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
    s16 param;
    s32 part_idx;
} TyrantFlameFxEntry;
typedef struct {
    u8 pad00[0x4C];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x178 - 0x58];
} TyrantSweepPart;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1B5];
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 state_timer;
    u8 pad1F6[0x3E];
    F5_PTR_CELL(TyrantSweepPart) parts;
    u8 pad238[0x54];
    u32 player_dist;
    u8 pad290[0x28];
    s16 prev_hand_x;
    s16 prev_hand_z;
} TyrantSweepWork;
typedef struct { u8 pad0[0x2A]; s16 x; u8 pad1[6]; s16 z; u8 pad2[0x32]; u16 rot_y; } TyrantAngleWork;
typedef struct { u8 pad[4]; U32Parts routine; u8 pad2[0x248]; F5_PTR_CELL(void) attacker; } TyrantStaggerPlayer;
typedef struct {
    u8 pad0[0x4E];
    s16 world_x_lo;
    u8 pad50[6];
    s16 world_z_lo;
    u8 pad58[0x120];
} TyrantKnockbackPart;
typedef struct {
    u8 pad0[4];
    U32Parts routine;
    u8 pad8[0x22];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    s16 prev_pos_x;
    s16 prev_pos_y;
    s16 prev_pos_z;
    u8 pad3A[0x2C];
    s16 rot_y;
    u8 pad68[0x1BC];
    s32 grab_anim_a;
    s32 grab_anim_b;
    u8 pad22C[8];
    F5_PTR_CELL(TyrantKnockbackPart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(void) attacker;
} TyrantKnockbackWork;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct {
    u8 pad0[6];
    u16 yaw_ofs;
    s32 part_idx;
} TyrantHitBloodEntry;
typedef struct {
    u8 pad[0x18264];
    s32 status_flags;
} TyrantBleedGameState;
typedef struct {
    u8 pad0[0x26E];
    u8 hit_zone;
    u8 pad26F[0x4D];
    F5_FPTR_CELL(TyrantFxCb) fx_cb;
    u8 pad2C0[4];
    u8 fx_step;
} TyrantBleedWork;
typedef struct {
    u8 pad[8];
    u16 part_idx;
    u16 flags;
} TyrantSparkFxEntry;
typedef struct {
    u16 x;
    u16 z;
    u16 w;
    u16 d;
} Rect;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x148];
    F5_PTR_CELL(Rect) avoid_rect;
} TyrantAvoidWork;
typedef struct {
    u8 pad0[4];
    u8 routine_0;
    u8 pad5[0x23];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    s16 prev_pos_x;
    u8 pad36[2];
    s16 prev_pos_z;
    u8 pad3A[0x16A];
    s32 anim_data_ptr;
    u8 pad1A8[0x70];
    s32 bone_data_ptr;
    u8 pad21C[0x53];
    u8 hit_cooldown;
    u8 pad270[0x4C];
    F5_FPTR_CELL(TyrantFxCb) fx_cb;
    u16 ai_flags;
    s16 move_delta;
    u8 pad2C4[2];
    u8 punch_cooldown;
    u8 charge_cooldown;
    u8 grab_cooldown;
    u8 heavy_cooldown;
} TyrantUpdateWork;
typedef struct {
    u8 pad0[0x19A60];
    u32 scenario_flags;
} TyrantUpdateGameState;
typedef void (*TyrantPlGrabCb)(void);
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x284];
        s32 scale_param;
        u8 pad288[0x78];
        F5_FPTR_CELL(TyrantPlGrabCb) pl_grab_cb;
        u8 pad304[0x1738];
        u32 game_flags;
        u8 pad1A40[0x264];
        s32 pl_grab_anim_a;
        s32 pl_grab_anim_b;
    } s18000;
    u8 pad19CAC[0x6354];
    struct {
        u8 pad00[0x15F8];
        s16 stage_no;
        s16 room_no;
    } s20000;
} TyrantInitGameState;
typedef struct {
    u8 pad_00[0x130];
    s16 off_x;
    s16 off_z;
    s16 half_x;
    s16 half_z;
    s16 height;
    s16 depth;
} TyrantPartBounds;

typedef struct {
    u8 pad_00[5];
    u8 sub_routine;
} TyrantSelectSub;

typedef struct {
    u8 pad_00[4];
    s32 state_word;
    u8 pad_08[0x22];
    s16 pos_x_lo;
    u8 pad_2C[6];
    s16 pos_z_lo;
    u8 pad_34[0x176];
    u16 type_flags;
    u8 pad_1AC[0xB4];
    s16 nav_target_x;
    s16 nav_target_z;
    u8 pad_264[0x28];
    u32 player_dist;
    u8 pad_290[0x30];
    u16 ai_flags;
    u8 pad_2C2[4];
    u8 punch_cooldown;
    u8 charge_cooldown;
    u8 grab_cooldown;
    u8 heavy_cooldown;
} TyrantSelectActor;

typedef struct {
    u8 pad_00[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x102];
    u16 hit_radius;
} TyrantTargetPlayer;

typedef struct {
    u8 pad_00[0x11EE];
    u16 hand_x;
    u16 pad_11F0;
    u16 hand_y;
    u16 pad_11F4;
    u16 hand_z;
} TyrantHandParts;

typedef void (*TyrantRenderCb)(TyrantActor *);
typedef struct {
    u32 be_flg;
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } bytes;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x100];
    s16 col_ofs_x;
    s16 col_ofs_y;
    s16 col_ofs_z;
    s16 col_rad_x;
    s16 col_rad_y;
    s16 col_rad_z;
    s16 col_floor;
    s16 col_ceil;
    u8 pad13C[0x68];
    s32 anim_data_ptr;
    u8 pad1A8[2];
    u16 type_flags;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x14];
    u8 shadow_work[0x10];
    s32 bone_data_ptr;
    s32 alt_anim_data_ptr;
    s32 alt_bone_data_ptr;
    s32 grab_anim_a;
    s32 grab_anim_b;
    u8 pad22C[8];
    F5_PTR_CELL(TyrantPart) parts;
    u8 pad238[0x1C];
    F5_PTR_CELL(void) target_actor;
    u8 pad258[4];
    s8 sub_flags;
    s8 floor_id;
    u8 pad25E[6];
    s16 ai_var_0;
    u8 pad266[2];
    s16 ai_var_1;
    u8 pad26A[2];
    s16 ai_var_2;
    u8 pad26E[0x16];
    s32 scale_param;
    u8 pad288[2];
    s16 sight_range;
    u8 pad28C[0x18];
    F5_FPTR_CELL(TyrantRenderCb) render_cb;
    u8 pad2A8[0x10];
    s16 prev_hand_x;
    s16 prev_hand_z;
    s32 fx_cb;
    u16 ai_flags;
    u8 pad2C2[2];
    s8 fx_step;
    u8 pad2C5[1];
    s8 punch_cooldown;
    s8 charge_cooldown;
    s8 grab_cooldown;
    s8 heavy_cooldown;
} TyrantInitWork;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    u8 pad0[0x19A84];
    u8 pl_routine_0;
    u8 pl_routine_1;
    u8 pad19A86[0x22];
    WordHalf pl_pos_x;
    s32 pl_pos_y;
    WordHalf pl_pos_z;
    u8 pad19AB4[0x102];
    u16 pl_hit_radius;
    u8 pad19BB8[0x6A];
    u8 pl_floor_idx;
    u8 pad19C23[0x4F];
    s16 pl_hp;
} TyrantSelectGameState;
typedef struct {
    u8 pad0[4];
    U32Parts routine;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    u16 rot_y;
    u8 pad68[0x142];
    u16 type_flags;
    u8 pad1AC[4];
    F5_PTR_CELL(void) avoid_rect;
    u8 pad1B4[0x35];
    s8 anim_frame;
    u8 pad1EA[0xA];
    s16 state_timer;
    s16 walk_timer;
    u8 pad1F8[0x68];
    s16 nav_target_x;
    s16 nav_target_z;
    u8 pad264[0x28];
    u32 player_dist;
} TyrantWalkWork;
typedef struct {
    u8 pad0[0x19C72];
    s16 pl_hp;
} TyrantApproachGameState;
typedef struct {
    u8 pad00[0x19A3C];
    u32 game_flags;
    u8 pad19A40[0x68];
    s32 pl_pos_x;
    u8 pad19AAC[4];
    s32 pl_pos_z;
    u8 pad19AB4[0x1BE];
    s16 pl_hp;
} TyrantSmashGameState;
typedef struct {
    u8 pad00[4];
    s32 routine;
} TyrantPlayerState;
typedef struct {
    u8 pad00[0x11EE];
    s16 rhand_x;
    u8 pad11F0[2];
    s16 rhand_y;
    u8 pad11F4[2];
    s16 rhand_z;
} TyrantRightHandParts;
typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } bytes;
    } state;
    u8 pad08[0x1E1];
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 state_timer;
    u8 pad1F6[0x3E];
    F5_PTR_CELL(TyrantRightHandParts) parts;
    u8 pad238[0x26];
    s16 ground_y;
    u8 pad260[0x2C];
    u32 player_dist;
    u8 pad290[0x28];
    s16 prev_hand_x;
    s16 prev_hand_z;
    u8 pad2BC[0xD];
    s8 heavy_cooldown;
} TyrantSmashWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} TyrantRightHookVec;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} TyrantLeftHookVec;
typedef struct {
    u8 pad0[0x1656];
    s16 lhand_x;
    u8 pad1658[2];
    s16 lhand_y;
    u8 pad165C[2];
    s16 lhand_z;
} TyrantLeftHandParts;
typedef struct {
    u8 pad0[4];
    U32Parts routine;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x102];
    u16 hit_radius;
    u8 pad138[0xBC];
    s16 state_timer;
    u8 pad1F6[0x3E];
    F5_PTR_CELL(TyrantLeftHandParts) parts;
    u8 pad238[0x26];
    s16 ground_y;
    u8 pad260[0x58];
    s16 prev_hand_x;
    s16 prev_hand_z;
    u8 pad2BC[0xA];
    s8 punch_cooldown;
} TyrantLeftHookWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} TyrantCornerSlamVec;
typedef struct {
    u8 pad0[0x11EE];
    s16 rhand_x;
    u8 pad11F0[2];
    s16 rhand_y;
    u8 pad11F4[2];
    s16 rhand_z;
} TyrantSlamHandParts;
typedef struct {
    u32 be_flg;
    U32Parts routine;
    u8 pad8[0x1EC];
    s16 state_timer;
    u8 pad1F6[0x3E];
    F5_PTR_CELL(TyrantSlamHandParts) parts;
    u8 pad238[0x26];
    s16 ground_y;
    u8 pad260[0x68];
    s8 grab_cooldown;
} TyrantCornerSlamWork;
typedef struct {
    u8 pad0[0x19A85];
    u8 pl_routine_1;
    u8 pad19A86[0x22];
    s32 pl_pos_x;
    u8 pad19AAC[4];
    s32 pl_pos_z;
} TyrantSlamGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} TyrantComboPunchVec;
typedef struct {
    u8 pad00[0x1656];
    s16 lhand_x;
    u8 pad1658[2];
    s16 lhand_y;
    u8 pad165C[2];
    s16 lhand_z;
} TyrantComboHandParts;
typedef struct {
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
    u8 pad34[0x1B4];
    s8 anim_state;
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 state_timer;
    u8 pad1F6[0x3E];
    F5_PTR_CELL(TyrantComboHandParts) parts;
    u8 pad238[0x26];
    s16 ground_y;
    u8 pad260[0x58];
    u16 prev_hand_x;
    u16 prev_hand_z;
    u8 pad2BC[4];
    u16 ai_flags;
} TyrantComboPunchWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} TyrantLungePunchVec;
typedef struct {
    u8 pad0[0x19AA8];
    s32 pl_pos_x;
    s32 pad1;
    s32 pl_pos_z;
} TyrantLungeGameState;
typedef struct {
    u32 be_flg;
    U32Parts routine;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x142];
    u16 type_flags;
    u8 pad1AC[0x3D];
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 state_timer;
    u8 pad1F6[0x7A];
    s16 script_trigger;
    s16 script_done;
} TyrantHeliDropWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 event_flags;
} TyrantHeliDropGameState;
typedef struct {
    s32 be_flg;
    u8 pad4[2];
    u8 routine_2;
    u8 pad7[0x1E1];
    union {
        s32 w;
        u8 b;
    } anim_state;
    u8 pad1EC[0x40];
    s32 scene_anim_a;
    s32 scene_anim_b;
    u8 pad234[0x28];
    u8 sub_flags;
    u8 pad25D[0x13];
    u16 script_trigger;
} TyrantScriptWalkWork;
typedef struct {
    u32 be_flg;
    u8 pad04[2];
    u8 routine_2;
    u8 pad07[0x25];
    s32 pos_y;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_state;
    u8 pad1EC[8];
    s16 state_timer;
    u8 pad1F6[0x36];
    s32 scene_anim_a;
    s32 scene_anim_b;
    u8 pad234[0x3C];
    s16 script_trigger;
} TyrantFoundrySceneAWork;
typedef struct {
    /* 0x000 */ u32 be_flg;
    /* 0x004 */ U32Parts routine;
    /* 0x008 */ u8 pad08[0x5E];
    /* 0x066 */ u16 rot_y;
    /* 0x068 */ u8 pad68[0x180];
    /* 0x1E8 */ U32Parts anim_state;
    /* 0x1EC */ u8 pad1EC[0x40];
    /* 0x22C */ s32 scene_anim_a;
    /* 0x230 */ s32 scene_anim_b;
    /* 0x234 */ u8 pad234[0x3C];
    /* 0x270 */ s16 script_trigger;
} TyrantFoundrySceneBWork;
typedef struct {
    s16 x, y, z, pad;
} TyrantFinisherVec;
typedef struct {
    s32 x, y, z;
} Vec32;
typedef struct {
    u32 be_flg;
    u8 pad04[2];
    u8 routine_2;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x180];
    s8 anim_state;
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 state_timer;
    u8 pad1F6[0x3E];
    F5_PTR_CELL(u8) parts;
} TyrantFinisherWork;
typedef struct {
    u8 pad0[0x19AA8];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
} TyrantFinisherGameState;
typedef struct TyrantPlayerDeathWork TyrantPlayerDeathWork;
struct TyrantPlayerDeathWork {
    u32 be_flg;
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
    u8 pad34[0x1B4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_state;
    u8 pad1EC[8];
    s16 state_timer;
    u8 pad1F6[0x2E];
    s32 grab_anim_a;
    s32 grab_anim_b;
    u8 pad22C[0x24];
    F5_PTR_CELL(TyrantPlayerDeathWork) attacker;
    u8 pad254[8];
    u8 sub_flags;
};
typedef struct {
    u8 pad00[0x18538];
    u8 frame_toggle;
} TyrantPlayerDeathGameState;
typedef struct {
    u8 pad[0x19AA8];
    s32 pl_pos_x;
    u8 pad2[4];
    s32 pl_pos_z;
} TyrantFlinchGameState;

extern s32 g_tyrant_coat_skin_joint_0;
extern s32 g_tyrant_coat_skin_joint_1;
extern s32 g_tyrant_coat_skin_joint_2;
extern s32 g_tyrant_coat_skin_joint_3;
extern s32 g_tyrant_coat_skin_joint_4;
extern s32 g_player_pos;
extern s32 g_player_state_word;
extern TyrantHitBloodEntry k_tyrant_hit_blood_tbl[];
extern s32 g_tyrant_bleed_hit_zone_word;
extern u8 g_tyrant_bleed_hit_zone;
extern U32Parts g_tyrant_bleed_saved_zone;
extern TyrantFlameFxEntry k_tyrant_flame_fx_tbl[];
extern TyrantSparkFxEntry k_tyrant_spark_fx_tbl[];
extern F5_PTR_CELL(TyrantSparkFxEntry) g_tyrant_spark_fx_cursor;
typedef void (*k_tyrant_main_state_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_tyrant_main_state_tbl_PcFn) k_tyrant_main_state_tbl[];
extern u16 k_tyrant_init_hp_tbl[];
extern u8 k_tyrant_init_substate_tbl[];
typedef void (*k_tyrant_move_think_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_tyrant_move_think_tbl_PcFn) k_tyrant_move_think_tbl[];
extern s32 k_gte_identity_mtx;
extern s32 g_tyrant_flinch_bag_rem;
extern s32 g_tyrant_flinch_bag_bits;
typedef s32 (*TyrantStateFn)();

extern F5_FPTR_CELL(TyrantStateFn) k_tyrant_damage_react_tbl[];
extern F5_FPTR_CELL(TyrantStateFn) k_tyrant_death_grab_tbl[];

extern void *skin_alloc_joint_blend_bufs(void *, void *, void *, void *);
extern void skin_blend_joint_vertices(void *, void *, void *);
extern void skin_submit_scaled_part_dl(void *, void *);
extern s32 pl_apply_damage(s32, s32);
extern void actor_turn_toward_yaw(void *, s16, s32);
extern void actor_trigger_anim_sfx(void *);
extern void col_resolve_actor_all(void *);
extern void col_check_actor_bg(void *, s32);
extern s32 blk_path_update_enemy_route(void *, void *, u8, u8);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void em_util_reset_anim_on_state(void *, s32);
extern s32 sca_check_actor_collision(void *, s32, s32, u32);
extern s32 em_util_move_toward_xz(void *, Vec32 *, s32);
extern s32 em_util_approach_s32(s32 *, s32, s32);
extern void actor_set_defeated_flag(void *);
void tyrant_spawn_hit_blood(TyrantActor *actor, s32 count, s32 esp_type, s32 esp_seq, s32 esp_param, s32 zone_flags);
void tyrant_tick_bleed_fx(TyrantBleedWork *actor);
void tyrant_spawn_flame_fx(TyrantActor *actor);
void tyrant_tick_spark_fx(TyrantActor *actor);
void tyrant_player_grab_update(TyrantActor *player);

extern F5_FPTR_CELL(TyrantStateFn) k_tyrant_move_exec_tbl[];
extern u8 g_game_state[];
extern u8 g_player_actor[];
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern s32 actor_calc_turn_step_yaw(void *, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi(void *, void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void camutil_rotate_vec_y(s16, void *, void *);
extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);
extern s32 em_util_step_anim_primary(void *, s32, s32, s32);
extern s32 esp_spawn_basic(u32, s32, void *, void *);
extern s32 gte_sqrt_u32(s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern u16 sca_get_box_edge_dir(void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);

s32 tyrant_register_coat_mesh(TyrantActor *actor, s32 blend_buf) {
    return F5_PTR_ADDR(skin_alloc_joint_blend_bufs(actor, F5_PTR_GET(actor->parts, TyrantPart), &g_tyrant_coat_skin_joint_4, skin_alloc_joint_blend_bufs(actor, F5_PTR_GET(actor->parts, TyrantPart), &g_tyrant_coat_skin_joint_3, skin_alloc_joint_blend_bufs(actor, F5_PTR_GET(actor->parts, TyrantPart), &g_tyrant_coat_skin_joint_2, skin_alloc_joint_blend_bufs(actor, F5_PTR_GET(actor->parts, TyrantPart), &g_tyrant_coat_skin_joint_1, skin_alloc_joint_blend_bufs(actor, F5_PTR_GET(actor->parts, TyrantPart), &g_tyrant_coat_skin_joint_0, F5_PTR(void, blend_buf)))))));
}

void tyrant_draw_coat_mesh(TyrantActor *actor) {
    skin_blend_joint_vertices(actor, F5_PTR_GET(actor->parts, TyrantPart), &g_tyrant_coat_skin_joint_0);
    skin_blend_joint_vertices(actor, F5_PTR_GET(actor->parts, TyrantPart), &g_tyrant_coat_skin_joint_1);
    skin_blend_joint_vertices(actor, F5_PTR_GET(actor->parts, TyrantPart), &g_tyrant_coat_skin_joint_2);
    skin_blend_joint_vertices(actor, F5_PTR_GET(actor->parts, TyrantPart), &g_tyrant_coat_skin_joint_3);
    skin_blend_joint_vertices(actor, F5_PTR_GET(actor->parts, TyrantPart), &g_tyrant_coat_skin_joint_4);
    skin_submit_scaled_part_dl(actor, F5_PTR_GET(actor->parts, TyrantPart));
}

s32 tyrant_check_punch_hit(TyrantActor *actor, s32 part_idx, s32 min_frame, s32 max_frame, u32 hit_radius) {

    s32 *p58 = &g_player_pos;
    s32 dx;
    s32 dz;
    s32 dist;
    u8 frame;
    TyrantPart *part;

    part = F5_PTR(TyrantPart, (u32)(part_idx * sizeof(TyrantPart)) + F5_PTR_ADDR(F5_PTR_GET(actor->parts, TyrantPart)));
    dx = p58[0] - part->world_x.w;
    dz = p58[2] - part->world_z.w;
    dist = gte_sqrt_u32((dx * dx) + (dz * dz));
    actor->prev_hand_x = part->world_x.h.lo;
    actor->prev_hand_z = part->world_z.h.lo;
    frame = actor->anim_state.b.b1;
    if (frame >= (u32) (min_frame & HALFWORD_MASK)) {
        if (((u32) (max_frame & HALFWORD_MASK) >= frame) && (actor->state_timer == 0)) {
            if (hit_radius >= (u32) dist) {
                actor->state_timer = 1;
                return 1;
            }
            goto hit_miss;
        }
        return 0;
    }
hit_miss:
    return 0;
}

s32 tyrant_check_sweep_hit(TyrantSweepWork *actor, s32 part_idx, u16 min_frame, u16 max_frame, s32 arc_pad, s32 extra_reach) {

    TyrantSweepPart *part = F5_PTR(TyrantSweepPart, (u32)(part_idx * sizeof(TyrantSweepPart)) + F5_PTR_ADDR(F5_PTR_GET(actor->parts, TyrantSweepPart)));
    TyrantSweepWork *pl = (TyrantSweepWork *)g_player_actor;
    s16 ox = actor->prev_hand_x;
    s16 oz = actor->prev_hand_z;
    s32 dx1, dz1, dx2, dz2;
    u32 d, d1;
    s32 a1, a2, tmp;
    s32 ang;

    actor->prev_hand_x = part->world_x;
    actor->prev_hand_z = part->world_z;
    if (actor->anim_frame >= min_frame && actor->anim_frame <= max_frame) {
        dx1 = actor->pos_x - part->world_x;
        dz1 = actor->pos_z - part->world_z;
        d1 = gte_sqrt_u32(dx1 * dx1 + dz1 * dz1);
        dx2 = actor->pos_x - ox;
        dz2 = actor->pos_z - oz;
        { s32 d2 = gte_sqrt_u32(dx2 * dx2 + dz2 * dz2); s32 a5 = extra_reach + TYRANT_SWEEP_EXTRA_BASE; d = (u32)(d1 + (d2 + a5)) >> 1; }
        if (actor->state_timer == 0 && actor->player_dist < d) {
            a1 = (s16)actor_atan2_xz(actor->pos_x, actor->pos_z, ox, oz);
            a2 = (s16)actor_atan2_xz(actor->pos_x, actor->pos_z, part->world_x, part->world_z);
            if (a2 < a1) {
                tmp = a1;
                a1 = a2;
                a2 = tmp;
            }
            a2 = (a2 - a1) & ANGLE_MASK;
            if (a2 >= ANGLE_180) {
                a1 = (a2 + a1) - ANGLE_360;
                a2 = ANGLE_360 - a2;
            }
            a1 -= arc_pad;
            a2 += arc_pad * 2;
            ang = ((s16)actor_atan2_xz(actor->pos_x, actor->pos_z, pl->pos_x, pl->pos_z) - a1) & ANGLE_MASK;
            if (ang > 0 && ang < a2) {
                actor->state_timer = 1;
                return 1;
            }
        }
    }
    return 0;
}

void tyrant_damage_player(s32 damage) {
    if (pl_apply_damage(damage, 0) & 2) {
        g_player_state_word = RE2_RTN_DEAD_0;
    }
}

u32 tyrant_roll_flinch_bag(s32 bag_size, u32 *rem_ptr, u32 *bits_ptr) {

    u32 size;
    u32 next_rem;
    u32 bits;
    u32 cur_rem;

    cur_rem = *rem_ptr;
    if ((cur_rem >= TYRANT_FLINCH_BAG_MAX_REM_U) || (next_rem = cur_rem - 1, *rem_ptr = next_rem, (next_rem == 0))) {
        size = bag_size & BYTE_MASK;
        *rem_ptr = size;
        *bits_ptr = S32_SIGN_BIT_U >> ((u32) (actor_rand_u8() & BYTE_MASK) % size);
    }
    bits = *bits_ptr;
    *bits_ptr = bits * 2;
    return bits >> TYRANT_U32_MSB_SHIFT;
}

s32 tyrant_angle_to_player(TyrantAngleWork *actor) {

    s16 d;
    s16 r;

    d = (actor_atan2_xz(actor->x, actor->z, ((TyrantAngleWork *)g_player_actor)->x, ((TyrantAngleWork *)g_player_actor)->z) - actor->rot_y) & ANGLE_MASK;
    r = d;
    if (d > ANGLE_180) {
        r = d | ANGLE_SIGN_EXT_MASK;
    }
    {
        s32 t;
        do {
            t = (s16)r;
        } while (0);
        return (s16)t;
    }
}

void tyrant_stagger_player(void *attacker) {


    s32 hemi;
    TyrantStaggerPlayer *p = (TyrantStaggerPlayer *)g_player_actor;
    p->routine.w = RE2_RTN_DAMAGE_0;
    hemi = actor_same_facing_hemi(p, attacker);
    F5_PTR_SET(p->attacker, void, attacker);
    p->routine.b.b1 += hemi;
}

void tyrant_knockback_player(TyrantKnockbackWork *actor, SVec *hand_pos, s32 part_idx) {

    TyrantKnockbackWork *pl = (TyrantKnockbackWork *)g_player_actor;
    s32 x = hand_pos->x;
    s32 z = hand_pos->z;
    TyrantKnockbackPart *part;

    pl->routine.w = PL_RTN_EVENT_0;
    part = &F5_PTR_GET(actor->parts, TyrantKnockbackPart)[part_idx];
    if ((((s16)actor_atan2_xz(x, z, pl->prev_pos_x, pl->prev_pos_z) - pl->rot_y + ANGLE_90) & ANGLE_MASK) < ANGLE_180) {
        actor_turn_toward_yaw(pl, actor->rot_y, ANGLE_45);
        hand_pos->x = pl->pos_x_lo + (part->world_x_lo - hand_pos->x);
        hand_pos->z = pl->pos_z_lo + (part->world_z_lo - hand_pos->z);
        pl->routine.b.b1 += 1;
    } else {
        actor_turn_toward_yaw(pl, actor->rot_y - ANGLE_180, ANGLE_45);
        hand_pos->x = pl->pos_x_lo - (part->world_x_lo - hand_pos->x);
        hand_pos->z = pl->pos_z_lo - (part->world_z_lo - hand_pos->z);
    }
    F5_PTR_SET(pl->attacker, void, actor);
    pl->grab_anim_a = actor->grab_anim_a;
    pl->grab_anim_b = actor->grab_anim_b;
}

void tyrant_spawn_weapon_hit_fx(TyrantActor *actor) {
    s32 v0;

    v0 = actor->hit_weapon_id;
    actor->fx_step = 0;
    switch (v0) {
    case WPN_KNIFE:
        break;
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
    case WPN_HANDGUN_CUSTOM:
        tyrant_spawn_hit_blood(actor, 1, 0, 6, TYRANT_BLOOD_SCALE_STD, 3);
        break;
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
        tyrant_spawn_hit_blood(actor, 1, 0, 6, TYRANT_BLOOD_SCALE_MAGNUM, 3);
        break;
    case WPN_SHOTGUN:
        tyrant_spawn_hit_blood(actor, 4, 0, 6, TYRANT_BLOOD_SCALE_SHOTGUN_1, 3);
        tyrant_spawn_hit_blood(actor, 2, 0, 6, TYRANT_BLOOD_SCALE_SHOTGUN_2, 2);
        break;
    case WPN_SHOTGUN_CUSTOM:
        tyrant_spawn_hit_blood(actor, 4, 0, 6, TYRANT_BLOOD_SCALE_SHOTGUN_1, 3);
        tyrant_spawn_hit_blood(actor, 4, 0, 6, TYRANT_BLOOD_SCALE_SHOTGUN_2, 2);
        break;
    case WPN_GRENADE_EXPL:
        tyrant_spawn_hit_blood(actor, 5, 5, 4, TYRANT_BLOOD_SCALE_STD, 3);
        break;
    case WPN_GRENADE_FLAME:
        tyrant_spawn_flame_fx(actor);
        break;
    case WPN_GRENADE_ACID:
        tyrant_spawn_hit_blood(actor, 5, 4, 9, TYRANT_BLOOD_SCALE_SHOTGUN_1, 3);
        break;
    case WPN_BOWGUN:
        break;
    case WPN_COLT_SAA:
        tyrant_spawn_hit_blood(actor, 1, 0, 6, TYRANT_BLOOD_SCALE_STD, 3);
        break;
    case WPN_SPARK_SHOT:
        tyrant_tick_spark_fx(actor);
        break;
    case WPN_FLAMETHROWER:
        tyrant_spawn_hit_blood(actor, 5, 5, 4, TYRANT_BLOOD_SCALE_MAGNUM, 3);
        break;
    case WPN_SMG:
    case WPN_GATLING_GUN:
        tyrant_tick_bleed_fx((TyrantBleedWork *)actor);
        break;
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        break;
    }
}

void tyrant_spawn_hit_blood(TyrantActor *actor, s32 count, s32 esp_type, s32 esp_seq, s32 esp_param, s32 zone_flags) {


    s32 pad[2];
    TyrantPart *s5;
    s32 s2;
    u32 s1;
    TyrantHitBloodEntry *a3;

    s2 = 0;
    s5 = F5_PTR_GET(actor->parts, TyrantPart);
    s1 = TYRANT_BLOOD_TBL_TOTAL;
    if (zone_flags & 2) {
        if (actor_same_facing_hemi(actor, (s32 *)g_player_actor) & BYTE_MASK) {
            s2 = TYRANT_BLOOD_TBL_HALF;
        }
        s1 = TYRANT_BLOOD_TBL_HALF;
    }
    if (zone_flags & 1) {
        s1 = 6;
        s2 += ((actor->hit_zone % 3) & BYTE_MASK) * 6;
    }
    while (count-- != 0) {
        a3 = &k_tyrant_hit_blood_tbl[s2 + ((u32)(actor_rand_u8() & BYTE_MASK) % s1)];
        esp_spawn_basic(
            (esp_type << TYRANT_ESP_TYPE_SHIFT) | (esp_seq << TYRANT_ESP_SEQ_SHIFT) | esp_param,
            (s16)(actor->rot_y + a3->yaw_ofs),
            s5[a3->part_idx].world_mtx,
            a3);
    }
}

void tyrant_tick_bleed_fx(TyrantBleedWork *actor) {

    switch (actor->fx_step) {
    case TYRANT_BLEED_START:
        g_tyrant_bleed_hit_zone_word = actor->hit_zone;
        tyrant_spawn_hit_blood((TyrantActor *)actor, 1, 0, 6, TYRANT_BLOOD_SCALE_STD, 3);
        F5_FPTR_SET(actor->fx_cb, TyrantFxCb, (TyrantFxCb)tyrant_tick_bleed_fx);
        actor->fx_step++;
        return;
    case TYRANT_BLEED_TICK_1:
    case TYRANT_BLEED_TICK_2:
    case TYRANT_BLEED_END:
        g_tyrant_bleed_saved_zone.w = actor->hit_zone;
        actor->hit_zone = g_tyrant_bleed_hit_zone;
        if (((TyrantBleedGameState *)g_game_state)->status_flags & TYRANT_BLEED_STATUS_FLAG) {
            tyrant_spawn_hit_blood((TyrantActor *)actor, 1, 0, 6, TYRANT_BLOOD_SCALE_STD, 3);
        }
        actor->hit_zone = g_tyrant_bleed_saved_zone.b.b3;
        if (actor->fx_step == TYRANT_BLEED_END) {
            F5_FPTR_SET(actor->fx_cb, TyrantFxCb, NULL);
        }
    default:
        actor->fx_step++;
        return;
    }
}

void tyrant_spawn_esp_list(TyrantActor *actor, s32 count, s32 esp_type, s32 esp_seq, s32 esp_param, TyrantEspEntry *entries) {

    TyrantPart *parts;

    parts = F5_PTR_GET(actor->parts, TyrantPart);
    while (count-- != 0) {
        void *mtx = parts[entries->part_idx].world_mtx;
        s32 v = (esp_type << TYRANT_ESP_TYPE_SHIFT) | (esp_seq << TYRANT_ESP_SEQ_SHIFT) | (esp_param + ((actor_rand_u8() & BYTE_MASK) * 2));
        esp_spawn_basic(v, (s16)(actor->rot_y + entries->yaw_ofs), mtx, entries);
        entries += 1;
    }
}

void tyrant_spawn_flame_fx(TyrantActor *actor) {

    TyrantFlameFxEntry *entry;
    u32 i;
    s32 mask;
    s16 *meta;
    TyrantPart *parts;

    entry = k_tyrant_flame_fx_tbl;
    i = 0;
    mask = TYRANT_FLAME_ESP_BASE;
    meta = &k_tyrant_flame_fx_tbl[0].param;
    parts = F5_PTR_GET(actor->parts, TyrantPart);
    do {
        s32 part_idx = ((s32 *)(meta + 1))[0];
        s32 param = meta[0];
        TyrantFlameFxEntry *cur = entry;
        meta += 6;
        entry += 1;
        i += 1;
        esp_spawn_basic(param | mask, (s16)actor->rot_y, parts[part_idx].world_mtx, cur);
    } while (i < 7U);
}

void tyrant_tick_spark_fx(TyrantActor *actor) {

    void *mtx;
    TyrantPart *parts;

    parts = F5_PTR_GET(actor->parts, TyrantPart);
    if (actor->fx_step == 0) {
        F5_PTR_SET(g_tyrant_spark_fx_cursor, TyrantSparkFxEntry, k_tyrant_spark_fx_tbl);
        F5_FPTR_SET(actor->fx_cb, TyrantFxCb, (TyrantFxCb)tyrant_tick_spark_fx);
        actor->fx_step += 1;
        return;
    }
    do {
        if (!(F5_PTR_GET(g_tyrant_spark_fx_cursor, TyrantSparkFxEntry)->flags & 2)) {
            mtx = parts[F5_PTR_GET(g_tyrant_spark_fx_cursor, TyrantSparkFxEntry)->part_idx].world_mtx;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + TYRANT_BLOOD_SCALE_STD) | TYRANT_SPARK_ESP_BASE, 0, mtx, F5_PTR_GET(g_tyrant_spark_fx_cursor, TyrantSparkFxEntry));
        }
    } while (F5_PTR_POSTINC(g_tyrant_spark_fx_cursor, TyrantSparkFxEntry)->flags & 1);
    if (actor->fx_step == TYRANT_SPARK_FX_END_STEP) {
        F5_FPTR_SET(actor->fx_cb, TyrantFxCb, NULL);
    }
    actor->fx_step += 1;
}

void tyrant_turn_away_from(TyrantActor *actor, s32 target_x, s32 target_z, s32 turn_speed) {

    s16 step;
    s32 angle_diff;
    u16 away_yaw;
    u16 cur_yaw;
    u16 goal_yaw;
    s32 s;

    step = turn_speed;
    away_yaw = (actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, (s16)target_x, (s16)target_z) + ANGLE_180) & ANGLE_MASK;
    s = (s16)turn_speed;
    goal_yaw = away_yaw;
    if (s & S16_SIGN_BIT) {
        step = -s;
        goal_yaw = (away_yaw + ANGLE_180) & ANGLE_MASK;
    }
    cur_yaw = actor->rot_y;
    angle_diff = (u16)(step + (goal_yaw - cur_yaw)) & ANGLE_MASK;
    if (angle_diff < (step * 2)) {
        actor->rot_y = goal_yaw;
    } else {
        u16 v = cur_yaw - step;
        actor->rot_y = v;
        if ((u32) angle_diff <= (u32)ANGLE_180) {
            actor->rot_y = v + (step << 1);
        }
    }
}

s32 tyrant_get_avoid_turn_dir(TyrantAvoidWork *actor) {

    Rect *r = F5_PTR_GET(actor->avoid_rect, Rect);
    s32 d;
    s32 d2;

    if (r == NULL) {
        return 1;
    }
    d = (actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, (s16)(r->x + (r->w >> 1)), (s16)(r->z + (r->d >> 1))) - actor->rot_y) & ANGLE_MASK;
    { s16 s = (d >= ANGLE_OVER_180) ? (d | ANGLE_SIGN_EXT_MASK) : d;
    if (s > 0) return -1;
    return 1; }
}

void tyrant_update(TyrantUpdateWork *actor) {

    s32 dx;
    s32 dz;

    blk_path_update_enemy_route(actor, &g_player_pos, 0, 0);
    if (!(((TyrantUpdateGameState *)g_game_state)->scenario_flags & TYRANT_SCENARIO_PAUSE_FLAG)) {
        if (actor->hit_cooldown & BIT_MASK_7) {
            actor->hit_cooldown--;
        }
        F5_FPTR_GET(k_tyrant_main_state_tbl[actor->routine_0], k_tyrant_main_state_tbl_PcFn)(actor, actor->anim_data_ptr, actor->bone_data_ptr);
        if (actor->punch_cooldown != 0) {
            actor->punch_cooldown--;
        }
        if (actor->charge_cooldown != 0) {
            actor->charge_cooldown--;
        }
        if (actor->grab_cooldown != 0) {
            actor->grab_cooldown--;
        }
        if (actor->heavy_cooldown != 0) {
            actor->heavy_cooldown--;
        }
        if (F5_FPTR_GET(actor->fx_cb, TyrantFxCb) != NULL) {
            F5_FPTR_GET(actor->fx_cb, TyrantFxCb)(actor);
        }
        if (!(actor->ai_flags & TYRANT_AI_FLAG_MUTE_SFX)) {
            actor_trigger_anim_sfx(actor);
        }
        col_resolve_actor_all(actor);
        col_check_actor_bg(actor, TYRANT_BG_COL_RADIUS);
        dx = actor->pos_x - actor->prev_pos_x;
        dz = actor->pos_z - actor->prev_pos_z;
        actor->move_delta = gte_sqrt_u32(dx * dx + dz * dz);
    }
}

void tyrant_render_cb(TyrantActor *actor) {
    tyrant_draw_coat_mesh(actor);
}

void tyrant_init(TyrantInitWork *actor, s32 anim_data, s32 bone_data) {

    s32 room;
    TyrantPart *p2;
    TyrantPart *parts;

    parts = F5_PTR_GET(actor->parts, TyrantPart);
    if ((actor->type_flags & BIT_MASK_4) != 7) {
        s32 tmp;
        tmp = actor->alt_anim_data_ptr;
        actor->alt_anim_data_ptr = actor->anim_data_ptr;
        actor->anim_data_ptr = tmp;
        anim_data = tmp;
        tmp = actor->alt_bone_data_ptr;
        actor->alt_bone_data_ptr = actor->bone_data_ptr;
        actor->bone_data_ptr = tmp;
        bone_data = tmp;
    }

    F5_FPTR_SET(((TyrantInitGameState *)g_game_state)->s18000.pl_grab_cb, TyrantPlGrabCb, (TyrantPlGrabCb)tyrant_player_grab_update);
    actor->state.word = RE2_RTN_MOVE_1;
    actor->ai_flags = 0;
    actor->anim_state = TYRANT_ANIM_STATE_UNSET;
    if (actor->type_flags & TYRANT_TYPE_FLAG_SCRIPTED) {
        actor->state.bytes.sub_routine = k_tyrant_init_substate_tbl[actor->type_flags & BIT_MASK_4];
    }

    switch ((actor->type_flags & TYRANT_TYPE_TIER_MASK) >> 8) {
    case TYRANT_TIER_BASE:
        actor->hp = TYRANT_HP_TIER0;
        break;
    case TYRANT_TIER_ENCOUNTER_1:
        actor->ai_flags |= TYRANT_AI_FLAG_TIER1;
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & TYRANT_GAME_FLAG_HARD) {
            actor->hp = k_tyrant_init_hp_tbl[10] + TYRANT_HP_BASE_OFFSET;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[0] + TYRANT_HP_BASE_OFFSET;
        }
        break;
    case TYRANT_TIER_ENCOUNTER_2:
        actor->ai_flags |= TYRANT_AI_FLAG_TIER2;
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & TYRANT_GAME_FLAG_HARD) {
            actor->hp = k_tyrant_init_hp_tbl[11] + TYRANT_HP_BASE_OFFSET;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[1] + TYRANT_HP_BASE_OFFSET;
        }
        break;
    case TYRANT_TIER_ENCOUNTER_3:
        actor->ai_flags |= TYRANT_AI_FLAG_TIER3;
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & TYRANT_GAME_FLAG_HARD) {
            actor->hp = k_tyrant_init_hp_tbl[12] + TYRANT_HP_BASE_OFFSET;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[2] + TYRANT_HP_BASE_OFFSET;
        }
        break;
    }

    room = ((((TyrantInitGameState *)g_game_state)->s20000.stage_no + 1) << 8) + ((TyrantInitGameState *)g_game_state)->s20000.room_no;
    if (room == TYRANT_ROOM_1_17) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & TYRANT_GAME_FLAG_HARD) {
            actor->hp = k_tyrant_init_hp_tbl[13] + TYRANT_HP_BASE_OFFSET;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[3] + TYRANT_HP_BASE_OFFSET;
        }
        actor->type_flags = (actor->type_flags & TYRANT_TYPE_TIER_CLEAR) | TYRANT_TYPE_TIER_1;
    }
    if (room == TYRANT_ROOM_1_0D) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & TYRANT_GAME_FLAG_HARD) {
            actor->hp = k_tyrant_init_hp_tbl[14] + TYRANT_HP_BASE_OFFSET;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[4] + TYRANT_HP_BASE_OFFSET;
        }
        actor->type_flags = (actor->type_flags & TYRANT_TYPE_TIER_CLEAR) | TYRANT_TYPE_TIER_1;
    }
    if (room == TYRANT_ROOM_5_07) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & TYRANT_GAME_FLAG_HARD) {
            actor->hp = k_tyrant_init_hp_tbl[15] + TYRANT_HP_BASE_OFFSET;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[5] + TYRANT_HP_BASE_OFFSET;
        }
        actor->type_flags = (actor->type_flags & TYRANT_TYPE_TIER_CLEAR) | TYRANT_TYPE_TIER_1;
    }
    if (room == TYRANT_ROOM_1_09) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & TYRANT_GAME_FLAG_HARD) {
            actor->hp = k_tyrant_init_hp_tbl[16] + TYRANT_HP_BASE_OFFSET;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[6] + TYRANT_HP_BASE_OFFSET;
        }
        actor->type_flags = (actor->type_flags & TYRANT_TYPE_TIER_CLEAR) | TYRANT_TYPE_TIER_1;
    }
    if (room == TYRANT_ROOM_2_0D) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & TYRANT_GAME_FLAG_HARD) {
            actor->hp = k_tyrant_init_hp_tbl[17] + TYRANT_HP_BASE_OFFSET;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[7] + TYRANT_HP_BASE_OFFSET;
        }
        actor->type_flags = (actor->type_flags & TYRANT_TYPE_TIER_CLEAR) | TYRANT_TYPE_TIER_1;
    }
    if (room == TYRANT_ROOM_2_0C) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & TYRANT_GAME_FLAG_HARD) {
            actor->hp = k_tyrant_init_hp_tbl[18] + TYRANT_HP_BASE_OFFSET;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[8] + TYRANT_HP_BASE_OFFSET;
        }
        actor->type_flags = (actor->type_flags & TYRANT_TYPE_TIER_CLEAR) | TYRANT_TYPE_TIER_2;
    }
    if (room == TYRANT_ROOM_6_02) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & TYRANT_GAME_FLAG_HARD) {
            actor->hp = k_tyrant_init_hp_tbl[19] + TYRANT_HP_BASE_OFFSET;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[9] + TYRANT_HP_BASE_OFFSET;
        }
        actor->type_flags = (actor->type_flags & TYRANT_TYPE_TIER_CLEAR) | TYRANT_TYPE_TIER_2;
    }

    actor->be_flg = 1;
    actor->ai_var_2 = 0;
    actor->ai_var_1 = 0;
    actor->ai_var_0 = 0;
    actor->prev_hand_z = 0;
    actor->prev_hand_x = 0;
    actor->fx_step = 0;
    actor->fx_cb = 0;
    actor->punch_cooldown = 0;
    actor->charge_cooldown = 0;
    actor->grab_cooldown = 0;
    actor->heavy_cooldown = 0;
    ((TyrantInitGameState *)g_game_state)->s18000.pl_grab_anim_a = actor->grab_anim_a;
    ((TyrantInitGameState *)g_game_state)->s18000.pl_grab_anim_b = actor->grab_anim_b;
    actor->floor_id = TYRANT_PART_TORSO;
    F5_PTR_SET(actor->target_actor, void, (s32 *)g_player_actor);
    actor->sub_flags = 0;
    p2 = &F5_PTR_GET(actor->parts, TyrantPart)[TYRANT_PART_TORSO];
    p2->half_x = TYRANT_TORSO_HALF_XZ;
    p2->half_z = TYRANT_TORSO_HALF_XZ;
    p2->height = TYRANT_TORSO_HEIGHT;
    p2->depth = TYRANT_TORSO_DEPTH;
    p2->off_x = 0;
    p2->off_z = 0;
    actor->anim_state = TYRANT_ANIM_STATE_INIT;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, bone_data), TYRANT_SKEL_FLAG_INIT);
    parts->flags |= TYRANT_PART_FLAG_SKINNED;
    F5_FPTR_SET(actor->render_cb, TyrantRenderCb, tyrant_render_cb);
    ((TyrantInitGameState *)g_game_state)->s18000.scale_param = tyrant_register_coat_mesh((TyrantActor *)actor, ((TyrantInitGameState *)g_game_state)->s18000.scale_param);
        actor->col_ofs_x = TYRANT_COL_RADIUS;
    actor->col_rad_y = -TYRANT_COL_HEIGHT;
    actor->col_ceil = TYRANT_COL_HEIGHT;
        actor->scale_param = 1;
    actor->sight_range = TYRANT_SIGHT_RANGE;
    {
        u32 tmp = actor->be_flg;
        actor->col_rad_z = TYRANT_COL_RADIUS;
        actor->col_ofs_y = TYRANT_COL_RADIUS;
        actor->col_floor = TYRANT_COL_RADIUS;
        actor->col_ofs_z = 0;
        actor->col_rad_x = 0;
        actor->be_flg = tmp | TYRANT_INIT_BE_FLAGS;
    }
    shadow_alloc_slot(actor->shadow_work, 0, TYRANT_SHADOW_PACKED_SIZE, 0, &actor->pos_x);
}

void tyrant_move(TyrantActor *actor, s32 anim_data, s32 bone_data) {

    F5_FPTR_GET(k_tyrant_move_think_tbl[actor->routine.b.b1], k_tyrant_move_think_tbl_PcFn)(actor, anim_data, bone_data);
    F5_FPTR_GET(k_tyrant_move_exec_tbl[actor->routine.b.b1], TyrantStateFn)(actor, anim_data, bone_data);
    em_util_reset_anim_on_state(actor, actor->prev_state_word);
    actor->prev_state_word = actor->routine.w;
}

static inline s32 iabs(s32 x) {
    return x < 0 ? -x : x;
}

void tyrant_select_attack(TyrantSelectActor *actor) {

    SVECTOR probe_ofs;
    VECTOR probe_pos;
    s16 dir;
    s16 ang;

    if (((TyrantSelectGameState *)g_game_state)->pl_routine_0 == 5) {
        if (((TyrantSelectGameState *)g_game_state)->pl_routine_1 == 1) {
            return;
        }
    }
    if (((TyrantSelectGameState *)g_game_state)->pl_hp < 0) {
        return;
    }
    dir = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, ((TyrantSelectGameState *)g_game_state)->pl_pos_x.h.lo, ((TyrantSelectGameState *)g_game_state)->pl_pos_z.h.lo);
    ang = tyrant_angle_to_player((TyrantAngleWork *)actor);
    if (iabs(ang) < TYRANT_SEL_SLAM_ANG && actor->player_dist < TYRANT_SEL_SLAM_DIST_U && ((TyrantSelectGameState *)g_game_state)->pl_hp < TYRANT_SEL_SLAM_HP) {
        probe_ofs.vz = 0;
        probe_ofs.vx = ((TyrantSelectGameState *)g_game_state)->pl_hit_radius + TYRANT_SEL_SLAM_PROBE_PAD;
        camutil_rotate_vec_y(dir, &probe_ofs, &probe_ofs);
        probe_pos.vx = probe_ofs.vx + ((TyrantSelectGameState *)g_game_state)->pl_pos_x.w;
        probe_pos.vz = probe_ofs.vz + ((TyrantSelectGameState *)g_game_state)->pl_pos_z.w;
        if (sca_check_actor_collision(&probe_pos, 0, 1 << ((TyrantSelectGameState *)g_game_state)->pl_floor_idx, TYRANT_SCA_WALL_MASK) != 0) {
            actor->state_word = TYRANT_RTN_CORNER_SLAM;
            return;
        }
    }
    if (((TyrantSelectGameState *)g_game_state)->pl_hp < TYRANT_SEL_SMASH_HP && actor->heavy_cooldown == 0 && iabs(ang) < TYRANT_SEL_SLAM_ANG && actor->player_dist < TYRANT_SEL_CLOSE_DIST_U) {
        actor->state_word = TYRANT_RTN_HEAVY_SMASH;
        return;
    }
    if (actor->punch_cooldown != 0 && actor->grab_cooldown == 0 && iabs(ang) < TYRANT_SEL_SLAM_ANG && actor->player_dist < TYRANT_SEL_CLOSE_DIST_U) {
        actor->state_word = TYRANT_RTN_CORNER_SLAM;
        return;
    }
    if (((TyrantSelectGameState *)g_game_state)->pl_hp >= TYRANT_SEL_HOOK_HP_HIGH) {
        if (actor->punch_cooldown == 0 && actor->player_dist < TYRANT_SEL_CLOSE_DIST_U) {
            s32 ok = 0;
            if (iabs(ang) < TYRANT_SEL_HOOK_ANG_WIDE) {
                if (iabs(ang) >= TYRANT_SEL_HOOK_ANG_MIN || actor->player_dist < TYRANT_SEL_HOOK_DIST_NEAR_U) {
                    ok = 1;
                }
            }
            if (ok) {
                if ((actor->ai_flags & TYRANT_AI_FLAG_ALLOW_COMBO) && (actor_rand_u8() & 2)) {
                    actor->ai_flags &= TYRANT_AI_FLAG_COMBO_CLEAR;
                } else {
                    actor->ai_flags |= TYRANT_AI_FLAG_COMBO_READY;
                }
                actor->state_word = (ang > 0) ? TYRANT_RTN_RIGHT_HOOK : TYRANT_RTN_LEFT_HOOK;
                return;
            }
            actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, TYRANT_SEL_TURN_SPEED);
        }
    } else if (actor->punch_cooldown == 0 && actor->player_dist < TYRANT_SEL_SLAM_DIST_U) {
        if (iabs(ang) < TYRANT_SEL_HOOK_ANG_LOW) {
            s32 *state_ptr = &actor->state_word;
            actor->ai_flags |= TYRANT_AI_FLAG_COMBO_READY;
            *state_ptr = (ang > 0) ? TYRANT_RTN_RIGHT_HOOK : TYRANT_RTN_LEFT_HOOK;
            return;
        }
        actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, TYRANT_SEL_TURN_SPEED);
    }
    if (actor->charge_cooldown == 0 &&
        (actor->type_flags & TYRANT_TYPE_TIER_MASK) != TYRANT_TYPE_TIER_1 &&
        ((TyrantSelectSub *)actor)->sub_routine != 2 &&
        ((TyrantSelectGameState *)g_game_state)->pl_hp >= TYRANT_SEL_LUNGE_HP &&
        (actor_rand_u8() & BIT_MASK_5) == 8 &&
        (actor->player_dist > TYRANT_SEL_LUNGE_DIST_MIN_U && actor->player_dist < TYRANT_SEL_LUNGE_DIST_MAX_U) &&
        iabs(ang) < TYRANT_SEL_LUNGE_ANG) {
        actor->state_word = TYRANT_RTN_LUNGE_PUNCH;
    }
}

void tyrant_idle_think(void) {

}

void tyrant_idle_exec(void) {

}

void tyrant_walk_think(void) {

}

void tyrant_walk_exec(TyrantWalkWork *actor) {

    s32 ok;

    tyrant_select_attack((TyrantSelectActor *)actor);
    if ((actor->type_flags & TYRANT_TYPE_TIER_MASK) == TYRANT_TYPE_TIER_1) {
        ok = actor->player_dist < TYRANT_WALK_MAX_DIST_T1_U;
    } else {
        ok = actor->player_dist < TYRANT_WALK_MAX_DIST_STD_U;
    }
    if (!ok) {
        actor->routine.w = RE2_RTN_MOVE_2;
        return;
    }
    tyrant_angle_to_player((TyrantAngleWork *)actor);
    switch (actor->routine.b.b2) {
    case TYRANT_WALK_INIT:
        actor->state_timer = 0;
        actor->walk_timer = 0;
        actor->anim_frame = 0;
        actor->routine.b.b2++;
    case TYRANT_WALK_LOOP:
        em_util_step_anim_move_xz(actor, 1, TYRANT_ANIM_BLEND_STD, 0);
        if (F5_PTR_GET(actor->avoid_rect, void) != NULL) {
            u16 dir = sca_get_box_edge_dir(&actor->pos_x, F5_PTR_GET(actor->avoid_rect, void));
            if (actor_calc_turn_step_yaw(actor, (s16)((dir * ANGLE_90) + ANGLE_180), TYRANT_AVOID_YAW_STEP) == 0) {
                actor->state_timer++;
            } else if (actor->state_timer < TYRANT_AVOID_RESET_TICKS) {
                actor->state_timer = 0;
            }
        }
        actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, TYRANT_WALK_TURN_SPEED);
        if (F5_PTR_GET(actor->avoid_rect, void) != NULL && actor->state_timer >= TYRANT_AVOID_TURN_TICKS) {
            actor->rot_y += tyrant_get_avoid_turn_dir((TyrantAvoidWork *)actor) << 5;
            if (actor->state_timer >= TYRANT_AVOID_WALK_WRAP_TICKS) {
                actor->state_timer = 0;
            }
        }
        break;
    }
}

void tyrant_approach_think(void) {

}

void tyrant_approach_exec(TyrantActor *actor) {

    void *a1;

    tyrant_select_attack((TyrantSelectActor *)actor);
    if (((TyrantApproachGameState *)g_game_state)->pl_hp >= 0 && actor->player_dist < TYRANT_APPROACH_STOP_DIST_U) {
        actor->routine.w = RE2_RTN_MOVE_1;
        return;
    }
    tyrant_angle_to_player((TyrantAngleWork *)actor);
    switch (actor->routine.b.b2) {
    case TYRANT_APPROACH_INIT:
        actor->state_timer = 0;
        actor->walk_timer = 0;
        actor->routine.b.b2 += 1;
    case TYRANT_APPROACH_LOOP:
        em_util_step_anim_move_xz(actor, 8, TYRANT_ANIM_BLEND_STD, 0);
        a1 = F5_PTR_GET(actor->avoid_rect, void);
        if (a1 != NULL) {
            u16 dir = sca_get_box_edge_dir(&actor->pos_x, a1);
            if (actor_calc_turn_step_yaw(actor, (s16)((dir * ANGLE_90) + ANGLE_180), TYRANT_AVOID_YAW_STEP) == 0) {
                actor->state_timer += 1;
            } else if (actor->state_timer < TYRANT_AVOID_RESET_TICKS) {
                actor->state_timer = 0;
            }
        }
        actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, TYRANT_SEL_TURN_SPEED);
        if (actor->state_timer >= TYRANT_AVOID_TURN_TICKS) {
            actor->rot_y += tyrant_get_avoid_turn_dir((TyrantAvoidWork *)actor) << 5;
            if (actor->state_timer >= TYRANT_AVOID_APPR_WRAP_TICKS) {
                actor->state_timer = 0;
            }
        }
        break;
    }
}

void tyrant_heavy_smash_think(void) {

}

void tyrant_heavy_smash_exec(TyrantSmashWork *actor) {

    TyrantRightHandParts *parts = F5_PTR_GET(actor->parts, TyrantRightHandParts);
    TyrantPlayerState *pl = (TyrantPlayerState *)g_player_actor;
    SVECTOR sv1;
    SVECTOR sv2;
    s16 ang;

    switch (actor->state.bytes.step) {
    case TYRANT_SMASH_INIT:
        actor->state.bytes.step = 1;
        actor->state_timer = 0;
    case TYRANT_SMASH_SWING:
        ang = tyrant_angle_to_player((TyrantAngleWork *)actor);
        if ((u32)(actor->anim_frame - 1) < TYRANT_SMASH_ABORT_FRAMES_U) {
            s32 a = ang;
            if (a < 0) {
                a = -a;
            }
            if (a >= TYRANT_SMASH_ABORT_ANG || actor->player_dist > TYRANT_SMASH_ABORT_DIST_U) {
                actor->state.bytes.step = 3;
                actor->heavy_cooldown = TYRANT_SMASH_ABORT_CD;
                actor->state.word = RE2_RTN_MOVE_1;
                return;
            }
        }
        actor->state.bytes.step += em_util_step_anim_move_xz(actor, 2, TYRANT_ANIM_BLEND_STD, 0);
        actor_turn_toward_xz(actor, ((TyrantSmashGameState *)g_game_state)->pl_pos_x, ((TyrantSmashGameState *)g_game_state)->pl_pos_z, 4);
        sv1.vx = actor->prev_hand_x;
        sv1.vz = actor->prev_hand_z;
        if (tyrant_check_punch_hit((TyrantActor *)actor, TYRANT_PART_RIGHT_HAND, TYRANT_SMASH_HIT_MIN_FRAME, TYRANT_SMASH_HIT_MAX_FRAME, TYRANT_SMASH_HIT_RADIUS) != 0) {
            sndmgr_queue_actor_sfx(2, actor);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, BYTE_MASK, 0);
            pad_rumble_add_ramp(4, BYTE_MASK, TYRANT_RUMBLE_RAMP_END, 8);
            tyrant_knockback_player((TyrantKnockbackWork *)actor, (SVec *)&sv1, TYRANT_PART_RIGHT_HAND);
            sv2.vx = parts->rhand_x;
            sv2.vy = parts->rhand_y;
            sv2.vz = parts->rhand_z;
            if (sv2.vy < actor->ground_y - TYRANT_GROUND_CLAMP_OFS) {
                sv2.vy = actor->ground_y - TYRANT_GROUND_CLAMP_OFS;
            }
            esp_spawn_basic(TYRANT_HIT_ESP_IMPACT, 0, &k_gte_identity_mtx, &sv2);
            tyrant_damage_player(TYRANT_SMASH_DAMAGE);
            if (((TyrantSmashGameState *)g_game_state)->pl_hp < 0) {
                ((TyrantSmashGameState *)g_game_state)->pl_hp = -1;
                pl->routine = PL_RTN_EVENT_FINISHER;
                ((TyrantSmashGameState *)g_game_state)->game_flags |= TYRANT_FINISHER_GAME_FLAGS;
                actor->state.word = TYRANT_RTN_FINISHER;
            }
        }
        break;
    case TYRANT_SMASH_ABORT:
        actor_turn_toward_xz(actor, ((TyrantSmashGameState *)g_game_state)->pl_pos_x, ((TyrantSmashGameState *)g_game_state)->pl_pos_z, 4);
        actor->anim_frame = 0;
        em_util_step_anim_primary(actor, 2, TYRANT_ANIM_BLEND_STD, 0);
        if (--actor->state_timer == 0) {
            actor->state.word = RE2_RTN_MOVE_1;
        }
        break;
    case TYRANT_SMASH_FINISH:
        actor->state.word = RE2_RTN_MOVE_1;
        break;
    }
}

void tyrant_right_hook_think(void) {

}

void tyrant_right_hook_exec(TyrantActor *actor) {

    TyrantRightHookVec prev_hand;
    TyrantRightHookVec hit_pos;
    TyrantPart *s1;
    TyrantTargetPlayer *s2;

    s2 = (TyrantTargetPlayer *)(s32 *)g_player_actor;
    s1 = F5_PTR_GET(actor->parts, TyrantPart);
    switch (actor->routine.b.b2) {
    case TYRANT_HOOK_INIT:
        actor->state_timer = 0;
        actor->routine.b.b2 += 1;
    case TYRANT_HOOK_SWING:
        if (em_util_step_anim_move_xz(actor, 6, 3, 0) != 0) {
            actor->punch_cooldown = TYRANT_HOOK_COOLDOWN;
            actor->routine.w = RE2_RTN_MOVE_1;
        }
        actor_turn_toward_xz(actor, s2->pos_x, s2->pos_z, 8);
        prev_hand.vx = actor->prev_hand_x;
        prev_hand.vz = actor->prev_hand_z;
        if (tyrant_check_sweep_hit((TyrantSweepWork *)actor, TYRANT_PART_RIGHT_HAND, 5, TYRANT_HOOK_SWEEP_MAX_FRAME, TYRANT_HOOK_SWEEP_ARC_PAD, s2->hit_radius * 2) != 0) {
            sndmgr_queue_actor_sfx(2, actor);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, TYRANT_RUMBLE_HOOK_MAG, 0);
            pad_rumble_add_ramp(4, TYRANT_RUMBLE_HOOK_MAG, TYRANT_RUMBLE_RAMP_END, 5);
            tyrant_knockback_player((TyrantKnockbackWork *)actor, (SVec *)&prev_hand, TYRANT_PART_RIGHT_HAND);
            hit_pos.vx = s1[TYRANT_PART_RIGHT_HAND].world_x.h.lo;
            hit_pos.vy = s1[TYRANT_PART_RIGHT_HAND].world_y.h.lo;
            hit_pos.vz = s1[TYRANT_PART_RIGHT_HAND].world_z.h.lo;
            if (hit_pos.vy < actor->ground_y - TYRANT_GROUND_CLAMP_OFS) {
                hit_pos.vy = actor->ground_y - TYRANT_GROUND_CLAMP_OFS;
            }
            esp_spawn_basic(TYRANT_HIT_ESP_IMPACT, 0, &k_gte_identity_mtx, &hit_pos);
            tyrant_damage_player(TYRANT_HOOK_DAMAGE);
        }
        actor->vel_z = TYRANT_HOOK_VEL_Z;
        break;
    }
}

void tyrant_left_hook_think(void) {

}

void tyrant_left_hook_exec(TyrantLeftHookWork *actor) {

    TyrantLeftHookVec sv1;
    TyrantLeftHookVec sv2;
    TyrantLeftHandParts *s1 = F5_PTR_GET(actor->parts, TyrantLeftHandParts);
    TyrantLeftHookWork *p = (TyrantLeftHookWork *)g_player_actor;

    switch (actor->routine.b.b2) {
    case TYRANT_HOOK_INIT:
        actor->state_timer = 0;
        actor->routine.b.b2++;
    case TYRANT_HOOK_SWING:
        if (em_util_step_anim_move_xz(actor, 7, 3, 0) != 0) {
            actor->punch_cooldown = TYRANT_HOOK_COOLDOWN;
            actor->routine.w = RE2_RTN_MOVE_1;
        }
        actor_turn_toward_xz(actor, p->pos_x, p->pos_z, 8);
        sv1.vx = actor->prev_hand_x;
        sv1.vz = actor->prev_hand_z;
        if (tyrant_check_sweep_hit((TyrantSweepWork *)actor, TYRANT_PART_LEFT_HAND, 5, TYRANT_HOOK_SWEEP_MAX_FRAME, TYRANT_HOOK_SWEEP_ARC_PAD, p->hit_radius * 2) != 0) {
            sndmgr_queue_actor_sfx(2, actor);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, TYRANT_RUMBLE_HOOK_MAG, 0);
            pad_rumble_add_ramp(4, TYRANT_RUMBLE_HOOK_MAG, TYRANT_RUMBLE_RAMP_END, 5);
            tyrant_knockback_player((TyrantKnockbackWork *)actor, (SVec *)&sv1, TYRANT_PART_LEFT_HAND);
            sv2.vx = s1->lhand_x;
            sv2.vy = s1->lhand_y;
            sv2.vz = s1->lhand_z;
            if (sv2.vy < actor->ground_y - TYRANT_GROUND_CLAMP_OFS) {
                sv2.vy = actor->ground_y - TYRANT_GROUND_CLAMP_OFS;
            }
            esp_spawn_basic(TYRANT_HIT_ESP_IMPACT, 0, &k_gte_identity_mtx, &sv2);
            tyrant_damage_player(TYRANT_HOOK_DAMAGE);
        }
        break;
    }
}

void tyrant_corner_slam_think(void) {

}

void tyrant_corner_slam_exec(TyrantCornerSlamWork *actor) {

    TyrantCornerSlamVec sv;
    TyrantSlamHandParts *s2 = F5_PTR_GET(actor->parts, TyrantSlamHandParts);

    switch (actor->routine.b.b2) {
    case TYRANT_SLAM_INIT:
        actor->state_timer = 0;
        actor->routine.b.b2++;
        actor->be_flg |= 4;
    case TYRANT_SLAM_STRIKE:
        actor->routine.b.b2 += em_util_step_anim_move_xz(actor, TYRANT_ANIM_ID_SMASH_SCRIPT, TYRANT_ANIM_BLEND_STD, 0);
        actor_turn_toward_xz(actor, ((TyrantSlamGameState *)g_game_state)->pl_pos_x, ((TyrantSlamGameState *)g_game_state)->pl_pos_z, 8);
        if (tyrant_check_punch_hit((TyrantActor *)actor, TYRANT_PART_RIGHT_HAND, TYRANT_SLAM_HIT_MIN_FRAME, TYRANT_SLAM_HIT_MAX_FRAME, TYRANT_SLAM_HIT_RADIUS) != 0) {
            sndmgr_queue_actor_sfx(2, actor);
            g_player_state_word = RE2_RTN_DAMAGE_0;
            ((TyrantSlamGameState *)g_game_state)->pl_routine_1 += actor_same_facing_hemi(actor, (TyrantCornerSlamWork *)g_player_actor);
            sv.vx = s2->rhand_x;
            sv.vy = s2->rhand_y;
            sv.vz = s2->rhand_z;
            if (sv.vy < actor->ground_y - TYRANT_GROUND_CLAMP_OFS) {
                sv.vy = actor->ground_y - TYRANT_GROUND_CLAMP_OFS;
            }
            esp_spawn_basic(TYRANT_HIT_ESP_IMPACT, 0, &k_gte_identity_mtx, &sv);
            sv.vy += TYRANT_SLAM_EXTRA_VY_OFS;
            esp_spawn_basic(TYRANT_HIT_ESP_SLAM_EXTRA, 0, &k_gte_identity_mtx, &sv);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, BYTE_MASK, 0);
            pad_rumble_add_ramp(4, BYTE_MASK, TYRANT_RUMBLE_RAMP_END, 8);
            tyrant_damage_player(TYRANT_SLAM_DAMAGE);
        }
        break;
    case TYRANT_SLAM_RECOVER:
        actor->grab_cooldown = TYRANT_SLAM_COOLDOWN;
        actor->routine.w = RE2_RTN_MOVE_1;
        actor->be_flg &= ~4;
        break;
    }
}

void tyrant_combo_punch_think(void) {

}

void tyrant_combo_punch_exec(TyrantComboPunchWork *actor) {

    TyrantComboPunchVec sv2;
    TyrantComboPunchVec sv;
    TyrantComboHandParts *parts = F5_PTR_GET(actor->parts, TyrantComboHandParts);
    TyrantComboPunchWork *pl = (TyrantComboPunchWork *)g_player_actor;
    s16 vy;

    switch (actor->routine.b.b2) {
    case TYRANT_COMBO_INIT:
        actor->state_timer = 0;
        actor->routine.b.b2++;
    case TYRANT_COMBO_FIRST_HIT:
        if (em_util_step_anim_move_xz(actor, TYRANT_ANIM_ID_COMBO, TYRANT_ANIM_BLEND_STD, 0) != 0) {
            actor->routine.w = RE2_RTN_MOVE_1;
        }
        actor_turn_toward_xz(actor, pl->pos_x, pl->pos_z, 8);
        sv2.vx = actor->prev_hand_x;
        sv2.vz = actor->prev_hand_z;
        if (tyrant_check_punch_hit((TyrantActor *)actor, TYRANT_PART_LEFT_HAND, TYRANT_COMBO_HIT_MIN_FRAME, TYRANT_COMBO_HIT_MAX_FRAME, TYRANT_COMBO_HIT_RADIUS) != 0) {
            sndmgr_queue_actor_sfx(2, actor);
            actor_turn_toward_xz(pl, actor->pos_x, actor->pos_z, ANGLE_22_5);
            do {
                s32 vy32;
                sv.vx = parts->lhand_x;
                vy = parts->lhand_y;
                sv.vy = vy;
                vy32 = vy;
                sv.vz = parts->lhand_z;
                pl->routine.w = RE2_RTN_DAMAGE_0;
                if (vy32 < actor->ground_y - TYRANT_GROUND_CLAMP_OFS) {
                    sv.vy = actor->ground_y - TYRANT_GROUND_CLAMP_OFS;
                }
            } while (0);
            esp_spawn_basic(TYRANT_HIT_ESP_IMPACT, 0, &k_gte_identity_mtx, &sv);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, TYRANT_RUMBLE_HOOK_MAG, 0);
            pad_rumble_add_ramp(6, TYRANT_RUMBLE_HOOK_MAG, TYRANT_RUMBLE_RAMP_END, 8);
            tyrant_damage_player(TYRANT_COMBO_DAMAGE);
            actor->ai_flags |= TYRANT_AI_FLAG_COMBO_READY;
        }
        break;
    case TYRANT_COMBO_FOLLOWUP:
        actor->anim_state = TYRANT_ANIM_ID_COMBO;
        if (em_util_step_anim_move_xz(actor, TYRANT_ANIM_ID_COMBO, 0, 1) != 0) {
            actor->routine.w = RE2_RTN_MOVE_1;
        }
        actor_turn_toward_xz(actor, pl->pos_x, pl->pos_z, 8);
        if (actor->anim_frame == TYRANT_COMBO_FOLLOWUP_FRAME) {
            sndmgr_queue_actor_sfx(2, actor);
            actor_turn_toward_xz(pl, actor->pos_x, actor->pos_z, ANGLE_22_5);
            tyrant_stagger_player(actor);
            sv.vx = parts->lhand_x;
            sv.vy = parts->lhand_y;
            sv.vz = parts->lhand_z;
            esp_spawn_basic(TYRANT_HIT_ESP_IMPACT, 0, &k_gte_identity_mtx, &sv);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_ramp(TYRANT_RUMBLE_COMBO2_FRAMES, TYRANT_RUMBLE_COMBO2_MAG, TYRANT_RUMBLE_RAMP_END, 0);
            tyrant_damage_player(TYRANT_COMBO_DAMAGE);
        }
        break;
    }
}

void tyrant_lunge_punch_think(void) {

}

void tyrant_lunge_punch_exec(TyrantActor *actor) {

    TyrantLungePunchVec prev_hand;
    TyrantLungePunchVec hit_pos;
    TyrantPart *s1;

    s1 = F5_PTR_GET(actor->parts, TyrantPart);
    switch (actor->routine.b.b2) {
    case TYRANT_LUNGE_INIT:
        actor->routine.b.b2 = 1;
        actor->charge_cooldown = TYRANT_LUNGE_COOLDOWN;
        actor->state_timer = 0;
    case TYRANT_LUNGE_STRIKE:
        actor->routine.b.b2 += em_util_step_anim_move_xz(actor, 3, TYRANT_ANIM_BLEND_STD, 0);
        actor_turn_toward_xz(actor, ((TyrantLungeGameState *)g_game_state)->pl_pos_x, ((TyrantLungeGameState *)g_game_state)->pl_pos_z, TYRANT_LUNGE_TURN_SPEED);
        prev_hand.vx = actor->prev_hand_x;
        prev_hand.vz = actor->prev_hand_z;
        if (tyrant_check_punch_hit(actor, TYRANT_PART_RIGHT_HAND, TYRANT_LUNGE_HIT_MIN_FRAME, TYRANT_LUNGE_HIT_MAX_FRAME, TYRANT_LUNGE_HIT_RADIUS) != 0) {
            sndmgr_queue_actor_sfx(2, actor);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, TYRANT_RUMBLE_HOOK_MAG, 0);
            pad_rumble_add_ramp(4, TYRANT_RUMBLE_HOOK_MAG, TYRANT_RUMBLE_RAMP_END, 8);
            tyrant_knockback_player((TyrantKnockbackWork *)actor, (SVec *)&prev_hand, TYRANT_PART_RIGHT_HAND);
            hit_pos.vx = s1[TYRANT_PART_RIGHT_HAND].world_x.h.lo;
            hit_pos.vy = s1[TYRANT_PART_RIGHT_HAND].world_y.h.lo;
            hit_pos.vz = s1[TYRANT_PART_RIGHT_HAND].world_z.h.lo;
            esp_spawn_basic(TYRANT_HIT_ESP_IMPACT, 0, &k_gte_identity_mtx, &hit_pos);
            tyrant_damage_player(TYRANT_LUNGE_DAMAGE);
        }
        break;
    case TYRANT_LUNGE_FINISH:
        actor->routine.w = RE2_RTN_MOVE_1;
        break;
    }
}

void tyrant_heli_drop_think(void) {

}

void tyrant_heli_drop_exec(TyrantHeliDropWork *actor) {

    switch (actor->routine.b.b2) {
    case TYRANT_HELI_INIT:
        actor->state_timer = TYRANT_HELI_HOLD_TICKS;
        actor->script_trigger = 0;
        actor->routine.b.b2++;
        actor->be_flg |= TYRANT_BE_FLAG_HELI;
    case TYRANT_HELI_WAIT_TRIGGER:
        if (actor->script_trigger != 0) {
            ((TyrantHeliDropGameState *)g_game_state)->event_flags |= TYRANT_EVENT_FLAG_HELI;
            actor->pos_x = TYRANT_HELI_START_X;
            actor->pos_y = TYRANT_HELI_START_Y;
            actor->pos_z = TYRANT_HELI_START_Z;
            actor->rot_y = ANGLE_180;
            actor->routine.b.b2++;
        }
        break;
    case TYRANT_HELI_DESCEND:
        if (em_util_step_anim_move_xz(actor, TYRANT_ANIM_ID_DROP, 0, 0) != 0) {
            actor->routine.w = RE2_RTN_MOVE_1;
            actor->be_flg &= ~TYRANT_BE_FLAG_HELI;
        }
        if (actor->anim_frame == TYRANT_HELI_HOLD_FRAME) {
            if (actor->state_timer != 0) {
                actor->state_timer--;
                actor->pos_y -= TYRANT_HELI_DESCEND_Y_STEP;
                if (actor->state_timer == 0) {
                    actor->script_done = 1;
                }
                actor->anim_frame = TYRANT_HELI_LOOP_FRAME;
            } else {
                actor->pos_x = TYRANT_HELI_LAND_X;
                actor->pos_y = TYRANT_HELI_LAND_Y;
                actor->pos_z = TYRANT_HELI_LAND_Z;
                actor->rot_y = TYRANT_HELI_LAND_YAW;
                actor->type_flags &= ~TYRANT_TYPE_FLAG_SCRIPTED;
            }
        }
        break;
    }
}

void tyrant_script_walk_think(void) {

}

void tyrant_script_walk_exec(TyrantScriptWalkWork *actor) {

    switch (actor->routine_2) {
    case TYRANT_SWALK_INIT:
        actor->script_trigger = 0;
        actor->sub_flags |= 4;
        actor->routine_2++;
        actor->be_flg |= 8;
    case TYRANT_SWALK_WAIT_START:
        if (!(actor->script_trigger & 1)) {
            break;
        }
        actor->routine_2++;
    case TYRANT_SWALK_WALK_IN:
        em_util_step_anim_move_xz(actor, 1, 0, 0);
        if (actor->script_trigger & 2) {
            actor->anim_state.w = TYRANT_ANIM_STATE_SWALK_POSE;
            actor->routine_2++;
        }
        break;
    case TYRANT_SWALK_SCENE_POSE:
        actor->anim_state.b = 0;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), TYRANT_SKEL_FLAG_POSE);
        if (actor->script_trigger & 4) {
            actor->routine_2++;
        }
        break;
    case TYRANT_SWALK_WALK_OUT:
        em_util_step_anim_move_xz(actor, 1, TYRANT_ANIM_BLEND_LONG, 0);
        break;
    }
}

void tyrant_ceiling_drop_think(void) {

}

void tyrant_ceiling_drop_exec(TyrantActor *actor, s32 anim_data, s32 bone_data) {

    s32 next_y;
    u8 step;

    step = actor->routine.b.b2;
    switch (step) {
    case TYRANT_CEIL_INIT:
        actor->script_trigger.s = 0;
        actor->script_done = 0;
        actor->routine.b.b2 += 1;
    case TYRANT_CEIL_WAIT_TRIGGER:
        if (actor->script_trigger.s != 0) {
            actor->pos_y = TYRANT_CEIL_START_Y;
            actor->anim_state.w = TYRANT_ANIM_STATE_DROP_HOLD;
            actor->type_flags &= TYRANT_TYPE_FLAG_SCRIPTED_CLR;
            actor->routine.b.b2 += 1;
descend_step:
            actor->anim_state.b.b0 = TYRANT_ANIM_ID_DROP;
            actor->anim_state.b.b1 = TYRANT_DROP_FRAME_HOLD;
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, bone_data), TYRANT_SKEL_FLAG_FAST);
            next_y = actor->pos_y + TYRANT_DROP_FALL_Y_STEP;
            actor->pos_y = next_y;
            if (next_y == 0) {
                actor->routine.b.b2 += 1;
                return;
            }
        } else {
            return;
        }
        break;
    case TYRANT_CEIL_DESCEND:
        goto descend_step;
    case TYRANT_CEIL_LAND:
        actor->anim_state.b.b0 = TYRANT_ANIM_ID_DROP;
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, bone_data), TYRANT_SKEL_FLAG_FAST);
        return;
    case TYRANT_CEIL_WAIT_RESUME:
        if (actor->script_done != 0) {
            actor->routine.w = RE2_RTN_MOVE_1;
        }
        break;
    default:
        return;
    }
}

void tyrant_script_smash_think(void) {

}

void tyrant_script_smash_exec(TyrantActor *actor) {

    u16 trig;
    u8 step;

    step = actor->routine.b.b2;
    switch (step) {
    case TYRANT_SSMASH_INIT:
        actor->script_trigger.u = 0U;
        actor->routine.b.b2 += 1;
    case TYRANT_SSMASH_WAIT:
        trig = actor->script_trigger.u;
        if (trig & 8) {
            actor->routine.b.b2 = 5U;
            return;
        }
        if ((trig << TYRANT_HALFWORD_SHIFT) != 0) {
            actor->routine.b.b2 += 1;
smash_walk_step:
            em_util_step_anim_move_xz(actor, 1, TYRANT_ANIM_BLEND_STD, 0);
            if (actor->script_trigger.u & 2) {
                actor->routine.b.b2 += 1;
smash_windup_step:
                em_util_step_anim_primary(actor, TYRANT_ANIM_ID_SMASH_SCRIPT, TYRANT_ANIM_BLEND_LONG, 0);
                actor->anim_state.b.b1 = 1;
                if (actor->script_trigger.u & 4) {
                    actor->anim_state.b.b1 = 0;
                    actor->routine.b.b2 += 1;
smash_strike_step:
                    actor->routine.b.b2 += em_util_step_anim_move_xz(actor, TYRANT_ANIM_ID_SMASH_SCRIPT, TYRANT_ANIM_BLEND_STD, 0);
                    return;
                }
            }
        } else {
            return;
        }
        break;
    case TYRANT_SSMASH_WALK:
        goto smash_walk_step;
    case TYRANT_SSMASH_WINDUP:
        goto smash_windup_step;
    case TYRANT_SSMASH_STRIKE:
        goto smash_strike_step;
    case TYRANT_SSMASH_FINISH:
        if (actor->script_trigger.u & 8) {
            actor->routine.w = RE2_RTN_MOVE_1;
            actor->type_flags &= TYRANT_TYPE_FLAG_SCRIPTED_CLR;
        }
        break;
    default:
        return;
    }
}

void tyrant_foundry_scene_a_think(void) {

}

void tyrant_foundry_scene_a_exec(TyrantFoundrySceneAWork *actor, s32 anim_data, s32 bone_data) {

    switch (actor->routine_2) {
    case TYRANT_FA_INIT:
        actor->pos_y = TYRANT_FA_INIT_Y;
        actor->script_trigger = 0;
        actor->state_timer = 0;
        actor->be_flg |= TYRANT_BE_FLAG_CUTSCENE;
        actor->routine_2++;
    case TYRANT_FA_WAIT_DROP:
        if (actor->script_trigger != 1) {
            break;
        }
        actor->pos_y = TYRANT_FA_DROP_START_Y;
        actor->anim_state.w = TYRANT_ANIM_STATE_DROP_HOLD;
        actor->routine_2++;
    case TYRANT_FA_DESCEND:
        actor->anim_state.b.b0 = TYRANT_ANIM_ID_DROP;
        actor->anim_state.b.b1 = TYRANT_DROP_FRAME_HOLD;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, bone_data), TYRANT_SKEL_FLAG_FAST);
        actor->pos_y += TYRANT_DROP_FALL_Y_STEP;
        if (actor->pos_y == TYRANT_FA_LAND_Y) {
            actor->routine_2++;
        }
        break;
    case TYRANT_FA_LAND:
        actor->anim_state.b.b0 = TYRANT_ANIM_ID_DROP;
        actor->routine_2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data), F5_PTR(void, bone_data), TYRANT_SKEL_FLAG_FAST);
        break;
    case TYRANT_FA_WAIT_WALK:
        if (actor->script_trigger != 2) {
            break;
        }
        actor->routine_2++;
    case TYRANT_FA_WALK:
        em_util_step_anim_move_xz(actor, 1, TYRANT_ANIM_BLEND_STD, 0);
        if (actor->script_trigger == 3) {
            actor->routine_2++;
        }
        break;
    case TYRANT_FA_STAGGER:
        actor->routine_2 += em_util_step_anim_move_xz(actor, 9, TYRANT_ANIM_BLEND_STD, 0);
        break;
    case TYRANT_FA_WAIT_RISE:
        if (actor->script_trigger != 4) {
            break;
        }
        actor->anim_state.w = TYRANT_ANIM_STATE_FA_RISE;
        actor->routine_2++;
    case TYRANT_FA_RISE:
        actor->anim_state.b.b0 = 1;
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), 0);
        actor->routine_2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), TYRANT_SKEL_FLAG_INIT);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case TYRANT_FA_WAIT_TURN:
        if (actor->script_trigger != 5) {
            break;
        }
        actor->anim_state.w = TYRANT_ANIM_STATE_INIT;
        actor->rot_y += ANGLE_180;
        actor->routine_2++;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), TYRANT_SKEL_FLAG_FAST);
        break;
    case TYRANT_FA_APPROACH:
        em_util_step_anim_move_xz(actor, 8, 3, 0);
        if (actor->script_trigger != 6) {
            break;
        }
        actor->anim_state.w = TYRANT_ANIM_STATE_FA_GRAB;
        actor->routine_2++;
    case TYRANT_FA_GRAB_HOLD:
        actor->anim_state.b.b0 = 2;
        if (actor->script_trigger == 7) {
            actor->anim_state.w = TYRANT_ANIM_STATE_FA_THROW;
            actor->routine_2++;
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), TYRANT_SKEL_FLAG_STD) != 0) {
            actor->anim_state.b.b1 = TYRANT_FA_GRAB_LOOP_FRAME;
        }
        break;
    case TYRANT_FA_THROW:
        actor->anim_state.b.b0 = 3;
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), TYRANT_SKEL_FLAG_STD) != 0) {
            actor->routine_2++;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case TYRANT_FA_WAIT_PUSH:
        if (actor->script_trigger != 8) {
            break;
        }
        actor->anim_state.w = TYRANT_ANIM_STATE_FA_FALL;
        actor->rot_y += ANGLE_180;
        actor->routine_2++;
    case TYRANT_FA_PREP_FALL:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), TYRANT_SKEL_FLAG_FAST);
        if (actor->script_trigger == 8) {
            actor->anim_state.w = TYRANT_ANIM_STATE_FA_FALL;
            actor->routine_2++;
        }
        break;
    case TYRANT_FA_DELAY_FALL:
        actor->routine_2++;
        break;
    case TYRANT_FA_FALL_OVER:
        actor->anim_state.b.b0 = 4;
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), TYRANT_SKEL_FLAG_FAST) != 0) {
            actor->anim_state.w = TYRANT_ANIM_STATE_FA_END;
            actor->routine_2++;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case TYRANT_FA_FALL_END:
        actor->anim_state.b.b0 = 0;
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), 0);
        actor->routine_2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), TYRANT_SKEL_FLAG_STD);
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void tyrant_foundry_scene_b_think(void) {

}

void tyrant_foundry_scene_b_exec(TyrantFoundrySceneBWork *actor) {

    switch (actor->routine.b.b2) {
    case TYRANT_FB_INIT:
        actor->script_trigger = 0;
        actor->be_flg |= TYRANT_BE_FLAG_CUTSCENE;
        actor->routine.b.b2++;
    case TYRANT_FB_WAIT_WALK:
        if (actor->script_trigger != 1) {
            break;
        }
        actor->routine.b.b2++;
    case TYRANT_FB_WALK_1:
        em_util_step_anim_move_xz(actor, 1, TYRANT_ANIM_BLEND_STD, 0);
        if (actor->script_trigger != 2) {
            break;
        }
        actor->routine.b.b2++;
    case TYRANT_FB_SMASH:
        actor->routine.b.b2 += em_util_step_anim_move_xz(actor, 2, TYRANT_ANIM_BLEND_STD, 0);
        break;
    case TYRANT_FB_WAIT_WALK_2:
        if (actor->script_trigger != 6) {
            break;
        }
        actor->routine.b.b2++;
    case TYRANT_FB_WALK_2:
        em_util_step_anim_move_xz(actor, 1, TYRANT_ANIM_BLEND_STD, 0);
        if (actor->script_trigger == 3) {
            actor->anim_state.w = TYRANT_ANIM_STATE_FB_GRAB;
            actor->routine.b.b2++;
        }
        break;
    case TYRANT_FB_GRAB:
        actor->anim_state.b.b0 = 1;
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), 0);
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), TYRANT_SKEL_FLAG_FB_GRAB);
        actor_apply_local_vel_xz(actor, 0);
    case TYRANT_FB_WAIT_TURN:
        if (actor->script_trigger == 4) {
            actor->anim_state.w = TYRANT_ANIM_STATE_INIT;
            actor->rot_y += ANGLE_180;
            actor->routine.b.b2++;
            skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), TYRANT_SKEL_FLAG_FAST);
        }
        break;
    case TYRANT_FB_WALK_3:
        em_util_step_anim_move_xz(actor, 1, TYRANT_ANIM_BLEND_STD, 0);
        if (actor->script_trigger != 5) {
            break;
        }
        actor->anim_state.w = TYRANT_ANIM_STATE_FA_FALL;
        actor->routine.b.b2++;
    case TYRANT_FB_FALL_BACK:
        actor->anim_state.b.b0 = 4;
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), TYRANT_SKEL_FLAG_FAST) != 0) {
            actor->anim_state.w = TYRANT_ANIM_STATE_FB_END;
            actor_extract_anim_root_delta(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), 0);
            actor->routine.b.b2++;
        } else {
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    case TYRANT_FB_ROTATE:
        actor->rot_y += ANGLE_90;
        actor->routine.b.b2++;
    case TYRANT_FB_FALL_END:
        actor->anim_state.b.b0 = 0;
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), 0);
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->scene_anim_a), F5_PTR(void, actor->scene_anim_b), TYRANT_SKEL_FLAG_FAST);
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void tyrant_wall_burst_think(void) {

}

void tyrant_wall_burst_exec(TyrantActor *actor, s32 anim_data, s32 bone_data) {

    u8 step;

    step = actor->routine.b.b2;
    switch (step) {
    case TYRANT_WALL_INIT:
        actor->script_trigger.s = 0;
        actor->anim_state.b.b1 = 0;
        actor->be_flg |= 8;
        actor->routine.b.b2 += 1;
    case TYRANT_WALL_WAIT:
        if (actor->script_trigger.s == 1) {
            actor->anim_state.b.b1 = TYRANT_WALL_BURST_START_FRAME;
            actor->anim_state.b.b0 = TYRANT_ANIM_ID_WALL_BURST;
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_data), F5_PTR(void, bone_data), 0);
            actor->routine.b.b2 += 1;
scene_move_step:
            actor->anim_state.b.b0 = TYRANT_ANIM_ID_WALL_BURST;
            actor->routine.b.b2 += em_util_step_anim_move_xz(actor, TYRANT_ANIM_ID_WALL_BURST, 7, 0);
            return;
        }
        return;
    case TYRANT_WALL_BURST:
        goto scene_move_step;
    case TYRANT_WALL_DONE:
        actor->routine.w = RE2_RTN_MOVE_1;
        actor->be_flg &= ~8;
        actor->type_flags &= TYRANT_TYPE_FLAG_SCRIPTED_CLR;
        break;
    }
}

void tyrant_kill_finisher_think(void) {

}

void tyrant_kill_finisher_exec(TyrantFinisherWork *actor) {

    TyrantFinisherVec align_ofs;
    TyrantFinisherVec hand_pos;
    Vec32 target_pos;
    TyrantHandParts *p234;
    s32 ang;

    p234 = (TyrantHandParts *)F5_PTR_GET(actor->parts, u8);
    ang = actor_atan2_xz(actor->pos_x, actor->pos_z, ((TyrantFinisherGameState *)g_game_state)->pl_pos_x, ((TyrantFinisherGameState *)g_game_state)->pl_pos_z);
    if (actor_same_facing_hemi((s32 *)g_player_actor, actor) & BYTE_MASK) {
        align_ofs.x = TYRANT_FINISH_FRONT_OFS_X;
        align_ofs.z = TYRANT_FINISH_FRONT_OFS_Z;
    } else {
        align_ofs.x = TYRANT_FINISH_BACK_OFS_X;
        align_ofs.z = TYRANT_FINISH_BACK_OFS_Z;
        em_util_approach_s32(&actor->pos_y, ((TyrantFinisherGameState *)g_game_state)->pl_pos_y + TYRANT_FINISH_BACK_OFS_Y, 1);
    }

    switch (actor->routine_2) {
    case TYRANT_FINISH_INIT:
        actor->state_timer = 0;
        actor->be_flg |= TYRANT_BE_FLAG_CUTSCENE;
        actor->routine_2++;
    case TYRANT_FINISH_ALIGN:
        actor->anim_state = 2;
        actor->routine_2 += em_util_step_anim_move_xz(actor, 2, 3, 0);
        camutil_rotate_vec_y(actor->rot_y, &align_ofs, &align_ofs);
        target_pos.x = actor->pos_x + align_ofs.x;
        target_pos.z = actor->pos_z + align_ofs.z;
        em_util_move_toward_xz(&g_player_pos, &target_pos, TYRANT_FINISH_MOVE_SPEED_ALIGN);
        actor_turn_toward_yaw(actor, ang + TYRANT_FINISH_YAW_OFS, TYRANT_FINISH_YAW_SPEED);
        if (++actor->state_timer >= 7) {
            actor->anim_frame = 9;
            actor->routine_2++;
        }
        break;
    case TYRANT_FINISH_CRUSH:
        actor->anim_state = TYRANT_ANIM_ID_SMASH_SCRIPT;
        actor->routine_2 += em_util_step_anim_primary(actor, TYRANT_ANIM_ID_SMASH_SCRIPT, 3, 0);
        if (actor->anim_frame == TYRANT_FINISH_CRUSH_END_FRAME) {
            actor->routine_2++;
        }
        camutil_rotate_vec_y(actor->rot_y, &align_ofs, &align_ofs);
        target_pos.x = actor->pos_x + align_ofs.x;
        target_pos.z = actor->pos_z + align_ofs.z;
        em_util_move_toward_xz(&g_player_pos, &target_pos, TYRANT_FINISH_MOVE_SPEED_CRUSH);
        if (actor->anim_frame == TYRANT_FINISH_CRUSH_ESP_FRAME) {
            hand_pos.x = p234->hand_x;
            hand_pos.y = p234->hand_y;
            hand_pos.z = p234->hand_z;
            esp_spawn_basic(TYRANT_HIT_ESP_CRUSH, 0, &k_gte_identity_mtx, &hand_pos);
        }
        if (actor->anim_frame == TYRANT_FINISH_CRUSH_RMB_FRAME) {
            pad_rumble_add_small(4, 0);
            pad_rumble_add_large(TYRANT_FINISH_RMB_L_FRAMES, BYTE_MASK, 0);
            pad_rumble_add_ramp(8, BYTE_MASK, TYRANT_RUMBLE_RAMP_END, TYRANT_FINISH_RMB_L_FRAMES);
            pad_rumble_add_small(3, TYRANT_FINISH_RMB_DELAY_1);
            pad_rumble_add_ramp(TYRANT_FINISH_RMB_DUR_1, TYRANT_FINISH_RMB_MAG_1, TYRANT_FINISH_RMB_END_1, TYRANT_FINISH_RMB_DELAY_1);
            pad_rumble_add_ramp(TYRANT_FINISH_RMB_DUR_2, TYRANT_FINISH_RMB_MAG_2, TYRANT_RUMBLE_RAMP_END, TYRANT_FINISH_RMB_DELAY_2);
        }
        break;
    case TYRANT_FINISH_HOLD:
        actor_turn_toward_yaw(actor, ang + TYRANT_FINISH_YAW_OFS, TYRANT_FINISH_YAW_SPEED);
        actor->routine_2 += em_util_step_anim_primary(actor, TYRANT_ANIM_ID_FINISHER_HOLD, 3, 0);
        if (actor->anim_frame == TYRANT_FINISH_HOLD_END_FRAME) {
            actor->anim_frame = TYRANT_FINISH_HOLD_LOOP_FRAME;
        }
        break;
    }
}

void tyrant_script_stand_think(void) {

}

void tyrant_script_stand_exec(TyrantActor *actor) {

    u8 step;

    step = actor->routine.b.b2;
    switch (step) {
    case TYRANT_STAND_INIT:
        actor->script_trigger.s = 0;
        actor->disp_flags |= TYRANT_DISP_FLAG_STAND;
        actor->routine.b.b2 += 1;
        em_util_step_anim_move_xz(actor, 0, 0, 0);
        actor->be_flg |= 8;
    case TYRANT_STAND_WAIT:
        if (actor->script_trigger.s != 0) {
            actor->routine.b.b2 += 1;
stand_idle_step:
            em_util_step_anim_move_xz(actor, 0, 0, 0);
            if (actor->script_trigger.s == 2) {
                actor->routine.b.b2 += 1;
            }
        }
        return;
    case TYRANT_STAND_IDLE:
        goto stand_idle_step;
    }
}

void tyrant_player_finisher_death(TyrantPlayerDeathWork *player, s32 anim_data, s32 bone_data) {

    TyrantPlayerDeathWork *target = F5_PTR_GET(player->attacker, TyrantPlayerDeathWork);
    s32 flag = (u8)actor_same_facing_hemi(player, target);

    switch (player->routine.b.b2) {
    case TYRANT_PLDEATH_INIT:
        player->routine.b.b2 = 1;
        player->state_timer = 0;
        player->anim_state.w = (((player->routine.b.b1 & 1) + 3) << 24) + TYRANT_ANIM_STATE_FA_END;
        player->be_flg |= TYRANT_BE_FLAG_CUTSCENE;
        sndmgr_queue_sfx_3d(((flag + 1) << 16) | TYRANT_PL_SFX_DEATH_BASE, &player->pos_x);
        player->sub_flags |= TYRANT_PL_SUB_FLAG_GRABBED;
    case TYRANT_PLDEATH_FALL:
        if (flag != 0) {
            tyrant_turn_away_from((TyrantActor *)player, target->pos_x, target->pos_z, TYRANT_PLDEATH_TURN_FAST);
        } else {
            actor_turn_toward_xz(player, target->pos_x, target->pos_z, TYRANT_PLDEATH_TURN_FAST);
        }
        if (player->anim_state.b.b1 < 6 || ((TyrantPlayerDeathGameState *)g_game_state)->frame_toggle != 0) {
            skelanim_step_euler_keyframe(player, F5_PTR(void, anim_data), F5_PTR(void, bone_data), TYRANT_SKEL_FLAG_STD);
        }
        if (player->anim_state.b.b1 == TYRANT_PLDEATH_FALL_END_FRAME) {
            player->routine.b.b2++;
        }
        break;
    case TYRANT_PLDEATH_GRAB_START:
        sndmgr_queue_sfx_3d(((flag + 1) << 16) | TYRANT_PL_SFX_DEATH_BASE, &player->pos_x);
        player->anim_state.w = TYRANT_ANIM_STATE_PL_LIFT;
        player->routine.b.b2++;
    case TYRANT_PLDEATH_LIFT:
        if (flag != 0) {
            tyrant_turn_away_from((TyrantActor *)player, target->pos_x, target->pos_z, TYRANT_PLDEATH_TURN_SLOW);
        } else {
            actor_turn_toward_xz(player, target->pos_x, target->pos_z, TYRANT_PLDEATH_TURN_SLOW);
        }
        player->routine.b.b2 += skelanim_step_euler_keyframe(player, F5_PTR(void, player->grab_anim_a), F5_PTR(void, player->grab_anim_b), TYRANT_SKEL_FLAG_STD);
        break;
    case TYRANT_PLDEATH_HOLD:
        if (++player->state_timer >= TYRANT_PLDEATH_HOLD_TICKS) {
            player->routine.b.b2++;
        }
        break;
    case TYRANT_PLDEATH_DROP_START:
        sndmgr_queue_sfx_3d(((flag + 1) << 16) | TYRANT_PL_SFX_DEATH_BASE, &player->pos_x);
        player->anim_state.w = TYRANT_ANIM_STATE_PL_DROP;
        player->routine.b.b2++;
    case TYRANT_PLDEATH_DROP_PLAY:
        player->routine.b.b2 += skelanim_step_euler_keyframe(player, F5_PTR(void, player->grab_anim_a), F5_PTR(void, player->grab_anim_b), TYRANT_SKEL_FLAG_STD);
        if (player->anim_state.b.b1 == TYRANT_PLDEATH_DROP_END_FRAME) {
            player->routine.b.b2++;
        }
        break;
    }
}

void tyrant_select_damage_react(TyrantActor *actor) {
    s8 val;

    if (actor->hp < TYRANT_HP_BASE_OFFSET) {
        val = 3;
    } else if (tyrant_roll_flinch_bag(4, (u32 *)&g_tyrant_flinch_bag_rem, (u32 *)&g_tyrant_flinch_bag_bits) == 0) {
        val = 4;
    } else if (actor->damage_flags & TYRANT_DMG_FLAG_HEAVY) {
        val = 1;
    } else {
        actor->hit_zone = 0;
        return;
    }
    actor->hit_zone = val;
}

void tyrant_damage(TyrantActor *actor, s32 anim_data, s32 bone_data) {
    u8 weapon_id;

    weapon_id = actor->routine.b.b1;
    if (weapon_id != INVALID_IDX_U8) {
        actor->hit_weapon_id = weapon_id;
        tyrant_spawn_weapon_hit_fx(actor);
        actor->routine.b.b1 = (u8)INVALID_IDX_U8;
        tyrant_select_damage_react(actor);
    }
    F5_FPTR_GET(k_tyrant_damage_react_tbl[actor->hit_zone], TyrantStateFn)(actor, anim_data, bone_data);
}

void tyrant_damage_flinch_light(TyrantActor *actor) {

    u8 step;

    step = actor->routine.b.b3;
    switch (step) {
    case TYRANT_FLINCH_LT_INIT:
        actor->routine.b.b3 = 1U;
        actor->state_timer = (s16)(actor_rand_u8() & 1);
    case TYRANT_FLINCH_LT_PLAY:
        actor->routine.b.b3 += em_util_step_anim_move_xz(actor, actor->state_timer + 4, TYRANT_ANIM_BLEND_STD, 0);
        actor_turn_toward_xz(actor, ((TyrantFlinchGameState *)g_game_state)->pl_pos_x, ((TyrantFlinchGameState *)g_game_state)->pl_pos_z, 8);
        return;
    case TYRANT_FLINCH_LT_DONE:
        actor->routine.w = RE2_RTN_MOVE_1;
        return;
    }
}

void tyrant_damage_flinch_heavy(TyrantActor *actor) {

    u8 step;

    step = actor->routine.b.b3;
    switch (step) {
    case TYRANT_FLINCH_HV_PLAY:
        actor->routine.b.b3 += em_util_step_anim_move_xz(actor, 9, TYRANT_ANIM_BLEND_STD, 0);
        return;
    case TYRANT_FLINCH_HV_DONE:
        actor->routine.w = RE2_RTN_MOVE_1;
        return;
    }
}

void tyrant_damage_kneel_down(TyrantActor *actor) {

    switch (actor->routine.b.b3) {
    case TYRANT_KNEEL_INIT:
        actor_set_defeated_flag(actor);
        actor->script_trigger.s = 0;
        actor->hit_cooldown |= S8_SIGN_BIT;
        actor->type_flags |= TYRANT_TYPE_FLAG_SCRIPTED;
        actor->routine.b.b3 += 1;
    case TYRANT_KNEEL_FALL:
        actor->routine.b.b3 += em_util_step_anim_move_xz(actor, TYRANT_ANIM_ID_KNEEL_FALL, TYRANT_ANIM_BLEND_STD, 0);
        break;
    case TYRANT_KNEEL_DOWN_WAIT:
        actor->be_flg |= 2;
        if (actor->script_trigger.s != 0) {
            actor->script_trigger.s = 0;
            actor->routine.b.b3 = 3;
        }
        break;
    case TYRANT_KNEEL_RISE_WAIT:
        actor->anim_state.b.b1 = 0;
        em_util_step_anim_primary(actor, TYRANT_ANIM_ID_KNEEL_RISE, 0, 0);
        if (actor->script_trigger.s != 0) {
            actor->routine.b.b3 += 1;
        }
        break;
    case TYRANT_KNEEL_RISE_PLAY:
        actor->routine.b.b3 += em_util_step_anim_primary(actor, TYRANT_ANIM_ID_KNEEL_RISE, 0, 0);
        break;
    case TYRANT_KNEEL_DONE:
        break;
    }
}

void tyrant_damage_ignore(TyrantActor *actor) {

    actor->routine.w = actor->saved_routine;
    if (actor->routine.b.b0 == 1) {
        F5_FPTR_GET(k_tyrant_move_exec_tbl[actor->routine.b.b1], TyrantStateFn)();
        return;
    }
    actor->routine.w = RE2_RTN_MOVE_1;
}

void tyrant_select_death_react(TyrantActor *actor) {
    actor->hit_zone = 0;
}

s32 tyrant_die(TyrantActor *actor, s32 anim_data, s32 bone_data) {
    if (actor->routine.b.b1 != INVALID_IDX_U8) {
        actor->routine.b.b1 = (u8)INVALID_IDX_U8;
        tyrant_select_death_react(actor);
    }
    return F5_FPTR_GET(k_tyrant_death_grab_tbl[actor->hit_zone], TyrantStateFn)(actor, anim_data, bone_data);
}

void tyrant_player_grab_update(TyrantActor *player) {
    F5_FPTR_GET(k_tyrant_death_grab_tbl[player->routine.b.b1], TyrantStateFn)();
}

void tyrant_player_knockback_front(TyrantActor *player) {

    s32 r;

    switch (player->routine.b.b2) {
    case TYRANT_KB_FRONT_INIT:
        sndmgr_queue_sfx_3d(TYRANT_PL_SFX_KB_FRONT, &player->pos_x);
        player->anim_state.w = TYRANT_ANIM_STATE_KB_FRONT;
        player->routine.b.b2 = 1;
        player->vel_x = TYRANT_KB_FRONT_INIT_VEL_X;
        player->vel_y = 0;
        player->vel_z = 0;
        player->hit_cooldown |= S8_SIGN_BIT;
        player->sub_flags |= TYRANT_PL_SUB_FLAG_GRABBED;
    case TYRANT_KB_FRONT_FLY:
        if (player->anim_state.b.b2 == 0) {
            player->routine.b.b2 = 2;
        }
        actor_apply_local_vel_xz(player, 0);
        skelanim_step_euler_keyframe(player, F5_PTR(void, player->grab_anim_a), F5_PTR(void, player->grab_anim_b), TYRANT_SKEL_FLAG_STD);
        player->vel_x += TYRANT_KB_FRONT_FLY_ACCEL_X;
        break;
    case TYRANT_KB_FRONT_SLIDE_INIT:
        player->anim_state.w = TYRANT_ANIM_STATE_KB_SLIDE;
        player->routine.b.b2 = 3;
    case TYRANT_KB_FRONT_SLIDE:
        actor_apply_local_vel_xz(player, 0);
        r = skelanim_step_euler_keyframe(player, F5_PTR(void, player->grab_anim_a), F5_PTR(void, player->grab_anim_b), TYRANT_SKEL_FLAG_STD);
        r += skelanim_step_euler_keyframe(player, F5_PTR(void, player->grab_anim_a), F5_PTR(void, player->grab_anim_b), TYRANT_SKEL_FLAG_STD);
        player->routine.b.b2 += r;
        player->vel_x += TYRANT_KB_FRONT_SLIDE_ACCEL_X;
        if (player->vel_x > 0) {
            player->vel_x = 0;
        }
        break;
    case TYRANT_KB_FRONT_RECOVER:
        player->routine.w = RE2_RTN_MOVE_0;
        player->hit_cooldown = 0;
        player->sub_flags &= TYRANT_PL_SUB_FLAG_GRAB_CLR;
        break;
    }
}

void tyrant_player_knockback_back(TyrantActor *player) {

    s32 anim_done;
    u8 step;

    step = player->routine.b.b2;
    switch (step) {
    case TYRANT_KB_BACK_INIT:
        sndmgr_queue_sfx_3d(TYRANT_PL_SFX_KB_BACK, &player->pos_x);
        player->anim_state.w = TYRANT_ANIM_STATE_KB_BACK;
        player->routine.b.b2 = 1U;
        player->vel_x = TYRANT_KB_BACK_INIT_VEL_X;
        player->vel_y = 0;
        player->vel_z = 0;
        player->hit_cooldown |= S8_SIGN_BIT;
        player->sub_flags |= TYRANT_PL_SUB_FLAG_GRABBED;
    case TYRANT_KB_BACK_FLY:
        actor_apply_local_vel_xz(player, 0);
        player->routine.b.b2 += skelanim_step_euler_keyframe(player, F5_PTR(void, player->grab_anim_a), F5_PTR(void, player->grab_anim_b), TYRANT_SKEL_FLAG_STD);
        if (player->anim_state.b.b2 != 0) {
            player->vel_x -= TYRANT_KB_BACK_DECEL_AIR;
        } else {
            player->vel_x -= TYRANT_KB_BACK_DECEL_GND;
        }
        if (player->vel_x < 0) {
            player->vel_x = 0;
        }
        return;
    case TYRANT_KB_BACK_LAND:
    case TYRANT_KB_BACK_LAND_ALT:
        player->anim_state.w = TYRANT_ANIM_STATE_KB_ROLL;
        player->routine.b.b2 = 5U;
        player->hit_cooldown = 0U;
    case TYRANT_KB_BACK_ROLL:
        anim_done = skelanim_step_euler_keyframe(player, F5_PTR(void, player->grab_anim_a), F5_PTR(void, player->grab_anim_b), TYRANT_SKEL_FLAG_STD);
        anim_done += skelanim_step_euler_keyframe(player, F5_PTR(void, player->grab_anim_a), F5_PTR(void, player->grab_anim_b), TYRANT_SKEL_FLAG_STD);
        if (anim_done != 0) {
            player->routine.b.b2 = 6U;
            player->anim_state.w = TYRANT_ANIM_STATE_KB_GETUP;
        }
        return;
    case TYRANT_KB_BACK_GETUP:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, player->anim_data_ptr), F5_PTR(void, player->bone_data_ptr), TYRANT_SKEL_FLAG_PL_GETUP) != 0) {
            player->routine.w = RE2_RTN_MOVE_0;
            player->hit_cooldown = 0U;
            player->sub_flags &= TYRANT_PL_SUB_FLAG_GRAB_CLR;
        }
        break;
    default:
        return;
    }
}

void tyrant_event_noop(void) {

}

void tyrant_dead_noop(void) {

}
