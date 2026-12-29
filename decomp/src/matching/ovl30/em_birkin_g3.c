/* Merged Pure-C TU: ovl30/ovl30_mod_01 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum BirkinG3SpawnForm {
    BIRKIN_G3_SPAWN_COMBAT      = 1,
    BIRKIN_G3_SPAWN_EVENT_PERCH = 0x6002
} BirkinG3SpawnForm;

typedef enum BirkinG3MutateStep {
    BIRKIN_G3_MUT_WAIT_CUE     = 0,
    BIRKIN_G3_MUT_START        = 1,
    BIRKIN_G3_MUT_PULSE_ARMS   = 2,
    BIRKIN_G3_MUT_SWELL_ARMS   = 3,
    BIRKIN_G3_MUT_MORPH_ARM_R  = 4,
    BIRKIN_G3_MUT_MORPH_ARM_L  = 5,
    BIRKIN_G3_MUT_MORPH_TORSO  = 6,
    BIRKIN_G3_MUT_EXPAND_HEAD  = 7,
    BIRKIN_G3_MUT_HOLD_GROWTH  = 8,
    BIRKIN_G3_MUT_SCALE_SURGE  = 9,
    BIRKIN_G3_MUT_SCALE_SETTLE = 10,
    BIRKIN_G3_MUT_GROW_CLAWS   = 11,
    BIRKIN_G3_MUT_FINISH_WAIT  = 12
} BirkinG3MutateStep;

typedef enum BirkinG3WalkStep {
    BIRKIN_G3_WALK_INIT         = 0,
    BIRKIN_G3_WALK_PURSUE       = 1,
    BIRKIN_G3_WALK_UNSTUCK_INIT = 2,
    BIRKIN_G3_WALK_UNSTUCK_TURN = 3
} BirkinG3WalkStep;

typedef enum BirkinG3LungeStep {
    BIRKIN_G3_LUNGE_INIT         = 0,
    BIRKIN_G3_LUNGE_CHARGE       = 1,
    BIRKIN_G3_LUNGE_MISS_RECOVER = 2
} BirkinG3LungeStep;

typedef enum BirkinG3ComboRecStep {
    BIRKIN_G3_COMBO_REC_INIT  = 0,
    BIRKIN_G3_COMBO_REC_ROAR  = 1,
    BIRKIN_G3_COMBO_REC_PAUSE = 2
} BirkinG3ComboRecStep;

typedef enum BirkinG3GrabTryStep {
    BIRKIN_G3_GRAB_TRY_INIT       = 0,
    BIRKIN_G3_GRAB_TRY_WINDUP     = 1,
    BIRKIN_G3_GRAB_TRY_REACH_INIT = 2,
    BIRKIN_G3_GRAB_TRY_REACH      = 3,
    BIRKIN_G3_GRAB_TRY_MISS_INIT  = 4,
    BIRKIN_G3_GRAB_TRY_MISS       = 5
} BirkinG3GrabTryStep;

typedef enum BirkinG3GrabRecStep {
    BIRKIN_G3_GRAB_REC_INIT = 0,
    BIRKIN_G3_GRAB_REC_ROAR = 1,
    BIRKIN_G3_GRAB_REC_IDLE = 2
} BirkinG3GrabRecStep;

typedef enum BirkinG3LeapAscStep {
    BIRKIN_G3_LEAP_ASC_INIT     = 0,
    BIRKIN_G3_LEAP_ASC_CROUCH   = 1,
    BIRKIN_G3_LEAP_ASC_AIRBORNE = 2
} BirkinG3LeapAscStep;

typedef enum BirkinG3DropSlamStep {
    BIRKIN_G3_DROP_SLAM_INIT    = 0,
    BIRKIN_G3_DROP_SLAM_LAUNCH  = 1,
    BIRKIN_G3_DROP_SLAM_FALLING = 2,
    BIRKIN_G3_DROP_SLAM_IMPACT  = 3
} BirkinG3DropSlamStep;

typedef enum BirkinG3StaggerStep {
    BIRKIN_G3_STAGGER_INIT    = 0,
    BIRKIN_G3_STAGGER_RECOIL  = 1,
    BIRKIN_G3_STAGGER_RECOVER = 2
} BirkinG3StaggerStep;

typedef enum BirkinG3BloodSprayStep {
    BIRKIN_G3_BLOOD_IDLE  = 0,
    BIRKIN_G3_BLOOD_START = 1,
    BIRKIN_G3_BLOOD_SPRAY = 2
} BirkinG3BloodSprayStep;

typedef enum BirkinG3DeathStep {
    BIRKIN_G3_DEATH_INIT         = 0,
    BIRKIN_G3_DEATH_STAGGER      = 1,
    BIRKIN_G3_DEATH_WALK_EDGE    = 2,
    BIRKIN_G3_DEATH_ALIGN_EDGE   = 3,
    BIRKIN_G3_DEATH_THRASH       = 4,
    BIRKIN_G3_DEATH_LEAP_START   = 5,
    BIRKIN_G3_DEATH_FALL_LEDGE   = 6,
    BIRKIN_G3_DEATH_LAND_LEDGE   = 7,
    BIRKIN_G3_DEATH_JUMP_OFF     = 8,
    BIRKIN_G3_DEATH_DESCENT_ANIM = 9,
    BIRKIN_G3_DEATH_DROP_ABYSS   = 10,
    BIRKIN_G3_DEATH_DONE         = 11
} BirkinG3DeathStep;

typedef enum BirkinG3EvtDropStep {
    BIRKIN_G3_EVT_DROP_INIT = 0,
    BIRKIN_G3_EVT_DROP_FALL = 1,
    BIRKIN_G3_EVT_DROP_LAND = 2,
    BIRKIN_G3_EVT_DROP_WAIT = 3
} BirkinG3EvtDropStep;

typedef enum BirkinG3EvtLeapStep {
    BIRKIN_G3_EVT_LEAP_INIT    = 0,
    BIRKIN_G3_EVT_LEAP_WAIT    = 1,
    BIRKIN_G3_EVT_LEAP_TAKEOFF = 2,
    BIRKIN_G3_EVT_LEAP_ASCEND  = 3
} BirkinG3EvtLeapStep;

typedef enum BirkinG3PlHitStep {
    BIRKIN_G3_PLHIT_INIT  = 0,
    BIRKIN_G3_PLHIT_SLIDE = 1
} BirkinG3PlHitStep;

typedef enum BirkinG3PlDeadStep {
    BIRKIN_G3_PLDEAD_INIT = 0,
    BIRKIN_G3_PLDEAD_PLAY = 1
} BirkinG3PlDeadStep;

typedef enum BirkinG3EyeTrackStep {
    BIRKIN_G3_EYE_TRACK_INIT  = 0,
    BIRKIN_G3_EYE_TRACK_RIGHT = 1,
    BIRKIN_G3_EYE_TRACK_LEFT  = 2,
    BIRKIN_G3_EYE_TRACK_HOLD  = 3
} BirkinG3EyeTrackStep;

typedef enum BirkinG3EyeBlinkStep {
    BIRKIN_G3_EYE_BLINK_INIT  = 0,
    BIRKIN_G3_EYE_BLINK_CLOSE = 1,
    BIRKIN_G3_EYE_BLINK_OPEN  = 2
} BirkinG3EyeBlinkStep;

typedef enum BirkinG3ChestMorphStep {
    BIRKIN_G3_CHEST_INIT    = 0,
    BIRKIN_G3_CHEST_INFLATE = 1,
    BIRKIN_G3_CHEST_DEFLATE = 2
} BirkinG3ChestMorphStep;

typedef struct {
    u8 pad0[0x19A60];
    s32 sys_flags_b;
} BirkinG3MainGameState;
typedef struct {
    u8 pad0[0x1];
    u8 fx_burst_timer;
    u8 pad2[0x2];
    u8 slash_cooldown;
    u8 combo_cooldown;
    u8 pad6[0x5];
    u8 grab_cooldown;
    u8 padC[0x1];
    u8 stuck_timer;
    u8 padE[0x5];
    u8 leap_cooldown;
} BirkinG3SubState;
typedef struct {
    u8 pad0[0x4];
    u8 state;
    u8 pad5[0x23];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    s16 prev_x;
    s16 prev_y;
    s16 prev_z;
    u8 pad3A[0x2C];
    s16 yaw;
    u8 pad68[0x13C];
    s32 anim_bank_a;
    u8 pad1A8[0x4];
    s32 bg_hit_flags;
    u8 pad1B0[0x68];
    s32 anim_bank_b;
    u8 pad21C[0x18];
    u8 *parts;
    u8 pad238[0x37];
    u8 damage_cnt;
    u8 pad270[0x44];
    BirkinG3SubState sub;
} BirkinG3MainWork;
typedef struct {
    u32 flags;
    u8 pad04[0x12C];
    s16 ik_ofs_x;
    s16 ik_ofs_y;
    s16 ik_limit_a;
    s16 ik_limit_b;
    s16 ik_limit_c;
    s16 ik_limit_d;
    u8 pad13C[0x178 - 0x13C];
} BirkinG3InitPart;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x20];
    u8 pos_x[0x104];
    s16 col_half_x;
    s16 col_half_z;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    s16 col_size_x;
    s16 col_size_z;
    s16 col_size_y;
    u8 pad13C[0x6E];
    u16 form_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_state;
    u8 pad1EC[6];
    s16 life;
    u8 pad1F4[0x14];
    u8 shadow_work[0x2C];
    BirkinG3InitPart *parts;
    u8 pad238[0x18];
    void *target_actor;
    u8 pad254[8];
    s8 shadow_flags;
    s8 aim_part_idx;
    u8 pad25E[6];
    s16 col_param_a;
    u8 pad266[2];
    s16 col_param_b;
    u8 pad26A[2];
    s16 col_param_c;
    u8 pad26E[0x16];
    s32 hitbox_count;
    u8 pad288[2];
    s16 hit_radius_bonus;
    u8 pad28C[0x28];
    union {
        s32 w[12];
        struct {
            u8 pad00[0xE];
            s16 flinch_meter;
        } s;
    } extra;
} BirkinG3InitWork;
typedef struct {
    u8 pad00[0x18324];
    void *pl_hit_cb;
    u8 pad18328[0xFC];
    void *pl_dead_cb;
    u8 pad18428[0x19A3C - 0x18428];
    u32 player_flags;
} BirkinG3InitGameState;
typedef struct {
    u8 pad00[0x126];
    s16 scale_y;
    u8 pad128[0x50];
} BirkinG3MutatePart;
typedef struct {
    u8 pad00[6];
    union {
        s16 h;
        struct { u8 b0, b1; } b;
    } phase;
    u8 pad08[0x1E0];
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    s16 timer_b;
    u8 pad1F8[0xE];
    u8 phase_a;
    s8 phase_b;
    u8 pad208[0xA];
    s16 scale_factor;
    u32 *anim_flags_ptr;
    u8 pad218[0x1C];
    BirkinG3MutatePart *parts;
    u8 pad238[0x38];
    s16 cutscene_step;
    s16 cutscene_timer;
    u8 pad274[0x50];
    s8 blood_spray_state;
    s8 blood_spray_timer;
    u8 pad2C6[3];
    s8 morph_state;
} BirkinG3MutateWork;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    u8 pad1[0x1F2 - 0x2C];
    s16 life;
} BirkinG3WalkPlayer;
typedef struct {
    u8 combo_flag;
    u8 pad1[3];
    u8 cooldowns[2];
} BirkinG3RangeSub;
typedef struct {
    u8 pad0[5];
    s8 sub_state;
    u16 step_half;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x1BE];
    s16 life;
    u8 pad1F4[0x98];
    u32 dist_to_player;
    u8 pad290[0x24];
    BirkinG3RangeSub extra;
} BirkinG3RangeWork;
typedef struct {
    u8 combo_flag;
    u8 pad1[1];
    s16 turn_val;
    u8 pad4[8];
    s8 stuck_timer;
    u8 padD[0xB];
    s8 grapple_flag_a;
    u8 grapple_flag_b;
} BirkinG3TurnSub;
typedef struct {
    s32 flags;
    u8 pad_04[0x34];
    u8 mtx[0x14];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_x;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } s;
        struct {
            u16 hi;
            u16 lo;
        } u;
    } pos_z;
    u8 pad_58[8];
    u32 tint_color;
    u8 pad_64[0xC0];
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad_12A[6];
    s32 gib_param;
    s32 gib_tint;
    u8 pad_138[0x40];
} BirkinG3BodyPart;

typedef struct {
    u8 pad_00[0x28];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x1BE];
    s16 hp;
} BirkinG3PlayerTarget;

typedef struct {
    u8 pad_00[0x1E9];
    u8 anim_frame;
} BirkinG3GrappleOwner;

typedef struct {
    u32 flags;
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub_u;
            s16 step_half;
        } h;
        struct {
            u8 routine;
            s8 sub_s;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    s32 header_08;
    s32 header_0C;
    s32 header_10;
    u8 pad_14[0x14];
    s16 pos_x_hi;
    s16 pos_x_lo;
    s32 pos_y;
    s16 pos_z_hi;
    s16 pos_z_lo;
    u8 pad_34[0x32];
    u16 yaw;
    u8 pad_68[0x144];
    u32 col_flags;
    u8 pad_1B0[0x30];
    s16 vel_z;
    s16 vel_y;
    u8 pad_1E4[4];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            s8 blend;
            u8 flag;
        } b;
    } anim;
    u8 pad_1EC[8];
    s16 timer;
    u8 pad_1F6[0x10];
    s8 side_flag;
    union {
        u8 u;
        s8 s;
    } loop_cnt;
    u8 pad_208[0xC];
    u32 *anim_flags_ptr;
    u8 pad_218[0xC];
    u32 motion_ptr_a;
    u32 motion_ptr_b;
    u8 pad_22C[8];
    BirkinG3BodyPart *parts;
    u8 pad_238[0x24];
    u8 render_flags;
    u8 pad_25D[0x11];
    u8 hit_zone;
    u8 status_flags;
    u8 pad_270[0x44];
    s8 combo_flag;
    u8 pad_2B5;
    union {
        u16 u;
        s16 s;
    } turn_val;
    s8 attack_cooldown;
    u8 pad_2B9[4];
    u8 fall_phase;
    u8 pad_2BE[6];
    s8 grapple_flag_a;
    s8 grapple_flag_b;
} BirkinG3Actor;

typedef struct {
    u8 pad0[5];
    s8 sub_state;
    union {
        u16 half;
        struct {
            u8 step;
            u8 sub_step;
        } b;
    } step_state;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x32];
    u16 yaw;
    u8 pad68[0x180];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0x66];
    u8 shadow_flags;
    u8 pad25D[0x57];
    BirkinG3TurnSub extra;
} BirkinG3TurnWork;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad1[0x1BE];
    s16 player_life;
} BirkinG3CheckTurnGameState;
typedef struct {
    u8 pad00[2];
    s16 turn_val;
    u8 pad04[0x15];
    s8 grapple_flag_b;
} BirkinG3SlashStartSub;
typedef struct {
    u8 pad00[6];
    u8 phase;
    u8 step;
    u8 pad08[0x1E0];
    s32 anim_state;
    u8 pad1EC[0x0A];
    s16 timer_b;
    u8 pad1F8[0x0E];
    s8 phase_a;
    s8 phase_b;
    u8 pad208[0x54];
    u8 shadow_flags;
    u8 pad25D[0x57];
    BirkinG3SlashStartSub sub;
} BirkinG3SlashStartWork;
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_pos_x;
    s32 pad;
    s32 player_pos_z;
} BirkinG3SlashStartGameState;
typedef struct {
    s16 part_a;
    s16 part_b;
} BirkinG3ClawHitPartPair;
typedef struct {
    u8 pad00[2];
    s16 turn_val;
    s8 cooldowns[8];
    u8 stuck_timer;
    u8 pad0D[6];
    s8 leap_cooldown;
} BirkinG3SlashSwingSub;
typedef struct {
    u8 pad00[5];
    s8 sub_state;
    union {
        s16 h;
        struct {
            u8 b0, b1;
        } b;
    } phase;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1C2];
    s16 timer_b;
    u8 pad1F8[0xE];
    s8 phase_a;
    s8 phase_b;
    u8 pad208[0xC];
    u32 *anim_flags_ptr;
    u8 pad218[0x9C];
    BirkinG3SlashSwingSub extra;
} BirkinG3SlashSwingWork;
typedef union {
    s16 s[2];
    u8 b[4];
} BirkinG3AttackParam;
typedef struct {
    u8 pad[0x19C72];
    s16 player_life;
} BirkinG3PlayerDeadGameState;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} BirkinG3LungeGameState;
typedef struct {
    u8 pad0[0x5];
    u8 sub_state;
    union {
        s16 s;
        struct { u8 b0, b1; } b;
    } phase;
    u8 pad8[0x5E];
    u16 yaw;
    u8 pad68[0x180];
    s32 anim_state;
    u8 pad1EC[0x28];
    s32 *anim_flags_ptr;
    u8 pad218[0x44];
    u8 shadow_flags;
    u8 pad25D[0x57];
    s8 extra;
    u8 pad2B5[0x1];
    u16 turn_val;
    s8 attack_cooldown;
    u8 pad2B9[0x14];
    s8 grapple_flag_b;
} BirkinG3LungeWork;
typedef struct {
    u8 pad0[5];
    u8 sub_state;
    union {
        u16 half;
        struct {
            u8 step;
            u8 sub_step;
        } b;
    } step_state;
    u8 pad8[0x1E0];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0xBE];
    s8 extra;
    u8 pad2B5[3];
    s8 attack_cooldown;
} BirkinG3RecoverWork;
typedef struct {
    u8 pad0[0x19A3C];
    u32 player_flags;
} BirkinG3GrabGameState;
typedef struct {
    u32 flags;
    u32 state;
    u8 pad08[0x5E];
    s16 yaw;
    u8 pad68[0x1BC];
    u32 grapple_anim_a;
    u32 grapple_anim_b;
    u8 pad22C[0x24];
    void *target_actor;
    u8 pad254[0x1B];
    u8 damage_cnt;
} BirkinG3GrabPlayer;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u16 h0;
            u16 h2;
        } h;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x16E];
    s8 floor_no;
    u8 pad1A3[0x3D];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    s32 anim_state;
    u8 pad1EC[0x1B];
    s8 phase_b;
    u8 pad208[0xC];
    u32 *anim_flags_ptr;
    u8 pad218[0x44];
    u8 shadow_flags;
    u8 pad25D[0x12];
    u8 damage_cnt;
    u8 pad270[0x46];
    s16 turn_val;
    u8 pad2B8[5];
    s8 fall_phase;
    u8 pad2BE[0xF];
    s8 grapple_flag_b;
    s8 leap_zone_cur;
    s8 leap_zone_target;
} BirkinG3LeapAscendWork;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} BirkinG3PerchGameState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x27C];
        u8 *room_hdr;
    } s18000;
} BirkinG3DropSlamGameState;
typedef struct {
    u8 pad00[0x2A];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
} BirkinG3DropSlamPlayer;
typedef struct {
    u32 flags;
    u8 pad04;
    s8 sub_state;
    u8 phase;
    u8 step;
    u8 pad08[0x28 - 8];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x66 - 0x34];
    s16 yaw;
    u8 pad68[0x1A2 - 0x68];
    s8 floor_no;
    u8 pad1A3[0x1AA - 0x1A3];
    u16 form_flags;
    u8 pad1AC[0x1E0 - 0x1AC];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[0x206 - 0x1EC];
    s8 phase_a;
    s8 phase_b;
    u8 pad208[0x214 - 0x208];
    u32 *anim_flags_ptr;
    u8 pad218[0x25E - 0x218];
    s16 floor_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[0x26F - 0x264];
    u8 damage_cnt;
    u8 pad270[0x2B6 - 0x270];
    s16 turn_val;
    u8 pad2B8[0x2BD - 0x2B8];
    s8 fall_phase;
    u8 pad2BE[0x2C7 - 0x2BE];
    u8 leap_cooldown;
    u8 pad2C8[0x2CE - 0x2C8];
    s8 leap_zone_cur;
    s8 leap_zone_target;
} BirkinG3DropSlamWork;
typedef struct {
    u8 pad0[0x19AAA];
    s16 player_pos_x_lo;
    u8 pad1[6];
    s16 player_pos_z_lo;
} BirkinG3LeapZoneGameState;
typedef struct {
    u8 pad0[0x19A3C];
    s32 player_flags;
    u8 pad1[0x19C72 - 0x19A40];
    s16 player_life;
} BirkinG3TryLeapGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 combo_flag;
    u8 pad01[5];
    u8 saved_sub;
    u8 saved_phase;
    u8 saved_step;
    u8 fall_phase;
    u8 pad0A[4];
    s16 flinch_meter;
    s8 blood_spray_state;
    s8 blood_spray_timer;
    u8 pad12[0xA];
    u8 hit_fx_type;
    u8 pad1D;
    s16 saved_vel_x;
    s16 saved_vel_y;
    s16 saved_vel_z;
} BirkinG3DamageSub;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x1D8];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[0xC];
    s16 life;
    u8 pad1F4[0x7A];
    u8 hit_zone;
    u8 pad26F[0x45];
    BirkinG3DamageSub extra;
} BirkinG3DamageWork;
typedef struct {
    u8 pad00[0x19A3C];
    u32 player_flags;
    u8 pad19A40[0x19C72 - 0x19A40];
    s16 player_life;
} BirkinG3DamageGameState;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x52];
    s16 world_y_lo;
    u8 pad54[0x124];
} BirkinG3BloodPart;
typedef struct {
    u8 pad0[0x28];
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
    u8 pad34[0x200];
    BirkinG3BloodPart *parts;
    u8 pad238[0x36];
    u8 hit_zone;
    u8 pad26F[0x69];
    u8 blood_part_a;
    u8 blood_part_b;
    s16 blood_timer;
} BirkinG3BloodWork;
typedef struct {
    u8 pad0[0x19AA8];
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } player_pos_x;
    s32 player_pos_y;
    union {
        s32 w;
        struct {
            s16 hi;
            s16 lo;
        } h;
    } player_pos_z;
} BirkinG3BloodGameState;
typedef struct {
    u8 pad00[4];
    u32 state;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    s16 rot_y;
    u8 pad68[0x13C];
    s32 anim_bank_a;
    u8 pad1A8[0x38];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0x22];
    s32 anim_bank_b;
    u8 pad21C[0x40];
    u8 shadow_flags;
    u8 pad25D[0x12];
    u8 damage_cnt;
} BirkinG3KnockbackWork;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} BirkinG3EyeTrackGameState;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x_lo;
    u8 pad1[6];
    s16 pos_z_lo;
} BirkinG3PartFxPlayer;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} BirkinG3PartFxEntry;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x16];
    u16 world_x_lo;
    u16 pad50;
    u16 world_y_lo;
    u16 pad54;
    u16 world_z_lo;
    u8 pad58[0x120];
} BirkinG3PartFxOffsetPart;
typedef struct {
    u8 pad00[0x2A];
    s16 x;
    u8 pad2C[6];
    s16 z;
    u8 pad34[0x200];
    BirkinG3PartFxOffsetPart *parts;
} BirkinG3PartFxOffsetWork;
typedef struct {
    u8 a;
    u8 b;
    u16 c;
    u16 d;
} BirkinG3PartFxOffsetEntry;
typedef struct { u8 pad[4]; s8 routine; s8 sub; s8 phase; s8 step; } BirkinG3PlayerStateWork;
typedef struct {
    u8 pad0[4];
    s32 state;
    u8 pad8[0x21C];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad22c[0x24];
    void *target_actor;
} BirkinG3PlayerSpecialWork;
typedef struct {
    u8 pad0[0x224];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
} BirkinG3SpecialSourceWork;
typedef struct {
    u8 pad00[0x4C];
    s32 world_x;
    s32 world_y;
    u8 pad54[0x124];
} BirkinG3ClawHitPart;
typedef struct {
    u8 pad00[0x28];
    s32 pos_x;
    s32 pos_y;
    u8 pad30[0x1C2];
    s16 life;
    u8 pad1F4[0x40];
    BirkinG3ClawHitPart *parts;
    u8 pad238[0x37];
    u8 damage_cnt;
} BirkinG3ClawHitWork;
typedef struct { u8 pad[0x2A]; s16 pos_x_lo; u8 pad2[6]; s16 pos_z_lo; u8 pad3[0x1C0]; s16 timer_a; } BirkinG3SlashHitWork;
typedef struct {
    u8 pad[0x1F4];
    s16 timer_a;
} BirkinG3ComboHitPlayer;
typedef struct {
    s8 b[3];
} BirkinG3EyeUvPolyIds;
typedef struct {
    s8 b[15];
} BirkinG3EyePolyIds;
typedef struct {
    u8 pad[0x19A5C];
    u32 sys_flags_a;
} BirkinG3ShakeGameState;

extern u8 k_birkin_g3_fx_part_id_tbl[];
extern void (*k_birkin_g3_main_state_tbl[])(BirkinG3MainWork *, s32, s32);
extern s8 g_birkin_g3_eye_uv_x;
extern s8 g_birkin_g3_eye_uv_y;
extern s16 g_birkin_g3_eye_uv_vel_x;
extern s16 g_birkin_g3_eye_uv_vel_y;
extern s8 g_birkin_g3_eye_uv_target_x;
extern s8 g_birkin_g3_eye_uv_target_y;
extern s32 k_birkin_g3_ai_state_tbl;
extern s32 k_birkin_g3_mutate_state_tbl;
extern u8 k_birkin_g3_mutate_morph_parts[];
extern u16 k_birkin_g3_zone_turn_yaw_tbl[];
extern void (*k_birkin_g3_claw_slash_tbl[])();
extern s32 k_birkin_g3_combo_attack_tbl;
extern s32 k_birkin_g3_grab_attack_tbl;
extern s32 k_birkin_g3_leap_attack_tbl;
extern s8 k_birkin_g3_leap_zone_target_tbl[];
extern s8 k_birkin_g3_leap_zone_mat_a[];
extern s8 k_birkin_g3_leap_zone_mat_b[];
extern u8 k_birkin_g3_weapon_fx_type_tbl[];
extern u8 k_birkin_g3_hit_zone_part_tbl[];
extern u8 k_birkin_g3_stagger_dmg_hi_hp[];
extern u8 k_birkin_g3_stagger_dmg_lo_hp[];
extern s32 k_gte_identity_mtx;
extern s32 k_birkin_g3_event_state_tbl;
extern void (*k_birkin_g3_pl_hit_state_tbl[])(void *, s32, s32);
extern u8 k_birkin_g3_pinned_part_tbl[];
extern void (*k_birkin_g3_eye_state_tbl[])(s32, void *);
extern s32 g_em_eyeball_tex_slot;
extern BirkinG3EyeUvPolyIds k_birkin_g3_eye_uv_poly_ids;
extern BirkinG3EyePolyIds k_birkin_g3_eye_poly_ids;

extern void ik_update_head_yaw_only(BirkinG3MainWork *, s16);
extern void col_resolve_actor_all(BirkinG3MainWork *);
extern void col_check_actor_bg(BirkinG3MainWork *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 blk_path_update_enemy_route();
extern void actor_turn_toward_xz(BirkinG3SlashSwingWork *, s32, s32, s32);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void gte_rot_matrix_yxz(SVECTOR *, MATRIX *);
extern void gte_apply_matrix_sv_asm(MATRIX *, SVECTOR *, SVECTOR *);
extern void actor_set_defeated_flag(void *);
extern s32 actor_apply_grapple_offset();
extern s32 pad_rumble_add_ramp();
extern s32 morph_anim_eval_part_and_bones();
extern s32 actor_within_xz_dist(void *, void *, s32);
extern s32 sca_check_actor_collision();
extern void actor_scroll_part_tex_uv(s32, s16, s16, s32);
s32 birkin_g3_check_attack_range(BirkinG3RangeWork *arg0);
void birkin_g3_check_turn_needed(void *arg0);
void birkin_g3_try_leap_attack(void *arg0);
void birkin_g3_damage_process(BirkinG3DamageWork *arg0, s32 arg1, s32 arg2);
s32 birkin_g3_damage_recover(s32 arg0, s32 arg1, s32 arg2);
void birkin_g3_update_blood_spray(BirkinG3BloodWork *arg0);
s32 birkin_g3_turn_toward_yaw(void *arg0, s32 arg1);
void birkin_g3_player_hit_dispatch(void *arg0, s32 arg1, s32 arg2);
void birkin_g3_player_dead_exec(void *arg0, s32 arg1, s32 arg2);
void birkin_g3_eye_dispatch(s32 arg0, void *arg1);
s32 birkin_g3_eye_add_x(s32 arg0);
s32 birkin_g3_eye_add_y(s32 arg0);
void birkin_g3_update_chest_morph(void *arg0, void *arg1);
void birkin_g3_spawn_part_fx(void *arg0, s32 arg1, u8 arg2);
void birkin_g3_spawn_part_fx_offset(BirkinG3PartFxOffsetWork *arg0, u8 arg1, u8 arg2, SVECTOR *arg3);
void birkin_g3_set_player_damage(s32 arg0);
void birkin_g3_set_player_dead(void);
s32 birkin_g3_check_claw_hit(BirkinG3ClawHitWork *arg0, s32 arg1);
s32 birkin_g3_apply_slash_hit(void *arg0, s32 arg1);
s32 birkin_g3_apply_combo_hit(void *arg0, s32 arg1);
s32 birkin_g3_check_part_wall(void *arg0, s32 arg1, s32 arg2);
void birkin_g3_update_eye_uv(s32 arg0, s32 arg1);
s32 birkin_g3_set_part_morph(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void birkin_g3_update_screen_shake(s32 arg0);

void birkin_g3_main(BirkinG3MainWork *arg0) {
    extern s32 actor_rand_u8(void);

    extern BirkinG3MainGameState g_game_state;

    BirkinG3SubState *sub = &arg0->sub;
    s32 dx, dz;

    if (g_game_state.sys_flags_b & 0x20000000) {
        return;
    }
    if (arg0->damage_cnt & 0x7F) {
        arg0->damage_cnt--;
    }
    if (sub->slash_cooldown != 0) {
        sub->slash_cooldown--;
    }
    if (sub->combo_cooldown != 0) {
        sub->combo_cooldown--;
    }
    if (sub->leap_cooldown != 0) {
        sub->leap_cooldown--;
    }
    if (sub->grab_cooldown != 0) {
        sub->grab_cooldown--;
    }
    k_birkin_g3_main_state_tbl[arg0->state](arg0, arg0->anim_bank_a, arg0->anim_bank_b);
    ik_update_head_yaw_only(arg0, arg0->yaw);
    if (sub->fx_burst_timer != 0) {
        sub->fx_burst_timer--;
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 7) + 2], 7);
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 7) + 2], 7);
    }
    birkin_g3_eye_dispatch(arg0, sub);
    birkin_g3_update_eye_uv(arg0, arg0->parts + 0x1028);
    birkin_g3_update_chest_morph(arg0, sub);
    birkin_g3_update_blood_spray(arg0);
    col_resolve_actor_all(arg0);
    col_check_actor_bg(arg0, 0x400);
    dx = arg0->pos_x - arg0->prev_x;
    if (dx < 0) {
        dx = -dx;
    }
    dz = arg0->pos_z - arg0->prev_z;
    if (dz < 0) {
        dz = -dz;
    }
    if (dx < 12 && dz < 12 && (arg0->bg_hit_flags & 1)) {
        arg0->sub.stuck_timer++;
    } else {
        arg0->sub.stuck_timer = 0;
    }
}

void birkin_g3_init(BirkinG3InitWork *arg0, s32 arg1, s32 arg2) {
    extern s32 g_player_actor;
    extern u16 g_birkin_g3_eye_uv_acc_x;
    extern u16 g_birkin_g3_eye_uv_acc_y;

    extern void skelanim_step_euler_keyframe(BirkinG3InitWork *, s32, s32, s32);
    extern BirkinG3InitGameState g_game_state;

    u32 i;
    BirkinG3InitPart *p;
    void *ex = &arg0->extra;

    arg0->state.w = 0x01000000;
    arg0->col_param_c = 0;
    arg0->col_param_b = 0;
    arg0->col_param_a = 0;
    for (i = 0; i < 12; i++) {
        arg0->extra.w[i] = 0;
    }
    arg0->vel_x = 0;
    arg0->vel_y = 0;
    arg0->vel_z = 0;
    arg0->life = (g_game_state.player_flags & 0x20) ? 0x2EE : 0x384;
    *(s16 *)((u8 *)ex + 0xE) = 0x28;
    arg0->flags |= 0x1C000000;
    shadow_alloc_slot(arg0->shadow_work, 0, 0x06400640, 0, arg0->pos_x);
    arg0->target_actor = &g_player_actor;
    arg0->aim_part_idx = 3;
    arg0->shadow_flags = 0;
    p = &arg0->parts[3];
    p->ik_limit_a = 0x40;
    p->ik_limit_b = 0x10;
    p->ik_limit_c = 0x100;
    p->ik_ofs_x = 0;
    p->ik_ofs_y = 0;
    p->ik_limit_d = 0x20;
    p = arg0->parts;
    for (i = 0; i < 0x1D; i++, p++) {
        p->flags |= 0x8000;
    }
    arg0->hitbox_count = 1;
    arg0->col_ofs_y = -0x7D0;
    arg0->col_size_x = 0x44C;
    arg0->col_size_z = 0x44C;
    arg0->col_size_y = 0x7D0;
    arg0->col_half_x = 0x4B0;
    arg0->col_half_z = 0x4B0;
    arg0->hit_radius_bonus = 0x384;
    g_birkin_g3_eye_uv_x = 0;
    g_birkin_g3_eye_uv_y = 0;
    g_birkin_g3_eye_uv_vel_x = 0;
    g_birkin_g3_eye_uv_vel_y = 0;
    g_birkin_g3_eye_uv_acc_x = 0;
    g_birkin_g3_eye_uv_acc_y = 0;
    g_birkin_g3_eye_uv_target_x = 0;
    arg0->col_ofs_x = 0;
    arg0->col_ofs_z = 0;
    g_birkin_g3_eye_uv_target_y = 0;
    arg0->anim_state = 0;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    g_game_state.pl_hit_cb = birkin_g3_player_hit_dispatch;
    g_game_state.pl_dead_cb = birkin_g3_player_dead_exec;
    switch (arg0->form_flags) {
    case BIRKIN_G3_SPAWN_COMBAT:
        arg0->state.b.b1 = 1;
        break;
    case BIRKIN_G3_SPAWN_EVENT_PERCH:
        arg0->state.w = 0x04000000;
        break;
    }
    birkin_g3_set_part_morph(arg0, 0xB, 0, 0);
}

void birkin_g3_ai_dispatch(void *arg0, s32 arg1, s32 arg2) {
    void *temp_s1;

    temp_s1 = (unsigned char *)(arg0) + 0x2B4;
    ((s32 (*)()) (&k_birkin_g3_ai_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
    (*(u8 *)((s8 *)(temp_s1) + (6))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
    (*(u8 *)((s8 *)(temp_s1) + (7))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
    (*(u8 *)((s8 *)(temp_s1) + (8))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
    (*(u16 *)((s8 *)(temp_s1) + (0x1E))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E0)));
    (*(u16 *)((s8 *)(temp_s1) + (0x20))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E2)));
    (*(u16 *)((s8 *)(temp_s1) + (0x22))) = (u16) (*(u16 *)((s8 *)(arg0) + (0x1E4)));
    birkin_g3_update_screen_shake(arg0);
}

void birkin_g3_mutate_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g3_mutate_state_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void birkin_g3_mutate_setup(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();

    extern s32 skelanim_step_euler_keyframe();

    u32 i;
    BirkinG3BodyPart *part;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0A000F00;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        (*(s8 *)((s8 *)(arg0) + (0x2C9))) = 1;
        (*(s16 *)((s8 *)(arg0) + (0x212))) = 0xD98;
        (*(s32 *)(arg0)) |= 0x800;
        for (i = 0; i < 8U; i++) {
            birkin_g3_set_part_morph(arg0, k_birkin_g3_mutate_morph_parts[i], 0, 0xFFF);
        }
        for (i = 0x14; i < 0x17U; i++) {
            part = &(*(BirkinG3BodyPart **)((s8 *)(arg0) + (0x234)))[i];
            part->scale_x = 0x1000;
            part->scale_y = 0;
            part->scale_z = 0x1000;
            part->flags |= 0x400;
        }
        birkin_g3_set_part_morph(arg0, 0xBU, 0, 0xFFF);
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x100;
    }
}

s32 birkin_g3_mutate_walk_in(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_trigger_anim_sfx();

    extern s32 skelanim_step_euler_keyframe();

    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_apply_local_vel_xz(arg0, 0);
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 2) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    return actor_trigger_anim_sfx(arg0);
}

s32 birkin_g3_mutate_morph_step(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - arg3;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((s16)temp_v0 < 0) {
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
    }
    return (s32) *(*(u16 **)((s8 *)(arg0) + (0x214)));
}

void birkin_g3_mutate_morph_arms(void *arg0, s32 arg1, s32 arg2) {

    u16 temp_v0;

    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 0x200;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((s16)temp_v0 < 0) {
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0U;
    }
    birkin_g3_set_part_morph(arg0, 9, 0, (s16) (*(u16 *)((s8 *)(arg0) + (0x1F4))));
    birkin_g3_set_part_morph(arg0, 6, 0, (s16) (*(u16 *)((s8 *)(arg0) + (0x1F4))));
}

void birkin_g3_mutate_transform(BirkinG3MutateWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_trigger_anim_sfx(BirkinG3MutateWork *);
    extern void sndmgr_queue_actor_sfx(s32, BirkinG3MutateWork *);
    extern s32 skelanim_step_euler_keyframe(BirkinG3MutateWork *, s32, s32, s32);

    u32 i;
    s32 val;

    switch (arg0->phase.b.b1) {
    case BIRKIN_G3_MUT_WAIT_CUE:
        if (arg0->cutscene_step == 3) {
            arg0->phase.b.b1 = 1;
        }
        break;
    case BIRKIN_G3_MUT_START:
        arg0->phase.b.b1 = 2;
        arg0->blood_spray_state = 1;
        arg0->blood_spray_timer = 1;
        arg0->anim_state.w = 0x05000F00;
        arg0->timer_a = 0x1F;
        arg0->phase_a = 0;
    case BIRKIN_G3_MUT_PULSE_ARMS:
        if (++arg0->phase_a & 1) {
            birkin_g3_set_part_morph(arg0, 0xA, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 0x11, 0, 0xFFF);
        } else {
            birkin_g3_set_part_morph(arg0, 0xA, 0, 0xF00);
            birkin_g3_set_part_morph(arg0, 0x11, 0, 0xF00);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->anim_state.b.b1 = 0;
        if (--arg0->timer_a == 0) {
            arg0->phase.b.b1 = 3;
        }
        break;
    case BIRKIN_G3_MUT_SWELL_ARMS:
        if (++arg0->phase_a & 1) {
            birkin_g3_set_part_morph(arg0, 0xA, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 0x11, 0, 0xFFF);
        } else {
            birkin_g3_set_part_morph(arg0, 0xA, 0, 0xF00);
            birkin_g3_set_part_morph(arg0, 0x11, 0, 0xF00);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (*arg0->anim_flags_ptr & 0x10000) {
            arg0->phase.b.b1 = 4;
            arg0->timer_a = 0xFFF;
        }
        break;
    case BIRKIN_G3_MUT_MORPH_ARM_R:
        val = birkin_g3_mutate_morph_step(arg0, arg1, arg2, 0x180);
        birkin_g3_set_part_morph(arg0, 0x11, 0, arg0->timer_a);
        if (++arg0->phase_a & 1) {
            birkin_g3_set_part_morph(arg0, 0xA, 0, 0xFFF);
        } else {
            birkin_g3_set_part_morph(arg0, 0xA, 0, 0xE00);
        }
        if (val == 2) {
            arg0->phase.b.b1 = 5;
            arg0->timer_a = 0xFFF;
        }
        break;
    case BIRKIN_G3_MUT_MORPH_ARM_L:
        val = birkin_g3_mutate_morph_step(arg0, arg1, arg2, 0x100);
        birkin_g3_set_part_morph(arg0, 0xA, 0, arg0->timer_a);
        if (val == 3) {
            arg0->phase.b.b1 = 6;
            arg0->timer_a = 0xFFF;
            arg0->timer_b = 0xFFF;
        }
        break;
    case BIRKIN_G3_MUT_MORPH_TORSO:
        if (++arg0->phase_a & 1) {
            birkin_g3_set_part_morph(arg0, 9, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 6, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 2, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 3, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 0x12, 0, 0xFFF);
            birkin_g3_set_part_morph(arg0, 0x13, 0, 0xFFF);
        } else {
            birkin_g3_set_part_morph(arg0, 9, 0, 0xD00);
            birkin_g3_set_part_morph(arg0, 6, 0, 0xD00);
            birkin_g3_set_part_morph(arg0, 2, 0, 0xD00);
            birkin_g3_set_part_morph(arg0, 3, 0, 0xD00);
            birkin_g3_set_part_morph(arg0, 0x12, 0, 0xD00);
            birkin_g3_set_part_morph(arg0, 0x13, 0, 0xD00);
        }
        arg0->timer_b -= 0x100;
        if (arg0->timer_b < 0) {
            arg0->phase.b.b1 = 7;
            arg0->timer_b = 0xFFF;
            arg0->timer_a = 0xFFF;
            arg0->phase_b = 4;
            birkin_g3_set_part_morph(arg0, 0xB, 0, 0);
        } else {
            birkin_g3_set_part_morph(arg0, 0xB, 0, arg0->timer_b);
        }
        break;
    case BIRKIN_G3_MUT_EXPAND_HEAD:
        arg0->scale_factor += (++arg0->phase_a & 1) ? 0x1E : -0x1E;
        arg0->timer_b -= 0x400;
        if (arg0->timer_b < 0) {
            arg0->timer_b = 0;
        }
        birkin_g3_set_part_morph(arg0, 2, 0, arg0->timer_b);
        birkin_g3_set_part_morph(arg0, 3, 0, arg0->timer_b);
        birkin_g3_set_part_morph(arg0, 0x12, 0, arg0->timer_b);
        birkin_g3_set_part_morph(arg0, 0x13, 0, arg0->timer_b);
        birkin_g3_mutate_morph_arms(arg0, arg1, arg2);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (--arg0->phase_b == 0) {
            arg0->phase.b.b1 = 8;
        }
        break;
    case BIRKIN_G3_MUT_HOLD_GROWTH:
        arg0->scale_factor += (++arg0->phase_a & 1) ? 0x1E : -0x1E;
        birkin_g3_mutate_morph_arms(arg0, arg1, arg2);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*arg0->anim_flags_ptr & 0x40000) {
            arg0->phase.b.b1 = 9;
        }
        break;
    case BIRKIN_G3_MUT_SCALE_SURGE:
        arg0->scale_factor += 0x1F4;
        if (arg0->scale_factor >= 0x1180) {
            arg0->scale_factor = 0x11FF;
            arg0->phase.b.b1 = 0xA;
        }
        birkin_g3_mutate_morph_arms(arg0, arg1, arg2);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case BIRKIN_G3_MUT_SCALE_SETTLE:
        arg0->scale_factor -= 5;
        if (arg0->scale_factor < 0xFFF) {
            arg0->scale_factor = 0xFFF;
        }
        birkin_g3_mutate_morph_arms(arg0, arg1, arg2);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->phase.b.b1 = 0xB;
            arg0->morph_state = 0;
            arg0->anim_state.w = 0x06000F00;
            sndmgr_queue_actor_sfx(0xB, arg0);
        }
        break;
    case BIRKIN_G3_MUT_GROW_CLAWS:
        for (i = 0x14; i < 0x17; i++) {
            BirkinG3MutatePart *p = &arg0->parts[i];
            if ((p->scale_y += 0x100) >= 0x1000) {
                p->scale_y = 0xFFF;
            }
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->phase.b.b1 = 0xC;
            arg0->timer_a = 0x1E;
        }
        break;
    case BIRKIN_G3_MUT_FINISH_WAIT:
        if (--arg0->timer_a == 0) {
            arg0->cutscene_timer = 1;
            arg0->phase.h = 0x300;
        }
        break;
    }
    actor_trigger_anim_sfx(arg0);
}

void birkin_g3_mutate_finish(void *arg0) {

    u32 i;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        return;
    }
    *(s16 *)((u8 *)arg0 + 0x1AA) = *(u8 *)((u8 *)arg0 + 0x1AB);
    *(s32 *)arg0 &= ~0x800;
    *(u8 *)((u8 *)arg0 + 0x25C) &= 0xFE;
    for (i = 0; i < 8; i++) {
        birkin_g3_set_part_morph(arg0, k_birkin_g3_mutate_morph_parts[i], 0, 0);
    }
    for (i = 0x14; i < 0x17; i++) {
        u8 *p = *(u8 **)((u8 *)arg0 + 0x234) + i * 0x178;
        *(s32 *)p &= ~0x400;
    }
    *(s8 *)((u8 *)arg0 + 0x2C4) = 0;
    *(s8 *)((u8 *)arg0 + 0x2C5) = 1;
    *(s8 *)((u8 *)arg0 + 5) = 1;
    *(s16 *)((u8 *)arg0 + 6) = 0;
    *(u8 *)((u8 *)arg0 + 0x26F) &= 0x7F;
}

void birkin_g3_idle_taunt(void *arg0, s32 arg1, s32 arg2) {
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        sndmgr_queue_actor_sfx(0xA, arg0);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFE);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
    (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
    if ((temp_v0 << 0x10) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(u16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void birkin_g3_walk_chase(void *arg0, s32 arg1, s32 arg2) {
    extern s32 blk_path_find_zone_at_pos();

    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_trigger_anim_sfx();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern BirkinG3WalkPlayer g_player_actor;

    BirkinG3WalkPlayer *p = &g_player_actor;
    s32 var_a3;
    s32 var_s1;
    u16 temp_v0;
    u16 temp_v1_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case BIRKIN_G3_WALK_INIT:
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2C0))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) ((((*(u8 *)((s8 *)(arg0) + (0x2B4))) + 1) << 0x18) + 0xF00);
        (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xFE;
    case BIRKIN_G3_WALK_PURSUE:
        blk_path_update_enemy_route(arg0, &p->pos_x, 0, 0);
        var_a3 = 0x18;
        if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) >= 0x1389U) {
            var_a3 = 0x20;
        }
        if (p->life >= 0) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) += actor_calc_turn_step_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), var_a3);
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if ((u8) (*(u8 *)((s8 *)(arg0) + (0x2C1))) >= 0x15U) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        break;
    case BIRKIN_G3_WALK_UNSTUCK_INIT:
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
        {
            u8 idx = blk_path_find_zone_at_pos((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))));
            temp_v1_2 = k_birkin_g3_zone_turn_yaw_tbl[idx];
        }
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x2DU;
        (*(u16 *)((s8 *)(arg0) + (0x2B6))) = temp_v1_2;
    case BIRKIN_G3_WALK_UNSTUCK_TURN:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        var_s1 = 0;
        if ((birkin_g3_turn_toward_yaw(arg0, 0x10) != 0) || (temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1, (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0, ((temp_v0 << 0x10) == 0))) {
            var_s1 = 1;
        }
        if (var_s1 != 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(u8 *)((s8 *)(arg0) + (0x2C1))) = 0U;
        }
        break;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_apply_local_vel_xz(arg0, 0);
    actor_trigger_anim_sfx(arg0);
    if (birkin_g3_check_attack_range(arg0) == -1) {
        sndmgr_queue_actor_sfx(0xA, arg0);
    }
    birkin_g3_check_turn_needed(arg0);
    birkin_g3_try_leap_attack(arg0);
}

s32 birkin_g3_check_attack_range(BirkinG3RangeWork *arg0) {
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern u32 actor_same_facing_hemi(void *, void *);
    extern u32 actor_rand_u8(void);
    extern BirkinG3RangeWork g_player_actor;

    BirkinG3RangeSub *s0 = &arg0->extra;
    BirkinG3RangeWork *p = &g_player_actor;
    s16 dir;
    u32 range;
    u8 flg;

    dir = actor_calc_turn_step_xz(arg0, p->pos_x, p->pos_z, 0x300);
    if (p->life < 0) {
        return 0;
    }
    if (p->life < 20 && (actor_same_facing_hemi(arg0, p) & 0xFF) == 0) {
        if (s0->cooldowns[0] == 0 && dir == 0) {
            if (arg0->dist_to_player < 3500) {
                arg0->sub_state = 6;
                arg0->step_half = 0;
                return 1;
            }
        }
        return 0;
    }
    if (s0->combo_flag == 0) {
        if (s0->cooldowns[0] != 0 && s0->cooldowns[1] != 0) {
            s0->cooldowns[actor_rand_u8() & 1] = 0;
            return -1;
        }
        if (actor_calc_turn_step_xz(arg0, p->pos_x, p->pos_z, 1) >= 0) {
            range = 4000;
            flg = s0->cooldowns[0];
        } else {
            range = 3000;
            flg = s0->cooldowns[1];
        }
        if (flg == 0 && dir == 0) {
            if (arg0->dist_to_player < range) {
                arg0->sub_state = 4;
                arg0->step_half = 0;
                return 1;
            }
        }
        return 0;
    }
    if (s0->cooldowns[0] == 0 && dir == 0) {
        if (arg0->dist_to_player < 3000) {
            arg0->sub_state = 5;
            arg0->step_half = 0;
            return 1;
        }
    }
    return 0;
}

void birkin_g3_turn_in_place(BirkinG3TurnWork *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern void actor_trigger_anim_sfx(void *);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern BirkinG3TurnWork g_player_actor;

    BirkinG3TurnWork *p = &g_player_actor;
    BirkinG3TurnSub *s0 = &arg0->extra;
    s16 dir;
    s16 r;

    if (arg0->step_state.b.step == 0) {
        arg0->step_state.b.step = 1;
        arg0->anim_state = ((arg0->extra.combo_flag + 1) << 24) + 0xF00;
        s0->turn_val = actor_calc_turn_step_xz(arg0, p->pos_x, p->pos_z, 0x40);
        dir = (s0->turn_val > 0) ? 1 : -1;
        if (s0->grapple_flag_a == dir) {
            if (++s0->grapple_flag_b >= 3) {
                s0->grapple_flag_b = 0;
                s0->turn_val = -s0->turn_val;
            }
        }
        s0->grapple_flag_a = dir;
        arg0->timer_a = 32;
        s0->stuck_timer = 0;
        arg0->shadow_flags &= ~1;
    }
    arg0->yaw += s0->turn_val;
    r = actor_calc_turn_step_xz(arg0, p->pos_x, p->pos_z, 0x40);
    if (--arg0->timer_a == 0 || r == 0 || arg0->extra.turn_val == 0) {
        arg0->sub_state = 2;
        arg0->step_state.half = 0;
        birkin_g3_check_attack_range(arg0);
        birkin_g3_try_leap_attack(arg0);
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    actor_trigger_anim_sfx(arg0);
}

void birkin_g3_check_turn_needed(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_rand_u8();
    extern BirkinG3CheckTurnGameState g_game_state;

    if (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x1194U) && (g_game_state.player_life >= 0) && (actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x400) != 0) && (((0x1558 >> (actor_rand_u8() & 0xF)) & 1) || ((*(u8 *)((s8 *)(arg0) + (0x2C0))) != 0))) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 3;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void birkin_g3_claw_slash_dispatch(void *arg0) {
    extern s16 k_birkin_g3_claw_hit_part_tbl[][2];

    s32 temp_s1;

    k_birkin_g3_claw_slash_tbl[(*(u8 *)((s8 *)(arg0) + (6)))](arg0);
    do {
        temp_s1 = k_birkin_g3_claw_hit_part_tbl[(*(s16 *)((s8 *)(arg0) + (0x2B6)))][0];
    } while (0);
    if ((*(s8 *)((s8 *)(arg0) + (0x207))) != 0) {
        u8 a = temp_s1 + 1;
        birkin_g3_spawn_part_fx(arg0, a, 1);
        birkin_g3_spawn_part_fx(arg0, (temp_s1 + 3) & 0xFF, 1);
        do {
            do {
                do {
                    do {
                        (*(s8 *)((s8 *)(arg0) + (0x207)))--;
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
    }
}

void birkin_g3_claw_slash_start(BirkinG3SlashStartWork *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz(BirkinG3SlashStartWork *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(BirkinG3SlashStartWork *, s32, s32, s32);
    extern s32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(BirkinG3SlashStartWork *, s32, s32, s32);
    extern BirkinG3SlashStartGameState g_game_state;

    BirkinG3SlashStartSub *s;

    arg0->phase = 1;
    s = &arg0->sub;
    if (arg0->step == 0) {
        if (actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 1) >= 0) {
            s->turn_val = 0;
        } else {
            s->turn_val = 1;
        }
        arg0->timer_b = (1 << (actor_rand_u8() & 0xF)) & 0x5A0;
    }
    arg0->anim_state = ((s->turn_val + 7) << 24) + 0xF00;
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    arg0->phase_a = 0;
    arg0->phase_b = 0;
    arg0->shadow_flags |= 1;
    s->grapple_flag_b = 0;
}

void birkin_g3_claw_slash_swing(BirkinG3SlashSwingWork *arg0, s32 arg1, s32 arg2) {
    extern void birkin_g3_check_player_dead(void *arg0);

    extern void actor_apply_local_vel_xz(BirkinG3SlashSwingWork *, s32);
    extern s32 actor_calc_turn_step_xz(BirkinG3SlashSwingWork *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(BirkinG3SlashSwingWork *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(BirkinG3SlashSwingWork *);
    extern void sndmgr_queue_actor_sfx(s32, BirkinG3SlashSwingWork *);
    extern s32 skelanim_step_euler_keyframe(BirkinG3SlashSwingWork *, s32, s32, s32);
    extern s32 birkin_g3_check_claw_wall_spark();
    extern BirkinG3SlashSwingWork g_player_actor;
    extern BirkinG3ClawHitPartPair k_birkin_g3_claw_hit_part_tbl[];

    BirkinG3SlashSwingSub *sub = &arg0->extra;
    BirkinG3SlashSwingWork *player = &g_player_actor;
    u32 flags;
    s32 flg;

    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        flags = *arg0->anim_flags_ptr;
        arg0->sub_state = 2;
        arg0->phase.h = 0;
        if (sub->stuck_timer == 0) {
            sub->cooldowns[sub->turn_val] = (u8)arg0->phase_a + 0xA + (actor_rand_u8() & 7);
        }
        birkin_g3_check_turn_needed(arg0);
        birkin_g3_check_player_dead(arg0);
        sub->stuck_timer = 0;
        sub->leap_cooldown = ((u8)arg0->phase_a * 4) + 0x3C;
    } else {
        flags = *arg0->anim_flags_ptr;
        if (arg0->phase.b.b1 == 0 && arg0->timer_b != 0) {
            flg = 0;
            if (flags & 0x20000) {
                if (actor_calc_turn_step_xz(arg0, player->pos_x, player->pos_z, 0x440) != 0) {
                    if (((0x5A0 >> (actor_rand_u8() & 0xF)) & 1) == 0) {
                        flg = 1;
                    }
                }
                if (flg != 0) {
                    arg0->phase.b.b1 = 1;
                    sub->stuck_timer = 1;
                } else {
                    actor_turn_toward_xz(arg0, player->pos_x, player->pos_z, 0x40);
                    arg0->phase.h = 1;
                    sub->turn_val ^= 1;
                }
            }
        }
    }
    actor_apply_local_vel_xz(arg0, 0);
    actor_trigger_anim_sfx(arg0);
    if ((flags & 0x10000) && arg0->phase_a == 0) {
        if (birkin_g3_apply_slash_hit(arg0, sub->turn_val) != 0) {
            sndmgr_queue_actor_sfx(3, arg0);
            arg0->phase_a = 0xF;
            arg0->phase_b = 3;
            birkin_g3_spawn_part_fx(&g_player_actor, 8, 0);
        }
    }
    birkin_g3_check_claw_wall_spark(arg0, (k_birkin_g3_claw_hit_part_tbl[sub->turn_val].part_a + 1) & 0xFF);
}

s32 birkin_g3_check_claw_wall_spark(arg0, arg1)
    void *arg0;

u8 arg1;

{
    u16 temp_v1_2;
    BirkinG3BodyPart *part;

    if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x01000000) {
        if (birkin_g3_check_part_wall(arg0, (u8) arg1, 0x64) != 0) {
            part = &(*(BirkinG3BodyPart **)((s8 *)(arg0) + (0x234)))[(u8) arg1];
            temp_v1_2 = part->pos_z.u.lo;
            if ((u32) ((part->pos_x.u.lo + 0xE73) & 0xFFFF) < 0x4A9BU) {
                if ((s16) temp_v1_2 >= -0x55EF) {
                    if ((s16) temp_v1_2 < -0x2AF8) {
                        sndmgr_queue_actor_sfx(5, arg0);
                        birkin_g3_spawn_part_fx(arg0, (u8) (arg1 - 1), 6);
                        birkin_g3_spawn_part_fx(arg0, (u8) arg1, 6);
                        birkin_g3_spawn_part_fx(arg0, (u8) (arg1 + 1), 6);
                        return 1;
                    }
                    return 0;
                }
                return 0;
            }
        }
    }
    return 0;
}

void birkin_g3_claw_slash_recover(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern void birkin_g3_spawn_part_fx(void *, s32, u8);
    extern BirkinG3AttackParam k_birkin_g3_claw_hit_part_tbl[];

    s32 temp_a1;
    s16 temp_s0;
    void *temp_s2;

    temp_s2 = (unsigned char *)(arg0) + 0x2B4;
    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        temp_a1 = (*(s16 *)((s8 *)(temp_s2) + (2)));
        if (temp_a1 == 0) {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x072E0F00;
        } else {
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x08260F00;
        }
        temp_s0 = k_birkin_g3_claw_hit_part_tbl[temp_a1].s[0];
        birkin_g3_spawn_part_fx(arg0, (temp_s0 + 1) & 0xFF, 6);
        birkin_g3_spawn_part_fx(arg0, (temp_s0 + 2) & 0xFF, 6);
        birkin_g3_spawn_part_fx(arg0, (temp_s0 + 3) & 0xFF, 6);
    }
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        (*(s8 *)((s8 *)(((unsigned char *)(temp_s2) + (*(s16 *)((s8 *)(temp_s2) + (2))))) + (4))) = 0x1E;
        birkin_g3_check_turn_needed(arg0);
        (*(s8 *)((s8 *)(temp_s2) + (0xC))) = 0;
    }
}

void birkin_g3_check_player_dead(void *arg0) {
    extern BirkinG3PlayerDeadGameState g_game_state;

    if (g_game_state.player_life < 0) {
        *(s8 *)((u8 *)arg0 + 5) = 1;
        *(s16 *)((u8 *)arg0 + 6) = 0;
        *(s32 *)arg0 |= 0x4A;
    }
}

void birkin_g3_combo_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g3_combo_attack_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void birkin_g3_combo_lunge(BirkinG3LungeWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(BirkinG3LungeWork *, s32);
    extern u16 actor_calc_turn_step_xz(BirkinG3LungeWork *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(BirkinG3LungeWork *, s32, s32, s32);
    extern void actor_trigger_anim_sfx(BirkinG3LungeWork *);
    extern void sndmgr_queue_actor_sfx(s32, BirkinG3LungeWork *);
    extern s32 skelanim_step_euler_keyframe(BirkinG3LungeWork *, s32, s32, s32);
    extern s32 birkin_g3_apply_combo_hit(void *, s32);
    extern BirkinG3LungeGameState g_game_state;

    switch (arg0->phase.b.b1) {
    case BIRKIN_G3_LUNGE_INIT:
        arg0->phase.b.b1 = 1;
        arg0->anim_state = 0x09000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->turn_val = actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x20);
        arg0->grapple_flag_b = 0;
        arg0->shadow_flags |= 1;
        break;
    case BIRKIN_G3_LUNGE_CHARGE:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        arg0->yaw += arg0->turn_val;
        if ((*arg0->anim_flags_ptr & 0x70000) && birkin_g3_apply_combo_hit(arg0, 3) != 0) {
            sndmgr_queue_actor_sfx(0xD, arg0);
            arg0->phase.s = 0x100;
        } else if (*arg0->anim_flags_ptr & 0x80000) {
            arg0->phase.b.b1 = 2;
            arg0->anim_state = 0x0C000F00;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        }
        break;
    case BIRKIN_G3_LUNGE_MISS_RECOVER:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->sub_state = 2;
            arg0->phase.s = 0;
            arg0->extra = 0;
            arg0->attack_cooldown = 0x1E;
            sndmgr_queue_actor_sfx(0xA, arg0);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
    actor_trigger_anim_sfx(arg0);
}

void birkin_g3_combo_flurry(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_trigger_anim_sfx();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern s32 birkin_g3_check_claw_wall_spark();
    extern void birkin_g3_spawn_part_fx(void *, s32, u8);
    extern s32 birkin_g3_apply_combo_hit(void *, s32);
    extern BirkinG3AttackParam k_birkin_g3_claw_hit_part_tbl[];

    s32 var_a0;
    s32 temp_s0_2;
    s32 var_a1;
    s8 temp_a0;
    u32 temp_s0;

    if ((*(u8 *)((s8 *)(arg0) + (7))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x206))) = 4;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 4;
    }
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        (*(s16 *)((s8 *)(arg0) + (6))) = 0x200;
    }
    actor_apply_local_vel_xz(arg0, 0);
    actor_trigger_anim_sfx(arg0);
    temp_s0 = *(*(u16 **)((s8 *)(arg0) + (0x214))) & 7;
    if ((temp_s0 != 0) && ((*(s8 *)((s8 *)(arg0) + (0x206))) != temp_s0) && (birkin_g3_apply_combo_hit(arg0, temp_s0 - 1) != 0)) {
        var_a0 = 0xD;
        if (temp_s0 < 3U) {
            var_a0 = 3;
        }
        sndmgr_queue_actor_sfx(var_a0, arg0);
        (*(s8 *)((s8 *)(arg0) + (0x206))) = (s8) temp_s0;
        (*(s8 *)((s8 *)(arg0) + (0x207))) = 4;
    }
    if ((*(s8 *)((s8 *)(arg0) + (0x207))) != 0) {
        temp_a0 = (*(s8 *)((s8 *)(arg0) + (0x206)));
        temp_s0_2 = k_birkin_g3_claw_hit_part_tbl[temp_a0 - 1].s[0];
        if (temp_a0 < 3) {
            birkin_g3_spawn_part_fx(arg0, (temp_s0_2 + 1) & 0xFF, 1);
            birkin_g3_spawn_part_fx(arg0, (temp_s0_2 + 3) & 0xFF, 1);
        } else {
            birkin_g3_spawn_part_fx(arg0, temp_s0_2 & 0xFF, 1);
        }
        (*(s8 *)((s8 *)(arg0) + (0x207))) = (s8) ((u8) (*(s8 *)((s8 *)(arg0) + (0x207))) - 1);
    }
    birkin_g3_check_claw_wall_spark(arg0, (k_birkin_g3_claw_hit_part_tbl[(*(s8 *)((s8 *)(arg0) + (0x206)))].b[1] + 1) & 0xFF);
}

void birkin_g3_combo_recover(BirkinG3RecoverWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->step_state.b.sub_step) {
    case BIRKIN_G3_COMBO_REC_INIT:
        arg0->step_state.b.sub_step = 1;
        arg0->anim_state = 0x06000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        sndmgr_queue_actor_sfx(11, arg0);
        break;
    case BIRKIN_G3_COMBO_REC_ROAR:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->step_state.b.sub_step = 2;
            arg0->timer_a = 31;
            arg0->anim_state = 0x3F00;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case BIRKIN_G3_COMBO_REC_PAUSE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x40);
        if (--arg0->timer_a == 0) {
            arg0->sub_state = 2;
            arg0->step_state.half = 0;
            arg0->extra = 0;
            arg0->attack_cooldown = 60;
            birkin_g3_check_player_dead(arg0);
        }
        break;
    }
}

void birkin_g3_grab_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g3_grab_attack_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void birkin_g3_grab_attempt(BirkinG3Actor *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern s32 actor_same_facing_hemi(void *, void *);
    extern s32 actor_extract_anim_root_delta();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern void birkin_g3_spawn_part_fx(void *, s32, u8);
    extern s32 g_player_actor;

    BirkinG3PlayerTarget *pl = (BirkinG3PlayerTarget *)&g_player_actor;

    switch (arg0->state.b.sub_step) {
    case BIRKIN_G3_GRAB_TRY_INIT:
        arg0->state.b.sub_step = 1;
        arg0->anim.word = 0x06000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        arg0->render_flags |= 1;
        break;
    case BIRKIN_G3_GRAB_TRY_WINDUP:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if (*arg0->anim_flags_ptr & 0x10000) {
            arg0->state.b.sub_step = 2;
            arg0->turn_val.u = 0;
            if (actor_calc_turn_step_xz(arg0, pl->pos_x, pl->pos_z, 0x40) != 0) {
                arg0->turn_val.u = actor_calc_turn_step_xz(arg0, pl->pos_x, pl->pos_z, 0x10);
            }
        }
        break;
    case BIRKIN_G3_GRAB_TRY_REACH_INIT:
        arg0->state.b.sub_step = 3;
        arg0->anim.word = 0x0B000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case BIRKIN_G3_GRAB_TRY_REACH:
        arg0->yaw += arg0->turn_val.u;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if ((*arg0->anim_flags_ptr & 0x10000) && (birkin_g3_check_claw_hit(arg0, 4) != 0)) {
            if (pl->hp < 0x14) {
                if (!(actor_same_facing_hemi(arg0, pl) & 0xFF)) {
                    arg0->state.h.step_half = 0x100;
                    sndmgr_queue_actor_sfx(4, arg0);
                    return;
                }
            }
            if (pl_apply_damage(0xA, 0) != 2) {
                birkin_g3_set_player_damage(actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF);
            } else {
                birkin_g3_set_player_dead();
            }
            sndmgr_queue_actor_sfx(0xD, arg0);
            birkin_g3_spawn_part_fx(arg0, 6, 1);
        }
        if (*arg0->anim_flags_ptr & 0x20000) {
            arg0->state.b.sub_step = 4;
        }
        break;
    case BIRKIN_G3_GRAB_TRY_MISS_INIT:
        arg0->state.b.sub_step = 5;
        arg0->anim.word = 0x0C000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case BIRKIN_G3_GRAB_TRY_MISS:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.b.sub_s = 2;
            arg0->state.h.step_half = 0;
            arg0->combo_flag = 0;
            arg0->attack_cooldown = 0x3C;
            sndmgr_queue_actor_sfx(0xA, arg0);
            birkin_g3_check_player_dead(arg0);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g3_grab_execute(u8 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern s32 actor_extract_anim_root_delta();
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(void *);
    extern s32 skelanim_step_euler_keyframe();
    extern void birkin_g3_spawn_part_fx(void *, s32, u8);
    extern BirkinG3GrabGameState g_game_state;
    extern BirkinG3GrabPlayer g_player_actor;

    BirkinG3Actor *actor = (BirkinG3Actor *)arg0;
    u32 flags;
    u32 i;

    if (actor->state.b.sub_step == 0) {
        actor->flags |= 2;
        actor->status_flags |= 0x80;
        actor->state.b.sub_step = 1;
        g_player_actor.target_actor = actor;
        g_player_actor.grapple_anim_a = actor->motion_ptr_a;
        g_player_actor.state = 0x06000000;
        g_player_actor.grapple_anim_b = actor->motion_ptr_b;
        g_player_actor.damage_cnt |= 0x80;
        actor_sync_grapple_origin(&g_player_actor, arg1, arg2, 0);
        g_player_actor.yaw = actor->yaw + 0x800;
        g_player_actor.flags |= 0x4A;
        actor->grapple_flag_a = 1;
        actor->grapple_flag_b = 1;
        actor->parts[6].tint_color = 0xF0F3F;
        g_game_state.player_flags |= 0x04000100;
    }
    actor_extract_anim_root_delta(actor, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(actor, arg1, arg2, 0x100) != 0) {
        actor->state.h.step_half = 0x200;
    }
    actor_apply_local_vel_xz(actor, 0);
    actor_trigger_anim_sfx(actor);
    flags = *actor->anim_flags_ptr;
    if (flags & 0x100000) {
        if ((0x5FFA >> (actor_rand_u8() & 0xF)) & 1) {
            birkin_g3_spawn_part_fx(actor, 6, actor_rand_u8() & 1);
        }
        if ((0x17E4 >> (actor_rand_u8() & 0xF)) & 1) {
            birkin_g3_spawn_part_fx(actor, 6, 9);
        }
    }
    if (flags & 0x400000) {
        for (i = 0xE; i < 0x11; i++) {
            u32 off = i * 0x178;
            *(u32 *)((*(u8 **)(arg0 + 0x234)) + off + 0x60) = 0xF0F3F;
        }
        for (i = 0x14; i < 0x17; i++) {
            u32 off = i * 0x178;
            *(u32 *)((*(u8 **)(arg0 + 0x234)) + off + 0x60) = 0xF0F3F;
        }
    }
    if (flags & 0x200000) {
        birkin_g3_spawn_part_fx(arg0, 0xF, 1);
        birkin_g3_spawn_part_fx(arg0, 0x15, 1);
        if ((0x17E4 >> (actor_rand_u8() & 0xF)) & 1) {
            birkin_g3_spawn_part_fx(arg0, 0xE, 0);
            birkin_g3_spawn_part_fx(arg0, 0x10, 0);
            birkin_g3_spawn_part_fx(arg0, 0x14, 0);
            birkin_g3_spawn_part_fx(arg0, 0x16, 0);
        }
    }
}

void birkin_g3_grab_recover(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case BIRKIN_G3_GRAB_REC_INIT:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x06000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        sndmgr_queue_actor_sfx(0xA, arg0);
        return;
    case BIRKIN_G3_GRAB_REC_ROAR:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(u8 *)((s8 *)(arg0) + (7))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xFF00;
        }
        actor_apply_local_vel_xz(arg0, 0);
        return;
    case BIRKIN_G3_GRAB_REC_IDLE:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0xF);
        return;
    }
}

void birkin_g3_leap_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g3_leap_attack_tbl)[(*(u8 *)((s8 *)(arg0) + (6)))])();
}

void birkin_g3_leap_ascend(BirkinG3LeapAscendWork *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, BirkinG3LeapAscendWork *);
    extern s32 skelanim_step_euler_keyframe(BirkinG3LeapAscendWork *, s32, s32, s32);
    extern s32 birkin_g3_turn_toward_yaw(void *, s32);

    s32 dx, dz;

    switch (arg0->state.b.b3) {
    case BIRKIN_G3_LEAP_ASC_INIT:
        dx = 0x1388 - arg0->pos_x;
        dz = -0x40D8 - arg0->pos_z;
        {
            s32 dist2 = dx * dx + dz * dz;
            arg0->state.b.b3 = 1;
            arg0->anim_state = 0x0D000F00;
            arg0->vel_x = gte_sqrt_u32(dist2) / 17;
        }
        arg0->vel_y = -0x54A;
        arg0->vel_z = 0;
        arg0->turn_val = actor_atan2_xz((s16)arg0->pos_x, (s16)arg0->pos_z, 0x1388, -0x40D8);
        arg0->grapple_flag_b = 0;
        arg0->shadow_flags |= 1;
    case BIRKIN_G3_LEAP_ASC_CROUCH:
        birkin_g3_turn_toward_yaw(arg0, 0x80);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*arg0->anim_flags_ptr & 0x10000) {
            arg0->state.b.b3 = 2;
            arg0->fall_phase = 1;
            arg0->phase_b = 0;
            arg0->flags |= 8;
            arg0->damage_cnt |= 0x80;
            sndmgr_queue_actor_sfx(6, arg0);
            pad_rumble_add_large(8, 0x64, 0);
        }
        break;
    case BIRKIN_G3_LEAP_ASC_AIRBORNE:
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (arg0->phase_b == 0 && skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->phase_b = 1;
            arg0->flags |= 0x400;
        }
        arg0->vel_y += 0x50;
        if (arg0->vel_y >= 0 && arg0->pos_y >= -0x1770) {
            arg0->state.h.h2 = 0x100;
            arg0->pos_x = 0x1388;
            arg0->pos_y = -0x1770;
            arg0->pos_z = -0x40D8;
            sndmgr_queue_actor_sfx(7, arg0);
            arg0->leap_zone_target = 0x1C;
            arg0->leap_zone_cur = 7;
            pad_rumble_add_large(8, 0x64, 0);
        }
        break;
    }
    arg0->floor_no = arg0->pos_y / 1800;
}

void birkin_g3_leap_perch_wait(void *arg0, s32 arg1, s32 arg2) {
    extern void actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();
    extern BirkinG3PerchGameState g_game_state;

    s32 dx;
    s32 dz;
    s32 v;

    if (*(u8 *)((u8 *)arg0 + 7) == 0) {
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0x01000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        dx = 0x1388 - g_game_state.player_pos_x;
        dz = -0x40D8 - g_game_state.player_pos_z;
        *(u16 *)((u8 *)arg0 + 0x1F4) = gte_sqrt_u32(dx * dx + dz * dz) >> 4;
        *(u16 *)((u8 *)arg0 + 0x1AA) |= 0x4400;
    }
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    v = *(s16 *)((u8 *)arg0 + 0x1E0);
    if (v < 0) {
        v = -v;
    }
    *(s16 *)((u8 *)arg0 + 0x1F4) -= v;
    if (*(s16 *)((u8 *)arg0 + 0x1F4) < 0) {
        *(s16 *)((u8 *)arg0 + 6) = 0x200;
    }
}

void birkin_g3_leap_drop_slam(BirkinG3DropSlamWork *arg0, s32 arg1, s32 arg2) {
    extern BirkinG3DropSlamPlayer g_player_actor;
    extern void actor_apply_local_vel_yz(void *, s32, s32);
    extern s32 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);
    extern void actor_trigger_anim_sfx(void *);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern s32 birkin_g3_check_claw_wall_spark(void *, s32);
    extern void birkin_g3_check_player_dead(void *);

    extern s32 blk_path_find_zone_at_pos(s32, s32);
    extern BirkinG3DropSlamGameState g_game_state;

    s16 *p;
    s32 dx, dz;
    BirkinG3DropSlamPlayer *pl = &g_player_actor;
    s8 *tbl;

    switch (arg0->step) {
    case BIRKIN_G3_DROP_SLAM_INIT:
        arg0->step = 1;
        arg0->anim_state = 0x0D000F00;
        tbl = k_birkin_g3_leap_zone_target_tbl;
        {
            s32 idx = tbl[blk_path_find_zone_at_pos(pl->pos_x_lo, pl->pos_z_lo) & 0xFF];
            p = (s16 *)(*(u8 **)(g_game_state.s18000.room_hdr + 0x38) + idx * 0xC + 4);
        }
        arg0->target_x = (p[0] + p[2]) >> 1;
        arg0->target_z = (p[1] + p[3]) >> 1;
        dx = arg0->target_x - arg0->pos_x;
        dz = arg0->target_z - arg0->pos_z;
        arg0->vel_x = gte_sqrt_u32(dx * dx + dz * dz) / 22;
        arg0->vel_y = -0x354;
        arg0->vel_z = 0;
        arg0->yaw = arg0->turn_val = actor_atan2_xz(*(s16 *)((u8 *)arg0 + 0x2A), *(s16 *)((u8 *)arg0 + 0x32), arg0->target_x, arg0->target_z);
        arg0->flags |= 4;
        /* fallthrough */
    case BIRKIN_G3_DROP_SLAM_LAUNCH:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*arg0->anim_flags_ptr & 0x10000) {
            arg0->step = 2;
            arg0->phase_b = 0;
            sndmgr_queue_actor_sfx(6, arg0);
        }
        break;
    case BIRKIN_G3_DROP_SLAM_FALLING:
        actor_apply_local_vel_yz(arg0, arg0->turn_val - arg0->yaw, 0);
        if (arg0->phase_b == 0) {
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
                arg0->phase_b = 1;
            }
        }
        {
            s16 v = arg0->vel_y + 0x50;
            arg0->vel_y = v;
            arg0->floor_no = arg0->pos_y / 1800;
            if (v >= 0x354 && arg0->vel_x != 0) {
                arg0->vel_x = 0;
                arg0->flags &= ~0x40C;
                arg0->yaw = actor_atan2_xz(*(s16 *)((u8 *)arg0 + 0x2A), *(s16 *)((u8 *)arg0 + 0x32), pl->pos_x_lo, pl->pos_z_lo);
                arg0->form_flags &= 0xBBFF;
            }
        }
        if (arg0->pos_y + 0xC8 >= arg0->floor_y) {
            arg0->step = 3;
            arg0->anim_state = 0x0E000300;
            arg0->phase_a = 1;
            arg0->fall_phase = 0;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
            arg0->pos_x = arg0->target_x;
            arg0->pos_y = arg0->floor_y;
            arg0->floor_no = 0;
            arg0->phase_b = 0;
            arg0->pos_z = arg0->target_z;
            arg0->damage_cnt &= 0x7F;
            arg0->form_flags &= 0xBBFF;
            pad_rumble_add_large(8, 0x8C, 0);
        }
        break;
    case BIRKIN_G3_DROP_SLAM_IMPACT:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->fall_phase = 0;
            arg0->sub_state = 2;
            *(s16 *)((u8 *)arg0 + 6) = 0;
            arg0->leap_cooldown = 0x3C;
            if ((0x57EA >> (actor_rand_u8() & 0xF)) & 1) {
                arg0->leap_cooldown += 0x3C;
            }
            birkin_g3_check_player_dead(arg0);
        }
        actor_trigger_anim_sfx(arg0);
        if ((*arg0->anim_flags_ptr & 0x10000) && (arg0->phase_a == 0) && (birkin_g3_apply_slash_hit(arg0, 0) != 0)) {
            arg0->phase_a = 1;
            arg0->phase_b = 3;
            sndmgr_queue_actor_sfx(3, arg0);
            birkin_g3_spawn_part_fx(&g_player_actor, 8, 0);
        }
        if (*arg0->anim_flags_ptr & 0x08000000) {
            arg0->leap_zone_target = 0x1D;
            arg0->leap_zone_cur = 7;
        }
        birkin_g3_check_claw_wall_spark(arg0, 0xE);
        if (arg0->phase_b != 0) {
            birkin_g3_spawn_part_fx(arg0, 0xE, 1);
            birkin_g3_spawn_part_fx(arg0, 0x10, 1);
            arg0->phase_b--;
        }
        break;
    }
}

s32 birkin_g3_check_leap_zone(void *arg0, s32 arg1) {
    extern s32 blk_path_find_zone_at_pos();
    extern BirkinG3LeapZoneGameState g_game_state;

    s8 *var_a0;
    s32 temp_s0;
    s32 temp_v1;

    temp_s0 = blk_path_find_zone_at_pos(g_game_state.player_pos_x_lo, g_game_state.player_pos_z_lo) & 0xFF;
    temp_v1 = blk_path_find_zone_at_pos((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32)))) & 0xFF;
    if (arg1 == 0) {
        var_a0 = k_birkin_g3_leap_zone_mat_a;
    } else {
        var_a0 = k_birkin_g3_leap_zone_mat_b;
    }
    return (var_a0 + (temp_v1 * 0xB))[temp_s0];
}

void birkin_g3_try_leap_attack(void *arg0) {
    extern BirkinG3TryLeapGameState g_game_state;
    extern s32 actor_rand_u8(void);

    u32 var_v1;

    if (g_game_state.player_life >= 0) {
        var_v1 = 0x1C2;
        if (g_game_state.player_flags & 0x20) {
            var_v1 = 0x177;
        }
        if (((*(u8 *)((s8 *)(arg0) + (0x2C7))) == 0) && (birkin_g3_check_leap_zone(arg0, (u32) (*(s16 *)((s8 *)(arg0) + (0x1F2))) < var_v1) == 0) && ((0x1A0 >> (actor_rand_u8() & 0xF)) & 1)) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 7;
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
    }
}

void birkin_g3_stagger_flinch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    extern f32 sndmgr_queue_actor_sfx();

    u8 *temp_s3 = (u8 *)arg0 + 0x2B4;
    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case BIRKIN_G3_STAGGER_INIT:
        (*(u8 *)((u8 *)arg0 + 6)) = 1;
        (*(s32 *)((u8 *)arg0 + 0x1E8)) = 0x04000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        sndmgr_queue_actor_sfx(0xA, arg0);
        return;
    case BIRKIN_G3_STAGGER_RECOIL:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*(*(s32 **)((u8 *)arg0 + 0x214)) & 0x10000) {
            (*(u8 *)((u8 *)arg0 + 0x26F)) &= 0x7F;
            if (birkin_g3_check_leap_zone(arg0, 1) == 0) {
                temp_s3[0x1C] = 0;
                (*(s32 *)((u8 *)arg0 + 4)) = 0x01070000;
            } else {
                (*(u16 *)((u8 *)arg0 + 6)) = 0x200;
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case BIRKIN_G3_STAGGER_RECOVER:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((u8 *)arg0 + 4)) = 0x01020000;
            temp_s3[0x1C] = 0;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void birkin_g3_enrage_roar(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    extern void sndmgr_queue_actor_sfx();

    u8 *p = (u8 *)arg0 + 0x2B4;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2B4))) = 2;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x06000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        sndmgr_queue_actor_sfx(0xB, arg0);
        return;
    }
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
        p[0x1C] = 0;
    }
    actor_apply_local_vel_xz(arg0, 0);
}

void birkin_g3_damage_dispatch(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        birkin_g3_damage_process(arg0, arg1, arg2);
    } else {
        birkin_g3_damage_recover((s32)arg0, arg1, arg2);
    }
    birkin_g3_update_screen_shake(arg0);
}

void birkin_g3_damage_process(BirkinG3DamageWork *arg0, s32 arg1, s32 arg2) {
    extern void sndmgr_queue_actor_sfx(s32, BirkinG3DamageWork *);
    extern BirkinG3DamageGameState g_game_state;
    extern void (*k_birkin_g3_hit_fx_weapon_tbl[])(BirkinG3DamageWork *, s32, s32);

    SVECTOR sv;
    BirkinG3DamageSub *sub = &arg0->extra;

    k_birkin_g3_hit_fx_weapon_tbl[arg0->state.b.b1 - 1](arg0, arg1, arg2);
    sub->blood_spray_state = 2;
    sub->blood_spray_timer = 0;
    if (arg0->state.b.b1 != 0x10) {
        sndmgr_queue_actor_sfx(2, arg0);
    }
    if (arg0->state.b.b1 != 1) {
        u8 a = k_birkin_g3_hit_zone_part_tbl[(u8)(arg0->hit_zone % 3)];
        u8 b = k_birkin_g3_weapon_fx_type_tbl[arg0->state.b.b1 - 1];
        sv.vx = 0x12C;
        sv.vy = 0;
        sv.vz = 0;
        birkin_g3_spawn_part_fx_offset(arg0, a, b, &sv);
        sv.vx = -0x64;
        birkin_g3_spawn_part_fx_offset(arg0, a, b, &sv);
    }
    if (g_game_state.player_life < 0x14) {
        arg0->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + 0x01000000;
        birkin_g3_ai_dispatch(arg0, arg1, arg2);
        return;
    }
    if (sub->fall_phase != 0) {
        arg0->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + 0x01000000;
        birkin_g3_ai_dispatch(arg0, arg1, arg2);
        return;
    }
    if (sub->hit_fx_type != 0) {
        arg0->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + 0x01000000;
        birkin_g3_ai_dispatch(arg0, arg1, arg2);
        return;
    }
    {
        s32 thresh = (g_game_state.player_flags & 0x20) ? 0x1F4 : 0x258;
        if (arg0->life >= thresh) {
            sub->flinch_meter -= k_birkin_g3_stagger_dmg_hi_hp[arg0->state.b.b1 - 1];
            if (sub->flinch_meter <= 0) {
                *((s8 *)arg0 + 0x2C0) = 0;
                sub->flinch_meter = 0x28;
                sub->hit_fx_type = 1;
                arg0->state.w = 0x01080000;
                arg0->vel_x = sub->saved_vel_x;
                arg0->vel_y = sub->saved_vel_y;
                arg0->vel_z = sub->saved_vel_z;
                sub->saved_sub = arg0->state.b.b1;
                sub->saved_phase = arg0->state.b.b2;
                sub->saved_step = arg0->state.b.b3;
                return;
            }
            arg0->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + 0x01000000;
            birkin_g3_ai_dispatch(arg0, arg1, arg2);
            return;
        } else {
            sub->flinch_meter -= k_birkin_g3_stagger_dmg_lo_hp[arg0->state.b.b1 - 1];
            if (sub->flinch_meter <= 0) {
                *((s8 *)arg0 + 0x2C0) = 0;
                sub->flinch_meter = 0x28;
                if (arg0->extra.combo_flag == 0) {
                    sub->hit_fx_type = 1;
                    arg0->state.w = 0x01090000;
                    arg0->vel_x = sub->saved_vel_x;
                    arg0->vel_y = sub->saved_vel_y;
                    arg0->vel_z = sub->saved_vel_z;
                    sub->saved_sub = arg0->state.b.b1;
                    sub->saved_phase = arg0->state.b.b2;
                    sub->saved_step = arg0->state.b.b3;
                    return;
                }
            }
            arg0->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + 0x01000000;
            birkin_g3_ai_dispatch(arg0, arg1, arg2);
            return;
        }
    }
}

s32 birkin_g3_damage_recover(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();

    extern s32 actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();

    void *temp_s3;

    temp_s3 = arg0 + 0x2B4;
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01020000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
        (*(u8 *)((s8 *)(temp_s3) + (6))) = (u8) (*(u8 *)((s8 *)(arg0) + (5)));
        (*(u8 *)((s8 *)(temp_s3) + (7))) = (u8) (*(u8 *)((s8 *)(arg0) + (6)));
        (*(u8 *)((s8 *)(temp_s3) + (8))) = (u8) (*(u8 *)((s8 *)(arg0) + (7)));
    }
    return actor_apply_local_vel_xz(arg0, 0);
}

void birkin_g3_hit_fx_noop(void) {

}

void birkin_g3_hit_fx_shotgun(void *arg0) {
    (*(s8 *)((s8 *)(arg0) + (0x2D8))) = 1;
}

void birkin_g3_hit_fx_bullet(void *arg0) {
    extern s32 actor_rand_u8(void);

    u8 *p = k_birkin_g3_fx_part_id_tbl;
    u32 r = actor_rand_u8() & 3;
    u32 idx = ((u8)((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) * 4) + r;
    birkin_g3_spawn_part_fx(
        arg0,
        p[idx],
        k_birkin_g3_weapon_fx_type_tbl[(*(u8 *)((s8 *)(arg0) + (5))) - 1]
    );
}

void birkin_g3_hit_fx_heavy(void *arg0) {
    extern s32 actor_rand_u8();

    s32 temp_s3;
    u32 var_s0;
    u32 var_s1;
    u8 temp_a1;

    temp_a1 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_a1 == 0x10) {
        if ((*(u8 *)((s8 *)(arg0) + (0x2BF))) == 0) {
            (*(u8 *)((s8 *)(arg0) + (0x2BF))) = 0x1EU;
            goto spawn_heavy_fx;
        }
    } else {
spawn_heavy_fx:
        temp_s3 = ((((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) & 0xFF) != 0) * 4;
        if ((temp_a1 == 0xA) || (var_s1 = 3, (temp_a1 == 0x10))) {
            var_s1 = 6;
        }
        var_s0 = 0;
        if (var_s1 != 0) {
            do {
                var_s0 += 1;
                birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(temp_s3 + (actor_rand_u8() & 0xFF)) & 7], 2);
            } while (var_s0 < var_s1);
        }
    }
}

void birkin_g3_hit_fx_acid(void *arg0) {
    extern s32 actor_rand_u8();

    s32 temp_s1;
    u32 i;

    temp_s1 = ((((*(u8 *)((s8 *)(arg0) + (0x26E))) % 3) & 0xFF) != 0) * 4;
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 2) {
        for (i = 0; i < 3U; i++) {
            birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[temp_s1 + (actor_rand_u8() & 7)], 4);
        }
    } else {
        for (i = 0; i < 4U; i++) {
            birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[temp_s1 + (actor_rand_u8() & 7)], 5);
        }
    }
}

void birkin_g3_hit_fx_rocket(void *arg0) {
    extern s32 actor_rand_u8();

    if (*(u8 *)((u8 *)arg0 + 4) == 2) {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0xF;
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
    } else {
        *(s8 *)((u8 *)arg0 + 0x2B5) = 0x2D;
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
        birkin_g3_spawn_part_fx(arg0, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 8);
    }
}

void birkin_g3_update_blood_spray(BirkinG3BloodWork *arg0) {
    extern s16 actor_atan2_xz(s16, s16, s16, s16);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s16, void *, SVECTOR *);
    extern BirkinG3BloodGameState g_game_state;

    SVECTOR sv0;
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;
    s16 ang;

    switch (arg0->blood_part_a) {
    case BIRKIN_G3_BLOOD_IDLE:
        break;
    case BIRKIN_G3_BLOOD_START:
        arg0->blood_part_a = 2;
        arg0->blood_part_b = 0;
        arg0->blood_timer = actor_atan2_xz(arg0->pos_x.h.lo, arg0->pos_z.h.lo, g_game_state.player_pos_x.h.lo, g_game_state.player_pos_z.h.lo);
    case BIRKIN_G3_BLOOD_SPRAY:
        sv0.vx = 0;
        ang = arg0->blood_timer;
        sv0.vz = 0;
        sv0.vy = ang;
        gte_rot_matrix_yxz(&sv0, &mtx);
        sv0.vx = -(arg0->blood_part_b * 100);
        sv0.vy = 200;
        gte_apply_matrix_sv_asm(&mtx, &sv0, &sv1);

        sv0.vx = -100;
        sv0.vy = -500;
        sv0.vz = 0;
        if ((u8)(arg0->hit_zone % 3) == 0) {
            sv0.vy = 500;
        }
        gte_apply_matrix_sv_asm(&mtx, &sv0, &sv2);

        {
            BirkinG3BloodPart *p = arg0->parts;
            sv0.vx = arg0->pos_x.h.lo + sv1.vx;
            sv0.vy = p[9].world_y_lo + sv1.vy;
            sv0.vz = arg0->pos_z.h.lo + sv1.vz;
        }
        esp_spawn_basic(((0x65C - (arg0->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, ang, &k_gte_identity_mtx, &sv0);
        arg0->blood_part_b++;

        sv0.vx = (sv2.vx + (arg0->pos_x.h.lo + sv1.vx)) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv0.vz = (sv2.vz + (arg0->pos_z.h.lo + sv1.vz)) - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((0x65C - (arg0->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)), ang, &k_gte_identity_mtx, &sv0);
        }
        if (arg0->blood_part_b == 1) {
            s16 ang2 = ang + 0x800;
            esp_spawn_basic(0x217D0, ang2, &k_gte_identity_mtx, &sv0);
            esp_spawn_basic(0x20C18, ang2, &k_gte_identity_mtx, &sv0);
        }
        arg0->blood_part_b++;

        sv0.vx = arg0->pos_x.h.lo + sv1.vx + (u16)sv2.vx * 2;
        sv0.vz = arg0->pos_z.h.lo + sv1.vz + (u16)sv2.vz * 2;
        esp_spawn_basic(((0x65C - (arg0->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, ang, &k_gte_identity_mtx, &sv0);
        arg0->blood_part_b++;

        sv0.vx = (arg0->pos_x.h.lo + sv1.vx + sv2.vx * 3) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv0.vz = (arg0->pos_z.h.lo + sv1.vz + sv2.vz * 3) - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((0x65C - (arg0->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)), ang, &k_gte_identity_mtx, &sv0);
        }
        arg0->blood_part_b++;

        sv0.vx = arg0->pos_x.h.lo + sv1.vx + (u16)sv2.vx * 4;
        sv0.vz = arg0->pos_z.h.lo + sv1.vz + (u16)sv2.vz * 4;
        esp_spawn_basic(((0x65C - (arg0->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, ang, &k_gte_identity_mtx, &sv0);
        arg0->blood_part_b++;

        sv0.vx = (arg0->pos_x.h.lo + sv1.vx + sv2.vx * 5) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv0.vz = (arg0->pos_z.h.lo + sv1.vz + sv2.vz * 5) - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((0x65C - (arg0->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)), ang, &k_gte_identity_mtx, &sv0);
        }
        arg0->blood_part_b++;

        sv0.vx = arg0->pos_x.h.lo + sv1.vx + sv2.vx * 6;
        sv0.vz = arg0->pos_z.h.lo + sv1.vz + sv2.vz * 6;
        esp_spawn_basic(((0x65C - (arg0->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, ang, &k_gte_identity_mtx, &sv0);
        arg0->blood_part_b++;

        sv0.vx = (arg0->pos_x.h.lo + sv1.vx + sv2.vx * 7) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv0.vz = (arg0->pos_z.h.lo + sv1.vz + sv2.vz * 7) - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((0x65C - (arg0->blood_part_b * 0x1E)) - (actor_rand_u8() & 0xFF)), ang, &k_gte_identity_mtx, &sv0);
        }
        if (arg0->blood_part_b++ >= 0x11) {
            arg0->blood_part_a = 0;
        }
        break;
    }
}

s32 birkin_g3_turn_toward_yaw(void *arg0, s32 arg1) {
    s16 temp_a3;
    s32 var_a2;
    s16 var_t0;
    s32 var_v0;
    u16 temp_t1;
    s32 cur;
    s32 step;

    temp_t1 = (*(u16 *)((s8 *)(arg0) + (0x66)));
    temp_a3 = (*(u16 *)((s8 *)(arg0) + (0x2B6))) - (temp_t1 & 0xFFF);
    var_t0 = temp_a3;
    var_a2 = temp_a3;
    if (temp_a3 < 0) {
        var_a2 = -temp_a3;
    }
    step = (s16)arg1;
    if (var_a2 >= step) {
        var_v0 = temp_a3;
        if (var_v0 < 0) {
            var_v0 = -var_v0;
        }
        if (var_v0 >= 0x800) {
            var_t0 = -temp_a3;
        }
        cur = (s16)temp_t1;
        if (var_t0 > 0) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = cur + step;
        } else {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = cur - step;
        }
        return 0;
    }
    return 1;
}

#define ABS(x) ((x) < 0 ? -(x) : (x))
void birkin_g3_death_sequence(BirkinG3Actor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();
    extern s32 blk_path_find_zone_at_pos();

    extern s32 actor_apply_local_vel_xz(void *, s32);
    extern void actor_apply_local_vel_yz(void *, s32, s32);
    extern u32 actor_rand_u8(void);
    extern s32 actor_trigger_anim_sfx(void *);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern void (*k_birkin_g3_hit_fx_weapon_tbl[])(BirkinG3Actor *, s32, s32);

    switch (arg0->state.b.step) {
    case BIRKIN_G3_DEATH_INIT: {
        s32 idx;
        u16 val;
        arg0->state.b.step = 1;
        arg0->anim.word = 0x04000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        idx = blk_path_find_zone_at_pos(arg0->pos_x_lo, arg0->pos_z_lo);
        val = k_birkin_g3_zone_turn_yaw_tbl[idx & 0xFF];
        arg0->timer = 0x2D;
        arg0->loop_cnt.u = 2;
        arg0->turn_val.u = val;
        arg0->side_flag = (val & 0x3FF) != 0;
        k_birkin_g3_hit_fx_weapon_tbl[(s32)arg0->state.h.sub_u - 1](arg0, arg1, arg2);
        arg0->fall_phase = 0;
        sndmgr_queue_actor_sfx(0xA, arg0);
        arg0->render_flags |= 1;
        break;
    }
    case BIRKIN_G3_DEATH_STAGGER:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->state.b.step = 2;
            arg0->anim.word = 0x02000F00;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
            arg0->flags |= 4;
        } else {
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    case BIRKIN_G3_DEATH_WALK_EDGE: {
        s32 diff, ad;
        birkin_g3_turn_toward_yaw(arg0, 0x10);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        diff = arg0->turn_val.s - (arg0->yaw & 0xFFF);
        if ((arg0->col_flags & 1) && (({ if (diff < 0) { if (((u32)diff << 1) & 1U) { s32 t0 = arg0->state.word; s32 t1 = arg0->header_08; s32 t2 = arg0->header_0C; s32 t3 = arg0->header_10; arg0->anim.word = diff + (t0 ^ t1) + (t2 ^ t3); } ad = -diff; } else { ad = diff; } ad; }) < 0x400)) {
            arg0->state.b.step = 3;
            arg0->anim.word = 0x11000F00;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
            sndmgr_queue_actor_sfx(0xC, arg0);
        } else {
            actor_trigger_anim_sfx(arg0);
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    }
    case BIRKIN_G3_DEATH_ALIGN_EDGE:
        birkin_g3_turn_toward_yaw(arg0, 0x18);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if (*arg0->anim_flags_ptr & 0x10000) {
            arg0->state.b.step = 4;
            arg0->anim.word = 0x12000F00;
        }
        break;
    case BIRKIN_G3_DEATH_THRASH:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->anim.b.blend = 0xF;
        }
        if (*arg0->anim_flags_ptr & 0x10000) {
            if (--arg0->loop_cnt.s == 0) {
                arg0->state.b.step = 5;
                arg0->anim.word = 0x13000F00;
                arg0->flags |= 0x4A;
            }
        }
        break;
    case BIRKIN_G3_DEATH_LEAP_START:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*arg0->anim_flags_ptr & 0x10000) {
            arg0->state.b.step = 6;
            arg0->vel_z = 0xDC;
            arg0->vel_y = -0x3E8;
            arg0->loop_cnt.u = 0;
            arg0->fall_phase = 1;
            arg0->flags |= 0x400;
        }
        break;
    case BIRKIN_G3_DEATH_FALL_LEDGE: {
        s32 lim;
        if (arg0->loop_cnt.s == 0) {
            if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
                arg0->loop_cnt.u = 1;
            }
        }
        actor_apply_local_vel_yz(arg0, 0, 0);
        arg0->vel_y += 0xA0;
        lim = (arg0->side_flag != 0) ? -0x5DC : -0x640;
        if (arg0->vel_y > 0 && lim < arg0->pos_y) {
            arg0->state.b.step = 7;
            arg0->pos_y = lim;
            arg0->anim.word = 0x0F000100;
            sndmgr_queue_actor_sfx((arg0->side_flag != 0) ? 9 : 8, arg0);
        }
        break;
    }
    case BIRKIN_G3_DEATH_LAND_LEDGE:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x800) != 0) {
            arg0->state.b.step = 8;
            arg0->vel_y = -0x384;
            arg0->anim.word = 0x14000300;
            sndmgr_queue_actor_sfx(6, arg0);
            actor_set_defeated_flag(arg0);
        }
        break;
    case BIRKIN_G3_DEATH_JUMP_OFF:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        actor_apply_local_vel_yz(arg0, 0, 0);
        arg0->vel_y += 0xA0;
        if (arg0->vel_y >= 0) {
            arg0->state.b.step = 9;
            sndmgr_queue_actor_sfx(0xE, arg0);
        }
        break;
    case BIRKIN_G3_DEATH_DESCENT_ANIM:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->state.b.step = 0xA;
        }
        break;
    case BIRKIN_G3_DEATH_DROP_ABYSS:
        arg0->pos_y -= 0xB4;
        if (arg0->pos_y < -0x32C8) {
            arg0->state.b.step = 0xB;
        }
        break;
    case BIRKIN_G3_DEATH_DONE:
        arg0->state.b.step = 0xC;
        break;
    }
    if (arg0->state.b.step < 0xCU) {
        if (arg0->fall_phase == 0) {
            if ((0x8000 >> (actor_rand_u8() & 0xF)) & 1) {
                birkin_g3_spawn_part_fx(arg0, k_birkin_g3_hit_zone_part_tbl[arg0->hit_zone % 3U], 0);
            }
        } else if (arg0->pos_y >= -0x270F && ((0x17E4 >> (actor_rand_u8() & 0xF)) & 1)) {
            birkin_g3_spawn_part_fx(arg0, 1, 9);
            if ((0x17E4 >> (actor_rand_u8() & 0xF)) & 1) {
                birkin_g3_spawn_part_fx(arg0, 2, 9);
            }
        }
    }
    birkin_g3_update_screen_shake(arg0);
}

void birkin_g3_event_dispatch(void *arg0) {
    ((s32 (*)()) (&k_birkin_g3_event_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void birkin_g3_event_perch_wait(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s8 *)((s8 *)(arg0) + (0x2C4))) = 1;
        (*(s8 *)((s8 *)(arg0) + (0x2C5))) = 1;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x10130F00;
        (*(s16 *)((s8 *)(arg0) + (0x272))) = 0;
        (*(s32 *)(arg0)) |= 0x400;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
    }
    if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 1) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 1;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void birkin_g3_event_drop_in(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    s16 temp_v1_2;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case BIRKIN_G3_EVT_DROP_INIT:
        *(s16 *)((u8 *)arg0 + 0x1E2) = 0x2EE;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0;
        *(s8 *)((u8 *)arg0 + 0x207) = 0;
        *(s32 *)arg0 &= ~0x400;
    case BIRKIN_G3_EVT_DROP_FALL:
        actor_apply_local_vel_yz(arg0, 0, 0);
        if ((*(s32 *)((u8 *)arg0 + 0x2C) + 0x3B6) >= *(s16 *)((u8 *)arg0 + 0x25E) && *(s8 *)((u8 *)arg0 + 0x207) == 0) {
            sndmgr_queue_actor_sfx(8, arg0);
            *(s8 *)((u8 *)arg0 + 0x207) = 1;
            *(s8 *)((u8 *)arg0 + 0x2CF) = 0x1D;
            *(s8 *)((u8 *)arg0 + 0x2CE) = 0xA;
        }
        temp_v1_2 = *(s16 *)((u8 *)arg0 + 0x25E);
        if ((*(s32 *)((u8 *)arg0 + 0x2C) + 0xC8) >= temp_v1_2) {
            *(u8 *)((u8 *)arg0 + 6) = 2;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0x0E000000;
            *(s32 *)((u8 *)arg0 + 0x2C) = temp_v1_2;
            skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        }
        break;
    case BIRKIN_G3_EVT_DROP_LAND:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            *(u8 *)((u8 *)arg0 + 6) = 3;
            *(s32 *)((u8 *)arg0 + 0x1E8) = 0xF00;
        }
        break;
    case BIRKIN_G3_EVT_DROP_WAIT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*(s16 *)((u8 *)arg0 + 0x270) == 2) {
            *(s8 *)((u8 *)arg0 + 5) = 2;
            *(u16 *)((u8 *)arg0 + 6) = 0;
        }
        break;
    }
    birkin_g3_update_screen_shake(arg0);
}

void birkin_g3_event_slash(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_extract_anim_root_delta();

    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_trigger_anim_sfx();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern s16 k_birkin_g3_claw_hit_part_tbl;

    s32 temp_s1;
    s32 a1;
    if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x07000F00;
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        *(s8 *)((s8 *)arg0 + 0x207) = 0;
        return;
    }
    actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
    if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
        *(s8 *)((s8 *)arg0 + 5) = 3;
        *(s16 *)((s8 *)arg0 + 6) = 0;
    }
    actor_apply_local_vel_xz(arg0, 0);
    actor_trigger_anim_sfx(arg0);
    if ((**(s32 **)((s8 *)arg0 + 0x214) & 0x10000) && (*(u8 *)((s8 *)arg0 + 7) == 0)) {
        *(u8 *)((s8 *)arg0 + 7) = 1;
        sndmgr_queue_actor_sfx(3, arg0);
        *(s8 *)((s8 *)arg0 + 0x207) = 0xF;
    }
    temp_s1 = k_birkin_g3_claw_hit_part_tbl;
    a1 = temp_s1 + 1;
    if (*(s8 *)((s8 *)arg0 + 0x207) != 0) {
        birkin_g3_spawn_part_fx(arg0, a1 & 0xFF, 1);
        birkin_g3_spawn_part_fx(arg0, (temp_s1 + 3) & 0xFF, 1);
        *(s8 *)((s8 *)arg0 + 0x207) -= 1;
    }
    birkin_g3_update_screen_shake(arg0);
}

void birkin_g3_event_leap_away(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_yz();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case BIRKIN_G3_EVT_LEAP_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = -0x2EE;
        
    case BIRKIN_G3_EVT_LEAP_WAIT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if ((*(s16 *)((s8 *)(arg0) + (0x270))) == 3) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x0D000F00;
        }
        break;
    case BIRKIN_G3_EVT_LEAP_TAKEOFF:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (*(*(s32 **)((s8 *)(arg0) + (0x214))) & 0x10000) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
            (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
            (*(s8 *)((s8 *)(arg0) + (0x2BD))) = 1;
            sndmgr_queue_actor_sfx(6, arg0);
        }
        break;
    case BIRKIN_G3_EVT_LEAP_ASCEND:
        actor_apply_local_vel_yz(arg0, 0, 0);
        if (((*(s8 *)((s8 *)(arg0) + (0x207))) == 0) && (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0)) {
            (*(s8 *)((s8 *)(arg0) + (0x207))) = 1;
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 0x400);
        }
        if ((*(s32 *)((s8 *)(arg0) + (0x2C))) < -0x2328) {
            (*(s8 *)((s8 *)(arg0) + (5))) = 4;
            (*(u16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
    birkin_g3_update_screen_shake(arg0);
}

void birkin_g3_event_idle_end(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    (*(s16 *)((s8 *)(arg0) + (0x272))) = 1;
}

void birkin_g3_player_hit_dispatch(void *arg0, s32 arg1, s32 arg2) {
    k_birkin_g3_pl_hit_state_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg2, arg1);
}

void birkin_g3_player_hit_knockback(BirkinG3KnockbackWork *arg0) {
    extern void actor_apply_local_vel_xz(BirkinG3KnockbackWork *, s32);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(BirkinG3KnockbackWork *, s32, s32, s32);

    s32 s2 = arg0->anim_bank_a;
    s32 s1 = arg0->anim_bank_b;
    s32 a0;

    switch (((u8 *)arg0)[6]) {
    case BIRKIN_G3_PLHIT_INIT:
        ((u8 *)arg0)[6] = 1;
        arg0->vel_x = 600;
        a0 = ((u8 *)arg0)[5];
        arg0->vel_z = 0;
        arg0->vel_y = 0;
        arg0->shadow_flags |= 1;
        arg0->anim_state = ((a0 + 3) << 24) + 0xF00;
        if (a0 == 0) {
            arg0->timer_a = 0x800;
        } else {
            arg0->timer_a = 0;
        }
        sndmgr_queue_sfx_3d((((a0 & 1) + 1) << 16) | 0x04000001, &arg0->pos_x);
    case BIRKIN_G3_PLHIT_SLIDE:
        if (skelanim_step_euler_keyframe(arg0, s2, s1, 0x100) != 0) {
            arg0->state = 0x01000000;
            arg0->shadow_flags &= ~1;
            arg0->damage_cnt &= ~0x80;
        }
        actor_apply_local_vel_xz(arg0, arg0->timer_a - arg0->rot_y);
        arg0->vel_x -= 90;
        if (arg0->vel_x < 0) {
            arg0->vel_x = 0;
        }
        break;
    }
}

void birkin_g3_player_hit_pinned(void *arg0) {
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_a1;
    s32 temp_a2;
    s32 temp_v1;
    void *temp_a0;
    u8 *temp_v1_2;

    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x1A4)));
    temp_a2 = (*(s32 *)((s8 *)(arg0) + (0x218)));
    if ((*(u8 *)((s8 *)(arg0) + (6))) != 0) {
        if (skelanim_step_euler_keyframe(arg0, temp_a1, temp_a2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xFE;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) &= 0x7F;
            return;
        }
    } else {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 1;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = ((((*(u8 *)((s8 *)(arg0) + (5))) + 1) << 0x18) + 0xF00);
        skelanim_step_euler_keyframe(arg0, temp_a1, temp_a2, 0x100);
        sndmgr_queue_sfx_3d((((*(s16 *)((s8 *)(arg0) + (0x1F4))) + 1) << 0x10) | 0x04000001, (u8 *)arg0 + 0x28);
    }
    temp_a0 = (*(void **)((s8 *)(arg0) + (0x250)));
    temp_v1 = ((u32) *(*(u32 **)((s8 *)(temp_a0) + (0x214))) >> 0x14) & 0xF;
    if (temp_v1 != 0) {
        BirkinG3BodyPart *part = &(*(BirkinG3BodyPart **)((s8 *)(temp_a0) + (0x234)))[k_birkin_g3_pinned_part_tbl[temp_v1 - 1]];
        (*(s32 *)((s8 *)(arg0) + (0x28))) = part->pos_x.w;
        (*(s32 *)((s8 *)(arg0) + (0x30))) = part->pos_z.w;
    }
}

void birkin_g3_player_dead_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();

    extern s32 skelanim_step_euler_keyframe();

    BirkinG3GrappleOwner *p250;
    u32 i;
    BirkinG3BodyPart *parts;
    BirkinG3BodyPart *part;
    p250 = *(BirkinG3GrappleOwner **)((s8 *)arg0 + 0x250);
    switch (*(u8 *)((s8 *)arg0 + 5)) {
    case BIRKIN_G3_PLDEAD_INIT:
        *(u8 *)((s8 *)arg0 + 5) = 1;
        *(s16 *)((s8 *)arg0 + 0x1F2) = -1;
        *(u8 *)((s8 *)arg0 + 0x25C) |= 1;
        *(s32 *)((s8 *)arg0 + 0x1E8) = ((p250->anim_frame - 1) << 0x10) + 0x06000F00;
        pad_rumble_add_small(8, 0);
        pad_rumble_add_large(0x14, 0xFA, 4);
        pad_rumble_add_ramp(0x23, 0xFA, 0x3C, 0x18);
        pad_rumble_add_small(3, 0x1E);
        pad_rumble_add_small(2, 0x28);
        pad_rumble_add_small(3, 0x3C);
        pad_rumble_add_large(8, 0xFA, 0x3C);
        pad_rumble_add_large(0x23, 0x50, 0x44);
        pad_rumble_add_small(2, 0x44);
        pad_rumble_add_small(2, 0x4B);
        pad_rumble_add_small(3, 0x50);
        pad_rumble_add_small(3, 0x64);
        pad_rumble_add_large(6, 0xFA, 0x64);
        pad_rumble_add_small(2, 0x6A);
        pad_rumble_add_large(8, 0xFA, 0x6E);
        pad_rumble_add_ramp(0x3C, 0xFA, 0, 0x76);
    case BIRKIN_G3_PLDEAD_PLAY:
        *(u16 *)((s8 *)arg0 + 0x66) += 0x800;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        *(u16 *)((s8 *)arg0 + 0x66) -= 0x800;
        *(u8 *)((s8 *)arg0 + 5) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    }
    if (**(s32 **)((s8 *)arg0 + 0x214) & 0x10000) {
        birkin_g3_spawn_part_fx(arg0, 8, 0);
        parts = *(BirkinG3BodyPart **)((s8 *)arg0 + 0x234);
        parts[8].flags &= ~1;
        if (*(u8 *)((s8 *)arg0 + 8) & 1) {
            for (i = 15; i < 19U; i++) {
                part = &(*(BirkinG3BodyPart **)((s8 *)arg0 + 0x234))[i];
                part->flags &= ~1;
            }
        }
        part = *(BirkinG3BodyPart **)((s8 *)arg0 + 0x234);
        part->gib_param = 0x40;
        part->gib_tint = 0x101020;
        part->flags |= 0x80;
        {
            BirkinG3BodyPart *p1 = *(BirkinG3BodyPart **)((s8 *)arg0 + 0x234);
            part = &p1[9];
            p1[9].flags |= 0x80;
            part->gib_param = 0x40;
            part->gib_tint = 0x101020;
        }
        {
            BirkinG3BodyPart *p2 = *(BirkinG3BodyPart **)((s8 *)arg0 + 0x234);
            part = &p2[13];
            p2[13].flags |= 0x80;
            part->gib_param = 0x40;
            part->gib_tint = 0x101020;
        }
    }
}

void birkin_g3_corpse_noop(void) {

}

void birkin_g3_eye_dispatch(s32 arg0, void *arg1) {
    k_birkin_g3_eye_state_tbl[(*(u8 *)((s8 *)(arg1) + (0x10)))](arg0, arg1);
}

void birkin_g3_eye_track_player(s32 arg0, void *arg1) {
    extern s32 actor_calc_turn_step_xz();

    extern s32 actor_rand_u8();
    extern BirkinG3EyeTrackGameState g_game_state;

    switch (*(u8 *)((u8 *)arg1 + 0x11)) {
    case BIRKIN_G3_EYE_TRACK_INIT:
        *(u8 *)((u8 *)arg1 + 0x11) = 1;
        g_birkin_g3_eye_uv_target_x = -7;
    case BIRKIN_G3_EYE_TRACK_RIGHT:
        if (birkin_g3_eye_add_x(actor_rand_u8() & 3) > 0) {
            *(u8 *)((u8 *)arg1 + 0x11) = 2;
        }
        break;
    case BIRKIN_G3_EYE_TRACK_LEFT:
        if (birkin_g3_eye_add_x((s16)(-(actor_rand_u8() & 3))) < 0) {
            *(u8 *)((u8 *)arg1 + 0x11) = 3;
            *(u8 *)((u8 *)arg1 + 0x12) = (actor_rand_u8() & 3) * 0x1E + 1;
        }
        break;
    case BIRKIN_G3_EYE_TRACK_HOLD:
        if (--(*(u8 *)((u8 *)arg1 + 0x12)) == 0) {
            *(u8 *)((u8 *)arg1 + 0x11) = 1;
        }
        break;
    }
    if (actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 1) > 0) {
        birkin_g3_eye_add_y(2);
    } else {
        birkin_g3_eye_add_y(-2);
    }
}

void birkin_g3_eye_twitch_random(s32 arg0, s32 arg1) {
    extern s32 actor_rand_u8();

    s16 temp_s1;
    s32 r;
    s32 temp_s0;

    if ((*(u8 *)((s8 *)(arg1) + (0x12))) == 0) {
        temp_s1 = (actor_rand_u8() & 7) - 3;
        r = actor_rand_u8() & 3;
        if ((((u32)r << 1) & 1U) != 0) {
            r = r + 1;
        }
        r &= 0xFF;
        temp_s0 = r;
        if (temp_s0 & 1) {
            birkin_g3_eye_add_x(temp_s1);
        }
        if (temp_s0 & 2) {
            birkin_g3_eye_add_y(temp_s1);
        }
        (*(u8 *)((s8 *)(arg1) + (0x12))) = (*(u8 *)((s8 *)(arg1) + (0x11))) * (actor_rand_u8() & 7);
    } else {
        (*(u8 *)((s8 *)(arg1) + (0x12))) -= 1;
    }
}

s32 birkin_g3_eye_blink_lid(s32 arg0, s32 arg1) {
    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v1;
    void *temp_a1;

    temp_v1 = (*(u8 *)((s8 *)(arg1) + (0x11)));
    switch (temp_v1) {                              
    case BIRKIN_G3_EYE_BLINK_INIT:
        (*(u8 *)((s8 *)(arg1) + (0x11))) = 1U;
        (*(u8 *)((s8 *)(arg1) + (0x12))) = 0U;
        
    case BIRKIN_G3_EYE_BLINK_CLOSE:
        temp_v0 = (*(u8 *)((s8 *)(arg1) + (0x12))) + 1;
        (*(u8 *)((s8 *)(arg1) + (0x12))) = temp_v0;
        if ((u32) temp_v0 >= 9U) {
            (*(u8 *)((s8 *)(arg1) + (0x11))) = 2U;
            (*(u8 *)((s8 *)(arg1) + (0x12))) = 8U;
        }
        break;
    case BIRKIN_G3_EYE_BLINK_OPEN:
        temp_v0_2 = (*(u8 *)((s8 *)(arg1) + (0x12))) - 1;
        (*(u8 *)((s8 *)(arg1) + (0x12))) = temp_v0_2;
        if (!temp_v0_2) {
            (*(s8 *)((s8 *)(arg1) + (0x10))) = 0;
            (*(u8 *)((s8 *)(arg1) + (0x11))) = 0U;
            (*(u8 *)((s8 *)(arg1) + (0x12))) = 0U;
        }
        break;
    }
    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x1028;
    (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0xC))) = (s16) ((*(u8 *)((s8 *)(arg1) + (0x12))) << 9);
    return morph_anim_eval_part_and_bones(arg0, (s32) temp_a1);
}

s32 birkin_g3_eye_add_x(s32 arg0) {
    g_birkin_g3_eye_uv_target_x += arg0;
    if (g_birkin_g3_eye_uv_target_x > 8) {
        g_birkin_g3_eye_uv_target_x = 8;
        return 1;
    }
    if (g_birkin_g3_eye_uv_target_x < -8) {
        g_birkin_g3_eye_uv_target_x = -8;
        return -1;
    }
    return 0;
}

s32 birkin_g3_eye_add_y(s32 arg0) {
    s8 temp_v0;

    temp_v0 = (u8) g_birkin_g3_eye_uv_target_y + arg0;
    g_birkin_g3_eye_uv_target_y = temp_v0;
    if (temp_v0 >= 9) {
        g_birkin_g3_eye_uv_target_y = 8;
        return 1;
    }
    if (temp_v0 < -8) {
        g_birkin_g3_eye_uv_target_y = -8;
        return -1;
    }
    return 0;
}

void birkin_g3_update_chest_morph(void *arg0, void *arg1) {
    u16 temp_v0;
    u16 temp_v0_2;
    u8 temp_v1;
    void *temp_a1;

    if ((*(u8 *)((s8 *)(arg1) + (0x15))) == 0) {
        temp_v1 = (*(u8 *)((s8 *)(arg1) + (0x14)));
        switch (temp_v1) {                          
        case BIRKIN_G3_CHEST_INIT:
            (*(u8 *)((s8 *)(arg1) + (0x14))) = 1U;
            (*(u16 *)((s8 *)(arg1) + (0x16))) = 0U;
            break;
        case BIRKIN_G3_CHEST_INFLATE:
            temp_v0 = (*(u16 *)((s8 *)(arg1) + (0x16))) + 0x200;
            (*(u16 *)((s8 *)(arg1) + (0x16))) = temp_v0;
            if ((s16) temp_v0 >= 0x2801) {
                (*(u16 *)((s8 *)(arg1) + (0x16))) = 0x2800U;
                (*(u8 *)((s8 *)(arg1) + (0x14))) = 2U;
            }
            break;
        case BIRKIN_G3_CHEST_DEFLATE:
            temp_v0_2 = (*(u16 *)((s8 *)(arg1) + (0x16))) - 0x800;
            (*(u16 *)((s8 *)(arg1) + (0x16))) = temp_v0_2;
            if ((s16) temp_v0_2 < 0) {
                (*(u16 *)((s8 *)(arg1) + (0x16))) = 0U;
                (*(u8 *)((s8 *)(arg1) + (0x14))) = 1U;
            }
            break;
        }
        temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x2F0;
        if ((s16) (*(u16 *)((s8 *)(arg1) + (0x16))) < 0x1000) {
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x10))) = 0;
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x14))) = (s16) (0x1000 - (*(u16 *)((s8 *)(arg1) + (0x16))));
        } else {
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x10))) = (s16) ((*(u16 *)((s8 *)(arg1) + (0x16))) - 0x1000);
            (*(s16 *)((s8 *)((*(s32 **)((s8 *)(temp_a1) + (0x120)))) + (0x14))) = 0;
        }
        morph_anim_eval_part_and_bones(arg0, temp_a1, arg0);
    }
}

void birkin_g3_spawn_part_fx(void *arg0, s32 arg1, u8 arg2) {
    extern s32 actor_atan2_xz();
    extern s32 esp_spawn_basic();
    extern BirkinG3PartFxPlayer g_player_actor;
    extern BirkinG3PartFxEntry k_birkin_g3_esp_def_tbl[];

    SVECTOR sv;
    s32 temp_a1;
    u32 temp_v1;
    u32 hi;
    BirkinG3BodyPart *part;
    BirkinG3PartFxEntry *temp_s2;

    temp_s2 = &k_birkin_g3_esp_def_tbl[arg2];
    temp_a1 = (s16) actor_atan2_xz((*(s16 *)((s8 *)(arg0) + (0x2A))), (*(s16 *)((s8 *)(arg0) + (0x32))), g_player_actor.pos_x_lo, g_player_actor.pos_z_lo);
    part = &(*(BirkinG3BodyPart **)((s8 *)(arg0) + (0x234)))[arg1 & 0xFF];
    temp_v1 = temp_s2->b0;
    hi = temp_v1 & 0x7F;
    if (!(temp_v1 & 0x80)) {
        sv.vx = part->pos_x.s.lo;
        sv.vy = part->pos_y.s.lo;
        sv.vz = part->pos_z.s.lo;
        esp_spawn_basic((hi << 0x18) | ((temp_s2->b1 + temp_s2->h2) << 0x10) | temp_s2->h4, temp_a1, &k_gte_identity_mtx, &sv);
    } else {
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0x12C;
        esp_spawn_basic((hi << 0x18) | ((temp_s2->b1 + temp_s2->h2) << 0x10) | temp_s2->h4, temp_a1, part->mtx, &sv);
    }
}

void birkin_g3_spawn_part_fx_offset(BirkinG3PartFxOffsetWork *arg0, u8 arg1, u8 arg2, SVECTOR *arg3) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern BirkinG3PartFxOffsetWork g_player_actor;
    extern BirkinG3PartFxOffsetEntry k_birkin_g3_esp_def_tbl[];

    SVECTOR sv;
    BirkinG3PartFxOffsetEntry *e;
    s32 ang;
    BirkinG3PartFxOffsetPart *p;
    u8 fx_flags;
    s32 id;

    e = &k_birkin_g3_esp_def_tbl[arg2];
    ang = (s16)actor_atan2_xz(arg0->x, arg0->z, g_player_actor.x, g_player_actor.z);
    p = &arg0->parts[arg1];
    fx_flags = e->a;
    id = fx_flags & 0x7F;
    if (!(fx_flags & 0x80)) {
        sv.vx = p->world_x_lo + arg3->vx;
        sv.vy = p->world_y_lo + arg3->vy;
        sv.vz = p->world_z_lo + arg3->vz;
        esp_spawn_basic((id << 24) | ((e->b + e->c) << 16) | e->d, ang, &k_gte_identity_mtx, &sv);
    } else {
        esp_spawn_basic((id << 24) | ((e->b + e->c) << 16) | e->d, ang, p->world_mtx, arg3);
    }
}

void birkin_g3_set_player_damage(s32 arg0) {
    extern BirkinG3PlayerStateWork g_player_actor;

    BirkinG3PlayerStateWork *p = &g_player_actor;
    p->routine = 2;
    p->sub = (s8)(arg0 + 2);
    p->phase = 0;
    p->step = 0;
}

void birkin_g3_set_player_special_hit(BirkinG3SpecialSourceWork *arg0, s32 arg1, s32 arg2) {
    extern BirkinG3PlayerSpecialWork g_player_actor;

    s32 x;
    g_player_actor.target_actor = arg0;
    x = arg0->grapple_anim_a;
    g_player_actor.state = 0x05000000;
    g_player_actor.grapple_anim_a = x;
    g_player_actor.grapple_anim_b = arg0->grapple_anim_b;
    ((u8 *)&g_player_actor)[5] = arg1 + arg2;
}

void birkin_g3_set_player_dead(void) {
    extern BirkinG3PlayerStateWork g_player_actor;

    BirkinG3PlayerStateWork *p = &g_player_actor;
    p->routine = 3;
    p->sub = 0;
    p->phase = 0;
    p->step = 0;
}

s32 birkin_g3_check_claw_hit(BirkinG3ClawHitWork *arg0, s32 arg1) {
    extern BirkinG3ClawHitWork g_player_actor;
    extern s16 k_birkin_g3_claw_hit_part_tbl[];

    BirkinG3ClawHitWork *pl;
    BirkinG3ClawHitPart *p;
    s32 idx;
    s32 dy;

    pl = &g_player_actor;
    idx = arg1 * 2;
    p = &arg0->parts[k_birkin_g3_claw_hit_part_tbl[idx]];
    if (!(pl->damage_cnt & 0x80) && pl->life >= 0) {
        if (actor_within_xz_dist(&pl->pos_x, &p->world_x, k_birkin_g3_claw_hit_part_tbl[idx + 1])) {
            dy = arg0->pos_y - p->world_y;
            if (dy < 0) {
                dy = -dy;
            }
            if (dy < 3300) {
                return 1;
            }
        }
    }
    return 0;
}

s32 birkin_g3_apply_slash_hit(void *arg0, s32 arg1) {
    extern s32 actor_atan2_xz();

    extern s32 actor_same_facing_hemi();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pl_apply_damage();
    extern BirkinG3SlashHitWork g_player_actor;

    void *temp_v0;

    if (birkin_g3_check_claw_hit(arg0, arg1) != 0) {
        if (pl_apply_damage(0x14, 0) != 2) {
            temp_v0 = (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x468;
            g_player_actor.timer_a = actor_atan2_xz((*(s16 *)((s8 *)(temp_v0) + (0x4E))), (*(s16 *)((s8 *)(temp_v0) + (0x56))), g_player_actor.pos_x_lo, g_player_actor.pos_z_lo);
            if ((*(u8 *)((s8 *)(arg0) + (0x2BD))) == 0) {
                birkin_g3_set_player_special_hit(arg0, 0, actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF);
            } else {
                birkin_g3_set_player_damage(actor_same_facing_hemi(arg0, &g_player_actor) & 0xFF);
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_large(8, 0xFA, 4);
            return 1;
        }
        birkin_g3_set_player_dead();
        return -1;
    }
    return 0;
}

s32 birkin_g3_apply_combo_hit(void *arg0, s32 arg1) {
    extern s32 actor_same_facing_hemi(void *, BirkinG3ComboHitPlayer *);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern s32 pl_apply_damage(s32, s32);
    extern BirkinG3ComboHitPlayer g_player_actor;

    if (birkin_g3_check_claw_hit(arg0, arg1) != 0) {
        if (pl_apply_damage((arg1 & 2) ? 0xA : 0x14, 0) != 2) {
            BirkinG3ComboHitPlayer *p = &g_player_actor;
            if (arg1 != 0) {
                birkin_g3_set_player_special_hit(arg0, 2, actor_same_facing_hemi(arg0, p) & 0xFF);
            } else {
                birkin_g3_set_player_damage((actor_same_facing_hemi(arg0, p) + 2) & 0xFF);
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_large(8, 0xFA, 4);
            p->timer_a = arg1 & 1;
            return 1;
        }
        birkin_g3_set_player_dead();
        return -1;
    }
    return 0;
}

s32 birkin_g3_check_part_wall(void *arg0, s32 arg1, s32 arg2) {
    return sca_check_actor_collision((*(s32 *)((s8 *)(arg0) + (0x234))) + (arg1 * 0x178) + 0x4C, arg2, 1 << (*(u8 *)((s8 *)(arg0) + (0x1A2))), 0x400);
}

void birkin_g3_update_eye_uv(s32 arg0, s32 arg1) {
    extern s16 g_birkin_g3_eye_uv_acc_x;
    extern s16 g_birkin_g3_eye_uv_acc_y;

    s16 tmp1 = g_birkin_g3_eye_uv_acc_x;
    s16 tmp2 = g_birkin_g3_eye_uv_acc_y;
    BirkinG3EyeUvPolyIds a3 = k_birkin_g3_eye_uv_poly_ids;
    BirkinG3EyePolyIds a15 = k_birkin_g3_eye_poly_ids;
    s32 v;

    if (g_birkin_g3_eye_uv_x > g_birkin_g3_eye_uv_target_x) {
        g_birkin_g3_eye_uv_acc_x = -1;
    }
    if (g_birkin_g3_eye_uv_x < g_birkin_g3_eye_uv_target_x) {
        g_birkin_g3_eye_uv_acc_x = 1;
    }
    if (g_birkin_g3_eye_uv_y > g_birkin_g3_eye_uv_target_y) {
        g_birkin_g3_eye_uv_acc_y = -1;
    }
    if (g_birkin_g3_eye_uv_y < g_birkin_g3_eye_uv_target_y) {
        g_birkin_g3_eye_uv_acc_y = 1;
    }
    if (-g_birkin_g3_eye_uv_acc_x == tmp1) {
        g_birkin_g3_eye_uv_vel_x = (g_birkin_g3_eye_uv_vel_x * 2) / 3;
    }
    if (-g_birkin_g3_eye_uv_acc_y == tmp2) {
        g_birkin_g3_eye_uv_vel_y = (g_birkin_g3_eye_uv_vel_y * 2) / 3;
    }
    if (g_birkin_g3_eye_uv_x == g_birkin_g3_eye_uv_target_x) {
        v = g_birkin_g3_eye_uv_vel_x;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_birkin_g3_eye_uv_x = g_birkin_g3_eye_uv_target_x;
            g_birkin_g3_eye_uv_acc_x = 0;
            g_birkin_g3_eye_uv_vel_x = 0;
        }
    }
    if (g_birkin_g3_eye_uv_y == g_birkin_g3_eye_uv_target_y) {
        v = g_birkin_g3_eye_uv_vel_y;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            g_birkin_g3_eye_uv_y = g_birkin_g3_eye_uv_target_y;
            g_birkin_g3_eye_uv_acc_y = 0;
            g_birkin_g3_eye_uv_vel_y = 0;
        }
    }
    tmp1 = g_birkin_g3_eye_uv_x;
    tmp2 = g_birkin_g3_eye_uv_y;
    g_birkin_g3_eye_uv_vel_x += g_birkin_g3_eye_uv_acc_x;
    g_birkin_g3_eye_uv_vel_y += g_birkin_g3_eye_uv_acc_y;
    g_birkin_g3_eye_uv_x += (s8)g_birkin_g3_eye_uv_vel_x;
    g_birkin_g3_eye_uv_y += (s8)g_birkin_g3_eye_uv_vel_y;
    if (g_birkin_g3_eye_uv_x >= 9) {
        g_birkin_g3_eye_uv_x = 8;
    }
    if (g_birkin_g3_eye_uv_x < -8) {
        g_birkin_g3_eye_uv_x = -8;
    }
    if (g_birkin_g3_eye_uv_y >= 9) {
        g_birkin_g3_eye_uv_y = 8;
    }
    if (g_birkin_g3_eye_uv_y < -8) {
        g_birkin_g3_eye_uv_y = -8;
    }
    {
        s16 dx = g_birkin_g3_eye_uv_x - tmp1;
        s16 dy = g_birkin_g3_eye_uv_y - tmp2;
        actor_scroll_part_tex_uv(arg1, dy, dx, g_em_eyeball_tex_slot);
    }
}

s32 birkin_g3_set_part_morph(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_a1;

    temp_a1 = (*(s32 *)((s8 *)(arg0) + (0x234))) + (arg1 * 0x178);
    (*(s16 *)((s8 *)(((arg2 * 4) + (*(s32 *)((s8 *)(temp_a1) + (0x120))))) + (0xC))) = (s16) arg3;
    return morph_anim_eval_part_and_bones(arg0, (s32) temp_a1);
}

void birkin_g3_update_screen_shake(s32 arg0) {
    extern BirkinG3ShakeGameState g_game_state;

    u8 temp_v0;
    void *temp_a1;

    temp_a1 = (u8 *)arg0 + 0x2B4;
    if ((*(u8 *)((s8 *)(temp_a1) + (0x1A))) != 0) {
        g_game_state.sys_flags_a |= (0x80000000U >> (*(u8 *)((s8 *)(temp_a1) + (0x1B))));
        temp_v0 = (*(u8 *)((s8 *)(temp_a1) + (0x1A))) - 1;
        (*(u8 *)((s8 *)(temp_a1) + (0x1A))) = temp_v0;
        if (!temp_v0) {
            g_game_state.sys_flags_a &= ~8;
            g_game_state.sys_flags_a &= ~4;
        }
    }
}
