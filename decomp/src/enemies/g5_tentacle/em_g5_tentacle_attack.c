/* enemies/g5_tentacle/em_g5_tentacle_attack.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Packed routine & player reaction state words */
#define G5_TENT_RTN_DORMANT_EXIT        0x01080000
#define G5_PL_RTN_GRAPPLE_BASE          0x05000000
#define G5_PL_RTN_SMASH_HIT             0x05030000
#define G5_PL_RTN_SMASH_KNOCK           0x05040000

/* Packed animation command words, blend flags, and animation IDs */
#define G5_ANIM_ID_SHIFT                24
#define G5_ANIM_FLAGS_BLEND             0x0300
#define G5_ANIM_FLAGS_LOOP_BLEND        0x0700
#define G5_ANIM_FLAGS_SMOOTH_31         0x1F00
#define G5_ANIM_FLAGS_SMOOTH_63         0x3F00
#define G5_ANIM_FLAGS_SMOOTH_127        0x7F00
#define G5_ANIM_BRACE_SWING             0x02001F00
#define G5_ANIM_DORMANT_POSE            0x0D000000
#define G5_ANIM_LOW_SWEEP               0x16001F00
#define G5_ANIM_ID_DEATH_THRASH_BASE    0x11
#define G5_ANIM_ID_DEATH_WRITHE_BASE    0x13
#define G5_ANIM_SHRIVEL_END_BLEND       0x40
#define G5_PL_ANIM_RECOVER              0x01000300
#define G5_PL_ANIM_LAUNCH               0x02060300
#define G5_PL_ANIM_DOWN                 0x03000300
#define G5_PL_ANIM_SLAM_A               0x04070700
#define G5_PL_ANIM_SLAM_B               0x05000700
#define G5_PL_ANIM_STAND_UP             0x06000700

/* Skeletal animation playback step speeds */
#define G5_SKEL_STEP_VERY_SLOW          0x0020
#define G5_SKEL_STEP_SLOW               0x0040
#define G5_SKEL_STEP_MED                0x0080
#define G5_SKEL_STEP_FAST               0x0100
#define G5_SKEL_STEP_PL_NORMAL          0x0200
#define G5_SKEL_STEP_PL_ONCE            0x0400
#define G5_SKEL_STEP_PL_REVERSE         0x10200

/* Part, actor, hitbox, and event flags */
#define G5_PART_FLAG_TIP_ACTIVE         0x0040
#define G5_PART_FLAG_DETACH             0x0400
#define G5_PART_FLAG_CHAIN_LINK         0x0800
#define G5_PART_FLAG_ANCHORED           0x2000
#define G5_PART_FLAG_HIDDEN             0x4000
#define G5_ACTOR_FLAG_SMASHING          0x100000
#define G5_PL_ROOM_HIT_BITS             0x12
#define G5_EVENT_FLAG_PL_HIT            0x40
#define G5_HIT_BITS_CLEAR_MASK          0xFFF9

/* Scale, rotation, and angle constants */
#define G5_SCALE_SHRIVEL_Z              0x0010
#define G5_SCALE_SHRIVEL_Y              0x0020
#define G5_SCALE_STEP_SLOW              0x0040
#define G5_SCALE_STEP_MED               0x0080
#define G5_SCALE_GROW_FAST              0x0100
#define G5_SCALE_SWING_MIN              0x0C01
#define G5_SCALE_SMASH_WINDUP           0x0DF5
#define G5_SCALE_FULL_OVER              0x1001
#define G5_ROT_RETRACT_STEP             0x0010
#define G5_ROT_SPEED_INIT               0x0040
#define G5_SMASH_TURN_SPEED             0x0010
#define G5_ANGLE_BACK_HALF_MIN          0x0801
#define G5_ANGLE_BACK_HALF_SPAN_U       0x07FFU
#define G5_PITCH_HALF_TURN_U            0x0801U

/* Arena geometry, reach, velocity, and damage constants */
#define G5_TIP_REACH_DIST               0x05DC
#define G5_ARENA_CEIL_Y                 0x1388
#define G5_ARENA_MIN_Z                  0x6978
#define G5_ARENA_MAX_Z                  0x4D57
#define G5_WALL_ANCHOR_SPAN             0x2000
#define G5_DEATH_FLOOR_MARGIN           0x0031
#define G5_PL_LAUNCH_PUSH_X             0x0064
#define G5_PL_SLAM_VEL                  0x0258
#define G5_PL_KNOCKBACK_VEL             0x0320
#define G5_DMG_SMASH_KNOCK              10
#define G5_DMG_TENTACLE_HIT             15

/* Timers, frame thresholds, SFX, VFX, rumble, and tint constants */
#define G5_EXTEND_ACCEL                 16
#define G5_ANCHOR_IMPACT_PUSH_STEP      10
#define G5_ANCHOR_RECOIL_STEP           10
#define G5_ANCHOR_PULL_DIP_END          20
#define G5_ANCHOR_SHAKE_START           16
#define G5_ANCHOR_RECOIL_SPAN_U         0x1DU
#define G5_ANCHOR_IMPACT_END            36
#define G5_ANCHOR_PULL_RETURN_START     160
#define G5_ANCHOR_SHAKE_SPAN_U          0xA4U
#define G5_ANCHOR_PULL_END              180
#define G5_IMPACT_SETTLE_TIME           60
#define G5_PULL_BEND_FRAMES             10
#define G5_BRACE_UNBEND_START           166
#define G5_BRACE_SHAKE_SPAN_U           0xA7U
#define G5_BRACE_PULL_END               180
#define G5_SWAY_IDLE_SHORT_TIME         30
#define G5_SWAY_IDLE_LONG_TIME          60
#define G5_SWAY_ANIM_FRAME_MOD          90
#define G5_WPULL_SHAKE_SPAN_U           0x4AU
#define G5_WPULL_UNBEND_START           81
#define G5_WPULL_PULL_END               90
#define G5_SMASH_DROP_START_FRAME       21
#define G5_SMASH_HIT_START_FRAME        26
#define G5_DEATH_THRASH_BASE_TIME       100
#define G5_DROP_ACCEL_THRESHOLD         60
#define G5_DROP_FAST_GRAVITY            30
#define G5_DEATH_WRITHE_TIME            150
#define G5_TIP_VIS_HOLD_TIME_U          150U
#define G5_PL_SLAM_DOWN_TIME            15
#define G5_PL_SLAM_STEP_SFX_FRAME_2     11
#define G5_ENEMY_SLOT_COUNT             32
#define G5_SFX_SWING_WHOOSH             15
#define G5_SFX3D_PL_WALL_THUD           0x02290001
#define G5_SFX3D_PL_HIT_BASE            0x04000001
#define G5_SFX3D_PL_LAUNCH              0x04010001
#define G5_SFX3D_PL_SLAM                0x04020001
#define G5_ESP_VARIANT_LARGE            0x10
#define G5_ESP_BLOOD_SPRAY_BASE         0x1FA0
#define G5_ESP_BLOOD_BURST_BASE         0x2770
#define G5_RUMBLE_SMASH_DUR             10
#define G5_RUMBLE_SHAKE_RAMP_DUR        25
#define G5_RUMBLE_SHAKE_POWER           130
#define G5_RUMBLE_HEAVY_POWER           250
#define G5_TINT_RGB_STEP                0x010101
#define G5_TINT_BLUE_MIN                0x20
#define G5_TINT_GREEN_STEP              0x0100
#define G5_TINT_GREEN_MASK              0xFF00
#define G5_TINT_RED_STEP                0x010000
#define G5_TINT_RED_MIN                 0x300000
#define G5_TINT_RED_MASK                0xFF0000
#define G5_TINT_NEUTRAL_RGB             0x808080
#define G5_RGBA_NEUTRAL                 0x808080FF

/* Raw actor/segment byte offsets for GTE matrix chain updates */
#define G5_ACTOR_OFS_ROOT_MTX           0x14
#define G5_ACTOR_OFS_ROT                0x64
#define G5_PART_STRIDE                  0x178
#define G5_PART_OFS_LOCAL_MTX(idx)      (0x08 + (idx) * G5_PART_STRIDE)
#define G5_PART_OFS_WORLD_MTX(idx)      (0x38 + (idx) * G5_PART_STRIDE)
#define G5_PART_OFS_ROT(idx)            (0x58 + (idx) * G5_PART_STRIDE)
#define G5_MESH_PRIM_OFFSET             0x1C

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
    G5_TENT_BRACE_RETRACT       = 9,
    G5_TENT_BRACE_DONE          = 10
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
    F5_PTR_CELL(G5TentaclePartScale) parts;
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
    u8 pad04[0x34];
    u8 world_mtx[0x14];
    u16 pos_x_hi;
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
    F5_PTR_CELL(G5BraceSlamPart) parts;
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
    F5_PTR_CELL(G5TentaclePartScale) parts;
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
    F5_PTR_CELL(G5TentacleSegment) parts;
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
        F5_PTR_CELL(u8) player_grabber_actor;
        u8 pad1CD4[0x1B];
        u8 player_invuln_flg;
        u8 pad1CF0[0x50];
        F5_PTR_CELL(u8) boss_actor;
    } game_block;
} G5WallPullGameState;
typedef struct {
    u32 flags;
    u8 pad4[0x120];
    s16 scale_x;
} G5LowSweepPart;
typedef struct {
    u8 pad0[4];
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 step;
            u8 sub_step;
        } bytes;
    } state;
    u8 pad8[0x5C];
    s16 rot_x;
    s16 rot_y;
    u16 rot_z;
    u8 pad6A[0x17E];
    s32 anim_cmd;
    u8 pad1EC[0x48];
    F5_PTR_CELL(G5LowSweepPart) parts;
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
    F5_PTR_CELL(G5LowSweepActor) boss_actor;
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
        F5_PTR_CELL(void) player_grabber_actor;
        u8 pad1CD4[0x1B];
        u8 player_invuln_flg;
        u8 pad1CF0[0x50];
        F5_PTR_CELL(u8) boss_actor;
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
        F5_PTR_CELL(u32) enemy_slots[16];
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
    F5_PTR_CELL(void) parts;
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
    F5_PTR_CELL(u32) enemy_slots[32];
} G5DormantGameState;
typedef struct {
    s16 m[3][3];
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
    F5_PTR_CELL(G5PlayerKnockbackActor) boss_actor;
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
    F5_PTR_CELL(G5BossPosRef) boss_actor;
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
    F5_PTR_CELL(G5BossPosSplitRef) boss_actor;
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
    F5_PTR_CELL(G5HitboxPartPos) parts;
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
    F5_PTR_CELL(G5TentacleActor) enemy_slots[8];
} G5TipHitboxGameState;
typedef struct {
    u8 pad00[5];
    u8 sub_state;
    u8 pad06[0x268];
    u8 hit_zone;
} G5TentacleDispatchActor;
typedef struct {
    u8 pad00[0xE];
    s16 vtx_count;
} G5MorphMeshData;
typedef struct {
    u8 pad00[4];
    F5_PTR_CELL(G5MorphMeshData) mesh_data;
} G5MorphMeshTable;
typedef struct {
    u8 pad00[0xC8];
    F5_PTR_CELL(G5MorphMeshTable) mesh_tbl;
} G5MorphPart;
typedef struct {
    u8 pad00[0x234];
    F5_PTR_CELL(G5MorphPart) parts;
} G5MorphActor;
typedef struct {
    u8 pad00[0xD];
    u8 col_slot;
    u8 pad0E[0x112];
    s32 col_cyl0_x;
    s32 col_cyl0_y;
    s32 col_cyl0_z;
    u8 pad12C[0x14];
    G5PosWord col_cyl1_x;
    G5PosWord col_cyl1_y;
    G5PosWord col_cyl1_z;
    u8 pad14C[0x14];
    G5PosWord col_cyl2_x;
    G5PosWord col_cyl2_y;
    G5PosWord col_cyl2_z;
    u8 pad16C[0x14];
    s32 col_cyl3_x;
    s32 col_cyl3_y;
    s32 col_cyl3_z;
    u8 pad18C[0x128];
    u8 tentacle_idx;
} G5TipHitboxActor;
typedef struct {
    u8 pad00[0x234];
    F5_PTR_CELL(G5TentacleSegment) parts;
    u8 pad238[0x87];
    u8 tip_vis_state;
    u16 tip_vis_timer;
} G5TipVisActor;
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
        F5_PTR_CELL(G5TipHitboxCloneActor) em_pool_cursor;
        u8 pad288[4];
        F5_PTR_CELL(F5_PTR_CELL(G5TipHitboxCloneActor)) em_slot_end;
        u8 pad290[0x17E6];
        u8 em_spawn_count;
    } game_block;
    u8 pad19A77[0x2C8];
    F5_PTR_CELL(G5TipHitboxCloneActor) enemy_slots[32];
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
    F5_PTR_CELL(G5RumbleActor) boss_actor;
} G5RumbleGameState;

extern G5AnchorAnimIdTable k_g5_tentacle_anchor_anim_ids;
extern s32 g_player_actor;
extern s32 g_player_state_word;
extern G5WallPullVec3s k_g5_tentacle_wall_pull_rot_tbl[];
extern u16 k_g5_tentacle_lash_pitch_tbl[];
extern G5SmashParamEntry k_g5_tentacle_smash_param_tbl[];
typedef void (*k_g5_tentacle_damage_react_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_g5_tentacle_damage_react_tbl_PcFn) k_g5_tentacle_damage_react_tbl[][9];
typedef void (*G5TentacleStateFn)();

extern F5_FPTR_CELL(G5TentacleStateFn) k_g5_tentacle_pl_dead_tbl[];
extern s32 g_g5_tentacle_skin_joint_0;
extern s32 g_g5_tentacle_skin_joint_1;
extern s32 g_g5_tentacle_skin_joint_2;
extern G5GfxCameraState g_gfx_camera_state;
extern u16 k_gte_identity_rot3x3[3][3];

extern u32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi(void *, void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern u32 camutil_bswap32(s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern void actor_apply_local_vel_xz(G5PlayerLaunchActor *, s32);
extern void sndmgr_play_footstep_sfx(s32, s32, G5PlayerSlamBActor *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void *skin_alloc_joint_blend_bufs(void *, void *, void *, void *);
extern void skin_blend_joint_vertices(void *, void *, void *);
extern void skin_submit_scaled_part_dl(void *, void *);
extern void *mdlutil_clone_model_instance(G5TipHitboxCloneActor *, G5TipHitboxCloneActor *, void *);
extern G5TipHitboxCloneActor *skelanim_assign_part_buffer(G5TipHitboxCloneActor *, void *);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
void g5_tentacle_update_chain_mtx(void *actor, void *parts);
void g5_tentacle_update_part_rot(void *actor, void *parts);

extern F5_FPTR_CELL(G5TentacleStateFn) k_g5_tentacle_death_hit_tbl[];
extern u8 g_game_state[];
extern u8 k_g5_tentacle_slam_rot_tbl[];
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern s32 col_actor_vs_actor(void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void g5_tentacle_anchor_thrust(G5AnchorThrustActor *actor, s32 anim_a, s32 anim_b) {

    s32 pad[2];
    G5AnchorAnimIdTable tbl = k_g5_tentacle_anchor_anim_ids;
    G5TentaclePartScale *p = F5_PTR_GET(actor->parts, G5TentaclePartScale);

    switch (actor->routine.b.r2) {
    case G5_TENT_ANCHOR_INIT:
        actor->anim_cmd = tbl.b[actor->tentacle_idx] << G5_ANIM_ID_SHIFT;
        p->flags |= BE_FLAG_ALIVE;
        if (actor->tentacle_idx == 1) {
            p->flags |= G5_PART_FLAG_HIDDEN;
            actor->active_flag = 2;
        }
        actor->rot_x = 0;
        actor->rot_y = 0;
        actor->rot_z = 0;
        p->scale_x = 0;
        break;
    case G5_TENT_ANCHOR_EXTEND_INIT:
        actor->routine.b.r2 = 2;
        actor->active_flag = 1;
        sndmgr_queue_actor_sfx(0, actor);
    case G5_TENT_ANCHOR_EXTEND:
        actor->routine.b.r2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_FAST);
        p->scale_x += G5_SCALE_GROW_FAST;
        if (p->scale_x > FX_ONE) {
            p->scale_x = FX_ONE;
        }
        break;
    case G5_TENT_ANCHOR_IMPACT_INIT:
        actor->anim_cmd = G5_ANIM_FLAGS_LOOP_BLEND;
        actor->timer = 0;
        actor->routine.b.r2 = 4;
        sndmgr_queue_actor_sfx(2, actor);
        actor->shake_timer = 7;
    case G5_TENT_ANCHOR_IMPACT:
        if (actor->timer < 5) {
            actor->pos_x -= actor->timer * G5_ANCHOR_IMPACT_PUSH_STEP;
        }
        if ((u16)(actor->timer - 6) < G5_ANCHOR_RECOIL_SPAN_U) {
            actor->pos_x += G5_ANCHOR_RECOIL_STEP;
        }
        if (actor->timer == G5_ANCHOR_IMPACT_END) {
            actor->routine.b.r2 = 5;
        }
        actor->timer++;
        break;
    case G5_TENT_ANCHOR_HOLD:
        actor->timer = 0;
        break;
    case G5_TENT_ANCHOR_PULL_SHAKE:
        if (actor->timer < G5_ANCHOR_PULL_DIP_END) {
            actor->pos_x -= actor->timer;
        }
        if ((u16)(actor->timer - G5_ANCHOR_SHAKE_START) < G5_ANCHOR_SHAKE_SPAN_U) {
            actor->pos_x += (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer & 1) << 1));
            actor->pos_y += (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer & 1) << 1));
            actor->pos_z += (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer & 1) << 1));
        }
        if (actor->timer > G5_ANCHOR_PULL_RETURN_START) {
            actor->pos_x += 5;
        }
        if (actor->timer == G5_ANCHOR_PULL_END) {
            actor->routine.b.r2 = 7;
        }
        actor->timer++;
        break;
    case G5_TENT_ANCHOR_PULL_DONE:
        break;
    case G5_TENT_ANCHOR_RETRACT:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_PL_NORMAL);
        p->scale_x -= G5_SCALE_STEP_SLOW;
        if (actor->tentacle_idx >= 2) {
            actor->rot_y += G5_ROT_RETRACT_STEP;
        } else {
            actor->rot_y -= G5_ROT_RETRACT_STEP;
        }
        if (p->scale_x < FX_HALF) {
            p->scale_x = 0;
            actor->routine.b.r2 = 9;
            sndmgr_queue_actor_sfx(0, actor);
        }
        break;
    case G5_TENT_ANCHOR_DONE:
        break;
    }
}

void g5_tentacle_brace_think_noop(void) {

}

void g5_tentacle_brace_slam(G5BraceSlamActor *actor, s32 anim_a, s32 anim_b) {

    SVECTOR sv;
    G5BraceSlamPart *parts;

    parts = F5_PTR_GET(actor->parts, G5BraceSlamPart);
    switch (actor->step) {
    case G5_TENT_BRACE_INIT:
        actor->anim_cmd = 0;
        actor->rot_x = ((G5SlamInitRotEntry *)k_g5_tentacle_slam_rot_tbl)[actor->tentacle_idx].rot_x;
        actor->rot_y = ((G5SlamInitRotEntry *)k_g5_tentacle_slam_rot_tbl)[actor->tentacle_idx].rot_y;
        actor->rot_z = ((G5SlamInitRotEntry *)k_g5_tentacle_slam_rot_tbl)[actor->tentacle_idx].rot_z;
        actor->rot_speed = G5_ROT_SPEED_INIT;
        actor->active_flag = 2;
        actor->phase_cnt = 0;
        actor->timer = 0;
        actor->step = 1;
        parts->scale_x = 0;
        parts->flags |= BE_FLAG_ALIVE;
        actor->active_flg = 4;
        sndmgr_queue_actor_sfx(0, actor);
    case G5_TENT_BRACE_GROW:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        parts->scale_x += actor->timer;
        actor->timer += 8;
        if (parts->scale_x >= G5_SCALE_SWING_MIN) {
            actor->step = 2;
            actor->anim_cmd = G5_ANIM_BRACE_SWING;
        }
        actor->rot_z -= actor->rot_speed;
        actor->rot_speed -= 4;
        break;
    case G5_TENT_BRACE_EXTEND:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_MED);
        parts->scale_x += actor->timer;
        actor->timer += G5_EXTEND_ACCEL;
        if (parts->scale_x >= G5_SCALE_FULL_OVER) {
            parts->scale_x = FX_ONE;
            actor->step = 3;
            sndmgr_queue_actor_sfx(G5_SFX_SWING_WHOOSH, actor);
        }
    case G5_TENT_BRACE_SWING:
        actor->rot_z -= actor->rot_speed;
        if (actor->step == 3) {
            actor->rot_speed -= 4;
        }
        g5_tentacle_update_chain_mtx(actor, F5_PTR_GET(actor->parts, G5BraceSlamPart));
        parts = &F5_PTR_GET(actor->parts, G5BraceSlamPart)[3];
        sv.vx = G5_TIP_REACH_DIST;
        sv.vy = 0;
        sv.vz = 0;
        gte_apply_matrix_sv_asm(parts->world_mtx, &sv, &sv);
        sv.vy += parts->pos_y_lo;
        sv.vz += parts->pos_z_lo;
        if (sv.vy > 0 && actor->phase_cnt == 0) {
            actor->step = 4;
        }
        if (sv.vy < -G5_ARENA_CEIL_Y && actor->phase_cnt == 0) {
            actor->step = 4;
        }
        if (sv.vz < -G5_ARENA_MIN_Z && actor->phase_cnt == 0) {
            actor->step = 4;
        }
        if (sv.vz >= -G5_ARENA_MAX_Z && actor->phase_cnt == 0) {
            actor->step = 4;
        }
        break;
    case G5_TENT_BRACE_IMPACT_INIT:
        actor->rot_speed = G5_ROT_SPEED_INIT;
        actor->timer = G5_IMPACT_SETTLE_TIME;
        actor->step = 5;
        actor->phase_cnt = 1;
        actor->active_flag = 1;
        sndmgr_queue_actor_sfx(2, actor);
        actor->shake_timer = 7;
    case G5_TENT_BRACE_IMPACT_SETTLE:
        if (--actor->timer == -1) {
            actor->step = 6;
            actor->anim_cmd = G5_ANIM_FLAGS_SMOOTH_63;
            actor->timer = 8;
            actor->anchor_dx = parts[3].pos_x_lo - parts[0].pos_x_lo;
            actor->saved_scale = parts[0].scale_x;
            actor->anchor_x_base = parts[0].pos_x_lo;
        }
        parts[0].rot_z += actor->rot_speed;
        parts[1].rot_z -= actor->rot_speed;
        parts[2].rot_z -= actor->rot_speed;
        parts[3].rot_z -= actor->rot_speed >> 1;
        actor->rot_speed -= actor->phase_cnt * 2;
        if (actor->rot_speed == 0) {
            actor->timer = 0;
        }
        g5_tentacle_update_part_rot(actor, F5_PTR_GET(actor->parts, G5BraceSlamPart));
        parts = F5_PTR_GET(actor->parts, G5BraceSlamPart);
        if ((u32)(((actor->rot_z + parts[0].rot_z + parts[1].rot_z + parts[2].rot_z + parts[3].rot_z) & ANGLE_MASK) - G5_ANGLE_BACK_HALF_MIN) < G5_ANGLE_BACK_HALF_SPAN_U) {
            parts[0].rot_z -= actor->rot_speed;
            parts[1].rot_z += actor->rot_speed;
            parts[2].rot_z += actor->rot_speed;
            parts[3].rot_z += actor->rot_speed >> 1;
            g5_tentacle_update_part_rot(actor, F5_PTR_GET(actor->parts, G5BraceSlamPart));
            actor->rot_speed = 0;
            actor->phase_cnt = 0;
        }
        break;
    case G5_TENT_BRACE_HOLD:
        actor->timer = 0;
        break;
    case G5_TENT_BRACE_PULL_SHAKE:
        if (actor->timer < G5_PULL_BEND_FRAMES) {
            parts[0].rot_z -= actor->timer * 2;
            parts[1].rot_z += actor->timer * 2;
            parts[2].rot_z += actor->timer * 2;
            parts[3].rot_z += actor->timer;
            g5_tentacle_update_part_rot(actor, F5_PTR_GET(actor->parts, G5BraceSlamPart));
        }
        if ((u32)((u16)actor->timer - 8) < G5_BRACE_SHAKE_SPAN_U) {
            actor->pos_x += (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer & 1) * 2));
            actor->pos_y += (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer & 1) * 2));
            actor->pos_z += (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer & 1) * 2));
        }
        if (actor->timer >= G5_BRACE_UNBEND_START) {
            parts[0].rot_z += 4;
            parts[1].rot_z -= 4;
            parts[2].rot_z -= 4;
            parts[3].rot_z -= 2;
            g5_tentacle_update_part_rot(actor, F5_PTR_GET(actor->parts, G5BraceSlamPart));
        }
        if (actor->timer == G5_BRACE_PULL_END) {
            actor->step = 8;
        }
        actor->timer++;
        break;
    case G5_TENT_BRACE_RETRACT:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        parts->scale_x -= actor->timer;
        actor->timer += 4;
        actor->rot_z += 8;
        if (parts->scale_x < 0) {
            parts->scale_x = 0;
            actor->step = G5_TENT_BRACE_DONE;
            sndmgr_queue_actor_sfx(0, actor);
        }
        break;
    }
}

void g5_tentacle_sway_think_noop(void) {

}

void g5_tentacle_sway_flick(G5SwayFlickActor *actor, s32 anim_a, s32 anim_b) {

    G5TentaclePartScale *p;
    u8 r1;
    u8 r2;

    p = F5_PTR_GET(actor->parts, G5TentaclePartScale);
    switch (actor->step) {
        case G5_TENT_SWAY_INIT:
            p = F5_PTR_GET(actor->parts, G5TentaclePartScale);
            actor->anim_cmd = 0;
            actor->step = 1;
            p->flags |= BE_FLAG_ALIVE;
            actor->rot_x = ((G5SwayInitRotEntry *)k_g5_tentacle_slam_rot_tbl)[actor->tentacle_idx].rot_x;
            actor->rot_y = ((G5SwayInitRotEntry *)k_g5_tentacle_slam_rot_tbl)[actor->tentacle_idx].rot_y;
            actor->rot_z = ((G5SwayInitRotEntry *)k_g5_tentacle_slam_rot_tbl)[actor->tentacle_idx].rot_z;
            actor->active_flag = 0;
            sndmgr_queue_actor_sfx(0, actor);
        case G5_TENT_SWAY_GROW_A:
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
            p->scale_x += G5_SCALE_STEP_SLOW;
            if (p->scale_x > FX_HALF) {
                actor->step = 2;
                actor->anim_cmd = (((u8)(actor->tentacle_idx % 3) + 9) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_31;
            }
            break;
        case G5_TENT_SWAY_GROW_B:
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_MED);
            p->scale_x += G5_SCALE_STEP_SLOW;
            if (p->scale_x > FX_ONE) {
                p->scale_x = FX_ONE;
                actor->step = 3;
                actor->timer = (actor_rand_u8() & BIT_MASK_4) + G5_SWAY_IDLE_SHORT_TIME;
            }
            break;
        case G5_TENT_SWAY_IDLE:
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
            actor->timer--;
            if (actor->timer == -1) {
                r1 = actor_rand_u8();
                r2 = actor_rand_u8();
                actor->anim_cmd = (((u8)(r1 % 3) + 9) << G5_ANIM_ID_SHIFT) + ((u8)(r2 % G5_SWAY_ANIM_FRAME_MOD) << 16) + G5_ANIM_FLAGS_SMOOTH_63;
                actor->timer = (actor_rand_u8() & BIT_MASK_4) + G5_SWAY_IDLE_LONG_TIME;
            }
            break;
        case G5_TENT_SWAY_FLICK_INIT:
            actor->step = 5;
            actor->anim_cmd = (((actor_rand_u8() & 1) + 7) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_31;
        case G5_TENT_SWAY_FLICK:
            if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_MED) != 0) {
                actor->step = 3;
                actor->anim_cmd = (((u8)((u8)actor_rand_u8() % 3) + 9) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_63;
                actor->timer = (actor_rand_u8() & BIT_MASK_4) + G5_SWAY_IDLE_SHORT_TIME;
            }
            break;
    }
}

void g5_tentacle_wall_pull_think_noop(void) {

}

void g5_tentacle_wall_pull(G5TentacleActor *actor, s32 anim_a, s32 anim_b) {

    G5WallPullVec3s tip_pos;
    G5TentacleSegment *p = F5_PTR_GET(actor->parts, G5TentacleSegment);
    s32 val;

    switch (actor->state.b.step) {
    case G5_TENT_WPULL_INIT: {
        s32 r;
        actor->anim.word = 0;
        r = (actor_rand_u8() & 3) * 4;
        actor->rot_x.u = k_g5_tentacle_wall_pull_rot_tbl[actor->tentacle_idx + r].vx;
        actor->rot_y.u = k_g5_tentacle_wall_pull_rot_tbl[actor->tentacle_idx + r].vy;
        actor->rot_z.u = k_g5_tentacle_wall_pull_rot_tbl[actor->tentacle_idx + r].vz;
        actor->rot_speed.u = G5_ROT_SPEED_INIT;
        actor->phase_cnt.s = 0;
        actor->timer.u = 0;
        actor->active_flag = 0;
        actor->state.b.step = 1;
        p->scale_x.u = 0;
        p->flags |= BE_FLAG_ALIVE;
        sndmgr_queue_actor_sfx(0, actor);
        ((G5BossOwner *)F5_PTR_GET(((G5WallPullGameState *)g_game_state)->game_block.boss_actor, u8))->tentacle_mask &= ~(1 << (actor->tentacle_idx + 4));
    }
    case G5_TENT_WPULL_GROW:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        p->scale_x.u += actor->timer.u;
        actor->timer.u += 8;
        if (p->scale_x.s >= G5_SCALE_SWING_MIN) {
            actor->state.b.step = 2;
            actor->anim.word = G5_ANIM_BRACE_SWING;
        }
        actor->rot_z.u -= actor->rot_speed.u;
        actor->rot_speed.u -= 4;
        break;
    case G5_TENT_WPULL_EXTEND:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_MED);
        p->scale_x.u += actor->timer.u;
        actor->timer.u += G5_EXTEND_ACCEL;
        if (p->scale_x.s >= G5_SCALE_FULL_OVER) {
            p->scale_x.u = FX_ONE;
            actor->state.b.step = 3;
            sndmgr_queue_actor_sfx(G5_SFX_SWING_WHOOSH, actor);
        }
    case G5_TENT_WPULL_SWING:
        actor->rot_z.u -= actor->rot_speed.u;
        if (actor->state.b.step == 3) {
            actor->rot_speed.u -= 4;
        }
        g5_tentacle_update_chain_mtx(actor, F5_PTR_GET(actor->parts, G5TentacleSegment));
        {
            G5TentacleSegment *base = F5_PTR_GET(actor->parts, G5TentacleSegment);
            p = &base[3];
            tip_pos.vx = G5_TIP_REACH_DIST;
            tip_pos.vy = 0;
            tip_pos.vz = 0;
            gte_apply_matrix_sv_asm(base[3].mtx, &tip_pos, &tip_pos);
        }
        tip_pos.vy += p->pos_y.u.lo;
        tip_pos.vz += p->pos_z.u.lo;
        if (tip_pos.vy > 0 && actor->phase_cnt.s == 0) {
            actor->state.b.step = 4;
        }
        if (tip_pos.vy < -G5_ARENA_CEIL_Y && actor->phase_cnt.s == 0) {
            actor->state.b.step = 4;
        }
        if (tip_pos.vz < -G5_ARENA_MIN_Z && actor->phase_cnt.s == 0) {
            actor->state.b.step = 4;
        }
        if (tip_pos.vz >= -G5_ARENA_MAX_Z && actor->phase_cnt.s == 0) {
            actor->state.b.step = 4;
        }
        if ((actor->hit_bits & 2) && ((G5WallPullGameState *)g_game_state)->game_block.player_invuln_flg == 0) {
            s32 side;
            pl_apply_damage(G5_DMG_TENTACLE_HIT, 1);
            side = actor_same_facing_hemi(actor, &g_player_actor);
            F5_PTR_SET(((G5WallPullGameState *)g_game_state)->game_block.player_grabber_actor, u8, (u8 *)actor);
            ((G5WallPullGameState *)g_game_state)->game_block.player_invuln_flg |= S8_SIGN_BIT;
            ((G5WallPullGameState *)g_game_state)->game_block.player_grapple_anim_a = actor->motion_ptr_a;
            ((G5WallPullGameState *)g_game_state)->game_block.player_grapple_anim_b = actor->motion_ptr_b;
            g_player_state_word = ((~side & 1) << 16) + G5_PL_RTN_GRAPPLE_BASE;
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, G5_RUMBLE_HEAVY_POWER, 0);
        }
        break;
    case G5_TENT_WPULL_IMPACT_INIT:
        actor->rot_speed.u = G5_ROT_SPEED_INIT;
        actor->timer.u = G5_IMPACT_SETTLE_TIME;
        actor->state.b.step = 5;
        actor->phase_cnt.s = 1;
        sndmgr_queue_actor_sfx(2, actor);
        actor->shake_timer = 7;
        actor->shake_dir = 1;
    case G5_TENT_WPULL_IMPACT_SETTLE:
        actor->timer.u -= 1;
        if (actor->timer.s == -1) {
            actor->state.b.step = 6;
            actor->anim.word = G5_ANIM_FLAGS_SMOOTH_63;
            actor->timer.u = 8;
            actor->anchor_x = actor->pos_x.u.lo + G5_WALL_ANCHOR_SPAN;
            actor->saved_scale.u = p->scale_x.u;
        }
        p[0].rot_z.u += actor->rot_speed.u;
        p[1].rot_z.u -= actor->rot_speed.u;
        p[2].rot_z.u -= actor->rot_speed.u;
        p[3].rot_z.u -= actor->rot_speed.s >> 1;
        actor->rot_speed.u -= actor->phase_cnt.s * 2;
        if (actor->rot_speed.s == 0) {
            actor->timer.u = 0;
        }
        g5_tentacle_update_part_rot(actor, F5_PTR_GET(actor->parts, G5TentacleSegment));
        p = F5_PTR_GET(actor->parts, G5TentacleSegment);
        if ((u32)(((actor->rot_z.s + p[0].rot_z.s + p[1].rot_z.s + p[2].rot_z.s + p[3].rot_z.s) & ANGLE_MASK) - G5_ANGLE_BACK_HALF_MIN) < G5_ANGLE_BACK_HALF_SPAN_U) {
            p[0].rot_z.s -= actor->rot_speed.u;
            p[1].rot_z.s += actor->rot_speed.u;
            p[2].rot_z.s += actor->rot_speed.u;
            p[3].rot_z.s += actor->rot_speed.s >> 1;
            g5_tentacle_update_part_rot(actor, F5_PTR_GET(actor->parts, G5TentacleSegment));
            actor->rot_speed.u = 0;
            actor->phase_cnt.s = 0;
        }
        break;
    case G5_TENT_WPULL_ANCHOR_HOLD:
        actor->hit_bits |= 1;
        p[0].flags = (p[0].flags & ~G5_PART_FLAG_DETACH) | G5_PART_FLAG_ANCHORED;
        p[1].flags &= ~G5_PART_FLAG_CHAIN_LINK;
        val = actor->anchor_x - actor->pos_x.w;
        p->scale_x.u = (((val << 8) / G5_WALL_ANCHOR_SPAN) * actor->saved_scale.s) >> 8;
        actor->timer.u = 0;
        break;
    case G5_TENT_WPULL_PULL_SHAKE:
        if (actor->timer.s < G5_PULL_BEND_FRAMES) {
            p[0].rot_z.u -= actor->timer.s * 2;
            p[1].rot_z.u += actor->timer.s * 2;
            p[2].rot_z.u += actor->timer.s * 2;
            p[3].rot_z.u += actor->timer.u;
            g5_tentacle_update_part_rot(actor, F5_PTR_GET(actor->parts, G5TentacleSegment));
        }
        if ((u32)(actor->timer.u - 6) < G5_WPULL_SHAKE_SPAN_U) {
            actor->pos_x.w += (s32)(actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer.u & 1) * 2));
            actor->pos_y += (s32)(actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer.u & 1) * 2));
            actor->pos_z += (s32)(actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer.u & 1) * 2));
        }
        if (actor->timer.s >= G5_WPULL_UNBEND_START) {
            p[0].rot_z.u += 4;
            p[1].rot_z.u -= 4;
            p[2].rot_z.u -= 4;
            p[3].rot_z.u -= 2;
            g5_tentacle_update_part_rot(actor, F5_PTR_GET(actor->parts, G5TentacleSegment));
        }
        if (actor->timer.s == G5_WPULL_PULL_END) {
            actor->state.b.step = 8;
        }
        val = actor->anchor_x - actor->pos_x.w;
        p->scale_x.u = (((val << 8) / G5_WALL_ANCHOR_SPAN) * actor->saved_scale.s) >> 8;
        actor->timer.u += 1;
    case G5_TENT_WPULL_PULL_STRETCH:
        actor->phase_cnt.s = 0;
        actor->anim.word = G5_ANIM_FLAGS_SMOOTH_63;
        val = actor->anchor_x - actor->pos_x.w;
        p->scale_x.u = (((val << 8) / G5_WALL_ANCHOR_SPAN) * actor->saved_scale.s) >> 8;
        break;
    case G5_TENT_WPULL_RELEASE:
        actor->rot_z.u -= 1;
        p->scale_x.u += G5_SCALE_STEP_MED;
        if (actor->saved_scale.s < p->scale_x.s) {
            p->scale_x.u = actor->saved_scale.u;
            p[0].flags = (p[0].flags | G5_PART_FLAG_DETACH) & ~G5_PART_FLAG_ANCHORED;
            p[1].flags |= G5_PART_FLAG_CHAIN_LINK;
            actor->state.b.step = G5_TENT_WPULL_RETRACT;
            actor->hit_bits &= ~1;
            sndmgr_queue_actor_sfx(0, actor);
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        break;
    case G5_TENT_WPULL_RETRACT:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        p->scale_x.u -= actor->timer.u;
        actor->timer.u += 1;
        actor->rot_z.u -= 1;
        if (p->scale_x.s < 0) {
            p->scale_x.u = 0;
            actor->state.word = RE2_RTN_MOVE_0;
        }
        break;
    }
}

void g5_tentacle_sweep_think_noop(void) {

}

void g5_tentacle_low_sweep(G5LowSweepActor *actor, s32 anim_a, s32 anim_b) {

    G5LowSweepPart *s1 = F5_PTR_GET(actor->parts, G5LowSweepPart);

    switch (actor->state.bytes.step) {
    case G5_TENT_SWEEP_INIT:
        s1 = F5_PTR_GET(actor->parts, G5LowSweepPart);
        actor->anim_cmd = 0;
        actor->state.bytes.step = 1;
        s1->flags |= BE_FLAG_ALIVE;
        actor->rot_z = G5_ROT_SPEED_INIT;
        actor->rot_y = 0;
        actor->rot_x = k_g5_tentacle_lash_pitch_tbl[actor->tentacle_idx] - ANGLE_90;
        F5_PTR_GET(((G5LowSweepGameState *)g_game_state)->boss_actor, G5LowSweepActor)->tentacle_mask |= (1 << (actor->tentacle_idx + 4));
    case G5_TENT_SWEEP_GROW:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        s1->scale_x += G5_SCALE_STEP_SLOW;
        if (s1->scale_x > FX_ONE) {
            actor->state.bytes.step = 2;
            actor->anim_cmd = G5_ANIM_LOW_SWEEP;
            s1->scale_x = FX_ONE;
        }
        break;
    case G5_TENT_SWEEP_STRIKE:
        actor->state.bytes.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_MED);
        actor->rot_z += 8;
        break;
    case G5_TENT_SWEEP_RETRACT_INIT:
        actor->state.bytes.step = 4;
        actor->anim_cmd = G5_ANIM_FLAGS_SMOOTH_63;
    case G5_TENT_SWEEP_RETRACT:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        s1->scale_x -= G5_SCALE_STEP_MED;
        if (s1->scale_x < 0) {
            s1->scale_x = 0;
            actor->state.word = RE2_RTN_MOVE_0;
            F5_PTR_GET(((G5LowSweepGameState *)g_game_state)->boss_actor, G5LowSweepActor)->tentacle_mask &= ~(1 << (actor->tentacle_idx + 4));
        }
        actor->rot_z -= 4;
        break;
    }
}

void g5_tentacle_smash_think_noop(void) {

}

void g5_tentacle_track_smash(G5TentacleActor *actor, s32 anim_a, s32 anim_b) {

    G5TentacleSegment *p = F5_PTR_GET(actor->parts, G5TentacleSegment);
    switch (actor->state.b.step) {
    case G5_TENT_SMASH_INIT:
        p = F5_PTR_GET(actor->parts, G5TentacleSegment);
        actor->anim.word = 0;
        actor->state.b.step = 1;
        p->flags |= BE_FLAG_ALIVE;
        actor->rot_z.u = k_g5_tentacle_smash_param_tbl[actor->tentacle_idx].init_rot_z;
        actor_turn_toward_xz(actor, ((G5TrackSmashGameState *)g_game_state)->game_block.player_pos_x, ((G5TrackSmashGameState *)g_game_state)->game_block.player_pos_z, G5_SMASH_TURN_SPEED);
        actor->rot_x.s = 0;
        {
            s32 bit = actor->tentacle_idx + 4;
            G5BossOwner *q = (G5BossOwner *)F5_PTR_GET(((G5TrackSmashGameState *)g_game_state)->game_block.boss_actor, u8);
            q->tentacle_mask |= 1 << bit;
            sndmgr_queue_actor_sfx(0, actor);
        }
        actor->flags |= G5_ACTOR_FLAG_SMASHING;
    case G5_TENT_SMASH_TRACK_GROW:
        actor_turn_toward_xz(actor, ((G5TrackSmashGameState *)g_game_state)->game_block.player_pos_x, ((G5TrackSmashGameState *)g_game_state)->game_block.player_pos_z, G5_SMASH_TURN_SPEED);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        p->scale_x.s += G5_SCALE_STEP_SLOW;
        if (p->scale_x.s >= G5_SCALE_SMASH_WINDUP) {
            actor->state.b.step = 2;
            actor->anim.word = (k_g5_tentacle_smash_param_tbl[actor->tentacle_idx].anim_id << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_31;
            actor->rot_speed.u = 0;
        }
        actor->rot_z.u -= 8;
        break;
    case G5_TENT_SMASH_WINDUP:
        p->scale_x.s += G5_SCALE_STEP_SLOW;
        if (p->scale_x.s >= G5_SCALE_FULL_OVER) {
            actor->state.b.step = 3;
            p->scale_x.u = FX_ONE;
        }
        actor->hit_flag = 0;
    case G5_TENT_SMASH_STRIKE:
        if (actor->anim.b.frame >= G5_SMASH_DROP_START_FRAME) {
            actor->rot_z.s += actor->rot_speed.s;
            actor->rot_speed.s += 8;
            if (actor->rot_z.s > 0) {
                actor->rot_z.s = 0;
            }
        }
        if ((u32)(actor->anim.b.frame - G5_SMASH_HIT_START_FRAME) < 7U && (actor->hit_bits & 4)) {
            if (((G5TrackSmashGameState *)g_game_state)->game_block.player_invuln_flg == 0) {
                pl_apply_damage(G5_DMG_TENTACLE_HIT, 1);
                F5_PTR_SET(((G5TrackSmashGameState *)g_game_state)->game_block.player_grabber_actor, void, actor);
                ((G5TrackSmashGameState *)g_game_state)->game_block.player_invuln_flg |= S8_SIGN_BIT;
                ((G5TrackSmashGameState *)g_game_state)->game_block.player_grapple_anim_a = actor->motion_ptr_a;
                ((G5TrackSmashGameState *)g_game_state)->game_block.player_grapple_anim_b = actor->motion_ptr_b;
                g_player_state_word = G5_PL_RTN_SMASH_HIT;
                sndmgr_queue_actor_sfx(3, actor);
                actor->hit_flag = 1;
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(G5_RUMBLE_SMASH_DUR, G5_RUMBLE_HEAVY_POWER, 0);
            }
            if ((actor->hit_bits & 4) && ((G5TrackSmashGameState *)g_game_state)->game_block.player_invuln_flg != 0 && actor->hit_flag == 0 && ((G5TrackSmashGameState *)g_game_state)->game_block.player_knock_state >= 0) {
                pl_apply_damage(G5_DMG_SMASH_KNOCK, 1);
                F5_PTR_SET(((G5TrackSmashGameState *)g_game_state)->game_block.player_grabber_actor, void, actor);
                ((G5TrackSmashGameState *)g_game_state)->game_block.player_invuln_flg |= S8_SIGN_BIT;
                ((G5TrackSmashGameState *)g_game_state)->game_block.player_grapple_anim_a = actor->motion_ptr_a;
                ((G5TrackSmashGameState *)g_game_state)->game_block.player_grapple_anim_b = actor->motion_ptr_b;
                g_player_state_word = G5_PL_RTN_SMASH_KNOCK;
                sndmgr_queue_actor_sfx(3, actor);
                actor->hit_flag = 1;
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(G5_RUMBLE_SMASH_DUR, G5_RUMBLE_HEAVY_POWER, 0);
            }
        }
        actor->state.b.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_MED);
        break;
    case G5_TENT_SMASH_RETRACT_INIT:
        actor->state.b.step = 5;
        actor->anim.word = G5_ANIM_FLAGS_SMOOTH_63;
    case G5_TENT_SMASH_RETRACT:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        p->scale_x.s -= G5_SCALE_STEP_MED;
        if (p->scale_x.s < 0) {
            p->scale_x.u = 0;
            actor->state.word = RE2_RTN_MOVE_0;
            ((G5BossOwner *)F5_PTR_GET(((G5TrackSmashGameState *)g_game_state)->game_block.boss_actor, u8))->tentacle_mask &= ~(1 << (actor->tentacle_idx + 4));
            actor->flags &= ~G5_ACTOR_FLAG_SMASHING;
        }
        break;
    }
}

void g5_tentacle_death_think_noop(void) {

}

void g5_tentacle_death_thrash(G5TentacleActor *actor, s32 anim_a, s32 anim_b) {

    G5DeathThrashVec3s sv;
    G5TentacleSegment *p;

    p = F5_PTR_GET(actor->parts, G5TentacleSegment);
    switch (actor->state.b.step) {
    case G5_TENT_DEATH_INIT:
        p = F5_PTR_GET(actor->parts, G5TentacleSegment);
        actor->anim.word = 0;
        actor->state.b.step = 1;
        p->flags |= BE_FLAG_ALIVE;
        actor->rot_z.s = 0;
        actor->rot_y.s = 0;
        actor->rot_x.s = 0;
        ((G5BossOwner *)F5_PTR_GET(((G5DeathThrashGameState *)g_game_state)->game_block.enemy_slots[2], u32))->tentacle_mask |= 1 << (actor->tentacle_idx + 4);
        actor->flags |= BE_FLAG_VISIBLE;
        *F5_PTR_GET(((G5DeathThrashGameState *)g_game_state)->game_block.enemy_slots[actor->tentacle_idx + 7], u32) |= BE_FLAG_VISIBLE;
        /* fallthrough */
    case G5_TENT_DEATH_GROW_A:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        p->scale_x.s += G5_SCALE_GROW_FAST;
        if (p->scale_x.s > FX_HALF) {
            actor->state.b.step = 2;
            actor->anim.word = (((actor_rand_u8() & 3) + G5_ANIM_ID_DEATH_THRASH_BASE) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_31;
        }
        if (!(actor->anim.b.frame & 1)) {
            sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((((actor_rand_u8() & 1) + G5_ESP_VARIANT_LARGE) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_BURST_BASE), actor->rot_y.s, p[0].mtx, &sv);
        }
        break;
    case G5_TENT_DEATH_GROW_B:
        actor->state.b.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_MED);
        p->scale_x.s += G5_SCALE_GROW_FAST;
        if (p->scale_x.s > FX_ONE) {
            actor->state.b.step = 3;
            actor->anim.word = (((actor_rand_u8() & 1) + G5_ANIM_ID_DEATH_THRASH_BASE) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_31;
            actor->active_flag = 1;
            actor->timer.s = (actor_rand_u8() & BIT_MASK_5) + G5_DEATH_THRASH_BASE_TIME;
            actor->rot_speed.s = 0;
            actor->phase_cnt.u = 3;
        }
        if (!(actor->anim.b.frame & 3)) {
            sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((((actor_rand_u8() & 1) + G5_ESP_VARIANT_LARGE) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[0].mtx, &sv);
        }
        break;
    case G5_TENT_DEATH_THRASH:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_MED) != 0) {
            actor->anim.word = (((actor_rand_u8() & 1) + G5_ANIM_ID_DEATH_THRASH_BASE) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_31;
        }
        if (--actor->timer.s == -1) {
            actor->state.b.step = 4;
            actor->anim.word = (((actor_rand_u8() & 1) + G5_ANIM_ID_DEATH_WRITHE_BASE) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_63;
            actor->phase_cnt.u = 3;
        }
        if (!(actor->anim.b.frame & 7)) {
            sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[0].mtx, &sv);
        }
        break;
    case G5_TENT_DEATH_DROP_BOUNCE:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        actor->pos_y += actor->timer.s;
        actor->timer.s += 2;
        if (actor->timer.s > G5_DROP_ACCEL_THRESHOLD) {
            actor->timer.s += G5_DROP_FAST_GRAVITY;
        } else {
            if (!(actor->anim.b.frame & 1)) {
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[0].mtx, NULL);
            }
            if (!(actor->anim.b.frame & 7)) {
                sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                esp_spawn_basic((((actor_rand_u8() & 1) + G5_ESP_VARIANT_LARGE) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[0].mtx, &sv);
            }
        }
        if (actor->pos_y >= -G5_DEATH_FLOOR_MARGIN) {
            actor->pos_y -= actor->timer.s;
            actor->timer.s = (s16)(actor->timer.s * -1) >> 4;
            if (--actor->phase_cnt.s == -1) {
                actor->state.b.step = 5;
                actor->timer.s = G5_DEATH_WRITHE_TIME;
            }
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[0].mtx, NULL);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[1].mtx, NULL);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[2].mtx, NULL);
            sndmgr_queue_actor_sfx(1, actor);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(G5_RUMBLE_SMASH_DUR, G5_RUMBLE_HEAVY_POWER, 0);
        }
        break;
    case G5_TENT_DEATH_WRITHE:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW) != 0) {
            actor->anim.word = (((actor_rand_u8() & 1) + G5_ANIM_ID_DEATH_WRITHE_BASE) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_63;
        }
        if (--actor->timer.s == -1) {
            s32 r = (s32)(actor_rand_u8() & BYTE_MASK) + (s32)(actor_rand_u8() & BYTE_MASK);
            actor->state.b.step = 6;
            actor->anim.word = (((r % 3) + 9) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_127;
        }
        if (!(actor->timer.u & 3)) {
            p->tint_color -= G5_TINT_RGB_STEP;
            p->rgba_color = camutil_bswap32(p->tint_color) | BYTE_MASK;
        }
        if (!(actor->anim.b.frame & 1)) {
            sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[0].mtx, &sv);
        }
        break;
    case G5_TENT_DEATH_SHRIVEL:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_VERY_SLOW);
        p->scale_x.s -= 6;
        p->scale_y -= G5_SCALE_SHRIVEL_Y;
        p->scale_z += G5_SCALE_SHRIVEL_Z;
        if ((p->tint_color & BYTE_MASK) != G5_TINT_BLUE_MIN) {
            p->tint_color -= 1;
        }
        if (p->tint_color & G5_TINT_GREEN_MASK) {
            p->tint_color -= G5_TINT_GREEN_STEP;
        }
        if ((p->tint_color & G5_TINT_RED_MASK) != G5_TINT_RED_MIN) {
            p->tint_color -= G5_TINT_RED_STEP;
        }
        p->rgba_color = camutil_bswap32(p->tint_color) | BYTE_MASK;
        if (actor->anim.b.blend == G5_ANIM_SHRIVEL_END_BLEND) {
            actor->state.b.step = 7;
        }
        break;
    case G5_TENT_DEATH_DONE:
        break;
    }
}

void g5_tentacle_dormant_think_noop(void) {

}

void g5_tentacle_dormant_pose(G5DormantPoseActor *actor, s32 anim_a, s32 anim_b) {

    G5DormantPartScale *sub = (G5DormantPartScale *)F5_PTR_GET(actor->parts, void);

    switch (((u8 *)actor)[6]) {
    case G5_TENT_DORMANT_WAIT:
        actor->anim_cmd = G5_ANIM_DORMANT_POSE;
        actor->rot_z = 0;
        actor->rot_y = 0;
        actor->rot_x = 0;
        actor->flags |= BE_FLAG_VISIBLE;
        *F5_PTR_GET(((G5DormantGameState *)g_game_state)->enemy_slots[actor->tentacle_idx + 7], u32) |= BE_FLAG_VISIBLE;
        sub->scale_x = FX_ONE;
        if (actor->trigger_flags & 1) {
            ((u8 *)actor)[6] = 1;
        }
        break;
    case G5_TENT_DORMANT_WAKE:
        ((u8 *)actor)[6] += skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        break;
    case G5_TENT_DORMANT_EXIT:
        actor->state_word = G5_TENT_RTN_DORMANT_EXIT;
        actor->active_flag = 0;
        sub->scale_x = 0;
        actor->flags &= ~BE_FLAG_VISIBLE;
        *F5_PTR_GET(((G5DormantGameState *)g_game_state)->enemy_slots[actor->tentacle_idx + 7], u32) &= ~BE_FLAG_VISIBLE;
        break;
    }
}

void g5_tentacle_damage_dispatch(G5TentacleDispatchActor *actor, s32 anim_a, s32 anim_b) {
    F5_FPTR_GET(k_g5_tentacle_damage_react_tbl[actor->sub_state - 1][actor->hit_zone], k_g5_tentacle_damage_react_tbl_PcFn)(actor, anim_a, anim_b);
}

void g5_tentacle_damage_a_noop(void) {

}

void g5_tentacle_damage_b_noop(void) {

}

void g5_tentacle_death_dispatch(G5TentacleDispatchActor *actor, s32 anim_a, s32 anim_b) {

    s32 row = actor->sub_state - 1;
    s32 col = actor->hit_zone;

    F5_FPTR_GET(k_g5_tentacle_death_hit_tbl[row * 9 + col], G5TentacleStateFn)(actor, anim_a, anim_b, col);
}

void g5_tentacle_death_noop(void) {

}

void g5_tentacle_attack_dispatch(G5TentacleDispatchActor *actor) {

    F5_FPTR_GET(k_g5_tentacle_death_hit_tbl[actor->sub_state], G5TentacleStateFn)();
}

void g5_tentacle_attack_noop(void) {

}

void g5_tentacle_corpse_noop(void) {

}

void g5_tentacle_player_hit_dispatch(G5TentacleDispatchActor *player) {

    F5_FPTR_GET(k_g5_tentacle_death_hit_tbl[player->sub_state], G5TentacleStateFn)();
}

void g5_tentacle_player_hit_knockback(G5PlayerKnockbackActor *player) {

    MATRIX mtx;
    SVECTOR sv;

    switch (player->state.b.b2) {
    case G5_PL_KNOCKBACK_INIT:
        player->state.b.b2 = 1;
        player->anim_cmd = (((player->state.b.b1 & 1) + 3) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_BLEND;
        player->invuln_timer |= S8_SIGN_BIT;
        sndmgr_queue_sfx_3d((((player->state.b.b1 & 1) + 1) << 16) | G5_SFX3D_PL_HIT_BASE, &player->x.l);
        player->room_flags |= G5_PL_ROOM_HIT_BITS;
        sv.vy = actor_atan2_xz(player->x.s.lo, player->z.s.lo, F5_PTR_GET(((G5PlayerKnockbackGameState *)g_game_state)->boss_actor, G5PlayerKnockbackActor)->x.s.lo, F5_PTR_GET(((G5PlayerKnockbackGameState *)g_game_state)->boss_actor, G5PlayerKnockbackActor)->z.s.lo);
        sv.vx = 0;
        sv.vz = 0;
        gte_rot_matrix_yxz(&sv, &mtx);
        sv.vx = G5_PL_KNOCKBACK_VEL;
        sv.vy = 0;
        gte_apply_matrix_sv_asm(&mtx, &sv, &player->vel_x);
    case G5_PL_KNOCKBACK_SLIDE:
        player->state.b.b2 += skelanim_step_euler_keyframe(player, F5_PTR(void, player->anim_ptr_a), F5_PTR(void, player->anim_ptr_b), G5_SKEL_STEP_PL_NORMAL);
        player->x.l += player->vel_x;
        player->z.l += player->vel_z;
        player->vel_x >>= 1;
        player->vel_z >>= 1;
        break;
    case G5_PL_KNOCKBACK_RECOVER:
        player->state.w = RE2_RTN_MOVE_0;
        player->invuln_timer = 0;
        player->room_flags &= ~G5_PL_ROOM_HIT_BITS;
        break;
    }
}

void g5_tentacle_player_hit_launch(G5PlayerLaunchActor *player, s32 anim_a, s32 anim_b) {


    switch (player->routine.b.b2) {
    case G5_PL_LAUNCH_INIT:
        player->anim_cmd = G5_PL_ANIM_LAUNCH;
        player->routine.b.b2 = 1;
        player->vel_x = G5_PL_KNOCKBACK_VEL;
        player->vel_z = 0;
        ((G5PlayerLaunchGameState *)g_game_state)->event_flags |= G5_EVENT_FLAG_PL_HIT;
        player->room_flags = 1;
        player->invuln_timer |= S8_SIGN_BIT;
        player->flags |= BE_FLAG_VISIBLE;
        sndmgr_queue_sfx_3d(G5_SFX3D_PL_LAUNCH, &player->pos_x);
        player->phase_cnt = 5;
    case G5_PL_LAUNCH_FLY_ANIM:
        player->routine.b.b2 += skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE);
    case G5_PL_LAUNCH_FLY_WAIT:
        player->pos_x -= G5_PL_LAUNCH_PUSH_X;
        if (player->phase_cnt != 0) {
            player->phase_cnt--;
        }
        if ((player->move_flags & 1) && player->phase_cnt == 0) {
            player->routine.b.b2 = 3;
            player->anim_cmd = G5_ANIM_FLAGS_BLEND;
            player->vel_x = 0;
            sndmgr_queue_sfx_3d(G5_SFX3D_PL_SLAM, &player->pos_x);
            sndmgr_queue_sfx_3d(G5_SFX3D_PL_WALL_THUD, &player->pos_x);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, G5_RUMBLE_HEAVY_POWER, 0);
        }
        break;
    case G5_PL_LAUNCH_LAND:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE) != 0) {
            player->anim_cmd = G5_PL_ANIM_RECOVER;
            player->routine.b.b2 = 4;
        }
        break;
    case G5_PL_LAUNCH_DOWN:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE) != 0) {
            player->anim_cmd = G5_PL_ANIM_STAND_UP;
            player->routine.b.b2 = 5;
            player->room_flags = 0;
            player->flags &= ~BE_FLAG_VISIBLE;
            player->invuln_timer &= BIT_MASK_7;
            ((G5PlayerLaunchGameState *)g_game_state)->event_flags &= ~G5_EVENT_FLAG_PL_HIT;
        }
        break;
    case G5_PL_LAUNCH_STAND_UP:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, player->anim_ptr_a), F5_PTR(void, player->anim_ptr_b), G5_SKEL_STEP_PL_REVERSE) != 0) {
            player->routine.w = RE2_RTN_MOVE_0;
        }
        break;
    }
    actor_apply_local_vel_xz(player, ANGLE_180);
}

void g5_tentacle_player_hit_slam_a(G5PlayerSlamAActor *player, s32 anim_a, s32 anim_b) {

    MATRIX mtx;
    SVECTOR sv;

    switch (player->state.b.step) {
    case G5_PL_SLAM_INIT:
        player->anim_cmd = G5_PL_ANIM_SLAM_A;
        player->state.b.step = 1;
        player->invuln_timer |= S8_SIGN_BIT;
        sndmgr_queue_sfx_3d(G5_SFX3D_PL_SLAM, &player->pos_x);
        player->room_flags |= G5_PL_ROOM_HIT_BITS;
        sv.vy = actor_atan2_xz(((s16 *)&player->pos_x)[1], ((s16 *)&player->pos_z)[1], F5_PTR_GET(((G5PlayerSlamAGameState *)g_game_state)->boss_actor, G5BossPosRef)->pos_x_lo, F5_PTR_GET(((G5PlayerSlamAGameState *)g_game_state)->boss_actor, G5BossPosRef)->pos_z_lo);
        sv.vx = 0;
        sv.vz = 0;
        gte_rot_matrix_yxz(&sv, &mtx);
        sv.vx = G5_PL_SLAM_VEL;
        sv.vy = 0;
        gte_apply_matrix_sv_asm(&mtx, &sv, &player->vel_x);
    case G5_PL_SLAM_KNOCK:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_FAST) != 0) {
            player->anim_cmd = G5_PL_ANIM_DOWN;
            player->state.b.step = 2;
            player->timer = G5_PL_SLAM_DOWN_TIME;
        }
        player->pos_x += player->vel_x;
        player->pos_z += player->vel_z;
        player->vel_x >>= 1;
        player->vel_z >>= 1;
        break;
    case G5_PL_SLAM_DOWN_WAIT:
        skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE);
        if (--player->timer == -1) {
            player->anim_cmd = G5_PL_ANIM_RECOVER;
            player->state.b.step = 3;
        }
        break;
    case G5_PL_SLAM_RECOVER:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE) != 0) {
            player->anim_cmd = G5_PL_ANIM_STAND_UP;
            player->state.b.step = 4;
            player->room_flags = 0;
            player->flags &= ~BE_FLAG_VISIBLE;
            player->invuln_timer &= BIT_MASK_7;
            ((G5PlayerSlamAGameState *)g_game_state)->event_flags &= ~G5_EVENT_FLAG_PL_HIT;
        }
        break;
    case G5_PL_SLAM_STAND_UP:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, player->anim_ptr_a), F5_PTR(void, player->anim_ptr_b), G5_SKEL_STEP_PL_REVERSE) != 0) {
            player->state.word = RE2_RTN_MOVE_0;
        }
        break;
    }
}

void g5_tentacle_player_hit_slam_b(G5PlayerSlamBActor *player, s32 anim_a, s32 anim_b) {

    MATRIX rot_mtx;
    G5PlayerSlamBVec3s knock_vec;

    switch (player->state.b.r2) {
        case G5_PL_SLAM_INIT:
            player->anim_cmd.word = G5_PL_ANIM_SLAM_B;
            player->state.b.r2 = 1;
            player->invuln_timer |= S8_SIGN_BIT;
            sndmgr_queue_sfx_3d(G5_SFX3D_PL_SLAM, &player->pos_x);
            player->room_flags |= G5_PL_ROOM_HIT_BITS;
            knock_vec.vy = actor_atan2_xz(player->pos_x.h.lo, player->pos_z.h.lo, F5_PTR_GET(((G5PlayerSlamBGameState *)g_game_state)->boss_actor, G5BossPosSplitRef)->pos_x.h.lo, F5_PTR_GET(((G5PlayerSlamBGameState *)g_game_state)->boss_actor, G5BossPosSplitRef)->pos_z.h.lo);
            knock_vec.vx = 0;
            knock_vec.vz = 0;
            gte_rot_matrix_yxz(&knock_vec, &rot_mtx);
            knock_vec.vx = G5_PL_SLAM_VEL;
            knock_vec.vy = 0;
            gte_apply_matrix_sv_asm(&rot_mtx, &knock_vec, &player->vel_x);
        case G5_PL_SLAM_KNOCK:
            if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_FAST) != 0) {
                player->anim_cmd.word = G5_PL_ANIM_DOWN;
                player->state.b.r2 = 2;
                player->timer = G5_PL_SLAM_DOWN_TIME;
            }
            player->pos_x.w += player->vel_x;
            player->pos_z.w += player->vel_z;
            player->vel_x >>= 1;
            player->vel_z >>= 1;
            if (player->anim_cmd.bytes.b1 == 3 || player->anim_cmd.bytes.b1 == G5_PL_SLAM_STEP_SFX_FRAME_2) {
                sndmgr_play_footstep_sfx(2, 0, player);
            }
            break;
        case G5_PL_SLAM_DOWN_WAIT:
            skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE);
            player->timer--;
            if (player->timer == -1) {
                player->anim_cmd.word = G5_PL_ANIM_RECOVER;
                player->state.b.r2 = 3;
            }
            break;
        case G5_PL_SLAM_RECOVER:
            if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE) != 0) {
                player->anim_cmd.word = G5_PL_ANIM_STAND_UP;
                player->state.b.r2 = 4;
                player->room_flags = 0;
                player->flags &= ~BE_FLAG_VISIBLE;
                player->invuln_timer &= BIT_MASK_7;
                ((G5PlayerSlamBGameState *)g_game_state)->event_flags &= ~G5_EVENT_FLAG_PL_HIT;
            }
            break;
        case G5_PL_SLAM_STAND_UP:
            if (skelanim_step_euler_keyframe(player, F5_PTR(void, player->anim_ptr_a), F5_PTR(void, player->anim_ptr_b), G5_SKEL_STEP_PL_REVERSE) != 0) {
                player->state.word = RE2_RTN_MOVE_0;
            }
            break;
    }
}

void g5_tentacle_player_dead_dispatch(G5TentacleDispatchActor *player) {
    F5_FPTR_GET(k_g5_tentacle_pl_dead_tbl[player->sub_state], G5TentacleStateFn)();
}

void g5_tentacle_update_chain_mtx(void *actor, void *parts) {

    u8 *actor_base = (u8 *)actor;
    u8 *parts_base = (u8 *)parts;
    void *root_mtx;
    void *part0_mtx;
    void *part1_mtx;
    void *part2_mtx;

    root_mtx = actor_base + G5_ACTOR_OFS_ROOT_MTX;
    gte_rot_matrix_yxz(actor_base + G5_ACTOR_OFS_ROT, root_mtx);
    part0_mtx = parts_base + G5_PART_OFS_WORLD_MTX(0);
    gte_comp_matrix_asm(root_mtx, parts_base + G5_PART_OFS_LOCAL_MTX(0), part0_mtx);
    part1_mtx = parts_base + G5_PART_OFS_WORLD_MTX(1);
    gte_comp_matrix_asm(part0_mtx, parts_base + G5_PART_OFS_LOCAL_MTX(1), part1_mtx);
    part2_mtx = parts_base + G5_PART_OFS_WORLD_MTX(2);
    gte_comp_matrix_asm(part1_mtx, parts_base + G5_PART_OFS_LOCAL_MTX(2), part2_mtx);
    gte_comp_matrix_asm(part2_mtx, parts_base + G5_PART_OFS_LOCAL_MTX(3), parts_base + G5_PART_OFS_WORLD_MTX(3));
}

void g5_tentacle_update_part_rot(void *actor, void *parts) {

    u8 *parts_base = (u8 *)parts;

    gte_rot_matrix_yxz(parts_base + G5_PART_OFS_ROT(0), parts_base + G5_PART_OFS_LOCAL_MTX(0));
    gte_rot_matrix_yxz(parts_base + G5_PART_OFS_ROT(1), parts_base + G5_PART_OFS_LOCAL_MTX(1));
    gte_rot_matrix_yxz(parts_base + G5_PART_OFS_ROT(2), parts_base + G5_PART_OFS_LOCAL_MTX(2));
    gte_rot_matrix_yxz(parts_base + G5_PART_OFS_ROT(3), parts_base + G5_PART_OFS_LOCAL_MTX(3));
}

s32 g5_tentacle_init_morph(G5MorphActor *actor, s32 blend_buf) {
    return F5_PTR_ADDR(skin_alloc_joint_blend_bufs(actor, F5_PTR_GET(actor->parts, G5MorphPart), &g_g5_tentacle_skin_joint_2, skin_alloc_joint_blend_bufs(actor, F5_PTR_GET(actor->parts, G5MorphPart), &g_g5_tentacle_skin_joint_1, skin_alloc_joint_blend_bufs(actor, F5_PTR_GET(actor->parts, G5MorphPart), &g_g5_tentacle_skin_joint_0, F5_PTR(void, blend_buf)))));
}

void g5_tentacle_step_morph(G5MorphActor *actor) {
    G5MorphPart *parts;
    s32 i;
    s32 n;

    parts = F5_PTR_GET(actor->parts, G5MorphPart);
    skin_blend_joint_vertices(actor, parts, &g_g5_tentacle_skin_joint_0);
    skin_blend_joint_vertices(actor, parts, &g_g5_tentacle_skin_joint_1);
    skin_blend_joint_vertices(actor, parts, &g_g5_tentacle_skin_joint_2);
    if (g_gfx_camera_state.morph_refresh_step != 0) {
        g_gfx_camera_state.morph_refresh_step += 1;
        if (g_gfx_camera_state.morph_refresh_step == 8) {
            g_gfx_camera_state.morph_refresh_step = 0;
        }
        n = F5_PTR_GET(F5_PTR_GET(parts->mesh_tbl, G5MorphMeshTable)->mesh_data, G5MorphMeshData)->vtx_count;
        for (i = 0; i < n; i++) {
        }
    }
    skin_submit_scaled_part_dl(actor, parts);
}

void g5_tentacle_turn_pitch(G5PitchTurnActor *actor, s32 target_y, s32 target_z, s32 turn_speed) {

    s32 target;
    s32 diff;
    u16 cur;

    target = actor_atan2_xz(actor->pos_y_lo, (s16)(-actor->pos_z_lo), (s16)target_y, (s16)(-target_z));
    cur = actor->rot_x;
    diff = (turn_speed + (target - cur)) & ANGLE_MASK;
    if (diff < ((s16)turn_speed * 2)) {
        actor->rot_x = target;
    } else {
        actor->rot_x = cur - turn_speed;
        if ((u32)diff < G5_PITCH_HALF_TURN_U) {
            s32 d = turn_speed * 2;
            actor->rot_x = (cur - turn_speed) + d;
            if (d & 1) {
                actor->rot_x = (u16)(turn_speed ^ (turn_speed >> 1) ^ (turn_speed >> 2));
            }
        }
    }
}

void g5_tentacle_update_base_hitbox(G5BaseHitboxActor *actor) {

    G5Vec3s d;
    G5HitboxPartPos *p0 = F5_PTR_GET(actor->parts, G5HitboxPartPos);
    G5HitboxPartPos *p1 = &p0[1];

    actor->col_cyl0_x.l = p1->world_x;
    actor->col_cyl0_y.l = p1->world_y;
    actor->col_cyl0_z.l = p1->world_z;
    actor->col_cyl1_x.l = p0->world_x;
    actor->col_cyl1_y.l = p0->world_y;
    actor->col_cyl1_z.l = p0->world_z;
    d.x = actor->col_cyl1_x.h.lo - actor->col_cyl0_x.h.lo;
    d.y = actor->col_cyl1_y.h.lo - actor->col_cyl0_y.h.lo;
    d.z = actor->col_cyl1_z.h.lo - actor->col_cyl0_z.h.lo;
    actor->col_cyl2_x = actor->col_cyl0_x.l + (d.x >> 2);
    actor->col_cyl2_y = actor->col_cyl0_y.l + (d.y >> 2);
    actor->col_cyl2_z = actor->col_cyl0_z.l + (d.z >> 2);
    actor->col_cyl3_x = actor->col_cyl0_x.l + (d.x >> 1);
    actor->col_cyl3_y = actor->col_cyl0_y.l + (d.y >> 1);
    actor->col_cyl3_z = actor->col_cyl0_z.l + (d.z >> 1);
    actor->col_slot = INVALID_IDX_U8;
    actor->hit_bits &= G5_HIT_BITS_CLEAR_MASK;
    actor->hit_bits |= col_actor_vs_actor(&g_player_actor, actor) << 1;
}

void g5_tentacle_update_tip_hitbox(G5TipHitboxActor *actor) {

    G5TipHitboxVec3s seg_delta;
    G5TentacleActor *owner;
    G5TentacleSegment *parts;
    G5TentacleSegment *seg;

    owner = F5_PTR_GET(((G5TipHitboxGameState *)g_game_state)->enemy_slots[actor->tentacle_idx - 1], G5TentacleActor);
    parts = F5_PTR_GET(owner->parts, G5TentacleSegment);
    seg = &parts[3];
    actor->col_cyl0_x = seg->pos_x.w;
    actor->col_cyl0_y = seg->pos_y.w;
    actor->col_cyl0_z = seg->pos_z.w;
    seg = &parts[2];
    actor->col_cyl1_x.l = seg->pos_x.w;
    actor->col_cyl1_y.l = seg->pos_y.w;
    actor->col_cyl1_z.l = seg->pos_z.w;
    seg = &parts[1];
    actor->col_cyl2_x.l = seg->pos_x.w;
    actor->col_cyl2_y.l = seg->pos_y.w;
    actor->col_cyl2_z.l = seg->pos_z.w;
    seg_delta.vx = actor->col_cyl1_x.h.lo - actor->col_cyl2_x.h.lo;
    seg_delta.vy = actor->col_cyl1_y.h.lo - actor->col_cyl2_y.h.lo;
    seg_delta.vz = actor->col_cyl1_z.h.lo - actor->col_cyl2_z.h.lo;
    actor->col_cyl3_x = actor->col_cyl2_x.l + (seg_delta.vx >> 1);
    actor->col_cyl3_y = actor->col_cyl2_y.l + (seg_delta.vy >> 1);
    actor->col_cyl3_z = actor->col_cyl2_z.l + (seg_delta.vz >> 1);
    actor->col_slot = INVALID_IDX_U8;
    owner->hit_bits &= G5_HIT_BITS_CLEAR_MASK;
    owner->hit_bits |= col_actor_vs_actor(actor, &g_player_actor) * 6;
}

G5TipHitboxCloneActor *g5_tentacle_spawn_tip_hitbox(s32 spawn_id, G5TipHitboxCloneActor *src_actor) {

    G5SpawnHitboxGameState *g = (G5SpawnHitboxGameState *)g_game_state;
    F5_PTR_CELL(G5TipHitboxCloneActor) *slot;
    G5TipHitboxCloneActor *p;
    G5TipHitboxCloneActor *dst;
    s32 cnt;
    s32 i;
    s32 j;
    void *res;

    slot = g->enemy_slots;
    cnt = G5_ENEMY_SLOT_COUNT;
    while (F5_PTR_GET(*slot, G5TipHitboxCloneActor)->flags & BE_FLAG_ALIVE) {
        cnt--;
        slot++;
        if (cnt == 0) {
            break;
        }
    }
    if (slot >= F5_PTR_GET(g->game_block.em_slot_end, F5_PTR_CELL(G5TipHitboxCloneActor))) {
        F5_PTR_SET(g->game_block.em_slot_end, F5_PTR_CELL(G5TipHitboxCloneActor), slot + 1);
    }
    p = F5_PTR_GET(g->game_block.em_pool_cursor, G5TipHitboxCloneActor);
    F5_PTR_SET(*slot, G5TipHitboxCloneActor, p);
    g->game_block.em_spawn_count++;
    dst = p;
    dst->model_data_ptr = src_actor->model_data_ptr;
    dst->anim_ptr_b = src_actor->anim_ptr_b;
    dst->anim_ptr_a = src_actor->anim_ptr_a;
    dst->main_anim_b = src_actor->main_anim_b;
    dst->main_anim_a = src_actor->main_anim_a;
    dst->sub_anim_b = src_actor->sub_anim_b;
    dst->sub_anim_a = src_actor->sub_anim_a;
    dst->extra_anim_b = src_actor->extra_anim_b;
    dst->extra_anim_a = src_actor->extra_anim_a;
    dst->mesh_ptr = src_actor->mesh_ptr;
    dst->tint_color = G5_TINT_NEUTRAL_RGB;
    dst->rgba_color = G5_RGBA_NEUTRAL;
    dst->tex_variant = src_actor->tex_variant;
    dst->clut_base = src_actor->clut_base;
    dst->tex_page_base = src_actor->tex_page_base;
    dst->prim_ptr = dst->mesh_ptr + G5_MESH_PRIM_OFFSET;
    dst->actor_id = src_actor->actor_id;
    dst->attr_flags = src_actor->attr_flags;
    dst->floor_idx = src_actor->floor_idx;
    dst->ground_y = src_actor->ground_y;
    dst->user_ptr_0 = src_actor->user_ptr_0;
    dst->user_ptr_1 = src_actor->user_ptr_1;
    dst->actor_type = src_actor->actor_type;
    dst->col_cyl0_mtx = src_actor->col_cyl0_mtx;
    dst->col_cyl1_mtx = src_actor->col_cyl1_mtx;
    dst->col_cyl2_mtx = src_actor->col_cyl2_mtx;
    dst->aux_mtx = src_actor->aux_mtx;
    dst->aux_vec = src_actor->aux_vec;
    dst->model_hdr = src_actor->model_hdr;
    dst->init_pos_x = src_actor->init_pos_x;
    dst->init_pos_y = src_actor->init_pos_y;
    dst->init_pos_z = src_actor->init_pos_z;
    dst->body_radius = src_actor->body_radius;
    dst->part_count = src_actor->part_count;
    dst->active_flg = src_actor->active_flg;
    res = mdlutil_clone_model_instance(src_actor, p, dst + 1);
    dst->pos_x = src_actor->pos_x;
    dst->pos_y = src_actor->pos_y;
    dst->pos_z = src_actor->pos_z;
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
    dst->flags = BE_FLAG_ALIVE;
    dst->slot_idx = cnt;
    dst->state_word = 0;
    dst->ofs_z = 0;
    dst->invuln_timer = 0;
    dst->sight_flags = 0;
    dst->vel_pad = 0;
    dst->ofs_y = 0;
    dst->scale_x_init = 0;
    dst->scale_y_init = FX_ONE;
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
    F5_PTR_SET(g->game_block.em_pool_cursor, G5TipHitboxCloneActor, skelanim_assign_part_buffer(dst, res));
    if ((F5_PTR_ADDR(dst) << 1) & 1U) {
        s32 a = dst->model_data_ptr;
        s32 b = dst->anim_ptr_b;
        p = F5_PTR(G5TipHitboxCloneActor, dst->anim_ptr_a);
        dst->model_data_ptr = a + b;
        dst->anim_ptr_a = (s32)F5_PTR_ADDR(p);
        dst->anim_ptr_b = a - b;
    }
    return dst;
}

void g5_tentacle_update_rumble(G5RumbleActor *actor) {

    G5RumbleActor *p;
    u32 tmp;
    u32 f;

    F5_PTR_GET(((G5RumbleGameState *)g_game_state)->boss_actor, G5RumbleActor)->rumble_mask &= ~(2 << actor->tentacle_idx);
    tmp = actor->shake_timer;
    if (tmp != 0) {
        actor->shake_timer = tmp - 1;
        p = F5_PTR_GET(((G5RumbleGameState *)g_game_state)->boss_actor, G5RumbleActor);
        tmp = actor->tentacle_idx;
        f = p->rumble_mask;
        f |= (2 << tmp);
        p->rumble_mask = f;
#if defined(__mips__) || defined(_MIPS_SZPTR)
        ((void (*)(s32, s32, s32, void *))pad_rumble_add_large)(3, G5_RUMBLE_SHAKE_POWER, 0, p);
#else
        pad_rumble_add_large(3, G5_RUMBLE_SHAKE_POWER, 0);
#endif
        pad_rumble_add_ramp(G5_RUMBLE_SHAKE_RAMP_DUR, G5_RUMBLE_SHAKE_POWER, 0, 3);
    } else if (((F5_PTR_ADDR(actor) << 1) & 1U) != 0) {
        f = actor->tentacle_idx;
        actor->rumble_mask = f;
    }
}

void g5_tentacle_update_tip_vis(G5TipVisActor *actor) {
    switch (actor->tip_vis_state) {
    case G5_TENT_TIP_VIS_HIDDEN:
        break;
    case G5_TENT_TIP_VIS_SHOW:
        F5_PTR_GET(actor->parts, G5TentacleSegment)[4].flags = (F5_PTR_GET(actor->parts, G5TentacleSegment)[4].flags & ~G5_PART_FLAG_HIDDEN) | G5_PART_FLAG_TIP_ACTIVE;
        actor->tip_vis_state = 2U;
        actor->tip_vis_timer = G5_TIP_VIS_HOLD_TIME_U;
    case G5_TENT_TIP_VIS_HOLD:
        if (--actor->tip_vis_timer == INVALID_IDX_U16) {
            actor->tip_vis_state = 3U;
        }
        break;
    case G5_TENT_TIP_VIS_HIDE:
        F5_PTR_GET(actor->parts, G5TentacleSegment)[4].flags = (F5_PTR_GET(actor->parts, G5TentacleSegment)[4].flags | G5_PART_FLAG_HIDDEN) & ~G5_PART_FLAG_TIP_ACTIVE;
        actor->tip_vis_state = 0U;
        break;
    }
}
