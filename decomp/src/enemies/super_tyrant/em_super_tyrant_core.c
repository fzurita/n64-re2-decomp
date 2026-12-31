/* enemies/super_tyrant/em_super_tyrant_core.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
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
#define STYR_PL_RTN_KNOCKBACK        RE2_BE4(0x05010000)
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
#define STYR_RTN_INTRO               RE2_BE4(0x01080000)
#define STYR_BE_FLAGS_INIT           0x1C000000
#define STYR_GAME_FLAG_EASY          0x20
#define STYR_SHADOW_SIZE_PACKED      0x02EE0226
#define STYR_ANIM_IDLE_POSE          RE2_BE4(0x050A0000)
#define STYR_DIST_FAR_CHASE          0xAF1U
#define STYR_RTN_VICTORY             RE2_BE4(0x01060000)
#define STYR_DASH_COOLDOWN           0xDDU
#define STYR_DIST_DASH_MIN           0xDADU
#define STYR_RTN_DASH_CHARGE         RE2_BE4(0x01040000)
#define STYR_DIST_SWIPE_NORM         0x8FC
#define STYR_DIST_SWIPE_WIDE         0xA28
#define STYR_PL_HP_CAUTION           0x51
#define STYR_DIST_SWIPE_CLOSE        0x76C
#define STYR_PL_HP_DANGER            0x29
#define STYR_SWIPE_CONE_MAX          0x190
#define STYR_SWIPE_SINGLE_ANG_MAX    0x8C
#define STYR_RTN_DOUBLE_SLASH        RE2_BE4(0x01030000)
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
#define STYR_RTN_GRAB_FOLLOWUP       RE2_BE4(0x01050000)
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

typedef union {
    s32 w;
    struct {
        RE2_BE_PAIR(s16 hi, s16 lo);
    } s;
} SuperTyrantSplit32;

typedef struct {
    u16 part_id;
    s16 yaw_ofs;
    Re2I16 horiz_vel;
    Re2I16 horiz_accel;
    Re2I16 vert_vel;
    s16 air_frames;
    s16 spin_vel;
    s16 spin_accel;
    s16 flip_side;
    s16 blood_active;
} SuperTyrantGibState;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} SVec;

typedef struct {
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    s16 yaw_ofs;
    s32 part_idx;
} SuperTyrantHitBloodEntry;

typedef struct {
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    s16 ofs_unused;
    u16 part_idx;
    u16 flags;
} SuperTyrantSparkFxEntry;

typedef struct {
    s16 ofs_x;
    s16 ofs_y;
    s16 ofs_z;
    s16 esp_param;
    s32 part_idx;
} SuperTyrantBodyFlameEntry;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SuperTyrantFrontPosVec;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} SuperTyrantSwipeTargetPos;

typedef struct {
    u8 ambient_mode;
    u8 light_types[3];
    u8 rgb[3][3];
    u8 light_bright[3];
    u16 pos[3][3];
    s16 range[3];
} SuperTyrantRoomLight;

typedef union {
    s32 word;
    struct {
        RE2_BE_QUAD(u8 b0, u8 b1, u8 b2, u8 low);
    } bytes;
} SuperTyrantWordBytes;

struct SuperTyrantActor;
typedef void (*SuperTyrantFxFn)(struct SuperTyrantActor *);
typedef s32 (*SuperTyrantMoveFn)(void *, s32, s32);

typedef struct SuperTyrantActor {
    u32 be_flg;
    Re2RoutineState routine;
    u8 pad_08[0x0C];
    u8 root_mtx[0x14];
    SuperTyrantSplit32 pos_x;
    SuperTyrantSplit32 pos_y;
    SuperTyrantSplit32 pos_z;
    u8 pad_34[0x30];
    s16 rot_x;
    Re2I16 rot_y;
    s16 rot_z;
    u8 pad_6a[0xC2];
    s16 col_ofs_x;
    s16 col_ofs_y;
    s16 col_ofs_z;
    s16 col_rad_x;
    s16 col_rad_y;
    s16 col_rad_z;
    s16 col_floor;
    s16 col_ceil;
    u8 pad_13c[0x68];
    s32 anim_data_ptr;
    u8 pad_1a8[0x2];
    u16 status_flags;
    u8 pad_1ac[0x34];
    s16 vel_x;
    u8 pad_1e2[0x6];
    Re2RoutineState anim_state;
    u8 pad_1ec[0x6];
    s16 hp;
    s16 hit_confirmed;
    u8 pad_1f6[0x12];
    u8 shadow_work[0x10];
    s32 bone_data_ptr;
    u8 pad_21c[0x8];
    s32 hit_param_a;
    s32 hit_param_b;
    u8 pad_22c[0x8];
    RE2_PTR_CELL(Re2PartsWork) parts;
    u8 pad_238[0x18];
    RE2_PTR_CELL(void) attacker;
    u8 pad_254[0x9];
    s8 floor_id;
    u8 pad_25e[0x2];
    s16 route_target_x;
    s16 route_target_z;
    s16 ai_var_0;
    u8 pad_266[0x2];
    s16 ai_var_1;
    u8 pad_26a[0x2];
    s16 ai_var_2;
    u8 hit_zone;
    u8 hit_cooldown;
    s16 ai_var_3;
    s16 ai_var_4;
    s16 enraged_flag;
    s16 far_chase_flag;
    u8 pad_278[0xC];
    s32 scale_param;
    u8 pad_288[0x2];
    s16 sight_range;
    u32 player_dist;
    u8 pad_290[0x24];
    s32 prev_routine_word;
    Re2I16 ai_flags;
    s8 heart_phase;
    u8 pad_2bb;
    RE2_FPTR_CELL(SuperTyrantFxFn) fx_cb_primary;
    RE2_FPTR_CELL(SuperTyrantFxFn) fx_cb_secondary;
    Re2I8 fx_step_a;
    s8 fx_step_b;
    s8 attack_cooldown;
    s8 prev_player_ang;
    s16 prev_claw_x;
    s16 prev_claw_z;
    u8 pad_2cc[0x4];
    Re2I16 dash_timer;
    Re2I8 aura_light_active;
} SuperTyrantActor;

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
extern RE2_PTR_CELL(SuperTyrantSparkFxEntry) g_super_tyrant_spark_fx_cursor;
extern SuperTyrantBodyFlameEntry k_super_tyrant_body_flame_tbl[];
extern s32 g_player_pos;
typedef void (*k_super_tyrant_main_state_tbl_PcFn)(SuperTyrantActor *, s32, s32);
extern RE2_FPTR_CELL(k_super_tyrant_main_state_tbl_PcFn) k_super_tyrant_main_state_tbl[];
extern u16 k_super_tyrant_easy_hp_bonus;
extern u16 k_super_tyrant_normal_hp_bonus;
extern RE2_FPTR_CELL(SuperTyrantMoveFn) k_super_tyrant_move_think_tbl[];
extern RE2_FPTR_CELL(SuperTyrantMoveFn) k_super_tyrant_move_exec_tbl[];
extern Re2SVec k_super_tyrant_claw_swipe_ofs;

extern void camutil_extract_euler_angles(void *, void *, void *, Re2SVec *);
extern s32 sca_check_actor_collision(Re2Vec *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void gte_comp_matrix_asm(void *, void *, void *);
extern s32 pl_apply_damage(s32, s32);
extern void morph_anim_eval_part_and_bones(void *, void *);
extern void actor_turn_toward_yaw(void *, s32, s32);
extern s32 esp_spawn_ext(u32, u32, void *, void *);
extern void actor_trigger_anim_sfx(SuperTyrantActor *);
extern void col_resolve_actor_all(SuperTyrantActor *);
extern void col_check_actor_bg(SuperTyrantActor *, s32);
extern s32 blk_path_update_enemy_route(SuperTyrantActor *, void *, s32, s32);
extern s32 statmenu_has_weapon_ammo(s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void super_tyrant_player_grab_update(void *, s32, s32);
extern void em_util_reset_anim_on_state(void *, s32);
extern s32 em_util_move_toward_xz(void *, SuperTyrantSwipeTargetPos *, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, SuperTyrantActor *);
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

void super_tyrant_init_gibs(Re2Actor *work) {
    u32 i;
    SuperTyrantGibState *p;
    Re2PartsWork *part;
    Re2SVec sv;

    ((Re2GameState *)g_game_state)->gib_timer_flag = STYR_GIB_TIMER_INIT;
    for (i = 0; i < STYR_GIB_PART_COUNT; i++) {
        p = &g_super_tyrant_gib_states[i];
        part = &RE2_PTR_GET(work->parts, Re2PartsWork)[p->part_id];
        part->flags |= BE_FLAG_FLOOR_SNAP;
        p->yaw_ofs = (actor_rand_u8() & BYTE_MASK) * STYR_RAND_YAW_STEP;
        p->horiz_vel.u += (u32)((s8)actor_rand_u8() / 2);
        p->vert_vel.u += (s8)actor_rand_u8();
        p->spin_vel = ((s8)actor_rand_u8()) * 2;
        p->spin_accel = 0;
        sv.vz = 0;
        sv.vy = 0;
        sv.vx = 0;
        camutil_extract_euler_angles(&part->local_tx, &part->rot_x, part->world_mtx, &sv);
        part->rot_z &= ANGLE_MASK;
        p->flip_side = ((u16)part->rot_z >= ANGLE_90 && (u16)part->rot_z < ANGLE_270);
        p->air_frames = 0;
    }
}

void super_tyrant_update_gibs(Re2Actor *work) {
    Re2SVec step_vel;
    u32 i;
    Re2PartsWork *p;

    for (i = 0; i < STYR_GIB_PART_COUNT; i++) {
        u8 *base = RE2_PTR_GET(work->parts, u8);
        SuperTyrantGibState *d = &g_super_tyrant_gib_states[i];
        s16 t = ++d->air_frames;
        s32 cur = ((t * STYR_GIB_GRAVITY_NUM) * t) / STYR_GIB_GRAVITY_DENOM;
        s32 prev = (((t - 1) * STYR_GIB_GRAVITY_NUM) * (t - 1)) / STYR_GIB_GRAVITY_DENOM;
        d->vert_vel.s += cur - prev;
        p = (Re2PartsWork *)(base + d->part_id * STYR_PART_STRIDE);
        if (p->world_y.w >= 0) {
            s32 ang;
            d->horiz_vel.s = d->horiz_vel.s / STYR_GIB_BOUNCE_HORIZ_DIV;
            d->vert_vel.s = d->vert_vel.s / -STYR_GIB_BOUNCE_VERT_DIV;
            p->world_y.w = 0;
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
        step_vel.vx = d->horiz_vel.s;
        step_vel.vz = 0;
        camutil_rotate_vec_y((s16)(work->rot_y.s + d->yaw_ofs), &step_vel, &step_vel);
        p->world_x.w += step_vel.vx;
        p->world_y.w += d->vert_vel.s;
        p->world_z.w += step_vel.vz;
#if defined(__mips__) || defined(_MIPS_SZPTR)
        ((s32 (*)(void *, void *))gte_rot_matrix_yxz)(&p->rot_x, p->world_mtx);
#else
        gte_rot_matrix_yxz(&p->rot_x, p->world_mtx);
#endif
        d->horiz_vel.s += d->horiz_accel.s;
    }
}

void super_tyrant_spawn_gib_blood(void *actor) {
    SuperTyrantActor *work = (SuperTyrantActor *)actor;
    s16 ofs[3];
    SuperTyrantGibState *p;
    Re2PartsWork *part;
    u32 i;

    i = 0;
    p = g_super_tyrant_gib_states;
    for (; i < STYR_GIB_PART_COUNT; i++, p++) {
        part = &RE2_PTR_GET(work->parts, Re2PartsWork)[p->part_id];
        if (p->blood_active != 0) {
            ofs[2] = 0;
            ofs[1] = 0;
            ofs[0] = 0;
            esp_spawn_basic(STYR_ESP_GIB_BLOOD, (actor_rand_u8() & BYTE_MASK) * STYR_RAND_YAW_STEP, part->world_mtx, ofs);
        }
    }
}

void super_tyrant_place_gibs(Re2Actor *work, s16 base_x, s16 base_z) {
    s32 pad[2];
    Re2Vec v;
    u32 i;
    Re2PartsWork *p;

    for (i = 0; i < STYR_GIB_PART_COUNT; i++) {
        s32 x = base_x + STYR_GIB_ARENA_ORIGIN_X;
        s32 z = base_z + STYR_GIB_ARENA_ORIGIN_Z;
        p = &RE2_PTR_GET(work->parts, Re2PartsWork)[g_super_tyrant_gib_states[i].part_id];
        p->world_x.w = x + p->world_x.w;
        p->world_z.w = z + p->world_z.w;
        v.vx = p->world_x.w;
        v.vy = 0;
        v.vz = p->world_z.w;
        if (sca_check_actor_collision(&v, 0, 1 << work->floor_no, STYR_GIB_COL_MASK) != 0) {
            p->flags = 0;
        }
        super_tyrant_set_part_tint(work, g_super_tyrant_gib_states[i].part_id, STYR_GIB_TINT_GRAY, STYR_GIB_TINT_GRAY, STYR_GIB_TINT_GRAY);
    }
}

s32 super_tyrant_check_claw_hit(SuperTyrantActor *work, s32 part_idx, u16 frame_start, u16 frame_end, s32 arc_margin, s32 radius_bonus) {
    SVec vec;
    SuperTyrantActor *pl = (SuperTyrantActor *)g_player_actor;
    Re2PartsWork *part;
    s16 old_x, old_z;
    s32 dx, dz;
    u32 dist;
    s32 a0, a1, tmp;
    s32 pa;
    u32 half, d1;

    old_x = work->prev_claw_x;
    old_z = work->prev_claw_z;
    part = RE2_PTR(Re2PartsWork, (u32)(part_idx * STYR_PART_STRIDE) + RE2_PTR_ADDR(RE2_PTR_GET(work->parts, u8)));
    work->prev_claw_x = ((SuperTyrantSplit32 *)&part->world_x)->s.lo;
    work->prev_claw_z = ((SuperTyrantSplit32 *)&part->world_z)->s.lo;
    if (work->anim_state.bytes.routine_1 < frame_start || work->anim_state.bytes.routine_1 > frame_end) {
        return 0;
    }
    dist = gte_sqrt_u32((work->pos_x.w - part->world_x.w) * (work->pos_x.w - part->world_x.w) + (work->pos_z.w - part->world_z.w) * (work->pos_z.w - part->world_z.w));
    dist += gte_sqrt_u32((work->pos_x.w - old_x) * (work->pos_x.w - old_x) + (work->pos_z.w - old_z) * (work->pos_z.w - old_z));
    d1 = dist + STYR_CLAW_BASE_REACH;
    dist = d1 + radius_bonus;
    half = dist >> 1;
    if (work->hit_confirmed == 0 && work->player_dist < half) {
        a0 = actor_atan2_xz(work->pos_x.s.lo, work->pos_z.s.lo, old_x, old_z);
        a1 = actor_atan2_xz(work->pos_x.s.lo, work->pos_z.s.lo, ((SuperTyrantSplit32 *)&part->world_x)->s.lo, ((SuperTyrantSplit32 *)&part->world_z)->s.lo);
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
        pa = (actor_atan2_xz(work->pos_x.s.lo, work->pos_z.s.lo, pl->pos_x.s.lo, pl->pos_z.s.lo) - a0) & ANGLE_MASK;
        if (pa > 0 && pa < a1) {
            vec.x = ((Re2GameState *)g_game_state)->player_pos_x.u.lo;
            vec.y = ((SuperTyrantSplit32 *)&part->world_y)->s.lo;
            vec.z = ((Re2GameState *)g_game_state)->player_pos_z.u.lo;
            esp_spawn_basic(STYR_ESP_CLAW_HIT, work->rot_y.s, &k_gte_identity_mtx, &vec);
            work->hit_confirmed = 1;
            return 1;
        }
    }
    return 0;
}

s32 super_tyrant_angle_to_player(SuperTyrantActor *work) {
 s16 d; s16 r; d = (actor_atan2_xz(work->pos_x.s.lo, work->pos_z.s.lo, ((SuperTyrantActor *)g_player_actor)->pos_x.s.lo, ((SuperTyrantActor *)g_player_actor)->pos_z.s.lo) - work->rot_y.u) & ANGLE_MASK; r = d; if (d > ANGLE_180) r = d | STYR_ANGLE_SIGN_EXT; { s32 t; do { t = (s16)r; } while (0); return (s16)t; } }

void super_tyrant_unused_stub(void) {

}


void super_tyrant_anchor_foot_pos(SuperTyrantActor *actor, s32 foot_side) {
    Re2Matrix mtx;
    Re2PartsWork *p;
    void *m;

    m = actor->root_mtx;
    p = RE2_PTR_GET(actor->parts, Re2PartsWork);
    gte_rot_matrix_yxz(&actor->rot_x, m);
    gte_comp_matrix_asm(m, p->local_mtx, &mtx);
    p = &p[foot_side * STYR_FOOT_SIDE_PART_STRIDE + 3];
    gte_comp_matrix_asm(&mtx, p[-2].local_mtx, &mtx);
    gte_comp_matrix_asm(&mtx, p[-1].local_mtx, &mtx);
    gte_comp_matrix_asm(&mtx, p[0].local_mtx, &mtx);
    actor->pos_x.w -= mtx.t[0] - p->world_x.w;
    actor->pos_z.w -= mtx.t[2] - p->world_z.w;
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

void super_tyrant_update_heart_pulse(SuperTyrantActor *work) {
    Re2PartsWork *part = &RE2_PTR_GET(work->parts, Re2PartsWork)[5];

    switch (work->heart_phase) {
    case STYR_HEART_INIT:
        g_super_tyrant_heart_pulse_step = 0;
        work->heart_phase++;
    case STYR_HEART_EXPAND_IN:
        RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a = (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / STYR_HEART_PULSE_DENOM_U;
        morph_anim_eval_part_and_bones(work, part);
        if (++g_super_tyrant_heart_pulse_step == STYR_HEART_PULSE_MAX_STEP) {
            work->heart_phase++;
        }
        break;
    case STYR_HEART_EXPAND_OUT:
        if (--g_super_tyrant_heart_pulse_step == 0) {
            work->heart_phase++;
        }
        RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a = FX_ONE - (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / STYR_HEART_PULSE_DENOM_U;
        morph_anim_eval_part_and_bones(work, part);
        break;
    case STYR_HEART_SHRINK_IN:
        RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a = FX_ONE - (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / STYR_HEART_PULSE_DENOM_U;
        morph_anim_eval_part_and_bones(work, part);
        if (++g_super_tyrant_heart_pulse_step == STYR_HEART_PULSE_MAX_STEP) {
            work->heart_phase++;
        }
        break;
    case STYR_HEART_SHRINK_OUT:
        if (--g_super_tyrant_heart_pulse_step == 0) {
            work->heart_phase = 1;
        }
        RE2_PTR_GET(part->morph_weights, Re2MorphWork)->weight_a = (g_super_tyrant_heart_pulse_step * (g_super_tyrant_heart_pulse_step << 11)) / STYR_HEART_PULSE_DENOM_U;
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

void super_tyrant_spawn_world_esp(Re2Actor *work, s32 esp_bank, s32 esp_id, s32 esp_param, s32 yaw, s32 part_idx, void *local_ofs_ptr) {
    Re2SVec sv;
    Re2PartsWork *p;

    p = &RE2_PTR_GET(work->parts, Re2PartsWork)[part_idx];
    gte_apply_matrix_sv_asm(p->world_mtx, local_ofs_ptr, &sv);
    sv.vx += p->world_x.u.lo;
    sv.vy += p->world_y.u.lo;
    sv.vz += p->world_z.u.lo;
    esp_spawn_basic((esp_bank << 24) | (esp_id << 16) | esp_param, (s16)yaw, &k_gte_identity_mtx, &sv);
}

void super_tyrant_spawn_part_esp(void *actor, s32 esp_bank, s32 esp_id, s32 esp_param, s32 yaw, s32 part_idx, s32 local_ofs_ptr) {
    SuperTyrantActor *work = (SuperTyrantActor *)actor;
    esp_spawn_basic((esp_bank << 24) | (esp_id << 16) | esp_param, (s16)yaw, RE2_PTR_GET(work->parts, Re2PartsWork)[part_idx].world_mtx, RE2_PTR(void, local_ofs_ptr));
}

void super_tyrant_spawn_hit_blood(Re2Actor *work, s32 count, s32 esp_bank, s32 esp_id, s32 esp_param, s32 flags) {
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
            super_tyrant_spawn_part_esp(work, esp_bank, esp_id, esp_param, work->rot_y.s + e->yaw_ofs, e->part_idx, (s32)RE2_PTR_ADDR(e));
        } else {
            super_tyrant_spawn_world_esp((Re2Actor *)work, esp_bank, esp_id, esp_param, work->rot_y.s + e->yaw_ofs, e->part_idx, e);
        }
    }
}

void super_tyrant_tick_bleed_fx(SuperTyrantActor *work) {
    u8 step;

    step = work->fx_step_a.u;
    switch (step) {
    case STYR_BLEED_TICK_START:
        g_super_tyrant_bleed_hit_zone_word = (s32) work->hit_zone;
        super_tyrant_spawn_hit_blood((Re2Actor *)work, 1, 0, 6, STYR_BLEED_SCALE_INIT, 3);
        RE2_FPTR_SET(work->fx_cb_primary, SuperTyrantFxFn, super_tyrant_tick_bleed_fx);
        work->fx_step_a.u++;
        return;
    case STYR_BLEED_TICK_BURST1:
    case STYR_BLEED_TICK_BURST2:
    case STYR_BLEED_TICK_FINAL:
        g_super_tyrant_bleed_saved_zone.word = (s32) work->hit_zone;
        work->hit_zone = RE2_IF_BE(g_super_tyrant_bleed_hit_zone, (u8)g_super_tyrant_bleed_hit_zone_word);
        if (((Re2GameState *)g_game_state)->key_held & STYR_STATUS_FLAG_HIT_WINDOW) {
            super_tyrant_spawn_hit_blood((Re2Actor *)work, 1, 0, 6, STYR_BLEED_SCALE_TICK, 3);
        }
        work->hit_zone = g_super_tyrant_bleed_saved_zone.bytes.low;
        if (work->fx_step_a.u == STYR_BLEED_TICK_FINAL) {
            RE2_FPTR_SET(work->fx_cb_primary, SuperTyrantFxFn, NULL);
        }
    default:
        work->fx_step_a.u++;
        return;
    }
}

void super_tyrant_stagger_player(void *attacker_ptr) {
    Re2Actor *p = (Re2Actor *)g_player_actor;
    RE2_PTR_SET(p->target_actor, void, attacker_ptr);
    p->routine.s_word = RE2_RTN_DAMAGE_0;
    ((u8 *)p)[5] += actor_same_facing_hemi(attacker_ptr, p);
}

void super_tyrant_knockback_player(SuperTyrantActor *attacker, s32 hit_x, s32 hit_z, s32 part_idx) {
    SuperTyrantActor *pl;

    pl = (SuperTyrantActor *)g_player_actor;
    pl->routine.s_word = STYR_PL_RTN_KNOCKBACK;
    if (actor_same_facing_hemi(attacker, pl) & BYTE_MASK) {
        actor_turn_toward_yaw(pl, attacker->rot_y.s, ANGLE_45);
        pl->routine.bytes.routine_1++;
    } else {
        actor_turn_toward_yaw(pl, (s16) ((u16) attacker->rot_y.s - ANGLE_180), ANGLE_45);
    }
    RE2_PTR_SET(pl->attacker, void, attacker);
    pl->hit_param_a = attacker->hit_param_a;
    pl->hit_param_b = attacker->hit_param_b;
}

void super_tyrant_tick_spark_fx(SuperTyrantActor *work) {
    void *part_mtx;
    Re2PartsWork *parts;

    parts = RE2_PTR_GET(work->parts, Re2PartsWork);
    if (work->fx_step_a.u == 0) {
        RE2_PTR_SET(g_super_tyrant_spark_fx_cursor, SuperTyrantSparkFxEntry, k_super_tyrant_spark_fx_tbl);
        RE2_FPTR_SET(work->fx_cb_primary, SuperTyrantFxFn, super_tyrant_tick_spark_fx);
        work->fx_step_a.u = (u8) (work->fx_step_a.u + 1);
        return;
    }
    do {
        if (!(RE2_PTR_GET(g_super_tyrant_spark_fx_cursor, SuperTyrantSparkFxEntry)->flags & 2)) {
            part_mtx = parts[RE2_PTR_GET(g_super_tyrant_spark_fx_cursor, SuperTyrantSparkFxEntry)->part_idx].world_mtx;
            esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 2) + STYR_SPARK_SCALE_BASE) | STYR_ESP_SPARK_BANK, 0, part_mtx, RE2_PTR_GET(g_super_tyrant_spark_fx_cursor, SuperTyrantSparkFxEntry));
        }
    } while (RE2_PTR_POSTINC(g_super_tyrant_spark_fx_cursor, SuperTyrantSparkFxEntry)->flags & 1);
    if (work->fx_step_a.u == STYR_SPARK_MAX_STEP) {
        RE2_FPTR_SET(work->fx_cb_primary, SuperTyrantFxFn, NULL);
    }
    work->fx_step_a.u = (u8) (work->fx_step_a.u + 1);
}

void super_tyrant_spawn_body_flames(void *actor) {
    SuperTyrantActor *work = (SuperTyrantActor *)actor;
    u32 i;
    Re2PartsWork *base = RE2_PTR_GET(work->parts, Re2PartsWork);

    for (i = 0; i < STYR_BODY_FLAME_COUNT; i++) {
        esp_spawn_ext(
            k_super_tyrant_body_flame_tbl[i].esp_param | STYR_ESP_BODY_FLAME_BASE,
            (work->rot_y.s << 16) | (i + STYR_BODY_FLAME_SLOT_BASE),
            base[k_super_tyrant_body_flame_tbl[i].part_idx].world_mtx,
            &k_super_tyrant_body_flame_tbl[i]
        );
    }
}

void super_tyrant_char_part(Re2Actor *work, s32 part_idx) {
    Re2PartsWork *p = &RE2_PTR_GET(work->parts, Re2PartsWork)[part_idx];
    u16 rot;

    p->flags |= STYR_CHAR_PART_FLAGS;
    rot = work->rot_y.u;
    *(u16 *)&p->ik_limit_c = S16_SIGN_BIT;
    p->cur_rot_z = 0;
    p->vel_y = -STYR_CHAR_PART_OFS_Y;
    p->ang_vel_x = 0;
    p->gravity_y = 0;
    p->tint_color = STYR_CHAR_TINT_RGB;
    p->col_ofs_x = rot + ANGLE_180;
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
    Re2PartsWork *part;

    part = RE2_PTR(Re2PartsWork, (part_idx * (s32)sizeof(Re2PartsWork)) + (s32)RE2_PTR_ADDR(RE2_PTR_GET(((SuperTyrantActor *)actor)->parts, Re2PartsWork)));
    part->tint_color = (part->tint_color & STYR_TINT_ALPHA_MASK) | ((tint_b << 16) | (tint_g << 8) | tint_r);
}

void super_tyrant_position_player_front(SuperTyrantActor *work, s32 dist) {
    SuperTyrantFrontPosVec sv;
    SuperTyrantActor *pl;
    s16 z;
    s16 az;

    pl = (SuperTyrantActor *)g_player_actor;
    sv.vx = dist;
    sv.vy = 0;
    sv.vz = 0;
    camutil_rotate_vec_y(work->rot_y.s, &sv, &sv);
    sv.vx += work->pos_x.s.lo;
    az = work->pos_z.s.lo;
    pl->pos_x.w = sv.vx;
    z = sv.vz + az;
    pl->pos_z.w = z;
    sv.vz = z;
    pl->rot_y.s = actor_atan2_xz(pl->pos_x.s.lo, pl->pos_z.s.lo, work->pos_x.s.lo, work->pos_z.s.lo) - STYR_PL_FRONT_YAW_BIAS;
}

void super_tyrant_apply_knockback_vel(SuperTyrantActor *work, s16 yaw) {
    Re2SVec vec;
    Re2Matrix mat;

    vec.vy = yaw;
    vec.vx = 0;
    vec.vz = 0;
    gte_rot_matrix_yxz(&vec, &mat);
    gte_apply_matrix_sv_asm(&mat, &work->vel_x, &vec);
    work->pos_x.w += vec.vx;
    work->pos_z.w += vec.vz;
}

void super_tyrant_update_aura_light(SuperTyrantActor *work) {
    SuperTyrantRoomLight *light;

    light = RE2_PTR_GET(RE2_PTR_GET(((Re2GameState *)g_game_state)->rdt_hdr, Re2RdtHeader)->light_cuts, SuperTyrantRoomLight) + ((Re2GameState *)g_game_state)->cam_id;
    if (((Re2GameState *)g_game_state)->frame_toggle != 0) {
        light->rgb[2][0] = STYR_AURA_HI_R;
        light->rgb[2][1] = STYR_AURA_HI_G;
        light->rgb[2][2] = 0;
        light->range[2] = STYR_AURA_HI_RANGE;
    } else {
        light->rgb[2][0] = STYR_AURA_LO_R;
        light->rgb[2][1] = STYR_AURA_LO_G;
        light->rgb[2][2] = 0;
        light->range[2] = STYR_AURA_LO_RANGE;
    }
    light->light_types[2] = 0;
    light->pos[2][0] = (u16)work->pos_x.s.lo;
    light->pos[2][1] = (u16)work->pos_y.s.lo - STYR_AURA_Y_OFS;
    light->pos[2][2] = (u16)work->pos_z.s.lo;
}

void super_tyrant_update(SuperTyrantActor *work) {
    blk_path_update_enemy_route(work, &g_player_pos, 0, 0);
    if (((Re2GameState *)g_game_state)->scenario_flags & STYR_SCEN_FLAG_FREEZE) {
        return;
    }
    if (work->hit_cooldown & BIT_MASK_7) {
        work->hit_cooldown--;
    }
    if (((Re2GameState *)g_game_state)->player_weapon_id == WPN_ROCKET_LAUNCHER) {
        work->hit_cooldown |= S8_SIGN_BIT;
    } else {
        work->hit_cooldown &= ~S8_SIGN_BIT;
    }
    if ((work->ai_flags.u & 2) && (((Re2GameState *)g_game_state)->status_flg & STYR_EVENT_FLAG_ROCKET_FIRED) && statmenu_has_weapon_ammo(((Re2GameState *)g_game_state)->player_weapon_id & ANGLE_MASK) != 0) {
        ((Re2GameState *)g_game_state)->status_flg &= ~STYR_EVENT_FLAG_ROCKET_FIRED;
        if (!(work->status_flags & STYR_STATUS_INVULN_ROCKET)) {
            s16 ang = (actor_atan2_xz(((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo, work->pos_x.s.lo, work->pos_z.s.lo) - ((Re2GameState *)g_game_state)->pl_rot_y) & ANGLE_MASK;
            if (ang > ANGLE_180) {
                ang |= STYR_ANGLE_SIGN_EXT;
            }
            if (((Re2GameState *)g_game_state)->key_held & STYR_STATUS_FLAG_HIT_WINDOW) {
                s32 d = ang;
                if (d < 0) {
                    d = -d;
                }
                if (d < STYR_AIM_CONE_HALF) {
                    work->routine.word = RE2_RTN_DEAD_0;
                    ((Re2GameState *)g_game_state)->key_held &= ~STYR_STATUS_FLAG_HIT_WINDOW;
                }
            }
        }
    }
    work->far_chase_flag = 0;
    RE2_FPTR_GET(k_super_tyrant_main_state_tbl[work->routine.bytes.routine_0], k_super_tyrant_main_state_tbl_PcFn)(work, work->anim_data_ptr, work->bone_data_ptr);
    if (!(work->ai_flags.u & 4)) {
        super_tyrant_update_heart_pulse(work);
    }
    if (work->aura_light_active.u != 0) {
        super_tyrant_update_aura_light(work);
    }
    actor_trigger_anim_sfx(work);
    if (RE2_FPTR_GET(work->fx_cb_primary, SuperTyrantFxFn) != NULL) {
        RE2_FPTR_GET(work->fx_cb_primary, SuperTyrantFxFn)(work);
    }
    if (RE2_FPTR_GET(work->fx_cb_secondary, SuperTyrantFxFn) != NULL) {
        RE2_FPTR_GET(work->fx_cb_secondary, SuperTyrantFxFn)(work);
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
    work->dash_timer.u++;
}

void super_tyrant_init(SuperTyrantActor *work, s32 anim_bank_a, s32 anim_bank_b) {
    RE2_PTR_SET(((Re2GameState *)g_game_state)->pl_grab_cb_18304, void, (void *)super_tyrant_player_grab_update);
    work->routine.s_word = STYR_RTN_INTRO;
    work->anim_state.s_word = 0;
    skelanim_step_euler_keyframe(work, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), FX_ONE);
    work->floor_id = 5;
    work->ai_var_2 = 0;
    work->ai_var_1 = 0;
    work->ai_var_0 = 0;
    work->be_flg |= STYR_BE_FLAGS_INIT;
    if (((Re2GameState *)g_game_state)->sys_flags & STYR_GAME_FLAG_EASY) {
        work->hp = k_super_tyrant_easy_hp_bonus + STYR_INIT_BASE_HP;
    } else {
        work->hp = k_super_tyrant_normal_hp_bonus + STYR_INIT_BASE_HP;
    }
    work->ai_flags.s = 2;
    work->scale_param = 1;
    work->heart_phase = 0;
    work->col_rad_y = -STYR_INIT_COL_HEIGHT;
    work->fx_step_a.s = 0;
    work->fx_step_b = 0;
    RE2_FPTR_SET(work->fx_cb_primary, SuperTyrantFxFn, NULL);
    RE2_FPTR_SET(work->fx_cb_secondary, SuperTyrantFxFn, NULL);
    work->attack_cooldown = 0;
    work->dash_timer.s = 0;
    work->aura_light_active.s = 0;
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
    shadow_alloc_slot(work->shadow_work, 0, STYR_SHADOW_SIZE_PACKED, 0, &work->pos_x);
}

void super_tyrant_move(void *actor, s32 anim_bank_a, s32 anim_bank_b) {
    SuperTyrantActor *work = (SuperTyrantActor *)actor;
    RE2_FPTR_GET(k_super_tyrant_move_think_tbl[work->routine.bytes.routine_1], SuperTyrantMoveFn)(actor, anim_bank_a, anim_bank_b);
    RE2_FPTR_GET(k_super_tyrant_move_exec_tbl[work->routine.bytes.routine_1], SuperTyrantMoveFn)(actor, anim_bank_a, anim_bank_b);
    em_util_reset_anim_on_state(actor, work->prev_routine_word);
    work->prev_routine_word = work->routine.s_word;
}

void super_tyrant_idle_think(void) {

}

void super_tyrant_idle_exec(void *actor, s32 anim_bank_a, s32 anim_bank_b) {
    SuperTyrantActor *work = (SuperTyrantActor *)actor;
    if (work->routine.bytes.routine_2 == 0) {
        work->anim_state.s_word = STYR_ANIM_IDLE_POSE;
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_bank_a), RE2_PTR(void, anim_bank_b), FX_ONE);
    }
}

void super_tyrant_chase_think(void) {

}

static inline s32 iabs(s32 x) {
    return x < 0 ? -x : x;
}

void super_tyrant_chase_exec(SuperTyrantActor *work) {
    s16 ang = super_tyrant_angle_to_player(work);

    if (work->player_dist >= STYR_DIST_FAR_CHASE) {
        work->far_chase_flag = 1;
    }
    if (((Re2GameState *)g_game_state)->pl_hp < 0) {
        work->routine.s_word = STYR_RTN_VICTORY;
        return;
    }
    if (work->dash_timer.u >= STYR_DASH_COOLDOWN && iabs(ang) < STYR_AIM_CONE_HALF && work->player_dist >= STYR_DIST_DASH_MIN) {
        work->routine.s_word = STYR_RTN_DASH_CHARGE;
        work->dash_timer.u = 0;
    } else if (((Re2GameState *)g_game_state)->pl_hp >= 0 && work->attack_cooldown == 0) {
        u32 dist = STYR_DIST_SWIPE_NORM;
        if ((actor_rand_u8() & BIT_MASK_6) == 1) {
            dist = STYR_DIST_SWIPE_WIDE;
        }
        if (((Re2GameState *)g_game_state)->pl_hp < STYR_PL_HP_CAUTION) {
            dist = STYR_DIST_SWIPE_CLOSE;
        }
        if (work->player_dist < dist) {
            if (((Re2GameState *)g_game_state)->pl_hp >= STYR_PL_HP_DANGER) {
                if (iabs(ang) < STYR_SWIPE_CONE_MAX) {
                    if (work->prev_player_ang < ang && (u32)(actor_rand_u8() & 3) < 3U) {
                        work->routine.s_word = STYR_RTN_DOUBLE_SLASH;
                    } else if (ang < STYR_SWIPE_SINGLE_ANG_MAX && (u32)(actor_rand_u8() & 3) < 3U) {
                        work->routine.s_word = RE2_RTN_MOVE_2;
                    } else {
                        work->routine.s_word = STYR_RTN_DOUBLE_SLASH;
                    }
                } else {
                    goto far_check;
                }
            } else {
                work->routine.s_word = STYR_RTN_DOUBLE_SLASH;
            }
        } else {
        far_check:
            dist = STYR_DIST_CHARGE_NORM;
            if ((actor_rand_u8() & BIT_MASK_6) == STYR_CHARGE_RAND_TAG) {
                dist = STYR_DIST_CHARGE_SHORT;
            }
            if (work->player_dist > dist && work->player_dist < STYR_DIST_CHARGE_MAX && iabs(ang) < STYR_AIM_CONE_HALF && work->attack_cooldown == 0) {
                work->routine.s_word = STYR_RTN_DASH_CHARGE;
            } else {
                actor_turn_toward_xz(work, work->route_target_x, work->route_target_z, STYR_CHASE_TURN_RATE);
            }
        }
    }
    if (work->routine.bytes.routine_2 == 0) {
        em_util_step_anim_move_xz(work, 1, STYR_CHASE_ANIM_BLEND, 0);
        actor_turn_toward_xz(work, work->route_target_x, work->route_target_z, STYR_CHASE_TURN_RATE);
    }
    work->prev_player_ang = ang;
}

void super_tyrant_claw_swipe_think(void) {

}

void super_tyrant_claw_swipe_exec(SuperTyrantActor *work) {
    Re2SVec sv = k_super_tyrant_claw_swipe_ofs;
    SuperTyrantSwipeTargetPos pos;
    s32 ang;

    ang = super_tyrant_angle_to_player(work);
    switch (work->routine.bytes.routine_2) {
    case STYR_SWIPE_INIT:
        work->hit_confirmed = 0;
        work->anim_state.bytes.routine_1 = 0;
        work->routine.bytes.routine_2++;
    case STYR_SWIPE_ACTIVE:
        if (super_tyrant_check_claw_hit(work, STYR_CLAW_PART_IDX, STYR_SWIPE_HIT_FRM_START, STYR_SWIPE_HIT_FRM_END, STYR_SWIPE_ARC_MARGIN, ((Re2GameState *)g_game_state)->player_radius) != 0) {
            pad_rumble_add_small(8, 0);
            pad_rumble_add_ramp(STYR_RUMBLE_RAMP_DUR, STYR_RUMBLE_RAMP_START, STYR_RUMBLE_RAMP_END, 2);
            super_tyrant_stagger_player(work);
            sndmgr_queue_actor_sfx(5, work);
            work->attack_cooldown = STYR_SWIPE_COOLDOWN;
            if (!(work->ai_flags.u & 8)) {
                work->dash_timer.s = 0;
                super_tyrant_damage_player(STYR_SWIPE_DMG);
            }
        }
        work->routine.bytes.routine_2 += em_util_step_anim_move_xz(work, 2, STYR_SWIPE_ANIM_BLEND, 0);
        actor_turn_toward_xz(work, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, STYR_SWIPE_TURN_RATE);
        if (work->ai_flags.u & 8) {
            ((Re2GameState *)g_game_state)->scenario_flags |= STYR_SCEN_FLAG_GRAB_LOCK;
            if (work->hit_confirmed != 0 && (u16)(ang + STYR_GRAB_ANG_BIAS) < STYR_GRAB_ANG_SPAN && work->player_dist < STYR_GRAB_DIST_MAX) {
                actor_turn_toward_xz(g_player_actor, work->pos_x.w, work->pos_z.w, STYR_GRAB_PULL_TURN);
                camutil_rotate_vec_y(work->rot_y.s, &sv, &sv);
                pos.vx = work->pos_x.w + sv.vx;
                pos.vz = work->pos_z.w + sv.vz;
                em_util_move_toward_xz(&g_player_pos, &pos, STYR_GRAB_PULL_STEP);
            }
        }
        if (work->anim_state.bytes.routine_1 == STYR_GRAB_CHECK_FRM) {
            if (work->hit_confirmed != 0 && ((Re2GameState *)g_game_state)->pl_hp >= 0 && (u16)(ang + STYR_GRAB_ANG_BIAS) < STYR_GRAB_ANG_SPAN && work->player_dist < STYR_GRAB_DIST_MAX) {
                work->routine.word = STYR_RTN_GRAB_FOLLOWUP;
            }
            if (work->anim_state.bytes.routine_1 == STYR_GRAB_CHECK_FRM && (work->ai_flags.u & 8)) {
                work->routine.word = STYR_RTN_GRAB_FOLLOWUP;
            }
        }
        break;
    case STYR_SWIPE_FINISH:
        work->routine.word = RE2_RTN_MOVE_1;
        break;
    }
}

void super_tyrant_double_slash_think(void) {

}
