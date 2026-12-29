/* enemies/em_ivy.c (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Ivy actor routine words, sub-states & animation state packing */
#define IVY_RTN_POD_IDLE              0x01090000
#define IVY_RTN_BURN_DEATH            0x030A0000
#define IVY_RTN_CORPSE                0x07000000
#define IVY_PL_RTN_GRABBED            0x05000000
#define IVY_PL_RTN_DECAP              0x06000000
#define IVY_RTN_UPPER_MASK            0xFFFF0000
#define IVY_SUB_STEP_1                0x0100
#define IVY_SUB_STEP_2                0x0200
#define IVY_HALF_TURN_SHIFT           11
#define IVY_WORD_SHIFT_16             16
#define IVY_WORD_SHIFT_19             19
#define IVY_WORD_SHIFT_24             24

/* Ivy game-state, global, actor & part flags */
#define IVY_STOP_FLG_FREEZE           0x20000000
#define IVY_SYS_FLG_EASY_MODE         0x00000020
#define IVY_SYS_FLG_DECAP_LOCK        0x04000100
#define IVY_STATUS_FLG_HAS_PARTNER    0x10000000
#define IVY_PARTNER_DIST_MASK         0x3FFFFFFF
#define IVY_PARTNER_STATE_MASK        0xC0000000
#define IVY_PARTNER_VALID_FLAG        0x40000000
#define IVY_GLOBAL_FLG_DANGER         0x0020
#define IVY_GLOBAL_FLG_DANGER_CLR     0xFFDF
#define IVY_GLOBAL_FLG_ATTACKING      0x0040
#define IVY_GLOBAL_FLG_ATTACKING_CLR  0xFFBF
#define IVY_GLOBAL_FLG_GRAB_LOCK      0x0080
#define IVY_GLOBAL_FLG_GRAB_LOCK_CLR  0xFF7F
#define IVY_BE_FLG_INIT_MASK          0x0C000000
#define IVY_BE_FLG_POD_CLEAR          0xE7FFFFFF
#define IVY_BE_FLG_ACTIVE_EXTRA       0x00800000
#define IVY_BE_FLG_CEIL_INIT          0x0408
#define IVY_BE_FLG_POD_LOCK           0x0804
#define IVY_BE_FLG_HIDE               0x0400
#define IVY_BE_FLG_GRAB_LOCK          0x0042
#define IVY_ATTR_FLG_THREE_TENDRILS   0x0010
#define IVY_ATTR_FLG_CLEAR_PRESET     0xFF0F
#define IVY_ATTR_WAIT_SCRIPT          0x6002
#define IVY_MOVE_FLG_GROUND_CLR       0xFE
#define IVY_MOVE_FLG_LOCK_CLR         0xFD
#define IVY_PART_FLG_DETACH_GORE      0x004A
#define IVY_PART_FLG_ATTACHED_CLR     0xFFFF7FFF

/* Common flag bits & pointer offsets */
#define IVY_COMMON_FLG_VENT_OPEN      0x5F
#define IVY_COMMON_FLG_GAS_WEAKENED   0xA4
#define IVY_TARGET_PTR_COMMON_OFS     0x7BB0

/* Ivy skeleton parts & animation state constants */
#define IVY_PART_COUNT                26
#define IVY_PART_COUNT_U              26U
#define IVY_PART_HEAD                 9
#define IVY_PART_TORSO                10
#define IVY_PART_MOUTH                11
#define IVY_PART_PETAL_A              12
#define IVY_PART_PETAL_B              13
#define IVY_PART_L_ARM_START          14
#define IVY_PART_L_WHIP_TIP           17
#define IVY_PART_R_ARM_START          20
#define IVY_PART_R_WHIP_TIP           23
#define IVY_AI_EXTRA_WORDS            12
#define IVY_AI_STATE_GRAB             10
#define IVY_ANIM_ID_GRAB_RELEASE      11
#define IVY_ANIM_ID_COLLAPSE          12
#define IVY_ESP_DEF_SPARK             10
#define IVY_PL_PART_HEAD              8
#define IVY_PL_PART_HAIR_START        15
#define IVY_PL_PART_HAIR_END          19

#define IVY_ANIM_FLIP_STRIDE          13
#define IVY_ANIM_FLIP_WORD_STRIDE     0x0D000000
#define IVY_ANIM_BLEND_1F             0x1F00
#define IVY_ANIM_BLEND_3F             0x3F00
#define IVY_ANIM_BLEND_7F             0x7F00
#define IVY_ANIM_BLEND_BYTE_1F        0x1F
#define IVY_ANIM_BLEND_BYTE_3F        0x3F
#define IVY_ANIM_CEIL_HANG            0x0C5A0000
#define IVY_ANIM_CEIL_RECOVER         0x0C000000
#define IVY_ANIM_DECAP_LIFT           0x08003F00
#define IVY_ANIM_DECAP_HOLD           0x09003F00
#define IVY_ANIM_DECAP_BITE           0x0A003F00
#define IVY_ANIM_POD_FRAME_OFS        0x00760000
#define IVY_PL_ANIM_GRAB_STRUGGLE     0x01001F00
#define IVY_PL_ANIM_GRAB_ESCAPE       0x04001F00
#define IVY_PL_ANIM_DECAP_SUSPEND     0x01003F00
#define IVY_PL_ANIM_DECAP_DROP        0x02003F00
#define IVY_PL_ANIM_DECAP_HOLD        0x03003F00
#define IVY_SKEL_STEP_HALF            0x0020
#define IVY_SKEL_STEP_NORM            0x0040
#define IVY_SKEL_STEP_FAST            0x0080
#define IVY_SKEL_STEP_POD             0x0100
#define IVY_SKEL_STEP_BLEND_NORM      0x00010040
#define IVY_STEP_FLG_HIT              0x00010000
#define IVY_STEP_FLG_END              0x00020000
#define IVY_STEP_FLG_EXTRA_BLOOD      0x00040000

/* Ivy HP, collision, shadows, ranges, timers & physics */
#define IVY_HP_GAS_PENALTY_EASY       20
#define IVY_HP_GAS_PENALTY_NORMAL     50
#define IVY_HP_THRESH_DEFAULT         13
#define IVY_HEAD_SWAY_STEP_X          12
#define IVY_COL_OFS_X                 800
#define IVY_COL_OFS_Z                 (-1500)
#define IVY_COL_RAD                   700
#define IVY_COL_HEIGHT                600
#define IVY_COL_DEPTH                 1500
#define IVY_COL_SIZE                  800
#define IVY_POD_COL_OFS_X             100
#define IVY_POD_COL_OFS_Y             (-300)
#define IVY_POD_COL_RAD               1000
#define IVY_POD_COL_HEIGHT            500
#define IVY_GRAB_KILL_COL_SIZE        300
#define IVY_SHADOW_TENDRIL_SIZE       0x00320190
#define IVY_SHADOW_CEIL_OFS           0xFE0C
#define IVY_SHADOW_CEIL_SIZE          0x03840708
#define IVY_SHADOW_POD_OFS            0xFD440000
#define IVY_SHADOW_POD_SIZE           0x07080384
#define IVY_SHADOW_NORM_OFS           0xFE70
#define IVY_SHADOW_NORM_SIZE          0x03E80898

#define IVY_DIST_IDLE_WAKE            10000
#define IVY_DIST_WALK_FLIP            3000
#define IVY_DIST_DECAP_MAX            2701
#define IVY_DIST_GRAB_MAX             1501
#define IVY_DIST_GRAB_MAX_U           1501U
#define IVY_DIST_WHIP_MAX             4001
#define IVY_DIST_SPIT_MIN             4000
#define IVY_DIST_SPIT_MAX             9001
#define IVY_DIST_CEIL_TRIG_U          4000U
#define IVY_DIST_PARTNER_SWITCH       6001
#define IVY_WALK_STUCK_LIMIT          121
#define IVY_WALK_PAUSE_FRAMES         90
#define IVY_IDLE_ALERT_FRAMES         30
#define IVY_TURN_LOCK_FRAMES          60
#define IVY_TURN_COL_X_STEP           43
#define IVY_FLIP_SPIT_RAND_MASK       0x0BD0
#define IVY_WHIP_TURN_STEP            0x0040
#define IVY_WHIP_CHECK_ARC            0x0300
#define IVY_LASH_CHECK_ARC            0x0700
#define IVY_WHIP_WALL_RAD             40
#define IVY_WHIP_HIT_WINDOW           15
#define IVY_COOLDOWN_SHORT            15
#define IVY_COOLDOWN_MED              30
#define IVY_COOLDOWN_GRAB_REL         45
#define IVY_COOLDOWN_SPIT_BONUS       60
#define IVY_COOLDOWN_LASH             90
#define IVY_PETAL_BLOOM_SPEED_FAST    32
#define IVY_POD_PETAL_ANGLE           0x0060
#define IVY_POD_SCALE_MAX             0x1100
#define IVY_POD_SCALE_MAX_PLUS1       0x1101
#define IVY_POD_SCALE_MIN_PLUS1       0x1001
#define IVY_CEIL_DROP_INIT_VEL        240
#define IVY_CEIL_DROP_GRAVITY         80
#define IVY_CEIL_DROP_MAX_VEL         640
#define IVY_CEIL_DROP_MAX_PLUS1       641
#define IVY_VENT_STAND_TICKS          51
#define IVY_FIRE_POD_DEATH_TICKS      120
#define IVY_SPARK_DIE_TIMER           45
#define IVY_BLOOD_POOL_TICKS          90

/* Grab, decapitate, ESP, SFX, rumble & part tint constants */
#define IVY_DECAP_PL_APPROACH_VEL     100
#define IVY_GRAB_SPRAY_OFS_X          200
#define IVY_GRAB_SPRAY_OFS_Y          (-450)
#define IVY_GRAB_SPRAY_DMG            20
#define IVY_GRAB_SPRAY_DELAY          25
#define IVY_GRAB_HOLD_INIT            131
#define IVY_GRAB_PULL_BASE_DIST       1471
#define IVY_GRAB_STRUGGLE_BASE_DIST   1187
#define IVY_GRAB_STRUGGLE_PULL_DELTA  284
#define IVY_GRAB_STRUGGLE_STEPS       31
#define IVY_GRAB_ESCAPE_UNLOCK_DIST   1850
#define IVY_ESP_SPIT_BASE             0x1D000C00
#define IVY_ESP_GRAB_SPRAY            0x1D030C00
#define IVY_SFX_PL_GRAB_START         0x04010001
#define IVY_SFX_PL_GRAB_HIT           0x04020001
#define IVY_SFX_DECAP_START           12
#define IVY_SFX_GRAB_START            13
#define IVY_SFX_CEIL_LAND             10
#define IVY_SFX_KNOCKBACK             11
#define IVY_TENDRIL_CMD_FALL_DONE     0x41
#define IVY_TENDRIL_CMD_LAND_RECOVER  0x44
#define IVY_TENDRIL_CMD_ACID_DIE      0x45
#define IVY_TENDRIL_CMD_BLAST_OFF     0x46
#define IVY_TENDRIL_CMD_DETACH_ONE    0xC2
#define IVY_TENDRIL_CMD_FLAME_DROP    0xC5
#define IVY_DETACH_VEL_XZ             300
#define IVY_DETACH_VEL_Y              (-150)
#define IVY_DETACH_STEP_A             10
#define IVY_DETACH_GRAVITY            (-100)
#define IVY_TINT_DETACHED             0x00104010
#define IVY_TINT_ACID_DEAD            0x003F2F5F
#define IVY_TINT_SPARK_DEAD           0x003F3F3F
#define IVY_TINT_G_MASK               0x0000FF00
#define IVY_TINT_G_STEP               0x00000100
#define IVY_TINT_B_MASK               0x00FF0000
#define IVY_TINT_B_DEC                0xFFFF0000
#define IVY_BLOOD_POOL_COLOR          0x6F3F3F00

#define IVY_RUMBLE_AMP_GRAB           150
#define IVY_RUMBLE_AMP_MED            120
#define IVY_RUMBLE_AMP_HIGH           200
#define IVY_RUMBLE_AMP_HIT            250
#define IVY_RUMBLE_DECAY_LOW          40
#define IVY_RUMBLE_DECAY_MED          50
#define IVY_RUMBLE_DUR_SHORT          10
#define IVY_RUMBLE_DUR_MED            20
#define IVY_RUMBLE_DUR_LONG           30
#define IVY_RUMBLE_DUR_BITE           60
#define IVY_RUMBLE_DELAY_15           15
#define IVY_RUMBLE_DELAY_20           20
#define IVY_RUMBLE_DELAY_25           25
#define IVY_RUMBLE_DELAY_28           28
#define IVY_RUMBLE_DELAY_33           33

typedef enum IvySpawnAttr {
    IVY_SPAWN_POD_DORMANT   = 6,
    IVY_SPAWN_CEILING_DIST  = 0x6004,
    IVY_SPAWN_CEILING_EVENT = 0x6005
} IvySpawnAttr;

typedef enum IvyIdleStep {
    IVY_IDLE_INIT        = 0,
    IVY_IDLE_WAIT_RANGE  = 1,
    IVY_IDLE_ALERT_DELAY = 2
} IvyIdleStep;

typedef enum IvyWalkStep {
    IVY_WALK_INIT        = 0,
    IVY_WALK_ADVANCE     = 1,
    IVY_WALK_PAUSE_START = 2,
    IVY_WALK_PAUSE_WAIT  = 3
} IvyWalkStep;

typedef enum IvySpitBloomStep {
    IVY_SPIT_WAIT_BLOOM = 0,
    IVY_SPIT_FIRE       = 1,
    IVY_SPIT_WAIT_CLOSE = 2
} IvySpitBloomStep;

typedef enum IvyDecapLiftStep {
    IVY_DECAP_LIFT_INIT  = 0,
    IVY_DECAP_LIFT_RAISE = 1,
    IVY_DECAP_LIFT_HOLD  = 2
} IvyDecapLiftStep;

typedef enum IvyDecapBiteStep {
    IVY_DECAP_BITE_INIT  = 0,
    IVY_DECAP_BITE_CHOMP = 1,
    IVY_DECAP_BITE_IDLE  = 2
} IvyDecapBiteStep;

typedef enum IvyCeilingLandStep {
    IVY_CEIL_LAND_INIT    = 0,
    IVY_CEIL_LAND_IMPACT  = 1,
    IVY_CEIL_LAND_RECOVER = 2
} IvyCeilingLandStep;

typedef enum IvyPodPulseStep {
    IVY_POD_INIT         = 0,
    IVY_POD_PULSE_EXPAND = 1,
    IVY_POD_PULSE_SHRINK = 2
} IvyPodPulseStep;

typedef enum IvyGrabSprayStep {
    IVY_GRAB_SPRAY_INIT   = 0,
    IVY_GRAB_SPRAY_WAIT   = 1,
    IVY_GRAB_SPRAY_START  = 2,
    IVY_GRAB_SPRAY_STREAM = 3
} IvyGrabSprayStep;

typedef enum IvyVentStandStep {
    IVY_VENT_STAND_INIT      = 0,
    IVY_VENT_STAND_RISE      = 1,
    IVY_VENT_STAND_WAIT_TRIG = 2
} IvyVentStandStep;

typedef enum IvyPlayerGrabStruggleStep {
    IVY_PLGRAB_STRUGGLE_INIT = 0,
    IVY_PLGRAB_STRUGGLE_HOLD = 1,
    IVY_PLGRAB_STRUGGLE_HIT  = 2
} IvyPlayerGrabStruggleStep;

typedef enum IvyPlayerDecapLiftStep {
    IVY_PLDECAP_LIFT_INIT    = 0,
    IVY_PLDECAP_LIFT_RAISE   = 1,
    IVY_PLDECAP_LIFT_SUSPEND = 2
} IvyPlayerDecapLiftStep;

typedef enum IvyPlayerDecapDropStep {
    IVY_PLDECAP_DROP_INIT = 0,
    IVY_PLDECAP_DROP_FALL = 1,
    IVY_PLDECAP_DROP_DONE = 2
} IvyPlayerDecapDropStep;

typedef enum IvyBloodPoolStep {
    IVY_BLOOD_INIT   = 0,
    IVY_BLOOD_EXPAND = 1,
    IVY_BLOOD_DONE   = 2
} IvyBloodPoolStep;

typedef enum IvyDmgResult {
    IVY_DMG_RESULT_NORMAL = 0,
    IVY_DMG_RESULT_DANGER = 1,
    IVY_DMG_RESULT_LETHAL = 2
} IvyDmgResult;

typedef struct {
    u8 pad0[0x19A60];
    s32 stop_flg;
} IvyUpdateGameState;
typedef struct {
    u8 pad0[0x4];
    u8 routine_0;
    u8 pad5[0x23];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    s16 prev_pos_x;
    s16 prev_pos_y;
    s16 prev_pos_z;
    u8 pad3A[0x16A];
    s32 anim_bank_a;
    u8 pad1A8[0x70];
    s32 anim_bank_b;
    u8 pad21C[0x53];
    u8 invuln_flags;
    u8 pad270[0x46];
    u8 bloom_state;
    u8 pad2B7[0xA];
    u8 atk_cooldown_a;
    u8 atk_cooldown_b;
    s8 spit_cooldown;
    u8 pad2C4[0x5];
    u8 turn_cooldown;
    u8 pad2CA[0xE];
    u8 lash_timer;
    u8 pad2D9[0x2];
    u8 sfx_cooldown;
} IvyUpdateWork;
typedef struct {
    u8 spawn_ofs;
    u8 preset_type;
    u16 param_a;
    u16 param_b;
    u16 param_c;
} IvyTendrilSpawnDef;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x310];
        F5_PTR_CELL(void) grab_cb_normal;
        u8 pad314[0x28];
        F5_PTR_CELL(void) grab_cb_poison;
        u8 pad340[0xD0];
        F5_PTR_CELL(void) death_cb_normal;
        u8 pad414[0x28];
        F5_PTR_CELL(void) death_cb_poison;
        u8 pad440[0x15FC];
        u32 system_flg;
    } s18000;
} GameState;
typedef struct {
    u32 flags;
    u8 pad04[0x48];
    s32 world_pos[3];
    u8 pad58[0xD8];
    s16 sway_ofs_x;
    s16 sway_ofs_y;
    s16 sway_step_x;
    s16 sway_step_y;
    s16 sway_amp;
    s16 sway_phase;
    u8 pad13C[0x3C];
} IvyInitPart;
typedef struct {
    u8 target_idx;
    s8 partner_found;
    u8 pad02[9];
    s8 walk_timer;
    u8 pad0C[2];
    u8 tendril_mask;
    s16 half_hp;
    u8 pad12[0xA];
    F5_PTR_CELL(void) partner_actor;
} IvyInitSub;
typedef struct {
    u32 be_flg;
    s32 routine_word;
    u8 enemy_type;
    u8 pad09[0x1F];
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
    u8 pad13C[0x66];
    u8 floor_id;
    u8 pad1A3[7];
    u16 attr_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 pad1E6;
    s32 anim_state;
    u8 pad1EC;
    s8 hp_thresh_c;
    s8 hp_thresh_b;
    s8 hp_thresh_a;
    u16 pad1F0;
    u16 hp;
    u8 pad1F4[0x14];
    s32 shadow_slot;
    u8 pad20C[0x28];
    F5_PTR_CELL(IvyInitPart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(u8) target_actor;
    u8 pad254[8];
    s8 move_flags;
    s8 head_part_idx;
    u8 pad25E[6];
    s16 damage_a;
    s16 pad266;
    s16 damage_b;
    s16 pad26A;
    s16 damage_c;
    u8 pad26E;
    u8 invuln_flags;
    u8 pad270[0x14];
    s32 detect_mode;
    s16 pad288;
    s16 detect_range;
    u8 pad28C[0x28];
    union {
        s32 words[12];
        IvyInitSub sub;
    } ai_extra;
} IvyInitWork;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    u8 pad2C[0x176];
    u8 floor_id;
    u8 pad1A3[7];
    s16 spawn_id;
    u8 pad1AC[0x5C];
    s32 shadow_slot;
    u8 pad20C[0x44];
    F5_PTR_CELL(IvyInitWork) owner;
    u8 pad254[0x60];
    u8 slot_idx;
    u8 preset_type;
    u16 param_a;
    u16 param_b;
    u16 param_c;
    u8 pad2BC[3];
    s8 is_primary;
} IvyTendrilActor;
typedef struct {
    u8 pad0[0x19A78];
    u16 ivy_global_flg;
    u8 pad1[0x19C72 - 0x19A7A];
    s16 player_hp;
} IvyMoveGameState;
typedef struct {
    u8 pad0[5];
    s8 routine_1;
    union {
        u16 h;
        struct {
            u8 b0, b1;
        } b;
    } routine_sub;
    u8 pad8[0x1A2];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[6];
    s16 hp;
    s16 idle_timer;
    u8 pad1F6[0x66];
    u8 move_flags;
    u8 pad25D[0x13];
    s16 ai_timer;
    u8 pad272[0x1A];
    u32 dist_to_player;
    u32 dist_to_partner;
    u8 pad294[0x20];
    u8 target_partner;
    u8 pad2B5[1];
    s8 bloom_state;
    u8 pad2B7[0xA];
    s8 atk_cooldown_a;
    u8 pad2C2[1];
    s8 spit_cooldown;
    u8 pad2C4[5];
    s8 turn_cooldown;
    u8 pad2CA[3];
    u8 facing_flipped;
} IvyIdleWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 ivy_global_flg;
    u8 pad19A7A[0x2C2];
    F5_PTR_CELL(IvyIdleWork) partner_actor;
} IvyIdleGameState;
typedef struct {
    u8 target_partner;
    u8 pad01;
    s8 bloom_state;
    u8 pad03[5];
    s8 walk_phase;
    u8 pad09[2];
    u8 walk_timer;
    u8 pad0C;
    s8 atk_cooldown_a;
    u8 pad0E;
    s8 spit_cooldown;
    u8 pad10[5];
    u8 turn_cooldown;
} IvyWalkSub;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct {
            u16 h0, h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    s16 rot_y;
    u8 pad68[0x142];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[8];
    s16 walk_wait_timer;
    u8 pad1F6[0x66];
    u8 move_flags;
    u8 pad25D[3];
    s16 route_tgt_x;
    s16 route_tgt_z;
    u8 pad264[0xC];
    s16 ai_timer;
    u8 pad272[0x42];
    IvyWalkSub ai_sub;
    u8 pad2CA[3];
    u8 facing_flipped;
} IvyWalkWork;
typedef struct {
    u8 pad00[0x19A78];
    u16 ivy_global_flg;
    u8 pad19A7A[0x19D3C - 0x19A7A];
    F5_PTR_CELL(IvyWalkWork) partner_actor;
} IvyWalkGameState;
typedef struct {
    u8 pad00[5];
    u8 routine_1;
    s16 routine_sub;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pad2C;
    s32 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x18A];
    s16 hp;
    u8 pad1F4[0x98];
    s32 dist_to_player;
    s32 dist_to_partner;
    u8 pad294[0x20];
    u8 target_partner;
    u8 pad2B5[0x18];
    u8 facing_flipped;
    u8 turn_dir;
} IvyWalkTransWork;
typedef struct {
    u8 pad00[0x19D3C];
    F5_PTR_CELL(IvyWalkTransWork) partner_actor;
} IvyWalkTransGameState;
typedef struct {
    u8 pad0[0x5A];
    s16 rot_y;
    u8 pad5C[0x11C];
} IvyPartRotY;
typedef struct {
    u8 pad0[0x19A78];
    u16 ivy_global_flg;
    u8 pad19A7A[0x2C2];
    F5_PTR_CELL(u8) partner_actor;
} IvySelectAtkGameState;
typedef struct {
    u8 pad[0x19A78];
    u16 ivy_global_flg;
} IvyTurnStepGameState;
typedef struct {
    u8 pad0[2];
    s8 bloom_state;
} IvyTurnStepSub;
typedef struct {
    u32 be_flg;
    u8 pad4[3];
    u8 routine_3;
    u8 pad8[0x128];
    u16 col_ofs_x;
    u8 pad132[0xAE];
    u16 vel_x;
    u8 pad1E2[6];
    s32 anim_state;
    u8 pad1EC[0x70];
    u8 move_flags;
    u8 pad25D[0x57];
    IvyTurnStepSub sub;
    u8 pad2B7[0x16];
    u8 facing_flipped;
} IvyTurnStepWork;
typedef struct {
    u8 pad[0x19D3C];
    F5_PTR_CELL(s32) partner_actor;
} IvyTurnFlipGameState;
typedef struct {
    u8 pad[0x19A78];
    u16 ivy_global_flg;
} IvyTurnPivotGameState;
typedef struct {
    u8 pad0[5];
    s8 routine_1;
    union {
        u16 half;
        struct {
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } sub;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x18C];
    s16 turn_timer;
    s16 turn_step;
    u8 pad1F8[0xBC];
    u8 target_partner;
} IvyRotateUnstuckWork;
typedef struct {
    u8 pad0[0x19D3C];
    F5_PTR_CELL(IvyRotateUnstuckWork) partner_actor;
} IvyRotateUnstuckGameState;
typedef struct {
    u8 pad[0x19A78];
    u16 ivy_global_flg;
} IvyWhipStartGameState;
typedef struct {
    u8 pad0[6];
    u16 routine_sub;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0xFC];
    u16 col_ofs_x;
    u8 pad132[0xAE];
    u16 vel_x;
    u8 pad1E2[0x24];
    s8 whip_hit_done;
    u8 pad207[0xD];
    F5_PTR_CELL(u32) step_tbl_ptr;
    u8 pad218[0x9C];
    u8 target_partner;
    u8 pad2B5[0x21];
    u8 whip_sub_a;
    u8 whip_sub_b;
} IvyWhipSwingWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 ivy_global_flg;
    u8 pad19A7A[0x2C2];
    F5_PTR_CELL(IvyWhipSwingWork) partner_actor;
} IvyWhipSwingGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} IvySpitVec16;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct {
            s16 h0;
            s16 h2;
        } h;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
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
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x178];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[0x38];
    s32 anim_bank_a;
    s32 anim_bank_b;
    u8 pad22C[0x24];
    F5_PTR_CELL(void) grapple_actor;
    u8 pad254[8];
    u8 move_flags;
    u8 pad25D[0x12];
    u8 invuln_flags;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x31];
    s8 atk_cooldown_a;
    u8 pad2C2;
    u8 spit_cooldown;
    u8 pad2C4[9];
    u8 facing_flipped;
} IvyDecapAlignWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 ivy_global_flg;
} IvyDecapAlignGameState;
typedef struct {
    u8 pad[0x19A3C];
    s32 system_flg;
} IvyDecapLiftGameState;
typedef struct {
    u32 flags;
    u8 pad04[0x174];
} IvyDecapPart;
typedef struct {
    u8 pad00[8];
    u8 actor_id;
    u8 pad09[0x22B];
    F5_PTR_CELL(IvyDecapPart) parts;
} IvyDecapPlayer;
typedef struct {
    u8 pad00[7];
    u8 routine_3;
    u8 pad08[0x1E0];
    s32 anim_state;
    u8 pad1EC[0x28];
    F5_PTR_CELL(u32) step_tbl_ptr;
    u8 pad218[0xA0];
    s8 petal_mode;
    s16 petal_angle;
} IvyDecapBiteWork;
typedef struct {
    u8 pad[0x19A78];
    u16 ivy_global_flg;
} IvyBloomGameState;
typedef struct {
    u8 pad0[2];
    s8 bloom_state;
    u8 pad3[0xF];
    s8 saved_r1;
    u8 saved_r2;
    s8 saved_r3;
} IvyBloomSub;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad8[0x1E0];
    s32 anim_state;
    u8 pad1EC[0x70];
    u8 move_flags;
    u8 pad25D[0x12];
    u8 invuln_flags;
    u8 pad270[0x44];
    IvyBloomSub sub;
    u8 pad2C9[4];
    u8 facing_flipped;
} IvyBloomWork;
typedef struct {
    u8 pad0[0x19D3C];
    F5_PTR_CELL(void) partner_actor;
} IvyCeilingGameState;
typedef struct IvyGrabCatchWork IvyGrabCatchWork;
struct IvyGrabCatchWork {
    u32 be_flg;
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x180];
    s32 anim_state;
    u8 pad1EC[8];
    s16 grab_timer;
    s16 spray_timer;
    u8 pad1F8[0x2C];
    s32 anim_bank_a;
    s32 anim_bank_b;
    u8 pad22C[0x24];
    F5_PTR_CELL(IvyGrabCatchWork) grapple_actor;
    u8 pad254[8];
    u8 move_flags;
    u8 pad25D[0x12];
    u8 invuln_flags;
    u8 pad270[0x46];
    u8 bloom_state;
    u8 pad2B7[1];
    u8 petal_mode;
    u8 pad2B9[6];
    u8 grab_phase;
    u8 grab_sub;
    u8 atk_cooldown_a;
    u8 pad2C2[1];
    u8 spit_cooldown;
    u8 pad2C4[9];
    u8 facing_flipped;
    u8 pad2CE[0xE];
    u8 grab_hold_timer;
};
typedef struct {
    s32 flags;
    u8 pad04[4];
    u8 local_mtx[0x30];
    u8 world_mtx[0x14];
    s32 world_pos[3];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    s32 tint_color;
    u8 pad64[0xCC];
    u16 dir_yaw;
    s16 vel_y;
    s16 vel_xz;
    s16 step_a;
    s16 step_b;
    u8 pad13A[2];
    s16 gravity;
    u8 pad13E[0x3A];
} IvyPart;
typedef struct {
    u8 pad00[4];
    u16 radius_x;
    u16 radius_z;
} IvyShadowSlot;
typedef struct IvyActorWork IvyActorWork;
typedef struct {
    u8 target_partner;
    u8 has_partner;
    s8 bloom_state;
    u8 pad03;
    u8 petal_active;
    s8 whip_hit_window;
    u16 petal_angle;
    u8 whip_cd;
    u8 grab_cd;
    u8 spit_cd;
    u8 lash_cd;
    u8 spit_param;
    u8 tendril_cmd;
    u8 tendril_mask;
    u8 tendril_slot;
    s16 half_hp;
    u8 petal_bloom_state;
    u8 petal_bloom_done;
    u8 petal_bloom_speed;
    u8 vent_turn_cd;
    u8 saved_r1;
    u8 saved_r2;
    u8 saved_r3;
    u8 facing_flipped;
    u8 turn_lock_timer;
    u8 blood_pool_step;
    F5_PTR_CELL(IvyActorWork) partner_actor;
    u16 burn_flags;
    u8 lash_slot_timers[2];
    u8 spark_timer;
    u8 charred_flag;
    u8 spit_mode;
    u8 explosion_cd;
    u8 grab_active_flg;
} IvyAiSub;
struct IvyActorWork {
    s32 be_flg;
    union {
        s32 w;
        struct {
            u16 h0;
            s16 h2;
        } h;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 enemy_type;
    u8 pad09[0xB];
    u8 local_mtx[0x14];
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
    u8 pad34[0x30];
    s16 rot_x;
    u16 rot_y;
    s16 rot_z;
    u8 pad6A[0xC6];
    s16 col_ofs_x;
    u8 pad132[0x70];
    u8 floor_id;
    u8 pad1A3[7];
    u16 attr_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            s8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[6];
    s16 hp;
    s16 phase_timer;
    u16 grab_dist_ofs;
    u8 pad1F8[0xE];
    s8 action_sub_cnt;
    s8 hit_delay_cnt;
    F5_PTR_CELL(IvyShadowSlot) shadow_slot;
    u8 pad20C[6];
    u16 pod_scale;
    F5_PTR_CELL(s32) step_tbl_ptr;
    u8 pad218[0x1C];
    F5_PTR_CELL(IvyPart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(IvyActorWork) grapple_actor;
    u8 pad254[8];
    u8 move_flags;
    s8 head_part_idx;
    s16 ground_y;
    u8 pad260[0xE];
    u8 hit_count;
    u8 invuln_flags;
    s16 script_trigger;
    u8 pad272[0x1A];
    u32 dist_to_player;
    u32 dist_to_partner;
    u8 pad294[0x20];
    IvyAiSub ai_sub;
};
typedef struct {
    u16 part_id;
    s16 radius;
} IvyWhipHitDef;
typedef struct {
    u32 be_flg;
    u8 routine_0;
    u8 routine_1;
    union {
        u16 w;
        struct {
            u8 routine_2;
            u8 routine_3;
        } b;
    } st;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0xCE];
    s16 col_rad;
    s16 col_height;
    u8 pad13A[0xAE];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[0x6];
    s16 hp;
    s16 grab_timer;
    s16 spray_timer;
    u8 pad1F8[0xE];
    s8 spray_cnt;
    s8 acid_tick;
    u8 pad208[0x2C];
    F5_PTR_CELL(IvyPart) parts;
    u8 pad238[0x89];
    u8 atk_cooldown_a;
    u8 pad2C2;
    u8 spit_cooldown;
    u8 pad2C4[0x9];
    u8 facing_flipped;
    u8 pad2CE[0xE];
    u8 grab_hold_timer;
} IvyGrabSprayWork;
typedef struct {
    u8 pad0[0x19A3C];
    u32 system_flg;
    u8 pad1[0x19A78 - 0x19A40];
    u16 ivy_global_flg;
} IvyGrabSprayGameState;
typedef struct {
    u8 pad[0x19A78];
    u16 ivy_global_flg;
} IvyGrabRelGameState;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad8[0x128];
    s16 col_ofs_x;
    u8 pad132[0xB6];
    s32 anim_state;
    u8 pad1EC[0x82];
    u8 hit_count;
    u8 pad26F[0x39];
    s32 saved_be_flg;
    s16 saved_rot_y;
    u8 pad2AE[0x13];
    s8 atk_cooldown_a;
    u8 pad2C2[1];
    s8 spit_cooldown;
    u8 pad2C4[9];
    u8 facing_flipped;
    u8 pad2CE[0xB];
    u8 knockback_flag;
} IvyDmgKnockbackWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 ivy_global_flg;
} IvyDmgKnockbackGameState;
typedef struct {
    u8 pad[0x19A78];
    u16 ivy_global_flg;
} IvyDieStartGameState;
typedef struct {
    u8 pad0[0x1962];
    u8 gore_flags;
} IvyGoreSaveHi;
typedef struct {
    u8 pad00[5]; u8 routine_1; u8 routine_2;
    u8 pad07[0x255]; u8 move_flags;
    u8 pad25D[0x11]; u8 hit_count;
    u8 pad26F[0x6A]; u8 knockback_flag;
} IvyDieShotgunWork;
typedef struct {
    u8 pad[0x19A78];
    u16 ivy_global_flg;
} IvyDieFireGameState;
typedef struct { u8 pad0[0x19A5C]; s32 status_flg; u8 pad1[0x2DC]; F5_PTR_CELL(void) partner_actor; } IvySelectTargetGameState;
typedef struct { u8 pad0[0x28C]; s32 dist_to_player; s32 dist_to_partner; u8 pad1[0x20]; s8 target_partner; } IvySelectTargetWork;
typedef struct {
    u8 pad00[0x4C];
    u8 world_pos[0x12C];
} IvyHitTargetPart;
typedef struct {
    u8 pad00[0x28];
    u8 pos_buf[0x17A];
    u8 floor_id;
    u8 pad1A3[0x4F];
    s16 hp;
    u8 pad1F4[0x40];
    F5_PTR_CELL(IvyHitTargetPart) parts;
    u8 pad238[0x37];
    u8 invuln_flags;
    u8 pad270[0x49];
    u8 hit_part_mode;
    u8 pad2BA[0x13];
    u8 facing_flipped;
    u8 pad2CE[6];
    u16 hit_damage;
} IvyHitTargetWork;
typedef struct {
    u8 pad00[0x19A78];
    u16 ivy_global_flg;
} IvyHitTargetGameState;
typedef struct { u8 pad0[0x1A5C]; s32 status_flg; u8 pad1[0x1D3C - 0x1A60]; F5_PTR_CELL(s32) partner_actor; } IvyWhipHitGameStateHi;
typedef struct {
    u8 pad0[8];
    u8 local_mtx[0x50];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[0x11A];
} IvyPetalPart;
typedef struct {
    u8 pad0[0x19A78];
    u16 ivy_global_flg;
    u8 pad1[0x19D3C - 0x19A7A];
    F5_PTR_CELL(void) partner_actor;
} IvyLashGameState;
typedef struct {
    u8 pad0[0xB];
    u8 lash_cooldown;
    u8 padC;
    u8 lash_state;
    u8 padE;
    u8 lash_slot_idx;
    u8 pad10[0x11];
    u8 lash_slot_timers[4];
} IvyLashSub;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0x16];
    s16 world_x_lo;
    u8 pad50[2];
    s16 world_y_lo;
    u8 pad54[2];
    s16 world_z_lo;
    u8 pad58[0x120];
} IvySpawnEspPart;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x200];
    F5_PTR_CELL(IvySpawnEspPart) parts;
    u8 pad238[0x7C];
    u8 target_partner;
} IvySpawnEspWork;
typedef struct {
    u8 pad[0x19D3C];
    F5_PTR_CELL(IvySpawnEspWork) partner_actor;
} IvySpawnEspGameState;
typedef struct {
    u8 world_space_flg;
    u8 esp_seq_base;
    u16 esp_seq_ofs;
    u16 esp_param;
} IvyEspDefEntry;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct {
    u8 pad0[0x5A];
    u16 rot_y;
    u8 pad1[0xD4];
    u16 yaw_ofs;
    u8 pad2[0x46];
} IvyGrabPosPart;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad1[0x30];
    s16 rot_x;
    u16 rot_y;
    s16 rot_z;
    u8 pad2[0x1CA];
    F5_PTR_CELL(IvyGrabPosPart) parts;
    u8 pad3[0x25];
    u8 head_part_idx;
    u8 pad4[0x6F];
    u8 facing_flipped;
} IvyGrabPosWork;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad00[0x4C];
    s32 world_x;
    s32 pad50;
    s32 world_z;
    u8 pad58[0xD8];
    u16 yaw_ofs;
    u8 pad132[0x46];
} IvyPartDistPart;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pad2C;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(IvyPartDistPart) parts;
    u8 pad238[0x25];
    u8 head_part_idx;
} IvyPartDistWork;
typedef struct {
    s32 be_flg;
    u8 pad4[9];
    u8 coll_hit_idx;
    u8 padE[0x1A];
    s32 pos_x;
} IvyCollEntity;
typedef F5_PTR_CELL(IvyCollEntity) IvyCollEntityPtrCell;
typedef struct {
    u8 pad[0x1828C];
    F5_PTR_CELL(IvyCollEntityPtrCell) enemy_list_end;
} IvyCollGameState;

extern u8 k_ivy_fx_part_id_tbl[];
typedef void (*k_ivy_main_state_tbl_PcFn)(IvyUpdateWork *, s32, s32);
extern F5_FPTR_CELL(k_ivy_main_state_tbl_PcFn) k_ivy_main_state_tbl[];
extern u16 k_ivy_normal_hp_tbl[];
extern u16 k_ivy_easy_hp_tbl[];
extern IvyTendrilSpawnDef k_ivy_tendril_spawn_defs[];
extern u8 k_ivy_tendril_spawn_presets[][4];
extern u8 k_ivy_init_substate_tbl[];
typedef s32 (*IvyStateArgsFn)(void *, s32, s32);
typedef s32 (*IvyDispatchFn)();
typedef void (*IvyActorFn)(void *);
typedef s32 (*IvyPetalBloomFn)(void *, void *);

extern u8 g_game_state[];
extern u8 g_player_actor[];
extern u8 g_common_flags;
extern F5_FPTR_CELL(IvyStateArgsFn) k_ivy_move_state_tbl[];
extern u8 k_ivy_attack_cooldown_tbl[];
extern F5_FPTR_CELL(IvyDispatchFn) k_ivy_whip_attack_tbl[];
extern F5_FPTR_CELL(IvyDispatchFn) k_ivy_spit_acid_tbl[];
extern u8 k_ivy_spit_cooldown_tbl[];
extern F5_FPTR_CELL(IvyStateArgsFn) k_ivy_decapitate_tbl[];
typedef void (*k_ivy_ceiling_ambush_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_ivy_ceiling_ambush_tbl_PcFn) k_ivy_ceiling_ambush_tbl[];
extern F5_FPTR_CELL(IvyActorFn) k_ivy_grab_attack_tbl[];
extern F5_FPTR_CELL(IvyDispatchFn) k_ivy_vent_emerge_tbl[];
typedef void (*k_ivy_damage_weapon_tbl_PcFn)(void *);
extern F5_FPTR_CELL(k_ivy_damage_weapon_tbl_PcFn) k_ivy_damage_weapon_tbl[];
extern u8 k_ivy_gunshot_fx_part_tbl[];
typedef void (*k_ivy_death_weapon_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_ivy_death_weapon_tbl_PcFn) k_ivy_death_weapon_tbl[];
extern IvyGoreSaveHi g_game_state_save_hi;
extern F5_FPTR_CELL(IvyDispatchFn) k_ivy_pl_grab_tbl[];
extern F5_FPTR_CELL(IvyDispatchFn) k_ivy_pl_death_tbl[];
extern F5_FPTR_CELL(IvyPetalBloomFn) k_ivy_petal_bloom_tbl[];
extern IvyWhipHitGameStateHi g_game_state_hi;
extern IvyWhipHitDef k_ivy_whip_hit_part_tbl[];
extern s32 k_gte_identity_mtx;
extern IvyEspDefEntry k_ivy_esp_def_tbl[];
extern F5_PTR_CELL(IvyCollEntity) g_enemy_ptr_list[];

extern void col_resolve_actor_all(IvyUpdateWork *);
extern void col_check_actor_bg(IvyUpdateWork *, s32);
extern u8 *em_mgr_spawn_enemy(u8);
extern void shadow_alloc_slot(void *, u32, u32, s32, void *);
extern s32 em_util_find_active_by_type(void *, void *, s32, s32);
extern s32 bitflag_test(void *, u32);
extern void ik_update_head_yaw_only(void *, s16);
extern s32 blk_path_update_enemy_route(IvyWalkWork *, s32 *, s32, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s32 actor_check_struggle_input(void);
extern void actor_set_defeated_flag(void *);
extern void sndmgr_queue_sfx_3d(u32, void *);
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void shadow_set_slot_color(void *, s32);
extern s32 actor_within_xz_dist(void *, void *, s32);
extern s32 partner_ai_apply_damage(IvyHitTargetWork *, u8, s32);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 sca_check_actor_collision(void *, s32, s32, u32);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern s32 col_actor_vs_actor(IvyCollEntity *, IvyCollEntity *);
extern void col_update_actor_cylinders(IvyCollEntity *, void *);
extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi(void *, void *);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern void actor_trigger_anim_sfx(void *);
extern s32 esp_spawn_basic(u32, s32, void *, void *);
extern s32 gte_sqrt_u32(s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);
void ivy_check_burn_death(IvyActorWork *actor);
void ivy_walk_check_transitions(IvyWalkTransWork *actor);
void ivy_select_attack(void *actor_raw);
void ivy_turn_step(IvyTurnStepWork *actor, s32 anim_a, s32 anim_b);
void ivy_finish_turn_flip(IvyActorWork *actor);
void ivy_turn_pivot(IvyActorWork *actor, s32 anim_a, s32 anim_b);
void ivy_whip_finish(IvyActorWork *actor);
void ivy_spit_finish(IvyActorWork *actor, s32 anim_a, s32 anim_b);
void ivy_die_start(IvyActorWork *actor, s32 anim_a, s32 anim_b);
void ivy_die_fall(IvyActorWork *actor, s32 anim_a, s32 anim_b);
void ivy_die_dismember_start(IvyActorWork *actor, s32 anim_a, s32 anim_b);
void ivy_fade_part_tint(IvyActorWork *actor);
void ivy_player_grab_update(IvyActorWork *player);
void ivy_player_death_update(IvyActorWork *player);
void ivy_expand_blood_pool(IvyActorWork *actor);
void ivy_update_petal_bloom(IvyActorWork *actor);
void *ivy_select_target(IvySelectTargetWork *actor);
s32 ivy_check_whip_hit(void *actor);
void ivy_apply_hit_stagger(IvyActorWork *target, u8 hit_side);
void ivy_apply_kill(IvyActorWork *target);
void ivy_apply_petal_rotations(IvyActorWork *actor);
s32 ivy_check_half_hp_bloom(IvyActorWork *actor);
s32 ivy_trigger_tendril_lash(IvyActorWork *actor);
void ivy_spawn_esp(IvySpawnEspWork *actor, u8 part_idx, u8 esp_idx);
s32 ivy_check_part_wall_hit(IvyActorWork *actor, s32 part_idx, s32 radius);
s16 ivy_direction_check(IvyActorWork *actor, s32 target_x, s32 target_z, s32 turn_step);
void ivy_update_part_matrices(IvyActorWork *actor);
void ivy_position_grabbed_player(IvyGrabPosWork *player, IvyGrabPosWork *grabber, s32 dist);
s16 ivy_check_part_to_player(IvyPartDistWork *actor, u32 part_idx, s16 turn_step, s32 *out_dist);
void ivy_check_entity_collision(IvyCollEntity *actor);

void ivy_update(IvyUpdateWork *actor) {
    if (((IvyUpdateGameState *)g_game_state)->stop_flg & IVY_STOP_FLG_FREEZE) {
        return;
    }
    if (actor->atk_cooldown_a != 0) {
        actor->atk_cooldown_a = 0;
        actor->spit_cooldown = 0;
    }
    if (actor->invuln_flags & BIT_MASK_7) {
        actor->invuln_flags--;
    }
    if (actor->sfx_cooldown != 0) {
        actor->sfx_cooldown--;
    }
    F5_FPTR_GET(k_ivy_main_state_tbl[actor->routine_0], k_ivy_main_state_tbl_PcFn)(actor, actor->anim_bank_a, actor->anim_bank_b);
    if (actor->lash_timer != 0) {
        actor->lash_timer--;
        ivy_spawn_esp((IvySpawnEspWork *)actor, k_ivy_fx_part_id_tbl[actor_rand_u8() & BIT_MASK_4], 9);
    }
    if (actor->bloom_state != 0) {
        ivy_check_entity_collision((IvyCollEntity *)actor);
    } else {
        col_resolve_actor_all(actor);
    }
    col_check_actor_bg(actor, FX_QUARTER);
    ivy_update_part_matrices((IvyActorWork *)actor);
    if (actor->pos_x == actor->prev_pos_x && actor->pos_z == actor->prev_pos_z) {
        actor->turn_cooldown++;
    } else {
        actor->turn_cooldown = 0;
    }
}

void ivy_init(IvyInitWork *actor, s32 anim_a, s32 anim_b) {
    IvyInitSub *s4 = &actor->ai_extra.sub;
    u8 i;
    s32 pen;
    IvyInitPart *p;
    u8 *tbl;
    s32 rnd;

    {
        u32 b = k_ivy_init_substate_tbl[actor->attr_flags & BIT_MASK_4];
        actor->damage_c = 0;
        actor->damage_b = 0;
        actor->damage_a = 0;
        actor->routine_word = (b << IVY_WORD_SHIFT_16) + RE2_RTN_MOVE_0;
    }
    for (i = 0; i < IVY_AI_EXTRA_WORDS; i++) {
        actor->ai_extra.words[i] = 0;
    }
    actor->vel_x = 0;
    actor->vel_y = 0;
    actor->vel_z = 0;
    if (((GameState *)g_game_state)->s18000.system_flg & IVY_SYS_FLG_EASY_MODE) {
        pen = IVY_HP_GAS_PENALTY_EASY;
        actor->hp = k_ivy_easy_hp_tbl[actor_rand_u8() & BIT_MASK_4];
    } else {
        pen = IVY_HP_GAS_PENALTY_NORMAL;
        actor->hp = k_ivy_normal_hp_tbl[actor_rand_u8() & BIT_MASK_4];
    }
    actor->hp += actor_rand_u8() & 3;
    if (bitflag_test(&g_common_flags, IVY_COMMON_FLG_GAS_WEAKENED) != 0) {
        actor->hp -= pen;
    }
    actor->hp_thresh_c = IVY_HP_THRESH_DEFAULT;
    actor->hp_thresh_b = IVY_HP_THRESH_DEFAULT;
    actor->hp_thresh_a = IVY_HP_THRESH_DEFAULT;
    s4->half_hp = (s16)actor->hp >> 1;
    if ((F5_PTR_ADDR(actor) << 1) & 1U) { actor->vel_x = i; }
    F5_PTR_SET(actor->target_actor, u8, &g_common_flags - IVY_TARGET_PTR_COMMON_OFS);
    actor->head_part_idx = IVY_PART_HEAD;
    i = 0;
    actor->move_flags = 0;
    p = &F5_PTR_GET(actor->parts, IvyInitPart)[IVY_PART_HEAD];
    actor->be_flg |= IVY_BE_FLG_INIT_MASK;
    p->sway_step_x = IVY_HEAD_SWAY_STEP_X;
    p->sway_amp = ANGLE_45;
    p->sway_ofs_x = 0;
    p->sway_ofs_y = 0;
    p->sway_step_y = 0;
    p->sway_phase = 0;
    actor->detect_mode = 1;
    actor->col_ofs_x = IVY_COL_OFS_X;
    actor->col_ofs_z = IVY_COL_OFS_Z;
    actor->col_rad = IVY_COL_RAD;
    actor->col_height = IVY_COL_HEIGHT;
    actor->col_ofs_y = 0;
    actor->col_depth = IVY_COL_DEPTH;
    actor->col_w = IVY_COL_SIZE;
    actor->col_h = IVY_COL_SIZE;
    actor->detect_range = IVY_COL_SIZE;
    while (i < IVY_PART_COUNT) {
        p = &F5_PTR_GET(actor->parts, IvyInitPart)[i];
        p->flags |= S16_SIGN_BIT;
        i++;
    }
    s4->partner_found = em_util_find_active_by_type(actor, &s4->partner_actor, EM_ID_IVY, 1);
    do { do { s4->walk_timer = IVY_WALK_PAUSE_FRAMES; } while (0); } while (0);
    tbl = k_ivy_tendril_spawn_presets[actor_rand_u8() & 3];
    {
        u32 r = actor_rand_u8();
        IvyTendrilSpawnDef *tbase;
        i = 0;
        do { tbase = k_ivy_tendril_spawn_defs; } while (0);
        do { rnd = r & 3; } while (0);
    do {
        s32 ok;
        IvyTendrilSpawnDef *t;
        IvyTendrilActor *sub;
        {
            s32 attr_bit = actor->attr_flags & IVY_ATTR_FLG_THREE_TENDRILS;
            s32 ii = i;
            if (attr_bit) {
                ok = ii < 3;
            } else {
                ok = ii < 4;
            }
        }
        if (!ok) {
            break;
        }
        t = F5_PTR(IvyTendrilSpawnDef, (u32)(*tbl++ * sizeof(IvyTendrilSpawnDef)) + F5_PTR_ADDR(tbase));
        sub = (IvyTendrilActor *)em_mgr_spawn_enemy(EM_ID_IVY_TENDRIL);
        if (sub != 0) {
            s32 idx = i;
            s32 bit = 1;
            sub->spawn_id = t->spawn_ofs + 1;
            sub->preset_type = t->preset_type;
            sub->param_a = t->param_a;
            sub->param_b = t->param_b;
            sub->param_c = t->param_c;
            F5_PTR_SET(sub->owner, IvyInitWork, actor);
            sub->floor_id = actor->floor_id;
            sub->is_primary = (idx == rnd);
            sub->slot_idx = i;
            if ((F5_PTR_ADDR(sub) << 1) & 1U) {
                bit = 0;
            }
            s4->tendril_mask |= bit << idx;
            shadow_alloc_slot(&sub->shadow_slot, 0, IVY_SHADOW_TENDRIL_SIZE, 0, &sub->pos_x);
        }
        do { i++; } while (0);
    } while (1);
    }
    actor->attr_flags &= IVY_ATTR_FLG_CLEAR_PRESET;
    if (actor->enemy_type == EM_ID_IVY) {
        F5_PTR_SET(((GameState *)g_game_state)->s18000.grab_cb_normal, void, ivy_player_grab_update);
        F5_PTR_SET(((GameState *)g_game_state)->s18000.death_cb_normal, void, ivy_player_death_update);
    } else {
        F5_PTR_SET(((GameState *)g_game_state)->s18000.grab_cb_poison, void, ivy_player_grab_update);
        F5_PTR_SET(((GameState *)g_game_state)->s18000.death_cb_poison, void, ivy_player_death_update);
    }
    switch (actor->attr_flags) {
    case IVY_SPAWN_CEILING_DIST:
    case IVY_SPAWN_CEILING_EVENT:
        actor->anim_state = IVY_ANIM_CEIL_HANG;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
        actor->be_flg |= IVY_BE_FLG_CEIL_INIT;
        actor->invuln_flags |= S8_SIGN_BIT;
        shadow_alloc_slot(&actor->shadow_slot, IVY_SHADOW_CEIL_OFS, IVY_SHADOW_CEIL_SIZE, 0, F5_PTR_GET(actor->parts, IvyInitPart)[IVY_PART_TORSO].world_pos);
        break;
    case IVY_SPAWN_POD_DORMANT:
        actor->be_flg &= IVY_BE_FLG_POD_CLEAR;
        shadow_alloc_slot(&actor->shadow_slot, IVY_SHADOW_POD_OFS, IVY_SHADOW_POD_SIZE, 0, &actor->pos_x);
        actor->col_ofs_x = IVY_POD_COL_OFS_X;
        actor->col_ofs_y = IVY_POD_COL_OFS_Y;
        actor->col_rad = IVY_POD_COL_RAD;
        actor->col_height = IVY_POD_COL_HEIGHT;
        break;
    default:
        actor->anim_state = 0;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
        shadow_alloc_slot(&actor->shadow_slot, IVY_SHADOW_NORM_OFS, IVY_SHADOW_NORM_SIZE, 0, F5_PTR_GET(actor->parts, IvyInitPart)[IVY_PART_TORSO].world_pos);
        break;
    }
    actor->be_flg |= IVY_BE_FLG_ACTIVE_EXTRA;
}

void ivy_move(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    u8 cur_whip_cd;
    u8 cur_grab_cd;
    u8 cur_spit_cd;
    u8 lash_timer_0;
    u8 lash_timer_1;
    u8 turn_lock;
    IvyAiSub *sub;

    sub = &actor->ai_sub;
    cur_whip_cd = sub->whip_cd;
    if (cur_whip_cd != 0) {
        sub->whip_cd = cur_whip_cd - 1;
    }
    cur_grab_cd = sub->grab_cd;
    if (cur_grab_cd != 0) {
        sub->grab_cd = cur_grab_cd - 1;
    }
    cur_spit_cd = sub->spit_cd;
    if (cur_spit_cd != 0) {
        sub->spit_cd = cur_spit_cd - 1;
    }
    lash_timer_0 = sub->lash_slot_timers[0];
    if (lash_timer_0 != 0) {
        sub->lash_slot_timers[0] = lash_timer_0 - 1;
    }
    lash_timer_1 = sub->lash_slot_timers[1];
    if (lash_timer_1 != 0) {
        sub->lash_slot_timers[1] = lash_timer_1 - 1;
    }
    turn_lock = sub->turn_lock_timer;
    if (turn_lock != 0) {
        sub->turn_lock_timer = turn_lock - 1;
    }
    ivy_select_target((IvySelectTargetWork *)actor);
    F5_FPTR_GET(k_ivy_move_state_tbl[actor->routine.b.r1], IvyStateArgsFn)(actor, anim_a, anim_b);
    ivy_trigger_tendril_lash(actor);
    ivy_update_petal_bloom(actor);
    ik_update_head_yaw_only(actor, (s16) (actor->rot_y + (actor->ai_sub.facing_flipped << IVY_HALF_TURN_SHIFT)));
    ivy_apply_petal_rotations(actor);
    actor->ai_sub.saved_r1 = actor->routine.b.r1;
    actor->ai_sub.saved_r2 = actor->routine.b.r2;
    actor->ai_sub.saved_r3 = actor->routine.b.r3;
    if (sub->has_partner != 0) {
        if (F5_PTR_GET(sub->partner_actor, IvyActorWork)->hp < 0) {
            sub->has_partner = 0U;
        }
    }
    if ((((IvyMoveGameState *)g_game_state)->ivy_global_flg & IVY_GLOBAL_FLG_DANGER) && (((IvyMoveGameState *)g_game_state)->player_hp > 0)) {
        ((IvyMoveGameState *)g_game_state)->ivy_global_flg &= IVY_GLOBAL_FLG_DANGER_CLR;
    }
}

void ivy_idle(IvyIdleWork *actor, s32 anim_a, s32 anim_b) {
    IvyIdleWork *pl;

    if (actor->target_partner != 0) {
        pl = F5_PTR_GET(((IvyIdleGameState *)g_game_state)->partner_actor, IvyIdleWork);
    } else {
        pl = (IvyIdleWork *)g_player_actor;
    }
    switch (actor->routine_sub.b.b0) {
    case IVY_IDLE_INIT:
        if (actor->attr_flags == IVY_ATTR_WAIT_SCRIPT) {
            if (actor->ai_timer == 0) {
                return;
            }
            actor->attr_flags &= ANGLE_MASK;
        }
        actor->routine_sub.b.b0 = IVY_IDLE_WAIT_RANGE;
        actor->atk_cooldown_a = 1;
        actor->spit_cooldown = 3;
        actor->anim_state = ((actor->facing_flipped * IVY_ANIM_FLIP_STRIDE) << IVY_WORD_SHIFT_24) + IVY_ANIM_BLEND_3F;
        actor->move_flags |= 2;
        ((IvyIdleGameState *)g_game_state)->ivy_global_flg &= IVY_GLOBAL_FLG_ATTACKING_CLR;
        actor->bloom_state = 1;
    case IVY_IDLE_WAIT_RANGE:
        if ((actor->target_partner ? (actor->dist_to_partner & IVY_PARTNER_DIST_MASK) : actor->dist_to_player) < IVY_DIST_IDLE_WAKE) {
            if (pl->hp >= 0) {
                actor->routine_sub.b.b0 = IVY_IDLE_ALERT_DELAY;
                actor->idle_timer = IVY_IDLE_ALERT_FRAMES;
                actor->atk_cooldown_a = 3;
                actor->spit_cooldown = 3;
                actor->move_flags &= IVY_MOVE_FLG_LOCK_CLR;
            }
        }
        break;
    case IVY_IDLE_ALERT_DELAY:
        if (--actor->idle_timer == 0) {
            actor->routine_1 = 1;
            actor->routine_sub.h = 0;
            actor->turn_cooldown = 0;
        }
        break;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
    ivy_check_half_hp_bloom((IvyActorWork *)actor);
    ivy_check_burn_death((IvyActorWork *)actor);
}

void ivy_check_burn_death(IvyActorWork *actor) {
    if (actor->ai_sub.burn_flags == S16_SIGN_BIT) {
        if (actor->ai_sub.charred_flag == 0) {
            actor->routine.w = IVY_RTN_BURN_DEATH;
            return;
        }
        actor->routine.w = IVY_RTN_CORPSE;
    }
}

void ivy_walk(IvyWalkWork *actor, s32 anim_a, s32 anim_b) {
    IvyWalkWork *target;
    IvyWalkSub *sub;

    if (actor->ai_sub.target_partner != 0) {
        target = F5_PTR_GET(((IvyWalkGameState *)g_game_state)->partner_actor, IvyWalkWork);
    } else {
        target = (IvyWalkWork *)g_player_actor;
    }
    sub = &actor->ai_sub;
    switch (actor->routine.b.b2) {
    case IVY_WALK_INIT:
        if (actor->attr_flags == IVY_ATTR_WAIT_SCRIPT) {
            if (actor->ai_timer == 0) {
                return;
            }
            actor->attr_flags &= ANGLE_MASK;
        }
        actor->routine.b.b2 = IVY_WALK_ADVANCE;
        actor->anim_state = ((actor->facing_flipped * IVY_ANIM_FLIP_STRIDE + 1) << IVY_WORD_SHIFT_24) + IVY_ANIM_BLEND_3F;
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
        actor->move_flags &= ~2;
        sub->atk_cooldown_a = 3;
        sub->spit_cooldown = 3;
        ((IvyWalkGameState *)g_game_state)->ivy_global_flg &= ~IVY_GLOBAL_FLG_ATTACKING;
        actor->be_flg &= ~4;
        sub->bloom_state = 0;
        actor->ai_sub.turn_cooldown = 0;
        break;
    case IVY_WALK_ADVANCE:
        blk_path_update_enemy_route(actor, &target->pos_x, 0, 0);
        actor->rot_y += ivy_direction_check((IvyActorWork *)actor, actor->route_tgt_x, actor->route_tgt_z, 6);
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
        actor_apply_local_vel_xz(actor, 0);
        if (sub->walk_timer == 0) {
            actor->routine.b.b2 = IVY_WALK_PAUSE_START;
        }
        if (sub->turn_cooldown >= IVY_WALK_STUCK_LIMIT) {
            actor->routine.b.b1 = 3;
            actor->routine.h.h2 = 0;
        }
        break;
    case IVY_WALK_PAUSE_START:
        actor->routine.b.b2 = IVY_WALK_PAUSE_WAIT;
        actor->walk_wait_timer = IVY_WALK_PAUSE_FRAMES;
    case IVY_WALK_PAUSE_WAIT:
        blk_path_update_enemy_route(actor, &target->pos_x, 0, 0);
        actor->rot_y += ivy_direction_check((IvyActorWork *)actor, actor->route_tgt_x, actor->route_tgt_z, 6);
        sub->walk_phase = 0;
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
        if (--actor->walk_wait_timer == 0) {
            actor->routine.b.b2 = IVY_WALK_ADVANCE;
            actor->ai_sub.turn_cooldown = 0;
        }
        break;
    }
    ivy_walk_check_transitions((IvyWalkTransWork *)actor);
}

void ivy_walk_check_transitions(IvyWalkTransWork *actor) {
    IvyWalkTransWork *target;
    s32 dist;
    s16 r;

    if (actor->target_partner != 0) {
        target = F5_PTR_GET(((IvyWalkTransGameState *)g_game_state)->partner_actor, IvyWalkTransWork);
    } else {
        target = (IvyWalkTransWork *)g_player_actor;
    }
    if (actor->target_partner != 0) {
        dist = actor->dist_to_partner & IVY_PARTNER_DIST_MASK;
    } else {
        dist = actor->dist_to_player;
    }
    actor_trigger_anim_sfx(actor);
    actor->rot_y = (u16)(actor->rot_y + ANGLE_180) + (actor->facing_flipped << IVY_HALF_TURN_SHIFT);
    r = actor_calc_turn_step_xz(actor, target->pos_x, target->pos_z, ANGLE_45);
    actor->rot_y = (u16)(actor->rot_y - ANGLE_180) - (actor->facing_flipped << IVY_HALF_TURN_SHIFT);
    if (dist < IVY_DIST_WALK_FLIP && r == 0 && actor->turn_dir == 0) {
        actor->routine_1 = 2;
        actor->routine_sub = 0;
    }
    if (target->hp < 0) {
        actor->routine_1 = 0;
        actor->routine_sub = 0;
    }
    ivy_select_attack(actor);
    ivy_check_half_hp_bloom((IvyActorWork *)actor);
    ivy_check_burn_death((IvyActorWork *)actor);
}

typedef struct IvyAttackActor IvyAttackActor;
typedef struct {
    u8 target_idx;
    u8 has_partner;
    u8 pad02[6];
    u8 whip_cd;
    u8 grab_cd;
    u8 spit_cd;
    u8 pad0B[0xE];
    u8 flipped;
    F5_PTR_CELL(IvyAttackActor) partner;
    u16 burn_flags;
    u8 pad22[4];
    u8 spit_mode;
} IvyAttackSub;
struct IvyAttackActor {
    u8 pad00[4];
    u8 main_state;
    u8 ai_state;
    s16 sub_state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0x18A];
    s16 hp;
    u8 pad1F4[0x40];
    F5_PTR_CELL(IvyPartRotY) parts;
    u8 pad238[0x25];
    u8 head_part_idx;
    u8 pad25E[0x11];
    u8 invuln_flags;
    u8 pad270[0x1C];
    s32 player_dist;
    s32 partner_dist;
    u8 pad294[0x20];
    IvyAttackSub sub;
};

void ivy_select_attack(void *actor_raw) {
    IvyAttackActor *actor = (IvyAttackActor *)actor_raw;
    s32 part_dist;
    IvyAttackActor *target;
    IvyAttackSub *sub;
    s32 dist;
    s16 ang;
    s16 res;

    target = (actor->sub.target_idx != 0) ? (IvyAttackActor *)F5_PTR_GET(((IvySelectAtkGameState *)g_game_state)->partner_actor, u8) : (IvyAttackActor *)g_player_actor;
    sub = &actor->sub;
    dist = (actor->sub.target_idx != 0) ? (actor->partner_dist & IVY_PARTNER_DIST_MASK) : actor->player_dist;
    if (target->hp < 0) {
        return;
    }
    if (((IvySelectAtkGameState *)g_game_state)->ivy_global_flg & IVY_GLOBAL_FLG_GRAB_LOCK) {
        sub->grab_cd = IVY_COOLDOWN_MED;
        sub->whip_cd = IVY_COOLDOWN_MED;
        return;
    }
    {
        s16 res0;
        IvyPartRotY *pt = &F5_PTR_GET(actor->parts, IvyPartRotY)[actor->head_part_idx];
        ang = pt->rot_y;
        if (sub->target_idx == 0 && (((IvySelectAtkGameState *)g_game_state)->ivy_global_flg & IVY_GLOBAL_FLG_DANGER) && !(actor->sub.burn_flags & S16_SIGN_BIT) && sub->flipped == 0) {
            res0 = actor_calc_turn_step_xz(actor, target->pos_x, target->pos_z, (s16)((actor->sub.flipped << IVY_HALF_TURN_SHIFT) + ANGLE_22_5));
            if (dist < IVY_DIST_DECAP_MAX && res0 == 0 && target->hp == 0) {
                actor->ai_state = 6;
                actor->sub_state = 0;
                target->hp = -1;
                actor->invuln_flags |= S8_SIGN_BIT;
            }
        } else if (sub->has_partner == 0 || F5_PTR_GET(sub->partner, IvyAttackActor)->sub.flipped != 0 || !(((IvySelectAtkGameState *)g_game_state)->ivy_global_flg & IVY_GLOBAL_FLG_DANGER)) {
            if (sub->grab_cd == 0) {
                s16 r1 = ivy_check_part_to_player((IvyPartDistWork *)actor, IVY_PART_MOUTH, 1, &part_dist);
                res = ivy_check_part_to_player((IvyPartDistWork *)actor, IVY_PART_MOUTH, ANGLE_45, &part_dist);
                if (part_dist < IVY_DIST_GRAB_MAX && res == 0 && ((ANGLE_180 - ang) * r1) >= 0 && !(actor->sub.burn_flags & S16_SIGN_BIT) && sub->target_idx == 0 && !(target->invuln_flags & S8_SIGN_BIT)) {
                    actor->ai_state = IVY_AI_STATE_GRAB;
                    actor->sub_state = 0;
                    ((IvySelectAtkGameState *)g_game_state)->ivy_global_flg |= IVY_GLOBAL_FLG_GRAB_LOCK;
                    pad_rumble_add_small(3, 0);
                    pad_rumble_add_large(6, IVY_RUMBLE_AMP_GRAB, 0);
                    return;
                }
            }
            actor->yaw += ang;
            res = ivy_direction_check((IvyActorWork *)actor, target->pos_x, target->pos_z, ANGLE_22_5);
            actor->yaw -= ang;
            if (dist < IVY_DIST_WHIP_MAX && res == 0 && sub->whip_cd == 0 && !(((IvySelectAtkGameState *)g_game_state)->ivy_global_flg & IVY_GLOBAL_FLG_ATTACKING) && target->main_state == 1 && target->ai_state != 2) {
                actor->ai_state = 4;
                actor->sub_state = 0;
                return;
            }
            actor->yaw += ang;
            res = ivy_direction_check((IvyActorWork *)actor, target->pos_x, target->pos_z, ANGLE_22_5);
            actor->yaw -= ang;
            if (dist >= IVY_DIST_SPIT_MIN && dist < IVY_DIST_SPIT_MAX && res == 0 && sub->spit_cd == 0 && !(actor->sub.burn_flags & S16_SIGN_BIT)) {
                actor->ai_state = 5;
                actor->sub_state = 0;
                sub->spit_mode = 0;
            }
        }
    }
}

void ivy_turn_around(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r2 == 0) {
        ivy_turn_step((IvyTurnStepWork *)actor, anim_a, anim_b);
        return;
    }
    ivy_turn_pivot(actor, anim_a, anim_b);
}

void ivy_turn_step(IvyTurnStepWork *actor, s32 anim_a, s32 anim_b) {
    IvyTurnStepSub *sub = &actor->sub;

    if (actor->routine_3 == 0) {
        actor->routine_3 = 1;
        actor->move_flags |= 2;
        actor->anim_state = ((actor->facing_flipped * IVY_ANIM_FLIP_STRIDE + 7) << IVY_WORD_SHIFT_24) + IVY_ANIM_BLEND_3F;
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
        ((IvyTurnStepGameState *)g_game_state)->ivy_global_flg &= IVY_GLOBAL_FLG_ATTACKING_CLR;
        actor->be_flg &= ~4;
        sub->bloom_state = 1;
    } else {
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
            ivy_finish_turn_flip((IvyActorWork *)actor);
            return;
        }
        actor_apply_local_vel_xz(actor, 0);
    }
    actor->col_ofs_x -= actor->vel_x;
}

void ivy_finish_turn_flip(IvyActorWork *actor) {
    s16 col_x;
    IvyActorWork *target;
    u8 flipped;
    IvyAiSub *ai;

    if (actor->ai_sub.target_partner != 0) {
        target = (IvyActorWork *)F5_PTR_GET(((IvyTurnFlipGameState *)g_game_state)->partner_actor, s32);
        ai = &actor->ai_sub;
    } else {
        target = (IvyActorWork *)g_player_actor;
        ai = &actor->ai_sub;
    }
    col_x = -IVY_COL_OFS_X;
    flipped = ai->facing_flipped ^ 1;
    ai->facing_flipped = flipped;
    if (flipped == 0) {
        col_x = IVY_COL_OFS_X;
    }
    actor->col_ofs_x = col_x;
    ai->turn_lock_timer = IVY_TURN_LOCK_FRAMES;
    actor->routine.b.r1 = 1;
    actor->routine.h.h2 = 0;
    actor->move_flags &= IVY_MOVE_FLG_LOCK_CLR;
    ivy_check_half_hp_bloom(actor);
    if (((target->routine.w & IVY_RTN_UPPER_MASK) == RE2_RTN_MOVE_2) && ((IVY_FLIP_SPIT_RAND_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1)) {
        actor->routine.b.r1 = 5;
        ai->spit_mode = 1;
    }
    ai->spit_cd = 0;
    ai->whip_cd = 0;
    ai->grab_cd = 0;
}

void ivy_turn_pivot(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    IvyAiSub *p = &actor->ai_sub;
    s32 cur_col_x;
    s32 next_col_x;

    if (actor->routine.b.r3 == 0) {
        actor->routine.b.r3 = 1U;
        actor->move_flags |= 2;
        ((IvyTurnPivotGameState *)g_game_state)->ivy_global_flg &= IVY_GLOBAL_FLG_ATTACKING_CLR;
        actor->anim_state.w = ((actor->ai_sub.facing_flipped * IVY_ANIM_FLIP_STRIDE) + 5) << IVY_WORD_SHIFT_24;
    }
    cur_col_x = actor->col_ofs_x;
    if (p->facing_flipped != 0) {
        next_col_x = cur_col_x + IVY_TURN_COL_X_STEP;
    } else {
        next_col_x = cur_col_x - IVY_TURN_COL_X_STEP;
    }
    actor->col_ofs_x = next_col_x;
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
        actor->ai_sub.whip_cd = k_ivy_attack_cooldown_tbl[actor_rand_u8() & 7];
        ivy_finish_turn_flip(actor);
    }
}

void ivy_rotate_unstuck(IvyRotateUnstuckWork *actor, s32 anim_a, s32 anim_b) {
    IvyRotateUnstuckWork *p;

    if (actor->target_partner != 0) {
        p = F5_PTR_GET(((IvyRotateUnstuckGameState *)g_game_state)->partner_actor, IvyRotateUnstuckWork);
    } else {
        p = (IvyRotateUnstuckWork *)g_player_actor;
    }
    if (actor->sub.parts.sub_state == 0) {
        actor->sub.parts.sub_state = 1;
        actor->turn_timer = -ivy_direction_check((IvyActorWork *)actor, p->pos_x, p->pos_z, 1);
        if (actor->turn_timer == 0) {
            actor->turn_timer = (actor_rand_u8() & 1) ? 1 : -1;
        }
        actor->turn_step = ANGLE_90;
        actor->turn_timer *= 6;
    }
    actor->rot_y += actor->turn_timer;
    actor->turn_step -= 6;
    actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
    if (actor->turn_step < 0) {
        actor->routine_1 = 1;
        actor->sub.half = 0;
    }
    ivy_walk_check_transitions((IvyWalkTransWork *)actor);
}

void ivy_whip_attack(IvyActorWork *actor) {
    F5_FPTR_GET(k_ivy_whip_attack_tbl[actor->routine.b.r2], IvyDispatchFn)();
    ivy_check_burn_death(actor);
}

void ivy_whip_start(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    actor->routine.b.r2 = 1;
    actor->ai_sub.whip_hit_window = IVY_WHIP_HIT_WINDOW;
    actor->anim_state.w = (((actor->ai_sub.facing_flipped * IVY_ANIM_FLIP_STRIDE) + 2) << IVY_WORD_SHIFT_24) + IVY_ANIM_BLEND_3F;
    actor->move_flags &= IVY_MOVE_FLG_LOCK_CLR;
    actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
    actor->vel_z = 0;
    actor->vel_x = 0;
    ((IvyWhipStartGameState *)g_game_state)->ivy_global_flg |= IVY_GLOBAL_FLG_ATTACKING;
    actor->action_sub_cnt = 0;
    actor->ai_sub.lash_cd = IVY_COOLDOWN_LASH;
    actor->ai_sub.bloom_state = 0;
}

void ivy_whip_swing(IvyWhipSwingWork *actor, s32 anim_a, s32 anim_b) {
    IvyWhipSwingWork *p;
    s16 r;
    u32 flags;

    if (actor->target_partner != 0) {
        p = F5_PTR_GET(((IvyWhipSwingGameState *)g_game_state)->partner_actor, IvyWhipSwingWork);
    } else {
        p = (IvyWhipSwingWork *)g_player_actor;
    }
    actor_calc_turn_step_xz(actor, p->pos_x, p->pos_z, IVY_WHIP_TURN_STEP);
    ivy_direction_check((IvyActorWork *)actor, p->pos_x, p->pos_z, IVY_WHIP_CHECK_ARC);
    actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
    r = skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
    actor_apply_local_vel_xz(actor, 0);
    actor->col_ofs_x -= actor->vel_x;
    flags = *F5_PTR_GET(actor->step_tbl_ptr, u32);
    actor_trigger_anim_sfx(actor);
    if ((flags & IVY_STEP_FLG_HIT) && actor->whip_hit_done == 0) {
        actor->whip_hit_done = ivy_check_whip_hit(actor);
    }
    if (flags & IVY_STEP_FLG_END) {
        s32 hit;
        ((IvyWhipSwingGameState *)g_game_state)->ivy_global_flg &= ~IVY_GLOBAL_FLG_ATTACKING;
        actor->whip_sub_a++;
        actor->whip_sub_b++;
        hit = 0;
        if (ivy_check_part_wall_hit((IvyActorWork *)actor, IVY_PART_L_WHIP_TIP, IVY_WHIP_WALL_RAD) != 0 || ivy_check_part_wall_hit((IvyActorWork *)actor, IVY_PART_R_WHIP_TIP, IVY_WHIP_WALL_RAD) != 0) {
            hit = 1;
        }
        if (hit != 0) {
            actor->routine_sub = IVY_SUB_STEP_2;
        }
    }
    if (r != 0) {
        ivy_whip_finish((IvyActorWork *)actor);
    }
}

void ivy_whip_finish(IvyActorWork *actor) {
    s16 col_x;
    s8 grab_delay;
    IvyAiSub *sub;

    sub = &actor->ai_sub;
    sub->whip_cd = k_ivy_attack_cooldown_tbl[actor_rand_u8() & 7];
    sub->spit_cd = k_ivy_attack_cooldown_tbl[actor_rand_u8() & 7] + IVY_COOLDOWN_MED;
    grab_delay = 0;
    if (actor->action_sub_cnt != 0) {
        grab_delay = IVY_COOLDOWN_SHORT;
    }
    sub->grab_cd = grab_delay;
    col_x = -IVY_COL_OFS_X;
    if (actor->ai_sub.facing_flipped == 0) {
        col_x = IVY_COL_OFS_X;
    }
    actor->col_ofs_x = col_x;
    actor->routine.b.r1 = 1;
    actor->routine.h.h2 = 0;
    ivy_check_half_hp_bloom(actor);
}

void ivy_whip_recoil(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r3 == 0) {
        actor->routine.b.r3 = 1U;
        actor->anim_state.w = (((actor->ai_sub.facing_flipped * IVY_ANIM_FLIP_STRIDE) + 6) << IVY_WORD_SHIFT_24) + IVY_ANIM_BLEND_3F;
    }
    actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
        ivy_whip_finish(actor);
    }
    actor_apply_local_vel_xz(actor, 0);
    if ((*F5_PTR_GET(actor->step_tbl_ptr, s32) & IVY_STEP_FLG_HIT) && (actor->action_sub_cnt == 0)) {
        actor->action_sub_cnt = ivy_check_whip_hit(actor);
    }
}

void ivy_spit_acid(IvyActorWork *actor) {
    F5_FPTR_GET(k_ivy_spit_acid_tbl[actor->routine.b.r2], IvyDispatchFn)();
}

void ivy_spit_start(IvyActorWork *actor) {
    u8 spit_type;
    IvyAiSub *sub;

    sub = &actor->ai_sub;
    spit_type = sub->spit_mode;
    if (actor->enemy_type != EM_ID_IVY) {
        spit_type += 8;
    }
    sub->spit_param = spit_type;
    sub->lash_cd = IVY_COOLDOWN_LASH;
    actor->be_flg &= ~4;
    sub->bloom_state = 0;
    actor->routine.h.h2 = IVY_SUB_STEP_1;
    actor->anim_state.w = (actor->ai_sub.facing_flipped * IVY_ANIM_FLIP_WORD_STRIDE) + IVY_ANIM_BLEND_3F;
    if (sub->petal_active == 0) {
        actor->routine.h.h2 = IVY_SUB_STEP_2;
        sub->petal_bloom_state = 1;
        sub->petal_bloom_done = 0;
        sub->petal_bloom_speed = IVY_PETAL_BLOOM_SPEED_FAST;
    }
}

void ivy_spit_closed_shoot(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    SVECTOR sv;
    s32 flag;
    IvyPart *parts;
    s32 ang;

    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
    flag = *F5_PTR_GET(actor->step_tbl_ptr, s32);
    if (actor->routine.b.r3 == 0) {
        if (flag & IVY_STEP_FLG_HIT) {
            actor->routine.b.r3 = 1;
            parts = F5_PTR_GET(actor->parts, IvyPart);
            {
                u32 off = (u8)actor->head_part_idx * sizeof(IvyPart);
                ang = (s16)actor->rot_y + ((IvyPart *)((u8 *)parts + off))->rot_y + (actor->ai_sub.facing_flipped << IVY_HALF_TURN_SHIFT);
            }
            sv.vz = 0;
            sv.vy = 0;
            sv.vx = 0;
            esp_spawn_basic((actor->ai_sub.spit_param << IVY_WORD_SHIFT_16) | IVY_ESP_SPIT_BASE, (s16)ang, parts[IVY_PART_MOUTH].world_mtx, &sv);
            sndmgr_queue_actor_sfx(3, actor);
        }
    } else if (flag & IVY_STEP_FLG_END) {
        ivy_spit_finish(actor, anim_a, anim_b);
    }
}

void ivy_spit_bloom_shoot(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    IvySpitVec16 sv;
    IvyAiSub *p;
    IvyPart *parts;
    u8 *p2;
    u16 a;
    u16 b;
    u32 c;

    p = &actor->ai_sub;
    switch (actor->routine.b.r3) {
    case IVY_SPIT_WAIT_BLOOM:
        if (p->petal_bloom_done == 0) {
            break;
        }
    case IVY_SPIT_FIRE:
        actor->routine.b.r3 = IVY_SPIT_WAIT_CLOSE;
        p->petal_bloom_state = 2;
        p->petal_bloom_done = 0;
        p->petal_bloom_speed = IVY_PETAL_BLOOM_SPEED_FAST;
        parts = F5_PTR_GET(actor->parts, IvyPart);
        a = actor->rot_y;
        c = actor->ai_sub.facing_flipped;
        b = (u16)parts[IVY_PART_HEAD].rot_y;
        p2 = parts[IVY_PART_MOUTH].world_mtx;
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0;
        esp_spawn_basic((actor->ai_sub.spit_param << IVY_WORD_SHIFT_16) | IVY_ESP_SPIT_BASE, (s16)(a + b + (c << IVY_HALF_TURN_SHIFT)), p2, &sv);
        sndmgr_queue_actor_sfx(3, actor);
        break;
    case IVY_SPIT_WAIT_CLOSE:
        if (p->petal_bloom_done != 0) {
            ivy_spit_finish(actor, anim_a, anim_b);
        }
        break;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
}

void ivy_spit_finish(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    u8 base_cd;
    s32 r;

    r = actor_rand_u8();
    base_cd = k_ivy_spit_cooldown_tbl[r & 7];
    actor->routine.b.r1 = 1;
    actor->routine.h.h2 = 0;
    actor->vel_z = 0;
    actor->vel_x = 0;
    actor->ai_sub.spit_cd = base_cd + IVY_COOLDOWN_SPIT_BONUS;
}

void ivy_decapitate_attack(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    F5_FPTR_GET(k_ivy_decapitate_tbl[actor->routine.b.r2], IvyStateArgsFn)(actor, anim_a, anim_b);
    actor->ai_sub.lash_slot_timers[0] = 1;
    actor->ai_sub.lash_slot_timers[1] = 1;
}

void ivy_decapitate_align(IvyDecapAlignWork *actor, s32 anim_a, s32 anim_b) {
    IvyDecapAlignWork *p_pl = (IvyDecapAlignWork *)g_player_actor;
    s16 flag = 0;
    s16 dir;

    if (actor->routine.b.r3 == 0) {
        actor->routine.b.r3 = 1;
        actor->atk_cooldown_a = 5;
        actor->spit_cooldown = 3;
        actor->be_flg |= 2;
        actor->move_flags |= 2;
        actor->anim_state = (actor->facing_flipped * IVY_ANIM_FLIP_WORD_STRIDE) + IVY_ANIM_BLEND_3F;
        ((IvyDecapAlignGameState *)g_game_state)->ivy_global_flg |= IVY_GLOBAL_FLG_ATTACKING;
        actor->be_flg &= ~4;
        F5_PTR_SET(p_pl->grapple_actor, void, actor);
        p_pl->anim_bank_a = actor->anim_bank_a;
        p_pl->routine.w = IVY_PL_RTN_DECAP;
        p_pl->anim_bank_b = actor->anim_bank_b;
        p_pl->invuln_flags |= S8_SIGN_BIT;
        ((IvyDecapAlignWork *)g_player_actor)->be_flg |= IVY_BE_FLG_GRAB_LOCK;
        p_pl->vel_x = IVY_DECAP_PL_APPROACH_VEL;
        p_pl->vel_z = 0;
        sndmgr_queue_actor_sfx(IVY_SFX_DECAP_START, actor);
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
    dir = actor_calc_turn_step_xz(p_pl, actor->pos_x.w, actor->pos_z.w, ANGLE_22_5);
    if (dir != 0) {
        p_pl->rot_y += dir;
    } else {
        flag |= 1;
    }
    if (actor->dist_to_player >= IVY_DIST_GRAB_MAX_U) {
        actor_apply_local_vel_xz(p_pl, (s16)actor_atan2_xz(p_pl->pos_x.h.lo, p_pl->pos_z.h.lo, actor->pos_x.h.lo, actor->pos_z.h.lo) - (s16)p_pl->rot_y);
    } else {
        flag |= 2;
    }
    if (flag == 3) {
        actor->routine.h.h2 = IVY_SUB_STEP_1;
        actor->spit_cooldown = INVALID_IDX_U8;
    }
}

typedef struct {
    u8 pad00[5];
    s8 state_b1;
    s8 state_b2;
    s8 state_b3;
    u8 pad08[0x5E];
    s16 yaw;
} IvyPlayerLiftRef;

void ivy_decapitate_lift(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    IvyPlayerLiftRef *p = (IvyPlayerLiftRef *)(s32 *)g_player_actor;
    u8 step;

    step = actor->routine.b.r3;
    switch (step) {
    case IVY_DECAP_LIFT_INIT:
        actor->anim_state.w = IVY_ANIM_DECAP_LIFT;
        actor->routine.b.r3 = 1U;
        actor->ai_sub.petal_active = 0;
        actor->rot_y += (actor->ai_sub.facing_flipped << IVY_HALF_TURN_SHIFT);
        actor_sync_grapple_origin(p, anim_a, anim_b, 0);
        {
            u16 ang = actor->rot_y;
            p->state_b1 = 1;
            p->state_b2 = 0;
            p->state_b3 = 0;
            p->yaw = ang + ANGLE_180;
        }
        ((IvyDecapLiftGameState *)g_game_state)->system_flg |= IVY_SYS_FLG_DECAP_LOCK;
        pad_rumble_add_small(3, 0);
        pad_rumble_add_small(4, 8);
        pad_rumble_add_small(3, IVY_RUMBLE_DELAY_20);
        pad_rumble_add_large(IVY_RUMBLE_DUR_MED, IVY_RUMBLE_AMP_HIGH, 0);
        pad_rumble_add_ramp(IVY_RUMBLE_DUR_LONG, IVY_RUMBLE_AMP_HIGH, IVY_RUMBLE_DECAY_MED, IVY_RUMBLE_DELAY_20);

    case IVY_DECAP_LIFT_RAISE:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
            actor->routine.b.r3 = 2U;
            actor->anim_state.w = IVY_ANIM_DECAP_HOLD;
            return;
        }
        return;
    case IVY_DECAP_LIFT_HOLD:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
            actor->routine.h.h2 = IVY_SUB_STEP_2;
        }
        break;
    }
}

void ivy_decapitate_bite(IvyDecapBiteWork *actor, s32 anim_a, s32 anim_b) {
    IvyDecapPlayer *pl = (IvyDecapPlayer *)g_player_actor;
    u32 flags;
    u32 i;

    switch (actor->routine_3) {
    case IVY_DECAP_BITE_INIT:
        actor->routine_3 = IVY_DECAP_BITE_CHOMP;
        actor->anim_state = IVY_ANIM_DECAP_BITE;
        pad_rumble_add_large(IVY_RUMBLE_DUR_MED, IVY_RUMBLE_AMP_MED, 0);
        pad_rumble_add_ramp(IVY_RUMBLE_DUR_LONG, IVY_RUMBLE_AMP_MED, IVY_RUMBLE_DECAY_LOW, IVY_RUMBLE_DELAY_20);
    case IVY_DECAP_BITE_CHOMP:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
            actor->routine_3 = IVY_DECAP_BITE_IDLE;
            actor->anim_state = IVY_ANIM_BLEND_3F;
        }
        flags = *F5_PTR_GET(actor->step_tbl_ptr, u32);
        if (flags & IVY_STEP_FLG_HIT) {
            pad_rumble_add_small(IVY_RUMBLE_DUR_LONG, 0);
            pad_rumble_add_large(3, IVY_RUMBLE_AMP_HIGH, 5);
            pad_rumble_add_large(3, IVY_RUMBLE_AMP_HIGH, IVY_RUMBLE_DELAY_15);
            pad_rumble_add_large(8, IVY_RUMBLE_AMP_HIGH, IVY_RUMBLE_DELAY_25);
            pad_rumble_add_ramp(IVY_RUMBLE_DUR_BITE, IVY_RUMBLE_AMP_HIGH, 0, IVY_RUMBLE_DELAY_33);
            F5_PTR_GET(pl->parts, IvyDecapPart)[IVY_PL_PART_HEAD].flags &= ~1;
            if (pl->actor_id & 1) {
                for (i = IVY_PL_PART_HAIR_START; i < IVY_PL_PART_HAIR_END; i++) {
                    s32 off = i * sizeof(IvyDecapPart);
                    ((IvyDecapPart *)((u8 *)F5_PTR_GET(pl->parts, IvyDecapPart) + off))->flags &= ~1;
                }
            }
            sndmgr_queue_actor_sfx(7, actor);
            ivy_spawn_esp((IvySpawnEspWork *)pl, IVY_PL_PART_HEAD, 8);
        }
        if (flags & IVY_STEP_FLG_END) {
            ivy_spawn_esp((IvySpawnEspWork *)actor, (u8)((actor_rand_u8() & BYTE_MASK) % 3 + IVY_PART_MOUTH), 4);
            if (!(actor_rand_u8() & 3)) {
                ivy_spawn_esp((IvySpawnEspWork *)actor, (u8)((actor_rand_u8() & BYTE_MASK) % 3 + IVY_PART_MOUTH), 5);
            }
        }
        if (flags & IVY_STEP_FLG_EXTRA_BLOOD) {
            ivy_spawn_esp((IvySpawnEspWork *)pl, IVY_PL_PART_HEAD, 8);
        }
        break;
    case IVY_DECAP_BITE_IDLE:
        actor->petal_mode = 1;
        actor->petal_angle = ANGLE_22_5;
        if (!(actor_rand_u8() & BIT_MASK_4)) {
            ivy_spawn_esp((IvySpawnEspWork *)actor, (u8)((actor_rand_u8() & BYTE_MASK) % 3 + IVY_PART_MOUTH), 4);
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
        break;
    }
}

void ivy_bloom_open(IvyBloomWork *actor, s32 anim_a, s32 anim_b) {
    IvyBloomSub *sub = &actor->sub;

    if (actor->routine.b.r2 == 0) {
        actor->routine.b.r2 = 1;
        actor->anim_state = ((actor->facing_flipped * IVY_ANIM_FLIP_STRIDE) << IVY_WORD_SHIFT_24) + IVY_ANIM_BLEND_3F;
        actor->move_flags |= 2;
        sub->saved_r1 = 1;
        sub->saved_r2 = 0;
        sub->saved_r3 = 8;
        ((IvyBloomGameState *)g_game_state)->ivy_global_flg &= IVY_GLOBAL_FLG_ATTACKING_CLR;
        sub->bloom_state = 0;
    } else {
        if ((actor_rand_u8() & 7) == 0) {
            ivy_spawn_esp((IvySpawnEspWork *)actor, (actor_rand_u8() & BYTE_MASK) % 3 + IVY_PART_MOUTH, 4);
        }
        if (sub->saved_r2 != 0) {
            actor->routine.w = RE2_RTN_MOVE_1;
            actor->invuln_flags &= BIT_MASK_7;
        }
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
}

void ivy_ceiling_ambush(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    F5_FPTR_GET(k_ivy_ceiling_ambush_tbl[actor->routine.b.r2], k_ivy_ceiling_ambush_tbl_PcFn)(actor, anim_a, anim_b);
    actor->ai_sub.lash_slot_timers[0] = 1;
    actor->ai_sub.lash_slot_timers[1] = 1;
}

void ivy_ceiling_wait(IvyActorWork *actor) {
    IvyActorWork *target;

    if (actor->ai_sub.target_partner != 0) {
        target = (IvyActorWork *)F5_PTR_GET(((IvyCeilingGameState *)g_game_state)->partner_actor, void);
    } else {
        target = (IvyActorWork *)g_player_actor;
    }
    actor->move_flags = 1;
    actor->head_part_idx = 0;
    if (actor->attr_flags == IVY_SPAWN_CEILING_EVENT) {
        if (actor->script_trigger != 0) {
            actor->routine.h.h2 = IVY_SUB_STEP_1;
        }
    } else if ((actor->ai_sub.target_partner != 0 && (actor->dist_to_partner & IVY_PARTNER_DIST_MASK) < IVY_DIST_CEIL_TRIG_U) ||
               (actor->ai_sub.target_partner == 0 && actor->dist_to_player < IVY_DIST_CEIL_TRIG_U)) {
        if (target->hp >= 0) {
            actor->routine.h.h2 = IVY_SUB_STEP_1;
        }
    }
    actor->rot_y = actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo,
                                 target->pos_x.h.lo, target->pos_z.h.lo);
    actor->ai_sub.tendril_cmd = 8;
    actor->ai_sub.tendril_slot = 3;
}

void ivy_ceiling_drop(IvyActorWork *actor) {
    u16 next_vel_y;

    if (actor->routine.b.r3 == 0) {
        actor->routine.b.r3 = 1U;
        actor->vel_y = IVY_CEIL_DROP_INIT_VEL;
        actor->ai_sub.bloom_state = 0;
        actor->be_flg = (actor->be_flg & ~IVY_BE_FLG_HIDE) | 4;
    }
    next_vel_y = actor->vel_y + IVY_CEIL_DROP_GRAVITY;
    actor->vel_y = next_vel_y;
    if ((s16) next_vel_y >= IVY_CEIL_DROP_MAX_PLUS1) {
        actor->vel_y = IVY_CEIL_DROP_MAX_VEL;
    }
    actor_apply_local_vel_yz(actor, 0, 0);
    if (actor->pos_y >= actor->ground_y) {
        actor->routine.h.h2 = IVY_SUB_STEP_2;
        actor->be_flg &= ~8;
        actor->attr_flags &= ANGLE_MASK;
        actor->pos_y = actor->ground_y;
        sndmgr_queue_actor_sfx(IVY_SFX_CEIL_LAND, actor);
    }
}

void ivy_ceiling_land(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    u8 step;

    step = actor->routine.b.r3;
    switch (step) {
    case IVY_CEIL_LAND_INIT:
        actor->phase_timer = IVY_COOLDOWN_SHORT;
        actor->routine.b.r3 = 1U;
        actor->head_part_idx = IVY_PART_HEAD;
        actor->move_flags &= IVY_MOVE_FLG_GROUND_CLR;

    case IVY_CEIL_LAND_IMPACT:
        if ((skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) || (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0)) {
            actor->routine.b.r3 = 2U;
            actor->anim_state.w = IVY_ANIM_CEIL_RECOVER;
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_BLEND_NORM);
            actor->ai_sub.tendril_cmd = IVY_TENDRIL_CMD_LAND_RECOVER;
            actor->ai_sub.tendril_slot = 3;
            return;
        }
        return;
    case IVY_CEIL_LAND_RECOVER:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_BLEND_NORM);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_BLEND_NORM);
        if (*F5_PTR_GET(actor->step_tbl_ptr, s32) & IVY_STEP_FLG_END) {
            actor->routine.b.r1 = 1;
            actor->routine.h.h2 = 0;
            actor->invuln_flags &= BIT_MASK_7;
        }
        break;
    }
}

void ivy_pod_dormant(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    u16 grow_scale;
    u16 shrink_scale;
    u8 step;
    IvyAiSub *sub;

    step = actor->routine.b.r2;
    sub = &actor->ai_sub;
    switch (step) {
    case IVY_POD_INIT:
        actor->move_flags |= 2;
        actor->routine.b.r2 = 1U;
        actor->be_flg |= IVY_BE_FLG_POD_LOCK;
        actor->anim_state.w = (((actor->ai_sub.facing_flipped * IVY_ANIM_FLIP_STRIDE) + IVY_ANIM_ID_COLLAPSE) << IVY_WORD_SHIFT_24) + IVY_ANIM_POD_FRAME_OFS;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_POD);
        sub->tendril_cmd = 9;
        sub->tendril_slot = 3;
        sub->petal_angle = IVY_POD_PETAL_ANGLE;
        sub->petal_active = 1;
        sub->charred_flag = 1;
        actor->pod_scale = FX_ONE;
        break;
    case IVY_POD_PULSE_EXPAND:
        grow_scale = actor->pod_scale + 4;
        actor->pod_scale = grow_scale;
        if ((s16) grow_scale >= IVY_POD_SCALE_MAX_PLUS1) {
            actor->routine.b.r2 = 2U;
            actor->pod_scale = IVY_POD_SCALE_MAX;
        }
        break;
    case IVY_POD_PULSE_SHRINK:
        shrink_scale = actor->pod_scale - 4;
        actor->pod_scale = shrink_scale;
        if ((s16) shrink_scale < IVY_POD_SCALE_MIN_PLUS1) {
            actor->routine.b.r2 = 1U;
            actor->pod_scale = FX_ONE;
        }
        break;
    }
    sub->lash_slot_timers[0] = 1;
    sub->lash_slot_timers[1] = 1;
    ivy_check_burn_death(actor);
}

void ivy_grab_attack(IvyActorWork *actor) {
    IvyActorFn *p = (IvyActorFn *)((u8 *)k_ivy_grab_attack_tbl + ((u32)actor->routine.b.r2 << 2));
    (*p)(actor);
    actor->ai_sub.lash_slot_timers[0] = 1;
    actor->ai_sub.lash_slot_timers[1] = 1;
}

void ivy_grab_catch(IvyGrabCatchWork *actor, s32 anim_a, s32 anim_b) {
    IvyGrabCatchWork *s1 = (IvyGrabCatchWork *)g_player_actor;
    s16 turn;

    if (actor->routine.b.r3 == 0) {
        u8 tmp = actor->petal_mode;
        actor->routine.b.r3 = 1;
        actor->bloom_state = 1;
        actor->grab_timer = IVY_COOLDOWN_MED;
        actor->spray_timer = IVY_COOLDOWN_GRAB_REL;
        actor->grab_hold_timer = IVY_GRAB_HOLD_INIT;
        actor->atk_cooldown_a = 5;
        actor->spit_cooldown = 3;
        actor->petal_mode = 0;
        actor->grab_phase = IVY_COOLDOWN_LASH;
        actor->anim_state = ((actor->facing_flipped * IVY_ANIM_FLIP_STRIDE + 8) << IVY_WORD_SHIFT_24) + IVY_ANIM_BLEND_3F;
        actor->grab_sub = tmp;
        actor->move_flags |= 2;
        F5_PTR_SET(s1->grapple_actor, IvyGrabCatchWork, actor);
        s1->anim_bank_a = actor->anim_bank_a;
        s1->routine.w = IVY_PL_RTN_GRABBED;
        s1->anim_bank_b = actor->anim_bank_b;
        s1->invuln_flags |= S8_SIGN_BIT;
        s1->be_flg |= IVY_BE_FLG_GRAB_LOCK;
        actor_sync_grapple_origin(s1, anim_a, anim_b, 0);
        sndmgr_queue_actor_sfx(IVY_SFX_GRAB_START, actor);
    }
    turn = actor_calc_turn_step_xz(s1, actor->pos_x, actor->pos_z, ANGLE_22_5);
    if (turn != 0) {
        s1->rot_y += turn;
    }
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
        actor->routine.h.h2 = IVY_SUB_STEP_1;
        s1->rot_y = actor->rot_y + ((actor->facing_flipped ^ 1) << IVY_HALF_TURN_SHIFT);
    }
}

void ivy_grab_acid_spray(IvyGrabSprayWork *actor, s32 anim_a, s32 anim_b) {
    SVECTOR vec;
    IvyGrabSprayWork *pl = (IvyGrabSprayWork *)g_player_actor;
    s32 r;

    switch (actor->st.b.routine_3) {
    case IVY_GRAB_SPRAY_INIT:
        actor->st.b.routine_3 = IVY_GRAB_SPRAY_WAIT;
        actor->atk_cooldown_a = 3;
        actor->spit_cooldown = 3;
        actor->anim_state.w = ((actor->facing_flipped * IVY_ANIM_FLIP_STRIDE + 9) << IVY_WORD_SHIFT_24) + IVY_ANIM_BLEND_3F;
    case IVY_GRAB_SPRAY_WAIT:
        if (--actor->spray_timer == 0) {
            actor->st.b.routine_3 = IVY_GRAB_SPRAY_START;
            actor->grab_hold_timer--;
        }
        break;
    case IVY_GRAB_SPRAY_START:
        if ((((IvyGrabSprayGameState *)g_game_state)->ivy_global_flg & IVY_GLOBAL_FLG_DANGER) && actor->facing_flipped == 0) {
            actor->routine_1 = 6;
            actor->st.w = IVY_SUB_STEP_2;
            actor_sync_grapple_origin(pl, anim_a, anim_b, 0);
            ivy_decapitate_bite((IvyDecapBiteWork *)actor, anim_a, anim_b);
            pl->routine_0 = RE2_ROUTINE_SPAWN;
            pl->routine_1 = 2;
            pl->st.b.routine_2 = 0;
            pl->st.b.routine_3 = 0;
            ((IvyGrabSprayGameState *)g_game_state)->system_flg |= IVY_SYS_FLG_DECAP_LOCK;
            return;
        }
        actor->st.b.routine_3 = IVY_GRAB_SPRAY_STREAM;
        actor->spray_cnt = 3;
        actor->acid_tick = 1;
        sndmgr_queue_actor_sfx(3, actor);
    case IVY_GRAB_SPRAY_STREAM:
        if (--actor->acid_tick == 0) {
            IvyPart *p = F5_PTR_GET(actor->parts, IvyPart);
            vec.vx = actor->facing_flipped ? -IVY_GRAB_SPRAY_OFS_X : IVY_GRAB_SPRAY_OFS_X;
            vec.vy = IVY_GRAB_SPRAY_OFS_Y;
            vec.vz = 0;
            esp_spawn_basic(IVY_ESP_GRAB_SPRAY, (s16)(actor->rot_y + (actor->facing_flipped << IVY_HALF_TURN_SHIFT)), p[IVY_PART_MOUTH].world_mtx, &vec);
            actor->acid_tick = 4;
            if (--actor->spray_cnt == 0) {
                actor->st.b.routine_3 = IVY_GRAB_SPRAY_WAIT;
                actor->spray_timer = IVY_GRAB_SPRAY_DELAY;
                r = pl_apply_damage(IVY_GRAB_SPRAY_DMG, 0);
                if (r != IVY_DMG_RESULT_LETHAL) {
                    pl->st.b.routine_2 = 2;
                    pl->st.b.routine_3 = 0;
                    if (r != IVY_DMG_RESULT_NORMAL) {
                        ((IvyGrabSprayGameState *)g_game_state)->ivy_global_flg |= IVY_GLOBAL_FLG_DANGER;
                    }
                } else {
                    pl->be_flg &= ~IVY_BE_FLG_GRAB_LOCK;
                    ivy_apply_kill((IvyActorWork *)pl);
                    actor->col_rad = IVY_GRAB_KILL_COL_SIZE;
                    actor->col_height = IVY_GRAB_KILL_COL_SIZE;
                    actor->st.w = IVY_SUB_STEP_2;
                    actor->be_flg |= 4;
                    actor->be_flg &= ~2;
                }
            }
        }
        break;
    }

    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM)) {
        actor->anim_state.b.b2 = IVY_ANIM_BLEND_BYTE_3F;
    }
    actor->grab_timer -= actor_check_struggle_input();
    if ((actor->grab_timer < 0 && pl->hp >= 0) || !(actor->grab_hold_timer & BIT_MASK_7)) {
        actor->st.w = IVY_SUB_STEP_2;
        pl->routine_1 = 2;
        pl->st.b.routine_2 = 0;
        pl->st.b.routine_3 = 0;
        actor->grab_hold_timer = 0;
    }
}

void ivy_grab_release(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    IvyAiSub *sub;

    sub = &actor->ai_sub;
    if (actor->routine.b.r3 == 0) {
        actor->routine.b.r3 = 1U;
        actor->anim_state.w = (((actor->ai_sub.facing_flipped * IVY_ANIM_FLIP_STRIDE) + IVY_ANIM_ID_GRAB_RELEASE) << IVY_WORD_SHIFT_24) + IVY_ANIM_BLEND_3F;
        sub->petal_active = sub->spit_param;
    }
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
        actor->routine.b.r1 = 1;
        actor->routine.h.h2 = 0;
        sub->whip_cd = IVY_COOLDOWN_MED;
        sub->spit_cd = IVY_COOLDOWN_MED;
        sub->grab_cd = IVY_COOLDOWN_GRAB_REL;
        ((IvyGrabRelGameState *)g_game_state)->ivy_global_flg &= IVY_GLOBAL_FLG_GRAB_LOCK_CLR;
        actor->ai_sub.bloom_state = 0;
        actor->be_flg &= ~IVY_BE_FLG_GRAB_LOCK;
    }
}

void ivy_vent_emerge(IvyActorWork *actor) {
    F5_FPTR_GET(k_ivy_vent_emerge_tbl[actor->routine.b.r2], IvyDispatchFn)();
}

void ivy_vent_wait(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r3 == 0) {
        actor->routine.b.r3 = 1U;
        actor->anim_state.w = IVY_ANIM_CEIL_RECOVER;
        actor->move_flags |= 2;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_BLEND_NORM);
        actor->ai_sub.tendril_cmd = 8;
        actor->ai_sub.tendril_slot = 3;
    }
    if (bitflag_test(&g_common_flags, IVY_COMMON_FLG_VENT_OPEN) != 0) {
        actor->routine.h.h2 = IVY_SUB_STEP_1;
    }
}

void ivy_vent_stand_up(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    u8 step;
    IvyAiSub *sub;

    step = actor->routine.b.r3;
    sub = &actor->ai_sub;
    switch (step) {
    case IVY_VENT_STAND_INIT:
        actor->routine.b.r3 = 1U;
        actor->phase_timer = IVY_VENT_STAND_TICKS;

    case IVY_VENT_STAND_RISE:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_BLEND_NORM) != 0) {
            actor->anim_state.w = IVY_ANIM_BLEND_7F;
            actor->routine.b.r3 = 2U;
        }
        if (actor->phase_timer != 0) {
            actor->phase_timer--;
            sub->tendril_cmd = 4;
            sub->tendril_slot = 3;
            return;
        }
        return;
    case IVY_VENT_STAND_WAIT_TRIG:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_HALF);
        if (actor->script_trigger != 0) {
            actor->routine.b.r1 = 1;
            actor->routine.h.h2 = 0;
            actor->ai_sub.vent_turn_cd = 0;
            actor->attr_flags &= ANGLE_MASK;
            sub->spit_cd = IVY_COOLDOWN_GRAB_REL;
        }
        break;
    }
}

void ivy_damage(IvyActorWork *actor) {
    s32 idx = actor->routine.b.r1 - 1;
    F5_FPTR_GET(k_ivy_damage_weapon_tbl[idx], k_ivy_damage_weapon_tbl_PcFn)(actor);
    ivy_trigger_tendril_lash(actor);
    ivy_update_petal_bloom(actor);
    ik_update_head_yaw_only(actor, (s16) (actor->rot_y + (actor->ai_sub.facing_flipped << IVY_HALF_TURN_SHIFT)));
    ivy_apply_petal_rotations(actor);
}

void ivy_damage_light(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    u8 prev_r1;

    if (actor->ai_sub.charred_flag == 0) {
        actor->ai_sub.tendril_cmd = 6;
        actor->ai_sub.tendril_slot = 3;
    }
    if (actor->routine.b.r1 != 1) {
        if (((actor->hit_count % 3) & BYTE_MASK) || (actor->ai_sub.charred_flag != 0)) {
            ivy_spawn_esp((IvySpawnEspWork *)actor, IVY_PART_TORSO, 1);
        } else {
            ivy_spawn_esp((IvySpawnEspWork *)actor, ((actor_rand_u8() & 1) * 4) | 3, 1);
        }
    }
    if (actor->routine.b.r1 != WPN_FLAMETHROWER) {
        sndmgr_queue_actor_sfx(2, actor);
    }
    actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
    prev_r1 = actor->ai_sub.saved_r1;
    if (prev_r1 != 0) {
        actor->routine.w = (prev_r1 << IVY_WORD_SHIFT_16) + (actor->ai_sub.saved_r2 << 8) + actor->ai_sub.saved_r3 + RE2_RTN_MOVE_0;
        return;
    }
    actor->routine.w = RE2_RTN_MOVE_1;
    actor->ai_sub.tendril_cmd = 3;
    actor->ai_sub.tendril_slot = 3;
    actor->move_flags &= IVY_MOVE_FLG_LOCK_CLR;
}

void ivy_damage_knockback(IvyDmgKnockbackWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->knockback_flag != 0) {
        ivy_damage_light((IvyActorWork *)actor, anim_a, anim_b);
        return;
    }
    if (actor->routine.b.r2 == 0) {
        actor->routine.h.h2 = IVY_SUB_STEP_1;
        ((IvyDmgKnockbackGameState *)g_game_state)->ivy_global_flg &= ~IVY_GLOBAL_FLG_ATTACKING;
        { s32 t = actor_same_facing_hemi(actor, (s32 *)g_player_actor) & BYTE_MASK; s32 b = actor->facing_flipped * IVY_ANIM_FLIP_STRIDE + 3; actor->anim_state = (t + b) << IVY_WORD_SHIFT_24; }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_QUARTER);
        actor->saved_be_flg = 0;
        actor->saved_rot_y = 0;
        if (actor->knockback_flag == 0) {
            actor->atk_cooldown_a = 6;
            actor->spit_cooldown = 3;
        }
        if ((actor->hit_count % 3) != 0 || actor->knockback_flag != 0) {
            ivy_spawn_esp((IvySpawnEspWork *)actor, IVY_PART_TORSO, 0);
        } else {
            ivy_spawn_esp((IvySpawnEspWork *)actor, ((actor_rand_u8() & 1) << 2) | 3, 0);
        }
        sndmgr_queue_actor_sfx(IVY_SFX_KNOCKBACK, actor);
        actor->be_flg &= ~4;
        return;
    }
    actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_QUARTER) != 0) {
        if (actor->knockback_flag == 0) { actor->routine.w = RE2_RTN_MOVE_1; } else { actor->routine.w = IVY_RTN_POD_IDLE; }
        actor->col_ofs_x = (actor->facing_flipped == 0) ? IVY_COL_OFS_X : -IVY_COL_OFS_X;
        return;
    }
    actor_apply_local_vel_xz(actor, 0);
}

void ivy_damage_gunshot(IvyActorWork *actor) {
    if (actor->ai_sub.charred_flag == 0) {
        actor->ai_sub.tendril_cmd = 6;
        actor->ai_sub.tendril_slot = 3;
    }
    ivy_spawn_esp((IvySpawnEspWork *)actor, k_ivy_gunshot_fx_part_tbl[actor_rand_u8() & 7], 0);
    if (actor->routine.b.r1 == WPN_GATLING_GUN) {
        ivy_spawn_esp((IvySpawnEspWork *)actor, k_ivy_gunshot_fx_part_tbl[actor_rand_u8() & 7], 1);
    }
    sndmgr_queue_actor_sfx(2, actor);
    actor->routine.w = (actor->ai_sub.saved_r1 << IVY_WORD_SHIFT_16) + (actor->ai_sub.saved_r2 << 8) + actor->ai_sub.saved_r3 + RE2_RTN_MOVE_0;
}

void ivy_damage_heavy_hit(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r2 == 0) {
        if ((((u8)(actor->hit_count % 3)) != 0) || (actor->ai_sub.charred_flag != 0)) {
            ivy_spawn_esp((IvySpawnEspWork *)actor, IVY_PART_MOUTH, 2);
        } else {
            ivy_spawn_esp((IvySpawnEspWork *)actor, 5, 2);
        }
    }
    ivy_damage_light(actor, anim_a, anim_b);
}

void ivy_spawn_multi_esp(void *actor, s32 esp_idx, u32 count) {
    u32 i;
    s32 base_idx;

    i = 0;
    base_idx = actor_rand_u8() & 7;
    if (count != 0) {
        do {
            ivy_spawn_esp((IvySpawnEspWork *)actor, k_ivy_fx_part_id_tbl[base_idx + i], esp_idx & BYTE_MASK);
            i += 1;
        } while (i < count);
    }
}

void ivy_damage_grenade(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r2 == 0) {
        ivy_spawn_multi_esp(actor, 2, 6);
    }
    ivy_damage_light(actor, anim_a, anim_b);
}

void ivy_damage_flame(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    ivy_damage_light(actor, anim_a, anim_b);
    actor->ai_sub.tendril_cmd = IVY_TENDRIL_CMD_FLAME_DROP;
    actor->ai_sub.tendril_slot = actor_rand_u8() & 3;
    ivy_spawn_multi_esp(actor, 7, 2);
}

void ivy_damage_spark(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    ivy_spawn_esp((IvySpawnEspWork *)actor, k_ivy_fx_part_id_tbl[actor_rand_u8() & BIT_MASK_4], IVY_ESP_DEF_SPARK);
    ivy_spawn_esp((IvySpawnEspWork *)actor, k_ivy_fx_part_id_tbl[actor_rand_u8() & BIT_MASK_4], IVY_ESP_DEF_SPARK);
    actor->ai_sub.spark_timer = IVY_COOLDOWN_SHORT;
    ivy_damage_light(actor, anim_a, anim_b);
}

void ivy_damage_explosion(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if ((actor->routine.b.r2 == 0) && (actor->ai_sub.explosion_cd == 0)) {
        actor->ai_sub.explosion_cd = IVY_TURN_LOCK_FRAMES;
        ivy_spawn_multi_esp(actor, 2, 6);
    }
    ivy_damage_light(actor, anim_a, anim_b);
}

void ivy_die(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    F5_FPTR_GET(k_ivy_death_weapon_tbl[(s32)actor->routine.b.r1 - 1], k_ivy_death_weapon_tbl_PcFn)(actor, anim_a, anim_b);
    ik_update_head_yaw_only(actor, (s16) (actor->rot_y + (actor->ai_sub.facing_flipped << IVY_HALF_TURN_SHIFT)));
    actor_set_defeated_flag(actor);
}

void ivy_die_normal(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r2 == 0) {
        ivy_die_start(actor, anim_a, anim_b);
        if (actor->routine.b.r1 != 1) {
            ivy_spawn_esp((IvySpawnEspWork *)actor, IVY_PART_TORSO, 1);
        }
    } else {
        ivy_die_fall(actor, anim_a, anim_b);
    }
}

void ivy_die_start(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    IvyActorWork *pl;

    pl = (IvyActorWork *)g_player_actor;
    if (actor->ai_sub.grab_active_flg != 0) {
        pl->routine.b.r1 = 2;
        pl->routine.b.r2 = 0;
        pl->routine.b.r3 = 0;
        actor->ai_sub.grab_active_flg = 0U;
    }
    if (actor->ai_sub.charred_flag != 0) {
        actor->routine.w = IVY_RTN_CORPSE;
        return;
    }
    actor->routine.b.r2 = 1;
    actor->anim_state.w = (((actor->ai_sub.facing_flipped * IVY_ANIM_FLIP_STRIDE) + IVY_ANIM_ID_COLLAPSE) << IVY_WORD_SHIFT_24) + IVY_ANIM_BLEND_3F;
    ((IvyDieStartGameState *)g_game_state)->ivy_global_flg &= IVY_GLOBAL_FLG_ATTACKING_CLR;
    actor->move_flags |= 2;
    actor->be_flg |= 4;
}

void ivy_die_fall(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    actor_extract_anim_root_delta(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
        actor->routine.w = IVY_RTN_CORPSE;
    }
    actor_apply_local_vel_xz(actor, 0);
    actor_trigger_anim_sfx(actor);
    if (actor->ai_sub.charred_flag == 0) {
        actor->ai_sub.tendril_cmd = 6;
        actor->ai_sub.tendril_slot = 3;
    }
    if (*F5_PTR_GET(actor->step_tbl_ptr, s32) & IVY_STEP_FLG_HIT) {
        actor->ai_sub.tendril_cmd = IVY_TENDRIL_CMD_FALL_DONE;
        actor->ai_sub.tendril_slot = 3;
    }
}

void ivy_detach_parts(IvyActorWork *actor, u32 start_idx, u32 end_idx) {
    u32 i;
    s32 part_flags;
    IvyPart *p;
    u16 rot;

    for (i = start_idx; i < end_idx; i++) {
        p = &F5_PTR_GET(actor->parts, IvyPart)[i];
        part_flags = p->flags;
        if (g_game_state_save_hi.gore_flags & 8) {
            part_flags |= IVY_PART_FLG_DETACH_GORE;
        }
        p->flags = part_flags & IVY_PART_FLG_ATTACHED_CLR;
        rot = actor->rot_y;
        p->step_b = 0;
        p->vel_xz = IVY_DETACH_VEL_XZ;
        p->vel_y = IVY_DETACH_VEL_Y;
        p->step_a = IVY_DETACH_STEP_A;
        p->gravity = IVY_DETACH_GRAVITY;
        p->tint_color = IVY_TINT_DETACHED;
        p->dir_yaw = rot;
    }
}

void ivy_die_shotgun(IvyDieShotgunWork *actor, s32 anim_a, s32 anim_b) {
    s32 s1;
    s32 s2;
    s32 routine_id;
    u8 rem;

    routine_id = actor->routine_1;
    if (actor->routine_2 == 0) {
        ivy_die_start((IvyActorWork *)actor, anim_a, anim_b);
        rem = actor->hit_count % 3;
        actor->move_flags |= 1;
        if (rem != 0 || actor->knockback_flag != 0) {
            s1 = IVY_PART_PETAL_A;
            s2 = IVY_PART_L_ARM_START;
        } else {
            s1 = 6;
            s2 = IVY_PART_HEAD;
        }
        ivy_spawn_esp((IvySpawnEspWork *)actor, s1 - 1, 0);
        if (actor->hit_count < 3 || routine_id == 6 || routine_id == 8) {
            ivy_detach_parts((IvyActorWork *)actor, s1, s2);
        }
    } else {
        ivy_die_fall((IvyActorWork *)actor, anim_a, anim_b);
    }
}

void ivy_die_grenade(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r2 == 0) {
        ivy_die_dismember_start(actor, anim_a, anim_b);
        actor->ai_sub.tendril_cmd = IVY_TENDRIL_CMD_BLAST_OFF;
        actor->ai_sub.tendril_slot = ((u8)actor_rand_u8() % 3U) | S8_SIGN_BIT;
        return;
    }
    ivy_die_fall(actor, anim_a, anim_b);
}

void ivy_die_dismember_start(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    s32 fx_part;
    s32 start_idx;
    s32 end_idx;

    ivy_die_start(actor, anim_a, anim_b);
    actor->move_flags |= 1;
    if (((actor->hit_count % 3) != 0) || (actor->ai_sub.charred_flag != 0)) {
        start_idx = IVY_PART_PETAL_A;
        end_idx = IVY_PART_L_ARM_START;
    } else {
        start_idx = 6;
        end_idx = IVY_PART_HEAD;
    }
    fx_part = (start_idx - 1) & BYTE_MASK;
    ivy_spawn_esp((IvySpawnEspWork *)actor, fx_part, 0);
    ivy_spawn_esp((IvySpawnEspWork *)actor, fx_part, 3);
    ivy_detach_parts(actor, start_idx, end_idx);
}

void ivy_die_fire(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    IvyAiSub *sub;

    sub = &actor->ai_sub;
    if (sub->charred_flag == 0) {
        if (actor->routine.b.r2 == 0) {
            ivy_spawn_multi_esp(actor, 3, 6);
            ivy_spawn_multi_esp(actor, 3, 6);
            actor->be_flg &= ~4;
            ivy_die_start(actor, anim_a, anim_b);
            ((IvyDieFireGameState *)g_game_state)->ivy_global_flg &= IVY_GLOBAL_FLG_ATTACKING_CLR;
            sub->tendril_cmd = 7;
            sub->tendril_slot = 3;
            sub->burn_flags = 1;
        } else {
            ivy_die_fall(actor, anim_a, anim_b);
        }
    } else if (actor->routine.b.r2 == 0) {
        actor->routine.b.r2 = 1;
        actor->phase_timer = IVY_FIRE_POD_DEATH_TICKS;
        ivy_spawn_multi_esp(actor, 3, 6);
        ivy_spawn_multi_esp(actor, 3, 6);
        sub->tendril_cmd = 7;
        sub->tendril_slot = 3;
        sub->burn_flags = 1;
    } else {
        if (--actor->phase_timer == 0) {
            actor->routine.w = IVY_RTN_CORPSE;
        }
    }
    ivy_fade_part_tint(actor);
}

void ivy_die_acid(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    u32 i;
    if (actor->routine.b.r2 == 0) {
        ivy_die_start(actor, anim_a, anim_b);
        actor->ai_sub.tendril_cmd = IVY_TENDRIL_CMD_ACID_DIE;
        actor->ai_sub.tendril_slot = 3;
        ivy_spawn_multi_esp(actor, 8, 4);
        for (i = 0; i < IVY_PART_COUNT; i++) {
            s32 off = i * sizeof(IvyPart);
            ((IvyPart *)((u8 *)F5_PTR_GET(actor->parts, IvyPart) + off))->tint_color = IVY_TINT_ACID_DEAD;
        }
        return;
    }
    ivy_die_fall(actor, anim_a, anim_b);
}

void ivy_die_spark(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    u32 part_idx;
    IvyAiSub *sub;
    IvyPart *p;

    sub = &actor->ai_sub;
    if (actor->routine.b.r2 == 0) {
        ivy_die_start(actor, anim_a, anim_b);
        ivy_spawn_esp((IvySpawnEspWork *)actor, k_ivy_fx_part_id_tbl[actor_rand_u8() & BIT_MASK_4], IVY_ESP_DEF_SPARK);
        ivy_spawn_esp((IvySpawnEspWork *)actor, k_ivy_fx_part_id_tbl[actor_rand_u8() & BIT_MASK_4], IVY_ESP_DEF_SPARK);
        ivy_spawn_esp((IvySpawnEspWork *)actor, k_ivy_fx_part_id_tbl[actor_rand_u8() & BIT_MASK_4], IVY_ESP_DEF_SPARK);
        actor->head_part_idx = 0;
        sub->spark_timer = IVY_SPARK_DIE_TIMER;
        sub->tendril_cmd = 7;
        sub->tendril_slot = 3;
        for (part_idx = 0; part_idx < IVY_PART_COUNT_U; part_idx++) {
            p = &F5_PTR_GET(actor->parts, IvyPart)[part_idx];
            p->tint_color = IVY_TINT_SPARK_DEAD;
        }
    } else {
        ivy_die_fall(actor, anim_a, anim_b);
    }
    sub->burn_flags = 1;
}

void ivy_fade_part_tint(IvyActorWork *actor) {
    s32 tint;
    s32 green;
    s32 red;
    s32 blue;
    u32 part_idx;
    IvyPart *part;

    for (part_idx = 0; part_idx < IVY_PART_COUNT_U; part_idx++) {
        part = &F5_PTR_GET(actor->parts, IvyPart)[part_idx];
        tint = part->tint_color;
        red = tint & BYTE_MASK;
        if (red != 0) {
            red -= 1;
        }
        green = tint & IVY_TINT_G_MASK;
        if (green != 0) {
            green -= IVY_TINT_G_STEP;
        }
        blue = tint & IVY_TINT_B_MASK;
        if (blue & IVY_TINT_B_MASK) {
            blue += IVY_TINT_B_DEC;
        }
        part->tint_color = (s32)(blue | green | red);
    }
}

void ivy_die_magnum(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r2 == 0) {
        ivy_die_dismember_start(actor, anim_a, anim_b);
        actor->ai_sub.tendril_cmd = IVY_TENDRIL_CMD_BLAST_OFF;
        actor->ai_sub.tendril_slot = 3;
        if (actor_rand_u8() & 1) {
            ivy_detach_parts(actor, IVY_PART_L_ARM_START, IVY_PART_R_ARM_START);
            ivy_spawn_esp((IvySpawnEspWork *)actor, IVY_PART_L_ARM_START, 0);
        } else {
            ivy_detach_parts(actor, IVY_PART_R_ARM_START, IVY_PART_COUNT);
            ivy_spawn_esp((IvySpawnEspWork *)actor, IVY_PART_R_ARM_START, 0);
        }
    } else {
        ivy_die_fall(actor, anim_a, anim_b);
    }
}

void ivy_event_noop(void) {
}

void ivy_player_grab_update(IvyActorWork *player) {
    F5_FPTR_GET(k_ivy_pl_grab_tbl[player->routine.b.r1], IvyDispatchFn)();
}

void ivy_player_grab_pull(IvyActorWork *player, s32 anim_a, s32 anim_b) {
    s32 dx;
    s32 dz;
    s32 pull_ofs;
    s8 rem_steps;
    IvyActorWork *grabber;

    grabber = F5_PTR_GET(player->grapple_actor, IvyActorWork);
    if (player->routine.b.r2 == 0) {
        player->routine.b.r2 = 1U;
        player->anim_state.w = IVY_ANIM_BLEND_3F;
        player->move_flags |= 1;
        dx = player->pos_x.w - grabber->pos_x.w;
        dz = player->pos_z.w - grabber->pos_z.w;
        player->grab_dist_ofs = gte_sqrt_u32((dx * dx) + (dz * dz)) - IVY_GRAB_PULL_BASE_DIST;
        player->action_sub_cnt = 7;
        sndmgr_queue_sfx_3d(IVY_SFX_PL_GRAB_START, &player->pos_x);
    }
    rem_steps = player->action_sub_cnt;
    if (rem_steps != 0) {
        pull_ofs = rem_steps * ((s32) (player->grab_dist_ofs << IVY_WORD_SHIFT_16) >> IVY_WORD_SHIFT_19);
        player->action_sub_cnt--;
    } else {
        pull_ofs = 0;
    }
    ivy_position_grabbed_player((IvyGrabPosWork *)player, (IvyGrabPosWork *)grabber, pull_ofs + IVY_GRAB_PULL_BASE_DIST);
    if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
        player->routine.b.r1 = 1;
        player->routine.h.h2 = 0;
    }
}

void ivy_player_grab_struggle(IvyActorWork *player, s32 anim_a, s32 anim_b) {
    IvyActorWork *grabber;
    s32 pull_ofs;
    s8 rem_steps;
    u8 next_delay;
    u8 step;

    step = player->routine.b.r2;
    grabber = F5_PTR_GET(player->grapple_actor, IvyActorWork);
    switch (step) {
    case IVY_PLGRAB_STRUGGLE_HOLD:
        break;
    case IVY_PLGRAB_STRUGGLE_INIT:
        player->anim_state.w = IVY_PL_ANIM_GRAB_STRUGGLE;
        player->routine.b.r2 = 1U;
        player->action_sub_cnt = IVY_GRAB_STRUGGLE_STEPS;
        pad_rumble_add_large(IVY_RUMBLE_DUR_MED, IVY_RUMBLE_AMP_MED, 0);
        pad_rumble_add_ramp(IVY_RUMBLE_DUR_LONG, IVY_RUMBLE_AMP_MED, IVY_RUMBLE_DECAY_LOW, IVY_RUMBLE_DELAY_20);
        break;
    case IVY_PLGRAB_STRUGGLE_HIT:
        if (player->routine.b.r3 == 0) {
            player->routine.b.r3 = 1U;
            player->hit_delay_cnt = 1;
        }
        next_delay = player->hit_delay_cnt - 1;
        player->hit_delay_cnt = next_delay;
        if ((next_delay << IVY_WORD_SHIFT_24) == 0) {
            player->routine.h.h2 = IVY_SUB_STEP_1;
            sndmgr_queue_sfx_3d(IVY_SFX_PL_GRAB_HIT, &player->pos_x);
            ivy_spawn_esp((IvySpawnEspWork *)player, 0, 8);
            pad_rumble_add_small(IVY_RUMBLE_DUR_SHORT, 0);
            pad_rumble_add_large(6, IVY_RUMBLE_AMP_HIT, 2);
            pad_rumble_add_large(IVY_RUMBLE_DUR_MED, IVY_RUMBLE_AMP_MED, 8);
            pad_rumble_add_ramp(IVY_RUMBLE_DUR_MED, IVY_RUMBLE_AMP_MED, IVY_RUMBLE_DECAY_LOW, IVY_RUMBLE_DELAY_28);
        }
        break;
    }
    rem_steps = player->action_sub_cnt;
    if (rem_steps != 0) {
        player->action_sub_cnt--;
        pull_ofs = (rem_steps * IVY_GRAB_STRUGGLE_PULL_DELTA) / IVY_GRAB_STRUGGLE_STEPS;
    } else {
        pull_ofs = 0;
    }
    ivy_position_grabbed_player((IvyGrabPosWork *)player, (IvyGrabPosWork *)grabber, pull_ofs + IVY_GRAB_STRUGGLE_BASE_DIST);
    if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_FAST) != 0) {
        player->anim_state.b.b2 = IVY_ANIM_BLEND_BYTE_1F;
    }
}

void ivy_player_grab_escape(IvyActorWork *player, s32 anim_a, s32 anim_b) {
    u16 escape_dist;

    if (player->routine.b.r2 == 0) {
        player->routine.b.r2 = 1U;
        player->anim_state.w = IVY_PL_ANIM_GRAB_ESCAPE;
        actor_extract_anim_root_delta(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
        player->phase_timer = IVY_GRAB_STRUGGLE_BASE_DIST;
        return;
    }
    actor_extract_anim_root_delta(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
    if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
        player->routine.w = RE2_RTN_MOVE_0;
        player->invuln_flags &= BIT_MASK_7;
        player->be_flg &= ~IVY_BE_FLG_GRAB_LOCK;
    }
    actor_apply_local_vel_xz(player, ANGLE_180);
    escape_dist = player->phase_timer + player->vel_x;
    player->phase_timer = escape_dist;
    if ((s16) escape_dist >= IVY_GRAB_ESCAPE_UNLOCK_DIST) {
        player->be_flg &= ~IVY_BE_FLG_GRAB_LOCK;
    }
}

void ivy_player_death_update(IvyActorWork *player) {
    F5_FPTR_GET(k_ivy_pl_death_tbl[player->routine.b.r1], IvyDispatchFn)();
}

s32 ivy_player_decap_hold(IvyActorWork *player, s32 anim_a, s32 anim_b) {
    if (player->routine.b.r2 == 0) {
        player->routine.b.r2 = 1U;
        player->anim_state.w = IVY_PL_ANIM_DECAP_HOLD;
        player->move_flags |= 1;
    }
    return skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
}

void ivy_player_decap_lifted(IvyActorWork *player, s32 anim_a, s32 anim_b) {
    s32 step;

    step = player->routine.b.r2;
    switch (step) {
    case IVY_PLDECAP_LIFT_INIT:
        player->routine.b.r2 = 1U;
        player->anim_state.w = IVY_ANIM_BLEND_3F;
        player->move_flags |= 1;
    case IVY_PLDECAP_LIFT_RAISE:
        player->rot_y += ANGLE_180;
        actor_apply_grapple_offset(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        player->rot_y -= ANGLE_180;
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
            player->routine.b.r2 = 2U;
            player->anim_state.w = IVY_PL_ANIM_DECAP_SUSPEND;
            return;
        }
        return;
    case IVY_PLDECAP_LIFT_SUSPEND:
        player->rot_y += ANGLE_180;
        actor_apply_grapple_offset(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        player->rot_y -= ANGLE_180;
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM) != 0) {
            player->routine.b.r1 = 2;
            player->routine.h.h2 = 0;
        }
        break;
    }
}

void ivy_player_decap_drop(IvyActorWork *player, s32 anim_a, s32 anim_b) {
    u8 step;

    step = player->routine.b.r2;
    switch (step) {
    case IVY_PLDECAP_DROP_INIT:
        player->routine.b.r2 = 1U;
        player->anim_state.w = IVY_PL_ANIM_DECAP_DROP;
        player->be_flg |= 8;
    case IVY_PLDECAP_DROP_FALL:
        player->rot_y += ANGLE_180;
        actor_apply_grapple_offset(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), 0);
        player->rot_y -= ANGLE_180;
        player->routine.b.r1 += skelanim_step_euler_keyframe(player, F5_PTR(void, anim_a), F5_PTR(void, anim_b), IVY_SKEL_STEP_NORM);
        break;
    case IVY_PLDECAP_DROP_DONE:
        break;
    }
}

void ivy_corpse_settle(IvyActorWork *actor) {
    actor->ai_sub.burn_flags = 0;
    actor->be_flg |= IVY_BE_FLG_GRAB_LOCK;
    ivy_expand_blood_pool(actor);
}

void ivy_expand_blood_pool(IvyActorWork *actor) {
    IvyShadowSlot *slot = F5_PTR_GET(actor->shadow_slot, IvyShadowSlot);

    switch (actor->ai_sub.blood_pool_step) {
    case IVY_BLOOD_INIT:
        actor->ai_sub.blood_pool_step = IVY_BLOOD_EXPAND;
        shadow_set_slot_color(slot, IVY_BLOOD_POOL_COLOR);
        actor->hit_delay_cnt = IVY_BLOOD_POOL_TICKS;
    case IVY_BLOOD_EXPAND:
        slot->radius_x += 8;
        slot->radius_z += 8;
        if (--actor->hit_delay_cnt == 0) {
            actor->ai_sub.blood_pool_step = IVY_BLOOD_DONE;
        }
        break;
    case IVY_BLOOD_DONE:
        break;
    }
}

void ivy_update_petal_bloom(IvyActorWork *actor) {
    F5_FPTR_GET(k_ivy_petal_bloom_tbl[actor->ai_sub.petal_bloom_state], IvyPetalBloomFn)(actor, &actor->ai_sub);
}

void ivy_petal_idle(void) {
}

void ivy_petal_open(s32 actor_addr, IvyAiSub *ai) {
    u16 next_angle;

    if (ai->petal_bloom_done == 0) {
        ai->petal_active = 1;
        next_angle = ai->petal_angle + ai->petal_bloom_speed;
        ai->petal_angle = next_angle;
        if ((s16) next_angle >= ANGLE_22_5) {
            ai->petal_bloom_done = 1U;
            ai->petal_angle = (u16)ANGLE_22_5;
        }
    }
}

void ivy_petal_close(s32 actor_addr, IvyAiSub *ai) {
    u16 next_angle;

    if (ai->petal_bloom_done == 0) {
        ai->petal_active = 1;
        next_angle = ai->petal_angle - ai->petal_bloom_speed;
        ai->petal_angle = next_angle;
        if ((next_angle << IVY_WORD_SHIFT_16) <= 0) {
            ai->petal_bloom_done = 1U;
            ai->petal_angle = 0U;
            ai->petal_active = 0;
        }
    }
}

void *ivy_select_target(IvySelectTargetWork *actor) {
    void *ret = (s32 *)g_player_actor;
    s32 masked;
    s32 v28C = actor->dist_to_player;
    s32 v290 = actor->dist_to_partner;
    actor->target_partner = 0;
    masked = v290 & IVY_PARTNER_DIST_MASK;
    if ((((IvySelectTargetGameState *)g_game_state)->status_flg & IVY_STATUS_FLG_HAS_PARTNER) && (v28C >= IVY_DIST_PARTNER_SWITCH || masked >= IVY_DIST_PARTNER_SWITCH) &&
        ((v290 & IVY_PARTNER_STATE_MASK) == IVY_PARTNER_VALID_FLAG) && (masked < v28C)) {
        ret = F5_PTR_GET(((IvySelectTargetGameState *)g_game_state)->partner_actor, void);
        actor->target_partner = 1;
    }
    return ret;
}

s32 ivy_hit_target_part(IvyHitTargetWork *actor, IvyHitTargetWork *target, s32 part_idx, s32 hit_radius) {
    s32 dmg_res;
    u32 flag;
    u32 flag2;

    flag = actor->hit_damage >> 15;
    flag2 = flag;
    if (actor_within_xz_dist(target->pos_buf, F5_PTR_GET(actor->parts, IvyHitTargetPart)[part_idx].world_pos, hit_radius) != 0 && !(target->invuln_flags & S8_SIGN_BIT) && actor->floor_id == target->floor_id) {
    if (target->hp >= 0) {
        if (target == (IvyHitTargetWork *)g_player_actor) {
            dmg_res = pl_apply_damage(actor->hit_part_mode, flag);
        } else {
            dmg_res = partner_ai_apply_damage(actor, actor->hit_part_mode, flag2);
        }
        switch (dmg_res) {
        case IVY_DMG_RESULT_DANGER:
            ((IvyHitTargetGameState *)g_game_state)->ivy_global_flg |= IVY_GLOBAL_FLG_DANGER;
        case IVY_DMG_RESULT_NORMAL:
            ivy_apply_hit_stagger((IvyActorWork *)target, actor->facing_flipped ^ actor_same_facing_hemi(actor, target));
            break;
        case IVY_DMG_RESULT_LETHAL:
            ivy_apply_kill((IvyActorWork *)target);
            break;
        default:
            break;
        }
    }
    sndmgr_queue_actor_sfx(1, actor);
    return 1;
    }
    return 0;
}

s32 ivy_check_whip_hit(void *actor) {
    IvyWhipHitDef *p0;
    u32 i;
    p0 = k_ivy_whip_hit_part_tbl;
    for (i = 0; i < 4; i++) {
        if (ivy_hit_target_part((IvyHitTargetWork *)actor, (IvyHitTargetWork *)g_player_actor, p0->part_id, p0->radius) != 0) {
            return 1;
        }
        if ((g_game_state_hi.status_flg & IVY_STATUS_FLG_HAS_PARTNER) && (ivy_hit_target_part((IvyHitTargetWork *)actor, (IvyHitTargetWork *)F5_PTR_GET(g_game_state_hi.partner_actor, s32), p0->part_id, p0->radius) != 0)) {
            return 1;
        }
        p0++;
    }
    return 0;
}

void ivy_apply_hit_stagger(IvyActorWork *target, u8 hit_side) {
    target->routine.b.r0 = RE2_ROUTINE_DAMAGE;
    target->routine.b.r1 = hit_side + 2;
    target->routine.b.r2 = 0;
    target->routine.b.r3 = 0;
    target->invuln_flags |= S8_SIGN_BIT;
    pad_rumble_add_small(3, 0);
    pad_rumble_add_large(8, IVY_RUMBLE_AMP_HIGH, 0);
}

void ivy_apply_kill(IvyActorWork *target) {
    target->routine.b.r0 = RE2_ROUTINE_DEAD;
    target->routine.b.r1 = 0;
    target->routine.b.r2 = 0;
    target->routine.b.r3 = 0;
}

void ivy_apply_petal_rotations(IvyActorWork *actor) {
    s32 angle, neg_angle;
    IvyPart *parts, *p;
    if (actor->ai_sub.petal_active != 0) {
        parts = F5_PTR_GET(actor->parts, IvyPart);
        angle = actor->ai_sub.petal_angle;
        neg_angle = -angle;
        parts[IVY_PART_MOUTH].rot_z = neg_angle;
        gte_rot_matrix_yxz(&parts[IVY_PART_MOUTH].rot_x, parts[IVY_PART_MOUTH].local_mtx);
        p = &parts[IVY_PART_PETAL_A];
        p->rot_y = angle;
        angle *= 2;
        p->rot_z = angle;
        gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
        p = &parts[IVY_PART_PETAL_B];
        p->rot_y = neg_angle;
        p->rot_z = angle;
        gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
    }
}

s32 ivy_check_half_hp_bloom(IvyActorWork *actor) {
    s16 cur_hp;

    cur_hp = actor->hp;
    if ((cur_hp <= actor->ai_sub.half_hp) && (cur_hp >= 0) && (actor->ai_sub.petal_active == 0)) {
        actor->routine.b.r1 = 7;
        actor->routine.h.h2 = 0;
        return 1;
    }
    return 0;
}

s32 ivy_trigger_tendril_lash(IvyActorWork *actor) {
    IvyAiSub *s2;
    IvyActorWork *s0;
    s32 s3;
    s16 s1;
    s32 a0;

    s2 = &actor->ai_sub;
    if (actor->ai_sub.target_partner != 0) {
        s0 = (IvyActorWork *)F5_PTR_GET(((IvyLashGameState *)g_game_state)->partner_actor, void);
    } else {
        s0 = (IvyActorWork *)g_player_actor;
    }
    if (actor->ai_sub.target_partner != 0) {
        s3 = actor->dist_to_partner & IVY_PARTNER_DIST_MASK;
    } else {
        s3 = actor->dist_to_player;
    }
    s1 = actor_calc_turn_step_xz(actor, s0->pos_x.w, s0->pos_z.w, ANGLE_22_5);
    actor_calc_turn_step_xz(actor, s0->pos_x.w, s0->pos_z.w, IVY_LASH_CHECK_ARC);
    if (s0->hp < 0) {
        return 0;
    }
    if (s3 >= IVY_DIST_GRAB_MAX) {
        s2->lash_cd = IVY_COOLDOWN_LASH;
        return 0;
    }
    if (s2->lash_cd != 0) {
        s2->lash_cd -= 1;
        return 0;
    }
    a0 = (s1 < 0) ? 1 : 2;
    if (s2->lash_slot_timers[a0 - 1] == 0 && !(((IvyLashGameState *)g_game_state)->ivy_global_flg & IVY_GLOBAL_FLG_GRAB_LOCK)) {
        s2->tendril_slot = a0;
        s2->tendril_cmd = 4;
        s2->lash_slot_timers[s2->tendril_slot - 1] = IVY_COOLDOWN_SHORT;
        return 1;
    }
    return 0;
}

void ivy_spawn_esp(IvySpawnEspWork *actor, u8 part_idx, u8 esp_idx) {
    SVec vec;
    IvySpawnEspWork *pl;
    IvySpawnEspWork *w;
    s32 ang;
    IvySpawnEspPart *part;
    IvyEspDefEntry *ent;
    u8 flags;
    u32 type;

    ent = &k_ivy_esp_def_tbl[esp_idx];
    w = F5_PTR(IvySpawnEspWork, F5_PTR_ADDR(actor) | ((F5_PTR_ADDR(actor) << 1) & 1U));
    if (w->target_partner != 0) {
        pl = F5_PTR_GET(((IvySpawnEspGameState *)g_game_state)->partner_actor, IvySpawnEspWork);
    } else {
        pl = (IvySpawnEspWork *)g_player_actor;
    }
    ang = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, pl->pos_x_lo, pl->pos_z_lo);
    part = &F5_PTR_GET(w->parts, IvySpawnEspPart)[part_idx];
    flags = ent->world_space_flg;
    type = flags & BIT_MASK_7;
    if (!(flags & S8_SIGN_BIT)) {
        vec.x = part->world_x_lo;
        vec.y = part->world_y_lo;
        vec.z = part->world_z_lo;
        esp_spawn_basic((type << IVY_WORD_SHIFT_24) | ((ent->esp_seq_base + ent->esp_seq_ofs) << IVY_WORD_SHIFT_16) | ent->esp_param, ang, &k_gte_identity_mtx, &vec);
    } else {
        vec.z = 0;
        vec.y = 0;
        vec.x = 0;
        esp_spawn_basic((type << IVY_WORD_SHIFT_24) | ((ent->esp_seq_base + ent->esp_seq_ofs) << IVY_WORD_SHIFT_16) | ent->esp_param, ang, part->world_mtx, &vec);
    }
}

s32 ivy_drop_child_tendril(IvyActorWork *actor, s32 slot_idx) {
    IvyAiSub *sub;

    sub = &actor->ai_sub;
    if ((sub->tendril_mask >> slot_idx) & 1) {
        sub->tendril_cmd = IVY_TENDRIL_CMD_DETACH_ONE;
        sub->tendril_slot = slot_idx;
        sub->tendril_mask &= ~(1 << slot_idx);
        return 0;
    }
    return 1;
}

s32 ivy_check_part_wall_hit(IvyActorWork *actor, s32 part_idx, s32 radius) {
    return sca_check_actor_collision(F5_PTR_GET(actor->parts, IvyPart)[part_idx].world_pos, radius, 1 << actor->floor_id, FX_QUARTER);
}

s16 ivy_direction_check(IvyActorWork *actor, s32 target_x, s32 target_z, s32 turn_step) {
    s32 step_shifted;
    u16 saved_yaw;

    saved_yaw = actor->rot_y;
    actor->rot_y = saved_yaw + (actor->ai_sub.facing_flipped << IVY_HALF_TURN_SHIFT);
    step_shifted = actor_calc_turn_step_xz(actor, target_x, target_z, (s16) turn_step) << IVY_WORD_SHIFT_16;
    actor->rot_y = saved_yaw;
    return step_shifted >> IVY_WORD_SHIFT_16;
}

void ivy_update_part_matrices(IvyActorWork *actor) {
    IvyPart *parts;
    u8 *local_mtx;
    u8 *p0_world;
    u8 *p9_world;
    u8 *p10_world;
    u8 *p14_world;
    u8 *p20_world;

    local_mtx = actor->local_mtx;
    parts = F5_PTR_GET(actor->parts, IvyPart);
    gte_rot_matrix_yxz(&actor->rot_x, local_mtx);
    p0_world = parts[0].world_mtx;
    gte_comp_matrix_asm(local_mtx, parts[0].local_mtx, p0_world);
    gte_comp_matrix_asm(p0_world, parts[1].local_mtx, parts[1].world_mtx);
    gte_comp_matrix_asm(p0_world, parts[5].local_mtx, parts[5].world_mtx);
    p9_world = parts[IVY_PART_HEAD].world_mtx;
    gte_comp_matrix_asm(p0_world, parts[IVY_PART_HEAD].local_mtx, p9_world);
    p10_world = parts[IVY_PART_TORSO].world_mtx;
    gte_comp_matrix_asm(p9_world, parts[IVY_PART_TORSO].local_mtx, p10_world);
    p14_world = parts[IVY_PART_L_ARM_START].world_mtx;
    gte_comp_matrix_asm(p10_world, parts[IVY_PART_L_ARM_START].local_mtx, p14_world);
    gte_comp_matrix_asm(p14_world, parts[15].local_mtx, parts[15].world_mtx);
    p20_world = parts[IVY_PART_R_ARM_START].world_mtx;
    gte_comp_matrix_asm(p10_world, parts[IVY_PART_R_ARM_START].local_mtx, p20_world);
    gte_comp_matrix_asm(p20_world, parts[21].local_mtx, parts[21].world_mtx);
}

void ivy_position_grabbed_player(IvyGrabPosWork *player, IvyGrabPosWork *grabber, s32 dist) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    IvyGrabPosPart *base;
    IvyGrabPosPart *head_part;

    head_part = &F5_PTR_GET(grabber->parts, IvyGrabPosPart)[grabber->head_part_idx];
    sv1.vx = grabber->rot_x;
    sv1.vy = ((grabber->rot_y + head_part->rot_y) + head_part->yaw_ofs + (grabber->facing_flipped << IVY_HALF_TURN_SHIFT)) & ANGLE_MASK;
    sv1.vz = grabber->rot_z;
    gte_rot_matrix_yxz(&sv1, &mat);
    sv2.vx = dist;
    sv2.vz = 0;
    sv2.vy = 0;
    gte_apply_matrix_sv_asm(&mat, &sv2, &sv1);
    player->pos_x = grabber->pos_x + sv1.vx;
    player->pos_z = grabber->pos_z + sv1.vz;
}

s16 ivy_check_part_to_player(IvyPartDistWork *actor, u32 part_idx, s16 turn_step, s32 *out_dist) {
    s32 sav_x;
    s32 sav_z;
    s32 sav_y;
    s32 dx;
    s32 dz;
    s16 ret;
    IvyPartDistPart *p;
    IvyPartDistWork *pl;

    sav_x = actor->pos_x;
    sav_z = actor->pos_z;
    sav_y = actor->rot_y;
    p = &F5_PTR_GET(actor->parts, IvyPartDistPart)[part_idx];
    actor->pos_x = p->world_x;
    actor->pos_z = p->world_z;
    pl = (IvyPartDistWork *)g_player_actor;
    if (part_idx >= 9U) {
        p = &F5_PTR_GET(actor->parts, IvyPartDistPart)[actor->head_part_idx];
        actor->rot_y += p->yaw_ofs;
    }
    dx = actor->pos_x - pl->pos_x;
    dz = actor->pos_z - pl->pos_z;
    *out_dist = gte_sqrt_u32(dx * dx + dz * dz);
    ret = ivy_direction_check((IvyActorWork *)actor, pl->pos_x, pl->pos_z, turn_step);
    actor->pos_x = sav_x;
    actor->pos_z = sav_z;
    actor->rot_y = sav_y;
    return ret;
}

void ivy_check_entity_collision(IvyCollEntity *actor) {
    IvyCollEntityPtrCell *p;

    col_update_actor_cylinders(actor, &actor->pos_x);
    actor->coll_hit_idx = INVALID_IDX_U8;
    for (p = g_enemy_ptr_list; p != F5_PTR_GET(((IvyCollGameState *)g_game_state)->enemy_list_end, IvyCollEntityPtrCell); p++) {
        IvyCollEntity *e = F5_PTR_GET(*p, IvyCollEntity);
        if (actor != e && (e->be_flg & 1)) {
            col_actor_vs_actor(e, actor);
        }
    }
}
