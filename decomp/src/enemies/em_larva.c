/* enemies/em_larva.c (25 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A60];
    u32 system_flags;
} LarvaMainGameState;
typedef struct {
    u8 pad[0x19AAC];
    s32 player_pos_y;
} LarvaWallGameState;
typedef struct {
    u8 pad[0x19A78];
    u16 status_flags;
} LarvaAiGameState;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;
typedef struct {
    u8 pad0[4];
    u8 spit_cooldown;
} LarvaCrawlSub;
typedef union {
    s32 words[12];
    struct {
        u8 pad0[2];
        s8 active_count;
        s8 recount_timer;
        s8 spit_cooldown;
        u8 pad5[5];
        u8 spawn_limit;
        u8 padB;
        s8 wall_mode;
    } fields;
} LarvaInitSub;
typedef struct {
    u32 flags;
    s32 routine_state;
    u8 pad08[8];
    s32 mtx_words[6];
    s32 pos_x;
    s32 pos_y;
    u8 pad30[4];
    u16 rot_save_x;
    u8 pad36[2];
    u16 rot_save_z;
    u8 pad3A[0x2A];
    s16 rot_x;
    s16 rot_y;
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
    u16 spawn_type;
    u8 pad1AC[0x34];
    u16 vel_x;
    s16 vel_y;
    u16 vel_z;
    u8 pad1E6[2];
    s32 anim_state;
    u8 pad1EC[1];
    s8 hit_zone_a;
    s8 hit_zone_b;
    s8 hit_zone_c;
    u8 pad1F0[2];
    s16 hp;
    u8 pad1F4[0x14];
    u8 shadow_slot[0x48];
    s32 *target_actor;
    u8 pad254[8];
    s8 col_flag_a;
    s8 col_flag_b;
    u8 pad25E[6];
    s16 dmg_timer_a;
    u8 pad266[2];
    s16 dmg_timer_b;
    u8 pad26A[2];
    s16 dmg_flags;
    u8 pad26E[0x16];
    s32 col_layer;
    u8 pad288[2];
    s16 col_radius;
    u8 pad28C[0x28];
    LarvaInitSub sub;
} LarvaInitActor;
typedef struct {
    u8 pad0[0x4E];
    s16 world_x;
    u8 pad50[2];
    s16 world_y;
    u8 pad54[2];
    s16 world_z;
    u8 pad58[0x120];
} LarvaSplatterPart;
typedef struct {
    u8 pad0[0x2A];
    s16 pos_x;
    u8 pad2C[6];
    s16 pos_z;
    u8 pad34[0x200];
    LarvaSplatterPart *parts;
} LarvaSplatterActor;
typedef struct {
    u8 pad0[6];
    union {
        u16 pair;
        struct {
            u8 sub;
            u8 step;
        } bytes;
    } sub_state;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[4];
    s32 pos_z;
    u8 pad34[0x32];
    s16 yaw;
    u8 pad68[0x178];
    s16 vel_x;
    u8 pad1E2[0x12];
    s16 path_timer;
    u8 pad1F6[0x10];
    s8 turn_timer;
    u8 pad207[0x59];
    s16 dest_x;
    s16 dest_z;
    u8 pad264[0x28];
    u32 dist_to_player;
    u8 pad290[0x24];
    LarvaCrawlSub sub;
} LarvaCrawlActor;
typedef struct {
    u8 pad0[0x19A78];
    u16 status_flags;
    u8 pad19A7A[0x2E];
    s32 player_x;
    u8 pad19AAC[4];
    s32 player_z;
} LarvaCrawlGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad0[5];
    s8 spawn_count;
    u16 target_x;
    u16 target_z;
} LarvaSpawnerWaitSub;
typedef struct {
    u8 pad0[4];
    u8 routine_0;
    u8 pad05[0x19F];
    s32 anim_data_ptr;
    u8 pad1A8[0x70];
    s32 anim_work_ptr;
    u8 pad21C[0x53];
    u8 invuln_timer;
} LarvaMainActor;
typedef struct {
    u8 pad0[1];
    u8 ai_timer;
    u8 active_count;
    u8 recount_timer;
    u8 spit_cooldown;
    u8 pad5[5];
    u8 spawn_limit;
} LarvaAiSub;
typedef struct {
    u8 pad0[5];
    u8 routine_1;
    union {
        s16 pair;
        struct {
            u8 sub;
            u8 step;
        } bytes;
    } sub_state;
    u8 pad08[0x2AC];
    LarvaAiSub sub;
} LarvaAiActor;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0x140];
} LarvaSpitPart;
typedef struct {
    u8 pad0[6];
    union {
        s16 pair;
        struct {
            u8 sub;
            u8 step;
        } bytes;
    } sub_state;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x180];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 flags;
            u8 mode;
        } bytes;
    } anim_state;
    u8 pad1EC[8];
    u16 spit_timer;
    u8 pad1F6[0x3E];
    LarvaSpitPart *parts;
} LarvaSpitActor;
typedef struct {
    u8 pad0[5];
    s8 routine_1;
    union {
        u16 pair;
        struct {
            u8 sub;
            u8 step;
        } bytes;
    } sub_state;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x38];
    s16 rot_z;
    u8 pad6A[0x140];
    u16 spawn_type;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[0x78];
    s16 floor_y;
    u8 pad260[0xF];
    u8 invuln_timer;
} LarvaDropActor;
typedef struct {
    s32 flags;
    u8 pad04[0x24];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x176];
    s16 spawn_type;
    u8 pad1AC[0x108];
    LarvaAiSub sub;
} LarvaChildActor;
typedef struct {
    u8 pad0[4];
    s8 routine_0;
    s8 routine_1;
    s8 routine_2;
    s8 routine_3;
    u8 pad08[0x267];
    u8 invuln_timer;
} LarvaTargetActor;
typedef struct {
    u8 pad0[4];
    union {
        u32 routine_state;
        struct {
            u8 main;
            u8 sub;
            s16 sub_pair;
        } pair_view;
        struct {
            u8 main;
            u8 sub;
            u8 sub_state;
            u8 step;
        } bytes;
    } state;
    u8 pad8[0x22];
    u16 pos_x_lo;
    u8 pad2C[6];
    u16 pos_z_lo;
    u8 pad34[0x1BE];
    s16 hp;
    s16 wait_timer;
    u8 pad1F6[0x7A];
    s16 trigger_flag;
    u8 pad272[0x42];
    LarvaSpawnerWaitSub sub;
} LarvaSpawnerWaitActor;
typedef struct {
    u8 pad0[5];
    u8 spawn_count;
    s16 target_x;
    s16 target_z;
} LarvaSpawnerEmitSub;
typedef struct {
    u8 pad0[0x1E0];
    u16 init_x;
    u16 pad1E2;
    u16 init_z;
} LarvaSpawnedChild;
typedef struct {
    u8 pad0[6];
    u8 sub_state;
    u8 emit_step;
    u8 pad8[0x1EC];
    s16 emit_timer;
    u8 pad1F6[0xBE];
    LarvaSpawnerEmitSub sub;
} LarvaSpawnerEmitActor;
typedef struct {
    u8 pad0[6];
    s16 turn_rate;
} LarvaPatrolSub;
typedef struct {
    u8 pad0[6];
    u8 sub_state;
    u8 pad7[0x27];
    s16 pos_y_lo;
    u8 pad30[0x36];
    u16 yaw;
    u8 pad68[0xCC];
    s16 col_y_min;
    u8 pad136[4];
    s16 col_y_max;
    u8 pad13C[0xA4];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[0xE];
    s16 patrol_timer;
    u8 pad1F6[0xBE];
    LarvaPatrolSub sub;
} LarvaPatrolActor;
typedef struct {
    u8 pad0[0x19C2A];
    u16 player_state_code;
} LarvaPatrolGameState;
typedef struct {
    u32 flags;
    u8 pad4[0x120];
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[6];
    s32 blood_timer;
    s32 blood_color;
    u8 pad138[0x40];
} LarvaSquashPart;
typedef struct {
    u8 pad0[4];
    u16 radius_x;
    u16 radius_z;
} LarvaSquashShadow;
typedef struct {
    u8 pad0[4];
    union {
        s32 routine_state;
        struct {
            u8 main;
            u8 sub_mode;
            u8 sub_state;
            u8 step;
        } bytes;
    } state;
    u8 pad8[0x1E0];
    s32 anim_state;
    u8 pad1EC[8];
    s16 squash_scale;
    u8 pad1F6[0x12];
    LarvaSquashShadow *shadow_slot;
    u8 pad20C[0x28];
    LarvaSquashPart *parts;
    u8 pad238[0x88];
    u8 wall_mode;
} LarvaSquashActor;
typedef struct {
    u8 pad0[0x19A60];
    s32 system_flags;
    u8 pad19A64[0x14];
    u16 status_flags;
} LarvaFadeGameState;
typedef struct {
    u8 pad0[0x124];
    s16 scale_x;
    s16 scale_y;
    s16 scale_z;
    u8 pad12A[0x4E];
} LarvaFadePart;
typedef struct {
    u8 pad0[4];
    s16 radius_x;
    s16 radius_z;
    u8 pad8[6];
    s8 active;
} LarvaFadeShadow;
typedef struct {
    u8 pad0[5];
    u8 sub_mode;
    u8 sub_state;
    u8 pad7[0x1ED];
    s16 fade_timer;
    u8 pad1F6[0x12];
    LarvaFadeShadow *shadow_slot;
    u8 pad20C[0x28];
    LarvaFadePart *parts;
    u8 pad238[0x80];
    u8 spit_cooldown;
} LarvaFadeActor;
typedef struct {
    u8 pad0[0x2A];
    s16 x;
    u8 pad1[6];
    s16 z;
} PosWork;
typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
} Ovl36Tbl;
typedef struct {
    u8 pad[0x19D3C];
    LarvaTargetActor *partner_actor;
} LarvaTargetGameState;

typedef s32 (*LarvaSpawnerStateFn)();

extern void (*k_larva_main_state_tbl[])();
extern u8 k_larva_init_substate_tbl[];
extern u8 k_larva_spawn_limit_tbl[];
extern void (*k_larva_ai_state_tbl[])();
extern s32 g_room_flags;
extern LarvaSpawnerStateFn k_larva_spawner_ceil_tbl[];
extern u8 k_larva_emit_delay_tbl[];
extern LarvaSpawnerStateFn k_larva_spawner_trig_tbl[];
extern u8 k_larva_squash_fx_id_tbl[];
extern u8 k_larva_corpse_fade_delay_tbl[];
extern s32 k_gte_identity_mtx;
extern Ovl36Tbl k_larva_splatter_esp_tbl[];
extern u8 g_game_state[];
extern u8 g_player_actor[];

extern u32 actor_rand_u8(void);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

extern void col_resolve_actor_all();
extern void col_check_actor_bg();
extern s32 shadow_alloc_slot();
extern s32 em_util_find_active_by_type();
extern s32 bitflag_test();
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void blk_path_update_enemy_route(void *, void *, s32, s32);
extern s32 esp_spawn_with_rot();
extern f32 sndmgr_queue_actor_sfx();
extern s32 actor_apply_local_vel_yz();
extern void shadow_set_slot_color(void *, u32);
extern void actor_set_defeated_flag(void *);
extern void em_mgr_free_enemy(void *);
extern s32 actor_atan2_xz();
extern void esp_spawn_basic();
extern s32 em_mgr_spawn_enemy();
void larva_init_wall_pose(LarvaInitActor *actor, s32 rot_x, s32 rot_y, s32 rot_z);
void larva_crawl_chase(LarvaCrawlActor *actor, s32 anim_tbl, s32 anim_data);
void larva_spit_acid(LarvaSpitActor *actor, s32 anim_tbl, s32 anim_data);
void larva_count_active(LarvaAiActor *actor);
void larva_spawn_splatter_fx(void *actor_ptr, u8 part_idx, u8 fx_idx);
void *larva_spawn_child(LarvaChildActor *spawner, s16 spawn_type, s32 pos_x, s32 pos_z);

void larva_main(LarvaMainActor *actor) {
    u8 invuln_timer;

    if (!(((LarvaMainGameState *)g_game_state)->system_flags & 0x20000000)) {
        invuln_timer = actor->invuln_timer;
        if (invuln_timer & 0x7F) {
            actor->invuln_timer = (u8) (invuln_timer - 1);
        }
        k_larva_main_state_tbl[actor->routine_0](actor, actor->anim_data_ptr, actor->anim_work_ptr);
        col_resolve_actor_all(actor);
        col_check_actor_bg(actor, 0x400);
    }
}

void larva_init(LarvaInitActor *actor, s32 anim_tbl, s32 anim_data) {
    u32 i;
    LarvaInitSub *p;

    p = &actor->sub;
    actor->routine_state = (k_larva_init_substate_tbl[actor->spawn_type & 0xF] << 16) + 0x01000000;
    actor->dmg_flags = 0;
    actor->dmg_timer_b = 0;
    actor->dmg_timer_a = 0;
    for (i = 0; i < 12; i++) {
        actor->sub.words[i] = 0;
    }
    actor->hp = 1;
    actor->hit_zone_a = 0xD;
    actor->hit_zone_b = 0xD;
    actor->hit_zone_c = 0xD;
    actor->flags |= 0x04400002;
    shadow_alloc_slot(actor->shadow_slot, 0, 0xC801F4, 0, &actor->pos_x);
    actor->target_actor = (s32 *)g_player_actor;
    actor->col_layer = 1;
    actor->col_y_min = -0xC8;
    actor->col_rad_a = 0x64;
    actor->col_rad_b = 0x64;
    actor->col_y_max = 0xC8;
    actor->col_w = 0xC8;
    actor->col_d = 0xC8;
    actor->col_radius = 0xC8;
    actor->col_flag_a = 1;
    actor->col_flag_b = 0;
    actor->col_off_x = 0;
    actor->col_off_z = 0;
    actor->floor_id = 0;
    p->fields.active_count = 0;
    p->fields.recount_timer = 0xF;
    p->fields.spit_cooldown = 0;
    actor->anim_state = (actor_rand_u8() & 0xF) << 16;
    skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, 0x80);
    {
        u32 flags = actor->flags | 0x400000;
        s32 sw_id;
        if (((u32)actor << 1) & 1U) {
            s32 t0 = actor->mtx_words[0];
            s32 t1 = actor->mtx_words[1];
            s32 t2 = actor->mtx_words[2];
            s32 t3 = actor->mtx_words[3];
            s32 t4 = actor->mtx_words[4];
            s32 t5 = actor->mtx_words[5];
            s32 t6 = actor->pos_x;
            flags = t6;
            actor->pos_y = t0 + t1 + t2 + t3 + t4 + t5;
        }
        sw_id = actor->spawn_type;
        actor->flags = flags;
        {
        enum LarvaSpawnType {
            LARVA_SPAWN_WALL_POS_Z      = 0x2003,
            LARVA_SPAWN_WALL_POS_X      = 0x2004,
            LARVA_SPAWN_WALL_NEG_Z      = 0x2005,
            LARVA_SPAWN_WALL_NEG_X      = 0x2006,
            LARVA_SPAWN_WALL_FLAGGED    = 0x2008,
            LARVA_SPAWN_CEILING_DROP    = 0x6001,
            LARVA_SPAWN_CEILING_SPAWNER = 0x6002
        };
        switch (sw_id) {
    case LARVA_SPAWN_CEILING_DROP:
        {
            u16 a = actor->vel_x;
            u16 b = actor->vel_z;
            actor->flags = flags | 0x400;
            actor->rot_z = 0;
            actor->rot_x = 0;
            actor->rot_save_x = a;
            actor->rot_save_z = b;
            if (((u32)actor << 2) & 1U) actor->rot_save_z = b;
        }
        goto set_y;
    case LARVA_SPAWN_CEILING_SPAWNER:
        actor->flags = flags | 0x80400;
        p->fields.spawn_limit = k_larva_spawn_limit_tbl[em_util_find_active_by_type(actor, 0, 0x3A, 0)];
        break;
    case LARVA_SPAWN_WALL_POS_Z:
        larva_init_wall_pose(actor, (actor_rand_u8() & 0xFF) * 0x10, 0, 0x400);
        break;
    case LARVA_SPAWN_WALL_POS_X:
        larva_init_wall_pose(actor, 0x400, ((actor_rand_u8() & 0xFF) * 0x10) + 0x400, 0);
        break;
    case LARVA_SPAWN_WALL_NEG_Z:
        larva_init_wall_pose(actor, (actor_rand_u8() & 0xFF) * 0x10, 0, -0x400);
        break;
    case LARVA_SPAWN_WALL_NEG_X:
        larva_init_wall_pose(actor, -0x400, ((actor_rand_u8() & 0xFF) * 0x10) + 0x400, 0);
        break;
    case LARVA_SPAWN_WALL_FLAGGED:
        actor->sub.fields.wall_mode = 1;
    default:
    set_y:
        actor->rot_y = (actor_rand_u8() & 0xFF) * 0x10;
        break;
    }
        }
    }
    actor->vel_x = 0;
    actor->vel_y = 0;
    actor->vel_z = 0;
}

void larva_init_wall_pose(LarvaInitActor *actor, s32 rot_x, s32 rot_y, s32 rot_z) {
    actor->col_radius = 0x190;
    actor->flags |= 0x0800040C;
    actor->rot_x = (s16) rot_x;
    actor->rot_y = (s16) rot_y;
    actor->rot_z = (s16) rot_z;
    actor->col_y_min = 0;
    actor->sub.fields.wall_mode = 1;
    if ((((LarvaWallGameState *)g_game_state)->player_pos_y - 0xE10) < actor->pos_y) {
        actor->flags |= 0x04000000;
    }
}

void larva_ai_dispatch(LarvaAiActor *actor, s32 anim_tbl, s32 anim_data) {
    LarvaAiSub *p;

    p = &actor->sub;
    if (p->spit_cooldown != 0) {
        p->spit_cooldown--;
        if (p->spit_cooldown == 0) {
            ((LarvaAiGameState *)g_game_state)->status_flags &= 0xFFEF;
        }
    }
    if (p->ai_timer != 0) {
        p->ai_timer--;
    }
    k_larva_ai_state_tbl[actor->routine_1](actor, anim_tbl, anim_data);
}

void larva_crawl_or_spit(LarvaAiActor *actor, s32 anim_tbl, s32 anim_data) {
    if (bitflag_test(&g_room_flags, 0x1F) == 0) {
        if (actor->sub_state.bytes.sub == 0) {
            larva_crawl_chase((LarvaCrawlActor *)actor, anim_tbl, anim_data);
            return;
        }
        larva_spit_acid((LarvaSpitActor *)actor, anim_tbl, anim_data);
    }
}

enum LarvaCrawlStep {
    LARVA_CRAWL_INIT        = 0,
    LARVA_CRAWL_DIRECT_TURN = 1,
    LARVA_CRAWL_PATH_FOLLOW = 2
};

void larva_crawl_chase(LarvaCrawlActor *actor, s32 anim_tbl, s32 anim_data) {
    VECTOR pos;
    LarvaCrawlSub *s2 = &actor->sub;
    s16 turn;

    pos.vx = ((LarvaCrawlActor *)g_player_actor)->pos_x;
    pos.vz = ((LarvaCrawlActor *)g_player_actor)->pos_z;
    switch (actor->sub_state.bytes.step) {
    case LARVA_CRAWL_INIT:
        actor->sub_state.bytes.step = 1;
        actor->vel_x = 2;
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
        if (--actor->path_timer == 0) {
            actor->sub_state.bytes.step = 1;
        }
        break;
    }
    actor->turn_timer--;
    actor->yaw += (s2->spit_cooldown == 0) ? turn : -turn;
    actor_apply_local_vel_xz(actor, 0);
    if (actor->sub.spit_cooldown == 0) {
        if (!(((LarvaCrawlGameState *)g_game_state)->status_flags & 0x10)) {
            if (actor_calc_turn_step_xz(actor, ((LarvaCrawlGameState *)g_game_state)->player_x, ((LarvaCrawlGameState *)g_game_state)->player_z, 0x100) == 0 && actor->dist_to_player < 1800) {
                if ((0x27E4 >> (actor_rand_u8() & 0xF)) & 1) {
                    ((LarvaCrawlGameState *)g_game_state)->status_flags |= 0x10;
                    s2->spit_cooldown = 90;
                    actor->sub_state.pair = 0x100;
                }
            }
        }
    }
    skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, 0x80);
}

enum LarvaSpitStep {
    LARVA_SPIT_WINDUP_INIT     = 0,
    LARVA_SPIT_WINDUP_WAIT     = 1,
    LARVA_SPIT_EMIT_PROJECTILE = 2,
    LARVA_SPIT_RECOVER         = 3
};

void larva_spit_acid(LarvaSpitActor *actor, s32 anim_tbl, s32 anim_data) {
    SVECTOR sv1;
    SVECTOR sv2;
    u16 rem_timer;
    u8 step;
    LarvaSpitPart *p;

    step = actor->sub_state.bytes.step;
    switch (step) {
    case LARVA_SPIT_WINDUP_INIT:
        actor->anim_state.word = 0x01003F00;
        actor->sub_state.bytes.step = 1U;
        actor->spit_timer = 0x1EU;

    case LARVA_SPIT_WINDUP_WAIT:
        skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, 0x40);
        rem_timer = actor->spit_timer - 1;
        actor->spit_timer = rem_timer;
        if ((rem_timer << 0x10) == 0) {
            actor->sub_state.bytes.step = 2U;
            return;
        }
        return;
    case LARVA_SPIT_EMIT_PROJECTILE:
        p = actor->parts;
        actor->sub_state.bytes.step = 3U;
        sv1.vx = 0;
        sv1.vy = 0;
        sv1.vz = 0;
        sv2.vx = 0;
        sv2.vy = 0;
        sv2.vz = 0;
        esp_spawn_with_rot(0x2B001000, actor->rot_y, p[2].world_mtx, &sv1, &sv2);
        actor->anim_state.word = 0x3F00;
        sndmgr_queue_actor_sfx(0, actor);

    case LARVA_SPIT_RECOVER:
        skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, 0x40);
        if (actor->anim_state.bytes.flags == 0) {
            actor->sub_state.pair = 0;
        }
        break;
    }
}

void larva_drop_from_ceiling(LarvaDropActor *actor, s32 anim_tbl, s32 anim_data) {
    s16 floor_y;

    if (bitflag_test(&g_room_flags, 0x1F) == 0) {
        if (actor->sub_state.bytes.sub == 0) {
            actor->sub_state.bytes.sub = 1U;
            actor->vel_y = 0x28;
            actor->rot_z = 0x200;
            actor->vel_z = 0;
            actor->vel_x = 0;
            actor->invuln_timer = (u8) (actor->invuln_timer | 0x80);
            actor->spawn_type = (u16) (actor->spawn_type & 0xBFFF);
        }
        if (actor->vel_y < 0x258) {
            actor->vel_y = (s16) ((u16) actor->vel_y + 0x28);
        }
        actor_apply_local_vel_yz(actor, 0, -actor->rot_z);
        floor_y = actor->floor_y;
        if (actor->pos_y >= floor_y) {
            actor->pos_y = (s32) floor_y;
            actor->rot_z = 0;
            actor->routine_1 = 0;
            actor->sub_state.pair = 0;
            actor->invuln_timer = (u8) (actor->invuln_timer & 0x7F);
            sndmgr_queue_actor_sfx(1, actor);
        }
        skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, 0x80);
    }
}

void larva_spawner_ceiling(LarvaAiActor *actor) {
    k_larva_spawner_ceil_tbl[actor->sub_state.bytes.sub]();
    larva_count_active(actor);
}

void larva_spawner_wait_player(LarvaSpawnerWaitActor *actor) {
    LarvaSpawnerWaitActor *pl = (LarvaSpawnerWaitActor *)g_player_actor;
    LarvaSpawnerWaitSub *sub = &actor->sub;
    u32 st;

    if (actor->state.bytes.step == 0) {
        actor->state.bytes.step = 1;
        actor->wait_timer = 300 - (actor_rand_u8() & 0x1F);
    }
    if (actor->trigger_flag != 0) {
        st = pl->state.routine_state & 0xFFFF0000;
        if (st == 0x01010000 || st == 0x01030000) {
            actor->wait_timer -= 10;
        } else if (st == 0x01020000) {
            actor->wait_timer -= 15;
        }
        if (--actor->wait_timer <= 0 || pl->hp < 0) {
            if ((0x5335 >> (actor_rand_u8() & 0xF)) & 1) {
                sub->spawn_count = ((0x990 >> (actor_rand_u8() & 0xF)) & 1) ? 5 : 2;
                sub->target_x = pl->pos_x_lo;
                sub->target_z = pl->pos_z_lo;
                actor->state.pair_view.sub_pair = 0x100;
            }
            actor->wait_timer = 0;
        }
    }
}

void larva_spawner_emit(LarvaSpawnerEmitActor *actor) {
    LarvaSpawnerEmitSub *sub = &actor->sub;

    if (actor->emit_step == 0) {
        while (--sub->spawn_count != 0xFF) {
            s32 x = sub->target_x + (((actor_rand_u8() & 0xF) - 7) * 0x10);
            s32 z = sub->target_z + (((actor_rand_u8() & 0xF) - 7) * 0x10);
            LarvaSpawnedChild *o = larva_spawn_child((LarvaChildActor *)actor, 0x6001, x, z);
            if (o == NULL) {
                break;
            }
            o->init_x = sub->target_x;
            o->init_z = sub->target_z;
            if ((actor->emit_timer = k_larva_emit_delay_tbl[actor_rand_u8() & 7]) != 0) {
                actor->emit_step = 1;
                return;
            }
        }
        actor->emit_step = 0;
        actor->sub_state++;
        return;
    }
    if (--actor->emit_timer == 0) {
        actor->emit_step = 0;
    }
}

void larva_spawner_reset(LarvaAiActor *actor) {
    actor->sub_state.pair = 0;
}

void larva_count_active(LarvaAiActor *actor) {
    LarvaAiSub *sub;

    sub = &actor->sub;
    if (sub->recount_timer == 0) {
        sub->active_count = em_util_find_active_by_type(actor, 0, 0x3B, 0);
        sub->recount_timer = 0xF;
    } else {
        sub->recount_timer--;
    }
}

void larva_idle_wriggle(void *actor, s32 anim_tbl, s32 anim_data) {
    skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, 0x80);
}

void larva_circle_patrol(LarvaPatrolActor *actor, s32 anim_tbl, s32 anim_data) {
    LarvaPatrolSub *s1 = &actor->sub;

    if (actor->sub_state == 0) {
        actor->sub_state = 1;
        actor->vel_x = 2;
        actor->vel_z = 0;
        actor->vel_y = 0;
        s1->turn_rate = (actor_rand_u8() & 1) ? 2 : -2;
        actor->patrol_timer = 0x1000;
    }
    actor->yaw += s1->turn_rate;
    actor_apply_local_vel_xz(actor, 0);
    skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, 0x80);
    actor->patrol_timer -= 2;
    if (actor->patrol_timer < 0) {
        s1->turn_rate *= -1;
        actor->patrol_timer = 0x1000;
    }
    if (((LarvaPatrolGameState *)g_game_state)->player_state_code == 0x11) {
        actor->col_y_min = actor->pos_y_lo;
        actor->col_y_max = -actor->pos_y_lo;
    } else {
        actor->col_y_min = -200;
        actor->col_y_max = 200;
    }
}

void larva_spawner_trigger(LarvaAiActor *actor) {
    k_larva_spawner_trig_tbl[actor->sub_state.bytes.sub]();
    larva_count_active(actor);
}

void larva_spawner_check_event(LarvaSpawnerWaitActor *actor) {
    LarvaSpawnerWaitSub *sub;

    sub = &actor->sub;
    if (actor->trigger_flag != 0) {
        actor->trigger_flag = 0;
        sub->spawn_count = 5;
        sub->target_x = actor->pos_x_lo;
        sub->target_z = actor->pos_z_lo;
        actor->state.pair_view.sub_pair = 0x100;
    }
}

void larva_spawner_trigger_reset(LarvaAiActor *actor) {
    actor->sub_state.pair = 0;
}

void larva_damage_noop(void) {

}

void larva_death_squash(LarvaSquashActor *actor, s32 anim_tbl, s32 anim_data) {
    LarvaSquashShadow *p208 = actor->shadow_slot;
    u32 i;
    LarvaSquashPart *p;

    if (actor->state.bytes.sub_state == 0) {
        actor->state.bytes.sub_state = 1;
        actor->anim_state = 0;
        skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, 0x80);
        larva_spawn_splatter_fx(actor, 0, k_larva_squash_fx_id_tbl[actor->state.bytes.sub_mode - 1]);
        shadow_set_slot_color(p208, 0xAF4FAF00);
        if (actor->wall_mode != 0) {
            actor_set_defeated_flag(actor);
        }
        actor->squash_scale = 0x1000;
        for (i = 0; i < 3; i++) {
            p = &actor->parts[i];
            p->scale_x = 0x1000;
            p->scale_y = 0x1000;
            p->scale_z = 0x1000;
            p->blood_timer = 0x400000;
            p->blood_color = 0x10101000;
            p->flags |= 0x480;
        }
    } else {
        for (i = 0; i < 3; i++) {
            p = &actor->parts[i];
            p->scale_y = actor->squash_scale;
        }
        actor->squash_scale -= 0x200;
        p208->radius_z += 0x20;
        p208->radius_x += 0x10;
        if (actor->squash_scale < 0x100) {
            actor->squash_scale = 0x1000;
            actor->state.routine_state = (actor->state.bytes.sub_mode << 16) + 0x07000000;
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

void larva_corpse_fade(LarvaFadeActor *actor) {
    LarvaFadeShadow *p208 = actor->shadow_slot;
    u32 i;

    switch (actor->sub_state) {
    case LARVA_FADE_INIT:
        actor->sub_state = 1;
        actor->fade_timer = k_larva_corpse_fade_delay_tbl[actor->sub_mode - 1];
    case LARVA_FADE_WAIT_DELAY:
        if (((LarvaFadeGameState *)g_game_state)->system_flags >= 0) {
            if (--actor->fade_timer == 0) {
                actor->sub_state = 2;
                actor->fade_timer = 0x1000;
            }
        }
        break;
    case LARVA_FADE_SHRINK_FREE:
        if (((LarvaFadeGameState *)g_game_state)->system_flags >= 0) {
            for (i = 0; i < 3; i++) {
                LarvaFadePart *p = &actor->parts[i];
                s16 v = actor->fade_timer;
                p->scale_z = v;
                p->scale_x = v;
            }
            actor->fade_timer -= 0x80;
            if (actor->fade_timer < 0) {
                actor->fade_timer = 0;
            }
            if (p208->radius_z != 0) {
                p208->radius_z -= 4;
                if (p208->radius_z <= 0) {
                    p208->radius_z = 0;
                }
            }
            if (p208->radius_x != 0) {
                p208->radius_x -= 12;
                if (p208->radius_x <= 0) {
                    if (actor->spit_cooldown != 0) {
                        ((LarvaFadeGameState *)g_game_state)->status_flags &= 0xFFEF;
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
    LarvaSplatterActor *actor = (LarvaSplatterActor *)actor_ptr;
    SVECTOR sv;
    Ovl36Tbl *tbl;
    s16 ang;
    LarvaSplatterPart *p;
    u32 id;

    tbl = &k_larva_splatter_esp_tbl[fx_idx];
    ang = actor_atan2_xz(actor->pos_x, actor->pos_z, ((PosWork *)g_player_actor)->x, ((PosWork *)g_player_actor)->z);
    p = &actor->parts[part_idx];
    id = (tbl->b0 & 0x7F) << 24;
    sv.vx = p->world_x;
    sv.vy = p->world_y;
    sv.vz = p->world_z;
    id |= (tbl->b1 + tbl->h2) << 16;
    id |= tbl->h4;
    esp_spawn_basic(id, ang, &k_gte_identity_mtx, &sv);
}

void larva_set_target_damage(s32 is_partner, s32 dmg_sub) {
    LarvaTargetActor *target;

    if (is_partner != 0) {
        target = ((LarvaTargetGameState *)g_game_state)->partner_actor;
    } else {
        target = (LarvaTargetActor *)g_player_actor;
    }
    target->routine_0 = 2;
    target->routine_1 = (s8) dmg_sub;
    target->routine_2 = 0;
    target->routine_3 = 0;
    target->invuln_timer |= 0x80;
}

void *larva_spawn_child(LarvaChildActor *spawner, s16 spawn_type, s32 pos_x, s32 pos_z) {
    LarvaAiSub *sub;
    LarvaChildActor *child;

    sub = &spawner->sub;
    if (sub->active_count < sub->spawn_limit) {
        child = (LarvaChildActor *)em_mgr_spawn_enemy(0x3B);
        if (child != NULL) {
            if (spawner->flags & 0x2000) {
                child->flags |= 0x2000;
            }
            child->spawn_type = spawn_type;
            child->pos_x = pos_x;
            {
                s32 t2c = spawner->pos_y;
                child->pos_z = pos_z;
                child->pos_y = t2c;
            }
            sub->active_count = (u8) (sub->active_count + 1);
            return child;
        }
        return NULL;
    }
    return NULL;
}
