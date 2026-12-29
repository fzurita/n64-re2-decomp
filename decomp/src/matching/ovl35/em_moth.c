/* Merged Pure-C TU: ovl35/ovl35_mod_01 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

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
    void *player_grab_cb;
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
    MothInitPart *parts;
    u8 pad238[0x18];
    void *target_actor;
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
    MothSwoopWork *partner_actor;
} MothSwoopGameState;
typedef struct {
    u8 pad[0x19C72];
    s16 player_hp;
} MothLandGameState;
typedef struct MothGrabStartWork MothGrabStartWork;
struct MothGrabStartWork {
    u32 flags;
    u32 routine_word;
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
    MothGrabStartWork *grapple_actor;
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
    MothTurnWork *partner_actor;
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
    s32 *step_tbl_ptr;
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
    void *partner_actor;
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
    u32 *step_tbl_ptr;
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
    MothArcFlyWork *partner_actor;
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
    MothFallSetupWork *partner_actor;
} MothFallSetupGameState;
typedef struct MothFlameScorchWork {
    u8 pad_0[0x5];
    u8 routine_1;
    s16 routine_sub;
    u8 pad_1[0x22C];
    u8 *parts;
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
    s32 routine_word;
    u8 pad8[0x24];
    s32 pos_y;
    u8 pad30[0x1B8];
    s32 anim_state;
    u8 pad1EC[0x48];
    MothBurnPart *parts;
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
    MothFlamethrowerPart *parts;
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
    MothExplosivePart *parts;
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
    s32 *partner_actor;
} MothSelectTargetGameState;
typedef struct {
    u8 pad[0x19D3C];
    u8 *partner_actor;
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
    s32 *partner_actor;
} MothTargetDmgGameState;
typedef struct {
    u8 pad[0x19D3C];
    u8 *partner_actor;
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
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} MothRotFxEntry;

extern void (*k_moth_main_state_tbl[])(MothMainWork *, s32, s32);
extern void (*k_moth_ai_state_tbl[])(void *, s32, s32);
extern u8 k_moth_far_action_tbl[];
extern u8 k_moth_close_action_tbl[];
extern s32 k_moth_swoop_state_tbl;
extern s16 k_moth_takeoff_param_tbl[];
extern s32 k_moth_grab_state_tbl;
extern u8 k_moth_grab_drain_part_tbl[];
extern u16 k_moth_crawl_wobble_pitch_tbl[];
extern s32 k_moth_wall_perch_state_tbl;
extern u8 k_moth_wall_perch_jitter_tbl[];
extern s32 k_moth_wall_ambush_state_tbl;
extern void (*k_moth_arc_fly_state_tbl[])(void *, s32, s32);
extern s32 k_moth_damage_weapon_tbl[];
extern u8 k_moth_weapon_fx_id_tbl[];
extern u8 k_moth_weapon_wing_fx_tbl[];
extern s32 k_moth_knockdown_state_tbl;
extern void (*k_moth_flame_dmg_state_tbl[])(void *, s32, s32);
extern s32 k_moth_scorch_tint_tbl[];
extern s32 k_moth_flamethrower_state_tbl;
extern s32 k_moth_death_weapon_tbl[];
extern s32 k_moth_death_flame_state_tbl;
extern u8 k_moth_pl_grab_fx_part_tbl[];
extern s32 k_moth_wing_state_tbl;
extern s32 k_gte_identity_mtx;
extern s16 k_moth_wing_fx_ofs_tbl[];

extern void col_resolve_actor_all(MothMainWork *);
extern void col_check_actor_bg(MothMainWork *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 actor_check_struggle_input(void);
extern s32 actor_atan2_xz();
extern s32 actor_set_defeated_flag();
extern void shadow_set_slot_color();
extern void sndmgr_queue_sfx_3d(s32, void *);
extern s32 gte_rot_matrix_yxz();
extern s32 partner_ai_apply_damage();
extern s32 gte_apply_matrix_sv_asm();
typedef struct {
    u8 reserved_a[0xC];
    u8 saved_r1;
    u8 saved_r2;
    u8 saved_r3;
    u8 reserved_b[2];
    u8 perched_flag;
    u8 reserved_c[2];
    u8 attack_cooldown;
    u8 reserved_d[7];
    u16 saved_vel_x;
    u16 saved_vel_y;
    u16 saved_vel_z;
    u8 reserved_e;
    u8 sfx_suppress;
} MothAiExtra;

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
    u8 reserved_a[0x34];
    u8 world_mtx[0x14];
    s16 world_x_hi;
    s16 world_x_lo;
    s16 world_y_hi;
    s16 world_y_lo;
    s16 world_z_hi;
    s16 world_z_lo;
    u8 reserved_b[8];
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
    u8 reserved_a[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 reserved_b[0x1BE];
    s16 life;
    u8 reserved_c[0x7B];
    u8 damage_cnt;
} MothTargetWork;

void moth_check_wall_flee(void *arg0);
void moth_spawn_wing_dust_burst(s32 arg0);
void moth_check_flee_threshold(void *arg0);
void moth_damage_fall_setup(MothFallSetupWork *arg0, s32 arg1, s32 arg2);
void moth_death_ground_collapse(void *arg0, s32 arg1, s32 arg2);
void moth_corpse_blood_pool(void *arg0);
void moth_player_grabbed_cb(MothPlayerGrabWork *arg0, s32 arg1, s32 arg2);
void moth_update_wings(s32 arg0);
void moth_wing_flap_step(s32 arg0, void *arg1);
s32 *moth_select_target(void *arg0);
s32 moth_check_target_in_cone(void *arg0, s32 arg1, s32 arg2, s16 arg3);
s32 moth_apply_swoop_hit(s32 arg0);
void moth_set_target_damage(s32 arg0, s32 arg1);
void moth_set_target_dead(s32 arg0);
void moth_spawn_part_fx(void *arg0, s32 arg1, u8 arg2);
void moth_spawn_wing_fx(void *arg0, s32 arg1, s32 arg2);
void moth_spawn_rotated_fx(void *arg0, s32 arg1, SVECTOR *arg2, s32 arg3);
void moth_set_hitbox_mode(void *arg0, s32 arg1);

void moth_main(MothMainWork *arg0) {
    extern s32 actor_rand_u8(void);
    extern MothMainGameState g_game_state;

    MothMainSub *sub = &arg0->sub;

    if (g_game_state.stop_flg & 0x20000000) {
        return;
    }
    if (arg0->invuln_flags & 0x7F) {
        arg0->invuln_flags--;
    } else {
        sub->hit_sound_lock = 0;
    }
    if (sub->sfx_cooldown != 0) {
        sub->sfx_cooldown--;
    }
    k_moth_main_state_tbl[arg0->routine_0](arg0, arg0->anim_bank_a, arg0->anim_bank_b);
    moth_update_wings(arg0);
    if (sub->wing_sfx_timer != 0) {
        u8 r = actor_rand_u8() & 3;
        if (r != 0) {
            moth_spawn_part_fx(arg0, (u8)(r - 1), 0xA);
        } else {
            moth_spawn_wing_fx(arg0, 0xA, actor_rand_u8() & 3);
            moth_spawn_wing_fx(arg0, 0xA, (actor_rand_u8() & 3) | 4);
        }
        sub->wing_sfx_timer--;
    }
    arg0->be_flg &= ~0x1C000000;
    arg0->be_flg |= (sub->airborne_flag != 0 || sub->perched_flag != 0) ? 0x18000000 : 0x0C000000;
    col_resolve_actor_all(arg0);
    col_check_actor_bg(arg0, 0x400);
}

void moth_init(MothInitWork *arg0, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(MothInitWork *, s32, s32, s32);
    extern MothInitGameState g_game_state;
    extern s32 g_player_actor;

    u32 i;
    s16 hp;
    s8 third;
    MothInitPart *p;

    arg0->state.w = 0x01000000;
    arg0->damage_c = 0;
    arg0->damage_b = 0;
    arg0->damage_a = 0;
    arg0->be_flg |= 0xC00000;
    for (i = 0; i < 12; i++) {
        arg0->ai_extra.w[i] = 0;
    }
    arg0->vel_x = 0;
    arg0->vel_y = 0;
    arg0->vel_z = 0;
    hp = 0xFA;
    if (g_game_state.system_flg & 0x20) {
        hp = 0xC8;
    }
    third = hp / 3;
    arg0->hp = hp;
    arg0->be_flg |= 0x0C000000;
    arg0->hp_thresh_a = third;
    arg0->hp_thresh_b = third;
    arg0->hp_thresh_c = third;
    shadow_alloc_slot(arg0->shadow_slot, 0, 0x057807D0, 0, &arg0->pos_x);
    arg0->target_actor = &g_player_actor;
    arg0->move_flags = 1;
    p = arg0->parts;
    arg0->move_sub_flg = 0;
    p->wing_step_x = 8;
    p->wing_amp = 0x100;
    p->wing_ofs_x = 0;
    p->wing_ofs_y = 0;
    p->wing_step_y = 0;
    p->wing_phase = 0;
    arg0->detect_mode = 1;
    arg0->col_ofs_x = 0;
    arg0->col_ofs_y = 0;
    arg0->col_ofs_z = -0x320;
    arg0->col_rad = 0x320;
    arg0->col_height = 0x578;
    arg0->col_depth = 0x3E8;
    arg0->col_w = 0x320;
    arg0->col_h = 0x578;
    arg0->detect_range = 0x384;
    moth_set_hitbox_mode(arg0, 0);
    p = &arg0->parts[13];
    for (i = 0; i < 4; i++) {
        p->flags |= 0x4000;
        p++;
    }
    arg0->ai_extra.s.wing_active = 1;
    arg0->ai_extra.s.scorch_stage = 2;
    arg0->ai_extra.s.scorch_hp = 0x1E;
    if (arg0->attr_flags & 0x10) {
        arg0->state.b.b1 = 0xA;
        arg0->anim_state = 0x08000000;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->ai_extra.s.perched_flag = 1;
        arg0->ai_extra.s.airborne_flag = 1;
        arg0->ai_timer = 0;
    } else {
        arg0->anim_state = 0;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    g_game_state.player_grab_cb = moth_player_grabbed_cb;
}

void moth_ai_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern MothAiGameState g_game_state;

    MothAiExtra *extra = (MothAiExtra *)((u8 *)arg0 + 0x2B4);
    moth_select_target(arg0);
    if (extra->attack_cooldown != 0) {
        extra->attack_cooldown--;
    }
    k_moth_ai_state_tbl[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
    extra->saved_r1 = *(u8 *)((u8 *)arg0 + 5);
    extra->saved_r2 = *(u8 *)((u8 *)arg0 + 6);
    extra->saved_r3 = *(u8 *)((u8 *)arg0 + 7);
    extra->saved_vel_x = *(u16 *)((u8 *)arg0 + 0x1E0);
    extra->saved_vel_y = *(u16 *)((u8 *)arg0 + 0x1E2);
    extra->saved_vel_z = *(u16 *)((u8 *)arg0 + 0x1E4);
    if (g_game_state.moth_global_flg & 0x20) {
        extra->attack_cooldown = 0x3C;
    }
}

void moth_idle_wait(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    u16 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        if ((*(u8 *)((s8 *)(arg0) + (0x2DF))) == 0) {
            var_v0 = (actor_rand_u8() & 0x1F) + 0x1E;
        } else {
            var_v0 = 0x14;
        }
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = var_v0;
        (*(u8 *)((s8 *)(arg0) + (0x2DF))) = 0U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void moth_choose_action(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    s32 var_v1;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (0x2B4))) != 0) {
        var_v1 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_v1 = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    if (var_v1 >= 0x2711) {
        (*(s8 *)((s8 *)(temp_s0) + (0xA))) = 0;
        (*(u8 *)((s8 *)(arg0) + (5))) = k_moth_far_action_tbl[actor_rand_u8() & 7];
        if (!((*(u8 *)((s8 *)(temp_s0) + (9))) & 1)) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 9U;
        }
        (*(s8 *)((s8 *)(temp_s0) + (0x13))) = 1;
        (*(s8 *)((s8 *)(temp_s0) + (0x12))) = 0;
    } else if ((var_v1 >= 0x1771) || ((*(u8 *)((s8 *)(temp_s0) + (0x14))) != 0)) {
        (*(s8 *)((s8 *)(temp_s0) + (0xA))) = 1;
        (*(u8 *)((s8 *)(arg0) + (5))) = k_moth_far_action_tbl[actor_rand_u8() & 7];
        if (!((*(u8 *)((s8 *)(temp_s0) + (9))) & 1)) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 9U;
        }
        (*(s8 *)((s8 *)(temp_s0) + (0x13))) = 1;
        (*(s8 *)((s8 *)(temp_s0) + (0x12))) = 0;
    } else {
        (*(s8 *)((s8 *)(arg0) + (0x2BE))) = 2;
        (*(u8 *)((s8 *)(arg0) + (5))) = 4U;
        if ((*(u8 *)((s8 *)(temp_s0) + (9))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (5))) = k_moth_close_action_tbl[actor_rand_u8() & 7];
        }
        (*(s8 *)((s8 *)(temp_s0) + (0x13))) = 0;
        (*(s8 *)((s8 *)(temp_s0) + (0x12))) = 1;
    }
    (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    moth_check_wall_flee(arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_check_wall_flee(void *arg0) {
    if (!((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1) && ((*(u8 *)((s8 *)(arg0) + (0x2C3))) != 0) && ((*(u8 *)((s8 *)(arg0) + (0x2BD))) & 1)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01060000;
    }
}

void moth_swoop_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_trigger_anim_sfx();
    extern s32 skelanim_step_euler_keyframe();

    ((s32 (*)(void *, s32, s32)) (&k_moth_swoop_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
}

void moth_takeoff_ascend(void *arg0) {
    s32 s1;
    s32 s2;

    s2 = *(u8 *)((s8 *)arg0 + 0x2BE);
    s1 = s2 << 2;
    if (*(u8 *)((s8 *)arg0 + 7) == 0) {
        *(u8 *)((s8 *)arg0 + 7) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E2) = -0x14;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s16 *)((s8 *)arg0 + 0x1F4) = k_moth_takeoff_param_tbl[s1 + 2];
        *(u16 *)((s8 *)arg0 + 0x2DA) = *(u16 *)((s8 *)arg0 + 0x2A);
        *(u16 *)((s8 *)arg0 + 0x2DC) = *(u16 *)((s8 *)arg0 + 0x32);
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01000700;
        *(s16 *)((s8 *)arg0 + 0x64) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BC) = 1;
        *(s8 *)((s8 *)arg0 + 0x207) = 0;
        moth_spawn_wing_dust_burst(arg0);
    }
    *(s16 *)((s8 *)arg0 + 0x1E2) -= 0x14;
    *(s32 *)((s8 *)arg0 + 0x2C) += (*(s16 *)((s8 *)arg0 + 0x1E2) >> 4) - 0x36;
    if (*(s16 *)((s8 *)arg0 + 0x1E2) < k_moth_takeoff_param_tbl[s1 + 1]) {
        s16 spd = k_moth_takeoff_param_tbl[s2 * 4];
        *(s16 *)((s8 *)arg0 + 6) = 0x100;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x04000700;
        *(s16 *)((s8 *)arg0 + 0x1E0) = spd;
    }
}

void moth_spawn_wing_dust_burst(s32 arg0) {

    moth_spawn_wing_fx(arg0, 0x86, 1);
    moth_spawn_wing_fx(arg0, 0x86, 8);
    moth_spawn_wing_fx(arg0, 0x86, 3);
    moth_spawn_wing_fx(arg0, 0x86, 0xA);
    moth_spawn_wing_fx(arg0, 0x86, 6);
    moth_spawn_wing_fx(arg0, 0x86, 7);
}

void moth_swoop_glide(MothSwoopWork *arg0) {
    extern void actor_apply_local_vel_yz(void *, s32, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern MothSwoopGameState g_game_state;
    extern MothSwoopWork g_player_actor;

    MothSwoopWork *pl;
    s32 v;

    if (arg0->target_partner != 0) {
        pl = g_game_state.partner_actor;
    } else {
        pl = &g_player_actor;
    }
    if (arg0->swoop_hit_done == 0 && arg0->can_swoop_hit != 0) {
        arg0->rot_y += actor_calc_turn_step_xz(arg0, pl->pos_x, pl->pos_z, 4);
        arg0->swoop_hit_done = moth_apply_swoop_hit(arg0);
        if (arg0->swoop_hit_done != 0) {
            arg0->rot_y += (actor_rand_u8() & 1) ? 0x80 : -0x80;
        }
    }
    arg0->vel_y += arg0->gravity_step;
    actor_apply_local_vel_yz(arg0, 0, 0);
    if (arg0->vel_y >= 0 && arg0->pos_y + 0x30F >= arg0->floor_y) {
        arg0->routine_sub = 0x200;
        return;
    }
    v = arg0->vel_y;
    if (v < 0) {
        v = -v;
    }
    if (v < arg0->gravity_step * 2) {
        if (arg0->can_perch != 0 && (arg0->coll_flags & 1)) {
            arg0->routine_1 = 7;
            arg0->routine_sub = 0;
        }
        if (arg0->can_grab != 0 && moth_check_target_in_cone(arg0, 0, 0x73A, 0x180) != 0) {
            arg0->invuln_flags |= 0x80;
            pl->invuln_flags |= 0x80;
            arg0->routine_1 = 3;
            arg0->routine_sub = 0;
        }
    }
}

void moth_land_touchdown(void *arg0) {
    extern s32 actor_apply_local_vel_yz();
    extern f32 sndmgr_queue_actor_sfx();

    s16 temp_v1;
    u16 temp_v0;
    u16 temp_v0_2;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x700;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
        moth_spawn_wing_dust_burst(arg0);
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x50;
        sndmgr_queue_actor_sfx(7, arg0);
    }
    actor_apply_local_vel_yz(arg0, 0, 0);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1E0))) - 0xA;
    (*(u16 *)((s8 *)(arg0) + (0x1E0))) = temp_v0;
    if ((s16) temp_v0 < 0xB) {
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = 5U;
    }
    temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x1E;
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = temp_v0_2;
    if ((temp_v0_2 << 0x10) > 0) {
        temp_v1 = (*(s16 *)((s8 *)(arg0) + (0x25E)));
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= temp_v1) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) temp_v1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
            (*(s8 *)((s8 *)(arg0) + (0x2BC))) = 0;
            sndmgr_queue_actor_sfx(7, arg0);
        }
    }
}

void moth_land_recover(void *arg0) {
    extern s32 actor_rand_u8();
    extern MothLandGameState g_game_state;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(u16 *)((u8 *)arg0 + 0x1F4) = (actor_rand_u8() & 0xF) + 0xF;
    }
    if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
        if (g_game_state.player_hp < 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01090000;
        }
    }
    moth_check_wall_flee(arg0);
}

void moth_grab_dispatch(void *arg0) {
    ((s32 (*)()) (&k_moth_grab_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void moth_grab_start(MothGrabStartWork *arg0) {
    extern u8 actor_same_facing_hemi(MothGrabStartWork *, MothGrabStartWork *);

    extern MothGrabStartWork g_player_actor;

    s32 dist;
    s32 sub;

    *(s16 *)((u8 *)arg0 + 6) = 0x100;
    arg0->flags |= 2;
    arg0->invuln_flags |= 0x80;
    g_player_actor.grapple_actor = arg0;
    g_player_actor.anim_bank_a = arg0->anim_bank_a;
    g_player_actor.routine_word = 0x05000000;
    g_player_actor.anim_bank_b = arg0->anim_bank_b;
    g_player_actor.invuln_flags |= 0x80;
    arg0->anim_state = 0x09000F00;
    if (arg0->target_partner != 0) {
        dist = arg0->dist_to_partner & 0x3FFFFFFF;
    } else {
        dist = arg0->dist_to_player;
    }
    if (actor_same_facing_hemi(arg0, &g_player_actor)) {
        sub = 500;
    } else {
        sub = 1000;
    }
    arg0->rot_x = 0;
    arg0->drain_tick_cnt = 0;
    arg0->vel_x = (dist - sub) / 26;
}

void moth_grab_latch_drain(MothGrabDrainWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(MothGrabDrainWork *, s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);

    extern void actor_apply_local_vel_xz(MothGrabDrainWork *, s32);
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(MothGrabDrainWork *);
    extern s32 skelanim_step_euler_keyframe(MothGrabDrainWork *, s32, s32, s32);
    extern MothGrabDrainGameState g_game_state;

    if (arg0->routine.b.b3 == 0) {
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->routine.b.b3 = 1;
            arg0->drain_timer = 0x14;
            arg0->latch_timer = 0x14;
            arg0->struggle_cnt = 0;
            arg0->anim_state = 0x0A000000;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
            g_game_state.player_routine_2 = 1;
        }
        actor_apply_local_vel_xz(arg0, 0);
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x18);
        if (!(arg0->wing_state & 1)) {
            arg0->pos_y -= 0x37;
        }
        return;
    }
    arg0->drain_timer -= actor_check_struggle_input();
    if (arg0->drain_timer <= 0 || arg0->latch_timer <= 0) {
        arg0->routine.h.h2 = 0x200;
        g_game_state.player_routine_1 = 3;
        return;
    }
    if (!(actor_rand_u8() & 7)) {
        moth_spawn_part_fx(arg0, k_moth_grab_drain_part_tbl[actor_rand_u8() & 3], 2);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
    arg0->pos_y += (arg0->struggle_cnt++ & 2) ? 0x20 : -0x20;
    if (!(arg0->struggle_cnt & 3)) {
        arg0->latch_timer -= 3;
        if (pl_apply_damage(3, 0) == 2) {
            moth_set_target_dead(0);
            arg0->routine.h.h2 = 0x200;
        }
    }
}

void moth_grab_release_fall(MothGrabFallWork *arg0, s32 arg1, s32 arg2) {
    extern MothGrabFallGameState g_game_state;
    extern void actor_apply_local_vel_yz(MothGrabFallWork *, s32, s32);
    extern s32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, MothGrabFallWork *);
    extern void skelanim_step_euler_keyframe(MothGrabFallWork *, s32, s32, s32);

    switch (arg0->routine.b.b3) {
    case MOTH_GRAB_FALL_INIT:
        arg0->vel_x = -0x64;
        arg0->vel_y = 0x28;
        arg0->routine.b.b3 = 1;
        arg0->invuln_flags &= 0x7F;
        arg0->fall_timer = arg0->rot_y;
        arg0->spin_dir = (actor_rand_u8() & 1) ? 0x80 : -0x80;
        arg0->anim_state = 0x04000F00;
    case MOTH_GRAB_FALL_DESCEND:
        if (arg0->vel_y < 0x1F4) {
            arg0->vel_y += 0x28;
        }
        arg0->rot_y += (s8)arg0->spin_dir;
        actor_apply_local_vel_yz(arg0, arg0->fall_timer - arg0->rot_y, 0);
        if (arg0->vel_y >= 0) {
            if (arg0->pos_y + 0x30F >= arg0->floor_y) {
                arg0->pos_y = arg0->floor_y;
                arg0->airborne_flag = 0;
                arg0->be_flg &= ~2;
                sndmgr_queue_actor_sfx(7, arg0);
                g_game_state.moth_global_flg &= ~0x20;
                if (arg0->wing_state & 1) {
                    arg0->routine.b.b1 = 1;
                    arg0->attack_cooldown = 0x78;
                    arg0->routine.h.h1 = 0;
                    arg0->anim_state = 0x04000000;
                } else {
                    arg0->routine.b.b3 = 2;
                    arg0->fall_timer = 0x1E;
                    arg0->anim_state = 0;
                }
            }
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case MOTH_GRAB_FALL_RECOVER:
        if (--arg0->fall_timer == 0) {
            arg0->routine.b.b1 = 1;
            arg0->routine.h.h1 = 0;
            arg0->attack_cooldown = 0x3C;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    }
}

void moth_turn_in_place(MothTurnWork *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz(MothTurnWork *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(MothTurnWork *);
    extern void skelanim_step_euler_keyframe(MothTurnWork *, s32, s32, s32);
    extern MothTurnGameState g_game_state;
    extern MothTurnWork g_player_actor;

    MothTurnWork *target;
    s16 turn;

    if (arg0->target_partner != 0) {
        target = g_game_state.partner_actor;
    } else {
        target = &g_player_actor;
    }
    turn = actor_calc_turn_step_xz(arg0, target->pos_x, target->pos_z, 0x30);
    if (target->hp < 0) {
        turn = -turn;
    }
    switch (arg0->routine_sub.b.b0) {
    case MOTH_TURN_INIT:
        arg0->routine_sub.b.b0 = 1;
        arg0->turn_mode = turn;
        arg0->turn_step = 0x3C;
        arg0->rot_x = 0;
    case MOTH_TURN_STEP_START:
        arg0->routine_sub.b.b0 = 2;
        arg0->turn_timer = (actor_rand_u8() & 0xF) + 0xF;
        arg0->anim_state = 0x03000F00;
    case MOTH_TURN_STEP_ROTATE:
        arg0->rot_y += arg0->turn_mode;
        arg0->rot_x = k_moth_crawl_wobble_pitch_tbl[arg0->turn_timer & 7];
        if (--arg0->turn_timer == 0) {
            arg0->routine_sub.b.b0 = 3;
        }
        break;
    case MOTH_TURN_PAUSE_START:
        arg0->routine_sub.b.b0 = 4;
        arg0->anim_state = 0xF00;
        arg0->turn_timer = (actor_rand_u8() & 0xF) + 0xF;
        arg0->rot_x = 0;
    case MOTH_TURN_PAUSE_WAIT:
        if (--arg0->turn_timer == 0) {
            arg0->routine_sub.b.b0 = 1;
        }
        break;
    }
    if (--arg0->turn_step == 0 || turn == 0) {
        if ((arg0->wing_state & 1) && g_game_state.player_hp >= 0) {
            arg0->routine_1 = 0xB;
        } else {
            arg0->routine_1 = 9;
        }
        arg0->routine_sub.s = 0;
    }
    if (!(arg0->wing_state & 1) && arg0->attack_cooldown == 0 && moth_check_target_in_cone(arg0, 0, 0x73A, 0x180) != 0) {
        arg0->invuln_flags |= 0x80;
        target->invuln_flags |= 0x80;
        arg0->routine_1 = 3;
        arg0->routine_sub.s = 0;
    }
    moth_check_wall_flee(arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
}

void moth_crawl_step(MothCrawlStepWork *arg0, s32 arg1, s32 arg2) {
    extern void blk_path_update_enemy_route(void *, void *, s32, s32);

    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern MothCrawlPlayerRef g_player_actor;

    MothCrawlPlayerRef *e1130 = &g_player_actor;
    MothCrawlStepSub *sub = &arg0->sub;
    s32 v;
    s32 cur;
    u16 spd;

    blk_path_update_enemy_route(arg0, &e1130->pos_x, 0, 0);
    v = actor_calc_turn_step_xz(arg0, arg0->prev_pos_x, arg0->prev_pos_z, sub->crawl_mode);
    cur = arg0->rot_y;
    { s32 res;
    if (e1130->hp >= 0) res = cur + (s16)v; else res = cur - (s16)v;
    arg0->rot_y = res; }
    arg0->rot_x = k_moth_crawl_wobble_pitch_tbl[(arg0->crawl_timer & 0xE) >> 1];
    spd = (sub->wing_state & 1) ? 0x32 : 0x4B;
    arg0->vel_x = spd;
    if (!(*arg0->step_tbl_ptr & 0x10000)) {
        arg0->vel_x = spd >> 1;
    }
    actor_apply_local_vel_xz(arg0, 0);
}

void moth_crawl_approach(MothCrawlApproachWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_trigger_anim_sfx(MothCrawlApproachWork *);
    extern void skelanim_step_euler_keyframe(MothCrawlApproachWork *, s32, s32, s32);

    s32 dist;
    MothCrawlApproachSub *sub = &arg0->ai_sub;
    s16 uninit;

    if (arg0->ai_sub.target_partner != 0) {
        dist = arg0->dist_to_partner & 0x3FFFFFFF;
    } else {
        dist = arg0->dist_to_player;
    }
    if (arg0->routine_sub.b.routine_sub == 0) {
        arg0->routine_sub.b.routine_sub = 1;
        arg0->anim_state = 0x02000F00;
        arg0->vel_x = 0x32;
        arg0->crawl_timer = (dist >> 1) / 50;
        sub->crawl_mode = 0x10;
        arg0->vel_z = 0;
        arg0->vel_y = 0;
        arg0->rot_x = 0;
    }
    moth_crawl_step((void *)arg0, arg1, arg2);
    if (--arg0->crawl_timer == 0 || uninit == 0) {
        arg0->routine_1 = 0xB;
        switch (sub->approach_step) {
        case MOTH_APPROACH_FAR:
            if (dist > 10000) {
                arg0->routine_1 = 1;
            }
            break;
        case MOTH_APPROACH_MID:
            if (dist > 6000) {
                arg0->routine_1 = 1;
            } else {
                sub->step_counter = 0;
                sub->turn_dir = 1;
            }
            break;
        }
        sub->approach_step++;
        arg0->routine_sub.h = 0;
    }
    moth_check_wall_flee(arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
}

void moth_turn_toward_wall(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern MothPartnerGameState g_game_state;
    extern s32 g_player_actor;

    void *a3;
    s32 v0;
    s32 diff;
    s8 step;
    u8 idx;

    if (*(u8 *)((s8 *)arg0 + 0x2B4) != 0) {
        a3 = g_game_state.partner_actor;
    } else {
        a3 = &g_player_actor;
    }
    if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(u16 *)((s8 *)arg0 + 0x66) &= 0xFFF;
        v0 = actor_atan2_xz(
            *(s16 *)((s8 *)arg0 + 0x2A),
            *(s16 *)((s8 *)arg0 + 0x32),
            *(s16 *)((s8 *)a3 + 0x2A),
            *(s16 *)((s8 *)a3 + 0x32)) + 0x800;
        *(s16 *)((s8 *)arg0 + 0x1F4) = (v0 & 0xC00) + ((v0 & 0x200) * 2);
        diff = *(s16 *)((s8 *)arg0 + 0x66) - *(s16 *)((s8 *)arg0 + 0x1F4);
        if (diff < 0) {
            diff = -diff;
        }
        *(s16 *)((s8 *)arg0 + 0x1F6) = diff;
        step = -0x30;
        if (*(s16 *)((s8 *)arg0 + 0x66) < *(s16 *)((s8 *)arg0 + 0x1F4)) {
            step = 0x30;
        }
        *(s8 *)((s8 *)arg0 + 0x206) = step;
        if (*(u16 *)((s8 *)arg0 + 0x1F6) & 0x800) {
            *(s16 *)((s8 *)arg0 + 0x1F6) = 0xFFF - *(u16 *)((s8 *)arg0 + 0x1F6);
            *(s8 *)((s8 *)arg0 + 0x206) = -*(s8 *)((s8 *)arg0 + 0x206);
        }
        *(u8 *)((s8 *)arg0 + 0x207) = 0;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x03000F00;
    }
    *(u16 *)((s8 *)arg0 + 0x66) += *(s8 *)((s8 *)arg0 + 0x206);
    idx = (*(u8 *)((s8 *)arg0 + 0x207))++;
    *(u16 *)((s8 *)arg0 + 0x64) = k_moth_crawl_wobble_pitch_tbl[idx & 7];
    if ((*(s16 *)((s8 *)arg0 + 0x1F6) -= 0x30) <= 0) {
        *(s8 *)((s8 *)arg0 + 0x2C4) = 1;
        *(s8 *)((s8 *)arg0 + 5) = 0xB;
        *(s16 *)((s8 *)arg0 + 6) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BE) = 1;
        *(s16 *)((s8 *)arg0 + 0x66) = *(s16 *)((s8 *)arg0 + 0x1F4);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_wall_perch_dispatch(void *arg0) {
    ((s32 (*)()) (&k_moth_wall_perch_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

s32 moth_wall_perch_cling(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();

    s32 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        moth_set_hitbox_mode(arg0, 1);
        (*(s8 *)((s8 *)(arg0) + (0x2C5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    }
    var_v0 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    if (var_v0 != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 4);
        moth_set_hitbox_mode(arg0, 1);
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x30F;
        actor_apply_local_vel_xz(arg0, 0);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000000;
        (*(u16 *)((s8 *)(arg0) + (0x68))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x68))) - 0x400);
        var_v0 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    return var_v0;
}

void moth_wall_perch_wait(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0_2;
    s32 r;
    u8 t;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        r = actor_rand_u8();
        t = k_moth_wall_perch_jitter_tbl[r & 7];
        (*(u8 *)((s8 *)(arg0) + (0x2C3))) = 0U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((s8) t + 0x96);
    }
    temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_2;
    if (((temp_v0_2 << 0x10) == 0) || ((*(u8 *)((s8 *)(arg0) + (0x2C3))) != 0)) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_wall_perch_drop(MothActorWork *work, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();
    extern s32 actor_rand_u8();
    extern s32 actor_trigger_anim_sfx();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u16 saved_roll;

    if (work->routine_sub.parts.sub == 0) {
        work->routine_sub.parts.sub = 1;
        work->vel_x = -0x46;
        work->vel_y = 0;
        work->saved_yaw.u = work->yaw.u;
        work->spin_dir = (actor_rand_u8() & 1) ? 0x40 : -0x40;
        work->anim_state = 0x04000F00;
    }
    if (work->roll.s < 0) {
        work->roll.s += 0x80;
    } else {
        work->roll.s = 0;
        work->wall_perch_flag = 0;
    }
    work->yaw.u += work->spin_dir;
    if (work->vel_y < 0x1F4) {
        work->vel_y += 0xA;
    }
    saved_roll = work->roll.u;
    work->roll.s = 0;
    actor_apply_local_vel_yz(work, work->saved_yaw.s - work->yaw.s, 0);
    work->roll.s = saved_roll;
    if ((work->pos_y + 0x30F) >= work->floor_y) {
        work->pos_y = work->floor_y - 0x30F;
        work->air_flag = 0;
        sndmgr_queue_actor_sfx(7, work);
        if (work->roll.s >= 0) {
            if (work->routine_0 == 1) {
                work->routine_1 = 0;
                work->routine_sub.pair = 0;
            } else {
                work->routine_sub.pair = 0x200;
            }
            work->flags &= ~4;
            moth_set_hitbox_mode(work, 0);
            work->wing_flag_b = 0;
            work->wing_flag_a = 0;
            work->anim_state = 0xF00;
            work->pos_y = work->floor_y;
        }
    }
    skelanim_step_euler_keyframe(work, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(work);
}

void moth_hover_poison_dust(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    SVECTOR sv1;
    SVECTOR sv2;
    s32 pad[8];

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case MOTH_HOVER_INIT:
        *(s16 *)((s8 *)arg0 + 0x1F6) = 6;
        *(s8 *)((s8 *)arg0 + 0x206) = 0xF;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E2) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BC) = 1;
        *(s8 *)((s8 *)arg0 + 0x207) = -8;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x04000F00;
        *(s16 *)((s8 *)arg0 + 0x64) = 0;
        moth_spawn_wing_dust_burst(arg0);
    case MOTH_HOVER_SPRAY:
        if (*(u8 *)((s8 *)arg0 + 7) == 0) {
            *(s32 *)((s8 *)arg0 + 0x2C) -= 0x6F;
            if (*(s32 *)((s8 *)arg0 + 0x2C) <= *(s16 *)((s8 *)arg0 + 0x25E) - 0x30F) {
                *(u8 *)((s8 *)arg0 + 7) = 1;
            }
        } else {
            *(s32 *)((s8 *)arg0 + 0x2C) += *(s8 *)((s8 *)arg0 + 0x207);
            if (*(s8 *)((s8 *)arg0 + 0x206) == 0xF || *(s8 *)((s8 *)arg0 + 0x206) == 7) {
                sndmgr_queue_actor_sfx(5, arg0);
            }
            if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
                *(s8 *)((s8 *)arg0 + 0x206) = 0xF;
                {
                    s32 neg = *(s8 *)((s8 *)arg0 + 0x207);
                    *(s8 *)((s8 *)arg0 + 0x207) = -neg;
                }
                if (--(*(s16 *)((s8 *)arg0 + 0x1F6)) == 0) {
                    *(u8 *)((s8 *)arg0 + 6) = 2;
                    *(s32 *)((s8 *)arg0 + 0x1E8) = 0xF00;
                }
            }
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*(s16 *)((s8 *)arg0 + 0x1F6) < 6) {
            sv1.vx = *(s16 *)((s8 *)arg0 + 0x2A);
            sv1.vy = *(s16 *)((s8 *)arg0 + 0x2E);
            sv1.vz = *(s16 *)((s8 *)arg0 + 0x32);
            sv2.vx = 0x400 - ((actor_rand_u8() & 0xFF) * 0x10);
            {
                s32 off = ((actor_rand_u8() & 0x1F) * 8) + 0x32;
                sv2.vy = *(s16 *)((s8 *)arg0 + 0x25E) - off;
            }
            sv2.vz = ((actor_rand_u8() & 0xFF) * 0x10) - 0x600;
            moth_spawn_rotated_fx(arg0, 5, &sv1, &sv2);
        }
        break;
    case MOTH_HOVER_LAND:
        if (*(s32 *)((s8 *)arg0 + 0x2C) < *(s16 *)((s8 *)arg0 + 0x25E)) {
            *(s32 *)((s8 *)arg0 + 0x2C) += 0x6F;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            *(s8 *)((s8 *)arg0 + 0x2BC) = 0;
            *(s8 *)((s8 *)arg0 + 5) = 1;
            *(s16 *)((s8 *)arg0 + 6) = 0;
            *(s32 *)((s8 *)arg0 + 0x2C) = *(s16 *)((s8 *)arg0 + 0x25E);
        }
        break;
    }
}

void moth_crawl_pursue(MothCrawlPursueWork *arg0, s32 arg1, s32 arg2) {
    extern void blk_path_update_enemy_route(MothCrawlPursueWork *, void *, s32, s32);

    extern void actor_apply_local_vel_xz(MothCrawlPursueWork *, s32);
    extern s32 actor_calc_turn_step_xz(MothCrawlPursueWork *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(MothCrawlPursueWork *);
    extern void skelanim_step_euler_keyframe(MothCrawlPursueWork *, s32, s32, s32);
    extern MothCrawlPursueGameState g_game_state;
    extern MothCrawlPursuePlayer g_player_actor;

    MothCrawlPursueSub *sub;
    MothCrawlPursuePlayer *pl;
    s32 dist;
    s32 turn;

    sub = &arg0->sub;
    pl = &g_player_actor;
    if (sub->target_partner != 0) {
        dist = arg0->dist_to_partner & 0x3FFFFFFF;
    } else {
        dist = arg0->dist_to_player;
    }
    turn = actor_calc_turn_step_xz(arg0, arg0->prev_pos_x, arg0->prev_pos_z, sub->crawl_mode);
    switch (arg0->state.b.routine_2) {
        case MOTH_PURSUE_INIT:
            arg0->anim_state = 0x03000F00;
            arg0->state.b.routine_2 = 1;
            arg0->vel_x = 75;
            arg0->crawl_timer = dist / 75;
            arg0->wobble_idx = (actor_rand_u8() & 0xF) + 31;
            sub->crawl_mode = 24;
            arg0->vel_z = 0;
            arg0->vel_y = 0;
            arg0->rot_x = 0;
        case MOTH_PURSUE_CRAWL:
            blk_path_update_enemy_route(arg0, pl->pos, 0, 0);
            arg0->rot_y += turn;
            arg0->rot_x = k_moth_crawl_wobble_pitch_tbl[(arg0->crawl_timer >> 1) & 7];
            arg0->vel_x = 75;
            if (!(*arg0->step_tbl_ptr & 0x10000)) {
                arg0->vel_x = 37;
            }
            actor_apply_local_vel_xz(arg0, 0);
            if (--arg0->wobble_idx == 0) {
                arg0->state.half = 0x200;
                arg0->wobble_idx = (actor_rand_u8() & 0x1F) + 15;
                arg0->rot_x = 0;
                arg0->anim_state = 0xF00;
            }
            if (--arg0->crawl_timer == 0) {
                arg0->routine_1 = 4;
                arg0->state.half = 0;
            }
            break;
        case MOTH_PURSUE_PAUSE:
            if (--arg0->wobble_idx == 0 || dist < 3000) {
                arg0->state.half = 0x100;
                arg0->wobble_idx = (actor_rand_u8() & 0x1F) + 15;
                arg0->anim_state = 0x03000F00;
            }
            break;
    }
    if (sub->attack_cooldown == 0 && !(g_game_state.moth_global_flg & 0x20)) {
        if (moth_check_target_in_cone(arg0, 0, 0x73A, 0x180) != 0) {
            arg0->invuln_flags |= 0x80;
            pl->invuln_flags |= 0x80;
            arg0->routine_1 = 3;
            arg0->state.half = 0;
            g_game_state.moth_global_flg |= 0x20;
        }
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
}

void moth_wall_ambush_dispatch(void *arg0) {
    ((s32 (*)()) (&k_moth_wall_ambush_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

s32 moth_wall_ambush_setup(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();

    (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 4);
    moth_set_hitbox_mode(arg0, 1);
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x30F;
    (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
    actor_apply_local_vel_xz(arg0, 0);
    (*(s16 *)((s8 *)(arg0) + (0x68))) = -0x400;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000000;
    return skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

s32 moth_wall_ambush_wait(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x2C3))) = 0U;
    }
    if (((*(s16 *)((s8 *)(arg0) + (0x270))) != 0) || ((*(u8 *)((s8 *)(arg0) + (0x2C3))) != 0)) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    return skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_arc_fly_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_trigger_anim_sfx();
    extern s32 skelanim_step_euler_keyframe();

    k_moth_arc_fly_state_tbl[*(u8 *)((s8 *)(arg0) + 6)](arg0, arg1, arg2);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    actor_trigger_anim_sfx(arg0);
}

void moth_arc_fly_glide(MothArcFlyWork *arg0) {
    extern void actor_apply_local_vel_yz(MothArcFlyWork *, s32, s32);
    extern s16 actor_calc_turn_step_xz(MothArcFlyWork *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern MothArcFlyGameState g_game_state;
    extern MothArcFlyWork g_player_actor;

    MothArcFlyWork *target;
    s32 vy;

    if (arg0->target_partner != 0) {
        target = g_game_state.partner_actor;
    } else {
        target = &g_player_actor;
    }
    if (arg0->swoop_hit_done == 0 && arg0->can_swoop_hit != 0) {
        arg0->rot_y += actor_calc_turn_step_xz(arg0, target->pos_x, target->pos_z, 4);
        arg0->swoop_hit_done = moth_apply_swoop_hit(arg0);
        if (arg0->swoop_hit_done != 0) {
            arg0->rot_y += (actor_rand_u8() & 1) ? 0x80 : -0x80;
        }
    }
    arg0->vel_y += arg0->gravity_step;
    actor_apply_local_vel_yz(arg0, 0, 0);
    switch (arg0->routine_sub.b.b1) {
    case MOTH_ARC_APEX:
        if (arg0->vel_y >= 0) {
            arg0->routine_sub.b.b1 = 1;
            arg0->arc_timer = (arg0->pos_y - arg0->floor_y) >> 1;
        }
        break;
    case MOTH_ARC_MID_DROP:
        if (arg0->pos_y >= arg0->arc_timer) {
            arg0->routine_sub.b.b1 = 2;
            arg0->gravity_step = -arg0->gravity_step;
        }
        break;
    case MOTH_ARC_DECEL:
        if (arg0->pos_y + 0xC3 >= arg0->floor_y) {
            arg0->routine_sub.s = 0x200;
            return;
        }
        if (arg0->vel_y <= arg0->gravity_step) {
            arg0->routine_sub.b.b1 = 3;
            {
                s32 v = arg0->gravity_step;
                if (v < 0) {
                    v = -v;
                }
                arg0->vel_y = v;
            }
            arg0->gravity_step = 0;
        }
        break;
    case MOTH_ARC_TOUCHDOWN:
        if (arg0->pos_y + 0xC3 >= arg0->floor_y) {
            arg0->routine_sub.s = 0x200;
            return;
        }
        break;
    }
    vy = arg0->vel_y;
    if (vy < 0) {
        vy = -vy;
    }
    if (vy < arg0->gravity_step * 2 && arg0->routine_sub.b.b1 < 2) {
        if (arg0->can_perch != 0 && (arg0->coll_flags & 1)) {
            arg0->routine_1 = 7;
            arg0->routine_sub.s = 0;
        }
        if (arg0->can_grab != 0 && moth_check_target_in_cone(arg0, 0, 0x73A, 0x180) != 0) {
            arg0->invuln_flags |= 0x80;
            target->invuln_flags |= 0x80;
            arg0->routine_1 = 3;
            arg0->routine_sub.s = 0;
        }
    }
}

void moth_arc_fly_recover(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_rand_u8();
    extern s32 actor_trigger_anim_sfx();
    extern MothArcRecoverGameState g_game_state;

    s32 var_a2;
    s32 dx;
    s32 dz;

    switch (*(u8 *)((u8 *)arg0 + 7)) {
    case MOTH_ARC_REC_INIT:
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(u16 *)((u8 *)arg0 + 0x1F4) = 0xF;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x03000700;
        var_a2 = 0;
        dx = *(s32 *)((u8 *)arg0 + 0x28) - *(s16 *)((u8 *)arg0 + 0x2DA);
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        if (dx < 0) {
            dx = -dx;
        }
        if (dx < 0x320) {
            dz = *(s32 *)((u8 *)arg0 + 0x30) - *(s16 *)((u8 *)arg0 + 0x2DC);
            if (dz < 0) {
                dz = -dz;
            }
            if (dz < 0x320) {
                var_a2 = 1;
            }
        }
        if (var_a2 == 0) {
            *(u8 *)((u8 *)arg0 + 0x2DE) = 0;
        } else {
            if (++(*(u8 *)((u8 *)arg0 + 0x2DE)) >= 3) {
                *(s32 *)((u8 *)arg0 + 4) = 0x010C0000;
                return;
            }
        }
    case MOTH_ARC_REC_STEP:
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x4B;
        if (!(**(s32 **)((u8 *)arg0 + 0x214) & 0x10000)) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0x25;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0 || (*(s32 *)((u8 *)arg0 + 0x1AC) & 1)) {
            *(u8 *)((u8 *)arg0 + 7) = 2;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x700;
            *(u16 *)((u8 *)arg0 + 0x1F4) = (actor_rand_u8() & 0xF) + 0xF;
        }
        actor_trigger_anim_sfx(arg0);
        break;
    case MOTH_ARC_REC_WAIT:
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            if (g_game_state.player_hp < 0) {
                *(s32 *)((u8 *)arg0 + 4) = 0x01090000;
            }
        }
        break;
    }
    moth_check_wall_flee(arg0);
}

void moth_crawl_chase_long(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_trigger_anim_sfx();
    extern s32 skelanim_step_euler_keyframe();

    s32 var_s1;
    u16 temp_v0;
    void *temp_a0;

    temp_a0 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (0x2B4))) != 0) {
        var_s1 = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        var_s1 = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x32;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x1C2U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
        (*(s8 *)((s8 *)(temp_a0) + (0xB))) = 0x10;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
        (*(s8 *)((s8 *)(temp_a0) + (0x2A))) = 0;
    }
    moth_crawl_step((void *)arg0, arg1, arg2);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if (((temp_v0 << 0x10) == 0) || (var_s1 < 0x6A4)) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(u16 *)((s8 *)(arg0) + (6))) = 0;
    }
    moth_check_wall_flee(arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
}

void moth_damage_dispatch(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    ((s32 (*)()) (k_moth_damage_weapon_tbl)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])();
}

void moth_damage_light(void *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();

    u8 val;
    MothAiExtra *p = (MothAiExtra *)((u8 *)arg0 + 0x2B4);

    val = k_moth_weapon_wing_fx_tbl[*(u8 *)((u8 *)arg0 + 5) - 1];
    if (val != 0 && p->perched_flag == 0) {
        moth_spawn_wing_fx(arg0, k_moth_weapon_fx_id_tbl[*(u8 *)((u8 *)arg0 + 5) - 1], val);
    } else {
        moth_spawn_part_fx(arg0, 0, k_moth_weapon_fx_id_tbl[*(u8 *)((u8 *)arg0 + 5) - 1]);
    }
    if (p->sfx_suppress == 0) {
        sndmgr_queue_actor_sfx(3, arg0);
    }
    p->sfx_suppress = 0;
    moth_check_flee_threshold(arg0);
    *(u8 *)((u8 *)arg0 + 0x2D6) = *(u8 *)((u8 *)arg0 + 5);
    *(s32 *)((u8 *)arg0 + 4) = (p->saved_r1 << 0x10) + (p->saved_r2 << 8) + p->saved_r3 + 0x01000000;
    *(u16 *)((u8 *)arg0 + 0x1E0) = p->saved_vel_x;
    *(u16 *)((u8 *)arg0 + 0x1E2) = p->saved_vel_y;
    *(u16 *)((u8 *)arg0 + 0x1E4) = p->saved_vel_z;
    k_moth_ai_state_tbl[*(u8 *)((u8 *)arg0 + 5)](arg0, arg1, arg2);
    p->saved_r1 = *(u8 *)((u8 *)arg0 + 5);
    p->saved_r2 = *(u8 *)((u8 *)arg0 + 6);
    p->saved_r3 = *(u8 *)((u8 *)arg0 + 7);
    p->saved_vel_x = *(u16 *)((u8 *)arg0 + 0x1E0);
    p->saved_vel_y = *(u16 *)((u8 *)arg0 + 0x1E2);
    p->saved_vel_z = *(u16 *)((u8 *)arg0 + 0x1E4);
}

void moth_check_flee_threshold(void *arg0) {
    extern MothFleeGameState g_game_state;

    u32 var_v1;
    u8 *p;

    p = (u8 *)arg0 + 0x2B4;
    if (p[0x11] != 0) {
        p[0xF] = 1U;
    }
    var_v1 = 0xFA;
    if (g_game_state.system_flg & 0x20) {
        var_v1 = 0xC8;
    }
    if ((p[0x15] != 0) && (p[0xF] == 0) && (p[9] & 1) && ((u32)(*(s16 *)((s8 *)(arg0) + (0x1F2))) < ((p[0x15] * var_v1) / 3U))) {
        p[0xF] = 1U;
        p[0x15]--;
    }
}

void moth_damage_knockdown_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    ((s32 (*)()) (&k_moth_knockdown_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 0) {
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    (*(u16 *)((s8 *)(temp_s1) + (0x1C))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(temp_s1) + (0x1E))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(temp_s1) + (0x20))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
}

void moth_damage_knockdown_start(void *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    sndmgr_queue_actor_sfx(3, arg0);
    (*(s8 *)((s8 *)(temp_s1) + (0x2A))) = 0;
    if ((*(u8 *)((s8 *)(arg0) + (0x2BC))) == 0) {
        (*(s8 *)((s8 *)(arg0) + (0x2BA))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000000;
        (*(u8 *)((s8 *)(arg0) + (0x2BD))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x2BD))) | 0x80);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(s8 *)((s8 *)(temp_s1) + (0x2B))) = 1;
        (*(s8 *)((s8 *)(temp_s1) + (0x14))) = 0;
        (*(u8 *)((s8 *)(temp_s1) + (0xC))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
        (*(u8 *)((s8 *)(temp_s1) + (0xD))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
        (*(u8 *)((s8 *)(temp_s1) + (0xE))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
        return;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2C5))) != 0) {
        moth_damage_light(arg0, arg1, arg2);
        return;
    }
    (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    if ((*(u8 *)((s8 *)(arg0) + (0x2D7))) == 0) {
        sndmgr_queue_actor_sfx(3, arg0);
    }
    (*(u8 *)((s8 *)(arg0) + (0x2D7))) = 0U;
    moth_spawn_part_fx(arg0, 0, k_moth_weapon_fx_id_tbl[(*(u8 *)((s8 *)(arg0) + (5))) - 1]);
    moth_damage_fall_setup(arg0, arg1, arg2);
}

void moth_damage_fall_setup(MothFallSetupWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(MothFallSetupWork *, s32, s32, s32);

    extern void skelanim_step_euler_keyframe(MothFallSetupWork *, s32, s32, s32);
    extern MothFallSetupGameState g_game_state;
    extern MothFallSetupWork g_player_actor;

    MothFallSetupWork *target;
    MothFallSetupSub *s;

    if (arg0->sub.target_partner != 0) {
        target = g_game_state.partner_actor;
    } else {
        target = &g_player_actor;
    }
    s = &arg0->sub;
    arg0->vel_x = 0;
    arg0->vel_y = s->saved_vel_x;
    arg0->vel_z = s->saved_vel_y;
    if (arg0->vel_y < 0) {
        arg0->vel_y = 40;
    }
    arg0->fall_timer = 40;
    actor_turn_toward_xz(arg0, target->pos_x, target->pos_z, -0x100);
    s->can_swoop_hit = 0;
    s->can_grab = 0;
    s->can_perch = 0;
    moth_check_flee_threshold(arg0);
    arg0->prev_weapon_id = arg0->routine_1;
    if (arg0->anim_state.b[0] != 4) {
        arg0->anim_state.w = 0x04000F00;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    arg0->same_wpn_flag = 0;
}

void moth_damage_bullet_blood(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();

    moth_spawn_part_fx(arg0, (actor_rand_u8() + 1) & 1, 0);
    moth_damage_light(arg0, arg1, arg2);
}

void moth_damage_heavy_hit(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        moth_spawn_part_fx(arg0, 0, 7);
        moth_damage_knockdown_start(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_moth_knockdown_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_damage_flame_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    k_moth_flame_dmg_state_tbl[(*(u8 *)((s8 *)(arg0) + (6)))](arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 3) {
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    (*(u16 *)((s8 *)(arg0) + (0x2D0))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(arg0) + (0x2D2))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(arg0) + (0x2D4))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
}

void moth_damage_flame_scorch(MothFlameScorchWork *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();

    u32 var_a2;
    s32 off;

    sndmgr_queue_actor_sfx(3, arg0);
    arg0->prev_weapon_id = arg0->routine_1;
    if (!(arg0->wing_state & 1)) {
        arg0->routine_1 = 7U;
        moth_spawn_part_fx(arg0, 0, 3);
        return;
    }
    arg0->invuln_flags |= 0x80;
    arg0->scorch_hp -= 0xF;
    if (arg0->scorch_hp < 0) {
        arg0->scorch_hp = 0;
    }
    if (arg0->scorch_hp == 0) {
        for (var_a2 = 3; var_a2 < 7U; var_a2++) {
            u8 *p = arg0->parts + 0x60;
            (*(s32 *)(p + (var_a2 * 0x178))) = k_moth_scorch_tint_tbl[(s8)(arg0->scorch_hp / 10)];
        }
    }
    if (arg0->airborne_flag == 0) {
        arg0->routine_sub = 0x200;
        return;
    }
    if (arg0->perched_flag != 0) {
        arg0->routine_sub = 0x300;
        return;
    }
    arg0->routine_sub = 0x100;
    moth_damage_fall_setup(arg0, arg1, arg2);
}

void moth_damage_burning_fall(s32 arg0) {
    extern s32 actor_rand_u8();

    moth_swoop_glide((void *)arg0);
    moth_spawn_wing_fx(arg0, 3, actor_rand_u8() & 7);
}

void moth_damage_burn_wings_off(MothBurnWingsWork *arg0) {
    MothBurnWingsSub *t0 = &arg0->ai_sub;
    u32 i;
    MothBurnPart *p;

    switch (*((u8 *)arg0 + 7)) {
    case MOTH_BURN_WINGS_INIT:
        *((u8 *)arg0 + 7) = 1;
        arg0->anim_state = 0;
        arg0->pos_y = arg0->floor_y;
        t0->burn_active = 1;
        t0->burn_sub = 0;
        t0->wing_state |= 0x80;
        if (t0->scorch_hp == 0) {
            for (i = 3; i < 7; i++) {
                p = &arg0->parts[i];
                p->scale_z = 0xFFF;
                p->scale_y = 0xFFF;
                p->scale_x = 0xFFF;
                p->flags |= 0x400;
            }
            t0->burn_timer = 0x20;
        }
    case MOTH_BURN_WINGS_SHRINK:
        for (i = 3; i < 7; i++) {
            p = &arg0->parts[i];
            p->scale_x -= 0x80;
            p->scale_y -= 0x80;
            p->scale_z -= 0x80;
        }
        if (p->scale_x <= 0x400) {
            *((u8 *)arg0 + 7) = 2;
        }
        break;
    case MOTH_BURN_WINGS_SWAP:
        if (arg0->ai_sub.scorch_hp == 0) {
            MothBurnPart *src = &arg0->parts[13];
            MothBurnPart *dst = &arg0->parts[3];
            for (i = 0; i < 4; i++, src++, dst++) {
                dst->flags &= ~0x400;
                dst->mesh.mesh_ptr_a = src->mesh.mesh_ptr_a;
                dst->mesh.mesh_ptr_c = src->mesh.mesh_ptr_c;
                dst->mesh.mesh_ptr_b = src->mesh.mesh_ptr_b;
                dst->mesh.mesh_ptr_d = src->mesh.mesh_ptr_d;
                dst->mesh.tint_color = src->mesh.tint_color;
            }
            arg0->ai_sub.wing_state = 0;
        } else {
            arg0->ai_sub.burn_timer = 0x10;
        }
        arg0->routine_word = 0x01010000;
        arg0->ai_sub.wing_state &= 0x7F;
        arg0->invuln_flags &= 0x7F;
        t0->saved_r1 = *((u8 *)arg0 + 5);
        t0->saved_r2 = *((u8 *)arg0 + 6);
        t0->saved_r3 = *((u8 *)arg0 + 7);
        break;
    }
}

void moth_damage_burning_wall_drop(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);


    moth_wall_perch_drop((MothActorWork *)arg0, arg1, arg2);
    moth_spawn_wing_fx(arg0, 3, actor_rand_u8() & 7);
}

void moth_damage_acid_hit(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe();


    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        moth_spawn_wing_fx(arg0, 8, actor_rand_u8() & 3);
        moth_spawn_wing_fx(arg0, 8, (actor_rand_u8() & 3) | 4);
        moth_damage_knockdown_start(arg0, arg1, arg2);
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_moth_knockdown_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_damage_spark_hit(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        moth_damage_knockdown_start(arg0, arg1, arg2);
        (*(s8 *)((s8 *)(arg0) + (0x2CF))) = 0x14;
        return;
    }
    ((s32 (*)(void *, s32, s32)) (&k_moth_knockdown_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_damage_flamethrower_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    ((s32 (*)(void *, s32, s32)) (&k_moth_flamethrower_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 3) {
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    (*(u16 *)((s8 *)(arg0) + (0x2D0))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(arg0) + (0x2D2))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(arg0) + (0x2D4))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
}

void moth_damage_flamethrower_burn(MothFlamethrowerWork *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);

    extern void sndmgr_queue_actor_sfx(s32, MothFlamethrowerWork *);

    u32 i;
    MothFlamethrowerPart *p;

    if (arg0->routine_1 == arg0->prev_weapon_id) {
        arg0->same_wpn_flag = 1;
    }
    arg0->scorch_hp -= 6;
    if (arg0->scorch_hp < 0) {
        arg0->scorch_hp = 0;
    }
    if (!(arg0->wing_state & 1) || arg0->scorch_hp != 0) {
        if (arg0->burn_sfx_timer == 0) {
            moth_spawn_wing_fx(arg0, 3, actor_rand_u8() & 7);
            arg0->burn_sfx_timer = 15;
        }
        moth_damage_light(arg0, arg1, arg2);
        return;
    }
    arg0->invuln_flags |= 0x80;
    arg0->prev_weapon_id = arg0->routine_1;
    if (arg0->scorch_hp == 0) {
        for (i = 3; i < 7; i++) {
            p = (MothFlamethrowerPart *)((u32)arg0->parts + (u32)(i * sizeof(MothFlamethrowerPart)));
            p->tint_color = k_moth_scorch_tint_tbl[(s8)(arg0->scorch_hp / 10)];
        }
    }
    if (arg0->same_wpn_flag == 0) {
        sndmgr_queue_actor_sfx(3, arg0);
    }
    arg0->same_wpn_flag = 0;
    if (arg0->airborne_flag == 0) {
        arg0->routine_sub = 0x200;
        return;
    }
    if (arg0->perched_flag != 0) {
        arg0->routine_sub = 0x300;
        return;
    }
    arg0->routine_sub = 0x100;
    moth_damage_fall_setup(arg0, arg1, arg2);
}

void moth_death_dispatch(void *arg0) {
    (*(s16 *)((s8 *)(arg0) + (0x64))) = 0;
    ((s32 (*)()) (k_moth_death_weapon_tbl)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])();
    actor_set_defeated_flag(arg0);
}

void moth_death_standard_dispatch(void *arg0) {
    extern s32 k_moth_death_std_state_tbl;

    ((s32 (*)()) (&k_moth_death_std_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void moth_death_start(void *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();

    moth_spawn_part_fx(arg0, 0, (s32) k_moth_weapon_fx_id_tbl[(*(u8 *)((s8 *)(arg0) + (5))) - 1]);
    sndmgr_queue_actor_sfx(6, arg0);
    if ((*(u8 *)((s8 *)(arg0) + (0x2BC))) == 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        moth_death_ground_collapse(arg0, arg1, arg2);
        return;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2C5))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (0x68))) = 0;
        moth_set_hitbox_mode(arg0, 0);
    }
    (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    moth_damage_fall_setup(arg0, arg1, arg2);
}

void moth_death_air_fall(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    moth_swoop_glide((void *)arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void moth_death_ground_collapse(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x07000F00;
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
}

void moth_death_explosive(MothExplosiveWork *arg0, s32 arg1, s32 arg2) {
    extern MothExplosiveGameState g_game_state;
    extern void (*k_moth_death_std_state_tbl[])(MothExplosiveWork *, s32, s32);

    u32 i;
    u32 id = arg0->routine_1;
    MothExplosivePart *base;
    MothExplosivePart *p;

    if (arg0->routine_2 == 0) {
        if (id == 9) {
            moth_spawn_part_fx(arg0, 0, 4);
        }
        moth_spawn_part_fx(arg0, 2, 1);
        if (arg0->hit_count < 3 || id != 9) {
            if (id == 9 || id == 0x11 || id == 0x13) {
                for (i = 0; i < 13; i++) {
                    p = &arg0->parts[i];
                    p->tint_color = 0x502040;
                }
                moth_spawn_part_fx(arg0, 0, 13);
            }
            base = arg0->parts;
            p = &base[2];
            if (g_game_state.gore_flags & 8) {
                u16 rot_y;
                base[2].flags |= 0x44A;
                rot_y = arg0->rot_y;
                p->launch_vel_x = -0x1E;
                p->launch_vel_y = -0x14;
                p->launch_spin_x = 2;
                p->launch_grav = -5;
                p->launch_spin_y = 0;
                p->tint_color = 0x101010;
                p->scale_x = 0xC00;
                p->scale_y = 0xC00;
                p->scale_z = 0xC00;
                p->launch_yaw = rot_y;
            }
            for (i = 14; i < 18; i++) {
                moth_spawn_wing_fx(arg0, 1, i);
                moth_spawn_wing_fx(arg0, 12, i);
            }
        }
        moth_death_start(arg0, arg1, arg2);
        return;
    }
    k_moth_death_std_state_tbl[arg0->routine_2](arg0, arg1, arg2);
}

void moth_death_flame_dispatch(void *arg0) {
    ((s32 (*)()) (&k_moth_death_flame_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void moth_death_flame_char(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();

    s32 var_v1;
    u32 var_s0;
    s32 col;

    if ((*(u8 *)((s8 *)(arg0) + (0x2BD))) & 1) {
        var_s0 = 0;
        do {
            var_s0 += 1;
            moth_spawn_wing_fx(arg0, 4, actor_rand_u8() & 7);
            moth_spawn_wing_fx(arg0, 3, actor_rand_u8() & 7);
        } while (var_s0 < 4U);
    }
    var_s0 = 0;
    do {
        moth_spawn_wing_fx(arg0, 4, var_s0 + 0xC);
        var_s0 += 1;
    } while (var_s0 < 4U);
    var_s0 = 0;
    col = 0x3F3F3F;
    var_v1 = 0;
    do {
        var_s0 += 1;
        (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + var_v1)) + (0x60))) = col;
        var_v1 += 0x178;
    } while (var_s0 < 0xDU);
    moth_death_start(arg0, arg1, arg2);
}

void moth_death_acid_melt(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern void (*k_moth_death_std_state_tbl[])(void *, s32, s32);

    u32 i;
    MothPartWork *p;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        moth_spawn_wing_fx(arg0, 8, actor_rand_u8() & 3);
        moth_spawn_wing_fx(arg0, 8, (actor_rand_u8() & 3) | 4);
        moth_spawn_wing_fx(arg0, 9, actor_rand_u8() & 3);
        moth_spawn_wing_fx(arg0, 9, (actor_rand_u8() & 3) | 4);
        for (i = 0; i < 13; i++) {
            p = &(*(MothPartWork **)((s8 *)(arg0) + (0x234)))[i];
            p->tint_color = 0x301040;
            p->scale_x = 0x1000;
            p->scale_y.s = 0x1000;
            p->scale_z.s = 0x1000;
            p->flags |= 0x400;
        }
        p = &(*(MothPartWork **)((s8 *)(arg0) + (0x234)))[1];
        p->flags |= 0x10;
        p->melt_ofs_x = 0;
        p->melt_ofs_y = 0;
        p->melt_rate_z = 0x1E;
        p->melt_rate_x = 0x1E;
        p->melt_rate_y = 0x1E;
        moth_death_start(arg0, arg1, arg2);
    } else {
        k_moth_death_std_state_tbl[(*(u8 *)((s8 *)(arg0) + (6)))](arg0, arg1, arg2);
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x2BD))) != 0) {
        for (i = 3; i < 7; i++) {
            p = &(*(MothPartWork **)((s8 *)(arg0) + (0x234)))[i];
            if (p->scale_x >= 0xC01) {
                p->scale_x -= 0x40;
                p->scale_y.u -= 0x40;
                p->scale_z.u -= 0x40;
            }
        }
    }
}

void moth_death_spark_char(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 k_moth_death_std_state_tbl;

    u32 var_a0;
    MothPartWork *p;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        moth_spawn_part_fx(arg0, 2, 0xB);
        (*(s8 *)((s8 *)(arg0) + (0x2CF))) = 0x2D;
        for (var_a0 = 0; var_a0 < 0xDU; var_a0++) {
            p = &(*(MothPartWork **)((s8 *)(arg0) + (0x234)))[var_a0];
            p->tint_color = 0x3F3F4F;
        }
        moth_death_start((void *)arg0, arg1, arg2);
        return;
    }
    ((void (*)(s32, s32, s32)) (&k_moth_death_std_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
}

void moth_attack_noop(void) {

}

void moth_corpse_idle(MothCorpseWork *arg0) {
    extern MothCorpseGameState g_game_state;

    if (arg0->routine_1 == 0) {
        arg0->routine_1 = 1U;
        arg0->be_flg |= 0x42;
        g_game_state.moth_global_flg &= 0xFFDF;
    }
    moth_corpse_blood_pool(arg0);
}

void moth_corpse_blood_pool(void *arg0) {
    void *temp_s0 = *(void **)((u8 *)arg0 + 0x208);
    switch (*(u8 *)((u8 *)arg0 + 0x2CD)) {
    case MOTH_BLOOD_INIT:
        (*(u8 *)((u8 *)arg0 + 0x2CD)) = 1;
        shadow_set_slot_color(temp_s0, 0xAF4FAF00);
        (*(u8 *)((u8 *)arg0 + 0x207)) = 0x5A;
    case MOTH_BLOOD_EXPAND:
        (*(u16 *)((u8 *)temp_s0 + 4)) += 0xA;
        (*(u16 *)((u8 *)temp_s0 + 6)) += 0xE;
        (*(s8 *)((u8 *)arg0 + 0x207)) -= 1;
        if ((*(s8 *)((u8 *)arg0 + 0x207)) == 0) {
            (*(u8 *)((u8 *)arg0 + 0x2CD)) = 2;
        }
        break;
    case MOTH_BLOOD_DONE:
        break;
    }
}

void moth_player_grabbed_cb(MothPlayerGrabWork *arg0, s32 arg1, s32 arg2) {
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);

    extern u32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->routine.b.b1) {
    case MOTH_PLGRAB_START:
        arg0->routine.b.b1 = 1;
        arg0->anim_state = 0x01000F00;
        arg0->move_flags |= 1;
        pad_rumble_add_small(10, 0);
        pad_rumble_add_large(30, 150, 0);
    case MOTH_PLGRAB_LOCKIN:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->routine.b.b1 = 2;
            arg0->anim_state = 0x02000F00;
        }
        break;
    case MOTH_PLGRAB_DRAIN:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if ((actor_rand_u8() & 7) == 0) {
            moth_spawn_part_fx(arg0, k_moth_pl_grab_fx_part_tbl[actor_rand_u8() & 3], 2);
            pad_rumble_add_small((actor_rand_u8() & 3) + 3, actor_rand_u8() & 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 2, 250, actor_rand_u8() & 3);
            pad_rumble_add_small((actor_rand_u8() & 3) + 3, (actor_rand_u8() & 3) + 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 2, 250, (actor_rand_u8() & 3) + 3);
        }
        break;
    case MOTH_PLGRAB_RELEASE_START:
        arg0->routine.b.b1 = 4;
        arg0->anim_state = 0x03000F00;
        pad_rumble_add_large(3, 120, 0);
        pad_rumble_add_large(10, 120, 0);
    case MOTH_PLGRAB_RELEASE_END:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->routine.w = 0x01000000;
            arg0->move_flags &= 0xFE;
            arg0->invuln_flags &= 0x7F;
            arg0->be_flg &= ~0x42;
        }
        break;
    }
    if (arg0->routine.b.b2 != 0) {
        arg0->routine.b.b2 = 0;
        sndmgr_queue_sfx_3d(0x04020001, &arg0->pos_x);
    }
}

void moth_set_wing_rot(void *arg0, s32 arg1, s16 arg2, s16 arg3) {
    void *temp_s0;

    temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + ((arg1 & 0x3F) * 0x178);
    if (!(arg1 & 0x40)) {
        (*(s16 *)((s8 *)(temp_s0) + (0x58))) = (s16) -arg2;
        (*(s16 *)((s8 *)(temp_s0) + (0x5A))) = (s16) -arg3;
        gte_rot_matrix_yxz((unsigned char *)(temp_s0) + 0x58, (unsigned char *)(temp_s0) + 8);
    }
    if (!(arg1 & 0x80)) {
        temp_s0 = (unsigned char *)(temp_s0) + 0x2F0;
        (*(s16 *)((s8 *)(temp_s0) + (0x58))) = arg2;
        (*(s16 *)((s8 *)(temp_s0) + (0x5A))) = arg3;
        gte_rot_matrix_yxz((unsigned char *)(temp_s0) + 0x58, (unsigned char *)(temp_s0) + 8);
    }
}

void moth_update_wings(s32 arg0) {
    extern s32 actor_rand_u8();

    u8 *temp_s0;

    temp_s0 = (u8 *)arg0 + 0x2B4;
    if (temp_s0[0x18] != 0) {
        temp_s0[0x18]--;
        if ((temp_s0[9] & 1) && (temp_s0[0x18] & 1)) {
            moth_spawn_wing_fx(arg0, 3, actor_rand_u8() & 7);
        }
    }
    if (temp_s0[9] & 0x80) {
        ((s32 (*)(s32, void *)) (&k_moth_wing_state_tbl)[temp_s0[6]])(arg0, temp_s0);
    }
}

void moth_wing_flap_burst(s32 arg0, void *arg1) {
    u8 temp_v0;

    if ((*(u8 *)((s8 *)(arg1) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg1) + (1))) = 0xCU;
    }
    moth_wing_flap_step(arg0, arg1);
    temp_v0 = (*(u8 *)((s8 *)(arg1) + (1))) - 1;
    (*(u8 *)((s8 *)(arg1) + (1))) = temp_v0;
    if ((temp_v0 << 0x18) == 0) {
        (*(u8 *)((s8 *)(arg1) + (9))) = (u8) ((*(u8 *)((s8 *)(arg1) + (9))) & 0x7F);
    }
    moth_set_wing_rot(arg0, 3, (*(s16 *)((s8 *)(arg1) + (2))), 0);
    moth_set_wing_rot(arg0, 4, (*(s16 *)((s8 *)(arg1) + (4))), 0);
}

void moth_wing_flap_loop(s32 arg0, void *arg1) {
    moth_wing_flap_step(arg0, arg1);
    moth_set_wing_rot(arg0, 3, (*(s16 *)((s8 *)(arg1) + (2))), 0);
    moth_set_wing_rot(arg0, 4, (*(s16 *)((s8 *)(arg1) + (4))), 0);
}

void moth_wing_flap_single(s32 arg0, void *arg1) {
    if ((*(u8 *)((s8 *)(arg1) + (7))) == 0) {
        (*(s8 *)((s8 *)(arg1) + (1))) = 0;
    }
    moth_wing_flap_step(arg0, arg1);
    if ((*(s8 *)((s8 *)(arg1) + (1))) == 0) {
        if ((*(u8 *)((s8 *)(arg1) + (7))) == 2) {
            (*(s8 *)((s8 *)(arg1) + (1))) = 1;
        }
    } else if ((*(u8 *)((s8 *)(arg1) + (7))) == 1) {
        (*(u8 *)((s8 *)(arg1) + (9))) = (u8) ((*(u8 *)((s8 *)(arg1) + (9))) & 0x7F);
    }
    moth_set_wing_rot(arg0, 0x83, (*(s16 *)((s8 *)(arg1) + (2))), 0);
    moth_set_wing_rot(arg0, 0x84, (*(s16 *)((s8 *)(arg1) + (4))), 0);
}

void moth_wing_flap_step(s32 arg0, void *arg1) {
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg1) + (7)));
    switch (temp_v1) {
    case MOTH_FLAP_INIT:
        (*(u8 *)((s8 *)(arg1) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg1) + (2))) = -0x100;
        (*(s16 *)((s8 *)(arg1) + (4))) = -0x100;

    case MOTH_FLAP_UPSTROKE:
        (*(s16 *)((s8 *)(arg1) + (2))) += 0x200;
        if ((*(s16 *)((s8 *)(arg1) + (2))) >= 0x300) {
            (*(u8 *)((s8 *)(arg1) + (7))) = 2U;
            (*(s16 *)((s8 *)(arg1) + (2))) = 0x300;
        }
        break;
    case MOTH_FLAP_DOWNSTROKE:
        (*(s16 *)((s8 *)(arg1) + (2))) -= 0x200;
        if ((*(s16 *)((s8 *)(arg1) + (2))) < -0xFF) {
            (*(u8 *)((s8 *)(arg1) + (7))) = 1U;
            (*(s16 *)((s8 *)(arg1) + (2))) = -0x100;
        }
        break;
    }
    (*(u16 *)((s8 *)(arg1) + (4))) = (*(u16 *)((s8 *)(arg1) + (2)));
}

s32 *moth_select_target(void *arg0) {
    extern MothSelectTargetGameState g_game_state;
    extern s32 g_player_actor;

    s32 *var_a2;
    s32 temp_a1;

    var_a2 = &g_player_actor;
    (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 0;
    if (g_game_state.status_flg & 0x10000000) {
        temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x290)));
        if (((temp_a1 & 0xC0000000) == 0x40000000) && ((u32) (temp_a1 & 0x3FFFFFFF) < (u32) (*(u32 *)((s8 *)(arg0) + (0x28C))))) {
            var_a2 = g_game_state.partner_actor;
            (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 1;
        }
    }
    return var_a2;
}

s32 moth_check_target_in_cone(void *arg0, s32 arg1, s32 arg2, s16 arg3) {
    extern s32 actor_calc_turn_step_xz();

    extern MothConeCheckGameState g_game_state;
    extern u8 g_player_actor[];

    MothTargetWork *target;
    s32 dist;
    s32 res;

    if (arg1 != 0) {
        target = (MothTargetWork *)g_game_state.partner_actor;
        dist = (*(s32 *)((s8 *)(arg0) + (0x290))) & 0x3FFFFFFF;
    } else {
        target = (MothTargetWork *)g_player_actor;
        dist = (*(s32 *)((s8 *)(arg0) + (0x28C)));
    }
    res = actor_calc_turn_step_xz(arg0, target->pos_x, target->pos_z, arg3);
    if ((dist < arg2) && (res == 0)) {
        if (target->life >= 0) {
            if (!(target->damage_cnt & 0x80)) {
                return 1;
            }
        }
    }
    return 0;
}

s32 moth_apply_swoop_hit(s32 arg0) {
    extern s32 actor_same_facing_hemi();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pl_apply_damage();
    extern f32 sndmgr_queue_actor_sfx();

    extern MothSwoopHitGameState g_game_state;
    extern s32 g_player_actor;

    if (moth_check_target_in_cone(arg0, 0, 0x73A, 0x180) != 0) {
        sndmgr_queue_actor_sfx(4, arg0);
        if (pl_apply_damage(0x14, 0) != 2) {
            moth_set_target_damage(0, actor_same_facing_hemi(arg0, (s32)&g_player_actor) & 0xFF);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, 0xFA, 0);
            return 1;
        }
        moth_set_target_dead(0);
        g_game_state.player_be_flg |= 2;
        return 2;
    }
    if ((g_game_state.status_flg & 0x10000000) && (moth_check_target_in_cone(arg0, 1, 0x73A, 0x180) != 0)) {
        sndmgr_queue_actor_sfx(4, arg0);
        if (partner_ai_apply_damage(0x14, 0, 0) != 2) {
            moth_set_target_damage(1, actor_same_facing_hemi(arg0, g_game_state.partner_actor) & 0xFF);
            return 1;
        }
        moth_set_target_dead(1);
        return 2;
    }
    return 0;
}

void moth_set_target_damage(s32 arg0, s32 arg1) {
    extern MothTargetDmgGameState g_game_state;
    extern s32 g_player_actor;

    s32 *var_a0;

    if (arg0 != 0) {
        var_a0 = g_game_state.partner_actor;
    } else {
        var_a0 = &g_player_actor;
    }
    (*(s8 *)((s8 *)(var_a0) + (4))) = 2;
    (*(s8 *)((s8 *)(var_a0) + (5))) = arg1 + 2;
    (*(s8 *)((s8 *)(var_a0) + (6))) = 0;
    (*(s8 *)((s8 *)(var_a0) + (7))) = 0;
    (*(u8 *)((s8 *)(var_a0) + (0x26F))) |= 0x80;
}

void moth_set_target_dead(s32 arg0) {
    extern MothTargetDeadGameState g_game_state;
    extern u8 g_player_actor[];

    u8 *var_v1;
    if (arg0 != 0) {
        var_v1 = g_game_state.partner_actor;
    } else {
        var_v1 = g_player_actor;
    }
    var_v1[4] = 3;
    var_v1[5] = 0;
    var_v1[6] = 0;
    var_v1[7] = 0;
}

void moth_spawn_part_fx(void *arg0, s32 arg1, u8 arg2) {
    extern s32 esp_spawn_basic();
    extern MothPartnerGameState g_game_state;
    extern s32 g_player_actor;
    extern MothPartFxEntry k_moth_esp_def_tbl[];

    SVECTOR sp10;
    s32 a1;
    void *v0;
    MothPartWork *part;
    MothPartFxEntry *s0;
    u8 flag;
    u32 id;

    void *p;
    s0 = &k_moth_esp_def_tbl[arg2];
    p = (void *)((u32)arg0 | (((u32)arg0 << 1) & 1U));
    if (*(u8 *)((s8 *)p + 0x2B4) != 0) {
        v0 = g_game_state.partner_actor;
    } else {
        v0 = &g_player_actor;
    }
    a1 = (s16)actor_atan2_xz(
        *(s16 *)((s8 *)arg0 + 0x2A),
        *(s16 *)((s8 *)arg0 + 0x32),
        *(s16 *)((s8 *)v0 + 0x2A),
        *(s16 *)((s8 *)v0 + 0x32));
    part = &(*(MothPartWork **)((s8 *)p + 0x234))[arg1 & 0xFF];
    flag = s0->world_space_flg;
    id = flag & 0x7F;
    if (!(flag & 0x80)) {
        sp10.vx = part->world_x_lo;
        sp10.vy = part->world_y_lo;
        sp10.vz = part->world_z_lo;
        esp_spawn_basic((id << 0x18) | ((s0->esp_seq_base + s0->esp_seq_ofs) << 0x10) | s0->esp_param, a1, &k_gte_identity_mtx, &sp10);
    } else {
        sp10.vz = 0;
        sp10.vy = 0;
        sp10.vx = 0;
        esp_spawn_basic((id << 0x18) | ((s0->esp_seq_base + s0->esp_seq_ofs) << 0x10) | s0->esp_param, a1, part->world_mtx, &sp10);
    }
}

void moth_spawn_wing_fx(void *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic();
    extern MothWingFxEntry k_moth_esp_def_tbl[];

    SVECTOR sv1;
    SVECTOR sv2;
    s16 *q;
    s32 idx;
    MothWingFxEntry *t1;
    s32 id;
    MothPartWork *p;

    q = &k_moth_wing_fx_ofs_tbl[arg2 * 4];
    idx = *q++;
    id = arg1 & 0x7F;
    t1 = &k_moth_esp_def_tbl[id];
    p = &(*(MothPartWork **)((u8 *)arg0 + 0x234))[idx];
    if (!(arg1 & 0x80)) {
        sv1.vx = *q++;
        sv1.vy = *q++;
        sv1.vz = *q;
        esp_spawn_basic(((t1->b0 & 0x7F) << 24) | ((t1->b1 + t1->h2) << 16) | t1->h4, *(s16 *)((u8 *)arg0 + 0x66), p->world_mtx, &sv1);
    } else {
        sv1.vx = p->world_x_lo;
        sv1.vy = *(s16 *)((u8 *)arg0 + 0x25E);
        sv1.vz = p->world_z_lo;
        sv2.vx = q[0];
        sv2.vy = 0;
        sv2.vz = q[2];
        moth_spawn_rotated_fx(arg0, id, &sv1, &sv2);
    }
}

void moth_spawn_rotated_fx(void *arg0, s32 arg1, SVECTOR *arg2, s32 arg3) {
    extern s32 esp_spawn_basic();
    extern MothRotFxEntry k_moth_esp_def_tbl[];

    SVECTOR sv;
    MATRIX mat;
    MothRotFxEntry *temp_s0;

    temp_s0 = &k_moth_esp_def_tbl[arg1 & 0x7F];
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, &mat);
    gte_apply_matrix_sv_asm(&mat, arg3, &sv);
    sv.vx += arg2->vx;
    sv.vy += arg2->vy;
    sv.vz += arg2->vz;
    esp_spawn_basic(((temp_s0->b0 & 0x7F) << 0x18) | ((temp_s0->b1 + temp_s0->h2) << 0x10) | temp_s0->h4, (*(s16 *)((s8 *)(arg0) + (0x66))), &k_gte_identity_mtx, &sv);
}

void moth_set_hitbox_mode(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x320;
        (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x3E8;
        (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x320;
        (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x578;
        return;
    }
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x7D0;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 4;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 4;
}
