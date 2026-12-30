/* enemies/birkin_g4/em_birkin_g4_sub.c (30 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Birkin G4 actor flags, part indices, animations, SFX, and VFX constants */
#define G4_FLAG_ALT_JUMP_SIDE          0x0020
#define G4_FLAG_DEATH_ACTIVE           0x0040
#define G4_FLAG_ABORT_DEATH            0x0080
#define G4_FLAG_RESUMED_AI             0x0100
#define G4_FLAG_MELT_DONE              0x0800
#define G4_FLAG_COLLAPSE_LOCKED        0x1000
#define G4_BOSS_FLAG_DEAD              0x0004
#define G4_GAME_FLAG_GRAPPLE_LOCK      0x0040

#define G4_PART_TORSO                  10
#define G4_PART_HEAD                   26
#define G4_PART_WORLD_MTX_OFF          0x38
#define G4_PART_FLAG_STAINED           0x0080
#define G4_PART_FLAG_SCALED            0x0400
#define G4_PART_FLAG_DETACHED          0x4000

#define G4_ANIM_DEAD_SLASH             RE2_BE4(0x00000700)
#define G4_ANIM_MAUL_GRAB              RE2_BE4(0x01000700)
#define G4_ANIM_MAUL_THROW             RE2_BE4(0x02000000)
#define G4_ANIM_DEAD_MAUL_SETTLE       RE2_BE4(0x02550F00)
#define G4_ANIM_MAUL_RECOVER           RE2_BE4(0x06000700)
#define G4_ANIM_DEATH_COLLAPSE         RE2_BE4(0x11000700)
#define G4_ANIM_DEATH_MELT             RE2_BE4(0x1C000700)
#define G4_ANIM_STEP_SLOW              0x0100
#define G4_ANIM_STEP_NORMAL            0x0200
#define G4_ANIM_STEP_FAST              0x0400
#define G4_ANIM_STEP_RECOVER           RE2_BE4(0x00010200)
#define G4_ANIM_EVT_FOOTSTEP           0x00010000

#define G4_SFX_DEATH_ROAR              13
#define G4_SFX_MAUL_CRUSH              0x04000001
#define G4_SFX_MAUL_BITE               0x04010001
#define G4_SFX_MAUL_THROW              0x04020001

#define G4_DEATH_BLOOD_OFS_X_HIGH      200
#define G4_DEATH_BLOOD_OFS_Y_HIGH      200
#define G4_DEATH_BLOOD_OFS_X2_HIGH     300
#define G4_DEATH_BLOOD_OFS_X_LOW       150
#define G4_DEATH_BLOOD_OFS_Y_LOW       800
#define G4_DEATH_BLOOD_OFS_Y2_LOW      700
#define G4_ESP_BLOOD_BURST_BASE        0x17D0
#define G4_ESP_BLOOD_ALT_BIT           0x00010000
#define G4_BLOOD_JITTER_OFS            64
#define G4_ESP_ANGLE_SCALE             16

#define G4_COLLAPSE_SPRAY_START_FRAME  11
#define G4_COLLAPSE_SPRAY_LEN_U        0x4FU
#define G4_COLLAPSE_DRIP_START_FRAME   91
#define G4_COLLAPSE_HEAD_SPRAY_1_FRAME 6
#define G4_COLLAPSE_HEAD_SPRAY_2_FRAME 61
#define G4_COLLAPSE_HEAD_SPRAY_LEN_U   0x1DU
#define G4_COLLAPSE_STAIN_FRAME        50
#define G4_COLLAPSE_MORPH_START_FRAME  61
#define G4_STAIN_RATE_DEATH            0x30
#define G4_STAIN_COLOR_DARK            0x00202020
#define G4_STAIN_RATE_SLASH            0x40
#define G4_STAIN_COLOR_SLASH           0x30

#define G4_TORSO_BLOOD_X_CENTER        0x039D
#define G4_TORSO_BLOOD_X_INNER         0x0145
#define G4_TORSO_BLOOD_YZ_CENTER       0x007D
#define G4_ESP_COLLAPSE_BASE_1         0x13E8
#define G4_ESP_COLLAPSE_BASE_2         0x0C18
#define G4_ESP_COLLAPSE_BASE_3         0x1000
#define G4_ESP_COLLAPSE_BASE_4         0x0830
#define G4_ESP_HEAD_TYPE_BASE          0x10
#define G4_HEAD_BLOOD_X_FAR            300
#define G4_HEAD_BLOOD_X_NEAR           200
#define G4_HEAD_BLOOD_Y_COLLAPSE       0x019E
#define G4_HEAD_BLOOD_Y_MELT           0x016C
#define G4_HEAD_BLOOD_Z_CENTER         0x0040

#define G4_DEATH_SHADOW_COLOR_INIT     0x80808000
#define G4_SHADOW_RGB_INC              0x00010100
#define G4_SHADOW_ALPHA_DEC            0x01000000
#define G4_SHADOW_GREEN_MASK           0x00FF0000
#define G4_SHADOW_GREEN_MAX_U          0x00BF0000U
#define G4_SHADOW_KEEP_RB_MASK         0xFF0000FF
#define G4_SHADOW_GB_CLAMP             0x00BFBF00
#define G4_SHADOW_ALPHA_MASK           0xFF000000
#define G4_SHADOW_ALPHA_MIN_U          0x0FFFFFFFU
#define G4_SHADOW_RGB_MASK             0x00FFFFFF
#define G4_SHADOW_ALPHA_CLAMP          0x10000000

#define G4_SHAKE_TIMER_MIN             10
#define G4_MELT_PART_SCALE_MIN         0x0081
#define G4_MELT_HEAD_DRIP_MAX_FRAME    30
#define G4_MELT_HEAD_SCALE_STEP        16
#define G4_MORPH_HALF_MAX_PLUS_ONE     0x0801
#define G4_MORPH_MELT_DONE_THRESH      0x13E9

#define G4_MAUL_GRAB_TURN_STEP         0x0100
#define G4_MAUL_THROW_YAW_OFS          300
#define G4_DEAD_MAUL_THROW_YAW_OFS     100
#define G4_MAUL_BLOOD_OFS              0x0100
#define G4_DEAD_MAUL_BLOOD_MAX_FRAME   10
#define G4_DEAD_MAUL_CRUSH_FRAME       30
#define G4_DEAD_MAUL_THROW_END_FRAME   35
#define G4_DEAD_SLASH_BLEED_MAX_FRAME  60
#define G4_SLASH_PART_ATTACH_BASE      18
#define G4_SLASH_PART_LOCAL_Y          600
#define G4_SLASH_PART_LOCAL_Z          300
#define G4_ESP_SLASH_BLOOD_A           0x00001F40
#define G4_ESP_SLASH_BLOOD_B           0x00021F40
#define G4_ESP_SLASH_DRIP_A            0x07D0
#define G4_ESP_SLASH_DRIP_B            0x0FA0

#define G4_RUMBLE_POWER_MAX            250
#define G4_RUMBLE_POWER_MED            120
#define G4_RUMBLE_DUR_SHORT            30
#define G4_RUMBLE_DUR_RAMP             60
#define G4_RUMBLE_DUR_LONG             120
#define G4_RUMBLE_DELAY_1              10
#define G4_RUMBLE_DELAY_2              23
#define G4_RUMBLE_DELAY_3              40
#define G4_RUMBLE_DELAY_4              72

/* Jaw morph, head aim, wall-kick, and arena leap/jump-node constants */
#define G4_ANGLE_180_U                 0x0800U
#define G4_JAW_PHASE_MAX               0x3F
#define G4_JAW_INIT_SPEED              120
#define G4_JAW_CURVE_SCALE             16
#define G4_JAW_ROAR_WEIGHT_A_MAX       0x0C00
#define G4_JAW_ROAR_CHOMP_COUNT        10
#define G4_JAW_ROAR_CLOSE_ACCEL        32
#define G4_JAW_ROAR_CLOSE_MAX_SPD      256
#define G4_JAW_ROAR_OPEN_MAX_SPD       64
#define G4_JAW_ROAR_RELAX_STEP         32
#define G4_JAW_ROAR_TARGET_SUB         0x0264
#define G4_JAW_ROAR_TARGET_ADD         0x02C8
#define G4_JAW_SNAP_MIN_WEIGHT         0x0338
#define G4_JAW_GNASH_INIT_REPEAT       120
#define G4_JAW_GNASH_TARGET_INIT       0x0080
#define G4_JAW_GNASH_TARGET_NEG        0x0138
#define G4_JAW_GNASH_TARGET_POS        0x0178
#define G4_JAW_GNASH_MAX_SPD           256
#define G4_JAW_BONE_PAIR_SUM           11

#define G4_HEAD_YAW_HALF_PLUS_ONE      0x0801
#define G4_HEAD_PITCH_MIN              0x02C8
#define G4_LEAP_COL_RADIUS             1400
#define G4_LEAP_COL_HEIGHT             1280
#define G4_ARENA_WEST_BOUND_X          15000
#define G4_ARENA_EAST_BOUND_X          11799
#define G4_CRATE_JUMP_TURN_THRESH      0x0270

typedef enum BirkinG4DeathCollapseStep {
    BIRKIN_G4_DEATH_INIT = 0,
    BIRKIN_G4_DEATH_COLLAPSE_ANIM = 1,
    BIRKIN_G4_DEATH_MUTATE_MELT = 2,
    BIRKIN_G4_DEATH_DONE = 3
} BirkinG4DeathCollapseStep;

typedef enum BirkinG4PlHitMaulStep {
    BIRKIN_G4_MAUL_HIT_INIT = 0,
    BIRKIN_G4_MAUL_HIT_GRAB_ALIGN = 1,
    BIRKIN_G4_MAUL_HIT_CHOMP = 2,
    BIRKIN_G4_MAUL_HIT_THROW_START = 3,
    BIRKIN_G4_MAUL_HIT_THROW_SLIDE = 4,
    BIRKIN_G4_MAUL_HIT_RECOVER_START = 5,
    BIRKIN_G4_MAUL_HIT_RECOVER_ANIM = 6
} BirkinG4PlHitMaulStep;

typedef enum BirkinG4PlDeadSlashStep {
    BIRKIN_G4_DEAD_SLASH_INIT = 0,
    BIRKIN_G4_DEAD_SLASH_ANIM = 1,
    BIRKIN_G4_DEAD_SLASH_DONE = 2
} BirkinG4PlDeadSlashStep;

typedef enum BirkinG4PlDeadMaulStep {
    BIRKIN_G4_DEAD_MAUL_INIT = 0,
    BIRKIN_G4_DEAD_MAUL_GRAB_ALIGN = 1,
    BIRKIN_G4_DEAD_MAUL_CHOMP = 2,
    BIRKIN_G4_DEAD_MAUL_THROW_START = 3,
    BIRKIN_G4_DEAD_MAUL_THROW_SLIDE = 4,
    BIRKIN_G4_DEAD_MAUL_SETTLE = 5,
    BIRKIN_G4_DEAD_MAUL_DONE = 6
} BirkinG4PlDeadMaulStep;

typedef enum BirkinG4JawIdleStep {
    BIRKIN_G4_JAW_IDLE_INIT = 0,
    BIRKIN_G4_JAW_IDLE_PULSE_C = 1,
    BIRKIN_G4_JAW_IDLE_PULSE_A = 2,
    BIRKIN_G4_JAW_IDLE_PULSE_B = 3
} BirkinG4JawIdleStep;

typedef enum BirkinG4JawRoarStep {
    BIRKIN_G4_JAW_ROAR_INIT = 0,
    BIRKIN_G4_JAW_ROAR_WIDEN = 1,
    BIRKIN_G4_JAW_ROAR_OPEN_FULL = 2,
    BIRKIN_G4_JAW_ROAR_CHOMP_CLOSE = 3,
    BIRKIN_G4_JAW_ROAR_CHOMP_OPEN = 4,
    BIRKIN_G4_JAW_ROAR_RELAX = 5
} BirkinG4JawRoarStep;

typedef enum BirkinG4JawSlowOpenStep {
    BIRKIN_G4_JAW_SLOW_OPEN_INIT = 0,
    BIRKIN_G4_JAW_SLOW_OPEN_MOVE = 1
} BirkinG4JawSlowOpenStep;

typedef enum BirkinG4JawSnapShutStep {
    BIRKIN_G4_JAW_SNAP_INIT = 0,
    BIRKIN_G4_JAW_SNAP_CLAMP = 1,
    BIRKIN_G4_JAW_SNAP_REBOUND = 2,
    BIRKIN_G4_JAW_SNAP_DONE = 3
} BirkinG4JawSnapShutStep;

typedef enum BirkinG4JawFastOpenStep {
    BIRKIN_G4_JAW_FAST_OPEN_INIT = 0,
    BIRKIN_G4_JAW_FAST_OPEN_MOVE = 1
} BirkinG4JawFastOpenStep;

typedef enum BirkinG4JawCloseStep {
    BIRKIN_G4_JAW_CLOSE_INIT = 0,
    BIRKIN_G4_JAW_CLOSE_MOVE = 1
} BirkinG4JawCloseStep;

typedef enum BirkinG4JawGnashStep {
    BIRKIN_G4_JAW_GNASH_INIT = 0,
    BIRKIN_G4_JAW_GNASH_SWING_POS = 1,
    BIRKIN_G4_JAW_GNASH_SWING_NEG = 2
} BirkinG4JawGnashStep;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef union {
    s32 w;
    u32 uw;
    struct {
        RE2_BE_PAIR(s16 hi, s16 lo);
    } s;
    struct {
        RE2_BE_PAIR(s16 hi, u16 lo);
    } u;
} BirkinG4Split32;
typedef struct {
    s16 a[8];
} BirkinG4CollapseTbl;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG4MaulVec3s;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG4SlashVec3s;
typedef struct {
    s16 val;
    s16 pad_a;
} BirkinG4WeightElem;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG4DeadMaulVec3s;
typedef struct {
    s16 weight;
    s16 pad;
} BirkinG4JawWeight;
typedef struct {
    s16 x;
    s16 y;
} Pair;
typedef struct {
    s16 val;
    s16 pad;
} BirkinG4GnashWeight;
typedef struct { s16 x, y, z, pad; } BirkinG4HeadAimVec3s;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} BirkinG4LaunchVec3s;
typedef struct {
    s16 m[3][3];
    s32 t[3];
} BirkinG4LaunchMtx;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} BirkinG4LeapVec3s;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 x;
    s16 z;
} Pair16;
typedef struct {
    s16 x;
    s16 z;
} Point2s;
typedef struct {
    s8 uv_x;
    s8 uv_y;
    s8 target_x;
    s8 target_y;
    union {
        s16 w;
        struct {
            RE2_BE_PAIR(s8 hi, u8 lo);
        } b;
    } vel_x;
    union {
        s16 w;
        struct {
            RE2_BE_PAIR(s8 hi, u8 lo);
        } b;
    } vel_y;
    s16 accel_x;
    s16 accel_y;
    u8 pad0C[0x8];
    u8 part_idx;
    s8 max_x;
    s8 min_x;
    s8 max_y;
    s8 min_y;
    u8 pad19[0x3];
} BirkinG4EyeUvState;
typedef struct {
    u32 be_flag;
    u8 pad04[4];
    union {
        MATRIX mat;
        struct {
            u8 mtx[0x14];
            BirkinG4Split32 tx;
            BirkinG4Split32 ty;
            BirkinG4Split32 tz;
        } pos;
    } local;
    u8 pad28[0x10];
    union {
        u8 mtx[0x20];
        struct {
            u8 rot[0x14];
            BirkinG4Split32 x;
            BirkinG4Split32 y;
            BirkinG4Split32 z;
        } pos;
    } world;
    u16 rot_x;
    u16 rot_y;
    u16 rot_z;
    u8 pad5E[6];
    RE2_PTR_CELL(void) parent_mtx;
    u8 pad68[0xB8];
    RE2_PTR_CELL(Re2MorphWork) morph_weights;
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[2];
    RE2_PTR_CELL(void) parent_part;
    s32 stain_rate;
    s32 stain_color;
    u8 pad138[0x40];
} BirkinG4Part;
typedef struct BirkinG4SubActor {
    u32 be_flag;
    Re2RoutineState routine;
    u8 pad08[0x0C];
    union {
        MATRIX root_mtx;
        struct {
            u8 mtx[0x14];
            BirkinG4Split32 pos_x;
            s32 pos_y;
            BirkinG4Split32 pos_z;
        } pos;
    } root;
    u8 pad34[0x30];
    union {
        u8 rot_vec[6];
        struct {
            s16 x;
            Re2I16 y;
            s16 z;
        } axis;
    } rot;
    u8 pad6A[0x13A];
    s32 alt_anim_table;
    u8 pad1A8[2];
    u16 status_flags;
    u8 pad1AC[0x34];
    union {
        s16 vel[3];
        Re2I16 move_speed;
    } u1E0;
    u8 pad1E6[2];
    Re2RoutineState anim;
    u8 pad1EC[0xA];
    Re2I16 target_yaw;
    u8 pad1F8[8];
    s16 target_x;
    u8 pad202[2];
    s16 target_z;
    s8 shake_idx;
    s8 shake_timer;
    s32 shadow_slot;
    u8 pad20C[8];
    RE2_PTR_CELL(u32) anim_event_flags;
    s32 alt_anim_data;
    u8 pad21C[0x18];
    RE2_PTR_CELL(BirkinG4Part) parts;
    u8 pad238[0x24];
    u8 grapple_flag;
    u8 pad25D[0x11];
    u8 hit_part_id;
    u8 invuln_flags;
    u16 boss_flags;
    u8 pad272[8];
    s16 head_scale;
    u8 pad27C[0x1C];
    s32 saved_routine;
    u8 pad29C[0x1A];
    u16 g4_flags;
    u8 pad2B8[4];
    s8 heavy_hit_flag;
    u8 pad2BD[6];
    u8 jaw_cycle_cnt;
    Re2I8 jaw_state;
    u8 jaw_substate;
    Re2I16 jaw_speed;
    s16 jaw_target;
    s8 jaw_repeat_cnt;
    s8 jaw_decel_flag;
    u8 pad2CC[4];
    u8 jaw_bone_a;
    u8 jaw_bone_b;
} BirkinG4SubActor;
typedef void (*BirkinG4StateFn)(void *, s32, s32);
typedef void (*BirkinG4JawStateFn)(BirkinG4SubActor *, void *);

extern s32 k_gte_identity_mtx;
extern BirkinG4CollapseTbl k_birkin_g4_death_collapse_params;
extern u32 g_birkin_g4_death_shadow_color;
extern RE2_FPTR_CELL(BirkinG4StateFn) k_birkin_g4_attack_pl_hit_tbl;
extern RE2_FPTR_CELL(BirkinG4StateFn) k_birkin_g4_pl_dead_tbl;
extern RE2_FPTR_CELL(BirkinG4JawStateFn) k_birkin_g4_jaw_state_tbl;
extern s8 k_birkin_g4_jaw_pulse_curve[];
extern u16 k_birkin_g4_jaw_open_amp_tbl[];
extern s32 g_player_actor;
extern s32 k_birkin_g4_head_aim_weights[];
extern s32 g_birkin_g4_skin_joint_0;
extern s32 g_em_eyeball_tex_slot;
extern Pair16 k_birkin_g4_leap_probe_ofs_tbl[];
extern Re2GameStateHi g_game_state_hi;
extern Point2s k_birkin_g4_crate_jump_nodes[];
extern u8 g_birkin_g4_valid_jump_node_cnt;
extern u8 g_birkin_g4_valid_jump_node_ids[];
extern Point2s k_birkin_g4_evade_hop_nodes[];
extern u8 g_birkin_g4_nearest_evade_node;

extern void shadow_set_slot_color(void *, s32);
extern void morph_anim_eval_bones_only(BirkinG4SubActor *, BirkinG4Part *);
extern void sndmgr_queue_actor_sfx(s32, BirkinG4SubActor *);
extern void birkin_g4_ai_dispatch(BirkinG4SubActor *, s32, s32);
extern void birkin_g4_fx_flame_hit(BirkinG4SubActor *);
extern void birkin_g4_fx_acid_hit(BirkinG4SubActor *);
extern void birkin_g4_fx_grenade_hit(BirkinG4SubActor *);
extern void birkin_g4_fx_heavy_explosive_hit(BirkinG4SubActor *);
extern void birkin_g4_fx_rocket_hit(BirkinG4SubActor *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void ik_calc_head_yaw_offset(void *, s32, u16 *);
extern void *skin_alloc_joint_blend_bufs(void *, void *, void *, void *);
extern void skin_blend_joint_vertices(void *, void *, void *);
extern void skin_submit_scaled_part_dl(void *, void *);
extern void actor_scroll_part_tex_uv(BirkinG4Part *, s16, s16, s32);
extern void gte_apply_matrix_asm(MATRIX *, BirkinG4LeapVec3s *, VECTOR *);
extern s32 sca_check_actor_collision(VECTOR *, s32, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s16, s16, s32);
extern void actor_apply_grapple_offset(void *, void *, void *, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u32 actor_rand_u8(void);
extern void actor_turn_toward_yaw(void *, s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 gte_sqrt_u32(s32);
extern void morph_anim_eval_part_and_bones(void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern void sndmgr_play_footstep_sfx(s32, s32, void *);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern BirkinG4EyeUvState g_birkin_g4_eye_uv_states[];
extern u8 g_game_state[];
void birkin_g4_set_eye_target(u8 eye_idx, s32 target_x, s32 target_y);

void birkin_g4_death_collapse(BirkinG4SubActor *actor, s32 skel_data, s32 anim_data) {

    BirkinG4CollapseTbl tbl;
    SVECTOR sv0;
    SVECTOR sv1;
    MATRIX mat;
    BirkinG4Part *p;

    tbl = k_birkin_g4_death_collapse_params;

    actor->g4_flags |= G4_FLAG_DEATH_ACTIVE;
    switch (actor->routine.bytes.routine_2) {
    case BIRKIN_G4_DEATH_INIT:
        {
            s32 ang;
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[G4_PART_TORSO];
            ang = actor_atan2_xz(actor->root.pos.pos_x.s.lo, actor->root.pos.pos_z.s.lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo);
            sv0.vx = 0;
            sv0.vy = ang;
            sv0.vz = 0;
            gte_rot_matrix_yxz(&sv0, &mat);
            sv0.vx = G4_DEATH_BLOOD_OFS_X_HIGH;
            sv0.vy = -G4_DEATH_BLOOD_OFS_Y_HIGH;
            sv1.vx = actor->u1E0.move_speed.u * 4 + G4_DEATH_BLOOD_OFS_X2_HIGH;
            sv1.vy = 0;
            sv1.vz = 0;
            if ((actor->hit_part_id % 3) == 0) {
                sv0.vx = G4_DEATH_BLOOD_OFS_X_LOW;
                sv0.vy = G4_DEATH_BLOOD_OFS_Y_LOW;
                sv1.vx = actor->u1E0.move_speed.u * 2 + G4_DEATH_BLOOD_OFS_X_LOW;
                sv1.vy = G4_DEATH_BLOOD_OFS_Y2_LOW;
            }
            gte_apply_matrix_sv_asm(&mat, &sv0, &sv0);
            sv0.vx += p->world.pos.x.s.lo;
            sv0.vy += p->world.pos.y.s.lo;
            sv0.vz += p->world.pos.z.s.lo;
            gte_apply_matrix_sv_asm(&mat, &sv1, &sv1);
            sv1.vx += p->world.pos.x.s.lo;
            sv1.vy += p->world.pos.y.s.lo;
            sv1.vz += p->world.pos.z.s.lo;
            if (actor->routine.bytes.routine_1 != WPN_FLAMETHROWER && actor->routine.bytes.routine_1 != WPN_BOWGUN) {
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_BLOOD_BURST_BASE) | G4_ESP_BLOOD_ALT_BIT, (s16)ang, &k_gte_identity_mtx, &sv0);
                sv0.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G4_BLOOD_JITTER_OFS;
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_BLOOD_BURST_BASE, (s16)ang, &k_gte_identity_mtx, &sv0);
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_BLOOD_BURST_BASE, (s16)ang, &k_gte_identity_mtx, &sv1);
                sv0.vy -= (u8)(actor_rand_u8() & BIT_MASK_6) - G4_BLOOD_JITTER_OFS;
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_BLOOD_BURST_BASE, (s16)ang, &k_gte_identity_mtx, &sv1);
                if (actor->routine.bytes.routine_1 != WPN_KNIFE) {
                    sndmgr_queue_actor_sfx(G4_SFX_DEATH_ROAR, actor);
                }
            }
            if (actor->routine.bytes.routine_1 == WPN_MAGNUM || actor->routine.bytes.routine_1 == WPN_MAGNUM_CUSTOM) {
                actor->heavy_hit_flag = 1;
            }
            if (actor->hit_part_id < 3) {
                if (actor->routine.bytes.routine_1 == WPN_GRENADE_EXPL) {
                    birkin_g4_fx_grenade_hit(actor);
                }
                if (actor->routine.bytes.routine_1 == WPN_ROCKET_LAUNCHER) {
                    birkin_g4_fx_heavy_explosive_hit(actor);
                }
                if (actor->routine.bytes.routine_1 == WPN_GRENADE_FLAME) {
                    birkin_g4_fx_flame_hit(actor);
                }
                if (actor->routine.bytes.routine_1 == WPN_GRENADE_ACID) {
                    birkin_g4_fx_acid_hit(actor);
                }
            }
            if (actor->routine.bytes.routine_1 == WPN_SPARK_SHOT) {
                birkin_g4_fx_rocket_hit(actor);
            }
            if (actor->g4_flags & G4_FLAG_ABORT_DEATH) {
                actor->routine.s_word = actor->saved_routine;
                birkin_g4_ai_dispatch(actor, skel_data, anim_data);
                actor->g4_flags |= G4_FLAG_RESUMED_AI;
                return;
            }
            actor->anim.s_word = G4_ANIM_DEATH_COLLAPSE;
            actor->routine.bytes.routine_2 = BIRKIN_G4_DEATH_COLLAPSE_ANIM;
            actor->boss_flags |= G4_BOSS_FLAG_DEAD;
            actor->invuln_flags |= S8_SIGN_BIT;
            g_birkin_g4_death_shadow_color = G4_DEATH_SHADOW_COLOR_INIT;
            actor->g4_flags |= G4_FLAG_COLLAPSE_LOCKED;
            actor->grapple_flag |= 2;
            actor->be_flag |= BE_FLAG_VISIBLE;
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[0]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[9]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[5]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[6]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[7]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[1]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[2]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[3]; p->be_flag |= G4_PART_FLAG_SCALED; p->scale_x = FX_ONE; p->scale_y = FX_ONE; p->scale_z = FX_ONE;
        }
    case BIRKIN_G4_DEATH_COLLAPSE_ANIM:
        if ((u32)(actor->anim.bytes.routine_1 - G4_COLLAPSE_SPRAY_START_FRAME) < G4_COLLAPSE_SPRAY_LEN_U) {
            BirkinG4Part *p = RE2_PTR_GET(actor->parts, BirkinG4Part);
            sv1.vx = G4_TORSO_BLOOD_X_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv1.vy = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv1.vz = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_COLLAPSE_BASE_1), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p[G4_PART_TORSO].world.pos.rot, &sv1);
            sv1.vx = G4_TORSO_BLOOD_X_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv1.vy = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv1.vz = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_COLLAPSE_BASE_2), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p[G4_PART_TORSO].world.pos.rot, &sv1);
        }
        {
            u32 f = actor->anim.bytes.routine_1;
            if (f >= G4_COLLAPSE_DRIP_START_FRAME && !(f & 3)) {
                BirkinG4Part *p = RE2_PTR_GET(actor->parts, BirkinG4Part);
                sv1.vx = G4_TORSO_BLOOD_X_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vy = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vz = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_COLLAPSE_BASE_3), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p[G4_PART_TORSO].world.pos.rot, &sv1);
                sv1.vx = G4_TORSO_BLOOD_X_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vy = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vz = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_COLLAPSE_BASE_4), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p[G4_PART_TORSO].world.pos.rot, &sv1);
                f = actor->anim.bytes.routine_1;
            }
            if ((u32)(f - G4_COLLAPSE_HEAD_SPRAY_1_FRAME) < G4_COLLAPSE_HEAD_SPRAY_LEN_U || (u32)(f - G4_COLLAPSE_HEAD_SPRAY_2_FRAME) < G4_COLLAPSE_HEAD_SPRAY_LEN_U) {
            BirkinG4Part *p = RE2_PTR_GET(actor->parts, BirkinG4Part);
            sv1.vx = G4_HEAD_BLOOD_X_FAR;
            sv1.vy = G4_HEAD_BLOOD_Y_COLLAPSE - (actor_rand_u8() & BYTE_MASK);
            sv1.vz = G4_HEAD_BLOOD_Z_CENTER - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((((actor_rand_u8() & 1) + G4_ESP_HEAD_TYPE_BASE) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_BLOOD_BURST_BASE), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p[G4_PART_HEAD].world.pos.rot, &sv1);
        }
        }
        if (actor->anim.bytes.routine_1 >= G4_COLLAPSE_HEAD_SPRAY_1_FRAME && !(actor->anim.bytes.routine_1 & 3)) {
            BirkinG4Part *p = RE2_PTR_GET(actor->parts, BirkinG4Part);
            sv1.vx = G4_HEAD_BLOOD_X_NEAR;
            sv1.vy = G4_HEAD_BLOOD_Y_COLLAPSE - (actor_rand_u8() & BYTE_MASK);
            sv1.vz = G4_HEAD_BLOOD_Z_CENTER - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((((actor_rand_u8() & 1) + G4_ESP_HEAD_TYPE_BASE) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_COLLAPSE_BASE_3), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p[G4_PART_HEAD].world.pos.rot, &sv1);
        }
        if (actor->anim.bytes.routine_1 == G4_COLLAPSE_STAIN_FRAME) {
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[G4_PART_TORSO];
            p->be_flag |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
        }
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), G4_ANIM_STEP_NORMAL) != 0) {
            actor->routine.bytes.routine_2 = BIRKIN_G4_DEATH_MUTATE_MELT;
            actor->head_scale = FX_ONE;
            actor->shake_idx = 0;
            actor->shake_timer = (actor_rand_u8() & BIT_MASK_5) + G4_SHAKE_TIMER_MIN;
            actor->anim.s_word = G4_ANIM_DEATH_MELT;
            actor->target_yaw.s = 0;
        }
        if (actor->anim.bytes.routine_1 >= G4_COLLAPSE_MORPH_START_FRAME) {
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[G4_PART_TORSO];
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_e += 4;
            actor->head_scale -= 4;
            if (actor->head_scale < FX_HALF) {
                actor->head_scale = FX_HALF;
            }
            if (RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_e >= G4_MORPH_HALF_MAX_PLUS_ONE) {
                RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_e = FX_HALF;
            }
            morph_anim_eval_part_and_bones(actor, p);
            morph_anim_eval_bones_only(actor, p);
        }
        break;
    case BIRKIN_G4_DEATH_MUTATE_MELT:
        {
            g_birkin_g4_death_shadow_color += G4_SHADOW_RGB_INC;
            g_birkin_g4_death_shadow_color -= G4_SHADOW_ALPHA_DEC;
            if ((g_birkin_g4_death_shadow_color & G4_SHADOW_GREEN_MASK) > G4_SHADOW_GREEN_MAX_U) {
                g_birkin_g4_death_shadow_color = (g_birkin_g4_death_shadow_color & G4_SHADOW_KEEP_RB_MASK) | G4_SHADOW_GB_CLAMP;
            }
            if ((g_birkin_g4_death_shadow_color & G4_SHADOW_ALPHA_MASK) <= G4_SHADOW_ALPHA_MIN_U) {
                g_birkin_g4_death_shadow_color = (g_birkin_g4_death_shadow_color & G4_SHADOW_RGB_MASK) | G4_SHADOW_ALPHA_CLAMP;
            }
            shadow_set_slot_color(RE2_PTR(void, actor->shadow_slot), g_birkin_g4_death_shadow_color);
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[0];
            if (p->scale_x >= G4_MELT_PART_SCALE_MIN) {
                p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[9]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[5]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[6]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[7]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[1]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[2]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
                p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[3]; p->scale_x -= 8; p->scale_y -= 8; p->scale_z -= 8;
            }
            if (!(actor->target_yaw.s & 7)) {
                BirkinG4Part *p2 = RE2_PTR_GET(actor->parts, BirkinG4Part);
                sv1.vx = G4_TORSO_BLOOD_X_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vy = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vz = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_COLLAPSE_BASE_3), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p2[G4_PART_TORSO].world.pos.rot, &sv1);
                sv1.vx = G4_TORSO_BLOOD_X_INNER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vy = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                sv1.vz = G4_TORSO_BLOOD_YZ_CENTER - ((actor_rand_u8() & BYTE_MASK) * 2);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_COLLAPSE_BASE_3), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p2[G4_PART_TORSO].world.pos.rot, &sv1);
            }
            if (actor->target_yaw.s < G4_MELT_HEAD_DRIP_MAX_FRAME && !(actor->target_yaw.s & 3)) {
                BirkinG4Part *p2 = RE2_PTR_GET(actor->parts, BirkinG4Part);
                sv1.vx = G4_HEAD_BLOOD_X_NEAR;
                sv1.vy = G4_HEAD_BLOOD_Y_MELT - (actor_rand_u8() & BYTE_MASK);
                sv1.vz = G4_HEAD_BLOOD_Z_CENTER - (actor_rand_u8() & BYTE_MASK);
                esp_spawn_basic((((actor_rand_u8() & 1) + G4_ESP_HEAD_TYPE_BASE) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_COLLAPSE_BASE_3), (actor_rand_u8() & BYTE_MASK) * G4_ESP_ANGLE_SCALE, p2[G4_PART_HEAD].world.pos.rot, &sv1);
            }
            actor->target_yaw.s++;
            skelanim_step_euler_keyframe(actor, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), G4_ANIM_STEP_NORMAL);
            p = &RE2_PTR_GET(actor->parts, BirkinG4Part)[G4_PART_TORSO];
            RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_e += 2;
            if (actor->head_scale < FX_ONE) {
                actor->head_scale += G4_MELT_HEAD_SCALE_STEP;
            }
            if (actor->shake_timer == 0) {
                RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_e += tbl.a[actor->shake_idx] * 2;
                if (++actor->shake_idx >= 8) {
                    actor->shake_idx = 0;
                    actor->shake_timer = (actor_rand_u8() & BIT_MASK_5) + G4_SHAKE_TIMER_MIN;
                }
            } else {
                actor->shake_timer--;
            }
            if (RE2_PTR_GET(p->morph_weights, Re2MorphWork)->weight_e >= G4_MORPH_MELT_DONE_THRESH) {
                actor->routine.bytes.routine_2 = BIRKIN_G4_DEATH_DONE;
                actor->g4_flags |= G4_FLAG_MELT_DONE;
                birkin_g4_set_eye_target(0, 5, 0);
                birkin_g4_set_eye_target(1, 0, 4);
                birkin_g4_set_eye_target(2, 7, -7);
            }
            morph_anim_eval_part_and_bones(actor, p);
            morph_anim_eval_bones_only(actor, p);
        }
        break;
    case BIRKIN_G4_DEATH_DONE:
        actor->anim.bytes.routine_1 = 1;
        break;
    }
}

void birkin_g4_attack_dispatch(Re2Actor *actor, s32 skel_data, s32 anim_data) {
    RE2_FPTR_GET((&k_birkin_g4_attack_pl_hit_tbl)[actor->routine.bytes.routine_1], BirkinG4StateFn)(actor, skel_data, anim_data);
}

void birkin_g4_attack_noop(void) {

}

void birkin_g4_corpse_noop(void) {

}

void birkin_g4_player_hit_dispatch(Re2Actor *actor, s32 skel_data, s32 anim_data) {
    RE2_FPTR_GET((&k_birkin_g4_attack_pl_hit_tbl)[actor->routine.bytes.routine_1], BirkinG4StateFn)(actor, skel_data, anim_data);
}

void birkin_g4_player_hit_maul(BirkinG4SubActor *player, s32 skel_data, s32 anim_data) {

    BirkinG4MaulVec3s vec;

    switch (player->routine.bytes.routine_2) {
    case BIRKIN_G4_MAUL_HIT_INIT:
        player->anim.word = G4_ANIM_MAUL_GRAB;
        player->routine.bytes.routine_2 = BIRKIN_G4_MAUL_HIT_GRAB_ALIGN;
        ((Re2GameState *)g_game_state)->status_flg |= G4_GAME_FLAG_GRAPPLE_LOCK;
        player->grapple_flag = 1;
        player->invuln_flags |= S8_SIGN_BIT;
    case BIRKIN_G4_MAUL_HIT_GRAB_ALIGN:
        player->root.pos.pos_x.w += (player->target_x - player->root.pos.pos_x.w) >> 1;
        player->root.pos.pos_z.w += (player->target_z - player->root.pos.pos_z.w) >> 1;
        actor_turn_toward_yaw(player, player->target_yaw.s, G4_MAUL_GRAB_TURN_STEP);
        skelanim_step_euler_keyframe(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), G4_ANIM_STEP_NORMAL);
        if (player->anim.bytes.routine_1 == 8) {
            player->routine.bytes.routine_2 = BIRKIN_G4_MAUL_HIT_CHOMP;
            player->rot.axis.y.s = player->target_yaw.s;
            sndmgr_queue_sfx_3d(G4_SFX_MAUL_BITE, &player->root.pos.pos_x.w);
        }
        break;
    case BIRKIN_G4_MAUL_HIT_CHOMP:
        ((Re2GameState *)g_game_state)->pl_rot_y += ANGLE_180;
        actor_apply_grapple_offset(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), 0);
        ((Re2GameState *)g_game_state)->pl_rot_y -= ANGLE_180;
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), G4_ANIM_STEP_NORMAL)) {
            player->routine.bytes.routine_2 = BIRKIN_G4_MAUL_HIT_THROW_START;
        }
        break;
    case BIRKIN_G4_MAUL_HIT_THROW_START:
        player->anim.word = G4_ANIM_MAUL_THROW;
        player->routine.bytes.routine_2 = BIRKIN_G4_MAUL_HIT_THROW_SLIDE;
        player->rot.axis.y.s += G4_MAUL_THROW_YAW_OFS;
        player->be_flag &= ~BE_FLAG_DAMAGEABLE;
    case BIRKIN_G4_MAUL_HIT_THROW_SLIDE:
        if (player->anim.bytes.routine_1 < G4_DEAD_MAUL_BLOOD_MAX_FRAME) {
            u8 *p;
            vec.vx = G4_MAUL_BLOOD_OFS - ((actor_rand_u8() & BYTE_MASK) << 1);
            vec.vy = G4_MAUL_BLOOD_OFS - ((actor_rand_u8() & BYTE_MASK) << 1);
            vec.vz = G4_MAUL_BLOOD_OFS - ((actor_rand_u8() & BYTE_MASK) << 1);
            p = RE2_PTR_GET(player->parts, u8);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) << 1) + G4_ESP_COLLAPSE_BASE_4), player->rot.axis.y.s, p + G4_PART_WORLD_MTX_OFF, &vec);
        }
        actor_extract_anim_root_delta(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), 0);
        player->u1E0.move_speed.s += player->u1E0.move_speed.s >> 1;
        player->routine.bytes.routine_2 += skelanim_step_euler_keyframe(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), G4_ANIM_STEP_FAST);
        actor_apply_local_vel_xz(player, ANGLE_180);
        if (player->anim.bytes.routine_1 == 3) {
            sndmgr_queue_sfx_3d(G4_SFX_MAUL_THROW, &player->root.pos.pos_x.w);
        }
        if (*RE2_PTR_GET(player->anim_event_flags, u32) & G4_ANIM_EVT_FOOTSTEP) {
            sndmgr_play_footstep_sfx(2, 0, player);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, G4_RUMBLE_POWER_MAX, 0);
        }
        break;
    case BIRKIN_G4_MAUL_HIT_RECOVER_START:
        player->routine.bytes.routine_2 = BIRKIN_G4_MAUL_HIT_RECOVER_ANIM;
        player->anim.word = G4_ANIM_MAUL_RECOVER;
    case BIRKIN_G4_MAUL_HIT_RECOVER_ANIM:
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, player->alt_anim_table), RE2_PTR(void, player->alt_anim_data), G4_ANIM_STEP_RECOVER)) {
            player->routine.word = RE2_RTN_MOVE_0;
            player->grapple_flag = 0;
            player->invuln_flags &= BIT_MASK_7;
            ((Re2GameState *)g_game_state)->status_flg &= ~G4_GAME_FLAG_GRAPPLE_LOCK;
        }
        break;
    }
}

void birkin_g4_player_hit_unused_noop(void) {

}

void birkin_g4_player_dead_dispatch(Re2Actor *actor, s32 skel_data, s32 anim_data) {
    RE2_FPTR_GET((&k_birkin_g4_pl_dead_tbl)[actor->routine.bytes.routine_1], BirkinG4StateFn)(actor, skel_data, anim_data);
}

void birkin_g4_player_dead_slash(BirkinG4SubActor *player, s32 skel_data, s32 anim_data) {

    BirkinG4SlashVec3s sv;
    BirkinG4Part *p;

    switch (player->routine.bytes.routine_2) {
    case BIRKIN_G4_DEAD_SLASH_INIT:
        player->anim.s_word = G4_ANIM_DEAD_SLASH;
        player->routine.bytes.routine_2 = BIRKIN_G4_DEAD_SLASH_ANIM;
        ((Re2GameState *)g_game_state)->status_flg |= G4_GAME_FLAG_GRAPPLE_LOCK;
        player->grapple_flag = 1;
        player->invuln_flags |= S8_SIGN_BIT;
        if (player->routine.bytes.routine_1 == 0) {
            BirkinG4Part *p3;
            p = &RE2_PTR_GET(player->parts, BirkinG4Part)[8];
            sv.vx = p->local.pos.tx.s.lo;
            sv.vy = p->local.pos.ty.s.lo;
            sv.vz = p->local.pos.tz.s.lo;
            p = RE2_PTR_GET(player->parts, BirkinG4Part);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_A, player->rot.axis.y.s, p->world.mtx, &sv);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_B, player->rot.axis.y.s, p->world.mtx, &sv);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_B, (s16)(player->rot.axis.y.s + ANGLE_180), p->world.mtx, &sv);
            p->stain_rate = G4_STAIN_RATE_SLASH;
            p->stain_color = G4_STAIN_COLOR_SLASH;
            p->be_flag |= G4_PART_FLAG_STAINED;
            p3 = &RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, BirkinG4SubActor)->parts, BirkinG4Part)[G4_SLASH_PART_ATTACH_BASE - player->routine.bytes.routine_1 * 5];
            p = &RE2_PTR_GET(player->parts, BirkinG4Part)[8];
            p->be_flag |= G4_PART_FLAG_DETACHED;
            RE2_PTR_SET(p->parent_mtx, void, p3->world.mtx);
            RE2_PTR_SET(p->parent_part, void, p3);
            p->local.pos.tx.w = 0;
            p->local.pos.ty.w = G4_SLASH_PART_LOCAL_Y;
            p->local.pos.tz.w = G4_SLASH_PART_LOCAL_Z - player->routine.bytes.routine_1 * G4_SLASH_PART_LOCAL_Y;
        } else {
            BirkinG4Part *base = RE2_PTR_GET(player->parts, BirkinG4Part);
            void *p0 = base[1].world.mtx;
            sv.vx = 0;
            sv.vy = -G4_SLASH_PART_LOCAL_Z;
            sv.vz = 0;
            p = &base[1];
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_A, player->rot.axis.y.s, p0, &sv);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_B, player->rot.axis.y.s, p0, NULL);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_B, (s16)(player->rot.axis.y.s + ANGLE_180), p0, NULL);
            base[1].be_flag |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_SLASH;
            p->stain_color = G4_STAIN_COLOR_SLASH;
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_A, player->rot.axis.y.s, RE2_PTR_GET(player->parts, BirkinG4Part)[8].world.mtx, NULL);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_A, player->rot.axis.y.s, RE2_PTR_GET(player->parts, BirkinG4Part)[9].world.mtx, NULL);
            esp_spawn_basic(G4_ESP_SLASH_BLOOD_A, player->rot.axis.y.s, RE2_PTR_GET(player->parts, BirkinG4Part)[12].world.mtx, NULL);
        }
        pad_rumble_add_small(2, 0);
        pad_rumble_add_small(6, G4_RUMBLE_DELAY_1);
        pad_rumble_add_small(G4_RUMBLE_DELAY_1, G4_RUMBLE_DELAY_2);
        pad_rumble_add_small(6, G4_RUMBLE_DELAY_3);
        pad_rumble_add_large(G4_RUMBLE_DUR_SHORT, G4_RUMBLE_POWER_MAX, 0);
        pad_rumble_add_ramp(G4_RUMBLE_DUR_LONG, G4_RUMBLE_POWER_MAX, 0, G4_RUMBLE_DUR_SHORT);
        pad_rumble_add_small(3, G4_RUMBLE_DELAY_4);
        pad_rumble_add_large(8, G4_RUMBLE_POWER_MAX, G4_RUMBLE_DELAY_4);
        /* fallthrough */
    case BIRKIN_G4_DEAD_SLASH_ANIM:
        if (player->routine.bytes.routine_1 == 0) {
            if (player->anim.bytes.routine_1 < G4_DEAD_SLASH_BLEED_MAX_FRAME && (player->anim.bytes.routine_1 & 1)) {
                BirkinG4Part *base = RE2_PTR_GET(player->parts, BirkinG4Part);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 4) + G4_ESP_SLASH_DRIP_A), 0, base[8].world.mtx, NULL);
                sv.vx = 0;
                sv.vy = -G4_SLASH_PART_LOCAL_Y;
                sv.vz = 0;
                p = RE2_PTR_GET(player->parts, BirkinG4Part);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SLASH_DRIP_A), player->rot.axis.y.s, p->world.mtx, &sv);
            }
        } else {
            if (player->anim.bytes.routine_1 < G4_DEAD_SLASH_BLEED_MAX_FRAME && (player->anim.bytes.routine_1 & 1)) {
                BirkinG4Part *base = RE2_PTR_GET(player->parts, BirkinG4Part);
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G4_ESP_SLASH_DRIP_B), player->rot.axis.y.s, base[1].world.mtx, NULL);
            }
        }
        actor_extract_anim_root_delta(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), G4_ANIM_STEP_NORMAL) != 0) {
            player->routine.bytes.routine_2 = BIRKIN_G4_DEAD_SLASH_DONE;
        }
        actor_apply_local_vel_xz(player, 0);
        break;
    case BIRKIN_G4_DEAD_SLASH_DONE:
        break;
    }
}

void birkin_g4_player_dead_maul(BirkinG4SubActor *player, s32 skel_data, s32 anim_data) {

    BirkinG4DeadMaulVec3s sv;
    BirkinG4Part *p;

    switch (player->routine.bytes.routine_2) {
    case BIRKIN_G4_DEAD_MAUL_INIT:
        player->anim.s_word = G4_ANIM_MAUL_GRAB;
        player->routine.bytes.routine_2 = BIRKIN_G4_DEAD_MAUL_GRAB_ALIGN;
        ((Re2GameState *)g_game_state)->status_flg |= G4_GAME_FLAG_GRAPPLE_LOCK;
        player->grapple_flag = 1;
        player->invuln_flags |= S8_SIGN_BIT;
        sndmgr_queue_sfx_3d(G4_SFX_MAUL_BITE, &player->root.pos.pos_x.w);
        player->be_flag |= BE_FLAG_VISIBLE;
        pad_rumble_add_large(G4_RUMBLE_DUR_SHORT, G4_RUMBLE_POWER_MED, 5);
        /* fallthrough */
    case BIRKIN_G4_DEAD_MAUL_GRAB_ALIGN:
        player->root.pos.pos_x.w += (player->target_x - player->root.pos.pos_x.w) >> 1;
        player->root.pos.pos_z.w += (player->target_z - player->root.pos.pos_z.w) >> 1;
        actor_turn_toward_yaw(player, player->target_yaw.s, G4_MAUL_GRAB_TURN_STEP);
        skelanim_step_euler_keyframe(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), G4_ANIM_STEP_NORMAL);
        if (player->anim.bytes.routine_1 == 8) {
            player->routine.bytes.routine_2 = BIRKIN_G4_DEAD_MAUL_CHOMP;
            player->rot.axis.y.u = player->target_yaw.u;
            sndmgr_queue_sfx_3d(G4_SFX_MAUL_BITE, &player->root.pos.pos_x.w);
        }
        break;
    case BIRKIN_G4_DEAD_MAUL_CHOMP:
        ((Re2GameState *)g_game_state)->pl_rot_y += ANGLE_180;
        actor_apply_grapple_offset(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), 0);
        ((Re2GameState *)g_game_state)->pl_rot_y -= ANGLE_180;
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), G4_ANIM_STEP_NORMAL) != 0) {
            player->routine.bytes.routine_2 = BIRKIN_G4_DEAD_MAUL_THROW_START;
        }
        if (player->anim.bytes.routine_1 == G4_DEAD_MAUL_CRUSH_FRAME) {
            sndmgr_queue_sfx_3d(G4_SFX_MAUL_CRUSH, &player->root.pos.pos_x.w);
            p = &RE2_PTR_GET(player->parts, BirkinG4Part)[0];
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
            p->be_flag |= G4_PART_FLAG_STAINED;
            p = &RE2_PTR_GET(player->parts, BirkinG4Part)[1];
            p->be_flag |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
            p = &RE2_PTR_GET(player->parts, BirkinG4Part)[2];
            p->be_flag |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
            p = &RE2_PTR_GET(player->parts, BirkinG4Part)[5];
            p->be_flag |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
            p = &RE2_PTR_GET(player->parts, BirkinG4Part)[8];
            p->be_flag |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
            p = &RE2_PTR_GET(player->parts, BirkinG4Part)[9];
            p->be_flag |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
            p = &RE2_PTR_GET(player->parts, BirkinG4Part)[12];
            p->be_flag |= G4_PART_FLAG_STAINED;
            p->stain_rate = G4_STAIN_RATE_DEATH;
            p->stain_color = G4_STAIN_COLOR_DARK;
        }
        break;
    case BIRKIN_G4_DEAD_MAUL_THROW_START:
        player->anim.s_word = G4_ANIM_MAUL_THROW;
        player->routine.bytes.routine_2 = BIRKIN_G4_DEAD_MAUL_THROW_SLIDE;
        player->rot.axis.y.u += G4_DEAD_MAUL_THROW_YAW_OFS;
        player->be_flag &= ~BE_FLAG_DAMAGEABLE;
        /* fallthrough */
    case BIRKIN_G4_DEAD_MAUL_THROW_SLIDE:
        if (player->anim.bytes.routine_1 < G4_DEAD_MAUL_BLOOD_MAX_FRAME) {
            sv.vx = G4_MAUL_BLOOD_OFS - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vy = G4_MAUL_BLOOD_OFS - ((actor_rand_u8() & BYTE_MASK) * 2);
            sv.vz = G4_MAUL_BLOOD_OFS - ((actor_rand_u8() & BYTE_MASK) * 2);
            p = RE2_PTR_GET(player->parts, BirkinG4Part);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 2) + G4_ESP_COLLAPSE_BASE_4), player->rot.axis.y.s, p->world.mtx, &sv);
        }
        if (player->anim.bytes.routine_1 == 3) {
            sndmgr_queue_sfx_3d(G4_SFX_MAUL_THROW, &player->root.pos.pos_x.w);
        }
        if (*RE2_PTR_GET(player->anim_event_flags, u32) & G4_ANIM_EVT_FOOTSTEP) {
            sndmgr_play_footstep_sfx(2, 0, player);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, G4_RUMBLE_POWER_MAX, 0);
        }
        actor_extract_anim_root_delta(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), 0);
        skelanim_step_euler_keyframe(player, RE2_PTR(void, skel_data), RE2_PTR(void, anim_data), G4_ANIM_STEP_FAST);
        actor_apply_local_vel_xz(player, ANGLE_180);
        if (player->anim.bytes.routine_1 == G4_DEAD_MAUL_THROW_END_FRAME) {
            player->routine.bytes.routine_2 = BIRKIN_G4_DEAD_MAUL_SETTLE;
            player->anim.s_word = G4_ANIM_DEAD_MAUL_SETTLE;
            pad_rumble_add_small(5, 0);
            pad_rumble_add_large(5, G4_RUMBLE_POWER_MED, 0);
            pad_rumble_add_ramp(G4_RUMBLE_DUR_RAMP, G4_RUMBLE_POWER_MAX, 0, 5);
        }
        break;
    case BIRKIN_G4_DEAD_MAUL_SETTLE:
        player->routine.bytes.routine_2 += skelanim_step_euler_keyframe(player, RE2_PTR(void, player->alt_anim_table), RE2_PTR(void, player->alt_anim_data), G4_ANIM_STEP_SLOW);
        break;
    case BIRKIN_G4_DEAD_MAUL_DONE:
        break;
    }
}

s32 birkin_g4_calc_wall_kick_yaw(Re2Actor *actor, s16 wall_axis) {
    s32 a = (~wall_axis & 1) << 10;
    u32 h = actor->rot_y.u;
    s32 b = a;

    if ((RE2_PTR_ADDR(actor) << 1) & 1U) {
        a = 1;
        b = 2;
        actor->rot_z = h;
        actor->rot_pad = h;
        h = 3;
    }
    if ((RE2_PTR_ADDR(actor) << 2) & 1U) {
        return h;
    }
    a = a - h;
    a = a + ANGLE_90;
    a = a & ANGLE_MASK;
    a = (u32)a < G4_ANGLE_180_U;
    if (a) {
        return b;
    }
    return b | ANGLE_180;
}

void birkin_g4_get_right_claw_mtx(BirkinG4SubActor *actor, void *out_mtx) {

    BirkinG4Part *parts;
    MATRIX *root_mtx;

    root_mtx = &actor->root.root_mtx;
    gte_rot_matrix_yxz(actor->rot.rot_vec, root_mtx);
    parts = RE2_PTR_GET(actor->parts, BirkinG4Part);
    gte_comp_matrix_asm(root_mtx, &parts[0].local.mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[9].local.mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[10].local.mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[15].local.mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[16].local.mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[17].local.mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[18].local.mat, out_mtx);
}

void birkin_g4_get_left_claw_mtx(BirkinG4SubActor *actor, void *out_mtx) {

    BirkinG4Part *parts;
    MATRIX *root_mtx;

    root_mtx = &actor->root.root_mtx;
    gte_rot_matrix_yxz(actor->rot.rot_vec, root_mtx);
    parts = RE2_PTR_GET(actor->parts, BirkinG4Part);
    gte_comp_matrix_asm(root_mtx, &parts[0].local.mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[9].local.mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[10].local.mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[11].local.mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[12].local.mat, out_mtx);
    gte_comp_matrix_asm(out_mtx, &parts[13].local.mat, out_mtx);
}

void birkin_g4_align_claw_root(BirkinG4SubActor *actor, s32 calc_dist, s32 is_left) {

    MATRIX mat;
    BirkinG4Part *p;

    p = RE2_PTR_GET(actor->parts, BirkinG4Part);
    gte_rot_matrix_yxz(actor->rot.rot_vec, &actor->root.root_mtx);
    gte_comp_matrix_asm(&actor->root.root_mtx, &p[0].local.mat, &mat);
    gte_comp_matrix_asm(&mat, &p[9].local.mat, &mat);
    gte_comp_matrix_asm(&mat, &p[10].local.mat, &mat);
    if (is_left == 0) {
        p = &p[19];
        gte_comp_matrix_asm(&mat, &p[-4].local.mat, &mat);
    } else {
        p = &p[14];
    }
    gte_comp_matrix_asm(&mat, &p[-3].local.mat, &mat);
    gte_comp_matrix_asm(&mat, &p[-2].local.mat, &mat);
    gte_comp_matrix_asm(&mat, &p[-1].local.mat, &mat);
    gte_comp_matrix_asm(&mat, &p[0].local.mat, &mat);
    if (calc_dist == 0) {
        actor->root.root_mtx.t[0] -= (mat.t[0] - p->world.pos.x.w);
        actor->root.root_mtx.t[2] -= (mat.t[2] - p->world.pos.z.w);
    } else {
        s32 dx = mat.t[0] - p->world.pos.x.w;
        s32 dz = mat.t[2] - p->world.pos.z.w;
        actor->u1E0.move_speed.s = gte_sqrt_u32(dx * dx + dz * dz);
    }
}

void birkin_g4_jaw_dispatch(BirkinG4SubActor *actor, void *jaw_part) {

    if (actor->status_flags & 1) {
        RE2_FPTR_GET((&k_birkin_g4_jaw_state_tbl)[actor->jaw_state.u], BirkinG4JawStateFn)(actor, jaw_part);
        morph_anim_eval_part_and_bones(actor, jaw_part);
    }
}

void birkin_g4_jaw_idle_breathe(BirkinG4SubActor *actor, Re2PartsWork *jaw_part) {
    u8 substate;
    Re2MorphWork *weights_a;
    Re2MorphWork *weights_b;

    substate = actor->jaw_substate;
    switch (substate) {
    case BIRKIN_G4_JAW_IDLE_INIT:
        actor->jaw_cycle_cnt = 0U;
        actor->jaw_substate = 1U;
        actor->jaw_speed.s = G4_JAW_INIT_SPEED;

    case BIRKIN_G4_JAW_IDLE_PULSE_C:
        if (actor->jaw_cycle_cnt == G4_JAW_PHASE_MAX) {
            actor->jaw_substate = 2U;
        }
        weights_a = RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork);
        weights_a->weight_b >>= 1;
        weights_b = RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork);
        weights_b->weight_c >>= 1;
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight = (s16) (k_birkin_g4_jaw_pulse_curve[actor->jaw_cycle_cnt] * G4_JAW_CURVE_SCALE);
        break;
    case BIRKIN_G4_JAW_IDLE_PULSE_A:
        if (actor->jaw_cycle_cnt == G4_JAW_PHASE_MAX) {
            actor->jaw_substate = 3U;
        }
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_b = (s16) (k_birkin_g4_jaw_pulse_curve[actor->jaw_cycle_cnt] * G4_JAW_CURVE_SCALE);
        break;
    case BIRKIN_G4_JAW_IDLE_PULSE_B:
        if (actor->jaw_cycle_cnt == G4_JAW_PHASE_MAX) {
            actor->jaw_substate = 1U;
        }
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c = (s16) (k_birkin_g4_jaw_pulse_curve[actor->jaw_cycle_cnt] * G4_JAW_CURVE_SCALE);
        break;
    }
    actor->jaw_cycle_cnt = (u8) ((actor->jaw_cycle_cnt + 1) & BIT_MASK_6);
}

void birkin_g4_jaw_roar_chomp(BirkinG4SubActor *actor, Re2PartsWork *jaw_part) {

    s32 pad[2];

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_ROAR_INIT:
        actor->jaw_substate = BIRKIN_G4_JAW_ROAR_WIDEN;
        actor->jaw_speed.s = 0;
    case BIRKIN_G4_JAW_ROAR_WIDEN:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_b += actor->jaw_speed.s;
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c += actor->jaw_speed.s / 4;
        actor->jaw_speed.s += 4;
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight >>= 1;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c > FX_QUARTER) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c = FX_QUARTER;
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_b > G4_JAW_ROAR_WEIGHT_A_MAX) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_b = G4_JAW_ROAR_WEIGHT_A_MAX;
            actor->jaw_substate = BIRKIN_G4_JAW_ROAR_OPEN_FULL;
        }
        break;
    case BIRKIN_G4_JAW_ROAR_OPEN_FULL:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_b -= actor->jaw_speed.s;
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c += actor->jaw_speed.s;
        actor->jaw_speed.s += 8;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c > FX_ONE) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c = FX_ONE;
            actor->jaw_substate = BIRKIN_G4_JAW_ROAR_CHOMP_CLOSE;
            actor->jaw_speed.s = 0;
            actor->jaw_repeat_cnt = G4_JAW_ROAR_CHOMP_COUNT;
            {
                u32 a = actor_rand_u8();
                u32 b = actor_rand_u8();
                u32 c = actor_rand_u8();
                a &= BYTE_MASK; a <<= 1; a += FX_QUARTER;
                b &= BYTE_MASK; b += a;
                c &= BYTE_MASK; c += b;
                actor->jaw_target = c;
            }
        }
        break;
    case BIRKIN_G4_JAW_ROAR_CHOMP_CLOSE:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_b >>= 1;
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c -= actor->jaw_speed.s;
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight += actor->jaw_speed.s;
        actor->jaw_speed.s += G4_JAW_ROAR_CLOSE_ACCEL;
        if (actor->jaw_speed.s > G4_JAW_ROAR_CLOSE_MAX_SPD) {
            actor->jaw_speed.s = G4_JAW_ROAR_CLOSE_MAX_SPD;
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight > actor->jaw_target) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight = actor->jaw_target;
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c = FX_ONE - actor->jaw_target;
            actor->jaw_substate = BIRKIN_G4_JAW_ROAR_CHOMP_OPEN;
            actor->jaw_speed.s = 0;
            actor->jaw_target -= (actor_rand_u8() & BYTE_MASK) + G4_JAW_ROAR_TARGET_SUB;
            if (--actor->jaw_repeat_cnt == -1) {
                actor->jaw_substate = BIRKIN_G4_JAW_ROAR_RELAX;
            }
        }
        break;
    case BIRKIN_G4_JAW_ROAR_CHOMP_OPEN:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c += actor->jaw_speed.s;
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight -= actor->jaw_speed.s;
        actor->jaw_speed.s += 8;
        if (actor->jaw_speed.s > G4_JAW_ROAR_OPEN_MAX_SPD) {
            actor->jaw_speed.s = G4_JAW_ROAR_OPEN_MAX_SPD;
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight < actor->jaw_target) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c = FX_ONE - actor->jaw_target;
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight = actor->jaw_target;
            actor->jaw_substate = BIRKIN_G4_JAW_ROAR_CHOMP_CLOSE;
            actor->jaw_speed.s = 0;
            actor->jaw_target += (actor_rand_u8() & BYTE_MASK) + G4_JAW_ROAR_TARGET_ADD;
        }
        break;
    case BIRKIN_G4_JAW_ROAR_RELAX:
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c -= G4_JAW_ROAR_RELAX_STEP;
        RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight -= G4_JAW_ROAR_RELAX_STEP;
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight < 0) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight = 0;
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c < 0) {
            RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c = 0;
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->weight_c == 0 && RE2_PTR_GET(jaw_part->morph_weights, Re2MorphWork)->morph_weight == 0) {
            actor->jaw_state.s = 0;
            actor->jaw_substate = 0;
        }
        break;
    }
}

void birkin_g4_jaw_open_slow(BirkinG4SubActor *actor, Re2PartsWork *jaw_part) {

    s32 pad[2];
    s32 r;
    u8 idx;

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_SLOW_OPEN_INIT:
        actor->jaw_substate = BIRKIN_G4_JAW_SLOW_OPEN_MOVE;
        actor->jaw_speed.s = 0;
        r = actor_rand_u8();
        idx = (((r & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1) + 5;
        actor->jaw_bone_a = idx;
        actor->jaw_bone_b = G4_JAW_BONE_PAIR_SUM - idx;
        actor->jaw_target = k_birkin_g4_jaw_open_amp_tbl[actor_rand_u8() & BIT_MASK_5] + FX_HALF;
    case BIRKIN_G4_JAW_SLOW_OPEN_MOVE:
        RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight += actor->jaw_speed.s;
        actor->jaw_speed.s++;
        RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight += actor->jaw_speed.s / 3;
        if (RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight > FX_ONE - actor->jaw_target) {
            RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight = FX_ONE - actor->jaw_target;
        }
        RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[4].weight >>= 1;
        if (RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight > actor->jaw_target) {
            RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight = actor->jaw_target;
            actor->jaw_state.s = 6;
            actor->jaw_substate = 0;
        }
        break;
    }
}

void birkin_g4_jaw_snap_shut(BirkinG4SubActor *actor, Re2PartsWork *jaw_part) {
    s32 pad[2];

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_SNAP_INIT:
        actor->jaw_substate = BIRKIN_G4_JAW_SNAP_CLAMP;
        actor->jaw_speed.s = 8;
    case BIRKIN_G4_JAW_SNAP_CLAMP:
        RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight -= actor->jaw_speed.s;
        RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight -= actor->jaw_speed.s;
        if (RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight < 0) {
            RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight = 0;
        }
        actor->jaw_speed.s *= 2;
        RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[4].weight >>= 1;
        if (RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight < -G4_JAW_SNAP_MIN_WEIGHT) {
            RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight = -G4_JAW_SNAP_MIN_WEIGHT;
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight == -G4_JAW_SNAP_MIN_WEIGHT &&
            RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_b].weight == 0) {
            actor->jaw_substate = BIRKIN_G4_JAW_SNAP_REBOUND;
            actor->jaw_speed.s = 0;
        }
        break;
    case BIRKIN_G4_JAW_SNAP_REBOUND:
        RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight += actor->jaw_speed.s;
        actor->jaw_speed.s += 1;
        if (RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight > 0) {
            RE2_PTR_GET(jaw_part->morph_weights, BirkinG4JawWeight)[actor->jaw_bone_a].weight = 0;
            actor->jaw_substate = BIRKIN_G4_JAW_SNAP_DONE;
        }
        break;
    case BIRKIN_G4_JAW_SNAP_DONE:
        actor->jaw_state.s = 0;
        actor->jaw_substate = 0;
        break;
    }
}

void birkin_g4_jaw_open_fast(BirkinG4SubActor *actor, Re2PartsWork *jaw_part) {

    s32 pad[2];
    u8 r;
    u8 idx;

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_FAST_OPEN_INIT:
        actor->jaw_substate = BIRKIN_G4_JAW_FAST_OPEN_MOVE;
        actor->jaw_speed.s = 0;
        r = actor_rand_u8();
        idx = ((r >> (actor_rand_u8() & 3)) & 1) + 5;
        actor->jaw_bone_a = idx;
        actor->jaw_bone_b = G4_JAW_BONE_PAIR_SUM - idx;
        actor->jaw_target = k_birkin_g4_jaw_open_amp_tbl[actor_rand_u8() & BIT_MASK_5] + FX_HALF;
    case BIRKIN_G4_JAW_FAST_OPEN_MOVE:
        RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x += actor->jaw_speed.s;
        actor->jaw_speed.s += 8;
        RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x += actor->jaw_speed.s / 3;
        if (RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x > FX_ONE - actor->jaw_target) {
            RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x = FX_ONE - actor->jaw_target;
        }
        RE2_PTR_GET(jaw_part->morph_weights, Pair)[4].x >>= 1;
        if (RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x > actor->jaw_target) {
            RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x = actor->jaw_target;
            actor->jaw_state.s = 6;
            actor->jaw_substate = 0;
        }
        break;
    }
}

void birkin_g4_jaw_close(BirkinG4SubActor *actor, Re2PartsWork *jaw_part) {
    s32 pad[2];

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_CLOSE_INIT:
        actor->jaw_substate = BIRKIN_G4_JAW_CLOSE_MOVE;
        actor->jaw_speed.u = 0;
    case BIRKIN_G4_JAW_CLOSE_MOVE:
        RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x -= actor->jaw_speed.u;
        RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x -= actor->jaw_speed.u;
        if (RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x < 0) {
            RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x = 0;
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x < 0) {
            RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x = 0;
        }
        actor->jaw_speed.u += 2;
        RE2_PTR_GET(jaw_part->morph_weights, Pair)[4].x >>= 1;
        if (RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_a].x == 0 && RE2_PTR_GET(jaw_part->morph_weights, Pair)[actor->jaw_bone_b].x == 0) {
            actor->jaw_state.s = 0;
            actor->jaw_substate = 0;
        }
        break;
    }
}

void birkin_g4_jaw_gnash_loop(BirkinG4SubActor *actor, Re2PartsWork *jaw_part) {

    switch (actor->jaw_substate) {
    case BIRKIN_G4_JAW_GNASH_INIT:
        actor->jaw_cycle_cnt = 0;
        actor->jaw_substate = BIRKIN_G4_JAW_GNASH_SWING_POS;
        actor->jaw_speed.s = 0;
        actor->jaw_repeat_cnt = G4_JAW_GNASH_INIT_REPEAT;
        actor->jaw_target = ((actor_rand_u8() & BYTE_MASK) >> 1) + G4_JAW_GNASH_TARGET_INIT;
        actor->jaw_decel_flag = 0;
    case BIRKIN_G4_JAW_GNASH_SWING_POS:
        RE2_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[4].val >>= 1;
        RE2_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_a].val -= actor->jaw_speed.s;
        RE2_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_b].val += actor->jaw_speed.s;
        if (actor->jaw_decel_flag != 0) {
            actor->jaw_speed.s -= 8;
            if (actor->jaw_speed.s < 0) {
                actor->jaw_substate = BIRKIN_G4_JAW_GNASH_SWING_NEG;
                actor->jaw_speed.s = 0;
                {
                    s32 r = ((actor_rand_u8() & BYTE_MASK) >> 1) + G4_JAW_GNASH_TARGET_NEG;
                    s16 val = RE2_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_b].val;
                    actor->jaw_decel_flag = 0;
                    actor->jaw_target = val - r;
                }
                break;
            }
        } else {
            actor->jaw_speed.s += 4;
            if (actor->jaw_speed.s > G4_JAW_GNASH_MAX_SPD) {
                actor->jaw_speed.s = G4_JAW_GNASH_MAX_SPD;
            }
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_b].val > actor->jaw_target && actor->jaw_decel_flag == 0) {
            actor->jaw_decel_flag = 1;
        }
        break;
    case BIRKIN_G4_JAW_GNASH_SWING_NEG:
        RE2_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_a].val += actor->jaw_speed.s;
        RE2_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_b].val -= actor->jaw_speed.s;
        if (actor->jaw_decel_flag != 0) {
            actor->jaw_speed.s -= 4;
            if (actor->jaw_speed.s < 0) {
                actor->jaw_substate = BIRKIN_G4_JAW_GNASH_SWING_POS;
                actor->jaw_speed.s = 0;
                {
                    s32 r = ((actor_rand_u8() & BYTE_MASK) >> 1) + G4_JAW_GNASH_TARGET_POS;
                    s16 val = RE2_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_b].val;
                    actor->jaw_decel_flag = 0;
                    actor->jaw_target = val + r;
                }
                break;
            }
        } else {
            actor->jaw_speed.s += 2;
            if (actor->jaw_speed.s > G4_JAW_GNASH_MAX_SPD) {
                actor->jaw_speed.s = G4_JAW_GNASH_MAX_SPD;
            }
        }
        if (RE2_PTR_GET(jaw_part->morph_weights, BirkinG4GnashWeight)[actor->jaw_bone_b].val < actor->jaw_target && actor->jaw_decel_flag == 0) {
            actor->jaw_decel_flag = 1;
        }
        break;
    }
    actor->jaw_cycle_cnt = (actor->jaw_cycle_cnt + 1) & BIT_MASK_6;
}

void birkin_g4_update_head_aim(Re2Actor *actor) {

    BirkinG4HeadAimVec3s vec;
    u16 ang;
    s32 v;
    s32 i;
    s32 sum;
    BirkinG4Part *base;

    RE2_PTR_SET(actor->target_actor, void, &g_player_actor);
    ik_calc_head_yaw_offset(actor, actor->rot_y.s, &ang);
    v = ang & ANGLE_MASK;
    ang = v;
    if (v >= G4_HEAD_YAW_HALF_PLUS_ONE) {
        ang = v - ANGLE_MASK;
    }
    i = 0;
    sum = 0;
    if (actor->status_flags & 1) {
        s32 *p1 = k_birkin_g4_head_aim_weights;
        BirkinG4WeightElem *p0 = RE2_PTR_GET(RE2_PTR_GET(actor->parts, BirkinG4Part)[G4_PART_TORSO].morph_weights, BirkinG4WeightElem);
        do {
            sum += ((*p1 << 4) * p0[3].val) >> 16;
            p1++;
            i++;
            p0++;
        } while (i < 4);
        if (sum < -G4_HEAD_PITCH_MIN) {
            sum = -G4_HEAD_PITCH_MIN;
        }
        if (sum > 0) {
            sum = 0;
        }
    }
    base = RE2_PTR_GET(actor->parts, BirkinG4Part);
    i = (s32)RE2_PTR_ADDR(&base[G4_PART_HEAD]);
    vec.x = RE2_PTR(BirkinG4Part, i)->rot_x;
    vec.y = RE2_PTR(BirkinG4Part, i)->rot_y + ang;
    vec.z = RE2_PTR(BirkinG4Part, i)->rot_z + sum;
    gte_rot_matrix_yxz(&vec, base[G4_PART_HEAD].local.pos.mtx);
}

void birkin_g4_set_launch_vel(BirkinG4SubActor *actor, s16 yaw, void *local_vel) {

    BirkinG4LaunchVec3s sv;
    BirkinG4LaunchMtx mat;

    sv.vy = yaw;
    sv.vx = 0;
    sv.vz = 0;
    gte_rot_matrix_yxz(&sv, &mat);
    gte_apply_matrix_sv_asm(&mat, local_vel, actor->u1E0.vel);
}

s32 birkin_g4_init_morph(Re2Actor *actor, s32 buf_addr) {
    return RE2_PTR_ADDR(skin_alloc_joint_blend_bufs(actor, &RE2_PTR_GET(actor->parts, BirkinG4Part)[G4_PART_HEAD], &g_birkin_g4_skin_joint_0, RE2_PTR(void, buf_addr)));
}

void birkin_g4_step_morph(Re2Actor *actor) {
    BirkinG4Part *head_part;

    head_part = &RE2_PTR_GET(actor->parts, BirkinG4Part)[G4_PART_HEAD];
    skin_blend_joint_vertices(actor, head_part, &g_birkin_g4_skin_joint_0);
    skin_submit_scaled_part_dl(actor, head_part);
}

void birkin_g4_set_eye_target(u8 eye_idx, s32 target_x, s32 target_y) {

    BirkinG4EyeUvState *eye;

    eye = &g_birkin_g4_eye_uv_states[eye_idx];
    eye->target_x = target_x;
    eye->target_y = target_y;
}

void birkin_g4_update_eye_uv(Re2Actor *actor, u8 eye_idx) {

    BirkinG4EyeUvState *e = &g_birkin_g4_eye_uv_states[eye_idx];
    s16 old0 = e->accel_x;
    s16 old1 = e->accel_y;
    BirkinG4Part *part = &RE2_PTR_GET(actor->parts, BirkinG4Part)[e->part_idx];

    if (e->uv_x > e->target_x) {
        e->accel_x = -1;
    }
    if (e->uv_x < e->target_x) {
        e->accel_x = 1;
    }
    if (e->uv_y > e->target_y) {
        e->accel_y = -1;
    }
    if (e->uv_y < e->target_y) {
        e->accel_y = 1;
    }

    if (-e->accel_x == old0) {
        e->vel_x.w = (e->vel_x.w * 2) / 3;
    }
    if (-e->accel_y == old1) {
        e->vel_y.w = (e->vel_y.w * 2) / 3;
    }

    if (e->uv_x == e->target_x) {
        s32 v = e->vel_x.w;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            e->uv_x = e->target_x;
            e->accel_x = 0;
            e->vel_x.w = 0;
        }
    }
    if (e->uv_y == e->target_y) {
        s32 v = e->vel_y.w;
        if (v < 0) {
            v = -v;
        }
        if (v < 3) {
            e->uv_y = e->target_y;
            e->accel_y = 0;
            e->vel_y.w = 0;
        }
    }

    if (e->uv_x == e->target_x && (e->uv_x >= e->max_x || e->uv_x <= e->min_x)) {
        e->vel_x.w = 0;
        e->accel_x = 0;
    }
    if (e->uv_y == e->target_y && (e->uv_y >= e->max_y || e->uv_y <= e->min_y)) {
        e->vel_y.w = 0;
        e->accel_y = 0;
    }

    {
        s8 tmp0 = e->uv_x;
        old0 = tmp0;
        old1 = e->uv_y;
        e->vel_x.w += e->accel_x;
        e->uv_x = tmp0 + e->vel_x.b.lo;
        e->vel_y.w += e->accel_y;
        e->uv_y += e->vel_y.b.lo;
    }

    if (e->uv_x > e->max_x) {
        e->uv_x = e->max_x;
    }
    if (e->uv_x < e->min_x) {
        e->uv_x = e->min_x;
    }
    if (e->uv_y > e->max_y) {
        e->uv_y = e->max_y;
    }
    if (e->uv_y < e->min_y) {
        e->uv_y = e->min_y;
    }

    { s16 d0 = e->uv_x - old0; s16 d1 = e->uv_y - old1; actor_scroll_part_tex_uv(part, d1, d0, g_em_eyeball_tex_slot); }
}

s32 birkin_g4_calc_leap_target(Re2Actor *actor, BirkinG4LeapVec3s *out_pos, s16 offset_dist, u16 check_col) {

    BirkinG4LeapVec3s sv;
    MATRIX m;
    VECTOR v;
    s16 i;
    s32 dx, dz;

    sv.vy = actor_atan2_xz(((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, actor->pos_x.w, actor->pos_z.w);
    sv.vx = 0;
    sv.vz = 0;
    gte_rot_matrix_yxz(&sv, &m);
    sv.vx = offset_dist;
    sv.vy = 0;
    gte_apply_matrix_asm(&m, &sv, &v);
    v.vx += ((Re2GameState *)g_game_state)->player_pos_x.w;
    v.vz += ((Re2GameState *)g_game_state)->player_pos_z.w;
    if (check_col != 0) {
        if (sca_check_actor_collision(&v, G4_LEAP_COL_RADIUS, 1, G4_LEAP_COL_HEIGHT) != 0) {
            for (i = 0; i < 9; i++) {
                v.vx = ((Re2GameState *)g_game_state)->player_pos_x.w + k_birkin_g4_leap_probe_ofs_tbl[i].x;
                v.vz = ((Re2GameState *)g_game_state)->player_pos_z.w + k_birkin_g4_leap_probe_ofs_tbl[i].z;
                if (sca_check_actor_collision(&v, G4_LEAP_COL_RADIUS, 1, G4_LEAP_COL_HEIGHT) == 0) {
                    break;
                }
            }
        }
    }
    dx = v.vx - actor->pos_x.w;
    dz = v.vz - actor->pos_z.w;
    out_pos->vx = v.vx;
    out_pos->vz = v.vz;
    return gte_sqrt_u32(dx * dx + dz * dz);
}

void birkin_g4_update_jump_nodes(Re2Actor *actor) {

    u32 best;
    s32 r;
    s32 x;
    s32 side;
    u8 i;
    u8 base;
    u8 cnt;
    u16 flg;

    best = S32_MAX_VAL;
    r = actor_rand_u8();
    side = ((r & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1;
    x = actor->pos_x.w;
    if (x < -G4_ARENA_WEST_BOUND_X) {
        side = 0;
    }
    if (x >= -G4_ARENA_EAST_BOUND_X) {
        side = 1;
    }
    i = 0;
    base = (side & BYTE_MASK) * 4;
    cnt = 0;
    flg = actor->ai_flags;
    g_birkin_g4_valid_jump_node_cnt = 0;
    if (flg & G4_FLAG_ALT_JUMP_SIDE) {
        base = ((side & BYTE_MASK) ^ 1) * 4;
    }
    do {
        if (actor_calc_turn_step_xz(actor, k_birkin_g4_crate_jump_nodes[base + i].x, k_birkin_g4_crate_jump_nodes[base + i].z, G4_CRATE_JUMP_TURN_THRESH) == 0) {
            g_birkin_g4_valid_jump_node_cnt += 1;
            g_birkin_g4_valid_jump_node_ids[cnt] = base + i;
            cnt++;
        }
    } while (++i < 4);
    i = 0;
    base = side * 8;
    g_birkin_g4_nearest_evade_node = 0;
    do {
        s32 dx = g_game_state_hi.pl_pos_x - k_birkin_g4_evade_hop_nodes[base + i].x;
        s32 dz = g_game_state_hi.pl_pos_z - k_birkin_g4_evade_hop_nodes[base + i].z;
        u32 d = gte_sqrt_u32(dx * dx + dz * dz);
        if (d < best) {
            g_birkin_g4_nearest_evade_node = base + i;
            best = d;
        }
    } while (++i < 8);
}
