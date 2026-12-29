/* enemies/em_tyrant.c (2 TUs, profile=gcc281_o2_asn64) */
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
    void *avoid_rect;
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
    TyrantPart *parts;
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
    TyrantFxCb fx_cb;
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
    TyrantSweepPart *parts;
    u8 pad238[0x54];
    u32 player_dist;
    u8 pad290[0x28];
    s16 prev_hand_x;
    s16 prev_hand_z;
} TyrantSweepWork;
typedef struct { u8 pad0[0x2A]; s16 x; u8 pad1[6]; s16 z; u8 pad2[0x32]; u16 rot_y; } TyrantAngleWork;
typedef struct { u8 pad[4]; U32Parts routine; u8 pad2[0x248]; void *attacker; } TyrantStaggerPlayer;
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
    TyrantKnockbackPart *parts;
    u8 pad238[0x18];
    void *attacker;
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
    TyrantPart *parts;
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
    void (*render_cb)(TyrantActor *);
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
    U32Parts routine;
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
extern U32Parts g_tyrant_bleed_saved_zone;
extern TyrantFlameFxEntry k_tyrant_flame_fx_tbl[];
extern TyrantSparkFxEntry k_tyrant_spark_fx_tbl[];
extern TyrantSparkFxEntry *g_tyrant_spark_fx_cursor;
extern void (*k_tyrant_main_state_tbl[])(void *, s32, s32);
extern u16 k_tyrant_init_hp_tbl[];
extern u8 k_tyrant_init_substate_tbl[];
extern void (*k_tyrant_move_think_tbl[])(void *, s32, s32);
extern s32 k_gte_identity_mtx;
extern s32 g_tyrant_flinch_bag_rem;
extern s32 g_tyrant_flinch_bag_bits;
typedef s32 (*TyrantStateFn)();

extern TyrantStateFn k_tyrant_damage_react_tbl[];
extern TyrantStateFn k_tyrant_death_grab_tbl[];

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
void tyrant_spawn_hit_blood(TyrantActor *actor, s32 count, s32 esp_type, s32 esp_seq, s32 esp_param, s32 zone_flags);
void tyrant_tick_bleed_fx(TyrantBleedWork *actor);
void tyrant_spawn_flame_fx(TyrantActor *actor);
void tyrant_tick_spark_fx(TyrantActor *actor);
void tyrant_player_grab_update(TyrantActor *player);

extern TyrantStateFn k_tyrant_move_exec_tbl[];
extern u8 g_game_state[];
extern u8 g_player_actor[];
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern s32 actor_calc_turn_step_yaw(void *, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi();
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void camutil_rotate_vec_y(s16, void *, void *);
extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);
extern s32 em_util_step_anim_primary(void *, s32, s32, s32);
extern void esp_spawn_basic(s32, s32, void *, void *);
extern s32 gte_sqrt_u32(s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern u16 sca_get_box_edge_dir(void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);

s32 tyrant_register_coat_mesh(TyrantActor *actor, s32 blend_buf) {
    return skin_alloc_joint_blend_bufs(actor, actor->parts, (s32) &g_tyrant_coat_skin_joint_4, skin_alloc_joint_blend_bufs(actor, actor->parts, (s32) &g_tyrant_coat_skin_joint_3, skin_alloc_joint_blend_bufs(actor, actor->parts, (s32) &g_tyrant_coat_skin_joint_2, skin_alloc_joint_blend_bufs(actor, actor->parts, (s32) &g_tyrant_coat_skin_joint_1, skin_alloc_joint_blend_bufs(actor, actor->parts, (s32) &g_tyrant_coat_skin_joint_0, blend_buf)))));
}

void tyrant_draw_coat_mesh(TyrantActor *actor) {
    skin_blend_joint_vertices(actor, actor->parts, (s32) &g_tyrant_coat_skin_joint_0);
    skin_blend_joint_vertices(actor, actor->parts, (s32) &g_tyrant_coat_skin_joint_1);
    skin_blend_joint_vertices(actor, actor->parts, (s32) &g_tyrant_coat_skin_joint_2);
    skin_blend_joint_vertices(actor, actor->parts, (s32) &g_tyrant_coat_skin_joint_3);
    skin_blend_joint_vertices(actor, actor->parts, (s32) &g_tyrant_coat_skin_joint_4);
    skin_submit_scaled_part_dl(actor, actor->parts);
}

s32 tyrant_check_punch_hit(TyrantActor *actor, s32 part_idx, s32 min_frame, s32 max_frame, u32 hit_radius) {

    s32 *p58 = &g_player_pos;
    s32 dx;
    s32 dz;
    s32 dist;
    u8 frame;
    TyrantPart *part;

    part = (TyrantPart *)((u32)(part_idx * sizeof(TyrantPart)) + (u32)actor->parts);
    dx = p58[0] - part->world_x.w;
    dz = p58[2] - part->world_z.w;
    dist = gte_sqrt_u32((dx * dx) + (dz * dz));
    actor->prev_hand_x = part->world_x.h.lo;
    actor->prev_hand_z = part->world_z.h.lo;
    frame = actor->anim_state.b.b1;
    if (frame >= (u32) (min_frame & 0xFFFF)) {
        if (((u32) (max_frame & 0xFFFF) >= frame) && (actor->state_timer == 0)) {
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

    TyrantSweepPart *part = (TyrantSweepPart *)((u32)(part_idx * sizeof(TyrantSweepPart)) + (u32)(actor->parts));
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
        { s32 d2 = gte_sqrt_u32(dx2 * dx2 + dz2 * dz2); s32 a5 = extra_reach + 0x1F4; d = (u32)(d1 + (d2 + a5)) >> 1; }
        if (actor->state_timer == 0 && actor->player_dist < d) {
            a1 = (s16)actor_atan2_xz(actor->pos_x, actor->pos_z, ox, oz);
            a2 = (s16)actor_atan2_xz(actor->pos_x, actor->pos_z, part->world_x, part->world_z);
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
            a1 -= arc_pad;
            a2 += arc_pad * 2;
            ang = ((s16)actor_atan2_xz(actor->pos_x, actor->pos_z, pl->pos_x, pl->pos_z) - a1) & 0xFFF;
            if (ang > 0 && ang < a2) {
                actor->state_timer = 1;
                return 1;
            }
        }
    }
    return 0;
}

void tyrant_damage_player(void *damage) {
    if (pl_apply_damage(damage, 0) & 2) {
        g_player_state_word = 0x03000000;
    }
}

u32 tyrant_roll_flinch_bag(s32 bag_size, u32 *rem_ptr, u32 *bits_ptr) {

    u32 size;
    u32 next_rem;
    u32 bits;
    u32 cur_rem;

    cur_rem = *rem_ptr;
    if ((cur_rem >= 0x21U) || (next_rem = cur_rem - 1, *rem_ptr = next_rem, (next_rem == 0))) {
        size = bag_size & 0xFF;
        *rem_ptr = size;
        *bits_ptr = 0x80000000U >> ((u32) (actor_rand_u8() & 0xFF) % size);
    }
    bits = *bits_ptr;
    *bits_ptr = bits * 2;
    return bits >> 0x1F;
}

s32 tyrant_angle_to_player(TyrantAngleWork *actor) {

    s16 d;
    s16 r;

    d = (actor_atan2_xz(actor->x, actor->z, ((TyrantAngleWork *)g_player_actor)->x, ((TyrantAngleWork *)g_player_actor)->z) - actor->rot_y) & 0xFFF;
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

void tyrant_stagger_player(void *attacker) {


    s32 hemi;
    TyrantStaggerPlayer *p = (TyrantStaggerPlayer *)g_player_actor;
    p->routine.w = 0x02000000;
    hemi = actor_same_facing_hemi(p, attacker);
    p->attacker = attacker;
    p->routine.b.b1 += hemi;
}

void tyrant_knockback_player(TyrantKnockbackWork *actor, SVec *hand_pos, s32 part_idx) {

    TyrantKnockbackWork *pl = (TyrantKnockbackWork *)g_player_actor;
    s32 x = hand_pos->x;
    s32 z = hand_pos->z;
    TyrantKnockbackPart *part;

    pl->routine.w = 0x05000000;
    part = &actor->parts[part_idx];
    if ((((s16)actor_atan2_xz(x, z, pl->prev_pos_x, pl->prev_pos_z) - pl->rot_y + 0x400) & 0xFFF) < 0x800) {
        actor_turn_toward_yaw(pl, actor->rot_y, 0x200);
        hand_pos->x = pl->pos_x_lo + (part->world_x_lo - hand_pos->x);
        hand_pos->z = pl->pos_z_lo + (part->world_z_lo - hand_pos->z);
        pl->routine.b.b1 += 1;
    } else {
        actor_turn_toward_yaw(pl, actor->rot_y - 0x800, 0x200);
        hand_pos->x = pl->pos_x_lo - (part->world_x_lo - hand_pos->x);
        hand_pos->z = pl->pos_z_lo - (part->world_z_lo - hand_pos->z);
    }
    pl->attacker = actor;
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
        tyrant_spawn_hit_blood(actor, 1, 0, 6, 0x1000, 3);
        break;
    case WPN_MAGNUM:
    case WPN_MAGNUM_CUSTOM:
        tyrant_spawn_hit_blood(actor, 1, 0, 6, 0x1600, 3);
        break;
    case WPN_SHOTGUN:
        tyrant_spawn_hit_blood(actor, 4, 0, 6, 0x1500, 3);
        tyrant_spawn_hit_blood(actor, 2, 0, 6, 0x1400, 2);
        break;
    case WPN_SHOTGUN_CUSTOM:
        tyrant_spawn_hit_blood(actor, 4, 0, 6, 0x1500, 3);
        tyrant_spawn_hit_blood(actor, 4, 0, 6, 0x1400, 2);
        break;
    case WPN_GRENADE_EXPL:
        tyrant_spawn_hit_blood(actor, 5, 5, 4, 0x1000, 3);
        break;
    case WPN_GRENADE_FLAME:
        tyrant_spawn_flame_fx(actor);
        break;
    case WPN_GRENADE_ACID:
        tyrant_spawn_hit_blood(actor, 5, 4, 9, 0x1500, 3);
        break;
    case WPN_BOWGUN:
        break;
    case WPN_COLT_SAA:
        tyrant_spawn_hit_blood(actor, 1, 0, 6, 0x1000, 3);
        break;
    case WPN_SPARK_SHOT:
        tyrant_tick_spark_fx(actor);
        break;
    case WPN_FLAMETHROWER:
        tyrant_spawn_hit_blood(actor, 5, 5, 4, 0x1600, 3);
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
    s5 = actor->parts;
    s1 = 0x24;
    if (zone_flags & 2) {
        if (actor_same_facing_hemi(actor, (s32 *)g_player_actor) & 0xFF) {
            s2 = 0x12;
        }
        s1 = 0x12;
    }
    if (zone_flags & 1) {
        s1 = 6;
        s2 += ((actor->hit_zone % 3) & 0xFF) * 6;
    }
    while (count-- != 0) {
        a3 = &k_tyrant_hit_blood_tbl[s2 + ((u32)(actor_rand_u8() & 0xFF) % s1)];
        esp_spawn_basic(
            (esp_type << 0x18) | (esp_seq << 0x10) | esp_param,
            (s16)(actor->rot_y + a3->yaw_ofs),
            s5[a3->part_idx].world_mtx,
            a3);
    }
}

void tyrant_tick_bleed_fx(TyrantBleedWork *actor) {

    switch (actor->fx_step) {
    case TYRANT_BLEED_START:
        g_tyrant_bleed_hit_zone_word = actor->hit_zone;
        tyrant_spawn_hit_blood((TyrantActor *)actor, 1, 0, 6, 0x1000, 3);
        actor->fx_cb = (TyrantFxCb)tyrant_tick_bleed_fx;
        actor->fx_step++;
        return;
    case TYRANT_BLEED_TICK_1:
    case TYRANT_BLEED_TICK_2:
    case TYRANT_BLEED_END:
        g_tyrant_bleed_saved_zone.w = actor->hit_zone;
        actor->hit_zone = g_tyrant_bleed_hit_zone;
        if (((TyrantBleedGameState *)g_game_state)->status_flags & 0x40) {
            tyrant_spawn_hit_blood((TyrantActor *)actor, 1, 0, 6, 0x1000, 3);
        }
        actor->hit_zone = g_tyrant_bleed_saved_zone.b.b3;
        if (actor->fx_step == 10) {
            actor->fx_cb = NULL;
        }
    default:
        actor->fx_step++;
        return;
    }
}

void tyrant_spawn_esp_list(TyrantActor *actor, s32 count, s32 esp_type, s32 esp_seq, s32 esp_param, TyrantEspEntry *entries) {

    TyrantPart *parts;

    parts = actor->parts;
    while (count-- != 0) {
        void *mtx = parts[entries->part_idx].world_mtx;
        s32 v = (esp_type << 0x18) | (esp_seq << 0x10) | (esp_param + ((actor_rand_u8() & 0xFF) * 2));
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
    mask = 0x05040000;
    meta = &k_tyrant_flame_fx_tbl[0].param;
    parts = actor->parts;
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

    parts = actor->parts;
    if (actor->fx_step == 0) {
        g_tyrant_spark_fx_cursor = k_tyrant_spark_fx_tbl;
        actor->fx_cb = (TyrantFxCb)tyrant_tick_spark_fx;
        actor->fx_step += 1;
        return;
    }
    do {
        if (!(g_tyrant_spark_fx_cursor->flags & 2)) {
            mtx = parts[g_tyrant_spark_fx_cursor->part_idx].world_mtx;
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 2) + 0x1000) | 0x06000000, 0, mtx, g_tyrant_spark_fx_cursor);
        }
    } while ((g_tyrant_spark_fx_cursor++)->flags & 1);
    if (actor->fx_step == 0x18) {
        actor->fx_cb = NULL;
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
    away_yaw = (actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, (s16)target_x, (s16)target_z) + 0x800) & 0xFFF;
    s = (s16)turn_speed;
    goal_yaw = away_yaw;
    if (s & 0x8000) {
        step = -s;
        goal_yaw = (away_yaw + 0x800) & 0xFFF;
    }
    cur_yaw = actor->rot_y;
    angle_diff = (u16)(step + (goal_yaw - cur_yaw)) & 0xFFF;
    if (angle_diff < (step * 2)) {
        actor->rot_y = goal_yaw;
    } else {
        u16 v = cur_yaw - step;
        actor->rot_y = v;
        if ((u32) angle_diff <= 0x800U) {
            actor->rot_y = v + (step << 1);
        }
    }
}

s32 tyrant_get_avoid_turn_dir(TyrantAvoidWork *actor) {

    Rect *r = actor->avoid_rect;
    s32 d;
    s32 d2;

    if (r == NULL) {
        return 1;
    }
    d = (actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, (s16)(r->x + (r->w >> 1)), (s16)(r->z + (r->d >> 1))) - actor->rot_y) & 0xFFF;
    { s16 s = (d >= 0x801) ? (d | 0xF000) : d;
    if (s > 0) return -1;
    return 1; }
}

void tyrant_update(TyrantUpdateWork *actor) {

    s32 dx;
    s32 dz;

    blk_path_update_enemy_route(actor, &g_player_pos, 0, 0);
    if (!(((TyrantUpdateGameState *)g_game_state)->scenario_flags & 0x20000000)) {
        if (actor->hit_cooldown & 0x7F) {
            actor->hit_cooldown--;
        }
        k_tyrant_main_state_tbl[actor->routine_0](actor, actor->anim_data_ptr, actor->bone_data_ptr);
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
        if (actor->fx_cb != NULL) {
            actor->fx_cb(actor);
        }
        if (!(actor->ai_flags & 0x80)) {
            actor_trigger_anim_sfx(actor);
        }
        col_resolve_actor_all(actor);
        col_check_actor_bg(actor, 0x400);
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

    parts = actor->parts;
    if ((actor->type_flags & 0xF) != 7) {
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

    ((TyrantInitGameState *)g_game_state)->s18000.pl_grab_cb = tyrant_player_grab_update;
    actor->state.word = 0x01010000;
    actor->ai_flags = 0;
    actor->anim_state = 0xFF000000;
    if (actor->type_flags & 0x4000) {
        actor->state.bytes.sub_routine = k_tyrant_init_substate_tbl[actor->type_flags & 0xF];
    }

    switch ((actor->type_flags & 0x300) >> 8) {
    case TYRANT_TIER_BASE:
        actor->hp = 0x4F1A;
        break;
    case TYRANT_TIER_ENCOUNTER_1:
        actor->ai_flags |= 6;
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & 0x20) {
            actor->hp = k_tyrant_init_hp_tbl[10] + 0x4E20;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[0] + 0x4E20;
        }
        break;
    case TYRANT_TIER_ENCOUNTER_2:
        actor->ai_flags |= 0x4B;
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & 0x20) {
            actor->hp = k_tyrant_init_hp_tbl[11] + 0x4E20;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[1] + 0x4E20;
        }
        break;
    case TYRANT_TIER_ENCOUNTER_3:
        actor->ai_flags |= 0x1A;
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & 0x20) {
            actor->hp = k_tyrant_init_hp_tbl[12] + 0x4E20;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[2] + 0x4E20;
        }
        break;
    }

    room = ((((TyrantInitGameState *)g_game_state)->s20000.stage_no + 1) << 8) + ((TyrantInitGameState *)g_game_state)->s20000.room_no;
    if (room == 0x117) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & 0x20) {
            actor->hp = k_tyrant_init_hp_tbl[13] + 0x4E20;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[3] + 0x4E20;
        }
        actor->type_flags = (actor->type_flags & 0xFCFF) | 0x100;
    }
    if (room == 0x10D) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & 0x20) {
            actor->hp = k_tyrant_init_hp_tbl[14] + 0x4E20;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[4] + 0x4E20;
        }
        actor->type_flags = (actor->type_flags & 0xFCFF) | 0x100;
    }
    if (room == 0x507) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & 0x20) {
            actor->hp = k_tyrant_init_hp_tbl[15] + 0x4E20;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[5] + 0x4E20;
        }
        actor->type_flags = (actor->type_flags & 0xFCFF) | 0x100;
    }
    if (room == 0x109) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & 0x20) {
            actor->hp = k_tyrant_init_hp_tbl[16] + 0x4E20;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[6] + 0x4E20;
        }
        actor->type_flags = (actor->type_flags & 0xFCFF) | 0x100;
    }
    if (room == 0x20D) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & 0x20) {
            actor->hp = k_tyrant_init_hp_tbl[17] + 0x4E20;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[7] + 0x4E20;
        }
        actor->type_flags = (actor->type_flags & 0xFCFF) | 0x100;
    }
    if (room == 0x20C) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & 0x20) {
            actor->hp = k_tyrant_init_hp_tbl[18] + 0x4E20;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[8] + 0x4E20;
        }
        actor->type_flags = (actor->type_flags & 0xFCFF) | 0x200;
    }
    if (room == 0x602) {
        if (((TyrantInitGameState *)g_game_state)->s18000.game_flags & 0x20) {
            actor->hp = k_tyrant_init_hp_tbl[19] + 0x4E20;
        } else {
            actor->hp = k_tyrant_init_hp_tbl[9] + 0x4E20;
        }
        actor->type_flags = (actor->type_flags & 0xFCFF) | 0x200;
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
    actor->floor_id = 9;
    actor->target_actor = (s32 *)g_player_actor;
    actor->sub_flags = 0;
    p2 = &actor->parts[9];
    p2->half_x = 0x14;
    p2->half_z = 0x14;
    p2->height = 0x230;
    p2->depth = 0x138;
    p2->off_x = 0;
    p2->off_z = 0;
    actor->anim_state = 0x01000000;
    skelanim_step_euler_keyframe(actor, anim_data, bone_data, 0x100);
    parts->flags |= 0x4000;
    actor->render_cb = tyrant_render_cb;
    ((TyrantInitGameState *)g_game_state)->s18000.scale_param = tyrant_register_coat_mesh((TyrantActor *)actor, ((TyrantInitGameState *)g_game_state)->s18000.scale_param);
        actor->col_ofs_x = 0x2BC;
    actor->col_rad_y = -0x6A4;
    actor->col_ceil = 0x6A4;
        actor->scale_param = 1;
    actor->sight_range = 0x320;
    {
        u32 tmp = actor->be_flg;
        actor->col_rad_z = 0x2BC;
        actor->col_ofs_y = 0x2BC;
        actor->col_floor = 0x2BC;
        actor->col_ofs_z = 0;
        actor->col_rad_x = 0;
        actor->be_flg = tmp | 0x1C000000;
    }
    shadow_alloc_slot(actor->shadow_work, 0, 0x02EE0226, 0, &actor->pos_x);
}

void tyrant_move(TyrantActor *actor, s32 anim_data, s32 bone_data) {

    k_tyrant_move_think_tbl[actor->routine.b.b1](actor, anim_data, bone_data);
    k_tyrant_move_exec_tbl[actor->routine.b.b1](actor, anim_data, bone_data);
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
    ang = tyrant_angle_to_player(actor);
    if (iabs(ang) < 0x2AA && actor->player_dist < 0x7D0U && ((TyrantSelectGameState *)g_game_state)->pl_hp < 0x47) {
        probe_ofs.vz = 0;
        probe_ofs.vx = ((TyrantSelectGameState *)g_game_state)->pl_hit_radius + 0x12C;
        camutil_rotate_vec_y(dir, &probe_ofs, &probe_ofs);
        probe_pos.vx = probe_ofs.vx + ((TyrantSelectGameState *)g_game_state)->pl_pos_x.w;
        probe_pos.vz = probe_ofs.vz + ((TyrantSelectGameState *)g_game_state)->pl_pos_z.w;
        if (sca_check_actor_collision(&probe_pos, 0, 1 << ((TyrantSelectGameState *)g_game_state)->pl_floor_idx, 0x8000) != 0) {
            actor->state_word = 0x01060000;
            return;
        }
    }
    if (((TyrantSelectGameState *)g_game_state)->pl_hp < 0x33 && actor->heavy_cooldown == 0 && iabs(ang) < 0x2AA && actor->player_dist < 0x898U) {
        actor->state_word = 0x01030000;
        return;
    }
    if (actor->punch_cooldown != 0 && actor->grab_cooldown == 0 && iabs(ang) < 0x2AA && actor->player_dist < 0x898U) {
        actor->state_word = 0x01060000;
        return;
    }
    if (((TyrantSelectGameState *)g_game_state)->pl_hp >= 0x29) {
        if (actor->punch_cooldown == 0 && actor->player_dist < 0x898U) {
            s32 ok = 0;
            if (iabs(ang) < 0x320) {
                if (iabs(ang) >= 0x24 || actor->player_dist < 0x640U) {
                    ok = 1;
                }
            }
            if (ok) {
                if ((actor->ai_flags & 0x40) && (actor_rand_u8() & 2)) {
                    actor->ai_flags &= 0xFFDF;
                } else {
                    actor->ai_flags |= 0x20;
                }
                actor->state_word = (ang > 0) ? 0x01040000 : 0x01050000;
                return;
            }
            actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, 0x20);
        }
    } else if (actor->punch_cooldown == 0 && actor->player_dist < 0x7D0U) {
        if (iabs(ang) < 0x1F4) {
            s32 *state_ptr = &actor->state_word;
            actor->ai_flags |= 0x20;
            *state_ptr = (ang > 0) ? 0x01040000 : 0x01050000;
            return;
        }
        actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, 0x20);
    }
    if (actor->charge_cooldown == 0 &&
        (actor->type_flags & 0x300) != 0x100 &&
        ((TyrantSelectSub *)actor)->sub_routine != 2 &&
        ((TyrantSelectGameState *)g_game_state)->pl_hp >= 0x51 &&
        (actor_rand_u8() & 0x1F) == 8 &&
        (actor->player_dist > 0xC80U && actor->player_dist < 0xE74U) &&
        iabs(ang) < 0xC8) {
        actor->state_word = 0x01080000;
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

    tyrant_select_attack(actor);
    if ((actor->type_flags & 0x300) == 0x100) {
        ok = actor->player_dist < 0x1965U;
    } else {
        ok = actor->player_dist < 0x157DU;
    }
    if (!ok) {
        actor->routine.w = 0x01020000;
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
        em_util_step_anim_move_xz(actor, 1, 0xF, 0);
        if (actor->avoid_rect != NULL) {
            u16 dir = sca_get_box_edge_dir(&actor->pos_x, actor->avoid_rect);
            if (actor_calc_turn_step_yaw(actor, (s16)((dir * 0x400) + 0x800), 0x50) == 0) {
                actor->state_timer++;
            } else if (actor->state_timer < 0x10) {
                actor->state_timer = 0;
            }
        }
        actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, 0x30);
        if (actor->avoid_rect != NULL && actor->state_timer >= 0x3D) {
            actor->rot_y += tyrant_get_avoid_turn_dir(actor) << 5;
            if (actor->state_timer >= 0x5D) {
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
    if (((TyrantApproachGameState *)g_game_state)->pl_hp >= 0 && actor->player_dist < 0xED8U) {
        actor->routine.w = 0x01010000;
        return;
    }
    tyrant_angle_to_player((TyrantAngleWork *)actor);
    switch (actor->routine.b.b2) {
    case TYRANT_APPROACH_INIT:
        actor->state_timer = 0;
        actor->walk_timer = 0;
        actor->routine.b.b2 += 1;
    case TYRANT_APPROACH_LOOP:
        em_util_step_anim_move_xz(actor, 8, 0xF, 0);
        a1 = actor->avoid_rect;
        if (a1 != NULL) {
            u16 dir = sca_get_box_edge_dir(&actor->pos_x, a1);
            if (actor_calc_turn_step_yaw(actor, (s16)((dir * 0x400) + 0x800), 0x50) == 0) {
                actor->state_timer += 1;
            } else if (actor->state_timer < 0x10) {
                actor->state_timer = 0;
            }
        }
        actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, 0x20);
        if (actor->state_timer >= 0x3D) {
            actor->rot_y += tyrant_get_avoid_turn_dir((TyrantAvoidWork *)actor) << 5;
            if (actor->state_timer >= 0x31) {
                actor->state_timer = 0;
            }
        }
        break;
    }
}

void tyrant_heavy_smash_think(void) {

}

void tyrant_heavy_smash_exec(TyrantSmashWork *actor) {

    TyrantRightHandParts *parts = actor->parts;
    TyrantPlayerState *pl = (TyrantPlayerState *)g_player_actor;
    SVECTOR sv1;
    SVECTOR sv2;
    s16 ang;

    switch (actor->state.bytes.step) {
    case TYRANT_SMASH_INIT:
        actor->state.bytes.step = 1;
        actor->state_timer = 0;
    case TYRANT_SMASH_SWING:
        ang = tyrant_angle_to_player(actor);
        if ((u32)(actor->anim_frame - 1) < 0x33U) {
            s32 a = ang;
            if (a < 0) {
                a = -a;
            }
            if (a >= 0x353 || actor->player_dist > 0x1068U) {
                actor->state.bytes.step = 3;
                actor->heavy_cooldown = 0x1E;
                actor->state.word = 0x01010000;
                return;
            }
        }
        actor->state.bytes.step += em_util_step_anim_move_xz(actor, 2, 0xF, 0);
        actor_turn_toward_xz(actor, ((TyrantSmashGameState *)g_game_state)->pl_pos_x, ((TyrantSmashGameState *)g_game_state)->pl_pos_z, 4);
        sv1.vx = actor->prev_hand_x;
        sv1.vz = actor->prev_hand_z;
        if (tyrant_check_punch_hit(actor, 0xC, 0x38, 0x3B, 0x352) != 0) {
            sndmgr_queue_actor_sfx(2, actor);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xFF, 0);
            pad_rumble_add_ramp(4, 0xFF, 0x28, 8);
            tyrant_knockback_player(actor, &sv1, 0xC);
            sv2.vx = parts->rhand_x;
            sv2.vy = parts->rhand_y;
            sv2.vz = parts->rhand_z;
            if (sv2.vy < actor->ground_y - 3000) {
                sv2.vy = actor->ground_y - 3000;
            }
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv2);
            tyrant_damage_player(0x32);
            if (((TyrantSmashGameState *)g_game_state)->pl_hp < 0) {
                ((TyrantSmashGameState *)g_game_state)->pl_hp = -1;
                pl->routine = 0x05020000;
                ((TyrantSmashGameState *)g_game_state)->game_flags |= 0x04000100;
                actor->state.word = 0x01100000;
            }
        }
        break;
    case TYRANT_SMASH_ABORT:
        actor_turn_toward_xz(actor, ((TyrantSmashGameState *)g_game_state)->pl_pos_x, ((TyrantSmashGameState *)g_game_state)->pl_pos_z, 4);
        actor->anim_frame = 0;
        em_util_step_anim_primary(actor, 2, 0xF, 0);
        if (--actor->state_timer == 0) {
            actor->state.word = 0x01010000;
        }
        break;
    case TYRANT_SMASH_FINISH:
        actor->state.word = 0x01010000;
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
    s1 = actor->parts;
    switch (actor->routine.b.b2) {
    case TYRANT_HOOK_INIT:
        actor->state_timer = 0;
        actor->routine.b.b2 += 1;
    case TYRANT_HOOK_SWING:
        if (em_util_step_anim_move_xz(actor, 6, 3, 0) != 0) {
            actor->punch_cooldown = 0x23;
            actor->routine.w = 0x01010000;
        }
        actor_turn_toward_xz(actor, s2->pos_x, s2->pos_z, 8);
        prev_hand.vx = actor->prev_hand_x;
        prev_hand.vz = actor->prev_hand_z;
        if (tyrant_check_sweep_hit((TyrantSweepWork *)actor, 0xC, 5, 0xE, 0x258, s2->hit_radius * 2) != 0) {
            sndmgr_queue_actor_sfx(2, actor);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, 0xDC, 0);
            pad_rumble_add_ramp(4, 0xDC, 0x28, 5);
            tyrant_knockback_player((TyrantKnockbackWork *)actor, (SVec *)&prev_hand, 0xC);
            hit_pos.vx = s1[12].world_x.h.lo;
            hit_pos.vy = s1[12].world_y.h.lo;
            hit_pos.vz = s1[12].world_z.h.lo;
            if (hit_pos.vy < actor->ground_y - 0xBB8) {
                hit_pos.vy = actor->ground_y - 0xBB8;
            }
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &hit_pos);
            tyrant_damage_player((void *)0x14);
        }
        actor->vel_z = 0x64;
        break;
    }
}

void tyrant_left_hook_think(void) {

}

void tyrant_left_hook_exec(TyrantLeftHookWork *actor) {

    TyrantLeftHookVec sv1;
    TyrantLeftHookVec sv2;
    TyrantLeftHandParts *s1 = actor->parts;
    TyrantLeftHookWork *p = (TyrantLeftHookWork *)g_player_actor;

    switch (actor->routine.b.b2) {
    case TYRANT_HOOK_INIT:
        actor->state_timer = 0;
        actor->routine.b.b2++;
    case TYRANT_HOOK_SWING:
        if (em_util_step_anim_move_xz(actor, 7, 3, 0) != 0) {
            actor->punch_cooldown = 35;
            actor->routine.w = 0x01010000;
        }
        actor_turn_toward_xz(actor, p->pos_x, p->pos_z, 8);
        sv1.vx = actor->prev_hand_x;
        sv1.vz = actor->prev_hand_z;
        if (tyrant_check_sweep_hit(actor, 15, 5, 14, 600, p->hit_radius * 2) != 0) {
            sndmgr_queue_actor_sfx(2, actor);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, 220, 0);
            pad_rumble_add_ramp(4, 220, 40, 5);
            tyrant_knockback_player(actor, &sv1, 15);
            sv2.vx = s1->lhand_x;
            sv2.vy = s1->lhand_y;
            sv2.vz = s1->lhand_z;
            if (sv2.vy < actor->ground_y - 3000) {
                sv2.vy = actor->ground_y - 3000;
            }
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv2);
            tyrant_damage_player(20);
        }
        break;
    }
}

void tyrant_corner_slam_think(void) {

}

void tyrant_corner_slam_exec(TyrantCornerSlamWork *actor) {

    TyrantCornerSlamVec sv;
    TyrantSlamHandParts *s2 = actor->parts;

    switch (actor->routine.b.b2) {
    case TYRANT_SLAM_INIT:
        actor->state_timer = 0;
        actor->routine.b.b2++;
        actor->be_flg |= 4;
    case TYRANT_SLAM_STRIKE:
        actor->routine.b.b2 += em_util_step_anim_move_xz(actor, 12, 15, 0);
        actor_turn_toward_xz(actor, ((TyrantSlamGameState *)g_game_state)->pl_pos_x, ((TyrantSlamGameState *)g_game_state)->pl_pos_z, 8);
        if (tyrant_check_punch_hit((TyrantActor *)actor, 12, 47, 50, 550) != 0) {
            sndmgr_queue_actor_sfx(2, actor);
            g_player_state_word = 0x02000000;
            ((TyrantSlamGameState *)g_game_state)->pl_routine_1 += actor_same_facing_hemi(actor, (TyrantCornerSlamWork *)g_player_actor);
            sv.vx = s2->rhand_x;
            sv.vy = s2->rhand_y;
            sv.vz = s2->rhand_z;
            if (sv.vy < actor->ground_y - 3000) {
                sv.vy = actor->ground_y - 3000;
            }
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv);
            sv.vy += 100;
            esp_spawn_basic(0x2B00, 0, &k_gte_identity_mtx, &sv);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xFF, 0);
            pad_rumble_add_ramp(4, 0xFF, 40, 8);
            tyrant_damage_player((void *)40);
        }
        break;
    case TYRANT_SLAM_RECOVER:
        actor->grab_cooldown = 50;
        actor->routine.w = 0x01010000;
        actor->be_flg &= ~4;
        break;
    }
}

void tyrant_combo_punch_think(void) {

}

void tyrant_combo_punch_exec(TyrantComboPunchWork *actor) {

    TyrantComboPunchVec sv2;
    TyrantComboPunchVec sv;
    TyrantComboHandParts *parts = actor->parts;
    TyrantComboPunchWork *pl = (TyrantComboPunchWork *)g_player_actor;
    s16 vy;

    switch (actor->routine.b.b2) {
    case TYRANT_COMBO_INIT:
        actor->state_timer = 0;
        actor->routine.b.b2++;
    case TYRANT_COMBO_FIRST_HIT:
        if (em_util_step_anim_move_xz(actor, 0xF, 0xF, 0) != 0) {
            actor->routine.w = 0x01010000;
        }
        actor_turn_toward_xz(actor, pl->pos_x, pl->pos_z, 8);
        sv2.vx = actor->prev_hand_x;
        sv2.vz = actor->prev_hand_z;
        if (tyrant_check_punch_hit(actor, 0xF, 0xE, 0x13, 0x3B6) != 0) {
            sndmgr_queue_actor_sfx(2, actor);
            actor_turn_toward_xz(pl, actor->pos_x, actor->pos_z, 0x100);
            do {
                s32 vy32;
                sv.vx = parts->lhand_x;
                vy = parts->lhand_y;
                sv.vy = vy;
                vy32 = vy;
                sv.vz = parts->lhand_z;
                pl->routine.w = 0x02000000;
                if (vy32 < actor->ground_y - 0xBB8) {
                    sv.vy = actor->ground_y - 0xBB8;
                }
            } while (0);
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &sv);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xDC, 0);
            pad_rumble_add_ramp(6, 0xDC, 0x28, 8);
            tyrant_damage_player(0xA);
            actor->ai_flags |= 0x20;
        }
        break;
    case TYRANT_COMBO_FOLLOWUP:
        actor->anim_state = 0xF;
        if (em_util_step_anim_move_xz(actor, 0xF, 0, 1) != 0) {
            actor->routine.w = 0x01010000;
        }
        actor_turn_toward_xz(actor, pl->pos_x, pl->pos_z, 8);
        if (actor->anim_frame == 0x16) {
            sndmgr_queue_actor_sfx(2, actor);
            actor_turn_toward_xz(pl, actor->pos_x, actor->pos_z, 0x100);
            tyrant_stagger_player(actor);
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

void tyrant_lunge_punch_exec(TyrantActor *actor) {

    TyrantLungePunchVec prev_hand;
    TyrantLungePunchVec hit_pos;
    TyrantPart *s1;

    s1 = actor->parts;
    switch (actor->routine.b.b2) {
    case TYRANT_LUNGE_INIT:
        actor->routine.b.b2 = 1;
        actor->charge_cooldown = 0xC8;
        actor->state_timer = 0;
    case TYRANT_LUNGE_STRIKE:
        actor->routine.b.b2 += em_util_step_anim_move_xz(actor, 3, 0xF, 0);
        actor_turn_toward_xz(actor, ((TyrantLungeGameState *)g_game_state)->pl_pos_x, ((TyrantLungeGameState *)g_game_state)->pl_pos_z, 0x18);
        prev_hand.vx = actor->prev_hand_x;
        prev_hand.vz = actor->prev_hand_z;
        if (tyrant_check_punch_hit(actor, 0xC, 0x15, 0x19, 0x2EE) != 0) {
            sndmgr_queue_actor_sfx(2, actor);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xDC, 0);
            pad_rumble_add_ramp(4, 0xDC, 0x28, 8);
            tyrant_knockback_player((TyrantKnockbackWork *)actor, (SVec *)&prev_hand, 0xC);
            hit_pos.vx = s1[12].world_x.h.lo;
            hit_pos.vy = s1[12].world_y.h.lo;
            hit_pos.vz = s1[12].world_z.h.lo;
            esp_spawn_basic(0x2400, 0, &k_gte_identity_mtx, &hit_pos);
            tyrant_damage_player((void *)0x1E);
        }
        break;
    case TYRANT_LUNGE_FINISH:
        actor->routine.w = 0x01010000;
        break;
    }
}

void tyrant_heli_drop_think(void) {

}

void tyrant_heli_drop_exec(TyrantHeliDropWork *actor) {

    switch (actor->routine.b.b2) {
    case TYRANT_HELI_INIT:
        actor->state_timer = 10;
        actor->script_trigger = 0;
        actor->routine.b.b2++;
        actor->be_flg |= 0x408;
    case TYRANT_HELI_WAIT_TRIGGER:
        if (actor->script_trigger != 0) {
            ((TyrantHeliDropGameState *)g_game_state)->event_flags |= 0x100;
            actor->pos_x = -23867;
            actor->pos_y = -11400;
            actor->pos_z = 504;
            actor->rot_y = 0x800;
            actor->routine.b.b2++;
        }
        break;
    case TYRANT_HELI_DESCEND:
        if (em_util_step_anim_move_xz(actor, 14, 0, 0) != 0) {
            actor->routine.w = 0x01010000;
            actor->be_flg &= ~0x408;
        }
        if (actor->anim_frame == 51) {
            if (actor->state_timer != 0) {
                actor->state_timer--;
                actor->pos_y -= 1000;
                if (actor->state_timer == 0) {
                    actor->script_done = 1;
                }
                actor->anim_frame = 50;
            } else {
                actor->pos_x = -25650;
                actor->pos_y = -14401;
                actor->pos_z = -4200;
                actor->rot_y = 3104;
                actor->type_flags &= ~0x4000;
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
            actor->anim_state.w = 0x1F00;
            actor->routine_2++;
        }
        break;
    case TYRANT_SWALK_SCENE_POSE:
        actor->anim_state.b = 0;
        skelanim_step_euler_keyframe(actor, actor->scene_anim_a, actor->scene_anim_b, 0x80);
        if (actor->script_trigger & 4) {
            actor->routine_2++;
        }
        break;
    case TYRANT_SWALK_WALK_OUT:
        em_util_step_anim_move_xz(actor, 1, 0x1F, 0);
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
            actor->pos_y = -0xFA0;
            actor->anim_state.w = 0x0E330000;
            actor->type_flags &= 0xBFFF;
            actor->routine.b.b2 += 1;
descend_step:
            actor->anim_state.b.b0 = 0xE;
            actor->anim_state.b.b1 = 0x33;
            skelanim_step_euler_keyframe(actor, anim_data, bone_data, 0x1000);
            next_y = actor->pos_y + 0x3E8;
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
        actor->anim_state.b.b0 = 0xE;
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, anim_data, bone_data, 0x1000);
        return;
    case TYRANT_CEIL_WAIT_RESUME:
        if (actor->script_done != 0) {
            actor->routine.w = 0x01010000;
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
        if ((trig << 0x10) != 0) {
            actor->routine.b.b2 += 1;
smash_walk_step:
            em_util_step_anim_move_xz(actor, 1, 0xF, 0);
            if (actor->script_trigger.u & 2) {
                actor->routine.b.b2 += 1;
smash_windup_step:
                em_util_step_anim_primary(actor, 0xC, 0x1F, 0);
                actor->anim_state.b.b1 = 1;
                if (actor->script_trigger.u & 4) {
                    actor->anim_state.b.b1 = 0;
                    actor->routine.b.b2 += 1;
smash_strike_step:
                    actor->routine.b.b2 += em_util_step_anim_move_xz(actor, 0xC, 0xF, 0);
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
            actor->routine.w = 0x01010000;
            actor->type_flags &= 0xBFFF;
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
        actor->pos_y = -0x61A8;
        actor->script_trigger = 0;
        actor->state_timer = 0;
        actor->be_flg |= 0xA;
        actor->routine_2++;
    case TYRANT_FA_WAIT_DROP:
        if (actor->script_trigger != 1) {
            break;
        }
        actor->pos_y = -0x5DC0;
        actor->anim_state.w = 0x0E330000;
        actor->routine_2++;
    case TYRANT_FA_DESCEND:
        actor->anim_state.b.b0 = 0xE;
        actor->anim_state.b.b1 = 0x33;
        skelanim_step_euler_keyframe(actor, anim_data, bone_data, 0x1000);
        actor->pos_y += 0x3E8;
        if (actor->pos_y == -0x4650) {
            actor->routine_2++;
        }
        break;
    case TYRANT_FA_LAND:
        actor->anim_state.b.b0 = 0xE;
        actor->routine_2 += skelanim_step_euler_keyframe(actor, anim_data, bone_data, 0x1000);
        break;
    case TYRANT_FA_WAIT_WALK:
        if (actor->script_trigger != 2) {
            break;
        }
        actor->routine_2++;
    case TYRANT_FA_WALK:
        em_util_step_anim_move_xz(actor, 1, 0xF, 0);
        if (actor->script_trigger == 3) {
            actor->routine_2++;
        }
        break;
    case TYRANT_FA_STAGGER:
        actor->routine_2 += em_util_step_anim_move_xz(actor, 9, 0xF, 0);
        break;
    case TYRANT_FA_WAIT_RISE:
        if (actor->script_trigger != 4) {
            break;
        }
        actor->anim_state.w = 0x01000F00;
        actor->routine_2++;
    case TYRANT_FA_RISE:
        actor->anim_state.b.b0 = 1;
        actor_extract_anim_root_delta(actor, actor->scene_anim_a, actor->scene_anim_b, 0);
        actor->routine_2 += skelanim_step_euler_keyframe(actor, actor->scene_anim_a, actor->scene_anim_b, 0x100);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case TYRANT_FA_WAIT_TURN:
        if (actor->script_trigger != 5) {
            break;
        }
        actor->anim_state.w = 0x01000000;
        actor->rot_y += 0x800;
        actor->routine_2++;
        skelanim_step_euler_keyframe(actor, actor->scene_anim_a, actor->scene_anim_b, 0x1000);
        break;
    case TYRANT_FA_APPROACH:
        em_util_step_anim_move_xz(actor, 8, 3, 0);
        if (actor->script_trigger != 6) {
            break;
        }
        actor->anim_state.w = 0x02000300;
        actor->routine_2++;
    case TYRANT_FA_GRAB_HOLD:
        actor->anim_state.b.b0 = 2;
        if (actor->script_trigger == 7) {
            actor->anim_state.w = 0x03000300;
            actor->routine_2++;
        }
        actor_extract_anim_root_delta(actor, actor->scene_anim_a, actor->scene_anim_b, 0);
        if (skelanim_step_euler_keyframe(actor, actor->scene_anim_a, actor->scene_anim_b, 0x400) != 0) {
            actor->anim_state.b.b1 = 0x19;
        }
        break;
    case TYRANT_FA_THROW:
        actor->anim_state.b.b0 = 3;
        actor_extract_anim_root_delta(actor, actor->scene_anim_a, actor->scene_anim_b, 0);
        if (skelanim_step_euler_keyframe(actor, actor->scene_anim_a, actor->scene_anim_b, 0x400) != 0) {
            actor->routine_2++;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case TYRANT_FA_WAIT_PUSH:
        if (actor->script_trigger != 8) {
            break;
        }
        actor->anim_state.w = 0x04000000;
        actor->rot_y += 0x800;
        actor->routine_2++;
    case TYRANT_FA_PREP_FALL:
        skelanim_step_euler_keyframe(actor, actor->scene_anim_a, actor->scene_anim_b, 0x1000);
        if (actor->script_trigger == 8) {
            actor->anim_state.w = 0x04000000;
            actor->routine_2++;
        }
        break;
    case TYRANT_FA_DELAY_FALL:
        actor->routine_2++;
        break;
    case TYRANT_FA_FALL_OVER:
        actor->anim_state.b.b0 = 4;
        actor_extract_anim_root_delta(actor, actor->scene_anim_a, actor->scene_anim_b, 0);
        if (skelanim_step_euler_keyframe(actor, actor->scene_anim_a, actor->scene_anim_b, 0x1000) != 0) {
            actor->anim_state.w = 0x300;
            actor->routine_2++;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case TYRANT_FA_FALL_END:
        actor->anim_state.b.b0 = 0;
        actor_extract_anim_root_delta(actor, actor->scene_anim_a, actor->scene_anim_b, 0);
        actor->routine_2 += skelanim_step_euler_keyframe(actor, actor->scene_anim_a, actor->scene_anim_b, 0x400);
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
        actor->be_flg |= 0xA;
        actor->routine.b.b2++;
    case TYRANT_FB_WAIT_WALK:
        if (actor->script_trigger != 1) {
            break;
        }
        actor->routine.b.b2++;
    case TYRANT_FB_WALK_1:
        em_util_step_anim_move_xz(actor, 1, 0xF, 0);
        if (actor->script_trigger != 2) {
            break;
        }
        actor->routine.b.b2++;
    case TYRANT_FB_SMASH:
        actor->routine.b.b2 += em_util_step_anim_move_xz(actor, 2, 0xF, 0);
        break;
    case TYRANT_FB_WAIT_WALK_2:
        if (actor->script_trigger != 6) {
            break;
        }
        actor->routine.b.b2++;
    case TYRANT_FB_WALK_2:
        em_util_step_anim_move_xz(actor, 1, 0xF, 0);
        if (actor->script_trigger == 3) {
            actor->anim_state.w = 0x01000700;
            actor->routine.b.b2++;
        }
        break;
    case TYRANT_FB_GRAB:
        actor->anim_state.b.b0 = 1;
        actor_extract_anim_root_delta(actor, actor->scene_anim_a, actor->scene_anim_b, 0);
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, actor->scene_anim_a, actor->scene_anim_b, 0x200);
        actor_apply_local_vel_xz(actor, 0);
    case TYRANT_FB_WAIT_TURN:
        if (actor->script_trigger == 4) {
            actor->anim_state.w = 0x01000000;
            actor->rot_y += 0x800;
            actor->routine.b.b2++;
            skelanim_step_euler_keyframe(actor, actor->scene_anim_a, actor->scene_anim_b, 0x1000);
        }
        break;
    case TYRANT_FB_WALK_3:
        em_util_step_anim_move_xz(actor, 1, 0xF, 0);
        if (actor->script_trigger != 5) {
            break;
        }
        actor->anim_state.w = 0x04000000;
        actor->routine.b.b2++;
    case TYRANT_FB_FALL_BACK:
        actor->anim_state.b.b0 = 4;
        actor_extract_anim_root_delta(actor, actor->scene_anim_a, actor->scene_anim_b, 0);
        if (skelanim_step_euler_keyframe(actor, actor->scene_anim_a, actor->scene_anim_b, 0x1000) != 0) {
            actor->anim_state.w = 0x000A0000;
            actor_extract_anim_root_delta(actor, actor->scene_anim_a, actor->scene_anim_b, 0);
            actor->routine.b.b2++;
        } else {
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    case TYRANT_FB_ROTATE:
        actor->rot_y += 0x400;
        actor->routine.b.b2++;
    case TYRANT_FB_FALL_END:
        actor->anim_state.b.b0 = 0;
        actor_extract_anim_root_delta(actor, actor->scene_anim_a, actor->scene_anim_b, 0);
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, actor->scene_anim_a, actor->scene_anim_b, 0x1000);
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
            actor->anim_state.b.b1 = 0x1A;
            actor->anim_state.b.b0 = 0x10;
            actor_extract_anim_root_delta(actor, anim_data, bone_data, 0);
            actor->routine.b.b2 += 1;
scene_move_step:
            actor->anim_state.b.b0 = 0x10;
            actor->routine.b.b2 += em_util_step_anim_move_xz(actor, 0x10, 7, 0);
            return;
        }
        return;
    case TYRANT_WALL_BURST:
        goto scene_move_step;
    case TYRANT_WALL_DONE:
        actor->routine.w = 0x01010000;
        actor->be_flg &= ~8;
        actor->type_flags &= 0xBFFF;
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

    p234 = (TyrantHandParts *)actor->parts;
    ang = actor_atan2_xz(actor->pos_x, actor->pos_z, ((TyrantFinisherGameState *)g_game_state)->pl_pos_x, ((TyrantFinisherGameState *)g_game_state)->pl_pos_z);
    if (actor_same_facing_hemi((s32 *)g_player_actor, actor) & 0xFF) {
        align_ofs.x = 0x640;
        align_ofs.z = 0x12C;
    } else {
        align_ofs.x = 0x7D0;
        align_ofs.z = 0x10E;
        em_util_approach_s32(&actor->pos_y, ((TyrantFinisherGameState *)g_game_state)->pl_pos_y + 0x82, 1);
    }

    switch (actor->routine_2) {
    case TYRANT_FINISH_INIT:
        actor->state_timer = 0;
        actor->be_flg |= 0xA;
        actor->routine_2++;
    case TYRANT_FINISH_ALIGN:
        actor->anim_state = 2;
        actor->routine_2 += em_util_step_anim_move_xz(actor, 2, 3, 0);
        camutil_rotate_vec_y(actor->rot_y, &align_ofs, &align_ofs);
        target_pos.x = actor->pos_x + align_ofs.x;
        target_pos.z = actor->pos_z + align_ofs.z;
        em_util_move_toward_xz(&g_player_pos, &target_pos, 0x12C);
        actor_turn_toward_yaw(actor, ang + 0x60, 0x30);
        if (++actor->state_timer >= 7) {
            actor->anim_frame = 9;
            actor->routine_2++;
        }
        break;
    case TYRANT_FINISH_CRUSH:
        actor->anim_state = 0xC;
        actor->routine_2 += em_util_step_anim_primary(actor, 0xC, 3, 0);
        if (actor->anim_frame == 0x3F) {
            actor->routine_2++;
        }
        camutil_rotate_vec_y(actor->rot_y, &align_ofs, &align_ofs);
        target_pos.x = actor->pos_x + align_ofs.x;
        target_pos.z = actor->pos_z + align_ofs.z;
        em_util_move_toward_xz(&g_player_pos, &target_pos, 0xFA);
        if (actor->anim_frame == 0x32) {
            hand_pos.x = p234->hand_x;
            hand_pos.y = p234->hand_y;
            hand_pos.z = p234->hand_z;
            esp_spawn_basic(0x2800, 0, &k_gte_identity_mtx, &hand_pos);
        }
        if (actor->anim_frame == 0x2D) {
            pad_rumble_add_small(4, 0);
            pad_rumble_add_large(0xA, 0xFF, 0);
            pad_rumble_add_ramp(8, 0xFF, 0x28, 0xA);
            pad_rumble_add_small(3, 0x2E);
            pad_rumble_add_ramp(0x10, 0xC8, 0x5A, 0x2E);
            pad_rumble_add_ramp(0x28, 0x64, 0x28, 0x3E);
        }
        break;
    case TYRANT_FINISH_HOLD:
        actor_turn_toward_yaw(actor, ang + 0x60, 0x30);
        actor->routine_2 += em_util_step_anim_primary(actor, 0xD, 3, 0);
        if (actor->anim_frame == 0x95) {
            actor->anim_frame = 0x74;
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
        actor->disp_flags |= 0x80;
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

    TyrantPlayerDeathWork *target = player->attacker;
    s32 flag = (u8)actor_same_facing_hemi(player, target);

    switch (player->routine.b.b2) {
    case TYRANT_PLDEATH_INIT:
        player->routine.b.b2 = 1;
        player->state_timer = 0;
        player->anim_state.w = (((player->routine.b.b1 & 1) + 3) << 24) + 0x300;
        player->be_flg |= 0xA;
        sndmgr_queue_sfx_3d(((flag + 1) << 16) | 0x04000001, &player->pos_x);
        player->sub_flags |= 0x12;
    case TYRANT_PLDEATH_FALL:
        if (flag != 0) {
            tyrant_turn_away_from(player, target->pos_x, target->pos_z, 0x40);
        } else {
            actor_turn_toward_xz(player, target->pos_x, target->pos_z, 0x40);
        }
        if (player->anim_state.b.b1 < 6 || ((TyrantPlayerDeathGameState *)g_game_state)->frame_toggle != 0) {
            skelanim_step_euler_keyframe(player, anim_data, bone_data, 0x400);
        }
        if (player->anim_state.b.b1 == 0x1A) {
            player->routine.b.b2++;
        }
        break;
    case TYRANT_PLDEATH_GRAB_START:
        sndmgr_queue_sfx_3d(((flag + 1) << 16) | 0x04000001, &player->pos_x);
        player->anim_state.w = 0x00100300;
        player->routine.b.b2++;
    case TYRANT_PLDEATH_LIFT:
        if (flag != 0) {
            tyrant_turn_away_from(player, target->pos_x, target->pos_z, 0x10);
        } else {
            actor_turn_toward_xz(player, target->pos_x, target->pos_z, 0x10);
        }
        player->routine.b.b2 += skelanim_step_euler_keyframe(player, player->grab_anim_a, player->grab_anim_b, 0x400);
        break;
    case TYRANT_PLDEATH_HOLD:
        if (++player->state_timer >= 0x24) {
            player->routine.b.b2++;
        }
        break;
    case TYRANT_PLDEATH_DROP_START:
        sndmgr_queue_sfx_3d(((flag + 1) << 16) | 0x04000001, &player->pos_x);
        player->anim_state.w = 0x05000300;
        player->routine.b.b2++;
    case TYRANT_PLDEATH_DROP_PLAY:
        player->routine.b.b2 += skelanim_step_euler_keyframe(player, player->grab_anim_a, player->grab_anim_b, 0x400);
        if (player->anim_state.b.b1 == 0xC) {
            player->routine.b.b2++;
        }
        break;
    }
}

void tyrant_select_damage_react(TyrantActor *actor) {
    s8 val;

    if (actor->hp < 0x4E20) {
        val = 3;
    } else if (tyrant_roll_flinch_bag(4, (u32 *)&g_tyrant_flinch_bag_rem, (u32 *)&g_tyrant_flinch_bag_bits) == 0) {
        val = 4;
    } else if (actor->damage_flags & 0x20) {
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
    if (weapon_id != 0xFF) {
        actor->hit_weapon_id = weapon_id;
        tyrant_spawn_weapon_hit_fx(actor);
        actor->routine.b.b1 = 0xFFU;
        tyrant_select_damage_react(actor);
    }
    k_tyrant_damage_react_tbl[actor->hit_zone](actor, anim_data, bone_data);
}

void tyrant_damage_flinch_light(TyrantActor *actor) {

    u8 step;

    step = actor->routine.b.b3;
    switch (step) {
    case TYRANT_FLINCH_LT_INIT:
        actor->routine.b.b3 = 1U;
        actor->state_timer = (s16)(actor_rand_u8() & 1);
    case TYRANT_FLINCH_LT_PLAY:
        actor->routine.b.b3 += em_util_step_anim_move_xz(actor, actor->state_timer + 4, 0xF, 0);
        actor_turn_toward_xz(actor, ((TyrantFlinchGameState *)g_game_state)->pl_pos_x, ((TyrantFlinchGameState *)g_game_state)->pl_pos_z, 8);
        return;
    case TYRANT_FLINCH_LT_DONE:
        actor->routine.w = 0x01010000;
        return;
    }
}

void tyrant_damage_flinch_heavy(TyrantActor *actor) {

    u8 step;

    step = actor->routine.b.b3;
    switch (step) {
    case TYRANT_FLINCH_HV_PLAY:
        actor->routine.b.b3 += em_util_step_anim_move_xz(actor, 9, 0xF, 0);
        return;
    case TYRANT_FLINCH_HV_DONE:
        actor->routine.w = 0x01010000;
        return;
    }
}

void tyrant_damage_kneel_down(TyrantActor *actor) {

    switch (actor->routine.b.b3) {
    case TYRANT_KNEEL_INIT:
        actor_set_defeated_flag(actor);
        actor->script_trigger.s = 0;
        actor->hit_cooldown |= 0x80;
        actor->type_flags |= 0x4000;
        actor->routine.b.b3 += 1;
    case TYRANT_KNEEL_FALL:
        actor->routine.b.b3 += em_util_step_anim_move_xz(actor, 0xA, 0xF, 0);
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
        em_util_step_anim_primary(actor, 0xB, 0, 0);
        if (actor->script_trigger.s != 0) {
            actor->routine.b.b3 += 1;
        }
        break;
    case TYRANT_KNEEL_RISE_PLAY:
        actor->routine.b.b3 += em_util_step_anim_primary(actor, 0xB, 0, 0);
        break;
    case TYRANT_KNEEL_DONE:
        break;
    }
}

void tyrant_damage_ignore(TyrantActor *actor) {

    actor->routine.w = actor->saved_routine;
    if (actor->routine.b.b0 == 1) {
        k_tyrant_move_exec_tbl[actor->routine.b.b1]();
        return;
    }
    actor->routine.w = 0x01010000;
}

void tyrant_select_death_react(TyrantActor *actor) {
    actor->hit_zone = 0;
}

s32 tyrant_die(TyrantActor *actor, s32 anim_data, s32 bone_data) {
    if (actor->routine.b.b1 != 0xFF) {
        actor->routine.b.b1 = 0xFFU;
        tyrant_select_death_react(actor);
    }
    return k_tyrant_death_grab_tbl[actor->hit_zone](actor, anim_data, bone_data);
}

void tyrant_player_grab_update(TyrantActor *player) {
    k_tyrant_death_grab_tbl[player->routine.b.b1]();
}

void tyrant_player_knockback_front(TyrantActor *player) {

    s32 r;

    switch (player->routine.b.b2) {
    case TYRANT_KB_FRONT_INIT:
        sndmgr_queue_sfx_3d(0x04010001, &player->pos_x);
        player->anim_state.w = 0x02000300;
        player->routine.b.b2 = 1;
        player->vel_x = -0x258;
        player->vel_y = 0;
        player->vel_z = 0;
        player->hit_cooldown |= 0x80;
        player->sub_flags |= 0x12;
    case TYRANT_KB_FRONT_FLY:
        if (player->anim_state.b.b2 == 0) {
            player->routine.b.b2 = 2;
        }
        actor_apply_local_vel_xz(player, 0);
        skelanim_step_euler_keyframe(player, player->grab_anim_a, player->grab_anim_b, 0x400);
        player->vel_x += 0x70;
        break;
    case TYRANT_KB_FRONT_SLIDE_INIT:
        player->anim_state.w = 0x03000300;
        player->routine.b.b2 = 3;
    case TYRANT_KB_FRONT_SLIDE:
        actor_apply_local_vel_xz(player, 0);
        r = skelanim_step_euler_keyframe(player, player->grab_anim_a, player->grab_anim_b, 0x400);
        r += skelanim_step_euler_keyframe(player, player->grab_anim_a, player->grab_anim_b, 0x400);
        player->routine.b.b2 += r;
        player->vel_x += 0xF;
        if (player->vel_x > 0) {
            player->vel_x = 0;
        }
        break;
    case TYRANT_KB_FRONT_RECOVER:
        player->routine.w = 0x01000000;
        player->hit_cooldown = 0;
        player->sub_flags &= 0xED;
        break;
    }
}

void tyrant_player_knockback_back(TyrantActor *player) {

    s32 anim_done;
    u8 step;

    step = player->routine.b.b2;
    switch (step) {
    case TYRANT_KB_BACK_INIT:
        sndmgr_queue_sfx_3d(0x04020001, &player->pos_x);
        player->anim_state.w = 0x04000300;
        player->routine.b.b2 = 1U;
        player->vel_x = 0x1F4;
        player->vel_y = 0;
        player->vel_z = 0;
        player->hit_cooldown |= 0x80;
        player->sub_flags |= 0x12;
    case TYRANT_KB_BACK_FLY:
        actor_apply_local_vel_xz(player, 0);
        player->routine.b.b2 += skelanim_step_euler_keyframe(player, player->grab_anim_a, player->grab_anim_b, 0x400);
        if (player->anim_state.b.b2 != 0) {
            player->vel_x -= 0x1E;
        } else {
            player->vel_x -= 0x3C;
        }
        if (player->vel_x < 0) {
            player->vel_x = 0;
        }
        return;
    case TYRANT_KB_BACK_LAND:
    case TYRANT_KB_BACK_LAND_ALT:
        player->anim_state.w = 0x01000300;
        player->routine.b.b2 = 5U;
        player->hit_cooldown = 0U;
    case TYRANT_KB_BACK_ROLL:
        anim_done = skelanim_step_euler_keyframe(player, player->grab_anim_a, player->grab_anim_b, 0x400);
        anim_done += skelanim_step_euler_keyframe(player, player->grab_anim_a, player->grab_anim_b, 0x400);
        if (anim_done != 0) {
            player->routine.b.b2 = 6U;
            player->anim_state.w = 0x06000300;
        }
        return;
    case TYRANT_KB_BACK_GETUP:
        if (skelanim_step_euler_keyframe(player, player->anim_data_ptr, player->bone_data_ptr, 0x10400) != 0) {
            player->routine.w = 0x01000000;
            player->hit_cooldown = 0U;
            player->sub_flags &= 0xED;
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
