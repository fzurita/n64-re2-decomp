/* game/partners/partner_combat_ai.c (15 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
    PartnerDrawWork *target_actor;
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
    PartnerTargetCheckWork *target_actor;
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
    PartnerTargetIdView *target_actor;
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
    PartnerWeaponPartsWork *parts_ptr;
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

extern PartnerGunStateFn k_partner_gun_state_table[];
extern u8 k_adaai_enemy_class_table[];
extern PartnerFireAngleFn k_partner_gun_fire_angle_table[];
extern PartnerAimAnimTable k_partner_aim_anim_ids;
extern EspSlotEntry g_esp_slot_pool[];
extern WeaponHitConeParams k_partner_gun_hit_cone_params[];
extern u8 k_wpn_aim_pitch_to_cone_idx[];

extern u8 esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern void wpn_reset_hit_seq(PartnerFireShotWork *, WeaponHitConeParams *);
extern s32 wpn_check_hit_enemies(PartnerFireShotWork *, u32, WeaponHitConeParams *);
extern void wpn_update_aim_elevation(PartnerFireShotWork *, s32, s32);
extern s32 actor_calc_turn_step_xz();
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void wpn_spawn_water_splash_ring(void *);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

void partner_gun_dispatch_state(PartnerDrawWork *partner, s32 anim_data, s32 skel_data) {
    k_partner_gun_state_table[partner->u06.b.sub_mode]();
}

void partner_gun_noop_a(void) {

}

void partner_gun_draw_weapon(PartnerDrawWork *partner, s32 anim_data, s32 skel_data) {
    switch (partner->u06.b.sub_step) {
    case PARTNER_DRAW_INIT:
        partner->u1e8.anim_state = 0x09000700;
        partner->combat_flags |= 0x12;
        partner->u06.b.sub_step = 1;
        partner->shot_cooldown = 6;
        partner->ai_flags |= 0x4000;
        if (partner->water_depth != 0 && partner->water_depth < partner->foot_height) {
            wpn_spawn_water_splash_ring(partner);
        }
    case PARTNER_DRAW_ANIMATE:
        if (partner->target_actor != partner) {
            actor_turn_toward_xz(partner, partner->target_actor->pos_x, partner->target_actor->pos_z, 0xD8);
        }
        partner->u06.b.sub_step += skelanim_step_euler_keyframe(partner, anim_data, skel_data, 0x200);
        break;
    case PARTNER_DRAW_DONE:
        partner->u06.sub_state_word = 0x100;
        partner->u1e8.b.anim_speed = 7;
        break;
    }
}

void partner_gun_check_target_alive(PartnerTargetCheckWork *partner) {
    PartnerTargetCheckWork *p = partner->target_actor;

    if (p->dead_flag == 0 && p->hp >= 0) {
        if (!(p->attr_flags & 0x2000)) {
            if (--partner->shot_cooldown >= 0) {
                partner->sub_state_word = 0x200;
            } else {
                partner->sub_state_word = 0x200;
                partner->shot_cooldown = 13;
            }
            return;
        }
        if ((partner->attr_flags & 1) && (partner->aim_flags & 0x2000)) {
            if (--partner->shot_cooldown >= 0) {
                partner->sub_state_word = 0x200;
            } else {
                partner->sub_state_word = 0x200;
                partner->shot_cooldown = 13;
            }
            return;
        }
        if (p->hp < 0 || (p->attr_flags & 0x2000)) {
            partner->sub_state_word = 0x300;
        }
    } else {
        partner->sub_state_word = 0x300;
    }
}

void partner_gun_check_fire_angle(PartnerFireAngleWork *partner) {
    if (!(partner->ai_flags & 0x4000)) {
        partner->sub_state_word = 0x300;
        return;
    }
    if (!(partner->aim_flags & 0xA000) || (partner->anim_speed == 0)) {
        k_partner_gun_fire_angle_table[k_adaai_enemy_class_table[partner->target_actor->actor_id - 0x10]](partner, partner->attr_flags);
    }
}

void partner_gun_hold_aim_wait(PartnerHoldAimWork *partner, s32 anim_data, s32 skel_data) {
    PartnerAimAnimTable tbl = k_partner_aim_anim_ids;
    s32 idx = partner->aim_flags >> 13;

    if (partner->u06.b.sub_step == 0) {
        s32 v;
        partner->u06.b.sub_step = 1;
        if (((u32)partner << 1) & 1U) { idx = anim_data; }
        v = tbl.a[idx & 0xFFFF];
        partner->hold_timer = 30;
        partner->anim_state = (v << 24) + 0x700;
    }
    skelanim_step_euler_keyframe(partner, anim_data, skel_data, 0x200);
    if (--partner->hold_timer == 0) {
        partner->u06.sub_state_word = 0x300;
    }
}

void partner_gun_noop_b(void) {

}

void partner_gun_fire_shot(PartnerFireShotWork *partner, s32 anim_data, s32 skel_data) {
    s16 arr[5] = { 0, 14, 10, 0, 12 };
    SVECTOR sv;
    u8 saved;
    void *p;
    u32 idx;
    s32 res;

    if (partner->sub_state.b.b1 == 0) {
        saved = partner->actor_id;
        partner->sub_state.b.b1 = 1;
        partner->anim_state = (arr[partner->aim_flags >> 13] << 24) + 0x700;
        partner->actor_id = 1;
        wpn_update_aim_elevation(partner, partner->parts_ptr->aim_pivot_y, 3);
        partner->actor_id = saved;
        wpn_reset_hit_seq(partner, &k_partner_gun_hit_cone_params[k_wpn_aim_pitch_to_cone_idx[partner->actor_flags >> 29]]);
        partner->ai_flags &= 0xBFFF;
        if (partner->water_depth != 0 && partner->water_depth < partner->foot_height) {
            wpn_spawn_water_splash_ring(partner);
        }
        p = &partner->parts_ptr->muzzle_part_mtx;
        sv.vx = 0x8A;
        sv.vy = 0x267;
        sv.vz = 8;
        esp_spawn_basic(0x030A0E00, 0, p, &sv);
        g_esp_slot_pool[esp_spawn_basic(0x01000E00, 0, p, &sv)].render_layer = 1;
    }
    idx = partner->actor_flags >> 29;
    res = wpn_check_hit_enemies(partner, idx | 0x20000, &k_partner_gun_hit_cone_params[k_wpn_aim_pitch_to_cone_idx[idx]]);
    if (res != 0 && res != 0xFF) {
        partner->ai_flags |= 0x4000;
    }
    if (skelanim_step_euler_keyframe(partner, anim_data, skel_data, 0x200) != 0) {
        partner->sub_state.s = 0x100;
    }
}

void partner_gun_noop_c(void) {

}

void partner_gun_holster_weapon(PartnerHolsterWork *partner, s32 anim_data, s32 skel_data) {
    if (partner->state.b.sub_step == 0) {
        partner->state.b.sub_step = 1U;
        partner->anim_state = 0x09010F00;
    }
    if (skelanim_step_euler_keyframe(partner, anim_data, skel_data, 0x10100) != 0) {
        partner->state.word = 0x01000000;
        partner->holster_cooldown = 0x1E;
        partner->combat_flags &= 0xED;
    }
}

void partner_gun_noop_d(void) {

}

void partner_gun_recoil_recover(PartnerHoldAimWork *partner, s32 anim_data, s32 skel_data) {
    if (partner->u06.b.sub_step == 0) {
        partner->u06.b.sub_step = 1U;
        partner->anim_state = 0x10000700;
    }
    if (skelanim_step_euler_keyframe(partner, anim_data, skel_data, 0x200) != 0) {
        partner->u06.sub_state_word = 0x100;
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
        partner->u1e8.anim_state = 0x09030F00;

    case PARTNER_TRACK_TURN:
        target = partner->target_actor;
        actor_turn_toward_xz(partner, target->pos_x, target->pos_z, 0xD8);
        if (actor_calc_turn_step_xz(partner, target->pos_x, target->pos_z, 0x10) == 0) {
            partner->u06.sub_state_word = 0x100;
        }
        return;
    }
}

void partner_gun_noop_f(void) {

}
