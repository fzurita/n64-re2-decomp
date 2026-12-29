/* Merged Pure-C TU: ovl33/ovl33_mod_02 (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum G5TentacleAnchorStep {
    G5_TENT_ANCHOR_INIT        = 0,
    G5_TENT_ANCHOR_EXTEND_INIT = 1,
    G5_TENT_ANCHOR_EXTEND      = 2,
    G5_TENT_ANCHOR_IMPACT_INIT = 3,
    G5_TENT_ANCHOR_IMPACT      = 4,
    G5_TENT_ANCHOR_HOLD        = 5,
    G5_TENT_ANCHOR_PULL_SHAKE  = 6,
    G5_TENT_ANCHOR_PULL_DONE   = 7,
    G5_TENT_ANCHOR_RETRACT     = 8,
    G5_TENT_ANCHOR_DONE        = 9
} G5TentacleAnchorStep;

typedef enum G5TentacleBraceStep {
    G5_TENT_BRACE_INIT          = 0,
    G5_TENT_BRACE_GROW          = 1,
    G5_TENT_BRACE_EXTEND        = 2,
    G5_TENT_BRACE_SWING         = 3,
    G5_TENT_BRACE_IMPACT_INIT   = 4,
    G5_TENT_BRACE_IMPACT_SETTLE = 5,
    G5_TENT_BRACE_HOLD          = 6,
    G5_TENT_BRACE_PULL_SHAKE    = 7,
    G5_TENT_BRACE_RETRACT       = 9
} G5TentacleBraceStep;

typedef enum G5TentacleSwayStep {
    G5_TENT_SWAY_INIT       = 0,
    G5_TENT_SWAY_GROW_A     = 1,
    G5_TENT_SWAY_GROW_B     = 2,
    G5_TENT_SWAY_IDLE       = 3,
    G5_TENT_SWAY_FLICK_INIT = 4,
    G5_TENT_SWAY_FLICK      = 5
} G5TentacleSwayStep;

typedef enum G5TentacleWallPullStep {
    G5_TENT_WPULL_INIT          = 0,
    G5_TENT_WPULL_GROW          = 1,
    G5_TENT_WPULL_EXTEND        = 2,
    G5_TENT_WPULL_SWING         = 3,
    G5_TENT_WPULL_IMPACT_INIT   = 4,
    G5_TENT_WPULL_IMPACT_SETTLE = 5,
    G5_TENT_WPULL_ANCHOR_HOLD   = 6,
    G5_TENT_WPULL_PULL_SHAKE    = 7,
    G5_TENT_WPULL_PULL_STRETCH  = 8,
    G5_TENT_WPULL_RELEASE       = 9,
    G5_TENT_WPULL_RETRACT       = 10
} G5TentacleWallPullStep;

typedef enum G5TentacleSweepStep {
    G5_TENT_SWEEP_INIT         = 0,
    G5_TENT_SWEEP_GROW         = 1,
    G5_TENT_SWEEP_STRIKE       = 2,
    G5_TENT_SWEEP_RETRACT_INIT = 3,
    G5_TENT_SWEEP_RETRACT      = 4
} G5TentacleSweepStep;

typedef enum G5TentacleSmashStep {
    G5_TENT_SMASH_INIT         = 0,
    G5_TENT_SMASH_TRACK_GROW   = 1,
    G5_TENT_SMASH_WINDUP       = 2,
    G5_TENT_SMASH_STRIKE       = 3,
    G5_TENT_SMASH_RETRACT_INIT = 4,
    G5_TENT_SMASH_RETRACT      = 5
} G5TentacleSmashStep;

typedef enum G5TentacleDeathStep {
    G5_TENT_DEATH_INIT        = 0,
    G5_TENT_DEATH_GROW_A      = 1,
    G5_TENT_DEATH_GROW_B      = 2,
    G5_TENT_DEATH_THRASH      = 3,
    G5_TENT_DEATH_DROP_BOUNCE = 4,
    G5_TENT_DEATH_WRITHE      = 5,
    G5_TENT_DEATH_SHRIVEL     = 6,
    G5_TENT_DEATH_DONE        = 7
} G5TentacleDeathStep;

typedef enum G5TentacleDormantStep {
    G5_TENT_DORMANT_WAIT = 0,
    G5_TENT_DORMANT_WAKE = 1,
    G5_TENT_DORMANT_EXIT = 2
} G5TentacleDormantStep;

typedef enum G5PlKnockbackStep {
    G5_PL_KNOCKBACK_INIT    = 0,
    G5_PL_KNOCKBACK_SLIDE   = 1,
    G5_PL_KNOCKBACK_RECOVER = 2
} G5PlKnockbackStep;

typedef enum G5PlLaunchStep {
    G5_PL_LAUNCH_INIT     = 0,
    G5_PL_LAUNCH_FLY_ANIM = 1,
    G5_PL_LAUNCH_FLY_WAIT = 2,
    G5_PL_LAUNCH_LAND     = 3,
    G5_PL_LAUNCH_DOWN     = 4,
    G5_PL_LAUNCH_STAND_UP = 5
} G5PlLaunchStep;

typedef enum G5PlSlamStep {
    G5_PL_SLAM_INIT      = 0,
    G5_PL_SLAM_KNOCK     = 1,
    G5_PL_SLAM_DOWN_WAIT = 2,
    G5_PL_SLAM_RECOVER   = 3,
    G5_PL_SLAM_STAND_UP  = 4
} G5PlSlamStep;

typedef enum G5TentacleTipVisStep {
    G5_TENT_TIP_VIS_HIDDEN = 0,
    G5_TENT_TIP_VIS_SHOW   = 1,
    G5_TENT_TIP_VIS_HOLD   = 2,
    G5_TENT_TIP_VIS_HIDE   = 3
} G5TentacleTipVisStep;

typedef struct {
    u32 flags;
    u8 pad04[0x120];
    s16 scale_x;
} G5TentaclePartScale;
typedef struct {
    u32 flags;
    union {
        u32 w;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x17E];
    u32 anim_cmd;
    u8 pad1EC[0x8];
    s16 timer;
    u8 pad1F6[0x3E];
    G5TentaclePartScale *parts;
    u8 pad238[0x7C];
    u8 tentacle_idx;
    u8 active_flag;
    u8 pad2B6[0x8];
    u8 shake_timer;
} G5AnchorThrustActor;
typedef struct {
    u8 b[4];
} G5AnchorAnimIdTable;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad00[6];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
} G5SlamInitRotEntry;
typedef struct {
    u32 flags;
    u8 pad04[0x4A];
    u16 pos_x_lo;
    u8 pad50[2];
    s16 pos_y_lo;
    u8 pad54[2];
    s16 pos_z_lo;
    u8 pad58[4];
    s16 rot_z;
    u8 pad5E[0xC6];
    s16 scale_x;
    u8 pad126[0x52];
} G5BraceSlamPart;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    u16 rot_x;
    u16 rot_y;
    s16 rot_z;
    u8 pad6A[0x17E];
    s32 anim_cmd;
    u8 pad1EC[8];
    s16 timer;
    s16 rot_speed;
    u8 pad1F8[0xE];
    s8 phase_cnt;
    u8 pad207[0x2D];
    G5BraceSlamPart *parts;
    u8 pad238[0x4C];
    s32 active_flg;
    u8 pad288[0x2C];
    u8 tentacle_idx;
    s8 active_flag;
    s16 anchor_dx;
    u16 saved_scale;
    u16 anchor_x_base;
    u8 pad2BC[2];
    s8 shake_timer;
} G5BraceSlamActor;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x5D];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x17E];
    u32 anim_cmd;
    u8 pad1EC[8];
    s16 timer;
    u8 pad1F6[0x3E];
    G5TentaclePartScale *parts;
    u8 pad238[0x7C];
    u8 tentacle_idx;
    s8 active_flag;
} G5SwayFlickActor;
typedef struct {
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s16 pad[3];
} G5SwayInitRotEntry;
typedef struct {
    u32 flags;
    u8 pad_04[0x34];
    u8 mtx[0x14];
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_x;
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_y;
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_z;
    u8 pad_58[4];
    union {
        u16 u;
        s16 s;
    } rot_z;
    u8 pad_5E[2];
    s32 tint_color;
    u8 pad_64[0x68];
    u32 rgba_color;
    u8 pad_D0[0x54];
    union {
        u16 u;
        s16 s;
    } scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad_12A[0x4E];
} G5TentacleSegment;

typedef struct {
    u8 pad_00[0x2C4];
    u8 tentacle_mask;
} G5BossOwner;

typedef struct {
    u32 flags;
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    u8 pad_08[0x20];
    union {
        s32 w;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x30];
    union {
        u16 u;
        s16 s;
    } rot_x;
    union {
        u16 u;
        s16 s;
    } rot_y;
    union {
        u16 u;
        s16 s;
    } rot_z;
    u8 pad_6A[0x17E];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            u8 blend;
            u8 flag;
        } b;
    } anim;
    u8 pad_1EC[8];
    union {
        u16 u;
        s16 s;
    } timer;
    union {
        u16 u;
        s16 s;
    } rot_speed;
    u8 pad_1F8[0xE];
    union {
        u8 u;
        s8 s;
    } phase_cnt;
    s8 hit_flag;
    u8 pad_208[0x1C];
    s32 motion_ptr_a;
    s32 motion_ptr_b;
    u8 pad_22C[8];
    G5TentacleSegment *parts;
    u8 pad_238[0x7C];
    u8 tentacle_idx;
    s8 active_flag;
    s16 anchor_x;
    union {
        u16 u;
        s16 s;
    } saved_scale;
    u8 pad_2BA[2];
    u16 hit_bits;
    s8 shake_timer;
    s8 shake_dir;
} G5TentacleActor;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} G5WallPullVec3s;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1CA4];
        s32 player_grapple_anim_a;
        s32 player_grapple_anim_b;
        u8 pad1CAC[0x24];
        u8 *player_grabber_actor;
        u8 pad1CD4[0x1B];
        u8 player_invuln_flg;
        u8 pad1CF0[0x50];
        u8 *boss_actor;
    } game_block;
} G5WallPullGameState;
typedef struct {
    u32 flags;
    u8 pad4[0x120];
    s16 scale_x;
} G5LowSweepPart;
typedef struct {
    u8 pad0[4];
    s32 state_word;
    u8 pad8[0x5C];
    s16 rot_x;
    s16 rot_y;
    u16 rot_z;
    u8 pad6A[0x17E];
    s32 anim_cmd;
    u8 pad1EC[0x48];
    G5LowSweepPart *parts;
    u8 pad238[0x7C];
    u8 tentacle_idx;
    u8 pad2B5[0xF];
    u8 tentacle_mask;
} G5LowSweepActor;
typedef struct {
    u8 pad0[6];
    u8 step;
} G5StepHeader;
typedef struct {
    u8 pad0[0x19D40];
    G5LowSweepActor *boss_actor;
} G5LowSweepGameState;
typedef struct {
    s16 anim_id;
    u16 init_rot_z;
    s16 param_4;
} G5SmashParamEntry;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 player_pos_x;
        s32 pad1AAC;
        s32 player_pos_z;
        u8 pad1AB4[0x1BE];
        s16 player_knock_state;
        u8 pad1C74[0x30];
        s32 player_grapple_anim_a;
        s32 player_grapple_anim_b;
        u8 pad1CAC[0x24];
        void *player_grabber_actor;
        u8 pad1CD4[0x1B];
        u8 player_invuln_flg;
        u8 pad1CF0[0x50];
        u8 *boss_actor;
    } game_block;
} G5TrackSmashGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} G5DeathThrashVec3s;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1D38];
        u32 *enemy_slots[16];
    } game_block;
} G5DeathThrashGameState;
typedef struct {
    u32 flags;
    u32 state_word;
    u8 pad08[0x5C];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x17E];
    s32 anim_cmd;
    u8 pad1EC[0x48];
    void *parts;
    u8 pad238[0x38];
    u16 trigger_flags;
    u8 pad272[0x42];
    u8 tentacle_idx;
    s8 active_flag;
} G5DormantPoseActor;
typedef struct {
    u8 pad00[0x124];
    s16 scale_x;
} G5DormantPartScale;
typedef struct {
    u8 pad00[0x19D38];
    u32 *enemy_slots[32];
} G5DormantGameState;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x4];
    u8 state_word;
    u8 routine_1;
    u8 step;
    u8 sub_step;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x170];
    s32 anim_ptr_a;
    u8 pad1A8[0x38];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_cmd;
    u8 pad1EC[0x2C];
    s32 anim_ptr_b;
    u8 pad21C[0x40];
    u8 room_flags;
    u8 pad25D[0x12];
    u8 invuln_timer;
} G5PlayerHitTemplateActor;
typedef struct {
    u8 pad0[0x4];
    u32 state_word;
    u8 pad8[0x20];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } pos_x;
    s32 pos_y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } pos_z;
} G5PlayerHitPosHeader;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } x;
    s32 y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x170];
    s32 anim_ptr_a;
    u8 pad1A8[0x38];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_cmd;
    u8 pad1EC[0x2C];
    s32 anim_ptr_b;
    u8 pad21C[0x40];
    u8 room_flags;
    u8 pad25D[0x12];
    u8 invuln_timer;
} G5PlayerKnockbackActor;
typedef struct {
    u8 pad0[0x19D40];
    G5PlayerKnockbackActor *boss_actor;
} G5PlayerKnockbackGameState;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x178];
    s32 anim_ptr_a;
    u8 pad1A8[4];
    u32 move_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_cmd;
    u8 pad1EC[0x1A];
    s8 phase_cnt;
    u8 pad207[0x11];
    s32 anim_ptr_b;
    u8 pad21C[0x40];
    s8 room_flags;
    u8 pad25D[0x12];
    u8 invuln_timer;
} G5PlayerLaunchActor;
typedef struct {
    u8 pad00[0x19A5C];
    u32 event_flags;
} G5PlayerLaunchGameState;
typedef struct {
    u8 pad00[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
} G5BossPosRef;
typedef struct {
    u8 pad00[0x19A5C];
    u32 event_flags;
    u8 pad19A60[0x2E0];
    G5BossPosRef *boss_actor;
} G5PlayerSlamAGameState;
typedef struct {
    u32 flags;
    s32 state_word;
    u8 pad08[0x20];
    union {
        s32 w;
        struct { s16 hi, lo; } s;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct { s16 hi, lo; } s;
    } pos_z;
    u8 pad34[0x170];
    s32 anim_ptr_a;
    u8 pad1A8[0x38];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_cmd;
    u8 pad1EC[8];
    s16 timer;
    u8 pad1F6[0x22];
    s32 anim_ptr_b;
    u8 pad21C[0x40];
    u8 room_flags;
    u8 pad25D[0x12];
    u8 invuln_timer;
} G5PlayerSlamHeader;
typedef struct {
    u32 flags;
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x170];
    s32 anim_ptr_a;
    u8 pad1A8[0x38];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_cmd;
    u8 pad1EC[8];
    s16 timer;
    u8 pad1F6[0x22];
    s32 anim_ptr_b;
    u8 pad21C[0x40];
    u8 room_flags;
    u8 pad25D[0x12];
    u8 invuln_timer;
} G5PlayerSlamAActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} G5PlayerSlamBVec3s;
typedef struct {
    u8 pad00[0x28];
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
} G5BossPosSplitRef;
typedef struct {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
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
    u8 pad34[0x170];
    s32 anim_ptr_a;
    u8 pad1A8[0x38];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 pad1E6;
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } bytes;
    } anim_cmd;
    u8 pad1EC[8];
    s16 timer;
    u8 pad1F6[0x22];
    s32 anim_ptr_b;
    u8 pad21C[0x40];
    u8 room_flags;
    u8 pad25D[0x12];
    u8 invuln_timer;
} G5PlayerSlamBActor;
typedef struct {
    u8 pad0[0x19A5C];
    u32 event_flags;
    u8 pad19A60[0x2E0];
    G5BossPosSplitRef *boss_actor;
} G5PlayerSlamBGameState;
typedef struct {
    u8 pad[0x1E4];
    s32 morph_refresh_step;
} G5GfxCameraState;
typedef struct { u8 pad0[0x2E]; s16 pos_y_lo; u8 pad30[2]; u16 pos_z_lo; u8 pad34[0x30]; u16 rot_x; } G5PitchTurnActor;
typedef struct {
    u8 pad0[0x4C];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} G5HitboxPartPos;
typedef union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } h;
} G5PosWord;
typedef struct {
    u8 pad0[0xD];
    u8 col_slot;
    u8 padE[0x112];
    G5PosWord col_cyl0_x;
    G5PosWord col_cyl0_y;
    G5PosWord col_cyl0_z;
    u8 pad12C[0x14];
    G5PosWord col_cyl1_x;
    G5PosWord col_cyl1_y;
    G5PosWord col_cyl1_z;
    u8 pad14C[0x14];
    s32 col_cyl2_x;
    s32 col_cyl2_y;
    s32 col_cyl2_z;
    u8 pad16C[0x14];
    s32 col_cyl3_x;
    s32 col_cyl3_y;
    s32 col_cyl3_z;
    u8 pad18C[0xA8];
    G5HitboxPartPos *parts;
    u8 pad238[0x84];
    u16 hit_bits;
} G5BaseHitboxActor;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} G5Vec3s;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} G5TipHitboxVec3s;
typedef struct {
    u8 pad0[0x19D38];
    void *enemy_slots[8];
} G5TipHitboxGameState;
typedef struct {
    u32 w[8];
} G5RawMatrix32;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} G5CloneVec3s;
typedef struct {
    u32 flags;
    u32 state_word;
    u8 actor_id;
    u8 actor_type;
    u8 pad0A[2];
    s8 slot_idx;
    u8 pad0D[7];
    u16 m[3][3];
    u8 pad26[2];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u16 init_pos_x;
    u16 init_pos_y;
    u16 init_pos_z;
    u8 pad3A[0x2A];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[2];
    u32 tint_color;
    s32 model_hdr;
    u8 pad74[0x50];
    s32 mesh_ptr;
    u8 padC8[4];
    s32 prim_ptr;
    u8 padD0[0xC];
    u32 rgba_color;
    u8 padE0[0x40];
    G5RawMatrix32 col_cyl0_mtx;
    G5RawMatrix32 col_cyl1_mtx;
    G5RawMatrix32 col_cyl2_mtx;
    u8 pad180[0x20];
    u8 tex_page_base;
    u8 clut_base;
    u8 floor_idx;
    u8 pad1A3;
    s32 anim_ptr_a;
    u8 pad1A8[2];
    u16 attr_flags;
    u8 pad1AC[0xC];
    G5RawMatrix32 aux_mtx;
    G5CloneVec3s aux_vec;
    u8 pad1E0[6];
    s8 vel_pad;
    u8 pad1E7[5];
    s8 anim_slot_id;
    u8 pad1ED[3];
    s16 sight_flags;
    u8 pad1F2[2];
    s16 timer;
    s16 rot_speed;
    u8 pad1F8[0x1A];
    u16 body_radius;
    u8 pad214[4];
    s32 anim_ptr_b;
    s32 main_anim_a;
    s32 main_anim_b;
    s32 sub_anim_a;
    s32 sub_anim_b;
    s32 extra_anim_a;
    s32 extra_anim_b;
    u8 pad234[0x24];
    s32 model_data_ptr;
    u8 pad25C[2];
    u16 ground_y;
    u8 pad260[8];
    s16 ofs_y;
    u8 part_count;
    u8 tex_variant;
    s16 ofs_z;
    u8 pad26E;
    s8 invuln_timer;
    s16 trigger_flags;
    s16 ext_param_0;
    s16 ext_param_1;
    s16 ext_param_2;
    s16 scale_x_init;
    s16 scale_y_init;
    u8 pad27C[4];
    s32 ext_work_0;
    s32 active_flg;
    u8 pad288[0x18];
    s32 user_ptr_0;
    s32 user_ptr_1;
    u8 pad2A8[0x58];
} G5TipHitboxCloneActor;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x284];
        G5TipHitboxCloneActor *em_pool_cursor;
        u8 pad288[4];
        G5TipHitboxCloneActor **em_slot_end;
        u8 pad290[0x17E6];
        u8 em_spawn_count;
    } game_block;
    u8 pad19A77[0x2C8];
    G5TipHitboxCloneActor *enemy_slots[32];
} G5SpawnHitboxGameState;
typedef struct {
    u8 pad0[0x2B4];
    u8 tentacle_idx;
    u8 pad1[9];
    u8 shake_timer;
    u8 rumble_mask;
} G5RumbleActor;
typedef struct {
    u8 pad0[0x19D40];
    G5RumbleActor *boss_actor;
} G5RumbleGameState;

extern G5AnchorAnimIdTable k_g5_tentacle_anchor_anim_ids;
extern s32 g_player_actor;
extern s32 g_player_state_word;
extern G5WallPullVec3s k_g5_tentacle_wall_pull_rot_tbl[];
extern u16 k_g5_tentacle_lash_pitch_tbl[];
extern G5SmashParamEntry k_g5_tentacle_smash_param_tbl[];
extern void (*k_g5_tentacle_damage_react_tbl[][9])(void *, s32, s32);
extern s32 k_g5_tentacle_pl_dead_tbl;
extern s32 g_g5_tentacle_skin_joint_0;
extern s32 g_g5_tentacle_skin_joint_1;
extern s32 g_g5_tentacle_skin_joint_2;
extern G5GfxCameraState g_gfx_camera_state;
extern u16 k_gte_identity_rot3x3[3][3];

extern u32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi(void *, void *);
extern s32 actor_turn_toward_xz();
extern void esp_spawn_basic(s32, s32, void *, void *);
extern u32 camutil_bswap32(s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern void actor_apply_local_vel_xz(G5PlayerLaunchActor *, s32);
extern void sndmgr_play_footstep_sfx(s32, s32, G5PlayerSlamBActor *);
extern s32 gte_comp_matrix_asm();
extern s32 skin_alloc_joint_blend_bufs();
extern s32 skin_blend_joint_vertices();
extern s32 skin_submit_scaled_part_dl();
extern s32 mdlutil_clone_model_instance(G5TipHitboxCloneActor *, G5TipHitboxCloneActor *, void *);
extern G5TipHitboxCloneActor *skelanim_assign_part_buffer(G5TipHitboxCloneActor *, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
void g5_tentacle_update_chain_mtx(s32 arg0, s32 arg1);
void g5_tentacle_update_part_rot(s32 arg0, s32 arg1);

void g5_tentacle_anchor_thrust(G5AnchorThrustActor *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, G5AnchorThrustActor *);
    extern s32 skelanim_step_euler_keyframe(G5AnchorThrustActor *, s32, s32, s32);

    s32 pad[2];
    G5AnchorAnimIdTable tbl = k_g5_tentacle_anchor_anim_ids;
    G5TentaclePartScale *p = arg0->parts;

    switch (arg0->routine.b.r2) {
    case G5_TENT_ANCHOR_INIT:
        arg0->anim_cmd = tbl.b[arg0->tentacle_idx] << 24;
        p->flags |= 1;
        if (arg0->tentacle_idx == 1) {
            p->flags |= 0x4000;
            arg0->active_flag = 2;
        }
        arg0->rot_x = 0;
        arg0->rot_y = 0;
        arg0->rot_z = 0;
        p->scale_x = 0;
        break;
    case G5_TENT_ANCHOR_EXTEND_INIT:
        arg0->routine.b.r2 = 2;
        arg0->active_flag = 1;
        sndmgr_queue_actor_sfx(0, arg0);
    case G5_TENT_ANCHOR_EXTEND:
        arg0->routine.b.r2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        p->scale_x += 0x100;
        if (p->scale_x > 0x1000) {
            p->scale_x = 0x1000;
        }
        break;
    case G5_TENT_ANCHOR_IMPACT_INIT:
        arg0->anim_cmd = 0x700;
        arg0->timer = 0;
        arg0->routine.b.r2 = 4;
        sndmgr_queue_actor_sfx(2, arg0);
        arg0->shake_timer = 7;
    case G5_TENT_ANCHOR_IMPACT:
        if (arg0->timer < 5) {
            arg0->pos_x -= arg0->timer * 10;
        }
        if ((u16)(arg0->timer - 6) < 0x1DU) {
            arg0->pos_x += 10;
        }
        if (arg0->timer == 0x24) {
            arg0->routine.b.r2 = 5;
        }
        arg0->timer++;
        break;
    case G5_TENT_ANCHOR_HOLD:
        arg0->timer = 0;
        break;
    case G5_TENT_ANCHOR_PULL_SHAKE:
        if (arg0->timer < 20) {
            arg0->pos_x -= arg0->timer;
        }
        if ((u16)(arg0->timer - 16) < 0xA4U) {
            arg0->pos_x += (actor_rand_u8() & 0xF) * (1 - ((arg0->timer & 1) << 1));
            arg0->pos_y += (actor_rand_u8() & 0xF) * (1 - ((arg0->timer & 1) << 1));
            arg0->pos_z += (actor_rand_u8() & 0xF) * (1 - ((arg0->timer & 1) << 1));
        }
        if (arg0->timer > 160) {
            arg0->pos_x += 5;
        }
        if (arg0->timer == 180) {
            arg0->routine.b.r2 = 7;
        }
        arg0->timer++;
        break;
    case G5_TENT_ANCHOR_PULL_DONE:
        break;
    case G5_TENT_ANCHOR_RETRACT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        p->scale_x -= 0x40;
        if (arg0->tentacle_idx >= 2) {
            arg0->rot_y += 0x10;
        } else {
            arg0->rot_y -= 0x10;
        }
        if (p->scale_x < 0x800) {
            p->scale_x = 0;
            arg0->routine.b.r2 = 9;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        break;
    case G5_TENT_ANCHOR_DONE:
        break;
    }
}

void g5_tentacle_brace_think_noop(void) {

}

void g5_tentacle_brace_slam(G5BraceSlamActor *arg0, s32 arg1, s32 arg2) {
    extern void gte_apply_matrix_sv_asm(void *, SVECTOR *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, G5BraceSlamActor *);
    extern void skelanim_step_euler_keyframe(G5BraceSlamActor *, s32, s32, s32);
    extern G5SlamInitRotEntry k_g5_tentacle_slam_rot_tbl[];

    SVECTOR sv;
    G5BraceSlamPart *parts;

    parts = arg0->parts;
    switch (arg0->step) {
    case G5_TENT_BRACE_INIT:
        arg0->anim_cmd = 0;
        arg0->rot_x = k_g5_tentacle_slam_rot_tbl[arg0->tentacle_idx].rot_x;
        arg0->rot_y = k_g5_tentacle_slam_rot_tbl[arg0->tentacle_idx].rot_y;
        arg0->rot_z = k_g5_tentacle_slam_rot_tbl[arg0->tentacle_idx].rot_z;
        arg0->rot_speed = 0x40;
        arg0->active_flag = 2;
        arg0->phase_cnt = 0;
        arg0->timer = 0;
        arg0->step = 1;
        parts->scale_x = 0;
        parts->flags |= 1;
        arg0->active_flg = 4;
        sndmgr_queue_actor_sfx(0, arg0);
    case G5_TENT_BRACE_GROW:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        parts->scale_x += arg0->timer;
        arg0->timer += 8;
        if (parts->scale_x >= 0xC01) {
            arg0->step = 2;
            arg0->anim_cmd = 0x02001F00;
        }
        arg0->rot_z -= arg0->rot_speed;
        arg0->rot_speed -= 4;
        break;
    case G5_TENT_BRACE_EXTEND:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        parts->scale_x += arg0->timer;
        arg0->timer += 0x10;
        if (parts->scale_x >= 0x1001) {
            parts->scale_x = 0x1000;
            arg0->step = 3;
            sndmgr_queue_actor_sfx(0xF, arg0);
        }
    case G5_TENT_BRACE_SWING:
        arg0->rot_z -= arg0->rot_speed;
        if (arg0->step == 3) {
            arg0->rot_speed -= 4;
        }
        g5_tentacle_update_chain_mtx(arg0, arg0->parts);
        parts = &arg0->parts[3];
        sv.vx = 0x5DC;
        sv.vy = 0;
        sv.vz = 0;
        gte_apply_matrix_sv_asm((u8 *)parts + 0x38, &sv, &sv);
        sv.vy += parts->pos_y_lo;
        sv.vz += parts->pos_z_lo;
        if (sv.vy > 0 && arg0->phase_cnt == 0) {
            arg0->step = 4;
        }
        if (sv.vy < -0x1388 && arg0->phase_cnt == 0) {
            arg0->step = 4;
        }
        if (sv.vz < -0x6978 && arg0->phase_cnt == 0) {
            arg0->step = 4;
        }
        if (sv.vz >= -0x4D57 && arg0->phase_cnt == 0) {
            arg0->step = 4;
        }
        break;
    case G5_TENT_BRACE_IMPACT_INIT:
        arg0->rot_speed = 0x40;
        arg0->timer = 0x3C;
        arg0->step = 5;
        arg0->phase_cnt = 1;
        arg0->active_flag = 1;
        sndmgr_queue_actor_sfx(2, arg0);
        arg0->shake_timer = 7;
    case G5_TENT_BRACE_IMPACT_SETTLE:
        if (--arg0->timer == -1) {
            arg0->step = 6;
            arg0->anim_cmd = 0x3F00;
            arg0->timer = 8;
            arg0->anchor_dx = parts[3].pos_x_lo - parts[0].pos_x_lo;
            arg0->saved_scale = parts[0].scale_x;
            arg0->anchor_x_base = parts[0].pos_x_lo;
        }
        parts[0].rot_z += arg0->rot_speed;
        parts[1].rot_z -= arg0->rot_speed;
        parts[2].rot_z -= arg0->rot_speed;
        parts[3].rot_z -= arg0->rot_speed >> 1;
        arg0->rot_speed -= arg0->phase_cnt * 2;
        if (arg0->rot_speed == 0) {
            arg0->timer = 0;
        }
        g5_tentacle_update_part_rot(arg0, arg0->parts);
        parts = arg0->parts;
        if ((u32)(((arg0->rot_z + parts[0].rot_z + parts[1].rot_z + parts[2].rot_z + parts[3].rot_z) & 0xFFF) - 0x801) < 0x7FFU) {
            parts[0].rot_z -= arg0->rot_speed;
            parts[1].rot_z += arg0->rot_speed;
            parts[2].rot_z += arg0->rot_speed;
            parts[3].rot_z += arg0->rot_speed >> 1;
            g5_tentacle_update_part_rot(arg0, arg0->parts);
            arg0->rot_speed = 0;
            arg0->phase_cnt = 0;
        }
        break;
    case G5_TENT_BRACE_HOLD:
        arg0->timer = 0;
        break;
    case G5_TENT_BRACE_PULL_SHAKE:
        if (arg0->timer < 0xA) {
            parts[0].rot_z -= arg0->timer * 2;
            parts[1].rot_z += arg0->timer * 2;
            parts[2].rot_z += arg0->timer * 2;
            parts[3].rot_z += arg0->timer;
            g5_tentacle_update_part_rot(arg0, arg0->parts);
        }
        if ((u32)((u16)arg0->timer - 8) < 0xA7U) {
            arg0->pos_x += (actor_rand_u8() & 0xF) * (1 - ((arg0->timer & 1) * 2));
            arg0->pos_y += (actor_rand_u8() & 0xF) * (1 - ((arg0->timer & 1) * 2));
            arg0->pos_z += (actor_rand_u8() & 0xF) * (1 - ((arg0->timer & 1) * 2));
        }
        if (arg0->timer >= 0xA6) {
            parts[0].rot_z += 4;
            parts[1].rot_z -= 4;
            parts[2].rot_z -= 4;
            parts[3].rot_z -= 2;
            g5_tentacle_update_part_rot(arg0, arg0->parts);
        }
        if (arg0->timer == 0xB4) {
            arg0->step = 8;
        }
        arg0->timer++;
        break;
    case G5_TENT_BRACE_RETRACT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        parts->scale_x -= arg0->timer;
        arg0->timer += 4;
        arg0->rot_z += 8;
        if (parts->scale_x < 0) {
            parts->scale_x = 0;
            arg0->step = 0xA;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        break;
    }
}

void g5_tentacle_sway_think_noop(void) {

}

void g5_tentacle_sway_flick(G5SwayFlickActor *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, G5SwayFlickActor *);
    extern s32 skelanim_step_euler_keyframe(G5SwayFlickActor *, s32, s32, s32);
    extern G5SwayInitRotEntry k_g5_tentacle_slam_rot_tbl[];

    G5TentaclePartScale *p;
    u8 r1;
    u8 r2;

    p = arg0->parts;
    switch (arg0->step) {
        case G5_TENT_SWAY_INIT:
            p = arg0->parts;
            arg0->anim_cmd = 0;
            arg0->step = 1;
            p->flags |= 1;
            arg0->rot_x = k_g5_tentacle_slam_rot_tbl[arg0->tentacle_idx].rot_x;
            arg0->rot_y = k_g5_tentacle_slam_rot_tbl[arg0->tentacle_idx].rot_y;
            arg0->rot_z = k_g5_tentacle_slam_rot_tbl[arg0->tentacle_idx].rot_z;
            arg0->active_flag = 0;
            sndmgr_queue_actor_sfx(0, arg0);
        case G5_TENT_SWAY_GROW_A:
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
            p->scale_x += 0x40;
            if (p->scale_x > 0x800) {
                arg0->step = 2;
                arg0->anim_cmd = (((u8)(arg0->tentacle_idx % 3) + 9) << 24) + 0x1F00;
            }
            break;
        case G5_TENT_SWAY_GROW_B:
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
            p->scale_x += 0x40;
            if (p->scale_x > 0x1000) {
                p->scale_x = 0x1000;
                arg0->step = 3;
                arg0->timer = (actor_rand_u8() & 0xF) + 30;
            }
            break;
        case G5_TENT_SWAY_IDLE:
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
            arg0->timer--;
            if (arg0->timer == -1) {
                r1 = actor_rand_u8();
                r2 = actor_rand_u8();
                arg0->anim_cmd = (((u8)(r1 % 3) + 9) << 24) + ((u8)(r2 % 90) << 16) + 0x3F00;
                arg0->timer = (actor_rand_u8() & 0xF) + 60;
            }
            break;
        case G5_TENT_SWAY_FLICK_INIT:
            arg0->step = 5;
            arg0->anim_cmd = (((actor_rand_u8() & 1) + 7) << 24) + 0x1F00;
        case G5_TENT_SWAY_FLICK:
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
                arg0->step = 3;
                arg0->anim_cmd = (((u8)((u8)actor_rand_u8() % 3) + 9) << 24) + 0x3F00;
                arg0->timer = (actor_rand_u8() & 0xF) + 30;
            }
            break;
    }
}

void g5_tentacle_wall_pull_think_noop(void) {

}

void g5_tentacle_wall_pull(G5TentacleActor *arg0, s32 arg1, s32 arg2) {
    extern s32 gte_apply_matrix_sv_asm();
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern G5WallPullGameState g_game_state;

    G5WallPullVec3s sp10;
    G5TentacleSegment *p = arg0->parts;
    s32 val;

    switch (arg0->state.b.step) {
    case G5_TENT_WPULL_INIT: {
        s32 r;
        arg0->anim.word = 0;
        r = (actor_rand_u8() & 3) * 4;
        arg0->rot_x.u = k_g5_tentacle_wall_pull_rot_tbl[arg0->tentacle_idx + r].vx;
        arg0->rot_y.u = k_g5_tentacle_wall_pull_rot_tbl[arg0->tentacle_idx + r].vy;
        arg0->rot_z.u = k_g5_tentacle_wall_pull_rot_tbl[arg0->tentacle_idx + r].vz;
        arg0->rot_speed.u = 0x40;
        arg0->phase_cnt.s = 0;
        arg0->timer.u = 0;
        arg0->active_flag = 0;
        arg0->state.b.step = 1;
        p->scale_x.u = 0;
        p->flags |= 1;
        sndmgr_queue_actor_sfx(0, arg0);
        ((G5BossOwner *)g_game_state.game_block.boss_actor)->tentacle_mask &= ~(1 << (arg0->tentacle_idx + 4));
    }
    case G5_TENT_WPULL_GROW:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x.u += arg0->timer.u;
        arg0->timer.u += 8;
        if (p->scale_x.s >= 0xC01) {
            arg0->state.b.step = 2;
            arg0->anim.word = 0x02001F00;
        }
        arg0->rot_z.u -= arg0->rot_speed.u;
        arg0->rot_speed.u -= 4;
        break;
    case G5_TENT_WPULL_EXTEND:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        p->scale_x.u += arg0->timer.u;
        arg0->timer.u += 0x10;
        if (p->scale_x.s >= 0x1001) {
            p->scale_x.u = 0x1000;
            arg0->state.b.step = 3;
            sndmgr_queue_actor_sfx(0xF, arg0);
        }
    case G5_TENT_WPULL_SWING:
        arg0->rot_z.u -= arg0->rot_speed.u;
        if (arg0->state.b.step == 3) {
            arg0->rot_speed.u -= 4;
        }
        g5_tentacle_update_chain_mtx(arg0, arg0->parts);
        {
            G5TentacleSegment *base = arg0->parts;
            p = &base[3];
            sp10.vx = 0x5DC;
            sp10.vy = 0;
            sp10.vz = 0;
            gte_apply_matrix_sv_asm(base[3].mtx, &sp10, &sp10);
        }
        sp10.vy += p->pos_y.u.lo;
        sp10.vz += p->pos_z.u.lo;
        if (sp10.vy > 0 && arg0->phase_cnt.s == 0) {
            arg0->state.b.step = 4;
        }
        if (sp10.vy < -0x1388 && arg0->phase_cnt.s == 0) {
            arg0->state.b.step = 4;
        }
        if (sp10.vz < -0x6978 && arg0->phase_cnt.s == 0) {
            arg0->state.b.step = 4;
        }
        if (sp10.vz >= -0x4D57 && arg0->phase_cnt.s == 0) {
            arg0->state.b.step = 4;
        }
        if ((arg0->hit_bits & 2) && g_game_state.game_block.player_invuln_flg == 0) {
            s32 side;
            pl_apply_damage(0xF, 1);
            side = actor_same_facing_hemi(arg0, &g_player_actor);
            g_game_state.game_block.player_grabber_actor = (u8 *)arg0;
            g_game_state.game_block.player_invuln_flg |= 0x80;
            g_game_state.game_block.player_grapple_anim_a = arg0->motion_ptr_a;
            g_game_state.game_block.player_grapple_anim_b = arg0->motion_ptr_b;
            g_player_state_word = ((~side & 1) << 16) + 0x05000000;
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, 0xFA, 0);
        }
        break;
    case G5_TENT_WPULL_IMPACT_INIT:
        arg0->rot_speed.u = 0x40;
        arg0->timer.u = 0x3C;
        arg0->state.b.step = 5;
        arg0->phase_cnt.s = 1;
        sndmgr_queue_actor_sfx(2, arg0);
        arg0->shake_timer = 7;
        arg0->shake_dir = 1;
    case G5_TENT_WPULL_IMPACT_SETTLE:
        arg0->timer.u -= 1;
        if (arg0->timer.s == -1) {
            arg0->state.b.step = 6;
            arg0->anim.word = 0x3F00;
            arg0->timer.u = 8;
            arg0->anchor_x = arg0->pos_x.u.lo + 0x2000;
            arg0->saved_scale.u = p->scale_x.u;
        }
        p[0].rot_z.u += arg0->rot_speed.u;
        p[1].rot_z.u -= arg0->rot_speed.u;
        p[2].rot_z.u -= arg0->rot_speed.u;
        p[3].rot_z.u -= arg0->rot_speed.s >> 1;
        arg0->rot_speed.u -= arg0->phase_cnt.s * 2;
        if (arg0->rot_speed.s == 0) {
            arg0->timer.u = 0;
        }
        g5_tentacle_update_part_rot(arg0, arg0->parts);
        p = arg0->parts;
        if ((u32)(((arg0->rot_z.s + p[0].rot_z.s + p[1].rot_z.s + p[2].rot_z.s + p[3].rot_z.s) & 0xFFF) - 0x801) < 0x7FFU) {
            p[0].rot_z.s -= arg0->rot_speed.u;
            p[1].rot_z.s += arg0->rot_speed.u;
            p[2].rot_z.s += arg0->rot_speed.u;
            p[3].rot_z.s += arg0->rot_speed.s >> 1;
            g5_tentacle_update_part_rot(arg0, arg0->parts);
            arg0->rot_speed.u = 0;
            arg0->phase_cnt.s = 0;
        }
        break;
    case G5_TENT_WPULL_ANCHOR_HOLD:
        arg0->hit_bits |= 1;
        p[0].flags = (p[0].flags & ~0x400) | 0x2000;
        p[1].flags &= ~0x800;
        val = arg0->anchor_x - arg0->pos_x.w;
        p->scale_x.u = (((val << 8) / 0x2000) * arg0->saved_scale.s) >> 8;
        arg0->timer.u = 0;
        break;
    case G5_TENT_WPULL_PULL_SHAKE:
        if (arg0->timer.s < 0xA) {
            p[0].rot_z.u -= arg0->timer.s * 2;
            p[1].rot_z.u += arg0->timer.s * 2;
            p[2].rot_z.u += arg0->timer.s * 2;
            p[3].rot_z.u += arg0->timer.u;
            g5_tentacle_update_part_rot(arg0, arg0->parts);
        }
        if ((u32)(arg0->timer.u - 6) < 0x4AU) {
            arg0->pos_x.w += (s32)(actor_rand_u8() & 0xF) * (1 - ((arg0->timer.u & 1) * 2));
            arg0->pos_y += (s32)(actor_rand_u8() & 0xF) * (1 - ((arg0->timer.u & 1) * 2));
            arg0->pos_z += (s32)(actor_rand_u8() & 0xF) * (1 - ((arg0->timer.u & 1) * 2));
        }
        if (arg0->timer.s >= 0x51) {
            p[0].rot_z.u += 4;
            p[1].rot_z.u -= 4;
            p[2].rot_z.u -= 4;
            p[3].rot_z.u -= 2;
            g5_tentacle_update_part_rot(arg0, arg0->parts);
        }
        if (arg0->timer.s == 0x5A) {
            arg0->state.b.step = 8;
        }
        val = arg0->anchor_x - arg0->pos_x.w;
        p->scale_x.u = (((val << 8) / 0x2000) * arg0->saved_scale.s) >> 8;
        arg0->timer.u += 1;
    case G5_TENT_WPULL_PULL_STRETCH:
        arg0->phase_cnt.s = 0;
        arg0->anim.word = 0x3F00;
        val = arg0->anchor_x - arg0->pos_x.w;
        p->scale_x.u = (((val << 8) / 0x2000) * arg0->saved_scale.s) >> 8;
        break;
    case G5_TENT_WPULL_RELEASE:
        arg0->rot_z.u -= 1;
        p->scale_x.u += 0x80;
        if (arg0->saved_scale.s < p->scale_x.s) {
            p->scale_x.u = arg0->saved_scale.u;
            p[0].flags = (p[0].flags | 0x400) & ~0x2000;
            p[1].flags |= 0x800;
            arg0->state.b.step = 0xA;
            arg0->hit_bits &= ~1;
            sndmgr_queue_actor_sfx(0, arg0);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        break;
    case G5_TENT_WPULL_RETRACT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x.u -= arg0->timer.u;
        arg0->timer.u += 1;
        arg0->rot_z.u -= 1;
        if (p->scale_x.s < 0) {
            p->scale_x.u = 0;
            arg0->state.word = 0x01000000;
        }
        break;
    }
}

void g5_tentacle_sweep_think_noop(void) {

}

void g5_tentacle_low_sweep(G5LowSweepActor *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern G5LowSweepGameState g_game_state;

    G5LowSweepPart *s1 = arg0->parts;

    switch (*((u8 *)arg0 + 6)) {
    case G5_TENT_SWEEP_INIT:
        s1 = arg0->parts;
        arg0->anim_cmd = 0;
        *((u8 *)arg0 + 6) = 1;
        s1->flags |= 1;
        arg0->rot_z = 0x40;
        arg0->rot_y = 0;
        arg0->rot_x = k_g5_tentacle_lash_pitch_tbl[arg0->tentacle_idx] - 0x400;
        g_game_state.boss_actor->tentacle_mask |= (1 << (arg0->tentacle_idx + 4));
    case G5_TENT_SWEEP_GROW:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        s1->scale_x += 0x40;
        if (s1->scale_x > 0x1000) {
            *((u8 *)arg0 + 6) = 2;
            arg0->anim_cmd = 0x16001F00;
            s1->scale_x = 0x1000;
        }
        break;
    case G5_TENT_SWEEP_STRIKE:
        *((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        arg0->rot_z += 8;
        break;
    case G5_TENT_SWEEP_RETRACT_INIT:
        *((u8 *)arg0 + 6) = 4;
        arg0->anim_cmd = 0x3F00;
    case G5_TENT_SWEEP_RETRACT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        s1->scale_x -= 0x80;
        if (s1->scale_x < 0) {
            s1->scale_x = 0;
            arg0->state_word = 0x01000000;
            g_game_state.boss_actor->tentacle_mask &= ~(1 << (arg0->tentacle_idx + 4));
        }
        arg0->rot_z -= 4;
        break;
    }
}

void g5_tentacle_smash_think_noop(void) {

}

void g5_tentacle_track_smash(G5TentacleActor *arg0, s32 arg1, s32 arg2) {
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pl_apply_damage();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern G5TrackSmashGameState g_game_state;

    G5TentacleSegment *p = arg0->parts;
    switch (arg0->state.b.step) {
    case G5_TENT_SMASH_INIT:
        p = arg0->parts;
        arg0->anim.word = 0;
        arg0->state.b.step = 1;
        p->flags |= 1;
        arg0->rot_z.u = k_g5_tentacle_smash_param_tbl[arg0->tentacle_idx].init_rot_z;
        actor_turn_toward_xz(arg0, g_game_state.game_block.player_pos_x, g_game_state.game_block.player_pos_z, 0x10);
        arg0->rot_x.s = 0;
        {
            s32 bit = arg0->tentacle_idx + 4;
            G5BossOwner *q = (G5BossOwner *)g_game_state.game_block.boss_actor;
            q->tentacle_mask |= 1 << bit;
            sndmgr_queue_actor_sfx(0, arg0, bit, q);
        }
        arg0->flags |= 0x100000;
    case G5_TENT_SMASH_TRACK_GROW:
        actor_turn_toward_xz(arg0, g_game_state.game_block.player_pos_x, g_game_state.game_block.player_pos_z, 0x10);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x.s += 0x40;
        if (p->scale_x.s >= 0xDF5) {
            arg0->state.b.step = 2;
            arg0->anim.word = (k_g5_tentacle_smash_param_tbl[arg0->tentacle_idx].anim_id << 0x18) + 0x1F00;
            arg0->rot_speed.u = 0;
        }
        arg0->rot_z.u -= 8;
        break;
    case G5_TENT_SMASH_WINDUP:
        p->scale_x.s += 0x40;
        if (p->scale_x.s >= 0x1001) {
            arg0->state.b.step = 3;
            p->scale_x.u = 0x1000;
        }
        arg0->hit_flag = 0;
    case G5_TENT_SMASH_STRIKE:
        if (arg0->anim.b.frame >= 0x15) {
            arg0->rot_z.s += arg0->rot_speed.s;
            arg0->rot_speed.s += 8;
            if (arg0->rot_z.s > 0) {
                arg0->rot_z.s = 0;
            }
        }
        if ((u32)(arg0->anim.b.frame - 0x1A) < 7U && (arg0->hit_bits & 4)) {
            if (g_game_state.game_block.player_invuln_flg == 0) {
                pl_apply_damage(0xF, 1);
                g_game_state.game_block.player_grabber_actor = arg0;
                g_game_state.game_block.player_invuln_flg |= 0x80;
                g_game_state.game_block.player_grapple_anim_a = arg0->motion_ptr_a;
                g_game_state.game_block.player_grapple_anim_b = arg0->motion_ptr_b;
                g_player_state_word = 0x05030000;
                sndmgr_queue_actor_sfx(3, arg0, g_game_state.game_block.player_grapple_anim_b);
                arg0->hit_flag = 1;
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(0xA, 0xFA, 0);
            }
            if ((arg0->hit_bits & 4) && g_game_state.game_block.player_invuln_flg != 0 && arg0->hit_flag == 0 && g_game_state.game_block.player_knock_state >= 0) {
                pl_apply_damage(0xA, 1);
                g_game_state.game_block.player_grabber_actor = arg0;
                g_game_state.game_block.player_invuln_flg |= 0x80;
                g_game_state.game_block.player_grapple_anim_a = arg0->motion_ptr_a;
                g_game_state.game_block.player_grapple_anim_b = arg0->motion_ptr_b;
                g_player_state_word = 0x05040000;
                sndmgr_queue_actor_sfx(3, arg0, g_game_state.game_block.player_grapple_anim_b);
                arg0->hit_flag = 1;
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(0xA, 0xFA, 0);
            }
        }
        arg0->state.b.step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        break;
    case G5_TENT_SMASH_RETRACT_INIT:
        arg0->state.b.step = 5;
        arg0->anim.word = 0x3F00;
    case G5_TENT_SMASH_RETRACT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x.s -= 0x80;
        if (p->scale_x.s < 0) {
            p->scale_x.u = 0;
            arg0->state.word = 0x01000000;
            ((G5BossOwner *)g_game_state.game_block.boss_actor)->tentacle_mask &= ~(1 << (arg0->tentacle_idx + 4));
            arg0->flags &= ~0x100000;
        }
        break;
    }
}

void g5_tentacle_death_think_noop(void) {

}

void g5_tentacle_death_thrash(G5TentacleActor *arg0, s32 arg1, s32 arg2) {
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern G5DeathThrashGameState g_game_state;

    G5DeathThrashVec3s sv;
    G5TentacleSegment *p;

    p = arg0->parts;
    switch (arg0->state.b.step) {
    case G5_TENT_DEATH_INIT:
        p = arg0->parts;
        arg0->anim.word = 0;
        arg0->state.b.step = 1;
        p->flags |= 1;
        arg0->rot_z.s = 0;
        arg0->rot_y.s = 0;
        arg0->rot_x.s = 0;
        ((G5BossOwner *)g_game_state.game_block.enemy_slots[2])->tentacle_mask |= 1 << (arg0->tentacle_idx + 4);
        arg0->flags |= 2;
        *g_game_state.game_block.enemy_slots[arg0->tentacle_idx + 7] |= 2;
        /* fallthrough */
    case G5_TENT_DEATH_GROW_A:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        p->scale_x.s += 0x100;
        if (p->scale_x.s > 0x800) {
            arg0->state.b.step = 2;
            arg0->anim.word = (((actor_rand_u8() & 3) + 0x11) << 24) + 0x1F00;
        }
        if (!(arg0->anim.b.frame & 1)) {
            sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic((((actor_rand_u8() & 1) + 0x10) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x2770), arg0->rot_y.s, p[0].mtx, &sv);
        }
        break;
    case G5_TENT_DEATH_GROW_B:
        arg0->state.b.step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        p->scale_x.s += 0x100;
        if (p->scale_x.s > 0x1000) {
            arg0->state.b.step = 3;
            arg0->anim.word = (((actor_rand_u8() & 1) + 0x11) << 24) + 0x1F00;
            arg0->active_flag = 1;
            arg0->timer.s = (actor_rand_u8() & 0x1F) + 0x64;
            arg0->rot_speed.s = 0;
            arg0->phase_cnt.u = 3;
        }
        if (!(arg0->anim.b.frame & 3)) {
            sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic((((actor_rand_u8() & 1) + 0x10) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[0].mtx, &sv);
        }
        break;
    case G5_TENT_DEATH_THRASH:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->anim.word = (((actor_rand_u8() & 1) + 0x11) << 24) + 0x1F00;
        }
        if (--arg0->timer.s == -1) {
            arg0->state.b.step = 4;
            arg0->anim.word = (((actor_rand_u8() & 1) + 0x13) << 24) + 0x3F00;
            arg0->phase_cnt.u = 3;
        }
        if (!(arg0->anim.b.frame & 7)) {
            sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[0].mtx, &sv);
        }
        break;
    case G5_TENT_DEATH_DROP_BOUNCE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        arg0->pos_y += arg0->timer.s;
        arg0->timer.s += 2;
        if (arg0->timer.s > 0x3C) {
            arg0->timer.s += 0x1E;
        } else {
            if (!(arg0->anim.b.frame & 1)) {
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[0].mtx, NULL);
            }
            if (!(arg0->anim.b.frame & 7)) {
                sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
                sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
                sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
                esp_spawn_basic((((actor_rand_u8() & 1) + 0x10) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[0].mtx, &sv);
            }
        }
        if (arg0->pos_y >= -0x31) {
            arg0->pos_y -= arg0->timer.s;
            arg0->timer.s = (s16)(arg0->timer.s * -1) >> 4;
            if (--arg0->phase_cnt.s == -1) {
                arg0->state.b.step = 5;
                arg0->timer.s = 0x96;
            }
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[0].mtx, NULL);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[1].mtx, NULL);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[2].mtx, NULL);
            sndmgr_queue_actor_sfx(1, arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(0xA, 0xFA, 0);
        }
        break;
    case G5_TENT_DEATH_WRITHE:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            arg0->anim.word = (((actor_rand_u8() & 1) + 0x13) << 24) + 0x3F00;
        }
        if (--arg0->timer.s == -1) {
            s32 r = (s32)(actor_rand_u8() & 0xFF) + (s32)(actor_rand_u8() & 0xFF);
            arg0->state.b.step = 6;
            arg0->anim.word = (((r % 3) + 9) << 24) + 0x7F00;
        }
        if (!(arg0->timer.u & 3)) {
            p->tint_color -= 0x010101;
            p->rgba_color = camutil_bswap32(p->tint_color) | 0xFF;
        }
        if (!(arg0->anim.b.frame & 1)) {
            sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
            sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1FA0), arg0->rot_y.s, p[0].mtx, &sv);
        }
        break;
    case G5_TENT_DEATH_SHRIVEL:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x20);
        p->scale_x.s -= 6;
        p->scale_y -= 0x20;
        p->scale_z += 0x10;
        if ((p->tint_color & 0xFF) != 0x20) {
            p->tint_color -= 1;
        }
        if (p->tint_color & 0xFF00) {
            p->tint_color -= 0x100;
        }
        if ((p->tint_color & 0xFF0000) != 0x300000) {
            p->tint_color -= 0x10000;
        }
        p->rgba_color = camutil_bswap32(p->tint_color) | 0xFF;
        if (arg0->anim.b.blend == 0x40) {
            arg0->state.b.step = 7;
        }
        break;
    case G5_TENT_DEATH_DONE:
        break;
    }
}

void g5_tentacle_dormant_think_noop(void) {

}

void g5_tentacle_dormant_pose(G5DormantPoseActor *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe(G5DormantPoseActor *, s32, s32, s32);
    extern G5DormantGameState g_game_state;

    G5DormantPartScale *sub = (G5DormantPartScale *)arg0->parts;

    switch (((u8 *)arg0)[6]) {
    case G5_TENT_DORMANT_WAIT:
        arg0->anim_cmd = 0x0D000000;
        arg0->rot_z = 0;
        arg0->rot_y = 0;
        arg0->rot_x = 0;
        arg0->flags |= 2;
        *g_game_state.enemy_slots[arg0->tentacle_idx + 7] |= 2;
        sub->scale_x = 0x1000;
        if (arg0->trigger_flags & 1) {
            ((u8 *)arg0)[6] = 1;
        }
        break;
    case G5_TENT_DORMANT_WAKE:
        ((u8 *)arg0)[6] += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        break;
    case G5_TENT_DORMANT_EXIT:
        arg0->state_word = 0x01080000;
        arg0->active_flag = 0;
        sub->scale_x = 0;
        arg0->flags &= ~2;
        *g_game_state.enemy_slots[arg0->tentacle_idx + 7] &= ~2;
        break;
    }
}

void g5_tentacle_damage_dispatch(void *arg0, s32 arg1, s32 arg2) {
    k_g5_tentacle_damage_react_tbl[(*(u8 *)((s8 *)(arg0) + (5))) - 1][(*(u8 *)((s8 *)(arg0) + (0x26E)))](arg0, arg1, arg2);
}

void g5_tentacle_damage_a_noop(void) {

}

void g5_tentacle_damage_b_noop(void) {

}

void g5_tentacle_death_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_g5_tentacle_death_hit_tbl[])(void *, s32, s32, s32);

    s32 row = *(u8 *)((u8 *)arg0 + 5) - 1;
    s32 col = *(u8 *)((u8 *)arg0 + 0x26E);

    k_g5_tentacle_death_hit_tbl[row * 9 + col](arg0, arg1, arg2, col);
}

void g5_tentacle_death_noop(void) {

}

void g5_tentacle_attack_dispatch(void *arg0) {
    extern s32 k_g5_tentacle_death_hit_tbl;

    ((s32 (*)()) (&k_g5_tentacle_death_hit_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void g5_tentacle_attack_noop(void) {

}

void g5_tentacle_corpse_noop(void) {

}

void g5_tentacle_player_hit_dispatch(void *arg0) {
    extern s32 k_g5_tentacle_death_hit_tbl;

    ((s32 (*)()) (&k_g5_tentacle_death_hit_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void g5_tentacle_player_hit_knockback(G5PlayerKnockbackActor *arg0) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, s16 *);
    extern s32 skelanim_step_euler_keyframe(G5PlayerKnockbackActor *, s32, s32, s32);
    extern G5PlayerKnockbackGameState g_game_state;

    MATRIX mtx;
    SVECTOR sv;

    switch (arg0->state.b.b2) {
    case G5_PL_KNOCKBACK_INIT:
        arg0->state.b.b2 = 1;
        arg0->anim_cmd = (((arg0->state.b.b1 & 1) + 3) << 24) + 0x300;
        arg0->invuln_timer |= 0x80;
        sndmgr_queue_sfx_3d((((arg0->state.b.b1 & 1) + 1) << 16) | 0x04000001, &arg0->x.l);
        arg0->room_flags |= 0x12;
        sv.vy = actor_atan2_xz(arg0->x.s.lo, arg0->z.s.lo, g_game_state.boss_actor->x.s.lo, g_game_state.boss_actor->z.s.lo);
        sv.vx = 0;
        sv.vz = 0;
        gte_rot_matrix_yxz(&sv, &mtx);
        sv.vx = 0x320;
        sv.vy = 0;
        gte_apply_matrix_sv_asm(&mtx, &sv, &arg0->vel_x);
    case G5_PL_KNOCKBACK_SLIDE:
        arg0->state.b.b2 += skelanim_step_euler_keyframe(arg0, arg0->anim_ptr_a, arg0->anim_ptr_b, 0x200);
        arg0->x.l += arg0->vel_x;
        arg0->z.l += arg0->vel_z;
        arg0->vel_x >>= 1;
        arg0->vel_z >>= 1;
        break;
    case G5_PL_KNOCKBACK_RECOVER:
        arg0->state.w = 0x01000000;
        arg0->invuln_timer = 0;
        arg0->room_flags &= ~0x12;
        break;
    }
}

void g5_tentacle_player_hit_launch(G5PlayerLaunchActor *arg0, s32 arg1, s32 arg2) {
    extern void pad_rumble_add_small(s32, s32);

    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 skelanim_step_euler_keyframe(G5PlayerLaunchActor *, s32, s32, s32);
    extern G5PlayerLaunchGameState g_game_state;

    switch (arg0->routine.b.b2) {
    case G5_PL_LAUNCH_INIT:
        arg0->anim_cmd = 0x02060300;
        arg0->routine.b.b2 = 1;
        arg0->vel_x = 0x320;
        arg0->vel_z = 0;
        g_game_state.event_flags |= 0x40;
        arg0->room_flags = 1;
        arg0->invuln_timer |= 0x80;
        arg0->flags |= 2;
        sndmgr_queue_sfx_3d(0x04010001, &arg0->pos_x);
        arg0->phase_cnt = 5;
    case G5_PL_LAUNCH_FLY_ANIM:
        arg0->routine.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    case G5_PL_LAUNCH_FLY_WAIT:
        arg0->pos_x -= 0x64;
        if (arg0->phase_cnt != 0) {
            arg0->phase_cnt--;
        }
        if ((arg0->move_flags & 1) && arg0->phase_cnt == 0) {
            arg0->routine.b.b2 = 3;
            arg0->anim_cmd = 0x300;
            arg0->vel_x = 0;
            sndmgr_queue_sfx_3d(0x04020001, &arg0->pos_x);
            sndmgr_queue_sfx_3d(0x02290001, &arg0->pos_x);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, 0xFA, 0);
        }
        break;
    case G5_PL_LAUNCH_LAND:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->anim_cmd = 0x01000300;
            arg0->routine.b.b2 = 4;
        }
        break;
    case G5_PL_LAUNCH_DOWN:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->anim_cmd = 0x06000700;
            arg0->routine.b.b2 = 5;
            arg0->room_flags = 0;
            arg0->flags &= ~2;
            arg0->invuln_timer &= 0x7F;
            g_game_state.event_flags &= ~0x40;
        }
        break;
    case G5_PL_LAUNCH_STAND_UP:
        if (skelanim_step_euler_keyframe(arg0, arg0->anim_ptr_a, arg0->anim_ptr_b, 0x10200) != 0) {
            arg0->routine.w = 0x01000000;
        }
        break;
    }
    actor_apply_local_vel_xz(arg0, 0x800);
}

void g5_tentacle_player_hit_slam_a(G5PlayerSlamAActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, s16 *);
    extern s32 skelanim_step_euler_keyframe(G5PlayerSlamAActor *, s32, s32, s32);
    extern G5PlayerSlamAGameState g_game_state;

    MATRIX mtx;
    SVECTOR sv;

    switch (arg0->state.b.step) {
    case G5_PL_SLAM_INIT:
        arg0->anim_cmd = 0x04070700;
        arg0->state.b.step = 1;
        arg0->invuln_timer |= 0x80;
        sndmgr_queue_sfx_3d(0x04020001, &arg0->pos_x);
        arg0->room_flags |= 0x12;
        sv.vy = actor_atan2_xz(((s16 *)&arg0->pos_x)[1], ((s16 *)&arg0->pos_z)[1], g_game_state.boss_actor->pos_x_lo, g_game_state.boss_actor->pos_z_lo);
        sv.vx = 0;
        sv.vz = 0;
        gte_rot_matrix_yxz(&sv, &mtx);
        sv.vx = 0x258;
        sv.vy = 0;
        gte_apply_matrix_sv_asm(&mtx, &sv, &arg0->vel_x);
    case G5_PL_SLAM_KNOCK:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->anim_cmd = 0x03000300;
            arg0->state.b.step = 2;
            arg0->timer = 0xF;
        }
        arg0->pos_x += arg0->vel_x;
        arg0->pos_z += arg0->vel_z;
        arg0->vel_x >>= 1;
        arg0->vel_z >>= 1;
        break;
    case G5_PL_SLAM_DOWN_WAIT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        if (--arg0->timer == -1) {
            arg0->anim_cmd = 0x01000300;
            arg0->state.b.step = 3;
        }
        break;
    case G5_PL_SLAM_RECOVER:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->anim_cmd = 0x06000700;
            arg0->state.b.step = 4;
            arg0->room_flags = 0;
            arg0->flags &= ~2;
            arg0->invuln_timer &= 0x7F;
            g_game_state.event_flags &= ~0x40;
        }
        break;
    case G5_PL_SLAM_STAND_UP:
        if (skelanim_step_euler_keyframe(arg0, arg0->anim_ptr_a, arg0->anim_ptr_b, 0x10200) != 0) {
            arg0->state.word = 0x01000000;
        }
        break;
    }
}

void g5_tentacle_player_hit_slam_b(G5PlayerSlamBActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern void gte_rot_matrix_yxz(G5PlayerSlamBVec3s *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, G5PlayerSlamBVec3s *, s16 *);
    extern s32 skelanim_step_euler_keyframe(G5PlayerSlamBActor *, s32, s32, s32);
    extern G5PlayerSlamBGameState g_game_state;

    MATRIX sp10;
    G5PlayerSlamBVec3s sp30;

    switch (arg0->state.b.r2) {
        case G5_PL_SLAM_INIT:
            arg0->anim_cmd.word = 0x05000700;
            arg0->state.b.r2 = 1;
            arg0->invuln_timer |= 0x80;
            sndmgr_queue_sfx_3d(0x04020001, &arg0->pos_x);
            arg0->room_flags |= 0x12;
            sp30.vy = actor_atan2_xz(arg0->pos_x.h.lo, arg0->pos_z.h.lo, g_game_state.boss_actor->pos_x.h.lo, g_game_state.boss_actor->pos_z.h.lo);
            sp30.vx = 0;
            sp30.vz = 0;
            gte_rot_matrix_yxz(&sp30, &sp10);
            sp30.vx = 600;
            sp30.vy = 0;
            gte_apply_matrix_sv_asm(&sp10, &sp30, &arg0->vel_x);
        case G5_PL_SLAM_KNOCK:
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
                arg0->anim_cmd.word = 0x03000300;
                arg0->state.b.r2 = 2;
                arg0->timer = 15;
            }
            arg0->pos_x.w += arg0->vel_x;
            arg0->pos_z.w += arg0->vel_z;
            arg0->vel_x >>= 1;
            arg0->vel_z >>= 1;
            if (arg0->anim_cmd.bytes.b1 == 3 || arg0->anim_cmd.bytes.b1 == 11) {
                sndmgr_play_footstep_sfx(2, 0, arg0);
            }
            break;
        case G5_PL_SLAM_DOWN_WAIT:
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
            arg0->timer--;
            if (arg0->timer == -1) {
                arg0->anim_cmd.word = 0x01000300;
                arg0->state.b.r2 = 3;
            }
            break;
        case G5_PL_SLAM_RECOVER:
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
                arg0->anim_cmd.word = 0x06000700;
                arg0->state.b.r2 = 4;
                arg0->room_flags = 0;
                arg0->flags &= ~2;
                arg0->invuln_timer &= 0x7F;
                g_game_state.event_flags &= ~0x40;
            }
            break;
        case G5_PL_SLAM_STAND_UP:
            if (skelanim_step_euler_keyframe(arg0, arg0->anim_ptr_a, arg0->anim_ptr_b, 0x10200) != 0) {
                arg0->state.word = 0x01000000;
            }
            break;
    }
}

void g5_tentacle_player_dead_dispatch(void *arg0) {
    ((s32 (*)()) (&k_g5_tentacle_pl_dead_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void g5_tentacle_update_chain_mtx(s32 arg0, s32 arg1) {
    extern s32 gte_rot_matrix_yxz();

    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s0_4;

    temp_s0 = arg0 + 0x14;
    gte_rot_matrix_yxz(arg0 + 0x64, temp_s0);
    temp_s0_2 = arg1 + 0x38;
    gte_comp_matrix_asm(temp_s0, arg1 + 8, temp_s0_2);
    temp_s0_3 = arg1 + 0x1B0;
    gte_comp_matrix_asm(temp_s0_2, arg1 + 0x180, temp_s0_3);
    temp_s0_4 = arg1 + 0x328;
    gte_comp_matrix_asm(temp_s0_3, arg1 + 0x2F8, temp_s0_4);
    gte_comp_matrix_asm(temp_s0_4, arg1 + 0x470, arg1 + 0x4A0);
}

void g5_tentacle_update_part_rot(s32 arg0, s32 arg1) {
    extern s32 gte_rot_matrix_yxz();

    gte_rot_matrix_yxz(arg1 + 0x58, arg1 + 8);
    gte_rot_matrix_yxz(arg1 + 0x1D0, arg1 + 0x180);
    gte_rot_matrix_yxz(arg1 + 0x348, arg1 + 0x2F8);
    gte_rot_matrix_yxz(arg1 + 0x4C0, arg1 + 0x470);
}

s32 g5_tentacle_init_morph(s32 arg0, s32 arg1) {
    return skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_g5_tentacle_skin_joint_2, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_g5_tentacle_skin_joint_1, skin_alloc_joint_blend_bufs(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))), (s32) &g_g5_tentacle_skin_joint_0, arg1)));
}

s32 g5_tentacle_step_morph(s32 arg0) {
    s32 temp_s0;
    s32 var_v1;
    s32 n;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    skin_blend_joint_vertices(arg0, temp_s0, (s32) &g_g5_tentacle_skin_joint_0);
    skin_blend_joint_vertices(arg0, temp_s0, (s32) &g_g5_tentacle_skin_joint_1);
    skin_blend_joint_vertices(arg0, temp_s0, (s32) &g_g5_tentacle_skin_joint_2);
    if (g_gfx_camera_state.morph_refresh_step != 0) {
        g_gfx_camera_state.morph_refresh_step += 1;
        if (g_gfx_camera_state.morph_refresh_step == 8) {
            g_gfx_camera_state.morph_refresh_step = 0;
        }
        n = (*(s16 *)((s8 *)((*(s32 **)((s8 *)((*(s32 **)((s8 *)(temp_s0) + (0xC8)))) + (4)))) + (0xE)));
        for (var_v1 = 0; var_v1 < n; var_v1++) {
        }
    }
    return skin_submit_scaled_part_dl(arg0, temp_s0);
}

void g5_tentacle_turn_pitch(G5PitchTurnActor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);

    s32 target;
    s32 diff;
    u16 cur;

    target = actor_atan2_xz(arg0->pos_y_lo, (s16)(-arg0->pos_z_lo), (s16)arg1, (s16)(-arg2));
    cur = arg0->rot_x;
    diff = (arg3 + (target - cur)) & 0xFFF;
    if (diff < ((s16)arg3 * 2)) {
        arg0->rot_x = target;
    } else {
        arg0->rot_x = cur - arg3;
        if ((u32)diff < 0x801U) {
            s32 d = arg3 * 2;
            arg0->rot_x = (cur - arg3) + d;
            if (d & 1) {
                arg0->rot_x = (u16)(arg3 ^ (arg3 >> 1) ^ (arg3 >> 2));
            }
        }
    }
}

void g5_tentacle_update_base_hitbox(G5BaseHitboxActor *arg0) {
    extern s32 col_actor_vs_actor(void *, void *);

    G5Vec3s d;
    G5HitboxPartPos *p0 = arg0->parts;
    G5HitboxPartPos *p1 = &p0[1];

    arg0->col_cyl0_x.l = p1->world_x;
    arg0->col_cyl0_y.l = p1->world_y;
    arg0->col_cyl0_z.l = p1->world_z;
    arg0->col_cyl1_x.l = p0->world_x;
    arg0->col_cyl1_y.l = p0->world_y;
    arg0->col_cyl1_z.l = p0->world_z;
    d.x = arg0->col_cyl1_x.h.lo - arg0->col_cyl0_x.h.lo;
    d.y = arg0->col_cyl1_y.h.lo - arg0->col_cyl0_y.h.lo;
    d.z = arg0->col_cyl1_z.h.lo - arg0->col_cyl0_z.h.lo;
    arg0->col_cyl2_x = arg0->col_cyl0_x.l + (d.x >> 2);
    arg0->col_cyl2_y = arg0->col_cyl0_y.l + (d.y >> 2);
    arg0->col_cyl2_z = arg0->col_cyl0_z.l + (d.z >> 2);
    arg0->col_cyl3_x = arg0->col_cyl0_x.l + (d.x >> 1);
    arg0->col_cyl3_y = arg0->col_cyl0_y.l + (d.y >> 1);
    arg0->col_cyl3_z = arg0->col_cyl0_z.l + (d.z >> 1);
    arg0->col_slot = 0xFF;
    arg0->hit_bits &= 0xFFF9;
    arg0->hit_bits |= col_actor_vs_actor(&g_player_actor, arg0) << 1;
}

void g5_tentacle_update_tip_hitbox(void *arg0) {
    extern s32 col_actor_vs_actor();
    extern G5TipHitboxGameState g_game_state;

    G5TipHitboxVec3s sp10;
    void *s0;
    G5TentacleSegment *v1;
    G5TentacleSegment *a1;

    s0 = g_game_state.enemy_slots[*(u8 *)((s8 *)arg0 + 0x2B4) - 1];
    v1 = *(G5TentacleSegment **)((s8 *)s0 + 0x234);
    a1 = &v1[3];
    *(s32 *)((s8 *)arg0 + 0x120) = a1->pos_x.w;
    *(s32 *)((s8 *)arg0 + 0x124) = a1->pos_y.w;
    *(s32 *)((s8 *)arg0 + 0x128) = a1->pos_z.w;
    a1 = &v1[2];
    *(s32 *)((s8 *)arg0 + 0x140) = a1->pos_x.w;
    *(s32 *)((s8 *)arg0 + 0x144) = a1->pos_y.w;
    *(s32 *)((s8 *)arg0 + 0x148) = a1->pos_z.w;
    a1 = &v1[1];
    *(s32 *)((s8 *)arg0 + 0x160) = a1->pos_x.w;
    *(s32 *)((s8 *)arg0 + 0x164) = a1->pos_y.w;
    *(s32 *)((s8 *)arg0 + 0x168) = a1->pos_z.w;
    sp10.vx = *(s16 *)((s8 *)arg0 + 0x142) - *(s16 *)((s8 *)arg0 + 0x162);
    sp10.vy = *(s16 *)((s8 *)arg0 + 0x146) - *(s16 *)((s8 *)arg0 + 0x166);
    sp10.vz = *(s16 *)((s8 *)arg0 + 0x14A) - *(s16 *)((s8 *)arg0 + 0x16A);
    *(s32 *)((s8 *)arg0 + 0x180) = *(s32 *)((s8 *)arg0 + 0x160) + (sp10.vx >> 1);
    *(s32 *)((s8 *)arg0 + 0x184) = *(s32 *)((s8 *)arg0 + 0x164) + (sp10.vy >> 1);
    *(s32 *)((s8 *)arg0 + 0x188) = *(s32 *)((s8 *)arg0 + 0x168) + (sp10.vz >> 1);
    *(u8 *)((s8 *)arg0 + 0xD) = 0xFF;
    *(u16 *)((s8 *)s0 + 0x2BC) &= 0xFFF9;
    *(u16 *)((s8 *)s0 + 0x2BC) |= col_actor_vs_actor(arg0, &g_player_actor) * 6;
}

G5TipHitboxCloneActor *g5_tentacle_spawn_tip_hitbox(s32 arg0, G5TipHitboxCloneActor *arg1) {
    extern G5SpawnHitboxGameState g_game_state;

    G5SpawnHitboxGameState *g = &g_game_state;
    G5TipHitboxCloneActor **slot;
    G5TipHitboxCloneActor *p;
    G5TipHitboxCloneActor *dst;
    s32 cnt;
    s32 i;
    s32 j;
    s32 res;

    slot = g->enemy_slots;
    cnt = 32;
    while ((*slot)->flags & 1) {
        cnt--;
        slot++;
        if (cnt == 0) {
            break;
        }
    }
    if (slot >= g->game_block.em_slot_end) {
        g->game_block.em_slot_end = slot + 1;
    }
    p = g->game_block.em_pool_cursor;
    *slot = p;
    g->game_block.em_spawn_count++;
    dst = p;
    dst->model_data_ptr = arg1->model_data_ptr;
    dst->anim_ptr_b = arg1->anim_ptr_b;
    dst->anim_ptr_a = arg1->anim_ptr_a;
    dst->main_anim_b = arg1->main_anim_b;
    dst->main_anim_a = arg1->main_anim_a;
    dst->sub_anim_b = arg1->sub_anim_b;
    dst->sub_anim_a = arg1->sub_anim_a;
    dst->extra_anim_b = arg1->extra_anim_b;
    dst->extra_anim_a = arg1->extra_anim_a;
    dst->mesh_ptr = arg1->mesh_ptr;
    dst->tint_color = 0x808080;
    dst->rgba_color = 0x808080FF;
    dst->tex_variant = arg1->tex_variant;
    dst->clut_base = arg1->clut_base;
    dst->tex_page_base = arg1->tex_page_base;
    dst->prim_ptr = dst->mesh_ptr + 0x1C;
    dst->actor_id = arg1->actor_id;
    dst->attr_flags = arg1->attr_flags;
    dst->floor_idx = arg1->floor_idx;
    dst->ground_y = arg1->ground_y;
    dst->user_ptr_0 = arg1->user_ptr_0;
    dst->user_ptr_1 = arg1->user_ptr_1;
    dst->actor_type = arg1->actor_type;
    dst->col_cyl0_mtx = arg1->col_cyl0_mtx;
    dst->col_cyl1_mtx = arg1->col_cyl1_mtx;
    dst->col_cyl2_mtx = arg1->col_cyl2_mtx;
    dst->aux_mtx = arg1->aux_mtx;
    dst->aux_vec = arg1->aux_vec;
    dst->model_hdr = arg1->model_hdr;
    dst->init_pos_x = arg1->init_pos_x;
    dst->init_pos_y = arg1->init_pos_y;
    dst->init_pos_z = arg1->init_pos_z;
    dst->body_radius = arg1->body_radius;
    dst->part_count = arg1->part_count;
    dst->active_flg = arg1->active_flg;
    res = mdlutil_clone_model_instance(arg1, p, (u8 *)dst + 0x300);
    dst->pos_x = arg1->pos_x;
    dst->pos_y = arg1->pos_y;
    dst->pos_z = arg1->pos_z;
    dst->rot_x = 0;
    dst->rot_y = 0;
    dst->rot_z = 0;
    {
        u16 *d = &dst->m[0][0];
        u16 *s;
        i = 2;
        s = &k_gte_identity_rot3x3[0][0];
        do {
            u16 *dp = d;
            u16 *sp;
            j = 2;
            sp = s;
            do {
                *dp++ = *sp++;
            } while (--j != -1);
            d += 3;
            s += 3;
        } while (--i != -1);
    }
    dst->flags = 1;
    dst->slot_idx = cnt;
    dst->state_word = 0;
    dst->ofs_z = 0;
    dst->invuln_timer = 0;
    dst->sight_flags = 0;
    dst->vel_pad = 0;
    dst->ofs_y = 0;
    dst->scale_x_init = 0;
    dst->scale_y_init = 0x1000;
    dst->trigger_flags = 0;
    dst->ext_param_0 = 0;
    dst->ext_param_1 = 0;
    dst->ext_param_2 = 0;
    dst->timer = 0;
    dst->rot_speed = 0;
    dst->anim_slot_id = g->game_block.em_spawn_count & 7;
    dst->user_ptr_0 = 0;
    dst->user_ptr_1 = 0;
    dst->ext_work_0 = 0;
    g->game_block.em_pool_cursor = skelanim_assign_part_buffer(dst, res);
    if (((u32)dst << 1) & 1U) {
        s32 a = dst->model_data_ptr;
        s32 b = dst->anim_ptr_b;
        p = (G5TipHitboxCloneActor *)dst->anim_ptr_a;
        dst->model_data_ptr = a + b;
        dst->anim_ptr_a = (s32)p;
        dst->anim_ptr_b = a - b;
    }
    return dst;
}

void g5_tentacle_update_rumble(G5RumbleActor *arg0) {
    extern void pad_rumble_add_large(s32, s32, s32, G5RumbleActor *);
    extern G5RumbleGameState g_game_state;

    G5RumbleActor *p;
    u32 tmp;
    u32 f;

    g_game_state.boss_actor->rumble_mask &= ~(2 << arg0->tentacle_idx);
    tmp = arg0->shake_timer;
    if (tmp != 0) {
        arg0->shake_timer = tmp - 1;
        p = g_game_state.boss_actor;
        tmp = arg0->tentacle_idx;
        f = p->rumble_mask;
        f |= (2 << tmp);
        p->rumble_mask = f;
        pad_rumble_add_large(3, 0x82, 0, p);
        pad_rumble_add_ramp(0x19, 0x82, 0, 3);
    } else if ((((u32)arg0 << 1) & 1U) != 0) {
        f = arg0->tentacle_idx;
        arg0->rumble_mask = f;
    }
}

void g5_tentacle_update_tip_vis(void *arg0) {
    switch ((*(u8 *)((s8 *)(arg0) + (0x2BF)))) {
    case G5_TENT_TIP_VIS_HIDDEN:
        break;
    case G5_TENT_TIP_VIS_SHOW:
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) =
            ((*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) & ~0x4000) | 0x40;
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 2U;
        (*(u16 *)((s8 *)(arg0) + (0x2C0))) = 0x96U;
    case G5_TENT_TIP_VIS_HOLD:
        if (--(*(u16 *)((s8 *)(arg0) + (0x2C0))) == 0xFFFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 3U;
        }
        break;
    case G5_TENT_TIP_VIS_HIDE:
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) =
            ((*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) | 0x4000) & ~0x40;
        (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0U;
        break;
    }
}
