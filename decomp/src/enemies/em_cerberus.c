/* enemies/em_cerberus.c (11 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Cerberus routine words, substate pairs, and animation commands */
#define CERB_RTN_IDLE               RE2_RTN_MOVE_0
#define CERB_RTN_RUN                RE2_RTN_MOVE_2
#define CERB_RTN_BARK               0x01050000
#define CERB_RTN_BACKSTEP           0x01060000
#define CERB_RTN_TAUNT_CIRCLE       0x010D0100
#define CERB_RTN_CORPSE             0x07000000
#define CERB_PL_RTN_GRAPPLED        0x06000000
#define CERB_ROUTINE_HI_MASK        0xFFFF0000

#define CERB_SUB_1                  0x100
#define CERB_SUB_2                  0x200
#define CERB_SUB_3                  0x300
#define CERB_SUB_3_1                0x301

#define CERB_ANIM_STEP_SLOW         0x80
#define CERB_ANIM_STEP_NORMAL       0x100
#define CERB_ANIM_STEP_FAST         0x200
#define CERB_ANIM_STEP_RAPID        0x400
#define CERB_ANIM_FLAGS_RAPID       0x300
#define CERB_ANIM_FLAGS_NORM        0xF00
#define CERB_ANIM_IDLE_NORM         0xF00
#define CERB_ANIM_IDLE_SLOW         0x1F00
#define CERB_ANIM_WALK              0x01000F00
#define CERB_ANIM_RUN               0x02000F00
#define CERB_ANIM_BARK              0x03000300
#define CERB_ANIM_LYING             0x06000F00
#define CERB_ANIM_STANDUP_DMG       0x07000F00
#define CERB_ANIM_STANDUP_REST      0x08000F00
#define CERB_ANIM_BACKSTEP          0x09000300
#define CERB_ANIM_FEAST_INIT        0x0B000F00
#define CERB_ANIM_FEAST_EAT         0x0E001F00
#define CERB_ANIM_DMG_HIT           0x11000700
#define CERB_ANIM_DMG_SLIDE_BASE    0x12000000
#define CERB_ANIM_LUNGE_JUMP        0x14000700
#define CERB_ANIM_LUNGE_LAND        0x15000F00
#define CERB_ANIM_BOUNCE_RECOIL     0x16000F00
#define CERB_ANIM_FLIP_RECOVER      0x160F0300
#define CERB_ANIM_MAUL_BITE         0x17001F00
#define CERB_ANIM_MAUL_FINISH_A     0x18001F00
#define CERB_ANIM_MAUL_FINISH_B     0x19001F00

/* Event, status, system, actor, and part flags */
#define CERB_EVENT_FLG_PAUSE        0x20000000
#define CERB_BG_SCA_MASK            0x400
#define CERB_SYSFLG_ARRANGE         0x20
#define CERB_SYSFLG_MAUL_CAM        0x04000100
#define CERB_SYSFLG_NO_DAMAGE       0x04000000
#define CERB_STATUS_NPC_PRESENT     0x10000000
#define CERB_PL_STATUS_ALERT        0x20
#define CERB_PL_STATUS_ALERT_CLEAR  0xFFDF
#define CERB_PL_STATUS_CORPSE       0x40
#define CERB_PL_STATUS_ROUSED       0x80
#define CERB_ANIM_SND_STEP_BIT      0x40000
#define CERB_ANIM_SND_FEAST_MASK    0x30000
#define CERB_ANIM_SND_FEAST_GIB     0x20000

#define CERB_BE_FLG_GROUND          0x04000000
#define CERB_BE_FLG_MID             0x08000000
#define CERB_BE_FLG_STAND           0x0C000000
#define CERB_BE_FLG_AIR             0x10000000
#define CERB_BE_FLG_LAUNCH_MASK     0x18000000
#define CERB_BE_FLG_CLEAR_AIR       0xEFFFFFFF
#define CERB_BE_FLG_CLEAR_GROUND    0xFBFFFFFF
#define CERB_BE_FLG_CLEAR_HEIGHT    0xE7FFFFFF
#define CERB_BE_FLG_CLEAR_ALL_H     0xE3FFFFFF
#define CERB_TYPE_CLEAR_LYING       0xDFFF
#define CERB_IK_FLG_HEAD_TRACK      2
#define CERB_IK_FLG_CLEAR_TRACK     0xFD
#define CERB_KNOCKDOWN_TOP_MASK     0xC0
#define CERB_KNOCKDOWN_COMBO_BIT    0x40
#define CERB_KNOCKDOWN_CLEAR_COMBO  0xBF
#define CERB_ACTOR_ID_SHERRY        0xF
#define CERB_PL_BE_GRAPPLED         0xA

#define CERB_PARTNER_DIST_MASK      0x3FFFFFFF
#define CERB_PARTNER_MODE_MASK      0xC0000000
#define CERB_PARTNER_MODE_FORCE     0x40000000

/* Collision, shadow, IK, movement speeds, and distances */
#define CERB_SHADOW_INIT_PACK       0x025804B0
#define CERB_DMG_INIT_VAL           13
#define CERB_COL_CENTER_X           500
#define CERB_COL_HALF_H_DOWN        500
#define CERB_COL_HALF_H_STAND       1000
#define CERB_COL_RAD                600
#define CERB_HEAD_IK_P2             0x20
#define CERB_HEAD_IK_P4             0x180
#define CERB_HEAD_IK_P5             0x80

#define CERB_SPD_TURN_MIN           10
#define CERB_SPD_TURN_THRESH        11
#define CERB_SPD_WALK               30
#define CERB_SPD_COMBO_PUSH         40
#define CERB_SPD_BACKSTEP           50
#define CERB_SPD_LUNGE_PREP         65
#define CERB_SPD_RUN_MAX            240
#define CERB_SPD_LUNGE_AIR          280
#define CERB_ACCEL_RUN              40
#define CERB_DECEL_BACKSTEP         32
#define CERB_DECEL_LAND             64
#define CERB_GRAVITY                40
#define CERB_JUMP_VEL_LAUNCH        140
#define CERB_JUMP_VEL_LUNGE         280
#define CERB_JUMP_VEL_WINDOW        320

#define CERB_TURN_WALK              0x10
#define CERB_TURN_LUNGE_LEAN        0x20
#define CERB_TURN_CIRCLE            0x40
#define CERB_TURN_RUN               0x60
#define CERB_TURN_TAUNT_SPEED       0x7F
#define CERB_TAUNT_ALIGN_MIN        0x780
#define CERB_TAUNT_ALIGN_SPAN       0x101U
#define CERB_TAUNT_EXIT_MASK        0x1B68
#define CERB_FLIP_CHANCE_MASK       0x404
#define CERB_YAW_JITTER_BIAS        0xFF80

#define CERB_DIST_WALK_LUNGE_MIN    601U
#define CERB_DIST_BITE_LOW_HP       700
#define CERB_DIST_BITE_HIGH_HP      1000
#define CERB_DIST_CIRCLE_ARRIVE     1000
#define CERB_DIST_MIDAIR_STOP       1400U
#define CERB_DIST_CORPSE_STOP       2500U
#define CERB_DIST_WALK_CLOSE        3000U
#define CERB_DIST_REST_WALK         3500
#define CERB_DIST_IDLE_ALERT        4000U
#define CERB_DIST_LUNGE_MAX         4000
#define CERB_DIST_REST_RUN          5000
#define CERB_BITE_MAX_HEIGHT        1800

/* Combat timers, gib physics, tints, and rumble */
#define CERB_BITE_DAMAGE            20
#define CERB_LOW_HP_THRESH          21
#define CERB_WALK_SE_TRIG           65
#define CERB_STUCK_FLEE_ADD         300
#define CERB_STUCK_TURN_THRESH      451
#define CERB_STUCK_LOW_HP_LIMIT     600
#define CERB_CIRCLE_UNSTUCK_FRAMES  30
#define CERB_PAUSE_FRAMES           60U
#define CERB_WANDER_PAUSE_FRAMES    90U
#define CERB_BLOOD_POOL_FRAMES      90
#define CERB_MAUL_BLOOD_FRAME_A     98
#define CERB_MAUL_BLOOD_FRAME_B     102
#define CERB_MAUL_PART_IK_P0        0x60
#define CERB_PART_COUNT_U           17U

#define CERB_GIB_PART_FLAGS         0x4A
#define CERB_GIB_VEL_Z              800
#define CERB_GIB_VEL_Y              150
#define CERB_GIB_BOUNCE_VEL         100
#define CERB_GIB_TINT_RGB           0x101040
#define CERB_MAUL_PART_TINT         0x101010
#define CERB_TINT_BURN              0x202020
#define CERB_TINT_ACID              0x3F2F
#define CERB_TINT_SPARK             0x3F203F

#define CERB_RUMBLE_POWER_LOW       50
#define CERB_RUMBLE_POWER_MID       100
#define CERB_RUMBLE_POWER_MAUL      120
#define CERB_RUMBLE_POWER_RAMP      150
#define CERB_RUMBLE_POWER_LUNGE     200
#define CERB_RUMBLE_POWER_MAX       250
#define CERB_RUMBLE_DUR_20          20
#define CERB_RUMBLE_DUR_30          30
#define CERB_RUMBLE_DUR_60          60
#define CERB_RUMBLE_DELAY_30        30
#define CERB_RUMBLE_DELAY_50        50
#define CERB_RUMBLE_DELAY_70        70
#define CERB_RUMBLE_DELAY_85        85
#define CERB_RUMBLE_DELAY_100       100
#define CERB_RUMBLE_DELAY_113       113
#define CERB_RUMBLE_DELAY_121       121

#define CERB_SUB_DATA_WORDS         12
#define CERB_WALK_SE_BOOST          20
#define CERB_RUN_STALL_LIMIT        16
#define CERB_STUCK_ADD_MINOR        10
#define CERB_STUCK_ADD_LUNGE        20
#define CERB_CIRCLE_STALL_LIMIT     16
#define CERB_ANIM_ID_FEAST_INIT     11
#define CERB_ANIM_ID_LEAN_L         12
#define CERB_ANIM_ID_LEAN_R         13
#define CERB_ANIM_BLEND_NORM_U      15U
#define CERB_SFX_LAND_THUD          10
#define CERB_SFX_WHIMPER            11
#define CERB_LAND_ANIM_END_FRM      17
#define CERB_LAND_ANIM_END_FRM_U    17U
#define CERB_BARK_FX_BURST_CNT      32
#define CERB_BACKSTEP_DECEL_END_FRM 15
#define CERB_MAUL_SE_COUNT          12
#define CERB_MAUL_BLOOD_BURST_CNT   18
#define CERB_DMG_FX_BURST_CNT       18
#define CERB_SPARK_FX_BURST_CNT     20
#define CERB_STATE_CORPSE_FEED      11
#define CERB_STATE_FLEE             12
#define CERB_STATE_TAUNT_CIRCLE     13
#define CERB_STATE_FENCE_EXIT       15
#define CERB_DECEL_SLIDE            10
#define CERB_GIB_GRAVITY            10
#define CERB_FX_BURN_B              10
#define CERB_FX_SPARK_A             11
#define CERB_FX_SPARK_B             12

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
    F5_PTR_CELL(CerberusInitPart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(void) target_actor;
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
    F5_PTR_CELL(void) rdt_em_ptr;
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
    F5_PTR_CELL(s16) floor_data;
} CerberusRoomFloorData;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(CerberusRoomFloorData) rdt_hdr;
    u8 pad18280[0x1ABC];
    F5_PTR_CELL(CerberusRunTarget) partner_ptr;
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
    F5_PTR_CELL(CerberusLungeTarget) partner_ptr;
} CerberusLungeGameState;
typedef struct {
    u8 pad0[0x19D3C];
    F5_PTR_CELL(void) partner_ptr;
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
    F5_PTR_CELL(CerberusBitePart) parts;
    u8 pad238[0x18];
    F5_PTR_CELL(void) target_actor;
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
    F5_PTR_CELL(CerberusBitePart) parts;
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
    F5_PTR_CELL(void) partner_ptr;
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
    F5_PTR_CELL(s32) anim_snd_flags;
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
    F5_PTR_CELL(CerberusKnockdownActor) partner_ptr;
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
    F5_PTR_CELL(CerberusShadowSlot) shadow_slot;
    u8 pad20C[0xA8];
    CerberusShadowSub sub;
} CerberusShadowActor;
typedef struct {
    u8 pad0[0x19D3C];
    F5_PTR_CELL(void) partner_ptr;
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
    F5_PTR_CELL(CerberusIdlePart) parts;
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
    F5_PTR_CELL(CerberusIdleActor) partner_ptr;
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
    F5_PTR_CELL(u8) parts;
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
    F5_PTR_CELL(s32) anim_snd_flags;
    u8 pad_218[0x1C];
    F5_PTR_CELL(CerberusBodyPart) parts;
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
    F5_PTR_CELL(CerberusWork) partner_ptr;
} CerberusFxGameState;
typedef struct {
    u8 pad[0x19D3C];
    F5_PTR_CELL(CerberusWork) partner_ptr;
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
    F5_PTR_CELL(CerberusWork) partner_ptr;
} CerberusEndGameState;

typedef void (*k_cerberus_main_state_tbl_PcFn)(CerberusMainActor *, s32, s32);
extern F5_FPTR_CELL(k_cerberus_main_state_tbl_PcFn) k_cerberus_main_state_tbl[];
extern u16 k_cerberus_hp_normal_tbl[];
extern u16 k_cerberus_hp_easy_tbl[];
extern u8 k_cerberus_init_ai_state_tbl[];
typedef s32 (*CerberusStateFn)();
typedef s32 (*CerberusSubstateFn)(void *, s32, s32);
extern F5_FPTR_CELL(CerberusStateFn) k_cerberus_ai_state_tbl[];
extern u8 k_cerberus_wander_delay_tbl[];
extern CerberusWalkOffset k_cerberus_walk_offset_tbl[];
extern F5_FPTR_CELL(CerberusSubstateFn) k_cerberus_run_substate_tbl[];
extern u16 k_cerberus_run_dist_tbl[];
extern u8 k_cerberus_circle_delay_tbl[];
extern F5_FPTR_CELL(CerberusStateFn) k_cerberus_lunge_substate_tbl[];
extern F5_FPTR_CELL(CerberusStateFn) k_cerberus_rest_substate_tbl[];
extern u8 k_cerberus_rest_delay_tbl[];
extern u8 k_cerberus_maul_pl_parts_tbl[];
extern u8 k_cerberus_snarl_anim_tbl[];
extern F5_FPTR_CELL(CerberusStateFn) k_cerberus_win_jump_tbl[];
extern F5_FPTR_CELL(CerberusStateFn) k_cerberus_fence_jump_tbl[];
extern F5_FPTR_CELL(CerberusStateFn) k_cerberus_drop_in_tbl[];
extern F5_FPTR_CELL(CerberusSubstateFn) k_cerberus_damage_weapon_tbl[];
extern F5_FPTR_CELL(CerberusSubstateFn) k_cerberus_damage_std_tbl[];
extern u16 k_cerberus_damage_stun_tbl[];
extern F5_FPTR_CELL(CerberusSubstateFn) k_cerberus_damage_combo_tbl[];
extern F5_FPTR_CELL(CerberusStateFn) k_cerberus_damage_launch_tbl[];
typedef void (*k_cerberus_die_weapon_tbl_PcFn)(void *);
extern F5_FPTR_CELL(k_cerberus_die_weapon_tbl_PcFn) k_cerberus_die_weapon_tbl[];
typedef void (*k_cerberus_die_std_weapon_tbl_PcFn)(void *);
extern F5_FPTR_CELL(k_cerberus_die_std_weapon_tbl_PcFn) k_cerberus_die_std_weapon_tbl[];
typedef void (*k_cerberus_die_std_sub_tbl_PcFn)(void *);
extern F5_FPTR_CELL(k_cerberus_die_std_sub_tbl_PcFn) k_cerberus_die_std_sub_tbl[];
extern F5_FPTR_CELL(CerberusStateFn) k_cerberus_die_midair_tbl[];
extern CerberusSaveHiState g_game_state_save_hi;
extern u8 k_cerberus_gib_part_ids[];
extern F5_FPTR_CELL(CerberusStateFn) k_cerberus_die_blast_tbl[];
extern F5_FPTR_CELL(CerberusStateFn) k_cerberus_die_spark_tbl[];
extern u8 k_cerberus_run_lean_anim_tbl[];
extern s32 k_gte_identity_mtx;
extern CerberusFxDesc k_cerberus_fx_desc_tbl[];

extern void col_resolve_actor_all(CerberusMainActor *);
extern void col_check_actor_bg(CerberusMainActor *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 em_util_find_active_by_type(void *, void *, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void shadow_set_slot_color(CerberusShadowSlot *, s32);
extern void ik_update_head_yaw_only(void *, s16);
extern s32 actor_within_xz_dist(void *, void *, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 partner_ai_apply_damage(CerberusIdleActor *, s32, s32);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s16);
extern u32 actor_rand_u8(void);
extern u8 actor_same_facing_hemi(void *, void *);
extern void actor_set_defeated_flag(void *);
extern void actor_trigger_anim_sfx(void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern u8 blk_path_pick_random_zone(void);
extern s32 blk_path_update_enemy_route(void *, void *, s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern u8 g_game_state[];
extern u8 g_player_actor[];
void cerberus_init_jump_arc(CerberusWork *actor, s16 move_spd, s16 vel_y);
s32 cerberus_update_jump_physics(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
s32 cerberus_update_land_physics(CerberusJumpActor *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_maul_bite(CerberusBiteActor *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_maul_finish(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_feast_eat(CerberusHowlActor *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_taunt_snarl(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_taunt_circle(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_damage_combo_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_damage_combo_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_set_hurtbox_size(CerberusWork *actor, s32 stand_flag);
void cerberus_spawn_body_gibs(CerberusWork *actor);
void cerberus_expand_blood_pool(CerberusShadowActor *actor);
void cerberus_pl_death_mauled(CerberusWork *actor, s32 anim_chunk, s32 anim_delta);
void cerberus_update_shadow(CerberusWork *actor);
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

    if (((CerberusMainGameState *)g_game_state)->event_flg & CERB_EVENT_FLG_PAUSE) {
        return;
    }
    if (actor->invuln_timer & BIT_MASK_7) {
        actor->invuln_timer--;
    }
    if (actor->ai_step_c != 0) {
        actor->ai_step_c--;
    }
    F5_FPTR_GET(k_cerberus_main_state_tbl[actor->routine_0], k_cerberus_main_state_tbl_PcFn)(actor, actor->anim_chunk_ptr, actor->anim_delta_ptr);
    col_resolve_actor_all(actor);
    col_check_actor_bg(actor, CERB_BG_SCA_MASK);
    if ((actor->pos_x == actor->spawn_x && actor->pos_z == actor->spawn_z) || actor->em_flags_hi != INVALID_IDX_U8) {
        actor->ai_step_a++;
    } else {
        actor->ai_step_a = 0;
    }
}

void cerberus_init(CerberusInitActor *actor, s32 anim_chunk, s32 anim_delta) {


    CerberusChaseSub *s2 = &actor->sub_data.fields;
    u32 i;
    u32 r;

    actor->st.w = CERB_RTN_IDLE;
    actor->neck_rot_z = 0;
    actor->neck_rot_y = 0;
    actor->neck_rot_x = 0;
    for (i = 0; i < CERB_SUB_DATA_WORDS; i++) {
        actor->sub_data.words[i] = 0;
    }

    r = actor_rand_u8() & 3;
    actor->hp = ((((CerberusInitGameState *)g_game_state)->sys_flags & CERB_SYSFLG_ARRANGE) ? k_cerberus_hp_easy_tbl[actor_rand_u8() & BIT_MASK_4] : k_cerberus_hp_normal_tbl[actor_rand_u8() & BIT_MASK_4]) + r;

    actor->dmg_type = CERB_DMG_INIT_VAL;
    actor->dmg_zone = CERB_DMG_INIT_VAL;
    actor->dmg_dir = CERB_DMG_INIT_VAL;
    shadow_alloc_slot(actor->shadow_slot, 0, CERB_SHADOW_INIT_PACK, 0, &actor->pos_x);

    actor->ai_mode = 1;
    actor->col_center_x = CERB_COL_CENTER_X;
    actor->col_center_z = 0;
    actor->col_y_min = -CERB_COL_HALF_H_STAND;
    actor->dmg_radius = CERB_COL_RAD;
    actor->col_y_max = CERB_COL_HALF_H_STAND;
    actor->col_half_d = CERB_COL_RAD;
    actor->col_radius_x = CERB_COL_RAD;
    actor->col_radius_z = CERB_COL_RAD;
    actor->shadow_radius = CERB_COL_RAD;
    F5_PTR_SET(actor->target_actor, void, (void *)g_player_actor);
    actor->ik_flg = 0;
    actor->head_part_idx = 2;

    for (i = 2; i < 4; i++) {
        CerberusInitPart *p = &F5_PTR_GET(actor->parts, CerberusInitPart)[i];
        p->ik_param_0 = 0;
        p->ik_param_1 = 0;
        p->ik_param_2 = CERB_HEAD_IK_P2;
        p->ik_param_3 = 0;
        p->ik_param_4 = CERB_HEAD_IK_P4;
        p->ik_param_5 = CERB_HEAD_IK_P5;
    }

    actor->move_spd = 0;
    actor->vel_y = 0;
    actor->vel_z = 0;
    actor->st.b.routine_1 = k_cerberus_init_ai_state_tbl[actor->type_flags & BIT_MASK_7];

    switch (actor->type_flags) {
    case CERB_SPAWN_IDLE_A:
    case CERB_SPAWN_IDLE_B:
    case CERB_SPAWN_IDLE_C:
        actor->anim_state = ((actor_rand_u8() & BIT_MASK_6) << 16) + CERB_ANIM_WALK;
        actor->be_flg |= CERB_BE_FLG_STAND;
        break;
    case CERB_SPAWN_RUN_A:
    case CERB_SPAWN_RUN_B:
        actor->anim_state = ((actor_rand_u8() & BIT_MASK_4) << 16) + CERB_ANIM_RUN;
        actor->be_flg |= CERB_BE_FLG_STAND;
        break;
    case CERB_SPAWN_LYING_WAIT:
        actor->anim_state = CERB_ANIM_LYING;
        actor->be_flg |= CERB_BE_FLG_GROUND;
        break;
    case CERB_SPAWN_FEAST:
        actor->anim_state = ((actor_rand_u8() & BIT_MASK_5) << 16) + CERB_ANIM_FEAST_INIT;
        actor->se_flg = (actor_rand_u8() & 3) + 1;
        actor->ik_flg &= ~CERB_IK_FLG_HEAD_TRACK;
        s2->no_howl_flag = 1;
        actor->st.b.routine_3 = 1;
    case CERB_SPAWN_REST:
        actor->anim_state = CERB_ANIM_IDLE_NORM;
        s2->no_howl_flag = 1;
        actor->be_flg |= CERB_BE_FLG_MID;
        break;
    case CERB_SPAWN_PATROL:
        actor->anim_state = ((actor_rand_u8() & BIT_MASK_6) << 16) + CERB_ANIM_WALK;
        s2->patrol_flag = 1;
        actor->be_flg |= CERB_BE_FLG_STAND;
        break;
    default:
        actor->be_flg |= CERB_BE_FLG_STAND;
        break;
    }

    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
    F5_PTR_SET(((CerberusInitGameState *)g_game_state)->rdt_em_ptr, void, (void *)cerberus_pl_death_mauled);
}

void cerberus_ai_dispatch(CerberusWork *actor) {

    F5_FPTR_GET(k_cerberus_ai_state_tbl[actor->state.parts.r1], CerberusStateFn)();
    if (*F5_PTR_GET(actor->anim_snd_flags, s32) & CERB_ANIM_SND_STEP_BIT) {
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
        actor->move_spd.s = CERB_SPD_WALK;
        actor->state.parts.r2 = 1U;
        actor->vel_z = 0;
        actor->ik_flg = (u8) (actor->ik_flg | CERB_IK_FLG_HEAD_TRACK);
        actor->be_flg = (s32) ((actor->be_flg & CERB_BE_FLG_CLEAR_AIR) | CERB_BE_FLG_GROUND);
        sub->air_flag = 0;
        sub->no_howl_flag = 0;
        actor->invuln_timer = (u8) (actor->invuln_timer & BIT_MASK_7);
        break;
    case CERB_WANDER_WALK:
        actor_apply_local_vel_xz(actor, 0);
        if (actor->col_flags & 1) {
            { s32 r = actor_rand_u8(); u8 v = 3; if (!(r & BIT_MASK_5)) v = 2; actor->state.parts.r2 = v; }
            actor->sub.zone = blk_path_pick_random_zone();
            if (actor->state.parts.r2 == 2) {
                actor->aux_counter.u = CERB_WANDER_PAUSE_FRAMES;
                actor->anim_state.word = CERB_ANIM_IDLE_NORM;
            }
        }
        break;
    case CERB_WANDER_PAUSE:
        next_counter = actor->aux_counter.u - 1;
        actor->aux_counter.u = next_counter;
        if ((next_counter << 16) == 0) {
            actor->state.parts.r2 = 3U;
            actor->anim_state.word = CERB_ANIM_WALK;
        }
        break;
    case CERB_WANDER_TURN_ZONE:
        route_reached = blk_path_update_enemy_route(actor, 0, actor->sub.zone, 1) & BYTE_MASK;
        actor_turn_toward_xz(actor, actor->dest_x, actor->dest_z, CERB_TURN_WALK);
        actor_apply_local_vel_xz(actor, 0);
        if (!(actor->col_flags & 1)) {
            actor->state.parts.r2 = 1U;
        }
        break;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
    cerberus_update_shadow(actor);
    if ((sub->fx_burst_cnt == 0) && !(actor_rand_u8() & BIT_MASK_6)) {
        sub->fx_burst_cnt = k_cerberus_wander_delay_tbl[actor_rand_u8() & 7];
    }
    cerberus_spawn_fx((CerberusFxActor *)actor, 4, 6);
    return route_reached;
}

void cerberus_state_idle(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    s32 route_reached;

    route_reached = cerberus_wander_step(actor, anim_chunk, anim_delta);
    if (((CerberusThinkGameState *)g_game_state)->pl_floor_no == actor->floor_no) {
        if ((actor->target_dist < CERB_DIST_IDLE_ALERT) || (route_reached == 1) || (((CerberusThinkGameState *)g_game_state)->pl_status_flg & CERB_PL_STATUS_ALERT)) {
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
        actor->move_spd = CERB_SPD_WALK;
        actor->vel_z = 0;
        actor->se_flg = 0;
        actor->air_flag = 0;
        actor->howl_flag = 0;
        actor->ik_flg &= CERB_IK_FLG_CLEAR_TRACK;
        actor->invuln_timer &= BIT_MASK_7;
        actor->be_flg = (actor->be_flg & CERB_BE_FLG_CLEAR_AIR) | CERB_BE_FLG_GROUND;
        actor->walk_ofs_x = k_cerberus_walk_offset_tbl[actor_rand_u8() & 7].offset_val;
        actor->walk_ofs_z = k_cerberus_walk_offset_tbl[actor_rand_u8() & 7].offset_val;
    }
    tgt = (CerberusWalkTarget *)cerberus_select_target((CerberusWork *)actor);
    goal_pos[0] = tgt->pos_x + actor->walk_ofs_x;
    goal_pos[1] = tgt->pos_y;
    goal_pos[2] = tgt->pos_z + actor->walk_ofs_z;
    blk_path_update_enemy_route(actor, goal_pos, 0, 0);
    actor->cdir_y += actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, CERB_TURN_WALK);
    actor_apply_local_vel_xz(actor, 0);
    if (actor->target_dist < CERB_DIST_WALK_CLOSE) {
        actor->se_flg++;
        if (((CerberusWalkGameState *)g_game_state)->hud_flg & 4) {
            actor->se_flg += CERB_WALK_SE_BOOST;
        }
        if (actor_is_outside_yaw_cone(&actor->pos_x, &tgt->pos_x, actor->cdir_y, ANGLE_11_25) == 0 && actor->target_dist >= CERB_DIST_WALK_LUNGE_MIN) {
            actor->routine_1 = 3;
            actor->state.half = 0;
        }
    } else {
        if (actor->se_flg != 0) {
            actor->se_flg--;
        }
        if (actor_is_outside_yaw_cone(&actor->pos_x, &tgt->pos_x, actor->cdir_y, ANGLE_11_25) == 0 && (((CerberusWalkGameState *)g_game_state)->hud_flg & 4)) {
            actor->se_flg += CERB_WALK_SE_BOOST;
        }
    }
    if (actor->se_flg >= CERB_WALK_SE_TRIG || (((CerberusWalkGameState *)g_game_state)->hud_flg & 1) || (((CerberusWalkGameState *)g_game_state)->pl_status_flg & CERB_PL_STATUS_ALERT)) {
        actor->routine_1 = 2;
        actor->state.half = 0;
        actor->se_flg = 0;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
    cerberus_update_shadow((CerberusWork *)actor);
    if (actor->status_bits == 0) {
        if (!(actor_rand_u8() & BIT_MASK_6)) {
            actor->status_bits = k_cerberus_wander_delay_tbl[actor_rand_u8() & 7];
        }
    }
    cerberus_spawn_fx((CerberusFxActor *)actor, 4, 6);
    cerberus_check_zone_change((CerberusWork *)actor);
    cerberus_check_corpse_alert((CerberusWork *)actor);
}

void cerberus_state_run_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    F5_FPTR_GET(k_cerberus_run_substate_tbl[actor->state.parts.r2], CerberusSubstateFn)(actor, anim_chunk, anim_delta);
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
    cerberus_update_shadow(actor);
    cerberus_check_zone_change(actor);
    cerberus_check_corpse_alert(actor);
}

void cerberus_run_init(CerberusWork *actor) {

    CerberusChaseSub *sub;

    sub = &actor->sub;
    actor->state.sbytes.r2 = 1;
    actor->anim_state.word = CERB_ANIM_RUN;
    sub->jump_active_flag = 0;
    sub->air_flag = 0;
    sub->no_howl_flag = 0;
    actor->invuln_timer = (u8) (actor->invuln_timer & BIT_MASK_7);
    actor->ik_flg = (u8) (actor->ik_flg & CERB_IK_FLG_CLEAR_TRACK);
    actor->be_flg = (s32) ((actor->be_flg & CERB_BE_FLG_CLEAR_AIR) | CERB_BE_FLG_STAND);
    sub->turn_rate.u = CERB_TURN_RUN;
    if (em_util_find_active_by_type(actor, NULL, EM_ID_CERBERUS, 0) != 0) {
        sub->turn_rate.u = k_cerberus_run_dist_tbl[actor_rand_u8() & 7];
    }
    if (sub->patrol_flag != 0) {
        actor->state.halves.lo = CERB_SUB_3;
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

    cerberus_accel_speed(actor, CERB_ACCEL_RUN, CERB_SPD_RUN_MAX);
    turn_step = 0;
    if (p->bypass_timer == 0) {
        target = (CerberusTargetActor *)cerberus_select_target(actor);
        blk_path_update_enemy_route(actor, target->pos_block, 0, 0);
        turn_step = actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, p->turn_rate.s);
        if (p->stall_count >= CERB_RUN_STALL_LIMIT && turn_step == 0) {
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
            p->stuck_timer.u += CERB_STUCK_ADD_MINOR;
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
    if (p->stuck_timer.s >= CERB_STUCK_TURN_THRESH) {
        if (target->hp >= CERB_LOW_HP_THRESH) {
            p->stuck_timer.u = 0;
        }
        p->turn_flag = 1;
    }
    if (p->turn_flag != 0) {
        p->turn_flag = 0;
        actor->state.halves.lo = CERB_SUB_2;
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
    turn_step = actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, CERB_TURN_RUN);
    actor_apply_local_vel_xz(actor, -actor->ai_timer.s);
    cerberus_set_run_lean_anim(actor, turn_step);
    if (actor->state.parts.r3 == 1) {
        cerberus_decel_speed(actor, 6, CERB_SPD_TURN_MIN);
        if (actor->move_spd.s < CERB_SPD_TURN_THRESH) {
            actor->state.parts.r3 = (u8) (actor->state.parts.r3 + 1);
        }
    } else {
        cerberus_accel_speed(actor, 6, CERB_SPD_RUN_MAX);
    }
    next_yaw_accum = (u16) actor->ai_timer.s + turn_step;
    abs_yaw_accum = next_yaw_accum;
    actor->cdir_y.u = (u16) (actor->cdir_y.u + turn_step);
    actor->ai_timer.s = next_yaw_accum;
    if (abs_yaw_accum < 0) {
        abs_yaw_accum = -abs_yaw_accum;
    }
    if ((abs_yaw_accum >= ANGLE_180) || !(turn_step & HALFWORD_MASK)) {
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
        tgt = F5_PTR_GET(((CerberusRunGameState *)g_game_state)->partner_ptr, CerberusRunTarget);
    } else {
        tgt = ((CerberusRunTarget *)g_player_actor);
    }
    if (sub->stall_count != 0) {
        sub->stall_count--;
    }
    cerberus_accel_speed((CerberusWork *)actor, CERB_ACCEL_RUN, CERB_SPD_RUN_MAX);
    res = blk_path_update_enemy_route(actor, 0, sub->zone, 1) & BYTE_MASK;
    turn = actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, CERB_TURN_CIRCLE);
    turn2 = actor_calc_turn_step_xz(actor, tgt->pos_x, tgt->pos_y, ANGLE_11_25);
    if (actor->aux_counter != 0) {
        turn = actor->se_flg;
        actor->aux_counter--;
    } else if (actor->ai_step_a >= CERB_CIRCLE_STALL_LIMIT) {
        actor->aux_counter = CERB_CIRCLE_UNSTUCK_FRAMES;
        if (turn != 0) {
            actor->se_flg = -turn;
        } else {
            actor->se_flg = -(turn2 >> 1);
        }
    }
    actor->cdir_y += turn;
    actor_apply_local_vel_xz(actor, 0);
    cerberus_set_run_lean_anim((CerberusWork *)actor, turn);
    if (actor->state.b.routine_3 == 0 ||
        (res == 1 && (dx = actor->pos_x - actor->dest_x, dz = actor->pos_z - actor->dest_z,
                      gte_sqrt_u32(dx * dx + dz * dz) < CERB_DIST_CIRCLE_ARRIVE))) {
        actor->state.b.routine_3 = 1;
        res = sub->zone;
        sub->zone = blk_path_pick_random_zone();
        if (res == sub->zone) {
            sub->zone = res + 1;
        }
        sub->zone = (s32)sub->zone % *F5_PTR_GET(F5_PTR_GET(((CerberusRunGameState *)g_game_state)->rdt_hdr, CerberusRoomFloorData)->floor_data, s16);
    }
    if (sub->stall_count == 0 && (cerberus_check_lunge_range((CerberusWork *)actor) != 0 || turn2 == 0)) {
        actor->routine_1 = 3;
        actor->state.half = 0;
        sub->stall_count = k_cerberus_circle_delay_tbl[actor_rand_u8() & 7] + CERB_CIRCLE_UNSTUCK_FRAMES;
    }
}

void cerberus_state_lunge_dispatch(CerberusWork *actor) {

    F5_FPTR_GET(k_cerberus_lunge_substate_tbl[actor->state.parts.r2], CerberusStateFn)();
    cerberus_update_shadow(actor);
    cerberus_spawn_fx((CerberusFxActor *)actor, 4, 0);
}

void cerberus_lunge_prep(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    if (actor->state.parts.r3 == 0) {
        actor->state.parts.r3 = 1;
        cerberus_init_jump_arc(actor, CERB_SPD_LUNGE_PREP, -CERB_JUMP_VEL_LUNGE);
        actor->ik_flg |= CERB_IK_FLG_HEAD_TRACK;
        if (actor->anim_state.bytes.anim_id == CERB_ANIM_ID_LEAN_L) {
            actor->cdir_y.u -= CERB_TURN_LUNGE_LEAN;
        } else if (actor->anim_state.bytes.anim_id == CERB_ANIM_ID_LEAN_R) {
            actor->cdir_y.u += CERB_TURN_LUNGE_LEAN;
        }
    }
    actor_apply_local_vel_xz(actor, 0);
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_FAST);
    if (--actor->ai_timer.s == 0) {
        actor->state.halves.lo = CERB_SUB_1;
        actor->move_spd.s = CERB_SPD_LUNGE_AIR;
        actor->sub.air_flag = 1;
        actor->sub.lunge_air_flag = 1;
        actor->be_flg = (actor->be_flg | CERB_BE_FLG_AIR) & CERB_BE_FLG_CLEAR_GROUND;
        sndmgr_queue_actor_sfx(3, actor);
        ((CerberusJumpGameState *)g_game_state)->pl_status_flg |= CERB_PL_STATUS_ALERT;
    }
}

void cerberus_init_jump_arc(CerberusWork *actor, s16 move_spd, s16 vel_y) {
    actor->ai_timer.s = 8;
    actor->move_spd.s = move_spd;
    actor->vel_y.s = vel_y;
    actor->anim_state.word = CERB_ANIM_LUNGE_JUMP;
    actor->sub.bite_hit_state = 0;
    actor->sub.fx_burst_cnt = 0;
    actor->be_flg = (s32) ((actor->be_flg & CERB_BE_FLG_CLEAR_AIR) | CERB_BE_FLG_GROUND);
}

void cerberus_lunge_air(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 jump_status;
    CerberusChaseSub *sub;

    sub = &actor->sub;
    jump_status = cerberus_update_jump_physics(actor, anim_chunk, anim_delta);
    if (jump_status > 0) {
        pad_rumble_add_small(5, 0);
        pad_rumble_add_large(5, CERB_RUMBLE_POWER_LUNGE, 0);
        return;
    }
    if (jump_status < 0) {
        if (sub->bite_hit_state == 2) {
            actor->state.sbytes.r1 = 7;
            actor->state.halves.lo = 0;
            return;
        }
        actor->state.halves.lo = CERB_SUB_2;
        actor->anim_state.word = CERB_ANIM_LUNGE_LAND;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
        sub->lunge_air_flag = 0;
        sub->stuck_timer.u = (u16) (sub->stuck_timer.u + CERB_STUCK_ADD_LUNGE);
    }
}

s32 cerberus_update_jump_physics(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    s32 jump_status;

    actor_apply_local_vel_yz(actor, 0, 0);
    actor->vel_y.u = (u16) (actor->vel_y.u + CERB_GRAVITY);
    jump_status = cerberus_check_bite_targets((CerberusAuxActor *)actor) == 1;
    if (((s16) actor->vel_y.u >= 0) && (jump_status == 0)) {
        jump_status = -1;
    } else if (actor->anim_state.bytes.anim_frame != 0) {
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_FAST);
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
        actor->vel_y += CERB_GRAVITY;
        if (actor->pos_y >= actor->ground_y) {
            actor->routine_3 = 1;
            actor->air_flag = 0;
            actor->pos_y = actor->ground_y;
            actor->be_flg = (actor->be_flg & ~CERB_BE_FLG_AIR) | CERB_BE_FLG_GROUND;
            sndmgr_queue_actor_sfx(CERB_SFX_LAND_THUD, actor);
        }
        if (actor->anim_frame != 8) {
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
            return 0;
        }
    } else {
        actor_apply_local_vel_xz(actor, 0);
        cerberus_decel_speed((CerberusWork *)actor, CERB_DECEL_LAND, CERB_SPD_RUN_MAX);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL)) {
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
        actor->anim_state.w = CERB_ANIM_BOUNCE_RECOIL;
        actor->ai_timer = 0;
        actor->move_spd >>= 2;
        sub->sub_flag_6 = 0;
        sub->sub_flag_7 = 4;
    case CERB_BOUNCE_AIR:
        actor_apply_local_vel_yz(actor, ANGLE_180, 0);
        actor->vel_y += CERB_GRAVITY;
        if (actor->pos_y >= actor->ground_y) {
            actor->routine_2.b.routine_3 = 2;
            actor->sub_data.air_flag = 0;
            actor->pos_y = actor->ground_y;
            actor->be_flg = (actor->be_flg & ~CERB_BE_FLG_AIR) | CERB_BE_FLG_GROUND;
            sndmgr_queue_actor_sfx(CERB_SFX_LAND_THUD, actor);
        }
        if (actor->anim_state.b.b1 < CERB_LAND_ANIM_END_FRM) {
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
        } else {
            actor->move_spd = 0;
        }
        break;
    case CERB_BOUNCE_LAND:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL) != 0) {
            actor->routine_1 = 2;
            actor->routine_2.h = 0;
            sub->bypass_timer = k_cerberus_wander_delay_tbl[actor_rand_u8() & 7];
        }
        break;
    }
    if (actor->ai_timer < ANGLE_180) {
        actor->cdir_y += ANGLE_11_25;
        actor->ai_timer += ANGLE_11_25;
    }
}

void cerberus_state_rest_dispatch(CerberusWork *actor) {
    F5_FPTR_GET(k_cerberus_rest_substate_tbl[actor->state.parts.r2], CerberusStateFn)();
}

void cerberus_rest_wait(CerberusLungeTarget *actor, s32 anim_chunk, s32 anim_delta) {

    CerberusLungeTarget *p;
    u32 dist;

    if (actor->death_flag != 0) {
        p = F5_PTR_GET(((CerberusLungeGameState *)g_game_state)->partner_ptr, CerberusLungeTarget);
    } else {
        p = ((CerberusLungeTarget *)g_player_actor);
    }
    dist = CERB_DIST_REST_WALK;
    if ((p->routine.word & CERB_ROUTINE_HI_MASK) == CERB_RTN_RUN) {
        dist = CERB_DIST_REST_RUN;
    }
    if (actor->target_dist <= dist) {
        actor->routine.bytes.r2 = 2;
        actor->anim_state = CERB_ANIM_STANDUP_REST;
    } else if ((((CerberusLungeGameState *)g_game_state)->hud_flg & 1) || (((CerberusLungeGameState *)g_game_state)->pl_status_flg & CERB_PL_STATUS_ALERT)) {
        if (!(((CerberusLungeGameState *)g_game_state)->pl_status_flg & CERB_PL_STATUS_ROUSED)) {
            actor->routine.bytes.r2 = 2;
            actor->anim_state = CERB_ANIM_STANDUP_REST;
            ((CerberusLungeGameState *)g_game_state)->pl_status_flg |= CERB_PL_STATUS_ROUSED;
        } else {
            actor->ai_timer = k_cerberus_circle_delay_tbl[actor_rand_u8() & 7];
            actor->routine.bytes.r2 = 1;
        }
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
}

s32 cerberus_rest_alert(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u16 next_timer;

    next_timer = actor->ai_timer.u - 1;
    actor->ai_timer.u = next_timer;
    if ((next_timer << 16) == 0) {
        actor->state.sbytes.r2 = 2;
        actor->anim_state.word = CERB_ANIM_STANDUP_REST;
    }
    return skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
}

void cerberus_rest_standup(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL) != 0) {
        actor->state.halves.lo = CERB_SUB_3;
        actor->be_flg = (s32) (actor->be_flg | CERB_BE_FLG_MID);
        actor->type_flags = (u16) (actor->type_flags & CERB_TYPE_CLEAR_LYING);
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
        actor->anim_state.word = CERB_ANIM_IDLE_SLOW;
        actor->ai_timer.u = r;
    }
    next_timer = actor->ai_timer.u - 1;
    actor->ai_timer.u = next_timer;
    if ((next_timer << 16) == 0) {
        actor->anim_state.word = CERB_ANIM_WALK;
        actor->state.sbytes.r1 = 1;
        actor->state.halves.lo = 0;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_SLOW);
    cerberus_update_shadow(actor);
}

void cerberus_state_bark(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u8 anim_id;

    if (actor->state.parts.r2 == 0) {
        actor->state.parts.r2 = 1U;
        actor->anim_state.word = CERB_ANIM_BARK;
        actor->sub.fx_burst_cnt = CERB_BARK_FX_BURST_CNT;
        actor->ik_flg = (u8) (actor->ik_flg & CERB_IK_FLG_CLEAR_TRACK);
    }
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_RAPID) != 0) {
        anim_id = actor->anim_state.bytes.anim_id;
        if (anim_id != 4) {
            actor->anim_state.word = (s32) (((anim_id + 1) << 24) + CERB_ANIM_FLAGS_RAPID);
            if (actor->anim_state.bytes.anim_id == 4) {
                sndmgr_queue_actor_sfx(4, actor);
            }
        } else {
            actor->state.word = CERB_RTN_RUN;
        }
    }
    cerberus_update_shadow(actor);
    cerberus_spawn_fx((CerberusFxActor *)actor, 4, 6);
}

void cerberus_state_backstep(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    CerberusWork *target;
    u8 tmp;

    if (actor->sub.target_partner_flag != 0) {
        target = (CerberusWork *)F5_PTR_GET(((CerberusBitePtrGameState *)g_game_state)->partner_ptr, void);
    } else {
        target = (CerberusWork *)g_player_actor;
    }
    if (actor->state.parts.r2 == 0) {
        actor->state.parts.r2 = 1;
        actor->move_spd.s = CERB_SPD_BACKSTEP;
        actor->anim_state.word = CERB_ANIM_BACKSTEP;
        actor->ik_flg &= ~CERB_IK_FLG_HEAD_TRACK;
    }
    tmp = actor->anim_state.bytes.anim_frame;
    if (tmp < CERB_BACKSTEP_DECEL_END_FRM) {
        if (tmp >= 8) {
            cerberus_decel_speed(actor, CERB_DECEL_BACKSTEP, CERB_SPD_WALK);
        }
        actor_apply_local_vel_xz(actor, ANGLE_180);
        actor_turn_toward_xz(actor, target->pos_x, target->pos_z, CERB_TURN_CIRCLE);
    }
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_RAPID) != 0) {
        actor->state.word = CERB_RTN_RUN;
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
        actor->se_flg = CERB_MAUL_SE_COUNT;
        actor->anim_state = CERB_ANIM_MAUL_BITE;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_SLOW);
        sub->sub_flag_7 = 0;
        F5_PTR_SET(pl->target_actor, void, actor);
        actor_sync_grapple_origin(pl, anim_chunk, anim_delta, 0);
        pl->grapple_data_a = actor->grapple_data_a;
        pl->grapple_data_b = actor->grapple_data_b;
        pl->invuln_timer |= S8_SIGN_BIT;
        pl->cdir_y = actor->cdir_y + ANGLE_180;
        pl->routine_word = CERB_PL_RTN_GRAPPLED;
        pad_rumble_add_ramp(CERB_RUMBLE_DUR_30, CERB_RUMBLE_POWER_LOW, CERB_RUMBLE_POWER_RAMP, 0);
        pad_rumble_add_large(8, CERB_RUMBLE_POWER_MAX, CERB_RUMBLE_DELAY_30);
        pad_rumble_add_small(5, CERB_RUMBLE_DELAY_50);
        pad_rumble_add_large(CERB_RUMBLE_DUR_60, CERB_RUMBLE_POWER_MAUL, CERB_RUMBLE_DELAY_50);
        pad_rumble_add_small(5, CERB_RUMBLE_DELAY_70);
        pad_rumble_add_small(5, CERB_RUMBLE_DELAY_85);
        pad_rumble_add_small(CERB_RUMBLE_DUR_20, CERB_RUMBLE_DELAY_100);
        pad_rumble_add_ramp(8, CERB_RUMBLE_POWER_MID, CERB_RUMBLE_POWER_MAX, CERB_RUMBLE_DELAY_113);
        pad_rumble_add_ramp(CERB_RUMBLE_DUR_60, CERB_RUMBLE_POWER_MAX, 0, CERB_RUMBLE_DELAY_121);
    } else {
        actor_sync_grapple_origin(pl, anim_chunk, anim_delta, 0);
        actor_apply_grapple_offset(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_SLOW) != 0) {
            ((CerberusBiteAltActor *)actor)->routine_23 = CERB_SUB_1;
            actor->anim_state = CERB_ANIM_MAUL_FINISH_A;
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_SLOW);
            ((CerberusBiteAltActor *)actor)->status_bits = 0;
            return;
        }
        if (((CerberusBiteAltActor *)actor)->anim_frame == CERB_MAUL_BLOOD_FRAME_A) {
            sub->sub_flag_7 = CERB_MAUL_BLOOD_BURST_CNT;
            p = &F5_PTR_GET(actor->parts, CerberusBitePart)[4];
            p->flags |= S8_SIGN_BIT;
            p->ik_param_0 = CERB_MAUL_PART_IK_P0;
            p->ik_param_2 = CERB_MAUL_PART_TINT;
        }
        if (((CerberusBiteAltActor *)actor)->anim_frame == CERB_MAUL_BLOOD_FRAME_B) {
            for (i = 0; i < 4; i++) {
                p = &F5_PTR_GET(((CerberusBiteGameState *)g_game_state)->s18000.pl.parts, CerberusBitePart)[k_cerberus_maul_pl_parts_tbl[i]];
                p->ik_param_0 = CERB_MAUL_PART_IK_P0;
                p->ik_param_2 = CERB_MAUL_PART_TINT;
                p->flags |= S8_SIGN_BIT;
            }
        }
    }
    if (actor->se_flg == 0 || (pl->actor_id & 1)) {
        if (sub->ground_flag == 0) {
            sub->ground_flag = 1;
            ((CerberusBiteGameState *)g_game_state)->s18000.sys_flags |= CERB_SYSFLG_MAUL_CAM;
            ((CerberusBiteGameState *)g_game_state)->s18000.pl_status_flg |= CERB_PL_STATUS_CORPSE;
        }
        actor_apply_local_vel_yz(actor, 0, 0);
        actor->vel_y += CERB_GRAVITY;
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
    cerberus_spawn_fx((CerberusFxActor *)actor, 4, 0);
    cerberus_spawn_fx((CerberusFxActor *)actor, 8, 4);
    cerberus_spawn_fx((CerberusFxActor *)actor, 8, 4);
    actor_trigger_anim_sfx(actor);
}

void cerberus_maul_finish(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 anim_done;
    u16 next_timer;

    if (actor->state.parts.r3 == 0) {
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        anim_done = skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_SLOW);
        actor_apply_local_vel_xz(actor, 0);
        if (anim_done != 0) {
            actor->state.parts.r3 = 1U;
            actor->ai_timer.u = 2U;
            actor->anim_state.word = CERB_ANIM_MAUL_FINISH_B;
            actor_extract_anim_root_delta(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_SLOW);
        }
    } else {
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_SLOW) != 0) {
            next_timer = actor->ai_timer.u - 1;
            actor->ai_timer.u = next_timer;
            if ((next_timer << 16) == 0) {
                actor->state.sbytes.r1 = CERB_STATE_FLEE;
                actor->state.halves.lo = 0;
            }
        }
    }
    actor_trigger_anim_sfx(actor);
}

void cerberus_state_flee(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s16 turn_step;
    u16 next_timer;
    CerberusChaseSub *sub;

    sub = &actor->sub;
    if (actor->state.parts.r2 == 0) {
        actor->state.parts.r2 = 1U;
        actor->sub.zone = blk_path_pick_random_zone();
        actor->ai_timer.u = (u16) (k_cerberus_rest_delay_tbl[actor_rand_u8() & 7] + CERB_CIRCLE_UNSTUCK_FRAMES);
        sub->stuck_timer.u = (u16) (sub->stuck_timer.u + CERB_STUCK_FLEE_ADD);
    }
    cerberus_select_target(actor);
    blk_path_update_enemy_route(actor, 0, actor->sub.zone, 1);
    turn_step = actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, sub->turn_rate.s);
    actor->cdir_y.u = (u16) (actor->cdir_y.u + turn_step);
    actor_apply_local_vel_xz(actor, 0);
    next_timer = actor->ai_timer.u - 1;
    actor->ai_timer.u = next_timer;
    if ((next_timer << 16) == 0) {
        actor->state.sbytes.r1 = 2;
        actor->state.uhalves.lo = 0;
        sub->bypass_timer = 0;
    }
    cerberus_set_run_lean_anim(actor, turn_step);
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
    cerberus_update_shadow(actor);
    cerberus_check_zone_change(actor);
}

void cerberus_state_pause(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u16 next_timer;

    if (actor->state.parts.r2 == 0) {
        actor->state.parts.r2 = 1U;
        actor->ai_timer.u = CERB_PAUSE_FRAMES;
        actor->anim_state.word = CERB_ANIM_IDLE_NORM;
    }
    next_timer = actor->ai_timer.u - 1;
    actor->ai_timer.u = next_timer;
    if ((next_timer << 16) == 0) {
        actor->state.sbytes.r1 = 0;
        actor->state.halves.lo = 0;
        actor->anim_state.word = CERB_ANIM_WALK;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
    cerberus_update_shadow(actor);
}

void cerberus_state_patrol(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    cerberus_wander_step(actor, anim_chunk, anim_delta);
    if ((((CerberusThinkGameState *)g_game_state)->pl_floor_no == actor->floor_no) && (((u32) actor->target_dist < CERB_DIST_IDLE_ALERT) || (((CerberusThinkGameState *)g_game_state)->pl_status_flg & CERB_PL_STATUS_ALERT) || (((CerberusThinkGameState *)g_game_state)->hud_flg & 1))) {
        actor->state.sbytes.r1 = 2;
        actor->state.halves.lo = 0;
    }
}

void cerberus_state_approach_corpse(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    CerberusWork *s0;

    s0 = (CerberusWork *)F5_PTR_GET(((CerberusAlertGameState *)g_game_state)->partner_ptr, void);
    if (!(((CerberusAlertGameState *)g_game_state)->status_flg & CERB_STATUS_NPC_PRESENT) || s0->hp != 0) {
        s0 = (CerberusWork *)g_player_actor;
    }
    switch (actor->state.parts.r2) {
    case CERB_CORPSE_INIT:
        actor->state.parts.r2 = 1;
        actor->move_spd.s = CERB_SPD_WALK;
        actor->vel_z = 0;
        actor->sub.air_flag = 0;
        actor->sub.no_howl_flag = 0;
        actor->ik_flg &= CERB_IK_FLG_CLEAR_TRACK;
        actor->anim_state.word = ((actor_rand_u8() & BIT_MASK_6) << 16) + CERB_ANIM_WALK;
    case CERB_CORPSE_WALK:
        blk_path_update_enemy_route(actor, &s0->pos_x, 0, 0);
        actor_turn_toward_xz(actor, actor->dest_x, actor->dest_z, CERB_TURN_WALK);
        actor_apply_local_vel_xz(actor, 0);
        if ((actor_is_outside_yaw_cone(&actor->pos_x, &s0->pos_x, actor->cdir_y.s, ANGLE_22_5) == 0 && actor->target_dist < CERB_DIST_CORPSE_STOP) || actor->em_flags_hi != INVALID_IDX_U8) {
            actor->state.parts.r2 = 2;
            actor->anim_state.word = CERB_ANIM_IDLE_NORM;
        }
        break;
    case CERB_CORPSE_WAIT:
        break;
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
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
        actor->anim_state = ((actor_rand_u8() & BIT_MASK_6) << 16) + CERB_ANIM_FEAST_EAT;
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_SLOW);
        break;
    case CERB_FEAST_EAT:
        if (((CerberusHowlGameState *)g_game_state)->pl_hp >= 0) {
            dist = CERB_DIST_REST_WALK;
            if ((pl->routine_word & CERB_ROUTINE_HI_MASK) == CERB_RTN_RUN) {
                dist = CERB_DIST_REST_RUN;
            }
            if (actor->target_dist > dist) {
                if (((CerberusHowlGameState *)g_game_state)->hud_flg & 1) {
                    if (!(((CerberusHowlGameState *)g_game_state)->pl_status_flg & CERB_PL_STATUS_ROUSED)) {
                        actor->routine_2.s = CERB_SUB_1;
                        ((CerberusHowlGameState *)g_game_state)->pl_status_flg |= CERB_PL_STATUS_ROUSED;
                    } else {
                        actor->routine_2.b.b1 = 2;
                        actor->ai_timer = k_cerberus_circle_delay_tbl[actor_rand_u8() & 7];
                    }
                }
            } else {
                actor->routine_2.s = CERB_SUB_1;
            }
        }
        break;
    case CERB_FEAST_ALERT_DELAY:
        if (--actor->ai_timer == 0) {
            actor->routine_2.s = CERB_SUB_1;
        }
        break;
    }
    flags = *F5_PTR_GET(actor->anim_snd_flags, s32);
    if (flags & CERB_ANIM_SND_FEAST_MASK) {
        actor->status_bits = 1;
        cerberus_spawn_fx((CerberusFxActor *)actor, 4, 0);
        if ((flags & CERB_ANIM_SND_FEAST_GIB) && !(actor_rand_u8() & 3)) {
            actor->status_bits = 1;
            cerberus_spawn_fx((CerberusFxActor *)actor, 4, (actor_rand_u8() & 1) + 1);
        }
    }
    actor_trigger_anim_sfx(actor);
    actor_extract_anim_root_delta(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_SLOW);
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
        actor->ik_flg = (u8) (actor->ik_flg & CERB_IK_FLG_CLEAR_TRACK);
        actor->anim_state.word = (s32) ((k_cerberus_snarl_anim_tbl[actor_rand_u8() & 7] << 24) + CERB_ANIM_FLAGS_NORM);
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
        actor->se_flg = (u8) ((actor_rand_u8() & 3) + 1);

    case CERB_SNARL_PLAY:
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL) != 0) {
            snarl_left = actor->se_flg - 1;
            actor->se_flg = snarl_left;
            if ((snarl_left << 24) == 0) {
                actor->state.halves.lo = CERB_SUB_1;
            } else {
                actor->anim_state.word = (s32) ((k_cerberus_snarl_anim_tbl[actor_rand_u8() & 7] << 24) + CERB_ANIM_FLAGS_NORM);
            }
        }
        if (actor->anim_state.bytes.anim_id == CERB_ANIM_ID_FEAST_INIT) {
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
        actor->move_spd.s = CERB_SPD_RUN_MAX;
        actor->ai_timer.u = k_cerberus_rest_delay_tbl[actor_rand_u8() & 7];
        {
            s32 r = actor_rand_u8();
            s16 v = -CERB_TURN_TAUNT_SPEED;
            if (r & 1) {
                v = CERB_TURN_TAUNT_SPEED;
            }
            actor->aux_counter.s = v;
        }
        if (actor_rand_u8() & 1) {
            actor->aux_counter.u = (u16) -(s32) actor->aux_counter.u;
        }
        actor->anim_state.word = CERB_ANIM_RUN;

    case CERB_CIRCLE_RUN:
        actor->cdir_y.u += actor->aux_counter.u;
        next_timer = actor->ai_timer.u - 1;
        actor->ai_timer.u = next_timer;
        if ((next_timer << 16) == 0) {
            actor->state.parts.r3 = 2U;
        }
        break;
    case CERB_CIRCLE_ALIGN:
        next_yaw = (actor->cdir_y.u + actor->aux_counter.u) & ANGLE_MASK;
        actor->cdir_y.u = next_yaw;
        if ((u32) (next_yaw - CERB_TAUNT_ALIGN_MIN) < CERB_TAUNT_ALIGN_SPAN) {
            if ((CERB_TAUNT_EXIT_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                actor->state.sbytes.r1 = CERB_STATE_FENCE_EXIT;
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
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
}

void cerberus_state_window_jump_dispatch(CerberusWork *actor) {
    F5_FPTR_GET(k_cerberus_win_jump_tbl[actor->state.parts.r2], CerberusStateFn)();
    cerberus_update_shadow(actor);
}

void cerberus_window_jump_launch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u16 next_timer;
    u8 step;

    step = actor->state.parts.r3;
    switch (step) {
    case CERB_WINJUMP_WAIT:
        actor->sub.air_flag = 0;
        actor->invuln_timer = (u8) (actor->invuln_timer | S8_SIGN_BIT);
        actor->ik_flg = (u8) (actor->ik_flg | CERB_IK_FLG_HEAD_TRACK);
        return;
    case CERB_WINJUMP_INIT:
        actor->state.parts.r3 = 2U;
        cerberus_init_jump_arc(actor, CERB_SPD_LUNGE_PREP, -CERB_JUMP_VEL_WINDOW);
        actor->ik_flg = (u8) (actor->ik_flg & CERB_IK_FLG_CLEAR_TRACK);

    case CERB_WINJUMP_PREP:
        actor_apply_local_vel_xz(actor, 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_FAST);
        next_timer = actor->ai_timer.u - 1;
        actor->ai_timer.u = next_timer;
        if ((next_timer << 16) == 0) {
            actor->state.halves.lo = CERB_SUB_1;
            actor->move_spd.s = CERB_SPD_LUNGE_AIR;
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
        actor->state.halves.lo = CERB_SUB_2;
        actor->anim_state.word = CERB_ANIM_LUNGE_LAND;
        jump_status = skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
    }
    return jump_status;
}

void cerberus_window_jump_land(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {
    if (cerberus_update_land_physics((CerberusJumpActor *)actor, anim_chunk, anim_delta) != 0) {
        actor->state.sbytes.r1 = 2;
        actor->state.halves.lo = 0;
        actor->sub.bypass_timer = 0;
        actor->sub.jump_active_flag = 0;
        actor->invuln_timer = (u8) (actor->invuln_timer & BIT_MASK_7);
    }
}

void cerberus_state_fence_jump_dispatch(CerberusWork *actor) {
    F5_FPTR_GET(k_cerberus_fence_jump_tbl[actor->state.parts.r2], CerberusStateFn)();
    cerberus_update_shadow(actor);
}

void cerberus_fence_jump_air(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    actor->sub.jump_active_flag = 1;
    if (cerberus_update_jump_physics(actor, anim_chunk, anim_delta) < 0) {
        actor->state.halves.lo = CERB_SUB_2;
        actor->anim_state.word = CERB_ANIM_LUNGE_LAND;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
    }
    if (actor->col_flags & 1) {
        actor->state.halves.lo = CERB_SUB_3;
        actor->anim_state.word = CERB_ANIM_BOUNCE_RECOIL;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
        actor->ai_timer.s = 0;
        actor->fence_hit_flag = 1;
        actor->move_spd.u = (u16) -((s32) (actor->move_spd.u << 16) >> 17);
    }
}

void cerberus_fence_jump_land(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {
    if (cerberus_update_land_physics((CerberusJumpActor *)actor, anim_chunk, anim_delta) != 0) {
        actor->state.sbytes.r1 = CERB_STATE_TAUNT_CIRCLE;
        actor->state.halves.lo = CERB_SUB_1;
        actor->invuln_timer = (u8) (actor->invuln_timer & BIT_MASK_7);
    }
}

void cerberus_fence_jump_recoil(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    if (actor->state.parts.r3 == 0) {
        actor_apply_local_vel_yz(actor, ANGLE_180, 0);
        actor->vel_y.u = (u16) (actor->vel_y.u + CERB_GRAVITY);
        if (actor->pos_y >= actor->ground_y) {
            actor->state.parts.r3 = 1U;
            actor->sub.air_flag = 0;
            actor->pos_y = (s32) actor->ground_y;
            actor->be_flg = (s32) ((actor->be_flg & CERB_BE_FLG_CLEAR_AIR) | CERB_BE_FLG_GROUND);
            sndmgr_queue_actor_sfx(CERB_SFX_LAND_THUD, actor);
        }
        if ((u8) actor->anim_state.bytes.anim_frame < CERB_LAND_ANIM_END_FRM_U) {
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL);
        } else {
            actor->move_spd.s = 0;
        }
    } else if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_NORMAL) != 0) {
        actor->state.sbytes.r1 = CERB_STATE_TAUNT_CIRCLE;
        actor->state.halves.lo = CERB_SUB_1;
        actor->invuln_timer = (u8) (actor->invuln_timer & BIT_MASK_7);
    }
    if (actor->ai_timer.s < ANGLE_90) {
        actor->cdir_y.u += ANGLE_22_5;
        actor->ai_timer.s += ANGLE_22_5;
    }
}

void cerberus_state_drop_in_dispatch(CerberusWork *actor) {
    F5_FPTR_GET(k_cerberus_drop_in_tbl[actor->state.parts.r2], CerberusStateFn)();
}

void cerberus_drop_in_launch(CerberusStaggerActor *actor, s32 anim_chunk, s32 anim_delta) {

    u16 next_timer;

    if (!(actor->routine_2.bytes.r3 & BIT_MASK_4)) {
        actor->routine_2.bytes.r3 = 1U;
        cerberus_init_jump_arc((CerberusWork *)actor, CERB_SPD_LUNGE_PREP, -CERB_JUMP_VEL_WINDOW);
        actor->stagger_flag = 0;
        actor->invuln_timer |= S8_SIGN_BIT;
        actor->ik_flg &= CERB_IK_FLG_CLEAR_TRACK;
        actor->be_flg |= BE_FLAG_DAMAGEABLE;
    }
    actor_apply_local_vel_xz(actor, 0);
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_FAST);
    next_timer = actor->ai_timer - 1;
    actor->ai_timer = next_timer;
    if ((next_timer << 16) == 0) {
        actor->routine_2.half = CERB_SUB_1;
        actor->move_spd = CERB_SPD_LUNGE_AIR;
        actor->air_flag = 1;
        sndmgr_queue_actor_sfx(3, actor);
    }
}

void cerberus_drop_in_land(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    if ((actor->pos_y + actor->col_y_min) <= actor->pos_y) {
        actor->be_flg &= ~BE_FLAG_DAMAGEABLE;
    }
    if (cerberus_update_land_physics((CerberusJumpActor *)actor, anim_chunk, anim_delta) != 0) {
        actor->state.sbytes.r1 = 2;
        actor->state.halves.lo = 0;
        actor->sub.bypass_timer = 0;
        actor->sub.jump_active_flag = 0;
        actor->invuln_timer &= BIT_MASK_7;
        actor->floor_no = ((CerberusFloorGameState *)g_game_state)->pl_floor_no;
    }
}

void cerberus_damage_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {
    if (!(actor->sub.status_bits & S8_SIGN_BIT)) {
        F5_FPTR_GET(k_cerberus_damage_weapon_tbl[actor->state.parts.r1 - 1], CerberusSubstateFn)(actor, anim_chunk, anim_delta);
        return;
    }
    cerberus_damage_combo_dispatch(actor, anim_chunk, anim_delta);
}

void cerberus_damage_std_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {
    F5_FPTR_GET(k_cerberus_damage_std_tbl[actor->state.parts.r2], CerberusSubstateFn)(actor, anim_chunk, anim_delta);
}

void cerberus_damage_hit_init(CerberusAttackActor *actor, s32 anim_chunk, s32 anim_delta) {

    CerberusAttackSub *sub = &actor->sub;

    actor->ai_timer = (((CerberusCamGameState *)g_game_state)->pl_cdir_y & ANGLE_MASK) - (actor->cdir_y & ANGLE_MASK);
    actor->ai_timer += k_cerberus_damage_stun_tbl[actor_rand_u8() & 7];
    actor->ik_flg |= CERB_IK_FLG_HEAD_TRACK;
    actor->type_flags &= CERB_TYPE_CLEAR_LYING;
    if (actor->routine_0 == RE2_ROUTINE_DAMAGE) {
        sndmgr_queue_actor_sfx(1, actor);
    }
    if (sub->status_bits != 0 && sub->no_howl_flag == 0) {
        sub->status_bits |= S8_SIGN_BIT;
        cerberus_damage_combo_init((CerberusWork *)actor, anim_chunk, anim_delta);
        return;
    }
    if (sub->air_flag != 0) {
        actor->routine_2 = CERB_SUB_1;
        actor->move_spd >>= 1;
    } else {
        actor->routine_2 = CERB_SUB_2;
        actor->move_spd = CERB_SPD_RUN_MAX;
        cerberus_set_hurtbox_size((CerberusWork *)actor, 0);
    }
    sub->ground_flag = 0;
    actor->anim_state = CERB_ANIM_DMG_HIT;
    actor->sub.status_bits = 1;
    actor->aux_counter = CERB_ANIM_STEP_FAST;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_FAST);
    sub->sub_flag_7 = 1;
    cerberus_spawn_fx((CerberusFxActor *)actor, 0, 0);
}

void cerberus_damage_air_fall(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 ground_y;
    s16 next_substate;
    CerberusChaseSub *sub;

    sub = &actor->sub;
    actor_apply_local_vel_yz(actor, actor->ai_timer.s, 0);
    actor->vel_y.u += CERB_GRAVITY;
    ground_y = actor->ground_y;
    if (actor->pos_y >= ground_y) {
        actor->aux_counter.s = CERB_ANIM_STEP_FAST;
        actor->pos_y = ground_y;
        sub->air_flag = 0;
        sub->ground_flag = 1;
        cerberus_set_hurtbox_size(actor, 0);
        if (((CERB_FLIP_CHANCE_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1)
            && !(sub->status_bits & S8_SIGN_BIT)
            && (actor->hp >= 0)
            && (sub->no_howl_flag == 0)) {
            sndmgr_queue_actor_sfx(CERB_SFX_LAND_THUD, actor);
            next_substate = CERB_SUB_3;
        } else {
            sndmgr_queue_actor_sfx(CERB_SFX_WHIMPER, actor);
            next_substate = CERB_SUB_2;
        }
        actor->state.halves.lo = next_substate;
    }
    if (actor->anim_state.bytes.anim_frame != 3) {
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_FAST);
    }
}

void cerberus_damage_ground_slide(CerberusKnockdownActor *actor, s32 anim_chunk, s32 anim_delta) {


    CerberusKnockdownActor *pl;

    if (actor->death_flag != 0) {
        pl = F5_PTR_GET(((CerberusKnockdownGameState *)g_game_state)->partner_ptr, CerberusKnockdownActor);
    } else {
        pl = ((CerberusKnockdownActor *)g_player_actor);
    }
    if (actor->turn_rate == 0) {
        actor_apply_local_vel_xz(actor, actor->ai_timer);
        cerberus_decel_speed((CerberusWork *)actor, CERB_DECEL_SLIDE, 0);
    }
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), actor->aux_counter) != 0) {
        switch (actor->routine_word.b.b3) {
        case CERB_SLIDE_DOWN:
            actor->routine_word.b.b3 = 1;
            actor->knockdown_timer = (actor->knockdown_timer & CERB_KNOCKDOWN_TOP_MASK) | 2;
            actor->anim_state.w = (actor->anim_state.b.b2 << 8) + CERB_ANIM_DMG_SLIDE_BASE;
            break;
        case CERB_SLIDE_STANDUP:
            actor->routine_word.b.b3 = 2;
            actor->anim_state.w = CERB_ANIM_STANDUP_DMG;
            actor->aux_counter = CERB_ANIM_STEP_NORMAL;
            break;
        case CERB_SLIDE_RECOVER:
            cerberus_set_hurtbox_size((CerberusWork *)actor, 1);
            actor->type_flags &= CERB_TYPE_CLEAR_LYING;
            actor->knockdown_timer = 0;
            actor->invuln_timer &= BIT_MASK_7;
            if (actor->howl_flag != 0) {
                actor->routine_word.w = CERB_RTN_TAUNT_CIRCLE;
            } else if (actor_calc_turn_step_xz(actor, pl->pos_x, pl->pos_z, ANGLE_45) != 0) {
                actor->routine_word.w = CERB_RTN_BACKSTEP;
            } else {
                actor->routine_word.w = CERB_RTN_BARK;
            }
            break;
        }
    }
}

s32 cerberus_damage_flip_recover(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    s32 anim_done;

    if (actor->state.parts.r3 == 0) {
        actor->state.parts.r3 = 1U;
        actor->anim_state.word = CERB_ANIM_FLIP_RECOVER;
        actor->invuln_timer = (u8) (actor->invuln_timer & BIT_MASK_7);
    }
    anim_done = skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_RAPID);
    if (anim_done != 0) {
        cerberus_set_hurtbox_size(actor, 1);
        anim_done = CERB_RTN_RUN;
        actor->sub.status_bits = 0;
        actor->state.word = CERB_RTN_RUN;
    }
    return anim_done;
}

void cerberus_damage_respawn_reset(CerberusDamageActor *actor) {

    s32 r;

    if (actor->routine_3 == 0) {
        actor->routine_3 = 1;
        r = actor_rand_u8() & 3;
        { s32 val;
        if (((CerberusDmgGameState *)g_game_state)->sys_flags & CERB_SYSFLG_ARRANGE) val = k_cerberus_hp_easy_tbl[actor_rand_u8() & BIT_MASK_4] + r;
        else val = k_cerberus_hp_normal_tbl[actor_rand_u8() & BIT_MASK_4] + r;
        actor->hp = val; }
        actor->dmg_type = CERB_DMG_INIT_VAL;
        actor->dmg_zone = CERB_DMG_INIT_VAL;
        actor->dmg_dir = CERB_DMG_INIT_VAL;
        actor->be_flg &= CERB_BE_FLG_CLEAR_ALL_H;
        actor->invuln_timer |= S8_SIGN_BIT;
    }
}

void cerberus_damage_combo_dispatch(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    F5_FPTR_GET(k_cerberus_damage_combo_tbl[actor->state.parts.r2], CerberusSubstateFn)(actor, anim_chunk, anim_delta);
    cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, 0);
    cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, 0);
    cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, 5);
}

void cerberus_damage_combo_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 part_idx;
    u8 weapon_id;
    CerberusChaseSub *sub;

    weapon_id = actor->state.parts.r1;
    sub = &actor->sub;
    if ((weapon_id == WPN_SMG) || (weapon_id == WPN_GATLING_GUN)) {
        sub->fx_burst_cnt = (u8) (sub->fx_burst_cnt + 3);
        if (!(actor_rand_u8() & 3)) {
            sub->fx_burst_cnt = (u8) (sub->fx_burst_cnt + 1);
            part_idx = actor_rand_u8() & BIT_MASK_4;
            cerberus_spawn_fx((CerberusFxActor *)actor, part_idx, (actor_rand_u8() & 1) | 2);
        }
    } else {
        sub->fx_burst_cnt = 1U;
        cerberus_spawn_fx((CerberusFxActor *)actor, 0, 0);
        sndmgr_queue_actor_sfx(1, actor);
    }
    if ((sub->status_bits & BIT_MASK_7) == 1) {
        if (sub->air_flag != 0) {
            actor->state.halves.lo = CERB_SUB_1;
        } else {
            actor->state.halves.lo = CERB_SUB_2;
        }
    } else {
        actor->state.halves.lo = CERB_SUB_3_1;
        if (!(sub->status_bits & CERB_KNOCKDOWN_COMBO_BIT)) {
            actor->anim_state.word = (s32) ((actor->anim_state.bytes.anim_flags << 8) + CERB_ANIM_DMG_SLIDE_BASE);
            sndmgr_queue_actor_sfx(1, actor);
            sub->status_bits = (u8) (sub->status_bits | CERB_KNOCKDOWN_COMBO_BIT);
        }
        actor->se_flg = 0;
        sub->ground_flag = 1;
    }
    actor->aux_counter.s = 0;
}

void cerberus_damage_combo_air(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    if (actor->state.parts.r3 == 0) {
        actor->state.parts.r3 = 1U;
        actor_apply_local_vel_xz(actor, (actor->ai_timer.s + ((actor_rand_u8() & BYTE_MASK) * 2)) - ANGLE_22_5);
        { s32 t = (actor_rand_u8() & BYTE_MASK) + CERB_YAW_JITTER_BIAS; actor->cdir_y.u += t; }
    }
    cerberus_damage_air_fall(actor, anim_chunk, anim_delta);
}

void cerberus_damage_combo_slide(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    CerberusChaseSub *p;

    p = &actor->sub;
    if (p->ground_flag == 0) {
        actor_apply_local_vel_xz(actor, actor->ai_timer.s);
        cerberus_decel_speed(actor, CERB_DECEL_SLIDE, 0);
        if (actor->state.parts.r3 == 0) {
            s32 r;
            actor->state.parts.r3 = 1U;
            r = (actor_rand_u8() & BYTE_MASK) + CERB_YAW_JITTER_BIAS;
            actor->cdir_y.s += r;
        }
    }
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), actor->aux_counter.s) != 0) {
        actor->state.halves.lo = CERB_SUB_3;
        p->status_bits = (p->status_bits & CERB_KNOCKDOWN_TOP_MASK) | 2;
        actor->se_flg = 0;
        actor->anim_state.word = (actor->anim_state.bytes.anim_flags << 8) + CERB_ANIM_DMG_SLIDE_BASE;
    }
}

void cerberus_damage_combo_recover(CerberusFlinchActor *actor, s32 anim_chunk, s32 anim_delta) {


    if (actor->se_flg == 0) {
        actor->se_flg = 1;
        if (actor->routine_1 != WPN_BOWGUN) {
            actor->move_spd = CERB_SPD_COMBO_PUSH;
            actor_apply_local_vel_xz(actor, actor->ai_timer);
            { u32 c = CERB_YAW_JITTER_BIAS; actor->cdir_y += (actor_rand_u8() & BYTE_MASK) + c; }
        }
    }
    cerberus_damage_ground_slide((CerberusKnockdownActor *)actor, anim_chunk, anim_delta);
    if (actor->routine_3 >= 2) {
        actor->knockdown_timer &= CERB_KNOCKDOWN_CLEAR_COMBO;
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
            cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, 8);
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
            cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, 8);
        } while (fx_idx < (u8) actor->sub.fx_burst_cnt);
    }
    actor->state.sbytes.r1 = 1;
    actor->invuln_timer = (u8) (actor->invuln_timer | S8_SIGN_BIT);
    cerberus_damage_std_dispatch(actor, anim_chunk, anim_delta);
}

void cerberus_damage_acid(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    s32 part_idx;

    part_idx = actor_rand_u8() & BIT_MASK_4;
    F5_PTR_GET(actor->parts, CerberusBodyPart)[part_idx].tint_color = CERB_TINT_ACID;
    actor->sub.fx_burst_cnt = 1;
    cerberus_spawn_fx((CerberusFxActor *)actor, part_idx, 9);
    actor->state.sbytes.r1 = 1;
    cerberus_damage_std_dispatch(actor, anim_chunk, anim_delta);
}

void cerberus_damage_spark(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    if (actor->state.parts.r2 == 0) {
        cerberus_damage_hit_init((CerberusAttackActor *)actor, anim_chunk, anim_delta);
        actor->sub.fx_burst_cnt = 8;
        cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, CERB_FX_SPARK_A);
        actor->spark_timer.u = 0U;
    }
    cerberus_damage_std_dispatch(actor, anim_chunk, anim_delta);
    actor->spark_timer.s += 1;
    if ((s8)(actor->spark_timer.s % 3) == 0) {
        cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, CERB_FX_SPARK_A);
        cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, CERB_FX_SPARK_A);
    }
}

void cerberus_damage_launch_dispatch(CerberusWork *actor) {
    F5_FPTR_GET(k_cerberus_damage_launch_tbl[actor->state.parts.r2], CerberusStateFn)();
}

void cerberus_damage_launch_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    if ((actor->be_flg & CERB_BE_FLG_LAUNCH_MASK) && (actor->sub.air_flag == 0)) {
        actor->sub.air_flag = 1U;
        actor->vel_y.s = -CERB_JUMP_VEL_LAUNCH;
        actor->move_spd.s = CERB_SPD_RUN_MAX;
    }
    cerberus_damage_hit_init((CerberusAttackActor *)actor, anim_chunk, anim_delta);
}

void cerberus_set_hurtbox_size(CerberusWork *actor, s32 stand_flag) {
    if (stand_flag == 0) {
        actor->col_y_min = -CERB_COL_HALF_H_DOWN;
        actor->col_y_max = CERB_COL_HALF_H_DOWN;
        actor->be_flg = (actor->be_flg & CERB_BE_FLG_CLEAR_HEIGHT) | CERB_BE_FLG_GROUND;
    } else {
        actor->col_y_min = -CERB_COL_HALF_H_STAND;
        actor->col_y_max = CERB_COL_HALF_H_STAND;
        actor->be_flg |= CERB_BE_FLG_STAND;
    }
}

void cerberus_die_dispatch(CerberusWork *actor) {
    F5_FPTR_GET(k_cerberus_die_weapon_tbl[actor->state.parts.r1 - 1], k_cerberus_die_weapon_tbl_PcFn)(actor);
}

void cerberus_die_std_dispatch(CerberusWork *actor) {
    if (actor->state.parts.r2 == 0) {
        F5_FPTR_GET(k_cerberus_die_std_weapon_tbl[actor->state.parts.r1 - 1], k_cerberus_die_std_weapon_tbl_PcFn)(actor);
    } else {
        F5_FPTR_GET(k_cerberus_die_std_sub_tbl[actor->state.parts.r2], k_cerberus_die_std_sub_tbl_PcFn)(actor);
    }
}

void cerberus_die_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {

    u8 prev_status;

    actor_set_defeated_flag(actor);
    prev_status = actor->sub.status_bits & BIT_MASK_6;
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
        cerberus_decel_speed(actor, CERB_DECEL_SLIDE, 0);
    }
    if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), actor->aux_counter.s) != 0) {
        if (actor->state.parts.r3 == 0) {
            actor->state.parts.r3 = 1U;
            actor->anim_state.word = (s32) ((actor->anim_state.bytes.anim_flags << 8) + CERB_ANIM_DMG_SLIDE_BASE);
            return;
        }
        actor->state.word = CERB_RTN_CORPSE;
    }
}

void cerberus_die_midair_dispatch(CerberusWork *actor) {

    F5_FPTR_GET(k_cerberus_die_midair_tbl[actor->state.parts.r2], CerberusStateFn)();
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
    actor->routine_2 = CERB_SUB_1;
    cerberus_spawn_body_gibs((CerberusWork *)actor);
    if (actor->death_flag == 0) {
        cerberus_set_target_damage_state(0, actor_same_facing_hemi(actor, (void *)g_player_actor) & BYTE_MASK);
    }
    actor->sub.fx_burst_cnt = CERB_DMG_FX_BURST_CNT;
    actor->anim_state = CERB_ANIM_DMG_HIT;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_FAST);
}

void cerberus_spawn_body_gibs(CerberusWork *actor) {
    u32 i;
    CerberusBodyPart *p;
    s32 flags;
    u16 rot;

    actor->ik_flg |= 1;
    for (i = 0; i < 7U; i++) {
        p = &F5_PTR_GET(actor->parts, CerberusBodyPart)[k_cerberus_gib_part_ids[i]];
        flags = p->flags;
        if (g_game_state_save_hi.save_hi_flag & 8) {
            flags |= CERB_GIB_PART_FLAGS;
        }
        p->flags = flags;
        rot = actor->cdir_y.u;
        p->pitch_vel = 0;
        p->vel_z = CERB_GIB_VEL_Z;
        p->vel_y = -CERB_GIB_VEL_Y;
        p->gravity = CERB_GIB_GRAVITY;
        p->bounce_vel = -CERB_GIB_BOUNCE_VEL;
        p->tint_color = CERB_GIB_TINT_RGB;
        p->gib_rot = rot;
    }
}

void cerberus_die_midair_fall(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 ground_y;
    CerberusChaseSub *sub;

    sub = &actor->sub;
    actor_apply_local_vel_yz(actor, 0, 0);
    if (sub->air_flag != 0) {
        if ((actor->state.parts.r3 == 0) && (actor->target_dist < CERB_DIST_MIDAIR_STOP)) {
            actor->move_spd.s = 0;
            actor->state.parts.r3 = 1;
        }
        actor->vel_y.u += CERB_GRAVITY;
        ground_y = actor->ground_y;
        if (actor->pos_y >= ground_y) {
            actor->pos_y = ground_y;
            actor->vel_y.u = 0;
            sub->air_flag = 0;
            actor->state.parts.r3 = 0;
        }
        if (actor->anim_state.bytes.anim_frame != 3) {
            skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_FAST);
        }
    } else if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_FAST) != 0) {
        if (actor->state.parts.r3 == 0) {
            actor->state.parts.r3 = 1;
            actor->anim_state.word = (actor->anim_state.bytes.anim_flags << 8) + CERB_ANIM_DMG_SLIDE_BASE;
            return;
        }
        actor->state.word = CERB_RTN_CORPSE;
    }
}

void cerberus_die_blast_dispatch(CerberusWork *actor) {

    F5_FPTR_GET(k_cerberus_die_blast_tbl[actor->state.parts.r2], CerberusStateFn)();
    cerberus_spawn_fx((CerberusFxActor *)actor, 3, 0);
    cerberus_spawn_fx((CerberusFxActor *)actor, 2, 0);
    cerberus_spawn_fx((CerberusFxActor *)actor, 2, (actor_rand_u8() & 1) + 1);
}

void cerberus_die_blast_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    s32 idx;

    if (actor->state.parts.r1 == WPN_GRENADE_EXPL && actor->hit_part_idx >= 3) {
        cerberus_die_init(actor, anim_chunk, anim_delta);
        return;
    }
    actor->sub.mute_death_sfx = 1;
    cerberus_die_init(actor, anim_chunk, anim_delta);
    cerberus_spawn_body_gibs(actor);
    if (actor->state.parts.r1 == WPN_GRENADE_EXPL) {
        CerberusBodyPart *p;
        actor->sub.fx_burst_cnt = 1;
        idx = actor_rand_u8() & BIT_MASK_4;
        p = &F5_PTR_GET(actor->parts, CerberusBodyPart)[idx];
        if (!(p->flags & CERB_GIB_PART_FLAGS)) {
            cerberus_spawn_fx((CerberusFxActor *)actor, idx, 7);
        }
    }
    actor->sub.fx_burst_cnt = CERB_DMG_FX_BURST_CNT;
}

void cerberus_die_burn_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    u32 idx;
    s32 col;

    cerberus_die_init(actor, anim_chunk, anim_delta);
    if (((u8) actor->hit_part_idx < 3U) || (actor->state.parts.r1 == WPN_FLAMETHROWER)) {
        actor->sub.fx_burst_cnt = 6;
        idx = 0;
        do {
            idx += 1;
            cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, 7);
        } while (idx < 6U);
        for (idx = 0; idx < CERB_PART_COUNT_U; idx++) {
            CerberusBodyPart *p = &F5_PTR_GET(actor->parts, CerberusBodyPart)[idx];
            p->tint_color = CERB_TINT_BURN;
        }
    }
}

void cerberus_die_acid_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    u32 i;

    cerberus_die_init(actor, anim_chunk, anim_delta);
    if ((u8) actor->hit_part_idx < 3U) {
        for (i = 0; i < CERB_PART_COUNT_U; i++) {
            CerberusBodyPart *p = &F5_PTR_GET(actor->parts, CerberusBodyPart)[i];
            p->tint_color = CERB_TINT_ACID;
        }
        actor->sub.fx_burst_cnt = 2;
        cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & 7, 9);
        cerberus_spawn_fx((CerberusFxActor *)actor, (actor_rand_u8() & 7) | 8, CERB_FX_BURN_B);
    }
}

void cerberus_die_spark_dispatch(CerberusWork *actor) {


    u8 next_timer;

    F5_FPTR_GET(k_cerberus_die_spark_tbl[actor->state.parts.r2], CerberusStateFn)();
    next_timer = actor->spark_timer.u + 1;
    actor->spark_timer.u = next_timer;
    if (next_timer & 1) {
        cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, CERB_FX_SPARK_A);
        cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, CERB_FX_SPARK_A);
    }
}

void cerberus_die_spark_init(CerberusWork *actor, s32 anim_chunk, s32 anim_delta) {


    u32 i;
    s32 val;

    cerberus_die_init(actor, anim_chunk, anim_delta);
    for (i = 0; i < CERB_PART_COUNT_U; i++) {
        CerberusBodyPart *p = &F5_PTR_GET(actor->parts, CerberusBodyPart)[i];
        p->tint_color = CERB_TINT_SPARK;
    }
    actor->sub.fx_burst_cnt = CERB_SPARK_FX_BURST_CNT;
    actor->spark_timer.s = 0;
    cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, CERB_FX_SPARK_A);
    cerberus_spawn_fx((CerberusFxActor *)actor, actor_rand_u8() & BIT_MASK_4, CERB_FX_SPARK_B);
    cerberus_spawn_fx((CerberusFxActor *)actor, 1, CERB_FX_SPARK_B);
}

void cerberus_state_unused_noop(void) {

}

void cerberus_dead_corpse(CerberusWork *actor) {
    if (actor->state.parts.r1 == 0) {
        actor->state.parts.r1 = 1U;
        actor->be_flg = (s32) (actor->be_flg | BE_FLAG_VISIBLE);
    }
    cerberus_expand_blood_pool((CerberusShadowActor *)actor);
}

void cerberus_expand_blood_pool(CerberusShadowActor *actor) {

    CerberusShadowSub *sub = &actor->sub;
    CerberusShadowSlot *s0 = F5_PTR_GET(actor->shadow_slot, CerberusShadowSlot);

    switch (sub->sub_flag_9) {
    case CERB_BLOOD_INIT:
        sub->sub_flag_9 = 1;
        shadow_set_slot_color(s0, *(s32 *)g_game_state);
        actor->shadow_state = CERB_BLOOD_POOL_FRAMES;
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
        actor->anim_state.word = CERB_ANIM_IDLE_SLOW;
        actor->ik_flg = (u8) (actor->ik_flg | 1);
        return;
    case CERB_PLDEATH_PLAY:
        actor->cdir_y.u = (u16) (actor->cdir_y.u + ANGLE_180);
        actor_apply_grapple_offset(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), 0);
        actor->cdir_y.u = (u16) (actor->cdir_y.u - ANGLE_180);
        actor->pos_y = (s32) actor->ground_y;
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_chunk), F5_PTR(void, anim_delta), CERB_ANIM_STEP_SLOW) != 0) {
            actor->state.parts.r1 = 2U;
        }
        return;
    }
}

void cerberus_update_shadow(CerberusWork *actor) {
    actor->head_part_idx = 2;
    ik_update_head_yaw_only(actor, (s16) actor->cdir_y.s);
    actor->head_part_idx = 3;
    ik_update_head_yaw_only(actor, (s16) actor->cdir_y.s);
    actor->head_part_idx = 2;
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
            actor->anim_state.bytes.anim_flags = CERB_ANIM_BLEND_NORM_U;
        }
    }
}

s32 cerberus_check_lunge_range(CerberusWork *actor) {


    CerberusChaseSub *s2;
    CerberusWork *s0;
    s32 dist;

    s2 = &actor->sub;
    if (s2->target_partner_flag != 0) {
        s0 = (CerberusWork *)F5_PTR_GET(((CerberusDeadGameState *)g_game_state)->partner_ptr, void);
    } else {
        s0 = (CerberusWork *)g_player_actor;
    }
    if (s0->hp < 0) {
        return -2;
    }
    if (s2->target_partner_flag != 0) {
        dist = actor->partner_dist & CERB_PARTNER_DIST_MASK;
    } else {
        dist = actor->target_dist;
    }
    if (dist >= CERB_DIST_LUNGE_MAX) {
        return 0;
    }
    if (s0->floor_no != actor->floor_no) {
        return 0;
    }
    if (actor_is_outside_yaw_cone(&actor->pos_x, &s0->pos_x, actor->cdir_y.s, ANGLE_22_5) != 0) {
        return -1;
    }
    if (s0->invuln_timer & S8_SIGN_BIT) {
        return -4;
    }
    if (s0->hp < CERB_LOW_HP_THRESH) {
        if ((actor_same_facing_hemi(actor, s0) & BYTE_MASK) == 0) {
            return 1;
        }
        if (s2->stuck_timer.s < CERB_STUCK_LOW_HP_LIMIT) {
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

    part = F5_PTR_GET(actor->parts, CerberusIdlePart);
    part += 4;

    if (is_partner != 0) {
        target = F5_PTR_GET(((CerberusIdleGameState *)g_game_state)->partner_ptr, CerberusIdleActor);
    } else {
        target = ((CerberusIdleActor *)g_player_actor);
    }
    dist = CERB_DIST_BITE_LOW_HP;
    if (target->hp >= CERB_LOW_HP_THRESH) {
        dist = CERB_DIST_BITE_HIGH_HP;
    }
    if (sub->sub_flag_6 == 0) {
        if (!(target->invuln_timer & S8_SIGN_BIT) &&
            actor_within_xz_dist(&target->pos_x, &part->world_x, dist) != 0 &&
            (actor->ground_y - CERB_BITE_MAX_HEIGHT) < actor->pos_y &&
            target->floor_no == actor->floor_no) {
            sub->stuck_timer = 0;
            if (is_partner == 0) {
                res = pl_apply_damage(CERB_BITE_DAMAGE, 0);
            } else {
                res = partner_ai_apply_damage(actor, CERB_BITE_DAMAGE, 0);
            }
            if (res == 2 && !actor_same_facing_hemi(actor, target) && sub->sub_flag_f == 0 && target->actor_id != CERB_ACTOR_ID_SHERRY) {
                sub->sub_flag_6 = res;
                actor->move_spd = 0;
                target->invuln_timer = INVALID_IDX_U8;
                target->be_flg |= CERB_PL_BE_GRAPPLED;
                target->cdir_y = actor->cdir_y + ANGLE_180;
                ((CerberusIdleGameState *)g_game_state)->sys_flags &= ~CERB_SYSFLG_NO_DAMAGE;
                actor->invuln_timer |= S8_SIGN_BIT;
            } else {
                actor->routine_2 = CERB_SUB_3;
                sub->sub_flag_6 = 1;
                if (target->hp >= 0) {
                    cerberus_set_target_damage_state(is_partner, actor_same_facing_hemi(actor, target));
                } else {
                    cerberus_set_target_death_state(is_partner);
                    actor->be_flg |= BE_FLAG_VISIBLE;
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
        if (cerberus_apply_bite_hit((CerberusIdleActor *)actor, 0) != 0) {
            return actor->aux_flag_a;
        }
        if ((((CerberusAuxGameState *)g_game_state)->status_flg & CERB_STATUS_NPC_PRESENT) && cerberus_apply_bite_hit((CerberusIdleActor *)actor, 1) != 0) {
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
        part = (CerberusFxPart *)F5_PTR_GET(p->parts, u8);
        part += (part_idx & BIT_MASK_7);
        ang = p->cdir_y + (r & ((ent->angle_spread << 1) - 1)) - ent->angle_spread;
        flags = ent->fx_flags;
        type = flags & BIT_MASK_7;
        if (flags & S8_SIGN_BIT) {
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
        p = F5_PTR_GET(((CerberusFxGameState *)g_game_state)->partner_ptr, CerberusWork);
    } else {
        p = (CerberusWork *)g_player_actor;
    }
    p->state.parts.r0 = RE2_ROUTINE_DAMAGE;
    p->state.parts.r1 = hit_hemi + 2;
    p->state.parts.r2 = 0;
    p->state.parts.r3 = 0;
    p->invuln_timer |= S8_SIGN_BIT;
}

void cerberus_set_target_death_state(s32 is_partner) {

    CerberusWork *target;

    if (is_partner != 0) {
        target = F5_PTR_GET(((CerberusTargetPtrGameState *)g_game_state)->partner_ptr, CerberusWork);
    } else {
        target = (CerberusWork *)g_player_actor;
    }
    target->state.sbytes.r0 = RE2_ROUTINE_DEAD;
    target->state.sbytes.r1 = 0;
    target->state.sbytes.r2 = 0;
    target->state.sbytes.r3 = 0;
}

void cerberus_check_zone_change(CerberusWork *actor) {

    if (((CerberusFloorStatusGameState *)g_game_state)->pl_floor_no != actor->floor_no) {
        actor->state.sbytes.r1 = 9;
        actor->state.halves.lo = 0;
        ((CerberusFloorStatusGameState *)g_game_state)->pl_status_flg &= CERB_PL_STATUS_ALERT_CLEAR;
    }
}

void cerberus_check_corpse_alert(CerberusWork *actor) {

    if (((CerberusStatusGameState *)g_game_state)->pl_status_flg & CERB_PL_STATUS_CORPSE) {
        actor->state.sbytes.r1 = CERB_STATE_CORPSE_FEED;
        actor->state.halves.lo = 0;
    }
}

CerberusWork *cerberus_select_target(CerberusWork *actor) {

    CerberusWork *target;
    s32 partner_dist;

    target = (CerberusWork *)g_player_actor;
    actor->sub.target_partner_flag = 0;
    if (((CerberusEndGameState *)g_game_state)->status_flg & CERB_STATUS_NPC_PRESENT) {
        if ((actor->partner_dist & CERB_PARTNER_MODE_MASK) == CERB_PARTNER_MODE_FORCE) {
            target = F5_PTR_GET(((CerberusEndGameState *)g_game_state)->partner_ptr, CerberusWork);
            actor->sub.target_partner_flag = 1;
        }
        partner_dist = actor->partner_dist;
        if (((partner_dist & CERB_PARTNER_MODE_MASK) == (s32)S32_SIGN_BIT)
            && ((u32)(partner_dist & CERB_PARTNER_DIST_MASK) < actor->target_dist)
            && (F5_PTR_GET(((CerberusEndGameState *)g_game_state)->partner_ptr, CerberusWork)->hp >= CERB_LOW_HP_THRESH)) {
            target = F5_PTR_GET(((CerberusEndGameState *)g_game_state)->partner_ptr, CerberusWork);
            actor->sub.target_partner_flag = 1;
        }
    }
    return target;
}
