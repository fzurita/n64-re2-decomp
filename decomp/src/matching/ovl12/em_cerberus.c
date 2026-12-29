/* Merged Pure-C TU: ovl12/ovl12_mod_01 (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

enum CerberusSpawnType {
    CERB_SPAWN_IDLE_A     = 0,
    CERB_SPAWN_IDLE_B     = 1,
    CERB_SPAWN_RUN_A      = 2,
    CERB_SPAWN_IDLE_C     = 4,
    CERB_SPAWN_RUN_B      = 6,
    CERB_SPAWN_FEAST      = 7,
    CERB_SPAWN_REST       = 8,
    CERB_SPAWN_PATROL     = 9,
    CERB_SPAWN_LYING_WAIT = 0x2003
};

enum CerberusWanderSubState {
    CERB_WANDER_INIT      = 0,
    CERB_WANDER_WALK      = 1,
    CERB_WANDER_PAUSE     = 2,
    CERB_WANDER_TURN_ZONE = 3
};

enum CerberusBounceSubState {
    CERB_BOUNCE_INIT = 0,
    CERB_BOUNCE_AIR  = 1,
    CERB_BOUNCE_LAND = 2
};

enum CerberusCorpseSubState {
    CERB_CORPSE_INIT = 0,
    CERB_CORPSE_WALK = 1,
    CERB_CORPSE_WAIT = 2
};

enum CerberusFeastSubState {
    CERB_FEAST_INIT        = 0,
    CERB_FEAST_EAT         = 1,
    CERB_FEAST_ALERT_DELAY = 2
};

enum CerberusSnarlSubState {
    CERB_SNARL_INIT = 0,
    CERB_SNARL_PLAY = 1
};

enum CerberusCircleSubState {
    CERB_CIRCLE_INIT      = 0,
    CERB_CIRCLE_RUN       = 1,
    CERB_CIRCLE_ALIGN     = 2,
    CERB_CIRCLE_WAIT_WALL = 3
};

enum CerberusWinJumpSubState {
    CERB_WINJUMP_WAIT = 0,
    CERB_WINJUMP_INIT = 1,
    CERB_WINJUMP_PREP = 2
};

enum CerberusSlideSubState {
    CERB_SLIDE_DOWN    = 0,
    CERB_SLIDE_STANDUP = 1,
    CERB_SLIDE_RECOVER = 2
};

enum CerberusBloodPoolState {
    CERB_BLOOD_INIT   = 0,
    CERB_BLOOD_EXPAND = 1,
    CERB_BLOOD_DONE   = 2
};

enum CerberusPlDeathState {
    CERB_PLDEATH_INIT = 0,
    CERB_PLDEATH_PLAY = 1
};

typedef struct {
    u8 zone;
    u8 air_flag;
    union {
        u16 u;
        s16 s;
    } stuck_timer;
    u8 turn_flag;
    u8 bypass_timer;
    u8 pad_06[2];
    u8 ground_flag;
    u8 pad_09[2];
    u8 status_bits;
    s16 turn_rate;
    u8 pad_0E[7];
    u8 no_howl_flag;
    u8 pad_16[2];
    u8 stall_count;
} CerberusChaseSub;

typedef struct {
    u8 pad_00[0x28];
    u8 pos_block[0x1CA];
    s16 hp;
} CerberusTargetActor;

typedef struct {
    s32 flags;
    u8 pad_04[0x5C];
    s32 tint_color;
    u8 pad_64[0xCC];
    u16 gib_rot;
    s16 vel_y;
    s16 vel_z;
    s16 gravity;
    s16 pitch_vel;
    s16 pad_13A;
    s16 bounce_vel;
    u8 pad_13E[0x3A];
} CerberusBodyPart;

typedef struct {
    u8 pad0[0x19A60];
    s32 event_flg;
} CerberusMainGameState;
typedef struct {
    u8 pad0[0x4];
    u8 routine_0;
    u8 pad5[0x8];
    u8 em_flags_hi;
    u8 padE[0x1A];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    s16 spawn_x;
    s16 spawn_y;
    s16 spawn_z;
    u8 pad3A[0x16A];
    s32 anim_chunk_ptr;
    u8 pad1A8[0x70];
    s32 anim_delta_ptr;
    u8 pad21C[0x53];
    u8 invuln_timer;
    u8 pad270[0x5C];
    u8 ai_step_a;
    u8 ai_step_b;
    u8 ai_step_c;
} CerberusMainActor;
typedef struct {
    u8 pad00[0x130];
    s16 ik_param_0;
    s16 ik_param_1;
    s16 ik_param_2;
    s16 ik_param_3;
    s16 ik_param_4;
    s16 ik_param_5;
    u8 pad13C[0x3C];
} CerberusInitPart;
typedef struct {
    u32 be_flg;
    union {
        u32 w;
        struct {
            u8 routine_0;
            u8 routine_1;
            u8 routine_2;
            u8 routine_3;
        } b;
    } st;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x100];
    s16 col_radius_x;
    s16 col_radius_z;
    s16 col_center_x;
    s16 col_center_z;
    s16 col_y_min;
    u8 pad136[0x2];
    s16 col_half_d;
    s16 col_y_max;
    u8 pad13C[0x1A];
    s16 dmg_radius;
    u8 pad158[0x52];
    u16 type_flags;
    u8 pad1AC[0x34];
    s16 move_spd;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[0x2];
    u32 anim_state;
    u8 pad1EC;
    u8 dmg_dir;
    u8 dmg_zone;
    u8 dmg_type;
    u8 pad1F0[0x2];
    u16 hp;
    u8 pad1F4[0x12];
    u8 se_flg;
    u8 pad207;
    u8 shadow_slot[0x2C];
    CerberusInitPart *parts;
    u8 pad238[0x18];
    void *target_actor;
    u8 pad254[0x8];
    u8 ik_flg;
    u8 head_part_idx;
    u8 pad25E[0x6];
    s16 neck_rot_x;
    u8 pad266[0x2];
    s16 neck_rot_y;
    u8 pad26A[0x2];
    s16 neck_rot_z;
    u8 pad26E[0x16];
    u32 ai_mode;
    u8 pad288[0x2];
    s16 shadow_radius;
    u8 pad28C[0x28];
    u32 sub_data[12];
} CerberusInitActor;
typedef struct {
    u8 pad0[0x183D8];
    void *rdt_em_ptr;
    u8 pad1[0x19A3C - 0x183DC];
    u32 sys_flags;
} CerberusInitGameState;
typedef struct {
    u8 pad0[0x19A78];
    u16 pl_status_flg;
    u16 hud_flg;
    u8 pad1[0x19C22 - 0x19A7C];
    u8 pl_floor_no;
} CerberusThinkGameState;
typedef struct {
    u8 pad0[2];
    u16 offset_val;
} CerberusWalkOffset;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} CerberusWalkTarget;
typedef struct {
    s32 be_flg;
    u8 pad04[1];
    s8 routine_1;
    union {
        s16 half;
        struct {
            u8 routine_2;
            u8 routine_3;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    u16 cdir_y;
    u8 pad68[0x178];
    s16 move_spd;
    u8 pad1E2[2];
    s16 vel_z;
    u8 pad1E6[0x20];
    s8 se_flg;
    u8 pad207[0x55];
    u8 ik_flg;
    u8 pad25D[3];
    s16 dest_x;
    s16 dest_z;
    u8 pad264[0xB];
    u8 invuln_timer;
    u8 pad270[0x1C];
    u32 target_dist;
    u8 pad290[0x25];
    s8 air_flag;
    u8 pad2B6[5];
    u8 status_bits;
    u8 pad2BC[8];
    s16 walk_ofs_x;
    s16 walk_ofs_z;
    u8 pad2C8[1];
    s8 howl_flag;
} CerberusWalkActor;
typedef struct {
    u8 pad0[0x19A78];
    u16 pl_status_flg;
    u16 hud_flg;
} CerberusWalkGameState;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
} CerberusRunTarget;
typedef struct {
    u8 zone;
    u8 pad01[0x16];
    u8 stall_count;
} CerberusRunSub;
typedef struct {
    u8 pad00[5];
    s8 routine_1;
    union {
        s16 half;
        struct {
            u8 routine_2;
            u8 routine_3;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 cdir_y;
    u8 pad68[0x18E];
    s16 aux_counter;
    u8 pad1F8[0xE];
    s8 se_flg;
    u8 pad207[0x59];
    s16 dest_x;
    s16 dest_z;
    u8 pad264[0x50];
    CerberusRunSub sub;
    u8 ai_step_a;
} CerberusRunActor;
typedef struct {
    u8 pad0[0x38];
    s16 *floor_data;
} CerberusRoomFloorData;
typedef struct {
    u8 pad0[0x1827C];
    CerberusRoomFloorData *rdt_hdr;
    u8 pad18280[0x1ABC];
    CerberusRunTarget *partner_ptr;
} CerberusRunGameState;
typedef struct {
    u8 pad0[0x19A78];
    u16 pl_status_flg;
} CerberusJumpGameState;
typedef struct {
    u32 be_flg;
    u8 pad4[3];
    u8 routine_3;
    u8 pad8[0x24];
    s32 pos_y;
    u8 pad30[0x1B2];
    u16 vel_y;
    u8 pad1E4[5];
    u8 anim_frame;
    u8 pad1EA[0x74];
    s16 ground_y;
    u8 pad260[0x55];
    s8 air_flag;
} CerberusJumpActor;
typedef struct {
    u8 pad00[1];
    s8 air_flag;
    u8 pad02[3];
    u8 bypass_timer;
    s8 sub_flag_6;
    s8 sub_flag_7;
} CerberusLungeSub;
typedef struct {
    u32 be_flg;
    u8 pad04;
    u8 routine_1;
    union {
        s16 h;
        struct {
            u8 routine_2;
            u8 routine_3;
        } b;
    } routine_2;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x36];
    u16 cdir_y;
    u8 pad68[0x178];
    s16 move_spd;
    u16 vel_y;
    u8 pad1E4[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_state;
    u8 pad1EC[8];
    s16 ai_timer;
    u8 pad1F6[0x68];
    s16 ground_y;
    u8 pad260[0x54];
    CerberusLungeSub sub_data;
} CerberusLungeActor;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
    u8 pad8[0x1E0];
    s32 anim_state;
    u8 pad1EC[8];
    s16 ai_timer;
    u8 pad1F6[0x96];
    u32 target_dist;
    u8 pad290[0x33];
    u8 death_flag;
} CerberusLungeTarget;
typedef struct {
    u8 pad0[0x19A78];
    u16 pl_status_flg;
    u16 hud_flg;
    u8 pad19A7C[0x2C0];
    CerberusLungeTarget *partner_ptr;
} CerberusLungeGameState;
typedef struct {
    u8 pad0[0x19D3C];
    void *partner_ptr;
} CerberusBitePtrGameState;
typedef struct {
    u32 flags;
    u8 pad04[0x12C];
    u32 ik_param_0;
    u32 ik_param_2;
    u8 pad138[0x40];
} CerberusBitePart;
typedef struct {
    u8 pad0[7];
    s8 sub_flag_7;
    u8 ground_flag;
} CerberusBiteSub;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
    u8 actor_id;
    u8 pad09[0x5D];
    u16 cdir_y;
    u8 pad68[0x1BC];
    s32 grapple_data_a;
    s32 grapple_data_b;
    u8 pad22C[8];
    CerberusBitePart *parts;
    u8 pad238[0x18];
    void *target_actor;
    u8 pad254[0x1B];
    u8 invuln_timer;
} CerberusPlayerWork;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x1A3C];
        u32 sys_flags;
        u8 pad1A40[0x38];
        u16 pl_status_flg;
        u8 pad1A7A[6];
        CerberusPlayerWork pl;
    } s18000;
} CerberusBiteGameState;
typedef struct {
    u8 pad0[4];
    u8 routine_0;
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x36];
    u16 cdir_y;
    u8 pad68[0x178];
    s16 move_spd;
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_state;
    u8 pad1EC[0x1A];
    s8 se_flg;
    u8 pad207[0x1D];
    s32 grapple_data_a;
    s32 grapple_data_b;
    u8 pad22C[8];
    CerberusBitePart *parts;
    u8 pad238[0x26];
    s16 ground_y;
    u8 pad260[0x54];
    CerberusBiteSub sub_data;
} CerberusBiteActor;
typedef struct {
    u8 pad0[6];
    s16 routine_23;
    u8 pad08[0x1E1];
    u8 anim_frame;
    u8 pad1EA[0xCB];
    s8 air_flag;
    u8 pad2B6[5];
    s8 status_bits;
} CerberusBiteAltActor;
typedef struct {
    u8 pad0[0x19A5C];
    s32 status_flg;
    u8 pad1[0x19D3C - 0x19A60];
    void *partner_ptr;
} CerberusAlertGameState;
typedef struct {
    u8 pad0[0x19A78];
    u16 pl_status_flg;
    u16 hud_flg;
    u8 pad19A7C[0x1F6];
    s16 pl_hp;
} CerberusHowlGameState;
typedef struct {
    u8 pad0[0x4];
    u32 routine_word;
} CerberusPlayerState;
typedef struct {
    u8 pad0[0x6];
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } routine_2;
    u8 pad8[0x1E0];
    s32 anim_state;
    u8 pad1EC[0x8];
    s16 ai_timer;
    u8 pad1F6[0x1E];
    s32 *anim_snd_flags;
    u8 pad218[0x74];
    u32 target_dist;
    u8 pad290[0x25];
    s8 air_flag;
    u8 pad2B6[0x5];
    s8 status_bits;
    u8 pad2BC[0xD];
    s8 howl_flag;
} CerberusHowlActor;
typedef struct {
    s32 be_flg;
    u8 pad4[2];
    s16 routine_2;
    u8 pad8[0x1D8];
    s16 move_spd;
    u8 pad1E2[0x12];
    u16 ai_timer;
    u8 pad1F6[0x66];
    u8 ik_flg;
    u8 pad25D[0x12];
    u8 invuln_timer;
    u8 pad270[0x45];
    s8 air_flag;
    u8 pad2B6[0x14];
    s8 stagger_flag;
} CerberusStaggerActor;
typedef struct {
    u8 pad[0x19C22];
    u8 pl_floor_no;
} CerberusFloorGameState;
typedef struct {
    u8 pad[0x19AE6];
    u16 pl_cdir_y;
} CerberusCamGameState;
typedef struct {
    u8 pad0[1];
    u8 air_flag;
    u8 pad2[5];
    s8 sub_flag_7;
    s8 ground_flag;
    u8 pad9[2];
    u8 status_bits;
    u8 padC[9];
    u8 no_howl_flag;
} CerberusAttackSub;
typedef struct {
    u8 pad0[4];
    u8 routine_0;
    u8 routine_1;
    s16 routine_2;
    u8 pad8[0x5E];
    u16 cdir_y;
    u8 pad68[0x142];
    u16 type_flags;
    u8 pad1AC[0x34];
    s16 move_spd;
    u8 pad1E2[6];
    s32 anim_state;
    u8 pad1EC[8];
    u16 ai_timer;
    s16 aux_counter;
    u8 pad1F8[0x64];
    u8 ik_flg;
    u8 pad25D[0x57];
    CerberusAttackSub sub;
} CerberusAttackActor;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine_word;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x176];
    u16 type_flags;
    u8 pad1AC[0x3C];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_state;
    u8 pad1EC[8];
    s16 ai_timer;
    s16 aux_counter;
    u8 pad1F8[0x77];
    u8 invuln_timer;
    u8 pad270[0x4C];
    u8 turn_rate;
    u8 pad2BD[2];
    u8 knockdown_timer;
    u8 pad2C0[3];
    u8 death_flag;
    u8 pad2C4[5];
    u8 howl_flag;
} CerberusKnockdownActor;
typedef struct {
    u8 pad[0x19D3C];
    CerberusKnockdownActor *partner_ptr;
} CerberusKnockdownGameState;
typedef struct {
    u8 pad[0x19A3C];
    s32 sys_flags;
} CerberusDmgGameState;
typedef struct {
    s32 be_flg;
    u8 pad4[3];
    u8 routine_3;
    u8 pad8[0x1E5];
    s8 dmg_dir;
    s8 dmg_zone;
    s8 dmg_type;
    u8 pad1F0[2];
    s16 hp;
    u8 pad1F4[0x7B];
    u8 invuln_timer;
} CerberusDamageActor;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    u8 pad6;
    u8 routine_3;
    u8 pad8[0x5E];
    u16 cdir_y;
    u8 pad68[0x178];
    s16 move_spd;
    u8 pad1E2[0x12];
    s16 ai_timer;
    u8 pad1F6[0x10];
    s8 se_flg;
    u8 pad207[0xB8];
    u8 knockdown_timer;
} CerberusFlinchActor;
typedef struct {
    u8 pad0[1];
    u8 air_flag;
    u8 pad2[8];
    u8 sub_flag_a;
} CerberusDeathSub;
typedef struct {
    u8 pad0[5];
    s8 routine_1;
    s16 routine_2;
    u8 pad8[0x1E0];
    s32 anim_state;
    u8 pad1EC[0x82];
    u8 hit_part_idx;
    u8 pad26F[0x45];
    CerberusDeathSub sub;
    u8 pad2BF[0x4];
    u8 death_flag;
} CerberusDeathActor;
typedef struct {
    u8 pad[0x1962];
    u8 save_hi_flag;
} CerberusSaveHiState;
typedef struct {
    u8 pad0[4];
    u16 radius_x;
    u16 radius_z;
} CerberusShadowSlot;
typedef struct {
    u8 pad0[9];
    u8 sub_flag_9;
} CerberusShadowSub;
typedef struct {
    u8 pad0[0x207];
    s8 shadow_state;
    CerberusShadowSlot *shadow_slot;
    u8 pad20C[0xA8];
    CerberusShadowSub sub;
} CerberusShadowActor;
typedef struct {
    u8 pad0[0x19D3C];
    void *partner_ptr;
} CerberusDeadGameState;
typedef struct {
    u8 pad0[0x2];
    s16 stuck_timer;
    u8 pad4[0x2];
    u8 sub_flag_6;
    u8 pad7[0x8];
    u8 sub_flag_f;
} CerberusIdleSub;
typedef struct {
    u8 pad0[0x4C];
    s32 world_x;
    u8 pad50[0x128];
} CerberusIdlePart;
typedef struct CerberusIdleActor {
    u32 be_flg;
    u8 pad04[0x2];
    s16 routine_2;
    u8 actor_id;
    u8 pad09[0x1F];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 cdir_y;
    u8 pad68[0x13A];
    u8 floor_no;
    u8 pad1A3[0x3D];
    s16 move_spd;
    u8 pad1E2[0x10];
    s16 hp;
    u8 pad1F4[0x40];
    CerberusIdlePart *parts;
    u8 pad238[0x26];
    s16 ground_y;
    u8 pad260[0xF];
    u8 invuln_timer;
    u8 pad270[0x44];
    CerberusIdleSub sub;
} CerberusIdleActor;
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flags;
    u8 pad19A40[0x2FC];
    CerberusIdleActor *partner_ptr;
} CerberusIdleGameState;
typedef struct {
    u8 pad[0x19A5C];
    s32 status_flg;
} CerberusAuxGameState;
typedef struct {
    u8 pad0[0x2BA];
    u8 aux_flag_a;
    u8 pad2BB[0xD];
    u8 fx_state;
} CerberusAuxActor;
typedef struct {
    u8 pad0[7];
    u8 sub_flag_7;
} CerberusFxSub;
typedef struct {
    u8 pad0[0x38];
    u8 world_mat[0x16];
    s16 world_x_lo;
    u8 pad50[2];
    s16 world_y_lo;
    u8 pad54[2];
    s16 world_z_lo;
    u8 pad58[0x120];
} CerberusFxPart;
typedef struct {
    u8 pad0[0x66];
    s16 cdir_y;
    u8 pad68[0x1CC];
    u8 *parts;
    u8 pad238[0x7C];
    CerberusFxSub sub;
} CerberusFxActor;
typedef struct {
    u8 fx_flags;
    u8 fx_subtype;
    u16 angle_spread;
    u16 fx_param;
} CerberusFxDesc;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} CerberusVec3s;
typedef struct {
    u8 pad[0x19D3C];
    void *partner_ptr;
} CerberusFxGameState;
typedef struct {
    u8 pad[0x19D3C];
    s32 *partner_ptr;
} CerberusTargetPtrGameState;
typedef struct {
    u8 pad0[0x19A78];
    u16 pl_status_flg;
    u8 pad1[0x19C22 - 0x19A7A];
    u8 pl_floor_no;
} CerberusFloorStatusGameState;
typedef struct {
    u8 pad[0x19A78];
    u16 pl_status_flg;
} CerberusStatusGameState;
typedef struct {
    u8 pad0[0x19A5C];
    s32 status_flg;
    u8 pad1[0x19D3C - 0x19A60];
    s32 *partner_ptr;
} CerberusEndGameState;

extern void (*k_cerberus_main_state_tbl[])(CerberusMainActor *, s32, s32);
extern u16 k_cerberus_hp_normal_tbl[];
extern u16 k_cerberus_hp_easy_tbl[];
extern u8 k_cerberus_init_ai_state_tbl[];
extern s32 k_cerberus_ai_state_tbl;
extern u8 k_cerberus_wander_delay_tbl[];
extern CerberusWalkOffset k_cerberus_walk_offset_tbl[];
extern s32 k_cerberus_run_substate_tbl;
extern u16 k_cerberus_run_dist_tbl[];
extern u8 k_cerberus_circle_delay_tbl[];
extern s32 k_cerberus_lunge_substate_tbl;
extern s32 k_cerberus_rest_substate_tbl;
extern u8 k_cerberus_rest_delay_tbl[];
extern u8 k_cerberus_maul_pl_parts_tbl[];
extern u8 k_cerberus_snarl_anim_tbl[];
extern s32 k_cerberus_win_jump_tbl;
extern s32 k_cerberus_fence_jump_tbl;
extern s32 k_cerberus_drop_in_tbl;
extern s32 k_cerberus_damage_weapon_tbl[];
extern s32 k_cerberus_damage_std_tbl;
extern u16 k_cerberus_damage_stun_tbl[];
extern s32 k_cerberus_damage_combo_tbl;
extern s32 k_cerberus_damage_launch_tbl;
extern void (*k_cerberus_die_weapon_tbl[])(void *);
extern void (*k_cerberus_die_std_weapon_tbl[])(void *);
extern void (*k_cerberus_die_std_sub_tbl[])(void *);
extern s32 k_cerberus_die_midair_tbl;
extern CerberusSaveHiState g_game_state_save_hi;
extern u8 k_cerberus_gib_part_ids[];
extern s32 k_cerberus_die_blast_tbl;
extern s32 k_cerberus_die_spark_tbl;
extern u8 k_cerberus_run_lean_anim_tbl[];
extern s32 k_gte_identity_mtx;
extern CerberusFxDesc k_cerberus_fx_desc_tbl[];

extern void col_resolve_actor_all(CerberusMainActor *);
extern void col_check_actor_bg(CerberusMainActor *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 em_util_find_active_by_type();
extern s32 gte_sqrt_u32(s32);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void shadow_set_slot_color(CerberusShadowSlot *, s32);
extern s32 ik_update_head_yaw_only();
extern s32 actor_within_xz_dist(void *, void *, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 partner_ai_apply_damage(CerberusIdleActor *, s32, s32);
extern void esp_spawn_basic(u32, s16, void *, CerberusVec3s *);
void cerberus_init_jump_arc(void *arg0, s16 arg1, s16 arg2);
s32 cerberus_update_jump_physics(s32 arg0, s32 arg1, s32 arg2);
s32 cerberus_update_land_physics(CerberusJumpActor *arg0, s32 arg1, s32 arg2);
void cerberus_maul_bite(CerberusBiteActor *arg0, s32 arg1, s32 arg2);
s32 cerberus_maul_finish(s32 arg0, s32 arg1, s32 arg2);
void cerberus_feast_eat(CerberusHowlActor *arg0, s32 arg1, s32 arg2);
void cerberus_taunt_snarl(void *arg0, s32 arg1, s32 arg2);
void cerberus_taunt_circle(void *arg0, s32 arg1, s32 arg2);
void cerberus_damage_combo_dispatch(void *arg0, s32 arg1, s32 arg2);
void cerberus_damage_combo_init(void *arg0, s32 arg1, s32 arg2);
void cerberus_set_hurtbox_size(void *arg0, s32 arg1);
void cerberus_spawn_body_gibs(void *arg0);
void cerberus_expand_blood_pool(CerberusShadowActor *arg0);
void cerberus_pl_death_mauled(void *arg0, s32 arg1, s32 arg2);
s32 cerberus_update_shadow(s32 arg0);
void cerberus_accel_speed(void *arg0, s32 arg1, s32 arg2);
void cerberus_decel_speed(void *arg0, s32 arg1, s32 arg2);
void cerberus_set_run_lean_anim(void *arg0, s16 arg1);
s32 cerberus_check_lunge_range(void *arg0);
s32 cerberus_check_bite_targets(CerberusAuxActor *arg0);
void cerberus_spawn_fx(CerberusFxActor *arg0, u8 arg1, u8 arg2);
void cerberus_set_target_damage_state(s32 arg0, s32 arg1);
void cerberus_set_target_death_state(s32 arg0);
void cerberus_check_zone_change(void *arg0);
void cerberus_check_corpse_alert(s32 arg0);
void *cerberus_select_target(void *arg0);

void cerberus_update(CerberusMainActor *arg0) {
    extern CerberusMainGameState g_game_state;

    if (g_game_state.event_flg & 0x20000000) {
        return;
    }
    if (arg0->invuln_timer & 0x7F) {
        arg0->invuln_timer--;
    }
    if (arg0->ai_step_c != 0) {
        arg0->ai_step_c--;
    }
    k_cerberus_main_state_tbl[arg0->routine_0](arg0, arg0->anim_chunk_ptr, arg0->anim_delta_ptr);
    col_resolve_actor_all(arg0);
    col_check_actor_bg(arg0, 0x400);
    if ((arg0->pos_x == arg0->spawn_x && arg0->pos_z == arg0->spawn_z) || arg0->em_flags_hi != 0xFF) {
        arg0->ai_step_a++;
    } else {
        arg0->ai_step_a = 0;
    }
}

void cerberus_init(CerberusInitActor *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_actor;

    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(CerberusInitActor *, s32, s32, s32);
    extern CerberusInitGameState g_game_state;

    u8 *s2 = (u8 *)arg0->sub_data;
    u32 i;
    u32 r;

    arg0->st.w = 0x01000000;
    arg0->neck_rot_z = 0;
    arg0->neck_rot_y = 0;
    arg0->neck_rot_x = 0;
    for (i = 0; i < 12; i++) {
        arg0->sub_data[i] = 0;
    }

    r = actor_rand_u8() & 3;
    arg0->hp = ((g_game_state.sys_flags & 0x20) ? k_cerberus_hp_easy_tbl[actor_rand_u8() & 0xF] : k_cerberus_hp_normal_tbl[actor_rand_u8() & 0xF]) + r;

    arg0->dmg_type = 0xD;
    arg0->dmg_zone = 0xD;
    arg0->dmg_dir = 0xD;
    shadow_alloc_slot(arg0->shadow_slot, 0, 0x025804B0, 0, &arg0->pos_x);

    arg0->ai_mode = 1;
    arg0->col_center_x = 0x1F4;
    arg0->col_center_z = 0;
    arg0->col_y_min = -0x3E8;
    arg0->dmg_radius = 0x258;
    arg0->col_y_max = 0x3E8;
    arg0->col_half_d = 0x258;
    arg0->col_radius_x = 0x258;
    arg0->col_radius_z = 0x258;
    arg0->shadow_radius = 0x258;
    arg0->target_actor = &g_player_actor;
    arg0->ik_flg = 0;
    arg0->head_part_idx = 2;

    for (i = 2; i < 4; i++) {
        CerberusInitPart *p = &arg0->parts[i];
        p->ik_param_0 = 0;
        p->ik_param_1 = 0;
        p->ik_param_2 = 0x20;
        p->ik_param_3 = 0;
        p->ik_param_4 = 0x180;
        p->ik_param_5 = 0x80;
    }

    arg0->move_spd = 0;
    arg0->vel_y = 0;
    arg0->vel_z = 0;
    arg0->st.b.routine_1 = k_cerberus_init_ai_state_tbl[arg0->type_flags & 0x7F];

    switch (arg0->type_flags) {
    case CERB_SPAWN_IDLE_A:
    case CERB_SPAWN_IDLE_B:
    case CERB_SPAWN_IDLE_C:
        arg0->anim_state = ((actor_rand_u8() & 0x3F) << 16) + 0x01000F00;
        arg0->be_flg |= 0x0C000000;
        break;
    case CERB_SPAWN_RUN_A:
    case CERB_SPAWN_RUN_B:
        arg0->anim_state = ((actor_rand_u8() & 0xF) << 16) + 0x02000F00;
        arg0->be_flg |= 0x0C000000;
        break;
    case CERB_SPAWN_LYING_WAIT:
        arg0->anim_state = 0x06000F00;
        arg0->be_flg |= 0x04000000;
        break;
    case CERB_SPAWN_FEAST:
        arg0->anim_state = ((actor_rand_u8() & 0x1F) << 16) + 0x0B000F00;
        arg0->se_flg = (actor_rand_u8() & 3) + 1;
        arg0->ik_flg &= ~2;
        s2[0x15] = 1;
        arg0->st.b.routine_3 = 1;
    case CERB_SPAWN_REST:
        arg0->anim_state = 0xF00;
        s2[0x15] = 1;
        arg0->be_flg |= 0x08000000;
        break;
    case CERB_SPAWN_PATROL:
        arg0->anim_state = ((actor_rand_u8() & 0x3F) << 16) + 0x01000F00;
        s2[0x16] = 1;
        arg0->be_flg |= 0x0C000000;
        break;
    default:
        arg0->be_flg |= 0x0C000000;
        break;
    }

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    g_game_state.rdt_em_ptr = (void *)cerberus_pl_death_mauled;
}

void cerberus_ai_dispatch(void *arg0) {
    extern s32 sndmgr_queue_actor_sfx();

    ((s32 (*)()) (&k_cerberus_ai_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x40000) {
        sndmgr_queue_actor_sfx(8, arg0);
    }
}

s32 cerberus_wander_step(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 blk_path_update_enemy_route();
    extern s32 blk_path_pick_random_zone();

    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    s32 var_s3;
    u16 temp_v0;
    u8 temp_v1;
    void *temp_s2;

    var_s3 = 0;
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    switch (temp_v1) {
    case CERB_WANDER_INIT:
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x1E;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x04000000);
        (*(s8 *)((s8 *)(temp_s2) + (1))) = 0;
        (*(s8 *)((s8 *)(temp_s2) + (0x15))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        break;
    case CERB_WANDER_WALK:
        actor_apply_local_vel_xz(arg0, 0);
        if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
            { s32 r = actor_rand_u8(); u8 v = 3; if (!(r & 0x1F)) v = 2; (*(u8 *)((s8 *)(arg0) + (6))) = v; }
            (*(u8 *)((s8 *)(arg0) + (0x2B4))) = blk_path_pick_random_zone();
            if ((*(u8 *)((s8 *)(arg0) + (6))) == 2) {
                (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0x5AU;
                (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
            }
        }
        break;
    case CERB_WANDER_PAUSE:
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F6))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F6))) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        }
        break;
    case CERB_WANDER_TURN_ZONE:
        var_s3 = blk_path_update_enemy_route(arg0, 0, (*(u8 *)((s8 *)(arg0) + (0x2B4))), 1) & 0xFF;
        actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x10);
        actor_apply_local_vel_xz(arg0, 0);
        if (!((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1)) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    cerberus_update_shadow(arg0);
    if (((*(u8 *)((s8 *)(temp_s2) + (7))) == 0) && !(actor_rand_u8() & 0x3F)) {
        (*(u8 *)((s8 *)(temp_s2) + (7))) = k_cerberus_wander_delay_tbl[actor_rand_u8() & 7];
    }
    cerberus_spawn_fx(arg0, 4, 6);
    return var_s3;
}

void cerberus_state_idle(void *arg0, s32 arg1, s32 arg2) {
    extern CerberusThinkGameState g_game_state;

    s32 temp_a1;

    temp_a1 = cerberus_wander_step(arg0, arg1, arg2);
    if (g_game_state.pl_floor_no == (*(u8 *)((s8 *)(arg0) + (0x1A2)))) {
        if ((*(u32 *)((s8 *)(arg0) + (0x28C)) < 0xFA0U) || (temp_a1 == 1) || (g_game_state.pl_status_flg & 0x20)) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 1;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        } else if (g_game_state.hud_flg & 1) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 2;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
    }
    cerberus_check_corpse_alert(arg0);
}

void cerberus_state_walk(CerberusWalkActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s16);

    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 actor_calc_turn_step_xz(void *, s16, s16, s32);
    extern u32 actor_rand_u8(void);
    extern void blk_path_update_enemy_route(void *, s32 *, s32, s32);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern CerberusWalkGameState g_game_state;

    s32 sp10[3];
    CerberusWalkTarget *tgt;

    if (arg0->state.b.routine_2 == 0) {
        arg0->state.b.routine_2 = 1;
        arg0->move_spd = 0x1E;
        arg0->vel_z = 0;
        arg0->se_flg = 0;
        arg0->air_flag = 0;
        arg0->howl_flag = 0;
        arg0->ik_flg &= 0xFD;
        arg0->invuln_timer &= 0x7F;
        arg0->be_flg = (arg0->be_flg & 0xEFFFFFFF) | 0x04000000;
        arg0->walk_ofs_x = k_cerberus_walk_offset_tbl[actor_rand_u8() & 7].offset_val;
        arg0->walk_ofs_z = k_cerberus_walk_offset_tbl[actor_rand_u8() & 7].offset_val;
    }
    tgt = cerberus_select_target(arg0);
    sp10[0] = tgt->pos_x + arg0->walk_ofs_x;
    sp10[1] = tgt->pos_y;
    sp10[2] = tgt->pos_z + arg0->walk_ofs_z;
    blk_path_update_enemy_route(arg0, sp10, 0, 0);
    arg0->cdir_y += actor_calc_turn_step_xz(arg0, arg0->dest_x, arg0->dest_z, 0x10);
    actor_apply_local_vel_xz(arg0, 0);
    if (arg0->target_dist < 0xBB8U) {
        arg0->se_flg++;
        if (g_game_state.hud_flg & 4) {
            arg0->se_flg += 0x14;
        }
        if (actor_is_outside_yaw_cone(&arg0->pos_x, &tgt->pos_x, arg0->cdir_y, 0x80) == 0 && arg0->target_dist >= 0x259U) {
            arg0->routine_1 = 3;
            arg0->state.half = 0;
        }
    } else {
        if (arg0->se_flg != 0) {
            arg0->se_flg--;
        }
        if (actor_is_outside_yaw_cone(&arg0->pos_x, &tgt->pos_x, arg0->cdir_y, 0x80) == 0 && (g_game_state.hud_flg & 4)) {
            arg0->se_flg += 0x14;
        }
    }
    if (arg0->se_flg >= 0x41 || (g_game_state.hud_flg & 1) || (g_game_state.pl_status_flg & 0x20)) {
        arg0->routine_1 = 2;
        arg0->state.half = 0;
        arg0->se_flg = 0;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    cerberus_update_shadow(arg0);
    if (arg0->status_bits == 0) {
        if (!(actor_rand_u8() & 0x3F)) {
            arg0->status_bits = k_cerberus_wander_delay_tbl[actor_rand_u8() & 7];
        }
    }
    cerberus_spawn_fx(arg0, 4, 6);
    cerberus_check_zone_change(arg0);
    cerberus_check_corpse_alert(arg0);
}

void cerberus_state_run_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    ((s32 (*)(void *, s32, s32)) (&k_cerberus_run_substate_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    cerberus_update_shadow(arg0);
    cerberus_check_zone_change(arg0);
    cerberus_check_corpse_alert(arg0);
}

void cerberus_run_init(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 blk_path_pick_random_zone();

    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;
    (*(s8 *)((s8 *)(temp_s0) + (0x14))) = 0;
    (*(s8 *)((s8 *)(temp_s0) + (1))) = 0;
    (*(s8 *)((s8 *)(temp_s0) + (0x15))) = 0;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x0C000000);
    (*(u16 *)((s8 *)(temp_s0) + (0xC))) = 0x60U;
    if (em_util_find_active_by_type(arg0, 0, 0x20, 0) != 0) {
        (*(u16 *)((s8 *)(temp_s0) + (0xC))) = k_cerberus_run_dist_tbl[actor_rand_u8() & 7];
    }
    if ((*(u8 *)((s8 *)(temp_s0) + (0x16))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        (*(s8 *)((s8 *)(arg0) + (0x2B4))) = blk_path_pick_random_zone();
        (*(s8 *)((s8 *)(temp_s0) + (0x14))) = 1;
        (*(s8 *)((s8 *)(temp_s0) + (0x18))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0;
    }
}

void cerberus_run_chase(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 blk_path_update_enemy_route();

    s32 res;
    s32 var_s1;
    CerberusTargetActor *var_s3;
    CerberusChaseSub *p = (CerberusChaseSub *)((u8 *)arg0 + 0x2B4);

    cerberus_accel_speed(arg0, 0x28, 0xF0);
    var_s1 = 0;
    if (p->bypass_timer == 0) {
        var_s3 = (CerberusTargetActor *)cerberus_select_target(arg0);
        blk_path_update_enemy_route(arg0, var_s3->pos_block, 0, 0);
        var_s1 = actor_calc_turn_step_xz(arg0, *(s16 *)((u8 *)arg0 + 0x260), *(s16 *)((u8 *)arg0 + 0x262), p->turn_rate);
        if (p->stall_count >= 0x10 && var_s1 == 0) {
            var_s1 = p->turn_rate;
        }
        *(u16 *)((u8 *)arg0 + 0x66) += var_s1;
    } else {
        if (--p->bypass_timer == 0 || (*(s32 *)((u8 *)arg0 + 0x1AC) & 1)) {
            p->bypass_timer = 0;
            p->ground_flag = 0;
        }
    }
    actor_apply_local_vel_xz(arg0, 0);
    cerberus_set_run_lean_anim(arg0, (s16)var_s1);
    res = cerberus_check_lunge_range(arg0);
    if (res != 0) {
        if (res < 0) {
            p->stuck_timer.u += 0xA;
            if (res == -2) {
                *(s8 *)((u8 *)arg0 + 5) = 8;
                *(s16 *)((u8 *)arg0 + 6) = 0;
                return;
            }
            if (res == -4) {
                p->turn_flag = 1;
            }
        } else {
            *(s8 *)((u8 *)arg0 + 5) = 3;
            *(s16 *)((u8 *)arg0 + 6) = 0;
            return;
        }
    }
    if (p->stuck_timer.s >= 0x1C3) {
        if (var_s3->hp >= 0x15) {
            p->stuck_timer.u = 0;
        }
        p->turn_flag = 1;
    }
    if (p->turn_flag != 0) {
        p->turn_flag = 0;
        *(s16 *)((u8 *)arg0 + 6) = 0x200;
    }
}

void cerberus_run_turn(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 blk_path_update_enemy_route();

    s16 temp_s0;
    s16 temp_v0;
    s32 var_a0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
    }
    blk_path_update_enemy_route(arg0, (u8 *)cerberus_select_target(arg0) + 0x28, 0, 0);
    temp_s0 = actor_calc_turn_step_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x60);
    actor_apply_local_vel_xz(arg0, -(*(s16 *)((s8 *)(arg0) + (0x1F4))));
    cerberus_set_run_lean_anim(arg0, temp_s0);
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 1) {
        cerberus_decel_speed(arg0, 6, 0xA);
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < 0xB) {
            (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + 1);
        }
    } else {
        cerberus_accel_speed(arg0, 6, 0xF0);
    }
    temp_v0 = (u16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) + temp_s0;
    var_a0 = temp_v0;
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + temp_s0);
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if (var_a0 < 0) {
        var_a0 = -var_a0;
    }
    if ((var_a0 >= 0x800) || !(temp_s0 & 0xFFFF)) {
        (*(s8 *)((s8 *)(arg0) + (6))) = 1;
    }
}

void cerberus_run_circle(CerberusRunActor *arg0) {
    extern CerberusRunTarget g_player_actor;

    extern void actor_apply_local_vel_xz(CerberusRunActor *, s32);
    extern s32 actor_calc_turn_step_xz(CerberusRunActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern s32 blk_path_update_enemy_route(CerberusRunActor *, s32, s32, s32);
    extern u8 blk_path_pick_random_zone(void);
    extern CerberusRunGameState g_game_state;

    CerberusRunSub *sub;
    CerberusRunTarget *tgt;
    s32 res;
    s32 turn;
    s32 turn2;
    s32 dx;
    s32 dz;

    sub = &arg0->sub;
    if (*((u8 *)arg0 + 0x2C3) != 0) {
        tgt = g_game_state.partner_ptr;
    } else {
        tgt = &g_player_actor;
    }
    if (sub->stall_count != 0) {
        sub->stall_count--;
    }
    cerberus_accel_speed(arg0, 0x28, 0xF0);
    res = blk_path_update_enemy_route(arg0, 0, sub->zone, 1) & 0xFF;
    turn = actor_calc_turn_step_xz(arg0, arg0->dest_x, arg0->dest_z, 0x40);
    turn2 = actor_calc_turn_step_xz(arg0, tgt->pos_x, tgt->pos_y, 0x80);
    if (arg0->aux_counter != 0) {
        turn = arg0->se_flg;
        arg0->aux_counter--;
    } else if (arg0->ai_step_a >= 0x10) {
        arg0->aux_counter = 0x1E;
        if (turn != 0) {
            arg0->se_flg = -turn;
        } else {
            arg0->se_flg = -(turn2 >> 1);
        }
    }
    arg0->cdir_y += turn;
    actor_apply_local_vel_xz(arg0, 0);
    cerberus_set_run_lean_anim(arg0, turn);
    if (arg0->state.b.routine_3 == 0 ||
        (res == 1 && (dx = arg0->pos_x - arg0->dest_x, dz = arg0->pos_z - arg0->dest_z,
                      gte_sqrt_u32(dx * dx + dz * dz) < 1000))) {
        arg0->state.b.routine_3 = 1;
        res = sub->zone;
        sub->zone = blk_path_pick_random_zone();
        if (res == sub->zone) {
            sub->zone = res + 1;
        }
        sub->zone = (s32)sub->zone % *g_game_state.rdt_hdr->floor_data;
    }
    if (sub->stall_count == 0 && (cerberus_check_lunge_range(arg0) != 0 || turn2 == 0)) {
        arg0->routine_1 = 3;
        arg0->state.half = 0;
        sub->stall_count = k_cerberus_circle_delay_tbl[actor_rand_u8() & 7] + 0x1E;
    }
}

void cerberus_state_lunge_dispatch(void *arg0) {

    ((s32 (*)()) (&k_cerberus_lunge_substate_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    cerberus_update_shadow(arg0);
    cerberus_spawn_fx(arg0, 4, 0);
}

void cerberus_lunge_prep(void *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx();

    extern void actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();
    extern CerberusJumpGameState g_game_state;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        cerberus_init_jump_arc(arg0, 0x41, -0x118);
        *(u8 *)((u8 *)arg0 + 0x25C) |= 2;
        if (*(u8 *)((u8 *)arg0 + 0x1E8) == 12) {
            *(u16 *)((u8 *)arg0 + 0x66) -= 0x20;
        } else if (*(u8 *)((u8 *)arg0 + 0x1E8) == 13) {
            *(u16 *)((u8 *)arg0 + 0x66) += 0x20;
        }
    }
    actor_apply_local_vel_xz(arg0, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == 0) {
        *(s16 *)((u8 *)arg0 + 6) = 0x100;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x118;
        *(s8 *)((u8 *)arg0 + 0x2B5) = 1;
        *(s8 *)((u8 *)arg0 + 0x2BE) = 1;
        *(s32 *)arg0 = (*(s32 *)arg0 | 0x10000000) & 0xFBFFFFFF;
        sndmgr_queue_actor_sfx(3, arg0);
        g_game_state.pl_status_flg |= 0x20;
    }
}

void cerberus_init_jump_arc(void *arg0, s16 arg1, s16 arg2) {
    (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 8;
    (*(s16 *)((s8 *)(arg0) + (0x1E0))) = arg1;
    (*(s16 *)((s8 *)(arg0) + (0x1E2))) = arg2;
    (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x14000700;
    (*(s8 *)((s8 *)(arg0) + (0x2BA))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0;
    (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x04000000);
}

void cerberus_lunge_air(void *arg0, s32 arg1, s32 arg2) {
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();

    extern s32 skelanim_step_euler_keyframe();

    s32 temp_v0;
    void *temp_s0;

    temp_s0 = (unsigned char *)(arg0) + 0x2B4;
    temp_v0 = cerberus_update_jump_physics(arg0, arg1, arg2);
    if (temp_v0 > 0) {
        pad_rumble_add_small(5, 0);
        pad_rumble_add_large(5, 0xC8, 0);
        return;
    }
    if (temp_v0 < 0) {
        if ((*(u8 *)((s8 *)(temp_s0) + (6))) == 2) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            return;
        }
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x15000F00;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        (*(s8 *)((s8 *)(temp_s0) + (0xA))) = 0;
        (*(u16 *)((s8 *)(temp_s0) + (2))) = (u16) ((*(u16 *)((s8 *)(temp_s0) + (2))) + 0x14);
    }
}

s32 cerberus_update_jump_physics(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();
    extern s32 skelanim_step_euler_keyframe();

    s32 var_s1;

    actor_apply_local_vel_yz(arg0, 0, 0);
    (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
    var_s1 = cerberus_check_bite_targets(arg0) == 1;
    if (((s16) (*(u16 *)((s8 *)(arg0) + (0x1E2))) >= 0) && (var_s1 == 0)) {
        var_s1 = -1;
    } else if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) != 0) {
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    }
    return var_s1;
}

void cerberus_lunge_land(void *arg0, s32 arg1, s32 arg2) {
    if (cerberus_update_land_physics(arg0, arg1, arg2) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2BA))) = 0;
    }
}

s32 cerberus_update_land_physics(CerberusJumpActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_apply_local_vel_yz(void *, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    if (arg0->routine_3 == 0) {
        actor_apply_local_vel_yz(arg0, 0, 0);
        arg0->vel_y += 0x28;
        if (arg0->pos_y >= arg0->ground_y) {
            arg0->routine_3 = 1;
            arg0->air_flag = 0;
            arg0->pos_y = arg0->ground_y;
            arg0->be_flg = (arg0->be_flg & ~0x10000000) | 0x04000000;
            sndmgr_queue_actor_sfx(10, arg0);
        }
        if (arg0->anim_frame != 8) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
            return 0;
        }
    } else {
        actor_apply_local_vel_xz(arg0, 0);
        cerberus_decel_speed(arg0, 0x40, 0xF0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100)) {
            return 1;
        }
    }
    return 0;
}

void cerberus_lunge_bounce(CerberusLungeActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_yz(CerberusLungeActor *, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, CerberusLungeActor *);
    extern s32 skelanim_step_euler_keyframe(CerberusLungeActor *, s32, s32, s32);

    CerberusLungeSub *sub = &arg0->sub_data;

    switch (arg0->routine_2.b.routine_3) {
    case CERB_BOUNCE_INIT:
        arg0->routine_2.b.routine_3 = 1;
        arg0->anim_state.w = 0x16000F00;
        arg0->ai_timer = 0;
        arg0->move_spd >>= 2;
        sub->sub_flag_6 = 0;
        sub->sub_flag_7 = 4;
    case CERB_BOUNCE_AIR:
        actor_apply_local_vel_yz(arg0, 0x800, 0);
        arg0->vel_y += 0x28;
        if (arg0->pos_y >= arg0->ground_y) {
            arg0->routine_2.b.routine_3 = 2;
            arg0->sub_data.air_flag = 0;
            arg0->pos_y = arg0->ground_y;
            arg0->be_flg = (arg0->be_flg & ~0x10000000) | 0x04000000;
            sndmgr_queue_actor_sfx(0xA, arg0);
        }
        if (arg0->anim_state.b.b1 < 0x11) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        } else {
            arg0->move_spd = 0;
        }
        break;
    case CERB_BOUNCE_LAND:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->routine_1 = 2;
            arg0->routine_2.h = 0;
            sub->bypass_timer = k_cerberus_wander_delay_tbl[actor_rand_u8() & 7];
        }
        break;
    }
    if (arg0->ai_timer < 0x800) {
        arg0->cdir_y += 0x80;
        arg0->ai_timer += 0x80;
    }
}

void cerberus_state_rest_dispatch(void *arg0) {
    ((s32 (*)()) (&k_cerberus_rest_substate_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void cerberus_rest_wait(CerberusLungeTarget *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern CerberusLungeGameState g_game_state;
    extern CerberusLungeTarget g_player_actor;

    CerberusLungeTarget *p;
    u32 dist;

    if (arg0->death_flag != 0) {
        p = g_game_state.partner_ptr;
    } else {
        p = &g_player_actor;
    }
    dist = 3500;
    if ((p->routine_word & 0xFFFF0000) == 0x01020000) {
        dist = 5000;
    }
    if (arg0->target_dist <= dist) {
        *((s8 *)arg0 + 6) = 2;
        arg0->anim_state = 0x08000F00;
    } else if ((g_game_state.hud_flg & 1) || (g_game_state.pl_status_flg & 0x20)) {
        if (!(g_game_state.pl_status_flg & 0x80)) {
            *((s8 *)arg0 + 6) = 2;
            arg0->anim_state = 0x08000F00;
            g_game_state.pl_status_flg |= 0x80;
        } else {
            arg0->ai_timer = k_cerberus_circle_delay_tbl[actor_rand_u8() & 7];
            *((s8 *)arg0 + 6) = 1;
        }
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

s32 cerberus_rest_alert(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;

    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (6))) = 2;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08000F00;
    }
    return skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void cerberus_rest_standup(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x08000000);
        (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xDFFF);
    }
}

void cerberus_rest_recover(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        s32 idx;
        s32 r;
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        idx = actor_rand_u8();
        r = k_cerberus_rest_delay_tbl[idx & 7];
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = r;
    }
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
    cerberus_update_shadow(arg0);
}

void cerberus_state_bark(s32 arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000300;
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0x20;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
        temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x1E8)));
        if (temp_v0 != 4) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((temp_v0 + 1) << 0x18) + 0x300);
            if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) == 4) {
                sndmgr_queue_actor_sfx(4, arg0);
            }
        } else {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
        }
    }
    cerberus_update_shadow(arg0);
    cerberus_spawn_fx(arg0, 4, 6);
}

void cerberus_state_backstep(void *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz();

    extern void actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();
    extern CerberusBitePtrGameState g_game_state;
    extern s32 g_player_actor;

    void *target;
    u8 tmp;

    if (*(u8 *)((u8 *)arg0 + 0x2C3) != 0) {
        target = g_game_state.partner_ptr;
    } else {
        target = &g_player_actor;
    }
    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x32;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x09000300;
        *(u8 *)((u8 *)arg0 + 0x25C) &= ~2;
    }
    tmp = *(u8 *)((u8 *)arg0 + 0x1E9);
    if (tmp < 0xF) {
        if (tmp >= 8) {
            cerberus_decel_speed(arg0, 0x20, 0x1E);
        }
        actor_apply_local_vel_xz(arg0, 0x800);
        actor_turn_toward_xz(arg0, *(s32 *)((u8 *)target + 0x28), *(s32 *)((u8 *)target + 0x30), 0x40);
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01020000;
    }
    cerberus_update_shadow(arg0);
}

void cerberus_state_maul_dispatch(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        cerberus_maul_bite(arg0, arg1, arg2);
        return;
    }
    cerberus_maul_finish(arg0, arg1, arg2);
}

void cerberus_maul_bite(CerberusBiteActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_yz(void *, s32, s32);
    extern void actor_apply_grapple_offset(void *, s32, s32, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);

    extern s32 actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern void actor_trigger_anim_sfx(void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern CerberusBiteGameState g_game_state;

    CerberusPlayerWork *pl = &g_game_state.s18000.pl;
    CerberusBiteSub *sub = &arg0->sub_data;
    u32 i;
    CerberusBitePart *p;

    if (arg0->routine_3 == 0) {
        arg0->routine_3 = 1;
        sub->ground_flag = 0;
        arg0->move_spd = 0;
        arg0->se_flg = 0xC;
        arg0->anim_state = 0x17001F00;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        sub->sub_flag_7 = 0;
        pl->target_actor = arg0;
        actor_sync_grapple_origin(pl, arg1, arg2, 0);
        pl->grapple_data_a = arg0->grapple_data_a;
        pl->grapple_data_b = arg0->grapple_data_b;
        pl->invuln_timer |= 0x80;
        pl->cdir_y = arg0->cdir_y + 0x800;
        pl->routine_word = 0x06000000;
        pad_rumble_add_ramp(0x1E, 0x32, 0x96, 0);
        pad_rumble_add_large(8, 0xFA, 0x1E);
        pad_rumble_add_small(5, 0x32);
        pad_rumble_add_large(0x3C, 0x78, 0x32);
        pad_rumble_add_small(5, 0x46);
        pad_rumble_add_small(5, 0x55);
        pad_rumble_add_small(0x14, 0x64);
        pad_rumble_add_ramp(8, 0x64, 0xFA, 0x71);
        pad_rumble_add_ramp(0x3C, 0xFA, 0, 0x79);
    } else {
        actor_sync_grapple_origin(pl, arg1, arg2, 0);
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            ((CerberusBiteAltActor *)arg0)->routine_23 = 0x100;
            arg0->anim_state = 0x18001F00;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
            ((CerberusBiteAltActor *)arg0)->status_bits = 0;
            return;
        }
        if (((CerberusBiteAltActor *)arg0)->anim_frame == 0x62) {
            sub->sub_flag_7 = 0x12;
            p = &arg0->parts[4];
            p->flags |= 0x80;
            p->ik_param_0 = 0x60;
            p->ik_param_2 = 0x101010;
        }
        if (((CerberusBiteAltActor *)arg0)->anim_frame == 0x66) {
            for (i = 0; i < 4; i++) {
                p = &g_game_state.s18000.pl.parts[k_cerberus_maul_pl_parts_tbl[i]];
                p->ik_param_0 = 0x60;
                p->ik_param_2 = 0x101010;
                p->flags |= 0x80;
            }
        }
    }
    if (arg0->se_flg == 0 || (pl->actor_id & 1)) {
        if (sub->ground_flag == 0) {
            sub->ground_flag = 1;
            g_game_state.s18000.sys_flags |= 0x04000100;
            g_game_state.s18000.pl_status_flg |= 0x40;
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        arg0->vel_y += 0x28;
        if (arg0->pos_y >= arg0->ground_y) {
            arg0->pos_y = arg0->ground_y;
            arg0->vel_y = 0;
            ((CerberusBiteAltActor *)arg0)->air_flag = 0;
        }
        if (pl->actor_id & 1) {
            arg0->se_flg--;
        }
    } else {
        arg0->se_flg--;
    }
    cerberus_spawn_fx(arg0, 4, 0);
    cerberus_spawn_fx(arg0, 8, 4);
    cerberus_spawn_fx(arg0, 8, 4);
    actor_trigger_anim_sfx(arg0);
}

s32 cerberus_maul_finish(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();

    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_trigger_anim_sfx();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_s0;
    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        temp_s0 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        if (temp_s0 != 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x19001F00;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        }
    } else {
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
            if ((temp_v0 << 0x10) == 0) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 0xC;
                (*(s16 *)((s8 *)(arg0) + (6))) = 0;
            }
        }
    }
    return actor_trigger_anim_sfx(arg0);
}

void cerberus_state_flee(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_rand_u8(void);
    extern s32 blk_path_update_enemy_route();
    extern s32 blk_path_pick_random_zone();

    extern s32 skelanim_step_euler_keyframe();

    s16 temp_v0;
    u16 temp_v0_2;
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x2B4))) = blk_path_pick_random_zone();
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) (k_cerberus_rest_delay_tbl[actor_rand_u8() & 7] + 0x1E);
        (*(u16 *)((s8 *)(temp_s1) + (2))) = (u16) ((*(u16 *)((s8 *)(temp_s1) + (2))) + 0x12C);
    }
    cerberus_select_target(arg0);
    blk_path_update_enemy_route(arg0, 0, (*(u8 *)((s8 *)(arg0) + (0x2B4))), 1);
    temp_v0 = actor_calc_turn_step_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), (*(s16 *)((s8 *)(temp_s1) + (0xC))));
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + temp_v0);
    actor_apply_local_vel_xz(arg0, 0);
    temp_v0_2 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(u16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (5))) = 0;
    }
    cerberus_set_run_lean_anim(arg0, temp_v0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    cerberus_update_shadow(arg0);
    cerberus_check_zone_change(arg0);
}

s32 cerberus_state_pause(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
    }
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000F00;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    return cerberus_update_shadow(arg0);
}

void cerberus_state_patrol(void *arg0, s32 arg1, s32 arg2) {
    extern CerberusThinkGameState g_game_state;

    cerberus_wander_step(arg0, arg1, arg2);
    if ((g_game_state.pl_floor_no == (*(u8 *)((s8 *)(arg0) + (0x1A2)))) && (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0xFA0U) || (g_game_state.pl_status_flg & 0x20) || (g_game_state.hud_flg & 1))) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void cerberus_state_approach_corpse(void *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_actor;
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_rand_u8(void);
    extern s32 blk_path_update_enemy_route();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_is_outside_yaw_cone();

    extern s32 skelanim_step_euler_keyframe();
    extern CerberusAlertGameState g_game_state;

    void *s0;

    s0 = g_game_state.partner_ptr;
    if (!(g_game_state.status_flg & 0x10000000) || *(s16 *)((s8 *)s0 + 0x1F2) != 0) {
        s0 = &g_player_actor;
    }
    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case CERB_CORPSE_INIT:
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E0) = 0x1E;
        *(s16 *)((s8 *)arg0 + 0x1E4) = 0;
        *(s8 *)((s8 *)arg0 + 0x2B5) = 0;
        *(s8 *)((s8 *)arg0 + 0x2C9) = 0;
        *(u8 *)((s8 *)arg0 + 0x25C) &= 0xFD;
        *(s32 *)((s8 *)arg0 + 0x1E8) = ((actor_rand_u8() & 0x3F) << 0x10) + 0x01000F00;
    case CERB_CORPSE_WALK:
        blk_path_update_enemy_route(arg0, (s8 *)s0 + 0x28, 0, 0);
        actor_turn_toward_xz(arg0, *(s16 *)((s8 *)arg0 + 0x260), *(s16 *)((s8 *)arg0 + 0x262), 0x10);
        actor_apply_local_vel_xz(arg0, 0);
        if ((actor_is_outside_yaw_cone((s8 *)arg0 + 0x28, (s8 *)s0 + 0x28, *(s16 *)((s8 *)arg0 + 0x66), 0x100) == 0 && *(u32 *)((s8 *)arg0 + 0x28C) < 0x9C4U) || *(u8 *)((s8 *)arg0 + 0xD) != 0xFF) {
            *(u8 *)((s8 *)arg0 + 6) = 2;
            *(s32 *)((s8 *)arg0 + 0x1E8) = 0xF00;
        }
        break;
    case CERB_CORPSE_WAIT:
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    cerberus_update_shadow(arg0);
}

void cerberus_state_feast_dispatch(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        cerberus_feast_eat(arg0, arg1, arg2);
        return;
    }
    cerberus_rest_recover(arg0, arg1, arg2);
}

void cerberus_feast_eat(CerberusHowlActor *arg0, s32 arg1, s32 arg2) {
    extern CerberusHowlGameState g_game_state;
    extern CerberusPlayerState g_player_actor;
    extern void actor_apply_local_vel_xz(CerberusHowlActor *, s32);
    extern void actor_extract_anim_root_delta(CerberusHowlActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(CerberusHowlActor *);
    extern void skelanim_step_euler_keyframe(CerberusHowlActor *, s32, s32, s32);

    CerberusPlayerState *pl = &g_player_actor;
    s32 flags;
    u32 dist;

    switch (arg0->routine_2.b.b1) {
    case CERB_FEAST_INIT:
        arg0->routine_2.b.b1 = 1;
        arg0->air_flag = 0;
        arg0->howl_flag = 0;
        arg0->anim_state = ((actor_rand_u8() & 0x3F) << 16) + 0x0E001F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        break;
    case CERB_FEAST_EAT:
        if (g_game_state.pl_hp >= 0) {
            dist = 0xDAC;
            if ((pl->routine_word & 0xFFFF0000) == 0x01020000) {
                dist = 0x1388;
            }
            if (arg0->target_dist > dist) {
                if (g_game_state.hud_flg & 1) {
                    if (!(g_game_state.pl_status_flg & 0x80)) {
                        arg0->routine_2.s = 0x100;
                        g_game_state.pl_status_flg |= 0x80;
                    } else {
                        arg0->routine_2.b.b1 = 2;
                        arg0->ai_timer = k_cerberus_circle_delay_tbl[actor_rand_u8() & 7];
                    }
                }
            } else {
                arg0->routine_2.s = 0x100;
            }
        }
        break;
    case CERB_FEAST_ALERT_DELAY:
        if (--arg0->ai_timer == 0) {
            arg0->routine_2.s = 0x100;
        }
        break;
    }
    flags = *arg0->anim_snd_flags;
    if (flags & 0x30000) {
        arg0->status_bits = 1;
        cerberus_spawn_fx(arg0, 4, 0);
        if ((flags & 0x20000) && !(actor_rand_u8() & 3)) {
            arg0->status_bits = 1;
            cerberus_spawn_fx(arg0, 4, (actor_rand_u8() & 1) + 1);
        }
    }
    actor_trigger_anim_sfx(arg0);
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
    actor_apply_local_vel_xz(arg0, 0);
}

void cerberus_state_taunt_dispatch(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        cerberus_taunt_snarl(arg0, arg1, arg2);
    } else {
        cerberus_taunt_circle(arg0, arg1, arg2);
    }
    cerberus_update_shadow(arg0);
}

void cerberus_taunt_snarl(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_trigger_anim_sfx();

    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case CERB_SNARL_INIT:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((k_cerberus_snarl_anim_tbl[actor_rand_u8() & 7] << 0x18) + 0xF00);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        (*(u8 *)((s8 *)(arg0) + (0x206))) = (u8) ((actor_rand_u8() & 3) + 1);
        
    case CERB_SNARL_PLAY:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x206))) - 1;
            (*(u8 *)((s8 *)(arg0) + (0x206))) = temp_v0;
            if ((temp_v0 << 0x18) == 0) {
                (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            } else {
                (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((k_cerberus_snarl_anim_tbl[actor_rand_u8() & 7] << 0x18) + 0xF00);
            }
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) == 0xB) {
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    }
    actor_trigger_anim_sfx(arg0);
}

void cerberus_taunt_circle(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    u16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {
    case CERB_CIRCLE_INIT:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0xF0;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = k_cerberus_rest_delay_tbl[actor_rand_u8() & 7];
        {
            s32 r = actor_rand_u8();
            s16 v = -0x7F;
            if (r & 1) {
                v = 0x7F;
            }
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) = v;
        }
        if (actor_rand_u8() & 1) {
            (*(u16 *)((s8 *)(arg0) + (0x1F6))) = (u16) -(s32) (*(u16 *)((s8 *)(arg0) + (0x1F6)));
        }
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000F00;

    case CERB_CIRCLE_RUN:
        (*(u16 *)((s8 *)(arg0) + (0x66))) += (*(u16 *)((s8 *)(arg0) + (0x1F6)));
        temp_v1_2 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v1_2;
        if ((temp_v1_2 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        }
        break;
    case CERB_CIRCLE_ALIGN:
        temp_v0 = ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(u16 *)((s8 *)(arg0) + (0x1F6)))) & 0xFFF;
        (*(u16 *)((s8 *)(arg0) + (0x66))) = temp_v0;
        if ((u32) (temp_v0 - 0x780) < 0x101U) {
            if ((0x1B68 >> (actor_rand_u8() & 0xF)) & 1) {
                (*(s8 *)((s8 *)(arg0) + (5))) = 0xF;
                (*(s16 *)((s8 *)(arg0) + (6))) = 1;
            } else {
                (*(u8 *)((s8 *)(arg0) + (7))) = 3U;
                (*(u16 *)((s8 *)(arg0) + (0x1F6))) = 0U;
            }
        }
        break;
    case CERB_CIRCLE_WAIT_WALL:
        if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
    actor_apply_local_vel_xz(arg0, 0);
    cerberus_set_run_lean_anim(arg0, (s16) (*(u16 *)((s8 *)(arg0) + (0x1F6))));
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void cerberus_state_window_jump_dispatch(void *arg0) {
    ((s32 (*)()) (&k_cerberus_win_jump_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    cerberus_update_shadow(arg0);
}

void cerberus_window_jump_launch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case CERB_WINJUMP_WAIT:
        (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 2);
        return;
    case CERB_WINJUMP_INIT:
        (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
        cerberus_init_jump_arc(arg0, 0x41, -0x140);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case CERB_WINJUMP_PREP:
        actor_apply_local_vel_xz(arg0, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x118;
            (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 1;
            sndmgr_queue_actor_sfx(3, arg0);
        }
        return;
    }
}

s32 cerberus_window_jump_air(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    s32 var_v0;

    (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 1;
    var_v0 = cerberus_update_jump_physics(arg0, arg1, arg2);
    if (var_v0 < 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x15000F00;
        var_v0 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    return var_v0;
}

void cerberus_window_jump_land(void *arg0, s32 arg1, s32 arg2) {
    if (cerberus_update_land_physics(arg0, arg1, arg2) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
}

void cerberus_state_fence_jump_dispatch(void *arg0) {
    ((s32 (*)()) (&k_cerberus_fence_jump_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    cerberus_update_shadow(arg0);
}

void cerberus_fence_jump_air(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 1;
    if (cerberus_update_jump_physics(arg0, arg1, arg2) < 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x15000F00;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    if ((*(s32 *)((s8 *)(arg0) + (0x1AC))) & 1) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x16000F00;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x270))) = 1;
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) -((s32) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) << 0x10) >> 0x11);
    }
}

void cerberus_fence_jump_land(void *arg0, s32 arg1, s32 arg2) {
    if (cerberus_update_land_physics(arg0, arg1, arg2) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0xD;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
}

void cerberus_fence_jump_recoil(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();

    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        actor_apply_local_vel_yz(arg0, 0x800, 0);
        (*(u16 *)((s8 *)(arg0) + (0x1E2))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E2))) + 0x28);
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) >= (*(s16 *)((s8 *)(arg0) + (0x25E)))) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(s8 *)((s8 *)(arg0) + (0x2B5))) = 0;
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
            (*(s32 *)(arg0)) = (s32) (((*(s32 *)(arg0)) & 0xEFFFFFFF) | 0x04000000);
            sndmgr_queue_actor_sfx(0xA, arg0);
        }
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) < 0x11U) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        } else {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
        }
    } else if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0xD;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x1F4))) < 0x400) {
        (*(u16 *)((s8 *)(arg0) + (0x66))) += 0x100;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) += 0x100;
    }
}

void cerberus_state_drop_in_dispatch(void *arg0) {
    ((s32 (*)()) (&k_cerberus_drop_in_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void cerberus_drop_in_launch(CerberusStaggerActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;

    if (!((*(u8 *)((s8 *)(arg0) + (7))) & 0xF)) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        cerberus_init_jump_arc(arg0, 0x41, -0x140);
        arg0->stagger_flag = 0;
        arg0->invuln_timer |= 0x80;
        arg0->ik_flg &= 0xFD;
        arg0->be_flg |= 8;
    }
    actor_apply_local_vel_xz(arg0, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    temp_v0 = arg0->ai_timer - 1;
    arg0->ai_timer = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        arg0->routine_2 = 0x100;
        arg0->move_spd = 0x118;
        arg0->air_flag = 1;
        sndmgr_queue_actor_sfx(3, arg0);
    }
}

void cerberus_drop_in_land(void *arg0, s32 arg1, s32 arg2) {
    extern CerberusFloorGameState g_game_state;

    if (((*(s32 *)((s8 *)(arg0) + (0x2C))) + (*(s16 *)((s8 *)(arg0) + (0x134)))) <= (*(s32 *)((s8 *)(arg0) + (0x2C)))) {
        (*(s32 *)(arg0)) &= ~8;
    }
    if (cerberus_update_land_physics(arg0, arg1, arg2) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2B9))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2C8))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
        (*(u8 *)((s8 *)(arg0) + (0x1A2))) = g_game_state.pl_floor_no;
    }
}

void cerberus_damage_dispatch(void *arg0, s32 arg1, s32 arg2) {
    if (!((*(u8 *)((s8 *)(arg0) + (0x2BF))) & 0x80)) {
        ((s32 (*)(void *, s32, s32)) (k_cerberus_damage_weapon_tbl)[(*(u8 *)((s8 *)(arg0) + (5))) - 1])(arg0, arg1, arg2);
        return;
    }
    cerberus_damage_combo_dispatch(arg0, arg1, arg2);
}

void cerberus_damage_std_dispatch(void *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(void *, s32, s32)) (&k_cerberus_damage_std_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
}

void cerberus_damage_hit_init(CerberusAttackActor *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern CerberusCamGameState g_game_state;

    CerberusAttackSub *sub = &arg0->sub;

    arg0->ai_timer = (g_game_state.pl_cdir_y & 0xFFF) - (arg0->cdir_y & 0xFFF);
    arg0->ai_timer += k_cerberus_damage_stun_tbl[actor_rand_u8() & 7];
    arg0->ik_flg |= 2;
    arg0->type_flags &= 0xDFFF;
    if (arg0->routine_0 == 2) {
        sndmgr_queue_actor_sfx(1, arg0);
    }
    if (sub->status_bits != 0 && sub->no_howl_flag == 0) {
        sub->status_bits |= 0x80;
        cerberus_damage_combo_init(arg0, arg1, arg2);
        return;
    }
    if (sub->air_flag != 0) {
        arg0->routine_2 = 0x100;
        arg0->move_spd >>= 1;
    } else {
        arg0->routine_2 = 0x200;
        arg0->move_spd = 0xF0;
        cerberus_set_hurtbox_size(arg0, 0);
    }
    sub->ground_flag = 0;
    arg0->anim_state = 0x11000700;
    *((s8 *)arg0 + 0x2BF) = 1;
    arg0->aux_counter = 0x200;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    sub->sub_flag_7 = 1;
    cerberus_spawn_fx(arg0, 0, 0);
}

void cerberus_damage_air_fall(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();

    extern s32 actor_rand_u8(void);
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_a2;
    s16 var_v0;
    CerberusChaseSub *sub;

    sub = (CerberusChaseSub *)((s8 *)arg0 + 0x2B4);
    actor_apply_local_vel_yz(arg0, *(s16 *)((s8 *)arg0 + 0x1F4), 0);
    *(u16 *)((s8 *)arg0 + 0x1E2) += 0x28;
    temp_a2 = *(s16 *)((s8 *)arg0 + 0x25E);
    if (*(s32 *)((s8 *)arg0 + 0x2C) >= temp_a2) {
        *(s16 *)((s8 *)arg0 + 0x1F6) = 0x200;
        *(s32 *)((s8 *)arg0 + 0x2C) = temp_a2;
        sub->air_flag = 0;
        sub->ground_flag = 1;
        cerberus_set_hurtbox_size(arg0, 0);
        if (((0x404 >> (actor_rand_u8() & 0xF)) & 1)
            && !(sub->status_bits & 0x80)
            && (*(s16 *)((s8 *)arg0 + 0x1F2) >= 0)
            && (sub->no_howl_flag == 0)) {
            sndmgr_queue_actor_sfx(0xA, arg0);
            var_v0 = 0x300;
        } else {
            sndmgr_queue_actor_sfx(0xB, arg0);
            var_v0 = 0x200;
        }
        *(s16 *)((s8 *)arg0 + 6) = var_v0;
    }
    if (*(u8 *)((s8 *)arg0 + 0x1E9) != 3) {
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    }
}

void cerberus_damage_ground_slide(CerberusKnockdownActor *arg0, s32 arg1, s32 arg2) {
    extern CerberusKnockdownActor g_player_actor;
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);

    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern CerberusKnockdownGameState g_game_state;

    CerberusKnockdownActor *pl;

    if (arg0->death_flag != 0) {
        pl = g_game_state.partner_ptr;
    } else {
        pl = &g_player_actor;
    }
    if (arg0->turn_rate == 0) {
        actor_apply_local_vel_xz(arg0, arg0->ai_timer);
        cerberus_decel_speed(arg0, 10, 0);
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, arg0->aux_counter) != 0) {
        switch (arg0->routine_word.b.b3) {
        case CERB_SLIDE_DOWN:
            arg0->routine_word.b.b3 = 1;
            arg0->knockdown_timer = (arg0->knockdown_timer & 0xC0) | 2;
            arg0->anim_state.w = (arg0->anim_state.b.b2 << 8) + 0x12000000;
            break;
        case CERB_SLIDE_STANDUP:
            arg0->routine_word.b.b3 = 2;
            arg0->anim_state.w = 0x07000F00;
            arg0->aux_counter = 0x100;
            break;
        case CERB_SLIDE_RECOVER:
            cerberus_set_hurtbox_size(arg0, 1);
            arg0->type_flags &= 0xDFFF;
            arg0->knockdown_timer = 0;
            arg0->invuln_timer &= 0x7F;
            if (arg0->howl_flag != 0) {
                arg0->routine_word.w = 0x010D0100;
            } else if (actor_calc_turn_step_xz(arg0, pl->pos_x, pl->pos_z, 0x200) != 0) {
                arg0->routine_word.w = 0x01060000;
            } else {
                arg0->routine_word.w = 0x01050000;
            }
            break;
        }
    }
}

s32 cerberus_damage_flip_recover(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    s32 var_v0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x160F0300;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
    }
    var_v0 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    if (var_v0 != 0) {
        cerberus_set_hurtbox_size(arg0, 1);
        var_v0 = 0x01020000;
        (*(s8 *)((s8 *)(arg0) + (0x2BF))) = 0;
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
    }
    return var_v0;
}

void cerberus_damage_respawn_reset(CerberusDamageActor *arg0) {
    extern s32 actor_rand_u8(void);
    extern CerberusDmgGameState g_game_state;

    s32 r;

    if (arg0->routine_3 == 0) {
        arg0->routine_3 = 1;
        r = actor_rand_u8() & 3;
        { s32 val;
        if (g_game_state.sys_flags & 0x20) val = k_cerberus_hp_easy_tbl[actor_rand_u8() & 0xF] + r;
        else val = k_cerberus_hp_normal_tbl[actor_rand_u8() & 0xF] + r;
        arg0->hp = val; }
        arg0->dmg_type = 0xD;
        arg0->dmg_zone = 0xD;
        arg0->dmg_dir = 0xD;
        arg0->be_flg &= 0xE3FFFFFF;
        arg0->invuln_timer |= 0x80;
    }
}

void cerberus_damage_combo_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);

    ((s32 (*)(void *, s32, s32)) (&k_cerberus_damage_combo_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])(arg0, arg1, arg2);
    cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 0);
    cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 0);
    cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 5);
}

void cerberus_damage_combo_init(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);

    extern s32 sndmgr_queue_actor_sfx();

    s32 temp_s0;
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    if ((temp_v1 == 0xF) || (temp_v1 == 0x12)) {
        (*(u8 *)((s8 *)(temp_s1) + (7))) = (u8) ((*(u8 *)((s8 *)(temp_s1) + (7))) + 3);
        if (!(actor_rand_u8() & 3)) {
            (*(u8 *)((s8 *)(temp_s1) + (7))) = (u8) ((*(u8 *)((s8 *)(temp_s1) + (7))) + 1);
            temp_s0 = actor_rand_u8() & 0xF;
            cerberus_spawn_fx(arg0, temp_s0, (actor_rand_u8() & 1) | 2);
        }
    } else {
        (*(u8 *)((s8 *)(temp_s1) + (7))) = 1U;
        cerberus_spawn_fx(arg0, 0, 0);
        sndmgr_queue_actor_sfx(1, arg0);
    }
    if (((*(u8 *)((s8 *)(temp_s1) + (0xB))) & 0x7F) == 1) {
        if ((*(u8 *)((s8 *)(temp_s1) + (1))) != 0) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
        } else {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
        }
    } else {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x301;
        if (!((*(u8 *)((s8 *)(temp_s1) + (0xB))) & 0x40)) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x1EA))) << 8) + 0x12000000);
            sndmgr_queue_actor_sfx(1, arg0);
            (*(u8 *)((s8 *)(temp_s1) + (0xB))) = (u8) ((*(u8 *)((s8 *)(temp_s1) + (0xB))) | 0x40);
        }
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
        (*(s8 *)((s8 *)(temp_s1) + (8))) = 1;
    }
    (*(s16 *)((s8 *)(arg0) + (0x1F6))) = 0;
}

void cerberus_damage_combo_air(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);

    extern s32 actor_apply_local_vel_xz();

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        actor_apply_local_vel_xz(arg0, ((*(s16 *)((s8 *)(arg0) + (0x1F4))) + ((actor_rand_u8() & 0xFF) * 2)) - 0x100);
        { s32 t = (actor_rand_u8() & 0xFF) + 0xFF80; (*(u16 *)((s8 *)(arg0) + (0x66))) += t; }
    }
    cerberus_damage_air_fall(arg0, arg1, arg2);
}

void cerberus_damage_combo_slide(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);

    extern void actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();

    u8 *p;

    p = (u8 *)arg0 + 0x2B4;
    if (p[8] == 0) {
        actor_apply_local_vel_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x1F4))));
        cerberus_decel_speed(arg0, 0xA, 0);
        if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
            s32 r;
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            r = (actor_rand_u8() & 0xFF) + 0xFF80;
            (*(s16 *)((s8 *)(arg0) + (0x66))) += r;
        }
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, (*(s16 *)((s8 *)(arg0) + (0x1F6)))) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x300;
        p[0xB] = (p[0xB] & 0xC0) | 2;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = ((*(u8 *)((s8 *)(arg0) + (0x1EA))) << 8) + 0x12000000;
    }
}

void cerberus_damage_combo_recover(CerberusFlinchActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);

    extern void actor_apply_local_vel_xz(void *, s32);

    if (arg0->se_flg == 0) {
        arg0->se_flg = 1;
        if (arg0->routine_1 != 0xC) {
            arg0->move_spd = 0x28;
            actor_apply_local_vel_xz(arg0, arg0->ai_timer);
            { u32 c = 0xFF80; arg0->cdir_y += (actor_rand_u8() & 0xFF) + c; }
        }
    }
    cerberus_damage_ground_slide(arg0, arg1, arg2);
    if (arg0->routine_3 >= 2) {
        arg0->knockdown_timer &= 0xBF;
    }
}

void cerberus_damage_fire_light(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);

    u32 var_s0;
    u8 temp_v0;

    temp_v0 = 2 - ((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3);
    (*(u8 *)((s8 *)(arg0) + (0x2BB))) = temp_v0;
    var_s0 = 0;
    if (temp_v0) {
        do {
            var_s0 += 1;
            cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 8);
        } while (var_s0 < (u8) (*(u8 *)((s8 *)(arg0) + (0x2BB))));
    }
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    cerberus_damage_std_dispatch(arg0, arg1, arg2);
}

void cerberus_damage_fire_heavy(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);

    u32 var_s0;
    u8 temp_v0;

    temp_v0 = 4 - ((*(u8 *)((s8 *)(arg0) + (0x26E))) / 3);
    (*(u8 *)((s8 *)(arg0) + (0x2BB))) = temp_v0;
    var_s0 = 0;
    if (temp_v0) {
        do {
            var_s0 += 1;
            cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 8);
        } while (var_s0 < (u8) (*(u8 *)((s8 *)(arg0) + (0x2BB))));
    }
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
    cerberus_damage_std_dispatch(arg0, arg1, arg2);
}

void cerberus_damage_acid(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);

    s32 temp_a1;

    temp_a1 = actor_rand_u8() & 0xF;
    (*(s32 *)((s8 *)(((temp_a1 * 0x178) + (*(s32 *)((s8 *)(arg0) + (0x234))))) + (0x60))) = 0x3F2F;
    (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 1;
    cerberus_spawn_fx(arg0, temp_a1, 9);
    (*(s8 *)((s8 *)(arg0) + (5))) = 1;
    cerberus_damage_std_dispatch(arg0, arg1, arg2);
}

void cerberus_damage_spark(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);


    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        cerberus_damage_hit_init(arg0, arg1, arg2);
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 8;
        cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 0xB);
        (*(u8 *)((s8 *)(arg0) + (0x207))) = 0U;
    }
    cerberus_damage_std_dispatch(arg0, arg1, arg2);
    (*(s8 *)((s8 *)(arg0) + (0x207))) += 1;
    if ((s8)((*(s8 *)((s8 *)(arg0) + (0x207))) % 3) == 0) {
        cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 0xB);
        cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 0xB);
    }
}

void cerberus_damage_launch_dispatch(void *arg0) {
    ((s32 (*)()) (&k_cerberus_damage_launch_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void cerberus_damage_launch_init(void *arg0, s32 arg1, s32 arg2) {

    if (((*(s32 *)(arg0)) & 0x18000000) && ((*(u8 *)((s8 *)(arg0) + (0x2B5))) == 0)) {
        (*(u8 *)((s8 *)(arg0) + (0x2B5))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x8C;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0xF0;
    }
    cerberus_damage_hit_init(arg0, arg1, arg2);
}

void cerberus_set_hurtbox_size(void *arg0, s32 arg1) {
    if (arg1 == 0) {
        (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x1F4;
        (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x1F4;
        (*(s32 *)(arg0)) = ((*(s32 *)(arg0)) & 0xE7FFFFFF) | 0x04000000;
    } else {
        (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x3E8;
        (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x3E8;
        (*(s32 *)(arg0)) |= 0x0C000000;
    }
}

void cerberus_die_dispatch(void *arg0) {
    k_cerberus_die_weapon_tbl[(*(u8 *)((u8 *)arg0 + 5)) - 1](arg0);
}

void cerberus_die_std_dispatch(void *arg0) {
    if (*(u8 *)((u8 *)arg0 + 6) == 0) {
        k_cerberus_die_std_weapon_tbl[*(u8 *)((u8 *)arg0 + 5) - 1](arg0);
    } else {
        k_cerberus_die_std_sub_tbl[*(u8 *)((u8 *)arg0 + 6)](arg0);
    }
}

void cerberus_die_init(void *arg0, s32 arg1, s32 arg2) {
    extern void actor_set_defeated_flag();
    extern void sndmgr_queue_actor_sfx();

    u8 temp_v0;

    actor_set_defeated_flag();
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x2BF))) & 0x3F;
    (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0U;
    cerberus_damage_hit_init(arg0, arg1, arg2);
    if ((*(u8 *)((s8 *)(arg0) + (0x2CD))) == 0) {
        sndmgr_queue_actor_sfx(7, arg0);
    }
    if (temp_v0 == 2) {
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
    }
}

void cerberus_die_collapse(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (0x2BC))) == 0) {
        actor_apply_local_vel_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x1F4))));
        cerberus_decel_speed(arg0, 0xA, 0);
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, (*(s16 *)((s8 *)(arg0) + (0x1F6)))) != 0) {
        if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x1EA))) << 8) + 0x12000000);
            return;
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
    }
}

void cerberus_die_midair_dispatch(void *arg0) {
    extern s32 actor_rand_u8(void);

    ((s32 (*)()) (&k_cerberus_die_midair_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    cerberus_spawn_fx(arg0, 3, 0);
    cerberus_spawn_fx(arg0, 2, 0);
    cerberus_spawn_fx(arg0, 2, (actor_rand_u8() & 1) + 1);
}

void cerberus_die_midair_init(CerberusDeathActor *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_actor;
    extern s32 actor_rand_u8(void);
    extern s32 actor_same_facing_hemi(void *, void *);

    extern void actor_set_defeated_flag(void *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    CerberusDeathSub *sub = &arg0->sub;

    if (sub->air_flag == 0 || sub->sub_flag_a == 0 || !(actor_rand_u8() & 5) || arg0->hit_part_idx >= 3) {
        arg0->routine_1 = 1;
        cerberus_die_init(arg0, arg1, arg2);
        return;
    }
    actor_set_defeated_flag(arg0);
    arg0->routine_2 = 0x100;
    cerberus_spawn_body_gibs(arg0);
    if (arg0->death_flag == 0) {
        cerberus_set_target_damage_state(0, actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF);
    }
    *((s8 *)arg0 + 0x2BB) = 0x12;
    arg0->anim_state = 0x11000700;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
}

void cerberus_spawn_body_gibs(void *arg0) {
    u32 i;
    CerberusBodyPart *p;
    s32 flags;
    u16 rot;

    (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
    for (i = 0; i < 7U; i++) {
        p = &(*(CerberusBodyPart **)((s8 *)(arg0) + (0x234)))[k_cerberus_gib_part_ids[i]];
        flags = p->flags;
        if (g_game_state_save_hi.save_hi_flag & 8) {
            flags |= 0x4A;
        }
        p->flags = flags;
        rot = (*(u16 *)((s8 *)(arg0) + (0x66)));
        p->pitch_vel = 0;
        p->vel_z = 0x320;
        p->vel_y = -0x96;
        p->gravity = 0xA;
        p->bounce_vel = -0x64;
        p->tint_color = 0x101040;
        p->gib_rot = rot;
    }
}

void cerberus_die_midair_fall(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();

    extern s32 skelanim_step_euler_keyframe();

    s32 temp_a0;
    s8 *temp_s1;

    temp_s1 = (s8 *)arg0 + 0x2B4;
    actor_apply_local_vel_yz(arg0, 0, 0);
    if (*(u8 *)(temp_s1 + 1) != 0) {
        if ((*(u8 *)((s8 *)arg0 + 7) == 0) && (*(u32 *)((s8 *)arg0 + 0x28C) < 0x578U)) {
            *(s16 *)((s8 *)arg0 + 0x1E0) = 0;
            *(u8 *)((s8 *)arg0 + 7) = 1;
        }
        *(u16 *)((s8 *)arg0 + 0x1E2) += 0x28;
        temp_a0 = *(s16 *)((s8 *)arg0 + 0x25E);
        if (*(s32 *)((s8 *)arg0 + 0x2C) >= temp_a0) {
            *(s32 *)((s8 *)arg0 + 0x2C) = temp_a0;
            *(u16 *)((s8 *)arg0 + 0x1E2) = 0;
            *(u8 *)(temp_s1 + 1) = 0;
            *(u8 *)((s8 *)arg0 + 7) = 0;
        }
        if (*(u8 *)((s8 *)arg0 + 0x1E9) != 3) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        }
    } else if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        if (*(u8 *)((s8 *)arg0 + 7) == 0) {
            *(u8 *)((s8 *)arg0 + 7) = 1;
            *(s32 *)((s8 *)arg0 + 0x1E8) = (*(u8 *)((s8 *)arg0 + 0x1EA) << 8) + 0x12000000;
            return;
        }
        *(s32 *)((s8 *)arg0 + 4) = 0x07000000;
    }
}

void cerberus_die_blast_dispatch(void *arg0) {
    extern s32 actor_rand_u8(void);

    ((s32 (*)()) (&k_cerberus_die_blast_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    cerberus_spawn_fx(arg0, 3, 0);
    cerberus_spawn_fx(arg0, 2, 0);
    cerberus_spawn_fx(arg0, 2, (actor_rand_u8() & 1) + 1);
}

void cerberus_die_blast_init(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();


    s32 idx;
    u32 base;
    u32 off;

    if (*(u8 *)((u8 *)arg0 + 5) == 9 && *(u8 *)((u8 *)arg0 + 0x26E) >= 3) {
        cerberus_die_init(arg0, arg1, arg2);
        return;
    }
    *(s8 *)((u8 *)arg0 + 0x2CD) = 1;
    cerberus_die_init(arg0, arg1, arg2);
    cerberus_spawn_body_gibs(arg0);
    if (*(u8 *)((u8 *)arg0 + 5) == 9) {
        *(s8 *)((u8 *)arg0 + 0x2BB) = 1;
        idx = actor_rand_u8() & 0xF;
        off = idx * 0x178;
        base = *(u32 *)((u8 *)arg0 + 0x234);
        if (!(*(s32 *)(base + off) & 0x4A)) {
            cerberus_spawn_fx(arg0, idx, 7);
        }
    }
    *(s8 *)((u8 *)arg0 + 0x2BB) = 0x12;
}

void cerberus_die_burn_init(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();


    s32 var_v1;
    u32 var_s0;
    s32 col;

    cerberus_die_init(arg0, arg1, arg2);
    if (((u8) (*(u8 *)((s8 *)(arg0) + (0x26E))) < 3U) || ((*(u8 *)((s8 *)(arg0) + (5))) == 0x10)) {
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 6;
        var_s0 = 0;
        do {
            var_s0 += 1;
            cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 7);
        } while (var_s0 < 6U);
        var_s0 = 0;
        col = 0x202020;
        var_v1 = 0;
        do {
            var_s0 += 1;
            (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + var_v1)) + (0x60))) = col;
            var_v1 += 0x178;
        } while (var_s0 < 0x11U);
    }
}

void cerberus_die_acid_init(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();


    u32 i;

    cerberus_die_init(arg0, arg1, arg2);
    if ((u8) (*(u8 *)((s8 *)(arg0) + (0x26E))) < 3U) {
        for (i = 0; i < 0x11U; i++) {
            CerberusBodyPart *p = &(*(CerberusBodyPart **)((s8 *)(arg0) + (0x234)))[i];
            p->tint_color = 0x3F2F;
        }
        (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 2;
        cerberus_spawn_fx(arg0, actor_rand_u8() & 7, 9);
        cerberus_spawn_fx(arg0, (actor_rand_u8() & 7) | 8, 0xA);
    }
}

void cerberus_die_spark_dispatch(void *arg0) {
    extern s32 actor_rand_u8();


    u8 temp_v0;

    ((s32 (*)()) (&k_cerberus_die_spark_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
    temp_v0 = (*(u8 *)((s8 *)(arg0) + (0x207))) + 1;
    (*(u8 *)((s8 *)(arg0) + (0x207))) = temp_v0;
    if (temp_v0 & 1) {
        cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 0xB);
        cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 0xB);
    }
}

void cerberus_die_spark_init(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();


    u32 i;
    s32 off;
    s32 val;

    cerberus_die_init(arg0, arg1, arg2);
    i = 0;
    val = 0x3F203F;
    off = 0;
    do {
        i += 1;
        (*(s32 *)((s8 *)(((*(s32 *)((s8 *)(arg0) + (0x234))) + off)) + (0x60))) = val;
        off += 0x178;
    } while (i < 0x11U);
    (*(s8 *)((s8 *)(arg0) + (0x2BB))) = 0x14;
    (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
    cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 0xB);
    cerberus_spawn_fx(arg0, actor_rand_u8() & 0xF, 0xC);
    cerberus_spawn_fx(arg0, 1, 0xC);
}

void cerberus_state_unused_noop(void) {

}

void cerberus_dead_corpse(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (5))) = 1U;
        (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
    }
    cerberus_expand_blood_pool(arg0);
}

void cerberus_expand_blood_pool(CerberusShadowActor *arg0) {
    extern s32 g_game_state;

    CerberusShadowSub *sub = &arg0->sub;
    CerberusShadowSlot *s0 = arg0->shadow_slot;

    switch (sub->sub_flag_9) {
    case CERB_BLOOD_INIT:
        sub->sub_flag_9 = 1;
        shadow_set_slot_color(s0, g_game_state);
        arg0->shadow_state = 0x5A;
    case CERB_BLOOD_EXPAND:
        s0->radius_x += 8;
        s0->radius_z += 8;
        if (--arg0->shadow_state == 0) {
            sub->sub_flag_9 = 2;
        }
        break;
    case CERB_BLOOD_DONE:
        break;
    }
}

void cerberus_pl_death_mauled(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_grapple_offset();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    switch (temp_v1) {                              
    case CERB_PLDEATH_INIT:
        (*(u8 *)((s8 *)(arg0) + (5))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x1F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 1);
        return;
    case CERB_PLDEATH_PLAY:
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) - 0x800);
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x25E)));
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 2U;
        }
        return;
    }
}

s32 cerberus_update_shadow(s32 arg0) {
    s32 temp_v0;

    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 2;
    ik_update_head_yaw_only(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x66))));
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 3;
    temp_v0 = ik_update_head_yaw_only(arg0, (s32) (*(s16 *)((s8 *)(arg0) + (0x66))));
    (*(s8 *)((s8 *)(arg0) + (0x25D))) = 2;
    return temp_v0;
}

void cerberus_accel_speed(void *arg0, s32 arg1, s32 arg2) {
    if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < arg2) {
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) += arg1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) > arg2) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = arg2;
        }
    }
}

void cerberus_decel_speed(void *arg0, s32 arg1, s32 arg2) {
    if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) > arg2) {
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) -= arg1;
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) < arg2) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = arg2;
        }
    }
}

void cerberus_set_run_lean_anim(void *arg0, s16 arg1) {
    u8 temp_v1;

    temp_v1 = k_cerberus_run_lean_anim_tbl[arg1 != 0 ? (arg1 > 0) * 2 : 1];
    if ((*(u8 *)((s8 *)(arg0) + (0x1E8))) != temp_v1) {
        (*(u8 *)((s8 *)(arg0) + (0x1E8))) = temp_v1;
        if ((u8)(*(u8 *)((s8 *)(arg0) + (0x1EA))) < 7U) {
            (*(u8 *)((s8 *)(arg0) + (0x1EA))) = 0xFU;
        }
    }
}

s32 cerberus_check_lunge_range(void *arg0) {
    extern s32 actor_is_outside_yaw_cone();

    extern s32 actor_same_facing_hemi();
    extern CerberusDeadGameState g_game_state;
    extern s32 g_player_actor;

    u8 *s2;
    void *s0;
    s32 dist;

    s2 = (u8 *)arg0 + 0x2B4;
    if (s2[0xF] != 0) {
        s0 = g_game_state.partner_ptr;
    } else {
        s0 = &g_player_actor;
    }
    if (*(s16 *)((s8 *)s0 + 0x1F2) < 0) {
        return -2;
    }
    if (s2[0xF] != 0) {
        dist = *(s32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF;
    } else {
        dist = *(s32 *)((s8 *)arg0 + 0x28C);
    }
    if (dist >= 0xFA0) {
        return 0;
    }
    if (*(u8 *)((s8 *)s0 + 0x1A2) != *(u8 *)((s8 *)arg0 + 0x1A2)) {
        return 0;
    }
    if (actor_is_outside_yaw_cone((s8 *)arg0 + 0x28, (s8 *)s0 + 0x28, *(s16 *)((s8 *)arg0 + 0x66), 0x100) != 0) {
        return -1;
    }
    if (*(u8 *)((s8 *)s0 + 0x26F) & 0x80) {
        return -4;
    }
    if (*(s16 *)((s8 *)s0 + 0x1F2) < 0x15) {
        if ((actor_same_facing_hemi(arg0, s0) & 0xFF) == 0) {
            return 1;
        }
        if (*(s16 *)(s2 + 2) < 0x258) {
            return -2;
        }
    }
    return 1;
}

s32 cerberus_apply_bite_hit(CerberusIdleActor *arg0, s32 arg1) {
    extern u8 actor_same_facing_hemi(CerberusIdleActor *, CerberusIdleActor *);
    extern CerberusIdleGameState g_game_state;
    extern CerberusIdleActor g_player_actor;

    CerberusIdlePart *part;
    CerberusIdleSub *sub = &arg0->sub;
    CerberusIdleActor *target;
    s32 dist;
    s32 res;

    part = arg0->parts;
    part += 4;

    if (arg1 != 0) {
        target = g_game_state.partner_ptr;
    } else {
        target = &g_player_actor;
    }
    dist = 0x2BC;
    if (target->hp >= 0x15) {
        dist = 0x3E8;
    }
    if (sub->sub_flag_6 == 0) {
        if (!(target->invuln_timer & 0x80) &&
            actor_within_xz_dist(&target->pos_x, &part->world_x, dist) != 0 &&
            (arg0->ground_y - 0x708) < arg0->pos_y &&
            target->floor_no == arg0->floor_no) {
            sub->stuck_timer = 0;
            if (arg1 == 0) {
                res = pl_apply_damage(0x14, 0);
            } else {
                res = partner_ai_apply_damage(arg0, 0x14, 0);
            }
            if (res == 2 && !actor_same_facing_hemi(arg0, target) && sub->sub_flag_f == 0 && target->actor_id != 0xF) {
                sub->sub_flag_6 = res;
                arg0->move_spd = 0;
                target->invuln_timer = 0xFF;
                target->be_flg |= 0xA;
                target->cdir_y = arg0->cdir_y + 0x800;
                g_game_state.sys_flags &= ~0x04000000;
                arg0->invuln_timer |= 0x80;
            } else {
                arg0->routine_2 = 0x300;
                sub->sub_flag_6 = 1;
                if (target->hp >= 0) {
                    cerberus_set_target_damage_state(arg1, actor_same_facing_hemi(arg0, target));
                } else {
                    cerberus_set_target_death_state(arg1);
                    arg0->be_flg |= 2;
                }
            }
        }
    }
    return sub->sub_flag_6;
}

s32 cerberus_check_bite_targets(CerberusAuxActor *arg0) {
    extern CerberusAuxGameState g_game_state;

    if (arg0->fx_state != 0) {
        return 0;
    }
    do {
        if (cerberus_apply_bite_hit(arg0, 0) != 0) {
            return arg0->aux_flag_a;
        }
        if ((g_game_state.status_flg & 0x10000000) && cerberus_apply_bite_hit(arg0, 1) != 0) {
            return arg0->aux_flag_a;
        }
    } while (0);
    return 0;
}

void cerberus_spawn_fx(CerberusFxActor *arg0, u8 arg1, u8 arg2) {
    extern u32 actor_rand_u8(void);

    extern CerberusFxActor g_player_actor;

    CerberusVec3s vec;
    CerberusFxSub *sub = &arg0->sub;
    CerberusFxDesc *ent;
    CerberusFxActor *p;
    CerberusFxPart *part;
    s32 ang;
    u8 r;
    u8 flags;
    u32 type;

    if (sub->sub_flag_7 != 0) {
        ent = &k_cerberus_fx_desc_tbl[arg2];
        if (arg2 == 4) {
            p = &g_player_actor;
        } else {
            p = arg0;
        }
        r = actor_rand_u8();
        part = (CerberusFxPart *)p->parts;
        part += (arg1 & 0x7F);
        ang = p->cdir_y + (r & ((ent->angle_spread << 1) - 1)) - ent->angle_spread;
        flags = ent->fx_flags;
        type = flags & 0x7F;
        if (flags & 0x80) {
            vec.x = 0;
            vec.y = 0;
            vec.z = 0;
            esp_spawn_basic((type << 24) | (ent->fx_subtype << 16) | ent->fx_param, ang, part->world_mat, &vec);
        } else {
            vec.x = part->world_x_lo;
            vec.y = part->world_y_lo;
            vec.z = part->world_z_lo;
            esp_spawn_basic((type << 24) | (ent->fx_subtype << 16) | ent->fx_param, ang, &k_gte_identity_mtx, &vec);
        }
        sub->sub_flag_7--;
    }
}

void cerberus_set_target_damage_state(s32 arg0, s32 arg1) {
    extern CerberusFxGameState g_game_state;
    extern s32 g_player_actor;

    u8 *p;

    if (arg0 != 0) {
        p = g_game_state.partner_ptr;
    } else {
        p = (u8 *)&g_player_actor;
    }
    p[4] = 2;
    p[5] = arg1 + 2;
    p[6] = 0;
    p[7] = 0;
    p[0x26F] |= 0x80;
}

void cerberus_set_target_death_state(s32 arg0) {
    extern CerberusTargetPtrGameState g_game_state;
    extern s32 g_player_actor;

    s32 *var_v1;

    if (arg0 != 0) {
        var_v1 = g_game_state.partner_ptr;
    } else {
        var_v1 = &g_player_actor;
    }
    (*(s8 *)((s8 *)(var_v1) + (4))) = 3;
    (*(s8 *)((s8 *)(var_v1) + (5))) = 0;
    (*(s8 *)((s8 *)(var_v1) + (6))) = 0;
    (*(s8 *)((s8 *)(var_v1) + (7))) = 0;
}

void cerberus_check_zone_change(void *arg0) {
    extern CerberusFloorStatusGameState g_game_state;

    if (g_game_state.pl_floor_no != (*(u8 *)((s8 *)(arg0) + (0x1A2)))) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 9;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        g_game_state.pl_status_flg &= 0xFFDF;
    }
}

void cerberus_check_corpse_alert(s32 arg0) {
    extern CerberusStatusGameState g_game_state;

    if (g_game_state.pl_status_flg & 0x40) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 0xB;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void *cerberus_select_target(void *arg0) {
    extern CerberusEndGameState g_game_state;
    extern s32 g_player_actor;

    s32 *var_a2;
    s32 temp_a1;

    var_a2 = &g_player_actor;
    *(s8 *)((s8 *)arg0 + 0x2C3) = 0;
    if (g_game_state.status_flg & 0x10000000) {
        if ((*(s32 *)((s8 *)arg0 + 0x290) & 0xC0000000) == 0x40000000) {
            var_a2 = g_game_state.partner_ptr;
            *(s8 *)((s8 *)arg0 + 0x2C3) = 1;
        }
        temp_a1 = *(s32 *)((s8 *)arg0 + 0x290);
        if (((temp_a1 & 0xC0000000) == (s32)0x80000000)
            && ((u32)(temp_a1 & 0x3FFFFFFF) < *(u32 *)((s8 *)arg0 + 0x28C))
            && (*(s16 *)((s8 *)g_game_state.partner_ptr + 0x1F2) >= 0x15)) {
            var_a2 = g_game_state.partner_ptr;
            *(s8 *)((s8 *)arg0 + 0x2C3) = 1;
        }
    }
    return var_a2;
}
