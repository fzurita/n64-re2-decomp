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
    Part *parts;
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
typedef struct AlligatorWork AlligatorWork;
struct AlligatorWork {
    u32 be_flag;
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 action_step;
            u8 action_sub;
        } parts;
    } routine;
    u8 pad_08[0x20];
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
    u8 pad_34[0x32];
    u16 rot_y;
    u8 pad_68[0x178];
    union {
        s16 s;
        u16 u;
    } vel_x;
    s16 vel_y;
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
    u8 pad_1F4[0x12];
    s8 rumble_timer;
    u8 pad_207[0x25];
    s32 kb_anim_seq;
    s32 kb_anim_delta;
    u8 pad_234[0x1C];
    AlligatorWork *target_actor;
    u8 pad_254[8];
    u8 grapple_flag;
    u8 pad_25D[0x11];
    u8 hit_reaction;
    u8 invuln_flags;
    u8 pad_270[0x1C];
    u32 chase_timer;
    u8 pad_290[8];
    s32 prev_routine_word;
    u8 pad_29C[0x18];
    u16 gator_flags;
    u8 gator_phase;
    u8 pad_2B7;
    s16 target_dist;
    s16 turn_target;
    s32 saved_routine_word;
    s8 jaw_state;
    s8 retreat_step;
    u8 canister_state;
    u8 sub_step;
    s16 jaw_angle;
    s16 jaw_target;
    u8 bite_cooldown;
    u8 blast_step;
    u8 sfx_flag;
    u8 aux_b;
    u8 saved_sub_state;
    s8 aux_d;
    union {
        u16 word;
        struct {
            u8 hi;
            u8 lo;
        } bytes;
    } hit_sfx_mute;
    u8 pad_2D0[4];
    u8 anim_done_flag;
};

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
void alligator_check_bite_trigger(AlligatorWork *work);
void alligator_update_jaw_bite(AlligatorJawBiteActor *work);
s32 alligator_apply_bite_hit(AlligatorWork *work);
void alligator_check_swallow_range(AlligatorSwallowActor *work);
s32 alligator_update_canister_bite(AlligatorCanisterActor *work);
s32 alligator_ease_in_delta(s32 total_frames, s32 frame, s32 delta);
s32 alligator_ease_out_delta(s32 total_frames, s32 frame, s32 delta);
void alligator_update_blast_rumble(AlligatorWork *work);
void alligator_pl_attack_dispatch(AlligatorWork *pl);

typedef s32 (*AlligatorExecFn)(void *, s32, s32);
typedef s32 (*AlligatorThinkFn)(void *);
typedef s32 (*AlligatorDieExecFn)(AlligatorWork *, s32, s32);
typedef s32 (*AlligatorVoidFn)(void);

extern u8 g_game_state[];
extern u8 g_omodel_slot1[];
extern u8 g_player_actor[];
extern u32 g_player_state_word;
extern u8 g_cam_cut_pending_flag[1];

extern void actor_apply_grapple_offset(void *, s32, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_set_defeated_flag(void *);
extern void actor_turn_toward_yaw(void *, s32, s32);
extern void bitflag_set(void *, u32);
extern s32 bitflag_test(void *, u32);
extern void camutil_extract_euler_angles(void *, void *, void *, void *);
extern u8 em_util_approach_s32(void *, s32, s32);
extern void em_util_reset_anim_on_state(void *, u32);
extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);

void alligator_update(Work15 *work) {
    VECTOR pos;
    SVECTOR6 rot;
    Parts15 *parts = work->parts;
    OtherWork **p;

    if (!(((GameState *)g_game_state)->s18000.room_flags & 0x20000000)) {
        work->hit_zone = 5;
        if (work->invuln_flags & 0x7F) {
            work->invuln_flags--;
        }
        k_alligator_main_state_tbl[work->routine](work, work->anim_table, work->anim_data);
        em_util_reset_anim_on_state(work, work->saved_routine_word);
        work->target_actor = ((PlayerArea *)g_player_actor);
        work->saved_routine_word = ((Work15Hdr *)work)->routine_word;
        pos.vx = parts->jaw_lower_vec.vx;
        pos.vy = parts->jaw_lower_vec.vy;
        pos.vz = parts->jaw_lower_vec.vz;
        work->model_data = parts->jaw_lower_pos;
        work->be_flag |= 0x02000000;
        rot.vx = work->rot_vec.vx;
        rot.vy = work->rot_vec.vy;
        rot.vz = work->rot_vec.vz;
        work->rot_vec.vx = 0;
        work->rot_vec.vy = 0;
        work->rot_vec.vz = 0;
        col_update_actor_cylinders(work, &pos);
        work->rot_vec.vx = rot.vx;
        work->rot_vec.vy = rot.vy;
        work->rot_vec.vz = rot.vz;
        work->be_flag &= ~0x02000000;
        work->model_data = &k_gte_identity_mtx;
        work->actor_idx = 0xFF;
        for (p = ((PlayerArea *)g_player_actor)->enemies; p != (OtherWork **)((GameState *)g_game_state)->s18000.enemy_list_end; p++) {
            if ((OtherWork *)work != *p && ((*p)->be_flag & 1)) {
                col_actor_vs_actor(*p, work);
            }
        }
        alligator_update_canister_bite(work);
        alligator_update_jaw_bite(work);
        if (work->gator_flags & 4) {
            if (work->grapple_flag & 4) {
                ik_update_head_look_at(work, work->rot_vec.vy);
            } else {
                ik_update_head_yaw_only(work, work->rot_vec.vy);
            }
        }
        parts->jaw_upper_yaw += work->jaw_target;
        gte_rot_matrix_yxz(parts->jaw_upper_rot, parts->jaw_upper_mtx);
        parts->jaw_upper_yaw -= work->jaw_target;
        parts->jaw_lower_yaw += work->jaw_angle;
        gte_rot_matrix_yxz(parts->jaw_lower_rot, parts->jaw_lower_mtx);
        parts->jaw_lower_yaw -= work->jaw_angle;
        if (!(work->gator_flags & 2)) {
            alligator_check_swallow_range(work);
        }
        if ((*work->anim_event_flags & 0xF8000000) == 0x28000000) {
            work->sub_step = 1;
        }
        alligator_update_blast_rumble(work);
        if ((*work->anim_event_flags & 0xF8000000) == 0x48000000) {
            work->aux_e = 0x37;
        }
        actor_trigger_anim_sfx(work);
        if (work->aux_e != 0) {
            work->aux_e--;
        }
        if (work->bite_cooldown != 0) {
            work->bite_cooldown--;
        }
        if (work->state_cb != 0) {
            work->state_cb(work);
        }
        if (work->aux_f != 0) {
            work->aux_f--;
        }
        if (work->sfx_flag != 0) {
            work->sfx_flag--;
        }
        if (work->anim_done_flag != 0) {
            work->anim_done_flag--;
        }
        work->hit_zone = 6;
    }
}

void alligator_init(Work *work, s32 anim_table, s32 anim_data) {
    Part *part = work->parts;
    Part *p5;
    u32 i;

    ((GState *)g_game_state)->boss_hook_cb = alligator_pl_attack_dispatch;
    work->routine = 0x01000000;
    work->dmg_scale_c = 0;
    work->dmg_scale_b = 0;
    work->dmg_scale_a = 0;
    if (((GState *)g_game_state)->sys_flags & 0x20) {
        work->hp = k_alligator_hp_easy + 25000;
    } else {
        work->hp = k_alligator_hp_normal + 25000;
    }
    work->hit_zone = 5;
    work->hit_col_ptr = (s32 *)g_player_actor;
    work->grapple_flag = 0;
    p5 = &work->parts[5];
    p5->col0_rad_y = 0x14;
    p5->col0_rad_z = 0x14;
    p5->col0_flags_a = 0x230;
    p5->col0_ofs_z = 0;
    p5->col0_rad_x = 0;
    p5->col0_flags_b = 0x138;
    for (i = 0; i < 0x16; i++) {
        part[i].be_flag |= 0x9000;
    }
    ((GState *)g_game_state)->pl_anim_event_ptr = work->pl_save_x;
    ((GState *)g_game_state)->pl_anim_data = work->pl_save_z;
    work->anim_state = 0x01000000;
    skelanim_step_euler_keyframe(work, anim_table, anim_data, 0x100);
    work->chase_dist = 3;
    work->col1_ofs_z = 0x1C2;
    work->col1_ofs_x = 0x5AA;
    work->col1_rad_z = 0x5AA;
    work->col1_ofs_y = 0x5AA;
    work->col1_flags_a = 0x5AA;
    work->gator_flags = 0;
    work->gator_phase = 0;
    work->turn_target = 0;
    work->target_dist = 0;
    work->saved_routine_word = 0;
    work->jaw_state = 0;
    work->retreat_step = 0;
    work->canister_state = 0;
    work->sub_step = 0;
    work->jaw_angle = 0;
    work->jaw_target = 0;
    work->bite_cooldown = 0;
    work->blast_step = 0;
    work->sfx_flag = 0;
    work->aux_b = 0;
    work->aux_c = 0;
    work->aux_d = 0;
    work->state_cb = 0;
    work->aux_f = 0;
    work->anim_done_flag = 0;
    work->boss_flags = 0;
    work->col1_rad_y = 0;
    work->col1_rad_x = 0;
    work->col1_flags_b = 0x7D0;
    work->col3_ofs_z = -0x898;
    work->be_flag |= 0x4C;
    work->col3_rad_y = 0;
    work->col3_ofs_x = 0xAF0;
    work->col3_rad_z = 0xAF0;
    work->col3_ofs_y = 0xAF0;
    work->col3_flags_a = 0xAF0;
    work->col2_ofs_z = 0x76C;
    work->col2_ofs_x = 0x3B6;
    work->col2_rad_z = 0x3B6;
    work->col2_ofs_y = 0x3B6;
    work->col2_flags_a = 0x3B6;
    work->col0_ofs_z = 0xBB8;
    work->col0_ofs_x = 0x258;
    work->col0_rad_z = 0x258;
    work->col0_ofs_y = 0x258;
    work->col0_flags_a = 0x258;
    work->chase_yaw = 0x44C;
    work->col3_rad_x = 0;
    work->col3_flags_b = 0x7D0;
    work->col2_rad_y = 0;
    work->col2_rad_x = 0;
    work->col2_flags_b = 0x7D0;
    work->col0_rad_y = 0;
    work->col0_rad_x = 0;
    work->col0_flags_b = 0x7D0;
    work->be_flag |= 0x1C000000;
    shadow_alloc_slot(work->shadow_work, 0, 0, 0, &work->pos_x);
}

void alligator_ai_dispatch(AlligatorWork *work, s32 anim_table, s32 anim_data) {
    ((AlligatorExecFn) (&k_alligator_ai_think_tbl)[work->routine.parts.sub_state])(work, anim_table, anim_data);
    em_util_reset_anim_on_state(work, work->saved_routine_word);
    work->saved_routine_word = work->routine.word;
    ((AlligatorExecFn) (&k_alligator_ai_action_tbl)[work->routine.parts.sub_state])(work, anim_table, anim_data);
}

void alligator_intro_check(void) {
}

void alligator_intro_update(AlligatorIntroActor *work) {
    switch (work->routine.b.b2) {
    case ALLIGATOR_INTRO_WAIT:
        if (work->boss_flags != 0) {
            work->routine.b.b2 = 1;
        }
        break;
    case ALLIGATOR_INTRO_EMERGE:
        ((AlligatorIntroGameView *)g_game_state)->game_flags |= 0x10;
        g_pad_rumble_stop_req = 1;
        ((AlligatorIntroGameView *)g_game_state)->game_flags |= 0x100;
        work->gator_flags |= 2;
        if (work->anim_frame == 0x46) {
            camutil_switch_camera_cut(0);
        }
        if (em_util_step_anim_move_xz(work, 6, 0, 0) != 0) {
            camutil_switch_camera_cut(1);
            work->pos_z = -0x52DC;
            work->routine.b.b2++;
        }
        break;
    case ALLIGATOR_INTRO_TURN_IN:
        if (em_util_step_anim_move_xz(work, 3, 0, 0) != 0) {
            ((AlligatorIntroGameView *)g_game_state)->game_flags &= ~0x10;
            g_pad_rumble_stop_req = 1;
            ((AlligatorIntroGameView *)g_game_state)->game_flags &= ~0x100;
            work->anim_done_flag = 0x6E;
            work->routine.w = 0x01010000;
            work->gator_flags &= ~2;
            work->rot_y += 0x400;
            work->gator_flags |= 4;
        }
        break;
    }
}

void alligator_chase_check(AlligatorChaseActor *work) {
    AlligatorChaseActor *other = ((AlligatorChaseActor *)g_omodel_slot1);
    u8 c2;

    alligator_check_bite_trigger(work);
    if (work->gator_phase == 0 && work->pos_x < -0x45D5) {
        work->gator_phase = 1;
        work->routine.w = 0x01030000;
        work->turn_target = 0;
        work->target_dist = -0x45D5 - work->pos_x;
        return;
    }
    if (work->gator_phase == 1) {
        if (work->pos_z >= -0x1C9A) {
            work->gator_phase = 2;
            work->target_dist = 0;
            work->routine.w = 0x01030000;
            work->turn_target = work->pos_z + 0x1C9B;
            return;
        }
        if (work->bite_cooldown != 0) {
            return;
        }
        if (bitflag_test(&g_room_flags, 1) != 0 && work->canister_state < 2) {
            work->grapple_flag |= 4;
            work->target_x = work->pos_x;
            work->target_y = work->pos_y - 0x320;
            work->target_z = other->pos_z;
        }
        if ((((AlligatorChaseGameView *)g_game_state)->chase_trigger_flag - work->pos_z) - 0x2328 < -0x78 && work->canister_state == 0) {
            work->grapple_flag &= ~4;
        }
        if (bitflag_test(&g_room_flags, 0) != 0) {
            s32 dz = ((AlligatorChaseGameView *)g_game_state)->chase_trigger_flag - work->pos_z;
            if (dz > 0x2198 && dz < 0x2328 && work->canister_state == 0) {
                work->canister_state = 1;
                if (work->routine.b.b1 == 2) {
                    work->routine.w = 0x01010000;
                }
            }
            return;
        }
    }
    c2 = work->canister_state;
    if (c2 == 0 || c2 == 7) {
        if (work->routine.b.b1 == 1) {
            if (work->bite_cooldown != 0) {
                work->routine.w = 0x01020000;
            }
            if (work->anim_done_flag == 0) {
                if (work->gator_flags & 0x20) {
                    if (work->chase_timer >= 0x65U) {
                        work->routine.w = 0x01020000;
                    }
                } else {
                    if (work->chase_timer >= 0x65U) {
                        work->routine.w = 0x01020000;
                    }
                }
            }
        } else if (work->bite_cooldown == 0) {
            if (c2 != 0 && c2 != 7) {
                work->routine.w = 0x01010000;
            }
            if (work->chase_timer < 0x5AU) {
                work->routine.w = 0x01010000;
            }
            if (work->anim_done_flag != 0) {
                work->routine.w = 0x01010000;
            }
        }
    }
}

void alligator_walk_update(AlligatorWork *work) {
    if (work->routine.parts.action_step == 0) {
        em_util_step_anim_move_xz(work, 0, 0x20, 0);
    }
}

void alligator_check_slow_down(AlligatorWork *work) {
    alligator_check_bite_trigger(work);
    if (work->gator_phase == 1 && (((AlligatorWalkGameView *)g_game_state)->chase_trigger_flag - work->pos_z.w) < 0x251C) {
        work->routine.word = 0x01010000;
    }
    if (work->chase_timer < 0x5AU) {
        work->routine.word = 0x01010000;
    }
    if (work->anim_done_flag != 0) {
        work->routine.word = 0x01010000;
    }
}

void alligator_lunge_crawl_update(AlligatorWork *work) {
    if ((work->routine.parts.action_step == 0) && (em_util_step_anim_move_xz(work, 1, 4, 0) != 0)) {
        work->routine.word = 0x01020000;
    }
}

void alligator_turn_corner_check(void) {
}

void alligator_turn_corner_update(AlligatorWork *work) {
    s32 first_step_done;
    s32 anim_done;
    u8 action_step;

    alligator_check_bite_trigger(work);
    action_step = work->routine.parts.action_step;
    switch (action_step) {                              
    case ALLIGATOR_TURN_INIT:
        sndmgr_queue_actor_sfx(4, work);
        work->routine.parts.action_step = (u8) (work->routine.parts.action_step + 1);
        
    case ALLIGATOR_TURN_SWING_A:
        if (work->bite_cooldown != 0) {
            anim_done = em_util_step_anim_move_xz(work, 2, 0x10, 0) + em_util_step_anim_move_xz(work, 2, 0x10, 0);
        } else {
            anim_done = em_util_step_anim_move_xz(work, 2, 0x10, 0);
        }
        work->retreat_step = 1;
        work->routine.parts.action_step = (u8) (work->routine.parts.action_step + (anim_done != 0));
        break;
    case ALLIGATOR_TURN_SWING_B:
        if (work->bite_cooldown != 0) {
            first_step_done = em_util_step_anim_move_xz(work, 3, 0, 0);
            anim_done = first_step_done + em_util_step_anim_move_xz(work, 3, 0, 0);
        } else {
            anim_done = em_util_step_anim_move_xz(work, 3, 0, 0);
        }
        if ((work->gator_phase == 2) && (work->anim_state.bytes.anim_id == 3) && ((u8) work->anim_state.bytes.anim_frame >= 0x72U)) {
            work->gator_flags = (u16) (work->gator_flags | 0x10);
        }
        if (anim_done != 0) {
            work->retreat_step = 0;
            work->rot_y = (u16) (work->rot_y + 0x400);
            if (work->gator_phase == 2) {
                work->routine.word = 0x01070000;
                work->sfx_flag = 0xFF;
            } else {
                work->routine.word = 0x01010000;
            }
        }
        break;
    }
    if (work->target_dist > 0) {
        work->pos_x.w = (s32) (work->pos_x.w + 6);
        work->target_dist = (s16) ((u16) work->target_dist - 6);
    }
    if (work->turn_target > 0) {
        work->pos_z.w = (s32) (work->pos_z.w - 6);
        work->turn_target = (s16) ((u16) work->turn_target - 6);
    }
}

void alligator_eat_player_check(void) {
}

void alligator_eat_player_update(AlligatorEatActor *work, s32 anim_table, s32 anim_data) {
    switch (work->routine.b.b2) {
    case ALLIGATOR_EAT_INIT:
        ((AlligatorEatGameView *)g_game_state)->game_flags |= 0x100;
        if ((((AlligatorEatGameView *)g_game_state)->game_flags & 0x40000000) && bitflag_test(&g_ex_costume_event_flags, 0x10) != 0) {
            camutil_switch_camera_cut(0xE);
        } else {
            camutil_switch_camera_cut(7);
        }
        g_cam_cut_pending_flag[0] = 1;
        ((AlligatorEatGameView *)g_game_state)->cut_trigger_flag = 0;
        work->gator_flags |= 2;
        g_player_routine_sub = 0;
        ((AlligatorEatGameView *)g_game_state)->pl_r_no_0 = 5;
        ((AlligatorEatGameView *)g_game_state)->pl_r_no_1 = 0;
        ((AlligatorEatGameView *)g_game_state)->pl_hp = -1;
        work->pos_x = -0x5A26;
        work->jaw_target = 0;
        work->jaw_angle = 0;
        work->jaw_state = 0;
        work->gator_flags &= ~4;
        ((AlligatorEatGameView *)g_game_state)->pl_grapple_actor = work;
        ((AlligatorEatGameView *)g_game_state)->pl_pos_x = work->pos_x + 0x2993;
        ((AlligatorEatGameView *)g_game_state)->pl_pos_z = -0x393;
        ((AlligatorEatGameView *)g_game_state)->pl_anim_event_ptr = work->pl_save_x;
        ((AlligatorEatGameView *)g_game_state)->pl_anim_data = work->pl_save_z;
        work->be_flag |= 0x100A;
        ((AlligatorEatGameView *)g_game_state)->pl_be_flag |= 0x1008;
        ((AlligatorEatGameView *)g_game_state)->pl_invuln_flags |= 0x80;
        work->routine.b.b2++;
    case ALLIGATOR_EAT_LUNGE:
        em_util_step_anim_move_xz(work, 4, 0, 0);
        if (work->anim_state.b.b1 == 0xD) {
            ((AlligatorEatGameView *)g_game_state)->sys_flags |= 0x04000100;
            actor_sync_grapple_origin(((AlligatorEatActor *)g_player_actor), anim_table, anim_data, 0);
            work->routine.b.b2++;
            ((AlligatorEatGameView *)g_game_state)->pl_hp_prev = 1;
            ((AlligatorEatGameView *)g_game_state)->pl_rot_y = work->rot_y;
        }
        break;
    case ALLIGATOR_EAT_CHOMP:
        actor_apply_grapple_offset(work, anim_table, anim_data, 0);
        if (em_util_step_anim_move_xz(work, 5, 0, 0) != 0) {
            ((AlligatorEatGameView *)g_game_state)->pl_be_flag |= 0x80000;
            work->routine.b.b2++;
        }
        break;
    case ALLIGATOR_EAT_HOLD:
        actor_apply_grapple_offset(work, anim_table, anim_data, 0);
        em_util_step_anim_primary(work, 0xB, 0, 0);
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

void alligator_canister_approach_update(AlligatorWork *work) {
    s32 next_routine;
    u16 gator_flags;
    u8 action_step;

    action_step = work->routine.parts.action_step;
    switch (action_step) {
    case ALLIGATOR_CANISTER_APPROACH_WALK:
        alligator_check_bite_trigger(work);
        work->sfx_flag = 0xFF;
        em_util_step_anim_move_xz(work, 0, 0x20, 0);
        work->gator_flags |= 0x10;
        if ((u8) work->anim_state.bytes.anim_frame >= 0x43U) {
            work->routine.parts.action_step += 1;
            return;
        }
        return;
    case ALLIGATOR_CANISTER_APPROACH_DONE:
        gator_flags = (work->gator_flags | 2) & 0xFFEF;
        work->gator_flags = gator_flags;
        if (((AlligatorBiteTrigGameView *)g_game_state)->pl_hp < 0) {
            next_routine = 0x01060000;
        } else {
            work->gator_flags = (u16) (gator_flags | 4);
            next_routine = 0x01040000;
        }
        work->routine.word = next_routine;
        break;
    }
}

void alligator_check_bite_trigger(AlligatorWork *work) {
    u8 canister_state;

    if ((((AlligatorJawBiteGameView *)g_game_state)->pl_em_id != 0) && !(((AlligatorJawBiteGameView *)g_game_state)->game_flags & 0x10) && (((AlligatorJawBiteGameView *)g_game_state)->pl_invuln_flags == 0) && (work->jaw_state == 0) && !(work->grapple_flag & 4) && ((canister_state = work->canister_state, (canister_state == 0)) || (canister_state == 7))) {
        work->jaw_state = 1;
    }
}

void alligator_update_jaw_bite(AlligatorJawBiteActor *work) {
    s32 pad[2];

    switch (work->jaw_state) {
    case ALLIGATOR_JAW_BITE_IDLE:
        break;
    case ALLIGATOR_JAW_BITE_START:
        work->saved_yaw = 0;
        work->jaw_state++;
    case ALLIGATOR_JAW_BITE_OPEN_ACCEL:
        work->saved_yaw++;
        work->jaw_target += alligator_ease_in_delta(4, work->saved_yaw, 0x14);
        work->jaw_angle += alligator_ease_in_delta(4, work->saved_yaw, -0x64);
        if (work->saved_yaw == 4) {
            work->saved_yaw = 0;
            work->jaw_state++;
        }
        break;
    case ALLIGATOR_JAW_BITE_OPEN_DECEL:
        work->saved_yaw++;
        work->jaw_target += alligator_ease_out_delta(4, work->saved_yaw, 0x14);
        work->jaw_angle += alligator_ease_out_delta(4, work->saved_yaw, -0x64);
        if (work->saved_yaw == 4) {
            work->saved_yaw = 0;
            work->jaw_state++;
        }
        break;
    case ALLIGATOR_JAW_BITE_SNAP_ACCEL:
        work->saved_yaw++;
        work->jaw_target += alligator_ease_in_delta(3, work->saved_yaw, -0x14);
        work->jaw_angle += alligator_ease_in_delta(3, work->saved_yaw, 0x64);
        if (work->saved_yaw == 3) {
            work->saved_yaw = 0;
            work->jaw_state++;
        }
        alligator_apply_bite_hit(work);
        break;
    case ALLIGATOR_JAW_BITE_SNAP_DECEL:
        work->saved_yaw++;
        work->jaw_target += alligator_ease_out_delta(3, work->saved_yaw, -0x14);
        work->jaw_angle += alligator_ease_out_delta(3, work->saved_yaw, 0x64);
        if (work->saved_yaw == 3) {
            work->saved_yaw = 0;
            work->jaw_state = 0;
        }
        alligator_apply_bite_hit(work);
        break;
    }
}

s32 alligator_apply_bite_hit(AlligatorWork *work) {
    if (((AlligatorBiteHitGameView *)g_game_state)->pl_em_id != 0 &&((AlligatorBiteHitGameView *)g_game_state)->pl_invuln_flags == 0) {
        ((AlligatorBiteHitGameView *)g_game_state)->pl_grapple_actor = work;
        g_player_state_word = 0x05020000;
        if (actor_same_facing_hemi(work, (s32 *)g_player_actor) & 0xFF) {
            ((AlligatorBiteHitGameView *)g_game_state)->pl_r_no_1 += 1;
        }
        if (work->pos_z.w >= -0x2327) {
            if (actor_same_facing_hemi(work, (s32 *)g_player_actor) & 0xFF) {
                actor_turn_toward_yaw((s32 *)g_player_actor, 0, 0x600);
            } else {
                actor_turn_toward_yaw((s32 *)g_player_actor, 0x800, 0x600);
            }
        } else if (work->pos_x.w >= -0x3CEF) {
            if (actor_same_facing_hemi(work, (s32 *)g_player_actor) & 0xFF) {
                actor_turn_toward_yaw((s32 *)g_player_actor, 0x800, 0x600);
            } else {
                actor_turn_toward_yaw((s32 *)g_player_actor, 0, 0x600);
            }
        } else {
            if (actor_same_facing_hemi(work, (s32 *)g_player_actor) & 0xFF) {
                actor_turn_toward_yaw((s32 *)g_player_actor, 0xC00, 0x600);
            } else {
                actor_turn_toward_yaw((s32 *)g_player_actor, 0x400, 0x600);
            }
        }
        alligator_damage_player((work->gator_flags & 0x20) ? 0x1E : 0x3C);
        work->anim_done_flag = 0x46;
        work->aux_d = 0;
        alligator_update_player_bite_blood(work);
    }
}

void alligator_check_swallow_range(AlligatorSwallowActor *work) {
    AlligatorPartPos *p;
    s32 dx;
    s32 dz;

    p = work->parts;
    if (((AlligatorSwallowGameView *)g_game_state)->pl_invuln_flags == 0) {
        dx = ((AlligatorSwallowGameView *)g_game_state)->pl_pos_x - p->world_x;
        dz = ((AlligatorSwallowGameView *)g_game_state)->pl_pos_z - p->world_z;
        if (gte_sqrt_u32(dx * dx + dz * dz) < 0x1450) {
            work->bite_cooldown = 8;
            work->gator_flags |= 2;
            ((AlligatorSwallowGameView *)g_game_state)->pl_grapple_actor = work;
            g_player_state_word = 0x05010000;
            work->be_flag |= 0x100A;
            ((AlligatorSwallowGameView *)g_game_state)->pl_hp = -1;
            ((AlligatorSwallowGameView *)g_game_state)->pl_be_flag |= 0x1008;
            ((AlligatorSwallowGameView *)g_game_state)->pl_invuln_flags |= 0x80;
        }
    }
}

s32 alligator_update_canister_bite(AlligatorCanisterActor *work) {
    MATRIX mat;
    s32 pad[4];
    SVECTOR sv;
    s32 pad2[2];
    Player15 *p;
    s32 s0;

    s0 = work->parts;
    p = ((Player15 *)g_omodel_slot1);
    re2_memset(&sv, 0, sizeof(SVECTOR));
    switch (work->canister_state) {
    case ALLIGATOR_CANISTER_BITE_IDLE:
        break;
    case ALLIGATOR_CANISTER_BITE_START:
        work->canister_timer = 0;
        bitflag_set(&g_room_flags, 0x1D);
        work->canister_state++;
    case ALLIGATOR_CANISTER_BITE_GRAB:
        work->jaw_target += alligator_ease_in_delta(13, work->canister_timer, 240);
        work->jaw_angle += alligator_ease_in_delta(13, work->canister_timer, -320);
        work->canister_timer++;
        if (p->pos_z - work->pos_z < 8100) {
            p->pos_z = work->pos_z + 8100;
        }
        if (work->canister_timer == 13) {
            s32 a0 = s0 + 0x908;
            work->canister_timer = 0;
            p->model_data = a0;
            work->grapple_flag &= ~4;
            mirror_calc_rel_matrix(a0, &p->world_mtx, &mat);
            p->pos_x = mat.t[0];
            p->pos_y = mat.t[1];
            p->pos_z = mat.t[2];
            p->world_mtx = mat;
            camutil_extract_euler_angles(&p->pos_x, &p->rot_vec, &p->world_mtx, &sv);
            work->canister_state++;
        }
        break;
    case ALLIGATOR_CANISTER_BITE_CLAMP_ACCEL:
        work->jaw_target += alligator_ease_in_delta(6, work->canister_timer, -140);
        work->jaw_angle += alligator_ease_in_delta(6, work->canister_timer, -60);
        work->canister_timer++;
        if (p->pos_x != 1750) {
            em_util_approach_s32(&p->pos_x, 1750, 70);
        }
        if (work->canister_timer == 6) {
            work->canister_timer = 0;
            work->canister_state++;
        }
        break;
    case ALLIGATOR_CANISTER_BITE_CLAMP_DECEL:
        work->jaw_target += alligator_ease_out_delta(6, work->canister_timer, -140);
        work->jaw_angle += alligator_ease_out_delta(6, work->canister_timer, -60);
        work->canister_timer++;
        if (p->pos_x != 1750) {
            em_util_approach_s32(&p->pos_x, 1750, 145);
        }
        if (p->pos_y != -210) {
            em_util_approach_s32(&p->pos_y, -210, 25);
        }
        if (work->canister_timer == 6) {
            work->canister_timer = 0;
            work->canister_state++;
        }
        break;
    case ALLIGATOR_CANISTER_BITE_SETTLE_ACCEL:
        work->jaw_target += alligator_ease_in_delta(7, work->canister_timer, 75);
        work->jaw_angle += alligator_ease_in_delta(7, work->canister_timer, 100);
        work->canister_timer++;
        if (p->pos_x != 1750) {
            em_util_approach_s32(&p->pos_x, 1750, 100);
        }
        if (p->pos_y != -210) {
            em_util_approach_s32(&p->pos_y, -210, 55);
        }
        if (work->canister_timer == 7) {
            work->canister_timer = 0;
            work->canister_state++;
        }
        break;
    case ALLIGATOR_CANISTER_BITE_SETTLE_DECEL:
        work->jaw_target += alligator_ease_out_delta(7, work->canister_timer, 75);
        work->jaw_angle += alligator_ease_out_delta(7, work->canister_timer, 100);
        work->canister_timer++;
        if (work->canister_timer == 7) {
            work->canister_timer = 0;
            work->canister_state++;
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

s32 alligator_ease_in_delta(s32 total_frames, s32 frame, s32 delta) {
    if (frame == 0) {
        return 0;
    }
    return (delta * frame * frame) / (total_frames * total_frames) - (delta * (frame - 1) * (frame - 1)) / (total_frames * total_frames);
}

s32 alligator_ease_out_delta(s32 total_frames, s32 frame, s32 delta) {
    s32 t;
    if (frame == 0) {
        return delta;
    }
    t = total_frames - frame;
    frame = t + 1;
    return (delta * frame * frame) / (total_frames * total_frames) - (delta * t * t) / (total_frames * total_frames);
}

void alligator_update_blast_rumble(AlligatorWork *work) {
    switch (work->sub_step) {
    case ALLIGATOR_RUMBLE_IDLE:
        break;
    case ALLIGATOR_RUMBLE_START:
        pad_rumble_add_ramp(0xA, 0x78, 0x32, 0);
        work->rumble_timer = 2;
        work->sub_step += 1;
    case ALLIGATOR_RUMBLE_WAIT_FLASH:
        if (--work->rumble_timer == 0) {
            work->sub_step += 1;
        }
        break;
    case ALLIGATOR_RUMBLE_FLASH_ON:
        work->rumble_timer = 5;
        ((AlligatorDamageGameView *)g_game_state)->game_flags |= 4;
        work->sub_step += 1;
    case ALLIGATOR_RUMBLE_FLASH_HOLD:
        if (--work->rumble_timer == 0) {
            work->rumble_timer = 0xA;
            pad_rumble_add_ramp(8, 0x55, 0x28, 0);
            ((AlligatorDamageGameView *)g_game_state)->game_flags = (((AlligatorDamageGameView *)g_game_state)->game_flags & ~4) | 8;
            work->sub_step += 1;
        }
        break;
    case ALLIGATOR_RUMBLE_AFTERSHOCK:
        if (--work->rumble_timer == 0) {
            ((AlligatorDamageGameView *)g_game_state)->game_flags &= ~8;
            work->sub_step = 0;
        }
        break;
    }
}

void alligator_select_damage_reaction(AlligatorWork *work) {
    if (work->hp < 0x61A8) {
        work->gator_flags |= 0x20;
    }
    if (((AlligatorBlastGameView *)g_game_state)->pl_hp >= 0) {
        if (work->canister_state == 7) {
            if (work->saved_sub_state != 1) {
                work->hit_reaction = 1;
                return;
            }
            work->hit_reaction = 0;
            return;
        }
        if ((work->gator_flags & 0x10) && (((AlligatorBlastGameView *)g_game_state)->boss_event_flag == 8) && (work->hp < 0x61A8)) {
            if (((AlligatorBlastGameView *)g_game_state)->game_flags & 0x40000000) {
                work->jaw_angle = 0;
                work->jaw_target = 0;
                work->jaw_state = 0;
                work->hit_reaction = 3;
            } else {
                work->jaw_state = 0;
                work->hit_reaction = 2;
            }
            return;
        }
        if (work->retreat_step == 0) {
            if (work->sfx_flag == 0) {
                if ((actor_rand_u8() & 3) == 0) {
                    work->hit_reaction = 4;
                    work->sfx_flag = (actor_rand_u8() & 0x3F) + 0x78;
                    return;
                }
            }
        }
    }
    work->hit_reaction = 0;
}

s32 alligator_damage_dispatch(AlligatorWork *work, s32 anim_table, s32 anim_data) {
    u8 sub_state;
    u8 anim_frame;

    sub_state = work->routine.parts.sub_state;
    if (sub_state != 0xFF) {
        work->saved_sub_state = sub_state;
        work->routine.parts.sub_state = 0xFFU;
        alligator_select_damage_reaction(work);
        anim_frame = work->anim_state.bytes.anim_frame;
        if (anim_frame >= 2U) {
            work->anim_state.bytes.anim_frame = (u8) (anim_frame - 2);
        }
    }
    return ((AlligatorExecFn) (&k_alligator_damage_state_tbl)[work->hit_reaction])((void *) work, anim_table, anim_data);
}

void alligator_damage_hit_continue(AlligatorWork *work, s32 anim_table, s32 anim_data) {
    if (work->hit_sfx_mute.word == 0) {
        sndmgr_queue_actor_sfx(5, work);
    }
    alligator_spawn_weapon_hit_fx(work);
    work->routine.word = work->prev_routine_word;
    if (work->routine.parts.main_state == 1) {
        ((AlligatorThinkFn) (&k_alligator_ai_think_tbl)[work->routine.parts.sub_state])(work);
        ((AlligatorExecFn) (&k_alligator_ai_action_tbl)[work->routine.parts.sub_state])(work, anim_table, anim_data);
    }
}

void alligator_die_canister_blast(AlligatorBlastActor *work) {
    AlligatorBlastVec3s sv;
    CutWork *cut = ((CutWork *)g_omodel_slot1);
    Part *parts;

    parts = work->parts;
    re2_memset(&sv, 0, 8);
    switch (work->r_no_2) {
    case ALLIGATOR_BLAST_DEATH_INIT:
        sndmgr_queue_actor_sfx(4, work);
        actor_set_defeated_flag(work);
        ((AlligatorBlastStateView *)g_game_state)->s18000.game_flags |= 0x100;
        if ((((AlligatorBlastStateView *)g_game_state)->s20000.boss_event_flag == 6 || ((AlligatorBlastStateView *)g_game_state)->s20000.boss_event_flag == 0xD) && work->pos_z < -0x33F4) {
            work->gator_flags |= 0x40;
            ((AlligatorBlastStateView *)g_game_state)->s18000.pl_be_flag |= 0x80400;
            camutil_switch_camera_cut(5);
            g_cam_cut_pending_flag[0] = 1;
        } else {
            work->gator_flags &= ~0x40;
        }
        ((AlligatorBlastStateView *)g_game_state)->s18000.game_flags |= 4;
        work->canister_state = 0xD;
        work->sub_step = 1;
        work->jaw_target = 0;
        work->jaw_angle = 0;
        work->jaw_state = 0;
        work->gator_flags |= 2;
        work->be_flag |= 0x80A;
        work->invuln_flags |= 0x80;
        work->blast_timer = 0xE5E;
        cut->model_data = &k_gte_identity_mtx;
        cut->pos_x = cut->mtx_tx;
        cut->pos_y = cut->mtx_ty;
        cut->pos_z = cut->mtx_tz;
        camutil_extract_euler_angles(&cut->pos_x, &cut->rot_vec, &cut->world_mtx, &sv);
        pad_rumble_add_small(8, 3);
        pad_rumble_add_ramp(0x32, 0xFF, 0, 0);
        omodel_start_shatter(cut);
        alligator_detach_head_part(work, &parts[7]);
        g_screen_overlay_mode = 4;
        alligator_update_head_blast_gore(work);
        alligator_spawn_canister_explosion(work, 0);
        sndmgr_queue_sfx_3d(0x020F0001, &work->pos_x);
        work->sub_timer = 9;
        work->blast_step = 1;
        g_alligator_blast_target_yaw = work->rot_y + 0xA0;
        if (work->rot_y == 0xC00) {
            if (work->pos_z >= -0xBB7) {
                work->pos_z = -0xBB8;
            }
            if (work->anim_state == 2) {
                work->rot_y += (work->anim_frame << 9) / 150;
            }
            if (work->anim_state == 3) {
                work->rot_y += ((work->anim_frame << 9) / 150) + 0x200;
            }
        }
        if (work->pos_x >= -0x5AFE) {
            work->pos_z -= 0x3E8;
        }
        work->vel_x = -0x1F4;
        work->r_no_2++;
        g_alligator_blast_slide_speed = 0x28;
    case ALLIGATOR_BLAST_DEATH_SLIDE:
        if (em_util_step_anim_move_xz(work, 9, 0, 0) != 0) {
            if (work->gator_flags & 0x40) {
                work->gator_flags &= ~0x40;
                if ((((AlligatorBlastStateView *)g_game_state)->s18000.game_flags & 0x40000000) && bitflag_test(&g_ex_costume_event_flags, 0x10U) != 0) {
                    camutil_switch_camera_cut(0xD);
                } else {
                    camutil_switch_camera_cut(6);
                }
                g_cam_cut_pending_flag[0] = 1;
                ((AlligatorBlastStateView *)g_game_state)->s18000.pl_be_flag &= ~0x80400;
            }
            work->r_no_2++;
        }
        if (work->anim_frame == 0x1F) {
            ((AlligatorBlastStateView *)g_game_state)->s18000.game_flags |= 4;
            work->sub_step = 1;
        }
        if (work->sub_timer > 0) {
            work->sub_timer--;
        } else {
            cut->be_flag = 0;
        }
        work->vel_x += g_alligator_blast_slide_speed;
        if (g_alligator_blast_slide_speed != 0) {
            g_alligator_blast_slide_speed -= 2;
        }
        actor_apply_local_vel_xz(work, 0x800);
        if (g_alligator_blast_target_yaw == 0xCA0) {
            if (work->pos_x != -0x64C8) {
                em_util_approach_s32(&work->pos_x, -0x64C8, 0xC8);
            }
        } else {
            if (work->pos_z != 0x258) {
                em_util_approach_s32(&work->pos_z, 0x258, 0xC8);
            }
        }
        actor_turn_toward_yaw(work, g_alligator_blast_yaw_lo, 0x4B);
        if (work->blast_timer >= 0xD97) {
            work->blast_timer -= 0x14;
        } else {
            work->blast_timer = 0xD96;
        }
        break;
    case ALLIGATOR_BLAST_DEATH_SETTLE:
        work->gator_flags &= ~4;
        work->r_no_2++;
        break;
    case ALLIGATOR_BLAST_DEATH_DONE:
        work->status_flags |= 0x4000;
        bitflag_set(&cut->canister_obj_flag, 0x1EU);
        work->jaw_target = 0;
        work->jaw_angle = 0;
        work->jaw_state = 0;
        g_screen_overlay_mode = 2;
        ((AlligatorBlastStateView *)g_game_state)->s18000.game_flags &= ~0x100;
        break;
    }
}

void alligator_retreat_cutscene(AlligatorRetreatActor *work) {
    switch (work->r_no_2) {
    case ALLIGATOR_RETREAT_INIT:
        ((AlligatorRetreatGameView *)g_game_state)->game_flags |= 0x10;
        g_pad_rumble_stop_req = 1;
        ((AlligatorRetreatGameView *)g_game_state)->room_flags |= 0x01000000;
        ((AlligatorRetreatGameView *)g_game_state)->game_flags |= 0x100;
        work->invuln_flags |= 0x80;
        work->gator_flags |= 2;
        work->r_no_2++;
        break;
    case ALLIGATOR_RETREAT_SETUP_CAM:
        if (((AlligatorRetreatGameView *)g_game_state)->game_flags & 0x80) {
            break;
        }
        ((AlligatorRetreatGameView *)g_game_state)->pl_be_flag |= 0x80400;
        camutil_switch_camera_cut(9);
        g_cam_cut_pending_flag[0] = 1;
        if (work->retreat_step != 0) {
            work->pos_x = -0x4E9D;
            work->pos_z = -0x388;
            work->rot_y = 0xC00;
        } else {
            work->rot_y -= 0x400;
        }
        work->r_no_2++;
    case ALLIGATOR_RETREAT_TURN_AWAY:
        if (em_util_step_anim_move_xz(work, 7, 0, 0) != 0) {
            work->sub_timer = 0;
            work->r_no_2++;
            sndmgr_queue_sfx_3d(0x020E0001, &work->pos_x);
        }
        break;
    case ALLIGATOR_RETREAT_CRAWL_OUT:
        work->sub_timer += em_util_step_anim_move_xz(work, 1, 7, 0);
        if (work->sub_timer == 4) {
            work->gator_flags |= 8;
        }
        if (work->sub_timer == 5) {
            work->r_no_2++;
            camutil_switch_camera_cut(8);
            g_cam_cut_pending_flag[0] = 1;
            ((AlligatorRetreatGameView *)g_game_state)->game_flags &= ~0x100;
            ((AlligatorRetreatGameView *)g_game_state)->game_flags &= ~0x10;
            ((AlligatorRetreatGameView *)g_game_state)->room_flags &= ~0x01000000;
            work->status_flags |= 0x4000;
            g_pad_rumble_stop_req = 1;
            ((AlligatorRetreatGameView *)g_game_state)->pl_be_flag &= ~0x80400;
            em_util_step_anim_move_xz(work, 8, 0, 0);
        }
        break;
    case ALLIGATOR_RETREAT_DONE:
        break;
    }
}

void alligator_die_gunfire(AlligatorGunfireActor *work) {
    switch (work->state.b.b2) {
    case ALLIGATOR_GUNFIRE_DEATH_INIT:
        actor_set_defeated_flag(work);
        g_pad_rumble_stop_req = 1;
        ((AlligatorGunfireGameView *)g_game_state)->game_flags |= 0x10;
        ((AlligatorGunfireGameView *)g_game_state)->room_flags |= 0x01000000;
        ((AlligatorGunfireGameView *)g_game_state)->game_flags |= 0x100;
        work->target_x = -0x2420;
        work->target_y = -0x708;
        work->target_z = 0x3CA;
        work->state.b.b3 = 0;
        work->invuln_flags |= 0x80;
        work->gator_flags |= 2;
        work->grapple_flag |= 4;
        work->state.b.b2++;
    case ALLIGATOR_GUNFIRE_DEATH_SETUP_CAM:
        if (((AlligatorGunfireGameView *)g_game_state)->game_flags & 0x80) {
            return;
        }
        if (work->retreat_step != 0) {
            work->pos_x = -0x4E9D;
            work->pos_z = -0x388;
            work->rot_y = 0x1000;
        }
        ((AlligatorGunfireGameView *)g_game_state)->pl_be_flag |= 0x80400;
        if ((((AlligatorGunfireGameView *)g_game_state)->game_flags & 0x40000000) && bitflag_test(&g_ex_costume_event_flags, 0x10) != 0) {
            camutil_switch_camera_cut(0xE);
        } else {
            camutil_switch_camera_cut(7);
        }
        g_cam_cut_pending_flag[0] = 1;
        work->state.b.b2++;
    case ALLIGATOR_GUNFIRE_DEATH_COLLAPSE:
        if (work->state.b.b3 == 0) {
            work->state.b.b3 = em_util_approach_s32(&work->pos_z, 0, 0x14);
        }
        if (em_util_step_anim_move_xz(work, 8, 0, 0) != 0) {
            work->status_flags |= 0x4000;
            camutil_switch_camera_cut(8);
            g_cam_cut_pending_flag[0] = 1;
            g_pad_rumble_stop_req = 1;
            ((AlligatorGunfireGameView *)g_game_state)->game_flags &= ~0x100;
            ((AlligatorGunfireGameView *)g_game_state)->game_flags &= ~0x10;
            ((AlligatorGunfireGameView *)g_game_state)->room_flags &= ~0x01000000;
            ((AlligatorGunfireGameView *)g_game_state)->pl_be_flag &= ~0x80400;
            work->state.w = 0x01060000;
            work->col3_ofs_z = -0x7D0;
            work->col3_rad_x = 0x1B58;
            work->col3_ofs_x = 0x1BEE;
            work->col3_rad_z = 0x1BEE;
            work->col3_ofs_y = 0x1BEE;
            work->col3_flags_a = 0x1BEE;
            work->col3_rad_y = 0;
            work->col3_flags_b = 0x7D0;
            work->col1_ofs_z = -0x96;
            work->col1_rad_x = 0x12C0;
            work->col1_rad_y = 0;
            work->col1_ofs_x = 0x157C;
            work->col1_rad_z = 0x157C;
            work->col1_flags_b = 0x7D0;
            work->col1_ofs_y = 0x157C;
            work->col1_flags_a = 0x157C;
        }
        break;
    }
}

void alligator_damage_flinch(AlligatorWork *work) {
    u8 action_step;

    action_step = work->routine.parts.action_step;
    switch (action_step) {                              
    case ALLIGATOR_FLINCH_INIT:
        if (work->hit_sfx_mute.bytes.hi == 0) {
            sndmgr_queue_actor_sfx(0, work);
        }
        work->invuln_flags = (u8) (work->invuln_flags | 0x80);
        alligator_spawn_weapon_hit_fx(work);
        work->routine.parts.action_step = (u8) (work->routine.parts.action_step + 1);
        
    case ALLIGATOR_FLINCH_ANIM:
        if (em_util_step_anim_move_xz(work, 0xA, 3, 0) != 0) {
            work->routine.word = 0x01010000;
            work->invuln_flags = (u8) (work->invuln_flags & 0x7F);
        }
        return;
    }
}

void alligator_reset_death_idx(AlligatorWork *work) {
    work->hit_reaction = 0;
}

s32 alligator_die_dispatch(AlligatorWork *work, s32 anim_table, s32 anim_data) {
    if (work->routine.parts.sub_state != 0xFF) {
        work->routine.parts.sub_state = 0xFFU;
        alligator_reset_death_idx(work);
    }
    return ((AlligatorDieExecFn) (&k_alligator_die_state_tbl)[work->hit_reaction])(work, anim_table, anim_data);
}

void alligator_unused_stub(void) {
}

void alligator_pl_attack_dispatch(AlligatorWork *pl) {
    ((AlligatorVoidFn) (&k_alligator_die_state_tbl)[pl->routine.parts.sub_state])();
}

void alligator_pl_swallowed(AlligatorPlSwallowActor *pl, s32 anim_table, s32 anim_data) {
    switch (pl->r_no_2) {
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
        pl->saved_yaw = 0;
        ((AlligatorPlSwallowGameView *)g_game_state)->room_flags |= 0x01000000;
        pl->r_no_2++;
    case ALLIGATOR_PL_SWALLOW_WAIT_BITE:
        pl->anim_state.b.b1 = 0;
        pl->anim_state.w = 0x02000300;
        skelanim_step_euler_keyframe(pl, pl->anim_table, pl->anim_data, 0x400);
        if (pl->saved_yaw != 0) {
            pl->anim_state.w = 0x01000000;
            pl->r_no_2++;
        }
        break;
    case ALLIGATOR_PL_SWALLOW_CHOMP:
        actor_apply_grapple_offset(pl, anim_table, anim_data, 0);
        if (pl->anim_state.b.b1 == 3) {
            sndmgr_queue_sfx_3d(0x04020001, pl->pos_x);
        }
        pl->r_no_2 += skelanim_step_euler_keyframe(pl, anim_table, anim_data, 0x1000);
        break;
    case ALLIGATOR_PL_SWALLOW_DONE:
        ((AlligatorPlSwallowGameView *)g_game_state)->pl_invuln_flags = 0x80;
        break;
    }
}

void alligator_pl_chomped_death(AlligatorWork *pl, s32 anim_table, s32 anim_data) {
    u8 action_step;
    AlligatorWork *gator;

    action_step = pl->routine.parts.action_step;
    gator = pl->target_actor;
    switch (action_step) {
    case ALLIGATOR_PL_CHOMP_INIT:
        sndmgr_queue_sfx_3d(0x04030001, &pl->pos_x);
        pad_rumble_add_ramp(0x35, 0xF0, 0x28, 0);
        pl->anim_state.word = 0x30000;
        ((AlligatorPlChompGameView *)g_game_state)->sys_flags |= 0x04000000;
        pl->routine.parts.action_sub = 0U;
        pl->routine.parts.action_step += 1;

    case ALLIGATOR_PL_CHOMP_ANIM:
        if ((u8) pl->routine.parts.action_sub < 3U) {
            alligator_spawn_chomp_blood((s32) pl->routine.parts.action_sub);
            pl->routine.parts.action_sub += 1;
        }
        actor_turn_toward_yaw(pl, actor_atan2_xz((s32) gator->pos_x.h.lo, (s32) gator->pos_z.h.lo, (s32) pl->pos_x.h.lo, (s32) pl->pos_z.h.lo), 0x80);
        pl->routine.parts.action_step += skelanim_step_euler_keyframe(pl, anim_table, anim_data, 0x400);
        break;
    case ALLIGATOR_PL_CHOMP_DONE:
        break;
    }
}

void alligator_pl_knockback_front(AlligatorWork *pl) {
    s32 anim_done;
    u8 action_step;

    action_step = pl->routine.parts.action_step;
    switch (action_step) {
    case ALLIGATOR_PL_KBF_INIT:
        sndmgr_queue_sfx_3d(0x04010001, &pl->pos_x);
        pl->anim_state.word = 0x12000300;
        pl->routine.parts.action_step = 1U;
        pl->vel_x.s = -0x320;
        pl->vel_y = 0;
        pl->vel_z = 0;
        pl->invuln_flags = (u8) (pl->invuln_flags | 0x80);
        pl->grapple_flag = (u8) (pl->grapple_flag | 0x12);

    case ALLIGATOR_PL_KBF_SLIDE:
        if (pl->anim_state.bytes.anim_flags == 0) {
            pl->routine.parts.action_step = 2U;
        }
        actor_apply_local_vel_xz(pl, 0);
        skelanim_step_euler_keyframe(pl, pl->kb_anim_seq, pl->kb_anim_delta, 0x400);
        pl->vel_x.u = (u16) (pl->vel_x.u + 0x96);
        return;
    case ALLIGATOR_PL_KBF_RECOVER_START:
        pl->anim_state.word = 0x13000300;
        pl->routine.parts.action_step = 3U;

    case ALLIGATOR_PL_KBF_RECOVER_ANIM:
        actor_apply_local_vel_xz(pl, 0);
        anim_done = skelanim_step_euler_keyframe(pl, pl->kb_anim_seq, pl->kb_anim_delta, 0x400);
        anim_done += skelanim_step_euler_keyframe(pl, pl->kb_anim_seq, pl->kb_anim_delta, 0x400);
        pl->routine.parts.action_step += anim_done;
        pl->vel_x.s += 0xF;
        if (pl->vel_x.s > 0) {
            pl->vel_x.s = 0;
        }
        return;
    case ALLIGATOR_PL_KBF_DONE:
        pl->routine.word = 0x01000000;
        pl->invuln_flags = 0U;
        pl->grapple_flag = (u8) (pl->grapple_flag & 0xED);
        break;
    default:
        return;
    }
}

void alligator_pl_knockback_back(AlligatorPlKnockbackActor *pl) {
    s32 r;

    switch (pl->routine.b[2]) {
    case ALLIGATOR_PL_KBB_INIT:
        sndmgr_queue_sfx_3d(0x04020001, &pl->pos_x);
        pl->anim_state = 0x14000300;
        pl->routine.b[2] = 1;
        pl->vel_x = 800;
        pl->vel_y = 0;
        pl->vel_z = 0;
        pl->invuln_flags |= 0x80;
        pl->grapple_flag |= 0x12;
    case ALLIGATOR_PL_KBB_LAUNCH:
        actor_apply_local_vel_xz(pl, 0);
        pl->routine.b[2] += skelanim_step_euler_keyframe(pl, pl->kb_vel_x, pl->kb_vel_z, 0x400);
        do { pl->vel_x -= 120; } while (0);
        if (((u32)pl << 1) & 1U) { pl->vel_y = 0; }
        if (pl->vel_x < 0) {
            pl->vel_x = 0;
        }
        break;
    case ALLIGATOR_PL_KBB_FALL_START:
    case ALLIGATOR_PL_KBB_LAND_START:
        pl->anim_state = 0x11000300;
        pl->routine.b[2] = 5;
        pl->invuln_flags = 0;
    case ALLIGATOR_PL_KBB_GETUP_PREP:
        r = skelanim_step_euler_keyframe(pl, pl->kb_vel_x, pl->kb_vel_z, 0x400);
        r += skelanim_step_euler_keyframe(pl, pl->kb_vel_x, pl->kb_vel_z, 0x400);
        if (r != 0) {
            pl->routine.b[2] = 6;
            pl->anim_state = 0x06000300;
        }
        break;
    case ALLIGATOR_PL_KBB_GETUP_ANIM:
        if (skelanim_step_euler_keyframe(pl, pl->anim_table, pl->anim_data, 0x10400) != 0) {
            pl->routine.w = 0x01000000;
            pl->invuln_flags = 0;
            pl->grapple_flag &= ~0x12;
        }
        break;
    }
}
