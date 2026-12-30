/* enemies/em_moth.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Moth AI / state / flag constants */
#define MOTH_GAME_STOP_FLG             0x20000000
#define MOTH_GAME_EASY_FLG             0x20
#define MOTH_GAME_PARTNER_ACTIVE_FLG   0x10000000
#define MOTH_GLOBAL_GRAB_LOCK_FLG      0x20
#define MOTH_GLOBAL_GRAB_LOCK_CLR      0xFFDF
#define MOTH_BE_FLG_COL_MASK           0x1C000000
#define MOTH_BE_FLG_AIRBORNE           0x18000000
#define MOTH_BE_FLG_GROUND             0x0C000000
#define MOTH_BE_FLG_INIT               0xC00000
#define MOTH_BE_FLG_CORPSE             0x42
#define MOTH_BG_COL_MASK               0x400
#define MOTH_INVULN_GRAB_FLG           0x80
#define MOTH_INVULN_CLEAR_MASK         0x7F
#define MOTH_ATTR_PERCH_START_FLG      0x10
#define MOTH_PART_WING_BACKUP_FLG      0x4000
#define MOTH_PART_SCALE_ENABLE_FLG     0x400
#define MOTH_PART_MELT_ENABLE_FLG      0x10
#define MOTH_PART_GIB_LAUNCH_FLG       0x44A
#define MOTH_PART_TINT_OFS             0x60
#define MOTH_PART_STRIDE               0x178
#define MOTH_PART_COUNT_BODY           13U
#define MOTH_AI_EXTRA_WORDS            12
#define MOTH_AI_STATE_PERCHED          0xA
#define MOTH_AI_STATE_ARC_FLY          0xB
#define MOTH_WING_PART_FLAME_BASE      0xC
#define MOTH_WING_PART_EXPL_START      14
#define MOTH_WING_PART_EXPL_END        18
#define MOTH_WING_FX_SLOT_RIGHT_MID    0xA
#define MOTH_ANIM_EVENT_STEP_BIT       0x10000
#define MOTH_MOVE_FLG_GRAB_CLR         0xFE

/* Moth HP, collision dimensions, shadow, and range thresholds */
#define MOTH_HP_NORMAL                 0xFA
#define MOTH_HP_EASY                   0xC8
#define MOTH_SCORCH_HP_INIT            0x1E
#define MOTH_SCORCH_HP_HIT             0x0F
#define MOTH_SHADOW_PACKED_SIZE        0x057807D0
#define MOTH_COL_RAD                   0x320
#define MOTH_COL_HEIGHT                0x578
#define MOTH_COL_DEPTH_GROUND          0x3E8
#define MOTH_COL_DEPTH_PERCHED         0x7D0
#define MOTH_DETECT_RANGE              0x384
#define MOTH_DIST_MASK                 0x3FFFFFFF
#define MOTH_DIST_FLAG_MASK            0xC0000000
#define MOTH_DIST_PARTNER_VALID        0x40000000
#define MOTH_DIST_FAR_THRESH           0x2711
#define MOTH_DIST_MID_THRESH           0x1771
#define MOTH_DIST_APPROACH_FAR         10000
#define MOTH_DIST_APPROACH_MID         6000
#define MOTH_DIST_PURSUE_CLOSE         3000
#define MOTH_DIST_CHASE_STOP           0x6A4
#define MOTH_GRAB_CONE_DIST            0x73A
#define MOTH_GRAB_CONE_ANGLE           0x180
#define MOTH_GRAB_PUSH_NEAR            500
#define MOTH_GRAB_PUSH_FAR             1000
#define MOTH_SWOOP_DAMAGE              0x14

/* Moth routine words, sub-steps, and packed animation states */
#define MOTH_RTN_WALL_FLEE             RE2_BE4(0x01060000)
#define MOTH_RTN_RECOVER               RE2_BE4(0x01090000)
#define MOTH_RTN_LAND_IDLE             RE2_BE4(0x010C0000)
#define MOTH_RTN_PLAYER_GRAB           RE2_BE4(0x05000000)
#define MOTH_RTN_CORPSE                RE2_BE4(0x07000000)
#define MOTH_SUB_STEP_1                RE2_BE2(0x100)
#define MOTH_SUB_STEP_2                RE2_BE2(0x200)
#define MOTH_SUB_STEP_3                0x300
#define MOTH_ANIM_SPD_1X               0x100
#define MOTH_ANIM_SPD_2X               0x200
#define MOTH_ANIM_IDLE                 0xF00
#define MOTH_ANIM_LAND_RESET           0x700
#define MOTH_ANIM_PL_GRAB_START        RE2_BE4(0x01000F00)
#define MOTH_ANIM_TAKEOFF              RE2_BE4(0x01000700)
#define MOTH_ANIM_CRAWL_APPROACH       RE2_BE4(0x02000F00)
#define MOTH_ANIM_KNOCKDOWN            RE2_BE4(0x03000000)
#define MOTH_ANIM_ARC_RECOVER          RE2_BE4(0x03000700)
#define MOTH_ANIM_TURN_CRAWL           RE2_BE4(0x03000F00)
#define MOTH_ANIM_FALL_RECOVERY        RE2_BE4(0x04000000)
#define MOTH_ANIM_SWOOP_GLIDE          RE2_BE4(0x04000700)
#define MOTH_ANIM_AIR_HOVER            RE2_BE4(0x04000F00)
#define MOTH_ANIM_WALL_CLING           RE2_BE4(0x05000F00)
#define MOTH_ANIM_DEATH_COLLAPSE       RE2_BE4(0x07000F00)
#define MOTH_ANIM_PERCHED_IDLE         RE2_BE4(0x08000000)
#define MOTH_ANIM_GRAB_LATCH           RE2_BE4(0x09000F00)
#define MOTH_ANIM_GRAB_DRAIN           RE2_BE4(0x0A000000)

/* Moth motion, timers, wings, FX, tints, and rumble */
#define MOTH_FLOOR_CLEARANCE_Y         0x30F
#define MOTH_ARC_FLOOR_CLEARANCE_Y     0xC3
#define MOTH_TAKEOFF_VEL_Y_STEP        0x14
#define MOTH_TAKEOFF_LIFT_Y            0x36
#define MOTH_LAND_BOUNCE_VEL_Y         0x50
#define MOTH_LAND_DECEL_X              0xA
#define MOTH_LAND_MIN_VEL_X            0xB
#define MOTH_LAND_GRAV_Y               0x1E
#define MOTH_SHORT_WAIT_BASE           0xF
#define MOTH_GRAB_APPROACH_FRAMES      26
#define MOTH_GRAB_LATCH_TIMER          0x14
#define MOTH_GRAB_TURN_STEP            0x18
#define MOTH_GRAB_PULL_Y               0x37
#define MOTH_GRAB_WOBBLE_Y             0x20
#define MOTH_RELEASE_VEL_X             0x64
#define MOTH_RELEASE_VEL_Y             0x28
#define MOTH_FALL_TERM_VEL_Y           0x1F4
#define MOTH_ATTACK_COOLDOWN_STD       0x3C
#define MOTH_ATTACK_COOLDOWN_LONG      0x78
#define MOTH_IDLE_WAIT_BASE            0x1E
#define MOTH_IDLE_WAIT_QUICK           0x14
#define MOTH_TURN_RATE                 0x30
#define MOTH_TURN_STEP_INIT            0x3C
#define MOTH_CRAWL_SPD_WINGLESS        0x32
#define MOTH_CRAWL_SPD_WINGED          0x4B
#define MOTH_CRAWL_SPD_SLOW            0x25
#define MOTH_CRAWL_TURN_STEP           0x10
#define MOTH_CRAWL_WOBBLE_MASK         0xE
#define MOTH_PURSUE_TURN_STEP          24
#define MOTH_PURSUE_WOBBLE_INIT_BASE   31
#define MOTH_PURSUE_WOBBLE_MIN         15
#define MOTH_PERCH_WAIT_BASE           0x96
#define MOTH_PERCH_DROP_VEL_X          0x46
#define MOTH_PERCH_DROP_SPIN           0x40
#define MOTH_PERCH_DROP_GRAV           0xA
#define MOTH_HOVER_BOB_HALF_PERIOD     0xF
#define MOTH_HOVER_VERT_STEP           0x6F
#define MOTH_POISON_DUST_OFS_X         0x400
#define MOTH_POISON_DUST_OFS_Z         0x600
#define MOTH_POISON_DUST_SCALE         0x10
#define MOTH_POISON_DUST_BASE_Y        0x32
#define MOTH_CHASE_TIMER_INIT_U        0x1C2U
#define MOTH_FALL_TURN_SPD             0x100
#define MOTH_FALL_MIN_VEL_Y            40
#define MOTH_FALL_RECOVERY_TIMER       40
#define MOTH_SCORCH_STAGE_DIV          10
#define MOTH_BURN_SFX_COOLDOWN         15
#define MOTH_WING_BURST_FLAP_CNT_U     0xCU
#define MOTH_WING_AMP_INIT             0x100
#define MOTH_WING_STATE_FLAP_FLG       0x80
#define MOTH_WING_MASK_NO_X_FLG        0x40
#define MOTH_WING_MASK_NO_Y_FLG        0x80
#define MOTH_WING_MASK_PART_L          0x83
#define MOTH_WING_MASK_PART_R          0x84
#define MOTH_WING_ANGLE_MIN            0x100
#define MOTH_WING_ANGLE_LOW_THRESH     0xFF
#define MOTH_WING_ANGLE_STEP           0x200
#define MOTH_WING_ANGLE_MAX            0x300
#define MOTH_BURN_TIMER_INIT           0x20
#define MOTH_BURN_TIMER_SHORT          0x10
#define MOTH_BURN_SCALE_INIT           0xFFF
#define MOTH_BURN_SCALE_STEP           0x80
#define MOTH_BURN_SCALE_MIN            0x400
#define MOTH_SPARK_TIMER_HIT           0x14
#define MOTH_SPARK_TIMER_DEATH         0x2D
#define MOTH_GIB_VEL_X                 0x1E
#define MOTH_GIB_VEL_Y                 0x14
#define MOTH_GIB_SCALE                 0xC00
#define MOTH_MELT_RATE                 0x1E
#define MOTH_MELT_SCALE_MIN_EX         0xC01
#define MOTH_MELT_SCALE_STEP           0x40
#define MOTH_TINT_EXPLOSIVE            0x502040
#define MOTH_TINT_GIB                  0x101010
#define MOTH_TINT_FLAME_CHAR           0x3F3F3F
#define MOTH_TINT_ACID_MELT            0x301040
#define MOTH_TINT_SPARK_CHAR           0x3F3F4F
#define MOTH_BLOOD_POOL_RGBA           0xAF4FAF00
#define MOTH_BLOOD_POOL_FRAMES         0x5A
#define MOTH_BLOOD_POOL_STEP_X         0xA
#define MOTH_BLOOD_POOL_STEP_Z         0xE
#define MOTH_SFX_PLAYER_GRAB_BITE      0x04020001
#define MOTH_FX_SPARK_ID               0xA
#define MOTH_FX_SPARK_DEATH_ID         0xB
#define MOTH_FX_WING_SHRED_ID          12
#define MOTH_FX_EXPLOSIVE_FLASH_ID     13
#define MOTH_FX_WING_DUST_WORLD        0x86
#define MOTH_FX_WORLD_SPACE_FLG        0x80
#define MOTH_RUMBLE_SWOOP_HIT          0xFA
#define MOTH_RUMBLE_GRAB_START         150
#define MOTH_RUMBLE_GRAB_SMALL_DUR     10
#define MOTH_RUMBLE_GRAB_LARGE_DUR     30
#define MOTH_RUMBLE_GRAB_DRAIN         250
#define MOTH_RUMBLE_GRAB_RELEASE       120
#define MOTH_RUMBLE_RELEASE_DUR        10
#define MOTH_TIMER_U16_SHIFT           16
#define MOTH_FLAP_U8_SHIFT             24
#define MOTH_ESP_ID_SHIFT              24
#define MOTH_ESP_SEQ_SHIFT             16

typedef enum MothGrabFallStep {
    MOTH_GRAB_FALL_INIT    = 0,
    MOTH_GRAB_FALL_DESCEND = 1,
    MOTH_GRAB_FALL_RECOVER = 2
} MothGrabFallStep;

typedef enum MothTurnStep {
    MOTH_TURN_INIT        = 0,
    MOTH_TURN_STEP_START  = 1,
    MOTH_TURN_STEP_ROTATE = 2,
    MOTH_TURN_PAUSE_START = 3,
    MOTH_TURN_PAUSE_WAIT  = 4
} MothTurnStep;

typedef enum MothApproachStage {
    MOTH_APPROACH_FAR = 0,
    MOTH_APPROACH_MID = 1
} MothApproachStage;

typedef enum MothHoverStep {
    MOTH_HOVER_INIT  = 0,
    MOTH_HOVER_SPRAY = 1,
    MOTH_HOVER_LAND  = 2
} MothHoverStep;

typedef enum MothPursueStep {
    MOTH_PURSUE_INIT  = 0,
    MOTH_PURSUE_CRAWL = 1,
    MOTH_PURSUE_PAUSE = 2
} MothPursueStep;

typedef enum MothArcGlideStep {
    MOTH_ARC_APEX      = 0,
    MOTH_ARC_MID_DROP  = 1,
    MOTH_ARC_DECEL     = 2,
    MOTH_ARC_TOUCHDOWN = 3
} MothArcGlideStep;

typedef enum MothArcRecoverStep {
    MOTH_ARC_REC_INIT = 0,
    MOTH_ARC_REC_STEP = 1,
    MOTH_ARC_REC_WAIT = 2
} MothArcRecoverStep;

typedef enum MothBurnWingsStep {
    MOTH_BURN_WINGS_INIT   = 0,
    MOTH_BURN_WINGS_SHRINK = 1,
    MOTH_BURN_WINGS_SWAP   = 2
} MothBurnWingsStep;

typedef enum MothBloodPoolStep {
    MOTH_BLOOD_INIT   = 0,
    MOTH_BLOOD_EXPAND = 1,
    MOTH_BLOOD_DONE   = 2
} MothBloodPoolStep;

typedef enum MothPlayerGrabStep {
    MOTH_PLGRAB_START         = 0,
    MOTH_PLGRAB_LOCKIN        = 1,
    MOTH_PLGRAB_DRAIN         = 2,
    MOTH_PLGRAB_RELEASE_START = 3,
    MOTH_PLGRAB_RELEASE_END   = 4
} MothPlayerGrabStep;

typedef enum MothWingFlapStep {
    MOTH_FLAP_INIT       = 0,
    MOTH_FLAP_UPSTROKE   = 1,
    MOTH_FLAP_DOWNSTROKE = 2
} MothWingFlapStep;

typedef union {
    s32 w;
    struct { RE2_BE_PAIR(s16 hi, s16 lo); } h;
    struct { RE2_BE_PAIR(u16 uhi, u16 ulo); } uh;
} MothSplit32;
typedef struct {
    u8 world_space_flg;
    u8 esp_seq_base;
    u16 esp_seq_ofs;
    u16 esp_param;
} MothPartFxEntry;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} MothWingFxEntry;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} MothRotFxEntry;
typedef struct {
    Re2I8 target_partner;
    Re2I8 flap_counter;
    Re2I16 wing_angle_a;
    Re2I16 wing_angle_b;
    Re2I8 wing_mode;
    Re2I8 wing_step;
    Re2I8 airborne_flag;
    u8 wing_state;
    Re2I8 approach_stage;
    s8 crawl_turn_step;
    u8 saved_r1;
    u8 saved_r2;
    u8 saved_r3;
    u8 flee_trigger;
    Re2I8 wall_approach_flag;
    Re2I8 perched_flag;
    Re2I8 close_range_flag;
    Re2I8 far_range_flag;
    Re2I8 attack_cooldown;
    u8 flee_stage;
    u8 reserved_16;
    s8 scorch_hp;
    Re2I8 wing_fx_timer;
    u8 blood_pool_step;
    u8 sfx_cooldown;
    Re2I8 spark_timer;
    Re2I16 saved_vel_x;
    Re2I16 saved_vel_y;
    u16 saved_vel_z;
    u8 prev_weapon_id;
    u8 sfx_suppress;
    s16 arc_timer;
    Re2I16 origin_x;
    Re2I16 origin_z;
    Re2I8 stuck_cnt;
    Re2I8 quick_idle_flag;
} MothAiExtra;
typedef struct MothWork MothWork;
struct MothWork {
    s32 be_flg; /* 0x0 */
    union {
        s32 w;
        u32 uw;
        struct { u8 main; u8 sub; u8 step; u8 sub_step; } b;
        struct { s8 smain; s8 ssub; s8 sstep; s8 ssub_step; } sb;
        struct { u16 hi; union { s16 s; u16 u; } lo; } h;
    } state; /* 0x4 */
    u8 pad_08[0x20];
    MothSplit32 pos_x; /* 0x28 */
    MothSplit32 pos_y; /* 0x2c */
    MothSplit32 pos_z; /* 0x30 */
    u8 pad_34[0x30];
    Re2I16 rot_x; /* 0x64 */
    Re2I16 rot_y; /* 0x66 */
    Re2I16 rot_z; /* 0x68 */
    u8 pad_6a[0xC2];
    s16 col_w; /* 0x12c */
    s16 col_h; /* 0x12e */
    s16 col_ofs_x; /* 0x130 */
    s16 col_ofs_y; /* 0x132 */
    s16 col_ofs_z; /* 0x134 */
    s16 col_rad; /* 0x136 */
    s16 col_height; /* 0x138 */
    s16 col_depth; /* 0x13a */
    u8 pad_13c[0x68];
    s32 anim_bank_a; /* 0x1a4 */
    u8 pad_1a8[2];
    u16 attr_flags; /* 0x1aa */
    s32 bg_hit_flags; /* 0x1ac */
    u8 pad_1b0[0x30];
    Re2I16 vel_x; /* 0x1e0 */
    Re2I16 vel_y; /* 0x1e2 */
    Re2I16 vel_z; /* 0x1e4 */
    s16 vel_pad; /* 0x1e6 */
    s32 anim_state; /* 0x1e8 */
    u8 pad_1ec;
    s8 hp_thresh_c; /* 0x1ed */
    s8 hp_thresh_b; /* 0x1ee */
    s8 hp_thresh_a; /* 0x1ef */
    u8 pad_1f0[2];
    s16 hp; /* 0x1f2 */
    Re2I16 timer; /* 0x1f4 */
    Re2I16 aux_timer; /* 0x1f6 */
    u8 pad_1f8[0x0E];
    Re2I8 phase_a; /* 0x206 */
    Re2I8 phase_b; /* 0x207 */
    RE2_PTR_CELL(Re2ShadowSlot) shadow_slot; /* 0x208 */
    u8 pad_20c[8];
    RE2_PTR_CELL(s32) anim_event_flags; /* 0x214 */
    s32 anim_bank_b; /* 0x218 */
    u8 pad_21c[8];
    s32 grab_anim_bank_a; /* 0x224 */
    s32 grab_anim_bank_b; /* 0x228 */
    u8 pad_22c[8];
    RE2_PTR_CELL(Re2PartsWork) parts; /* 0x234 */
    u8 pad_238[0x18];
    RE2_PTR_CELL(MothWork) target_actor; /* 0x250 */
    u8 pad_254[8];
    Re2I8 move_flags; /* 0x25c */
    s8 move_sub_flg; /* 0x25d */
    s16 floor_y; /* 0x25e */
    s16 prev_pos_x; /* 0x260 */
    s16 prev_pos_z; /* 0x262 */
    s16 damage_a; /* 0x264 */
    u8 pad_266[2];
    s16 damage_b; /* 0x268 */
    u8 pad_26a[2];
    s16 damage_c; /* 0x26c */
    u8 pad_26e;
    u8 invuln_flags; /* 0x26f */
    s16 ai_timer; /* 0x270 */
    u8 pad_272[0x12];
    s32 detect_mode; /* 0x284 */
    u8 pad_288[2];
    s16 detect_range; /* 0x28a */
    Re2Word32 dist_to_player; /* 0x28c */
    s32 dist_to_partner; /* 0x290 */
    u8 pad_294[0x20];
    MothAiExtra extra; /* 0x2b4 */
};

typedef s32 (*MothStateFn)(void *, s32, s32);
typedef void (*MothDeathFn)(void *, s32, s32);
typedef s32 (*MothWingStateFn)(void *, void *);

typedef void (*k_moth_main_state_tbl_PcFn)(MothWork *, s32, s32);
extern RE2_FPTR_CELL(k_moth_main_state_tbl_PcFn) k_moth_main_state_tbl[];
typedef void (*k_moth_ai_state_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_moth_ai_state_tbl_PcFn) k_moth_ai_state_tbl[];
extern u8 k_moth_far_action_tbl[];
extern u8 k_moth_close_action_tbl[];
extern RE2_FPTR_CELL(MothStateFn) k_moth_swoop_state_tbl;
extern s16 k_moth_takeoff_param_tbl[];
extern RE2_FPTR_CELL(MothStateFn) k_moth_grab_state_tbl;
extern u8 k_moth_grab_drain_part_tbl[];
extern u16 k_moth_crawl_wobble_pitch_tbl[];
extern RE2_FPTR_CELL(MothStateFn) k_moth_wall_perch_state_tbl;
extern u8 k_moth_wall_perch_jitter_tbl[];
extern RE2_FPTR_CELL(MothStateFn) k_moth_wall_ambush_state_tbl;
typedef void (*k_moth_arc_fly_state_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_moth_arc_fly_state_tbl_PcFn) k_moth_arc_fly_state_tbl[];
extern RE2_FPTR_CELL(MothStateFn) k_moth_damage_weapon_tbl[];
extern u8 k_moth_weapon_fx_id_tbl[];
extern u8 k_moth_weapon_wing_fx_tbl[];
extern RE2_FPTR_CELL(MothStateFn) k_moth_knockdown_state_tbl;
typedef void (*k_moth_flame_dmg_state_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_moth_flame_dmg_state_tbl_PcFn) k_moth_flame_dmg_state_tbl[];
extern s32 k_moth_scorch_tint_tbl[];
extern RE2_FPTR_CELL(MothStateFn) k_moth_flamethrower_state_tbl;
extern RE2_FPTR_CELL(MothStateFn) k_moth_death_weapon_tbl[];
extern RE2_FPTR_CELL(MothStateFn) k_moth_death_flame_state_tbl;
extern u8 k_moth_pl_grab_fx_part_tbl[];
extern RE2_FPTR_CELL(MothWingStateFn) k_moth_wing_state_tbl;
extern s32 k_gte_identity_mtx;
extern s16 k_moth_wing_fx_ofs_tbl[];

extern void col_resolve_actor_all(MothWork *);
extern void col_check_actor_bg(MothWork *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 actor_check_struggle_input(void);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern void actor_set_defeated_flag(void *);
extern void shadow_set_slot_color(void *, s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 partner_ai_apply_damage(void *, s32, s32);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);

void moth_check_wall_flee(void *work_ptr);
void moth_spawn_wing_dust_burst(void *work_ptr);
void moth_check_flee_threshold(void *work_ptr);
void moth_damage_fall_setup(MothWork *work, s32 anim_bank, s32 anim_data);
void moth_death_ground_collapse(void *work_ptr, s32 anim_bank, s32 anim_data);
void moth_corpse_blood_pool(void *work_ptr);
void moth_player_grabbed_cb(MothWork *player, s32 anim_bank, s32 anim_data);
void moth_update_wings(void *work_ptr);
void moth_wing_flap_step(void *work_ptr, MothAiExtra *extra);
s32 *moth_select_target(void *work_ptr);
s32 moth_check_target_in_cone(void *work_ptr, s32 use_partner, s32 max_dist, s16 cone_angle);
s32 moth_apply_swoop_hit(void *work_ptr);
void moth_set_target_damage(s32 use_partner, s32 hit_hemi);
void moth_set_target_dead(s32 use_partner);
void moth_spawn_part_fx(void *work_ptr, s32 part_idx, u8 fx_idx);
void moth_spawn_wing_fx(void *work_ptr, s32 fx_id, s32 ofs_idx);
void moth_spawn_rotated_fx(void *work_ptr, s32 fx_id, Re2SVec *origin, void *local_ofs);
void moth_set_hitbox_mode(void *work_ptr, s32 perched);

extern u8 g_game_state[];
extern u8 g_player_actor[];
extern u8 k_moth_esp_def_tbl[];
extern RE2_FPTR_CELL(MothDeathFn) k_moth_death_std_state_tbl;

extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern u8 actor_same_facing_hemi(void *, void *);
extern void actor_trigger_anim_sfx(void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 blk_path_update_enemy_route(void *, void *, s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void moth_main(MothWork *work) {

    MothAiExtra *sub = &work->extra;

    if (((Re2GameState *)g_game_state)->scenario_flags & MOTH_GAME_STOP_FLG) {
        return;
    }
    if (work->invuln_flags & MOTH_INVULN_CLEAR_MASK) {
        work->invuln_flags--;
    } else {
        sub->prev_weapon_id = 0;
    }
    if (sub->sfx_cooldown != 0) {
        sub->sfx_cooldown--;
    }
    RE2_FPTR_GET(k_moth_main_state_tbl[work->state.b.main], k_moth_main_state_tbl_PcFn)(work, work->anim_bank_a, work->anim_bank_b);
    moth_update_wings(work);
    if (sub->spark_timer.u != 0) {
        u8 r = actor_rand_u8() & 3;
        if (r != 0) {
            moth_spawn_part_fx(work, (u8)(r - 1), MOTH_FX_SPARK_ID);
        } else {
            moth_spawn_wing_fx(work, MOTH_FX_SPARK_ID, actor_rand_u8() & 3);
            moth_spawn_wing_fx(work, MOTH_FX_SPARK_ID, (actor_rand_u8() & 3) | 4);
        }
        sub->spark_timer.u--;
    }
    work->be_flg &= ~MOTH_BE_FLG_COL_MASK;
    work->be_flg |= (sub->airborne_flag.u != 0 || sub->perched_flag.u != 0) ? MOTH_BE_FLG_AIRBORNE : MOTH_BE_FLG_GROUND;
    col_resolve_actor_all(work);
    col_check_actor_bg(work, MOTH_BG_COL_MASK);
}

void moth_init(MothWork *work, s32 anim_bank, s32 anim_data) {

    u32 i;
    s16 hp;
    s8 third;
    Re2PartsWork *p;

    work->state.uw = RE2_RTN_MOVE_0;
    work->damage_c = 0;
    work->damage_b = 0;
    work->damage_a = 0;
    work->be_flg |= MOTH_BE_FLG_INIT;
    for (i = 0; i < MOTH_AI_EXTRA_WORDS; i++) {
        ((s32 *)&work->extra)[i] = 0;
    }
    work->vel_x.s = 0;
    work->vel_y.s = 0;
    work->vel_z.s = 0;
    hp = MOTH_HP_NORMAL;
    if (((Re2GameState *)g_game_state)->sys_flags & MOTH_GAME_EASY_FLG) {
        hp = MOTH_HP_EASY;
    }
    third = hp / 3;
    work->hp = hp;
    work->be_flg |= MOTH_BE_FLG_GROUND;
    work->hp_thresh_a = third;
    work->hp_thresh_b = third;
    work->hp_thresh_c = third;
    shadow_alloc_slot(&work->shadow_slot, 0, MOTH_SHADOW_PACKED_SIZE, 0, &work->pos_x.w);
    RE2_PTR_SET(work->target_actor, MothWork, (MothWork *)g_player_actor);
    work->move_flags.s = 1;
    p = RE2_PTR_GET(work->parts, Re2PartsWork);
    work->move_sub_flg = 0;
    p->cur_rot_z = 8;
    p->ik_limit_c = MOTH_WING_AMP_INIT;
    p->col_ofs_x = 0;
    p->vel_y = 0;
    p->ang_vel_x = 0;
    p->ik_limit_d = 0;
    work->detect_mode = 1;
    work->col_ofs_x = 0;
    work->col_ofs_y = 0;
    work->col_ofs_z = -MOTH_COL_RAD;
    work->col_rad = MOTH_COL_RAD;
    work->col_height = MOTH_COL_HEIGHT;
    work->col_depth = MOTH_COL_DEPTH_GROUND;
    work->col_w = MOTH_COL_RAD;
    work->col_h = MOTH_COL_HEIGHT;
    work->detect_range = MOTH_DETECT_RANGE;
    moth_set_hitbox_mode(work, 0);
    p = &RE2_PTR_GET(work->parts, Re2PartsWork)[13];
    for (i = 0; i < 4; i++) {
        p->flags |= MOTH_PART_WING_BACKUP_FLG;
        p++;
    }
    work->extra.wing_state = 1;
    work->extra.flee_stage = 2;
    work->extra.scorch_hp = MOTH_SCORCH_HP_INIT;
    if (work->attr_flags & MOTH_ATTR_PERCH_START_FLG) {
        work->state.b.sub = MOTH_AI_STATE_PERCHED;
        work->anim_state = MOTH_ANIM_PERCHED_IDLE;
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
        work->extra.perched_flag.s = 1;
        work->extra.airborne_flag.s = 1;
        work->ai_timer = 0;
    } else {
        work->anim_state = 0;
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    }
    RE2_PTR_SET(((Re2GameState *)g_game_state)->player_grab_cb_18340, void, moth_player_grabbed_cb);
}

void moth_ai_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    MothAiExtra *extra = &work->extra;
    moth_select_target(work);
    if (extra->attack_cooldown.u != 0) {
        extra->attack_cooldown.u--;
    }
    RE2_FPTR_GET(k_moth_ai_state_tbl[work->state.b.sub], k_moth_ai_state_tbl_PcFn)(work, anim_bank, anim_data);
    extra->saved_r1 = work->state.b.sub;
    extra->saved_r2 = work->state.b.step;
    extra->saved_r3 = work->state.b.sub_step;
    extra->saved_vel_x.u = work->vel_x.u;
    extra->saved_vel_y.u = work->vel_y.u;
    extra->saved_vel_z = work->vel_z.u;
    if (((Re2GameState *)g_game_state)->ivy_global_flg & MOTH_GLOBAL_GRAB_LOCK_FLG) {
        extra->attack_cooldown.u = MOTH_ATTACK_COOLDOWN_STD;
    }
}

void moth_idle_wait(MothWork *work, s32 anim_bank, s32 anim_data) {

    u16 rem_timer;
    u16 wait_frames;

    if (work->state.b.step == 0) {
        work->state.b.step = 1U;
        if (work->extra.quick_idle_flag.u == 0) {
            wait_frames = (actor_rand_u8() & BIT_MASK_5) + MOTH_IDLE_WAIT_BASE;
        } else {
            wait_frames = MOTH_IDLE_WAIT_QUICK;
        }
        work->timer.u = wait_frames;
        work->extra.quick_idle_flag.u = 0U;
        work->anim_state = MOTH_ANIM_IDLE;
    }
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    rem_timer = work->timer.u - 1;
    work->timer.u = rem_timer;
    if ((rem_timer << MOTH_TIMER_U16_SHIFT) == 0) {
        work->state.sb.ssub = 1;
        work->state.h.lo.s = 0;
    }
}

void moth_choose_action(MothWork *work, s32 anim_bank, s32 anim_data) {

    s32 target_dist;
    MothAiExtra *extra;

    extra = &work->extra;
    if (work->extra.target_partner.u != 0) {
        target_dist = work->dist_to_partner & MOTH_DIST_MASK;
    } else {
        target_dist = work->dist_to_player.s;
    }
    if (target_dist >= MOTH_DIST_FAR_THRESH) {
        extra->approach_stage.s = 0;
        work->state.b.sub = k_moth_far_action_tbl[actor_rand_u8() & 7];
        if (!(extra->wing_state & 1)) {
            work->state.b.sub = 9U;
        }
        extra->far_range_flag.s = 1;
        extra->close_range_flag.s = 0;
    } else if ((target_dist >= MOTH_DIST_MID_THRESH) || (extra->attack_cooldown.u != 0)) {
        extra->approach_stage.s = 1;
        work->state.b.sub = k_moth_far_action_tbl[actor_rand_u8() & 7];
        if (!(extra->wing_state & 1)) {
            work->state.b.sub = 9U;
        }
        extra->far_range_flag.s = 1;
        extra->close_range_flag.s = 0;
    } else {
        work->extra.approach_stage.s = 2;
        work->state.b.sub = 4U;
        if (extra->wing_state & 1) {
            work->state.b.sub = k_moth_close_action_tbl[actor_rand_u8() & 7];
        }
        extra->far_range_flag.s = 0;
        extra->close_range_flag.s = 1;
    }
    work->state.h.lo.s = 0;
    work->rot_x.s = 0;
    moth_check_wall_flee(work);
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_check_wall_flee(void *work_ptr) {
    MothWork *work = work_ptr;
    if (!(work->attr_flags & 1) && (work->extra.flee_trigger != 0) && (work->extra.wing_state & 1)) {
        work->state.w = MOTH_RTN_WALL_FLEE;
    }
}

void moth_swoop_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    RE2_FPTR_GET((&k_moth_swoop_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
}

void moth_takeoff_ascend(MothWork *work) {
    s32 s1;
    s32 s2;

    s2 = work->extra.approach_stage.u;
    s1 = s2 << 2;
    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1;
        work->vel_y.s = -MOTH_TAKEOFF_VEL_Y_STEP;
        work->vel_x.s = 0;
        work->vel_z.s = 0;
        work->timer.s = k_moth_takeoff_param_tbl[s1 + 2];
        work->extra.origin_x.u = work->pos_x.uh.ulo;
        work->extra.origin_z.u = work->pos_z.uh.ulo;
        work->anim_state = MOTH_ANIM_TAKEOFF;
        work->rot_x.s = 0;
        work->extra.airborne_flag.s = 1;
        work->phase_b.s = 0;
        moth_spawn_wing_dust_burst(work);
    }
    work->vel_y.s -= MOTH_TAKEOFF_VEL_Y_STEP;
    work->pos_y.w += (work->vel_y.s >> 4) - MOTH_TAKEOFF_LIFT_Y;
    if (work->vel_y.s < k_moth_takeoff_param_tbl[s1 + 1]) {
        s16 spd = k_moth_takeoff_param_tbl[s2 * 4];
        work->state.h.lo.s = MOTH_SUB_STEP_1;
        work->anim_state = MOTH_ANIM_SWOOP_GLIDE;
        work->vel_x.s = spd;
    }
}

void moth_spawn_wing_dust_burst(void *work_ptr) {

    moth_spawn_wing_fx(work_ptr, MOTH_FX_WING_DUST_WORLD, 1);
    moth_spawn_wing_fx(work_ptr, MOTH_FX_WING_DUST_WORLD, 8);
    moth_spawn_wing_fx(work_ptr, MOTH_FX_WING_DUST_WORLD, 3);
    moth_spawn_wing_fx(work_ptr, MOTH_FX_WING_DUST_WORLD, MOTH_WING_FX_SLOT_RIGHT_MID);
    moth_spawn_wing_fx(work_ptr, MOTH_FX_WING_DUST_WORLD, 6);
    moth_spawn_wing_fx(work_ptr, MOTH_FX_WING_DUST_WORLD, 7);
}

void moth_swoop_glide(Re2Actor *work) {

    Re2Actor *pl;
    s32 v;

    if (work->target_partner != 0) {
        pl = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor);
    } else {
        pl = (Re2Actor *)g_player_actor;
    }
    if (work->swing_hit_flg == 0 && work->charge_cooldown != 0) {
        work->rot_y.s += actor_calc_turn_step_xz(work, pl->pos_x.w, pl->pos_z.w, 4);
        work->swing_hit_flg = moth_apply_swoop_hit(work);
        if (work->swing_hit_flg != 0) {
            work->rot_y.s += (actor_rand_u8() & 1) ? ANGLE_11_25 : -ANGLE_11_25;
        }
    }
    work->vel_y += work->timer;
    actor_apply_local_vel_yz(work, 0, 0);
    if (work->vel_y >= 0 && work->pos_y.w + MOTH_FLOOR_CLEARANCE_Y >= work->ground_y) {
        work->routine.s16s.lo = MOTH_SUB_STEP_2;
        return;
    }
    v = work->vel_y;
    if (v < 0) {
        v = -v;
    }
    if (v < work->timer * 2) {
        if (work->jaw_state != 0 && (work->move_flags_1ac & 1)) {
            work->routine.sbytes.routine_1 = 7;
            work->routine.s16s.lo = 0;
        }
        if (work->shoot_cooldown != 0 && moth_check_target_in_cone(work, 0, MOTH_GRAB_CONE_DIST, MOTH_GRAB_CONE_ANGLE) != 0) {
            work->invuln_timer |= MOTH_INVULN_GRAB_FLG;
            pl->invuln_timer |= MOTH_INVULN_GRAB_FLG;
            work->routine.sbytes.routine_1 = 3;
            work->routine.s16s.lo = 0;
        }
    }
}

void moth_land_touchdown(MothWork *work) {

    s16 floor_y;
    u16 next_vel_x;
    u16 next_vel_y;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        work->anim_state = MOTH_ANIM_LAND_RESET;
        work->pos_y.w = (s32) work->floor_y;
        moth_spawn_wing_dust_burst(work);
        work->vel_y.s = -MOTH_LAND_BOUNCE_VEL_Y;
        sndmgr_queue_actor_sfx(7, work);
    }
    actor_apply_local_vel_yz(work, 0, 0);
    next_vel_x = work->vel_x.u - MOTH_LAND_DECEL_X;
    work->vel_x.u = next_vel_x;
    if ((s16) next_vel_x < MOTH_LAND_MIN_VEL_X) {
        work->vel_x.u = 5U;
    }
    next_vel_y = work->vel_y.u + MOTH_LAND_GRAV_Y;
    work->vel_y.u = next_vel_y;
    if ((next_vel_y << MOTH_TIMER_U16_SHIFT) > 0) {
        floor_y = work->floor_y;
        if (work->pos_y.w >= floor_y) {
            work->pos_y.w = (s32) floor_y;
            work->state.h.lo.s = MOTH_SUB_STEP_3;
            work->extra.airborne_flag.s = 0;
            sndmgr_queue_actor_sfx(7, work);
        }
    }
}

void moth_land_recover(MothWork *work) {

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1;
        work->timer.u = (actor_rand_u8() & BIT_MASK_4) + MOTH_SHORT_WAIT_BASE;
    }
    if (--work->timer.s == 0) {
        work->state.w = RE2_RTN_MOVE_1;
        if (((Re2GameState *)g_game_state)->pl_hp < 0) {
            work->state.w = MOTH_RTN_RECOVER;
        }
    }
    moth_check_wall_flee(work);
}

void moth_grab_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {
    RE2_FPTR_GET((&k_moth_grab_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
}

void moth_grab_start(MothWork *work) {


    s32 dist;
    s32 sub;

    work->state.h.lo.s = MOTH_SUB_STEP_1;
    work->be_flg |= 2;
    work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
    RE2_PTR_SET(((MothWork *)g_player_actor)->target_actor, MothWork, work);
    ((MothWork *)g_player_actor)->grab_anim_bank_a = work->grab_anim_bank_a;
    ((MothWork *)g_player_actor)->state.uw = MOTH_RTN_PLAYER_GRAB;
    ((MothWork *)g_player_actor)->grab_anim_bank_b = work->grab_anim_bank_b;
    ((MothWork *)g_player_actor)->invuln_flags |= MOTH_INVULN_GRAB_FLG;
    work->anim_state = MOTH_ANIM_GRAB_LATCH;
    if (work->extra.target_partner.u != 0) {
        dist = work->dist_to_partner & MOTH_DIST_MASK;
    } else {
        dist = work->dist_to_player.s;
    }
    if (actor_same_facing_hemi(work, (MothWork *)g_player_actor)) {
        sub = MOTH_GRAB_PUSH_NEAR;
    } else {
        sub = MOTH_GRAB_PUSH_FAR;
    }
    work->rot_x.s = 0;
    work->extra.stuck_cnt.u = 0;
    work->vel_x.s = (dist - sub) / MOTH_GRAB_APPROACH_FRAMES;
}

void moth_grab_latch_drain(MothWork *work, s32 anim_bank, s32 anim_data) {


    if (work->state.b.sub_step == 0) {
        if (skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X) != 0) {
            work->state.b.sub_step = 1;
            work->timer.s = MOTH_GRAB_LATCH_TIMER;
            work->phase_b.s = MOTH_GRAB_LATCH_TIMER;
            work->phase_a.u = 0;
            work->anim_state = MOTH_ANIM_GRAB_DRAIN;
            skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
            ((Re2GameState *)g_game_state)->player_routine_2 = 1;
        }
        actor_apply_local_vel_xz(work, 0);
        actor_turn_toward_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, MOTH_GRAB_TURN_STEP);
        if (!(work->extra.wing_state & 1)) {
            work->pos_y.w -= MOTH_GRAB_PULL_Y;
        }
        return;
    }
    work->timer.s -= actor_check_struggle_input();
    if (work->timer.s <= 0 || work->phase_b.s <= 0) {
        work->state.h.lo.u = MOTH_SUB_STEP_2;
        ((Re2GameState *)g_game_state)->pl_r_no_1 = 3;
        return;
    }
    if (!(actor_rand_u8() & 7)) {
        moth_spawn_part_fx(work, k_moth_grab_drain_part_tbl[actor_rand_u8() & 3], 2);
    }
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
    work->pos_y.w += (work->phase_a.u++ & 2) ? MOTH_GRAB_WOBBLE_Y : -MOTH_GRAB_WOBBLE_Y;
    if (!(work->phase_a.u & 3)) {
        work->phase_b.s -= 3;
        if (pl_apply_damage(3, 0) == 2) {
            moth_set_target_dead(0);
            work->state.h.lo.u = MOTH_SUB_STEP_2;
        }
    }
}

void moth_grab_release_fall(MothWork *work, s32 anim_bank, s32 anim_data) {

    switch (work->state.b.sub_step) {
    case MOTH_GRAB_FALL_INIT:
        work->vel_x.s = -MOTH_RELEASE_VEL_X;
        work->vel_y.s = MOTH_RELEASE_VEL_Y;
        work->state.b.sub_step = 1;
        work->invuln_flags &= MOTH_INVULN_CLEAR_MASK;
        work->timer.s = work->rot_y.s;
        work->phase_a.s = (s8)((actor_rand_u8() & 1) ? ANGLE_11_25 : -ANGLE_11_25);
        work->anim_state = MOTH_ANIM_AIR_HOVER;
    case MOTH_GRAB_FALL_DESCEND:
        if (work->vel_y.s < MOTH_FALL_TERM_VEL_Y) {
            work->vel_y.s += MOTH_RELEASE_VEL_Y;
        }
        work->rot_y.s += (s8)work->phase_a.s;
        actor_apply_local_vel_yz(work, work->timer.s - work->rot_y.s, 0);
        if (work->vel_y.s >= 0) {
            if (work->pos_y.w + MOTH_FLOOR_CLEARANCE_Y >= work->floor_y) {
                work->pos_y.w = work->floor_y;
                work->extra.airborne_flag.u = 0;
                work->be_flg &= ~2;
                sndmgr_queue_actor_sfx(7, work);
                ((Re2GameState *)g_game_state)->ivy_global_flg &= ~MOTH_GLOBAL_GRAB_LOCK_FLG;
                if (work->extra.wing_state & 1) {
                    work->state.b.sub = 1;
                    work->extra.attack_cooldown.u = MOTH_ATTACK_COOLDOWN_LONG;
                    work->state.h.lo.u = 0;
                    work->anim_state = MOTH_ANIM_FALL_RECOVERY;
                } else {
                    work->state.b.sub_step = 2;
                    work->timer.s = MOTH_IDLE_WAIT_BASE;
                    work->anim_state = 0;
                }
            }
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
        break;
    case MOTH_GRAB_FALL_RECOVER:
        if (--work->timer.s == 0) {
            work->state.b.sub = 1;
            work->state.h.lo.u = 0;
            work->extra.attack_cooldown.u = MOTH_ATTACK_COOLDOWN_STD;
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
        break;
    }
}

void moth_turn_in_place(MothWork *work, s32 anim_bank, s32 anim_data) {

    MothWork *target;
    s16 turn;

    if (work->extra.target_partner.u != 0) {
        target = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], MothWork);
    } else {
        target = (MothWork *)g_player_actor;
    }
    turn = actor_calc_turn_step_xz(work, target->pos_x.w, target->pos_z.w, MOTH_TURN_RATE);
    if (target->hp < 0) {
        turn = -turn;
    }
    switch (work->state.b.step) {
    case MOTH_TURN_INIT:
        work->state.b.step = 1;
        work->extra.crawl_turn_step = turn;
        work->aux_timer.s = MOTH_TURN_STEP_INIT;
        work->rot_x.u = 0;
    case MOTH_TURN_STEP_START:
        work->state.b.step = 2;
        work->timer.s = (actor_rand_u8() & BIT_MASK_4) + MOTH_SHORT_WAIT_BASE;
        work->anim_state = MOTH_ANIM_TURN_CRAWL;
    case MOTH_TURN_STEP_ROTATE:
        work->rot_y.u += work->extra.crawl_turn_step;
        work->rot_x.u = k_moth_crawl_wobble_pitch_tbl[work->timer.s & 7];
        if (--work->timer.s == 0) {
            work->state.b.step = 3;
        }
        break;
    case MOTH_TURN_PAUSE_START:
        work->state.b.step = 4;
        work->anim_state = MOTH_ANIM_IDLE;
        work->timer.s = (actor_rand_u8() & BIT_MASK_4) + MOTH_SHORT_WAIT_BASE;
        work->rot_x.u = 0;
    case MOTH_TURN_PAUSE_WAIT:
        if (--work->timer.s == 0) {
            work->state.b.step = 1;
        }
        break;
    }
    if (--work->aux_timer.s == 0 || turn == 0) {
        if ((work->extra.wing_state & 1) && ((Re2GameState *)g_game_state)->pl_hp >= 0) {
            work->state.sb.ssub = MOTH_AI_STATE_ARC_FLY;
        } else {
            work->state.sb.ssub = 9;
        }
        work->state.h.lo.s = 0;
    }
    if (!(work->extra.wing_state & 1) && work->extra.attack_cooldown.u == 0 && moth_check_target_in_cone(work, 0, MOTH_GRAB_CONE_DIST, MOTH_GRAB_CONE_ANGLE) != 0) {
        work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
        target->invuln_flags |= MOTH_INVULN_GRAB_FLG;
        work->state.sb.ssub = 3;
        work->state.h.lo.s = 0;
    }
    moth_check_wall_flee(work);
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
}

void moth_crawl_step(MothWork *work, s32 anim_bank, s32 anim_data) {


    Re2Actor *e1130 = (Re2Actor *)g_player_actor;
    MothAiExtra *sub = &work->extra;
    s32 v;
    s32 cur;
    u16 spd;

    blk_path_update_enemy_route(work, &e1130->pos_x.w, 0, 0);
    v = actor_calc_turn_step_xz(work, work->prev_pos_x, work->prev_pos_z, sub->crawl_turn_step);
    cur = work->rot_y.s;
    { s32 res;
    if (e1130->hp >= 0) res = cur + (s16)v; else res = cur - (s16)v;
    work->rot_y.s = res; }
    work->rot_x.u = k_moth_crawl_wobble_pitch_tbl[(work->timer.u & MOTH_CRAWL_WOBBLE_MASK) >> 1];
    spd = (sub->wing_state & 1) ? MOTH_CRAWL_SPD_WINGLESS : MOTH_CRAWL_SPD_WINGED;
    work->vel_x.u = spd;
    if (!(*RE2_PTR_GET(work->anim_event_flags, s32) & MOTH_ANIM_EVENT_STEP_BIT)) {
        work->vel_x.u = spd >> 1;
    }
    actor_apply_local_vel_xz(work, 0);
}

void moth_crawl_approach(MothWork *work, s32 anim_bank, s32 anim_data) {

    s32 dist;
    MothAiExtra *sub = &work->extra;
    s16 uninit;

    if (work->extra.target_partner.u != 0) {
        dist = work->dist_to_partner & MOTH_DIST_MASK;
    } else {
        dist = work->dist_to_player.s;
    }
    if (work->state.b.step == 0) {
        work->state.b.step = 1;
        work->anim_state = MOTH_ANIM_CRAWL_APPROACH;
        work->vel_x.s = MOTH_CRAWL_SPD_WINGLESS;
        work->timer.s = (dist >> 1) / MOTH_CRAWL_SPD_WINGLESS;
        sub->crawl_turn_step = MOTH_CRAWL_TURN_STEP;
        work->vel_z.s = 0;
        work->vel_y.s = 0;
        work->rot_x.s = 0;
    }
    moth_crawl_step(work, anim_bank, anim_data);
    if (--work->timer.s == 0 || uninit == 0) {
        work->state.b.sub = MOTH_AI_STATE_ARC_FLY;
        switch (sub->approach_stage.u) {
        case MOTH_APPROACH_FAR:
            if (dist > MOTH_DIST_APPROACH_FAR) {
                work->state.b.sub = 1;
            }
            break;
        case MOTH_APPROACH_MID:
            if (dist > MOTH_DIST_APPROACH_MID) {
                work->state.b.sub = 1;
            } else {
                sub->far_range_flag.s = 0;
                sub->close_range_flag.u = 1;
            }
            break;
        }
        sub->approach_stage.u++;
        work->state.h.lo.u = 0;
    }
    moth_check_wall_flee(work);
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
}

void moth_turn_toward_wall(MothWork *work, s32 anim_bank, s32 anim_data) {

    MothWork *a3;
    s32 v0;
    s32 diff;
    s8 step;
    u8 idx;

    if (work->extra.target_partner.u != 0) {
        a3 = (MothWork *)RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], void);
    } else {
        a3 = (MothWork *)g_player_actor;
    }
    if (work->state.b.step == 0) {
        work->state.b.step = 1;
        work->rot_y.u &= ANGLE_MASK;
        v0 = actor_atan2_xz(
            work->pos_x.h.lo,
            work->pos_z.h.lo,
            a3->pos_x.h.lo,
            a3->pos_z.h.lo) + ANGLE_180;
        work->timer.s = (v0 & ANGLE_270) + ((v0 & ANGLE_45) * 2);
        diff = work->rot_y.s - work->timer.s;
        if (diff < 0) {
            diff = -diff;
        }
        work->aux_timer.s = diff;
        step = -MOTH_TURN_RATE;
        if (work->rot_y.s < work->timer.s) {
            step = MOTH_TURN_RATE;
        }
        work->phase_a.s = step;
        if (work->aux_timer.u & ANGLE_180) {
            work->aux_timer.s = ANGLE_MASK - work->aux_timer.u;
            work->phase_a.s = -work->phase_a.s;
        }
        work->phase_b.u = 0;
        work->anim_state = MOTH_ANIM_TURN_CRAWL;
    }
    work->rot_y.u += work->phase_a.s;
    idx = work->phase_b.u++;
    work->rot_x.u = k_moth_crawl_wobble_pitch_tbl[idx & 7];
    if ((work->aux_timer.s -= MOTH_TURN_RATE) <= 0) {
        work->extra.wall_approach_flag.s = 1;
        work->state.sb.ssub = MOTH_AI_STATE_ARC_FLY;
        work->state.h.lo.s = 0;
        work->extra.approach_stage.s = 1;
        work->rot_y.s = work->timer.s;
    }
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_wall_perch_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {
    RE2_FPTR_GET((&k_moth_wall_perch_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
}

s32 moth_wall_perch_cling(MothWork *work, s32 anim_bank, s32 anim_data) {

    s32 anim_done;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        work->anim_state = MOTH_ANIM_WALL_CLING;
        moth_set_hitbox_mode(work, 1);
        work->extra.perched_flag.s = 1;
        work->rot_x.s = 0;
    }
    anim_done = skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    if (anim_done != 0) {
        work->state.h.lo.s = MOTH_SUB_STEP_1;
        work->be_flg |= 4;
        moth_set_hitbox_mode(work, 1);
        work->vel_x.s = MOTH_FLOOR_CLEARANCE_Y;
        actor_apply_local_vel_xz(work, 0);
        work->anim_state = MOTH_ANIM_PERCHED_IDLE;
        work->rot_z.u -= ANGLE_90;
        anim_done = skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    }
    return anim_done;
}

void moth_wall_perch_wait(MothWork *work, s32 anim_bank, s32 anim_data) {

    u16 rem_timer;
    s32 r;
    u8 t;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        r = actor_rand_u8();
        t = k_moth_wall_perch_jitter_tbl[r & 7];
        work->extra.flee_trigger = 0U;
        work->timer.u = (u16) ((s8) t + MOTH_PERCH_WAIT_BASE);
    }
    rem_timer = work->timer.u - 1;
    work->timer.u = rem_timer;
    if (((rem_timer << MOTH_TIMER_U16_SHIFT) == 0) || (work->extra.flee_trigger != 0)) {
        work->state.h.lo.s = MOTH_SUB_STEP_2;
    }
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_wall_perch_drop(MothWork *work, s32 anim_bank, s32 anim_data) {

    u16 saved_roll;

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1;
        work->vel_x.s = -MOTH_PERCH_DROP_VEL_X;
        work->vel_y.s = 0;
        work->timer.u = work->rot_y.u;
        work->phase_a.s = (actor_rand_u8() & 1) ? MOTH_PERCH_DROP_SPIN : -MOTH_PERCH_DROP_SPIN;
        work->anim_state = MOTH_ANIM_AIR_HOVER;
    }
    if (work->rot_z.s < 0) {
        work->rot_z.s += ANGLE_11_25;
    } else {
        work->rot_z.s = 0;
        work->extra.perched_flag.s = 0;
    }
    work->rot_y.u += work->phase_a.s;
    if (work->vel_y.s < MOTH_FALL_TERM_VEL_Y) {
        work->vel_y.s += MOTH_PERCH_DROP_GRAV;
    }
    saved_roll = work->rot_z.u;
    work->rot_z.s = 0;
    actor_apply_local_vel_yz(work, work->timer.s - work->rot_y.s, 0);
    work->rot_z.s = saved_roll;
    if ((work->pos_y.w + MOTH_FLOOR_CLEARANCE_Y) >= work->floor_y) {
        work->pos_y.w = work->floor_y - MOTH_FLOOR_CLEARANCE_Y;
        work->extra.airborne_flag.s = 0;
        sndmgr_queue_actor_sfx(7, work);
        if (work->rot_z.s >= 0) {
            if (work->state.b.main == 1) {
                work->state.sb.ssub = 0;
                work->state.h.lo.s = 0;
            } else {
                work->state.h.lo.s = MOTH_SUB_STEP_2;
            }
            work->be_flg &= ~4;
            moth_set_hitbox_mode(work, 0);
            work->extra.wall_approach_flag.s = 0;
            work->extra.flee_trigger = 0;
            work->anim_state = MOTH_ANIM_IDLE;
            work->pos_y.w = work->floor_y;
        }
    }
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
}

void moth_hover_poison_dust(MothWork *work, s32 anim_bank, s32 anim_data) {

    Re2SVec sv1;
    Re2SVec sv2;
    s32 pad[8];

    switch (work->state.b.step) {
    case MOTH_HOVER_INIT:
        work->aux_timer.s = 6;
        work->phase_a.s = MOTH_HOVER_BOB_HALF_PERIOD;
        work->state.b.step = 1;
        work->vel_y.s = 0;
        work->extra.airborne_flag.s = 1;
        work->phase_b.s = -8;
        work->anim_state = MOTH_ANIM_AIR_HOVER;
        work->rot_x.s = 0;
        moth_spawn_wing_dust_burst(work);
    case MOTH_HOVER_SPRAY:
        if (work->state.b.sub_step == 0) {
            work->pos_y.w -= MOTH_HOVER_VERT_STEP;
            if (work->pos_y.w <= work->floor_y - MOTH_FLOOR_CLEARANCE_Y) {
                work->state.b.sub_step = 1;
            }
        } else {
            work->pos_y.w += work->phase_b.s;
            if (work->phase_a.s == MOTH_HOVER_BOB_HALF_PERIOD || work->phase_a.s == 7) {
                sndmgr_queue_actor_sfx(5, work);
            }
            if (--work->phase_a.s == 0) {
                work->phase_a.s = MOTH_HOVER_BOB_HALF_PERIOD;
                {
                    s32 neg = work->phase_b.s;
                    work->phase_b.s = -neg;
                }
                if (--work->aux_timer.s == 0) {
                    work->state.b.step = 2;
                    work->anim_state = MOTH_ANIM_IDLE;
                }
            }
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
        if (work->aux_timer.s < 6) {
            sv1.vx = work->pos_x.h.lo;
            sv1.vy = work->pos_y.h.lo;
            sv1.vz = work->pos_z.h.lo;
            sv2.vx = MOTH_POISON_DUST_OFS_X - ((actor_rand_u8() & BYTE_MASK) * MOTH_POISON_DUST_SCALE);
            {
                s32 off = ((actor_rand_u8() & BIT_MASK_5) * 8) + MOTH_POISON_DUST_BASE_Y;
                sv2.vy = work->floor_y - off;
            }
            sv2.vz = ((actor_rand_u8() & BYTE_MASK) * MOTH_POISON_DUST_SCALE) - MOTH_POISON_DUST_OFS_Z;
            moth_spawn_rotated_fx(work, 5, &sv1, &sv2);
        }
        break;
    case MOTH_HOVER_LAND:
        if (work->pos_y.w < work->floor_y) {
            work->pos_y.w += MOTH_HOVER_VERT_STEP;
        }
        if (skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X) != 0) {
            work->extra.airborne_flag.s = 0;
            work->state.sb.ssub = 1;
            work->state.h.lo.s = 0;
            work->pos_y.w = work->floor_y;
        }
        break;
    }
}

void moth_crawl_pursue(MothWork *work, s32 anim_bank, s32 anim_data) {


    MothAiExtra *sub;
    MothWork *pl;
    s32 dist;
    s32 turn;

    sub = &work->extra;
    pl = (MothWork *)g_player_actor;
    if (sub->target_partner.u != 0) {
        dist = work->dist_to_partner & MOTH_DIST_MASK;
    } else {
        dist = work->dist_to_player.s;
    }
    turn = actor_calc_turn_step_xz(work, work->prev_pos_x, work->prev_pos_z, sub->crawl_turn_step);
    switch (work->state.b.step) {
        case MOTH_PURSUE_INIT:
            work->anim_state = MOTH_ANIM_TURN_CRAWL;
            work->state.b.step = 1;
            work->vel_x.s = MOTH_CRAWL_SPD_WINGED;
            work->timer.s = dist / MOTH_CRAWL_SPD_WINGED;
            work->aux_timer.s = (actor_rand_u8() & BIT_MASK_4) + MOTH_PURSUE_WOBBLE_INIT_BASE;
            sub->crawl_turn_step = MOTH_PURSUE_TURN_STEP;
            work->vel_z.s = 0;
            work->vel_y.s = 0;
            work->rot_x.u = 0;
        case MOTH_PURSUE_CRAWL:
            blk_path_update_enemy_route(work, &pl->pos_x.w, 0, 0);
            work->rot_y.u += turn;
            work->rot_x.u = k_moth_crawl_wobble_pitch_tbl[(work->timer.s >> 1) & 7];
            work->vel_x.s = MOTH_CRAWL_SPD_WINGED;
            if (!(*RE2_PTR_GET(work->anim_event_flags, u32) & MOTH_ANIM_EVENT_STEP_BIT)) {
                work->vel_x.s = MOTH_CRAWL_SPD_SLOW;
            }
            actor_apply_local_vel_xz(work, 0);
            if (--work->aux_timer.s == 0) {
                work->state.h.lo.u = MOTH_SUB_STEP_2;
                work->aux_timer.s = (actor_rand_u8() & BIT_MASK_5) + MOTH_PURSUE_WOBBLE_MIN;
                work->rot_x.u = 0;
                work->anim_state = MOTH_ANIM_IDLE;
            }
            if (--work->timer.s == 0) {
                work->state.sb.ssub = 4;
                work->state.h.lo.u = 0;
            }
            break;
        case MOTH_PURSUE_PAUSE:
            if (--work->aux_timer.s == 0 || dist < MOTH_DIST_PURSUE_CLOSE) {
                work->state.h.lo.u = MOTH_SUB_STEP_1;
                work->aux_timer.s = (actor_rand_u8() & BIT_MASK_5) + MOTH_PURSUE_WOBBLE_MIN;
                work->anim_state = MOTH_ANIM_TURN_CRAWL;
            }
            break;
    }
    if (sub->attack_cooldown.u == 0 && !(((Re2GameState *)g_game_state)->ivy_global_flg & MOTH_GLOBAL_GRAB_LOCK_FLG)) {
        if (moth_check_target_in_cone(work, 0, MOTH_GRAB_CONE_DIST, MOTH_GRAB_CONE_ANGLE) != 0) {
            work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
            pl->invuln_flags |= MOTH_INVULN_GRAB_FLG;
            work->state.sb.ssub = 3;
            work->state.h.lo.u = 0;
            ((Re2GameState *)g_game_state)->ivy_global_flg |= MOTH_GLOBAL_GRAB_LOCK_FLG;
        }
    }
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
}

void moth_wall_ambush_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {
    RE2_FPTR_GET((&k_moth_wall_ambush_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
}

s32 moth_wall_ambush_setup(MothWork *work, s32 anim_bank, s32 anim_data) {

    work->state.h.lo.s = MOTH_SUB_STEP_1;
    work->rot_x.s = 0;
    work->be_flg |= 4;
    moth_set_hitbox_mode(work, 1);
    work->vel_x.s = MOTH_FLOOR_CLEARANCE_Y;
    work->vel_z.s = 0;
    actor_apply_local_vel_xz(work, 0);
    work->rot_z.s = -ANGLE_90;
    work->anim_state = MOTH_ANIM_PERCHED_IDLE;
    return skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

s32 moth_wall_ambush_wait(MothWork *work, s32 anim_bank, s32 anim_data) {

    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        work->extra.flee_trigger = 0U;
    }
    if ((work->ai_timer != 0) || (work->extra.flee_trigger != 0)) {
        work->state.h.lo.s = MOTH_SUB_STEP_2;
    }
    return skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_arc_fly_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    RE2_FPTR_GET(k_moth_arc_fly_state_tbl[work->state.b.step], k_moth_arc_fly_state_tbl_PcFn)(work, anim_bank, anim_data);
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_2X);
    actor_trigger_anim_sfx(work);
}

void moth_arc_fly_glide(MothWork *work) {

    MothWork *target;
    s32 vy;

    if (work->extra.target_partner.u != 0) {
        target = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], MothWork);
    } else {
        target = (MothWork *)g_player_actor;
    }
    if (work->phase_b.s == 0 && work->extra.far_range_flag.u != 0) {
        work->rot_y.s += actor_calc_turn_step_xz(work, target->pos_x.w, target->pos_z.w, 4);
        work->phase_b.s = moth_apply_swoop_hit(work);
        if (work->phase_b.s != 0) {
            work->rot_y.s += (actor_rand_u8() & 1) ? ANGLE_11_25 : -ANGLE_11_25;
        }
    }
    work->vel_y.s += work->timer.s;
    actor_apply_local_vel_yz(work, 0, 0);
    switch (work->state.b.sub_step) {
    case MOTH_ARC_APEX:
        if (work->vel_y.s >= 0) {
            work->state.b.sub_step = 1;
            work->extra.arc_timer = (work->pos_y.w - work->floor_y) >> 1;
        }
        break;
    case MOTH_ARC_MID_DROP:
        if (work->pos_y.w >= work->extra.arc_timer) {
            work->state.b.sub_step = 2;
            work->timer.s = -work->timer.s;
        }
        break;
    case MOTH_ARC_DECEL:
        if (work->pos_y.w + MOTH_ARC_FLOOR_CLEARANCE_Y >= work->floor_y) {
            work->state.h.lo.s = MOTH_SUB_STEP_2;
            return;
        }
        if (work->vel_y.s <= work->timer.s) {
            work->state.b.sub_step = 3;
            {
                s32 v = work->timer.s;
                if (v < 0) {
                    v = -v;
                }
                work->vel_y.s = v;
            }
            work->timer.s = 0;
        }
        break;
    case MOTH_ARC_TOUCHDOWN:
        if (work->pos_y.w + MOTH_ARC_FLOOR_CLEARANCE_Y >= work->floor_y) {
            work->state.h.lo.s = MOTH_SUB_STEP_2;
            return;
        }
        break;
    }
    vy = work->vel_y.s;
    if (vy < 0) {
        vy = -vy;
    }
    if (vy < work->timer.s * 2 && work->state.b.sub_step < 2) {
        if (work->extra.wall_approach_flag.u != 0 && (work->bg_hit_flags & 1)) {
            work->state.sb.ssub = 7;
            work->state.h.lo.s = 0;
        }
        if (work->extra.close_range_flag.u != 0 && moth_check_target_in_cone(work, 0, MOTH_GRAB_CONE_DIST, MOTH_GRAB_CONE_ANGLE) != 0) {
            work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
            target->invuln_flags |= MOTH_INVULN_GRAB_FLG;
            work->state.sb.ssub = 3;
            work->state.h.lo.s = 0;
        }
    }
}

void moth_arc_fly_recover(MothWork *work) {

    s32 is_stuck;
    s32 dx;
    s32 dz;

    switch (work->state.b.sub_step) {
    case MOTH_ARC_REC_INIT:
        work->state.b.sub_step = 1;
        work->timer.u = MOTH_SHORT_WAIT_BASE;
        work->anim_state = MOTH_ANIM_ARC_RECOVER;
        is_stuck = 0;
        dx = work->pos_x.w - work->extra.origin_x.s;
        work->vel_z.s = 0;
        if (dx < 0) {
            dx = -dx;
        }
        if (dx < MOTH_COL_RAD) {
            dz = work->pos_z.w - work->extra.origin_z.s;
            if (dz < 0) {
                dz = -dz;
            }
            if (dz < MOTH_COL_RAD) {
                is_stuck = 1;
            }
        }
        if (is_stuck == 0) {
            work->extra.stuck_cnt.u = 0;
        } else {
            if (++work->extra.stuck_cnt.u >= 3) {
                work->state.w = MOTH_RTN_LAND_IDLE;
                return;
            }
        }
    case MOTH_ARC_REC_STEP:
        work->vel_x.s = MOTH_CRAWL_SPD_WINGED;
        if (!(*RE2_PTR_GET(work->anim_event_flags, s32) & MOTH_ANIM_EVENT_STEP_BIT)) {
            work->vel_x.s = MOTH_CRAWL_SPD_SLOW;
        }
        actor_apply_local_vel_xz(work, 0);
        if (--work->timer.s == 0 || (work->bg_hit_flags & 1)) {
            work->state.b.sub_step = 2;
            work->anim_state = MOTH_ANIM_LAND_RESET;
            work->timer.u = (actor_rand_u8() & BIT_MASK_4) + MOTH_SHORT_WAIT_BASE;
        }
        actor_trigger_anim_sfx(work);
        break;
    case MOTH_ARC_REC_WAIT:
        if (--work->timer.s == 0) {
            work->state.w = RE2_RTN_MOVE_1;
            if (((Re2GameState *)g_game_state)->pl_hp < 0) {
                work->state.w = MOTH_RTN_RECOVER;
            }
        }
        break;
    }
    moth_check_wall_flee(work);
}

void moth_crawl_chase_long(MothWork *work, s32 anim_bank, s32 anim_data) {

    s32 target_dist;
    u16 rem_timer;
    MothAiExtra *extra;

    extra = &work->extra;
    if (work->extra.target_partner.u != 0) {
        target_dist = work->dist_to_partner & MOTH_DIST_MASK;
    } else {
        target_dist = work->dist_to_player.s;
    }
    if (work->state.b.step == 0) {
        work->state.b.step = 1U;
        work->vel_x.s = MOTH_CRAWL_SPD_WINGLESS;
        work->timer.u = MOTH_CHASE_TIMER_INIT_U;
        work->anim_state = MOTH_ANIM_CRAWL_APPROACH;
        extra->crawl_turn_step = MOTH_CRAWL_TURN_STEP;
        work->vel_z.s = 0;
        work->vel_y.s = 0;
        work->rot_x.s = 0;
        extra->stuck_cnt.s = 0;
    }
    moth_crawl_step((void *)work, anim_bank, anim_data);
    rem_timer = work->timer.u - 1;
    work->timer.u = rem_timer;
    if (((rem_timer << MOTH_TIMER_U16_SHIFT) == 0) || (target_dist < MOTH_DIST_CHASE_STOP)) {
        work->state.sb.ssub = 1;
        work->state.h.lo.u = 0;
    }
    moth_check_wall_flee(work);
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    actor_trigger_anim_sfx(work);
}

void moth_damage_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {
    work->rot_x.s = 0;
    RE2_FPTR_GET(k_moth_damage_weapon_tbl[work->state.b.sub - 1], MothStateFn)(work, anim_bank, anim_data);
}

void moth_damage_light(void *work_ptr, s32 anim_bank, s32 anim_data) {

    u8 val;
    MothAiExtra *p = &((MothWork *)work_ptr)->extra;

    val = k_moth_weapon_wing_fx_tbl[((MothWork *)work_ptr)->state.b.sub - 1];
    if (val != 0 && p->perched_flag.u == 0) {
        moth_spawn_wing_fx(work_ptr, k_moth_weapon_fx_id_tbl[((MothWork *)work_ptr)->state.b.sub - 1], val);
    } else {
        moth_spawn_part_fx(work_ptr, 0, k_moth_weapon_fx_id_tbl[((MothWork *)work_ptr)->state.b.sub - 1]);
    }
    if (p->sfx_suppress == 0) {
        sndmgr_queue_actor_sfx(3, work_ptr);
    }
    p->sfx_suppress = 0;
    moth_check_flee_threshold(work_ptr);
    ((MothWork *)work_ptr)->extra.prev_weapon_id = ((MothWork *)work_ptr)->state.b.sub;
    ((MothWork *)work_ptr)->state.w = (RE2_BE4((p->saved_r1 << MOTH_TIMER_U16_SHIFT) + (p->saved_r2 << 8) + p->saved_r3) + RE2_RTN_MOVE_0);
    ((MothWork *)work_ptr)->vel_x.u = p->saved_vel_x.u;
    ((MothWork *)work_ptr)->vel_y.u = p->saved_vel_y.u;
    ((MothWork *)work_ptr)->vel_z.u = p->saved_vel_z;
    RE2_FPTR_GET(k_moth_ai_state_tbl[((MothWork *)work_ptr)->state.b.sub], k_moth_ai_state_tbl_PcFn)(work_ptr, anim_bank, anim_data);
    p->saved_r1 = ((MothWork *)work_ptr)->state.b.sub;
    p->saved_r2 = ((MothWork *)work_ptr)->state.b.step;
    p->saved_r3 = ((MothWork *)work_ptr)->state.b.sub_step;
    p->saved_vel_x.u = ((MothWork *)work_ptr)->vel_x.u;
    p->saved_vel_y.u = ((MothWork *)work_ptr)->vel_y.u;
    p->saved_vel_z = ((MothWork *)work_ptr)->vel_z.u;
}

void moth_check_flee_threshold(void *work_ptr) {

    MothWork *work = work_ptr;
    u32 max_hp;
    MothAiExtra *p;

    p = &work->extra;
    if (p->perched_flag.u != 0) {
        p->flee_trigger = 1U;
    }
    max_hp = MOTH_HP_NORMAL;
    if (((Re2GameState *)g_game_state)->sys_flags & MOTH_GAME_EASY_FLG) {
        max_hp = MOTH_HP_EASY;
    }
    if ((p->flee_stage != 0) && (p->flee_trigger == 0) && (p->wing_state & 1) && ((u32)work->hp < ((p->flee_stage * max_hp) / 3U))) {
        p->flee_trigger = 1U;
        p->flee_stage--;
    }
}

void moth_damage_knockdown_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    MothAiExtra *extra;

    extra = &work->extra;
    RE2_FPTR_GET((&k_moth_knockdown_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
    if (work->state.b.step != 0) {
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    }
    extra->saved_vel_x.u = work->vel_x.u;
    extra->saved_vel_y.u = work->vel_y.u;
    extra->saved_vel_z = work->vel_z.u;
}

void moth_damage_knockdown_start(MothWork *work, s32 anim_bank, s32 anim_data) {

    MothAiExtra *extra;

    extra = &work->extra;
    sndmgr_queue_actor_sfx(3, work);
    extra->stuck_cnt.s = 0;
    if (work->extra.airborne_flag.u == 0) {
        work->extra.wing_mode.s = 0;
        work->extra.wing_step.s = 0;
        work->anim_state = MOTH_ANIM_KNOCKDOWN;
        work->extra.wing_state |= MOTH_WING_STATE_FLAP_FLG;
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
        work->state.w = RE2_RTN_MOVE_0;
        extra->quick_idle_flag.s = 1;
        extra->attack_cooldown.s = 0;
        extra->saved_r1 = work->state.b.sub;
        extra->saved_r2 = work->state.b.step;
        extra->saved_r3 = work->state.b.sub_step;
        return;
    }
    if (work->extra.perched_flag.u != 0) {
        moth_damage_light(work, anim_bank, anim_data);
        return;
    }
    work->state.b.step = 1U;
    if (work->extra.sfx_suppress == 0) {
        sndmgr_queue_actor_sfx(3, work);
    }
    work->extra.sfx_suppress = 0U;
    moth_spawn_part_fx(work, 0, k_moth_weapon_fx_id_tbl[work->state.b.sub - 1]);
    moth_damage_fall_setup(work, anim_bank, anim_data);
}

void moth_damage_fall_setup(MothWork *work, s32 anim_bank, s32 anim_data) {


    MothWork *target;
    MothAiExtra *s;

    if (work->extra.target_partner.u != 0) {
        target = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], MothWork);
    } else {
        target = (MothWork *)g_player_actor;
    }
    s = &work->extra;
    work->vel_x.s = 0;
    work->vel_y.s = s->saved_vel_y.s;
    work->vel_z.s = s->saved_vel_z;
    if (work->vel_y.s < 0) {
        work->vel_y.s = MOTH_FALL_MIN_VEL_Y;
    }
    work->timer.s = MOTH_FALL_RECOVERY_TIMER;
    actor_turn_toward_xz(work, target->pos_x.w, target->pos_z.w, -MOTH_FALL_TURN_SPD);
    s->far_range_flag.u = 0;
    s->close_range_flag.u = 0;
    s->wall_approach_flag.u = 0;
    moth_check_flee_threshold(work);
    work->extra.prev_weapon_id = work->state.b.sub;
    if (((u8 *)&work->anim_state)[0] != 4) {
        work->anim_state = MOTH_ANIM_AIR_HOVER;
    }
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    work->extra.sfx_suppress = 0;
}

void moth_damage_bullet_blood(void *work_ptr, s32 anim_bank, s32 anim_data) {

    moth_spawn_part_fx(work_ptr, (actor_rand_u8() + 1) & 1, 0);
    moth_damage_light(work_ptr, anim_bank, anim_data);
}

void moth_damage_heavy_hit(MothWork *work, s32 anim_bank, s32 anim_data) {

    if (work->state.b.step == 0) {
        moth_spawn_part_fx(work, 0, 7);
        moth_damage_knockdown_start(work, anim_bank, anim_data);
        return;
    }
    RE2_FPTR_GET((&k_moth_knockdown_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_damage_flame_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    RE2_FPTR_GET(k_moth_flame_dmg_state_tbl[work->state.b.step], k_moth_flame_dmg_state_tbl_PcFn)(work, anim_bank, anim_data);
    if (work->state.b.step != 3) {
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    }
    work->extra.saved_vel_x.u = work->vel_x.u;
    work->extra.saved_vel_y.u = work->vel_y.u;
    work->extra.saved_vel_z = work->vel_z.u;
}

void moth_damage_flame_scorch(MothWork *work, s32 anim_bank, s32 anim_data) {

    u32 part_idx;
    s32 off;

    sndmgr_queue_actor_sfx(3, work);
    work->extra.prev_weapon_id = work->state.b.sub;
    if (!(work->extra.wing_state & 1)) {
        work->state.b.sub = 7U;
        moth_spawn_part_fx(work, 0, 3);
        return;
    }
    work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
    work->extra.scorch_hp -= MOTH_SCORCH_HP_HIT;
    if (work->extra.scorch_hp < 0) {
        work->extra.scorch_hp = 0;
    }
    if (work->extra.scorch_hp == 0) {
        for (part_idx = 3; part_idx < 7U; part_idx++) {
            u8 *p = RE2_PTR_GET(work->parts, u8) + MOTH_PART_TINT_OFS;
            (*(s32 *)(p + (part_idx * MOTH_PART_STRIDE))) = k_moth_scorch_tint_tbl[(s8)(work->extra.scorch_hp / MOTH_SCORCH_STAGE_DIV)];
        }
    }
    if (work->extra.airborne_flag.u == 0) {
        work->state.h.lo.s = MOTH_SUB_STEP_2;
        return;
    }
    if (work->extra.perched_flag.u != 0) {
        work->state.h.lo.s = MOTH_SUB_STEP_3;
        return;
    }
    work->state.h.lo.s = MOTH_SUB_STEP_1;
    moth_damage_fall_setup(work, anim_bank, anim_data);
}

void moth_damage_burning_fall(void *work_ptr) {

    moth_swoop_glide((void *)work_ptr);
    moth_spawn_wing_fx(work_ptr, 3, actor_rand_u8() & 7);
}

void moth_damage_burn_wings_off(MothWork *work) {
    MothAiExtra *t0 = &work->extra;
    u32 i;
    Re2PartsWork *p;

    switch (work->state.b.sub_step) {
    case MOTH_BURN_WINGS_INIT:
        work->state.b.sub_step = 1;
        work->anim_state = 0;
        work->pos_y.w = work->floor_y;
        t0->wing_mode.s = 1;
        t0->wing_step.s = 0;
        t0->wing_state |= MOTH_WING_STATE_FLAP_FLG;
        if (t0->scorch_hp == 0) {
            for (i = 3; i < 7; i++) {
                p = &RE2_PTR_GET(work->parts, Re2PartsWork)[i];
                p->scale_z = MOTH_BURN_SCALE_INIT;
                p->scale_y = MOTH_BURN_SCALE_INIT;
                p->scale_x = MOTH_BURN_SCALE_INIT;
                p->flags |= MOTH_PART_SCALE_ENABLE_FLG;
            }
            t0->wing_fx_timer.s = MOTH_BURN_TIMER_INIT;
        }
    case MOTH_BURN_WINGS_SHRINK:
        for (i = 3; i < 7; i++) {
            p = &RE2_PTR_GET(work->parts, Re2PartsWork)[i];
            p->scale_x -= MOTH_BURN_SCALE_STEP;
            p->scale_y -= MOTH_BURN_SCALE_STEP;
            p->scale_z -= MOTH_BURN_SCALE_STEP;
        }
        if (p->scale_x <= MOTH_BURN_SCALE_MIN) {
            work->state.b.sub_step = 2;
        }
        break;
    case MOTH_BURN_WINGS_SWAP:
        if (work->extra.scorch_hp == 0) {
            Re2PartsWork *src = &RE2_PTR_GET(work->parts, Re2PartsWork)[13];
            Re2PartsWork *dst = &RE2_PTR_GET(work->parts, Re2PartsWork)[3];
            for (i = 0; i < 4; i++, src++, dst++) {
                dst->flags &= ~MOTH_PART_SCALE_ENABLE_FLG;
                dst->tex_param_3 = src->tex_param_3;
                dst->mesh_prim_a = src->mesh_prim_a;
                dst->mesh_vtx_b = src->mesh_vtx_b;
                dst->mesh_prim_b = src->mesh_prim_b;
                dst->tint_color = src->tint_color;
            }
            work->extra.wing_state = 0;
        } else {
            work->extra.wing_fx_timer.s = MOTH_BURN_TIMER_SHORT;
        }
        work->state.w = RE2_RTN_MOVE_1;
        work->extra.wing_state &= BIT_MASK_7;
        work->invuln_flags &= MOTH_INVULN_CLEAR_MASK;
        t0->saved_r1 = work->state.b.sub;
        t0->saved_r2 = work->state.b.step;
        t0->saved_r3 = work->state.b.sub_step;
        break;
    }
}

void moth_damage_burning_wall_drop(void *work_ptr, s32 anim_bank, s32 anim_data) {


    moth_wall_perch_drop((MothWork *)work_ptr, anim_bank, anim_data);
    moth_spawn_wing_fx(work_ptr, 3, actor_rand_u8() & 7);
}

void moth_damage_acid_hit(MothWork *work, s32 anim_bank, s32 anim_data) {


    if (work->state.b.step == 0) {
        moth_spawn_wing_fx(work, 8, actor_rand_u8() & 3);
        moth_spawn_wing_fx(work, 8, (actor_rand_u8() & 3) | 4);
        moth_damage_knockdown_start(work, anim_bank, anim_data);
        return;
    }
    RE2_FPTR_GET((&k_moth_knockdown_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_damage_spark_hit(MothWork *work, s32 anim_bank, s32 anim_data) {

    if (work->state.b.step == 0) {
        moth_damage_knockdown_start(work, anim_bank, anim_data);
        work->extra.spark_timer.s = MOTH_SPARK_TIMER_HIT;
        return;
    }
    RE2_FPTR_GET((&k_moth_knockdown_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_damage_flamethrower_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    RE2_FPTR_GET((&k_moth_flamethrower_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
    if (work->state.b.step != 3) {
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
    }
    work->extra.saved_vel_x.u = work->vel_x.u;
    work->extra.saved_vel_y.u = work->vel_y.u;
    work->extra.saved_vel_z = work->vel_z.u;
}

void moth_damage_flamethrower_burn(MothWork *work, s32 anim_bank, s32 anim_data) {


    u32 i;
    Re2PartsWork *p;

    if (work->state.b.sub == work->extra.prev_weapon_id) {
        work->extra.sfx_suppress = 1;
    }
    work->extra.scorch_hp -= 6;
    if (work->extra.scorch_hp < 0) {
        work->extra.scorch_hp = 0;
    }
    if (!(work->extra.wing_state & 1) || work->extra.scorch_hp != 0) {
        if (work->extra.sfx_cooldown == 0) {
            moth_spawn_wing_fx(work, 3, actor_rand_u8() & 7);
            work->extra.sfx_cooldown = MOTH_BURN_SFX_COOLDOWN;
        }
        moth_damage_light(work, anim_bank, anim_data);
        return;
    }
    work->invuln_flags |= MOTH_INVULN_GRAB_FLG;
    work->extra.prev_weapon_id = work->state.b.sub;
    if (work->extra.scorch_hp == 0) {
        for (i = 3; i < 7; i++) {
            p = (Re2PartsWork *)((u8 *)RE2_PTR_GET(work->parts, Re2PartsWork) + (u32)(i * sizeof(Re2PartsWork)));
            p->tint_color = k_moth_scorch_tint_tbl[(s8)(work->extra.scorch_hp / MOTH_SCORCH_STAGE_DIV)];
        }
    }
    if (work->extra.sfx_suppress == 0) {
        sndmgr_queue_actor_sfx(3, work);
    }
    work->extra.sfx_suppress = 0;
    if (work->extra.airborne_flag.u == 0) {
        work->state.h.lo.s = MOTH_SUB_STEP_2;
        return;
    }
    if (work->extra.perched_flag.u != 0) {
        work->state.h.lo.s = MOTH_SUB_STEP_3;
        return;
    }
    work->state.h.lo.s = MOTH_SUB_STEP_1;
    moth_damage_fall_setup(work, anim_bank, anim_data);
}

void moth_death_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {
    work->rot_x.s = 0;
    RE2_FPTR_GET(k_moth_death_weapon_tbl[work->state.b.sub - 1], MothStateFn)(work, anim_bank, anim_data);
    actor_set_defeated_flag(work);
}

void moth_death_standard_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {

    RE2_FPTR_GET((&k_moth_death_std_state_tbl)[work->state.b.step], MothDeathFn)(work, anim_bank, anim_data);
}

void moth_death_start(void *work_ptr, s32 anim_bank, s32 anim_data) {

    MothWork *work = work_ptr;
    moth_spawn_part_fx(work, 0, (s32) k_moth_weapon_fx_id_tbl[work->state.b.sub - 1]);
    sndmgr_queue_actor_sfx(6, work);
    if (work->extra.airborne_flag.u == 0) {
        work->state.h.lo.s = MOTH_SUB_STEP_2;
        moth_death_ground_collapse(work, anim_bank, anim_data);
        return;
    }
    if (work->extra.perched_flag.u != 0) {
        work->rot_z.s = 0;
        moth_set_hitbox_mode(work, 0);
    }
    work->state.h.lo.s = MOTH_SUB_STEP_1;
    moth_damage_fall_setup(work, anim_bank, anim_data);
}

void moth_death_air_fall(void *work_ptr, s32 anim_bank, s32 anim_data) {

    moth_swoop_glide((void *)work_ptr);
    skelanim_step_euler_keyframe(work_ptr, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
}

void moth_death_ground_collapse(void *work_ptr, s32 anim_bank, s32 anim_data) {

    MothWork *work = work_ptr;
    if (work->state.b.sub_step == 0) {
        work->state.b.sub_step = 1U;
        work->anim_state = MOTH_ANIM_DEATH_COLLAPSE;
        work->pos_y.w = (s32) work->floor_y;
    }
    if (skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X) != 0) {
        work->state.w = MOTH_RTN_CORPSE;
    }
}

void moth_death_explosive(Re2Actor *work, s32 anim_bank, s32 anim_data) {

    u32 i;
    u32 id = work->routine.bytes.routine_1;
    Re2PartsWork *base;
    Re2PartsWork *p;

    if (work->routine.bytes.routine_2 == 0) {
        if (id == 9) {
            moth_spawn_part_fx(work, 0, 4);
        }
        moth_spawn_part_fx(work, 2, 1);
        if (work->hit_zone < 3 || id != 9) {
            if (id == WPN_GRENADE_EXPL || id == WPN_ROCKET_LAUNCHER || id == WPN_BERETTA) {
                for (i = 0; i < MOTH_PART_COUNT_BODY; i++) {
                    p = &RE2_PTR_GET(work->parts, Re2PartsWork)[i];
                    p->tint_color = MOTH_TINT_EXPLOSIVE;
                }
                moth_spawn_part_fx(work, 0, MOTH_FX_EXPLOSIVE_FLASH_ID);
            }
            base = RE2_PTR_GET(work->parts, Re2PartsWork);
            p = &base[2];
            if (((Re2GameState *)g_game_state)->opt_flags & 8) {
                u16 rot_y;
                base[2].flags |= MOTH_PART_GIB_LAUNCH_FLG;
                rot_y = work->rot_y.u;
                p->cur_rot_z = -MOTH_GIB_VEL_X;
                p->vel_y = -MOTH_GIB_VEL_Y;
                p->ang_vel_x = 2;
                p->gravity_y = -5;
                p->ik_limit_c = 0;
                p->tint_color = MOTH_TINT_GIB;
                p->scale_x = MOTH_GIB_SCALE;
                p->scale_y = MOTH_GIB_SCALE;
                p->scale_z = MOTH_GIB_SCALE;
                p->col_ofs_x = rot_y;
            }
            for (i = MOTH_WING_PART_EXPL_START; i < MOTH_WING_PART_EXPL_END; i++) {
                moth_spawn_wing_fx(work, 1, i);
                moth_spawn_wing_fx(work, MOTH_FX_WING_SHRED_ID, i);
            }
        }
        moth_death_start(work, anim_bank, anim_data);
        return;
    }
    RE2_FPTR_GET((&k_moth_death_std_state_tbl)[work->routine.bytes.routine_2], MothDeathFn)(work, anim_bank, anim_data);
}

void moth_death_flame_dispatch(MothWork *work, s32 anim_bank, s32 anim_data) {
    RE2_FPTR_GET((&k_moth_death_flame_state_tbl)[work->state.b.step], MothStateFn)(work, anim_bank, anim_data);
}

void moth_death_flame_char(MothWork *work, s32 anim_bank, s32 anim_data) {

    Re2PartsWork *p;
    u32 idx;

    if (work->extra.wing_state & 1) {
        idx = 0;
        do {
            idx += 1;
            moth_spawn_wing_fx(work, 4, actor_rand_u8() & 7);
            moth_spawn_wing_fx(work, 3, actor_rand_u8() & 7);
        } while (idx < 4U);
    }
    idx = 0;
    do {
        moth_spawn_wing_fx(work, 4, idx + MOTH_WING_PART_FLAME_BASE);
        idx += 1;
    } while (idx < 4U);
    for (idx = 0; idx < MOTH_PART_COUNT_BODY; idx++) {
        p = &RE2_PTR_GET(work->parts, Re2PartsWork)[idx];
        p->tint_color = MOTH_TINT_FLAME_CHAR;
    }
    moth_death_start(work, anim_bank, anim_data);
}

void moth_death_acid_melt(MothWork *work, s32 anim_bank, s32 anim_data) {

    u32 i;
    Re2PartsWork *p;

    if (work->state.b.step == 0) {
        moth_spawn_wing_fx(work, 8, actor_rand_u8() & 3);
        moth_spawn_wing_fx(work, 8, (actor_rand_u8() & 3) | 4);
        moth_spawn_wing_fx(work, 9, actor_rand_u8() & 3);
        moth_spawn_wing_fx(work, 9, (actor_rand_u8() & 3) | 4);
        for (i = 0; i < MOTH_PART_COUNT_BODY; i++) {
            p = &RE2_PTR_GET(work->parts, Re2PartsWork)[i];
            p->tint_color = MOTH_TINT_ACID_MELT;
            p->scale_x = FX_ONE;
            p->scale_y = FX_ONE;
            p->scale_z = FX_ONE;
            p->flags |= MOTH_PART_SCALE_ENABLE_FLG;
        }
        p = &RE2_PTR_GET(work->parts, Re2PartsWork)[1];
        p->flags |= MOTH_PART_MELT_ENABLE_FLG;
        p->col_ofs_x = 0;
        p->vel_y = 0;
        p->ang_vel_x = MOTH_MELT_RATE;
        ((s8 *)&p->cur_rot_z)[0] = MOTH_MELT_RATE;
        ((s8 *)&p->cur_rot_z)[1] = MOTH_MELT_RATE;
        moth_death_start(work, anim_bank, anim_data);
    } else {
        RE2_FPTR_GET((&k_moth_death_std_state_tbl)[work->state.b.step], MothDeathFn)(work, anim_bank, anim_data);
    }
    if (work->extra.wing_state != 0) {
        for (i = 3; i < 7; i++) {
            p = &RE2_PTR_GET(work->parts, Re2PartsWork)[i];
            if (p->scale_x >= MOTH_MELT_SCALE_MIN_EX) {
                p->scale_x -= MOTH_MELT_SCALE_STEP;
                p->scale_y -= MOTH_MELT_SCALE_STEP;
                p->scale_z -= MOTH_MELT_SCALE_STEP;
            }
        }
    }
}

void moth_death_spark_char(MothWork *work, s32 anim_bank, s32 anim_data) {

    u32 part_idx;
    Re2PartsWork *p;

    if (work->state.b.step == 0) {
        moth_spawn_part_fx(work, 2, MOTH_FX_SPARK_DEATH_ID);
        work->extra.spark_timer.s = MOTH_SPARK_TIMER_DEATH;
        for (part_idx = 0; part_idx < MOTH_PART_COUNT_BODY; part_idx++) {
            p = &RE2_PTR_GET(work->parts, Re2PartsWork)[part_idx];
            p->tint_color = MOTH_TINT_SPARK_CHAR;
        }
        moth_death_start(work, anim_bank, anim_data);
        return;
    }
    RE2_FPTR_GET((&k_moth_death_std_state_tbl)[work->state.b.step], MothDeathFn)(work, anim_bank, anim_data);
}

void moth_attack_noop(void) {

}

void moth_corpse_idle(Re2Actor *work) {

    if (work->routine.bytes.routine_1 == 0) {
        work->routine.bytes.routine_1 = 1U;
        work->be_flg |= MOTH_BE_FLG_CORPSE;
        ((Re2GameState *)g_game_state)->ivy_global_flg &= MOTH_GLOBAL_GRAB_LOCK_CLR;
    }
    moth_corpse_blood_pool(work);
}

void moth_corpse_blood_pool(void *work_ptr) {
    Re2ShadowSlot *slot = RE2_PTR_GET(((MothWork *)work_ptr)->shadow_slot, Re2ShadowSlot);
    switch (((MothWork *)work_ptr)->extra.blood_pool_step) {
    case MOTH_BLOOD_INIT:
        ((MothWork *)work_ptr)->extra.blood_pool_step = 1;
        shadow_set_slot_color(slot, MOTH_BLOOD_POOL_RGBA);
        ((MothWork *)work_ptr)->phase_b.u = MOTH_BLOOD_POOL_FRAMES;
    case MOTH_BLOOD_EXPAND:
        slot->radius_x += MOTH_BLOOD_POOL_STEP_X;
        slot->radius_z += MOTH_BLOOD_POOL_STEP_Z;
        ((MothWork *)work_ptr)->phase_b.s -= 1;
        if (((MothWork *)work_ptr)->phase_b.s == 0) {
            ((MothWork *)work_ptr)->extra.blood_pool_step = 2;
        }
        break;
    case MOTH_BLOOD_DONE:
        break;
    }
}

void moth_player_grabbed_cb(MothWork *player, s32 anim_bank, s32 anim_data) {


    switch (player->state.b.sub) {
    case MOTH_PLGRAB_START:
        player->state.b.sub = 1;
        player->anim_state = MOTH_ANIM_PL_GRAB_START;
        player->move_flags.u |= 1;
        pad_rumble_add_small(MOTH_RUMBLE_GRAB_SMALL_DUR, 0);
        pad_rumble_add_large(MOTH_RUMBLE_GRAB_LARGE_DUR, MOTH_RUMBLE_GRAB_START, 0);
    case MOTH_PLGRAB_LOCKIN:
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X) != 0) {
            player->state.b.sub = 2;
            player->anim_state = MOTH_ANIM_CRAWL_APPROACH;
        }
        break;
    case MOTH_PLGRAB_DRAIN:
        skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X);
        if ((actor_rand_u8() & 7) == 0) {
            moth_spawn_part_fx(player, k_moth_pl_grab_fx_part_tbl[actor_rand_u8() & 3], 2);
            pad_rumble_add_small((actor_rand_u8() & 3) + 3, actor_rand_u8() & 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 2, MOTH_RUMBLE_GRAB_DRAIN, actor_rand_u8() & 3);
            pad_rumble_add_small((actor_rand_u8() & 3) + 3, (actor_rand_u8() & 3) + 3);
            pad_rumble_add_large((actor_rand_u8() & 3) + 2, MOTH_RUMBLE_GRAB_DRAIN, (actor_rand_u8() & 3) + 3);
        }
        break;
    case MOTH_PLGRAB_RELEASE_START:
        player->state.b.sub = 4;
        player->anim_state = MOTH_ANIM_TURN_CRAWL;
        pad_rumble_add_large(3, MOTH_RUMBLE_GRAB_RELEASE, 0);
        pad_rumble_add_large(MOTH_RUMBLE_RELEASE_DUR, MOTH_RUMBLE_GRAB_RELEASE, 0);
    case MOTH_PLGRAB_RELEASE_END:
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_bank), RE2_PTR(void, anim_data), MOTH_ANIM_SPD_1X) != 0) {
            player->state.w = RE2_RTN_MOVE_0;
            player->move_flags.u &= MOTH_MOVE_FLG_GRAB_CLR;
            player->invuln_flags &= MOTH_INVULN_CLEAR_MASK;
            player->be_flg &= ~MOTH_BE_FLG_CORPSE;
        }
        break;
    }
    if (player->state.b.step != 0) {
        player->state.b.step = 0;
        sndmgr_queue_sfx_3d(MOTH_SFX_PLAYER_GRAB_BITE, &player->pos_x.w);
    }
}

void moth_set_wing_rot(MothWork *work, s32 wing_mask, s16 rot_x, s16 rot_y) {
    Re2PartsWork *part;

    part = &RE2_PTR_GET(work->parts, Re2PartsWork)[wing_mask & BIT_MASK_6];
    if (!(wing_mask & MOTH_WING_MASK_NO_X_FLG)) {
        part->rot_x = (s16) -rot_x;
        part->rot_y_5a = (s16) -rot_y;
        gte_rot_matrix_yxz(&part->rot_x, part->local_mtx);
    }
    if (!(wing_mask & MOTH_WING_MASK_NO_Y_FLG)) {
        part += 2;
        part->rot_x = rot_x;
        part->rot_y_5a = rot_y;
        gte_rot_matrix_yxz(&part->rot_x, part->local_mtx);
    }
}

void moth_update_wings(void *work_ptr) {

    MothWork *work = work_ptr;
    MothAiExtra *extra;

    extra = &work->extra;
    if (extra->wing_fx_timer.u != 0) {
        extra->wing_fx_timer.u--;
        if ((extra->wing_state & 1) && (extra->wing_fx_timer.u & 1)) {
            moth_spawn_wing_fx(work, 3, actor_rand_u8() & 7);
        }
    }
    if (extra->wing_state & MOTH_WING_STATE_FLAP_FLG) {
        RE2_FPTR_GET((&k_moth_wing_state_tbl)[extra->wing_mode.u], MothWingStateFn)(work, extra);
    }
}

void moth_wing_flap_burst(MothWork *work, MothAiExtra *extra) {
    u8 rem_flaps;

    if (extra->wing_step.u == 0) {
        extra->flap_counter.u = MOTH_WING_BURST_FLAP_CNT_U;
    }
    moth_wing_flap_step(work, extra);
    rem_flaps = extra->flap_counter.u - 1;
    extra->flap_counter.u = rem_flaps;
    if ((rem_flaps << MOTH_FLAP_U8_SHIFT) == 0) {
        extra->wing_state &= BIT_MASK_7;
    }
    moth_set_wing_rot(work, 3, extra->wing_angle_a.s, 0);
    moth_set_wing_rot(work, 4, extra->wing_angle_b.s, 0);
}

void moth_wing_flap_loop(MothWork *work, MothAiExtra *extra) {
    moth_wing_flap_step(work, extra);
    moth_set_wing_rot(work, 3, extra->wing_angle_a.s, 0);
    moth_set_wing_rot(work, 4, extra->wing_angle_b.s, 0);
}

void moth_wing_flap_single(MothWork *work, MothAiExtra *extra) {
    if (extra->wing_step.u == 0) {
        extra->flap_counter.s = 0;
    }
    moth_wing_flap_step(work, extra);
    if (extra->flap_counter.s == 0) {
        if (extra->wing_step.u == 2) {
            extra->flap_counter.s = 1;
        }
    } else if (extra->wing_step.u == 1) {
        extra->wing_state &= BIT_MASK_7;
    }
    moth_set_wing_rot(work, MOTH_WING_MASK_PART_L, extra->wing_angle_a.s, 0);
    moth_set_wing_rot(work, MOTH_WING_MASK_PART_R, extra->wing_angle_b.s, 0);
}

void moth_wing_flap_step(void *work_ptr, MothAiExtra *extra) {
    u8 step;

    step = extra->wing_step.u;
    switch (step) {
    case MOTH_FLAP_INIT:
        extra->wing_step.u = 1U;
        extra->wing_angle_a.s = -MOTH_WING_ANGLE_MIN;
        extra->wing_angle_b.s = -MOTH_WING_ANGLE_MIN;

    case MOTH_FLAP_UPSTROKE:
        extra->wing_angle_a.s += MOTH_WING_ANGLE_STEP;
        if (extra->wing_angle_a.s >= MOTH_WING_ANGLE_MAX) {
            extra->wing_step.u = 2U;
            extra->wing_angle_a.s = MOTH_WING_ANGLE_MAX;
        }
        break;
    case MOTH_FLAP_DOWNSTROKE:
        extra->wing_angle_a.s -= MOTH_WING_ANGLE_STEP;
        if (extra->wing_angle_a.s < -MOTH_WING_ANGLE_LOW_THRESH) {
            extra->wing_step.u = 1U;
            extra->wing_angle_a.s = -MOTH_WING_ANGLE_MIN;
        }
        break;
    }
    extra->wing_angle_b.u = extra->wing_angle_a.u;
}

s32 *moth_select_target(void *work_ptr) {

    MothWork *work = work_ptr;
    s32 *target_actor;
    s32 partner_dist;

    target_actor = (s32 *)g_player_actor;
    work->extra.target_partner.s = 0;
    if (((Re2GameState *)g_game_state)->status_flg & MOTH_GAME_PARTNER_ACTIVE_FLG) {
        partner_dist = work->dist_to_partner;
        if (((partner_dist & MOTH_DIST_FLAG_MASK) == MOTH_DIST_PARTNER_VALID) && ((u32) (partner_dist & MOTH_DIST_MASK) < work->dist_to_player.u)) {
            target_actor = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], s32);
            work->extra.target_partner.s = 1;
        }
    }
    return target_actor;
}

s32 moth_check_target_in_cone(void *work_ptr, s32 use_partner, s32 max_dist, s16 cone_angle) {


    Re2Actor *target;
    s32 dist;
    s32 res;

    if (use_partner != 0) {
        target = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor);
        dist = ((MothWork *)work_ptr)->dist_to_partner & MOTH_DIST_MASK;
    } else {
        target = (Re2Actor *)g_player_actor;
        dist = ((MothWork *)work_ptr)->dist_to_player.s;
    }
    res = actor_calc_turn_step_xz(work_ptr, target->pos_x.w, target->pos_z.w, cone_angle);
    if ((dist < max_dist) && (res == 0)) {
        if (target->hp >= 0) {
            if (!(target->invuln_timer & MOTH_INVULN_GRAB_FLG)) {
                return 1;
            }
        }
    }
    return 0;
}

s32 moth_apply_swoop_hit(void *work_ptr) {


    if (moth_check_target_in_cone(work_ptr, 0, MOTH_GRAB_CONE_DIST, MOTH_GRAB_CONE_ANGLE) != 0) {
        sndmgr_queue_actor_sfx(4, work_ptr);
        if (pl_apply_damage(MOTH_SWOOP_DAMAGE, 0) != 2) {
            moth_set_target_damage(0, actor_same_facing_hemi(work_ptr, (void *)g_player_actor) & BYTE_MASK);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(8, MOTH_RUMBLE_SWOOP_HIT, 0);
            return 1;
        }
        moth_set_target_dead(0);
        ((Re2GameState *)g_game_state)->pl_be_flag |= 2;
        return 2;
    }
    if ((((Re2GameState *)g_game_state)->status_flg & MOTH_GAME_PARTNER_ACTIVE_FLG) && (moth_check_target_in_cone(work_ptr, 1, MOTH_GRAB_CONE_DIST, MOTH_GRAB_CONE_ANGLE) != 0)) {
        sndmgr_queue_actor_sfx(4, work_ptr);
        if (partner_ai_apply_damage(RE2_PTR(void, MOTH_SWOOP_DAMAGE), 0, 0) != 2) {
            moth_set_target_damage(1, actor_same_facing_hemi(work_ptr, RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], void)) & BYTE_MASK);
            return 1;
        }
        moth_set_target_dead(1);
        return 2;
    }
    return 0;
}

void moth_set_target_damage(s32 use_partner, s32 hit_hemi) {

    MothWork *target;

    if (use_partner != 0) {
        target = (MothWork *)RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], s32);
    } else {
        target = (MothWork *)g_player_actor;
    }
    target->state.sb.smain = 2;
    target->state.sb.ssub = hit_hemi + 2;
    target->state.sb.sstep = 0;
    target->state.sb.ssub_step = 0;
    target->invuln_flags |= MOTH_INVULN_GRAB_FLG;
}

void moth_set_target_dead(s32 use_partner) {

    u8 *target_actor;
    if (use_partner != 0) {
        target_actor = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], u8);
    } else {
        target_actor = g_player_actor;
    }
    target_actor[4] = 3;
    target_actor[5] = 0;
    target_actor[6] = 0;
    target_actor[7] = 0;
}

void moth_spawn_part_fx(void *work_ptr, s32 part_idx, u8 fx_idx) {

    Re2SVec fx_pos;
    s32 a1;
    MothWork *v0;
    Re2PartsWork *part;
    MothPartFxEntry *s0;
    u8 flag;
    u32 id;

    MothWork *p;
    s0 = &((MothPartFxEntry *)k_moth_esp_def_tbl)[fx_idx];
    p = RE2_PTR(MothWork, RE2_PTR_ADDR(work_ptr) | ((RE2_PTR_ADDR(work_ptr) << 1) & 1U));
    if (p->extra.target_partner.u != 0) {
        v0 = (MothWork *)RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], void);
    } else {
        v0 = (MothWork *)g_player_actor;
    }
    a1 = (s16)actor_atan2_xz(
        ((MothWork *)work_ptr)->pos_x.h.lo,
        ((MothWork *)work_ptr)->pos_z.h.lo,
        v0->pos_x.h.lo,
        v0->pos_z.h.lo);
    part = &RE2_PTR_GET(p->parts, Re2PartsWork)[part_idx & BYTE_MASK];
    flag = s0->world_space_flg;
    id = flag & BIT_MASK_7;
    if (!(flag & MOTH_FX_WORLD_SPACE_FLG)) {
        fx_pos.vx = part->world_x.s.lo;
        fx_pos.vy = part->world_y.s.lo;
        fx_pos.vz = part->world_z.s.lo;
        esp_spawn_basic((id << MOTH_ESP_ID_SHIFT) | ((s0->esp_seq_base + s0->esp_seq_ofs) << MOTH_ESP_SEQ_SHIFT) | s0->esp_param, a1, &k_gte_identity_mtx, &fx_pos);
    } else {
        fx_pos.vz = 0;
        fx_pos.vy = 0;
        fx_pos.vx = 0;
        esp_spawn_basic((id << MOTH_ESP_ID_SHIFT) | ((s0->esp_seq_base + s0->esp_seq_ofs) << MOTH_ESP_SEQ_SHIFT) | s0->esp_param, a1, part->world_mtx, &fx_pos);
    }
}

void moth_spawn_wing_fx(void *work_ptr, s32 fx_id, s32 ofs_idx) {

    MothWork *work = work_ptr;
    Re2SVec sv1;
    Re2SVec sv2;
    s16 *q;
    s32 idx;
    MothWingFxEntry *t1;
    s32 id;
    Re2PartsWork *p;

    q = &k_moth_wing_fx_ofs_tbl[ofs_idx * 4];
    idx = *q++;
    id = fx_id & BIT_MASK_7;
    t1 = &((MothWingFxEntry *)k_moth_esp_def_tbl)[id];
    p = &RE2_PTR_GET(work->parts, Re2PartsWork)[idx];
    if (!(fx_id & MOTH_FX_WORLD_SPACE_FLG)) {
        sv1.vx = *q++;
        sv1.vy = *q++;
        sv1.vz = *q;
        esp_spawn_basic(((t1->b0 & BIT_MASK_7) << 24) | ((t1->b1 + t1->h2) << 16) | t1->h4, work->rot_y.s, p->world_mtx, &sv1);
    } else {
        sv1.vx = p->world_x.s.lo;
        sv1.vy = work->floor_y;
        sv1.vz = p->world_z.s.lo;
        sv2.vx = q[0];
        sv2.vy = 0;
        sv2.vz = q[2];
        moth_spawn_rotated_fx(work, id, &sv1, &sv2);
    }
}

void moth_spawn_rotated_fx(void *work_ptr, s32 fx_id, Re2SVec *origin, void *local_ofs) {

    MothWork *work = work_ptr;
    Re2SVec sv;
    Re2Matrix mat;
    MothRotFxEntry *fx_entry;

    fx_entry = &((MothRotFxEntry *)k_moth_esp_def_tbl)[fx_id & BIT_MASK_7];
    gte_rot_matrix_yxz(&work->rot_x, &mat);
    gte_apply_matrix_sv_asm(&mat, local_ofs, &sv);
    sv.vx += origin->vx;
    sv.vy += origin->vy;
    sv.vz += origin->vz;
    esp_spawn_basic(((fx_entry->b0 & BIT_MASK_7) << MOTH_ESP_ID_SHIFT) | ((fx_entry->b1 + fx_entry->h2) << MOTH_ESP_SEQ_SHIFT) | fx_entry->h4, work->rot_y.s, &k_gte_identity_mtx, &sv);
}

void moth_set_hitbox_mode(void *work_ptr, s32 perched) {
    MothWork *work = work_ptr;
    if (perched == 0) {
        work->col_ofs_z = -MOTH_COL_RAD;
        work->col_depth = MOTH_COL_DEPTH_GROUND;
        work->col_w = MOTH_COL_RAD;
        work->col_h = MOTH_COL_HEIGHT;
        return;
    }
    work->col_depth = MOTH_COL_DEPTH_PERCHED;
    work->col_ofs_z = 0;
    work->col_w = 4;
    work->col_h = 4;
}
