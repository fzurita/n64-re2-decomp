/* enemies/licker/em_licker_leap.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"

#define LICKER_FLAG_CROUCHED       0x0002
#define LICKER_FLAG_AIRBORNE       0x0200
#define LICKER_ANIM_UNCROUCH       0x06000300
#define LICKER_UNCROUCH_ANIM_SPEED 0x10400
#define LICKER_ATTACK_LEAP_SLASH   3
#define LICKER_WINDUP_ACCEL_X      (-10)
#define LICKER_SFX_LEAP_WINDUP     8
#define LICKER_SFX_LEAP_HIT        10
#define LICKER_ANIM_LEAP_WINDUP    0x1F
#define LICKER_WINDUP_TURN_RATE    6
#define LICKER_LAUNCH_VEL_X        550
#define LICKER_LAUNCH_VEL_Y        (-245)
#define LICKER_LAUNCH_ACCEL_X      (-8)
#define LICKER_LAUNCH_ACCEL_Y      35
#define LICKER_LAUNCH_Y_OFFSET     0x72F
#define LICKER_ANIM_LEAP_SLASH     0x20
#define LICKER_AIR_TURN_RATE       0x20
#define LICKER_HIT_FRAME_START     0xB
#define LICKER_HIT_FRAME_WINDOW    4U
#define LICKER_HIT_ANGLE_OFFSET    0xC7
#define LICKER_HIT_ANGLE_RANGE     0x38FU
#define LICKER_HIT_DIST_MAX        0x898U
#define LICKER_DMG_HP_THRESH       111
#define LICKER_DMG_HIGH            100
#define LICKER_DMG_LOW             80
#define LICKER_SURVIVE_HP_MIN      40
#define GAMESTATE_HIGH_OFFSET      0x18000
#define SYS_FLAG_PLAYER_LEAP_KILL  0x04000100
#define PL_RTN_DAMAGE_SLASH        0x02020000
#define LICKER_ANIM_FALL_POSE      0x201C0000
#define LICKER_LAND_Y_THRESH       0x60F
#define LICKER_LAND_DECEL_X        (-60)
#define LICKER_ANIM_LEAP_RECOVER   0x21
#define LICKER_RTN_POST_LEAP       0x010F0000
#define LICKER_BLOOD_ESP_PARAM     0x2400
#define LICKER_BLOOD_STEPS_MAX     7
#define LICKER_RUMBLE_SMALL_DUR    10
#define LICKER_RUMBLE_RAMP1_DUR    22
#define LICKER_RUMBLE_RAMP1_START  255
#define LICKER_RUMBLE_RAMP1_END    50
#define LICKER_RUMBLE_RAMP2_DUR    12
#define LICKER_RUMBLE_RAMP2_START  55
#define LICKER_RUMBLE_RAMP2_END    40
#define LICKER_RUMBLE_RAMP2_DELAY  22

typedef enum LickerLeapSlashStep {
    LICKER_LEAP_INIT        = 0,
    LICKER_LEAP_UNCROUCH    = 1,
    LICKER_LEAP_WINDUP_INIT = 2,
    LICKER_LEAP_WINDUP_ANIM = 3,
    LICKER_LEAP_LAUNCH      = 4,
    LICKER_LEAP_AIR_SLASH   = 5,
    LICKER_LEAP_FALL_LAND   = 6,
    LICKER_LEAP_RECOVER     = 7
} LickerLeapSlashStep;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct LickerWork LickerWork;
struct LickerWork {
    u8 pad0[4];
    union {
        u32 word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 flag;
        } state;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    union {
        s32 w;
        struct {
            s16 hi;
            u16 lo;
        } h;
    } pos_y;
    s32 pos_z;
    u8 pad34[0x1AC];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        u32 word;
        struct {
            u8 kind;
            u8 frame;
            u8 step;
            u8 flag;
        } parts;
    } anim;
    u8 pad1EC[6];
    s16 hp;
    s16 hit_applied;
    u8 pad1F6[0x5A];
    F5_PTR_CELL(LickerWork) attacker;
    u8 pad254[0x1B];
    u8 invuln_flag;
    u8 pad270[0x1C];
    u32 dist_to_target;
    u8 pad290[0x34];
    F5_PTR_CELL(LickerWork) target;
    u16 status_flags;
    u8 pad2CA[4];
    s8 attack_kind;
    s8 blood_step;
    u8 pad2D0[8];
    F5_PTR_CELL(void) blood_cb;
    u8 pad2DC[1];
    s8 accel_x;
    s16 accel_y;
    s16 base_y;
};
typedef struct {
    u8 pad0[0x19A3C];
    u32 sys_flags;
    u8 pad19A40[0x234];
    s16 damage_dir;
} GameState;
typedef struct {
    u32 routine_word;
} PlayerStateWord;
typedef struct {
    u8 pad0[0x1A3C];
    u32 sys_flags;
    u8 pad1[0x234];
    s16 damage_dir;
} GameStateHigh;
typedef struct { s16 vx, vy, vz, pad; } BloodSVec;
typedef struct { BloodSVec v[4]; } BloodSVecSet;
typedef struct { u8 pad0[0x2CF]; u8 blood_step; u8 pad1[8]; s32 blood_cb; } LickerBloodWork;

extern GameState g_game_state;
extern s32 g_player_actor;
extern PlayerStateWord g_player_state_word;
extern SVECTOR k_licker_leap_slash_vec;
extern BloodSVecSet k_licker_leap_blood_vec;

extern void actor_apply_local_vel_xz(LickerWork *, s32);
extern void actor_turn_toward_xz(LickerWork *, s32, s32, s32);
extern s32 actor_same_facing_hemi(LickerWork *, void *);
extern u32 em_util_step_anim_secondary(LickerWork *, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 pl_apply_damage(s32, s32);
extern void sndmgr_queue_actor_sfx(s32, LickerWork *);
extern s32 skelanim_step_mtx_keyframe(LickerWork *, void *, void *, u32);
extern s32 licker_calc_signed_angle_to_player(LickerWork *);
extern void camutil_rotate_vec_y(s16, void *, void *);
extern void licker_spawn_esp_part(void *, s32, s32, s32, s16, s32, void *);
void licker_update_leap_slash_blood(LickerBloodWork *work);

void licker_state_leap_slash(LickerWork *work, s32 anim_ptr, s32 model_ptr) {
    SVECTOR vec = k_licker_leap_slash_vec;
    LickerWork *p;
    u32 off18;
    u32 mask;

    switch (work->routine.state.step) {
    case LICKER_LEAP_INIT:
        work->vel_x = 0;
        work->vel_z = 0;
        work->vel_y = 0;
        work->accel_x = 0;
        work->accel_y = 0;
        work->hit_applied = 0;
        work->base_y = work->pos_y.h.lo;
        if (work->status_flags & LICKER_FLAG_CROUCHED) {
            work->anim.word = LICKER_ANIM_UNCROUCH;
            work->routine.state.step++;
        } else {
            work->routine.state.step = LICKER_LEAP_WINDUP_INIT;
            goto case_2;
        }
    case LICKER_LEAP_UNCROUCH:
        work->routine.state.step += skelanim_step_mtx_keyframe(work, F5_PTR(void, anim_ptr), F5_PTR(void, model_ptr), LICKER_UNCROUCH_ANIM_SPEED);
        break;
    case LICKER_LEAP_WINDUP_INIT:
    case_2:
        work->attack_kind = LICKER_ATTACK_LEAP_SLASH;
        work->accel_x = LICKER_WINDUP_ACCEL_X;
        work->accel_y = 0;
        work->status_flags &= ~LICKER_FLAG_CROUCHED;
        sndmgr_queue_actor_sfx(LICKER_SFX_LEAP_WINDUP, work);
        work->routine.state.step++;
    case LICKER_LEAP_WINDUP_ANIM:
        work->routine.state.step += em_util_step_anim_secondary(work, LICKER_ANIM_LEAP_WINDUP, 0, 0);
        actor_turn_toward_xz(work, F5_PTR_GET(work->target, LickerWork)->pos_x, F5_PTR_GET(work->target, LickerWork)->pos_z, LICKER_WINDUP_TURN_RATE);
        break;
    case LICKER_LEAP_LAUNCH:
        work->vel_x = LICKER_LAUNCH_VEL_X;
        work->vel_y = LICKER_LAUNCH_VEL_Y;
        work->accel_x = LICKER_LAUNCH_ACCEL_X;
        work->accel_y = LICKER_LAUNCH_ACCEL_Y;
        work->pos_y.w -= LICKER_LAUNCH_Y_OFFSET;
        work->status_flags |= LICKER_FLAG_AIRBORNE;
        work->routine.state.step++;
    case LICKER_LEAP_AIR_SLASH:
        work->routine.state.step += em_util_step_anim_secondary(work, LICKER_ANIM_LEAP_SLASH, 0, 0);
        actor_turn_toward_xz(work, F5_PTR_GET(work->target, LickerWork)->pos_x, F5_PTR_GET(work->target, LickerWork)->pos_z, LICKER_AIR_TURN_RATE);
        if (F5_PTR_GET(work->target, LickerWork)->invuln_flag == 0 && (u32)(work->anim.parts.frame - LICKER_HIT_FRAME_START) < LICKER_HIT_FRAME_WINDOW) {
            if ((u32)(licker_calc_signed_angle_to_player(work) + LICKER_HIT_ANGLE_OFFSET) < LICKER_HIT_ANGLE_RANGE && work->dist_to_target < LICKER_HIT_DIST_MAX && work->hit_applied == 0) {
                F5_PTR_SET(work->blood_cb, void, licker_update_leap_slash_blood);
                work->blood_step = 0;
                work->hit_applied = 1;
                F5_PTR_SET(F5_PTR_GET(work->target, LickerWork)->attacker, LickerWork, work);
                pad_rumble_add_small(LICKER_RUMBLE_SMALL_DUR, 0);
                pad_rumble_add_ramp(LICKER_RUMBLE_RAMP1_DUR, LICKER_RUMBLE_RAMP1_START, LICKER_RUMBLE_RAMP1_END, 3);
                pad_rumble_add_ramp(LICKER_RUMBLE_RAMP2_DUR, LICKER_RUMBLE_RAMP2_START, LICKER_RUMBLE_RAMP2_END, LICKER_RUMBLE_RAMP2_DELAY);
                pl_apply_damage((F5_PTR_GET(work->target, LickerWork)->hp >= LICKER_DMG_HP_THRESH) ? LICKER_DMG_HIGH : LICKER_DMG_LOW, 0);
                sndmgr_queue_actor_sfx(LICKER_SFX_LEAP_HIT, work);
                p = F5_PTR_GET(work->target, LickerWork);
                if (p->hp < 0) {
                    p->hp = -1;
                    off18 = GAMESTATE_HIGH_OFFSET;
                    mask = SYS_FLAG_PLAYER_LEAP_KILL;
                    {
                        GameStateHigh *g18;
                        g_player_state_word.routine_word = RE2_RTN_DEAD_0;
                        g18 = (GameStateHigh *)((u8 *)&g_game_state + off18);
                        g18->sys_flags |= mask;
                        g18->damage_dir = (u8)actor_same_facing_hemi(work, &g_player_actor);
                    }
                } else {
                    if (p->hp < LICKER_SURVIVE_HP_MIN) {
                        p->hp = LICKER_SURVIVE_HP_MIN;
                    }
                    F5_PTR_GET(work->target, LickerWork)->routine.word = PL_RTN_DAMAGE_SLASH;
                    F5_PTR_GET(work->target, LickerWork)->routine.state.sub += actor_same_facing_hemi(work, &g_player_actor);
                }
            }
        }
        break;
    case LICKER_LEAP_FALL_LAND:
        work->anim.word = LICKER_ANIM_FALL_POSE;
        if (work->base_y - LICKER_LAND_Y_THRESH < work->pos_y.w) {
            work->accel_x = LICKER_LAND_DECEL_X;
            work->vel_y = 0;
            work->accel_y = 0;
            work->pos_y.w = work->base_y;
            work->status_flags &= ~LICKER_FLAG_AIRBORNE;
            work->routine.state.step++;
            goto case_7;
        }
        break;
    case LICKER_LEAP_RECOVER:
    case_7:
        if (em_util_step_anim_secondary(work, LICKER_ANIM_LEAP_RECOVER, 0, 0) != 0) {
            work->routine.word = LICKER_RTN_POST_LEAP;
        }
        break;
    }

    work->pos_y.w += work->vel_y;
    actor_apply_local_vel_xz(work, 0);
    work->vel_x += work->accel_x;
    work->vel_y += work->accel_y;
    if (work->vel_x < 0) {
        work->accel_x = 0;
        work->vel_x = 0;
    }

    if ((F5_PTR_ADDR(work) << 1) & 1U) {
        u32 d0 = ((u32 *)work)[10];
        u32 d1 = ((u32 *)work)[11];
        u32 d2 = ((u32 *)work)[12];
        u32 d3 = ((u32 *)work)[13];
        off18 = work->dist_to_target;
        mask = work->anim.word;
        ((u32 *)work)[30] = off18 ^ mask;
        ((u32 *)work)[20] = d0;
        ((u32 *)work)[21] = d1;
        ((u32 *)work)[22] = d2;
        ((u32 *)work)[23] = d3;
        return;
    }
}

static __inline__ void split_cse(s32 flag) { if (flag) { camutil_rotate_vec_y(0, NULL, NULL); } }

void licker_update_leap_slash_blood(LickerBloodWork *work) {
    BloodSVecSet blood_vecs;
    blood_vecs = k_licker_leap_blood_vec;
    if (!(work->blood_step & 1)) {
        s32 ang;
        if ((F5_PTR_ADDR(work) << 1) & 1U) { work->blood_step = 0; }
        ang = (s16)(g_game_state.damage_dir * ANGLE_180);
        camutil_rotate_vec_y(ang, &blood_vecs.v[work->blood_step >> 1], &blood_vecs.v[work->blood_step >> 1]);
        licker_spawn_esp_part(&g_player_actor, 0, 2, LICKER_BLOOD_ESP_PARAM, 0, 0, &blood_vecs.v[work->blood_step >> 1]);
    }
    work->blood_step += 1;
    if (work->blood_step == LICKER_BLOOD_STEPS_MAX) {
        work->blood_cb = 0;
    }
}
