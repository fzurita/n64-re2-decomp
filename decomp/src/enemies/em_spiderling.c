/* enemies/em_spiderling.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum SpiderlingSpawnMode {
    SPIDERLING_SPAWN_HIDDEN = 0,
    SPIDERLING_SPAWN_FLOOR  = 1,
    SPIDERLING_SPAWN_GROUND = 2,
    SPIDERLING_SPAWN_WALL   = 3,
    SPIDERLING_SPAWN_DROP_A = 4,
    SPIDERLING_SPAWN_DROP_B = 5
} SpiderlingSpawnMode;

typedef enum SpiderlingSubStep {
    SPIDERLING_STEP_INIT = 0,
    SPIDERLING_STEP_RUN  = 1
} SpiderlingSubStep;

typedef struct {
    u32 flags;
    u8 main_state;
    u8 pad05[0x27];
    s32 pos_y;
    u8 pad30[0x172];
    s8 floor_idx;
    u8 pad1A3;
    s32 anim_bank_a;
    u8 pad1A8[0x70];
    s32 anim_bank_b;
    u8 pad21C[0x53];
    u8 invuln_flags;
} SpiderlingActor;
typedef struct {
    u8 pad[0x19A60];
    u32 sys_flags;
} SpiderlingPauseGameState;
typedef struct {
    u32 flags;
    u32 state_word;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pad2C;
    s32 pos_z;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad6A[0xC2];
    s16 hit_rx;
    s16 hit_rz;
    s16 hit_ox;
    s16 hit_oz;
    s16 hit_oy;
    s16 hit_rad;
    s16 hit_w;
    s16 hit_h;
    u8 pad13C[0x6E];
    union {
        u16 word;
        struct {
            u8 flags_hi;
            u8 spawn_mode;
        } bytes;
    } spawn_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    s32 anim_word;
    u8 pad1EC[6];
    s16 hp;
    s16 action_timer;
    u8 pad1F6[0x12];
    u8 shadow_work[0x5C];
    s16 dmg_x;
    s16 pad266;
    s16 dmg_y;
    s16 pad26A;
    s16 dmg_z;
    u8 pad26E;
    u8 invuln_flags;
    u8 pad270[0x14];
    s32 col_box_cnt;
    u8 pad288[2];
    s16 col_radius;
    u8 pad28C[0x28];
    union {
        s32 words[12];
        struct {
            s32 target_actor;
            s16 jump_cooldown;
            u8 wiggle_yaw;
        } fields;
    } ai_work;
} SpiderlingInitActor;
typedef union {
    u32 w;
    struct {
        u8 main_state;
        u8 sub_state;
        u8 action_step;
        u8 action_timer;
    } b;
    struct {
        u16 h0;
        u16 h1;
    } h;
} SpiderlingStateWord;
typedef struct SpiderlingScurryActor {
    /* 0x000 */ u32 flags;
    /* 0x004 */ SpiderlingStateWord state;
    /* 0x008 */ u8 pad08[0x20];
    /* 0x028 */ s32 pos_x;
    /* 0x02C */ s32 pos_y;
    /* 0x030 */ s32 pos_z;
    /* 0x034 */ u8 pad34[0x16E];
    /* 0x1A2 */ u8 floor_idx;
    /* 0x1A3 */ u8 pad1A3[0xCC];
    /* 0x26F */ u8 invuln_flags;
    /* 0x270 */ u8 pad270[0x1C];
    /* 0x28C */ s32 dist_player;
    /* 0x290 */ s32 dist_partner;
    /* 0x294 */ u8 pad294[0x20];
    /* 0x2B4 */ struct SpiderlingScurryActor *target_actor;
    /* 0x2B8 */ s16 jump_cooldown;
} SpiderlingScurryActor;
typedef struct {
    u8 pad0[0x19A5C];
    s32 status_flags;
    u8 pad19A60[0x1A];
    u16 player_noise_flags;
    u8 pad19A7C[0x2C0];
    SpiderlingScurryActor *partner_actor;
} SpiderlingScurryGameState;
typedef struct {
    u8 pad0[0x19A5C];
    s32 status_flags;
    u8 pad1[0x19D3C - 0x19A60];
    void *partner_actor;
} SpiderlingPauseTargetState;
typedef struct {
    u8 pad[0x19A5C];
    s32 status_flags;
} SpiderlingJumpGameState;
typedef struct SpiderlingWaterActor SpiderlingWaterActor;
struct SpiderlingWaterActor {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 b0, b1;
            union {
                u16 h;
                struct {
                    u8 b2, b3;
                } b;
            } lo;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0x140];
    s16 water_y;
    u8 pad1AA[0x48];
    s16 hp;
    s16 float_timer;
    s16 spin_dir;
    u8 pad1F8[0xE];
    u8 ripple_timer;
    u8 pad207[0x68];
    u8 invuln_flags;
    u8 pad270[0x1C];
    s32 dist_player;
    s32 dist_partner;
    u8 pad294[0x20];
    SpiderlingWaterActor *target_actor;
    u8 pad2B8[2];
    s8 wiggle_yaw;
};
typedef struct {
    u8 pad00[9];
    u8 bite_hit_flag;
} SpiderlingBiteState;
typedef struct {
    u8 pad00[0x2C];
    s32 pos_y;
    u8 pad30[0x36];
    u16 rot_y;
    u8 pad68[0xCE];
    u16 hit_rad;
    u8 pad138[0xA8];
    s16 vel_x;
    u8 pad1E2[0x8D];
    u8 invuln_flags;
    u8 pad270[0x1C];
    u32 dist_player;
    u32 dist_partner;
    u8 pad294[0x20];
    SpiderlingBiteState sub;
} SpiderlingBiteActor;
typedef struct {
    u8 pad00[0x19D3C];
    SpiderlingBiteActor *partner_actor;
} SpiderlingBiteGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[0x4E];
    u16 world_x;
    u16 pad50;
    u16 world_y;
    u16 pad54;
    u16 world_z;
    u8 pad58[0x120];
} SpiderlingPart;
typedef struct {
    u8 pad00[0x66];
    s16 rot_y;
    u8 pad68[0x140];
    s16 water_y;
    u8 pad1AA[0x8A];
    SpiderlingPart *parts;
    u8 pad238[0x26];
    s16 floor_y;
} SpiderlingFxActor;
typedef struct {
    u8 a;
    u8 b;
    u16 c;
    u16 d;
} SpiderlingFxDesc;
typedef struct SpiderlingWork SpiderlingWork;
typedef struct {
    SpiderlingWork *target_actor;
    s16 recover_timer;
    s8 wiggle_yaw;
    u8 pad_07[2];
    u8 bite_hit_flag;
    u8 airborne_flag;
    s8 turn_speed;
} SpiderlingJumpState;
struct SpiderlingWork {
    s32 flags;
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 action_step;
            u8 action_sub;
        } parts;
        struct {
            s8 main_state;
            s8 sub_state;
            s8 action_step;
            s8 action_sub;
        } sbytes;
        struct {
            s16 hi_half;
            s16 action_half;
        } halves;
    } state;
    u8 pad_08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    s16 prev_pos_x;
    s16 prev_pos_y;
    s16 prev_pos_z;
    u8 pad_3A[0x2C];
    u16 rot_y;
    u16 rot_z;
    u8 pad_6A[0x13E];
    s16 water_y;
    u8 pad_1AA[0x36];
    s16 vel_x;
    union {
        s16 s;
        u16 u;
    } vel_y;
    s16 vel_z;
    u8 pad_1E6[0x0C];
    s16 hp;
    union {
        s16 s;
        u16 u;
    } action_timer;
    u8 pad_1F6[0x12];
    s32 shadow_slot;
    u8 pad_20C[0x52];
    s16 floor_y;
    u8 pad_260[0x0F];
    u8 invuln_flags;
    u8 pad_270[0x1C];
    u32 dist_player;
    u32 dist_partner;
    u8 pad_294[0x20];
    SpiderlingJumpState ai;
};

typedef s32 (*SpiderlingAiStateFn)(void);

extern void (*k_spiderling_main_state_tbl[])(SpiderlingActor *, s32, s32);
extern u8 k_spiderling_init_state_tbl[];
extern SpiderlingAiStateFn k_spiderling_ai_state_tbl[];
extern void (*k_spiderling_scurry_sub_tbl[])(SpiderlingScurryActor *, s32, s32);
extern u8 k_spiderling_splat_fx_ids[];
extern s32 k_gte_identity_mtx;
extern SpiderlingFxDesc k_spiderling_fx_desc_tbl[];
extern u8 g_game_state[];
extern u8 g_player_actor[];

extern void col_resolve_actor_all(SpiderlingActor *);
extern void col_check_actor_bg(SpiderlingActor *, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern s32 actor_apply_local_vel_xz();
extern s32 actor_turn_toward_xz();
extern s32 actor_apply_local_vel_yz();
extern s32 em_mgr_free_enemy();
extern s32 shadow_set_slot_color();
extern f32 sndmgr_queue_actor_sfx();
extern u8 actor_same_facing_hemi(SpiderlingBiteActor *, SpiderlingBiteActor *);
extern void pl_apply_damage(s32, s32);
extern void partner_ai_apply_damage(SpiderlingBiteActor *, s32, s32);
extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern u32 actor_rand_u8(void);
extern s32 aot_get_water_height_at(s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
void spiderling_die_splat(SpiderlingWork *arg0, s32 arg1, s32 arg2);
s32 spiderling_die_sink(SpiderlingWork *arg0, s32 arg1, s32 arg2);
s32 spiderling_apply_bite_hit(SpiderlingBiteActor *arg0, s32 arg1);
void spiderling_spawn_fx(SpiderlingFxActor *arg0, u8 arg1, s32 arg2);
void spiderling_set_player_flinch(SpiderlingWork *arg0, u8 arg1);
s32 spiderling_check_floor_or_water(SpiderlingWork *arg0);

void spiderling_update(SpiderlingActor *arg0) {
    if (!(((SpiderlingPauseGameState *)g_game_state)->sys_flags & 0x20000000)) {
        if (arg0->invuln_flags & 0x7F) {
            arg0->invuln_flags--;
        }
        k_spiderling_main_state_tbl[arg0->main_state](arg0, arg0->anim_bank_a, arg0->anim_bank_b);
        arg0->floor_idx = -arg0->pos_y / 1800;
        if (arg0->flags != 0) {
            col_resolve_actor_all(arg0);
            col_check_actor_bg(arg0, 0x400);
        }
    }
}

void spiderling_init(SpiderlingInitActor *arg0) {
    u32 i;

    arg0->hp = 1;
    arg0->dmg_z = 0;
    arg0->dmg_y = 0;
    arg0->dmg_x = 0;
    for (i = 0; i < 12; i++) {
        arg0->ai_work.words[i] = 0;
    }
    arg0->anim_word = 0xF00;
    arg0->ai_work.fields.wiggle_yaw = 120;
    arg0->flags |= 0x04C00000;
    arg0->ai_work.fields.jump_cooldown = actor_rand_u8() & 0x1F;
    arg0->ai_work.words[0] = (s32)g_player_actor;
    arg0->col_box_cnt = 1;
    arg0->hit_oy = -10;
    arg0->hit_rad = 10;
    arg0->hit_h = 10;
    arg0->hit_w = 10;
    arg0->hit_rx = 10;
    arg0->hit_rz = 10;
    arg0->col_radius = 20;
    arg0->invuln_flags = 6;
    arg0->hit_ox = 0;
    arg0->hit_oz = 0;
    arg0->vel_x = 0;
    arg0->vel_y = 0;
    arg0->vel_z = 0;
    arg0->rot_x = 0;
    arg0->rot_z = 0;
    arg0->action_timer = 0;
    arg0->state_word = (k_spiderling_init_state_tbl[arg0->spawn_flags.bytes.spawn_mode] << 16) + 0x01000000;
    switch (arg0->spawn_flags.bytes.spawn_mode) {
    case SPIDERLING_SPAWN_HIDDEN:
        arg0->hp = -1;
        arg0->flags |= 0x8044A;
        arg0->spawn_flags.word |= 0x4000;
        break;
    case SPIDERLING_SPAWN_FLOOR:
    case SPIDERLING_SPAWN_GROUND:
    case SPIDERLING_SPAWN_WALL:
        break;
    case SPIDERLING_SPAWN_DROP_A:
    case SPIDERLING_SPAWN_DROP_B:
        arg0->vel_x = 200;
        arg0->flags = (arg0->flags & 0xE3FFFFFF) | 2;
        break;
    }
    shadow_alloc_slot(arg0->shadow_work, 0, 0xC800C8, 0, &arg0->pos_x);
    if (aot_get_water_height_at(arg0->pos_x, arg0->pos_z) != 0) {
        arg0->flags |= 0x400;
    }
}

void spiderling_ai_dispatch(SpiderlingWork *arg0) {
    k_spiderling_ai_state_tbl[arg0->state.parts.sub_state]();
}

void spiderling_state_idle(s32 arg0, s32 arg1, s32 arg2) {
    skelanim_step_euler_keyframe((void *)arg0, arg1, arg2, 0x400);
}

void spiderling_state_scurry_dispatch(SpiderlingScurryActor *arg0, s32 arg1, s32 arg2) {
    SpiderlingScurryActor *target;
    s32 hit;
    s32 near;

    k_spiderling_scurry_sub_tbl[arg0->state.b.action_step](arg0, arg1, arg2);
    target = arg0->target_actor;
    hit = actor_calc_turn_step_xz(arg0, target->pos_x, target->pos_z, 0x100);
    if (arg0->jump_cooldown != 0) {
        arg0->jump_cooldown--;
    }
    if (target == (SpiderlingScurryActor *)g_player_actor) {
        near = arg0->dist_player < 0x7D0;
    } else {
        near = arg0->dist_partner < 0x7D0;
    }
    if (near && hit == 0 && arg0->jump_cooldown == 0 && !(target->invuln_flags & 0x80)) {
        arg0->state.b.sub_state = 3;
        arg0->state.h.h1 = 0;
    }
    target = (SpiderlingScurryActor *)g_player_actor;
    if ((u32)arg0->dist_player < 0x1F4U) {
        if ((((SpiderlingScurryGameState *)g_game_state)->player_noise_flags & 6) && arg0->floor_idx == target->floor_idx) {
            u32 st = target->state.w & 0xFFFF0000U;
            if (st == 0x01010000U || st == 0x01020000U || st == 0x01030000U || st == 0x01040000U) {
                arg0->state.w = 0x03000000;
                pad_rumble_add_small(1, 0);
                pad_rumble_add_large(3, 0x50, 0);
            }
        }
    }
    if (((SpiderlingScurryGameState *)g_game_state)->status_flags & 0x10000000) {
        target = ((SpiderlingScurryGameState *)g_game_state)->partner_actor;
        if (arg0->floor_idx == target->floor_idx && (u32)(arg0->dist_partner & 0x3FFFFFFF) < 0x1F4U) {
            u32 st = target->state.w & 0xFFFF0000U;
            if (st == 0x01010000U || st == 0x01020000U || st == 0x01030000U || st == 0x01040000U) {
                arg0->state.w = 0x03000000;
            }
        }
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
}

void spiderling_scurry_pause(SpiderlingWork *arg0) {
    switch (arg0->state.parts.action_sub) {
    case SPIDERLING_STEP_INIT:
        arg0->state.parts.action_sub = 1;
        arg0->action_timer.u = ((actor_rand_u8() & 0xFF) + 0x1E) & (arg0->ai.bite_hit_flag * 0x1E + 0x3F);
        arg0->ai.bite_hit_flag = 0;
        arg0->ai.turn_speed = ((0x1111 >> (actor_rand_u8() & 0xF)) & 1) ? -0x40 : 0x40;
        if (((SpiderlingPauseTargetState *)g_game_state)->status_flags & 0x10000000) {
            if (arg0->dist_player < (arg0->dist_partner & 0x3FFFFFFF)) {
                arg0->ai.target_actor = (SpiderlingWork *)g_player_actor;
            } else {
                arg0->ai.target_actor = (SpiderlingWork *)((SpiderlingPauseTargetState *)g_game_state)->partner_actor;
            }
        }
    case SPIDERLING_STEP_RUN:
        if (--arg0->action_timer.s == -1) {
            arg0->state.halves.action_half = 0x100;
        }
        break;
    }
    if (spiderling_check_floor_or_water(arg0) == 0) {
        arg0->state.sbytes.sub_state = 2;
        arg0->state.halves.action_half = 0;
    }
}

void spiderling_scurry_chase(SpiderlingWork *arg0) {
    u16 temp_v0;
    u8 temp_v1;
    SpiderlingWork *temp_s1;

    temp_v1 = arg0->state.parts.action_sub;
    temp_s1 = arg0->ai.target_actor;
    switch (temp_v1) {
    case SPIDERLING_STEP_INIT:
        arg0->state.parts.action_sub = 1U;
        arg0->vel_x = (s16) ((actor_rand_u8() & 0x3F) + 0x5A);
        arg0->vel_z = 0;
        arg0->action_timer.u = (u16) (actor_rand_u8() & 0x4E);
    case SPIDERLING_STEP_RUN:
        actor_turn_toward_xz(arg0, temp_s1->pos_x, temp_s1->pos_z, arg0->ai.turn_speed);
        arg0->rot_y = (u16) (arg0->rot_y + arg0->ai.wiggle_yaw);
        arg0->ai.wiggle_yaw *= -1;
        temp_v0 = arg0->action_timer.u - 1;
        arg0->action_timer.u = temp_v0;
        if ((s16) temp_v0 == -1) {
            arg0->state.halves.action_half = 0;
        }
        break;
    }
    actor_apply_local_vel_xz(arg0, arg0->ai.wiggle_yaw);
    if (aot_get_water_height_at(arg0->pos_x, arg0->pos_z) != 0) {
        arg0->pos_x = (s32) arg0->prev_pos_x;
        arg0->pos_y = (s32) arg0->prev_pos_y;
        arg0->pos_z = (s32) arg0->prev_pos_z;
        return;
    }
    if (spiderling_check_floor_or_water(arg0) == 0) {
        arg0->state.sbytes.sub_state = 2;
        arg0->state.halves.action_half = 0;
    }
}

void spiderling_state_drop_fall(SpiderlingWork *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    if (arg0->state.parts.action_step == 0) {
        arg0->state.parts.action_step = 1U;
        arg0->vel_y.s = 0x28;
        arg0->ai.airborne_flag = 1;
        arg0->flags |= 2;
    }
    actor_apply_local_vel_yz(arg0, 0, 0);
    if (arg0->vel_y.s < 0x320) {
        arg0->vel_y.s += 0x28;
    } else {
        arg0->vel_y.s = 0x320;
    }
    arg0->invuln_flags = 0xFF;
    temp_v0 = spiderling_check_floor_or_water(arg0);
    if (temp_v0 != 0) {
        arg0->invuln_flags = 0;
        arg0->ai.airborne_flag = 0;
        arg0->flags = (arg0->flags & ~2) | 0x04000000;
        if (temp_v0 < 0) {
            arg0->pos_y = temp_v0 + 0xA;
            arg0->state.sbytes.sub_state = 4;
            spiderling_spawn_fx((SpiderlingFxActor *)arg0, 0, 0x82);
            arg0->flags |= 0x400;
        } else {
            arg0->state.sbytes.sub_state = 1;
            arg0->pos_y = arg0->floor_y;
            arg0->flags &= ~0x400;
        }
        arg0->state.halves.action_half = 0;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
}

void spiderling_state_jump_attack(SpiderlingWork *arg0) {
    s32 var_v0;
    SpiderlingJumpState *jump_state;

    jump_state = &arg0->ai;
    if (arg0->state.parts.action_step == 0) {
        arg0->state.parts.action_step = 1;
        arg0->vel_x = (actor_rand_u8() & 0x3F) + 0x5A;
        arg0->vel_y.s = -0x12C;
        arg0->flags |= 0x08000000;
        jump_state->bite_hit_flag = 0;
        jump_state->airborne_flag = 1;
    }
    actor_apply_local_vel_yz(arg0, 0, 0);
    arg0->vel_y.u += 0x28;
    if ((spiderling_apply_bite_hit((SpiderlingBiteActor *)arg0, 0) == 0) && (((SpiderlingJumpGameState *)g_game_state)->status_flags & 0x10000000)) {
        spiderling_apply_bite_hit((SpiderlingBiteActor *)arg0, 1);
    }
    var_v0 = spiderling_check_floor_or_water(arg0);
    if (var_v0 != 0) {
        arg0->flags &= 0xF7FFFFFF;
        jump_state->airborne_flag = 0;
        if (var_v0 < 0) {
            spiderling_spawn_fx((SpiderlingFxActor *)arg0, 0, 0x82);
            arg0->hp = -1;
            arg0->pos_y = var_v0 + 0xA;
            arg0->state.word = 0x03000000;
            arg0->flags |= 0x400;
            return;
        }
        arg0->state.sbytes.sub_state = 1;
        arg0->state.halves.action_half = 0;
        jump_state->recover_timer = (actor_rand_u8() & 0x1F) + 0x1E;
        arg0->flags &= ~0x400;
        arg0->pos_y = arg0->floor_y;
    }
}

void spiderling_state_water_float(SpiderlingWaterActor *arg0, s32 arg1, s32 arg2) {
    SpiderlingWaterActor *tgt = arg0->target_actor;
    s32 r;

    if (arg0->state.b.lo.b.b2 == 0) {
        arg0->state.b.lo.b.b2 = 1;
        arg0->float_timer = 0x1C2;
        arg0->spin_dir = (actor_rand_u8() & 1) ? 0x20 : -0x20;
        arg0->ripple_timer = actor_rand_u8() & 0x1F;
        arg0->flags |= 0x0C000000;
    }
    r = actor_calc_turn_step_xz(arg0, tgt->pos_x, tgt->pos_z, 0x100);
    arg0->rot_y += (s8)arg0->wiggle_yaw + arg0->spin_dir;
    arg0->wiggle_yaw *= -1;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    arg0->ripple_timer++;
    if (!(arg0->ripple_timer & 0xF)) {
        spiderling_spawn_fx(arg0, 0, 0x82);
        arg0->ripple_timer += actor_rand_u8() & 7;
    }
    {
        s32 cond = (arg0->target_actor == (SpiderlingWaterActor *)g_player_actor) ? (arg0->dist_player < 0x7D0) : (arg0->dist_partner < 0x7D0);
        if (cond && r == 0 && !(tgt->invuln_flags & 0x80)) {
            arg0->state.b.b1 = 3;
            arg0->state.b.lo.h = 0;
        }
    }
    arg0->pos_y = arg0->water_y + 0xA;
    if (spiderling_check_floor_or_water(arg0) >= 0) {
        arg0->state.b.b1 = 1;
        arg0->state.b.lo.h = 0;
        return;
    }
    if (--arg0->float_timer == 0) {
        arg0->hp = -1;
        arg0->state.w = 0x03000000;
    }
}

void spiderling_damage_noop(void) {

}

s32 spiderling_unused_step(SpiderlingWork *arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v1 = arg0->state.parts.action_step;
    temp_v0 = temp_v1 < 2;
    if ((temp_v1 != 1) && (temp_v0 != 0) && (temp_v1 == 0)) {
        arg0->state.parts.action_step = 1U;
    }
    return temp_v0;
}

void spiderling_unused_a(void) {

}

void spiderling_unused_b(void) {

}

void spiderling_die_dispatch(SpiderlingWork *arg0, s32 arg1, s32 arg2) {
    if ((aot_get_water_height_at(arg0->pos_x, arg0->pos_z) >= arg0->floor_y) || (arg0->ai.airborne_flag != 0)) {
        spiderling_die_splat(arg0, arg1, arg2);
        return;
    }
    spiderling_die_sink(arg0, arg1, arg2);
}

void spiderling_die_splat(SpiderlingWork *arg0, s32 arg1, s32 arg2) {
    if (arg0->state.parts.action_step == 0) {
        s32 x;
        arg0->state.parts.action_step = 1U;
        x = arg0->shadow_slot;
        if (arg0->ai.airborne_flag == 0) {
            shadow_set_slot_color(x, 0xBF10BF00);
        } else {
            arg0->flags |= 0x400;
        }
        sndmgr_queue_actor_sfx(7, arg0);
        spiderling_spawn_fx((SpiderlingFxActor *)arg0, 0, k_spiderling_splat_fx_ids[arg0->state.parts.sub_state]);
        return;
    }
    em_mgr_free_enemy(arg0);
}

s32 spiderling_die_sink(SpiderlingWork *arg0, s32 arg1, s32 arg2) {
    s32 temp_v1;
    s32 var_v0;

    arg0->flags = (s32) (arg0->flags | 2);
    arg0->pos_y = (s32) (arg0->pos_y + 0x1E);
    arg0->rot_y = (u16) (arg0->rot_y + 0x20);
    arg0->rot_z = (u16) (arg0->rot_z + 0x40);
    skelanim_step_euler_keyframe((void *)arg0, arg1, arg2, 0x400);
    if ((arg0->floor_y <= arg0->pos_y) || (var_v0 = arg0->pos_y < arg0->water_y, (var_v0 != 0))) {
        var_v0 = em_mgr_free_enemy(arg0);
    }
    return var_v0;
}

void spiderling_state_dead_noop(void) {

}

void spiderling_unused_c(void) {

}

void spiderling_unused_d(void) {

}

s32 spiderling_apply_bite_hit(SpiderlingBiteActor *arg0, s32 arg1) {
    SpiderlingBiteState *s;
    SpiderlingBiteActor *target;
    u32 dist;

    s = &arg0->sub;
    if (arg1 == 0) {
        target = (SpiderlingBiteActor *)g_player_actor;
        dist = arg0->dist_player;
    } else {
        target = ((SpiderlingBiteGameState *)g_game_state)->partner_actor;
        dist = arg0->dist_partner & 0x3FFFFFFF;
    }
    if (dist < (u32)(target->hit_rad + 10) && (u32)(target->pos_y - arg0->pos_y) < 3000U && s->bite_hit_flag == 0 && !(target->invuln_flags & 0x80)) {
        if (arg1 == 0) {
            spiderling_set_player_flinch(target, actor_same_facing_hemi(arg0, target));
            pl_apply_damage(1, 1);
            pad_rumble_add_small(3, 0);
        } else {
            partner_ai_apply_damage(arg0, 1, 1);
        }
        spiderling_spawn_fx(arg0, 0, 1);
        s->bite_hit_flag = 1;
        arg0->vel_x = 90;
        arg0->rot_y += 0x800;
        return 1;
    }
    return 0;
}

void spiderling_spawn_fx(SpiderlingFxActor *arg0, u8 arg1, s32 arg2) {
    SVECTOR sv;
    SpiderlingPart *p;
    SpiderlingFxDesc *e;
    s32 ang;

    p = arg0->parts;
    p += arg1;
    e = &k_spiderling_fx_desc_tbl[arg2 & 0x7F];
    ang = arg0->rot_y + e->c;
    sv.vx = p->world_x;
    sv.vy = p->world_y;
    if ((arg2 & 0x80) && arg0->water_y < arg0->floor_y) {
        sv.vy = arg0->water_y + 10;
    }
    sv.vz = p->world_z;
    esp_spawn_basic((e->a << 24) | (e->b << 16) | e->d, (s16)ang, &k_gte_identity_mtx, &sv);
}

void spiderling_set_player_flinch(SpiderlingWork *arg0, u8 arg1) {
    arg0->state.sbytes.main_state = 2;
    arg0->state.sbytes.sub_state = arg1;
    arg0->state.sbytes.action_step = 0;
    arg0->state.sbytes.action_sub = 0;
    arg0->invuln_flags = (u8) (arg0->invuln_flags | 0x80);
}

s32 spiderling_check_floor_or_water(SpiderlingWork *arg0) {
    s32 ret = aot_get_water_height_at(arg0->pos_x, arg0->pos_z);
    s32 y10, c;
    if (arg0->floor_y > arg0->pos_y) {
        y10 = arg0->pos_y - 10;
        c = (y10 < ret);
        if (c) {
            return 0;
        }
    } else {
        return 1;
    }
    if ((((u32)arg0) << 1) & 1U) {
        s32 k = arg0->pos_x;
        c = arg0->pos_z;
        y10 = arg0->pos_y;
        arg0->pos_x = k + c + y10;
    }
}
