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
    u32 routine_word;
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
    s32 routine_word;
    u8 pad08[0x20];
    s32 pos_x[3];
    u8 pad34[0x1AC];
    s32 spd_x;
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1EC[4];
    u16 hp;
    u8 pad1F2[0x6A];
    u8 dmg_flg;
    u8 pad25D[0x12];
    u8 dmg_type_flg;
} PlFlinchWork;
typedef struct {
    s32 be_flg;
    u8 pad04;
    u8 routine_1;
    u8 routine_2;
    u8 pad07[0x21];
    s32 pos_x[3];
    u8 pad34[0x1AC];
    s32 spd_x;
    s16 spd_z;
    u8 pad1E6[2];
    s32 anim_ctrl;
    u8 pad1E9[0];
} PlKnockdownUnusedWork;
typedef struct {
    s32 be_flg;
    s32 routine_word;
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
    s32 anim_ctrl;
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

void pl_anim_turn(PlTurnWork *arg0) {
    extern void esp_spawn_basic(u32, s32, void *, SVECTOR *);

    extern u8 actor_rand_u8(void);
    extern void sndmgr_play_footstep_sfx(s32, s32, PlTurnWork *);
    extern void skelanim_step_euler_keyframe(PlTurnWork *, s32, s32, s32);
    extern PlGameStateTurn g_game_state;

    SVECTOR sv;
    PlTurnPartsWork *p;
    u32 bits;

    switch (arg0->routine_2) {
    case PL_TURN_INIT:
        {
            s32 v = k_pl_turn_anim_ids[arg0->turn_dir];
            arg0->routine_2 = 1;
            arg0->spd_x = 0;
            arg0->spd_z = 0;
            arg0->anim_ctrl = (v << 24) + 0x700;
            g_game_state.game_status_flg &= ~0x80;
            g_game_state.game_status_flg &= ~0x40;
        }
    case PL_TURN_STEP:
        skelanim_step_euler_keyframe(arg0, arg0->prim_anim_tbl, arg0->prim_anim_data, 0x200);
        bits = *arg0->keyframe_flg_ptr;
        if (bits & 0x4000) {
            sndmgr_play_footstep_sfx(0, (((bits & 0x2000) >> 13) * 3) + 4, arg0);
            g_game_state.footstep_snd_flg |= 2;
        }
        if (arg0->climb_rot_y != 0 && (((PlTurnFrameView *)arg0)->move_cnt & 1)) {
            p = arg0->parts;
            sv.vx = 0;
            sv.vy = 300;
            sv.vz = 0;
            if (arg0->climb_rot_y < p->left_foot_y + 300) {
                esp_spawn_basic((actor_rand_u8() * 4 + 0x60C) | 0x1A000000, arg0->rot_y, p->left_foot_mtx, &sv);
            }
            p = arg0->parts;
            if (arg0->climb_rot_y < p->right_foot_y + 300) {
                esp_spawn_basic((actor_rand_u8() * 4 + 0x60C) | 0x1A000000, arg0->rot_y, p->right_foot_mtx, &sv);
            }
        }
        break;
    }
}

void pl_input_item_pickup_noop(void) {

}

void pl_anim_item_pickup(PlPickupWork *arg0, s32 arg1, s32 arg2) {
    extern void analog_cam_update_yaw(void);

    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern PlGameStatePickup g_game_state;

    switch (arg0->routine_u.b[2]) {
    case PL_PICKUP_INIT:
        arg0->anim_ctrl = 0x06000700;
        arg0->routine_u.b[2] = 1;
        arg0->spd_x = 0;
        g_game_state.game_status_flg |= 0xC0;
    case PL_PICKUP_REACH:
        arg0->routine_u.b[2] += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case PL_PICKUP_OPEN_PROMPT:
        g_stat_work_screen_mode = 2;
        g_game_state.game_status_flg |= 0x8000;
        g_gameloop_ctrl.be_flg = 1;
        g_gameloop_ctrl.pad_trigger = g_game_state.game_status_flg1;
        arg0->routine_u.b[2] = 3;
        break;
    case PL_PICKUP_STAND_INIT:
        arg0->anim_ctrl = 0x06000700;
        arg0->routine_u.b[2] = 5;
    case PL_PICKUP_STAND_UP:
        arg0->routine_u.b[2] += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10200);
        break;
    case PL_PICKUP_DONE:
        analog_cam_update_yaw();
        arg0->routine_u.w = 0x01000000;
        g_game_state.game_status_flg &= ~0x80;
        g_game_state.game_status_flg &= ~0x40;
        break;
    }
}

void pl_input_stairs_noop(void) {

}

void pl_anim_stairs(PlStairsWork *arg0) {
    extern void analog_cam_update_yaw(void);
    extern void actor_extract_anim_root_delta(PlStairsWork *, s32, s32, s32);

    extern void actor_apply_local_vel_xz(PlStairsWork *, s32);
    extern void sndmgr_play_footstep_sfx(s32, s32, PlStairsWork *);
    extern s32 skelanim_step_euler_keyframe(PlStairsWork *, s32, s32, s32);
    extern PlGameStateStairs g_game_state;

    u8 tbl[2] = { 0, 3 };
    SVec4 sp18;
    PlStairsPartWork *p;
    s32 flags;
    sp18.pad = 0;
    sp18.z = 0;
    sp18.y = 0;
    sp18.x = 0;

    switch (arg0->routine_u.s.routine_2) {
        case PL_STAIRS_INIT:
            arg0->anim_ctrl.w = 0x700;
            arg0->routine_u.s.routine_2 = 1;
            g_game_state.game_status_flg |= 0x40;
            arg0->dmg_type_flg |= 0x80;
            arg0->be_flg |= 4;
        case PL_STAIRS_ALIGN_YAW:
            actor_turn_toward_yaw(arg0, arg0->step_yaw, 0x50);
            if (actor_calc_turn_step_yaw(arg0, arg0->step_yaw, 0x28) == 0) {
                arg0->routine_u.s.routine_2 = 2;
                actor_turn_toward_yaw(arg0, arg0->step_yaw, 0x50);
            }
            skelanim_step_euler_keyframe(arg0, arg0->prim_anim_tbl, arg0->prim_anim_data, 0x200);
            break;
        case PL_STAIRS_ENTRY_INIT:
            arg0->anim_ctrl.w = (tbl[arg0->step_phase] << 24) + 0x300;
            arg0->routine_u.s.routine_2 = 3;
            arg0->step_flg += arg0->step_cnt_u.b.lo;
            if (arg0->step_phase != 0) {
                arg0->step_flg = arg0->step_flg - (arg0->step_cnt_u.b.lo << 1);
            }
            arg0->col_obj_ptr->col_or_at_y = &g_pl_stairs_target_pos;
            arg0->step_yaw = 0;
        case PL_STAIRS_ENTRY_STEP:
            actor_extract_anim_root_delta(arg0, arg0->wpn_anim_tbl, arg0->wpn_anim_data, 0);
            if (skelanim_step_euler_keyframe(arg0, arg0->wpn_anim_tbl, arg0->wpn_anim_data, 0x400) != 0) {
                arg0->routine_u.s.routine_2 = 4;
                arg0->anim_ctrl.w = (tbl[arg0->step_phase] + 1) << 24;
                if (--arg0->step_cnt_u.h == 0) {
                    arg0->routine_u.s.routine_2 = 5;
                    arg0->anim_ctrl.w = (tbl[arg0->step_phase] + 2) << 24;
                }
            }
            actor_apply_local_vel_yz(arg0, 0, 0);
            if (arg0->step_phase == 0) {
                arg0->step_yaw -= 0x14;
                arg0->stair_end_y += 0x14;
                if (arg0->step_yaw < -0xC8) {
                    arg0->step_yaw = -0xC8;
                    arg0->stair_end_y = 0xC8;
                }
            } else {
                arg0->step_yaw += 0x14;
                arg0->stair_end_y += 0x14;
                if (arg0->step_yaw > 0xC8) {
                    arg0->step_yaw = 0xC8;
                    arg0->stair_end_y = 0xC8;
                }
            }
            sp18.x = arg0->step_yaw;
            goto do_xform;
        case PL_STAIRS_MID_STEPS:
            actor_extract_anim_root_delta(arg0, arg0->wpn_anim_tbl, arg0->wpn_anim_data, 0);
            if (skelanim_step_euler_keyframe(arg0, arg0->wpn_anim_tbl, arg0->wpn_anim_data, 0x200) != 0) {
                if (--arg0->step_cnt_u.h == 0) {
                    arg0->routine_u.s.routine_2 = 5;
                    arg0->anim_ctrl.w = (tbl[arg0->step_phase] + 2) << 24;
                }
            }
            goto case45_tail;
        case PL_STAIRS_EXIT_STEP:
            actor_extract_anim_root_delta(arg0, arg0->wpn_anim_tbl, arg0->wpn_anim_data, 0);
            if (skelanim_step_euler_keyframe(arg0, arg0->wpn_anim_tbl, arg0->wpn_anim_data, 0x200) != 0) {
                arg0->routine_u.s.routine_2 = 6;
            }
case45_tail:
            actor_apply_local_vel_yz(arg0, 0, 0);
            sp18.x = 0xC8;
            if (arg0->step_phase == 0) {
                sp18.x = -0xC8;
            }
do_xform:
            gte_apply_matrix_sv_asm(arg0->mat14, &sp18, &sp18);
            p = arg0->parts;
            g_pl_stairs_target_pos.x = sp18.x + p->x;
            g_pl_stairs_target_pos.y = sp18.y + p->y;
            g_pl_stairs_target_pos.z = sp18.z + p->z;
            break;
        case PL_STAIRS_SETTLE_INIT:
            arg0->anim_ctrl.w = 0x700;
            arg0->routine_u.s.routine_2 = 7;
            arg0->step_yaw = 0xC8;
            if (arg0->step_phase == 0) {
                arg0->step_yaw = -0xC8;
            }
        case PL_STAIRS_SETTLE_STEP:
            if (arg0->step_phase != 0) {
                arg0->step_yaw -= 0x32;
                arg0->stair_end_y -= 0x32;
                if (arg0->step_yaw < 0) {
                    arg0->step_yaw = 0;
                    arg0->stair_end_y = 0;
                }
            } else {
                arg0->step_yaw += 0x32;
                arg0->stair_end_y -= 0x32;
                if (arg0->step_yaw > 0) {
                    arg0->step_yaw = 0;
                    arg0->stair_end_y = 0;
                }
            }
            sp18.x = arg0->step_yaw;
            gte_apply_matrix_sv_asm(arg0->mat14, &sp18, &sp18);
            p = arg0->parts;
            g_pl_stairs_target_pos.x = sp18.x + p->x;
            g_pl_stairs_target_pos.y = sp18.y + p->y;
            g_pl_stairs_target_pos.z = sp18.z + p->z;
            actor_extract_anim_root_delta(arg0, arg0->prim_anim_tbl, arg0->prim_anim_data, 0);
            skelanim_step_euler_keyframe(arg0, arg0->prim_anim_tbl, arg0->prim_anim_data, 0x200);
            actor_apply_local_vel_xz(arg0, 0);
            if (arg0->anim_ctrl.b[1] >= 0xAU) {
                arg0->be_flg &= ~8;
                analog_cam_update_yaw();
                arg0->routine_u.w = 0x01000000;
                g_game_state.game_status_flg &= ~0x40;
                arg0->dmg_type_flg &= ~0x80;
                arg0->be_flg &= ~4;
                arg0->col_obj_ptr->col_or_at_y = &arg0->parts->x;
            }
            break;
    }

    flags = *arg0->keyframe_flg_ptr;
    if (flags & 0x4000) {
        sndmgr_play_footstep_sfx(0, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
        g_game_state.footstep_snd_flg |= 4;
    }
}

void pl_input_climb_up_noop(void) {

}

void pl_anim_climb_up(PlClimbUpWork *arg0) {
    extern s32 g_player_actor;

    extern void actor_apply_local_vel_xz(PlClimbUpWork *, s32);
    extern u32 actor_rand_u8(void);
    extern void col_pull_inside_omodel(void *, s32, s32, s32);
    extern void wpn_spawn_water_splash_ring(PlClimbUpWork *);
    extern void sndmgr_play_footstep_sfx(s32, s32, PlClimbUpWork *);
    extern s32 skelanim_step_euler_keyframe(PlClimbUpWork *, s32, s32, s32);
    extern PlGameStateClimbUp g_game_state;

    switch (arg0->routine_3) {
    case PL_CLIMB_UP_INIT:
        arg0->routine_3 = 1;
        arg0->anim.b.move_no = 6;
        if (arg0->routine_2 & 2) {
            arg0->anim.b.move_no = 7;
        }
        arg0->anim.b.blend_flg = 7;
        arg0->anim.b.move_cnt = 0;
        arg0->anim.w = 0x700;
        arg0->spd_x = 0x32;
        g_game_state.game_status_flg |= 0x40;
        arg0->be_flg |= 4;
    case PL_CLIMB_UP_ALIGN_YAW:
        skelanim_step_euler_keyframe(arg0, arg0->prim_anim_tbl, arg0->prim_anim_data, 0x200);
        if (arg0->rot_y & 0x200) {
            arg0->rot_y += (arg0->rot_y >> 2) & 0xFF;
        } else {
            arg0->rot_y -= (arg0->rot_y >> 2) & 0xFF;
        }
        if (!(arg0->rot_y & 0x3E0)) {
            arg0->rot_y &= 0xFF00;
            arg0->routine_3 = 2;
            if (arg0->routine_2 & 2) {
                arg0->routine_1 = 9;
                arg0->routine_3 = 0;
            }
        }
        return;
    case PL_CLIMB_UP_MANTLE_INIT:
        arg0->routine_3 = 3;
        arg0->anim.b.move_no = 6;
        arg0->anim.b.blend_flg = 3;
    case PL_CLIMB_UP_MANTLE_RUN:
        if (arg0->climb_target_ptr != 0) {
            col_pull_inside_omodel(&g_player_actor, arg0->climb_target_ptr, arg0->actor_type << 8, 4);
        }
        if (arg0->anim.b.move_cnt == 0x11) {
            arg0->dmg_type_flg |= 0x80;
            arg0->step_flg++;
            arg0->be_flg |= 8;
        }
        if (arg0->actor_id != 0xF) {
            if (arg0->anim.b.move_cnt == 0x1D) {
                arg0->spd_x = 0x3E8;
                actor_apply_local_vel_xz(arg0, 0);
                arg0->pos_y -= 0x708;
                arg0->climb_base_y -= 0x708;
            }
            if (arg0->anim.b.move_cnt == 0x31) {
                arg0->dmg_type_flg &= 0x7F;
                arg0->be_flg &= ~4;
                arg0->be_flg &= ~8;
            }
        } else {
            if (arg0->anim.b.move_cnt == 0x39) {
                if (actor_rand_u8() & 3) {
                    arg0->anim.w = 0x06560500;
                }
            }
            if (arg0->anim.b.move_cnt == 0x63) {
                arg0->spd_x = 0x224;
                actor_apply_local_vel_xz(arg0, 0);
                arg0->pos_y -= 0x708;
                arg0->climb_base_y -= 0x708;
            }
            if (arg0->anim.b.move_cnt == 0x77) {
                arg0->dmg_type_flg &= 0x7F;
                arg0->be_flg &= ~4;
                arg0->be_flg &= ~8;
            }
        }
        arg0->routine_3 += skelanim_step_euler_keyframe(arg0, arg0->wpn_anim_tbl, arg0->wpn_anim_data, 0x400);
        if (arg0->climb_rot_y < arg0->climb_base_y) {
            if (arg0->anim.b.move_cnt < 0xF && (arg0->anim.b.move_cnt & 1)) {
                wpn_spawn_water_splash_ring(arg0);
            }
        }
        break;
    case PL_CLIMB_UP_DONE:
        if (arg0->climb_target_ptr != 0) {
            col_pull_inside_omodel(&g_player_actor, arg0->climb_target_ptr, arg0->actor_type << 8, 0x3E8);
        }
        arg0->routine_1 = 0;
        arg0->routine_2 = 0;
        arg0->routine_3 = 0;
        g_game_state.game_status_flg &= ~0x40;
        return;
    }
    if (*arg0->keyframe_flg_ptr & 0x4000) {
        sndmgr_play_footstep_sfx(1, (((u32)(*arg0->keyframe_flg_ptr & 0x2000) >> 13) * 3) + 4, arg0);
        g_game_state.footstep_snd_flg |= 4;
    }
}

void pl_input_climb_down_noop(void) {

}

void pl_anim_climb_down(PlClimbDownWork *arg0) {
    extern s32 g_player_actor;
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);

    extern void actor_apply_local_vel_xz(PlClimbDownWork *, s32);
    extern void col_pull_inside_omodel(void *, void *, s32, s32);
    extern void wpn_spawn_water_splash_ring(PlClimbDownWork *);
    extern void sndmgr_play_footstep_sfx(s32, s32, PlClimbDownWork *);
    extern s32 skelanim_step_euler_keyframe(PlClimbDownWork *, s32, s32, s32);
    extern PlGameStateClimbDown g_game_state;

    PlClimbDownWork *p;

    switch (arg0->routine_3) {
    case PL_CLIMB_DN_INIT:
        arg0->routine_3 = 1;
        arg0->anim_ctrl.w = 0x07000700;
        arg0->be_flg |= 4;
    case PL_CLIMB_DN_STEP_OFF:
        arg0->routine_3 += skelanim_step_euler_keyframe(arg0, arg0->wpn_anim_tbl, arg0->wpn_anim_data, 0x200);
        if (arg0->actor_id != 0xF) {
            if (arg0->anim_ctrl.b.b1 == 0xE) {
                arg0->routine_3 = 2;
            }
        } else {
            if (arg0->anim_ctrl.b.b1 == 0x1A) {
                arg0->routine_3 = 2;
            }
        }
        break;
    case PL_CLIMB_DN_FALL_INIT:
        arg0->routine_3 = 3;
        arg0->anim_ctrl.w = 0x08000000;
        arg0->spd_x = 0x3E8;
        arg0->step_yaw = 0;
        arg0->dmg_type_flg |= 0x80;
        arg0->step_yaw = 5;
        arg0->pos_y += 0x226;
        if (arg0->actor_id == 0xF) {
            arg0->spd_x = 0x258;
            arg0->step_yaw = 3;
            arg0->pos_y -= 0x190;
        }
        arg0->spd_z = 0;
        actor_apply_local_vel_xz(arg0, 0);
        arg0->climb_cnt = 0;
        arg0->step_flg--;
        arg0->col_ofs_x = arg0->pos_x.w.l;
        arg0->col_ofs_z = arg0->pos_z.w.l;
    case PL_CLIMB_DN_FALLING:
        arg0->pos_y += arg0->step_yaw++ * 30;
        arg0->climb_base_y = sca_query_floor_ceil_y(&arg0->pos_x, arg0->omodel_half_w, 0x8000, 0);
        arg0->step_flg = arg0->pos_y / -1800;
        for (p = g_omodel_array; p < g_game_state.cur_climb_omodel; p++) {
            if (p->be_flg & 1) {
                if (!(p->be_flg & 2)) {
                    omodel_update_bounds(p);
                    if (col_point_vs_omodel(&arg0->pos_x, p, arg0->omodel_half_w, 0) != 0) {
                        if (arg0->climb_base_y == p->omodel_col_ptr - p->omodel_half_d) {
                            arg0->climb_target_ptr = p;
                            break;
                        }
                    }
                }
            }
        }
        if (arg0->climb_target_ptr != NULL) {
            col_pull_inside_omodel(&g_player_actor, arg0->climb_target_ptr, arg0->actor_type << 8, 0x30);
        }
        skelanim_step_euler_keyframe(arg0, arg0->wpn_anim_tbl, arg0->wpn_anim_data, 0x200);
        if (arg0->climb_rot_y < arg0->climb_base_y) {
            if (arg0->climb_cnt == 0) {
                arg0->climb_cnt = -0x7B;
            }
        }
        if (arg0->climb_cnt & 0x7F) {
            arg0->climb_cnt--;
            wpn_spawn_water_splash_ring(arg0);
        }
        if (arg0->climb_base_y - 0x12C < arg0->pos_y) {
            arg0->routine_3 = 4;
            pad_rumble_add_small(1, 0);
            pad_rumble_add_large(6, 0x96, 0);
        }
        break;
    case PL_CLIMB_DN_LAND_INIT:
        arg0->routine_3 = 5;
        arg0->anim_ctrl.b.b0 = 9;
        if ((arg0->routine_2 & 0xC) >= 5) {
            arg0->anim_ctrl.b.b0 = 7;
        }
        arg0->pos_y = arg0->climb_base_y;
        arg0->dmg_type_flg &= 0x7F;
        arg0->anim_ctrl.b.b1 = 4;
        arg0->anim_ctrl.b.b2 = 7;
        arg0->be_flg &= ~4;
        sndmgr_play_footstep_sfx(1, 4, arg0);
        g_game_state.footstep_snd_flg |= 4;
    case PL_CLIMB_DN_LAND_RECOVER:
        if (arg0->anim_ctrl.b.b1 == 6) {
            sndmgr_play_footstep_sfx(1, 7, arg0);
        }
        arg0->step_flg = arg0->pos_y / -1800;
        if (arg0->climb_target_ptr != NULL) {
            col_pull_inside_omodel(&g_player_actor, arg0->climb_target_ptr, arg0->actor_type << 8, 0x30);
        }
        arg0->routine_3 += skelanim_step_euler_keyframe(arg0, arg0->wpn_anim_tbl, arg0->wpn_anim_data, 0x200);
        break;
    case PL_CLIMB_DN_DONE:
        g_game_state.game_status_flg &= ~0x40;
        if (arg0->climb_target_ptr != NULL) {
            col_pull_inside_omodel(&g_player_actor, arg0->climb_target_ptr, arg0->actor_type << 8, 0x3E8);
        }
        arg0->routine_1 = 0;
        arg0->routine_2 = 0;
        arg0->routine_3 = 0;
        break;
    }
}

void pl_input_push_object(PlPushInputWork *arg0, s32 arg1) {
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern PlGameStatePush g_game_state;

    s32 val;

    if (g_game_state.push_active_flg < 2) {
        val = g_game_state.push_input_y;
    } else {
        s32 x = g_game_state.push_input_x;
        s32 xx = x * x;
        f32 f;
        val = g_game_state.push_input_y;
        f = (f32)(xx + val * val);
        g_analog_stick_mag = (s32)(f * fmath_rsqrtf(f));
        val = g_analog_stick_mag;
    }
    if ((!(arg1 & 0x10) && k_analog_stick_deadzone_pos_y >= val) || !(g_game_state.game_status_flg & 0x2000)) {
        if (arg0->routine_2 == 5) {
            arg0->routine_2 = 6;
            arg0->anim_ctrl = 7;
            arg0->move_cnt = 0;
            arg0->blend_flg = 7;
            sndmgr_queue_sfx_3d(0x02000001, arg0->pos_x);
            pad_rumble_reset_all();
        }
    }
}

void pl_anim_push_object(PlPushAnimWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_pin_foot_ik_anchor(void *, s32, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void analog_cam_update_yaw(void);
    extern void sndmgr_queue_sfx_3d(u32, void *);
    extern void sndmgr_play_footstep_sfx(s32, s32, void *);
    extern u32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern PlGameStatePushSfx g_game_state;

    u32 flags;

    switch (((PlPushFrameView *)arg0)->routine_2) {
    case PL_PUSH_INIT:
        ((PlPushFrameView *)arg0)->routine_2 = 1;
        arg0->anim_ctrl = (k_pl_walk_anim_ids[arg0->turn_dir] << 24) + 0x700;
    case PL_PUSH_ALIGN_YAW:
        flags = *arg0->keyframe_flg_ptr;
        if (flags & 0x4000) {
            sndmgr_play_footstep_sfx(1, (((u32)(flags & 0x2000) >> 13) * 3) + 4, arg0);
            g_game_state.footstep_snd_flg |= 4;
        }
        skelanim_step_euler_keyframe(arg0, arg0->prim_anim_tbl, arg0->prim_anim_data, 0x200);
        if (arg0->rot_y & 0x200) {
            arg0->rot_y += (arg0->rot_y >> 2) & 0xFF;
        } else {
            arg0->rot_y -= (arg0->rot_y >> 2) & 0xFF;
        }
        if (!(arg0->rot_y & 0x3E0)) {
            arg0->rot_y &= 0xFF00;
            ((PlPushFrameView *)arg0)->routine_2 = 2;
        }
        break;
    case PL_PUSH_BRACE_INIT:
        ((PlPushFrameView *)arg0)->routine_2 = 3;
        arg0->anim_ctrl = 0x07000700;
    case PL_PUSH_BRACE_ANIM:
        ((PlPushFrameView *)arg0)->routine_2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        break;
    case PL_PUSH_SHOVE_INIT:
        ((PlPushFrameView *)arg0)->routine_2 = 5;
        arg0->anim_ctrl = 0x08000700;
    case PL_PUSH_SHOVE_LOOP:
        if (((PlPushFrameView *)arg0)->move_cnt == 1) {
            sndmgr_queue_sfx_3d(0x02040001, arg0->pos_x);
            pad_rumble_add_small(2, 0);
            pad_rumble_add_large(3, 150, 0);
            pad_rumble_add_ramp(20, 150, 0, 3);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->actor_id == 15) {
            arg0->spd_x = 5;
        }
        if (*arg0->keyframe_flg_ptr & 0x2000) {
            if (arg0->actor_id != 15) {
                actor_pin_foot_ik_anchor(arg0, 1, 0);
            } else {
                actor_pin_foot_ik_anchor(arg0, 1, 1);
            }
        }
        arg0->spd_z = 0;
        actor_apply_local_vel_xz(arg0, 0);
        break;
    case PL_PUSH_RELEASE_ANIM:
        ((PlPushFrameView *)arg0)->routine_2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10200);
        break;
    case PL_PUSH_DONE:
        analog_cam_update_yaw();
        arg0->routine_word = 0x01000000;
        break;
    }
}

void pl_input_auto_walk_noop(void) {

}

void pl_anim_auto_walk(PlAutoWalkWork *arg0) {
    extern void actor_extract_anim_root_delta(PlAutoWalkWork *, s32, s32, s32);

    extern void actor_apply_local_vel_xz(PlAutoWalkWork *, s32);
    extern void analog_cam_update_yaw(void);
    extern void sndmgr_play_footstep_sfx(s32, s32, PlAutoWalkWork *);
    extern void skelanim_step_euler_keyframe(PlAutoWalkWork *, s32, s32, s32);
    extern PlGameStateAutoWalk g_game_state;

    u8 sp10[2] = { 0, 3 };
    u8 sp18[8];
    u32 flg;

    re2_memset(sp18, 0, 8);

    switch (*((u8 *)arg0 + 6)) {
    case PL_AUTOWALK_INIT:
        arg0->anim_ctrl = 0x700;
        *((u8 *)arg0 + 6) = 1;
        g_game_state.game_status_flg |= 0x40;
        arg0->dmg_type_flg |= 0x80;
    case PL_AUTOWALK_ALIGN_YAW:
        if (arg0->rot_y & 0x200) {
            arg0->rot_y += (arg0->rot_y >> 2) & 0xFF;
        } else {
            arg0->rot_y -= (arg0->rot_y >> 2) & 0xFF;
        }
        if (!(arg0->rot_y & 0x3E0)) {
            arg0->rot_y &= 0xFF00;
            *((u8 *)arg0 + 6) = 2;
            arg0->step_yaw = 45;
        }
        skelanim_step_euler_keyframe(arg0, arg0->prim_anim_tbl, arg0->prim_anim_data, 0x200);
        break;
    case PL_AUTOWALK_WALK:
        actor_extract_anim_root_delta(arg0, arg0->prim_anim_tbl, arg0->prim_anim_data, 0);
        skelanim_step_euler_keyframe(arg0, arg0->prim_anim_tbl, arg0->prim_anim_data, 0x200);
        if (--arg0->step_yaw == -1) {
            analog_cam_update_yaw();
            arg0->routine_word = 0x01000000;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }

    flg = *arg0->keyframe_flg_ptr;
    if (flg & 0x4000) {
        sndmgr_play_footstep_sfx(0, (((flg & 0x2000) >> 13) * 3) + 4, arg0);
        g_game_state.footstep_snd_flg |= 2;
    }
}

void pl_state_damage_dispatch(PlDmgDispatchWork *arg0) {
    extern PlGameStateDmg g_game_state;

    g_game_state.game_status_flg |= 0x40;
    k_pl_damage_state_table[arg0->routine_1](arg0, arg0->ext_anim_tbl, arg0->ext_anim_data);
}

void pl_dmg_flinch_light(void *arg0, s32 arg1, s32 arg2) {
    extern s32 analog_cam_update_yaw(void);
    extern f32 sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case PL_FLINCH_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E0))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
        if ((*(u8 *)((s8 *)(arg0) + (5))) == 0) {
            sndmgr_queue_sfx_3d(0x04000001, (unsigned char *)(arg0) + 0x28);
        } else {
            sndmgr_queue_sfx_3d(0x04010001, (unsigned char *)(arg0) + 0x28);
        }
        (*(u8 *)((s8 *)(arg0) + (0x25C))) |= 0x12;
        (*(s32 *)(arg0)) &= ~4;
    case PL_FLINCH_PLAY:
        (*(u8 *)((s8 *)(arg0) + (6))) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        return;
    case PL_FLINCH_DONE:
        analog_cam_update_yaw();
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) &= 0xED;
        (*(u16 *)((s8 *)(arg0) + (0x1F0))) |= 2;
        return;
    }
}

void pl_dmg_flinch_knockback(void *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void analog_cam_update_yaw(void);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern u32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    u8 temp_v1 = *(u8 *)((u8 *)arg0 + 6);

    switch (temp_v1) {
    case PL_FLINCH_INIT:
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(s32 *)((u8 *)arg0 + 0x1E8) = (((*(u8 *)((u8 *)arg0 + 5) & 1) + 3) << 24) + 0x300;
        *(s32 *)((u8 *)arg0 + 0x1E0) = ((*(u8 *)((u8 *)arg0 + 5) & 1) * 400) - 200;
        *(u8 *)((u8 *)arg0 + 0x26F) |= 0x80;
        sndmgr_queue_sfx_3d((((*(u8 *)((u8 *)arg0 + 5) & 1) + 1) << 16) | 0x04000001, (u8 *)arg0 + 0x28);
        *(u8 *)((u8 *)arg0 + 0x25C) |= 0x12;
        *(s32 *)arg0 &= ~4;
    case PL_FLINCH_PLAY:
        if (*(u8 *)((u8 *)arg0 + 0x1EA) != 0) {
            actor_apply_local_vel_xz(arg0, 0);
        }
        *(u8 *)((u8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        return;
    case PL_FLINCH_DONE:
        analog_cam_update_yaw();
        *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
        *(u8 *)((u8 *)arg0 + 0x26F) = 0;
        *(u8 *)((u8 *)arg0 + 0x25C) &= 0xED;
        *(u16 *)((u8 *)arg0 + 0x1F0) |= 2;
        return;
    }
}

#define OBJ_F06(o) (*(u8 *)((u8 *)(o) + 6))
#define OBJ_F1EA(o) (*(u8 *)((u8 *)(o) + 0x1EA))
void pl_dmg_knockdown_back(PlKnockdownBackWork *arg0) {
    extern void actor_apply_local_vel_xz(PlKnockdownBackWork *, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_large(s32, s32, s32);
    extern void analog_cam_update_yaw(void);
    extern void sndmgr_queue_sfx_3d(s32, s32 *);
    extern s32 skelanim_step_euler_keyframe(PlKnockdownBackWork *, s32, s32, s32);

    switch (OBJ_F06(arg0)) {
    case PL_KDBACK_LAUNCH_INIT:
        arg0->anim_ctrl = 0x02000300;
        OBJ_F06(arg0) = 1;
        arg0->spd_x = -800;
        arg0->spd_y = 0;
        arg0->spd_z = 0;
        arg0->dmg_type_flg |= 0x80;
        arg0->dmg_flg |= 0x12;
        sndmgr_queue_sfx_3d(0x04010001, &arg0->pos_x);
        arg0->be_flg &= ~4;
        /* fallthrough */
    case PL_KDBACK_SLIDE_BACK:
        if (OBJ_F1EA(arg0) == 0) {
            OBJ_F06(arg0) = 2;
        }
        actor_apply_local_vel_xz(arg0, 0);
        skelanim_step_euler_keyframe(arg0, arg0->sec_anim_tbl, arg0->sec_anim_data, 0x400);
        arg0->spd_x += 150;
        if (arg0->sca_flg & 1) {
            OBJ_F06(arg0) = 5;
        }
        break;
    case PL_KDBACK_RECOVER_INIT:
        arg0->anim_ctrl = 0x03000300;
        OBJ_F06(arg0) = 3;
        sndmgr_queue_sfx_3d(0x022A0001, &arg0->pos_x);
        /* fallthrough */
    case PL_KDBACK_RECOVER_SLIDE:
        actor_apply_local_vel_xz(arg0, 0);
        OBJ_F06(arg0) += skelanim_step_euler_keyframe(arg0, arg0->sec_anim_tbl, arg0->sec_anim_data, 0x400);
        arg0->spd_x += 15;
        if (arg0->spd_x > 0) {
            arg0->spd_x = 0;
        }
        break;
    case PL_KDBACK_DONE:
        analog_cam_update_yaw();
        arg0->routine_word = 0x01000000;
        arg0->dmg_type_flg = 0;
        arg0->dmg_flg &= 0xED;
        break;
    case PL_KDBACK_WALL_HIT_INIT:
        arg0->anim_ctrl = 0x300;
        OBJ_F06(arg0) = 6;
        sndmgr_queue_sfx_3d(0x02290001, &arg0->pos_x);
        sndmgr_queue_sfx_3d(0x04020001, &arg0->pos_x);
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, 250, 0);
        /* fallthrough */
    case PL_KDBACK_WALL_HIT_PLAY:
        OBJ_F06(arg0) += skelanim_step_euler_keyframe(arg0, arg0->sec_anim_tbl, arg0->sec_anim_data, 0x400);
        break;
    case PL_KDBACK_DOWN_INIT:
        arg0->anim_ctrl = 0x04000300;
        OBJ_F06(arg0) = 8;
        arg0->step_yaw = 30;
        if (arg0->max_hp < 150) {
            arg0->step_yaw = 60;
        }
        if (arg0->max_hp < 70) {
            arg0->step_yaw += 50;
        }
        if (arg0->max_hp < 30) {
            arg0->step_yaw += 50;
        }
        if (arg0->max_hp == 0) {
            arg0->step_yaw += 100;
        }
        /* fallthrough */
    case PL_KDBACK_DOWN_STRUGGLE:
        {
            s32 dmg;
            skelanim_step_euler_keyframe(arg0, arg0->sec_anim_tbl, arg0->sec_anim_data, 0x10400);
            dmg = actor_check_struggle_input() * 5 + 1;
            arg0->step_yaw -= dmg;
            if (arg0->step_yaw < 0) {
                OBJ_F06(arg0) = 9;
            }
        }
        break;
    case PL_KDBACK_RISE_INIT:
        arg0->anim_ctrl = 0x01000300;
        OBJ_F06(arg0) = 10;
        arg0->dmg_type_flg = 0;
        /* fallthrough */
    case PL_KDBACK_RISE_ROLL:
        if (skelanim_step_euler_keyframe(arg0, arg0->sec_anim_tbl, arg0->sec_anim_data, 0x400) != 0) {
            OBJ_F06(arg0) = 11;
            arg0->anim_ctrl = 0x06000300;
        }
        break;
    case PL_KDBACK_RISE_STAND:
        if (skelanim_step_euler_keyframe(arg0, arg0->ext_anim_tbl, arg0->ext_anim_data, 0x10400) != 0) {
            OBJ_F06(arg0) = 4;
        }
        break;
    }
}

void pl_dmg_knockdown_front(PlKnockdownFrontWork *arg0) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void analog_cam_update_yaw(void);
    extern void sndmgr_queue_sfx_3d(u32, void *);
    extern u32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern PlGameStateKnockdown g_game_state;

    switch (((PlKnockdownFrameView *)arg0)->routine_2) {
    case PL_KDFRONT_FALL_INIT:
        arg0->anim_ctrl = 0x05000300;
        ((PlKnockdownFrameView *)arg0)->routine_2 = 1;
        arg0->spd_x = 400;
        arg0->spd_y = 0;
        arg0->spd_z = 0;
        arg0->dmg_type_flg |= 0x80;
        arg0->dmg_flg |= 0x12;
        sndmgr_queue_sfx_3d(0x04020001, arg0->pos_x);
        arg0->be_flg &= ~4;
    case PL_KDFRONT_FALL_SLIDE:
        if (((PlKnockdownFrameView *)arg0)->move_cnt == 5 && g_game_state.wpn_equip_id == 3) {
            sndmgr_queue_sfx_3d(0x04020001, arg0->pos_x);
        }
        actor_apply_local_vel_xz(arg0, 0);
        ((PlKnockdownFrameView *)arg0)->routine_2 += skelanim_step_euler_keyframe(arg0, arg0->sec_anim_tbl, arg0->sec_anim_data, 0x400);
        if (((PlKnockdownFrameView *)arg0)->blend_flg != 0) {
            arg0->spd_x -= 20;
        } else {
            arg0->spd_x -= 50;
        }
        if (arg0->spd_x < 0) {
            arg0->spd_x = 0;
        }
        break;
    case PL_KDFRONT_DOWN_INIT:
        arg0->anim_ctrl = 0x04000300;
        ((PlKnockdownFrameView *)arg0)->routine_2 = 3;
        arg0->step_yaw = 30;
        if (arg0->max_hp < 150) {
            arg0->step_yaw = 60;
        }
        if (arg0->max_hp < 70) {
            arg0->step_yaw += 50;
        }
        if (arg0->max_hp < 30) {
            arg0->step_yaw += 50;
        }
        if (arg0->max_hp == 0) {
            arg0->step_yaw += 100;
        }
    case PL_KDFRONT_DOWN_STRUGGLE:
        skelanim_step_euler_keyframe(arg0, arg0->sec_anim_tbl, arg0->sec_anim_data, 0x10400);
        {
            s32 d = actor_check_struggle_input() * 3 + 1;
            arg0->step_yaw -= d;
        }
        if (arg0->step_yaw < 0) {
            ((PlKnockdownFrameView *)arg0)->routine_2 = 4;
        }
        break;
    case PL_KDFRONT_RISE_INIT:
        arg0->anim_ctrl = 0x01000300;
        ((PlKnockdownFrameView *)arg0)->routine_2 = 5;
        arg0->dmg_type_flg = 0;
    case PL_KDFRONT_RISE_ROLL:
        if (skelanim_step_euler_keyframe(arg0, arg0->sec_anim_tbl, arg0->sec_anim_data, 0x400) != 0) {
            ((PlKnockdownFrameView *)arg0)->routine_2 = 6;
            arg0->anim_ctrl = 0x06000300;
        }
        break;
    case PL_KDFRONT_RISE_STAND:
        if (skelanim_step_euler_keyframe(arg0, arg0->ext_anim_tbl, arg0->ext_anim_data, 0x10400) != 0) {
            analog_cam_update_yaw();
            arg0->routine_word = 0x01000000;
            arg0->dmg_type_flg = 0;
            arg0->dmg_flg &= 0xED;
        }
        break;
    }
}

void pl_state_death_dispatch(void *arg0) {
    extern PlGameStateDeath g_game_state;

    g_game_state.game_status_flg |= 0x40;
    k_pl_death_state_table[*(u8 *)((s8 *)arg0 + 5)](arg0, *(s32 *)((s8 *)arg0 + 0x1A4), *(s32 *)((s8 *)arg0 + 0x218));
}

void pl_death_collapse(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_pin_foot_ik_anchor();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_large();
    extern s32 pad_rumble_add_ramp();
    extern s32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case PL_DEATH_COLLAPSE_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x02000700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E0))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        sndmgr_queue_sfx_3d(0x04030001, (unsigned char *)(arg0) + 0x28);
        (*(s8 *)((s8 *)(arg0) + (0x25C))) = 1;
        pad_rumble_add_small(3, 0);
        pad_rumble_add_large(8, 0xC8, 0);
        pad_rumble_add_ramp(0x5A, 0xC8, 0, 8);
        
    case PL_DEATH_COLLAPSE_FALL:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200));
        break;
    case PL_DEATH_COLLAPSE_DONE:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x07000000;
        break;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
        actor_pin_foot_ik_anchor(arg0, 0, 1);
    }
}

void pl_state_grabbed_dispatch(PlGrabbedActor *arg0) {
    extern PlGameStateGrabbed g_game_state;

    g_game_state.game_status_flg |= 0x40;
    arg0->be_flg &= ~4;
    g_game_state.grab_handler_tbl[arg0->grabber_ptr->actor_id - 0x10](arg0, arg0->sec_anim_tbl, arg0->sec_anim_data);
}

void pl_state_special_death_dispatch(PlSpecDeathActor *arg0) {
    extern PlGameStateSpecDeath g_game_state;

    g_game_state.game_status_flg |= 0x40;
    arg0->be_flg &= ~4;
    g_game_state.spec_death_handler_tbl[arg0->grabber_ptr[8] - 0x10](arg0, arg0->sec_anim_tbl, arg0->sec_anim_data);
}

void pl_state_blood_pool(void *arg0) {
    extern s32 g_game_state;

    u16 temp_v0;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (5)));
    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x208)));
    switch (temp_v1) {                              
    case PL_BLOOD_INIT:
        (*(u8 *)((s8 *)(arg0) + (5))) = 1U;
        shadow_set_slot_color(temp_s0, g_game_state);
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = 0x3CU;
        
    case PL_BLOOD_EXPAND:
        (*(u16 *)((s8 *)(temp_s0) + (4))) = (u16) ((*(u16 *)((s8 *)(temp_s0) + (4))) + 8);
        (*(u16 *)((s8 *)(temp_s0) + (6))) = (u16) ((*(u16 *)((s8 *)(temp_s0) + (6))) + 8);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(u8 *)((s8 *)(arg0) + (5))) = 2U;
        }
        return;
    }
}

s32 pl_apply_damage(s32 arg0, s32 arg1) {
    extern PlGameStateDmgCheck g_game_state;
    extern PlDamageHpWork g_player_actor;

    PlDamageHpWork *p = &g_player_actor;

    if (arg0 < 41) {
        arg0 += arg0 >> 1;
    }
    p->max_hp -= arg0;
    if (arg1 == 1) {
        if (p->max_hp < 0) {
            p->max_hp = 0;
            p->hp |= 0x1000;
            return 1;
        }
        return 0;
    } else if (arg1 == 0) {
        if (p->max_hp < 0) {
            if (p->max_hp >= -14 && !(p->hp & 0x1000)) {
                p->max_hp = 0;
                p->hp |= 0x1000;
                return 1;
            }
            p->dmg_type_flg |= 0x80;
            g_game_state.sys_flg_0 |= 0x04000000;
            return 2;
        }
        return 0;
    }
}

void pl_heal_hp(s32 arg0) {
    extern PlHealHpWork g_player_actor;

    g_player_actor.max_hp += arg0;
    g_player_actor.hp &= 0xEFFF;
    if ((s16)g_player_actor.max_hp > g_player_actor.heal_cap_hp) {
        g_player_actor.max_hp = g_player_actor.heal_cap_hp;
    }
}

void pl_check_muzzle_screen_flash(PlMuzzleFlashActor *arg0, WeaponMat *arg1) {
    extern u8 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, MATRIX *, PlMuzzleSvec *);

    extern PlGameStateMuzzle g_game_state;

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

    if (g_game_state.cur_cam_idx >= 3) {
        return;
    }

    type = k_pl_muzzle_flash_wpn_types[arg0->status_flg & 0xFFF];
    if (type == 0) {
        return;
    }

    cam = &g_game_state.stage_info->cam_table[g_game_state.screen_flash_timer];
    v50.vx = cam->routine_word.l - arg1->world_mtx.t[0];
    v50.vy = cam->actor_id.l - arg1->world_mtx.t[1];
    v50.vz = cam->cam_eye_z.l - arg1->world_mtx.t[2];
    idx = type - 1;
    off = &k_pl_muzzle_flash_offsets[idx];
    gte_vec_normalize(&v50, &v50);

    sv.vx = off->ofs_y;
    sv.vy = off->routine_word;
    sv.vz = 0;
    gte_apply_matrix_asm(&arg1->world_mtx, &sv, &v60);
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
