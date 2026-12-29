/* enemies/em_ivy.c (11 TUs, profile=gcc281_o2_asn64) */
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
    u8 pad0F[1];
    s16 half_hp;
    u8 pad12[0xA];
    void *partner_actor;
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
    IvyInitPart *parts;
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
    void *partner_actor;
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
    s32 flags;
    u8 pad04[4];
    u8 local_mtx[0x30];
    u8 world_mtx[0x14];
    s32 world_pos[3];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[2];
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
    IvyActorWork *partner_actor;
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
    IvyShadowSlot *shadow_slot;
    u8 pad20C[6];
    u16 pod_scale;
    s32 *step_tbl_ptr;
    u8 pad218[0x1C];
    IvyPart *parts;
    u8 pad238[0x18];
    IvyActorWork *grapple_actor;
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
    IvyPart *parts;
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
    IvySpawnEspPart *parts;
    u8 pad238[0x7C];
    u8 target_partner;
} IvySpawnEspWork;
typedef struct {
    u8 pad[0x19D3C];
    IvySpawnEspWork *partner_actor;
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
typedef s32 (*IvyStateArgsFn)(void *, s32, s32);
typedef s32 (*IvyDispatchFn)();
typedef void (*IvyActorFn)(void *);
typedef s32 (*IvyPetalBloomFn)(void *, void *);

extern u8 g_game_state[];
extern u8 g_player_actor[];
extern u8 g_common_flags;
extern IvyStateArgsFn k_ivy_move_state_tbl[];
extern u8 k_ivy_attack_cooldown_tbl[];
extern IvyDispatchFn k_ivy_whip_attack_tbl[];
extern IvyDispatchFn k_ivy_spit_acid_tbl[];
extern u8 k_ivy_spit_cooldown_tbl[];
extern IvyStateArgsFn k_ivy_decapitate_tbl[];
extern void (*k_ivy_ceiling_ambush_tbl[])(void *, s32, s32);
extern IvyActorFn k_ivy_grab_attack_tbl[];
extern IvyDispatchFn k_ivy_vent_emerge_tbl[];
extern void (*k_ivy_damage_weapon_tbl[])(void *);
extern u8 k_ivy_gunshot_fx_part_tbl[];
extern void (*k_ivy_death_weapon_tbl[])(void *, s32, s32);
extern IvyGoreSaveHi g_game_state_save_hi;
extern IvyDispatchFn k_ivy_pl_grab_tbl[];
extern IvyDispatchFn k_ivy_pl_death_tbl[];
extern IvyPetalBloomFn k_ivy_petal_bloom_tbl[];
extern IvyWhipHitGameStateHi g_game_state_hi;
extern IvyWhipHitDef k_ivy_whip_hit_part_tbl[];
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
extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi(void *, void *);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern void actor_trigger_anim_sfx(void *);
extern void esp_spawn_basic(u32, s32, void *, void *);
extern s32 gte_sqrt_u32(s32);
extern s32 pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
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
s32 ivy_check_whip_hit(s32 actor);
s32 ivy_apply_hit_stagger(IvyActorWork *target, u8 hit_side);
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
    if (((IvyUpdateGameState *)g_game_state)->stop_flg & 0x20000000) {
        return;
    }
    if (actor->atk_cooldown_a != 0) {
        actor->atk_cooldown_a = 0;
        actor->spit_cooldown = 0;
    }
    if (actor->invuln_flags & 0x7F) {
        actor->invuln_flags--;
    }
    if (actor->sfx_cooldown != 0) {
        actor->sfx_cooldown--;
    }
    k_ivy_main_state_tbl[actor->routine_0](actor, actor->anim_bank_a, actor->anim_bank_b);
    if (actor->lash_timer != 0) {
        actor->lash_timer--;
        ivy_spawn_esp(actor, k_ivy_fx_part_id_tbl[actor_rand_u8() & 0xF], 9);
    }
    if (actor->bloom_state != 0) {
        ivy_check_entity_collision(actor);
    } else {
        col_resolve_actor_all(actor);
    }
    col_check_actor_bg(actor, 0x400);
    ivy_update_part_matrices(actor);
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
        u32 b = k_ivy_init_substate_tbl[actor->attr_flags & 0xF];
        actor->damage_c = 0;
        actor->damage_b = 0;
        actor->damage_a = 0;
        actor->routine_word = (b << 16) + 0x01000000;
    }
    for (i = 0; i < 12; i++) {
        actor->ai_extra.words[i] = 0;
    }
    actor->vel_x = 0;
    actor->vel_y = 0;
    actor->vel_z = 0;
    if (((GameState *)g_game_state)->s18000.system_flg & 0x20) {
        pen = 0x14;
        actor->hp = k_ivy_easy_hp_tbl[actor_rand_u8() & 0xF];
    } else {
        pen = 0x32;
        actor->hp = k_ivy_normal_hp_tbl[actor_rand_u8() & 0xF];
    }
    actor->hp += actor_rand_u8() & 3;
    if (bitflag_test(&g_common_flags, 0xA4) != 0) {
        actor->hp -= pen;
    }
    actor->hp_thresh_c = 0xD;
    actor->hp_thresh_b = 0xD;
    actor->hp_thresh_a = 0xD;
    s4->half_hp = (s16)actor->hp >> 1;
    if (((u32)actor << 1) & 1U) { actor->vel_x = i; }
    actor->target_actor = &g_common_flags - 0x7BB0;
    actor->head_part_idx = 9;
    i = 0;
    actor->move_flags = 0;
    p = &actor->parts[9];
    actor->be_flg |= 0x0C000000;
    p->sway_step_x = 0xC;
    p->sway_amp = 0x200;
    p->sway_ofs_x = 0;
    p->sway_ofs_y = 0;
    p->sway_step_y = 0;
    p->sway_phase = 0;
    actor->detect_mode = 1;
    actor->col_ofs_x = 0x320;
    actor->col_ofs_z = -0x5DC;
    actor->col_rad = 0x2BC;
    actor->col_height = 0x258;
    actor->col_ofs_y = 0;
    actor->col_depth = 0x5DC;
    actor->col_w = 0x320;
    actor->col_h = 0x320;
    actor->detect_range = 0x320;
    while (i < 26) {
        p = &actor->parts[i];
        p->flags |= 0x8000;
        i++;
    }
    s4->partner_found = em_util_find_active_by_type(actor, &s4->partner_actor, 0x2E, 1);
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
            s32 attr_bit = actor->attr_flags & 0x10;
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
            sub->owner = actor;
            sub->floor_id = actor->floor_id;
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
    actor->attr_flags &= 0xFF0F;
    if (actor->enemy_type == 0x2E) {
        ((GameState *)g_game_state)->s18000.grab_cb_normal = ivy_player_grab_update;
        ((GameState *)g_game_state)->s18000.death_cb_normal = ivy_player_death_update;
    } else {
        ((GameState *)g_game_state)->s18000.grab_cb_poison = ivy_player_grab_update;
        ((GameState *)g_game_state)->s18000.death_cb_poison = ivy_player_death_update;
    }
    switch (actor->attr_flags) {
    case IVY_SPAWN_CEILING_DIST:
    case IVY_SPAWN_CEILING_EVENT:
        actor->anim_state = 0x0C5A0000;
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
        actor->be_flg |= 0x408;
        actor->invuln_flags |= 0x80;
        shadow_alloc_slot(&actor->shadow_slot, 0xFE0C, 0x03840708, 0, actor->parts[10].world_pos);
        break;
    case IVY_SPAWN_POD_DORMANT:
        actor->be_flg &= 0xE7FFFFFF;
        shadow_alloc_slot(&actor->shadow_slot, 0xFD440000, 0x07080384, 0, &actor->pos_x);
        actor->col_ofs_x = 0x64;
        actor->col_ofs_y = -0x12C;
        actor->col_rad = 0x3E8;
        actor->col_height = 0x1F4;
        break;
    default:
        actor->anim_state = 0;
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
        shadow_alloc_slot(&actor->shadow_slot, 0xFE70, 0x03E80898, 0, actor->parts[10].world_pos);
        break;
    }
    actor->be_flg |= 0x800000;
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
    ivy_select_target(actor);
    k_ivy_move_state_tbl[actor->routine.b.r1](actor, anim_a, anim_b);
    ivy_trigger_tendril_lash(actor);
    ivy_update_petal_bloom(actor);
    ik_update_head_yaw_only(actor, (s16) (actor->rot_y + (actor->ai_sub.facing_flipped << 0xB)));
    ivy_apply_petal_rotations(actor);
    actor->ai_sub.saved_r1 = actor->routine.b.r1;
    actor->ai_sub.saved_r2 = actor->routine.b.r2;
    actor->ai_sub.saved_r3 = actor->routine.b.r3;
    if (sub->has_partner != 0) {
        if (sub->partner_actor->hp < 0) {
            sub->has_partner = 0U;
        }
    }
    if ((((IvyMoveGameState *)g_game_state)->ivy_global_flg & 0x20) && (((IvyMoveGameState *)g_game_state)->player_hp > 0)) {
        ((IvyMoveGameState *)g_game_state)->ivy_global_flg &= 0xFFDF;
    }
}

void ivy_idle(IvyIdleWork *actor, s32 anim_a, s32 anim_b) {
    IvyIdleWork *pl;

    if (actor->target_partner != 0) {
        pl = ((IvyIdleGameState *)g_game_state)->partner_actor;
    } else {
        pl = (IvyIdleWork *)g_player_actor;
    }
    switch (actor->routine_sub.b.b0) {
    case IVY_IDLE_INIT:
        if (actor->attr_flags == 0x6002) {
            if (actor->ai_timer == 0) {
                return;
            }
            actor->attr_flags &= 0xFFF;
        }
        actor->routine_sub.b.b0 = 1;
        actor->atk_cooldown_a = 1;
        actor->spit_cooldown = 3;
        actor->anim_state = ((actor->facing_flipped * 13) << 24) + 0x3F00;
        actor->move_flags |= 2;
        ((IvyIdleGameState *)g_game_state)->ivy_global_flg &= 0xFFBF;
        actor->bloom_state = 1;
    case IVY_IDLE_WAIT_RANGE:
        if ((actor->target_partner ? (actor->dist_to_partner & 0x3FFFFFFF) : actor->dist_to_player) < 10000) {
            if (pl->hp >= 0) {
                actor->routine_sub.b.b0 = 2;
                actor->idle_timer = 30;
                actor->atk_cooldown_a = 3;
                actor->spit_cooldown = 3;
                actor->move_flags &= 0xFD;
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
    skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
    ivy_check_half_hp_bloom(actor);
    ivy_check_burn_death(actor);
}

void ivy_check_burn_death(IvyActorWork *actor) {
    if (actor->ai_sub.burn_flags == 0x8000) {
        if (actor->ai_sub.charred_flag == 0) {
            actor->routine.w = 0x030A0000;
            return;
        }
        actor->routine.w = 0x07000000;
    }
}

void ivy_walk(IvyWalkWork *actor, s32 anim_a, s32 anim_b) {
    IvyWalkWork *target;
    IvyWalkSub *sub;

    if (actor->ai_sub.target_partner != 0) {
        target = ((IvyWalkGameState *)g_game_state)->partner_actor;
    } else {
        target = (IvyWalkWork *)g_player_actor;
    }
    sub = &actor->ai_sub;
    switch (actor->routine.b.b2) {
    case IVY_WALK_INIT:
        if (actor->attr_flags == 0x6002) {
            if (actor->ai_timer == 0) {
                return;
            }
            actor->attr_flags &= 0xFFF;
        }
        actor->routine.b.b2 = 1;
        actor->anim_state = ((actor->facing_flipped * 0xD + 1) << 24) + 0x3F00;
        actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
        actor->move_flags &= ~2;
        sub->atk_cooldown_a = 3;
        sub->spit_cooldown = 3;
        ((IvyWalkGameState *)g_game_state)->ivy_global_flg &= ~0x40;
        actor->be_flg &= ~4;
        sub->bloom_state = 0;
        actor->ai_sub.turn_cooldown = 0;
        break;
    case IVY_WALK_ADVANCE:
        blk_path_update_enemy_route(actor, &target->pos_x, 0, 0);
        actor->rot_y += ivy_direction_check(actor, actor->route_tgt_x, actor->route_tgt_z, 6);
        actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
        actor_apply_local_vel_xz(actor, 0);
        if (sub->walk_timer == 0) {
            actor->routine.b.b2 = 2;
        }
        if (sub->turn_cooldown >= 0x79) {
            actor->routine.b.b1 = 3;
            actor->routine.h.h2 = 0;
        }
        break;
    case IVY_WALK_PAUSE_START:
        actor->routine.b.b2 = 3;
        actor->walk_wait_timer = 0x5A;
    case IVY_WALK_PAUSE_WAIT:
        blk_path_update_enemy_route(actor, &target->pos_x, 0, 0);
        actor->rot_y += ivy_direction_check(actor, actor->route_tgt_x, actor->route_tgt_z, 6);
        sub->walk_phase = 0;
        actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
        if (--actor->walk_wait_timer == 0) {
            actor->routine.b.b2 = 1;
            actor->ai_sub.turn_cooldown = 0;
        }
        break;
    }
    ivy_walk_check_transitions(actor);
}

void ivy_walk_check_transitions(IvyWalkTransWork *actor) {
    IvyWalkTransWork *target;
    s32 dist;
    s16 r;

    if (actor->target_partner != 0) {
        target = ((IvyWalkTransGameState *)g_game_state)->partner_actor;
    } else {
        target = (IvyWalkTransWork *)g_player_actor;
    }
    if (actor->target_partner != 0) {
        dist = actor->dist_to_partner & 0x3FFFFFFF;
    } else {
        dist = actor->dist_to_player;
    }
    actor_trigger_anim_sfx(actor);
    actor->rot_y = (u16)(actor->rot_y + 0x800) + (actor->facing_flipped << 11);
    r = actor_calc_turn_step_xz(actor, target->pos_x, target->pos_z, 0x200);
    actor->rot_y = (u16)(actor->rot_y - 0x800) - (actor->facing_flipped << 11);
    if (dist < 3000 && r == 0 && actor->turn_dir == 0) {
        actor->routine_1 = 2;
        actor->routine_sub = 0;
    }
    if (target->hp < 0) {
        actor->routine_1 = 0;
        actor->routine_sub = 0;
    }
    ivy_select_attack(actor);
    ivy_check_half_hp_bloom(actor);
    ivy_check_burn_death(actor);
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

void ivy_select_attack(void *actor_raw) {
    IvyAttackActor *actor = (IvyAttackActor *)actor_raw;
    s32 part_dist;
    IvyAttackActor *target;
    IvyAttackSub *sub;
    s32 dist;
    s16 ang;
    s16 res;

    target = (actor->sub.target_idx != 0) ? (IvyAttackActor *)((IvySelectAtkGameState *)g_game_state)->partner_actor : (IvyAttackActor *)g_player_actor;
    sub = &actor->sub;
    dist = (actor->sub.target_idx != 0) ? (actor->partner_dist & 0x3FFFFFFF) : actor->player_dist;
    if (target->hp < 0) {
        return;
    }
    if (((IvySelectAtkGameState *)g_game_state)->ivy_global_flg & 0x80) {
        sub->grab_cd = 0x1E;
        sub->whip_cd = 0x1E;
        return;
    }
    {
        s16 res0;
        IvyPartRotY *pt = &actor->parts[actor->head_part_idx];
        ang = pt->rot_y;
        if (sub->target_idx == 0 && (((IvySelectAtkGameState *)g_game_state)->ivy_global_flg & 0x20) && !(actor->sub.burn_flags & 0x8000) && sub->flipped == 0) {
            res0 = actor_calc_turn_step_xz(actor, target->pos_x, target->pos_z, (s16)((actor->sub.flipped << 11) + 0x100));
            if (dist < 0xA8D && res0 == 0 && target->hp == 0) {
                actor->ai_state = 6;
                actor->sub_state = 0;
                target->hp = -1;
                actor->invuln_flags |= 0x80;
            }
        } else if (sub->has_partner == 0 || sub->partner->sub.flipped != 0 || !(((IvySelectAtkGameState *)g_game_state)->ivy_global_flg & 0x20)) {
            if (sub->grab_cd == 0) {
                s16 r1 = ivy_check_part_to_player(actor, 0xB, 1, &part_dist);
                res = ivy_check_part_to_player(actor, 0xB, 0x200, &part_dist);
                if (part_dist < 0x5DD && res == 0 && ((0x800 - ang) * r1) >= 0 && !(actor->sub.burn_flags & 0x8000) && sub->target_idx == 0 && !(target->invuln_flags & 0x80)) {
                    actor->ai_state = 0xA;
                    actor->sub_state = 0;
                    ((IvySelectAtkGameState *)g_game_state)->ivy_global_flg |= 0x80;
                    pad_rumble_add_small(3, 0);
                    pad_rumble_add_large(6, 0x96, 0);
                    return;
                }
            }
            actor->yaw += ang;
            res = ivy_direction_check(actor, target->pos_x, target->pos_z, 0x100);
            actor->yaw -= ang;
            if (dist < 0xFA1 && res == 0 && sub->whip_cd == 0 && !(((IvySelectAtkGameState *)g_game_state)->ivy_global_flg & 0x40) && target->main_state == 1 && target->ai_state != 2) {
                actor->ai_state = 4;
                actor->sub_state = 0;
                return;
            }
            actor->yaw += ang;
            res = ivy_direction_check(actor, target->pos_x, target->pos_z, 0x100);
            actor->yaw -= ang;
            if (dist >= 0xFA0 && dist < 0x2329 && res == 0 && sub->spit_cd == 0 && !(actor->sub.burn_flags & 0x8000)) {
                actor->ai_state = 5;
                actor->sub_state = 0;
                sub->spit_mode = 0;
            }
        }
    }
}

void ivy_turn_around(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r2 == 0) {
        ivy_turn_step(actor, anim_a, anim_b);
        return;
    }
    ivy_turn_pivot(actor, anim_a, anim_b);
}

void ivy_turn_step(IvyTurnStepWork *actor, s32 anim_a, s32 anim_b) {
    IvyTurnStepSub *sub = &actor->sub;

    if (actor->routine_3 == 0) {
        actor->routine_3 = 1;
        actor->move_flags |= 2;
        actor->anim_state = ((actor->facing_flipped * 13 + 7) << 24) + 0x3F00;
        actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
        ((IvyTurnStepGameState *)g_game_state)->ivy_global_flg &= 0xFFBF;
        actor->be_flg &= ~4;
        sub->bloom_state = 1;
    } else {
        actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
        if (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40) != 0) {
            ivy_finish_turn_flip(actor);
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
        target = (IvyActorWork *)((IvyTurnFlipGameState *)g_game_state)->partner_actor;
        ai = &actor->ai_sub;
    } else {
        target = (IvyActorWork *)g_player_actor;
        ai = &actor->ai_sub;
    }
    col_x = -0x320;
    flipped = ai->facing_flipped ^ 1;
    ai->facing_flipped = flipped;
    if (flipped == 0) {
        col_x = 0x320;
    }
    actor->col_ofs_x = col_x;
    ai->turn_lock_timer = 0x3C;
    actor->routine.b.r1 = 1;
    actor->routine.h.h2 = 0;
    actor->move_flags &= 0xFD;
    ivy_check_half_hp_bloom(actor);
    if (((target->routine.w & 0xFFFF0000) == 0x01020000) && ((0xBD0 >> (actor_rand_u8() & 0xF)) & 1)) {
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
        ((IvyTurnPivotGameState *)g_game_state)->ivy_global_flg &= 0xFFBF;
        actor->anim_state.w = ((actor->ai_sub.facing_flipped * 0xD) + 5) << 0x18;
    }
    cur_col_x = actor->col_ofs_x;
    if (p->facing_flipped != 0) {
        next_col_x = cur_col_x + 0x2B;
    } else {
        next_col_x = cur_col_x - 0x2B;
    }
    actor->col_ofs_x = next_col_x;
    if (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40) != 0) {
        actor->ai_sub.whip_cd = k_ivy_attack_cooldown_tbl[actor_rand_u8() & 7];
        ivy_finish_turn_flip(actor);
    }
}

void ivy_rotate_unstuck(IvyRotateUnstuckWork *actor, s32 anim_a, s32 anim_b) {
    IvyRotateUnstuckWork *p;

    if (actor->target_partner != 0) {
        p = ((IvyRotateUnstuckGameState *)g_game_state)->partner_actor;
    } else {
        p = (IvyRotateUnstuckWork *)g_player_actor;
    }
    if (actor->sub.parts.sub_state == 0) {
        actor->sub.parts.sub_state = 1;
        actor->turn_timer = -ivy_direction_check(actor, p->pos_x, p->pos_z, 1);
        if (actor->turn_timer == 0) {
            actor->turn_timer = (actor_rand_u8() & 1) ? 1 : -1;
        }
        actor->turn_step = 0x400;
        actor->turn_timer *= 6;
    }
    actor->rot_y += actor->turn_timer;
    actor->turn_step -= 6;
    actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
    skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
    if (actor->turn_step < 0) {
        actor->routine_1 = 1;
        actor->sub.half = 0;
    }
    ivy_walk_check_transitions(actor);
}

void ivy_whip_attack(IvyActorWork *actor) {
    k_ivy_whip_attack_tbl[actor->routine.b.r2]();
    ivy_check_burn_death(actor);
}

void ivy_whip_start(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    actor->routine.b.r2 = 1;
    actor->ai_sub.whip_hit_window = 0xF;
    actor->anim_state.w = (((actor->ai_sub.facing_flipped * 0xD) + 2) << 0x18) + 0x3F00;
    actor->move_flags &= 0xFD;
    actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
    skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
    actor->vel_z = 0;
    actor->vel_x = 0;
    ((IvyWhipStartGameState *)g_game_state)->ivy_global_flg |= 0x40;
    actor->action_sub_cnt = 0;
    actor->ai_sub.lash_cd = 0x5A;
    actor->ai_sub.bloom_state = 0;
}

void ivy_whip_swing(IvyWhipSwingWork *actor, s32 anim_a, s32 anim_b) {
    IvyWhipSwingWork *p;
    s16 r;
    u32 flags;

    if (actor->target_partner != 0) {
        p = ((IvyWhipSwingGameState *)g_game_state)->partner_actor;
    } else {
        p = (IvyWhipSwingWork *)g_player_actor;
    }
    actor_calc_turn_step_xz(actor, p->pos_x, p->pos_z, 0x40);
    ivy_direction_check(actor, p->pos_x, p->pos_z, 0x300);
    actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
    r = skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
    actor_apply_local_vel_xz(actor, 0);
    actor->col_ofs_x -= actor->vel_x;
    flags = *actor->step_tbl_ptr;
    actor_trigger_anim_sfx(actor);
    if ((flags & 0x10000) && actor->whip_hit_done == 0) {
        actor->whip_hit_done = ivy_check_whip_hit(actor);
    }
    if (flags & 0x20000) {
        s32 hit;
        ((IvyWhipSwingGameState *)g_game_state)->ivy_global_flg &= ~0x40;
        actor->whip_sub_a++;
        actor->whip_sub_b++;
        hit = 0;
        if (ivy_check_part_wall_hit(actor, 17, 40) != 0 || ivy_check_part_wall_hit(actor, 23, 40) != 0) {
            hit = 1;
        }
        if (hit != 0) {
            actor->routine_sub = 0x200;
        }
    }
    if (r != 0) {
        ivy_whip_finish(actor);
    }
}

void ivy_whip_finish(IvyActorWork *actor) {
    s16 col_x;
    s8 grab_delay;
    IvyAiSub *sub;

    sub = &actor->ai_sub;
    sub->whip_cd = k_ivy_attack_cooldown_tbl[actor_rand_u8() & 7];
    sub->spit_cd = k_ivy_attack_cooldown_tbl[actor_rand_u8() & 7] + 0x1E;
    grab_delay = 0;
    if (actor->action_sub_cnt != 0) {
        grab_delay = 0xF;
    }
    sub->grab_cd = grab_delay;
    col_x = -0x320;
    if (actor->ai_sub.facing_flipped == 0) {
        col_x = 0x320;
    }
    actor->col_ofs_x = col_x;
    actor->routine.b.r1 = 1;
    actor->routine.h.h2 = 0;
    ivy_check_half_hp_bloom(actor);
}

void ivy_whip_recoil(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r3 == 0) {
        actor->routine.b.r3 = 1U;
        actor->anim_state.w = (((actor->ai_sub.facing_flipped * 0xD) + 6) << 0x18) + 0x3F00;
    }
    actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
    if (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40) != 0) {
        ivy_whip_finish(actor);
    }
    actor_apply_local_vel_xz(actor, 0);
    if ((*actor->step_tbl_ptr & 0x10000) && (actor->action_sub_cnt == 0)) {
        actor->action_sub_cnt = ivy_check_whip_hit(actor);
    }
}

void ivy_spit_acid(IvyActorWork *actor) {
    k_ivy_spit_acid_tbl[actor->routine.b.r2]();
}

void ivy_spit_start(IvyActorWork *actor) {
    u8 spit_type;
    IvyAiSub *sub;

    sub = &actor->ai_sub;
    spit_type = sub->spit_mode;
    if (actor->enemy_type != 0x2E) {
        spit_type += 8;
    }
    sub->spit_param = spit_type;
    sub->lash_cd = 0x5A;
    actor->be_flg &= ~4;
    sub->bloom_state = 0;
    actor->routine.h.h2 = 0x100;
    actor->anim_state.w = (actor->ai_sub.facing_flipped * 0x0D000000) + 0x3F00;
    if (sub->petal_active == 0) {
        actor->routine.h.h2 = 0x200;
        sub->petal_bloom_state = 1;
        sub->petal_bloom_done = 0;
        sub->petal_bloom_speed = 0x20;
    }
}

void ivy_spit_closed_shoot(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    SVECTOR sv;
    s32 flag;
    IvyPart *parts;
    s32 ang;

    skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
    flag = *actor->step_tbl_ptr;
    if (actor->routine.b.r3 == 0) {
        if (flag & 0x10000) {
            actor->routine.b.r3 = 1;
            parts = actor->parts;
            {
                u32 off = (u8)actor->head_part_idx * sizeof(IvyPart);
                ang = (s16)actor->rot_y + ((IvyPart *)((u8 *)parts + off))->rot_y + (actor->ai_sub.facing_flipped << 11);
            }
            sv.vz = 0;
            sv.vy = 0;
            sv.vx = 0;
            esp_spawn_basic((actor->ai_sub.spit_param << 16) | 0x1D000C00, (s16)ang, parts[11].world_mtx, &sv);
            sndmgr_queue_actor_sfx(3, actor);
        }
    } else if (flag & 0x20000) {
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
        actor->routine.b.r3 = 2U;
        p->petal_bloom_state = 2;
        p->petal_bloom_done = 0;
        p->petal_bloom_speed = 0x20;
        parts = actor->parts;
        a = actor->rot_y;
        c = actor->ai_sub.facing_flipped;
        b = (u16)parts[9].rot_y;
        p2 = parts[11].world_mtx;
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0;
        esp_spawn_basic((actor->ai_sub.spit_param << 0x10) | 0x1D000C00, (s16)(a + b + (c << 0xB)), p2, &sv);
        sndmgr_queue_actor_sfx(3, actor);
        break;
    case IVY_SPIT_WAIT_CLOSE:
        if (p->petal_bloom_done != 0) {
            ivy_spit_finish(actor, anim_a, anim_b);
        }
        break;
    }
    skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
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
    actor->ai_sub.spit_cd = base_cd + 0x3C;
}

void ivy_decapitate_attack(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    k_ivy_decapitate_tbl[actor->routine.b.r2](actor, anim_a, anim_b);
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
        actor->anim_state = (actor->facing_flipped * 0x0D000000) + 0x3F00;
        ((IvyDecapAlignGameState *)g_game_state)->ivy_global_flg |= 0x40;
        actor->be_flg &= ~4;
        p_pl->grapple_actor = actor;
        p_pl->anim_bank_a = actor->anim_bank_a;
        p_pl->routine.w = 0x06000000;
        p_pl->anim_bank_b = actor->anim_bank_b;
        p_pl->invuln_flags |= 0x80;
        ((IvyDecapAlignWork *)g_player_actor)->be_flg |= 0x42;
        p_pl->vel_x = 0x64;
        p_pl->vel_z = 0;
        sndmgr_queue_actor_sfx(0xC, actor);
    }
    skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
    dir = actor_calc_turn_step_xz(p_pl, actor->pos_x.w, actor->pos_z.w, 0x100);
    if (dir != 0) {
        p_pl->rot_y += dir;
    } else {
        flag |= 1;
    }
    if (actor->dist_to_player >= 0x5DDU) {
        actor_apply_local_vel_xz(p_pl, (s16)actor_atan2_xz(p_pl->pos_x.h.lo, p_pl->pos_z.h.lo, actor->pos_x.h.lo, actor->pos_z.h.lo) - (s16)p_pl->rot_y);
    } else {
        flag |= 2;
    }
    if (flag == 3) {
        actor->routine.h.h2 = 0x100;
        actor->spit_cooldown = 0xFF;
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
        actor->anim_state.w = 0x08003F00;
        actor->routine.b.r3 = 1U;
        actor->ai_sub.petal_active = 0;
        actor->rot_y += (actor->ai_sub.facing_flipped << 0xB);
        actor_sync_grapple_origin(p, anim_a, anim_b, 0);
        {
            u16 ang = actor->rot_y;
            p->state_b1 = 1;
            p->state_b2 = 0;
            p->state_b3 = 0;
            p->yaw = ang + 0x800;
        }
        ((IvyDecapLiftGameState *)g_game_state)->system_flg |= 0x04000100;
        pad_rumble_add_small(3, 0);
        pad_rumble_add_small(4, 8);
        pad_rumble_add_small(3, 0x14);
        pad_rumble_add_large(0x14, 0xC8, 0);
        pad_rumble_add_ramp(0x1E, 0xC8, 0x32, 0x14);

    case IVY_DECAP_LIFT_RAISE:
        if (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40) != 0) {
            actor->routine.b.r3 = 2U;
            actor->anim_state.w = 0x09003F00;
            return;
        }
        return;
    case IVY_DECAP_LIFT_HOLD:
        if (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40) != 0) {
            actor->routine.h.h2 = 0x200;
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
        actor->routine_3 = 1;
        actor->anim_state = 0x0A003F00;
        pad_rumble_add_large(0x14, 0x78, 0);
        pad_rumble_add_ramp(0x1E, 0x78, 0x28, 0x14);
    case IVY_DECAP_BITE_CHOMP:
        if (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40) != 0) {
            actor->routine_3 = 2;
            actor->anim_state = 0x3F00;
        }
        flags = *actor->step_tbl_ptr;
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
                    ((IvyDecapPart *)((u8 *)pl->parts + off))->flags &= ~1;
                }
            }
            sndmgr_queue_actor_sfx(7, actor);
            ivy_spawn_esp(pl, 8, 8);
        }
        if (flags & 0x20000) {
            ivy_spawn_esp(actor, (u8)((actor_rand_u8() & 0xFF) % 3 + 0xB), 4);
            if (!(actor_rand_u8() & 3)) {
                ivy_spawn_esp(actor, (u8)((actor_rand_u8() & 0xFF) % 3 + 0xB), 5);
            }
        }
        if (flags & 0x40000) {
            ivy_spawn_esp(pl, 8, 8);
        }
        break;
    case IVY_DECAP_BITE_IDLE:
        actor->petal_mode = 1;
        actor->petal_angle = 0x100;
        if (!(actor_rand_u8() & 0xF)) {
            ivy_spawn_esp(actor, (u8)((actor_rand_u8() & 0xFF) % 3 + 0xB), 4);
        }
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
        break;
    }
}

void ivy_bloom_open(IvyBloomWork *actor, s32 anim_a, s32 anim_b) {
    IvyBloomSub *sub = &actor->sub;

    if (actor->routine.b.r2 == 0) {
        actor->routine.b.r2 = 1;
        actor->anim_state = ((actor->facing_flipped * 13) << 24) + 0x3F00;
        actor->move_flags |= 2;
        sub->saved_r1 = 1;
        sub->saved_r2 = 0;
        sub->saved_r3 = 8;
        ((IvyBloomGameState *)g_game_state)->ivy_global_flg &= 0xFFBF;
        sub->bloom_state = 0;
    } else {
        if ((actor_rand_u8() & 7) == 0) {
            ivy_spawn_esp(actor, (actor_rand_u8() & 0xFF) % 3 + 11, 4);
        }
        if (sub->saved_r2 != 0) {
            actor->routine.w = 0x01010000;
            actor->invuln_flags &= 0x7F;
        }
    }
    skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40);
}

void ivy_ceiling_ambush(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    k_ivy_ceiling_ambush_tbl[actor->routine.b.r2](actor, anim_a, anim_b);
    actor->ai_sub.lash_slot_timers[0] = 1;
    actor->ai_sub.lash_slot_timers[1] = 1;
}

void ivy_ceiling_wait(IvyActorWork *actor) {
    IvyActorWork *target;

    if (actor->ai_sub.target_partner != 0) {
        target = (IvyActorWork *)((IvyCeilingGameState *)g_game_state)->partner_actor;
    } else {
        target = (IvyActorWork *)g_player_actor;
    }
    actor->move_flags = 1;
    actor->head_part_idx = 0;
    if (actor->attr_flags == 0x6005) {
        if (actor->script_trigger != 0) {
            actor->routine.h.h2 = 0x100;
        }
    } else if ((actor->ai_sub.target_partner != 0 && (actor->dist_to_partner & 0x3FFFFFFF) < 0xFA0U) ||
               (actor->ai_sub.target_partner == 0 && actor->dist_to_player < 0xFA0U)) {
        if (target->hp >= 0) {
            actor->routine.h.h2 = 0x100;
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
        actor->vel_y = 0xF0;
        actor->ai_sub.bloom_state = 0;
        actor->be_flg = (actor->be_flg & ~0x400) | 4;
    }
    next_vel_y = actor->vel_y + 0x50;
    actor->vel_y = next_vel_y;
    if ((s16) next_vel_y >= 0x281) {
        actor->vel_y = 0x280;
    }
    actor_apply_local_vel_yz(actor, 0, 0);
    if (actor->pos_y >= actor->ground_y) {
        actor->routine.h.h2 = 0x200;
        actor->be_flg &= ~8;
        actor->attr_flags &= 0xFFF;
        actor->pos_y = actor->ground_y;
        sndmgr_queue_actor_sfx(0xA, actor);
    }
}

void ivy_ceiling_land(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    u8 step;

    step = actor->routine.b.r3;
    switch (step) {                              
    case IVY_CEIL_LAND_INIT:
        actor->phase_timer = 0xF;
        actor->routine.b.r3 = 1U;
        actor->head_part_idx = 9;
        actor->move_flags &= 0xFE;
        
    case IVY_CEIL_LAND_IMPACT:
        if ((skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40) != 0) || (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40) != 0)) {
            actor->routine.b.r3 = 2U;
            actor->anim_state.w = 0x0C000000;
            skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x10040);
            actor->ai_sub.tendril_cmd = 0x44;
            actor->ai_sub.tendril_slot = 3;
            return;
        }
        return;
    case IVY_CEIL_LAND_RECOVER:
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x10040);
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x10040);
        if (*actor->step_tbl_ptr & 0x20000) {
            actor->routine.b.r1 = 1;
            actor->routine.h.h2 = 0;
            actor->invuln_flags &= 0x7F;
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
        actor->be_flg |= 0x804;
        actor->anim_state.w = (((actor->ai_sub.facing_flipped * 0xD) + 0xC) << 0x18) + 0x760000;
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x100);
        sub->tendril_cmd = 9;
        sub->tendril_slot = 3;
        sub->petal_angle = 0x60;
        sub->petal_active = 1;
        sub->charred_flag = 1;
        actor->pod_scale = 0x1000;
        break;
    case IVY_POD_PULSE_EXPAND:
        grow_scale = actor->pod_scale + 4;
        actor->pod_scale = grow_scale;
        if ((s16) grow_scale >= 0x1101) {
            actor->routine.b.r2 = 2U;
            actor->pod_scale = 0x1100;
        }
        break;
    case IVY_POD_PULSE_SHRINK:
        shrink_scale = actor->pod_scale - 4;
        actor->pod_scale = shrink_scale;
        if ((s16) shrink_scale < 0x1001) {
            actor->routine.b.r2 = 1U;
            actor->pod_scale = 0x1000;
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
        actor->grab_timer = 30;
        actor->spray_timer = 45;
        actor->grab_hold_timer = 131;
        actor->atk_cooldown_a = 5;
        actor->spit_cooldown = 3;
        actor->petal_mode = 0;
        actor->grab_phase = 90;
        actor->anim_state = ((actor->facing_flipped * 13 + 8) << 24) + 0x3F00;
        actor->grab_sub = tmp;
        actor->move_flags |= 2;
        s1->grapple_actor = actor;
        s1->anim_bank_a = actor->anim_bank_a;
        s1->routine.w = 0x05000000;
        s1->anim_bank_b = actor->anim_bank_b;
        s1->invuln_flags |= 0x80;
        s1->be_flg |= 0x42;
        actor_sync_grapple_origin(s1, anim_a, anim_b, 0);
        sndmgr_queue_actor_sfx(13, actor);
    }
    turn = actor_calc_turn_step_xz(s1, actor->pos_x, actor->pos_z, 0x100);
    if (turn != 0) {
        s1->rot_y += turn;
    }
    if (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40) != 0) {
        actor->routine.h.h2 = 0x100;
        s1->rot_y = actor->rot_y + ((actor->facing_flipped ^ 1) << 11);
    }
}

void ivy_grab_acid_spray(IvyGrabSprayWork *actor, s32 anim_a, s32 anim_b) {
    SVECTOR vec;
    IvyGrabSprayWork *pl = (IvyGrabSprayWork *)g_player_actor;
    s32 r;

    switch (actor->st.b.routine_3) {
    case IVY_GRAB_SPRAY_INIT:
        actor->st.b.routine_3 = 1;
        actor->atk_cooldown_a = 3;
        actor->spit_cooldown = 3;
        actor->anim_state.w = ((actor->facing_flipped * 13 + 9) << 24) + 0x3F00;
    case IVY_GRAB_SPRAY_WAIT:
        if (--actor->spray_timer == 0) {
            actor->st.b.routine_3 = 2;
            actor->grab_hold_timer--;
        }
        break;
    case IVY_GRAB_SPRAY_START:
        if ((((IvyGrabSprayGameState *)g_game_state)->ivy_global_flg & 0x20) && actor->facing_flipped == 0) {
            actor->routine_1 = 6;
            actor->st.w = 0x200;
            actor_sync_grapple_origin(pl, anim_a, anim_b, 0);
            ivy_decapitate_bite(actor, anim_a, anim_b);
            pl->routine_0 = 6;
            pl->routine_1 = 2;
            pl->st.b.routine_2 = 0;
            pl->st.b.routine_3 = 0;
            ((IvyGrabSprayGameState *)g_game_state)->system_flg |= 0x04000100;
            return;
        }
        actor->st.b.routine_3 = 3;
        actor->spray_cnt = 3;
        actor->acid_tick = 1;
        sndmgr_queue_actor_sfx(3, actor);
    case IVY_GRAB_SPRAY_STREAM:
        if (--actor->acid_tick == 0) {
            IvyPart *p = actor->parts;
            vec.vx = actor->facing_flipped ? -0xC8 : 0xC8;
            vec.vy = -0x1C2;
            vec.vz = 0;
            esp_spawn_basic(0x1D030C00, (s16)(actor->rot_y + (actor->facing_flipped << 11)), p[11].world_mtx, &vec);
            actor->acid_tick = 4;
            if (--actor->spray_cnt == 0) {
                actor->st.b.routine_3 = 1;
                actor->spray_timer = 0x19;
                r = pl_apply_damage(0x14, 0);
                if (r != 2) {
                    pl->st.b.routine_2 = 2;
                    pl->st.b.routine_3 = 0;
                    if (r != 0) {
                        ((IvyGrabSprayGameState *)g_game_state)->ivy_global_flg |= 0x20;
                    }
                } else {
                    pl->be_flg &= ~0x42;
                    ivy_apply_kill(pl);
                    actor->col_rad = 0x12C;
                    actor->col_height = 0x12C;
                    actor->st.w = 0x200;
                    actor->be_flg |= 4;
                    actor->be_flg &= ~2;
                }
            }
        }
        break;
    }

    if (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40)) {
        actor->anim_state.b.b2 = 0x3F;
    }
    actor->grab_timer -= actor_check_struggle_input();
    if ((actor->grab_timer < 0 && pl->hp >= 0) || !(actor->grab_hold_timer & 0x7F)) {
        actor->st.w = 0x200;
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
        actor->anim_state.w = (((actor->ai_sub.facing_flipped * 0xD) + 0xB) << 0x18) + 0x3F00;
        sub->petal_active = sub->spit_param;
    }
    if (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40) != 0) {
        actor->routine.b.r1 = 1;
        actor->routine.h.h2 = 0;
        sub->whip_cd = 0x1E;
        sub->spit_cd = 0x1E;
        sub->grab_cd = 0x2D;
        ((IvyGrabRelGameState *)g_game_state)->ivy_global_flg &= 0xFF7F;
        actor->ai_sub.bloom_state = 0;
        actor->be_flg &= ~0x42;
    }
}

void ivy_vent_emerge(IvyActorWork *actor) {
    k_ivy_vent_emerge_tbl[actor->routine.b.r2]();
}

void ivy_vent_wait(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r3 == 0) {
        actor->routine.b.r3 = 1U;
        actor->anim_state.w = 0x0C000000;
        actor->move_flags |= 2;
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x10040);
        actor->ai_sub.tendril_cmd = 8;
        actor->ai_sub.tendril_slot = 3;
    }
    if (bitflag_test(&g_common_flags, 0x5F) != 0) {
        actor->routine.h.h2 = 0x100;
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
        actor->phase_timer = 0x33;
        
    case IVY_VENT_STAND_RISE:
        if (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x10040) != 0) {
            actor->anim_state.w = 0x7F00;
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
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x20);
        if (actor->script_trigger != 0) {
            actor->routine.b.r1 = 1;
            actor->routine.h.h2 = 0;
            actor->ai_sub.vent_turn_cd = 0;
            actor->attr_flags &= 0xFFF;
            sub->spit_cd = 0x2D;
        }
        break;
    }
}

void ivy_damage(IvyActorWork *actor) {
    s32 idx = actor->routine.b.r1 - 1;
    k_ivy_damage_weapon_tbl[idx](actor);
    ivy_trigger_tendril_lash(actor);
    ivy_update_petal_bloom(actor);
    ik_update_head_yaw_only(actor, (s16) (actor->rot_y + (actor->ai_sub.facing_flipped << 0xB)));
    ivy_apply_petal_rotations(actor);
}

void ivy_damage_light(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    u8 prev_r1;

    if (actor->ai_sub.charred_flag == 0) {
        actor->ai_sub.tendril_cmd = 6;
        actor->ai_sub.tendril_slot = 3;
    }
    if (actor->routine.b.r1 != 1) {
        if (((actor->hit_count % 3) & 0xFF) || (actor->ai_sub.charred_flag != 0)) {
            ivy_spawn_esp(actor, 0xA, 1);
        } else {
            ivy_spawn_esp(actor, ((actor_rand_u8() & 1) * 4) | 3, 1);
        }
    }
    if (actor->routine.b.r1 != 0x10) {
        sndmgr_queue_actor_sfx(2, actor);
    }
    actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
    prev_r1 = actor->ai_sub.saved_r1;
    if (prev_r1 != 0) {
        actor->routine.w = (prev_r1 << 0x10) + (actor->ai_sub.saved_r2 << 8) + actor->ai_sub.saved_r3 + 0x01000000;
        return;
    }
    actor->routine.w = 0x01010000;
    actor->ai_sub.tendril_cmd = 3;
    actor->ai_sub.tendril_slot = 3;
    actor->move_flags &= 0xFD;
}

void ivy_damage_knockback(IvyDmgKnockbackWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->knockback_flag != 0) {
        ivy_damage_light(actor, anim_a, anim_b);
        return;
    }
    if (actor->routine.b.r2 == 0) {
        actor->routine.h.h2 = 0x100;
        ((IvyDmgKnockbackGameState *)g_game_state)->ivy_global_flg &= ~0x40;
        { s32 t = actor_same_facing_hemi(actor, (s32 *)g_player_actor) & 0xFF; s32 b = actor->facing_flipped * 13 + 3; actor->anim_state = (t + b) << 24; }
        actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
        skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x400);
        actor->saved_be_flg = 0;
        actor->saved_rot_y = 0;
        if (actor->knockback_flag == 0) {
            actor->atk_cooldown_a = 6;
            actor->spit_cooldown = 3;
        }
        if ((actor->hit_count % 3) != 0 || actor->knockback_flag != 0) {
            ivy_spawn_esp(actor, 10, 0);
        } else {
            ivy_spawn_esp(actor, ((actor_rand_u8() & 1) << 2) | 3, 0);
        }
        sndmgr_queue_actor_sfx(11, actor);
        actor->be_flg &= ~4;
        return;
    }
    actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
    if (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x400) != 0) {
        if (actor->knockback_flag == 0) { actor->routine.w = 0x01010000; } else { actor->routine.w = 0x01090000; }
        actor->col_ofs_x = (actor->facing_flipped == 0) ? 800 : -800;
        return;
    }
    actor_apply_local_vel_xz(actor, 0);
}

void ivy_damage_gunshot(IvyActorWork *actor) {
    if (actor->ai_sub.charred_flag == 0) {
        actor->ai_sub.tendril_cmd = 6;
        actor->ai_sub.tendril_slot = 3;
    }
    ivy_spawn_esp(actor, k_ivy_gunshot_fx_part_tbl[actor_rand_u8() & 7], 0);
    if (actor->routine.b.r1 == 0x12) {
        ivy_spawn_esp(actor, k_ivy_gunshot_fx_part_tbl[actor_rand_u8() & 7], 1);
    }
    sndmgr_queue_actor_sfx(2, actor);
    actor->routine.w = (actor->ai_sub.saved_r1 << 0x10) + (actor->ai_sub.saved_r2 << 8) + actor->ai_sub.saved_r3 + 0x01000000;
}

void ivy_damage_heavy_hit(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r2 == 0) {
        if ((((u8)(actor->hit_count % 3)) != 0) || (actor->ai_sub.charred_flag != 0)) {
            ivy_spawn_esp(actor, 0xB, 2);
        } else {
            ivy_spawn_esp(actor, 5, 2);
        }
    }
    ivy_damage_light(actor, anim_a, anim_b);
}

void ivy_spawn_multi_esp(s32 actor, s32 esp_idx, u32 count) {
    u32 i;
    s32 base_idx;

    i = 0;
    base_idx = actor_rand_u8() & 7;
    if (count != 0) {
        do {
            ivy_spawn_esp(actor, k_ivy_fx_part_id_tbl[base_idx + i], esp_idx & 0xFF);
            i += 1;
        } while (i < count);
    }
}

void ivy_damage_grenade(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r2 == 0) {
        ivy_spawn_multi_esp((s32)actor, 2, 6);
    }
    ivy_damage_light(actor, anim_a, anim_b);
}

void ivy_damage_flame(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    ivy_damage_light(actor, anim_a, anim_b);
    actor->ai_sub.tendril_cmd = 0xC5;
    actor->ai_sub.tendril_slot = actor_rand_u8() & 3;
    ivy_spawn_multi_esp((s32)actor, 7, 2);
}

void ivy_damage_spark(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    ivy_spawn_esp(actor, k_ivy_fx_part_id_tbl[actor_rand_u8() & 0xF], 0xA);
    ivy_spawn_esp(actor, k_ivy_fx_part_id_tbl[actor_rand_u8() & 0xF], 0xA);
    actor->ai_sub.spark_timer = 0xF;
    ivy_damage_light(actor, anim_a, anim_b);
}

void ivy_damage_explosion(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if ((actor->routine.b.r2 == 0) && (actor->ai_sub.explosion_cd == 0)) {
        actor->ai_sub.explosion_cd = 0x3CU;
        ivy_spawn_multi_esp((s32)actor, 2, 6);
    }
    ivy_damage_light(actor, anim_a, anim_b);
}

void ivy_die(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    k_ivy_death_weapon_tbl[(s32)actor->routine.b.r1 - 1](actor, anim_a, anim_b);
    ik_update_head_yaw_only(actor, (s16) (actor->rot_y + (actor->ai_sub.facing_flipped << 0xB)));
    actor_set_defeated_flag(actor);
}

void ivy_die_normal(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r2 == 0) {
        ivy_die_start(actor, anim_a, anim_b);
        if (actor->routine.b.r1 != 1) {
            ivy_spawn_esp(actor, 0xA, 1);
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
        actor->routine.w = 0x07000000;
        return;
    }
    actor->routine.b.r2 = 1;
    actor->anim_state.w = (((actor->ai_sub.facing_flipped * 0xD) + 0xC) << 0x18) + 0x3F00;
    ((IvyDieStartGameState *)g_game_state)->ivy_global_flg &= 0xFFBF;
    actor->move_flags |= 2;
    actor->be_flg |= 4;
}

void ivy_die_fall(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    actor_extract_anim_root_delta(actor, anim_a, anim_b, 0);
    if (skelanim_step_euler_keyframe(actor, anim_a, anim_b, 0x40) != 0) {
        actor->routine.w = 0x07000000;
    }
    actor_apply_local_vel_xz(actor, 0);
    actor_trigger_anim_sfx(actor);
    if (actor->ai_sub.charred_flag == 0) {
        actor->ai_sub.tendril_cmd = 6;
        actor->ai_sub.tendril_slot = 3;
    }
    if (*actor->step_tbl_ptr & 0x10000) {
        actor->ai_sub.tendril_cmd = 0x41;
        actor->ai_sub.tendril_slot = 3;
    }
}

void ivy_detach_parts(IvyActorWork *actor, u32 start_idx, u32 end_idx) {
    u32 i;
    s32 part_flags;
    IvyPart *p;
    u16 rot;

    for (i = start_idx; i < end_idx; i++) {
        p = &actor->parts[i];
        part_flags = p->flags;
        if (g_game_state_save_hi.gore_flags & 8) {
            part_flags |= 0x4A;
        }
        p->flags = part_flags & 0xFFFF7FFF;
        rot = actor->rot_y;
        p->step_b = 0;
        p->vel_xz = 0x12C;
        p->vel_y = -0x96;
        p->step_a = 0xA;
        p->gravity = -0x64;
        p->tint_color = 0x104010;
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
        ivy_die_start(actor, anim_a, anim_b);
        rem = actor->hit_count % 3;
        actor->move_flags |= 1;
        if (rem != 0 || actor->knockback_flag != 0) {
            s1 = 12;
            s2 = 14;
        } else {
            s1 = 6;
            s2 = 9;
        }
        ivy_spawn_esp(actor, s1 - 1, 0);
        if (actor->hit_count < 3 || routine_id == 6 || routine_id == 8) {
            ivy_detach_parts(actor, s1, s2);
        }
    } else {
        ivy_die_fall(actor, anim_a, anim_b);
    }
}

void ivy_die_grenade(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r2 == 0) {
        ivy_die_dismember_start(actor, anim_a, anim_b);
        actor->ai_sub.tendril_cmd = 0x46;
        actor->ai_sub.tendril_slot = ((u8)actor_rand_u8() % 3U) | 0x80;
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
        start_idx = 0xC;
        end_idx = 0xE;
    } else {
        start_idx = 6;
        end_idx = 9;
    }
    fx_part = (start_idx - 1) & 0xFF;
    ivy_spawn_esp(actor, fx_part, 0);
    ivy_spawn_esp(actor, fx_part, 3);
    ivy_detach_parts(actor, start_idx, end_idx);
}

void ivy_die_fire(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    IvyAiSub *sub;

    sub = &actor->ai_sub;
    if (sub->charred_flag == 0) {
        if (actor->routine.b.r2 == 0) {
            ivy_spawn_multi_esp((s32)actor, 3, 6);
            ivy_spawn_multi_esp((s32)actor, 3, 6);
            actor->be_flg &= ~4;
            ivy_die_start(actor, anim_a, anim_b);
            ((IvyDieFireGameState *)g_game_state)->ivy_global_flg &= 0xFFBF;
            sub->tendril_cmd = 7;
            sub->tendril_slot = 3;
            sub->burn_flags = 1;
        } else {
            ivy_die_fall(actor, anim_a, anim_b);
        }
    } else if (actor->routine.b.r2 == 0) {
        actor->routine.b.r2 = 1;
        actor->phase_timer = 0x78;
        ivy_spawn_multi_esp((s32)actor, 3, 6);
        ivy_spawn_multi_esp((s32)actor, 3, 6);
        sub->tendril_cmd = 7;
        sub->tendril_slot = 3;
        sub->burn_flags = 1;
    } else {
        if (--actor->phase_timer == 0) {
            actor->routine.w = 0x07000000;
        }
    }
    ivy_fade_part_tint(actor);
}

void ivy_die_acid(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    u32 i;
    if (actor->routine.b.r2 == 0) {
        ivy_die_start(actor, anim_a, anim_b);
        actor->ai_sub.tendril_cmd = 0x45;
        actor->ai_sub.tendril_slot = 3;
        ivy_spawn_multi_esp((s32)actor, 8, 4);
        for (i = 0; i < 26; i++) {
            s32 off = i * sizeof(IvyPart);
            ((IvyPart *)((u8 *)actor->parts + off))->tint_color = 0x3F2F5F;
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
        ivy_spawn_esp(actor, k_ivy_fx_part_id_tbl[actor_rand_u8() & 0xF], 0xA);
        ivy_spawn_esp(actor, k_ivy_fx_part_id_tbl[actor_rand_u8() & 0xF], 0xA);
        ivy_spawn_esp(actor, k_ivy_fx_part_id_tbl[actor_rand_u8() & 0xF], 0xA);
        actor->head_part_idx = 0;
        sub->spark_timer = 0x2D;
        sub->tendril_cmd = 7;
        sub->tendril_slot = 3;
        for (part_idx = 0; part_idx < 0x1AU; part_idx++) {
            p = &actor->parts[part_idx];
            p->tint_color = 0x3F3F3F;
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

    for (part_idx = 0; part_idx < 0x1AU; part_idx++) {
        part = &actor->parts[part_idx];
        tint = part->tint_color;
        red = tint & 0xFF;
        if (red != 0) {
            red -= 1;
        }
        green = tint & 0xFF00;
        if (green != 0) {
            green -= 0x100;
        }
        blue = tint & 0xFF0000;
        if (blue & 0xFF0000) {
            blue += 0xFFFF0000;
        }
        part->tint_color = (s32)(blue | green | red);
    }
}

void ivy_die_magnum(IvyActorWork *actor, s32 anim_a, s32 anim_b) {
    if (actor->routine.b.r2 == 0) {
        ivy_die_dismember_start(actor, anim_a, anim_b);
        actor->ai_sub.tendril_cmd = 0x46;
        actor->ai_sub.tendril_slot = 3;
        if (actor_rand_u8() & 1) {
            ivy_detach_parts(actor, 0xE, 0x14);
            ivy_spawn_esp(actor, 0xE, 0);
        } else {
            ivy_detach_parts(actor, 0x14, 0x1A);
            ivy_spawn_esp(actor, 0x14, 0);
        }
    } else {
        ivy_die_fall(actor, anim_a, anim_b);
    }
}

void ivy_event_noop(void) {
}

void ivy_player_grab_update(IvyActorWork *player) {
    k_ivy_pl_grab_tbl[player->routine.b.r1]();
}

void ivy_player_grab_pull(IvyActorWork *player, s32 anim_a, s32 anim_b) {
    s32 dx;
    s32 dz;
    s32 pull_ofs;
    s8 rem_steps;
    IvyActorWork *grabber;

    grabber = player->grapple_actor;
    if (player->routine.b.r2 == 0) {
        player->routine.b.r2 = 1U;
        player->anim_state.w = 0x3F00;
        player->move_flags |= 1;
        dx = player->pos_x.w - grabber->pos_x.w;
        dz = player->pos_z.w - grabber->pos_z.w;
        player->grab_dist_ofs = gte_sqrt_u32((dx * dx) + (dz * dz)) - 0x5BF;
        player->action_sub_cnt = 7;
        sndmgr_queue_sfx_3d(0x04010001, &player->pos_x);
    }
    rem_steps = player->action_sub_cnt;
    if (rem_steps != 0) {
        pull_ofs = rem_steps * ((s32) (player->grab_dist_ofs << 0x10) >> 0x13);
        player->action_sub_cnt--;
    } else {
        pull_ofs = 0;
    }
    ivy_position_grabbed_player(player, grabber, pull_ofs + 0x5BF);
    if (skelanim_step_euler_keyframe(player, anim_a, anim_b, 0x40) != 0) {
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
    grabber = player->grapple_actor;
    switch (step) {
    case IVY_PLGRAB_STRUGGLE_HOLD:
        break;
    case IVY_PLGRAB_STRUGGLE_INIT:
        player->anim_state.w = 0x01001F00;
        player->routine.b.r2 = 1U;
        player->action_sub_cnt = 0x1F;
        pad_rumble_add_large(0x14, 0x78, 0);
        pad_rumble_add_ramp(0x1E, 0x78, 0x28, 0x14);
        break;
    case IVY_PLGRAB_STRUGGLE_HIT:
        if (player->routine.b.r3 == 0) {
            player->routine.b.r3 = 1U;
            player->hit_delay_cnt = 1;
        }
        next_delay = player->hit_delay_cnt - 1;
        player->hit_delay_cnt = next_delay;
        if ((next_delay << 0x18) == 0) {
            player->routine.h.h2 = 0x100;
            sndmgr_queue_sfx_3d(0x04020001, &player->pos_x);
            ivy_spawn_esp(player, 0, 8);
            pad_rumble_add_small(0xA, 0);
            pad_rumble_add_large(6, 0xFA, 2);
            pad_rumble_add_large(0x14, 0x78, 8);
            pad_rumble_add_ramp(0x14, 0x78, 0x28, 0x1C);
        }
        break;
    }
    rem_steps = player->action_sub_cnt;
    if (rem_steps != 0) {
        player->action_sub_cnt--;
        pull_ofs = (rem_steps * 0x11C) / 31;
    } else {
        pull_ofs = 0;
    }
    ivy_position_grabbed_player(player, grabber, pull_ofs + 0x4A3);
    if (skelanim_step_euler_keyframe(player, anim_a, anim_b, 0x80) != 0) {
        player->anim_state.b.b2 = 0x1F;
    }
}

void ivy_player_grab_escape(IvyActorWork *player, s32 anim_a, s32 anim_b) {
    u16 escape_dist;

    if (player->routine.b.r2 == 0) {
        player->routine.b.r2 = 1U;
        player->anim_state.w = 0x04001F00;
        actor_extract_anim_root_delta(player, anim_a, anim_b, 0);
        skelanim_step_euler_keyframe(player, anim_a, anim_b, 0x40);
        player->phase_timer = 0x4A3;
        return;
    }
    actor_extract_anim_root_delta(player, anim_a, anim_b, 0);
    if (skelanim_step_euler_keyframe(player, anim_a, anim_b, 0x40) != 0) {
        player->routine.w = 0x01000000;
        player->invuln_flags &= 0x7F;
        player->be_flg &= ~0x42;
    }
    actor_apply_local_vel_xz(player, 0x800);
    escape_dist = player->phase_timer + player->vel_x;
    player->phase_timer = escape_dist;
    if ((s16) escape_dist >= 0x73A) {
        player->be_flg &= ~0x42;
    }
}

void ivy_player_death_update(IvyActorWork *player) {
    k_ivy_pl_death_tbl[player->routine.b.r1]();
}

s32 ivy_player_decap_hold(IvyActorWork *player, s32 anim_a, s32 anim_b) {
    if (player->routine.b.r2 == 0) {
        player->routine.b.r2 = 1U;
        player->anim_state.w = 0x03003F00;
        player->move_flags |= 1;
    }
    return skelanim_step_euler_keyframe(player, anim_a, anim_b, 0x40);
}

void ivy_player_decap_lifted(IvyActorWork *player, s32 anim_a, s32 anim_b) {
    s32 step;

    step = player->routine.b.r2;
    switch (step) {
    case IVY_PLDECAP_LIFT_INIT:
        player->routine.b.r2 = 1U;
        player->anim_state.w = 0x3F00;
        player->move_flags |= 1;
    case IVY_PLDECAP_LIFT_RAISE:
        player->rot_y += 0x800;
        actor_apply_grapple_offset(player, anim_a, anim_b, 0);
        player->rot_y -= 0x800;
        if (skelanim_step_euler_keyframe(player, anim_a, anim_b, 0x40) != 0) {
            player->routine.b.r2 = 2U;
            player->anim_state.w = 0x01003F00;
            return;
        }
        return;
    case IVY_PLDECAP_LIFT_SUSPEND:
        player->rot_y += 0x800;
        actor_apply_grapple_offset(player, anim_a, anim_b, 0);
        player->rot_y -= 0x800;
        if (skelanim_step_euler_keyframe(player, anim_a, anim_b, 0x40) != 0) {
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
        player->anim_state.w = 0x02003F00;
        player->be_flg |= 8;
    case IVY_PLDECAP_DROP_FALL:
        player->rot_y += 0x800;
        actor_apply_grapple_offset(player, anim_a, anim_b, 0);
        player->rot_y -= 0x800;
        player->routine.b.r1 += skelanim_step_euler_keyframe(player, anim_a, anim_b, 0x40);
        break;
    case IVY_PLDECAP_DROP_DONE:
        break;
    }
}

void ivy_corpse_settle(IvyActorWork *actor) {
    actor->ai_sub.burn_flags = 0;
    actor->be_flg |= 0x42;
    ivy_expand_blood_pool(actor);
}

void ivy_expand_blood_pool(IvyActorWork *actor) {
    IvyShadowSlot *slot = actor->shadow_slot;

    switch (actor->ai_sub.blood_pool_step) {
    case IVY_BLOOD_INIT:
        actor->ai_sub.blood_pool_step = 1;
        shadow_set_slot_color(slot, 0x6F3F3F00);
        actor->hit_delay_cnt = 0x5A;
    case IVY_BLOOD_EXPAND:
        slot->radius_x += 8;
        slot->radius_z += 8;
        if (--actor->hit_delay_cnt == 0) {
            actor->ai_sub.blood_pool_step = 2;
        }
        break;
    case IVY_BLOOD_DONE:
        break;
    }
}

void ivy_update_petal_bloom(IvyActorWork *actor) {
    k_ivy_petal_bloom_tbl[actor->ai_sub.petal_bloom_state](actor, &actor->ai_sub);
}

void ivy_petal_idle(void) {
}

void ivy_petal_open(s32 actor_addr, IvyAiSub *ai) {
    u16 next_angle;

    if (ai->petal_bloom_done == 0) {
        ai->petal_active = 1;
        next_angle = ai->petal_angle + ai->petal_bloom_speed;
        ai->petal_angle = next_angle;
        if ((s16) next_angle >= 0x100) {
            ai->petal_bloom_done = 1U;
            ai->petal_angle = 0x100U;
        }
    }
}

void ivy_petal_close(s32 actor_addr, IvyAiSub *ai) {
    u16 next_angle;

    if (ai->petal_bloom_done == 0) {
        ai->petal_active = 1;
        next_angle = ai->petal_angle - ai->petal_bloom_speed;
        ai->petal_angle = next_angle;
        if ((next_angle << 0x10) <= 0) {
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
    masked = v290 & 0x3FFFFFFF;
    if ((((IvySelectTargetGameState *)g_game_state)->status_flg & 0x10000000) && (v28C >= 0x1771 || masked >= 0x1771) &&
        ((v290 & 0xC0000000) == 0x40000000) && (masked < v28C)) {
        ret = ((IvySelectTargetGameState *)g_game_state)->partner_actor;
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
    if (actor_within_xz_dist(target->pos_buf, actor->parts[part_idx].world_pos, hit_radius) != 0 && !(target->invuln_flags & 0x80) && actor->floor_id == target->floor_id) {
    if (target->hp >= 0) {
        if (target == (IvyHitTargetWork *)g_player_actor) {
            dmg_res = pl_apply_damage(actor->hit_part_mode, flag);
        } else {
            dmg_res = partner_ai_apply_damage(actor, actor->hit_part_mode, flag2);
        }
        switch (dmg_res) {
        case IVY_DMG_RESULT_DANGER:
            ((IvyHitTargetGameState *)g_game_state)->ivy_global_flg |= 0x20;
        case IVY_DMG_RESULT_NORMAL:
            ivy_apply_hit_stagger(target, actor->facing_flipped ^ actor_same_facing_hemi(actor, target));
            break;
        case IVY_DMG_RESULT_LETHAL:
            ivy_apply_kill(target);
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

s32 ivy_check_whip_hit(s32 actor) {
    IvyWhipHitDef *p0;
    u32 i;
    p0 = k_ivy_whip_hit_part_tbl;
    for (i = 0; i < 4; i++) {
        if (ivy_hit_target_part(actor, (s32 *)g_player_actor, p0->part_id, p0->radius) != 0) {
            return 1;
        }
        if ((g_game_state_hi.status_flg & 0x10000000) && (ivy_hit_target_part(actor, g_game_state_hi.partner_actor, p0->part_id, p0->radius) != 0)) {
            return 1;
        }
        p0++;
    }
    return 0;
}

s32 ivy_apply_hit_stagger(IvyActorWork *target, u8 hit_side) {
    target->routine.b.r0 = 2;
    target->routine.b.r1 = hit_side + 2;
    target->routine.b.r2 = 0;
    target->routine.b.r3 = 0;
    target->invuln_flags |= 0x80;
    pad_rumble_add_small(3, 0);
    return pad_rumble_add_large(8, 0xC8, 0);
}

void ivy_apply_kill(IvyActorWork *target) {
    target->routine.b.r0 = 3;
    target->routine.b.r1 = 0;
    target->routine.b.r2 = 0;
    target->routine.b.r3 = 0;
}

void ivy_apply_petal_rotations(IvyActorWork *actor) {
    s32 angle, neg_angle;
    IvyPart *parts, *p;
    if (actor->ai_sub.petal_active != 0) {
        parts = actor->parts;
        angle = actor->ai_sub.petal_angle;
        neg_angle = -angle;
        parts[11].rot_z = neg_angle;
        gte_rot_matrix_yxz(&parts[11].rot_x, parts[11].local_mtx);
        p = &parts[12];
        p->rot_y = angle;
        angle *= 2;
        p->rot_z = angle;
        gte_rot_matrix_yxz(&p->rot_x, p->local_mtx);
        p = &parts[13];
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
        s0 = (IvyActorWork *)((IvyLashGameState *)g_game_state)->partner_actor;
    } else {
        s0 = (IvyActorWork *)g_player_actor;
    }
    if (actor->ai_sub.target_partner != 0) {
        s3 = actor->dist_to_partner & 0x3FFFFFFF;
    } else {
        s3 = actor->dist_to_player;
    }
    s1 = actor_calc_turn_step_xz(actor, s0->pos_x.w, s0->pos_z.w, 0x100);
    actor_calc_turn_step_xz(actor, s0->pos_x.w, s0->pos_z.w, 0x700);
    if (s0->hp < 0) {
        return 0;
    }
    if (s3 >= 0x5DD) {
        s2->lash_cd = 0x5A;
        return 0;
    }
    if (s2->lash_cd != 0) {
        s2->lash_cd -= 1;
        return 0;
    }
    a0 = (s1 < 0) ? 1 : 2;
    if (s2->lash_slot_timers[a0 - 1] == 0 && !(((IvyLashGameState *)g_game_state)->ivy_global_flg & 0x80)) {
        s2->tendril_slot = a0;
        s2->tendril_cmd = 4;
        s2->lash_slot_timers[s2->tendril_slot - 1] = 0xF;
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
    w = (IvySpawnEspWork *)((u32)actor | (((u32)actor << 1) & 1U));
    if (w->target_partner != 0) {
        pl = ((IvySpawnEspGameState *)g_game_state)->partner_actor;
    } else {
        pl = (IvySpawnEspWork *)g_player_actor;
    }
    ang = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, pl->pos_x_lo, pl->pos_z_lo);
    part = &w->parts[part_idx];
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

s32 ivy_drop_child_tendril(IvyActorWork *actor, s32 slot_idx) {
    IvyAiSub *sub;

    sub = &actor->ai_sub;
    if ((sub->tendril_mask >> slot_idx) & 1) {
        sub->tendril_cmd = 0xC2;
        sub->tendril_slot = slot_idx;
        sub->tendril_mask &= ~(1 << slot_idx);
        return 0;
    }
    return 1;
}

s32 ivy_check_part_wall_hit(IvyActorWork *actor, s32 part_idx, s32 radius) {
    return sca_check_actor_collision(actor->parts[part_idx].world_pos, radius, 1 << actor->floor_id, 0x400);
}

s16 ivy_direction_check(IvyActorWork *actor, s32 target_x, s32 target_z, s32 turn_step) {
    s32 step_shifted;
    u16 saved_yaw;

    saved_yaw = actor->rot_y;
    actor->rot_y = saved_yaw + (actor->ai_sub.facing_flipped << 0xB);
    step_shifted = actor_calc_turn_step_xz(actor, target_x, target_z, (s16) turn_step) << 0x10;
    actor->rot_y = saved_yaw;
    return step_shifted >> 0x10;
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
    parts = actor->parts;
    gte_rot_matrix_yxz(&actor->rot_x, local_mtx);
    p0_world = parts[0].world_mtx;
    gte_comp_matrix_asm(local_mtx, parts[0].local_mtx, p0_world);
    gte_comp_matrix_asm(p0_world, parts[1].local_mtx, parts[1].world_mtx);
    gte_comp_matrix_asm(p0_world, parts[5].local_mtx, parts[5].world_mtx);
    p9_world = parts[9].world_mtx;
    gte_comp_matrix_asm(p0_world, parts[9].local_mtx, p9_world);
    p10_world = parts[10].world_mtx;
    gte_comp_matrix_asm(p9_world, parts[10].local_mtx, p10_world);
    p14_world = parts[14].world_mtx;
    gte_comp_matrix_asm(p10_world, parts[14].local_mtx, p14_world);
    gte_comp_matrix_asm(p14_world, parts[15].local_mtx, parts[15].world_mtx);
    p20_world = parts[20].world_mtx;
    gte_comp_matrix_asm(p10_world, parts[20].local_mtx, p20_world);
    gte_comp_matrix_asm(p20_world, parts[21].local_mtx, parts[21].world_mtx);
}

void ivy_position_grabbed_player(IvyGrabPosWork *player, IvyGrabPosWork *grabber, s32 dist) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mat;
    IvyGrabPosPart *base;
    IvyGrabPosPart *head_part;

    head_part = &grabber->parts[grabber->head_part_idx];
    sv1.vx = grabber->rot_x;
    sv1.vy = ((grabber->rot_y + head_part->rot_y) + head_part->yaw_ofs + (grabber->facing_flipped << 0xB)) & 0xFFF;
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
    p = &actor->parts[part_idx];
    actor->pos_x = p->world_x;
    actor->pos_z = p->world_z;
    pl = (IvyPartDistWork *)g_player_actor;
    if (part_idx >= 9U) {
        p = &actor->parts[actor->head_part_idx];
        actor->rot_y += p->yaw_ofs;
    }
    dx = actor->pos_x - pl->pos_x;
    dz = actor->pos_z - pl->pos_z;
    *out_dist = gte_sqrt_u32(dx * dx + dz * dz);
    ret = ivy_direction_check(actor, pl->pos_x, pl->pos_z, turn_step);
    actor->pos_x = sav_x;
    actor->pos_z = sav_z;
    actor->rot_y = sav_y;
    return ret;
}

void ivy_check_entity_collision(IvyCollEntity *actor) {
    IvyCollEntity **p;

    col_update_actor_cylinders(actor, &actor->pos_x);
    actor->coll_hit_idx = 0xFF;
    for (p = g_enemy_ptr_list; p != ((IvyCollGameState *)g_game_state)->enemy_list_end; p++) {
        IvyCollEntity *e = *p;
        if (actor != e && (e->be_flg & 1)) {
            col_actor_vs_actor(e, actor);
        }
    }
}
