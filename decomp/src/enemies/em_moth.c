/* enemies/em_moth.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Moth AI / state / flag constants */
#define MOTH_GAME_STOP_FLG             0x20000000
#define MOTH_GAME_EASY_FLG             0x20
#define MOTH_GAME_PARTNER_ACTIVE_FLG   0x10000000
#define MOTH_GLOBAL_GRAB_LOCK_FLG      0x20
#define MOTH_GLOBAL_GRAB_LOCK_CLR      0xFFDF
#define MOTH_BE_FLG_COL_MASK           0x1C000000
#define MOTH_BE_FLG_AIRBORNE           0x18000000
#define MOTH_BE_FLG_GROUND             0x0C000000
#define MOTH_BE_FLG_INIT               0xC00000
#define MOTH_BE_FLG_CORPSE             0x42
#define MOTH_BG_COL_MASK               0x400
#define MOTH_INVULN_GRAB_FLG           0x80
#define MOTH_INVULN_CLEAR_MASK         0x7F
#define MOTH_ATTR_PERCH_START_FLG      0x10
#define MOTH_PART_WING_BACKUP_FLG      0x4000
#define MOTH_PART_SCALE_ENABLE_FLG     0x400
#define MOTH_PART_MELT_ENABLE_FLG      0x10
#define MOTH_PART_GIB_LAUNCH_FLG       0x44A
#define MOTH_PART_TINT_OFS             0x60
#define MOTH_PART_STRIDE               0x178
#define MOTH_PART_COUNT_BODY           13U
#define MOTH_AI_EXTRA_WORDS            12
#define MOTH_AI_STATE_PERCHED          0xA
#define MOTH_AI_STATE_ARC_FLY          0xB
#define MOTH_WING_PART_FLAME_BASE      0xC
#define MOTH_WING_PART_EXPL_START      14
#define MOTH_WING_PART_EXPL_END        18
#define MOTH_WING_FX_SLOT_RIGHT_MID    0xA
#define MOTH_ANIM_EVENT_STEP_BIT       0x10000
#define MOTH_MOVE_FLG_GRAB_CLR         0xFE

/* Moth HP, collision dimensions, shadow, and range thresholds */
#define MOTH_HP_NORMAL                 0xFA
#define MOTH_HP_EASY                   0xC8
#define MOTH_SCORCH_HP_INIT            0x1E
#define MOTH_SCORCH_HP_HIT             0x0F
#define MOTH_SHADOW_PACKED_SIZE        0x057807D0
#define MOTH_COL_RAD                   0x320
#define MOTH_COL_HEIGHT                0x578
#define MOTH_COL_DEPTH_GROUND          0x3E8
#define MOTH_COL_DEPTH_PERCHED         0x7D0
#define MOTH_DETECT_RANGE              0x384
#define MOTH_DIST_MASK                 0x3FFFFFFF
#define MOTH_DIST_FLAG_MASK            0xC0000000
#define MOTH_DIST_PARTNER_VALID        0x40000000
#define MOTH_DIST_FAR_THRESH           0x2711
#define MOTH_DIST_MID_THRESH           0x1771
#define MOTH_DIST_APPROACH_FAR         10000
#define MOTH_DIST_APPROACH_MID         6000
#define MOTH_DIST_PURSUE_CLOSE         3000
#define MOTH_DIST_CHASE_STOP           0x6A4
#define MOTH_GRAB_CONE_DIST            0x73A
#define MOTH_GRAB_CONE_ANGLE           0x180
#define MOTH_GRAB_PUSH_NEAR            500
#define MOTH_GRAB_PUSH_FAR             1000
#define MOTH_SWOOP_DAMAGE              0x14

/* Moth routine words, sub-steps, and packed animation states */
#define MOTH_RTN_WALL_FLEE             0x01060000
#define MOTH_RTN_RECOVER               0x01090000
#define MOTH_RTN_LAND_IDLE             0x010C0000
#define MOTH_RTN_PLAYER_GRAB           0x05000000
#define MOTH_RTN_CORPSE                0x07000000
#define MOTH_SUB_STEP_1                0x100
#define MOTH_SUB_STEP_2                0x200
#define MOTH_SUB_STEP_3                0x300
#define MOTH_ANIM_SPD_1X               0x100
#define MOTH_ANIM_SPD_2X               0x200
#define MOTH_ANIM_IDLE                 0xF00
#define MOTH_ANIM_LAND_RESET           0x700
#define MOTH_ANIM_PL_GRAB_START        0x01000F00
#define MOTH_ANIM_TAKEOFF              0x01000700
#define MOTH_ANIM_CRAWL_APPROACH       0x02000F00
#define MOTH_ANIM_KNOCKDOWN            0x03000000
#define MOTH_ANIM_ARC_RECOVER          0x03000700
#define MOTH_ANIM_TURN_CRAWL           0x03000F00
#define MOTH_ANIM_FALL_RECOVERY        0x04000000
#define MOTH_ANIM_SWOOP_GLIDE          0x04000700
#define MOTH_ANIM_AIR_HOVER            0x04000F00
#define MOTH_ANIM_WALL_CLING           0x05000F00
#define MOTH_ANIM_DEATH_COLLAPSE       0x07000F00
#define MOTH_ANIM_PERCHED_IDLE         0x08000000
#define MOTH_ANIM_GRAB_LATCH           0x09000F00
#define MOTH_ANIM_GRAB_DRAIN           0x0A000000

/* Moth motion, timers, wings, FX, tints, and rumble */
#define MOTH_FLOOR_CLEARANCE_Y         0x30F
#define MOTH_ARC_FLOOR_CLEARANCE_Y     0xC3
#define MOTH_TAKEOFF_VEL_Y_STEP        0x14
#define MOTH_TAKEOFF_LIFT_Y            0x36
#define MOTH_LAND_BOUNCE_VEL_Y         0x50
#define MOTH_LAND_DECEL_X              0xA
#define MOTH_LAND_MIN_VEL_X            0xB
#define MOTH_LAND_GRAV_Y               0x1E
#define MOTH_SHORT_WAIT_BASE           0xF
#define MOTH_GRAB_APPROACH_FRAMES      26
#define MOTH_GRAB_LATCH_TIMER          0x14
#define MOTH_GRAB_TURN_STEP            0x18
#define MOTH_GRAB_PULL_Y               0x37
#define MOTH_GRAB_WOBBLE_Y             0x20
#define MOTH_RELEASE_VEL_X             0x64
#define MOTH_RELEASE_VEL_Y             0x28
#define MOTH_FALL_TERM_VEL_Y           0x1F4
#define MOTH_ATTACK_COOLDOWN_STD       0x3C
#define MOTH_ATTACK_COOLDOWN_LONG      0x78
#define MOTH_IDLE_WAIT_BASE            0x1E
#define MOTH_IDLE_WAIT_QUICK           0x14
#define MOTH_TURN_RATE                 0x30
#define MOTH_TURN_STEP_INIT            0x3C
#define MOTH_CRAWL_SPD_WINGLESS        0x32
#define MOTH_CRAWL_SPD_WINGED          0x4B
#define MOTH_CRAWL_SPD_SLOW            0x25
#define MOTH_CRAWL_TURN_STEP           0x10
#define MOTH_CRAWL_WOBBLE_MASK         0xE
#define MOTH_PURSUE_TURN_STEP          24
#define MOTH_PURSUE_WOBBLE_INIT_BASE   31
#define MOTH_PURSUE_WOBBLE_MIN         15
#define MOTH_PERCH_WAIT_BASE           0x96
#define MOTH_PERCH_DROP_VEL_X          0x46
#define MOTH_PERCH_DROP_SPIN           0x40
#define MOTH_PERCH_DROP_GRAV           0xA
#define MOTH_HOVER_BOB_HALF_PERIOD     0xF
#define MOTH_HOVER_VERT_STEP           0x6F
#define MOTH_POISON_DUST_OFS_X         0x400
#define MOTH_POISON_DUST_OFS_Z         0x600
#define MOTH_POISON_DUST_SCALE         0x10
#define MOTH_POISON_DUST_BASE_Y        0x32
#define MOTH_CHASE_TIMER_INIT_U        0x1C2U
#define MOTH_FALL_TURN_SPD             0x100
#define MOTH_FALL_MIN_VEL_Y            40
#define MOTH_FALL_RECOVERY_TIMER       40
#define MOTH_SCORCH_STAGE_DIV          10
#define MOTH_BURN_SFX_COOLDOWN         15
#define MOTH_WING_BURST_FLAP_CNT_U     0xCU
#define MOTH_WING_AMP_INIT             0x100
#define MOTH_WING_STATE_FLAP_FLG       0x80
#define MOTH_WING_MASK_NO_X_FLG        0x40
#define MOTH_WING_MASK_NO_Y_FLG        0x80
#define MOTH_WING_MASK_PART_L          0x83
#define MOTH_WING_MASK_PART_R          0x84
#define MOTH_WING_ANGLE_MIN            0x100
#define MOTH_WING_ANGLE_LOW_THRESH     0xFF
#define MOTH_WING_ANGLE_STEP           0x200
#define MOTH_WING_ANGLE_MAX            0x300
#define MOTH_BURN_TIMER_INIT           0x20
#define MOTH_BURN_TIMER_SHORT          0x10
#define MOTH_BURN_SCALE_INIT           0xFFF
#define MOTH_BURN_SCALE_STEP           0x80
#define MOTH_BURN_SCALE_MIN            0x400
#define MOTH_SPARK_TIMER_HIT           0x14
#define MOTH_SPARK_TIMER_DEATH         0x2D
#define MOTH_GIB_VEL_X                 0x1E
#define MOTH_GIB_VEL_Y                 0x14
#define MOTH_GIB_SCALE                 0xC00
#define MOTH_MELT_RATE                 0x1E
#define MOTH_MELT_SCALE_MIN_EX         0xC01
#define MOTH_MELT_SCALE_STEP           0x40
#define MOTH_TINT_EXPLOSIVE            0x502040
#define MOTH_TINT_GIB                  0x101010
#define MOTH_TINT_FLAME_CHAR           0x3F3F3F
#define MOTH_TINT_ACID_MELT            0x301040
#define MOTH_TINT_SPARK_CHAR           0x3F3F4F
#define MOTH_BLOOD_POOL_RGBA           0xAF4FAF00
#define MOTH_BLOOD_POOL_FRAMES         0x5A
#define MOTH_BLOOD_POOL_STEP_X         0xA
#define MOTH_BLOOD_POOL_STEP_Z         0xE
#define MOTH_SFX_PLAYER_GRAB_BITE      0x04020001
#define MOTH_FX_SPARK_ID               0xA
#define MOTH_FX_SPARK_DEATH_ID         0xB
#define MOTH_FX_WING_SHRED_ID          12
#define MOTH_FX_EXPLOSIVE_FLASH_ID     13
#define MOTH_FX_WING_DUST_WORLD        0x86
#define MOTH_FX_WORLD_SPACE_FLG        0x80
#define MOTH_RUMBLE_SWOOP_HIT          0xFA
#define MOTH_RUMBLE_GRAB_START         150
#define MOTH_RUMBLE_GRAB_SMALL_DUR     10
#define MOTH_RUMBLE_GRAB_LARGE_DUR     30
#define MOTH_RUMBLE_GRAB_DRAIN         250
#define MOTH_RUMBLE_GRAB_RELEASE       120
#define MOTH_RUMBLE_RELEASE_DUR        10
#define MOTH_TIMER_U16_SHIFT           16
#define MOTH_FLAP_U8_SHIFT             24
#define MOTH_ESP_ID_SHIFT              24
#define MOTH_ESP_SEQ_SHIFT             16

typedef enum MothGrabFallStep {
    MOTH_GRAB_FALL_INIT    = 0,
    MOTH_GRAB_FALL_DESCEND = 1,
    MOTH_GRAB_FALL_RECOVER = 2
} MothGrabFallStep;

typedef enum MothTurnStep {
    MOTH_TURN_INIT        = 0,
    MOTH_TURN_STEP_START  = 1,
    MOTH_TURN_STEP_ROTATE = 2,
    MOTH_TURN_PAUSE_START = 3,
    MOTH_TURN_PAUSE_WAIT  = 4
} MothTurnStep;

typedef enum MothApproachStage {
    MOTH_APPROACH_FAR = 0,
    MOTH_APPROACH_MID = 1
} MothApproachStage;

typedef enum MothHoverStep {
    MOTH_HOVER_INIT  = 0,
    MOTH_HOVER_SPRAY = 1,
    MOTH_HOVER_LAND  = 2
} MothHoverStep;

typedef enum MothPursueStep {
    MOTH_PURSUE_INIT  = 0,
    MOTH_PURSUE_CRAWL = 1,
    MOTH_PURSUE_PAUSE = 2
} MothPursueStep;

typedef enum MothArcGlideStep {
    MOTH_ARC_APEX      = 0,
    MOTH_ARC_MID_DROP  = 1,
    MOTH_ARC_DECEL     = 2,
    MOTH_ARC_TOUCHDOWN = 3
} MothArcGlideStep;

typedef enum MothArcRecoverStep {
    MOTH_ARC_REC_INIT = 0,
    MOTH_ARC_REC_STEP = 1,
    MOTH_ARC_REC_WAIT = 2
} MothArcRecoverStep;

typedef enum MothBurnWingsStep {
    MOTH_BURN_WINGS_INIT   = 0,
    MOTH_BURN_WINGS_SHRINK = 1,
    MOTH_BURN_WINGS_SWAP   = 2
} MothBurnWingsStep;

typedef enum MothBloodPoolStep {
    MOTH_BLOOD_INIT   = 0,
    MOTH_BLOOD_EXPAND = 1,
    MOTH_BLOOD_DONE   = 2
} MothBloodPoolStep;

typedef enum MothPlayerGrabStep {
    MOTH_PLGRAB_START         = 0,
    MOTH_PLGRAB_LOCKIN        = 1,
    MOTH_PLGRAB_DRAIN         = 2,
    MOTH_PLGRAB_RELEASE_START = 3,
    MOTH_PLGRAB_RELEASE_END   = 4
} MothPlayerGrabStep;

typedef enum MothWingFlapStep {
    MOTH_FLAP_INIT       = 0,
    MOTH_FLAP_UPSTROKE   = 1,
    MOTH_FLAP_DOWNSTROKE = 2
} MothWingFlapStep;

typedef struct {
    u8 pad0[0x8];
    u8 airborne_flag;
    u8 pad9[0x8];
    u8 perched_flag;
    u8 pad12[0x8];
    u8 sfx_cooldown;
    u8 wing_sfx_timer;
    u8 pad1C[0x6];
    s8 hit_sound_lock;
} MothMainSub;
typedef struct {
    u32 be_flg;
    u8 routine_0;
    u8 pad5[0x19F];
    s32 anim_bank_a;
    u8 pad1A8[0x70];
    s32 anim_bank_b;
    u8 pad21C[0x53];
    u8 invuln_flags;
    u8 pad270[0x44];
    MothMainSub sub;
} MothMainWork;
typedef struct {
    u8 pad0[0x19A60];
    s32 stop_flg;
} MothMainGameState;
typedef struct {
    u8 pad0[0x18340];
    F5_PTR_CELL(void) player_grab_cb;
    u8 pad18344[0x16F8];
    s32 system_flg;
} MothInitGameState;
typedef struct {
    u32 flags;
    u8 pad04[0x12C];
    s16 wing_ofs_x;
    s16 wing_ofs_y;
    s16 wing_step_x;
    s16 wing_step_y;
    s16 wing_amp;
    s16 wing_phase;
    u8 pad13C[0x3C];
} MothInitPart;
typedef struct {
    u32 be_flg;
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x100];
    s16 col_w;
    s16 col_h;
    s16 col_ofs_x;
    s16 col_ofs_y;
    s16 col_ofs_z;
    s16 col_rad;
    s16 col_height;
    s16 col_depth;
    u8 pad13C[0x6E];
    u16 attr_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_state;
    u8 pad1EC[0x1];
    s8 hp_thresh_c;
    s8 hp_thresh_b;
    s8 hp_thresh_a;
    u8 pad1F0[0x2];
    s16 hp;
    u8 pad1F4[0x14];
    u8 shadow_slot[0x2C];
    F5_PTR_CELL(MothInitPart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(void) target_actor;
    u8 pad254[0x8];
    s8 move_flags;
    s8 move_sub_flg;
    u8 pad25E[0x6];
    s16 damage_a;
    u8 pad266[0x2];
    s16 damage_b;
    u8 pad26A[0x2];
    s16 damage_c;
    u8 pad26E[0x2];
    s16 ai_timer;
    u8 pad272[0x12];
    s32 detect_mode;
    u8 pad288[0x2];
    s16 detect_range;
    u8 pad28C[0x28];
    union {
        s32 w[12];
        struct {
            u8 pad0[0x8];
            s8 airborne_flag;
            s8 wing_active;
            u8 padA[0x7];
            s8 perched_flag;
            u8 pad12[0x3];
            s8 scorch_stage;
            u8 pad16[0x1];
            s8 scorch_hp;
        } s;
    } ai_extra;
} MothInitWork;
typedef struct {
    u8 pad[0x19A78];
    u16 moth_global_flg;
} MothAiGameState;
typedef struct {
    u8 pad0[5];
    s8 routine_1;
    s16 routine_sub;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x144];
    u32 coll_flags;
    u8 pad1B0[0x32];
    s16 vel_y;
    u8 pad1E4[0x10];
    s16 gravity_step;
    u8 pad1F6[0x11];
    s8 swoop_hit_done;
    u8 pad208[0x56];
    s16 floor_y;
    u8 pad260[0xF];
    u8 invuln_flags;
    u8 pad270[0x44];
    u8 target_partner;
    u8 pad2B5[0xF];
    u8 can_perch;
    u8 pad2C5[1];
    u8 can_grab;
    u8 can_swoop_hit;
} MothSwoopWork;
typedef struct {
    u8 pad[0x19D3C];
    F5_PTR_CELL(MothSwoopWork) partner_actor;
} MothSwoopGameState;
typedef struct {
    u8 pad[0x19C72];
    s16 player_hp;
} MothLandGameState;
typedef struct MothGrabStartWork MothGrabStartWork;
struct MothGrabStartWork {
    u32 flags;
    union {
        u32 w;
        struct {
            u16 hi;
            s16 lo;
        } h;
    } routine_word;
    u8 pad08[0x5C];
    s16 rot_x;
    u8 pad66[0x17A];
    s16 vel_x;
    u8 pad1E2[6];
    u32 anim_state;
    u8 pad1EC[0x38];
    s32 anim_bank_a;
    s32 anim_bank_b;
    u8 pad22C[0x24];
    F5_PTR_CELL(MothGrabStartWork) grapple_actor;
    u8 pad254[0x1B];
    u8 invuln_flags;
    u8 pad270[0x1C];
    s32 dist_to_player;
    s32 dist_to_partner;
    u8 pad294[0x20];
    u8 target_partner;
    u8 pad2B5[0x29];
    u8 drain_tick_cnt;
};
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x1B8];
    s32 anim_state;
    u8 pad1EC[8];
    s16 drain_timer;
    u8 pad1F6[0x10];
    u8 struggle_cnt;
    s8 latch_timer;
    u8 pad208[0xB5];
    u8 wing_state;
} MothGrabDrainWork;
typedef struct {
    u8 pad00[0x19A85];
    s8 player_routine_1;
    s8 player_routine_2;
    u8 pad19A87[0x21];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} MothGrabDrainGameState;
typedef union {
    u32 w;
    struct {
        u8 b0;
        u8 b1;
        u8 b2;
        u8 b3;
    } b;
    struct {
        u16 h0;
        u16 h1;
    } h;
} MothRoutineUnion;
typedef struct {
    /* 0x000 */ u32 be_flg;
    /* 0x004 */ MothRoutineUnion routine;
    /* 0x008 */ u8 pad08[0x24];
    /* 0x02C */ s32 pos_y;
    /* 0x030 */ u8 pad30[0x36];
    /* 0x066 */ s16 rot_y;
    /* 0x068 */ u8 pad68[0x178];
    /* 0x1E0 */ s16 vel_x;
    /* 0x1E2 */ s16 vel_y;
    /* 0x1E4 */ u8 pad1E4[0x4];
    /* 0x1E8 */ u32 anim_state;
    /* 0x1EC */ u8 pad1EC[0x8];
    /* 0x1F4 */ s16 fall_timer;
    /* 0x1F6 */ u8 pad1F6[0x10];
    /* 0x206 */ s8 spin_dir;
    /* 0x207 */ u8 pad207[0x57];
    /* 0x25E */ s16 floor_y;
    /* 0x260 */ u8 pad260[0xF];
    /* 0x26F */ u8 invuln_flags;
    /* 0x270 */ u8 pad270[0x4C];
    /* 0x2BC */ u8 airborne_flag;
    /* 0x2BD */ u8 wing_state;
    /* 0x2BE */ u8 pad2BE[0xA];
    /* 0x2C8 */ u8 attack_cooldown;
} MothGrabFallWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 moth_global_flg;
} MothGrabFallGameState;
typedef struct MothTurnWork {
    u8 pad0[0x5];
    s8 routine_1;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } routine_sub;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    u16 rot_x;
    u16 rot_y;
    u8 pad68[0x180];
    s32 anim_state;
    u8 pad1EC[0x6];
    s16 hp;
    s16 turn_timer;
    s16 turn_step;
    u8 pad1F8[0x77];
    u8 invuln_flags;
    u8 pad270[0x44];
    u8 target_partner;
    u8 pad2B5[0x8];
    u8 wing_state;
    u8 pad2BE[0x1];
    s8 turn_mode;
    u8 pad2C0[0x8];
    u8 attack_cooldown;
} MothTurnWork;
typedef struct {
    u8 pad0[0x19C72];
    s16 player_hp;
    u8 pad19C74[0xC8];
    F5_PTR_CELL(MothTurnWork) partner_actor;
} MothTurnGameState;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    u8 pad2C[0x1C6];
    s16 hp;
} MothCrawlPlayerRef;
typedef struct {
    u8 pad0[9];
    u8 wing_state;
    u8 padA;
    s8 crawl_mode;
} MothCrawlStepSub;
typedef struct {
    u8 pad0[0x64];
    u16 rot_x;
    s16 rot_y;
    u8 pad68[0x178];
    u16 vel_x;
    u8 pad1E2[0x12];
    u16 crawl_timer;
    u8 pad1F6[0x1E];
    F5_PTR_CELL(s32) step_tbl_ptr;
    u8 pad218[0x48];
    s16 prev_pos_x;
    s16 prev_pos_z;
    u8 pad264[0x50];
    MothCrawlStepSub sub;
} MothCrawlStepWork;
typedef struct {
    u8 target_partner;
    u8 pad01[9];
    u8 approach_step;
    s8 crawl_mode;
    u8 pad0C[6];
    u8 turn_dir;
    s8 step_counter;
} MothCrawlApproachSub;
typedef struct {
    u8 pad00[5];
    u8 routine_1;
    union {
        u16 h;
        struct {
            u8 routine_sub;
            u8 routine_3;
        } b;
    } routine_sub;
    u8 pad08[0x5C];
    s16 rot_x;
    u8 pad66[0x17A];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[8];
    s16 crawl_timer;
    u8 pad1F6[0x96];
    s32 dist_to_player;
    s32 dist_to_partner;
    u8 pad294[0x20];
    MothCrawlApproachSub ai_sub;
} MothCrawlApproachWork;
typedef struct {
    u8 pad0[0x19D3C];
    F5_PTR_CELL(void) partner_actor;
} MothPartnerGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 target_partner;
    u8 pad01[0xA];
    s8 crawl_mode;
    u8 pad0C[8];
    u8 attack_cooldown;
} MothCrawlPursueSub;
typedef struct {
    u8 pad00[0x28];
    s32 pos[3];
    u8 pad34[0x23B];
    u8 invuln_flags;
} MothCrawlPursuePlayer;
typedef struct {
    u8 pad00[5];
    s8 routine_1;
    union {
        u16 half;
        struct {
            u8 routine_2;
            u8 routine_3;
        } b;
    } state;
    u8 pad08[0x5C];
    u16 rot_x;
    u16 rot_y;
    u8 pad68[0x178];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 pad1E6;
    u32 anim_state;
    u8 pad1EC[8];
    s16 crawl_timer;
    s16 wobble_idx;
    u8 pad1F8[0x1C];
    F5_PTR_CELL(u32) step_tbl_ptr;
    u8 pad218[0x48];
    s16 prev_pos_x;
    s16 prev_pos_z;
    u8 pad264[0xB];
    u8 invuln_flags;
    u8 pad270[0x1C];
    s32 dist_to_player;
    s32 dist_to_partner;
    u8 pad294[0x20];
    MothCrawlPursueSub sub;
} MothCrawlPursueWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 moth_global_flg;
} MothCrawlPursueGameState;
typedef struct MothArcFlyWork {
    u8 pad0[0x5];
    s8 routine_1;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } routine_sub;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x144];
    s32 coll_flags;
    u8 pad1B0[0x32];
    s16 vel_y;
    u8 pad1E4[0x10];
    s16 gravity_step;
    u8 pad1F6[0x11];
    s8 swoop_hit_done;
    u8 pad208[0x56];
    s16 floor_y;
    u8 pad260[0xF];
    u8 invuln_flags;
    u8 pad270[0x44];
    u8 target_partner;
    u8 pad2B5[0xF];
    u8 can_perch;
    u8 pad2C5[0x1];
    u8 can_grab;
    u8 can_swoop_hit;
    u8 pad2C8[0x10];
    s16 arc_timer;
} MothArcFlyWork;
typedef struct {
    u8 pad0[0x19D3C];
    F5_PTR_CELL(MothArcFlyWork) partner_actor;
} MothArcFlyGameState;
typedef struct {
    u8 pad[0x19C72];
    s16 player_hp;
} MothArcRecoverGameState;
typedef struct {
    u8 pad[0x19A3C];
    u32 system_flg;
} MothFleeGameState;
typedef struct {
    u8 target_partner;
    u8 pad01[0x0F];
    u8 can_perch;
    u8 pad11;
    u8 can_grab;
    u8 can_swoop_hit;
    u8 pad14[0x0A];
    s16 saved_vel_x;
    s16 saved_vel_y;
} MothFallSetupSub;
typedef struct {
    u8 pad00[5];
    u8 routine_1;
    u8 pad06[0x22];
    s32 pos_x;
    s32 pad2C;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        u32 w;
        u8 b[4];
    } anim_state;
    u8 pad1EC[8];
    s16 fall_timer;
    u8 pad1F6[0xBE];
    MothFallSetupSub sub;
    u8 prev_weapon_id;
    u8 same_wpn_flag;
} MothFallSetupWork;
typedef struct {
    u8 pad00[0x19D3C];
    F5_PTR_CELL(MothFallSetupWork) partner_actor;
} MothFallSetupGameState;
typedef struct MothFlameScorchWork {
    u8 pad_0[0x5];
    u8 routine_1;
    s16 routine_sub;
    u8 pad_1[0x22C];
    F5_PTR_CELL(u8) parts;
    u8 pad_2[0x37];
    u8 invuln_flags;
    u8 pad_3[0x4C];
    u8 airborne_flag;
    u8 wing_state;
    u8 pad_4[0x7];
    u8 perched_flag;
    u8 pad_5[0x5];
    s8 scorch_hp;
    u8 pad_6[0xA];
    u8 prev_weapon_id;
} MothFlameScorchWork;
typedef struct {
    s32 tint_color;
    u8 pad4[0x50];
    s32 mesh_ptr_a;
    s32 mesh_ptr_b;
    s32 mesh_ptr_c;
    s32 mesh_ptr_d;
} MothBurnPartMesh;
typedef struct {
    u32 flags;
    u8 pad4[0x5C];
    MothBurnPartMesh mesh;
    u8 padC4[0x60];
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[0x4E];
} MothBurnPart;
typedef struct {
    u8 pad0[6];
    s8 burn_active;
    s8 burn_sub;
    u8 pad8[1];
    u8 wing_state;
    u8 padA[2];
    u8 saved_r1;
    u8 saved_r2;
    u8 saved_r3;
    u8 padF[8];
    s8 scorch_hp;
    s8 burn_timer;
} MothBurnWingsSub;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 sub_step;
        } b;
    } routine_word;
    u8 pad8[0x24];
    s32 pos_y;
    u8 pad30[0x1B8];
    s32 anim_state;
    u8 pad1EC[0x48];
    F5_PTR_CELL(MothBurnPart) parts;
    u8 pad238[0x26];
    s16 floor_y;
    u8 pad260[0xF];
    u8 invuln_flags;
    u8 pad270[0x44];
    MothBurnWingsSub ai_sub;
} MothBurnWingsWork;
typedef struct {
    u8 pad00[0x60];
    s32 tint_color;
    u8 pad64[0x114];
} MothFlamethrowerPart;
typedef struct {
    u8 pad00[5];
    u8 routine_1;
    s16 routine_sub;
    u8 pad08[0x22C];
    F5_PTR_CELL(MothFlamethrowerPart) parts;
    u8 pad238[0x37];
    u8 invuln_flags;
    u8 pad270[0x4C];
    u8 airborne_flag;
    u8 wing_state;
    u8 pad2BE[7];
    u8 perched_flag;
    u8 pad2C6[5];
    s8 scorch_hp;
    u8 pad2CC[2];
    u8 burn_sfx_timer;
    u8 pad2CF[7];
    u8 prev_weapon_id;
    u8 same_wpn_flag;
} MothFlamethrowerWork;
typedef struct {
    u8 pad0[0x21962];
    u8 gore_flags;
} MothExplosiveGameState;
typedef struct {
    u32 flags;
    u8 pad04[0x5C];
    u32 tint_color;
    u8 pad64[0xC0];
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[0x6];
    u16 launch_yaw;
    s16 launch_vel_y;
    s16 launch_vel_x;
    s16 launch_spin_x;
    s16 launch_spin_y;
    s16 launch_pad;
    s16 launch_grav;
    u8 pad13E[0x3A];
} MothExplosivePart;
typedef struct {
    u8 pad0[0x5];
    u8 routine_1;
    u8 routine_2;
    u8 pad7[0x5F];
    u16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(MothExplosivePart) parts;
    u8 pad238[0x36];
    u8 hit_count;
} MothExplosiveWork;
typedef struct MothCorpseWork {
    s32 be_flg;
    u8 pad_0[0x1];
    u8 routine_1;
} MothCorpseWork;
typedef struct {
    u8 pad[0x19A78];
    u16 moth_global_flg;
} MothCorpseGameState;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[0x1BC];
    s32 anim_state;
    u8 pad1EC[0x70];
    u8 move_flags;
    u8 pad25D[0x12];
    u8 invuln_flags;
} MothPlayerGrabWork;
typedef struct {
    u8 pad0[0x19A5C];
    s32 status_flg;
    u8 pad1[0x2DC];
    F5_PTR_CELL(s32) partner_actor;
} MothSelectTargetGameState;
typedef struct {
    u8 pad[0x19D3C];
    F5_PTR_CELL(u8) partner_actor;
} MothConeCheckGameState;
typedef struct {
    u8 pad0[0x19A5C];
    s32 status_flg;
    u8 pad1[0x19A80 - 0x19A60];
    s32 player_be_flg;
    u8 pad2[0x19D3C - 0x19A84];
    s32 partner_actor;
} MothSwoopHitGameState;
typedef struct {
    u8 pad[0x19D3C];
    F5_PTR_CELL(s32) partner_actor;
} MothTargetDmgGameState;
typedef struct {
    u8 pad[0x19D3C];
    F5_PTR_CELL(u8) partner_actor;
} MothTargetDeadGameState;
typedef struct {
    u8 world_space_flg;
    u8 esp_seq_base;
    u16 esp_seq_ofs;
    u16 esp_param;
} MothPartFxEntry;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} MothWingFxEntry;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} MothRotFxEntry;

typedef s32 (*MothFn0)(void);
typedef s32 (*MothStateFn)(void *, s32, s32);
typedef void (*MothDeathFn)(void *, s32, s32);
typedef s32 (*MothWingStateFn)(void *, void *);

typedef void (*k_moth_main_state_tbl_PcFn)(MothMainWork *, s32, s32);
extern F5_FPTR_CELL(k_moth_main_state_tbl_PcFn) k_moth_main_state_tbl[];
typedef void (*k_moth_ai_state_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_moth_ai_state_tbl_PcFn) k_moth_ai_state_tbl[];
extern u8 k_moth_far_action_tbl[];
extern u8 k_moth_close_action_tbl[];
extern F5_FPTR_CELL(MothStateFn) k_moth_swoop_state_tbl;
extern s16 k_moth_takeoff_param_tbl[];
extern F5_FPTR_CELL(MothFn0) k_moth_grab_state_tbl;
extern u8 k_moth_grab_drain_part_tbl[];
extern u16 k_moth_crawl_wobble_pitch_tbl[];
extern F5_FPTR_CELL(MothFn0) k_moth_wall_perch_state_tbl;
extern u8 k_moth_wall_perch_jitter_tbl[];
extern F5_FPTR_CELL(MothFn0) k_moth_wall_ambush_state_tbl;
typedef void (*k_moth_arc_fly_state_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_moth_arc_fly_state_tbl_PcFn) k_moth_arc_fly_state_tbl[];
extern F5_FPTR_CELL(MothFn0) k_moth_damage_weapon_tbl[];
extern u8 k_moth_weapon_fx_id_tbl[];
extern u8 k_moth_weapon_wing_fx_tbl[];
extern F5_FPTR_CELL(MothStateFn) k_moth_knockdown_state_tbl;
typedef void (*k_moth_flame_dmg_state_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_moth_flame_dmg_state_tbl_PcFn) k_moth_flame_dmg_state_tbl[];
extern s32 k_moth_scorch_tint_tbl[];
extern F5_FPTR_CELL(MothStateFn) k_moth_flamethrower_state_tbl;
extern F5_FPTR_CELL(MothFn0) k_moth_death_weapon_tbl[];
extern F5_FPTR_CELL(MothFn0) k_moth_death_flame_state_tbl;
extern u8 k_moth_pl_grab_fx_part_tbl[];
extern F5_FPTR_CELL(MothWingStateFn) k_moth_wing_state_tbl;
extern s32 k_gte_identity_mtx;
extern s16 k_moth_wing_fx_ofs_tbl[];

extern void col_resolve_actor_all(MothMainWork *);
extern void col_check_actor_bg(MothMainWork *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 actor_check_struggle_input(void);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern void actor_set_defeated_flag(void *);
extern void shadow_set_slot_color(void *, s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 partner_ai_apply_damage(void *, s32, s32);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
typedef struct {
    union { s8 s; u8 u; } target_partner;
    union { s8 s; u8 u; } flap_counter;
    union { s16 s; u16 u; } wing_angle_a;
    union { s16 s; u16 u; } wing_angle_b;
    union { s8 s; u8 u; } wing_mode;
    union { s8 s; u8 u; } wing_step;
    union { s8 s; u8 u; } airborne_flag;
    u8 wing_state;
    union { s8 s; u8 u; } approach_stage;
    s8 crawl_turn_step;
    u8 saved_r1;
    u8 saved_r2;
    u8 saved_r3;
    u8 flee_trigger;
    s8 wall_approach_flag;
    union { s8 s; u8 u; } perched_flag;
    s8 close_range_flag;
    s8 far_range_flag;
    union { s8 s; u8 u; } attack_cooldown;
    u8 flee_stage;
    u8 reserved_f[2];
    u8 wing_fx_timer;
    u8 blood_pool_step;
    u8 reserved_g;
    s8 spark_timer;
    u16 saved_vel_x;
    u16 saved_vel_y;
    u16 saved_vel_z;
    u8 prev_weapon_id;
    u8 sfx_suppress;
    u8 reserved_h[2];
    union { s16 s; u16 u; } origin_x;
    union { s16 s; u16 u; } origin_z;
    union { s8 s; u8 u; } stuck_cnt;
    union { s8 s; u8 u; } quick_idle_flag;
} MothAiExtra;

typedef struct {
    u8 reserved_a[4];
    u16 radius_x;
    u16 radius_z;
} MothShadowSlot;

typedef struct {
    s32 flags;
    u8 routine_0;
    s8 routine_1;
    union {
        s16 pair;
        struct {
            u8 step;
            u8 sub;
        } parts;
    } routine_sub;
    u8 reserved_a[0x24];
    s32 pos_y;
    u8 reserved_b[0x36];
    union {
        s16 s;
        u16 u;
    } yaw;
    union {
        s16 s;
        u16 u;
    } roll;
    u8 reserved_c[0x176];
    s16 vel_x;
    s16 vel_y;
    u8 reserved_d[4];
    s32 anim_state;
    u8 reserved_e[8];
    union {
        s16 s;
        u16 u;
    } saved_yaw;
    u8 reserved_f[0x10];
    s8 spin_dir;
    u8 reserved_g[0x57];
    s16 floor_y;
    u8 reserved_h[0x5C];
    s8 air_flag;
    u8 reserved_i[6];
    s8 wing_flag_a;
    s8 wing_flag_b;
    s8 wall_perch_flag;
} MothActorWork;

typedef struct {
    s32 flags;
    u8 reserved_a[4];
    u8 local_mtx[0x30];
    u8 world_mtx[0x14];
    s16 world_x_hi;
    s16 world_x_lo;
    s16 world_y_hi;
    s16 world_y_lo;
    s16 world_z_hi;
    s16 world_z_lo;
    struct {
        s16 rx;
        s16 ry;
        s16 rz;
        s16 pad;
    } rot_vec;
    s32 tint_color;
    u8 reserved_c[0xC0];
    s16 scale_x;
    union {
        s16 s;
        u16 u;
    } scale_y;
    union {
        s16 s;
        u16 u;
    } scale_z;
    u8 reserved_d[6];
    s16 melt_ofs_x;
    s16 melt_ofs_y;
    s8 melt_rate_x;
    s8 melt_rate_y;
    s16 melt_rate_z;
    u8 reserved_e[0x40];
} MothPartWork;

typedef struct {
    s32 be_flg;
    union {
        s32 w;
        struct { u8 main; u8 sub; u8 step; u8 sub_step; } b;
        struct { s8 smain; s8 ssub; s8 sstep; s8 ssub_step; } sb;
        struct { u16 hi; union { s16 s; u16 u; } lo; } h;
    } state;
    u8 reserved_a[0x20];
    union {
        s32 w;
        struct { s16 hi; s16 lo; } h;
        struct { u16 uhi; u16 ulo; } uh;
    } pos_x;
    union {
        s32 w;
        struct { s16 hi; s16 lo; } h;
    } pos_y;
    union {
        s32 w;
        struct { s16 hi; s16 lo; } h;
        struct { u16 uhi; u16 ulo; } uh;
    } pos_z;
    u8 reserved_b[0x30];
    union { s16 s; u16 u; } rot_x;
    union { s16 s; u16 u; } rot_y;
    union { s16 s; u16 u; } rot_z;
    u8 reserved_c[0xC2];
    s16 col_w;
    s16 col_h;
    u8 reserved_d[4];
    s16 col_ofs_z;
    u8 reserved_e[4];
    s16 col_depth;
    u8 reserved_f[0x6E];
    u16 attr_flags;
    s32 bg_hit_flags;
    u8 reserved_g[0x30];
    union { s16 s; u16 u; } vel_x;
    union { s16 s; u16 u; } vel_y;
    union { s16 s; u16 u; } vel_z;
    u8 reserved_h[2];
    s32 anim_state;
    u8 reserved_i[6];
    s16 hp;
    union { s16 s; u16 u; } timer;
    union { s16 s; u16 u; } aux_timer;
    u8 reserved_j[0xE];
    s8 phase_a;
    union { s8 s; u8 u; } phase_b;
    F5_PTR_CELL(MothShadowSlot) shadow_slot;
    u8 reserved_k[8];
    F5_PTR_CELL(s32) anim_event_flags;
    u8 reserved_l[0x1C];
    F5_PTR_CELL(MothPartWork) parts;
    u8 reserved_m[0x26];
    s16 floor_y;
    u8 reserved_n[0xF];
    u8 invuln_flags;
    s16 ai_timer;
    u8 reserved_o[0x1A];
    union { s32 s; u32 u; } dist_to_player;
    s32 dist_to_partner;
    u8 reserved_p[0x20];
    MothAiExtra extra;
} MothWork;

typedef struct {
    u8 reserved_a[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 reserved_b[0x1BE];
    s16 life;
    u8 reserved_c[0x7B];
    u8 damage_cnt;
} MothTargetWork;

void moth_check_wall_flee(void *work_ptr);
void moth_spawn_wing_dust_burst(void *work_ptr);
void moth_check_flee_threshold(void *work_ptr);
void moth_damage_fall_setup(MothFallSetupWork *work, s32 anim_bank, s32 anim_data);
void moth_death_ground_collapse(void *work_ptr, s32 anim_bank, s32 anim_data);
void moth_corpse_blood_pool(void *work_ptr);
void moth_player_grabbed_cb(MothPlayerGrabWork *player, s32 anim_bank, s32 anim_data);
void moth_update_wings(void *work_ptr);
void moth_wing_flap_step(void *work_ptr, MothAiExtra *extra);
s32 *moth_select_target(void *work_ptr);
s32 moth_check_target_in_cone(void *work_ptr, s32 use_partner, s32 max_dist, s16 cone_angle);
s32 moth_apply_swoop_hit(void *work_ptr);
void moth_set_target_damage(s32 use_partner, s32 hit_hemi);
void moth_set_target_dead(s32 use_partner);
void moth_spawn_part_fx(void *work_ptr, s32 part_idx, u8 fx_idx);
void moth_spawn_wing_fx(void *work_ptr, s32 fx_id, s32 ofs_idx);
void moth_spawn_rotated_fx(void *work_ptr, s32 fx_id, SVECTOR *origin, void *local_ofs);
void moth_set_hitbox_mode(void *work_ptr, s32 perched);

extern u8 g_game_state[];
extern u8 g_player_actor[];
extern u8 k_moth_esp_def_tbl[];
extern F5_FPTR_CELL(MothDeathFn) k_moth_death_std_state_tbl;

extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern u8 actor_same_facing_hemi(void *, void *);
extern void actor_trigger_anim_sfx(void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 blk_path_update_enemy_route(void *, void *, s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void moth_main(MothMainWork *work) {

    MothMainSub *sub = &work->sub;

    if (((MothMainGameState *)g_game_state)->stop_flg & MOTH_GAME_STOP_FLG) {
        return;
    }
    if (work->invuln_flags & MOTH_INVULN_CLEAR_MASK) {
        work->invuln_flags--;
    } else {
        sub->hit_sound_lock = 0;
    }
    if (sub->sfx_cooldown != 0) {
        sub->sfx_cooldown--;
    }
    F5_FPTR_GET(k_moth_main_state_tbl[work->routine_0], k_moth_main_state_tbl_PcFn)(work, work->anim_bank_a, work->anim_bank_b);
    moth_update_wings(work);
    if (sub->wing_sfx_timer != 0) {
        u8 r = actor_rand_u8() & 3;
        if (r != 0) {
            moth_spawn_part_fx(work, (u8)(r - 1), MOTH_FX_SPARK_ID);
        } else {
            moth_spawn_wing_fx(work, MOTH_FX_SPARK_ID, actor_rand_u8() & 3);
            moth_spawn_wing_fx(work, MOTH_FX_SPARK_ID, (actor_rand_u8() & 3) | 4);
        }
        sub->wing_sfx_timer--;
    }
    work->be_flg &= ~MOTH_BE_FLG_COL_MASK;
    work->be_flg |= (sub->airborne_flag != 0 || sub->perched_flag != 0) ? MOTH_BE_FLG_AIRBORNE : MOTH_BE_FLG_GROUND;
    col_resolve_actor_all(work);
    col_check_actor_bg(work, MOTH_BG_COL_MASK);
}

void moth_init(MothInitWork *work, s32 anim_bank, s32 anim_data) {

    u32 i;
    s16 hp;
    s8 third;
    MothInitPart *p;

    work->state.w = RE2_RTN_MOVE_0;
    work->damage_c = 0;
    work->damage_b = 0;
    work->damage_a = 0;
    work->be_flg |= MOTH_BE_FLG_INIT;
    for (i = 0; i < MOTH_AI_EXTRA_WORDS; i++) {
        work->ai_extra.w[i] = 0;
    }
    work->vel_x = 0;
    work->vel_y = 0;
    work->vel_z = 0;
    hp = MOTH_HP_NORMAL;
    if (((MothInitGameState *)g_game_state)->system_flg & MOTH_GAME_EASY_FLG) {
        hp = MOTH_HP_EASY;
    }
    third = hp / 3;
    work->hp = hp;
    work->be_flg |= MOTH_BE_FLG_GROUND;
    work->hp_thresh_a = third;
    work->hp_thresh_b = third;
    work->hp_thresh_c = third;
    shadow_alloc_slot(work->shadow_slot, 0, MOTH_SHADOW_PACKED_SIZE, 0, &work->pos_x);
    F5_PTR_SET(work->target_actor, void, (s32 *)g_player_actor);
    work->move_flags = 1;
    p = F5_PTR_GET(work->parts, MothInitPart);
    work->move_sub_flg = 0;
    p->wing_step_x = 8;
    p->wing_amp = MOTH_WING_AMP_INIT;
    p->wing_ofs_x = 0;
    p->wing_ofs_y = 0;
    p->wing_step_y = 0;
    p->wing_phase = 0;
    work->detect_mode = 1;
    work->col_ofs_x = 0;
    work->col_ofs_y = 0;
    work->col_ofs_z = -MOTH_COL_RAD;
    work->col_rad = MOTH_COL_RAD;
    work->col_height = MOTH_COL_HEIGHT;
    work->col_depth = MOTH_COL_DEPTH_GROUND;
    work->col_w = MOTH_COL_RAD;
    work->col_h = MOTH_COL_HEIGHT;
    work->detect_range = MOTH_DETECT_RANGE;
    moth_set_hitbox_mode(work, 0);
    p = &F5_PTR_GET(work->parts, MothInitPart)[13];
    for (i = 0; i < 4; i++) {
        p->flags |= MOTH_PART_WING_BACKUP_FLG;
        p++;
    }
    work->ai_extra.s.wing_active = 1;
    work->ai_extra.s.scorch_stage = 2;
    work->ai_extra.s.scorch_hp = MOTH_SCORCH_HP_INIT;
    if (work->attr_flags & MOTH_ATTR_PERCH_START_FLG) {
        work->state.b.b1 = MOTH_AI_STATE_PERCHED;
        work->anim_state = MOTH_ANIM_PERCHED_IDLE;
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
        work->ai_extra.s.perched_flag = 1;
        work->ai_extra.s.airborne_flag = 1;
        work->ai_timer = 0;
    } else {
        work->anim_state = 0;
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    }
    F5_PTR_SET(((MothInitGameState *)g_game_state)->player_grab_cb, void, moth_player_grabbed_cb);
}

void moth_ai_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    MothAiExtra *extra = &work->extra;
    moth_select_target(work);
    if (extra->attack_cooldown.u != 0) {
        extra->attack_cooldown.u--;
    }
    F5_FPTR_GET(k_moth_ai_state_tbl[work->state.b.sub], k_moth_ai_state_tbl_PcFn)(work, anim_bank, anim_data);
    extra->saved_r1 = work->state.b.sub;
    extra->saved_r2 = work->state.b.step;
    extra->saved_r3 = work->state.b.sub_step;
    extra->saved_vel_x = work->vel_x.u;
    extra->saved_vel_y = work->vel_y.u;
    extra->saved_vel_z = work->vel_z.u;
    if (((MothAiGameState *)g_game_state)->moth_global_flg & MOTH_GLOBAL_GRAB_LOCK_FLG) {
        extra->attack_cooldown.u = MOTH_ATTACK_COOLDOWN_STD;
    }
}

void moth_idle_wait(MothWork *work, s32 anim_bank, s32 anim_data) {

    u16 rem_timer;
    u16 wait_frames;

    if (work->state.b.step == 0) {
        work->state.b.step = 1U;
        if (work->extra.quick_idle_flag.u == 0) {
            wait_frames = (actor_rand_u8() & BIT_MASK_5) + MOTH_IDLE_WAIT_BASE;
        } else {
            wait_frames = MOTH_IDLE_WAIT_QUICK;
        }
        work->timer.u = wait_frames;
        work->extra.quick_idle_flag.u = 0U;
        work->anim_state = MOTH_ANIM_IDLE;
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    rem_timer = work->timer.u - 1;
    work->timer.u = rem_timer;
    if ((rem_timer << MOTH_TIMER_U16_SHIFT) == 0) {
        work->state.sb.ssub = 1;
        work->state.h.lo.s = 0;
    }
}

void moth_choose_action(MothWork *work, s32 anim_bank, s32 anim_data) {

    s32 target_dist;
    MothAiExtra *extra;

    extra = &work->extra;
    if (work->extra.target_partner.u != 0) {
        target_dist = work->dist_to_partner & MOTH_DIST_MASK;
    } else {
        target_dist = work->dist_to_player.s;
    }
    if (target_dist >= MOTH_DIST_FAR_THRESH) {
        extra->approach_stage.s = 0;
        work->state.b.sub = k_moth_far_action_tbl[actor_rand_u8() & 7];
        if (!(extra->wing_state & 1)) {
            work->state.b.sub = 9U;
        }
        extra->far_range_flag = 1;
        extra->close_range_flag = 0;
    } else if ((target_dist >= MOTH_DIST_MID_THRESH) || (extra->attack_cooldown.u != 0)) {
        extra->approach_stage.s = 1;
        work->state.b.sub = k_moth_far_action_tbl[actor_rand_u8() & 7];
        if (!(extra->wing_state & 1)) {
            work->state.b.sub = 9U;
        }
        extra->far_range_flag = 1;
        extra->close_range_flag = 0;
    } else {
        work->extra.approach_stage.s = 2;
        work->state.b.sub = 4U;
        if (extra->wing_state & 1) {
            work->state.b.sub = k_moth_close_action_tbl[actor_rand_u8() & 7];
        }
        extra->far_range_flag = 0;
        extra->close_range_flag = 1;
    }
    work->state.h.lo.s = 0;
    work->rot_x.s = 0;
    moth_check_wall_flee(work);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_check_wall_flee(void *work_ptr) {
    MothWork *work = work_ptr;
    if (!(work->attr_flags & 1) && (work->extra.flee_trigger != 0) && (work->extra.wing_state & 1)) {
        work->state.w = MOTH_RTN_WALL_FLEE;
    }
}

void moth_swoop_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    F5_FPTR_GET((&k_moth_swoop_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
}

void moth_takeoff_ascend(MothWork *work) {
    s32 s1;
    s32 s2;

    s2 = work->extra.approach_stage.u;
    s1 = s2 << 2;
    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1;
        work->vel_y.s = -MOTH_TAKEOFF_VEL_Y_STEP;
        work->vel_x.s = 0;
        work->vel_z.s = 0;
        work->timer.s = k_moth_takeoff_param_tbl[s1 + 2];
        work->extra.origin_x.u = work->pos_x.uh.ulo;
        work->extra.origin_z.u = work->pos_z.uh.ulo;
        work->anim_state = MOTH_ANIM_TAKEOFF;
        work->rot_x.s = 0;
        work->extra.airborne_flag.s = 1;
        work->phase_b.s = 0;
        moth_spawn_wing_dust_burst(work);
    }
    work->vel_y.s -= MOTH_TAKEOFF_VEL_Y_STEP;
    work->pos_y.w += (work->vel_y.s >> 4) - MOTH_TAKEOFF_LIFT_Y;
    if (work->vel_y.s < k_moth_takeoff_param_tbl[s1 + 1]) {
        s16 spd = k_moth_takeoff_param_tbl[s2 * 4];
        work->state.h.lo.s = MOTH_SUB_STEP_1;
        work->anim_state = MOTH_ANIM_SWOOP_GLIDE;
        work->vel_x.s = spd;
    }
}

void moth_spawn_wing_dust_burst(void *work_ptr) {

    moth_spawn_wing_fx(work_ptr, MOTH_FX_WING_DUST_WORLD, 1);
    moth_spawn_wing_fx(work_ptr, MOTH_FX_WING_DUST_WORLD, 8);
    moth_spawn_wing_fx(work_ptr, MOTH_FX_WING_DUST_WORLD, 3);
    moth_spawn_wing_fx(work_ptr, MOTH_FX_WING_DUST_WORLD, MOTH_WING_FX_SLOT_RIGHT_MID);
    moth_spawn_wing_fx(work_ptr, MOTH_FX_WING_DUST_WORLD, 6);
    moth_spawn_wing_fx(work_ptr, MOTH_FX_WING_DUST_WORLD, 7);
}

void moth_swoop_glide(MothSwoopWork *work) {

    MothSwoopWork *pl;
    s32 v;

    if (work->target_partner != 0) {
        pl = F5_PTR_GET(((MothSwoopGameState *)g_game_state)->partner_actor, MothSwoopWork);
    } else {
        pl = (MothSwoopWork *)g_player_actor;
    }
    if (work->swoop_hit_done == 0 && work->can_swoop_hit != 0) {
        work->rot_y += actor_calc_turn_step_xz(work, pl->pos_x, pl->pos_z, 4);
        work->swoop_hit_done = moth_apply_swoop_hit(work);
        if (work->swoop_hit_done != 0) {
            work->rot_y += (actor_rand_u8() & 1) ? ANGLE_11_25 : -ANGLE_11_25;
        }
    }
    work->vel_y += work->gravity_step;
    actor_apply_local_vel_yz(work, 0, 0);
    if (work->vel_y >= 0 && work->pos_y + MOTH_FLOOR_CLEARANCE_Y >= work->floor_y) {
        work->routine_sub = MOTH_SUB_STEP_2;
        return;
    }
    v = work->vel_y;
    if (v < 0) {
        v = -v;
    }
    if (v < work->gravity_step * 2) {
        if (work->can_perch != 0 && (work->coll_flags & 1)) {
            work->routine_1 = 7;
            work->routine_sub = 0;
        }
        if (work->can_grab != 0 && moth_check_target_in_cone(work, 0, MOTH_GRAB_CONE_DIST, MOTH_GRAB_CONE_ANGLE) != 0) {
            work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
            pl->invuln_flags |= MOTH_INVULN_GRAB_FLG;
            work->routine_1 = 3;
            work->routine_sub = 0;
        }
    }
}

void moth_land_touchdown(MothWork *work) {

    s16 floor_y;
    u16 next_vel_x;
    u16 next_vel_y;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        work->anim_state = MOTH_ANIM_LAND_RESET;
        work->pos_y.w = (s32) work->floor_y;
        moth_spawn_wing_dust_burst(work);
        work->vel_y.s = -MOTH_LAND_BOUNCE_VEL_Y;
        sndmgr_queue_actor_sfx(7, work);
    }
    actor_apply_local_vel_yz(work, 0, 0);
    next_vel_x = work->vel_x.u - MOTH_LAND_DECEL_X;
    work->vel_x.u = next_vel_x;
    if ((s16) next_vel_x < MOTH_LAND_MIN_VEL_X) {
        work->vel_x.u = 5U;
    }
    next_vel_y = work->vel_y.u + MOTH_LAND_GRAV_Y;
    work->vel_y.u = next_vel_y;
    if ((next_vel_y << MOTH_TIMER_U16_SHIFT) > 0) {
        floor_y = work->floor_y;
        if (work->pos_y.w >= floor_y) {
            work->pos_y.w = (s32) floor_y;
            work->state.h.lo.s = MOTH_SUB_STEP_3;
            work->extra.airborne_flag.s = 0;
            sndmgr_queue_actor_sfx(7, work);
        }
    }
}

void moth_land_recover(MothWork *work) {

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1;
        work->timer.u = (actor_rand_u8() & BIT_MASK_4) + MOTH_SHORT_WAIT_BASE;
    }
    if (--work->timer.s == 0) {
        work->state.w = RE2_RTN_MOVE_1;
        if (((MothLandGameState *)g_game_state)->player_hp < 0) {
            work->state.w = MOTH_RTN_RECOVER;
        }
    }
    moth_check_wall_flee(work);
}

void moth_grab_dispatch(MothWork *work) {
    F5_FPTR_GET((&k_moth_grab_state_tbl)[work->state.b.step], MothFn0)();
}

void moth_grab_start(MothGrabStartWork *work) {


    s32 dist;
    s32 sub;

    work->routine_word.h.lo = MOTH_SUB_STEP_1;
    work->flags |= 2;
    work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
    F5_PTR_SET(((MothGrabStartWork *)g_player_actor)->grapple_actor, MothGrabStartWork, work);
    ((MothGrabStartWork *)g_player_actor)->anim_bank_a = work->anim_bank_a;
    ((MothGrabStartWork *)g_player_actor)->routine_word.w = MOTH_RTN_PLAYER_GRAB;
    ((MothGrabStartWork *)g_player_actor)->anim_bank_b = work->anim_bank_b;
    ((MothGrabStartWork *)g_player_actor)->invuln_flags |= MOTH_INVULN_GRAB_FLG;
    work->anim_state = MOTH_ANIM_GRAB_LATCH;
    if (work->target_partner != 0) {
        dist = work->dist_to_partner & MOTH_DIST_MASK;
    } else {
        dist = work->dist_to_player;
    }
    if (actor_same_facing_hemi(work, (MothGrabStartWork *)g_player_actor)) {
        sub = MOTH_GRAB_PUSH_NEAR;
    } else {
        sub = MOTH_GRAB_PUSH_FAR;
    }
    work->rot_x = 0;
    work->drain_tick_cnt = 0;
    work->vel_x = (dist - sub) / MOTH_GRAB_APPROACH_FRAMES;
}

void moth_grab_latch_drain(MothGrabDrainWork *work, s32 anim_bank, s32 anim_data) {


    if (work->routine.b.b3 == 0) {
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X) != 0) {
            work->routine.b.b3 = 1;
            work->drain_timer = MOTH_GRAB_LATCH_TIMER;
            work->latch_timer = MOTH_GRAB_LATCH_TIMER;
            work->struggle_cnt = 0;
            work->anim_state = MOTH_ANIM_GRAB_DRAIN;
            skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
            ((MothGrabDrainGameState *)g_game_state)->player_routine_2 = 1;
        }
        actor_apply_local_vel_xz(work, 0);
        actor_turn_toward_xz(work, ((MothGrabDrainGameState *)g_game_state)->player_pos_x, ((MothGrabDrainGameState *)g_game_state)->player_pos_z, MOTH_GRAB_TURN_STEP);
        if (!(work->wing_state & 1)) {
            work->pos_y -= MOTH_GRAB_PULL_Y;
        }
        return;
    }
    work->drain_timer -= actor_check_struggle_input();
    if (work->drain_timer <= 0 || work->latch_timer <= 0) {
        work->routine.h.h2 = MOTH_SUB_STEP_2;
        ((MothGrabDrainGameState *)g_game_state)->player_routine_1 = 3;
        return;
    }
    if (!(actor_rand_u8() & 7)) {
        moth_spawn_part_fx(work, k_moth_grab_drain_part_tbl[actor_rand_u8() & 3], 2);
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
    work->pos_y += (work->struggle_cnt++ & 2) ? MOTH_GRAB_WOBBLE_Y : -MOTH_GRAB_WOBBLE_Y;
    if (!(work->struggle_cnt & 3)) {
        work->latch_timer -= 3;
        if (pl_apply_damage(3, 0) == 2) {
            moth_set_target_dead(0);
            work->routine.h.h2 = MOTH_SUB_STEP_2;
        }
    }
}

void moth_grab_release_fall(MothGrabFallWork *work, s32 anim_bank, s32 anim_data) {

    switch (work->routine.b.b3) {
    case MOTH_GRAB_FALL_INIT:
        work->vel_x = -MOTH_RELEASE_VEL_X;
        work->vel_y = MOTH_RELEASE_VEL_Y;
        work->routine.b.b3 = 1;
        work->invuln_flags &= MOTH_INVULN_CLEAR_MASK;
        work->fall_timer = work->rot_y;
        work->spin_dir = (s8)((actor_rand_u8() & 1) ? ANGLE_11_25 : -ANGLE_11_25);
        work->anim_state = MOTH_ANIM_AIR_HOVER;
    case MOTH_GRAB_FALL_DESCEND:
        if (work->vel_y < MOTH_FALL_TERM_VEL_Y) {
            work->vel_y += MOTH_RELEASE_VEL_Y;
        }
        work->rot_y += (s8)work->spin_dir;
        actor_apply_local_vel_yz(work, work->fall_timer - work->rot_y, 0);
        if (work->vel_y >= 0) {
            if (work->pos_y + MOTH_FLOOR_CLEARANCE_Y >= work->floor_y) {
                work->pos_y = work->floor_y;
                work->airborne_flag = 0;
                work->be_flg &= ~2;
                sndmgr_queue_actor_sfx(7, work);
                ((MothGrabFallGameState *)g_game_state)->moth_global_flg &= ~MOTH_GLOBAL_GRAB_LOCK_FLG;
                if (work->wing_state & 1) {
                    work->routine.b.b1 = 1;
                    work->attack_cooldown = MOTH_ATTACK_COOLDOWN_LONG;
                    work->routine.h.h1 = 0;
                    work->anim_state = MOTH_ANIM_FALL_RECOVERY;
                } else {
                    work->routine.b.b3 = 2;
                    work->fall_timer = MOTH_IDLE_WAIT_BASE;
                    work->anim_state = 0;
                }
            }
        }
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
        break;
    case MOTH_GRAB_FALL_RECOVER:
        if (--work->fall_timer == 0) {
            work->routine.b.b1 = 1;
            work->routine.h.h1 = 0;
            work->attack_cooldown = MOTH_ATTACK_COOLDOWN_STD;
        }
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
        break;
    }
}

void moth_turn_in_place(MothTurnWork *work, s32 anim_bank, s32 anim_data) {

    MothTurnWork *target;
    s16 turn;

    if (work->target_partner != 0) {
        target = F5_PTR_GET(((MothTurnGameState *)g_game_state)->partner_actor, MothTurnWork);
    } else {
        target = (MothTurnWork *)g_player_actor;
    }
    turn = actor_calc_turn_step_xz(work, target->pos_x, target->pos_z, MOTH_TURN_RATE);
    if (target->hp < 0) {
        turn = -turn;
    }
    switch (work->routine_sub.b.b0) {
    case MOTH_TURN_INIT:
        work->routine_sub.b.b0 = 1;
        work->turn_mode = turn;
        work->turn_step = MOTH_TURN_STEP_INIT;
        work->rot_x = 0;
    case MOTH_TURN_STEP_START:
        work->routine_sub.b.b0 = 2;
        work->turn_timer = (actor_rand_u8() & BIT_MASK_4) + MOTH_SHORT_WAIT_BASE;
        work->anim_state = MOTH_ANIM_TURN_CRAWL;
    case MOTH_TURN_STEP_ROTATE:
        work->rot_y += work->turn_mode;
        work->rot_x = k_moth_crawl_wobble_pitch_tbl[work->turn_timer & 7];
        if (--work->turn_timer == 0) {
            work->routine_sub.b.b0 = 3;
        }
        break;
    case MOTH_TURN_PAUSE_START:
        work->routine_sub.b.b0 = 4;
        work->anim_state = MOTH_ANIM_IDLE;
        work->turn_timer = (actor_rand_u8() & BIT_MASK_4) + MOTH_SHORT_WAIT_BASE;
        work->rot_x = 0;
    case MOTH_TURN_PAUSE_WAIT:
        if (--work->turn_timer == 0) {
            work->routine_sub.b.b0 = 1;
        }
        break;
    }
    if (--work->turn_step == 0 || turn == 0) {
        if ((work->wing_state & 1) && ((MothTurnGameState *)g_game_state)->player_hp >= 0) {
            work->routine_1 = MOTH_AI_STATE_ARC_FLY;
        } else {
            work->routine_1 = 9;
        }
        work->routine_sub.s = 0;
    }
    if (!(work->wing_state & 1) && work->attack_cooldown == 0 && moth_check_target_in_cone(work, 0, MOTH_GRAB_CONE_DIST, MOTH_GRAB_CONE_ANGLE) != 0) {
        work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
        target->invuln_flags |= MOTH_INVULN_GRAB_FLG;
        work->routine_1 = 3;
        work->routine_sub.s = 0;
    }
    moth_check_wall_flee(work);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
}

void moth_crawl_step(MothCrawlStepWork *work, s32 anim_bank, s32 anim_data) {


    MothCrawlPlayerRef *e1130 = (MothCrawlPlayerRef *)g_player_actor;
    MothCrawlStepSub *sub = &work->sub;
    s32 v;
    s32 cur;
    u16 spd;

    blk_path_update_enemy_route(work, &e1130->pos_x, 0, 0);
    v = actor_calc_turn_step_xz(work, work->prev_pos_x, work->prev_pos_z, sub->crawl_mode);
    cur = work->rot_y;
    { s32 res;
    if (e1130->hp >= 0) res = cur + (s16)v; else res = cur - (s16)v;
    work->rot_y = res; }
    work->rot_x = k_moth_crawl_wobble_pitch_tbl[(work->crawl_timer & MOTH_CRAWL_WOBBLE_MASK) >> 1];
    spd = (sub->wing_state & 1) ? MOTH_CRAWL_SPD_WINGLESS : MOTH_CRAWL_SPD_WINGED;
    work->vel_x = spd;
    if (!(*F5_PTR_GET(work->step_tbl_ptr, s32) & MOTH_ANIM_EVENT_STEP_BIT)) {
        work->vel_x = spd >> 1;
    }
    actor_apply_local_vel_xz(work, 0);
}

void moth_crawl_approach(MothCrawlApproachWork *work, s32 anim_bank, s32 anim_data) {

    s32 dist;
    MothCrawlApproachSub *sub = &work->ai_sub;
    s16 uninit;

    if (work->ai_sub.target_partner != 0) {
        dist = work->dist_to_partner & MOTH_DIST_MASK;
    } else {
        dist = work->dist_to_player;
    }
    if (work->routine_sub.b.routine_sub == 0) {
        work->routine_sub.b.routine_sub = 1;
        work->anim_state = MOTH_ANIM_CRAWL_APPROACH;
        work->vel_x = MOTH_CRAWL_SPD_WINGLESS;
        work->crawl_timer = (dist >> 1) / MOTH_CRAWL_SPD_WINGLESS;
        sub->crawl_mode = MOTH_CRAWL_TURN_STEP;
        work->vel_z = 0;
        work->vel_y = 0;
        work->rot_x = 0;
    }
    moth_crawl_step((void *)work, anim_bank, anim_data);
    if (--work->crawl_timer == 0 || uninit == 0) {
        work->routine_1 = MOTH_AI_STATE_ARC_FLY;
        switch (sub->approach_step) {
        case MOTH_APPROACH_FAR:
            if (dist > MOTH_DIST_APPROACH_FAR) {
                work->routine_1 = 1;
            }
            break;
        case MOTH_APPROACH_MID:
            if (dist > MOTH_DIST_APPROACH_MID) {
                work->routine_1 = 1;
            } else {
                sub->step_counter = 0;
                sub->turn_dir = 1;
            }
            break;
        }
        sub->approach_step++;
        work->routine_sub.h = 0;
    }
    moth_check_wall_flee(work);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
}

void moth_turn_toward_wall(MothWork *work, s32 anim_bank, s32 anim_data) {

    MothWork *a3;
    s32 v0;
    s32 diff;
    s8 step;
    u8 idx;

    if (work->extra.target_partner.u != 0) {
        a3 = (MothWork *)F5_PTR_GET(((MothPartnerGameState *)g_game_state)->partner_actor, void);
    } else {
        a3 = (MothWork *)g_player_actor;
    }
    if (work->state.b.step == 0) {
        work->state.b.step = 1;
        work->rot_y.u &= ANGLE_MASK;
        v0 = actor_atan2_xz(
            work->pos_x.h.lo,
            work->pos_z.h.lo,
            a3->pos_x.h.lo,
            a3->pos_z.h.lo) + ANGLE_180;
        work->timer.s = (v0 & ANGLE_270) + ((v0 & ANGLE_45) * 2);
        diff = work->rot_y.s - work->timer.s;
        if (diff < 0) {
            diff = -diff;
        }
        work->aux_timer.s = diff;
        step = -MOTH_TURN_RATE;
        if (work->rot_y.s < work->timer.s) {
            step = MOTH_TURN_RATE;
        }
        work->phase_a = step;
        if (work->aux_timer.u & ANGLE_180) {
            work->aux_timer.s = ANGLE_MASK - work->aux_timer.u;
            work->phase_a = -work->phase_a;
        }
        work->phase_b.u = 0;
        work->anim_state = MOTH_ANIM_TURN_CRAWL;
    }
    work->rot_y.u += work->phase_a;
    idx = work->phase_b.u++;
    work->rot_x.u = k_moth_crawl_wobble_pitch_tbl[idx & 7];
    if ((work->aux_timer.s -= MOTH_TURN_RATE) <= 0) {
        work->extra.wall_approach_flag = 1;
        work->state.sb.ssub = MOTH_AI_STATE_ARC_FLY;
        work->state.h.lo.s = 0;
        work->extra.approach_stage.s = 1;
        work->rot_y.s = work->timer.s;
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_wall_perch_dispatch(MothWork *work) {
    F5_FPTR_GET((&k_moth_wall_perch_state_tbl)[work->state.b.step], MothFn0)();
}

s32 moth_wall_perch_cling(MothWork *work, s32 anim_bank, s32 anim_data) {

    s32 anim_done;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        work->anim_state = MOTH_ANIM_WALL_CLING;
        moth_set_hitbox_mode(work, 1);
        work->extra.perched_flag.s = 1;
        work->rot_x.s = 0;
    }
    anim_done = skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    if (anim_done != 0) {
        work->state.h.lo.s = MOTH_SUB_STEP_1;
        work->be_flg |= 4;
        moth_set_hitbox_mode(work, 1);
        work->vel_x.s = MOTH_FLOOR_CLEARANCE_Y;
        actor_apply_local_vel_xz(work, 0);
        work->anim_state = MOTH_ANIM_PERCHED_IDLE;
        work->rot_z.u -= ANGLE_90;
        anim_done = skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    }
    return anim_done;
}

void moth_wall_perch_wait(MothWork *work, s32 anim_bank, s32 anim_data) {

    u16 rem_timer;
    s32 r;
    u8 t;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        r = actor_rand_u8();
        t = k_moth_wall_perch_jitter_tbl[r & 7];
        work->extra.flee_trigger = 0U;
        work->timer.u = (u16) ((s8) t + MOTH_PERCH_WAIT_BASE);
    }
    rem_timer = work->timer.u - 1;
    work->timer.u = rem_timer;
    if (((rem_timer << MOTH_TIMER_U16_SHIFT) == 0) || (work->extra.flee_trigger != 0)) {
        work->state.h.lo.s = MOTH_SUB_STEP_2;
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_wall_perch_drop(MothActorWork *work, s32 anim_bank, s32 anim_data) {

    u16 saved_roll;

    if (work->routine_sub.parts.sub == 0) {
        work->routine_sub.parts.sub = 1;
        work->vel_x = -MOTH_PERCH_DROP_VEL_X;
        work->vel_y = 0;
        work->saved_yaw.u = work->yaw.u;
        work->spin_dir = (actor_rand_u8() & 1) ? MOTH_PERCH_DROP_SPIN : -MOTH_PERCH_DROP_SPIN;
        work->anim_state = MOTH_ANIM_AIR_HOVER;
    }
    if (work->roll.s < 0) {
        work->roll.s += ANGLE_11_25;
    } else {
        work->roll.s = 0;
        work->wall_perch_flag = 0;
    }
    work->yaw.u += work->spin_dir;
    if (work->vel_y < MOTH_FALL_TERM_VEL_Y) {
        work->vel_y += MOTH_PERCH_DROP_GRAV;
    }
    saved_roll = work->roll.u;
    work->roll.s = 0;
    actor_apply_local_vel_yz(work, work->saved_yaw.s - work->yaw.s, 0);
    work->roll.s = saved_roll;
    if ((work->pos_y + MOTH_FLOOR_CLEARANCE_Y) >= work->floor_y) {
        work->pos_y = work->floor_y - MOTH_FLOOR_CLEARANCE_Y;
        work->air_flag = 0;
        sndmgr_queue_actor_sfx(7, work);
        if (work->roll.s >= 0) {
            if (work->routine_0 == 1) {
                work->routine_1 = 0;
                work->routine_sub.pair = 0;
            } else {
                work->routine_sub.pair = MOTH_SUB_STEP_2;
            }
            work->flags &= ~4;
            moth_set_hitbox_mode(work, 0);
            work->wing_flag_b = 0;
            work->wing_flag_a = 0;
            work->anim_state = MOTH_ANIM_IDLE;
            work->pos_y = work->floor_y;
        }
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
}

void moth_hover_poison_dust(MothWork *work, s32 anim_bank, s32 anim_data) {

    SVECTOR sv1;
    SVECTOR sv2;
    s32 pad[8];

    switch (work->state.b.step) {
    case MOTH_HOVER_INIT:
        work->aux_timer.s = 6;
        work->phase_a = MOTH_HOVER_BOB_HALF_PERIOD;
        work->state.b.step = 1;
        work->vel_y.s = 0;
        work->extra.airborne_flag.s = 1;
        work->phase_b.s = -8;
        work->anim_state = MOTH_ANIM_AIR_HOVER;
        work->rot_x.s = 0;
        moth_spawn_wing_dust_burst(work);
    case MOTH_HOVER_SPRAY:
        if (work->state.b.sub_step == 0) {
            work->pos_y.w -= MOTH_HOVER_VERT_STEP;
            if (work->pos_y.w <= work->floor_y - MOTH_FLOOR_CLEARANCE_Y) {
                work->state.b.sub_step = 1;
            }
        } else {
            work->pos_y.w += work->phase_b.s;
            if (work->phase_a == MOTH_HOVER_BOB_HALF_PERIOD || work->phase_a == 7) {
                sndmgr_queue_actor_sfx(5, work);
            }
            if (--work->phase_a == 0) {
                work->phase_a = MOTH_HOVER_BOB_HALF_PERIOD;
                {
                    s32 neg = work->phase_b.s;
                    work->phase_b.s = -neg;
                }
                if (--work->aux_timer.s == 0) {
                    work->state.b.step = 2;
                    work->anim_state = MOTH_ANIM_IDLE;
                }
            }
        }
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
        if (work->aux_timer.s < 6) {
            sv1.vx = work->pos_x.h.lo;
            sv1.vy = work->pos_y.h.lo;
            sv1.vz = work->pos_z.h.lo;
            sv2.vx = MOTH_POISON_DUST_OFS_X - ((actor_rand_u8() & BYTE_MASK) * MOTH_POISON_DUST_SCALE);
            {
                s32 off = ((actor_rand_u8() & BIT_MASK_5) * 8) + MOTH_POISON_DUST_BASE_Y;
                sv2.vy = work->floor_y - off;
            }
            sv2.vz = ((actor_rand_u8() & BYTE_MASK) * MOTH_POISON_DUST_SCALE) - MOTH_POISON_DUST_OFS_Z;
            moth_spawn_rotated_fx(work, 5, &sv1, &sv2);
        }
        break;
    case MOTH_HOVER_LAND:
        if (work->pos_y.w < work->floor_y) {
            work->pos_y.w += MOTH_HOVER_VERT_STEP;
        }
        if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X) != 0) {
            work->extra.airborne_flag.s = 0;
            work->state.sb.ssub = 1;
            work->state.h.lo.s = 0;
            work->pos_y.w = work->floor_y;
        }
        break;
    }
}

void moth_crawl_pursue(MothCrawlPursueWork *work, s32 anim_bank, s32 anim_data) {


    MothCrawlPursueSub *sub;
    MothCrawlPursuePlayer *pl;
    s32 dist;
    s32 turn;

    sub = &work->sub;
    pl = (MothCrawlPursuePlayer *)g_player_actor;
    if (sub->target_partner != 0) {
        dist = work->dist_to_partner & MOTH_DIST_MASK;
    } else {
        dist = work->dist_to_player;
    }
    turn = actor_calc_turn_step_xz(work, work->prev_pos_x, work->prev_pos_z, sub->crawl_mode);
    switch (work->state.b.routine_2) {
        case MOTH_PURSUE_INIT:
            work->anim_state = MOTH_ANIM_TURN_CRAWL;
            work->state.b.routine_2 = 1;
            work->vel_x = MOTH_CRAWL_SPD_WINGED;
            work->crawl_timer = dist / MOTH_CRAWL_SPD_WINGED;
            work->wobble_idx = (actor_rand_u8() & BIT_MASK_4) + MOTH_PURSUE_WOBBLE_INIT_BASE;
            sub->crawl_mode = MOTH_PURSUE_TURN_STEP;
            work->vel_z = 0;
            work->vel_y = 0;
            work->rot_x = 0;
        case MOTH_PURSUE_CRAWL:
            blk_path_update_enemy_route(work, pl->pos, 0, 0);
            work->rot_y += turn;
            work->rot_x = k_moth_crawl_wobble_pitch_tbl[(work->crawl_timer >> 1) & 7];
            work->vel_x = MOTH_CRAWL_SPD_WINGED;
            if (!(*F5_PTR_GET(work->step_tbl_ptr, u32) & MOTH_ANIM_EVENT_STEP_BIT)) {
                work->vel_x = MOTH_CRAWL_SPD_SLOW;
            }
            actor_apply_local_vel_xz(work, 0);
            if (--work->wobble_idx == 0) {
                work->state.half = MOTH_SUB_STEP_2;
                work->wobble_idx = (actor_rand_u8() & BIT_MASK_5) + MOTH_PURSUE_WOBBLE_MIN;
                work->rot_x = 0;
                work->anim_state = MOTH_ANIM_IDLE;
            }
            if (--work->crawl_timer == 0) {
                work->routine_1 = 4;
                work->state.half = 0;
            }
            break;
        case MOTH_PURSUE_PAUSE:
            if (--work->wobble_idx == 0 || dist < MOTH_DIST_PURSUE_CLOSE) {
                work->state.half = MOTH_SUB_STEP_1;
                work->wobble_idx = (actor_rand_u8() & BIT_MASK_5) + MOTH_PURSUE_WOBBLE_MIN;
                work->anim_state = MOTH_ANIM_TURN_CRAWL;
            }
            break;
    }
    if (sub->attack_cooldown == 0 && !(((MothCrawlPursueGameState *)g_game_state)->moth_global_flg & MOTH_GLOBAL_GRAB_LOCK_FLG)) {
        if (moth_check_target_in_cone(work, 0, MOTH_GRAB_CONE_DIST, MOTH_GRAB_CONE_ANGLE) != 0) {
            work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
            pl->invuln_flags |= MOTH_INVULN_GRAB_FLG;
            work->routine_1 = 3;
            work->state.half = 0;
            ((MothCrawlPursueGameState *)g_game_state)->moth_global_flg |= MOTH_GLOBAL_GRAB_LOCK_FLG;
        }
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
}

void moth_wall_ambush_dispatch(MothWork *work) {
    F5_FPTR_GET((&k_moth_wall_ambush_state_tbl)[work->state.b.step], MothFn0)();
}

s32 moth_wall_ambush_setup(MothWork *work, s32 anim_bank, s32 anim_data) {

    work->state.h.lo.s = MOTH_SUB_STEP_1;
    work->rot_x.s = 0;
    work->be_flg |= 4;
    moth_set_hitbox_mode(work, 1);
    work->vel_x.s = MOTH_FLOOR_CLEARANCE_Y;
    work->vel_z.s = 0;
    actor_apply_local_vel_xz(work, 0);
    work->rot_z.s = -ANGLE_90;
    work->anim_state = MOTH_ANIM_PERCHED_IDLE;
    return skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

s32 moth_wall_ambush_wait(MothWork *work, s32 anim_bank, s32 anim_data) {

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        work->extra.flee_trigger = 0U;
    }
    if ((work->ai_timer != 0) || (work->extra.flee_trigger != 0)) {
        work->state.h.lo.s = MOTH_SUB_STEP_2;
    }
    return skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_arc_fly_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    F5_FPTR_GET(k_moth_arc_fly_state_tbl[work->state.b.step], k_moth_arc_fly_state_tbl_PcFn)(work, anim_bank, anim_data);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_2X);
    actor_trigger_anim_sfx(work);
}

void moth_arc_fly_glide(MothArcFlyWork *work) {

    MothArcFlyWork *target;
    s32 vy;

    if (work->target_partner != 0) {
        target = F5_PTR_GET(((MothArcFlyGameState *)g_game_state)->partner_actor, MothArcFlyWork);
    } else {
        target = (MothArcFlyWork *)g_player_actor;
    }
    if (work->swoop_hit_done == 0 && work->can_swoop_hit != 0) {
        work->rot_y += actor_calc_turn_step_xz(work, target->pos_x, target->pos_z, 4);
        work->swoop_hit_done = moth_apply_swoop_hit(work);
        if (work->swoop_hit_done != 0) {
            work->rot_y += (actor_rand_u8() & 1) ? ANGLE_11_25 : -ANGLE_11_25;
        }
    }
    work->vel_y += work->gravity_step;
    actor_apply_local_vel_yz(work, 0, 0);
    switch (work->routine_sub.b.b1) {
    case MOTH_ARC_APEX:
        if (work->vel_y >= 0) {
            work->routine_sub.b.b1 = 1;
            work->arc_timer = (work->pos_y - work->floor_y) >> 1;
        }
        break;
    case MOTH_ARC_MID_DROP:
        if (work->pos_y >= work->arc_timer) {
            work->routine_sub.b.b1 = 2;
            work->gravity_step = -work->gravity_step;
        }
        break;
    case MOTH_ARC_DECEL:
        if (work->pos_y + MOTH_ARC_FLOOR_CLEARANCE_Y >= work->floor_y) {
            work->routine_sub.s = MOTH_SUB_STEP_2;
            return;
        }
        if (work->vel_y <= work->gravity_step) {
            work->routine_sub.b.b1 = 3;
            {
                s32 v = work->gravity_step;
                if (v < 0) {
                    v = -v;
                }
                work->vel_y = v;
            }
            work->gravity_step = 0;
        }
        break;
    case MOTH_ARC_TOUCHDOWN:
        if (work->pos_y + MOTH_ARC_FLOOR_CLEARANCE_Y >= work->floor_y) {
            work->routine_sub.s = MOTH_SUB_STEP_2;
            return;
        }
        break;
    }
    vy = work->vel_y;
    if (vy < 0) {
        vy = -vy;
    }
    if (vy < work->gravity_step * 2 && work->routine_sub.b.b1 < 2) {
        if (work->can_perch != 0 && (work->coll_flags & 1)) {
            work->routine_1 = 7;
            work->routine_sub.s = 0;
        }
        if (work->can_grab != 0 && moth_check_target_in_cone(work, 0, MOTH_GRAB_CONE_DIST, MOTH_GRAB_CONE_ANGLE) != 0) {
            work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
            target->invuln_flags |= MOTH_INVULN_GRAB_FLG;
            work->routine_1 = 3;
            work->routine_sub.s = 0;
        }
    }
}

void moth_arc_fly_recover(MothWork *work) {

    s32 is_stuck;
    s32 dx;
    s32 dz;

    switch (work->state.b.sub_step) {
    case MOTH_ARC_REC_INIT:
        work->state.b.sub_step = 1;
        work->timer.u = MOTH_SHORT_WAIT_BASE;
        work->anim_state = MOTH_ANIM_ARC_RECOVER;
        is_stuck = 0;
        dx = work->pos_x.w - work->extra.origin_x.s;
        work->vel_z.s = 0;
        if (dx < 0) {
            dx = -dx;
        }
        if (dx < MOTH_COL_RAD) {
            dz = work->pos_z.w - work->extra.origin_z.s;
            if (dz < 0) {
                dz = -dz;
            }
            if (dz < MOTH_COL_RAD) {
                is_stuck = 1;
            }
        }
        if (is_stuck == 0) {
            work->extra.stuck_cnt.u = 0;
        } else {
            if (++work->extra.stuck_cnt.u >= 3) {
                work->state.w = MOTH_RTN_LAND_IDLE;
                return;
            }
        }
    case MOTH_ARC_REC_STEP:
        work->vel_x.s = MOTH_CRAWL_SPD_WINGED;
        if (!(*F5_PTR_GET(work->anim_event_flags, s32) & MOTH_ANIM_EVENT_STEP_BIT)) {
            work->vel_x.s = MOTH_CRAWL_SPD_SLOW;
        }
        actor_apply_local_vel_xz(work, 0);
        if (--work->timer.s == 0 || (work->bg_hit_flags & 1)) {
            work->state.b.sub_step = 2;
            work->anim_state = MOTH_ANIM_LAND_RESET;
            work->timer.u = (actor_rand_u8() & BIT_MASK_4) + MOTH_SHORT_WAIT_BASE;
        }
        actor_trigger_anim_sfx(work);
        break;
    case MOTH_ARC_REC_WAIT:
        if (--work->timer.s == 0) {
            work->state.w = RE2_RTN_MOVE_1;
            if (((MothArcRecoverGameState *)g_game_state)->player_hp < 0) {
                work->state.w = MOTH_RTN_RECOVER;
            }
        }
        break;
    }
    moth_check_wall_flee(work);
}

void moth_crawl_chase_long(MothWork *work, s32 anim_bank, s32 anim_data) {

    s32 target_dist;
    u16 rem_timer;
    MothAiExtra *extra;

    extra = &work->extra;
    if (work->extra.target_partner.u != 0) {
        target_dist = work->dist_to_partner & MOTH_DIST_MASK;
    } else {
        target_dist = work->dist_to_player.s;
    }
    if (work->state.b.step == 0) {
        work->state.b.step = 1U;
        work->vel_x.s = MOTH_CRAWL_SPD_WINGLESS;
        work->timer.u = MOTH_CHASE_TIMER_INIT_U;
        work->anim_state = MOTH_ANIM_CRAWL_APPROACH;
        extra->crawl_turn_step = MOTH_CRAWL_TURN_STEP;
        work->vel_z.s = 0;
        work->vel_y.s = 0;
        work->rot_x.s = 0;
        extra->stuck_cnt.s = 0;
    }
    moth_crawl_step((void *)work, anim_bank, anim_data);
    rem_timer = work->timer.u - 1;
    work->timer.u = rem_timer;
    if (((rem_timer << MOTH_TIMER_U16_SHIFT) == 0) || (target_dist < MOTH_DIST_CHASE_STOP)) {
        work->state.sb.ssub = 1;
        work->state.h.lo.u = 0;
    }
    moth_check_wall_flee(work);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
}

void moth_damage_dispatch(MothWork *work) {
    work->rot_x.s = 0;
    F5_FPTR_GET(k_moth_damage_weapon_tbl[work->state.b.sub - 1], MothFn0)();
}

void moth_damage_light(void *work_ptr, s32 anim_bank, s32 anim_data) {

    u8 val;
    MothAiExtra *p = &((MothWork *)work_ptr)->extra;

    val = k_moth_weapon_wing_fx_tbl[((MothWork *)work_ptr)->state.b.sub - 1];
    if (val != 0 && p->perched_flag.u == 0) {
        moth_spawn_wing_fx(work_ptr, k_moth_weapon_fx_id_tbl[((MothWork *)work_ptr)->state.b.sub - 1], val);
    } else {
        moth_spawn_part_fx(work_ptr, 0, k_moth_weapon_fx_id_tbl[((MothWork *)work_ptr)->state.b.sub - 1]);
    }
    if (p->sfx_suppress == 0) {
        sndmgr_queue_actor_sfx(3, work_ptr);
    }
    p->sfx_suppress = 0;
    moth_check_flee_threshold(work_ptr);
    ((MothWork *)work_ptr)->extra.prev_weapon_id = ((MothWork *)work_ptr)->state.b.sub;
    ((MothWork *)work_ptr)->state.w = (p->saved_r1 << MOTH_TIMER_U16_SHIFT) + (p->saved_r2 << 8) + p->saved_r3 + RE2_RTN_MOVE_0;
    ((MothWork *)work_ptr)->vel_x.u = p->saved_vel_x;
    ((MothWork *)work_ptr)->vel_y.u = p->saved_vel_y;
    ((MothWork *)work_ptr)->vel_z.u = p->saved_vel_z;
    F5_FPTR_GET(k_moth_ai_state_tbl[((MothWork *)work_ptr)->state.b.sub], k_moth_ai_state_tbl_PcFn)(work_ptr, anim_bank, anim_data);
    p->saved_r1 = ((MothWork *)work_ptr)->state.b.sub;
    p->saved_r2 = ((MothWork *)work_ptr)->state.b.step;
    p->saved_r3 = ((MothWork *)work_ptr)->state.b.sub_step;
    p->saved_vel_x = ((MothWork *)work_ptr)->vel_x.u;
    p->saved_vel_y = ((MothWork *)work_ptr)->vel_y.u;
    p->saved_vel_z = ((MothWork *)work_ptr)->vel_z.u;
}

void moth_check_flee_threshold(void *work_ptr) {

    MothWork *work = work_ptr;
    u32 max_hp;
    MothAiExtra *p;

    p = &work->extra;
    if (p->perched_flag.u != 0) {
        p->flee_trigger = 1U;
    }
    max_hp = MOTH_HP_NORMAL;
    if (((MothFleeGameState *)g_game_state)->system_flg & MOTH_GAME_EASY_FLG) {
        max_hp = MOTH_HP_EASY;
    }
    if ((p->flee_stage != 0) && (p->flee_trigger == 0) && (p->wing_state & 1) && ((u32)work->hp < ((p->flee_stage * max_hp) / 3U))) {
        p->flee_trigger = 1U;
        p->flee_stage--;
    }
}

void moth_damage_knockdown_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    MothAiExtra *extra;

    extra = &work->extra;
    ((MothFn0)F5_FPTR_GET((&k_moth_knockdown_state_tbl)[work->state.b.step], MothStateFn))();
    if (work->state.b.step != 0) {
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    }
    extra->saved_vel_x = work->vel_x.u;
    extra->saved_vel_y = work->vel_y.u;
    extra->saved_vel_z = work->vel_z.u;
}

void moth_damage_knockdown_start(MothWork *work, s32 anim_bank, s32 anim_data) {

    MothAiExtra *extra;

    extra = &work->extra;
    sndmgr_queue_actor_sfx(3, work);
    extra->stuck_cnt.s = 0;
    if (work->extra.airborne_flag.u == 0) {
        work->extra.wing_mode.s = 0;
        work->extra.wing_step.s = 0;
        work->anim_state = MOTH_ANIM_KNOCKDOWN;
        work->extra.wing_state |= MOTH_WING_STATE_FLAP_FLG;
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
        work->state.w = RE2_RTN_MOVE_0;
        extra->quick_idle_flag.s = 1;
        extra->attack_cooldown.s = 0;
        extra->saved_r1 = work->state.b.sub;
        extra->saved_r2 = work->state.b.step;
        extra->saved_r3 = work->state.b.sub_step;
        return;
    }
    if (work->extra.perched_flag.u != 0) {
        moth_damage_light(work, anim_bank, anim_data);
        return;
    }
    work->state.b.step = 1U;
    if (work->extra.sfx_suppress == 0) {
        sndmgr_queue_actor_sfx(3, work);
    }
    work->extra.sfx_suppress = 0U;
    moth_spawn_part_fx(work, 0, k_moth_weapon_fx_id_tbl[work->state.b.sub - 1]);
    moth_damage_fall_setup((MothFallSetupWork *)work, anim_bank, anim_data);
}

void moth_damage_fall_setup(MothFallSetupWork *work, s32 anim_bank, s32 anim_data) {


    MothFallSetupWork *target;
    MothFallSetupSub *s;

    if (work->sub.target_partner != 0) {
        target = F5_PTR_GET(((MothFallSetupGameState *)g_game_state)->partner_actor, MothFallSetupWork);
    } else {
        target = (MothFallSetupWork *)g_player_actor;
    }
    s = &work->sub;
    work->vel_x = 0;
    work->vel_y = s->saved_vel_x;
    work->vel_z = s->saved_vel_y;
    if (work->vel_y < 0) {
        work->vel_y = MOTH_FALL_MIN_VEL_Y;
    }
    work->fall_timer = MOTH_FALL_RECOVERY_TIMER;
    actor_turn_toward_xz(work, target->pos_x, target->pos_z, -MOTH_FALL_TURN_SPD);
    s->can_swoop_hit = 0;
    s->can_grab = 0;
    s->can_perch = 0;
    moth_check_flee_threshold(work);
    work->prev_weapon_id = work->routine_1;
    if (work->anim_state.b[0] != 4) {
        work->anim_state.w = MOTH_ANIM_AIR_HOVER;
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    work->same_wpn_flag = 0;
}

void moth_damage_bullet_blood(void *work_ptr, s32 anim_bank, s32 anim_data) {

    moth_spawn_part_fx(work_ptr, (actor_rand_u8() + 1) & 1, 0);
    moth_damage_light(work_ptr, anim_bank, anim_data);
}

void moth_damage_heavy_hit(MothWork *work, s32 anim_bank, s32 anim_data) {

    if (work->state.b.step == 0) {
        moth_spawn_part_fx(work, 0, 7);
        moth_damage_knockdown_start(work, anim_bank, anim_data);
        return;
    }
    F5_FPTR_GET((&k_moth_knockdown_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_damage_flame_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    F5_FPTR_GET(k_moth_flame_dmg_state_tbl[work->state.b.step], k_moth_flame_dmg_state_tbl_PcFn)(work, anim_bank, anim_data);
    if (work->state.b.step != 3) {
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    }
    work->extra.saved_vel_x = work->vel_x.u;
    work->extra.saved_vel_y = work->vel_y.u;
    work->extra.saved_vel_z = work->vel_z.u;
}

void moth_damage_flame_scorch(MothFlameScorchWork *work, s32 anim_bank, s32 anim_data) {

    u32 part_idx;
    s32 off;

    sndmgr_queue_actor_sfx(3, work);
    work->prev_weapon_id = work->routine_1;
    if (!(work->wing_state & 1)) {
        work->routine_1 = 7U;
        moth_spawn_part_fx(work, 0, 3);
        return;
    }
    work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
    work->scorch_hp -= MOTH_SCORCH_HP_HIT;
    if (work->scorch_hp < 0) {
        work->scorch_hp = 0;
    }
    if (work->scorch_hp == 0) {
        for (part_idx = 3; part_idx < 7U; part_idx++) {
            u8 *p = F5_PTR_GET(work->parts, u8) + MOTH_PART_TINT_OFS;
            (*(s32 *)(p + (part_idx * MOTH_PART_STRIDE))) = k_moth_scorch_tint_tbl[(s8)(work->scorch_hp / MOTH_SCORCH_STAGE_DIV)];
        }
    }
    if (work->airborne_flag == 0) {
        work->routine_sub = MOTH_SUB_STEP_2;
        return;
    }
    if (work->perched_flag != 0) {
        work->routine_sub = MOTH_SUB_STEP_3;
        return;
    }
    work->routine_sub = MOTH_SUB_STEP_1;
    moth_damage_fall_setup((MothFallSetupWork *)work, anim_bank, anim_data);
}

void moth_damage_burning_fall(void *work_ptr) {

    moth_swoop_glide((void *)work_ptr);
    moth_spawn_wing_fx(work_ptr, 3, actor_rand_u8() & 7);
}

void moth_damage_burn_wings_off(MothBurnWingsWork *work) {
    MothBurnWingsSub *t0 = &work->ai_sub;
    u32 i;
    MothBurnPart *p;

    switch (work->routine_word.b.sub_step) {
    case MOTH_BURN_WINGS_INIT:
        work->routine_word.b.sub_step = 1;
        work->anim_state = 0;
        work->pos_y = work->floor_y;
        t0->burn_active = 1;
        t0->burn_sub = 0;
        t0->wing_state |= MOTH_WING_STATE_FLAP_FLG;
        if (t0->scorch_hp == 0) {
            for (i = 3; i < 7; i++) {
                p = &F5_PTR_GET(work->parts, MothBurnPart)[i];
                p->scale_z = MOTH_BURN_SCALE_INIT;
                p->scale_y = MOTH_BURN_SCALE_INIT;
                p->scale_x = MOTH_BURN_SCALE_INIT;
                p->flags |= MOTH_PART_SCALE_ENABLE_FLG;
            }
            t0->burn_timer = MOTH_BURN_TIMER_INIT;
        }
    case MOTH_BURN_WINGS_SHRINK:
        for (i = 3; i < 7; i++) {
            p = &F5_PTR_GET(work->parts, MothBurnPart)[i];
            p->scale_x -= MOTH_BURN_SCALE_STEP;
            p->scale_y -= MOTH_BURN_SCALE_STEP;
            p->scale_z -= MOTH_BURN_SCALE_STEP;
        }
        if (p->scale_x <= MOTH_BURN_SCALE_MIN) {
            work->routine_word.b.sub_step = 2;
        }
        break;
    case MOTH_BURN_WINGS_SWAP:
        if (work->ai_sub.scorch_hp == 0) {
            MothBurnPart *src = &F5_PTR_GET(work->parts, MothBurnPart)[13];
            MothBurnPart *dst = &F5_PTR_GET(work->parts, MothBurnPart)[3];
            for (i = 0; i < 4; i++, src++, dst++) {
                dst->flags &= ~MOTH_PART_SCALE_ENABLE_FLG;
                dst->mesh.mesh_ptr_a = src->mesh.mesh_ptr_a;
                dst->mesh.mesh_ptr_c = src->mesh.mesh_ptr_c;
                dst->mesh.mesh_ptr_b = src->mesh.mesh_ptr_b;
                dst->mesh.mesh_ptr_d = src->mesh.mesh_ptr_d;
                dst->mesh.tint_color = src->mesh.tint_color;
            }
            work->ai_sub.wing_state = 0;
        } else {
            work->ai_sub.burn_timer = MOTH_BURN_TIMER_SHORT;
        }
        work->routine_word.w = RE2_RTN_MOVE_1;
        work->ai_sub.wing_state &= BIT_MASK_7;
        work->invuln_flags &= MOTH_INVULN_CLEAR_MASK;
        t0->saved_r1 = work->routine_word.b.sub;
        t0->saved_r2 = work->routine_word.b.step;
        t0->saved_r3 = work->routine_word.b.sub_step;
        break;
    }
}

void moth_damage_burning_wall_drop(void *work_ptr, s32 anim_bank, s32 anim_data) {


    moth_wall_perch_drop((MothActorWork *)work_ptr, anim_bank, anim_data);
    moth_spawn_wing_fx(work_ptr, 3, actor_rand_u8() & 7);
}

void moth_damage_acid_hit(MothWork *work, s32 anim_bank, s32 anim_data) {


    if (work->state.b.step == 0) {
        moth_spawn_wing_fx(work, 8, actor_rand_u8() & 3);
        moth_spawn_wing_fx(work, 8, (actor_rand_u8() & 3) | 4);
        moth_damage_knockdown_start(work, anim_bank, anim_data);
        return;
    }
    F5_FPTR_GET((&k_moth_knockdown_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_damage_spark_hit(MothWork *work, s32 anim_bank, s32 anim_data) {

    if (work->state.b.step == 0) {
        moth_damage_knockdown_start(work, anim_bank, anim_data);
        work->extra.spark_timer = MOTH_SPARK_TIMER_HIT;
        return;
    }
    F5_FPTR_GET((&k_moth_knockdown_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_damage_flamethrower_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    F5_FPTR_GET((&k_moth_flamethrower_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
    if (work->state.b.step != 3) {
        skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    }
    work->extra.saved_vel_x = work->vel_x.u;
    work->extra.saved_vel_y = work->vel_y.u;
    work->extra.saved_vel_z = work->vel_z.u;
}

void moth_damage_flamethrower_burn(MothFlamethrowerWork *work, s32 anim_bank, s32 anim_data) {


    u32 i;
    MothFlamethrowerPart *p;

    if (work->routine_1 == work->prev_weapon_id) {
        work->same_wpn_flag = 1;
    }
    work->scorch_hp -= 6;
    if (work->scorch_hp < 0) {
        work->scorch_hp = 0;
    }
    if (!(work->wing_state & 1) || work->scorch_hp != 0) {
        if (work->burn_sfx_timer == 0) {
            moth_spawn_wing_fx(work, 3, actor_rand_u8() & 7);
            work->burn_sfx_timer = MOTH_BURN_SFX_COOLDOWN;
        }
        moth_damage_light(work, anim_bank, anim_data);
        return;
    }
    work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
    work->prev_weapon_id = work->routine_1;
    if (work->scorch_hp == 0) {
        for (i = 3; i < 7; i++) {
            p = (MothFlamethrowerPart *)((u8 *)F5_PTR_GET(work->parts, MothFlamethrowerPart) + (u32)(i * sizeof(MothFlamethrowerPart)));
            p->tint_color = k_moth_scorch_tint_tbl[(s8)(work->scorch_hp / MOTH_SCORCH_STAGE_DIV)];
        }
    }
    if (work->same_wpn_flag == 0) {
        sndmgr_queue_actor_sfx(3, work);
    }
    work->same_wpn_flag = 0;
    if (work->airborne_flag == 0) {
        work->routine_sub = MOTH_SUB_STEP_2;
        return;
    }
    if (work->perched_flag != 0) {
        work->routine_sub = MOTH_SUB_STEP_3;
        return;
    }
    work->routine_sub = MOTH_SUB_STEP_1;
    moth_damage_fall_setup((MothFallSetupWork *)work, anim_bank, anim_data);
}

void moth_death_dispatch(MothWork *work) {
    work->rot_x.s = 0;
    F5_FPTR_GET(k_moth_death_weapon_tbl[work->state.b.sub - 1], MothFn0)();
    actor_set_defeated_flag(work);
}

void moth_death_standard_dispatch(MothWork *work) {

    ((MothFn0)F5_FPTR_GET((&k_moth_death_std_state_tbl)[work->state.b.step], MothDeathFn))();
}

void moth_death_start(void *work_ptr, s32 anim_bank, s32 anim_data) {

    MothWork *work = work_ptr;
    moth_spawn_part_fx(work, 0, (s32) k_moth_weapon_fx_id_tbl[work->state.b.sub - 1]);
    sndmgr_queue_actor_sfx(6, work);
    if (work->extra.airborne_flag.u == 0) {
        work->state.h.lo.s = MOTH_SUB_STEP_2;
        moth_death_ground_collapse(work, anim_bank, anim_data);
        return;
    }
    if (work->extra.perched_flag.u != 0) {
        work->rot_z.s = 0;
        moth_set_hitbox_mode(work, 0);
    }
    work->state.h.lo.s = MOTH_SUB_STEP_1;
    moth_damage_fall_setup((MothFallSetupWork *)work, anim_bank, anim_data);
}

void moth_death_air_fall(void *work_ptr, s32 anim_bank, s32 anim_data) {

    moth_swoop_glide((void *)work_ptr);
    skelanim_step_euler_keyframe(work_ptr, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_death_ground_collapse(void *work_ptr, s32 anim_bank, s32 anim_data) {

    MothWork *work = work_ptr;
    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        work->anim_state = MOTH_ANIM_DEATH_COLLAPSE;
        work->pos_y.w = (s32) work->floor_y;
    }
    if (skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X) != 0) {
        work->state.w = MOTH_RTN_CORPSE;
    }
}

void moth_death_explosive(MothExplosiveWork *work, s32 anim_bank, s32 anim_data) {

    u32 i;
    u32 id = work->routine_1;
    MothExplosivePart *base;
    MothExplosivePart *p;

    if (work->routine_2 == 0) {
        if (id == 9) {
            moth_spawn_part_fx(work, 0, 4);
        }
        moth_spawn_part_fx(work, 2, 1);
        if (work->hit_count < 3 || id != 9) {
            if (id == WPN_GRENADE_EXPL || id == WPN_ROCKET_LAUNCHER || id == WPN_BERETTA) {
                for (i = 0; i < MOTH_PART_COUNT_BODY; i++) {
                    p = &F5_PTR_GET(work->parts, MothExplosivePart)[i];
                    p->tint_color = MOTH_TINT_EXPLOSIVE;
                }
                moth_spawn_part_fx(work, 0, MOTH_FX_EXPLOSIVE_FLASH_ID);
            }
            base = F5_PTR_GET(work->parts, MothExplosivePart);
            p = &base[2];
            if (((MothExplosiveGameState *)g_game_state)->gore_flags & 8) {
                u16 rot_y;
                base[2].flags |= MOTH_PART_GIB_LAUNCH_FLG;
                rot_y = work->rot_y;
                p->launch_vel_x = -MOTH_GIB_VEL_X;
                p->launch_vel_y = -MOTH_GIB_VEL_Y;
                p->launch_spin_x = 2;
                p->launch_grav = -5;
                p->launch_spin_y = 0;
                p->tint_color = MOTH_TINT_GIB;
                p->scale_x = MOTH_GIB_SCALE;
                p->scale_y = MOTH_GIB_SCALE;
                p->scale_z = MOTH_GIB_SCALE;
                p->launch_yaw = rot_y;
            }
            for (i = MOTH_WING_PART_EXPL_START; i < MOTH_WING_PART_EXPL_END; i++) {
                moth_spawn_wing_fx(work, 1, i);
                moth_spawn_wing_fx(work, MOTH_FX_WING_SHRED_ID, i);
            }
        }
        moth_death_start(work, anim_bank, anim_data);
        return;
    }
    F5_FPTR_GET((&k_moth_death_std_state_tbl)[work->routine_2], MothDeathFn)(work, anim_bank, anim_data);
}

void moth_death_flame_dispatch(MothWork *work) {
    F5_FPTR_GET((&k_moth_death_flame_state_tbl)[work->state.b.step], MothFn0)();
}

void moth_death_flame_char(MothWork *work, s32 anim_bank, s32 anim_data) {

    MothPartWork *p;
    u32 idx;

    if (work->extra.wing_state & 1) {
        idx = 0;
        do {
            idx += 1;
            moth_spawn_wing_fx(work, 4, actor_rand_u8() & 7);
            moth_spawn_wing_fx(work, 3, actor_rand_u8() & 7);
        } while (idx < 4U);
    }
    idx = 0;
    do {
        moth_spawn_wing_fx(work, 4, idx + MOTH_WING_PART_FLAME_BASE);
        idx += 1;
    } while (idx < 4U);
    for (idx = 0; idx < MOTH_PART_COUNT_BODY; idx++) {
        p = &F5_PTR_GET(work->parts, MothPartWork)[idx];
        p->tint_color = MOTH_TINT_FLAME_CHAR;
    }
    moth_death_start(work, anim_bank, anim_data);
}

void moth_death_acid_melt(MothWork *work, s32 anim_bank, s32 anim_data) {

    u32 i;
    MothPartWork *p;

    if (work->state.b.step == 0) {
        moth_spawn_wing_fx(work, 8, actor_rand_u8() & 3);
        moth_spawn_wing_fx(work, 8, (actor_rand_u8() & 3) | 4);
        moth_spawn_wing_fx(work, 9, actor_rand_u8() & 3);
        moth_spawn_wing_fx(work, 9, (actor_rand_u8() & 3) | 4);
        for (i = 0; i < MOTH_PART_COUNT_BODY; i++) {
            p = &F5_PTR_GET(work->parts, MothPartWork)[i];
            p->tint_color = MOTH_TINT_ACID_MELT;
            p->scale_x = FX_ONE;
            p->scale_y.s = FX_ONE;
            p->scale_z.s = FX_ONE;
            p->flags |= MOTH_PART_SCALE_ENABLE_FLG;
        }
        p = &F5_PTR_GET(work->parts, MothPartWork)[1];
        p->flags |= MOTH_PART_MELT_ENABLE_FLG;
        p->melt_ofs_x = 0;
        p->melt_ofs_y = 0;
        p->melt_rate_z = MOTH_MELT_RATE;
        p->melt_rate_x = MOTH_MELT_RATE;
        p->melt_rate_y = MOTH_MELT_RATE;
        moth_death_start(work, anim_bank, anim_data);
    } else {
        F5_FPTR_GET((&k_moth_death_std_state_tbl)[work->state.b.step], MothDeathFn)(work, anim_bank, anim_data);
    }
    if (work->extra.wing_state != 0) {
        for (i = 3; i < 7; i++) {
            p = &F5_PTR_GET(work->parts, MothPartWork)[i];
            if (p->scale_x >= MOTH_MELT_SCALE_MIN_EX) {
                p->scale_x -= MOTH_MELT_SCALE_STEP;
                p->scale_y.u -= MOTH_MELT_SCALE_STEP;
                p->scale_z.u -= MOTH_MELT_SCALE_STEP;
            }
        }
    }
}

void moth_death_spark_char(MothWork *work, s32 anim_bank, s32 anim_data) {

    u32 part_idx;
    MothPartWork *p;

    if (work->state.b.step == 0) {
        moth_spawn_part_fx(work, 2, MOTH_FX_SPARK_DEATH_ID);
        work->extra.spark_timer = MOTH_SPARK_TIMER_DEATH;
        for (part_idx = 0; part_idx < MOTH_PART_COUNT_BODY; part_idx++) {
            p = &F5_PTR_GET(work->parts, MothPartWork)[part_idx];
            p->tint_color = MOTH_TINT_SPARK_CHAR;
        }
        moth_death_start(work, anim_bank, anim_data);
        return;
    }
    F5_FPTR_GET((&k_moth_death_std_state_tbl)[work->state.b.step], MothDeathFn)(work, anim_bank, anim_data);
}

void moth_attack_noop(void) {

}

void moth_corpse_idle(MothCorpseWork *work) {

    if (work->routine_1 == 0) {
        work->routine_1 = 1U;
        work->be_flg |= MOTH_BE_FLG_CORPSE;
        ((MothCorpseGameState *)g_game_state)->moth_global_flg &= MOTH_GLOBAL_GRAB_LOCK_CLR;
    }
    moth_corpse_blood_pool(work);
}

void moth_corpse_blood_pool(void *work_ptr) {
    MothShadowSlot *slot = F5_PTR_GET(((MothWork *)work_ptr)->shadow_slot, MothShadowSlot);
    switch (((MothWork *)work_ptr)->extra.blood_pool_step) {
    case MOTH_BLOOD_INIT:
        ((MothWork *)work_ptr)->extra.blood_pool_step = 1;
        shadow_set_slot_color(slot, MOTH_BLOOD_POOL_RGBA);
        ((MothWork *)work_ptr)->phase_b.u = MOTH_BLOOD_POOL_FRAMES;
    case MOTH_BLOOD_EXPAND:
        slot->radius_x += MOTH_BLOOD_POOL_STEP_X;
        slot->radius_z += MOTH_BLOOD_POOL_STEP_Z;
        ((MothWork *)work_ptr)->phase_b.s -= 1;
        if (((MothWork *)work_ptr)->phase_b.s == 0) {
            ((MothWork *)work_ptr)->extra.blood_pool_step = 2;
        }
        break;
    case MOTH_BLOOD_DONE:
        break;
    }
}

void moth_player_grabbed_cb(MothPlayerGrabWork *player, s32 anim_bank, s32 anim_data) {


    switch (player->routine.b.b1) {
    case MOTH_PLGRAB_START:
        player->routine.b.b1 = 1;
        player->anim_state = MOTH_ANIM_PL_GRAB_START;
        player->move_flags |= 1;
        pad_rumble_add_small(MOTH_RUMBLE_GRAB_SMALL_DUR, 0);
        pad_rumble_add_large(MOTH_RUMBLE_GRAB_LARGE_DUR, MOTH_RUMBLE_GRAB_START, 0);
    case MOTH_PLGRAB_LOCKIN:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X) != 0) {
            player->routine.b.b1 = 2;
            player->anim_state = MOTH_ANIM_CRAWL_APPROACH;
        }
        break;
    case MOTH_PLGRAB_DRAIN:
        skelanim_step_euler_keyframe(player, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
        if ((actor_rand_u8() & 7) == 0) {
            moth_spawn_part_fx(player, k_moth_pl_grab_fx_part_tbl[actor_rand_u8() & 3], 2);
            pad_rumble_add_small((actor_rand_u8() & 3) + 3, actor_rand_u8() & 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 2, MOTH_RUMBLE_GRAB_DRAIN, actor_rand_u8() & 3);
            pad_rumble_add_small((actor_rand_u8() & 3) + 3, (actor_rand_u8() & 3) + 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 2, MOTH_RUMBLE_GRAB_DRAIN, (actor_rand_u8() & 3) + 3);
        }
        break;
    case MOTH_PLGRAB_RELEASE_START:
        player->routine.b.b1 = 4;
        player->anim_state = MOTH_ANIM_TURN_CRAWL;
        pad_rumble_add_large(3, MOTH_RUMBLE_GRAB_RELEASE, 0);
        pad_rumble_add_large(MOTH_RUMBLE_RELEASE_DUR, MOTH_RUMBLE_GRAB_RELEASE, 0);
    case MOTH_PLGRAB_RELEASE_END:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_bank), F5_PTR(void, anim_data), MOTH_ANIM_SPD_1X) != 0) {
            player->routine.w = RE2_RTN_MOVE_0;
            player->move_flags &= MOTH_MOVE_FLG_GRAB_CLR;
            player->invuln_flags &= MOTH_INVULN_CLEAR_MASK;
            player->be_flg &= ~MOTH_BE_FLG_CORPSE;
        }
        break;
    }
    if (player->routine.b.b2 != 0) {
        player->routine.b.b2 = 0;
        sndmgr_queue_sfx_3d(MOTH_SFX_PLAYER_GRAB_BITE, &player->pos_x);
    }
}

void moth_set_wing_rot(MothWork *work, s32 wing_mask, s16 rot_x, s16 rot_y) {
    MothPartWork *part;

    part = &F5_PTR_GET(work->parts, MothPartWork)[wing_mask & BIT_MASK_6];
    if (!(wing_mask & MOTH_WING_MASK_NO_X_FLG)) {
        part->rot_vec.rx = (s16) -rot_x;
        part->rot_vec.ry = (s16) -rot_y;
        gte_rot_matrix_yxz(&part->rot_vec, part->local_mtx);
    }
    if (!(wing_mask & MOTH_WING_MASK_NO_Y_FLG)) {
        part += 2;
        part->rot_vec.rx = rot_x;
        part->rot_vec.ry = rot_y;
        gte_rot_matrix_yxz(&part->rot_vec, part->local_mtx);
    }
}

void moth_update_wings(void *work_ptr) {

    MothWork *work = work_ptr;
    MothAiExtra *extra;

    extra = &work->extra;
    if (extra->wing_fx_timer != 0) {
        extra->wing_fx_timer--;
        if ((extra->wing_state & 1) && (extra->wing_fx_timer & 1)) {
            moth_spawn_wing_fx(work, 3, actor_rand_u8() & 7);
        }
    }
    if (extra->wing_state & MOTH_WING_STATE_FLAP_FLG) {
        F5_FPTR_GET((&k_moth_wing_state_tbl)[extra->wing_mode.u], MothWingStateFn)(work, extra);
    }
}

void moth_wing_flap_burst(MothWork *work, MothAiExtra *extra) {
    u8 rem_flaps;

    if (extra->wing_step.u == 0) {
        extra->flap_counter.u = MOTH_WING_BURST_FLAP_CNT_U;
    }
    moth_wing_flap_step(work, extra);
    rem_flaps = extra->flap_counter.u - 1;
    extra->flap_counter.u = rem_flaps;
    if ((rem_flaps << MOTH_FLAP_U8_SHIFT) == 0) {
        extra->wing_state &= BIT_MASK_7;
    }
    moth_set_wing_rot(work, 3, extra->wing_angle_a.s, 0);
    moth_set_wing_rot(work, 4, extra->wing_angle_b.s, 0);
}

void moth_wing_flap_loop(MothWork *work, MothAiExtra *extra) {
    moth_wing_flap_step(work, extra);
    moth_set_wing_rot(work, 3, extra->wing_angle_a.s, 0);
    moth_set_wing_rot(work, 4, extra->wing_angle_b.s, 0);
}

void moth_wing_flap_single(MothWork *work, MothAiExtra *extra) {
    if (extra->wing_step.u == 0) {
        extra->flap_counter.s = 0;
    }
    moth_wing_flap_step(work, extra);
    if (extra->flap_counter.s == 0) {
        if (extra->wing_step.u == 2) {
            extra->flap_counter.s = 1;
        }
    } else if (extra->wing_step.u == 1) {
        extra->wing_state &= BIT_MASK_7;
    }
    moth_set_wing_rot(work, MOTH_WING_MASK_PART_L, extra->wing_angle_a.s, 0);
    moth_set_wing_rot(work, MOTH_WING_MASK_PART_R, extra->wing_angle_b.s, 0);
}

void moth_wing_flap_step(void *work_ptr, MothAiExtra *extra) {
    u8 step;

    step = extra->wing_step.u;
    switch (step) {
    case MOTH_FLAP_INIT:
        extra->wing_step.u = 1U;
        extra->wing_angle_a.s = -MOTH_WING_ANGLE_MIN;
        extra->wing_angle_b.s = -MOTH_WING_ANGLE_MIN;

    case MOTH_FLAP_UPSTROKE:
        extra->wing_angle_a.s += MOTH_WING_ANGLE_STEP;
        if (extra->wing_angle_a.s >= MOTH_WING_ANGLE_MAX) {
            extra->wing_step.u = 2U;
            extra->wing_angle_a.s = MOTH_WING_ANGLE_MAX;
        }
        break;
    case MOTH_FLAP_DOWNSTROKE:
        extra->wing_angle_a.s -= MOTH_WING_ANGLE_STEP;
        if (extra->wing_angle_a.s < -MOTH_WING_ANGLE_LOW_THRESH) {
            extra->wing_step.u = 1U;
            extra->wing_angle_a.s = -MOTH_WING_ANGLE_MIN;
        }
        break;
    }
    extra->wing_angle_b.u = extra->wing_angle_a.u;
}

s32 *moth_select_target(void *work_ptr) {

    MothWork *work = work_ptr;
    s32 *target_actor;
    s32 partner_dist;

    target_actor = (s32 *)g_player_actor;
    work->extra.target_partner.s = 0;
    if (((MothSelectTargetGameState *)g_game_state)->status_flg & MOTH_GAME_PARTNER_ACTIVE_FLG) {
        partner_dist = work->dist_to_partner;
        if (((partner_dist & MOTH_DIST_FLAG_MASK) == MOTH_DIST_PARTNER_VALID) && ((u32) (partner_dist & MOTH_DIST_MASK) < work->dist_to_player.u)) {
            target_actor = F5_PTR_GET(((MothSelectTargetGameState *)g_game_state)->partner_actor, s32);
            work->extra.target_partner.s = 1;
        }
    }
    return target_actor;
}

s32 moth_check_target_in_cone(void *work_ptr, s32 use_partner, s32 max_dist, s16 cone_angle) {


    MothTargetWork *target;
    s32 dist;
    s32 res;

    if (use_partner != 0) {
        target = (MothTargetWork *)F5_PTR_GET(((MothConeCheckGameState *)g_game_state)->partner_actor, u8);
        dist = ((MothWork *)work_ptr)->dist_to_partner & MOTH_DIST_MASK;
    } else {
        target = (MothTargetWork *)g_player_actor;
        dist = ((MothWork *)work_ptr)->dist_to_player.s;
    }
    res = actor_calc_turn_step_xz(work_ptr, target->pos_x, target->pos_z, cone_angle);
    if ((dist < max_dist) && (res == 0)) {
        if (target->life >= 0) {
            if (!(target->damage_cnt & MOTH_INVULN_GRAB_FLG)) {
                return 1;
            }
        }
    }
    return 0;
}

s32 moth_apply_swoop_hit(void *work_ptr) {


    if (moth_check_target_in_cone(work_ptr, 0, MOTH_GRAB_CONE_DIST, MOTH_GRAB_CONE_ANGLE) != 0) {
        sndmgr_queue_actor_sfx(4, work_ptr);
        if (pl_apply_damage(MOTH_SWOOP_DAMAGE, 0) != 2) {
            moth_set_target_damage(0, actor_same_facing_hemi(work_ptr, (void *)g_player_actor) & BYTE_MASK);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, MOTH_RUMBLE_SWOOP_HIT, 0);
            return 1;
        }
        moth_set_target_dead(0);
        ((MothSwoopHitGameState *)g_game_state)->player_be_flg |= 2;
        return 2;
    }
    if ((((MothSwoopHitGameState *)g_game_state)->status_flg & MOTH_GAME_PARTNER_ACTIVE_FLG) && (moth_check_target_in_cone(work_ptr, 1, MOTH_GRAB_CONE_DIST, MOTH_GRAB_CONE_ANGLE) != 0)) {
        sndmgr_queue_actor_sfx(4, work_ptr);
        if (partner_ai_apply_damage(F5_PTR(void, MOTH_SWOOP_DAMAGE), 0, 0) != 2) {
            moth_set_target_damage(1, actor_same_facing_hemi(work_ptr, F5_PTR(void, ((MothSwoopHitGameState *)g_game_state)->partner_actor)) & BYTE_MASK);
            return 1;
        }
        moth_set_target_dead(1);
        return 2;
    }
    return 0;
}

void moth_set_target_damage(s32 use_partner, s32 hit_hemi) {

    MothWork *target;

    if (use_partner != 0) {
        target = (MothWork *)F5_PTR_GET(((MothTargetDmgGameState *)g_game_state)->partner_actor, s32);
    } else {
        target = (MothWork *)g_player_actor;
    }
    target->state.sb.smain = 2;
    target->state.sb.ssub = hit_hemi + 2;
    target->state.sb.sstep = 0;
    target->state.sb.ssub_step = 0;
    target->invuln_flags |= MOTH_INVULN_GRAB_FLG;
}

void moth_set_target_dead(s32 use_partner) {

    u8 *target_actor;
    if (use_partner != 0) {
        target_actor = F5_PTR_GET(((MothTargetDeadGameState *)g_game_state)->partner_actor, u8);
    } else {
        target_actor = g_player_actor;
    }
    target_actor[4] = 3;
    target_actor[5] = 0;
    target_actor[6] = 0;
    target_actor[7] = 0;
}

void moth_spawn_part_fx(void *work_ptr, s32 part_idx, u8 fx_idx) {

    SVECTOR fx_pos;
    s32 a1;
    MothWork *v0;
    MothPartWork *part;
    MothPartFxEntry *s0;
    u8 flag;
    u32 id;

    MothWork *p;
    s0 = &((MothPartFxEntry *)k_moth_esp_def_tbl)[fx_idx];
    p = F5_PTR(MothWork, F5_PTR_ADDR(work_ptr) | ((F5_PTR_ADDR(work_ptr) << 1) & 1U));
    if (p->extra.target_partner.u != 0) {
        v0 = (MothWork *)F5_PTR_GET(((MothPartnerGameState *)g_game_state)->partner_actor, void);
    } else {
        v0 = (MothWork *)g_player_actor;
    }
    a1 = (s16)actor_atan2_xz(
        ((MothWork *)work_ptr)->pos_x.h.lo,
        ((MothWork *)work_ptr)->pos_z.h.lo,
        v0->pos_x.h.lo,
        v0->pos_z.h.lo);
    part = &F5_PTR_GET(p->parts, MothPartWork)[part_idx & BYTE_MASK];
    flag = s0->world_space_flg;
    id = flag & BIT_MASK_7;
    if (!(flag & MOTH_FX_WORLD_SPACE_FLG)) {
        fx_pos.vx = part->world_x_lo;
        fx_pos.vy = part->world_y_lo;
        fx_pos.vz = part->world_z_lo;
        esp_spawn_basic((id << MOTH_ESP_ID_SHIFT) | ((s0->esp_seq_base + s0->esp_seq_ofs) << MOTH_ESP_SEQ_SHIFT) | s0->esp_param, a1, &k_gte_identity_mtx, &fx_pos);
    } else {
        fx_pos.vz = 0;
        fx_pos.vy = 0;
        fx_pos.vx = 0;
        esp_spawn_basic((id << MOTH_ESP_ID_SHIFT) | ((s0->esp_seq_base + s0->esp_seq_ofs) << MOTH_ESP_SEQ_SHIFT) | s0->esp_param, a1, part->world_mtx, &fx_pos);
    }
}

void moth_spawn_wing_fx(void *work_ptr, s32 fx_id, s32 ofs_idx) {

    MothWork *work = work_ptr;
    SVECTOR sv1;
    SVECTOR sv2;
    s16 *q;
    s32 idx;
    MothWingFxEntry *t1;
    s32 id;
    MothPartWork *p;

    q = &k_moth_wing_fx_ofs_tbl[ofs_idx * 4];
    idx = *q++;
    id = fx_id & BIT_MASK_7;
    t1 = &((MothWingFxEntry *)k_moth_esp_def_tbl)[id];
    p = &F5_PTR_GET(work->parts, MothPartWork)[idx];
    if (!(fx_id & MOTH_FX_WORLD_SPACE_FLG)) {
        sv1.vx = *q++;
        sv1.vy = *q++;
        sv1.vz = *q;
        esp_spawn_basic(((t1->b0 & BIT_MASK_7) << 24) | ((t1->b1 + t1->h2) << 16) | t1->h4, work->rot_y.s, p->world_mtx, &sv1);
    } else {
        sv1.vx = p->world_x_lo;
        sv1.vy = work->floor_y;
        sv1.vz = p->world_z_lo;
        sv2.vx = q[0];
        sv2.vy = 0;
        sv2.vz = q[2];
        moth_spawn_rotated_fx(work, id, &sv1, &sv2);
    }
}

void moth_spawn_rotated_fx(void *work_ptr, s32 fx_id, SVECTOR *origin, void *local_ofs) {

    MothWork *work = work_ptr;
    SVECTOR sv;
    MATRIX mat;
    MothRotFxEntry *fx_entry;

    fx_entry = &((MothRotFxEntry *)k_moth_esp_def_tbl)[fx_id & BIT_MASK_7];
    gte_rot_matrix_yxz(&work->rot_x, &mat);
    gte_apply_matrix_sv_asm(&mat, local_ofs, &sv);
    sv.vx += origin->vx;
    sv.vy += origin->vy;
    sv.vz += origin->vz;
    esp_spawn_basic(((fx_entry->b0 & BIT_MASK_7) << MOTH_ESP_ID_SHIFT) | ((fx_entry->b1 + fx_entry->h2) << MOTH_ESP_SEQ_SHIFT) | fx_entry->h4, work->rot_y.s, &k_gte_identity_mtx, &sv);
}

void moth_set_hitbox_mode(void *work_ptr, s32 perched) {
    MothWork *work = work_ptr;
    if (perched == 0) {
        work->col_ofs_z = -MOTH_COL_RAD;
        work->col_depth = MOTH_COL_DEPTH_GROUND;
        work->col_w = MOTH_COL_RAD;
        work->col_h = MOTH_COL_HEIGHT;
        return;
    }
    work->col_depth = MOTH_COL_DEPTH_PERCHED;
    work->col_ofs_z = 0;
    work->col_w = 4;
    work->col_h = 4;
}
