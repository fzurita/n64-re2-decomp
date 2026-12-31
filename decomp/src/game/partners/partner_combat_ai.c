/* game/partners/partner_combat_ai.c (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define PARTNER_SUB_STATE_AIM_READY    RE2_BE2(0x0100)
#define PARTNER_SUB_STATE_FIRE_CHECK   RE2_BE2(0x0200)
#define PARTNER_SUB_STATE_HOLSTER      RE2_BE2(0x0300)
#define PARTNER_ANIM_DRAW_GUN          RE2_BE4(0x09000700)
#define PARTNER_ANIM_HOLSTER_GUN       RE2_BE4(0x09010F00)
#define PARTNER_ANIM_TRACK_TURN        RE2_BE4(0x09030F00)
#define PARTNER_ANIM_RECOIL_RECOVER    RE2_BE4(0x10000700)
#define PARTNER_ANIM_AIM_BASE_FLAGS    0x0700
#define PARTNER_ANIM_STEP_NORMAL       0x0200
#define PARTNER_ANIM_STEP_HOLSTER      0x10100
#define PARTNER_ANIM_ID_FIRE_LOW       14
#define PARTNER_ANIM_ID_FIRE_MID       10
#define PARTNER_ANIM_ID_FIRE_HIGH      12
#define PARTNER_COMBAT_FLAG_GUN_DRAWN  0x12
#define PARTNER_COMBAT_FLAG_CLEAR_MASK 0xED
#define PARTNER_AI_FLAG_CAN_FIRE       0x4000
#define PARTNER_AI_FLAG_CLEAR_CAN_FIRE 0xBFFF
#define PARTNER_ATTR_TARGET_DOWN       0x2000
#define PARTNER_AIM_FLAG_LOW           0x2000
#define PARTNER_AIM_FLAG_LOCKED_MASK   0xA000
#define PARTNER_TURN_SPEED             0xD8
#define PARTNER_TURN_TOLERANCE         0x10
#define PARTNER_HOLD_AIM_FRAMES        30
#define PARTNER_HOLSTER_COOLDOWN       30
#define PARTNER_SHOT_COOLDOWN_INIT     6
#define PARTNER_SHOT_COOLDOWN_RELOAD   13
#define PARTNER_MUZZLE_OFS_X           0x8A
#define PARTNER_MUZZLE_OFS_Y           0x267
#define PARTNER_MUZZLE_OFS_Z           8
#define PARTNER_ESP_MUZZLE_FLASH       0x030A0E00
#define PARTNER_ESP_MUZZLE_SMOKE       0x01000E00
#define PARTNER_WPN_HIT_FLAG           0x20000

typedef enum PartnerGunDrawStep {
    PARTNER_DRAW_INIT = 0,
    PARTNER_DRAW_ANIMATE = 1,
    PARTNER_DRAW_DONE = 2
} PartnerGunDrawStep;

typedef enum PartnerGunTrackStep {
    PARTNER_TRACK_INIT = 0,
    PARTNER_TRACK_TURN = 1
} PartnerGunTrackStep;

typedef void (*PartnerFireAngleFn)(Re2Actor *, u16);
typedef struct {
    s16 a[5];
} PartnerAimAnimTable;
typedef struct {
    s32 w0;
    s32 w1;
} WeaponHitConeParams;
typedef void (*PartnerGunStateFn)(Re2Actor *, s32, s32);

extern RE2_FPTR_CELL(PartnerGunStateFn) k_partner_gun_state_table[];
extern u8 k_adaai_enemy_class_table[];
extern RE2_FPTR_CELL(PartnerFireAngleFn) k_partner_gun_fire_angle_table[];
extern PartnerAimAnimTable k_partner_aim_anim_ids;
extern Re2EspWork g_esp_slot_pool[];
extern WeaponHitConeParams k_partner_gun_hit_cone_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];

extern u8 esp_spawn_basic(s32, s32, void *, Re2SVec *);
extern void wpn_reset_hit_seq(Re2Actor *, WeaponHitConeParams *);
extern s32 wpn_check_hit_enemies(Re2Actor *, u32, WeaponHitConeParams *);
extern void wpn_update_aim_elevation(Re2Actor *, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void wpn_spawn_water_splash_ring(void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);

void partner_gun_dispatch_state(Re2Actor *partner, s32 anim_data, s32 skel_data) {
    RE2_FPTR_GET(k_partner_gun_state_table[partner->routine.bytes.routine_2], PartnerGunStateFn)(partner, anim_data, skel_data);
}

void partner_gun_noop_a(void) {

}

void partner_gun_draw_weapon(Re2Actor *partner, s32 anim_data, s32 skel_data) {
    switch (partner->routine.bytes.routine_3) {
    case PARTNER_DRAW_INIT:
        partner->anim_state.s_word = PARTNER_ANIM_DRAW_GUN;
        partner->ik_flg |= PARTNER_COMBAT_FLAG_GUN_DRAWN;
        partner->routine.bytes.routine_3 = 1;
        partner->swing_hit_flg = PARTNER_SHOT_COOLDOWN_INIT;
        partner->ai_flags_2b8 |= PARTNER_AI_FLAG_CAN_FIRE;
        if (partner->water_y != 0 && partner->water_y < partner->ground_y) {
            wpn_spawn_water_splash_ring(partner);
        }
    case PARTNER_DRAW_ANIMATE:
        if (RE2_PTR_GET(partner->target_actor, Re2Actor) != partner) {
            actor_turn_toward_xz(partner, RE2_PTR_GET(partner->target_actor, Re2Actor)->pos_x.w, RE2_PTR_GET(partner->target_actor, Re2Actor)->pos_z.w, PARTNER_TURN_SPEED);
        }
        partner->routine.bytes.routine_3 += skelanim_step_euler_keyframe(partner, RE2_PTR(void, anim_data), RE2_PTR(void, skel_data), PARTNER_ANIM_STEP_NORMAL);
        break;
    case PARTNER_DRAW_DONE:
        partner->routine.s16s.lo = PARTNER_SUB_STATE_AIM_READY;
        partner->anim_state.sbytes.routine_2 = 7;
        break;
    }
}

void partner_gun_check_target_alive(Re2Actor *partner) {
    Re2Actor *p = RE2_PTR_GET(partner->target_actor, Re2Actor);

    if (p->invuln_timer == 0 && p->hp >= 0) {
        if (!(p->status_flags & PARTNER_ATTR_TARGET_DOWN)) {
            if (--partner->swing_hit_flg >= 0) {
                partner->routine.s16s.lo = PARTNER_SUB_STATE_FIRE_CHECK;
            } else {
                partner->routine.s16s.lo = PARTNER_SUB_STATE_FIRE_CHECK;
                partner->swing_hit_flg = PARTNER_SHOT_COOLDOWN_RELOAD;
            }
            return;
        }
        if ((partner->status_flags & 1) && (partner->target_dist & PARTNER_AIM_FLAG_LOW)) {
            if (--partner->swing_hit_flg >= 0) {
                partner->routine.s16s.lo = PARTNER_SUB_STATE_FIRE_CHECK;
            } else {
                partner->routine.s16s.lo = PARTNER_SUB_STATE_FIRE_CHECK;
                partner->swing_hit_flg = PARTNER_SHOT_COOLDOWN_RELOAD;
            }
            return;
        }
        if (p->hp < 0 || (p->status_flags & PARTNER_ATTR_TARGET_DOWN)) {
            partner->routine.s16s.lo = PARTNER_SUB_STATE_HOLSTER;
        }
    } else {
        partner->routine.s16s.lo = PARTNER_SUB_STATE_HOLSTER;
    }
}

void partner_gun_check_fire_angle(Re2Actor *partner) {
    if (!(partner->ai_flags_2b8 & PARTNER_AI_FLAG_CAN_FIRE)) {
        partner->routine.s16s.lo = PARTNER_SUB_STATE_HOLSTER;
        return;
    }
    if (!(partner->target_dist & PARTNER_AIM_FLAG_LOCKED_MASK) || (partner->anim_state.bytes.routine_2 == 0)) {
        RE2_FPTR_GET(k_partner_gun_fire_angle_table[k_adaai_enemy_class_table[RE2_PTR_GET(partner->target_actor, Re2Actor)->id - EM_ID_ZOMBIE_COP]], PartnerFireAngleFn)(partner, partner->status_flags);
    }
}

void partner_gun_hold_aim_wait(Re2Actor *partner, s32 anim_data, s32 skel_data) {
    PartnerAimAnimTable tbl = k_partner_aim_anim_ids;
    s32 idx = partner->target_dist >> 13;

    if (partner->routine.bytes.routine_3 == 0) {
        s32 v;
        partner->routine.bytes.routine_3 = 1;
        if ((RE2_PTR_ADDR(partner) << 1) & 1U) { idx = anim_data; }
        v = tbl.a[idx & HALFWORD_MASK];
        partner->timer = PARTNER_HOLD_AIM_FRAMES;
        partner->anim_state.s_word = RE2_BE4((v << 24) + PARTNER_ANIM_AIM_BASE_FLAGS);
    }
    skelanim_step_euler_keyframe(partner, RE2_PTR(void, anim_data), RE2_PTR(void, skel_data), PARTNER_ANIM_STEP_NORMAL);
    if (--partner->timer == 0) {
        partner->routine.s16s.lo = PARTNER_SUB_STATE_HOLSTER;
    }
}

void partner_gun_noop_b(void) {

}

void partner_gun_fire_shot(Re2Actor *partner, s32 anim_data, s32 skel_data) {
    s16 arr[5] = { 0, PARTNER_ANIM_ID_FIRE_LOW, PARTNER_ANIM_ID_FIRE_MID, 0, PARTNER_ANIM_ID_FIRE_HIGH };
    Re2SVec sv;
    u8 saved;
    void *p;
    u32 idx;
    s32 res;

    if (partner->routine.bytes.routine_3 == 0) {
        saved = partner->id;
        partner->routine.bytes.routine_3 = 1;
        partner->anim_state.s_word = RE2_BE4((arr[partner->target_dist >> 13] << 24) + PARTNER_ANIM_AIM_BASE_FLAGS);
        partner->id = 1;
        wpn_update_aim_elevation(partner, RE2_PTR_GET(partner->parts, Re2PartsWork)[14].world_y.w, 3);
        partner->id = saved;
        wpn_reset_hit_seq(partner, &k_partner_gun_hit_cone_params[k_wpn_aim_pitch_to_cone_idx[(u32)partner->be_flg >> 29]]);
        partner->ai_flags_2b8 &= PARTNER_AI_FLAG_CLEAR_CAN_FIRE;
        if (partner->water_y != 0 && partner->water_y < partner->ground_y) {
            wpn_spawn_water_splash_ring(partner);
        }
        p = RE2_PTR_GET(partner->parts, Re2PartsWork)[11].world_mtx;
        sv.vx = PARTNER_MUZZLE_OFS_X;
        sv.vy = PARTNER_MUZZLE_OFS_Y;
        sv.vz = PARTNER_MUZZLE_OFS_Z;
        esp_spawn_basic(PARTNER_ESP_MUZZLE_FLASH, 0, p, &sv);
        g_esp_slot_pool[esp_spawn_basic(PARTNER_ESP_MUZZLE_SMOKE, 0, p, &sv)].sub_phase = 1;
    }
    idx = (u32)partner->be_flg >> 29;
    res = wpn_check_hit_enemies(partner, idx | PARTNER_WPN_HIT_FLAG, &k_partner_gun_hit_cone_params[k_wpn_aim_pitch_to_cone_idx[idx]]);
    if (res != 0 && res != INVALID_IDX_U8) {
        partner->ai_flags_2b8 |= PARTNER_AI_FLAG_CAN_FIRE;
    }
    if (skelanim_step_euler_keyframe(partner, RE2_PTR(void, anim_data), RE2_PTR(void, skel_data), PARTNER_ANIM_STEP_NORMAL) != 0) {
        partner->routine.s16s.lo = PARTNER_SUB_STATE_AIM_READY;
    }
}

void partner_gun_noop_c(void) {

}

void partner_gun_holster_weapon(Re2Actor *partner, s32 anim_data, s32 skel_data) {
    if (partner->routine.bytes.routine_3 == 0) {
        partner->routine.bytes.routine_3 = 1U;
        partner->anim_state.s_word = PARTNER_ANIM_HOLSTER_GUN;
    }
    if (skelanim_step_euler_keyframe(partner, RE2_PTR(void, anim_data), RE2_PTR(void, skel_data), PARTNER_ANIM_STEP_HOLSTER) != 0) {
        partner->routine.s_word = RE2_RTN_MOVE_0;
        partner->shoot_cooldown = PARTNER_HOLSTER_COOLDOWN;
        partner->ik_flg &= PARTNER_COMBAT_FLAG_CLEAR_MASK;
    }
}

void partner_gun_noop_d(void) {

}

void partner_gun_recoil_recover(Re2Actor *partner, s32 anim_data, s32 skel_data) {
    if (partner->routine.bytes.routine_3 == 0) {
        partner->routine.bytes.routine_3 = 1U;
        partner->anim_state.s_word = PARTNER_ANIM_RECOIL_RECOVER;
    }
    if (skelanim_step_euler_keyframe(partner, RE2_PTR(void, anim_data), RE2_PTR(void, skel_data), PARTNER_ANIM_STEP_NORMAL) != 0) {
        partner->routine.s16s.lo = PARTNER_SUB_STATE_AIM_READY;
    }
}

void partner_gun_noop_e(void) {

}

void partner_gun_track_target_yaw(Re2Actor *partner) {
    u8 sub_step;
    Re2Actor *target;

    sub_step = partner->routine.bytes.routine_3;
    switch (sub_step) {
    case PARTNER_TRACK_INIT:
        partner->routine.bytes.routine_3 = 1U;
        partner->anim_state.s_word = PARTNER_ANIM_TRACK_TURN;

    case PARTNER_TRACK_TURN:
        target = RE2_PTR_GET(partner->target_actor, Re2Actor);
        actor_turn_toward_xz(partner, target->pos_x.w, target->pos_z.w, PARTNER_TURN_SPEED);
        if (actor_calc_turn_step_xz(partner, target->pos_x.w, target->pos_z.w, PARTNER_TURN_TOLERANCE) == 0) {
            partner->routine.s16s.lo = PARTNER_SUB_STATE_AIM_READY;
        }
        return;
    }
}

void partner_gun_noop_f(void) {

}
