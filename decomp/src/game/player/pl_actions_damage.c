/* Merged Pure-C TU: ovl01/game/ovl01_mod_128 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Player state, flag, and actor ID constants */
#define PL_RTN_DEAD_POOL                0x07000000
#define PL_ACTOR_ID_SHERRY              0x0F
#define PL_ENEMY_ID_BASE                0x10

#define PL_GSTAT_LOCK_INPUT             0x40
#define PL_GSTAT_ACTION_BUSY            0x80
#define PL_GSTAT_PICKUP_LOCK            0xC0
#define PL_GSTAT_PUSH_ACTIVE            0x2000
#define PL_GSTAT_OPEN_PICKUP_UI         0x8000
#define PL_SYS_FLG_PLAYER_DEAD          0x04000000

#define PL_KEYFRAME_FOOTSTEP_FLG        0x4000
#define PL_KEYFRAME_FOOT_SIDE_FLG       0x2000
#define PL_HP_FLG_DANGER_SAVED          0x1000
#define PL_HP_FLG_DANGER_SAVED_CLR      0xEFFF
#define PL_DMG_FLG_KNOCKED              0x12
#define PL_DMG_FLG_KNOCKED_CLR          0xED
#define PL_PAD_FORWARD_BIT              0x10

/* Yaw alignment & floor step geometry */
#define PL_YAW_SNAP_MASK                0x3E0
#define PL_YAW_CARDINAL_MASK            0xFF00
#define PL_SCA_FLOOR_QUERY_MASK         0x8000
#define PL_FLOOR_HEIGHT_UNIT            (-1800)

/* Skeletal animation playback flags and packed animation control words */
#define PL_SKEL_PLAY_NORMAL             0x200
#define PL_SKEL_PLAY_FAST               0x400
#define PL_SKEL_PLAY_REV_NORMAL         0x10200
#define PL_SKEL_PLAY_REV_FAST           0x10400

#define PL_ANIM_BLEND_3                 0x300
#define PL_ANIM_BLEND_7                 0x700
#define PL_ANIM_PICKUP                  0x06000700
#define PL_ANIM_CLIMB_UP_ALT_SKIP       0x06560500
#define PL_ANIM_CLIMB_DN_STEP           0x07000700
#define PL_ANIM_CLIMB_DN_FALL           0x08000000
#define PL_ANIM_PUSH_BRACE              0x07000700
#define PL_ANIM_PUSH_SHOVE              0x08000700
#define PL_ANIM_FLINCH_LIGHT            0x05000300
#define PL_ANIM_KDBACK_LAUNCH           0x02000300
#define PL_ANIM_KDBACK_RECOVER          0x03000300
#define PL_ANIM_KDBACK_WALL_HIT         0x00000300
#define PL_ANIM_KD_DOWN                 0x04000300
#define PL_ANIM_KD_RISE_ROLL            0x01000300
#define PL_ANIM_KD_RISE_STAND           0x06000300
#define PL_ANIM_KDFRONT_FALL            0x05000300
#define PL_ANIM_DEATH_COLLAPSE          0x02000700

/* Sound effect IDs and ESP effect codes */
#define PL_SFX_PUSH_STOP                0x02000001
#define PL_SFX_PUSH_SHOVE               0x02040001
#define PL_SFX_WALL_IMPACT              0x02290001
#define PL_SFX_GROUND_SLIDE             0x022A0001
#define PL_SFX_DMG_VOICE_0              0x04000001
#define PL_SFX_DMG_VOICE_1              0x04010001
#define PL_SFX_DMG_VOICE_2              0x04020001
#define PL_SFX_DEATH_VOICE              0x04030001

#define PL_ESP_WATER_SPLASH_BASE        0x1A000000
#define PL_ESP_WATER_SPLASH_PARAM       0x60C
#define PL_ESP_MUZZLE_FLASH             0x070002C8
#define PL_WATER_FOOT_OFS_Y             300

/* Stairs, climb, push, and auto-walk tuning */
#define PL_STAIRS_TURN_SPEED            0x50
#define PL_STAIRS_TURN_TOL              0x28
#define PL_STAIRS_OFS_STEP              0x14
#define PL_STAIRS_OFS_MAX               0xC8
#define PL_STAIRS_SETTLE_DELTA          0x32
#define PL_STAIRS_SETTLE_DONE_FRAME_U   0x0AU

#define PL_CLIMB_UP_INIT_SPD            0x32
#define PL_CLIMB_UP_GRAB_FRAME          0x11
#define PL_CLIMB_UP_VAULT_FRAME         0x1D
#define PL_CLIMB_UP_END_FRAME           0x31
#define PL_CLIMB_UP_SHERRY_SKIP_F       0x39
#define PL_CLIMB_UP_SHERRY_VAULT_F      0x63
#define PL_CLIMB_UP_SHERRY_END_F        0x77
#define PL_CLIMB_UP_VAULT_SPD           0x3E8
#define PL_CLIMB_UP_SHERRY_SPD          0x224
#define PL_CLIMB_UP_LEDGES_Y            0x708
#define PL_CLIMB_UP_SPLASH_END_F        0x0F
#define PL_CLIMB_PULL_FINAL             0x3E8
#define PL_CLIMB_PULL_FALL              0x30

#define PL_CLIMB_DN_STEP_FRAME          0x0E
#define PL_CLIMB_DN_SHERRY_STEP_F       0x1A
#define PL_CLIMB_DN_FALL_SPD            0x3E8
#define PL_CLIMB_DN_FALL_Y_OFS          0x226
#define PL_CLIMB_DN_SHERRY_SPD          0x258
#define PL_CLIMB_DN_SHERRY_Y_ADJ        0x190
#define PL_CLIMB_DN_GRAV_STEP           30
#define PL_CLIMB_DN_SPLASH_INIT         (-0x7B)
#define PL_CLIMB_DN_LAND_TOL_Y          0x12C
#define PL_CLIMB_DN_LAND_MASK           0x0C
#define PL_CLIMB_DN_RUMBLE_MAG          0x96

#define PL_PUSH_RUMBLE_MAG              150
#define PL_PUSH_RUMBLE_RAMP_DUR         20
#define PL_AUTOWALK_FRAMES              45

/* Knockback, knockdown, damage, blood pool, and muzzle flash tuning */
#define PL_FLINCH_KB_VEL_STEP           400
#define PL_FLINCH_KB_VEL_BASE           200
#define PL_KDBACK_LAUNCH_VEL_X          (-800)
#define PL_KDBACK_SLIDE_ACCEL           150
#define PL_KDBACK_RECOVER_ACCEL         15
#define PL_KDBACK_WALL_RUMBLE_MAG       250
#define PL_KDFRONT_LAUNCH_VEL_X         400
#define PL_KDFRONT_DECEL_AIR            20
#define PL_KDFRONT_DECEL_GND            50
#define PL_KD_DOWN_TICKS_BASE           30
#define PL_KD_DOWN_TICKS_LOW_HP         60
#define PL_KD_DOWN_TICKS_ADD_MED        50
#define PL_KD_DOWN_TICKS_ADD_ZERO       100
#define PL_KD_HP_THRESH_HIGH            150
#define PL_KD_HP_THRESH_MID             70
#define PL_KD_HP_THRESH_LOW             30
#define PL_DEATH_RUMBLE_MAG             0xC8
#define PL_DEATH_RUMBLE_RAMP_DUR        0x5A
#define PL_BLOOD_EXPAND_TICKS_U         0x3CU
#define PL_DMG_SMALL_SCALE_THRESH       41
#define PL_DMG_DANGER_SAVE_MIN_HP       (-14)
#define PL_MUZZLE_CAM_DOT_THRESH        0x00FF069C
#define PL_MUZZLE_JITTER_HALF_1         0x80
#define PL_MUZZLE_JITTER_HALF_2         0x100

typedef enum PlTurnStep {
    PL_TURN_INIT = 0,
    PL_TURN_STEP = 1
} PlTurnStep;

typedef enum PlPickupStep {
    PL_PICKUP_INIT        = 0,
    PL_PICKUP_REACH       = 1,
    PL_PICKUP_OPEN_PROMPT = 2,
    PL_PICKUP_STAND_INIT  = 4,
    PL_PICKUP_STAND_UP    = 5,
    PL_PICKUP_DONE        = 6
} PlPickupStep;

typedef enum PlStairsStep {
    PL_STAIRS_INIT        = 0,
    PL_STAIRS_ALIGN_YAW   = 1,
    PL_STAIRS_ENTRY_INIT  = 2,
    PL_STAIRS_ENTRY_STEP  = 3,
    PL_STAIRS_MID_STEPS   = 4,
    PL_STAIRS_EXIT_STEP   = 5,
    PL_STAIRS_SETTLE_INIT = 6,
    PL_STAIRS_SETTLE_STEP = 7
} PlStairsStep;

typedef enum PlClimbUpStep {
    PL_CLIMB_UP_INIT        = 0,
    PL_CLIMB_UP_ALIGN_YAW   = 1,
    PL_CLIMB_UP_MANTLE_INIT = 2,
    PL_CLIMB_UP_MANTLE_RUN  = 3,
    PL_CLIMB_UP_DONE        = 4
} PlClimbUpStep;

typedef enum PlClimbDownStep {
    PL_CLIMB_DN_INIT         = 0,
    PL_CLIMB_DN_STEP_OFF     = 1,
    PL_CLIMB_DN_FALL_INIT    = 2,
    PL_CLIMB_DN_FALLING      = 3,
    PL_CLIMB_DN_LAND_INIT    = 4,
    PL_CLIMB_DN_LAND_RECOVER = 5,
    PL_CLIMB_DN_DONE         = 6
} PlClimbDownStep;

typedef enum PlPushStep {
    PL_PUSH_INIT         = 0,
    PL_PUSH_ALIGN_YAW    = 1,
    PL_PUSH_BRACE_INIT   = 2,
    PL_PUSH_BRACE_ANIM   = 3,
    PL_PUSH_SHOVE_INIT   = 4,
    PL_PUSH_SHOVE_LOOP   = 5,
    PL_PUSH_RELEASE_ANIM = 6,
    PL_PUSH_DONE         = 7
} PlPushStep;

typedef enum PlAutoWalkStep {
    PL_AUTOWALK_INIT      = 0,
    PL_AUTOWALK_ALIGN_YAW = 1,
    PL_AUTOWALK_WALK      = 2
} PlAutoWalkStep;

typedef enum PlFlinchStep {
    PL_FLINCH_INIT = 0,
    PL_FLINCH_PLAY = 1,
    PL_FLINCH_DONE = 2
} PlFlinchStep;

typedef enum PlKnockdownBackStep {
    PL_KDBACK_LAUNCH_INIT   = 0,
    PL_KDBACK_SLIDE_BACK    = 1,
    PL_KDBACK_RECOVER_INIT  = 2,
    PL_KDBACK_RECOVER_SLIDE = 3,
    PL_KDBACK_DONE          = 4,
    PL_KDBACK_WALL_HIT_INIT = 5,
    PL_KDBACK_WALL_HIT_PLAY = 6,
    PL_KDBACK_DOWN_INIT     = 7,
    PL_KDBACK_DOWN_STRUGGLE = 8,
    PL_KDBACK_RISE_INIT     = 9,
    PL_KDBACK_RISE_ROLL     = 10,
    PL_KDBACK_RISE_STAND    = 11
} PlKnockdownBackStep;

typedef enum PlKnockdownFrontStep {
    PL_KDFRONT_FALL_INIT     = 0,
    PL_KDFRONT_FALL_SLIDE    = 1,
    PL_KDFRONT_DOWN_INIT     = 2,
    PL_KDFRONT_DOWN_STRUGGLE = 3,
    PL_KDFRONT_RISE_INIT     = 4,
    PL_KDFRONT_RISE_ROLL     = 5,
    PL_KDFRONT_RISE_STAND    = 6
} PlKnockdownFrontStep;

typedef enum PlDeathCollapseStep {
    PL_DEATH_COLLAPSE_INIT = 0,
    PL_DEATH_COLLAPSE_FALL = 1,
    PL_DEATH_COLLAPSE_DONE = 2
} PlDeathCollapseStep;

typedef enum PlBloodPoolStep {
    PL_BLOOD_INIT   = 0,
    PL_BLOOD_EXPAND = 1
} PlBloodPoolStep;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    u8 pad19A60[0x1A];
    u16 footstep_snd_flg;
} PlGameStateTurn;
typedef struct {
    u8 pad0[0x1060];
    u8 left_foot_mtx[0x18];
    s32 left_foot_y;
    u8 pad107C[0x44C];
    u8 right_foot_mtx[0x18];
    s32 right_foot_y;
} PlTurnPartsWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x5F];
    s16 rot_y;
    u8 pad68[0x140];
    s16 climb_rot_y;
    u8 pad1AA[0x36];
    s32 spd_x;
    s16 spd_z;
    s32 anim_ctrl;
    u8 pad1EC;
    s8 turn_dir;
    u8 pad1EE[0x26];
    F5_PTR_CELL(u32) keyframe_flg_ptr;
    u8 pad218[4];
    s32 prim_anim_tbl;
    s32 prim_anim_data;
    u8 pad224[0x10];
    F5_PTR_CELL(PlTurnPartsWork) parts;
} PlTurnWork;
typedef struct {
    u8 pad0[0x1E9];
    u8 move_cnt;
} PlTurnFrameView;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    s32 game_status_flg1;
} PlGameStatePickup;
typedef struct {
    u8 be_flg;
    u8 pad1[0x43];
    s32 pad_trigger;
} PlGameLoopCtrl;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } routine_u;
    u8 pad8[0x1D8];
    s32 spd_x;
    s32 spd_z;
    s32 anim_ctrl;
} PlPickupWork;
typedef struct {
    s16 x, y, z, pad;
} SVec4;
typedef struct {
    u8 pad0[0x14];
    F5_PTR_CELL(void) col_or_at_y;
} PlStairsColData;
typedef struct {
    u8 pad0[0x4C];
    s32 x, y, z;
} PlStairsPartWork;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct {
            u8 b4, b5, routine_2, b7;
        } s;
    } routine_u;
    u8 pad8[0xC];
    u8 mat14[0x18E];
    u8 step_flg;
    u8 pad1A3[0x45];
    union {
        s32 w;
        u8 b[4];
    } anim_ctrl;
    u8 pad1EC[8];
    s16 step_yaw;
    union {
        s16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } step_cnt_u;
    u8 pad1F8[0xE];
    s8 step_phase;
    u8 pad207;
    F5_PTR_CELL(PlStairsColData) col_obj_ptr;
    u8 pad20C[8];
    F5_PTR_CELL(s32) keyframe_flg_ptr;
    u8 pad218[4];
    s32 prim_anim_tbl;
    s32 prim_anim_data;
    u8 pad224[8];
    s32 wpn_anim_tbl;
    s32 wpn_anim_data;
    F5_PTR_CELL(PlStairsPartWork) parts;
    u8 pad238[0x37];
    u8 dmg_type_flg;
    u8 pad270[0x3E];
    u16 stair_end_y;
} PlStairsWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    u8 pad19A60[0x1A];
    u16 footstep_snd_flg;
} PlGameStateStairs;
typedef struct {
    s32 x, y, z;
} Vec3i;
typedef struct {
    s32 be_flg;
    u8 pad_04;
    s8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 actor_id;
    u8 actor_type;
    u8 pad_0A[0x22];
    s32 pos_y;
    u8 pad_30[0x36];
    u16 rot_y;
    u8 pad_68[0x13A];
    u8 step_flg;
    u8 pad_1A3[5];
    s16 climb_rot_y;
    u8 pad_1AA[0x36];
    s16 spd_x;
    u8 pad_1E2[6];
    union {
        struct {
            s8 move_no;
            u8 move_cnt;
            s8 blend_flg;
            u8 anim_sub_flg;
        } b;
        u32 w;
    } anim;
    u8 pad_1EC[0x28];
    F5_PTR_CELL(s32) keyframe_flg_ptr;
    u8 pad_218[4];
    s32 prim_anim_tbl;
    s32 prim_anim_data;
    u8 pad_224[8];
    s32 wpn_anim_tbl;
    s32 wpn_anim_data;
    u8 pad_234[0x2A];
    s16 climb_base_y;
    u8 pad_260[0xF];
    u8 dmg_type_flg;
    u8 pad_270[0x10];
    s32 climb_target_ptr;
} PlClimbUpWork;
typedef struct {
    u8 pad_0[0x19A5C];
    s32 game_status_flg;
    u8 pad_19A60[0x1A];
    u16 footstep_snd_flg;
} PlGameStateClimbUp;
typedef struct {
    u32 be_flg;
    u8 pad04[1];
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 actor_id;
    u8 actor_type;
    u8 pad0A[0x1E];
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } pos_x;
    s32 pos_y;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } pos_z;
    u8 pad34[0xF0];
    s32 omodel_col_ptr;
    u8 pad128[0xE];
    u16 omodel_half_w;
    u8 pad138[2];
    u16 omodel_half_d;
    u8 pad13C[0x66];
    u8 step_flg;
    u8 pad1A3[5];
    s16 climb_rot_y;
    u8 pad1AA[0xA];
    u16 col_ofs_x;
    u16 col_ofs_z;
    u8 pad1B8[0x28];
    s16 spd_x;
    u8 pad1E2[2];
    s16 spd_z;
    u8 pad1E6[2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_ctrl;
    u8 pad1EC[8];
    s16 step_yaw;
    u8 pad1F6[0x11];
    s8 climb_cnt;
    u8 pad208[0x24];
    s32 wpn_anim_tbl;
    s32 wpn_anim_data;
    u8 pad234[0x2A];
    s16 climb_base_y;
    u8 pad260[0xF];
    u8 dmg_type_flg;
    u8 pad270[0x10];
    F5_PTR_CELL(void) climb_target_ptr;
    u8 pad284[0xE4];
} PlClimbDownWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    u8 pad19A60[0x1A];
    u16 footstep_snd_flg;
    u8 pad19A7C[0x74CC];
    F5_PTR_CELL(PlClimbDownWork) cur_climb_omodel;
} PlGameStateClimbDown;
typedef struct {
    u8 pad0[0x18210];
    s8 push_input_x;
    s8 push_input_y;
    u8 pad18212[0x184A];
    u32 game_status_flg;
    u8 pad19A60[0x7A2E];
    u8 push_active_flg;
} PlGameStatePush;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x21];
    s32 pos_x[3];
    u8 pad34[0x1B4];
    u8 anim_ctrl;
    u8 move_cnt;
    u8 blend_flg;
} PlPushInputWork;
typedef struct {
    u8 pad0[4];
    u32 routine_word;
    u8 actor_id;
    u8 pad09[0x1F];
    s32 pos_x[3];
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x178];
    s16 spd_x;
    u8 pad1E2[2];
    s16 spd_z;
    u32 anim_ctrl;
    u8 pad1EC[1];
    s8 turn_dir;
    u8 pad1EE[0x26];
    F5_PTR_CELL(u32) keyframe_flg_ptr;
    u8 pad218[4];
    s32 prim_anim_tbl;
    s32 prim_anim_data;
} PlPushAnimWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad07[0x1E2];
    u8 move_cnt;
} PlPushFrameView;
typedef struct {
    u8 pad0[0x19A7A];
    u16 footstep_snd_flg;
} PlGameStatePushSfx;
typedef struct {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x66 - 8];
    u16 rot_y;
    u8 pad68[0x1E8 - 0x68];
    u32 anim_ctrl;
    u8 pad1EC[0x1F4 - 0x1EC];
    s16 step_yaw;
    u8 pad1F6[0x214 - 0x1F6];
    F5_PTR_CELL(u32) keyframe_flg_ptr;
    u8 pad218[4];
    s32 prim_anim_tbl;
    s32 prim_anim_data;
    u8 pad224[0x26F - 0x224];
    u8 dmg_type_flg;
} PlAutoWalkWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    u8 pad19A60[0x19A7A - 0x19A60];
    u16 footstep_snd_flg;
} PlGameStateAutoWalk;
typedef struct {
    u8 pad[0x19A5C];
    s32 game_status_flg;
} PlGameStateDmg;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    u8 pad1[0x19E];
    s32 ext_anim_tbl;
    u8 pad2[0x70];
    s32 ext_anim_data;
} PlDmgDispatchWork;
typedef struct {
    s32 be_flg;
    union {
        s32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x[3];
    u8 pad34[0x1AC];
    s32 spd_x;
    s16 spd_z;
    u8 pad1E6[2];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 anim_frame;
            u8 blend_flg;
            u8 mplay_flg;
        } b;
    } anim_ctrl;
    u8 pad1EC[4];
    u16 hp;
    u8 pad1F2[0x6A];
    u8 dmg_flg;
    u8 pad25D[0x12];
    u8 dmg_type_flg;
} PlFlinchWork;
typedef struct {
    u8 pad0[4];
    u16 radius_x;
    u16 radius_z;
} PlBloodShadowSlot;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    u8 pad06[0x1EE];
    u16 timer;
    u8 pad1F6[0x12];
    F5_PTR_CELL(PlBloodShadowSlot) shadow_slot;
} PlBloodPoolActor;
typedef struct {
    s32 color_val;
} PlGameStateBloodColor;
typedef struct {
    s32 be_flg;
    union {
        s32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x178];
    s32 ext_anim_tbl;
    u8 pad1A8[4];
    s32 sca_flg;
    u8 pad1B0[0x30];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    s16 spd_rot_y;
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 anim_frame;
            u8 blend_flg;
            u8 mplay_flg;
        } b;
    } anim_ctrl;
    u8 pad1EC[6];
    s16 max_hp;
    s16 step_yaw;
    u8 pad1F6[0x22];
    s32 ext_anim_data;
    u8 pad21C[8];
    s32 sec_anim_tbl;
    s32 sec_anim_data;
    u8 pad22C[0x30];
    u8 dmg_flg;
    u8 pad25D[0x12];
    u8 dmg_type_flg;
} PlKnockdownBackWork;
typedef struct {
    u32 be_flg;
    u32 routine_word;
    u8 pad08[0x20];
    s32 pos_x[3];
    u8 pad34[0x170];
    s32 ext_anim_tbl;
    u8 pad1A8[0x38];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u32 anim_ctrl;
    u8 pad1EC[6];
    s16 max_hp;
    s16 step_yaw;
    u8 pad1F6[0x22];
    s32 ext_anim_data;
    u8 pad21C[8];
    s32 sec_anim_tbl;
    s32 sec_anim_data;
    u8 pad22C[0x30];
    u8 dmg_flg;
    u8 pad25D[0x12];
    u8 dmg_type_flg;
} PlKnockdownFrontWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad07[0x1E2];
    u8 move_cnt;
    u8 blend_flg;
} PlKnockdownFrameView;
typedef struct {
    u8 pad0[0x19C6A];
    u8 wpn_equip_id;
} PlGameStateKnockdown;
typedef struct {
    u8 pad[0x19A5C];
    s32 game_status_flg;
} PlGameStateDeath;
typedef struct PlGrabbedActor PlGrabbedActor;
typedef void (*PlGrabbedHandlerFn)(PlGrabbedActor *, s32, s32);
typedef struct {
    u8 pad0[8];
    u8 actor_id;
} PlGrabberActor;
struct PlGrabbedActor {
    u32 be_flg;
    u8 pad0[0x224 - 4];
    s32 sec_anim_tbl;
    s32 sec_anim_data;
    u8 pad1[0x250 - 0x22C];
    F5_PTR_CELL(PlGrabberActor) grabber_ptr;
};
typedef struct {
    u8 pad0[0x18298];
    F5_FPTR_CELL(PlGrabbedHandlerFn) grab_handler_tbl[64];
    u8 pad1[0x19A5C - 0x18298 - 0x100];
    u32 game_status_flg;
} PlGameStateGrabbed;
typedef struct PlSpecDeathActor {
    s32 be_flg;
    u8 pad0[0x220];
    s32 sec_anim_tbl;
    s32 sec_anim_data;
    u8 pad1[0x24];
    F5_PTR_CELL(u8) grabber_ptr;
} PlSpecDeathActor;
typedef void (*PlSpecDeathHandlerFn)(PlSpecDeathActor *, s32, s32);
typedef struct {
    u8 pad0[0x18398];
    F5_FPTR_CELL(PlSpecDeathHandlerFn) spec_death_handler_tbl[64];
    u8 pad1[0x19A5C - 0x18398 - 0x100];
    s32 game_status_flg;
} PlGameStateSpecDeath;
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flg_0;
} PlGameStateDmgCheck;
typedef struct {
    u8 pad0[0x1F0];
    u16 hp;
    s16 max_hp;
    u8 pad1[0x26F - 0x1F4];
    u8 dmg_type_flg;
} PlDamageHpWork;
typedef struct {
    u8 pad0[0x1F0];
    u16 hp;
    u16 max_hp;
    u8 pad1[0xA];
    s16 heal_cap_hp;
} PlHealHpWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} PlMuzzleSvec;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[4];
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } routine_word;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } actor_id;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } cam_eye_z;
    s32 cam_at_x;
    s32 col_or_at_y;
    s32 cam_at_z;
    u8 pad1C[4];
} CamEntry;
typedef struct {
    u8 pad0[0x24];
    F5_PTR_CELL(CamEntry) cam_table;
} StageInfo;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(StageInfo) stage_info;
    u8 pad18280[0x17F6];
    u8 cur_cam_idx;
    u8 pad19A77[0x7B85];
    s16 screen_flash_timer;
} PlGameStateMuzzle;
typedef struct {
    u8 pad0[0x1AA];
    u16 status_flg;
} PlMuzzleFlashActor;
typedef struct {
    u8 pad0[0x38];
    MATRIX world_mtx;
} WeaponMat;
typedef struct {
    u8 pad0[2];
    s16 ofs_y;
    s16 routine_word;
    u8 pad6[2];
} WpnOff;

extern s16 k_pl_turn_anim_ids[];
extern u8 g_stat_work_screen_mode;
extern PlGameLoopCtrl g_gameloop_ctrl;
extern Vec3i g_pl_stairs_target_pos;
extern PlClimbDownWork g_omodel_array[];
extern s8 k_analog_stick_deadzone_pos_y;
extern s32 g_analog_stick_mag;
extern s16 k_pl_walk_anim_ids[];
typedef void (*k_pl_damage_state_table_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_pl_damage_state_table_PcFn) k_pl_damage_state_table[];
typedef void (*k_pl_death_state_table_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_pl_death_state_table_PcFn) k_pl_death_state_table[];
extern MATRIX k_gte_identity_mtx;
extern u8 k_pl_muzzle_flash_wpn_types[];
extern WpnOff k_pl_muzzle_flash_offsets[];

extern void actor_apply_local_vel_yz(PlStairsWork *, s32, s32);
extern void actor_turn_toward_yaw(PlStairsWork *, s32, s32);
extern s32 actor_calc_turn_step_yaw(PlStairsWork *, s32, s32);
extern void gte_apply_matrix_sv_asm(void *, SVec4 *, SVec4 *);
extern s32 col_point_vs_omodel(void *, PlClimbDownWork *, u16, s32);
extern void omodel_update_bounds(PlClimbDownWork *);
extern s32 sca_query_floor_ceil_y(void *, u16, s32, s32);
extern f32 fmath_rsqrtf(f32);
extern void pad_rumble_reset_all(void);
extern void re2_memset(void *, s32, s32);
extern s32 actor_check_struggle_input(void);
extern void shadow_set_slot_color(void *, s32);
extern s32 gte_vec_normalize(VECTOR *, VECTOR *);
extern void gte_apply_matrix_asm(MATRIX *, PlMuzzleSvec *, VECTOR *);

extern u8 g_game_state[];
extern u8 g_player_actor[];

extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern u8 actor_rand_u8(void);
extern void analog_cam_update_yaw(void);
extern void col_pull_inside_omodel(void *, void *, s32, s32);
extern s32 esp_spawn_basic(u32, s32, void *, void *);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_play_footstep_sfx(s32, s32, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern void wpn_spawn_water_splash_ring(void *);

void pl_anim_turn(PlTurnWork *player) {
    SVECTOR sv;
    PlTurnPartsWork *p;
    u32 bits;

    switch (player->routine_2) {
    case PL_TURN_INIT:
        {
            s32 v = k_pl_turn_anim_ids[player->turn_dir];
            player->routine_2 = PL_TURN_STEP;
            player->spd_x = 0;
            player->spd_z = 0;
            player->anim_ctrl = (v << 24) + PL_ANIM_BLEND_7;
            ((PlGameStateTurn *)g_game_state)->game_status_flg &= ~PL_GSTAT_ACTION_BUSY;
            ((PlGameStateTurn *)g_game_state)->game_status_flg &= ~PL_GSTAT_LOCK_INPUT;
        }
    case PL_TURN_STEP:
        skelanim_step_euler_keyframe(player, F5_PTR(void, player->prim_anim_tbl), F5_PTR(void, player->prim_anim_data), PL_SKEL_PLAY_NORMAL);
        bits = *F5_PTR_GET(player->keyframe_flg_ptr, u32);
        if (bits & PL_KEYFRAME_FOOTSTEP_FLG) {
            sndmgr_play_footstep_sfx(0, (((bits & PL_KEYFRAME_FOOT_SIDE_FLG) >> 13) * 3) + 4, player);
            ((PlGameStateTurn *)g_game_state)->footstep_snd_flg |= 2;
        }
        if (player->climb_rot_y != 0 && (((PlTurnFrameView *)player)->move_cnt & 1)) {
            p = F5_PTR_GET(player->parts, PlTurnPartsWork);
            sv.vx = 0;
            sv.vy = PL_WATER_FOOT_OFS_Y;
            sv.vz = 0;
            if (player->climb_rot_y < p->left_foot_y + PL_WATER_FOOT_OFS_Y) {
                esp_spawn_basic((actor_rand_u8() * 4 + PL_ESP_WATER_SPLASH_PARAM) | PL_ESP_WATER_SPLASH_BASE, player->rot_y, p->left_foot_mtx, &sv);
            }
            p = F5_PTR_GET(player->parts, PlTurnPartsWork);
            if (player->climb_rot_y < p->right_foot_y + PL_WATER_FOOT_OFS_Y) {
                esp_spawn_basic((actor_rand_u8() * 4 + PL_ESP_WATER_SPLASH_PARAM) | PL_ESP_WATER_SPLASH_BASE, player->rot_y, p->right_foot_mtx, &sv);
            }
        }
        break;
    }
}

void pl_input_item_pickup_noop(void) {
}

void pl_anim_item_pickup(PlPickupWork *player, s32 anim_tbl, s32 anim_data) {
    switch (player->routine_u.b[2]) {
    case PL_PICKUP_INIT:
        player->anim_ctrl = PL_ANIM_PICKUP;
        player->routine_u.b[2] = PL_PICKUP_REACH;
        player->spd_x = 0;
        ((PlGameStatePickup *)g_game_state)->game_status_flg |= PL_GSTAT_PICKUP_LOCK;
    case PL_PICKUP_REACH:
        player->routine_u.b[2] += skelanim_step_euler_keyframe(player, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), PL_SKEL_PLAY_NORMAL);
        break;
    case PL_PICKUP_OPEN_PROMPT:
        g_stat_work_screen_mode = 2;
        ((PlGameStatePickup *)g_game_state)->game_status_flg |= PL_GSTAT_OPEN_PICKUP_UI;
        g_gameloop_ctrl.be_flg = 1;
        g_gameloop_ctrl.pad_trigger = ((PlGameStatePickup *)g_game_state)->game_status_flg1;
        player->routine_u.b[2] = 3;
        break;
    case PL_PICKUP_STAND_INIT:
        player->anim_ctrl = PL_ANIM_PICKUP;
        player->routine_u.b[2] = PL_PICKUP_STAND_UP;
    case PL_PICKUP_STAND_UP:
        player->routine_u.b[2] += skelanim_step_euler_keyframe(player, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), PL_SKEL_PLAY_REV_NORMAL);
        break;
    case PL_PICKUP_DONE:
        analog_cam_update_yaw();
        player->routine_u.w = RE2_RTN_MOVE_0;
        ((PlGameStatePickup *)g_game_state)->game_status_flg &= ~PL_GSTAT_ACTION_BUSY;
        ((PlGameStatePickup *)g_game_state)->game_status_flg &= ~PL_GSTAT_LOCK_INPUT;
        break;
    }
}

void pl_input_stairs_noop(void) {
}

void pl_anim_stairs(PlStairsWork *player) {
    u8 tbl[2] = { 0, 3 };
    SVec4 step_ofs;
    PlStairsPartWork *p;
    s32 flags;
    step_ofs.pad = 0;
    step_ofs.z = 0;
    step_ofs.y = 0;
    step_ofs.x = 0;

    switch (player->routine_u.s.routine_2) {
        case PL_STAIRS_INIT:
            player->anim_ctrl.w = PL_ANIM_BLEND_7;
            player->routine_u.s.routine_2 = PL_STAIRS_ALIGN_YAW;
            ((PlGameStateStairs *)g_game_state)->game_status_flg |= PL_GSTAT_LOCK_INPUT;
            player->dmg_type_flg |= S8_SIGN_BIT;
            player->be_flg |= 4;
        case PL_STAIRS_ALIGN_YAW:
            actor_turn_toward_yaw(player, player->step_yaw, PL_STAIRS_TURN_SPEED);
            if (actor_calc_turn_step_yaw(player, player->step_yaw, PL_STAIRS_TURN_TOL) == 0) {
                player->routine_u.s.routine_2 = PL_STAIRS_ENTRY_INIT;
                actor_turn_toward_yaw(player, player->step_yaw, PL_STAIRS_TURN_SPEED);
            }
            skelanim_step_euler_keyframe(player, F5_PTR(void, player->prim_anim_tbl), F5_PTR(void, player->prim_anim_data), PL_SKEL_PLAY_NORMAL);
            break;
        case PL_STAIRS_ENTRY_INIT:
            player->anim_ctrl.w = (tbl[player->step_phase] << 24) + PL_ANIM_BLEND_3;
            player->routine_u.s.routine_2 = PL_STAIRS_ENTRY_STEP;
            player->step_flg += player->step_cnt_u.b.lo;
            if (player->step_phase != 0) {
                player->step_flg = player->step_flg - (player->step_cnt_u.b.lo << 1);
            }
            F5_PTR_SET(F5_PTR_GET(player->col_obj_ptr, PlStairsColData)->col_or_at_y, void, &g_pl_stairs_target_pos);
            player->step_yaw = 0;
        case PL_STAIRS_ENTRY_STEP:
            actor_extract_anim_root_delta(player, F5_PTR(void, player->wpn_anim_tbl), F5_PTR(void, player->wpn_anim_data), 0);
            if (skelanim_step_euler_keyframe(player, F5_PTR(void, player->wpn_anim_tbl), F5_PTR(void, player->wpn_anim_data), PL_SKEL_PLAY_FAST) != 0) {
                player->routine_u.s.routine_2 = PL_STAIRS_MID_STEPS;
                player->anim_ctrl.w = (tbl[player->step_phase] + 1) << 24;
                if (--player->step_cnt_u.h == 0) {
                    player->routine_u.s.routine_2 = PL_STAIRS_EXIT_STEP;
                    player->anim_ctrl.w = (tbl[player->step_phase] + 2) << 24;
                }
            }
            actor_apply_local_vel_yz(player, 0, 0);
            if (player->step_phase == 0) {
                player->step_yaw -= PL_STAIRS_OFS_STEP;
                player->stair_end_y += PL_STAIRS_OFS_STEP;
                if (player->step_yaw < -PL_STAIRS_OFS_MAX) {
                    player->step_yaw = -PL_STAIRS_OFS_MAX;
                    player->stair_end_y = PL_STAIRS_OFS_MAX;
                }
            } else {
                player->step_yaw += PL_STAIRS_OFS_STEP;
                player->stair_end_y += PL_STAIRS_OFS_STEP;
                if (player->step_yaw > PL_STAIRS_OFS_MAX) {
                    player->step_yaw = PL_STAIRS_OFS_MAX;
                    player->stair_end_y = PL_STAIRS_OFS_MAX;
                }
            }
            step_ofs.x = player->step_yaw;
            goto do_xform;
        case PL_STAIRS_MID_STEPS:
            actor_extract_anim_root_delta(player, F5_PTR(void, player->wpn_anim_tbl), F5_PTR(void, player->wpn_anim_data), 0);
            if (skelanim_step_euler_keyframe(player, F5_PTR(void, player->wpn_anim_tbl), F5_PTR(void, player->wpn_anim_data), PL_SKEL_PLAY_NORMAL) != 0) {
                if (--player->step_cnt_u.h == 0) {
                    player->routine_u.s.routine_2 = PL_STAIRS_EXIT_STEP;
                    player->anim_ctrl.w = (tbl[player->step_phase] + 2) << 24;
                }
            }
            goto case45_tail;
        case PL_STAIRS_EXIT_STEP:
            actor_extract_anim_root_delta(player, F5_PTR(void, player->wpn_anim_tbl), F5_PTR(void, player->wpn_anim_data), 0);
            if (skelanim_step_euler_keyframe(player, F5_PTR(void, player->wpn_anim_tbl), F5_PTR(void, player->wpn_anim_data), PL_SKEL_PLAY_NORMAL) != 0) {
                player->routine_u.s.routine_2 = PL_STAIRS_SETTLE_INIT;
            }
case45_tail:
            actor_apply_local_vel_yz(player, 0, 0);
            step_ofs.x = PL_STAIRS_OFS_MAX;
            if (player->step_phase == 0) {
                step_ofs.x = -PL_STAIRS_OFS_MAX;
            }
do_xform:
            gte_apply_matrix_sv_asm(player->mat14, &step_ofs, &step_ofs);
            p = F5_PTR_GET(player->parts, PlStairsPartWork);
            g_pl_stairs_target_pos.x = step_ofs.x + p->x;
            g_pl_stairs_target_pos.y = step_ofs.y + p->y;
            g_pl_stairs_target_pos.z = step_ofs.z + p->z;
            break;
        case PL_STAIRS_SETTLE_INIT:
            player->anim_ctrl.w = PL_ANIM_BLEND_7;
            player->routine_u.s.routine_2 = PL_STAIRS_SETTLE_STEP;
            player->step_yaw = PL_STAIRS_OFS_MAX;
            if (player->step_phase == 0) {
                player->step_yaw = -PL_STAIRS_OFS_MAX;
            }
        case PL_STAIRS_SETTLE_STEP:
            if (player->step_phase != 0) {
                player->step_yaw -= PL_STAIRS_SETTLE_DELTA;
                player->stair_end_y -= PL_STAIRS_SETTLE_DELTA;
                if (player->step_yaw < 0) {
                    player->step_yaw = 0;
                    player->stair_end_y = 0;
                }
            } else {
                player->step_yaw += PL_STAIRS_SETTLE_DELTA;
                player->stair_end_y -= PL_STAIRS_SETTLE_DELTA;
                if (player->step_yaw > 0) {
                    player->step_yaw = 0;
                    player->stair_end_y = 0;
                }
            }
            step_ofs.x = player->step_yaw;
            gte_apply_matrix_sv_asm(player->mat14, &step_ofs, &step_ofs);
            p = F5_PTR_GET(player->parts, PlStairsPartWork);
            g_pl_stairs_target_pos.x = step_ofs.x + p->x;
            g_pl_stairs_target_pos.y = step_ofs.y + p->y;
            g_pl_stairs_target_pos.z = step_ofs.z + p->z;
            actor_extract_anim_root_delta(player, F5_PTR(void, player->prim_anim_tbl), F5_PTR(void, player->prim_anim_data), 0);
            skelanim_step_euler_keyframe(player, F5_PTR(void, player->prim_anim_tbl), F5_PTR(void, player->prim_anim_data), PL_SKEL_PLAY_NORMAL);
            actor_apply_local_vel_xz(player, 0);
            if (player->anim_ctrl.b[1] >= PL_STAIRS_SETTLE_DONE_FRAME_U) {
                player->be_flg &= ~8;
                analog_cam_update_yaw();
                player->routine_u.w = RE2_RTN_MOVE_0;
                ((PlGameStateStairs *)g_game_state)->game_status_flg &= ~PL_GSTAT_LOCK_INPUT;
                player->dmg_type_flg &= ~S8_SIGN_BIT;
                player->be_flg &= ~4;
                F5_PTR_SET(F5_PTR_GET(player->col_obj_ptr, PlStairsColData)->col_or_at_y, void, &F5_PTR_GET(player->parts, PlStairsPartWork)->x);
            }
            break;
    }

    flags = *F5_PTR_GET(player->keyframe_flg_ptr, s32);
    if (flags & PL_KEYFRAME_FOOTSTEP_FLG) {
        sndmgr_play_footstep_sfx(0, (((u32)(flags & PL_KEYFRAME_FOOT_SIDE_FLG) >> 13) * 3) + 4, player);
        ((PlGameStateStairs *)g_game_state)->footstep_snd_flg |= 4;
    }
}

void pl_input_climb_up_noop(void) {
}

void pl_anim_climb_up(PlClimbUpWork *player) {
    switch (player->routine_3) {
    case PL_CLIMB_UP_INIT:
        player->routine_3 = PL_CLIMB_UP_ALIGN_YAW;
        player->anim.b.move_no = 6;
        if (player->routine_2 & 2) {
            player->anim.b.move_no = 7;
        }
        player->anim.b.blend_flg = 7;
        player->anim.b.move_cnt = 0;
        player->anim.w = PL_ANIM_BLEND_7;
        player->spd_x = PL_CLIMB_UP_INIT_SPD;
        ((PlGameStateClimbUp *)g_game_state)->game_status_flg |= PL_GSTAT_LOCK_INPUT;
        player->be_flg |= 4;
    case PL_CLIMB_UP_ALIGN_YAW:
        skelanim_step_euler_keyframe(player, F5_PTR(void, player->prim_anim_tbl), F5_PTR(void, player->prim_anim_data), PL_SKEL_PLAY_NORMAL);
        if (player->rot_y & ANGLE_45) {
            player->rot_y += (player->rot_y >> 2) & BYTE_MASK;
        } else {
            player->rot_y -= (player->rot_y >> 2) & BYTE_MASK;
        }
        if (!(player->rot_y & PL_YAW_SNAP_MASK)) {
            player->rot_y &= PL_YAW_CARDINAL_MASK;
            player->routine_3 = PL_CLIMB_UP_MANTLE_INIT;
            if (player->routine_2 & 2) {
                player->routine_1 = 9;
                player->routine_3 = 0;
            }
        }
        return;
    case PL_CLIMB_UP_MANTLE_INIT:
        player->routine_3 = PL_CLIMB_UP_MANTLE_RUN;
        player->anim.b.move_no = 6;
        player->anim.b.blend_flg = 3;
    case PL_CLIMB_UP_MANTLE_RUN:
        if (player->climb_target_ptr != 0) {
            col_pull_inside_omodel(g_player_actor, F5_PTR(void, player->climb_target_ptr), player->actor_type << 8, 4);
        }
        if (player->anim.b.move_cnt == PL_CLIMB_UP_GRAB_FRAME) {
            player->dmg_type_flg |= S8_SIGN_BIT;
            player->step_flg++;
            player->be_flg |= 8;
        }
        if (player->actor_id != PL_ACTOR_ID_SHERRY) {
            if (player->anim.b.move_cnt == PL_CLIMB_UP_VAULT_FRAME) {
                player->spd_x = PL_CLIMB_UP_VAULT_SPD;
                actor_apply_local_vel_xz(player, 0);
                player->pos_y -= PL_CLIMB_UP_LEDGES_Y;
                player->climb_base_y -= PL_CLIMB_UP_LEDGES_Y;
            }
            if (player->anim.b.move_cnt == PL_CLIMB_UP_END_FRAME) {
                player->dmg_type_flg &= BIT_MASK_7;
                player->be_flg &= ~4;
                player->be_flg &= ~8;
            }
        } else {
            if (player->anim.b.move_cnt == PL_CLIMB_UP_SHERRY_SKIP_F) {
                if (actor_rand_u8() & 3) {
                    player->anim.w = PL_ANIM_CLIMB_UP_ALT_SKIP;
                }
            }
            if (player->anim.b.move_cnt == PL_CLIMB_UP_SHERRY_VAULT_F) {
                player->spd_x = PL_CLIMB_UP_SHERRY_SPD;
                actor_apply_local_vel_xz(player, 0);
                player->pos_y -= PL_CLIMB_UP_LEDGES_Y;
                player->climb_base_y -= PL_CLIMB_UP_LEDGES_Y;
            }
            if (player->anim.b.move_cnt == PL_CLIMB_UP_SHERRY_END_F) {
                player->dmg_type_flg &= BIT_MASK_7;
                player->be_flg &= ~4;
                player->be_flg &= ~8;
            }
        }
        player->routine_3 += skelanim_step_euler_keyframe(player, F5_PTR(void, player->wpn_anim_tbl), F5_PTR(void, player->wpn_anim_data), PL_SKEL_PLAY_FAST);
        if (player->climb_rot_y < player->climb_base_y) {
            if (player->anim.b.move_cnt < PL_CLIMB_UP_SPLASH_END_F && (player->anim.b.move_cnt & 1)) {
                wpn_spawn_water_splash_ring(player);
            }
        }
        break;
    case PL_CLIMB_UP_DONE:
        if (player->climb_target_ptr != 0) {
            col_pull_inside_omodel(g_player_actor, F5_PTR(void, player->climb_target_ptr), player->actor_type << 8, PL_CLIMB_PULL_FINAL);
        }
        player->routine_1 = 0;
        player->routine_2 = 0;
        player->routine_3 = 0;
        ((PlGameStateClimbUp *)g_game_state)->game_status_flg &= ~PL_GSTAT_LOCK_INPUT;
        return;
    }
    if (*F5_PTR_GET(player->keyframe_flg_ptr, s32) & PL_KEYFRAME_FOOTSTEP_FLG) {
        sndmgr_play_footstep_sfx(1, (((u32)(*F5_PTR_GET(player->keyframe_flg_ptr, s32) & PL_KEYFRAME_FOOT_SIDE_FLG) >> 13) * 3) + 4, player);
        ((PlGameStateClimbUp *)g_game_state)->footstep_snd_flg |= 4;
    }
}

void pl_input_climb_down_noop(void) {
}

void pl_anim_climb_down(PlClimbDownWork *player) {
    PlClimbDownWork *p;

    switch (player->routine_3) {
    case PL_CLIMB_DN_INIT:
        player->routine_3 = PL_CLIMB_DN_STEP_OFF;
        player->anim_ctrl.w = PL_ANIM_CLIMB_DN_STEP;
        player->be_flg |= 4;
    case PL_CLIMB_DN_STEP_OFF:
        player->routine_3 += skelanim_step_euler_keyframe(player, F5_PTR(void, player->wpn_anim_tbl), F5_PTR(void, player->wpn_anim_data), PL_SKEL_PLAY_NORMAL);
        if (player->actor_id != PL_ACTOR_ID_SHERRY) {
            if (player->anim_ctrl.b.b1 == PL_CLIMB_DN_STEP_FRAME) {
                player->routine_3 = PL_CLIMB_DN_FALL_INIT;
            }
        } else {
            if (player->anim_ctrl.b.b1 == PL_CLIMB_DN_SHERRY_STEP_F) {
                player->routine_3 = PL_CLIMB_DN_FALL_INIT;
            }
        }
        break;
    case PL_CLIMB_DN_FALL_INIT:
        player->routine_3 = PL_CLIMB_DN_FALLING;
        player->anim_ctrl.w = PL_ANIM_CLIMB_DN_FALL;
        player->spd_x = PL_CLIMB_DN_FALL_SPD;
        player->step_yaw = 0;
        player->dmg_type_flg |= S8_SIGN_BIT;
        player->step_yaw = 5;
        player->pos_y += PL_CLIMB_DN_FALL_Y_OFS;
        if (player->actor_id == PL_ACTOR_ID_SHERRY) {
            player->spd_x = PL_CLIMB_DN_SHERRY_SPD;
            player->step_yaw = 3;
            player->pos_y -= PL_CLIMB_DN_SHERRY_Y_ADJ;
        }
        player->spd_z = 0;
        actor_apply_local_vel_xz(player, 0);
        player->climb_cnt = 0;
        player->step_flg--;
        player->col_ofs_x = player->pos_x.w.l;
        player->col_ofs_z = player->pos_z.w.l;
    case PL_CLIMB_DN_FALLING:
        player->pos_y += player->step_yaw++ * PL_CLIMB_DN_GRAV_STEP;
        player->climb_base_y = sca_query_floor_ceil_y(&player->pos_x, player->omodel_half_w, PL_SCA_FLOOR_QUERY_MASK, 0);
        player->step_flg = player->pos_y / PL_FLOOR_HEIGHT_UNIT;
        for (p = g_omodel_array; p < F5_PTR_GET(((PlGameStateClimbDown *)g_game_state)->cur_climb_omodel, PlClimbDownWork); p++) {
            if (p->be_flg & 1) {
                if (!(p->be_flg & 2)) {
                    omodel_update_bounds(p);
                    if (col_point_vs_omodel(&player->pos_x, p, player->omodel_half_w, 0) != 0) {
                        if (player->climb_base_y == p->omodel_col_ptr - p->omodel_half_d) {
                            F5_PTR_SET(player->climb_target_ptr, void, p);
                            break;
                        }
                    }
                }
            }
        }
        if (F5_PTR_GET(player->climb_target_ptr, void) != NULL) {
            col_pull_inside_omodel(g_player_actor, F5_PTR_GET(player->climb_target_ptr, void), player->actor_type << 8, PL_CLIMB_PULL_FALL);
        }
        skelanim_step_euler_keyframe(player, F5_PTR(void, player->wpn_anim_tbl), F5_PTR(void, player->wpn_anim_data), PL_SKEL_PLAY_NORMAL);
        if (player->climb_rot_y < player->climb_base_y) {
            if (player->climb_cnt == 0) {
                player->climb_cnt = PL_CLIMB_DN_SPLASH_INIT;
            }
        }
        if (player->climb_cnt & BIT_MASK_7) {
            player->climb_cnt--;
            wpn_spawn_water_splash_ring(player);
        }
        if (player->climb_base_y - PL_CLIMB_DN_LAND_TOL_Y < player->pos_y) {
            player->routine_3 = PL_CLIMB_DN_LAND_INIT;
            pad_rumble_add_small(1, 0);
            pad_rumble_add_large(6, PL_CLIMB_DN_RUMBLE_MAG, 0);
        }
        break;
    case PL_CLIMB_DN_LAND_INIT:
        player->routine_3 = PL_CLIMB_DN_LAND_RECOVER;
        player->anim_ctrl.b.b0 = 9;
        if ((player->routine_2 & PL_CLIMB_DN_LAND_MASK) >= 5) {
            player->anim_ctrl.b.b0 = 7;
        }
        player->pos_y = player->climb_base_y;
        player->dmg_type_flg &= BIT_MASK_7;
        player->anim_ctrl.b.b1 = 4;
        player->anim_ctrl.b.b2 = 7;
        player->be_flg &= ~4;
        sndmgr_play_footstep_sfx(1, 4, player);
        ((PlGameStateClimbDown *)g_game_state)->footstep_snd_flg |= 4;
    case PL_CLIMB_DN_LAND_RECOVER:
        if (player->anim_ctrl.b.b1 == 6) {
            sndmgr_play_footstep_sfx(1, 7, player);
        }
        player->step_flg = player->pos_y / PL_FLOOR_HEIGHT_UNIT;
        if (F5_PTR_GET(player->climb_target_ptr, void) != NULL) {
            col_pull_inside_omodel(g_player_actor, F5_PTR_GET(player->climb_target_ptr, void), player->actor_type << 8, PL_CLIMB_PULL_FALL);
        }
        player->routine_3 += skelanim_step_euler_keyframe(player, F5_PTR(void, player->wpn_anim_tbl), F5_PTR(void, player->wpn_anim_data), PL_SKEL_PLAY_NORMAL);
        break;
    case PL_CLIMB_DN_DONE:
        ((PlGameStateClimbDown *)g_game_state)->game_status_flg &= ~PL_GSTAT_LOCK_INPUT;
        if (F5_PTR_GET(player->climb_target_ptr, void) != NULL) {
            col_pull_inside_omodel(g_player_actor, F5_PTR_GET(player->climb_target_ptr, void), player->actor_type << 8, PL_CLIMB_PULL_FINAL);
        }
        player->routine_1 = 0;
        player->routine_2 = 0;
        player->routine_3 = 0;
        break;
    }
}

void pl_input_push_object(PlPushInputWork *player, s32 pad_input) {
    s32 val;

    if (((PlGameStatePush *)g_game_state)->push_active_flg < 2) {
        val = ((PlGameStatePush *)g_game_state)->push_input_y;
    } else {
        s32 x = ((PlGameStatePush *)g_game_state)->push_input_x;
        s32 xx = x * x;
        f32 f;
        val = ((PlGameStatePush *)g_game_state)->push_input_y;
        f = (f32)(xx + val * val);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        val = g_analog_stick_mag;
    }
    if ((!(pad_input & PL_PAD_FORWARD_BIT) && k_analog_stick_deadzone_pos_y >= val) || !(((PlGameStatePush *)g_game_state)->game_status_flg & PL_GSTAT_PUSH_ACTIVE)) {
        if (player->routine_2 == PL_PUSH_SHOVE_LOOP) {
            player->routine_2 = PL_PUSH_RELEASE_ANIM;
            player->anim_ctrl = 7;
            player->move_cnt = 0;
            player->blend_flg = 7;
            sndmgr_queue_sfx_3d(PL_SFX_PUSH_STOP, player->pos_x);
            pad_rumble_reset_all();
        }
    }
}

void pl_anim_push_object(PlPushAnimWork *player, s32 anim_tbl, s32 anim_data) {
    u32 flags;

    switch (((PlPushFrameView *)player)->routine_2) {
    case PL_PUSH_INIT:
        ((PlPushFrameView *)player)->routine_2 = PL_PUSH_ALIGN_YAW;
        player->anim_ctrl = (k_pl_walk_anim_ids[player->turn_dir] << 24) + PL_ANIM_BLEND_7;
    case PL_PUSH_ALIGN_YAW:
        flags = *F5_PTR_GET(player->keyframe_flg_ptr, u32);
        if (flags & PL_KEYFRAME_FOOTSTEP_FLG) {
            sndmgr_play_footstep_sfx(1, (((u32)(flags & PL_KEYFRAME_FOOT_SIDE_FLG) >> 13) * 3) + 4, player);
            ((PlGameStatePushSfx *)g_game_state)->footstep_snd_flg |= 4;
        }
        skelanim_step_euler_keyframe(player, F5_PTR(void, player->prim_anim_tbl), F5_PTR(void, player->prim_anim_data), PL_SKEL_PLAY_NORMAL);
        if (player->rot_y & ANGLE_45) {
            player->rot_y += (player->rot_y >> 2) & BYTE_MASK;
        } else {
            player->rot_y -= (player->rot_y >> 2) & BYTE_MASK;
        }
        if (!(player->rot_y & PL_YAW_SNAP_MASK)) {
            player->rot_y &= PL_YAW_CARDINAL_MASK;
            ((PlPushFrameView *)player)->routine_2 = PL_PUSH_BRACE_INIT;
        }
        break;
    case PL_PUSH_BRACE_INIT:
        ((PlPushFrameView *)player)->routine_2 = PL_PUSH_BRACE_ANIM;
        player->anim_ctrl = PL_ANIM_PUSH_BRACE;
    case PL_PUSH_BRACE_ANIM:
        ((PlPushFrameView *)player)->routine_2 += skelanim_step_euler_keyframe(player, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), PL_SKEL_PLAY_NORMAL);
        break;
    case PL_PUSH_SHOVE_INIT:
        ((PlPushFrameView *)player)->routine_2 = PL_PUSH_SHOVE_LOOP;
        player->anim_ctrl = PL_ANIM_PUSH_SHOVE;
    case PL_PUSH_SHOVE_LOOP:
        if (((PlPushFrameView *)player)->move_cnt == 1) {
            sndmgr_queue_sfx_3d(PL_SFX_PUSH_SHOVE, player->pos_x);
            pad_rumble_add_small(2, 0);
            pad_rumble_add_large(3, PL_PUSH_RUMBLE_MAG, 0);
            pad_rumble_add_ramp(PL_PUSH_RUMBLE_RAMP_DUR, PL_PUSH_RUMBLE_MAG, 0, 3);
        }
        skelanim_step_euler_keyframe(player, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), PL_SKEL_PLAY_NORMAL);
        if (player->actor_id == PL_ACTOR_ID_SHERRY) {
            player->spd_x = 5;
        }
        if (*F5_PTR_GET(player->keyframe_flg_ptr, u32) & PL_KEYFRAME_FOOT_SIDE_FLG) {
            if (player->actor_id != PL_ACTOR_ID_SHERRY) {
                actor_pin_foot_ik_anchor(player, 1, 0);
            } else {
                actor_pin_foot_ik_anchor(player, 1, 1);
            }
        }
        player->spd_z = 0;
        actor_apply_local_vel_xz(player, 0);
        break;
    case PL_PUSH_RELEASE_ANIM:
        ((PlPushFrameView *)player)->routine_2 += skelanim_step_euler_keyframe(player, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), PL_SKEL_PLAY_REV_NORMAL);
        break;
    case PL_PUSH_DONE:
        analog_cam_update_yaw();
        player->routine_word = RE2_RTN_MOVE_0;
        break;
    }
}

void pl_input_auto_walk_noop(void) {
}

void pl_anim_auto_walk(PlAutoWalkWork *player) {
    u8 step_anim_ids[2] = { 0, 3 };
    u8 work_buf[8];
    u32 flg;

    re2_memset(work_buf, 0, 8);

    switch (player->routine.b.r2) {
    case PL_AUTOWALK_INIT:
        player->anim_ctrl = PL_ANIM_BLEND_7;
        player->routine.b.r2 = PL_AUTOWALK_ALIGN_YAW;
        ((PlGameStateAutoWalk *)g_game_state)->game_status_flg |= PL_GSTAT_LOCK_INPUT;
        player->dmg_type_flg |= S8_SIGN_BIT;
    case PL_AUTOWALK_ALIGN_YAW:
        if (player->rot_y & ANGLE_45) {
            player->rot_y += (player->rot_y >> 2) & BYTE_MASK;
        } else {
            player->rot_y -= (player->rot_y >> 2) & BYTE_MASK;
        }
        if (!(player->rot_y & PL_YAW_SNAP_MASK)) {
            player->rot_y &= PL_YAW_CARDINAL_MASK;
            player->routine.b.r2 = PL_AUTOWALK_WALK;
            player->step_yaw = PL_AUTOWALK_FRAMES;
        }
        skelanim_step_euler_keyframe(player, F5_PTR(void, player->prim_anim_tbl), F5_PTR(void, player->prim_anim_data), PL_SKEL_PLAY_NORMAL);
        break;
    case PL_AUTOWALK_WALK:
        actor_extract_anim_root_delta(player, F5_PTR(void, player->prim_anim_tbl), F5_PTR(void, player->prim_anim_data), 0);
        skelanim_step_euler_keyframe(player, F5_PTR(void, player->prim_anim_tbl), F5_PTR(void, player->prim_anim_data), PL_SKEL_PLAY_NORMAL);
        if (--player->step_yaw == -1) {
            analog_cam_update_yaw();
            player->routine.word = RE2_RTN_MOVE_0;
        }
        actor_apply_local_vel_xz(player, 0);
        break;
    }

    flg = *F5_PTR_GET(player->keyframe_flg_ptr, u32);
    if (flg & PL_KEYFRAME_FOOTSTEP_FLG) {
        sndmgr_play_footstep_sfx(0, (((flg & PL_KEYFRAME_FOOT_SIDE_FLG) >> 13) * 3) + 4, player);
        ((PlGameStateAutoWalk *)g_game_state)->footstep_snd_flg |= 2;
    }
}

void pl_state_damage_dispatch(PlDmgDispatchWork *player) {
    ((PlGameStateDmg *)g_game_state)->game_status_flg |= PL_GSTAT_LOCK_INPUT;
    F5_FPTR_GET(k_pl_damage_state_table[player->routine_1], k_pl_damage_state_table_PcFn)(player, player->ext_anim_tbl, player->ext_anim_data);
}

void pl_dmg_flinch_light(PlFlinchWork *player, s32 anim_tbl, s32 anim_data) {
    u8 step;

    step = player->routine.b.r2;
    switch (step) {
    case PL_FLINCH_INIT:
        player->anim_ctrl.word = PL_ANIM_FLINCH_LIGHT;
        player->routine.b.r2 = 1U;
        player->spd_x = 0;
        player->spd_z = 0;
        player->dmg_type_flg |= S8_SIGN_BIT;
        if (player->routine.b.r1 == 0) {
            sndmgr_queue_sfx_3d(PL_SFX_DMG_VOICE_0, player->pos_x);
        } else {
            sndmgr_queue_sfx_3d(PL_SFX_DMG_VOICE_1, player->pos_x);
        }
        player->dmg_flg |= PL_DMG_FLG_KNOCKED;
        player->be_flg &= ~4;
    case PL_FLINCH_PLAY:
        player->routine.b.r2 += skelanim_step_euler_keyframe(player, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), PL_SKEL_PLAY_FAST);
        return;
    case PL_FLINCH_DONE:
        analog_cam_update_yaw();
        player->routine.word = RE2_RTN_MOVE_0;
        player->dmg_type_flg = 0U;
        player->dmg_flg &= PL_DMG_FLG_KNOCKED_CLR;
        player->hp |= 2;
        return;
    }
}

void pl_dmg_flinch_knockback(PlFlinchWork *player, s32 anim_tbl, s32 anim_data) {
    u8 step = player->routine.b.r2;

    switch (step) {
    case PL_FLINCH_INIT:
        player->routine.b.r2 = PL_FLINCH_PLAY;
        player->spd_z = 0;
        player->anim_ctrl.word = (((player->routine.b.r1 & 1) + 3) << 24) + PL_ANIM_BLEND_3;
        player->spd_x = ((player->routine.b.r1 & 1) * PL_FLINCH_KB_VEL_STEP) - PL_FLINCH_KB_VEL_BASE;
        player->dmg_type_flg |= S8_SIGN_BIT;
        sndmgr_queue_sfx_3d((((player->routine.b.r1 & 1) + 1) << 16) | PL_SFX_DMG_VOICE_0, player->pos_x);
        player->dmg_flg |= PL_DMG_FLG_KNOCKED;
        player->be_flg &= ~4;
    case PL_FLINCH_PLAY:
        if (player->anim_ctrl.b.blend_flg != 0) {
            actor_apply_local_vel_xz(player, 0);
        }
        player->routine.b.r2 += skelanim_step_euler_keyframe(player, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), PL_SKEL_PLAY_FAST);
        return;
    case PL_FLINCH_DONE:
        analog_cam_update_yaw();
        player->routine.word = RE2_RTN_MOVE_0;
        player->dmg_type_flg = 0;
        player->dmg_flg &= PL_DMG_FLG_KNOCKED_CLR;
        player->hp |= 2;
        return;
    }
}

void pl_dmg_knockdown_back(PlKnockdownBackWork *player) {
    switch (player->routine.b.r2) {
    case PL_KDBACK_LAUNCH_INIT:
        player->anim_ctrl.word = PL_ANIM_KDBACK_LAUNCH;
        player->routine.b.r2 = PL_KDBACK_SLIDE_BACK;
        player->spd_x = PL_KDBACK_LAUNCH_VEL_X;
        player->spd_y = 0;
        player->spd_z = 0;
        player->dmg_type_flg |= S8_SIGN_BIT;
        player->dmg_flg |= PL_DMG_FLG_KNOCKED;
        sndmgr_queue_sfx_3d(PL_SFX_DMG_VOICE_1, &player->pos_x);
        player->be_flg &= ~4;
        /* fallthrough */
    case PL_KDBACK_SLIDE_BACK:
        if (player->anim_ctrl.b.blend_flg == 0) {
            player->routine.b.r2 = PL_KDBACK_RECOVER_INIT;
        }
        actor_apply_local_vel_xz(player, 0);
        skelanim_step_euler_keyframe(player, F5_PTR(void, player->sec_anim_tbl), F5_PTR(void, player->sec_anim_data), PL_SKEL_PLAY_FAST);
        player->spd_x += PL_KDBACK_SLIDE_ACCEL;
        if (player->sca_flg & 1) {
            player->routine.b.r2 = PL_KDBACK_WALL_HIT_INIT;
        }
        break;
    case PL_KDBACK_RECOVER_INIT:
        player->anim_ctrl.word = PL_ANIM_KDBACK_RECOVER;
        player->routine.b.r2 = PL_KDBACK_RECOVER_SLIDE;
        sndmgr_queue_sfx_3d(PL_SFX_GROUND_SLIDE, &player->pos_x);
        /* fallthrough */
    case PL_KDBACK_RECOVER_SLIDE:
        actor_apply_local_vel_xz(player, 0);
        player->routine.b.r2 += skelanim_step_euler_keyframe(player, F5_PTR(void, player->sec_anim_tbl), F5_PTR(void, player->sec_anim_data), PL_SKEL_PLAY_FAST);
        player->spd_x += PL_KDBACK_RECOVER_ACCEL;
        if (player->spd_x > 0) {
            player->spd_x = 0;
        }
        break;
    case PL_KDBACK_DONE:
        analog_cam_update_yaw();
        player->routine.word = RE2_RTN_MOVE_0;
        player->dmg_type_flg = 0;
        player->dmg_flg &= PL_DMG_FLG_KNOCKED_CLR;
        break;
    case PL_KDBACK_WALL_HIT_INIT:
        player->anim_ctrl.word = PL_ANIM_KDBACK_WALL_HIT;
        player->routine.b.r2 = PL_KDBACK_WALL_HIT_PLAY;
        sndmgr_queue_sfx_3d(PL_SFX_WALL_IMPACT, &player->pos_x);
        sndmgr_queue_sfx_3d(PL_SFX_DMG_VOICE_2, &player->pos_x);
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, PL_KDBACK_WALL_RUMBLE_MAG, 0);
        /* fallthrough */
    case PL_KDBACK_WALL_HIT_PLAY:
        player->routine.b.r2 += skelanim_step_euler_keyframe(player, F5_PTR(void, player->sec_anim_tbl), F5_PTR(void, player->sec_anim_data), PL_SKEL_PLAY_FAST);
        break;
    case PL_KDBACK_DOWN_INIT:
        player->anim_ctrl.word = PL_ANIM_KD_DOWN;
        player->routine.b.r2 = PL_KDBACK_DOWN_STRUGGLE;
        player->step_yaw = PL_KD_DOWN_TICKS_BASE;
        if (player->max_hp < PL_KD_HP_THRESH_HIGH) {
            player->step_yaw = PL_KD_DOWN_TICKS_LOW_HP;
        }
        if (player->max_hp < PL_KD_HP_THRESH_MID) {
            player->step_yaw += PL_KD_DOWN_TICKS_ADD_MED;
        }
        if (player->max_hp < PL_KD_HP_THRESH_LOW) {
            player->step_yaw += PL_KD_DOWN_TICKS_ADD_MED;
        }
        if (player->max_hp == 0) {
            player->step_yaw += PL_KD_DOWN_TICKS_ADD_ZERO;
        }
        /* fallthrough */
    case PL_KDBACK_DOWN_STRUGGLE:
        {
            s32 dmg;
            skelanim_step_euler_keyframe(player, F5_PTR(void, player->sec_anim_tbl), F5_PTR(void, player->sec_anim_data), PL_SKEL_PLAY_REV_FAST);
            dmg = actor_check_struggle_input() * 5 + 1;
            player->step_yaw -= dmg;
            if (player->step_yaw < 0) {
                player->routine.b.r2 = PL_KDBACK_RISE_INIT;
            }
        }
        break;
    case PL_KDBACK_RISE_INIT:
        player->anim_ctrl.word = PL_ANIM_KD_RISE_ROLL;
        player->routine.b.r2 = PL_KDBACK_RISE_ROLL;
        player->dmg_type_flg = 0;
        /* fallthrough */
    case PL_KDBACK_RISE_ROLL:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, player->sec_anim_tbl), F5_PTR(void, player->sec_anim_data), PL_SKEL_PLAY_FAST) != 0) {
            player->routine.b.r2 = PL_KDBACK_RISE_STAND;
            player->anim_ctrl.word = PL_ANIM_KD_RISE_STAND;
        }
        break;
    case PL_KDBACK_RISE_STAND:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, player->ext_anim_tbl), F5_PTR(void, player->ext_anim_data), PL_SKEL_PLAY_REV_FAST) != 0) {
            player->routine.b.r2 = PL_KDBACK_DONE;
        }
        break;
    }
}

void pl_dmg_knockdown_front(PlKnockdownFrontWork *player) {
    switch (((PlKnockdownFrameView *)player)->routine_2) {
    case PL_KDFRONT_FALL_INIT:
        player->anim_ctrl = PL_ANIM_KDFRONT_FALL;
        ((PlKnockdownFrameView *)player)->routine_2 = PL_KDFRONT_FALL_SLIDE;
        player->spd_x = PL_KDFRONT_LAUNCH_VEL_X;
        player->spd_y = 0;
        player->spd_z = 0;
        player->dmg_type_flg |= S8_SIGN_BIT;
        player->dmg_flg |= PL_DMG_FLG_KNOCKED;
        sndmgr_queue_sfx_3d(PL_SFX_DMG_VOICE_2, player->pos_x);
        player->be_flg &= ~4;
    case PL_KDFRONT_FALL_SLIDE:
        if (((PlKnockdownFrameView *)player)->move_cnt == 5 &&((PlGameStateKnockdown *)g_game_state)->wpn_equip_id == 3) {
            sndmgr_queue_sfx_3d(PL_SFX_DMG_VOICE_2, player->pos_x);
        }
        actor_apply_local_vel_xz(player, 0);
        ((PlKnockdownFrameView *)player)->routine_2 += skelanim_step_euler_keyframe(player, F5_PTR(void, player->sec_anim_tbl), F5_PTR(void, player->sec_anim_data), PL_SKEL_PLAY_FAST);
        if (((PlKnockdownFrameView *)player)->blend_flg != 0) {
            player->spd_x -= PL_KDFRONT_DECEL_AIR;
        } else {
            player->spd_x -= PL_KDFRONT_DECEL_GND;
        }
        if (player->spd_x < 0) {
            player->spd_x = 0;
        }
        break;
    case PL_KDFRONT_DOWN_INIT:
        player->anim_ctrl = PL_ANIM_KD_DOWN;
        ((PlKnockdownFrameView *)player)->routine_2 = PL_KDFRONT_DOWN_STRUGGLE;
        player->step_yaw = PL_KD_DOWN_TICKS_BASE;
        if (player->max_hp < PL_KD_HP_THRESH_HIGH) {
            player->step_yaw = PL_KD_DOWN_TICKS_LOW_HP;
        }
        if (player->max_hp < PL_KD_HP_THRESH_MID) {
            player->step_yaw += PL_KD_DOWN_TICKS_ADD_MED;
        }
        if (player->max_hp < PL_KD_HP_THRESH_LOW) {
            player->step_yaw += PL_KD_DOWN_TICKS_ADD_MED;
        }
        if (player->max_hp == 0) {
            player->step_yaw += PL_KD_DOWN_TICKS_ADD_ZERO;
        }
    case PL_KDFRONT_DOWN_STRUGGLE:
        skelanim_step_euler_keyframe(player, F5_PTR(void, player->sec_anim_tbl), F5_PTR(void, player->sec_anim_data), PL_SKEL_PLAY_REV_FAST);
        {
            s32 d = actor_check_struggle_input() * 3 + 1;
            player->step_yaw -= d;
        }
        if (player->step_yaw < 0) {
            ((PlKnockdownFrameView *)player)->routine_2 = PL_KDFRONT_RISE_INIT;
        }
        break;
    case PL_KDFRONT_RISE_INIT:
        player->anim_ctrl = PL_ANIM_KD_RISE_ROLL;
        ((PlKnockdownFrameView *)player)->routine_2 = PL_KDFRONT_RISE_ROLL;
        player->dmg_type_flg = 0;
    case PL_KDFRONT_RISE_ROLL:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, player->sec_anim_tbl), F5_PTR(void, player->sec_anim_data), PL_SKEL_PLAY_FAST) != 0) {
            ((PlKnockdownFrameView *)player)->routine_2 = PL_KDFRONT_RISE_STAND;
            player->anim_ctrl = PL_ANIM_KD_RISE_STAND;
        }
        break;
    case PL_KDFRONT_RISE_STAND:
        if (skelanim_step_euler_keyframe(player, F5_PTR(void, player->ext_anim_tbl), F5_PTR(void, player->ext_anim_data), PL_SKEL_PLAY_REV_FAST) != 0) {
            analog_cam_update_yaw();
            player->routine_word = RE2_RTN_MOVE_0;
            player->dmg_type_flg = 0;
            player->dmg_flg &= PL_DMG_FLG_KNOCKED_CLR;
        }
        break;
    }
}

void pl_state_death_dispatch(PlDmgDispatchWork *player) {
    ((PlGameStateDeath *)g_game_state)->game_status_flg |= PL_GSTAT_LOCK_INPUT;
    F5_FPTR_GET(k_pl_death_state_table[player->routine_1], k_pl_death_state_table_PcFn)(player, player->ext_anim_tbl, player->ext_anim_data);
}

void pl_death_collapse(PlFlinchWork *player, s32 anim_tbl, s32 anim_data) {
    u8 step;

    step = player->routine.b.r2;
    switch (step) {                              
    case PL_DEATH_COLLAPSE_INIT:
        player->anim_ctrl.word = PL_ANIM_DEATH_COLLAPSE;
        player->routine.b.r2 = 1U;
        player->spd_x = 0;
        player->spd_z = 0;
        player->dmg_type_flg |= S8_SIGN_BIT;
        sndmgr_queue_sfx_3d(PL_SFX_DEATH_VOICE, player->pos_x);
        player->dmg_flg = 1;
        pad_rumble_add_small(3, 0);
        pad_rumble_add_large(8, PL_DEATH_RUMBLE_MAG, 0);
        pad_rumble_add_ramp(PL_DEATH_RUMBLE_RAMP_DUR, PL_DEATH_RUMBLE_MAG, 0, 8);
        
    case PL_DEATH_COLLAPSE_FALL:
        player->routine.b.r2 += skelanim_step_euler_keyframe(player, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), PL_SKEL_PLAY_NORMAL);
        break;
    case PL_DEATH_COLLAPSE_DONE:
        player->routine.word = PL_RTN_DEAD_POOL;
        break;
    }
    if (player->anim_ctrl.b.blend_flg == 0) {
        actor_pin_foot_ik_anchor(player, 0, 1);
    }
}

void pl_state_grabbed_dispatch(PlGrabbedActor *player) {
    ((PlGameStateGrabbed *)g_game_state)->game_status_flg |= PL_GSTAT_LOCK_INPUT;
    player->be_flg &= ~4;
    F5_FPTR_GET(((PlGameStateGrabbed *)g_game_state)->grab_handler_tbl[F5_PTR_GET(player->grabber_ptr, PlGrabberActor)->actor_id - PL_ENEMY_ID_BASE], PlGrabbedHandlerFn)(player, player->sec_anim_tbl, player->sec_anim_data);
}

void pl_state_special_death_dispatch(PlSpecDeathActor *player) {
    ((PlGameStateSpecDeath *)g_game_state)->game_status_flg |= PL_GSTAT_LOCK_INPUT;
    player->be_flg &= ~4;
    F5_FPTR_GET(((PlGameStateSpecDeath *)g_game_state)->spec_death_handler_tbl[F5_PTR_GET(player->grabber_ptr, u8)[8] - PL_ENEMY_ID_BASE], PlSpecDeathHandlerFn)(player, player->sec_anim_tbl, player->sec_anim_data);
}

void pl_state_blood_pool(PlBloodPoolActor *player) {
    u16 rem_timer;
    u8 step;
    PlBloodShadowSlot *slot;

    step = player->routine_1;
    slot = F5_PTR_GET(player->shadow_slot, PlBloodShadowSlot);
    switch (step) {                              
    case PL_BLOOD_INIT:
        player->routine_1 = 1U;
        shadow_set_slot_color(slot, ((PlGameStateBloodColor *)g_game_state)->color_val);
        player->timer = PL_BLOOD_EXPAND_TICKS_U;
        
    case PL_BLOOD_EXPAND:
        slot->radius_x += 8;
        slot->radius_z += 8;
        rem_timer = player->timer - 1;
        player->timer = rem_timer;
        if ((s16) rem_timer == -1) {
            player->routine_1 = 2U;
        }
        return;
    }
}

s32 pl_apply_damage(s32 dmg, s32 non_lethal) {
    PlDamageHpWork *p = ((PlDamageHpWork *)g_player_actor);

    if (dmg < PL_DMG_SMALL_SCALE_THRESH) {
        dmg += dmg >> 1;
    }
    p->max_hp -= dmg;
    if (non_lethal == 1) {
        if (p->max_hp < 0) {
            p->max_hp = 0;
            p->hp |= PL_HP_FLG_DANGER_SAVED;
            return 1;
        }
        return 0;
    } else if (non_lethal == 0) {
        if (p->max_hp < 0) {
            if (p->max_hp >= PL_DMG_DANGER_SAVE_MIN_HP && !(p->hp & PL_HP_FLG_DANGER_SAVED)) {
                p->max_hp = 0;
                p->hp |= PL_HP_FLG_DANGER_SAVED;
                return 1;
            }
            p->dmg_type_flg |= S8_SIGN_BIT;
            ((PlGameStateDmgCheck *)g_game_state)->sys_flg_0 |= PL_SYS_FLG_PLAYER_DEAD;
            return 2;
        }
        return 0;
    }
}

void pl_heal_hp(s32 amount) {
    ((PlHealHpWork *)g_player_actor)->max_hp += amount;
    ((PlHealHpWork *)g_player_actor)->hp &= PL_HP_FLG_DANGER_SAVED_CLR;
    if ((s16)((PlHealHpWork *)g_player_actor)->max_hp > ((PlHealHpWork *)g_player_actor)->heal_cap_hp) {
        ((PlHealHpWork *)g_player_actor)->max_hp = ((PlHealHpWork *)g_player_actor)->heal_cap_hp;
    }
}

void pl_check_muzzle_screen_flash(PlMuzzleFlashActor *player, WeaponMat *wpn_mat) {
    PlMuzzleSvec base;
    MATRIX unused_m;
    PlMuzzleSvec sv;
    VECTOR v40;
    VECTOR v50;
    VECTOR v60;
    VECTOR unused_v;
    u8 type;
    s32 idx;
    CamEntry *cam;
    WpnOff *off;

    if (((PlGameStateMuzzle *)g_game_state)->cur_cam_idx >= 3) {
        return;
    }

    type = k_pl_muzzle_flash_wpn_types[player->status_flg & ANGLE_MASK];
    if (type == 0) {
        return;
    }

    cam = &F5_PTR_GET(F5_PTR_GET(((PlGameStateMuzzle *)g_game_state)->stage_info, StageInfo)->cam_table, CamEntry)[((PlGameStateMuzzle *)g_game_state)->screen_flash_timer];
    v50.vx = cam->routine_word.l - wpn_mat->world_mtx.t[0];
    v50.vy = cam->actor_id.l - wpn_mat->world_mtx.t[1];
    v50.vz = cam->cam_eye_z.l - wpn_mat->world_mtx.t[2];
    idx = type - 1;
    off = &k_pl_muzzle_flash_offsets[idx];
    gte_vec_normalize(&v50, &v50);

    sv.vx = off->ofs_y;
    sv.vy = off->routine_word;
    sv.vz = 0;
    gte_apply_matrix_asm(&wpn_mat->world_mtx, &sv, &v60);
    gte_vec_normalize(&v60, &v60);

    if (v50.vx * v60.vx + v50.vy * v60.vy + v50.vz * v60.vz > PL_MUZZLE_CAM_DOT_THRESH) {
        {
            s32 dx = cam->cam_at_x - cam->routine_word.l;
            s32 dz = cam->cam_at_z - cam->cam_eye_z.l;
            v40.vx = dx;
            v40.vy = cam->col_or_at_y - cam->actor_id.l;
            v40.vz = dz;
        }
        gte_vec_normalize(&v40, &v40);

        sv.vx = cam->routine_word.w.l + (v40.vx >> 3) - (actor_rand_u8() - PL_MUZZLE_JITTER_HALF_1);
        sv.vy = cam->actor_id.w.l + (v40.vy >> 3) - (actor_rand_u8() - PL_MUZZLE_JITTER_HALF_1);
        sv.vz = cam->cam_eye_z.w.l + (v40.vz >> 3) - (actor_rand_u8() - PL_MUZZLE_JITTER_HALF_1);
        esp_spawn_basic(PL_ESP_MUZZLE_FLASH, 0, &k_gte_identity_mtx, &sv);

        if (idx != 0) {
            base.vx = cam->routine_word.w.l + (v40.vx >> 3);
            base.vy = cam->actor_id.w.l + (v40.vy >> 3);
            base.vz = cam->cam_eye_z.w.l + (v40.vz >> 3);

            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vz = base.vz - r; }
            esp_spawn_basic(PL_ESP_MUZZLE_FLASH, 0, &k_gte_identity_mtx, &sv);

            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vz = base.vz - r; }
            esp_spawn_basic(PL_ESP_MUZZLE_FLASH, 0, &k_gte_identity_mtx, &sv);

            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vz = base.vz - r; }
            esp_spawn_basic(PL_ESP_MUZZLE_FLASH, 0, &k_gte_identity_mtx, &sv);

            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vz = base.vz - r; }
            esp_spawn_basic(PL_ESP_MUZZLE_FLASH, 0, &k_gte_identity_mtx, &sv);

            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - PL_MUZZLE_JITTER_HALF_2; sv.vz = base.vz - r; }
            esp_spawn_basic(PL_ESP_MUZZLE_FLASH, 0, &k_gte_identity_mtx, &sv);
        }
    }
}
