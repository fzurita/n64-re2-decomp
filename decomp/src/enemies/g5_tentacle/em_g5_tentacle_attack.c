/* enemies/g5_tentacle/em_g5_tentacle_attack.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Packed routine & player reaction state words */
#define G5_TENT_RTN_DORMANT_EXIT        RE2_BE4(0x01080000)
#define G5_PL_RTN_GRAPPLE_BASE          RE2_BE4(0x05000000)
#define G5_PL_RTN_SMASH_HIT             RE2_BE4(0x05030000)
#define G5_PL_RTN_SMASH_KNOCK           RE2_BE4(0x05040000)
/* Packed animation command words, blend flags, and animation IDs */
#define G5_ANIM_ID_SHIFT                24
#define G5_ANIM_FLAGS_BLEND             0x0300
#define G5_ANIM_FLAGS_LOOP_BLEND        RE2_BE4(0x0700)
#define G5_ANIM_FLAGS_SMOOTH_31         0x1F00
#define G5_ANIM_FLAGS_SMOOTH_63         0x3F00
#define G5_ANIM_FLAGS_SMOOTH_127        0x7F00
#define G5_ANIM_BRACE_SWING             RE2_BE4(0x02001F00)
#define G5_ANIM_DORMANT_POSE            RE2_BE4(0x0D000000)
#define G5_ANIM_LOW_SWEEP               RE2_BE4(0x16001F00)
#define G5_ANIM_ID_DEATH_THRASH_BASE    0x11
#define G5_ANIM_ID_DEATH_WRITHE_BASE    0x13
#define G5_ANIM_SHRIVEL_END_BLEND       0x40
#define G5_PL_ANIM_RECOVER              RE2_BE4(0x01000300)
#define G5_PL_ANIM_LAUNCH               RE2_BE4(0x02060300)
#define G5_PL_ANIM_DOWN                 RE2_BE4(0x03000300)
#define G5_PL_ANIM_SLAM_A               RE2_BE4(0x04070700)
#define G5_PL_ANIM_SLAM_B               RE2_BE4(0x05000700)
#define G5_PL_ANIM_STAND_UP             RE2_BE4(0x06000700)
/* Skeletal animation playback step speeds */
#define G5_SKEL_STEP_VERY_SLOW          0x0020
#define G5_SKEL_STEP_SLOW               0x0040
#define G5_SKEL_STEP_MED                0x0080
#define G5_SKEL_STEP_FAST               0x0100
#define G5_SKEL_STEP_PL_NORMAL          0x0200
#define G5_SKEL_STEP_PL_ONCE            0x0400
#define G5_SKEL_STEP_PL_REVERSE         0x10200

/* Part, actor, hitbox, and event flags */
#define G5_PART_FLAG_TIP_ACTIVE         0x0040
#define G5_PART_FLAG_DETACH             0x0400
#define G5_PART_FLAG_CHAIN_LINK         0x0800
#define G5_PART_FLAG_ANCHORED           0x2000
#define G5_PART_FLAG_HIDDEN             0x4000
#define G5_ACTOR_FLAG_SMASHING          0x100000
#define G5_PL_ROOM_HIT_BITS             0x12
#define G5_EVENT_FLAG_PL_HIT            0x40
#define G5_HIT_BITS_CLEAR_MASK          0xFFF9

/* Scale, rotation, and angle constants */
#define G5_SCALE_SHRIVEL_Z              0x0010
#define G5_SCALE_SHRIVEL_Y              0x0020
#define G5_SCALE_STEP_SLOW              0x0040
#define G5_SCALE_STEP_MED               0x0080
#define G5_SCALE_GROW_FAST              0x0100
#define G5_SCALE_SWING_MIN              0x0C01
#define G5_SCALE_SMASH_WINDUP           0x0DF5
#define G5_SCALE_FULL_OVER              0x1001
#define G5_ROT_RETRACT_STEP             0x0010
#define G5_ROT_SPEED_INIT               0x0040
#define G5_SMASH_TURN_SPEED             0x0010
#define G5_ANGLE_BACK_HALF_MIN          0x0801
#define G5_ANGLE_BACK_HALF_SPAN_U       0x07FFU
#define G5_PITCH_HALF_TURN_U            0x0801U

/* Arena geometry, reach, velocity, and damage constants */
#define G5_TIP_REACH_DIST               0x05DC
#define G5_ARENA_CEIL_Y                 0x1388
#define G5_ARENA_MIN_Z                  0x6978
#define G5_ARENA_MAX_Z                  0x4D57
#define G5_WALL_ANCHOR_SPAN             0x2000
#define G5_DEATH_FLOOR_MARGIN           0x0031
#define G5_PL_LAUNCH_PUSH_X             0x0064
#define G5_PL_SLAM_VEL                  0x0258
#define G5_PL_KNOCKBACK_VEL             0x0320
#define G5_DMG_SMASH_KNOCK              10
#define G5_DMG_TENTACLE_HIT             15

/* Timers, frame thresholds, SFX, VFX, rumble, and tint constants */
#define G5_EXTEND_ACCEL                 16
#define G5_ANCHOR_IMPACT_PUSH_STEP      10
#define G5_ANCHOR_RECOIL_STEP           10
#define G5_ANCHOR_PULL_DIP_END          20
#define G5_ANCHOR_SHAKE_START           16
#define G5_ANCHOR_RECOIL_SPAN_U         0x1DU
#define G5_ANCHOR_IMPACT_END            36
#define G5_ANCHOR_PULL_RETURN_START     160
#define G5_ANCHOR_SHAKE_SPAN_U          0xA4U
#define G5_ANCHOR_PULL_END              180
#define G5_IMPACT_SETTLE_TIME           60
#define G5_PULL_BEND_FRAMES             10
#define G5_BRACE_UNBEND_START           166
#define G5_BRACE_SHAKE_SPAN_U           0xA7U
#define G5_BRACE_PULL_END               180
#define G5_SWAY_IDLE_SHORT_TIME         30
#define G5_SWAY_IDLE_LONG_TIME          60
#define G5_SWAY_ANIM_FRAME_MOD          90
#define G5_WPULL_SHAKE_SPAN_U           0x4AU
#define G5_WPULL_UNBEND_START           81
#define G5_WPULL_PULL_END               90
#define G5_SMASH_DROP_START_FRAME       21
#define G5_SMASH_HIT_START_FRAME        26
#define G5_DEATH_THRASH_BASE_TIME       100
#define G5_DROP_ACCEL_THRESHOLD         60
#define G5_DROP_FAST_GRAVITY            30
#define G5_DEATH_WRITHE_TIME            150
#define G5_TIP_VIS_HOLD_TIME_U          150U
#define G5_PL_SLAM_DOWN_TIME            15
#define G5_PL_SLAM_STEP_SFX_FRAME_2     11
#define G5_ENEMY_SLOT_COUNT             32
#define G5_SFX_SWING_WHOOSH             15
#define G5_SFX3D_PL_WALL_THUD           0x02290001
#define G5_SFX3D_PL_HIT_BASE            0x04000001
#define G5_SFX3D_PL_LAUNCH              0x04010001
#define G5_SFX3D_PL_SLAM                0x04020001
#define G5_ESP_VARIANT_LARGE            0x10
#define G5_ESP_BLOOD_SPRAY_BASE         0x1FA0
#define G5_ESP_BLOOD_BURST_BASE         0x2770
#define G5_RUMBLE_SMASH_DUR             10
#define G5_RUMBLE_SHAKE_RAMP_DUR        25
#define G5_RUMBLE_SHAKE_POWER           130
#define G5_RUMBLE_HEAVY_POWER           250
#define G5_TINT_RGB_STEP                0x010101
#define G5_TINT_BLUE_MIN                0x20
#define G5_TINT_GREEN_STEP              0x0100
#define G5_TINT_GREEN_MASK              0xFF00
#define G5_TINT_RED_STEP                0x010000
#define G5_TINT_RED_MIN                 0x300000
#define G5_TINT_RED_MASK                0xFF0000
#define G5_TINT_NEUTRAL_RGB             0x808080
#define G5_RGBA_NEUTRAL                 0x808080FF

/* Raw actor/segment byte offsets for GTE matrix chain updates */
#define G5_ACTOR_OFS_ROOT_MTX           0x14
#define G5_ACTOR_OFS_ROT                0x64
#define G5_PART_STRIDE                  0x178
#define G5_PART_OFS_LOCAL_MTX(idx)      (0x08 + (idx) * G5_PART_STRIDE)
#define G5_PART_OFS_WORLD_MTX(idx)      (0x38 + (idx) * G5_PART_STRIDE)
#define G5_PART_OFS_ROT(idx)            (0x58 + (idx) * G5_PART_STRIDE)
#define G5_MESH_PRIM_OFFSET             0x1C

typedef enum G5TentacleAnchorStep {
    G5_TENT_ANCHOR_INIT        = 0,
    G5_TENT_ANCHOR_EXTEND_INIT = 1,
    G5_TENT_ANCHOR_EXTEND      = 2,
    G5_TENT_ANCHOR_IMPACT_INIT = 3,
    G5_TENT_ANCHOR_IMPACT      = 4,
    G5_TENT_ANCHOR_HOLD        = 5,
    G5_TENT_ANCHOR_PULL_SHAKE  = 6,
    G5_TENT_ANCHOR_PULL_DONE   = 7,
    G5_TENT_ANCHOR_RETRACT     = 8,
    G5_TENT_ANCHOR_DONE        = 9
} G5TentacleAnchorStep;

typedef enum G5TentacleBraceStep {
    G5_TENT_BRACE_INIT          = 0,
    G5_TENT_BRACE_GROW          = 1,
    G5_TENT_BRACE_EXTEND        = 2,
    G5_TENT_BRACE_SWING         = 3,
    G5_TENT_BRACE_IMPACT_INIT   = 4,
    G5_TENT_BRACE_IMPACT_SETTLE = 5,
    G5_TENT_BRACE_HOLD          = 6,
    G5_TENT_BRACE_PULL_SHAKE    = 7,
    G5_TENT_BRACE_RETRACT       = 9,
    G5_TENT_BRACE_DONE          = 10
} G5TentacleBraceStep;

typedef enum G5TentacleSwayStep {
    G5_TENT_SWAY_INIT       = 0,
    G5_TENT_SWAY_GROW_A     = 1,
    G5_TENT_SWAY_GROW_B     = 2,
    G5_TENT_SWAY_IDLE       = 3,
    G5_TENT_SWAY_FLICK_INIT = 4,
    G5_TENT_SWAY_FLICK      = 5
} G5TentacleSwayStep;

typedef enum G5TentacleWallPullStep {
    G5_TENT_WPULL_INIT          = 0,
    G5_TENT_WPULL_GROW          = 1,
    G5_TENT_WPULL_EXTEND        = 2,
    G5_TENT_WPULL_SWING         = 3,
    G5_TENT_WPULL_IMPACT_INIT   = 4,
    G5_TENT_WPULL_IMPACT_SETTLE = 5,
    G5_TENT_WPULL_ANCHOR_HOLD   = 6,
    G5_TENT_WPULL_PULL_SHAKE    = 7,
    G5_TENT_WPULL_PULL_STRETCH  = 8,
    G5_TENT_WPULL_RELEASE       = 9,
    G5_TENT_WPULL_RETRACT       = 10
} G5TentacleWallPullStep;

typedef enum G5TentacleSweepStep {
    G5_TENT_SWEEP_INIT         = 0,
    G5_TENT_SWEEP_GROW         = 1,
    G5_TENT_SWEEP_STRIKE       = 2,
    G5_TENT_SWEEP_RETRACT_INIT = 3,
    G5_TENT_SWEEP_RETRACT      = 4
} G5TentacleSweepStep;

typedef enum G5TentacleSmashStep {
    G5_TENT_SMASH_INIT         = 0,
    G5_TENT_SMASH_TRACK_GROW   = 1,
    G5_TENT_SMASH_WINDUP       = 2,
    G5_TENT_SMASH_STRIKE       = 3,
    G5_TENT_SMASH_RETRACT_INIT = 4,
    G5_TENT_SMASH_RETRACT      = 5
} G5TentacleSmashStep;

typedef enum G5TentacleDeathStep {
    G5_TENT_DEATH_INIT        = 0,
    G5_TENT_DEATH_GROW_A      = 1,
    G5_TENT_DEATH_GROW_B      = 2,
    G5_TENT_DEATH_THRASH      = 3,
    G5_TENT_DEATH_DROP_BOUNCE = 4,
    G5_TENT_DEATH_WRITHE      = 5,
    G5_TENT_DEATH_SHRIVEL     = 6,
    G5_TENT_DEATH_DONE        = 7
} G5TentacleDeathStep;

typedef enum G5TentacleDormantStep {
    G5_TENT_DORMANT_WAIT = 0,
    G5_TENT_DORMANT_WAKE = 1,
    G5_TENT_DORMANT_EXIT = 2
} G5TentacleDormantStep;

typedef enum G5PlKnockbackStep {
    G5_PL_KNOCKBACK_INIT    = 0,
    G5_PL_KNOCKBACK_SLIDE   = 1,
    G5_PL_KNOCKBACK_RECOVER = 2
} G5PlKnockbackStep;

typedef enum G5PlLaunchStep {
    G5_PL_LAUNCH_INIT     = 0,
    G5_PL_LAUNCH_FLY_ANIM = 1,
    G5_PL_LAUNCH_FLY_WAIT = 2,
    G5_PL_LAUNCH_LAND     = 3,
    G5_PL_LAUNCH_DOWN     = 4,
    G5_PL_LAUNCH_STAND_UP = 5
} G5PlLaunchStep;

typedef enum G5PlSlamStep {
    G5_PL_SLAM_INIT      = 0,
    G5_PL_SLAM_KNOCK     = 1,
    G5_PL_SLAM_DOWN_WAIT = 2,
    G5_PL_SLAM_RECOVER   = 3,
    G5_PL_SLAM_STAND_UP  = 4
} G5PlSlamStep;

typedef enum G5TentacleTipVisStep {
    G5_TENT_TIP_VIS_HIDDEN = 0,
    G5_TENT_TIP_VIS_SHOW   = 1,
    G5_TENT_TIP_VIS_HOLD   = 2,
    G5_TENT_TIP_VIS_HIDE   = 3
} G5TentacleTipVisStep;

typedef union {
    s32 w;
    struct {
        RE2_BE_PAIR(s16 hi, s16 lo);
    } s;
    struct {
        RE2_BE_PAIR(u16 hi, u16 lo);
    } u;
} G5Split32;

typedef struct {
    u8 b[4];
} G5AnchorAnimIdTable;

typedef struct {
    s16 sway_rot_x;
    s16 sway_rot_y;
    s16 sway_rot_z;
    u16 slam_rot_x;
    u16 slam_rot_y;
    u16 slam_rot_z;
} G5TentacleInitRotEntry;

typedef struct {
    s16 anim_id;
    u16 init_rot_z;
    s16 param_4;
} G5SmashParamEntry;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} G5Vec3s;

typedef struct {
    RE2_PTR_CELL(void) verts;
    s32 vert_cnt;
    RE2_PTR_CELL(void) prims;
    s16 flags;
    s16 vtx_count;
} G5MorphMeshData;

typedef struct {
    u32 count;
    RE2_PTR_CELL(G5MorphMeshData) mesh_data;
} G5MorphMeshTable;

typedef struct {
    u32 w[8];
} G5RawMatrix32;

typedef union {
    G5RawMatrix32 mtx;
    struct {
        G5Split32 x;
        G5Split32 y;
        G5Split32 z;
        s32 rest[5];
    } pos;
} G5ColCyl;

typedef struct G5TentacleActor {
    u32 flags;
    Re2RoutineState routine;
    u8 actor_id;
    u8 actor_type;
    u8 pad_0a[0x2];
    s8 slot_idx;
    u8 col_slot;
    u8 pad_0e[0x6];
    u16 m[3][3];
    u8 pad_26[0x2];
    G5Split32 pos_x;
    G5Split32 pos_y;
    G5Split32 pos_z;
    u16 init_pos_x;
    u16 init_pos_y;
    u16 init_pos_z;
    u8 pad_3a[0x2A];
    Re2I16 rot_x;
    Re2I16 rot_y;
    Re2I16 rot_z;
    u8 pad_6a[0x2];
    u32 tint_color;
    s32 model_hdr;
    u8 pad_74[0x50];
    s32 mesh_ptr;
    u8 pad_c8[0x4];
    s32 prim_ptr;
    u8 pad_d0[0xC];
    u32 rgba_color;
    u8 pad_e0[0x40];
    G5ColCyl col_cyl0;
    G5ColCyl col_cyl1;
    G5ColCyl col_cyl2;
    s32 col_cyl3_x;
    s32 col_cyl3_y;
    s32 col_cyl3_z;
    u8 pad_18c[0x14];
    u8 tex_page_base;
    u8 clut_base;
    u8 floor_idx;
    u8 pad_1a3;
    s32 anim_ptr_a;
    u8 pad_1a8[0x2];
    u16 attr_flags;
    u32 move_flags;
    u8 pad_1b0[0x8];
    G5RawMatrix32 aux_mtx;
    Re2SVec aux_vec;
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s8 vel_pad;
    u8 pad_1e7;
    Re2RoutineState anim;
    s8 anim_slot_id;
    u8 pad_1ed[0x3];
    s16 sight_flags;
    u8 pad_1f2[0x2];
    Re2I16 timer;
    Re2I16 rot_speed;
    u8 pad_1f8[0xE];
    Re2I8 phase_cnt;
    s8 hit_flag;
    u8 pad_208[0xA];
    u16 body_radius;
    u8 pad_214[0x4];
    s32 anim_ptr_b;
    s32 main_anim_a;
    s32 main_anim_b;
    s32 motion_ptr_a;
    s32 motion_ptr_b;
    s32 extra_anim_a;
    s32 extra_anim_b;
    RE2_PTR_CELL(Re2PartsWork) parts;
    u8 pad_238[0x20];
    s32 model_data_ptr;
    Re2I8 room_flags;
    u8 pad_25d;
    u16 ground_y;
    u8 pad_260[0x8];
    s16 ofs_y;
    u8 part_count;
    u8 tex_variant;
    s16 ofs_z;
    u8 pad_26e;
    Re2I8 invuln_timer;
    s16 trigger_flags;
    s16 ext_param_0;
    s16 ext_param_1;
    s16 ext_param_2;
    s16 scale_x_init;
    s16 scale_y_init;
    u8 pad_27c[0x4];
    s32 ext_work_0;
    s32 active_flg;
    u8 pad_288[0x18];
    s32 user_ptr_0;
    s32 user_ptr_1;
    u8 pad_2a8[0xC];
    u8 tentacle_idx;
    Re2I8 active_flag;
    s16 anchor_x;
    Re2I16 saved_scale;
    u8 pad_2ba[0x2];
    u16 hit_bits;
    Re2I8 shake_timer;
    Re2I8 shake_dir;
    u16 tip_vis_timer;
    u8 pad_2c2[0x2];
    u8 tentacle_mask;
    u8 pad_2c5[0x3B];
} G5TentacleActor;

extern G5AnchorAnimIdTable k_g5_tentacle_anchor_anim_ids;
extern s32 g_player_actor;
extern s32 g_player_state_word;
extern Re2SVec k_g5_tentacle_wall_pull_rot_tbl[];
extern u16 k_g5_tentacle_lash_pitch_tbl[];
extern G5SmashParamEntry k_g5_tentacle_smash_param_tbl[];
typedef void (*k_g5_tentacle_damage_react_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_g5_tentacle_damage_react_tbl_PcFn) k_g5_tentacle_damage_react_tbl[][9];
typedef void (*G5TentacleStateFn)();
typedef void (*G5TentacleState3Fn)(void *, s32, s32);
typedef void (*G5TentacleState4Fn)(void *, s32, s32, s32);

extern RE2_FPTR_CELL(G5TentacleState3Fn) k_g5_tentacle_pl_dead_tbl[];
extern s32 g_g5_tentacle_skin_joint_0;
extern s32 g_g5_tentacle_skin_joint_1;
extern s32 g_g5_tentacle_skin_joint_2;
extern Re2GfxCameraState g_gfx_camera_state;
extern u16 k_gte_identity_rot3x3[3][3];

extern u32 actor_rand_u8(void);
extern s32 actor_same_facing_hemi(void *, void *);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern u32 camutil_bswap32(s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
extern void actor_apply_local_vel_xz(G5TentacleActor *, s32);
extern void sndmgr_play_footstep_sfx(s32, s32, G5TentacleActor *);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern void *skin_alloc_joint_blend_bufs(void *, void *, void *, void *);
extern void skin_blend_joint_vertices(void *, void *, void *);
extern void skin_submit_scaled_part_dl(void *, void *);
extern void *mdlutil_clone_model_instance(G5TentacleActor *, G5TentacleActor *, void *);
extern G5TentacleActor *skelanim_assign_part_buffer(G5TentacleActor *, void *);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
void g5_tentacle_update_chain_mtx(void *actor, void *parts);
void g5_tentacle_update_part_rot(void *actor, void *parts);

extern RE2_FPTR_CELL(G5TentacleStateFn) k_g5_tentacle_death_hit_tbl[];
extern u8 g_game_state[];
extern G5TentacleInitRotEntry k_g5_tentacle_slam_rot_tbl[];
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern s32 col_actor_vs_actor(void *, void *);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void gte_rot_matrix_yxz(void *, void *);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void g5_tentacle_anchor_thrust(G5TentacleActor *actor, s32 anim_a, s32 anim_b) {

    s32 pad[2];
    G5AnchorAnimIdTable tbl = k_g5_tentacle_anchor_anim_ids;
    Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);

    switch (actor->routine.bytes.routine_2) {
    case G5_TENT_ANCHOR_INIT:
        actor->anim.word = RE2_BE4(tbl.b[actor->tentacle_idx] << G5_ANIM_ID_SHIFT);
        p->flags |= BE_FLAG_ALIVE;
        if (actor->tentacle_idx == 1) {
            p->flags |= G5_PART_FLAG_HIDDEN;
            actor->active_flag.u = 2;
        }
        actor->rot_x.s = 0;
        actor->rot_y.s = 0;
        actor->rot_z.s = 0;
        p->scale_x = 0;
        break;
    case G5_TENT_ANCHOR_EXTEND_INIT:
        actor->routine.bytes.routine_2 = 2;
        actor->active_flag.u = 1;
        sndmgr_queue_actor_sfx(0, actor);
    case G5_TENT_ANCHOR_EXTEND:
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_FAST);
        p->scale_x += G5_SCALE_GROW_FAST;
        if (p->scale_x > FX_ONE) {
            p->scale_x = FX_ONE;
        }
        break;
    case G5_TENT_ANCHOR_IMPACT_INIT:
        actor->anim.word = G5_ANIM_FLAGS_LOOP_BLEND;
        actor->timer.s = 0;
        actor->routine.bytes.routine_2 = 4;
        sndmgr_queue_actor_sfx(2, actor);
        actor->shake_timer.u = 7;
    case G5_TENT_ANCHOR_IMPACT:
        if (actor->timer.s < 5) {
            actor->pos_x.w -= actor->timer.s * G5_ANCHOR_IMPACT_PUSH_STEP;
        }
        if ((u16)(actor->timer.s - 6) < G5_ANCHOR_RECOIL_SPAN_U) {
            actor->pos_x.w += G5_ANCHOR_RECOIL_STEP;
        }
        if (actor->timer.s == G5_ANCHOR_IMPACT_END) {
            actor->routine.bytes.routine_2 = 5;
        }
        actor->timer.s++;
        break;
    case G5_TENT_ANCHOR_HOLD:
        actor->timer.s = 0;
        break;
    case G5_TENT_ANCHOR_PULL_SHAKE:
        if (actor->timer.s < G5_ANCHOR_PULL_DIP_END) {
            actor->pos_x.w -= actor->timer.s;
        }
        if ((u16)(actor->timer.s - G5_ANCHOR_SHAKE_START) < G5_ANCHOR_SHAKE_SPAN_U) {
            actor->pos_x.w += (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer.s & 1) << 1));
            actor->pos_y.w += (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer.s & 1) << 1));
            actor->pos_z.w += (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer.s & 1) << 1));
        }
        if (actor->timer.s > G5_ANCHOR_PULL_RETURN_START) {
            actor->pos_x.w += 5;
        }
        if (actor->timer.s == G5_ANCHOR_PULL_END) {
            actor->routine.bytes.routine_2 = 7;
        }
        actor->timer.s++;
        break;
    case G5_TENT_ANCHOR_PULL_DONE:
        break;
    case G5_TENT_ANCHOR_RETRACT:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_PL_NORMAL);
        p->scale_x -= G5_SCALE_STEP_SLOW;
        if (actor->tentacle_idx >= 2) {
            actor->rot_y.s += G5_ROT_RETRACT_STEP;
        } else {
            actor->rot_y.s -= G5_ROT_RETRACT_STEP;
        }
        if (p->scale_x < FX_HALF) {
            p->scale_x = 0;
            actor->routine.bytes.routine_2 = 9;
            sndmgr_queue_actor_sfx(0, actor);
        }
        break;
    case G5_TENT_ANCHOR_DONE:
        break;
    }
}

void g5_tentacle_brace_think_noop(void) {

}

void g5_tentacle_brace_slam(Re2Actor *actor, s32 anim_a, s32 anim_b) {

    Re2SVec sv;
    Re2PartsWork *parts;

    parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
    switch (actor->routine.bytes.routine_2) {
    case G5_TENT_BRACE_INIT:
        actor->anim_state.s_word = 0;
        actor->rot_x = ((G5TentacleInitRotEntry *)k_g5_tentacle_slam_rot_tbl)[actor->target_partner].slam_rot_x;
        actor->rot_y.u = ((G5TentacleInitRotEntry *)k_g5_tentacle_slam_rot_tbl)[actor->target_partner].slam_rot_y;
        actor->rot_z = ((G5TentacleInitRotEntry *)k_g5_tentacle_slam_rot_tbl)[actor->target_partner].slam_rot_z;
        actor->turn_step = G5_ROT_SPEED_INIT;
        actor->action_timer = 2;
        actor->swing_mode = 0;
        actor->timer = 0;
        actor->routine.bytes.routine_2 = 1;
        parts->scale_x = 0;
        parts->flags |= BE_FLAG_ALIVE;
        actor->active_flg = 4;
        sndmgr_queue_actor_sfx(0, actor);
    case G5_TENT_BRACE_GROW:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        parts->scale_x += actor->timer;
        actor->timer += 8;
        if (parts->scale_x >= G5_SCALE_SWING_MIN) {
            actor->routine.bytes.routine_2 = 2;
            actor->anim_state.s_word = G5_ANIM_BRACE_SWING;
        }
        actor->rot_z -= actor->turn_step;
        actor->turn_step -= 4;
        break;
    case G5_TENT_BRACE_EXTEND:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_MED);
        parts->scale_x += actor->timer;
        actor->timer += G5_EXTEND_ACCEL;
        if (parts->scale_x >= G5_SCALE_FULL_OVER) {
            parts->scale_x = FX_ONE;
            actor->routine.bytes.routine_2 = 3;
            sndmgr_queue_actor_sfx(G5_SFX_SWING_WHOOSH, actor);
        }
    case G5_TENT_BRACE_SWING:
        actor->rot_z -= actor->turn_step;
        if (actor->routine.bytes.routine_2 == 3) {
            actor->turn_step -= 4;
        }
        g5_tentacle_update_chain_mtx(actor, RE2_PTR_GET(actor->parts, Re2PartsWork));
        parts = &RE2_PTR_GET(actor->parts, Re2PartsWork)[3];
        sv.vx = G5_TIP_REACH_DIST;
        sv.vy = 0;
        sv.vz = 0;
        gte_apply_matrix_sv_asm(parts->world_mtx, &sv, &sv);
        sv.vy += ((G5Split32 *)&parts->world_y)->s.lo;
        sv.vz += ((G5Split32 *)&parts->world_z)->s.lo;
        if (sv.vy > 0 && actor->swing_mode == 0) {
            actor->routine.bytes.routine_2 = 4;
        }
        if (sv.vy < -G5_ARENA_CEIL_Y && actor->swing_mode == 0) {
            actor->routine.bytes.routine_2 = 4;
        }
        if (sv.vz < -G5_ARENA_MIN_Z && actor->swing_mode == 0) {
            actor->routine.bytes.routine_2 = 4;
        }
        if (sv.vz >= -G5_ARENA_MAX_Z && actor->swing_mode == 0) {
            actor->routine.bytes.routine_2 = 4;
        }
        break;
    case G5_TENT_BRACE_IMPACT_INIT:
        actor->turn_step = G5_ROT_SPEED_INIT;
        actor->timer = G5_IMPACT_SETTLE_TIME;
        actor->routine.bytes.routine_2 = 5;
        actor->swing_mode = 1;
        actor->action_timer = 1;
        sndmgr_queue_actor_sfx(2, actor);
        actor->spider_ai_state = 7;
    case G5_TENT_BRACE_IMPACT_SETTLE:
        if (--actor->timer == -1) {
            actor->routine.bytes.routine_2 = 6;
            actor->anim_state.s_word = RE2_BE4(G5_ANIM_FLAGS_SMOOTH_63);
            actor->timer = 8;
            actor->ai_flags = ((G5Split32 *)&parts[3].world_x)->u.lo - ((G5Split32 *)&parts[0].world_x)->u.lo;
            actor->ai_flags_2b8 = parts[0].scale_x;
            actor->tactic_state = ((G5Split32 *)&parts[0].world_x)->u.lo;
        }
        parts[0].rot_z += actor->turn_step;
        parts[1].rot_z -= actor->turn_step;
        parts[2].rot_z -= actor->turn_step;
        parts[3].rot_z -= actor->turn_step >> 1;
        actor->turn_step -= actor->swing_mode * 2;
        if (actor->turn_step == 0) {
            actor->timer = 0;
        }
        g5_tentacle_update_part_rot(actor, RE2_PTR_GET(actor->parts, Re2PartsWork));
        parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
        if ((u32)(((actor->rot_z + parts[0].rot_z + parts[1].rot_z + parts[2].rot_z + parts[3].rot_z) & ANGLE_MASK) - G5_ANGLE_BACK_HALF_MIN) < G5_ANGLE_BACK_HALF_SPAN_U) {
            parts[0].rot_z -= actor->turn_step;
            parts[1].rot_z += actor->turn_step;
            parts[2].rot_z += actor->turn_step;
            parts[3].rot_z += actor->turn_step >> 1;
            g5_tentacle_update_part_rot(actor, RE2_PTR_GET(actor->parts, Re2PartsWork));
            actor->turn_step = 0;
            actor->swing_mode = 0;
        }
        break;
    case G5_TENT_BRACE_HOLD:
        actor->timer = 0;
        break;
    case G5_TENT_BRACE_PULL_SHAKE:
        if (actor->timer < G5_PULL_BEND_FRAMES) {
            parts[0].rot_z -= actor->timer * 2;
            parts[1].rot_z += actor->timer * 2;
            parts[2].rot_z += actor->timer * 2;
            parts[3].rot_z += actor->timer;
            g5_tentacle_update_part_rot(actor, RE2_PTR_GET(actor->parts, Re2PartsWork));
        }
        if ((u32)((u16)actor->timer - 8) < G5_BRACE_SHAKE_SPAN_U) {
            actor->pos_x.w += (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer & 1) * 2));
            actor->pos_y.w += (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer & 1) * 2));
            actor->pos_z.w += (actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer & 1) * 2));
        }
        if (actor->timer >= G5_BRACE_UNBEND_START) {
            parts[0].rot_z += 4;
            parts[1].rot_z -= 4;
            parts[2].rot_z -= 4;
            parts[3].rot_z -= 2;
            g5_tentacle_update_part_rot(actor, RE2_PTR_GET(actor->parts, Re2PartsWork));
        }
        if (actor->timer == G5_BRACE_PULL_END) {
            actor->routine.bytes.routine_2 = 8;
        }
        actor->timer++;
        break;
    case G5_TENT_BRACE_RETRACT:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        parts->scale_x -= actor->timer;
        actor->timer += 4;
        actor->rot_z += 8;
        if (parts->scale_x < 0) {
            parts->scale_x = 0;
            actor->routine.bytes.routine_2 = G5_TENT_BRACE_DONE;
            sndmgr_queue_actor_sfx(0, actor);
        }
        break;
    }
}

void g5_tentacle_sway_think_noop(void) {

}

void g5_tentacle_sway_flick(Re2Actor *actor, s32 anim_a, s32 anim_b) {

    Re2PartsWork *p;
    u8 r1;
    u8 r2;

    p = RE2_PTR_GET(actor->parts, Re2PartsWork);
    switch (actor->routine.bytes.routine_2) {
        case G5_TENT_SWAY_INIT:
            p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            actor->anim_state.word = 0;
            actor->routine.bytes.routine_2 = 1;
            p->flags |= BE_FLAG_ALIVE;
            actor->rot_x = ((G5TentacleInitRotEntry *)k_g5_tentacle_slam_rot_tbl)[actor->target_partner].sway_rot_x;
            actor->rot_y.s = ((G5TentacleInitRotEntry *)k_g5_tentacle_slam_rot_tbl)[actor->target_partner].sway_rot_y;
            actor->rot_z = ((G5TentacleInitRotEntry *)k_g5_tentacle_slam_rot_tbl)[actor->target_partner].sway_rot_z;
            actor->action_timer = 0;
            sndmgr_queue_actor_sfx(0, actor);
        case G5_TENT_SWAY_GROW_A:
            skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
            p->scale_x += G5_SCALE_STEP_SLOW;
            if (p->scale_x > FX_HALF) {
                actor->routine.bytes.routine_2 = 2;
                actor->anim_state.word = RE2_BE4((((u8)(actor->target_partner % 3) + 9) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_31);
            }
            break;
        case G5_TENT_SWAY_GROW_B:
            skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_MED);
            p->scale_x += G5_SCALE_STEP_SLOW;
            if (p->scale_x > FX_ONE) {
                p->scale_x = FX_ONE;
                actor->routine.bytes.routine_2 = 3;
                actor->timer = (actor_rand_u8() & BIT_MASK_4) + G5_SWAY_IDLE_SHORT_TIME;
            }
            break;
        case G5_TENT_SWAY_IDLE:
            skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
            actor->timer--;
            if (actor->timer == -1) {
                r1 = actor_rand_u8();
                r2 = actor_rand_u8();
                actor->anim_state.word = RE2_BE4((((u8)(r1 % 3) + 9) << G5_ANIM_ID_SHIFT) + ((u8)(r2 % G5_SWAY_ANIM_FRAME_MOD) << 16) + G5_ANIM_FLAGS_SMOOTH_63);
                actor->timer = (actor_rand_u8() & BIT_MASK_4) + G5_SWAY_IDLE_LONG_TIME;
            }
            break;
        case G5_TENT_SWAY_FLICK_INIT:
            actor->routine.bytes.routine_2 = 5;
            actor->anim_state.word = RE2_BE4((((actor_rand_u8() & 1) + 7) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_31);
        case G5_TENT_SWAY_FLICK:
            if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_MED) != 0) {
                actor->routine.bytes.routine_2 = 3;
                actor->anim_state.word = RE2_BE4((((u8)((u8)actor_rand_u8() % 3) + 9) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_63);
                actor->timer = (actor_rand_u8() & BIT_MASK_4) + G5_SWAY_IDLE_SHORT_TIME;
            }
            break;
    }
}

void g5_tentacle_wall_pull_think_noop(void) {

}

void g5_tentacle_wall_pull(G5TentacleActor *actor, s32 anim_a, s32 anim_b) {

    Re2SVec tip_pos;
    Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
    s32 val;

    switch (actor->routine.bytes.routine_2) {
    case G5_TENT_WPULL_INIT: {
        s32 r;
        actor->anim.s_word = 0;
        r = (actor_rand_u8() & 3) * 4;
        actor->rot_x.u = k_g5_tentacle_wall_pull_rot_tbl[actor->tentacle_idx + r].vx;
        actor->rot_y.u = k_g5_tentacle_wall_pull_rot_tbl[actor->tentacle_idx + r].vy;
        actor->rot_z.u = k_g5_tentacle_wall_pull_rot_tbl[actor->tentacle_idx + r].vz;
        actor->rot_speed.u = G5_ROT_SPEED_INIT;
        actor->phase_cnt.s = 0;
        actor->timer.u = 0;
        actor->active_flag.s = 0;
        actor->routine.bytes.routine_2 = 1;
        p->scale_x = 0;
        p->flags |= BE_FLAG_ALIVE;
        sndmgr_queue_actor_sfx(0, actor);
        RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, G5TentacleActor)->tentacle_mask &= ~(1 << (actor->tentacle_idx + 4));
    }
    case G5_TENT_WPULL_GROW:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        p->scale_x += actor->timer.u;
        actor->timer.u += 8;
        if (p->scale_x >= G5_SCALE_SWING_MIN) {
            actor->routine.bytes.routine_2 = 2;
            actor->anim.s_word = G5_ANIM_BRACE_SWING;
        }
        actor->rot_z.u -= actor->rot_speed.u;
        actor->rot_speed.u -= 4;
        break;
    case G5_TENT_WPULL_EXTEND:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_MED);
        p->scale_x += actor->timer.u;
        actor->timer.u += G5_EXTEND_ACCEL;
        if (p->scale_x >= G5_SCALE_FULL_OVER) {
            p->scale_x = FX_ONE;
            actor->routine.bytes.routine_2 = 3;
            sndmgr_queue_actor_sfx(G5_SFX_SWING_WHOOSH, actor);
        }
    case G5_TENT_WPULL_SWING:
        actor->rot_z.u -= actor->rot_speed.u;
        if (actor->routine.bytes.routine_2 == 3) {
            actor->rot_speed.u -= 4;
        }
        g5_tentacle_update_chain_mtx(actor, RE2_PTR_GET(actor->parts, Re2PartsWork));
        {
            Re2PartsWork *base = RE2_PTR_GET(actor->parts, Re2PartsWork);
            p = &base[3];
            tip_pos.vx = G5_TIP_REACH_DIST;
            tip_pos.vy = 0;
            tip_pos.vz = 0;
            gte_apply_matrix_sv_asm(base[3].world_mtx, &tip_pos, &tip_pos);
        }
        tip_pos.vy += ((G5Split32 *)&p->world_y)->u.lo;
        tip_pos.vz += ((G5Split32 *)&p->world_z)->u.lo;
        if (tip_pos.vy > 0 && actor->phase_cnt.s == 0) {
            actor->routine.bytes.routine_2 = 4;
        }
        if (tip_pos.vy < -G5_ARENA_CEIL_Y && actor->phase_cnt.s == 0) {
            actor->routine.bytes.routine_2 = 4;
        }
        if (tip_pos.vz < -G5_ARENA_MIN_Z && actor->phase_cnt.s == 0) {
            actor->routine.bytes.routine_2 = 4;
        }
        if (tip_pos.vz >= -G5_ARENA_MAX_Z && actor->phase_cnt.s == 0) {
            actor->routine.bytes.routine_2 = 4;
        }
        if ((actor->hit_bits & 2) && ((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
            s32 side;
            pl_apply_damage(G5_DMG_TENTACLE_HIT, 1);
            side = actor_same_facing_hemi(actor, &g_player_actor);
            RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, u8, (u8 *)actor);
            ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
            ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->motion_ptr_a;
            ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->motion_ptr_b;
            g_player_state_word = (RE2_BE4(((~side & 1) << 16)) + G5_PL_RTN_GRAPPLE_BASE);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(5, G5_RUMBLE_HEAVY_POWER, 0);
        }
        break;
    case G5_TENT_WPULL_IMPACT_INIT:
        actor->rot_speed.u = G5_ROT_SPEED_INIT;
        actor->timer.u = G5_IMPACT_SETTLE_TIME;
        actor->routine.bytes.routine_2 = 5;
        actor->phase_cnt.s = 1;
        sndmgr_queue_actor_sfx(2, actor);
        actor->shake_timer.s = 7;
        actor->shake_dir.s = 1;
    case G5_TENT_WPULL_IMPACT_SETTLE:
        actor->timer.u -= 1;
        if (actor->timer.s == -1) {
            actor->routine.bytes.routine_2 = 6;
            actor->anim.s_word = RE2_BE4(G5_ANIM_FLAGS_SMOOTH_63);
            actor->timer.u = 8;
            actor->anchor_x = actor->pos_x.u.lo + G5_WALL_ANCHOR_SPAN;
            actor->saved_scale.u = p->scale_x;
        }
        p[0].rot_z += actor->rot_speed.u;
        p[1].rot_z -= actor->rot_speed.u;
        p[2].rot_z -= actor->rot_speed.u;
        p[3].rot_z -= actor->rot_speed.s >> 1;
        actor->rot_speed.u -= actor->phase_cnt.s * 2;
        if (actor->rot_speed.s == 0) {
            actor->timer.u = 0;
        }
        g5_tentacle_update_part_rot(actor, RE2_PTR_GET(actor->parts, Re2PartsWork));
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        if ((u32)(((actor->rot_z.s + p[0].rot_z + p[1].rot_z + p[2].rot_z + p[3].rot_z) & ANGLE_MASK) - G5_ANGLE_BACK_HALF_MIN) < G5_ANGLE_BACK_HALF_SPAN_U) {
            p[0].rot_z -= actor->rot_speed.u;
            p[1].rot_z += actor->rot_speed.u;
            p[2].rot_z += actor->rot_speed.u;
            p[3].rot_z += actor->rot_speed.s >> 1;
            g5_tentacle_update_part_rot(actor, RE2_PTR_GET(actor->parts, Re2PartsWork));
            actor->rot_speed.u = 0;
            actor->phase_cnt.s = 0;
        }
        break;
    case G5_TENT_WPULL_ANCHOR_HOLD:
        actor->hit_bits |= 1;
        p[0].flags = (p[0].flags & ~G5_PART_FLAG_DETACH) | G5_PART_FLAG_ANCHORED;
        p[1].flags &= ~G5_PART_FLAG_CHAIN_LINK;
        val = actor->anchor_x - actor->pos_x.w;
        p->scale_x = (((val << 8) / G5_WALL_ANCHOR_SPAN) * actor->saved_scale.s) >> 8;
        actor->timer.u = 0;
        break;
    case G5_TENT_WPULL_PULL_SHAKE:
        if (actor->timer.s < G5_PULL_BEND_FRAMES) {
            p[0].rot_z -= actor->timer.s * 2;
            p[1].rot_z += actor->timer.s * 2;
            p[2].rot_z += actor->timer.s * 2;
            p[3].rot_z += actor->timer.u;
            g5_tentacle_update_part_rot(actor, RE2_PTR_GET(actor->parts, Re2PartsWork));
        }
        if ((u32)(actor->timer.u - 6) < G5_WPULL_SHAKE_SPAN_U) {
            actor->pos_x.w += (s32)(actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer.u & 1) * 2));
            actor->pos_y.w += (s32)(actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer.u & 1) * 2));
            actor->pos_z.w += (s32)(actor_rand_u8() & BIT_MASK_4) * (1 - ((actor->timer.u & 1) * 2));
        }
        if (actor->timer.s >= G5_WPULL_UNBEND_START) {
            p[0].rot_z += 4;
            p[1].rot_z -= 4;
            p[2].rot_z -= 4;
            p[3].rot_z -= 2;
            g5_tentacle_update_part_rot(actor, RE2_PTR_GET(actor->parts, Re2PartsWork));
        }
        if (actor->timer.s == G5_WPULL_PULL_END) {
            actor->routine.bytes.routine_2 = 8;
        }
        val = actor->anchor_x - actor->pos_x.w;
        p->scale_x = (((val << 8) / G5_WALL_ANCHOR_SPAN) * actor->saved_scale.s) >> 8;
        actor->timer.u += 1;
    case G5_TENT_WPULL_PULL_STRETCH:
        actor->phase_cnt.s = 0;
        actor->anim.s_word = RE2_BE4(G5_ANIM_FLAGS_SMOOTH_63);
        val = actor->anchor_x - actor->pos_x.w;
        p->scale_x = (((val << 8) / G5_WALL_ANCHOR_SPAN) * actor->saved_scale.s) >> 8;
        break;
    case G5_TENT_WPULL_RELEASE:
        actor->rot_z.u -= 1;
        p->scale_x += G5_SCALE_STEP_MED;
        if (actor->saved_scale.s < p->scale_x) {
            p->scale_x = actor->saved_scale.u;
            p[0].flags = (p[0].flags | G5_PART_FLAG_DETACH) & ~G5_PART_FLAG_ANCHORED;
            p[1].flags |= G5_PART_FLAG_CHAIN_LINK;
            actor->routine.bytes.routine_2 = G5_TENT_WPULL_RETRACT;
            actor->hit_bits &= ~1;
            sndmgr_queue_actor_sfx(0, actor);
        }
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        break;
    case G5_TENT_WPULL_RETRACT:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        p->scale_x -= actor->timer.u;
        actor->timer.u += 1;
        actor->rot_z.u -= 1;
        if (p->scale_x < 0) {
            p->scale_x = 0;
            actor->routine.s_word = RE2_RTN_MOVE_0;
        }
        break;
    }
}

void g5_tentacle_sweep_think_noop(void) {

}

void g5_tentacle_low_sweep(G5TentacleActor *actor, s32 anim_a, s32 anim_b) {

    Re2PartsWork *s1 = RE2_PTR_GET(actor->parts, Re2PartsWork);

    switch (actor->routine.bytes.routine_2) {
    case G5_TENT_SWEEP_INIT:
        s1 = RE2_PTR_GET(actor->parts, Re2PartsWork);
        actor->anim.s_word = 0;
        actor->routine.bytes.routine_2 = 1;
        s1->flags |= BE_FLAG_ALIVE;
        actor->rot_z.u = G5_ROT_SPEED_INIT;
        actor->rot_y.s = 0;
        actor->rot_x.s = k_g5_tentacle_lash_pitch_tbl[actor->tentacle_idx] - ANGLE_90;
        RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, G5TentacleActor)->tentacle_mask |= (1 << (actor->tentacle_idx + 4));
    case G5_TENT_SWEEP_GROW:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        s1->scale_x += G5_SCALE_STEP_SLOW;
        if (s1->scale_x > FX_ONE) {
            actor->routine.bytes.routine_2 = 2;
            actor->anim.s_word = G5_ANIM_LOW_SWEEP;
            s1->scale_x = FX_ONE;
        }
        break;
    case G5_TENT_SWEEP_STRIKE:
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_MED);
        actor->rot_z.u += 8;
        break;
    case G5_TENT_SWEEP_RETRACT_INIT:
        actor->routine.bytes.routine_2 = 4;
        actor->anim.s_word = RE2_BE4(G5_ANIM_FLAGS_SMOOTH_63);
    case G5_TENT_SWEEP_RETRACT:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        s1->scale_x -= G5_SCALE_STEP_MED;
        if (s1->scale_x < 0) {
            s1->scale_x = 0;
            actor->routine.s_word = RE2_RTN_MOVE_0;
            RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, G5TentacleActor)->tentacle_mask &= ~(1 << (actor->tentacle_idx + 4));
        }
        actor->rot_z.u -= 4;
        break;
    }
}

void g5_tentacle_smash_think_noop(void) {

}

void g5_tentacle_track_smash(G5TentacleActor *actor, s32 anim_a, s32 anim_b) {

    Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
    switch (actor->routine.bytes.routine_2) {
    case G5_TENT_SMASH_INIT:
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        actor->anim.s_word = 0;
        actor->routine.bytes.routine_2 = 1;
        p->flags |= BE_FLAG_ALIVE;
        actor->rot_z.u = k_g5_tentacle_smash_param_tbl[actor->tentacle_idx].init_rot_z;
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G5_SMASH_TURN_SPEED);
        actor->rot_x.s = 0;
        {
            s32 bit = actor->tentacle_idx + 4;
            G5TentacleActor *q = RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, G5TentacleActor);
            q->tentacle_mask |= 1 << bit;
            sndmgr_queue_actor_sfx(0, actor);
        }
        actor->flags |= G5_ACTOR_FLAG_SMASHING;
    case G5_TENT_SMASH_TRACK_GROW:
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, G5_SMASH_TURN_SPEED);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        p->scale_x += G5_SCALE_STEP_SLOW;
        if (p->scale_x >= G5_SCALE_SMASH_WINDUP) {
            actor->routine.bytes.routine_2 = 2;
            actor->anim.s_word = RE2_BE4((k_g5_tentacle_smash_param_tbl[actor->tentacle_idx].anim_id << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_31);
            actor->rot_speed.u = 0;
        }
        actor->rot_z.u -= 8;
        break;
    case G5_TENT_SMASH_WINDUP:
        p->scale_x += G5_SCALE_STEP_SLOW;
        if (p->scale_x >= G5_SCALE_FULL_OVER) {
            actor->routine.bytes.routine_2 = 3;
            p->scale_x = FX_ONE;
        }
        actor->hit_flag = 0;
    case G5_TENT_SMASH_STRIKE:
        if (actor->anim.bytes.routine_1 >= G5_SMASH_DROP_START_FRAME) {
            actor->rot_z.s += actor->rot_speed.s;
            actor->rot_speed.s += 8;
            if (actor->rot_z.s > 0) {
                actor->rot_z.s = 0;
            }
        }
        if ((u32)(actor->anim.bytes.routine_1 - G5_SMASH_HIT_START_FRAME) < 7U && (actor->hit_bits & 4)) {
            if (((Re2GameState *)g_game_state)->player_invuln_flg == 0) {
                pl_apply_damage(G5_DMG_TENTACLE_HIT, 1);
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, void, actor);
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->motion_ptr_a;
                ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->motion_ptr_b;
                g_player_state_word = G5_PL_RTN_SMASH_HIT;
                sndmgr_queue_actor_sfx(3, actor);
                actor->hit_flag = 1;
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(G5_RUMBLE_SMASH_DUR, G5_RUMBLE_HEAVY_POWER, 0);
            }
            if ((actor->hit_bits & 4) && ((Re2GameState *)g_game_state)->player_invuln_flg != 0 && actor->hit_flag == 0 && ((Re2GameState *)g_game_state)->pl_hp >= 0) {
                pl_apply_damage(G5_DMG_SMASH_KNOCK, 1);
                RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, void, actor);
                ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
                ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->motion_ptr_a;
                ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->motion_ptr_b;
                g_player_state_word = G5_PL_RTN_SMASH_KNOCK;
                sndmgr_queue_actor_sfx(3, actor);
                actor->hit_flag = 1;
                pad_rumble_add_small(3, 0);
                pad_rumble_add_large(G5_RUMBLE_SMASH_DUR, G5_RUMBLE_HEAVY_POWER, 0);
            }
        }
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_MED);
        break;
    case G5_TENT_SMASH_RETRACT_INIT:
        actor->routine.bytes.routine_2 = 5;
        actor->anim.s_word = RE2_BE4(G5_ANIM_FLAGS_SMOOTH_63);
    case G5_TENT_SMASH_RETRACT:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        p->scale_x -= G5_SCALE_STEP_MED;
        if (p->scale_x < 0) {
            p->scale_x = 0;
            actor->routine.s_word = RE2_RTN_MOVE_0;
            RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, G5TentacleActor)->tentacle_mask &= ~(1 << (actor->tentacle_idx + 4));
            actor->flags &= ~G5_ACTOR_FLAG_SMASHING;
        }
        break;
    }
}

void g5_tentacle_death_think_noop(void) {

}

void g5_tentacle_death_thrash(G5TentacleActor *actor, s32 anim_a, s32 anim_b) {

    Re2SVec sv;
    Re2PartsWork *p;

    p = RE2_PTR_GET(actor->parts, Re2PartsWork);
    switch (actor->routine.bytes.routine_2) {
    case G5_TENT_DEATH_INIT:
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        actor->anim.s_word = 0;
        actor->routine.bytes.routine_2 = 1;
        p->flags |= BE_FLAG_ALIVE;
        actor->rot_z.s = 0;
        actor->rot_y.s = 0;
        actor->rot_x.s = 0;
        RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[2], G5TentacleActor)->tentacle_mask |= 1 << (actor->tentacle_idx + 4);
        actor->flags |= BE_FLAG_VISIBLE;
        *RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[actor->tentacle_idx + 7], u32) |= BE_FLAG_VISIBLE;
        /* fallthrough */
    case G5_TENT_DEATH_GROW_A:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        p->scale_x += G5_SCALE_GROW_FAST;
        if (p->scale_x > FX_HALF) {
            actor->routine.bytes.routine_2 = 2;
            actor->anim.s_word = RE2_BE4((((actor_rand_u8() & 3) + G5_ANIM_ID_DEATH_THRASH_BASE) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_31);
        }
        if (!(actor->anim.bytes.routine_1 & 1)) {
            sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((((actor_rand_u8() & 1) + G5_ESP_VARIANT_LARGE) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_BURST_BASE), actor->rot_y.s, p[0].world_mtx, &sv);
        }
        break;
    case G5_TENT_DEATH_GROW_B:
        actor->routine.bytes.routine_2 += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_MED);
        p->scale_x += G5_SCALE_GROW_FAST;
        if (p->scale_x > FX_ONE) {
            actor->routine.bytes.routine_2 = 3;
            actor->anim.s_word = RE2_BE4((((actor_rand_u8() & 1) + G5_ANIM_ID_DEATH_THRASH_BASE) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_31);
            actor->active_flag.s = 1;
            actor->timer.s = (actor_rand_u8() & BIT_MASK_5) + G5_DEATH_THRASH_BASE_TIME;
            actor->rot_speed.s = 0;
            actor->phase_cnt.u = 3;
        }
        if (!(actor->anim.bytes.routine_1 & 3)) {
            sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic((((actor_rand_u8() & 1) + G5_ESP_VARIANT_LARGE) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[0].world_mtx, &sv);
        }
        break;
    case G5_TENT_DEATH_THRASH:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_MED) != 0) {
            actor->anim.s_word = RE2_BE4((((actor_rand_u8() & 1) + G5_ANIM_ID_DEATH_THRASH_BASE) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_31);
        }
        if (--actor->timer.s == -1) {
            actor->routine.bytes.routine_2 = 4;
            actor->anim.s_word = RE2_BE4((((actor_rand_u8() & 1) + G5_ANIM_ID_DEATH_WRITHE_BASE) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_63);
            actor->phase_cnt.u = 3;
        }
        if (!(actor->anim.bytes.routine_1 & 7)) {
            sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[0].world_mtx, &sv);
        }
        break;
    case G5_TENT_DEATH_DROP_BOUNCE:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        actor->pos_y.w += actor->timer.s;
        actor->timer.s += 2;
        if (actor->timer.s > G5_DROP_ACCEL_THRESHOLD) {
            actor->timer.s += G5_DROP_FAST_GRAVITY;
        } else {
            if (!(actor->anim.bytes.routine_1 & 1)) {
                esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[0].world_mtx, NULL);
            }
            if (!(actor->anim.bytes.routine_1 & 7)) {
                sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
                esp_spawn_basic((((actor_rand_u8() & 1) + G5_ESP_VARIANT_LARGE) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[0].world_mtx, &sv);
            }
        }
        if (actor->pos_y.w >= -G5_DEATH_FLOOR_MARGIN) {
            actor->pos_y.w -= actor->timer.s;
            actor->timer.s = (s16)(actor->timer.s * -1) >> 4;
            if (--actor->phase_cnt.s == -1) {
                actor->routine.bytes.routine_2 = 5;
                actor->timer.s = G5_DEATH_WRITHE_TIME;
            }
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[0].world_mtx, NULL);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[1].world_mtx, NULL);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[2].world_mtx, NULL);
            sndmgr_queue_actor_sfx(1, actor);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(G5_RUMBLE_SMASH_DUR, G5_RUMBLE_HEAVY_POWER, 0);
        }
        break;
    case G5_TENT_DEATH_WRITHE:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW) != 0) {
            actor->anim.s_word = RE2_BE4((((actor_rand_u8() & 1) + G5_ANIM_ID_DEATH_WRITHE_BASE) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_63);
        }
        if (--actor->timer.s == -1) {
            s32 r = (s32)(actor_rand_u8() & BYTE_MASK) + (s32)(actor_rand_u8() & BYTE_MASK);
            actor->routine.bytes.routine_2 = 6;
            actor->anim.s_word = RE2_BE4((((r % 3) + 9) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_SMOOTH_127);
        }
        if (!(actor->timer.u & 3)) {
            p->tint_color -= G5_TINT_RGB_STEP;
            p->prim_ptr = RE2_BE32(camutil_bswap32(p->tint_color)) | BYTE_MASK;
        }
        if (!(actor->anim.bytes.routine_1 & 1)) {
            sv.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            sv.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
            esp_spawn_basic(((actor_rand_u8() & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + G5_ESP_BLOOD_SPRAY_BASE), actor->rot_y.s, p[0].world_mtx, &sv);
        }
        break;
    case G5_TENT_DEATH_SHRIVEL:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_VERY_SLOW);
        p->scale_x -= 6;
        p->scale_y -= G5_SCALE_SHRIVEL_Y;
        p->scale_z += G5_SCALE_SHRIVEL_Z;
        if ((p->tint_color & BYTE_MASK) != G5_TINT_BLUE_MIN) {
            p->tint_color -= 1;
        }
        if (p->tint_color & G5_TINT_GREEN_MASK) {
            p->tint_color -= G5_TINT_GREEN_STEP;
        }
        if ((p->tint_color & G5_TINT_RED_MASK) != G5_TINT_RED_MIN) {
            p->tint_color -= G5_TINT_RED_STEP;
        }
        p->prim_ptr = RE2_BE32(camutil_bswap32(p->tint_color)) | BYTE_MASK;
        if (actor->anim.bytes.routine_2 == G5_ANIM_SHRIVEL_END_BLEND) {
            actor->routine.bytes.routine_2 = 7;
        }
        break;
    case G5_TENT_DEATH_DONE:
        break;
    }
}

void g5_tentacle_dormant_think_noop(void) {

}

void g5_tentacle_dormant_pose(Re2Actor *actor, s32 anim_a, s32 anim_b) {

    Re2PartsWork *sub = (Re2PartsWork *)RE2_PTR_GET(actor->parts, void);

    switch (((u8 *)actor)[6]) {
    case G5_TENT_DORMANT_WAIT:
        actor->anim_state.s_word = G5_ANIM_DORMANT_POSE;
        actor->rot_z = 0;
        actor->rot_y.s = 0;
        actor->rot_x = 0;
        actor->be_flg |= BE_FLAG_VISIBLE;
        *RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[actor->target_partner + 7], u32) |= BE_FLAG_VISIBLE;
        sub->scale_x = FX_ONE;
        if (actor->path_flags & 1) {
            ((u8 *)actor)[6] = 1;
        }
        break;
    case G5_TENT_DORMANT_WAKE:
        ((u8 *)actor)[6] += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_SLOW);
        break;
    case G5_TENT_DORMANT_EXIT:
        actor->routine.word = G5_TENT_RTN_DORMANT_EXIT;
        actor->action_timer = 0;
        sub->scale_x = 0;
        actor->be_flg &= ~BE_FLAG_VISIBLE;
        *RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[actor->target_partner + 7], u32) &= ~BE_FLAG_VISIBLE;
        break;
    }
}

void g5_tentacle_damage_dispatch(Re2Actor *actor, s32 anim_a, s32 anim_b) {
    RE2_FPTR_GET(k_g5_tentacle_damage_react_tbl[actor->routine.bytes.routine_1 - 1][actor->hit_zone], k_g5_tentacle_damage_react_tbl_PcFn)(actor, anim_a, anim_b);
}

void g5_tentacle_damage_a_noop(void) {

}

void g5_tentacle_damage_b_noop(void) {

}

void g5_tentacle_death_dispatch(Re2Actor *actor, s32 anim_a, s32 anim_b) {

    s32 row = actor->routine.bytes.routine_1 - 1;
    s32 col = actor->hit_zone;

    RE2_FPTR_GET(k_g5_tentacle_death_hit_tbl[row * 9 + col], G5TentacleState4Fn)(actor, anim_a, anim_b, col);
}

void g5_tentacle_death_noop(void) {

}

void g5_tentacle_attack_dispatch(Re2Actor *actor, s32 anim_a, s32 anim_b) {

    RE2_FPTR_GET(k_g5_tentacle_death_hit_tbl[actor->routine.bytes.routine_1], G5TentacleState3Fn)(actor, anim_a, anim_b);
}

void g5_tentacle_attack_noop(void) {

}

void g5_tentacle_corpse_noop(void) {

}

void g5_tentacle_player_hit_dispatch(Re2Actor *player, s32 anim_a, s32 anim_b) {

    RE2_FPTR_GET(k_g5_tentacle_death_hit_tbl[player->routine.bytes.routine_1], G5TentacleState3Fn)(player, anim_a, anim_b);
}

void g5_tentacle_player_hit_knockback(G5TentacleActor *player) {

    Re2Matrix mtx;
    Re2SVec sv;

    switch (player->routine.bytes.routine_2) {
    case G5_PL_KNOCKBACK_INIT:
        player->routine.bytes.routine_2 = 1;
        player->anim.s_word = RE2_BE4((((player->routine.bytes.routine_1 & 1) + 3) << G5_ANIM_ID_SHIFT) + G5_ANIM_FLAGS_BLEND);
        player->invuln_timer.u |= S8_SIGN_BIT;
        sndmgr_queue_sfx_3d((((player->routine.bytes.routine_1 & 1) + 1) << 16) | G5_SFX3D_PL_HIT_BASE, &player->pos_x.w);
        player->room_flags.u |= G5_PL_ROOM_HIT_BITS;
        sv.vy = actor_atan2_xz(player->pos_x.s.lo, player->pos_z.s.lo, RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, G5TentacleActor)->pos_x.s.lo, RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, G5TentacleActor)->pos_z.s.lo);
        sv.vx = 0;
        sv.vz = 0;
        gte_rot_matrix_yxz(&sv, &mtx);
        sv.vx = G5_PL_KNOCKBACK_VEL;
        sv.vy = 0;
        gte_apply_matrix_sv_asm(&mtx, &sv, &player->vel_x);
    case G5_PL_KNOCKBACK_SLIDE:
        player->routine.bytes.routine_2 += skelanim_step_euler_keyframe(player, RE2_PTR(void, player->anim_ptr_a), RE2_PTR(void, player->anim_ptr_b), G5_SKEL_STEP_PL_NORMAL);
        player->pos_x.w += player->vel_x;
        player->pos_z.w += player->vel_z;
        player->vel_x >>= 1;
        player->vel_z >>= 1;
        break;
    case G5_PL_KNOCKBACK_RECOVER:
        player->routine.word = RE2_RTN_MOVE_0;
        player->invuln_timer.u = 0;
        player->room_flags.u &= ~G5_PL_ROOM_HIT_BITS;
        break;
    }
}

void g5_tentacle_player_hit_launch(G5TentacleActor *player, s32 anim_a, s32 anim_b) {


    switch (player->routine.bytes.routine_2) {
    case G5_PL_LAUNCH_INIT:
        player->anim.s_word = G5_PL_ANIM_LAUNCH;
        player->routine.bytes.routine_2 = 1;
        player->vel_x = G5_PL_KNOCKBACK_VEL;
        player->vel_z = 0;
        ((Re2GameState *)g_game_state)->status_flg |= G5_EVENT_FLAG_PL_HIT;
        player->room_flags.s = 1;
        player->invuln_timer.u |= S8_SIGN_BIT;
        player->flags |= BE_FLAG_VISIBLE;
        sndmgr_queue_sfx_3d(G5_SFX3D_PL_LAUNCH, &player->pos_x);
        player->phase_cnt.s = 5;
    case G5_PL_LAUNCH_FLY_ANIM:
        player->routine.bytes.routine_2 += skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE);
    case G5_PL_LAUNCH_FLY_WAIT:
        player->pos_x.w -= G5_PL_LAUNCH_PUSH_X;
        if (player->phase_cnt.s != 0) {
            player->phase_cnt.s--;
        }
        if ((player->move_flags & 1) && player->phase_cnt.s == 0) {
            player->routine.bytes.routine_2 = 3;
            player->anim.s_word = RE2_BE4(G5_ANIM_FLAGS_BLEND);
            player->vel_x = 0;
            sndmgr_queue_sfx_3d(G5_SFX3D_PL_SLAM, &player->pos_x);
            sndmgr_queue_sfx_3d(G5_SFX3D_PL_WALL_THUD, &player->pos_x);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_large(6, G5_RUMBLE_HEAVY_POWER, 0);
        }
        break;
    case G5_PL_LAUNCH_LAND:
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE) != 0) {
            player->anim.s_word = G5_PL_ANIM_RECOVER;
            player->routine.bytes.routine_2 = 4;
        }
        break;
    case G5_PL_LAUNCH_DOWN:
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE) != 0) {
            player->anim.s_word = G5_PL_ANIM_STAND_UP;
            player->routine.bytes.routine_2 = 5;
            player->room_flags.s = 0;
            player->flags &= ~BE_FLAG_VISIBLE;
            player->invuln_timer.u &= BIT_MASK_7;
            ((Re2GameState *)g_game_state)->status_flg &= ~G5_EVENT_FLAG_PL_HIT;
        }
        break;
    case G5_PL_LAUNCH_STAND_UP:
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, player->anim_ptr_a), RE2_PTR(void, player->anim_ptr_b), G5_SKEL_STEP_PL_REVERSE) != 0) {
            player->routine.s_word = RE2_RTN_MOVE_0;
        }
        break;
    }
    actor_apply_local_vel_xz(player, ANGLE_180);
}

void g5_tentacle_player_hit_slam_a(G5TentacleActor *player, s32 anim_a, s32 anim_b) {

    Re2Matrix mtx;
    Re2SVec sv;

    switch (player->routine.bytes.routine_2) {
    case G5_PL_SLAM_INIT:
        player->anim.s_word = G5_PL_ANIM_SLAM_A;
        player->routine.bytes.routine_2 = 1;
        player->invuln_timer.u |= S8_SIGN_BIT;
        sndmgr_queue_sfx_3d(G5_SFX3D_PL_SLAM, &player->pos_x);
        player->room_flags.u |= G5_PL_ROOM_HIT_BITS;
        sv.vy = actor_atan2_xz(player->pos_x.s.lo, player->pos_z.s.lo, RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, G5TentacleActor)->pos_x.s.lo, RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, G5TentacleActor)->pos_z.s.lo);
        sv.vx = 0;
        sv.vz = 0;
        gte_rot_matrix_yxz(&sv, &mtx);
        sv.vx = G5_PL_SLAM_VEL;
        sv.vy = 0;
        gte_apply_matrix_sv_asm(&mtx, &sv, &player->vel_x);
    case G5_PL_SLAM_KNOCK:
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_FAST) != 0) {
            player->anim.s_word = G5_PL_ANIM_DOWN;
            player->routine.bytes.routine_2 = 2;
            player->timer.s = G5_PL_SLAM_DOWN_TIME;
        }
        player->pos_x.w += player->vel_x;
        player->pos_z.w += player->vel_z;
        player->vel_x >>= 1;
        player->vel_z >>= 1;
        break;
    case G5_PL_SLAM_DOWN_WAIT:
        skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE);
        if (--player->timer.s == -1) {
            player->anim.s_word = G5_PL_ANIM_RECOVER;
            player->routine.bytes.routine_2 = 3;
        }
        break;
    case G5_PL_SLAM_RECOVER:
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE) != 0) {
            player->anim.s_word = G5_PL_ANIM_STAND_UP;
            player->routine.bytes.routine_2 = 4;
            player->room_flags.u = 0;
            player->flags &= ~BE_FLAG_VISIBLE;
            player->invuln_timer.u &= BIT_MASK_7;
            ((Re2GameState *)g_game_state)->status_flg &= ~G5_EVENT_FLAG_PL_HIT;
        }
        break;
    case G5_PL_SLAM_STAND_UP:
        if (skelanim_step_euler_keyframe(player, RE2_PTR(void, player->anim_ptr_a), RE2_PTR(void, player->anim_ptr_b), G5_SKEL_STEP_PL_REVERSE) != 0) {
            player->routine.s_word = RE2_RTN_MOVE_0;
        }
        break;
    }
}

void g5_tentacle_player_hit_slam_b(G5TentacleActor *player, s32 anim_a, s32 anim_b) {

    Re2Matrix rot_mtx;
    G5Vec3s knock_vec;

    switch (player->routine.bytes.routine_2) {
        case G5_PL_SLAM_INIT:
            player->anim.word = G5_PL_ANIM_SLAM_B;
            player->routine.bytes.routine_2 = 1;
            player->invuln_timer.u |= S8_SIGN_BIT;
            sndmgr_queue_sfx_3d(G5_SFX3D_PL_SLAM, &player->pos_x);
            player->room_flags.u |= G5_PL_ROOM_HIT_BITS;
            knock_vec.y = actor_atan2_xz(player->pos_x.s.lo, player->pos_z.s.lo, RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, G5TentacleActor)->pos_x.s.lo, RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, G5TentacleActor)->pos_z.s.lo);
            knock_vec.x = 0;
            knock_vec.z = 0;
            gte_rot_matrix_yxz(&knock_vec, &rot_mtx);
            knock_vec.x = G5_PL_SLAM_VEL;
            knock_vec.y = 0;
            gte_apply_matrix_sv_asm(&rot_mtx, &knock_vec, &player->vel_x);
        case G5_PL_SLAM_KNOCK:
            if (skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_FAST) != 0) {
                player->anim.word = G5_PL_ANIM_DOWN;
                player->routine.bytes.routine_2 = 2;
                player->timer.s = G5_PL_SLAM_DOWN_TIME;
            }
            player->pos_x.w += player->vel_x;
            player->pos_z.w += player->vel_z;
            player->vel_x >>= 1;
            player->vel_z >>= 1;
            if (player->anim.bytes.routine_1 == 3 || player->anim.bytes.routine_1 == G5_PL_SLAM_STEP_SFX_FRAME_2) {
                sndmgr_play_footstep_sfx(2, 0, player);
            }
            break;
        case G5_PL_SLAM_DOWN_WAIT:
            skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE);
            player->timer.s--;
            if (player->timer.s == -1) {
                player->anim.word = G5_PL_ANIM_RECOVER;
                player->routine.bytes.routine_2 = 3;
            }
            break;
        case G5_PL_SLAM_RECOVER:
            if (skelanim_step_euler_keyframe(player, RE2_PTR(void, anim_a), RE2_PTR(void, anim_b), G5_SKEL_STEP_PL_ONCE) != 0) {
                player->anim.word = G5_PL_ANIM_STAND_UP;
                player->routine.bytes.routine_2 = 4;
                player->room_flags.u = 0;
                player->flags &= ~BE_FLAG_VISIBLE;
                player->invuln_timer.u &= BIT_MASK_7;
                ((Re2GameState *)g_game_state)->status_flg &= ~G5_EVENT_FLAG_PL_HIT;
            }
            break;
        case G5_PL_SLAM_STAND_UP:
            if (skelanim_step_euler_keyframe(player, RE2_PTR(void, player->anim_ptr_a), RE2_PTR(void, player->anim_ptr_b), G5_SKEL_STEP_PL_REVERSE) != 0) {
                player->routine.word = RE2_RTN_MOVE_0;
            }
            break;
    }
}

void g5_tentacle_player_dead_dispatch(Re2Actor *player, s32 anim_a, s32 anim_b) {
    RE2_FPTR_GET(k_g5_tentacle_pl_dead_tbl[player->routine.bytes.routine_1], G5TentacleState3Fn)(player, anim_a, anim_b);
}

void g5_tentacle_update_chain_mtx(void *actor, void *parts) {

    u8 *actor_base = (u8 *)actor;
    u8 *parts_base = (u8 *)parts;
    void *root_mtx;
    void *part0_mtx;
    void *part1_mtx;
    void *part2_mtx;

    root_mtx = actor_base + G5_ACTOR_OFS_ROOT_MTX;
    gte_rot_matrix_yxz(actor_base + G5_ACTOR_OFS_ROT, root_mtx);
    part0_mtx = parts_base + G5_PART_OFS_WORLD_MTX(0);
    gte_comp_matrix_asm(root_mtx, parts_base + G5_PART_OFS_LOCAL_MTX(0), part0_mtx);
    part1_mtx = parts_base + G5_PART_OFS_WORLD_MTX(1);
    gte_comp_matrix_asm(part0_mtx, parts_base + G5_PART_OFS_LOCAL_MTX(1), part1_mtx);
    part2_mtx = parts_base + G5_PART_OFS_WORLD_MTX(2);
    gte_comp_matrix_asm(part1_mtx, parts_base + G5_PART_OFS_LOCAL_MTX(2), part2_mtx);
    gte_comp_matrix_asm(part2_mtx, parts_base + G5_PART_OFS_LOCAL_MTX(3), parts_base + G5_PART_OFS_WORLD_MTX(3));
}

void g5_tentacle_update_part_rot(void *actor, void *parts) {

    u8 *parts_base = (u8 *)parts;

    gte_rot_matrix_yxz(parts_base + G5_PART_OFS_ROT(0), parts_base + G5_PART_OFS_LOCAL_MTX(0));
    gte_rot_matrix_yxz(parts_base + G5_PART_OFS_ROT(1), parts_base + G5_PART_OFS_LOCAL_MTX(1));
    gte_rot_matrix_yxz(parts_base + G5_PART_OFS_ROT(2), parts_base + G5_PART_OFS_LOCAL_MTX(2));
    gte_rot_matrix_yxz(parts_base + G5_PART_OFS_ROT(3), parts_base + G5_PART_OFS_LOCAL_MTX(3));
}

s32 g5_tentacle_init_morph(Re2Actor *actor, s32 blend_buf) {
    return RE2_PTR_ADDR(skin_alloc_joint_blend_bufs(actor, RE2_PTR_GET(actor->parts, Re2PartsWork), &g_g5_tentacle_skin_joint_2, skin_alloc_joint_blend_bufs(actor, RE2_PTR_GET(actor->parts, Re2PartsWork), &g_g5_tentacle_skin_joint_1, skin_alloc_joint_blend_bufs(actor, RE2_PTR_GET(actor->parts, Re2PartsWork), &g_g5_tentacle_skin_joint_0, RE2_PTR(void, blend_buf)))));
}

void g5_tentacle_step_morph(Re2Actor *actor) {
    Re2PartsWork *parts;
    s32 i;
    s32 n;

    parts = RE2_PTR_GET(actor->parts, Re2PartsWork);
    skin_blend_joint_vertices(actor, parts, &g_g5_tentacle_skin_joint_0);
    skin_blend_joint_vertices(actor, parts, &g_g5_tentacle_skin_joint_1);
    skin_blend_joint_vertices(actor, parts, &g_g5_tentacle_skin_joint_2);
    if (g_gfx_camera_state.morph_refresh_step != 0) {
        g_gfx_camera_state.morph_refresh_step += 1;
        if (g_gfx_camera_state.morph_refresh_step == 8) {
            g_gfx_camera_state.morph_refresh_step = 0;
        }
        n = RE2_PTR_GET(RE2_PTR(G5MorphMeshTable, parts->vtx_ptr)->mesh_data, G5MorphMeshData)->vtx_count;
        for (i = 0; i < n; i++) {
        }
    }
    skin_submit_scaled_part_dl(actor, parts);
}

void g5_tentacle_turn_pitch(Re2Actor *actor, s32 target_y, s32 target_z, s32 turn_speed) {

    s32 target;
    s32 diff;
    u16 cur;

    target = actor_atan2_xz(actor->pos_y.s.lo, (s16)(-actor->pos_z.u.lo), (s16)target_y, (s16)(-target_z));
    cur = actor->rot_x;
    diff = (turn_speed + (target - cur)) & ANGLE_MASK;
    if (diff < ((s16)turn_speed * 2)) {
        actor->rot_x = target;
    } else {
        actor->rot_x = cur - turn_speed;
        if ((u32)diff < G5_PITCH_HALF_TURN_U) {
            s32 d = turn_speed * 2;
            actor->rot_x = (cur - turn_speed) + d;
            if (d & 1) {
                actor->rot_x = (u16)(turn_speed ^ (turn_speed >> 1) ^ (turn_speed >> 2));
            }
        }
    }
}

void g5_tentacle_update_base_hitbox(G5TentacleActor *actor) {

    G5Vec3s d;
    Re2PartsWork *p0 = RE2_PTR_GET(actor->parts, Re2PartsWork);
    Re2PartsWork *p1 = &p0[1];

    actor->col_cyl0.pos.x.w = p1->world_x.w;
    actor->col_cyl0.pos.y.w = p1->world_y.w;
    actor->col_cyl0.pos.z.w = p1->world_z.w;
    actor->col_cyl1.pos.x.w = p0->world_x.w;
    actor->col_cyl1.pos.y.w = p0->world_y.w;
    actor->col_cyl1.pos.z.w = p0->world_z.w;
    d.x = actor->col_cyl1.pos.x.s.lo - actor->col_cyl0.pos.x.s.lo;
    d.y = actor->col_cyl1.pos.y.s.lo - actor->col_cyl0.pos.y.s.lo;
    d.z = actor->col_cyl1.pos.z.s.lo - actor->col_cyl0.pos.z.s.lo;
    actor->col_cyl2.pos.x.w = actor->col_cyl0.pos.x.w + (d.x >> 2);
    actor->col_cyl2.pos.y.w = actor->col_cyl0.pos.y.w + (d.y >> 2);
    actor->col_cyl2.pos.z.w = actor->col_cyl0.pos.z.w + (d.z >> 2);
    actor->col_cyl3_x = actor->col_cyl0.pos.x.w + (d.x >> 1);
    actor->col_cyl3_y = actor->col_cyl0.pos.y.w + (d.y >> 1);
    actor->col_cyl3_z = actor->col_cyl0.pos.z.w + (d.z >> 1);
    actor->col_slot = INVALID_IDX_U8;
    actor->hit_bits &= G5_HIT_BITS_CLEAR_MASK;
    actor->hit_bits |= col_actor_vs_actor(&g_player_actor, actor) << 1;
}

void g5_tentacle_update_tip_hitbox(G5TentacleActor *actor) {

    Re2SVec seg_delta;
    G5TentacleActor *owner;
    Re2PartsWork *parts;
    Re2PartsWork *seg;

    owner = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[actor->tentacle_idx - 1], G5TentacleActor);
    parts = RE2_PTR_GET(owner->parts, Re2PartsWork);
    seg = &parts[3];
    actor->col_cyl0.pos.x.w = seg->world_x.w;
    actor->col_cyl0.pos.y.w = seg->world_y.w;
    actor->col_cyl0.pos.z.w = seg->world_z.w;
    seg = &parts[2];
    actor->col_cyl1.pos.x.w = seg->world_x.w;
    actor->col_cyl1.pos.y.w = seg->world_y.w;
    actor->col_cyl1.pos.z.w = seg->world_z.w;
    seg = &parts[1];
    actor->col_cyl2.pos.x.w = seg->world_x.w;
    actor->col_cyl2.pos.y.w = seg->world_y.w;
    actor->col_cyl2.pos.z.w = seg->world_z.w;
    seg_delta.vx = actor->col_cyl1.pos.x.s.lo - actor->col_cyl2.pos.x.s.lo;
    seg_delta.vy = actor->col_cyl1.pos.y.s.lo - actor->col_cyl2.pos.y.s.lo;
    seg_delta.vz = actor->col_cyl1.pos.z.s.lo - actor->col_cyl2.pos.z.s.lo;
    actor->col_cyl3_x = actor->col_cyl2.pos.x.w + (seg_delta.vx >> 1);
    actor->col_cyl3_y = actor->col_cyl2.pos.y.w + (seg_delta.vy >> 1);
    actor->col_cyl3_z = actor->col_cyl2.pos.z.w + (seg_delta.vz >> 1);
    actor->col_slot = INVALID_IDX_U8;
    owner->hit_bits &= G5_HIT_BITS_CLEAR_MASK;
    owner->hit_bits |= col_actor_vs_actor(actor, &g_player_actor) * 6;
}

G5TentacleActor *g5_tentacle_spawn_tip_hitbox(s32 spawn_id, G5TentacleActor *src_actor) {

    Re2GameState *g = (Re2GameState *)g_game_state;
    RE2_PTR_CELL(G5TentacleActor) *slot;
    G5TentacleActor *p;
    G5TentacleActor *dst;
    s32 cnt;
    s32 i;
    s32 j;
    void *res;

    slot = (RE2_PTR_CELL(G5TentacleActor) *)&g->boss_actor;
    cnt = G5_ENEMY_SLOT_COUNT;
    while (RE2_PTR_GET(*slot, G5TentacleActor)->flags & BE_FLAG_ALIVE) {
        cnt--;
        slot++;
        if (cnt == 0) {
            break;
        }
    }
    if (slot >= RE2_PTR_GET(g->enemy_list_end, RE2_PTR_CELL(G5TentacleActor))) {
        RE2_PTR_SET(g->enemy_list_end, void, slot + 1);
    }
    p = RE2_PTR(G5TentacleActor, g->morph_pool_ptr);
    RE2_PTR_SET(*slot, G5TentacleActor, p);
    g->enemy_count++;
    dst = p;
    dst->model_data_ptr = src_actor->model_data_ptr;
    dst->anim_ptr_b = src_actor->anim_ptr_b;
    dst->anim_ptr_a = src_actor->anim_ptr_a;
    dst->main_anim_b = src_actor->main_anim_b;
    dst->main_anim_a = src_actor->main_anim_a;
    dst->motion_ptr_b = src_actor->motion_ptr_b;
    dst->motion_ptr_a = src_actor->motion_ptr_a;
    dst->extra_anim_b = src_actor->extra_anim_b;
    dst->extra_anim_a = src_actor->extra_anim_a;
    dst->mesh_ptr = src_actor->mesh_ptr;
    dst->tint_color = G5_TINT_NEUTRAL_RGB;
    dst->rgba_color = G5_RGBA_NEUTRAL;
    dst->tex_variant = src_actor->tex_variant;
    dst->clut_base = src_actor->clut_base;
    dst->tex_page_base = src_actor->tex_page_base;
    dst->prim_ptr = dst->mesh_ptr + G5_MESH_PRIM_OFFSET;
    dst->actor_id = src_actor->actor_id;
    dst->attr_flags = src_actor->attr_flags;
    dst->floor_idx = src_actor->floor_idx;
    dst->ground_y = src_actor->ground_y;
    dst->user_ptr_0 = src_actor->user_ptr_0;
    dst->user_ptr_1 = src_actor->user_ptr_1;
    dst->actor_type = src_actor->actor_type;
    dst->col_cyl0.mtx = src_actor->col_cyl0.mtx;
    dst->col_cyl1.mtx = src_actor->col_cyl1.mtx;
    dst->col_cyl2.mtx = src_actor->col_cyl2.mtx;
    dst->aux_mtx = src_actor->aux_mtx;
    dst->aux_vec = src_actor->aux_vec;
    dst->model_hdr = src_actor->model_hdr;
    dst->init_pos_x = src_actor->init_pos_x;
    dst->init_pos_y = src_actor->init_pos_y;
    dst->init_pos_z = src_actor->init_pos_z;
    dst->body_radius = src_actor->body_radius;
    dst->part_count = src_actor->part_count;
    dst->active_flg = src_actor->active_flg;
    res = mdlutil_clone_model_instance(src_actor, p, dst + 1);
    dst->pos_x.w = src_actor->pos_x.w;
    dst->pos_y.w = src_actor->pos_y.w;
    dst->pos_z.w = src_actor->pos_z.w;
    dst->rot_x.s = 0;
    dst->rot_y.s = 0;
    dst->rot_z.s = 0;
    {
        u16 *d = &dst->m[0][0];
        u16 *s;
        i = 2;
        s = &k_gte_identity_rot3x3[0][0];
        do {
            u16 *dp = d;
            u16 *sp;
            j = 2;
            sp = s;
            do {
                *dp++ = *sp++;
            } while (--j != -1);
            d += 3;
            s += 3;
        } while (--i != -1);
    }
    dst->flags = BE_FLAG_ALIVE;
    dst->slot_idx = cnt;
    dst->routine.word = 0;
    dst->ofs_z = 0;
    dst->invuln_timer.s = 0;
    dst->sight_flags = 0;
    dst->vel_pad = 0;
    dst->ofs_y = 0;
    dst->scale_x_init = 0;
    dst->scale_y_init = FX_ONE;
    dst->trigger_flags = 0;
    dst->ext_param_0 = 0;
    dst->ext_param_1 = 0;
    dst->ext_param_2 = 0;
    dst->timer.s = 0;
    dst->rot_speed.s = 0;
    dst->anim_slot_id = g->enemy_count & 7;
    dst->user_ptr_0 = 0;
    dst->user_ptr_1 = 0;
    dst->ext_work_0 = 0;
    g->morph_pool_ptr = (s32)RE2_PTR_ADDR(skelanim_assign_part_buffer(dst, res));
    if ((RE2_PTR_ADDR(dst) << 1) & 1U) {
        s32 a = dst->model_data_ptr;
        s32 b = dst->anim_ptr_b;
        p = RE2_PTR(G5TentacleActor, dst->anim_ptr_a);
        dst->model_data_ptr = a + b;
        dst->anim_ptr_a = (s32)RE2_PTR_ADDR(p);
        dst->anim_ptr_b = a - b;
    }
    return dst;
}

void g5_tentacle_update_rumble(Re2Actor *actor) {

    Re2Actor *p;
    u32 tmp;
    u32 f;

    RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, Re2Actor)->ai_sub_id &= ~(2 << actor->target_partner);
    tmp = actor->spider_ai_state;
    if (tmp != 0) {
        actor->spider_ai_state = tmp - 1;
        p = RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, Re2Actor);
        tmp = actor->target_partner;
        f = p->ai_sub_id;
        f |= (2 << tmp);
        p->ai_sub_id = f;
#if defined(__mips__) || defined(_MIPS_SZPTR)
        ((void (*)(s32, s32, s32, void *))pad_rumble_add_large)(3, G5_RUMBLE_SHAKE_POWER, 0, p);
#else
        pad_rumble_add_large(3, G5_RUMBLE_SHAKE_POWER, 0);
#endif
        pad_rumble_add_ramp(G5_RUMBLE_SHAKE_RAMP_DUR, G5_RUMBLE_SHAKE_POWER, 0, 3);
    } else if (((RE2_PTR_ADDR(actor) << 1) & 1U) != 0) {
        f = actor->target_partner;
        actor->ai_sub_id = f;
    }
}

void g5_tentacle_update_tip_vis(G5TentacleActor *actor) {
    switch (actor->shake_dir.u) {
    case G5_TENT_TIP_VIS_HIDDEN:
        break;
    case G5_TENT_TIP_VIS_SHOW:
        RE2_PTR_GET(actor->parts, Re2PartsWork)[4].flags = (RE2_PTR_GET(actor->parts, Re2PartsWork)[4].flags & ~G5_PART_FLAG_HIDDEN) | G5_PART_FLAG_TIP_ACTIVE;
        actor->shake_dir.u = 2U;
        actor->tip_vis_timer = G5_TIP_VIS_HOLD_TIME_U;
    case G5_TENT_TIP_VIS_HOLD:
        if (--actor->tip_vis_timer == INVALID_IDX_U16) {
            actor->shake_dir.u = 3U;
        }
        break;
    case G5_TENT_TIP_VIS_HIDE:
        RE2_PTR_GET(actor->parts, Re2PartsWork)[4].flags = (RE2_PTR_GET(actor->parts, Re2PartsWork)[4].flags | G5_PART_FLAG_HIDDEN) & ~G5_PART_FLAG_TIP_ACTIVE;
        actor->shake_dir.u = 0U;
        break;
    }
}
