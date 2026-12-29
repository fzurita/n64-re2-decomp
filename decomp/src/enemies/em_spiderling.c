/* enemies/em_spiderling.c (3 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

typedef enum SpiderlingAiSubState {
    SPIDERLING_AI_IDLE        = 0,
    SPIDERLING_AI_SCURRY      = 1,
    SPIDERLING_AI_DROP_FALL   = 2,
    SPIDERLING_AI_JUMP_ATTACK = 3,
    SPIDERLING_AI_WATER_FLOAT = 4
} SpiderlingAiSubState;

#define SPIDERLING_SYS_FLAG_PAUSED      0x20000000
#define SPIDERLING_STATUS_HAS_PARTNER   0x10000000
#define SPIDERLING_DIST_MASK            0x3FFFFFFF
#define SPIDERLING_FLOOR_HEIGHT_UNIT    1800
#define SPIDERLING_BG_CHECK_FLAG        0x400
#define SPIDERLING_ANIM_STEP_SPEED      0x400
#define SPIDERLING_FLAG_IN_WATER        0x400
#define SPIDERLING_ANIM_INIT_WORD       0xF00
#define SPIDERLING_WIGGLE_YAW_INIT      120
#define SPIDERLING_BE_FLAGS_INIT        0x04C00000
#define SPIDERLING_HIDDEN_BE_FLAGS      0x8044A
#define SPIDERLING_SPAWN_FLAG_HIDDEN    0x4000
#define SPIDERLING_DROP_VEL_X           200
#define SPIDERLING_DROP_FLAGS_MASK      0xE3FFFFFF
#define SPIDERLING_SHADOW_SIZE_PACKED   0xC800C8
#define SPIDERLING_TURN_STEP_MAX        0x100
#define SPIDERLING_ACTION_CHASE_HALF    0x100
#define SPIDERLING_JUMP_RANGE           0x7D0
#define SPIDERLING_INVULN_LOCK_BIT      0x80
#define SPIDERLING_STOMP_DIST_U         0x1F4U
#define SPIDERLING_STATE_HI16_MASK_U    0xFFFF0000U
#define SPIDERLING_PL_WALK_STATE_1_U    0x01010000U
#define SPIDERLING_PL_WALK_STATE_2_U    0x01020000U
#define SPIDERLING_PL_WALK_STATE_3_U    0x01030000U
#define SPIDERLING_PL_WALK_STATE_4_U    0x01040000U
#define SPIDERLING_STOMP_RUMBLE_POWER   0x50
#define SPIDERLING_TIMER_BASE           0x1E
#define SPIDERLING_TURN_SIGN_PATTERN    0x1111
#define SPIDERLING_CHASE_TURN_SPEED     0x40
#define SPIDERLING_BASE_MOVE_SPEED      0x5A
#define SPIDERLING_CHASE_TIMER_MASK     0x4E
#define SPIDERLING_GRAVITY_STEP         0x28
#define SPIDERLING_FALL_VEL_MAX         0x320
#define SPIDERLING_FLAG_GROUNDED        0x04000000
#define SPIDERLING_FLAG_JUMPING         0x08000000
#define SPIDERLING_FLAG_JUMPING_CLEAR   0xF7FFFFFF
#define SPIDERLING_FLAG_WATER_FLOAT     0x0C000000
#define SPIDERLING_WATER_SURFACE_Y_OFS  10
#define SPIDERLING_FX_WATER_SURFACE_BIT 0x80
#define SPIDERLING_FX_WATER_SPLASH      0x82
#define SPIDERLING_JUMP_VEL_Y_MAG       0x12C
#define SPIDERLING_WATER_FLOAT_FRAMES   0x1C2
#define SPIDERLING_WATER_SPIN_STEP      0x20
#define SPIDERLING_SPLAT_SHADOW_COLOR   0xBF10BF00
#define SPIDERLING_SINK_Y_STEP          0x1E
#define SPIDERLING_SINK_ROT_Y_STEP      0x20
#define SPIDERLING_SINK_ROT_Z_STEP      0x40
#define SPIDERLING_BITE_Y_RANGE_U       3000U
#define SPIDERLING_BITE_BOUNCE_VEL      90
#define SPIDERLING_HIT_EXTENT           10
#define SPIDERLING_COL_RADIUS           20
#define SPIDERLING_AI_WORK_WORDS        12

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
    /* 0x2B4 */ F5_PTR_CELL(struct SpiderlingScurryActor) target_actor;
    /* 0x2B8 */ s16 jump_cooldown;
} SpiderlingScurryActor;
typedef struct {
    u8 pad0[0x19A5C];
    s32 status_flags;
    u8 pad19A60[0x1A];
    u16 player_noise_flags;
    u8 pad19A7C[0x2C0];
    F5_PTR_CELL(SpiderlingScurryActor) partner_actor;
} SpiderlingScurryGameState;
typedef struct {
    u8 pad0[0x19A5C];
    s32 status_flags;
    u8 pad1[0x19D3C - 0x19A60];
    F5_PTR_CELL(void) partner_actor;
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
    F5_PTR_CELL(SpiderlingWaterActor) target_actor;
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
    F5_PTR_CELL(SpiderlingBiteActor) partner_actor;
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
    F5_PTR_CELL(SpiderlingPart) parts;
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
    F5_PTR_CELL(SpiderlingWork) target_actor;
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

typedef void (*k_spiderling_main_state_tbl_PcFn)(SpiderlingActor *, s32, s32);
extern F5_FPTR_CELL(k_spiderling_main_state_tbl_PcFn) k_spiderling_main_state_tbl[];
extern u8 k_spiderling_init_state_tbl[];
extern F5_FPTR_CELL(SpiderlingAiStateFn) k_spiderling_ai_state_tbl[];
typedef void (*k_spiderling_scurry_sub_tbl_PcFn)(SpiderlingScurryActor *, s32, s32);
extern F5_FPTR_CELL(k_spiderling_scurry_sub_tbl_PcFn) k_spiderling_scurry_sub_tbl[];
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
extern void actor_apply_local_vel_xz(void *, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern void em_mgr_free_enemy(void *);
extern void shadow_set_slot_color(void *, s32);
extern void sndmgr_queue_actor_sfx(u8, void *);
extern u8 actor_same_facing_hemi(SpiderlingBiteActor *, SpiderlingBiteActor *);
extern s32 pl_apply_damage(s32, s32);
extern s32 partner_ai_apply_damage(SpiderlingBiteActor *, s32, s32);
extern s32 esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern u32 actor_rand_u8(void);
extern s32 aot_get_water_height_at(s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
void spiderling_die_splat(SpiderlingWork *work, s32 anim_a, s32 anim_b);
void spiderling_die_sink(SpiderlingWork *work, s32 anim_a, s32 anim_b);
s32 spiderling_apply_bite_hit(SpiderlingBiteActor *work, s32 is_partner);
void spiderling_spawn_fx(SpiderlingFxActor *work, u8 part_idx, s32 fx_id);
void spiderling_set_player_flinch(SpiderlingWork *target, u8 hemi);
s32 spiderling_check_floor_or_water(SpiderlingWork *work);

void spiderling_update(SpiderlingActor *work) {
    if (!(((SpiderlingPauseGameState *)g_game_state)->sys_flags & SPIDERLING_SYS_FLAG_PAUSED)) {
        if (work->invuln_flags & BIT_MASK_7) {
            work->invuln_flags--;
        }
        F5_FPTR_GET(k_spiderling_main_state_tbl[work->main_state], k_spiderling_main_state_tbl_PcFn)(work, work->anim_bank_a, work->anim_bank_b);
        work->floor_idx = -work->pos_y / SPIDERLING_FLOOR_HEIGHT_UNIT;
        if (work->flags != 0) {
            col_resolve_actor_all(work);
            col_check_actor_bg(work, SPIDERLING_BG_CHECK_FLAG);
        }
    }
}

void spiderling_init(SpiderlingInitActor *work) {
    u32 i;

    work->hp = 1;
    work->dmg_z = 0;
    work->dmg_y = 0;
    work->dmg_x = 0;
    for (i = 0; i < SPIDERLING_AI_WORK_WORDS; i++) {
        work->ai_work.words[i] = 0;
    }
    work->anim_word = SPIDERLING_ANIM_INIT_WORD;
    work->ai_work.fields.wiggle_yaw = SPIDERLING_WIGGLE_YAW_INIT;
    work->flags |= SPIDERLING_BE_FLAGS_INIT;
    work->ai_work.fields.jump_cooldown = actor_rand_u8() & BIT_MASK_5;
    work->ai_work.words[0] = (s32)F5_PTR_ADDR(g_player_actor);
    work->col_box_cnt = 1;
    work->hit_oy = -SPIDERLING_HIT_EXTENT;
    work->hit_rad = SPIDERLING_HIT_EXTENT;
    work->hit_h = SPIDERLING_HIT_EXTENT;
    work->hit_w = SPIDERLING_HIT_EXTENT;
    work->hit_rx = SPIDERLING_HIT_EXTENT;
    work->hit_rz = SPIDERLING_HIT_EXTENT;
    work->col_radius = SPIDERLING_COL_RADIUS;
    work->invuln_flags = 6;
    work->hit_ox = 0;
    work->hit_oz = 0;
    work->vel_x = 0;
    work->vel_y = 0;
    work->vel_z = 0;
    work->rot_x = 0;
    work->rot_z = 0;
    work->action_timer = 0;
    work->state_word = (k_spiderling_init_state_tbl[work->spawn_flags.bytes.spawn_mode] << 16) + RE2_RTN_MOVE_0;
    switch (work->spawn_flags.bytes.spawn_mode) {
    case SPIDERLING_SPAWN_HIDDEN:
        work->hp = -1;
        work->flags |= SPIDERLING_HIDDEN_BE_FLAGS;
        work->spawn_flags.word |= SPIDERLING_SPAWN_FLAG_HIDDEN;
        break;
    case SPIDERLING_SPAWN_FLOOR:
    case SPIDERLING_SPAWN_GROUND:
    case SPIDERLING_SPAWN_WALL:
        break;
    case SPIDERLING_SPAWN_DROP_A:
    case SPIDERLING_SPAWN_DROP_B:
        work->vel_x = SPIDERLING_DROP_VEL_X;
        work->flags = (work->flags & SPIDERLING_DROP_FLAGS_MASK) | BE_FLAG_VISIBLE;
        break;
    }
    shadow_alloc_slot(work->shadow_work, 0, SPIDERLING_SHADOW_SIZE_PACKED, 0, &work->pos_x);
    if (aot_get_water_height_at(work->pos_x, work->pos_z) != 0) {
        work->flags |= SPIDERLING_FLAG_IN_WATER;
    }
}

void spiderling_ai_dispatch(SpiderlingWork *work) {
    F5_FPTR_GET(k_spiderling_ai_state_tbl[work->state.parts.sub_state], SpiderlingAiStateFn)();
}

void spiderling_state_idle(s32 work, s32 anim_a, s32 anim_b) {
    skelanim_step_euler_keyframe(F5_PTR(void, work), F5_PTR(void, anim_a), F5_PTR(void, anim_b), SPIDERLING_ANIM_STEP_SPEED);
}

void spiderling_state_scurry_dispatch(SpiderlingScurryActor *work, s32 anim_a, s32 anim_b) {
    SpiderlingScurryActor *target;
    s32 hit;
    s32 near;

    F5_FPTR_GET(k_spiderling_scurry_sub_tbl[work->state.b.action_step], k_spiderling_scurry_sub_tbl_PcFn)(work, anim_a, anim_b);
    target = F5_PTR_GET(work->target_actor, SpiderlingScurryActor);
    hit = actor_calc_turn_step_xz(work, target->pos_x, target->pos_z, SPIDERLING_TURN_STEP_MAX);
    if (work->jump_cooldown != 0) {
        work->jump_cooldown--;
    }
    if (target == (SpiderlingScurryActor *)g_player_actor) {
        near = work->dist_player < SPIDERLING_JUMP_RANGE;
    } else {
        near = work->dist_partner < SPIDERLING_JUMP_RANGE;
    }
    if (near && hit == 0 && work->jump_cooldown == 0 && !(target->invuln_flags & SPIDERLING_INVULN_LOCK_BIT)) {
        work->state.b.sub_state = SPIDERLING_AI_JUMP_ATTACK;
        work->state.h.h1 = 0;
    }
    target = (SpiderlingScurryActor *)g_player_actor;
    if ((u32)work->dist_player < SPIDERLING_STOMP_DIST_U) {
        if ((((SpiderlingScurryGameState *)g_game_state)->player_noise_flags & 6) && work->floor_idx == target->floor_idx) {
            u32 st = target->state.w & SPIDERLING_STATE_HI16_MASK_U;
            if (st == SPIDERLING_PL_WALK_STATE_1_U || st == SPIDERLING_PL_WALK_STATE_2_U || st == SPIDERLING_PL_WALK_STATE_3_U || st == SPIDERLING_PL_WALK_STATE_4_U) {
                work->state.w = RE2_RTN_DEAD_0;
                pad_rumble_add_small(1, 0);
                pad_rumble_add_large(3, SPIDERLING_STOMP_RUMBLE_POWER, 0);
            }
        }
    }
    if (((SpiderlingScurryGameState *)g_game_state)->status_flags & SPIDERLING_STATUS_HAS_PARTNER) {
        target = F5_PTR_GET(((SpiderlingScurryGameState *)g_game_state)->partner_actor, SpiderlingScurryActor);
        if (work->floor_idx == target->floor_idx && (u32)(work->dist_partner & SPIDERLING_DIST_MASK) < SPIDERLING_STOMP_DIST_U) {
            u32 st = target->state.w & SPIDERLING_STATE_HI16_MASK_U;
            if (st == SPIDERLING_PL_WALK_STATE_1_U || st == SPIDERLING_PL_WALK_STATE_2_U || st == SPIDERLING_PL_WALK_STATE_3_U || st == SPIDERLING_PL_WALK_STATE_4_U) {
                work->state.w = RE2_RTN_DEAD_0;
            }
        }
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_a), F5_PTR(void, anim_b), SPIDERLING_ANIM_STEP_SPEED);
}

void spiderling_scurry_pause(SpiderlingWork *work) {
    switch (work->state.parts.action_sub) {
    case SPIDERLING_STEP_INIT:
        work->state.parts.action_sub = SPIDERLING_STEP_RUN;
        work->action_timer.u = ((actor_rand_u8() & BYTE_MASK) + SPIDERLING_TIMER_BASE) & (work->ai.bite_hit_flag * SPIDERLING_TIMER_BASE + BIT_MASK_6);
        work->ai.bite_hit_flag = 0;
        work->ai.turn_speed = ((SPIDERLING_TURN_SIGN_PATTERN >> (actor_rand_u8() & BIT_MASK_4)) & 1) ? -SPIDERLING_CHASE_TURN_SPEED : SPIDERLING_CHASE_TURN_SPEED;
        if (((SpiderlingPauseTargetState *)g_game_state)->status_flags & SPIDERLING_STATUS_HAS_PARTNER) {
            if (work->dist_player < (work->dist_partner & SPIDERLING_DIST_MASK)) {
                F5_PTR_SET(work->ai.target_actor, SpiderlingWork, (SpiderlingWork *)g_player_actor);
            } else {
                F5_PTR_SET(work->ai.target_actor, SpiderlingWork, (SpiderlingWork *)F5_PTR_GET(((SpiderlingPauseTargetState *)g_game_state)->partner_actor, void));
            }
        }
    case SPIDERLING_STEP_RUN:
        if (--work->action_timer.s == -1) {
            work->state.halves.action_half = SPIDERLING_ACTION_CHASE_HALF;
        }
        break;
    }
    if (spiderling_check_floor_or_water(work) == 0) {
        work->state.sbytes.sub_state = SPIDERLING_AI_DROP_FALL;
        work->state.halves.action_half = 0;
    }
}

void spiderling_scurry_chase(SpiderlingWork *work) {
    u16 next_timer;
    u8 action_sub;
    SpiderlingWork *target;

    action_sub = work->state.parts.action_sub;
    target = F5_PTR_GET(work->ai.target_actor, SpiderlingWork);
    switch (action_sub) {
    case SPIDERLING_STEP_INIT:
        work->state.parts.action_sub = 1U;
        work->vel_x = (s16) ((actor_rand_u8() & BIT_MASK_6) + SPIDERLING_BASE_MOVE_SPEED);
        work->vel_z = 0;
        work->action_timer.u = (u16) (actor_rand_u8() & SPIDERLING_CHASE_TIMER_MASK);
    case SPIDERLING_STEP_RUN:
        actor_turn_toward_xz(work, target->pos_x, target->pos_z, work->ai.turn_speed);
        work->rot_y = (u16) (work->rot_y + work->ai.wiggle_yaw);
        work->ai.wiggle_yaw *= -1;
        next_timer = work->action_timer.u - 1;
        work->action_timer.u = next_timer;
        if ((s16) next_timer == -1) {
            work->state.halves.action_half = 0;
        }
        break;
    }
    actor_apply_local_vel_xz(work, work->ai.wiggle_yaw);
    if (aot_get_water_height_at(work->pos_x, work->pos_z) != 0) {
        work->pos_x = (s32) work->prev_pos_x;
        work->pos_y = (s32) work->prev_pos_y;
        work->pos_z = (s32) work->prev_pos_z;
        return;
    }
    if (spiderling_check_floor_or_water(work) == 0) {
        work->state.sbytes.sub_state = SPIDERLING_AI_DROP_FALL;
        work->state.halves.action_half = 0;
    }
}

void spiderling_state_drop_fall(SpiderlingWork *work, s32 anim_a, s32 anim_b) {
    s32 surface_res;

    if (work->state.parts.action_step == 0) {
        work->state.parts.action_step = 1U;
        work->vel_y.s = SPIDERLING_GRAVITY_STEP;
        work->ai.airborne_flag = 1;
        work->flags |= BE_FLAG_VISIBLE;
    }
    actor_apply_local_vel_yz(work, 0, 0);
    if (work->vel_y.s < SPIDERLING_FALL_VEL_MAX) {
        work->vel_y.s += SPIDERLING_GRAVITY_STEP;
    } else {
        work->vel_y.s = SPIDERLING_FALL_VEL_MAX;
    }
    work->invuln_flags = INVALID_IDX_U8;
    surface_res = spiderling_check_floor_or_water(work);
    if (surface_res != 0) {
        work->invuln_flags = 0;
        work->ai.airborne_flag = 0;
        work->flags = (work->flags & ~BE_FLAG_VISIBLE) | SPIDERLING_FLAG_GROUNDED;
        if (surface_res < 0) {
            work->pos_y = surface_res + SPIDERLING_WATER_SURFACE_Y_OFS;
            work->state.sbytes.sub_state = SPIDERLING_AI_WATER_FLOAT;
            spiderling_spawn_fx((SpiderlingFxActor *)work, 0, SPIDERLING_FX_WATER_SPLASH);
            work->flags |= SPIDERLING_FLAG_IN_WATER;
        } else {
            work->state.sbytes.sub_state = SPIDERLING_AI_SCURRY;
            work->pos_y = work->floor_y;
            work->flags &= ~SPIDERLING_FLAG_IN_WATER;
        }
        work->state.halves.action_half = 0;
    }
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_a), F5_PTR(void, anim_b), SPIDERLING_ANIM_STEP_SPEED);
}

void spiderling_state_jump_attack(SpiderlingWork *work) {
    s32 surface_res;
    SpiderlingJumpState *jump_state;

    jump_state = &work->ai;
    if (work->state.parts.action_step == 0) {
        work->state.parts.action_step = 1;
        work->vel_x = (actor_rand_u8() & BIT_MASK_6) + SPIDERLING_BASE_MOVE_SPEED;
        work->vel_y.s = -SPIDERLING_JUMP_VEL_Y_MAG;
        work->flags |= SPIDERLING_FLAG_JUMPING;
        jump_state->bite_hit_flag = 0;
        jump_state->airborne_flag = 1;
    }
    actor_apply_local_vel_yz(work, 0, 0);
    work->vel_y.u += SPIDERLING_GRAVITY_STEP;
    if ((spiderling_apply_bite_hit((SpiderlingBiteActor *)work, 0) == 0) && (((SpiderlingJumpGameState *)g_game_state)->status_flags & SPIDERLING_STATUS_HAS_PARTNER)) {
        spiderling_apply_bite_hit((SpiderlingBiteActor *)work, 1);
    }
    surface_res = spiderling_check_floor_or_water(work);
    if (surface_res != 0) {
        work->flags &= SPIDERLING_FLAG_JUMPING_CLEAR;
        jump_state->airborne_flag = 0;
        if (surface_res < 0) {
            spiderling_spawn_fx((SpiderlingFxActor *)work, 0, SPIDERLING_FX_WATER_SPLASH);
            work->hp = -1;
            work->pos_y = surface_res + SPIDERLING_WATER_SURFACE_Y_OFS;
            work->state.word = RE2_RTN_DEAD_0;
            work->flags |= SPIDERLING_FLAG_IN_WATER;
            return;
        }
        work->state.sbytes.sub_state = SPIDERLING_AI_SCURRY;
        work->state.halves.action_half = 0;
        jump_state->recover_timer = (actor_rand_u8() & BIT_MASK_5) + SPIDERLING_TIMER_BASE;
        work->flags &= ~SPIDERLING_FLAG_IN_WATER;
        work->pos_y = work->floor_y;
    }
}

void spiderling_state_water_float(SpiderlingWaterActor *work, s32 anim_a, s32 anim_b) {
    SpiderlingWaterActor *tgt = F5_PTR_GET(work->target_actor, SpiderlingWaterActor);
    s32 r;

    if (work->state.b.lo.b.b2 == 0) {
        work->state.b.lo.b.b2 = 1;
        work->float_timer = SPIDERLING_WATER_FLOAT_FRAMES;
        work->spin_dir = (actor_rand_u8() & 1) ? SPIDERLING_WATER_SPIN_STEP : -SPIDERLING_WATER_SPIN_STEP;
        work->ripple_timer = actor_rand_u8() & BIT_MASK_5;
        work->flags |= SPIDERLING_FLAG_WATER_FLOAT;
    }
    r = actor_calc_turn_step_xz(work, tgt->pos_x, tgt->pos_z, SPIDERLING_TURN_STEP_MAX);
    work->rot_y += (s8)work->wiggle_yaw + work->spin_dir;
    work->wiggle_yaw *= -1;
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_a), F5_PTR(void, anim_b), SPIDERLING_ANIM_STEP_SPEED);
    work->ripple_timer++;
    if (!(work->ripple_timer & BIT_MASK_4)) {
        spiderling_spawn_fx((SpiderlingFxActor *)work, 0, SPIDERLING_FX_WATER_SPLASH);
        work->ripple_timer += actor_rand_u8() & 7;
    }
    {
        s32 cond = (F5_PTR_GET(work->target_actor, SpiderlingWaterActor) == (SpiderlingWaterActor *)g_player_actor) ? (work->dist_player < SPIDERLING_JUMP_RANGE) : (work->dist_partner < SPIDERLING_JUMP_RANGE);
        if (cond && r == 0 && !(tgt->invuln_flags & SPIDERLING_INVULN_LOCK_BIT)) {
            work->state.b.b1 = SPIDERLING_AI_JUMP_ATTACK;
            work->state.b.lo.h = 0;
        }
    }
    work->pos_y = work->water_y + SPIDERLING_WATER_SURFACE_Y_OFS;
    if (spiderling_check_floor_or_water((SpiderlingWork *)work) >= 0) {
        work->state.b.b1 = SPIDERLING_AI_SCURRY;
        work->state.b.lo.h = 0;
        return;
    }
    if (--work->float_timer == 0) {
        work->hp = -1;
        work->state.w = RE2_RTN_DEAD_0;
    }
}

void spiderling_damage_noop(void) {

}

s32 spiderling_unused_step(SpiderlingWork *work) {
    s32 in_range;
    s32 step;

    step = work->state.parts.action_step;
    in_range = step < 2;
    if ((step != 1) && (in_range != 0) && (step == 0)) {
        work->state.parts.action_step = 1U;
    }
    return in_range;
}

void spiderling_unused_a(void) {

}

void spiderling_unused_b(void) {

}

void spiderling_die_dispatch(SpiderlingWork *work, s32 anim_a, s32 anim_b) {
    if ((aot_get_water_height_at(work->pos_x, work->pos_z) >= work->floor_y) || (work->ai.airborne_flag != 0)) {
        spiderling_die_splat(work, anim_a, anim_b);
        return;
    }
    spiderling_die_sink(work, anim_a, anim_b);
}

void spiderling_die_splat(SpiderlingWork *work, s32 anim_a, s32 anim_b) {
    if (work->state.parts.action_step == 0) {
        s32 x;
        work->state.parts.action_step = 1U;
        x = work->shadow_slot;
        if (work->ai.airborne_flag == 0) {
            shadow_set_slot_color(F5_PTR(void, x), SPIDERLING_SPLAT_SHADOW_COLOR);
        } else {
            work->flags |= SPIDERLING_FLAG_IN_WATER;
        }
        sndmgr_queue_actor_sfx(7, work);
        spiderling_spawn_fx((SpiderlingFxActor *)work, 0, k_spiderling_splat_fx_ids[work->state.parts.sub_state]);
        return;
    }
    em_mgr_free_enemy(work);
}

void spiderling_die_sink(SpiderlingWork *work, s32 anim_a, s32 anim_b) {
    work->flags = (s32) (work->flags | BE_FLAG_VISIBLE);
    work->pos_y = (s32) (work->pos_y + SPIDERLING_SINK_Y_STEP);
    work->rot_y = (u16) (work->rot_y + SPIDERLING_SINK_ROT_Y_STEP);
    work->rot_z = (u16) (work->rot_z + SPIDERLING_SINK_ROT_Z_STEP);
    skelanim_step_euler_keyframe(F5_PTR(void, work), F5_PTR(void, anim_a), F5_PTR(void, anim_b), SPIDERLING_ANIM_STEP_SPEED);
    if ((work->floor_y <= work->pos_y) || (work->pos_y < work->water_y)) {
        em_mgr_free_enemy(work);
    }
}

void spiderling_state_dead_noop(void) {

}

void spiderling_unused_c(void) {

}

void spiderling_unused_d(void) {

}

s32 spiderling_apply_bite_hit(SpiderlingBiteActor *work, s32 is_partner) {
    SpiderlingBiteState *s;
    SpiderlingBiteActor *target;
    u32 dist;

    s = &work->sub;
    if (is_partner == 0) {
        target = (SpiderlingBiteActor *)g_player_actor;
        dist = work->dist_player;
    } else {
        target = F5_PTR_GET(((SpiderlingBiteGameState *)g_game_state)->partner_actor, SpiderlingBiteActor);
        dist = work->dist_partner & SPIDERLING_DIST_MASK;
    }
    if (dist < (u32)(target->hit_rad + SPIDERLING_HIT_EXTENT) && (u32)(target->pos_y - work->pos_y) < SPIDERLING_BITE_Y_RANGE_U && s->bite_hit_flag == 0 && !(target->invuln_flags & SPIDERLING_INVULN_LOCK_BIT)) {
        if (is_partner == 0) {
            spiderling_set_player_flinch((SpiderlingWork *)target, actor_same_facing_hemi(work, target));
            pl_apply_damage(1, 1);
            pad_rumble_add_small(3, 0);
        } else {
            partner_ai_apply_damage(work, 1, 1);
        }
        spiderling_spawn_fx((SpiderlingFxActor *)work, 0, 1);
        s->bite_hit_flag = 1;
        work->vel_x = SPIDERLING_BITE_BOUNCE_VEL;
        work->rot_y += ANGLE_180;
        return 1;
    }
    return 0;
}

void spiderling_spawn_fx(SpiderlingFxActor *work, u8 part_idx, s32 fx_id) {
    SVECTOR sv;
    SpiderlingPart *p;
    SpiderlingFxDesc *e;
    s32 ang;

    p = F5_PTR_GET(work->parts, SpiderlingPart);
    p += part_idx;
    e = &k_spiderling_fx_desc_tbl[fx_id & BIT_MASK_7];
    ang = work->rot_y + e->c;
    sv.vx = p->world_x;
    sv.vy = p->world_y;
    if ((fx_id & SPIDERLING_FX_WATER_SURFACE_BIT) && work->water_y < work->floor_y) {
        sv.vy = work->water_y + SPIDERLING_WATER_SURFACE_Y_OFS;
    }
    sv.vz = p->world_z;
    esp_spawn_basic((e->a << 24) | (e->b << 16) | e->d, (s16)ang, &k_gte_identity_mtx, &sv);
}

void spiderling_set_player_flinch(SpiderlingWork *target, u8 hemi) {
    target->state.sbytes.main_state = RE2_ROUTINE_DAMAGE;
    target->state.sbytes.sub_state = hemi;
    target->state.sbytes.action_step = 0;
    target->state.sbytes.action_sub = 0;
    target->invuln_flags = (u8) (target->invuln_flags | SPIDERLING_INVULN_LOCK_BIT);
}

s32 spiderling_check_floor_or_water(SpiderlingWork *work) {
    s32 ret = aot_get_water_height_at(work->pos_x, work->pos_z);
    s32 y10, c;
    if (work->floor_y > work->pos_y) {
        y10 = work->pos_y - SPIDERLING_WATER_SURFACE_Y_OFS;
        c = (y10 < ret);
        if (c) {
            return 0;
        }
    } else {
        return 1;
    }
    if ((F5_PTR_ADDR(work) << 1) & 1U) {
        s32 k = work->pos_x;
        c = work->pos_z;
        y10 = work->pos_y;
        work->pos_x = k + c + y10;
    }
}
