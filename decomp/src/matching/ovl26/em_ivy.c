/* Merged Pure-C TU: ovl26/ovl26_mod_01 (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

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
        void *grab_cb_normal;
        u8 pad314[0x28];
        void *grab_cb_poison;
        u8 pad340[0xD0];
        void *death_cb_normal;
        u8 pad414[0x28];
        void *death_cb_poison;
        u8 pad440[0x15FC];
        u32 system_flg;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[0x130];
    s16 sway_ofs_x;
    s16 sway_ofs_y;
    s16 sway_step_x;
    s16 sway_step_y;
    s16 sway_amp;
    s16 sway_phase;
} IvyInitPart;
typedef struct {
    u8 target_idx;
    s8 partner_found;
    u8 pad02[9];
    s8 walk_timer;
    u8 pad0C[2];
    u8 tendril_mask;
    u8 pad0F[1];
    s16 half_hp;
    u8 pad12[0xA];
    void *partner_actor;
} IvyInitSub;
typedef struct {
    u32 be_flg;
    s32 routine_word;
    u8 enemy_type;
    u8 pad09[0x123];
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
    u8 pad1F4[0x40];
    u8 *parts;
    u8 pad238[0x18];
    u8 *target_actor;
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
    IvyInitWork *owner;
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
    IvyIdleWork *partner_actor;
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
    IvyWalkWork *partner_actor;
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
    IvyWalkTransWork *partner_actor;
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
    u8 *partner_actor;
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
    s32 *partner_actor;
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
    IvyRotateUnstuckWork *partner_actor;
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
    u32 *step_tbl_ptr;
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
    IvyWhipSwingWork *partner_actor;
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
    s32 routine_word;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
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
    void *grapple_actor;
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
    IvyDecapPart *parts;
} IvyDecapPlayer;
typedef struct {
    u8 pad00[7];
    u8 routine_3;
    u8 pad08[0x1E0];
    s32 anim_state;
    u8 pad1EC[0x28];
    u32 *step_tbl_ptr;
    u8 pad218[0xA0];
    s8 petal_mode;
    u8 pad2B9[1];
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
    s32 routine_word;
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
    void *partner_actor;
} IvyCeilingGameState;
typedef struct IvyGrabCatchWork IvyGrabCatchWork;
struct IvyGrabCatchWork {
    u32 be_flg;
    s32 routine_word;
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
    IvyGrabCatchWork *grapple_actor;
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
    u8 *parts;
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
    s32 routine_word;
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
typedef struct { u8 pad0[0x19A5C]; s32 status_flg; u8 pad1[0x2DC]; void *partner_actor; } IvySelectTargetGameState;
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
    IvyHitTargetPart *parts;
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
typedef struct { u8 pad0[0x1A5C]; s32 status_flg; u8 pad1[0x1D3C - 0x1A60]; s32 *partner_actor; } IvyWhipHitGameStateHi;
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
    void *partner_actor;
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
    u8 pad0[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x200];
    u8 *parts;
    u8 pad238[0x7C];
    u8 target_partner;
} IvySpawnEspWork;
typedef struct {
    u8 pad[0x19D3C];
    IvySpawnEspWork *partner_actor;
} IvySpawnEspGameState;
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
    IvyGrabPosPart *parts;
    u8 pad3[0x25];
    u8 head_part_idx;
    u8 pad4[0x6F];
    u8 facing_flipped;
} IvyGrabPosWork;
typedef struct {
    s16 m[3][3];
    s16 pad;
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
    IvyPartDistPart *parts;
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
typedef struct {
    u8 pad[0x1828C];
    IvyCollEntity **enemy_list_end;
} IvyCollGameState;

extern u8 k_ivy_fx_part_id_tbl[];
extern void (*k_ivy_main_state_tbl[])(IvyUpdateWork *, s32, s32);
extern u16 k_ivy_normal_hp_tbl[];
extern u16 k_ivy_easy_hp_tbl[];
extern IvyTendrilSpawnDef k_ivy_tendril_spawn_defs[];
extern u8 k_ivy_tendril_spawn_presets[][4];
extern u8 k_ivy_init_substate_tbl[];
extern s32 k_ivy_move_state_tbl;
extern u8 k_ivy_attack_cooldown_tbl[];
extern s32 k_ivy_whip_attack_tbl;
extern s32 k_ivy_spit_acid_tbl;
extern u8 k_ivy_spit_cooldown_tbl[];
extern s32 k_ivy_decapitate_tbl;
extern void (*k_ivy_ceiling_ambush_tbl[])(void *, s32, s32);
extern s32 k_ivy_grab_attack_tbl;
extern s32 k_ivy_vent_emerge_tbl;
extern void (*k_ivy_damage_weapon_tbl[])(void *);
extern u8 k_ivy_gunshot_fx_part_tbl[];
extern void (*k_ivy_death_weapon_tbl[])(void *, s32, s32);
extern IvyGoreSaveHi g_game_state_save_hi;
extern s32 k_ivy_pl_grab_tbl;
extern s32 k_ivy_pl_death_tbl;
extern s32 k_ivy_petal_bloom_tbl;
extern IvyWhipHitGameStateHi g_game_state_hi;
extern u16 k_ivy_whip_hit_part_tbl[];
extern s32 k_gte_identity_mtx;
extern IvyEspDefEntry k_ivy_esp_def_tbl[];
extern IvyCollEntity *g_enemy_ptr_list[];

extern void col_resolve_actor_all(IvyUpdateWork *);
extern void col_check_actor_bg(IvyUpdateWork *, s32);
extern u8 *em_mgr_spawn_enemy();
extern s32 shadow_alloc_slot();
extern s32 em_util_find_active_by_type();
extern s32 bitflag_test();
extern s32 ik_update_head_yaw_only();
extern void blk_path_update_enemy_route(IvyWalkWork *, s32 *, s32, s32);
extern s32 actor_apply_local_vel_yz();
extern s32 actor_check_struggle_input(void);
extern s32 actor_set_defeated_flag();
extern f32 sndmgr_queue_sfx_3d();
extern s32 actor_apply_grapple_offset();
extern s32 shadow_set_slot_color();
extern s32 actor_within_xz_dist(void *, void *, s32);
extern s32 partner_ai_apply_damage(IvyHitTargetWork *, u8, s32);
extern s32 gte_rot_matrix_yxz();
extern s32 sca_check_actor_collision();
extern s32 gte_comp_matrix_asm();
extern s32 gte_apply_matrix_sv_asm();
extern void col_actor_vs_actor(IvyCollEntity *, IvyCollEntity *);
extern void col_update_actor_cylinders(IvyCollEntity *, void *);
void ivy_check_burn_death(void *arg0);
void ivy_walk_check_transitions(IvyWalkTransWork *arg0);
void ivy_select_attack(void *arg0);
void ivy_turn_step(IvyTurnStepWork *arg0, s32 arg1, s32 arg2);
void ivy_finish_turn_flip(void *arg0);
void ivy_turn_pivot(void *arg0, s32 arg1, s32 arg2);
void ivy_whip_finish(void *arg0);
void ivy_spit_finish(void *arg0, s32 arg1, s32 arg2);
void ivy_die_start(void *arg0, s32 arg1, s32 arg2);
void ivy_die_fall(void *arg0, s32 arg1, s32 arg2);
void ivy_die_dismember_start(void *arg0, s32 arg1, s32 arg2);
void ivy_fade_part_tint(void *arg0);
void ivy_player_grab_update(void *arg0);
void ivy_player_death_update(void *arg0);
void ivy_expand_blood_pool(void *arg0);
void ivy_update_petal_bloom(void *arg0);
void *ivy_select_target(IvySelectTargetWork *arg0);
s32 ivy_check_whip_hit(s32 arg0);
s32 ivy_apply_hit_stagger(s32 arg0, u8 arg1);
void ivy_apply_kill(void *arg0);
void ivy_apply_petal_rotations(void *arg0);
s32 ivy_check_half_hp_bloom(void *arg0);
s32 ivy_trigger_tendril_lash(void *arg0);
void ivy_spawn_esp(IvySpawnEspWork *arg0, u8 arg1, u8 arg2);
s32 ivy_check_part_wall_hit(void *arg0, s32 arg1, s32 arg2);
s16 ivy_direction_check(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void ivy_update_part_matrices(void *arg0);
void ivy_position_grabbed_player(IvyGrabPosWork *arg0, IvyGrabPosWork *arg1, s32 arg2);
s16 ivy_check_part_to_player(IvyPartDistWork *arg0, u32 arg1, s16 arg2, s32 *arg3);
void ivy_check_entity_collision(IvyCollEntity *arg0);

void ivy_update(IvyUpdateWork *arg0) {
    extern s32 actor_rand_u8(void);
    extern IvyUpdateGameState g_game_state;

    if (g_game_state.stop_flg & 0x20000000) {
        return;
    }
    if (arg0->atk_cooldown_a != 0) {
        arg0->atk_cooldown_a = 0;
        arg0->spit_cooldown = 0;
    }
    if (arg0->invuln_flags & 0x7F) {
        arg0->invuln_flags--;
    }
    if (arg0->sfx_cooldown != 0) {
        arg0->sfx_cooldown--;
    }
    k_ivy_main_state_tbl[arg0->routine_0](arg0, arg0->anim_bank_a, arg0->anim_bank_b);
    if (arg0->lash_timer != 0) {
        arg0->lash_timer--;
        ivy_spawn_esp(arg0, k_ivy_fx_part_id_tbl[actor_rand_u8() & 0xF], 9);
    }
    if (arg0->bloom_state != 0) {
        ivy_check_entity_collision(arg0);
    } else {
        col_resolve_actor_all(arg0);
    }
    col_check_actor_bg(arg0, 0x400);
    ivy_update_part_matrices(arg0);
    if (arg0->pos_x == arg0->prev_pos_x && arg0->pos_z == arg0->prev_pos_z) {
        arg0->turn_cooldown++;
    } else {
        arg0->turn_cooldown = 0;
    }
}

void ivy_init(IvyInitWork *arg0, s32 arg1, s32 arg2) {
    extern u8 g_common_flags;

    extern u32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe();
    extern GameState g_game_state;

    IvyInitSub *s4 = &arg0->ai_extra.sub;
    u8 i;
    s32 pen;
    IvyInitPart *p;
    u8 *tbl;
    s32 rnd;

    {
        u32 b = k_ivy_init_substate_tbl[arg0->attr_flags & 0xF];
        arg0->damage_c = 0;
        arg0->damage_b = 0;
        arg0->damage_a = 0;
        arg0->routine_word = (b << 16) + 0x01000000;
    }
    for (i = 0; i < 12; i++) {
        arg0->ai_extra.words[i] = 0;
    }
    arg0->vel_x = 0;
    arg0->vel_y = 0;
    arg0->vel_z = 0;
    if (g_game_state.s18000.system_flg & 0x20) {
        pen = 0x14;
        arg0->hp = k_ivy_easy_hp_tbl[actor_rand_u8() & 0xF];
    } else {
        pen = 0x32;
        arg0->hp = k_ivy_normal_hp_tbl[actor_rand_u8() & 0xF];
    }
    arg0->hp += actor_rand_u8() & 3;
    if (bitflag_test(&g_common_flags, 0xA4) != 0) {
        arg0->hp -= pen;
    }
    arg0->hp_thresh_c = 0xD;
    arg0->hp_thresh_b = 0xD;
    arg0->hp_thresh_a = 0xD;
    s4->half_hp = (s16)arg0->hp >> 1;
    if (((u32)arg0 << 1) & 1U) { arg0->vel_x = i; }
    arg0->target_actor = &g_common_flags - 0x7BB0;
    arg0->head_part_idx = 9;
    i = 0;
    arg0->move_flags = 0;
    p = (IvyInitPart *)(arg0->parts + 0xD38);
    arg0->be_flg |= 0x0C000000;
    p->sway_step_x = 0xC;
    p->sway_amp = 0x200;
    p->sway_ofs_x = 0;
    p->sway_ofs_y = 0;
    p->sway_step_y = 0;
    p->sway_phase = 0;
    arg0->detect_mode = 1;
    arg0->col_ofs_x = 0x320;
    arg0->col_ofs_z = -0x5DC;
    arg0->col_rad = 0x2BC;
    arg0->col_height = 0x258;
    arg0->col_ofs_y = 0;
    arg0->col_depth = 0x5DC;
    arg0->col_w = 0x320;
    arg0->col_h = 0x320;
    arg0->detect_range = 0x320;
    while (i < 26) {
        p = (IvyInitPart *)((u32)arg0->parts + (u32)(i * 0x178));
        *(u32 *)p |= 0x8000;
        i++;
    }
    s4->partner_found = em_util_find_active_by_type(arg0, &s4->partner_actor, 0x2E, 1);
    do { do { s4->walk_timer = 0x5A; } while (0); } while (0);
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
            s32 attr_bit = arg0->attr_flags & 0x10;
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
        t = (IvyTendrilSpawnDef *)((u32)(*tbl++ * sizeof(IvyTendrilSpawnDef)) + (u32)tbase);
        sub = (IvyTendrilActor *)em_mgr_spawn_enemy(0x2F);
        if (sub != 0) {
            s32 idx = i;
            s32 bit = 1;
            sub->spawn_id = t->spawn_ofs + 1;
            sub->preset_type = t->preset_type;
            sub->param_a = t->param_a;
            sub->param_b = t->param_b;
            sub->param_c = t->param_c;
            sub->owner = arg0;
            sub->floor_id = arg0->floor_id;
            sub->is_primary = (idx == rnd);
            sub->slot_idx = i;
            if ((((u32)sub) << 1) & 1U) {
                bit = 0;
            }
            s4->tendril_mask |= bit << idx;
            shadow_alloc_slot(&sub->shadow_slot, 0, 0x320190, 0, &sub->pos_x);
        }
        do { i++; } while (0);
    } while (1);
    }
    arg0->attr_flags &= 0xFF0F;
    if (arg0->enemy_type == 0x2E) {
        g_game_state.s18000.grab_cb_normal = ivy_player_grab_update;
        g_game_state.s18000.death_cb_normal = ivy_player_death_update;
    } else {
        g_game_state.s18000.grab_cb_poison = ivy_player_grab_update;
        g_game_state.s18000.death_cb_poison = ivy_player_death_update;
    }
    switch (arg0->attr_flags) {
    case IVY_SPAWN_CEILING_DIST:
    case IVY_SPAWN_CEILING_EVENT:
        arg0->anim_state = 0x0C5A0000;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        arg0->be_flg |= 0x408;
        arg0->invuln_flags |= 0x80;
        shadow_alloc_slot((u8 *)arg0 + 0x208, 0xFE0C, 0x03840708, 0, arg0->parts + 0xEFC);
        break;
    case IVY_SPAWN_POD_DORMANT:
        arg0->be_flg &= 0xE7FFFFFF;
        shadow_alloc_slot((u8 *)arg0 + 0x208, 0xFD440000, 0x07080384, 0, (u8 *)arg0 + 0x28);
        arg0->col_ofs_x = 0x64;
        arg0->col_ofs_y = -0x12C;
        arg0->col_rad = 0x3E8;
        arg0->col_height = 0x1F4;
        break;
    default:
        arg0->anim_state = 0;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        shadow_alloc_slot((u8 *)arg0 + 0x208, 0xFE70, 0x03E80898, 0, arg0->parts + 0xEFC);
        break;
    }
    arg0->be_flg |= 0x800000;
}

void ivy_move(s32 arg0, s32 arg1, s32 arg2) {
    extern IvyMoveGameState g_game_state;

    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v0_3;
    u8 temp_v0_4;
    u8 temp_v0_5;
    u8 temp_v0_6;
    void *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x2B4;
    temp_v0 = (*(u8 *)((s8 *)(temp_s0) + (8)));
    if (temp_v0 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (8))) = (u8) (temp_v0 - 1);
    }
    temp_v0_2 = (*(u8 *)((s8 *)(temp_s0) + (9)));
    if (temp_v0_2 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (9))) = (u8) (temp_v0_2 - 1);
    }
    temp_v0_3 = (*(u8 *)((s8 *)(temp_s0) + (0xA)));
    if (temp_v0_3 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (0xA))) = (u8) (temp_v0_3 - 1);
    }
    temp_v0_4 = (*(u8 *)((s8 *)(temp_s0) + (0x22)));
    if (temp_v0_4 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (0x22))) = (u8) (temp_v0_4 - 1);
    }
    temp_v0_5 = (*(u8 *)((s8 *)(temp_s0) + (0x23)));
    if (temp_v0_5 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (0x23))) = (u8) (temp_v0_5 - 1);
    }
    temp_v0_6 = (*(u8 *)((s8 *)(temp_s0) + (0x1A)));
    if (temp_v0_6 != 0) {
        (*(u8 *)((s8 *)(temp_s0) + (0x1A))) = (u8) (temp_v0_6 - 1);
    }
    ivy_select_target(arg0);
    ((s32 (*)(s32, s32, s32)) (&k_ivy_move_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    ivy_trigger_tendril_lash(arg0);
    ivy_update_petal_bloom(arg0);
    ik_update_head_yaw_only(arg0, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB)));
    ivy_apply_petal_rotations(arg0);
    (*(u8 *)((s8 *)(arg0) + (0x2CA))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    (*(u8 *)((s8 *)(arg0) + (0x2CB))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
    (*(u8 *)((s8 *)(arg0) + (0x2CC))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
    if ((*(u8 *)((s8 *)(temp_s0) + (1))) != 0) {
        if ((*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_s0) + (0x1C)))) + (0x1F2))) < 0) {
            (*(u8 *)((s8 *)(temp_s0) + (1))) = 0U;
        }
    }
    if ((g_game_state.ivy_global_flg & 0x20) && (g_game_state.player_hp > 0)) {
        g_game_state.ivy_global_flg &= 0xFFDF;
    }
}

void ivy_idle(IvyIdleWork *arg0, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern IvyIdleGameState g_game_state;
    extern IvyIdleWork g_player_actor;

    IvyIdleWork *pl;

    if (arg0->target_partner != 0) {
        pl = g_game_state.partner_actor;
    } else {
        pl = &g_player_actor;
    }
    switch (arg0->routine_sub.b.b0) {
    case IVY_IDLE_INIT:
        if (arg0->attr_flags == 0x6002) {
            if (arg0->ai_timer == 0) {
                return;
            }
            arg0->attr_flags &= 0xFFF;
        }
        arg0->routine_sub.b.b0 = 1;
        arg0->atk_cooldown_a = 1;
        arg0->spit_cooldown = 3;
        arg0->anim_state = ((arg0->facing_flipped * 13) << 24) + 0x3F00;
        arg0->move_flags |= 2;
        g_game_state.ivy_global_flg &= 0xFFBF;
        arg0->bloom_state = 1;
    case IVY_IDLE_WAIT_RANGE:
        if ((arg0->target_partner ? (arg0->dist_to_partner & 0x3FFFFFFF) : arg0->dist_to_player) < 10000) {
            if (pl->hp >= 0) {
                arg0->routine_sub.b.b0 = 2;
                arg0->idle_timer = 30;
                arg0->atk_cooldown_a = 3;
                arg0->spit_cooldown = 3;
                arg0->move_flags &= 0xFD;
            }
        }
        break;
    case IVY_IDLE_ALERT_DELAY:
        if (--arg0->idle_timer == 0) {
            arg0->routine_1 = 1;
            arg0->routine_sub.h = 0;
            arg0->turn_cooldown = 0;
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
    ivy_check_half_hp_bloom(arg0);
    ivy_check_burn_death(arg0);
}

void ivy_check_burn_death(void *arg0) {
    if ((*(u16 *)((s8 *)(arg0) + (0x2D4))) == 0x8000) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2D9))) == 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x030A0000;
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
}

void ivy_walk(IvyWalkWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(IvyWalkWork *, s32);
    extern void actor_extract_anim_root_delta(IvyWalkWork *, s32, s32, s32);

    extern void skelanim_step_euler_keyframe(IvyWalkWork *, s32, s32, s32);
    extern IvyWalkGameState g_game_state;
    extern IvyWalkWork g_player_actor;

    IvyWalkWork *target;
    IvyWalkSub *sub;

    if (arg0->ai_sub.target_partner != 0) {
        target = g_game_state.partner_actor;
    } else {
        target = &g_player_actor;
    }
    sub = &arg0->ai_sub;
    switch (arg0->routine.b.b2) {
    case IVY_WALK_INIT:
        if (arg0->attr_flags == 0x6002) {
            if (arg0->ai_timer == 0) {
                return;
            }
            arg0->attr_flags &= 0xFFF;
        }
        arg0->routine.b.b2 = 1;
        arg0->anim_state = ((arg0->facing_flipped * 0xD + 1) << 24) + 0x3F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        arg0->move_flags &= ~2;
        sub->atk_cooldown_a = 3;
        sub->spit_cooldown = 3;
        g_game_state.ivy_global_flg &= ~0x40;
        arg0->be_flg &= ~4;
        sub->bloom_state = 0;
        arg0->ai_sub.turn_cooldown = 0;
        break;
    case IVY_WALK_ADVANCE:
        blk_path_update_enemy_route(arg0, &target->pos_x, 0, 0);
        arg0->rot_y += ivy_direction_check(arg0, arg0->route_tgt_x, arg0->route_tgt_z, 6);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        actor_apply_local_vel_xz(arg0, 0);
        if (sub->walk_timer == 0) {
            arg0->routine.b.b2 = 2;
        }
        if (sub->turn_cooldown >= 0x79) {
            arg0->routine.b.b1 = 3;
            arg0->routine.h.h2 = 0;
        }
        break;
    case IVY_WALK_PAUSE_START:
        arg0->routine.b.b2 = 3;
        arg0->walk_wait_timer = 0x5A;
    case IVY_WALK_PAUSE_WAIT:
        blk_path_update_enemy_route(arg0, &target->pos_x, 0, 0);
        arg0->rot_y += ivy_direction_check(arg0, arg0->route_tgt_x, arg0->route_tgt_z, 6);
        sub->walk_phase = 0;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        if (--arg0->walk_wait_timer == 0) {
            arg0->routine.b.b2 = 1;
            arg0->ai_sub.turn_cooldown = 0;
        }
        break;
    }
    ivy_walk_check_transitions(arg0);
}

void ivy_walk_check_transitions(IvyWalkTransWork *arg0) {
    extern void actor_trigger_anim_sfx(IvyWalkTransWork *);

    extern s32 actor_calc_turn_step_xz(IvyWalkTransWork *, s32, s32, s32);
    extern IvyWalkTransGameState g_game_state;
    extern IvyWalkTransWork g_player_actor;

    IvyWalkTransWork *target;
    s32 dist;
    s16 r;

    if (arg0->target_partner != 0) {
        target = g_game_state.partner_actor;
    } else {
        target = &g_player_actor;
    }
    if (arg0->target_partner != 0) {
        dist = arg0->dist_to_partner & 0x3FFFFFFF;
    } else {
        dist = arg0->dist_to_player;
    }
    actor_trigger_anim_sfx(arg0);
    arg0->rot_y = (u16)(arg0->rot_y + 0x800) + (arg0->facing_flipped << 11);
    r = actor_calc_turn_step_xz(arg0, target->pos_x, target->pos_z, 0x200);
    arg0->rot_y = (u16)(arg0->rot_y - 0x800) - (arg0->facing_flipped << 11);
    if (dist < 3000 && r == 0 && arg0->turn_dir == 0) {
        arg0->routine_1 = 2;
        arg0->routine_sub = 0;
    }
    if (target->hp < 0) {
        arg0->routine_1 = 0;
        arg0->routine_sub = 0;
    }
    ivy_select_attack(arg0);
    ivy_check_half_hp_bloom(arg0);
    ivy_check_burn_death(arg0);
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
    u8 pad1A[2];
    IvyAttackActor *partner;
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
    IvyPartRotY *parts;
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

void ivy_select_attack(void *arg0_raw) {
    extern void pad_rumble_add_small();
    extern void pad_rumble_add_large();

    extern s16 actor_calc_turn_step_xz();
    extern IvySelectAtkGameState g_game_state;
    extern u8 g_player_actor[];

    IvyAttackActor *arg0 = (IvyAttackActor *)arg0_raw;
    s32 sp10;
    IvyAttackActor *target;
    IvyAttackSub *sub;
    s32 dist;
    s16 ang;
    s16 res;

    target = (arg0->sub.target_idx != 0) ? (IvyAttackActor *)g_game_state.partner_actor : (IvyAttackActor *)g_player_actor;
    sub = &arg0->sub;
    dist = (arg0->sub.target_idx != 0) ? (arg0->partner_dist & 0x3FFFFFFF) : arg0->player_dist;
    if (target->hp < 0) {
        return;
    }
    if (g_game_state.ivy_global_flg & 0x80) {
        sub->grab_cd = 0x1E;
        sub->whip_cd = 0x1E;
        return;
    }
    {
        s16 res0;
        IvyPartRotY *pt = &arg0->parts[arg0->head_part_idx];
        ang = pt->rot_y;
        if (sub->target_idx == 0 && (g_game_state.ivy_global_flg & 0x20) && !(arg0->sub.burn_flags & 0x8000) && sub->flipped == 0) {
            res0 = actor_calc_turn_step_xz(arg0, target->pos_x, target->pos_z, (s16)((arg0->sub.flipped << 11) + 0x100));
            if (dist < 0xA8D && res0 == 0 && target->hp == 0) {
                arg0->ai_state = 6;
                arg0->sub_state = 0;
                target->hp = -1;
                arg0->invuln_flags |= 0x80;
            }
        } else if (sub->has_partner == 0 || sub->partner->sub.flipped != 0 || !(g_game_state.ivy_global_flg & 0x20)) {
            if (sub->grab_cd == 0) {
                s16 r1 = ivy_check_part_to_player(arg0, 0xB, 1, &sp10);
                res = ivy_check_part_to_player(arg0, 0xB, 0x200, &sp10);
                if (sp10 < 0x5DD && res == 0 && ((0x800 - ang) * r1) >= 0 && !(arg0->sub.burn_flags & 0x8000) && sub->target_idx == 0 && !(target->invuln_flags & 0x80)) {
                    arg0->ai_state = 0xA;
                    arg0->sub_state = 0;
                    g_game_state.ivy_global_flg |= 0x80;
                    pad_rumble_add_small(3, 0);
                    pad_rumble_add_large(6, 0x96, 0);
                    return;
                }
            }
            arg0->yaw += ang;
            res = ivy_direction_check(arg0, target->pos_x, target->pos_z, 0x100);
            arg0->yaw -= ang;
            if (dist < 0xFA1 && res == 0 && sub->whip_cd == 0 && !(g_game_state.ivy_global_flg & 0x40) && target->main_state == 1 && target->ai_state != 2) {
                arg0->ai_state = 4;
                arg0->sub_state = 0;
                return;
            }
            arg0->yaw += ang;
            res = ivy_direction_check(arg0, target->pos_x, target->pos_z, 0x100);
            arg0->yaw -= ang;
            if (dist >= 0xFA0 && dist < 0x2329 && res == 0 && sub->spit_cd == 0 && !(arg0->sub.burn_flags & 0x8000)) {
                arg0->ai_state = 5;
                arg0->sub_state = 0;
                sub->spit_mode = 0;
            }
        }
    }
}

void ivy_turn_around(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ivy_turn_step(arg0, arg1, arg2);
        return;
    }
    ivy_turn_pivot(arg0, arg1, arg2);
}

void ivy_turn_step(IvyTurnStepWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern IvyTurnStepGameState g_game_state;

    IvyTurnStepSub *sub = &arg0->sub;

    if (arg0->routine_3 == 0) {
        arg0->routine_3 = 1;
        arg0->move_flags |= 2;
        arg0->anim_state = ((arg0->facing_flipped * 13 + 7) << 24) + 0x3F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        g_game_state.ivy_global_flg &= 0xFFBF;
        arg0->be_flg &= ~4;
        sub->bloom_state = 1;
    } else {
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            ivy_finish_turn_flip(arg0);
            return;
        }
        actor_apply_local_vel_xz(arg0, 0);
    }
    arg0->col_ofs_x -= arg0->vel_x;
}

void ivy_finish_turn_flip(void *arg0) {
    extern s32 actor_rand_u8();
    extern IvyTurnFlipGameState g_game_state;
    extern s32 g_player_actor;

    s16 var_v1;
    s32 *var_s2;
    u8 temp_v0;
    void *var_s0;

    if ((*(u8 *)((s8 *)(arg0) + (0x2B4))) != 0) {
        var_s2 = g_game_state.partner_actor;
        var_s0 = (unsigned char *)(arg0) + 0x2B4;
    } else {
        var_s2 = &g_player_actor;
        var_s0 = (unsigned char *)(arg0) + 0x2B4;
    }
    var_v1 = -0x320;
    temp_v0 = (*(u8 *)((s8 *)(var_s0) + (0x19))) ^ 1;
    (*(u8 *)((s8 *)(var_s0) + (0x19))) = temp_v0;
    if (temp_v0 == 0) {
        var_v1 = 0x320;
    }
    (*(s16 *)((s8 *)(arg0) + (0x130))) = var_v1;
    (*(s8 *)((s8 *)(var_s0) + (0x1A))) = 0x3C;
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    ivy_check_half_hp_bloom(arg0);
    if ((((*(s32 *)((s8 *)(var_s2) + (4))) & 0xFFFF0000) == 0x01020000) && ((0xBD0 >> (actor_rand_u8() & 0xF)) & 1)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 5;
        (*(s8 *)((s8 *)(var_s0) + (0x26))) = 1;
    }
    (*(s8 *)((s8 *)(var_s0) + (0xA))) = 0;
    (*(s8 *)((s8 *)(var_s0) + (8))) = 0;
    (*(s8 *)((s8 *)(var_s0) + (9))) = 0;
}

void ivy_turn_pivot(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();
    extern IvyTurnPivotGameState g_game_state;

    u8 *p = (u8 *)arg0 + 0x2B4;
    s32 temp_v1;
    s32 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        g_game_state.ivy_global_flg &= 0xFFBF;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 5) << 0x18);
    }
    temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x130)));
    if (p[0x19] != 0) {
        var_v0 = temp_v1 + 0x2B;
    } else {
        var_v0 = temp_v1 - 0x2B;
    }
    (*(s16 *)((s8 *)(arg0) + (0x130))) = var_v0;
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
        (*(u8 *)((s8 *)(arg0) + (0x2BC))) = k_ivy_attack_cooldown_tbl[actor_rand_u8() & 7];
        ivy_finish_turn_flip(arg0);
    }
}

void ivy_rotate_unstuck(IvyRotateUnstuckWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern IvyRotateUnstuckGameState g_game_state;
    extern IvyRotateUnstuckWork g_player_actor;

    IvyRotateUnstuckWork *p;

    if (arg0->target_partner != 0) {
        p = g_game_state.partner_actor;
    } else {
        p = &g_player_actor;
    }
    if (arg0->sub.parts.sub_state == 0) {
        arg0->sub.parts.sub_state = 1;
        arg0->turn_timer = -ivy_direction_check(arg0, p->pos_x, p->pos_z, 1);
        if (arg0->turn_timer == 0) {
            arg0->turn_timer = (actor_rand_u8() & 1) ? 1 : -1;
        }
        arg0->turn_step = 0x400;
        arg0->turn_timer *= 6;
    }
    arg0->rot_y += arg0->turn_timer;
    arg0->turn_step -= 6;
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
    if (arg0->turn_step < 0) {
        arg0->routine_1 = 1;
        arg0->sub.half = 0;
    }
    ivy_walk_check_transitions(arg0);
}

void ivy_whip_attack(void *arg0) {
    ((s32 (*)()) (&k_ivy_whip_attack_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    ivy_check_burn_death(arg0);
}

void ivy_whip_start(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();
    extern IvyWhipStartGameState g_game_state;

    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0xF;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 2) << 0x18) + 0x3F00);
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    g_game_state.ivy_global_flg |= 0x40;
    (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2BF))) = 0x5A;
    (*(s8 *)((s8 *)(arg0) + (0x2B6))) = 0;
}

void ivy_whip_swing(IvyWhipSwingWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern void actor_trigger_anim_sfx(void *);

    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern s16 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern IvyWhipSwingGameState g_game_state;
    extern IvyWhipSwingWork g_player_actor;

    IvyWhipSwingWork *p;
    s16 r;
    u32 flags;

    if (arg0->target_partner != 0) {
        p = g_game_state.partner_actor;
    } else {
        p = &g_player_actor;
    }
    actor_calc_turn_step_xz(arg0, p->pos_x, p->pos_z, 0x40);
    ivy_direction_check(arg0, p->pos_x, p->pos_z, 0x300);
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    r = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
    actor_apply_local_vel_xz(arg0, 0);
    arg0->col_ofs_x -= arg0->vel_x;
    flags = *arg0->step_tbl_ptr;
    actor_trigger_anim_sfx(arg0);
    if ((flags & 0x10000) && arg0->whip_hit_done == 0) {
        arg0->whip_hit_done = ivy_check_whip_hit(arg0);
    }
    if (flags & 0x20000) {
        s32 hit;
        g_game_state.ivy_global_flg &= ~0x40;
        arg0->whip_sub_a++;
        arg0->whip_sub_b++;
        hit = 0;
        if (ivy_check_part_wall_hit(arg0, 17, 40) != 0 || ivy_check_part_wall_hit(arg0, 23, 40) != 0) {
            hit = 1;
        }
        if (hit != 0) {
            arg0->routine_sub = 0x200;
        }
    }
    if (r != 0) {
        ivy_whip_finish(arg0);
    }
}

void ivy_whip_finish(void *arg0) {
    extern s32 actor_rand_u8();

    s16 var_v1_2;
    s8 var_v1;
    void *temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    (*(u8 *)((s8 *)(temp_s2) + (8))) = (u8) k_ivy_attack_cooldown_tbl[actor_rand_u8() & 7];
    (*(s8 *)((s8 *)(temp_s2) + (0xA))) = (s8) (k_ivy_attack_cooldown_tbl[actor_rand_u8() & 7] + 0x1E);
    var_v1 = 0;
    if ((*(s8 *)((s8 *)(arg0) + (0x206))) != 0) {
        var_v1 = 0xF;
    }
    (*(s8 *)((s8 *)(temp_s2) + (9))) = var_v1;
    var_v1_2 = -0x320;
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        var_v1_2 = 0x320;
    }
    (*(s16 *)((s8 *)(arg0) + (0x130))) = var_v1_2;
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    ivy_check_half_hp_bloom(arg0);
}

void ivy_whip_recoil(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 6) << 0x18) + 0x3F00);
    }
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
        ivy_whip_finish(arg0);
    }
    actor_apply_local_vel_xz(arg0, 0);
    if ((*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x10000) && ((*(s8 *)((s8 *)(arg0) + (0x206))) == 0)) {
        (*(s8 *)((s8 *)(arg0) + (0x206))) = ivy_check_whip_hit(arg0);
    }
}

void ivy_spit_acid(void *arg0) {
    ((s32 (*)()) (&k_ivy_spit_acid_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ivy_spit_start(void *arg0) {
    u8 var_a1;
    void *temp_a2;

    temp_a2 = (unsigned char *)(arg0) + 0x2B4;
    var_a1 = (*(u8 *)((s8 *)(temp_a2) + (0x26)));
    if ((*(u8 *)((s8 *)(arg0) + (8))) != 0x2E) {
        var_a1 += 8;
    }
    (*(u8 *)((s8 *)(temp_a2) + (0xC))) = var_a1;
    (*(s8 *)((s8 *)(temp_a2) + (0xB))) = 0x5A;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~4);
    (*(s8 *)((s8 *)(temp_a2) + (2))) = 0;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0x0D000000) + 0x3F00);
    if ((*(u8 *)((s8 *)(temp_a2) + (4))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s8 *)((s8 *)(temp_a2) + (0x12))) = 1;
        (*(s8 *)((s8 *)(temp_a2) + (0x13))) = 0;
        (*(s8 *)((s8 *)(temp_a2) + (0x14))) = 0x20;
    }
}

void ivy_spit_closed_shoot(void *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic();
    extern void sndmgr_queue_actor_sfx();

    extern s32 skelanim_step_euler_keyframe();

    SVECTOR sv;
    s32 flag;
    u8 *parts;
    u32 off;
    s32 ang;

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
    flag = **(s32 **)((u8 *)arg0 + 0x214);
    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        if (flag & 0x10000) {
            *(u8 *)((u8 *)arg0 + 7) = 1;
            off = *(u8 *)((u8 *)arg0 + 0x25D) * sizeof(IvyPartRotY);
            parts = *(u8 **)((u8 *)arg0 + 0x234);
            ang = *(s16 *)((u8 *)arg0 + 0x66) + ((IvyPartRotY *)(parts + off))->rot_y + (*(u8 *)((u8 *)arg0 + 0x2CD) << 11);
            sv.vz = 0;
            sv.vy = 0;
            sv.vx = 0;
            esp_spawn_basic((*(u8 *)((u8 *)arg0 + 0x2C0) << 16) | 0x1D000C00, (s16)ang, (void *)(parts + 0x1060), &sv);
            sndmgr_queue_actor_sfx(3, arg0);
        }
    } else if (flag & 0x20000) {
        ivy_spit_finish(arg0, arg1, arg2);
    }
}

void ivy_spit_bloom_shoot(void *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic();
    extern void sndmgr_queue_actor_sfx();

    extern s32 skelanim_step_euler_keyframe();

    IvySpitVec16 sv;
    u8 *p;
    u8 *parts;
    u8 *p2;
    u16 a;
    u16 b;
    u32 c;

    p = (u8 *)arg0 + 0x2B4;
    switch ((*(u8 *)((s8 *)(arg0) + (7)))) {
    case IVY_SPIT_WAIT_BLOOM:
        if (p[0x13] == 0) {
            break;
        }
    case IVY_SPIT_FIRE:
        (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        p[0x12] = 2;
        p[0x13] = 0;
        p[0x14] = 0x20;
        parts = (*(u8 **)((s8 *)(arg0) + (0x234)));
        a = (*(u16 *)((s8 *)(arg0) + (0x66)));
        c = (*(u8 *)((s8 *)(arg0) + (0x2CD)));
        b = (u16)((IvyPartRotY *)parts)[9].rot_y;
        p2 = parts + 0x1060;
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0;
        esp_spawn_basic(((*(u8 *)((s8 *)(arg0) + (0x2C0))) << 0x10) | 0x1D000C00, (s16)(a + b + (c << 0xB)), p2, &sv);
        sndmgr_queue_actor_sfx(3, arg0);
        break;
    case IVY_SPIT_WAIT_CLOSE:
        if (p[0x13] != 0) {
            ivy_spit_finish(arg0, arg1, arg2);
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
}

void ivy_spit_finish(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();

    u8 temp_v1;
    s32 r;

    r = actor_rand_u8();
    temp_v1 = k_ivy_spit_cooldown_tbl[r & 7];
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2BE))) = (s8)(temp_v1 + 0x3C);
}

void ivy_decapitate_attack(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&k_ivy_decapitate_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
    (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 1;
}

void ivy_decapitate_align(IvyDecapAlignWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(IvyDecapAlignWork *, s32);
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(IvyDecapAlignWork *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, IvyDecapAlignWork *);
    extern void skelanim_step_euler_keyframe(IvyDecapAlignWork *, s32, s32, s32);
    extern IvyDecapAlignGameState g_game_state;
    extern IvyDecapAlignWork g_player_actor;

    IvyDecapAlignWork *p_pl = &g_player_actor;
    s16 flag = 0;
    s16 dir;

    if (*((u8 *)&arg0->routine_word + 3) == 0) {
        *((u8 *)&arg0->routine_word + 3) = 1;
        arg0->atk_cooldown_a = 5;
        arg0->spit_cooldown = 3;
        arg0->be_flg |= 2;
        arg0->move_flags |= 2;
        arg0->anim_state = (arg0->facing_flipped * 0x0D000000) + 0x3F00;
        g_game_state.ivy_global_flg |= 0x40;
        arg0->be_flg &= ~4;
        p_pl->grapple_actor = arg0;
        p_pl->anim_bank_a = arg0->anim_bank_a;
        p_pl->routine_word = 0x06000000;
        p_pl->anim_bank_b = arg0->anim_bank_b;
        p_pl->invuln_flags |= 0x80;
        g_player_actor.be_flg |= 0x42;
        p_pl->vel_x = 0x64;
        p_pl->vel_z = 0;
        sndmgr_queue_actor_sfx(0xC, arg0);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
    dir = actor_calc_turn_step_xz(p_pl, arg0->pos_x, arg0->pos_z, 0x100);
    if (dir != 0) {
        p_pl->rot_y += dir;
    } else {
        flag |= 1;
    }
    if (arg0->dist_to_player >= 0x5DDU) {
        actor_apply_local_vel_xz(p_pl, (s16)actor_atan2_xz(*((s16 *)&p_pl->pos_x + 1), *((s16 *)&p_pl->pos_z + 1), *((s16 *)&arg0->pos_x + 1), *((s16 *)&arg0->pos_z + 1)) - (s16)p_pl->rot_y);
    } else {
        flag |= 2;
    }
    if (flag == 3) {
        *((s16 *)&arg0->routine_word + 1) = 0x100;
        arg0->spit_cooldown = 0xFF;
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

void ivy_decapitate_lift(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_sync_grapple_origin();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pad_rumble_add_ramp();
    extern s32 skelanim_step_euler_keyframe();
    extern IvyDecapLiftGameState g_game_state;
    extern s32 g_player_actor;

    IvyPlayerLiftRef *p = (IvyPlayerLiftRef *)&g_player_actor;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case IVY_DECAP_LIFT_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08003F00;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2B8))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB));
        actor_sync_grapple_origin(p, arg1, arg2, 0);
        {
            u16 ang = (*(u16 *)((s8 *)(arg0) + (0x66)));
            p->state_b1 = 1;
            p->state_b2 = 0;
            p->state_b3 = 0;
            p->yaw = ang + 0x800;
        }
        g_game_state.system_flg |= 0x04000100;
        pad_rumble_add_small(3, 0);
        pad_rumble_add_small(4, 8);
        pad_rumble_add_small(3, 0x14);
        pad_rumble_add_large(0x14, 0xC8, 0);
        pad_rumble_add_ramp(0x1E, 0xC8, 0x32, 0x14);

    case IVY_DECAP_LIFT_RAISE:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x09003F00;
            return;
        }
        return;
    case IVY_DECAP_LIFT_HOLD:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        }
        break;
    }
}

void ivy_decapitate_bite(IvyDecapBiteWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, IvyDecapBiteWork *);
    extern s32 skelanim_step_euler_keyframe(IvyDecapBiteWork *, s32, s32, s32);
    extern IvyDecapPlayer g_player_actor;

    IvyDecapPlayer *pl = &g_player_actor;
    u32 flags;
    u32 i;

    switch (arg0->routine_3) {
    case IVY_DECAP_BITE_INIT:
        arg0->routine_3 = 1;
        arg0->anim_state = 0x0A003F00;
        pad_rumble_add_large(0x14, 0x78, 0);
        pad_rumble_add_ramp(0x1E, 0x78, 0x28, 0x14);
    case IVY_DECAP_BITE_CHOMP:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            arg0->routine_3 = 2;
            arg0->anim_state = 0x3F00;
        }
        flags = *arg0->step_tbl_ptr;
        if (flags & 0x10000) {
            pad_rumble_add_small(0x1E, 0);
            pad_rumble_add_large(3, 0xC8, 5);
            pad_rumble_add_large(3, 0xC8, 0xF);
            pad_rumble_add_large(8, 0xC8, 0x19);
            pad_rumble_add_ramp(0x3C, 0xC8, 0, 0x21);
            pl->parts[8].flags &= ~1;
            if (pl->actor_id & 1) {
                for (i = 0xF; i < 0x13; i++) {
                    s32 off = i * sizeof(IvyDecapPart);
                    *(u32 *)((u8 *)pl->parts + off) &= ~1;
                }
            }
            sndmgr_queue_actor_sfx(7, arg0);
            ivy_spawn_esp(pl, 8, 8);
        }
        if (flags & 0x20000) {
            ivy_spawn_esp(arg0, (u8)((actor_rand_u8() & 0xFF) % 3 + 0xB), 4);
            if (!(actor_rand_u8() & 3)) {
                ivy_spawn_esp(arg0, (u8)((actor_rand_u8() & 0xFF) % 3 + 0xB), 5);
            }
        }
        if (flags & 0x40000) {
            ivy_spawn_esp(pl, 8, 8);
        }
        break;
    case IVY_DECAP_BITE_IDLE:
        arg0->petal_mode = 1;
        arg0->petal_angle = 0x100;
        if (!(actor_rand_u8() & 0xF)) {
            ivy_spawn_esp(arg0, (u8)((actor_rand_u8() & 0xFF) % 3 + 0xB), 4);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        break;
    }
}

void ivy_bloom_open(IvyBloomWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern IvyBloomGameState g_game_state;

    IvyBloomSub *sub = &arg0->sub;

    if (*((u8 *)arg0 + 6) == 0) {
        *((u8 *)arg0 + 6) = 1;
        arg0->anim_state = ((arg0->facing_flipped * 13) << 24) + 0x3F00;
        arg0->move_flags |= 2;
        sub->saved_r1 = 1;
        sub->saved_r2 = 0;
        sub->saved_r3 = 8;
        g_game_state.ivy_global_flg &= 0xFFBF;
        sub->bloom_state = 0;
    } else {
        if ((actor_rand_u8() & 7) == 0) {
            ivy_spawn_esp(arg0, (actor_rand_u8() & 0xFF) % 3 + 11, 4);
        }
        if (sub->saved_r2 != 0) {
            arg0->routine_word = 0x01010000;
            arg0->invuln_flags &= 0x7F;
        }
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
}

void ivy_ceiling_ambush(void *arg0, s32 arg1, s32 arg2) {
    k_ivy_ceiling_ambush_tbl[(*(u8 *)((s8 *)(arg0) + (6)))](arg0, arg1, arg2);
    (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
    (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 1;
}

void ivy_ceiling_wait(void *arg0) {
    extern s32 actor_atan2_xz();
    extern IvyCeilingGameState g_game_state;
    extern s32 g_player_actor;

    void *target;

    if (*(u8 *)((u8 *)arg0 + 0x2B4) != 0) {
        target = g_game_state.partner_actor;
    } else {
        target = &g_player_actor;
    }
    *(s8 *)((u8 *)arg0 + 0x25C) = 1;
    *(s8 *)((u8 *)arg0 + 0x25D) = 0;
    if (*(u16 *)((u8 *)arg0 + 0x1AA) == 0x6005) {
        if (*(s16 *)((u8 *)arg0 + 0x270) != 0) {
            *(s16 *)((u8 *)arg0 + 6) = 0x100;
        }
    } else if ((*(u8 *)((u8 *)arg0 + 0x2B4) != 0 && (*(u32 *)((u8 *)arg0 + 0x290) & 0x3FFFFFFF) < 0xFA0U) ||
               (*(u8 *)((u8 *)arg0 + 0x2B4) == 0 && *(u32 *)((u8 *)arg0 + 0x28C) < 0xFA0U)) {
        if (*(s16 *)((u8 *)target + 0x1F2) >= 0) {
            *(s16 *)((u8 *)arg0 + 6) = 0x100;
        }
    }
    *(s16 *)((u8 *)arg0 + 0x66) = actor_atan2_xz(*(s16 *)((u8 *)arg0 + 0x2A), *(s16 *)((u8 *)arg0 + 0x32),
                                                *(s16 *)((u8 *)target + 0x2A), *(s16 *)((u8 *)target + 0x32));
    *(s8 *)((u8 *)arg0 + 0x2C1) = 8;
    *(s8 *)((u8 *)arg0 + 0x2C3) = 3;
}

void ivy_ceiling_drop(void *arg0) {
    extern s32 sndmgr_queue_actor_sfx();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = 0xF0U;
        (*(s8 *)((s8 *)(arg0) + (0x2B6))) = 0;
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & ~0x400) | 4);
    }
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x50;
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = temp_v0;
    if ((s16) temp_v0 >= 0x281) {
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = 0x280U;
    }
    actor_apply_local_vel_yz(arg0, 0, 0);
    if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= (*(s16 *)((s8 *)(arg0) + (0x25E)))) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF);
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
        sndmgr_queue_actor_sfx(0xA, arg0);
    }
}

void ivy_ceiling_land(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case IVY_CEIL_LAND_INIT:
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0xF;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x25D))) = 9;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFE);
        
    case IVY_CEIL_LAND_IMPACT:
        if ((skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) || (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0)) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C000000;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10040);
            (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 0x44;
            (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
            return;
        }
        return;
    case IVY_CEIL_LAND_RECOVER:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10040);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10040);
        if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x20000) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        }
        break;
    }
}

void ivy_pod_dormant(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    u16 temp_v0_2;
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (u8 *)arg0 + 0x2B4;
    switch (temp_v1) {
    case IVY_POD_INIT:
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x804);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 0xC) << 0x18) + 0x760000);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        (*(s8 *)((s8 *)(temp_s1) + (0xD))) = 9;
        (*(s8 *)((s8 *)(temp_s1) + (0xF))) = 3;
        (*(s16 *)((s8 *)(temp_s1) + (6))) = 0x60;
        (*(s8 *)((s8 *)(temp_s1) + (4))) = 1;
        (*(s8 *)((s8 *)(temp_s1) + (0x25))) = 1;
        (*(u16 *)((s8 *)(arg0) + (0x212))) = 0x1000;
        break;
    case IVY_POD_PULSE_EXPAND:
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x212))) + 4;
        (*(u16 *)((s8 *)(arg0) + (0x212))) = temp_v0;
        if ((s16) temp_v0 >= 0x1101) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(u16 *)((s8 *)(arg0) + (0x212))) = 0x1100;
        }
        break;
    case IVY_POD_PULSE_SHRINK:
        temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x212))) - 4;
        (*(u16 *)((s8 *)(arg0) + (0x212))) = temp_v0_2;
        if ((s16) temp_v0_2 < 0x1001) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(u16 *)((s8 *)(arg0) + (0x212))) = 0x1000;
        }
        break;
    }
    (*(s8 *)((s8 *)(temp_s1) + (0x22))) = 1;
    (*(s8 *)((s8 *)(temp_s1) + (0x23))) = 1;
    ivy_check_burn_death(arg0);
}

void ivy_grab_attack(void *arg0) {
    ((void (*)(void *))(*(s32 *)((u32)&k_ivy_grab_attack_tbl + ((u32)(*(u8 *)((s8 *)(arg0) + (6))) << 2))))(arg0);
    (*(s8 *)((s8 *)(arg0) + (0x2D6))) = 1;
    (*(s8 *)((s8 *)(arg0) + (0x2D7))) = 1;
}

void ivy_grab_catch(IvyGrabCatchWork *arg0, s32 arg1, s32 arg2) {
    extern s16 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern void actor_sync_grapple_origin(void *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern IvyGrabCatchWork g_player_actor;

    IvyGrabCatchWork *s1 = &g_player_actor;
    s16 turn;

    if (*((u8 *)arg0 + 7) == 0) {
        u8 tmp = arg0->petal_mode;
        *((u8 *)arg0 + 7) = 1;
        arg0->bloom_state = 1;
        arg0->grab_timer = 30;
        arg0->spray_timer = 45;
        arg0->grab_hold_timer = 131;
        arg0->atk_cooldown_a = 5;
        arg0->spit_cooldown = 3;
        arg0->petal_mode = 0;
        arg0->grab_phase = 90;
        arg0->anim_state = ((arg0->facing_flipped * 13 + 8) << 24) + 0x3F00;
        arg0->grab_sub = tmp;
        arg0->move_flags |= 2;
        s1->grapple_actor = arg0;
        s1->anim_bank_a = arg0->anim_bank_a;
        s1->routine_word = 0x05000000;
        s1->anim_bank_b = arg0->anim_bank_b;
        s1->invuln_flags |= 0x80;
        s1->be_flg |= 0x42;
        actor_sync_grapple_origin(s1, arg1, arg2, 0);
        sndmgr_queue_actor_sfx(13, arg0);
    }
    turn = actor_calc_turn_step_xz(s1, arg0->pos_x, arg0->pos_z, 0x100);
    if (turn != 0) {
        s1->rot_y += turn;
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
        *(u16 *)((u8 *)arg0 + 6) = 0x100;
        s1->rot_y = arg0->rot_y + ((arg0->facing_flipped ^ 1) << 11);
    }
}

void ivy_grab_acid_spray(IvyGrabSprayWork *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);
    extern s32 pl_apply_damage(s32, s32);

    extern void actor_sync_grapple_origin(IvyGrabSprayWork *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, IvyGrabSprayWork *);
    extern s32 skelanim_step_euler_keyframe(IvyGrabSprayWork *, s32, s32, s32);
    extern IvyGrabSprayGameState g_game_state;
    extern IvyGrabSprayWork g_player_actor;

    SVECTOR vec;
    IvyGrabSprayWork *pl = &g_player_actor;
    s32 r;

    switch (arg0->st.b.routine_3) {
    case IVY_GRAB_SPRAY_INIT:
        arg0->st.b.routine_3 = 1;
        arg0->atk_cooldown_a = 3;
        arg0->spit_cooldown = 3;
        arg0->anim_state.w = ((arg0->facing_flipped * 13 + 9) << 24) + 0x3F00;
    case IVY_GRAB_SPRAY_WAIT:
        if (--arg0->spray_timer == 0) {
            arg0->st.b.routine_3 = 2;
            arg0->grab_hold_timer--;
        }
        break;
    case IVY_GRAB_SPRAY_START:
        if ((g_game_state.ivy_global_flg & 0x20) && arg0->facing_flipped == 0) {
            arg0->routine_1 = 6;
            arg0->st.w = 0x200;
            actor_sync_grapple_origin(pl, arg1, arg2, 0);
            ivy_decapitate_bite(arg0, arg1, arg2);
            pl->routine_0 = 6;
            pl->routine_1 = 2;
            pl->st.b.routine_2 = 0;
            pl->st.b.routine_3 = 0;
            g_game_state.system_flg |= 0x04000100;
            return;
        }
        arg0->st.b.routine_3 = 3;
        arg0->spray_cnt = 3;
        arg0->acid_tick = 1;
        sndmgr_queue_actor_sfx(3, arg0);
    case IVY_GRAB_SPRAY_STREAM:
        if (--arg0->acid_tick == 0) {
            u8 *p = arg0->parts;
            vec.vx = arg0->facing_flipped ? -0xC8 : 0xC8;
            vec.vy = -0x1C2;
            vec.vz = 0;
            esp_spawn_basic(0x1D030C00, (s16)(arg0->rot_y + (arg0->facing_flipped << 11)), p + 0x1060, &vec);
            arg0->acid_tick = 4;
            if (--arg0->spray_cnt == 0) {
                arg0->st.b.routine_3 = 1;
                arg0->spray_timer = 0x19;
                r = pl_apply_damage(0x14, 0);
                if (r != 2) {
                    pl->st.b.routine_2 = 2;
                    pl->st.b.routine_3 = 0;
                    if (r != 0) {
                        g_game_state.ivy_global_flg |= 0x20;
                    }
                } else {
                    pl->be_flg &= ~0x42;
                    ivy_apply_kill(pl);
                    arg0->col_rad = 0x12C;
                    arg0->col_height = 0x12C;
                    arg0->st.w = 0x200;
                    arg0->be_flg |= 4;
                    arg0->be_flg &= ~2;
                }
            }
        }
        break;
    }

    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40)) {
        arg0->anim_state.b.b2 = 0x3F;
    }
    arg0->grab_timer -= actor_check_struggle_input();
    if ((arg0->grab_timer < 0 && pl->hp >= 0) || !(arg0->grab_hold_timer & 0x7F)) {
        arg0->st.w = 0x200;
        pl->routine_1 = 2;
        pl->st.b.routine_2 = 0;
        pl->st.b.routine_3 = 0;
        arg0->grab_hold_timer = 0;
    }
}

void ivy_grab_release(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern IvyGrabRelGameState g_game_state;

    void *temp_s1;

    temp_s1 = (u8 *)arg0 + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 0xB) << 0x18) + 0x3F00);
        (*(u8 *)((s8 *)(temp_s1) + (4))) = (*(u8 *)((s8 *)(temp_s1) + (0xC)));
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (8))) = 0x1E;
        (*(s8 *)((s8 *)(temp_s1) + (0xA))) = 0x1E;
        (*(s8 *)((s8 *)(temp_s1) + (9))) = 0x2D;
        g_game_state.ivy_global_flg &= 0xFF7F;
        (*(s8 *)((s8 *)(arg0) + (0x2B6))) = 0;
        (*(s32 *)(arg0)) &= ~0x42;
    }
}

void ivy_vent_emerge(void *arg0) {
    ((s32 (*)()) (&k_ivy_vent_emerge_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void ivy_vent_wait(void *arg0, s32 arg1, s32 arg2) {
    extern s32 g_common_flags;

    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C000000;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10040);
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 8;
        (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
    }
    if (bitflag_test(&g_common_flags, 0x5F) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}

void ivy_vent_stand_up(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;
    void *temp_s2;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    switch (temp_v1) {                              
    case IVY_VENT_STAND_INIT:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x33;
        
    case IVY_VENT_STAND_RISE:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10040) != 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x7F00;
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        }
        if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1);
            (*(s8 *)((s8 *)(temp_s2) + (0xD))) = 4;
            (*(s8 *)((s8 *)(temp_s2) + (0xF))) = 3;
            return;
        }
        return;
    case IVY_VENT_STAND_WAIT_TRIG:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x20);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            (*(s8 *)((s8 *)(arg0) + (0x2C9))) = 0;
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xFFF);
            (*(s8 *)((s8 *)(temp_s2) + (0xA))) = 0x2D;
        }
        break;
    }
}

void ivy_damage(void *arg0) {
    s32 idx = (*(u8 *)((s8 *)(arg0) + (5))) - 1;
    k_ivy_damage_weapon_tbl[idx](arg0);
    ivy_trigger_tendril_lash(arg0);
    ivy_update_petal_bloom(arg0);
    ik_update_head_yaw_only(arg0, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB)));
    ivy_apply_petal_rotations(arg0);
}

void ivy_damage_light(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_rand_u8(void);
    extern f32 sndmgr_queue_actor_sfx();

    u8 temp_v0;

    if (*(u8 *)((s8 *)arg0 + 0x2D9) == 0) {
        *(s8 *)((s8 *)arg0 + 0x2C1) = 6;
        *(s8 *)((s8 *)arg0 + 0x2C3) = 3;
    }
    if (*(u8 *)((s8 *)arg0 + 5) != 1) {
        if (((*(u8 *)((s8 *)arg0 + 0x26E) % 3) & 0xFF) || (*(u8 *)((s8 *)arg0 + 0x2D9) != 0)) {
            ivy_spawn_esp(arg0, 0xA, 1);
        } else {
            ivy_spawn_esp(arg0, ((actor_rand_u8() & 1) * 4) | 3, 1);
        }
    }
    if (*(u8 *)((s8 *)arg0 + 5) != 0x10) {
        sndmgr_queue_actor_sfx(2, arg0);
    }
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    temp_v0 = *(u8 *)((s8 *)arg0 + 0x2CA);
    if (temp_v0 != 0) {
        *(s32 *)((s8 *)arg0 + 4) = (temp_v0 << 0x10) + (*(u8 *)((s8 *)arg0 + 0x2CB) << 8) + *(u8 *)((s8 *)arg0 + 0x2CC) + 0x01000000;
        return;
    }
    *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
    *(s8 *)((s8 *)arg0 + 0x2C1) = 3;
    *(s8 *)((s8 *)arg0 + 0x2C3) = 3;
    *(u8 *)((s8 *)arg0 + 0x25C) &= 0xFD;
}

void ivy_damage_knockback(IvyDmgKnockbackWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_same_facing_hemi(void *, void *);

    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern IvyDmgKnockbackGameState g_game_state;
    extern s32 g_player_actor;

    if (arg0->knockback_flag != 0) {
        ivy_damage_light(arg0, arg1, arg2);
        return;
    }
    if (*((u8 *)arg0 + 6) == 0) {
        *(u16 *)((u8 *)arg0 + 6) = 0x100;
        g_game_state.ivy_global_flg &= ~0x40;
        { s32 t = actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF; s32 b = arg0->facing_flipped * 13 + 3; arg0->anim_state = (t + b) << 24; }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        arg0->saved_be_flg = 0;
        arg0->saved_rot_y = 0;
        if (arg0->knockback_flag == 0) {
            arg0->atk_cooldown_a = 6;
            arg0->spit_cooldown = 3;
        }
        if ((arg0->hit_count % 3) != 0 || arg0->knockback_flag != 0) {
            ivy_spawn_esp(arg0, 10, 0);
        } else {
            ivy_spawn_esp(arg0, ((actor_rand_u8() & 1) << 2) | 3, 0);
        }
        sndmgr_queue_actor_sfx(11, arg0);
        arg0->be_flg &= ~4;
        return;
    }
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
        if (arg0->knockback_flag == 0) { arg0->routine_word = 0x01010000; } else { arg0->routine_word = 0x01090000; }
        arg0->col_ofs_x = (arg0->facing_flipped == 0) ? 800 : -800;
        return;
    }
    actor_apply_local_vel_xz(arg0, 0);
}

void ivy_damage_gunshot(void *arg0) {
    extern s32 actor_rand_u8();
    extern f32 sndmgr_queue_actor_sfx();

    if ((*(u8 *)((s8 *)(arg0) + (0x2D9))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 6;
        (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
    }
    ivy_spawn_esp(arg0, k_ivy_gunshot_fx_part_tbl[actor_rand_u8() & 7], 0);
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0x12) {
        ivy_spawn_esp(arg0, k_ivy_gunshot_fx_part_tbl[actor_rand_u8() & 7], 1);
    }
    sndmgr_queue_actor_sfx(2, arg0);
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x2CA))) << 0x10) + ((*(u8 *)((s8 *)(arg0) + (0x2CB))) << 8) + (*(u8 *)((s8 *)(arg0) + (0x2CC))) + 0x01000000);
}

void ivy_damage_heavy_hit(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        if ((((u8)((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3)) != 0) || ((*(u8 *)((s8 *)(arg0) + (0x2D9))) != 0)) {
            ivy_spawn_esp(arg0, 0xB, 2);
        } else {
            ivy_spawn_esp(arg0, 5, 2);
        }
    }
    ivy_damage_light(arg0, arg1, arg2);
}

void ivy_spawn_multi_esp(s32 arg0, s32 arg1, u32 arg2) {
    extern s32 actor_rand_u8();

    u32 var_s0;
    s32 temp_s2;

    var_s0 = 0;
    temp_s2 = actor_rand_u8() & 7;
    if (arg2 != 0) {
        do {
            ivy_spawn_esp(arg0, k_ivy_fx_part_id_tbl[temp_s2 + var_s0], arg1 & 0xFF);
            var_s0 += 1;
        } while (var_s0 < arg2);
    }
}

void ivy_damage_grenade(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ivy_spawn_multi_esp(arg0, 2, 6);
    }
    ivy_damage_light(arg0, arg1, arg2);
}

void ivy_damage_flame(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();

    ivy_damage_light(arg0, arg1, arg2);
    (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0xC5;
    (*(s8 *)((s8 *)(arg0) + (0x2C3))) = (s8) (actor_rand_u8() & 3);
    ivy_spawn_multi_esp(arg0, 7, 2);
}

void ivy_damage_spark(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();

    ivy_spawn_esp(arg0, k_ivy_fx_part_id_tbl[actor_rand_u8() & 0xF], 0xA);
    ivy_spawn_esp(arg0, k_ivy_fx_part_id_tbl[actor_rand_u8() & 0xF], 0xA);
    (*(s8 *)((s8 *)(arg0) + (0x2D8))) = 0xF;
    ivy_damage_light(arg0, arg1, arg2);
}

void ivy_damage_explosion(s32 arg0, s32 arg1, s32 arg2) {
    if (((*(u8 *)((s8 *)(arg0) + (6))) == 0) && ((*(u8 *)((s8 *)(arg0) + (0x2DB))) == 0)) {
        (*(u8 *)((s8 *)(arg0) + (0x2DB))) = 0x3CU;
        ivy_spawn_multi_esp(arg0, 2, 6);
    }
    ivy_damage_light(arg0, arg1, arg2);
}

void ivy_die(void *arg0, s32 arg1, s32 arg2) {
    k_ivy_death_weapon_tbl[(s32)(*(u8 *)((s8 *)(arg0) + (5))) - 1](arg0, arg1, arg2);
    ik_update_head_yaw_only(arg0, (s16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB)));
    actor_set_defeated_flag(arg0);
}

void ivy_die_normal(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ivy_die_start(arg0, arg1, arg2);
        if ((*(u8 *)((s8 *)(arg0) + (5))) != 1) {
            ivy_spawn_esp(arg0, 0xA, 1);
        }
    } else {
        ivy_die_fall(arg0, arg1, arg2);
    }
}

void ivy_die_start(void *arg0, s32 arg1, s32 arg2) {
    extern IvyDieStartGameState g_game_state;
    extern u8 g_player_actor[];

    u8 *pl;

    pl = g_player_actor;
    if ((*(u8 *)((s8 *)(arg0) + (0x2DC))) != 0) {
        pl[5] = 2;
        pl[6] = 0;
        pl[7] = 0;
        (*(u8 *)((s8 *)(arg0) + (0x2DC))) = 0U;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2D9))) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
        return;
    }
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((((*(u8 *)((s8 *)(arg0) + (0x2CD))) * 0xD) + 0xC) << 0x18) + 0x3F00);
    g_game_state.ivy_global_flg &= 0xFFBF;
    (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 2;
    (*(s32 *)(arg0)) |= 4;
}

void ivy_die_fall(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_trigger_anim_sfx();
    extern s32 skelanim_step_euler_keyframe();

    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
    actor_apply_local_vel_xz(arg0, 0);
    actor_trigger_anim_sfx(arg0);
    if ((*(u8 *)((s8 *)(arg0) + (0x2D9))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 6;
        (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
    }
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x10000) {
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 0x41;
        (*(s8 *)((s8 *)(arg0) + (0x2C3))) = 3;
    }
}

typedef struct {
    s32 flags;
    u8 pad04[0x5C];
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
} IvyPartFx;

typedef struct {
    u8 pad00[0xD];
    s8 petal_mode;
    u8 pad0E[1];
    s8 petal_speed;
    u8 pad10[0x10];
    s16 burn_stage;
    u8 pad22[3];
    u8 charred_flag;
} IvyFireSub;

void ivy_detach_parts(void *arg0, u32 arg1, u32 arg2) {
    u32 i;
    s32 var_a3;
    IvyPartFx *p;
    u16 rot;

    for (i = arg1; i < arg2; i++) {
        p = &(*(IvyPartFx **)((s8 *)(arg0) + (0x234)))[i];
        var_a3 = p->flags;
        if (g_game_state_save_hi.gore_flags & 8) {
            var_a3 |= 0x4A;
        }
        p->flags = var_a3 & 0xFFFF7FFF;
        rot = *(u16 *)((s8 *)(arg0) + (0x66));
        p->step_b = 0;
        p->vel_xz = 0x12C;
        p->vel_y = -0x96;
        p->step_a = 0xA;
        p->gravity = -0x64;
        p->tint_color = 0x104010;
        p->dir_yaw = rot;
    }
}

void ivy_die_shotgun(IvyDieShotgunWork *arg0, s32 arg1, s32 arg2) {
    s32 s1;
    s32 s2;
    s32 routine_id;
    u8 rem;

    routine_id = arg0->routine_1;
    if (arg0->routine_2 == 0) {
        ivy_die_start(arg0, arg1, arg2);
        rem = arg0->hit_count % 3;
        arg0->move_flags |= 1;
        if (rem != 0 || arg0->knockback_flag != 0) {
            s1 = 12;
            s2 = 14;
        } else {
            s1 = 6;
            s2 = 9;
        }
        ivy_spawn_esp(arg0, s1 - 1, 0);
        if (arg0->hit_count < 3 || routine_id == 6 || routine_id == 8) {
            ivy_detach_parts(arg0, s1, s2);
        }
    } else {
        ivy_die_fall(arg0, arg1, arg2);
    }
}

void ivy_die_grenade(void *arg0, s32 arg1, s32 arg2) {
    extern u8 actor_rand_u8();

    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        ivy_die_dismember_start(arg0, arg1, arg2);
        *(s8 *)((u8 *)arg0 + 0x2C1) = 0x46;
        *(u8 *)((u8 *)arg0 + 0x2C3) = (u8)((actor_rand_u8() % 3U) | 0x80);
        return;
    }
    ivy_die_fall(arg0, arg1, arg2);
}

void ivy_die_dismember_start(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 var_s1;
    s32 var_s3;

    ivy_die_start(arg0, arg1, arg2);
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
    if ((((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) != 0) || ((*(u8 *)((s8 *)(arg0) + (0x2D9))) != 0)) {
        var_s1 = 0xC;
        var_s3 = 0xE;
    } else {
        var_s1 = 6;
        var_s3 = 9;
    }
    temp_s0 = (var_s1 - 1) & 0xFF;
    ivy_spawn_esp(arg0, temp_s0, 0);
    ivy_spawn_esp(arg0, temp_s0, 3);
    ivy_detach_parts(arg0, var_s1, var_s3);
}

void ivy_die_fire(void *arg0, s32 arg1, s32 arg2) {
    extern IvyDieFireGameState g_game_state;

    IvyFireSub *temp_s1;

    temp_s1 = (IvyFireSub *)((s8 *)arg0 + 0x2B4);
    if (temp_s1->charred_flag == 0) {
        if (*(u8 *)((s8 *)arg0 + 6) == 0) {
            ivy_spawn_multi_esp((s32)arg0, 3, 6);
            ivy_spawn_multi_esp((s32)arg0, 3, 6);
            *(s32 *)arg0 &= ~4;
            ivy_die_start(arg0, arg1, arg2);
            g_game_state.ivy_global_flg &= 0xFFBF;
            temp_s1->petal_mode = 7;
            temp_s1->petal_speed = 3;
            temp_s1->burn_stage = 1;
        } else {
            ivy_die_fall(arg0, arg1, arg2);
        }
    } else if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u16 *)((s8 *)arg0 + 0x1F4) = 0x78;
        ivy_spawn_multi_esp((s32)arg0, 3, 6);
        ivy_spawn_multi_esp((s32)arg0, 3, 6);
        temp_s1->petal_mode = 7;
        temp_s1->petal_speed = 3;
        temp_s1->burn_stage = 1;
    } else {
        if (--(*(s16 *)((s8 *)arg0 + 0x1F4)) == 0) {
            *(s32 *)((s8 *)arg0 + 4) = 0x07000000;
        }
    }
    ivy_fade_part_tint(arg0);
}

void ivy_die_acid(void *arg0, s32 arg1, s32 arg2) {
    u32 i;
    if ((*(u8 *)((u8 *)arg0 + 6)) == 0) {
        ivy_die_start(arg0, arg1, arg2);
        (*(u8 *)((u8 *)arg0 + 0x2C1)) = 0x45;
        (*(u8 *)((u8 *)arg0 + 0x2C3)) = 3;
        ivy_spawn_multi_esp((s32)arg0, 8, 4);
        for (i = 0; i < 26; i++) {
            s32 off = i * 0x178;
            *(s32 *)((*(s32 *)((u8 *)arg0 + 0x234)) + off + 0x60) = 0x3F2F5F;
        }
        return;
    }
    ivy_die_fall(arg0, arg1, arg2);
}

void ivy_die_spark(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();

    u32 var_a0;
    void *temp_s2;
    IvyPartFx *p;

    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        ivy_die_start(arg0, arg1, arg2);
        ivy_spawn_esp(arg0, k_ivy_fx_part_id_tbl[actor_rand_u8() & 0xF], 0xA);
        ivy_spawn_esp(arg0, k_ivy_fx_part_id_tbl[actor_rand_u8() & 0xF], 0xA);
        ivy_spawn_esp(arg0, k_ivy_fx_part_id_tbl[actor_rand_u8() & 0xF], 0xA);
        (*(s8 *)((s8 *)(arg0) + (0x25D))) = 0;
        (*(s8 *)((s8 *)(temp_s2) + (0x24))) = 0x2D;
        (*(s8 *)((s8 *)(temp_s2) + (0xD))) = 7;
        (*(s8 *)((s8 *)(temp_s2) + (0xF))) = 3;
        for (var_a0 = 0; var_a0 < 0x1AU; var_a0++) {
            p = &(*(IvyPartFx **)((s8 *)(arg0) + (0x234)))[var_a0];
            p->tint_color = 0x3F3F3F;
        }
    } else {
        ivy_die_fall(arg0, arg1, arg2);
    }
    (*(s16 *)((s8 *)(temp_s2) + (0x20))) = 1;
}

void ivy_fade_part_tint(void *arg0) {
    s32 temp_v0;
    s32 var_a1;
    s32 var_a2;
    s32 var_v1;
    u32 var_t1;
    IvyPartFx *temp_a3;

    for (var_t1 = 0; var_t1 < 0x1AU; var_t1++) {
        temp_a3 = &(*(IvyPartFx **)((s8 *)(arg0) + (0x234)))[var_t1];
        temp_v0 = temp_a3->tint_color;
        var_a2 = temp_v0 & 0xFF;
        if (var_a2 != 0) {
            var_a2 -= 1;
        }
        var_a1 = temp_v0 & 0xFF00;
        if (var_a1 != 0) {
            var_a1 -= 0x100;
        }
        var_v1 = temp_v0 & 0xFF0000;
        if (var_v1 & 0xFF0000) {
            var_v1 += 0xFFFF0000;
        }
        temp_a3->tint_color = (s32)(var_v1 | var_a1 | var_a2);
    }
}

void ivy_die_magnum(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();

    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        ivy_die_dismember_start(arg0, arg1, arg2);
        *(s8 *)((u8 *)arg0 + 0x2C1) = 0x46;
        *(s8 *)((u8 *)arg0 + 0x2C3) = 3;
        if (actor_rand_u8() & 1) {
            ivy_detach_parts(arg0, 0xE, 0x14);
            ivy_spawn_esp(arg0, 0xE, 0);
        } else {
            ivy_detach_parts(arg0, 0x14, 0x1A);
            ivy_spawn_esp(arg0, 0x14, 0);
        }
    } else {
        ivy_die_fall(arg0, arg1, arg2);
    }
}

void ivy_event_noop(void) {

}

void ivy_player_grab_update(void *arg0) {
    ((s32 (*)()) (&k_ivy_pl_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ivy_player_grab_pull(void *arg0, s32 arg1, s32 arg2) {
    extern s32 gte_sqrt_u32();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_a2;
    s8 temp_a2;
    void *temp_s1;

    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x250)));
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x3F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
        temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x28))) - (*(s32 *)((s8 *)(temp_s1) + (0x28)));
        temp_v0_2 = (*(s32 *)((s8 *)(arg0) + (0x30))) - (*(s32 *)((s8 *)(temp_s1) + (0x30)));
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) (gte_sqrt_u32((temp_v0 * temp_v0) + (temp_v0_2 * temp_v0_2)) - 0x5BF);
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 7;
        sndmgr_queue_sfx_3d(0x04010001, (unsigned char *)(arg0) + 0x28);
    }
    temp_a2 = (*(s8 *)((s8 *)(arg0) + (0x206)));
    if (temp_a2 != 0) {
        var_a2 = temp_a2 * ((s32) ((*(u16 *)((s8 *)(arg0) + (0x1F6))) << 0x10) >> 0x13);
        (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x206))) - 1);
    } else {
        var_a2 = 0;
    }
    ivy_position_grabbed_player(arg0, temp_s1, var_a2 + 0x5BF);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void ivy_player_grab_struggle(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pad_rumble_add_ramp();

    s32 temp_s1;
    s32 var_v1;
    s8 temp_a0;
    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x250)));
    switch (temp_v1) {
    case IVY_PLGRAB_STRUGGLE_HOLD:
        break;
    case IVY_PLGRAB_STRUGGLE_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0x1F;
        pad_rumble_add_large(0x14, 0x78, 0);
        pad_rumble_add_ramp(0x1E, 0x78, 0x28, 0x14);
        break;
    case IVY_PLGRAB_STRUGGLE_HIT:
        if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(u8 *)((s8 *)(arg0) + (0x207))) = 1U;
        }
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x207))) - 1;
        (*(u8 *)((s8 *)(arg0) + (0x207))) = temp_v0;
        if ((temp_v0 << 0x18) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            sndmgr_queue_sfx_3d(0x04020001, (unsigned char *)(arg0) + 0x28);
            ivy_spawn_esp(arg0, 0, 8);
            pad_rumble_add_small(0xA, 0);
            pad_rumble_add_large(6, 0xFA, 2);
            pad_rumble_add_large(0x14, 0x78, 8);
            pad_rumble_add_ramp(0x14, 0x78, 0x28, 0x1C);
        }
        break;
    }
    temp_a0 = (*(s8 *)((s8 *)(arg0) + (0x206)));
    if (temp_a0 != 0) {
        (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x206))) - 1);
        var_v1 = (temp_a0 * 0x11C) / 31;
    } else {
        var_v1 = 0;
    }
    ivy_position_grabbed_player(arg0, temp_s1, var_v1 + 0x4A3);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
        (*(s8 *)((s8 *)(arg0) + (0x1EA))) = 0x1F;
    }
}

void ivy_player_grab_escape(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04001F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x4A3U;
        return;
    }
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~0x42);
    }
    actor_apply_local_vel_xz(arg0, 0x800);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) + (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((s16) temp_v0 >= 0x73A) {
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~0x42);
    }
}

void ivy_player_death_update(void *arg0) {
    ((s32 (*)()) (&k_ivy_pl_death_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

s32 ivy_player_decap_hold(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03003F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
    }
    return skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
}

void ivy_player_decap_lifted(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_s1;

    temp_s1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_s1) {
    case IVY_PLDECAP_LIFT_INIT:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x3F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
    case IVY_PLDECAP_LIFT_RAISE:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) - 0x800);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01003F00;
            return;
        }
        return;
    case IVY_PLDECAP_LIFT_SUSPEND:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) - 0x800);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40) != 0) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 2;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
}

void ivy_player_decap_drop(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case IVY_PLDECAP_DROP_INIT:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02003F00;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 8);
    case IVY_PLDECAP_DROP_FALL:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) - 0x800);
        (*(u8 *)((s8 *)(arg0) + (5))) = (u8) ((*(u8 *)((s8 *)(arg0) + (5))) + skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40));
        break;
    case IVY_PLDECAP_DROP_DONE:
        break;
    }
}

void ivy_corpse_settle(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x2D4))) = 0;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x42);
    ivy_expand_blood_pool(arg0);
}

void ivy_expand_blood_pool(void *arg0) {
    void *temp_s0 = *(void **)((u8 *)arg0 + 0x208);

    switch (*(u8 *)((u8 *)arg0 + 0x2CF)) {
    case IVY_BLOOD_INIT:
        *(u8 *)((u8 *)arg0 + 0x2CF) = 1;
        shadow_set_slot_color(temp_s0, 0x6F3F3F00);
        *(s8 *)((u8 *)arg0 + 0x207) = 0x5A;
    case IVY_BLOOD_EXPAND:
        *(u16 *)((u8 *)temp_s0 + 4) += 8;
        *(u16 *)((u8 *)temp_s0 + 6) += 8;
        if (--(*(s8 *)((u8 *)arg0 + 0x207)) == 0) {
            *(u8 *)((u8 *)arg0 + 0x2CF) = 2;
        }
        break;
    case IVY_BLOOD_DONE:
        break;
    }
}

void ivy_update_petal_bloom(void *arg0) {
    ((s32 (*)(void *, void *)) (&k_ivy_petal_bloom_tbl)[(*(u8 *)((s8 *)(arg0) + (0x2C6)))])(arg0, (unsigned char *)(arg0) + 0x2B4);
}

void ivy_petal_idle(void) {

}

void ivy_petal_open(s32 arg0, void *arg1) {
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg1) + (0x13))) == 0) {
        (*(s8 *)((s8 *)(arg1) + (4))) = 1;
        temp_v0 = (*(u16 *)((s8 *)(arg1) + (6))) + (*(u8 *)((s8 *)(arg1) + (0x14)));
        (*(u16 *)((s8 *)(arg1) + (6))) = temp_v0;
        if ((s16) temp_v0 >= 0x100) {
            (*(u8 *)((s8 *)(arg1) + (0x13))) = 1U;
            (*(u16 *)((s8 *)(arg1) + (6))) = 0x100U;
        }
    }
}

void ivy_petal_close(s32 arg0, void *arg1) {
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg1) + (0x13))) == 0) {
        (*(s8 *)((s8 *)(arg1) + (4))) = 1;
        temp_v0 = (*(u16 *)((s8 *)(arg1) + (6))) - (*(u8 *)((s8 *)(arg1) + (0x14)));
        (*(u16 *)((s8 *)(arg1) + (6))) = temp_v0;
        if ((temp_v0 << 0x10) <= 0) {
            (*(u8 *)((s8 *)(arg1) + (0x13))) = 1U;
            (*(u16 *)((s8 *)(arg1) + (6))) = 0U;
            (*(s8 *)((s8 *)(arg1) + (4))) = 0;
        }
    }
}

void *ivy_select_target(IvySelectTargetWork *arg0) {
    extern IvySelectTargetGameState g_game_state;
    extern s32 g_player_actor;

    void *ret = &g_player_actor;
    s32 masked;
    s32 v28C = arg0->dist_to_player;
    s32 v290 = arg0->dist_to_partner;
    arg0->target_partner = 0;
    masked = v290 & 0x3FFFFFFF;
    if ((g_game_state.status_flg & 0x10000000) && (v28C >= 0x1771 || masked >= 0x1771) &&
        ((v290 & 0xC0000000) == 0x40000000) && (masked < v28C)) {
        ret = g_game_state.partner_actor;
        arg0->target_partner = 1;
    }
    return ret;
}

s32 ivy_hit_target_part(IvyHitTargetWork *arg0, IvyHitTargetWork *arg1, s32 arg2, s32 arg3) {
    extern s32 actor_same_facing_hemi(IvyHitTargetWork *, IvyHitTargetWork *);
    extern s32 pl_apply_damage(u8, s32);
    extern void sndmgr_queue_actor_sfx(s32, IvyHitTargetWork *);

    extern IvyHitTargetGameState g_game_state;
    extern IvyHitTargetWork g_player_actor;

    s32 var_v1;
    u32 flag;
    u32 flag2;

    flag = arg0->hit_damage >> 15;
    flag2 = flag;
    if (actor_within_xz_dist(arg1->pos_buf, arg0->parts[arg2].world_pos, arg3) != 0 && !(arg1->invuln_flags & 0x80) && arg0->floor_id == arg1->floor_id) {
    if (arg1->hp >= 0) {
        if (arg1 == &g_player_actor) {
            var_v1 = pl_apply_damage(arg0->hit_part_mode, flag);
        } else {
            var_v1 = partner_ai_apply_damage(arg0, arg0->hit_part_mode, flag2);
        }
        switch (var_v1) {
        case IVY_DMG_RESULT_DANGER:
            g_game_state.ivy_global_flg |= 0x20;
        case IVY_DMG_RESULT_NORMAL:
            ivy_apply_hit_stagger(arg1, arg0->facing_flipped ^ actor_same_facing_hemi(arg0, arg1));
            break;
        case IVY_DMG_RESULT_LETHAL:
            ivy_apply_kill(arg1);
            break;
        default:
            break;
        }
    }
    sndmgr_queue_actor_sfx(1, arg0);
    return 1;
    }
    return 0;
}

s32 ivy_check_whip_hit(s32 arg0) {
    extern s32 g_player_actor;

    u16 *p0;
    u32 i;
    p0 = k_ivy_whip_hit_part_tbl;
    for (i = 0; i < 4; i++) {
        if (ivy_hit_target_part(arg0, &g_player_actor, *p0, *(s16 *)(p0 + 1)) != 0) {
            return 1;
        }
        if ((g_game_state_hi.status_flg & 0x10000000) && (ivy_hit_target_part(arg0, g_game_state_hi.partner_actor, *p0, *(s16 *)(p0 + 1)) != 0)) {
            return 1;
        }
        p0 += 2;
    }
    return 0;
}

s32 ivy_apply_hit_stagger(s32 arg0, u8 arg1) {
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();

    (*(s8 *)((s8 *)(arg0) + (4))) = 2;
    (*(s8 *)((s8 *)(arg0) + (5))) = (s8) (arg1 + 2);
    (*(s8 *)((s8 *)(arg0) + (6))) = 0;
    (*(s8 *)((s8 *)(arg0) + (7))) = 0;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
    pad_rumble_add_small(3, 0);
    return pad_rumble_add_large(8, 0xC8, 0);
}

void ivy_apply_kill(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (4))) = 3;
    (*(s8 *)((s8 *)(arg0) + (5))) = 0;
    (*(s8 *)((s8 *)(arg0) + (6))) = 0;
    (*(s8 *)((s8 *)(arg0) + (7))) = 0;
}

void ivy_apply_petal_rotations(void *arg0) {
    s32 temp_s1, temp_s2;
    IvyPetalPart *parts, *p;
    if ((*(u8 *)((s8 *)(arg0) + (0x2B8))) != 0) {
        parts = *(IvyPetalPart **)((s8 *)(arg0) + (0x234));
        temp_s1 = *(u16 *)((s8 *)(arg0) + (0x2BA));
        temp_s2 = -temp_s1;
        parts[11].rot_z = temp_s2;
        gte_rot_matrix_yxz(&parts[11].rot_x, parts[11].local_mtx);
        p = &parts[12];
        p->rot_y = temp_s1;
        temp_s1 *= 2;
        p->rot_z = temp_s1;
        gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
        p = &parts[13];
        p->rot_y = temp_s2;
        p->rot_z = temp_s1;
        gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
    }
}

s32 ivy_check_half_hp_bloom(void *arg0) {
    s16 temp_v1;

    temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x1F2)));
    if ((temp_v1 <= (*(s16 *)((s8 *)(arg0) + (0x2C4)))) && (temp_v1 >= 0) && ((*(u8 *)((s8 *)(arg0) + (0x2B8))) == 0)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 7;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        return 1;
    }
    return 0;
}

s32 ivy_trigger_tendril_lash(void *arg0) {
    extern s16 actor_calc_turn_step_xz();
    extern IvyLashGameState g_game_state;
    extern s32 g_player_actor;

    IvyLashSub *s2;
    void *s0;
    s32 s3;
    s16 s1;
    s32 a0;

    s2 = (IvyLashSub *)((s8 *)arg0 + 0x2B4);
    if (*(u8 *)((s8 *)arg0 + 0x2B4) != 0) {
        s0 = g_game_state.partner_actor;
    } else {
        s0 = &g_player_actor;
    }
    if (*(u8 *)((s8 *)arg0 + 0x2B4) != 0) {
        s3 = *(s32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF;
    } else {
        s3 = *(s32 *)((s8 *)arg0 + 0x28C);
    }
    s1 = actor_calc_turn_step_xz(arg0, *(s32 *)((s8 *)s0 + 0x28), *(s32 *)((s8 *)s0 + 0x30), 0x100);
    actor_calc_turn_step_xz(arg0, *(s32 *)((s8 *)s0 + 0x28), *(s32 *)((s8 *)s0 + 0x30), 0x700);
    if (*(s16 *)((s8 *)s0 + 0x1F2) < 0) {
        return 0;
    }
    if (s3 >= 0x5DD) {
        s2->lash_cooldown = 0x5A;
        return 0;
    }
    if (s2->lash_cooldown != 0) {
        s2->lash_cooldown -= 1;
        return 0;
    }
    a0 = (s1 < 0) ? 1 : 2;
    if (*(u8 *)((u32)a0 + (u32)s2 + 0x21) == 0 && !(g_game_state.ivy_global_flg & 0x80)) {
        s2->lash_slot_idx = a0;
        s2->lash_state = 4;
        *(u8 *)((u32)s2->lash_slot_idx + (u32)s2 + 0x21) = 0xF;
        return 1;
    }
    return 0;
}

void ivy_spawn_esp(IvySpawnEspWork *arg0, u8 arg1, u8 arg2) {
    extern s16 actor_atan2_xz(s32, s32, s32, s32);
    extern void esp_spawn_basic(u32, s32, void *, SVec *);

    extern IvySpawnEspGameState g_game_state;
    extern IvySpawnEspWork g_player_actor;

    SVec vec;
    IvySpawnEspWork *pl;
    IvySpawnEspWork *w;
    s32 ang;
    IvySpawnEspPart *part;
    IvyEspDefEntry *ent;
    u8 flags;
    u32 type;

    ent = &k_ivy_esp_def_tbl[arg2];
    w = (IvySpawnEspWork *)((u32)arg0 | (((u32)arg0 << 1) & 1U));
    if (w->target_partner != 0) {
        pl = g_game_state.partner_actor;
    } else {
        pl = &g_player_actor;
    }
    ang = actor_atan2_xz(arg0->pos_x_lo, arg0->pos_z_lo, pl->pos_x_lo, pl->pos_z_lo);
    part = (IvySpawnEspPart *)(w->parts + arg1 * 0x178);
    flags = ent->world_space_flg;
    type = flags & 0x7F;
    if (!(flags & 0x80)) {
        vec.x = part->world_x_lo;
        vec.y = part->world_y_lo;
        vec.z = part->world_z_lo;
        esp_spawn_basic((type << 24) | ((ent->esp_seq_base + ent->esp_seq_ofs) << 16) | ent->esp_param, ang, &k_gte_identity_mtx, &vec);
    } else {
        vec.z = 0;
        vec.y = 0;
        vec.x = 0;
        esp_spawn_basic((type << 24) | ((ent->esp_seq_base + ent->esp_seq_ofs) << 16) | ent->esp_param, ang, part->world_mtx, &vec);
    }
}

s32 ivy_drop_child_tendril(s32 arg0, s32 arg1) {
    void *temp_a2;

    temp_a2 = (void *)(arg0 + 0x2B4);
    if (((*(u8 *)((s8 *)(temp_a2) + (0xE))) >> arg1) & 1) {
        (*(u8 *)((s8 *)(temp_a2) + (0xD))) = 0xC2;
        (*(s8 *)((s8 *)(temp_a2) + (0xF))) = arg1;
        (*(u8 *)((s8 *)(temp_a2) + (0xE))) &= ~(1 << arg1);
        return 0;
    }
    return 1;
}

s32 ivy_check_part_wall_hit(void *arg0, s32 arg1, s32 arg2) {
    return sca_check_actor_collision((*(s32 *)((s8 *)(arg0) + (0x234))) + (arg1 * 0x178) + 0x4C, arg2, 1 << (*(u8 *)((s8 *)(arg0) + (0x1A2))), 0x400);
}

s16 ivy_direction_check(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 actor_calc_turn_step_xz();

    s32 temp_v0;
    u16 temp_s1;

    temp_s1 = (*(u16 *)((s8 *)(arg0) + (0x66)));
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) (temp_s1 + ((*(u8 *)((s8 *)(arg0) + (0x2CD))) << 0xB));
    temp_v0 = actor_calc_turn_step_xz(arg0, arg1, arg2, (s16) arg3) << 0x10;
    (*(u16 *)((s8 *)(arg0) + (0x66))) = temp_s1;
    return temp_v0 >> 0x10;
}

void ivy_update_part_matrices(void *arg0) {
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s1_3;
    s32 temp_s1_4;
    s32 temp_s1_5;
    s32 temp_s2;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, temp_s1);
    temp_s1_2 = temp_s0 + 0x38;
    gte_comp_matrix_asm(temp_s1, temp_s0 + 8, temp_s1_2);
    gte_comp_matrix_asm(temp_s1_2, temp_s0 + 0x180, temp_s0 + 0x1B0);
    gte_comp_matrix_asm(temp_s1_2, temp_s0 + 0x760, temp_s0 + 0x790);
    temp_s1_3 = temp_s0 + 0xD70;
    gte_comp_matrix_asm(temp_s1_2, temp_s0 + 0xD40, temp_s1_3);
    temp_s2 = temp_s0 + 0xEE8;
    gte_comp_matrix_asm(temp_s1_3, temp_s0 + 0xEB8, temp_s2);
    temp_s1_4 = temp_s0 + 0x14C8;
    gte_comp_matrix_asm(temp_s2, temp_s0 + 0x1498, temp_s1_4);
    gte_comp_matrix_asm(temp_s1_4, temp_s0 + 0x1610, temp_s0 + 0x1640);
    temp_s1_5 = temp_s0 + 0x1D98;
    gte_comp_matrix_asm(temp_s2, temp_s0 + 0x1D68, temp_s1_5);
    gte_comp_matrix_asm(temp_s1_5, temp_s0 + 0x1EE0, temp_s0 + 0x1F10);
}

void ivy_position_grabbed_player(IvyGrabPosWork *arg0, IvyGrabPosWork *arg1, s32 arg2) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    IvyGrabPosPart *base;
    IvyGrabPosPart *temp_a2;

    temp_a2 = &arg1->parts[arg1->head_part_idx];
    sv1.vx = arg1->rot_x;
    sv1.vy = ((arg1->rot_y + temp_a2->rot_y) + temp_a2->yaw_ofs + (arg1->facing_flipped << 0xB)) & 0xFFF;
    sv1.vz = arg1->rot_z;
    gte_rot_matrix_yxz(&sv1, &mat);
    sv2.vx = arg2;
    sv2.vz = 0;
    sv2.vy = 0;
    gte_apply_matrix_sv_asm(&mat, &sv2, &sv1);
    arg0->pos_x = arg1->pos_x + sv1.vx;
    arg0->pos_z = arg1->pos_z + sv1.vz;
}

s16 ivy_check_part_to_player(IvyPartDistWork *arg0, u32 arg1, s16 arg2, s32 *arg3) {
    extern s32 gte_sqrt_u32(s32);

    extern IvyPartDistWork g_player_actor;

    s32 sav_x;
    s32 sav_z;
    s32 sav_y;
    s32 dx;
    s32 dz;
    s16 ret;
    IvyPartDistPart *p;
    IvyPartDistWork *pl;

    sav_x = arg0->pos_x;
    sav_z = arg0->pos_z;
    sav_y = arg0->rot_y;
    p = &arg0->parts[arg1];
    arg0->pos_x = p->world_x;
    arg0->pos_z = p->world_z;
    pl = &g_player_actor;
    if (arg1 >= 9U) {
        p = &arg0->parts[arg0->head_part_idx];
        arg0->rot_y += p->yaw_ofs;
    }
    dx = arg0->pos_x - pl->pos_x;
    dz = arg0->pos_z - pl->pos_z;
    *arg3 = gte_sqrt_u32(dx * dx + dz * dz);
    ret = ivy_direction_check(arg0, pl->pos_x, pl->pos_z, arg2);
    arg0->pos_x = sav_x;
    arg0->pos_z = sav_z;
    arg0->rot_y = sav_y;
    return ret;
}

void ivy_check_entity_collision(IvyCollEntity *arg0) {
    extern IvyCollGameState g_game_state;

    IvyCollEntity **p;

    col_update_actor_cylinders(arg0, &arg0->pos_x);
    arg0->coll_hit_idx = 0xFF;
    for (p = g_enemy_ptr_list; p != g_game_state.enemy_list_end; p++) {
        IvyCollEntity *e = *p;
        if (arg0 != e && (e->be_flg & 1)) {
            col_actor_vs_actor(e, arg0);
        }
    }
}
