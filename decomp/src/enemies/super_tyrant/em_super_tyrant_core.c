/* enemies/super_tyrant/em_super_tyrant_core.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define STYR_GIB_TIMER_INIT          0x2DE4
#define STYR_RAND_YAW_STEP           0x10
#define STYR_PART_STRIDE             0x178
#define STYR_GIB_SETTLE_90_MIN       0x3F7
#define STYR_GIB_SETTLE_90_MAX       0x40A
#define STYR_GIB_SETTLE_270_MIN      0xBF7
#define STYR_GIB_SETTLE_270_MAX      0xC0A
#define STYR_ESP_GIB_BLOOD           0x040E2000
#define STYR_GIB_TINT_GRAY           0x40
#define STYR_GIB_COL_MASK            0x400
#define STYR_ESP_CLAW_HIT            0x62800
#define STYR_ANGLE_SIGN_EXT          0xF000
#define STYR_FLINCH_BAG_MAX_P1       0x21U
#define STYR_BLEED_SCALE_INIT        0x2000
#define STYR_BLEED_SCALE_TICK        0x1800
#define STYR_STATUS_FLAG_HIT_WINDOW  0x40
#define STYR_PL_RTN_KNOCKBACK        0x05010000
#define STYR_SPARK_SCALE_BASE        0x1400
#define STYR_ESP_SPARK_BANK          0x06000000
#define STYR_SPARK_MAX_STEP          0x15
#define STYR_ESP_BODY_FLAME_BASE     0x05030000
#define STYR_BODY_FLAME_SLOT_BASE    0x90
#define STYR_CHAR_PART_FLAGS         0x4A
#define STYR_CHAR_TINT_RGB           0x202038
#define STYR_TINT_ALPHA_MASK         0xFF000000
#define STYR_PL_FRONT_YAW_BIAS       0x32
#define STYR_AURA_HI_R               0xC8
#define STYR_AURA_HI_G               0x5F
#define STYR_AURA_HI_RANGE           0x2710
#define STYR_AURA_LO_R               0xAA
#define STYR_AURA_LO_G               0x46
#define STYR_AURA_LO_RANGE           0x1B58
#define STYR_AURA_Y_OFS              0x1194
#define STYR_SCEN_FLAG_FREEZE        0x20000000
#define STYR_EVENT_FLAG_ROCKET_FIRED 0x40000
#define STYR_STATUS_INVULN_ROCKET    0x4000
#define STYR_AIM_CONE_HALF           0x12C
#define STYR_BG_COL_RADIUS           0x400
#define STYR_HP_ENRAGE_THRESH        0x4E20
#define STYR_HP_MIN_FLOOR            0x2710
#define STYR_RTN_INTRO               0x01080000
#define STYR_BE_FLAGS_INIT           0x1C000000
#define STYR_GAME_FLAG_EASY          0x20
#define STYR_SHADOW_SIZE_PACKED      0x02EE0226
#define STYR_ANIM_IDLE_POSE          0x050A0000
#define STYR_DIST_FAR_CHASE          0xAF1U
#define STYR_RTN_VICTORY             0x01060000
#define STYR_DASH_COOLDOWN           0xDDU
#define STYR_DIST_DASH_MIN           0xDADU
#define STYR_RTN_DASH_CHARGE         0x01040000
#define STYR_DIST_SWIPE_NORM         0x8FC
#define STYR_DIST_SWIPE_WIDE         0xA28
#define STYR_PL_HP_CAUTION           0x51
#define STYR_DIST_SWIPE_CLOSE        0x76C
#define STYR_PL_HP_DANGER            0x29
#define STYR_SWIPE_CONE_MAX          0x190
#define STYR_SWIPE_SINGLE_ANG_MAX    0x8C
#define STYR_RTN_DOUBLE_SLASH        0x01030000
#define STYR_DIST_CHARGE_NORM        0x1964
#define STYR_CHARGE_RAND_TAG         0x17
#define STYR_DIST_CHARGE_SHORT       0x157C
#define STYR_DIST_CHARGE_MAX         0x1D4CU
#define STYR_CHASE_TURN_RATE         0x20
#define STYR_CHASE_ANIM_BLEND        0xF
#define STYR_CLAW_PART_IDX           0xA
#define STYR_SWIPE_HIT_FRM_START     0xE
#define STYR_SWIPE_HIT_FRM_END       0x13
#define STYR_SWIPE_ARC_MARGIN        0xC8
#define STYR_RUMBLE_RAMP_DUR         0xD
#define STYR_RUMBLE_RAMP_START       0xC8
#define STYR_RUMBLE_RAMP_END         0x28
#define STYR_SWIPE_COOLDOWN          0x1E
#define STYR_SWIPE_DMG               0xF
#define STYR_SWIPE_ANIM_BLEND        0xF
#define STYR_SWIPE_TURN_RATE         0x10
#define STYR_SCEN_FLAG_GRAB_LOCK     0x01000000
#define STYR_GRAB_ANG_BIAS           0x95
#define STYR_GRAB_ANG_SPAN           0x1C1U
#define STYR_GRAB_DIST_MAX           0x708
#define STYR_GRAB_PULL_TURN          0x80
#define STYR_GRAB_PULL_STEP          0x96
#define STYR_GRAB_CHECK_FRM          0x14
#define STYR_RTN_GRAB_FOLLOWUP       0x01050000
#define STYR_GIB_PART_COUNT          15
#define STYR_GIB_GRAVITY_NUM         98
#define STYR_GIB_GRAVITY_DENOM       20
#define STYR_GIB_BOUNCE_HORIZ_DIV    20
#define STYR_GIB_BOUNCE_VERT_DIV     28
#define STYR_GIB_SETTLE_SPIN_ACCEL   10
#define STYR_GIB_FLIP_SPIN_DIV       20
#define STYR_GIB_SETTLE_SPIN_MAX     10
#define STYR_GIB_ARENA_ORIGIN_X      14547
#define STYR_GIB_ARENA_ORIGIN_Z      14636
#define STYR_CLAW_BASE_REACH         500
#define STYR_FOOT_SIDE_PART_STRIDE   17
#define STYR_HEART_PULSE_DENOM_U     100U
#define STYR_HEART_PULSE_MAX_STEP    10
#define STYR_HIT_BLOOD_TBL_TOTAL     36
#define STYR_HIT_BLOOD_HEMI_COUNT    18
#define STYR_BODY_FLAME_COUNT        14
#define STYR_CHAR_PART_OFS_Y         10
#define STYR_MIRROR_DISP_TBL_LEN     30
#define STYR_INIT_BASE_HP            20000
#define STYR_INIT_COL_HEIGHT         1800
#define STYR_INIT_COL_RADIUS         1000
#define STYR_INIT_SIGHT_RANGE        800

typedef struct {
    u8 pad00[0x18270];
    s32 gib_timer_flag;
} SuperTyrantGibGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s32 be_flg;
    u8 pad04[0x18];
    u8 local_mtx[0x1C];
    u8 world_mtx[0x20];
    u8 rot_vec[4];
    u16 rot_z;
    u8 pad5E[0x11A];
} SuperTyrantGibPart;
typedef struct {
    u8 pad00[0x234];
    F5_PTR_CELL(SuperTyrantGibPart) parts;
} SuperTyrantGibWork;
typedef struct {
    u16 part_id;
    s16 yaw_ofs;
    u16 horiz_vel;
    u16 horiz_accel;
    u16 vert_vel;
    s16 air_frames;
    s16 spin_vel;
    s16 spin_accel;
    s16 flip_side;
    s16 blood_active;
} SuperTyrantGibInitState;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(u8) parts;
} SuperTyrantGibUpdateWork;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0x14];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[0x11A];
} SuperTyrantGibUpdatePart;
typedef struct {
    u16 part_id;
    s16 yaw_ofs;
    s16 horiz_vel;
    s16 horiz_accel;
    s16 vert_vel;
    s16 air_frames;
    s16 spin_vel;
    s16 spin_accel;
    s16 flip_side;
    s16 pad;
} SuperTyrantGibState;
typedef struct {
    u16 part_id;
    u8 pad[0x10];
    s16 blood_active;
} SuperTyrantGibBloodEntry;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    u32 flags;
    u8 pad04[0x48];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} SuperTyrantPlacePart;
typedef struct {
    u8 pad00[0x1A2];
    u8 col_floor_idx;
    u8 pad1A3[0x91];
    F5_PTR_CELL(SuperTyrantPlacePart) parts;
} SuperTyrantPlaceWork;
typedef struct {
    u16 id;
    u8 pad[18];
} SuperTyrantGibIdEntry;
typedef struct {
    u8 pad[0x19AAA];
    u16 pl_pos_x_lo;
    u8 pad19AAC[6];
    u16 pl_pos_z_lo;
} SuperTyrantClawGameState;
typedef union {
    s32 l;
    struct {
        s16 hi;
        s16 lo;
    } h;
} PosWord;
typedef struct {
    u8 pad0[0x4C];
    PosWord world_x;
    PosWord world_y;
    PosWord world_z;
    u8 pad58[0x120];
} SuperTyrantClawPart;
typedef struct {
    u8 pad0[0x28];
    PosWord pos_x;
    PosWord pos_y;
    PosWord pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x181];
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 hit_confirmed;
    u8 pad1F6[0x3E];
    F5_PTR_CELL(u8) parts;
    u8 pad238[0x54];
    u32 player_dist;
    u8 pad290[0x38];
    s16 prev_claw_x;
    s16 prev_claw_z;
} SuperTyrantClawWork;
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;
typedef struct { u8 p0[0x2A]; s16 x; u8 p2[6]; s16 z; u8 p3[0x32]; u16 rot_y; } SuperTyrantAngleWork;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0xC];
    s16 morph_weight;
} SuperTyrantHeartMorph;
typedef struct {
    u8 pad0[0x120];
    F5_PTR_CELL(SuperTyrantHeartMorph) morph_data;
    u8 pad124[0x54];
} SuperTyrantHeartPart;
typedef struct {
    u8 pad0[0x234];
    F5_PTR_CELL(SuperTyrantHeartPart) parts;
    u8 pad238[0x82];
    s8 heart_phase;
} SuperTyrantHeartWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SuperTyrantEspVec;
typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x16];
    u16 world_x_lo;
    u16 pad50;
    u16 world_y_lo;
    u16 pad54;
    u16 world_z_lo;
    u8 pad58[0x120];
} SuperTyrantEspPart;
typedef struct {
    u8 pad00[0x234];
    F5_PTR_CELL(SuperTyrantEspPart) parts;
} SuperTyrantEspWork;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x206];
    u8 hit_zone;
} SuperTyrantBloodWork;
typedef struct {
    u8 pad00[6];
    s16 yaw_ofs;
    s32 part_idx;
} SuperTyrantHitBloodEntry;
typedef struct {
    u8 pad[0x18264];
    u32 status_flags;
} SuperTyrantBleedGameState;
typedef struct {
    u8 pad[4];
    s32 routine_word;
    u8 pad2[0x248];
    F5_PTR_CELL(void) attacker_ptr;
} SuperTyrantStaggerPlayer;
typedef struct { u8 pad[8]; u16 part_idx; u16 flags; } SuperTyrantSparkFxEntry;
typedef struct {
    u8 pad[6];
    s16 esp_param;
    s32 part_idx;
} SuperTyrantBodyFlameEntry;
typedef struct {
    s32 be_flg;
    u8 pad4[0x5C];
    s32 tint_rgb;
    u8 pad64[0xCC];
    s16 char_rot_y;
    s16 char_ofs_y;
    s16 char_ofs_z;
    s16 char_param_0;
    u16 char_flags;
    s16 pad13A;
    s16 char_param_1;
    u8 pad13E[0x3A];
} SuperTyrantCharPart;
typedef struct {
    u8 pad0[0x66];
    u16 rot_y;
    u8 pad68[0x1CC];
    F5_PTR_CELL(SuperTyrantCharPart) parts;
} SuperTyrantCharWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SuperTyrantFrontPosVec;
typedef struct {
    s16 x, y, z, pad;
} SuperTyrantKnockbackVec;
typedef struct {
    u8 pad0[0x28];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x1AC];
    u8 vel_x;
} SuperTyrantKnockbackWork;
typedef struct {
    u8 pad0[0x1827C];
    F5_PTR_CELL(u8) room_lights_ptr;
    u8 pad1[0x18538 - 0x18280];
    u8 frame_toggle;
    u8 pad2[0x215FC - 0x18539];
    s16 light_slot_idx;
} SuperTyrantAuraGameState;
typedef struct {
    u8 pad0[0x18264];
    u32 status_flags;
    u8 pad18268[0x17F4];
    u32 event_flags;
    u32 scenario_flags;
    u8 pad19A64[0x46];
    s16 pl_pos_x_lo;
    u8 pad19AAC[0x6];
    s16 pl_pos_z_lo;
    u8 pad19AB4[0x32];
    u16 pl_rot_y;
    u8 pad19AE8[0x142];
    u16 pl_weapon_id;
} SuperTyrantUpdateGameState;
struct SuperTyrantUpdateWork;
typedef void (*SuperTyrantUpdateFxFn)(struct SuperTyrantUpdateWork *);
typedef struct SuperTyrantUpdateWork {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } x;
    s32 y;
    union {
        s32 l;
        struct { s16 hi, lo; } s;
    } z;
    u8 pad34[0x170];
    s32 anim_data_ptr;
    u8 pad1A8[0x2];
    u16 status_flags;
    u8 pad1AC[0x46];
    s16 hp;
    u8 pad1F4[0x24];
    s32 bone_data_ptr;
    u8 pad21C[0x53];
    u8 hit_cooldown;
    u8 pad270[0x4];
    s16 enraged_flag;
    s16 far_chase_flag;
    u8 pad278[0x40];
    u16 ai_flags;
    u8 pad2BA[0x2];
    F5_FPTR_CELL(SuperTyrantUpdateFxFn) fx_cb_primary;
    F5_FPTR_CELL(SuperTyrantUpdateFxFn) fx_cb_secondary;
    u8 pad2C4[0x2];
    s8 attack_cooldown;
    u8 pad2C7[0x9];
    u16 dash_timer;
    u8 aura_light_active;
} SuperTyrantUpdateWork;
typedef struct {
    u8 pad0[0x18304];
    F5_PTR_CELL(void) pl_grab_cb;
    u8 pad18308[0x1734];
    u32 game_flags;
} SuperTyrantInitGameState;
typedef struct {
    u32 be_flg;
    s32 routine_word;
    u8 pad8[0x20];
    u8 pos_x[0x104];
    s16 col_ofs_x;
    s16 col_ofs_y;
    s16 col_ofs_z;
    s16 col_rad_x;
    s16 col_rad_y;
    s16 col_rad_z;
    s16 col_floor;
    s16 col_ceil;
    u8 pad13C[0xAC];
    s32 anim_state;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x14];
    u8 shadow_work[0x55];
    s8 floor_id;
    u8 pad25E[6];
    s16 ai_var_0;
    u8 pad266[2];
    s16 ai_var_1;
    u8 pad26A[2];
    s16 ai_var_2;
    u8 pad26E[2];
    s16 ai_var_3;
    s16 ai_var_4;
    s16 enraged_flag;
    s16 far_chase_flag;
    u8 pad278[0xC];
    s32 scale_param;
    u8 pad288[2];
    s16 sight_range;
    u8 pad28C[0x2C];
    s16 ai_flags;
    s8 heart_phase;
    s32 fx_cb_primary;
    s32 fx_cb_secondary;
    s8 fx_step_a;
    s8 fx_step_b;
    s8 attack_cooldown;
    u8 pad2C7[9];
    s16 dash_timer;
    s8 aura_light_active;
} SuperTyrantInitWork;
typedef struct {
    u32 be_flg;
    union {
        s32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } routine;
    u8 pad08[0x258];
    s16 route_target_x;
    s16 route_target_z;
    u8 pad264[0x12];
    s16 far_chase_flag;
    u8 pad278[0x14];
    u32 player_dist;
    u8 pad290[0x36];
    s8 attack_cooldown;
    s8 prev_player_ang;
    u8 pad2C8[8];
    u16 dash_timer;
} SuperTyrantChaseWork;
typedef struct {
    u8 pad0[0x19C72];
    s16 pl_hp;
} SuperTyrantChaseGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} SuperTyrantSwipeOfsVec;
typedef struct {
    s32 vx, vy, vz;
} SuperTyrantSwipeTargetPos;
typedef struct {
    u8 pad0[0x19A60];
    u32 scenario_flags;
    u8 pad19A64[0x44];
    s32 pl_pos_x;
    s32 pl_pos_y;
    s32 pl_pos_z;
    u8 pad19AB4[0x102];
    u16 pl_hit_radius;
    u8 pad19BB8[0xBA];
    s16 pl_hp;
} SuperTyrantSwipeGameState;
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
    u8 pad68[0x181];
    u8 anim_frame;
    u8 pad1EA[0xA];
    s16 hit_confirmed;
    u8 pad1F6[0x96];
    u32 player_dist;
    u8 pad290[0x28];
    u16 ai_flags;
    u8 pad2BA[0xC];
    s8 attack_cooldown;
    u8 pad2C7[0x9];
    s16 dash_timer;
} SuperTyrantSwipeWork;

typedef struct {
    u8 pad00[0x38];
    u8 world_mtx[0x28];
    u32 tint_rgba;
    u8 pad64[0x114];
} SuperTyrantPart;
typedef void (*SuperTyrantCoreFxFn)(void *);
typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 step;
            u8 flag;
        } b;
    } routine;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x180];
    s32 anim_state;
    u8 pad1EC[0x48];
    F5_PTR_CELL(SuperTyrantPart) parts;
    u8 pad238[0x36];
    u8 hit_zone;
    u8 pad26F[0x45];
    s32 prev_routine_word;
    u8 pad2B8[4];
    F5_FPTR_CELL(SuperTyrantCoreFxFn) fx_cb_primary;
    u8 pad2C0[4];
    u8 fx_step_a;
} SuperTyrantCoreWork;
typedef union {
    s32 word;
    struct {
        u8 b0;
        u8 b1;
        u8 b2;
        u8 low;
    } bytes;
} SuperTyrantWordBytes;

typedef s32 (*SuperTyrantMoveFn)(void *, s32, s32);

extern s32 k_gte_identity_mtx;
extern u8 g_game_state[];
extern u8 g_player_actor[];
extern SuperTyrantGibState g_super_tyrant_gib_states[];
extern s16 g_mirror_normal_disp_table[];
extern s32 g_player_state_word;
extern u32 g_super_tyrant_heart_pulse_step;
extern SuperTyrantHitBloodEntry k_super_tyrant_hit_blood_tbl[];
extern s32 g_super_tyrant_bleed_hit_zone_word;
extern u8 g_super_tyrant_bleed_hit_zone;
extern SuperTyrantWordBytes g_super_tyrant_bleed_saved_zone;
extern SuperTyrantSparkFxEntry k_super_tyrant_spark_fx_tbl[];
extern F5_PTR_CELL(SuperTyrantSparkFxEntry) g_super_tyrant_spark_fx_cursor;
extern SuperTyrantBodyFlameEntry k_super_tyrant_body_flame_tbl[];
extern s32 g_player_pos;
typedef void (*k_super_tyrant_main_state_tbl_PcFn)(SuperTyrantUpdateWork *, s32, s32);
extern F5_FPTR_CELL(k_super_tyrant_main_state_tbl_PcFn) k_super_tyrant_main_state_tbl[];
extern u16 k_super_tyrant_easy_hp_bonus;
extern u16 k_super_tyrant_normal_hp_bonus;
extern F5_FPTR_CELL(SuperTyrantMoveFn) k_super_tyrant_move_think_tbl[];
extern F5_FPTR_CELL(SuperTyrantMoveFn) k_super_tyrant_move_exec_tbl[];
extern SuperTyrantSwipeOfsVec k_super_tyrant_claw_swipe_ofs;

extern void camutil_extract_euler_angles(void *, void *, void *, SVECTOR *);
extern s32 sca_check_actor_collision(VECTOR *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern s32 pl_apply_damage(s32, s32);
extern void morph_anim_eval_part_and_bones(void *, void *);
extern void actor_turn_toward_yaw(void *, s32, s32);
extern s32 esp_spawn_ext(u32, u32, void *, void *);
extern void actor_trigger_anim_sfx(SuperTyrantUpdateWork *);
extern void col_resolve_actor_all(SuperTyrantUpdateWork *);
extern void col_check_actor_bg(SuperTyrantUpdateWork *, s32);
extern s32 blk_path_update_enemy_route(SuperTyrantUpdateWork *, void *, s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void super_tyrant_player_grab_update(void *);
extern void em_util_reset_anim_on_state(void *, s32);
extern s32 em_util_move_toward_xz(void *, SuperTyrantSwipeTargetPos *, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, SuperTyrantSwipeWork *);
extern u32 actor_rand_u8(void);
extern void camutil_rotate_vec_y(s32, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern s32 esp_spawn_basic(u32, s32, void *, void *);
extern s16 actor_atan2_xz(s32, s32, s32, s32);
extern u8 actor_same_facing_hemi(void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);
void super_tyrant_set_part_tint(void *actor, s32 part_idx, s32 tint_r, s32 tint_g, s32 tint_b);

void super_tyrant_init_gibs(SuperTyrantGibWork *work) {
    u32 i;
    SuperTyrantGibInitState *p;
    SuperTyrantGibPart *part;
    SVECTOR sv;

    ((SuperTyrantGibGameState *)g_game_state)->gib_timer_flag = STYR_GIB_TIMER_INIT;
    for (i = 0; i < STYR_GIB_PART_COUNT; i++) {
        p = &((SuperTyrantGibInitState *)g_super_tyrant_gib_states)[i];
        part = &F5_PTR_GET(work->parts, SuperTyrantGibPart)[p->part_id];
        part->be_flg |= BE_FLAG_FLOOR_SNAP;
        p->yaw_ofs = (actor_rand_u8() & BYTE_MASK) * STYR_RAND_YAW_STEP;
        p->horiz_vel += (u32)((s8)actor_rand_u8() / 2);
        p->vert_vel += (s8)actor_rand_u8();
        p->spin_vel = ((s8)actor_rand_u8()) * 2;
        p->spin_accel = 0;
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0;
        camutil_extract_euler_angles(part->local_mtx, part->rot_vec, part->world_mtx, &sv);
        part->rot_z &= ANGLE_MASK;
        p->flip_side = (part->rot_z >= ANGLE_90 && part->rot_z < ANGLE_270);
        p->air_frames = 0;
    }
}

void super_tyrant_update_gibs(SuperTyrantGibUpdateWork *work) {
    SVECTOR step_vel;
    u32 i;
    SuperTyrantGibUpdatePart *p;

    for (i = 0; i < STYR_GIB_PART_COUNT; i++) {
        u8 *base = F5_PTR_GET(work->parts, u8);
        SuperTyrantGibState *d = &g_super_tyrant_gib_states[i];
        s16 t = ++d->air_frames;
        s32 cur = ((t * STYR_GIB_GRAVITY_NUM) * t) / STYR_GIB_GRAVITY_DENOM;
        s32 prev = (((t - 1) * STYR_GIB_GRAVITY_NUM) * (t - 1)) / STYR_GIB_GRAVITY_DENOM;
        d->vert_vel += cur - prev;
        p = (SuperTyrantGibUpdatePart *)(base + d->part_id * STYR_PART_STRIDE);
        if (p->world_y >= 0) {
            s32 ang;
            d->horiz_vel = d->horiz_vel / STYR_GIB_BOUNCE_HORIZ_DIV;
            d->vert_vel = d->vert_vel / -STYR_GIB_BOUNCE_VERT_DIV;
            p->world_y = 0;
            d->air_frames = 0;
            ang = p->rot_z & ANGLE_MASK;
            p->rot_z = ang;
            if (ang < ANGLE_90 || ang >= ANGLE_270) {
                d->spin_accel = (ang < ANGLE_90) ? STYR_GIB_SETTLE_SPIN_ACCEL : -STYR_GIB_SETTLE_SPIN_ACCEL;
            } else {
                d->spin_accel = (ang > ANGLE_180) ? STYR_GIB_SETTLE_SPIN_ACCEL : -STYR_GIB_SETTLE_SPIN_ACCEL;
            }
        }
        p->rot_z += d->spin_vel;
        d->spin_vel += d->spin_accel;
        p->rot_z &= ANGLE_MASK;
        {
            s16 side = (p->rot_z >= ANGLE_90 && p->rot_z < ANGLE_270);
            if (d->spin_accel != 0) {
                if (side != d->flip_side) {
                    d->spin_vel = d->spin_vel / -STYR_GIB_FLIP_SPIN_DIV;
                }
            } else {
                d->flip_side = side;
            }
        }
        if (d->spin_vel < STYR_GIB_SETTLE_SPIN_MAX && p->rot_z >= STYR_GIB_SETTLE_90_MIN && p->rot_z < STYR_GIB_SETTLE_90_MAX) {
            d->spin_vel = 0;
            d->spin_accel = 0;
        }
        if (d->spin_vel < STYR_GIB_SETTLE_SPIN_MAX && p->rot_z >= STYR_GIB_SETTLE_270_MIN && p->rot_z < STYR_GIB_SETTLE_270_MAX) {
            d->spin_vel = 0;
            d->spin_accel = 0;
        }
        step_vel.vx = d->horiz_vel;
        step_vel.vz = 0;
        camutil_rotate_vec_y((s16)(work->rot_y + d->yaw_ofs), &step_vel, &step_vel);
        p->world_x += step_vel.vx;
        p->world_y += d->vert_vel;
        p->world_z += step_vel.vz;
#if defined(__mips__) || defined(_MIPS_SZPTR)
        ((s32 (*)(void *, void *))gte_rot_matrix_yxz)(&p->rot_x, p->world_mtx);
#else
        gte_rot_matrix_yxz(&p->rot_x, p->world_mtx);
#endif
        d->horiz_vel += d->horiz_accel;
    }
}

void super_tyrant_spawn_gib_blood(void *actor) {
    SuperTyrantCoreWork *work = (SuperTyrantCoreWork *)actor;
    s16 ofs[3];
    SuperTyrantGibBloodEntry *p;
    SuperTyrantPart *part;
    u32 i;

    i = 0;
    p = (SuperTyrantGibBloodEntry *)g_super_tyrant_gib_states;
    for (; i < STYR_GIB_PART_COUNT; i++, p++) {
        part = &F5_PTR_GET(work->parts, SuperTyrantPart)[p->part_id];
        if (p->blood_active != 0) {
            ofs[2] = 0;
            ofs[1] = 0;
            ofs[0] = 0;
            esp_spawn_basic(STYR_ESP_GIB_BLOOD, (actor_rand_u8() & BYTE_MASK) * STYR_RAND_YAW_STEP, part->world_mtx, ofs);
        }
    }
}

void super_tyrant_place_gibs(SuperTyrantPlaceWork *work, s16 base_x, s16 base_z) {
    s32 pad[2];
    VECTOR v;
    u32 i;
    SuperTyrantPlacePart *p;

    for (i = 0; i < STYR_GIB_PART_COUNT; i++) {
        s32 x = base_x + STYR_GIB_ARENA_ORIGIN_X;
        s32 z = base_z + STYR_GIB_ARENA_ORIGIN_Z;
        p = &F5_PTR_GET(work->parts, SuperTyrantPlacePart)[((SuperTyrantGibIdEntry *)g_super_tyrant_gib_states)[i].id];
        p->world_x = x + p->world_x;
        p->world_z = z + p->world_z;
        v.vx = p->world_x;
        v.vy = 0;
        v.vz = p->world_z;
        if (sca_check_actor_collision(&v, 0, 1 << work->col_floor_idx, STYR_GIB_COL_MASK) != 0) {
            p->flags = 0;
        }
        super_tyrant_set_part_tint(work, ((SuperTyrantGibIdEntry *)g_super_tyrant_gib_states)[i].id, STYR_GIB_TINT_GRAY, STYR_GIB_TINT_GRAY, STYR_GIB_TINT_GRAY);
    }
}

s32 super_tyrant_check_claw_hit(SuperTyrantClawWork *work, s32 part_idx, u16 frame_start, u16 frame_end, s32 arc_margin, s32 radius_bonus) {
    SVec vec;
    SuperTyrantClawWork *pl = (SuperTyrantClawWork *)g_player_actor;
    SuperTyrantClawPart *part;
    s16 old_x, old_z;
    s32 dx, dz;
    u32 dist;
    s32 a0, a1, tmp;
    s32 pa;
    u32 half, d1;

    old_x = work->prev_claw_x;
    old_z = work->prev_claw_z;
    part = F5_PTR(SuperTyrantClawPart, (u32)(part_idx * STYR_PART_STRIDE) + F5_PTR_ADDR(F5_PTR_GET(work->parts, u8)));
    work->prev_claw_x = part->world_x.h.lo;
    work->prev_claw_z = part->world_z.h.lo;
    if (work->anim_frame < frame_start || work->anim_frame > frame_end) {
        return 0;
    }
    dist = gte_sqrt_u32((work->pos_x.l - part->world_x.l) * (work->pos_x.l - part->world_x.l) + (work->pos_z.l - part->world_z.l) * (work->pos_z.l - part->world_z.l));
    dist += gte_sqrt_u32((work->pos_x.l - old_x) * (work->pos_x.l - old_x) + (work->pos_z.l - old_z) * (work->pos_z.l - old_z));
    d1 = dist + STYR_CLAW_BASE_REACH;
    dist = d1 + radius_bonus;
    half = dist >> 1;
    if (work->hit_confirmed == 0 && work->player_dist < half) {
        a0 = actor_atan2_xz(work->pos_x.h.lo, work->pos_z.h.lo, old_x, old_z);
        a1 = actor_atan2_xz(work->pos_x.h.lo, work->pos_z.h.lo, part->world_x.h.lo, part->world_z.h.lo);
        if (a1 < a0) {
            tmp = a0;
            a0 = a1;
            a1 = tmp;
        }
        a1 = (a1 - a0) & ANGLE_MASK;
        if (a1 >= ANGLE_180) {
            a0 = a1 + a0 - ANGLE_360;
            a1 = ANGLE_360 - a1;
        }
        a0 -= arc_margin;
        a1 += arc_margin * 2;
        pa = (actor_atan2_xz(work->pos_x.h.lo, work->pos_z.h.lo, pl->pos_x.h.lo, pl->pos_z.h.lo) - a0) & ANGLE_MASK;
        if (pa > 0 && pa < a1) {
            vec.x = ((SuperTyrantClawGameState *)g_game_state)->pl_pos_x_lo;
            vec.y = part->world_y.h.lo;
            vec.z = ((SuperTyrantClawGameState *)g_game_state)->pl_pos_z_lo;
            esp_spawn_basic(STYR_ESP_CLAW_HIT, work->rot_y, &k_gte_identity_mtx, &vec);
            work->hit_confirmed = 1;
            return 1;
        }
    }
    return 0;
}

s32 super_tyrant_angle_to_player(SuperTyrantAngleWork *work) {
 s16 d; s16 r; d = (actor_atan2_xz(work->x, work->z, ((SuperTyrantAngleWork *)g_player_actor)->x, ((SuperTyrantAngleWork *)g_player_actor)->z) - work->rot_y) & ANGLE_MASK; r = d; if (d > ANGLE_180) r = d | STYR_ANGLE_SIGN_EXT; { s32 t; do { t = (s16)r; } while (0); return (s16)t; } }

void super_tyrant_unused_stub(void) {

}

typedef struct {
    u8 pad00[0x08];
    u8 local_mtx[0x44];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    u8 pad58[0x120];
} SuperTyrantFootPart;

typedef struct {
    u8 pad00[0x14];
    u8 root_mtx[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot[3];
    u8 pad6A[0x1CA];
    F5_PTR_CELL(SuperTyrantFootPart) parts;
} SuperTyrantFootActor;

void super_tyrant_anchor_foot_pos(SuperTyrantFootActor *actor, s32 foot_side) {
    MATRIX mtx;
    SuperTyrantFootPart *p;
    void *m;

    m = actor->root_mtx;
    p = F5_PTR_GET(actor->parts, SuperTyrantFootPart);
    gte_rot_matrix_yxz(actor->rot, m);
    gte_comp_matrix_asm(m, p->local_mtx, &mtx);
    p = &p[foot_side * STYR_FOOT_SIDE_PART_STRIDE + 3];
    gte_comp_matrix_asm(&mtx, p[-2].local_mtx, &mtx);
    gte_comp_matrix_asm(&mtx, p[-1].local_mtx, &mtx);
    gte_comp_matrix_asm(&mtx, p[0].local_mtx, &mtx);
    actor->pos_x -= mtx.t[0] - p->world_x;
    actor->pos_z -= mtx.t[2] - p->world_z;
}

void super_tyrant_damage_player(s32 dmg_amount) {
    if (pl_apply_damage(dmg_amount, 0) & 2) {
        g_player_state_word = RE2_RTN_DEAD_0;
    }
}

enum SuperTyrantHeartPhase {
    STYR_HEART_INIT       = 0,
    STYR_HEART_EXPAND_IN  = 1,
    STYR_HEART_EXPAND_OUT = 2,
    STYR_HEART_SHRINK_IN  = 3,
    STYR_HEART_SHRINK_OUT = 4
};

enum SuperTyrantBleedTick {
    STYR_BLEED_TICK_START  = 0,
    STYR_BLEED_TICK_BURST1 = 4,
    STYR_BLEED_TICK_BURST2 = 7,
    STYR_BLEED_TICK_FINAL  = 10
};

enum SuperTyrantClawSwipeStep {
    STYR_SWIPE_INIT   = 0,
    STYR_SWIPE_ACTIVE = 1,
    STYR_SWIPE_FINISH = 2
};

void super_tyrant_update_heart_pulse(SuperTyrantHeartWork *work) {
    SuperTyrantHeartPart *part = &F5_PTR_GET(work->parts, SuperTyrantHeartPart)[5];

    switch (work->heart_phase) {
    case STYR_HEART_INIT:
        g_super_tyrant_heart_pulse_step = 0;
        work->heart_phase++;
    case STYR_HEART_EXPAND_IN:
        F5_PTR_GET(part->morph_data, SuperTyrantHeartMorph)->morph_weight = (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / STYR_HEART_PULSE_DENOM_U;
        morph_anim_eval_part_and_bones(work, part);
        if (++g_super_tyrant_heart_pulse_step == STYR_HEART_PULSE_MAX_STEP) {
            work->heart_phase++;
        }
        break;
    case STYR_HEART_EXPAND_OUT:
        if (--g_super_tyrant_heart_pulse_step == 0) {
            work->heart_phase++;
        }
        F5_PTR_GET(part->morph_data, SuperTyrantHeartMorph)->morph_weight = FX_ONE - (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / STYR_HEART_PULSE_DENOM_U;
        morph_anim_eval_part_and_bones(work, part);
        break;
    case STYR_HEART_SHRINK_IN:
        F5_PTR_GET(part->morph_data, SuperTyrantHeartMorph)->morph_weight = FX_ONE - (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / STYR_HEART_PULSE_DENOM_U;
        morph_anim_eval_part_and_bones(work, part);
        if (++g_super_tyrant_heart_pulse_step == STYR_HEART_PULSE_MAX_STEP) {
            work->heart_phase++;
        }
        break;
    case STYR_HEART_SHRINK_OUT:
        if (--g_super_tyrant_heart_pulse_step == 0) {
            work->heart_phase = 1;
        }
        F5_PTR_GET(part->morph_data, SuperTyrantHeartMorph)->morph_weight = (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / STYR_HEART_PULSE_DENOM_U;
        morph_anim_eval_part_and_bones(work, part);
        break;
    }
}

u32 super_tyrant_roll_flinch_bag(s32 bag_size, u32 *rem_ptr, u32 *bits_ptr) {
    u32 size;
    u32 next_rem;
    u32 bits;
    u32 rem;

    rem = *rem_ptr;
    if ((rem >= STYR_FLINCH_BAG_MAX_P1) || (next_rem = rem - 1, *rem_ptr = next_rem, (next_rem == 0))) {
        size = bag_size & BYTE_MASK;
        *rem_ptr = size;
        *bits_ptr = S32_SIGN_BIT_U >> ((u32) (actor_rand_u8() & BYTE_MASK) % size);
    }
    bits = *bits_ptr;
    *bits_ptr = bits * 2;
    return bits >> 31;
}

void super_tyrant_spawn_world_esp(SuperTyrantEspWork *work, s32 esp_bank, s32 esp_id, s32 esp_param, s32 yaw, s32 part_idx, void *local_ofs_ptr) {
    SuperTyrantEspVec sv;
    SuperTyrantEspPart *p;

    p = &F5_PTR_GET(work->parts, SuperTyrantEspPart)[part_idx];
    gte_apply_matrix_sv_asm(p->world_mtx, local_ofs_ptr, &sv);
    sv.vx += p->world_x_lo;
    sv.vy += p->world_y_lo;
    sv.vz += p->world_z_lo;
    esp_spawn_basic((esp_bank << 24) | (esp_id << 16) | esp_param, (s16)yaw, &k_gte_identity_mtx, &sv);
}

void super_tyrant_spawn_part_esp(void *actor, s32 esp_bank, s32 esp_id, s32 esp_param, s32 yaw, s32 part_idx, s32 local_ofs_ptr) {
    SuperTyrantCoreWork *work = (SuperTyrantCoreWork *)actor;
    esp_spawn_basic((esp_bank << 24) | (esp_id << 16) | esp_param, (s16)yaw, F5_PTR_GET(work->parts, SuperTyrantPart)[part_idx].world_mtx, F5_PTR(void, local_ofs_ptr));
}

void super_tyrant_spawn_hit_blood(SuperTyrantBloodWork *work, s32 count, s32 esp_bank, s32 esp_id, s32 esp_param, s32 flags) {
    s32 base;
    u32 n;
    SuperTyrantHitBloodEntry *e;

    base = 0;
    n = STYR_HIT_BLOOD_TBL_TOTAL;
    if (flags & 2) {
        if (actor_same_facing_hemi(work, g_player_actor)) {
            base = STYR_HIT_BLOOD_HEMI_COUNT;
        }
        n = STYR_HIT_BLOOD_HEMI_COUNT;
    }
    if (flags & 1) {
        n = 6;
        base += (u8)(work->hit_zone % 3) * 6;
    }
    while (count--) {
        e = &k_super_tyrant_hit_blood_tbl[base + (u32)(actor_rand_u8() & BYTE_MASK) % n];
        if (flags & 4) {
            super_tyrant_spawn_part_esp(work, esp_bank, esp_id, esp_param, work->rot_y + e->yaw_ofs, e->part_idx, (s32)F5_PTR_ADDR(e));
        } else {
            super_tyrant_spawn_world_esp((SuperTyrantEspWork *)work, esp_bank, esp_id, esp_param, work->rot_y + e->yaw_ofs, e->part_idx, e);
        }
    }
}

void super_tyrant_tick_bleed_fx(SuperTyrantCoreWork *work) {
    u8 step;

    step = work->fx_step_a;
    switch (step) {
    case STYR_BLEED_TICK_START:
        g_super_tyrant_bleed_hit_zone_word = (s32) work->hit_zone;
        super_tyrant_spawn_hit_blood((SuperTyrantBloodWork *)work, 1, 0, 6, STYR_BLEED_SCALE_INIT, 3);
        F5_FPTR_SET(work->fx_cb_primary, SuperTyrantCoreFxFn, (SuperTyrantCoreFxFn)super_tyrant_tick_bleed_fx);
        work->fx_step_a++;
        return;
    case STYR_BLEED_TICK_BURST1:
    case STYR_BLEED_TICK_BURST2:
    case STYR_BLEED_TICK_FINAL:
        g_super_tyrant_bleed_saved_zone.word = (s32) work->hit_zone;
        work->hit_zone = g_super_tyrant_bleed_hit_zone;
        if (((SuperTyrantBleedGameState *)g_game_state)->status_flags & STYR_STATUS_FLAG_HIT_WINDOW) {
            super_tyrant_spawn_hit_blood((SuperTyrantBloodWork *)work, 1, 0, 6, STYR_BLEED_SCALE_TICK, 3);
        }
        work->hit_zone = g_super_tyrant_bleed_saved_zone.bytes.low;
        if (work->fx_step_a == STYR_BLEED_TICK_FINAL) {
            F5_FPTR_SET(work->fx_cb_primary, SuperTyrantCoreFxFn, NULL);
        }
    default:
        work->fx_step_a++;
        return;
    }
}

void super_tyrant_stagger_player(void *attacker_ptr) {
    SuperTyrantStaggerPlayer *p = (SuperTyrantStaggerPlayer *)g_player_actor;
    F5_PTR_SET(p->attacker_ptr, void, attacker_ptr);
    p->routine_word = RE2_RTN_DAMAGE_0;
    ((u8 *)p)[5] += actor_same_facing_hemi(attacker_ptr, p);
}

typedef struct {
    u8 pad00[4];
    union {
        s32 state_word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 step;
            u8 substep;
        } bytes;
    } state;
    u8 pad08[0x20];
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_x;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_y;
    union {
        s32 full;
        struct {
            s16 hi;
            s16 lo;
        } half;
    } pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x1BC];
    s32 hit_param_a;
    s32 hit_param_b;
    u8 pad22C[0x24];
    F5_PTR_CELL(void) attacker;
} SuperTyrantPlayerRef;

void super_tyrant_knockback_player(SuperTyrantPlayerRef *attacker, s32 hit_x, s32 hit_z, s32 part_idx) {
    SuperTyrantPlayerRef *pl;

    pl = (SuperTyrantPlayerRef *)g_player_actor;
    pl->state.state_word = STYR_PL_RTN_KNOCKBACK;
    if (actor_same_facing_hemi(attacker, pl) & BYTE_MASK) {
        actor_turn_toward_yaw(pl, attacker->rot_y, ANGLE_45);
        pl->state.bytes.sub_state++;
    } else {
        actor_turn_toward_yaw(pl, (s16) ((u16) attacker->rot_y - ANGLE_180), ANGLE_45);
    }
    F5_PTR_SET(pl->attacker, void, attacker);
    pl->hit_param_a = attacker->hit_param_a;
    pl->hit_param_b = attacker->hit_param_b;
}

void super_tyrant_tick_spark_fx(SuperTyrantCoreWork *work) {
    void *part_mtx;
    SuperTyrantPart *parts;

    parts = F5_PTR_GET(work->parts, SuperTyrantPart);
    if (work->fx_step_a == 0) {
        F5_PTR_SET(g_super_tyrant_spark_fx_cursor, SuperTyrantSparkFxEntry, k_super_tyrant_spark_fx_tbl);
        F5_FPTR_SET(work->fx_cb_primary, SuperTyrantCoreFxFn, (SuperTyrantCoreFxFn)super_tyrant_tick_spark_fx);
        work->fx_step_a = (u8) (work->fx_step_a + 1);
        return;
    }
    do {
        if (!(F5_PTR_GET(g_super_tyrant_spark_fx_cursor, SuperTyrantSparkFxEntry)->flags & 2)) {
            part_mtx = parts[F5_PTR_GET(g_super_tyrant_spark_fx_cursor, SuperTyrantSparkFxEntry)->part_idx].world_mtx;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + STYR_SPARK_SCALE_BASE) | STYR_ESP_SPARK_BANK, 0, part_mtx, F5_PTR_GET(g_super_tyrant_spark_fx_cursor, SuperTyrantSparkFxEntry));
        }
    } while (F5_PTR_POSTINC(g_super_tyrant_spark_fx_cursor, SuperTyrantSparkFxEntry)->flags & 1);
    if (work->fx_step_a == STYR_SPARK_MAX_STEP) {
        F5_FPTR_SET(work->fx_cb_primary, SuperTyrantCoreFxFn, NULL);
    }
    work->fx_step_a = (u8) (work->fx_step_a + 1);
}

void super_tyrant_spawn_body_flames(void *actor) {
    SuperTyrantCoreWork *work = (SuperTyrantCoreWork *)actor;
    u32 i;
    SuperTyrantPart *base = F5_PTR_GET(work->parts, SuperTyrantPart);

    for (i = 0; i < STYR_BODY_FLAME_COUNT; i++) {
        esp_spawn_ext(
            k_super_tyrant_body_flame_tbl[i].esp_param | STYR_ESP_BODY_FLAME_BASE,
            (work->rot_y << 16) | (i + STYR_BODY_FLAME_SLOT_BASE),
            base[k_super_tyrant_body_flame_tbl[i].part_idx].world_mtx,
            &k_super_tyrant_body_flame_tbl[i]
        );
    }
}

void super_tyrant_char_part(SuperTyrantCharWork *work, s32 part_idx) {
    SuperTyrantCharPart *p = &F5_PTR_GET(work->parts, SuperTyrantCharPart)[part_idx];
    u16 rot;

    p->be_flg |= STYR_CHAR_PART_FLAGS;
    rot = work->rot_y;
    p->char_flags = S16_SIGN_BIT;
    p->char_ofs_z = 0;
    p->char_ofs_y = -STYR_CHAR_PART_OFS_Y;
    p->char_param_0 = 0;
    p->char_param_1 = 0;
    p->tint_rgb = STYR_CHAR_TINT_RGB;
    p->char_rot_y = rot + ANGLE_180;
}

void super_tyrant_scale_sound_up(void) {
    u32 i;
    for (i = 0; i < STYR_MIRROR_DISP_TBL_LEN; i++) {
        g_mirror_normal_disp_table[i] *= 6;
    }
}

void super_tyrant_scale_sound_down(void) {
    u32 i;
    for (i = 0; i < STYR_MIRROR_DISP_TBL_LEN; i++) {
        g_mirror_normal_disp_table[i] = (s16)g_mirror_normal_disp_table[i] / 6;
    }
}

void super_tyrant_set_part_tint(void *actor, s32 part_idx, s32 tint_r, s32 tint_g, s32 tint_b) {
    SuperTyrantPart *part;

    part = F5_PTR(SuperTyrantPart, (part_idx * (s32)sizeof(SuperTyrantPart)) + (s32)F5_PTR_ADDR(F5_PTR_GET(((SuperTyrantCoreWork *)actor)->parts, SuperTyrantPart)));
    part->tint_rgba = (part->tint_rgba & STYR_TINT_ALPHA_MASK) | ((tint_b << 16) | (tint_g << 8) | tint_r);
}

void super_tyrant_position_player_front(SuperTyrantPlayerRef *work, s32 dist) {
    SuperTyrantFrontPosVec sv;
    SuperTyrantPlayerRef *pl;
    s16 z;
    s16 az;

    pl = (SuperTyrantPlayerRef *)g_player_actor;
    sv.vx = dist;
    sv.vy = 0;
    sv.vz = 0;
    camutil_rotate_vec_y(work->rot_y, &sv, &sv);
    sv.vx += work->pos_x.half.lo;
    az = work->pos_z.half.lo;
    pl->pos_x.full = sv.vx;
    z = sv.vz + az;
    pl->pos_z.full = z;
    sv.vz = z;
    pl->rot_y = actor_atan2_xz(pl->pos_x.half.lo, pl->pos_z.half.lo, work->pos_x.half.lo, work->pos_z.half.lo) - STYR_PL_FRONT_YAW_BIAS;
}

void super_tyrant_apply_knockback_vel(SuperTyrantKnockbackWork *work, s16 yaw) {
    SuperTyrantKnockbackVec vec;
    MATRIX mat;

    vec.y = yaw;
    vec.x = 0;
    vec.z = 0;
    gte_rot_matrix_yxz(&vec, &mat);
    gte_apply_matrix_sv_asm(&mat, &work->vel_x, &vec);
    work->pos_x += vec.x;
    work->pos_z += vec.z;
}

typedef struct {
    u8 pad00[3];
    u8 flags;
    u8 pad04[6];
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 pad0D[0x0F];
    u16 pos_x;
    s16 pos_y;
    u16 pos_z;
    u8 pad22[4];
    s16 range;
} SuperTyrantAuraLight;

typedef struct {
    u8 pad00[0x2C];
    F5_PTR_CELL(SuperTyrantAuraLight) lights;
} SuperTyrantRoomLights;

void super_tyrant_update_aura_light(SuperTyrantPlayerRef *work) {
    SuperTyrantAuraLight *light;

    light = F5_PTR_GET(((SuperTyrantRoomLights *)F5_PTR_GET(((SuperTyrantAuraGameState *)g_game_state)->room_lights_ptr, u8))->lights, SuperTyrantAuraLight) + ((SuperTyrantAuraGameState *)g_game_state)->light_slot_idx;
    if (((SuperTyrantAuraGameState *)g_game_state)->frame_toggle != 0) {
        light->color_r = STYR_AURA_HI_R;
        light->color_g = STYR_AURA_HI_G;
        light->color_b = 0;
        light->range = STYR_AURA_HI_RANGE;
    } else {
        light->color_r = STYR_AURA_LO_R;
        light->color_g = STYR_AURA_LO_G;
        light->color_b = 0;
        light->range = STYR_AURA_LO_RANGE;
    }
    light->flags = 0;
    light->pos_x = (u16)work->pos_x.half.lo;
    light->pos_y = (u16)work->pos_y.half.lo - STYR_AURA_Y_OFS;
    light->pos_z = (u16)work->pos_z.half.lo;
}

void super_tyrant_update(SuperTyrantUpdateWork *work) {
    blk_path_update_enemy_route(work, &g_player_pos, 0, 0);
    if (((SuperTyrantUpdateGameState *)g_game_state)->scenario_flags & STYR_SCEN_FLAG_FREEZE) {
        return;
    }
    if (work->hit_cooldown & BIT_MASK_7) {
        work->hit_cooldown--;
    }
    if (((SuperTyrantUpdateGameState *)g_game_state)->pl_weapon_id == WPN_ROCKET_LAUNCHER) {
        work->hit_cooldown |= S8_SIGN_BIT;
    } else {
        work->hit_cooldown &= ~S8_SIGN_BIT;
    }
    if ((work->ai_flags & 2) && (((SuperTyrantUpdateGameState *)g_game_state)->event_flags & STYR_EVENT_FLAG_ROCKET_FIRED) && statmenu_has_weapon_ammo(((SuperTyrantUpdateGameState *)g_game_state)->pl_weapon_id & ANGLE_MASK) != 0) {
        ((SuperTyrantUpdateGameState *)g_game_state)->event_flags &= ~STYR_EVENT_FLAG_ROCKET_FIRED;
        if (!(work->status_flags & STYR_STATUS_INVULN_ROCKET)) {
            s16 ang = (actor_atan2_xz(((SuperTyrantUpdateGameState *)g_game_state)->pl_pos_x_lo, ((SuperTyrantUpdateGameState *)g_game_state)->pl_pos_z_lo, work->x.s.lo, work->z.s.lo) - ((SuperTyrantUpdateGameState *)g_game_state)->pl_rot_y) & ANGLE_MASK;
            if (ang > ANGLE_180) {
                ang |= STYR_ANGLE_SIGN_EXT;
            }
            if (((SuperTyrantUpdateGameState *)g_game_state)->status_flags & STYR_STATUS_FLAG_HIT_WINDOW) {
                s32 d = ang;
                if (d < 0) {
                    d = -d;
                }
                if (d < STYR_AIM_CONE_HALF) {
                    work->state.w = RE2_RTN_DEAD_0;
                    ((SuperTyrantUpdateGameState *)g_game_state)->status_flags &= ~STYR_STATUS_FLAG_HIT_WINDOW;
                }
            }
        }
    }
    work->far_chase_flag = 0;
    F5_FPTR_GET(k_super_tyrant_main_state_tbl[work->state.b.b0], k_super_tyrant_main_state_tbl_PcFn)(work, work->anim_data_ptr, work->bone_data_ptr);
    if (!(work->ai_flags & 4)) {
        super_tyrant_update_heart_pulse((SuperTyrantHeartWork *)work);
    }
    if (work->aura_light_active != 0) {
        super_tyrant_update_aura_light((SuperTyrantPlayerRef *)work);
    }
    actor_trigger_anim_sfx(work);
    if (F5_FPTR_GET(work->fx_cb_primary, SuperTyrantUpdateFxFn) != NULL) {
        F5_FPTR_GET(work->fx_cb_primary, SuperTyrantUpdateFxFn)(work);
    }
    if (F5_FPTR_GET(work->fx_cb_secondary, SuperTyrantUpdateFxFn) != NULL) {
        F5_FPTR_GET(work->fx_cb_secondary, SuperTyrantUpdateFxFn)(work);
    }
    col_resolve_actor_all(work);
    col_check_actor_bg(work, STYR_BG_COL_RADIUS);
    if (work->hp < STYR_HP_ENRAGE_THRESH) {
        work->enraged_flag = 1;
    }
    if (work->hp < STYR_HP_MIN_FLOOR) {
        work->hp = STYR_HP_MIN_FLOOR;
    }
    if (work->attack_cooldown > 0) {
        work->attack_cooldown--;
    }
    work->dash_timer++;
}

void super_tyrant_init(SuperTyrantInitWork *work, s32 anim_bank_a, s32 anim_bank_b) {
    F5_PTR_SET(((SuperTyrantInitGameState *)g_game_state)->pl_grab_cb, void, (void *)super_tyrant_player_grab_update);
    work->routine_word = STYR_RTN_INTRO;
    work->anim_state = 0;
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), FX_ONE);
    work->floor_id = 5;
    work->ai_var_2 = 0;
    work->ai_var_1 = 0;
    work->ai_var_0 = 0;
    work->be_flg |= STYR_BE_FLAGS_INIT;
    if (((SuperTyrantInitGameState *)g_game_state)->game_flags & STYR_GAME_FLAG_EASY) {
        work->hp = k_super_tyrant_easy_hp_bonus + STYR_INIT_BASE_HP;
    } else {
        work->hp = k_super_tyrant_normal_hp_bonus + STYR_INIT_BASE_HP;
    }
    work->ai_flags = 2;
    work->scale_param = 1;
    work->heart_phase = 0;
    work->col_rad_y = -STYR_INIT_COL_HEIGHT;
    work->fx_step_a = 0;
    work->fx_step_b = 0;
    work->fx_cb_primary = 0;
    work->fx_cb_secondary = 0;
    work->attack_cooldown = 0;
    work->dash_timer = 0;
    work->aura_light_active = 0;
    work->ai_var_3 = 0;
    work->ai_var_4 = 0;
    work->enraged_flag = 0;
    work->far_chase_flag = 0;
    work->col_ofs_z = 0;
    work->col_rad_x = 0;
    work->col_ofs_x = STYR_INIT_COL_RADIUS;
    work->col_ceil = STYR_INIT_COL_HEIGHT;
    work->col_rad_z = STYR_INIT_COL_RADIUS;
    work->col_ofs_y = STYR_INIT_COL_RADIUS;
    work->col_floor = STYR_INIT_COL_RADIUS;
    work->sight_range = STYR_INIT_SIGHT_RANGE;
    super_tyrant_spawn_body_flames(work);
    shadow_alloc_slot(work->shadow_work, 0, STYR_SHADOW_SIZE_PACKED, 0, work->pos_x);
}

void super_tyrant_move(void *actor, s32 anim_bank_a, s32 anim_bank_b) {
    SuperTyrantCoreWork *work = (SuperTyrantCoreWork *)actor;
    F5_FPTR_GET(k_super_tyrant_move_think_tbl[work->routine.b.sub_state], SuperTyrantMoveFn)(actor, anim_bank_a, anim_bank_b);
    F5_FPTR_GET(k_super_tyrant_move_exec_tbl[work->routine.b.sub_state], SuperTyrantMoveFn)(actor, anim_bank_a, anim_bank_b);
    em_util_reset_anim_on_state(actor, work->prev_routine_word);
    work->prev_routine_word = work->routine.word;
}

void super_tyrant_idle_think(void) {

}

void super_tyrant_idle_exec(void *actor, s32 anim_bank_a, s32 anim_bank_b) {
    SuperTyrantCoreWork *work = (SuperTyrantCoreWork *)actor;
    if (work->routine.b.step == 0) {
        work->anim_state = STYR_ANIM_IDLE_POSE;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_bank_a), F5_PTR(void, anim_bank_b), FX_ONE);
    }
}

void super_tyrant_chase_think(void) {

}

static inline s32 iabs(s32 x) {
    return x < 0 ? -x : x;
}

void super_tyrant_chase_exec(SuperTyrantChaseWork *work) {
    s16 ang = super_tyrant_angle_to_player((SuperTyrantAngleWork *)work);

    if (work->player_dist >= STYR_DIST_FAR_CHASE) {
        work->far_chase_flag = 1;
    }
    if (((SuperTyrantChaseGameState *)g_game_state)->pl_hp < 0) {
        work->routine.w = STYR_RTN_VICTORY;
        return;
    }
    if (work->dash_timer >= STYR_DASH_COOLDOWN && iabs(ang) < STYR_AIM_CONE_HALF && work->player_dist >= STYR_DIST_DASH_MIN) {
        work->routine.w = STYR_RTN_DASH_CHARGE;
        work->dash_timer = 0;
    } else if (((SuperTyrantChaseGameState *)g_game_state)->pl_hp >= 0 && work->attack_cooldown == 0) {
        u32 dist = STYR_DIST_SWIPE_NORM;
        if ((actor_rand_u8() & BIT_MASK_6) == 1) {
            dist = STYR_DIST_SWIPE_WIDE;
        }
        if (((SuperTyrantChaseGameState *)g_game_state)->pl_hp < STYR_PL_HP_CAUTION) {
            dist = STYR_DIST_SWIPE_CLOSE;
        }
        if (work->player_dist < dist) {
            if (((SuperTyrantChaseGameState *)g_game_state)->pl_hp >= STYR_PL_HP_DANGER) {
                if (iabs(ang) < STYR_SWIPE_CONE_MAX) {
                    if (work->prev_player_ang < ang && (u32)(actor_rand_u8() & 3) < 3U) {
                        work->routine.w = STYR_RTN_DOUBLE_SLASH;
                    } else if (ang < STYR_SWIPE_SINGLE_ANG_MAX && (u32)(actor_rand_u8() & 3) < 3U) {
                        work->routine.w = RE2_RTN_MOVE_2;
                    } else {
                        work->routine.w = STYR_RTN_DOUBLE_SLASH;
                    }
                } else {
                    goto far_check;
                }
            } else {
                work->routine.w = STYR_RTN_DOUBLE_SLASH;
            }
        } else {
        far_check:
            dist = STYR_DIST_CHARGE_NORM;
            if ((actor_rand_u8() & BIT_MASK_6) == STYR_CHARGE_RAND_TAG) {
                dist = STYR_DIST_CHARGE_SHORT;
            }
            if (work->player_dist > dist && work->player_dist < STYR_DIST_CHARGE_MAX && iabs(ang) < STYR_AIM_CONE_HALF && work->attack_cooldown == 0) {
                work->routine.w = STYR_RTN_DASH_CHARGE;
            } else {
                actor_turn_toward_xz(work, work->route_target_x, work->route_target_z, STYR_CHASE_TURN_RATE);
            }
        }
    }
    if (work->routine.b.b2 == 0) {
        em_util_step_anim_move_xz(work, 1, STYR_CHASE_ANIM_BLEND, 0);
        actor_turn_toward_xz(work, work->route_target_x, work->route_target_z, STYR_CHASE_TURN_RATE);
    }
    work->prev_player_ang = ang;
}

void super_tyrant_claw_swipe_think(void) {

}

void super_tyrant_claw_swipe_exec(SuperTyrantSwipeWork *work) {
    SuperTyrantSwipeOfsVec sv = k_super_tyrant_claw_swipe_ofs;
    SuperTyrantSwipeTargetPos pos;
    s32 ang;

    ang = super_tyrant_angle_to_player((SuperTyrantAngleWork *)work);
    switch (work->state.b.b2) {
    case STYR_SWIPE_INIT:
        work->hit_confirmed = 0;
        work->anim_frame = 0;
        work->state.b.b2++;
    case STYR_SWIPE_ACTIVE:
        if (super_tyrant_check_claw_hit((SuperTyrantClawWork *)work, STYR_CLAW_PART_IDX, STYR_SWIPE_HIT_FRM_START, STYR_SWIPE_HIT_FRM_END, STYR_SWIPE_ARC_MARGIN, ((SuperTyrantSwipeGameState *)g_game_state)->pl_hit_radius) != 0) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(STYR_RUMBLE_RAMP_DUR, STYR_RUMBLE_RAMP_START, STYR_RUMBLE_RAMP_END, 2);
            super_tyrant_stagger_player(work);
            sndmgr_queue_actor_sfx(5, work);
            work->attack_cooldown = STYR_SWIPE_COOLDOWN;
            if (!(work->ai_flags & 8)) {
                work->dash_timer = 0;
                super_tyrant_damage_player(STYR_SWIPE_DMG);
            }
        }
        work->state.b.b2 += em_util_step_anim_move_xz(work, 2, STYR_SWIPE_ANIM_BLEND, 0);
        actor_turn_toward_xz(work, ((SuperTyrantSwipeGameState *)g_game_state)->pl_pos_x, ((SuperTyrantSwipeGameState *)g_game_state)->pl_pos_z, STYR_SWIPE_TURN_RATE);
        if (work->ai_flags & 8) {
            ((SuperTyrantSwipeGameState *)g_game_state)->scenario_flags |= STYR_SCEN_FLAG_GRAB_LOCK;
            if (work->hit_confirmed != 0 && (u16)(ang + STYR_GRAB_ANG_BIAS) < STYR_GRAB_ANG_SPAN && work->player_dist < STYR_GRAB_DIST_MAX) {
                actor_turn_toward_xz(g_player_actor, work->pos_x, work->pos_z, STYR_GRAB_PULL_TURN);
                camutil_rotate_vec_y(work->rot_y, &sv, &sv);
                pos.vx = work->pos_x + sv.vx;
                pos.vz = work->pos_z + sv.vz;
                em_util_move_toward_xz(&g_player_pos, &pos, STYR_GRAB_PULL_STEP);
            }
        }
        if (work->anim_frame == STYR_GRAB_CHECK_FRM) {
            if (work->hit_confirmed != 0 && ((SuperTyrantSwipeGameState *)g_game_state)->pl_hp >= 0 && (u16)(ang + STYR_GRAB_ANG_BIAS) < STYR_GRAB_ANG_SPAN && work->player_dist < STYR_GRAB_DIST_MAX) {
                work->state.w = STYR_RTN_GRAB_FOLLOWUP;
            }
            if (work->anim_frame == STYR_GRAB_CHECK_FRM && (work->ai_flags & 8)) {
                work->state.w = STYR_RTN_GRAB_FOLLOWUP;
            }
        }
        break;
    case STYR_SWIPE_FINISH:
        work->state.w = RE2_RTN_MOVE_1;
        break;
    }
}

void super_tyrant_double_slash_think(void) {

}
