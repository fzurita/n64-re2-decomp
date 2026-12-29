/* enemies/licker/em_licker_leap.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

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
    LickerWork *attacker;
    u8 pad254[0x1B];
    u8 invuln_flag;
    u8 pad270[0x1C];
    u32 dist_to_target;
    u8 pad290[0x34];
    LickerWork *target;
    u16 status_flags;
    u8 pad2CA[4];
    s8 attack_kind;
    s8 blood_step;
    u8 pad2D0[8];
    void *blood_cb;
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
extern void pl_apply_damage(s32, s32);
extern void sndmgr_queue_actor_sfx(s32, LickerWork *);
extern u32 skelanim_step_mtx_keyframe(LickerWork *, s32, s32, s32);
extern s32 licker_calc_signed_angle_to_player(LickerWork *);
extern void camutil_rotate_vec_y();
extern s32 licker_spawn_esp_part();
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
        if (work->status_flags & 2) {
            work->anim.word = 0x06000300;
            work->routine.state.step++;
        } else {
            work->routine.state.step = 2;
            goto case_2;
        }
    case LICKER_LEAP_UNCROUCH:
        work->routine.state.step += skelanim_step_mtx_keyframe(work, anim_ptr, model_ptr, 0x10400);
        break;
    case LICKER_LEAP_WINDUP_INIT:
    case_2:
        work->attack_kind = 3;
        work->accel_x = -10;
        work->accel_y = 0;
        work->status_flags &= ~2;
        sndmgr_queue_actor_sfx(8, work);
        work->routine.state.step++;
    case LICKER_LEAP_WINDUP_ANIM:
        work->routine.state.step += em_util_step_anim_secondary(work, 0x1F, 0, 0);
        actor_turn_toward_xz(work, work->target->pos_x, work->target->pos_z, 6);
        break;
    case LICKER_LEAP_LAUNCH:
        work->vel_x = 550;
        work->vel_y = -245;
        work->accel_x = -8;
        work->accel_y = 35;
        work->pos_y.w -= 0x72F;
        work->status_flags |= 0x200;
        work->routine.state.step++;
    case LICKER_LEAP_AIR_SLASH:
        work->routine.state.step += em_util_step_anim_secondary(work, 0x20, 0, 0);
        actor_turn_toward_xz(work, work->target->pos_x, work->target->pos_z, 0x20);
        if (work->target->invuln_flag == 0 && (u32)(work->anim.parts.frame - 0xB) < 4U) {
            if ((u32)(licker_calc_signed_angle_to_player(work) + 0xC7) < 0x38FU && work->dist_to_target < 0x898U && work->hit_applied == 0) {
                work->blood_cb = licker_update_leap_slash_blood;
                work->blood_step = 0;
                work->hit_applied = 1;
                work->target->attacker = work;
                pad_rumble_add_small(10, 0);
                pad_rumble_add_ramp(22, 255, 50, 3);
                pad_rumble_add_ramp(12, 55, 40, 22);
                pl_apply_damage((work->target->hp >= 111) ? 100 : 80, 0);
                sndmgr_queue_actor_sfx(10, work);
                p = work->target;
                if (p->hp < 0) {
                    p->hp = -1;
                    off18 = 0x18000;
                    mask = 0x04000100;
                    {
                        GameStateHigh *g18;
                        g_player_state_word.routine_word = 0x03000000;
                        g18 = (GameStateHigh *)((u8 *)&g_game_state + off18);
                        g18->sys_flags |= mask;
                        g18->damage_dir = (u8)actor_same_facing_hemi(work, &g_player_actor);
                    }
                } else {
                    if (p->hp < 40) {
                        p->hp = 40;
                    }
                    work->target->routine.word = 0x02020000;
                    work->target->routine.state.sub += actor_same_facing_hemi(work, &g_player_actor);
                }
            }
        }
        break;
    case LICKER_LEAP_FALL_LAND:
        work->anim.word = 0x201C0000;
        if (work->base_y - 0x60F < work->pos_y.w) {
            work->accel_x = -60;
            work->vel_y = 0;
            work->accel_y = 0;
            work->pos_y.w = work->base_y;
            work->status_flags &= ~0x200;
            work->routine.state.step++;
            goto case_7;
        }
        break;
    case LICKER_LEAP_RECOVER:
    case_7:
        if (em_util_step_anim_secondary(work, 0x21, 0, 0) != 0) {
            work->routine.word = 0x010F0000;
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

    if (((u32)work << 1) & 1U) {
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

static __inline__ void split_cse(s32 flag) { if (flag) { camutil_rotate_vec_y(); } }

void licker_update_leap_slash_blood(LickerBloodWork *work) {
    BloodSVecSet blood_vecs;
    blood_vecs = k_licker_leap_blood_vec;
    if (!(work->blood_step & 1)) {
        s32 ang;
        if ((((u32)work << 1) & 1U)) { work->blood_step = 0; }
        ang = (s16)(g_game_state.damage_dir * 0x800);
        camutil_rotate_vec_y(ang, &blood_vecs.v[work->blood_step >> 1], &blood_vecs.v[work->blood_step >> 1]);
        licker_spawn_esp_part(&g_player_actor, 0, 2, 0x2400, 0, 0, &blood_vecs.v[work->blood_step >> 1]);
    }
    work->blood_step += 1;
    if (work->blood_step == 7) {
        work->blood_cb = 0;
    }
}
