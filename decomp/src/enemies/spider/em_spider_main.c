/* enemies/spider/em_spider_main.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define SPIDER_GAME_FLAG_EVENT_PAUSE 0x20000000
#define SPIDER_CFG_EASY_MODE         0x20
#define SPIDER_FLOOR_HEIGHT          1800
#define SPIDER_BG_COL_RADIUS         0x600
#define SPIDER_WATER_SURFACE_OFFSET  70
#define SPIDER_FLAG_INIT_COLLISION   0x00C00000
#define SPIDER_FLAG_ON_FLOOR         0x0C000000
#define SPIDER_FLAG_ON_CEILING       0x10000000
#define SPIDER_AI_CLEAR_WORDS_U      12U
#define SPIDER_ANIM_IDLE_CTRL        0x01000000
#define SPIDER_ANIM_IDLE_LOOP        0x0300
#define SPIDER_ANIM_STEP_INIT        0x0100
#define SPIDER_ANIM_STEP_IDLE        0x0400
#define SPIDER_LEG_COL_SIZE_XY       0x60
#define SPIDER_LEG_COL_SIZE_Z        0x200
#define SPIDER_LEG_COL_HEIGHT        0x138
#define SPIDER_SHADOW_RADIUS_XY      0x03200320
#define SPIDER_DETECT_RADIUS         800
#define SPIDER_WALL_COL_HEIGHT       0x400
#define SPIDER_CEILING_DROP_OFFSET   1250
#define SPIDER_WALL_ROT_SHIFT        10
#define SPIDER_SPAWN_FLOOR_MASK      0xF0
#define SPIDER_DEFAULT_WALL_TARGET_Y (-3960)
#define SPIDER_IDLE_TIMER_BIAS       10
#define SPIDER_RTN_MOVE_ALT          0x01040000

typedef enum SpiderSpawnPlacement {
    SPIDER_SPAWN_FLOOR = 0,
    SPIDER_SPAWN_CEILING_A = 2,
    SPIDER_SPAWN_CEILING_B = 3,
    SPIDER_SPAWN_WALL_EAST_A = 4,
    SPIDER_SPAWN_WALL_EAST_B = 5,
    SPIDER_SPAWN_WALL_SOUTH_A = 6,
    SPIDER_SPAWN_WALL_SOUTH_B = 7,
    SPIDER_SPAWN_WALL_WEST_A = 8,
    SPIDER_SPAWN_WALL_WEST_B = 9,
    SPIDER_SPAWN_WALL_NORTH_A = 10,
    SPIDER_SPAWN_WALL_NORTH_B = 11
} SpiderSpawnPlacement;

typedef enum SpiderIdleStep {
    SPIDER_IDLE_INIT = 0,
    SPIDER_IDLE_WAIT = 1
} SpiderIdleStep;

typedef struct {
    u8 pad00[0x19A60];
    s32 status_flags;
} SpiderGameStatus;
typedef struct {
    u8 pad00[4];
    u8 routine_0;
    u8 pad05[0x23];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x16E];
    s8 floor_idx;
    s32 anim_data_ptr;
    u8 pad1A8[0x70];
    s32 parts_ptr;
    u8 pad21C[0x42];
    s16 ground_y;
    u8 pad260[0x0F];
    u8 damage_timer;
    u8 pad270[0x69];
    u8 attack_cooldown;
    u8 pad2DA;
    u8 in_water_flag;
} SpiderWork;
typedef struct {
    u8 pad0[0x19A3C];
    s32 difficulty_flags;
} SpiderGameConfig;
typedef struct {
    s32 w[8];
} Copy32;
typedef struct {
    u8 reserved_a[0x130];
    s16 col_offset_x;
    s16 col_offset_y;
    s16 col_size_x;
    s16 col_size_y;
    s16 col_size_z;
    s16 col_height;
} SpiderLegPart;
typedef struct {
    u8 pad_000[0xBC0];
    SpiderLegPart leg_part;
} SpiderLegPartsBuf;
typedef struct {
    s16 timer;
    s16 target_rot_z;
    s16 stuck_flag;
    u16 stuck_timer;
    u8 reserved_a;
    u8 leg_count;
    u8 surface_mode;
    u8 reserved_b;
    u8 reserved_c;
    u8 wall_flag;
    u8 reserved_d[6];
    s32 target_y;
    u8 wall_dir;
    u8 pad_19;
    u8 action_timer;
    u8 saved_r1;
    u8 saved_r2;
    u8 saved_r3;
    u8 pad_1E[0xA];
    s32 buddy_actor;
} SpiderAiState;
typedef struct {
    s32 flags;
    union {
        s32 word;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad_08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x32];
    s16 rot_y;
    s16 rot_z;
    u8 pad_6A[0xB6];
    union {
        Copy32 raw;
        struct {
            u8 pad_00[0x14];
            s16 col_offset_y;
            u8 pad_16[0xA];
        } fields;
    } hitbox;
    u8 pad_140[0x62];
    u8 floor_idx;
    u8 pad_1A3;
    s32 anim_data_ptr;
    u8 pad_1A8[2];
    union {
        u16 word;
        struct {
            u8 hi;
            u8 lo;
        } b;
    } spawn_type;
    u8 pad_1AC[0x3C];
    s32 anim_ctrl;
    u8 pad_1EC;
    s8 anim_speed_0;
    s8 anim_speed_1;
    s8 anim_speed_2;
    u8 pad_1F0[2];
    s16 hp;
    u16 idle_timer;
    u8 pad_1F6[0x12];
    u8 shadow_slot[0x10];
    s32 parts_ptr;
    u8 pad_21C[0x18];
    F5_PTR_CELL(SpiderLegPartsBuf) leg_parts;
    u8 pad_238[0x24];
    s8 aim_flag_a;
    s8 aim_flag_b;
    s16 ground_y;
    u8 pad_260[4];
    s16 vel_x;
    u8 pad_266[2];
    s16 vel_y;
    u8 pad_26A[2];
    s16 vel_z;
    u8 pad_26E;
    u8 damage_timer;
    u8 pad_270[0x14];
    s32 active_state;
    u8 pad_288[2];
    s16 detect_radius;
    u8 pad_28C[0x28];
    union {
        SpiderAiState state;
        s32 clear_words[0xC];
    } ai;
} SpiderActorWork;

typedef s32 (*SpiderFloorStateFn)();

extern u8 g_game_state[];
typedef void (*k_spider_main_state_tbl_PcFn)(SpiderWork *, s32, s32);
extern F5_FPTR_CELL(k_spider_main_state_tbl_PcFn) k_spider_main_state_tbl[];
extern u16 k_spider_hp_normal_tbl[];
extern u16 k_spider_hp_easy_tbl[];
extern Copy32 k_spider_surface_hitbox_tbl[];
typedef void (*k_spider_surface_mode_tbl_PcFn)(void *, void *, void *);
extern F5_FPTR_CELL(k_spider_surface_mode_tbl_PcFn) k_spider_surface_mode_tbl[];
extern s32 k_spider_floor_state_tbl;

extern void col_resolve_actor_all(SpiderWork *);
extern void col_check_actor_bg(SpiderWork *, s32);
extern s32 aot_get_water_height_at(s32, s32);
extern void spider_update_blood_pool(SpiderWork *);
extern void spider_update_spark_fx(SpiderWork *);
extern s32 actor_rand_u8(void);
extern void shadow_alloc_slot(void *, u32, u32, s32, void *);
extern s32 em_util_find_active_by_type(void *, void *, s32, s32);
extern s16 sca_check_actor_collision(void *, s32, s32, u32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern s32 spider_find_adjacent_wall(void *);
extern s32 *spider_select_target(void *);
extern void spider_set_height_aim_flags(void *);

void spider_update(SpiderWork *actor) {
    if (!(((SpiderGameStatus *)g_game_state)->status_flags & SPIDER_GAME_FLAG_EVENT_PAUSE)) {
        if (actor->damage_timer & BIT_MASK_7) {
            actor->damage_timer--;
        }
        if (actor->attack_cooldown != 0) {
            actor->attack_cooldown--;
        }
        F5_FPTR_GET(k_spider_main_state_tbl[actor->routine_0], k_spider_main_state_tbl_PcFn)(actor, actor->anim_data_ptr, actor->parts_ptr);
        actor->floor_idx = -actor->pos_y / SPIDER_FLOOR_HEIGHT;
        col_resolve_actor_all(actor);
        col_check_actor_bg(actor, SPIDER_BG_COL_RADIUS);
        spider_update_blood_pool(actor);
        spider_update_spark_fx(actor);
    } else if (actor->in_water_flag != 0) {
        s32 y = aot_get_water_height_at(actor->pos_x, actor->pos_z) + SPIDER_WATER_SURFACE_OFFSET;
        if (y < actor->ground_y) {
            actor->pos_y = y;
        } else {
            actor->pos_y = actor->ground_y;
        }
    }
}

void spider_init(SpiderActorWork *actor, s32 anim_data_ptr, s32 parts_ptr) {
    s32 s0;
    u32 i;
    SpiderLegPart *p;
    SpiderAiState *s2;
    u32 flags;

    actor->routine.word = RE2_RTN_MOVE_0;
    actor->flags |= SPIDER_FLAG_INIT_COLLISION;
    s0 = actor_rand_u8() & 3;
    {
        s32 hp;
        if (((SpiderGameConfig *)g_game_state)->difficulty_flags & SPIDER_CFG_EASY_MODE) {
            hp = k_spider_hp_easy_tbl[actor_rand_u8() & BIT_MASK_4] + s0;
        } else {
            hp = k_spider_hp_normal_tbl[actor_rand_u8() & BIT_MASK_4] + s0;
        }
        i = 0;
        actor->hp = hp;
        actor->anim_speed_0 = 6;
        actor->anim_speed_1 = 6;
        actor->anim_speed_2 = 6;
        actor->vel_z = 0;
        actor->vel_y = 0;
        actor->vel_x = 0;
        do {
            actor->ai.clear_words[i] = 0;
            i++;
        } while (i < SPIDER_AI_CLEAR_WORDS_U);
    }
    actor->anim_ctrl = SPIDER_ANIM_IDLE_CTRL;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data_ptr), F5_PTR(void, parts_ptr), SPIDER_ANIM_STEP_INIT);
    actor->aim_flag_a = 0;
    actor->aim_flag_b = 8;
    p = &F5_PTR_GET(actor->leg_parts, SpiderLegPartsBuf)->leg_part;
    p->col_size_x = SPIDER_LEG_COL_SIZE_XY;
    p->col_size_y = SPIDER_LEG_COL_SIZE_XY;
    p->col_size_z = SPIDER_LEG_COL_SIZE_Z;
    p->col_offset_x = 0;
    p->col_offset_y = 0;
    p->col_height = SPIDER_LEG_COL_HEIGHT;
    shadow_alloc_slot(actor->shadow_slot, 0, SPIDER_SHADOW_RADIUS_XY, 0, &actor->pos_x);
    s2 = &actor->ai.state;
    s2->leg_count = 8;
    actor->active_state = 1;
    actor->hitbox.raw = k_spider_surface_hitbox_tbl[0];
    actor->detect_radius = SPIDER_DETECT_RADIUS;
    if (em_util_find_active_by_type(actor, &s2->buddy_actor, EM_ID_SPIDER, 1) == 0) {
        s2->buddy_actor = 0;
    }
    switch (actor->spawn_type.word & BIT_MASK_4) {
    case SPIDER_SPAWN_FLOOR:
        s2->surface_mode = 0;
        s2->target_rot_z = 0;
        actor->flags |= SPIDER_FLAG_ON_FLOOR;
        break;
    case SPIDER_SPAWN_CEILING_A:
    case SPIDER_SPAWN_CEILING_B:
        s2->surface_mode = 1;
        s2->target_rot_z = ANGLE_180;
        actor->rot_z = ANGLE_180;
        actor->hitbox.fields.col_offset_y = 0;
        actor->flags |= SPIDER_FLAG_ON_CEILING;
        s2->target_y = actor->pos_y + SPIDER_CEILING_DROP_OFFSET;
        break;
    case SPIDER_SPAWN_WALL_EAST_A:
    case SPIDER_SPAWN_WALL_EAST_B:
    case SPIDER_SPAWN_WALL_SOUTH_A:
    case SPIDER_SPAWN_WALL_SOUTH_B:
    case SPIDER_SPAWN_WALL_WEST_A:
    case SPIDER_SPAWN_WALL_WEST_B:
    case SPIDER_SPAWN_WALL_NORTH_A:
    case SPIDER_SPAWN_WALL_NORTH_B:
        s2->surface_mode = 3;
        s2->target_rot_z = ANGLE_180;
        s2->wall_dir = (s8)((actor->spawn_type.b.lo - 4) >> 1);
        actor->rot_y = (s16)(s2->wall_dir << SPIDER_WALL_ROT_SHIFT);
        actor->hitbox.raw = k_spider_surface_hitbox_tbl[2];
        sca_check_actor_collision(&actor->pos_x, SPIDER_DETECT_RADIUS, 1 << actor->floor_idx, SPIDER_WALL_COL_HEIGHT);
        spider_find_adjacent_wall(actor);
        flags = actor->spawn_type.word & SPIDER_SPAWN_FLOOR_MASK;
        if (flags == 0) {
            s2->target_y = SPIDER_DEFAULT_WALL_TARGET_Y;
        } else {
            s2->target_y = -((flags >> 4) * SPIDER_FLOOR_HEIGHT) + SPIDER_CEILING_DROP_OFFSET;
        }
        s2->wall_flag = 1;
        break;
    }
}

void spider_ai_dispatch(SpiderActorWork *actor, void *anim_data_ptr, void *parts_ptr) {
    SpiderAiState *p = &actor->ai.state;

    spider_select_target(actor);
    F5_FPTR_GET(k_spider_surface_mode_tbl[actor->ai.state.surface_mode], k_spider_surface_mode_tbl_PcFn)(actor, anim_data_ptr, parts_ptr);
    spider_set_height_aim_flags(actor);
    if (actor->ai.state.timer != 0) {
        actor->ai.state.timer -= 1;
    }
    if (p->action_timer != 0) {
        p->action_timer -= 1;
    }
    if (p->stuck_flag != 0) {
        p->stuck_timer += 1;
    } else {
        p->stuck_timer = 0;
        p->saved_r1 = actor->routine.b.r1;
        p->saved_r2 = actor->routine.b.r2;
        p->saved_r3 = actor->routine.b.r3;
    }
}

void spider_floor_dispatch(SpiderActorWork *actor) {
    F5_FPTR_LOAD(&(&k_spider_floor_state_tbl)[actor->routine.b.r1], SpiderFloorStateFn)();
}

void spider_idle_anim_step(SpiderActorWork *actor, s32 anim_data_ptr, s32 parts_ptr) {
    u16 next_timer;
    u8 sub_step;

    sub_step = actor->routine.b.r2;
    switch (sub_step) {                              
    case SPIDER_IDLE_INIT:
        actor->anim_ctrl = SPIDER_ANIM_IDLE_LOOP;
        actor->routine.b.r2 = 1U;
        actor->idle_timer = (u16)(((actor_rand_u8() & BYTE_MASK) + SPIDER_IDLE_TIMER_BIAS) & BIT_MASK_5);
        
    case SPIDER_IDLE_WAIT:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_data_ptr), F5_PTR(void, parts_ptr), SPIDER_ANIM_STEP_IDLE);
        next_timer = actor->idle_timer - 1;
        actor->idle_timer = next_timer;
        if ((s16) next_timer == -1) {
            actor->routine.word = RE2_RTN_MOVE_1;
            if (actor_rand_u8() & 1) {
                actor->routine.word = SPIDER_RTN_MOVE_ALT;
            }
        }
        return;
    }
}
