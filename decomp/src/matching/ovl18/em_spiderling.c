/* Merged Pure-C TU: ovl18/ovl18_mod_01 (3 TUs, profile=gcc281_o2_asn64) */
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
    u16 spawn_flags;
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
    s32 ai_work[12];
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

extern void (*k_spiderling_main_state_tbl[])(SpiderlingActor *, s32, s32);
extern u8 k_spiderling_init_state_tbl[];
extern s32 k_spiderling_ai_state_tbl;
extern void (*k_spiderling_scurry_sub_tbl[])(SpiderlingScurryActor *, s32, s32);
extern u8 k_spiderling_splat_fx_ids[];
extern s32 k_gte_identity_mtx;
extern SpiderlingFxDesc k_spiderling_fx_desc_tbl[];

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
void spiderling_die_splat(void *arg0, s32 arg1, s32 arg2);
s32 spiderling_die_sink(s32 arg0, s32 arg1, s32 arg2);
s32 spiderling_apply_bite_hit(SpiderlingBiteActor *arg0, s32 arg1);
void spiderling_spawn_fx(SpiderlingFxActor *arg0, u8 arg1, s32 arg2);
void spiderling_set_player_flinch(void *arg0, u8 arg1);
s32 spiderling_check_floor_or_water(void *arg0);

void spiderling_update(SpiderlingActor *arg0) {
    extern SpiderlingPauseGameState g_game_state;

    if (!(g_game_state.sys_flags & 0x20000000)) {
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
    extern s32 actor_rand_u8(void);
    extern s32 aot_get_water_height_at(s32, s32);
    extern s32 g_player_actor;

    u32 i;

    arg0->hp = 1;
    arg0->dmg_z = 0;
    arg0->dmg_y = 0;
    arg0->dmg_x = 0;
    for (i = 0; i < 12; i++) {
        arg0->ai_work[i] = 0;
    }
    arg0->anim_word = 0xF00;
    ((u8 *)arg0)[0x2BA] = 120;
    arg0->flags |= 0x04C00000;
    *(s16 *)((u8 *)arg0 + 0x2B8) = actor_rand_u8() & 0x1F;
    arg0->ai_work[0] = (s32)&g_player_actor;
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
    arg0->state_word = (k_spiderling_init_state_tbl[((u8 *)arg0)[0x1AB]] << 16) + 0x01000000;
    switch (((u8 *)arg0)[0x1AB]) {
    case SPIDERLING_SPAWN_HIDDEN:
        arg0->hp = -1;
        arg0->flags |= 0x8044A;
        arg0->spawn_flags |= 0x4000;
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

void spiderling_ai_dispatch(void *arg0) {
    ((s32 (*)()) (&k_spiderling_ai_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void spiderling_state_idle(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
}

void spiderling_state_scurry_dispatch(SpiderlingScurryActor *arg0, s32 arg1, s32 arg2) {
    extern SpiderlingScurryGameState g_game_state;
    extern SpiderlingScurryActor g_player_actor;
    extern s32 actor_calc_turn_step_xz(SpiderlingScurryActor *, s32, s32, s32);
    extern void skelanim_step_euler_keyframe(SpiderlingScurryActor *, s32, s32, s32);

    SpiderlingScurryActor *target;
    s32 hit;
    s32 near;

    k_spiderling_scurry_sub_tbl[arg0->state.b.action_step](arg0, arg1, arg2);
    target = arg0->target_actor;
    hit = actor_calc_turn_step_xz(arg0, target->pos_x, target->pos_z, 0x100);
    if (arg0->jump_cooldown != 0) {
        arg0->jump_cooldown--;
    }
    if (target == &g_player_actor) {
        near = arg0->dist_player < 0x7D0;
    } else {
        near = arg0->dist_partner < 0x7D0;
    }
    if (near && hit == 0 && arg0->jump_cooldown == 0 && !(target->invuln_flags & 0x80)) {
        arg0->state.b.sub_state = 3;
        arg0->state.h.h1 = 0;
    }
    target = &g_player_actor;
    if ((u32)arg0->dist_player < 0x1F4U) {
        if ((g_game_state.player_noise_flags & 6) && arg0->floor_idx == target->floor_idx) {
            u32 st = target->state.w & 0xFFFF0000U;
            if (st == 0x01010000U || st == 0x01020000U || st == 0x01030000U || st == 0x01040000U) {
                arg0->state.w = 0x03000000;
                pad_rumble_add_small(1, 0);
                pad_rumble_add_large(3, 0x50, 0);
            }
        }
    }
    if (g_game_state.status_flags & 0x10000000) {
        target = g_game_state.partner_actor;
        if (arg0->floor_idx == target->floor_idx && (u32)(arg0->dist_partner & 0x3FFFFFFF) < 0x1F4U) {
            u32 st = target->state.w & 0xFFFF0000U;
            if (st == 0x01010000U || st == 0x01020000U || st == 0x01030000U || st == 0x01040000U) {
                arg0->state.w = 0x03000000;
            }
        }
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
}

void spiderling_scurry_pause(void *arg0) {
    extern s32 actor_rand_u8(void);
    extern SpiderlingPauseTargetState g_game_state;
    extern s32 g_player_actor;

    switch (*(u8 *)((s8 *)arg0 + 7)) {
    case SPIDERLING_STEP_INIT:
        *(u8 *)((s8 *)arg0 + 7) = 1;
        *(u16 *)((s8 *)arg0 + 0x1F4) = ((actor_rand_u8() & 0xFF) + 0x1E) & (*(u8 *)((s8 *)arg0 + 0x2BD) * 0x1E + 0x3F);
        *(u8 *)((s8 *)arg0 + 0x2BD) = 0;
        *(s8 *)((s8 *)arg0 + 0x2BF) = ((0x1111 >> (actor_rand_u8() & 0xF)) & 1) ? -0x40 : 0x40;
        if (g_game_state.status_flags & 0x10000000) {
            if (*(u32 *)((s8 *)arg0 + 0x28C) < (*(u32 *)((s8 *)arg0 + 0x290) & 0x3FFFFFFF)) {
                *(void **)((s8 *)arg0 + 0x2B4) = &g_player_actor;
            } else {
                *(void **)((s8 *)arg0 + 0x2B4) = g_game_state.partner_actor;
            }
        }
    case SPIDERLING_STEP_RUN:
        if (--(*(s16 *)((s8 *)arg0 + 0x1F4)) == -1) {
            *(s16 *)((s8 *)arg0 + 6) = 0x100;
        }
        break;
    }
    if (spiderling_check_floor_or_water(arg0) == 0) {
        *(s8 *)((s8 *)arg0 + 5) = 2;
        *(s16 *)((s8 *)arg0 + 6) = 0;
    }
}

void spiderling_scurry_chase(void *arg0) {
    extern s32 actor_rand_u8();
    extern s32 aot_get_water_height_at();

    u16 temp_v0;
    u8 temp_v1;
    void *temp_s1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    temp_s1 = (*(s32 **)((s8 *)(arg0) + (0x2B4)));
    switch (temp_v1) {
    case SPIDERLING_STEP_INIT:
        (*(u8 *)((s8 *)(arg0) + (7))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = (s16) ((actor_rand_u8() & 0x3F) + 0x5A);
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) (actor_rand_u8() & 0x4E);
    case SPIDERLING_STEP_RUN:
        actor_turn_toward_xz(arg0, (*(s32 *)((s8 *)(temp_s1) + (0x28))), (*(s32 *)((s8 *)(temp_s1) + (0x30))), (*(s8 *)((s8 *)(arg0) + (0x2BF))));
        (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + (*(s8 *)((s8 *)(arg0) + (0x2BA))));
        (*(s8 *)((s8 *)(arg0) + (0x2BA))) *= -1;
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(s16 *)((s8 *)(arg0) + (6))) = 0;
        }
        break;
    }
    actor_apply_local_vel_xz(arg0, (*(s8 *)((s8 *)(arg0) + (0x2BA))));
    if (aot_get_water_height_at((*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30)))) != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x28))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x34)));
        (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x36)));
        (*(s32 *)((s8 *)(arg0) + (0x30))) = (s32) (*(s16 *)((s8 *)(arg0) + (0x38)));
        return;
    }
    if (spiderling_check_floor_or_water(arg0) == 0) {
        (*(s8 *)((s8 *)(arg0) + (5))) = 2;
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
}

void spiderling_state_drop_fall(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_v0;

    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x28;
        (*(s8 *)((s8 *)(arg0) + (0x2BE))) = 1;
        (*(s32 *)(arg0)) |= 2;
    }
    actor_apply_local_vel_yz(arg0, 0, 0);
    if ((*(s16 *)((s8 *)(arg0) + (0x1E2))) < 0x320) {
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) += 0x28;
    } else {
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0x320;
    }
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = 0xFF;
    temp_v0 = spiderling_check_floor_or_water(arg0);
    if (temp_v0 != 0) {
        (*(s8 *)((s8 *)(arg0) + (0x26F))) = 0;
        (*(s8 *)((s8 *)(arg0) + (0x2BE))) = 0;
        (*(s32 *)(arg0)) = ((*(s32 *)(arg0)) & ~2) | 0x04000000;
        if (temp_v0 < 0) {
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = temp_v0 + 0xA;
            (*(s8 *)((s8 *)(arg0) + (5))) = 4;
            spiderling_spawn_fx(arg0, 0, 0x82);
            (*(s32 *)(arg0)) |= 0x400;
        } else {
            (*(s8 *)((s8 *)(arg0) + (5))) = 1;
            (*(s32 *)((s8 *)(arg0) + (0x2C))) = (*(s16 *)((s8 *)(arg0) + (0x25E)));
            (*(s32 *)(arg0)) &= ~0x400;
        }
        (*(s16 *)((s8 *)(arg0) + (6))) = 0;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
}

typedef struct {
    u8 pad00[4];
    s16 recover_timer;
    u8 pad06[3];
    s8 bite_hit_flag;
    s8 airborne_flag;
} SpiderlingJumpState;

void spiderling_state_jump_attack(void *arg0) {
    extern s32 actor_rand_u8(void);
    extern SpiderlingJumpGameState g_game_state;

    s32 var_v0;
    SpiderlingJumpState *jump_state;

    jump_state = (SpiderlingJumpState *)((s8 *)arg0 + 0x2B4);
    if (*(u8 *)((s8 *)arg0 + 6) == 0) {
        *(u8 *)((s8 *)arg0 + 6) = 1;
        *(s16 *)((s8 *)arg0 + 0x1E0) = (actor_rand_u8() & 0x3F) + 0x5A;
        *(s16 *)((s8 *)arg0 + 0x1E2) = -0x12C;
        *(s32 *)arg0 |= 0x08000000;
        jump_state->bite_hit_flag = 0;
        jump_state->airborne_flag = 1;
    }
    actor_apply_local_vel_yz(arg0, 0, 0);
    *(u16 *)((s8 *)arg0 + 0x1E2) += 0x28;
    if ((spiderling_apply_bite_hit(arg0, 0) == 0) && (g_game_state.status_flags & 0x10000000)) {
        spiderling_apply_bite_hit(arg0, 1);
    }
    var_v0 = spiderling_check_floor_or_water(arg0);
    if (var_v0 != 0) {
        *(s32 *)arg0 &= 0xF7FFFFFF;
        jump_state->airborne_flag = 0;
        if (var_v0 < 0) {
            spiderling_spawn_fx(arg0, 0, 0x82);
            *(s16 *)((s8 *)arg0 + 0x1F2) = -1;
            *(s32 *)((s8 *)arg0 + 0x2C) = var_v0 + 0xA;
            *(s32 *)((s8 *)arg0 + 4) = 0x03000000;
            *(s32 *)arg0 |= 0x400;
            return;
        }
        *(s8 *)((s8 *)arg0 + 5) = 1;
        *(s16 *)((s8 *)arg0 + 6) = 0;
        jump_state->recover_timer = (actor_rand_u8() & 0x1F) + 0x1E;
        *(s32 *)arg0 &= ~0x400;
        *(s32 *)((s8 *)arg0 + 0x2C) = *(s16 *)((s8 *)arg0 + 0x25E);
    }
}

void spiderling_state_water_float(SpiderlingWaterActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz(SpiderlingWaterActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(SpiderlingWaterActor *, s32, s32, s32);
    extern SpiderlingWaterActor g_player_actor;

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
        s32 cond = (arg0->target_actor == &g_player_actor) ? (arg0->dist_player < 0x7D0) : (arg0->dist_partner < 0x7D0);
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

s32 spiderling_unused_step(void *arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_v0 = temp_v1 < 2;
    if ((temp_v1 != 1) && (temp_v0 != 0) && (temp_v1 == 0)) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    }
    return temp_v0;
}

void spiderling_unused_a(void) {

}

void spiderling_unused_b(void) {

}

void spiderling_die_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern s32 aot_get_water_height_at();

    if ((aot_get_water_height_at((*(s32 *)((s8 *)(arg0) + (0x28))), (*(s32 *)((s8 *)(arg0) + (0x30)))) >= (*(s16 *)((s8 *)(arg0) + (0x25E)))) || ((*(u8 *)((s8 *)(arg0) + (0x2BE))) != 0)) {
        spiderling_die_splat(arg0, arg1, arg2);
        return;
    }
    spiderling_die_sink(arg0, arg1, arg2);
}

void spiderling_die_splat(void *arg0, s32 arg1, s32 arg2) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        s32 x;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        x = (*(s32 *)((s8 *)(arg0) + (0x208)));
        if ((*(u8 *)((s8 *)(arg0) + (0x2BE))) == 0) {
            shadow_set_slot_color(x, 0xBF10BF00);
        } else {
            (*(s32 *)(arg0)) |= 0x400;
        }
        sndmgr_queue_actor_sfx(7, arg0);
        spiderling_spawn_fx(arg0, 0, k_spiderling_splat_fx_ids[(*(u8 *)((s8 *)(arg0) + (5)))]);
        return;
    }
    em_mgr_free_enemy(arg0);
}

s32 spiderling_die_sink(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    s32 temp_v1;
    s32 var_v0;

    (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) | 2);
    (*(s32 *)((s8 *)(arg0) + (0x2C))) = (s32) ((*(s32 *)((s8 *)(arg0) + (0x2C))) + 0x1E);
    (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x20);
    (*(u16 *)((s8 *)(arg0) + (0x68))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x68))) + 0x40);
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
    if (((*(s16 *)((s8 *)(arg0) + (0x25E))) <= (*(s32 *)((s8 *)(arg0) + (0x2C)))) || (var_v0 = (*(s32 *)((s8 *)(arg0) + (0x2C))) < (*(s16 *)((s8 *)(arg0) + (0x1A8))), (var_v0 != 0))) {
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
    extern SpiderlingBiteGameState g_game_state;
    extern SpiderlingBiteActor g_player_actor;

    SpiderlingBiteState *s;
    SpiderlingBiteActor *target;
    u32 dist;

    s = &arg0->sub;
    if (arg1 == 0) {
        target = &g_player_actor;
        dist = arg0->dist_player;
    } else {
        target = g_game_state.partner_actor;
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

void spiderling_set_player_flinch(void *arg0, u8 arg1) {
    (*(s8 *)((s8 *)(arg0) + (4))) = 2;
    (*(s8 *)((s8 *)(arg0) + (5))) = arg1;
    (*(s8 *)((s8 *)(arg0) + (6))) = 0;
    (*(s8 *)((s8 *)(arg0) + (7))) = 0;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
}

s32 spiderling_check_floor_or_water(void *arg0) {
    extern s32 aot_get_water_height_at(s32, s32);

    s32 ret = aot_get_water_height_at(*(s32 *)((s8 *)arg0 + 0x28), *(s32 *)((s8 *)arg0 + 0x30));
    s32 y10, c;
    if (*(s16 *)((s8 *)arg0 + 0x25E) > *(s32 *)((s8 *)arg0 + 0x2C)) {
        y10 = *(s32 *)((s8 *)arg0 + 0x2C) - 10;
        c = (y10 < ret);
        if (c) {
            return 0;
        }
    } else {
        return 1;
    }
    if ((((u32)arg0) << 1) & 1U) {
        s32 k = *(s32 *)((s8 *)arg0 + 0x28);
        c = *(s32 *)((s8 *)arg0 + 0x30);
        y10 = *(s32 *)((s8 *)arg0 + 0x2C);
        *(s32 *)((s8 *)arg0 + 0x28) = k + c + y10;
    }
}
