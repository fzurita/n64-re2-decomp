/* Merged Pure-C TU: ovl28/ovl28_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum BirkinG1IdleStep {
    G1_IDLE_INIT  = 0,
    G1_IDLE_PULSE = 1
} BirkinG1IdleStep;

typedef enum BirkinG1WalkStep {
    G1_WALK_INIT = 0,
    G1_WALK_LOOP = 1
} BirkinG1WalkStep;

typedef enum BirkinG1SwingStep {
    G1_SWING_INIT = 0,
    G1_SWING_EXEC = 1
} BirkinG1SwingStep;

typedef enum BirkinG1JabStep {
    G1_JAB_INIT = 0,
    G1_JAB_EXEC = 1
} BirkinG1JabStep;

typedef enum BirkinG1OverheadSmashStep {
    G1_SMASH_APPROACH_INIT    = 0,
    G1_SMASH_APPROACH         = 1,
    G1_SMASH_STRIKE_INIT      = 2,
    G1_SMASH_STRIKE           = 3,
    G1_SMASH_KILL_STEP_INIT   = 4,
    G1_SMASH_KILL_STEP        = 5,
    G1_SMASH_KILL_STRIKE_INIT = 6,
    G1_SMASH_KILL_STRIKE      = 7,
    G1_SMASH_KILL_ROAR_INIT   = 8,
    G1_SMASH_KILL_ROAR        = 9,
    G1_SMASH_KILL_WALK_INIT   = 10,
    G1_SMASH_KILL_WALK        = 11
} BirkinG1OverheadSmashStep;

typedef enum BirkinG1BackstepStep {
    G1_BACKSTEP_INIT = 0,
    G1_BACKSTEP_MOVE = 1
} BirkinG1BackstepStep;

typedef enum BirkinG1PipeClangStep {
    G1_CLANG_INIT   = 0,
    G1_CLANG_RECOIL = 1
} BirkinG1PipeClangStep;

typedef enum BirkinG1RageRoarStep {
    G1_ROAR_INIT = 0,
    G1_ROAR_PLAY = 1
} BirkinG1RageRoarStep;

typedef enum BirkinG1RetreatJumpStep {
    G1_RETREAT_FIND_TARGET = 0,
    G1_RETREAT_WALK        = 1,
    G1_RETREAT_ALIGN_LEDGE = 2,
    G1_RETREAT_JUMP_INIT   = 3,
    G1_RETREAT_JUMP        = 4,
    G1_RETREAT_DONE        = 5
} BirkinG1RetreatJumpStep;

typedef enum BirkinG1MutateIntroStep {
    G1_MUTATE_WAIT      = 0,
    G1_MUTATE_WALK_IN   = 1,
    G1_MUTATE_GRAB_PIPE = 2,
    G1_MUTATE_CONVULSE  = 3,
    G1_MUTATE_TRANSFORM = 4,
    G1_MUTATE_EYE_OPEN  = 5,
    G1_MUTATE_ROAR_A    = 6,
    G1_MUTATE_ROAR_B    = 7
} BirkinG1MutateIntroStep;

typedef enum BirkinG1ImplantSceneStep {
    G1_IMPLANT_INIT        = 0,
    G1_IMPLANT_WAIT        = 1,
    G1_IMPLANT_EXTEND      = 2,
    G1_IMPLANT_PULSE_INIT  = 3,
    G1_IMPLANT_PULSE       = 4,
    G1_IMPLANT_INJECT      = 5,
    G1_IMPLANT_DETACH      = 6,
    G1_IMPLANT_DROP_BOUNCE = 7,
    G1_IMPLANT_WRITHE_UP   = 8,
    G1_IMPLANT_WRITHE_DOWN = 9
} BirkinG1ImplantSceneStep;

typedef enum BirkinG1EmbryoWritheStep {
    G1_EMBRYO_INIT   = 0,
    G1_EMBRYO_PULSE  = 1,
    G1_EMBRYO_SHRINK = 2,
    G1_EMBRYO_VANISH = 3,
    G1_EMBRYO_DONE   = 4
} BirkinG1EmbryoWritheStep;

typedef enum BirkinG1ScriptWalkAStep {
    G1_SCWALK_A_WAIT        = 0,
    G1_SCWALK_A_WALK_1      = 1,
    G1_SCWALK_A_PAUSE_INIT  = 2,
    G1_SCWALK_A_PAUSE       = 3,
    G1_SCWALK_A_WALK_2_INIT = 4,
    G1_SCWALK_A_WALK_2      = 5
} BirkinG1ScriptWalkAStep;

typedef enum BirkinG1ScriptWalkBStep {
    G1_SCWALK_B_WAIT        = 0,
    G1_SCWALK_B_WALK_1      = 1,
    G1_SCWALK_B_ACTION_INIT = 2,
    G1_SCWALK_B_ACTION      = 3,
    G1_SCWALK_B_WAIT_2      = 4,
    G1_SCWALK_B_WALK_2      = 5,
    G1_SCWALK_B_DONE        = 6
} BirkinG1ScriptWalkBStep;

typedef enum BirkinG1FlinchStep {
    G1_FLINCH_INIT = 0,
    G1_FLINCH_PLAY = 1
} BirkinG1FlinchStep;

typedef enum BirkinG1BloodSprayState {
    G1_SPRAY_IDLE   = 0,
    G1_SPRAY_START  = 1,
    G1_SPRAY_ACTIVE = 2
} BirkinG1BloodSprayState;

typedef enum BirkinG1DieCounterStep {
    G1_DIE_COUNTER_INIT   = 0,
    G1_DIE_COUNTER_FLINCH = 1,
    G1_DIE_COUNTER_ROAR   = 2,
    G1_DIE_COUNTER_SWING  = 3
} BirkinG1DieCounterStep;

typedef enum BirkinG1PlKnockbackStep {
    G1_PL_KNOCKBACK_INIT = 0,
    G1_PL_KNOCKBACK_PLAY = 1
} BirkinG1PlKnockbackStep;

typedef enum BirkinG1PlSlideStep {
    G1_PL_SLIDE_INIT      = 0,
    G1_PL_SLIDE_FLY       = 1,
    G1_PL_SLIDE_LAND_INIT = 2,
    G1_PL_SLIDE_LAND      = 3,
    G1_PL_SLIDE_RECOVER   = 4
} BirkinG1PlSlideStep;

typedef enum BirkinG1PlSmashDeathStep {
    G1_PL_SMASH_DEATH_INIT = 0,
    G1_PL_SMASH_DEATH_PLAY = 1,
    G1_PL_SMASH_DEATH_DONE = 2
} BirkinG1PlSmashDeathStep;

typedef enum BirkinG1EyelidBlinkStep {
    G1_EYELID_BLINK_CLOSE = 0,
    G1_EYELID_BLINK_OPEN  = 1
} BirkinG1EyelidBlinkStep;

typedef enum BirkinG1EyelidTwitchStep {
    G1_EYELID_TWITCH_CLOSE = 0,
    G1_EYELID_TWITCH_OPEN  = 1,
    G1_EYELID_TWITCH_SHUT  = 2
} BirkinG1EyelidTwitchStep;

typedef enum BirkinG1OrganPulseStep {
    G1_ORGAN_PULSE_INIT     = 0,
    G1_ORGAN_PULSE_EXPAND   = 1,
    G1_ORGAN_PULSE_CONTRACT = 2
} BirkinG1OrganPulseStep;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 x;
    s16 z;
} BirkinG1Pos2s;
typedef struct {
    u8 pad00[8];
    u8 local_mtx_raw[0x50];
    u8 rot_raw[2];
    s16 rot_y;
    u8 pad5C[0x11C];
} BirkinG1HeadPart;
typedef struct {
    u8 pad00[4];
    u8 state_word;
    u8 pad05[0x61];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 anim_ptr_a;
    u8 pad1A8[0x70];
    s32 anim_ptr_b;
    u8 pad21C[0x18];
    BirkinG1HeadPart *parts;
    u8 pad238[0x18];
    void *target_actor;
    u8 pad254[0x1B];
    u8 invuln_timer;
    u8 pad270[0x44];
    u8 flinch_decay_timer;
    u8 flinch_accum;
    u8 attack_cooldown;
    u8 retreat_pt_idx;
    u16 ai_flags;
    u8 pulse_phase;
    u8 pad2BB[0xD];
    u8 fire_fx_cooldown;
} BirkinG1UpdateActor;
typedef struct {
    u8 pad0[0x19A60];
    u32 game_status_flg;
    u8 pad19A64[0x7B96];
    s16 room_no;
} BirkinG1UpdateGameState;
typedef struct {
    u8 b[15];
} BirkinG1EyePolyIds;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0xC];
    s16 weight_a;
    u8 pad0E[2];
    s16 weight_b;
} BirkinG1InitMorphWeights;
typedef struct BirkinG1InitPart {
    u32 flags;
    u8 pad04[4];
    u8 local_mtx_raw[0x14];
    s32 local_tx;
    s32 local_ty;
    s32 local_tz;
    u8 pad28[0x10];
    u8 world_mtx_raw[0x14];
    s32 world_x;
    u8 pad50[8];
    SVECTOR rot;
    u8 pad60[4];
    void *parent_mtx_ptr;
    u8 pad68[0x40];
    s32 mesh_ptr_0;
    s32 mesh_ptr_1;
    s32 mesh_ptr_2;
    s32 mesh_ptr_3;
    u8 padB8[0xC];
    s16 vtx_cnt;
    s16 nrm_cnt;
    s32 prim_ptr_a;
    s32 prim_ptr_b;
    u8 padD0[0x50];
    BirkinG1InitMorphWeights *morph;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[2];
    struct BirkinG1InitPart *parent_part;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    s16 col_w;
    s16 col_d;
    s16 col_h;
    u8 pad13C[0x3C];
} BirkinG1InitPart;
typedef struct {
    u8 pad0[0xE];
    s8 flags;
} BirkinG1ShadowSlot;
typedef struct {
    u32 flags;
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } state;
    u8 actor_id;
    u8 pad09[0x123];
    s16 col_rad_x;
    s16 col_rad_z;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    s16 col_w;
    s16 col_d;
    s16 col_h;
    u8 pad13C[0x6E];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    u32 anim_cmd;
    u8 pad1EC;
    s8 neck_bone_a;
    s8 neck_bone_b;
    s8 neck_bone_c;
    u8 pad1F0[2];
    s16 hp;
    u8 pad1F4[0x13];
    s8 swing_hit_flg;
    BirkinG1ShadowSlot *shadow_slot;
    u8 pad20C[0x28];
    BirkinG1InitPart *parts;
    u8 pad238[0x24];
    s8 room_flags;
    s8 head_part_idx;
    u8 pad25E[6];
    s16 ofs_x;
    u8 pad266[2];
    s16 ofs_y;
    u8 pad26A[2];
    s16 ofs_z;
    u8 pad26E;
    s8 invuln_timer;
    u8 pad270[0xA];
    s16 scale_y_base;
    u8 pad27C[8];
    s32 active_flg;
    u8 pad288[2];
    s16 attack_power;
    u8 pad28C[0x28];
    s8 flinch_decay_timer;
    s8 flinch_accum;
    s8 attack_cooldown;
    u8 pad2B7;
    s16 ai_flags;
    s8 pulse_phase;
    u8 pad2BB;
    s8 eyelid_state;
    s8 eyelid_step;
    u8 pad2BE[5];
    s8 spray_state;
    u8 pad2C4[4];
    s8 fire_fx_cooldown;
} BirkinG1InitActor;
typedef struct {
    u8 pad0[0x18298];
    void *em_pl_grab_tbl[0x40];
    void *em_pl_death_tbl[0x40];
    u8 pad18498[0x15A4];
    u32 difficulty_flg;
    u8 pad19A40[0x300];
    BirkinG1InitActor *host_actor;
} BirkinG1InitGameState;
typedef struct { u8 pad[5]; u8 sub_routine; } BirkinG1AltMoveActor;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad2;
    s32 player_pos_z;
} BirkinG1IdleGameState;
typedef struct {
    u8 pad00[0xC];
    s16 weight_a;
    s16 weight_pad;
    s16 weight_b;
} BirkinG1IdleMorphWeights;
typedef struct {
    u8 pad00[0x120];
    BirkinG1IdleMorphWeights *morph;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[0x4E];
} BirkinG1IdlePart;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[0x1E1];
    u32 anim_cmd;
    u8 pad1EC[0x1A];
    s8 swing_mode;
    s8 swing_hit_flg;
    u8 pad208[0x2C];
    BirkinG1IdlePart *parts;
    u8 pad238[0x24];
    u8 room_flags;
    u8 pad25D[0x1D];
    s16 scale_y_base;
} BirkinG1IdleActor;
typedef struct {
    u32 flags;
    u32 state_word;
    u8 pad08[0x284];
    u32 dist_to_player;
    u8 pad290[0x26];
    u8 attack_cooldown;
    u8 pad2B7;
    u16 ai_flags;
} BirkinG1WalkThinkActor;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad2;
    s32 player_pos_z;
    u8 pad3[0x19CEF - 0x19AB4];
    u8 player_invuln_flg;
} BirkinG1WalkThinkGameState;
typedef struct {
    u8 pad[0x18290];
    s32 walk_quad_ptr;
} BirkinG1WalkExecGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG1SwingVec3s;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u16 anim_blend;
    u16 start_frame;
    u16 anim_speed;
} BirkinG1PipeSwingEntry;
typedef struct {
    BirkinG1PipeSwingEntry e[4];
} BirkinG1PipeSwingTable;
typedef struct {
    u8 pad00[0x908];
    MATRIX pipe_world_mtx;
} BirkinG1PipePartBuf;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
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
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x178];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim_cmd;
    u8 pad1EC[0xA];
    s16 sub_timer;
    u8 pad1F8[0xE];
    s8 swing_mode;
    s8 swing_hit_flg;
    u8 pad208[0xC];
    u32 *anim_event_ptr;
    u8 pad218[0xC];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22C[8];
    BirkinG1PipePartBuf *parts;
    u8 pad238[0x54];
    u32 dist_to_player;
    u8 pad290[0x26];
    s8 attack_cooldown;
    u8 pad2B7[1];
    u16 ai_flags;
} BirkinG1PipeSwingActor;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } player_pos_x;
        u8 pad1AAC[4];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } player_pos_z;
        u8 pad1AB4[0x32];
        s16 player_rot_y;
        u8 pad1AE8[0x178];
        s16 player_vel_x;
        s16 player_vel_y;
        s16 player_vel_z;
        u8 pad1C66[2];
        s8 player_anim_id;
        s8 player_anim_frame;
        s8 player_anim_blend;
        u8 pad1C6B[0x39];
        s32 player_grapple_anim_a;
        s32 player_grapple_anim_b;
        u8 pad1CAC[0x24];
        BirkinG1PipeSwingActor *player_grabber_actor;
        u8 pad1CD4[0x1B];
        u8 player_invuln_flg;
    } game_block;
} BirkinG1PipeSwingGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG1JabVec3s;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx_raw[0x140];
} BirkinG1JabPart;
typedef struct BirkinG1PipeJabActor {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x1E0];
    s32 anim_cmd;
    u8 pad1EC[0x28];
    s32 *anim_event_ptr;
    u8 pad218[0xC];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22C[0x8];
    BirkinG1JabPart *parts;
    u8 pad238[0x7E];
    s8 attack_cooldown;
    u8 pad2B7[0x1];
    u16 ai_flags;
} BirkinG1PipeJabActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x1AC];
    s16 player_vel_x;
    s16 player_vel_y;
    s16 player_vel_z;
    u8 pad19C66[0x2];
    s8 player_anim_id;
    s8 player_anim_frame;
    s8 player_anim_blend;
    u8 pad19C6B[0x39];
    s32 player_grapple_anim_a;
    s32 player_grapple_anim_b;
    u8 pad19CAC[0x24];
    BirkinG1PipeJabActor *player_grabber_actor;
    u8 pad19CD4[0x8];
    u8 player_room_flags;
    u8 pad19CDD[0x12];
    u8 player_invuln_flg;
} BirkinG1PipeJabGameState;
typedef struct {
    u8 pad0[0x38];
    MATRIX mtx;
    u8 pad58[0x120];
} BirkinG1SmashPart;
typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } state;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x178];
    s16 vel_x;
    u8 pad1E2[6];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    s16 sub_timer;
    u8 pad1F8[0xF];
    s8 swing_hit_flg;
    u8 pad208[0xC];
    u32 *anim_event_ptr;
    u8 pad218[0xC];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22C[8];
    BirkinG1SmashPart *parts;
    u8 pad238[0x28];
    s16 nav_target_x;
    s16 nav_target_z;
    u8 pad264[0x28];
    u32 dist_to_player;
    u8 pad290[0x26];
    s8 attack_cooldown;
    u8 pad2B7;
    u16 ai_flags;
} BirkinG1OverheadSmashActor;
typedef struct {
    u8 pad0[0x19A3C];
    u32 difficulty_flg;
    u8 pad19A40[0x68];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x1BE];
    s16 player_hp_state;
    u8 pad19C74[0x30];
    s32 player_grapple_anim_a;
    s32 player_grapple_anim_b;
    u8 pad19CAC[8];
    BirkinG1SmashPart *player_parts;
    u8 pad19CB8[0x18];
    BirkinG1OverheadSmashActor *player_grabber_actor;
    u8 pad19CD4[0x1B];
    u8 player_invuln_flg;
} BirkinG1OverheadSmashGameState;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} BirkinG1BackstepThinkGameState;
typedef struct {
    u8 pad0[4];
    s32 state_word;
    u8 pad8[0x284];
    u32 dist_to_player;
} BirkinG1BackstepThinkActor;
typedef struct {
    u8 pad00[4];
    u32 state_word;
    u8 pad08[0x1D8];
    s16 vel_x;
    u8 pad1E2[6];
    u32 anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    u8 pad1F6[0xC2];
    u16 ai_flags;
} BirkinG1BackstepExecActor;
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_pos_x;
    s32 pad;
    s32 player_pos_z;
} BirkinG1BackstepExecGameState;
typedef struct {
    u8 pad0[4];
    s32 state_word;
    u8 pad8[0x1E0];
    s32 anim_cmd;
    u8 pad1EC[0xCA];
    s8 attack_cooldown;
    u8 pad2B7[1];
    u16 ai_flags;
} BirkinG1PipeClangActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    u8 pad19AAC[4];
    s32 player_pos_z;
    u8 pad19AB4[0x23B];
    u8 player_invuln_flg;
} BirkinG1PipeClangGameState;
typedef struct {
    s16 x;
    s16 z;
} BirkinG1Point2s;
typedef struct {
    s16 a, b, c, d;
} BirkinG1RetreatZone;
typedef struct {
    u8 pad0[0x215FA];
    s16 room_no;
} BirkinG1RetreatGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG1MutateVec3s;
typedef struct {
    u8 pad00[0xC];
    s16 weight_a;
    u8 pad0E[2];
    s16 weight_b;
} BirkinG1MutateMorphWeights;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx_raw[0x20];
    u8 pad58[0x50];
    s32 mesh_ptr_0;
    s32 mesh_ptr_1;
    s32 mesh_ptr_2;
    s32 mesh_ptr_3;
    u8 padB8[0xC];
    s16 vtx_cnt;
    s16 nrm_cnt;
    s32 prim_ptr_a;
    s32 prim_ptr_b;
    u8 padD0[0x50];
    BirkinG1MutateMorphWeights *morph;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[0x4E];
} BirkinG1MutatePart;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x142];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    s16 sub_timer;
    u8 pad1F8[0xE];
    s8 swing_mode;
    s8 swing_hit_flg;
    u8 pad208[0x2C];
    BirkinG1MutatePart *parts;
    u8 pad238[0x24];
    u8 room_flags;
    u8 pad25D[0x13];
    u16 script_flags;
    u8 pad272[8];
    s16 scale_y_base;
    u8 pad27C[0x3C];
    u16 ai_flags;
    s8 pulse_phase;
    u8 pad2BB[5];
    s8 face_anim_timer;
    s8 face_anim_idx;
    s8 face_anim_pose;
} BirkinG1MutateIntroActor;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG1ImplantVec3s;
typedef struct {
    u32 flags;
    u8 pad04[4];
    MATRIX local_mtx;
    u8 pad28[0x10];
    MATRIX world_mtx;
    BirkinG1ImplantVec3s rot;
    u8 pad60[0xB1];
    s8 organ_timer;
    u8 pad112[0xA];
    s16 organ_weight;
    u8 pad11E[2];
    BirkinG1MutateMorphWeights *morph;
    u8 pad124[4];
    s16 scale_z;
    u8 pad12A[0x4E];
} BirkinG1ImplantPart;
typedef struct {
    u8 pad00[6];
    u8 step;
    u8 pad07[1];
    u8 actor_id;
    u8 pad09[0x1D7];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_cmd;
    u8 pad1EC[8];
    s16 phase_timer;
    s16 sub_timer;
    u8 pad1F8[0xE];
    s8 swing_mode;
    s8 swing_hit_flg;
    u8 pad208[0x2C];
    BirkinG1ImplantPart *parts;
    u8 pad238[0x38];
    u16 script_flags;
    u8 pad272[0x42];
    s8 flinch_decay_timer;
    s8 flinch_accum;
    u8 pad2B6[4];
    s8 pulse_phase;
} BirkinG1ImplantSceneActor;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1D40];
        BirkinG1ImplantSceneActor *host_actor;
    } game_block;
} BirkinG1ImplantGameState;
typedef struct {
    u8 pad00[0xC];
    s16 weight_a;
    s16 pad0E;
    s16 weight_b;
} BirkinG1EmbryoMorphWeights;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx_raw[0xD9];
    s8 organ_timer;
    s8 organ_dir;
    u8 pad113[0x9];
    s16 organ_weight;
    s16 organ_fx_timer;
    BirkinG1EmbryoMorphWeights *morph;
    s16 scale_x;
} BirkinG1EmbryoPart;
typedef struct {
    u8 pad00[0x2B5];
    u8 flinch_accum;
} BirkinG1EmbryoActor;
typedef struct {
    u8 pad0[0x120];
    s16 *morph;
    u8 pad124[0x54];
} BirkinG1PulsePart;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 player_pos_x_lo;
        u8 pad1AAC[6];
        s16 player_pos_z_lo;
    } game_block;
} BirkinG1DamageGameState;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    u8 *parts;
} BirkinG1SparkFxActor;
typedef struct {
    u16 vx;
    u16 vy;
    u16 vz;
    u16 pad;
} USVECTOR;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG1DieVec3s;
typedef struct {
    u8 pad0[0x19AAA];
    s16 player_pos_x_lo;
    u8 pad19AAC[6];
    s16 player_pos_z_lo;
} BirkinG1DieGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} BirkinG1CounterVec3s;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1AA8];
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } player_pos_x;
        s32 player_pos_y;
        union {
            s32 w;
            struct { s16 hi, lo; } h;
        } player_pos_z;
        u8 pad1AB4[0x32];
        s16 player_rot_y;
        u8 pad1AE8[0x1BC];
        s32 player_grapple_anim_a;
        s32 player_grapple_anim_b;
        u8 pad1CAC[0x24];
        void *player_grabber_actor;
        u8 pad1CD4[0x1B];
        u8 player_invuln_flg;
    } game_block;
} BirkinG1CounterGameState;
typedef struct {
    u8 pad_00[0xC];
    s16 weight_a;
    u16 pad_0E;
    union {
        u16 u;
        s16 s;
    } weight_b;
} BirkinG1MorphWeights;

typedef struct {
    u8 pad_00[0x4C];
    s16 pos_x_hi;
    s16 pos_x_lo;
    union {
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_y;
    s16 pos_z_hi;
    s16 pos_z_lo;
    u8 pad_58[0xC8];
    BirkinG1MorphWeights *morph;
    u8 pad_124[0x54];
} BirkinG1BodyPart;

typedef struct {
    s32 flags;
    union {
        s32 word;
        struct {
            u16 id_pair;
            u8 step;
            u8 sub_step;
        } h;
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
            s16 hi;
            s16 lo;
        } s;
    } pos_x;
    s32 pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
    } pos_z;
    u8 pad_34[0x178];
    s32 col_flags;
    u8 pad_1B0[0x38];
    s32 anim_word;
    u8 pad_1EC[6];
    s16 hp;
    s16 pad_1F4;
    union {
        u16 u;
        s16 s;
    } target_yaw;
    u8 pad_1F8[0x3C];
    BirkinG1BodyPart *parts;
    u8 pad_238[0x28];
    s16 nav_target_x;
    s16 nav_target_z;
    u8 pad_264[0xA];
    u8 hit_zone;
    u8 pad_26F[0x29];
    s32 saved_state_word;
    u8 pad_29C[0x18];
    s8 flinch_decay_timer;
    u8 flinch_accum;
    u8 pad_2B6;
    s8 retreat_pt_idx;
    u16 ai_flags;
    u8 pad_2BA[2];
    s8 hit_reaction_flag;
    s8 hit_reaction_timer;
    u8 pad_2BE[5];
    union {
        u8 u;
        s8 s;
    } spray_state;
    s8 spray_step;
    u8 pad_2C5;
    u16 spray_angle;
    u8 fire_fx_cooldown;
} BirkinG1Actor;

typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_routine;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    u8 pad08[0x22];
    s16 pos_x_lo;
    s32 pos_y;
    u8 pad30[2];
    s16 pos_z_lo;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x13];
    s8 swing_hit_flg;
    u8 pad208[0xC];
    u32 *anim_event_ptr;
    u8 pad218[0xC];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22C[0x42];
    u8 hit_zone;
    u8 invuln_timer;
    u8 pad270[0x48];
    u16 ai_flags;
    u8 pad2BA[2];
    s8 eyelid_state;
    s8 eyelid_step;
    u8 pad2BE[5];
    s8 spray_state;
} BirkinG1CounterRetreatActor;
typedef struct { u8 pad[0x19A5C]; s32 event_flags; } BirkinG1PlayerHitGameState;
typedef struct {
    u8 pad0[0x19A5C];
    s32 event_flags;
} BirkinG1PlayerSlideGameState;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx_raw[0xF8];
    s32 blood_delay;
    s32 blood_color;
    u8 pad138[0x40];
} BirkinG1DeathBloodPart;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 step;
    u8 pad07[0x21];
    s32 pos[3];
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x180];
    union {
        u32 word;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } bytes;
    } anim_cmd;
    u8 pad1EC[0x48];
    BirkinG1DeathBloodPart *parts;
    u8 pad238[0x24];
    s8 room_flags;
    u8 pad25D[0x12];
    u8 invuln_timer;
} BirkinG1PlayerDeathActor;
typedef struct {
    u8 pad0[0x19A5C];
    u32 event_flags;
    u8 pad19A60[0x212];
    s16 player_hp_state;
} BirkinG1PlayerDeathGameState;
typedef struct {
    u8 raw[7];
} BirkinG1EyeUvPolyIds;
typedef struct {
    u8 raw[15];
} BirkinG1EyeAllPolyIds;
typedef union {
    s16 s;
    struct {
        s8 hi;
        s8 lo;
    } b;
} BirkinG1S16Split;
typedef struct { u8 b[5]; } BirkinG1FacePolyGrpA;
typedef struct { u8 b[3]; } BirkinG1FacePolyGrpB;
typedef struct { u8 b[6]; } BirkinG1FacePolyGrpC;

extern s32 g_player_actor;
extern void (*k_birkin_g1_main_state_tbl[])(BirkinG1UpdateActor *, s32, s32);
extern s8 g_birkin_g1_eye_uv_x;
extern s8 g_birkin_g1_eye_uv_y;
extern s8 g_birkin_g1_eye_uv_target_x;
extern s8 g_birkin_g1_eye_uv_target_y;
extern s32 k_birkin_g1_move_mode_tbl;
extern s32 k_birkin_g1_move_think_tbl;
extern s32 k_birkin_g1_move_exec_tbl;
extern s32 g_sca_query_hit_flags;
extern BirkinG1PipeSwingTable k_birkin_g1_pipe_swing_tbl;
extern BirkinG1RetreatZone k_birkin_g1_retreat_zones_room_a[];
extern BirkinG1RetreatZone k_birkin_g1_retreat_zones_room_b[];
extern u16 k_birkin_g1_retreat_yaw_room_b[];
extern s8 k_birkin_g1_body_pulse_curve[];
extern s32 k_birkin_g1_face_anim_roar;
extern s32 k_birkin_g1_face_anim_mutate;
extern void (*k_birkin_g1_embryo_organ_tbl[])(void *);
extern s32 k_gte_identity_mtx;
extern u8 k_birkin_g1_flinch_weight_tbl[];
extern s32 k_birkin_g1_event_grab_tbl;
extern s32 k_birkin_g1_pl_death_tbl;
extern s32 g_em_eyeball_tex_slot;
extern BirkinG1EyeUvPolyIds k_birkin_g1_eye_uv_poly_ids;
extern BirkinG1FacePolyGrpA k_birkin_g1_face_poly_grp_a;
extern BirkinG1FacePolyGrpB k_birkin_g1_face_poly_grp_b;
extern BirkinG1FacePolyGrpC k_birkin_g1_face_poly_grp_c;
extern void (*k_birkin_g1_eyelid_morph_tbl[])(void *);

extern void actor_trigger_anim_sfx(BirkinG1UpdateActor *);
extern void ik_calc_head_yaw_offset(BirkinG1UpdateActor *, s32, s16 *);
extern void col_resolve_actor_all(BirkinG1UpdateActor *);
extern void col_check_actor_bg(BirkinG1UpdateActor *, s32);
extern void blk_path_update_enemy_route(BirkinG1UpdateActor *, VECTOR *, s32, s32);
extern void shadow_alloc_slot(BirkinG1ShadowSlot **, s32, s32, s32, void *);
extern s32 geom2d_point_in_quad();
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pl_apply_damage(s32, s32);
extern void sca_query_floor_ceil_y(s32 *, s32, s32, s32);
extern s32 actor_point_in_xz_rect();
extern void actor_turn_toward_yaw();
extern s32 actor_calc_turn_step_yaw();
extern u32 gte_sqrt_u32();
extern void gte_mtx_mul_inplace(MATRIX *, MATRIX *);
extern void gte_mul_matrix_asm(MATRIX *, MATRIX *);
extern void actor_set_defeated_flag(BirkinG1CounterRetreatActor *);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void actor_scroll_part_tex_uv(s32, s16, s16, s32);
extern s32 gte_comp_matrix_asm();
void birkin_g1_update_embryo_organ(void *arg0, void *arg1);
void birkin_g1_damage_flinch(void *arg0, s32 arg1, s32 arg2);
void birkin_g1_spawn_fire_fx(void *arg0);
void birkin_g1_spawn_acid_fx(void *arg0);
void birkin_g1_spawn_grenade_fx(void *arg0);
void birkin_g1_spawn_rocket_fx(void *arg0);
void birkin_g1_spawn_spark_fx(BirkinG1SparkFxActor *arg0);
void birkin_g1_update_blood_spray(BirkinG1Actor *arg0);
void birkin_g1_die_counter_retreat(BirkinG1CounterRetreatActor *arg0, s32 arg1, s32 arg2);
void birkin_g1_player_grab_update(void *arg0);
void birkin_g1_player_death_update(void *arg0);
void birkin_g1_update_eyeball_uv(s32 arg0, s32 arg1);
void birkin_g1_step_face_anim(void *arg0, s32 arg1, s32 arg2);
void birkin_g1_update_eyelid_morph(void *arg0, void *arg1);
s32 birkin_g1_pulse_organ_morph(void *arg0, void *arg1);
void birkin_g1_get_pipe_matrix(void *arg0, s32 arg1);

void birkin_g1_update(BirkinG1UpdateActor *arg0) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern BirkinG1UpdateGameState g_game_state;
    extern VECTOR g_player_pos;
    extern BirkinG1Pos2s k_birkin_g1_retreat_pts_room_a[];
    extern BirkinG1Pos2s k_birkin_g1_retreat_pts_room_b[];

    s32 pad[2];
    VECTOR sp18;
    s16 sp28;
    BirkinG1HeadPart *p;

    sp18 = g_player_pos;
    if (arg0->ai_flags & 8) {
        if (g_game_state.room_no != 3) {
            sp18.vx = k_birkin_g1_retreat_pts_room_a[arg0->retreat_pt_idx & 0xF].x;
            sp18.vz = k_birkin_g1_retreat_pts_room_a[arg0->retreat_pt_idx & 0xF].z;
        } else {
            sp18.vx = k_birkin_g1_retreat_pts_room_b[arg0->retreat_pt_idx & 0xF].x;
            sp18.vz = k_birkin_g1_retreat_pts_room_b[arg0->retreat_pt_idx & 0xF].z;
        }
    }
    blk_path_update_enemy_route(arg0, &sp18, 0, 0);
    if (!(g_game_state.game_status_flg & 0x20000000)) {
        if (arg0->invuln_timer & 0x7F) {
            arg0->invuln_timer--;
        }
        if (arg0->ai_flags & 2) {
            arg0->flinch_decay_timer--;
            if (arg0->flinch_decay_timer == 0xFF) {
                if (arg0->flinch_accum != 0) {
                    arg0->flinch_accum--;
                }
                arg0->flinch_decay_timer = 15;
                if (arg0->flinch_accum == 0) {
                    arg0->ai_flags &= ~2;
                }
            }
        }
        if (arg0->ai_flags & 4) {
            arg0->ai_flags |= 1;
        }
        if (arg0->attack_cooldown != 0) {
            arg0->attack_cooldown--;
        }
        if (arg0->fire_fx_cooldown != 0) {
            arg0->fire_fx_cooldown--;
        }
        arg0->pulse_phase = (arg0->pulse_phase + 1) & 0x3F;
        k_birkin_g1_main_state_tbl[arg0->state_word](arg0, arg0->anim_ptr_a, arg0->anim_ptr_b);
        birkin_g1_update_blood_spray((BirkinG1Actor *)arg0);
        arg0->target_actor = &g_player_actor;
        ik_calc_head_yaw_offset(arg0, arg0->rot_y, &sp28);
        sp28 &= 0xFFF;
        if (sp28 > 0x800) {
            sp28 -= 0xFFF;
        }
        p = &arg0->parts[3];
        p->rot_y += sp28;
        gte_rot_matrix_yxz(p->rot_raw, p->local_mtx_raw);
        p->rot_y -= sp28;
        birkin_g1_update_eyeball_uv(arg0, &arg0->parts[4]);
        birkin_g1_update_eyelid_morph(arg0, &arg0->parts[4]);
        if (!(arg0->ai_flags & 0x40)) {
            actor_trigger_anim_sfx(arg0);
        }
        col_resolve_actor_all(arg0);
        col_check_actor_bg(arg0, 0x400);
    }
}

void birkin_g1_unused_stub(void) {

}

void birkin_g1_init(BirkinG1InitActor *arg0, s32 arg1, s32 arg2) {
    extern BirkinG1EyePolyIds k_birkin_g1_eye_poly_ids;
    extern s16 g_birkin_g1_eye_uv_vel_x;
    extern s16 g_birkin_g1_eye_uv_vel_y;
    extern u16 g_birkin_g1_eye_uv_acc_x;
    extern u16 g_birkin_g1_eye_uv_acc_y;

    extern void gte_rot_matrix_yxz(SVECTOR *, void *);
    extern void morph_anim_eval_part_and_bones(BirkinG1InitActor *, BirkinG1InitPart *);
    extern void morph_anim_eval_bones_only(BirkinG1InitActor *, BirkinG1InitPart *);
    extern void skelanim_step_euler_keyframe(BirkinG1InitActor *, s32, s32, s32);
    extern BirkinG1InitGameState g_game_state;

    s32 pad_sp[2];
    BirkinG1EyePolyIds arr = k_birkin_g1_eye_poly_ids;
    BirkinG1InitPart *p;
    BirkinG1InitPart *p2;
    s32 i;
    s32 tmp32;

    arg0->state.w = 0x01000000;
    arg0->ofs_z = 0;
    arg0->ofs_y = 0;
    arg0->ofs_x = 0;
    arg0->invuln_timer = 0;
    arg0->hp = 500;
    if (g_game_state.difficulty_flg & 0x20) {
        arg0->hp = 400;
    }
    arg0->neck_bone_a = -0x7E;
    arg0->neck_bone_b = -0x7E;
    arg0->neck_bone_c = -0x7E;
    arg0->head_part_idx = 3;
    arg0->room_flags = 0;

    p = &arg0->parts[3];
    p->col_ofs_y = 0x20;
    p->col_w = 0x20;
    p->col_d = 0x264;
    p->col_h = 0x138;
    p->col_ofs_x = 0;
    p->col_ofs_z = 0;

    arg0->flinch_decay_timer = 0;
    arg0->flinch_accum = 0;
    arg0->attack_cooldown = 0;
    arg0->pulse_phase = 0;
    arg0->eyelid_state = 0;
    arg0->eyelid_step = 0;
    arg0->spray_state = 0;
    arg0->fire_fx_cooldown = 0;

    g_birkin_g1_eye_uv_x = 0;
    g_birkin_g1_eye_uv_y = 0;
    g_birkin_g1_eye_uv_vel_x = 0;
    g_birkin_g1_eye_uv_vel_y = 0;
    g_birkin_g1_eye_uv_acc_x = 0;
    g_birkin_g1_eye_uv_acc_y = 0;
    g_birkin_g1_eye_uv_target_x = 0;
    g_birkin_g1_eye_uv_target_y = 0;

    arg0->col_ofs_y = -1500;
    arg0->ai_flags = 0;
    arg0->active_flg = 1;
    arg0->col_ofs_x = 0;
    arg0->col_ofs_z = 0;
    arg0->col_w = 800;
    arg0->col_h = 1500;
    arg0->col_d = 800;
    arg0->col_rad_x = 800;
    arg0->col_rad_z = 800;
    arg0->attack_power = 500;
    arg0->anim_cmd = 0;
    arg0->flags |= 0x0C000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    shadow_alloc_slot(&arg0->shadow_slot, 0, 0x02BC0320, 0, &arg0->parts[0].world_x);
    g_game_state.em_pl_grab_tbl[arg0->actor_id - 0x10] = (void *)birkin_g1_player_grab_update;
    g_game_state.em_pl_death_tbl[arg0->actor_id - 0x10] = (void *)birkin_g1_player_death_update;

    arg0->flags |= 4;
    arg0->parts[16].flags |= 0x4000;

    {
        BirkinG1InitPart *base = arg0->parts;
        p = &base[17];
        p2 = &base[6];
        p->flags = 0;
        p->parent_mtx_ptr = base[6].world_mtx_raw;
        p->local_ty = 0x86;
        p->local_tz = 0x1E;
        p->parent_part = p2;
        p->local_tx = 0xC;
        p->rot.vx = -200;
        p->rot.vy = 0;
        p->rot.vz = 0;
        gte_rot_matrix_yxz(&p->rot, p->local_mtx_raw);
    }
    arg0->parts[18].flags = 0;

    if ((arg0->attr_flags & 0xFFF) == 1) {
        arg0->state.b.b1 = 1;
        return;
    }
    if ((arg0->attr_flags & 0xFFF) == 3) {
        arg0->state.b.b1 = 0xC;
        arg0->attr_flags &= 0xF000;
        return;
    }

    arg0->state.b.b1 = 0xA;
    arg0->scale_y_base = 0xEB8;
    arg0->attr_flags |= 0x4000;

    p = &arg0->parts[1];
    p->morph->weight_a = 0x1000;
    morph_anim_eval_part_and_bones(arg0, p);

    p = &arg0->parts[2];
    p->morph->weight_a = 0x1000;
    morph_anim_eval_part_and_bones(arg0, p);

    p = &arg0->parts[4];
    p->morph->weight_a = 0x1000;
    p->morph->weight_b = 0;
    morph_anim_eval_part_and_bones(arg0, p);
    morph_anim_eval_bones_only(arg0, p);

    p = &arg0->parts[5];
    p->morph->weight_a = 0x1000;
    morph_anim_eval_part_and_bones(arg0, p);

    p = arg0->parts;
    i = 16;
    do {
        p->flags |= 0x400;
        p->scale_x = 0xC28;
        p->scale_y = 0xEB8;
        p->scale_z = 0xC28;
        p++;
    } while (--i);

    arg0->parts[1].flags &= ~0x400;
    arg0->parts[2].flags &= ~0x400;
    arg0->parts[4].flags &= ~0x400;
    arg0->parts[5].flags &= ~0x400;
    arg0->parts[6].flags &= ~0x400;

    p = &arg0->parts[16];
    p->flags |= 0x4000;
    p2 = &arg0->parts[6];

    tmp32 = p->mesh_ptr_0; p->mesh_ptr_0 = p2->mesh_ptr_0; p2->mesh_ptr_0 = tmp32;
    tmp32 = p->mesh_ptr_1; p->mesh_ptr_1 = p2->mesh_ptr_1; p2->mesh_ptr_1 = tmp32;
    tmp32 = p->mesh_ptr_2; p->mesh_ptr_2 = p2->mesh_ptr_2; p2->mesh_ptr_2 = tmp32;
    tmp32 = p->mesh_ptr_3; p->mesh_ptr_3 = p2->mesh_ptr_3; p2->mesh_ptr_3 = tmp32;
    tmp32 = p->vtx_cnt; p->vtx_cnt = p2->vtx_cnt; p2->vtx_cnt = tmp32;
    tmp32 = p->nrm_cnt; p->nrm_cnt = p2->nrm_cnt; p2->nrm_cnt = tmp32;
    tmp32 = p->prim_ptr_b; p->prim_ptr_b = p2->prim_ptr_b; p2->prim_ptr_b = tmp32;
    tmp32 = p->prim_ptr_a; p->prim_ptr_a = p2->prim_ptr_a; p2->prim_ptr_a = tmp32;

    if (g_game_state.host_actor->flags != 0) {
        BirkinG1InitPart *base = g_game_state.host_actor->parts;
        p = &arg0->parts[18];
        p2 = &base[8];
        p->parent_mtx_ptr = base[8].world_mtx_raw;
        p->local_tx = 0xEB;
        p->parent_part = p2;
        p->local_ty = -0xB7;
        p->local_tz = 0;
        if (g_game_state.host_actor->actor_id == 0x44) {
            p->local_tx = 0xF6;
            p->local_ty = -0xFB;
            p->local_tz = 0;
        }
    }

    if ((arg0->attr_flags & 0xFFF) == 2) {
        p = &arg0->parts[17];
        p->flags = 1;
        arg0->state.b.b1 = 0xB;
        p->flags |= 0x400;
        p->scale_x = 0x1000;
        p->scale_y = 0x1000;
        p->scale_z = 0;

        p = &arg0->parts[18];
        p->flags = 0x4401;
        p->scale_x = 0x1000;
        p->scale_y = 0x1000;
        p->scale_z = 0x1000;
        arg0->swing_hit_flg = 0;
        p->morph->weight_a = 0;
        p->morph->weight_b = 0x1000;
        arg0->anim_cmd = 0x14000000;
        arg0->attr_flags |= 0x4000;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }

    if ((arg0->attr_flags & 0xFFF) == 5) {
        p = &arg0->parts[18];
        p->parent_mtx_ptr = arg0->parts[0].world_mtx_raw;
        p->parent_part = arg0->parts;
        p->flags = 1;
        p->morph->weight_a = 0x1000;
        p->morph->weight_b = 0;
        morph_anim_eval_part_and_bones(arg0, p);
        p->local_tx = 0;
        p->local_ty = 0;
        p->local_tz = 0;
        arg0->state.b.b1 = 0;
        arg0->flags |= 0xA;
        arg0->shadow_slot->flags = 0;
        p = arg0->parts;
        i = 16;
        do {
            p->flags |= 0x4000;
            p++;
        } while (--i);
    }

    if ((arg0->attr_flags & 0xFFF) == 4) {
        arg0->state.b.b1 = 0xD;
        arg0->attr_flags &= 0xF000;
    }
}

void birkin_g1_move(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)()) (&k_birkin_g1_move_mode_tbl)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}

void birkin_g1_move_normal(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *)) (&k_birkin_g1_move_think_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
    ((s32 (*)(void *, s32, s32)) (&k_birkin_g1_move_exec_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

static __inline__ void barrier_cse(BirkinG1AltMoveActor *arg0, s32 cond, s32 live) {
    s32 a = 0;
    s32 b = 0;
    if (cond != 0 && live != 0) a = 1;
    if (a != 0 && live != 0) b = 1;
    if (b != 0 && live != 0) arg0->sub_routine = 1;
}

void birkin_g1_move_alt(BirkinG1AltMoveActor *arg0, s32 arg1, s32 arg2) {
    extern void (*k_birkin_g1_retreat_yaw_room_a[])(BirkinG1AltMoveActor *, s32, s32);

    ((void (*)(BirkinG1AltMoveActor *))k_birkin_g1_retreat_yaw_room_a[arg0->sub_routine])(arg0);
    barrier_cse(arg0, 0, (s32)arg0);
    k_birkin_g1_retreat_yaw_room_a[arg0->sub_routine](arg0, arg1, arg2);
}

void birkin_g1_move_heart_pulse(s32 arg0) {
    birkin_g1_pulse_organ_morph(arg0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1A70);
}

void birkin_g1_idle_think(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern BirkinG1IdleGameState g_game_state;

    actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x400);
    actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x320);
}

void birkin_g1_idle_exec(BirkinG1IdleActor *arg0, s32 arg1, s32 arg2) {
    extern void morph_anim_eval_part_and_bones(BirkinG1IdleActor *, BirkinG1IdlePart *);
    extern void morph_anim_eval_bones_only(BirkinG1IdleActor *, BirkinG1IdlePart *);
    extern void skelanim_step_euler_keyframe(BirkinG1IdleActor *, s32, s32, s32);

    BirkinG1IdlePart *p;
    s32 i;

    switch (arg0->step) {
        case G1_IDLE_INIT:
            arg0->anim_cmd = 0x1F00;
            arg0->step = 1;
            arg0->swing_hit_flg = 1;
            arg0->swing_mode = 1;
            arg0->room_flags &= 0xFD;
        case G1_IDLE_PULSE:
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
            p = arg0->parts;
            i = 16;
            do {
                i--;
                p->scale_x += arg0->swing_hit_flg * 35;
                p->scale_y += arg0->swing_hit_flg * 35;
                p->scale_z += arg0->swing_hit_flg * 35;
                p++;
            } while (i != 0);
            arg0->scale_y_base += arg0->swing_hit_flg * 16;

            p = &arg0->parts[1];
            p->morph->weight_a -= arg0->swing_hit_flg * 200;
            morph_anim_eval_part_and_bones(arg0, p);

            p = &arg0->parts[2];
            p->morph->weight_a -= arg0->swing_hit_flg * 200;
            morph_anim_eval_part_and_bones(arg0, p);

            p = &arg0->parts[5];
            p->morph->weight_a -= arg0->swing_hit_flg * 200;
            morph_anim_eval_part_and_bones(arg0, p);

            p = &arg0->parts[4];
            p->morph->weight_a -= arg0->swing_hit_flg * 200;
            p->morph->weight_b += arg0->swing_hit_flg * 200;
            if (p->morph->weight_a < 0) {
                arg0->swing_hit_flg *= -1;
            }
            if (p->morph->weight_a > 0x1000) {
                arg0->swing_hit_flg *= -1;
            }
            morph_anim_eval_part_and_bones(arg0, p);
            morph_anim_eval_bones_only(arg0, p);

            p = &arg0->parts[1];
            p->morph->weight_a -= arg0->swing_hit_flg * 200;
            morph_anim_eval_part_and_bones(arg0, p);
            break;
    }
}

void birkin_g1_walk_think(BirkinG1WalkThinkActor *arg0) {
    extern s32 actor_calc_turn_step_xz(BirkinG1WalkThinkActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern BirkinG1WalkThinkGameState g_game_state;

    s32 pad[14];
    u32 dist;
    s16 r1, r2;

    dist = arg0->dist_to_player;
    actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x5F4);
    r1 = actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x270);
    r2 = actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x338);

    if (r2 == 0 && dist < 0x5DCU) {
        arg0->state_word = 0x01050000;
        if (arg0->attack_cooldown < 10 && (actor_rand_u8() & 1)) {
            arg0->state_word = 0x01030000;
        }
    }

    if (arg0->attack_cooldown == 0 && g_game_state.player_invuln_flg == 0) {
        if (r2 == 0 && dist < 0xBB8U && dist > 0x708U) {
            arg0->state_word = 0x01020000;
            if ((arg0->ai_flags & 1) && (actor_rand_u8() & 3)) {
                arg0->state_word = 0x01070000;
            }
            if (arg0->ai_flags & 0x20) {
                arg0->state_word = 0x01070000;
            }
        }
        if (r1 == 0 && dist < 0x9C4U && dist > 0x708U && !(actor_rand_u8() & 3)) {
            arg0->state_word = 0x01070000;
        }
        if (r2 == 0 && dist < 0x708U) {
            arg0->state_word = 0x01030000;
        }
    }

    if (g_game_state.player_invuln_flg != 0 && dist < 0xBB8U) {
        arg0->state_word = 0x01040000;
    }
}

void birkin_g1_walk_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_rand_u8(void);
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern BirkinG1WalkExecGameState g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case G1_WALK_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        if ((*(u16 *)((s8 *)(arg0) + (0x2B8))) & 1) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0C001F00;
        }
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case G1_WALK_LOOP:
        actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x10);
        if (actor_calc_turn_step_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x338) != 0) {
            actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x20);
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1EA))) >= 0x10U) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) >>= 1;
        }
        if (geom2d_point_in_quad((unsigned char *)(arg0) + 0x28, g_game_state.walk_quad_ptr) == 0) {
            (*(u16 *)((s8 *)(arg0) + (0x1E0))) += 0x28;
        }
        if ((skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) && !(actor_rand_u8() & 3)) {
            sndmgr_queue_actor_sfx(7, arg0);
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void birkin_g1_pipe_swing_think(void) {

}

void birkin_g1_pipe_swing_exec(BirkinG1PipeSwingActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern void gte_apply_matrix_sv_asm(MATRIX *, BirkinG1SwingVec3s *, BirkinG1SwingVec3s *);

    extern void actor_apply_local_vel_xz(BirkinG1PipeSwingActor *, s32);
    extern void actor_turn_toward_xz(BirkinG1PipeSwingActor *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(BirkinG1PipeSwingActor *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(MATRIX *, void *, s32, BirkinG1SwingVec3s *);
    extern void actor_extract_anim_root_delta(BirkinG1PipeSwingActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, MATRIX *, BirkinG1SwingVec3s *);
    extern void sndmgr_queue_actor_sfx(s32, BirkinG1PipeSwingActor *);
    extern s32 skelanim_step_euler_keyframe(BirkinG1PipeSwingActor *, s32, s32, s32);
    extern BirkinG1PipeSwingGameState g_game_state;
    extern s32 g_player_state_word;
    extern s32 g_player_pos;

    BirkinG1SwingVec3s sv0;
    BirkinG1SwingVec3s sv1;
    MATRIX mat;
    u8 lim[2] = { 0x1E, 0x14 };
    BirkinG1PipeSwingTable tbl;

    tbl = k_birkin_g1_pipe_swing_tbl;
    switch (arg0->state.b.b2) {
    case G1_SWING_INIT:
        {
            BirkinG1PipeSwingEntry *e = &tbl.e[arg0->ai_flags & 1];
            s32 hi = e->start_frame << 16;
            s32 lo = (e->anim_blend << 8) + 0x04000000;
            arg0->anim_cmd.w = hi + lo;
        }
        if (arg0->ai_flags & 1) {
            sndmgr_queue_actor_sfx(3, arg0);
        }
        arg0->state.b.b2 = 1;
        arg0->swing_mode = 0;
        if (arg0->state.b.b1 == 7) {
            s32 idx = (arg0->ai_flags & 1) + 2;
            s32 hi = tbl.e[idx].start_frame << 16;
            s32 lo = (tbl.e[idx].anim_blend << 8) + 0x0B000000;
            arg0->swing_mode = 1;
            arg0->ai_flags &= 0xFFDF;
            arg0->anim_cmd.w = hi + lo;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->swing_hit_flg = 0;
        arg0->sub_timer = 0;
    case G1_SWING_EXEC:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (arg0->anim_cmd.b.b2 != 0) {
            arg0->vel_x >>= 1;
            arg0->vel_z >>= 1;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, tbl.e[arg0->ai_flags & 1].anim_speed) != 0) {
            arg0->state.w = 0x01010000;
            arg0->attack_cooldown = (arg0->sub_timer & 0xFF) + 0x1E;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (arg0->anim_cmd.b.b1 >= 6 && arg0->anim_cmd.b.b1 < lim[arg0->swing_mode] && arg0->swing_hit_flg == 0) {
            actor_turn_toward_xz(arg0, g_game_state.game_block.player_pos_x.w, g_game_state.game_block.player_pos_z.w, 0x20);
            if (arg0->dist_to_player >= 0xED9U || actor_calc_turn_step_xz(arg0, g_game_state.game_block.player_pos_x.w, g_game_state.game_block.player_pos_z.w, 0x52C) != 0) {
                arg0->state.w = 0x01010000;
                arg0->attack_cooldown = 0xA;
                if (!(actor_rand_u8() & 3)) {
                    arg0->state.w = 0x01080000;
                }
            }
        }
        if (arg0->swing_mode == 0) {
            if (arg0->anim_cmd.b.b1 == 0x2E) {
                if (arg0->swing_hit_flg == 0 || !(actor_rand_u8() & 3)) {
                    arg0->anim_cmd.w = (tbl.e[arg0->ai_flags & 1].anim_blend << 8) + 0x08000000;
                    arg0->swing_hit_flg = 1;
                }
            }
        } else {
            if (arg0->anim_cmd.b.b1 == 0x1E && arg0->swing_hit_flg == 0) {
                arg0->anim_cmd.w = (tbl.e[arg0->ai_flags & 1].anim_blend << 8) + 0x08000000;
                arg0->swing_hit_flg = 1;
            }
        }
        if (*arg0->anim_event_ptr & 0x30000) {
            s32 hit;
            actor_turn_toward_xz(arg0, g_game_state.game_block.player_pos_x.w, g_game_state.game_block.player_pos_z.w, 0x20);
            if (arg0->swing_hit_flg != 0) {
                if (actor_calc_turn_step_xz(arg0, g_game_state.game_block.player_pos_x.w, g_game_state.game_block.player_pos_z.w, 0x400) != 0) {
                    arg0->rot_y += 0x80;
                }
            }
            sv0.vx = 0x1F4;
            sv0.vy = 0x183;
            sv0.vz = 0;
            sv1.vx = 0x44C;
            sv1.vy = 0x183;
            sv1.vz = 0;
            birkin_g1_get_pipe_matrix(arg0, &mat);
            hit = 0;
            if (actor_offset_within_xz_dist(&mat, &g_player_pos, 0x384, &sv0) != 0 || actor_offset_within_xz_dist(&mat, &g_player_pos, 0x384, &sv1) != 0) {
                hit = 1;
            }
            if (hit != 0) {
                if (g_game_state.game_block.player_invuln_flg == 0) {
                    s32 ang = actor_atan2_xz(arg0->pos_x.h.lo, arg0->pos_z.h.lo, g_game_state.game_block.player_pos_x.h.lo, g_game_state.game_block.player_pos_z.h.lo);
                    s16 dir = ang - 0x400;
                    s32 diff = ((g_game_state.game_block.player_rot_y - dir) + 0x400) & 0xFFF;
                    u8 back = (diff < 0x800);
                    if (arg0->swing_hit_flg != 0) {
                        back = (diff >= 0x800);
                        dir = ang - 0xC00;
                    }
                    pl_apply_damage(0x1E, 1);
                    if (arg0->swing_mode == 0) {
                        g_player_state_word = ((back + 4) << 16) + 0x02000000;
                        if (back == 0) {
                            g_game_state.game_block.player_rot_y = dir + 0x800;
                        }
                    } else {
                        g_player_state_word = ((back + 4) << 16) + 0x02000000;
                        if (back == 0 && arg0->swing_hit_flg == 0) {
                            g_player_state_word = 0x02050100;
                            g_game_state.game_block.player_anim_id = 5;
                            g_game_state.game_block.player_anim_frame = 5;
                            g_game_state.game_block.player_anim_blend = 3;
                            g_game_state.game_block.player_vel_x = 0x96;
                            g_game_state.game_block.player_vel_y = 0;
                            g_game_state.game_block.player_vel_z = 0;
                        } else if (arg0->swing_hit_flg != 0) {
                            if (back == 0) {
                                g_game_state.game_block.player_rot_y = dir + 0x800;
                            }
                        }
                    }
                    g_game_state.game_block.player_grabber_actor = arg0;
                    g_game_state.game_block.player_invuln_flg |= 0x80;
                    g_game_state.game_block.player_grapple_anim_a = arg0->grapple_anim_a;
                    g_game_state.game_block.player_grapple_anim_b = arg0->grapple_anim_b;
                    arg0->swing_hit_flg = 1;
                    arg0->ai_flags &= 0xFFFE;
                    sndmgr_queue_actor_sfx(6, arg0);
                    arg0->sub_timer = 0xF;
                    pad_rumble_add_small(2, 0);
                    pad_rumble_add_large(6, 0xFA, 0);
                }
            }
            sv0.vx = 0x320;
            sv0.vy = 0x183;
            sv0.vz = 0;
            gte_apply_matrix_sv_asm(&mat, &sv0, &sv0);
            mat.t[0] += sv0.vx;
            mat.t[1] += 0x96 + sv0.vy;
            mat.t[2] += sv0.vz;
            sca_query_floor_ceil_y(mat.t, 0x190, 0x8000, 1);
            if (g_sca_query_hit_flags != 0) {
                MATRIX *pm = &arg0->parts->pipe_world_mtx;
                arg0->state.w = 0x01060000;
                arg0->attack_cooldown = 0x1E;
                sv0.vx = 0x320;
                sv0.vy = 0x183;
                sv0.vz = 0;
                *pm = mat;
                esp_spawn_basic(0x01061FA0, arg0->rot_y, pm, &sv0);
                sv0.vx -= (actor_rand_u8() & 0x7F) - 0x40;
                esp_spawn_basic(0x01061FA0, arg0->rot_y, pm, &sv0);
                sv0.vy -= (actor_rand_u8() & 0xFF) - 0x80;
                esp_spawn_basic(0x01061FA0, arg0->rot_y, pm, &sv0);
                sv0.vz -= (actor_rand_u8() & 0x7F) - 0x40;
                esp_spawn_basic(0x01061FA0, arg0->rot_y, pm, &sv0);
            }
        }
        break;
    }
}

void birkin_g1_pipe_jab_think(void) {

}

void birkin_g1_pipe_jab_exec(BirkinG1PipeJabActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(BirkinG1PipeJabActor *, s32);
    extern void actor_turn_toward_xz(BirkinG1PipeJabActor *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(void *, void *, s32, BirkinG1JabVec3s *);
    extern void actor_extract_anim_root_delta(BirkinG1PipeJabActor *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, BirkinG1PipeJabActor *);
    extern s32 skelanim_step_euler_keyframe(BirkinG1PipeJabActor *, s32, s32, s32);
    extern BirkinG1PipeJabGameState g_game_state;
    extern s32 g_player_state_word;
    extern s32 g_player_pos;

    BirkinG1JabVec3s sp10;
    BirkinG1JabVec3s sp18;

    switch (arg0->state.b.b2) {
    case G1_JAB_INIT:
        arg0->anim_cmd = 0x02000F00;
        if (arg0->ai_flags & 1) {
            arg0->anim_cmd = 0x020A0F00;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->state.b.b2 = 1;
    case G1_JAB_EXEC:
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 8);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.w = 0x01010000;
            arg0->attack_cooldown = 0xF;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (*arg0->anim_event_ptr & 0x30000) {
            s32 hit;
            void *m;
            actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x10);
            hit = 0;
            sp10.vx = 0x1F4;
            sp10.vy = 0x183;
            sp10.vz = 0;
            sp18.vx = 0x3E8;
            sp18.vy = 0x183;
            sp18.vz = 0;
            m = &arg0->parts[6].world_mtx_raw;
            if (actor_offset_within_xz_dist(m, &g_player_pos, 0x320, &sp10) != 0 ||
                actor_offset_within_xz_dist(m, &g_player_pos, 0x320, &sp18) != 0) {
                hit = 1;
            }
            if (hit != 0 && g_game_state.player_invuln_flg == 0) {
                pl_apply_damage(0x14, 1);
                g_game_state.player_anim_id = 5;
                g_game_state.player_anim_frame = 5;
                g_game_state.player_anim_blend = 3;
                g_game_state.player_vel_x = 0x96;
                g_game_state.player_vel_y = 0;
                g_game_state.player_vel_z = 0;
                g_game_state.player_grabber_actor = arg0;
                g_game_state.player_room_flags |= 0x12;
                g_game_state.player_invuln_flg |= 0x80;
                g_game_state.player_grapple_anim_a = arg0->grapple_anim_a;
                g_game_state.player_grapple_anim_b = arg0->grapple_anim_b;
                g_player_state_word = 0x02050100;
                arg0->ai_flags &= ~1;
                sndmgr_queue_actor_sfx(6, arg0);
                pad_rumble_add_small(2, 0);
                pad_rumble_add_large(6, 0xFA, 0);
            }
        }
        break;
    }
}

void birkin_g1_overhead_smash_think(void) {

}

void birkin_g1_overhead_smash_exec(BirkinG1OverheadSmashActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(BirkinG1OverheadSmashActor *, s32);
    extern void actor_turn_toward_xz(BirkinG1OverheadSmashActor *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(BirkinG1OverheadSmashActor *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(MATRIX *, void *, s32, SVECTOR *);
    extern void actor_extract_anim_root_delta(BirkinG1OverheadSmashActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, MATRIX *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, BirkinG1OverheadSmashActor *);
    extern s32 skelanim_step_euler_keyframe(BirkinG1OverheadSmashActor *, s32, s32, s32);
    extern BirkinG1OverheadSmashGameState g_game_state;
    extern u32 g_player_state_word;
    extern s32 g_player_pos;

    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;

    switch (arg0->state.b.b2) {
    case G1_SMASH_APPROACH_INIT:
        arg0->anim_cmd.w = 0x01001F00;
        if (arg0->ai_flags & 1) {
            arg0->anim_cmd.w = 0x0C001F00;
        }
        arg0->state.b.b2 = 1;
        arg0->phase_timer = 60;
        arg0->sub_timer = 90;
        arg0->swing_hit_flg = 0;
    case G1_SMASH_APPROACH:
        {
            u32 dist;
            actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x20);
            actor_extract_anim_root_delta(arg0, arg1, arg2, 1);
            if (arg0->anim_cmd.b.b2 >= 0x15) {
                arg0->vel_x >>= 1;
            }
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10080);
            dist = arg0->dist_to_player;
            if (dist > 2400) {
                arg0->vel_x >>= 1;
            }
            if (arg0->phase_timer == 0 || --arg0->phase_timer == 0) {
                if (dist > 2000) {
                    if (dist < 3300 &&
                        actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x100) == 0) {
                        arg0->state.b.b2 = 2;
                    }
                }
            }
            if (dist > 2000 && dist < 3300 &&
                actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x100) == 0) {
                arg0->swing_hit_flg = 1;
            }
            if (--arg0->sub_timer == -1) {
                if (arg0->swing_hit_flg == 0) {
                    arg0->state.w = 0x01010000;
                    if (!(actor_rand_u8() & 1)) {
                        arg0->state.w = 0x01080000;
                    }
                } else {
                    arg0->state.b.b2 = 2;
                }
                arg0->attack_cooldown = 10;
            }
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    case G1_SMASH_STRIKE_INIT:
        arg0->anim_cmd.w = 0x06000F00;
        if (arg0->ai_flags & 1) {
            arg0->anim_cmd.b.b1 = 10;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->state.b.b2 = 3;
        arg0->swing_hit_flg = 0;
    case G1_SMASH_STRIKE:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.b.b2 = 4;
            if (arg0->swing_hit_flg == 0) {
                arg0->state.w = 0x01010000;
                arg0->attack_cooldown = 10;
                if (!(actor_rand_u8() & 1)) {
                    arg0->state.w = 0x01080000;
                }
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (*arg0->anim_event_ptr & 0x30000) {
            s32 hit;
            birkin_g1_get_pipe_matrix(arg0, &mtx);
            if (*arg0->anim_event_ptr & 0x10000) {
                sca_query_floor_ceil_y(mtx.t, 200, 0x8000, 1);
                if (g_sca_query_hit_flags != 0) {
                    BirkinG1SmashPart *p = &arg0->parts[6];
                    arg0->state.w = 0x01060000;
                    arg0->attack_cooldown = 30;
                    sv1.vx = 800;
                    sv1.vy = 0x183;
                    sv1.vz = 0;
                    p->mtx = mtx;
                    esp_spawn_basic(0x01061FA0, arg0->rot_y, &p->mtx, &sv1);
                    sv1.vx -= (actor_rand_u8() & 0x7F) - 0x40;
                    esp_spawn_basic(0x01061FA0, arg0->rot_y, &p->mtx, &sv1);
                    sv1.vy -= (actor_rand_u8() & 0xFF) - 0x80;
                    esp_spawn_basic(0x01061FA0, arg0->rot_y, &p->mtx, &sv1);
                    sv1.vz -= (actor_rand_u8() & 0x7F) - 0x40;
                    esp_spawn_basic(0x01061FA0, arg0->rot_y, &p->mtx, &sv1);
                    return;
                }
            }
            hit = 0;
            sv1.vx = 300;
            sv1.vy = 0x183;
            sv1.vz = 0;
            sv2.vx = 1100;
            sv2.vy = 0x183;
            sv2.vz = 0;
            if (actor_offset_within_xz_dist(&mtx, &g_player_pos, 600, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mtx, &g_player_pos, 600, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && g_game_state.player_hp_state >= 0) {
                pl_apply_damage(500, 0);
                g_game_state.player_grabber_actor = arg0;
                g_game_state.difficulty_flg |= 0x100;
                g_game_state.player_invuln_flg |= 0x80;
                g_game_state.player_grapple_anim_a = arg0->grapple_anim_a;
                g_player_state_word = 0x06000000;
                g_game_state.player_grapple_anim_b = arg0->grapple_anim_b;
                arg0->swing_hit_flg = 1;
                arg0->ai_flags &= ~1;
                sndmgr_queue_actor_sfx(1, arg0);
            }
        }
        return;
    case G1_SMASH_KILL_STEP_INIT:
        arg0->anim_cmd.w = 0x01001F00;
        arg0->state.b.b2 = 5;
        arg0->phase_timer = 60;
    case G1_SMASH_KILL_STEP:
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x20);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 1);
        if (arg0->anim_cmd.b.b2 >= 0x15) {
            arg0->vel_x >>= 1;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10080);
        if (--arg0->phase_timer == -1) {
            arg0->state.b.b2 = 6;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case G1_SMASH_KILL_STRIKE_INIT:
        arg0->anim_cmd.w = 0x06000F00;
        arg0->state.b.b2 = 7;
        arg0->swing_hit_flg = 0;
    case G1_SMASH_KILL_STRIKE:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.b.b2 = 8;
        }
        if ((*arg0->anim_event_ptr & 0x20000) && arg0->swing_hit_flg == 0) {
            sndmgr_queue_actor_sfx(1, arg0);
            arg0->swing_hit_flg = 1;
            esp_spawn_basic(0x21000, arg0->rot_y, &g_game_state.player_parts[0].mtx, NULL);
            esp_spawn_basic(0x21000, arg0->rot_y, &g_game_state.player_parts[8].mtx, NULL);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case G1_SMASH_KILL_ROAR_INIT:
        arg0->state.b.b2 = 9;
        arg0->anim_cmd.w = 0x13001F00;
    case G1_SMASH_KILL_ROAR:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->anim_cmd.b.b2 = 0x1C;
        arg0->state.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case G1_SMASH_KILL_WALK_INIT:
        arg0->anim_cmd.w = 0x01001F00;
        arg0->state.b.b2 = 11;
    case G1_SMASH_KILL_WALK:
        actor_turn_toward_xz(arg0, arg0->nav_target_x, arg0->nav_target_z, -0x20);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g1_backstep_think(BirkinG1BackstepThinkActor *arg0) {
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern BirkinG1BackstepThinkGameState g_game_state;

    s32 pad[14];
    u32 dist = arg0->dist_to_player;

    actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x5F4);
    actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x338);
    if ((s16)actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x400) == 0) {
        if (dist >= 0x9C5U) {
            arg0->state_word = 0x01010000;
        }
    }
}

void birkin_g1_backstep_exec(BirkinG1BackstepExecActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(BirkinG1BackstepExecActor *, s32);
    extern void actor_turn_toward_xz(BirkinG1BackstepExecActor *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(BirkinG1BackstepExecActor *, s32, s32, s32);
    extern void skelanim_step_euler_keyframe(BirkinG1BackstepExecActor *, s32, s32, s32);
    extern BirkinG1BackstepExecGameState g_game_state;

    switch (((u8 *)arg0)[6]) {
    case G1_BACKSTEP_INIT:
        arg0->anim_cmd = 0x01001F00;
        if (arg0->ai_flags & 1) {
            arg0->anim_cmd = 0x0C001F00;
        }
        ((u8 *)arg0)[6] = 1;
        arg0->phase_timer = 60;
    case G1_BACKSTEP_MOVE:
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x20);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 1);
        if (((u8 *)arg0)[0x1EA] >= 21) {
            arg0->vel_x >>= 1;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10080);
        actor_apply_local_vel_xz(arg0, 0);
        if (--arg0->phase_timer == -1) {
            arg0->state_word = 0x01010000;
        }
        break;
    }
}

void birkin_g1_pipe_clang_think(void) {

}

void birkin_g1_pipe_clang_exec(BirkinG1PipeClangActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern BirkinG1PipeClangGameState g_game_state;

    s32 ok;

    switch (*((u8 *)arg0 + 6)) {
    case G1_CLANG_INIT:
        arg0->anim_cmd = 0x07000200;
        *((u8 *)arg0 + 6) = 1;
        arg0->ai_flags |= 0x20;
    case G1_CLANG_RECOIL:
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x10);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->state_word = 0x01010000;
            arg0->attack_cooldown = 40;
            if (!(actor_rand_u8() & 1)) {
                arg0->state_word = 0x01080000;
            }
            ok = 0;
            if (!(actor_rand_u8() & 1) && g_game_state.player_invuln_flg == 0) {
                ok = actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x100) == 0;
            }
            if (ok != 0) {
                arg0->state_word = 0x01040200;
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g1_rage_roar_think(void) {

}

void birkin_g1_rage_roar_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();
    extern BirkinG1IdleGameState g_game_state;

    u8 temp_v1;

    temp_v1 = *(u8 *)((s8 *)arg0 + 6);
    switch (temp_v1) {
    case G1_ROAR_INIT:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x11000700;
        *(u8 *)((s8 *)arg0 + 6) = 1U;
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x40);
        *(u16 *)((s8 *)arg0 + 0x2B8) |= 1;
    case G1_ROAR_PLAY:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
            *(s8 *)((s8 *)arg0 + 0x2B6) = 0xA;
            *(u16 *)((s8 *)arg0 + 0x2B8) |= 1;
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void birkin_g1_retreat_jump_think(void) {

}

void birkin_g1_retreat_jump_exec(BirkinG1Actor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz();
    extern void actor_turn_toward_xz();
    extern void actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();
    extern BirkinG1RetreatGameState g_game_state;
    extern s16 k_birkin_g1_retreat_pts_room_a[][2];
    extern s16 k_birkin_g1_retreat_pts_room_b[][2];
    extern u16 k_birkin_g1_retreat_yaw_room_a[];

    s32 i;

    switch (arg0->state.b.step) {
    case G1_RETREAT_FIND_TARGET:
        arg0->anim_word = 0x0E001F00;
        arg0->state.b.step = 1;
        if (g_game_state.room_no != 3) {
            u32 best;
            i = 2;
            best = 0x7FFFFFFF;
            do {
                s32 dx;
                s32 dz;
                u32 d;
                i--;
                dx = arg0->pos_x.w - k_birkin_g1_retreat_pts_room_a[i | (((u32)i << 1) & 1U)][0];
                dz = arg0->pos_z.w - k_birkin_g1_retreat_pts_room_a[i | (((u32)i << 1) & 1U)][1];
                d = gte_sqrt_u32(dx * dx + dz * dz);
                if (d < best) {
                    best = d;
                    arg0->retreat_pt_idx = i;
                }
            } while (i != 0);
        } else {
            u32 best;
            i = 5;
            best = 0x7FFFFFFF;
            do {
                s32 dx;
                s32 dz;
                u32 d;
                i--;
                dx = arg0->pos_x.w - k_birkin_g1_retreat_pts_room_b[i | (((u32)i << 1) & 1U)][0];
                dz = arg0->pos_z.w - k_birkin_g1_retreat_pts_room_b[i | (((u32)i << 1) & 1U)][1];
                d = gte_sqrt_u32(dx * dx + dz * dz);
                if (d < best) {
                    best = d;
                    arg0->retreat_pt_idx = i;
                }
            } while (i != 0);
        }
        arg0->ai_flags |= 8;
    case G1_RETREAT_WALK:
        if (g_game_state.room_no != 3) {
            i = 2;
            do {
                if (actor_point_in_xz_rect(&arg0->pos_x, &k_birkin_g1_retreat_zones_room_a[i]) != 0) {
                    arg0->state.b.step = 2;
                    arg0->target_yaw.u = k_birkin_g1_retreat_yaw_room_a[i - 1];
                }
            } while (--i != 0);
        } else {
            i = 5;
            do {
                if (actor_point_in_xz_rect(&arg0->pos_x, &k_birkin_g1_retreat_zones_room_b[i]) != 0) {
                    arg0->state.b.step = 2;
                    arg0->target_yaw.u = k_birkin_g1_retreat_yaw_room_b[i - 1];
                }
            } while (--i != 0);
        }
        actor_turn_toward_xz(arg0, arg0->nav_target_x, arg0->nav_target_z, 0x10);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        arg0->hp = 0;
        break;
    case G1_RETREAT_ALIGN_LEDGE:
        actor_turn_toward_yaw(arg0, arg0->target_yaw.s, 0x20);
        if (g_game_state.room_no == 3) {
            if (actor_calc_turn_step_yaw(arg0, arg0->target_yaw.s, 0x10) == 0 && (arg0->col_flags & 1)) {
                arg0->state.b.step = 3;
                arg0->flags |= 8;
            }
        } else {
            if (actor_calc_turn_step_yaw(arg0, arg0->target_yaw.s, 0x10) == 0 && (arg0->col_flags & 1) && arg0->pos_x.w >= -0x2133) {
                arg0->state.b.step = 3;
                arg0->flags |= 8;
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        arg0->hp = 0;
        break;
    case G1_RETREAT_JUMP_INIT:
        arg0->anim_word = 0x10001F00;
        arg0->state.b.step = 4;
        arg0->hp = -1;
    case G1_RETREAT_JUMP:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->state.b.step = 5;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case G1_RETREAT_DONE:
        break;
    }
}

void birkin_g1_mutate_intro_think(void) {

}

void birkin_g1_mutate_intro_exec(BirkinG1MutateIntroActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(BirkinG1MutateIntroActor *, s32);
    extern void actor_extract_anim_root_delta(BirkinG1MutateIntroActor *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, BirkinG1MutateVec3s *);
    extern void morph_anim_eval_part_and_bones(BirkinG1MutateIntroActor *, BirkinG1MutatePart *);
    extern void morph_anim_eval_bones_only(BirkinG1MutateIntroActor *, BirkinG1MutatePart *);
    extern s32 skelanim_step_euler_keyframe(BirkinG1MutateIntroActor *, s32, s32, s32);

    BirkinG1MutateVec3s sv;
    s32 i;
    BirkinG1MutatePart *p;

    if (arg0->state.b.b2 < 4) {
        p = &arg0->parts[1];
        p->morph->weight_a = 0x1000 - (k_birkin_g1_body_pulse_curve[arg0->pulse_phase] * 5);
        morph_anim_eval_part_and_bones(arg0, p);
        p = &arg0->parts[2];
        p->morph->weight_a = 0x1000 - (k_birkin_g1_body_pulse_curve[arg0->pulse_phase] * 5);
        morph_anim_eval_part_and_bones(arg0, p);
    }

    switch (arg0->state.b.b2) {
    case G1_MUTATE_WAIT:
        arg0->anim_cmd.w = 0x0E001F00;
        arg0->phase_timer = 0x78;
        arg0->room_flags |= 2;
        if (arg0->script_flags & 1) {
            arg0->state.b.b2 = 1;
        }
        break;
    case G1_MUTATE_WALK_IN:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        if (--arg0->phase_timer == -1) {
            arg0->state.b.b2 = 2;
            arg0->phase_timer = 0x50;
            arg0->sub_timer = 5;
            arg0->anim_cmd.w = 0x12001F00;
            arg0->swing_hit_flg = 0;
            arg0->swing_mode = 1;
        }
        break;
    case G1_MUTATE_GRAB_PIPE:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->state.b.b2 = 3;
            arg0->phase_timer = 0x5A;
            arg0->sub_timer = 5;
            arg0->anim_cmd.w = 0x0F001F00;
            arg0->swing_mode = 1;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (arg0->anim_cmd.b.b1 == 0x76) {
            BirkinG1MutatePart *p2;
            s32 t;
            p = &arg0->parts[16];
            p2 = &arg0->parts[6];
            t = p->mesh_ptr_0; p->mesh_ptr_0 = p2->mesh_ptr_0; p2->mesh_ptr_0 = t;
            t = p->mesh_ptr_1; p->mesh_ptr_1 = p2->mesh_ptr_1; p2->mesh_ptr_1 = t;
            t = p->mesh_ptr_2; p->mesh_ptr_2 = p2->mesh_ptr_2; p2->mesh_ptr_2 = t;
            t = p->mesh_ptr_3; p->mesh_ptr_3 = p2->mesh_ptr_3; p2->mesh_ptr_3 = t;
            t = p->vtx_cnt; p->vtx_cnt = p2->vtx_cnt; p2->vtx_cnt = t;
            t = p->nrm_cnt; p->nrm_cnt = p2->nrm_cnt; p2->nrm_cnt = t;
            t = p->prim_ptr_b; p->prim_ptr_b = p2->prim_ptr_b; p2->prim_ptr_b = t;
            t = p->prim_ptr_a; p->prim_ptr_a = p2->prim_ptr_a; p2->prim_ptr_a = t;
        }
        break;
    case G1_MUTATE_CONVULSE:
        if (--arg0->phase_timer == -1) {
            arg0->state.b.b2 = 4;
            arg0->face_anim_timer = 0;
            arg0->face_anim_idx = 0;
            arg0->face_anim_pose = 0;
        }
        if (arg0->phase_timer < 0x28) {
            p = &arg0->parts[2];
            p->morph->weight_a += arg0->sub_timer * (s32)arg0->swing_mode;
            arg0->sub_timer += 5;
            arg0->swing_mode *= -1;
            morph_anim_eval_part_and_bones(arg0, p);
        }
        break;
    case G1_MUTATE_TRANSFORM:
        arg0->scale_y_base = 0x1000;
        p = arg0->parts;
        for (i = 16; i != 0; i--) {
            p->scale_x += 0x1E;
            p->scale_y += 0xA;
            p->scale_z += 0x1E;
            if (p->scale_z >= 0x1001) {
                p->flags &= ~0x400;
            }
            p++;
        }
        if (arg0->anim_cmd.b.b1 == 0xF) {
            void *m = arg0->parts[2].world_mtx_raw;
            sv.vx = 0x64;
            sv.vy = 0;
            sv.vz = -0xC8;
            esp_spawn_basic(0x1000, arg0->rot_y, m, &sv);
            sv.vy = -0xC8;
            esp_spawn_basic(0x11000, arg0->rot_y, m, &sv);
            sv.vy = -0x190;
            esp_spawn_basic(0xC18, arg0->rot_y, m, &sv);
            sv.vy = -0x258;
            esp_spawn_basic(0x830, arg0->rot_y, m, &sv);
            sv.vy = 0xC8;
            esp_spawn_basic(0x10830, arg0->rot_y, m, &sv);
        }
        if (arg0->anim_cmd.b.b1 >= 0x15) {
            p = &arg0->parts[1];
            p->morph->weight_a -= 0xC8;
            if (p->morph->weight_a < 0) {
                p->morph->weight_a = 0;
            }
            morph_anim_eval_part_and_bones(arg0, p);
            p = &arg0->parts[2];
            p->morph->weight_a -= 0xC8;
            if (p->morph->weight_a < 0) {
                p->morph->weight_a = 0;
            }
            morph_anim_eval_part_and_bones(arg0, p);
            p = &arg0->parts[4];
            p->morph->weight_a -= 0xC8;
            p->morph->weight_b += 0xC8;
            if (p->morph->weight_a < 0) {
                p->morph->weight_a = 0;
                p->morph->weight_b = 0x1000;
            }
            morph_anim_eval_part_and_bones(arg0, p);
        }
        p = &arg0->parts[2];
        p->morph->weight_a += arg0->sub_timer * (s32)arg0->swing_mode;
        arg0->swing_mode *= -1;
        morph_anim_eval_part_and_bones(arg0, p);
        p = &arg0->parts[5];
        p->morph->weight_a -= 0x64;
        if (p->morph->weight_a < 0) {
            p->morph->weight_a = 0;
        }
        morph_anim_eval_part_and_bones(arg0, p);
        morph_anim_eval_bones_only(arg0, p);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->state.b.b2 = 5;
            arg0->anim_cmd.w = 0x13001F00;
            arg0->phase_timer = 0x5A;
            arg0->swing_hit_flg = 0xA;
            arg0->pulse_phase = 0;
            arg0->room_flags &= 0xFD;
        }
        actor_apply_local_vel_xz(arg0, 0);
        birkin_g1_step_face_anim(arg0, &arg0->parts[3], &k_birkin_g1_face_anim_mutate);
        break;
    case G1_MUTATE_EYE_OPEN:
        if (--arg0->phase_timer == -1) {
            arg0->state.b.b2 = 6;
            g_birkin_g1_eye_uv_target_x = 0;
            g_birkin_g1_eye_uv_target_y = 0;
            arg0->face_anim_timer = 0;
            arg0->face_anim_idx = 0;
            arg0->face_anim_pose = 0;
            arg0->ai_flags |= 0x40;
        }
        p = &arg0->parts[1];
        p->morph->weight_a = -(s32)k_birkin_g1_body_pulse_curve[arg0->pulse_phase] * 5;
        morph_anim_eval_part_and_bones(arg0, p);
        p = &arg0->parts[2];
        p->morph->weight_a = -(s32)k_birkin_g1_body_pulse_curve[arg0->pulse_phase] * 5;
        morph_anim_eval_part_and_bones(arg0, p);
        if (arg0->sub_timer > 0) {
            p = &arg0->parts[2];
            p->morph->weight_a += arg0->sub_timer * (s32)arg0->swing_mode;
            arg0->sub_timer -= 0xA;
            arg0->swing_mode *= -1;
            morph_anim_eval_part_and_bones(arg0, p);
        }
        if (arg0->phase_timer < 0x46) {
            p = &arg0->parts[4];
            p->morph->weight_b -= arg0->swing_hit_flg * 10;
            arg0->swing_hit_flg++;
            if (p->morph->weight_b < 0) {
                p->morph->weight_b = 0;
            }
            morph_anim_eval_part_and_bones(arg0, p);
        }
        if (arg0->phase_timer == 0x28) {
            g_birkin_g1_eye_uv_target_x = -0xA;
            g_birkin_g1_eye_uv_target_y = 0xE;
        }
        if (arg0->phase_timer == 0xA) {
            g_birkin_g1_eye_uv_target_x = -0xA;
            g_birkin_g1_eye_uv_target_y = -0xE;
        }
        break;
    case G1_MUTATE_ROAR_A:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->anim_cmd.b.b2 = 0x1C;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        if (arg0->anim_cmd.b.b1 == 0x32) {
            arg0->state.b.b2 = 7;
            arg0->anim_cmd.w = 0x13001F00;
            arg0->face_anim_timer = 0;
            arg0->face_anim_idx = 0;
        }
        actor_apply_local_vel_xz(arg0, 0);
        morph_anim_eval_bones_only(arg0, &arg0->parts[5]);
        birkin_g1_step_face_anim(arg0, &arg0->parts[3], &k_birkin_g1_face_anim_roar);
        break;
    case G1_MUTATE_ROAR_B:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->state.w = 0x01010000;
            arg0->attr_flags &= 0xBFFF;
            arg0->ai_flags &= 0xFFBF;
        }
        actor_apply_local_vel_xz(arg0, 0);
        morph_anim_eval_bones_only(arg0, &arg0->parts[5]);
        birkin_g1_step_face_anim(arg0, &arg0->parts[3], &k_birkin_g1_face_anim_roar);
        break;
    }
}

void birkin_g1_implant_scene_think(void) {

}

void birkin_g1_implant_scene_exec(BirkinG1ImplantSceneActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(BirkinG1ImplantSceneActor *, s32);
    extern void actor_extract_anim_root_delta(BirkinG1ImplantSceneActor *, s32, s32, s32);
    extern void gte_rot_matrix_yxz(BirkinG1ImplantVec3s *, MATRIX *);
    extern void morph_anim_eval_part_and_bones(BirkinG1ImplantSceneActor *, BirkinG1ImplantPart *);
    extern s32 skelanim_step_euler_keyframe(BirkinG1ImplantSceneActor *, s32, s32, s32);
    extern BirkinG1ImplantGameState g_game_state;

    s32 i;
    BirkinG1ImplantPart *p;
    s32 floor_y;

    switch (arg0->step) {
    case G1_IMPLANT_INIT:
        arg0->anim_cmd = 0x14000000;
        arg0->swing_mode = 0x3C;
        arg0->step = 1;
        arg0->flinch_decay_timer = 0;
        arg0->flinch_accum = 0;
        p = &arg0->parts[18];
        p->organ_weight = 0;
        p->organ_timer = 0;
        p = arg0->parts;
        for (i = 16; i != 0; i--) {
            p->flags |= 0x4000;
            p++;
        }
        arg0->parts[4].flags &= ~0x4000;
        arg0->parts[5].flags &= ~0x4000;
        arg0->parts[6].flags &= ~0x4000;
        arg0->parts[10].flags &= ~0x4000;
        arg0->parts[11].flags &= ~0x4000;
        arg0->parts[12].flags &= ~0x4000;
        arg0->parts[13].flags &= ~0x4000;
        arg0->parts[14].flags &= ~0x4000;
        arg0->parts[15].flags &= ~0x4000;
        p = &arg0->parts[4];
        p->morph->weight_a = 0;
        p->morph->weight_b = 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
    case G1_IMPLANT_WAIT:
        arg0->vel_z = 0;
        arg0->vel_x = arg0->swing_mode >> 2;
        if (arg0->script_flags & 1) {
            arg0->step = 2;
            arg0->swing_hit_flg = 1;
        }
        break;
    case G1_IMPLANT_EXTEND:
        arg0->step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        p = &arg0->parts[17];
        p->scale_z += 0x199;
        p->morph->weight_a = 0x1000 - (arg0->swing_hit_flg * 0x1000);
        p->morph->weight_b = arg0->swing_hit_flg * 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
        arg0->swing_hit_flg = (arg0->swing_hit_flg + 1) & 1;
        break;
    case G1_IMPLANT_PULSE_INIT:
        arg0->phase_timer = 0x2D;
        arg0->step = 4;
        arg0->sub_timer = 0x80;
        arg0->swing_mode = 6;
        arg0->phase_timer = 0;
    case G1_IMPLANT_PULSE:
        p = &arg0->parts[17];
        p->morph->weight_a -= arg0->sub_timer;
        morph_anim_eval_part_and_bones(arg0, p);
        if (--arg0->swing_mode == -1) {
            arg0->swing_mode = 6;
            arg0->sub_timer *= -1;
        }
        if (--arg0->phase_timer == -1) {
            arg0->step = 5;
            arg0->phase_timer = 0;
        }
        break;
    case G1_IMPLANT_INJECT:
        p = &arg0->parts[17];
        if (arg0->phase_timer >= 0x10) {
            p->scale_z += 0x14;
            p->morph->weight_a -= 0x200;
            morph_anim_eval_part_and_bones(arg0, p);
        } else {
            p->morph->weight_a += 0x100;
            morph_anim_eval_part_and_bones(arg0, p);
            p->scale_z -= 0x14;
        }
        if (--arg0->phase_timer == -1) {
            arg0->step = 6;
            arg0->phase_timer = 0x1E;
            arg0->sub_timer = 0;
            arg0->flinch_decay_timer = 1;
            arg0->flinch_accum = 0;
            p = &arg0->parts[18];
            p->organ_weight = 0;
            p->organ_timer = 0;
        }
        break;
    case G1_IMPLANT_DETACH:
        {
            BirkinG1ImplantPart *base = arg0->parts;
            s16 tmp;
            p = &base[17];
            p->morph->weight_b += 0x100;
            morph_anim_eval_part_and_bones(arg0, p);
            p->rot.vx += arg0->sub_timer;
            tmp = arg0->sub_timer;
            arg0->sub_timer = tmp + 3;
            if (arg0->phase_timer < 5) {
                arg0->sub_timer = tmp - 3;
            }
            gte_rot_matrix_yxz(&base[17].rot, &base[17].local_mtx);
        }
        if (--arg0->phase_timer == -1) {
            p = &arg0->parts[17];
            p->flags |= 0x8040;
            p->rot.vx = 0x258;
            p->rot.vy = 0;
            p->rot.vz = 0x400;
            gte_rot_matrix_yxz(&p->rot, &p->local_mtx);
            gte_mul_matrix_asm(&p->world_mtx, &p->local_mtx);
            p->world_mtx.t[0] = -0x3543;
            p->world_mtx.t[2] = -0x4450;
            arg0->swing_hit_flg = 1;
            if (g_game_state.game_block.host_actor->actor_id == 0x44) {
                p->world_mtx.t[0] = -0x51BA;
                p->world_mtx.t[2] = -0x61BC;
                arg0->swing_hit_flg = 0;
            }
            arg0->step = 7;
            arg0->phase_timer = 0x1E;
            arg0->swing_mode = 3;
            arg0->anim_cmd = 0x1F00;
            if (arg0->swing_hit_flg != 0) {
                p->world_mtx.t[1] -= 0x7D0;
            }
        }
        break;
    case G1_IMPLANT_DROP_BOUNCE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        p = &arg0->parts[17];
        p->rot.vx = arg0->sub_timer;
        p->rot.vy = 0;
        p->rot.vz = 0;
        arg0->sub_timer -= 2;
        gte_rot_matrix_yxz(&p->rot, &p->local_mtx);
        gte_mtx_mul_inplace(&p->local_mtx, &p->world_mtx);
        floor_y = 0;
        p->world_mtx.t[1] += arg0->phase_timer;
        arg0->phase_timer += 9;
        if (arg0->swing_hit_flg != 0) {
            floor_y = 0x96;
        }
        {
            s32 lim = (s32)((u32)floor_y | (((u32)floor_y << 1) & 1U));
            if (lim < p->world_mtx.t[1]) {
                p->world_mtx.t[1] = lim;
            arg0->phase_timer = -(arg0->phase_timer >> 3);
            if (--arg0->swing_mode == -1) {
                arg0->step = 8;
                arg0->phase_timer = 8;
                arg0->anim_cmd = 0x01001F00;
                arg0->swing_hit_flg = 0;
                arg0->swing_mode = 0;
            }
            p->morph->weight_b -= 0x100;
        }
        }
        p->morph->weight_b -= 0x100;
        morph_anim_eval_part_and_bones(arg0, p);
        arg0->vel_x = -0x14;
        arg0->vel_z = 0;
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case G1_IMPLANT_WRITHE_UP:
        p = &arg0->parts[17];
        if (--arg0->phase_timer == -1) {
            arg0->step = 9;
            arg0->phase_timer = 8;
        }
        p->morph->weight_b += 0x40;
        morph_anim_eval_part_and_bones(arg0, p);
        if (arg0->script_flags & 2) {
            p = &arg0->parts[4];
            p->morph->weight_b -= arg0->swing_hit_flg * 10;
            if (arg0->swing_hit_flg < 0x5A) {
                arg0->swing_hit_flg++;
            }
            if (p->morph->weight_b < 0) {
                p->morph->weight_b = 0;
            }
            morph_anim_eval_part_and_bones(arg0, p);
        }
        if (arg0->script_flags & 4) {
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    case G1_IMPLANT_WRITHE_DOWN:
        p = &arg0->parts[17];
        p->morph->weight_b -= 0x40;
        if (--arg0->phase_timer == -1) {
            arg0->step = 8;
            arg0->phase_timer = 8;
        }
        morph_anim_eval_part_and_bones(arg0, p);
        if (arg0->script_flags & 2) {
            p = &arg0->parts[4];
            p->morph->weight_b -= arg0->swing_hit_flg * 10;
            if (arg0->swing_hit_flg < 0x5A) {
                arg0->swing_hit_flg++;
            }
            if (p->morph->weight_b < 0) {
                p->morph->weight_b = 0;
            }
            morph_anim_eval_part_and_bones(arg0, p);
        }
        if (arg0->script_flags & 4) {
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    }

    if (arg0->script_flags & 0x20) {
        g_birkin_g1_eye_uv_target_x = -0xA;
        g_birkin_g1_eye_uv_target_y = 0xE;
    }
    if (arg0->script_flags & 0x40) {
        g_birkin_g1_eye_uv_target_x = -0xA;
        g_birkin_g1_eye_uv_target_y = -0xE;
    }
    if (arg0->script_flags & 0x80) {
        g_birkin_g1_eye_uv_target_x = 0;
        g_birkin_g1_eye_uv_target_y = 0;
    }
    if (arg0->script_flags & 0x100) {
        p = &arg0->parts[4];
        p->morph->weight_b += arg0->swing_mode * 10;
        if (arg0->swing_mode < 0x5A) {
            arg0->swing_mode++;
        }
        if (p->morph->weight_b >= 0x1001) {
            p->morph->weight_b = 0x1000;
        }
        morph_anim_eval_part_and_bones(arg0, p);
    }
    birkin_g1_update_embryo_organ(arg0, &arg0->parts[18]);
    p = &arg0->parts[1];
    p->morph->weight_a = 0x1000 - (k_birkin_g1_body_pulse_curve[arg0->pulse_phase] * 5);
    morph_anim_eval_part_and_bones(arg0, p);
    p = &arg0->parts[2];
    p->morph->weight_a = 0x1000 - (k_birkin_g1_body_pulse_curve[arg0->pulse_phase] * 5);
    morph_anim_eval_part_and_bones(arg0, p);
}

void birkin_g1_update_embryo_organ(void *arg0, void *arg1) {
    k_birkin_g1_embryo_organ_tbl[(*(u8 *)((s8 *)(arg0) + (0x2B4)))](arg0);
}

void birkin_g1_embryo_hide(s32 arg0, s32 *arg1) {
    *arg1 |= 0x4000;
}

void birkin_g1_embryo_writhe(BirkinG1EmbryoActor *arg0, BirkinG1EmbryoPart *arg1) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);
    extern void morph_anim_eval_part_and_bones(BirkinG1EmbryoActor *, BirkinG1EmbryoPart *);

    SVECTOR vec;

    switch (arg0->flinch_accum) {
    case G1_EMBRYO_INIT:
        arg1->organ_weight = 0x1000;
        arg0->flinch_accum = 1;
        arg1->organ_dir = 1;
        arg1->organ_fx_timer = (actor_rand_u8() & 3) + 1;
        arg1->organ_timer = 0x1E;
        arg1->flags &= ~0x4000;
    case G1_EMBRYO_PULSE:
        if (--arg1->organ_timer == -1) {
            arg0->flinch_accum = 2;
            arg1->organ_timer = 0x3C;
        }
        break;
    case G1_EMBRYO_SHRINK:
        arg1->scale_x -= 0x14;
        if (--arg1->organ_timer == -1) {
            arg0->flinch_accum = 3;
        }
        break;
    case G1_EMBRYO_VANISH:
        arg1->scale_x -= 0x200;
        if (arg1->scale_x < 0) {
            arg0->flinch_accum = 4;
            arg1->flags |= 0x4000;
        }
        break;
    case G1_EMBRYO_DONE:
        break;
    }

    arg1->morph->weight_a = 0x1000 - arg1->organ_weight;
    arg1->morph->weight_b = arg1->organ_weight;
    morph_anim_eval_part_and_bones(arg0, arg1);
    arg1->organ_weight += arg1->organ_dir * 0x400;

    vec.vx = 0x10;
    vec.vy = 0x70;
    vec.vz = 0;

    if (arg0->flinch_accum < 4) {
        if (--arg1->organ_fx_timer == -1) {
            arg1->organ_dir *= -1;
            arg1->organ_fx_timer = (actor_rand_u8() & 3) + 1;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) + 0xDDC) | 0x140000, 0, arg1->world_mtx_raw, &vec);
        }
        if (arg1->organ_weight < 0) {
            arg1->organ_dir = 1;
            arg1->organ_fx_timer = (actor_rand_u8() & 3) + 1;
            arg1->organ_weight += arg1->organ_dir * 0x400;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) + 0xDDC) | 0x140000, 0, arg1->world_mtx_raw, &vec);
        }
        if (arg1->organ_weight > 0x1000) {
            arg1->organ_dir = -1;
            arg1->organ_fx_timer = (actor_rand_u8() & 3) + 1;
            arg1->organ_weight += arg1->organ_dir * 0x400;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) + 0xDDC) | 0x140000, 0, arg1->world_mtx_raw, &vec);
        }
    }
}

void birkin_g1_embryo_done(void) {

}

void birkin_g1_script_walk_a_think(void) {

}

void birkin_g1_script_walk_a_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 morph_anim_eval_part_and_bones();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_s0;
    s32 temp_s1;
    u8 temp_v1;
    BirkinG1PulsePart *p;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case G1_SCWALK_A_WAIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        }
        break;
    case G1_SCWALK_A_WALK_1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case G1_SCWALK_A_PAUSE_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;

    case G1_SCWALK_A_PAUSE:
        temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x22C)));
        temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x230)));
        actor_extract_anim_root_delta(arg0, temp_s0, temp_s1, 0);
        skelanim_step_euler_keyframe(arg0, temp_s0, temp_s1, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 4U;
        }
        break;
    case G1_SCWALK_A_WALK_2_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        (*(u8 *)((s8 *)(arg0) + (6))) = 5U;

    case G1_SCWALK_A_WALK_2:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
    p = (*(BirkinG1PulsePart **)((u8 *)arg0 + 0x234)) + 1;
    p->morph[6] = 0x1000 - k_birkin_g1_body_pulse_curve[*(s8 *)((u8 *)arg0 + 0x2BA)] * 5;
    morph_anim_eval_part_and_bones(arg0, p);
    p = (*(BirkinG1PulsePart **)((u8 *)arg0 + 0x234)) + 2;
    p->morph[6] = 0x1000 - k_birkin_g1_body_pulse_curve[*(s8 *)((u8 *)arg0 + 0x2BA)] * 5;
    morph_anim_eval_part_and_bones(arg0, p);
}

void birkin_g1_script_walk_b_think(void) {

}

void birkin_g1_script_walk_b_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 morph_anim_eval_part_and_bones();
    extern s32 skelanim_step_euler_keyframe();

    u8 *p;
    s32 i;
    s32 temp_s0;
    s32 temp_s1;

    switch ((*(u8 *)((s8 *)(arg0) + (6)))) {
    case G1_SCWALK_B_WAIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        }
        i = 0x10;
        p = (*(u8 **)((s8 *)(arg0) + (0x234)));
        do {
            i -= 1;
            *(s32 *)p |= 0x4000;
            p += 0x178;
        } while (i != 0);
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x758)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x8D0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0xEB0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1028)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x11A0)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1318)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1490)) &= ~0x4000;
        (*(s32 *)((*(u8 **)((s8 *)(arg0) + (0x234))) + 0x1608)) &= ~0x4000;
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0;
        (*(s16 *)((*(u8 **)(p + 0x120)) + 0xC)) = 0;
        (*(s16 *)((*(u8 **)(p + 0x120)) + 0x10)) = 0x1000;
        morph_anim_eval_part_and_bones(arg0, p);
        break;
    case G1_SCWALK_B_WALK_1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 2) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case G1_SCWALK_B_ACTION_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
    case G1_SCWALK_B_ACTION:
        temp_s0 = (*(s32 *)((s8 *)(arg0) + (0x22C)));
        temp_s1 = (*(s32 *)((s8 *)(arg0) + (0x230)));
        actor_extract_anim_root_delta(arg0, temp_s0, temp_s1, 0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, temp_s0, temp_s1, 0x80));
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case G1_SCWALK_B_WAIT_2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01001F00;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0x3C;
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 4) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 5U;
        }
        break;
    case G1_SCWALK_B_WALK_2:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x10) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 6U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        }
        break;
    case G1_SCWALK_B_DONE:
        break;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 8) {
        BirkinG1MorphWeights *m;
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0;
        m = ((BirkinG1BodyPart *)p)->morph;
        m->weight_b.u = (u16)(m->weight_b.u - ((*(s8 *)((s8 *)(arg0) + (0x207))) * 0xA));
        if ((*(s8 *)((s8 *)(arg0) + (0x207))) < 0x5A) {
            (*(s8 *)((s8 *)(arg0) + (0x207))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x207))) + 1);
        }
        if (((BirkinG1BodyPart *)p)->morph->weight_b.s < 0) {
            ((BirkinG1BodyPart *)p)->morph->weight_b.s = 0;
        }
        morph_anim_eval_part_and_bones(arg0, p);
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x20) {
        g_birkin_g1_eye_uv_target_x = -0xA;
        g_birkin_g1_eye_uv_target_y = 0xE;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x40) {
        g_birkin_g1_eye_uv_target_x = -0xA;
        g_birkin_g1_eye_uv_target_y = -0xE;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x80) {
        g_birkin_g1_eye_uv_target_x = 0;
        g_birkin_g1_eye_uv_target_y = 0;
    }
    if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 0x100) {
        BirkinG1MorphWeights *m;
        p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x5E0;
        m = ((BirkinG1BodyPart *)p)->morph;
        m->weight_b.u = (u16)(m->weight_b.u + ((*(s8 *)((s8 *)(arg0) + (0x206))) * 0xA));
        if ((*(s8 *)((s8 *)(arg0) + (0x206))) < 0x5A) {
            (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x206))) + 1);
        }
        if (((BirkinG1BodyPart *)p)->morph->weight_b.s >= 0x1001) {
            ((BirkinG1BodyPart *)p)->morph->weight_b.s = 0x1000;
        }
        morph_anim_eval_part_and_bones(arg0, p);
    }
    p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x178;
    (*(s16 *)((*(u8 **)(p + 0x120)) + 0xC)) = (s16) (0x1000 - (k_birkin_g1_body_pulse_curve[(*(s8 *)((s8 *)(arg0) + (0x2BA)))] * 5));
    morph_anim_eval_part_and_bones(arg0, p);
    p = (*(u8 **)((s8 *)(arg0) + (0x234))) + 0x2F0;
    (*(s16 *)((*(u8 **)(p + 0x120)) + 0xC)) = (s16) (0x1000 - (k_birkin_g1_body_pulse_curve[(*(s8 *)((s8 *)(arg0) + (0x2BA)))] * 5));
    morph_anim_eval_part_and_bones(arg0, p);
}

void birkin_g1_damage(BirkinG1Actor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
    extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern BirkinG1DamageGameState g_game_state;

    SVECTOR sv;
    MATRIX mat;
    s32 ang;
    BirkinG1BodyPart *p;

    if (arg0->state.b.step == 0) {
        p = &arg0->parts[1];
        ang = actor_atan2_xz(arg0->pos_x.s.lo, arg0->pos_z.s.lo, g_game_state.game_block.player_pos_x_lo, g_game_state.game_block.player_pos_z_lo);
        sv.vx = 0;
        sv.vy = ang;
        sv.vz = 0;
        gte_rot_matrix_yxz(&sv, &mat);

        sv.vx = 100;
        sv.vy = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
        if ((arg0->hit_zone % 3) == 0) {
            sv.vx = 100;
            sv.vy = 0x3BC - ((actor_rand_u8() & 0xFF) * 2);
        }
        gte_apply_matrix_sv_asm(&mat, &sv, &sv);

        sv.vx += p->pos_x_lo;
        sv.vy += p->pos_y.s.lo;
        sv.vz += p->pos_z_lo;

        if (arg0->state.b.sub_routine != 0x10) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv);
            sv.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv);
            if (arg0->state.b.sub_routine != 1) {
                sndmgr_queue_actor_sfx(8, arg0);
            }
        }

        arg0->hit_reaction_flag = 1;
        arg0->hit_reaction_timer = 0;

        if (arg0->hit_zone < 3) {
            if (arg0->state.b.sub_routine == 9) {
                birkin_g1_spawn_grenade_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0x11) {
                birkin_g1_spawn_rocket_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0xA) {
                birkin_g1_spawn_fire_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0xB) {
                birkin_g1_spawn_acid_fx(arg0);
            }
        }
        if (arg0->state.b.sub_routine == 0x10 && arg0->fire_fx_cooldown == 0) {
            birkin_g1_spawn_fire_fx(arg0);
            arg0->fire_fx_cooldown = 0x2D;
        }
        if (arg0->state.b.sub_routine == 5 || arg0->state.b.sub_routine == 6) {
            arg0->spray_state.s = 1;
        }
        if (arg0->state.b.sub_routine == 0xE) {
            birkin_g1_spawn_spark_fx((BirkinG1SparkFxActor *)arg0);
        }
        if (!(arg0->ai_flags & 4) && arg0->hp < 200) {
            arg0->flinch_accum = 50;
            arg0->ai_flags |= 4;
        }
        if (arg0->ai_flags & 0x80) {
            arg0->state.word = arg0->saved_state_word;
            birkin_g1_damage_flinch(arg0, arg1, arg2);
            return;
        }
        if (!(arg0->ai_flags & 1)) {
            if (arg0->state.b.sub_routine == 9) {
                arg0->flinch_accum += k_birkin_g1_flinch_weight_tbl[arg0->state.b.sub_routine - 1] >> 1;
                if (arg0->hit_zone < 3) {
                    arg0->flinch_accum += k_birkin_g1_flinch_weight_tbl[arg0->state.b.sub_routine - 1] >> 1;
                }
            } else {
                arg0->flinch_accum += k_birkin_g1_flinch_weight_tbl[arg0->state.b.sub_routine - 1];
            }
            if (!(arg0->ai_flags & 2)) {
                arg0->ai_flags |= 2;
                arg0->flinch_decay_timer = 0xF;
            }
        }
        if (arg0->flinch_accum < 12) {
            arg0->state.word = arg0->saved_state_word;
            birkin_g1_move(arg0, arg1, arg2);
            return;
        }
        arg0->flinch_accum = 0;
        arg0->flinch_decay_timer = 0;
        arg0->ai_flags &= 0xFFFD;
    }
    birkin_g1_damage_flinch(arg0, arg1, arg2);
}

void birkin_g1_damage_flinch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_same_facing_hemi();
    extern s32 actor_extract_anim_root_delta();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case G1_FLINCH_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((0xA - (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF)) << 0x18) + 0x300);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B8))) | 0x80);
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 0xB) {
            sndmgr_queue_actor_sfx(0, arg0);
        }
        
    case G1_FLINCH_PLAY:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01080000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            (*(u16 *)((s8 *)(arg0) + (0x2B8))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B8))) & 0xFF7F);
            sndmgr_queue_actor_sfx(7, arg0);
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void birkin_g1_spawn_fire_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x1640, 0);
}

void birkin_g1_spawn_acid_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x790, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x1640, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0xEE8, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x4A0, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x4A0, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0xA80, 0);
}

void birkin_g1_spawn_grenade_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x13E8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x830) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1640, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x328, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x830) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x38, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x448) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0x1640, 0);
}

void birkin_g1_spawn_rocket_fx(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 esp_spawn_basic();

    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s2_3;
    s32 temp_s2_4;
    s32 temp_s2_5;
    s32 temp_s2_6;
    s32 temp_s2_7;
    s32 temp_s2_8;

    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x3AF8) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2 + 0x328, 0);
    temp_s2_2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_2 + 0x38, 0);
    temp_s2_3 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_3 + 0x1B0, 0);
    temp_s2_4 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_4 + 0x4A0, 0);
    temp_s2_5 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_5 + 0x790, 0);
    temp_s2_6 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_6 + 0xBF8, 0);
    temp_s2_7 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_7 + 0x328, 0);
    temp_s2_8 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, (*(s16 *)((s8 *)(arg0) + (0x66))), temp_s2_8 + 0x38, 0);
}

void birkin_g1_spawn_spark_fx(BirkinG1SparkFxActor *arg0) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);

    SVECTOR sv;
    u8 *p;
    u8 *q;

    p = arg0->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0xFE28 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x06000000, arg0->rot_y, p + 0x328, &sv);

    p = arg0->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x06000000, arg0->rot_y, p + 0x328, &sv);

    p = arg0->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1BB8) | 0x06000000, arg0->rot_y, p + 0x38, &sv);

    p = arg0->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1BB8) | 0x06000000, arg0->rot_y, p + 0x1B0, &sv);

    p = arg0->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->rot_y, p + 0x1350, &sv);

    p = arg0->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->rot_y, p + 0xA80, &sv);

    p = arg0->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->rot_y, p + 0x618, &sv);

    q = arg0->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->rot_y, q + 0x1B0, (SVECTOR *)0);

    q = arg0->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->rot_y, q + 0xEE8, (SVECTOR *)0);

    q = arg0->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, arg0->rot_y, q + 0x618, (SVECTOR *)0);
}

void birkin_g1_update_blood_spray(BirkinG1Actor *arg0) {
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();
    extern void gte_rot_matrix_yxz(void *, void *);
    extern s32 gte_apply_matrix_sv_asm();
    extern BirkinG1DamageGameState g_game_state;

    SVECTOR sp10;
    SVECTOR sp18;
    USVECTOR sp20;
    MATRIX sp28;
    u16 ang;

    switch (arg0->spray_state.u) {
    case G1_SPRAY_IDLE:
        break;
    case G1_SPRAY_START:
        arg0->spray_state.u = 2;
        arg0->spray_step = 0;
        arg0->spray_angle = actor_atan2_xz(arg0->pos_x.s.lo, arg0->pos_z.s.lo, g_game_state.game_block.player_pos_x_lo, g_game_state.game_block.player_pos_z_lo);
    case G1_SPRAY_ACTIVE:
        sp10.vx = 0;
        ang = arg0->spray_angle;
        sp10.vz = 0;
        sp10.vy = ang;
        gte_rot_matrix_yxz(&sp10, &sp28);
        sp10.vx = -(arg0->spray_step * 0x64);
        sp10.vy = 0xC8;
        gte_apply_matrix_sv_asm(&sp28, &sp10, &sp18);
        sp10.vx = -0x64;
        sp10.vy = -0x1F4;
        sp10.vz = 0;
        if ((u8)(arg0->hit_zone % 3U) == 0) {
            sp10.vy = 0x1F4;
        }
        gte_apply_matrix_sv_asm(&sp28, &sp10, &sp20);
        {
            BirkinG1BodyPart *p = arg0->parts;
            sp10.vx = arg0->pos_x.s.lo + sp18.vx;
            sp10.vy = p[2].pos_y.u.lo + sp18.vy;
            sp10.vz = arg0->pos_z.s.lo + sp18.vz;
        }
        {
            s32 d = 0x65C - (s32)(actor_rand_u8() & 0xFF);
            esp_spawn_basic((d - (arg0->spray_step * 0x24)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = (u16)(sp20.vx + (arg0->pos_x.s.lo + sp18.vx)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        sp10.vz = (u16)(sp20.vz + (arg0->pos_z.s.lo + sp18.vz)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            esp_spawn_basic(hi | (d - (arg0->spray_step * 0x24)), (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        if (arg0->spray_step == 1) {
            s16 ang2 = ang + 0x800;
            esp_spawn_basic(0x217D0, ang2, &k_gte_identity_mtx, &sp10);
            esp_spawn_basic(0x20C18, ang2, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = arg0->pos_x.s.lo + sp18.vx + (sp20.vx * 2);
        sp10.vz = arg0->pos_z.s.lo + sp18.vz + (sp20.vz * 2);
        {
            s32 d = 0x65C - (s32)(actor_rand_u8() & 0xFF);
            esp_spawn_basic((d - (arg0->spray_step * 0x24)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = (u16)(arg0->pos_x.s.lo + sp18.vx + ((s16)sp20.vx * 3)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        sp10.vz = (u16)(arg0->pos_z.s.lo + sp18.vz + ((s16)sp20.vz * 3)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            esp_spawn_basic(hi | (d - (arg0->spray_step * 0x24)), (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = arg0->pos_x.s.lo + sp18.vx + (sp20.vx * 4);
        sp10.vz = arg0->pos_z.s.lo + sp18.vz + (sp20.vz * 4);
        {
            s32 d = 0x65C - (s32)(actor_rand_u8() & 0xFF);
            esp_spawn_basic((d - (arg0->spray_step * 0x24)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = (u16)(arg0->pos_x.s.lo + sp18.vx + ((s16)sp20.vx * 5)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        sp10.vz = (u16)(arg0->pos_z.s.lo + sp18.vz + ((s16)sp20.vz * 5)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            esp_spawn_basic(hi | (d - (arg0->spray_step * 0x24)), (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = arg0->pos_x.s.lo + sp18.vx + ((s16)sp20.vx * 6);
        sp10.vz = arg0->pos_z.s.lo + sp18.vz + ((s16)sp20.vz * 6);
        {
            s32 d = 0x65C - (s32)(actor_rand_u8() & 0xFF);
            esp_spawn_basic((d - (arg0->spray_step * 0x24)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        arg0->spray_step += 1;
        sp10.vx = (u16)(arg0->pos_x.s.lo + sp18.vx + ((s16)sp20.vx * 7)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        sp10.vz = (u16)(arg0->pos_z.s.lo + sp18.vz + ((s16)sp20.vz * 7)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            esp_spawn_basic(hi | (d - (arg0->spray_step * 0x1E)), (s16)ang, &k_gte_identity_mtx, &sp10);
        }
        if (arg0->spray_step++ >= 0x11) {
            arg0->spray_state.u = 0;
        }
        break;
    }
}

void birkin_g1_stub_a(void) {

}

void birkin_g1_die(BirkinG1Actor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_atan2_xz();
    extern u32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_apply_matrix_sv_asm();
    extern s32 sndmgr_queue_actor_sfx();
    extern BirkinG1DieGameState g_game_state;

    BirkinG1DieVec3s sp10;
    MATRIX sp18;
    u16 ang;
    BirkinG1BodyPart *p;

    if ((arg0->ai_flags & 0x10) && (arg0->state.b.step == 0)) {
        p = &arg0->parts[1];
        ang = actor_atan2_xz(arg0->pos_x.s.lo, arg0->pos_z.s.lo, g_game_state.player_pos_x_lo, g_game_state.player_pos_z_lo);
        sp10.vx = 0;
        sp10.vy = ang;
        sp10.vz = 0;
        gte_rot_matrix_yxz(&sp10, &sp18);
        sp10.vx = 0x64;
        sp10.vy = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        sp10.vz = 0x80 - (actor_rand_u8() & 0xFF);
        if (!((arg0->hit_zone % 3U) & 0xFF)) {
            sp10.vx = 0x64;
            sp10.vy = 0x3BC - ((actor_rand_u8() & 0xFF) * 2);
        }
        gte_apply_matrix_sv_asm(&sp18, &sp10, &sp10);
        sp10.vx += p->pos_x_lo;
        sp10.vy += p->pos_y.s.lo;
        sp10.vz += p->pos_z_lo;
        if (arg0->state.b.sub_routine != 0x10) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sp10);
            sp10.vy -= ((u8)(actor_rand_u8() & 0x3F)) - 0x40;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sp10);
            if (arg0->state.b.sub_routine != 1) {
                sndmgr_queue_actor_sfx(8, arg0);
            }
        }
        if (arg0->hit_zone < 3) {
            if (arg0->state.b.sub_routine == 9) {
                birkin_g1_spawn_grenade_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0x11) {
                birkin_g1_spawn_rocket_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0xA) {
                birkin_g1_spawn_fire_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0xB) {
                birkin_g1_spawn_acid_fx(arg0);
            }
        }
        if (arg0->state.b.sub_routine == 0xE) {
            birkin_g1_spawn_spark_fx((BirkinG1SparkFxActor *)arg0);
        }
        if (arg0->state.b.sub_routine == 5 || arg0->state.b.sub_routine == 6) {
            arg0->spray_state.s = 1;
        }
        if (arg0->state.b.sub_routine == 0x10) {
            birkin_g1_spawn_fire_fx(arg0);
        }
        arg0->state.word = arg0->saved_state_word;
        if (arg0->state.h.id_pair == 0x109) {
            birkin_g1_retreat_jump_exec(arg0, arg1, arg2);
            return;
        }
    }
    birkin_g1_die_counter_retreat((BirkinG1CounterRetreatActor *)arg0, arg1, arg2);
}

void birkin_g1_die_counter_retreat(BirkinG1CounterRetreatActor *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_state_word;
    extern s32 g_player_pos;
    extern void actor_turn_toward_xz(BirkinG1CounterRetreatActor *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(BirkinG1CounterRetreatActor *, s32, s32, s32);
    extern s32 actor_offset_within_xz_dist(MATRIX *, void *, u32, BirkinG1CounterVec3s *);

    extern void actor_apply_local_vel_xz(BirkinG1CounterRetreatActor *, s32);
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern u32 actor_same_facing_hemi(BirkinG1CounterRetreatActor *, void *);
    extern void actor_extract_anim_root_delta(BirkinG1CounterRetreatActor *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, BirkinG1CounterRetreatActor *);
    extern s32 skelanim_step_euler_keyframe(BirkinG1CounterRetreatActor *, s32, s32, s32);
    extern BirkinG1CounterGameState g_game_state;

    BirkinG1CounterVec3s sv1;
    BirkinG1CounterVec3s sv2;
    MATRIX mat;

    arg0->hp = 0;
    switch (arg0->state.b.step) {
    case G1_DIE_COUNTER_INIT:
        arg0->anim_cmd.w = ((0xA - (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF)) << 0x18) + 0x300;
        arg0->eyelid_state = 2;
        arg0->state.b.step = 1;
        arg0->eyelid_step = 0;
        arg0->invuln_timer |= 0x80;
        arg0->ai_flags |= 0x11;
        actor_set_defeated_flag(arg0);
        if (arg0->hit_zone < 3) {
            if (arg0->state.b.sub_routine == 9) {
                birkin_g1_spawn_grenade_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0x11) {
                birkin_g1_spawn_rocket_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0xA) {
                birkin_g1_spawn_fire_fx(arg0);
            }
            if (arg0->state.b.sub_routine == 0xB) {
                birkin_g1_spawn_acid_fx(arg0);
            }
        }
        if (arg0->state.b.sub_routine == 0xE) {
            birkin_g1_spawn_spark_fx((BirkinG1SparkFxActor *)arg0);
        }
        if ((u32)(arg0->state.b.sub_routine - 5) < 2U) {
            arg0->spray_state = 1;
        }
    case G1_DIE_COUNTER_FLINCH:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->anim_cmd.w = 0x11000700;
            arg0->state.b.step = 2;
            arg0->invuln_timer &= 0x7F;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case G1_DIE_COUNTER_ROAR:
        actor_turn_toward_xz(arg0, g_game_state.game_block.player_pos_x.w, g_game_state.game_block.player_pos_z.w, 0x10);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_apply_local_vel_xz(arg0, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->anim_cmd.w = 0x04210300;
            arg0->state.b.step = 3;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            arg0->swing_hit_flg = 0;
            sndmgr_queue_actor_sfx(3, arg0);
        }
        break;
    case G1_DIE_COUNTER_SWING:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->state.word = 0x01090000;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (arg0->anim_cmd.b.b1 == 0x2E && arg0->swing_hit_flg == 0) {
            arg0->anim_cmd.w = 0x08000300;
            arg0->swing_hit_flg = 1;
        }
        if (*arg0->anim_event_ptr & 0x30000) {
            s32 hit;
            actor_turn_toward_xz(arg0, g_game_state.game_block.player_pos_x.w, g_game_state.game_block.player_pos_z.w, 0x10);
            if (arg0->swing_hit_flg != 0) {
                if (actor_calc_turn_step_xz(arg0, g_game_state.game_block.player_pos_x.w, g_game_state.game_block.player_pos_z.w, 0x400) != 0) {
                    arg0->rot_y += 0x80;
                }
            }
            sv1.vx = 0x1F4;
            sv1.vy = 0x183;
            sv1.vz = 0;
            sv2.vx = 0x44C;
            sv2.vy = 0x183;
            sv2.vz = 0;
            birkin_g1_get_pipe_matrix(arg0, &mat);
            hit = 0;
            if (actor_offset_within_xz_dist(&mat, &g_player_pos, 0x384U, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mat, &g_player_pos, 0x384U, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 && g_game_state.game_block.player_invuln_flg == 0) {
                s32 ang = actor_atan2_xz(arg0->pos_x_lo, arg0->pos_z_lo, g_game_state.game_block.player_pos_x.h.lo, g_game_state.game_block.player_pos_z.h.lo);
                s16 dir = ang - 0x400;
                s32 diff = ((g_game_state.game_block.player_rot_y - dir) + 0x400) & 0xFFF;
                u8 back = diff < 0x800;
                if (arg0->swing_hit_flg != 0) {
                    back = diff >= 0x800;
                    dir = ang - 0xC00;
                }
                pl_apply_damage(0x1E, 1);
                g_player_state_word = ((back + 4) << 0x10) + 0x02000000;
                if (back == 0) {
                    g_game_state.game_block.player_rot_y = dir + 0x800;
                }
                g_game_state.game_block.player_grabber_actor = arg0;
                g_game_state.game_block.player_invuln_flg |= 0x80;
                g_game_state.game_block.player_grapple_anim_a = arg0->grapple_anim_a;
                g_game_state.game_block.player_grapple_anim_b = arg0->grapple_anim_b;
                sndmgr_queue_actor_sfx(6, arg0);
            }
        }
        break;
    }
}

void birkin_g1_event(void *arg0) {
    ((s32 (*)()) (&k_birkin_g1_event_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g1_stub_b(void) {

}

void birkin_g1_stub_c(void) {

}

void birkin_g1_player_grab_update(void *arg0) {
    ((s32 (*)()) (&k_birkin_g1_event_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g1_player_hit_knockback(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern BirkinG1PlayerHitGameState g_game_state;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case G1_PL_KNOCKBACK_INIT:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = (*(u8 *)((s8 *)arg0 + 5) << 0x18) + 0x300;
        g_game_state.event_flags |= 0x40;
        *(s8 *)((s8 *)arg0 + 0x25C) = 1;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        if (*(u8 *)((s8 *)arg0 + 5) == 0) {
            sndmgr_queue_sfx_3d(0x04000001, (s8 *)arg0 + 0x28);
        } else {
            sndmgr_queue_sfx_3d(0x04010001, (s8 *)arg0 + 0x28);
        }
    case G1_PL_KNOCKBACK_PLAY:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
            *(s8 *)((s8 *)arg0 + 0x25C) = 0;
            *(u8 *)((s8 *)arg0 + 0x26F) &= 0x7F;
            g_game_state.event_flags &= ~0x40;
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void birkin_g1_player_slam_slide(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern BirkinG1PlayerSlideGameState g_game_state;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case G1_PL_SLIDE_INIT: {
        s32 v = 1 | (s32)(((u32)arg0 << 1) & 1U);
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01060300;
        *(u8 *)((s8 *)arg0 + 6) = v;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0x320;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        g_game_state.event_flags |= 0x40;
        *(s8 *)((s8 *)arg0 + 0x25C) = v;
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
        sndmgr_queue_sfx_3d(0x04010001, (s8 *)arg0 + 0x28, v);
    }
    case G1_PL_SLIDE_FLY:
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        *(s16 *)((s8 *)arg0 + 0x1E0) -= 0x96;
        if (*(s16 *)((s8 *)arg0 + 0x1E0) < 0x12C) {
            *(s16 *)((s8 *)arg0 + 0x1E0) = 0x12C;
        }
        break;
    case G1_PL_SLIDE_LAND_INIT:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x02000300;
        *(u8 *)((s8 *)arg0 + 6) = 3;
    case G1_PL_SLIDE_LAND:
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        *(s16 *)((s8 *)arg0 + 0x1E0) -= 0x14;
        if (*(s16 *)((s8 *)arg0 + 0x1E0) < 0) {
            *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
        }
        break;
    case G1_PL_SLIDE_RECOVER:
        *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
        *(s8 *)((s8 *)arg0 + 0x25C) = 1;
        *(u8 *)((s8 *)arg0 + 0x26F) &= 0x7F;
        g_game_state.event_flags &= ~0x40;
        break;
    }
    actor_apply_local_vel_xz(arg0, 0x800);
}

void birkin_g1_player_death_update(void *arg0) {
    ((s32 (*)()) (&k_birkin_g1_pl_death_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g1_player_smash_death(BirkinG1PlayerDeathActor *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, s32);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(BirkinG1PlayerDeathActor *, s32, s32, s32);
    extern BirkinG1PlayerDeathGameState g_game_state;

    BirkinG1DeathBloodPart *p;

    switch (arg0->step) {
        case G1_PL_SMASH_DEATH_INIT:
            arg0->anim_cmd.word = 0x07000300;
            arg0->step = 1;
            g_game_state.event_flags |= 0x40;
            arg0->room_flags = 1;
            arg0->invuln_timer |= 0x80;
            g_game_state.player_hp_state = -1;
            esp_spawn_basic(0x21000, arg0->rot_y, arg0->parts[8].world_mtx_raw, 0);
            sndmgr_queue_sfx_3d(0x04020001, arg0->pos);
            pad_rumble_add_small(2, 0);
            pad_rumble_add_large(10, 250, 0);
            pad_rumble_add_ramp(30, 250, 80, 10);
            pad_rumble_add_small(2, 55);
            pad_rumble_add_small(3, 60);
            pad_rumble_add_small(3, 66);
            pad_rumble_add_small(8, 75);
            pad_rumble_add_large(30, 120, 45);
            pad_rumble_add_ramp(30, 120, 0, 75);
            pad_rumble_add_large(5, 250, 170);
            pad_rumble_add_ramp(60, 250, 0, 175);
        case G1_PL_SMASH_DEATH_PLAY:
            if (arg0->anim_cmd.bytes.b1 == 0x17) {
                sndmgr_queue_sfx_3d(0x04030001, arg0->pos);
            }
            if (arg0->anim_cmd.bytes.b1 < 10) {
                p = &arg0->parts[0];
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | 0x1000, arg0->rot_y, p->world_mtx_raw, 0);
                p = &arg0->parts[0];
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | 0x1000, arg0->rot_y, p[8].world_mtx_raw, 0);
            }
            if (arg0->anim_cmd.bytes.b1 == 5) {
                p = &arg0->parts[8];
                p->flags |= 0x80;
                p->blood_delay = 0x40;
                p->blood_color = 0x202030;
                p = &arg0->parts[0];
                p->blood_delay = 0x80;
                p->blood_color = 0x101030;
                p->flags |= 0x80;
            }
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
                arg0->step = 2;
                arg0->flags |= 2;
            }
            break;
        case G1_PL_SMASH_DEATH_DONE:
            break;
    }
}

void birkin_g1_update_eyeball_uv(s32 arg0, s32 arg1) {
    extern BirkinG1EyeAllPolyIds k_birkin_g1_eye_poly_ids;
    extern BirkinG1S16Split g_birkin_g1_eye_uv_vel_x;
    extern BirkinG1S16Split g_birkin_g1_eye_uv_vel_y;
    extern s16 g_birkin_g1_eye_uv_acc_x;
    extern s16 g_birkin_g1_eye_uv_acc_y;

    s16 old_x = g_birkin_g1_eye_uv_acc_x;
    s16 old_y = g_birkin_g1_eye_uv_acc_y;
    BirkinG1EyeUvPolyIds c7 = k_birkin_g1_eye_uv_poly_ids;
    BirkinG1EyeAllPolyIds c15 = k_birkin_g1_eye_poly_ids;
    s32 v;
    s16 dx, dy;

    if (g_birkin_g1_eye_uv_x > g_birkin_g1_eye_uv_target_x) {
        g_birkin_g1_eye_uv_acc_x = -1;
    }
    if (g_birkin_g1_eye_uv_x < g_birkin_g1_eye_uv_target_x) {
        g_birkin_g1_eye_uv_acc_x = 1;
    }
    if (g_birkin_g1_eye_uv_y > g_birkin_g1_eye_uv_target_y) {
        g_birkin_g1_eye_uv_acc_y = -1;
    }
    if (g_birkin_g1_eye_uv_y < g_birkin_g1_eye_uv_target_y) {
        g_birkin_g1_eye_uv_acc_y = 1;
    }
    if (-g_birkin_g1_eye_uv_acc_x == old_x) {
        g_birkin_g1_eye_uv_vel_x.s = (g_birkin_g1_eye_uv_vel_x.s * 2) / 3;
    }
    if (-g_birkin_g1_eye_uv_acc_y == old_y) {
        g_birkin_g1_eye_uv_vel_y.s = (g_birkin_g1_eye_uv_vel_y.s * 2) / 3;
    }
    if (g_birkin_g1_eye_uv_x == g_birkin_g1_eye_uv_target_x) {
        v = g_birkin_g1_eye_uv_vel_x.s;
        if (v < 0) v = -v;
        if (v < 3) {
            g_birkin_g1_eye_uv_x = g_birkin_g1_eye_uv_target_x;
            g_birkin_g1_eye_uv_acc_x = 0;
            g_birkin_g1_eye_uv_vel_x.s = 0;
        }
    }
    if (g_birkin_g1_eye_uv_y == g_birkin_g1_eye_uv_target_y) {
        v = g_birkin_g1_eye_uv_vel_y.s;
        if (v < 0) v = -v;
        if (v < 3) {
            g_birkin_g1_eye_uv_y = g_birkin_g1_eye_uv_target_y;
            g_birkin_g1_eye_uv_acc_y = 0;
            g_birkin_g1_eye_uv_vel_y.s = 0;
        }
    }
    old_x = g_birkin_g1_eye_uv_x;
    old_y = g_birkin_g1_eye_uv_y;
    g_birkin_g1_eye_uv_vel_x.s += g_birkin_g1_eye_uv_acc_x;
    g_birkin_g1_eye_uv_vel_y.s += g_birkin_g1_eye_uv_acc_y;
    g_birkin_g1_eye_uv_x += g_birkin_g1_eye_uv_vel_x.b.lo;
    g_birkin_g1_eye_uv_y += g_birkin_g1_eye_uv_vel_y.b.lo;
    if (g_birkin_g1_eye_uv_x > 20) {
        g_birkin_g1_eye_uv_x = 20;
    }
    if (g_birkin_g1_eye_uv_x < -17) {
        g_birkin_g1_eye_uv_x = -17;
    }
    if (g_birkin_g1_eye_uv_y > 20) {
        g_birkin_g1_eye_uv_y = 20;
    }
    if (g_birkin_g1_eye_uv_y < -17) {
        g_birkin_g1_eye_uv_y = -17;
    }
    dx = g_birkin_g1_eye_uv_x - old_x;
    dy = g_birkin_g1_eye_uv_y - old_y;
    actor_scroll_part_tex_uv(arg1, dy, dx, g_em_eyeball_tex_slot);
}

void birkin_g1_step_face_anim(void *arg0, s32 arg1, s32 arg2) {
    BirkinG1FacePolyGrpA sp0 = k_birkin_g1_face_poly_grp_a;
    BirkinG1FacePolyGrpB sp8 = k_birkin_g1_face_poly_grp_b;
    BirkinG1FacePolyGrpC sp10 = k_birkin_g1_face_poly_grp_c;
    u8 temp_a2;
    u8 temp_v1;
    u8 *var_v0;

    var_v0 = (u8 *)(((*(u8 *)((s8 *)(arg0) + (0x2C1))) * 2) + arg2);
    temp_a2 = var_v0[0];
    if (temp_a2 != 0xFF) {
        temp_v1 = var_v0[1];
        if (temp_v1 == 0xFF) {
            (*(u8 *)((s8 *)(arg0) + (0x2C0))) = 0U;
            (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0U;
            return;
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x2C0))) != 0) {
            (*(u8 *)((s8 *)(arg0) + (0x2C0))) -= 1;
            return;
        }
        (*(u8 *)((s8 *)(arg0) + (0x2C0))) = temp_v1;
        (*(u8 *)((s8 *)(arg0) + (0x2C2))) = temp_a2;
        (*(u8 *)((s8 *)(arg0) + (0x2C1))) += 1;
    }
}

void birkin_g1_update_eyelid_morph(void *arg0, void *arg1) {
    k_birkin_g1_eyelid_morph_tbl[(*(u8 *)((s8 *)(arg0) + (0x2BC)))](arg0);
}

void birkin_g1_eyelid_idle(void) {

}

void birkin_g1_eyelid_blink(void *arg0, void *arg1) {
    extern s32 actor_rand_u8(void);
    extern s32 morph_anim_eval_part_and_bones();

    void *p;

    switch (*(u8 *)((s8 *)arg0 + 0x2BD)) {
    case G1_EYELID_BLINK_CLOSE:
        *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) += 0x400;
        if (*(s16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) >= 0x1001) {
            *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) = 0x1000;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 1;
            *(u16 *)((s8 *)arg0 + 0x2BE) = 0;
            g_birkin_g1_eye_uv_target_y = 0xE - ((u32)(actor_rand_u8() & 0xFF) % 28U);
            g_birkin_g1_eye_uv_target_x = 0xE - ((u32)(actor_rand_u8() & 0xFF) % 28U);
        }
        break;
    case G1_EYELID_BLINK_OPEN:
        p = *(void **)((s8 *)arg1 + 0x120);
        *(u16 *)((s8 *)p + 0x10) -= *(u16 *)((s8 *)arg0 + 0x2BE);
        *(u16 *)((s8 *)arg0 + 0x2BE) += 0x64;
        if (*(s16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) < 0) {
            *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) = 0;
            *(s8 *)((s8 *)arg0 + 0x2BC) = 0;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 0;
            g_birkin_g1_eye_uv_target_y = 0;
            g_birkin_g1_eye_uv_target_x = 0;
        }
        break;
    }
    morph_anim_eval_part_and_bones(arg0, arg1);
}

void birkin_g1_eyelid_twitch(void *arg0, void *arg1) {
    extern s32 actor_rand_u8(void);
    extern s32 morph_anim_eval_part_and_bones();

    void *p;

    switch (*(u8 *)((s8 *)arg0 + 0x2BD)) {
    case G1_EYELID_TWITCH_CLOSE:
        *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) += 0x400;
        if (*(s16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) >= 0xC01) {
            *(u16 *)(*(s8 **)((s8 *)arg1 + 0x120) + 0x10) = 0xC00;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 1;
            *(u16 *)((s8 *)arg0 + 0x2BE) = 0;
            *(u8 *)((s8 *)arg0 + 0x2BB) = 3;
        }
        break;
    case G1_EYELID_TWITCH_OPEN:
        p = *(void **)((s8 *)arg1 + 0x120);
        *(u16 *)((s8 *)p + 0x10) -= 0x1F4;
        *(u16 *)((s8 *)arg0 + 0x2BE) += 0x64;
        if (--(*(s8 *)((s8 *)arg0 + 0x2BB)) == -1) {
            *(u8 *)((s8 *)arg0 + 0x2BB) = 3;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 2;
        }
        break;
    case G1_EYELID_TWITCH_SHUT:
        p = *(void **)((s8 *)arg1 + 0x120);
        *(u16 *)((s8 *)p + 0x10) += 0x1F4;
        *(u16 *)((s8 *)arg0 + 0x2BE) -= 0x64;
        if (--(*(s8 *)((s8 *)arg0 + 0x2BB)) == -1) {
            *(u8 *)((s8 *)arg0 + 0x2BB) = 3;
            *(u8 *)((s8 *)arg0 + 0x2BD) = 1;
        }
        break;
    }
    g_birkin_g1_eye_uv_target_y = 0xE - ((u32)(actor_rand_u8() & 0xFF) % 28U);
    g_birkin_g1_eye_uv_target_x = 0xE - ((u32)(actor_rand_u8() & 0xFF) % 28U);
    morph_anim_eval_part_and_bones(arg0, arg1);
}

s32 birkin_g1_pulse_organ_morph(void *arg0, void *arg1) {
    extern s32 morph_anim_eval_part_and_bones();

    switch (*(u8 *)((u8 *)arg0 + 5)) {
    case G1_ORGAN_PULSE_INIT:
        *(s16 *)((u8 *)arg0 + 0x1F4) = 0x200;
        *(u8 *)((u8 *)arg0 + 5) = 1;
    case G1_ORGAN_PULSE_EXPAND:
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0xC) -= *(u16 *)((u8 *)arg0 + 0x1F4);
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) += *(u16 *)((u8 *)arg0 + 0x1F4);
        if (*(s16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) > 0x624) {
            *(s16 *)((u8 *)arg0 + 0x1F4) -= 0x40;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) < 0xC0) {
                *(u8 *)((u8 *)arg0 + 5) = 2;
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0xC0;
            }
        } else {
            *(s16 *)((u8 *)arg0 + 0x1F4) += 0x40;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) > 0x180) {
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0x180;
            }
        }
        break;
    case G1_ORGAN_PULSE_CONTRACT:
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0xC) += *(u16 *)((u8 *)arg0 + 0x1F4);
        *(u16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) -= *(u16 *)((u8 *)arg0 + 0x1F4);
        if (*(s16 *)(*(u8 **)((u8 *)arg1 + 0x120) + 0x10) < 0x200) {
            *(s16 *)((u8 *)arg0 + 0x1F4) -= 0x30;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) < 0x90) {
                *(u8 *)((u8 *)arg0 + 5) = 1;
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0x100;
            }
        } else {
            *(s16 *)((u8 *)arg0 + 0x1F4) += 0x30;
            if (*(s16 *)((u8 *)arg0 + 0x1F4) > 0x100) {
                *(s16 *)((u8 *)arg0 + 0x1F4) = 0x100;
            }
        }
        break;
    }
    return morph_anim_eval_part_and_bones(arg0, arg1);
}

void birkin_g1_get_pipe_matrix(void *arg0, s32 arg1) {
    extern s32 gte_rot_matrix_yxz();

    s32 temp_s1;
    s32 temp_s2;

    temp_s1 = (unsigned char *)(arg0) + 0x14;
    temp_s2 = (*(s32 *)((s8 *)(arg0) + (0x234)));
    gte_rot_matrix_yxz((unsigned char *)(arg0) + 0x64, temp_s1);
    gte_comp_matrix_asm(temp_s1, temp_s2 + 8, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x180, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x2F8, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x5E8, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x760, arg1);
    gte_comp_matrix_asm(arg1, temp_s2 + 0x8D8, arg1);
}
