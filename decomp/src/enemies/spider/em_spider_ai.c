/* enemies/spider/em_spider_ai.c (7 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_enums.h"

typedef enum SpiderSurfaceMode {
    SPIDER_SURFACE_FLOOR       = 0,
    SPIDER_SURFACE_CEILING     = 1,
    SPIDER_SURFACE_WALL        = 2,
    SPIDER_SURFACE_WALL_AMBUSH = 3
} SpiderSurfaceMode;

typedef enum SpiderFloorWalkStep {
    SPIDER_WALK_INIT = 0,
    SPIDER_WALK_STEP = 1
} SpiderFloorWalkStep;

typedef enum SpiderTurnRandomStep {
    SPIDER_TURN_RAND_INIT = 0,
    SPIDER_TURN_RAND_STEP = 1
} SpiderTurnRandomStep;

typedef enum SpiderTurnTargetStep {
    SPIDER_TURN_TGT_INIT = 0,
    SPIDER_TURN_TGT_STEP = 1,
    SPIDER_TURN_TGT_DONE = 2
} SpiderTurnTargetStep;

typedef enum SpiderFloorMeleeStep {
    SPIDER_MELEE_INIT         = 0,
    SPIDER_MELEE_REAR_UP      = 1,
    SPIDER_MELEE_AIM_INIT     = 2,
    SPIDER_MELEE_AIM_TURN     = 3,
    SPIDER_MELEE_LUNGE_INIT   = 4,
    SPIDER_MELEE_LUNGE_STEP   = 5,
    SPIDER_MELEE_RECOVER_INIT = 6,
    SPIDER_MELEE_RECOVER_ANIM = 7,
    SPIDER_MELEE_DONE         = 8
} SpiderFloorMeleeStep;

typedef enum SpiderSpitStateStep {
    SPIDER_SPIT_STATE_INIT = 0,
    SPIDER_SPIT_STATE_ANIM = 1,
    SPIDER_SPIT_STATE_DONE = 2,
    SPIDER_SPIT_STATE_EXEC = 3
} SpiderSpitStateStep;

typedef enum SpiderSpitExecStep {
    SPIDER_SPIT_EXEC_INIT   = 0,
    SPIDER_SPIT_EXEC_FIRE   = 1,
    SPIDER_SPIT_EXEC_FOLLOW = 2,
    SPIDER_SPIT_EXEC_DONE   = 3
} SpiderSpitExecStep;

typedef enum SpiderEvadeStep {
    SPIDER_EVADE_INIT = 0,
    SPIDER_EVADE_STEP = 1,
    SPIDER_EVADE_DONE = 2
} SpiderEvadeStep;

typedef enum SpiderCeilSpitStep {
    SPIDER_CEIL_SPIT_INIT         = 0,
    SPIDER_CEIL_SPIT_WINDUP       = 1,
    SPIDER_CEIL_SPIT_AIM_INIT     = 2,
    SPIDER_CEIL_SPIT_AIM_TURN     = 3,
    SPIDER_CEIL_SPIT_FIRE_INIT    = 4,
    SPIDER_CEIL_SPIT_FIRE_LOOP    = 5,
    SPIDER_CEIL_SPIT_RECOVER_INIT = 6,
    SPIDER_CEIL_SPIT_RECOVER_ANIM = 7,
    SPIDER_CEIL_SPIT_DONE         = 8
} SpiderCeilSpitStep;

typedef enum SpiderCeilToWallStep {
    SPIDER_C2W_INIT       = 0,
    SPIDER_C2W_ALIGN_YAW  = 1,
    SPIDER_C2W_CLIMB_INIT = 2,
    SPIDER_C2W_CLIMB_ANIM = 3
} SpiderCeilToWallStep;

typedef enum SpiderWallTurnStep {
    SPIDER_WALL_TURN_INIT      = 0,
    SPIDER_WALL_TURN_STEP_INIT = 1,
    SPIDER_WALL_TURN_ROTATE    = 2,
    SPIDER_WALL_TURN_PAUSE     = 3
} SpiderWallTurnStep;

typedef enum SpiderWallDescentStep {
    SPIDER_WALL_DESC_INIT       = 0,
    SPIDER_WALL_DESC_ROT_INIT   = 1,
    SPIDER_WALL_DESC_ROTATE     = 2,
    SPIDER_WALL_DESC_PAUSE      = 3,
    SPIDER_WALL_DESC_WAIT_SLOT  = 4,
    SPIDER_WALL_DESC_CRAWL_INIT = 5,
    SPIDER_WALL_DESC_CRAWL      = 6
} SpiderWallDescentStep;

typedef enum SpiderWallToFloorStep {
    SPIDER_W2F_INIT       = 0,
    SPIDER_W2F_WAIT_CLEAR = 1,
    SPIDER_W2F_CLIMB_DOWN = 2
} SpiderWallToFloorStep;

typedef enum SpiderWallRushStep {
    SPIDER_WALL_RUSH_INIT    = 0,
    SPIDER_WALL_RUSH_WINDUP  = 1,
    SPIDER_WALL_RUSH_CHARGE  = 2,
    SPIDER_WALL_RUSH_RECOVER = 3
} SpiderWallRushStep;

typedef enum SpiderWallSpitStep {
    SPIDER_WALL_SPIT_INIT     = 0,
    SPIDER_WALL_SPIT_AIM_FIRE = 1,
    SPIDER_WALL_SPIT_RECOVER  = 2,
    SPIDER_WALL_SPIT_EXEC     = 3
} SpiderWallSpitStep;

typedef enum SpiderFlinchStep {
    SPIDER_FLINCH_INIT    = 0,
    SPIDER_FLINCH_ANIM    = 1,
    SPIDER_FLINCH_RECOVER = 2
} SpiderFlinchStep;

typedef enum SpiderBloodPoolState {
    SPIDER_BLOOD_CHECK_WATER = 0,
    SPIDER_BLOOD_HIDE_SHADOW = 1,
    SPIDER_BLOOD_POOL_INIT   = 2,
    SPIDER_BLOOD_POOL_EXPAND = 3,
    SPIDER_BLOOD_POOL_DONE   = 4
} SpiderBloodPoolState;

typedef enum SpiderWaterFloatStep {
    SPIDER_FLOAT_SPLASH_INIT = 1,
    SPIDER_FLOAT_SINK_RISE   = 2,
    SPIDER_FLOAT_BOB_LOOP    = 3
} SpiderWaterFloatStep;

typedef struct {
    u8 pad0[0x19A7A];
    u16 footstep_snd_flg;
} SpiderGameStateFootstep;
typedef struct {
    s32 be_flg;
    s16 routine_word;
    s16 routine_2;
    s16 walk_turn_spd;
    u16 walk_flags;
} SpiderFloorWalkParam;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } routine_word;
    u8 pad8[0x5E];
    u16 rot_y;
    u8 pad68[0x178];
    u16 spd_x;
    u8 pad1E2[2];
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1EC[8];
    s16 turn_timer;
    u16 action_timer;
    u8 pad1F8[0x94];
    u32 ai_flags_a;
    u32 ai_flags_b;
    u8 pad294[0x22];
    s16 walk_mode_idx;
    u8 pad2B8[6];
    u8 spider_ai_state;
    u8 pad2BF[0x14];
    u8 wall_edge_flg;
} SpiderFloorWalkWork;
typedef struct {
    s32 be_flg;
    s16 routine_word;
    s16 routine_2;
} SpiderTurnStepEntry;
typedef struct {
    SpiderTurnStepEntry e[2];
} SpiderTurnStepTbl;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine_word;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x180];
    s32 anim_ctrl;
    u8 pad1EC[0xA];
    s16 action_timer;
} SpiderTurnWork;
typedef struct SpiderChaseWork SpiderChaseWork;
struct SpiderChaseWork {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine_word;
    u8 pad08[5];
    u8 actor_slot_idx;
    u8 pad0E[0x1A];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x144];
    u32 sca_flg;
    u8 pad1B0[0x30];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    s16 spd_rot_y;
    s32 anim_ctrl;
    u8 pad1EC[8];
    s16 turn_timer;
    u8 pad1F6[0xBE];
    s16 leg_state_a;
    s16 walk_mode_idx;
    u8 pad2B8[0x1B];
    u8 wall_edge_flg;
};
typedef struct {
    u8 pad00[0x19D3C];
    SpiderChaseWork *cur_target_ptr;
} SpiderGameStateChase;
typedef struct {
    u8 pad0[7];
    u8 routine_3;
    u8 pad8[0x5E];
    u16 rot_y;
    u8 pad68[0x180];
    s32 anim_ctrl;
    u8 pad1EC[0x28];
    u32 *keyframe_flg_ptr;
    u8 pad218[0x74];
    u32 ai_flags_a;
    u32 ai_flags_b;
    u8 pad294[0x22];
    u16 walk_mode_idx;
    u8 pad2B8[6];
    u8 spider_ai_state;
    u8 pad2BF[0x14];
    u8 wall_edge_flg;
} SpiderAttackWork;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x19D3C];
    void *cur_target_ptr;
} SpiderGameStateCeilTarget;
typedef struct {
    u8 pad0[0x19A78];
    u16 snd_evt_flg;
} SpiderGameStateCeilSfx;
typedef struct {
    s32 w[8];
} SpiderColBox32;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } routine_word;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0xB8];
    SpiderColBox32 col_box;
    u8 pad140[0xA0];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1EC[8];
    s16 turn_timer;
    s16 action_timer;
    u8 pad1F8[0xBE];
    s16 walk_mode_idx;
    u8 pad2B8[6];
    s8 spider_ai_state;
    u8 pad2BF[3];
    u16 surface_timer;
    u8 pad2C4[4];
    s32 ceil_target_y;
    u8 pad2CC[6];
    s8 surface_active_flg;
} SpiderCeilCrawlWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 snd_evt_flg;
} SpiderGameStateCeilCrawl;
typedef struct {
    s32 d[8];
} SpiderColCopy32;
typedef struct {
    u8 pad00[5];
    s8 routine_1;
    s16 routine_2;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1C0];
    s16 turn_timer;
    u8 pad1F6[0x68];
    s16 surface_base_y;
    u8 pad260[0x6D];
    s8 wall_descend_flg;
    u8 pad2CE[5];
    u8 wall_edge_flg;
} SpiderWallDescendWork;
typedef struct {
    u8 pad00[0x19D3C];
    SpiderWallDescendWork *cur_target_ptr;
} SpiderGameStateWallDescend;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    union {
        u16 pair;
        struct {
            u8 sub;
            u8 step;
        } bytes;
    } sub_state;
    u8 pad8[0x1E0];
    s32 anim_ctrl;
    u8 pad1EC[8];
    s16 turn_timer;
    s16 action_timer;
    u8 pad1F8[0xE];
    s8 corpse_timer;
    u8 pad207[0xBB];
    u16 surface_timer;
    u8 pad2C4[8];
    u8 wall_dir_idx;
} SpiderWallClimbWork;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u16 h0, h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine_word;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x1B0];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    s16 spd_rot_y;
    s32 anim_ctrl;
    u8 pad1EC[0xA];
    s16 action_timer;
    u8 pad1F8[0xE];
    s8 corpse_timer;
    u8 pad207[0xBB];
    u16 surface_timer;
    u8 pad2C4[4];
    s32 ceil_target_y;
    u8 pad2CC;
    u8 wall_descend_flg;
    u8 pad2CE[4];
    s8 surface_active_flg;
} SpiderWallAmbushWork;
typedef struct {
    u8 pad00[0x19A78];
    u16 snd_evt_flg;
} SpiderGameStateWallAmbush;
typedef struct SpiderWallDropWork SpiderWallDropWork;
struct SpiderWallDropWork {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } routine_word;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    u16 rot_x;
    u16 rot_y;
    s16 rot_z;
    u8 pad6A[0xB6];
    union {
        SpiderColBox32 box;
        struct {
            s32 w[5];
            s16 z_ofs;
            s16 pad_16;
            s32 tail[2];
        } parts;
    } col_box;
    u8 pad140[0xA0];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1EC[0xCA];
    s16 walk_mode_idx;
    u8 pad2B8[6];
    u8 spider_ai_state;
    u8 pad2BF[2];
    s8 surface_type;
    s16 surface_timer;
    u8 pad2C4[8];
    u8 wall_dir_idx;
    u8 pad2CD[1];
    u8 wall_drop_flg;
    u8 pad2CF[3];
    s8 surface_active_flg;
    u8 pad2D3[9];
    SpiderWallDropWork *wall_drop_link;
};
typedef struct {
    u8 pad0[0x19A78];
    u16 snd_evt_flg;
} SpiderGameStateWallDrop;
typedef struct {
    s32 w[8];
} SpiderDropCol32;
typedef struct {
    s32 be_flg;
    u8 pad0[2];
    s8 routine_2;
    u8 pad1[0x25];
    s32 pos_y;
    u8 pad2[0x34];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad3[0xB6];
    SpiderDropCol32 col_box;
    u8 pad4[0xA0];
    u16 spd_x;
    u8 pad5[6];
    s32 anim_ctrl;
    u8 pad6[8];
    s16 turn_timer;
    s16 action_timer;
    u8 pad7[0x66];
    s16 surface_base_y;
    u8 pad8[0x61];
    s8 surface_type;
    u16 surface_timer;
    u8 pad9[8];
    u8 wall_dir_idx;
    u8 padA[9];
    s8 corpse_flg;
} SpiderWallFallWork;
typedef struct { s32 be_flg; u8 pad[0x174]; } SpiderPartSlot;
typedef struct {
    u8 pad[0x21962];
    u8 detach_fx_flg;
} SpiderGameStateAcidLimb;
typedef struct {
    s32 be_flg;
    u8 pad0[0x24];
    s16 pos_x;
    s16 pos_x_lo;
    s16 pos_y;
    s16 rot_x_2e;
    u16 pos_z;
    s16 pos_z_lo;
    u8 pad1[0x2C];
    s32 part_world_ofs;
    u8 pad2[0xAD];
    s8 detach_timer;
    u8 pad3[0xC];
    s16 detach_state;
    u8 pad4[0x58];
} SpiderAcidLimbPart;
typedef struct {
    u8 pad0[5];
    s8 routine_1;
    u8 pad1[0x60];
    u16 rot_y;
    u8 pad2[0x1CC];
    SpiderAcidLimbPart *parts_ptr;
    u8 pad3[0x7C];
    u8 leg_state_a[8];
    u8 severed_leg_mask;
    u8 severed_leg_cnt;
} SpiderAcidLimbWork;
typedef struct {
    u8 pad0[0x19A78];
    u16 snd_evt_flg;
} SpiderGameStateDieSfx;
typedef struct {
    s16 x;
    s16 pad0;
    s16 z;
    s16 pad1;
} SpiderSplashOffset;
typedef struct {
    s32 w[8];
} SpiderSpawnCol32;
typedef struct { u8 pad[0x21962]; u8 detach_fx_flg; } SpiderGameStateAbdomen;
typedef struct {
    u8 pad0[0x60];
    s32 part_world_ofs;
    u8 pad64[0xCC];
    s16 cur_rot_x;
    s16 cur_rot_y;
    s16 cur_rot_z;
    s16 ang_vel_x;
    s16 ang_vel_y;
    s16 pad13A;
    s16 gravity_y;
    u8 pad13E[0x3A];
} SpiderAbdomenPart;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u8 pad68[0x1CC];
    SpiderAbdomenPart *parts_ptr;
    u8 pad238[0x24];
    u8 abdomen_flg;
} SpiderAbdomenWork;
typedef struct {
    u32 flags;
    u8 pad04[0x174];
} SpiderFireCharPart;
typedef struct {
    u8 pad00[6];
    u8 routine_2;
    u8 pad07[0x1A1];
    s16 ground_y;
    u8 pad1AA[0x8A];
    SpiderFireCharPart *parts;
    u8 pad238[0x88];
    u8 char_timer;
} SpiderFireCharWork;
typedef struct {
    u8 pad00[0x1962];
    u8 detach_fx_flg;
} SpiderGameStateCorpseFx;
typedef struct SpiderCorpseWork {
    s32 be_flg;
    u8 pad_0[0x1];
    u8 routine_1;
    u8 routine_2;
    u8 pad_1[0x25];
    s32 pos_y;
    u8 pad_2[0x1B8];
    s32 anim_ctrl;
    u8 pad_3[0xA];
    s16 action_timer;
    u8 pad_4[0xE];
    u8 corpse_timer;
    u8 pad_5[0xBA];
    s8 surface_type;
    u8 pad_6[0x14];
    s8 corpse_flg;
} SpiderCorpseWork;
typedef struct {
    u8 pad[0x19AAC];
    s32 pl_pos_y;
} SpiderGameStateBloodPool;
typedef struct {
    u8 pad00[4];
    u16 routine_word;
    u16 routine_2;
} SpiderBloodPoolCol;
typedef struct {
    u32 be_flg;
    u8 pad04[0x24];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x1D3];
    s8 blood_pool_cnt;
    SpiderBloodPoolCol *col_obj_ptr;
    u8 pad20C[0xB5];
    u8 surface_type;
} SpiderBloodPoolWork;
typedef struct {
    u8 pad0[0x22];
    s8 bob_phase;
    u8 pad23[3];
    u8 float_step;
    s8 float_dir;
    u8 pad28[4];
    s16 pos_y;
} SpiderWaterFloatSub;
typedef struct {
    u8 pad0[0x2C];
    s32 pos_y;
    u8 pad30[0x178];
    s16 ground_y;
    u8 pad1AA[0x38];
    s16 spd_y;
    u8 pad1E4[0x12];
    u16 action_timer;
    u8 pad1F8[0x66];
    s16 surface_base_y;
    u8 pad260[0x54];
    SpiderWaterFloatSub sub;
} SpiderWaterFloatWork;
typedef struct {
    u8 pad00[8];
    MATRIX mat;
    u8 pad28[0x26];
    u16 world_tx_lo;
    u16 pad50;
    u16 world_ty_lo;
    u16 pad54;
    u16 world_tz_lo;
    u8 pad58[0x120];
} SpiderLegStridePart;
typedef struct {
    u8 pad00[0x14];
    MATRIX mat;
    u8 pad34[0x30];
    s16 rot_x;
    u8 pad66[0x17A];
    s16 spd_x;
    u8 pad1E2[0x52];
    SpiderLegStridePart *parts;
    u8 pad238[0x84];
    u8 severed_leg_mask;
} SpiderLegStrideWork;
typedef struct {
    u8 pad0[0x19D3C];
    s32 *cur_target_ptr;
} SpiderGameStateAngle;
typedef struct {
    u8 pad00[0x0C];
    u32 wall_height_limit;
} SpiderWallHitObj;
typedef struct {
    u8 pad00[0x0E];
    s16 wall_dir_yaw;
    SpiderWallHitObj *cur_wall_hit;
} SpiderWallNavSub;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pos_y;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0x24C];
    SpiderWallNavSub sub;
} SpiderWallNavWork;
typedef struct {
    u8 pad[0x19D3C];
    void *cur_target_ptr;
} SpiderGameStateWallTarget;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
} SpiderTargetPos;
typedef struct {
    u8 pad0[0x2D3];
    u8 wall_edge_flg;
} SpiderWallNearWork;
typedef struct {
    u8 pad0[0x64];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad6A[0x262];
    u8 wall_dir_idx;
    u8 pad2CD[6];
    u8 wall_edge_flg;
} SpiderWallAngleWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SpiderFxSvec;
typedef struct {
    u8 be_flg;
    u8 fx_part_idx;
    u16 fx_param_a;
    u16 routine_word;
} SpiderFxDesc;
typedef struct {
    u8 pad0[0x38];
    union {
        MATRIX mat;
        struct {
            u8 pad00[0x16];
            u16 tx_lo;
            u16 pad18;
            u16 ty_lo;
            u16 pad1C;
            u16 tz_lo;
        } pos;
    } xform;
    u8 pad58[0x120];
} SpiderFxPart;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x174];
    s16 ground_y;
    u8 pad1AA[0x8A];
    SpiderFxPart *parts_ptr;
    u8 pad238[0x86];
    u8 spider_ai_state;
} SpiderFxWork;
typedef struct {
    s16 x, y, z, pad;
} SpiderSpitSvec;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x16];
    u16 world_tx_lo;
    u16 pad50;
    u16 world_ty_lo;
    u16 pad54;
    u16 world_tz_lo;
} SpiderSpitPart;
typedef struct {
    u8 pad00[0x28];
    u8 pos_x[0x3C];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad6A[0x1CA];
    SpiderSpitPart *parts_ptr;
} SpiderSpitWork;
typedef struct {
    u8 pad[0x19D3C];
    s32 *cur_target_ptr;
} SpiderGameStateSpit;
typedef struct {
    u8 pad0[0x4E];
    s16 world_x;
    u8 pad50[6];
    s16 world_z;
} SpiderSplashPart;
typedef struct {
    u8 pad0[0x66];
    s16 yaw;
    u8 pad68[0x140];
    s16 ground_y;
    u8 pad1AA[0x8A];
    SpiderSplashPart *parts;
    u8 pad238[0x9A];
    u8 active_flag;
    u8 pad2D3[3];
    s8 splash_cooldown;
    u8 pad2D7[3];
    s8 splash_flag_a;
    s8 splash_flag_b;
} SpiderSplashActor;
typedef struct {
    u8 pad0[0xC];
    u32 height_limit;
} SpiderWallHit;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x16E];
    u8 floor_mask_idx;
    u8 pad1A3[0x121];
    SpiderWallHit *cur_wall_hit;
} SpiderWallActor;
typedef struct {
    u8 pad0[0x2C];
    s32 pos_y;
} SpiderPosActor;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_status_flg;
    u8 pad1[0x19AAC - 0x19A60];
    s32 pl_pos_y;
    u8 pad2[0x19D3C - 0x19AB0];
    SpiderPosActor *cur_target_ptr;
} SpiderGameStateMelee;
typedef struct {
    u8 pad[0x1962];
    u8 detach_fx_flg;
} SpiderGameStateSeverFx;
typedef struct {
    s32 be_flg;
    u8 pad0[0x5C];
    s32 part_world_ofs;
    u8 pad1[0xCC];
    s16 cur_rot_x;
    s16 cur_rot_y;
    s16 cur_rot_z;
    s16 ang_vel_x;
    s16 ang_vel_y;
    s16 ang_vel_z;
    s16 gravity_y;
    u8 pad2[0x3A];
} SpiderSeverLegPart;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u8 pad1[0x1CC];
    SpiderSeverLegPart *parts_ptr;
    u8 pad2[0x7C];
    u8 leg_state_a[0x30];
} SpiderSeverLegWork;
typedef struct {
    u8 pad0[0x60];
    SpiderSpawnCol32 part_world_ofs;
} SpiderBabyInitPreset;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0xB8];
    SpiderSpawnCol32 col_box;
    u8 pad140[0x68];
    s16 ground_y;
    s16 status_flg;
    u8 pad1AC[0xD8];
    s32 baby_spawn_param;
    u8 pad288[0x36];
    u8 spider_ai_state;
    u8 pad2BF[0xD];
    u8 wall_dir_idx;
    u8 pad2CD[0xB];
    u8 baby_cnt;
} SpiderSpawnBabyWork;
typedef struct {
    u8 pad[0x19D3C];
    u8 *cur_target_ptr;
} SpiderGameStateBabyTarget;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_status_flg;
    u8 pad1[0x19D3C - 0x19A60];
    s32 *cur_target_ptr;
} SpiderGameStateSelectTgt;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
    u8 pad08[0x286];
    u16 dist_player_lo;
    u8 pad290[2];
    u16 dist_partner_lo;
    u8 pad294[0x20];
    s16 attack_cooldown;
    u8 pad2B6[0x1D];
    u8 target_is_partner;
} SpiderIdleActor;
typedef struct {
    s32 be_flg;
    u8 pad04[0x5C];
    s32 tint_color;
    u8 pad64[0xCC];
    s16 dissolve_rot_x;
    s16 dissolve_rot_y;
    s8 dissolve_scale_x;
    s8 dissolve_scale_y;
    s16 dissolve_timer;
    u8 pad138[0x40];
} SpiderPart;
typedef struct SpiderActor SpiderActor;
typedef struct {
    s16 attack_cooldown;
    s16 walk_mode_idx;
    u8 pad04[2];
    s16 evade_flag;
    u8 severed_leg_mask;
    u8 pad09;
    u8 surface_mode;
    s8 knock_drop_flg;
    u8 dying_stage;
    s8 surface_type;
    s16 surface_timer;
    s32 cur_wall_hit;
    u8 pad14[4];
    u8 wall_dir_idx;
    u8 wall_next_state;
    u8 wall_drop_cooldown;
    u8 saved_rno_1;
    u8 saved_rno_2;
    u8 saved_rno_3;
    u8 surface_active_flg;
    u8 target_is_partner;
    u8 footstep_se_idx;
    u8 acid_dissolve_flg;
    s8 corpse_water_flg;
    u8 spark_fx_timer;
    u8 hit_weapon_id;
    u8 flame_tick_timer;
    u8 float_step;
    s8 float_dir;
    SpiderActor *peer_spider;
} SpiderAiSub;
struct SpiderActor {
    s32 be_flg;
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            s16 h2;
        } hl;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } routine;
    u8 pad08[5];
    u8 actor_slot_idx;
    u8 pad0E[0x1A];
    union {
        struct {
            s32 x;
            s32 y;
            s32 z;
        } w;
        struct {
            s16 x_hi;
            s16 x_lo;
            s16 y_hi;
            s16 y_lo;
            s16 z_hi;
            s16 z_lo;
        } h;
    } pos;
    u8 pad34[0x30];
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad6A[0xB6];
    SpiderColBox32 col_box;
    u8 pad140[0x62];
    u8 floor_mask_idx;
    u8 pad1A3[5];
    s16 water_y;
    u16 status_flg;
    s32 sca_flg;
    u8 pad1B0[0x30];
    SVECTOR spd;
    s32 anim_ctrl;
    u8 pad1EC;
    s8 leg_hp_a;
    s8 leg_hp_b;
    s8 leg_hp_c;
    u8 pad1F0[2];
    s16 hp;
    s16 turn_timer;
    s16 action_timer;
    u8 pad1F8[0xE];
    u8 spit_cooldown;
    u8 pad207[0xD];
    s32 *keyframe_flg_ptr;
    u8 pad218[0x1C];
    SpiderPart *parts_ptr;
    u8 pad238[0x26];
    s16 surface_base_y;
    u8 pad260[0xE];
    u8 damage_tier;
    u8 col_flags;
    u8 pad270[0x1C];
    union {
        u32 w;
        struct {
            u16 hi;
            u16 lo;
        } h;
    } dist_player;
    union {
        u32 w;
        struct {
            u16 hi;
            u16 lo;
        } h;
    } dist_partner;
    u8 pad294[0x20];
    SpiderAiSub sub;
};

typedef s32 (*SpiderFn0)(void);
typedef s32 (*SpiderStateFn)(void *, s32, s32);

extern u8 g_game_state[];
extern u8 g_game_state_save_hi[];
extern u8 g_player_actor[];
extern void *g_sca_hit_list[];
extern SpiderColBox32 k_spider_surface_hitbox_tbl[];
extern SpiderFloorWalkParam k_spider_floor_walk_params[];
extern SpiderTurnStepTbl k_spider_turn_step_tbl;
extern SpiderFn0 k_spider_ceiling_state_tbl;
extern u16 k_spider_ceil_avoid_speed;
extern SpiderFn0 k_spider_wall_state_tbl;
extern s16 k_spider_wall_descent_angles[];
extern SpiderFn0 k_spider_wall_ambush_tbl;
extern SpiderStateFn k_spider_damage_weapon_tbl[];
extern SpiderStateFn k_spider_damage_light_tbl;
extern u8 k_spider_flinch_recover_tbl[];
extern SpiderStateFn k_spider_damage_heavy_tbl;
extern SpiderStateFn k_spider_damage_ceil_knock_tbl;
extern SpiderStateFn k_spider_damage_wall_knock_tbl;
extern u8 k_spider_pierce_blood_parts[];
extern void (*k_spider_die_weapon_tbl[])(void *, s32, s32);
extern SpiderStateFn k_spider_die_std_surface_tbl;
extern SpiderStateFn k_spider_die_ceiling_tbl;
extern s32 k_gte_identity_mtx;
extern SpiderSplashOffset k_spider_water_splash_offsets[];
extern SpiderFn0 k_spider_die_wall_tbl;
extern SpiderStateFn k_spider_die_abdomen_tbl;
extern SpiderFn0 k_spider_die_wall_abdomen_tbl;
extern u8 k_spider_water_bob_offsets[];
extern SpiderFxDesc k_spider_fx_desc_tbl[];
extern u8 k_spider_footstep_se_tbl[];
extern u8 k_spider_spark_part_ids[];

extern void spider_idle_anim_step();
extern void actor_turn_toward_xz(SpiderChaseWork *, s32, s32, s32);
extern s32 actor_trigger_anim_sfx();
extern s32 sca_check_actor_collision();
extern s32 spider_ai_dispatch();
extern s32 actor_set_defeated_flag();
extern void shadow_set_slot_color(SpiderBloodPoolCol *, u32);
extern void gte_comp_matrix_asm(MATRIX *, MATRIX *, MATRIX *);
extern s32 sca_get_box_edge_dir(void *, SpiderWallHitObj *);
extern void sca_query_floor_ceil_y(void *, s32, s32, s32);
extern s32 actor_same_facing_hemi();
extern s32 pl_apply_damage();
extern s32 partner_ai_apply_damage();
extern s32 pad_rumble_add_small();
extern s32 pad_rumble_add_large();
extern SpiderSpawnBabyWork *em_mgr_spawn_enemy(s32);
extern u32 em_util_find_active_by_type(void *, s32, s32, s32);
extern void actor_apply_local_vel_xz();
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern s32 aot_get_water_height_at(s32, s32);
extern void esp_spawn_basic(s32, s32, void *, void *);
extern void gte_apply_matrix_sv_asm(MATRIX *, void *, void *);
extern void gte_rot_matrix_yxz(void *, MATRIX *);
extern s32 gte_sqrt_u32(s32);
extern s32 sca_get_box_side_coord();
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);
s32 spider_spit_poison_exec(SpiderAttackWork *work, s32 anim_data, s32 anim_work);
void spider_wall_idle(SpiderWallDescendWork *work, s32 anim_data, s32 anim_work);
s32 spider_calc_wall_spit_angle(void *actor);
void spider_damage_ceiling_heavy_spawn(void *actor, s32 anim_data, s32 anim_work);
void spider_spawn_water_splash_ring(SpiderSplashActor *actor);
s32 spider_die_burst_spawn_babies(void *actor, s32 anim_data, s32 anim_work);
s32 spider_die_abdomen_finish(void *actor, s32 anim_data, s32 anim_work);
void spider_burst_abdomen_part(SpiderAbdomenWork *work);
void spider_update_water_float(SpiderWaterFloatWork *work);
void spider_calc_leg_stride(SpiderLegStrideWork *work, s8 side_idx);
s32 spider_angle_diff_to_target(void *actor, s16 max_step);
s32 spider_find_adjacent_wall(SpiderWallNavWork *work);
void spider_rotate_on_wall(void *actor, s32 angle_step);
void spider_move_along_surface(void *actor, s32 rot_x_ofs, s32 rot_y_ofs, s32 rot_z_ofs);
s32 spider_check_wall_margin(void *actor, s16 dir_angle);
s32 spider_check_target_near_wall(SpiderWallNearWork *work, s32 wall_hit, s32 wall_dir);
s16 spider_wall_angle_diff_to_target(SpiderWallAngleWork *work, s16 max_step);
void spider_spawn_fx(SpiderFxWork *work, u8 part_idx, u8 fx_id);
void spider_spawn_poison_spit(SpiderSpitWork *work, s32 spit_type, s16 yaw);
s32 spider_check_melee_targets(SpiderPosActor *actor, s32 max_xz_dist, s32 max_y_diff);
s32 spider_sever_random_leg(SpiderSeverLegWork *work);
void spider_spawn_spiderlings(SpiderSpawnBabyWork *work, u16 status_flags, u8 count);
void spider_set_target_damage_state(s32 is_partner, s32 hit_dir);
void spider_set_target_death_state(s32 is_partner);
void spider_play_footstep_se(void *actor);
void spider_tint_body_parts(void *actor, s32 tint_rgb);
s32 spider_check_surface_landing(void *actor, s32 y_check_ofs, s32 floor_y_ofs, s32 water_y_ofs);

void spider_floor_idle(SpiderIdleActor *actor) {

    s16 s2;
    u16 s1;

    spider_idle_anim_step(actor);
    if (actor->target_is_partner != 0) {
        s1 = actor->dist_partner_lo;
    } else {
        s1 = actor->dist_player_lo;
    }
    s2 = spider_angle_diff_to_target(actor, 0x80);
    spider_angle_diff_to_target(actor, 0x100);
    if ((s16)spider_angle_diff_to_target(actor, 0x400) != 0 && s1 < 0x1F40U) {
        actor->routine_word = 0x01050000;
    }
    if (((SpiderGameStateFootstep *)g_game_state)->footstep_snd_flg & 1) {
        actor->routine_word = 0x01090000;
        if (actor_rand_u8() & 1) {
            actor->routine_word = 0x01050000;
        }
    }
    if (actor->attack_cooldown == 0) {
        if (s1 < 0x1D4CU && s2 == 0 && s1 > 0xBB8U) {
            actor->routine_word = 0x01070000;
        }
        if (s1 < 0x1770U && s2 == 0 && s1 > 0x3E8U) {
            if ((0x340 >> (actor_rand_u8() & 0xF)) & 1) {
                s32 *rno = &actor->routine_word;
                *rno = 0x01080000;
            } else {
                s32 *rno = &actor->routine_word;
                *rno = 0x01070000;
            }
        }
    }
}

void spider_floor_walk(SpiderFloorWalkWork *work, s32 anim_data, s32 anim_work) {

    switch (work->routine_word.b.b2) {
    case SPIDER_WALK_INIT:
        {
            s32 mot = k_spider_floor_walk_params[work->routine_word.b.b1 - 1].be_flg;
            work->routine_word.b.b2 = 1;
            work->spd_z = 0;
            work->anim_ctrl = (mot << 24) + 0x300;
        }
        work->turn_timer = actor_rand_u8() & 0x2E;
    case SPIDER_WALK_STEP:
        work->rot_y += spider_angle_diff_to_target(work, k_spider_floor_walk_params[work->routine_word.b.b1 - 1].routine_2);
        skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400);
        spider_play_footstep_se(work);
        spider_calc_leg_stride(work, 1);
        work->action_timer = work->spd_x;
        work->spd_x += k_spider_floor_walk_params[work->routine_word.b.b1 - 1].walk_flags;
        if (--work->turn_timer == -1 || (work->spider_ai_state == 0 && (work->wall_edge_flg ? (work->ai_flags_b & 0x3FFFFFFF) < 1500 : work->ai_flags_a < 1500))) {
            work->routine_word.w = 0x01000000;
        }
        break;
    }
    actor_apply_local_vel_xz(work, work->walk_mode_idx);
}

void spider_turn_random(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u16 timer;

    switch (actor->routine.b.b2) {
    case SPIDER_TURN_RAND_INIT:
        actor->anim_ctrl = 0x03000300;
        actor->routine.b.b2 = 1;
        actor->turn_timer = ((actor_rand_u8() & 0xFF) + 0xA) & 0x3F;
        actor->action_timer = 0x18;
        if (actor_rand_u8() & 1) {
            actor->action_timer = -0x18;
        }
        if (actor->sub.surface_mode != 0) {
            actor->action_timer = -(u16)actor->action_timer;
        }

    case SPIDER_TURN_RAND_STEP:
        actor->rot_y += actor->action_timer;
        skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
        spider_play_footstep_se(actor);
        timer = (u16)actor->turn_timer - 1;
        actor->turn_timer = timer;
        if ((s16)timer == -1) {
            actor->routine.w = 0x01000000;
        }
        return;
    }
}

void spider_turn_toward_target(SpiderTurnWork *work, s32 anim_data, s32 anim_work) {

    SpiderTurnStepTbl tbl = k_spider_turn_step_tbl;
    s16 d;

    switch (work->routine_word.b.b2) {
    case SPIDER_TURN_TGT_INIT:
        work->anim_ctrl = (tbl.e[work->routine_word.b.b1 - 5].be_flg << 24) + 0x300;
        work->routine_word.b.b2 = 1;
        work->action_timer = (actor_rand_u8() & 0x1F) + 0x3C;
    case SPIDER_TURN_TGT_STEP:
        d = spider_angle_diff_to_target(work, tbl.e[work->routine_word.b.b1 - 5].routine_2);
        work->rot_y += d;
        work->action_timer--;
        if (work->action_timer == -1 || d == 0) {
            work->routine_word.b.b2 = 2;
        }
        skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400);
        spider_play_footstep_se(work);
        break;
    case SPIDER_TURN_TGT_DONE:
        work->routine_word.w = 0x01000000;
        break;
    }
}

void spider_floor_melee_attack(SpiderChaseWork *work, s32 anim_data, s32 anim_work) {


    SpiderChaseWork *target;

    if (work->wall_edge_flg != 0) {
        target = ((SpiderGameStateChase *)g_game_state)->cur_target_ptr;
    } else {
        target = (SpiderChaseWork *)g_player_actor;
    }
    switch (work->routine_word.b.b2) {
    case SPIDER_MELEE_INIT:
        work->anim_ctrl = 0x04000300;
        work->routine_word.b.b2 = 1;
        work->spd_z = 0;
    case SPIDER_MELEE_REAR_UP:
        {
            s32 r = skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400);
            work->spd_x = 0x64;
            work->routine_word.b.b2 += r;
            actor_apply_local_vel_xz(work, 0);
        }
        break;
    case SPIDER_MELEE_AIM_INIT:
        work->anim_ctrl = 0x05000300;
        work->turn_timer = (actor_rand_u8() & 0x1F) + 0x14;
        work->routine_word.b.b2 = 3;
    case SPIDER_MELEE_AIM_TURN:
        {
            s16 d = actor_calc_turn_step_xz(work, target->pos_x, target->pos_z, 0x40);
            work->rot_y += d;
            skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400);
            if (d == 0) {
                work->routine_word.b.b2 = 4;
            }
            if (--work->turn_timer == -1) {
                work->routine_word.b.b2 = 6;
            }
        }
        break;
    case SPIDER_MELEE_LUNGE_INIT:
        work->anim_ctrl = 0x05000300;
        work->routine_word.b.b2 = 5;
        work->turn_timer = (actor_rand_u8() & 0x1F) + 0xA;
        work->spd_x = 0x12C;
    case SPIDER_MELEE_LUNGE_STEP:
        {
            s32 flag = 0;
            actor_turn_toward_xz(work, target->pos_x, target->pos_z, 0x10);
            actor_apply_local_vel_xz(work, work->walk_mode_idx);
            skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400);
            if (--work->turn_timer == -1 || work->actor_slot_idx != 0xFF || (work->sca_flg & 1) ||
                actor_calc_turn_step_xz(work, target->pos_x, target->pos_z, 0x200) != 0) {
                flag = 1;
            }
            if (flag != 0) {
                work->routine_word.b.b2 = 6;
            }
            if (spider_check_melee_targets(work, 0x5DC, 0x10CC) != 0) {
                work->routine_word.b.b2 = 6;
            }
        }
        break;
    case SPIDER_MELEE_RECOVER_INIT:
        work->anim_ctrl = 0x07000300;
        work->spd_x = 0x64;
        work->routine_word.b.b2 = 7;
    case SPIDER_MELEE_RECOVER_ANIM:
        actor_apply_local_vel_xz(work, work->walk_mode_idx);
        work->routine_word.b.b2 += skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400);
        break;
    case SPIDER_MELEE_DONE:
        work->routine_word.w = 0x01000000;
        work->leg_state_a = 0xF;
        break;
    }
    spider_play_footstep_se(work);
}

void spider_spit_poison_state(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u8 pad[4];
    (void)pad;
    switch (actor->routine.b.b2) {
    case SPIDER_SPIT_STATE_INIT:
        actor->routine.b.b2 = 1;
        actor->anim_ctrl = 0x0B000300;
        spider_spawn_poison_spit((SpiderSpitWork *)actor, actor->sub.surface_mode + 8, (s16)(actor->rot_y + (u16)actor->sub.walk_mode_idx));
    case SPIDER_SPIT_STATE_ANIM:
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
        break;
    case SPIDER_SPIT_STATE_EXEC:
        if (spider_spit_poison_exec((SpiderAttackWork *)actor, anim_data, anim_work) != 0) {
finish_spit:
            actor->routine.w = 0x01000000;
            actor->sub.attack_cooldown = 0xF;
        }
        break;
    case SPIDER_SPIT_STATE_DONE:
        goto finish_spit;
    }
    spider_play_footstep_se(actor);
    actor_trigger_anim_sfx(actor);
}

s32 spider_spit_poison_exec(SpiderAttackWork *work, s32 anim_data, s32 anim_work) {


    s32 id;

    switch (work->routine_3) {
    case SPIDER_SPIT_EXEC_INIT:
        work->routine_3 = 1;
        work->anim_ctrl = 0x0A000300;
    case SPIDER_SPIT_EXEC_FIRE:
        skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400);
        if (*work->keyframe_flg_ptr & 0x10000) {
            work->routine_3 = 2;
            sndmgr_queue_actor_sfx(3, work);
            if (work->spider_ai_state < 2) {
                spider_spawn_poison_spit(work, work->spider_ai_state + 8, (s16)(work->rot_y + work->walk_mode_idx));
            } else {
                if ((work->wall_edge_flg != 0) ? ((work->ai_flags_b & 0x3FFFFFFF) < 3000) : (work->ai_flags_a < 3000)) {
                    id = 0x89;
                } else {
                    id = 0x88;
                }
                spider_spawn_poison_spit(work, id, spider_calc_wall_spit_angle(work));
            }
        }
        break;
    case SPIDER_SPIT_EXEC_FOLLOW:
        if (skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400) != 0) {
            work->routine_3 = 3;
        }
        break;
    case SPIDER_SPIT_EXEC_DONE:
        return 1;
    }
    return 0;
}

void spider_sidestep_evade(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    MATRIX rot_mtx;
    SVECTOR move_vec;
    SpiderActor *a3;

    if (actor->sub.target_is_partner != 0) {
        a3 = ((SpiderGameStateCeilTarget *)g_game_state)->cur_target_ptr;
    } else {
        a3 = (SpiderActor *)g_player_actor;
    }
    switch (actor->routine.b.b2) {
    case SPIDER_EVADE_INIT:
        actor->anim_ctrl = 0x08000300;
        actor->routine.b.b2 = 1;
        move_vec.vy = actor_atan2_xz(
            actor->pos.h.x_lo,
            actor->pos.h.z_lo,
            a3->pos.h.x_lo,
            a3->pos.h.z_lo);
        move_vec.vx = 0;
        { s32 r1 = actor_rand_u8(); s32 r2 = actor_rand_u8(); s32 t = (r1 & 0xFF) + 0x380; move_vec.vy += t + ((r2 & 1) << 0xB); }
        move_vec.vz = 0;
        actor->turn_timer = move_vec.vy;
        gte_rot_matrix_yxz(&move_vec, &rot_mtx);
        move_vec.vx = (actor_rand_u8() & 0x3F) + 0x190;
        move_vec.vy = 0;
        move_vec.vz = 0;
        gte_apply_matrix_sv_asm(&rot_mtx, &move_vec, &actor->spd);
    case SPIDER_EVADE_STEP:
        actor->rot_y += spider_angle_diff_to_target(actor, 0x60);
        actor_apply_local_vel_xz(actor, actor->sub.walk_mode_idx + actor->turn_timer, actor->sub.walk_mode_idx);
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
        break;
    case SPIDER_EVADE_DONE:
        actor->routine.w = 0x01000000;
        actor->sub.evade_flag = 0;
        break;
    }
}

void spider_ceiling_dispatch(SpiderActor *actor) {
    (&k_spider_ceiling_state_tbl)[actor->routine.b.b1]();
}

void spider_ceiling_idle(SpiderIdleActor *actor) {

    s16 s2;
    u16 s1;

    spider_idle_anim_step(actor);
    if (actor->target_is_partner != 0) {
        s1 = actor->dist_partner_lo;
    } else {
        s1 = actor->dist_player_lo;
    }
    s2 = spider_angle_diff_to_target(actor, 0x80);
    spider_angle_diff_to_target(actor, 0x100);
    spider_angle_diff_to_target(actor, 0x400);
    if (((SpiderGameStateFootstep *)g_game_state)->footstep_snd_flg & 1) {
        actor->routine_word = 0x01090000;
        if (actor_rand_u8() & 1) {
            actor->routine_word = 0x01050000;
        }
    }
    if (actor->attack_cooldown == 0) {
        if (s1 > 0xBB8U && s1 < 0x1D4CU) {
            if (s2 != 0) {
                s32 *rno = &actor->routine_word;
                *rno = 0x01010000;
            } else if ((0x340 >> (actor_rand_u8() & 0xF)) & 1) {
                s32 *rno = &actor->routine_word;
                *rno = 0x01070000;
            } else {
                s32 *rno = &actor->routine_word;
                *rno = 0x01010000;
            }
        }
        if (s1 < 0xBB8U && s2 == 0) {
            if ((0x340 >> (actor_rand_u8() & 0xF)) & 1) {
                s32 *rno = &actor->routine_word;
                *rno = 0x01080000;
            } else {
                s32 *rno = &actor->routine_word;
                *rno = 0x01070000;
            }
        }
    }
}

void spider_ceiling_crawl(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    SpiderActor *s1;
    s32 s2;
    s32 dx;
    s32 dz;
    s32 ok;

    spider_floor_walk((SpiderFloorWalkWork *)actor, anim_data, anim_work);
    s1 = actor->sub.peer_spider;
    s2 = 0x270F;
    if (s1 != NULL && s1->routine.b.b0 != 7) {
        dx = actor->pos.w.x - s1->pos.w.x;
        dz = actor->pos.w.z - s1->pos.w.z;
        s2 = gte_sqrt_u32(dx * dx + dz * dz);
        if (s1->sub.surface_mode < 2U) {
            s2 = 0x270F;
        }
    }
    if (sca_check_actor_collision(&actor->pos, 0x320, 1 << actor->floor_mask_idx, 0x200) == 0 &&
        sca_check_actor_collision(&actor->pos, 0x320, 1 << actor->floor_mask_idx, 0x400) != 0) {
        if (s2 < 0x9C4) {
            actor->routine.b.b1 = (s1 != NULL) ? 0xB : 4;
            actor->routine.hl.h2 = 0;
        } else if (actor->sub.wall_drop_cooldown == 0 && !(((SpiderGameStateCeilSfx *)g_game_state)->snd_evt_flg & 0x20)) {
            actor->sub.wall_dir_idx = spider_find_adjacent_wall((SpiderWallNavWork *)actor);
            if (actor->sub.wall_dir_idx != 0) {
                { u32 z = (u32)actor; if ((z << 1) & 1U) { actor->sub.wall_dir_idx = 0; } }
                ok = 0;
                actor->sub.wall_dir_idx -= 1;
                if (spider_check_wall_margin(actor, 0x400) == 0) {
                    ok = spider_check_wall_margin(actor, -0x400) == 0;
                }
                if (ok != 0 && spider_check_target_near_wall((SpiderWallNearWork *)actor, actor->sub.cur_wall_hit, actor->sub.wall_dir_idx) != 0) {
                    actor->routine.b.b1 = 0xA;
                    actor->routine.hl.h2 = 0;
                    actor->sub.surface_active_flg = 1;
                    ((SpiderGameStateCeilSfx *)g_game_state)->snd_evt_flg |= 0x20;
                }
            }
        } else {
            actor->routine.b.b1 = 4;
            actor->routine.hl.h2 = 0;
        }
    }
}

void spider_ceiling_spit_attack(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 anim_done;
    s32 turn_step;
    s32 should_stop;
    u16 aim_timer;
    u16 fire_timer;
    u8 spit_cd;

    switch (actor->routine.b.b2) {
    case SPIDER_CEIL_SPIT_INIT:
        actor->anim_ctrl = 0x04000300;
        actor->routine.b.b2 = 1;
        actor->spd.vz = 0;

    case SPIDER_CEIL_SPIT_WINDUP:
        anim_done = skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
        actor->spd.vx = 0x64;
        actor->routine.b.b2 += anim_done;
        actor_apply_local_vel_xz(actor, actor->sub.walk_mode_idx);
        break;
    case SPIDER_CEIL_SPIT_AIM_INIT:
        actor->anim_ctrl = 0x05000300;
        actor->turn_timer = (actor_rand_u8() & 0x1F) + 0x2D;
        actor->routine.b.b2 = 3;

    case SPIDER_CEIL_SPIT_AIM_TURN:
        turn_step = spider_angle_diff_to_target(actor, 0x40);
        actor->rot_y += turn_step;
        skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
        if ((turn_step << 0x10) == 0) {
            actor->routine.b.b2 = 4;
        }
        aim_timer = (u16)actor->turn_timer - 1;
        actor->turn_timer = aim_timer;
        if ((s16)aim_timer == -1) {
            actor->routine.b.b2 = 6;
        }
        break;
    case SPIDER_CEIL_SPIT_FIRE_INIT:
        actor->anim_ctrl = 0x05000300;
        actor->routine.b.b2 = 5;
        actor->turn_timer = (actor_rand_u8() & 0x1F) + 0xA;
        actor->spit_cooldown = 1;
        actor->spd.vx = 0x12C;

    case SPIDER_CEIL_SPIT_FIRE_LOOP:
        actor->rot_y += spider_angle_diff_to_target(actor, 0x10);
        actor_apply_local_vel_xz(actor, actor->sub.walk_mode_idx);
        skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
        spit_cd = actor->spit_cooldown - 1;
        actor->spit_cooldown = spit_cd;
        if ((spit_cd << 0x18) == 0) {
            sndmgr_queue_actor_sfx(3, actor);
            spider_spawn_poison_spit((SpiderSpitWork *)actor, 0x8A, (s16)actor->rot_y);
            actor->spit_cooldown = 0xC;
        }
        fire_timer = (u16)actor->turn_timer - 1;
        actor->turn_timer = fire_timer;
        should_stop = 0;
        if (((s16)fire_timer == -1) || ((spider_angle_diff_to_target(actor, 0x200) << 0x10) != 0)) {
            should_stop = 1;
        }
        if ((should_stop != 0) || (actor->sca_flg & 1) || (actor->actor_slot_idx != 0xFF)) {
            actor->routine.b.b2 = 6;
        }
        break;
    case SPIDER_CEIL_SPIT_RECOVER_INIT:
        actor->anim_ctrl = 0x07000300;
        actor->spd.vx = 0x64;
        actor->routine.b.b2 = 7;

    case SPIDER_CEIL_SPIT_RECOVER_ANIM:
        actor_apply_local_vel_xz(actor, actor->sub.walk_mode_idx);
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
        break;
    case SPIDER_CEIL_SPIT_DONE:
        actor->routine.w = 0x01000000;
        actor->sub.attack_cooldown = 0x3C;
        break;
    }
    spider_play_footstep_se(actor);
}

void spider_ceiling_to_wall(SpiderCeilCrawlWork *work, s32 anim_data, s32 anim_work) {

    switch (work->routine_word.b.b2) {
    case SPIDER_C2W_INIT:
        work->routine_word.b.b2 = 1;
        work->rot_y &= 0xFFF;
        work->turn_timer = (work->surface_timer - work->rot_y) & 0xFFF;
        work->action_timer = 0x18;
        if (work->turn_timer & 0x800) {
            work->turn_timer = (work->rot_y - work->surface_timer) & 0xFFF;
            work->action_timer = -work->action_timer;
        }
        work->anim_ctrl = 0x03000300;
    case SPIDER_C2W_ALIGN_YAW:
        if (work->turn_timer > 0) {
            work->rot_y += work->action_timer;
            work->turn_timer -= 0x18;
        } else {
            work->routine_word.b.b2 = 2;
            work->rot_y = work->surface_timer;
        }
        skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400);
        break;
    case SPIDER_C2W_CLIMB_INIT:
        work->routine_word.b.b2 = 3;
        work->spd_x = 0x19;
        work->spd_z = 0;
        work->col_box = k_spider_surface_hitbox_tbl[1];
        work->anim_ctrl = 0x0E000300;
    case SPIDER_C2W_CLIMB_ANIM:
        actor_apply_local_vel_xz(work, work->walk_mode_idx);
        if (skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400) != 0) {
            work->routine_word.w = 0x01000000;
            work->spider_ai_state = 2;
            work->spd_x = 0x1C2;
            actor_apply_local_vel_xz(work, work->walk_mode_idx);
            work->surface_active_flg = 0;
            work->pos_y += 0x4E2;
            work->ceil_target_y = work->pos_y;
            ((SpiderGameStateCeilCrawl *)g_game_state)->snd_evt_flg &= ~0x20;
            spider_wall_idle(work, anim_data, anim_work);
        }
        break;
    }
    spider_play_footstep_se(work);
}

void spider_ceiling_avoid_peer(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u16 timer;
    SpiderActor *peer;

    peer = actor->sub.peer_spider;
    if (actor->routine.b.b2 == 0) {
        actor->routine.b.b2 = 1;
        actor->anim_ctrl = 0x02000300;
        actor->turn_timer = 0x3C;
        actor->action_timer = actor_calc_turn_step_xz(actor, peer->pos.w.x, peer->pos.w.z, 0x40);
    }
    actor->rot_y += actor->action_timer;
    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
    spider_play_footstep_se(actor);
    spider_calc_leg_stride((SpiderLegStrideWork *)actor, 1);
    actor->spd.vx += k_spider_ceil_avoid_speed;
    timer = (u16)actor->turn_timer - 1;
    actor->turn_timer = timer;
    if ((timer << 0x10) == 0) {
        actor->routine.w = 0x01000000;
    }
    if (!(actor->sca_flg & 1)) {
        actor_apply_local_vel_xz(actor, actor->sub.walk_mode_idx);
    }
}

void spider_wall_dispatch(SpiderActor *actor) {
    (&k_spider_wall_state_tbl)[actor->routine.b.b1]();
}

void spider_wall_init_pose(void *actor, s32 anim_data, s32 anim_work) {

    if (((SpiderActor *)actor)->sub.wall_dir_idx & 1) {
        ((SpiderActor *)actor)->rot_z = 0;
        ((SpiderActor *)actor)->rot_x = ((SpiderActor *)actor)->rot_y;
    } else {
        ((SpiderActor *)actor)->rot_x = 0;
        ((SpiderActor *)actor)->rot_z = 0x400;
    }
    ((SpiderActor *)actor)->col_box = k_spider_surface_hitbox_tbl[2];
    ((SpiderActor *)actor)->sub.surface_type = 1;
    ((SpiderActor *)actor)->sub.surface_timer = 0;
    ((SpiderActor *)actor)->anim_ctrl = 0x300;
    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
}

void spider_wall_idle(SpiderWallDescendWork *work, s32 anim_data, s32 anim_work) {


    SpiderWallDescendWork *target;
    s32 dy;
    s32 h;

    spider_wall_init_pose(work, anim_data, anim_work);
    if (work->wall_edge_flg != 0) {
        target = ((SpiderGameStateWallDescend *)g_game_state)->cur_target_ptr;
    } else {
        target = (SpiderWallDescendWork *)g_player_actor;
    }
    dy = target->pos_y - work->pos_y;
    if (dy >= 0xDAD) {
        h = aot_get_water_height_at(work->pos_x, work->pos_z);
        if (h >= work->surface_base_y) {
            work->turn_timer = (dy - 0xDAC) / 100;
        } else {
            s32 base = work->pos_y + 0x898;
            work->turn_timer = (h - base) / 100;
            if (work->turn_timer < 0) {
                work->turn_timer = 0;
            }
        }
        if (work->turn_timer != 0) {
            s32 r = actor_rand_u8();
            work->routine_1 = 1;
            work->wall_descend_flg = 2;
            work->routine_2 = 0;
            work->turn_timer += r & 3;
            return;
        }
    }
    work->routine_1 = 2;
    work->routine_2 = 0x100;
    work->turn_timer = (actor_rand_u8() & 0xF) + 0x1E;
}

void spider_wall_crawl_forward(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->routine.b.b2 == 0) {
        actor->routine.b.b2 = 1;
        actor->spd.vx = 0x64;
        actor->spd.vy = 0;
        actor->spd.vz = 0;
        actor->anim_ctrl = 0x02000300;
    }
    if (actor->turn_timer != 0) {
        spider_move_along_surface(actor, 0, 0, 0);
        actor->turn_timer -= 1;
    }
    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
    spider_play_footstep_se(actor);
    if (actor->turn_timer == 0) {
        actor->routine.hl.h2 = 0;
        actor->routine.b.b1 = actor->sub.wall_next_state;
        actor->turn_timer = (actor_rand_u8() & 0xF) + 0xF;
    }
}

void spider_wall_wait(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u16 timer;

    if (actor->routine.b.b2 == 0) {
        actor->routine.b.b2 = 1;
        actor->anim_ctrl = 0x300;
    }
    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
    timer = (u16)actor->turn_timer - 1;
    actor->turn_timer = timer;
    if ((timer << 0x10) == 0) {
        if (actor->sub.target_is_partner != 0 ? ((actor->dist_partner.w & 0x3FFFFFFF) < 0xBB8U) : (actor->dist_player.w < 0xBB8U)) {
            if ((0x340 >> (actor_rand_u8() & 0xF)) & 1) {
                actor->routine.b.b1 = 7;
            } else {
                actor->routine.b.b1 = 3;
            }
        } else {
            actor->routine.b.b1 = 3;
        }
        actor->routine.hl.h2 = 0;
    }
}

void spider_wall_turn_to_target(SpiderWallClimbWork *work, s32 anim_data, s32 anim_work) {

    switch (work->sub_state.bytes.sub) {
    case SPIDER_WALL_TURN_INIT:
        work->sub_state.bytes.sub = 1;
        work->action_timer = spider_wall_angle_diff_to_target(work, 0x20);
        if (work->action_timer == 0) {
            work->routine_1 = 7;
            work->sub_state.pair = 0;
            break;
        }
        work->turn_timer = (work->action_timer > 0) ? 0x400 : -0x400;
        if (work->wall_dir_idx == 0) {
            work->turn_timer = -work->turn_timer;
        }
    case SPIDER_WALL_TURN_STEP_INIT:
        work->sub_state.bytes.sub = 2;
        work->corpse_timer = (actor_rand_u8() & 0xF) + 0xF;
        work->anim_ctrl = 0x02000300;
    case SPIDER_WALL_TURN_ROTATE:
        spider_rotate_on_wall(work, work->action_timer);
        if ((work->surface_timer & 0xFFF) == (work->turn_timer & 0xFFF)) {
            work->routine_1 = 6;
            work->sub_state.pair = 0;
        } else if (--work->corpse_timer == 0) {
            work->sub_state.bytes.sub = 3;
            work->corpse_timer = (actor_rand_u8() & 0xF) + 1;
            work->anim_ctrl = 0x300;
        }
        break;
    case SPIDER_WALL_TURN_PAUSE:
        if (--work->corpse_timer == 0) {
            work->sub_state.bytes.sub = 1;
        }
        break;
    }
    skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400);
    spider_play_footstep_se(work);
}

void spider_wall_turn_for_descent(SpiderWallAmbushWork *work, s32 anim_data, s32 anim_work) {

    s32 v;
    u16 av;

    switch (work->routine_word.b.b2) {
    case SPIDER_WALL_DESC_INIT:
        work->routine_word.b.b2 = 1;
        if (work->wall_descend_flg == 0) {
            s16 *tbl = k_spider_wall_descent_angles;
            work->action_timer = tbl[actor_rand_u8() & 7];
        } else {
            work->action_timer = 0x40;
        }
        work->surface_active_flg = 1;
    case SPIDER_WALL_DESC_ROT_INIT:
        work->routine_word.b.b2 = 2;
        if (work->wall_descend_flg == 0) {
            work->corpse_timer = (actor_rand_u8() & 0xF) + 0xF;
        } else {
            work->corpse_timer = -1;
        }
        v = work->action_timer;
        if (v < 0) {
            v = -v;
        }
        if (v == 0x20) {
            work->anim_ctrl = 0x02000300;
        } else {
            work->anim_ctrl = 0x01000300;
        }
    case SPIDER_WALL_DESC_ROTATE:
        spider_rotate_on_wall(work, work->action_timer);
        v = work->action_timer;
        if (v < 0) {
            v = -v;
        }
        {
            u16 ang = work->surface_timer;
            s32 off;
            av = v;
            off = av - 0x800;
            if ((((ang & 0xFFF) + off) & 0xFFF) <= av * 2) {
                if (((SpiderGameStateWallAmbush *)g_game_state)->snd_evt_flg & 0x20) {
                    work->routine_word.b.b2 = 4;
                    work->anim_ctrl = 0x300;
                } else {
                    work->routine_word.b.b2 = 5;
                }
            }
        }
        if (--work->corpse_timer == 0) {
            work->routine_word.b.b2 = 3;
            work->corpse_timer = (actor_rand_u8() & 0xF) + 0xF;
            work->anim_ctrl = 0x300;
        }
        break;
    case SPIDER_WALL_DESC_PAUSE:
        if (--work->corpse_timer == 0) {
            work->routine_word.b.b2 = 1;
        }
        break;
    case SPIDER_WALL_DESC_WAIT_SLOT:
        if (((SpiderGameStateWallAmbush *)g_game_state)->snd_evt_flg & 0x20) {
            break;
        }
    case SPIDER_WALL_DESC_CRAWL_INIT:
        work->routine_word.b.b2 = 6;
        work->surface_timer = 0x800;
        work->surface_active_flg = 1;
        ((SpiderGameStateWallAmbush *)g_game_state)->snd_evt_flg |= 0x20;
        work->spd_x = 0x64;
        work->spd_y = 0;
        work->spd_z = 0;
        work->anim_ctrl = 0x02000300;
        break;
    case SPIDER_WALL_DESC_CRAWL:
        spider_move_along_surface(work, 0, 0, 0);
        if (work->pos_y <= work->ceil_target_y) {
            work->pos_y = work->ceil_target_y;
            work->routine_word.b.b1 = 5;
            work->routine_word.h.h2 = 0;
        }
        break;
    }
    skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400);
    spider_play_footstep_se(work);
}

void spider_wall_to_floor(SpiderWallDropWork *work, s32 anim_data, s32 anim_work) {

    s32 dist;
    SpiderWallDropWork *s1;
    s32 dx;
    s32 dz;

    dist = 9999;
    switch (work->routine_word.b.b2) {
    case SPIDER_W2F_INIT:
        work->routine_word.b.b2 = 1;
        if (work->wall_dir_idx & 1) {
            work->spd_x = 0;
            work->spd_y = 25;
        } else {
            work->spd_x = 25;
            work->spd_y = 0;
        }
        work->spd_z = 0;
        work->col_box.box = k_spider_surface_hitbox_tbl[1];
        work->anim_ctrl = 0x300;
    case SPIDER_W2F_WAIT_CLEAR:
        s1 = work->wall_drop_link;
        if (s1 != NULL && s1->routine_word.b.b0 != 7) {
            dx = work->pos_x - s1->pos_x;
            dz = work->pos_z - s1->pos_z;
            dist = gte_sqrt_u32(dx * dx + dz * dz);
            if (s1->spider_ai_state != 1) {
                dist = 9999;
            }
        }
        if (dist > 2500) {
            work->routine_word.b.b2 = 2;
            work->anim_ctrl = 0x0E000300;
        }
        skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400);
        break;
    case SPIDER_W2F_CLIMB_DOWN:
        actor_apply_local_vel_yz(work, 0, work->surface_timer);
        if (skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400) != 0) {
            work->spider_ai_state = 1;
            work->walk_mode_idx = 0x800;
            if (work->wall_dir_idx & 1) {
                work->rot_y = work->rot_x + 0x800;
            } else {
                work->rot_y += 0x800;
            }
            work->rot_z = 0x800;
            work->wall_drop_flg = 150;
            work->rot_x = 0;
            work->spd_x = 1225;
            work->pos_y -= 475;
            actor_apply_local_vel_xz(work, work->walk_mode_idx);
            work->col_box.box = k_spider_surface_hitbox_tbl[0];
            work->col_box.parts.z_ofs = 0;
            work->routine_word.w = 0x01000000;
            work->surface_active_flg = 0;
            ((SpiderGameStateWallDrop *)g_game_state)->snd_evt_flg &= ~0x20;
            work->surface_type = 0;
        }
        break;
    }
    spider_play_footstep_se(work);
}

void spider_wall_rush_attack(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    switch (actor->routine.b.b2) {
    case SPIDER_WALL_RUSH_INIT:
        actor->routine.b.b2 = 1;
        actor->turn_timer = (actor_rand_u8() & 0xF) + 0x1E;
        actor->spd.vx = 0x12C;
        actor->spd.vy = 0;
        actor->spd.vz = 0;
        actor->anim_ctrl = 0x04000300;
    case SPIDER_WALL_RUSH_WINDUP:
        if (skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400) != 0) {
            actor->routine.b.b2 = 2;
            actor->anim_ctrl = 0x05000300;
        }
        break;
    case SPIDER_WALL_RUSH_CHARGE:
        spider_move_along_surface(actor, 0, 0, 0);
        skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
        if ((spider_check_wall_margin(actor, actor->sub.surface_timer) != 0)
            || (actor->actor_slot_idx != 0xFF)
            || (actor->sca_flg & 1)) {
            actor->routine.b.b2 = 3;
            actor->anim_ctrl = 0x07000300;
        }
        if (spider_check_melee_targets((SpiderPosActor *)actor, 0x7D0, 0x10CC) != 0) {
            actor->routine.b.b2 = 3;
            actor->anim_ctrl = 0x07000300;
        }
        break;
    case SPIDER_WALL_RUSH_RECOVER:
        if (skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400) != 0) {
            actor->routine.b.b1 = 4;
            actor->routine.hl.h2 = 0;
            actor->sub.wall_next_state = 0;
        }
        break;
    }
    spider_play_footstep_se(actor);
}

void spider_wall_spit_attack(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s16 turn_step;
    s32 spit_type;
    switch (actor->routine.b.b2) {
    case SPIDER_WALL_SPIT_INIT:
        actor->routine.b.b2 = 1;
        actor->turn_timer = 0x10;
        actor->anim_ctrl = 0x01000300;
    case SPIDER_WALL_SPIT_AIM_FIRE:
        turn_step = spider_wall_angle_diff_to_target((SpiderWallAngleWork *)actor, 0x40);
        spider_rotate_on_wall(actor, turn_step);
        if (turn_step == 0 || --actor->turn_timer == 0) {
            actor->routine.b.b2 = 2;
            actor->anim_ctrl = 0x0B000300;
            if ((actor->sub.target_is_partner != 0 ? (actor->dist_partner.w & 0x3FFFFFFF) : actor->dist_player.w) < 0xBB8U) {
                spit_type = 0x89;
            } else {
                spit_type = 0x88;
            }
            spider_spawn_poison_spit((SpiderSpitWork *)actor, spit_type, spider_calc_wall_spit_angle(actor));
        }
        skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
        break;
    case SPIDER_WALL_SPIT_RECOVER:
        if (skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400) != 0) {
            actor->routine.b.b1 = 4;
            actor->routine.hl.h2 = 0;
            actor->sub.wall_next_state = 0;
        }
        break;
    case SPIDER_WALL_SPIT_EXEC:
        if (spider_spit_poison_exec((SpiderAttackWork *)actor, anim_data, anim_work) != 0) {
            actor->routine.b.b1 = 4;
            actor->routine.hl.h2 = 0;
            actor->sub.wall_next_state = 0;
        }
        break;
    }
    actor_trigger_anim_sfx(actor);
}

s32 spider_calc_wall_spit_angle(void *actor) {
    s16 wall_yaw;

    wall_yaw = ((SpiderActor *)actor)->sub.surface_timer;
    if (((SpiderActor *)actor)->sub.wall_dir_idx == 0) {
        wall_yaw = -wall_yaw;
    }
    return ((((SpiderActor *)actor)->sub.wall_dir_idx << 0xA) + (wall_yaw - (wall_yaw >> 2))) & 0xFFF;
}

void spider_wall_ambush_dispatch(SpiderActor *actor) {
    (&k_spider_wall_ambush_tbl)[actor->routine.b.b1]();
}

void spider_wall_ambush_init(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    spider_wall_init_pose(actor, anim_data, anim_work);
    actor->routine.b.b1 = 2;
    actor->routine.hl.h2 = 0;
}

void spider_wall_ambush_wait(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u32 target_dist;

    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
    if (actor->sub.target_is_partner != 0) {
        target_dist = actor->dist_partner.w & 0x3FFFFFFF;
    } else {
        target_dist = actor->dist_player.w;
    }
    if ((target_dist < 0x1C20U) || (spider_check_target_near_wall((SpiderWallNearWork *)actor, actor->sub.cur_wall_hit, actor->sub.wall_dir_idx) != 0)) {
        if (actor->sub.target_is_partner != 0) {
            if ((actor->dist_partner.w & 0x3FFFFFFF) >= 0xBB8U) {
                actor->routine.b.b1 = 3;
            } else {
                actor->routine.b.b1 = 7;
            }
        } else {
            if (actor->dist_player.w >= 0xBB8U) {
                actor->routine.b.b1 = 3;
            } else {
                actor->routine.b.b1 = 7;
            }
        }
        actor->routine.hl.h2 = 0;
    }
}

void spider_damage_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->routine.b.b2 == 0) {
        actor->sub.hit_weapon_id = actor->routine.b.b1;
    }
    if (actor->water_y == 0) {
        actor->water_y = aot_get_water_height_at(actor->pos.w.x, actor->pos.w.z);
    }
    k_spider_damage_weapon_tbl[actor->routine.b.b1 - 1](actor, anim_data, anim_work);
}

void spider_damage_light_dispatch(void *actor, s32 anim_data, s32 anim_work) {
    (&k_spider_damage_light_tbl)[((SpiderActor *)actor)->sub.surface_mode](actor, anim_data, anim_work);
}

void spider_damage_floor_flinch(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    switch (actor->routine.b.b2) {
    case SPIDER_FLINCH_INIT:
        actor->routine.b.b2 = 1;
        actor->anim_ctrl = 0x01000300;
        if (actor->sub.hit_weapon_id != 1) {
            spider_spawn_fx((SpiderFxWork *)actor, 0, 0);
        }
    case SPIDER_FLINCH_ANIM:
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
        return;
    case SPIDER_FLINCH_RECOVER:
        if (actor->routine.b.b1 == 1 || ((actor->damage_tier / 3) & 0xFF) == 0) {
            actor->routine.w = 0x01090000;
        } else {
            actor->routine.w = (k_spider_flinch_recover_tbl[actor_rand_u8() & 7] << 0x10) + 0x01000000;
        }
        return;
    }
}

void spider_damage_ceiling_flinch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    SpiderAiSub *sub;

    sub = &actor->sub;
    if (sub->surface_active_flg != 0) {
        actor->routine.w = (sub->saved_rno_1 << 0x10) + (sub->saved_rno_2 << 8) + sub->saved_rno_3 + 0x01000000;
        if (actor->sub.hit_weapon_id != 1) {
            spider_spawn_fx((SpiderFxWork *)actor, 0, 0);
        }
        spider_ai_dispatch(actor, anim_data, anim_work);
        return;
    }
    spider_damage_floor_flinch(actor, anim_data, anim_work);
}

void spider_damage_wall_flinch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    u8 saved_rno_3;
    SpiderAiSub *sub;

    sub = &actor->sub;
    if (actor->sub.hit_weapon_id != 1) {
        spider_spawn_fx((SpiderFxWork *)actor, 1, 0);
    }
    if (sub->surface_active_flg != 0) {
        saved_rno_3 = sub->saved_rno_3;
        actor->routine.w = (sub->saved_rno_1 << 0x10) + (sub->saved_rno_2 << 8) + saved_rno_3 + 0x01000000;
        spider_ai_dispatch(actor, anim_data, anim_work, saved_rno_3);
        return;
    }
    sub->wall_next_state = 1;
    actor->routine.w = 0x01040000;
}

void spider_damage_heavy_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    (&k_spider_damage_heavy_tbl)[actor->sub.surface_mode](actor, anim_data, anim_work);
}

void spider_damage_floor_heavy(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    switch (actor->routine.b.b2) {
    case SPIDER_FLINCH_INIT:
        actor->routine.b.b2 = 1;
        actor->anim_ctrl = 0x01000300;
        spider_sever_random_leg((SpiderSeverLegWork *)actor);
    case SPIDER_FLINCH_ANIM:
        actor->routine.b.b2 += skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
        return;
    case SPIDER_FLINCH_RECOVER:
        actor->routine.w = 0x01090000;
        return;
    }
}

void spider_damage_ceiling_knock_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    u8 saved_rno_3;
    SpiderAiSub *sub;

    sub = &actor->sub;
    if (sub->surface_active_flg != 0) {
        spider_sever_random_leg((SpiderSeverLegWork *)actor);
        saved_rno_3 = sub->saved_rno_3;
        actor->routine.w = (sub->saved_rno_1 << 0x10) + (sub->saved_rno_2 << 8) + saved_rno_3 + 0x01000000;
        spider_ai_dispatch(actor, anim_data, anim_work, saved_rno_3);
        return;
    }
    if (!(actor->status_flg & 1)) {
        (&k_spider_damage_ceil_knock_tbl)[actor->routine.b.b2](actor, anim_data, anim_work);
        return;
    }
    spider_damage_ceiling_heavy_spawn(actor, anim_data, anim_work);
}

void spider_damage_ceiling_drop_init(SpiderActor *actor) {

    SpiderAiSub *sub;

    sub = &actor->sub;
    actor->routine.b.b2 = 1;
    actor->spd.vx = 0;
    actor->spd.vy = 0x28;
    actor->spd.vz = 0;
    actor->turn_timer = 0x800;
    actor->anim_ctrl = 0x01000300;
    sub->knock_drop_flg = 1;
    sub->walk_mode_idx = 0;
    actor->be_flg &= 0xE3FFFFFF;
    actor->col_flags |= 0x80;
    spider_sever_random_leg((SpiderSeverLegWork *)actor);
    spider_spawn_spiderlings((SpiderSpawnBabyWork *)actor, 0x2004, (actor_rand_u8() & 1) + 1);
}

s32 spider_damage_ceiling_drop_fall(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s16 ground_y;
    s32 sfx_id;

    actor_apply_local_vel_yz(actor, 0, actor->turn_timer);
    actor->spd.vy += 0x28;
    if (actor->turn_timer != 0) {
        actor->rot_z += 0x200;
        actor->turn_timer -= 0x200;
    }
    ground_y = actor->surface_base_y;
    if (actor->pos.w.y >= ground_y) {
        actor->pos.w.y = ground_y;
        actor->be_flg = (actor->be_flg & 0xEFFFFFFF) | 0x0C000000;
        if (actor->turn_timer == 0) {
            actor->routine.b.b2 = 2;
            actor->anim_ctrl = 0x09000300;
        }
        sfx_id = 5;
        if (actor->sub.corpse_water_flg < 0) {
            sfx_id = 6;
        }
        sndmgr_queue_actor_sfx(sfx_id, actor);
    }
    return skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
}

void spider_damage_drop_recover(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    SpiderAiSub *sub;

    sub = &actor->sub;
    if (skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400) != 0) {
        sub->knock_drop_flg = 0;
        sub->surface_mode = 0;
        actor->routine.w = 0x01000000;
        actor->be_flg |= 0x0C000000;
        actor->col_flags &= 0x7F;
    }
}

void spider_damage_ceiling_heavy_spawn(void *actor, s32 anim_data, s32 anim_work) {

    if (((SpiderActor *)actor)->routine.b.b2 == 0) {
        spider_spawn_spiderlings((SpiderSpawnBabyWork *)actor, 0x2004, (actor_rand_u8() & 1) + 1);
    }
    spider_damage_floor_heavy(actor, anim_data, anim_work);
}

void spider_damage_wall_knock_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    u8 saved_rno_3;
    SpiderAiSub *sub;

    sub = &actor->sub;
    if (sub->surface_active_flg != 0) {
        spider_sever_random_leg((SpiderSeverLegWork *)actor);
        saved_rno_3 = sub->saved_rno_3;
        actor->routine.w = (sub->saved_rno_1 << 0x10) + (sub->saved_rno_2 << 8) + saved_rno_3 + 0x01000000;
        spider_ai_dispatch(actor, anim_data, anim_work, saved_rno_3);
        return;
    }
    if (!(actor->status_flg & 1)) {
        (&k_spider_damage_wall_knock_tbl)[actor->routine.b.b2](actor, anim_data, anim_work);
        return;
    }
    spider_sever_random_leg((SpiderSeverLegWork *)actor);
    spider_spawn_spiderlings((SpiderSpawnBabyWork *)actor, 0x2004, (actor_rand_u8() & 1) + 1);
    sub->wall_next_state = 1;
    actor->routine.w = 0x01040000;
}

void spider_damage_wall_drop_init(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    spider_damage_ceiling_drop_init(actor);
    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
    actor->spd.vx = 0x1E0;
    actor->spd.vy = 0;
    actor->spd.vz = 0;
    if (actor->sub.wall_dir_idx & 1) {
        actor->turn_timer = 0;
        actor->action_timer = (actor->sub.wall_dir_idx << 0xA) - actor->rot_y;
    } else {
        actor->action_timer = 0;
        actor->turn_timer = -(s16)actor->rot_x;
    }
    actor->be_flg &= 0xE3FFFFFF;
}

void spider_damage_wall_drop_fall(SpiderWallFallWork *work, s32 anim_data, s32 anim_work) {


    s32 sfx_id;
    s16 unused_y;
    s32 wall_dir;

    spider_move_along_surface(work, work->turn_timer, work->action_timer, 0);
    work->spd_x += 0x28;
    if ((work->pos_y + 0x190) >= work->surface_base_y) {
        wall_dir = work->wall_dir_idx;
        work->rot_y = (s16) -(work->surface_timer + ((wall_dir << 0xA) * (wall_dir & 1)));
        work->pos_y = work->surface_base_y;
        work->be_flg = (work->be_flg & 0xEFFFFFFF) | 0x0C000000;
        work->rot_x = 0;
        work->rot_z = 0;
        work->routine_2 = 2;
        work->anim_ctrl = 0x09000300;
        skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x400);
        work->col_box = *(SpiderDropCol32 *)k_spider_surface_hitbox_tbl;
        sfx_id = 5;
        work->surface_type = 0;
        if (work->corpse_flg < 0) {
            sfx_id = 6;
        }
        sndmgr_queue_actor_sfx(sfx_id, work);
    }
}

void spider_damage_pierce_hit(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 leg_idx;

    if (actor->routine.b.b2 == 0) {
        spider_spawn_fx((SpiderFxWork *)actor, k_spider_pierce_blood_parts[actor_rand_u8() & 3], 3);
        leg_idx = actor_rand_u8() & 7;
        if (!((actor->sub.severed_leg_mask >> leg_idx) & 1)) {
            spider_spawn_fx((SpiderFxWork *)actor, (leg_idx * 2) + 3, 3);
        }
        if ((actor->leg_hp_a < 0) || (actor->leg_hp_b < 0) || (actor->leg_hp_c < 0)) {
            spider_sever_random_leg((SpiderSeverLegWork *)actor);
            actor->leg_hp_a = 6;
            actor->leg_hp_b = 6;
            actor->leg_hp_c = 6;
        }
    }
    spider_damage_light_dispatch(actor, anim_data, anim_work);
}

void spider_damage_blast_hit(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 part_idx;
    u32 idx;

    actor->routine.b.b1 = 7;
    spider_damage_heavy_dispatch(actor, anim_data, anim_work);
    for (idx = 0; idx < (u32)(2 - ((actor->damage_tier / 3) & 0xFF)); idx++) {
        part_idx = (actor_rand_u8() & 0xF) + 3;
        {
            SpiderPart *p = actor->parts_ptr;
            p += part_idx;
            if ((p->be_flg & 0x4B) == 1) {
                spider_spawn_fx((SpiderFxWork *)actor, part_idx, 5);
            }
        }
    }
}

void spider_damage_fire_hit(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 part_idx;
    u32 idx;
    SpiderPart *p;

    idx = 0;
    do {
        part_idx = (actor_rand_u8() & 0xF) + 3;
        p = &actor->parts_ptr[part_idx];
        if ((p->be_flg & 0x4B) == 1) {
            spider_spawn_fx((SpiderFxWork *)actor, part_idx, 5);
        }
        idx += 1;
    } while (idx < 5U);
    actor->routine.b.b1 = 2;
    spider_damage_light_dispatch(actor, anim_data, anim_work);
}

void spider_damage_acid_limb_hit(SpiderAcidLimbWork *work, s32 anim_data, s32 anim_work) {


    s32 leg_idx;
    s32 part_idx;
    s32 part_flags;
    u8 severed_mask;
    SpiderAcidLimbPart *leg_part;
    SpiderAcidLimbPart *tip_part;
    u8 *leg_state;

    leg_state = work->leg_state_a;
    leg_idx = actor_rand_u8() & 7;
    part_idx = (leg_idx * 2) + 3;
    if (leg_state[9] >= 3U) {
        severed_mask = leg_state[8];
        if (!(((s32) severed_mask >> leg_idx) & 1)) {
            s32 ang;
            leg_state[8] = severed_mask | (1 << leg_idx);
            leg_state[9] = leg_state[9] - 1;
            leg_part = &work->parts_ptr[part_idx];
            part_flags = leg_part[1].be_flg;
            tip_part = leg_part + 1;
            if (((SpiderGameStateAcidLimb *)g_game_state)->detach_fx_flg & 8) {
                part_flags |= 0x1062;
            }
            leg_part[1].be_flg = part_flags;
            tip_part->part_world_ofs = 0x101F3F;
            ang = work->rot_y;
            tip_part->pos_y = 0x64;
            tip_part->detach_state = 0;
            tip_part->pos_x_lo = 0;
            tip_part->detach_timer = 0x1E;
            tip_part->rot_x_2e = 0;
            ang += 0x800;
            tip_part->pos_x = ang;
            ang = work->rot_y;
            tip_part->pos_z_lo = 0x400;
            tip_part->pos_z = ang;
        }
    }
    spider_spawn_fx(work, part_idx, 7);
    tip_part = &work->parts_ptr[part_idx];
    tip_part->part_world_ofs = 0x102F4F;
    work->routine_1 = 2;
    spider_damage_light_dispatch(work, anim_data, anim_work);
}

void spider_damage_spark_hit(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    actor->sub.spark_fx_timer = 0x14;
    spider_spawn_fx((SpiderFxWork *)actor, 0, 0xA);
    actor->routine.b.b1 = 7;
    spider_damage_heavy_dispatch(actor, anim_data, anim_work);
}

void spider_damage_flame_tick(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 part_idx;
    u32 idx;
    u8 saved_rno_3;
    SpiderAiSub *sub;
    SpiderPart *p;

    sub = &actor->sub;
    if (sub->flame_tick_timer == 0) {
        idx = 0;
        do {
            part_idx = (actor_rand_u8() & 0xF) + 3;
            p = &actor->parts_ptr[part_idx];
            if ((p->be_flg & 0x4B) == 1) {
                spider_spawn_fx((SpiderFxWork *)actor, part_idx, 5);
            }
            idx += 1;
        } while (idx < 5U);
        sub->flame_tick_timer = 0x1E;
    }
    saved_rno_3 = sub->saved_rno_3;
    actor->routine.w = (sub->saved_rno_1 << 0x10) + (sub->saved_rno_2 << 8) + saved_rno_3 + 0x01000000;
    spider_ai_dispatch(actor, anim_data, anim_work, saved_rno_3);
}

void spider_die_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->routine.b.b2 == 0) {
        actor->sub.hit_weapon_id = actor->routine.b.b1;
    }
    if (actor->water_y == 0) {
        actor->water_y = aot_get_water_height_at(actor->pos.w.x, actor->pos.w.z);
    }
    k_spider_die_weapon_tbl[actor->routine.b.b1 - 1](actor, anim_data, anim_work);
    spider_update_water_float((SpiderWaterFloatWork *)actor);
    actor_set_defeated_flag(actor);
}

void spider_die_std_dispatch(void *actor, s32 anim_data, s32 anim_work) {
    if (((SpiderActor *)actor)->sub.dying_stage == 0) {
        (&k_spider_die_std_surface_tbl)[((SpiderActor *)actor)->sub.surface_mode](actor, anim_data, anim_work);
        return;
    }
    spider_die_burst_spawn_babies(actor, anim_data, anim_work);
}

void spider_die_floor_collapse(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 weapon_id;
    SpiderAiSub *sub;

    sub = &actor->sub;
    if (actor->routine.b.b2 == 0) {
        actor->routine.b.b2 = 1;
        actor->anim_ctrl = 0x0C000700;
        if (actor->sub.hit_weapon_id != 1) {
            spider_spawn_fx((SpiderFxWork *)actor, 0, 0);
        }
        actor->be_flg |= 0x42;
    }
    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x200);
    if (*actor->keyframe_flg_ptr & 0x80000) {
        actor->be_flg &= 0xE3FFFFFF;
        if (actor->water_y != 0) {
            weapon_id = actor->sub.hit_weapon_id;
            if ((weapon_id >= 9) && ((weapon_id < 0xB) || (weapon_id == 0x10))) {
                spider_spawn_fx((SpiderFxWork *)actor, 0, 7);
            }
            actor->sub.corpse_water_flg = -1;
            if (actor->sub.float_step == 0) {
                actor->sub.float_step = 3;
                actor->sub.float_dir = 1;
            }
        }
        actor->routine.w = 0x07000000;
        if (sub->acid_dissolve_flg == 0) {
            actor->hp = 1;
            sub->dying_stage = 1;
        }
    }
}

void spider_die_ceiling_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    (&k_spider_die_ceiling_tbl)[actor->routine.b.b2](actor, anim_data, anim_work);
}

void spider_die_ceiling_init(SpiderActor *actor) {

    actor->routine.b.b2 = 1;
    actor->spd.vy = 0x28;
    actor->spd.vx = 0;
    actor->spd.vz = 0;
    actor->rot_z = 0;
    actor->anim_ctrl = 0x0C090000;
    actor->pos.w.y += 0x320;
    if (actor->sub.hit_weapon_id != 1) { spider_spawn_fx((SpiderFxWork *)actor, 0, 0); }
}

void spider_die_ceiling_fall(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 sfx_id;
    SpiderAiSub *sub;

    sub = &actor->sub;
    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x200);
    actor_apply_local_vel_yz(actor, 0, 0);
    actor->spd.vy += 0x28;
    if (spider_check_surface_landing(actor, 0, 0, 0) != 0) {
        actor->routine.b.b2 = 2;
        actor->be_flg = (actor->be_flg & 0xE7FFFFFF) | 0x04000000;
        sub->surface_mode = 0;
        actor->be_flg |= 0x42;
        sfx_id = 5;
        if (actor->sub.corpse_water_flg < 0) {
            sfx_id = 6;
        }
        sndmgr_queue_actor_sfx(sfx_id, actor);
        spider_spawn_water_splash_ring((SpiderSplashActor *)actor);
        if (sub->corpse_water_flg < 0) {
            switch (sub->hit_weapon_id) {
            case WPN_GRENADE_EXPL:
            case WPN_GRENADE_FLAME:
            case WPN_FLAMETHROWER:
                spider_spawn_fx((SpiderFxWork *)actor, 0, 7);
                break;
            }
        }
    }
}

void spider_spawn_water_splash_ring(SpiderSplashActor *actor) {


    SVECTOR sv;
    u32 i;
    SpiderSplashPart *p;

    if (actor->active_flag != 0) {
        ((SpiderGameStateDieSfx *)g_game_state)->snd_evt_flg &= ~0x20;
    }
    if (actor->splash_cooldown <= 0) {
        p = actor->parts;
        for (i = 0; i < 8; i++) {
            sv.vx = p->world_x + k_spider_water_splash_offsets[i].x;
            sv.vy = actor->ground_y;
            sv.vz = p->world_z + k_spider_water_splash_offsets[i].z;
            esp_spawn_basic(0x1A002000, actor->yaw, &k_gte_identity_mtx, &sv);
        }
        actor->splash_flag_a = 1;
        actor->splash_flag_b = 1;
    }
}

void spider_die_land_finish(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
    if (*actor->keyframe_flg_ptr & 0x80000) {
        actor->routine.w = 0x07000000;
        actor->be_flg &= 0xE3FFFFFF;
        if (actor->sub.acid_dissolve_flg == 0) {
            actor->hp = 1;
            actor->sub.dying_stage = 1;
        }
    }
}

void spider_die_wall_dispatch(SpiderActor *actor) {
    (&k_spider_die_wall_tbl)[actor->routine.b.b2]();
}

void spider_die_wall_init(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    actor->routine.b.b2 = 1;
    actor->turn_timer = 0x800;
    actor->anim_ctrl = 0x01090000;
    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
    actor->sub.knock_drop_flg = 1;
    actor->sub.walk_mode_idx = 0;
    actor->spd.vx = 0x1E0;
    actor->spd.vy = 0;
    actor->spd.vz = 0;
    if (actor->sub.wall_dir_idx & 1) {
        actor->turn_timer = 0;
        actor->action_timer = (actor->sub.wall_dir_idx << 0xA) - actor->rot_y;
    } else {
        actor->action_timer = 0;
        actor->turn_timer = -(s16)actor->rot_x;
    }
    if (actor->sub.hit_weapon_id != 1) {
        spider_spawn_fx((SpiderFxWork *)actor, 0, 0);
    }
}

void spider_die_wall_fall(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    SpiderAiSub *sub;
    s32 v0;
    s32 v1;

    sub = &actor->sub;
    spider_move_along_surface(actor, actor->turn_timer, actor->action_timer, 0);
    actor->spd.vx += 0x28;
    if (spider_check_surface_landing(actor, 0x190, 0, 0) != 0) {
        v0 = actor->sub.wall_dir_idx;
        actor->rot_x = 0;
        actor->rot_z = 0;
        actor->routine.b.b2 = 2;
        actor->rot_y = -((u16)actor->sub.surface_timer + ((v0 << 10) * (v0 & 1)));
        sub->surface_mode = 0;
        actor->anim_ctrl = 0x0C090000;
        actor->be_flg |= 0x42;
        skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x200);
        actor->col_box = k_spider_surface_hitbox_tbl[0];
        sub->surface_type = 0;
        sndmgr_queue_actor_sfx((actor->sub.corpse_water_flg < 0) ? 6 : 5, actor);
        spider_spawn_water_splash_ring((SpiderSplashActor *)actor);
        if (sub->corpse_water_flg < 0) {
            v1 = sub->hit_weapon_id;
            if (v1 >= 9 && (v1 < 0xB || v1 == 0x10)) {
                spider_spawn_fx((SpiderFxWork *)actor, 0, 7);
            }
        }
    }
}

s32 spider_die_burst_spawn_babies(void *actor, s32 anim_data, s32 anim_work) {

    s32 ret_val;

    ((SpiderActor *)actor)->anim_ctrl = 0x0D000700;
    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x200);
    spider_spawn_spiderlings(actor, 0x2002, (actor_rand_u8() & 3) + 1);
    spider_spawn_fx(actor, 0, 0);
    ((SpiderActor *)actor)->routine.w = 0x07000000;
    ret_val = ((SpiderActor *)actor)->be_flg | 0x42;
    ((SpiderActor *)actor)->be_flg = ret_val;
    if (((SpiderActor *)actor)->sub.corpse_water_flg < 0) {
        ret_val = ((SpiderActor *)actor)->water_y + 0x46;
        ((SpiderActor *)actor)->pos.w.y = ret_val;
    }
    return ret_val;
}

void spider_die_abdomen_dispatch(SpiderActor *actor, s32 anim_data, s32 anim_work) {
    if (actor->sub.dying_stage == 0) {
        (&k_spider_die_abdomen_tbl)[actor->sub.surface_mode](actor, anim_data, anim_work);
        return;
    }
    spider_die_abdomen_finish(actor, anim_data, anim_work);
}

void spider_die_floor_abdomen_burst(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 weapon_id;

    if (actor->routine.b.b2 == 0) {
        actor->routine.b.b2 = 1;
        actor->sub.corpse_water_flg = 1;
        actor->anim_ctrl = 0x0C000700;
        actor->be_flg |= 2;
        spider_spawn_fx((SpiderFxWork *)actor, 0x13, 1);
        spider_burst_abdomen_part((SpiderAbdomenWork *)actor);
        spider_spawn_spiderlings((SpiderSpawnBabyWork *)actor, 0x2002, (actor_rand_u8() & 3) + 6);
    }
    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x200);
    if (*actor->keyframe_flg_ptr & 0x40000) {
        if (actor->water_y != 0) {
            weapon_id = actor->sub.hit_weapon_id;
            if ((weapon_id >= 9) && ((weapon_id < 0xB) || (weapon_id == 0x10))) {
                spider_spawn_fx((SpiderFxWork *)actor, 0, 7);
            }
            actor->sub.corpse_water_flg = -1;
            if (actor->sub.float_step == 0) {
                actor->sub.float_step = 3;
                actor->sub.float_dir = 1;
            }
        }
        actor->routine.w = 0x07000000;
    }
}

void spider_die_ceiling_abdomen_burst(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->routine.b.b2 == 0) {
        spider_spawn_fx((SpiderFxWork *)actor, 0x13, 1);
        spider_burst_abdomen_part((SpiderAbdomenWork *)actor);
        spider_spawn_spiderlings((SpiderSpawnBabyWork *)actor, 0x2004, (actor_rand_u8() & 3) + 6);
    }
    spider_die_ceiling_dispatch(actor, anim_data, anim_work);
}

void spider_die_wall_abdomen_dispatch(SpiderActor *actor) {
    (&k_spider_die_wall_abdomen_tbl)[actor->routine.b.b2]();
}

void spider_die_wall_abdomen_init(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    actor->routine.b.b2 = 1;
    actor->turn_timer = 0x800;
    actor->anim_ctrl = 0x01090000;
    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x400);
    actor->sub.knock_drop_flg = 1;
    actor->sub.walk_mode_idx = 0;
    actor->spd.vx = 0x1E0;
    actor->spd.vy = 0;
    actor->spd.vz = 0;
    if (actor->sub.wall_dir_idx & 1) {
        actor->turn_timer = 0;
        actor->action_timer = (actor->sub.wall_dir_idx << 0xA) - actor->rot_y;
    } else {
        actor->action_timer = 0;
        actor->turn_timer = -(s16)actor->rot_x;
    }
    spider_burst_abdomen_part((SpiderAbdomenWork *)actor);
    spider_spawn_fx((SpiderFxWork *)actor, 0x13, 1);
    spider_spawn_spiderlings((SpiderSpawnBabyWork *)actor, 0x2004, (actor_rand_u8() & 3) + 6);
}

s32 spider_die_abdomen_finish(void *actor, s32 anim_data, s32 anim_work) {

    s32 ret_val;

    ((SpiderActor *)actor)->anim_ctrl = 0x0D000700;
    skelanim_step_euler_keyframe(actor, anim_data, anim_work, 0x200);
    spider_spawn_spiderlings(actor, 0x2002, (actor_rand_u8() & 3) + 6);
    spider_spawn_fx(actor, 0x13, 1);
    spider_burst_abdomen_part(actor);
    ((SpiderActor *)actor)->routine.w = 0x07000000;
    ret_val = ((SpiderActor *)actor)->be_flg | 0x42;
    ((SpiderActor *)actor)->be_flg = ret_val;
    if (((SpiderActor *)actor)->sub.corpse_water_flg < 0) {
        ret_val = ((SpiderActor *)actor)->water_y + 0x46;
        ((SpiderActor *)actor)->pos.w.y = ret_val;
    }
    return ret_val;
}

void spider_burst_abdomen_part(SpiderAbdomenWork *work) {

    SpiderAbdomenPart *p;
    u32 flags;
    u32 i;
    work->abdomen_flg |= 1;
    p = &work->parts_ptr[0x13];
    flags = *(u32 *)p;
    if (((SpiderGameStateAbdomen *)g_game_state)->detach_fx_flg & 8) {
        flags |= 0x4A;
    }
    *(u32 *)p = flags;
    p->cur_rot_x = work->rot_y + 0x800;
    p->cur_rot_y = -0xF0;
    p->ang_vel_y = 0;
    p->cur_rot_z = 0;
    p->ang_vel_x = 0xF;
    p->gravity_y = 0;
    p->part_world_ofs = 0x2F2F2F;
    spider_spawn_fx(work, 0x13, 1);
    for (i = 0; i < 4U; i++) {
        spider_spawn_fx(work, 0x13, 2);
    }
}

void spider_die_explosive_burn(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    s32 part_idx;
    s32 fx_id;
    u32 idx;
    SpiderPart *p;

    if (actor->routine.b.b2 == 0) {
        if (actor->sub.dying_stage == 0) {
            fx_id = 4;
            if (actor->water_y != 0) {
                fx_id = 5;
            }
            spider_spawn_fx((SpiderFxWork *)actor, 0, fx_id);
            idx = 0;
            do {
                part_idx = (actor_rand_u8() & 0xF) + 3;
                p = &actor->parts_ptr[part_idx];
                if ((p->be_flg & 0x4B) == 1) {
                    spider_spawn_fx((SpiderFxWork *)actor, part_idx, fx_id);
                    spider_spawn_fx((SpiderFxWork *)actor, part_idx, 5);
                }
                idx += 1;
            } while (idx < 3U);
        }
    }
    spider_die_abdomen_dispatch(actor, anim_data, anim_work);
}

void spider_die_fire_char(SpiderFireCharWork *work, s32 anim_data, s32 anim_work) {


    u32 i;
    s32 id;
    s32 kind;
    SpiderFireCharPart *p;
    u32 flags;

    if (work->routine_2 == 0) {
        if (work->char_timer == 0) {
            kind = 4;
            if (work->ground_y != 0) {
                kind = 5;
            }
            spider_spawn_fx(work, 0, kind);
            for (i = 0; i < 4; i++) {
                id = (actor_rand_u8() & 0xF) + 3;
                p = work->parts;
                p += id;
                flags = p->flags;
                if ((flags & 1) && (!(((SpiderGameStateCorpseFx *)g_game_state_save_hi)->detach_fx_flg & 8) || !(flags & 0x4A))) {
                    spider_spawn_fx(work, id, kind);
                    spider_spawn_fx(work, id, 5);
                }
            }
            spider_tint_body_parts(work, 0x202F2F);
        }
    }
    spider_die_std_dispatch(work, anim_data, anim_work);
}

void spider_die_acid_dissolve(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    SpiderPart *abdomen;

    if ((actor->routine.b.b2 == 0) && (actor->sub.dying_stage == 0)) {
        abdomen = &actor->parts_ptr[0x13];
        abdomen->be_flg |= 0x10;
        abdomen->dissolve_timer = 0x5A;
        abdomen->dissolve_rot_x = 0;
        abdomen->dissolve_rot_y = 0;
        abdomen->dissolve_scale_x = 0x64;
        abdomen->dissolve_scale_y = 0x64;
        spider_tint_body_parts(actor, 0x101F3F);
        spider_spawn_fx((SpiderFxWork *)actor, 0x13, 7);
        spider_spawn_fx((SpiderFxWork *)actor, 0, 6);
        spider_spawn_fx((SpiderFxWork *)actor, 1, 6);
        actor->sub.acid_dissolve_flg = 1;
    }
    spider_die_std_dispatch(actor, anim_data, anim_work);
}

void spider_die_spark_electrocute(SpiderActor *actor, s32 anim_data, s32 anim_work) {

    if (actor->sub.dying_stage == 0) {
        spider_tint_body_parts(actor, 0x3F3F3F);
        actor->sub.spark_fx_timer = 0x1E;
        spider_spawn_fx((SpiderFxWork *)actor, 0x13, 0xA);
        spider_spawn_fx((SpiderFxWork *)actor, 0, 0xA);
    }
    actor->routine.b.b1 = 2;
    spider_die_std_dispatch(actor, anim_data, anim_work);
}

void spider_state4_noop(void) {

}

void spider_dead_corpse(SpiderCorpseWork *work, s32 anim_data, s32 anim_work) {


    u8 timer;

    if (work->routine_1 == 0) {
        if (skelanim_step_euler_keyframe(work, anim_data, anim_work, 0x200) != 0) {
            work->routine_1 = 1U;
            work->corpse_timer = (u8) ((actor_rand_u8() & 0x1F) + 0x1E);
        }
    } else {
        timer = work->corpse_timer - 1;
        work->corpse_timer = timer;
        if ((timer << 0x18) == 0) {
            work->anim_ctrl = 0x0D000700;
            work->routine_1 = 0U;
        }
    }
    if (work->routine_2 == 0) {
        work->routine_2 = 1U;
        work->surface_type = 2;
        work->action_timer = 0;
    }
    if (work->corpse_flg < 0) {
        spider_update_water_float(work);
    }
    work->be_flg |= 0x04000000;
    if (work->pos_y < ((SpiderGameStateBloodPool *)g_game_state)->pl_pos_y) {
        work->be_flg |= 0x08000000;
    }
}

void spider_update_blood_pool(SpiderBloodPoolWork *work) {

    SpiderBloodPoolCol *sub = work->col_obj_ptr;

    switch (work->surface_type) {
    case SPIDER_BLOOD_CHECK_WATER:
        if (aot_get_water_height_at(work->pos_x, work->pos_z) == 0) {
            work->be_flg &= ~0x400;
            break;
        }
    case SPIDER_BLOOD_HIDE_SHADOW:
        work->be_flg |= 0x400;
        break;
    case SPIDER_BLOOD_POOL_INIT:
        if (aot_get_water_height_at(work->pos_x, work->pos_z) != 0) {
            break;
        }
        work->surface_type = 3;
        shadow_set_slot_color(sub, 0xBF10BF00);
        work->blood_pool_cnt = 0x5A;
        work->be_flg &= ~0x400;
    case SPIDER_BLOOD_POOL_EXPAND:
        sub->routine_word += 8;
        sub->routine_2 += 8;
        if (--work->blood_pool_cnt == 0) {
            work->surface_type = 4;
        }
        break;
    case SPIDER_BLOOD_POOL_DONE:
        break;
    }
}

void spider_update_water_float(SpiderWaterFloatWork *work) {
    SpiderWaterFloatSub *sub = &work->sub;
    s16 h;

    if (sub->float_step != 0) {
        h = work->ground_y;
        if (h == 0) {
            sub->bob_phase = 1;
            sub->float_dir = 0;
            work->pos_y = work->surface_base_y;
            return;
        }
        switch (sub->float_step) {
        case SPIDER_FLOAT_SPLASH_INIT:
            sub->float_step = 2;
            work->spd_y = 140;
            sub->pos_y = 0;
        case SPIDER_FLOAT_SINK_RISE:
            sub->pos_y += work->spd_y;
            {
                s32 y = sub->pos_y + 70;
                work->pos_y = work->ground_y + y;
            }
            work->spd_y -= 15;
            if (work->spd_y <= 0) {
                if (work->spd_y < -70) {
                    work->spd_y = -70;
                }
                if (work->pos_y <= work->ground_y) {
                    work->pos_y = work->ground_y;
                    sub->float_step = 3;
                }
            } else {
                if (work->pos_y >= work->surface_base_y) {
                    work->pos_y = work->surface_base_y;
                    work->spd_y = 0;
                }
            }
            break;
        case SPIDER_FLOAT_BOB_LOOP:
            {
                s32 y = k_spider_water_bob_offsets[(work->action_timer++ & 0x3F) >> 3] + 70;
                work->pos_y = h + y;
            }
            break;
        }
    }
}

void spider_calc_leg_stride(SpiderLegStrideWork *work, s8 side_idx) {


    MATRIX m;
    MATRIX *m0;
    SpiderLegStridePart *p;
    s16 dx;
    s16 dz;
    u8 a;

    m0 = &work->mat;
    p = work->parts;
    gte_rot_matrix_yxz(&work->rot_x, m0);
    gte_comp_matrix_asm(m0, &p->mat, &m);
    a = side_idx;
    p = &p[(a << 3) + 4];
    if ((work->severed_leg_mask >> (u8)(side_idx << 2)) & 1) {
        work->spd_x = 0;
        return;
    }
    gte_comp_matrix_asm(&m, &(p - 1)->mat, &m);
    gte_comp_matrix_asm(&m, &p->mat, &m);
    dx = (s16)m.t[0] - p->world_tx_lo;
    dz = (s16)m.t[2] - p->world_tz_lo;
    work->spd_x = gte_sqrt_u32(dx * dx + dz * dz);
}

s32 spider_angle_diff_to_target(void *actor, s16 max_step) {

    SpiderActor *target;
    s32 ret;

    if (((SpiderActor *)actor)->sub.target_is_partner != 0) {
        target = (SpiderActor *)((SpiderGameStateAngle *)g_game_state)->cur_target_ptr;
    } else {
        target = (SpiderActor *)g_player_actor;
    }
    if (((SpiderActor *)actor)->sub.surface_mode != 0) {
        ret = actor_calc_turn_step_xz(actor,
            ((SpiderActor *)actor)->pos.w.x - (target->pos.w.x - ((SpiderActor *)actor)->pos.w.x),
            ((SpiderActor *)actor)->pos.w.z - (target->pos.w.z - ((SpiderActor *)actor)->pos.w.z),
            max_step);
    } else {
        ret = actor_calc_turn_step_xz(actor,
            target->pos.w.x,
            target->pos.w.z,
            max_step);
    }
    return ret;
}

s32 spider_find_adjacent_wall(SpiderWallNavWork *work) {

    SpiderWallHitObj **p;
    SpiderWallNavSub *s;
    s32 r;
    s32 ry;

    p = (SpiderWallHitObj **)g_sca_hit_list;
    s = &work->sub;
    while (*p != NULL) {
        r = sca_get_box_edge_dir(&work->pos_x, *p);
        s->cur_wall_hit = *p++;
        s->wall_dir_yaw = r << 10;
        ry = (work->rot_y + 0x200) & 0xC00;
        if (s->wall_dir_yaw == ry && s->cur_wall_hit->wall_height_limit >= (u32)(-work->pos_y / 1800)) {
            return (u16)r + 1;
        }
    }
    return 0;
}

void spider_rotate_on_wall(void *actor, s32 angle_step) {
    s16 signed_step = angle_step;
    SpiderAiSub *sub = &((SpiderActor *)actor)->sub;
    u8 wall_dir = sub->wall_dir_idx;
    if (wall_dir & 1) {
        ((SpiderActor *)actor)->rot_y += angle_step;
    } else {
        if (!(wall_dir & 2)) {
            signed_step = -angle_step;
        }
        ((SpiderActor *)actor)->rot_x += signed_step;
    }
    sub->surface_timer += signed_step;
}

void spider_move_along_surface(void *actor, s32 rot_x_ofs, s32 rot_y_ofs, s32 rot_z_ofs) {

    SVECTOR sv;
    MATRIX mat;

    sv.vx = ((SpiderActor *)actor)->rot_x + rot_x_ofs;
    sv.vy = ((SpiderActor *)actor)->rot_y + rot_y_ofs;
    sv.vz = ((SpiderActor *)actor)->rot_z + rot_z_ofs;
    gte_rot_matrix_yxz(&sv, &mat);
    gte_apply_matrix_sv_asm(&mat, &((SpiderActor *)actor)->spd, &sv);
    ((SpiderActor *)actor)->pos.w.x += sv.vx;
    ((SpiderActor *)actor)->pos.w.y += sv.vy;
    ((SpiderActor *)actor)->pos.w.z += sv.vz;
}

s32 spider_check_wall_margin(void *actor, s16 dir_angle) {

    s32 wall_hit;
    u8 wall_dir;

    wall_dir = ((SpiderActor *)actor)->sub.wall_dir_idx;
    wall_hit = ((SpiderActor *)actor)->sub.cur_wall_hit;
    if (wall_dir & 1) {
        dir_angle -= 0x400;
        if ((s16)(dir_angle + (wall_dir << 0xA)) == 0x400) {
            return sca_get_box_side_coord(2, wall_hit) + 0x9C4 > ((SpiderActor *)actor)->pos.w.x;
        } else {
            return sca_get_box_side_coord(0, wall_hit) - 0x9C4 < ((SpiderActor *)actor)->pos.w.x;
        }
    } else {
        if (dir_angle == 0x400) {
            return sca_get_box_side_coord(3, wall_hit) - 0x9C4 < ((SpiderActor *)actor)->pos.w.z;
        } else {
            return sca_get_box_side_coord(1, wall_hit) + 0x9C4 > ((SpiderActor *)actor)->pos.w.z;
        }
    }
}

s32 spider_check_target_near_wall(SpiderWallNearWork *work, s32 wall_hit, s32 wall_dir) {

    SpiderTargetPos *target;
    s32 val;

    if (work->wall_edge_flg != 0) {
        target = ((SpiderGameStateWallTarget *)g_game_state)->cur_target_ptr;
    } else {
        target = (SpiderTargetPos *)g_player_actor;
    }
    val = sca_get_box_side_coord((s16)wall_dir);
    if (wall_dir & 1) {
        s32 d = target->pos_z - val;
        if (d < 0) {
            d = -d;
        }
        if (d < 0xBB8) {
            return 1;
        }
    } else {
        s32 d = target->pos_x - val;
        if (d < 0) {
            d = -d;
        }
        if (d < 0xBB8) {
            return 1;
        }
    }
    return 0;
}

s32 spider_check_other_wall_hit(SpiderWallActor *actor, s16 check_radius) {

    SpiderWallHit **p;
    if (sca_check_actor_collision(&actor->pos_x, check_radius, 1 << actor->floor_mask_idx, 0x400) != 0) {
        for (p = (SpiderWallHit **)g_sca_hit_list; *p != NULL; p++) {
            if (*p != actor->cur_wall_hit) {
                if ((*p)->height_limit >= (u32)(-actor->pos_y / 1800)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

s16 spider_wall_angle_diff_to_target(SpiderWallAngleWork *work, s16 max_step) {

    SpiderTargetPos *target;
    u16 s64, s66, s68;
    s16 ret;

    if (work->wall_edge_flg != 0) {
        target = ((SpiderGameStateWallTarget *)g_game_state)->cur_target_ptr;
    } else {
        target = (SpiderTargetPos *)g_player_actor;
    }
    s64 = work->rot_x;
    s68 = work->rot_z;
    s66 = work->rot_y;
    work->rot_x = 0;
    work->rot_z = 0;
    work->rot_y = (work->wall_dir_idx << 10) & 0xFFF;
    ret = actor_calc_turn_step_xz(work, target->pos_x, target->pos_z, max_step);
    work->rot_x = s64;
    work->rot_y = s66;
    work->rot_z = s68;
    return ret;
}

void spider_spawn_fx(SpiderFxWork *work, u8 part_idx, u8 fx_id) {


    SpiderFxSvec fx_pos;
    SpiderFxSvec surface_ofs;
    MATRIX rot_mtx;
    s32 dir;
    s32 tmp;
    SpiderFxPart *p;
    SpiderFxDesc *e;
    s32 id;

    e = &k_spider_fx_desc_tbl[fx_id & 0x7F];
    tmp = actor_atan2_xz(work->pos_x_lo, work->pos_z_lo, work->pos_x_lo, work->pos_z_lo);
    p = work->parts_ptr;
    p += part_idx;
    dir = (s16)tmp;
    id = e->be_flg & 0x7F;
    if (e->be_flg & 0x80) {
        fx_pos.vx = 0;
        fx_pos.vy = -100;
        fx_pos.vz = 0;
        esp_spawn_basic((id << 24) | (e->fx_part_idx << 16) | e->routine_word, dir, &p->xform.mat, &fx_pos);
    } else {
        fx_pos.vx = 0;
        fx_pos.vy = dir;
        fx_pos.vz = 0;
        gte_rot_matrix_yxz(&fx_pos, &rot_mtx);
        surface_ofs.vz = 0;
        surface_ofs.vy = 0;
        surface_ofs.vx = 0;
        switch ((s32)work->spider_ai_state) {
        case SPIDER_SURFACE_CEILING:
            surface_ofs.vy = 0x320;
            break;
        case SPIDER_SURFACE_WALL:
        case SPIDER_SURFACE_WALL_AMBUSH:
            surface_ofs.vx = 0x190;
            break;
        }
        gte_apply_matrix_sv_asm(&rot_mtx, &surface_ofs, &fx_pos);
        fx_pos.vx += p->xform.pos.tx_lo;
        fx_pos.vy += p->xform.pos.ty_lo;
        fx_pos.vz += p->xform.pos.tz_lo;
        if (fx_id & 0x80) {
            fx_pos.vy = work->ground_y;
        }
        esp_spawn_basic((id << 24) | (e->fx_part_idx << 16) | e->routine_word, dir, &k_gte_identity_mtx, &fx_pos);
    }
}

void spider_spawn_poison_spit(SpiderSpitWork *work, s32 spit_type, s16 yaw) {

    SpiderSpitSvec v1;
    SpiderSpitSvec v2;
    MATRIX mat;
    SpiderSpitPart *p;

    p = work->parts_ptr;
    sca_query_floor_ceil_y(work->pos_x, 0x64, 0x400, 0);
    if (!(spit_type & 0x80)) {
        v1.x = 0x3E8;
        v1.y = 0;
        v1.z = -0x64;
        esp_spawn_basic((spit_type << 16) | 0x1D001000, yaw, p->world_mtx, &v1);
    } else {
        v1.x = work->rot_x;
        v1.y = work->rot_y;
        v1.z = work->rot_z;
        gte_rot_matrix_yxz(&v1, &mat);
        v2.x = 0x3E8;
        v2.y = 0;
        v2.z = -0x64;
        gte_apply_matrix_sv_asm(&mat, &v2, &v1);
        v1.x += p->world_tx_lo;
        v1.y += p->world_ty_lo;
        v1.z += p->world_tz_lo;
        esp_spawn_basic(((spit_type & 0x7F) << 16) | 0x1D001000, yaw, &k_gte_identity_mtx, &v1);
    }
}

s32 spider_apply_melee_hit(void *actor, s32 is_partner, s32 max_xz_dist) {

    SpiderActor *target;
    s32 hit_ok;
    s32 target_dist;
    s32 dmg_res;

    if (is_partner != 0) {
        target = (SpiderActor *)((SpiderGameStateSpit *)g_game_state)->cur_target_ptr;
        target_dist = ((SpiderActor *)actor)->dist_partner.w & 0x3FFFFFFF;
    } else {
        target = (SpiderActor *)g_player_actor;
        target_dist = ((SpiderActor *)actor)->dist_player.w;
    }
    hit_ok = 0;
    if (target_dist < max_xz_dist) {
        hit_ok = 0;
        if (!(target->col_flags & 0x80)) {
            if (is_partner != 0) {
                dmg_res = partner_ai_apply_damage(actor, 0x14, 0);
            } else {
                dmg_res = pl_apply_damage(0x14, 0);
            }
            if (dmg_res != 2) {
                spider_set_target_damage_state(is_partner, actor_same_facing_hemi(actor, target) & 0xFF);
                return 1;
            }
            spider_set_target_death_state(is_partner);
            return 1;
        }
    }
    return hit_ok;
}

s32 spider_check_melee_targets(SpiderPosActor *actor, s32 max_xz_dist, s32 max_y_diff) {


    s32 pl_dy;
    s32 partner_dy;

    pl_dy = actor->pos_y - ((SpiderGameStateMelee *)g_game_state)->pl_pos_y;
    if (pl_dy < 0) {
        pl_dy = -pl_dy;
    }
    if ((pl_dy < max_y_diff) && (spider_apply_melee_hit(actor, 0, max_xz_dist) != 0)) {
        sndmgr_queue_actor_sfx(1, actor);
        pad_rumble_add_small(2, 0);
        pad_rumble_add_large(8, 0xC8, 0);
        return 1;
    }
    if (((SpiderGameStateMelee *)g_game_state)->game_status_flg & 0x10000000) {
        partner_dy = actor->pos_y - ((SpiderGameStateMelee *)g_game_state)->cur_target_ptr->pos_y;
        if (partner_dy < 0) {
            partner_dy = -partner_dy;
        }
        if ((partner_dy < max_y_diff) && (spider_apply_melee_hit(actor, 1, max_xz_dist) != 0)) {
            sndmgr_queue_actor_sfx(1, actor);
            return 1;
        }
        return 0;
    }
    return 0;
}

s32 spider_sever_random_leg(SpiderSeverLegWork *work) {

    s32 leg_ofs;
    s32 leg_idx;
    s32 part_flags;
    u32 end_part_idx;
    u32 start_part_idx;
    u32 part_idx;
    u8 b8;
    u8 *leg_state;
    SpiderSeverLegPart *leg_part;

    leg_state = work->leg_state_a;
    if (leg_state[0x24] != 0xE) {
        leg_idx = actor_rand_u8() & 7;
        if (leg_state[9] >= 3U) {
            b8 = leg_state[8];
            if (!(((s32) b8 >> leg_idx) & 1)) {
                leg_ofs = leg_idx * 2;
                start_part_idx = leg_ofs + 3;
                end_part_idx = leg_ofs + 4;
                leg_state[8] = b8 | (1 << leg_idx);
                leg_state[9] -= 1;
                for (part_idx = start_part_idx; part_idx <= end_part_idx; ) {
                    u16 ang;
                    leg_part = &work->parts_ptr[part_idx];
                    part_flags = leg_part->be_flg;
                    if (((SpiderGameStateSeverFx *)g_game_state_save_hi)->detach_fx_flg & 8) {
                        part_flags |= 0x4A;
                    }
                    leg_part->be_flg = part_flags;
                    ang = work->rot_y;
                    part_idx++;
                    leg_part->ang_vel_y = 0;
                    leg_part->cur_rot_z = 0x258;
                    leg_part->cur_rot_y = -0x78;
                    leg_part->ang_vel_x = 0xA;
                    leg_part->gravity_y = -0x64;
                    leg_part->part_world_ofs = 0x2F2F2F;
                    leg_part->cur_rot_x = ang + 0x800;
                }
                spider_spawn_fx(work, start_part_idx, 1);
                return 0;
            }
        }
        spider_spawn_fx(work, 0x13U, 1);
        return 1;
    }
    return 1;
}

void spider_spawn_spiderlings(SpiderSpawnBabyWork *work, u16 status_flags, u8 count) {

    SpiderSpawnBabyWork *em;
    u32 n;

    if (work->baby_cnt == 14) {
        return;
    }
    n = em_util_find_active_by_type(work, 0, 38, 0);
    if (n + count >= 18) {
        if ((count = 17 - n) == 0) {
            return;
        }
    }
    while (count--) {
        em = em_mgr_spawn_enemy(38);
        if (em == NULL) {
            break;
        }
        em->status_flg = status_flags | (work->ground_y != 0);
        em->pos_x = work->pos_x;
        em->pos_y = work->pos_y;
        em->pos_z = work->pos_z;
        if (work->spider_ai_state < 2) {
            em->rot_y = (actor_rand_u8() & 0xFF) << 4;
        } else {
            s32 r = (actor_rand_u8() & 0xFF) << 2;
            s32 base = (work->wall_dir_idx << 10) - 0x200;
            em->rot_y = base + r;
        }
        em->baby_spawn_param = 1;
        em->col_box = ((SpiderBabyInitPreset *)k_spider_surface_hitbox_tbl)->part_world_ofs;
    }
}

void spider_set_target_damage_state(s32 is_partner, s32 hit_dir) {

    SpiderActor *p;
    if (is_partner != 0) {
        p = (SpiderActor *)((SpiderGameStateBabyTarget *)g_game_state)->cur_target_ptr;
    } else {
        p = (SpiderActor *)g_player_actor;
    }
    p->routine.b.b0 = 2;
    p->routine.b.b1 = hit_dir + 2;
    p->routine.b.b2 = 0;
    p->routine.b.b3 = 0;
    p->col_flags |= 0x80;
}

void spider_set_target_death_state(s32 is_partner) {

    SpiderActor *target;

    if (is_partner != 0) {
        target = (SpiderActor *)((SpiderGameStateSpit *)g_game_state)->cur_target_ptr;
    } else {
        target = (SpiderActor *)g_player_actor;
    }
    target->routine.b.b0 = 3;
    target->routine.b.b1 = 0;
    target->routine.b.b2 = 0;
    target->routine.b.b3 = 0;
}

s32 *spider_select_target(SpiderActor *actor) {

    s32 *target;
    s32 partner_dist;

    target = (void *)g_player_actor;
    actor->sub.target_is_partner = 0;
    if (((SpiderGameStateSelectTgt *)g_game_state)->game_status_flg & 0x10000000) {
        partner_dist = actor->dist_partner.w;
        if (((partner_dist & 0xC0000000) == 0x40000000) && ((u32)(partner_dist & 0x3FFFFFFF) < actor->dist_player.w)) {
            target = ((SpiderGameStateSelectTgt *)g_game_state)->cur_target_ptr;
            actor->sub.target_is_partner = 1;
        }
    }
    return target;
}

void spider_play_footstep_se(void *actor) {

    s32 sfx_id;

    if (*((SpiderActor *)actor)->keyframe_flg_ptr & 0x100000) {
        sfx_id = 0xA;
        if (((SpiderActor *)actor)->water_y == 0) {
            sfx_id = k_spider_footstep_se_tbl[((SpiderActor *)actor)->sub.footstep_se_idx];
        }
        sndmgr_queue_actor_sfx(sfx_id, actor);
        ((SpiderActor *)actor)->sub.footstep_se_idx = (((SpiderActor *)actor)->sub.footstep_se_idx + 1) % 3;
    }
}

void spider_tint_body_parts(void *actor, s32 tint_rgb) {
    u32 i;

    i = 0;
    do {
        SpiderPart *p = ((SpiderActor *)actor)->parts_ptr;
        p += i;
        i += 1;
        p->tint_color = tint_rgb;
    } while (i < 0x14U);
}

s32 spider_check_surface_landing(void *actor, s32 y_check_ofs, s32 floor_y_ofs, s32 water_y_ofs) {
    s16 water_y = ((SpiderActor *)actor)->water_y;
    s16 ground_y = ((SpiderActor *)actor)->surface_base_y;
    if (water_y < ground_y) {
        if ((((SpiderActor *)actor)->pos.w.y + y_check_ofs) >= water_y) {
            ((SpiderActor *)actor)->pos.w.y = water_y + water_y_ofs;
            ((SpiderActor *)actor)->sub.corpse_water_flg = -1;
            return -1;
        }
    } else {
        if ((((SpiderActor *)actor)->pos.w.y + y_check_ofs) >= ground_y) {
            goto ret1;
        }
    }
    return 0;
ret1:
    ((SpiderActor *)actor)->pos.w.y = ground_y + floor_y_ofs;
    ((SpiderActor *)actor)->sub.corpse_water_flg = 1;
    return 1;
}

void spider_update_spark_fx(SpiderActor *actor) {

    u32 idx;
    u8 part_idx;
    SpiderPart *p;

    if (actor->sub.spark_fx_timer != 0) {
        if ((--actor->sub.spark_fx_timer) & 1) {
            for (idx = 0; idx < 3U; idx++) {
                part_idx = k_spider_spark_part_ids[actor_rand_u8() & 7];
                p = &actor->parts_ptr[part_idx];
                if ((p->be_flg & 0x4B) == 1) {
                    spider_spawn_fx((SpiderFxWork *)actor, part_idx, 9);
                }
            }
        }
    }
}

void spider_set_height_aim_flags(SpiderActor *actor) {

    SpiderActor *p = (SpiderActor *)g_player_actor;
    s32 diff;

    actor->be_flg &= 0xE3FFFFFF;
    switch (actor->sub.surface_mode) {
    case SPIDER_SURFACE_FLOOR:
        actor->be_flg |= 0x0C000000;
        break;
    case SPIDER_SURFACE_CEILING:
        actor->be_flg |= 0x10000000;
        break;
    case SPIDER_SURFACE_WALL:
    case SPIDER_SURFACE_WALL_AMBUSH:
        diff = p->pos.w.y - actor->pos.w.y;
        if (diff > 0x1068) {
            actor->be_flg |= 0x10000000;
        } else {
            actor->be_flg |= 0x18000000;
            if (diff < 0x834) {
                actor->be_flg |= 0x04000000;
            }
        }
        break;
    }
}
