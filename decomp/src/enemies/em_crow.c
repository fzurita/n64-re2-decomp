/* enemies/em_crow.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Crow routine, flag, attribute, and animation command constants */
#define CROW_GAME_STATUS_PAUSE      0x20000000
#define CROW_LOS_SCA_MASK           0x8400
#define CROW_BG_SCA_MASK            0x400

#define CROW_HP_INIT                10
#define CROW_FLAG_INIT              0x08000000
#define CROW_FLAG_FLYIN_HIDE        0x80008
#define CROW_FLAG_FLYIN_SHOW_MASK   0xFFF7FFFF
#define CROW_ATTR_EVENT_START       0x4000
#define CROW_ATTR_CLEAR_EVENT       0xBFFF
#define CROW_ATTR_HIGH_PERCH        0x40
#define CROW_ATTR_SOLO_AI           0x80

#define CROW_FLG_ALERTED            0x01
#define CROW_FLG_LOS_CLEAR          0x02
#define CROW_FLG_ATTACK_LOCK        0x04
#define CROW_FLG_FLOCK_JOIN         0x08
#define CROW_FLG_SCATTER            0x10
#define CROW_FLG_SILENT             0x20
#define CROW_FLG_NO_ROAM            0x40
#define CROW_FLG_PLAYER_DEAD        0x80
#define CROW_FLG_JOIN_MASK          0x0A
#define CROW_FLG_CLEAR_JOIN_NOROAM  0x48
#define CROW_FLG_CLEAR_SILENT       0xFFDF
#define CROW_FLG_CLEAR_SCATTER      0xFFA7

#define CROW_ANIM_STEP_NORMAL       0x200
#define CROW_ANIM_STEP_REV          0x10200
#define CROW_ANIM_FLAGS_STD         0x700
#define CROW_ANIM_PERCH_LOOK        0x01000700
#define CROW_ANIM_PERCH_RUFFLE      0x02000700
#define CROW_ANIM_FLY_GLIDE         0x03000700
#define CROW_ANIM_FLY_FLAP          0x04000700
#define CROW_ANIM_PECK              0x05000700
#define CROW_ANIM_TAKEOFF_DROP      0x06000700
#define CROW_ANIM_TAKEOFF_UP        0x07000700
#define CROW_ANIM_LAND_SETTLE       0x08000700
#define CROW_ANIM_STUN_AIR          0x09000700
#define CROW_ANIM_HOP_LAND          0x0A000700
#define CROW_ANIM_GROUND_DAZE       0x0B000700
#define CROW_ANIM_WALL_DIE          0x04000000
#define CROW_HOP_TOTAL_FRAMES       39

/* Collision, shadow, and head-spring geometry */
#define CROW_HEAD_IK_VEL            0x60
#define CROW_HEAD_IK_LIMIT_X        0x200
#define CROW_HEAD_IK_LIMIT_Y        0x138
#define CROW_COL_OFS_Y              350
#define CROW_COL_RADIUS_STD         350
#define CROW_COL_RADIUS_SMALL       100
#define CROW_COL_RADIUS_WINDOW      50
#define CROW_COL_RADIUS_BLAST       10
#define CROW_COL_HEIGHT             530
#define CROW_COL_BODY_RAD           300
#define CROW_GROUND_CLEARANCE       250

#define CROW_SHADOW_SCALE_NUM       360000
#define CROW_SHADOW_SCALE_BIAS      1550
#define CROW_SHADOW_DEFAULT_PACK    0x01900190
#define CROW_SHADOW_INIT_PACK       0x00C800C8
#define CROW_SHADOW_BLOOD_BASE      400U
#define CROW_SHADOW_BLOOD_STEP      10

/* Distance, altitude, flight speed, and turn thresholds */
#define CROW_DIST_PECK_START        650U
#define CROW_DIST_CLOSE_COL         900U
#define CROW_DIST_PERCH_ALERT       1800U
#define CROW_DIST_PERCH_TRIGGER     1801U
#define CROW_DIST_RUN_ALERT         5401U
#define CROW_DIST_ATTACK_MAX        7200U
#define CROW_DIST_CIRCLE_MIN        7201U

#define CROW_ALT_DESCEND_MIN        1800
#define CROW_ALT_SHOVE_TARGET       2700
#define CROW_ALT_PECK_STAND         2880
#define CROW_ALT_LEVEL_TARGET       3600
#define CROW_ALT_CLIMB_MAX          4800
#define CROW_ALT_LAND_FLARE_DELTA   299
#define CROW_ALT_SHOVE_TOL          360
#define CROW_ALT_PECK_TOL           100

#define CROW_VEL_X_SETTLE           10
#define CROW_VEL_X_WALL_BOUNCE      20
#define CROW_VEL_X_LAND             50
#define CROW_VEL_X_DROP_BASE        60
#define CROW_VEL_X_DROP_DIVE        80
#define CROW_VEL_X_TAKEOFF_BASE     100
#define CROW_VEL_X_DECEL_MIN        101
#define CROW_VEL_X_IMPACT_MIN       231
#define CROW_VEL_X_MAX              300
#define CROW_VEL_X_MAX_U            300U
#define CROW_VEL_X_BLAST            600

#define CROW_VEL_Y_GRAVITY          20
#define CROW_VEL_Y_TAKEOFF_INIT     10
#define CROW_VEL_Y_LAND_FLARE       15
#define CROW_VEL_Y_FLY_STEP         40
#define CROW_VEL_Y_CLIMB_2          60
#define CROW_VEL_Y_PECK_SEEK        60
#define CROW_VEL_Y_CLIMB_1          80
#define CROW_VEL_Y_CLIMB_3          100
#define CROW_VEL_Y_LAND_DESCEND     120
#define CROW_VEL_Y_PECK_BOUNCE      150

#define CROW_TURN_SLOW              0x20
#define CROW_TURN_MED               0x60
#define CROW_TURN_CONE_PECK         0xC0
#define CROW_TURN_FAST              0x180
#define CROW_ROLL_VEL               200
#define CROW_ROLL_MIN_NEG           0x7FF
#define CROW_WALL_EDGE_LOW_OFF      0x780
#define CROW_WALL_EDGE_HIGH_OFF     0x880
#define CROW_WALL_EDGE_WRAP_MIN     0xF01U

/* Scripted window-crash waypoints */
#define CROW_WINDOW_PT1_X           0x30D4
#define CROW_WINDOW_PT1_Z           0x3234
#define CROW_WINDOW_PT2_X           0xF4F
#define CROW_WINDOW_PT2_Z           0x3000

/* Combat, corpse bleed/flutter, gib, rumble, and ESP constants */
#define CROW_PECK_STRUGGLE_INIT     100
#define CROW_PECK_BLOOD_OFS_Y       500
#define CROW_RUMBLE_POWER           150
#define CROW_RUMBLE_IMPACT_DUR      10
#define CROW_ROAM_SCATTER_MASK      0x9D
#define CROW_SCATTER_COOLDOWN       30
#define CROW_ALERT_DURATION         120
#define CROW_PERCH_WAIT_RANGE_U     100U
#define CROW_PERCH_HOP_MIN_FRAMES   15
#define CROW_TAKEOFF_DROP_FRAMES    12
#define CROW_FLY_DESCEND_TICKS_U    15U
#define CROW_LAND_FLAP_SFX_TICKS    15
#define CROW_LAND_FLARE_TICKS       15
#define CROW_FLAP_SFX_INTERVAL      14
#define CROW_FLAP_SFX_INTERVAL_U    14U
#define CROW_SWOOP_PECK_ACCEL       12
#define CROW_PECK_BOB_ACCEL         15
#define CROW_BLAST_SLIDE_FRAMES     16
#define CROW_WINDOW_FLY_FRAMES_U    60U
#define CROW_FLYIN_DECEL_X          10
#define CROW_STUCK_BUMP_LIMIT_U     11U
#define CROW_RAND_ANGLE_SCALE       16

#define CROW_CORPSE_BLEED_FRAMES    60
#define CROW_CORPSE_SETTLE_FRAMES   11
#define CROW_CORPSE_SETTLE_FRAMES_U 11U
#define CROW_TWITCH_START_FRAME_U   11U
#define CROW_TWITCH_FULL_FRAMES     12
#define CROW_CORPSE_TWITCH_STEP_MIN 10
#define CROW_FLUTTER_LATE_MIN_TICKS 10
#define CROW_CORPSE_DELAY_BASE      25
#define CROW_CORPSE_SFX_MAX         90
#define CROW_CORPSE_SLOW_THRESH     91
#define CROW_FLUTTER_FAST_MAX       100
#define CROW_FLUTTER_SLOW_THRESH    101
#define CROW_FLUTTER_LATE_THRESH    121
#define CROW_CORPSE_END_THRESH      151

#define CROW_GIB_DETACH_FLAGS       0x4A
#define CROW_GIB_DETACH_VEL_X       800
#define CROW_GIB_DETACH_VEL_Y       10
#define CROW_GIB_DETACH_GRAV        100
#define CROW_GIB_PART12_RAND_BIT    16
#define CROW_GIB_TINT_RGB           0x101040
#define CROW_GIB_SCATTER_FLAGS      0x1062
#define CROW_GIB_SCATTER_VEL_BASE   100
#define CROW_GIB_SCATTER_BOUNCE     20

#define CROW_ESP_PECK_BLOOD         0x11000
#define CROW_ESP_HIT_BLOOD          0x12800
#define CROW_ESP_DUST               0x50C00
#define CROW_ESP_FEATHER            0x0C000800

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[0x4];
    u8 routine_0;
    u8 pad5[0x23];
    VECTOR pos;
    u8 pad34[0x100];
    s16 col_ofs_y;
    u8 pad136[0x6E];
    s32 anim_ptr_a;
    u8 pad1A8[0x70];
    s32 anim_ptr_b;
    u8 pad21C[0x53];
    u8 invuln_timer;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x36];
    u16 crow_flags;
} CrowUpdateActor;
typedef struct {
    u8 pad0[0x19A60];
    s32 game_status_flg;
    u8 pad19A64[0x44];
    VECTOR pos;
} CrowUpdateGameState;
typedef s32 (*CrowPlPeckedCbFn)(void);
typedef struct {
    u8 pad[0x182DC];
    F5_FPTR_CELL(CrowPlPeckedCbFn) em_pl_crow_cb;
} CrowInitGameState;
typedef struct {
    u8 pad[0x19C72];
    s16 player_hp_state;
} CrowAiGameState;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    u8 pad6[0x1A4];
    u16 attr_flags;
    u8 pad1AC[0x10F];
    u8 roam_zone_id;
    u8 roam_timer;
    s8 alert_timer;
    u8 pad2BE[8];
    u16 crow_flags;
} CrowAiActor;
typedef void (*CrowThinkFn)(CrowAiActor *);
typedef void (*CrowActionFn)(CrowAiActor *, s32, s32);
typedef struct {
    u8 pad0[0x19A7A];
    u16 player_action_flg;
    u8 pad1[0x19C72 - 0x19A7C];
    s16 player_hp_state;
} CrowPerchGameState;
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
    u8 pad34[0x1B4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_cmd;
    u8 pad1EC[0xC8];
    u8 next_step;
    u8 action_timer;
    u8 pad2B6[0xA];
    s16 swoop_target_y;
    s16 saved_pos_z;
    u8 pad2C4[0x2];
    u16 crow_flags;
} CrowPerchActor;
typedef struct {
    u8 pad0[0x6];
    u8 step;
    u8 pad7[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[0xC8];
    u8 next_step;
    u8 action_timer;
    u8 pad2B6[3];
    s8 wall_hit_cnt;
    u8 pad2BA[0xC];
    u16 crow_flags;
} CrowTakeoffUpActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
} CrowTakeoffUpGameState;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x1A3];
    u16 attr_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[0x83];
    u8 invuln_timer;
    u8 pad270[0x44];
    u8 next_step;
    u8 action_timer;
    u8 turn_step;
    u8 pad2B7[2];
    s8 wall_hit_cnt;
    u8 pad2BA[0xC];
    u16 crow_flags;
} CrowTakeoffDropActor;
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
} CrowTakeoffDropGameState;
typedef struct {
    u8 pad0[0x19C72];
    s16 player_hp_state;
    u8 pad1[0x19CDE - 0x19C74];
    s16 player_ground_y;
} CrowFlyGameState;
typedef struct {
    u8 pad00[0x2C];
    s32 pos_y;
    u8 pad30[0x1C4];
    s16 phase_timer;
    u8 pad1F6[0xC7];
    s8 alert_timer;
} CrowClimbActor;
typedef struct {
    u8 pad00[0x19C72];
    s16 player_hp_state;
    u8 pad19C74[0x6A];
    s16 player_ground_y;
} CrowClimbGameState;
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
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    u8 pad1F6[0x68];
    s16 ground_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[0x50];
    u8 next_step;
    u8 action_timer;
    u8 pad2B6[3];
    s8 wall_hit_cnt;
    u8 pad2BA[3];
    s8 alert_timer;
} CrowLandActor;
typedef struct {
    u8 pad00[0x19C72];
    s16 player_hp_state;
} CrowLandGameState;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad2;
    s32 player_pos_z;
} CrowSwoopCheckGameState;
typedef struct {
    u8 pad0[0x6];
    u8 step;
    u8 pad7[0x6];
    u8 col_slot;
    u8 padE[0x1E];
    s32 pos_y;
    u8 pad30[0x1B0];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[0xC8];
    u8 next_step;
    u8 action_timer;
    s8 turn_step;
    u8 pad2B7[4];
    s8 roam_zone_id;
    s8 roam_timer;
    u8 pad2BD[3];
    s16 swoop_target_y;
} CrowSwoopShoveActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
    u8 pad19AB4[0x22A];
    u16 player_ground_y;
} CrowSwoopShoveGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} CrowImpactVec3s;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x23];
    u16 pos_x_lo;
    s32 pos_y;
    u16 pos_z_hi;
    u16 pos_z_lo;
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    u8 pad1F6[0x68];
    s16 ground_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[0x51];
    u8 action_timer;
    u8 pad2B6[4];
    s8 player_bump_cnt;
    u8 pad2BB[5];
    s16 swoop_target_y;
} CrowSwoopImpactActor;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} CrowPeckCheckGameState;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x25];
    s32 pos_y;
    u8 pad30[0x34];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x176];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_cmd;
    u8 pad1EC[0xA0];
    u32 dist_to_player;
    u8 pad290[0x24];
    s8 next_step;
    u8 action_timer;
    s8 turn_step;
    u8 pad2B7[9];
    s16 swoop_target_y;
    u8 pad2C2[4];
    u16 crow_flags;
} CrowSwoopPeckActor;
typedef struct {
    u8 pad00[0x19A5C];
    s32 event_flags;
    u8 pad19A60[0x48];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x19CDE - 0x19AB4];
    s16 player_ground_y;
} CrowSwoopPeckGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} CrowPeckVec3s;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A86];
        s8 player_routine_2;
        u8 pad1A87[0x21];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
        u8 pad1AB4[0x1BE];
        s16 player_hp_state;
        u8 pad1C74[0x30];
        s32 player_grapple_anim_a;
        s32 player_grapple_anim_b;
        u8 pad1CAC[0x24];
        F5_PTR_CELL(void) player_grabber_actor;
    } player_block;
} CrowPeckGameState;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x23];
    u16 pos_x_lo;
    union {
        s32 full;
        struct {
            u16 hi;
            u16 lo;
        } half;
    } pos_y;
    u8 pad30[2];
    u16 pos_z_lo;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x176];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_cmd;
    u8 pad1EC[0x38];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22C[0x88];
    u8 peck_state[4];
    u8 pad2B8[3];
    s8 roam_zone_id;
    s8 roam_timer;
    u8 pad2BD[3];
    s16 swoop_target_y;
    u8 pad2C2[4];
    u16 crow_flags;
} CrowPeckAttackActor;
typedef struct {
    u8 phase_idx;
    u8 feather_cnt_a;
    u8 feather_cnt_b;
    u8 pad03[2];
    s8 wall_cnt;
    u8 pad06[6];
    s16 fall_vel_y;
    s16 knock_yaw;
    s16 roll_vel;
} CrowDamageSubState;
typedef struct {
    u8 pad0[6];
    u8 step;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x176];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    union {
        u32 word;
        struct {
            u8 id;
            u8 frame;
            u8 blend;
            u8 flag;
        } b;
    } anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    s16 phase_timer;
    u8 pad1F6[0x68];
    s16 ground_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[0x50];
    CrowDamageSubState sub;
} CrowDamageFallActor;
typedef struct {
    u8 pad0[0x18288];
    F5_PTR_CELL(CrowDamageFallActor) player_actor;
    u8 pad1828C[0x181C];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} CrowDamageFallGameState;
typedef struct {
    s16 x, y, z;
} CrowVec3s;
typedef struct {
    u8 pad00[0x178];
} CrowBodyPartSlot;
typedef struct {
    u8 pad00[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x1AE];
    s16 vel_y;
    u8 pad1E4[0x50];
    F5_PTR_CELL(CrowBodyPartSlot) parts;
} CrowGibBurstActor;
typedef struct {
    u8 pad00[0x19AAA];
    s16 player_pos_x_lo;
    u8 pad19AAC[6];
    s16 player_pos_z_lo;
} CrowGibBurstGameState;
typedef struct {
    u8 pad[0x21962];
    u8 gore_config_flg;
} CrowDetachGibGameState;
typedef struct {
    u8 pad[0x21962];
    u8 gore_config_flg;
} CrowScatterGibGameState;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x142];
    u32 move_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x6A];
    s16 ground_y;
    u8 pad260[0x55];
    u8 action_timer;
} CrowSpiralFallActor;
typedef struct {
    u8 pad00[0x19AE6];
    u16 player_rot_y;
} CrowBlastThrowGameState;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x25];
    s32 pos_y;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0x144];
    u32 move_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x6A];
    s16 ground_y;
    u8 pad260[0x55];
    u8 action_timer;
} CrowBlastThrowActor;
typedef struct {
    u8 pad[0x19A7A];
    u16 player_action_flg;
} CrowEventWaitGameState;
typedef struct {
    u8 pad00[4];
    union {
        s32 size_word;
        struct {
            u16 radius_x;
            u16 radius_z;
        } half;
    } radius;
    u8 pad08[6];
    s8 flags;
} CrowShadowSlot;
typedef struct {
    s32 flags;
    u8 pad04[0x24];
    s16 scatter_yaw;
    s16 scatter_pitch;
    s16 scatter_vel_y;
    s16 scatter_vel_z;
    s16 scatter_spin;
    s16 scatter_roll;
    u8 pad34[0x2C];
    s32 tint_rgb;
    u8 pad64[0xAD];
    s8 bounce_timer;
    u8 pad112[0x0C];
    s16 gib_angle;
    u8 pad120[0x10];
    s16 spring_rot_x;
    s16 spring_rot_y;
    s16 spring_vel_x;
    s16 spring_vel_y;
    s16 spring_limit_x;
    s16 spring_limit_y;
    s16 spring_gravity;
    u8 pad13E[0x3A];
} CrowPart;
typedef struct {
    union {
        s8 s;
        u8 u;
    } next_step;
    union {
        s8 s;
        u8 u;
    } action_timer;
    union {
        s8 s;
        u8 u;
    } turn_step;
    u8 pad03;
    s8 attack_cooldown;
    union {
        s8 s;
        u8 u;
    } wall_hit_cnt;
    u8 pad06;
    s8 roam_zone_id;
    union {
        s8 s;
        u8 u;
    } roam_timer;
    s8 alert_timer;
    u8 pad0A[2];
    s16 swoop_target_y;
    u8 pad0E[4];
    u16 crow_flags;
} CrowSubFields;
typedef struct {
    s32 flags;
    union {
        s32 word;
        struct {
            union {
                s8 s;
                u8 u;
            } r0;
            union {
                s8 s;
                u8 u;
            } r1;
            union {
                s16 pair;
                struct {
                    u8 r2;
                    u8 r3;
                } b;
            } lo;
        } s;
    } routine;
    u8 enemy_id;
    u8 pad09[0x1F];
    union {
        s32 full;
        struct {
            s16 hi;
            union {
                s16 s;
                u16 u;
            } lo;
        } half;
    } pos_x;
    union {
        s32 full;
        struct {
            s16 hi;
            union {
                s16 s;
                u16 u;
            } lo;
        } half;
    } pos_y;
    union {
        s32 full;
        struct {
            s16 hi;
            union {
                s16 s;
                u16 u;
            } lo;
        } half;
    } pos_z;
    u8 pad34[0x32];
    union {
        s16 s;
        u16 u;
    } rot_y;
    s16 rot_z;
    u8 pad6A[0xC2];
    s16 col_radius_x;
    s16 col_radius_z;
    s16 col_off_x;
    s16 col_off_z;
    s16 col_off_y;
    s16 col_width_x;
    s16 col_width_z;
    s16 col_height;
    u8 pad13C[0x6E];
    union {
        u16 flags;
        struct {
            u8 hi;
            u8 lo;
        } bytes;
    } attr;
    s32 move_flags;
    s32 wall_hit_box;
    u8 pad1B4[0x2C];
    union {
        s16 s;
        u16 u;
    } vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            u8 blend;
            u8 flag;
        } bytes;
    } anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    union {
        s16 s;
        u16 u;
        struct {
            u8 hi;
            u8 lo;
        } bytes;
    } phase_timer;
    s16 sub_timer;
    u8 pad1F8[0x10];
    F5_PTR_CELL(CrowShadowSlot) shadow_slot;
    u8 pad20C[0x28];
    F5_PTR_CELL(CrowPart) parts;
    u8 pad238[0x24];
    s8 col_flag;
    s8 sound_bank;
    s16 ground_y;
    s16 target_x;
    s16 target_z;
    s16 hit_off_x;
    u8 pad266[2];
    s16 hit_off_y;
    u8 pad26A[2];
    s16 hit_off_z;
    u8 pad26E;
    u8 invuln_timer;
    union {
        s16 s;
        u16 u;
    } event_flags;
    s16 event_param_1;
    s16 event_param_2;
    s16 event_param_3;
    u8 pad278[0x0C];
    s32 col_cyl_count;
    u8 pad288[2];
    s16 col_radius;
    u32 dist_to_player;
    u8 pad290[0x24];
    union {
        s32 words[8];
        CrowSubFields f;
    } sub;
} CrowActor;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x25];
    s32 pos_y;
    u8 pad30[0x34];
    s16 rot_x;
    s16 pad66;
    s16 rot_z;
    u8 pad6A[0x178];
    s16 vel_y;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[8];
    union {
        s16 h;
        struct {
            u8 b0, b1;
        } b;
    } phase_timer;
    s16 sub_timer;
    u8 pad1F8[0x10];
    F5_PTR_CELL(CrowShadowSlot) shadow_slot;
    u8 pad20C[0x52];
    s16 ground_y;
    u8 pad260[0xF];
    u8 invuln_timer;
    u8 pad270[0x45];
    u8 action_timer;
    u8 turn_step;
} CrowDeadFlutterActor;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x8];
    MATRIX local_mtx;
    u8 pad28[0x10];
    MATRIX world_mtx;
    u8 pad58[0x120];
} CrowPartMtx;
typedef struct {
    u8 pad0[0x14];
    MATRIX actor_mtx;
    u8 pad34[0x30];
    s16 rot_x;
    u8 pad66[0x1CE];
    F5_PTR_CELL(CrowPartMtx) parts;
} CrowPerchSyncActor;
typedef struct {
    u8 pad00[0xD];
    u8 col_slot;
    u8 pad0E[0x1D2];
    s16 vel_x;
    u8 pad1E2[0xAA];
    u32 dist_to_player;
    u8 pad290[0x28];
    u8 attack_cooldown;
    u8 pad2B9;
    u8 player_bump_cnt;
    s8 roam_zone_id;
    s8 roam_timer;
    u8 pad2BD[7];
    union {
        u32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
    } flock_word;
} CrowAttackTriggerActor;
typedef struct {
    s32 blood_color;
} CrowBloodColorGameState;
typedef struct {
    s32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x1E1];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            u8 blend;
            u8 flag;
        } bytes;
    } anim_cmd;
    u8 pad1EC[8];
    union {
        s16 h;
        struct {
            u8 hi;
            u8 lo;
        } bytes;
    } phase_timer;
    s16 sub_timer;
    u8 pad1F8[0x10];
    F5_PTR_CELL(CrowShadowSlot) shadow_slot;
    u8 pad20C[0x63];
    u8 invuln_timer;
    u8 pad270[0x45];
    u8 action_timer;
    u8 turn_step;
} CrowDeadBleedActor;
typedef struct {
    u8 pad00[0x19A78];
    u16 flock_attack_lock;
    u8 pad19A7A[0x19AA8 - 0x19A7A];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x19C72 - 0x19AB4];
    s16 player_hp_state;
} CrowAttackTriggerGameState;
typedef struct {
    u8 pad[0x19A78];
    u16 flock_attack_lock;
} CrowReleaseLockGameState;
typedef struct {
    u8 pad0[0x1828C];
    F5_PTR_CELL(F5_PTR_CELL(CrowActor)) enemy_ptr_end;
} CrowAlertFlockGameState;
typedef struct {
    s16 x, y, z, pad;
} CrowBloodVec3s;
typedef struct {
    u8 pad0[0x2A];
    u16 pos_x_lo;
    u8 pad2C[2];
    u16 pos_y_lo;
    u8 pad30[2];
    u16 pos_z_lo;
} CrowBloodFxActor;
typedef struct {
    s16 x, y, z, pad;
} CrowFeatherVec3s;
typedef struct {
    u8 pad0[0x2A];
    u16 pos_x_lo;
    u8 pad2C[2];
    u16 pos_y_lo;
    u8 pad30[2];
    u16 pos_z_lo;
} CrowFeatherFxActor;
typedef struct {
    u8 pad0[0x19A84];
    s8 player_routine_0;
    s8 player_routine_1;
    s8 player_routine_2;
    s8 player_routine_3;
    u8 pad1[0x1EA];
    s16 player_hp_state;
} CrowPlayerPeckedGameState;

extern s32 g_player_pos;
extern F5_FPTR_CELL(CrowThinkFn) k_crow_flock_think_tbl[];
extern F5_FPTR_CELL(CrowActionFn) k_crow_flock_action_tbl[];
extern F5_FPTR_CELL(CrowThinkFn) k_crow_solo_think_tbl[];
extern F5_FPTR_CELL(CrowActionFn) k_crow_solo_action_tbl[];
extern s32 k_gte_identity_mtx;
extern s32 k_crow_damage_state_tbl;
extern s32 k_crow_event_state_tbl;
extern s32 k_crow_dead_state_tbl;
extern F5_PTR_CELL(CrowActor) g_enemy_ptr_list[];
extern s32 k_crow_pl_pecked_state_tbl;

extern void col_resolve_actor_all(CrowUpdateActor *);
extern void col_check_actor_bg(CrowUpdateActor *, s32);
extern s32 sca_raycast_los(VECTOR *, VECTOR *, s32, s32);
extern void shadow_alloc_slot(void *, u32, u32, s32, void *);
extern s16 sca_query_floor_ceil_y(void *, s32, s32, s32);
extern u32 actor_same_facing_hemi(CrowSwoopImpactActor *, CrowSwoopImpactActor *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern s32 actor_check_struggle_input(void);
extern s32 pl_apply_damage(s32, s32);
extern void shadow_set_slot_color(void *, s32);
extern void gte_rot_matrix_yxz(void *, MATRIX *);
extern void gte_comp_matrix_asm(MATRIX *, void *, MATRIX *);
extern s32 sca_get_box_edge_dir(void *, void *);
void crow_update_shadow_scale(CrowActor *actor);
void crow_detach_part_gib(CrowPart *part, s32 knock_yaw);
void crow_scatter_part_gib(CrowPart *part, s32 knock_yaw);
void crow_sync_perch_pos(CrowPerchSyncActor *actor);
void crow_set_state(CrowActor *actor, s8 main_state, s8 sub_state);
void crow_set_substate(CrowActor *actor, s8 sub_state);
void crow_check_wall_avoid(CrowActor *actor);
void crow_check_attack_trigger(CrowAttackTriggerActor *actor);
void crow_check_scatter_flag(CrowActor *actor);
void crow_check_player_dead_land(CrowActor *actor);
void crow_release_attack_lock(CrowActor *actor);
void crow_alert_flock(s32 flag_mask);
void crow_spawn_blood_fx(CrowBloodFxActor *actor);
void crow_spawn_feathers_fx(CrowFeatherFxActor *actor, s32 count);
void crow_set_collision_radius(CrowActor *actor, s16 radius);
void crow_pl_pecked_dispatch(CrowActor *actor);

typedef void (*CrowMainStateFn)(void *, s32, s32);
typedef s32 (*CrowStateExecFn)(s32, s32, s32);
typedef s32 (*CrowVoidFn)(void);

extern u8 g_game_state[];
extern u8 g_player_actor[];
extern F5_FPTR_CELL(CrowMainStateFn) k_crow_main_state_tbl[];

extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern void actor_set_defeated_flag(void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 blk_path_pick_random_zone(void);
extern s32 blk_path_update_enemy_route(void *, void *, u32, s32);
extern s32 esp_spawn_basic(u32, s32, void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void crow_update(CrowUpdateActor *actor) {
    VECTOR crow_pos;
    VECTOR player_pos;

    if (((CrowUpdateGameState *)g_game_state)->game_status_flg & CROW_GAME_STATUS_PAUSE) {
        return;
    }
    if (actor->invuln_timer & BIT_MASK_7) {
        actor->invuln_timer--;
    }
    crow_pos.vx = actor->pos.vx;
    crow_pos.vy = actor->pos.vy;
    crow_pos.vz = actor->pos.vz;
    player_pos.vx = ((CrowUpdateGameState *)g_game_state)->pos.vx;
    player_pos.vy = ((CrowUpdateGameState *)g_game_state)->pos.vy;
    player_pos.vz = ((CrowUpdateGameState *)g_game_state)->pos.vz;
    if (sca_raycast_los(&crow_pos, &player_pos, CROW_LOS_SCA_MASK, 0) != 0) {
        actor->crow_flags &= ~CROW_FLG_LOS_CLEAR;
    } else {
        actor->crow_flags |= CROW_FLG_LOS_CLEAR;
    }
    if (actor->dist_to_player < CROW_DIST_CLOSE_COL) {
        actor->col_ofs_y = -CROW_COL_OFS_Y;
    } else {
        actor->col_ofs_y = 0;
    }
    F5_FPTR_GET(k_crow_main_state_tbl[actor->routine_0], CrowMainStateFn)(actor, actor->anim_ptr_a, actor->anim_ptr_b);
    crow_update_shadow_scale((CrowActor *)actor);
    crow_release_attack_lock((CrowActor *)actor);
    col_resolve_actor_all(actor);
    col_check_actor_bg(actor, CROW_BG_SCA_MASK);
}

void crow_update_shadow_scale(CrowActor *actor) {
    s32 height;
    s32 radius;

    if (actor->routine.s.r0.u != RE2_ROUTINE_SPECIAL) {
        height = actor->ground_y - actor->pos_y.full;
        if ((height - CROW_GROUND_CLEARANCE) > 0) {
            radius = CROW_SHADOW_SCALE_NUM / (s32) ((s32) (height + CROW_SHADOW_SCALE_BIAS) >> 1);
            F5_PTR_GET(actor->shadow_slot, CrowShadowSlot)->radius.size_word = (s32) (radius | (radius << 16));
            return;
        }
        F5_PTR_GET(actor->shadow_slot, CrowShadowSlot)->radius.size_word = CROW_SHADOW_DEFAULT_PACK;
    }
}

void crow_init(CrowActor *actor, s32 anim_a, s32 anim_b) {
    void *pos_ptr;
    CrowPart *head_part;

    actor->routine.word = RE2_RTN_MOVE_0;
    actor->hit_off_z = 0;
    actor->hit_off_y = 0;
    actor->hit_off_x = 0;
    actor->vel_x.s = 0;
    actor->vel_y = 0;
    actor->vel_z = 0;
    actor->hp = CROW_HP_INIT;
    actor->sub.words[0] = 0;
    actor->sub.words[1] = 0;
    actor->sub.words[2] = 0;
    actor->sub.words[3] = 0;
    actor->sub.words[4] = 0;
    actor->sub.words[5] = 0;
    actor->sub.words[6] = 0;
    actor->sub.words[7] = 0;
    actor->event_flags.s = 0;
    actor->event_param_1 = 0;
    actor->event_param_2 = 0;
    actor->event_param_3 = 0;
    actor->anim_cmd.word = 0;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
    actor->sound_bank = 8;
    actor->col_flag = 0;
    head_part = &F5_PTR_GET(actor->parts, CrowPart)[2];
    head_part->spring_vel_x = CROW_HEAD_IK_VEL;
    head_part->spring_vel_y = CROW_HEAD_IK_VEL;
    head_part->spring_limit_x = CROW_HEAD_IK_LIMIT_X;
    head_part->spring_rot_x = 0;
    head_part->spring_rot_y = 0;
    head_part->spring_limit_y = CROW_HEAD_IK_LIMIT_Y;
    actor->col_cyl_count = 1;
    actor->col_off_y = -CROW_COL_OFS_Y;
    actor->col_off_x = 0;
    actor->col_off_z = 0;
    actor->col_height = CROW_COL_HEIGHT;
    crow_set_collision_radius(actor, CROW_COL_RADIUS_STD);
    pos_ptr = &actor->pos_x;
    actor->col_radius = CROW_COL_BODY_RAD;
    actor->ground_y = sca_query_floor_ceil_y(pos_ptr, CROW_GROUND_CLEARANCE, CROW_BG_SCA_MASK, 0);
    shadow_alloc_slot(&actor->shadow_slot, 0, CROW_SHADOW_INIT_PACK, 0, pos_ptr);
    actor->flags |= CROW_FLAG_INIT;
    if (actor->attr.flags & CROW_ATTR_EVENT_START) {
        actor->routine.s.r0.u = RE2_ROUTINE_FALL;
        actor->attr.flags = (u16) (actor->attr.flags & CROW_ATTR_CLEAR_EVENT);
        actor->routine.s.r1.s = (s8) (actor->attr.bytes.lo & BIT_MASK_4);
        actor->sub.f.crow_flags = (u16) (actor->sub.f.crow_flags | CROW_FLG_ALERTED);
        F5_FPTR_GET(k_crow_main_state_tbl[actor->routine.s.r0.u], CrowMainStateFn)(actor, anim_a, anim_b);
    }
    if (actor->attr.flags & CROW_ATTR_HIGH_PERCH) {
        actor->invuln_timer = S8_SIGN_BIT;
        actor->flags |= BE_FLAG_DAMAGEABLE;
    }
    F5_FPTR_SET(((CrowInitGameState *)g_game_state)->em_pl_crow_cb, CrowPlPeckedCbFn, (CrowPlPeckedCbFn)crow_pl_pecked_dispatch);
}

void crow_ai_dispatch(CrowAiActor *actor, s32 anim_a, s32 anim_b) {
    s32 flag = 0;

    if (actor->roam_timer == 0) {
        if ((actor_rand_u8() & BIT_MASK_5) == 0) {
            actor->roam_timer = actor_rand_u8() & BIT_MASK_7;
            actor->roam_zone_id = blk_path_pick_random_zone();
        }
    }
    if (((CrowAiGameState *)g_game_state)->player_hp_state < 0) {
        if (actor->alert_timer != 0) {
            if (actor->roam_timer != 0) {
                flag = 1;
            }
            actor->alert_timer--;
        }
    } else if (!(actor->crow_flags & CROW_FLG_NO_ROAM) && actor->roam_timer != 0) {
        flag = 1;
    }
    if (flag != 0) {
        blk_path_update_enemy_route(actor, &g_player_pos, actor->roam_zone_id, 1);
        if (--actor->roam_timer == INVALID_IDX_U8) {
            actor->roam_zone_id = 0;
        }
    } else {
        blk_path_update_enemy_route(actor, &g_player_pos, 0, 0);
    }
    if (actor->attr_flags & CROW_ATTR_SOLO_AI) {
        F5_FPTR_GET(k_crow_solo_think_tbl[actor->routine_1], CrowThinkFn)(actor);
        F5_FPTR_GET(k_crow_solo_action_tbl[actor->routine_1], CrowActionFn)(actor, anim_a, anim_b);
    } else {
        F5_FPTR_GET(k_crow_flock_think_tbl[actor->routine_1], CrowThinkFn)(actor);
        F5_FPTR_GET(k_crow_flock_action_tbl[actor->routine_1], CrowActionFn)(actor, anim_a, anim_b);
    }
}

void crow_perch_check(CrowActor *actor) {
    s32 should_takeoff;
    u16 timer;
    u32 dist;

    should_takeoff = 0;
    if ((((CrowPerchGameState *)g_game_state)->player_hp_state >= 0) || (actor->sub.f.alert_timer > 0) || (actor->dist_to_player >= CROW_DIST_PERCH_ALERT)) {
        dist = actor->dist_to_player;
        if (dist < CROW_DIST_PERCH_TRIGGER) {
            should_takeoff = 1;
        }
        if ((((CrowPerchGameState *)g_game_state)->player_action_flg & 4) && (dist < CROW_DIST_RUN_ALERT)) {
            should_takeoff = 1;
        }
        if (((CrowPerchGameState *)g_game_state)->player_action_flg & 1) {
            should_takeoff = 1;
        }
        if (actor->sub.f.crow_flags & CROW_FLG_ALERTED) {
            timer = actor->phase_timer.u - 1;
            actor->phase_timer.u = timer;
            if ((s16)timer == -1) {
                should_takeoff = 1;
            }
        }
        if (should_takeoff != 0) {
            crow_set_substate(actor, 1);
        }
    }
}

enum CrowMoveSubstate {
    CROW_AI_WALL_STUN    = 10,
    CROW_AI_SWOOP_SHOVE  = 11,
    CROW_AI_SWOOP_IMPACT = 12,
    CROW_AI_SWOOP_PECK   = 13,
    CROW_AI_PECK_ATTACK  = 14
};

enum CrowTwoStep {
    CROW_STEP_INIT = 0,
    CROW_STEP_RUN  = 1
};

enum CrowPerchStep {
    CROW_PERCH_WAIT_INIT      = 0,
    CROW_PERCH_CAW_INIT       = 1,
    CROW_PERCH_LOOK_FWD_INIT  = 2,
    CROW_PERCH_LOOK_REV_INIT  = 3,
    CROW_PERCH_LOOK_HOLD_INIT = 4,
    CROW_PERCH_RUFFLE_INIT    = 5,
    CROW_PERCH_HOP_INIT       = 6,
    CROW_PERCH_IDLE_TIMER     = 7,
    CROW_PERCH_PLAY_ANIM      = 8,
    CROW_PERCH_PLAY_ANIM_REV  = 9,
    CROW_PERCH_CAW_DELAY      = 10,
    CROW_PERCH_LOOK_OPEN      = 11,
    CROW_PERCH_LOOK_PAUSE     = 12,
    CROW_PERCH_HOP_OUT        = 13,
    CROW_PERCH_HOP_RETURN     = 14
};

enum CrowTakeoffUpStep {
    CROW_TAKEOFF_UP_INIT        = 0,
    CROW_TAKEOFF_UP_BOOST_1     = 1,
    CROW_TAKEOFF_UP_BOOST_2     = 2,
    CROW_TAKEOFF_UP_BOOST_3     = 3,
    CROW_TAKEOFF_UP_CLIMB_FINAL = 4,
    CROW_TAKEOFF_UP_STEP        = 5
};

enum CrowTakeoffDropStep {
    CROW_TAKEOFF_DROP_INIT = 0,
    CROW_TAKEOFF_DROP_DIVE = 1,
    CROW_TAKEOFF_DROP_STEP = 2,
    CROW_TAKEOFF_DROP_DONE = 3
};

enum CrowLandStep {
    CROW_LAND_APPROACH_INIT = 0,
    CROW_LAND_DESCEND       = 1,
    CROW_LAND_FLARE_INIT    = 2,
    CROW_LAND_FLARE_MID     = 3,
    CROW_LAND_TOUCHDOWN     = 4,
    CROW_LAND_FLARE_STEP    = 5,
    CROW_LAND_SETTLE_TURN   = 6
};

enum CrowStunStep {
    CROW_STUN_INIT        = 0,
    CROW_STUN_AIR_ANIM    = 1,
    CROW_STUN_FALL        = 2,
    CROW_STUN_GROUND_DAZE = 3,
    CROW_STUN_RECOVER     = 4
};

enum CrowPeckAttackStep {
    CROW_PECK_ATTACH_INIT = 0,
    CROW_PECK_STRIKE      = 1,
    CROW_PECK_HOLD        = 2,
    CROW_PECK_RISE        = 3,
    CROW_PECK_DIP         = 4,
    CROW_PECK_RELEASE     = 5
};

enum CrowDamageFallStep {
    CROW_DMG_FALL_INIT        = 0,
    CROW_DMG_FALL_AIR_ANIM    = 1,
    CROW_DMG_FALL_DROP        = 2,
    CROW_DMG_FALL_GROUND_DAZE = 3,
    CROW_DMG_FALL_RECOVER     = 4,
    CROW_DMG_FALL_DIE         = 5
};

enum CrowSpiralFallStep {
    CROW_SPIRAL_INIT     = 0,
    CROW_SPIRAL_AIR_ANIM = 1,
    CROW_SPIRAL_DROP     = 2,
    CROW_SPIRAL_SLIDE    = 3,
    CROW_SPIRAL_SETTLE   = 4,
    CROW_SPIRAL_DONE     = 5
};

enum CrowBlastThrowStep {
    CROW_BLAST_INIT        = 0,
    CROW_BLAST_LAUNCH_ANIM = 1,
    CROW_BLAST_FLY         = 2,
    CROW_BLAST_SLIDE       = 3,
    CROW_BLAST_WALL_DROP   = 4
};

enum CrowEventWaitStep {
    CROW_EV_WAIT_SILENT_INIT = 0,
    CROW_EV_WAIT_SILENT_POLL = 1,
    CROW_EV_WAIT_NOISE_INIT  = 2,
    CROW_EV_WAIT_NOISE_POLL  = 3
};

enum CrowEventWindowStep {
    CROW_EV_WINDOW_WAIT     = 0,
    CROW_EV_WINDOW_ENTRY    = 1,
    CROW_EV_WINDOW_FLY_ROOM = 2
};

enum CrowEventFlyInStep {
    CROW_EV_FLYIN_HIDE  = 0,
    CROW_EV_FLYIN_WAIT  = 1,
    CROW_EV_FLYIN_GLIDE = 2
};

enum CrowCorpseBleedStep {
    CROW_CORPSE_BLEED_INIT   = 0,
    CROW_CORPSE_BLEED_WAIT   = 1,
    CROW_CORPSE_BLEED_TWITCH = 2
};

enum CrowDeadFlutterStep {
    CROW_FLUTTER_INIT   = 0,
    CROW_FLUTTER_WAIT   = 1,
    CROW_FLUTTER_FLAP   = 2,
    CROW_FLUTTER_FALL   = 3,
    CROW_FLUTTER_SETTLE = 4,
    CROW_FLUTTER_DONE   = 5
};

enum CrowDeadPoolStep {
    CROW_POOL_INIT = 0,
    CROW_POOL_GROW = 1,
    CROW_POOL_DONE = 2
};

enum CrowPlayerPeckedStep {
    CROW_PL_PECKED_INIT         = 0,
    CROW_PL_PECKED_ENTER        = 1,
    CROW_PL_PECKED_LOOP         = 2,
    CROW_PL_PECKED_RELEASE_INIT = 3,
    CROW_PL_PECKED_RECOVER      = 4,
    CROW_PL_PECKED_DONE         = 5
};

void crow_perch_update(CrowPerchActor *actor, s32 anim_a, s32 anim_b) {
    switch (actor->routine.b.r2) {
    case CROW_PERCH_WAIT_INIT:
        actor->action_timer = (actor_rand_u8() & BYTE_MASK) % CROW_PERCH_WAIT_RANGE_U;
        actor->routine.b.r2 = 7;
        break;
    case CROW_PERCH_CAW_INIT:
        actor->anim_cmd.w = (((u8)((actor_rand_u8() & BYTE_MASK) % 5U)) << 16) + CROW_ANIM_FLAGS_STD;
        actor->action_timer = 5;
        actor->routine.b.r2 = CROW_PERCH_CAW_DELAY;
        break;
    case CROW_PERCH_LOOK_FWD_INIT:
        actor->anim_cmd.w = CROW_ANIM_PERCH_LOOK;
        actor->routine.b.r2 = 8;
        break;
    case CROW_PERCH_LOOK_REV_INIT:
        actor->anim_cmd.w = CROW_ANIM_PERCH_LOOK;
        actor->routine.b.r2 = 9;
        break;
    case CROW_PERCH_LOOK_HOLD_INIT:
        actor->anim_cmd.w = CROW_ANIM_PERCH_LOOK;
        actor->routine.b.r2 = CROW_PERCH_LOOK_OPEN;
        break;
    case CROW_PERCH_RUFFLE_INIT:
        actor->anim_cmd.w = (((u8)((actor_rand_u8() & BYTE_MASK) % 7U)) << 16) + CROW_ANIM_PERCH_RUFFLE;
        actor->routine.b.r2 = 8;
        break;
    case CROW_PERCH_HOP_INIT:
        actor->anim_cmd.w = CROW_ANIM_HOP_LAND;
        actor->action_timer = ((actor_rand_u8() & BYTE_MASK) % 5U) + CROW_PERCH_HOP_MIN_FRAMES;
        actor->routine.b.r2 = CROW_PERCH_HOP_OUT;
        actor->swoop_target_y = actor->pos_x;
        actor->saved_pos_z = actor->pos_z;
        break;
    case CROW_PERCH_IDLE_TIMER:
        if (actor->action_timer == 0) {
            actor->next_step = (actor_rand_u8() & BYTE_MASK) % 7U;
            if (actor->next_step == 6) {
                if (!(actor_rand_u8() & BIT_MASK_4)) {
                    actor->routine.b.r2 = 6;
                } else {
                    actor->routine.b.r2 = 0;
                }
            } else {
                actor->routine.b.r2 = actor->next_step;
            }
        }
        actor->action_timer--;
        break;
    case CROW_PERCH_PLAY_ANIM_REV:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_REV)) {
            actor->routine.b.r2 = 0;
        }
        break;
    case CROW_PERCH_CAW_DELAY:
        if (--actor->action_timer == INVALID_IDX_U8 && !(actor->crow_flags & CROW_FLG_SILENT) && (actor_rand_u8() & 1)) {
            sndmgr_queue_actor_sfx(6, actor);
        }
    case CROW_PERCH_PLAY_ANIM:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL)) {
            actor->routine.b.r2 = 0;
        }
        break;
    case CROW_PERCH_LOOK_OPEN:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL)) {
            actor->routine.b.r2 = CROW_PERCH_LOOK_PAUSE;
            actor->action_timer = (actor_rand_u8() & BYTE_MASK) % CROW_PERCH_WAIT_RANGE_U;
        }
        break;
    case CROW_PERCH_LOOK_PAUSE:
        if (actor->action_timer == 0) {
            actor->routine.b.r2 = 3;
        }
        actor->action_timer--;
        break;
    case CROW_PERCH_HOP_OUT:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_REV);
        crow_sync_perch_pos((CrowPerchSyncActor *)actor);
        if (actor->anim_cmd.b.b1 == actor->action_timer) {
            actor->routine.b.r2 = CROW_PERCH_HOP_RETURN;
            actor->anim_cmd.w = ((CROW_HOP_TOTAL_FRAMES - actor->action_timer) << 16) + CROW_ANIM_HOP_LAND;
        }
        break;
    case CROW_PERCH_HOP_RETURN:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL)) {
            actor->routine.b.r2 = 0;
            actor->pos_x = actor->swoop_target_y;
            actor->pos_z = actor->saved_pos_z;
        } else {
            crow_sync_perch_pos((CrowPerchSyncActor *)actor);
        }
        break;
    }
}

void crow_takeoff_delay_check(void) {
}

void crow_takeoff_delay_update(CrowActor *actor) {
    u8 timer;
    switch (actor->routine.s.lo.b.r2) {
    case CROW_STEP_INIT:
        actor->sub.f.action_timer.u = (u8) (actor_rand_u8() & 7);
    case CROW_STEP_RUN:
        timer = actor->sub.f.action_timer.u - 1;
        actor->sub.f.action_timer.u = timer;
        if (timer == INVALID_IDX_U8) {
            if (actor->attr.flags & CROW_ATTR_HIGH_PERCH) {
                crow_set_substate(actor, 3);
            } else {
                crow_set_substate(actor, 2);
            }
        }
        break;
    }
}

void crow_takeoff_up_check(void) {
}

void crow_takeoff_up_update(CrowTakeoffUpActor *actor, s32 anim_a, s32 anim_b) {
    s32 pad[2];
    s32 r;

    switch (actor->step) {
    case CROW_TAKEOFF_UP_INIT:
        r = actor_rand_u8() & 7;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, actor);
        }
        if (!(actor_rand_u8() & 7)) {
            crow_spawn_feathers_fx((CrowFeatherFxActor *)actor, 1);
        }
        actor->anim_cmd = (r << 16) + CROW_ANIM_TAKEOFF_UP;
        actor->wall_hit_cnt = 0;
        actor->vel_x = (actor_rand_u8() & BIT_MASK_5) + CROW_VEL_X_TAKEOFF_BASE;
        actor->vel_y = -CROW_VEL_Y_TAKEOFF_INIT;
        actor->action_timer = 9 - r;
        actor->next_step = 1;
        actor->step = 5;
        actor->crow_flags |= CROW_FLG_ALERTED;
        goto case_5;
    case CROW_TAKEOFF_UP_BOOST_1:
        actor->vel_y = -CROW_VEL_Y_CLIMB_1;
        actor->action_timer = 6;
        actor->next_step = 2;
        actor->step = 5;
        goto case_5;
    case CROW_TAKEOFF_UP_BOOST_2:
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, actor);
        }
        actor->vel_y = -CROW_VEL_Y_CLIMB_2;
        actor->action_timer = 4;
        actor->next_step = 3;
        actor->step = 5;
        goto case_5;
    case CROW_TAKEOFF_UP_BOOST_3:
        actor->vel_y = -CROW_VEL_Y_CLIMB_3;
        actor->action_timer = 9;
        actor->next_step = 4;
        actor->step = 5;
        goto case_5;
    case CROW_TAKEOFF_UP_CLIMB_FINAL:
        if (!(actor_rand_u8() & 7)) {
            crow_spawn_feathers_fx((CrowFeatherFxActor *)actor, 1);
        }
        actor->vel_y = -CROW_VEL_Y_CLIMB_1;
        actor->action_timer = INVALID_IDX_U8;
        actor->step = 5;
    case CROW_TAKEOFF_UP_STEP:
    case_5:
        if (--actor->action_timer == 0) {
            actor->step = actor->next_step;
        }
        if (actor_rand_u8() & 1) {
            s32 ax = actor->pos_x;
            s32 x = ((CrowTakeoffUpGameState *)g_game_state)->player_pos_x - ax;
            s32 az = actor->pos_z;
            actor_turn_toward_xz(actor, x, ((CrowTakeoffUpGameState *)g_game_state)->player_pos_z - az, CROW_TURN_SLOW);
        } else {
            actor_turn_toward_xz(actor, ((CrowTakeoffUpGameState *)g_game_state)->player_pos_x, ((CrowTakeoffUpGameState *)g_game_state)->player_pos_z, CROW_TURN_SLOW);
        }
        actor_apply_local_vel_yz(actor, 0, 0);
        if (actor->vel_x < CROW_VEL_X_MAX) {
            actor->vel_x++;
        }
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            crow_set_substate((CrowActor *)actor, 4);
        }
        break;
    }
}

void crow_takeoff_drop_check(void) {
}

void crow_takeoff_drop_update(CrowTakeoffDropActor *actor, s32 anim_a, s32 anim_b) {
    switch (actor->step) {
    case CROW_TAKEOFF_DROP_INIT:
        actor->attr_flags &= ~CROW_ATTR_HIGH_PERCH;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, actor);
        }
        actor->anim_cmd = ((actor_rand_u8() & 7) << 16) + CROW_ANIM_TAKEOFF_DROP;
        actor->wall_hit_cnt = 0;
        actor->vel_x = (actor_rand_u8() & 7) + CROW_VEL_X_DROP_BASE;
        actor->action_timer = CROW_TAKEOFF_DROP_FRAMES;
        actor->vel_y = 0;
        actor->turn_step = 0;
        actor->next_step = 1;
        actor->step = 2;
        actor->crow_flags |= CROW_FLG_ALERTED;
        goto case_2;
    case CROW_TAKEOFF_DROP_DIVE:
        actor->flags &= ~BE_FLAG_DAMAGEABLE;
        actor->invuln_timer &= ~S8_SIGN_BIT;
        actor->vel_x = (actor_rand_u8() & 7) | CROW_VEL_X_DROP_DIVE;
        actor->vel_y = CROW_VEL_Y_CLIMB_1;
        actor->action_timer = INVALID_IDX_U8;
        actor->turn_step = CROW_TURN_SLOW;
        actor->step = 2;
    case CROW_TAKEOFF_DROP_STEP:
    case_2:
        actor_turn_toward_xz(actor, ((CrowTakeoffDropGameState *)g_game_state)->player_pos_x, ((CrowTakeoffDropGameState *)g_game_state)->player_pos_z, actor->turn_step);
        actor_apply_local_vel_yz(actor, 0, 0);
        if (actor->vel_x < CROW_VEL_X_MAX) {
            actor->vel_x++;
        }
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            actor->step = 3;
        }
        if (--actor->action_timer == INVALID_IDX_U8) {
            actor->step = actor->next_step;
        }
        break;
    case CROW_TAKEOFF_DROP_DONE:
        crow_set_substate((CrowActor *)actor, 4);
        break;
    }
}

void crow_fly_level_check(CrowActor *actor) {
    if (actor->dist_to_player >= CROW_DIST_CIRCLE_MIN) {
        if (actor_rand_u8() & 1) {
            crow_set_substate(actor, 7);
        } else {
            crow_set_substate(actor, 8);
        }
    }
    if (!(actor_rand_u8() & BIT_MASK_4)) {
        actor->phase_timer.s = actor_rand_u8() & BIT_MASK_6;
        if (((CrowFlyGameState *)g_game_state)->player_ground_y - CROW_ALT_LEVEL_TARGET < actor->pos_y.full) {
            crow_set_substate(actor, 5);
        } else {
            crow_set_substate(actor, 6);
        }
    }
    crow_check_wall_avoid(actor);
    if (((CrowFlyGameState *)g_game_state)->player_hp_state < 0 && actor->sub.f.alert_timer <= 0) {
        crow_check_player_dead_land(actor);
    } else {
        crow_check_attack_trigger((CrowAttackTriggerActor *)actor);
        crow_check_scatter_flag(actor);
    }
}

void crow_fly_level_update(CrowActor *actor, s32 anim_a, s32 anim_b) {
    s32 pad[2];

    switch (actor->routine.s.lo.b.r2) {
    case CROW_STEP_INIT:
        if (actor_rand_u8() & 1) {
            actor->anim_cmd.word = CROW_ANIM_FLY_GLIDE;
            actor->sub.f.next_step.u = 2;
        } else {
            actor->anim_cmd.word = CROW_ANIM_FLY_FLAP;
            if (!(actor_rand_u8() & 7)) {
                crow_spawn_feathers_fx((CrowFeatherFxActor *)actor, 1);
            }
            actor->sub.f.next_step.u = 3;
        }
        actor->sub.f.action_timer.u = actor_rand_u8() & BIT_MASK_5;
        actor->vel_y = 0;
        actor->routine.s.lo.b.r2 = 1;
    case CROW_STEP_RUN:
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, CROW_TURN_SLOW);
        actor_apply_local_vel_yz(actor, 0, 0);
        if (actor->vel_x.s < CROW_VEL_X_MAX) {
            actor->vel_x.s += actor->sub.f.next_step.u;
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        if (--actor->sub.f.action_timer.u == INVALID_IDX_U8) {
            actor->routine.s.lo.b.r2 = 0;
        }
        break;
    }
}

void crow_fly_climb_check(CrowClimbActor *actor) {
    if (actor->pos_y < ((CrowClimbGameState *)g_game_state)->player_ground_y - CROW_ALT_CLIMB_MAX) {
        crow_set_substate((CrowActor *)actor, 4);
    }
    if (--actor->phase_timer == -1) {
        crow_set_substate((CrowActor *)actor, 4);
    }
    crow_check_wall_avoid((CrowActor *)actor);
    if (((CrowClimbGameState *)g_game_state)->player_hp_state < 0 && actor->alert_timer <= 0) {
        crow_check_player_dead_land((CrowActor *)actor);
        return;
    }
    crow_check_attack_trigger((CrowAttackTriggerActor *)actor);
    crow_check_scatter_flag((CrowActor *)actor);
}

void crow_fly_climb_update(CrowActor *actor, s32 anim_a, s32 anim_b) {
    u8 timer;
    u8 step;

    step = actor->routine.s.lo.b.r2;
    switch (step) {
    case CROW_STEP_INIT:
        actor->anim_cmd.word = CROW_ANIM_FLY_FLAP;
        actor->vel_y = -CROW_VEL_Y_FLY_STEP;
        actor->sub.f.action_timer.u = 0U;
        actor->routine.s.lo.b.r2 = 1U;

    case CROW_STEP_RUN:
        timer = actor->sub.f.action_timer.u - 1;
        actor->sub.f.action_timer.u = timer;
        if (timer == INVALID_IDX_U8) {
            actor->sub.f.action_timer.u = 9U;
        }
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, CROW_TURN_SLOW);
        actor_apply_local_vel_yz(actor, 0, 0);
        if (actor->vel_x.s < CROW_VEL_X_MAX) {
            actor->vel_x.s = (s16) (actor->vel_x.u + 2);
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        return;
    }
}

void crow_fly_descend_check(CrowActor *actor) {
    if (((CrowFlyGameState *)g_game_state)->player_ground_y - CROW_ALT_DESCEND_MIN < actor->pos_y.full) {
        crow_set_substate(actor, 4);
    }
    if (--actor->phase_timer.s == -1) {
        crow_set_substate(actor, 4);
    }
    crow_check_wall_avoid(actor);
    if (((CrowFlyGameState *)g_game_state)->player_hp_state < 0 && actor->sub.f.alert_timer <= 0) {
        crow_check_player_dead_land(actor);
    } else {
        crow_check_attack_trigger((CrowAttackTriggerActor *)actor);
        crow_check_scatter_flag(actor);
    }
}

void crow_fly_descend_update(CrowActor *actor, s32 anim_a, s32 anim_b) {
    u8 timer;
    u8 step;

    step = actor->routine.s.lo.b.r2;
    switch (step) {
    case CROW_STEP_INIT:
        actor->anim_cmd.word = CROW_ANIM_FLY_GLIDE;
        actor->vel_y = CROW_VEL_Y_FLY_STEP;
        actor->sub.f.action_timer.u = 0U;
        actor->routine.s.lo.b.r2 = 1U;

    case CROW_STEP_RUN:
        timer = actor->sub.f.action_timer.u - 1;
        actor->sub.f.action_timer.u = timer;
        if (timer == INVALID_IDX_U8) {
            actor->sub.f.action_timer.u = CROW_FLY_DESCEND_TICKS_U;
        }
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, CROW_TURN_SLOW);
        actor_apply_local_vel_yz(actor, 0, 0);
        if (actor->vel_x.s < CROW_VEL_X_MAX) {
            actor->vel_x.s = (s16) (actor->vel_x.u + 1);
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        return;
    }
}

void crow_land_check(void) {
}

void crow_land_update(CrowLandActor *actor, s32 anim_a, s32 anim_b) {
    SVECTOR sv;

    switch (actor->routine.b.b2) {
    case CROW_LAND_APPROACH_INIT:
        actor->anim_cmd = CROW_ANIM_FLY_GLIDE;
        actor->vel_x = CROW_VEL_X_LAND;
        actor->vel_y = CROW_VEL_Y_LAND_DESCEND;
        actor->wall_hit_cnt = 0;
        actor->action_timer = 0;
        actor->routine.b.b2 = 1;
    case CROW_LAND_DESCEND:
        if (--actor->action_timer == INVALID_IDX_U8) {
            if (actor_rand_u8() & 1) {
                sndmgr_queue_actor_sfx(1, actor);
            }
            actor->action_timer = CROW_LAND_FLAP_SFX_TICKS;
        }
        sv.vx = actor->pos_x;
        sv.vy = actor->pos_y;
        sv.vz = actor->pos_z;
        actor_apply_local_vel_yz(actor, 0, 0);
        {
            s32 y = actor->ground_y - CROW_GROUND_CLEARANCE;
            if (actor->pos_y - y >= -CROW_ALT_LAND_FLARE_DELTA) {
                actor->routine.b.b2 = 2;
            }
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        break;
    case CROW_LAND_FLARE_INIT:
        actor->anim_cmd = CROW_ANIM_HOP_LAND;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, actor);
        }
        actor->vel_x = CROW_VEL_X_LAND;
        actor->vel_y = CROW_VEL_Y_LAND_FLARE;
        actor->action_timer = CROW_LAND_FLARE_TICKS;
        actor->next_step = 3;
        actor->routine.b.b2 = 5;
        goto lbl_5;
    case CROW_LAND_FLARE_MID:
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, actor);
        }
        actor->action_timer = 5;
        actor->next_step = 4;
        actor->routine.b.b2 = 5;
        goto lbl_5;
    case CROW_LAND_TOUCHDOWN:
        actor->vel_x = CROW_VEL_X_SETTLE;
        actor->action_timer = INVALID_IDX_U8;
        actor->vel_y = 0;
        actor->routine.b.b2 = 5;
        actor->pos_y = actor->ground_y - CROW_GROUND_CLEARANCE;
    case CROW_LAND_FLARE_STEP:
    lbl_5:
        if (--actor->action_timer == 0) {
            actor->routine.b.b2 = actor->next_step;
        }
        sv.vx = actor->pos_x;
        sv.vy = actor->pos_y;
        sv.vz = actor->pos_z;
        actor_apply_local_vel_yz(actor, 0, 0);
        if (actor->pos_y > actor->ground_y - CROW_GROUND_CLEARANCE) {
            actor->pos_y = actor->ground_y - CROW_GROUND_CLEARANCE;
        }
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            actor->vel_x = CROW_VEL_X_SETTLE;
            actor->routine.b.b2 = 6;
            actor->anim_cmd = CROW_ANIM_LAND_SETTLE;
        }
        break;
    case CROW_LAND_SETTLE_TURN:
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, CROW_TURN_MED);
        actor_apply_local_vel_yz(actor, 0, 0);
        actor->pos_y = actor->ground_y - CROW_GROUND_CLEARANCE;
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            if (((CrowLandGameState *)g_game_state)->player_hp_state < 0 && actor->alert_timer <= 0) {
                crow_set_substate((CrowActor *)actor, 0);
            } else {
                actor->phase_timer = (actor_rand_u8() & BYTE_MASK) * 2;
                crow_set_substate((CrowActor *)actor, 2);
            }
        }
        break;
    }
}

void crow_circle_check(CrowActor *actor) {
    crow_check_scatter_flag(actor);
}

void crow_circle_update(CrowActor *actor, s32 anim_a, s32 anim_b) {
    s32 pad[2];
    s32 done;
    s8 turn_timer;
    s8 action_timer;
    CrowSubFields *sub_fields;

    switch (actor->routine.s.lo.b.r2) {
    case CROW_STEP_INIT:
        if (!(actor_rand_u8() & 7)) {
            crow_spawn_feathers_fx((CrowFeatherFxActor *)actor, 1);
        }
        actor->anim_cmd.word = CROW_ANIM_FLY_FLAP;
        actor->sub.f.action_timer.u = (u8) (actor_rand_u8() & BIT_MASK_6);
        actor->sub.f.turn_step.u = 0U;
        actor->sub.f.wall_hit_cnt.s = 0;
        actor->vel_y = 0;
        actor->routine.s.lo.b.r2 = 1U;
    case CROW_STEP_RUN:
        sub_fields = &actor->sub.f;
        turn_timer = actor->sub.f.turn_step.u - 1;
        sub_fields->turn_step.s = turn_timer;
        if ((turn_timer & BYTE_MASK) == INVALID_IDX_U8) {
            actor->sub.f.turn_step.u = CROW_FLAP_SFX_INTERVAL_U;
        }
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, CROW_TURN_MED);
        done = 0;
        actor->rot_y.u = (u16) (actor->rot_y.u + actor->sub.f.next_step.s);
        actor_apply_local_vel_yz(actor, 0, 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        if ((actor_calc_turn_step_xz(actor, actor->target_x, actor->target_z, CROW_TURN_MED) == 0) || (action_timer = actor->sub.f.action_timer.u - 1, sub_fields->action_timer.s = action_timer, ((action_timer & BYTE_MASK) == INVALID_IDX_U8))) {
            done = 1;
        }
        if (done != 0) {
            crow_set_substate(actor, 4);
        }
        break;
    }
}

void crow_recover_perch_check(void) {
}

void crow_recover_perch_update(CrowActor *actor, s32 anim_a, s32 anim_b) {
    u8 step;

    step = actor->routine.s.lo.b.r2;
    switch (step) {
    case CROW_STEP_INIT:
        actor->anim_cmd.word = CROW_ANIM_LAND_SETTLE;
        actor->routine.s.lo.b.r2 = 1U;

    case CROW_STEP_RUN:
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, CROW_TURN_MED);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            actor->phase_timer.s = (s16) (actor_rand_u8() & BIT_MASK_4);
            crow_set_substate(actor, 0);
        }
        return;
    }
}

void crow_wall_stun_check(void) {
}

void crow_wall_stun_update(CrowActor *actor, s32 anim_a, s32 anim_b) {
    SVECTOR pos_sv;
    s32 tmp;

    switch (actor->routine.s.lo.b.r2) {
    case CROW_STUN_INIT:
        sndmgr_queue_actor_sfx(3, actor);
        actor->anim_cmd.word = CROW_ANIM_STUN_AIR;
        actor->vel_y = 0;
        actor->vel_x.s = 0;
        actor->sub.f.swoop_target_y = 0;
        actor->sub.f.wall_hit_cnt.s = 0;
        actor->routine.s.lo.b.r2 = 1;
    case CROW_STUN_AIR_ANIM:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            actor->routine.s.lo.b.r2 = 2;
        }
    case CROW_STUN_FALL:
        actor->sub.f.swoop_target_y += CROW_VEL_Y_GRAVITY;
        actor->pos_y.full += actor->sub.f.swoop_target_y;
        pos_sv.vx = actor->pos_x.half.lo.s;
        pos_sv.vy = actor->pos_y.half.lo.s;
        pos_sv.vz = actor->pos_z.half.lo.s;
        tmp = actor->ground_y - CROW_GROUND_CLEARANCE;
        if (tmp < actor->pos_y.full) {
            sndmgr_queue_actor_sfx(5, actor);
            actor->pos_y.full = tmp;
            actor->anim_cmd.word = CROW_ANIM_GROUND_DAZE;
            actor->sub.f.action_timer.u = actor_rand_u8() & BIT_MASK_4;
            actor->rot_z = 0;
            actor->routine.s.lo.b.r2 = 3;
        }
        break;
    case CROW_STUN_GROUND_DAZE:
        if (--actor->sub.f.action_timer.u == INVALID_IDX_U8) {
            actor->routine.s.lo.b.r2 = 4;
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        actor->anim_cmd.bytes.frame -= 1;
        break;
    case CROW_STUN_RECOVER:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            crow_set_state(actor, RE2_ROUTINE_MOVE, 9);
        }
        break;
    }
}

void crow_swoop_shove_check(CrowActor *actor) {
    if ((actor_calc_turn_step_xz(actor, ((CrowSwoopCheckGameState *)g_game_state)->player_pos_x, ((CrowSwoopCheckGameState *)g_game_state)->player_pos_z, CROW_TURN_MED) != 0) || !(actor->sub.f.crow_flags & CROW_FLG_LOS_CLEAR)) {
        crow_set_substate(actor, 4);
    }
    crow_check_scatter_flag(actor);
}

void crow_swoop_shove_update(CrowSwoopShoveActor *actor, s32 anim_a, s32 anim_b) {
    switch (actor->step) {
    case CROW_STEP_INIT:
        actor->anim_cmd = CROW_ANIM_FLY_FLAP;
        {
            s16 t = ((CrowSwoopShoveGameState *)g_game_state)->player_ground_y - CROW_ALT_SHOVE_TARGET;
            s32 d = t - actor->pos_y;
            do { actor->swoop_target_y = t; } while (0);
            if (d < 0) {
                actor->next_step = 0;
            } else {
                actor->next_step = 1;
            }
        }
        actor->vel_y = 0;
        actor->action_timer = 0;
        actor->step = 1;
    case CROW_STEP_RUN:
        if (--actor->action_timer == INVALID_IDX_U8) {
            sndmgr_queue_actor_sfx(1, actor);
            actor->turn_step = CROW_FLAP_SFX_INTERVAL;
        }
        actor_turn_toward_xz(actor, ((CrowSwoopShoveGameState *)g_game_state)->player_pos_x, ((CrowSwoopShoveGameState *)g_game_state)->player_pos_z, CROW_TURN_MED);
        if (actor->vel_x < CROW_VEL_X_MAX) {
            actor->vel_x += 5;
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        if (actor->next_step == 0) {
            if (actor->pos_y > actor->swoop_target_y) {
                actor->pos_y -= CROW_VEL_Y_FLY_STEP;
            }
        } else {
            if (actor->pos_y < actor->swoop_target_y) {
                actor->pos_y += CROW_VEL_Y_FLY_STEP;
            }
        }
        if (actor->col_slot == 0) {
            s32 c0 = actor->swoop_target_y;
            if (c0 - actor->pos_y > -CROW_ALT_SHOVE_TOL && c0 - actor->pos_y < CROW_ALT_SHOVE_TOL) {
                if (actor->vel_x >= CROW_VEL_X_IMPACT_MIN) {
                    crow_set_substate((CrowActor *)actor, CROW_AI_SWOOP_IMPACT);
                    return;
                }
                actor->roam_timer = actor_rand_u8() & BIT_MASK_7;
                actor->roam_zone_id = blk_path_pick_random_zone();
                crow_set_substate((CrowActor *)actor, 8);
                return;
            }
            if ((F5_PTR_ADDR(actor) << 1) & 1U) {
                c0 = actor->swoop_target_y;
                actor->swoop_target_y = c0;
            }
        } else {
            actor_apply_local_vel_yz(actor, 0, 0);
        }
        break;
    }
}

void crow_swoop_impact_check(CrowActor *actor) {
    crow_check_scatter_flag(actor);
}

void crow_swoop_impact_update(CrowSwoopImpactActor *actor, s32 anim_a, s32 anim_b) {
    CrowImpactVec3s sv;
    s32 y;

    switch (actor->step) {
    case CROW_STUN_INIT:
        if ((u8)actor_same_facing_hemi(actor, ((CrowSwoopImpactActor *)g_player_actor)) != 0) {
            crow_set_state((CrowActor *)g_player_actor, RE2_ROUTINE_DAMAGE, 1);
        } else {
            crow_set_state((CrowActor *)g_player_actor, RE2_ROUTINE_DAMAGE, 0);
        }
        pad_rumble_add_small(4, 0);
        pad_rumble_add_large(CROW_RUMBLE_IMPACT_DUR, CROW_RUMBLE_POWER, 0);
        sndmgr_queue_actor_sfx(4, actor);
        actor->anim_cmd.w = CROW_ANIM_STUN_AIR;
        actor->vel_y = 0;
        actor->vel_x = 0;
        actor->player_bump_cnt = 0;
        actor->swoop_target_y = 0;
        actor->step = 1;
    case CROW_STUN_AIR_ANIM:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            actor->step = 2;
        }
    case CROW_STUN_FALL:
        actor->swoop_target_y += CROW_VEL_Y_GRAVITY;
        actor->pos_y += actor->swoop_target_y;
        sv.vx = actor->pos_x_lo;
        sv.vy = (u16)(actor->pos_y & HALFWORD_MASK);
        sv.vz = actor->pos_z_lo;
        y = actor->ground_y - CROW_GROUND_CLEARANCE;
        if (y < actor->pos_y) {
            sndmgr_queue_actor_sfx(5, actor);
            actor->pos_y = y;
            actor->anim_cmd.w = CROW_ANIM_GROUND_DAZE;
            actor->action_timer = actor_rand_u8() & BIT_MASK_4;
            actor->step = 3;
        }
        break;
    case CROW_STUN_GROUND_DAZE:
        if (--actor->action_timer == INVALID_IDX_U8) {
            actor->step = 4;
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        actor->anim_cmd.b.b1--;
        break;
    case CROW_STUN_RECOVER:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            if (actor_calc_turn_step_xz(actor, actor->target_x, actor->target_z, ANGLE_90) == 0) {
                crow_set_substate((CrowActor *)actor, 9);
            } else {
                actor->phase_timer = actor_rand_u8() & BIT_MASK_4;
                crow_set_substate((CrowActor *)actor, 0);
            }
        }
        break;
    }
}

void crow_swoop_peck_check(CrowActor *actor) {
    if ((actor_calc_turn_step_xz(actor, ((CrowPeckCheckGameState *)g_game_state)->player_pos_x, ((CrowPeckCheckGameState *)g_game_state)->player_pos_z, CROW_TURN_CONE_PECK) != 0) || !(actor->sub.f.crow_flags & CROW_FLG_LOS_CLEAR)) {
        crow_set_collision_radius(actor, CROW_COL_RADIUS_STD);
        crow_set_substate(actor, 4);
    }
    crow_check_scatter_flag(actor);
}

void crow_swoop_peck_update(CrowSwoopPeckActor *actor, s32 anim_a, s32 anim_b) {
    s32 d;

    switch (actor->step) {
    case CROW_STEP_INIT:
        actor->anim_cmd = CROW_ANIM_FLY_FLAP;
        actor->swoop_target_y = ((CrowSwoopPeckGameState *)g_game_state)->player_ground_y - ((((CrowSwoopPeckGameState *)g_game_state)->event_flags >= 0) ? CROW_ALT_PECK_STAND : CROW_ALT_SHOVE_TARGET);
        if (actor->swoop_target_y - actor->pos_y < 0) {
            actor->next_step = 0;
        } else {
            actor->next_step = 1;
        }
        actor->vel_x = 0;
        actor->vel_y = 0;
        actor->vel_z = 0;
        actor->rot_x = 0;
        actor->rot_z = 0;
        actor->action_timer = 0;
        actor->step = 1;
    case CROW_STEP_RUN:
        if (--actor->action_timer == INVALID_IDX_U8) {
            sndmgr_queue_actor_sfx(1, actor);
            actor->turn_step = CROW_FLAP_SFX_INTERVAL;
        }
        if (actor->crow_flags & CROW_FLG_ATTACK_LOCK) {
            actor_turn_toward_xz(actor, ((CrowSwoopPeckGameState *)g_game_state)->player_pos_x, ((CrowSwoopPeckGameState *)g_game_state)->player_pos_z, CROW_TURN_MED);
            if (actor->vel_x < CROW_VEL_X_MAX) {
                actor->vel_x += 4;
            }
        } else {
            actor_turn_toward_xz(actor, ((CrowSwoopPeckGameState *)g_game_state)->player_pos_x, ((CrowSwoopPeckGameState *)g_game_state)->player_pos_z, CROW_TURN_FAST);
            if (actor->vel_x < CROW_VEL_X_MAX) {
                actor->vel_x += CROW_SWOOP_PECK_ACCEL;
            }
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        d = actor->swoop_target_y - actor->pos_y;
        if (d < -CROW_VEL_Y_PECK_SEEK || d > CROW_VEL_Y_PECK_SEEK) {
            if (d < -CROW_VEL_Y_PECK_SEEK) {
                actor->pos_y -= CROW_VEL_Y_PECK_SEEK;
            } else if (d > CROW_VEL_Y_PECK_SEEK) {
                actor->pos_y += CROW_VEL_Y_PECK_SEEK;
            }
        }
        if (actor->dist_to_player < CROW_DIST_CLOSE_COL) {
            crow_set_collision_radius((CrowActor *)actor, CROW_COL_RADIUS_SMALL);
        }
        if (actor->dist_to_player < CROW_DIST_PECK_START) {
            d = actor->swoop_target_y;
            if (d - actor->pos_y > -CROW_ALT_PECK_TOL && d - actor->pos_y < CROW_ALT_PECK_TOL) {
                crow_set_substate((CrowActor *)actor, CROW_AI_PECK_ATTACK);
            }
        } else {
            actor_apply_local_vel_yz(actor, 0, 0);
        }
        break;
    }
}

void crow_peck_attack_check(CrowActor *actor) {
    crow_check_scatter_flag(actor);
}

void crow_peck_attack_update(CrowPeckAttackActor *actor, s32 anim_a, s32 anim_b) {
    CrowPeckVec3s pos;
    s32 r;

    if (((CrowPeckGameState *)g_game_state)->player_block.player_hp_state <= 0) {
        actor->peck_state[0] = 0;
    } else {
        actor->peck_state[0] = 1;
    }

    switch (actor->step) {
    case CROW_PECK_ATTACH_INIT:
        if (((CrowPeckGameState *)g_game_state)->player_block.player_hp_state < 0) {
            goto case_5;
        }
        actor->vel_x = 0;
        actor->vel_y = 0;
        actor->vel_z = 0;
        actor->rot_x = 0;
        actor->rot_z = 0;
        if (actor->crow_flags & CROW_FLG_ATTACK_LOCK) {
            crow_alert_flock(CROW_FLG_FLOCK_JOIN);
            crow_alert_flock(CROW_FLG_NO_ROAM);
            crow_set_state((CrowActor *)g_player_actor, RE2_ROUTINE_EVENT, 0);
            F5_PTR_SET(((CrowPeckGameState *)g_game_state)->player_block.player_grabber_actor, void, actor);
            ((CrowPeckGameState *)g_game_state)->player_block.player_grapple_anim_a = actor->grapple_anim_a;
            ((CrowPeckGameState *)g_game_state)->player_block.player_grapple_anim_b = actor->grapple_anim_b;
        }
        actor->pos_y.full = actor->swoop_target_y;
        actor_turn_toward_xz(actor, ((CrowPeckGameState *)g_game_state)->player_block.player_pos_x, ((CrowPeckGameState *)g_game_state)->player_block.player_pos_z, ANGLE_180);
        actor->anim_cmd = CROW_ANIM_PECK;
        actor->peck_state[1] = CROW_PECK_STRUGGLE_INIT;
        actor->vel_x = CROW_VEL_X_MAX;
        actor->peck_state[2] = 0;
        actor->step = 1;
    case CROW_PECK_STRIKE:
        if (actor->crow_flags & CROW_FLG_ATTACK_LOCK) {
            pad_rumble_add_small(6, 0);
            pad_rumble_add_large(4, CROW_RUMBLE_POWER, 1);
            pos.vx = actor->pos_x_lo;
            pos.vy = actor->pos_y.half.lo + CROW_PECK_BLOOD_OFS_Y;
            pos.vz = actor->pos_z_lo;
            esp_spawn_basic(CROW_ESP_PECK_BLOOD, actor->rot_y, &k_gte_identity_mtx, &pos);
            if (!(actor_rand_u8() & 3)) {
                crow_spawn_feathers_fx((CrowFeatherFxActor *)actor, 1);
            }
            sndmgr_queue_actor_sfx(2, actor);
            r = pl_apply_damage(5, actor->peck_state[0]);
            if (r == 1) {
                goto case_5;
            }
            if (r == 2) {
                crow_alert_flock(CROW_FLG_PLAYER_DEAD);
                goto case_5;
            }
        } else {
            if (!(actor_rand_u8() & 7)) {
                crow_spawn_feathers_fx((CrowFeatherFxActor *)actor, 1);
            }
        }
        actor->peck_state[3] = 4;
        actor->step = 2;
    case CROW_PECK_HOLD:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        {
            s32 n = actor_check_struggle_input();
            actor->peck_state[1]--;
            actor->peck_state[1] -= n * 3;
        }
        if ((s8)actor->peck_state[1] < 0) {
            goto case_5;
        }
        {
            u8 *p = actor->peck_state;
            if ((p[3] = actor->peck_state[3] - 1) == INVALID_IDX_U8) {
                actor->swoop_target_y = CROW_VEL_Y_PECK_BOUNCE;
                actor->peck_state[3] = p[2] = (actor_rand_u8() & 7) + 2;
                actor->step = 3;
            }
        }
        break;
    case CROW_PECK_RISE:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        {
            s32 n = actor_check_struggle_input();
            actor->peck_state[1]--;
            actor->peck_state[1] -= n * 3;
        }
        if ((s8)actor->peck_state[1] < 0) {
            goto case_5;
        }
        actor->pos_y.full -= actor->swoop_target_y;
        actor->swoop_target_y -= CROW_PECK_BOB_ACCEL;
        if (--actor->peck_state[2] == INVALID_IDX_U8) {
            actor->step = 4;
        }
        break;
    case CROW_PECK_DIP:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        {
            s32 n = actor_check_struggle_input();
            actor->peck_state[1]--;
            actor->peck_state[1] -= n * 3;
        }
        if ((s8)actor->peck_state[1] < 0) {
            goto case_5;
        }
        actor->swoop_target_y += CROW_PECK_BOB_ACCEL;
        actor->pos_y.full += actor->swoop_target_y;
        if (--actor->peck_state[3] == INVALID_IDX_U8) {
            actor->anim_cmd = CROW_ANIM_PECK;
            actor->step = 1;
            actor->peck_state[2] = 7;
        }
        break;
    case CROW_PECK_RELEASE:
    case_5:
        actor->roam_timer = actor_rand_u8() & BIT_MASK_7;
        actor->roam_zone_id = blk_path_pick_random_zone();
        crow_set_substate((CrowActor *)actor, 4);
        if (actor->crow_flags & CROW_FLG_ATTACK_LOCK) {
            crow_set_collision_radius((CrowActor *)actor, CROW_COL_RADIUS_STD);
            crow_alert_flock(CROW_FLG_SCATTER);
            ((CrowPeckGameState *)g_game_state)->player_block.player_routine_2 = 3;
        }
        break;
    }
}

s32 crow_damage_dispatch(CrowActor *actor, s32 anim_a, s32 anim_b) {
    blk_path_update_enemy_route(actor, &g_player_pos, 0, 0);
    return F5_FPTR_LOAD(&(&k_crow_damage_state_tbl)[actor->routine.s.r1.u], CrowStateExecFn)((s32)F5_PTR_ADDR(actor), anim_a, anim_b);
}

void crow_damage_fall(CrowDamageFallActor *actor, s32 anim_a, s32 anim_b) {
    CrowVec3s sv;
    s32 tmp;

    switch (actor->step) {
    case CROW_DMG_FALL_INIT:
        sndmgr_queue_actor_sfx(3, actor);
        actor->anim_cmd.word = CROW_ANIM_STUN_AIR;
        actor->vel_y = 0;
        actor->vel_x = 0;
        actor->sub.wall_cnt = 0;
        actor->sub.fall_vel_y = 0;
        tmp = (s16)actor_atan2_xz(((CrowDamageFallGameState *)g_game_state)->player_pos_x, ((CrowDamageFallGameState *)g_game_state)->player_pos_z, actor->pos_x, actor->pos_z);
        actor->sub.knock_yaw = tmp - actor->rot_y;
        F5_PTR_GET(((CrowDamageFallGameState *)g_game_state)->player_actor, CrowDamageFallActor)->vel_x = CROW_VEL_X_TAKEOFF_BASE;
        if (actor_rand_u8() & 1) {
            actor->sub.roll_vel = CROW_ROLL_VEL;
        } else {
            actor->sub.roll_vel = -CROW_ROLL_VEL;
        }
        crow_spawn_blood_fx((CrowBloodFxActor *)actor);
        crow_spawn_feathers_fx((CrowFeatherFxActor *)actor, (actor_rand_u8() & 1) | 2);
        actor->sub.feather_cnt_a = 3;
        actor->sub.feather_cnt_b = 3;
        actor->step = 1;
    case CROW_DMG_FALL_AIR_ANIM:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            actor->step = 2;
        }
    case CROW_DMG_FALL_DROP:
        {
            CrowDamageSubState *p = &actor->sub;
            s8 t;
            t = actor->sub.feather_cnt_a - 1;
            p->feather_cnt_a = t;
            if ((t & BYTE_MASK) == INVALID_IDX_U8) {
                crow_spawn_feathers_fx((CrowFeatherFxActor *)actor, 1);
            }
            t = actor->sub.feather_cnt_b - 1;
            p->feather_cnt_b = t;
            if ((t & BYTE_MASK) == INVALID_IDX_U8) {
                crow_spawn_feathers_fx((CrowFeatherFxActor *)actor, 1);
            }
        }
        actor->sub.fall_vel_y += CROW_VEL_Y_GRAVITY;
        actor->pos_y += actor->sub.fall_vel_y;
        actor_apply_local_vel_xz(F5_PTR_GET(((CrowDamageFallGameState *)g_game_state)->player_actor, CrowDamageFallActor), actor->sub.knock_yaw);
        if (actor->sub.roll_vel < 0) {
            if (actor->rot_z >= -CROW_ROLL_MIN_NEG) {
                actor->rot_z += actor->sub.roll_vel;
            }
        } else {
            if (actor->rot_z < ANGLE_180) {
                actor->rot_z += actor->sub.roll_vel;
            }
        }
        sv.x = actor->pos_x;
        sv.y = actor->pos_y;
        sv.z = actor->pos_z;
        tmp = actor->ground_y - CROW_GROUND_CLEARANCE;
        if (tmp < actor->pos_y) {
            sndmgr_queue_actor_sfx(5, actor);
            actor->pos_y = tmp;
            actor->anim_cmd.word = CROW_ANIM_GROUND_DAZE;
            actor->sub.feather_cnt_a = actor_rand_u8() & BIT_MASK_4;
            actor->rot_z = 0;
            if (actor->hp < 0) {
                actor->sub.feather_cnt_a = CROW_CORPSE_SETTLE_FRAMES;
                actor_set_defeated_flag(actor);
                actor->step = 5;
            } else {
                actor->step = 3;
            }
        }
        break;
    case CROW_DMG_FALL_GROUND_DAZE:
        if (--actor->sub.feather_cnt_a == INVALID_IDX_U8) {
            actor->step = 4;
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        actor->anim_cmd.b.frame--;
        break;
    case CROW_DMG_FALL_RECOVER:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            if (actor_calc_turn_step_xz(actor, actor->target_x, actor->target_z, ANGLE_90) != 0) {
                crow_set_state((CrowActor *)actor, RE2_ROUTINE_MOVE, 9);
            } else {
                actor->phase_timer = actor_rand_u8() & BIT_MASK_4;
                crow_set_state((CrowActor *)actor, RE2_ROUTINE_MOVE, 0);
            }
        }
        break;
    case CROW_DMG_FALL_DIE:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        if (--actor->sub.feather_cnt_a == INVALID_IDX_U8) {
            crow_set_state((CrowActor *)actor, RE2_ROUTINE_SPECIAL, 0);
        }
        break;
    }
}

void crow_die_gib_burst(CrowGibBurstActor *actor) {
    s32 pad[2];
    s32 ang;
    u32 r;

    actor->vel_y = 0;
    ang = actor_atan2_xz(((CrowGibBurstGameState *)g_game_state)->player_pos_x_lo, ((CrowGibBurstGameState *)g_game_state)->player_pos_z_lo, actor->pos_x_lo, actor->pos_z_lo);
    r = (u8)actor_rand_u8();
    crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[0], ang);
    if (r & 1) {
        crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[1], ang);
        crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[2], ang);
    } else {
        crow_scatter_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[1], ang);
        crow_scatter_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[2], ang);
    }
    if (r & 2) {
        crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[3], ang);
        crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[4], ang);
        crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[5], ang);
    } else {
        crow_scatter_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[3], ang);
        crow_scatter_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[4], ang);
        crow_scatter_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[5], ang);
    }
    if (r & 4) {
        crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[6], ang);
        crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[7], ang);
        crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[8], ang);
    } else {
        crow_scatter_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[6], ang);
        crow_scatter_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[7], ang);
        crow_scatter_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[8], ang);
    }
    crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[9], ang);
    crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[10], ang);
    if (r & 8) {
        crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[11], ang);
    } else {
        crow_scatter_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[11], ang);
    }
    if (r & CROW_GIB_PART12_RAND_BIT) {
        crow_detach_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[12], ang);
    } else {
        crow_scatter_part_gib((CrowPart *)&F5_PTR_GET(actor->parts, CrowBodyPartSlot)[12], ang);
    }
    crow_spawn_blood_fx((CrowBloodFxActor *)actor);
    crow_spawn_blood_fx((CrowBloodFxActor *)actor);
    crow_spawn_blood_fx((CrowBloodFxActor *)actor);
    crow_spawn_feathers_fx((CrowFeatherFxActor *)actor, (actor_rand_u8() & 3) | 8);
    actor_set_defeated_flag(actor);
    crow_set_state((CrowActor *)actor, RE2_ROUTINE_SPECIAL, 1);
}

void crow_detach_part_gib(CrowPart *part, s32 knock_yaw) {
    if (((CrowDetachGibGameState *)g_game_state)->gore_config_flg & 8) {
        part->flags |= CROW_GIB_DETACH_FLAGS;
    } else {
        part->flags = 0;
    }
    part->spring_vel_x = CROW_GIB_DETACH_VEL_X;
    part->spring_vel_y = CROW_GIB_DETACH_VEL_Y;
    part->spring_rot_x = (s16) knock_yaw;
    part->spring_limit_x = 0;
    part->spring_rot_y = 0;
    part->spring_gravity = -CROW_GIB_DETACH_GRAV;
    part->tint_rgb = CROW_GIB_TINT_RGB;
}

void crow_scatter_part_gib(CrowPart *part, s32 knock_yaw) {
    if (((CrowScatterGibGameState *)g_game_state)->gore_config_flg & 8) {
        part->flags |= CROW_GIB_SCATTER_FLAGS;
    } else {
        part->flags = 0;
    }
    part->scatter_yaw = (s16) (knock_yaw + ((actor_rand_u8() & BYTE_MASK) * 4));
    part->gib_angle = 0;
    part->scatter_vel_y = (s16) ((actor_rand_u8() & BIT_MASK_7) + CROW_GIB_SCATTER_VEL_BASE);
    part->scatter_pitch = 0;
    part->bounce_timer = CROW_GIB_SCATTER_BOUNCE;
    part->scatter_vel_z = 0;
    part->scatter_spin = (s16) ((actor_rand_u8() & BYTE_MASK) * CROW_RAND_ANGLE_SCALE);
    part->scatter_roll = 0;
}

void crow_die_spiral_fall(CrowSpiralFallActor *actor, s32 anim_a, s32 anim_b) {
    s32 pad[2];
    s32 y;

    switch (actor->step) {
    case CROW_SPIRAL_INIT:
        actor_set_defeated_flag(actor);
        sndmgr_queue_actor_sfx(3, actor);
        crow_set_collision_radius((CrowActor *)actor, CROW_COL_RADIUS_SMALL);
        actor->hp = -1;
        crow_spawn_blood_fx((CrowBloodFxActor *)actor);
        crow_spawn_feathers_fx((CrowFeatherFxActor *)actor, (actor_rand_u8() & 3) + 3);
        actor->anim_cmd.w = CROW_ANIM_STUN_AIR;
        actor->step = 1;
        actor->vel_x >>= 1;
        actor->vel_z >>= 1;
    case CROW_SPIRAL_AIR_ANIM:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            actor->step = 2;
        }
    case CROW_SPIRAL_DROP:
        actor->pos_x += actor->vel_x;
        actor->pos_y += actor->vel_y;
        actor->pos_z += actor->vel_z;
        actor->vel_y += CROW_VEL_Y_GRAVITY;
        y = actor->ground_y - CROW_GROUND_CLEARANCE;
        if (y < actor->pos_y) {
            actor->action_timer = 8;
            actor->pos_y = y;
            actor->rot_z = 0;
            actor->step = 3;
        }
        if (actor->move_flags & 1) {
            if (actor->flags & CROW_ATTR_EVENT_START) {
                actor->rot_x = ((actor_rand_u8() & 1) << 11) + ANGLE_90;
                actor->rot_y = (actor_rand_u8() & BYTE_MASK) * CROW_RAND_ANGLE_SCALE;
                actor->rot_z = 0;
            } else {
                actor->rot_z = ((actor_rand_u8() & 1) << 11) + ANGLE_90;
                actor->rot_x = (actor_rand_u8() & BYTE_MASK) * CROW_RAND_ANGLE_SCALE;
                actor->rot_y = 0;
            }
            actor->anim_cmd.w = CROW_ANIM_WALL_DIE;
            actor->anim_cmd.b.b1 = 3;
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
            crow_set_state((CrowActor *)actor, RE2_ROUTINE_SPECIAL, 2);
        }
        break;
    case CROW_SPIRAL_SLIDE:
        actor->pos_x += actor->vel_x;
        actor->pos_z += actor->vel_z;
        actor->vel_x >>= 1;
        actor->vel_z >>= 1;
        if (--actor->action_timer == INVALID_IDX_U8) {
            actor->anim_cmd.w = CROW_ANIM_GROUND_DAZE;
            actor->action_timer = CROW_CORPSE_SETTLE_FRAMES;
            actor->step = 4;
        }
        break;
    case CROW_SPIRAL_SETTLE:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        if (--actor->action_timer == INVALID_IDX_U8) {
            crow_set_state((CrowActor *)actor, RE2_ROUTINE_SPECIAL, 0);
        }
        break;
    case CROW_SPIRAL_DONE:
        break;
    }
}

void crow_die_blast_throw(CrowBlastThrowActor *actor, s32 anim_a, s32 anim_b) {
    s32 pad[2];
    s32 y;

    switch (actor->step) {
    case CROW_BLAST_INIT:
        actor_set_defeated_flag(actor);
        sndmgr_queue_actor_sfx(3, actor);
        crow_set_collision_radius((CrowActor *)actor, CROW_COL_RADIUS_BLAST);
        actor->hp = -1;
        crow_spawn_blood_fx((CrowBloodFxActor *)actor);
        crow_spawn_feathers_fx((CrowFeatherFxActor *)actor, (actor_rand_u8() & 3) + 5);
        {
            u16 ang = ((CrowBlastThrowGameState *)g_game_state)->player_rot_y;
            actor->vel_x = CROW_VEL_X_BLAST;
            actor->anim_cmd = CROW_ANIM_STUN_AIR;
            actor->step = 1;
            actor->rot_y = ang;
        }
    case CROW_BLAST_LAUNCH_ANIM:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            actor->step = 2;
        }
    case CROW_BLAST_FLY:
        actor_apply_local_vel_xz(actor, 0);
        actor->pos_y += actor->vel_y;
        actor->vel_y += CROW_VEL_Y_GRAVITY;
        y = actor->ground_y - CROW_GROUND_CLEARANCE;
        if (y < actor->pos_y) {
            sndmgr_queue_actor_sfx(5, actor);
            actor->action_timer = CROW_BLAST_SLIDE_FRAMES;
            actor->pos_y = y;
            actor->vel_y = 0;
            actor->step = 3;
        }
        if (actor->move_flags & 1) {
            sndmgr_queue_actor_sfx(3, actor);
            crow_spawn_blood_fx((CrowBloodFxActor *)actor);
            actor->vel_x = CROW_VEL_X_WALL_BOUNCE;
            actor->vel_y = 0;
            actor->step = 4;
            actor->rot_y += ANGLE_180;
        }
        break;
    case CROW_BLAST_SLIDE:
        actor_apply_local_vel_xz(actor, 0);
        actor->vel_x >>= 1;
        if (--actor->action_timer == INVALID_IDX_U8) {
            crow_set_state((CrowActor *)actor, RE2_ROUTINE_SPECIAL, 3);
        }
        break;
    case CROW_BLAST_WALL_DROP:
        actor->pos_y += actor->vel_y;
        actor->vel_y += CROW_VEL_Y_GRAVITY;
        actor_apply_local_vel_xz(actor, 0);
        y = actor->ground_y - CROW_GROUND_CLEARANCE;
        if (y < actor->pos_y) {
            crow_set_collision_radius((CrowActor *)actor, CROW_COL_RADIUS_STD);
            sndmgr_queue_actor_sfx(5, actor);
            actor->pos_y = y;
            actor->vel_y = 0;
            crow_set_state((CrowActor *)actor, RE2_ROUTINE_SPECIAL, 3);
        }
        break;
    }
}

void crow_unused_stub(void) {
}

s32 crow_event_dispatch(CrowActor *actor, s32 anim_a, s32 anim_b) {
    blk_path_update_enemy_route(actor, &g_player_pos, 0, 0);
    return F5_FPTR_LOAD(&(&k_crow_event_state_tbl)[actor->routine.s.r1.u], CrowStateExecFn)((s32)F5_PTR_ADDR(actor), anim_a, anim_b);
}

void crow_event_wait_trigger(CrowActor *actor, s32 anim_a, s32 anim_b) {
    crow_perch_update((CrowPerchActor *)actor, anim_a, anim_b);
    switch (actor->routine.s.lo.b.r3) {
    case CROW_EV_WAIT_SILENT_INIT:
        actor->sub.f.crow_flags |= CROW_FLG_SILENT;
        actor->routine.s.lo.b.r3++;
    case CROW_EV_WAIT_SILENT_POLL:
        if (actor->event_flags.u & 1) {
            actor->event_flags.u = 0U;
            crow_set_state(actor, RE2_ROUTINE_MOVE, 1);
        }
        break;
    case CROW_EV_WAIT_NOISE_INIT:
        actor->sub.f.crow_flags &= CROW_FLG_CLEAR_SILENT;
        actor->routine.s.lo.b.r3++;
    case CROW_EV_WAIT_NOISE_POLL:
        if ((actor->event_flags.u & 1) || (((CrowEventWaitGameState *)g_game_state)->player_action_flg & 1)) {
            actor->event_flags.u = 0U;
            crow_set_state(actor, RE2_ROUTINE_MOVE, 1);
        }
        break;
    }
}

void crow_event_window_crash(CrowActor *actor, s32 anim_a, s32 anim_b) {
    u8 entry_timer;
    u8 fly_timer;
    u8 step;

    step = actor->routine.s.lo.b.r2;
    switch (step) {
    case CROW_EV_WINDOW_WAIT:
        if (actor->event_flags.u & 2) {
            actor->event_flags.u = 0U;
            crow_set_collision_radius(actor, CROW_COL_RADIUS_WINDOW);
            actor->anim_cmd.word = CROW_ANIM_FLY_FLAP;
            actor->vel_x.s = CROW_VEL_X_MAX;
            actor->vel_y = -CROW_VEL_Y_GRAVITY;
            actor->sub.f.action_timer.u = 3U;
            actor->routine.s.lo.b.r2 = 1U;
            sndmgr_queue_actor_sfx(1, actor);
            return;
        }
        return;
    case CROW_EV_WINDOW_ENTRY:
        actor_turn_toward_xz(actor, -CROW_WINDOW_PT1_X, -CROW_WINDOW_PT1_Z, CROW_TURN_MED);
        actor_apply_local_vel_yz(actor, 0, 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        entry_timer = actor->sub.f.action_timer.u - 1;
        actor->sub.f.action_timer.u = entry_timer;
        if (entry_timer == INVALID_IDX_U8) {
            sndmgr_queue_actor_sfx(1, actor);
            actor->sub.f.action_timer.u = CROW_WINDOW_FLY_FRAMES_U;
            actor->sub.f.turn_step.s = 5;
            actor->routine.s.lo.b.r2 = 2U;
            return;
        }
        break;
    case CROW_EV_WINDOW_FLY_ROOM:
        actor_turn_toward_xz(actor, -CROW_WINDOW_PT2_X, -CROW_WINDOW_PT2_Z, CROW_TURN_MED);
        actor_apply_local_vel_yz(actor, 0, 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        fly_timer = actor->sub.f.action_timer.u - 1;
        actor->sub.f.action_timer.u = fly_timer;
        if (fly_timer == INVALID_IDX_U8) {
            actor->sub.f.roam_timer.u = INVALID_IDX_U8;
            actor->sub.f.roam_zone_id = 0;
            crow_set_collision_radius(actor, CROW_COL_RADIUS_STD);
            crow_set_state(actor, RE2_ROUTINE_MOVE, 4);
        }
        break;
    }
}

void crow_event_fly_in(CrowActor *actor, s32 anim_a, s32 anim_b) {
    u8 step;
    u8 glide_timer;

    step = actor->routine.s.lo.b.r2;
    switch (step) {
    case CROW_EV_FLYIN_HIDE:
        actor->routine.s.lo.b.r2 = 1U;
        actor->flags |= CROW_FLAG_FLYIN_HIDE;
        actor->attr.flags = (u16) (actor->attr.flags | CROW_ATTR_EVENT_START);
    case CROW_EV_FLYIN_WAIT:
        if (actor->event_flags.u & 4) {
            actor->anim_cmd.word = CROW_ANIM_FLY_FLAP;
            actor->vel_x.u = CROW_VEL_X_MAX_U;
            actor->sub.f.action_timer.u = 6U;
            actor->routine.s.lo.b.r2 = 2U;
            actor->event_flags.u = 0U;
            actor->vel_y = 0;
            actor->flags &= CROW_FLAG_FLYIN_SHOW_MASK;
            actor->attr.flags = (u16) (actor->attr.flags & CROW_ATTR_CLEAR_EVENT);
            return;
        }
        return;
    case CROW_EV_FLYIN_GLIDE:
        actor_apply_local_vel_yz(actor, 0, 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        actor->vel_x.u = (u16) (actor->vel_x.u - CROW_FLYIN_DECEL_X);
        glide_timer = actor->sub.f.action_timer.u - 1;
        actor->sub.f.action_timer.u = glide_timer;
        if (glide_timer == INVALID_IDX_U8) {
            actor->flags &= ~BE_FLAG_DAMAGEABLE;
            crow_set_state(actor, RE2_ROUTINE_MOVE, 4);
        }
        break;
    }
}

void crow_dead_dispatch(CrowActor *actor) {
    F5_FPTR_LOAD(&(&k_crow_dead_state_tbl)[actor->routine.s.r1.u], CrowVoidFn)();
}

void crow_dead_corpse_bleed(CrowDeadBleedActor *actor, s32 anim_a, s32 anim_b) {
    s32 should_step;
    u8 wait_timer;
    s32 twitch_cnt;
    u8 step;
    CrowShadowSlot *shadow_x;
    CrowShadowSlot *shadow_z;

    step = actor->step;
    switch (step) {
    case CROW_CORPSE_BLEED_INIT:
        actor->invuln_timer = S8_SIGN_BIT;
        actor->anim_cmd.word = CROW_ANIM_GROUND_DAZE;
        actor->flags |= BE_FLAG_VISIBLE;
        actor->action_timer = (actor_rand_u8() & BIT_MASK_5) + CROW_CORPSE_DELAY_BASE;
        actor->phase_timer.h = actor->action_timer;
        shadow_set_slot_color(F5_PTR_GET(actor->shadow_slot, CrowShadowSlot), ((CrowBloodColorGameState *)g_game_state)->blood_color);
        F5_PTR_GET(actor->shadow_slot, CrowShadowSlot)->radius.half.radius_x = CROW_SHADOW_BLOOD_BASE;
        F5_PTR_GET(actor->shadow_slot, CrowShadowSlot)->radius.half.radius_z = CROW_SHADOW_BLOOD_BASE;
        actor->sub_timer = CROW_CORPSE_BLEED_FRAMES;
        actor->step = 1U;

    case CROW_CORPSE_BLEED_WAIT:
        wait_timer = actor->action_timer - 1;
        actor->action_timer = wait_timer;
        if (wait_timer == INVALID_IDX_U8) {
            if (actor->phase_timer.h >= CROW_CORPSE_SLOW_THRESH) {
                actor->anim_cmd.bytes.frame = CROW_TWITCH_START_FRAME_U;
                actor->action_timer = 6;
            } else {
                if (actor_rand_u8() & 1) {
                    actor->anim_cmd.bytes.frame = 0U;
                    actor->action_timer = CROW_TWITCH_FULL_FRAMES;
                } else {
                    actor->anim_cmd.bytes.frame = CROW_TWITCH_START_FRAME_U;
                    actor->action_timer = 7;
                }
            }
            actor->step = 2U;
        }
        if (actor->sub_timer != 0) {
            shadow_x = F5_PTR_GET(actor->shadow_slot, CrowShadowSlot);
            actor->sub_timer -= 1;
            shadow_x->radius.half.radius_x += CROW_SHADOW_BLOOD_STEP;
            shadow_z = F5_PTR_GET(actor->shadow_slot, CrowShadowSlot);
            shadow_z->radius.half.radius_z += CROW_SHADOW_BLOOD_STEP;
            return;
        }
        return;
    case CROW_CORPSE_BLEED_TWITCH:
        should_step = 1;
        if (actor->phase_timer.h >= CROW_CORPSE_SLOW_THRESH) {
            twitch_cnt = actor->turn_step + 1;
            actor->turn_step = twitch_cnt;
            should_step = ((twitch_cnt & should_step) == 0);
        }
        if (should_step != 0) {
            if ((actor->anim_cmd.bytes.frame == 0) && (actor_rand_u8() & 1)) {
                if (actor->phase_timer.h < CROW_CORPSE_SFX_MAX) {
                    sndmgr_queue_actor_sfx(3, actor);
                }
            }
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
            actor->action_timer -= 1;
        }
        if (actor->action_timer == 0) {
            s32 r = (actor_rand_u8() & BIT_MASK_4) + CROW_CORPSE_TWITCH_STEP_MIN;
            actor->phase_timer.h += r;
            if (actor->phase_timer.h >= CROW_CORPSE_END_THRESH) {
                actor->step = 3U;
                return;
            }
            actor->step = 1U;
            actor->action_timer = actor->phase_timer.bytes.lo;
        }
        break;
    }
}

void crow_dead_gibbed(CrowActor *actor) {
    if (actor->routine.s.lo.b.r2 == 0) {
        actor->invuln_timer = S8_SIGN_BIT;
        actor->flags |= BE_FLAG_VISIBLE;
        F5_PTR_GET(actor->shadow_slot, CrowShadowSlot)->flags = 0;
        actor->routine.s.lo.b.r2 = 1U;
    }
}

void crow_dead_flutter(CrowDeadFlutterActor *actor, s32 anim_a, s32 anim_b) {
    s32 y;

    switch (actor->step) {
    case CROW_FLUTTER_INIT:
        actor->invuln_timer = S8_SIGN_BIT;
        actor->step = 1;
        actor->flags |= BE_FLAG_VISIBLE;
        actor->action_timer = (actor_rand_u8() & BIT_MASK_5) + CROW_CORPSE_DELAY_BASE;
        actor->phase_timer.h = actor->action_timer;
        F5_PTR_GET(actor->shadow_slot, CrowShadowSlot)->flags = 0;
        actor->sub_timer = CROW_CORPSE_BLEED_FRAMES;
        actor->step = 1;
    case CROW_FLUTTER_WAIT:
        if (--actor->action_timer == INVALID_IDX_U8) {
            actor->anim_cmd.w = CROW_ANIM_FLY_FLAP;
            if (actor->phase_timer.h >= CROW_FLUTTER_LATE_THRESH) {
                actor->action_timer = ((actor_rand_u8() & 1) * 5) + CROW_FLUTTER_LATE_MIN_TICKS;
            } else {
                actor->action_timer = ((actor_rand_u8() & 7) * 5) + 5;
            }
            actor->step = 2;
        }
        break;
    case CROW_FLUTTER_FLAP:
        y = 1;
        if (actor->phase_timer.h >= CROW_FLUTTER_SLOW_THRESH) {
            if (++actor->turn_step & 1) {
                y = 0;
            }
        }
        if (y != 0) {
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
            if (actor->phase_timer.h < CROW_FLUTTER_FAST_MAX) {
                actor->anim_cmd.b.b1++;
            }
            actor->action_timer--;
        }
        if (actor->action_timer == 0) {
            s32 r = (actor_rand_u8() & BIT_MASK_4) + CROW_CORPSE_TWITCH_STEP_MIN;
            actor->phase_timer.h += r;
            if (actor->phase_timer.h >= CROW_CORPSE_END_THRESH) {
                actor->vel_y = 0;
                actor->step = 3;
            } else {
                actor->step = 1;
                actor->action_timer = actor->phase_timer.b.b1;
            }
        }
        break;
    case CROW_FLUTTER_FALL:
        actor->pos_y += actor->vel_y;
        actor->vel_y += CROW_VEL_Y_GRAVITY;
        y = actor->ground_y - CROW_GROUND_CLEARANCE;
        if (y < actor->pos_y) {
            crow_set_collision_radius((CrowActor *)actor, CROW_COL_RADIUS_STD);
            sndmgr_queue_actor_sfx(5, actor);
            actor->anim_cmd.w = CROW_ANIM_GROUND_DAZE;
            actor->action_timer = CROW_CORPSE_SETTLE_FRAMES;
            actor->rot_z = 0;
            actor->rot_x = 0;
            actor->pos_y = y;
            actor->step = 4;
        }
        break;
    case CROW_FLUTTER_SETTLE:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        if (--actor->action_timer == INVALID_IDX_U8) {
            actor->step = 5;
        }
        break;
    case CROW_FLUTTER_DONE:
        break;
    }
}

void crow_dead_pool_only(CrowDeadBleedActor *actor, s32 anim_a, s32 anim_b) {
    switch (actor->step) {
    case CROW_POOL_INIT:
        actor->invuln_timer = S8_SIGN_BIT;
        actor->anim_cmd.word = CROW_ANIM_GROUND_DAZE;
        actor->flags |= BE_FLAG_VISIBLE;
        shadow_set_slot_color(F5_PTR_GET(actor->shadow_slot, CrowShadowSlot), ((CrowBloodColorGameState *)g_game_state)->blood_color);
        F5_PTR_GET(actor->shadow_slot, CrowShadowSlot)->radius.half.radius_x = CROW_SHADOW_BLOOD_BASE;
        F5_PTR_GET(actor->shadow_slot, CrowShadowSlot)->radius.half.radius_z = CROW_SHADOW_BLOOD_BASE;
        actor->sub_timer = CROW_CORPSE_BLEED_FRAMES;
        actor->action_timer = CROW_CORPSE_SETTLE_FRAMES_U;
        actor->step = 1U;
    case CROW_POOL_GROW:
        if (actor->action_timer != 0) {
            actor->action_timer--;
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        }
        if (actor->sub_timer != 0) {
            actor->sub_timer--;
            F5_PTR_GET(actor->shadow_slot, CrowShadowSlot)->radius.half.radius_x += CROW_SHADOW_BLOOD_STEP;
            F5_PTR_GET(actor->shadow_slot, CrowShadowSlot)->radius.half.radius_z += CROW_SHADOW_BLOOD_STEP;
        } else {
            actor->step = 2U;
        }
        break;
    case CROW_POOL_DONE:
        break;
    }
}

void crow_sync_perch_pos(CrowPerchSyncActor *actor) {
    MATRIX mat;
    MATRIX *m = &actor->actor_mtx;
    CrowPartMtx *parts = F5_PTR_GET(actor->parts, CrowPartMtx);

    gte_rot_matrix_yxz(&actor->rot_x, m);
    gte_comp_matrix_asm(m, &parts[0].local_mtx, &mat);
    gte_comp_matrix_asm(&mat, &parts[11].local_mtx, &mat);
    actor->actor_mtx.t[0] -= mat.t[0] - parts[11].world_mtx.t[0];
    actor->actor_mtx.t[2] -= mat.t[2] - parts[11].world_mtx.t[2];
}

void crow_set_state(CrowActor *actor, s8 main_state, s8 sub_state) {
    actor->routine.s.r0.s = main_state;
    actor->routine.s.r1.s = sub_state;
    actor->routine.s.lo.pair = 0;
}

void crow_set_substate(CrowActor *actor, s8 sub_state) {
    actor->routine.s.r1.s = sub_state;
    actor->routine.s.lo.pair = 0;
}

void crow_check_wall_avoid(CrowActor *actor) {
    SVECTOR sv;
    s32 edge_dir;
    s32 edge_yaw;
    u32 yaw;

    yaw = actor->rot_y.u & ANGLE_MASK;
    if (actor->move_flags & 1) {
        if (actor->sub.f.wall_hit_cnt.u == 0) {
            if (actor->vel_x.s >= CROW_VEL_X_IMPACT_MIN) {
                sv.vx = actor->pos_x.half.lo.s;
                sv.vy = actor->pos_y.half.lo.s;
                sv.vz = actor->pos_z.half.lo.s;
                edge_dir = sca_get_box_edge_dir(&sv, F5_PTR(void, actor->wall_hit_box)) & HALFWORD_MASK;
                if (edge_dir == 2) {
                    if ((u32) (yaw - ANGLE_11_25) >= CROW_WALL_EDGE_WRAP_MIN) {
                        crow_set_substate(actor, CROW_AI_WALL_STUN);
                    }
                } else {
                    edge_yaw = edge_dir << 10;
                    if (((u32) ((edge_yaw + CROW_WALL_EDGE_LOW_OFF) & ANGLE_MASK) < yaw) && (yaw < (u32) ((edge_yaw + CROW_WALL_EDGE_HIGH_OFF) & ANGLE_MASK))) {
                        crow_set_substate(actor, CROW_AI_WALL_STUN);
                    }
                }
            }
        }
        if (actor->sub.f.wall_hit_cnt.u >= CROW_STUCK_BUMP_LIMIT_U) {
            if ((actor_rand_u8() & BIT_MASK_7) == 0) {
                crow_set_substate(actor, 7);
            } else {
                crow_set_substate(actor, 8);
            }
        }
        if (actor->vel_x.s >= CROW_VEL_X_DECEL_MIN) {
            actor->vel_x.s -= 4;
        }
        actor->sub.f.wall_hit_cnt.u += 1;
        return;
    }
    actor->sub.f.wall_hit_cnt.u = 0U;
}

void crow_check_attack_trigger(CrowAttackTriggerActor *actor) {
    if (((CrowAttackTriggerGameState *)g_game_state)->player_hp_state < 0) {
        return;
    }
    if ((actor->flock_word.w & CROW_FLG_JOIN_MASK) == CROW_FLG_JOIN_MASK) {
        crow_set_substate((CrowActor *)actor, CROW_AI_SWOOP_PECK);
        actor->attack_cooldown = 0;
        actor->flock_word.h.h2 &= ~CROW_FLG_CLEAR_JOIN_NOROAM;
        return;
    }
    if (actor->attack_cooldown != 0) {
        actor->attack_cooldown--;
        return;
    }
    if (actor->dist_to_player > CROW_DIST_CLOSE_COL && actor->dist_to_player < CROW_DIST_ATTACK_MAX &&
        !(((CrowAttackTriggerGameState *)g_game_state)->flock_attack_lock & 1) && (actor->flock_word.h.h2 & CROW_FLG_LOS_CLEAR) &&
        actor_calc_turn_step_xz(actor, ((CrowAttackTriggerGameState *)g_game_state)->player_pos_x, ((CrowAttackTriggerGameState *)g_game_state)->player_pos_z, ANGLE_22_5) == 0) {
        ((CrowAttackTriggerGameState *)g_game_state)->flock_attack_lock |= 1;
        actor->flock_word.h.h2 |= CROW_FLG_ATTACK_LOCK;
        if (!(actor_rand_u8() & BIT_MASK_4)) {
            crow_set_substate((CrowActor *)actor, CROW_AI_SWOOP_SHOVE);
        } else {
            crow_set_substate((CrowActor *)actor, CROW_AI_SWOOP_PECK);
        }
        return;
    }
    if (actor->col_slot == 0) {
        if (actor->player_bump_cnt == 0) {
            if (actor->vel_x >= CROW_VEL_X_IMPACT_MIN && !(((CrowAttackTriggerGameState *)g_game_state)->flock_attack_lock & 1) &&
                actor_calc_turn_step_xz(actor, ((CrowAttackTriggerGameState *)g_game_state)->player_pos_x, ((CrowAttackTriggerGameState *)g_game_state)->player_pos_z, ANGLE_22_5) == 0) {
                crow_set_substate((CrowActor *)actor, CROW_AI_SWOOP_IMPACT);
            }
        }
        if (actor->player_bump_cnt >= CROW_STUCK_BUMP_LIMIT_U) {
            crow_set_substate((CrowActor *)actor, 8);
            actor->roam_timer = actor_rand_u8() & BIT_MASK_7;
            actor->roam_zone_id = blk_path_pick_random_zone();
        }
        if (actor->vel_x >= CROW_VEL_X_DECEL_MIN) {
            actor->vel_x -= 4;
        }
        actor->player_bump_cnt++;
    } else {
        actor->player_bump_cnt = 0;
    }
}

void crow_check_scatter_flag(CrowActor *actor) {
    if (actor->sub.f.crow_flags & CROW_FLG_SCATTER) {
        crow_set_collision_radius(actor, CROW_COL_RADIUS_STD);
        actor->sub.f.roam_timer.s = (s8) (actor_rand_u8() & CROW_ROAM_SCATTER_MASK);
        actor->sub.f.roam_zone_id = blk_path_pick_random_zone();
        actor->sub.f.attack_cooldown = CROW_SCATTER_COOLDOWN;
        crow_set_substate(actor, 4);
        actor->sub.f.crow_flags = (u16) (actor->sub.f.crow_flags & CROW_FLG_CLEAR_SCATTER);
    }
}

void crow_check_player_dead_land(CrowActor *actor) {
    if (actor->dist_to_player < CROW_DIST_PERCH_ALERT) {
        crow_set_substate(actor, 7);
    }
}

void crow_release_attack_lock(CrowActor *actor) {
    if ((actor->sub.f.crow_flags & CROW_FLG_ATTACK_LOCK) && (u32)(actor->routine.s.r1.u - CROW_AI_SWOOP_SHOVE) >= 4U) {
        ((CrowReleaseLockGameState *)g_game_state)->flock_attack_lock &= ~1;
        actor->sub.f.crow_flags &= ~CROW_FLG_ATTACK_LOCK;
    }
    if (actor->sub.f.crow_flags & CROW_FLG_PLAYER_DEAD) {
        actor->sub.f.crow_flags &= ~CROW_FLG_PLAYER_DEAD;
        actor->sub.f.alert_timer = CROW_ALERT_DURATION;
    }
}

void crow_alert_flock(s32 flag_mask) {
    F5_PTR_CELL(CrowActor) *enemy_slot;
    CrowActor *enemy;
    u16 flags;

    for (enemy_slot = g_enemy_ptr_list; enemy_slot != F5_PTR_GET(((CrowAlertFlockGameState *)g_game_state)->enemy_ptr_end, F5_PTR_CELL(CrowActor)); enemy_slot++) {
        enemy = F5_PTR_GET(*enemy_slot, CrowActor);
        if (enemy->enemy_id == EM_ID_CROW) {
            flags = enemy->sub.f.crow_flags;
            if (!(flags & CROW_FLG_ATTACK_LOCK)) {
                enemy->sub.f.crow_flags = (u16) (flags | flag_mask);
                enemy->sub.f.roam_timer.s = 0;
                enemy->sub.f.roam_zone_id = 0;
            }
        }
    }
}

void crow_spawn_blood_fx(CrowBloodFxActor *actor) {
    CrowBloodVec3s vec;

    vec.x = actor->pos_x_lo + (s8)actor_rand_u8();
    vec.y = actor->pos_y_lo + (s8)actor_rand_u8();
    vec.z = actor->pos_z_lo + (s8)actor_rand_u8();
    esp_spawn_basic(CROW_ESP_HIT_BLOOD, (actor_rand_u8() & BYTE_MASK) * CROW_RAND_ANGLE_SCALE, &k_gte_identity_mtx, &vec);
}

void crow_spawn_dust_fx(CrowActor *actor) {
    u16 sp[3];

    sp[0] = actor->pos_x.half.lo.u;
    sp[1] = actor->pos_y.half.lo.u;
    sp[2] = actor->pos_z.half.lo.u;
    esp_spawn_basic(CROW_ESP_DUST, actor->rot_y.s, &k_gte_identity_mtx, sp);
}

void crow_spawn_feathers_fx(CrowFeatherFxActor *actor, s32 count) {
    CrowFeatherVec3s vec;
    s32 n = count - 1;

    if (count != 0) {
        do {
            n--;
            vec.x = actor->pos_x_lo + ((s8)actor_rand_u8() << 2);
            vec.y = actor->pos_y_lo + ((s8)actor_rand_u8() << 2);
            vec.z = actor->pos_z_lo + ((s8)actor_rand_u8() << 2);
            esp_spawn_basic(CROW_ESP_FEATHER, (actor_rand_u8() & BYTE_MASK) * CROW_RAND_ANGLE_SCALE, &k_gte_identity_mtx, &vec);
        } while (n != -1);
    }
}

void crow_set_collision_radius(CrowActor *actor, s16 radius) {
    actor->col_width_x = radius;
    actor->col_width_z = radius;
    actor->col_radius_x = radius;
    actor->col_radius_z = radius;
}

void crow_pl_pecked_dispatch(CrowActor *actor) {
    F5_FPTR_LOAD(&(&k_crow_pl_pecked_state_tbl)[actor->routine.s.r1.u], CrowVoidFn)();
}

void crow_pl_pecked_update(CrowActor *actor, s32 anim_a, s32 anim_b) {
    u8 step;

    step = actor->routine.s.lo.b.r2;
    switch (step) {
    case CROW_PL_PECKED_INIT:
        actor->anim_cmd.word = CROW_ANIM_FLAGS_STD;
        actor->routine.s.lo.b.r2 = 1U;
    case CROW_PL_PECKED_ENTER:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            actor->anim_cmd.word = CROW_ANIM_PERCH_LOOK;
            actor->routine.s.lo.b.r2 = 2U;
        }
        break;
    case CROW_PL_PECKED_LOOP:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL);
        break;
    case CROW_PL_PECKED_RELEASE_INIT:
        if (((CrowPlayerPeckedGameState *)g_game_state)->player_hp_state < 0) {
            ((CrowPlayerPeckedGameState *)g_game_state)->player_routine_0 = RE2_ROUTINE_DEAD;
            ((CrowPlayerPeckedGameState *)g_game_state)->player_routine_1 = 0;
            ((CrowPlayerPeckedGameState *)g_game_state)->player_routine_2 = 0;
            ((CrowPlayerPeckedGameState *)g_game_state)->player_routine_3 = 0;
            return;
        }
        actor->anim_cmd.word = CROW_ANIM_PERCH_RUFFLE;
        actor->routine.s.lo.b.r2 = 4U;
    case CROW_PL_PECKED_RECOVER:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), CROW_ANIM_STEP_NORMAL) != 0) {
            actor->anim_cmd.word = CROW_ANIM_PERCH_LOOK;
            crow_set_state((CrowActor *)g_player_actor, RE2_ROUTINE_MOVE, 0);
        }
        break;
    case CROW_PL_PECKED_DONE:
        break;
    }
}

void crow_noop_a(void) {
}

void crow_noop_b(void) {
}
