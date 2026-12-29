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
void cerberus_init_jump_arc(CerberusWork *arg0, s16 arg1, s16 arg2);
s32 cerberus_update_jump_physics(CerberusWork *arg0, s32 arg1, s32 arg2);
s32 cerberus_update_land_physics(CerberusJumpActor *arg0, s32 arg1, s32 arg2);
void cerberus_maul_bite(CerberusBiteActor *arg0, s32 arg1, s32 arg2);
s32 cerberus_maul_finish(CerberusWork *arg0, s32 arg1, s32 arg2);
void cerberus_feast_eat(CerberusHowlActor *arg0, s32 arg1, s32 arg2);
void cerberus_taunt_snarl(CerberusWork *arg0, s32 arg1, s32 arg2);
void cerberus_taunt_circle(CerberusWork *arg0, s32 arg1, s32 arg2);
void cerberus_damage_combo_dispatch(CerberusWork *arg0, s32 arg1, s32 arg2);
void cerberus_damage_combo_init(CerberusWork *arg0, s32 arg1, s32 arg2);
void cerberus_set_hurtbox_size(CerberusWork *arg0, s32 arg1);
void cerberus_spawn_body_gibs(CerberusWork *arg0);
void cerberus_expand_blood_pool(CerberusShadowActor *arg0);
void cerberus_pl_death_mauled(CerberusWork *arg0, s32 arg1, s32 arg2);
s32 cerberus_update_shadow(CerberusWork *arg0);
void cerberus_accel_speed(CerberusWork *arg0, s32 arg1, s32 arg2);
void cerberus_decel_speed(CerberusWork *arg0, s32 arg1, s32 arg2);
void cerberus_set_run_lean_anim(CerberusWork *arg0, s16 arg1);
s32 cerberus_check_lunge_range(CerberusWork *arg0);
s32 cerberus_check_bite_targets(CerberusAuxActor *arg0);
void cerberus_spawn_fx(CerberusFxActor *arg0, u8 arg1, u8 arg2);
void cerberus_set_target_damage_state(s32 arg0, s32 arg1);
void cerberus_set_target_death_state(s32 arg0);
void cerberus_check_zone_change(CerberusWork *arg0);
void cerberus_check_corpse_alert(CerberusWork *arg0);
CerberusWork *cerberus_select_target(CerberusWork *arg0);

void cerberus_update(CerberusMainActor *arg0) {

    if (((CerberusMainGameState *)g_game_state)->event_flg & 0x20000000) {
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


    CerberusChaseSub *s2 = &arg0->sub_data.fields;
    u32 i;
    u32 r;

    arg0->st.w = 0x01000000;
    arg0->neck_rot_z = 0;
    arg0->neck_rot_y = 0;
    arg0->neck_rot_x = 0;
    for (i = 0; i < 12; i++) {
        arg0->sub_data.words[i] = 0;
    }

    r = actor_rand_u8() & 3;
    arg0->hp = ((((CerberusInitGameState *)g_game_state)->sys_flags & 0x20) ? k_cerberus_hp_easy_tbl[actor_rand_u8() & 0xF] : k_cerberus_hp_normal_tbl[actor_rand_u8() & 0xF]) + r;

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
    arg0->target_actor = (void *)g_player_actor;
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
        s2->no_howl_flag = 1;
        arg0->st.b.routine_3 = 1;
    case CERB_SPAWN_REST:
        arg0->anim_state = 0xF00;
        s2->no_howl_flag = 1;
        arg0->be_flg |= 0x08000000;
        break;
    case CERB_SPAWN_PATROL:
        arg0->anim_state = ((actor_rand_u8() & 0x3F) << 16) + 0x01000F00;
        s2->patrol_flag = 1;
        arg0->be_flg |= 0x0C000000;
        break;
    default:
        arg0->be_flg |= 0x0C000000;
        break;
    }

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    ((CerberusInitGameState *)g_game_state)->rdt_em_ptr = (void *)cerberus_pl_death_mauled;
}

void cerberus_ai_dispatch(CerberusWork *arg0) {

    k_cerberus_ai_state_tbl[arg0->state.parts.r1]();
    if (*arg0->anim_snd_flags & 0x40000) {
        sndmgr_queue_actor_sfx(8, arg0);
    }
}

s32 cerberus_wander_step(CerberusWork *arg0, s32 arg1, s32 arg2) {


    s32 var_s3;
    u16 temp_v0;
    u8 temp_v1;
    CerberusChaseSub *temp_s2;

    var_s3 = 0;
    temp_v1 = arg0->state.parts.r2;
    temp_s2 = &arg0->sub;
    switch (temp_v1) {
    case CERB_WANDER_INIT:
        arg0->move_spd.s = 0x1E;
        arg0->state.parts.r2 = 1U;
        arg0->vel_z = 0;
        arg0->ik_flg = (u8) (arg0->ik_flg | 2);
        arg0->be_flg = (s32) ((arg0->be_flg & 0xEFFFFFFF) | 0x04000000);
        temp_s2->air_flag = 0;
        temp_s2->no_howl_flag = 0;
        arg0->invuln_timer = (u8) (arg0->invuln_timer & 0x7F);
        break;
    case CERB_WANDER_WALK:
        actor_apply_local_vel_xz(arg0, 0);
        if (arg0->col_flags & 1) {
            { s32 r = actor_rand_u8(); u8 v = 3; if (!(r & 0x1F)) v = 2; arg0->state.parts.r2 = v; }
            arg0->sub.zone = blk_path_pick_random_zone();
            if (arg0->state.parts.r2 == 2) {
                arg0->aux_counter.u = 0x5AU;
                arg0->anim_state.word = 0xF00;
            }
        }
        break;
    case CERB_WANDER_PAUSE:
        temp_v0 = arg0->aux_counter.u - 1;
        arg0->aux_counter.u = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            arg0->state.parts.r2 = 3U;
            arg0->anim_state.word = 0x01000F00;
        }
        break;
    case CERB_WANDER_TURN_ZONE:
        var_s3 = blk_path_update_enemy_route(arg0, 0, arg0->sub.zone, 1) & 0xFF;
        actor_turn_toward_xz(arg0, arg0->dest_x, arg0->dest_z, 0x10);
        actor_apply_local_vel_xz(arg0, 0);
        if (!(arg0->col_flags & 1)) {
            arg0->state.parts.r2 = 1U;
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    cerberus_update_shadow(arg0);
    if ((temp_s2->fx_burst_cnt == 0) && !(actor_rand_u8() & 0x3F)) {
        temp_s2->fx_burst_cnt = k_cerberus_wander_delay_tbl[actor_rand_u8() & 7];
    }
    cerberus_spawn_fx((CerberusFxActor *)arg0, 4, 6);
    return var_s3;
}

void cerberus_state_idle(CerberusWork *arg0, s32 arg1, s32 arg2) {

    s32 temp_a1;

    temp_a1 = cerberus_wander_step(arg0, arg1, arg2);
    if (((CerberusThinkGameState *)g_game_state)->pl_floor_no == arg0->floor_no) {
        if ((arg0->target_dist < 0xFA0U) || (temp_a1 == 1) || (((CerberusThinkGameState *)g_game_state)->pl_status_flg & 0x20)) {
            arg0->state.sbytes.r1 = 1;
            arg0->state.halves.lo = 0;
        } else if (((CerberusThinkGameState *)g_game_state)->hud_flg & 1) {
            arg0->state.sbytes.r1 = 2;
            arg0->state.halves.lo = 0;
        }
    }
    cerberus_check_corpse_alert(arg0);
}

void cerberus_state_walk(CerberusWalkActor *arg0, s32 arg1, s32 arg2) {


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
        if (((CerberusWalkGameState *)g_game_state)->hud_flg & 4) {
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
        if (actor_is_outside_yaw_cone(&arg0->pos_x, &tgt->pos_x, arg0->cdir_y, 0x80) == 0 && (((CerberusWalkGameState *)g_game_state)->hud_flg & 4)) {
            arg0->se_flg += 0x14;
        }
    }
    if (arg0->se_flg >= 0x41 || (((CerberusWalkGameState *)g_game_state)->hud_flg & 1) || (((CerberusWalkGameState *)g_game_state)->pl_status_flg & 0x20)) {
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

void cerberus_state_run_dispatch(CerberusWork *arg0, s32 arg1, s32 arg2) {

    k_cerberus_run_substate_tbl[arg0->state.parts.r2](arg0, arg1, arg2);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    cerberus_update_shadow(arg0);
    cerberus_check_zone_change(arg0);
    cerberus_check_corpse_alert(arg0);
}

void cerberus_run_init(CerberusWork *arg0) {

    CerberusChaseSub *temp_s0;

    temp_s0 = &arg0->sub;
    arg0->state.sbytes.r2 = 1;
    arg0->anim_state.word = 0x02000F00;
    temp_s0->jump_active_flag = 0;
    temp_s0->air_flag = 0;
    temp_s0->no_howl_flag = 0;
    arg0->invuln_timer = (u8) (arg0->invuln_timer & 0x7F);
    arg0->ik_flg = (u8) (arg0->ik_flg & 0xFD);
    arg0->be_flg = (s32) ((arg0->be_flg & 0xEFFFFFFF) | 0x0C000000);
    temp_s0->turn_rate.u = 0x60U;
    if (em_util_find_active_by_type(arg0, 0, 0x20, 0) != 0) {
        temp_s0->turn_rate.u = k_cerberus_run_dist_tbl[actor_rand_u8() & 7];
    }
    if (temp_s0->patrol_flag != 0) {
        arg0->state.halves.lo = 0x300;
        arg0->sub.zone = blk_path_pick_random_zone();
        temp_s0->jump_active_flag = 1;
        temp_s0->stall_count = 0;
        arg0->aux_counter.s = 0;
    }
}

void cerberus_run_chase(CerberusWork *arg0) {

    s32 res;
    s32 var_s1;
    CerberusTargetActor *var_s3;
    CerberusChaseSub *p = &arg0->sub;

    cerberus_accel_speed(arg0, 0x28, 0xF0);
    var_s1 = 0;
    if (p->bypass_timer == 0) {
        var_s3 = (CerberusTargetActor *)cerberus_select_target(arg0);
        blk_path_update_enemy_route(arg0, var_s3->pos_block, 0, 0);
        var_s1 = actor_calc_turn_step_xz(arg0, arg0->dest_x, arg0->dest_z, p->turn_rate.s);
        if (p->stall_count >= 0x10 && var_s1 == 0) {
            var_s1 = p->turn_rate.s;
        }
        arg0->cdir_y.u += var_s1;
    } else {
        if (--p->bypass_timer == 0 || (arg0->col_flags & 1)) {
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
                arg0->state.sbytes.r1 = 8;
                arg0->state.halves.lo = 0;
                return;
            }
            if (res == -4) {
                p->turn_flag = 1;
            }
        } else {
            arg0->state.sbytes.r1 = 3;
            arg0->state.halves.lo = 0;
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
        arg0->state.halves.lo = 0x200;
    }
}

void cerberus_run_turn(CerberusWork *arg0) {

    s16 temp_s0;
    s16 temp_v0;
    s32 var_a0;

    if (arg0->state.parts.r3 == 0) {
        arg0->state.parts.r3 = 1U;
        arg0->ai_timer.s = 0;
    }
    blk_path_update_enemy_route(arg0, &cerberus_select_target(arg0)->pos_x, 0, 0);
    temp_s0 = actor_calc_turn_step_xz(arg0, arg0->dest_x, arg0->dest_z, 0x60);
    actor_apply_local_vel_xz(arg0, -arg0->ai_timer.s);
    cerberus_set_run_lean_anim(arg0, temp_s0);
    if (arg0->state.parts.r3 == 1) {
        cerberus_decel_speed(arg0, 6, 0xA);
        if (arg0->move_spd.s < 0xB) {
            arg0->state.parts.r3 = (u8) (arg0->state.parts.r3 + 1);
        }
    } else {
        cerberus_accel_speed(arg0, 6, 0xF0);
    }
    temp_v0 = (u16) arg0->ai_timer.s + temp_s0;
    var_a0 = temp_v0;
    arg0->cdir_y.u = (u16) (arg0->cdir_y.u + temp_s0);
    arg0->ai_timer.s = temp_v0;
    if (var_a0 < 0) {
        var_a0 = -var_a0;
    }
    if ((var_a0 >= 0x800) || !(temp_s0 & 0xFFFF)) {
        arg0->state.sbytes.r2 = 1;
    }
}

void cerberus_run_circle(CerberusRunActor *arg0) {


    CerberusRunSub *sub;
    CerberusRunTarget *tgt;
    s32 res;
    s32 turn;
    s32 turn2;
    s32 dx;
    s32 dz;

    sub = &arg0->sub;
    if (arg0->sub.target_partner_flag != 0) {
        tgt = ((CerberusRunGameState *)g_game_state)->partner_ptr;
    } else {
        tgt = ((CerberusRunTarget *)g_player_actor);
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
        sub->zone = (s32)sub->zone % *((CerberusRunGameState *)g_game_state)->rdt_hdr->floor_data;
    }
    if (sub->stall_count == 0 && (cerberus_check_lunge_range(arg0) != 0 || turn2 == 0)) {
        arg0->routine_1 = 3;
        arg0->state.half = 0;
        sub->stall_count = k_cerberus_circle_delay_tbl[actor_rand_u8() & 7] + 0x1E;
    }
}

void cerberus_state_lunge_dispatch(CerberusWork *arg0) {

    k_cerberus_lunge_substate_tbl[arg0->state.parts.r2]();
    cerberus_update_shadow(arg0);
    cerberus_spawn_fx((CerberusFxActor *)arg0, 4, 0);
}

void cerberus_lunge_prep(CerberusWork *arg0, s32 arg1, s32 arg2) {


    if (arg0->state.parts.r3 == 0) {
        arg0->state.parts.r3 = 1;
        cerberus_init_jump_arc(arg0, 0x41, -0x118);
        arg0->ik_flg |= 2;
        if (arg0->anim_state.bytes.anim_id == 12) {
            arg0->cdir_y.u -= 0x20;
        } else if (arg0->anim_state.bytes.anim_id == 13) {
            arg0->cdir_y.u += 0x20;
        }
    }
    actor_apply_local_vel_xz(arg0, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    if (--arg0->ai_timer.s == 0) {
        arg0->state.halves.lo = 0x100;
        arg0->move_spd.s = 0x118;
        arg0->sub.air_flag = 1;
        arg0->sub.lunge_air_flag = 1;
        arg0->be_flg = (arg0->be_flg | 0x10000000) & 0xFBFFFFFF;
        sndmgr_queue_actor_sfx(3, arg0);
        ((CerberusJumpGameState *)g_game_state)->pl_status_flg |= 0x20;
    }
}

void cerberus_init_jump_arc(CerberusWork *arg0, s16 arg1, s16 arg2) {
    arg0->ai_timer.s = 8;
    arg0->move_spd.s = arg1;
    arg0->vel_y.s = arg2;
    arg0->anim_state.word = 0x14000700;
    arg0->sub.bite_hit_state = 0;
    arg0->sub.fx_burst_cnt = 0;
    arg0->be_flg = (s32) ((arg0->be_flg & 0xEFFFFFFF) | 0x04000000);
}

void cerberus_lunge_air(CerberusWork *arg0, s32 arg1, s32 arg2) {


    s32 temp_v0;
    CerberusChaseSub *temp_s0;

    temp_s0 = &arg0->sub;
    temp_v0 = cerberus_update_jump_physics(arg0, arg1, arg2);
    if (temp_v0 > 0) {
        pad_rumble_add_small(5, 0);
        pad_rumble_add_large(5, 0xC8, 0);
        return;
    }
    if (temp_v0 < 0) {
        if (temp_s0->bite_hit_state == 2) {
            arg0->state.sbytes.r1 = 7;
            arg0->state.halves.lo = 0;
            return;
        }
        arg0->state.halves.lo = 0x200;
        arg0->anim_state.word = 0x15000F00;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        temp_s0->lunge_air_flag = 0;
        temp_s0->stuck_timer.u = (u16) (temp_s0->stuck_timer.u + 0x14);
    }
}

s32 cerberus_update_jump_physics(CerberusWork *arg0, s32 arg1, s32 arg2) {

    s32 var_s1;

    actor_apply_local_vel_yz(arg0, 0, 0);
    arg0->vel_y.u = (u16) (arg0->vel_y.u + 0x28);
    var_s1 = cerberus_check_bite_targets((CerberusAuxActor *)arg0) == 1;
    if (((s16) arg0->vel_y.u >= 0) && (var_s1 == 0)) {
        var_s1 = -1;
    } else if (arg0->anim_state.bytes.anim_frame != 0) {
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    }
    return var_s1;
}

void cerberus_lunge_land(CerberusWork *arg0, s32 arg1, s32 arg2) {
    if (cerberus_update_land_physics((CerberusJumpActor *)arg0, arg1, arg2) != 0) {
        arg0->state.sbytes.r1 = 2;
        arg0->state.halves.lo = 0;
        arg0->sub.bypass_timer = 0;
        arg0->sub.bite_hit_state = 0;
    }
}

s32 cerberus_update_land_physics(CerberusJumpActor *arg0, s32 arg1, s32 arg2) {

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

void cerberus_state_rest_dispatch(CerberusWork *arg0) {
    k_cerberus_rest_substate_tbl[arg0->state.parts.r2]();
}

void cerberus_rest_wait(CerberusLungeTarget *arg0, s32 arg1, s32 arg2) {

    CerberusLungeTarget *p;
    u32 dist;

    if (arg0->death_flag != 0) {
        p = ((CerberusLungeGameState *)g_game_state)->partner_ptr;
    } else {
        p = ((CerberusLungeTarget *)g_player_actor);
    }
    dist = 3500;
    if ((p->routine.word & 0xFFFF0000) == 0x01020000) {
        dist = 5000;
    }
    if (arg0->target_dist <= dist) {
        arg0->routine.bytes.r2 = 2;
        arg0->anim_state = 0x08000F00;
    } else if ((((CerberusLungeGameState *)g_game_state)->hud_flg & 1) || (((CerberusLungeGameState *)g_game_state)->pl_status_flg & 0x20)) {
        if (!(((CerberusLungeGameState *)g_game_state)->pl_status_flg & 0x80)) {
            arg0->routine.bytes.r2 = 2;
            arg0->anim_state = 0x08000F00;
            ((CerberusLungeGameState *)g_game_state)->pl_status_flg |= 0x80;
        } else {
            arg0->ai_timer = k_cerberus_circle_delay_tbl[actor_rand_u8() & 7];
            arg0->routine.bytes.r2 = 1;
        }
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

s32 cerberus_rest_alert(CerberusWork *arg0, s32 arg1, s32 arg2) {

    u16 temp_v0;

    temp_v0 = arg0->ai_timer.u - 1;
    arg0->ai_timer.u = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        arg0->state.sbytes.r2 = 2;
        arg0->anim_state.word = 0x08000F00;
    }
    return skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void cerberus_rest_standup(CerberusWork *arg0, s32 arg1, s32 arg2) {

    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        arg0->state.halves.lo = 0x300;
        arg0->be_flg = (s32) (arg0->be_flg | 0x08000000);
        arg0->type_flags = (u16) (arg0->type_flags & 0xDFFF);
    }
}

void cerberus_rest_recover(CerberusWork *arg0, s32 arg1, s32 arg2) {

    u16 temp_v0;

    if (arg0->state.parts.r3 == 0) {
        s32 idx;
        s32 r;
        arg0->state.parts.r3 = 1U;
        idx = actor_rand_u8();
        r = k_cerberus_rest_delay_tbl[idx & 7];
        arg0->anim_state.word = 0x1F00;
        arg0->ai_timer.u = r;
    }
    temp_v0 = arg0->ai_timer.u - 1;
    arg0->ai_timer.u = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        arg0->anim_state.word = 0x01000F00;
        arg0->state.sbytes.r1 = 1;
        arg0->state.halves.lo = 0;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
    cerberus_update_shadow(arg0);
}

void cerberus_state_bark(CerberusWork *arg0, s32 arg1, s32 arg2) {

    u8 temp_v0;

    if (arg0->state.parts.r2 == 0) {
        arg0->state.parts.r2 = 1U;
        arg0->anim_state.word = 0x03000300;
        arg0->sub.fx_burst_cnt = 0x20;
        arg0->ik_flg = (u8) (arg0->ik_flg & 0xFD);
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
        temp_v0 = arg0->anim_state.bytes.anim_id;
        if (temp_v0 != 4) {
            arg0->anim_state.word = (s32) (((temp_v0 + 1) << 0x18) + 0x300);
            if (arg0->anim_state.bytes.anim_id == 4) {
                sndmgr_queue_actor_sfx(4, arg0);
            }
        } else {
            arg0->state.word = 0x01020000;
        }
    }
    cerberus_update_shadow(arg0);
    cerberus_spawn_fx((CerberusFxActor *)arg0, 4, 6);
}

void cerberus_state_backstep(CerberusWork *arg0, s32 arg1, s32 arg2) {


    CerberusWork *target;
    u8 tmp;

    if (arg0->sub.target_partner_flag != 0) {
        target = (CerberusWork *)((CerberusBitePtrGameState *)g_game_state)->partner_ptr;
    } else {
        target = (CerberusWork *)g_player_actor;
    }
    if (arg0->state.parts.r2 == 0) {
        arg0->state.parts.r2 = 1;
        arg0->move_spd.s = 0x32;
        arg0->anim_state.word = 0x09000300;
        arg0->ik_flg &= ~2;
    }
    tmp = arg0->anim_state.bytes.anim_frame;
    if (tmp < 0xF) {
        if (tmp >= 8) {
            cerberus_decel_speed(arg0, 0x20, 0x1E);
        }
        actor_apply_local_vel_xz(arg0, 0x800);
        actor_turn_toward_xz(arg0, target->pos_x, target->pos_z, 0x40);
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
        arg0->state.word = 0x01020000;
    }
    cerberus_update_shadow(arg0);
}

void cerberus_state_maul_dispatch(CerberusWork *arg0, s32 arg1, s32 arg2) {
    if (arg0->state.parts.r2 == 0) {
        cerberus_maul_bite((CerberusBiteActor *)arg0, arg1, arg2);
        return;
    }
    cerberus_maul_finish(arg0, arg1, arg2);
}

void cerberus_maul_bite(CerberusBiteActor *arg0, s32 arg1, s32 arg2) {


    CerberusPlayerWork *pl = &((CerberusBiteGameState *)g_game_state)->s18000.pl;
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
                p = &((CerberusBiteGameState *)g_game_state)->s18000.pl.parts[k_cerberus_maul_pl_parts_tbl[i]];
                p->ik_param_0 = 0x60;
                p->ik_param_2 = 0x101010;
                p->flags |= 0x80;
            }
        }
    }
    if (arg0->se_flg == 0 || (pl->actor_id & 1)) {
        if (sub->ground_flag == 0) {
            sub->ground_flag = 1;
            ((CerberusBiteGameState *)g_game_state)->s18000.sys_flags |= 0x04000100;
            ((CerberusBiteGameState *)g_game_state)->s18000.pl_status_flg |= 0x40;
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

s32 cerberus_maul_finish(CerberusWork *arg0, s32 arg1, s32 arg2) {


    s32 temp_s0;
    u16 temp_v0;

    if (arg0->state.parts.r3 == 0) {
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        temp_s0 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        actor_apply_local_vel_xz(arg0, 0);
        if (temp_s0 != 0) {
            arg0->state.parts.r3 = 1U;
            arg0->ai_timer.u = 2U;
            arg0->anim_state.word = 0x19001F00;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80);
        }
    } else {
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            temp_v0 = arg0->ai_timer.u - 1;
            arg0->ai_timer.u = temp_v0;
            if ((temp_v0 << 0x10) == 0) {
                arg0->state.sbytes.r1 = 0xC;
                arg0->state.halves.lo = 0;
            }
        }
    }
    return actor_trigger_anim_sfx(arg0);
}

void cerberus_state_flee(CerberusWork *arg0, s32 arg1, s32 arg2) {


    s16 temp_v0;
    u16 temp_v0_2;
    CerberusChaseSub *temp_s1;

    temp_s1 = &arg0->sub;
    if (arg0->state.parts.r2 == 0) {
        arg0->state.parts.r2 = 1U;
        arg0->sub.zone = blk_path_pick_random_zone();
        arg0->ai_timer.u = (u16) (k_cerberus_rest_delay_tbl[actor_rand_u8() & 7] + 0x1E);
        temp_s1->stuck_timer.u = (u16) (temp_s1->stuck_timer.u + 0x12C);
    }
    cerberus_select_target(arg0);
    blk_path_update_enemy_route(arg0, 0, arg0->sub.zone, 1);
    temp_v0 = actor_calc_turn_step_xz(arg0, arg0->dest_x, arg0->dest_z, temp_s1->turn_rate.s);
    arg0->cdir_y.u = (u16) (arg0->cdir_y.u + temp_v0);
    actor_apply_local_vel_xz(arg0, 0);
    temp_v0_2 = arg0->ai_timer.u - 1;
    arg0->ai_timer.u = temp_v0_2;
    if ((temp_v0_2 << 0x10) == 0) {
        arg0->state.sbytes.r1 = 2;
        arg0->state.uhalves.lo = 0;
        temp_s1->bypass_timer = 0;
    }
    cerberus_set_run_lean_anim(arg0, temp_v0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    cerberus_update_shadow(arg0);
    cerberus_check_zone_change(arg0);
}

s32 cerberus_state_pause(CerberusWork *arg0, s32 arg1, s32 arg2) {

    u16 temp_v0;

    if (arg0->state.parts.r2 == 0) {
        arg0->state.parts.r2 = 1U;
        arg0->ai_timer.u = 0x3CU;
        arg0->anim_state.word = 0xF00;
    }
    temp_v0 = arg0->ai_timer.u - 1;
    arg0->ai_timer.u = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        arg0->state.sbytes.r1 = 0;
        arg0->state.halves.lo = 0;
        arg0->anim_state.word = 0x01000F00;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    return cerberus_update_shadow(arg0);
}

void cerberus_state_patrol(CerberusWork *arg0, s32 arg1, s32 arg2) {

    cerberus_wander_step(arg0, arg1, arg2);
    if ((((CerberusThinkGameState *)g_game_state)->pl_floor_no == arg0->floor_no) && (((u32) arg0->target_dist < 0xFA0U) || (((CerberusThinkGameState *)g_game_state)->pl_status_flg & 0x20) || (((CerberusThinkGameState *)g_game_state)->hud_flg & 1))) {
        arg0->state.sbytes.r1 = 2;
        arg0->state.halves.lo = 0;
    }
}

void cerberus_state_approach_corpse(CerberusWork *arg0, s32 arg1, s32 arg2) {


    CerberusWork *s0;

    s0 = (CerberusWork *)((CerberusAlertGameState *)g_game_state)->partner_ptr;
    if (!(((CerberusAlertGameState *)g_game_state)->status_flg & 0x10000000) || s0->hp != 0) {
        s0 = (CerberusWork *)g_player_actor;
    }
    switch (arg0->state.parts.r2) {
    case CERB_CORPSE_INIT:
        arg0->state.parts.r2 = 1;
        arg0->move_spd.s = 0x1E;
        arg0->vel_z = 0;
        arg0->sub.air_flag = 0;
        arg0->sub.no_howl_flag = 0;
        arg0->ik_flg &= 0xFD;
        arg0->anim_state.word = ((actor_rand_u8() & 0x3F) << 0x10) + 0x01000F00;
    case CERB_CORPSE_WALK:
        blk_path_update_enemy_route(arg0, &s0->pos_x, 0, 0);
        actor_turn_toward_xz(arg0, arg0->dest_x, arg0->dest_z, 0x10);
        actor_apply_local_vel_xz(arg0, 0);
        if ((actor_is_outside_yaw_cone(&arg0->pos_x, &s0->pos_x, arg0->cdir_y.s, 0x100) == 0 && arg0->target_dist < 0x9C4U) || arg0->em_flags_hi != 0xFF) {
            arg0->state.parts.r2 = 2;
            arg0->anim_state.word = 0xF00;
        }
        break;
    case CERB_CORPSE_WAIT:
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    cerberus_update_shadow(arg0);
}

void cerberus_state_feast_dispatch(CerberusWork *arg0, s32 arg1, s32 arg2) {
    if (arg0->state.parts.r2 == 0) {
        cerberus_feast_eat((CerberusHowlActor *)arg0, arg1, arg2);
        return;
    }
    cerberus_rest_recover(arg0, arg1, arg2);
}

void cerberus_feast_eat(CerberusHowlActor *arg0, s32 arg1, s32 arg2) {

    CerberusPlayerState *pl = ((CerberusPlayerState *)g_player_actor);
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
        if (((CerberusHowlGameState *)g_game_state)->pl_hp >= 0) {
            dist = 0xDAC;
            if ((pl->routine_word & 0xFFFF0000) == 0x01020000) {
                dist = 0x1388;
            }
            if (arg0->target_dist > dist) {
                if (((CerberusHowlGameState *)g_game_state)->hud_flg & 1) {
                    if (!(((CerberusHowlGameState *)g_game_state)->pl_status_flg & 0x80)) {
                        arg0->routine_2.s = 0x100;
                        ((CerberusHowlGameState *)g_game_state)->pl_status_flg |= 0x80;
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

void cerberus_state_taunt_dispatch(CerberusWork *arg0, s32 arg1, s32 arg2) {
    if (arg0->state.parts.r2 == 0) {
        cerberus_taunt_snarl(arg0, arg1, arg2);
    } else {
        cerberus_taunt_circle(arg0, arg1, arg2);
    }
    cerberus_update_shadow(arg0);
}

void cerberus_taunt_snarl(CerberusWork *arg0, s32 arg1, s32 arg2) {


    u8 temp_v0;
    u8 temp_v1;

    temp_v1 = arg0->state.parts.r3;
    switch (temp_v1) {                              
    case CERB_SNARL_INIT:
        arg0->state.parts.r3 = 1U;
        arg0->ik_flg = (u8) (arg0->ik_flg & 0xFD);
        arg0->anim_state.word = (s32) ((k_cerberus_snarl_anim_tbl[actor_rand_u8() & 7] << 0x18) + 0xF00);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->se_flg = (u8) ((actor_rand_u8() & 3) + 1);
        
    case CERB_SNARL_PLAY:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            temp_v0 = arg0->se_flg - 1;
            arg0->se_flg = temp_v0;
            if ((temp_v0 << 0x18) == 0) {
                arg0->state.halves.lo = 0x100;
            } else {
                arg0->anim_state.word = (s32) ((k_cerberus_snarl_anim_tbl[actor_rand_u8() & 7] << 0x18) + 0xF00);
            }
        }
        if (arg0->anim_state.bytes.anim_id == 0xB) {
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    }
    actor_trigger_anim_sfx(arg0);
}

void cerberus_taunt_circle(CerberusWork *arg0, s32 arg1, s32 arg2) {

    u16 temp_v0;
    u16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = arg0->state.parts.r3;
    switch (temp_v1) {
    case CERB_CIRCLE_INIT:
        arg0->state.parts.r3 = 1U;
        arg0->move_spd.s = 0xF0;
        arg0->ai_timer.u = k_cerberus_rest_delay_tbl[actor_rand_u8() & 7];
        {
            s32 r = actor_rand_u8();
            s16 v = -0x7F;
            if (r & 1) {
                v = 0x7F;
            }
            arg0->aux_counter.s = v;
        }
        if (actor_rand_u8() & 1) {
            arg0->aux_counter.u = (u16) -(s32) arg0->aux_counter.u;
        }
        arg0->anim_state.word = 0x02000F00;

    case CERB_CIRCLE_RUN:
        arg0->cdir_y.u += arg0->aux_counter.u;
        temp_v1_2 = arg0->ai_timer.u - 1;
        arg0->ai_timer.u = temp_v1_2;
        if ((temp_v1_2 << 0x10) == 0) {
            arg0->state.parts.r3 = 2U;
        }
        break;
    case CERB_CIRCLE_ALIGN:
        temp_v0 = (arg0->cdir_y.u + arg0->aux_counter.u) & 0xFFF;
        arg0->cdir_y.u = temp_v0;
        if ((u32) (temp_v0 - 0x780) < 0x101U) {
            if ((0x1B68 >> (actor_rand_u8() & 0xF)) & 1) {
                arg0->state.sbytes.r1 = 0xF;
                arg0->state.halves.lo = 1;
            } else {
                arg0->state.parts.r3 = 3U;
                arg0->aux_counter.u = 0U;
            }
        }
        break;
    case CERB_CIRCLE_WAIT_WALL:
        if (arg0->col_flags & 1) {
            arg0->state.halves.lo = 0;
        }
        break;
    }
    actor_apply_local_vel_xz(arg0, 0);
    cerberus_set_run_lean_anim(arg0, (s16) arg0->aux_counter.u);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
}

void cerberus_state_window_jump_dispatch(CerberusWork *arg0) {
    k_cerberus_win_jump_tbl[arg0->state.parts.r2]();
    cerberus_update_shadow(arg0);
}

void cerberus_window_jump_launch(CerberusWork *arg0, s32 arg1, s32 arg2) {

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = arg0->state.parts.r3;
    switch (temp_v1) {                              
    case CERB_WINJUMP_WAIT:
        arg0->sub.air_flag = 0;
        arg0->invuln_timer = (u8) (arg0->invuln_timer | 0x80);
        arg0->ik_flg = (u8) (arg0->ik_flg | 2);
        return;
    case CERB_WINJUMP_INIT:
        arg0->state.parts.r3 = 2U;
        cerberus_init_jump_arc(arg0, 0x41, -0x140);
        arg0->ik_flg = (u8) (arg0->ik_flg & 0xFD);
        
    case CERB_WINJUMP_PREP:
        actor_apply_local_vel_xz(arg0, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        temp_v0 = arg0->ai_timer.u - 1;
        arg0->ai_timer.u = temp_v0;
        if ((temp_v0 << 0x10) == 0) {
            arg0->state.halves.lo = 0x100;
            arg0->move_spd.s = 0x118;
            arg0->sub.air_flag = 1;
            sndmgr_queue_actor_sfx(3, arg0);
        }
        return;
    }
}

s32 cerberus_window_jump_air(CerberusWork *arg0, s32 arg1, s32 arg2) {

    s32 var_v0;

    arg0->sub.jump_active_flag = 1;
    var_v0 = cerberus_update_jump_physics(arg0, arg1, arg2);
    if (var_v0 < 0) {
        arg0->state.halves.lo = 0x200;
        arg0->anim_state.word = 0x15000F00;
        var_v0 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    return var_v0;
}

void cerberus_window_jump_land(CerberusWork *arg0, s32 arg1, s32 arg2) {
    if (cerberus_update_land_physics((CerberusJumpActor *)arg0, arg1, arg2) != 0) {
        arg0->state.sbytes.r1 = 2;
        arg0->state.halves.lo = 0;
        arg0->sub.bypass_timer = 0;
        arg0->sub.jump_active_flag = 0;
        arg0->invuln_timer = (u8) (arg0->invuln_timer & 0x7F);
    }
}

void cerberus_state_fence_jump_dispatch(CerberusWork *arg0) {
    k_cerberus_fence_jump_tbl[arg0->state.parts.r2]();
    cerberus_update_shadow(arg0);
}

void cerberus_fence_jump_air(CerberusWork *arg0, s32 arg1, s32 arg2) {

    arg0->sub.jump_active_flag = 1;
    if (cerberus_update_jump_physics(arg0, arg1, arg2) < 0) {
        arg0->state.halves.lo = 0x200;
        arg0->anim_state.word = 0x15000F00;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    }
    if (arg0->col_flags & 1) {
        arg0->state.halves.lo = 0x300;
        arg0->anim_state.word = 0x16000F00;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->ai_timer.s = 0;
        arg0->fence_hit_flag = 1;
        arg0->move_spd.u = (u16) -((s32) (arg0->move_spd.u << 0x10) >> 0x11);
    }
}

void cerberus_fence_jump_land(CerberusWork *arg0, s32 arg1, s32 arg2) {
    if (cerberus_update_land_physics((CerberusJumpActor *)arg0, arg1, arg2) != 0) {
        arg0->state.sbytes.r1 = 0xD;
        arg0->state.halves.lo = 0x100;
        arg0->invuln_timer = (u8) (arg0->invuln_timer & 0x7F);
    }
}

void cerberus_fence_jump_recoil(CerberusWork *arg0, s32 arg1, s32 arg2) {


    if (arg0->state.parts.r3 == 0) {
        actor_apply_local_vel_yz(arg0, 0x800, 0);
        arg0->vel_y.u = (u16) (arg0->vel_y.u + 0x28);
        if (arg0->pos_y >= arg0->ground_y) {
            arg0->state.parts.r3 = 1U;
            arg0->sub.air_flag = 0;
            arg0->pos_y = (s32) arg0->ground_y;
            arg0->be_flg = (s32) ((arg0->be_flg & 0xEFFFFFFF) | 0x04000000);
            sndmgr_queue_actor_sfx(0xA, arg0);
        }
        if ((u8) arg0->anim_state.bytes.anim_frame < 0x11U) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        } else {
            arg0->move_spd.s = 0;
        }
    } else if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        arg0->state.sbytes.r1 = 0xD;
        arg0->state.halves.lo = 0x100;
        arg0->invuln_timer = (u8) (arg0->invuln_timer & 0x7F);
    }
    if (arg0->ai_timer.s < 0x400) {
        arg0->cdir_y.u += 0x100;
        arg0->ai_timer.s += 0x100;
    }
}

void cerberus_state_drop_in_dispatch(CerberusWork *arg0) {
    k_cerberus_drop_in_tbl[arg0->state.parts.r2]();
}

void cerberus_drop_in_launch(CerberusStaggerActor *arg0, s32 arg1, s32 arg2) {

    u16 temp_v0;

    if (!(arg0->routine_2.bytes.r3 & 0xF)) {
        arg0->routine_2.bytes.r3 = 1U;
        cerberus_init_jump_arc((CerberusWork *)arg0, 0x41, -0x140);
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
        arg0->routine_2.half = 0x100;
        arg0->move_spd = 0x118;
        arg0->air_flag = 1;
        sndmgr_queue_actor_sfx(3, arg0);
    }
}

void cerberus_drop_in_land(CerberusWork *arg0, s32 arg1, s32 arg2) {

    if ((arg0->pos_y + arg0->col_y_min) <= arg0->pos_y) {
        arg0->be_flg &= ~8;
    }
    if (cerberus_update_land_physics((CerberusJumpActor *)arg0, arg1, arg2) != 0) {
        arg0->state.sbytes.r1 = 2;
        arg0->state.halves.lo = 0;
        arg0->sub.bypass_timer = 0;
        arg0->sub.jump_active_flag = 0;
        arg0->invuln_timer &= 0x7F;
        arg0->floor_no = ((CerberusFloorGameState *)g_game_state)->pl_floor_no;
    }
}

void cerberus_damage_dispatch(CerberusWork *arg0, s32 arg1, s32 arg2) {
    if (!(arg0->sub.status_bits & 0x80)) {
        k_cerberus_damage_weapon_tbl[arg0->state.parts.r1 - 1](arg0, arg1, arg2);
        return;
    }
    cerberus_damage_combo_dispatch(arg0, arg1, arg2);
}

void cerberus_damage_std_dispatch(CerberusWork *arg0, s32 arg1, s32 arg2) {
    k_cerberus_damage_std_tbl[arg0->state.parts.r2](arg0, arg1, arg2);
}

void cerberus_damage_hit_init(CerberusAttackActor *arg0, s32 arg1, s32 arg2) {

    CerberusAttackSub *sub = &arg0->sub;

    arg0->ai_timer = (((CerberusCamGameState *)g_game_state)->pl_cdir_y & 0xFFF) - (arg0->cdir_y & 0xFFF);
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
    arg0->sub.status_bits = 1;
    arg0->aux_counter = 0x200;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    sub->sub_flag_7 = 1;
    cerberus_spawn_fx((CerberusFxActor *)arg0, 0, 0);
}

void cerberus_damage_air_fall(CerberusWork *arg0, s32 arg1, s32 arg2) {


    s32 temp_a2;
    s16 var_v0;
    CerberusChaseSub *sub;

    sub = &arg0->sub;
    actor_apply_local_vel_yz(arg0, arg0->ai_timer.s, 0);
    arg0->vel_y.u += 0x28;
    temp_a2 = arg0->ground_y;
    if (arg0->pos_y >= temp_a2) {
        arg0->aux_counter.s = 0x200;
        arg0->pos_y = temp_a2;
        sub->air_flag = 0;
        sub->ground_flag = 1;
        cerberus_set_hurtbox_size(arg0, 0);
        if (((0x404 >> (actor_rand_u8() & 0xF)) & 1)
            && !(sub->status_bits & 0x80)
            && (arg0->hp >= 0)
            && (sub->no_howl_flag == 0)) {
            sndmgr_queue_actor_sfx(0xA, arg0);
            var_v0 = 0x300;
        } else {
            sndmgr_queue_actor_sfx(0xB, arg0);
            var_v0 = 0x200;
        }
        arg0->state.halves.lo = var_v0;
    }
    if (arg0->anim_state.bytes.anim_frame != 3) {
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    }
}

void cerberus_damage_ground_slide(CerberusKnockdownActor *arg0, s32 arg1, s32 arg2) {


    CerberusKnockdownActor *pl;

    if (arg0->death_flag != 0) {
        pl = ((CerberusKnockdownGameState *)g_game_state)->partner_ptr;
    } else {
        pl = ((CerberusKnockdownActor *)g_player_actor);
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

s32 cerberus_damage_flip_recover(CerberusWork *arg0, s32 arg1, s32 arg2) {

    s32 var_v0;

    if (arg0->state.parts.r3 == 0) {
        arg0->state.parts.r3 = 1U;
        arg0->anim_state.word = 0x160F0300;
        arg0->invuln_timer = (u8) (arg0->invuln_timer & 0x7F);
    }
    var_v0 = skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    if (var_v0 != 0) {
        cerberus_set_hurtbox_size(arg0, 1);
        var_v0 = 0x01020000;
        arg0->sub.status_bits = 0;
        arg0->state.word = 0x01020000;
    }
    return var_v0;
}

void cerberus_damage_respawn_reset(CerberusDamageActor *arg0) {

    s32 r;

    if (arg0->routine_3 == 0) {
        arg0->routine_3 = 1;
        r = actor_rand_u8() & 3;
        { s32 val;
        if (((CerberusDmgGameState *)g_game_state)->sys_flags & 0x20) val = k_cerberus_hp_easy_tbl[actor_rand_u8() & 0xF] + r;
        else val = k_cerberus_hp_normal_tbl[actor_rand_u8() & 0xF] + r;
        arg0->hp = val; }
        arg0->dmg_type = 0xD;
        arg0->dmg_zone = 0xD;
        arg0->dmg_dir = 0xD;
        arg0->be_flg &= 0xE3FFFFFF;
        arg0->invuln_timer |= 0x80;
    }
}

void cerberus_damage_combo_dispatch(CerberusWork *arg0, s32 arg1, s32 arg2) {

    k_cerberus_damage_combo_tbl[arg0->state.parts.r2](arg0, arg1, arg2);
    cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 0);
    cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 0);
    cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 5);
}

void cerberus_damage_combo_init(CerberusWork *arg0, s32 arg1, s32 arg2) {


    s32 temp_s0;
    u8 temp_v1;
    CerberusChaseSub *temp_s1;

    temp_v1 = arg0->state.parts.r1;
    temp_s1 = &arg0->sub;
    if ((temp_v1 == 0xF) || (temp_v1 == 0x12)) {
        temp_s1->fx_burst_cnt = (u8) (temp_s1->fx_burst_cnt + 3);
        if (!(actor_rand_u8() & 3)) {
            temp_s1->fx_burst_cnt = (u8) (temp_s1->fx_burst_cnt + 1);
            temp_s0 = actor_rand_u8() & 0xF;
            cerberus_spawn_fx((CerberusFxActor *)arg0, temp_s0, (actor_rand_u8() & 1) | 2);
        }
    } else {
        temp_s1->fx_burst_cnt = 1U;
        cerberus_spawn_fx((CerberusFxActor *)arg0, 0, 0);
        sndmgr_queue_actor_sfx(1, arg0);
    }
    if ((temp_s1->status_bits & 0x7F) == 1) {
        if (temp_s1->air_flag != 0) {
            arg0->state.halves.lo = 0x100;
        } else {
            arg0->state.halves.lo = 0x200;
        }
    } else {
        arg0->state.halves.lo = 0x301;
        if (!(temp_s1->status_bits & 0x40)) {
            arg0->anim_state.word = (s32) ((arg0->anim_state.bytes.anim_flags << 8) + 0x12000000);
            sndmgr_queue_actor_sfx(1, arg0);
            temp_s1->status_bits = (u8) (temp_s1->status_bits | 0x40);
        }
        arg0->se_flg = 0;
        temp_s1->ground_flag = 1;
    }
    arg0->aux_counter.s = 0;
}

void cerberus_damage_combo_air(CerberusWork *arg0, s32 arg1, s32 arg2) {


    if (arg0->state.parts.r3 == 0) {
        arg0->state.parts.r3 = 1U;
        actor_apply_local_vel_xz(arg0, (arg0->ai_timer.s + ((actor_rand_u8() & 0xFF) * 2)) - 0x100);
        { s32 t = (actor_rand_u8() & 0xFF) + 0xFF80; arg0->cdir_y.u += t; }
    }
    cerberus_damage_air_fall(arg0, arg1, arg2);
}

void cerberus_damage_combo_slide(CerberusWork *arg0, s32 arg1, s32 arg2) {


    CerberusChaseSub *p;

    p = &arg0->sub;
    if (p->ground_flag == 0) {
        actor_apply_local_vel_xz(arg0, arg0->ai_timer.s);
        cerberus_decel_speed(arg0, 0xA, 0);
        if (arg0->state.parts.r3 == 0) {
            s32 r;
            arg0->state.parts.r3 = 1U;
            r = (actor_rand_u8() & 0xFF) + 0xFF80;
            arg0->cdir_y.s += r;
        }
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, arg0->aux_counter.s) != 0) {
        arg0->state.halves.lo = 0x300;
        p->status_bits = (p->status_bits & 0xC0) | 2;
        arg0->se_flg = 0;
        arg0->anim_state.word = (arg0->anim_state.bytes.anim_flags << 8) + 0x12000000;
    }
}

void cerberus_damage_combo_recover(CerberusFlinchActor *arg0, s32 arg1, s32 arg2) {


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

void cerberus_damage_fire_light(CerberusWork *arg0, s32 arg1, s32 arg2) {

    u32 var_s0;
    u8 temp_v0;

    temp_v0 = 2 - (arg0->hit_part_idx / 3);
    arg0->sub.fx_burst_cnt = temp_v0;
    var_s0 = 0;
    if (temp_v0) {
        do {
            var_s0 += 1;
            cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 8);
        } while (var_s0 < (u8) arg0->sub.fx_burst_cnt);
    }
    arg0->state.sbytes.r1 = 1;
    cerberus_damage_std_dispatch(arg0, arg1, arg2);
}

void cerberus_damage_fire_heavy(CerberusWork *arg0, s32 arg1, s32 arg2) {

    u32 var_s0;
    u8 temp_v0;

    temp_v0 = 4 - (arg0->hit_part_idx / 3);
    arg0->sub.fx_burst_cnt = temp_v0;
    var_s0 = 0;
    if (temp_v0) {
        do {
            var_s0 += 1;
            cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 8);
        } while (var_s0 < (u8) arg0->sub.fx_burst_cnt);
    }
    arg0->state.sbytes.r1 = 1;
    arg0->invuln_timer = (u8) (arg0->invuln_timer | 0x80);
    cerberus_damage_std_dispatch(arg0, arg1, arg2);
}

void cerberus_damage_acid(CerberusWork *arg0, s32 arg1, s32 arg2) {

    s32 temp_a1;

    temp_a1 = actor_rand_u8() & 0xF;
    arg0->parts[temp_a1].tint_color = 0x3F2F;
    arg0->sub.fx_burst_cnt = 1;
    cerberus_spawn_fx((CerberusFxActor *)arg0, temp_a1, 9);
    arg0->state.sbytes.r1 = 1;
    cerberus_damage_std_dispatch(arg0, arg1, arg2);
}

void cerberus_damage_spark(CerberusWork *arg0, s32 arg1, s32 arg2) {


    if (arg0->state.parts.r2 == 0) {
        cerberus_damage_hit_init((CerberusAttackActor *)arg0, arg1, arg2);
        arg0->sub.fx_burst_cnt = 8;
        cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 0xB);
        arg0->spark_timer.u = 0U;
    }
    cerberus_damage_std_dispatch(arg0, arg1, arg2);
    arg0->spark_timer.s += 1;
    if ((s8)(arg0->spark_timer.s % 3) == 0) {
        cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 0xB);
        cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 0xB);
    }
}

void cerberus_damage_launch_dispatch(CerberusWork *arg0) {
    k_cerberus_damage_launch_tbl[arg0->state.parts.r2]();
}

void cerberus_damage_launch_init(CerberusWork *arg0, s32 arg1, s32 arg2) {

    if ((arg0->be_flg & 0x18000000) && (arg0->sub.air_flag == 0)) {
        arg0->sub.air_flag = 1U;
        arg0->vel_y.s = -0x8C;
        arg0->move_spd.s = 0xF0;
    }
    cerberus_damage_hit_init((CerberusAttackActor *)arg0, arg1, arg2);
}

void cerberus_set_hurtbox_size(CerberusWork *arg0, s32 arg1) {
    if (arg1 == 0) {
        arg0->col_y_min = -0x1F4;
        arg0->col_y_max = 0x1F4;
        arg0->be_flg = (arg0->be_flg & 0xE7FFFFFF) | 0x04000000;
    } else {
        arg0->col_y_min = -0x3E8;
        arg0->col_y_max = 0x3E8;
        arg0->be_flg |= 0x0C000000;
    }
}

void cerberus_die_dispatch(CerberusWork *arg0) {
    k_cerberus_die_weapon_tbl[arg0->state.parts.r1 - 1](arg0);
}

void cerberus_die_std_dispatch(CerberusWork *arg0) {
    if (arg0->state.parts.r2 == 0) {
        k_cerberus_die_std_weapon_tbl[arg0->state.parts.r1 - 1](arg0);
    } else {
        k_cerberus_die_std_sub_tbl[arg0->state.parts.r2](arg0);
    }
}

void cerberus_die_init(CerberusWork *arg0, s32 arg1, s32 arg2) {

    u8 temp_v0;

    actor_set_defeated_flag();
    temp_v0 = arg0->sub.status_bits & 0x3F;
    arg0->sub.status_bits = 0U;
    cerberus_damage_hit_init((CerberusAttackActor *)arg0, arg1, arg2);
    if (arg0->sub.mute_death_sfx == 0) {
        sndmgr_queue_actor_sfx(7, arg0);
    }
    if (temp_v0 == 2) {
        arg0->move_spd.s = 0;
    }
}

void cerberus_die_collapse(CerberusWork *arg0, s32 arg1, s32 arg2) {

    if (arg0->sub.ground_flag == 0) {
        actor_apply_local_vel_xz(arg0, arg0->ai_timer.s);
        cerberus_decel_speed(arg0, 0xA, 0);
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, arg0->aux_counter.s) != 0) {
        if (arg0->state.parts.r3 == 0) {
            arg0->state.parts.r3 = 1U;
            arg0->anim_state.word = (s32) ((arg0->anim_state.bytes.anim_flags << 8) + 0x12000000);
            return;
        }
        arg0->state.word = 0x07000000;
    }
}

void cerberus_die_midair_dispatch(CerberusWork *arg0) {

    k_cerberus_die_midair_tbl[arg0->state.parts.r2]();
    cerberus_spawn_fx((CerberusFxActor *)arg0, 3, 0);
    cerberus_spawn_fx((CerberusFxActor *)arg0, 2, 0);
    cerberus_spawn_fx((CerberusFxActor *)arg0, 2, (actor_rand_u8() & 1) + 1);
}

void cerberus_die_midair_init(CerberusDeathActor *arg0, s32 arg1, s32 arg2) {


    CerberusDeathSub *sub = &arg0->sub;

    if (sub->air_flag == 0 || sub->sub_flag_a == 0 || !(actor_rand_u8() & 5) || arg0->hit_part_idx >= 3) {
        arg0->routine_1 = 1;
        cerberus_die_init((CerberusWork *)arg0, arg1, arg2);
        return;
    }
    actor_set_defeated_flag(arg0);
    arg0->routine_2 = 0x100;
    cerberus_spawn_body_gibs((CerberusWork *)arg0);
    if (arg0->death_flag == 0) {
        cerberus_set_target_damage_state(0, actor_same_facing_hemi(arg0, (void *)g_player_actor) & 0xFF);
    }
    arg0->sub.fx_burst_cnt = 0x12;
    arg0->anim_state = 0x11000700;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
}

void cerberus_spawn_body_gibs(CerberusWork *arg0) {
    u32 i;
    CerberusBodyPart *p;
    s32 flags;
    u16 rot;

    arg0->ik_flg |= 1;
    for (i = 0; i < 7U; i++) {
        p = &arg0->parts[k_cerberus_gib_part_ids[i]];
        flags = p->flags;
        if (g_game_state_save_hi.save_hi_flag & 8) {
            flags |= 0x4A;
        }
        p->flags = flags;
        rot = arg0->cdir_y.u;
        p->pitch_vel = 0;
        p->vel_z = 0x320;
        p->vel_y = -0x96;
        p->gravity = 0xA;
        p->bounce_vel = -0x64;
        p->tint_color = 0x101040;
        p->gib_rot = rot;
    }
}

void cerberus_die_midair_fall(CerberusWork *arg0, s32 arg1, s32 arg2) {


    s32 temp_a0;
    CerberusChaseSub *temp_s1;

    temp_s1 = &arg0->sub;
    actor_apply_local_vel_yz(arg0, 0, 0);
    if (temp_s1->air_flag != 0) {
        if ((arg0->state.parts.r3 == 0) && (arg0->target_dist < 0x578U)) {
            arg0->move_spd.s = 0;
            arg0->state.parts.r3 = 1;
        }
        arg0->vel_y.u += 0x28;
        temp_a0 = arg0->ground_y;
        if (arg0->pos_y >= temp_a0) {
            arg0->pos_y = temp_a0;
            arg0->vel_y.u = 0;
            temp_s1->air_flag = 0;
            arg0->state.parts.r3 = 0;
        }
        if (arg0->anim_state.bytes.anim_frame != 3) {
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        }
    } else if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
        if (arg0->state.parts.r3 == 0) {
            arg0->state.parts.r3 = 1;
            arg0->anim_state.word = (arg0->anim_state.bytes.anim_flags << 8) + 0x12000000;
            return;
        }
        arg0->state.word = 0x07000000;
    }
}

void cerberus_die_blast_dispatch(CerberusWork *arg0) {

    k_cerberus_die_blast_tbl[arg0->state.parts.r2]();
    cerberus_spawn_fx((CerberusFxActor *)arg0, 3, 0);
    cerberus_spawn_fx((CerberusFxActor *)arg0, 2, 0);
    cerberus_spawn_fx((CerberusFxActor *)arg0, 2, (actor_rand_u8() & 1) + 1);
}

void cerberus_die_blast_init(CerberusWork *arg0, s32 arg1, s32 arg2) {


    s32 idx;

    if (arg0->state.parts.r1 == 9 && arg0->hit_part_idx >= 3) {
        cerberus_die_init(arg0, arg1, arg2);
        return;
    }
    arg0->sub.mute_death_sfx = 1;
    cerberus_die_init(arg0, arg1, arg2);
    cerberus_spawn_body_gibs(arg0);
    if (arg0->state.parts.r1 == 9) {
        CerberusBodyPart *p;
        arg0->sub.fx_burst_cnt = 1;
        idx = actor_rand_u8() & 0xF;
        p = &arg0->parts[idx];
        if (!(p->flags & 0x4A)) {
            cerberus_spawn_fx((CerberusFxActor *)arg0, idx, 7);
        }
    }
    arg0->sub.fx_burst_cnt = 0x12;
}

void cerberus_die_burn_init(CerberusWork *arg0, s32 arg1, s32 arg2) {


    u32 var_s0;
    s32 col;

    cerberus_die_init(arg0, arg1, arg2);
    if (((u8) arg0->hit_part_idx < 3U) || (arg0->state.parts.r1 == 0x10)) {
        arg0->sub.fx_burst_cnt = 6;
        var_s0 = 0;
        do {
            var_s0 += 1;
            cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 7);
        } while (var_s0 < 6U);
        for (var_s0 = 0; var_s0 < 0x11U; var_s0++) {
            CerberusBodyPart *p = &arg0->parts[var_s0];
            p->tint_color = 0x202020;
        }
    }
}

void cerberus_die_acid_init(CerberusWork *arg0, s32 arg1, s32 arg2) {


    u32 i;

    cerberus_die_init(arg0, arg1, arg2);
    if ((u8) arg0->hit_part_idx < 3U) {
        for (i = 0; i < 0x11U; i++) {
            CerberusBodyPart *p = &arg0->parts[i];
            p->tint_color = 0x3F2F;
        }
        arg0->sub.fx_burst_cnt = 2;
        cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 7, 9);
        cerberus_spawn_fx((CerberusFxActor *)arg0, (actor_rand_u8() & 7) | 8, 0xA);
    }
}

void cerberus_die_spark_dispatch(CerberusWork *arg0) {


    u8 temp_v0;

    k_cerberus_die_spark_tbl[arg0->state.parts.r2]();
    temp_v0 = arg0->spark_timer.u + 1;
    arg0->spark_timer.u = temp_v0;
    if (temp_v0 & 1) {
        cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 0xB);
        cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 0xB);
    }
}

void cerberus_die_spark_init(CerberusWork *arg0, s32 arg1, s32 arg2) {


    u32 i;
    s32 val;

    cerberus_die_init(arg0, arg1, arg2);
    for (i = 0; i < 0x11U; i++) {
        CerberusBodyPart *p = &arg0->parts[i];
        p->tint_color = 0x3F203F;
    }
    arg0->sub.fx_burst_cnt = 0x14;
    arg0->spark_timer.s = 0;
    cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 0xB);
    cerberus_spawn_fx((CerberusFxActor *)arg0, actor_rand_u8() & 0xF, 0xC);
    cerberus_spawn_fx((CerberusFxActor *)arg0, 1, 0xC);
}

void cerberus_state_unused_noop(void) {

}

void cerberus_dead_corpse(CerberusWork *arg0) {
    if (arg0->state.parts.r1 == 0) {
        arg0->state.parts.r1 = 1U;
        arg0->be_flg = (s32) (arg0->be_flg | 2);
    }
    cerberus_expand_blood_pool((CerberusShadowActor *)arg0);
}

void cerberus_expand_blood_pool(CerberusShadowActor *arg0) {

    CerberusShadowSub *sub = &arg0->sub;
    CerberusShadowSlot *s0 = arg0->shadow_slot;

    switch (sub->sub_flag_9) {
    case CERB_BLOOD_INIT:
        sub->sub_flag_9 = 1;
        shadow_set_slot_color(s0, *(s32 *)g_game_state);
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

void cerberus_pl_death_mauled(CerberusWork *arg0, s32 arg1, s32 arg2) {

    u8 temp_v1;

    temp_v1 = arg0->state.parts.r1;
    switch (temp_v1) {                              
    case CERB_PLDEATH_INIT:
        arg0->state.parts.r1 = 1U;
        arg0->anim_state.word = 0x1F00;
        arg0->ik_flg = (u8) (arg0->ik_flg | 1);
        return;
    case CERB_PLDEATH_PLAY:
        arg0->cdir_y.u = (u16) (arg0->cdir_y.u + 0x800);
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->cdir_y.u = (u16) (arg0->cdir_y.u - 0x800);
        arg0->pos_y = (s32) arg0->ground_y;
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x80) != 0) {
            arg0->state.parts.r1 = 2U;
        }
        return;
    }
}

s32 cerberus_update_shadow(CerberusWork *arg0) {
    s32 temp_v0;

    arg0->head_part_idx = 2;
    ik_update_head_yaw_only(arg0, (s32) arg0->cdir_y.s);
    arg0->head_part_idx = 3;
    temp_v0 = ik_update_head_yaw_only(arg0, (s32) arg0->cdir_y.s);
    arg0->head_part_idx = 2;
    return temp_v0;
}

void cerberus_accel_speed(CerberusWork *arg0, s32 arg1, s32 arg2) {
    if (arg0->move_spd.s < arg2) {
        arg0->move_spd.s += arg1;
        if (arg0->move_spd.s > arg2) {
            arg0->move_spd.s = arg2;
        }
    }
}

void cerberus_decel_speed(CerberusWork *arg0, s32 arg1, s32 arg2) {
    if (arg0->move_spd.s > arg2) {
        arg0->move_spd.s -= arg1;
        if (arg0->move_spd.s < arg2) {
            arg0->move_spd.s = arg2;
        }
    }
}

void cerberus_set_run_lean_anim(CerberusWork *arg0, s16 arg1) {
    u8 temp_v1;

    temp_v1 = k_cerberus_run_lean_anim_tbl[arg1 != 0 ? (arg1 > 0) * 2 : 1];
    if (arg0->anim_state.bytes.anim_id != temp_v1) {
        arg0->anim_state.bytes.anim_id = temp_v1;
        if ((u8)arg0->anim_state.bytes.anim_flags < 7U) {
            arg0->anim_state.bytes.anim_flags = 0xFU;
        }
    }
}

s32 cerberus_check_lunge_range(CerberusWork *arg0) {


    CerberusChaseSub *s2;
    CerberusWork *s0;
    s32 dist;

    s2 = &arg0->sub;
    if (s2->target_partner_flag != 0) {
        s0 = (CerberusWork *)((CerberusDeadGameState *)g_game_state)->partner_ptr;
    } else {
        s0 = (CerberusWork *)g_player_actor;
    }
    if (s0->hp < 0) {
        return -2;
    }
    if (s2->target_partner_flag != 0) {
        dist = arg0->partner_dist & 0x3FFFFFFF;
    } else {
        dist = arg0->target_dist;
    }
    if (dist >= 0xFA0) {
        return 0;
    }
    if (s0->floor_no != arg0->floor_no) {
        return 0;
    }
    if (actor_is_outside_yaw_cone(&arg0->pos_x, &s0->pos_x, arg0->cdir_y.s, 0x100) != 0) {
        return -1;
    }
    if (s0->invuln_timer & 0x80) {
        return -4;
    }
    if (s0->hp < 0x15) {
        if ((actor_same_facing_hemi(arg0, s0) & 0xFF) == 0) {
            return 1;
        }
        if (s2->stuck_timer.s < 0x258) {
            return -2;
        }
    }
    return 1;
}

s32 cerberus_apply_bite_hit(CerberusIdleActor *arg0, s32 arg1) {

    CerberusIdlePart *part;
    CerberusIdleSub *sub = &arg0->sub;
    CerberusIdleActor *target;
    s32 dist;
    s32 res;

    part = arg0->parts;
    part += 4;

    if (arg1 != 0) {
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
                ((CerberusIdleGameState *)g_game_state)->sys_flags &= ~0x04000000;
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

    if (arg0->fx_state != 0) {
        return 0;
    }
    do {
        if (cerberus_apply_bite_hit(arg0, 0) != 0) {
            return arg0->aux_flag_a;
        }
        if ((((CerberusAuxGameState *)g_game_state)->status_flg & 0x10000000) && cerberus_apply_bite_hit(arg0, 1) != 0) {
            return arg0->aux_flag_a;
        }
    } while (0);
    return 0;
}

void cerberus_spawn_fx(CerberusFxActor *arg0, u8 arg1, u8 arg2) {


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
            p = ((CerberusFxActor *)g_player_actor);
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

    CerberusWork *p;

    if (arg0 != 0) {
        p = ((CerberusFxGameState *)g_game_state)->partner_ptr;
    } else {
        p = (CerberusWork *)g_player_actor;
    }
    p->state.parts.r0 = 2;
    p->state.parts.r1 = arg1 + 2;
    p->state.parts.r2 = 0;
    p->state.parts.r3 = 0;
    p->invuln_timer |= 0x80;
}

void cerberus_set_target_death_state(s32 arg0) {

    CerberusWork *var_v1;

    if (arg0 != 0) {
        var_v1 = ((CerberusTargetPtrGameState *)g_game_state)->partner_ptr;
    } else {
        var_v1 = (CerberusWork *)g_player_actor;
    }
    var_v1->state.sbytes.r0 = 3;
    var_v1->state.sbytes.r1 = 0;
    var_v1->state.sbytes.r2 = 0;
    var_v1->state.sbytes.r3 = 0;
}

void cerberus_check_zone_change(CerberusWork *arg0) {

    if (((CerberusFloorStatusGameState *)g_game_state)->pl_floor_no != arg0->floor_no) {
        arg0->state.sbytes.r1 = 9;
        arg0->state.halves.lo = 0;
        ((CerberusFloorStatusGameState *)g_game_state)->pl_status_flg &= 0xFFDF;
    }
}

void cerberus_check_corpse_alert(CerberusWork *arg0) {

    if (((CerberusStatusGameState *)g_game_state)->pl_status_flg & 0x40) {
        arg0->state.sbytes.r1 = 0xB;
        arg0->state.halves.lo = 0;
    }
}

CerberusWork *cerberus_select_target(CerberusWork *arg0) {

    CerberusWork *var_a2;
    s32 temp_a1;

    var_a2 = (CerberusWork *)g_player_actor;
    arg0->sub.target_partner_flag = 0;
    if (((CerberusEndGameState *)g_game_state)->status_flg & 0x10000000) {
        if ((arg0->partner_dist & 0xC0000000) == 0x40000000) {
            var_a2 = ((CerberusEndGameState *)g_game_state)->partner_ptr;
            arg0->sub.target_partner_flag = 1;
        }
        temp_a1 = arg0->partner_dist;
        if (((temp_a1 & 0xC0000000) == (s32)0x80000000)
            && ((u32)(temp_a1 & 0x3FFFFFFF) < arg0->target_dist)
            && (((CerberusEndGameState *)g_game_state)->partner_ptr->hp >= 0x15)) {
            var_a2 = ((CerberusEndGameState *)g_game_state)->partner_ptr;
            arg0->sub.target_partner_flag = 1;
        }
    }
    return var_a2;
}
