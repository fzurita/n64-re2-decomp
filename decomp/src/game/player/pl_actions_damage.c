/* Merged Pure-C TU: ovl01/game/ovl01_mod_128 (3 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef enum PlTurnStep {
    PL_TURN_INIT = 0,
    PL_TURN_STEP = 1
} PlTurnStep;

typedef enum PlPickupStep {
    PL_PICKUP_INIT        = 0,
    PL_PICKUP_REACH       = 1,
    PL_PICKUP_OPEN_PROMPT = 2,
    PL_PICKUP_STAND_INIT  = 4,
    PL_PICKUP_STAND_UP    = 5,
    PL_PICKUP_DONE        = 6
} PlPickupStep;

typedef enum PlStairsStep {
    PL_STAIRS_INIT        = 0,
    PL_STAIRS_ALIGN_YAW   = 1,
    PL_STAIRS_ENTRY_INIT  = 2,
    PL_STAIRS_ENTRY_STEP  = 3,
    PL_STAIRS_MID_STEPS   = 4,
    PL_STAIRS_EXIT_STEP   = 5,
    PL_STAIRS_SETTLE_INIT = 6,
    PL_STAIRS_SETTLE_STEP = 7
} PlStairsStep;

typedef enum PlClimbUpStep {
    PL_CLIMB_UP_INIT        = 0,
    PL_CLIMB_UP_ALIGN_YAW   = 1,
    PL_CLIMB_UP_MANTLE_INIT = 2,
    PL_CLIMB_UP_MANTLE_RUN  = 3,
    PL_CLIMB_UP_DONE        = 4
} PlClimbUpStep;

typedef enum PlClimbDownStep {
    PL_CLIMB_DN_INIT         = 0,
    PL_CLIMB_DN_STEP_OFF     = 1,
    PL_CLIMB_DN_FALL_INIT    = 2,
    PL_CLIMB_DN_FALLING      = 3,
    PL_CLIMB_DN_LAND_INIT    = 4,
    PL_CLIMB_DN_LAND_RECOVER = 5,
    PL_CLIMB_DN_DONE         = 6
} PlClimbDownStep;

typedef enum PlPushStep {
    PL_PUSH_INIT         = 0,
    PL_PUSH_ALIGN_YAW    = 1,
    PL_PUSH_BRACE_INIT   = 2,
    PL_PUSH_BRACE_ANIM   = 3,
    PL_PUSH_SHOVE_INIT   = 4,
    PL_PUSH_SHOVE_LOOP   = 5,
    PL_PUSH_RELEASE_ANIM = 6,
    PL_PUSH_DONE         = 7
} PlPushStep;

typedef enum PlAutoWalkStep {
    PL_AUTOWALK_INIT      = 0,
    PL_AUTOWALK_ALIGN_YAW = 1,
    PL_AUTOWALK_WALK      = 2
} PlAutoWalkStep;

typedef enum PlFlinchStep {
    PL_FLINCH_INIT = 0,
    PL_FLINCH_PLAY = 1,
    PL_FLINCH_DONE = 2
} PlFlinchStep;

typedef enum PlKnockdownBackStep {
    PL_KDBACK_LAUNCH_INIT   = 0,
    PL_KDBACK_SLIDE_BACK    = 1,
    PL_KDBACK_RECOVER_INIT  = 2,
    PL_KDBACK_RECOVER_SLIDE = 3,
    PL_KDBACK_DONE          = 4,
    PL_KDBACK_WALL_HIT_INIT = 5,
    PL_KDBACK_WALL_HIT_PLAY = 6,
    PL_KDBACK_DOWN_INIT     = 7,
    PL_KDBACK_DOWN_STRUGGLE = 8,
    PL_KDBACK_RISE_INIT     = 9,
    PL_KDBACK_RISE_ROLL     = 10,
    PL_KDBACK_RISE_STAND    = 11
} PlKnockdownBackStep;

typedef enum PlKnockdownFrontStep {
    PL_KDFRONT_FALL_INIT     = 0,
    PL_KDFRONT_FALL_SLIDE    = 1,
    PL_KDFRONT_DOWN_INIT     = 2,
    PL_KDFRONT_DOWN_STRUGGLE = 3,
    PL_KDFRONT_RISE_INIT     = 4,
    PL_KDFRONT_RISE_ROLL     = 5,
    PL_KDFRONT_RISE_STAND    = 6
} PlKnockdownFrontStep;

typedef enum PlDeathCollapseStep {
    PL_DEATH_COLLAPSE_INIT = 0,
    PL_DEATH_COLLAPSE_FALL = 1,
    PL_DEATH_COLLAPSE_DONE = 2
} PlDeathCollapseStep;

typedef enum PlBloodPoolStep {
    PL_BLOOD_INIT   = 0,
    PL_BLOOD_EXPAND = 1
} PlBloodPoolStep;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    u8 pad19A60[0x1A];
    u16 footstep_snd_flg;
} PlGameStateTurn;
typedef struct {
    u8 pad0[0x1060];
    u8 left_foot_mtx[0x18];
    s32 left_foot_y;
    u8 pad107C[0x44C];
    u8 right_foot_mtx[0x18];
    s32 right_foot_y;
} PlTurnPartsWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x5F];
    s16 rot_y;
    u8 pad68[0x140];
    s16 climb_rot_y;
    u8 pad1AA[0x36];
    s32 spd_x;
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1EC;
    s8 turn_dir;
    u8 pad1EE[0x26];
    u32 *keyframe_flg_ptr;
    u8 pad218[4];
    s32 prim_anim_tbl;
    s32 prim_anim_data;
    u8 pad224[0x10];
    PlTurnPartsWork *parts;
} PlTurnWork;
typedef struct {
    u8 pad0[0x1E9];
    u8 move_cnt;
} PlTurnFrameView;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    s32 game_status_flg1;
} PlGameStatePickup;
typedef struct {
    u8 be_flg;
    u8 pad1[0x43];
    s32 pad_trigger;
} PlGameLoopCtrl;
typedef struct {
    u8 pad0[4];
    union {
        s32 w;
        u8 b[4];
    } routine_u;
    u8 pad8[0x1D8];
    s32 spd_x;
    s32 spd_z;
    s32 anim_ctrl;
} PlPickupWork;
typedef struct {
    s16 x, y, z, pad;
} SVec4;
typedef struct {
    u8 pad0[0x14];
    void *col_or_at_y;
} PlStairsColData;
typedef struct {
    u8 pad0[0x4C];
    s32 x, y, z;
} PlStairsPartWork;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct {
            u8 b4, b5, routine_2, b7;
        } s;
    } routine_u;
    u8 pad8[0xC];
    u8 mat14[0x18E];
    u8 step_flg;
    u8 pad1A3[0x45];
    union {
        s32 w;
        u8 b[4];
    } anim_ctrl;
    u8 pad1EC[8];
    s16 step_yaw;
    union {
        s16 h;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } step_cnt_u;
    u8 pad1F8[0xE];
    s8 step_phase;
    u8 pad207;
    PlStairsColData *col_obj_ptr;
    u8 pad20C[8];
    s32 *keyframe_flg_ptr;
    u8 pad218[4];
    s32 prim_anim_tbl;
    s32 prim_anim_data;
    u8 pad224[8];
    s32 wpn_anim_tbl;
    s32 wpn_anim_data;
    PlStairsPartWork *parts;
    u8 pad238[0x37];
    u8 dmg_type_flg;
    u8 pad270[0x3E];
    u16 stair_end_y;
} PlStairsWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    u8 pad19A60[0x1A];
    u16 footstep_snd_flg;
} PlGameStateStairs;
typedef struct {
    s32 x, y, z;
} Vec3i;
typedef struct {
    s32 be_flg;
    u8 pad_04;
    s8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 actor_id;
    u8 actor_type;
    u8 pad_0A[0x22];
    s32 pos_y;
    u8 pad_30[0x36];
    u16 rot_y;
    u8 pad_68[0x13A];
    u8 step_flg;
    u8 pad_1A3[5];
    s16 climb_rot_y;
    u8 pad_1AA[0x36];
    s16 spd_x;
    u8 pad_1E2[6];
    union {
        struct {
            s8 move_no;
            u8 move_cnt;
            s8 blend_flg;
            u8 anim_sub_flg;
        } b;
        u32 w;
    } anim;
    u8 pad_1EC[0x28];
    s32 *keyframe_flg_ptr;
    u8 pad_218[4];
    s32 prim_anim_tbl;
    s32 prim_anim_data;
    u8 pad_224[8];
    s32 wpn_anim_tbl;
    s32 wpn_anim_data;
    u8 pad_234[0x2A];
    s16 climb_base_y;
    u8 pad_260[0xF];
    u8 dmg_type_flg;
    u8 pad_270[0x10];
    s32 climb_target_ptr;
} PlClimbUpWork;
typedef struct {
    u8 pad_0[0x19A5C];
    s32 game_status_flg;
    u8 pad_19A60[0x1A];
    u16 footstep_snd_flg;
} PlGameStateClimbUp;
typedef struct {
    u32 be_flg;
    u8 pad04[1];
    u8 routine_1;
    u8 routine_2;
    u8 routine_3;
    u8 actor_id;
    u8 actor_type;
    u8 pad0A[0x1E];
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } pos_x;
    s32 pos_y;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } pos_z;
    u8 pad34[0xF0];
    s32 omodel_col_ptr;
    u8 pad128[0xE];
    u16 omodel_half_w;
    u8 pad138[2];
    u16 omodel_half_d;
    u8 pad13C[0x66];
    u8 step_flg;
    u8 pad1A3[5];
    s16 climb_rot_y;
    u8 pad1AA[0xA];
    u16 col_ofs_x;
    u16 col_ofs_z;
    u8 pad1B8[0x28];
    s16 spd_x;
    u8 pad1E2[2];
    s16 spd_z;
    u8 pad1E6[2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_ctrl;
    u8 pad1EC[8];
    s16 step_yaw;
    u8 pad1F6[0x11];
    s8 climb_cnt;
    u8 pad208[0x24];
    s32 wpn_anim_tbl;
    s32 wpn_anim_data;
    u8 pad234[0x2A];
    s16 climb_base_y;
    u8 pad260[0xF];
    u8 dmg_type_flg;
    u8 pad270[0x10];
    void *climb_target_ptr;
    u8 pad284[0xE4];
} PlClimbDownWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    u8 pad19A60[0x1A];
    u16 footstep_snd_flg;
    u8 pad19A7C[0x74CC];
    PlClimbDownWork *cur_climb_omodel;
} PlGameStateClimbDown;
typedef struct {
    u8 pad0[0x18210];
    s8 push_input_x;
    s8 push_input_y;
    u8 pad18212[0x184A];
    u32 game_status_flg;
    u8 pad19A60[0x7A2E];
    u8 push_active_flg;
} PlGameStatePush;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad7[0x21];
    s32 pos_x[3];
    u8 pad34[0x1B4];
    u8 anim_ctrl;
    u8 move_cnt;
    u8 blend_flg;
} PlPushInputWork;
typedef struct {
    u8 pad0[4];
    u32 routine_word;
    u8 actor_id;
    u8 pad09[0x1F];
    s32 pos_x[3];
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x178];
    s16 spd_x;
    u8 pad1E2[2];
    s16 spd_z;
    u8 pad1E6[2];
    u32 anim_ctrl;
    u8 pad1EC[1];
    s8 turn_dir;
    u8 pad1EE[0x26];
    u32 *keyframe_flg_ptr;
    u8 pad218[4];
    s32 prim_anim_tbl;
    s32 prim_anim_data;
} PlPushAnimWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad07[0x1E2];
    u8 move_cnt;
} PlPushFrameView;
typedef struct {
    u8 pad0[0x19A7A];
    u16 footstep_snd_flg;
} PlGameStatePushSfx;
typedef struct {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x66 - 8];
    u16 rot_y;
    u8 pad68[0x1E8 - 0x68];
    u32 anim_ctrl;
    u8 pad1EC[0x1F4 - 0x1EC];
    s16 step_yaw;
    u8 pad1F6[0x214 - 0x1F6];
    u32 *keyframe_flg_ptr;
    u8 pad218[4];
    s32 prim_anim_tbl;
    s32 prim_anim_data;
    u8 pad224[0x26F - 0x224];
    u8 dmg_type_flg;
} PlAutoWalkWork;
typedef struct {
    u8 pad0[0x19A5C];
    u32 game_status_flg;
    u8 pad19A60[0x19A7A - 0x19A60];
    u16 footstep_snd_flg;
} PlGameStateAutoWalk;
typedef struct {
    u8 pad[0x19A5C];
    s32 game_status_flg;
} PlGameStateDmg;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    u8 pad1[0x19E];
    s32 ext_anim_tbl;
    u8 pad2[0x70];
    s32 ext_anim_data;
} PlDmgDispatchWork;
typedef struct {
    s32 be_flg;
    union {
        s32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x[3];
    u8 pad34[0x1AC];
    s32 spd_x;
    s16 spd_z;
    u8 pad1E6[2];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 anim_frame;
            u8 blend_flg;
            u8 mplay_flg;
        } b;
    } anim_ctrl;
    u8 pad1EC[4];
    u16 hp;
    u8 pad1F2[0x6A];
    u8 dmg_flg;
    u8 pad25D[0x12];
    u8 dmg_type_flg;
} PlFlinchWork;
typedef struct {
    u8 pad0[4];
    u16 radius_x;
    u16 radius_z;
} PlBloodShadowSlot;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    u8 pad06[0x1EE];
    u16 timer;
    u8 pad1F6[0x12];
    PlBloodShadowSlot *shadow_slot;
} PlBloodPoolActor;
typedef struct {
    s32 color_val;
} PlGameStateBloodColor;
typedef struct {
    s32 be_flg;
    union {
        s32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x178];
    s32 ext_anim_tbl;
    u8 pad1A8[4];
    s32 sca_flg;
    u8 pad1B0[0x30];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    s16 spd_rot_y;
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 anim_frame;
            u8 blend_flg;
            u8 mplay_flg;
        } b;
    } anim_ctrl;
    u8 pad1EC[6];
    s16 max_hp;
    s16 step_yaw;
    u8 pad1F6[0x22];
    s32 ext_anim_data;
    u8 pad21C[8];
    s32 sec_anim_tbl;
    s32 sec_anim_data;
    u8 pad22C[0x30];
    u8 dmg_flg;
    u8 pad25D[0x12];
    u8 dmg_type_flg;
} PlKnockdownBackWork;
typedef struct {
    u32 be_flg;
    u32 routine_word;
    u8 pad08[0x20];
    s32 pos_x[3];
    u8 pad34[0x170];
    s32 ext_anim_tbl;
    u8 pad1A8[0x38];
    s16 spd_x;
    s16 spd_y;
    s16 spd_z;
    u8 pad1E6[2];
    u32 anim_ctrl;
    u8 pad1EC[6];
    s16 max_hp;
    s16 step_yaw;
    u8 pad1F6[0x22];
    s32 ext_anim_data;
    u8 pad21C[8];
    s32 sec_anim_tbl;
    s32 sec_anim_data;
    u8 pad22C[0x30];
    u8 dmg_flg;
    u8 pad25D[0x12];
    u8 dmg_type_flg;
} PlKnockdownFrontWork;
typedef struct {
    u8 pad0[6];
    u8 routine_2;
    u8 pad07[0x1E2];
    u8 move_cnt;
    u8 blend_flg;
} PlKnockdownFrameView;
typedef struct {
    u8 pad0[0x19C6A];
    u8 wpn_equip_id;
} PlGameStateKnockdown;
typedef struct {
    u8 pad[0x19A5C];
    s32 game_status_flg;
} PlGameStateDeath;
typedef struct PlGrabbedActor PlGrabbedActor;
typedef void (*PlGrabbedHandlerFn)(PlGrabbedActor *, s32, s32);
typedef struct {
    u8 pad0[8];
    u8 actor_id;
} PlGrabberActor;
struct PlGrabbedActor {
    u32 be_flg;
    u8 pad0[0x224 - 4];
    s32 sec_anim_tbl;
    s32 sec_anim_data;
    u8 pad1[0x250 - 0x22C];
    PlGrabberActor *grabber_ptr;
};
typedef struct {
    u8 pad0[0x18298];
    PlGrabbedHandlerFn grab_handler_tbl[64];
    u8 pad1[0x19A5C - 0x18298 - 64 * 4];
    u32 game_status_flg;
} PlGameStateGrabbed;
typedef struct PlSpecDeathActor {
    s32 be_flg;
    u8 pad0[0x220];
    s32 sec_anim_tbl;
    s32 sec_anim_data;
    u8 pad1[0x24];
    u8 *grabber_ptr;
} PlSpecDeathActor;
typedef struct {
    u8 pad0[0x18398];
    void (*spec_death_handler_tbl[64])(PlSpecDeathActor *, s32, s32);
    u8 pad1[0x19A5C - 0x18398 - 64 * 4];
    s32 game_status_flg;
} PlGameStateSpecDeath;
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flg_0;
} PlGameStateDmgCheck;
typedef struct {
    u8 pad0[0x1F0];
    u16 hp;
    s16 max_hp;
    u8 pad1[0x26F - 0x1F4];
    u8 dmg_type_flg;
} PlDamageHpWork;
typedef struct {
    u8 pad0[0x1F0];
    u16 hp;
    u16 max_hp;
    u8 pad1[0xA];
    s16 heal_cap_hp;
} PlHealHpWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} PlMuzzleSvec;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[4];
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } routine_word;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } actor_id;
    union {
        s32 l;
        struct {
            u16 h;
            u16 l;
        } w;
    } cam_eye_z;
    s32 cam_at_x;
    s32 col_or_at_y;
    s32 cam_at_z;
    u8 pad1C[4];
} CamEntry;
typedef struct {
    u8 pad0[0x24];
    CamEntry *cam_table;
} StageInfo;
typedef struct {
    u8 pad0[0x1827C];
    StageInfo *stage_info;
    u8 pad18280[0x17F6];
    u8 cur_cam_idx;
    u8 pad19A77[0x7B85];
    s16 screen_flash_timer;
} PlGameStateMuzzle;
typedef struct {
    u8 pad0[0x1AA];
    u16 status_flg;
} PlMuzzleFlashActor;
typedef struct {
    u8 pad0[0x38];
    MATRIX world_mtx;
} WeaponMat;
typedef struct {
    u8 pad0[2];
    s16 ofs_y;
    s16 routine_word;
    u8 pad6[2];
} WpnOff;

extern s16 k_pl_turn_anim_ids[];
extern u8 g_stat_work_screen_mode;
extern PlGameLoopCtrl g_gameloop_ctrl;
extern Vec3i g_pl_stairs_target_pos;
extern PlClimbDownWork g_omodel_array[];
extern s8 k_analog_stick_deadzone_pos_y;
extern s32 g_analog_stick_mag;
extern s16 k_pl_walk_anim_ids[];
extern void (*k_pl_damage_state_table[])(void *, s32, s32);
extern void (*k_pl_death_state_table[])(void *, s32, s32);
extern MATRIX k_gte_identity_mtx;
extern u8 k_pl_muzzle_flash_wpn_types[];
extern WpnOff k_pl_muzzle_flash_offsets[];

extern void actor_apply_local_vel_yz(PlStairsWork *, s32, s32);
extern void actor_turn_toward_yaw(PlStairsWork *, s32, s32);
extern s32 actor_calc_turn_step_yaw(PlStairsWork *, s32, s32);
extern void gte_apply_matrix_sv_asm(void *, SVec4 *, SVec4 *);
extern s32 col_point_vs_omodel(void *, PlClimbDownWork *, u16, s32);
extern void omodel_update_bounds(PlClimbDownWork *);
extern s32 sca_query_floor_ceil_y(void *, u16, s32, s32);
extern f32 fmath_rsqrtf(f32);
extern void pad_rumble_reset_all(void);
extern void re2_memset(void *, s32, s32);
extern s32 actor_check_struggle_input(void);
extern s32 shadow_set_slot_color();
extern void gte_vec_normalize(VECTOR *, VECTOR *);
extern void gte_apply_matrix_asm(MATRIX *, PlMuzzleSvec *, VECTOR *);

extern u8 g_game_state[];
extern u8 g_player_actor[];

extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern u8 actor_rand_u8(void);
extern void analog_cam_update_yaw(void);
extern void col_pull_inside_omodel(void *, void *, s32, s32);
extern void esp_spawn_basic(u32, s32, void *, void *);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_play_footstep_sfx(s32, s32, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern void wpn_spawn_water_splash_ring(void *);

void pl_anim_turn(PlTurnWork *player) {
    SVECTOR sv;
    PlTurnPartsWork *p;
    u32 bits;

    switch (player->routine_2) {
    case PL_TURN_INIT:
        {
            s32 v = k_pl_turn_anim_ids[player->turn_dir];
            player->routine_2 = 1;
            player->spd_x = 0;
            player->spd_z = 0;
            player->anim_ctrl = (v << 24) + 0x700;
            ((PlGameStateTurn *)g_game_state)->game_status_flg &= ~0x80;
            ((PlGameStateTurn *)g_game_state)->game_status_flg &= ~0x40;
        }
    case PL_TURN_STEP:
        skelanim_step_euler_keyframe(player, player->prim_anim_tbl, player->prim_anim_data, 0x200);
        bits = *player->keyframe_flg_ptr;
        if (bits & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((bits & 0x2000) >> 13) * 3) + 4, player);
            ((PlGameStateTurn *)g_game_state)->footstep_snd_flg |= 2;
        }
        if (player->climb_rot_y != 0 && (((PlTurnFrameView *)player)->move_cnt & 1)) {
            p = player->parts;
            sv.vx = 0;
            sv.vy = 300;
            sv.vz = 0;
            if (player->climb_rot_y < p->left_foot_y + 300) {
                esp_spawn_basic((actor_rand_u8() * 4 + 0x60C) | 0x1A000000, player->rot_y, p->left_foot_mtx, &sv);
            }
            p = player->parts;
            if (player->climb_rot_y < p->right_foot_y + 300) {
                esp_spawn_basic((actor_rand_u8() * 4 + 0x60C) | 0x1A000000, player->rot_y, p->right_foot_mtx, &sv);
            }
        }
        break;
    }
}

void pl_input_item_pickup_noop(void) {
}

void pl_anim_item_pickup(PlPickupWork *player, s32 anim_tbl, s32 anim_data) {
    switch (player->routine_u.b[2]) {
    case PL_PICKUP_INIT:
        player->anim_ctrl = 0x06000700;
        player->routine_u.b[2] = 1;
        player->spd_x = 0;
        ((PlGameStatePickup *)g_game_state)->game_status_flg |= 0xC0;
    case PL_PICKUP_REACH:
        player->routine_u.b[2] += skelanim_step_euler_keyframe(player, anim_tbl, anim_data, 0x200);
        break;
    case PL_PICKUP_OPEN_PROMPT:
        g_stat_work_screen_mode = 2;
        ((PlGameStatePickup *)g_game_state)->game_status_flg |= 0x8000;
        g_gameloop_ctrl.be_flg = 1;
        g_gameloop_ctrl.pad_trigger = ((PlGameStatePickup *)g_game_state)->game_status_flg1;
        player->routine_u.b[2] = 3;
        break;
    case PL_PICKUP_STAND_INIT:
        player->anim_ctrl = 0x06000700;
        player->routine_u.b[2] = 5;
    case PL_PICKUP_STAND_UP:
        player->routine_u.b[2] += skelanim_step_euler_keyframe(player, anim_tbl, anim_data, 0x10200);
        break;
    case PL_PICKUP_DONE:
        analog_cam_update_yaw();
        player->routine_u.w = 0x01000000;
        ((PlGameStatePickup *)g_game_state)->game_status_flg &= ~0x80;
        ((PlGameStatePickup *)g_game_state)->game_status_flg &= ~0x40;
        break;
    }
}

void pl_input_stairs_noop(void) {
}

void pl_anim_stairs(PlStairsWork *player) {
    u8 tbl[2] = { 0, 3 };
    SVec4 step_ofs;
    PlStairsPartWork *p;
    s32 flags;
    step_ofs.pad = 0;
    step_ofs.z = 0;
    step_ofs.y = 0;
    step_ofs.x = 0;

    switch (player->routine_u.s.routine_2) {
        case PL_STAIRS_INIT:
            player->anim_ctrl.w = 0x700;
            player->routine_u.s.routine_2 = 1;
            ((PlGameStateStairs *)g_game_state)->game_status_flg |= 0x40;
            player->dmg_type_flg |= 0x80;
            player->be_flg |= 4;
        case PL_STAIRS_ALIGN_YAW:
            actor_turn_toward_yaw(player, player->step_yaw, 0x50);
            if (actor_calc_turn_step_yaw(player, player->step_yaw, 0x28) == 0) {
                player->routine_u.s.routine_2 = 2;
                actor_turn_toward_yaw(player, player->step_yaw, 0x50);
            }
            skelanim_step_euler_keyframe(player, player->prim_anim_tbl, player->prim_anim_data, 0x200);
            break;
        case PL_STAIRS_ENTRY_INIT:
            player->anim_ctrl.w = (tbl[player->step_phase] << 24) + 0x300;
            player->routine_u.s.routine_2 = 3;
            player->step_flg += player->step_cnt_u.b.lo;
            if (player->step_phase != 0) {
                player->step_flg = player->step_flg - (player->step_cnt_u.b.lo << 1);
            }
            player->col_obj_ptr->col_or_at_y = &g_pl_stairs_target_pos;
            player->step_yaw = 0;
        case PL_STAIRS_ENTRY_STEP:
            actor_extract_anim_root_delta(player, player->wpn_anim_tbl, player->wpn_anim_data, 0);
            if (skelanim_step_euler_keyframe(player, player->wpn_anim_tbl, player->wpn_anim_data, 0x400) != 0) {
                player->routine_u.s.routine_2 = 4;
                player->anim_ctrl.w = (tbl[player->step_phase] + 1) << 24;
                if (--player->step_cnt_u.h == 0) {
                    player->routine_u.s.routine_2 = 5;
                    player->anim_ctrl.w = (tbl[player->step_phase] + 2) << 24;
                }
            }
            actor_apply_local_vel_yz(player, 0, 0);
            if (player->step_phase == 0) {
                player->step_yaw -= 0x14;
                player->stair_end_y += 0x14;
                if (player->step_yaw < -0xC8) {
                    player->step_yaw = -0xC8;
                    player->stair_end_y = 0xC8;
                }
            } else {
                player->step_yaw += 0x14;
                player->stair_end_y += 0x14;
                if (player->step_yaw > 0xC8) {
                    player->step_yaw = 0xC8;
                    player->stair_end_y = 0xC8;
                }
            }
            step_ofs.x = player->step_yaw;
            goto do_xform;
        case PL_STAIRS_MID_STEPS:
            actor_extract_anim_root_delta(player, player->wpn_anim_tbl, player->wpn_anim_data, 0);
            if (skelanim_step_euler_keyframe(player, player->wpn_anim_tbl, player->wpn_anim_data, 0x200) != 0) {
                if (--player->step_cnt_u.h == 0) {
                    player->routine_u.s.routine_2 = 5;
                    player->anim_ctrl.w = (tbl[player->step_phase] + 2) << 24;
                }
            }
            goto case45_tail;
        case PL_STAIRS_EXIT_STEP:
            actor_extract_anim_root_delta(player, player->wpn_anim_tbl, player->wpn_anim_data, 0);
            if (skelanim_step_euler_keyframe(player, player->wpn_anim_tbl, player->wpn_anim_data, 0x200) != 0) {
                player->routine_u.s.routine_2 = 6;
            }
case45_tail:
            actor_apply_local_vel_yz(player, 0, 0);
            step_ofs.x = 0xC8;
            if (player->step_phase == 0) {
                step_ofs.x = -0xC8;
            }
do_xform:
            gte_apply_matrix_sv_asm(player->mat14, &step_ofs, &step_ofs);
            p = player->parts;
            g_pl_stairs_target_pos.x = step_ofs.x + p->x;
            g_pl_stairs_target_pos.y = step_ofs.y + p->y;
            g_pl_stairs_target_pos.z = step_ofs.z + p->z;
            break;
        case PL_STAIRS_SETTLE_INIT:
            player->anim_ctrl.w = 0x700;
            player->routine_u.s.routine_2 = 7;
            player->step_yaw = 0xC8;
            if (player->step_phase == 0) {
                player->step_yaw = -0xC8;
            }
        case PL_STAIRS_SETTLE_STEP:
            if (player->step_phase != 0) {
                player->step_yaw -= 0x32;
                player->stair_end_y -= 0x32;
                if (player->step_yaw < 0) {
                    player->step_yaw = 0;
                    player->stair_end_y = 0;
                }
            } else {
                player->step_yaw += 0x32;
                player->stair_end_y -= 0x32;
                if (player->step_yaw > 0) {
                    player->step_yaw = 0;
                    player->stair_end_y = 0;
                }
            }
            step_ofs.x = player->step_yaw;
            gte_apply_matrix_sv_asm(player->mat14, &step_ofs, &step_ofs);
            p = player->parts;
            g_pl_stairs_target_pos.x = step_ofs.x + p->x;
            g_pl_stairs_target_pos.y = step_ofs.y + p->y;
            g_pl_stairs_target_pos.z = step_ofs.z + p->z;
            actor_extract_anim_root_delta(player, player->prim_anim_tbl, player->prim_anim_data, 0);
            skelanim_step_euler_keyframe(player, player->prim_anim_tbl, player->prim_anim_data, 0x200);
            actor_apply_local_vel_xz(player, 0);
            if (player->anim_ctrl.b[1] >= 0xAU) {
                player->be_flg &= ~8;
                analog_cam_update_yaw();
                player->routine_u.w = 0x01000000;
                ((PlGameStateStairs *)g_game_state)->game_status_flg &= ~0x40;
                player->dmg_type_flg &= ~0x80;
                player->be_flg &= ~4;
                player->col_obj_ptr->col_or_at_y = &player->parts->x;
            }
            break;
    }

    flags = *player->keyframe_flg_ptr;
    if (flags & 0x4000) {
        sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, player);
        ((PlGameStateStairs *)g_game_state)->footstep_snd_flg |= 4;
    }
}

void pl_input_climb_up_noop(void) {
}

void pl_anim_climb_up(PlClimbUpWork *player) {
    switch (player->routine_3) {
    case PL_CLIMB_UP_INIT:
        player->routine_3 = 1;
        player->anim.b.move_no = 6;
        if (player->routine_2 & 2) {
            player->anim.b.move_no = 7;
        }
        player->anim.b.blend_flg = 7;
        player->anim.b.move_cnt = 0;
        player->anim.w = 0x700;
        player->spd_x = 0x32;
        ((PlGameStateClimbUp *)g_game_state)->game_status_flg |= 0x40;
        player->be_flg |= 4;
    case PL_CLIMB_UP_ALIGN_YAW:
        skelanim_step_euler_keyframe(player, player->prim_anim_tbl, player->prim_anim_data, 0x200);
        if (player->rot_y & 0x200) {
            player->rot_y += (player->rot_y >> 2) & 0xFF;
        } else {
            player->rot_y -= (player->rot_y >> 2) & 0xFF;
        }
        if (!(player->rot_y & 0x3E0)) {
            player->rot_y &= 0xFF00;
            player->routine_3 = 2;
            if (player->routine_2 & 2) {
                player->routine_1 = 9;
                player->routine_3 = 0;
            }
        }
        return;
    case PL_CLIMB_UP_MANTLE_INIT:
        player->routine_3 = 3;
        player->anim.b.move_no = 6;
        player->anim.b.blend_flg = 3;
    case PL_CLIMB_UP_MANTLE_RUN:
        if (player->climb_target_ptr != 0) {
            col_pull_inside_omodel(g_player_actor, (void *)player->climb_target_ptr, player->actor_type << 8, 4);
        }
        if (player->anim.b.move_cnt == 0x11) {
            player->dmg_type_flg |= 0x80;
            player->step_flg++;
            player->be_flg |= 8;
        }
        if (player->actor_id != 0xF) {
            if (player->anim.b.move_cnt == 0x1D) {
                player->spd_x = 0x3E8;
                actor_apply_local_vel_xz(player, 0);
                player->pos_y -= 0x708;
                player->climb_base_y -= 0x708;
            }
            if (player->anim.b.move_cnt == 0x31) {
                player->dmg_type_flg &= 0x7F;
                player->be_flg &= ~4;
                player->be_flg &= ~8;
            }
        } else {
            if (player->anim.b.move_cnt == 0x39) {
                if (actor_rand_u8() & 3) {
                    player->anim.w = 0x06560500;
                }
            }
            if (player->anim.b.move_cnt == 0x63) {
                player->spd_x = 0x224;
                actor_apply_local_vel_xz(player, 0);
                player->pos_y -= 0x708;
                player->climb_base_y -= 0x708;
            }
            if (player->anim.b.move_cnt == 0x77) {
                player->dmg_type_flg &= 0x7F;
                player->be_flg &= ~4;
                player->be_flg &= ~8;
            }
        }
        player->routine_3 += skelanim_step_euler_keyframe(player, player->wpn_anim_tbl, player->wpn_anim_data, 0x400);
        if (player->climb_rot_y < player->climb_base_y) {
            if (player->anim.b.move_cnt < 0xF && (player->anim.b.move_cnt & 1)) {
                wpn_spawn_water_splash_ring(player);
            }
        }
        break;
    case PL_CLIMB_UP_DONE:
        if (player->climb_target_ptr != 0) {
            col_pull_inside_omodel(g_player_actor, (void *)player->climb_target_ptr, player->actor_type << 8, 0x3E8);
        }
        player->routine_1 = 0;
        player->routine_2 = 0;
        player->routine_3 = 0;
        ((PlGameStateClimbUp *)g_game_state)->game_status_flg &= ~0x40;
        return;
    }
    if (*player->keyframe_flg_ptr & 0x4000) {
        sndmgr_play_footstep_sfx(1, (((u32)(*player->keyframe_flg_ptr & 0x2000) >> 13) * 3) + 4, player);
        ((PlGameStateClimbUp *)g_game_state)->footstep_snd_flg |= 4;
    }
}

void pl_input_climb_down_noop(void) {
}

void pl_anim_climb_down(PlClimbDownWork *player) {
    PlClimbDownWork *p;

    switch (player->routine_3) {
    case PL_CLIMB_DN_INIT:
        player->routine_3 = 1;
        player->anim_ctrl.w = 0x07000700;
        player->be_flg |= 4;
    case PL_CLIMB_DN_STEP_OFF:
        player->routine_3 += skelanim_step_euler_keyframe(player, player->wpn_anim_tbl, player->wpn_anim_data, 0x200);
        if (player->actor_id != 0xF) {
            if (player->anim_ctrl.b.b1 == 0xE) {
                player->routine_3 = 2;
            }
        } else {
            if (player->anim_ctrl.b.b1 == 0x1A) {
                player->routine_3 = 2;
            }
        }
        break;
    case PL_CLIMB_DN_FALL_INIT:
        player->routine_3 = 3;
        player->anim_ctrl.w = 0x08000000;
        player->spd_x = 0x3E8;
        player->step_yaw = 0;
        player->dmg_type_flg |= 0x80;
        player->step_yaw = 5;
        player->pos_y += 0x226;
        if (player->actor_id == 0xF) {
            player->spd_x = 0x258;
            player->step_yaw = 3;
            player->pos_y -= 0x190;
        }
        player->spd_z = 0;
        actor_apply_local_vel_xz(player, 0);
        player->climb_cnt = 0;
        player->step_flg--;
        player->col_ofs_x = player->pos_x.w.l;
        player->col_ofs_z = player->pos_z.w.l;
    case PL_CLIMB_DN_FALLING:
        player->pos_y += player->step_yaw++ * 30;
        player->climb_base_y = sca_query_floor_ceil_y(&player->pos_x, player->omodel_half_w, 0x8000, 0);
        player->step_flg = player->pos_y / -1800;
        for (p = g_omodel_array; p < ((PlGameStateClimbDown *)g_game_state)->cur_climb_omodel; p++) {
            if (p->be_flg & 1) {
                if (!(p->be_flg & 2)) {
                    omodel_update_bounds(p);
                    if (col_point_vs_omodel(&player->pos_x, p, player->omodel_half_w, 0) != 0) {
                        if (player->climb_base_y == p->omodel_col_ptr - p->omodel_half_d) {
                            player->climb_target_ptr = p;
                            break;
                        }
                    }
                }
            }
        }
        if (player->climb_target_ptr != NULL) {
            col_pull_inside_omodel(g_player_actor, (void *)player->climb_target_ptr, player->actor_type << 8, 0x30);
        }
        skelanim_step_euler_keyframe(player, player->wpn_anim_tbl, player->wpn_anim_data, 0x200);
        if (player->climb_rot_y < player->climb_base_y) {
            if (player->climb_cnt == 0) {
                player->climb_cnt = -0x7B;
            }
        }
        if (player->climb_cnt & 0x7F) {
            player->climb_cnt--;
            wpn_spawn_water_splash_ring(player);
        }
        if (player->climb_base_y - 0x12C < player->pos_y) {
            player->routine_3 = 4;
            pad_rumble_add_small(1, 0);
            pad_rumble_add_large(6, 0x96, 0);
        }
        break;
    case PL_CLIMB_DN_LAND_INIT:
        player->routine_3 = 5;
        player->anim_ctrl.b.b0 = 9;
        if ((player->routine_2 & 0xC) >= 5) {
            player->anim_ctrl.b.b0 = 7;
        }
        player->pos_y = player->climb_base_y;
        player->dmg_type_flg &= 0x7F;
        player->anim_ctrl.b.b1 = 4;
        player->anim_ctrl.b.b2 = 7;
        player->be_flg &= ~4;
        sndmgr_play_footstep_sfx(1, 4, player);
        ((PlGameStateClimbDown *)g_game_state)->footstep_snd_flg |= 4;
    case PL_CLIMB_DN_LAND_RECOVER:
        if (player->anim_ctrl.b.b1 == 6) {
            sndmgr_play_footstep_sfx(1, 7, player);
        }
        player->step_flg = player->pos_y / -1800;
        if (player->climb_target_ptr != NULL) {
            col_pull_inside_omodel(g_player_actor, (void *)player->climb_target_ptr, player->actor_type << 8, 0x30);
        }
        player->routine_3 += skelanim_step_euler_keyframe(player, player->wpn_anim_tbl, player->wpn_anim_data, 0x200);
        break;
    case PL_CLIMB_DN_DONE:
        ((PlGameStateClimbDown *)g_game_state)->game_status_flg &= ~0x40;
        if (player->climb_target_ptr != NULL) {
            col_pull_inside_omodel(g_player_actor, (void *)player->climb_target_ptr, player->actor_type << 8, 0x3E8);
        }
        player->routine_1 = 0;
        player->routine_2 = 0;
        player->routine_3 = 0;
        break;
    }
}

void pl_input_push_object(PlPushInputWork *player, s32 pad_input) {
    s32 val;

    if (((PlGameStatePush *)g_game_state)->push_active_flg < 2) {
        val = ((PlGameStatePush *)g_game_state)->push_input_y;
    } else {
        s32 x = ((PlGameStatePush *)g_game_state)->push_input_x;
        s32 xx = x * x;
        f32 f;
        val = ((PlGameStatePush *)g_game_state)->push_input_y;
        f = (f32)(xx + val * val);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        val = g_analog_stick_mag;
    }
    if ((!(pad_input & 0x10) && k_analog_stick_deadzone_pos_y >= val) || !(((PlGameStatePush *)g_game_state)->game_status_flg & 0x2000)) {
        if (player->routine_2 == 5) {
            player->routine_2 = 6;
            player->anim_ctrl = 7;
            player->move_cnt = 0;
            player->blend_flg = 7;
            sndmgr_queue_sfx_3d(0x02000001, player->pos_x);
            pad_rumble_reset_all();
        }
    }
}

void pl_anim_push_object(PlPushAnimWork *player, s32 anim_tbl, s32 anim_data) {
    u32 flags;

    switch (((PlPushFrameView *)player)->routine_2) {
    case PL_PUSH_INIT:
        ((PlPushFrameView *)player)->routine_2 = 1;
        player->anim_ctrl = (k_pl_walk_anim_ids[player->turn_dir] << 24) + 0x700;
    case PL_PUSH_ALIGN_YAW:
        flags = *player->keyframe_flg_ptr;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(1, (((u32)(flags & 0x2000) >> 13) * 3) + 4, player);
            ((PlGameStatePushSfx *)g_game_state)->footstep_snd_flg |= 4;
        }
        skelanim_step_euler_keyframe(player, player->prim_anim_tbl, player->prim_anim_data, 0x200);
        if (player->rot_y & 0x200) {
            player->rot_y += (player->rot_y >> 2) & 0xFF;
        } else {
            player->rot_y -= (player->rot_y >> 2) & 0xFF;
        }
        if (!(player->rot_y & 0x3E0)) {
            player->rot_y &= 0xFF00;
            ((PlPushFrameView *)player)->routine_2 = 2;
        }
        break;
    case PL_PUSH_BRACE_INIT:
        ((PlPushFrameView *)player)->routine_2 = 3;
        player->anim_ctrl = 0x07000700;
    case PL_PUSH_BRACE_ANIM:
        ((PlPushFrameView *)player)->routine_2 += skelanim_step_euler_keyframe(player, anim_tbl, anim_data, 0x200);
        break;
    case PL_PUSH_SHOVE_INIT:
        ((PlPushFrameView *)player)->routine_2 = 5;
        player->anim_ctrl = 0x08000700;
    case PL_PUSH_SHOVE_LOOP:
        if (((PlPushFrameView *)player)->move_cnt == 1) {
            sndmgr_queue_sfx_3d(0x02040001, player->pos_x);
            pad_rumble_add_small(2, 0);
            pad_rumble_add_large(3, 150, 0);
            pad_rumble_add_ramp(20, 150, 0, 3);
        }
        skelanim_step_euler_keyframe(player, anim_tbl, anim_data, 0x200);
        if (player->actor_id == 15) {
            player->spd_x = 5;
        }
        if (*player->keyframe_flg_ptr & 0x2000) {
            if (player->actor_id != 15) {
                actor_pin_foot_ik_anchor(player, 1, 0);
            } else {
                actor_pin_foot_ik_anchor(player, 1, 1);
            }
        }
        player->spd_z = 0;
        actor_apply_local_vel_xz(player, 0);
        break;
    case PL_PUSH_RELEASE_ANIM:
        ((PlPushFrameView *)player)->routine_2 += skelanim_step_euler_keyframe(player, anim_tbl, anim_data, 0x10200);
        break;
    case PL_PUSH_DONE:
        analog_cam_update_yaw();
        player->routine_word = 0x01000000;
        break;
    }
}

void pl_input_auto_walk_noop(void) {
}

void pl_anim_auto_walk(PlAutoWalkWork *player) {
    u8 step_anim_ids[2] = { 0, 3 };
    u8 work_buf[8];
    u32 flg;

    re2_memset(work_buf, 0, 8);

    switch (player->routine.b.r2) {
    case PL_AUTOWALK_INIT:
        player->anim_ctrl = 0x700;
        player->routine.b.r2 = 1;
        ((PlGameStateAutoWalk *)g_game_state)->game_status_flg |= 0x40;
        player->dmg_type_flg |= 0x80;
    case PL_AUTOWALK_ALIGN_YAW:
        if (player->rot_y & 0x200) {
            player->rot_y += (player->rot_y >> 2) & 0xFF;
        } else {
            player->rot_y -= (player->rot_y >> 2) & 0xFF;
        }
        if (!(player->rot_y & 0x3E0)) {
            player->rot_y &= 0xFF00;
            player->routine.b.r2 = 2;
            player->step_yaw = 45;
        }
        skelanim_step_euler_keyframe(player, player->prim_anim_tbl, player->prim_anim_data, 0x200);
        break;
    case PL_AUTOWALK_WALK:
        actor_extract_anim_root_delta(player, player->prim_anim_tbl, player->prim_anim_data, 0);
        skelanim_step_euler_keyframe(player, player->prim_anim_tbl, player->prim_anim_data, 0x200);
        if (--player->step_yaw == -1) {
            analog_cam_update_yaw();
            player->routine.word = 0x01000000;
        }
        actor_apply_local_vel_xz(player, 0);
        break;
    }

    flg = *player->keyframe_flg_ptr;
    if (flg & 0x4000) {
        sndmgr_play_footstep_sfx(0, (((flg & 0x2000) >> 13) * 3) + 4, player);
        ((PlGameStateAutoWalk *)g_game_state)->footstep_snd_flg |= 2;
    }
}

void pl_state_damage_dispatch(PlDmgDispatchWork *player) {
    ((PlGameStateDmg *)g_game_state)->game_status_flg |= 0x40;
    k_pl_damage_state_table[player->routine_1](player, player->ext_anim_tbl, player->ext_anim_data);
}

void pl_dmg_flinch_light(PlFlinchWork *player, s32 anim_tbl, s32 anim_data) {
    u8 step;

    step = player->routine.b.r2;
    switch (step) {
    case PL_FLINCH_INIT:
        player->anim_ctrl.word = 0x05000300;
        player->routine.b.r2 = 1U;
        player->spd_x = 0;
        player->spd_z = 0;
        player->dmg_type_flg |= 0x80;
        if (player->routine.b.r1 == 0) {
            sndmgr_queue_sfx_3d(0x04000001, player->pos_x);
        } else {
            sndmgr_queue_sfx_3d(0x04010001, player->pos_x);
        }
        player->dmg_flg |= 0x12;
        player->be_flg &= ~4;
    case PL_FLINCH_PLAY:
        player->routine.b.r2 += skelanim_step_euler_keyframe(player, anim_tbl, anim_data, 0x400);
        return;
    case PL_FLINCH_DONE:
        analog_cam_update_yaw();
        player->routine.word = 0x01000000;
        player->dmg_type_flg = 0U;
        player->dmg_flg &= 0xED;
        player->hp |= 2;
        return;
    }
}

void pl_dmg_flinch_knockback(PlFlinchWork *player, s32 anim_tbl, s32 anim_data) {
    u8 step = player->routine.b.r2;

    switch (step) {
    case PL_FLINCH_INIT:
        player->routine.b.r2 = 1;
        player->spd_z = 0;
        player->anim_ctrl.word = (((player->routine.b.r1 & 1) + 3) << 24) + 0x300;
        player->spd_x = ((player->routine.b.r1 & 1) * 400) - 200;
        player->dmg_type_flg |= 0x80;
        sndmgr_queue_sfx_3d((((player->routine.b.r1 & 1) + 1) << 16) | 0x04000001, player->pos_x);
        player->dmg_flg |= 0x12;
        player->be_flg &= ~4;
    case PL_FLINCH_PLAY:
        if (player->anim_ctrl.b.blend_flg != 0) {
            actor_apply_local_vel_xz(player, 0);
        }
        player->routine.b.r2 += skelanim_step_euler_keyframe(player, anim_tbl, anim_data, 0x400);
        return;
    case PL_FLINCH_DONE:
        analog_cam_update_yaw();
        player->routine.word = 0x01000000;
        player->dmg_type_flg = 0;
        player->dmg_flg &= 0xED;
        player->hp |= 2;
        return;
    }
}

void pl_dmg_knockdown_back(PlKnockdownBackWork *player) {
    switch (player->routine.b.r2) {
    case PL_KDBACK_LAUNCH_INIT:
        player->anim_ctrl.word = 0x02000300;
        player->routine.b.r2 = 1;
        player->spd_x = -800;
        player->spd_y = 0;
        player->spd_z = 0;
        player->dmg_type_flg |= 0x80;
        player->dmg_flg |= 0x12;
        sndmgr_queue_sfx_3d(0x04010001, &player->pos_x);
        player->be_flg &= ~4;
        /* fallthrough */
    case PL_KDBACK_SLIDE_BACK:
        if (player->anim_ctrl.b.blend_flg == 0) {
            player->routine.b.r2 = 2;
        }
        actor_apply_local_vel_xz(player, 0);
        skelanim_step_euler_keyframe(player, player->sec_anim_tbl, player->sec_anim_data, 0x400);
        player->spd_x += 150;
        if (player->sca_flg & 1) {
            player->routine.b.r2 = 5;
        }
        break;
    case PL_KDBACK_RECOVER_INIT:
        player->anim_ctrl.word = 0x03000300;
        player->routine.b.r2 = 3;
        sndmgr_queue_sfx_3d(0x022A0001, &player->pos_x);
        /* fallthrough */
    case PL_KDBACK_RECOVER_SLIDE:
        actor_apply_local_vel_xz(player, 0);
        player->routine.b.r2 += skelanim_step_euler_keyframe(player, player->sec_anim_tbl, player->sec_anim_data, 0x400);
        player->spd_x += 15;
        if (player->spd_x > 0) {
            player->spd_x = 0;
        }
        break;
    case PL_KDBACK_DONE:
        analog_cam_update_yaw();
        player->routine.word = 0x01000000;
        player->dmg_type_flg = 0;
        player->dmg_flg &= 0xED;
        break;
    case PL_KDBACK_WALL_HIT_INIT:
        player->anim_ctrl.word = 0x300;
        player->routine.b.r2 = 6;
        sndmgr_queue_sfx_3d(0x02290001, &player->pos_x);
        sndmgr_queue_sfx_3d(0x04020001, &player->pos_x);
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, 250, 0);
        /* fallthrough */
    case PL_KDBACK_WALL_HIT_PLAY:
        player->routine.b.r2 += skelanim_step_euler_keyframe(player, player->sec_anim_tbl, player->sec_anim_data, 0x400);
        break;
    case PL_KDBACK_DOWN_INIT:
        player->anim_ctrl.word = 0x04000300;
        player->routine.b.r2 = 8;
        player->step_yaw = 30;
        if (player->max_hp < 150) {
            player->step_yaw = 60;
        }
        if (player->max_hp < 70) {
            player->step_yaw += 50;
        }
        if (player->max_hp < 30) {
            player->step_yaw += 50;
        }
        if (player->max_hp == 0) {
            player->step_yaw += 100;
        }
        /* fallthrough */
    case PL_KDBACK_DOWN_STRUGGLE:
        {
            s32 dmg;
            skelanim_step_euler_keyframe(player, player->sec_anim_tbl, player->sec_anim_data, 0x10400);
            dmg = actor_check_struggle_input() * 5 + 1;
            player->step_yaw -= dmg;
            if (player->step_yaw < 0) {
                player->routine.b.r2 = 9;
            }
        }
        break;
    case PL_KDBACK_RISE_INIT:
        player->anim_ctrl.word = 0x01000300;
        player->routine.b.r2 = 10;
        player->dmg_type_flg = 0;
        /* fallthrough */
    case PL_KDBACK_RISE_ROLL:
        if (skelanim_step_euler_keyframe(player, player->sec_anim_tbl, player->sec_anim_data, 0x400) != 0) {
            player->routine.b.r2 = 11;
            player->anim_ctrl.word = 0x06000300;
        }
        break;
    case PL_KDBACK_RISE_STAND:
        if (skelanim_step_euler_keyframe(player, player->ext_anim_tbl, player->ext_anim_data, 0x10400) != 0) {
            player->routine.b.r2 = 4;
        }
        break;
    }
}

void pl_dmg_knockdown_front(PlKnockdownFrontWork *player) {
    switch (((PlKnockdownFrameView *)player)->routine_2) {
    case PL_KDFRONT_FALL_INIT:
        player->anim_ctrl = 0x05000300;
        ((PlKnockdownFrameView *)player)->routine_2 = 1;
        player->spd_x = 400;
        player->spd_y = 0;
        player->spd_z = 0;
        player->dmg_type_flg |= 0x80;
        player->dmg_flg |= 0x12;
        sndmgr_queue_sfx_3d(0x04020001, player->pos_x);
        player->be_flg &= ~4;
    case PL_KDFRONT_FALL_SLIDE:
        if (((PlKnockdownFrameView *)player)->move_cnt == 5 &&((PlGameStateKnockdown *)g_game_state)->wpn_equip_id == 3) {
            sndmgr_queue_sfx_3d(0x04020001, player->pos_x);
        }
        actor_apply_local_vel_xz(player, 0);
        ((PlKnockdownFrameView *)player)->routine_2 += skelanim_step_euler_keyframe(player, player->sec_anim_tbl, player->sec_anim_data, 0x400);
        if (((PlKnockdownFrameView *)player)->blend_flg != 0) {
            player->spd_x -= 20;
        } else {
            player->spd_x -= 50;
        }
        if (player->spd_x < 0) {
            player->spd_x = 0;
        }
        break;
    case PL_KDFRONT_DOWN_INIT:
        player->anim_ctrl = 0x04000300;
        ((PlKnockdownFrameView *)player)->routine_2 = 3;
        player->step_yaw = 30;
        if (player->max_hp < 150) {
            player->step_yaw = 60;
        }
        if (player->max_hp < 70) {
            player->step_yaw += 50;
        }
        if (player->max_hp < 30) {
            player->step_yaw += 50;
        }
        if (player->max_hp == 0) {
            player->step_yaw += 100;
        }
    case PL_KDFRONT_DOWN_STRUGGLE:
        skelanim_step_euler_keyframe(player, player->sec_anim_tbl, player->sec_anim_data, 0x10400);
        {
            s32 d = actor_check_struggle_input() * 3 + 1;
            player->step_yaw -= d;
        }
        if (player->step_yaw < 0) {
            ((PlKnockdownFrameView *)player)->routine_2 = 4;
        }
        break;
    case PL_KDFRONT_RISE_INIT:
        player->anim_ctrl = 0x01000300;
        ((PlKnockdownFrameView *)player)->routine_2 = 5;
        player->dmg_type_flg = 0;
    case PL_KDFRONT_RISE_ROLL:
        if (skelanim_step_euler_keyframe(player, player->sec_anim_tbl, player->sec_anim_data, 0x400) != 0) {
            ((PlKnockdownFrameView *)player)->routine_2 = 6;
            player->anim_ctrl = 0x06000300;
        }
        break;
    case PL_KDFRONT_RISE_STAND:
        if (skelanim_step_euler_keyframe(player, player->ext_anim_tbl, player->ext_anim_data, 0x10400) != 0) {
            analog_cam_update_yaw();
            player->routine_word = 0x01000000;
            player->dmg_type_flg = 0;
            player->dmg_flg &= 0xED;
        }
        break;
    }
}

void pl_state_death_dispatch(PlDmgDispatchWork *player) {
    ((PlGameStateDeath *)g_game_state)->game_status_flg |= 0x40;
    k_pl_death_state_table[player->routine_1](player, player->ext_anim_tbl, player->ext_anim_data);
}

void pl_death_collapse(PlFlinchWork *player, s32 anim_tbl, s32 anim_data) {
    u8 step;

    step = player->routine.b.r2;
    switch (step) {                              
    case PL_DEATH_COLLAPSE_INIT:
        player->anim_ctrl.word = 0x02000700;
        player->routine.b.r2 = 1U;
        player->spd_x = 0;
        player->spd_z = 0;
        player->dmg_type_flg |= 0x80;
        sndmgr_queue_sfx_3d(0x04030001, player->pos_x);
        player->dmg_flg = 1;
        pad_rumble_add_small(3, 0);
        pad_rumble_add_large(8, 0xC8, 0);
        pad_rumble_add_ramp(0x5A, 0xC8, 0, 8);
        
    case PL_DEATH_COLLAPSE_FALL:
        player->routine.b.r2 += skelanim_step_euler_keyframe(player, anim_tbl, anim_data, 0x200);
        break;
    case PL_DEATH_COLLAPSE_DONE:
        player->routine.word = 0x07000000;
        break;
    }
    if (player->anim_ctrl.b.blend_flg == 0) {
        actor_pin_foot_ik_anchor(player, 0, 1);
    }
}

void pl_state_grabbed_dispatch(PlGrabbedActor *player) {
    ((PlGameStateGrabbed *)g_game_state)->game_status_flg |= 0x40;
    player->be_flg &= ~4;
    ((PlGameStateGrabbed *)g_game_state)->grab_handler_tbl[player->grabber_ptr->actor_id - 0x10](player, player->sec_anim_tbl, player->sec_anim_data);
}

void pl_state_special_death_dispatch(PlSpecDeathActor *player) {
    ((PlGameStateSpecDeath *)g_game_state)->game_status_flg |= 0x40;
    player->be_flg &= ~4;
    ((PlGameStateSpecDeath *)g_game_state)->spec_death_handler_tbl[player->grabber_ptr[8] - 0x10](player, player->sec_anim_tbl, player->sec_anim_data);
}

void pl_state_blood_pool(PlBloodPoolActor *player) {
    u16 rem_timer;
    u8 step;
    PlBloodShadowSlot *slot;

    step = player->routine_1;
    slot = player->shadow_slot;
    switch (step) {                              
    case PL_BLOOD_INIT:
        player->routine_1 = 1U;
        shadow_set_slot_color(slot, ((PlGameStateBloodColor *)g_game_state)->color_val);
        player->timer = 0x3CU;
        
    case PL_BLOOD_EXPAND:
        slot->radius_x += 8;
        slot->radius_z += 8;
        rem_timer = player->timer - 1;
        player->timer = rem_timer;
        if ((s16) rem_timer == -1) {
            player->routine_1 = 2U;
        }
        return;
    }
}

s32 pl_apply_damage(s32 dmg, s32 non_lethal) {
    PlDamageHpWork *p = ((PlDamageHpWork *)g_player_actor);

    if (dmg < 41) {
        dmg += dmg >> 1;
    }
    p->max_hp -= dmg;
    if (non_lethal == 1) {
        if (p->max_hp < 0) {
            p->max_hp = 0;
            p->hp |= 0x1000;
            return 1;
        }
        return 0;
    } else if (non_lethal == 0) {
        if (p->max_hp < 0) {
            if (p->max_hp >= -14 && !(p->hp & 0x1000)) {
                p->max_hp = 0;
                p->hp |= 0x1000;
                return 1;
            }
            p->dmg_type_flg |= 0x80;
            ((PlGameStateDmgCheck *)g_game_state)->sys_flg_0 |= 0x04000000;
            return 2;
        }
        return 0;
    }
}

void pl_heal_hp(s32 amount) {
    ((PlHealHpWork *)g_player_actor)->max_hp += amount;
    ((PlHealHpWork *)g_player_actor)->hp &= 0xEFFF;
    if ((s16)((PlHealHpWork *)g_player_actor)->max_hp > ((PlHealHpWork *)g_player_actor)->heal_cap_hp) {
        ((PlHealHpWork *)g_player_actor)->max_hp = ((PlHealHpWork *)g_player_actor)->heal_cap_hp;
    }
}

void pl_check_muzzle_screen_flash(PlMuzzleFlashActor *player, WeaponMat *wpn_mat) {
    PlMuzzleSvec base;
    MATRIX unused_m;
    PlMuzzleSvec sv;
    VECTOR v40;
    VECTOR v50;
    VECTOR v60;
    VECTOR unused_v;
    u8 type;
    s32 idx;
    CamEntry *cam;
    WpnOff *off;

    if (((PlGameStateMuzzle *)g_game_state)->cur_cam_idx >= 3) {
        return;
    }

    type = k_pl_muzzle_flash_wpn_types[player->status_flg & 0xFFF];
    if (type == 0) {
        return;
    }

    cam = &((PlGameStateMuzzle *)g_game_state)->stage_info->cam_table[((PlGameStateMuzzle *)g_game_state)->screen_flash_timer];
    v50.vx = cam->routine_word.l - wpn_mat->world_mtx.t[0];
    v50.vy = cam->actor_id.l - wpn_mat->world_mtx.t[1];
    v50.vz = cam->cam_eye_z.l - wpn_mat->world_mtx.t[2];
    idx = type - 1;
    off = &k_pl_muzzle_flash_offsets[idx];
    gte_vec_normalize(&v50, &v50);

    sv.vx = off->ofs_y;
    sv.vy = off->routine_word;
    sv.vz = 0;
    gte_apply_matrix_asm(&wpn_mat->world_mtx, &sv, &v60);
    gte_vec_normalize(&v60, &v60);

    if (v50.vx * v60.vx + v50.vy * v60.vy + v50.vz * v60.vz > 0x00FF069C) {
        {
            s32 dx = cam->cam_at_x - cam->routine_word.l;
            s32 dz = cam->cam_at_z - cam->cam_eye_z.l;
            v40.vx = dx;
            v40.vy = cam->col_or_at_y - cam->actor_id.l;
            v40.vz = dz;
        }
        gte_vec_normalize(&v40, &v40);

        sv.vx = cam->routine_word.w.l + (v40.vx >> 3) - (actor_rand_u8() - 0x80);
        sv.vy = cam->actor_id.w.l + (v40.vy >> 3) - (actor_rand_u8() - 0x80);
        sv.vz = cam->cam_eye_z.w.l + (v40.vz >> 3) - (actor_rand_u8() - 0x80);
        esp_spawn_basic(0x070002C8, 0, &k_gte_identity_mtx, &sv);

        if (idx != 0) {
            base.vx = cam->routine_word.w.l + (v40.vx >> 3);
            base.vy = cam->actor_id.w.l + (v40.vy >> 3);
            base.vz = cam->cam_eye_z.w.l + (v40.vz >> 3);

            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vz = base.vz - r; }
            esp_spawn_basic(0x070002C8, 0, &k_gte_identity_mtx, &sv);

            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vz = base.vz - r; }
            esp_spawn_basic(0x070002C8, 0, &k_gte_identity_mtx, &sv);

            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vz = base.vz - r; }
            esp_spawn_basic(0x070002C8, 0, &k_gte_identity_mtx, &sv);

            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vz = base.vz - r; }
            esp_spawn_basic(0x070002C8, 0, &k_gte_identity_mtx, &sv);

            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vx = base.vx - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vy = base.vy - r; }
            { s32 r = (actor_rand_u8() << 1) - 0x100; sv.vz = base.vz - r; }
            esp_spawn_basic(0x070002C8, 0, &k_gte_identity_mtx, &sv);
        }
    }
}
