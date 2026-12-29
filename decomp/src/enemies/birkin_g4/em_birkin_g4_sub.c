/* enemies/birkin_g4/em_birkin_g4_sub.c (30 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Birkin G4 actor flags, part indices, animations, SFX, and VFX constants */
#define G4_FLAG_ALT_JUMP_SIDE          0x0020
#define G4_FLAG_DEATH_ACTIVE           0x0040
#define G4_FLAG_ABORT_DEATH            0x0080
#define G4_FLAG_RESUMED_AI             0x0100
#define G4_FLAG_MELT_DONE              0x0800
#define G4_FLAG_COLLAPSE_LOCKED        0x1000
#define G4_BOSS_FLAG_DEAD              0x0004
#define G4_GAME_FLAG_GRAPPLE_LOCK      0x0040

#define G4_PART_TORSO                  10
#define G4_PART_HEAD                   26
#define G4_PART_WORLD_MTX_OFF          0x38
#define G4_PART_FLAG_STAINED           0x0080
#define G4_PART_FLAG_SCALED            0x0400
#define G4_PART_FLAG_DETACHED          0x4000

#define G4_ANIM_DEAD_SLASH             0x00000700
#define G4_ANIM_MAUL_GRAB              0x01000700
#define G4_ANIM_MAUL_THROW             0x02000000
#define G4_ANIM_DEAD_MAUL_SETTLE       0x02550F00
#define G4_ANIM_MAUL_RECOVER           0x06000700
#define G4_ANIM_DEATH_COLLAPSE         0x11000700
#define G4_ANIM_DEATH_MELT             0x1C000700
#define G4_ANIM_STEP_SLOW              0x0100
#define G4_ANIM_STEP_NORMAL            0x0200
#define G4_ANIM_STEP_FAST              0x0400
#define G4_ANIM_STEP_RECOVER           0x00010200
#define G4_ANIM_EVT_FOOTSTEP           0x00010000

#define G4_SFX_DEATH_ROAR              13
#define G4_SFX_MAUL_CRUSH              0x04000001
#define G4_SFX_MAUL_BITE               0x04010001
#define G4_SFX_MAUL_THROW              0x04020001

#define G4_DEATH_BLOOD_OFS_X_HIGH      200
#define G4_DEATH_BLOOD_OFS_Y_HIGH      200
#define G4_DEATH_BLOOD_OFS_X2_HIGH     300
#define G4_DEATH_BLOOD_OFS_X_LOW       150
#define G4_DEATH_BLOOD_OFS_Y_LOW       800
#define G4_DEATH_BLOOD_OFS_Y2_LOW      700
#define G4_ESP_BLOOD_BURST_BASE        0x17D0
#define G4_ESP_BLOOD_ALT_BIT           0x00010000
#define G4_BLOOD_JITTER_OFS            64
#define G4_ESP_ANGLE_SCALE             16

#define G4_COLLAPSE_SPRAY_START_FRAME  11
#define G4_COLLAPSE_SPRAY_LEN_U        0x4FU
#define G4_COLLAPSE_DRIP_START_FRAME   91
#define G4_COLLAPSE_HEAD_SPRAY_1_FRAME 6
#define G4_COLLAPSE_HEAD_SPRAY_2_FRAME 61
#define G4_COLLAPSE_HEAD_SPRAY_LEN_U   0x1DU
#define G4_COLLAPSE_STAIN_FRAME        50
#define G4_COLLAPSE_MORPH_START_FRAME  61
#define G4_STAIN_RATE_DEATH            0x30
#define G4_STAIN_COLOR_DARK            0x00202020
#define G4_STAIN_RATE_SLASH            0x40
#define G4_STAIN_COLOR_SLASH           0x30

#define G4_TORSO_BLOOD_X_CENTER        0x039D
#define G4_TORSO_BLOOD_X_INNER         0x0145
#define G4_TORSO_BLOOD_YZ_CENTER       0x007D
#define G4_ESP_COLLAPSE_BASE_1         0x13E8
#define G4_ESP_COLLAPSE_BASE_2         0x0C18
#define G4_ESP_COLLAPSE_BASE_3         0x1000
#define G4_ESP_COLLAPSE_BASE_4         0x0830
#define G4_ESP_HEAD_TYPE_BASE          0x10
#define G4_HEAD_BLOOD_X_FAR            300
#define G4_HEAD_BLOOD_X_NEAR           200
#define G4_HEAD_BLOOD_Y_COLLAPSE       0x019E
#define G4_HEAD_BLOOD_Y_MELT           0x016C
#define G4_HEAD_BLOOD_Z_CENTER         0x0040

#define G4_DEATH_SHADOW_COLOR_INIT     0x80808000
#define G4_SHADOW_RGB_INC              0x00010100
#define G4_SHADOW_ALPHA_DEC            0x01000000
#define G4_SHADOW_GREEN_MASK           0x00FF0000
#define G4_SHADOW_GREEN_MAX_U          0x00BF0000U
#define G4_SHADOW_KEEP_RB_MASK         0xFF0000FF
#define G4_SHADOW_GB_CLAMP             0x00BFBF00
#define G4_SHADOW_ALPHA_MASK           0xFF000000
#define G4_SHADOW_ALPHA_MIN_U          0x0FFFFFFFU
#define G4_SHADOW_RGB_MASK             0x00FFFFFF
#define G4_SHADOW_ALPHA_CLAMP          0x10000000

#define G4_SHAKE_TIMER_MIN             10
#define G4_MELT_PART_SCALE_MIN         0x0081
#define G4_MELT_HEAD_DRIP_MAX_FRAME    30
#define G4_MELT_HEAD_SCALE_STEP        16
#define G4_MORPH_HALF_MAX_PLUS_ONE     0x0801
#define G4_MORPH_MELT_DONE_THRESH      0x13E9

#define G4_MAUL_GRAB_TURN_STEP         0x0100
#define G4_MAUL_THROW_YAW_OFS          300
#define G4_DEAD_MAUL_THROW_YAW_OFS     100
#define G4_MAUL_BLOOD_OFS              0x0100
#define G4_DEAD_MAUL_BLOOD_MAX_FRAME   10
#define G4_DEAD_MAUL_CRUSH_FRAME       30
#define G4_DEAD_MAUL_THROW_END_FRAME   35
#define G4_DEAD_SLASH_BLEED_MAX_FRAME  60
#define G4_SLASH_PART_ATTACH_BASE      18
#define G4_SLASH_PART_LOCAL_Y          600
#define G4_SLASH_PART_LOCAL_Z          300
#define G4_ESP_SLASH_BLOOD_A           0x00001F40
#define G4_ESP_SLASH_BLOOD_B           0x00021F40
#define G4_ESP_SLASH_DRIP_A            0x07D0
#define G4_ESP_SLASH_DRIP_B            0x0FA0

#define G4_RUMBLE_POWER_MAX            250
#define G4_RUMBLE_POWER_MED            120
#define G4_RUMBLE_DUR_SHORT            30
#define G4_RUMBLE_DUR_RAMP             60
#define G4_RUMBLE_DUR_LONG             120
#define G4_RUMBLE_DELAY_1              10
#define G4_RUMBLE_DELAY_2              23
#define G4_RUMBLE_DELAY_3              40
#define G4_RUMBLE_DELAY_4              72

/* Jaw morph, head aim, wall-kick, and arena leap/jump-node constants */
#define G4_ANGLE_180_U                 0x0800U
#define G4_JAW_PHASE_MAX               0x3F
#define G4_JAW_INIT_SPEED              120
#define G4_JAW_CURVE_SCALE             16
#define G4_JAW_ROAR_WEIGHT_A_MAX       0x0C00
#define G4_JAW_ROAR_CHOMP_COUNT        10
#define G4_JAW_ROAR_CLOSE_ACCEL        32
#define G4_JAW_ROAR_CLOSE_MAX_SPD      256
#define G4_JAW_ROAR_OPEN_MAX_SPD       64
#define G4_JAW_ROAR_RELAX_STEP         32
#define G4_JAW_ROAR_TARGET_SUB         0x0264
#define G4_JAW_ROAR_TARGET_ADD         0x02C8
#define G4_JAW_SNAP_MIN_WEIGHT         0x0338
#define G4_JAW_GNASH_INIT_REPEAT       120
#define G4_JAW_GNASH_TARGET_INIT       0x0080
#define G4_JAW_GNASH_TARGET_NEG        0x0138
#define G4_JAW_GNASH_TARGET_POS        0x0178
#define G4_JAW_GNASH_MAX_SPD           256
#define G4_JAW_BONE_PAIR_SUM           11

#define G4_HEAD_YAW_HALF_PLUS_ONE      0x0801
#define G4_HEAD_PITCH_MIN              0x02C8
#define G4_LEAP_COL_RADIUS             1400
#define G4_LEAP_COL_HEIGHT             1280
#define G4_ARENA_WEST_BOUND_X          15000
#define G4_ARENA_EAST_BOUND_X          11799
#define G4_CRATE_JUMP_TURN_THRESH      0x0270

typedef enum BirkinG4DeathCollapseStep {
    BIRKIN_G4_DEATH_INIT = 0,
    BIRKIN_G4_DEATH_COLLAPSE_ANIM = 1,
    BIRKIN_G4_DEATH_MUTATE_MELT = 2,
    BIRKIN_G4_DEATH_DONE = 3
} BirkinG4DeathCollapseStep;

typedef enum BirkinG4PlHitMaulStep {
    BIRKIN_G4_MAUL_HIT_INIT = 0,
    BIRKIN_G4_MAUL_HIT_GRAB_ALIGN = 1,
    BIRKIN_G4_MAUL_HIT_CHOMP = 2,
    BIRKIN_G4_MAUL_HIT_THROW_START = 3,
    BIRKIN_G4_MAUL_HIT_THROW_SLIDE = 4,
    BIRKIN_G4_MAUL_HIT_RECOVER_START = 5,
    BIRKIN_G4_MAUL_HIT_RECOVER_ANIM = 6
} BirkinG4PlHitMaulStep;

typedef enum BirkinG4PlDeadSlashStep {
    BIRKIN_G4_DEAD_SLASH_INIT = 0,
    BIRKIN_G4_DEAD_SLASH_ANIM = 1,
    BIRKIN_G4_DEAD_SLASH_DONE = 2
} BirkinG4PlDeadSlashStep;

typedef enum BirkinG4PlDeadMaulStep {
    BIRKIN_G4_DEAD_MAUL_INIT = 0,
    BIRKIN_G4_DEAD_MAUL_GRAB_ALIGN = 1,
    BIRKIN_G4_DEAD_MAUL_CHOMP = 2,
    BIRKIN_G4_DEAD_MAUL_THROW_START = 3,
    BIRKIN_G4_DEAD_MAUL_THROW_SLIDE = 4,
    BIRKIN_G4_DEAD_MAUL_SETTLE = 5,
    BIRKIN_G4_DEAD_MAUL_DONE = 6
} BirkinG4PlDeadMaulStep;

typedef enum BirkinG4JawIdleStep {
    BIRKIN_G4_JAW_IDLE_INIT = 0,
    BIRKIN_G4_JAW_IDLE_PULSE_C = 1,
    BIRKIN_G4_JAW_IDLE_PULSE_A = 2,
    BIRKIN_G4_JAW_IDLE_PULSE_B = 3
} BirkinG4JawIdleStep;

typedef enum BirkinG4JawRoarStep {
    BIRKIN_G4_JAW_ROAR_INIT = 0,
    BIRKIN_G4_JAW_ROAR_WIDEN = 1,
    BIRKIN_G4_JAW_ROAR_OPEN_FULL = 2,
    BIRKIN_G4_JAW_ROAR_CHOMP_CLOSE = 3,
    BIRKIN_G4_JAW_ROAR_CHOMP_OPEN = 4,
    BIRKIN_G4_JAW_ROAR_RELAX = 5
} BirkinG4JawRoarStep;

typedef enum BirkinG4JawSlowOpenStep {
    BIRKIN_G4_JAW_SLOW_OPEN_INIT = 0,
    BIRKIN_G4_JAW_SLOW_OPEN_MOVE = 1
} BirkinG4JawSlowOpenStep;

typedef enum BirkinG4JawSnapShutStep {
    BIRKIN_G4_JAW_SNAP_INIT = 0,
    BIRKIN_G4_JAW_SNAP_CLAMP = 1,
    BIRKIN_G4_JAW_SNAP_REBOUND = 2,
    BIRKIN_G4_JAW_SNAP_DONE = 3
} BirkinG4JawSnapShutStep;

typedef enum BirkinG4JawFastOpenStep {
    BIRKIN_G4_JAW_FAST_OPEN_INIT = 0,
    BIRKIN_G4_JAW_FAST_OPEN_MOVE = 1
} BirkinG4JawFastOpenStep;

typedef enum BirkinG4JawCloseStep {
    BIRKIN_G4_JAW_CLOSE_INIT = 0,
    BIRKIN_G4_JAW_CLOSE_MOVE = 1
} BirkinG4JawCloseStep;

typedef enum BirkinG4JawGnashStep {
    BIRKIN_G4_JAW_GNASH_INIT = 0,
    BIRKIN_G4_JAW_GNASH_SWING_POS = 1,
    BIRKIN_G4_JAW_GNASH_SWING_NEG = 2
} BirkinG4JawGnashStep;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x1C];
    s16 morph_blend;
} SubMat;
typedef struct {
    u32 be_flag;
    u8 pad04[0x34];
    u8 world_mtx[0x14];
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } world_x;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } world_y;
    union {
        s32 w;
        struct { s16 hi, lo; } h;
    } world_z;
    u8 pad58[0xC8];
    F5_PTR_CELL(SubMat) morph_weights;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[6];
    s32 stain_rate;
    s32 stain_color;
    u8 pad138[0x40];
} Part;
typedef struct {
    u32 be_flag;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } routine;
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
    u8 pad34[0x1AC];
    u16 move_speed;
    u8 pad1E2[6];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim;
    u8 pad1EC[0xA];
    s16 target_yaw;
    u8 pad1F8[0xE];
    s8 shake_idx;
    s8 shake_timer;
    s32 shadow_slot;
    u8 pad20C[0x28];
    F5_PTR_CELL(Part) parts;
    u8 pad238[0x24];
    u8 grapple_flag;
    u8 pad25D[0x11];
    u8 hit_part_id;
    u8 invuln_flags;
    u16 boss_flags;
    u8 pad272[8];
    s16 head_scale;
    u8 pad27C[0x1C];
    s32 saved_routine;
    u8 pad29C[0x1A];
    u16 g4_flags;
    u8 pad2B8[4];
    s8 heavy_hit_flag;
} Work;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } pl_pos_x;
        u8 pad1AAC[4];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } pl_pos_z;
    } s18000;
} GameState;
typedef struct {
    s16 a[8];
} BirkinG4CollapseTbl;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG4MaulVec3s;
typedef struct {
    u32 be_flag;
    union {
        u32 w;
        struct {
            u8 r_no_0;
            u8 r_no_1;
            u8 r_no_2;
            u8 r_no_3;
        } b;
    } st;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 alt_anim_table;
    u8 pad1A8[0x38];
    s16 move_speed;
    u8 pad1E2[0x6];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim;
    u8 pad1EC[0xA];
    s16 target_yaw;
    u8 pad1F8[0x8];
    s16 target_x;
    u8 pad202[0x2];
    s16 target_z;
    u8 pad206[0xE];
    F5_PTR_CELL(u32) anim_event_flags;
    s32 alt_anim_data;
    u8 pad21C[0x18];
    F5_PTR_CELL(u8) parts;
    u8 pad238[0x24];
    u8 grapple_flag;
    u8 pad25D[0x12];
    u8 invuln_flags;
} BirkinG4MaulActor;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_flags;
    u8 pad1[0x19AE6 - 0x19A60];
    s16 pl_rot_y;
} BirkinG4MaulGameView;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG4SlashVec3s;
typedef struct {
    s16 val;
    s16 pad_a;
} BirkinG4WeightElem;
typedef struct {
    u32 flags;
    u8 pad_a[4];
    u8 local_mtx[0x14];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } local_tx;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } local_ty;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } local_tz;
    u8 pad_b[0x10];
    u8 world_mtx[0x20];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad_c[6];
    F5_PTR_CELL(void) parent_mtx;
    u8 pad_d[0xB8];
    F5_PTR_CELL(BirkinG4WeightElem) aim_weights;
    u8 pad_e[8];
    F5_PTR_CELL(void) parent_part;
    s32 stain_rate;
    s32 stain_color;
    u8 pad_f[0x40];
} BirkinG4ModelPart;
typedef struct {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 phase;
            u8 step;
        } bytes;
    } state;
    u8 pad_a[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_b[0x32];
    union {
        s16 s;
        u16 u;
    } yaw;
    u8 pad_c[0x13C];
    s32 alt_anim_table;
    u8 pad_d[0x40];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 blend;
            u8 mode;
        } bytes;
    } anim;
    u8 pad_e[0xA];
    union {
        s16 s;
        u16 u;
    } target_yaw;
    u8 pad_f[8];
    s16 target_x;
    u8 pad_g[2];
    s16 target_z;
    u8 pad_h[0xE];
    F5_PTR_CELL(u32) anim_event_flags;
    s32 alt_anim_data;
    u8 pad_i[0x18];
    F5_PTR_CELL(BirkinG4ModelPart) parts;
    u8 pad_j[0x24];
    u8 grapple_flag;
    u8 pad_k[0x12];
    u8 invuln_flags;
} BirkinG4PlayerDeadActor;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 game_flags;
        u8 pad1A60[0x1D40 - 0x1A60];
        F5_PTR_CELL(BirkinG4PlayerDeadActor) player_actor;
    } s18000;
} BirkinG4SlashGameView;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG4DeadMaulVec3s;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 game_flags;
        u8 pad1A60[0x1AE6 - 0x1A60];
        u16 pl_rot_y;
    } s18000;
} BirkinG4DeadMaulGameView;
typedef struct {
    u8 pad00[8];
    MATRIX mat;
    u8 pad28[0x24];
    s32 world_x;
    s32 pad50;
    s32 world_z;
    u8 pad58[0x120];
} BirkinG4ClawPart;
typedef struct {
    u8 pad00[0x14];
    MATRIX root_mtx;
    u8 pad34[0x30];
    u8 rot_vec[0x17C];
    s16 move_speed;
    u8 pad1E2[0x52];
    F5_PTR_CELL(BirkinG4ClawPart) parts;
} BirkinG4ClawActor;
typedef struct {
    u8 pad0[0x10];
    s16 jaw_weight_a;
    u8 pad12[2];
    s16 jaw_weight_b;
    u8 pad16[2];
    s16 jaw_weight_c;
} PartSub;
typedef struct {
    u8 pad0[0x120];
    F5_PTR_CELL(PartSub) morph_weights;
} BirkinG4RoarJawPart;
typedef struct {
    u8 pad0[0x2C4];
    u8 jaw_state;
    u8 jaw_substate;
    s16 jaw_speed;
    s16 jaw_target;
    s8 jaw_repeat_cnt;
} EnemyWork;
typedef struct {
    s16 weight;
    s16 pad;
} BirkinG4JawWeight;
typedef struct {
    u8 pad0[0x120];
    F5_PTR_CELL(BirkinG4JawWeight) morph_weights;
} Work2;
typedef struct {
    u8 pad0[0x2C4];
    s8 jaw_state;
    u8 jaw_substate;
    s16 jaw_speed;
    s16 jaw_target;
    u8 pad2CA[6];
    u8 jaw_bone_a;
    u8 jaw_bone_b;
} BirkinG4JawSlowOpenActor;
typedef struct {
    s16 x;
    s16 y;
} Pair;
typedef struct {
    u8 pad00[0x120];
    F5_PTR_CELL(Pair) morph_weights;
} BirkinG4JawSubPart;
typedef struct {
    u8 pad00[0x2C4];
    s8 jaw_state;
    u8 jaw_substate;
    s16 jaw_speed;
    s16 jaw_target;
    u8 pad2CA[6];
    u8 jaw_bone_a;
    u8 jaw_bone_b;
} BirkinG4JawFastOpenActor;
typedef struct {
    u8 pad00[0x2C4];
    s8 jaw_state;
    u8 jaw_substate;
    u16 jaw_speed;
    u8 pad2C8[8];
    u8 jaw_bone_a;
    u8 jaw_bone_b;
} BirkinG4JawCloseActor;
typedef struct {
    s16 val;
    s16 pad;
} BirkinG4GnashWeight;
typedef struct {
    u8 pad00[0x120];
    F5_PTR_CELL(BirkinG4GnashWeight) morph_weights;
} BirkinG4GnashJawPart;
typedef struct {
    u8 pad00[0x2C3];
    u8 jaw_cycle_cnt;
    u8 pad2C4;
    u8 jaw_substate;
    s16 jaw_speed;
    s16 jaw_target;
    s8 jaw_repeat_cnt;
    s8 jaw_decel_flag;
    u8 pad2CC[4];
    u8 jaw_bone_a;
    u8 jaw_bone_b;
} BirkinG4JawGnashActor;
typedef struct { s16 x, y, z, pad; } BirkinG4HeadAimVec3s;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x142];
    u16 status_flags;
    u8 pad1AC[0x88];
    F5_PTR_CELL(BirkinG4ModelPart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(void) aim_target;
} BirkinG4HeadAimActor;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} BirkinG4LaunchVec3s;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} BirkinG4LaunchMtx;
typedef struct {
    u8 pad[0x178];
} BirkinG4EyePart;
typedef struct {
    u8 pad00[0x234];
    F5_PTR_CELL(BirkinG4EyePart) parts;
} BirkinG4EyeActor;
typedef struct {
    s8 uv_x;
    s8 uv_y;
    s8 target_x;
    s8 target_y;
    union {
        s16 w;
        struct {
            s8 hi;
            u8 lo;
        } b;
    } vel_x;
    union {
        s16 w;
        struct {
            s8 hi;
            u8 lo;
        } b;
    } vel_y;
    s16 accel_x;
    s16 accel_y;
    u8 pad0C[0x8];
    u8 part_idx;
    s8 max_x;
    s8 min_x;
    s8 max_y;
    s8 min_y;
    u8 pad19[0x3];
} BirkinG4EyeUvState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG4LeapVec3s;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 x;
    s16 z;
} Pair16;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} BirkinG4LeapActor;
typedef struct {
    u8 pad00[0x19AA8];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
} GState;
typedef struct {
    s16 x;
    s16 z;
} Point2s;
typedef struct {
    u8 pad0[0x1AA8];
    s32 pl_pos_x;
    s32 pad1;
    s32 pl_pos_z;
} BirkinG4JumpGameHiView;

typedef struct {
    u8 pad0[5];
    u8 sub_state;
} BirkinG4SubStateHdr;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u16 rot_z;
    u16 rot_pad;
} BirkinG4YawActor;
typedef struct {
    u8 pad0[0x1AA];
    u16 status_flags;
    u8 pad1AC[0x117];
    u8 jaw_phase;
    u8 jaw_state;
    u8 jaw_substate;
    s16 jaw_speed;
} BirkinG4JawIdleActor;
typedef struct {
    u8 pad0[0x1E0];
    s16 vel[3];
} BirkinG4LaunchActor;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    u8 pad2C[0x28A];
    u16 g4_flags;
} BirkinG4JumpActor;
typedef void (*BirkinG4StateFn)();

extern s32 k_gte_identity_mtx;
extern BirkinG4CollapseTbl k_birkin_g4_death_collapse_params;
extern u32 g_birkin_g4_death_shadow_color;
extern F5_FPTR_CELL(BirkinG4StateFn) k_birkin_g4_attack_pl_hit_tbl;
extern F5_FPTR_CELL(BirkinG4StateFn) k_birkin_g4_pl_dead_tbl;
extern F5_FPTR_CELL(BirkinG4StateFn) k_birkin_g4_jaw_state_tbl;
extern s8 k_birkin_g4_jaw_pulse_curve[];
extern u16 k_birkin_g4_jaw_open_amp_tbl[];
extern s32 g_player_actor;
extern s32 k_birkin_g4_head_aim_weights[];
extern s32 g_birkin_g4_skin_joint_0;
extern s32 g_em_eyeball_tex_slot;
extern Pair16 k_birkin_g4_leap_probe_ofs_tbl[];
extern BirkinG4JumpGameHiView g_game_state_hi;
extern Point2s k_birkin_g4_crate_jump_nodes[];
extern u8 g_birkin_g4_valid_jump_node_cnt;
extern u8 g_birkin_g4_valid_jump_node_ids[];
extern Point2s k_birkin_g4_evade_hop_nodes[];
extern u8 g_birkin_g4_nearest_evade_node;

extern void shadow_set_slot_color(void *, s32);
extern void morph_anim_eval_bones_only(Work *, Part *);
extern void sndmgr_queue_actor_sfx(s32, Work *);
extern void birkin_g4_ai_dispatch(Work *, s32, s32);
extern void birkin_g4_fx_flame_hit(Work *);
extern void birkin_g4_fx_acid_hit(Work *);
extern void birkin_g4_fx_grenade_hit(Work *);
extern void birkin_g4_fx_heavy_explosive_hit(Work *);
extern void birkin_g4_fx_rocket_hit(Work *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void ik_calc_head_yaw_offset(void *, s32, u16 *);
extern void *skin_alloc_joint_blend_bufs(void *, void *, void *, void *);
extern void skin_blend_joint_vertices(void *, void *, void *);
extern void skin_submit_scaled_part_dl(void *, void *);
extern void actor_scroll_part_tex_uv(BirkinG4EyePart *, s16, s16, s32);
extern void gte_apply_matrix_asm(MATRIX *, BirkinG4LeapVec3s *, VECTOR *);
extern s32 sca_check_actor_collision(VECTOR *, s32, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s16, s16, s32);
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u32 actor_rand_u8(void);
extern void actor_turn_toward_yaw(void *, s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 gte_sqrt_u32(s32);
extern void morph_anim_eval_part_and_bones(void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern void sndmgr_play_footstep_sfx(s32, s32, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern BirkinG4EyeUvState g_birkin_g4_eye_uv_states[];
extern u8 g_game_state[];
void birkin_g4_set_eye_target(u8 eye_idx, s32 target_x, s32 target_y);

void birkin_g4_death_collapse(Work *actor, s32 skel_data, s32 anim_data) {

    BirkinG4CollapseTbl tbl;
    SVECTOR sv0;
    SVECTOR sv1;
    MATRIX mat;
    Part *p;

    tbl = k_birkin_g4_death_collapse_params;

    actor->g4_flags |= G4_FLAG_DEATH_ACTIVE;
    switch (actor->routine.b.b2) {
    case BIRKIN_G4_DEATH_INIT:
        {
            s32 ang;
            p = &F5_PTR_GET(actor->parts, Part)[G4_PART_TORSO];
            ang = actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, ((GameState *)g_game_state)->s18000.pl_pos_x.h.lo, ((GameState *)g_game_state)->s18000.pl_pos_z.h.lo);
            sv0.vx = 0;
            sv0.vy = ang;
            sv0.vz = 0;
            gte_rot_matrix_yxz(&sv0, &mat);
            sv0.vx = G4_DEATH_BLOOD_OFS_X_HIGH;
            sv0.vy = -G4_DEATH_BLOOD_OFS_Y_HIGH;
            sv1.vx = actor->move_speed * 4 + G4_DEATH_BLOOD_OFS_X2_HIGH;
            sv1.vy = 0;
            sv1.vz = 0;
            if ((actor->hit_part_id % 3) == 0) {
                sv0.vx = G4_DEATH_BLOOD_OFS_X_LOW;
                sv0.vy = G4_DEATH_BLOOD_OFS_Y_LOW;
                sv1.vx = actor->move_speed * 2 + G4_DEATH_BLOOD_OFS_X_LOW;
                sv1.vy = G4_DEATH_BLOOD_OFS_Y2_LOW;
            }
            gte_apply_matrix_sv_asm(&mat, &sv0, &sv0);
            sv0.vx += p->world_x.h.lo;
            sv0.vy += p->world_y.h.lo;
            sv0.vz += p->world_z.h.lo;
            gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
            sv1.vx += p->world_x.h.lo;
            sv1.vy += p->world_y.h.lo;
            sv1.vz += p->world_z.h.lo;
            if (actor->routine.b.b1 != WPN_FLAMETHROWER && actor->routine.b.b1 != WPN_BOWGUN) {
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_BLOOD_BURST_BASE) | G4_ESP_BLOOD_ALT_BIT, (s16)ang, &k_gte_identity_mtx, &sv0);
                sv0.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G4_BLOOD_JITTER_OFS;
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_BLOOD_BURST_BASE, (s16)ang, &k_gte_identity_mtx, &sv0);
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_BLOOD_BURST_BASE, (s16)ang, &k_gte_identity_mtx, &sv1);
                sv0.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G4_BLOOD_JITTER_OFS;
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_BLOOD_BURST_BASE, (s16)ang, &k_gte_identity_mtx, &sv1);
                if (actor->routine.b.b1 != WPN_KNIFE) {
                    sndmgr_queue_actor_sfx(G4_SFX_DEATH_ROAR, actor);
                }
            }
            if (actor->routine.b.b1 == WPN_MAGNUM || actor->routine.b.b1 == WPN_MAGNUM_CUSTOM) {
                actor->heavy_hit_flag = 1;
            }
            if (actor->hit_part_id < 3) {
                if (actor->routine.b.b1 == WPN_GRENADE_EXPL) {
                    birkin_g4_fx_grenade_hit(actor);
                }
                if (actor->routine.b.b1 == WPN_ROCKET_LAUNCHER) {
                    birkin_g4_fx_heavy_explosive_hit(actor);
                }
                if (actor->routine.b.b1 == WPN_GRENADE_FLAME) {
                    birkin_g4_fx_flame_hit(actor);
                }
                if (actor->routine.b.b1 == WPN_GRENADE_ACID) {
                    birkin_g4_fx_acid_hit(actor);
                }
            }
            if (actor->routine.b.b1 == WPN_SPARK_SHOT) {
                birkin_g4_fx_rocket_hit(actor);
            }
            if (actor->g4_flags & G4_FLAG_ABORT_DEATH) {
                actor->routine.w = actor->saved_routine;
                birkin_g4_ai_dispatch(actor, skel_data, anim_data);
                actor->g4_flags |= G4_FLAG_RESUMED_AI;
                return;
            }
            actor->anim.w = G4_ANIM_DEATH_COLLAPSE;
            actor->routine.b.b2 = BIRKIN_G4_DEATH_COLLAPSE_ANIM;
            actor->boss_flags |= G4_BOSS_FLAG_DEAD;
            actor->invuln_flags |= S8_SIGN_BIT;
            g_birkin_g4_death_shadow_color = G4_DEATH_SHADOW_COLOR_INIT;
            actor->g4_flags |= G4_FLAG_COLLAPSE_LOCKED;
            actor->grapple_flag |= 2;
            actor->be_flag |= BE_FLAG_VISIBLE;
            p = &F5_PTR_GET(actor->parts, Part)[0]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &F5_PTR_GET(actor->parts, Part)[9]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &F5_PTR_GET(actor->parts, Part)[5]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &F5_PTR_GET(actor->parts, Part)[6]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &F5_PTR_GET(actor->parts, Part)[7]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &F5_PTR_GET(actor->parts, Part)[1]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &F5_PTR_GET(actor->parts, Part)[2]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &F5_PTR_GET(actor->parts, Part)[3]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
        }
    case BIRKIN_G4_DEATH_COLLAPSE_ANIM:
        if ((u32)(actor->anim.b.b1 - G4_COLLAPSE_SPRAY_START_FRAME) < G4_COLLAPSE_SPRAY_LEN_U) {
            Part *p = F5_PTR_GET(actor->parts, Part);
            sv1.vx = G4_TORSO_BLOOD_X_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv1.vy = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv1.vz = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_COLLAPSE_BASE_1), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p[G4_PART_TORSO].world_mtx, &sv1);
            sv1.vx = G4_TORSO_BLOOD_X_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv1.vy = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv1.vz = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_COLLAPSE_BASE_2), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p[G4_PART_TORSO].world_mtx, &sv1);
        }
        {
            u32 f = actor->anim.b.b1;
            if (f >= G4_COLLAPSE_DRIP_START_FRAME && !(f & 3)) {
                Part *p = F5_PTR_GET(actor->parts, Part);
                sv1.vx = G4_TORSO_BLOOD_X_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vy = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vz = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_COLLAPSE_BASE_3), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p[G4_PART_TORSO].world_mtx, &sv1);
                sv1.vx = G4_TORSO_BLOOD_X_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vy = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vz = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_COLLAPSE_BASE_4), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p[G4_PART_TORSO].world_mtx, &sv1);
                f = actor->anim.b.b1;
            }
            if ((u32)(f - G4_COLLAPSE_HEAD_SPRAY_1_FRAME) < G4_COLLAPSE_HEAD_SPRAY_LEN_U || (u32)(f - G4_COLLAPSE_HEAD_SPRAY_2_FRAME) < G4_COLLAPSE_HEAD_SPRAY_LEN_U) {
            Part *p = F5_PTR_GET(actor->parts, Part);
            sv1.vx = G4_HEAD_BLOOD_X_FAR;
            sv1.vy = G4_HEAD_BLOOD_Y_COLLAPSE - (actor_rand_u8() & BYTE_MASK);
            sv1.vz = G4_HEAD_BLOOD_Z_CENTER - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((((actor_rand_u8() & 1) + G4_ESP_HEAD_TYPE_BASE) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_BLOOD_BURST_BASE), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p[G4_PART_HEAD].world_mtx, &sv1);
        }
        }
        if (actor->anim.b.b1 >= G4_COLLAPSE_HEAD_SPRAY_1_FRAME && !(actor->anim.b.b1 & 3)) {
            Part *p = F5_PTR_GET(actor->parts, Part);
            sv1.vx = G4_HEAD_BLOOD_X_NEAR;
            sv1.vy = G4_HEAD_BLOOD_Y_COLLAPSE - (actor_rand_u8() & BYTE_MASK);
            sv1.vz = G4_HEAD_BLOOD_Z_CENTER - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((((actor_rand_u8() & 1) + G4_ESP_HEAD_TYPE_BASE) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_COLLAPSE_BASE_3), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p[G4_PART_HEAD].world_mtx, &sv1);
        }
        if (actor->anim.b.b1 == G4_COLLAPSE_STAIN_FRAME) {
            p = &F5_PTR_GET(actor->parts, Part)[G4_PART_TORSO];
            p->be_flag |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
        }
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), G4_ANIM_STEP_NORMAL) != 0) {
            actor->routine.b.b2 = BIRKIN_G4_DEATH_MUTATE_MELT;
            actor->head_scale = FX_ONE;
            actor->shake_idx = 0;
            actor->shake_timer = (actor_rand_u8() & BIT_MASK_5) + G4_SHAKE_TIMER_MIN;
            actor->anim.w = G4_ANIM_DEATH_MELT;
            actor->target_yaw = 0;
        }
        if (actor->anim.b.b1 >= G4_COLLAPSE_MORPH_START_FRAME) {
            p = &F5_PTR_GET(actor->parts, Part)[G4_PART_TORSO];
            F5_PTR_GET(p->morph_weights, SubMat)->morph_blend += 4;
            actor->head_scale -= 4;
            if (actor->head_scale < FX_HALF) {
                actor->head_scale = FX_HALF;
            }
            if (F5_PTR_GET(p->morph_weights, SubMat)->morph_blend >= G4_MORPH_HALF_MAX_PLUS_ONE) {
                F5_PTR_GET(p->morph_weights, SubMat)->morph_blend = FX_HALF;
            }
            morph_anim_eval_part_and_bones(actor, p);
            morph_anim_eval_bones_only(actor, p);
        }
        break;
    case BIRKIN_G4_DEATH_MUTATE_MELT:
        {
            g_birkin_g4_death_shadow_color += G4_SHADOW_RGB_INC;
            g_birkin_g4_death_shadow_color -= G4_SHADOW_ALPHA_DEC;
            if ((g_birkin_g4_death_shadow_color & G4_SHADOW_GREEN_MASK) > G4_SHADOW_GREEN_MAX_U) {
                g_birkin_g4_death_shadow_color = (g_birkin_g4_death_shadow_color & G4_SHADOW_KEEP_RB_MASK) | G4_SHADOW_GB_CLAMP;
            }
            if ((g_birkin_g4_death_shadow_color & G4_SHADOW_ALPHA_MASK) <= G4_SHADOW_ALPHA_MIN_U) {
                g_birkin_g4_death_shadow_color = (g_birkin_g4_death_shadow_color & G4_SHADOW_RGB_MASK) | G4_SHADOW_ALPHA_CLAMP;
            }
            shadow_set_slot_color(F5_PTR(void, actor->shadow_slot), g_birkin_g4_death_shadow_color);
            p = &F5_PTR_GET(actor->parts, Part)[0];
            if (p->scale_x >= G4_MELT_PART_SCALE_MIN) {
                p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &F5_PTR_GET(actor->parts, Part)[9]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &F5_PTR_GET(actor->parts, Part)[5]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &F5_PTR_GET(actor->parts, Part)[6]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &F5_PTR_GET(actor->parts, Part)[7]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &F5_PTR_GET(actor->parts, Part)[1]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &F5_PTR_GET(actor->parts, Part)[2]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &F5_PTR_GET(actor->parts, Part)[3]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
            }
            if (!(actor->target_yaw & 7)) {
                Part *p2 = F5_PTR_GET(actor->parts, Part);
                sv1.vx = G4_TORSO_BLOOD_X_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vy = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vz = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_COLLAPSE_BASE_3), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p2[G4_PART_TORSO].world_mtx, &sv1);
                sv1.vx = G4_TORSO_BLOOD_X_INNER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vy = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vz = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_COLLAPSE_BASE_3), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p2[G4_PART_TORSO].world_mtx, &sv1);
            }
            if (actor->target_yaw < G4_MELT_HEAD_DRIP_MAX_FRAME && !(actor->target_yaw & 3)) {
                Part *p2 = F5_PTR_GET(actor->parts, Part);
                sv1.vx = G4_HEAD_BLOOD_X_NEAR;
                sv1.vy = G4_HEAD_BLOOD_Y_MELT - (actor_rand_u8() & BYTE_MASK);
                sv1.vz = G4_HEAD_BLOOD_Z_CENTER - (actor_rand_u8() & BYTE_MASK);
                esp_spawn_basic((((actor_rand_u8() & 1) + G4_ESP_HEAD_TYPE_BASE) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_COLLAPSE_BASE_3), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p2[G4_PART_HEAD].world_mtx, &sv1);
            }
            actor->target_yaw++;
            skelanim_step_euler_keyframe(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), G4_ANIM_STEP_NORMAL);
            p = &F5_PTR_GET(actor->parts, Part)[G4_PART_TORSO];
            F5_PTR_GET(p->morph_weights, SubMat)->morph_blend += 2;
            if (actor->head_scale < FX_ONE) {
                actor->head_scale += G4_MELT_HEAD_SCALE_STEP;
            }
            if (actor->shake_timer == 0) {
                F5_PTR_GET(p->morph_weights, SubMat)->morph_blend += tbl.a[actor->shake_idx] * 2;
                if (++actor->shake_idx >= 8) {
                    actor->shake_idx = 0;
                    actor->shake_timer = (actor_rand_u8() & BIT_MASK_5) + G4_SHAKE_TIMER_MIN;
                }
            } else {
                actor->shake_timer--;
            }
            if (F5_PTR_GET(p->morph_weights, SubMat)->morph_blend >= G4_MORPH_MELT_DONE_THRESH) {
                actor->routine.b.b2 = BIRKIN_G4_DEATH_DONE;
                actor->g4_flags |= G4_FLAG_MELT_DONE;
                birkin_g4_set_eye_target(0, 5, 0);
                birkin_g4_set_eye_target(1, 0, 4);
                birkin_g4_set_eye_target(2, 7, -7);
            }
            morph_anim_eval_part_and_bones(actor, p);
            morph_anim_eval_bones_only(actor, p);
        }
        break;
    case BIRKIN_G4_DEATH_DONE:
        actor->anim.b.b1 = 1;
        break;
    }
}

void birkin_g4_attack_dispatch(BirkinG4SubStateHdr *actor) {
    F5_FPTR_GET((&k_birkin_g4_attack_pl_hit_tbl)[actor->sub_state], BirkinG4StateFn)();
}

void birkin_g4_attack_noop(void) {

}

void birkin_g4_corpse_noop(void) {

}

void birkin_g4_player_hit_dispatch(BirkinG4SubStateHdr *actor) {
    F5_FPTR_GET((&k_birkin_g4_attack_pl_hit_tbl)[actor->sub_state], BirkinG4StateFn)();
}

void birkin_g4_player_hit_maul(BirkinG4MaulActor *player, s32 skel_data, s32 anim_data) {

    BirkinG4MaulVec3s vec;

    switch (player->st.b.r_no_2) {
    case BIRKIN_G4_MAUL_HIT_INIT:
        player->anim.w = G4_ANIM_MAUL_GRAB;
        player->st.b.r_no_2 = BIRKIN_G4_MAUL_HIT_GRAB_ALIGN;
        ((BirkinG4MaulGameView *)g_game_state)->game_flags |= G4_GAME_FLAG_GRAPPLE_LOCK;
        player->grapple_flag = 1;
        player->invuln_flags |= S8_SIGN_BIT;
    case BIRKIN_G4_MAUL_HIT_GRAB_ALIGN:
        player->pos_x += (player->target_x - player->pos_x) >> 1;
        player->pos_z += (player->target_z - player->pos_z) >> 1;
        actor_turn_toward_yaw(player, player->target_yaw, G4_MAUL_GRAB_TURN_STEP);
        skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), G4_ANIM_STEP_NORMAL);
        if (player->anim.b.b1 == 8) {
            player->st.b.r_no_2 = BIRKIN_G4_MAUL_HIT_CHOMP;
            player->rot_y = player->target_yaw;
            sndmgr_queue_sfx_3d(G4_SFX_MAUL_BITE, &player->pos_x);
        }
        break;
    case BIRKIN_G4_MAUL_HIT_CHOMP:
        ((BirkinG4MaulGameView *)g_game_state)->pl_rot_y += ANGLE_180;
        actor_apply_grapple_offset(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), 0);
        ((BirkinG4MaulGameView *)g_game_state)->pl_rot_y -= ANGLE_180;
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), G4_ANIM_STEP_NORMAL)) {
            player->st.b.r_no_2 = BIRKIN_G4_MAUL_HIT_THROW_START;
        }
        break;
    case BIRKIN_G4_MAUL_HIT_THROW_START:
        player->anim.w = G4_ANIM_MAUL_THROW;
        player->st.b.r_no_2 = BIRKIN_G4_MAUL_HIT_THROW_SLIDE;
        player->rot_y += G4_MAUL_THROW_YAW_OFS;
        player->be_flag &= ~BE_FLAG_DAMAGEABLE;
    case BIRKIN_G4_MAUL_HIT_THROW_SLIDE:
        if (player->anim.b.b1 < G4_DEAD_MAUL_BLOOD_MAX_FRAME) {
            u8 *p;
            vec.vx = G4_MAUL_BLOOD_OFS - ((actor_rand_u8() & BYTE_MASK) << 1);
            vec.vy = G4_MAUL_BLOOD_OFS - ((actor_rand_u8() & BYTE_MASK) << 1);
            vec.vz = G4_MAUL_BLOOD_OFS - ((actor_rand_u8() & BYTE_MASK) << 1);
            p = F5_PTR_GET(player->parts, u8);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) << 1) + G4_ESP_COLLAPSE_BASE_4), player->rot_y, p + G4_PART_WORLD_MTX_OFF, &vec);
        }
        actor_extract_anim_root_delta(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), 0);
        player->move_speed += player->move_speed >> 1;
        player->st.b.r_no_2 += skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), G4_ANIM_STEP_FAST);
        actor_apply_local_vel_xz(player, ANGLE_180);
        if (player->anim.b.b1 == 3) {
            sndmgr_queue_sfx_3d(G4_SFX_MAUL_THROW, &player->pos_x);
        }
        if (*F5_PTR_GET(player->anim_event_flags, u32) & G4_ANIM_EVT_FOOTSTEP) {
            sndmgr_play_footstep_sfx(2, 0, player);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, G4_RUMBLE_POWER_MAX, 0);
        }
        break;
    case BIRKIN_G4_MAUL_HIT_RECOVER_START:
        player->st.b.r_no_2 = BIRKIN_G4_MAUL_HIT_RECOVER_ANIM;
        player->anim.w = G4_ANIM_MAUL_RECOVER;
    case BIRKIN_G4_MAUL_HIT_RECOVER_ANIM:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, player->alt_anim_table), F5_PTR(void, player->alt_anim_data), G4_ANIM_STEP_RECOVER)) {
            player->st.w = RE2_RTN_MOVE_0;
            player->grapple_flag = 0;
            player->invuln_flags &= BIT_MASK_7;
            ((BirkinG4MaulGameView *)g_game_state)->game_flags &= ~G4_GAME_FLAG_GRAPPLE_LOCK;
        }
        break;
    }
}

void birkin_g4_player_hit_unused_noop(void) {

}

void birkin_g4_player_dead_dispatch(BirkinG4SubStateHdr *actor) {
    F5_FPTR_GET((&k_birkin_g4_pl_dead_tbl)[actor->sub_state], BirkinG4StateFn)();
}

void birkin_g4_player_dead_slash(BirkinG4PlayerDeadActor *player, s32 skel_data, s32 anim_data) {

    BirkinG4SlashVec3s sv;
    BirkinG4ModelPart *p;

    switch (player->state.bytes.phase) {
    case BIRKIN_G4_DEAD_SLASH_INIT:
        player->anim.word = G4_ANIM_DEAD_SLASH;
        player->state.bytes.phase = BIRKIN_G4_DEAD_SLASH_ANIM;
        ((BirkinG4SlashGameView *)g_game_state)->s18000.game_flags |= G4_GAME_FLAG_GRAPPLE_LOCK;
        player->grapple_flag = 1;
        player->invuln_flags |= S8_SIGN_BIT;
        if (player->state.bytes.sub_state == 0) {
            BirkinG4ModelPart *p3;
            p = &F5_PTR_GET(player->parts, BirkinG4ModelPart)[8];
            sv.vx = p->local_tx.h.lo;
            sv.vy = p->local_ty.h.lo;
            sv.vz = p->local_tz.h.lo;
            p = F5_PTR_GET(player->parts, BirkinG4ModelPart);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_A, player->yaw.s, p->world_mtx, &sv);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_B, player->yaw.s, p->world_mtx, &sv);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_B, (s16)(player->yaw.s + ANGLE_180), p->world_mtx, &sv);
            p->stain_rate = G4_STAIN_RATE_SLASH;
            p->stain_color = G4_STAIN_COLOR_SLASH;
            p->flags |= G4_PART_FLAG_STAINED;
            p3 = &F5_PTR_GET(F5_PTR_GET(((BirkinG4SlashGameView *)g_game_state)->s18000.player_actor, BirkinG4PlayerDeadActor)->parts, BirkinG4ModelPart)[G4_SLASH_PART_ATTACH_BASE - player->state.bytes.sub_state * 5];
            p = &F5_PTR_GET(player->parts, BirkinG4ModelPart)[8];
            p->flags |= G4_PART_FLAG_DETACHED;
            F5_PTR_SET(p->parent_mtx, void, p3->world_mtx);
            F5_PTR_SET(p->parent_part, void, p3);
            p->local_tx.w = 0;
            p->local_ty.w = G4_SLASH_PART_LOCAL_Y;
            p->local_tz.w = G4_SLASH_PART_LOCAL_Z - player->state.bytes.sub_state * G4_SLASH_PART_LOCAL_Y;
        } else {
            BirkinG4ModelPart *base = F5_PTR_GET(player->parts, BirkinG4ModelPart);
            void *p0 = base[1].world_mtx;
            sv.vx = 0;
            sv.vy = -G4_SLASH_PART_LOCAL_Z;
            sv.vz = 0;
            p = &base[1];
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_A, player->yaw.s, p0, &sv);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_B, player->yaw.s, p0, NULL);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_B, (s16)(player->yaw.s + ANGLE_180), p0, NULL);
            base[1].flags |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_SLASH;
            p->stain_color = G4_STAIN_COLOR_SLASH;
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_A, player->yaw.s, F5_PTR_GET(player->parts, BirkinG4ModelPart)[8].world_mtx, NULL);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_A, player->yaw.s, F5_PTR_GET(player->parts, BirkinG4ModelPart)[9].world_mtx, NULL);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_A, player->yaw.s, F5_PTR_GET(player->parts, BirkinG4ModelPart)[12].world_mtx, NULL);
        }
        pad_rumble_add_small(2, 0);
        pad_rumble_add_small(6, G4_RUMBLE_DELAY_1);
        pad_rumble_add_small(G4_RUMBLE_DELAY_1, G4_RUMBLE_DELAY_2);
        pad_rumble_add_small(6, G4_RUMBLE_DELAY_3);
        pad_rumble_add_large(G4_RUMBLE_DUR_SHORT, G4_RUMBLE_POWER_MAX, 0);
        pad_rumble_add_ramp(G4_RUMBLE_DUR_LONG, G4_RUMBLE_POWER_MAX, 0, G4_RUMBLE_DUR_SHORT);
        pad_rumble_add_small(3, G4_RUMBLE_DELAY_4);
        pad_rumble_add_large(8, G4_RUMBLE_POWER_MAX, G4_RUMBLE_DELAY_4);
        /* fallthrough */
    case BIRKIN_G4_DEAD_SLASH_ANIM:
        if (player->state.bytes.sub_state == 0) {
            if (player->anim.bytes.frame < G4_DEAD_SLASH_BLEED_MAX_FRAME && (player->anim.bytes.frame & 1)) {
                BirkinG4ModelPart *base = F5_PTR_GET(player->parts, BirkinG4ModelPart);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SLASH_DRIP_A), 0, base[8].world_mtx, NULL);
                sv.vx = 0;
                sv.vy = -G4_SLASH_PART_LOCAL_Y;
                sv.vz = 0;
                p = F5_PTR_GET(player->parts, BirkinG4ModelPart);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SLASH_DRIP_A), player->yaw.s, p->world_mtx, &sv);
            }
        } else {
            if (player->anim.bytes.frame < G4_DEAD_SLASH_BLEED_MAX_FRAME && (player->anim.bytes.frame & 1)) {
                BirkinG4ModelPart *base = F5_PTR_GET(player->parts, BirkinG4ModelPart);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SLASH_DRIP_B), player->yaw.s, base[1].world_mtx, NULL);
            }
        }
        actor_extract_anim_root_delta(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), G4_ANIM_STEP_NORMAL) != 0) {
            player->state.bytes.phase = BIRKIN_G4_DEAD_SLASH_DONE;
        }
        actor_apply_local_vel_xz(player, 0);
        break;
    case BIRKIN_G4_DEAD_SLASH_DONE:
        break;
    }
}

void birkin_g4_player_dead_maul(BirkinG4PlayerDeadActor *player, s32 skel_data, s32 anim_data) {

    BirkinG4DeadMaulVec3s sv;
    BirkinG4ModelPart *p;

    switch (player->state.bytes.phase) {
    case BIRKIN_G4_DEAD_MAUL_INIT:
        player->anim.word = G4_ANIM_MAUL_GRAB;
        player->state.bytes.phase = BIRKIN_G4_DEAD_MAUL_GRAB_ALIGN;
        ((BirkinG4DeadMaulGameView *)g_game_state)->s18000.game_flags |= G4_GAME_FLAG_GRAPPLE_LOCK;
        player->grapple_flag = 1;
        player->invuln_flags |= S8_SIGN_BIT;
        sndmgr_queue_sfx_3d(G4_SFX_MAUL_BITE, &player->pos_x);
        player->flags |= BE_FLAG_VISIBLE;
        pad_rumble_add_large(G4_RUMBLE_DUR_SHORT, G4_RUMBLE_POWER_MED, 5);
        /* fallthrough */
    case BIRKIN_G4_DEAD_MAUL_GRAB_ALIGN:
        player->pos_x += (player->target_x - player->pos_x) >> 1;
        player->pos_z += (player->target_z - player->pos_z) >> 1;
        actor_turn_toward_yaw(player, player->target_yaw.s, G4_MAUL_GRAB_TURN_STEP);
        skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), G4_ANIM_STEP_NORMAL);
        if (player->anim.bytes.frame == 8) {
            player->state.bytes.phase = BIRKIN_G4_DEAD_MAUL_CHOMP;
            player->yaw.u = player->target_yaw.u;
            sndmgr_queue_sfx_3d(G4_SFX_MAUL_BITE, &player->pos_x);
        }
        break;
    case BIRKIN_G4_DEAD_MAUL_CHOMP:
        ((BirkinG4DeadMaulGameView *)g_game_state)->s18000.pl_rot_y += ANGLE_180;
        actor_apply_grapple_offset(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), 0);
        ((BirkinG4DeadMaulGameView *)g_game_state)->s18000.pl_rot_y -= ANGLE_180;
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), G4_ANIM_STEP_NORMAL) != 0) {
            player->state.bytes.phase = BIRKIN_G4_DEAD_MAUL_THROW_START;
        }
        if (player->anim.bytes.frame == G4_DEAD_MAUL_CRUSH_FRAME) {
            sndmgr_queue_sfx_3d(G4_SFX_MAUL_CRUSH, &player->pos_x);
            p = &F5_PTR_GET(player->parts, BirkinG4ModelPart)[0];
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
            p->flags |= G4_PART_FLAG_STAINED;
            p = &F5_PTR_GET(player->parts, BirkinG4ModelPart)[1];
            p->flags |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
            p = &F5_PTR_GET(player->parts, BirkinG4ModelPart)[2];
            p->flags |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
            p = &F5_PTR_GET(player->parts, BirkinG4ModelPart)[5];
            p->flags |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
            p = &F5_PTR_GET(player->parts, BirkinG4ModelPart)[8];
            p->flags |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
            p = &F5_PTR_GET(player->parts, BirkinG4ModelPart)[9];
            p->flags |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
            p = &F5_PTR_GET(player->parts, BirkinG4ModelPart)[12];
            p->flags |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
        }
        break;
    case BIRKIN_G4_DEAD_MAUL_THROW_START:
        player->anim.word = G4_ANIM_MAUL_THROW;
        player->state.bytes.phase = BIRKIN_G4_DEAD_MAUL_THROW_SLIDE;
        player->yaw.u += G4_DEAD_MAUL_THROW_YAW_OFS;
        player->flags &= ~BE_FLAG_DAMAGEABLE;
        /* fallthrough */
    case BIRKIN_G4_DEAD_MAUL_THROW_SLIDE:
        if (player->anim.bytes.frame < G4_DEAD_MAUL_BLOOD_MAX_FRAME) {
            sv.vx = G4_MAUL_BLOOD_OFS - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vy = G4_MAUL_BLOOD_OFS - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vz = G4_MAUL_BLOOD_OFS - ((actor_rand_u8() & BYTE_MASK) * 2);
            p = F5_PTR_GET(player->parts, BirkinG4ModelPart);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 2) + G4_ESP_COLLAPSE_BASE_4), player->yaw.s, p->world_mtx, &sv);
        }
        if (player->anim.bytes.frame == 3) {
            sndmgr_queue_sfx_3d(G4_SFX_MAUL_THROW, &player->pos_x);
        }
        if (*F5_PTR_GET(player->anim_event_flags, u32) & G4_ANIM_EVT_FOOTSTEP) {
            sndmgr_play_footstep_sfx(2, 0, player);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, G4_RUMBLE_POWER_MAX, 0);
        }
        actor_extract_anim_root_delta(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(player, F5_PTR(void, skel_data), F5_PTR(void, anim_data), G4_ANIM_STEP_FAST);
        actor_apply_local_vel_xz(player, ANGLE_180);
        if (player->anim.bytes.frame == G4_DEAD_MAUL_THROW_END_FRAME) {
            player->state.bytes.phase = BIRKIN_G4_DEAD_MAUL_SETTLE;
            player->anim.word = G4_ANIM_DEAD_MAUL_SETTLE;
            pad_rumble_add_small(5, 0);
            pad_rumble_add_large(5, G4_RUMBLE_POWER_MED, 0);
            pad_rumble_add_ramp(G4_RUMBLE_DUR_RAMP, G4_RUMBLE_POWER_MAX, 0, 5);
        }
        break;
    case BIRKIN_G4_DEAD_MAUL_SETTLE:
        player->state.bytes.phase += skelanim_step_euler_keyframe(player, F5_PTR(void, player->alt_anim_table), F5_PTR(void, player->alt_anim_data), G4_ANIM_STEP_SLOW);
        break;
    case BIRKIN_G4_DEAD_MAUL_DONE:
        break;
    }
}

s32 birkin_g4_calc_wall_kick_yaw(BirkinG4YawActor *actor, s16 wall_axis) {
    s32 a = (~wall_axis & 1) << 10;
    u32 h = actor->rot_y;
    s32 b = a;

    if ((F5_PTR_ADDR(actor) << 1) & 1U) {
        a = 1;
        b = 2;
        actor->rot_z = h;
        actor->rot_pad = h;
        h = 3;
    }
    if ((F5_PTR_ADDR(actor) << 2) & 1U) {
        return h;
    }
    a = a - h;
    a = a + ANGLE_90;
    a = a & ANGLE_MASK;
    a = (u32)a < G4_ANGLE_180_U;
    if (a) {
        return b;
    }
    return b | ANGLE_180;
}

void birkin_g4_get_right_claw_mtx(BirkinG4ClawActor *actor, void *out_mtx) {

    BirkinG4ClawPart *parts;
    MATRIX *root_mtx;

    root_mtx = &actor->root_mtx;
    gte_rot_matrix_yxz(actor->rot_vec, root_mtx);
    parts = F5_PTR_GET(actor->parts, BirkinG4ClawPart);
    gte_comp_matrix_asm(root_mtx, &parts[0].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[9].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[10].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[15].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[16].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[17].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[18].mat, out_mtx);
}

void birkin_g4_get_left_claw_mtx(BirkinG4ClawActor *actor, void *out_mtx) {

    BirkinG4ClawPart *parts;
    MATRIX *root_mtx;

    root_mtx = &actor->root_mtx;
    gte_rot_matrix_yxz(actor->rot_vec, root_mtx);
    parts = F5_PTR_GET(actor->parts, BirkinG4ClawPart);
    gte_comp_matrix_asm(root_mtx, &parts[0].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[9].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[10].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[11].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[12].mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[13].mat, out_mtx);
}

void birkin_g4_align_claw_root(BirkinG4ClawActor *actor, s32 calc_dist, s32 is_left) {

    MATRIX mat;
    BirkinG4ClawPart *p;

    p = F5_PTR_GET(actor->parts, BirkinG4ClawPart);
    gte_rot_matrix_yxz(actor->rot_vec, &actor->root_mtx);
    gte_comp_matrix_asm(&actor->root_mtx, &p[0].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[9].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[10].mat, &mat);
    if (is_left == 0) {
        p = &p[19];
        gte_comp_matrix_asm(&mat, &p[-4].mat, &mat);
    } else {
        p = &p[14];
    }
    gte_comp_matrix_asm(&mat, &p[-3].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[-2].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[-1].mat, &mat);
    gte_comp_matrix_asm(&mat, &p[0].mat, &mat);
    if (calc_dist == 0) {
        actor->root_mtx.t[0] -= (mat.t[0] - p->world_x);
        actor->root_mtx.t[2] -= (mat.t[2] - p->world_z);
    } else {
        s32 dx = mat.t[0] - p->world_x;
        s32 dz = mat.t[2] - p->world_z;
        actor->move_speed = gte_sqrt_u32(dx * dx + dz * dz);
    }
}

void birkin_g4_jaw_dispatch(BirkinG4JawIdleActor *actor, void *jaw_part) {

    if (actor->status_flags & 1) {
        F5_FPTR_GET((&k_birkin_g4_jaw_state_tbl)[actor->jaw_state], BirkinG4StateFn)();
        morph_anim_eval_part_and_bones(actor, jaw_part);
    }
}

void birkin_g4_jaw_idle_breathe(BirkinG4JawIdleActor *actor, BirkinG4RoarJawPart *jaw_part) {
    u8 substate;
    PartSub *weights_a;
    PartSub *weights_b;

    substate = actor->jaw_substate;
    switch (substate) {
    case BIRKIN_G4_JAW_IDLE_INIT:
        actor->jaw_phase = 0U;
        actor->jaw_substate = 1U;
        actor->jaw_speed = G4_JAW_INIT_SPEED;

    case BIRKIN_G4_JAW_IDLE_PULSE_C:
        if (actor->jaw_phase == G4_JAW_PHASE_MAX) {
            actor->jaw_substate = 2U;
        }
        weights_a = F5_PTR_GET(jaw_part->morph_weights, PartSub);
        weights_a->jaw_weight_a >>= 1;
        weights_b = F5_PTR_GET(jaw_part->morph_weights, PartSub);
        weights_b->jaw_weight_b >>= 1;
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_c = (s16) (k_birkin_g4_jaw_pulse_curve[actor->jaw_phase] * G4_JAW_CURVE_SCALE);
        break;
    case BIRKIN_G4_JAW_IDLE_PULSE_A:
        if (actor->jaw_phase == G4_JAW_PHASE_MAX) {
            actor->jaw_substate = 3U;
        }
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_a = (s16) (k_birkin_g4_jaw_pulse_curve[actor->jaw_phase] * G4_JAW_CURVE_SCALE);
        break;
    case BIRKIN_G4_JAW_IDLE_PULSE_B:
        if (actor->jaw_phase == G4_JAW_PHASE_MAX) {
            actor->jaw_substate = 1U;
        }
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b = (s16) (k_birkin_g4_jaw_pulse_curve[actor->jaw_phase] * G4_JAW_CURVE_SCALE);
        break;
    }
    actor->jaw_phase = (u8) ((actor->jaw_phase + 1) & BIT_MASK_6);
}

void birkin_g4_jaw_roar_chomp(EnemyWork *actor, BirkinG4RoarJawPart *jaw_part) {

    s32 pad[2];

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_ROAR_INIT:
        actor->jaw_substate = BIRKIN_G4_JAW_ROAR_WIDEN;
        actor->jaw_speed = 0;
    case BIRKIN_G4_JAW_ROAR_WIDEN:
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_a += actor->jaw_speed;
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b += actor->jaw_speed / 4;
        actor->jaw_speed += 4;
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_c >>= 1;
        if (F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b > FX_QUARTER) {
            F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b = FX_QUARTER;
        }
        if (F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_a > G4_JAW_ROAR_WEIGHT_A_MAX) {
            F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_a = G4_JAW_ROAR_WEIGHT_A_MAX;
            actor->jaw_substate = BIRKIN_G4_JAW_ROAR_OPEN_FULL;
        }
        break;
    case BIRKIN_G4_JAW_ROAR_OPEN_FULL:
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_a -= actor->jaw_speed;
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b += actor->jaw_speed;
        actor->jaw_speed += 8;
        if (F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b > FX_ONE) {
            F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b = FX_ONE;
            actor->jaw_substate = BIRKIN_G4_JAW_ROAR_CHOMP_CLOSE;
            actor->jaw_speed = 0;
            actor->jaw_repeat_cnt = G4_JAW_ROAR_CHOMP_COUNT;
            {
                u32 a = actor_rand_u8();
                u32 b = actor_rand_u8();
                u32 c = actor_rand_u8();
                a &= BYTE_MASK; a <<= 1; a += FX_QUARTER;
                b &= BYTE_MASK; b += a;
                c &= BYTE_MASK; c += b;
                actor->jaw_target = c;
            }
        }
        break;
    case BIRKIN_G4_JAW_ROAR_CHOMP_CLOSE:
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_a >>= 1;
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b -= actor->jaw_speed;
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_c += actor->jaw_speed;
        actor->jaw_speed += G4_JAW_ROAR_CLOSE_ACCEL;
        if (actor->jaw_speed > G4_JAW_ROAR_CLOSE_MAX_SPD) {
            actor->jaw_speed = G4_JAW_ROAR_CLOSE_MAX_SPD;
        }
        if (F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_c > actor->jaw_target) {
            F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_c = actor->jaw_target;
            F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b = FX_ONE - actor->jaw_target;
            actor->jaw_substate = BIRKIN_G4_JAW_ROAR_CHOMP_OPEN;
            actor->jaw_speed = 0;
            actor->jaw_target -= (actor_rand_u8() & BYTE_MASK) + G4_JAW_ROAR_TARGET_SUB;
            if (--actor->jaw_repeat_cnt == -1) {
                actor->jaw_substate = BIRKIN_G4_JAW_ROAR_RELAX;
            }
        }
        break;
    case BIRKIN_G4_JAW_ROAR_CHOMP_OPEN:
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b += actor->jaw_speed;
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_c -= actor->jaw_speed;
        actor->jaw_speed += 8;
        if (actor->jaw_speed > G4_JAW_ROAR_OPEN_MAX_SPD) {
            actor->jaw_speed = G4_JAW_ROAR_OPEN_MAX_SPD;
        }
        if (F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_c < actor->jaw_target) {
            F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b = FX_ONE - actor->jaw_target;
            F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_c = actor->jaw_target;
            actor->jaw_substate = BIRKIN_G4_JAW_ROAR_CHOMP_CLOSE;
            actor->jaw_speed = 0;
            actor->jaw_target += (actor_rand_u8() & BYTE_MASK) + G4_JAW_ROAR_TARGET_ADD;
        }
        break;
    case BIRKIN_G4_JAW_ROAR_RELAX:
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b -= G4_JAW_ROAR_RELAX_STEP;
        F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_c -= G4_JAW_ROAR_RELAX_STEP;
        if (F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_c < 0) {
            F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_c = 0;
        }
        if (F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b < 0) {
            F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b = 0;
        }
        if (F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_b == 0 && F5_PTR_GET(jaw_part->morph_weights, PartSub)->jaw_weight_c == 0) {
            actor->jaw_state = 0;
            actor->jaw_substate = 0;
        }
        break;
    }
}

void birkin_g4_jaw_open_slow(BirkinG4JawSlowOpenActor *actor, Work2 *jaw_part) {

    s32 pad[2];
    s32 r;
    u8 idx;

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_SLOW_OPEN_INIT:
        actor->jaw_substate = BIRKIN_G4_JAW_SLOW_OPEN_MOVE;
        actor->jaw_speed = 0;
        r = actor_rand_u8();
        idx = (((r & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1) + 5;
        actor->jaw_bone_a = idx;
        actor->jaw_bone_b = G4_JAW_BONE_PAIR_SUM - idx;
        actor->jaw_target = k_birkin_g4_jaw_open_amp_tbl[actor_rand_u8() & BIT_MASK_5] + FX_HALF;
    case BIRKIN_G4_JAW_SLOW_OPEN_MOVE:
        F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight += actor->jaw_speed;
        actor->jaw_speed++;
        F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight += actor->jaw_speed / 3;
        if (F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight > FX_ONE - actor->jaw_target) {
            F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight = FX_ONE - actor->jaw_target;
        }
        F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[4].weight >>= 1;
        if (F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight > actor->jaw_target) {
            F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight = actor->jaw_target;
            actor->jaw_state = 6;
            actor->jaw_substate = 0;
        }
        break;
    }
}

void birkin_g4_jaw_snap_shut(BirkinG4JawSlowOpenActor *actor, Work2 *jaw_part) {
    s32 pad[2];

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_SNAP_INIT:
        actor->jaw_substate = BIRKIN_G4_JAW_SNAP_CLAMP;
        actor->jaw_speed = 8;
    case BIRKIN_G4_JAW_SNAP_CLAMP:
        F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight -= actor->jaw_speed;
        F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight -= actor->jaw_speed;
        if (F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight < 0) {
            F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight = 0;
        }
        actor->jaw_speed *= 2;
        F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[4].weight >>= 1;
        if (F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight < -G4_JAW_SNAP_MIN_WEIGHT) {
            F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight = -G4_JAW_SNAP_MIN_WEIGHT;
        }
        if (F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight == -G4_JAW_SNAP_MIN_WEIGHT &&
            F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight == 0) {
            actor->jaw_substate = BIRKIN_G4_JAW_SNAP_REBOUND;
            actor->jaw_speed = 0;
        }
        break;
    case BIRKIN_G4_JAW_SNAP_REBOUND:
        F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight += actor->jaw_speed;
        actor->jaw_speed += 1;
        if (F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight > 0) {
            F5_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight = 0;
            actor->jaw_substate = BIRKIN_G4_JAW_SNAP_DONE;
        }
        break;
    case BIRKIN_G4_JAW_SNAP_DONE:
        actor->jaw_state = 0;
        actor->jaw_substate = 0;
        break;
    }
}

void birkin_g4_jaw_open_fast(BirkinG4JawFastOpenActor *actor, BirkinG4JawSubPart *jaw_part) {

    s32 pad[2];
    u8 r;
    u8 idx;

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_FAST_OPEN_INIT:
        actor->jaw_substate = BIRKIN_G4_JAW_FAST_OPEN_MOVE;
        actor->jaw_speed = 0;
        r = actor_rand_u8();
        idx = ((r >> (actor_rand_u8() & 3)) & 1) + 5;
        actor->jaw_bone_a = idx;
        actor->jaw_bone_b = G4_JAW_BONE_PAIR_SUM - idx;
        actor->jaw_target = k_birkin_g4_jaw_open_amp_tbl[actor_rand_u8() & BIT_MASK_5] + FX_HALF;
    case BIRKIN_G4_JAW_FAST_OPEN_MOVE:
        F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x += actor->jaw_speed;
        actor->jaw_speed += 8;
        F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x += actor->jaw_speed / 3;
        if (F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x > FX_ONE - actor->jaw_target) {
            F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x = FX_ONE - actor->jaw_target;
        }
        F5_PTR_GET(jaw_part->morph_weights, Pair)[4].x >>= 1;
        if (F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x > actor->jaw_target) {
            F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x = actor->jaw_target;
            actor->jaw_state = 6;
            actor->jaw_substate = 0;
        }
        break;
    }
}

void birkin_g4_jaw_close(BirkinG4JawCloseActor *actor, BirkinG4JawSubPart *jaw_part) {
    s32 pad[2];

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_CLOSE_INIT:
        actor->jaw_substate = BIRKIN_G4_JAW_CLOSE_MOVE;
        actor->jaw_speed = 0;
    case BIRKIN_G4_JAW_CLOSE_MOVE:
        F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x -= actor->jaw_speed;
        F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x -= actor->jaw_speed;
        if (F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x < 0) {
            F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x = 0;
        }
        if (F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x < 0) {
            F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x = 0;
        }
        actor->jaw_speed += 2;
        F5_PTR_GET(jaw_part->morph_weights, Pair)[4].x >>= 1;
        if (F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x == 0 && F5_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x == 0) {
            actor->jaw_state = 0;
            actor->jaw_substate = 0;
        }
        break;
    }
}

void birkin_g4_jaw_gnash_loop(BirkinG4JawGnashActor *actor, BirkinG4GnashJawPart *jaw_part) {

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_GNASH_INIT:
        actor->jaw_cycle_cnt = 0;
        actor->jaw_substate = BIRKIN_G4_JAW_GNASH_SWING_POS;
        actor->jaw_speed = 0;
        actor->jaw_repeat_cnt = G4_JAW_GNASH_INIT_REPEAT;
        actor->jaw_target = ((actor_rand_u8() & BYTE_MASK) >> 1) + G4_JAW_GNASH_TARGET_INIT;
        actor->jaw_decel_flag = 0;
    case BIRKIN_G4_JAW_GNASH_SWING_POS:
        F5_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[4].val >>= 1;
        F5_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_a].val -= actor->jaw_speed;
        F5_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_b].val += actor->jaw_speed;
        if (actor->jaw_decel_flag != 0) {
            actor->jaw_speed -= 8;
            if (actor->jaw_speed < 0) {
                actor->jaw_substate = BIRKIN_G4_JAW_GNASH_SWING_NEG;
                actor->jaw_speed = 0;
                {
                    s32 r = ((actor_rand_u8() & BYTE_MASK) >> 1) + G4_JAW_GNASH_TARGET_NEG;
                    s16 val = F5_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_b].val;
                    actor->jaw_decel_flag = 0;
                    actor->jaw_target = val - r;
                }
                break;
            }
        } else {
            actor->jaw_speed += 4;
            if (actor->jaw_speed > G4_JAW_GNASH_MAX_SPD) {
                actor->jaw_speed = G4_JAW_GNASH_MAX_SPD;
            }
        }
        if (F5_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_b].val > actor->jaw_target && actor->jaw_decel_flag == 0) {
            actor->jaw_decel_flag = 1;
        }
        break;
    case BIRKIN_G4_JAW_GNASH_SWING_NEG:
        F5_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_a].val += actor->jaw_speed;
        F5_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_b].val -= actor->jaw_speed;
        if (actor->jaw_decel_flag != 0) {
            actor->jaw_speed -= 4;
            if (actor->jaw_speed < 0) {
                actor->jaw_substate = BIRKIN_G4_JAW_GNASH_SWING_POS;
                actor->jaw_speed = 0;
                {
                    s32 r = ((actor_rand_u8() & BYTE_MASK) >> 1) + G4_JAW_GNASH_TARGET_POS;
                    s16 val = F5_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_b].val;
                    actor->jaw_decel_flag = 0;
                    actor->jaw_target = val + r;
                }
                break;
            }
        } else {
            actor->jaw_speed += 2;
            if (actor->jaw_speed > G4_JAW_GNASH_MAX_SPD) {
                actor->jaw_speed = G4_JAW_GNASH_MAX_SPD;
            }
        }
        if (F5_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_b].val < actor->jaw_target && actor->jaw_decel_flag == 0) {
            actor->jaw_decel_flag = 1;
        }
        break;
    }
    actor->jaw_cycle_cnt = (actor->jaw_cycle_cnt + 1) & BIT_MASK_6;
}

void birkin_g4_update_head_aim(BirkinG4HeadAimActor *actor) {

    BirkinG4HeadAimVec3s vec;
    u16 ang;
    s32 v;
    s32 i;
    s32 sum;
    BirkinG4ModelPart *base;

    F5_PTR_SET(actor->aim_target, void, &g_player_actor);
    ik_calc_head_yaw_offset(actor, actor->rot_y, &ang);
    v = ang & ANGLE_MASK;
    ang = v;
    if (v >= G4_HEAD_YAW_HALF_PLUS_ONE) {
        ang = v - ANGLE_MASK;
    }
    i = 0;
    sum = 0;
    if (actor->status_flags & 1) {
        s32 *p1 = k_birkin_g4_head_aim_weights;
        BirkinG4WeightElem *p0 = F5_PTR_GET(F5_PTR_GET(actor->parts, BirkinG4ModelPart)[G4_PART_TORSO].aim_weights, BirkinG4WeightElem);
        do {
            sum += ((*p1 << 4) * p0[3].val) >> 16;
            p1++;
            i++;
            p0++;
        } while (i < 4);
        if (sum < -G4_HEAD_PITCH_MIN) {
            sum = -G4_HEAD_PITCH_MIN;
        }
        if (sum > 0) {
            sum = 0;
        }
    }
    base = F5_PTR_GET(actor->parts, BirkinG4ModelPart);
    i = (s32)F5_PTR_ADDR(&base[G4_PART_HEAD]);
    vec.x = F5_PTR(BirkinG4ModelPart, i)->rot_x;
    vec.y = F5_PTR(BirkinG4ModelPart, i)->rot_y + ang;
    vec.z = F5_PTR(BirkinG4ModelPart, i)->rot_z + sum;
    gte_rot_matrix_yxz(&vec, base[G4_PART_HEAD].local_mtx);
}

void birkin_g4_set_launch_vel(BirkinG4LaunchActor *actor, s16 yaw, void *local_vel) {

    BirkinG4LaunchVec3s sv;
    BirkinG4LaunchMtx mat;

    sv.vy = yaw;
    sv.vx = 0;
    sv.vz = 0;
    gte_rot_matrix_yxz(&sv, &mat);
    gte_apply_matrix_sv_asm(&mat, local_vel, actor->vel);
}

s32 birkin_g4_init_morph(BirkinG4EyeActor *actor, s32 buf_addr) {
    return F5_PTR_ADDR(skin_alloc_joint_blend_bufs(actor, &F5_PTR_GET(actor->parts, BirkinG4EyePart)[G4_PART_HEAD], &g_birkin_g4_skin_joint_0, F5_PTR(void, buf_addr)));
}

void birkin_g4_step_morph(BirkinG4EyeActor *actor) {
    BirkinG4EyePart *head_part;

    head_part = &F5_PTR_GET(actor->parts, BirkinG4EyePart)[G4_PART_HEAD];
    skin_blend_joint_vertices(actor, head_part, &g_birkin_g4_skin_joint_0);
    skin_submit_scaled_part_dl(actor, head_part);
}

void birkin_g4_set_eye_target(u8 eye_idx, s32 target_x, s32 target_y) {

    BirkinG4EyeUvState *eye;

    eye = &g_birkin_g4_eye_uv_states[eye_idx];
    eye->target_x = target_x;
    eye->target_y = target_y;
}

void birkin_g4_update_eye_uv(BirkinG4EyeActor *actor, u8 eye_idx) {

    BirkinG4EyeUvState *e = &g_birkin_g4_eye_uv_states[eye_idx];
    s16 old0 = e->accel_x;
    s16 old1 = e->accel_y;
    BirkinG4EyePart *part = &F5_PTR_GET(actor->parts, BirkinG4EyePart)[e->part_idx];

    if (e->uv_x > e->target_x) {
        e->accel_x = -1;
    }
    if (e->uv_x < e->target_x) {
        e->accel_x = 1;
    }
    if (e->uv_y > e->target_y) {
        e->accel_y = -1;
    }
    if (e->uv_y < e->target_y) {
        e->accel_y = 1;
    }

    if (-e->accel_x == old0) {
        e->vel_x.w = (e->vel_x.w * 2) / 3;
    }
    if (-e->accel_y == old1) {
        e->vel_y.w = (e->vel_y.w * 2) / 3;
    }

    if (e->uv_x == e->target_x) {
        s32 v = e->vel_x.w;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            e->uv_x = e->target_x;
            e->accel_x = 0;
            e->vel_x.w = 0;
        }
    }
    if (e->uv_y == e->target_y) {
        s32 v = e->vel_y.w;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            e->uv_y = e->target_y;
            e->accel_y = 0;
            e->vel_y.w = 0;
        }
    }

    if (e->uv_x == e->target_x && (e->uv_x >= e->max_x || e->uv_x <= e->min_x)) {
        e->vel_x.w = 0;
        e->accel_x = 0;
    }
    if (e->uv_y == e->target_y && (e->uv_y >= e->max_y || e->uv_y <= e->min_y)) {
        e->vel_y.w = 0;
        e->accel_y = 0;
    }

    {
        s8 tmp0 = e->uv_x;
        old0 = tmp0;
        old1 = e->uv_y;
        e->vel_x.w += e->accel_x;
        e->uv_x = tmp0 + e->vel_x.b.lo;
        e->vel_y.w += e->accel_y;
        e->uv_y += e->vel_y.b.lo;
    }

    if (e->uv_x > e->max_x) {
        e->uv_x = e->max_x;
    }
    if (e->uv_x < e->min_x) {
        e->uv_x = e->min_x;
    }
    if (e->uv_y > e->max_y) {
        e->uv_y = e->max_y;
    }
    if (e->uv_y < e->min_y) {
        e->uv_y = e->min_y;
    }

    { s16 d0 = e->uv_x - old0; s16 d1 = e->uv_y - old1; actor_scroll_part_tex_uv(part, d1, d0, g_em_eyeball_tex_slot); }
}

s32 birkin_g4_calc_leap_target(BirkinG4LeapActor *actor, BirkinG4LeapVec3s *out_pos, s16 offset_dist, u16 check_col) {

    BirkinG4LeapVec3s sv;
    MATRIX m;
    VECTOR v;
    s16 i;
    s32 dx, dz;

    sv.vy = actor_atan2_xz(((GState *)g_game_state)->pl_pos_x, ((GState *)g_game_state)->pl_pos_z, actor->pos_x, actor->pos_z);
    sv.vx = 0;
    sv.vz = 0;
    gte_rot_matrix_yxz(&sv, &m);
    sv.vx = offset_dist;
    sv.vy = 0;
    gte_apply_matrix_asm(&m, &sv, &v);
    v.vx += ((GState *)g_game_state)->pl_pos_x;
    v.vz += ((GState *)g_game_state)->pl_pos_z;
    if (check_col != 0) {
        if (sca_check_actor_collision(&v, G4_LEAP_COL_RADIUS, 1, G4_LEAP_COL_HEIGHT) != 0) {
            for (i = 0; i < 9; i++) {
                v.vx = ((GState *)g_game_state)->pl_pos_x + k_birkin_g4_leap_probe_ofs_tbl[i].x;
                v.vz = ((GState *)g_game_state)->pl_pos_z + k_birkin_g4_leap_probe_ofs_tbl[i].z;
                if (sca_check_actor_collision(&v, G4_LEAP_COL_RADIUS, 1, G4_LEAP_COL_HEIGHT) == 0) {
                    break;
                }
            }
        }
    }
    dx = v.vx - actor->pos_x;
    dz = v.vz - actor->pos_z;
    out_pos->vx = v.vx;
    out_pos->vz = v.vz;
    return gte_sqrt_u32(dx * dx + dz * dz);
}

void birkin_g4_update_jump_nodes(BirkinG4JumpActor *actor) {

    u32 best;
    s32 r;
    s32 x;
    s32 side;
    u8 i;
    u8 base;
    u8 cnt;
    u16 flg;

    best = S32_MAX_VAL;
    r = actor_rand_u8();
    side = ((r & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1;
    x = actor->pos_x;
    if (x < -G4_ARENA_WEST_BOUND_X) {
        side = 0;
    }
    if (x >= -G4_ARENA_EAST_BOUND_X) {
        side = 1;
    }
    i = 0;
    base = (side & BYTE_MASK) * 4;
    cnt = 0;
    flg = actor->g4_flags;
    g_birkin_g4_valid_jump_node_cnt = 0;
    if (flg & G4_FLAG_ALT_JUMP_SIDE) {
        base = ((side & BYTE_MASK) ^ 1) * 4;
    }
    do {
        if (actor_calc_turn_step_xz(actor, k_birkin_g4_crate_jump_nodes[base + i].x, k_birkin_g4_crate_jump_nodes[base + i].z, G4_CRATE_JUMP_TURN_THRESH) == 0) {
            g_birkin_g4_valid_jump_node_cnt += 1;
            g_birkin_g4_valid_jump_node_ids[cnt] = base + i;
            cnt++;
        }
    } while (++i < 4);
    i = 0;
    base = side * 8;
    g_birkin_g4_nearest_evade_node = 0;
    do {
        s32 dx = g_game_state_hi.pl_pos_x - k_birkin_g4_evade_hop_nodes[base + i].x;
        s32 dz = g_game_state_hi.pl_pos_z - k_birkin_g4_evade_hop_nodes[base + i].z;
        u32 d = gte_sqrt_u32(dx * dx + dz * dz);
        if (d < best) {
            g_birkin_g4_nearest_evade_node = base + i;
            best = d;
        }
    } while (++i < 8);
}
