/* enemies/em_birkin_g1.c (2 TUs, profile=gcc281_o2_asn64) */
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
    union {
        u32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x1D8];
    s16 vel_x;
    u8 pad1E2[6];
    union {
        u32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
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
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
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
    u8 pad_00[0xC];
    union {
        u16 u;
        s16 s;
    } weight_a;
    u16 pad_0E;
    union {
        u16 u;
        s16 s;
    } weight_b;
} BirkinG1MorphWeights;

typedef struct {
    s32 flags;
    u8 pad04[4];
    u8 local_mtx[0x30];
    u8 world_mtx[0xE8];
    BirkinG1MorphWeights *morph;
    u8 pad124[0x54];
} BirkinG1Part;

typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0xC];
    u8 local_mtx[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0x140];
    u16 attr_flags;
    u8 pad1AC[0x34];
    union {
        s16 s;
        u16 u;
    } vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_cmd;
    u8 pad1EC[8];
    union {
        s16 s;
        u16 u;
    } phase_timer;
    u8 pad1F6[0x10];
    s8 swing_mode;
    s8 swing_hit_flg;
    u8 pad208[0x24];
    s32 scene_anim_a;
    s32 scene_anim_b;
    BirkinG1Part *parts;
    u8 pad238[0x24];
    s8 room_flags;
    u8 pad25D[3];
    s16 nav_target_x;
    s16 nav_target_z;
    u8 pad264[0xB];
    u8 invuln_timer;
    u16 script_flags;
    u8 pad272[0x42];
    u8 flinch_decay_timer;
    u8 flinch_accum;
    s8 attack_cooldown;
    u8 pad2B7;
    u16 ai_flags;
    s8 pulse_phase;
    s8 eyelid_counter;
    u8 eyelid_state;
    u8 eyelid_step;
    u16 eyelid_speed;
    u8 face_anim_timer;
    u8 face_anim_idx;
    u8 face_anim_pose;
} BirkinG1Work;

typedef struct {
    u8 pose;
    u8 duration;
} BirkinG1FaceAnimKey;

typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    BirkinG1Part *parts;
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
void birkin_g1_update_embryo_organ(BirkinG1Work *actor, void *part);
void birkin_g1_damage_flinch(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data);
void birkin_g1_spawn_fire_fx(BirkinG1Work *actor);
void birkin_g1_spawn_acid_fx(BirkinG1Work *actor);
void birkin_g1_spawn_grenade_fx(BirkinG1Work *actor);
void birkin_g1_spawn_rocket_fx(BirkinG1Work *actor);
void birkin_g1_spawn_spark_fx(BirkinG1SparkFxActor *actor);
void birkin_g1_update_blood_spray(BirkinG1Actor *actor);
void birkin_g1_die_counter_retreat(BirkinG1CounterRetreatActor *actor, s32 anim_hdr, s32 anim_data);
void birkin_g1_player_grab_update(BirkinG1Work *actor);
void birkin_g1_player_death_update(BirkinG1Work *actor);
void birkin_g1_update_eyeball_uv(s32 actor, s32 eye_part);
void birkin_g1_step_face_anim(BirkinG1Work *actor, s32 head_part, BirkinG1FaceAnimKey *anim_keys);
void birkin_g1_update_eyelid_morph(BirkinG1Work *actor, void *eye_part);
s32 birkin_g1_pulse_organ_morph(BirkinG1Work *actor, BirkinG1Part *organ_part);
void birkin_g1_get_pipe_matrix(BirkinG1Work *actor, s32 out_mtx);

extern u16 k_birkin_g1_retreat_yaw_room_a[];

typedef s32 (*BirkinG1VoidFn)(void);
typedef s32 (*BirkinG1ThinkFn)(void *);
typedef s32 (*BirkinG1ExecFn)(void *, s32, s32);
typedef void (*BirkinG1AltThinkFn)(BirkinG1AltMoveActor *);
typedef void (*BirkinG1AltExecFn)(BirkinG1AltMoveActor *, s32, s32);

extern u8 g_game_state[];
extern VECTOR g_player_pos;
extern u32 g_player_state_word;
extern s16 g_birkin_g1_eye_uv_acc_x;
extern s16 g_birkin_g1_eye_uv_acc_y;
extern BirkinG1S16Split g_birkin_g1_eye_uv_vel_x;
extern BirkinG1S16Split g_birkin_g1_eye_uv_vel_y;
extern u8 k_birkin_g1_eye_poly_ids[];
extern BirkinG1Pos2s k_birkin_g1_retreat_pts_room_a[];
extern BirkinG1Pos2s k_birkin_g1_retreat_pts_room_b[];

extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern s32 actor_offset_within_xz_dist(void *, void *, u32, void *);
extern u32 actor_rand_u8(void);
extern u32 actor_same_facing_hemi(void *, void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void esp_spawn_basic(u32, s32, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void morph_anim_eval_bones_only(void *, void *);
extern s32 morph_anim_eval_part_and_bones(void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern s32 sndmgr_queue_sfx_3d();

void birkin_g1_update(BirkinG1UpdateActor *actor) {
    s32 pad[2];
    VECTOR route_target;
    s16 head_yaw_ofs;
    BirkinG1HeadPart *p;

    route_target = g_player_pos;
    if (actor->ai_flags & 8) {
        if (((BirkinG1UpdateGameState *)g_game_state)->room_no != 3) {
            route_target.vx = k_birkin_g1_retreat_pts_room_a[actor->retreat_pt_idx & 0xF].x;
            route_target.vz = k_birkin_g1_retreat_pts_room_a[actor->retreat_pt_idx & 0xF].z;
        } else {
            route_target.vx = k_birkin_g1_retreat_pts_room_b[actor->retreat_pt_idx & 0xF].x;
            route_target.vz = k_birkin_g1_retreat_pts_room_b[actor->retreat_pt_idx & 0xF].z;
        }
    }
    blk_path_update_enemy_route(actor, &route_target, 0, 0);
    if (!(((BirkinG1UpdateGameState *)g_game_state)->game_status_flg & 0x20000000)) {
        if (actor->invuln_timer & 0x7F) {
            actor->invuln_timer--;
        }
        if (actor->ai_flags & 2) {
            actor->flinch_decay_timer--;
            if (actor->flinch_decay_timer == 0xFF) {
                if (actor->flinch_accum != 0) {
                    actor->flinch_accum--;
                }
                actor->flinch_decay_timer = 15;
                if (actor->flinch_accum == 0) {
                    actor->ai_flags &= ~2;
                }
            }
        }
        if (actor->ai_flags & 4) {
            actor->ai_flags |= 1;
        }
        if (actor->attack_cooldown != 0) {
            actor->attack_cooldown--;
        }
        if (actor->fire_fx_cooldown != 0) {
            actor->fire_fx_cooldown--;
        }
        actor->pulse_phase = (actor->pulse_phase + 1) & 0x3F;
        k_birkin_g1_main_state_tbl[actor->state_word](actor, actor->anim_ptr_a, actor->anim_ptr_b);
        birkin_g1_update_blood_spray((BirkinG1Actor *)actor);
        actor->target_actor = &g_player_actor;
        ik_calc_head_yaw_offset(actor, actor->rot_y, &head_yaw_ofs);
        head_yaw_ofs &= 0xFFF;
        if (head_yaw_ofs > 0x800) {
            head_yaw_ofs -= 0xFFF;
        }
        p = &actor->parts[3];
        p->rot_y += head_yaw_ofs;
        gte_rot_matrix_yxz(p->rot_raw, p->local_mtx_raw);
        p->rot_y -= head_yaw_ofs;
        birkin_g1_update_eyeball_uv(actor, &actor->parts[4]);
        birkin_g1_update_eyelid_morph(actor, &actor->parts[4]);
        if (!(actor->ai_flags & 0x40)) {
            actor_trigger_anim_sfx(actor);
        }
        col_resolve_actor_all(actor);
        col_check_actor_bg(actor, 0x400);
    }
}

void birkin_g1_unused_stub(void) {
}

void birkin_g1_init(BirkinG1InitActor *actor, s32 anim_hdr, s32 anim_data) {
    s32 pad_sp[2];
    BirkinG1EyePolyIds arr = *(BirkinG1EyePolyIds *)k_birkin_g1_eye_poly_ids;
    BirkinG1InitPart *p;
    BirkinG1InitPart *p2;
    s32 i;
    s32 tmp32;

    actor->state.w = 0x01000000;
    actor->ofs_z = 0;
    actor->ofs_y = 0;
    actor->ofs_x = 0;
    actor->invuln_timer = 0;
    actor->hp = 500;
    if (((BirkinG1InitGameState *)g_game_state)->difficulty_flg & 0x20) {
        actor->hp = 400;
    }
    actor->neck_bone_a = -0x7E;
    actor->neck_bone_b = -0x7E;
    actor->neck_bone_c = -0x7E;
    actor->head_part_idx = 3;
    actor->room_flags = 0;

    p = &actor->parts[3];
    p->col_ofs_y = 0x20;
    p->col_w = 0x20;
    p->col_d = 0x264;
    p->col_h = 0x138;
    p->col_ofs_x = 0;
    p->col_ofs_z = 0;

    actor->flinch_decay_timer = 0;
    actor->flinch_accum = 0;
    actor->attack_cooldown = 0;
    actor->pulse_phase = 0;
    actor->eyelid_state = 0;
    actor->eyelid_step = 0;
    actor->spray_state = 0;
    actor->fire_fx_cooldown = 0;

    g_birkin_g1_eye_uv_x = 0;
    g_birkin_g1_eye_uv_y = 0;
    g_birkin_g1_eye_uv_vel_x.s = 0;
    g_birkin_g1_eye_uv_vel_y.s = 0;
    g_birkin_g1_eye_uv_acc_x = 0;
    g_birkin_g1_eye_uv_acc_y = 0;
    g_birkin_g1_eye_uv_target_x = 0;
    g_birkin_g1_eye_uv_target_y = 0;

    actor->col_ofs_y = -1500;
    actor->ai_flags = 0;
    actor->active_flg = 1;
    actor->col_ofs_x = 0;
    actor->col_ofs_z = 0;
    actor->col_w = 800;
    actor->col_h = 1500;
    actor->col_d = 800;
    actor->col_rad_x = 800;
    actor->col_rad_z = 800;
    actor->attack_power = 500;
    actor->anim_cmd = 0;
    actor->flags |= 0x0C000000;
    skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
    shadow_alloc_slot(&actor->shadow_slot, 0, 0x02BC0320, 0, &actor->parts[0].world_x);
    ((BirkinG1InitGameState *)g_game_state)->em_pl_grab_tbl[actor->actor_id - 0x10] = (void *)birkin_g1_player_grab_update;
    ((BirkinG1InitGameState *)g_game_state)->em_pl_death_tbl[actor->actor_id - 0x10] = (void *)birkin_g1_player_death_update;

    actor->flags |= 4;
    actor->parts[16].flags |= 0x4000;

    {
        BirkinG1InitPart *base = actor->parts;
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
    actor->parts[18].flags = 0;

    if ((actor->attr_flags & 0xFFF) == 1) {
        actor->state.b.b1 = 1;
        return;
    }
    if ((actor->attr_flags & 0xFFF) == 3) {
        actor->state.b.b1 = 0xC;
        actor->attr_flags &= 0xF000;
        return;
    }

    actor->state.b.b1 = 0xA;
    actor->scale_y_base = 0xEB8;
    actor->attr_flags |= 0x4000;

    p = &actor->parts[1];
    p->morph->weight_a = 0x1000;
    morph_anim_eval_part_and_bones(actor, p);

    p = &actor->parts[2];
    p->morph->weight_a = 0x1000;
    morph_anim_eval_part_and_bones(actor, p);

    p = &actor->parts[4];
    p->morph->weight_a = 0x1000;
    p->morph->weight_b = 0;
    morph_anim_eval_part_and_bones(actor, p);
    morph_anim_eval_bones_only(actor, p);

    p = &actor->parts[5];
    p->morph->weight_a = 0x1000;
    morph_anim_eval_part_and_bones(actor, p);

    p = actor->parts;
    i = 16;
    do {
        p->flags |= 0x400;
        p->scale_x = 0xC28;
        p->scale_y = 0xEB8;
        p->scale_z = 0xC28;
        p++;
    } while (--i);

    actor->parts[1].flags &= ~0x400;
    actor->parts[2].flags &= ~0x400;
    actor->parts[4].flags &= ~0x400;
    actor->parts[5].flags &= ~0x400;
    actor->parts[6].flags &= ~0x400;

    p = &actor->parts[16];
    p->flags |= 0x4000;
    p2 = &actor->parts[6];

    tmp32 = p->mesh_ptr_0; p->mesh_ptr_0 = p2->mesh_ptr_0; p2->mesh_ptr_0 = tmp32;
    tmp32 = p->mesh_ptr_1; p->mesh_ptr_1 = p2->mesh_ptr_1; p2->mesh_ptr_1 = tmp32;
    tmp32 = p->mesh_ptr_2; p->mesh_ptr_2 = p2->mesh_ptr_2; p2->mesh_ptr_2 = tmp32;
    tmp32 = p->mesh_ptr_3; p->mesh_ptr_3 = p2->mesh_ptr_3; p2->mesh_ptr_3 = tmp32;
    tmp32 = p->vtx_cnt; p->vtx_cnt = p2->vtx_cnt; p2->vtx_cnt = tmp32;
    tmp32 = p->nrm_cnt; p->nrm_cnt = p2->nrm_cnt; p2->nrm_cnt = tmp32;
    tmp32 = p->prim_ptr_b; p->prim_ptr_b = p2->prim_ptr_b; p2->prim_ptr_b = tmp32;
    tmp32 = p->prim_ptr_a; p->prim_ptr_a = p2->prim_ptr_a; p2->prim_ptr_a = tmp32;

    if (((BirkinG1InitGameState *)g_game_state)->host_actor->flags != 0) {
        BirkinG1InitPart *base = ((BirkinG1InitGameState *)g_game_state)->host_actor->parts;
        p = &actor->parts[18];
        p2 = &base[8];
        p->parent_mtx_ptr = base[8].world_mtx_raw;
        p->local_tx = 0xEB;
        p->parent_part = p2;
        p->local_ty = -0xB7;
        p->local_tz = 0;
        if (((BirkinG1InitGameState *)g_game_state)->host_actor->actor_id == 0x44) {
            p->local_tx = 0xF6;
            p->local_ty = -0xFB;
            p->local_tz = 0;
        }
    }

    if ((actor->attr_flags & 0xFFF) == 2) {
        p = &actor->parts[17];
        p->flags = 1;
        actor->state.b.b1 = 0xB;
        p->flags |= 0x400;
        p->scale_x = 0x1000;
        p->scale_y = 0x1000;
        p->scale_z = 0;

        p = &actor->parts[18];
        p->flags = 0x4401;
        p->scale_x = 0x1000;
        p->scale_y = 0x1000;
        p->scale_z = 0x1000;
        actor->swing_hit_flg = 0;
        p->morph->weight_a = 0;
        p->morph->weight_b = 0x1000;
        actor->anim_cmd = 0x14000000;
        actor->attr_flags |= 0x4000;
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
    }

    if ((actor->attr_flags & 0xFFF) == 5) {
        p = &actor->parts[18];
        p->parent_mtx_ptr = actor->parts[0].world_mtx_raw;
        p->parent_part = actor->parts;
        p->flags = 1;
        p->morph->weight_a = 0x1000;
        p->morph->weight_b = 0;
        morph_anim_eval_part_and_bones(actor, p);
        p->local_tx = 0;
        p->local_ty = 0;
        p->local_tz = 0;
        actor->state.b.b1 = 0;
        actor->flags |= 0xA;
        actor->shadow_slot->flags = 0;
        p = actor->parts;
        i = 16;
        do {
            p->flags |= 0x4000;
            p++;
        } while (--i);
    }

    if ((actor->attr_flags & 0xFFF) == 4) {
        actor->state.b.b1 = 0xD;
        actor->attr_flags &= 0xF000;
    }
}

void birkin_g1_move(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    ((BirkinG1VoidFn) (&k_birkin_g1_move_mode_tbl)[actor->attr_flags & 0x3F])();
}

void birkin_g1_move_normal(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    ((BirkinG1ThinkFn) (&k_birkin_g1_move_think_tbl)[actor->state.b.b1])(actor);
    ((BirkinG1ExecFn) (&k_birkin_g1_move_exec_tbl)[actor->state.b.b1])(actor, anim_hdr, anim_data);
}

static __inline__ void barrier_cse(BirkinG1AltMoveActor *actor, s32 cond, s32 live) {
    s32 a = 0;
    s32 b = 0;
    if (cond != 0 && live != 0) a = 1;
    if (a != 0 && live != 0) b = 1;
    if (b != 0 && live != 0) actor->sub_routine = 1;
}

void birkin_g1_move_alt(BirkinG1AltMoveActor *actor, s32 anim_hdr, s32 anim_data) {
    ((BirkinG1AltThinkFn)((BirkinG1AltExecFn *)k_birkin_g1_retreat_yaw_room_a)[actor->sub_routine])(actor);
    barrier_cse(actor, 0, (s32)actor);
    ((BirkinG1AltExecFn *)k_birkin_g1_retreat_yaw_room_a)[actor->sub_routine](actor, anim_hdr, anim_data);
}

void birkin_g1_move_heart_pulse(BirkinG1Work *actor) {
    birkin_g1_pulse_organ_morph(actor, &actor->parts[18]);
}

void birkin_g1_idle_think(void *actor) {
    actor_calc_turn_step_xz(actor, ((BirkinG1IdleGameState *)g_game_state)->player_pos_x, ((BirkinG1IdleGameState *)g_game_state)->player_pos_z, 0x400);
    actor_calc_turn_step_xz(actor, ((BirkinG1IdleGameState *)g_game_state)->player_pos_x, ((BirkinG1IdleGameState *)g_game_state)->player_pos_z, 0x320);
}

void birkin_g1_idle_exec(BirkinG1IdleActor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1IdlePart *p;
    s32 i;

    switch (actor->step) {
        case G1_IDLE_INIT:
            actor->anim_cmd = 0x1F00;
            actor->step = 1;
            actor->swing_hit_flg = 1;
            actor->swing_mode = 1;
            actor->room_flags &= 0xFD;
        case G1_IDLE_PULSE:
            skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
            p = actor->parts;
            i = 16;
            do {
                i--;
                p->scale_x += actor->swing_hit_flg * 35;
                p->scale_y += actor->swing_hit_flg * 35;
                p->scale_z += actor->swing_hit_flg * 35;
                p++;
            } while (i != 0);
            actor->scale_y_base += actor->swing_hit_flg * 16;

            p = &actor->parts[1];
            p->morph->weight_a -= actor->swing_hit_flg * 200;
            morph_anim_eval_part_and_bones(actor, p);

            p = &actor->parts[2];
            p->morph->weight_a -= actor->swing_hit_flg * 200;
            morph_anim_eval_part_and_bones(actor, p);

            p = &actor->parts[5];
            p->morph->weight_a -= actor->swing_hit_flg * 200;
            morph_anim_eval_part_and_bones(actor, p);

            p = &actor->parts[4];
            p->morph->weight_a -= actor->swing_hit_flg * 200;
            p->morph->weight_b += actor->swing_hit_flg * 200;
            if (p->morph->weight_a < 0) {
                actor->swing_hit_flg *= -1;
            }
            if (p->morph->weight_a > 0x1000) {
                actor->swing_hit_flg *= -1;
            }
            morph_anim_eval_part_and_bones(actor, p);
            morph_anim_eval_bones_only(actor, p);

            p = &actor->parts[1];
            p->morph->weight_a -= actor->swing_hit_flg * 200;
            morph_anim_eval_part_and_bones(actor, p);
            break;
    }
}

void birkin_g1_walk_think(BirkinG1WalkThinkActor *actor) {
    s32 pad[14];
    u32 dist;
    s16 r1, r2;

    dist = actor->dist_to_player;
    actor_calc_turn_step_xz(actor, ((BirkinG1WalkThinkGameState *)g_game_state)->player_pos_x, ((BirkinG1WalkThinkGameState *)g_game_state)->player_pos_z, 0x5F4);
    r1 = actor_calc_turn_step_xz(actor, ((BirkinG1WalkThinkGameState *)g_game_state)->player_pos_x, ((BirkinG1WalkThinkGameState *)g_game_state)->player_pos_z, 0x270);
    r2 = actor_calc_turn_step_xz(actor, ((BirkinG1WalkThinkGameState *)g_game_state)->player_pos_x, ((BirkinG1WalkThinkGameState *)g_game_state)->player_pos_z, 0x338);

    if (r2 == 0 && dist < 0x5DCU) {
        actor->state_word = 0x01050000;
        if (actor->attack_cooldown < 10 && (actor_rand_u8() & 1)) {
            actor->state_word = 0x01030000;
        }
    }

    if (actor->attack_cooldown == 0 &&((BirkinG1WalkThinkGameState *)g_game_state)->player_invuln_flg == 0) {
        if (r2 == 0 && dist < 0xBB8U && dist > 0x708U) {
            actor->state_word = 0x01020000;
            if ((actor->ai_flags & 1) && (actor_rand_u8() & 3)) {
                actor->state_word = 0x01070000;
            }
            if (actor->ai_flags & 0x20) {
                actor->state_word = 0x01070000;
            }
        }
        if (r1 == 0 && dist < 0x9C4U && dist > 0x708U && !(actor_rand_u8() & 3)) {
            actor->state_word = 0x01070000;
        }
        if (r2 == 0 && dist < 0x708U) {
            actor->state_word = 0x01030000;
        }
    }

    if (((BirkinG1WalkThinkGameState *)g_game_state)->player_invuln_flg != 0 && dist < 0xBB8U) {
        actor->state_word = 0x01040000;
    }
}

void birkin_g1_walk_exec(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    u8 step;

    step = actor->state.b.b2;
    switch (step) {
    case G1_WALK_INIT:
        actor->anim_cmd.w = 0x01001F00;
        if (actor->ai_flags & 1) {
            actor->anim_cmd.w = 0x0C001F00;
        }
        actor->state.b.b2 = 1U;
    case G1_WALK_LOOP:
        actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, 0x10);
        if (actor_calc_turn_step_xz(actor, actor->nav_target_x, actor->nav_target_z, 0x338) != 0) {
            actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, 0x20);
        }
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (actor->anim_cmd.b.b2 >= 0x10U) {
            actor->vel_x.s >>= 1;
        }
        if (geom2d_point_in_quad(&actor->pos_x, ((BirkinG1WalkExecGameState *)g_game_state)->walk_quad_ptr) == 0) {
            actor->vel_x.u += 0x28;
        }
        if ((skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80) != 0) && !(actor_rand_u8() & 3)) {
            sndmgr_queue_actor_sfx(7, actor);
        }
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void birkin_g1_pipe_swing_think(void) {
}

void birkin_g1_pipe_swing_exec(BirkinG1PipeSwingActor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1SwingVec3s sv0;
    BirkinG1SwingVec3s sv1;
    MATRIX mat;
    u8 lim[2] = { 0x1E, 0x14 };
    BirkinG1PipeSwingTable tbl;

    tbl = k_birkin_g1_pipe_swing_tbl;
    switch (actor->state.b.b2) {
    case G1_SWING_INIT:
        {
            BirkinG1PipeSwingEntry *e = &tbl.e[actor->ai_flags & 1];
            s32 hi = e->start_frame << 16;
            s32 lo = (e->anim_blend << 8) + 0x04000000;
            actor->anim_cmd.w = hi + lo;
        }
        if (actor->ai_flags & 1) {
            sndmgr_queue_actor_sfx(3, actor);
        }
        actor->state.b.b2 = 1;
        actor->swing_mode = 0;
        if (actor->state.b.b1 == 7) {
            s32 idx = (actor->ai_flags & 1) + 2;
            s32 hi = tbl.e[idx].start_frame << 16;
            s32 lo = (tbl.e[idx].anim_blend << 8) + 0x0B000000;
            actor->swing_mode = 1;
            actor->ai_flags &= 0xFFDF;
            actor->anim_cmd.w = hi + lo;
        }
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        actor->swing_hit_flg = 0;
        actor->sub_timer = 0;
    case G1_SWING_EXEC:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (actor->anim_cmd.b.b2 != 0) {
            actor->vel_x >>= 1;
            actor->vel_z >>= 1;
        }
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, tbl.e[actor->ai_flags & 1].anim_speed) != 0) {
            actor->state.w = 0x01010000;
            actor->attack_cooldown = (actor->sub_timer & 0xFF) + 0x1E;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim_cmd.b.b1 >= 6 && actor->anim_cmd.b.b1 < lim[actor->swing_mode] && actor->swing_hit_flg == 0) {
            actor_turn_toward_xz(actor, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_z.w, 0x20);
            if (actor->dist_to_player >= 0xED9U || actor_calc_turn_step_xz(actor, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_z.w, 0x52C) != 0) {
                actor->state.w = 0x01010000;
                actor->attack_cooldown = 0xA;
                if (!(actor_rand_u8() & 3)) {
                    actor->state.w = 0x01080000;
                }
            }
        }
        if (actor->swing_mode == 0) {
            if (actor->anim_cmd.b.b1 == 0x2E) {
                if (actor->swing_hit_flg == 0 || !(actor_rand_u8() & 3)) {
                    actor->anim_cmd.w = (tbl.e[actor->ai_flags & 1].anim_blend << 8) + 0x08000000;
                    actor->swing_hit_flg = 1;
                }
            }
        } else {
            if (actor->anim_cmd.b.b1 == 0x1E && actor->swing_hit_flg == 0) {
                actor->anim_cmd.w = (tbl.e[actor->ai_flags & 1].anim_blend << 8) + 0x08000000;
                actor->swing_hit_flg = 1;
            }
        }
        if (*actor->anim_event_ptr & 0x30000) {
            s32 hit;
            actor_turn_toward_xz(actor, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_z.w, 0x20);
            if (actor->swing_hit_flg != 0) {
                if (actor_calc_turn_step_xz(actor, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_z.w, 0x400) != 0) {
                    actor->rot_y += 0x80;
                }
            }
            sv0.vx = 0x1F4;
            sv0.vy = 0x183;
            sv0.vz = 0;
            sv1.vx = 0x44C;
            sv1.vy = 0x183;
            sv1.vz = 0;
            birkin_g1_get_pipe_matrix(actor, &mat);
            hit = 0;
            if (actor_offset_within_xz_dist(&mat, &g_player_pos, 0x384, &sv0) != 0 || actor_offset_within_xz_dist(&mat, &g_player_pos, 0x384, &sv1) != 0) {
                hit = 1;
            }
            if (hit != 0) {
                if (((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_invuln_flg == 0) {
                    s32 ang = actor_atan2_xz(actor->pos_x.h.lo, actor->pos_z.h.lo, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_x.h.lo, ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_pos_z.h.lo);
                    s16 dir = ang - 0x400;
                    s32 diff = ((((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_rot_y - dir) + 0x400) & 0xFFF;
                    u8 back = (diff < 0x800);
                    if (actor->swing_hit_flg != 0) {
                        back = (diff >= 0x800);
                        dir = ang - 0xC00;
                    }
                    pl_apply_damage(0x1E, 1);
                    if (actor->swing_mode == 0) {
                        g_player_state_word = ((back + 4) << 16) + 0x02000000;
                        if (back == 0) {
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_rot_y = dir + 0x800;
                        }
                    } else {
                        g_player_state_word = ((back + 4) << 16) + 0x02000000;
                        if (back == 0 && actor->swing_hit_flg == 0) {
                            g_player_state_word = 0x02050100;
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_anim_id = 5;
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_anim_frame = 5;
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_anim_blend = 3;
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_vel_x = 0x96;
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_vel_y = 0;
                            ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_vel_z = 0;
                        } else if (actor->swing_hit_flg != 0) {
                            if (back == 0) {
                                ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_rot_y = dir + 0x800;
                            }
                        }
                    }
                    ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_grabber_actor = actor;
                    ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_invuln_flg |= 0x80;
                    ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_grapple_anim_a = actor->grapple_anim_a;
                    ((BirkinG1PipeSwingGameState *)g_game_state)->game_block.player_grapple_anim_b = actor->grapple_anim_b;
                    actor->swing_hit_flg = 1;
                    actor->ai_flags &= 0xFFFE;
                    sndmgr_queue_actor_sfx(6, actor);
                    actor->sub_timer = 0xF;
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
                MATRIX *pm = &actor->parts->pipe_world_mtx;
                actor->state.w = 0x01060000;
                actor->attack_cooldown = 0x1E;
                sv0.vx = 0x320;
                sv0.vy = 0x183;
                sv0.vz = 0;
                *pm = mat;
                esp_spawn_basic(0x01061FA0, actor->rot_y, pm, &sv0);
                sv0.vx -= (actor_rand_u8() & 0x7F) - 0x40;
                esp_spawn_basic(0x01061FA0, actor->rot_y, pm, &sv0);
                sv0.vy -= (actor_rand_u8() & 0xFF) - 0x80;
                esp_spawn_basic(0x01061FA0, actor->rot_y, pm, &sv0);
                sv0.vz -= (actor_rand_u8() & 0x7F) - 0x40;
                esp_spawn_basic(0x01061FA0, actor->rot_y, pm, &sv0);
            }
        }
        break;
    }
}

void birkin_g1_pipe_jab_think(void) {
}

void birkin_g1_pipe_jab_exec(BirkinG1PipeJabActor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1JabVec3s pipe_mid_ofs;
    BirkinG1JabVec3s pipe_tip_ofs;

    switch (actor->state.b.b2) {
    case G1_JAB_INIT:
        actor->anim_cmd = 0x02000F00;
        if (actor->ai_flags & 1) {
            actor->anim_cmd = 0x020A0F00;
        }
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        actor->state.b.b2 = 1;
    case G1_JAB_EXEC:
        actor_turn_toward_xz(actor, ((BirkinG1PipeJabGameState *)g_game_state)->player_pos_x, ((BirkinG1PipeJabGameState *)g_game_state)->player_pos_z, 8);
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100) != 0) {
            actor->state.w = 0x01010000;
            actor->attack_cooldown = 0xF;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (*actor->anim_event_ptr & 0x30000) {
            s32 hit;
            void *m;
            actor_turn_toward_xz(actor, ((BirkinG1PipeJabGameState *)g_game_state)->player_pos_x, ((BirkinG1PipeJabGameState *)g_game_state)->player_pos_z, 0x10);
            hit = 0;
            pipe_mid_ofs.vx = 0x1F4;
            pipe_mid_ofs.vy = 0x183;
            pipe_mid_ofs.vz = 0;
            pipe_tip_ofs.vx = 0x3E8;
            pipe_tip_ofs.vy = 0x183;
            pipe_tip_ofs.vz = 0;
            m = &actor->parts[6].world_mtx_raw;
            if (actor_offset_within_xz_dist(m, &g_player_pos, 0x320, &pipe_mid_ofs) != 0 ||
                actor_offset_within_xz_dist(m, &g_player_pos, 0x320, &pipe_tip_ofs) != 0) {
                hit = 1;
            }
            if (hit != 0 &&((BirkinG1PipeJabGameState *)g_game_state)->player_invuln_flg == 0) {
                pl_apply_damage(0x14, 1);
                ((BirkinG1PipeJabGameState *)g_game_state)->player_anim_id = 5;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_anim_frame = 5;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_anim_blend = 3;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_vel_x = 0x96;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_vel_y = 0;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_vel_z = 0;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_grabber_actor = actor;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_room_flags |= 0x12;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_invuln_flg |= 0x80;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_grapple_anim_a = actor->grapple_anim_a;
                ((BirkinG1PipeJabGameState *)g_game_state)->player_grapple_anim_b = actor->grapple_anim_b;
                g_player_state_word = 0x02050100;
                actor->ai_flags &= ~1;
                sndmgr_queue_actor_sfx(6, actor);
                pad_rumble_add_small(2, 0);
                pad_rumble_add_large(6, 0xFA, 0);
            }
        }
        break;
    }
}

void birkin_g1_overhead_smash_think(void) {
}

void birkin_g1_overhead_smash_exec(BirkinG1OverheadSmashActor *actor, s32 anim_hdr, s32 anim_data) {
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;

    switch (actor->state.b.b2) {
    case G1_SMASH_APPROACH_INIT:
        actor->anim_cmd.w = 0x01001F00;
        if (actor->ai_flags & 1) {
            actor->anim_cmd.w = 0x0C001F00;
        }
        actor->state.b.b2 = 1;
        actor->phase_timer = 60;
        actor->sub_timer = 90;
        actor->swing_hit_flg = 0;
    case G1_SMASH_APPROACH:
        {
            u32 dist;
            actor_turn_toward_xz(actor, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_x, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_z, 0x20);
            actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 1);
            if (actor->anim_cmd.b.b2 >= 0x15) {
                actor->vel_x >>= 1;
            }
            skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x10080);
            dist = actor->dist_to_player;
            if (dist > 2400) {
                actor->vel_x >>= 1;
            }
            if (actor->phase_timer == 0 || --actor->phase_timer == 0) {
                if (dist > 2000) {
                    if (dist < 3300 &&
                        actor_calc_turn_step_xz(actor, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_x, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_z, 0x100) == 0) {
                        actor->state.b.b2 = 2;
                    }
                }
            }
            if (dist > 2000 && dist < 3300 &&
                actor_calc_turn_step_xz(actor, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_x, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_z, 0x100) == 0) {
                actor->swing_hit_flg = 1;
            }
            if (--actor->sub_timer == -1) {
                if (actor->swing_hit_flg == 0) {
                    actor->state.w = 0x01010000;
                    if (!(actor_rand_u8() & 1)) {
                        actor->state.w = 0x01080000;
                    }
                } else {
                    actor->state.b.b2 = 2;
                }
                actor->attack_cooldown = 10;
            }
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    case G1_SMASH_STRIKE_INIT:
        actor->anim_cmd.w = 0x06000F00;
        if (actor->ai_flags & 1) {
            actor->anim_cmd.b.b1 = 10;
        }
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        actor->state.b.b2 = 3;
        actor->swing_hit_flg = 0;
    case G1_SMASH_STRIKE:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100) != 0) {
            actor->state.b.b2 = 4;
            if (actor->swing_hit_flg == 0) {
                actor->state.w = 0x01010000;
                actor->attack_cooldown = 10;
                if (!(actor_rand_u8() & 1)) {
                    actor->state.w = 0x01080000;
                }
            }
        }
        actor_apply_local_vel_xz(actor, 0);
        if (*actor->anim_event_ptr & 0x30000) {
            s32 hit;
            birkin_g1_get_pipe_matrix(actor, &mtx);
            if (*actor->anim_event_ptr & 0x10000) {
                sca_query_floor_ceil_y(mtx.t, 200, 0x8000, 1);
                if (g_sca_query_hit_flags != 0) {
                    BirkinG1SmashPart *p = &actor->parts[6];
                    actor->state.w = 0x01060000;
                    actor->attack_cooldown = 30;
                    sv1.vx = 800;
                    sv1.vy = 0x183;
                    sv1.vz = 0;
                    p->mtx = mtx;
                    esp_spawn_basic(0x01061FA0, actor->rot_y, &p->mtx, &sv1);
                    sv1.vx -= (actor_rand_u8() & 0x7F) - 0x40;
                    esp_spawn_basic(0x01061FA0, actor->rot_y, &p->mtx, &sv1);
                    sv1.vy -= (actor_rand_u8() & 0xFF) - 0x80;
                    esp_spawn_basic(0x01061FA0, actor->rot_y, &p->mtx, &sv1);
                    sv1.vz -= (actor_rand_u8() & 0x7F) - 0x40;
                    esp_spawn_basic(0x01061FA0, actor->rot_y, &p->mtx, &sv1);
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
            if (hit != 0 &&((BirkinG1OverheadSmashGameState *)g_game_state)->player_hp_state >= 0) {
                pl_apply_damage(500, 0);
                ((BirkinG1OverheadSmashGameState *)g_game_state)->player_grabber_actor = actor;
                ((BirkinG1OverheadSmashGameState *)g_game_state)->difficulty_flg |= 0x100;
                ((BirkinG1OverheadSmashGameState *)g_game_state)->player_invuln_flg |= 0x80;
                ((BirkinG1OverheadSmashGameState *)g_game_state)->player_grapple_anim_a = actor->grapple_anim_a;
                g_player_state_word = 0x06000000;
                ((BirkinG1OverheadSmashGameState *)g_game_state)->player_grapple_anim_b = actor->grapple_anim_b;
                actor->swing_hit_flg = 1;
                actor->ai_flags &= ~1;
                sndmgr_queue_actor_sfx(1, actor);
            }
        }
        return;
    case G1_SMASH_KILL_STEP_INIT:
        actor->anim_cmd.w = 0x01001F00;
        actor->state.b.b2 = 5;
        actor->phase_timer = 60;
    case G1_SMASH_KILL_STEP:
        actor_turn_toward_xz(actor, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_x, ((BirkinG1OverheadSmashGameState *)g_game_state)->player_pos_z, 0x20);
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 1);
        if (actor->anim_cmd.b.b2 >= 0x15) {
            actor->vel_x >>= 1;
        }
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x10080);
        if (--actor->phase_timer == -1) {
            actor->state.b.b2 = 6;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_SMASH_KILL_STRIKE_INIT:
        actor->anim_cmd.w = 0x06000F00;
        actor->state.b.b2 = 7;
        actor->swing_hit_flg = 0;
    case G1_SMASH_KILL_STRIKE:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100) != 0) {
            actor->state.b.b2 = 8;
        }
        if ((*actor->anim_event_ptr & 0x20000) && actor->swing_hit_flg == 0) {
            sndmgr_queue_actor_sfx(1, actor);
            actor->swing_hit_flg = 1;
            esp_spawn_basic(0x21000, actor->rot_y, &((BirkinG1OverheadSmashGameState *)g_game_state)->player_parts[0].mtx, NULL);
            esp_spawn_basic(0x21000, actor->rot_y, &((BirkinG1OverheadSmashGameState *)g_game_state)->player_parts[8].mtx, NULL);
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_SMASH_KILL_ROAR_INIT:
        actor->state.b.b2 = 9;
        actor->anim_cmd.w = 0x13001F00;
    case G1_SMASH_KILL_ROAR:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        actor->anim_cmd.b.b2 = 0x1C;
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_SMASH_KILL_WALK_INIT:
        actor->anim_cmd.w = 0x01001F00;
        actor->state.b.b2 = 11;
    case G1_SMASH_KILL_WALK:
        actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, -0x20);
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void birkin_g1_backstep_think(BirkinG1BackstepThinkActor *actor) {
    s32 pad[14];
    u32 dist = actor->dist_to_player;

    actor_calc_turn_step_xz(actor, ((BirkinG1BackstepThinkGameState *)g_game_state)->player_pos_x, ((BirkinG1BackstepThinkGameState *)g_game_state)->player_pos_z, 0x5F4);
    actor_calc_turn_step_xz(actor, ((BirkinG1BackstepThinkGameState *)g_game_state)->player_pos_x, ((BirkinG1BackstepThinkGameState *)g_game_state)->player_pos_z, 0x338);
    if ((s16)actor_calc_turn_step_xz(actor, ((BirkinG1BackstepThinkGameState *)g_game_state)->player_pos_x, ((BirkinG1BackstepThinkGameState *)g_game_state)->player_pos_z, 0x400) == 0) {
        if (dist >= 0x9C5U) {
            actor->state_word = 0x01010000;
        }
    }
}

void birkin_g1_backstep_exec(BirkinG1BackstepExecActor *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->state.b.b2) {
    case G1_BACKSTEP_INIT:
        actor->anim_cmd.w = 0x01001F00;
        if (actor->ai_flags & 1) {
            actor->anim_cmd.w = 0x0C001F00;
        }
        actor->state.b.b2 = 1;
        actor->phase_timer = 60;
    case G1_BACKSTEP_MOVE:
        actor_turn_toward_xz(actor, ((BirkinG1BackstepExecGameState *)g_game_state)->player_pos_x, ((BirkinG1BackstepExecGameState *)g_game_state)->player_pos_z, 0x20);
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 1);
        if (actor->anim_cmd.b.b2 >= 21) {
            actor->vel_x >>= 1;
        }
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x10080);
        actor_apply_local_vel_xz(actor, 0);
        if (--actor->phase_timer == -1) {
            actor->state.w = 0x01010000;
        }
        break;
    }
}

void birkin_g1_pipe_clang_think(void) {
}

void birkin_g1_pipe_clang_exec(BirkinG1PipeClangActor *actor, s32 anim_hdr, s32 anim_data) {
    s32 ok;

    switch (actor->state.b.b2) {
    case G1_CLANG_INIT:
        actor->anim_cmd = 0x07000200;
        actor->state.b.b2 = 1;
        actor->ai_flags |= 0x20;
    case G1_CLANG_RECOIL:
        actor_turn_toward_xz(actor, ((BirkinG1PipeClangGameState *)g_game_state)->player_pos_x, ((BirkinG1PipeClangGameState *)g_game_state)->player_pos_z, 0x10);
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x400) != 0) {
            actor->state.w = 0x01010000;
            actor->attack_cooldown = 40;
            if (!(actor_rand_u8() & 1)) {
                actor->state.w = 0x01080000;
            }
            ok = 0;
            if (!(actor_rand_u8() & 1) &&((BirkinG1PipeClangGameState *)g_game_state)->player_invuln_flg == 0) {
                ok = actor_calc_turn_step_xz(actor, ((BirkinG1PipeClangGameState *)g_game_state)->player_pos_x, ((BirkinG1PipeClangGameState *)g_game_state)->player_pos_z, 0x100) == 0;
            }
            if (ok != 0) {
                actor->state.w = 0x01040200;
            }
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void birkin_g1_rage_roar_think(void) {
}

void birkin_g1_rage_roar_exec(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    u8 step;

    step = actor->state.b.b2;
    switch (step) {
    case G1_ROAR_INIT:
        actor->anim_cmd.w = 0x11000700;
        actor->state.b.b2 = 1U;
        actor_turn_toward_xz(actor, ((BirkinG1IdleGameState *)g_game_state)->player_pos_x, ((BirkinG1IdleGameState *)g_game_state)->player_pos_z, 0x40);
        actor->ai_flags |= 1;
    case G1_ROAR_PLAY:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x200) != 0) {
            actor->state.w = 0x01010000;
            actor->attack_cooldown = 0xA;
            actor->ai_flags |= 1;
        }
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void birkin_g1_retreat_jump_think(void) {
}

void birkin_g1_retreat_jump_exec(BirkinG1Actor *actor, s32 anim_hdr, s32 anim_data) {
    s32 i;

    switch (actor->state.b.step) {
    case G1_RETREAT_FIND_TARGET:
        actor->anim_word = 0x0E001F00;
        actor->state.b.step = 1;
        if (((BirkinG1RetreatGameState *)g_game_state)->room_no != 3) {
            u32 best;
            i = 2;
            best = 0x7FFFFFFF;
            do {
                s32 dx;
                s32 dz;
                u32 d;
                i--;
                dx = actor->pos_x.w - k_birkin_g1_retreat_pts_room_a[i | (((u32)i << 1) & 1U)].x;
                dz = actor->pos_z.w - k_birkin_g1_retreat_pts_room_a[i | (((u32)i << 1) & 1U)].z;
                d = gte_sqrt_u32(dx * dx + dz * dz);
                if (d < best) {
                    best = d;
                    actor->retreat_pt_idx = i;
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
                dx = actor->pos_x.w - k_birkin_g1_retreat_pts_room_b[i | (((u32)i << 1) & 1U)].x;
                dz = actor->pos_z.w - k_birkin_g1_retreat_pts_room_b[i | (((u32)i << 1) & 1U)].z;
                d = gte_sqrt_u32(dx * dx + dz * dz);
                if (d < best) {
                    best = d;
                    actor->retreat_pt_idx = i;
                }
            } while (i != 0);
        }
        actor->ai_flags |= 8;
    case G1_RETREAT_WALK:
        if (((BirkinG1RetreatGameState *)g_game_state)->room_no != 3) {
            i = 2;
            do {
                if (actor_point_in_xz_rect(&actor->pos_x, &k_birkin_g1_retreat_zones_room_a[i]) != 0) {
                    actor->state.b.step = 2;
                    actor->target_yaw.u = k_birkin_g1_retreat_yaw_room_a[i - 1];
                }
            } while (--i != 0);
        } else {
            i = 5;
            do {
                if (actor_point_in_xz_rect(&actor->pos_x, &k_birkin_g1_retreat_zones_room_b[i]) != 0) {
                    actor->state.b.step = 2;
                    actor->target_yaw.u = k_birkin_g1_retreat_yaw_room_b[i - 1];
                }
            } while (--i != 0);
        }
        actor_turn_toward_xz(actor, actor->nav_target_x, actor->nav_target_z, 0x10);
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        actor->hp = 0;
        break;
    case G1_RETREAT_ALIGN_LEDGE:
        actor_turn_toward_yaw(actor, actor->target_yaw.s, 0x20);
        if (((BirkinG1RetreatGameState *)g_game_state)->room_no == 3) {
            if (actor_calc_turn_step_yaw(actor, actor->target_yaw.s, 0x10) == 0 && (actor->col_flags & 1)) {
                actor->state.b.step = 3;
                actor->flags |= 8;
            }
        } else {
            if (actor_calc_turn_step_yaw(actor, actor->target_yaw.s, 0x10) == 0 && (actor->col_flags & 1) && actor->pos_x.w >= -0x2133) {
                actor->state.b.step = 3;
                actor->flags |= 8;
            }
        }
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        actor->hp = 0;
        break;
    case G1_RETREAT_JUMP_INIT:
        actor->anim_word = 0x10001F00;
        actor->state.b.step = 4;
        actor->hp = -1;
    case G1_RETREAT_JUMP:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80) != 0) {
            actor->state.b.step = 5;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_RETREAT_DONE:
        break;
    }
}

void birkin_g1_mutate_intro_think(void) {
}

void birkin_g1_mutate_intro_exec(BirkinG1MutateIntroActor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1MutateVec3s sv;
    s32 i;
    BirkinG1MutatePart *p;

    if (actor->state.b.b2 < 4) {
        p = &actor->parts[1];
        p->morph->weight_a = 0x1000 - (k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5);
        morph_anim_eval_part_and_bones(actor, p);
        p = &actor->parts[2];
        p->morph->weight_a = 0x1000 - (k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5);
        morph_anim_eval_part_and_bones(actor, p);
    }

    switch (actor->state.b.b2) {
    case G1_MUTATE_WAIT:
        actor->anim_cmd.w = 0x0E001F00;
        actor->phase_timer = 0x78;
        actor->room_flags |= 2;
        if (actor->script_flags & 1) {
            actor->state.b.b2 = 1;
        }
        break;
    case G1_MUTATE_WALK_IN:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        if (--actor->phase_timer == -1) {
            actor->state.b.b2 = 2;
            actor->phase_timer = 0x50;
            actor->sub_timer = 5;
            actor->anim_cmd.w = 0x12001F00;
            actor->swing_hit_flg = 0;
            actor->swing_mode = 1;
        }
        break;
    case G1_MUTATE_GRAB_PIPE:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80) != 0) {
            actor->state.b.b2 = 3;
            actor->phase_timer = 0x5A;
            actor->sub_timer = 5;
            actor->anim_cmd.w = 0x0F001F00;
            actor->swing_mode = 1;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim_cmd.b.b1 == 0x76) {
            BirkinG1MutatePart *p2;
            s32 t;
            p = &actor->parts[16];
            p2 = &actor->parts[6];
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
        if (--actor->phase_timer == -1) {
            actor->state.b.b2 = 4;
            actor->face_anim_timer = 0;
            actor->face_anim_idx = 0;
            actor->face_anim_pose = 0;
        }
        if (actor->phase_timer < 0x28) {
            p = &actor->parts[2];
            p->morph->weight_a += actor->sub_timer * (s32)actor->swing_mode;
            actor->sub_timer += 5;
            actor->swing_mode *= -1;
            morph_anim_eval_part_and_bones(actor, p);
        }
        break;
    case G1_MUTATE_TRANSFORM:
        actor->scale_y_base = 0x1000;
        p = actor->parts;
        for (i = 16; i != 0; i--) {
            p->scale_x += 0x1E;
            p->scale_y += 0xA;
            p->scale_z += 0x1E;
            if (p->scale_z >= 0x1001) {
                p->flags &= ~0x400;
            }
            p++;
        }
        if (actor->anim_cmd.b.b1 == 0xF) {
            void *m = actor->parts[2].world_mtx_raw;
            sv.vx = 0x64;
            sv.vy = 0;
            sv.vz = -0xC8;
            esp_spawn_basic(0x1000, actor->rot_y, m, &sv);
            sv.vy = -0xC8;
            esp_spawn_basic(0x11000, actor->rot_y, m, &sv);
            sv.vy = -0x190;
            esp_spawn_basic(0xC18, actor->rot_y, m, &sv);
            sv.vy = -0x258;
            esp_spawn_basic(0x830, actor->rot_y, m, &sv);
            sv.vy = 0xC8;
            esp_spawn_basic(0x10830, actor->rot_y, m, &sv);
        }
        if (actor->anim_cmd.b.b1 >= 0x15) {
            p = &actor->parts[1];
            p->morph->weight_a -= 0xC8;
            if (p->morph->weight_a < 0) {
                p->morph->weight_a = 0;
            }
            morph_anim_eval_part_and_bones(actor, p);
            p = &actor->parts[2];
            p->morph->weight_a -= 0xC8;
            if (p->morph->weight_a < 0) {
                p->morph->weight_a = 0;
            }
            morph_anim_eval_part_and_bones(actor, p);
            p = &actor->parts[4];
            p->morph->weight_a -= 0xC8;
            p->morph->weight_b += 0xC8;
            if (p->morph->weight_a < 0) {
                p->morph->weight_a = 0;
                p->morph->weight_b = 0x1000;
            }
            morph_anim_eval_part_and_bones(actor, p);
        }
        p = &actor->parts[2];
        p->morph->weight_a += actor->sub_timer * (s32)actor->swing_mode;
        actor->swing_mode *= -1;
        morph_anim_eval_part_and_bones(actor, p);
        p = &actor->parts[5];
        p->morph->weight_a -= 0x64;
        if (p->morph->weight_a < 0) {
            p->morph->weight_a = 0;
        }
        morph_anim_eval_part_and_bones(actor, p);
        morph_anim_eval_bones_only(actor, p);
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80) != 0) {
            actor->state.b.b2 = 5;
            actor->anim_cmd.w = 0x13001F00;
            actor->phase_timer = 0x5A;
            actor->swing_hit_flg = 0xA;
            actor->pulse_phase = 0;
            actor->room_flags &= 0xFD;
        }
        actor_apply_local_vel_xz(actor, 0);
        birkin_g1_step_face_anim(actor, &actor->parts[3], &k_birkin_g1_face_anim_mutate);
        break;
    case G1_MUTATE_EYE_OPEN:
        if (--actor->phase_timer == -1) {
            actor->state.b.b2 = 6;
            g_birkin_g1_eye_uv_target_x = 0;
            g_birkin_g1_eye_uv_target_y = 0;
            actor->face_anim_timer = 0;
            actor->face_anim_idx = 0;
            actor->face_anim_pose = 0;
            actor->ai_flags |= 0x40;
        }
        p = &actor->parts[1];
        p->morph->weight_a = -(s32)k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5;
        morph_anim_eval_part_and_bones(actor, p);
        p = &actor->parts[2];
        p->morph->weight_a = -(s32)k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5;
        morph_anim_eval_part_and_bones(actor, p);
        if (actor->sub_timer > 0) {
            p = &actor->parts[2];
            p->morph->weight_a += actor->sub_timer * (s32)actor->swing_mode;
            actor->sub_timer -= 0xA;
            actor->swing_mode *= -1;
            morph_anim_eval_part_and_bones(actor, p);
        }
        if (actor->phase_timer < 0x46) {
            p = &actor->parts[4];
            p->morph->weight_b -= actor->swing_hit_flg * 10;
            actor->swing_hit_flg++;
            if (p->morph->weight_b < 0) {
                p->morph->weight_b = 0;
            }
            morph_anim_eval_part_and_bones(actor, p);
        }
        if (actor->phase_timer == 0x28) {
            g_birkin_g1_eye_uv_target_x = -0xA;
            g_birkin_g1_eye_uv_target_y = 0xE;
        }
        if (actor->phase_timer == 0xA) {
            g_birkin_g1_eye_uv_target_x = -0xA;
            g_birkin_g1_eye_uv_target_y = -0xE;
        }
        break;
    case G1_MUTATE_ROAR_A:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        actor->anim_cmd.b.b2 = 0x1C;
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
        if (actor->anim_cmd.b.b1 == 0x32) {
            actor->state.b.b2 = 7;
            actor->anim_cmd.w = 0x13001F00;
            actor->face_anim_timer = 0;
            actor->face_anim_idx = 0;
        }
        actor_apply_local_vel_xz(actor, 0);
        morph_anim_eval_bones_only(actor, &actor->parts[5]);
        birkin_g1_step_face_anim(actor, &actor->parts[3], &k_birkin_g1_face_anim_roar);
        break;
    case G1_MUTATE_ROAR_B:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80) != 0) {
            actor->state.w = 0x01010000;
            actor->attr_flags &= 0xBFFF;
            actor->ai_flags &= 0xFFBF;
        }
        actor_apply_local_vel_xz(actor, 0);
        morph_anim_eval_bones_only(actor, &actor->parts[5]);
        birkin_g1_step_face_anim(actor, &actor->parts[3], &k_birkin_g1_face_anim_roar);
        break;
    }
}

void birkin_g1_implant_scene_think(void) {
}

void birkin_g1_implant_scene_exec(BirkinG1ImplantSceneActor *actor, s32 anim_hdr, s32 anim_data) {
    s32 i;
    BirkinG1ImplantPart *p;
    s32 floor_y;

    switch (actor->step) {
    case G1_IMPLANT_INIT:
        actor->anim_cmd = 0x14000000;
        actor->swing_mode = 0x3C;
        actor->step = 1;
        actor->flinch_decay_timer = 0;
        actor->flinch_accum = 0;
        p = &actor->parts[18];
        p->organ_weight = 0;
        p->organ_timer = 0;
        p = actor->parts;
        for (i = 16; i != 0; i--) {
            p->flags |= 0x4000;
            p++;
        }
        actor->parts[4].flags &= ~0x4000;
        actor->parts[5].flags &= ~0x4000;
        actor->parts[6].flags &= ~0x4000;
        actor->parts[10].flags &= ~0x4000;
        actor->parts[11].flags &= ~0x4000;
        actor->parts[12].flags &= ~0x4000;
        actor->parts[13].flags &= ~0x4000;
        actor->parts[14].flags &= ~0x4000;
        actor->parts[15].flags &= ~0x4000;
        p = &actor->parts[4];
        p->morph->weight_a = 0;
        p->morph->weight_b = 0x1000;
        morph_anim_eval_part_and_bones(actor, p);
    case G1_IMPLANT_WAIT:
        actor->vel_z = 0;
        actor->vel_x = actor->swing_mode >> 2;
        if (actor->script_flags & 1) {
            actor->step = 2;
            actor->swing_hit_flg = 1;
        }
        break;
    case G1_IMPLANT_EXTEND:
        actor->step += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        p = &actor->parts[17];
        p->scale_z += 0x199;
        p->morph->weight_a = 0x1000 - (actor->swing_hit_flg * 0x1000);
        p->morph->weight_b = actor->swing_hit_flg * 0x1000;
        morph_anim_eval_part_and_bones(actor, p);
        actor->swing_hit_flg = (actor->swing_hit_flg + 1) & 1;
        break;
    case G1_IMPLANT_PULSE_INIT:
        actor->phase_timer = 0x2D;
        actor->step = 4;
        actor->sub_timer = 0x80;
        actor->swing_mode = 6;
        actor->phase_timer = 0;
    case G1_IMPLANT_PULSE:
        p = &actor->parts[17];
        p->morph->weight_a -= actor->sub_timer;
        morph_anim_eval_part_and_bones(actor, p);
        if (--actor->swing_mode == -1) {
            actor->swing_mode = 6;
            actor->sub_timer *= -1;
        }
        if (--actor->phase_timer == -1) {
            actor->step = 5;
            actor->phase_timer = 0;
        }
        break;
    case G1_IMPLANT_INJECT:
        p = &actor->parts[17];
        if (actor->phase_timer >= 0x10) {
            p->scale_z += 0x14;
            p->morph->weight_a -= 0x200;
            morph_anim_eval_part_and_bones(actor, p);
        } else {
            p->morph->weight_a += 0x100;
            morph_anim_eval_part_and_bones(actor, p);
            p->scale_z -= 0x14;
        }
        if (--actor->phase_timer == -1) {
            actor->step = 6;
            actor->phase_timer = 0x1E;
            actor->sub_timer = 0;
            actor->flinch_decay_timer = 1;
            actor->flinch_accum = 0;
            p = &actor->parts[18];
            p->organ_weight = 0;
            p->organ_timer = 0;
        }
        break;
    case G1_IMPLANT_DETACH:
        {
            BirkinG1ImplantPart *base = actor->parts;
            s16 tmp;
            p = &base[17];
            p->morph->weight_b += 0x100;
            morph_anim_eval_part_and_bones(actor, p);
            p->rot.vx += actor->sub_timer;
            tmp = actor->sub_timer;
            actor->sub_timer = tmp + 3;
            if (actor->phase_timer < 5) {
                actor->sub_timer = tmp - 3;
            }
            gte_rot_matrix_yxz(&base[17].rot, &base[17].local_mtx);
        }
        if (--actor->phase_timer == -1) {
            p = &actor->parts[17];
            p->flags |= 0x8040;
            p->rot.vx = 0x258;
            p->rot.vy = 0;
            p->rot.vz = 0x400;
            gte_rot_matrix_yxz(&p->rot, &p->local_mtx);
            gte_mul_matrix_asm(&p->world_mtx, &p->local_mtx);
            p->world_mtx.t[0] = -0x3543;
            p->world_mtx.t[2] = -0x4450;
            actor->swing_hit_flg = 1;
            if (((BirkinG1ImplantGameState *)g_game_state)->game_block.host_actor->actor_id == 0x44) {
                p->world_mtx.t[0] = -0x51BA;
                p->world_mtx.t[2] = -0x61BC;
                actor->swing_hit_flg = 0;
            }
            actor->step = 7;
            actor->phase_timer = 0x1E;
            actor->swing_mode = 3;
            actor->anim_cmd = 0x1F00;
            if (actor->swing_hit_flg != 0) {
                p->world_mtx.t[1] -= 0x7D0;
            }
        }
        break;
    case G1_IMPLANT_DROP_BOUNCE:
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
        p = &actor->parts[17];
        p->rot.vx = actor->sub_timer;
        p->rot.vy = 0;
        p->rot.vz = 0;
        actor->sub_timer -= 2;
        gte_rot_matrix_yxz(&p->rot, &p->local_mtx);
        gte_mtx_mul_inplace(&p->local_mtx, &p->world_mtx);
        floor_y = 0;
        p->world_mtx.t[1] += actor->phase_timer;
        actor->phase_timer += 9;
        if (actor->swing_hit_flg != 0) {
            floor_y = 0x96;
        }
        {
            s32 lim = (s32)((u32)floor_y | (((u32)floor_y << 1) & 1U));
            if (lim < p->world_mtx.t[1]) {
                p->world_mtx.t[1] = lim;
            actor->phase_timer = -(actor->phase_timer >> 3);
            if (--actor->swing_mode == -1) {
                actor->step = 8;
                actor->phase_timer = 8;
                actor->anim_cmd = 0x01001F00;
                actor->swing_hit_flg = 0;
                actor->swing_mode = 0;
            }
            p->morph->weight_b -= 0x100;
        }
        }
        p->morph->weight_b -= 0x100;
        morph_anim_eval_part_and_bones(actor, p);
        actor->vel_x = -0x14;
        actor->vel_z = 0;
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_IMPLANT_WRITHE_UP:
        p = &actor->parts[17];
        if (--actor->phase_timer == -1) {
            actor->step = 9;
            actor->phase_timer = 8;
        }
        p->morph->weight_b += 0x40;
        morph_anim_eval_part_and_bones(actor, p);
        if (actor->script_flags & 2) {
            p = &actor->parts[4];
            p->morph->weight_b -= actor->swing_hit_flg * 10;
            if (actor->swing_hit_flg < 0x5A) {
                actor->swing_hit_flg++;
            }
            if (p->morph->weight_b < 0) {
                p->morph->weight_b = 0;
            }
            morph_anim_eval_part_and_bones(actor, p);
        }
        if (actor->script_flags & 4) {
            actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
            skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    case G1_IMPLANT_WRITHE_DOWN:
        p = &actor->parts[17];
        p->morph->weight_b -= 0x40;
        if (--actor->phase_timer == -1) {
            actor->step = 8;
            actor->phase_timer = 8;
        }
        morph_anim_eval_part_and_bones(actor, p);
        if (actor->script_flags & 2) {
            p = &actor->parts[4];
            p->morph->weight_b -= actor->swing_hit_flg * 10;
            if (actor->swing_hit_flg < 0x5A) {
                actor->swing_hit_flg++;
            }
            if (p->morph->weight_b < 0) {
                p->morph->weight_b = 0;
            }
            morph_anim_eval_part_and_bones(actor, p);
        }
        if (actor->script_flags & 4) {
            actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
            skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    }

    if (actor->script_flags & 0x20) {
        g_birkin_g1_eye_uv_target_x = -0xA;
        g_birkin_g1_eye_uv_target_y = 0xE;
    }
    if (actor->script_flags & 0x40) {
        g_birkin_g1_eye_uv_target_x = -0xA;
        g_birkin_g1_eye_uv_target_y = -0xE;
    }
    if (actor->script_flags & 0x80) {
        g_birkin_g1_eye_uv_target_x = 0;
        g_birkin_g1_eye_uv_target_y = 0;
    }
    if (actor->script_flags & 0x100) {
        p = &actor->parts[4];
        p->morph->weight_b += actor->swing_mode * 10;
        if (actor->swing_mode < 0x5A) {
            actor->swing_mode++;
        }
        if (p->morph->weight_b >= 0x1001) {
            p->morph->weight_b = 0x1000;
        }
        morph_anim_eval_part_and_bones(actor, p);
    }
    birkin_g1_update_embryo_organ(actor, &actor->parts[18]);
    p = &actor->parts[1];
    p->morph->weight_a = 0x1000 - (k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5);
    morph_anim_eval_part_and_bones(actor, p);
    p = &actor->parts[2];
    p->morph->weight_a = 0x1000 - (k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5);
    morph_anim_eval_part_and_bones(actor, p);
}

void birkin_g1_update_embryo_organ(BirkinG1Work *actor, void *part) {
    k_birkin_g1_embryo_organ_tbl[actor->flinch_decay_timer](actor);
}

void birkin_g1_embryo_hide(s32 actor, s32 *part_flags) {
    *part_flags |= 0x4000;
}

void birkin_g1_embryo_writhe(BirkinG1EmbryoActor *actor, BirkinG1EmbryoPart *organ_part) {
    SVECTOR vec;

    switch (actor->flinch_accum) {
    case G1_EMBRYO_INIT:
        organ_part->organ_weight = 0x1000;
        actor->flinch_accum = 1;
        organ_part->organ_dir = 1;
        organ_part->organ_fx_timer = (actor_rand_u8() & 3) + 1;
        organ_part->organ_timer = 0x1E;
        organ_part->flags &= ~0x4000;
    case G1_EMBRYO_PULSE:
        if (--organ_part->organ_timer == -1) {
            actor->flinch_accum = 2;
            organ_part->organ_timer = 0x3C;
        }
        break;
    case G1_EMBRYO_SHRINK:
        organ_part->scale_x -= 0x14;
        if (--organ_part->organ_timer == -1) {
            actor->flinch_accum = 3;
        }
        break;
    case G1_EMBRYO_VANISH:
        organ_part->scale_x -= 0x200;
        if (organ_part->scale_x < 0) {
            actor->flinch_accum = 4;
            organ_part->flags |= 0x4000;
        }
        break;
    case G1_EMBRYO_DONE:
        break;
    }

    organ_part->morph->weight_a = 0x1000 - organ_part->organ_weight;
    organ_part->morph->weight_b = organ_part->organ_weight;
    morph_anim_eval_part_and_bones(actor, organ_part);
    organ_part->organ_weight += organ_part->organ_dir * 0x400;

    vec.vx = 0x10;
    vec.vy = 0x70;
    vec.vz = 0;

    if (actor->flinch_accum < 4) {
        if (--organ_part->organ_fx_timer == -1) {
            organ_part->organ_dir *= -1;
            organ_part->organ_fx_timer = (actor_rand_u8() & 3) + 1;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) + 0xDDC) | 0x140000, 0, organ_part->world_mtx_raw, &vec);
        }
        if (organ_part->organ_weight < 0) {
            organ_part->organ_dir = 1;
            organ_part->organ_fx_timer = (actor_rand_u8() & 3) + 1;
            organ_part->organ_weight += organ_part->organ_dir * 0x400;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) + 0xDDC) | 0x140000, 0, organ_part->world_mtx_raw, &vec);
        }
        if (organ_part->organ_weight > 0x1000) {
            organ_part->organ_dir = -1;
            organ_part->organ_fx_timer = (actor_rand_u8() & 3) + 1;
            organ_part->organ_weight += organ_part->organ_dir * 0x400;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) + 0xDDC) | 0x140000, 0, organ_part->world_mtx_raw, &vec);
        }
    }
}

void birkin_g1_embryo_done(void) {
}

void birkin_g1_script_walk_a_think(void) {
}

void birkin_g1_script_walk_a_exec(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    s32 scene_anim_hdr;
    s32 scene_anim_data;
    u8 step;
    BirkinG1Part *p;

    step = actor->state.b.b2;
    switch (step) {
    case G1_SCWALK_A_WAIT:
        actor->anim_cmd.w = 0x01001F00;
        actor->phase_timer.s = 0x3C;
        actor->room_flags = 0;
        if (actor->script_flags & 1) {
            actor->state.b.b2 = 1U;
        }
        break;
    case G1_SCWALK_A_WALK_1:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->script_flags & 2) {
            actor->state.b.b2 = 2U;
        }
        break;
    case G1_SCWALK_A_PAUSE_INIT:
        actor->anim_cmd.w = 0x1F00;
        actor->state.b.b2 = 3U;

    case G1_SCWALK_A_PAUSE:
        scene_anim_hdr = actor->scene_anim_a;
        scene_anim_data = actor->scene_anim_b;
        actor_extract_anim_root_delta(actor, scene_anim_hdr, scene_anim_data, 0);
        skelanim_step_euler_keyframe(actor, scene_anim_hdr, scene_anim_data, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->script_flags & 4) {
            actor->state.b.b2 = 4U;
        }
        break;
    case G1_SCWALK_A_WALK_2_INIT:
        actor->anim_cmd.w = 0x01001F00;
        actor->phase_timer.s = 0x3C;
        actor->state.b.b2 = 5U;

    case G1_SCWALK_A_WALK_2:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
    p = &actor->parts[1];
    p->morph->weight_a.s = 0x1000 - k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5;
    morph_anim_eval_part_and_bones(actor, p);
    p = &actor->parts[2];
    p->morph->weight_a.s = 0x1000 - k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5;
    morph_anim_eval_part_and_bones(actor, p);
}

void birkin_g1_script_walk_b_think(void) {
}

void birkin_g1_script_walk_b_exec(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1Part *p;
    s32 i;
    s32 scene_anim_hdr;
    s32 scene_anim_data;

    switch (actor->state.b.b2) {
    case G1_SCWALK_B_WAIT:
        actor->anim_cmd.w = 0x01001F00;
        actor->phase_timer.s = 0x3C;
        actor->room_flags = 0;
        actor->swing_hit_flg = 0;
        actor->swing_mode = 0;
        if (actor->script_flags & 1) {
            actor->state.b.b2 = 1U;
        }
        i = 0x10;
        p = actor->parts;
        do {
            i -= 1;
            p->flags |= 0x4000;
            p += 1;
        } while (i != 0);
        actor->parts[4].flags &= ~0x4000;
        actor->parts[5].flags &= ~0x4000;
        actor->parts[6].flags &= ~0x4000;
        actor->parts[10].flags &= ~0x4000;
        actor->parts[11].flags &= ~0x4000;
        actor->parts[12].flags &= ~0x4000;
        actor->parts[13].flags &= ~0x4000;
        actor->parts[14].flags &= ~0x4000;
        actor->parts[15].flags &= ~0x4000;
        p = &actor->parts[4];
        p->morph->weight_a.s = 0;
        p->morph->weight_b.s = 0x1000;
        morph_anim_eval_part_and_bones(actor, p);
        break;
    case G1_SCWALK_B_WALK_1:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->script_flags & 2) {
            actor->state.b.b2 = 2U;
        }
        break;
    case G1_SCWALK_B_ACTION_INIT:
        actor->anim_cmd.w = 0x1F00;
        actor->state.b.b2 = 3U;
    case G1_SCWALK_B_ACTION:
        scene_anim_hdr = actor->scene_anim_a;
        scene_anim_data = actor->scene_anim_b;
        actor_extract_anim_root_delta(actor, scene_anim_hdr, scene_anim_data, 0);
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, scene_anim_hdr, scene_anim_data, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_SCWALK_B_WAIT_2:
        actor->anim_cmd.w = 0x01001F00;
        actor->phase_timer.s = 0x3C;
        if (actor->script_flags & 4) {
            actor->state.b.b2 = 5U;
        }
        break;
    case G1_SCWALK_B_WALK_2:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->script_flags & 0x10) {
            actor->state.b.b2 = 6U;
            actor->anim_cmd.w = 0;
            skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x80);
        }
        break;
    case G1_SCWALK_B_DONE:
        break;
    }
    if (actor->script_flags & 8) {
        BirkinG1MorphWeights *m;
        p = &actor->parts[4];
        m = p->morph;
        m->weight_b.u = (u16)(m->weight_b.u - (actor->swing_hit_flg * 0xA));
        if (actor->swing_hit_flg < 0x5A) {
            actor->swing_hit_flg += 1;
        }
        if (p->morph->weight_b.s < 0) {
            p->morph->weight_b.s = 0;
        }
        morph_anim_eval_part_and_bones(actor, p);
    }
    if (actor->script_flags & 0x20) {
        g_birkin_g1_eye_uv_target_x = -0xA;
        g_birkin_g1_eye_uv_target_y = 0xE;
    }
    if (actor->script_flags & 0x40) {
        g_birkin_g1_eye_uv_target_x = -0xA;
        g_birkin_g1_eye_uv_target_y = -0xE;
    }
    if (actor->script_flags & 0x80) {
        g_birkin_g1_eye_uv_target_x = 0;
        g_birkin_g1_eye_uv_target_y = 0;
    }
    if (actor->script_flags & 0x100) {
        BirkinG1MorphWeights *m;
        p = &actor->parts[4];
        m = p->morph;
        m->weight_b.u = (u16)(m->weight_b.u + (actor->swing_mode * 0xA));
        if (actor->swing_mode < 0x5A) {
            actor->swing_mode += 1;
        }
        if (p->morph->weight_b.s >= 0x1001) {
            p->morph->weight_b.s = 0x1000;
        }
        morph_anim_eval_part_and_bones(actor, p);
    }
    p = &actor->parts[1];
    p->morph->weight_a.s = (s16)(0x1000 - (k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5));
    morph_anim_eval_part_and_bones(actor, p);
    p = &actor->parts[2];
    p->morph->weight_a.s = (s16)(0x1000 - (k_birkin_g1_body_pulse_curve[actor->pulse_phase] * 5));
    morph_anim_eval_part_and_bones(actor, p);
}

void birkin_g1_damage(BirkinG1Actor *actor, s32 anim_hdr, s32 anim_data) {
    SVECTOR sv;
    MATRIX mat;
    s32 ang;
    BirkinG1BodyPart *p;

    if (actor->state.b.step == 0) {
        p = &actor->parts[1];
        ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((BirkinG1DamageGameState *)g_game_state)->game_block.player_pos_x_lo, ((BirkinG1DamageGameState *)g_game_state)->game_block.player_pos_z_lo);
        sv.vx = 0;
        sv.vy = ang;
        sv.vz = 0;
        gte_rot_matrix_yxz(&sv, &mat);

        sv.vx = 100;
        sv.vy = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
        if ((actor->hit_zone % 3) == 0) {
            sv.vx = 100;
            sv.vy = 0x3BC - ((actor_rand_u8() & 0xFF) * 2);
        }
        gte_apply_matrix_sv_asm(&mat, &sv, &sv);

        sv.vx += p->pos_x_lo;
        sv.vy += p->pos_y.s.lo;
        sv.vz += p->pos_z_lo;

        if (actor->state.b.sub_routine != 0x10) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &sv);
            sv.vy -= (u8)(actor_rand_u8() & 0x3F) - 0x40;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &sv);
            if (actor->state.b.sub_routine != 1) {
                sndmgr_queue_actor_sfx(8, actor);
            }
        }

        actor->hit_reaction_flag = 1;
        actor->hit_reaction_timer = 0;

        if (actor->hit_zone < 3) {
            if (actor->state.b.sub_routine == 9) {
                birkin_g1_spawn_grenade_fx(actor);
            }
            if (actor->state.b.sub_routine == 0x11) {
                birkin_g1_spawn_rocket_fx(actor);
            }
            if (actor->state.b.sub_routine == 0xA) {
                birkin_g1_spawn_fire_fx(actor);
            }
            if (actor->state.b.sub_routine == 0xB) {
                birkin_g1_spawn_acid_fx(actor);
            }
        }
        if (actor->state.b.sub_routine == 0x10 && actor->fire_fx_cooldown == 0) {
            birkin_g1_spawn_fire_fx(actor);
            actor->fire_fx_cooldown = 0x2D;
        }
        if (actor->state.b.sub_routine == 5 || actor->state.b.sub_routine == 6) {
            actor->spray_state.s = 1;
        }
        if (actor->state.b.sub_routine == 0xE) {
            birkin_g1_spawn_spark_fx((BirkinG1SparkFxActor *)actor);
        }
        if (!(actor->ai_flags & 4) && actor->hp < 200) {
            actor->flinch_accum = 50;
            actor->ai_flags |= 4;
        }
        if (actor->ai_flags & 0x80) {
            actor->state.word = actor->saved_state_word;
            birkin_g1_damage_flinch(actor, anim_hdr, anim_data);
            return;
        }
        if (!(actor->ai_flags & 1)) {
            if (actor->state.b.sub_routine == 9) {
                actor->flinch_accum += k_birkin_g1_flinch_weight_tbl[actor->state.b.sub_routine - 1] >> 1;
                if (actor->hit_zone < 3) {
                    actor->flinch_accum += k_birkin_g1_flinch_weight_tbl[actor->state.b.sub_routine - 1] >> 1;
                }
            } else {
                actor->flinch_accum += k_birkin_g1_flinch_weight_tbl[actor->state.b.sub_routine - 1];
            }
            if (!(actor->ai_flags & 2)) {
                actor->ai_flags |= 2;
                actor->flinch_decay_timer = 0xF;
            }
        }
        if (actor->flinch_accum < 12) {
            actor->state.word = actor->saved_state_word;
            birkin_g1_move(actor, anim_hdr, anim_data);
            return;
        }
        actor->flinch_accum = 0;
        actor->flinch_decay_timer = 0;
        actor->ai_flags &= 0xFFFD;
    }
    birkin_g1_damage_flinch(actor, anim_hdr, anim_data);
}

void birkin_g1_damage_flinch(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    u8 step;

    step = actor->state.b.b2;
    switch (step) {
    case G1_FLINCH_INIT:
        actor->anim_cmd.w = (s32)(((0xA - (actor_same_facing_hemi(actor, &g_player_actor) & 0xFF)) << 0x18) + 0x300);
        actor->state.b.b2 = 1U;
        actor->ai_flags |= 0x80;
        if (actor->state.b.b1 == 0xB) {
            sndmgr_queue_actor_sfx(0, actor);
        }
    case G1_FLINCH_PLAY:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x400) != 0) {
            actor->state.w = 0x01080000;
            actor->invuln_timer &= 0x7F;
            actor->ai_flags &= 0xFF7F;
            sndmgr_queue_actor_sfx(7, actor);
        }
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void birkin_g1_spawn_fire_fx(BirkinG1Work *actor) {
    BirkinG1Part *parts;

    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x05040000, actor->rot_y, parts[2].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, actor->rot_y, parts[0].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, actor->rot_y, parts[5].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, actor->rot_y, parts[15].world_mtx, NULL);
}

void birkin_g1_spawn_acid_fx(BirkinG1Work *actor) {
    BirkinG1Part *parts;

    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, actor->rot_y, parts[2].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x040F0000, actor->rot_y, parts[0].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, actor->rot_y, parts[5].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, actor->rot_y, parts[15].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, actor->rot_y, parts[10].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, actor->rot_y, parts[3].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, actor->rot_y, parts[3].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, actor->rot_y, parts[7].world_mtx, NULL);
}

void birkin_g1_spawn_grenade_fx(BirkinG1Work *actor) {
    BirkinG1Part *parts;

    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x05040000, actor->rot_y, parts[2].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x13E8) | 0x05040000, actor->rot_y, parts[0].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x830) | 0x05040000, actor->rot_y, parts[15].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, actor->rot_y, parts[2].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x830) | 0x040F0000, actor->rot_y, parts[0].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x448) | 0x040F0000, actor->rot_y, parts[15].world_mtx, NULL);
}

void birkin_g1_spawn_rocket_fx(BirkinG1Work *actor) {
    BirkinG1Part *parts;

    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x3AF8) | 0x05040000, actor->rot_y, parts[2].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x2770) | 0x05040000, actor->rot_y, parts[0].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, actor->rot_y, parts[1].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, actor->rot_y, parts[3].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, actor->rot_y, parts[5].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1FA0) | 0x05040000, actor->rot_y, parts[8].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, actor->rot_y, parts[2].world_mtx, NULL);
    parts = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x17D0) | 0x040F0000, actor->rot_y, parts[0].world_mtx, NULL);
}

void birkin_g1_spawn_spark_fx(BirkinG1SparkFxActor *actor) {
    SVECTOR sv;
    BirkinG1Part *p;
    BirkinG1Part *q;

    p = actor->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0xFE28 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x06000000, actor->rot_y, p[2].world_mtx, &sv);

    p = actor->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x06000000, actor->rot_y, p[2].world_mtx, &sv);

    p = actor->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1BB8) | 0x06000000, actor->rot_y, p[0].world_mtx, &sv);

    p = actor->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1BB8) | 0x06000000, actor->rot_y, p[1].world_mtx, &sv);

    p = actor->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, actor->rot_y, p[13].world_mtx, &sv);

    p = actor->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, actor->rot_y, p[7].world_mtx, &sv);

    p = actor->parts;
    sv.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sv.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, actor->rot_y, p[4].world_mtx, &sv);

    q = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, actor->rot_y, q[1].world_mtx, (SVECTOR *)0);

    q = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, actor->rot_y, q[10].world_mtx, (SVECTOR *)0);

    q = actor->parts;
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 4) + 0x1000) | 0x040F0000, actor->rot_y, q[4].world_mtx, (SVECTOR *)0);
}

void birkin_g1_update_blood_spray(BirkinG1Actor *actor) {
    SVECTOR spawn_pos;
    SVECTOR base_ofs;
    USVECTOR step_ofs;
    MATRIX rot_mtx;
    u16 ang;

    switch (actor->spray_state.u) {
    case G1_SPRAY_IDLE:
        break;
    case G1_SPRAY_START:
        actor->spray_state.u = 2;
        actor->spray_step = 0;
        actor->spray_angle = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((BirkinG1DamageGameState *)g_game_state)->game_block.player_pos_x_lo, ((BirkinG1DamageGameState *)g_game_state)->game_block.player_pos_z_lo);
    case G1_SPRAY_ACTIVE:
        spawn_pos.vx = 0;
        ang = actor->spray_angle;
        spawn_pos.vz = 0;
        spawn_pos.vy = ang;
        gte_rot_matrix_yxz(&spawn_pos, &rot_mtx);
        spawn_pos.vx = -(actor->spray_step * 0x64);
        spawn_pos.vy = 0xC8;
        gte_apply_matrix_sv_asm(&rot_mtx, &spawn_pos, &base_ofs);
        spawn_pos.vx = -0x64;
        spawn_pos.vy = -0x1F4;
        spawn_pos.vz = 0;
        if ((u8)(actor->hit_zone % 3U) == 0) {
            spawn_pos.vy = 0x1F4;
        }
        gte_apply_matrix_sv_asm(&rot_mtx, &spawn_pos, &step_ofs);
        {
            BirkinG1BodyPart *p = actor->parts;
            spawn_pos.vx = actor->pos_x.s.lo + base_ofs.vx;
            spawn_pos.vy = p[2].pos_y.u.lo + base_ofs.vy;
            spawn_pos.vz = actor->pos_z.s.lo + base_ofs.vz;
        }
        {
            s32 d = 0x65C - (s32)(actor_rand_u8() & 0xFF);
            esp_spawn_basic((d - (actor->spray_step * 0x24)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = (u16)(step_ofs.vx + (actor->pos_x.s.lo + base_ofs.vx)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        spawn_pos.vz = (u16)(step_ofs.vz + (actor->pos_z.s.lo + base_ofs.vz)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            esp_spawn_basic(hi | (d - (actor->spray_step * 0x24)), (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        if (actor->spray_step == 1) {
            s16 ang2 = ang + 0x800;
            esp_spawn_basic(0x217D0, ang2, &k_gte_identity_mtx, &spawn_pos);
            esp_spawn_basic(0x20C18, ang2, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = actor->pos_x.s.lo + base_ofs.vx + (step_ofs.vx * 2);
        spawn_pos.vz = actor->pos_z.s.lo + base_ofs.vz + (step_ofs.vz * 2);
        {
            s32 d = 0x65C - (s32)(actor_rand_u8() & 0xFF);
            esp_spawn_basic((d - (actor->spray_step * 0x24)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = (u16)(actor->pos_x.s.lo + base_ofs.vx + ((s16)step_ofs.vx * 3)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        spawn_pos.vz = (u16)(actor->pos_z.s.lo + base_ofs.vz + ((s16)step_ofs.vz * 3)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            esp_spawn_basic(hi | (d - (actor->spray_step * 0x24)), (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = actor->pos_x.s.lo + base_ofs.vx + (step_ofs.vx * 4);
        spawn_pos.vz = actor->pos_z.s.lo + base_ofs.vz + (step_ofs.vz * 4);
        {
            s32 d = 0x65C - (s32)(actor_rand_u8() & 0xFF);
            esp_spawn_basic((d - (actor->spray_step * 0x24)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = (u16)(actor->pos_x.s.lo + base_ofs.vx + ((s16)step_ofs.vx * 5)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        spawn_pos.vz = (u16)(actor->pos_z.s.lo + base_ofs.vz + ((s16)step_ofs.vz * 5)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            esp_spawn_basic(hi | (d - (actor->spray_step * 0x24)), (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = actor->pos_x.s.lo + base_ofs.vx + ((s16)step_ofs.vx * 6);
        spawn_pos.vz = actor->pos_z.s.lo + base_ofs.vz + ((s16)step_ofs.vz * 6);
        {
            s32 d = 0x65C - (s32)(actor_rand_u8() & 0xFF);
            esp_spawn_basic((d - (actor->spray_step * 0x24)) | 0x10000, (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        actor->spray_step += 1;
        spawn_pos.vx = (u16)(actor->pos_x.s.lo + base_ofs.vx + ((s16)step_ofs.vx * 7)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        spawn_pos.vz = (u16)(actor->pos_z.s.lo + base_ofs.vz + ((s16)step_ofs.vz * 7)) - ((actor_rand_u8() & 0xFF) - 0x80U);
        {
            u32 r = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            s32 hi = (1 - (r & 1)) << 16;
            s32 d = 0x65C - (s32)(r2 & 0xFF);
            esp_spawn_basic(hi | (d - (actor->spray_step * 0x1E)), (s16)ang, &k_gte_identity_mtx, &spawn_pos);
        }
        if (actor->spray_step++ >= 0x11) {
            actor->spray_state.u = 0;
        }
        break;
    }
}

void birkin_g1_stub_a(void) {
}

void birkin_g1_die(BirkinG1Actor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1DieVec3s fx_pos;
    MATRIX rot_mtx;
    u16 ang;
    BirkinG1BodyPart *p;

    if ((actor->ai_flags & 0x10) && (actor->state.b.step == 0)) {
        p = &actor->parts[1];
        ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((BirkinG1DieGameState *)g_game_state)->player_pos_x_lo, ((BirkinG1DieGameState *)g_game_state)->player_pos_z_lo);
        fx_pos.vx = 0;
        fx_pos.vy = ang;
        fx_pos.vz = 0;
        gte_rot_matrix_yxz(&fx_pos, &rot_mtx);
        fx_pos.vx = 0x64;
        fx_pos.vy = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
        fx_pos.vz = 0x80 - (actor_rand_u8() & 0xFF);
        if (!((actor->hit_zone % 3U) & 0xFF)) {
            fx_pos.vx = 0x64;
            fx_pos.vy = 0x3BC - ((actor_rand_u8() & 0xFF) * 2);
        }
        gte_apply_matrix_sv_asm(&rot_mtx, &fx_pos, &fx_pos);
        fx_pos.vx += p->pos_x_lo;
        fx_pos.vy += p->pos_y.s.lo;
        fx_pos.vz += p->pos_z_lo;
        if (actor->state.b.sub_routine != 0x10) {
            esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x17D0) | 0x10000, (s16)ang, &k_gte_identity_mtx, &fx_pos);
            fx_pos.vy -= ((u8)(actor_rand_u8() & 0x3F)) - 0x40;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x17D0, (s16)ang, &k_gte_identity_mtx, &fx_pos);
            if (actor->state.b.sub_routine != 1) {
                sndmgr_queue_actor_sfx(8, actor);
            }
        }
        if (actor->hit_zone < 3) {
            if (actor->state.b.sub_routine == 9) {
                birkin_g1_spawn_grenade_fx(actor);
            }
            if (actor->state.b.sub_routine == 0x11) {
                birkin_g1_spawn_rocket_fx(actor);
            }
            if (actor->state.b.sub_routine == 0xA) {
                birkin_g1_spawn_fire_fx(actor);
            }
            if (actor->state.b.sub_routine == 0xB) {
                birkin_g1_spawn_acid_fx(actor);
            }
        }
        if (actor->state.b.sub_routine == 0xE) {
            birkin_g1_spawn_spark_fx((BirkinG1SparkFxActor *)actor);
        }
        if (actor->state.b.sub_routine == 5 || actor->state.b.sub_routine == 6) {
            actor->spray_state.s = 1;
        }
        if (actor->state.b.sub_routine == 0x10) {
            birkin_g1_spawn_fire_fx(actor);
        }
        actor->state.word = actor->saved_state_word;
        if (actor->state.h.id_pair == 0x109) {
            birkin_g1_retreat_jump_exec(actor, anim_hdr, anim_data);
            return;
        }
    }
    birkin_g1_die_counter_retreat((BirkinG1CounterRetreatActor *)actor, anim_hdr, anim_data);
}

void birkin_g1_die_counter_retreat(BirkinG1CounterRetreatActor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1CounterVec3s sv1;
    BirkinG1CounterVec3s sv2;
    MATRIX mat;

    actor->hp = 0;
    switch (actor->state.b.step) {
    case G1_DIE_COUNTER_INIT:
        actor->anim_cmd.w = ((0xA - (actor_same_facing_hemi(actor, &g_player_actor) & 0xFF)) << 0x18) + 0x300;
        actor->eyelid_state = 2;
        actor->state.b.step = 1;
        actor->eyelid_step = 0;
        actor->invuln_timer |= 0x80;
        actor->ai_flags |= 0x11;
        actor_set_defeated_flag(actor);
        if (actor->hit_zone < 3) {
            if (actor->state.b.sub_routine == 9) {
                birkin_g1_spawn_grenade_fx(actor);
            }
            if (actor->state.b.sub_routine == 0x11) {
                birkin_g1_spawn_rocket_fx(actor);
            }
            if (actor->state.b.sub_routine == 0xA) {
                birkin_g1_spawn_fire_fx(actor);
            }
            if (actor->state.b.sub_routine == 0xB) {
                birkin_g1_spawn_acid_fx(actor);
            }
        }
        if (actor->state.b.sub_routine == 0xE) {
            birkin_g1_spawn_spark_fx((BirkinG1SparkFxActor *)actor);
        }
        if ((u32)(actor->state.b.sub_routine - 5) < 2U) {
            actor->spray_state = 1;
        }
    case G1_DIE_COUNTER_FLINCH:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x400) != 0) {
            actor->anim_cmd.w = 0x11000700;
            actor->state.b.step = 2;
            actor->invuln_timer &= 0x7F;
        }
        actor_apply_local_vel_xz(actor, 0);
        break;
    case G1_DIE_COUNTER_ROAR:
        actor_turn_toward_xz(actor, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_z.w, 0x10);
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        actor_apply_local_vel_xz(actor, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x200) != 0) {
            actor->anim_cmd.w = 0x04210300;
            actor->state.b.step = 3;
            actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
            actor->swing_hit_flg = 0;
            sndmgr_queue_actor_sfx(3, actor);
        }
        break;
    case G1_DIE_COUNTER_SWING:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x400) != 0) {
            actor->state.word = 0x01090000;
        }
        actor_apply_local_vel_xz(actor, 0);
        if (actor->anim_cmd.b.b1 == 0x2E && actor->swing_hit_flg == 0) {
            actor->anim_cmd.w = 0x08000300;
            actor->swing_hit_flg = 1;
        }
        if (*actor->anim_event_ptr & 0x30000) {
            s32 hit;
            actor_turn_toward_xz(actor, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_z.w, 0x10);
            if (actor->swing_hit_flg != 0) {
                if (actor_calc_turn_step_xz(actor, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_x.w, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_z.w, 0x400) != 0) {
                    actor->rot_y += 0x80;
                }
            }
            sv1.vx = 0x1F4;
            sv1.vy = 0x183;
            sv1.vz = 0;
            sv2.vx = 0x44C;
            sv2.vy = 0x183;
            sv2.vz = 0;
            birkin_g1_get_pipe_matrix(actor, &mat);
            hit = 0;
            if (actor_offset_within_xz_dist(&mat, &g_player_pos, 0x384U, &sv1) != 0 ||
                actor_offset_within_xz_dist(&mat, &g_player_pos, 0x384U, &sv2) != 0) {
                hit = 1;
            }
            if (hit != 0 &&((BirkinG1CounterGameState *)g_game_state)->game_block.player_invuln_flg == 0) {
                s32 ang = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_x.h.lo, ((BirkinG1CounterGameState *)g_game_state)->game_block.player_pos_z.h.lo);
                s16 dir = ang - 0x400;
                s32 diff = ((((BirkinG1CounterGameState *)g_game_state)->game_block.player_rot_y - dir) + 0x400) & 0xFFF;
                u8 back = diff < 0x800;
                if (actor->swing_hit_flg != 0) {
                    back = diff >= 0x800;
                    dir = ang - 0xC00;
                }
                pl_apply_damage(0x1E, 1);
                g_player_state_word = ((back + 4) << 0x10) + 0x02000000;
                if (back == 0) {
                    ((BirkinG1CounterGameState *)g_game_state)->game_block.player_rot_y = dir + 0x800;
                }
                ((BirkinG1CounterGameState *)g_game_state)->game_block.player_grabber_actor = actor;
                ((BirkinG1CounterGameState *)g_game_state)->game_block.player_invuln_flg |= 0x80;
                ((BirkinG1CounterGameState *)g_game_state)->game_block.player_grapple_anim_a = actor->grapple_anim_a;
                ((BirkinG1CounterGameState *)g_game_state)->game_block.player_grapple_anim_b = actor->grapple_anim_b;
                sndmgr_queue_actor_sfx(6, actor);
            }
        }
        break;
    }
}

void birkin_g1_event(BirkinG1Work *actor) {
    ((BirkinG1VoidFn) (&k_birkin_g1_event_grab_tbl)[actor->state.b.b1])();
}

void birkin_g1_stub_b(void) {
}

void birkin_g1_stub_c(void) {
}

void birkin_g1_player_grab_update(BirkinG1Work *actor) {
    ((BirkinG1VoidFn) (&k_birkin_g1_event_grab_tbl)[actor->state.b.b1])();
}

void birkin_g1_player_hit_knockback(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->state.b.b2) {
    case G1_PL_KNOCKBACK_INIT:
        actor->state.b.b2 = 1;
        actor->anim_cmd.w = (actor->state.b.b1 << 0x18) + 0x300;
        ((BirkinG1PlayerHitGameState *)g_game_state)->event_flags |= 0x40;
        actor->room_flags = 1;
        actor->invuln_timer |= 0x80;
        if (actor->state.b.b1 == 0) {
            sndmgr_queue_sfx_3d(0x04000001, &actor->pos_x);
        } else {
            sndmgr_queue_sfx_3d(0x04010001, &actor->pos_x);
        }
    case G1_PL_KNOCKBACK_PLAY:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x400) != 0) {
            actor->state.w = 0x01000000;
            actor->room_flags = 0;
            actor->invuln_timer &= 0x7F;
            ((BirkinG1PlayerHitGameState *)g_game_state)->event_flags &= ~0x40;
        }
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}

void birkin_g1_player_slam_slide(BirkinG1Work *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->state.b.b2) {
    case G1_PL_SLIDE_INIT: {
        s32 v = 1 | (s32)(((u32)actor << 1) & 1U);
        actor->anim_cmd.w = 0x01060300;
        actor->state.b.b2 = v;
        actor->vel_x.s = 0x320;
        actor->vel_z = 0;
        ((BirkinG1PlayerSlideGameState *)g_game_state)->event_flags |= 0x40;
        actor->room_flags = v;
        actor->invuln_timer |= 0x80;
        sndmgr_queue_sfx_3d(0x04010001, &actor->pos_x, v);
    }
    case G1_PL_SLIDE_FLY:
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x400);
        actor->vel_x.s -= 0x96;
        if (actor->vel_x.s < 0x12C) {
            actor->vel_x.s = 0x12C;
        }
        break;
    case G1_PL_SLIDE_LAND_INIT:
        actor->anim_cmd.w = 0x02000300;
        actor->state.b.b2 = 3;
    case G1_PL_SLIDE_LAND:
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x400);
        actor->vel_x.s -= 0x14;
        if (actor->vel_x.s < 0) {
            actor->vel_x.s = 0;
        }
        break;
    case G1_PL_SLIDE_RECOVER:
        actor->state.w = 0x01000000;
        actor->room_flags = 1;
        actor->invuln_timer &= 0x7F;
        ((BirkinG1PlayerSlideGameState *)g_game_state)->event_flags &= ~0x40;
        break;
    }
    actor_apply_local_vel_xz(actor, 0x800);
}

void birkin_g1_player_death_update(BirkinG1Work *actor) {
    ((BirkinG1VoidFn) (&k_birkin_g1_pl_death_tbl)[actor->state.b.b1])();
}

void birkin_g1_player_smash_death(BirkinG1PlayerDeathActor *actor, s32 anim_hdr, s32 anim_data) {
    BirkinG1DeathBloodPart *p;

    switch (actor->step) {
        case G1_PL_SMASH_DEATH_INIT:
            actor->anim_cmd.word = 0x07000300;
            actor->step = 1;
            ((BirkinG1PlayerDeathGameState *)g_game_state)->event_flags |= 0x40;
            actor->room_flags = 1;
            actor->invuln_timer |= 0x80;
            ((BirkinG1PlayerDeathGameState *)g_game_state)->player_hp_state = -1;
            esp_spawn_basic(0x21000, actor->rot_y, actor->parts[8].world_mtx_raw, 0);
            sndmgr_queue_sfx_3d(0x04020001, actor->pos);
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
            if (actor->anim_cmd.bytes.b1 == 0x17) {
                sndmgr_queue_sfx_3d(0x04030001, actor->pos);
            }
            if (actor->anim_cmd.bytes.b1 < 10) {
                p = &actor->parts[0];
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | 0x1000, actor->rot_y, p->world_mtx_raw, 0);
                p = &actor->parts[0];
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | 0x1000, actor->rot_y, p[8].world_mtx_raw, 0);
            }
            if (actor->anim_cmd.bytes.b1 == 5) {
                p = &actor->parts[8];
                p->flags |= 0x80;
                p->blood_delay = 0x40;
                p->blood_color = 0x202030;
                p = &actor->parts[0];
                p->blood_delay = 0x80;
                p->blood_color = 0x101030;
                p->flags |= 0x80;
            }
            if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x400) != 0) {
                actor->step = 2;
                actor->flags |= 2;
            }
            break;
        case G1_PL_SMASH_DEATH_DONE:
            break;
    }
}

void birkin_g1_update_eyeball_uv(s32 actor, s32 eye_part) {
    s16 old_x = g_birkin_g1_eye_uv_acc_x;
    s16 old_y = g_birkin_g1_eye_uv_acc_y;
    BirkinG1EyeUvPolyIds c7 = k_birkin_g1_eye_uv_poly_ids;
    BirkinG1EyeAllPolyIds c15 = *(BirkinG1EyeAllPolyIds *)k_birkin_g1_eye_poly_ids;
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
    actor_scroll_part_tex_uv(eye_part, dy, dx, g_em_eyeball_tex_slot);
}

void birkin_g1_step_face_anim(BirkinG1Work *actor, s32 head_part, BirkinG1FaceAnimKey *anim_keys) {
    BirkinG1FacePolyGrpA poly_grp_a = k_birkin_g1_face_poly_grp_a;
    BirkinG1FacePolyGrpB poly_grp_b = k_birkin_g1_face_poly_grp_b;
    BirkinG1FacePolyGrpC poly_grp_c = k_birkin_g1_face_poly_grp_c;
    u8 pose_id;
    u8 duration;
    BirkinG1FaceAnimKey *key;

    key = (BirkinG1FaceAnimKey *)((u32)(actor->face_anim_idx * sizeof(BirkinG1FaceAnimKey)) + (u32)anim_keys);
    pose_id = key->pose;
    if (pose_id != 0xFF) {
        duration = key->duration;
        if (duration == 0xFF) {
            actor->face_anim_timer = 0U;
            actor->face_anim_idx = 0U;
            return;
        }
        if (actor->face_anim_timer != 0) {
            actor->face_anim_timer -= 1;
            return;
        }
        actor->face_anim_timer = duration;
        actor->face_anim_pose = pose_id;
        actor->face_anim_idx += 1;
    }
}

void birkin_g1_update_eyelid_morph(BirkinG1Work *actor, void *eye_part) {
    k_birkin_g1_eyelid_morph_tbl[actor->eyelid_state](actor);
}

void birkin_g1_eyelid_idle(void) {
}

void birkin_g1_eyelid_blink(BirkinG1Work *actor, BirkinG1Part *eye_part) {
    BirkinG1MorphWeights *p;

    switch (actor->eyelid_step) {
    case G1_EYELID_BLINK_CLOSE:
        eye_part->morph->weight_b.u += 0x400;
        if (eye_part->morph->weight_b.s >= 0x1001) {
            eye_part->morph->weight_b.u = 0x1000;
            actor->eyelid_step = 1;
            actor->eyelid_speed = 0;
            g_birkin_g1_eye_uv_target_y = 0xE - ((u32)(actor_rand_u8() & 0xFF) % 28U);
            g_birkin_g1_eye_uv_target_x = 0xE - ((u32)(actor_rand_u8() & 0xFF) % 28U);
        }
        break;
    case G1_EYELID_BLINK_OPEN:
        p = eye_part->morph;
        p->weight_b.u -= actor->eyelid_speed;
        actor->eyelid_speed += 0x64;
        if (eye_part->morph->weight_b.s < 0) {
            eye_part->morph->weight_b.u = 0;
            actor->eyelid_state = 0;
            actor->eyelid_step = 0;
            g_birkin_g1_eye_uv_target_y = 0;
            g_birkin_g1_eye_uv_target_x = 0;
        }
        break;
    }
    morph_anim_eval_part_and_bones(actor, eye_part);
}

void birkin_g1_eyelid_twitch(BirkinG1Work *actor, BirkinG1Part *eye_part) {
    BirkinG1MorphWeights *p;

    switch (actor->eyelid_step) {
    case G1_EYELID_TWITCH_CLOSE:
        eye_part->morph->weight_b.u += 0x400;
        if (eye_part->morph->weight_b.s >= 0xC01) {
            eye_part->morph->weight_b.u = 0xC00;
            actor->eyelid_step = 1;
            actor->eyelid_speed = 0;
            actor->eyelid_counter = 3;
        }
        break;
    case G1_EYELID_TWITCH_OPEN:
        p = eye_part->morph;
        p->weight_b.u -= 0x1F4;
        actor->eyelid_speed += 0x64;
        if (--actor->eyelid_counter == -1) {
            actor->eyelid_counter = 3;
            actor->eyelid_step = 2;
        }
        break;
    case G1_EYELID_TWITCH_SHUT:
        p = eye_part->morph;
        p->weight_b.u += 0x1F4;
        actor->eyelid_speed -= 0x64;
        if (--actor->eyelid_counter == -1) {
            actor->eyelid_counter = 3;
            actor->eyelid_step = 1;
        }
        break;
    }
    g_birkin_g1_eye_uv_target_y = 0xE - ((u32)(actor_rand_u8() & 0xFF) % 28U);
    g_birkin_g1_eye_uv_target_x = 0xE - ((u32)(actor_rand_u8() & 0xFF) % 28U);
    morph_anim_eval_part_and_bones(actor, eye_part);
}

s32 birkin_g1_pulse_organ_morph(BirkinG1Work *actor, BirkinG1Part *organ_part) {
    switch (actor->state.b.b1) {
    case G1_ORGAN_PULSE_INIT:
        actor->phase_timer.s = 0x200;
        actor->state.b.b1 = 1;
    case G1_ORGAN_PULSE_EXPAND:
        organ_part->morph->weight_a.u -= actor->phase_timer.u;
        organ_part->morph->weight_b.u += actor->phase_timer.u;
        if (organ_part->morph->weight_b.s > 0x624) {
            actor->phase_timer.s -= 0x40;
            if (actor->phase_timer.s < 0xC0) {
                actor->state.b.b1 = 2;
                actor->phase_timer.s = 0xC0;
            }
        } else {
            actor->phase_timer.s += 0x40;
            if (actor->phase_timer.s > 0x180) {
                actor->phase_timer.s = 0x180;
            }
        }
        break;
    case G1_ORGAN_PULSE_CONTRACT:
        organ_part->morph->weight_a.u += actor->phase_timer.u;
        organ_part->morph->weight_b.u -= actor->phase_timer.u;
        if (organ_part->morph->weight_b.s < 0x200) {
            actor->phase_timer.s -= 0x30;
            if (actor->phase_timer.s < 0x90) {
                actor->state.b.b1 = 1;
                actor->phase_timer.s = 0x100;
            }
        } else {
            actor->phase_timer.s += 0x30;
            if (actor->phase_timer.s > 0x100) {
                actor->phase_timer.s = 0x100;
            }
        }
        break;
    }
    return morph_anim_eval_part_and_bones(actor, organ_part);
}

void birkin_g1_get_pipe_matrix(BirkinG1Work *actor, s32 out_mtx) {
    u8 *local_mtx;
    BirkinG1Part *parts;

    local_mtx = actor->local_mtx;
    parts = actor->parts;
    gte_rot_matrix_yxz(&actor->rot_x, local_mtx);
    gte_comp_matrix_asm(local_mtx, parts[0].local_mtx, out_mtx);
    gte_comp_matrix_asm(out_mtx, parts[1].local_mtx, out_mtx);
    gte_comp_matrix_asm(out_mtx, parts[2].local_mtx, out_mtx);
    gte_comp_matrix_asm(out_mtx, parts[4].local_mtx, out_mtx);
    gte_comp_matrix_asm(out_mtx, parts[5].local_mtx, out_mtx);
    gte_comp_matrix_asm(out_mtx, parts[6].local_mtx, out_mtx);
}
