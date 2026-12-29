/* Merged Pure-C TU: ovl22/ovl22_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_enums.h"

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
    TyrantSweepPart *parts;
    u8 pad238[0x54];
    u32 player_dist;
    u8 pad290[0x28];
    s16 prev_hand_x;
    s16 prev_hand_z;
} TyrantSweepWork;
typedef struct { u8 pad0[0x2A]; s16 x; u8 pad1[6]; s16 z; u8 pad2[0x32]; u16 rot_y; } TyrantAngleWork;
typedef struct { u8 pad[4]; u32 routine_word; u8 pad2[0x248]; s32 attacker; } TyrantStaggerPlayer;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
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
    u8 *parts;
    u8 pad238[0x18];
    void *attacker;
} TyrantKnockbackWork;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct {
    u8 pad0[0x4E];
    s16 world_x_lo;
    u8 pad50[6];
    s16 world_z_lo;
    u8 pad58[0x120];
} TyrantKnockbackPart;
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
    void (*fx_cb)(void *);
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
    Rect *avoid_rect;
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
    void (*fx_cb)(void *);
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
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x284];
        s32 scale_param;
        u8 pad288[0x78];
        void (*pl_grab_cb)(void);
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
    u32 *parts;
    u8 pad238[0x1C];
    void *target_actor;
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
    void (*render_cb)(void);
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
typedef union {
    s32 w;
    struct { s16 hi, lo; } h;
} WordHalf;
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
    s32 routine_word;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    u16 rot_y;
    u8 pad68[0x142];
    u16 type_flags;
    u8 pad1AC[4];
    void *avoid_rect;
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
    TyrantRightHandParts *parts;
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
    s32 routine_word;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x102];
    u16 hit_radius;
    u8 pad138[0xBC];
    s16 state_timer;
    u8 pad1F6[0x3E];
    TyrantLeftHandParts *parts;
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
    s32 routine_word;
    u8 pad8[0x1EC];
    s16 state_timer;
    u8 pad1F6[0x3E];
    TyrantSlamHandParts *parts;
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
    TyrantComboHandParts *parts;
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
    s32 routine_word;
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
typedef union {
    u32 w;
    struct {
        u8 b0;
        u8 b1;
        u8 b2;
        u8 b3;
    } b;
} U32Parts;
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
    u8 *parts;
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
    TyrantPlayerDeathWork *attacker;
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
extern s32 g_tyrant_bleed_saved_zone;
extern s32 k_tyrant_flame_fx_tbl;
extern TyrantSparkFxEntry k_tyrant_spark_fx_tbl[];
extern TyrantSparkFxEntry *g_tyrant_spark_fx_cursor;
extern void (*k_tyrant_main_state_tbl[])(void *, s32, s32);
extern u16 k_tyrant_init_hp_tbl[];
extern u8 k_tyrant_init_substate_tbl[];
extern void (*k_tyrant_move_think_tbl[])(void *, s32, s32);
extern s32 k_gte_identity_mtx;
extern s32 g_tyrant_flinch_bag_rem;
extern s32 g_tyrant_flinch_bag_bits;
extern s32 k_tyrant_damage_react_tbl;
extern s32 k_tyrant_death_grab_tbl;

extern s32 skin_alloc_joint_blend_bufs();
extern s32 skin_blend_joint_vertices();
extern s32 skin_submit_scaled_part_dl();
extern s32 pl_apply_damage();
extern void actor_turn_toward_yaw(void *, s16, s32);
extern void actor_trigger_anim_sfx(void *);
extern void col_resolve_actor_all(void *);
extern void col_check_actor_bg(void *, s32);
extern void blk_path_update_enemy_route(void *, void *, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 em_util_reset_anim_on_state();
extern s32 sca_check_actor_collision();
extern void em_util_move_toward_xz(void *, Vec32 *, s32);
extern void em_util_approach_s32(s32 *, s32, s32);
extern s32 actor_set_defeated_flag();
void tyrant_spawn_hit_blood(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
void tyrant_tick_bleed_fx(TyrantBleedWork *arg0);
void tyrant_spawn_flame_fx(void *arg0);
void tyrant_tick_spark_fx(void *arg0);
void tyrant_player_grab_update(void *arg0);

s32 tyrant_register_coat_mesh(s32 arg0, s32 arg1) {
    return skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_4, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_3, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_2, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_1, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_0, arg1)))));
}

void tyrant_draw_coat_mesh(s32 arg0) {
    skin_blend_joint_vertices(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_0);
    skin_blend_joint_vertices(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_1);
    skin_blend_joint_vertices(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_2);
    skin_blend_joint_vertices(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_3);
    skin_blend_joint_vertices(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_tyrant_coat_skin_joint_4);
    skin_submit_scaled_part_dl(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))));
}

s32 tyrant_check_punch_hit(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    extern s32 gte_sqrt_u32();

    s32 *p58 = &g_player_pos;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    u8 temp_v1;
    void *temp_s0;

    temp_s0 = (void *)((arg1 * 0x178) + (*(s32 *)((s8 *)(arg0) + (0x234))));
    temp_v0 = p58[0] - (*(s32 *)((s8 *)(temp_s0) + (0x4C)));
    temp_v0_2 = p58[2] - (*(s32 *)((s8 *)(temp_s0) + (0x54)));
    temp_v0_3 = gte_sqrt_u32((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2));
    (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) (*(u16 *)((s8 *)(temp_s0) + (0x4E)));
    (*(u16 *)((s8 *)(arg0) + (0x2BA))) = (u16) (*(u16 *)((s8 *)(temp_s0) + (0x56)));
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x1E9)));
    if (temp_v1 >= (u32) (arg2 & 0xFFFF)) {
        if (((u32) (arg3 & 0xFFFF) >= temp_v1) && ((*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0)) {
            if (arg4 >= (u32) temp_v0_3) {
                (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 1;
                return 1;
            }
            goto hit_miss;
        }
        return 0;
    }
hit_miss:
    return 0;
}

s32 tyrant_check_sweep_hit(TyrantSweepWork *arg0, s32 arg1, u16 arg2, u16 arg3, s32 arg4, s32 arg5) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern s32 gte_sqrt_u32(s32);
    extern TyrantSweepWork g_player_actor;

    TyrantSweepPart *part = (TyrantSweepPart *)((u32)(arg1 * 0x178) + (u32)(arg0->parts));
    TyrantSweepWork *pl = &g_player_actor;
    s16 ox = arg0->prev_hand_x;
    s16 oz = arg0->prev_hand_z;
    s32 dx1, dz1, dx2, dz2;
    u32 d, d1;
    s32 a1, a2, tmp;
    s32 ang;

    arg0->prev_hand_x = part->world_x;
    arg0->prev_hand_z = part->world_z;
    if (arg0->anim_frame >= arg2 && arg0->anim_frame <= arg3) {
        dx1 = arg0->pos_x - part->world_x;
        dz1 = arg0->pos_z - part->world_z;
        d1 = gte_sqrt_u32(dx1 * dx1 + dz1 * dz1);
        dx2 = arg0->pos_x - ox;
        dz2 = arg0->pos_z - oz;
        { s32 d2 = gte_sqrt_u32(dx2 * dx2 + dz2 * dz2); s32 a5 = arg5 + 0x1F4; d = (u32)(d1 + (d2 + a5)) >> 1; }
        if (arg0->state_timer == 0 && arg0->player_dist < d) {
            a1 = actor_atan2_xz(arg0->pos_x, arg0->pos_z, ox, oz);
            a2 = actor_atan2_xz(arg0->pos_x, arg0->pos_z, part->world_x, part->world_z);
            if (a2 < a1) {
                tmp = a1;
                a1 = a2;
                a2 = tmp;
            }
            a2 = (a2 - a1) & 0xFFF;
            if (a2 >= 0x800) {
                a1 = (a2 + a1) - 0x1000;
                a2 = 0x1000 - a2;
            }
            a1 -= arg4;
            a2 += arg4 * 2;
            ang = (actor_atan2_xz(arg0->pos_x, arg0->pos_z, pl->pos_x, pl->pos_z) - a1) & 0xFFF;
            if (ang > 0 && ang < a2) {
                arg0->state_timer = 1;
                return 1;
            }
        }
    }
    return 0;
}

void tyrant_damage_player(void *arg0) {
    if (pl_apply_damage(arg0, 0) & 2) {
        g_player_state_word = 0x03000000;
    }
}

u32 tyrant_roll_flinch_bag(s32 arg0, u32 *arg1, u32 *arg2) {
    extern s32 actor_rand_u8(void);

    u32 temp_s0;
    u32 temp_v0;
    u32 temp_v1;
    u32 temp_v1_2;

    temp_v1_2 = *arg1;
    if ((temp_v1_2 >= 0x21U) || (temp_v0 = temp_v1_2 - 1, *arg1 = temp_v0, (temp_v0 == 0))) {
        temp_s0 = arg0 & 0xFF;
        *arg1 = temp_s0;
        *arg2 = 0x80000000U >> ((u32) (actor_rand_u8() & 0xFF) % temp_s0);
    }
    temp_v1 = *arg2;
    *arg2 = temp_v1 * 2;
    return temp_v1 >> 0x1F;
}

s32 tyrant_angle_to_player(TyrantAngleWork *arg0) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern TyrantAngleWork g_player_actor;

    s16 d;
    s16 r;

    d = (actor_atan2_xz(arg0->x, arg0->z, g_player_actor.x, g_player_actor.z) - arg0->rot_y) & 0xFFF;
    r = d;
    if (d > 0x800) {
        r = d | 0xF000;
    }
    {
        s32 t;
        do {
            t = (s16)r;
        } while (0);
        return (s16)t;
    }
}

void tyrant_stagger_player(s32 arg0) {
    extern s32 actor_same_facing_hemi();

    extern TyrantStaggerPlayer g_player_actor;

    s32 temp_v0;
    TyrantStaggerPlayer *p = &g_player_actor;
    p->routine_word = 0x02000000;
    temp_v0 = actor_same_facing_hemi(p, arg0);
    p->attacker = arg0;
    (*(u8 *)((s8 *)(p) + (5))) += temp_v0;
}

void tyrant_knockback_player(TyrantKnockbackWork *arg0, SVec *arg1, s32 arg2) {
    extern s16 actor_atan2_xz(s32, s32, s32, s32);
    extern TyrantKnockbackWork g_player_actor;

    TyrantKnockbackWork *pl = &g_player_actor;
    s32 x = arg1->x;
    s32 z = arg1->z;
    TyrantKnockbackPart *part;

    pl->routine_word = 0x05000000;
    part = (TyrantKnockbackPart *)(arg0->parts + arg2 * 0x178);
    if (((actor_atan2_xz(x, z, pl->prev_pos_x, pl->prev_pos_z) - pl->rot_y + 0x400) & 0xFFF) < 0x800) {
        actor_turn_toward_yaw(pl, arg0->rot_y, 0x200);
        arg1->x = pl->pos_x_lo + (part->world_x_lo - arg1->x);
        arg1->z = pl->pos_z_lo + (part->world_z_lo - arg1->z);
        *((u8 *)pl + 5) += 1;
    } else {
        actor_turn_toward_yaw(pl, arg0->rot_y - 0x800, 0x200);
        arg1->x = pl->pos_x_lo - (part->world_x_lo - arg1->x);
        arg1->z = pl->pos_z_lo - (part->world_z_lo - arg1->z);
    }
    pl->attacker = arg0;
    pl->grab_anim_a = arg0->grab_anim_a;
    pl->grab_anim_b = arg0->grab_anim_b;
}

void tyrant_spawn_weapon_hit_fx(void *arg0) {
    s32 v0;

    v0 = *(u8 *)((s8 *)arg0 + 0x2C5);
    *(s8 *)((s8 *)arg0 + 0x2C4) = 0;
    switch (v0) {
    case WPN_KNIFE:
        break;
    case WPN_HANDGUN_LEON:
    case WPN_HANDGUN_CLAIRE:
    case WPN_HANDGUN_CUSTOM:
        tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x1000, 3);
        break;
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
        tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x1600, 3);
        break;
    case WPN_SHOTGUN:
        tyrant_spawn_hit_blood(arg0, 4, 0, 6, 0x1500, 3);
        tyrant_spawn_hit_blood(arg0, 2, 0, 6, 0x1400, 2);
        break;
    case WPN_SHOTGUN_CUSTOM:
        tyrant_spawn_hit_blood(arg0, 4, 0, 6, 0x1500, 3);
        tyrant_spawn_hit_blood(arg0, 4, 0, 6, 0x1400, 2);
        break;
    case WPN_GRENADE_EXPL:
        tyrant_spawn_hit_blood(arg0, 5, 5, 4, 0x1000, 3);
        break;
    case WPN_GRENADE_FLAME:
        tyrant_spawn_flame_fx(arg0);
        break;
    case WPN_GRENADE_ACID:
        tyrant_spawn_hit_blood(arg0, 5, 4, 9, 0x1500, 3);
        break;
    case WPN_BOWGUN:
        break;
    case WPN_COLT_SAA:
        tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x1000, 3);
        break;
    case WPN_SPARK_SHOT:
        tyrant_tick_spark_fx(arg0);
        break;
    case WPN_FLAMETHROWER:
        tyrant_spawn_hit_blood(arg0, 5, 5, 4, 0x1600, 3);
        break;
    case WPN_SMG:
    case WPN_GATLING_GUN:
        tyrant_tick_bleed_fx(arg0);
        break;
    case WPN_ROCKET_LAUNCHER:
    case WPN_BERETTA:
        break;
    }
}

void tyrant_spawn_hit_blood(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern s32 actor_rand_u8(void);
    extern s32 actor_same_facing_hemi();
    extern s32 esp_spawn_basic();

    extern s32 g_player_actor;

    s32 pad[2];
    u8 *s5;
    s32 s2;
    u32 s1;
    TyrantHitBloodEntry *a3;

    s2 = 0;
    s5 = *(u8 **)((s8 *)arg0 + 0x234);
    s1 = 0x24;
    if (arg5 & 2) {
        if (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF) {
            s2 = 0x12;
        }
        s1 = 0x12;
    }
    if (arg5 & 1) {
        s1 = 6;
        s2 += ((*(u8 *)((s8 *)arg0 + 0x26E) % 3) & 0xFF) * 6;
    }
    while (arg1-- != 0) {
        a3 = &k_tyrant_hit_blood_tbl[s2 + ((u32)(actor_rand_u8() & 0xFF) % s1)];
        esp_spawn_basic(
            (arg2 << 0x18) | (arg3 << 0x10) | arg4,
            (s16)(*(u16 *)((s8 *)arg0 + 0x66) + a3->yaw_ofs),
            s5 + a3->part_idx * 0x178 + 0x38,
            a3);
    }
}

void tyrant_tick_bleed_fx(TyrantBleedWork *arg0) {
    extern TyrantBleedGameState g_game_state;

    switch (arg0->fx_step) {
    case TYRANT_BLEED_START:
        g_tyrant_bleed_hit_zone_word = arg0->hit_zone;
        tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x1000, 3);
        arg0->fx_cb = (void (*)(void *))tyrant_tick_bleed_fx;
        arg0->fx_step++;
        return;
    case TYRANT_BLEED_TICK_1:
    case TYRANT_BLEED_TICK_2:
    case TYRANT_BLEED_END:
        g_tyrant_bleed_saved_zone = arg0->hit_zone;
        arg0->hit_zone = g_tyrant_bleed_hit_zone;
        if (g_game_state.status_flags & 0x40) {
            tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x1000, 3);
        }
        arg0->hit_zone = ((u8 *)&g_tyrant_bleed_saved_zone)[3];
        if (arg0->fx_step == 10) {
            arg0->fx_cb = NULL;
        }
    default:
        arg0->fx_step++;
        return;
    }
}

void tyrant_spawn_esp_list(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s8 *arg5) {
    extern s32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();

    s32 temp_s6;

    temp_s6 = *(s32 *)((s8 *)arg0 + 0x234);
    while (arg1-- != 0) {
        s32 temp_s0 = temp_s6 + (*(s32 *)(arg5 + 8) * 0x178) + 0x38;
        s32 v = (arg2 << 0x18) | (arg3 << 0x10) | (arg4 + ((actor_rand_u8() & 0xFF) * 2));
        esp_spawn_basic(v, (s16)(*(u16 *)((s8 *)arg0 + 0x66) + *(u16 *)(arg5 + 6)), temp_s0, arg5);
        arg5 += 0xC;
    }
}

void tyrant_spawn_flame_fx(void *arg0) {
    extern s32 esp_spawn_basic();

    s32 temp_a0;
    s32 *temp_a3;
    s32 *var_s1;
    s32 temp_s4;
    s32 temp_v0;
    u32 var_s2;
    s32 mask;
    void *var_s0;

    var_s1 = &k_tyrant_flame_fx_tbl;
    var_s2 = 0;
    mask = 0x05040000;
    var_s0 = (s32 *)((unsigned char *)&k_tyrant_flame_fx_tbl + 6);
    temp_s4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    do {
        temp_v0 = (*(s32 *)((s8 *)(var_s0) + (2)));
        temp_a0 = (*(s16 *)(var_s0));
        var_s0 += 0xC;
        temp_a3 = var_s1;
        var_s1 += 3;
        var_s2 += 1;
        esp_spawn_basic(temp_a0 | mask, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s4 + (temp_v0 * 0x178) + 0x38, temp_a3);
    } while (var_s2 < 7U);
}

void tyrant_tick_spark_fx(void *arg0) {
    extern s32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();

    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0) {
        g_tyrant_spark_fx_cursor = k_tyrant_spark_fx_tbl;
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = tyrant_tick_spark_fx;
        (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
        return;
    }
    do {
        if (!(g_tyrant_spark_fx_cursor->flags & 2)) {
            temp_s0 = temp_s3 + (g_tyrant_spark_fx_cursor->part_idx * 0x178) + 0x38;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x1000) | 0x06000000, 0, temp_s0, g_tyrant_spark_fx_cursor);
        }
    } while ((g_tyrant_spark_fx_cursor++)->flags & 1);
    if ((*(u8 *)((s8 *)(arg0) + (0x2C4))) == 0x18) {
        (*(void (**)(void *))((s8 *)(arg0) + (0x2BC))) = NULL;
    }
    (*(u8 *)((s8 *)(arg0) + (0x2C4))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2C4))) + 1);
}

void tyrant_turn_away_from(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 actor_atan2_xz();

    s16 var_s1;
    s32 temp_a0_2;
    u16 temp_a0;
    u16 temp_a1;
    u16 var_v1;
    s32 s;

    var_s1 = arg3;
    temp_a0 = (actor_atan2_xz((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), (s16)arg1, (s16)arg2) + 0x800) & 0xFFF;
    s = (s16)arg3;
    var_v1 = temp_a0;
    if (s & 0x8000) {
        var_s1 = -s;
        var_v1 = (temp_a0 + 0x800) & 0xFFF;
    }
    temp_a1 = (*(u16 *)((s8 *)(arg0) + (0x66)));
    temp_a0_2 = (u16)(var_s1 + (var_v1 - temp_a1)) & 0xFFF;
    if (temp_a0_2 < (var_s1 * 2)) {
        (*(u16 *)((s8 *)(arg0) + (0x66))) = var_v1;
    } else {
        u16 v = temp_a1 - var_s1;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = v;
        if ((u32) temp_a0_2 <= 0x800U) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = v + (var_s1 << 1);
        }
    }
}

s32 tyrant_get_avoid_turn_dir(TyrantAvoidWork *arg0) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);

    Rect *r = arg0->avoid_rect;
    s32 d;
    s32 d2;

    if (r == NULL) {
        return 1;
    }
    d = (actor_atan2_xz(arg0->pos_x_lo, arg0->pos_z_lo, (s16)(r->x + (r->w >> 1)), (s16)(r->z + (r->d >> 1))) - arg0->rot_y) & 0xFFF;
    { s16 s = (d >= 0x801) ? (d | 0xF000) : d;
    if (s > 0) return -1;
    return 1; }
}

void tyrant_update(TyrantUpdateWork *arg0) {
    extern s32 gte_sqrt_u32(s32);
    extern TyrantUpdateGameState g_game_state;

    s32 dx;
    s32 dz;

    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (!(g_game_state.scenario_flags & 0x20000000)) {
        if (arg0->hit_cooldown & 0x7F) {
            arg0->hit_cooldown--;
        }
        k_tyrant_main_state_tbl[arg0->routine_0](arg0, arg0->anim_data_ptr, arg0->bone_data_ptr);
        if (arg0->punch_cooldown != 0) {
            arg0->punch_cooldown--;
        }
        if (arg0->charge_cooldown != 0) {
            arg0->charge_cooldown--;
        }
        if (arg0->grab_cooldown != 0) {
            arg0->grab_cooldown--;
        }
        if (arg0->heavy_cooldown != 0) {
            arg0->heavy_cooldown--;
        }
        if (arg0->fx_cb != NULL) {
            arg0->fx_cb(arg0);
        }
        if (!(arg0->ai_flags & 0x80)) {
            actor_trigger_anim_sfx(arg0);
        }
        col_resolve_actor_all(arg0);
        col_check_actor_bg(arg0, 0x400);
        dx = arg0->pos_x - arg0->prev_pos_x;
        dz = arg0->pos_z - arg0->prev_pos_z;
        arg0->move_delta = gte_sqrt_u32(dx * dx + dz * dz);
    }
}

void tyrant_render_cb(s32 arg0) {
    tyrant_draw_coat_mesh(arg0);
}

void tyrant_init(TyrantInitWork *arg0, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(TyrantInitWork *, s32, s32, s32);
    extern TyrantInitGameState g_game_state;
    extern s32 g_player_actor;

    s32 room;
    TyrantPartBounds *p2;
    u32 *parts;

    parts = arg0->parts;
    if ((arg0->type_flags & 0xF) != 7) {
        s32 tmp;
        tmp = arg0->alt_anim_data_ptr;
        arg0->alt_anim_data_ptr = arg0->anim_data_ptr;
        arg0->anim_data_ptr = tmp;
        arg1 = tmp;
        tmp = arg0->alt_bone_data_ptr;
        arg0->alt_bone_data_ptr = arg0->bone_data_ptr;
        arg0->bone_data_ptr = tmp;
        arg2 = tmp;
    }

    g_game_state.s18000.pl_grab_cb = tyrant_player_grab_update;
    arg0->state.word = 0x01010000;
    arg0->ai_flags = 0;
    arg0->anim_state = 0xFF000000;
    if (arg0->type_flags & 0x4000) {
        arg0->state.bytes.sub_routine = k_tyrant_init_substate_tbl[arg0->type_flags & 0xF];
    }

    switch ((arg0->type_flags & 0x300) >> 8) {
    case TYRANT_TIER_BASE:
        arg0->hp = 0x4F1A;
        break;
    case TYRANT_TIER_ENCOUNTER_1:
        arg0->ai_flags |= 6;
        if (g_game_state.s18000.game_flags & 0x20) {
            arg0->hp = k_tyrant_init_hp_tbl[10] + 0x4E20;
        } else {
            arg0->hp = k_tyrant_init_hp_tbl[0] + 0x4E20;
        }
        break;
    case TYRANT_TIER_ENCOUNTER_2:
        arg0->ai_flags |= 0x4B;
        if (g_game_state.s18000.game_flags & 0x20) {
            arg0->hp = k_tyrant_init_hp_tbl[11] + 0x4E20;
        } else {
            arg0->hp = k_tyrant_init_hp_tbl[1] + 0x4E20;
        }
        break;
    case TYRANT_TIER_ENCOUNTER_3:
        arg0->ai_flags |= 0x1A;
        if (g_game_state.s18000.game_flags & 0x20) {
            arg0->hp = k_tyrant_init_hp_tbl[12] + 0x4E20;
        } else {
            arg0->hp = k_tyrant_init_hp_tbl[2] + 0x4E20;
        }
        break;
    }

    room = ((g_game_state.s20000.stage_no + 1) << 8) + g_game_state.s20000.room_no;
    if (room == 0x117) {
        if (g_game_state.s18000.game_flags & 0x20) {
            arg0->hp = k_tyrant_init_hp_tbl[13] + 0x4E20;
        } else {
            arg0->hp = k_tyrant_init_hp_tbl[3] + 0x4E20;
        }
        arg0->type_flags = (arg0->type_flags & 0xFCFF) | 0x100;
    }
    if (room == 0x10D) {
        if (g_game_state.s18000.game_flags & 0x20) {
            arg0->hp = k_tyrant_init_hp_tbl[14] + 0x4E20;
        } else {
            arg0->hp = k_tyrant_init_hp_tbl[4] + 0x4E20;
        }
        arg0->type_flags = (arg0->type_flags & 0xFCFF) | 0x100;
    }
    if (room == 0x507) {
        if (g_game_state.s18000.game_flags & 0x20) {
            arg0->hp = k_tyrant_init_hp_tbl[15] + 0x4E20;
        } else {
            arg0->hp = k_tyrant_init_hp_tbl[5] + 0x4E20;
        }
        arg0->type_flags = (arg0->type_flags & 0xFCFF) | 0x100;
    }
    if (room == 0x109) {
        if (g_game_state.s18000.game_flags & 0x20) {
            arg0->hp = k_tyrant_init_hp_tbl[16] + 0x4E20;
        } else {
            arg0->hp = k_tyrant_init_hp_tbl[6] + 0x4E20;
        }
        arg0->type_flags = (arg0->type_flags & 0xFCFF) | 0x100;
    }
    if (room == 0x20D) {
        if (g_game_state.s18000.game_flags & 0x20) {
            arg0->hp = k_tyrant_init_hp_tbl[17] + 0x4E20;
        } else {
            arg0->hp = k_tyrant_init_hp_tbl[7] + 0x4E20;
        }
        arg0->type_flags = (arg0->type_flags & 0xFCFF) | 0x100;
    }
    if (room == 0x20C) {
        if (g_game_state.s18000.game_flags & 0x20) {
            arg0->hp = k_tyrant_init_hp_tbl[18] + 0x4E20;
        } else {
            arg0->hp = k_tyrant_init_hp_tbl[8] + 0x4E20;
        }
        arg0->type_flags = (arg0->type_flags & 0xFCFF) | 0x200;
    }
    if (room == 0x602) {
        if (g_game_state.s18000.game_flags & 0x20) {
            arg0->hp = k_tyrant_init_hp_tbl[19] + 0x4E20;
        } else {
            arg0->hp = k_tyrant_init_hp_tbl[9] + 0x4E20;
        }
        arg0->type_flags = (arg0->type_flags & 0xFCFF) | 0x200;
    }

    arg0->be_flg = 1;
    arg0->ai_var_2 = 0;
    arg0->ai_var_1 = 0;
    arg0->ai_var_0 = 0;
    arg0->prev_hand_z = 0;
    arg0->prev_hand_x = 0;
    arg0->fx_step = 0;
    arg0->fx_cb = 0;
    arg0->punch_cooldown = 0;
    arg0->charge_cooldown = 0;
    arg0->grab_cooldown = 0;
    arg0->heavy_cooldown = 0;
    g_game_state.s18000.pl_grab_anim_a = arg0->grab_anim_a;
    g_game_state.s18000.pl_grab_anim_b = arg0->grab_anim_b;
    arg0->floor_id = 9;
    arg0->target_actor = &g_player_actor;
    arg0->sub_flags = 0;
    p2 = (TyrantPartBounds *)((u8 *)arg0->parts + 0x34E * 4);
    p2->half_x = 0x14;
    p2->half_z = 0x14;
    p2->height = 0x230;
    p2->depth = 0x138;
    p2->off_x = 0;
    p2->off_z = 0;
    arg0->anim_state = 0x01000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    *parts |= 0x4000;
    arg0->render_cb = tyrant_render_cb;
    g_game_state.s18000.scale_param = tyrant_register_coat_mesh(arg0, g_game_state.s18000.scale_param);
        arg0->col_ofs_x = 0x2BC;
    arg0->col_rad_y = -0x6A4;
    arg0->col_ceil = 0x6A4;
        arg0->scale_param = 1;
    arg0->sight_range = 0x320;
    {
        u32 tmp = arg0->be_flg;
        arg0->col_rad_z = 0x2BC;
        arg0->col_ofs_y = 0x2BC;
        arg0->col_floor = 0x2BC;
        arg0->col_ofs_z = 0;
        arg0->col_rad_x = 0;
        arg0->be_flg = tmp | 0x1C000000;
    }
    shadow_alloc_slot(arg0->shadow_work, 0, 0x02EE0226, 0, &arg0->pos_x);
}

void tyrant_move(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_tyrant_move_exec_tbl[])(void *, s32, s32);

    k_tyrant_move_think_tbl[*(u8 *)((s8 *)(arg0) + 5)](arg0, arg1, arg2);
    k_tyrant_move_exec_tbl[*(u8 *)((s8 *)(arg0) + 5)](arg0, arg1, arg2);
    em_util_reset_anim_on_state(arg0, (*(s32 *)((s8 *)(arg0) + (0x2B4))));
    (*(s32 *)((s8 *)(arg0) + (0x2B4))) = (s32) (*(s32 *)((s8 *)(arg0) + (4)));
}

static inline s32 iabs(s32 x) {
    return x < 0 ? -x : x;
}

void tyrant_select_attack(TyrantSelectActor *arg0) {
    extern s32 actor_atan2_xz();
    extern s32 actor_turn_toward_xz();
    extern u32 actor_rand_u8(void);
    extern s32 camutil_rotate_vec_y();
    extern TyrantSelectGameState g_game_state;

    SVECTOR sp10;
    VECTOR sp18;
    s16 dir;
    s16 ang;

    if (g_game_state.pl_routine_0 == 5) {
        if (g_game_state.pl_routine_1 == 1) {
            return;
        }
    }
    if (g_game_state.pl_hp < 0) {
        return;
    }
    dir = actor_atan2_xz(arg0->pos_x_lo, arg0->pos_z_lo, g_game_state.pl_pos_x.h.lo, g_game_state.pl_pos_z.h.lo);
    ang = tyrant_angle_to_player(arg0);
    if (iabs(ang) < 0x2AA && arg0->player_dist < 0x7D0U && g_game_state.pl_hp < 0x47) {
        sp10.vz = 0;
        sp10.vx = g_game_state.pl_hit_radius + 0x12C;
        camutil_rotate_vec_y(dir, &sp10, &sp10);
        sp18.vx = sp10.vx + g_game_state.pl_pos_x.w;
        sp18.vz = sp10.vz + g_game_state.pl_pos_z.w;
        if (sca_check_actor_collision(&sp18, 0, 1 << g_game_state.pl_floor_idx, 0x8000) != 0) {
            arg0->state_word = 0x01060000;
            return;
        }
    }
    if (g_game_state.pl_hp < 0x33 && arg0->heavy_cooldown == 0 && iabs(ang) < 0x2AA && arg0->player_dist < 0x898U) {
        arg0->state_word = 0x01030000;
        return;
    }
    if (arg0->punch_cooldown != 0 && arg0->grab_cooldown == 0 && iabs(ang) < 0x2AA && arg0->player_dist < 0x898U) {
        arg0->state_word = 0x01060000;
        return;
    }
    if (g_game_state.pl_hp >= 0x29) {
        if (arg0->punch_cooldown == 0 && arg0->player_dist < 0x898U) {
            s32 ok = 0;
            if (iabs(ang) < 0x320) {
                if (iabs(ang) >= 0x24 || arg0->player_dist < 0x640U) {
                    ok = 1;
                }
            }
            if (ok) {
                if ((arg0->ai_flags & 0x40) && (actor_rand_u8() & 2)) {
                    arg0->ai_flags &= 0xFFDF;
                } else {
                    arg0->ai_flags |= 0x20;
                }
                arg0->state_word = (ang > 0) ? 0x01040000 : 0x01050000;
                return;
            }
            actor_turn_toward_xz(arg0, arg0->nav_target_x, arg0->nav_target_z, 0x20);
        }
    } else if (arg0->punch_cooldown == 0 && arg0->player_dist < 0x7D0U) {
        if (iabs(ang) < 0x1F4) {
            s32 *state_ptr = &arg0->state_word;
            arg0->ai_flags |= 0x20;
            *state_ptr = (ang > 0) ? 0x01040000 : 0x01050000;
            return;
        }
        actor_turn_toward_xz(arg0, arg0->nav_target_x, arg0->nav_target_z, 0x20);
    }
    if (arg0->charge_cooldown == 0 &&
        (arg0->type_flags & 0x300) != 0x100 &&
        ((TyrantSelectSub *)arg0)->sub_routine != 2 &&
        g_game_state.pl_hp >= 0x51 &&
        (actor_rand_u8() & 0x1F) == 8 &&
        (arg0->player_dist > 0xC80U && arg0->player_dist < 0xE74U) &&
        iabs(ang) < 0xC8) {
        arg0->state_word = 0x01080000;
    }
}

void tyrant_idle_think(void) {

}

void tyrant_idle_exec(void) {

}

void tyrant_walk_think(void) {

}

void tyrant_walk_exec(TyrantWalkWork *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 actor_calc_turn_step_yaw(void *, s32, s32);
    extern void em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern u16 sca_get_box_edge_dir(void *, void *);

    s32 ok;

    tyrant_select_attack(arg0);
    if ((arg0->type_flags & 0x300) == 0x100) {
        ok = arg0->player_dist < 0x1965U;
    } else {
        ok = arg0->player_dist < 0x157DU;
    }
    if (!ok) {
        arg0->routine_word = 0x01020000;
        return;
    }
    tyrant_angle_to_player(arg0);
    switch (*((u8 *)arg0 + 6)) {
    case TYRANT_WALK_INIT:
        arg0->state_timer = 0;
        arg0->walk_timer = 0;
        arg0->anim_frame = 0;
        (*((u8 *)arg0 + 6))++;
    case TYRANT_WALK_LOOP:
        em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
        if (arg0->avoid_rect != NULL) {
            u16 dir = sca_get_box_edge_dir(&arg0->pos_x, arg0->avoid_rect);
            if (actor_calc_turn_step_yaw(arg0, (s16)((dir * 0x400) + 0x800), 0x50) == 0) {
                arg0->state_timer++;
            } else if (arg0->state_timer < 0x10) {
                arg0->state_timer = 0;
            }
        }
        actor_turn_toward_xz(arg0, arg0->nav_target_x, arg0->nav_target_z, 0x30);
        if (arg0->avoid_rect != NULL && arg0->state_timer >= 0x3D) {
            arg0->rot_y += tyrant_get_avoid_turn_dir(arg0) << 5;
            if (arg0->state_timer >= 0x5D) {
                arg0->state_timer = 0;
            }
        }
        break;
    }
}

void tyrant_approach_think(void) {

}

void tyrant_approach_exec(void *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_yaw();
    extern s32 em_util_step_anim_move_xz();
    extern s32 sca_get_box_edge_dir();
    extern TyrantApproachGameState g_game_state;

    s32 a1;

    tyrant_select_attack(arg0);
    if (g_game_state.pl_hp >= 0 && *(u32 *)((s8 *)arg0 + 0x28C) < 0xED8U) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        return;
    }
    tyrant_angle_to_player(arg0);
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case TYRANT_APPROACH_INIT:
        *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
        *(s16 *)((s8 *)arg0 + 0x1F6) = 0;
        *(u8 *)((s8 *)arg0 + 6) += 1;
    case TYRANT_APPROACH_LOOP:
        em_util_step_anim_move_xz(arg0, 8, 0xF, 0);
        a1 = *(s32 *)((s8 *)arg0 + 0x1B0);
        if (a1 != 0) {
            u16 dir = sca_get_box_edge_dir((s8 *)arg0 + 0x28, a1);
            if (actor_calc_turn_step_yaw(arg0, (s16)((dir * 0x400) + 0x800), 0x50) == 0) {
                *(s16 *)((s8 *)arg0 + 0x1F4) += 1;
            } else if (*(s16 *)((s8 *)arg0 + 0x1F4) < 0x10) {
                *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
            }
        }
        actor_turn_toward_xz(arg0, *(s16 *)((s8 *)arg0 + 0x260), *(s16 *)((s8 *)arg0 + 0x262), 0x20);
        if (*(s16 *)((s8 *)arg0 + 0x1F4) >= 0x3D) {
            *(u16 *)((s8 *)arg0 + 0x66) += tyrant_get_avoid_turn_dir(arg0) << 5;
            if (*(s16 *)((s8 *)arg0 + 0x1F4) >= 0x31) {
                *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
            }
        }
        break;
    }
}

void tyrant_heavy_smash_think(void) {

}

void tyrant_heavy_smash_exec(TyrantSmashWork *arg0) {
    extern void actor_turn_toward_xz(TyrantSmashWork *, s32, s32, s32);
    extern void em_util_step_anim_primary(TyrantSmashWork *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(TyrantSmashWork *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, TyrantSmashWork *);
    extern TyrantSmashGameState g_game_state;
    extern TyrantPlayerState g_player_actor;

    TyrantRightHandParts *parts = arg0->parts;
    TyrantPlayerState *pl = &g_player_actor;
    SVECTOR sv1;
    SVECTOR sv2;
    s16 ang;

    switch (arg0->state.bytes.step) {
    case TYRANT_SMASH_INIT:
        arg0->state.bytes.step = 1;
        arg0->state_timer = 0;
    case TYRANT_SMASH_SWING:
        ang = tyrant_angle_to_player(arg0);
        if ((u32)(arg0->anim_frame - 1) < 0x33U) {
            s32 a = ang;
            if (a < 0) {
                a = -a;
            }
            if (a >= 0x353 || arg0->player_dist > 0x1068U) {
                arg0->state.bytes.step = 3;
                arg0->heavy_cooldown = 0x1E;
                arg0->state.word = 0x01010000;
                return;
            }
        }
        arg0->state.bytes.step += em_util_step_anim_move_xz(arg0, 2, 0xF, 0);
        actor_turn_toward_xz(arg0, g_game_state.pl_pos_x, g_game_state.pl_pos_z, 4);
        sv1.vx = arg0->prev_hand_x;
        sv1.vz = arg0->prev_hand_z;
        if (tyrant_check_punch_hit(arg0, 0xC, 0x38, 0x3B, 0x352) != 0) {
            sndmgr_queue_actor_sfx(2, arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xFF, 0);
            pad_rumble_add_ramp(4, 0xFF, 0x28, 8);
            tyrant_knockback_player(arg0, &sv1, 0xC);
            sv2.vx = parts->rhand_x;
            sv2.vy = parts->rhand_y;
            sv2.vz = parts->rhand_z;
            if (sv2.vy < arg0->ground_y - 3000) {
                sv2.vy = arg0->ground_y - 3000;
            }
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv2);
            tyrant_damage_player(0x32);
            if (g_game_state.pl_hp < 0) {
                g_game_state.pl_hp = -1;
                pl->routine = 0x05020000;
                g_game_state.game_flags |= 0x04000100;
                arg0->state.word = 0x01100000;
            }
        }
        break;
    case TYRANT_SMASH_ABORT:
        actor_turn_toward_xz(arg0, g_game_state.pl_pos_x, g_game_state.pl_pos_z, 4);
        arg0->anim_frame = 0;
        em_util_step_anim_primary(arg0, 2, 0xF, 0);
        if (--arg0->state_timer == 0) {
            arg0->state.word = 0x01010000;
        }
        break;
    case TYRANT_SMASH_FINISH:
        arg0->state.word = 0x01010000;
        break;
    }
}

void tyrant_right_hook_think(void) {

}

void tyrant_right_hook_exec(void *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 em_util_step_anim_move_xz();
    extern s32 esp_spawn_basic();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pad_rumble_add_ramp();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 g_player_actor;

    TyrantRightHookVec sp18;
    TyrantRightHookVec sp20;
    void *s1;
    TyrantTargetPlayer *s2;

    s2 = (TyrantTargetPlayer *)&g_player_actor;
    s1 = *(void **)((s8 *)arg0 + 0x234);
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case TYRANT_HOOK_INIT:
        *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
        *(u8 *)((s8 *)arg0 + 6) += 1;
    case TYRANT_HOOK_SWING:
        if (em_util_step_anim_move_xz(arg0, 6, 3, 0) != 0) {
            *(s8 *)((s8 *)arg0 + 0x2C6) = 0x23;
            *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        }
        actor_turn_toward_xz(arg0, s2->pos_x, s2->pos_z, 8);
        sp18.vx = *(s16 *)((s8 *)arg0 + 0x2B8);
        sp18.vz = *(s16 *)((s8 *)arg0 + 0x2BA);
        if (tyrant_check_sweep_hit(arg0, 0xC, 5, 0xE, 0x258, s2->hit_radius * 2) != 0) {
            sndmgr_queue_actor_sfx(2, arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, 0xDC, 0);
            pad_rumble_add_ramp(4, 0xDC, 0x28, 5);
            tyrant_knockback_player(arg0, &sp18, 0xC);
            sp20.vx = *(s16 *)((s8 *)s1 + 0x11EE);
            sp20.vy = *(s16 *)((s8 *)s1 + 0x11F2);
            sp20.vz = *(s16 *)((s8 *)s1 + 0x11F6);
            if (sp20.vy < *(s16 *)((s8 *)arg0 + 0x25E) - 0xBB8) {
                sp20.vy = *(s16 *)((s8 *)arg0 + 0x25E) - 0xBB8;
            }
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sp20);
            tyrant_damage_player(0x14);
        }
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0x64;
        break;
    }
}

void tyrant_left_hook_think(void) {

}

void tyrant_left_hook_exec(TyrantLeftHookWork *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, TyrantLeftHookVec *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern TyrantLeftHookWork g_player_actor;

    TyrantLeftHookVec sv1;
    TyrantLeftHookVec sv2;
    TyrantLeftHandParts *s1 = arg0->parts;
    TyrantLeftHookWork *p = &g_player_actor;

    switch (*((u8 *)arg0 + 6)) {
    case TYRANT_HOOK_INIT:
        arg0->state_timer = 0;
        (*((u8 *)arg0 + 6))++;
    case TYRANT_HOOK_SWING:
        if (em_util_step_anim_move_xz(arg0, 7, 3, 0) != 0) {
            arg0->punch_cooldown = 35;
            arg0->routine_word = 0x01010000;
        }
        actor_turn_toward_xz(arg0, p->pos_x, p->pos_z, 8);
        sv1.vx = arg0->prev_hand_x;
        sv1.vz = arg0->prev_hand_z;
        if (tyrant_check_sweep_hit(arg0, 15, 5, 14, 600, p->hit_radius * 2) != 0) {
            sndmgr_queue_actor_sfx(2, arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, 220, 0);
            pad_rumble_add_ramp(4, 220, 40, 5);
            tyrant_knockback_player(arg0, &sv1, 15);
            sv2.vx = s1->lhand_x;
            sv2.vy = s1->lhand_y;
            sv2.vz = s1->lhand_z;
            if (sv2.vy < arg0->ground_y - 3000) {
                sv2.vy = arg0->ground_y - 3000;
            }
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv2);
            tyrant_damage_player(20);
        }
        break;
    }
}

void tyrant_corner_slam_think(void) {

}

void tyrant_corner_slam_exec(TyrantCornerSlamWork *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 actor_same_facing_hemi(void *, void *);
    extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, TyrantCornerSlamVec *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern TyrantSlamGameState g_game_state;
    extern TyrantCornerSlamWork g_player_actor;

    TyrantCornerSlamVec sv;
    TyrantSlamHandParts *s2 = arg0->parts;

    switch (*((u8 *)arg0 + 6)) {
    case TYRANT_SLAM_INIT:
        arg0->state_timer = 0;
        (*((u8 *)arg0 + 6))++;
        arg0->be_flg |= 4;
    case TYRANT_SLAM_STRIKE:
        *((u8 *)arg0 + 6) += em_util_step_anim_move_xz(arg0, 12, 15, 0);
        actor_turn_toward_xz(arg0, g_game_state.pl_pos_x, g_game_state.pl_pos_z, 8);
        if (tyrant_check_punch_hit(arg0, 12, 47, 50, 550) != 0) {
            sndmgr_queue_actor_sfx(2, arg0);
            g_player_state_word = 0x02000000;
            g_game_state.pl_routine_1 += actor_same_facing_hemi(arg0, &g_player_actor);
            sv.vx = s2->rhand_x;
            sv.vy = s2->rhand_y;
            sv.vz = s2->rhand_z;
            if (sv.vy < arg0->ground_y - 3000) {
                sv.vy = arg0->ground_y - 3000;
            }
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv);
            sv.vy += 100;
            esp_spawn_basic(0x2B00, 0, &k_gte_identity_mtx, &sv);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xFF, 0);
            pad_rumble_add_ramp(4, 0xFF, 40, 8);
            tyrant_damage_player(40);
        }
        break;
    case TYRANT_SLAM_RECOVER:
        arg0->grab_cooldown = 50;
        arg0->routine_word = 0x01010000;
        arg0->be_flg &= ~4;
        break;
    }
}

void tyrant_combo_punch_think(void) {

}

void tyrant_combo_punch_exec(TyrantComboPunchWork *arg0) {
    extern void actor_turn_toward_xz(TyrantComboPunchWork *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(TyrantComboPunchWork *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, TyrantComboPunchVec *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, TyrantComboPunchWork *);
    extern TyrantComboPunchWork g_player_actor;

    TyrantComboPunchVec sv2;
    TyrantComboPunchVec sv;
    TyrantComboHandParts *parts = arg0->parts;
    TyrantComboPunchWork *pl = &g_player_actor;
    s16 vy;

    switch (arg0->routine.b.b2) {
    case TYRANT_COMBO_INIT:
        arg0->state_timer = 0;
        arg0->routine.b.b2++;
    case TYRANT_COMBO_FIRST_HIT:
        if (em_util_step_anim_move_xz(arg0, 0xF, 0xF, 0) != 0) {
            arg0->routine.w = 0x01010000;
        }
        actor_turn_toward_xz(arg0, pl->pos_x, pl->pos_z, 8);
        sv2.vx = arg0->prev_hand_x;
        sv2.vz = arg0->prev_hand_z;
        if (tyrant_check_punch_hit(arg0, 0xF, 0xE, 0x13, 0x3B6) != 0) {
            sndmgr_queue_actor_sfx(2, arg0);
            actor_turn_toward_xz(pl, arg0->pos_x, arg0->pos_z, 0x100);
            do {
                s32 vy32;
                sv.vx = parts->lhand_x;
                vy = parts->lhand_y;
                sv.vy = vy;
                vy32 = vy;
                sv.vz = parts->lhand_z;
                pl->routine.w = 0x02000000;
                if (vy32 < arg0->ground_y - 0xBB8) {
                    sv.vy = arg0->ground_y - 0xBB8;
                }
            } while (0);
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xDC, 0);
            pad_rumble_add_ramp(6, 0xDC, 0x28, 8);
            tyrant_damage_player(0xA);
            arg0->ai_flags |= 0x20;
        }
        break;
    case TYRANT_COMBO_FOLLOWUP:
        arg0->anim_state = 0xF;
        if (em_util_step_anim_move_xz(arg0, 0xF, 0, 1) != 0) {
            arg0->routine.w = 0x01010000;
        }
        actor_turn_toward_xz(arg0, pl->pos_x, pl->pos_z, 8);
        if (arg0->anim_frame == 0x16) {
            sndmgr_queue_actor_sfx(2, arg0);
            actor_turn_toward_xz(pl, arg0->pos_x, arg0->pos_z, 0x100);
            tyrant_stagger_player(arg0);
            sv.vx = parts->lhand_x;
            sv.vy = parts->lhand_y;
            sv.vz = parts->lhand_z;
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_ramp(0xC, 0xA0, 0x28, 0);
            tyrant_damage_player(0xA);
        }
        break;
    }
}

void tyrant_lunge_punch_think(void) {

}

void tyrant_lunge_punch_exec(void *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 em_util_step_anim_move_xz();
    extern s32 esp_spawn_basic();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pad_rumble_add_ramp();
    extern s32 sndmgr_queue_actor_sfx();
    extern TyrantLungeGameState g_game_state;

    TyrantLungePunchVec sp18;
    TyrantLungePunchVec sp20;
    void *s1;

    s1 = *(void **)((s8 *)arg0 + 0x234);
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case TYRANT_LUNGE_INIT:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u8 *)((s8 *)arg0 + 0x2C7) = 0xC8;
        *(s16 *)((s8 *)arg0 + 0x1F4) = 0;
    case TYRANT_LUNGE_STRIKE:
        *(u8 *)((s8 *)arg0 + 6) += em_util_step_anim_move_xz(arg0, 3, 0xF, 0);
        actor_turn_toward_xz(arg0, g_game_state.pl_pos_x, g_game_state.pl_pos_z, 0x18);
        sp18.vx = *(s16 *)((s8 *)arg0 + 0x2B8);
        sp18.vz = *(s16 *)((s8 *)arg0 + 0x2BA);
        if (tyrant_check_punch_hit(arg0, 0xC, 0x15, 0x19, 0x2EE) != 0) {
            sndmgr_queue_actor_sfx(2, arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xDC, 0);
            pad_rumble_add_ramp(4, 0xDC, 0x28, 8);
            tyrant_knockback_player(arg0, &sp18, 0xC);
            sp20.vx = *(s16 *)((s8 *)s1 + 0x11EE);
            sp20.vy = *(s16 *)((s8 *)s1 + 0x11F2);
            sp20.vz = *(s16 *)((s8 *)s1 + 0x11F6);
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sp20);
            tyrant_damage_player(0x1E);
        }
        break;
    case TYRANT_LUNGE_FINISH:
        *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        break;
    }
}

void tyrant_heli_drop_think(void) {

}

void tyrant_heli_drop_exec(TyrantHeliDropWork *arg0) {
    extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern TyrantHeliDropGameState g_game_state;

    switch (*((u8 *)arg0 + 6)) {
    case TYRANT_HELI_INIT:
        arg0->state_timer = 10;
        arg0->script_trigger = 0;
        (*((u8 *)arg0 + 6))++;
        arg0->be_flg |= 0x408;
    case TYRANT_HELI_WAIT_TRIGGER:
        if (arg0->script_trigger != 0) {
            g_game_state.event_flags |= 0x100;
            arg0->pos_x = -23867;
            arg0->pos_y = -11400;
            arg0->pos_z = 504;
            arg0->rot_y = 0x800;
            (*((u8 *)arg0 + 6))++;
        }
        break;
    case TYRANT_HELI_DESCEND:
        if (em_util_step_anim_move_xz(arg0, 14, 0, 0) != 0) {
            arg0->routine_word = 0x01010000;
            arg0->be_flg &= ~0x408;
        }
        if (arg0->anim_frame == 51) {
            if (arg0->state_timer != 0) {
                arg0->state_timer--;
                arg0->pos_y -= 1000;
                if (arg0->state_timer == 0) {
                    arg0->script_done = 1;
                }
                arg0->anim_frame = 50;
            } else {
                arg0->pos_x = -25650;
                arg0->pos_y = -14401;
                arg0->pos_z = -4200;
                arg0->rot_y = 3104;
                arg0->type_flags &= ~0x4000;
            }
        }
        break;
    }
}

void tyrant_script_walk_think(void) {

}

void tyrant_script_walk_exec(TyrantScriptWalkWork *arg0) {
    extern void em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->routine_2) {
    case TYRANT_SWALK_INIT:
        arg0->script_trigger = 0;
        arg0->sub_flags |= 4;
        arg0->routine_2++;
        arg0->be_flg |= 8;
    case TYRANT_SWALK_WAIT_START:
        if (!(arg0->script_trigger & 1)) {
            break;
        }
        arg0->routine_2++;
    case TYRANT_SWALK_WALK_IN:
        em_util_step_anim_move_xz(arg0, 1, 0, 0);
        if (arg0->script_trigger & 2) {
            arg0->anim_state.w = 0x1F00;
            arg0->routine_2++;
        }
        break;
    case TYRANT_SWALK_SCENE_POSE:
        arg0->anim_state.b = 0;
        skelanim_step_euler_keyframe(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0x80);
        if (arg0->script_trigger & 4) {
            arg0->routine_2++;
        }
        break;
    case TYRANT_SWALK_WALK_OUT:
        em_util_step_anim_move_xz(arg0, 1, 0x1F, 0);
        break;
    }
}

void tyrant_ceiling_drop_think(void) {

}

void tyrant_ceiling_drop_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case TYRANT_CEIL_INIT:
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case TYRANT_CEIL_WAIT_TRIGGER:
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = -0xFA0;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0E330000;
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
descend_step:
            (*(u8 *)((s8 *)(arg0) + (0x1E8))) = 0xE;
            (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0x33;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
            temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x2C))) + 0x3E8;
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = temp_v0;
            if (temp_v0 == 0) {
                (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
                return;
            }
        } else {
            return;
        }
        break;
    case TYRANT_CEIL_DESCEND:
        goto descend_step;
    case TYRANT_CEIL_LAND:
        (*(u8 *)((s8 *)(arg0) + (0x1E8))) = 0xE;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000));
        return;
    case TYRANT_CEIL_WAIT_RESUME:
        if ((*(s16 *)((s8 *)(arg0) + (0x272))) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        }
        break;
    default:
        return;
    }
}

void tyrant_script_smash_think(void) {

}

void tyrant_script_smash_exec(void *arg0) {
    extern s32 em_util_step_anim_primary();
    extern s32 em_util_step_anim_move_xz();

    u16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case TYRANT_SSMASH_INIT:
        (*(u16 *)((s8 *)(arg0) + (0x270))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case TYRANT_SSMASH_WAIT:
        temp_v1_2 = (*(u16 *)((s8 *)(arg0) + (0x270)));
        if (temp_v1_2 & 8) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
            return;
        }
        if ((temp_v1_2 << 0x10) != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
smash_walk_step:
            em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
            if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
                (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
smash_windup_step:
                em_util_step_anim_primary(arg0, 0xC, 0x1F, 0);
                (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 1;
                if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
                    (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
                    (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
smash_strike_step:
                    (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + em_util_step_anim_move_xz(arg0, 0xC, 0xF, 0));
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
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 8) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
        }
        break;
    default:
        return;
    }
}

void tyrant_foundry_scene_a_think(void) {

}

void tyrant_foundry_scene_a_exec(TyrantFoundrySceneAWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(TyrantFoundrySceneAWork *, s32);
    extern void actor_extract_anim_root_delta(TyrantFoundrySceneAWork *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(TyrantFoundrySceneAWork *, s32, s32, s32);
    extern s32 skelanim_step_euler_keyframe(TyrantFoundrySceneAWork *, s32, s32, s32);

    switch (arg0->routine_2) {
    case TYRANT_FA_INIT:
        arg0->pos_y = -0x61A8;
        arg0->script_trigger = 0;
        arg0->state_timer = 0;
        arg0->be_flg |= 0xA;
        arg0->routine_2++;
    case TYRANT_FA_WAIT_DROP:
        if (arg0->script_trigger != 1) {
            break;
        }
        arg0->pos_y = -0x5DC0;
        arg0->anim_state.w = 0x0E330000;
        arg0->routine_2++;
    case TYRANT_FA_DESCEND:
        arg0->anim_state.b.b0 = 0xE;
        arg0->anim_state.b.b1 = 0x33;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        arg0->pos_y += 0x3E8;
        if (arg0->pos_y == -0x4650) {
            arg0->routine_2++;
        }
        break;
    case TYRANT_FA_LAND:
        arg0->anim_state.b.b0 = 0xE;
        arg0->routine_2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case TYRANT_FA_WAIT_WALK:
        if (arg0->script_trigger != 2) {
            break;
        }
        arg0->routine_2++;
    case TYRANT_FA_WALK:
        em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
        if (arg0->script_trigger == 3) {
            arg0->routine_2++;
        }
        break;
    case TYRANT_FA_STAGGER:
        arg0->routine_2 += em_util_step_anim_move_xz(arg0, 9, 0xF, 0);
        break;
    case TYRANT_FA_WAIT_RISE:
        if (arg0->script_trigger != 4) {
            break;
        }
        arg0->anim_state.w = 0x01000F00;
        arg0->routine_2++;
    case TYRANT_FA_RISE:
        arg0->anim_state.b.b0 = 1;
        actor_extract_anim_root_delta(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0);
        arg0->routine_2 += skelanim_step_euler_keyframe(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case TYRANT_FA_WAIT_TURN:
        if (arg0->script_trigger != 5) {
            break;
        }
        arg0->anim_state.w = 0x01000000;
        arg0->rot_y += 0x800;
        arg0->routine_2++;
        skelanim_step_euler_keyframe(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0x1000);
        break;
    case TYRANT_FA_APPROACH:
        em_util_step_anim_move_xz(arg0, 8, 3, 0);
        if (arg0->script_trigger != 6) {
            break;
        }
        arg0->anim_state.w = 0x02000300;
        arg0->routine_2++;
    case TYRANT_FA_GRAB_HOLD:
        arg0->anim_state.b.b0 = 2;
        if (arg0->script_trigger == 7) {
            arg0->anim_state.w = 0x03000300;
            arg0->routine_2++;
        }
        actor_extract_anim_root_delta(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0x400) != 0) {
            arg0->anim_state.b.b1 = 0x19;
        }
        break;
    case TYRANT_FA_THROW:
        arg0->anim_state.b.b0 = 3;
        actor_extract_anim_root_delta(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0x400) != 0) {
            arg0->routine_2++;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case TYRANT_FA_WAIT_PUSH:
        if (arg0->script_trigger != 8) {
            break;
        }
        arg0->anim_state.w = 0x04000000;
        arg0->rot_y += 0x800;
        arg0->routine_2++;
    case TYRANT_FA_PREP_FALL:
        skelanim_step_euler_keyframe(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0x1000);
        if (arg0->script_trigger == 8) {
            arg0->anim_state.w = 0x04000000;
            arg0->routine_2++;
        }
        break;
    case TYRANT_FA_DELAY_FALL:
        arg0->routine_2++;
        break;
    case TYRANT_FA_FALL_OVER:
        arg0->anim_state.b.b0 = 4;
        actor_extract_anim_root_delta(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0x1000) != 0) {
            arg0->anim_state.w = 0x300;
            arg0->routine_2++;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case TYRANT_FA_FALL_END:
        arg0->anim_state.b.b0 = 0;
        actor_extract_anim_root_delta(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0);
        arg0->routine_2 += skelanim_step_euler_keyframe(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0x400);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void tyrant_foundry_scene_b_think(void) {

}

void tyrant_foundry_scene_b_exec(TyrantFoundrySceneBWork *arg0) {
    extern void actor_apply_local_vel_xz(TyrantFoundrySceneBWork *, s32);
    extern void actor_extract_anim_root_delta(TyrantFoundrySceneBWork *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(TyrantFoundrySceneBWork *, s32, s32, s32);
    extern s32 skelanim_step_euler_keyframe(TyrantFoundrySceneBWork *, s32, s32, s32);

    switch (arg0->routine.b.b2) {
    case TYRANT_FB_INIT:
        arg0->script_trigger = 0;
        arg0->be_flg |= 0xA;
        arg0->routine.b.b2++;
    case TYRANT_FB_WAIT_WALK:
        if (arg0->script_trigger != 1) {
            break;
        }
        arg0->routine.b.b2++;
    case TYRANT_FB_WALK_1:
        em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
        if (arg0->script_trigger != 2) {
            break;
        }
        arg0->routine.b.b2++;
    case TYRANT_FB_SMASH:
        arg0->routine.b.b2 += em_util_step_anim_move_xz(arg0, 2, 0xF, 0);
        break;
    case TYRANT_FB_WAIT_WALK_2:
        if (arg0->script_trigger != 6) {
            break;
        }
        arg0->routine.b.b2++;
    case TYRANT_FB_WALK_2:
        em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
        if (arg0->script_trigger == 3) {
            arg0->anim_state.w = 0x01000700;
            arg0->routine.b.b2++;
        }
        break;
    case TYRANT_FB_GRAB:
        arg0->anim_state.b.b0 = 1;
        actor_extract_anim_root_delta(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0);
        arg0->routine.b.b2 += skelanim_step_euler_keyframe(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0x200);
        actor_apply_local_vel_xz(arg0, 0);
    case TYRANT_FB_WAIT_TURN:
        if (arg0->script_trigger == 4) {
            arg0->anim_state.w = 0x01000000;
            arg0->rot_y += 0x800;
            arg0->routine.b.b2++;
            skelanim_step_euler_keyframe(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0x1000);
        }
        break;
    case TYRANT_FB_WALK_3:
        em_util_step_anim_move_xz(arg0, 1, 0xF, 0);
        if (arg0->script_trigger != 5) {
            break;
        }
        arg0->anim_state.w = 0x04000000;
        arg0->routine.b.b2++;
    case TYRANT_FB_FALL_BACK:
        arg0->anim_state.b.b0 = 4;
        actor_extract_anim_root_delta(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0);
        if (skelanim_step_euler_keyframe(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0x1000) != 0) {
            arg0->anim_state.w = 0x000A0000;
            actor_extract_anim_root_delta(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0);
            arg0->routine.b.b2++;
        } else {
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    case TYRANT_FB_ROTATE:
        arg0->rot_y += 0x400;
        arg0->routine.b.b2++;
    case TYRANT_FB_FALL_END:
        arg0->anim_state.b.b0 = 0;
        actor_extract_anim_root_delta(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0);
        arg0->routine.b.b2 += skelanim_step_euler_keyframe(arg0, arg0->scene_anim_a, arg0->scene_anim_b, 0x1000);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void tyrant_wall_burst_think(void) {

}

void tyrant_wall_burst_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();
    extern s32 em_util_step_anim_move_xz();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case TYRANT_WALL_INIT:
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 8);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case TYRANT_WALL_WAIT:
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) {
            (*(s8 *)((s8 *)(arg0) + (0x1E9))) = 0x1A;
            (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 0x10;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
scene_move_step:
            (*(s8 *)((s8 *)(arg0) + (0x1E8))) = 0x10;
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + em_util_step_anim_move_xz(arg0, 0x10, 7, 0));
            return;
        }
        return;
    case TYRANT_WALL_BURST:
        goto scene_move_step;
    case TYRANT_WALL_DONE:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
        break;
    }
}

void tyrant_kill_finisher_think(void) {

}

void tyrant_kill_finisher_exec(TyrantFinisherWork *arg0) {
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_same_facing_hemi(void *, void *);
    extern u32 em_util_step_anim_primary(void *, s32, s32, s32);
    extern u32 em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, TyrantFinisherVec *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void camutil_rotate_vec_y(s16, TyrantFinisherVec *, TyrantFinisherVec *);
    extern TyrantFinisherGameState g_game_state;
    extern s32 g_player_actor;

    TyrantFinisherVec sp10;
    TyrantFinisherVec sp18;
    Vec32 sp20;
    TyrantHandParts *p234;
    s32 ang;

    p234 = (TyrantHandParts *)arg0->parts;
    ang = actor_atan2_xz(arg0->pos_x, arg0->pos_z, g_game_state.pl_pos_x, g_game_state.pl_pos_z);
    if (actor_same_facing_hemi(&g_player_actor, arg0) & 0xFF) {
        sp10.x = 0x640;
        sp10.z = 0x12C;
    } else {
        sp10.x = 0x7D0;
        sp10.z = 0x10E;
        em_util_approach_s32(&arg0->pos_y, g_game_state.pl_pos_y + 0x82, 1);
    }

    switch (arg0->routine_2) {
    case TYRANT_FINISH_INIT:
        arg0->state_timer = 0;
        arg0->be_flg |= 0xA;
        arg0->routine_2++;
    case TYRANT_FINISH_ALIGN:
        arg0->anim_state = 2;
        arg0->routine_2 += em_util_step_anim_move_xz(arg0, 2, 3, 0);
        camutil_rotate_vec_y(arg0->rot_y, &sp10, &sp10);
        sp20.x = arg0->pos_x + sp10.x;
        sp20.z = arg0->pos_z + sp10.z;
        em_util_move_toward_xz(&g_player_pos, &sp20, 0x12C);
        actor_turn_toward_yaw(arg0, ang + 0x60, 0x30);
        if (++arg0->state_timer >= 7) {
            arg0->anim_frame = 9;
            arg0->routine_2++;
        }
        break;
    case TYRANT_FINISH_CRUSH:
        arg0->anim_state = 0xC;
        arg0->routine_2 += em_util_step_anim_primary(arg0, 0xC, 3, 0);
        if (arg0->anim_frame == 0x3F) {
            arg0->routine_2++;
        }
        camutil_rotate_vec_y(arg0->rot_y, &sp10, &sp10);
        sp20.x = arg0->pos_x + sp10.x;
        sp20.z = arg0->pos_z + sp10.z;
        em_util_move_toward_xz(&g_player_pos, &sp20, 0xFA);
        if (arg0->anim_frame == 0x32) {
            sp18.x = p234->hand_x;
            sp18.y = p234->hand_y;
            sp18.z = p234->hand_z;
            esp_spawn_basic(0x2800, 0, &k_gte_identity_mtx, &sp18);
        }
        if (arg0->anim_frame == 0x2D) {
            pad_rumble_add_small(4, 0);
            pad_rumble_add_large(0xA, 0xFF, 0);
            pad_rumble_add_ramp(8, 0xFF, 0x28, 0xA);
            pad_rumble_add_small(3, 0x2E);
            pad_rumble_add_ramp(0x10, 0xC8, 0x5A, 0x2E);
            pad_rumble_add_ramp(0x28, 0x64, 0x28, 0x3E);
        }
        break;
    case TYRANT_FINISH_HOLD:
        actor_turn_toward_yaw(arg0, ang + 0x60, 0x30);
        arg0->routine_2 += em_util_step_anim_primary(arg0, 0xD, 3, 0);
        if (arg0->anim_frame == 0x95) {
            arg0->anim_frame = 0x74;
        }
        break;
    }
}

void tyrant_script_stand_think(void) {

}

void tyrant_script_stand_exec(void *arg0) {
    extern s32 em_util_step_anim_move_xz();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case TYRANT_STAND_INIT:
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x10))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x10))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        em_util_step_anim_move_xz(arg0, 0, 0, 0);
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 8);
        
    case TYRANT_STAND_WAIT:
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
stand_idle_step:
            em_util_step_anim_move_xz(arg0, 0, 0, 0);
            if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 2) {
                (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
            }
        }
        return;
    case TYRANT_STAND_IDLE:
        goto stand_idle_step;
    }
}

void tyrant_player_finisher_death(TyrantPlayerDeathWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(TyrantPlayerDeathWork *, s32, s32, s32);
    extern u8 actor_same_facing_hemi(TyrantPlayerDeathWork *, TyrantPlayerDeathWork *);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern s32 skelanim_step_euler_keyframe(TyrantPlayerDeathWork *, s32, s32, s32);
    extern TyrantPlayerDeathGameState g_game_state;

    TyrantPlayerDeathWork *target = arg0->attacker;
    s32 flag = actor_same_facing_hemi(arg0, target);

    switch (arg0->routine.b.b2) {
    case TYRANT_PLDEATH_INIT:
        arg0->routine.b.b2 = 1;
        arg0->state_timer = 0;
        arg0->anim_state.w = (((arg0->routine.b.b1 & 1) + 3) << 24) + 0x300;
        arg0->be_flg |= 0xA;
        sndmgr_queue_sfx_3d(((flag + 1) << 16) | 0x04000001, &arg0->pos_x);
        arg0->sub_flags |= 0x12;
    case TYRANT_PLDEATH_FALL:
        if (flag != 0) {
            tyrant_turn_away_from(arg0, target->pos_x, target->pos_z, 0x40);
        } else {
            actor_turn_toward_xz(arg0, target->pos_x, target->pos_z, 0x40);
        }
        if (arg0->anim_state.b.b1 < 6 || g_game_state.frame_toggle != 0) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        }
        if (arg0->anim_state.b.b1 == 0x1A) {
            arg0->routine.b.b2++;
        }
        break;
    case TYRANT_PLDEATH_GRAB_START:
        sndmgr_queue_sfx_3d(((flag + 1) << 16) | 0x04000001, &arg0->pos_x);
        arg0->anim_state.w = 0x00100300;
        arg0->routine.b.b2++;
    case TYRANT_PLDEATH_LIFT:
        if (flag != 0) {
            tyrant_turn_away_from(arg0, target->pos_x, target->pos_z, 0x10);
        } else {
            actor_turn_toward_xz(arg0, target->pos_x, target->pos_z, 0x10);
        }
        arg0->routine.b.b2 += skelanim_step_euler_keyframe(arg0, arg0->grab_anim_a, arg0->grab_anim_b, 0x400);
        break;
    case TYRANT_PLDEATH_HOLD:
        if (++arg0->state_timer >= 0x24) {
            arg0->routine.b.b2++;
        }
        break;
    case TYRANT_PLDEATH_DROP_START:
        sndmgr_queue_sfx_3d(((flag + 1) << 16) | 0x04000001, &arg0->pos_x);
        arg0->anim_state.w = 0x05000300;
        arg0->routine.b.b2++;
    case TYRANT_PLDEATH_DROP_PLAY:
        arg0->routine.b.b2 += skelanim_step_euler_keyframe(arg0, arg0->grab_anim_a, arg0->grab_anim_b, 0x400);
        if (arg0->anim_state.b.b1 == 0xC) {
            arg0->routine.b.b2++;
        }
        break;
    }
}

void tyrant_select_damage_react(void *arg0) {
    s8 val;

    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x4E20) {
        val = 3;
    } else if (tyrant_roll_flinch_bag(4, &g_tyrant_flinch_bag_rem, &g_tyrant_flinch_bag_bits) == 0) {
        val = 4;
    } else if ((*(u16 *)((s8 *)(arg0) + (0x26C))) & 0x20) {
        val = 1;
    } else {
        (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = val;
}

void tyrant_damage(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2C5))) = temp_v0;
        tyrant_spawn_weapon_hit_fx(arg0);
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        tyrant_select_damage_react(arg0);
    }
    ((s32 (*)(void *, s32, s32)) (&k_tyrant_damage_react_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void tyrant_damage_flinch_light(void *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_rand_u8();
    extern s32 em_util_step_anim_move_xz();
    extern TyrantFlinchGameState g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case TYRANT_FLINCH_LT_INIT:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) (actor_rand_u8() & 1);

    case TYRANT_FLINCH_LT_PLAY:
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + em_util_step_anim_move_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x1F4))) + 4, 0xF, 0));
        actor_turn_toward_xz(arg0, g_game_state.pl_pos_x, g_game_state.pl_pos_z, 8);
        return;
    case TYRANT_FLINCH_LT_DONE:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        return;
    }
}

void tyrant_damage_flinch_heavy(void *arg0) {
    extern s32 em_util_step_anim_move_xz();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case TYRANT_FLINCH_HV_PLAY:
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + em_util_step_anim_move_xz(arg0, 9, 0xF, 0));
        return;
    case TYRANT_FLINCH_HV_DONE:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        return;
    }
}

void tyrant_damage_kneel_down(void *arg0) {
    extern s32 em_util_step_anim_primary();
    extern s32 em_util_step_anim_move_xz();

    switch (*(u8 *)((s8 *)arg0 + 7)) {
    case TYRANT_KNEEL_INIT:
        actor_set_defeated_flag(arg0);
        *(s16 *)((s8 *)arg0 + 0x270) = 0;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        *(u16 *)((s8 *)arg0 + 0x1AA) |= 0x4000;
        *(u8 *)((s8 *)arg0 + 7) += 1;
    case TYRANT_KNEEL_FALL:
        *(u8 *)((s8 *)arg0 + 7) += em_util_step_anim_move_xz(arg0, 0xA, 0xF, 0);
        break;
    case TYRANT_KNEEL_DOWN_WAIT:
        *(s32 *)arg0 |= 2;
        if (*(s16 *)((s8 *)arg0 + 0x270) != 0) {
            *(s16 *)((s8 *)arg0 + 0x270) = 0;
            *(u8 *)((s8 *)arg0 + 7) = 3;
        }
        break;
    case TYRANT_KNEEL_RISE_WAIT:
        *(s8 *)((s8 *)arg0 + 0x1E9) = 0;
        em_util_step_anim_primary(arg0, 0xB, 0, 0);
        if (*(s16 *)((s8 *)arg0 + 0x270) != 0) {
            *(u8 *)((s8 *)arg0 + 7) += 1;
        }
        break;
    case TYRANT_KNEEL_RISE_PLAY:
        *(u8 *)((s8 *)arg0 + 7) += em_util_step_anim_primary(arg0, 0xB, 0, 0);
        break;
    case TYRANT_KNEEL_DONE:
        break;
    }
}

void tyrant_damage_ignore(void *arg0) {
    extern s32 k_tyrant_move_exec_tbl;

    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 1) {
        ((s32 (*)()) (&k_tyrant_move_exec_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
        return;
    }
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
}

void tyrant_select_death_react(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

s32 tyrant_die(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        tyrant_select_death_react(arg0);
    }
    return ((s32 (*)(s32, s32, s32)) (&k_tyrant_death_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void tyrant_player_grab_update(void *arg0) {
    ((s32 (*)()) (&k_tyrant_death_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void tyrant_player_knockback_front(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();

    s32 r;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case TYRANT_KB_FRONT_INIT:
        sndmgr_queue_sfx_3d(0x04010001, (u8 *)arg0 + 0x28);
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x02000300;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E0) = -0x258;
        *(s16 *)((u8 *)arg0 + 0x1E2) = 0;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(u8 *)((u8 *)arg0 + 0x26F) |= 0x80;
        *(u8 *)((u8 *)arg0 + 0x25C) |= 0x12;
    case TYRANT_KB_FRONT_FLY:
        if (*(u8 *)((u8 *)arg0 + 0x1EA) == 0) {
            *(u8 *)((u8 *)arg0 + 6) = 2;
        }
        actor_apply_local_vel_xz(arg0, 0);
        skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        *(s16 *)((u8 *)arg0 + 0x1E0) += 0x70;
        break;
    case TYRANT_KB_FRONT_SLIDE_INIT:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000300;
        *(u8 *)((u8 *)arg0 + 6) = 3;
    case TYRANT_KB_FRONT_SLIDE:
        actor_apply_local_vel_xz(arg0, 0);
        r = skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        r += skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        *(u8 *)((u8 *)arg0 + 6) += r;
        *(s16 *)((u8 *)arg0 + 0x1E0) += 0xF;
        if (*(s16 *)((u8 *)arg0 + 0x1E0) > 0) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0;
        }
        break;
    case TYRANT_KB_FRONT_RECOVER:
        *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
        *(u8 *)((u8 *)arg0 + 0x26F) = 0;
        *(u8 *)((u8 *)arg0 + 0x25C) &= 0xED;
        break;
    }
}

void tyrant_player_knockback_back(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_s0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case TYRANT_KB_BACK_INIT:
        sndmgr_queue_sfx_3d(0x04020001, (unsigned char *)(arg0) + 0x28);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0x1F4U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 0x12);
    case TYRANT_KB_BACK_FLY:
        actor_apply_local_vel_xz(arg0, 0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))), 0x400));
        if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) != 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) -= 0x1E;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) -= 0x3C;
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 0U;
        }
        return;
    case TYRANT_KB_BACK_LAND:
    case TYRANT_KB_BACK_LAND_ALT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
    case TYRANT_KB_BACK_ROLL:
        temp_s0 = skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))), 0x400);
        temp_s0 += skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x224))), (*(s32 *)((s8 *)(arg0) + (0x228))), 0x400);
        if (temp_s0 != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x06000300;
        }
        return;
    case TYRANT_KB_BACK_GETUP:
        if (skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0x10400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
            (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xED);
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
