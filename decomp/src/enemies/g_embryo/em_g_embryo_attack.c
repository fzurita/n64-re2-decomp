/* enemies/g_embryo/em_g_embryo_attack.c (17 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Packed routine state words */
#define EMBRYO_RTN_DIE_FALL             RE2_BE4(0x03010000)
#define EMBRYO_RTN_DIE_STOMP            RE2_BE4(0x03010100)
#define EMBRYO_RTN_DISSOLVE             RE2_BE4(0x07000000)
#define EMBRYO_PL_RTN_BURST             RE2_BE4(0x05000800)
#define EMBRYO_PL_RTN_DEAD              RE2_BE4(0x07000000)

/* Flags, bitmasks, and skeletal playback speeds */
#define EMBRYO_LATCH_FLAG_CLEAR         0xFFFE
#define EMBRYO_PART_FLAG_HIDDEN         0x4000
#define EMBRYO_PART_FLAG_SCALED         0x2000
#define EMBRYO_PL_PART_FLAG_GIB         0x80
#define EMBRYO_ACTOR_FLAG_NO_COL        0x800
#define EMBRYO_ACTOR_FLAG_GROWN         0x04000000
#define EMBRYO_PL_FLAG_LATCH_KILL       0x100
#define EMBRYO_PL_STATUS_CLEAR          0xFFFE
#define EMBRYO_STRUGGLE_PAD_MASK        0x34F

#define EMBRYO_SKEL_SPEED_SLOW          0x100
#define EMBRYO_SKEL_SPEED_MED           0x200
#define EMBRYO_SKEL_SPEED_FAST          0x400

/* Animation state words */
#define EMBRYO_ANIM_SLITHER             RE2_BE4(0x00000F00)
#define EMBRYO_ANIM_WRITHE              RE2_BE4(0x01000F00)
#define EMBRYO_ANIM_DETACH              RE2_BE4(0x03000000)
#define EMBRYO_ANIM_LATCH_CLIMB         RE2_BE4(0x07000300)
#define EMBRYO_ANIM_LATCH_BITE          RE2_BE4(0x08000700)
#define EMBRYO_ANIM_SPLAT_BASE          RE2_BE4(0x09000000)
#define EMBRYO_ANIM_GROW_MID            RE2_BE4(0x09000300)
#define EMBRYO_ANIM_SPLAT_INIT          RE2_BE4(0x09000F00)
#define EMBRYO_ANIM_GROW_START          RE2_BE4(0x0B000300)
#define EMBRYO_ANIM_EMERGE              RE2_BE4(0x0C000000)
#define EMBRYO_ANIM_STALK_LUNGE         RE2_BE4(0x0D000700)
#define EMBRYO_ANIM_KILL_BURROW         RE2_BE4(0x0F000F00)

#define EMBRYO_PL_ANIM_STRUGGLE         RE2_BE4(0x00000700)
#define EMBRYO_PL_ANIM_AGONY            RE2_BE4(0x01000F00)
#define EMBRYO_PL_ANIM_HEAD             RE2_BE4(0x02000F00)
#define EMBRYO_PL_ANIM_BURST            RE2_BE4(0x03000F00)
#define EMBRYO_PL_ANIM_SHAKEOFF         RE2_BE4(0x04000700)

/* Latch / climb / bite / kill parameters */
#define EMBRYO_LATCH_ORBIT_SPIN_BASE    0x40
#define EMBRYO_LATCH_STRUGGLE_HP_BASE   0x186
#define EMBRYO_LATCH_STRUGGLE_STEP      0x10
#define EMBRYO_LATCH_ORBIT_RADIUS       0x12C
#define EMBRYO_LATCH_CLIMB_STEP_Y       0x96
#define EMBRYO_LATCH_TORSO_TARGET_OFS   0x1C2
#define EMBRYO_LATCH_TORSO_TOL_U        0x12CU
#define EMBRYO_LATCH_CLING_TIME_BASE    0x3C
#define EMBRYO_LATCH_GRAPPLE_TIME_BASE  0x0F
#define EMBRYO_LATCH_LOCK_PHASE_INIT    (-0x7C)
#define EMBRYO_LATCH_HEAD_ANGLE_STEP    0x140
#define EMBRYO_LATCH_HEAD_ANGLE_REF     0x340
#define EMBRYO_LATCH_HEAD_SNAP_TOL_U    0x280U
#define EMBRYO_LATCH_HEAD_ANGLE_WRAP_U  0x801U
#define EMBRYO_LATCH_HEAD_CLIMB_Y       0xC8
#define EMBRYO_LATCH_HEAD_TOL_U         0xC8U
#define EMBRYO_LATCH_BITE_TIME_BASE     0x2D
#define EMBRYO_LATCH_BITE_DAMAGE        0x0A
#define EMBRYO_LATCH_BITE_RADIUS        0x15E
#define EMBRYO_LATCH_BITE_BLOOD_MIN_T   0x0B
#define EMBRYO_LATCH_DETACH_VEL_Y       0x64
#define EMBRYO_LATCH_DETACH_VEL_X       0x78
#define EMBRYO_LATCH_DETACH_YAW_OFS     0x900
#define EMBRYO_LATCH_DIE_DETACH_VEL_Y   0x12C
#define EMBRYO_LATCH_DIE_DETACH_VEL_X   0xC8
#define EMBRYO_LATCH_FALL_GRAV_STEP     0x0F

#define EMBRYO_KILL_DURATION            0x78
#define EMBRYO_KILL_START_RADIUS        0xFA
#define EMBRYO_KILL_START_Y_OFS         0x64
#define EMBRYO_KILL_SHRINK_STEP         0x0F
#define EMBRYO_KILL_PHASE2_TIMER        0x3C
#define EMBRYO_KILL_FINAL_BLOOD_TIMER   0x1E
#define EMBRYO_KILL_PART_COUNT          10

/* Blood / FX / SFX / rumble constants */
#define EMBRYO_BLOOD_OFS_X              0x64
#define EMBRYO_BLOOD_OFS_Y              0xC8
#define EMBRYO_BLOOD_YAW_BASE           0xA00
#define EMBRYO_ESP_BLOOD_SEQ_1          0x10000
#define EMBRYO_ESP_BLOOD_SEQ_3          0x30000
#define EMBRYO_ESP_BLOOD_PARAM_SM       0x5F4
#define EMBRYO_ESP_BLOOD_PARAM_MD       0x9DC
#define EMBRYO_ESP_BLOOD_PARAM_LG       0xDC4
#define EMBRYO_ESP_KILL_FINISH_BLOOD    0x11F40
#define EMBRYO_ESP_STOMP_SPLAT_A        0x00081FA0
#define EMBRYO_ESP_STOMP_SPLAT_B        0x000817D0
#define EMBRYO_ESP_SPLAT_DRIP           0x000805F4
#define EMBRYO_ESP_FIRE_DEATH_BASE      0x05040000
#define EMBRYO_ESP_ACID_DEATH_BASE      0x040F0000
#define EMBRYO_ESP_ELEM_DEATH_PARAM     0xC18
#define EMBRYO_ESP_PL_BURST_A           0x213E8
#define EMBRYO_ESP_PL_BURST_B           0x21000
#define EMBRYO_ESP_PL_BURST_SPRAY_BASE  0x400
#define EMBRYO_PL_SFX_STRUGGLE          0x04000001

#define EMBRYO_RUMBLE_LATCH_MAG         0x50
#define EMBRYO_RUMBLE_GRAPPLE_MAG       0x64
#define EMBRYO_RUMBLE_BITE_MAG          0x96
#define EMBRYO_RUMBLE_KILL_RAMP_MAG     0xC8
#define EMBRYO_RUMBLE_KILL_RAMP_END     0x64
#define EMBRYO_RUMBLE_KILL_HOLD_DUR     0x50
#define EMBRYO_RUMBLE_KILL_HOLD_MAG     0x8C
#define EMBRYO_RUMBLE_KILL_PEAK_MAG     0xFA
#define EMBRYO_RUMBLE_KILL_END_DUR      0x5A
#define EMBRYO_RUMBLE_KILL_END_DELAY    0x87
#define EMBRYO_RUMBLE_KILL_S4_DELAY     12
#define EMBRYO_RUMBLE_KILL_L4_DELAY     16
#define EMBRYO_RUMBLE_KILL_S5_DELAY     18
#define EMBRYO_RUMBLE_KILL_L5_DELAY     20
#define EMBRYO_RUMBLE_KILL_S6_DELAY     22
#define EMBRYO_RUMBLE_KILL_L6_DELAY     26
#define EMBRYO_RUMBLE_KILL_S7_DELAY     29
#define EMBRYO_RUMBLE_KILL_L7_DELAY     31
#define EMBRYO_RUMBLE_KILL_RAMP_DUR     20
#define EMBRYO_RUMBLE_KILL_RAMP_DELAY   37
#define EMBRYO_RUMBLE_KILL_S8_DELAY     41
#define EMBRYO_RUMBLE_KILL_S9_DELAY     48
#define EMBRYO_RUMBLE_KILL_HOLD_DELAY   55
#define EMBRYO_RUMBLE_KILL_S11_DELAY    70
#define EMBRYO_RUMBLE_KILL_PEAK1_DUR    15
#define EMBRYO_RUMBLE_KILL_PEAK1_DELAY  75
#define EMBRYO_RUMBLE_KILL_S12_DELAY    90
#define EMBRYO_RUMBLE_KILL_PEAK2_DUR    10
#define EMBRYO_RUMBLE_KILL_PEAK2_DELAY  95
#define EMBRYO_RAND_YAW_STEP            16

/* Movement, emerge, stalk, splat, and dissolve parameters */
#define EMBRYO_STOMP_DIST_U             0x190U
#define EMBRYO_WRITHE_WAIT_BASE         0x1E
#define EMBRYO_WRITHE_TURN_SLOW         0x20
#define EMBRYO_WRITHE_ACCEL_STEP        0x0A
#define EMBRYO_WRITHE_VEL_LIMIT         0x65
#define EMBRYO_WRITHE_VEL_CRUISE        0x64
#define EMBRYO_STALK_DECEL_TURN         0x40
#define EMBRYO_STALK_WAIT_BASE          0x3C
#define EMBRYO_STALK_LUNGE_DIST_U       0x9C4U
#define EMBRYO_STALK_RESUME_VEL         0x50
#define EMBRYO_STALK_LUNGE_VEL          0x64

#define EMBRYO_EMERGE_INIT_TINT         0xC0C0C0
#define EMBRYO_EMERGE_TINT_STEP         0xFFFEFEFF
#define EMBRYO_EMERGE_START_TIMER       30
#define EMBRYO_EMERGE_PUSH_FRAMES       90
#define EMBRYO_EMERGE_SHOW_FRAME        60
#define EMBRYO_EMERGE_PUSH_VY_BASE      60
#define EMBRYO_EMERGE_PUSH_VZ_HALF      0x40
#define EMBRYO_EMERGE_FALL_ACCEL        30
#define EMBRYO_EMERGE_GROW_BASE_TICKS   120
#define EMBRYO_EMERGE_GROW_SCALE_BASE   18
#define EMBRYO_EMERGE_GROW_SCALE_AMP    30
#define EMBRYO_EMERGE_GROW_ANIM_TICK    60
#define EMBRYO_EMERGE_GROW_FADE_TICK    90
#define EMBRYO_EMERGE_GROW_JITTER_HALF  16
#define EMBRYO_EMERGE_END_VEL_X         80

#define EMBRYO_SPLAT_SLIDE_DECEL        20
#define EMBRYO_SPLAT_ANIM_TICK_1        30
#define EMBRYO_SPLAT_ANIM_TICK_2        60
#define EMBRYO_SPLAT_DRIP_XZ_OFS        0x40
#define EMBRYO_SPLAT_DRIP_Y_OFS         200
#define EMBRYO_SPLAT_SCALE_XZ_STEP      10
#define EMBRYO_SPLAT_SCALE_Y_STEP       40
#define EMBRYO_SPLAT_MIN_ALPHA          0x20
#define EMBRYO_SPLAT_TINT_DEC           0xFFFEFFFF
#define EMBRYO_SPLAT_SHADOW_R_MASK      RE2_BE4(0x00FF0000)
#define EMBRYO_SPLAT_SHADOW_R_MIN       RE2_BE4(0x00200000)
#define EMBRYO_SPLAT_SHADOW_R_DEC       RE2_BE4(0x00040000)
#define EMBRYO_SPLAT_SHADOW_GB_INC      RE2_BE4(0x03000300)
#define EMBRYO_SPLAT_SHADOW_RAD_STEP    10
#define EMBRYO_SPLAT_FLOOR_SNAP_STEP    100

#define EMBRYO_DISSOLVE_START_TICK      0x1F
#define EMBRYO_DISSOLVE_TINT_INIT_DEC   0x103010
#define EMBRYO_DISSOLVE_TINT_RB_DEC     0x10001
#define EMBRYO_DISSOLVE_TINT_G_MASK     0xFF00
#define EMBRYO_DISSOLVE_TINT_G_DEC      0x100
#define EMBRYO_DISSOLVE_TINT_RGB_MASK   0xFFFFFF
#define EMBRYO_DISSOLVE_SHADOW_R_MASK   RE2_BE4(0xFF0000)
#define EMBRYO_DISSOLVE_SHADOW_R_DEC    RE2_BE4(0x10000)
#define EMBRYO_DISSOLVE_SHADOW_HI_MASK  RE2_BE4(0xFF000000)
#define EMBRYO_DISSOLVE_SHADOW_GB_DEC   RE2_BE4(0x02000200)

#define EMBRYO_PL_GIB_PARAM             0x40
#define EMBRYO_PL_GIB_TINT              0x101010
#define EMBRYO_PL_BURST_SPRAY_END_F     0x0F
#define EMBRYO_PL_BURST_EXTRA_F1        0x2D
#define EMBRYO_PL_BURST_EXTRA_F2        0x30

typedef enum EmbryoLatchStep {
    EMBRYO_LATCH_INIT         = 0,
    EMBRYO_LATCH_CLIMB_TORSO  = 1,
    EMBRYO_LATCH_CLING_INIT   = 2,
    EMBRYO_LATCH_CLING        = 3,
    EMBRYO_LATCH_GRAPPLE_INIT = 4,
    EMBRYO_LATCH_GRAPPLE_LOCK = 5,
    EMBRYO_LATCH_CLIMB_HEAD   = 6,
    EMBRYO_LATCH_BITE_INIT    = 7,
    EMBRYO_LATCH_BITE         = 8,
    EMBRYO_LATCH_DETACH       = 9,
    EMBRYO_LATCH_FALL         = 10,
    EMBRYO_LATCH_KILL_INIT    = 11,
    EMBRYO_LATCH_KILL_BURROW  = 12,
    EMBRYO_LATCH_KILL_TRIGGER = 13,
    EMBRYO_LATCH_KILL_DONE    = 14
} EmbryoLatchStep;

typedef enum EmbryoWritheStep {
    EMBRYO_WRITHE_INIT         = 0,
    EMBRYO_WRITHE_DECEL        = 1,
    EMBRYO_WRITHE_WAIT         = 2,
    EMBRYO_WRITHE_SLITHER_INIT = 3,
    EMBRYO_WRITHE_ACCEL        = 4
} EmbryoWritheStep;

typedef enum EmbryoEmergeStep {
    EMBRYO_EMERGE_INIT      = 0,
    EMBRYO_EMERGE_PUSH      = 1,
    EMBRYO_EMERGE_DROP_INIT = 2,
    EMBRYO_EMERGE_FALL      = 3,
    EMBRYO_EMERGE_GROW_INIT = 4,
    EMBRYO_EMERGE_GROW      = 5
} EmbryoEmergeStep;

typedef enum EmbryoStalkStep {
    EMBRYO_STALK_INIT  = 0,
    EMBRYO_STALK_DECEL = 1,
    EMBRYO_STALK_WAIT  = 2,
    EMBRYO_STALK_LUNGE = 3
} EmbryoStalkStep;

typedef enum EmbryoSplatStep {
    EMBRYO_SPLAT_INIT    = 0,
    EMBRYO_SPLAT_SLIDE   = 1,
    EMBRYO_SPLAT_FLATTEN = 2,
    EMBRYO_SPLAT_DONE    = 3
} EmbryoSplatStep;

typedef enum EmbryoDissolveStep {
    EMBRYO_DISSOLVE_INIT = 0,
    EMBRYO_DISSOLVE_FADE = 1,
    EMBRYO_DISSOLVE_FREE = 2
} EmbryoDissolveStep;

typedef enum EmbryoPlLatchedStep {
    EMBRYO_PL_LATCH_STRUGGLE_INIT = 0,
    EMBRYO_PL_LATCH_STRUGGLE      = 1,
    EMBRYO_PL_LATCH_SHAKEOFF_INIT = 2,
    EMBRYO_PL_LATCH_SHAKEOFF      = 3,
    EMBRYO_PL_LATCH_AGONY_INIT    = 4,
    EMBRYO_PL_LATCH_AGONY         = 5,
    EMBRYO_PL_LATCH_HEAD_INIT     = 6,
    EMBRYO_PL_LATCH_HEAD          = 7,
    EMBRYO_PL_LATCH_BURST_INIT    = 8,
    EMBRYO_PL_LATCH_BURST         = 9,
    EMBRYO_PL_LATCH_DEAD          = 10
} EmbryoPlLatchedStep;

typedef struct {
    u8 raw[4];
} EmbryoSfxTable;
typedef union {
    s32 w;
    struct { RE2_BE_PAIR(s16 hi, s16 lo); } h;
} EmbryoSplit32;
typedef struct {
    s16 ofs_x;
    s16 ofs_z;
    u16 radius_x;
    u16 radius_z;
    s16 x;
    s16 y;
    s16 z;
    u8 active;
    s16 ry;
    RE2_PTR_CELL(void) anchor_ptr;
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } color;
} EmbryoShadowSlot;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0xF8];
    s32 gib_param;
    s32 gib_tint;
    u8 pad138[0x40];
} EmbryoPlayerLatchedPart;
typedef struct GEmbryoAttackActor {
    u32 flags;
    Re2RoutineState state;
    u8 pad_08[0xC];
    u8 world_mtx[0x14];
    EmbryoSplit32 pos_x;
    s32 pos_y;
    EmbryoSplit32 pos_z;
    u8 pad_34[0x32];
    s16 yaw;
    u8 pad_68[0x13A];
    s8 floor_no;
    u8 pad_1A3[0x3D];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad_1E6[2];
    Re2RoutineState anim_state;
    u8 pad_1EC[6];
    s16 life;
    s16 timer_a;
    Re2I16 timer_b;
    u8 pad_1F8[0xE];
    s8 phase_a;
    s8 phase_b;
    RE2_PTR_CELL(EmbryoShadowSlot) shadow_slot;
    u8 pad_20C[6];
    s16 scale_factor;
    u8 pad_214[0x10];
    s32 grapple_anim_a;
    s32 grapple_anim_b;
    u8 pad_22C[8];
    RE2_PTR_CELL(void) parts;
    u8 pad_238[0x24];
    s8 shadow_flags;
    u8 pad_25D;
    s16 floor_y;
    u8 pad_260[0xE];
    Re2I8 hit_zone;
    u8 damage_cnt;
    u8 pad_270[0x1C];
    u32 dist_to_player;
    u8 pad_290[0x34];
    u16 orbit_angle;
    s16 struggle_hp;
    u16 latch_flags;
} GEmbryoAttackActor;

typedef void (*EmbryoStateFn)(void *, s32, s32);

extern s32 g_player_state_word;
extern u8 g_game_state[];
extern EmbryoSfxTable k_g_embryo_latch_angle_tbl;
typedef void (*k_g_embryo_die_weapon_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_g_embryo_die_weapon_tbl_PcFn) k_g_embryo_die_weapon_tbl[];
extern s32 k_g_embryo_pl_latched_tbl;
extern s32 k_g_embryo_pl_death_tbl;

extern void actor_apply_local_vel_yz(GEmbryoAttackActor *, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern u32 actor_rand_u8(void);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern void gte_apply_matrix_sv_asm(void *, Re2SVec *, Re2SVec *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void gte_rot_matrix_yxz(Re2SVec *, Re2Matrix *);
extern void em_mgr_free_enemy(Re2Actor *);
extern void mirror_post_pass_noop(void);
extern void sndmgr_queue_sfx_3d(s32, s32 *);
s32 g_embryo_read_struggle_input(void);
void g_embryo_set_orbit_pos(void *actor, s16 radius, s16 angle);

void g_embryo_latch_update(GEmbryoAttackActor *work, s32 anim_bank_a, s32 anim_bank_b) {
    s32 ox, oz;
    Re2SVec sv;
    s32 pad[8];
    EmbryoSfxTable tbl;

    tbl = k_g_embryo_latch_angle_tbl;
    if (work->state.bytes.routine_2 < EMBRYO_LATCH_DETACH) {
        if (((Re2GameState *)g_game_state)->ivy_global_flg & 1) {
            work->state.bytes.routine_2 = EMBRYO_LATCH_DETACH;
        }
        if (work->state.bytes.routine_2 < EMBRYO_LATCH_DETACH && (((Re2GameState *)g_game_state)->player_invuln_flg & S8_SIGN_BIT)) {
            work->state.bytes.routine_2 = EMBRYO_LATCH_DETACH;
        }
    }

    switch (work->state.bytes.routine_2) {
    case EMBRYO_LATCH_INIT:
        work->anim_state.s_word = EMBRYO_ANIM_LATCH_CLIMB;
        work->state.bytes.routine_2 = EMBRYO_LATCH_CLIMB_TORSO;
        work->orbit_angle = actor_atan2_xz(((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo, work->pos_x.h.lo, work->pos_z.h.lo);
        work->orbit_angle = (work->orbit_angle - (s16)((Re2GameState *)g_game_state)->pl_rot_y) & ANGLE_MASK;
        work->timer_a = EMBRYO_LATCH_ORBIT_SPIN_BASE - ((actor_rand_u8() & 1) << 7);
        work->struggle_hp = (actor_rand_u8() & BIT_MASK_6) + EMBRYO_LATCH_STRUGGLE_HP_BASE;
        work->latch_flags &= EMBRYO_LATCH_FLAG_CLEAR;
        work->damage_cnt |= S8_SIGN_BIT;
        pad_rumble_add_large(8, EMBRYO_RUMBLE_LATCH_MAG, 0);
    case EMBRYO_LATCH_CLIMB_TORSO:
        {
            s32 diff;
            skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_MED);
            g_embryo_set_orbit_pos(work, EMBRYO_LATCH_ORBIT_RADIUS, work->orbit_angle + (s16)((Re2GameState *)g_game_state)->pl_rot_y);
            work->orbit_angle += work->timer_a;
            actor_turn_toward_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
            {
                s32 y = work->pos_y;
                work->pos_y = y - EMBRYO_LATCH_CLIMB_STEP_Y;
                y -= EMBRYO_LATCH_TORSO_TARGET_OFS;
                diff = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork)[0].world_y.w - y;
            }
            if (diff < 0) {
                diff = -diff;
            }
            if ((u16)diff < EMBRYO_LATCH_TORSO_TOL_U) {
                work->state.bytes.routine_2 = EMBRYO_LATCH_CLING_INIT;
            }
        }
        break;
    case EMBRYO_LATCH_CLING_INIT:
        work->state.bytes.routine_2 = EMBRYO_LATCH_CLING;
        work->timer_a = (actor_rand_u8() & BIT_MASK_5) + EMBRYO_LATCH_CLING_TIME_BASE;
        work->timer_b.u = 4;
        work->phase_a = 7;
        work->phase_b = 8;
    case EMBRYO_LATCH_CLING:
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_MED);
        g_embryo_set_orbit_pos(work, EMBRYO_LATCH_ORBIT_RADIUS, work->orbit_angle + (s16)((Re2GameState *)g_game_state)->pl_rot_y);
        actor_turn_toward_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
        if (--work->timer_a == -1) {
            work->state.bytes.routine_2 = EMBRYO_LATCH_GRAPPLE_INIT;
        }
        work->pos_y -= 3;
        work->orbit_angle += work->timer_b.u;
        work->timer_b.u += work->phase_b;
        if (--work->phase_a == -1) {
            work->phase_a = BIT_MASK_4;
            work->phase_b *= -1;
        }
        work->struggle_hp -= g_embryo_read_struggle_input() * EMBRYO_LATCH_STRUGGLE_STEP;
        if (work->struggle_hp < 0) {
            work->state.bytes.routine_2 = EMBRYO_LATCH_DETACH;
            work->yaw += ANGLE_180;
        }
        break;
    case EMBRYO_LATCH_GRAPPLE_INIT:
        work->timer_a = (actor_rand_u8() & BIT_MASK_4) + EMBRYO_LATCH_GRAPPLE_TIME_BASE;
        work->state.bytes.routine_2 = EMBRYO_LATCH_GRAPPLE_LOCK;
        if (actor_rand_u8() & 1) {
            sndmgr_queue_actor_sfx(1, work);
        }
        work->phase_b = 0;
        pad_rumble_add_large(8, EMBRYO_RUMBLE_GRAPPLE_MAG, 0);
    case EMBRYO_LATCH_GRAPPLE_LOCK:
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_MED);
        if (--work->timer_a == -1) {
            if ((u8)((Re2GameState *)g_game_state)->pl_routine_0 != 5) {
                ((Re2GameState *)g_game_state)->pl_routine_0 = 5;
                ((Re2GameState *)g_game_state)->pl_r_no_1 = 0;
                ((Re2GameState *)g_game_state)->player_routine_2 = 0;
            }
            RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, void, work);
            ((Re2GameState *)g_game_state)->player_grapple_anim_a = work->grapple_anim_a;
            ((Re2GameState *)g_game_state)->player_grapple_anim_b = work->grapple_anim_b;
            work->phase_b = EMBRYO_LATCH_LOCK_PHASE_INIT;
        }
        if (work->phase_b & S8_SIGN_BIT) {
            work->phase_b--;
            if (!(work->phase_b & BIT_MASK_7)) {
                work->state.bytes.routine_2 = EMBRYO_LATCH_CLIMB_HEAD;
            }
        }
        g_embryo_set_orbit_pos(work, EMBRYO_LATCH_ORBIT_RADIUS, work->orbit_angle + (s16)((Re2GameState *)g_game_state)->pl_rot_y);
        actor_turn_toward_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
        work->struggle_hp -= g_embryo_read_struggle_input() * EMBRYO_LATCH_STRUGGLE_STEP;
        if (work->struggle_hp < 0) {
            work->state.bytes.routine_2 = EMBRYO_LATCH_DETACH;
            work->yaw += ANGLE_180;
        }
        break;
    case EMBRYO_LATCH_CLIMB_HEAD:
        {
            u32 ang;
            s32 diff;
            work->timer_b.u = EMBRYO_LATCH_HEAD_ANGLE_STEP;
            ang = (EMBRYO_LATCH_HEAD_ANGLE_REF - work->orbit_angle) & ANGLE_MASK;
            if (ang < EMBRYO_LATCH_HEAD_SNAP_TOL_U) {
                work->timer_b.u = 0;
                work->orbit_angle = ANGLE_45;
            }
            work->orbit_angle -= work->timer_b.u;
            if (ang < EMBRYO_LATCH_HEAD_ANGLE_WRAP_U) {
                work->orbit_angle += work->timer_b.u * 2;
            }
            work->pos_y -= EMBRYO_LATCH_HEAD_CLIMB_Y;
            diff = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork)[8].world_y.w - work->pos_y;
            if (diff < 0) {
                diff = -diff;
            }
            if ((u16)diff < EMBRYO_LATCH_HEAD_TOL_U) {
                work->state.bytes.routine_2 = EMBRYO_LATCH_BITE_INIT;
            }
            g_embryo_set_orbit_pos(work, EMBRYO_LATCH_ORBIT_RADIUS, work->orbit_angle + (s16)((Re2GameState *)g_game_state)->pl_rot_y);
            actor_turn_toward_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
            work->struggle_hp -= g_embryo_read_struggle_input() * EMBRYO_LATCH_STRUGGLE_STEP;
            if (work->struggle_hp < 0) {
                work->state.bytes.routine_2 = EMBRYO_LATCH_DETACH;
                work->yaw += ANGLE_180;
            }
        }
        break;
    case EMBRYO_LATCH_BITE_INIT:
        work->anim_state.s_word = EMBRYO_ANIM_LATCH_BITE;
        work->state.bytes.routine_2 = EMBRYO_LATCH_BITE;
        work->timer_a = (actor_rand_u8() & BIT_MASK_4) + EMBRYO_LATCH_BITE_TIME_BASE;
        if (--work->life < 0) {
            work->latch_flags |= 1;
        }
        if (pl_apply_damage(EMBRYO_LATCH_BITE_DAMAGE, 0) == 2) {
            work->state.bytes.routine_2 = EMBRYO_LATCH_KILL_INIT;
            ((Re2GameState *)g_game_state)->sys_flags |= EMBRYO_PL_FLAG_LATCH_KILL;
            ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
            break;
        }
    case EMBRYO_LATCH_BITE:
        {
            skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_MED);
            ox = ((Re2GameState *)g_game_state)->player_pos_x.w;
            ((Re2GameState *)g_game_state)->player_pos_x.w = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork)[8].world_x.w;
            oz = ((Re2GameState *)g_game_state)->player_pos_z.w;
            ((Re2GameState *)g_game_state)->player_pos_z.w = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork)[8].world_z.w;
            g_embryo_set_orbit_pos(work, EMBRYO_LATCH_BITE_RADIUS, work->orbit_angle + (s16)((Re2GameState *)g_game_state)->pl_rot_y);
            ((Re2GameState *)g_game_state)->player_pos_x.w = ox;
            ((Re2GameState *)g_game_state)->player_pos_z.w = oz;
            actor_turn_toward_xz(work, ox, oz, ANGLE_90);
            if (--work->timer_a == -1) {
                work->state.bytes.routine_2 = EMBRYO_LATCH_DETACH;
                work->yaw += ANGLE_180;
            }
            if (!(work->timer_a & 3) && work->timer_a >= EMBRYO_LATCH_BITE_BLOOD_MIN_T) {
                Re2PartsWork *p = RE2_PTR_GET(work->parts, Re2PartsWork);
                sv.vx = EMBRYO_BLOOD_OFS_X;
                sv.vy = EMBRYO_BLOOD_OFS_Y;
                sv.vz = 0;
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + EMBRYO_ESP_BLOOD_PARAM_SM) | EMBRYO_ESP_BLOOD_SEQ_1, (s16)(work->yaw - (((actor_rand_u8() & BYTE_MASK) * 4) - EMBRYO_BLOOD_YAW_BASE)), p[3].world_mtx, &sv);
            }
            if (!(work->timer_a & 7)) {
                sndmgr_queue_actor_sfx(tbl.raw[actor_rand_u8() & 3], work);
                pad_rumble_add_small((actor_rand_u8() & 1) + 1, actor_rand_u8() & 3);
                pad_rumble_add_large((actor_rand_u8() & 3) + 2, EMBRYO_RUMBLE_BITE_MAG, actor_rand_u8() & 3);
            }
        }
        break;
    case EMBRYO_LATCH_DETACH:
        work->vel_y = EMBRYO_LATCH_DETACH_VEL_Y;
        work->vel_x = EMBRYO_LATCH_DETACH_VEL_X;
        work->state.bytes.routine_2 = EMBRYO_LATCH_FALL;
        work->vel_z = 0;
        work->timer_a = 0;
        work->anim_state.s_word = EMBRYO_ANIM_DETACH;
        work->yaw = (work->yaw + EMBRYO_LATCH_DETACH_YAW_OFS) - ((actor_rand_u8() & BYTE_MASK) * 2);
        if (work->latch_flags & 1) {
            u32 r = actor_rand_u8();
            u16 vy = ((Re2GameState *)g_game_state)->pl_rot_y;
            work->vel_y = EMBRYO_LATCH_DIE_DETACH_VEL_Y;
            work->vel_x = EMBRYO_LATCH_DIE_DETACH_VEL_X;
            work->yaw = vy - (((r & BYTE_MASK) * 2) + ANGLE_22_5);
        }
        if (!(((Re2GameState *)g_game_state)->player_invuln_flg & S8_SIGN_BIT)) {
            u8 st = (u8)((Re2GameState *)g_game_state)->pl_routine_0;
            if ((st | ((RE2_PTR_ADDR(work) << 1) & 1U)) == 5) {
                ((Re2GameState *)g_game_state)->player_routine_2 = 2;
                if (st == 5) {
                    goto c9_done;
                }
            }
            ((Re2GameState *)g_game_state)->pl_routine_0 = 5;
            ((Re2GameState *)g_game_state)->pl_r_no_1 = 0;
            ((Re2GameState *)g_game_state)->player_routine_2 = 2;
            RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, void, work);
            ((Re2GameState *)g_game_state)->player_grapple_anim_a = work->grapple_anim_a;
            ((Re2GameState *)g_game_state)->player_grapple_anim_b = work->grapple_anim_b;
        c9_done:;
        }
        ((Re2GameState *)g_game_state)->ivy_global_flg |= 1;
        work->damage_cnt &= BIT_MASK_7;
    case EMBRYO_LATCH_FALL:
        if (work->anim_state.bytes.routine_1 == 1) {
            ((Re2GameState *)g_game_state)->ivy_global_flg &= EMBRYO_PL_STATUS_CLEAR;
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_MED);
        actor_apply_local_vel_yz(work, 0, 0);
        work->vel_y += work->timer_a * EMBRYO_LATCH_FALL_GRAV_STEP;
        work->timer_a++;
        if (work->floor_y < work->pos_y) {
            work->pos_y = work->floor_y;
            work->state.s_word = RE2_RTN_MOVE_1;
            if (work->latch_flags & 1) {
                work->state.s_word = EMBRYO_RTN_DIE_FALL;
                work->hit_zone.s = 0;
            }
        }
        break;
    case EMBRYO_LATCH_KILL_INIT:
        work->anim_state.s_word = EMBRYO_ANIM_KILL_BURROW;
        work->state.bytes.routine_2 = EMBRYO_LATCH_KILL_BURROW;
        work->timer_a = EMBRYO_KILL_DURATION;
        work->timer_b.u = EMBRYO_KILL_START_RADIUS;
        ((Re2GameState *)g_game_state)->pl_hp = -1;
        ((Re2GameState *)g_game_state)->player_routine_2 = 4;
        ((Re2GameState *)g_game_state)->player_invuln_flg |= S8_SIGN_BIT;
        work->pos_y -= EMBRYO_KILL_START_Y_OFS;
        RE2_PTR_GET(work->parts, Re2PartsWork)[2].flags |= EMBRYO_PART_FLAG_HIDDEN;
        RE2_PTR_GET(work->parts, Re2PartsWork)[3].flags |= EMBRYO_PART_FLAG_HIDDEN;
        work->scale_factor = FX_ONE;
        work->flags |= EMBRYO_ACTOR_FLAG_NO_COL;
        pad_rumble_add_small(2, 0);
        pad_rumble_add_large(3, EMBRYO_RUMBLE_BITE_MAG, 0);
        pad_rumble_add_small(1, 3);
        pad_rumble_add_large(2, EMBRYO_RUMBLE_BITE_MAG, 5);
        pad_rumble_add_small(2, 7);
        pad_rumble_add_large(4, EMBRYO_RUMBLE_BITE_MAG, 9);
        pad_rumble_add_small(3, EMBRYO_RUMBLE_KILL_S4_DELAY);
        pad_rumble_add_large(2, EMBRYO_RUMBLE_BITE_MAG, EMBRYO_RUMBLE_KILL_L4_DELAY);
        pad_rumble_add_small(2, EMBRYO_RUMBLE_KILL_S5_DELAY);
        pad_rumble_add_large(4, EMBRYO_RUMBLE_BITE_MAG, EMBRYO_RUMBLE_KILL_L5_DELAY);
        pad_rumble_add_small(1, EMBRYO_RUMBLE_KILL_S6_DELAY);
        pad_rumble_add_large(3, EMBRYO_RUMBLE_BITE_MAG, EMBRYO_RUMBLE_KILL_L6_DELAY);
        pad_rumble_add_small(3, EMBRYO_RUMBLE_KILL_S6_DELAY);
        pad_rumble_add_large(3, EMBRYO_RUMBLE_BITE_MAG, EMBRYO_RUMBLE_KILL_L7_DELAY);
        pad_rumble_add_small(3, EMBRYO_RUMBLE_KILL_S7_DELAY);
        pad_rumble_add_ramp(EMBRYO_RUMBLE_KILL_RAMP_DUR, EMBRYO_RUMBLE_KILL_RAMP_MAG, EMBRYO_RUMBLE_KILL_RAMP_END, EMBRYO_RUMBLE_KILL_RAMP_DELAY);
        pad_rumble_add_small(2, EMBRYO_RUMBLE_KILL_RAMP_DELAY);
        pad_rumble_add_small(3, EMBRYO_RUMBLE_KILL_S8_DELAY);
        pad_rumble_add_small(3, EMBRYO_RUMBLE_KILL_S9_DELAY);
        pad_rumble_add_small(2, EMBRYO_RUMBLE_KILL_HOLD_DELAY);
        pad_rumble_add_large(EMBRYO_RUMBLE_KILL_HOLD_DUR, EMBRYO_RUMBLE_KILL_HOLD_MAG, EMBRYO_RUMBLE_KILL_HOLD_DELAY);
        pad_rumble_add_small(5, EMBRYO_RUMBLE_KILL_S11_DELAY);
        pad_rumble_add_large(EMBRYO_RUMBLE_KILL_PEAK1_DUR, EMBRYO_RUMBLE_KILL_PEAK_MAG, EMBRYO_RUMBLE_KILL_PEAK1_DELAY);
        pad_rumble_add_small(3, EMBRYO_RUMBLE_KILL_S12_DELAY);
        pad_rumble_add_large(EMBRYO_RUMBLE_KILL_PEAK2_DUR, EMBRYO_RUMBLE_KILL_PEAK_MAG, EMBRYO_RUMBLE_KILL_PEAK2_DELAY);
        pad_rumble_add_ramp(EMBRYO_RUMBLE_KILL_END_DUR, EMBRYO_RUMBLE_KILL_RAMP_MAG, 0, EMBRYO_RUMBLE_KILL_END_DELAY);
    case EMBRYO_LATCH_KILL_BURROW:
        {
            work->scale_factor -= EMBRYO_KILL_SHRINK_STEP;
            skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
            ox = ((Re2GameState *)g_game_state)->player_pos_x.w;
            ((Re2GameState *)g_game_state)->player_pos_x.w = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork)[8].world_x.w;
            oz = ((Re2GameState *)g_game_state)->player_pos_z.w;
            ((Re2GameState *)g_game_state)->player_pos_z.w = RE2_PTR_GET(((Re2GameState *)g_game_state)->player_parts, Re2PartsWork)[8].world_z.w;
            g_embryo_set_orbit_pos(work, work->timer_b.u, work->orbit_angle + (s16)((Re2GameState *)g_game_state)->pl_rot_y);
            ((Re2GameState *)g_game_state)->player_pos_x.w = ox;
            ((Re2GameState *)g_game_state)->player_pos_z.w = oz;
            actor_turn_toward_xz(work, ox, oz, ANGLE_90);
            if (--work->timer_a == -1) {
                work->state.bytes.routine_2 = EMBRYO_LATCH_KILL_TRIGGER;
            }
            if (!(work->timer_a & 3)) {
                Re2PartsWork *p = RE2_PTR_GET(work->parts, Re2PartsWork);
                sv.vx = EMBRYO_BLOOD_OFS_X;
                sv.vy = EMBRYO_BLOOD_OFS_Y;
                sv.vz = 0;
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + EMBRYO_ESP_BLOOD_PARAM_LG) | EMBRYO_ESP_BLOOD_SEQ_1, (s16)(work->yaw - (((actor_rand_u8() & BYTE_MASK) * 4) - EMBRYO_BLOOD_YAW_BASE)), p[3].world_mtx, &sv);
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + EMBRYO_ESP_BLOOD_PARAM_SM) | EMBRYO_ESP_BLOOD_SEQ_1, (s16)(work->yaw - (((actor_rand_u8() & BYTE_MASK) * 4) - EMBRYO_BLOOD_YAW_BASE)), p[3].world_mtx, &sv);
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + EMBRYO_ESP_BLOOD_PARAM_SM) | EMBRYO_ESP_BLOOD_SEQ_1, (s16)(work->yaw - (((actor_rand_u8() & BYTE_MASK) * 4) - EMBRYO_BLOOD_YAW_BASE)), p[3].world_mtx, &sv);
                if (work->timer_a < EMBRYO_KILL_FINAL_BLOOD_TIMER) {
                    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + EMBRYO_ESP_BLOOD_PARAM_MD) | EMBRYO_ESP_BLOOD_SEQ_3, (s16)(work->yaw - (((actor_rand_u8() & BYTE_MASK) * 4) - EMBRYO_BLOOD_YAW_BASE)), p[3].world_mtx, &sv);
                }
            }
            if (!(work->timer_a & 7)) {
                sndmgr_queue_actor_sfx(tbl.raw[actor_rand_u8() & 3], work);
            }
            if (work->timer_a == EMBRYO_KILL_PHASE2_TIMER) {
                ((Re2GameState *)g_game_state)->player_routine_2 = 6;
                RE2_PTR_GET(work->parts, Re2PartsWork)[1].flags |= EMBRYO_PART_FLAG_HIDDEN;
                sndmgr_queue_actor_sfx(4, work);
            }
            if (work->timer_a < EMBRYO_KILL_PHASE2_TIMER) {
                work->timer_b.u -= 2;
                work->pos_y += 5;
            }
            if (work->timer_a == 5) {
                s32 i;
                Re2PartsWork *p = RE2_PTR_GET(work->parts, Re2PartsWork);
                Re2PartsWork *p2;
                sv.vx = EMBRYO_BLOOD_OFS_X;
                sv.vy = EMBRYO_BLOOD_OFS_Y;
                sv.vz = 0;
                esp_spawn_basic(EMBRYO_ESP_KILL_FINISH_BLOOD, (s16)(work->yaw + ANGLE_180), p[3].world_mtx, &sv);
                p2 = RE2_PTR_GET(work->parts, Re2PartsWork);
                for (i = EMBRYO_KILL_PART_COUNT; i != 0; i--) {
                    p2->flags |= EMBRYO_PART_FLAG_HIDDEN;
                    p2++;
                }
                sndmgr_queue_actor_sfx(4, work);
            }
        }
        break;
    case EMBRYO_LATCH_KILL_TRIGGER:
        work->state.bytes.routine_2 = EMBRYO_LATCH_KILL_DONE;
        g_player_state_word = EMBRYO_PL_RTN_BURST;
        break;
    case EMBRYO_LATCH_KILL_DONE:
        break;
    }
}

s32 g_embryo_read_struggle_input(void) {
    s32 score = (((Re2GameState *)g_game_state)->pad_trig_18268 & EMBRYO_STRUGGLE_PAD_MASK) != 0;
    if (((Re2GameState *)g_game_state)->hud_flg & 2) {
        score += 3;
    }
    return score;
}

void g_embryo_writhe_check(void) {

}

void g_embryo_writhe_update(GEmbryoAttackActor *work, s32 anim_bank_a, s32 anim_bank_b) {
    if (work->dist_to_player < EMBRYO_STOMP_DIST_U && (((Re2GameState *)g_game_state)->hud_flg & 6)) {
        work->state.word = EMBRYO_RTN_DIE_STOMP;
        work->hit_zone.s = 0;
        work->vel_x = 0;
        esp_spawn_basic(EMBRYO_ESP_STOMP_SPLAT_A, (actor_rand_u8() & BYTE_MASK) << 4, work->world_mtx, 0);
        esp_spawn_basic(EMBRYO_ESP_STOMP_SPLAT_B, (actor_rand_u8() & BYTE_MASK) << 4, work->world_mtx, 0);
        esp_spawn_basic(EMBRYO_ESP_STOMP_SPLAT_B, (actor_rand_u8() & BYTE_MASK) << 4, work->world_mtx, 0);
        work->anim_state.word = (RE2_BE4(((actor_rand_u8() & 7) << 16)) + EMBRYO_ANIM_SPLAT_BASE);
        work->timer_a = 0;
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, EMBRYO_RUMBLE_LATCH_MAG, 0);
        return;
    }

    switch (work->state.bytes.routine_2) {
    case EMBRYO_WRITHE_INIT:
        work->anim_state.word = EMBRYO_ANIM_WRITHE;
        work->state.bytes.routine_2 = EMBRYO_WRITHE_DECEL;
        work->timer_a = 0;
    case EMBRYO_WRITHE_DECEL:
        actor_turn_toward_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_22_5);
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
        actor_apply_local_vel_xz(work, 0);
        work->vel_x -= work->timer_a * 2;
        work->timer_a++;
        if (work->vel_x < 0) {
            work->state.bytes.routine_2 = EMBRYO_WRITHE_WAIT;
            work->timer_a = (actor_rand_u8() & BIT_MASK_5) + EMBRYO_WRITHE_WAIT_BASE;
            work->phase_a = 0;
        }
        break;
    case EMBRYO_WRITHE_WAIT:
        work->phase_a = 0;
        if (actor_calc_turn_step_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_45) != 0) {
            work->phase_a = 1;
        }
        if (actor_calc_turn_step_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, EMBRYO_WRITHE_TURN_SLOW) == 0) {
            work->phase_a = 0;
        }
        if (work->phase_a != 0) {
            actor_turn_toward_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_11_25);
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
        if (--work->timer_a == -1) {
            work->state.bytes.routine_2 = EMBRYO_WRITHE_SLITHER_INIT;
            if (actor_rand_u8() & 1) {
                work->state.sbytes.routine_1 = 1;
                work->state.bytes.routine_2 = 0;
            }
        }
        break;
    case EMBRYO_WRITHE_SLITHER_INIT:
        work->anim_state.word = EMBRYO_ANIM_SLITHER;
        work->state.bytes.routine_2 = EMBRYO_WRITHE_ACCEL;
        work->timer_b.s = (actor_rand_u8() & BYTE_MASK) + EMBRYO_WRITHE_WAIT_BASE;
    case EMBRYO_WRITHE_ACCEL:
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
        actor_apply_local_vel_xz(work, 0);
        actor_turn_toward_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, -8);
        work->vel_x += EMBRYO_WRITHE_ACCEL_STEP;
        if (work->vel_x >= EMBRYO_WRITHE_VEL_LIMIT) {
            work->vel_x = EMBRYO_WRITHE_VEL_CRUISE;
            work->state.word = RE2_RTN_MOVE_1;
        }
        break;
    }
}

void g_embryo_emerge_check(void) {

}

void g_embryo_emerge_update(GEmbryoAttackActor *work, s32 anim_bank_a, s32 anim_bank_b) {
    Re2SVec vec;
    Re2PartsWork *p;
    Re2PartsWork *base;
    s32 i;

    switch (work->state.bytes.routine_2) {
    case EMBRYO_EMERGE_INIT:
        work->anim_state.word = EMBRYO_ANIM_EMERGE;
        work->state.bytes.routine_2 = EMBRYO_EMERGE_PUSH;
        work->timer_a = EMBRYO_EMERGE_START_TIMER;
        work->phase_a = EMBRYO_EMERGE_PUSH_FRAMES;
        p = RE2_PTR_GET(work->parts, Re2PartsWork);
        i = EMBRYO_KILL_PART_COUNT;
        do {
            p->tint_color = EMBRYO_EMERGE_INIT_TINT;
            p++;
        } while (--i);
        sndmgr_queue_actor_sfx(7, work);
    case EMBRYO_EMERGE_PUSH:
        if (work->phase_a == EMBRYO_EMERGE_SHOW_FRAME) {
            RE2_PTR_GET(work->parts, Re2PartsWork)[1].flags &= ~EMBRYO_PART_FLAG_HIDDEN;
        }
        base = RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->boss_actor, GEmbryoAttackActor)->parts, Re2PartsWork);
        p = &base[4];
        vec.vx = work->timer_a;
        vec.vy = work->timer_a / 5 + EMBRYO_EMERGE_PUSH_VY_BASE;
        vec.vz = EMBRYO_EMERGE_PUSH_VZ_HALF - (actor_rand_u8() & BIT_MASK_7);
        gte_apply_matrix_sv_asm(&base[4].world_mtx, &vec, &vec);
        work->pos_x.w = vec.vx + p->world_x.w;
        work->pos_y = vec.vy + p->world_y.w;
        work->pos_z.w = vec.vz + p->world_z.w;
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
        work->timer_a += 5;
        if (--work->phase_a == -1) {
            work->state.bytes.routine_2 = EMBRYO_EMERGE_DROP_INIT;
        }
        break;
    case EMBRYO_EMERGE_DROP_INIT:
        work->timer_a = 0;
        work->state.bytes.routine_2 = EMBRYO_EMERGE_FALL;
        RE2_PTR_GET(work->parts, Re2PartsWork)[4].flags &= ~EMBRYO_PART_FLAG_HIDDEN;
        RE2_PTR_GET(work->parts, Re2PartsWork)[5].flags &= ~EMBRYO_PART_FLAG_HIDDEN;
        RE2_PTR_GET(work->parts, Re2PartsWork)[6].flags &= ~EMBRYO_PART_FLAG_HIDDEN;
        RE2_PTR_GET(work->parts, Re2PartsWork)[7].flags &= ~EMBRYO_PART_FLAG_HIDDEN;
        RE2_PTR_GET(work->parts, Re2PartsWork)[8].flags &= ~EMBRYO_PART_FLAG_HIDDEN;
        RE2_PTR_GET(work->parts, Re2PartsWork)[9].flags &= ~EMBRYO_PART_FLAG_HIDDEN;
        sndmgr_queue_actor_sfx(7, work);
    case EMBRYO_EMERGE_FALL:
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
        work->pos_y += work->timer_a;
        work->timer_a += EMBRYO_EMERGE_FALL_ACCEL;
        if (work->floor_y < work->pos_y) {
            work->state.bytes.routine_2 = EMBRYO_EMERGE_GROW_INIT;
            work->floor_no = 3;
            work->pos_y = work->floor_y;
            work->damage_cnt &= BIT_MASK_7;
        }
        break;
    case EMBRYO_EMERGE_GROW_INIT:
        work->anim_state.word = EMBRYO_ANIM_GROW_START;
        work->timer_a = (actor_rand_u8() & BIT_MASK_5) + EMBRYO_EMERGE_GROW_BASE_TICKS;
        work->state.bytes.routine_2 = EMBRYO_EMERGE_GROW;
        work->timer_b.s = 1;
        work->flags |= EMBRYO_ACTOR_FLAG_GROWN;
        sndmgr_queue_actor_sfx(5, work);
    case EMBRYO_EMERGE_GROW:
        work->scale_factor += EMBRYO_EMERGE_GROW_SCALE_BASE + work->timer_b.s * EMBRYO_EMERGE_GROW_SCALE_AMP;
        work->timer_b.s *= -1;
        if (work->scale_factor > FX_ONE) {
            work->scale_factor = FX_ONE;
        }
        if (work->timer_a == EMBRYO_EMERGE_GROW_ANIM_TICK) {
            work->anim_state.word = EMBRYO_ANIM_GROW_MID;
        }
        if ((work->timer_a & BIT_MASK_6) && !(actor_rand_u8() & BIT_MASK_5)) {
            sndmgr_queue_actor_sfx(5, work);
        }
        work->vel_x = EMBRYO_EMERGE_GROW_JITTER_HALF - (actor_rand_u8() & BIT_MASK_5);
        work->vel_z = EMBRYO_EMERGE_GROW_JITTER_HALF - (actor_rand_u8() & BIT_MASK_5);
        work->pos_x.w += work->vel_x;
        work->pos_z.w += work->vel_z;
        work->yaw -= (actor_rand_u8() & BYTE_MASK) - S8_SIGN_BIT;
        if (work->timer_a < EMBRYO_EMERGE_GROW_FADE_TICK) {
            i = EMBRYO_KILL_PART_COUNT;
            p = RE2_PTR_GET(work->parts, Re2PartsWork);
            do {
                p->tint_color += EMBRYO_EMERGE_TINT_STEP;
                p++;
            } while (--i);
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_FAST);
        if (--work->timer_a == -1) {
            work->state.word = RE2_RTN_MOVE_1;
            work->vel_x = EMBRYO_EMERGE_END_VEL_X;
            work->flags &= ~EMBRYO_ACTOR_FLAG_NO_COL;
        }
        if (work->dist_to_player < EMBRYO_STOMP_DIST_U && (((Re2GameState *)g_game_state)->hud_flg & 6)) {
            work->state.word = EMBRYO_RTN_DIE_STOMP;
            work->hit_zone.u = 0;
            work->vel_x = 0;
            esp_spawn_basic(EMBRYO_ESP_STOMP_SPLAT_A, (actor_rand_u8() & BYTE_MASK) << 4, &work->world_mtx, NULL);
            esp_spawn_basic(EMBRYO_ESP_STOMP_SPLAT_B, (actor_rand_u8() & BYTE_MASK) << 4, &work->world_mtx, NULL);
            esp_spawn_basic(EMBRYO_ESP_STOMP_SPLAT_B, (actor_rand_u8() & BYTE_MASK) << 4, &work->world_mtx, NULL);
            work->anim_state.word = (RE2_BE4(((actor_rand_u8() & 7) << 16)) + EMBRYO_ANIM_SPLAT_BASE);
            work->timer_a = 0;
            pad_rumble_add_small(1, 0);
            pad_rumble_add_large(5, EMBRYO_RUMBLE_LATCH_MAG, 0);
        }
        break;
    }
}

void g_embryo_stalk_check(void) {

}

void g_embryo_stalk_update(GEmbryoAttackActor *work, s32 anim_bank_a, s32 anim_bank_b) {
    if (work->dist_to_player < EMBRYO_STOMP_DIST_U && (((Re2GameState *)g_game_state)->hud_flg & 6)) {
        work->state.s_word = EMBRYO_RTN_DIE_STOMP;
        work->hit_zone.s = 0;
        work->vel_x = 0;
        esp_spawn_basic(EMBRYO_ESP_STOMP_SPLAT_A, (actor_rand_u8() & BYTE_MASK) * EMBRYO_RAND_YAW_STEP, work->world_mtx, 0);
        esp_spawn_basic(EMBRYO_ESP_STOMP_SPLAT_B, (actor_rand_u8() & BYTE_MASK) * EMBRYO_RAND_YAW_STEP, work->world_mtx, 0);
        esp_spawn_basic(EMBRYO_ESP_STOMP_SPLAT_B, (actor_rand_u8() & BYTE_MASK) * EMBRYO_RAND_YAW_STEP, work->world_mtx, 0);
        work->anim_state.s_word = (RE2_BE4(((actor_rand_u8() & 7) << 16)) + EMBRYO_ANIM_SPLAT_BASE);
        work->timer_a = 0;
        pad_rumble_add_small(1, 0);
        pad_rumble_add_large(5, EMBRYO_RUMBLE_LATCH_MAG, 0);
        return;
    }
    switch (work->state.bytes.routine_2) {
    case EMBRYO_STALK_INIT:
        work->anim_state.s_word = EMBRYO_ANIM_SLITHER;
        work->state.bytes.routine_2 = EMBRYO_STALK_DECEL;
        work->timer_a = 0;
    case EMBRYO_STALK_DECEL:
        actor_turn_toward_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, EMBRYO_STALK_DECEL_TURN);
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
        actor_apply_local_vel_xz(work, 0);
        work->vel_x -= work->timer_a * 5;
        work->timer_a++;
        if (work->vel_x < 0) {
            work->state.bytes.routine_2 = EMBRYO_STALK_WAIT;
            work->timer_a = (actor_rand_u8() & BIT_MASK_5) + EMBRYO_STALK_WAIT_BASE;
            work->phase_a = 0;
        }
        break;
    case EMBRYO_STALK_WAIT:
        if (work->dist_to_player < EMBRYO_STALK_LUNGE_DIST_U) {
            work->state.bytes.routine_2 = EMBRYO_STALK_LUNGE;
            work->anim_state.s_word = EMBRYO_ANIM_STALK_LUNGE;
            actor_turn_toward_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_22_5);
            break;
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
        if (--work->timer_a == -1) {
            work->state.s_word = RE2_RTN_MOVE_1;
            work->vel_x = EMBRYO_STALK_RESUME_VEL;
        }
        break;
    case EMBRYO_STALK_LUNGE:
        actor_extract_anim_root_delta(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), 0);
        if (skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_MED) != 0) {
            work->state.s_word = RE2_RTN_MOVE_1;
            work->vel_x = EMBRYO_STALK_LUNGE_VEL;
            work->vel_z = 0;
        } else {
            actor_apply_local_vel_xz(work, 0);
        }
        break;
    }
}

void g_embryo_set_orbit_pos(void *actor, s16 radius, s16 angle) {
    Re2Actor *work = (Re2Actor *)actor;
    Re2SVec sv;
    Re2Matrix mat;

    sv.vx = 0;
    sv.vy = angle;
    sv.vz = 0;
    gte_rot_matrix_yxz(&sv, &mat);
    sv.vx = radius;
    sv.vy = 0;
    sv.vz = 0;
    gte_apply_matrix_sv_asm(&mat, &sv, &sv);
    work->pos_x.w = sv.vx + ((Re2GameState *)g_game_state)->player_pos_x.w;
    work->pos_z.w = sv.vz + ((Re2GameState *)g_game_state)->player_pos_z.w;
}

void g_embryo_damage_noop(void) {

}

void g_embryo_die_dispatch(void *actor, s32 anim_bank_a, s32 anim_bank_b) {
    RE2_FPTR_GET(k_g_embryo_die_weapon_tbl[(s32)((Re2Actor *)actor)->routine.bytes.routine_1 - 1], k_g_embryo_die_weapon_tbl_PcFn)(actor, anim_bank_a, anim_bank_b);
}

void g_embryo_die_splat(GEmbryoAttackActor *work, s32 anim_bank_a, s32 anim_bank_b) {
    Re2SVec vec;
    EmbryoShadowSlot *s2 = RE2_PTR_GET(work->shadow_slot, EmbryoShadowSlot);
    Re2PartsWork *p;
    s32 i;

    switch (work->state.bytes.routine_2) {
    case EMBRYO_SPLAT_INIT:
        work->anim_state.word = (RE2_BE4(((actor_rand_u8() & 7) << 16)) + EMBRYO_ANIM_SPLAT_INIT);
        work->state.bytes.routine_2 = EMBRYO_SPLAT_SLIDE;
        work->timer_a = 0;
        p = RE2_PTR_GET(work->parts, Re2PartsWork);
        esp_spawn_basic(EMBRYO_ESP_STOMP_SPLAT_B, 0, p->world_mtx, NULL);
        work->life = -1;
        work->phase_b = 0;
        if (work->state.bytes.routine_1 == WPN_GRENADE_EXPL || work->state.bytes.routine_1 == WPN_GRENADE_FLAME || work->state.bytes.routine_1 == WPN_FLAMETHROWER || work->state.bytes.routine_1 == WPN_ROCKET_LAUNCHER) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 2) + EMBRYO_ESP_ELEM_DEATH_PARAM) | EMBRYO_ESP_FIRE_DEATH_BASE, work->yaw, &work->world_mtx, NULL);
            work->phase_b = 1;
        }
        if (work->state.bytes.routine_1 == WPN_GRENADE_ACID || work->state.bytes.routine_1 == WPN_SPARK_SHOT) {
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 2) + EMBRYO_ESP_ELEM_DEATH_PARAM) | EMBRYO_ESP_ACID_DEATH_BASE, work->yaw, &work->world_mtx, NULL);
            work->phase_b = 1;
        }
        if (work->state.bytes.routine_1 == WPN_BOWGUN) {
            work->vel_x = 0;
            work->vel_z = 0;
        }
        sndmgr_queue_actor_sfx(3, work);
    case EMBRYO_SPLAT_SLIDE:
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
        actor_apply_local_vel_xz(work, 0);
        work->vel_x -= work->timer_a * EMBRYO_SPLAT_SLIDE_DECEL;
        work->timer_a++;
        if (work->vel_x < 0) {
            work->state.bytes.routine_2 = EMBRYO_SPLAT_FLATTEN;
            work->timer_a = actor_rand_u8() & 7;
            p = RE2_PTR_GET(work->parts, Re2PartsWork);
            i = EMBRYO_KILL_PART_COUNT;
            do {
                p->flags |= EMBRYO_PART_FLAG_SCALED;
                p->scale_x = FX_ONE;
                p->scale_y = FX_ONE;
                p->scale_z = FX_ONE;
                p++;
            } while (--i);
        }
        break;
    case EMBRYO_SPLAT_FLATTEN:
        if (work->timer_a == EMBRYO_SPLAT_ANIM_TICK_1 || work->timer_a == EMBRYO_SPLAT_ANIM_TICK_2) {
            work->anim_state.bytes.routine_2 = 7;
            work->anim_state.bytes.routine_0++;
        }
        if (!(++work->timer_a & BIT_MASK_5) && work->phase_b == 0) {
            p = RE2_PTR_GET(work->parts, Re2PartsWork);
            vec.vx = ((actor_rand_u8() & BYTE_MASK) >> 1) + EMBRYO_SPLAT_DRIP_XZ_OFS;
            vec.vy = EMBRYO_SPLAT_DRIP_Y_OFS;
            vec.vz = EMBRYO_SPLAT_DRIP_XZ_OFS - ((actor_rand_u8() & BYTE_MASK) >> 1);
            esp_spawn_basic(EMBRYO_ESP_SPLAT_DRIP, (actor_rand_u8() & BYTE_MASK) << 4, p->world_mtx, &vec);
        }
        p = RE2_PTR_GET(work->parts, Re2PartsWork);
        i = EMBRYO_KILL_PART_COUNT;
        do {
            p->scale_x += EMBRYO_SPLAT_SCALE_XZ_STEP;
            p->scale_y -= EMBRYO_SPLAT_SCALE_Y_STEP;
            p->scale_z += EMBRYO_SPLAT_SCALE_XZ_STEP;
            p++;
        } while (--i);
        p = RE2_PTR_GET(work->parts, Re2PartsWork);
        if (RE2_U32_B3(&p->tint_color) != EMBRYO_SPLAT_MIN_ALPHA) {
            i = EMBRYO_KILL_PART_COUNT;
            do {
                p->tint_color += EMBRYO_SPLAT_TINT_DEC;
                p++;
            } while (--i);
            p--;
        }
        if ((s2->color.w & EMBRYO_SPLAT_SHADOW_R_MASK) != EMBRYO_SPLAT_SHADOW_R_MIN) {
            s2->color.w -= EMBRYO_SPLAT_SHADOW_R_DEC;
            s2->color.w += EMBRYO_SPLAT_SHADOW_GB_INC;
            s2->color.b.b3 = 1;
            s2->radius_x += EMBRYO_SPLAT_SHADOW_RAD_STEP;
            s2->radius_z += EMBRYO_SPLAT_SHADOW_RAD_STEP;
        }
        if (p->scale_y < 0) {
            work->state.bytes.routine_2 = EMBRYO_SPLAT_DONE;
        }
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
        break;
    case EMBRYO_SPLAT_DONE:
        work->state.word = EMBRYO_RTN_DISSOLVE;
        break;
    }

    if (work->pos_y < work->floor_y) {
        work->pos_y += EMBRYO_SPLAT_FLOOR_SNAP_STEP;
        if (work->pos_y >= work->floor_y) {
            work->pos_y = work->floor_y;
        }
    }
}

void g_embryo_state4_noop(void) {

}

void g_embryo_dead_dissolve(Re2Actor *work, s32 anim_bank_a, s32 anim_bank_b) {
    s32 pad[2];
    EmbryoShadowSlot *sub = RE2_PTR_GET(work->shadow_slot, EmbryoShadowSlot);
    Re2PartsWork *p;
    s32 i;

    switch (work->routine.bytes.routine_1) {
    case EMBRYO_DISSOLVE_INIT:
        work->hp = -1;
        work->routine.bytes.routine_1 = EMBRYO_DISSOLVE_FADE;
        work->anim_state.s_word = EMBRYO_ANIM_SPLAT_BASE;
        work->timer = 0;
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
    case EMBRYO_DISSOLVE_FADE:
        if (++work->timer == EMBRYO_DISSOLVE_START_TICK) {
            i = EMBRYO_KILL_PART_COUNT;
            p = RE2_PTR_GET(work->parts, Re2PartsWork);
            do {
#if defined(__mips__) || defined(_MIPS_SZPTR)
                ((void (*)(u32 *, s32))mirror_post_pass_noop)(&p->render_flags, 1);
#else
                mirror_post_pass_noop();
#endif
                p->render_flags |= 2;
                p->tint_color -= EMBRYO_DISSOLVE_TINT_INIT_DEC;
                p++;
                i--;
            } while (i != 0);
        }
        if (work->timer >= EMBRYO_DISSOLVE_START_TICK) {
            p = RE2_PTR_GET(work->parts, Re2PartsWork);
            i = EMBRYO_KILL_PART_COUNT;
            if ((u8)p->tint_color != 0) {
                do {
                    p->tint_color -= EMBRYO_DISSOLVE_TINT_RB_DEC;
                    p++;
                    i--;
                } while (i != 0);
            }
            p = RE2_PTR_GET(work->parts, Re2PartsWork);
            i = EMBRYO_KILL_PART_COUNT;
            if (p->tint_color & EMBRYO_DISSOLVE_TINT_G_MASK) {
                do {
                    p->tint_color -= EMBRYO_DISSOLVE_TINT_G_DEC;
                    p++;
                    i--;
                } while (i != 0);
            }
        }
        p = RE2_PTR_GET(work->parts, Re2PartsWork);
        if ((p->tint_color & EMBRYO_DISSOLVE_TINT_RGB_MASK) == 0) {
            work->routine.bytes.routine_1 = EMBRYO_DISSOLVE_FREE;
        }
        if (sub->color.w & EMBRYO_DISSOLVE_SHADOW_R_MASK) {
            sub->color.w -= EMBRYO_DISSOLVE_SHADOW_R_DEC;
        }
        if (sub->color.w & EMBRYO_DISSOLVE_SHADOW_HI_MASK) {
            sub->color.w -= EMBRYO_DISSOLVE_SHADOW_GB_DEC;
        }
        sub->color.b.b3 = 1;
        break;
    case EMBRYO_DISSOLVE_FREE:
        em_mgr_free_enemy(work);
        sub->active = 0;
        break;
    }
}

void g_embryo_pl_latched_dispatch(void *actor, s32 anim_bank_a, s32 anim_bank_b) {
    RE2_FPTR_LOAD(&(&k_g_embryo_pl_latched_tbl)[((Re2Actor *)actor)->routine.bytes.routine_1], EmbryoStateFn)(actor, anim_bank_a, anim_bank_b);
}

void g_embryo_pl_latched_update(GEmbryoAttackActor *work, s32 anim_bank_a, s32 anim_bank_b) {
    s32 pad[2];
    EmbryoPlayerLatchedPart *p;

    switch (work->state.bytes.routine_2) {
    case EMBRYO_PL_LATCH_STRUGGLE_INIT:
        work->anim_state.s_word = EMBRYO_PL_ANIM_STRUGGLE;
        work->state.bytes.routine_2 = EMBRYO_PL_LATCH_STRUGGLE;
        sndmgr_queue_sfx_3d(EMBRYO_PL_SFX_STRUGGLE, &work->pos_x.w);
    case EMBRYO_PL_LATCH_STRUGGLE:
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_MED);
        break;
    case EMBRYO_PL_LATCH_SHAKEOFF_INIT:
        work->anim_state.s_word = EMBRYO_PL_ANIM_SHAKEOFF;
        work->state.bytes.routine_2 = EMBRYO_PL_LATCH_SHAKEOFF;
        work->damage_cnt &= BIT_MASK_7;
    case EMBRYO_PL_LATCH_SHAKEOFF:
        if (skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW) != 0) {
            work->state.s_word = RE2_RTN_MOVE_0;
        }
        break;
    case EMBRYO_PL_LATCH_AGONY_INIT:
        p = RE2_PTR_GET(work->parts, EmbryoPlayerLatchedPart);
        work->anim_state.s_word = EMBRYO_PL_ANIM_AGONY;
        work->state.bytes.routine_2 = EMBRYO_PL_LATCH_AGONY;
        work->shadow_flags = 1;
        p->gib_param = EMBRYO_PL_GIB_PARAM;
        p->gib_tint = EMBRYO_PL_GIB_TINT;
        p->flags |= EMBRYO_PL_PART_FLAG_GIB;
        goto lbl_150;
    case EMBRYO_PL_LATCH_HEAD_INIT:
        p = &RE2_PTR_GET(work->parts, EmbryoPlayerLatchedPart)[8];
        work->anim_state.s_word = EMBRYO_PL_ANIM_HEAD;
        work->state.bytes.routine_2 = EMBRYO_PL_LATCH_HEAD;
        p->flags |= EMBRYO_PL_PART_FLAG_GIB;
        p->gib_param = EMBRYO_PL_GIB_PARAM;
        p->gib_tint = EMBRYO_PL_GIB_TINT;
    case EMBRYO_PL_LATCH_AGONY:
    case EMBRYO_PL_LATCH_HEAD:
    lbl_150:
        skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
        break;
    case EMBRYO_PL_LATCH_BURST_INIT:
        work->anim_state.s_word = EMBRYO_PL_ANIM_BURST;
        work->state.bytes.routine_2 = EMBRYO_PL_LATCH_BURST;
        p = &RE2_PTR_GET(work->parts, EmbryoPlayerLatchedPart)[8];
        esp_spawn_basic(EMBRYO_ESP_PL_BURST_A, work->yaw, p->world_mtx, 0);
        esp_spawn_basic(EMBRYO_ESP_PL_BURST_B, (s16)(work->yaw + ANGLE_180), p->world_mtx, 0);
    case EMBRYO_PL_LATCH_BURST:
        {
            EmbryoPlayerLatchedPart *base = RE2_PTR_GET(work->parts, EmbryoPlayerLatchedPart);
            p = &base[8];
            if (work->anim_state.bytes.routine_1 < EMBRYO_PL_BURST_SPRAY_END_F && !(work->anim_state.bytes.routine_1 & 1)) {
                esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 3) + EMBRYO_ESP_PL_BURST_SPRAY_BASE, work->yaw, base[8].world_mtx, 0);
            }
            if (work->anim_state.bytes.routine_1 == EMBRYO_PL_BURST_EXTRA_F1 || work->anim_state.bytes.routine_1 == EMBRYO_PL_BURST_EXTRA_F2 || work->anim_state.bytes.routine_1 == 5) {
                esp_spawn_basic(EMBRYO_ESP_PL_BURST_B, work->yaw, p->world_mtx, 0);
            }
        }
        actor_extract_anim_root_delta(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), 0);
        work->state.bytes.routine_2 += skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), EMBRYO_SKEL_SPEED_SLOW);
        actor_apply_local_vel_xz(work, 0);
        break;
    case EMBRYO_PL_LATCH_DEAD:
        work->state.s_word = EMBRYO_PL_RTN_DEAD;
        break;
    }
}

void g_embryo_pl_death_dispatch(void *actor, s32 anim_bank_a, s32 anim_bank_b) {
    RE2_FPTR_LOAD(&(&k_g_embryo_pl_death_tbl)[((Re2Actor *)actor)->routine.bytes.routine_1], EmbryoStateFn)(actor, anim_bank_a, anim_bank_b);
}
