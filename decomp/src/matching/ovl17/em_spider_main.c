/* ovl17/em_spider_main.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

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
    u8 pad1A3;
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
    u8 reserved_e[0xF];
    s32 buddy_actor;
} SpiderAiState;
typedef struct {
    u8 reserved_a[0x2B4];
    s32 clear_word;
} SpiderClearSlot;
typedef struct {
    s32 flags;
    s32 routine_word;
    u8 reserved_a[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
} SpiderBaseWork;

typedef s32 (*SpiderFloorStateFn)();

extern u8 g_game_state[];
extern void (*k_spider_main_state_tbl[])(SpiderWork *, s32, s32);
extern u16 k_spider_hp_normal_tbl[];
extern u16 k_spider_hp_easy_tbl[];
extern Copy32 k_spider_surface_hitbox_tbl[];
extern void (*k_spider_surface_mode_tbl[])(void *, s32, s32);
extern s32 k_spider_floor_state_tbl;

extern void col_resolve_actor_all(SpiderWork *);
extern void col_check_actor_bg(SpiderWork *, s32);
extern s32 aot_get_water_height_at(s32, s32);
extern void spider_update_blood_pool(SpiderWork *);
extern void spider_update_spark_fx(SpiderWork *);
extern s32 actor_rand_u8(void);
extern s32 shadow_alloc_slot();
extern s32 em_util_find_active_by_type();
extern s32 sca_check_actor_collision();
extern s32 skelanim_step_euler_keyframe();
extern s32 spider_find_adjacent_wall();
extern s32 spider_select_target();
extern s32 spider_set_height_aim_flags();

void spider_update(SpiderWork *arg0) {
    if (!(((SpiderGameStatus *)g_game_state)->status_flags & 0x20000000)) {
        if (arg0->damage_timer & 0x7F) {
            arg0->damage_timer--;
        }
        if (arg0->attack_cooldown != 0) {
            arg0->attack_cooldown--;
        }
        k_spider_main_state_tbl[arg0->routine_0](arg0, arg0->anim_data_ptr, arg0->parts_ptr);
        arg0->floor_idx = -arg0->pos_y / 1800;
        col_resolve_actor_all(arg0);
        col_check_actor_bg(arg0, 0x600);
        spider_update_blood_pool(arg0);
        spider_update_spark_fx(arg0);
    } else if (arg0->in_water_flag != 0) {
        s32 y = aot_get_water_height_at(arg0->pos_x, arg0->pos_z) + 0x46;
        if (y < arg0->ground_y) {
            arg0->pos_y = y;
        } else {
            arg0->pos_y = arg0->ground_y;
        }
    }
}

void spider_init(void *arg0, s32 arg1, s32 arg2) {
    s32 s0;
    u32 i;
    SpiderLegPart *p;
    SpiderAiState *s2;
    u32 flags;

    *(s32 *)((s8 *)arg0 + 4) = 0x01000000;
    *(s32 *)arg0 |= 0xC00000;
    s0 = actor_rand_u8() & 3;
    {
        s32 hp;
        SpiderClearSlot *q;
        if (((SpiderGameConfig *)g_game_state)->difficulty_flags & 0x20) {
            hp = k_spider_hp_easy_tbl[actor_rand_u8() & 0xF] + s0;
        } else {
            hp = k_spider_hp_normal_tbl[actor_rand_u8() & 0xF] + s0;
        }
        i = 0;
        q = (SpiderClearSlot *)arg0;
        *(s16 *)((s8 *)arg0 + 0x1F2) = hp;
        *(s8 *)((s8 *)arg0 + 0x1ED) = 6;
        *(s8 *)((s8 *)arg0 + 0x1EE) = 6;
        *(s8 *)((s8 *)arg0 + 0x1EF) = 6;
        *(s16 *)((s8 *)arg0 + 0x26C) = 0;
        *(s16 *)((s8 *)arg0 + 0x268) = 0;
        *(s16 *)((s8 *)arg0 + 0x264) = 0;
        do {
            q->clear_word = 0;
            i++;
            q = (SpiderClearSlot *)((u8 *)q + 4);
        } while (i < 0xCU);
    }
    *(s32 *)((s8 *)arg0 + 0x1E8) = 0x01000000;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    *(s8 *)((s8 *)arg0 + 0x25C) = 0;
    *(s8 *)((s8 *)arg0 + 0x25D) = 8;
    p = (SpiderLegPart *)(*(u8 **)((s8 *)arg0 + 0x234) + 0xBC0);
    p->col_size_x = 0x60;
    p->col_size_y = 0x60;
    p->col_size_z = 0x200;
    p->col_offset_x = 0;
    p->col_offset_y = 0;
    p->col_height = 0x138;
    shadow_alloc_slot((s8 *)arg0 + 0x208, 0, 0x03200320, 0, (s8 *)arg0 + 0x28);
    s2 = (SpiderAiState *)((u8 *)arg0 + 0x2B4);
    s2->leg_count = 8;
    *(s32 *)((s8 *)arg0 + 0x284) = 1;
    *(Copy32 *)((s8 *)arg0 + 0x120) = k_spider_surface_hitbox_tbl[0];
    *(s16 *)((s8 *)arg0 + 0x28A) = 0x320;
    if (em_util_find_active_by_type(arg0, (s8 *)arg0 + 0x2DC, 0x25, 1) == 0) {
        s2->buddy_actor = 0;
    }
    switch (*(u16 *)((s8 *)arg0 + 0x1AA) & 0xF) {
    case SPIDER_SPAWN_FLOOR:
        s2->surface_mode = 0;
        s2->target_rot_z = 0;
        *(s32 *)arg0 |= 0x0C000000;
        break;
    case SPIDER_SPAWN_CEILING_A:
    case SPIDER_SPAWN_CEILING_B:
        s2->surface_mode = 1;
        s2->target_rot_z = 0x800;
        *(s16 *)((s8 *)arg0 + 0x68) = 0x800;
        *(s16 *)((s8 *)arg0 + 0x134) = 0;
        *(s32 *)arg0 |= 0x10000000;
        s2->target_y = ((SpiderBaseWork *)arg0)->pos_y + 0x4E2;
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
        s2->target_rot_z = 0x800;
        s2->wall_dir = (s8)((*(u8 *)((s8 *)arg0 + 0x1AB) - 4) >> 1);
        *(s16 *)((s8 *)arg0 + 0x66) = (s16)(s2->wall_dir << 0xA);
        *(Copy32 *)((s8 *)arg0 + 0x120) = k_spider_surface_hitbox_tbl[2];
        sca_check_actor_collision((s8 *)arg0 + 0x28, 0x320, 1 << *(u8 *)((s8 *)arg0 + 0x1A2), 0x400);
        spider_find_adjacent_wall(arg0);
        flags = *(u16 *)((s8 *)arg0 + 0x1AA) & 0xF0;
        if (flags == 0) {
            s2->target_y = -0xF78;
        } else {
            s2->target_y = -((flags >> 4) * 0x708) + 0x4E2;
        }
        s2->wall_flag = 1;
        break;
    }
}

void spider_ai_dispatch(void *arg0, s32 arg1, s32 arg2) {
    u8 *p = (u8 *)arg0 + 0x2B4;

    spider_select_target();
    k_spider_surface_mode_tbl[*(u8 *)((u8 *)arg0 + 0x2BE)](arg0, arg1, arg2);
    spider_set_height_aim_flags(arg0);
    if (*(s16 *)((u8 *)arg0 + 0x2B4) != 0) {
        *(s16 *)((u8 *)arg0 + 0x2B4) -= 1;
    }
    if (p[0x1A] != 0) {
        p[0x1A] -= 1;
    }
    if (*(s16 *)(p + 4) != 0) {
        *(u16 *)(p + 6) += 1;
    } else {
        *(u16 *)(p + 6) = 0;
        p[0x1B] = *(u8 *)((u8 *)arg0 + 5);
        p[0x1C] = *(u8 *)((u8 *)arg0 + 6);
        p[0x1D] = *(u8 *)((u8 *)arg0 + 7);
    }
}

void spider_floor_dispatch(void *arg0) {
    ((SpiderFloorStateFn)(&k_spider_floor_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void spider_idle_anim_step(void *arg0, s32 arg1, s32 arg2) {
    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case SPIDER_IDLE_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x300;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) (((actor_rand_u8() & 0xFF) + 0xA) & 0x1F);
        
    case SPIDER_IDLE_WAIT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            if (actor_rand_u8() & 1) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01040000;
            }
        }
        return;
    }
}
