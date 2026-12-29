/* game/partners/partner_combat_ai.c (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define PARTNER_SUB_STATE_AIM_READY    0x0100
#define PARTNER_SUB_STATE_FIRE_CHECK   0x0200
#define PARTNER_SUB_STATE_HOLSTER      0x0300
#define PARTNER_ANIM_DRAW_GUN          0x09000700
#define PARTNER_ANIM_HOLSTER_GUN       0x09010F00
#define PARTNER_ANIM_TRACK_TURN        0x09030F00
#define PARTNER_ANIM_RECOIL_RECOVER    0x10000700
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

typedef struct PartnerDrawWork PartnerDrawWork;
struct PartnerDrawWork {
    u8 pad0[6];
    union {
        s16 sub_state_word;
        struct {
            u8 sub_mode;
            u8 sub_step;
        } b;
    } u06;
    u8 pad1[0x28 - 8];
    s32 pos_x;
    u8 pad2[4];
    s32 pos_z;
    u8 pad3[0x1A8 - 0x34];
    s16 water_depth;
    u8 pad4[0x1E8 - 0x1AA];
    union {
        s32 anim_state;
        struct {
            u8 pad[2];
            s8 anim_speed;
        } b;
    } u1e8;
    u8 pad5[0x207 - 0x1EC];
    s8 shot_cooldown;
    u8 pad6[0x250 - 0x208];
    F5_PTR_CELL(PartnerDrawWork) target_actor;
    u8 pad7[0x25C - 0x254];
    u8 combat_flags;
    u8 pad8[1];
    s16 foot_height;
    u8 pad9[0x2B8 - 0x260];
    u16 ai_flags;
};
typedef struct PartnerTargetCheckWork PartnerTargetCheckWork;
struct PartnerTargetCheckWork {
    u8 pad0[6];
    s16 sub_state_word;
    u8 pad1[0x1AA - 8];
    u16 attr_flags;
    u8 pad2[0x1F0 - 0x1AC];
    u16 aim_flags;
    s16 hp;
    u8 pad3[0x207 - 0x1F4];
    s8 shot_cooldown;
    u8 pad4[0x250 - 0x208];
    F5_PTR_CELL(PartnerTargetCheckWork) target_actor;
    u8 pad5[0x26F - 0x254];
    u8 dead_flag;
};
typedef struct {
    u8 pad[8];
    u8 actor_id;
} PartnerTargetIdView;
typedef struct {
    u8 pad0[6];
    s16 sub_state_word;
    u8 pad8[0x1A2];
    u16 attr_flags;
    u8 pad1AC[0x3E];
    u8 anim_speed;
    u8 pad1EB[5];
    u16 aim_flags;
    u8 pad1F2[0x5E];
    F5_PTR_CELL(PartnerTargetIdView) target_actor;
    u8 pad254[0x64];
    u16 ai_flags;
} PartnerFireAngleWork;
typedef void (*PartnerFireAngleFn)(PartnerFireAngleWork *, u16);
typedef struct {
    s16 a[5];
} PartnerAimAnimTable;
typedef struct {
    u8 pad0[6];
    union {
        s16 sub_state_word;
        struct {
            u8 sub_mode;
            u8 sub_step;
        } b;
    } u06;
    u8 pad8[0x1E0];
    s32 anim_state;
    u8 pad1EC[4];
    u16 aim_flags;
    u8 pad1F2[2];
    s16 hold_timer;
} PartnerHoldAimWork;
typedef struct {
    u8 pad0[4];
    union {
        s32 word;
        struct {
            u8 routine_0;
            u8 routine_1;
            u8 sub_mode;
            u8 sub_step;
        } b;
    } state;
    u8 pad8[0x1E0];
    s32 anim_state;
    u8 pad1EC[0x70];
    u8 combat_flags;
    u8 pad25D[0x69];
    s8 holster_cooldown;
} PartnerHolsterWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x1B];
    s8 render_layer;
    u8 pad1C[0x60];
} EspSlotEntry;
typedef struct {
    u8 pad0[0x1060];
    u8 muzzle_part_mtx;
    u8 pad1061[0x47F];
    s32 aim_pivot_y;
} PartnerWeaponPartsWork;
typedef struct {
    u32 actor_flags;
    u8 pad4[2];
    union {
        s16 s;
        struct {
            u8 b0;
            u8 b1;
        } b;
    } sub_state;
    u8 actor_id;
    u8 pad9[0x19F];
    s16 water_depth;
    u8 pad1AA[0x3E];
    s32 anim_state;
    u8 pad1EC[4];
    u16 aim_flags;
    u8 pad1F2[0x42];
    F5_PTR_CELL(PartnerWeaponPartsWork) parts_ptr;
    u8 pad238[0x26];
    s16 foot_height;
    u8 pad260[0x58];
    u16 ai_flags;
} PartnerFireShotWork;
typedef struct {
    s32 w0;
    s32 w1;
} WeaponHitConeParams;
typedef s32 (*PartnerGunStateFn)();

extern F5_FPTR_CELL(PartnerGunStateFn) k_partner_gun_state_table[];
extern u8 k_adaai_enemy_class_table[];
extern F5_FPTR_CELL(PartnerFireAngleFn) k_partner_gun_fire_angle_table[];
extern PartnerAimAnimTable k_partner_aim_anim_ids;
extern EspSlotEntry g_esp_slot_pool[];
extern WeaponHitConeParams k_partner_gun_hit_cone_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];

extern u8 esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern void wpn_reset_hit_seq(PartnerFireShotWork *, WeaponHitConeParams *);
extern s32 wpn_check_hit_enemies(PartnerFireShotWork *, u32, WeaponHitConeParams *);
extern void wpn_update_aim_elevation(PartnerFireShotWork *, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void wpn_spawn_water_splash_ring(void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);

void partner_gun_dispatch_state(PartnerDrawWork *partner, s32 anim_data, s32 skel_data) {
    F5_FPTR_GET(k_partner_gun_state_table[partner->u06.b.sub_mode], PartnerGunStateFn)();
}

void partner_gun_noop_a(void) {

}

void partner_gun_draw_weapon(PartnerDrawWork *partner, s32 anim_data, s32 skel_data) {
    switch (partner->u06.b.sub_step) {
    case PARTNER_DRAW_INIT:
        partner->u1e8.anim_state = PARTNER_ANIM_DRAW_GUN;
        partner->combat_flags |= PARTNER_COMBAT_FLAG_GUN_DRAWN;
        partner->u06.b.sub_step = 1;
        partner->shot_cooldown = PARTNER_SHOT_COOLDOWN_INIT;
        partner->ai_flags |= PARTNER_AI_FLAG_CAN_FIRE;
        if (partner->water_depth != 0 && partner->water_depth < partner->foot_height) {
            wpn_spawn_water_splash_ring(partner);
        }
    case PARTNER_DRAW_ANIMATE:
        if (F5_PTR_GET(partner->target_actor, PartnerDrawWork) != partner) {
            actor_turn_toward_xz(partner, F5_PTR_GET(partner->target_actor, PartnerDrawWork)->pos_x, F5_PTR_GET(partner->target_actor, PartnerDrawWork)->pos_z, PARTNER_TURN_SPEED);
        }
        partner->u06.b.sub_step += skelanim_step_euler_keyframe(partner, F5_PTR(void, anim_data), F5_PTR(void, skel_data), PARTNER_ANIM_STEP_NORMAL);
        break;
    case PARTNER_DRAW_DONE:
        partner->u06.sub_state_word = PARTNER_SUB_STATE_AIM_READY;
        partner->u1e8.b.anim_speed = 7;
        break;
    }
}

void partner_gun_check_target_alive(PartnerTargetCheckWork *partner) {
    PartnerTargetCheckWork *p = F5_PTR_GET(partner->target_actor, PartnerTargetCheckWork);

    if (p->dead_flag == 0 && p->hp >= 0) {
        if (!(p->attr_flags & PARTNER_ATTR_TARGET_DOWN)) {
            if (--partner->shot_cooldown >= 0) {
                partner->sub_state_word = PARTNER_SUB_STATE_FIRE_CHECK;
            } else {
                partner->sub_state_word = PARTNER_SUB_STATE_FIRE_CHECK;
                partner->shot_cooldown = PARTNER_SHOT_COOLDOWN_RELOAD;
            }
            return;
        }
        if ((partner->attr_flags & 1) && (partner->aim_flags & PARTNER_AIM_FLAG_LOW)) {
            if (--partner->shot_cooldown >= 0) {
                partner->sub_state_word = PARTNER_SUB_STATE_FIRE_CHECK;
            } else {
                partner->sub_state_word = PARTNER_SUB_STATE_FIRE_CHECK;
                partner->shot_cooldown = PARTNER_SHOT_COOLDOWN_RELOAD;
            }
            return;
        }
        if (p->hp < 0 || (p->attr_flags & PARTNER_ATTR_TARGET_DOWN)) {
            partner->sub_state_word = PARTNER_SUB_STATE_HOLSTER;
        }
    } else {
        partner->sub_state_word = PARTNER_SUB_STATE_HOLSTER;
    }
}

void partner_gun_check_fire_angle(PartnerFireAngleWork *partner) {
    if (!(partner->ai_flags & PARTNER_AI_FLAG_CAN_FIRE)) {
        partner->sub_state_word = PARTNER_SUB_STATE_HOLSTER;
        return;
    }
    if (!(partner->aim_flags & PARTNER_AIM_FLAG_LOCKED_MASK) || (partner->anim_speed == 0)) {
        F5_FPTR_GET(k_partner_gun_fire_angle_table[k_adaai_enemy_class_table[F5_PTR_GET(partner->target_actor, PartnerTargetIdView)->actor_id - EM_ID_ZOMBIE_COP]], PartnerFireAngleFn)(partner, partner->attr_flags);
    }
}

void partner_gun_hold_aim_wait(PartnerHoldAimWork *partner, s32 anim_data, s32 skel_data) {
    PartnerAimAnimTable tbl = k_partner_aim_anim_ids;
    s32 idx = partner->aim_flags >> 13;

    if (partner->u06.b.sub_step == 0) {
        s32 v;
        partner->u06.b.sub_step = 1;
        if ((F5_PTR_ADDR(partner) << 1) & 1U) { idx = anim_data; }
        v = tbl.a[idx & HALFWORD_MASK];
        partner->hold_timer = PARTNER_HOLD_AIM_FRAMES;
        partner->anim_state = (v << 24) + PARTNER_ANIM_AIM_BASE_FLAGS;
    }
    skelanim_step_euler_keyframe(partner, F5_PTR(void, anim_data), F5_PTR(void, skel_data), PARTNER_ANIM_STEP_NORMAL);
    if (--partner->hold_timer == 0) {
        partner->u06.sub_state_word = PARTNER_SUB_STATE_HOLSTER;
    }
}

void partner_gun_noop_b(void) {

}

void partner_gun_fire_shot(PartnerFireShotWork *partner, s32 anim_data, s32 skel_data) {
    s16 arr[5] = { 0, PARTNER_ANIM_ID_FIRE_LOW, PARTNER_ANIM_ID_FIRE_MID, 0, PARTNER_ANIM_ID_FIRE_HIGH };
    SVECTOR sv;
    u8 saved;
    void *p;
    u32 idx;
    s32 res;

    if (partner->sub_state.b.b1 == 0) {
        saved = partner->actor_id;
        partner->sub_state.b.b1 = 1;
        partner->anim_state = (arr[partner->aim_flags >> 13] << 24) + PARTNER_ANIM_AIM_BASE_FLAGS;
        partner->actor_id = 1;
        wpn_update_aim_elevation(partner, F5_PTR_GET(partner->parts_ptr, PartnerWeaponPartsWork)->aim_pivot_y, 3);
        partner->actor_id = saved;
        wpn_reset_hit_seq(partner, &k_partner_gun_hit_cone_params[k_wpn_aim_pitch_to_cone_idx[partner->actor_flags >> 29]]);
        partner->ai_flags &= PARTNER_AI_FLAG_CLEAR_CAN_FIRE;
        if (partner->water_depth != 0 && partner->water_depth < partner->foot_height) {
            wpn_spawn_water_splash_ring(partner);
        }
        p = &F5_PTR_GET(partner->parts_ptr, PartnerWeaponPartsWork)->muzzle_part_mtx;
        sv.vx = PARTNER_MUZZLE_OFS_X;
        sv.vy = PARTNER_MUZZLE_OFS_Y;
        sv.vz = PARTNER_MUZZLE_OFS_Z;
        esp_spawn_basic(PARTNER_ESP_MUZZLE_FLASH, 0, p, &sv);
        g_esp_slot_pool[esp_spawn_basic(PARTNER_ESP_MUZZLE_SMOKE, 0, p, &sv)].render_layer = 1;
    }
    idx = partner->actor_flags >> 29;
    res = wpn_check_hit_enemies(partner, idx | PARTNER_WPN_HIT_FLAG, &k_partner_gun_hit_cone_params[k_wpn_aim_pitch_to_cone_idx[idx]]);
    if (res != 0 && res != INVALID_IDX_U8) {
        partner->ai_flags |= PARTNER_AI_FLAG_CAN_FIRE;
    }
    if (skelanim_step_euler_keyframe(partner, F5_PTR(void, anim_data), F5_PTR(void, skel_data), PARTNER_ANIM_STEP_NORMAL) != 0) {
        partner->sub_state.s = PARTNER_SUB_STATE_AIM_READY;
    }
}

void partner_gun_noop_c(void) {

}

void partner_gun_holster_weapon(PartnerHolsterWork *partner, s32 anim_data, s32 skel_data) {
    if (partner->state.b.sub_step == 0) {
        partner->state.b.sub_step = 1U;
        partner->anim_state = PARTNER_ANIM_HOLSTER_GUN;
    }
    if (skelanim_step_euler_keyframe(partner, F5_PTR(void, anim_data), F5_PTR(void, skel_data), PARTNER_ANIM_STEP_HOLSTER) != 0) {
        partner->state.word = RE2_RTN_MOVE_0;
        partner->holster_cooldown = PARTNER_HOLSTER_COOLDOWN;
        partner->combat_flags &= PARTNER_COMBAT_FLAG_CLEAR_MASK;
    }
}

void partner_gun_noop_d(void) {

}

void partner_gun_recoil_recover(PartnerHoldAimWork *partner, s32 anim_data, s32 skel_data) {
    if (partner->u06.b.sub_step == 0) {
        partner->u06.b.sub_step = 1U;
        partner->anim_state = PARTNER_ANIM_RECOIL_RECOVER;
    }
    if (skelanim_step_euler_keyframe(partner, F5_PTR(void, anim_data), F5_PTR(void, skel_data), PARTNER_ANIM_STEP_NORMAL) != 0) {
        partner->u06.sub_state_word = PARTNER_SUB_STATE_AIM_READY;
    }
}

void partner_gun_noop_e(void) {

}

void partner_gun_track_target_yaw(PartnerDrawWork *partner) {
    u8 sub_step;
    PartnerDrawWork *target;

    sub_step = partner->u06.b.sub_step;
    switch (sub_step) {
    case PARTNER_TRACK_INIT:
        partner->u06.b.sub_step = 1U;
        partner->u1e8.anim_state = PARTNER_ANIM_TRACK_TURN;

    case PARTNER_TRACK_TURN:
        target = F5_PTR_GET(partner->target_actor, PartnerDrawWork);
        actor_turn_toward_xz(partner, target->pos_x, target->pos_z, PARTNER_TURN_SPEED);
        if (actor_calc_turn_step_xz(partner, target->pos_x, target->pos_z, PARTNER_TURN_TOLERANCE) == 0) {
            partner->u06.sub_state_word = PARTNER_SUB_STATE_AIM_READY;
        }
        return;
    }
}

void partner_gun_noop_f(void) {

}
