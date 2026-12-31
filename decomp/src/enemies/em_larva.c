/* enemies/em_larva.c (25 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "re2_constants.h"
#include "re2_enums.h"

enum LarvaSpawnType {
    LARVA_SPAWN_WALL_POS_Z      = 0x2003,
    LARVA_SPAWN_WALL_POS_X      = 0x2004,
    LARVA_SPAWN_WALL_NEG_Z      = 0x2005,
    LARVA_SPAWN_WALL_NEG_X      = 0x2006,
    LARVA_SPAWN_WALL_FLAGGED    = 0x2008,
    LARVA_SPAWN_CEILING_DROP    = 0x6001,
    LARVA_SPAWN_CEILING_SPAWNER = 0x6002
};

#define LARVA_SYS_FLAG_FREEZE       0x20000000
#define LARVA_BG_COL_RADIUS         0x400
#define LARVA_HIT_ZONE_DEFAULT      0xD
#define LARVA_BE_FLAGS_INIT         0x04400002
#define LARVA_SHADOW_SIZE_PACKED    0xC801F4
#define LARVA_COL_SIZE_DEFAULT      0xC8
#define LARVA_COL_RAD_HALF          0x64
#define LARVA_RECOUNT_INTERVAL      0xF
#define LARVA_ANIM_STEP_NORMAL      0x80
#define LARVA_BE_FLAG_SPAWN_BASE    0x400000
#define LARVA_BE_FLAG_CEILING       0x400
#define LARVA_BE_FLAG_SPAWNER       0x80400
#define LARVA_RAND_YAW_STEP         0x10
#define LARVA_WALL_COL_RADIUS       0x190
#define LARVA_BE_FLAGS_WALL         0x0800040C
#define LARVA_WALL_HEIGHT_THRESH    0xE10
#define LARVA_BE_FLAG_WALL_LOW      0x04000000
#define LARVA_STATUS_SPIT_LOCK      0x10
#define LARVA_STATUS_SPIT_LOCK_INV  0xFFEF
#define LARVA_ROOM_FLAG_PAUSE       0x1F
#define LARVA_SPIT_DIST_MAX         1800
#define LARVA_SPIT_PROB_MASK        0x27E4
#define LARVA_SPIT_COOLDOWN_FRAMES  90
#define LARVA_SUBSTATE_ENTER_ACTION RE2_BE2(0x100)
#define LARVA_ANIM_SPIT_WINDUP      RE2_BE4(0x01003F00)
#define LARVA_SPIT_WINDUP_FRAMES    0x1EU
#define LARVA_ANIM_STEP_SPIT        0x40
#define LARVA_ESP_ACID_SPIT         0x2B001000
#define LARVA_ANIM_SPIT_RECOVER     RE2_BE4(0x3F00)
#define LARVA_DROP_GRAVITY          0x28
#define LARVA_SPAWN_TYPE_CLEAR_14   0xBFFF
#define LARVA_DROP_MAX_VEL_Y        0x258
#define LARVA_PL_RTN_HI_MASK        RE2_BE4(0xFFFF0000)
#define LARVA_PL_RTN_MOVE_3         RE2_BE4(0x01030000)
#define LARVA_SUB_WORD_COUNT        12
#define LARVA_SPAWN_WAIT_BASE       300
#define LARVA_SPAWN_TIMER_STEP_WALK 10
#define LARVA_SPAWN_TIMER_STEP_RUN  15
#define LARVA_FADE_SHADOW_SHRINK_X  12
#define LARVA_SPAWN_PROB_MASK       0x5335
#define LARVA_SPAWN_BURST_MASK      0x990
#define LARVA_EMIT_SPREAD_STEP      0x10
#define LARVA_PL_STATE_STOMP        0x11
#define LARVA_SQUASH_SHADOW_COLOR   0xAF4FAF00
#define LARVA_SQUASH_BLOOD_TIMER    0x400000
#define LARVA_SQUASH_BLOOD_COLOR    0x10101000
#define LARVA_SQUASH_PART_FLAGS     0x480
#define LARVA_SQUASH_SCALE_STEP     0x200
#define LARVA_SQUASH_SHADOW_DZ      0x20
#define LARVA_SQUASH_SHADOW_DX      0x10
#define LARVA_SQUASH_SCALE_MIN      0x100
#define LARVA_RTN_CORPSE_FADE_BASE  RE2_BE4(0x07000000)
#define LARVA_BE_FLAG_CHILD_COPY    0x2000

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef union {
    s32 words[12];
    struct {
        u8 unused_0;
        u8 ai_timer;
        Re2I8 active_count;
        Re2I8 recount_timer;
        Re2I8 spit_cooldown;
        Re2I8 spawn_count;
        Re2I16 target_x;
        Re2I16 target_z;
        u8 spawn_limit;
        u8 unused_b;
        Re2I8 wall_mode;
    } fields;
} LarvaSub;
typedef struct {
    u32 flags;
    Re2RoutineState routine;
    u8 pad08[8];
    s32 mtx_words[6];
    Re2Split32 pos_x;
    Re2Split32 pos_y;
    Re2Split32 pos_z;
    u16 rot_save_x;
    u8 pad36[2];
    u16 rot_save_z;
    u8 pad3A[0x2A];
    s16 rot_x;
    Re2I16 rot_y;
    s16 rot_z;
    u8 pad6A[0xC2];
    s16 col_w;
    s16 col_d;
    s16 col_off_x;
    s16 col_off_z;
    s16 col_y_min;
    s16 col_rad_a;
    s16 col_rad_b;
    s16 col_y_max;
    u8 pad13C[0x66];
    s8 floor_id;
    u8 pad1A3[7];
    Re2I16 spawn_type;
    u8 pad1AC[0x34];
    Re2I16 vel_x;
    s16 vel_y;
    Re2I16 vel_z;
    u8 pad1E6[2];
    Re2RoutineState anim_state;
    u8 pad1EC[1];
    s8 hit_zone_a;
    s8 hit_zone_b;
    s8 hit_zone_c;
    u8 pad1F0[2];
    s16 hp;
    Re2I16 timer;
    u8 pad1F6[0x10];
    s8 turn_timer;
    u8 pad207[1];
    RE2_PTR_CELL(Re2ShadowSlot) shadow_slot;
    u8 pad20C[0x28];
    RE2_PTR_CELL(Re2PartsWork) parts;
    u8 pad238[0x18];
    RE2_PTR_CELL(s32) target_actor;
    u8 pad254[8];
    s8 col_flag_a;
    s8 col_flag_b;
    s16 floor_y;
    s16 dest_x;
    s16 dest_z;
    s16 dmg_timer_a;
    u8 pad266[2];
    s16 dmg_timer_b;
    u8 pad26A[2];
    s16 dmg_flags;
    u8 pad26E[1];
    u8 invuln_timer;
    s16 trigger_flag;
    u8 pad272[0x12];
    s32 col_layer;
    u8 pad288[2];
    s16 col_radius;
    u32 dist_to_player;
    u8 pad290[0x24];
    LarvaSub sub;
} LarvaActor;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} Ovl36Tbl;

typedef s32 (*LarvaSpawnerStateFn)(void *);

typedef void (*k_larva_main_state_tbl_PcFn)();
extern RE2_FPTR_CELL(k_larva_main_state_tbl_PcFn) k_larva_main_state_tbl[];
extern u8 k_larva_init_substate_tbl[];
extern u8 k_larva_spawn_limit_tbl[];
typedef void (*k_larva_ai_state_tbl_PcFn)();
extern RE2_FPTR_CELL(k_larva_ai_state_tbl_PcFn) k_larva_ai_state_tbl[];
extern s32 g_room_flags;
extern RE2_FPTR_CELL(LarvaSpawnerStateFn) k_larva_spawner_ceil_tbl[];
extern u8 k_larva_emit_delay_tbl[];
extern RE2_FPTR_CELL(LarvaSpawnerStateFn) k_larva_spawner_trig_tbl[];
extern u8 k_larva_squash_fx_id_tbl[];
extern u8 k_larva_corpse_fade_delay_tbl[];
extern s32 k_gte_identity_mtx;
extern Ovl36Tbl k_larva_splatter_esp_tbl[];
extern u8 g_game_state[];
extern u8 g_player_actor[];

extern u32 actor_rand_u8(void);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);

extern void col_resolve_actor_all(void *);
extern void col_check_actor_bg(void *, s32);
extern void shadow_alloc_slot(void *, u32, u32, s32, void *);
extern s32 em_util_find_active_by_type(void *, void *, s32, s32);
extern s32 bitflag_test(void *, u32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern s32 blk_path_update_enemy_route(void *, void *, s32, s32);
extern s32 esp_spawn_with_rot(u32, s32, void *, void *, void *);
extern void sndmgr_queue_actor_sfx(u8, void *);
extern void actor_apply_local_vel_yz(void *, s32, s32);
extern void shadow_set_slot_color(void *, u32);
extern void actor_set_defeated_flag(void *);
extern void em_mgr_free_enemy(void *);
extern s32 actor_atan2_xz(s16, s16, s16, s16);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern void *em_mgr_spawn_enemy(u8);
void larva_init_wall_pose(LarvaActor *actor, s32 rot_x, s32 rot_y, s32 rot_z);
void larva_crawl_chase(LarvaActor *actor, s32 anim_tbl, s32 anim_data);
void larva_spit_acid(LarvaActor *actor, s32 anim_tbl, s32 anim_data);
void larva_count_active(LarvaActor *actor);
void larva_spawn_splatter_fx(void *actor_ptr, u8 part_idx, u8 fx_idx);
void *larva_spawn_child(LarvaActor *spawner, s16 spawn_type, s32 pos_x, s32 pos_z);

void larva_main(Re2Actor *actor) {
    u8 invuln_timer;

    if (!(((Re2GameState *)g_game_state)->scenario_flags & LARVA_SYS_FLAG_FREEZE)) {
        invuln_timer = actor->invuln_timer;
        if (invuln_timer & BIT_MASK_7) {
            actor->invuln_timer = (u8) (invuln_timer - 1);
        }
        RE2_FPTR_GET(k_larva_main_state_tbl[actor->routine.bytes.routine_0], k_larva_main_state_tbl_PcFn)(actor, actor->anim_chunk_ptr, actor->anim_delta_ptr);
        col_resolve_actor_all(actor);
        col_check_actor_bg(actor, LARVA_BG_COL_RADIUS);
    }
}

void larva_init(LarvaActor *actor, s32 anim_tbl, s32 anim_data) {
    u32 i;
    LarvaSub *p;

    p = &actor->sub;
    actor->routine.s_word = (RE2_BE4((k_larva_init_substate_tbl[actor->spawn_type.u & BIT_MASK_4] << 16)) + RE2_RTN_MOVE_0);
    actor->dmg_flags = 0;
    actor->dmg_timer_b = 0;
    actor->dmg_timer_a = 0;
    for (i = 0; i < LARVA_SUB_WORD_COUNT; i++) {
        actor->sub.words[i] = 0;
    }
    actor->hp = 1;
    actor->hit_zone_a = LARVA_HIT_ZONE_DEFAULT;
    actor->hit_zone_b = LARVA_HIT_ZONE_DEFAULT;
    actor->hit_zone_c = LARVA_HIT_ZONE_DEFAULT;
    actor->flags |= LARVA_BE_FLAGS_INIT;
    shadow_alloc_slot(&actor->shadow_slot, 0, LARVA_SHADOW_SIZE_PACKED, 0, &actor->pos_x.w);
    RE2_PTR_SET(actor->target_actor, s32, (s32 *)g_player_actor);
    actor->col_layer = 1;
    actor->col_y_min = -LARVA_COL_SIZE_DEFAULT;
    actor->col_rad_a = LARVA_COL_RAD_HALF;
    actor->col_rad_b = LARVA_COL_RAD_HALF;
    actor->col_y_max = LARVA_COL_SIZE_DEFAULT;
    actor->col_w = LARVA_COL_SIZE_DEFAULT;
    actor->col_d = LARVA_COL_SIZE_DEFAULT;
    actor->col_radius = LARVA_COL_SIZE_DEFAULT;
    actor->col_flag_a = 1;
    actor->col_flag_b = 0;
    actor->col_off_x = 0;
    actor->col_off_z = 0;
    actor->floor_id = 0;
    p->fields.active_count.s = 0;
    p->fields.recount_timer.s = LARVA_RECOUNT_INTERVAL;
    p->fields.spit_cooldown.s = 0;
    actor->anim_state.s_word = RE2_BE4((actor_rand_u8() & BIT_MASK_4) << 16);
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LARVA_ANIM_STEP_NORMAL);
    {
        u32 flags = actor->flags | LARVA_BE_FLAG_SPAWN_BASE;
        s32 sw_id;
        if ((RE2_PTR_ADDR(actor) << 1) & 1U) {
            s32 t0 = actor->mtx_words[0];
            s32 t1 = actor->mtx_words[1];
            s32 t2 = actor->mtx_words[2];
            s32 t3 = actor->mtx_words[3];
            s32 t4 = actor->mtx_words[4];
            s32 t5 = actor->mtx_words[5];
            s32 t6 = actor->pos_x.w;
            flags = t6;
            actor->pos_y.w = t0 + t1 + t2 + t3 + t4 + t5;
        }
        sw_id = actor->spawn_type.u;
        actor->flags = flags;
        switch (sw_id) {
    case LARVA_SPAWN_CEILING_DROP:
        {
            u16 a = actor->vel_x.u;
            u16 b = actor->vel_z.u;
            actor->flags = flags | LARVA_BE_FLAG_CEILING;
            actor->rot_z = 0;
            actor->rot_x = 0;
            actor->rot_save_x = a;
            actor->rot_save_z = b;
            if ((RE2_PTR_ADDR(actor) << 2) & 1U) actor->rot_save_z = b;
        }
        goto set_y;
    case LARVA_SPAWN_CEILING_SPAWNER:
        actor->flags = flags | LARVA_BE_FLAG_SPAWNER;
        p->fields.spawn_limit = k_larva_spawn_limit_tbl[em_util_find_active_by_type(actor, NULL, EM_ID_MOTH, 0)];
        break;
    case LARVA_SPAWN_WALL_POS_Z:
        larva_init_wall_pose(actor, (actor_rand_u8() & BYTE_MASK) * LARVA_RAND_YAW_STEP, 0, ANGLE_90);
        break;
    case LARVA_SPAWN_WALL_POS_X:
        larva_init_wall_pose(actor, ANGLE_90, ((actor_rand_u8() & BYTE_MASK) * LARVA_RAND_YAW_STEP) + ANGLE_90, 0);
        break;
    case LARVA_SPAWN_WALL_NEG_Z:
        larva_init_wall_pose(actor, (actor_rand_u8() & BYTE_MASK) * LARVA_RAND_YAW_STEP, 0, -ANGLE_90);
        break;
    case LARVA_SPAWN_WALL_NEG_X:
        larva_init_wall_pose(actor, -ANGLE_90, ((actor_rand_u8() & BYTE_MASK) * LARVA_RAND_YAW_STEP) + ANGLE_90, 0);
        break;
    case LARVA_SPAWN_WALL_FLAGGED:
        actor->sub.fields.wall_mode.s = 1;
    default:
    set_y:
        actor->rot_y.s = (actor_rand_u8() & BYTE_MASK) * LARVA_RAND_YAW_STEP;
        break;
    }
    }
    actor->vel_x.u = 0;
    actor->vel_y = 0;
    actor->vel_z.u = 0;
}

void larva_init_wall_pose(LarvaActor *actor, s32 rot_x, s32 rot_y, s32 rot_z) {
    actor->col_radius = LARVA_WALL_COL_RADIUS;
    actor->flags |= LARVA_BE_FLAGS_WALL;
    actor->rot_x = (s16) rot_x;
    actor->rot_y.s = (s16) rot_y;
    actor->rot_z = (s16) rot_z;
    actor->col_y_min = 0;
    actor->sub.fields.wall_mode.s = 1;
    if ((((Re2GameState *)g_game_state)->player_pos_y.w - LARVA_WALL_HEIGHT_THRESH) < actor->pos_y.w) {
        actor->flags |= LARVA_BE_FLAG_WALL_LOW;
    }
}

void larva_ai_dispatch(LarvaActor *actor, s32 anim_tbl, s32 anim_data) {
    LarvaSub *p;

    p = &actor->sub;
    if (p->fields.spit_cooldown.u != 0) {
        p->fields.spit_cooldown.u--;
        if (p->fields.spit_cooldown.u == 0) {
            ((Re2GameState *)g_game_state)->ivy_global_flg &= LARVA_STATUS_SPIT_LOCK_INV;
        }
    }
    if (p->fields.ai_timer != 0) {
        p->fields.ai_timer--;
    }
    RE2_FPTR_GET(k_larva_ai_state_tbl[actor->routine.bytes.routine_1], k_larva_ai_state_tbl_PcFn)(actor, anim_tbl, anim_data);
}

void larva_crawl_or_spit(LarvaActor *actor, s32 anim_tbl, s32 anim_data) {
    if (bitflag_test(&g_room_flags, LARVA_ROOM_FLAG_PAUSE) == 0) {
        if (actor->routine.bytes.routine_2 == 0) {
            larva_crawl_chase(actor, anim_tbl, anim_data);
            return;
        }
        larva_spit_acid(actor, anim_tbl, anim_data);
    }
}

enum LarvaCrawlStep {
    LARVA_CRAWL_INIT        = 0,
    LARVA_CRAWL_DIRECT_TURN = 1,
    LARVA_CRAWL_PATH_FOLLOW = 2
};

void larva_crawl_chase(LarvaActor *actor, s32 anim_tbl, s32 anim_data) {
    VECTOR pos;
    LarvaSub *s2 = &actor->sub;
    s16 turn;

    pos.vx = ((LarvaActor *)g_player_actor)->pos_x.w;
    pos.vz = ((LarvaActor *)g_player_actor)->pos_z.w;
    switch (actor->routine.bytes.routine_3) {
    case LARVA_CRAWL_INIT:
        actor->routine.bytes.routine_3 = 1;
        actor->vel_x.s = 2;
        actor->turn_timer = (actor_rand_u8() + 1) & 7;
    case LARVA_CRAWL_DIRECT_TURN:
        if (actor->turn_timer == 0) {
            turn = actor_calc_turn_step_xz(actor, pos.vx, pos.vz, 2);
            actor->turn_timer = 4;
        } else {
            turn = 0;
        }
        break;
    case LARVA_CRAWL_PATH_FOLLOW:
        pos.vy = 0;
        blk_path_update_enemy_route(actor, &pos, 0, 0);
        turn = actor_calc_turn_step_xz(actor, actor->dest_x, actor->dest_z, 2);
        if (--actor->timer.s == 0) {
            actor->routine.bytes.routine_3 = 1;
        }
        break;
    }
    actor->turn_timer--;
    actor->rot_y.s += (s2->fields.spit_cooldown.u == 0) ? turn : -turn;
    actor_apply_local_vel_xz(actor, 0);
    if (actor->sub.fields.spit_cooldown.u == 0) {
        if (!(((Re2GameState *)g_game_state)->ivy_global_flg & LARVA_STATUS_SPIT_LOCK)) {
            if (actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_22_5) == 0 && actor->dist_to_player < LARVA_SPIT_DIST_MAX) {
                if ((LARVA_SPIT_PROB_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                    ((Re2GameState *)g_game_state)->ivy_global_flg |= LARVA_STATUS_SPIT_LOCK;
                    s2->fields.spit_cooldown.u = LARVA_SPIT_COOLDOWN_FRAMES;
                    actor->routine.u16s.lo = LARVA_SUBSTATE_ENTER_ACTION;
                }
            }
        }
    }
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LARVA_ANIM_STEP_NORMAL);
}

enum LarvaSpitStep {
    LARVA_SPIT_WINDUP_INIT     = 0,
    LARVA_SPIT_WINDUP_WAIT     = 1,
    LARVA_SPIT_EMIT_PROJECTILE = 2,
    LARVA_SPIT_RECOVER         = 3
};

void larva_spit_acid(LarvaActor *actor, s32 anim_tbl, s32 anim_data) {
    SVECTOR sv1;
    SVECTOR sv2;
    u16 rem_timer;
    u8 step;
    Re2PartsWork *p;

    step = actor->routine.bytes.routine_3;
    switch (step) {
    case LARVA_SPIT_WINDUP_INIT:
        actor->anim_state.s_word = LARVA_ANIM_SPIT_WINDUP;
        actor->routine.bytes.routine_3 = 1U;
        actor->timer.u = LARVA_SPIT_WINDUP_FRAMES;

    case LARVA_SPIT_WINDUP_WAIT:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LARVA_ANIM_STEP_SPIT);
        rem_timer = actor->timer.u - 1;
        actor->timer.u = rem_timer;
        if ((rem_timer << 16) == 0) {
            actor->routine.bytes.routine_3 = 2U;
            return;
        }
        return;
    case LARVA_SPIT_EMIT_PROJECTILE:
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        actor->routine.bytes.routine_3 = 3U;
        sv1.vx = 0;
        sv1.vy = 0;
        sv1.vz = 0;
        sv2.vx = 0;
        sv2.vy = 0;
        sv2.vz = 0;
        esp_spawn_with_rot(LARVA_ESP_ACID_SPIT, actor->rot_y.s, p[2].world_mtx, &sv1, &sv2);
        actor->anim_state.s_word = LARVA_ANIM_SPIT_RECOVER;
        sndmgr_queue_actor_sfx(0, actor);

    case LARVA_SPIT_RECOVER:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LARVA_ANIM_STEP_SPIT);
        if (actor->anim_state.bytes.routine_2 == 0) {
            actor->routine.s16s.lo = 0;
        }
        break;
    }
}

void larva_drop_from_ceiling(LarvaActor *actor, s32 anim_tbl, s32 anim_data) {
    s16 floor_y;

    if (bitflag_test(&g_room_flags, LARVA_ROOM_FLAG_PAUSE) == 0) {
        if (actor->routine.bytes.routine_2 == 0) {
            actor->routine.bytes.routine_2 = 1U;
            actor->vel_y = LARVA_DROP_GRAVITY;
            actor->rot_z = ANGLE_45;
            actor->vel_z.s = 0;
            actor->vel_x.s = 0;
            actor->invuln_timer = (u8) (actor->invuln_timer | S8_SIGN_BIT);
            actor->spawn_type.u = (u16) (actor->spawn_type.u & LARVA_SPAWN_TYPE_CLEAR_14);
        }
        if (actor->vel_y < LARVA_DROP_MAX_VEL_Y) {
            actor->vel_y = (s16) ((u16) actor->vel_y + LARVA_DROP_GRAVITY);
        }
        actor_apply_local_vel_yz(actor, 0, -actor->rot_z);
        floor_y = actor->floor_y;
        if (actor->pos_y.w >= floor_y) {
            actor->pos_y.w = (s32) floor_y;
            actor->rot_z = 0;
            actor->routine.sbytes.routine_1 = 0;
            actor->routine.u16s.lo = 0;
            actor->invuln_timer = (u8) (actor->invuln_timer & BIT_MASK_7);
            sndmgr_queue_actor_sfx(1, actor);
        }
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LARVA_ANIM_STEP_NORMAL);
    }
}

void larva_spawner_ceiling(LarvaActor *actor) {
    RE2_FPTR_GET(k_larva_spawner_ceil_tbl[actor->routine.bytes.routine_2], LarvaSpawnerStateFn)(actor);
    larva_count_active(actor);
}

void larva_spawner_wait_player(LarvaActor *actor) {
    LarvaActor *pl = (LarvaActor *)g_player_actor;
    LarvaSub *sub = &actor->sub;
    u32 st;

    if (actor->routine.bytes.routine_3 == 0) {
        actor->routine.bytes.routine_3 = 1;
        actor->timer.s = LARVA_SPAWN_WAIT_BASE - (actor_rand_u8() & BIT_MASK_5);
    }
    if (actor->trigger_flag != 0) {
        st = pl->routine.word & LARVA_PL_RTN_HI_MASK;
        if (st == RE2_RTN_MOVE_1 || st == LARVA_PL_RTN_MOVE_3) {
            actor->timer.s -= LARVA_SPAWN_TIMER_STEP_WALK;
        } else if (st == RE2_RTN_MOVE_2) {
            actor->timer.s -= LARVA_SPAWN_TIMER_STEP_RUN;
        }
        if (--actor->timer.s <= 0 || pl->hp < 0) {
            if ((LARVA_SPAWN_PROB_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                sub->fields.spawn_count.s = ((LARVA_SPAWN_BURST_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) ? 5 : 2;
                sub->fields.target_x.u = pl->pos_x.u.lo;
                sub->fields.target_z.u = pl->pos_z.u.lo;
                actor->routine.s16s.lo = LARVA_SUBSTATE_ENTER_ACTION;
            }
            actor->timer.s = 0;
        }
    }
}

void larva_spawner_emit(LarvaActor *actor) {
    LarvaSub *sub = &actor->sub;

    if (actor->routine.bytes.routine_3 == 0) {
        while (--sub->fields.spawn_count.u != INVALID_IDX_U8) {
            s32 x = sub->fields.target_x.s + (((actor_rand_u8() & BIT_MASK_4) - 7) * LARVA_EMIT_SPREAD_STEP);
            s32 z = sub->fields.target_z.s + (((actor_rand_u8() & BIT_MASK_4) - 7) * LARVA_EMIT_SPREAD_STEP);
            LarvaActor *o = larva_spawn_child(actor, LARVA_SPAWN_CEILING_DROP, x, z);
            if (o == NULL) {
                break;
            }
            o->vel_x.u = sub->fields.target_x.s;
            o->vel_z.u = sub->fields.target_z.s;
            if ((actor->timer.s = k_larva_emit_delay_tbl[actor_rand_u8() & 7]) != 0) {
                actor->routine.bytes.routine_3 = 1;
                return;
            }
        }
        actor->routine.bytes.routine_3 = 0;
        actor->routine.bytes.routine_2++;
        return;
    }
    if (--actor->timer.s == 0) {
        actor->routine.bytes.routine_3 = 0;
    }
}

void larva_spawner_reset(LarvaActor *actor) {
    actor->routine.s16s.lo = 0;
}

void larva_count_active(LarvaActor *actor) {
    LarvaSub *sub;

    sub = &actor->sub;
    if (sub->fields.recount_timer.u == 0) {
        sub->fields.active_count.u = em_util_find_active_by_type(actor, NULL, EM_ID_MAGGOT, 0);
        sub->fields.recount_timer.u = LARVA_RECOUNT_INTERVAL;
    } else {
        sub->fields.recount_timer.u--;
    }
}

void larva_idle_wriggle(void *actor, s32 anim_tbl, s32 anim_data) {
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LARVA_ANIM_STEP_NORMAL);
}

void larva_circle_patrol(LarvaActor *actor, s32 anim_tbl, s32 anim_data) {
    LarvaSub *s1 = &actor->sub;

    if (actor->routine.bytes.routine_2 == 0) {
        actor->routine.bytes.routine_2 = 1;
        actor->vel_x.s = 2;
        actor->vel_z.s = 0;
        actor->vel_y = 0;
        s1->fields.target_x.s = (actor_rand_u8() & 1) ? 2 : -2;
        actor->timer.s = FX_ONE;
    }
    actor->rot_y.u += s1->fields.target_x.s;
    actor_apply_local_vel_xz(actor, 0);
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LARVA_ANIM_STEP_NORMAL);
    actor->timer.s -= 2;
    if (actor->timer.s < 0) {
        s1->fields.target_x.s *= -1;
        actor->timer.s = FX_ONE;
    }
    if (((Re2GameState *)g_game_state)->player_weapon_id == LARVA_PL_STATE_STOMP) {
        actor->col_y_min = actor->pos_y.s.lo;
        actor->col_y_max = -actor->pos_y.s.lo;
    } else {
        actor->col_y_min = -LARVA_COL_SIZE_DEFAULT;
        actor->col_y_max = LARVA_COL_SIZE_DEFAULT;
    }
}

void larva_spawner_trigger(LarvaActor *actor) {
    RE2_FPTR_GET(k_larva_spawner_trig_tbl[actor->routine.bytes.routine_2], LarvaSpawnerStateFn)(actor);
    larva_count_active(actor);
}

void larva_spawner_check_event(LarvaActor *actor) {
    LarvaSub *sub;

    sub = &actor->sub;
    if (actor->trigger_flag != 0) {
        actor->trigger_flag = 0;
        sub->fields.spawn_count.s = 5;
        sub->fields.target_x.u = actor->pos_x.u.lo;
        sub->fields.target_z.u = actor->pos_z.u.lo;
        actor->routine.s16s.lo = LARVA_SUBSTATE_ENTER_ACTION;
    }
}

void larva_spawner_trigger_reset(LarvaActor *actor) {
    actor->routine.s16s.lo = 0;
}

void larva_damage_noop(void) {

}

void larva_death_squash(LarvaActor *actor, s32 anim_tbl, s32 anim_data) {
    Re2ShadowSlot *p208 = RE2_PTR_GET(actor->shadow_slot, Re2ShadowSlot);
    u32 i;
    Re2PartsWork *p;

    if (actor->routine.bytes.routine_2 == 0) {
        actor->routine.bytes.routine_2 = 1;
        actor->anim_state.s_word = 0;
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), LARVA_ANIM_STEP_NORMAL);
        larva_spawn_splatter_fx(actor, 0, k_larva_squash_fx_id_tbl[actor->routine.bytes.routine_1 - 1]);
        shadow_set_slot_color(p208, LARVA_SQUASH_SHADOW_COLOR);
        if (actor->sub.fields.wall_mode.u != 0) {
            actor_set_defeated_flag(actor);
        }
        actor->timer.s = FX_ONE;
        for (i = 0; i < 3; i++) {
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[i];
            p->scale_x = FX_ONE;
            p->scale_y = FX_ONE;
            p->scale_z = FX_ONE;
            *(s32 *)&p->col_ofs_x = LARVA_SQUASH_BLOOD_TIMER;
            *(s32 *)&p->cur_rot_z = LARVA_SQUASH_BLOOD_COLOR;
            p->flags |= LARVA_SQUASH_PART_FLAGS;
        }
    } else {
        for (i = 0; i < 3; i++) {
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[i];
            p->scale_y = actor->timer.s;
        }
        actor->timer.s -= LARVA_SQUASH_SCALE_STEP;
        p208->radius_z += LARVA_SQUASH_SHADOW_DZ;
        p208->radius_x += LARVA_SQUASH_SHADOW_DX;
        if (actor->timer.s < LARVA_SQUASH_SCALE_MIN) {
            actor->timer.s = FX_ONE;
            actor->routine.s_word = (RE2_BE4((actor->routine.bytes.routine_1 << 16)) + LARVA_RTN_CORPSE_FADE_BASE);
        }
    }
}

void larva_attack_noop(void) {

}

enum LarvaCorpseFadeStep {
    LARVA_FADE_INIT        = 0,
    LARVA_FADE_WAIT_DELAY  = 1,
    LARVA_FADE_SHRINK_FREE = 2
};

void larva_corpse_fade(LarvaActor *actor) {
    Re2ShadowSlot *p208 = RE2_PTR_GET(actor->shadow_slot, Re2ShadowSlot);
    u32 i;

    switch (actor->routine.bytes.routine_2) {
    case LARVA_FADE_INIT:
        actor->routine.bytes.routine_2 = LARVA_FADE_WAIT_DELAY;
        actor->timer.s = k_larva_corpse_fade_delay_tbl[actor->routine.bytes.routine_1 - 1];
    case LARVA_FADE_WAIT_DELAY:
        if (((Re2GameState *)g_game_state)->scenario_flags >= 0) {
            if (--actor->timer.s == 0) {
                actor->routine.bytes.routine_2 = LARVA_FADE_SHRINK_FREE;
                actor->timer.s = FX_ONE;
            }
        }
        break;
    case LARVA_FADE_SHRINK_FREE:
        if (((Re2GameState *)g_game_state)->scenario_flags >= 0) {
            for (i = 0; i < 3; i++) {
                Re2PartsWork *p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[i];
                s16 v = actor->timer.s;
                p->scale_z = v;
                p->scale_x = v;
            }
            actor->timer.s -= LARVA_ANIM_STEP_NORMAL;
            if (actor->timer.s < 0) {
                actor->timer.s = 0;
            }
            if ((s16)p208->radius_z != 0) {
                p208->radius_z -= 4;
                if ((s16)p208->radius_z <= 0) {
                    p208->radius_z = 0;
                }
            }
            if ((s16)p208->radius_x != 0) {
                p208->radius_x -= LARVA_FADE_SHADOW_SHRINK_X;
                if ((s16)p208->radius_x <= 0) {
                    if (actor->sub.fields.spit_cooldown.u != 0) {
                        ((Re2GameState *)g_game_state)->ivy_global_flg &= LARVA_STATUS_SPIT_LOCK_INV;
                    }
                    p208->active = 0;
                    em_mgr_free_enemy(actor);
                }
            }
        }
        break;
    }
}

void larva_spawn_splatter_fx(void *actor_ptr, u8 part_idx, u8 fx_idx) {
    Re2Actor *actor = (Re2Actor *)actor_ptr;
    SVECTOR sv;
    Ovl36Tbl *tbl;
    s16 ang;
    Re2PartsWork *p;
    u32 id;

    tbl = &k_larva_splatter_esp_tbl[fx_idx];
    ang = actor_atan2_xz(actor->pos_x.s.lo, actor->pos_z.s.lo, ((Re2Actor *)g_player_actor)->pos_x.s.lo, ((Re2Actor *)g_player_actor)->pos_z.s.lo);
    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[part_idx];
    id = (tbl->b0 & BIT_MASK_7) << 24;
    sv.vx = p->world_x.s.lo;
    sv.vy = p->world_y.s.lo;
    sv.vz = p->world_z.s.lo;
    id |= (tbl->b1 + tbl->h2) << 16;
    id |= tbl->h4;
    esp_spawn_basic(id, ang, &k_gte_identity_mtx, &sv);
}

void larva_set_target_damage(s32 is_partner, s32 dmg_sub) {
    Re2Actor *target;

    if (is_partner != 0) {
        target = RE2_PTR_GET(((Re2GameState *)g_game_state)->target_actor_ptrs[1], Re2Actor);
    } else {
        target = (Re2Actor *)g_player_actor;
    }
    target->routine.sbytes.routine_0 = RE2_ROUTINE_DAMAGE;
    target->routine.sbytes.routine_1 = (s8) dmg_sub;
    target->routine.sbytes.routine_2 = 0;
    target->routine.sbytes.routine_3 = 0;
    target->invuln_timer |= S8_SIGN_BIT;
}

void *larva_spawn_child(LarvaActor *spawner, s16 spawn_type, s32 pos_x, s32 pos_z) {
    LarvaSub *sub;
    LarvaActor *child;

    sub = &spawner->sub;
    if (sub->fields.active_count.u < sub->fields.spawn_limit) {
        child = (LarvaActor *)em_mgr_spawn_enemy(EM_ID_MAGGOT);
        if (child != NULL) {
            if (spawner->flags & LARVA_BE_FLAG_CHILD_COPY) {
                child->flags |= LARVA_BE_FLAG_CHILD_COPY;
            }
            child->spawn_type.s = spawn_type;
            child->pos_x.w = pos_x;
            {
                s32 t2c = spawner->pos_y.w;
                child->pos_z.w = pos_z;
                child->pos_y.w = t2c;
            }
            sub->fields.active_count.u = (u8) (sub->fields.active_count.u + 1);
            return child;
        }
        return NULL;
    }
    return NULL;
}
