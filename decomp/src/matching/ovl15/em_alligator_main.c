/* Merged Pure-C TU: ovl15/ovl15_mod_01 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum AlligatorIntroStep {
    ALLIGATOR_INTRO_WAIT = 0,
    ALLIGATOR_INTRO_EMERGE = 1,
    ALLIGATOR_INTRO_TURN_IN = 2
} AlligatorIntroStep;

typedef enum AlligatorTurnCornerStep {
    ALLIGATOR_TURN_INIT = 0,
    ALLIGATOR_TURN_SWING_A = 1,
    ALLIGATOR_TURN_SWING_B = 2
} AlligatorTurnCornerStep;

typedef enum AlligatorEatPlayerStep {
    ALLIGATOR_EAT_INIT = 0,
    ALLIGATOR_EAT_LUNGE = 1,
    ALLIGATOR_EAT_CHOMP = 2,
    ALLIGATOR_EAT_HOLD = 3
} AlligatorEatPlayerStep;

typedef enum AlligatorCanisterApproachStep {
    ALLIGATOR_CANISTER_APPROACH_WALK = 0,
    ALLIGATOR_CANISTER_APPROACH_DONE = 1
} AlligatorCanisterApproachStep;

typedef enum AlligatorJawBiteStep {
    ALLIGATOR_JAW_BITE_IDLE = 0,
    ALLIGATOR_JAW_BITE_START = 1,
    ALLIGATOR_JAW_BITE_OPEN_ACCEL = 2,
    ALLIGATOR_JAW_BITE_OPEN_DECEL = 3,
    ALLIGATOR_JAW_BITE_SNAP_ACCEL = 4,
    ALLIGATOR_JAW_BITE_SNAP_DECEL = 5
} AlligatorJawBiteStep;

typedef enum AlligatorCanisterBiteStep {
    ALLIGATOR_CANISTER_BITE_IDLE = 0,
    ALLIGATOR_CANISTER_BITE_START = 1,
    ALLIGATOR_CANISTER_BITE_GRAB = 2,
    ALLIGATOR_CANISTER_BITE_CLAMP_ACCEL = 3,
    ALLIGATOR_CANISTER_BITE_CLAMP_DECEL = 4,
    ALLIGATOR_CANISTER_BITE_SETTLE_ACCEL = 5,
    ALLIGATOR_CANISTER_BITE_SETTLE_DECEL = 6,
    ALLIGATOR_CANISTER_BITE_HOLD = 7
} AlligatorCanisterBiteStep;

typedef enum AlligatorBlastRumbleStep {
    ALLIGATOR_RUMBLE_IDLE = 0,
    ALLIGATOR_RUMBLE_START = 1,
    ALLIGATOR_RUMBLE_WAIT_FLASH = 2,
    ALLIGATOR_RUMBLE_FLASH_ON = 3,
    ALLIGATOR_RUMBLE_FLASH_HOLD = 4,
    ALLIGATOR_RUMBLE_AFTERSHOCK = 5
} AlligatorBlastRumbleStep;

typedef enum AlligatorBlastDeathStep {
    ALLIGATOR_BLAST_DEATH_INIT = 0,
    ALLIGATOR_BLAST_DEATH_SLIDE = 1,
    ALLIGATOR_BLAST_DEATH_SETTLE = 2,
    ALLIGATOR_BLAST_DEATH_DONE = 3
} AlligatorBlastDeathStep;

typedef enum AlligatorRetreatStep {
    ALLIGATOR_RETREAT_INIT = 0,
    ALLIGATOR_RETREAT_SETUP_CAM = 1,
    ALLIGATOR_RETREAT_TURN_AWAY = 2,
    ALLIGATOR_RETREAT_CRAWL_OUT = 3,
    ALLIGATOR_RETREAT_DONE = 4
} AlligatorRetreatStep;

typedef enum AlligatorGunfireDeathStep {
    ALLIGATOR_GUNFIRE_DEATH_INIT = 0,
    ALLIGATOR_GUNFIRE_DEATH_SETUP_CAM = 1,
    ALLIGATOR_GUNFIRE_DEATH_COLLAPSE = 2
} AlligatorGunfireDeathStep;

typedef enum AlligatorFlinchStep {
    ALLIGATOR_FLINCH_INIT = 0,
    ALLIGATOR_FLINCH_ANIM = 1
} AlligatorFlinchStep;

typedef enum AlligatorPlSwallowStep {
    ALLIGATOR_PL_SWALLOW_INIT = 0,
    ALLIGATOR_PL_SWALLOW_WAIT_BITE = 1,
    ALLIGATOR_PL_SWALLOW_CHOMP = 2,
    ALLIGATOR_PL_SWALLOW_DONE = 3
} AlligatorPlSwallowStep;

typedef enum AlligatorPlChompStep {
    ALLIGATOR_PL_CHOMP_INIT = 0,
    ALLIGATOR_PL_CHOMP_ANIM = 1,
    ALLIGATOR_PL_CHOMP_DONE = 2
} AlligatorPlChompStep;

typedef enum AlligatorPlKbFrontStep {
    ALLIGATOR_PL_KBF_INIT = 0,
    ALLIGATOR_PL_KBF_SLIDE = 1,
    ALLIGATOR_PL_KBF_RECOVER_START = 2,
    ALLIGATOR_PL_KBF_RECOVER_ANIM = 3,
    ALLIGATOR_PL_KBF_DONE = 4
} AlligatorPlKbFrontStep;

typedef enum AlligatorPlKbBackStep {
    ALLIGATOR_PL_KBB_INIT = 0,
    ALLIGATOR_PL_KBB_LAUNCH = 1,
    ALLIGATOR_PL_KBB_FALL_START = 2,
    ALLIGATOR_PL_KBB_LAND_START = 4,
    ALLIGATOR_PL_KBB_GETUP_PREP = 5,
    ALLIGATOR_PL_KBB_GETUP_ANIM = 6
} AlligatorPlKbBackStep;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR6;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x28C];
        void ***enemy_list_end;
        u8 pad290[0x17D0];
        u32 room_flags;
    } s18000;
} GameState;
typedef struct {
    u8 pad0[0x8D8];
    u8 jaw_upper_mtx[0x50];
    u8 jaw_upper_rot[4];
    u16 jaw_upper_yaw;
    u8 pad92E[0x122];
    u8 jaw_lower_mtx[0x30];
    u8 jaw_lower_pos[0x14];
    VECTOR jaw_lower_vec;
    u8 jaw_lower_rot[4];
    u16 jaw_lower_yaw;
} Parts15;
typedef struct {
    u32 be_flag;
    u8 routine;
    u8 pad05[8];
    u8 actor_idx;
    u8 pad0E[0x56];
    SVECTOR6 rot_vec;
    u8 pad6A[6];
    void *model_data;
    u8 pad74[0x130];
    s32 anim_table;
    u8 pad1A8[0x6C];
    u32 *anim_event_flags;
    s32 anim_data;
    u8 pad21C[0x18];
    Parts15 *parts;
    u8 pad238[0x18];
    void *target_actor;
    u8 pad254[8];
    u8 grapple_flag;
    s8 hit_zone;
    u8 pad25E[0x11];
    u8 invuln_flags;
    u8 pad270[0x44];
    u16 gator_flags;
    u8 pad2B6[6];
    u32 saved_routine_word;
    u8 pad2C0[3];
    s8 sub_step;
    u16 jaw_angle;
    u16 jaw_target;
    u8 bite_cooldown;
    u8 pad2C9;
    u8 sfx_flag;
    u8 pad2CB[3];
    u8 aux_e;
    u8 aux_f;
    void (*state_cb)(void *);
    u8 anim_done_flag;
} Work15;
typedef struct {
    u8 pad0[4];
    u32 routine_word;
} Work15Hdr;
typedef struct {
    u32 be_flag;
} OtherWork;
typedef struct {
    u8 pad0[0x2B8];
    OtherWork *enemies[1];
} PlayerArea;
typedef struct {
    u8 pad00[0x182E4];
    void (*boss_hook_cb)(void);
    u8 pad182E8[0x1754];
    u32 sys_flags;
    u8 pad19A40[0x264];
    s32 pl_anim_event_ptr;
    s32 pl_anim_data;
} GState;
typedef struct {
    u32 be_flag;
    u8 pad04[0x12C];
    s16 col0_ofs_z;
    s16 col0_rad_x;
    s16 col0_rad_y;
    s16 col0_rad_z;
    s16 col0_flags_a;
    s16 col0_flags_b;
    u8 pad13C[0x3C];
} Part;
typedef struct {
    u32 be_flag;
    s32 routine;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x100];
    s16 col0_ofs_x;
    s16 col0_ofs_y;
    s16 col0_ofs_z;
    s16 col0_rad_x;
    s16 col0_rad_y;
    s16 col0_rad_z;
    s16 col0_flags_a;
    s16 col0_flags_b;
    u8 pad13C[0x10];
    s16 col1_ofs_x;
    s16 col1_ofs_y;
    s16 col1_ofs_z;
    s16 col1_rad_x;
    s16 col1_rad_y;
    s16 col1_rad_z;
    s16 col1_flags_a;
    s16 col1_flags_b;
    u8 pad15C[0x10];
    s16 col2_ofs_x;
    s16 col2_ofs_y;
    s16 col2_ofs_z;
    s16 col2_rad_x;
    s16 col2_rad_y;
    s16 col2_rad_z;
    s16 col2_flags_a;
    s16 col2_flags_b;
    u8 pad17C[0x10];
    s16 col3_ofs_x;
    s16 col3_ofs_y;
    s16 col3_ofs_z;
    s16 col3_rad_x;
    s16 col3_rad_y;
    s16 col3_rad_z;
    s16 col3_flags_a;
    s16 col3_flags_b;
    u8 pad19C[0x4C];
    s32 anim_state;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x14];
    u8 shadow_work[0x1C];
    s32 pl_save_x;
    s32 pl_save_z;
    u8 pad22C[8];
    Part *parts;
    u8 pad238[0x1C];
    s32 *hit_col_ptr;
    u8 pad258[4];
    s8 grapple_flag;
    s8 hit_zone;
    u8 pad25E[6];
    s16 dmg_scale_a;
    u8 pad266[2];
    s16 dmg_scale_b;
    u8 pad26A[2];
    s16 dmg_scale_c;
    u8 pad26E[2];
    s16 boss_flags;
    u8 pad272[0x12];
    s32 chase_dist;
    u8 pad288[2];
    s16 chase_yaw;
    u8 pad28C[0x28];
    s16 gator_flags;
    s8 gator_phase;
    u8 pad2B7[1];
    s16 target_dist;
    s16 turn_target;
    s32 saved_routine_word;
    s8 jaw_state;
    s8 retreat_step;
    s8 canister_state;
    s8 sub_step;
    s16 jaw_angle;
    s16 jaw_target;
    s8 bite_cooldown;
    s8 blast_step;
    s8 sfx_flag;
    s8 aux_b;
    s8 aux_c;
    s8 aux_d;
    u8 pad2CE[1];
    s8 aux_f;
    s32 state_cb;
    s8 anim_done_flag;
} Work;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x28];
    s32 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x181];
    u8 anim_frame;
    u8 pad1EA[0x86];
    s16 boss_flags;
    u8 pad272[0x42];
    u16 gator_flags;
    u8 pad2B6[0x1E];
    s8 anim_done_flag;
} AlligatorIntroActor;
typedef struct {
    u8 pad00[0x19A5C];
    u32 game_flags;
} AlligatorIntroGameView;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1D8];
    s16 target_x;
    s16 target_y;
    s16 target_z;
    u8 pad212[0x4A];
    u8 grapple_flag;
    u8 pad25D[0x2F];
    u32 chase_timer;
    u8 pad290[0x24];
    u16 gator_flags;
    u8 gator_phase;
    u8 pad2B7;
    s16 target_dist;
    s16 turn_target;
    u8 pad2BC[6];
    u8 canister_state;
    u8 pad2C3[5];
    u8 bite_cooldown;
    u8 pad2C9[0xB];
    u8 anim_done_flag;
} AlligatorChaseActor;
typedef struct {
    u8 pad00[0x1A5E0];
    s32 chase_trigger_flag;
} AlligatorChaseGameView;
typedef struct {
    u8 pad[0x1A5E0];
    s32 chase_trigger_flag;
} AlligatorWalkGameView;
typedef struct {
    u32 be_flag;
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
    u16 rot_y;
    u8 pad68[0x180];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_state;
    u8 pad1EC[0x38];
    s32 pl_save_x;
    s32 pl_save_z;
    u8 pad22C[0x88];
    u16 gator_flags;
    u8 pad2B6[0xA];
    s8 jaw_state;
    u8 pad2C1[3];
    s16 jaw_angle;
    s16 jaw_target;
} AlligatorEatActor;
typedef struct {
    u8 pad00[0x19A3C];
    u32 sys_flags;
    u8 pad19A40[0x1C];
    u32 game_flags;
    u8 pad19A60[0x20];
    u32 pl_be_flag;
    s8 pl_r_no_0;
    s8 pl_r_no_1;
    u8 pad19A86[0x22];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
    u8 pad19AB4[0x32];
    u16 pl_rot_y;
    u8 pad19AE8[0x19C72 - 0x19AE8];
    s16 pl_hp;
    s16 pl_hp_prev;
    u8 pad19C76[0x2E];
    s32 pl_anim_event_ptr;
    s32 pl_anim_data;
    u8 pad19CAC[0x24];
    AlligatorEatActor *pl_grapple_actor;
    u8 pad19CD4[0x1B];
    u8 pl_invuln_flags;
    u8 pad19CF0[0x1A5B0 - 0x19CF0];
    s32 cut_trigger_flag;
} AlligatorEatGameView;
typedef struct {
    u8 pad[0x19C72];
    s16 pl_hp;
} AlligatorBiteTrigGameView;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_flags;
    u8 pad1[0x19A8E - 0x19A60];
    u16 pl_em_id;
    u8 pad2[0x19CEF - 0x19A90];
    u8 pl_invuln_flags;
} AlligatorJawBiteGameView;
typedef struct {
    u8 pad00[0x1F4];
    s16 saved_yaw;
    u8 pad1F6[0xCA];
    s8 jaw_state;
    u8 pad2C1[3];
    u16 jaw_angle;
    u16 jaw_target;
} AlligatorJawBiteActor;
typedef struct {
    u8 pad0[0x19A85];
    u8 pl_r_no_1;
    u8 pad1[0x19A8E - 0x19A86];
    u16 pl_em_id;
    u8 pad2[0x19CD0 - 0x19A90];
    void *pl_grapple_actor;
    u8 pad3[0x19CEF - 0x19CD4];
    u8 pl_invuln_flags;
} AlligatorBiteHitGameView;
typedef struct {
    s32 val_a;
    s32 val_b;
} AlligatorBiteHitExtraView;
typedef struct {
    u8 pad0[0x19A80];
    s32 pl_be_flag;
    u8 pad1[0x19AA8 - 0x19A84];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
    u8 pad2[0x19C72 - 0x19AB4];
    s16 pl_hp;
    u8 pad3[0x19CD0 - 0x19C74];
    void *pl_grapple_actor;
    u8 pad4[0x19CEF - 0x19CD4];
    u8 pl_invuln_flags;
} AlligatorSwallowGameView;
typedef struct {
    u8 pad0[0x4C];
    s32 world_x;
    s32 world_y;
    s32 world_z;
} AlligatorPartPos;
typedef struct {
    s32 be_flag;
    u8 pad0[0x230];
    AlligatorPartPos *parts;
    u8 pad1[0x7C];
    u16 gator_flags;
    u8 pad2[0x12];
    s8 bite_cooldown;
} AlligatorSwallowActor;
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
    u8 pad0[0x30];
    s32 pos_z;
    u8 pad34[0x1C2];
    s16 canister_timer;
    u8 pad1F8[0x3C];
    s32 parts;
    u8 pad238[0x24];
    u8 grapple_flag;
    u8 pad25D[0x65];
    u8 canister_state;
    u8 pad2C3;
    u16 jaw_angle;
    u16 jaw_target;
} AlligatorCanisterActor;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x10];
    MATRIX world_mtx;
    s32 rot_vec;
    u8 pad68[8];
    s32 model_data;
} Player15;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_flags;
} AlligatorDamageGameView;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_flags;
    u8 pad1[0x212];
    s16 pl_hp;
    u8 pad2[0x7988];
    s16 boss_event_flag;
} AlligatorBlastGameView;
typedef struct {
    s16 vx, vy, vz, pad;
} AlligatorBlastVec3s;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A5C];
        u32 game_flags;
        u8 pad1A60[0x20];
        u32 pl_be_flag;
    } s18000;
    u8 pad19A84[0x657C];
    struct {
        u8 pad00[0x15FC];
        s16 boss_event_flag;
    } s20000;
} AlligatorBlastStateView;
typedef struct {
    s32 be_flag;
    u8 pad04[0x24];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x10];
    s32 world_mtx;
    u8 pad48[0x10];
    s32 mtx_tx;
    s32 mtx_ty;
    s32 mtx_tz;
    s32 rot_vec;
    u8 pad68[8];
    void *model_data;
    u8 pad74[0x702C];
    s32 canister_obj_flag;
} CutWork;
typedef struct {
    u32 be_flag;
    u8 pad04[2];
    u8 r_no_2;
    u8 pad07[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x142];
    u16 status_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    u8 pad1E2[6];
    u8 anim_state;
    u8 anim_frame;
    u8 pad1EA[0x1D];
    s8 sub_timer;
    u8 pad208[0xA];
    s16 blast_timer;
    u8 pad214[0x20];
    u8 *parts;
    u8 pad238[0x37];
    u8 invuln_flags;
    u8 pad270[0x44];
    u16 gator_flags;
    u8 pad2B6[0xA];
    s8 jaw_state;
    u8 pad2C1[1];
    s8 canister_state;
    s8 sub_step;
    s16 jaw_angle;
    s16 jaw_target;
    u8 pad2C8[1];
    s8 blast_step;
} AlligatorBlastActor;
typedef struct {
    u8 pad0[0x6];
    u8 r_no_2;
    u8 pad7[0x21];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x142];
    u16 status_flags;
    u8 pad1AC[0x5B];
    s8 sub_timer;
    u8 pad208[0x67];
    u8 invuln_flags;
    u8 pad270[0x44];
    u16 gator_flags;
    u8 pad2B6[0xB];
    s8 retreat_step;
} AlligatorRetreatActor;
typedef struct {
    u8 pad0[0x19A5C];
    s32 game_flags;
    s32 room_flags;
    u8 pad19A64[0x1C];
    s32 pl_be_flag;
} AlligatorRetreatGameView;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_flags;
    u32 room_flags;
    u8 pad19A64[0x1C];
    u32 pl_be_flag;
} AlligatorGunfireGameView;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0xE4];
    s16 col1_ofs_x;
    s16 col1_ofs_y;
    s16 col1_ofs_z;
    s16 col1_rad_x;
    s16 col1_rad_y;
    s16 col1_rad_z;
    s16 col1_flags_a;
    s16 col1_flags_b;
    u8 pad15C[0x30];
    s16 col3_ofs_x;
    s16 col3_ofs_y;
    s16 col3_ofs_z;
    s16 col3_rad_x;
    s16 col3_rad_y;
    s16 col3_rad_z;
    s16 col3_flags_a;
    s16 col3_flags_b;
    u8 pad19C[0xE];
    u16 status_flags;
    u8 pad1AC[0x60];
    s16 target_x;
    s16 target_y;
    s16 target_z;
    u8 pad212[0x4A];
    u8 grapple_flag;
    u8 pad25D[0x12];
    u8 invuln_flags;
    u8 pad270[0x44];
    u16 gator_flags;
    u8 pad2B6[0xB];
    s8 retreat_step;
} AlligatorGunfireActor;
typedef struct {
    u8 pad00[6];
    u8 r_no_2;
    u8 pad07[0x21];
    u8 pos_x[0x17C];
    s32 anim_table;
    u8 pad1A8[0x40];
    union {
        s32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_state;
    u8 pad1EC[8];
    s16 saved_yaw;
    u8 pad1F6[0x22];
    s32 anim_data;
} AlligatorPlSwallowActor;
typedef struct {
    u8 pad00[0x19A60];
    u32 room_flags;
    u8 pad19A64[0x28B];
    u8 pl_invuln_flags;
} AlligatorPlSwallowGameView;
typedef struct {
    u8 pad[0x19A3C];
    s32 sys_flags;
} AlligatorPlChompGameView;
typedef struct {
    u8 pad00[4];
    union {
        u32 w;
        u8 b[4];
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x178];
    s32 anim_table;
    u8 pad1A8[0x38];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[0x2C];
    s32 anim_data;
    u8 pad21C[0x10];
    s32 kb_vel_x;
    s32 kb_vel_z;
    u8 pad234[0x28];
    u8 grapple_flag;
    u8 pad25D[0x12];
    u8 invuln_flags;
} AlligatorPlKnockbackActor;

extern s32 k_gte_identity_mtx;
extern void (*k_alligator_main_state_tbl[])(void *, s32, s32);
extern u16 k_alligator_hp_easy;
extern u16 k_alligator_hp_normal;
extern s32 k_alligator_ai_think_tbl;
extern s32 k_alligator_ai_action_tbl;
extern s32 g_pad_rumble_stop_req;
extern s32 g_room_flags;
extern u16 g_player_routine_sub;
extern s32 g_ex_costume_event_flags;
extern s32 k_alligator_damage_state_tbl;
extern u8 g_screen_overlay_mode;
extern s32 g_alligator_blast_target_yaw;
extern s16 g_alligator_blast_yaw_lo;
extern s16 g_alligator_blast_slide_speed;
extern s32 k_alligator_die_state_tbl;

extern void actor_trigger_anim_sfx(void *);
extern void ik_update_head_look_at(void *, s16);
extern void ik_update_head_yaw_only(void *, s16);
extern void gte_rot_matrix_yxz(void *, void *);
extern void col_actor_vs_actor(void *, void *);
extern void col_update_actor_cylinders(void *, VECTOR *);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void camutil_switch_camera_cut(s32);
extern void actor_sync_grapple_origin(AlligatorEatActor *, s32, s32, s32);
extern void em_util_step_anim_primary(AlligatorEatActor *, s32, s32, s32);
extern s32 actor_same_facing_hemi();
extern s32 alligator_damage_player();
extern s32 alligator_update_player_bite_blood();
extern s32 gte_sqrt_u32();
extern void mirror_calc_rel_matrix(s32, MATRIX *, MATRIX *);
extern void re2_memset(void *, s32, s32);
extern s32 actor_rand_u8();
extern s32 alligator_spawn_weapon_hit_fx();
extern void omodel_start_shatter(CutWork *);
extern void pad_rumble_add_small(s32, s32);
extern void alligator_spawn_canister_explosion(AlligatorBlastActor *, s32);
extern void alligator_update_head_blast_gore(AlligatorBlastActor *);
extern void alligator_detach_head_part(AlligatorBlastActor *, void *);
extern s16 actor_atan2_xz();
extern s32 alligator_spawn_chomp_blood();
void alligator_check_bite_trigger(void *arg0);
void alligator_update_jaw_bite(AlligatorJawBiteActor *arg0);
s32 alligator_apply_bite_hit(void *arg0);
void alligator_check_swallow_range(AlligatorSwallowActor *arg0);
s32 alligator_update_canister_bite(AlligatorCanisterActor *arg0);
s32 alligator_ease_in_delta(s32 arg0, s32 arg1, s32 arg2);
s32 alligator_ease_out_delta(s32 arg0, s32 arg1, s32 arg2);
void alligator_update_blast_rumble(void *arg0);
void alligator_pl_attack_dispatch(void *arg0);

void alligator_update(Work15 *arg0) {
    extern void em_util_reset_anim_on_state(void *, u32);
    extern GameState g_game_state;
    extern PlayerArea g_player_actor;

    VECTOR pos;
    SVECTOR6 rot;
    Parts15 *parts = arg0->parts;
    OtherWork **p;

    if (!(g_game_state.s18000.room_flags & 0x20000000)) {
        arg0->hit_zone = 5;
        if (arg0->invuln_flags & 0x7F) {
            arg0->invuln_flags--;
        }
        k_alligator_main_state_tbl[arg0->routine](arg0, arg0->anim_table, arg0->anim_data);
        em_util_reset_anim_on_state(arg0, arg0->saved_routine_word);
        arg0->target_actor = &g_player_actor;
        arg0->saved_routine_word = ((Work15Hdr *)arg0)->routine_word;
        pos.vx = parts->jaw_lower_vec.vx;
        pos.vy = parts->jaw_lower_vec.vy;
        pos.vz = parts->jaw_lower_vec.vz;
        arg0->model_data = parts->jaw_lower_pos;
        arg0->be_flag |= 0x02000000;
        rot.vx = arg0->rot_vec.vx;
        rot.vy = arg0->rot_vec.vy;
        rot.vz = arg0->rot_vec.vz;
        arg0->rot_vec.vx = 0;
        arg0->rot_vec.vy = 0;
        arg0->rot_vec.vz = 0;
        col_update_actor_cylinders(arg0, &pos);
        arg0->rot_vec.vx = rot.vx;
        arg0->rot_vec.vy = rot.vy;
        arg0->rot_vec.vz = rot.vz;
        arg0->be_flag &= ~0x02000000;
        arg0->model_data = &k_gte_identity_mtx;
        arg0->actor_idx = 0xFF;
        for (p = g_player_actor.enemies; p != (OtherWork **)g_game_state.s18000.enemy_list_end; p++) {
            if ((OtherWork *)arg0 != *p && ((*p)->be_flag & 1)) {
                col_actor_vs_actor(*p, arg0);
            }
        }
        alligator_update_canister_bite(arg0);
        alligator_update_jaw_bite(arg0);
        if (arg0->gator_flags & 4) {
            if (arg0->grapple_flag & 4) {
                ik_update_head_look_at(arg0, arg0->rot_vec.vy);
            } else {
                ik_update_head_yaw_only(arg0, arg0->rot_vec.vy);
            }
        }
        parts->jaw_upper_yaw += arg0->jaw_target;
        gte_rot_matrix_yxz(parts->jaw_upper_rot, parts->jaw_upper_mtx);
        parts->jaw_upper_yaw -= arg0->jaw_target;
        parts->jaw_lower_yaw += arg0->jaw_angle;
        gte_rot_matrix_yxz(parts->jaw_lower_rot, parts->jaw_lower_mtx);
        parts->jaw_lower_yaw -= arg0->jaw_angle;
        if (!(arg0->gator_flags & 2)) {
            alligator_check_swallow_range(arg0);
        }
        if ((*arg0->anim_event_flags & 0xF8000000) == 0x28000000) {
            arg0->sub_step = 1;
        }
        alligator_update_blast_rumble(arg0);
        if ((*arg0->anim_event_flags & 0xF8000000) == 0x48000000) {
            arg0->aux_e = 0x37;
        }
        actor_trigger_anim_sfx(arg0);
        if (arg0->aux_e != 0) {
            arg0->aux_e--;
        }
        if (arg0->bite_cooldown != 0) {
            arg0->bite_cooldown--;
        }
        if (arg0->state_cb != 0) {
            arg0->state_cb(arg0);
        }
        if (arg0->aux_f != 0) {
            arg0->aux_f--;
        }
        if (arg0->sfx_flag != 0) {
            arg0->sfx_flag--;
        }
        if (arg0->anim_done_flag != 0) {
            arg0->anim_done_flag--;
        }
        arg0->hit_zone = 6;
    }
}

void alligator_init(Work *arg0, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(Work *, s32, s32, s32);

    extern GState g_game_state;
    extern s32 g_player_actor;

    Part *part = arg0->parts;
    Part *p5;
    u32 i;

    g_game_state.boss_hook_cb = alligator_pl_attack_dispatch;
    arg0->routine = 0x01000000;
    arg0->dmg_scale_c = 0;
    arg0->dmg_scale_b = 0;
    arg0->dmg_scale_a = 0;
    if (g_game_state.sys_flags & 0x20) {
        arg0->hp = k_alligator_hp_easy + 25000;
    } else {
        arg0->hp = k_alligator_hp_normal + 25000;
    }
    arg0->hit_zone = 5;
    arg0->hit_col_ptr = &g_player_actor;
    arg0->grapple_flag = 0;
    p5 = &arg0->parts[5];
    p5->col0_rad_y = 0x14;
    p5->col0_rad_z = 0x14;
    p5->col0_flags_a = 0x230;
    p5->col0_ofs_z = 0;
    p5->col0_rad_x = 0;
    p5->col0_flags_b = 0x138;
    for (i = 0; i < 0x16; i++) {
        part[i].be_flag |= 0x9000;
    }
    g_game_state.pl_anim_event_ptr = arg0->pl_save_x;
    g_game_state.pl_anim_data = arg0->pl_save_z;
    arg0->anim_state = 0x01000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    arg0->chase_dist = 3;
    arg0->col1_ofs_z = 0x1C2;
    arg0->col1_ofs_x = 0x5AA;
    arg0->col1_rad_z = 0x5AA;
    arg0->col1_ofs_y = 0x5AA;
    arg0->col1_flags_a = 0x5AA;
    arg0->gator_flags = 0;
    arg0->gator_phase = 0;
    arg0->turn_target = 0;
    arg0->target_dist = 0;
    arg0->saved_routine_word = 0;
    arg0->jaw_state = 0;
    arg0->retreat_step = 0;
    arg0->canister_state = 0;
    arg0->sub_step = 0;
    arg0->jaw_angle = 0;
    arg0->jaw_target = 0;
    arg0->bite_cooldown = 0;
    arg0->blast_step = 0;
    arg0->sfx_flag = 0;
    arg0->aux_b = 0;
    arg0->aux_c = 0;
    arg0->aux_d = 0;
    arg0->state_cb = 0;
    arg0->aux_f = 0;
    arg0->anim_done_flag = 0;
    arg0->boss_flags = 0;
    arg0->col1_rad_y = 0;
    arg0->col1_rad_x = 0;
    arg0->col1_flags_b = 0x7D0;
    arg0->col3_ofs_z = -0x898;
    arg0->be_flag |= 0x4C;
    arg0->col3_rad_y = 0;
    arg0->col3_ofs_x = 0xAF0;
    arg0->col3_rad_z = 0xAF0;
    arg0->col3_ofs_y = 0xAF0;
    arg0->col3_flags_a = 0xAF0;
    arg0->col2_ofs_z = 0x76C;
    arg0->col2_ofs_x = 0x3B6;
    arg0->col2_rad_z = 0x3B6;
    arg0->col2_ofs_y = 0x3B6;
    arg0->col2_flags_a = 0x3B6;
    arg0->col0_ofs_z = 0xBB8;
    arg0->col0_ofs_x = 0x258;
    arg0->col0_rad_z = 0x258;
    arg0->col0_ofs_y = 0x258;
    arg0->col0_flags_a = 0x258;
    arg0->chase_yaw = 0x44C;
    arg0->col3_rad_x = 0;
    arg0->col3_flags_b = 0x7D0;
    arg0->col2_rad_y = 0;
    arg0->col2_rad_x = 0;
    arg0->col2_flags_b = 0x7D0;
    arg0->col0_rad_y = 0;
    arg0->col0_rad_x = 0;
    arg0->col0_flags_b = 0x7D0;
    arg0->be_flag |= 0x1C000000;
    shadow_alloc_slot(arg0->shadow_work, 0, 0, 0, &arg0->pos_x);
}

void alligator_ai_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 em_util_reset_anim_on_state();

    ((s32 (*)(void *, s32, s32)) (&k_alligator_ai_think_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    em_util_reset_anim_on_state(arg0, (*(s32 *)((s8 *)(arg0) + (0x2BC))));
    (*(s32 *)((s8 *)(arg0) + (0x2BC))) = (s32) (*(s32 *)((s8 *)(arg0) + (4)));
    ((s32 (*)(void *, s32, s32)) (&k_alligator_ai_action_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
}

void alligator_intro_check(void) {

}

void alligator_intro_update(AlligatorIntroActor *arg0) {
    extern s32 em_util_step_anim_move_xz(AlligatorIntroActor *, s32, s32, s32);
    extern AlligatorIntroGameView g_game_state;

    switch (arg0->routine.b.b2) {
    case ALLIGATOR_INTRO_WAIT:
        if (arg0->boss_flags != 0) {
            arg0->routine.b.b2 = 1;
        }
        break;
    case ALLIGATOR_INTRO_EMERGE:
        g_game_state.game_flags |= 0x10;
        g_pad_rumble_stop_req = 1;
        g_game_state.game_flags |= 0x100;
        arg0->gator_flags |= 2;
        if (arg0->anim_frame == 0x46) {
            camutil_switch_camera_cut(0);
        }
        if (em_util_step_anim_move_xz(arg0, 6, 0, 0) != 0) {
            camutil_switch_camera_cut(1);
            arg0->pos_z = -0x52DC;
            arg0->routine.b.b2++;
        }
        break;
    case ALLIGATOR_INTRO_TURN_IN:
        if (em_util_step_anim_move_xz(arg0, 3, 0, 0) != 0) {
            g_game_state.game_flags &= ~0x10;
            g_pad_rumble_stop_req = 1;
            g_game_state.game_flags &= ~0x100;
            arg0->anim_done_flag = 0x6E;
            arg0->routine.w = 0x01010000;
            arg0->gator_flags &= ~2;
            arg0->rot_y += 0x400;
            arg0->gator_flags |= 4;
        }
        break;
    }
}

void alligator_chase_check(AlligatorChaseActor *arg0) {
    extern AlligatorChaseActor g_omodel_slot1;
    extern s32 bitflag_test(void *, s32);

    extern AlligatorChaseGameView g_game_state;

    AlligatorChaseActor *other = &g_omodel_slot1;
    u8 c2;

    alligator_check_bite_trigger(arg0);
    if (arg0->gator_phase == 0 && arg0->pos_x < -0x45D5) {
        arg0->gator_phase = 1;
        arg0->routine.w = 0x01030000;
        arg0->turn_target = 0;
        arg0->target_dist = -0x45D5 - arg0->pos_x;
        return;
    }
    if (arg0->gator_phase == 1) {
        if (arg0->pos_z >= -0x1C9A) {
            arg0->gator_phase = 2;
            arg0->target_dist = 0;
            arg0->routine.w = 0x01030000;
            arg0->turn_target = arg0->pos_z + 0x1C9B;
            return;
        }
        if (arg0->bite_cooldown != 0) {
            return;
        }
        if (bitflag_test(&g_room_flags, 1) != 0 && arg0->canister_state < 2) {
            arg0->grapple_flag |= 4;
            arg0->target_x = arg0->pos_x;
            arg0->target_y = arg0->pos_y - 0x320;
            arg0->target_z = other->pos_z;
        }
        if ((g_game_state.chase_trigger_flag - arg0->pos_z) - 0x2328 < -0x78 && arg0->canister_state == 0) {
            arg0->grapple_flag &= ~4;
        }
        if (bitflag_test(&g_room_flags, 0) != 0) {
            s32 dz = g_game_state.chase_trigger_flag - arg0->pos_z;
            if (dz > 0x2198 && dz < 0x2328 && arg0->canister_state == 0) {
                arg0->canister_state = 1;
                if (arg0->routine.b.b1 == 2) {
                    arg0->routine.w = 0x01010000;
                }
            }
            return;
        }
    }
    c2 = arg0->canister_state;
    if (c2 == 0 || c2 == 7) {
        if (arg0->routine.b.b1 == 1) {
            if (arg0->bite_cooldown != 0) {
                arg0->routine.w = 0x01020000;
            }
            if (arg0->anim_done_flag == 0) {
                if (arg0->gator_flags & 0x20) {
                    if (arg0->chase_timer >= 0x65U) {
                        arg0->routine.w = 0x01020000;
                    }
                } else {
                    if (arg0->chase_timer >= 0x65U) {
                        arg0->routine.w = 0x01020000;
                    }
                }
            }
        } else if (arg0->bite_cooldown == 0) {
            if (c2 != 0 && c2 != 7) {
                arg0->routine.w = 0x01010000;
            }
            if (arg0->chase_timer < 0x5AU) {
                arg0->routine.w = 0x01010000;
            }
            if (arg0->anim_done_flag != 0) {
                arg0->routine.w = 0x01010000;
            }
        }
    }
}

void alligator_walk_update(void *arg0) {
    extern s32 em_util_step_anim_move_xz();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        em_util_step_anim_move_xz(arg0, 0, 0x20, 0);
    }
}

void alligator_check_slow_down(void *arg0) {
    extern AlligatorWalkGameView g_game_state;

    alligator_check_bite_trigger(arg0);
    if (*(u8 *)((u8 *)arg0 + 0x2B6) == 1 && (g_game_state.chase_trigger_flag - *(s32 *)((u8 *)arg0 + 0x30)) < 0x251C) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
    }
    if (*(u32 *)((u8 *)arg0 + 0x28C) < 0x5AU) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
    }
    if (*(u8 *)((u8 *)arg0 + 0x2D4) != 0) {
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
    }
}

void alligator_lunge_crawl_update(void *arg0) {
    extern s32 em_util_step_anim_move_xz();

    if (((*(u8 *)((s8 *)(arg0) + (6))) == 0) && (em_util_step_anim_move_xz(arg0, 1, 4, 0) != 0)) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
    }
}

void alligator_turn_corner_check(void) {

}

void alligator_turn_corner_update(void *arg0) {
    extern f32 sndmgr_queue_actor_sfx();

    extern s32 em_util_step_anim_move_xz();

    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_s0;
    u8 temp_v1;

    alligator_check_bite_trigger(arg0);
    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case ALLIGATOR_TURN_INIT:
        sndmgr_queue_actor_sfx(4, arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case ALLIGATOR_TURN_SWING_A:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C8))) != 0) {
            var_s0 = em_util_step_anim_move_xz(arg0, 2, 0x10, 0) + em_util_step_anim_move_xz(arg0, 2, 0x10, 0);
        } else {
            var_s0 = em_util_step_anim_move_xz(arg0, 2, 0x10, 0);
        }
        (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 1;
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + (var_s0 != 0));
        break;
    case ALLIGATOR_TURN_SWING_B:
        if ((*(u8 *)((s8 *)(arg0) + (0x2C8))) != 0) {
            temp_s0_2 = em_util_step_anim_move_xz(arg0, 3, 0, 0);
            var_s0 = temp_s0_2 + em_util_step_anim_move_xz(arg0, 3, 0, 0);
        } else {
            var_s0 = em_util_step_anim_move_xz(arg0, 3, 0, 0);
        }
        if (((*(u8 *)((s8 *)(arg0) + (0x2B6))) == 2) && ((*(u8 *)((s8 *)(arg0) + (0x1E8))) == 3) && ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) >= 0x72U)) {
            (*(u16 *)((s8 *)(arg0) + (0x2B4))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x2B4))) | 0x10);
        }
        if (var_s0 != 0) {
            (*(s8 *)((s8 *)(arg0) + (0x2C1))) = 0;
            (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x400);
            if ((*(u8 *)((s8 *)(arg0) + (0x2B6))) == 2) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01070000;
                (*(u8 *)((s8 *)(arg0) + (0x2CA))) = 0xFF;
            } else {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            }
        }
        break;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x2B8))) > 0) {
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x28))) + 6);
        (*(s16 *)((s8 *)(arg0) + (0x2B8))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2B8))) - 6);
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x2BA))) > 0) {
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x30))) - 6);
        (*(s16 *)((s8 *)(arg0) + (0x2BA))) = (s16) ((u16) (*(s16 *)((s8 *)(arg0) + (0x2BA))) - 6);
    }
}

void alligator_eat_player_check(void) {

}

void alligator_eat_player_update(AlligatorEatActor *arg0, s32 arg1, s32 arg2) {
    extern s8 g_cam_cut_pending_flag;
    extern s32 bitflag_test(void *, s32);
    extern void actor_apply_grapple_offset(AlligatorEatActor *, s32, s32, s32);

    extern s32 em_util_step_anim_move_xz(AlligatorEatActor *, s32, s32, s32);
    extern AlligatorEatGameView g_game_state;
    extern AlligatorEatActor g_player_actor;

    switch (arg0->routine.b.b2) {
    case ALLIGATOR_EAT_INIT:
        g_game_state.game_flags |= 0x100;
        if ((g_game_state.game_flags & 0x40000000) && bitflag_test(&g_ex_costume_event_flags, 0x10) != 0) {
            camutil_switch_camera_cut(0xE);
        } else {
            camutil_switch_camera_cut(7);
        }
        g_cam_cut_pending_flag = 1;
        g_game_state.cut_trigger_flag = 0;
        arg0->gator_flags |= 2;
        g_player_routine_sub = 0;
        g_game_state.pl_r_no_0 = 5;
        g_game_state.pl_r_no_1 = 0;
        g_game_state.pl_hp = -1;
        arg0->pos_x = -0x5A26;
        arg0->jaw_target = 0;
        arg0->jaw_angle = 0;
        arg0->jaw_state = 0;
        arg0->gator_flags &= ~4;
        g_game_state.pl_grapple_actor = arg0;
        g_game_state.pl_pos_x = arg0->pos_x + 0x2993;
        g_game_state.pl_pos_z = -0x393;
        g_game_state.pl_anim_event_ptr = arg0->pl_save_x;
        g_game_state.pl_anim_data = arg0->pl_save_z;
        arg0->be_flag |= 0x100A;
        g_game_state.pl_be_flag |= 0x1008;
        g_game_state.pl_invuln_flags |= 0x80;
        arg0->routine.b.b2++;
    case ALLIGATOR_EAT_LUNGE:
        em_util_step_anim_move_xz(arg0, 4, 0, 0);
        if (arg0->anim_state.b.b1 == 0xD) {
            g_game_state.sys_flags |= 0x04000100;
            actor_sync_grapple_origin(&g_player_actor, arg1, arg2, 0);
            arg0->routine.b.b2++;
            g_game_state.pl_hp_prev = 1;
            g_game_state.pl_rot_y = arg0->rot_y;
        }
        break;
    case ALLIGATOR_EAT_CHOMP:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        if (em_util_step_anim_move_xz(arg0, 5, 0, 0) != 0) {
            g_game_state.pl_be_flag |= 0x80000;
            arg0->routine.b.b2++;
        }
        break;
    case ALLIGATOR_EAT_HOLD:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        em_util_step_anim_primary(arg0, 0xB, 0, 0);
        break;
    }
}

void alligator_state5_check(void) {

}

void alligator_state5_update(void) {

}

void alligator_state6_check(void) {

}

void alligator_state6_update(void) {

}

void alligator_canister_approach_check(void) {

}

void alligator_canister_approach_update(void *arg0) {
    extern s32 em_util_step_anim_move_xz();
    extern AlligatorBiteTrigGameView g_game_state;

    s32 var_v0;
    u16 temp_a0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case ALLIGATOR_CANISTER_APPROACH_WALK:
        alligator_check_bite_trigger(arg0);
        (*(u8 *)((s8 *)(arg0) + (0x2CA))) = 0xFF;
        em_util_step_anim_move_xz(arg0, 0, 0x20, 0);
        (*(u16 *)((s8 *)(arg0) + (0x2B4))) |= 0x10;
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x1E9))) >= 0x43U) {
            (*(u8 *)((s8 *)(arg0) + (6))) += 1;
            return;
        }
        return;
    case ALLIGATOR_CANISTER_APPROACH_DONE:
        temp_a0 = ((*(u16 *)((s8 *)(arg0) + (0x2B4))) | 2) & 0xFFEF;
        (*(u16 *)((s8 *)(arg0) + (0x2B4))) = temp_a0;
        if (g_game_state.pl_hp < 0) {
            var_v0 = 0x01060000;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x2B4))) = (u16) (temp_a0 | 4);
            var_v0 = 0x01040000;
        }
        (*(s32 *)((s8 *)(arg0) + (4))) = var_v0;
        break;
    }
}

void alligator_check_bite_trigger(void *arg0) {
    extern AlligatorJawBiteGameView g_game_state;

    u8 temp_v1;

    if ((g_game_state.pl_em_id != 0) && !(g_game_state.game_flags & 0x10) && (g_game_state.pl_invuln_flags == 0) && ((*(s8 *)((s8 *)(arg0) + (0x2C0))) == 0) && !((*(u8 *)((s8 *)(arg0) + (0x25C))) & 4) && ((temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x2C2))), (temp_v1 == 0)) || (temp_v1 == 7))) {
        (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 1;
    }
}

void alligator_update_jaw_bite(AlligatorJawBiteActor *arg0) {
    s32 pad[2];

    switch (arg0->jaw_state) {
    case ALLIGATOR_JAW_BITE_IDLE:
        break;
    case ALLIGATOR_JAW_BITE_START:
        arg0->saved_yaw = 0;
        arg0->jaw_state++;
    case ALLIGATOR_JAW_BITE_OPEN_ACCEL:
        arg0->saved_yaw++;
        arg0->jaw_target += alligator_ease_in_delta(4, arg0->saved_yaw, 0x14);
        arg0->jaw_angle += alligator_ease_in_delta(4, arg0->saved_yaw, -0x64);
        if (arg0->saved_yaw == 4) {
            arg0->saved_yaw = 0;
            arg0->jaw_state++;
        }
        break;
    case ALLIGATOR_JAW_BITE_OPEN_DECEL:
        arg0->saved_yaw++;
        arg0->jaw_target += alligator_ease_out_delta(4, arg0->saved_yaw, 0x14);
        arg0->jaw_angle += alligator_ease_out_delta(4, arg0->saved_yaw, -0x64);
        if (arg0->saved_yaw == 4) {
            arg0->saved_yaw = 0;
            arg0->jaw_state++;
        }
        break;
    case ALLIGATOR_JAW_BITE_SNAP_ACCEL:
        arg0->saved_yaw++;
        arg0->jaw_target += alligator_ease_in_delta(3, arg0->saved_yaw, -0x14);
        arg0->jaw_angle += alligator_ease_in_delta(3, arg0->saved_yaw, 0x64);
        if (arg0->saved_yaw == 3) {
            arg0->saved_yaw = 0;
            arg0->jaw_state++;
        }
        alligator_apply_bite_hit(arg0);
        break;
    case ALLIGATOR_JAW_BITE_SNAP_DECEL:
        arg0->saved_yaw++;
        arg0->jaw_target += alligator_ease_out_delta(3, arg0->saved_yaw, -0x14);
        arg0->jaw_angle += alligator_ease_out_delta(3, arg0->saved_yaw, 0x64);
        if (arg0->saved_yaw == 3) {
            arg0->saved_yaw = 0;
            arg0->jaw_state = 0;
        }
        alligator_apply_bite_hit(arg0);
        break;
    }
}

s32 alligator_apply_bite_hit(void *arg0) {
    extern s32 g_player_actor;

    extern s32 actor_turn_toward_yaw();
    extern AlligatorBiteHitGameView g_game_state;
    extern u32 g_player_state_word;

    if (g_game_state.pl_em_id != 0 && g_game_state.pl_invuln_flags == 0) {
        g_game_state.pl_grapple_actor = arg0;
        g_player_state_word = 0x05020000;
        if (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF) {
            g_game_state.pl_r_no_1 += 1;
        }
        if (*(s32 *)((s8 *)arg0 + 0x30) >= -0x2327) {
            if (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF) {
                actor_turn_toward_yaw(&g_player_actor, 0, 0x600);
            } else {
                actor_turn_toward_yaw(&g_player_actor, 0x800, 0x600);
            }
        } else if (*(s32 *)((s8 *)arg0 + 0x28) >= -0x3CEF) {
            if (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF) {
                actor_turn_toward_yaw(&g_player_actor, 0x800, 0x600);
            } else {
                actor_turn_toward_yaw(&g_player_actor, 0, 0x600);
            }
        } else {
            if (actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF) {
                actor_turn_toward_yaw(&g_player_actor, 0xC00, 0x600);
            } else {
                actor_turn_toward_yaw(&g_player_actor, 0x400, 0x600);
            }
        }
        alligator_damage_player((*(u16 *)((s8 *)arg0 + 0x2B4) & 0x20) ? 0x1E : 0x3C);
        *(s8 *)((s8 *)arg0 + 0x2D4) = 0x46;
        *(s8 *)((s8 *)arg0 + 0x2CD) = 0;
        alligator_update_player_bite_blood(arg0);
    }
}

void alligator_check_swallow_range(AlligatorSwallowActor *arg0) {
    extern AlligatorSwallowGameView g_game_state;
    extern s32 g_player_state_word;

    AlligatorPartPos *p;
    s32 dx;
    s32 dz;

    p = arg0->parts;
    if (g_game_state.pl_invuln_flags == 0) {
        dx = g_game_state.pl_pos_x - p->world_x;
        dz = g_game_state.pl_pos_z - p->world_z;
        if (gte_sqrt_u32(dx * dx + dz * dz) < 0x1450) {
            arg0->bite_cooldown = 8;
            arg0->gator_flags |= 2;
            g_game_state.pl_grapple_actor = arg0;
            g_player_state_word = 0x05010000;
            arg0->be_flag |= 0x100A;
            g_game_state.pl_hp = -1;
            g_game_state.pl_be_flag |= 0x1008;
            g_game_state.pl_invuln_flags |= 0x80;
        }
    }
}

s32 alligator_update_canister_bite(AlligatorCanisterActor *arg0) {
    extern void em_util_approach_s32(s32 *, s32, s32);
    extern void bitflag_set(void *, s32);
    extern void camutil_extract_euler_angles(s32 *, s32 *, MATRIX *, SVECTOR *);
    extern Player15 g_omodel_slot1;

    MATRIX mat;
    s32 pad[4];
    SVECTOR sv;
    s32 pad2[2];
    Player15 *p;
    s32 s0;

    s0 = arg0->parts;
    p = &g_omodel_slot1;
    re2_memset(&sv, 0, sizeof(SVECTOR));
    switch (arg0->canister_state) {
    case ALLIGATOR_CANISTER_BITE_IDLE:
        break;
    case ALLIGATOR_CANISTER_BITE_START:
        arg0->canister_timer = 0;
        bitflag_set(&g_room_flags, 0x1D);
        arg0->canister_state++;
    case ALLIGATOR_CANISTER_BITE_GRAB:
        arg0->jaw_target += alligator_ease_in_delta(13, arg0->canister_timer, 240);
        arg0->jaw_angle += alligator_ease_in_delta(13, arg0->canister_timer, -320);
        arg0->canister_timer++;
        if (p->pos_z - arg0->pos_z < 8100) {
            p->pos_z = arg0->pos_z + 8100;
        }
        if (arg0->canister_timer == 13) {
            s32 a0 = s0 + 0x908;
            arg0->canister_timer = 0;
            p->model_data = a0;
            arg0->grapple_flag &= ~4;
            mirror_calc_rel_matrix(a0, &p->world_mtx, &mat);
            p->pos_x = mat.t[0];
            p->pos_y = mat.t[1];
            p->pos_z = mat.t[2];
            p->world_mtx = mat;
            camutil_extract_euler_angles(&p->pos_x, &p->rot_vec, &p->world_mtx, &sv);
            arg0->canister_state++;
        }
        break;
    case ALLIGATOR_CANISTER_BITE_CLAMP_ACCEL:
        arg0->jaw_target += alligator_ease_in_delta(6, arg0->canister_timer, -140);
        arg0->jaw_angle += alligator_ease_in_delta(6, arg0->canister_timer, -60);
        arg0->canister_timer++;
        if (p->pos_x != 1750) {
            em_util_approach_s32(&p->pos_x, 1750, 70);
        }
        if (arg0->canister_timer == 6) {
            arg0->canister_timer = 0;
            arg0->canister_state++;
        }
        break;
    case ALLIGATOR_CANISTER_BITE_CLAMP_DECEL:
        arg0->jaw_target += alligator_ease_out_delta(6, arg0->canister_timer, -140);
        arg0->jaw_angle += alligator_ease_out_delta(6, arg0->canister_timer, -60);
        arg0->canister_timer++;
        if (p->pos_x != 1750) {
            em_util_approach_s32(&p->pos_x, 1750, 145);
        }
        if (p->pos_y != -210) {
            em_util_approach_s32(&p->pos_y, -210, 25);
        }
        if (arg0->canister_timer == 6) {
            arg0->canister_timer = 0;
            arg0->canister_state++;
        }
        break;
    case ALLIGATOR_CANISTER_BITE_SETTLE_ACCEL:
        arg0->jaw_target += alligator_ease_in_delta(7, arg0->canister_timer, 75);
        arg0->jaw_angle += alligator_ease_in_delta(7, arg0->canister_timer, 100);
        arg0->canister_timer++;
        if (p->pos_x != 1750) {
            em_util_approach_s32(&p->pos_x, 1750, 100);
        }
        if (p->pos_y != -210) {
            em_util_approach_s32(&p->pos_y, -210, 55);
        }
        if (arg0->canister_timer == 7) {
            arg0->canister_timer = 0;
            arg0->canister_state++;
        }
        break;
    case ALLIGATOR_CANISTER_BITE_SETTLE_DECEL:
        arg0->jaw_target += alligator_ease_out_delta(7, arg0->canister_timer, 75);
        arg0->jaw_angle += alligator_ease_out_delta(7, arg0->canister_timer, 100);
        arg0->canister_timer++;
        if (arg0->canister_timer == 7) {
            arg0->canister_timer = 0;
            arg0->canister_state++;
        }
        break;
    case ALLIGATOR_CANISTER_BITE_HOLD:
        if (p->pos_x != 1750) {
            em_util_approach_s32(&p->pos_x, 1750, 100);
        }
        if (p->pos_y != -210) {
            em_util_approach_s32(&p->pos_y, -210, 30);
        }
        break;
    }
}

s32 alligator_ease_in_delta(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0) {
        return 0;
    }
    return (arg2 * arg1 * arg1) / (arg0 * arg0) - (arg2 * (arg1 - 1) * (arg1 - 1)) / (arg0 * arg0);
}

s32 alligator_ease_out_delta(s32 arg0, s32 arg1, s32 arg2) {
    s32 t;
    if (arg1 == 0) {
        return arg2;
    }
    t = arg0 - arg1;
    arg1 = t + 1;
    return (arg2 * arg1 * arg1) / (arg0 * arg0) - (arg2 * t * t) / (arg0 * arg0);
}

void alligator_update_blast_rumble(void *arg0) {
    extern s32 pad_rumble_add_ramp();
    extern AlligatorDamageGameView g_game_state;

    switch (*(u8 *)((s8 *)arg0 + 0x2C3)) {
    case ALLIGATOR_RUMBLE_IDLE:
        break;
    case ALLIGATOR_RUMBLE_START:
        pad_rumble_add_ramp(0xA, 0x78, 0x32, 0);
        *(u8 *)((s8 *)arg0 + 0x206) = 2;
        *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
    case ALLIGATOR_RUMBLE_WAIT_FLASH:
        if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
            *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
        }
        break;
    case ALLIGATOR_RUMBLE_FLASH_ON:
        *(u8 *)((s8 *)arg0 + 0x206) = 5;
        g_game_state.game_flags |= 4;
        *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
    case ALLIGATOR_RUMBLE_FLASH_HOLD:
        if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
            *(u8 *)((s8 *)arg0 + 0x206) = 0xA;
            pad_rumble_add_ramp(8, 0x55, 0x28, 0);
            g_game_state.game_flags = (g_game_state.game_flags & ~4) | 8;
            *(u8 *)((s8 *)arg0 + 0x2C3) += 1;
        }
        break;
    case ALLIGATOR_RUMBLE_AFTERSHOCK:
        if (--(*(s8 *)((s8 *)arg0 + 0x206)) == 0) {
            g_game_state.game_flags &= ~8;
            *(u8 *)((s8 *)arg0 + 0x2C3) = 0;
        }
        break;
    }
}

void alligator_select_damage_reaction(void *arg0) {
    extern AlligatorBlastGameView g_game_state;

    if ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x61A8) {
        (*(u16 *)((s8 *)(arg0) + (0x2B4))) |= 0x20;
    }
    if (g_game_state.pl_hp >= 0) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2C2))) == 7) {
            if ((*(u8 *)((s8 *)(arg0) + (0x2CC))) != 1) {
                (*(s8 *)((s8 *)(arg0) + (0x26E))) = 1;
                return;
            }
            (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
            return;
        }
        if (((*(u16 *)((s8 *)(arg0) + (0x2B4))) & 0x10) && (g_game_state.boss_event_flag == 8) && ((*(s16 *)((s8 *)(arg0) + (0x1F2))) < 0x61A8)) {
            if (g_game_state.game_flags & 0x40000000) {
                (*(s16 *)((s8 *)(arg0) + (0x2C4))) = 0;
                (*(s16 *)((s8 *)(arg0) + (0x2C6))) = 0;
                (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 0;
                (*(s8 *)((s8 *)(arg0) + (0x26E))) = 3;
            } else {
                (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 0;
                (*(s8 *)((s8 *)(arg0) + (0x26E))) = 2;
            }
            return;
        }
        if ((*(s8 *)((s8 *)(arg0) + (0x2C1))) == 0) {
            if ((*(u8 *)((s8 *)(arg0) + (0x2CA))) == 0) {
                if ((actor_rand_u8() & 3) == 0) {
                    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 4;
                    (*(u8 *)((s8 *)(arg0) + (0x2CA))) = (actor_rand_u8() & 0x3F) + 0x78;
                    return;
                }
            }
        }
    }
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

s32 alligator_damage_dispatch(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;
    u8 temp_v1;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2CC))) = temp_v0;
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        alligator_select_damage_reaction(arg0);
        temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x1E9)));
        if (temp_v1 >= 2U) {
            (*(u8 *)((s8 *)(arg0) + (0x1E9))) = (u8) (temp_v1 - 2);
        }
    }
    return ((s32 (*)(void *, s32, s32)) (&k_alligator_damage_state_tbl)[(*(u8 *)((s8 *)((void *) arg0) + (0x26E)))])((void *) arg0, arg1, arg2);
}

void alligator_damage_hit_continue(void *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();

    if ((*(u16 *)((s8 *)(arg0) + (0x2CE))) == 0) {
        sndmgr_queue_actor_sfx(5, arg0);
    }
    alligator_spawn_weapon_hit_fx(arg0);
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 1) {
        ((s32 (*)(void *)) (&k_alligator_ai_think_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0);
        ((s32 (*)(void *, s32, s32)) (&k_alligator_ai_action_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])(arg0, arg1, arg2);
    }
}

void alligator_die_canister_blast(AlligatorBlastActor *arg0) {
    extern void actor_apply_local_vel_xz(AlligatorBlastActor *, s32);
    extern void actor_turn_toward_yaw(AlligatorBlastActor *, s32, s32);
    extern void actor_set_defeated_flag(AlligatorBlastActor *);
    extern void em_util_approach_s32(s32 *, s32, s32);
    extern s32 em_util_step_anim_move_xz(AlligatorBlastActor *, s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern void sndmgr_queue_actor_sfx(s32, AlligatorBlastActor *);
    extern void bitflag_set(void *, u32);
    extern s32 bitflag_test(void *, u32);
    extern void camutil_extract_euler_angles(void *, void *, void *, void *);
    extern AlligatorBlastStateView g_game_state;
    extern CutWork g_omodel_slot1;
    extern u8 g_cam_cut_pending_flag;

    AlligatorBlastVec3s sv;
    CutWork *cut = &g_omodel_slot1;
    u8 *parts;

    parts = arg0->parts;
    re2_memset(&sv, 0, 8);
    switch (arg0->r_no_2) {
    case ALLIGATOR_BLAST_DEATH_INIT:
        sndmgr_queue_actor_sfx(4, arg0);
        actor_set_defeated_flag(arg0);
        g_game_state.s18000.game_flags |= 0x100;
        if ((g_game_state.s20000.boss_event_flag == 6 || g_game_state.s20000.boss_event_flag == 0xD) && arg0->pos_z < -0x33F4) {
            arg0->gator_flags |= 0x40;
            g_game_state.s18000.pl_be_flag |= 0x80400;
            camutil_switch_camera_cut(5);
            g_cam_cut_pending_flag = 1;
        } else {
            arg0->gator_flags &= ~0x40;
        }
        g_game_state.s18000.game_flags |= 4;
        arg0->canister_state = 0xD;
        arg0->sub_step = 1;
        arg0->jaw_target = 0;
        arg0->jaw_angle = 0;
        arg0->jaw_state = 0;
        arg0->gator_flags |= 2;
        arg0->be_flag |= 0x80A;
        arg0->invuln_flags |= 0x80;
        arg0->blast_timer = 0xE5E;
        cut->model_data = &k_gte_identity_mtx;
        cut->pos_x = cut->mtx_tx;
        cut->pos_y = cut->mtx_ty;
        cut->pos_z = cut->mtx_tz;
        camutil_extract_euler_angles(&cut->pos_x, &cut->rot_vec, &cut->world_mtx, &sv);
        pad_rumble_add_small(8, 3);
        pad_rumble_add_ramp(0x32, 0xFF, 0, 0);
        omodel_start_shatter(cut);
        alligator_detach_head_part(arg0, parts + 0xA48);
        g_screen_overlay_mode = 4;
        alligator_update_head_blast_gore(arg0);
        alligator_spawn_canister_explosion(arg0, 0);
        sndmgr_queue_sfx_3d(0x020F0001, &arg0->pos_x);
        arg0->sub_timer = 9;
        arg0->blast_step = 1;
        g_alligator_blast_target_yaw = arg0->rot_y + 0xA0;
        if (arg0->rot_y == 0xC00) {
            if (arg0->pos_z >= -0xBB7) {
                arg0->pos_z = -0xBB8;
            }
            if (arg0->anim_state == 2) {
                arg0->rot_y += (arg0->anim_frame << 9) / 150;
            }
            if (arg0->anim_state == 3) {
                arg0->rot_y += ((arg0->anim_frame << 9) / 150) + 0x200;
            }
        }
        if (arg0->pos_x >= -0x5AFE) {
            arg0->pos_z -= 0x3E8;
        }
        arg0->vel_x = -0x1F4;
        arg0->r_no_2++;
        g_alligator_blast_slide_speed = 0x28;
    case ALLIGATOR_BLAST_DEATH_SLIDE:
        if (em_util_step_anim_move_xz(arg0, 9, 0, 0) != 0) {
            if (arg0->gator_flags & 0x40) {
                arg0->gator_flags &= ~0x40;
                if ((g_game_state.s18000.game_flags & 0x40000000) && bitflag_test(&g_ex_costume_event_flags, 0x10U) != 0) {
                    camutil_switch_camera_cut(0xD);
                } else {
                    camutil_switch_camera_cut(6);
                }
                g_cam_cut_pending_flag = 1;
                g_game_state.s18000.pl_be_flag &= ~0x80400;
            }
            arg0->r_no_2++;
        }
        if (arg0->anim_frame == 0x1F) {
            g_game_state.s18000.game_flags |= 4;
            arg0->sub_step = 1;
        }
        if (arg0->sub_timer > 0) {
            arg0->sub_timer--;
        } else {
            cut->be_flag = 0;
        }
        arg0->vel_x += g_alligator_blast_slide_speed;
        if (g_alligator_blast_slide_speed != 0) {
            g_alligator_blast_slide_speed -= 2;
        }
        actor_apply_local_vel_xz(arg0, 0x800);
        if (g_alligator_blast_target_yaw == 0xCA0) {
            if (arg0->pos_x != -0x64C8) {
                em_util_approach_s32(&arg0->pos_x, -0x64C8, 0xC8);
            }
        } else {
            if (arg0->pos_z != 0x258) {
                em_util_approach_s32(&arg0->pos_z, 0x258, 0xC8);
            }
        }
        actor_turn_toward_yaw(arg0, g_alligator_blast_yaw_lo, 0x4B);
        if (arg0->blast_timer >= 0xD97) {
            arg0->blast_timer -= 0x14;
        } else {
            arg0->blast_timer = 0xD96;
        }
        break;
    case ALLIGATOR_BLAST_DEATH_SETTLE:
        arg0->gator_flags &= ~4;
        arg0->r_no_2++;
        break;
    case ALLIGATOR_BLAST_DEATH_DONE:
        arg0->status_flags |= 0x4000;
        bitflag_set(&cut->canister_obj_flag, 0x1EU);
        arg0->jaw_target = 0;
        arg0->jaw_angle = 0;
        arg0->jaw_state = 0;
        g_screen_overlay_mode = 2;
        g_game_state.s18000.game_flags &= ~0x100;
        break;
    }
}

void alligator_retreat_cutscene(AlligatorRetreatActor *arg0) {
    extern s32 em_util_step_anim_move_xz(AlligatorRetreatActor *, s32, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern AlligatorRetreatGameView g_game_state;
    extern u8 g_cam_cut_pending_flag[1];

    switch (arg0->r_no_2) {
    case ALLIGATOR_RETREAT_INIT:
        g_game_state.game_flags |= 0x10;
        g_pad_rumble_stop_req = 1;
        g_game_state.room_flags |= 0x01000000;
        g_game_state.game_flags |= 0x100;
        arg0->invuln_flags |= 0x80;
        arg0->gator_flags |= 2;
        arg0->r_no_2++;
        break;
    case ALLIGATOR_RETREAT_SETUP_CAM:
        if (g_game_state.game_flags & 0x80) {
            break;
        }
        g_game_state.pl_be_flag |= 0x80400;
        camutil_switch_camera_cut(9);
        g_cam_cut_pending_flag[0] = 1;
        if (arg0->retreat_step != 0) {
            arg0->pos_x = -0x4E9D;
            arg0->pos_z = -0x388;
            arg0->rot_y = 0xC00;
        } else {
            arg0->rot_y -= 0x400;
        }
        arg0->r_no_2++;
    case ALLIGATOR_RETREAT_TURN_AWAY:
        if (em_util_step_anim_move_xz(arg0, 7, 0, 0) != 0) {
            arg0->sub_timer = 0;
            arg0->r_no_2++;
            sndmgr_queue_sfx_3d(0x020E0001, &arg0->pos_x);
        }
        break;
    case ALLIGATOR_RETREAT_CRAWL_OUT:
        arg0->sub_timer += em_util_step_anim_move_xz(arg0, 1, 7, 0);
        if (arg0->sub_timer == 4) {
            arg0->gator_flags |= 8;
        }
        if (arg0->sub_timer == 5) {
            arg0->r_no_2++;
            camutil_switch_camera_cut(8);
            g_cam_cut_pending_flag[0] = 1;
            g_game_state.game_flags &= ~0x100;
            g_game_state.game_flags &= ~0x10;
            g_game_state.room_flags &= ~0x01000000;
            arg0->status_flags |= 0x4000;
            g_pad_rumble_stop_req = 1;
            g_game_state.pl_be_flag &= ~0x80400;
            em_util_step_anim_move_xz(arg0, 8, 0, 0);
        }
        break;
    case ALLIGATOR_RETREAT_DONE:
        break;
    }
}

void alligator_die_gunfire(AlligatorGunfireActor *arg0) {
    extern void actor_set_defeated_flag(AlligatorGunfireActor *);
    extern u8 em_util_approach_s32(void *, s32, s32);
    extern s32 em_util_step_anim_move_xz(AlligatorGunfireActor *, s32, s32, s32);
    extern s32 bitflag_test(void *, s32);
    extern AlligatorGunfireGameView g_game_state;
    extern u8 g_cam_cut_pending_flag;

    switch (arg0->state.b.b2) {
    case ALLIGATOR_GUNFIRE_DEATH_INIT:
        actor_set_defeated_flag(arg0);
        g_pad_rumble_stop_req = 1;
        g_game_state.game_flags |= 0x10;
        g_game_state.room_flags |= 0x01000000;
        g_game_state.game_flags |= 0x100;
        arg0->target_x = -0x2420;
        arg0->target_y = -0x708;
        arg0->target_z = 0x3CA;
        arg0->state.b.b3 = 0;
        arg0->invuln_flags |= 0x80;
        arg0->gator_flags |= 2;
        arg0->grapple_flag |= 4;
        arg0->state.b.b2++;
    case ALLIGATOR_GUNFIRE_DEATH_SETUP_CAM:
        if (g_game_state.game_flags & 0x80) {
            return;
        }
        if (arg0->retreat_step != 0) {
            arg0->pos_x = -0x4E9D;
            arg0->pos_z = -0x388;
            arg0->rot_y = 0x1000;
        }
        g_game_state.pl_be_flag |= 0x80400;
        if ((g_game_state.game_flags & 0x40000000) && bitflag_test(&g_ex_costume_event_flags, 0x10) != 0) {
            camutil_switch_camera_cut(0xE);
        } else {
            camutil_switch_camera_cut(7);
        }
        g_cam_cut_pending_flag = 1;
        arg0->state.b.b2++;
    case ALLIGATOR_GUNFIRE_DEATH_COLLAPSE:
        if (arg0->state.b.b3 == 0) {
            arg0->state.b.b3 = em_util_approach_s32(&arg0->pos_z, 0, 0x14);
        }
        if (em_util_step_anim_move_xz(arg0, 8, 0, 0) != 0) {
            arg0->status_flags |= 0x4000;
            camutil_switch_camera_cut(8);
            g_cam_cut_pending_flag = 1;
            g_pad_rumble_stop_req = 1;
            g_game_state.game_flags &= ~0x100;
            g_game_state.game_flags &= ~0x10;
            g_game_state.room_flags &= ~0x01000000;
            g_game_state.pl_be_flag &= ~0x80400;
            arg0->state.w = 0x01060000;
            arg0->col3_ofs_z = -0x7D0;
            arg0->col3_rad_x = 0x1B58;
            arg0->col3_ofs_x = 0x1BEE;
            arg0->col3_rad_z = 0x1BEE;
            arg0->col3_ofs_y = 0x1BEE;
            arg0->col3_flags_a = 0x1BEE;
            arg0->col3_rad_y = 0;
            arg0->col3_flags_b = 0x7D0;
            arg0->col1_ofs_z = -0x96;
            arg0->col1_rad_x = 0x12C0;
            arg0->col1_rad_y = 0;
            arg0->col1_ofs_x = 0x157C;
            arg0->col1_rad_z = 0x157C;
            arg0->col1_flags_b = 0x7D0;
            arg0->col1_ofs_y = 0x157C;
            arg0->col1_flags_a = 0x157C;
        }
        break;
    }
}

void alligator_damage_flinch(void *arg0) {
    extern s32 em_util_step_anim_move_xz();
    extern s32 sndmgr_queue_actor_sfx();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case ALLIGATOR_FLINCH_INIT:
        if ((*(u8 *)((s8 *)(arg0) + (0x2CE))) == 0) {
            sndmgr_queue_actor_sfx(0, arg0);
        }
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        alligator_spawn_weapon_hit_fx(arg0);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + 1);
        
    case ALLIGATOR_FLINCH_ANIM:
        if (em_util_step_anim_move_xz(arg0, 0xA, 3, 0) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        }
        return;
    }
}

void alligator_reset_death_idx(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (0x26E))) = 0;
}

s32 alligator_die_dispatch(s32 arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (5))) != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        alligator_reset_death_idx(arg0);
    }
    return ((s32 (*)(s32, s32, s32)) (&k_alligator_die_state_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void alligator_unused_stub(void) {

}

void alligator_pl_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&k_alligator_die_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void alligator_pl_swallowed(AlligatorPlSwallowActor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_grapple_offset(AlligatorPlSwallowActor *, s32, s32, s32);

    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(AlligatorPlSwallowActor *, s32, s32, s32);
    extern AlligatorPlSwallowGameView g_game_state;

    switch (arg0->r_no_2) {
    case ALLIGATOR_PL_SWALLOW_INIT:
        pad_rumble_add_ramp(0xA, 0x28, 0x96, 0xB);
        pad_rumble_add_small(3, 0x16);
        pad_rumble_add_small(3, 0x1A);
        pad_rumble_add_ramp(0x41, 0xF0, 0x78, 0x15);
        pad_rumble_add_ramp(0xA, 0xF5, 0x46, 0x56);
        pad_rumble_add_ramp(5, 0x46, 0x8C, 0x6A);
        pad_rumble_add_small(3, 0x6E);
        pad_rumble_add_ramp(0x14, 0xFF, 0x78, 0x6C);
        pad_rumble_add_ramp(0x14, 0xBE, 0x64, 0x80);
        pad_rumble_add_ramp(0x91, 0xA0, 0x1E, 0x94);
        arg0->saved_yaw = 0;
        g_game_state.room_flags |= 0x01000000;
        arg0->r_no_2++;
    case ALLIGATOR_PL_SWALLOW_WAIT_BITE:
        arg0->anim_state.b.b1 = 0;
        arg0->anim_state.w = 0x02000300;
        skelanim_step_euler_keyframe(arg0, arg0->anim_table, arg0->anim_data, 0x400);
        if (arg0->saved_yaw != 0) {
            arg0->anim_state.w = 0x01000000;
            arg0->r_no_2++;
        }
        break;
    case ALLIGATOR_PL_SWALLOW_CHOMP:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        if (arg0->anim_state.b.b1 == 3) {
            sndmgr_queue_sfx_3d(0x04020001, arg0->pos_x);
        }
        arg0->r_no_2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        break;
    case ALLIGATOR_PL_SWALLOW_DONE:
        g_game_state.pl_invuln_flags = 0x80;
        break;
    }
}

void alligator_pl_chomped_death(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_turn_toward_yaw();
    extern s32 pad_rumble_add_ramp();
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern AlligatorPlChompGameView g_game_state;

    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x250)));
    switch (temp_v1) {
    case ALLIGATOR_PL_CHOMP_INIT:
        sndmgr_queue_sfx_3d(0x04030001, (u8 *)arg0 + 0x28);
        pad_rumble_add_ramp(0x35, 0xF0, 0x28, 0);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x30000;
        g_game_state.sys_flags |= 0x04000000;
        (*(u8 *)((s8 *)(arg0) + (7))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (6))) += 1;

    case ALLIGATOR_PL_CHOMP_ANIM:
        if ((u8) (*(u8 *)((s8 *)(arg0) + (7))) < 3U) {
            alligator_spawn_chomp_blood((s32) (*(u8 *)((s8 *)(arg0) + (7))));
            (*(u8 *)((s8 *)(arg0) + (7))) += 1;
        }
        actor_turn_toward_yaw(arg0, actor_atan2_xz((s32) (*(s16 *)((s8 *)(temp_s1) + (0x2A))), (s32) (*(s16 *)((s8 *)(temp_s1) + (0x32))), (s32) (*(s16 *)((s8 *)(arg0) + (0x2A))), (s32) (*(s16 *)((s8 *)(arg0) + (0x32)))), 0x80);
        (*(u8 *)((s8 *)(arg0) + (6))) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case ALLIGATOR_PL_CHOMP_DONE:
        break;
    }
}

void alligator_pl_knockback_front(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_s0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case ALLIGATOR_PL_KBF_INIT:
        sndmgr_queue_sfx_3d(0x04010001, (unsigned char *)(arg0) + 0x28);
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x12000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = -0x320;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) | 0x12);

    case ALLIGATOR_PL_KBF_SLIDE:
        if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        actor_apply_local_vel_xz(arg0, 0);
        skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        (*(u16 *)((s8 *)(arg0) + (0x1E0))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1E0))) + 0x96);
        return;
    case ALLIGATOR_PL_KBF_RECOVER_START:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x13000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;

    case ALLIGATOR_PL_KBF_RECOVER_ANIM:
        actor_apply_local_vel_xz(arg0, 0);
        temp_s0 = skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        temp_s0 += skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x400);
        (*(u8 *)((s8 *)(arg0) + (6))) += temp_s0;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) += 0xF;
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) > 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
        }
        return;
    case ALLIGATOR_PL_KBF_DONE:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xED);
        break;
    default:
        return;
    }
}

void alligator_pl_knockback_back(AlligatorPlKnockbackActor *arg0) {
    extern void actor_apply_local_vel_xz(AlligatorPlKnockbackActor *, s32);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(AlligatorPlKnockbackActor *, s32, s32, s32);

    s32 r;

    switch (arg0->routine.b[2]) {
    case ALLIGATOR_PL_KBB_INIT:
        sndmgr_queue_sfx_3d(0x04020001, &arg0->pos_x);
        arg0->anim_state = 0x14000300;
        arg0->routine.b[2] = 1;
        arg0->vel_x = 800;
        arg0->vel_y = 0;
        arg0->vel_z = 0;
        arg0->invuln_flags |= 0x80;
        arg0->grapple_flag |= 0x12;
    case ALLIGATOR_PL_KBB_LAUNCH:
        actor_apply_local_vel_xz(arg0, 0);
        arg0->routine.b[2] += skelanim_step_euler_keyframe(arg0, arg0->kb_vel_x, arg0->kb_vel_z, 0x400);
        do { arg0->vel_x -= 120; } while (0);
        if (((u32)arg0 << 1) & 1U) { arg0->vel_y = 0; }
        if (arg0->vel_x < 0) {
            arg0->vel_x = 0;
        }
        break;
    case ALLIGATOR_PL_KBB_FALL_START:
    case ALLIGATOR_PL_KBB_LAND_START:
        arg0->anim_state = 0x11000300;
        arg0->routine.b[2] = 5;
        arg0->invuln_flags = 0;
    case ALLIGATOR_PL_KBB_GETUP_PREP:
        r = skelanim_step_euler_keyframe(arg0, arg0->kb_vel_x, arg0->kb_vel_z, 0x400);
        r += skelanim_step_euler_keyframe(arg0, arg0->kb_vel_x, arg0->kb_vel_z, 0x400);
        if (r != 0) {
            arg0->routine.b[2] = 6;
            arg0->anim_state = 0x06000300;
        }
        break;
    case ALLIGATOR_PL_KBB_GETUP_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg0->anim_table, arg0->anim_data, 0x10400) != 0) {
            arg0->routine.w = 0x01000000;
            arg0->invuln_flags = 0;
            arg0->grapple_flag &= ~0x12;
        }
        break;
    }
}
