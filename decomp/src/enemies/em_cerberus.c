/* enemies/em_cerberus.c (11 TUs, profile=gcc281_o2_asn64) */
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
    u8 bite_hit_state;
    u8 fx_burst_cnt;
    u8 ground_flag;
    u8 blood_pool_state;
    u8 lunge_air_flag;
    u8 status_bits;
    union {
        s16 s;
        u16 u;
    } turn_rate;
    u8 pad_0E;
    u8 target_partner_flag;
    s16 walk_ofs_x;
    s16 walk_ofs_z;
    u8 jump_active_flag;
    u8 no_howl_flag;
    u8 patrol_flag;
    u8 pad_17;
    u8 stall_count;
    u8 mute_death_sfx;
    u8 pad_1A[0x16];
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
    union {
        u32 words[12];
        CerberusChaseSub fields;
    } sub_data;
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
    u8 pad01[0x0E];
    u8 target_partner_flag;
    u8 pad10[0x07];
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
    union {
        s32 word;
        struct {
            s8 r0;
            s8 r1;
            s8 r2;
            s8 r3;
        } bytes;
    } routine;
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
    union {
        s16 half;
        struct {
            u8 r2;
            u8 r3;
        } bytes;
    } routine_2;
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
    u8 pad2[5];
    s8 fx_burst_cnt;
    u8 pad8[2];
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
typedef struct CerberusWork {
    s32 be_flg;
    union {
        s32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } parts;
        struct {
            s8 r0;
            s8 r1;
            s8 r2;
            s8 r3;
        } sbytes;
        struct {
            s16 hi;
            s16 lo;
        } halves;
        struct {
            u16 hi;
            u16 lo;
        } uhalves;
    } state;
    u8 pad_08[5];
    u8 em_flags_hi;
    u8 pad_0E[0x1A];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x32];
    union {
        u16 u;
        s16 s;
    } cdir_y;
    u8 pad_68[0xCC];
    s16 col_y_min;
    u8 pad_136[4];
    s16 col_y_max;
    u8 pad_13C[0x66];
    u8 floor_no;
    u8 pad_1A3[7];
    u16 type_flags;
    s32 col_flags;
    u8 pad_1B0[0x30];
    union {
        s16 s;
        u16 u;
    } move_spd;
    union {
        s16 s;
        u16 u;
    } vel_y;
    s16 vel_z;
    u8 pad_1E6[2];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 anim_frame;
            u8 anim_flags;
            u8 anim_speed;
        } bytes;
    } anim_state;
    u8 pad_1EC[6];
    s16 hp;
    union {
        s16 s;
        u16 u;
    } ai_timer;
    union {
        s16 s;
        u16 u;
    } aux_counter;
    u8 pad_1F8[0x0E];
    u8 se_flg;
    union {
        u8 u;
        s8 s;
    } spark_timer;
    u8 pad_208[0x0C];
    s32 *anim_snd_flags;
    u8 pad_218[0x1C];
    CerberusBodyPart *parts;
    u8 pad_238[0x24];
    u8 ik_flg;
    s8 head_part_idx;
    s16 ground_y;
    s16 dest_x;
    s16 dest_z;
    u8 pad_264[0x0A];
    u8 hit_part_idx;
    u8 invuln_timer;
    s16 fence_hit_flag;
    u8 pad_272[0x1A];
    u32 target_dist;
    s32 partner_dist;
    u8 pad_294[0x20];
    CerberusChaseSub sub;
} CerberusWork;
typedef struct {
    u8 pad[0x19D3C];
    CerberusWork *partner_ptr;
} CerberusFxGameState;
typedef struct {
    u8 pad[0x19D3C];
    CerberusWork *partner_ptr;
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
    CerberusWork *partner_ptr;
} CerberusEndGameState;

extern void (*k_cerberus_main_state_tbl[])(CerberusMainActor *, s32, s32);
extern u16 k_cerberus_hp_normal_tbl[];
extern u16 k_cerberus_hp_easy_tbl[];
extern u8 k_cerberus_init_ai_state_tbl[];
typedef s32 (*CerberusStateFn)();
typedef s32 (*CerberusSubstateFn)(void *, s32, s32);
extern CerberusStateFn k_cerberus_ai_state_tbl[];
extern u8 k_cerberus_wander_delay_tbl[];
extern CerberusWalkOffset k_cerberus_walk_offset_tbl[];
extern CerberusSubstateFn k_cerberus_run_substate_tbl[];
extern u16 k_cerberus_run_dist_tbl[];
extern u8 k_cerberus_circle_delay_tbl[];
extern CerberusStateFn k_cerberus_lunge_substate_tbl[];
extern CerberusStateFn k_cerberus_rest_substate_tbl[];
extern u8 k_cerberus_rest_delay_tbl[];
extern u8 k_cerberus_maul_pl_parts_tbl[];
extern u8 k_cerberus_snarl_anim_tbl[];
extern CerberusStateFn k_cerberus_win_jump_tbl[];
extern CerberusStateFn k_cerberus_fence_jump_tbl[];
extern CerberusStateFn k_cerberus_drop_in_tbl[];
extern CerberusSubstateFn k_cerberus_damage_weapon_tbl[];
extern CerberusSubstateFn k_cerberus_damage_std_tbl[];
extern u16 k_cerberus_damage_stun_tbl[];
extern CerberusSubstateFn k_cerberus_damage_combo_tbl[];
extern CerberusStateFn k_cerberus_damage_launch_tbl[];
extern void (*k_cerberus_die_weapon_tbl[])(void *);
extern void (*k_cerberus_die_std_weapon_tbl[])(void *);
extern void (*k_cerberus_die_std_sub_tbl[])(void *);
extern CerberusStateFn k_cerberus_die_midair_tbl[];
extern CerberusSaveHiState g_game_state_save_hi;
extern u8 k_cerberus_gib_part_ids[];
extern CerberusStateFn k_cerberus_die_blast_tbl[];
extern CerberusStateFn k_cerberus_die_spark_tbl[];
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
extern void actor_apply_grapple_offset(void *, s32, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s16);
extern u32 actor_rand_u8(void);
extern u8 actor_same_facing_hemi(void *, void *);
extern void actor_set_defeated_flag();
extern s32 actor_trigger_anim_sfx(void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern u8 blk_path_pick_random_zone(void);
extern s32 blk_path_update_enemy_route(void *, void *, s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern u8 g_game_state[];
extern u8 g_player_actor[];
void cerberus_init_jump_arc(CerberusWork *actor, s16 move_spd, s16 vel_y);
s32 cerberus_update_jump_physics(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
s32 cerberus_update_land_physics(CerberusJumpActor *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_maul_bite(CerberusBiteActor *actor, s32 anim_chunk, s32 anim_delta);
s32 cerberus_maul_finish(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_feast_eat(CerberusHowlActor *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_taunt_snarl(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_taunt_circle(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_damage_combo_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_damage_combo_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_set_hurtbox_size(CerberusWork *actor, s32 stand_flag);
void cerberus_spawn_body_gibs(CerberusWork *actor);
void cerberus_expand_blood_pool(CerberusShadowActor *actor);
void cerberus_pl_death_mauled(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
s32 cerberus_update_shadow(CerberusWork *actor);
void cerberus_accel_speed(CerberusWork *actor, s32 accel, s32 max_speed);
void cerberus_decel_speed(CerberusWork *actor, s32 decel, s32 min_speed);
void cerberus_set_run_lean_anim(CerberusWork *actor, s16 turn_step);
s32 cerberus_check_lunge_range(CerberusWork *actor);
s32 cerberus_check_bite_targets(CerberusAuxActor *actor);
void cerberus_spawn_fx(CerberusFxActor *actor, u8 part_idx, u8 fx_idx);
void cerberus_set_target_damage_state(s32 is_partner, s32 hit_hemi);
void cerberus_set_target_death_state(s32 is_partner);
void cerberus_check_zone_change(CerberusWork *actor);
void cerberus_check_corpse_alert(CerberusWork *actor);
CerberusWork *cerberus_select_target(CerberusWork *actor);

void cerberus_update(CerberusMainActor *actor) {

    if (((CerberusMainGameState *)g_game_state)->event_flg & 0x20000000) {
        return;
    }
    if (actor->invuln_timer & 0x7F) {
        actor->invuln_timer--;
    }
    if (actor->ai_step_c != 0) {
        actor->ai_step_c--;
    }
    k_cerberus_main_state_tbl[actor->routine_0](actor, actor->anim_chunk_ptr, actor->anim_delta_ptr);
    col_resolve_actor_all(actor);
    col_check_actor_bg(actor, 0x400);
    if ((actor->pos_x == actor->spawn_x && actor->pos_z == actor->spawn_z) || actor->em_flags_hi != 0xFF) {
        actor->ai_step_a++;
    } else {
        actor->ai_step_a = 0;
    }
}

void cerberus_init(CerberusInitActor *actor, s32 anim_chunk, s32 anim_delta) {


    CerberusChaseSub *s2 = &actor->sub_data.fields;
    u32 i;
    u32 r;

    actor->st.w = 0x01000000;
    actor->neck_rot_z = 0;
    actor->neck_rot_y = 0;
    actor->neck_rot_x = 0;
    for (i = 0; i < 12; i++) {
        actor->sub_data.words[i] = 0;
    }

    r = actor_rand_u8() & 3;
    actor->hp = ((((CerberusInitGameState *)g_game_state)->sys_flags & 0x20) ? k_cerberus_hp_easy_tbl[actor_rand_u8() & 0xF] : k_cerberus_hp_normal_tbl[actor_rand_u8() & 0xF]) + r;

    actor->dmg_type = 0xD;
    actor->dmg_zone = 0xD;
    actor->dmg_dir = 0xD;
    shadow_alloc_slot(actor->shadow_slot, 0, 0x025804B0, 0, &actor->pos_x);

    actor->ai_mode = 1;
    actor->col_center_x = 0x1F4;
    actor->col_center_z = 0;
    actor->col_y_min = -0x3E8;
    actor->dmg_radius = 0x258;
    actor->col_y_max = 0x3E8;
    actor->col_half_d = 0x258;
    actor->col_radius_x = 0x258;
    actor->col_radius_z = 0x258;
    actor->shadow_radius = 0x258;
    actor->target_actor = (void *)g_player_actor;
    actor->ik_flg = 0;
    actor->head_part_idx = 2;

    for (i = 2; i < 4; i++) {
        CerberusInitPart *p = &actor->parts[i];
        p->ik_param_0 = 0;
        p->ik_param_1 = 0;
        p->ik_param_2 = 0x20;
        p->ik_param_3 = 0;
        p->ik_param_4 = 0x180;
        p->ik_param_5 = 0x80;
    }

    actor->move_spd = 0;
    actor->vel_y = 0;
    actor->vel_z = 0;
    actor->st.b.routine_1 = k_cerberus_init_ai_state_tbl[actor->type_flags & 0x7F];

    switch (actor->type_flags) {
    case CERB_SPAWN_IDLE_A:
    case CERB_SPAWN_IDLE_B:
    case CERB_SPAWN_IDLE_C:
        actor->anim_state = ((actor_rand_u8() & 0x3F) << 16) + 0x01000F00;
        actor->be_flg |= 0x0C000000;
        break;
    case CERB_SPAWN_RUN_A:
    case CERB_SPAWN_RUN_B:
        actor->anim_state = ((actor_rand_u8() & 0xF) << 16) + 0x02000F00;
        actor->be_flg |= 0x0C000000;
        break;
    case CERB_SPAWN_LYING_WAIT:
        actor->anim_state = 0x06000F00;
        actor->be_flg |= 0x04000000;
        break;
    case CERB_SPAWN_FEAST:
        actor->anim_state = ((actor_rand_u8() & 0x1F) << 16) + 0x0B000F00;
        actor->se_flg = (actor_rand_u8() & 3) + 1;
        actor->ik_flg &= ~2;
        s2->no_howl_flag = 1;
        actor->st.b.routine_3 = 1;
    case CERB_SPAWN_REST:
        actor->anim_state = 0xF00;
        s2->no_howl_flag = 1;
        actor->be_flg |= 0x08000000;
        break;
    case CERB_SPAWN_PATROL:
        actor->anim_state = ((actor_rand_u8() & 0x3F) << 16) + 0x01000F00;
        s2->patrol_flag = 1;
        actor->be_flg |= 0x0C000000;
        break;
    default:
        actor->be_flg |= 0x0C000000;
        break;
    }

    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
    ((CerberusInitGameState *)g_game_state)->rdt_em_ptr = (void *)cerberus_pl_death_mauled;
}

void cerberus_ai_dispatch(CerberusWork *actor) {

    k_cerberus_ai_state_tbl[actor->state.parts.r1]();
    if (*actor->anim_snd_flags & 0x40000) {
        sndmgr_queue_actor_sfx(8, actor);
    }
}

s32 cerberus_wander_step(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 route_reached;
    u16 next_counter;
    u8 sub_state;
    CerberusChaseSub *sub;

    route_reached = 0;
    sub_state = actor->state.parts.r2;
    sub = &actor->sub;
    switch (sub_state) {
    case CERB_WANDER_INIT:
        actor->move_spd.s = 0x1E;
        actor->state.parts.r2 = 1U;
        actor->vel_z = 0;
        actor->ik_flg = (u8) (actor->ik_flg | 2);
        actor->be_flg = (s32) ((actor->be_flg & 0xEFFFFFFF) | 0x04000000);
        sub->air_flag = 0;
        sub->no_howl_flag = 0;
        actor->invuln_timer = (u8) (actor->invuln_timer & 0x7F);
        break;
    case CERB_WANDER_WALK:
        actor_apply_local_vel_xz(actor, 0);
        if (actor->col_flags & 1) {
            { s32 r = actor_rand_u8(); u8 v = 3; if (!(r & 0x1F)) v = 2; actor->state.parts.r2 = v; }
            actor->sub.zone = blk_path_pick_random_zone();
            if (actor->state.parts.r2 == 2) {
                actor->aux_counter.u = 0x5AU;
                actor->anim_state.word = 0xF00;
            }
        }
        break;
    case CERB_WANDER_PAUSE:
        next_counter = actor->aux_counter.u - 1;
        actor->aux_counter.u = next_counter;
        if ((next_counter << 0x10) == 0) {
            actor->state.parts.r2 = 3U;
            actor->anim_state.word = 0x01000F00;
        }
        break;
    case CERB_WANDER_TURN_ZONE:
        route_reached = blk_path_update_enemy_route(actor, 0, actor->sub.zone, 1) & 0xFF;
        actor_turn_toward_xz(actor, actor->dest_x, actor->dest_z, 0x10);
        actor_apply_local_vel_xz(actor, 0);
        if (!(actor->col_flags & 1)) {
            actor->state.parts.r2 = 1U;
        }
        break;
    }
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
    cerberus_update_shadow(actor);
    if ((sub->fx_burst_cnt == 0) && !(actor_rand_u8() & 0x3F)) {
        sub->fx_burst_cnt = k_cerberus_wander_delay_tbl[actor_rand_u8() & 7];
    }
    cerberus_spawn_fx((CerberusFxActor *)actor, 4, 6);
    return route_reached;
}

void cerberus_state_idle(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    s32 route_reached;

    route_reached = cerberus_wander_step(actor, anim_chunk, anim_delta);
    if (((CerberusThinkGameState *)g_game_state)->pl_floor_no == actor->floor_no) {
        if ((actor->target_dist < 0xFA0U) || (route_reached == 1) || (((CerberusThinkGameState *)g_game_state)->pl_status_flg & 0x20)) {
            actor->state.sbytes.r1 = 1;
            actor->state.halves.lo = 0;
        } else if (((CerberusThinkGameState *)g_game_state)->hud_flg & 1) {
            actor->state.sbytes.r1 = 2;
            actor->state.halves.lo = 0;
        }
    }
    cerberus_check_corpse_alert(actor);
}

void cerberus_state_walk(CerberusWalkActor *actor, s32 anim_chunk, s32 anim_delta) {


    s32 goal_pos[3];
    CerberusWalkTarget *tgt;

    if (actor->state.b.routine_2 == 0) {
        actor->state.b.routine_2 = 1;
        actor->move_spd = 0x1E;
        actor->vel_z = 0;
        actor->se_flg = 0;
        actor->air_flag = 0;
        actor->howl_flag = 0;
        actor->ik_flg &= 0xFD;
        actor->invuln_timer &= 0x7F;
        actor->be_flg = (actor->be_flg & 0xEFFFFFFF) | 0x04000000;
        actor->walk_ofs_x = k_cerberus_walk_offset_tbl[actor_rand_u8() & 7].offset_val;
        actor->walk_ofs_z = k_cerberus_walk_offset_tbl[actor_rand_u8() & 7].offset_val;
    }
    tgt = cerberus_select_target(actor);
    goal_pos[0] = tgt->pos_x + actor->walk_ofs_x;
    goal_pos[1] = tgt->pos_y;
    goal_pos[2] = tgt->pos_z + actor->walk_ofs_z;
    blk_path_update_enemy_route(actor, goal_pos, 0, 0);
    actor->cdir_y += actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, 0x10);
    actor_apply_local_vel_xz(actor, 0);
    if (actor->target_dist < 0xBB8U) {
        actor->se_flg++;
        if (((CerberusWalkGameState *)g_game_state)->hud_flg & 4) {
            actor->se_flg += 0x14;
        }
        if (actor_is_outside_yaw_cone(&actor->pos_x, &tgt->pos_x, actor->cdir_y, 0x80) == 0 && actor->target_dist >= 0x259U) {
            actor->routine_1 = 3;
            actor->state.half = 0;
        }
    } else {
        if (actor->se_flg != 0) {
            actor->se_flg--;
        }
        if (actor_is_outside_yaw_cone(&actor->pos_x, &tgt->pos_x, actor->cdir_y, 0x80) == 0 && (((CerberusWalkGameState *)g_game_state)->hud_flg & 4)) {
            actor->se_flg += 0x14;
        }
    }
    if (actor->se_flg >= 0x41 || (((CerberusWalkGameState *)g_game_state)->hud_flg & 1) || (((CerberusWalkGameState *)g_game_state)->pl_status_flg & 0x20)) {
        actor->routine_1 = 2;
        actor->state.half = 0;
        actor->se_flg = 0;
    }
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
    cerberus_update_shadow(actor);
    if (actor->status_bits == 0) {
        if (!(actor_rand_u8() & 0x3F)) {
            actor->status_bits = k_cerberus_wander_delay_tbl[actor_rand_u8() & 7];
        }
    }
    cerberus_spawn_fx(actor, 4, 6);
    cerberus_check_zone_change(actor);
    cerberus_check_corpse_alert(actor);
}

void cerberus_state_run_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    k_cerberus_run_substate_tbl[actor->state.parts.r2](actor, anim_chunk, anim_delta);
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
    cerberus_update_shadow(actor);
    cerberus_check_zone_change(actor);
    cerberus_check_corpse_alert(actor);
}

void cerberus_run_init(CerberusWork *actor) {

    CerberusChaseSub *sub;

    sub = &actor->sub;
    actor->state.sbytes.r2 = 1;
    actor->anim_state.word = 0x02000F00;
    sub->jump_active_flag = 0;
    sub->air_flag = 0;
    sub->no_howl_flag = 0;
    actor->invuln_timer = (u8) (actor->invuln_timer & 0x7F);
    actor->ik_flg = (u8) (actor->ik_flg & 0xFD);
    actor->be_flg = (s32) ((actor->be_flg & 0xEFFFFFFF) | 0x0C000000);
    sub->turn_rate.u = 0x60U;
    if (em_util_find_active_by_type(actor, 0, 0x20, 0) != 0) {
        sub->turn_rate.u = k_cerberus_run_dist_tbl[actor_rand_u8() & 7];
    }
    if (sub->patrol_flag != 0) {
        actor->state.halves.lo = 0x300;
        actor->sub.zone = blk_path_pick_random_zone();
        sub->jump_active_flag = 1;
        sub->stall_count = 0;
        actor->aux_counter.s = 0;
    }
}

void cerberus_run_chase(CerberusWork *actor) {

    s32 res;
    s32 turn_step;
    CerberusTargetActor *target;
    CerberusChaseSub *p = &actor->sub;

    cerberus_accel_speed(actor, 0x28, 0xF0);
    turn_step = 0;
    if (p->bypass_timer == 0) {
        target = (CerberusTargetActor *)cerberus_select_target(actor);
        blk_path_update_enemy_route(actor, target->pos_block, 0, 0);
        turn_step = actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, p->turn_rate.s);
        if (p->stall_count >= 0x10 && turn_step == 0) {
            turn_step = p->turn_rate.s;
        }
        actor->cdir_y.u += turn_step;
    } else {
        if (--p->bypass_timer == 0 || (actor->col_flags & 1)) {
            p->bypass_timer = 0;
            p->ground_flag = 0;
        }
    }
    actor_apply_local_vel_xz(actor, 0);
    cerberus_set_run_lean_anim(actor, (s16)turn_step);
    res = cerberus_check_lunge_range(actor);
    if (res != 0) {
        if (res < 0) {
            p->stuck_timer.u += 0xA;
            if (res == -2) {
                actor->state.sbytes.r1 = 8;
                actor->state.halves.lo = 0;
                return;
            }
            if (res == -4) {
                p->turn_flag = 1;
            }
        } else {
            actor->state.sbytes.r1 = 3;
            actor->state.halves.lo = 0;
            return;
        }
    }
    if (p->stuck_timer.s >= 0x1C3) {
        if (target->hp >= 0x15) {
            p->stuck_timer.u = 0;
        }
        p->turn_flag = 1;
    }
    if (p->turn_flag != 0) {
        p->turn_flag = 0;
        actor->state.halves.lo = 0x200;
    }
}

void cerberus_run_turn(CerberusWork *actor) {

    s16 turn_step;
    s16 next_yaw_accum;
    s32 abs_yaw_accum;

    if (actor->state.parts.r3 == 0) {
        actor->state.parts.r3 = 1U;
        actor->ai_timer.s = 0;
    }
    blk_path_update_enemy_route(actor, &cerberus_select_target(actor)->pos_x, 0, 0);
    turn_step = actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, 0x60);
    actor_apply_local_vel_xz(actor, -actor->ai_timer.s);
    cerberus_set_run_lean_anim(actor, turn_step);
    if (actor->state.parts.r3 == 1) {
        cerberus_decel_speed(actor, 6, 0xA);
        if (actor->move_spd.s < 0xB) {
            actor->state.parts.r3 = (u8) (actor->state.parts.r3 + 1);
        }
    } else {
        cerberus_accel_speed(actor, 6, 0xF0);
    }
    next_yaw_accum = (u16) actor->ai_timer.s + turn_step;
    abs_yaw_accum = next_yaw_accum;
    actor->cdir_y.u = (u16) (actor->cdir_y.u + turn_step);
    actor->ai_timer.s = next_yaw_accum;
    if (abs_yaw_accum < 0) {
        abs_yaw_accum = -abs_yaw_accum;
    }
    if ((abs_yaw_accum >= 0x800) || !(turn_step & 0xFFFF)) {
        actor->state.sbytes.r2 = 1;
    }
}

void cerberus_run_circle(CerberusRunActor *actor) {


    CerberusRunSub *sub;
    CerberusRunTarget *tgt;
    s32 res;
    s32 turn;
    s32 turn2;
    s32 dx;
    s32 dz;

    sub = &actor->sub;
    if (actor->sub.target_partner_flag != 0) {
        tgt = ((CerberusRunGameState *)g_game_state)->partner_ptr;
    } else {
        tgt = ((CerberusRunTarget *)g_player_actor);
    }
    if (sub->stall_count != 0) {
        sub->stall_count--;
    }
    cerberus_accel_speed(actor, 0x28, 0xF0);
    res = blk_path_update_enemy_route(actor, 0, sub->zone, 1) & 0xFF;
    turn = actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, 0x40);
    turn2 = actor_calc_turn_step_xz(actor, tgt->pos_x, tgt->pos_y, 0x80);
    if (actor->aux_counter != 0) {
        turn = actor->se_flg;
        actor->aux_counter--;
    } else if (actor->ai_step_a >= 0x10) {
        actor->aux_counter = 0x1E;
        if (turn != 0) {
            actor->se_flg = -turn;
        } else {
            actor->se_flg = -(turn2 >> 1);
        }
    }
    actor->cdir_y += turn;
    actor_apply_local_vel_xz(actor, 0);
    cerberus_set_run_lean_anim(actor, turn);
    if (actor->state.b.routine_3 == 0 ||
        (res == 1 && (dx = actor->pos_x - actor->dest_x, dz = actor->pos_z - actor->dest_z,
                      gte_sqrt_u32(dx * dx + dz * dz) < 1000))) {
        actor->state.b.routine_3 = 1;
        res = sub->zone;
        sub->zone = blk_path_pick_random_zone();
        if (res == sub->zone) {
            sub->zone = res + 1;
        }
        sub->zone = (s32)sub->zone % *((CerberusRunGameState *)g_game_state)->rdt_hdr->floor_data;
    }
    if (sub->stall_count == 0 && (cerberus_check_lunge_range(actor) != 0 || turn2 == 0)) {
        actor->routine_1 = 3;
        actor->state.half = 0;
        sub->stall_count = k_cerberus_circle_delay_tbl[actor_rand_u8() & 7] + 0x1E;
    }
}

void cerberus_state_lunge_dispatch(CerberusWork *actor) {

    k_cerberus_lunge_substate_tbl[actor->state.parts.r2]();
    cerberus_update_shadow(actor);
    cerberus_spawn_fx((CerberusFxActor *)actor, 4, 0);
}

void cerberus_lunge_prep(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    if (actor->state.parts.r3 == 0) {
        actor->state.parts.r3 = 1;
        cerberus_init_jump_arc(actor, 0x41, -0x118);
        actor->ik_flg |= 2;
        if (actor->anim_state.bytes.anim_id == 12) {
            actor->cdir_y.u -= 0x20;
        } else if (actor->anim_state.bytes.anim_id == 13) {
            actor->cdir_y.u += 0x20;
        }
    }
    actor_apply_local_vel_xz(actor, 0);
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
    if (--actor->ai_timer.s == 0) {
        actor->state.halves.lo = 0x100;
        actor->move_spd.s = 0x118;
        actor->sub.air_flag = 1;
        actor->sub.lunge_air_flag = 1;
        actor->be_flg = (actor->be_flg | 0x10000000) & 0xFBFFFFFF;
        sndmgr_queue_actor_sfx(3, actor);
        ((CerberusJumpGameState *)g_game_state)->pl_status_flg |= 0x20;
    }
}

void cerberus_init_jump_arc(CerberusWork *actor, s16 move_spd, s16 vel_y) {
    actor->ai_timer.s = 8;
    actor->move_spd.s = move_spd;
    actor->vel_y.s = vel_y;
    actor->anim_state.word = 0x14000700;
    actor->sub.bite_hit_state = 0;
    actor->sub.fx_burst_cnt = 0;
    actor->be_flg = (s32) ((actor->be_flg & 0xEFFFFFFF) | 0x04000000);
}

void cerberus_lunge_air(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 jump_status;
    CerberusChaseSub *sub;

    sub = &actor->sub;
    jump_status = cerberus_update_jump_physics(actor, anim_chunk, anim_delta);
    if (jump_status > 0) {
        pad_rumble_add_small(5, 0);
        pad_rumble_add_large(5, 0xC8, 0);
        return;
    }
    if (jump_status < 0) {
        if (sub->bite_hit_state == 2) {
            actor->state.sbytes.r1 = 7;
            actor->state.halves.lo = 0;
            return;
        }
        actor->state.halves.lo = 0x200;
        actor->anim_state.word = 0x15000F00;
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
        sub->lunge_air_flag = 0;
        sub->stuck_timer.u = (u16) (sub->stuck_timer.u + 0x14);
    }
}

s32 cerberus_update_jump_physics(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    s32 jump_status;

    actor_apply_local_vel_yz(actor, 0, 0);
    actor->vel_y.u = (u16) (actor->vel_y.u + 0x28);
    jump_status = cerberus_check_bite_targets((CerberusAuxActor *)actor) == 1;
    if (((s16) actor->vel_y.u >= 0) && (jump_status == 0)) {
        jump_status = -1;
    } else if (actor->anim_state.bytes.anim_frame != 0) {
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
    }
    return jump_status;
}

void cerberus_lunge_land(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {
    if (cerberus_update_land_physics((CerberusJumpActor *)actor, anim_chunk, anim_delta) != 0) {
        actor->state.sbytes.r1 = 2;
        actor->state.halves.lo = 0;
        actor->sub.bypass_timer = 0;
        actor->sub.bite_hit_state = 0;
    }
}

s32 cerberus_update_land_physics(CerberusJumpActor *actor, s32 anim_chunk, s32 anim_delta) {

    if (actor->routine_3 == 0) {
        actor_apply_local_vel_yz(actor, 0, 0);
        actor->vel_y += 0x28;
        if (actor->pos_y >= actor->ground_y) {
            actor->routine_3 = 1;
            actor->air_flag = 0;
            actor->pos_y = actor->ground_y;
            actor->be_flg = (actor->be_flg & ~0x10000000) | 0x04000000;
            sndmgr_queue_actor_sfx(10, actor);
        }
        if (actor->anim_frame != 8) {
            skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
            return 0;
        }
    } else {
        actor_apply_local_vel_xz(actor, 0);
        cerberus_decel_speed(actor, 0x40, 0xF0);
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100)) {
            return 1;
        }
    }
    return 0;
}

void cerberus_lunge_bounce(CerberusLungeActor *actor, s32 anim_chunk, s32 anim_delta) {

    CerberusLungeSub *sub = &actor->sub_data;

    switch (actor->routine_2.b.routine_3) {
    case CERB_BOUNCE_INIT:
        actor->routine_2.b.routine_3 = 1;
        actor->anim_state.w = 0x16000F00;
        actor->ai_timer = 0;
        actor->move_spd >>= 2;
        sub->sub_flag_6 = 0;
        sub->sub_flag_7 = 4;
    case CERB_BOUNCE_AIR:
        actor_apply_local_vel_yz(actor, 0x800, 0);
        actor->vel_y += 0x28;
        if (actor->pos_y >= actor->ground_y) {
            actor->routine_2.b.routine_3 = 2;
            actor->sub_data.air_flag = 0;
            actor->pos_y = actor->ground_y;
            actor->be_flg = (actor->be_flg & ~0x10000000) | 0x04000000;
            sndmgr_queue_actor_sfx(0xA, actor);
        }
        if (actor->anim_state.b.b1 < 0x11) {
            skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
        } else {
            actor->move_spd = 0;
        }
        break;
    case CERB_BOUNCE_LAND:
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100) != 0) {
            actor->routine_1 = 2;
            actor->routine_2.h = 0;
            sub->bypass_timer = k_cerberus_wander_delay_tbl[actor_rand_u8() & 7];
        }
        break;
    }
    if (actor->ai_timer < 0x800) {
        actor->cdir_y += 0x80;
        actor->ai_timer += 0x80;
    }
}

void cerberus_state_rest_dispatch(CerberusWork *actor) {
    k_cerberus_rest_substate_tbl[actor->state.parts.r2]();
}

void cerberus_rest_wait(CerberusLungeTarget *actor, s32 anim_chunk, s32 anim_delta) {

    CerberusLungeTarget *p;
    u32 dist;

    if (actor->death_flag != 0) {
        p = ((CerberusLungeGameState *)g_game_state)->partner_ptr;
    } else {
        p = ((CerberusLungeTarget *)g_player_actor);
    }
    dist = 3500;
    if ((p->routine.word & 0xFFFF0000) == 0x01020000) {
        dist = 5000;
    }
    if (actor->target_dist <= dist) {
        actor->routine.bytes.r2 = 2;
        actor->anim_state = 0x08000F00;
    } else if ((((CerberusLungeGameState *)g_game_state)->hud_flg & 1) || (((CerberusLungeGameState *)g_game_state)->pl_status_flg & 0x20)) {
        if (!(((CerberusLungeGameState *)g_game_state)->pl_status_flg & 0x80)) {
            actor->routine.bytes.r2 = 2;
            actor->anim_state = 0x08000F00;
            ((CerberusLungeGameState *)g_game_state)->pl_status_flg |= 0x80;
        } else {
            actor->ai_timer = k_cerberus_circle_delay_tbl[actor_rand_u8() & 7];
            actor->routine.bytes.r2 = 1;
        }
    }
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
}

s32 cerberus_rest_alert(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u16 next_timer;

    next_timer = actor->ai_timer.u - 1;
    actor->ai_timer.u = next_timer;
    if ((next_timer << 0x10) == 0) {
        actor->state.sbytes.r2 = 2;
        actor->anim_state.word = 0x08000F00;
    }
    return skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
}

void cerberus_rest_standup(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100) != 0) {
        actor->state.halves.lo = 0x300;
        actor->be_flg = (s32) (actor->be_flg | 0x08000000);
        actor->type_flags = (u16) (actor->type_flags & 0xDFFF);
    }
}

void cerberus_rest_recover(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u16 next_timer;

    if (actor->state.parts.r3 == 0) {
        s32 idx;
        s32 r;
        actor->state.parts.r3 = 1U;
        idx = actor_rand_u8();
        r = k_cerberus_rest_delay_tbl[idx & 7];
        actor->anim_state.word = 0x1F00;
        actor->ai_timer.u = r;
    }
    next_timer = actor->ai_timer.u - 1;
    actor->ai_timer.u = next_timer;
    if ((next_timer << 0x10) == 0) {
        actor->anim_state.word = 0x01000F00;
        actor->state.sbytes.r1 = 1;
        actor->state.halves.lo = 0;
    }
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
    cerberus_update_shadow(actor);
}

void cerberus_state_bark(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u8 anim_id;

    if (actor->state.parts.r2 == 0) {
        actor->state.parts.r2 = 1U;
        actor->anim_state.word = 0x03000300;
        actor->sub.fx_burst_cnt = 0x20;
        actor->ik_flg = (u8) (actor->ik_flg & 0xFD);
    }
    if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x400) != 0) {
        anim_id = actor->anim_state.bytes.anim_id;
        if (anim_id != 4) {
            actor->anim_state.word = (s32) (((anim_id + 1) << 0x18) + 0x300);
            if (actor->anim_state.bytes.anim_id == 4) {
                sndmgr_queue_actor_sfx(4, actor);
            }
        } else {
            actor->state.word = 0x01020000;
        }
    }
    cerberus_update_shadow(actor);
    cerberus_spawn_fx((CerberusFxActor *)actor, 4, 6);
}

void cerberus_state_backstep(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    CerberusWork *target;
    u8 tmp;

    if (actor->sub.target_partner_flag != 0) {
        target = (CerberusWork *)((CerberusBitePtrGameState *)g_game_state)->partner_ptr;
    } else {
        target = (CerberusWork *)g_player_actor;
    }
    if (actor->state.parts.r2 == 0) {
        actor->state.parts.r2 = 1;
        actor->move_spd.s = 0x32;
        actor->anim_state.word = 0x09000300;
        actor->ik_flg &= ~2;
    }
    tmp = actor->anim_state.bytes.anim_frame;
    if (tmp < 0xF) {
        if (tmp >= 8) {
            cerberus_decel_speed(actor, 0x20, 0x1E);
        }
        actor_apply_local_vel_xz(actor, 0x800);
        actor_turn_toward_xz(actor, target->pos_x, target->pos_z, 0x40);
    }
    if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x400) != 0) {
        actor->state.word = 0x01020000;
    }
    cerberus_update_shadow(actor);
}

void cerberus_state_maul_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {
    if (actor->state.parts.r2 == 0) {
        cerberus_maul_bite((CerberusBiteActor *)actor, anim_chunk, anim_delta);
        return;
    }
    cerberus_maul_finish(actor, anim_chunk, anim_delta);
}

void cerberus_maul_bite(CerberusBiteActor *actor, s32 anim_chunk, s32 anim_delta) {


    CerberusPlayerWork *pl = &((CerberusBiteGameState *)g_game_state)->s18000.pl;
    CerberusBiteSub *sub = &actor->sub_data;
    u32 i;
    CerberusBitePart *p;

    if (actor->routine_3 == 0) {
        actor->routine_3 = 1;
        sub->ground_flag = 0;
        actor->move_spd = 0;
        actor->se_flg = 0xC;
        actor->anim_state = 0x17001F00;
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        sub->sub_flag_7 = 0;
        pl->target_actor = actor;
        actor_sync_grapple_origin(pl, anim_chunk, anim_delta, 0);
        pl->grapple_data_a = actor->grapple_data_a;
        pl->grapple_data_b = actor->grapple_data_b;
        pl->invuln_timer |= 0x80;
        pl->cdir_y = actor->cdir_y + 0x800;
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
        actor_sync_grapple_origin(pl, anim_chunk, anim_delta, 0);
        actor_apply_grapple_offset(actor, anim_chunk, anim_delta, 0);
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80) != 0) {
            ((CerberusBiteAltActor *)actor)->routine_23 = 0x100;
            actor->anim_state = 0x18001F00;
            actor_extract_anim_root_delta(actor, anim_chunk, anim_delta, 0);
            skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
            ((CerberusBiteAltActor *)actor)->status_bits = 0;
            return;
        }
        if (((CerberusBiteAltActor *)actor)->anim_frame == 0x62) {
            sub->sub_flag_7 = 0x12;
            p = &actor->parts[4];
            p->flags |= 0x80;
            p->ik_param_0 = 0x60;
            p->ik_param_2 = 0x101010;
        }
        if (((CerberusBiteAltActor *)actor)->anim_frame == 0x66) {
            for (i = 0; i < 4; i++) {
                p = &((CerberusBiteGameState *)g_game_state)->s18000.pl.parts[k_cerberus_maul_pl_parts_tbl[i]];
                p->ik_param_0 = 0x60;
                p->ik_param_2 = 0x101010;
                p->flags |= 0x80;
            }
        }
    }
    if (actor->se_flg == 0 || (pl->actor_id & 1)) {
        if (sub->ground_flag == 0) {
            sub->ground_flag = 1;
            ((CerberusBiteGameState *)g_game_state)->s18000.sys_flags |= 0x04000100;
            ((CerberusBiteGameState *)g_game_state)->s18000.pl_status_flg |= 0x40;
        }
        actor_apply_local_vel_yz(actor, 0, 0);
        actor->vel_y += 0x28;
        if (actor->pos_y >= actor->ground_y) {
            actor->pos_y = actor->ground_y;
            actor->vel_y = 0;
            ((CerberusBiteAltActor *)actor)->air_flag = 0;
        }
        if (pl->actor_id & 1) {
            actor->se_flg--;
        }
    } else {
        actor->se_flg--;
    }
    cerberus_spawn_fx(actor, 4, 0);
    cerberus_spawn_fx(actor, 8, 4);
    cerberus_spawn_fx(actor, 8, 4);
    actor_trigger_anim_sfx(actor);
}

s32 cerberus_maul_finish(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 anim_done;
    u16 next_timer;

    if (actor->state.parts.r3 == 0) {
        actor_extract_anim_root_delta(actor, anim_chunk, anim_delta, 0);
        anim_done = skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        actor_apply_local_vel_xz(actor, 0);
        if (anim_done != 0) {
            actor->state.parts.r3 = 1U;
            actor->ai_timer.u = 2U;
            actor->anim_state.word = 0x19001F00;
            actor_extract_anim_root_delta(actor, anim_chunk, anim_delta, 0);
            skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        }
    } else {
        actor_extract_anim_root_delta(actor, anim_chunk, anim_delta, 0);
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80) != 0) {
            next_timer = actor->ai_timer.u - 1;
            actor->ai_timer.u = next_timer;
            if ((next_timer << 0x10) == 0) {
                actor->state.sbytes.r1 = 0xC;
                actor->state.halves.lo = 0;
            }
        }
    }
    return actor_trigger_anim_sfx(actor);
}

void cerberus_state_flee(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s16 turn_step;
    u16 next_timer;
    CerberusChaseSub *sub;

    sub = &actor->sub;
    if (actor->state.parts.r2 == 0) {
        actor->state.parts.r2 = 1U;
        actor->sub.zone = blk_path_pick_random_zone();
        actor->ai_timer.u = (u16) (k_cerberus_rest_delay_tbl[actor_rand_u8() & 7] + 0x1E);
        sub->stuck_timer.u = (u16) (sub->stuck_timer.u + 0x12C);
    }
    cerberus_select_target(actor);
    blk_path_update_enemy_route(actor, 0, actor->sub.zone, 1);
    turn_step = actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, sub->turn_rate.s);
    actor->cdir_y.u = (u16) (actor->cdir_y.u + turn_step);
    actor_apply_local_vel_xz(actor, 0);
    next_timer = actor->ai_timer.u - 1;
    actor->ai_timer.u = next_timer;
    if ((next_timer << 0x10) == 0) {
        actor->state.sbytes.r1 = 2;
        actor->state.uhalves.lo = 0;
        sub->bypass_timer = 0;
    }
    cerberus_set_run_lean_anim(actor, turn_step);
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
    cerberus_update_shadow(actor);
    cerberus_check_zone_change(actor);
}

s32 cerberus_state_pause(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u16 next_timer;

    if (actor->state.parts.r2 == 0) {
        actor->state.parts.r2 = 1U;
        actor->ai_timer.u = 0x3CU;
        actor->anim_state.word = 0xF00;
    }
    next_timer = actor->ai_timer.u - 1;
    actor->ai_timer.u = next_timer;
    if ((next_timer << 0x10) == 0) {
        actor->state.sbytes.r1 = 0;
        actor->state.halves.lo = 0;
        actor->anim_state.word = 0x01000F00;
    }
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
    return cerberus_update_shadow(actor);
}

void cerberus_state_patrol(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    cerberus_wander_step(actor, anim_chunk, anim_delta);
    if ((((CerberusThinkGameState *)g_game_state)->pl_floor_no == actor->floor_no) && (((u32) actor->target_dist < 0xFA0U) || (((CerberusThinkGameState *)g_game_state)->pl_status_flg & 0x20) || (((CerberusThinkGameState *)g_game_state)->hud_flg & 1))) {
        actor->state.sbytes.r1 = 2;
        actor->state.halves.lo = 0;
    }
}

void cerberus_state_approach_corpse(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    CerberusWork *s0;

    s0 = (CerberusWork *)((CerberusAlertGameState *)g_game_state)->partner_ptr;
    if (!(((CerberusAlertGameState *)g_game_state)->status_flg & 0x10000000) || s0->hp != 0) {
        s0 = (CerberusWork *)g_player_actor;
    }
    switch (actor->state.parts.r2) {
    case CERB_CORPSE_INIT:
        actor->state.parts.r2 = 1;
        actor->move_spd.s = 0x1E;
        actor->vel_z = 0;
        actor->sub.air_flag = 0;
        actor->sub.no_howl_flag = 0;
        actor->ik_flg &= 0xFD;
        actor->anim_state.word = ((actor_rand_u8() & 0x3F) << 0x10) + 0x01000F00;
    case CERB_CORPSE_WALK:
        blk_path_update_enemy_route(actor, &s0->pos_x, 0, 0);
        actor_turn_toward_xz(actor, actor->dest_x, actor->dest_z, 0x10);
        actor_apply_local_vel_xz(actor, 0);
        if ((actor_is_outside_yaw_cone(&actor->pos_x, &s0->pos_x, actor->cdir_y.s, 0x100) == 0 && actor->target_dist < 0x9C4U) || actor->em_flags_hi != 0xFF) {
            actor->state.parts.r2 = 2;
            actor->anim_state.word = 0xF00;
        }
        break;
    case CERB_CORPSE_WAIT:
        break;
    }
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
    cerberus_update_shadow(actor);
}

void cerberus_state_feast_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {
    if (actor->state.parts.r2 == 0) {
        cerberus_feast_eat((CerberusHowlActor *)actor, anim_chunk, anim_delta);
        return;
    }
    cerberus_rest_recover(actor, anim_chunk, anim_delta);
}

void cerberus_feast_eat(CerberusHowlActor *actor, s32 anim_chunk, s32 anim_delta) {

    CerberusPlayerState *pl = ((CerberusPlayerState *)g_player_actor);
    s32 flags;
    u32 dist;

    switch (actor->routine_2.b.b1) {
    case CERB_FEAST_INIT:
        actor->routine_2.b.b1 = 1;
        actor->air_flag = 0;
        actor->howl_flag = 0;
        actor->anim_state = ((actor_rand_u8() & 0x3F) << 16) + 0x0E001F00;
        actor_extract_anim_root_delta(actor, anim_chunk, anim_delta, 0);
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
        break;
    case CERB_FEAST_EAT:
        if (((CerberusHowlGameState *)g_game_state)->pl_hp >= 0) {
            dist = 0xDAC;
            if ((pl->routine_word & 0xFFFF0000) == 0x01020000) {
                dist = 0x1388;
            }
            if (actor->target_dist > dist) {
                if (((CerberusHowlGameState *)g_game_state)->hud_flg & 1) {
                    if (!(((CerberusHowlGameState *)g_game_state)->pl_status_flg & 0x80)) {
                        actor->routine_2.s = 0x100;
                        ((CerberusHowlGameState *)g_game_state)->pl_status_flg |= 0x80;
                    } else {
                        actor->routine_2.b.b1 = 2;
                        actor->ai_timer = k_cerberus_circle_delay_tbl[actor_rand_u8() & 7];
                    }
                }
            } else {
                actor->routine_2.s = 0x100;
            }
        }
        break;
    case CERB_FEAST_ALERT_DELAY:
        if (--actor->ai_timer == 0) {
            actor->routine_2.s = 0x100;
        }
        break;
    }
    flags = *actor->anim_snd_flags;
    if (flags & 0x30000) {
        actor->status_bits = 1;
        cerberus_spawn_fx(actor, 4, 0);
        if ((flags & 0x20000) && !(actor_rand_u8() & 3)) {
            actor->status_bits = 1;
            cerberus_spawn_fx(actor, 4, (actor_rand_u8() & 1) + 1);
        }
    }
    actor_trigger_anim_sfx(actor);
    actor_extract_anim_root_delta(actor, anim_chunk, anim_delta, 0);
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80);
    actor_apply_local_vel_xz(actor, 0);
}

void cerberus_state_taunt_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {
    if (actor->state.parts.r2 == 0) {
        cerberus_taunt_snarl(actor, anim_chunk, anim_delta);
    } else {
        cerberus_taunt_circle(actor, anim_chunk, anim_delta);
    }
    cerberus_update_shadow(actor);
}

void cerberus_taunt_snarl(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    u8 snarl_left;
    u8 step;

    step = actor->state.parts.r3;
    switch (step) {                              
    case CERB_SNARL_INIT:
        actor->state.parts.r3 = 1U;
        actor->ik_flg = (u8) (actor->ik_flg & 0xFD);
        actor->anim_state.word = (s32) ((k_cerberus_snarl_anim_tbl[actor_rand_u8() & 7] << 0x18) + 0xF00);
        actor_extract_anim_root_delta(actor, anim_chunk, anim_delta, 0);
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
        actor->se_flg = (u8) ((actor_rand_u8() & 3) + 1);
        
    case CERB_SNARL_PLAY:
        actor_extract_anim_root_delta(actor, anim_chunk, anim_delta, 0);
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100) != 0) {
            snarl_left = actor->se_flg - 1;
            actor->se_flg = snarl_left;
            if ((snarl_left << 0x18) == 0) {
                actor->state.halves.lo = 0x100;
            } else {
                actor->anim_state.word = (s32) ((k_cerberus_snarl_anim_tbl[actor_rand_u8() & 7] << 0x18) + 0xF00);
            }
        }
        if (actor->anim_state.bytes.anim_id == 0xB) {
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    }
    actor_trigger_anim_sfx(actor);
}

void cerberus_taunt_circle(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u16 next_yaw;
    u16 next_timer;
    u8 step;

    step = actor->state.parts.r3;
    switch (step) {
    case CERB_CIRCLE_INIT:
        actor->state.parts.r3 = 1U;
        actor->move_spd.s = 0xF0;
        actor->ai_timer.u = k_cerberus_rest_delay_tbl[actor_rand_u8() & 7];
        {
            s32 r = actor_rand_u8();
            s16 v = -0x7F;
            if (r & 1) {
                v = 0x7F;
            }
            actor->aux_counter.s = v;
        }
        if (actor_rand_u8() & 1) {
            actor->aux_counter.u = (u16) -(s32) actor->aux_counter.u;
        }
        actor->anim_state.word = 0x02000F00;

    case CERB_CIRCLE_RUN:
        actor->cdir_y.u += actor->aux_counter.u;
        next_timer = actor->ai_timer.u - 1;
        actor->ai_timer.u = next_timer;
        if ((next_timer << 0x10) == 0) {
            actor->state.parts.r3 = 2U;
        }
        break;
    case CERB_CIRCLE_ALIGN:
        next_yaw = (actor->cdir_y.u + actor->aux_counter.u) & 0xFFF;
        actor->cdir_y.u = next_yaw;
        if ((u32) (next_yaw - 0x780) < 0x101U) {
            if ((0x1B68 >> (actor_rand_u8() & 0xF)) & 1) {
                actor->state.sbytes.r1 = 0xF;
                actor->state.halves.lo = 1;
            } else {
                actor->state.parts.r3 = 3U;
                actor->aux_counter.u = 0U;
            }
        }
        break;
    case CERB_CIRCLE_WAIT_WALL:
        if (actor->col_flags & 1) {
            actor->state.halves.lo = 0;
        }
        break;
    }
    actor_apply_local_vel_xz(actor, 0);
    cerberus_set_run_lean_anim(actor, (s16) actor->aux_counter.u);
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
}

void cerberus_state_window_jump_dispatch(CerberusWork *actor) {
    k_cerberus_win_jump_tbl[actor->state.parts.r2]();
    cerberus_update_shadow(actor);
}

void cerberus_window_jump_launch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u16 next_timer;
    u8 step;

    step = actor->state.parts.r3;
    switch (step) {                              
    case CERB_WINJUMP_WAIT:
        actor->sub.air_flag = 0;
        actor->invuln_timer = (u8) (actor->invuln_timer | 0x80);
        actor->ik_flg = (u8) (actor->ik_flg | 2);
        return;
    case CERB_WINJUMP_INIT:
        actor->state.parts.r3 = 2U;
        cerberus_init_jump_arc(actor, 0x41, -0x140);
        actor->ik_flg = (u8) (actor->ik_flg & 0xFD);
        
    case CERB_WINJUMP_PREP:
        actor_apply_local_vel_xz(actor, 0);
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
        next_timer = actor->ai_timer.u - 1;
        actor->ai_timer.u = next_timer;
        if ((next_timer << 0x10) == 0) {
            actor->state.halves.lo = 0x100;
            actor->move_spd.s = 0x118;
            actor->sub.air_flag = 1;
            sndmgr_queue_actor_sfx(3, actor);
        }
        return;
    }
}

s32 cerberus_window_jump_air(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    s32 jump_status;

    actor->sub.jump_active_flag = 1;
    jump_status = cerberus_update_jump_physics(actor, anim_chunk, anim_delta);
    if (jump_status < 0) {
        actor->state.halves.lo = 0x200;
        actor->anim_state.word = 0x15000F00;
        jump_status = skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
    }
    return jump_status;
}

void cerberus_window_jump_land(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {
    if (cerberus_update_land_physics((CerberusJumpActor *)actor, anim_chunk, anim_delta) != 0) {
        actor->state.sbytes.r1 = 2;
        actor->state.halves.lo = 0;
        actor->sub.bypass_timer = 0;
        actor->sub.jump_active_flag = 0;
        actor->invuln_timer = (u8) (actor->invuln_timer & 0x7F);
    }
}

void cerberus_state_fence_jump_dispatch(CerberusWork *actor) {
    k_cerberus_fence_jump_tbl[actor->state.parts.r2]();
    cerberus_update_shadow(actor);
}

void cerberus_fence_jump_air(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    actor->sub.jump_active_flag = 1;
    if (cerberus_update_jump_physics(actor, anim_chunk, anim_delta) < 0) {
        actor->state.halves.lo = 0x200;
        actor->anim_state.word = 0x15000F00;
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
    }
    if (actor->col_flags & 1) {
        actor->state.halves.lo = 0x300;
        actor->anim_state.word = 0x16000F00;
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
        actor->ai_timer.s = 0;
        actor->fence_hit_flag = 1;
        actor->move_spd.u = (u16) -((s32) (actor->move_spd.u << 0x10) >> 0x11);
    }
}

void cerberus_fence_jump_land(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {
    if (cerberus_update_land_physics((CerberusJumpActor *)actor, anim_chunk, anim_delta) != 0) {
        actor->state.sbytes.r1 = 0xD;
        actor->state.halves.lo = 0x100;
        actor->invuln_timer = (u8) (actor->invuln_timer & 0x7F);
    }
}

void cerberus_fence_jump_recoil(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    if (actor->state.parts.r3 == 0) {
        actor_apply_local_vel_yz(actor, 0x800, 0);
        actor->vel_y.u = (u16) (actor->vel_y.u + 0x28);
        if (actor->pos_y >= actor->ground_y) {
            actor->state.parts.r3 = 1U;
            actor->sub.air_flag = 0;
            actor->pos_y = (s32) actor->ground_y;
            actor->be_flg = (s32) ((actor->be_flg & 0xEFFFFFFF) | 0x04000000);
            sndmgr_queue_actor_sfx(0xA, actor);
        }
        if ((u8) actor->anim_state.bytes.anim_frame < 0x11U) {
            skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100);
        } else {
            actor->move_spd.s = 0;
        }
    } else if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x100) != 0) {
        actor->state.sbytes.r1 = 0xD;
        actor->state.halves.lo = 0x100;
        actor->invuln_timer = (u8) (actor->invuln_timer & 0x7F);
    }
    if (actor->ai_timer.s < 0x400) {
        actor->cdir_y.u += 0x100;
        actor->ai_timer.s += 0x100;
    }
}

void cerberus_state_drop_in_dispatch(CerberusWork *actor) {
    k_cerberus_drop_in_tbl[actor->state.parts.r2]();
}

void cerberus_drop_in_launch(CerberusStaggerActor *actor, s32 anim_chunk, s32 anim_delta) {

    u16 next_timer;

    if (!(actor->routine_2.bytes.r3 & 0xF)) {
        actor->routine_2.bytes.r3 = 1U;
        cerberus_init_jump_arc((CerberusWork *)actor, 0x41, -0x140);
        actor->stagger_flag = 0;
        actor->invuln_timer |= 0x80;
        actor->ik_flg &= 0xFD;
        actor->be_flg |= 8;
    }
    actor_apply_local_vel_xz(actor, 0);
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
    next_timer = actor->ai_timer - 1;
    actor->ai_timer = next_timer;
    if ((next_timer << 0x10) == 0) {
        actor->routine_2.half = 0x100;
        actor->move_spd = 0x118;
        actor->air_flag = 1;
        sndmgr_queue_actor_sfx(3, actor);
    }
}

void cerberus_drop_in_land(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    if ((actor->pos_y + actor->col_y_min) <= actor->pos_y) {
        actor->be_flg &= ~8;
    }
    if (cerberus_update_land_physics((CerberusJumpActor *)actor, anim_chunk, anim_delta) != 0) {
        actor->state.sbytes.r1 = 2;
        actor->state.halves.lo = 0;
        actor->sub.bypass_timer = 0;
        actor->sub.jump_active_flag = 0;
        actor->invuln_timer &= 0x7F;
        actor->floor_no = ((CerberusFloorGameState *)g_game_state)->pl_floor_no;
    }
}

void cerberus_damage_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {
    if (!(actor->sub.status_bits & 0x80)) {
        k_cerberus_damage_weapon_tbl[actor->state.parts.r1 - 1](actor, anim_chunk, anim_delta);
        return;
    }
    cerberus_damage_combo_dispatch(actor, anim_chunk, anim_delta);
}

void cerberus_damage_std_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {
    k_cerberus_damage_std_tbl[actor->state.parts.r2](actor, anim_chunk, anim_delta);
}

void cerberus_damage_hit_init(CerberusAttackActor *actor, s32 anim_chunk, s32 anim_delta) {

    CerberusAttackSub *sub = &actor->sub;

    actor->ai_timer = (((CerberusCamGameState *)g_game_state)->pl_cdir_y & 0xFFF) - (actor->cdir_y & 0xFFF);
    actor->ai_timer += k_cerberus_damage_stun_tbl[actor_rand_u8() & 7];
    actor->ik_flg |= 2;
    actor->type_flags &= 0xDFFF;
    if (actor->routine_0 == 2) {
        sndmgr_queue_actor_sfx(1, actor);
    }
    if (sub->status_bits != 0 && sub->no_howl_flag == 0) {
        sub->status_bits |= 0x80;
        cerberus_damage_combo_init(actor, anim_chunk, anim_delta);
        return;
    }
    if (sub->air_flag != 0) {
        actor->routine_2 = 0x100;
        actor->move_spd >>= 1;
    } else {
        actor->routine_2 = 0x200;
        actor->move_spd = 0xF0;
        cerberus_set_hurtbox_size(actor, 0);
    }
    sub->ground_flag = 0;
    actor->anim_state = 0x11000700;
    actor->sub.status_bits = 1;
    actor->aux_counter = 0x200;
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
    sub->sub_flag_7 = 1;
    cerberus_spawn_fx((CerberusFxActor *)actor, 0, 0);
}

void cerberus_damage_air_fall(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 ground_y;
    s16 next_substate;
    CerberusChaseSub *sub;

    sub = &actor->sub;
    actor_apply_local_vel_yz(actor, actor->ai_timer.s, 0);
    actor->vel_y.u += 0x28;
    ground_y = actor->ground_y;
    if (actor->pos_y >= ground_y) {
        actor->aux_counter.s = 0x200;
        actor->pos_y = ground_y;
        sub->air_flag = 0;
        sub->ground_flag = 1;
        cerberus_set_hurtbox_size(actor, 0);
        if (((0x404 >> (actor_rand_u8() & 0xF)) & 1)
            && !(sub->status_bits & 0x80)
            && (actor->hp >= 0)
            && (sub->no_howl_flag == 0)) {
            sndmgr_queue_actor_sfx(0xA, actor);
            next_substate = 0x300;
        } else {
            sndmgr_queue_actor_sfx(0xB, actor);
            next_substate = 0x200;
        }
        actor->state.halves.lo = next_substate;
    }
    if (actor->anim_state.bytes.anim_frame != 3) {
        skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
    }
}

void cerberus_damage_ground_slide(CerberusKnockdownActor *actor, s32 anim_chunk, s32 anim_delta) {


    CerberusKnockdownActor *pl;

    if (actor->death_flag != 0) {
        pl = ((CerberusKnockdownGameState *)g_game_state)->partner_ptr;
    } else {
        pl = ((CerberusKnockdownActor *)g_player_actor);
    }
    if (actor->turn_rate == 0) {
        actor_apply_local_vel_xz(actor, actor->ai_timer);
        cerberus_decel_speed(actor, 10, 0);
    }
    if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, actor->aux_counter) != 0) {
        switch (actor->routine_word.b.b3) {
        case CERB_SLIDE_DOWN:
            actor->routine_word.b.b3 = 1;
            actor->knockdown_timer = (actor->knockdown_timer & 0xC0) | 2;
            actor->anim_state.w = (actor->anim_state.b.b2 << 8) + 0x12000000;
            break;
        case CERB_SLIDE_STANDUP:
            actor->routine_word.b.b3 = 2;
            actor->anim_state.w = 0x07000F00;
            actor->aux_counter = 0x100;
            break;
        case CERB_SLIDE_RECOVER:
            cerberus_set_hurtbox_size(actor, 1);
            actor->type_flags &= 0xDFFF;
            actor->knockdown_timer = 0;
            actor->invuln_timer &= 0x7F;
            if (actor->howl_flag != 0) {
                actor->routine_word.w = 0x010D0100;
            } else if (actor_calc_turn_step_xz(actor, pl->pos_x, pl->pos_z, 0x200) != 0) {
                actor->routine_word.w = 0x01060000;
            } else {
                actor->routine_word.w = 0x01050000;
            }
            break;
        }
    }
}

s32 cerberus_damage_flip_recover(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    s32 anim_done;

    if (actor->state.parts.r3 == 0) {
        actor->state.parts.r3 = 1U;
        actor->anim_state.word = 0x160F0300;
        actor->invuln_timer = (u8) (actor->invuln_timer & 0x7F);
    }
    anim_done = skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x400);
    if (anim_done != 0) {
        cerberus_set_hurtbox_size(actor, 1);
        anim_done = 0x01020000;
        actor->sub.status_bits = 0;
        actor->state.word = 0x01020000;
    }
    return anim_done;
}

void cerberus_damage_respawn_reset(CerberusDamageActor *actor) {

    s32 r;

    if (actor->routine_3 == 0) {
        actor->routine_3 = 1;
        r = actor_rand_u8() & 3;
        { s32 val;
        if (((CerberusDmgGameState *)g_game_state)->sys_flags & 0x20) val = k_cerberus_hp_easy_tbl[actor_rand_u8() & 0xF] + r;
        else val = k_cerberus_hp_normal_tbl[actor_rand_u8() & 0xF] + r;
        actor->hp = val; }
        actor->dmg_type = 0xD;
        actor->dmg_zone = 0xD;
        actor->dmg_dir = 0xD;
        actor->be_flg &= 0xE3FFFFFF;
        actor->invuln_timer |= 0x80;
    }
}

void cerberus_damage_combo_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    k_cerberus_damage_combo_tbl[actor->state.parts.r2](actor, anim_chunk, anim_delta);
    cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 0);
    cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 0);
    cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 5);
}

void cerberus_damage_combo_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 part_idx;
    u8 weapon_id;
    CerberusChaseSub *sub;

    weapon_id = actor->state.parts.r1;
    sub = &actor->sub;
    if ((weapon_id == 0xF) || (weapon_id == 0x12)) {
        sub->fx_burst_cnt = (u8) (sub->fx_burst_cnt + 3);
        if (!(actor_rand_u8() & 3)) {
            sub->fx_burst_cnt = (u8) (sub->fx_burst_cnt + 1);
            part_idx = actor_rand_u8() & 0xF;
            cerberus_spawn_fx((CerberusFxActor *)actor, part_idx, (actor_rand_u8() & 1) | 2);
        }
    } else {
        sub->fx_burst_cnt = 1U;
        cerberus_spawn_fx((CerberusFxActor *)actor, 0, 0);
        sndmgr_queue_actor_sfx(1, actor);
    }
    if ((sub->status_bits & 0x7F) == 1) {
        if (sub->air_flag != 0) {
            actor->state.halves.lo = 0x100;
        } else {
            actor->state.halves.lo = 0x200;
        }
    } else {
        actor->state.halves.lo = 0x301;
        if (!(sub->status_bits & 0x40)) {
            actor->anim_state.word = (s32) ((actor->anim_state.bytes.anim_flags << 8) + 0x12000000);
            sndmgr_queue_actor_sfx(1, actor);
            sub->status_bits = (u8) (sub->status_bits | 0x40);
        }
        actor->se_flg = 0;
        sub->ground_flag = 1;
    }
    actor->aux_counter.s = 0;
}

void cerberus_damage_combo_air(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    if (actor->state.parts.r3 == 0) {
        actor->state.parts.r3 = 1U;
        actor_apply_local_vel_xz(actor, (actor->ai_timer.s + ((actor_rand_u8() & 0xFF) * 2)) - 0x100);
        { s32 t = (actor_rand_u8() & 0xFF) + 0xFF80; actor->cdir_y.u += t; }
    }
    cerberus_damage_air_fall(actor, anim_chunk, anim_delta);
}

void cerberus_damage_combo_slide(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    CerberusChaseSub *p;

    p = &actor->sub;
    if (p->ground_flag == 0) {
        actor_apply_local_vel_xz(actor, actor->ai_timer.s);
        cerberus_decel_speed(actor, 0xA, 0);
        if (actor->state.parts.r3 == 0) {
            s32 r;
            actor->state.parts.r3 = 1U;
            r = (actor_rand_u8() & 0xFF) + 0xFF80;
            actor->cdir_y.s += r;
        }
    }
    if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, actor->aux_counter.s) != 0) {
        actor->state.halves.lo = 0x300;
        p->status_bits = (p->status_bits & 0xC0) | 2;
        actor->se_flg = 0;
        actor->anim_state.word = (actor->anim_state.bytes.anim_flags << 8) + 0x12000000;
    }
}

void cerberus_damage_combo_recover(CerberusFlinchActor *actor, s32 anim_chunk, s32 anim_delta) {


    if (actor->se_flg == 0) {
        actor->se_flg = 1;
        if (actor->routine_1 != 0xC) {
            actor->move_spd = 0x28;
            actor_apply_local_vel_xz(actor, actor->ai_timer);
            { u32 c = 0xFF80; actor->cdir_y += (actor_rand_u8() & 0xFF) + c; }
        }
    }
    cerberus_damage_ground_slide(actor, anim_chunk, anim_delta);
    if (actor->routine_3 >= 2) {
        actor->knockdown_timer &= 0xBF;
    }
}

void cerberus_damage_fire_light(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u32 fx_idx;
    u8 burst_cnt;

    burst_cnt = 2 - (actor->hit_part_idx / 3);
    actor->sub.fx_burst_cnt = burst_cnt;
    fx_idx = 0;
    if (burst_cnt) {
        do {
            fx_idx += 1;
            cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 8);
        } while (fx_idx < (u8) actor->sub.fx_burst_cnt);
    }
    actor->state.sbytes.r1 = 1;
    cerberus_damage_std_dispatch(actor, anim_chunk, anim_delta);
}

void cerberus_damage_fire_heavy(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u32 fx_idx;
    u8 burst_cnt;

    burst_cnt = 4 - (actor->hit_part_idx / 3);
    actor->sub.fx_burst_cnt = burst_cnt;
    fx_idx = 0;
    if (burst_cnt) {
        do {
            fx_idx += 1;
            cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 8);
        } while (fx_idx < (u8) actor->sub.fx_burst_cnt);
    }
    actor->state.sbytes.r1 = 1;
    actor->invuln_timer = (u8) (actor->invuln_timer | 0x80);
    cerberus_damage_std_dispatch(actor, anim_chunk, anim_delta);
}

void cerberus_damage_acid(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    s32 part_idx;

    part_idx = actor_rand_u8() & 0xF;
    actor->parts[part_idx].tint_color = 0x3F2F;
    actor->sub.fx_burst_cnt = 1;
    cerberus_spawn_fx((CerberusFxActor *)actor, part_idx, 9);
    actor->state.sbytes.r1 = 1;
    cerberus_damage_std_dispatch(actor, anim_chunk, anim_delta);
}

void cerberus_damage_spark(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    if (actor->state.parts.r2 == 0) {
        cerberus_damage_hit_init((CerberusAttackActor *)actor, anim_chunk, anim_delta);
        actor->sub.fx_burst_cnt = 8;
        cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 0xB);
        actor->spark_timer.u = 0U;
    }
    cerberus_damage_std_dispatch(actor, anim_chunk, anim_delta);
    actor->spark_timer.s += 1;
    if ((s8)(actor->spark_timer.s % 3) == 0) {
        cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 0xB);
        cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 0xB);
    }
}

void cerberus_damage_launch_dispatch(CerberusWork *actor) {
    k_cerberus_damage_launch_tbl[actor->state.parts.r2]();
}

void cerberus_damage_launch_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    if ((actor->be_flg & 0x18000000) && (actor->sub.air_flag == 0)) {
        actor->sub.air_flag = 1U;
        actor->vel_y.s = -0x8C;
        actor->move_spd.s = 0xF0;
    }
    cerberus_damage_hit_init((CerberusAttackActor *)actor, anim_chunk, anim_delta);
}

void cerberus_set_hurtbox_size(CerberusWork *actor, s32 stand_flag) {
    if (stand_flag == 0) {
        actor->col_y_min = -0x1F4;
        actor->col_y_max = 0x1F4;
        actor->be_flg = (actor->be_flg & 0xE7FFFFFF) | 0x04000000;
    } else {
        actor->col_y_min = -0x3E8;
        actor->col_y_max = 0x3E8;
        actor->be_flg |= 0x0C000000;
    }
}

void cerberus_die_dispatch(CerberusWork *actor) {
    k_cerberus_die_weapon_tbl[actor->state.parts.r1 - 1](actor);
}

void cerberus_die_std_dispatch(CerberusWork *actor) {
    if (actor->state.parts.r2 == 0) {
        k_cerberus_die_std_weapon_tbl[actor->state.parts.r1 - 1](actor);
    } else {
        k_cerberus_die_std_sub_tbl[actor->state.parts.r2](actor);
    }
}

void cerberus_die_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u8 prev_status;

    actor_set_defeated_flag();
    prev_status = actor->sub.status_bits & 0x3F;
    actor->sub.status_bits = 0U;
    cerberus_damage_hit_init((CerberusAttackActor *)actor, anim_chunk, anim_delta);
    if (actor->sub.mute_death_sfx == 0) {
        sndmgr_queue_actor_sfx(7, actor);
    }
    if (prev_status == 2) {
        actor->move_spd.s = 0;
    }
}

void cerberus_die_collapse(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    if (actor->sub.ground_flag == 0) {
        actor_apply_local_vel_xz(actor, actor->ai_timer.s);
        cerberus_decel_speed(actor, 0xA, 0);
    }
    if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, actor->aux_counter.s) != 0) {
        if (actor->state.parts.r3 == 0) {
            actor->state.parts.r3 = 1U;
            actor->anim_state.word = (s32) ((actor->anim_state.bytes.anim_flags << 8) + 0x12000000);
            return;
        }
        actor->state.word = 0x07000000;
    }
}

void cerberus_die_midair_dispatch(CerberusWork *actor) {

    k_cerberus_die_midair_tbl[actor->state.parts.r2]();
    cerberus_spawn_fx((CerberusFxActor *)actor, 3, 0);
    cerberus_spawn_fx((CerberusFxActor *)actor, 2, 0);
    cerberus_spawn_fx((CerberusFxActor *)actor, 2, (actor_rand_u8() & 1) + 1);
}

void cerberus_die_midair_init(CerberusDeathActor *actor, s32 anim_chunk, s32 anim_delta) {


    CerberusDeathSub *sub = &actor->sub;

    if (sub->air_flag == 0 || sub->sub_flag_a == 0 || !(actor_rand_u8() & 5) || actor->hit_part_idx >= 3) {
        actor->routine_1 = 1;
        cerberus_die_init((CerberusWork *)actor, anim_chunk, anim_delta);
        return;
    }
    actor_set_defeated_flag(actor);
    actor->routine_2 = 0x100;
    cerberus_spawn_body_gibs((CerberusWork *)actor);
    if (actor->death_flag == 0) {
        cerberus_set_target_damage_state(0, actor_same_facing_hemi(actor, (void *)g_player_actor) & 0xFF);
    }
    actor->sub.fx_burst_cnt = 0x12;
    actor->anim_state = 0x11000700;
    skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
}

void cerberus_spawn_body_gibs(CerberusWork *actor) {
    u32 i;
    CerberusBodyPart *p;
    s32 flags;
    u16 rot;

    actor->ik_flg |= 1;
    for (i = 0; i < 7U; i++) {
        p = &actor->parts[k_cerberus_gib_part_ids[i]];
        flags = p->flags;
        if (g_game_state_save_hi.save_hi_flag & 8) {
            flags |= 0x4A;
        }
        p->flags = flags;
        rot = actor->cdir_y.u;
        p->pitch_vel = 0;
        p->vel_z = 0x320;
        p->vel_y = -0x96;
        p->gravity = 0xA;
        p->bounce_vel = -0x64;
        p->tint_color = 0x101040;
        p->gib_rot = rot;
    }
}

void cerberus_die_midair_fall(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 ground_y;
    CerberusChaseSub *sub;

    sub = &actor->sub;
    actor_apply_local_vel_yz(actor, 0, 0);
    if (sub->air_flag != 0) {
        if ((actor->state.parts.r3 == 0) && (actor->target_dist < 0x578U)) {
            actor->move_spd.s = 0;
            actor->state.parts.r3 = 1;
        }
        actor->vel_y.u += 0x28;
        ground_y = actor->ground_y;
        if (actor->pos_y >= ground_y) {
            actor->pos_y = ground_y;
            actor->vel_y.u = 0;
            sub->air_flag = 0;
            actor->state.parts.r3 = 0;
        }
        if (actor->anim_state.bytes.anim_frame != 3) {
            skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200);
        }
    } else if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x200) != 0) {
        if (actor->state.parts.r3 == 0) {
            actor->state.parts.r3 = 1;
            actor->anim_state.word = (actor->anim_state.bytes.anim_flags << 8) + 0x12000000;
            return;
        }
        actor->state.word = 0x07000000;
    }
}

void cerberus_die_blast_dispatch(CerberusWork *actor) {

    k_cerberus_die_blast_tbl[actor->state.parts.r2]();
    cerberus_spawn_fx((CerberusFxActor *)actor, 3, 0);
    cerberus_spawn_fx((CerberusFxActor *)actor, 2, 0);
    cerberus_spawn_fx((CerberusFxActor *)actor, 2, (actor_rand_u8() & 1) + 1);
}

void cerberus_die_blast_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 idx;

    if (actor->state.parts.r1 == 9 && actor->hit_part_idx >= 3) {
        cerberus_die_init(actor, anim_chunk, anim_delta);
        return;
    }
    actor->sub.mute_death_sfx = 1;
    cerberus_die_init(actor, anim_chunk, anim_delta);
    cerberus_spawn_body_gibs(actor);
    if (actor->state.parts.r1 == 9) {
        CerberusBodyPart *p;
        actor->sub.fx_burst_cnt = 1;
        idx = actor_rand_u8() & 0xF;
        p = &actor->parts[idx];
        if (!(p->flags & 0x4A)) {
            cerberus_spawn_fx((CerberusFxActor *)actor, idx, 7);
        }
    }
    actor->sub.fx_burst_cnt = 0x12;
}

void cerberus_die_burn_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    u32 idx;
    s32 col;

    cerberus_die_init(actor, anim_chunk, anim_delta);
    if (((u8) actor->hit_part_idx < 3U) || (actor->state.parts.r1 == 0x10)) {
        actor->sub.fx_burst_cnt = 6;
        idx = 0;
        do {
            idx += 1;
            cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 7);
        } while (idx < 6U);
        for (idx = 0; idx < 0x11U; idx++) {
            CerberusBodyPart *p = &actor->parts[idx];
            p->tint_color = 0x202020;
        }
    }
}

void cerberus_die_acid_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    u32 i;

    cerberus_die_init(actor, anim_chunk, anim_delta);
    if ((u8) actor->hit_part_idx < 3U) {
        for (i = 0; i < 0x11U; i++) {
            CerberusBodyPart *p = &actor->parts[i];
            p->tint_color = 0x3F2F;
        }
        actor->sub.fx_burst_cnt = 2;
        cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 7, 9);
        cerberus_spawn_fx((CerberusFxActor *)actor, (actor_rand_u8() & 7) | 8, 0xA);
    }
}

void cerberus_die_spark_dispatch(CerberusWork *actor) {


    u8 next_timer;

    k_cerberus_die_spark_tbl[actor->state.parts.r2]();
    next_timer = actor->spark_timer.u + 1;
    actor->spark_timer.u = next_timer;
    if (next_timer & 1) {
        cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 0xB);
        cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 0xB);
    }
}

void cerberus_die_spark_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    u32 i;
    s32 val;

    cerberus_die_init(actor, anim_chunk, anim_delta);
    for (i = 0; i < 0x11U; i++) {
        CerberusBodyPart *p = &actor->parts[i];
        p->tint_color = 0x3F203F;
    }
    actor->sub.fx_burst_cnt = 0x14;
    actor->spark_timer.s = 0;
    cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 0xB);
    cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 0xF, 0xC);
    cerberus_spawn_fx((CerberusFxActor *)actor, 1, 0xC);
}

void cerberus_state_unused_noop(void) {

}

void cerberus_dead_corpse(CerberusWork *actor) {
    if (actor->state.parts.r1 == 0) {
        actor->state.parts.r1 = 1U;
        actor->be_flg = (s32) (actor->be_flg | 2);
    }
    cerberus_expand_blood_pool((CerberusShadowActor *)actor);
}

void cerberus_expand_blood_pool(CerberusShadowActor *actor) {

    CerberusShadowSub *sub = &actor->sub;
    CerberusShadowSlot *s0 = actor->shadow_slot;

    switch (sub->sub_flag_9) {
    case CERB_BLOOD_INIT:
        sub->sub_flag_9 = 1;
        shadow_set_slot_color(s0, *(s32 *)g_game_state);
        actor->shadow_state = 0x5A;
    case CERB_BLOOD_EXPAND:
        s0->radius_x += 8;
        s0->radius_z += 8;
        if (--actor->shadow_state == 0) {
            sub->sub_flag_9 = 2;
        }
        break;
    case CERB_BLOOD_DONE:
        break;
    }
}

void cerberus_pl_death_mauled(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u8 death_step;

    death_step = actor->state.parts.r1;
    switch (death_step) {                              
    case CERB_PLDEATH_INIT:
        actor->state.parts.r1 = 1U;
        actor->anim_state.word = 0x1F00;
        actor->ik_flg = (u8) (actor->ik_flg | 1);
        return;
    case CERB_PLDEATH_PLAY:
        actor->cdir_y.u = (u16) (actor->cdir_y.u + 0x800);
        actor_apply_grapple_offset(actor, anim_chunk, anim_delta, 0);
        actor->cdir_y.u = (u16) (actor->cdir_y.u - 0x800);
        actor->pos_y = (s32) actor->ground_y;
        if (skelanim_step_euler_keyframe(actor, anim_chunk, anim_delta, 0x80) != 0) {
            actor->state.parts.r1 = 2U;
        }
        return;
    }
}

s32 cerberus_update_shadow(CerberusWork *actor) {
    s32 ik_res;

    actor->head_part_idx = 2;
    ik_update_head_yaw_only(actor, (s32) actor->cdir_y.s);
    actor->head_part_idx = 3;
    ik_res = ik_update_head_yaw_only(actor, (s32) actor->cdir_y.s);
    actor->head_part_idx = 2;
    return ik_res;
}

void cerberus_accel_speed(CerberusWork *actor, s32 accel, s32 max_speed) {
    if (actor->move_spd.s < max_speed) {
        actor->move_spd.s += accel;
        if (actor->move_spd.s > max_speed) {
            actor->move_spd.s = max_speed;
        }
    }
}

void cerberus_decel_speed(CerberusWork *actor, s32 decel, s32 min_speed) {
    if (actor->move_spd.s > min_speed) {
        actor->move_spd.s -= decel;
        if (actor->move_spd.s < min_speed) {
            actor->move_spd.s = min_speed;
        }
    }
}

void cerberus_set_run_lean_anim(CerberusWork *actor, s16 turn_step) {
    u8 lean_anim_id;

    lean_anim_id = k_cerberus_run_lean_anim_tbl[turn_step != 0 ? (turn_step > 0) * 2 : 1];
    if (actor->anim_state.bytes.anim_id != lean_anim_id) {
        actor->anim_state.bytes.anim_id = lean_anim_id;
        if ((u8)actor->anim_state.bytes.anim_flags < 7U) {
            actor->anim_state.bytes.anim_flags = 0xFU;
        }
    }
}

s32 cerberus_check_lunge_range(CerberusWork *actor) {


    CerberusChaseSub *s2;
    CerberusWork *s0;
    s32 dist;

    s2 = &actor->sub;
    if (s2->target_partner_flag != 0) {
        s0 = (CerberusWork *)((CerberusDeadGameState *)g_game_state)->partner_ptr;
    } else {
        s0 = (CerberusWork *)g_player_actor;
    }
    if (s0->hp < 0) {
        return -2;
    }
    if (s2->target_partner_flag != 0) {
        dist = actor->partner_dist & 0x3FFFFFFF;
    } else {
        dist = actor->target_dist;
    }
    if (dist >= 0xFA0) {
        return 0;
    }
    if (s0->floor_no != actor->floor_no) {
        return 0;
    }
    if (actor_is_outside_yaw_cone(&actor->pos_x, &s0->pos_x, actor->cdir_y.s, 0x100) != 0) {
        return -1;
    }
    if (s0->invuln_timer & 0x80) {
        return -4;
    }
    if (s0->hp < 0x15) {
        if ((actor_same_facing_hemi(actor, s0) & 0xFF) == 0) {
            return 1;
        }
        if (s2->stuck_timer.s < 0x258) {
            return -2;
        }
    }
    return 1;
}

s32 cerberus_apply_bite_hit(CerberusIdleActor *actor, s32 is_partner) {

    CerberusIdlePart *part;
    CerberusIdleSub *sub = &actor->sub;
    CerberusIdleActor *target;
    s32 dist;
    s32 res;

    part = actor->parts;
    part += 4;

    if (is_partner != 0) {
        target = ((CerberusIdleGameState *)g_game_state)->partner_ptr;
    } else {
        target = ((CerberusIdleActor *)g_player_actor);
    }
    dist = 0x2BC;
    if (target->hp >= 0x15) {
        dist = 0x3E8;
    }
    if (sub->sub_flag_6 == 0) {
        if (!(target->invuln_timer & 0x80) &&
            actor_within_xz_dist(&target->pos_x, &part->world_x, dist) != 0 &&
            (actor->ground_y - 0x708) < actor->pos_y &&
            target->floor_no == actor->floor_no) {
            sub->stuck_timer = 0;
            if (is_partner == 0) {
                res = pl_apply_damage(0x14, 0);
            } else {
                res = partner_ai_apply_damage(actor, 0x14, 0);
            }
            if (res == 2 && !actor_same_facing_hemi(actor, target) && sub->sub_flag_f == 0 && target->actor_id != 0xF) {
                sub->sub_flag_6 = res;
                actor->move_spd = 0;
                target->invuln_timer = 0xFF;
                target->be_flg |= 0xA;
                target->cdir_y = actor->cdir_y + 0x800;
                ((CerberusIdleGameState *)g_game_state)->sys_flags &= ~0x04000000;
                actor->invuln_timer |= 0x80;
            } else {
                actor->routine_2 = 0x300;
                sub->sub_flag_6 = 1;
                if (target->hp >= 0) {
                    cerberus_set_target_damage_state(is_partner, actor_same_facing_hemi(actor, target));
                } else {
                    cerberus_set_target_death_state(is_partner);
                    actor->be_flg |= 2;
                }
            }
        }
    }
    return sub->sub_flag_6;
}

s32 cerberus_check_bite_targets(CerberusAuxActor *actor) {

    if (actor->fx_state != 0) {
        return 0;
    }
    do {
        if (cerberus_apply_bite_hit(actor, 0) != 0) {
            return actor->aux_flag_a;
        }
        if ((((CerberusAuxGameState *)g_game_state)->status_flg & 0x10000000) && cerberus_apply_bite_hit(actor, 1) != 0) {
            return actor->aux_flag_a;
        }
    } while (0);
    return 0;
}

void cerberus_spawn_fx(CerberusFxActor *actor, u8 part_idx, u8 fx_idx) {


    CerberusVec3s vec;
    CerberusFxSub *sub = &actor->sub;
    CerberusFxDesc *ent;
    CerberusFxActor *p;
    CerberusFxPart *part;
    s32 ang;
    u8 r;
    u8 flags;
    u32 type;

    if (sub->sub_flag_7 != 0) {
        ent = &k_cerberus_fx_desc_tbl[fx_idx];
        if (fx_idx == 4) {
            p = ((CerberusFxActor *)g_player_actor);
        } else {
            p = actor;
        }
        r = actor_rand_u8();
        part = (CerberusFxPart *)p->parts;
        part += (part_idx & 0x7F);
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

void cerberus_set_target_damage_state(s32 is_partner, s32 hit_hemi) {

    CerberusWork *p;

    if (is_partner != 0) {
        p = ((CerberusFxGameState *)g_game_state)->partner_ptr;
    } else {
        p = (CerberusWork *)g_player_actor;
    }
    p->state.parts.r0 = 2;
    p->state.parts.r1 = hit_hemi + 2;
    p->state.parts.r2 = 0;
    p->state.parts.r3 = 0;
    p->invuln_timer |= 0x80;
}

void cerberus_set_target_death_state(s32 is_partner) {

    CerberusWork *target;

    if (is_partner != 0) {
        target = ((CerberusTargetPtrGameState *)g_game_state)->partner_ptr;
    } else {
        target = (CerberusWork *)g_player_actor;
    }
    target->state.sbytes.r0 = 3;
    target->state.sbytes.r1 = 0;
    target->state.sbytes.r2 = 0;
    target->state.sbytes.r3 = 0;
}

void cerberus_check_zone_change(CerberusWork *actor) {

    if (((CerberusFloorStatusGameState *)g_game_state)->pl_floor_no != actor->floor_no) {
        actor->state.sbytes.r1 = 9;
        actor->state.halves.lo = 0;
        ((CerberusFloorStatusGameState *)g_game_state)->pl_status_flg &= 0xFFDF;
    }
}

void cerberus_check_corpse_alert(CerberusWork *actor) {

    if (((CerberusStatusGameState *)g_game_state)->pl_status_flg & 0x40) {
        actor->state.sbytes.r1 = 0xB;
        actor->state.halves.lo = 0;
    }
}

CerberusWork *cerberus_select_target(CerberusWork *actor) {

    CerberusWork *target;
    s32 partner_dist;

    target = (CerberusWork *)g_player_actor;
    actor->sub.target_partner_flag = 0;
    if (((CerberusEndGameState *)g_game_state)->status_flg & 0x10000000) {
        if ((actor->partner_dist & 0xC0000000) == 0x40000000) {
            target = ((CerberusEndGameState *)g_game_state)->partner_ptr;
            actor->sub.target_partner_flag = 1;
        }
        partner_dist = actor->partner_dist;
        if (((partner_dist & 0xC0000000) == (s32)0x80000000)
            && ((u32)(partner_dist & 0x3FFFFFFF) < actor->target_dist)
            && (((CerberusEndGameState *)g_game_state)->partner_ptr->hp >= 0x15)) {
            target = ((CerberusEndGameState *)g_game_state)->partner_ptr;
            actor->sub.target_partner_flag = 1;
        }
    }
    return target;
}
