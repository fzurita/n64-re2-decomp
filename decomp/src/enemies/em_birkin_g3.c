/* enemies/em_birkin_g3.c (6 TUs, profile=gcc281_o2_asn64) */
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
    s8 combo_flag;
    u8 fx_burst_timer;
    union {
        u16 u;
        s16 s;
    } turn_val;
    u8 cooldowns[2];
    u8 saved_sub;
    u8 saved_phase;
    u8 saved_step;
    u8 fall_phase;
    u8 pad_0A;
    u8 grab_cooldown;
    s8 turn_trigger_flag;
    u8 stuck_timer;
    s16 flinch_meter;
    u8 eye_mode;
    u8 eye_step;
    u8 eye_timer;
    u8 leap_cooldown;
    u8 chest_state;
    u8 chest_paused;
    u16 chest_phase;
    s8 grapple_flag_a;
    s8 grapple_flag_b;
    u8 shake_timer;
    u8 shake_bit;
    u8 hit_fx_type;
    u8 pad_1D;
    u16 saved_vel_x;
    u16 saved_vel_y;
    u16 saved_vel_z;
    s8 shotgun_blood_flag;
} BirkinG3SubState;
typedef struct {
    s16 weight;
    s16 pad;
} BirkinG3MorphSlot;
typedef struct {
    u8 pad_00[0xC];
    BirkinG3MorphSlot slots[4];
} BirkinG3MorphData;
typedef struct BirkinG3BodyPart BirkinG3BodyPart;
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
    BirkinG3BodyPart *parts;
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
    u8 pad00[0xE];
    s16 flinch_meter;
} BirkinG3InitExtraSub;
typedef union {
    s32 w[12];
    BirkinG3InitExtraSub s;
} BirkinG3InitExtra;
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
    BirkinG3InitExtra extra;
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
struct BirkinG3BodyPart {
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
    u8 pad_64[0xBC];
    BirkinG3MorphData *morph_data;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad_12A[6];
    s32 gib_param;
    s32 gib_tint;
    u8 pad_138[0x40];
};
typedef union {
    u32 w;
    struct {
        u16 hi;
        u16 lo;
    } h;
} BirkinG3AnimFlags;
typedef struct {
    s32 flags;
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
        struct {
            u8 routine;
            u8 sub_u;
            u16 step_half_u;
        } hu;
    } state;
    u8 pad_08[0x20];
    s16 pos_x_hi;
    s16 pos_x_lo;
    s32 pos_y;
    s16 pos_z_hi;
    s16 pos_z_lo;
    u8 pad_34[0x32];
    u16 yaw;
    u8 pad_68[0x13A];
    u8 floor_no;
    u8 pad_1A3[7];
    union {
        s16 s;
        u16 u;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } form_flags;
    u8 pad_1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad_1E6[2];
    s32 anim_state;
    u8 pad_1EC[6];
    s16 life;
    u16 timer;
    u8 pad_1F6[0x10];
    s8 side_flag;
    s8 loop_cnt;
    u8 pad_208[0xA];
    s16 scale_factor;
    BirkinG3AnimFlags *anim_flags_ptr;
    u8 pad_218[0x1C];
    BirkinG3BodyPart *parts;
    u8 pad_238[0x24];
    u8 render_flags;
    u8 pad_25D;
    s16 floor_y;
    s16 target_x;
    s16 target_z;
    u8 pad_264[0xA];
    u8 hit_zone;
    u8 status_flags;
    s16 cutscene_step;
    s16 cutscene_timer;
    u8 pad_274[0x18];
    u32 dist_to_player;
    u8 pad_290[0x24];
    BirkinG3SubState sub;
} BirkinG3Work;
typedef struct {
    u8 pad_00[4];
    union {
        s32 word;
        struct {
            u8 routine;
            u8 sub;
            u8 step;
            u8 sub_step;
        } b;
    } state;
    u8 char_id;
    u8 pad_09[0x1F];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x32];
    u16 yaw;
    u8 pad_68[0x13C];
    s32 anim_bank_a;
    u8 pad_1A8[0x40];
    s32 anim_state;
    u8 pad_1EC[6];
    s16 life;
    s16 timer;
    u8 pad_1F6[0x1E];
    BirkinG3AnimFlags *anim_flags_ptr;
    s32 anim_bank_b;
    u8 pad_21C[0x18];
    BirkinG3BodyPart *parts;
    u8 pad_238[0x18];
    BirkinG3Work *target_actor;
    u8 pad_254[8];
    u8 render_flags;
    u8 pad_25D[0x12];
    u8 status_flags;
} BirkinG3PlayerWork;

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
    u8 pad_00[4];
    s16 coords[4];
} BirkinG3ZoneRect;
typedef struct {
    u8 pad_00[0x38];
    BirkinG3ZoneRect *zones;
} BirkinG3RoomHdr;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x27C];
        BirkinG3RoomHdr *room_hdr;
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
    union {
        s16 h;
        struct {
            u8 phase;
            u8 step;
        } b;
    } phase_step;
    u8 pad08[0x28 - 8];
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
    u8 pad0A[2];
    s8 turn_trigger_flag;
    u8 pad0D;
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
typedef s32 (*BirkinG3StateFn)();
typedef void (*BirkinG3HitFxWeaponFn)(void *, s32, s32);

extern BirkinG3StateFn k_birkin_g3_ai_state_tbl[];
extern BirkinG3StateFn k_birkin_g3_mutate_state_tbl[];
extern u8 k_birkin_g3_mutate_morph_parts[];
extern u16 k_birkin_g3_zone_turn_yaw_tbl[];
extern void (*k_birkin_g3_claw_slash_tbl[])();
extern BirkinG3StateFn k_birkin_g3_combo_attack_tbl[];
extern BirkinG3StateFn k_birkin_g3_grab_attack_tbl[];
extern BirkinG3StateFn k_birkin_g3_leap_attack_tbl[];
extern s8 k_birkin_g3_leap_zone_target_tbl[];
extern s8 k_birkin_g3_leap_zone_mat_a[];
extern s8 k_birkin_g3_leap_zone_mat_b[];
extern u8 k_birkin_g3_weapon_fx_type_tbl[];
extern u8 k_birkin_g3_hit_zone_part_tbl[];
extern u8 k_birkin_g3_stagger_dmg_hi_hp[];
extern u8 k_birkin_g3_stagger_dmg_lo_hp[];
extern s32 k_gte_identity_mtx;
extern BirkinG3StateFn k_birkin_g3_event_state_tbl[];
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
s32 birkin_g3_check_attack_range(BirkinG3RangeWork *work);
void birkin_g3_check_turn_needed(BirkinG3Work *work);
void birkin_g3_try_leap_attack(BirkinG3Work *work);
void birkin_g3_damage_process(BirkinG3DamageWork *work, s32 anim_bank_a, s32 anim_bank_b);
s32 birkin_g3_damage_recover(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b);
void birkin_g3_update_blood_spray(BirkinG3BloodWork *work);
s32 birkin_g3_turn_toward_yaw(BirkinG3Work *work, s32 turn_step);
void birkin_g3_player_hit_dispatch(BirkinG3PlayerWork *pl, s32 anim_bank_a, s32 anim_bank_b);
void birkin_g3_player_dead_exec(BirkinG3PlayerWork *pl, s32 anim_bank_a, s32 anim_bank_b);
void birkin_g3_eye_dispatch(BirkinG3Work *work, BirkinG3SubState *sub);
s32 birkin_g3_eye_add_x(s32 delta);
s32 birkin_g3_eye_add_y(s32 delta);
void birkin_g3_update_chest_morph(BirkinG3Work *work, BirkinG3SubState *sub);
void birkin_g3_spawn_part_fx(BirkinG3Work *work, s32 part_idx, u8 fx_idx);
void birkin_g3_spawn_part_fx_offset(BirkinG3PartFxOffsetWork *work, u8 part_idx, u8 fx_idx, SVECTOR *offset);
void birkin_g3_set_player_damage(s32 hit_dir);
void birkin_g3_set_player_dead(void);
s32 birkin_g3_check_claw_hit(BirkinG3ClawHitWork *work, s32 attack_idx);
s32 birkin_g3_apply_slash_hit(BirkinG3Work *work, s32 attack_idx);
s32 birkin_g3_apply_combo_hit(void *work, s32 attack_idx);
s32 birkin_g3_check_part_wall(BirkinG3Work *work, s32 part_idx, s32 radius);
void birkin_g3_update_eye_uv(s32 work, s32 eye_part);
s32 birkin_g3_set_part_morph(BirkinG3Work *work, s32 part_idx, s32 slot_idx, s32 weight);
void birkin_g3_update_screen_shake(BirkinG3Work *work);
s32 birkin_g3_check_claw_wall_spark();
void birkin_g3_check_player_dead(BirkinG3Work *work);

extern s16 g_birkin_g3_eye_uv_acc_x;
extern s16 g_birkin_g3_eye_uv_acc_y;
extern u8 g_game_state[];
extern u8 g_player_actor[];
extern s16 k_birkin_g3_claw_hit_part_tbl[];
extern u8 k_birkin_g3_esp_def_tbl[];
extern BirkinG3HitFxWeaponFn k_birkin_g3_hit_fx_weapon_tbl[];
extern s32 actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi(void *, void *);
extern s32 actor_trigger_anim_sfx(void *);
extern s32 blk_path_find_zone_at_pos(s32, s32);
extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);

void birkin_g3_main(BirkinG3MainWork *work) {


    BirkinG3SubState *sub = &work->sub;
    s32 dx, dz;

    if (((BirkinG3MainGameState *)g_game_state)->sys_flags_b & 0x20000000) {
        return;
    }
    if (work->damage_cnt & 0x7F) {
        work->damage_cnt--;
    }
    if (sub->cooldowns[0] != 0) {
        sub->cooldowns[0]--;
    }
    if (sub->cooldowns[1] != 0) {
        sub->cooldowns[1]--;
    }
    if (sub->leap_cooldown != 0) {
        sub->leap_cooldown--;
    }
    if (sub->grab_cooldown != 0) {
        sub->grab_cooldown--;
    }
    k_birkin_g3_main_state_tbl[work->state](work, work->anim_bank_a, work->anim_bank_b);
    ik_update_head_yaw_only(work, work->yaw);
    if (sub->fx_burst_timer != 0) {
        sub->fx_burst_timer--;
        birkin_g3_spawn_part_fx((BirkinG3Work *)work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 7) + 2], 7);
        birkin_g3_spawn_part_fx((BirkinG3Work *)work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 7) + 2], 7);
    }
    birkin_g3_eye_dispatch((BirkinG3Work *)work, sub);
    birkin_g3_update_eye_uv((s32)work, (s32)&work->parts[11]);
    birkin_g3_update_chest_morph((BirkinG3Work *)work, sub);
    birkin_g3_update_blood_spray(work);
    col_resolve_actor_all(work);
    col_check_actor_bg(work, 0x400);
    dx = work->pos_x - work->prev_x;
    if (dx < 0) {
        dx = -dx;
    }
    dz = work->pos_z - work->prev_z;
    if (dz < 0) {
        dz = -dz;
    }
    if (dx < 12 && dz < 12 && (work->bg_hit_flags & 1)) {
        work->sub.stuck_timer++;
    } else {
        work->sub.stuck_timer = 0;
    }
}

void birkin_g3_init(BirkinG3InitWork *work, s32 anim_bank_a, s32 anim_bank_b) {


    u32 i;
    BirkinG3InitPart *p;
    BirkinG3InitExtraSub *ex = &work->extra.s;

    work->state.w = 0x01000000;
    work->col_param_c = 0;
    work->col_param_b = 0;
    work->col_param_a = 0;
    for (i = 0; i < 12; i++) {
        work->extra.w[i] = 0;
    }
    work->vel_x = 0;
    work->vel_y = 0;
    work->vel_z = 0;
    work->life = (((BirkinG3InitGameState *)g_game_state)->player_flags & 0x20) ? 0x2EE : 0x384;
    ex->flinch_meter = 0x28;
    work->flags |= 0x1C000000;
    shadow_alloc_slot(work->shadow_work, 0, 0x06400640, 0, work->pos_x);
    work->target_actor = (s32 *)g_player_actor;
    work->aim_part_idx = 3;
    work->shadow_flags = 0;
    p = &work->parts[3];
    p->ik_limit_a = 0x40;
    p->ik_limit_b = 0x10;
    p->ik_limit_c = 0x100;
    p->ik_ofs_x = 0;
    p->ik_ofs_y = 0;
    p->ik_limit_d = 0x20;
    p = work->parts;
    for (i = 0; i < 0x1D; i++, p++) {
        p->flags |= 0x8000;
    }
    work->hitbox_count = 1;
    work->col_ofs_y = -0x7D0;
    work->col_size_x = 0x44C;
    work->col_size_z = 0x44C;
    work->col_size_y = 0x7D0;
    work->col_half_x = 0x4B0;
    work->col_half_z = 0x4B0;
    work->hit_radius_bonus = 0x384;
    g_birkin_g3_eye_uv_x = 0;
    g_birkin_g3_eye_uv_y = 0;
    g_birkin_g3_eye_uv_vel_x = 0;
    g_birkin_g3_eye_uv_vel_y = 0;
    g_birkin_g3_eye_uv_acc_x = 0;
    g_birkin_g3_eye_uv_acc_y = 0;
    g_birkin_g3_eye_uv_target_x = 0;
    work->col_ofs_x = 0;
    work->col_ofs_z = 0;
    g_birkin_g3_eye_uv_target_y = 0;
    work->anim_state = 0;
    skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
    ((BirkinG3InitGameState *)g_game_state)->pl_hit_cb = birkin_g3_player_hit_dispatch;
    ((BirkinG3InitGameState *)g_game_state)->pl_dead_cb = birkin_g3_player_dead_exec;
    switch (work->form_flags) {
    case BIRKIN_G3_SPAWN_COMBAT:
        work->state.b.b1 = 1;
        break;
    case BIRKIN_G3_SPAWN_EVENT_PERCH:
        work->state.w = 0x04000000;
        break;
    }
    birkin_g3_set_part_morph(work, 0xB, 0, 0);
}

void birkin_g3_ai_dispatch(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {
    BirkinG3SubState *sub = &work->sub;

    k_birkin_g3_ai_state_tbl[work->state.h.sub_u]();
    sub->saved_sub = work->state.h.sub_u;
    sub->saved_phase = work->state.b.step;
    sub->saved_step = work->state.b.sub_step;
    sub->saved_vel_x = work->vel_x;
    sub->saved_vel_y = work->vel_y;
    sub->saved_vel_z = work->vel_z;
    birkin_g3_update_screen_shake(work);
}

void birkin_g3_mutate_dispatch(BirkinG3Work *work) {
    k_birkin_g3_mutate_state_tbl[work->state.b.step]();
}

void birkin_g3_mutate_setup(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    u32 i;
    BirkinG3BodyPart *part;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        work->cutscene_timer = 0;
        work->anim_state = 0x0A000F00;
        work->render_flags |= 1;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        work->sub.chest_paused = 1;
        work->scale_factor = 0xD98;
        work->flags |= 0x800;
        for (i = 0; i < 8U; i++) {
            birkin_g3_set_part_morph(work, k_birkin_g3_mutate_morph_parts[i], 0, 0xFFF);
        }
        for (i = 0x14; i < 0x17U; i++) {
            part = &work->parts[i];
            part->scale_x = 0x1000;
            part->scale_y = 0;
            part->scale_z = 0x1000;
            part->flags |= 0x400;
        }
        birkin_g3_set_part_morph(work, 0xBU, 0, 0xFFF);
        work->status_flags |= 0x80;
    }
    if (work->cutscene_step == 1) {
        work->state.h.step_half = 0x100;
    }
}

s32 birkin_g3_mutate_walk_in(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
    skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
    actor_apply_local_vel_xz(work, 0);
    if (work->cutscene_step == 2) {
        work->state.h.step_half = 0x200;
    }
    return actor_trigger_anim_sfx(work);
}

s32 birkin_g3_mutate_morph_step(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b, s32 timer_dec) {

    u16 next_timer;

    skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
    next_timer = work->timer - timer_dec;
    work->timer = next_timer;
    if ((s16)next_timer < 0) {
        work->timer = 0U;
    }
    return (s32)work->anim_flags_ptr->h.hi;
}

void birkin_g3_mutate_morph_arms(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    u16 next_timer;

    next_timer = work->timer - 0x200;
    work->timer = next_timer;
    if ((s16)next_timer < 0) {
        work->timer = 0U;
    }
    birkin_g3_set_part_morph(work, 9, 0, (s16)work->timer);
    birkin_g3_set_part_morph(work, 6, 0, (s16)work->timer);
}

void birkin_g3_mutate_transform(BirkinG3MutateWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    u32 i;
    s32 val;

    switch (work->phase.b.b1) {
    case BIRKIN_G3_MUT_WAIT_CUE:
        if (work->cutscene_step == 3) {
            work->phase.b.b1 = 1;
        }
        break;
    case BIRKIN_G3_MUT_START:
        work->phase.b.b1 = 2;
        work->blood_spray_state = 1;
        work->blood_spray_timer = 1;
        work->anim_state.w = 0x05000F00;
        work->timer_a = 0x1F;
        work->phase_a = 0;
    case BIRKIN_G3_MUT_PULSE_ARMS:
        if (++work->phase_a & 1) {
            birkin_g3_set_part_morph(work, 0xA, 0, 0xFFF);
            birkin_g3_set_part_morph(work, 0x11, 0, 0xFFF);
        } else {
            birkin_g3_set_part_morph(work, 0xA, 0, 0xF00);
            birkin_g3_set_part_morph(work, 0x11, 0, 0xF00);
        }
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        work->anim_state.b.b1 = 0;
        if (--work->timer_a == 0) {
            work->phase.b.b1 = 3;
        }
        break;
    case BIRKIN_G3_MUT_SWELL_ARMS:
        if (++work->phase_a & 1) {
            birkin_g3_set_part_morph(work, 0xA, 0, 0xFFF);
            birkin_g3_set_part_morph(work, 0x11, 0, 0xFFF);
        } else {
            birkin_g3_set_part_morph(work, 0xA, 0, 0xF00);
            birkin_g3_set_part_morph(work, 0x11, 0, 0xF00);
        }
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x200);
        if (*work->anim_flags_ptr & 0x10000) {
            work->phase.b.b1 = 4;
            work->timer_a = 0xFFF;
        }
        break;
    case BIRKIN_G3_MUT_MORPH_ARM_R:
        val = birkin_g3_mutate_morph_step(work, anim_bank_a, anim_bank_b, 0x180);
        birkin_g3_set_part_morph(work, 0x11, 0, work->timer_a);
        if (++work->phase_a & 1) {
            birkin_g3_set_part_morph(work, 0xA, 0, 0xFFF);
        } else {
            birkin_g3_set_part_morph(work, 0xA, 0, 0xE00);
        }
        if (val == 2) {
            work->phase.b.b1 = 5;
            work->timer_a = 0xFFF;
        }
        break;
    case BIRKIN_G3_MUT_MORPH_ARM_L:
        val = birkin_g3_mutate_morph_step(work, anim_bank_a, anim_bank_b, 0x100);
        birkin_g3_set_part_morph(work, 0xA, 0, work->timer_a);
        if (val == 3) {
            work->phase.b.b1 = 6;
            work->timer_a = 0xFFF;
            work->timer_b = 0xFFF;
        }
        break;
    case BIRKIN_G3_MUT_MORPH_TORSO:
        if (++work->phase_a & 1) {
            birkin_g3_set_part_morph(work, 9, 0, 0xFFF);
            birkin_g3_set_part_morph(work, 6, 0, 0xFFF);
            birkin_g3_set_part_morph(work, 2, 0, 0xFFF);
            birkin_g3_set_part_morph(work, 3, 0, 0xFFF);
            birkin_g3_set_part_morph(work, 0x12, 0, 0xFFF);
            birkin_g3_set_part_morph(work, 0x13, 0, 0xFFF);
        } else {
            birkin_g3_set_part_morph(work, 9, 0, 0xD00);
            birkin_g3_set_part_morph(work, 6, 0, 0xD00);
            birkin_g3_set_part_morph(work, 2, 0, 0xD00);
            birkin_g3_set_part_morph(work, 3, 0, 0xD00);
            birkin_g3_set_part_morph(work, 0x12, 0, 0xD00);
            birkin_g3_set_part_morph(work, 0x13, 0, 0xD00);
        }
        work->timer_b -= 0x100;
        if (work->timer_b < 0) {
            work->phase.b.b1 = 7;
            work->timer_b = 0xFFF;
            work->timer_a = 0xFFF;
            work->phase_b = 4;
            birkin_g3_set_part_morph(work, 0xB, 0, 0);
        } else {
            birkin_g3_set_part_morph(work, 0xB, 0, work->timer_b);
        }
        break;
    case BIRKIN_G3_MUT_EXPAND_HEAD:
        work->scale_factor += (++work->phase_a & 1) ? 0x1E : -0x1E;
        work->timer_b -= 0x400;
        if (work->timer_b < 0) {
            work->timer_b = 0;
        }
        birkin_g3_set_part_morph(work, 2, 0, work->timer_b);
        birkin_g3_set_part_morph(work, 3, 0, work->timer_b);
        birkin_g3_set_part_morph(work, 0x12, 0, work->timer_b);
        birkin_g3_set_part_morph(work, 0x13, 0, work->timer_b);
        birkin_g3_mutate_morph_arms(work, anim_bank_a, anim_bank_b);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        if (--work->phase_b == 0) {
            work->phase.b.b1 = 8;
        }
        break;
    case BIRKIN_G3_MUT_HOLD_GROWTH:
        work->scale_factor += (++work->phase_a & 1) ? 0x1E : -0x1E;
        birkin_g3_mutate_morph_arms(work, anim_bank_a, anim_bank_b);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        if (*work->anim_flags_ptr & 0x40000) {
            work->phase.b.b1 = 9;
        }
        break;
    case BIRKIN_G3_MUT_SCALE_SURGE:
        work->scale_factor += 0x1F4;
        if (work->scale_factor >= 0x1180) {
            work->scale_factor = 0x11FF;
            work->phase.b.b1 = 0xA;
        }
        birkin_g3_mutate_morph_arms(work, anim_bank_a, anim_bank_b);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        break;
    case BIRKIN_G3_MUT_SCALE_SETTLE:
        work->scale_factor -= 5;
        if (work->scale_factor < 0xFFF) {
            work->scale_factor = 0xFFF;
        }
        birkin_g3_mutate_morph_arms(work, anim_bank_a, anim_bank_b);
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
            work->phase.b.b1 = 0xB;
            work->morph_state = 0;
            work->anim_state.w = 0x06000F00;
            sndmgr_queue_actor_sfx(0xB, work);
        }
        break;
    case BIRKIN_G3_MUT_GROW_CLAWS:
        for (i = 0x14; i < 0x17; i++) {
            BirkinG3MutatePart *p = &work->parts[i];
            if ((p->scale_y += 0x100) >= 0x1000) {
                p->scale_y = 0xFFF;
            }
        }
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
            work->phase.b.b1 = 0xC;
            work->timer_a = 0x1E;
        }
        break;
    case BIRKIN_G3_MUT_FINISH_WAIT:
        if (--work->timer_a == 0) {
            work->cutscene_timer = 1;
            work->phase.h = 0x300;
        }
        break;
    }
    actor_trigger_anim_sfx(work);
}

void birkin_g3_mutate_finish(BirkinG3Work *work) {

    u32 i;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1;
        return;
    }
    work->form_flags.s = work->form_flags.b.lo;
    work->flags &= ~0x800;
    work->render_flags &= 0xFE;
    for (i = 0; i < 8; i++) {
        birkin_g3_set_part_morph(work, k_birkin_g3_mutate_morph_parts[i], 0, 0);
    }
    for (i = 0x14; i < 0x17; i++) {
        BirkinG3BodyPart *p = &i[work->parts];
        p->flags &= ~0x400;
    }
    work->sub.eye_mode = 0;
    work->sub.eye_step = 1;
    work->state.b.sub_s = 1;
    work->state.h.step_half = 0;
    work->status_flags &= 0x7F;
}

void birkin_g3_idle_taunt(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    u16 next_timer;

    if (work->state.b.step == 0) {
        work->state.b.step = 1U;
        work->anim_state = 0xF00;
        work->timer = 0x3CU;
        sndmgr_queue_actor_sfx(0xA, work);
        work->render_flags &= 0xFE;
    }
    skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
    next_timer = work->timer - 1;
    work->timer = next_timer;
    if ((next_timer << 0x10) == 0) {
        work->state.b.sub_s = 2;
        work->state.hu.step_half_u = 0;
    }
}

void birkin_g3_walk_chase(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    BirkinG3WalkPlayer *p = (BirkinG3WalkPlayer *)g_player_actor;
    s32 turn_rate;
    s32 done_turning;
    u16 next_timer;
    u16 zone_yaw;

    switch (work->state.b.step) {
    case BIRKIN_G3_WALK_INIT:
        work->state.b.step = 1U;
        work->vel_y = 0;
        work->vel_z = 0;
        work->vel_x = 0;
        work->sub.turn_trigger_flag = 0;
        work->sub.stuck_timer = 0U;
        work->anim_state = (s32)((((u8)work->sub.combo_flag + 1) << 0x18) + 0xF00);
        work->render_flags &= 0xFE;
    case BIRKIN_G3_WALK_PURSUE:
        blk_path_update_enemy_route(work, &p->pos_x, 0, 0);
        turn_rate = 0x18;
        if (work->dist_to_player >= 0x1389U) {
            turn_rate = 0x20;
        }
        if (p->life >= 0) {
            work->yaw += actor_calc_turn_step_xz(work, work->target_x, work->target_z, turn_rate);
        }
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        if (work->sub.stuck_timer >= 0x15U) {
            work->state.b.step = 2U;
        }
        break;
    case BIRKIN_G3_WALK_UNSTUCK_INIT:
        work->state.b.step = 3U;
        {
            u8 idx = blk_path_find_zone_at_pos(work->pos_x_lo, work->pos_z_lo);
            zone_yaw = k_birkin_g3_zone_turn_yaw_tbl[idx];
        }
        work->timer = 0x2DU;
        work->sub.turn_val.u = zone_yaw;
    case BIRKIN_G3_WALK_UNSTUCK_TURN:
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        done_turning = 0;
        if ((birkin_g3_turn_toward_yaw(work, 0x10) != 0) || (next_timer = work->timer - 1, work->timer = next_timer, ((next_timer << 0x10) == 0))) {
            done_turning = 1;
        }
        if (done_turning != 0) {
            work->state.b.step = 1U;
            work->sub.stuck_timer = 0U;
        }
        break;
    }
    skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
    actor_apply_local_vel_xz(work, 0);
    actor_trigger_anim_sfx(work);
    if (birkin_g3_check_attack_range((BirkinG3RangeWork *)work) == -1) {
        sndmgr_queue_actor_sfx(0xA, work);
    }
    birkin_g3_check_turn_needed(work);
    birkin_g3_try_leap_attack(work);
}

s32 birkin_g3_check_attack_range(BirkinG3RangeWork *work) {

    BirkinG3RangeSub *s0 = &work->extra;
    BirkinG3RangeWork *p = (BirkinG3RangeWork *)g_player_actor;
    s16 dir;
    u32 range;
    u8 flg;

    dir = actor_calc_turn_step_xz(work, p->pos_x, p->pos_z, 0x300);
    if (p->life < 0) {
        return 0;
    }
    if (p->life < 20 && (actor_same_facing_hemi(work, p) & 0xFF) == 0) {
        if (s0->cooldowns[0] == 0 && dir == 0) {
            if (work->dist_to_player < 3500) {
                work->sub_state = 6;
                work->step_half = 0;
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
        if (actor_calc_turn_step_xz(work, p->pos_x, p->pos_z, 1) >= 0) {
            range = 4000;
            flg = s0->cooldowns[0];
        } else {
            range = 3000;
            flg = s0->cooldowns[1];
        }
        if (flg == 0 && dir == 0) {
            if (work->dist_to_player < range) {
                work->sub_state = 4;
                work->step_half = 0;
                return 1;
            }
        }
        return 0;
    }
    if (s0->cooldowns[0] == 0 && dir == 0) {
        if (work->dist_to_player < 3000) {
            work->sub_state = 5;
            work->step_half = 0;
            return 1;
        }
    }
    return 0;
}

void birkin_g3_turn_in_place(BirkinG3TurnWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    BirkinG3TurnWork *p = (BirkinG3TurnWork *)g_player_actor;
    BirkinG3TurnSub *s0 = &work->extra;
    s16 dir;
    s16 r;

    if (work->step_state.b.step == 0) {
        work->step_state.b.step = 1;
        work->anim_state = ((work->extra.combo_flag + 1) << 24) + 0xF00;
        s0->turn_val = actor_calc_turn_step_xz(work, p->pos_x, p->pos_z, 0x40);
        dir = (s0->turn_val > 0) ? 1 : -1;
        if (s0->grapple_flag_a == dir) {
            if (++s0->grapple_flag_b >= 3) {
                s0->grapple_flag_b = 0;
                s0->turn_val = -s0->turn_val;
            }
        }
        s0->grapple_flag_a = dir;
        work->timer_a = 32;
        s0->stuck_timer = 0;
        work->shadow_flags &= ~1;
    }
    work->yaw += s0->turn_val;
    r = actor_calc_turn_step_xz(work, p->pos_x, p->pos_z, 0x40);
    if (--work->timer_a == 0 || r == 0 || work->extra.turn_val == 0) {
        work->sub_state = 2;
        work->step_state.half = 0;
        birkin_g3_check_attack_range(work);
        birkin_g3_try_leap_attack(work);
    }
    skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
    actor_trigger_anim_sfx(work);
    skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
    actor_trigger_anim_sfx(work);
}

void birkin_g3_check_turn_needed(BirkinG3Work *work) {

    if ((work->dist_to_player < 0x1194U) && (((BirkinG3CheckTurnGameState *)g_game_state)->player_life >= 0) && (actor_calc_turn_step_xz(work, ((BirkinG3CheckTurnGameState *)g_game_state)->player_pos_x, ((BirkinG3CheckTurnGameState *)g_game_state)->player_pos_z, 0x400) != 0) && (((0x1558 >> (actor_rand_u8() & 0xF)) & 1) || ((u8)work->sub.turn_trigger_flag != 0))) {
        work->state.b.sub_s = 3;
        work->state.h.step_half = 0;
    }
}

void birkin_g3_claw_slash_dispatch(BirkinG3Work *work) {

    s32 part_id;

    k_birkin_g3_claw_slash_tbl[work->state.b.step](work);
    do {
        part_id = k_birkin_g3_claw_hit_part_tbl[work->sub.turn_val.s * 2];
    } while (0);
    if (work->loop_cnt != 0) {
        u8 a = part_id + 1;
        birkin_g3_spawn_part_fx(work, a, 1);
        birkin_g3_spawn_part_fx(work, (part_id + 3) & 0xFF, 1);
        do {
            do {
                do {
                    do {
                        work->loop_cnt--;
                    } while (0);
                } while (0);
            } while (0);
        } while (0);
    }
}

void birkin_g3_claw_slash_start(BirkinG3SlashStartWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    BirkinG3SlashStartSub *s;

    work->phase = 1;
    s = &work->sub;
    if (work->step == 0) {
        if (actor_calc_turn_step_xz(work, ((BirkinG3SlashStartGameState *)g_game_state)->player_pos_x, ((BirkinG3SlashStartGameState *)g_game_state)->player_pos_z, 1) >= 0) {
            s->turn_val = 0;
        } else {
            s->turn_val = 1;
        }
        work->timer_b = (1 << (actor_rand_u8() & 0xF)) & 0x5A0;
    }
    work->anim_state = ((s->turn_val + 7) << 24) + 0xF00;
    actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
    skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
    work->phase_a = 0;
    work->phase_b = 0;
    work->shadow_flags |= 1;
    s->grapple_flag_b = 0;
}

void birkin_g3_claw_slash_swing(BirkinG3SlashSwingWork *work, s32 anim_bank_a, s32 anim_bank_b) {


    BirkinG3SlashSwingSub *sub = &work->extra;
    BirkinG3SlashSwingWork *player = (BirkinG3SlashSwingWork *)g_player_actor;
    u32 flags;
    s32 flg;

    actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
    if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
        flags = *work->anim_flags_ptr;
        work->sub_state = 2;
        work->phase.h = 0;
        if (sub->stuck_timer == 0) {
            sub->cooldowns[sub->turn_val] = (u8)work->phase_a + 0xA + (actor_rand_u8() & 7);
        }
        birkin_g3_check_turn_needed(work);
        birkin_g3_check_player_dead(work);
        sub->stuck_timer = 0;
        sub->leap_cooldown = ((u8)work->phase_a * 4) + 0x3C;
    } else {
        flags = *work->anim_flags_ptr;
        if (work->phase.b.b1 == 0 && work->timer_b != 0) {
            flg = 0;
            if (flags & 0x20000) {
                if (actor_calc_turn_step_xz(work, player->pos_x, player->pos_z, 0x440) != 0) {
                    if (((0x5A0 >> (actor_rand_u8() & 0xF)) & 1) == 0) {
                        flg = 1;
                    }
                }
                if (flg != 0) {
                    work->phase.b.b1 = 1;
                    sub->stuck_timer = 1;
                } else {
                    actor_turn_toward_xz(work, player->pos_x, player->pos_z, 0x40);
                    work->phase.h = 1;
                    sub->turn_val ^= 1;
                }
            }
        }
    }
    actor_apply_local_vel_xz(work, 0);
    actor_trigger_anim_sfx(work);
    if ((flags & 0x10000) && work->phase_a == 0) {
        if (birkin_g3_apply_slash_hit(work, sub->turn_val) != 0) {
            sndmgr_queue_actor_sfx(3, work);
            work->phase_a = 0xF;
            work->phase_b = 3;
            birkin_g3_spawn_part_fx((BirkinG3SlashSwingWork *)g_player_actor, 8, 0);
        }
    }
    birkin_g3_check_claw_wall_spark(work, (((BirkinG3ClawHitPartPair *)k_birkin_g3_claw_hit_part_tbl)[sub->turn_val].part_a + 1) & 0xFF);
}

s32 birkin_g3_check_claw_wall_spark(work, part_idx)
    BirkinG3Work *work;

u8 part_idx;

{
    u16 pos_z_lo;
    BirkinG3BodyPart *part;

    if (work->anim_flags_ptr->w & 0x01000000) {
        if (birkin_g3_check_part_wall(work, (u8)part_idx, 0x64) != 0) {
            part = &work->parts[(u8)part_idx];
            pos_z_lo = part->pos_z.u.lo;
            if ((u32)((part->pos_x.u.lo + 0xE73) & 0xFFFF) < 0x4A9BU) {
                if ((s16)pos_z_lo >= -0x55EF) {
                    if ((s16)pos_z_lo < -0x2AF8) {
                        sndmgr_queue_actor_sfx(5, work);
                        birkin_g3_spawn_part_fx(work, (u8)(part_idx - 1), 6);
                        birkin_g3_spawn_part_fx(work, (u8)part_idx, 6);
                        birkin_g3_spawn_part_fx(work, (u8)(part_idx + 1), 6);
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

void birkin_g3_claw_slash_recover(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    s32 side;
    s16 part_id;
    BirkinG3SubState *sub = &work->sub;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        side = sub->turn_val.s;
        if (side == 0) {
            work->anim_state = 0x072E0F00;
        } else {
            work->anim_state = 0x08260F00;
        }
        part_id = ((BirkinG3AttackParam *)k_birkin_g3_claw_hit_part_tbl)[side].s[0];
        birkin_g3_spawn_part_fx(work, (part_id + 1) & 0xFF, 6);
        birkin_g3_spawn_part_fx(work, (part_id + 2) & 0xFF, 6);
        birkin_g3_spawn_part_fx(work, (part_id + 3) & 0xFF, 6);
    }
    if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
        work->state.b.sub_s = 2;
        work->state.h.step_half = 0;
        sub->cooldowns[sub->turn_val.s] = 0x1E;
        birkin_g3_check_turn_needed(work);
        sub->turn_trigger_flag = 0;
    }
}

void birkin_g3_check_player_dead(BirkinG3Work *work) {

    if (((BirkinG3PlayerDeadGameState *)g_game_state)->player_life < 0) {
        work->state.b.sub_s = 1;
        work->state.h.step_half = 0;
        work->flags |= 0x4A;
    }
}

void birkin_g3_combo_attack_dispatch(BirkinG3Work *work) {
    k_birkin_g3_combo_attack_tbl[work->state.b.step]();
}

void birkin_g3_combo_lunge(BirkinG3LungeWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    switch (work->phase.b.b1) {
    case BIRKIN_G3_LUNGE_INIT:
        work->phase.b.b1 = 1;
        work->anim_state = 0x09000F00;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        work->turn_val = actor_calc_turn_step_xz(work, ((BirkinG3LungeGameState *)g_game_state)->player_pos_x, ((BirkinG3LungeGameState *)g_game_state)->player_pos_z, 0x20);
        work->grapple_flag_b = 0;
        work->shadow_flags |= 1;
        break;
    case BIRKIN_G3_LUNGE_CHARGE:
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        actor_apply_local_vel_xz(work, 0);
        work->yaw += work->turn_val;
        if ((*work->anim_flags_ptr & 0x70000) && birkin_g3_apply_combo_hit(work, 3) != 0) {
            sndmgr_queue_actor_sfx(0xD, work);
            work->phase.s = 0x100;
        } else if (*work->anim_flags_ptr & 0x80000) {
            work->phase.b.b1 = 2;
            work->anim_state = 0x0C000F00;
            actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
            skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        }
        break;
    case BIRKIN_G3_LUNGE_MISS_RECOVER:
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
            work->sub_state = 2;
            work->phase.s = 0;
            work->extra = 0;
            work->attack_cooldown = 0x1E;
            sndmgr_queue_actor_sfx(0xA, work);
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    }
    actor_trigger_anim_sfx(work);
}

void birkin_g3_combo_flurry(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    s32 sfx_id;
    s32 part_id;
    s8 hit_idx;
    u32 hit_mask;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        work->side_flag = 4;
        work->loop_cnt = 4;
    }
    actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
    if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
        work->state.h.step_half = 0x200;
    }
    actor_apply_local_vel_xz(work, 0);
    actor_trigger_anim_sfx(work);
    hit_mask = work->anim_flags_ptr->h.hi & 7;
    if ((hit_mask != 0) && (work->side_flag != (s8)hit_mask) && (birkin_g3_apply_combo_hit(work, hit_mask - 1) != 0)) {
        sfx_id = 0xD;
        if (hit_mask < 3U) {
            sfx_id = 3;
        }
        sndmgr_queue_actor_sfx(sfx_id, work);
        work->side_flag = (s8)hit_mask;
        work->loop_cnt = 4;
    }
    if (work->loop_cnt != 0) {
        hit_idx = work->side_flag;
        part_id = k_birkin_g3_claw_hit_part_tbl[(hit_idx - 1) * 2];
        if (hit_idx < 3) {
            birkin_g3_spawn_part_fx(work, (part_id + 1) & 0xFF, 1);
            birkin_g3_spawn_part_fx(work, (part_id + 3) & 0xFF, 1);
        } else {
            birkin_g3_spawn_part_fx(work, part_id & 0xFF, 1);
        }
        work->loop_cnt = (s8)((u8)work->loop_cnt - 1);
    }
    birkin_g3_check_claw_wall_spark(work, (((BirkinG3AttackParam *)k_birkin_g3_claw_hit_part_tbl)[work->side_flag].b[1] + 1) & 0xFF);
}

void birkin_g3_combo_recover(BirkinG3RecoverWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    switch (work->step_state.b.sub_step) {
    case BIRKIN_G3_COMBO_REC_INIT:
        work->step_state.b.sub_step = 1;
        work->anim_state = 0x06000F00;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        sndmgr_queue_actor_sfx(11, work);
        break;
    case BIRKIN_G3_COMBO_REC_ROAR:
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
            work->step_state.b.sub_step = 2;
            work->timer_a = 31;
            work->anim_state = 0x3F00;
            skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x40);
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    case BIRKIN_G3_COMBO_REC_PAUSE:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x40);
        if (--work->timer_a == 0) {
            work->sub_state = 2;
            work->step_state.half = 0;
            work->extra = 0;
            work->attack_cooldown = 60;
            birkin_g3_check_player_dead(work);
        }
        break;
    }
}

void birkin_g3_grab_attack_dispatch(BirkinG3Work *work) {
    k_birkin_g3_grab_attack_tbl[work->state.b.step]();
}

void birkin_g3_grab_attempt(BirkinG3Actor *work, s32 anim_bank_a, s32 anim_bank_b) {

    BirkinG3PlayerTarget *pl = (BirkinG3PlayerTarget *)(s32 *)g_player_actor;

    switch (work->state.b.sub_step) {
    case BIRKIN_G3_GRAB_TRY_INIT:
        work->state.b.sub_step = 1;
        work->anim.word = 0x06000F00;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        actor_apply_local_vel_xz(work, 0);
        work->render_flags |= 1;
        break;
    case BIRKIN_G3_GRAB_TRY_WINDUP:
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        actor_apply_local_vel_xz(work, 0);
        if (*work->anim_flags_ptr & 0x10000) {
            work->state.b.sub_step = 2;
            work->turn_val.u = 0;
            if (actor_calc_turn_step_xz(work, pl->pos_x, pl->pos_z, 0x40) != 0) {
                work->turn_val.u = actor_calc_turn_step_xz(work, pl->pos_x, pl->pos_z, 0x10);
            }
        }
        break;
    case BIRKIN_G3_GRAB_TRY_REACH_INIT:
        work->state.b.sub_step = 3;
        work->anim.word = 0x0B000F00;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        break;
    case BIRKIN_G3_GRAB_TRY_REACH:
        work->yaw += work->turn_val.u;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        actor_apply_local_vel_xz(work, 0);
        if ((*work->anim_flags_ptr & 0x10000) && (birkin_g3_check_claw_hit(work, 4) != 0)) {
            if (pl->hp < 0x14) {
                if (!(actor_same_facing_hemi(work, pl) & 0xFF)) {
                    work->state.h.step_half = 0x100;
                    sndmgr_queue_actor_sfx(4, work);
                    return;
                }
            }
            if (pl_apply_damage(0xA, 0) != 2) {
                birkin_g3_set_player_damage(actor_same_facing_hemi(work, (s32 *)g_player_actor) & 0xFF);
            } else {
                birkin_g3_set_player_dead();
            }
            sndmgr_queue_actor_sfx(0xD, work);
            birkin_g3_spawn_part_fx(work, 6, 1);
        }
        if (*work->anim_flags_ptr & 0x20000) {
            work->state.b.sub_step = 4;
        }
        break;
    case BIRKIN_G3_GRAB_TRY_MISS_INIT:
        work->state.b.sub_step = 5;
        work->anim.word = 0x0C000F00;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        break;
    case BIRKIN_G3_GRAB_TRY_MISS:
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
            work->state.b.sub_s = 2;
            work->state.h.step_half = 0;
            work->combo_flag = 0;
            work->attack_cooldown = 0x3C;
            sndmgr_queue_actor_sfx(0xA, work);
            birkin_g3_check_player_dead(work);
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    }
}

void birkin_g3_grab_execute(BirkinG3Actor *actor, s32 anim_bank_a, s32 anim_bank_b) {

    u32 flags;
    u32 i;

    if (actor->state.b.sub_step == 0) {
        actor->flags |= 2;
        actor->status_flags |= 0x80;
        actor->state.b.sub_step = 1;
        ((BirkinG3GrabPlayer *)g_player_actor)->target_actor = actor;
        ((BirkinG3GrabPlayer *)g_player_actor)->grapple_anim_a = actor->motion_ptr_a;
        ((BirkinG3GrabPlayer *)g_player_actor)->state = 0x06000000;
        ((BirkinG3GrabPlayer *)g_player_actor)->grapple_anim_b = actor->motion_ptr_b;
        ((BirkinG3GrabPlayer *)g_player_actor)->damage_cnt |= 0x80;
        actor_sync_grapple_origin((BirkinG3GrabPlayer *)g_player_actor, anim_bank_a, anim_bank_b, 0);
        ((BirkinG3GrabPlayer *)g_player_actor)->yaw = actor->yaw + 0x800;
        ((BirkinG3GrabPlayer *)g_player_actor)->flags |= 0x4A;
        actor->grapple_flag_a = 1;
        actor->grapple_flag_b = 1;
        actor->parts[6].tint_color = 0xF0F3F;
        ((BirkinG3GrabGameState *)g_game_state)->player_flags |= 0x04000100;
    }
    actor_extract_anim_root_delta(actor, anim_bank_a, anim_bank_b, 0);
    if (skelanim_step_euler_keyframe(actor, anim_bank_a, anim_bank_b, 0x100) != 0) {
        actor->state.h.step_half = 0x200;
    }
    actor_apply_local_vel_xz(actor, 0);
    actor_trigger_anim_sfx(actor);
    flags = *actor->anim_flags_ptr;
    if (flags & 0x100000) {
        if ((0x5FFA >> (actor_rand_u8() & 0xF)) & 1) {
            birkin_g3_spawn_part_fx((BirkinG3Work *)actor, 6, actor_rand_u8() & 1);
        }
        if ((0x17E4 >> (actor_rand_u8() & 0xF)) & 1) {
            birkin_g3_spawn_part_fx((BirkinG3Work *)actor, 6, 9);
        }
    }
    if (flags & 0x400000) {
        for (i = 0xE; i < 0x11; i++) {
            BirkinG3BodyPart *p = &i[actor->parts];
            p->tint_color = 0xF0F3F;
        }
        for (i = 0x14; i < 0x17; i++) {
            BirkinG3BodyPart *p = &i[actor->parts];
            p->tint_color = 0xF0F3F;
        }
    }
    if (flags & 0x200000) {
        birkin_g3_spawn_part_fx((BirkinG3Work *)actor, 0xF, 1);
        birkin_g3_spawn_part_fx((BirkinG3Work *)actor, 0x15, 1);
        if ((0x17E4 >> (actor_rand_u8() & 0xF)) & 1) {
            birkin_g3_spawn_part_fx((BirkinG3Work *)actor, 0xE, 0);
            birkin_g3_spawn_part_fx((BirkinG3Work *)actor, 0x10, 0);
            birkin_g3_spawn_part_fx((BirkinG3Work *)actor, 0x14, 0);
            birkin_g3_spawn_part_fx((BirkinG3Work *)actor, 0x16, 0);
        }
    }
}

void birkin_g3_grab_recover(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    switch (work->state.b.sub_step) {                              
    case BIRKIN_G3_GRAB_REC_INIT:
        work->state.b.sub_step = 1U;
        work->anim_state = 0x06000F00;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        sndmgr_queue_actor_sfx(0xA, work);
        return;
    case BIRKIN_G3_GRAB_REC_ROAR:
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
            work->state.b.sub_step = 2U;
            work->anim_state = 0xFF00;
        }
        actor_apply_local_vel_xz(work, 0);
        return;
    case BIRKIN_G3_GRAB_REC_IDLE:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0xF);
        return;
    }
}

void birkin_g3_leap_attack_dispatch(BirkinG3Work *work) {
    k_birkin_g3_leap_attack_tbl[work->state.b.step]();
}

void birkin_g3_leap_ascend(BirkinG3LeapAscendWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    s32 dx, dz;

    switch (work->state.b.b3) {
    case BIRKIN_G3_LEAP_ASC_INIT:
        dx = 0x1388 - work->pos_x;
        dz = -0x40D8 - work->pos_z;
        {
            s32 dist2 = dx * dx + dz * dz;
            work->state.b.b3 = 1;
            work->anim_state = 0x0D000F00;
            work->vel_x = gte_sqrt_u32(dist2) / 17;
        }
        work->vel_y = -0x54A;
        work->vel_z = 0;
        work->turn_val = actor_atan2_xz((s16)work->pos_x, (s16)work->pos_z, 0x1388, -0x40D8);
        work->grapple_flag_b = 0;
        work->shadow_flags |= 1;
    case BIRKIN_G3_LEAP_ASC_CROUCH:
        birkin_g3_turn_toward_yaw(work, 0x80);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        if (*work->anim_flags_ptr & 0x10000) {
            work->state.b.b3 = 2;
            work->fall_phase = 1;
            work->phase_b = 0;
            work->flags |= 8;
            work->damage_cnt |= 0x80;
            sndmgr_queue_actor_sfx(6, work);
            pad_rumble_add_large(8, 0x64, 0);
        }
        break;
    case BIRKIN_G3_LEAP_ASC_AIRBORNE:
        actor_apply_local_vel_yz(work, 0, 0);
        if (work->phase_b == 0 && skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
            work->phase_b = 1;
            work->flags |= 0x400;
        }
        work->vel_y += 0x50;
        if (work->vel_y >= 0 && work->pos_y >= -0x1770) {
            work->state.h.h2 = 0x100;
            work->pos_x = 0x1388;
            work->pos_y = -0x1770;
            work->pos_z = -0x40D8;
            sndmgr_queue_actor_sfx(7, work);
            work->leap_zone_target = 0x1C;
            work->leap_zone_cur = 7;
            pad_rumble_add_large(8, 0x64, 0);
        }
        break;
    }
    work->floor_no = work->pos_y / 1800;
}

void birkin_g3_leap_perch_wait(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    s32 dx;
    s32 dz;
    s32 v;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1;
        work->anim_state = 0x01000F00;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        dx = 0x1388 - ((BirkinG3PerchGameState *)g_game_state)->player_pos_x;
        dz = -0x40D8 - ((BirkinG3PerchGameState *)g_game_state)->player_pos_z;
        work->timer = gte_sqrt_u32(dx * dx + dz * dz) >> 4;
        work->form_flags.u |= 0x4400;
    }
    actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
    skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
    v = work->vel_x;
    if (v < 0) {
        v = -v;
    }
    work->timer -= v;
    if ((s16)work->timer < 0) {
        work->state.h.step_half = 0x200;
    }
}

void birkin_g3_leap_drop_slam(BirkinG3DropSlamWork *work, s32 anim_bank_a, s32 anim_bank_b) {


    s16 *p;
    s32 dx, dz;
    BirkinG3DropSlamPlayer *pl = (BirkinG3DropSlamPlayer *)g_player_actor;
    s8 *tbl;

    switch (work->phase_step.b.step) {
    case BIRKIN_G3_DROP_SLAM_INIT:
        work->phase_step.b.step = 1;
        work->anim_state = 0x0D000F00;
        tbl = k_birkin_g3_leap_zone_target_tbl;
        {
            s32 idx = tbl[blk_path_find_zone_at_pos(pl->pos_x_lo, pl->pos_z_lo) & 0xFF];
            p = ((BirkinG3DropSlamGameState *)g_game_state)->s18000.room_hdr->zones[idx].coords;
        }
        work->target_x = (p[0] + p[2]) >> 1;
        work->target_z = (p[1] + p[3]) >> 1;
        dx = work->target_x - work->pos_x.w;
        dz = work->target_z - work->pos_z.w;
        work->vel_x = gte_sqrt_u32(dx * dx + dz * dz) / 22;
        work->vel_y = -0x354;
        work->vel_z = 0;
        work->yaw = work->turn_val = actor_atan2_xz(work->pos_x.s.lo, work->pos_z.s.lo, work->target_x, work->target_z);
        work->flags |= 4;
        /* fallthrough */
    case BIRKIN_G3_DROP_SLAM_LAUNCH:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        if (*work->anim_flags_ptr & 0x10000) {
            work->phase_step.b.step = 2;
            work->phase_b = 0;
            sndmgr_queue_actor_sfx(6, work);
        }
        break;
    case BIRKIN_G3_DROP_SLAM_FALLING:
        actor_apply_local_vel_yz(work, work->turn_val - work->yaw, 0);
        if (work->phase_b == 0) {
            if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
                work->phase_b = 1;
            }
        }
        {
            s16 v = work->vel_y + 0x50;
            work->vel_y = v;
            work->floor_no = work->pos_y / 1800;
            if (v >= 0x354 && work->vel_x != 0) {
                work->vel_x = 0;
                work->flags &= ~0x40C;
                work->yaw = actor_atan2_xz(work->pos_x.s.lo, work->pos_z.s.lo, pl->pos_x_lo, pl->pos_z_lo);
                work->form_flags &= 0xBBFF;
            }
        }
        if (work->pos_y + 0xC8 >= work->floor_y) {
            work->phase_step.b.step = 3;
            work->anim_state = 0x0E000300;
            work->phase_a = 1;
            work->fall_phase = 0;
            skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x400);
            work->pos_x.w = work->target_x;
            work->pos_y = work->floor_y;
            work->floor_no = 0;
            work->phase_b = 0;
            work->pos_z.w = work->target_z;
            work->damage_cnt &= 0x7F;
            work->form_flags &= 0xBBFF;
            pad_rumble_add_large(8, 0x8C, 0);
        }
        break;
    case BIRKIN_G3_DROP_SLAM_IMPACT:
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x400) != 0) {
            work->fall_phase = 0;
            work->sub_state = 2;
            work->phase_step.h = 0;
            work->leap_cooldown = 0x3C;
            if ((0x57EA >> (actor_rand_u8() & 0xF)) & 1) {
                work->leap_cooldown += 0x3C;
            }
            birkin_g3_check_player_dead((BirkinG3Work *)work);
        }
        actor_trigger_anim_sfx(work);
        if ((*work->anim_flags_ptr & 0x10000) && (work->phase_a == 0) && (birkin_g3_apply_slash_hit((BirkinG3Work *)work, 0) != 0)) {
            work->phase_a = 1;
            work->phase_b = 3;
            sndmgr_queue_actor_sfx(3, work);
            birkin_g3_spawn_part_fx((BirkinG3Work *)g_player_actor, 8, 0);
        }
        if (*work->anim_flags_ptr & 0x08000000) {
            work->leap_zone_target = 0x1D;
            work->leap_zone_cur = 7;
        }
        birkin_g3_check_claw_wall_spark(work, 0xE);
        if (work->phase_b != 0) {
            birkin_g3_spawn_part_fx((BirkinG3Work *)work, 0xE, 1);
            birkin_g3_spawn_part_fx((BirkinG3Work *)work, 0x10, 1);
            work->phase_b--;
        }
        break;
    }
}

s32 birkin_g3_check_leap_zone(BirkinG3Work *work, s32 is_low_hp) {

    s8 *zone_mat;
    s32 pl_zone;
    s32 self_zone;

    pl_zone = blk_path_find_zone_at_pos(((BirkinG3LeapZoneGameState *)g_game_state)->player_pos_x_lo, ((BirkinG3LeapZoneGameState *)g_game_state)->player_pos_z_lo) & 0xFF;
    self_zone = blk_path_find_zone_at_pos(work->pos_x_lo, work->pos_z_lo) & 0xFF;
    if (is_low_hp == 0) {
        zone_mat = k_birkin_g3_leap_zone_mat_a;
    } else {
        zone_mat = k_birkin_g3_leap_zone_mat_b;
    }
    return (zone_mat + (self_zone * 0xB))[pl_zone];
}

void birkin_g3_try_leap_attack(BirkinG3Work *work) {

    u32 hp_thresh;

    if (((BirkinG3TryLeapGameState *)g_game_state)->player_life >= 0) {
        hp_thresh = 0x1C2;
        if (((BirkinG3TryLeapGameState *)g_game_state)->player_flags & 0x20) {
            hp_thresh = 0x177;
        }
        if ((work->sub.leap_cooldown == 0) && (birkin_g3_check_leap_zone(work, (u32)work->life < hp_thresh) == 0) && ((0x1A0 >> (actor_rand_u8() & 0xF)) & 1)) {
            work->state.b.sub_s = 7;
            work->state.h.step_half = 0;
        }
    }
}

void birkin_g3_stagger_flinch(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    BirkinG3SubState *sub = &work->sub;
    switch (work->state.b.step) {
    case BIRKIN_G3_STAGGER_INIT:
        work->state.b.step = 1;
        work->anim_state = 0x04000F00;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        sndmgr_queue_actor_sfx(0xA, work);
        return;
    case BIRKIN_G3_STAGGER_RECOIL:
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        if (work->anim_flags_ptr->w & 0x10000) {
            work->status_flags &= 0x7F;
            if (birkin_g3_check_leap_zone(work, 1) == 0) {
                sub->hit_fx_type = 0;
                work->state.word = 0x01070000;
            } else {
                work->state.hu.step_half_u = 0x200;
            }
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    case BIRKIN_G3_STAGGER_RECOVER:
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
            work->state.word = 0x01020000;
            sub->hit_fx_type = 0;
        }
        actor_apply_local_vel_xz(work, 0);
        break;
    }
}

void birkin_g3_enrage_roar(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    BirkinG3SubState *sub = &work->sub;

    if (work->state.b.step == 0) {
        work->state.b.step = 1U;
        work->sub.combo_flag = 2;
        work->anim_state = 0x06000F00;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        sndmgr_queue_actor_sfx(0xB, work);
        return;
    }
    actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
    if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
        work->state.word = 0x01020000;
        work->status_flags &= 0x7F;
        sub->hit_fx_type = 0;
    }
    actor_apply_local_vel_xz(work, 0);
}

void birkin_g3_damage_dispatch(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {
    if (work->state.b.step == 0) {
        birkin_g3_damage_process((BirkinG3DamageWork *)work, anim_bank_a, anim_bank_b);
    } else {
        birkin_g3_damage_recover(work, anim_bank_a, anim_bank_b);
    }
    birkin_g3_update_screen_shake(work);
}

void birkin_g3_damage_process(BirkinG3DamageWork *work, s32 anim_bank_a, s32 anim_bank_b) {

    SVECTOR sv;
    BirkinG3DamageSub *sub = &work->extra;

    k_birkin_g3_hit_fx_weapon_tbl[work->state.b.b1 - 1](work, anim_bank_a, anim_bank_b);
    sub->blood_spray_state = 2;
    sub->blood_spray_timer = 0;
    if (work->state.b.b1 != 0x10) {
        sndmgr_queue_actor_sfx(2, work);
    }
    if (work->state.b.b1 != 1) {
        u8 a = k_birkin_g3_hit_zone_part_tbl[(u8)(work->hit_zone % 3)];
        u8 b = k_birkin_g3_weapon_fx_type_tbl[work->state.b.b1 - 1];
        sv.vx = 0x12C;
        sv.vy = 0;
        sv.vz = 0;
        birkin_g3_spawn_part_fx_offset(work, a, b, &sv);
        sv.vx = -0x64;
        birkin_g3_spawn_part_fx_offset(work, a, b, &sv);
    }
    if (((BirkinG3DamageGameState *)g_game_state)->player_life < 0x14) {
        work->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + 0x01000000;
        birkin_g3_ai_dispatch(work, anim_bank_a, anim_bank_b);
        return;
    }
    if (sub->fall_phase != 0) {
        work->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + 0x01000000;
        birkin_g3_ai_dispatch(work, anim_bank_a, anim_bank_b);
        return;
    }
    if (sub->hit_fx_type != 0) {
        work->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + 0x01000000;
        birkin_g3_ai_dispatch(work, anim_bank_a, anim_bank_b);
        return;
    }
    {
        s32 thresh = (((BirkinG3DamageGameState *)g_game_state)->player_flags & 0x20) ? 0x1F4 : 0x258;
        if (work->life >= thresh) {
            sub->flinch_meter -= k_birkin_g3_stagger_dmg_hi_hp[work->state.b.b1 - 1];
            if (sub->flinch_meter <= 0) {
                work->extra.turn_trigger_flag = 0;
                sub->flinch_meter = 0x28;
                sub->hit_fx_type = 1;
                work->state.w = 0x01080000;
                work->vel_x = sub->saved_vel_x;
                work->vel_y = sub->saved_vel_y;
                work->vel_z = sub->saved_vel_z;
                sub->saved_sub = work->state.b.b1;
                sub->saved_phase = work->state.b.b2;
                sub->saved_step = work->state.b.b3;
                return;
            }
            work->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + 0x01000000;
            birkin_g3_ai_dispatch((BirkinG3Work *)work, anim_bank_a, anim_bank_b);
            return;
        } else {
            sub->flinch_meter -= k_birkin_g3_stagger_dmg_lo_hp[work->state.b.b1 - 1];
            if (sub->flinch_meter <= 0) {
                work->extra.turn_trigger_flag = 0;
                sub->flinch_meter = 0x28;
                if (work->extra.combo_flag == 0) {
                    sub->hit_fx_type = 1;
                    work->state.w = 0x01090000;
                    work->vel_x = sub->saved_vel_x;
                    work->vel_y = sub->saved_vel_y;
                    work->vel_z = sub->saved_vel_z;
                    sub->saved_sub = work->state.b.b1;
                    sub->saved_phase = work->state.b.b2;
                    sub->saved_step = work->state.b.b3;
                    return;
                }
            }
            work->state.w = (sub->saved_sub << 16) + (sub->saved_phase << 8) + sub->saved_step + 0x01000000;
            birkin_g3_ai_dispatch((BirkinG3Work *)work, anim_bank_a, anim_bank_b);
            return;
        }
    }
}

s32 birkin_g3_damage_recover(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    BirkinG3SubState *sub = &work->sub;

    actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
    if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
        work->state.word = 0x01020000;
        work->status_flags &= 0x7F;
        sub->saved_sub = work->state.h.sub_u;
        sub->saved_phase = work->state.b.step;
        sub->saved_step = work->state.b.sub_step;
    }
    return actor_apply_local_vel_xz(work, 0);
}

void birkin_g3_hit_fx_noop(void) {

}

void birkin_g3_hit_fx_shotgun(BirkinG3Work *work) {
    work->sub.shotgun_blood_flag = 1;
}

void birkin_g3_hit_fx_bullet(BirkinG3Work *work) {

    u8 *p = k_birkin_g3_fx_part_id_tbl;
    u32 r = actor_rand_u8() & 3;
    u32 idx = ((u8)(work->hit_zone % 3) * 4) + r;
    birkin_g3_spawn_part_fx(
        work,
        p[idx],
        k_birkin_g3_weapon_fx_type_tbl[work->state.h.sub_u - 1]
    );
}

void birkin_g3_hit_fx_heavy(BirkinG3Work *work) {

    s32 part_group;
    u32 i;
    u32 count;
    u8 hit_sub;

    hit_sub = work->state.h.sub_u;
    if (hit_sub == 0x10) {
        if (work->sub.grab_cooldown == 0) {
            work->sub.grab_cooldown = 0x1EU;
            goto spawn_heavy_fx;
        }
    } else {
spawn_heavy_fx:
        part_group = (((work->hit_zone % 3) & 0xFF) != 0) * 4;
        if ((hit_sub == 0xA) || (count = 3, (hit_sub == 0x10))) {
            count = 6;
        }
        i = 0;
        if (count != 0) {
            do {
                i += 1;
                birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[(part_group + (actor_rand_u8() & 0xFF)) & 7], 2);
            } while (i < count);
        }
    }
}

void birkin_g3_hit_fx_acid(BirkinG3Work *work) {

    s32 part_group;
    u32 i;

    part_group = (((work->hit_zone % 3) & 0xFF) != 0) * 4;
    if (work->state.b.routine == 2) {
        for (i = 0; i < 3U; i++) {
            birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[part_group + (actor_rand_u8() & 7)], 4);
        }
    } else {
        for (i = 0; i < 4U; i++) {
            birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[part_group + (actor_rand_u8() & 7)], 5);
        }
    }
}

void birkin_g3_hit_fx_rocket(BirkinG3Work *work) {

    if (work->state.b.routine == 2) {
        work->sub.fx_burst_timer = 0xF;
        birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
        birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
    } else {
        work->sub.fx_burst_timer = 0x2D;
        birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
        birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 4);
        birkin_g3_spawn_part_fx(work, k_birkin_g3_fx_part_id_tbl[(actor_rand_u8() & 3) + 8], 8);
    }
}

void birkin_g3_update_blood_spray(BirkinG3BloodWork *work) {

    SVECTOR sv0;
    SVECTOR sv1;
    SVECTOR sv2;
    MATRIX mtx;
    s16 ang;

    switch (work->blood_part_a) {
    case BIRKIN_G3_BLOOD_IDLE:
        break;
    case BIRKIN_G3_BLOOD_START:
        work->blood_part_a = 2;
        work->blood_part_b = 0;
        work->blood_timer = actor_atan2_xz(work->pos_x.h.lo, work->pos_z.h.lo, ((BirkinG3BloodGameState *)g_game_state)->player_pos_x.h.lo, ((BirkinG3BloodGameState *)g_game_state)->player_pos_z.h.lo);
    case BIRKIN_G3_BLOOD_SPRAY:
        sv0.vx = 0;
        ang = work->blood_timer;
        sv0.vz = 0;
        sv0.vy = ang;
        gte_rot_matrix_yxz(&sv0, &mtx);
        sv0.vx = -(work->blood_part_b * 100);
        sv0.vy = 200;
        gte_apply_matrix_sv_asm(&mtx, &sv0, &sv1);

        sv0.vx = -100;
        sv0.vy = -500;
        sv0.vz = 0;
        if ((u8)(work->hit_zone % 3) == 0) {
            sv0.vy = 500;
        }
        gte_apply_matrix_sv_asm(&mtx, &sv0, &sv2);

        {
            BirkinG3BloodPart *p = work->parts;
            sv0.vx = work->pos_x.h.lo + sv1.vx;
            sv0.vy = p[9].world_y_lo + sv1.vy;
            sv0.vz = work->pos_z.h.lo + sv1.vz;
        }
        esp_spawn_basic(((0x65C - (work->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, ang, &k_gte_identity_mtx, &sv0);
        work->blood_part_b++;

        sv0.vx = (sv2.vx + (work->pos_x.h.lo + sv1.vx)) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv0.vz = (sv2.vz + (work->pos_z.h.lo + sv1.vz)) - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((0x65C - (work->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)), ang, &k_gte_identity_mtx, &sv0);
        }
        if (work->blood_part_b == 1) {
            s16 ang2 = ang + 0x800;
            esp_spawn_basic(0x217D0, ang2, &k_gte_identity_mtx, &sv0);
            esp_spawn_basic(0x20C18, ang2, &k_gte_identity_mtx, &sv0);
        }
        work->blood_part_b++;

        sv0.vx = work->pos_x.h.lo + sv1.vx + (u16)sv2.vx * 2;
        sv0.vz = work->pos_z.h.lo + sv1.vz + (u16)sv2.vz * 2;
        esp_spawn_basic(((0x65C - (work->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, ang, &k_gte_identity_mtx, &sv0);
        work->blood_part_b++;

        sv0.vx = (work->pos_x.h.lo + sv1.vx + sv2.vx * 3) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv0.vz = (work->pos_z.h.lo + sv1.vz + sv2.vz * 3) - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((0x65C - (work->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)), ang, &k_gte_identity_mtx, &sv0);
        }
        work->blood_part_b++;

        sv0.vx = work->pos_x.h.lo + sv1.vx + (u16)sv2.vx * 4;
        sv0.vz = work->pos_z.h.lo + sv1.vz + (u16)sv2.vz * 4;
        esp_spawn_basic(((0x65C - (work->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, ang, &k_gte_identity_mtx, &sv0);
        work->blood_part_b++;

        sv0.vx = (work->pos_x.h.lo + sv1.vx + sv2.vx * 5) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv0.vz = (work->pos_z.h.lo + sv1.vz + sv2.vz * 5) - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((0x65C - (work->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)), ang, &k_gte_identity_mtx, &sv0);
        }
        work->blood_part_b++;

        sv0.vx = work->pos_x.h.lo + sv1.vx + sv2.vx * 6;
        sv0.vz = work->pos_z.h.lo + sv1.vz + sv2.vz * 6;
        esp_spawn_basic(((0x65C - (work->blood_part_b * 0x24)) - (actor_rand_u8() & 0xFF)) | 0x10000, ang, &k_gte_identity_mtx, &sv0);
        work->blood_part_b++;

        sv0.vx = (work->pos_x.h.lo + sv1.vx + sv2.vx * 7) - ((actor_rand_u8() & 0xFF) - 0x80);
        sv0.vz = (work->pos_z.h.lo + sv1.vz + sv2.vz * 7) - ((actor_rand_u8() & 0xFF) - 0x80);
        {
            s32 r = actor_rand_u8();
            esp_spawn_basic(((1 - (r & 1)) << 16) | ((0x65C - (work->blood_part_b * 0x1E)) - (actor_rand_u8() & 0xFF)), ang, &k_gte_identity_mtx, &sv0);
        }
        if (work->blood_part_b++ >= 0x11) {
            work->blood_part_a = 0;
        }
        break;
    }
}

s32 birkin_g3_turn_toward_yaw(BirkinG3Work *work, s32 turn_step) {
    s16 diff;
    s32 abs_diff;
    s16 dir_diff;
    s32 abs_wrap;
    u16 cur_yaw;
    s32 cur;
    s32 step;

    cur_yaw = work->yaw;
    diff = work->sub.turn_val.u - (cur_yaw & 0xFFF);
    dir_diff = diff;
    abs_diff = diff;
    if (diff < 0) {
        abs_diff = -diff;
    }
    step = (s16)turn_step;
    if (abs_diff >= step) {
        abs_wrap = diff;
        if (abs_wrap < 0) {
            abs_wrap = -abs_wrap;
        }
        if (abs_wrap >= 0x800) {
            dir_diff = -diff;
        }
        cur = (s16)cur_yaw;
        if (dir_diff > 0) {
            work->yaw = cur + step;
        } else {
            work->yaw = cur - step;
        }
        return 0;
    }
    return 1;
}

#define ABS(x) ((x) < 0 ? -(x) : (x))
void birkin_g3_death_sequence(BirkinG3Actor *work, s32 anim_bank_a, s32 anim_bank_b) {


    switch (work->state.b.step) {
    case BIRKIN_G3_DEATH_INIT: {
        s32 idx;
        u16 val;
        work->state.b.step = 1;
        work->anim.word = 0x04000F00;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        idx = blk_path_find_zone_at_pos(work->pos_x_lo, work->pos_z_lo);
        val = k_birkin_g3_zone_turn_yaw_tbl[idx & 0xFF];
        work->timer = 0x2D;
        work->loop_cnt.u = 2;
        work->turn_val.u = val;
        work->side_flag = (val & 0x3FF) != 0;
        k_birkin_g3_hit_fx_weapon_tbl[(s32)work->state.h.sub_u - 1](work, anim_bank_a, anim_bank_b);
        work->fall_phase = 0;
        sndmgr_queue_actor_sfx(0xA, work);
        work->render_flags |= 1;
        break;
    }
    case BIRKIN_G3_DEATH_STAGGER:
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
            work->state.b.step = 2;
            work->anim.word = 0x02000F00;
            actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
            skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
            work->flags |= 4;
        } else {
            actor_apply_local_vel_xz(work, 0);
        }
        break;
    case BIRKIN_G3_DEATH_WALK_EDGE: {
        s32 diff, ad;
        birkin_g3_turn_toward_yaw(work, 0x10);
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        diff = work->turn_val.s - (work->yaw & 0xFFF);
        if ((work->col_flags & 1) && (({ if (diff < 0) { if (((u32)diff << 1) & 1U) { s32 t0 = work->state.word; s32 t1 = work->header_08; s32 t2 = work->header_0C; s32 t3 = work->header_10; work->anim.word = diff + (t0 ^ t1) + (t2 ^ t3); } ad = -diff; } else { ad = diff; } ad; }) < 0x400)) {
            work->state.b.step = 3;
            work->anim.word = 0x11000F00;
            actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
            skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
            sndmgr_queue_actor_sfx(0xC, work);
        } else {
            actor_trigger_anim_sfx(work);
            actor_apply_local_vel_xz(work, 0);
        }
        break;
    }
    case BIRKIN_G3_DEATH_ALIGN_EDGE:
        birkin_g3_turn_toward_yaw(work, 0x18);
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        actor_apply_local_vel_xz(work, 0);
        if (*work->anim_flags_ptr & 0x10000) {
            work->state.b.step = 4;
            work->anim.word = 0x12000F00;
        }
        break;
    case BIRKIN_G3_DEATH_THRASH:
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
            work->anim.b.blend = 0xF;
        }
        if (*work->anim_flags_ptr & 0x10000) {
            if (--work->loop_cnt.s == 0) {
                work->state.b.step = 5;
                work->anim.word = 0x13000F00;
                work->flags |= 0x4A;
            }
        }
        break;
    case BIRKIN_G3_DEATH_LEAP_START:
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        if (*work->anim_flags_ptr & 0x10000) {
            work->state.b.step = 6;
            work->vel_z = 0xDC;
            work->vel_y = -0x3E8;
            work->loop_cnt.u = 0;
            work->fall_phase = 1;
            work->flags |= 0x400;
        }
        break;
    case BIRKIN_G3_DEATH_FALL_LEDGE: {
        s32 lim;
        if (work->loop_cnt.s == 0) {
            if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
                work->loop_cnt.u = 1;
            }
        }
        actor_apply_local_vel_yz(work, 0, 0);
        work->vel_y += 0xA0;
        lim = (work->side_flag != 0) ? -0x5DC : -0x640;
        if (work->vel_y > 0 && lim < work->pos_y) {
            work->state.b.step = 7;
            work->pos_y = lim;
            work->anim.word = 0x0F000100;
            sndmgr_queue_actor_sfx((work->side_flag != 0) ? 9 : 8, work);
        }
        break;
    }
    case BIRKIN_G3_DEATH_LAND_LEDGE:
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x800) != 0) {
            work->state.b.step = 8;
            work->vel_y = -0x384;
            work->anim.word = 0x14000300;
            sndmgr_queue_actor_sfx(6, work);
            actor_set_defeated_flag(work);
        }
        break;
    case BIRKIN_G3_DEATH_JUMP_OFF:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x400);
        actor_apply_local_vel_yz(work, 0, 0);
        work->vel_y += 0xA0;
        if (work->vel_y >= 0) {
            work->state.b.step = 9;
            sndmgr_queue_actor_sfx(0xE, work);
        }
        break;
    case BIRKIN_G3_DEATH_DESCENT_ANIM:
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x400) != 0) {
            work->state.b.step = 0xA;
        }
        break;
    case BIRKIN_G3_DEATH_DROP_ABYSS:
        work->pos_y -= 0xB4;
        if (work->pos_y < -0x32C8) {
            work->state.b.step = 0xB;
        }
        break;
    case BIRKIN_G3_DEATH_DONE:
        work->state.b.step = 0xC;
        break;
    }
    if (work->state.b.step < 0xCU) {
        if (work->fall_phase == 0) {
            if ((0x8000 >> (actor_rand_u8() & 0xF)) & 1) {
                birkin_g3_spawn_part_fx(work, k_birkin_g3_hit_zone_part_tbl[work->hit_zone % 3U], 0);
            }
        } else if (work->pos_y >= -0x270F && ((0x17E4 >> (actor_rand_u8() & 0xF)) & 1)) {
            birkin_g3_spawn_part_fx(work, 1, 9);
            if ((0x17E4 >> (actor_rand_u8() & 0xF)) & 1) {
                birkin_g3_spawn_part_fx(work, 2, 9);
            }
        }
    }
    birkin_g3_update_screen_shake(work);
}

void birkin_g3_event_dispatch(BirkinG3Work *work) {
    k_birkin_g3_event_state_tbl[work->state.h.sub_u]();
}

void birkin_g3_event_perch_wait(BirkinG3Work *work) {
    if (work->state.b.step == 0) {
        work->state.b.step = 1U;
        work->sub.eye_mode = 1;
        work->sub.eye_step = 1;
        work->anim_state = 0x10130F00;
        work->cutscene_timer = 0;
        work->flags |= 0x400;
        work->render_flags |= 1;
    }
    if (work->cutscene_step == 1) {
        work->state.b.sub_s = 1;
        work->state.h.step_half = 0;
    }
}

void birkin_g3_event_drop_in(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    s16 floor_y;

    switch (work->state.b.step) {
    case BIRKIN_G3_EVT_DROP_INIT:
        work->vel_y = 0x2EE;
        work->state.b.step = 1;
        work->vel_z = 0;
        work->vel_x = 0;
        work->loop_cnt = 0;
        work->flags &= ~0x400;
    case BIRKIN_G3_EVT_DROP_FALL:
        actor_apply_local_vel_yz(work, 0, 0);
        if ((work->pos_y + 0x3B6) >= work->floor_y && work->loop_cnt == 0) {
            sndmgr_queue_actor_sfx(8, work);
            work->loop_cnt = 1;
            work->sub.shake_bit = 0x1D;
            work->sub.shake_timer = 0xA;
        }
        floor_y = work->floor_y;
        if ((work->pos_y + 0xC8) >= floor_y) {
            work->state.b.step = 2;
            work->anim_state = 0x0E000000;
            work->pos_y = floor_y;
            skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        }
        break;
    case BIRKIN_G3_EVT_DROP_LAND:
        if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
            work->state.b.step = 3;
            work->anim_state = 0xF00;
        }
        break;
    case BIRKIN_G3_EVT_DROP_WAIT:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        if (work->cutscene_step == 2) {
            work->state.b.sub_s = 2;
            work->state.hu.step_half_u = 0;
        }
        break;
    }
    birkin_g3_update_screen_shake(work);
}

void birkin_g3_event_slash(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {


    s32 part_id;
    s32 fx_part;
    if (work->state.b.step == 0) {
        work->state.b.step = 1;
        work->anim_state = 0x07000F00;
        actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        work->loop_cnt = 0;
        return;
    }
    actor_extract_anim_root_delta(work, anim_bank_a, anim_bank_b, 0);
    if (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0) {
        work->state.b.sub_s = 3;
        work->state.h.step_half = 0;
    }
    actor_apply_local_vel_xz(work, 0);
    actor_trigger_anim_sfx(work);
    if ((work->anim_flags_ptr->w & 0x10000) && (work->state.b.sub_step == 0)) {
        work->state.b.sub_step = 1;
        sndmgr_queue_actor_sfx(3, work);
        work->loop_cnt = 0xF;
    }
    part_id = ((s16 *)k_birkin_g3_claw_hit_part_tbl)[0];
    fx_part = part_id + 1;
    if (work->loop_cnt != 0) {
        birkin_g3_spawn_part_fx(work, fx_part & 0xFF, 1);
        birkin_g3_spawn_part_fx(work, (part_id + 3) & 0xFF, 1);
        work->loop_cnt -= 1;
    }
    birkin_g3_update_screen_shake(work);
}

void birkin_g3_event_leap_away(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    switch (work->state.b.step) {                              
    case BIRKIN_G3_EVT_LEAP_INIT:
        work->anim_state = 0xF00;
        work->state.b.step = 1U;
        work->vel_y = -0x2EE;
        
    case BIRKIN_G3_EVT_LEAP_WAIT:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        if (work->cutscene_step == 3) {
            work->state.b.step = 2U;
            work->anim_state = 0x0D000F00;
        }
        break;
    case BIRKIN_G3_EVT_LEAP_TAKEOFF:
        skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
        if (work->anim_flags_ptr->w & 0x10000) {
            work->state.b.step = 3U;
            work->loop_cnt = 0;
            work->sub.fall_phase = 1;
            sndmgr_queue_actor_sfx(6, work);
        }
        break;
    case BIRKIN_G3_EVT_LEAP_ASCEND:
        actor_apply_local_vel_yz(work, 0, 0);
        if ((work->loop_cnt == 0) && (skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100) != 0)) {
            work->loop_cnt = 1;
            work->flags |= 0x400;
        }
        if (work->pos_y < -0x2328) {
            work->state.b.sub_s = 4;
            work->state.hu.step_half_u = 0;
        }
        break;
    }
    birkin_g3_update_screen_shake(work);
}

void birkin_g3_event_idle_end(BirkinG3Work *work, s32 anim_bank_a, s32 anim_bank_b) {

    if (work->state.b.step == 0) {
        work->state.b.step = 1U;
        work->anim_state = 0xF00;
    }
    skelanim_step_euler_keyframe(work, anim_bank_a, anim_bank_b, 0x100);
    work->cutscene_timer = 1;
}

void birkin_g3_player_hit_dispatch(BirkinG3PlayerWork *pl, s32 anim_bank_a, s32 anim_bank_b) {
    k_birkin_g3_pl_hit_state_tbl[pl->state.b.sub](pl, anim_bank_b, anim_bank_a);
}

void birkin_g3_player_hit_knockback(BirkinG3KnockbackWork *pl) {

    s32 s2 = pl->anim_bank_a;
    s32 s1 = pl->anim_bank_b;
    s32 a0;

    switch (((u8 *)pl)[6]) {
    case BIRKIN_G3_PLHIT_INIT:
        ((u8 *)pl)[6] = 1;
        pl->vel_x = 600;
        a0 = ((u8 *)pl)[5];
        pl->vel_z = 0;
        pl->vel_y = 0;
        pl->shadow_flags |= 1;
        pl->anim_state = ((a0 + 3) << 24) + 0xF00;
        if (a0 == 0) {
            pl->timer_a = 0x800;
        } else {
            pl->timer_a = 0;
        }
        sndmgr_queue_sfx_3d((((a0 & 1) + 1) << 16) | 0x04000001, &pl->pos_x);
    case BIRKIN_G3_PLHIT_SLIDE:
        if (skelanim_step_euler_keyframe(pl, s2, s1, 0x100) != 0) {
            pl->state = 0x01000000;
            pl->shadow_flags &= ~1;
            pl->damage_cnt &= ~0x80;
        }
        actor_apply_local_vel_xz(pl, pl->timer_a - pl->rot_y);
        pl->vel_x -= 90;
        if (pl->vel_x < 0) {
            pl->vel_x = 0;
        }
        break;
    }
}

void birkin_g3_player_hit_pinned(BirkinG3PlayerWork *pl) {

    s32 bank_a;
    s32 bank_b;
    s32 pin_idx;
    BirkinG3Work *owner;

    bank_a = pl->anim_bank_a;
    bank_b = pl->anim_bank_b;
    if (pl->state.b.step != 0) {
        if (skelanim_step_euler_keyframe(pl, bank_a, bank_b, 0x100) != 0) {
            pl->state.word = 0x01000000;
            pl->render_flags &= 0xFE;
            pl->status_flags &= 0x7F;
            return;
        }
    } else {
        pl->state.b.step = 1U;
        pl->render_flags |= 1;
        pl->anim_state = ((pl->state.b.sub + 1) << 0x18) + 0xF00;
        skelanim_step_euler_keyframe(pl, bank_a, bank_b, 0x100);
        sndmgr_queue_sfx_3d(((pl->timer + 1) << 0x10) | 0x04000001, &pl->pos_x);
    }
    owner = pl->target_actor;
    pin_idx = (owner->anim_flags_ptr->w >> 0x14) & 0xF;
    if (pin_idx != 0) {
        BirkinG3BodyPart *part = &owner->parts[k_birkin_g3_pinned_part_tbl[pin_idx - 1]];
        pl->pos_x = part->pos_x.w;
        pl->pos_z = part->pos_z.w;
    }
}

void birkin_g3_player_dead_exec(BirkinG3PlayerWork *pl, s32 anim_bank_a, s32 anim_bank_b) {


    BirkinG3GrappleOwner *owner;
    u32 i;
    BirkinG3BodyPart *parts;
    BirkinG3BodyPart *part;
    owner = (BirkinG3GrappleOwner *)pl->target_actor;
    switch (pl->state.b.sub) {
    case BIRKIN_G3_PLDEAD_INIT:
        pl->state.b.sub = 1;
        pl->life = -1;
        pl->render_flags |= 1;
        pl->anim_state = ((owner->anim_frame - 1) << 0x10) + 0x06000F00;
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
        pl->yaw += 0x800;
        actor_apply_grapple_offset(pl, anim_bank_a, anim_bank_b, 0);
        pl->yaw -= 0x800;
        pl->state.b.sub += skelanim_step_euler_keyframe(pl, anim_bank_a, anim_bank_b, 0x100);
        break;
    }
    if (pl->anim_flags_ptr->w & 0x10000) {
        birkin_g3_spawn_part_fx((BirkinG3Work *)pl, 8, 0);
        parts = pl->parts;
        parts[8].flags &= ~1;
        if (pl->char_id & 1) {
            for (i = 15; i < 19U; i++) {
                part = &pl->parts[i];
                part->flags &= ~1;
            }
        }
        part = pl->parts;
        part->gib_param = 0x40;
        part->gib_tint = 0x101020;
        part->flags |= 0x80;
        {
            BirkinG3BodyPart *p1 = pl->parts;
            part = &p1[9];
            p1[9].flags |= 0x80;
            part->gib_param = 0x40;
            part->gib_tint = 0x101020;
        }
        {
            BirkinG3BodyPart *p2 = pl->parts;
            part = &p2[13];
            p2[13].flags |= 0x80;
            part->gib_param = 0x40;
            part->gib_tint = 0x101020;
        }
    }
}

void birkin_g3_corpse_noop(void) {

}

void birkin_g3_eye_dispatch(BirkinG3Work *work, BirkinG3SubState *sub) {
    k_birkin_g3_eye_state_tbl[sub->eye_mode]((s32)work, sub);
}

void birkin_g3_eye_track_player(BirkinG3Work *work, BirkinG3SubState *sub) {


    switch (sub->eye_step) {
    case BIRKIN_G3_EYE_TRACK_INIT:
        sub->eye_step = 1;
        g_birkin_g3_eye_uv_target_x = -7;
    case BIRKIN_G3_EYE_TRACK_RIGHT:
        if (birkin_g3_eye_add_x(actor_rand_u8() & 3) > 0) {
            sub->eye_step = 2;
        }
        break;
    case BIRKIN_G3_EYE_TRACK_LEFT:
        if (birkin_g3_eye_add_x((s16)(-(actor_rand_u8() & 3))) < 0) {
            sub->eye_step = 3;
            sub->eye_timer = (actor_rand_u8() & 3) * 0x1E + 1;
        }
        break;
    case BIRKIN_G3_EYE_TRACK_HOLD:
        if (--sub->eye_timer == 0) {
            sub->eye_step = 1;
        }
        break;
    }
    if (actor_calc_turn_step_xz(work, ((BirkinG3EyeTrackGameState *)g_game_state)->player_pos_x, ((BirkinG3EyeTrackGameState *)g_game_state)->player_pos_z, 1) > 0) {
        birkin_g3_eye_add_y(2);
    } else {
        birkin_g3_eye_add_y(-2);
    }
}

void birkin_g3_eye_twitch_random(BirkinG3Work *work, BirkinG3SubState *sub) {

    s16 delta;
    s32 r;
    s32 axis_mask;

    if (sub->eye_timer == 0) {
        delta = (actor_rand_u8() & 7) - 3;
        r = actor_rand_u8() & 3;
        if ((((u32)r << 1) & 1U) != 0) {
            r = r + 1;
        }
        r &= 0xFF;
        axis_mask = r;
        if (axis_mask & 1) {
            birkin_g3_eye_add_x(delta);
        }
        if (axis_mask & 2) {
            birkin_g3_eye_add_y(delta);
        }
        sub->eye_timer = sub->eye_step * (actor_rand_u8() & 7);
    } else {
        sub->eye_timer -= 1;
    }
}

s32 birkin_g3_eye_blink_lid(BirkinG3Work *work, BirkinG3SubState *sub) {
    u8 next_timer;
    BirkinG3BodyPart *part;

    switch (sub->eye_step) {                              
    case BIRKIN_G3_EYE_BLINK_INIT:
        sub->eye_step = 1U;
        sub->eye_timer = 0U;
        
    case BIRKIN_G3_EYE_BLINK_CLOSE:
        next_timer = sub->eye_timer + 1;
        sub->eye_timer = next_timer;
        if ((u32)next_timer >= 9U) {
            sub->eye_step = 2U;
            sub->eye_timer = 8U;
        }
        break;
    case BIRKIN_G3_EYE_BLINK_OPEN:
        next_timer = sub->eye_timer - 1;
        sub->eye_timer = next_timer;
        if (!next_timer) {
            sub->eye_mode = 0;
            sub->eye_step = 0U;
            sub->eye_timer = 0U;
        }
        break;
    }
    part = &work->parts[11];
    part->morph_data->slots[0].weight = (s16)(sub->eye_timer << 9);
    return morph_anim_eval_part_and_bones(work, (s32)part);
}

s32 birkin_g3_eye_add_x(s32 delta) {
    g_birkin_g3_eye_uv_target_x += delta;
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

s32 birkin_g3_eye_add_y(s32 delta) {
    s8 next_y;

    next_y = (u8) g_birkin_g3_eye_uv_target_y + delta;
    g_birkin_g3_eye_uv_target_y = next_y;
    if (next_y >= 9) {
        g_birkin_g3_eye_uv_target_y = 8;
        return 1;
    }
    if (next_y < -8) {
        g_birkin_g3_eye_uv_target_y = -8;
        return -1;
    }
    return 0;
}

void birkin_g3_update_chest_morph(BirkinG3Work *work, BirkinG3SubState *sub) {
    u16 next_phase;
    BirkinG3BodyPart *part;

    if (sub->chest_paused == 0) {
        switch (sub->chest_state) {                          
        case BIRKIN_G3_CHEST_INIT:
            sub->chest_state = 1U;
            sub->chest_phase = 0U;
            break;
        case BIRKIN_G3_CHEST_INFLATE:
            next_phase = sub->chest_phase + 0x200;
            sub->chest_phase = next_phase;
            if ((s16)next_phase >= 0x2801) {
                sub->chest_phase = 0x2800U;
                sub->chest_state = 2U;
            }
            break;
        case BIRKIN_G3_CHEST_DEFLATE:
            next_phase = sub->chest_phase - 0x800;
            sub->chest_phase = next_phase;
            if ((s16)next_phase < 0) {
                sub->chest_phase = 0U;
                sub->chest_state = 1U;
            }
            break;
        }
        part = &work->parts[2];
        if ((s16)sub->chest_phase < 0x1000) {
            part->morph_data->slots[1].weight = 0;
            part->morph_data->slots[2].weight = (s16)(0x1000 - sub->chest_phase);
        } else {
            part->morph_data->slots[1].weight = (s16)(sub->chest_phase - 0x1000);
            part->morph_data->slots[2].weight = 0;
        }
        morph_anim_eval_part_and_bones(work, part, work);
    }
}

void birkin_g3_spawn_part_fx(BirkinG3Work *work, s32 part_idx, u8 fx_idx) {

    SVECTOR sv;
    s32 yaw_to_pl;
    u32 fx_flags;
    u32 hi;
    BirkinG3BodyPart *part;
    BirkinG3PartFxEntry *entry;

    entry = &((BirkinG3PartFxEntry *)k_birkin_g3_esp_def_tbl)[fx_idx];
    yaw_to_pl = (s16)actor_atan2_xz(work->pos_x_lo, work->pos_z_lo, ((BirkinG3PartFxPlayer *)g_player_actor)->pos_x_lo, ((BirkinG3PartFxPlayer *)g_player_actor)->pos_z_lo);
    part = &work->parts[part_idx & 0xFF];
    fx_flags = entry->b0;
    hi = fx_flags & 0x7F;
    if (!(fx_flags & 0x80)) {
        sv.vx = part->pos_x.s.lo;
        sv.vy = part->pos_y.s.lo;
        sv.vz = part->pos_z.s.lo;
        esp_spawn_basic((hi << 0x18) | ((entry->b1 + entry->h2) << 0x10) | entry->h4, yaw_to_pl, &k_gte_identity_mtx, &sv);
    } else {
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0x12C;
        esp_spawn_basic((hi << 0x18) | ((entry->b1 + entry->h2) << 0x10) | entry->h4, yaw_to_pl, part->mtx, &sv);
    }
}

void birkin_g3_spawn_part_fx_offset(BirkinG3PartFxOffsetWork *work, u8 part_idx, u8 fx_idx, SVECTOR *offset) {

    SVECTOR sv;
    BirkinG3PartFxOffsetEntry *e;
    s32 ang;
    BirkinG3PartFxOffsetPart *p;
    u8 fx_flags;
    s32 id;

    e = &((BirkinG3PartFxOffsetEntry *)k_birkin_g3_esp_def_tbl)[fx_idx];
    ang = (s16)actor_atan2_xz(work->x, work->z, ((BirkinG3PartFxOffsetWork *)g_player_actor)->x, ((BirkinG3PartFxOffsetWork *)g_player_actor)->z);
    p = &work->parts[part_idx];
    fx_flags = e->a;
    id = fx_flags & 0x7F;
    if (!(fx_flags & 0x80)) {
        sv.vx = p->world_x_lo + offset->vx;
        sv.vy = p->world_y_lo + offset->vy;
        sv.vz = p->world_z_lo + offset->vz;
        esp_spawn_basic((id << 24) | ((e->b + e->c) << 16) | e->d, ang, &k_gte_identity_mtx, &sv);
    } else {
        esp_spawn_basic((id << 24) | ((e->b + e->c) << 16) | e->d, ang, p->world_mtx, offset);
    }
}

void birkin_g3_set_player_damage(s32 hit_dir) {

    BirkinG3PlayerStateWork *p = (BirkinG3PlayerStateWork *)g_player_actor;
    p->routine = 2;
    p->sub = (s8)(hit_dir + 2);
    p->phase = 0;
    p->step = 0;
}

void birkin_g3_set_player_special_hit(BirkinG3SpecialSourceWork *work, s32 base_sub, s32 hemi_dir) {

    s32 x;
    ((BirkinG3PlayerSpecialWork *)g_player_actor)->target_actor = work;
    x = work->grapple_anim_a;
    ((BirkinG3PlayerSpecialWork *)g_player_actor)->state = 0x05000000;
    ((BirkinG3PlayerSpecialWork *)g_player_actor)->grapple_anim_a = x;
    ((BirkinG3PlayerSpecialWork *)g_player_actor)->grapple_anim_b = work->grapple_anim_b;
    ((u8 *)(BirkinG3PlayerSpecialWork *)g_player_actor)[5] = base_sub + hemi_dir;
}

void birkin_g3_set_player_dead(void) {

    BirkinG3PlayerStateWork *p = (BirkinG3PlayerStateWork *)g_player_actor;
    p->routine = 3;
    p->sub = 0;
    p->phase = 0;
    p->step = 0;
}

s32 birkin_g3_check_claw_hit(BirkinG3ClawHitWork *work, s32 attack_idx) {

    BirkinG3ClawHitWork *pl;
    BirkinG3ClawHitPart *p;
    s32 idx;
    s32 dy;

    pl = (BirkinG3ClawHitWork *)g_player_actor;
    idx = attack_idx * 2;
    p = &work->parts[k_birkin_g3_claw_hit_part_tbl[idx]];
    if (!(pl->damage_cnt & 0x80) && pl->life >= 0) {
        if (actor_within_xz_dist(&pl->pos_x, &p->world_x, k_birkin_g3_claw_hit_part_tbl[idx + 1])) {
            dy = work->pos_y - p->world_y;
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

s32 birkin_g3_apply_slash_hit(BirkinG3Work *work, s32 attack_idx) {


    BirkinG3BodyPart *part;

    if (birkin_g3_check_claw_hit((BirkinG3ClawHitWork *)work, attack_idx) != 0) {
        if (pl_apply_damage(0x14, 0) != 2) {
            part = &work->parts[3];
            ((BirkinG3SlashHitWork *)g_player_actor)->timer_a = actor_atan2_xz(part->pos_x.s.lo, part->pos_z.s.lo, ((BirkinG3SlashHitWork *)g_player_actor)->pos_x_lo, ((BirkinG3SlashHitWork *)g_player_actor)->pos_z_lo);
            if (work->sub.fall_phase == 0) {
                birkin_g3_set_player_special_hit((BirkinG3SpecialSourceWork *)work, 0, actor_same_facing_hemi(work, (BirkinG3SlashHitWork *)g_player_actor) & 0xFF);
            } else {
                birkin_g3_set_player_damage(actor_same_facing_hemi(work, (BirkinG3SlashHitWork *)g_player_actor) & 0xFF);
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

s32 birkin_g3_apply_combo_hit(void *work, s32 attack_idx) {

    if (birkin_g3_check_claw_hit(work, attack_idx) != 0) {
        if (pl_apply_damage((attack_idx & 2) ? 0xA : 0x14, 0) != 2) {
            BirkinG3ComboHitPlayer *p = (BirkinG3ComboHitPlayer *)g_player_actor;
            if (attack_idx != 0) {
                birkin_g3_set_player_special_hit(work, 2, actor_same_facing_hemi(work, p) & 0xFF);
            } else {
                birkin_g3_set_player_damage((actor_same_facing_hemi(work, p) + 2) & 0xFF);
            }
            pad_rumble_add_small(8, 0);
            pad_rumble_add_large(8, 0xFA, 4);
            p->timer_a = attack_idx & 1;
            return 1;
        }
        birkin_g3_set_player_dead();
        return -1;
    }
    return 0;
}

s32 birkin_g3_check_part_wall(BirkinG3Work *work, s32 part_idx, s32 radius) {
    return sca_check_actor_collision(&work->parts[part_idx].pos_x.w, radius, 1 << work->floor_no, 0x400);
}

void birkin_g3_update_eye_uv(s32 work, s32 eye_part) {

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
        actor_scroll_part_tex_uv(eye_part, dy, dx, g_em_eyeball_tex_slot);
    }
}

s32 birkin_g3_set_part_morph(BirkinG3Work *work, s32 part_idx, s32 slot_idx, s32 weight) {
    BirkinG3BodyPart *part = &work->parts[part_idx];

    ((BirkinG3MorphData *)(slot_idx + (BirkinG3MorphSlot *)part->morph_data))->slots[0].weight = (s16)weight;
    return morph_anim_eval_part_and_bones(work, (s32)part);
}

void birkin_g3_update_screen_shake(BirkinG3Work *work) {

    u8 next_timer;
    BirkinG3SubState *sub = &work->sub;

    if (sub->shake_timer != 0) {
        ((BirkinG3ShakeGameState *)g_game_state)->sys_flags_a |= (0x80000000U >> sub->shake_bit);
        next_timer = sub->shake_timer - 1;
        sub->shake_timer = next_timer;
        if (!next_timer) {
            ((BirkinG3ShakeGameState *)g_game_state)->sys_flags_a &= ~8;
            ((BirkinG3ShakeGameState *)g_game_state)->sys_flags_a &= ~4;
        }
    }
}
