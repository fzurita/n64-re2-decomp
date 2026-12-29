/* enemies/em_larva.c (25 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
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
#define LARVA_SUBSTATE_ENTER_ACTION 0x100
#define LARVA_ANIM_SPIT_WINDUP      0x01003F00
#define LARVA_SPIT_WINDUP_FRAMES    0x1EU
#define LARVA_ANIM_STEP_SPIT        0x40
#define LARVA_ESP_ACID_SPIT         0x2B001000
#define LARVA_ANIM_SPIT_RECOVER     0x3F00
#define LARVA_DROP_GRAVITY          0x28
#define LARVA_SPAWN_TYPE_CLEAR_14   0xBFFF
#define LARVA_DROP_MAX_VEL_Y        0x258
#define LARVA_PL_RTN_HI_MASK        0xFFFF0000
#define LARVA_PL_RTN_MOVE_3         0x01030000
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
#define LARVA_RTN_CORPSE_FADE_BASE  0x07000000
#define LARVA_BE_FLAG_CHILD_COPY    0x2000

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
    F5_PTR_CELL(s32) target_actor;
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
    F5_PTR_CELL(LarvaSplatterPart) parts;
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
    F5_PTR_CELL(LarvaSpitPart) parts;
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
    F5_PTR_CELL(LarvaSquashShadow) shadow_slot;
    u8 pad20C[0x28];
    F5_PTR_CELL(LarvaSquashPart) parts;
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
    F5_PTR_CELL(LarvaFadeShadow) shadow_slot;
    u8 pad20C[0x28];
    F5_PTR_CELL(LarvaFadePart) parts;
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
    F5_PTR_CELL(LarvaTargetActor) partner_actor;
} LarvaTargetGameState;

typedef s32 (*LarvaSpawnerStateFn)();

typedef void (*k_larva_main_state_tbl_PcFn)();
extern F5_FPTR_CELL(k_larva_main_state_tbl_PcFn) k_larva_main_state_tbl[];
extern u8 k_larva_init_substate_tbl[];
extern u8 k_larva_spawn_limit_tbl[];
typedef void (*k_larva_ai_state_tbl_PcFn)();
extern F5_FPTR_CELL(k_larva_ai_state_tbl_PcFn) k_larva_ai_state_tbl[];
extern s32 g_room_flags;
extern F5_FPTR_CELL(LarvaSpawnerStateFn) k_larva_spawner_ceil_tbl[];
extern u8 k_larva_emit_delay_tbl[];
extern F5_FPTR_CELL(LarvaSpawnerStateFn) k_larva_spawner_trig_tbl[];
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
void larva_init_wall_pose(LarvaInitActor *actor, s32 rot_x, s32 rot_y, s32 rot_z);
void larva_crawl_chase(LarvaCrawlActor *actor, s32 anim_tbl, s32 anim_data);
void larva_spit_acid(LarvaSpitActor *actor, s32 anim_tbl, s32 anim_data);
void larva_count_active(LarvaAiActor *actor);
void larva_spawn_splatter_fx(void *actor_ptr, u8 part_idx, u8 fx_idx);
void *larva_spawn_child(LarvaChildActor *spawner, s16 spawn_type, s32 pos_x, s32 pos_z);

void larva_main(LarvaMainActor *actor) {
    u8 invuln_timer;

    if (!(((LarvaMainGameState *)g_game_state)->system_flags & LARVA_SYS_FLAG_FREEZE)) {
        invuln_timer = actor->invuln_timer;
        if (invuln_timer & BIT_MASK_7) {
            actor->invuln_timer = (u8) (invuln_timer - 1);
        }
        F5_FPTR_GET(k_larva_main_state_tbl[actor->routine_0], k_larva_main_state_tbl_PcFn)(actor, actor->anim_data_ptr, actor->anim_work_ptr);
        col_resolve_actor_all(actor);
        col_check_actor_bg(actor, LARVA_BG_COL_RADIUS);
    }
}

void larva_init(LarvaInitActor *actor, s32 anim_tbl, s32 anim_data) {
    u32 i;
    LarvaInitSub *p;

    p = &actor->sub;
    actor->routine_state = (k_larva_init_substate_tbl[actor->spawn_type & BIT_MASK_4] << 16) + RE2_RTN_MOVE_0;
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
    shadow_alloc_slot(actor->shadow_slot, 0, LARVA_SHADOW_SIZE_PACKED, 0, &actor->pos_x);
    F5_PTR_SET(actor->target_actor, s32, (s32 *)g_player_actor);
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
    p->fields.active_count = 0;
    p->fields.recount_timer = LARVA_RECOUNT_INTERVAL;
    p->fields.spit_cooldown = 0;
    actor->anim_state = (actor_rand_u8() & BIT_MASK_4) << 16;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), LARVA_ANIM_STEP_NORMAL);
    {
        u32 flags = actor->flags | LARVA_BE_FLAG_SPAWN_BASE;
        s32 sw_id;
        if ((F5_PTR_ADDR(actor) << 1) & 1U) {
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
        switch (sw_id) {
    case LARVA_SPAWN_CEILING_DROP:
        {
            u16 a = actor->vel_x;
            u16 b = actor->vel_z;
            actor->flags = flags | LARVA_BE_FLAG_CEILING;
            actor->rot_z = 0;
            actor->rot_x = 0;
            actor->rot_save_x = a;
            actor->rot_save_z = b;
            if ((F5_PTR_ADDR(actor) << 2) & 1U) actor->rot_save_z = b;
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
        actor->sub.fields.wall_mode = 1;
    default:
    set_y:
        actor->rot_y = (actor_rand_u8() & BYTE_MASK) * LARVA_RAND_YAW_STEP;
        break;
    }
    }
    actor->vel_x = 0;
    actor->vel_y = 0;
    actor->vel_z = 0;
}

void larva_init_wall_pose(LarvaInitActor *actor, s32 rot_x, s32 rot_y, s32 rot_z) {
    actor->col_radius = LARVA_WALL_COL_RADIUS;
    actor->flags |= LARVA_BE_FLAGS_WALL;
    actor->rot_x = (s16) rot_x;
    actor->rot_y = (s16) rot_y;
    actor->rot_z = (s16) rot_z;
    actor->col_y_min = 0;
    actor->sub.fields.wall_mode = 1;
    if ((((LarvaWallGameState *)g_game_state)->player_pos_y - LARVA_WALL_HEIGHT_THRESH) < actor->pos_y) {
        actor->flags |= LARVA_BE_FLAG_WALL_LOW;
    }
}

void larva_ai_dispatch(LarvaAiActor *actor, s32 anim_tbl, s32 anim_data) {
    LarvaAiSub *p;

    p = &actor->sub;
    if (p->spit_cooldown != 0) {
        p->spit_cooldown--;
        if (p->spit_cooldown == 0) {
            ((LarvaAiGameState *)g_game_state)->status_flags &= LARVA_STATUS_SPIT_LOCK_INV;
        }
    }
    if (p->ai_timer != 0) {
        p->ai_timer--;
    }
    F5_FPTR_GET(k_larva_ai_state_tbl[actor->routine_1], k_larva_ai_state_tbl_PcFn)(actor, anim_tbl, anim_data);
}

void larva_crawl_or_spit(LarvaAiActor *actor, s32 anim_tbl, s32 anim_data) {
    if (bitflag_test(&g_room_flags, LARVA_ROOM_FLAG_PAUSE) == 0) {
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
        if (!(((LarvaCrawlGameState *)g_game_state)->status_flags & LARVA_STATUS_SPIT_LOCK)) {
            if (actor_calc_turn_step_xz(actor, ((LarvaCrawlGameState *)g_game_state)->player_x, ((LarvaCrawlGameState *)g_game_state)->player_z, ANGLE_22_5) == 0 && actor->dist_to_player < LARVA_SPIT_DIST_MAX) {
                if ((LARVA_SPIT_PROB_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                    ((LarvaCrawlGameState *)g_game_state)->status_flags |= LARVA_STATUS_SPIT_LOCK;
                    s2->spit_cooldown = LARVA_SPIT_COOLDOWN_FRAMES;
                    actor->sub_state.pair = LARVA_SUBSTATE_ENTER_ACTION;
                }
            }
        }
    }
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), LARVA_ANIM_STEP_NORMAL);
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
        actor->anim_state.word = LARVA_ANIM_SPIT_WINDUP;
        actor->sub_state.bytes.step = 1U;
        actor->spit_timer = LARVA_SPIT_WINDUP_FRAMES;

    case LARVA_SPIT_WINDUP_WAIT:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), LARVA_ANIM_STEP_SPIT);
        rem_timer = actor->spit_timer - 1;
        actor->spit_timer = rem_timer;
        if ((rem_timer << 16) == 0) {
            actor->sub_state.bytes.step = 2U;
            return;
        }
        return;
    case LARVA_SPIT_EMIT_PROJECTILE:
        p = F5_PTR_GET(actor->parts, LarvaSpitPart);
        actor->sub_state.bytes.step = 3U;
        sv1.vx = 0;
        sv1.vy = 0;
        sv1.vz = 0;
        sv2.vx = 0;
        sv2.vy = 0;
        sv2.vz = 0;
        esp_spawn_with_rot(LARVA_ESP_ACID_SPIT, actor->rot_y, p[2].world_mtx, &sv1, &sv2);
        actor->anim_state.word = LARVA_ANIM_SPIT_RECOVER;
        sndmgr_queue_actor_sfx(0, actor);

    case LARVA_SPIT_RECOVER:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), LARVA_ANIM_STEP_SPIT);
        if (actor->anim_state.bytes.flags == 0) {
            actor->sub_state.pair = 0;
        }
        break;
    }
}

void larva_drop_from_ceiling(LarvaDropActor *actor, s32 anim_tbl, s32 anim_data) {
    s16 floor_y;

    if (bitflag_test(&g_room_flags, LARVA_ROOM_FLAG_PAUSE) == 0) {
        if (actor->sub_state.bytes.sub == 0) {
            actor->sub_state.bytes.sub = 1U;
            actor->vel_y = LARVA_DROP_GRAVITY;
            actor->rot_z = ANGLE_45;
            actor->vel_z = 0;
            actor->vel_x = 0;
            actor->invuln_timer = (u8) (actor->invuln_timer | S8_SIGN_BIT);
            actor->spawn_type = (u16) (actor->spawn_type & LARVA_SPAWN_TYPE_CLEAR_14);
        }
        if (actor->vel_y < LARVA_DROP_MAX_VEL_Y) {
            actor->vel_y = (s16) ((u16) actor->vel_y + LARVA_DROP_GRAVITY);
        }
        actor_apply_local_vel_yz(actor, 0, -actor->rot_z);
        floor_y = actor->floor_y;
        if (actor->pos_y >= floor_y) {
            actor->pos_y = (s32) floor_y;
            actor->rot_z = 0;
            actor->routine_1 = 0;
            actor->sub_state.pair = 0;
            actor->invuln_timer = (u8) (actor->invuln_timer & BIT_MASK_7);
            sndmgr_queue_actor_sfx(1, actor);
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), LARVA_ANIM_STEP_NORMAL);
    }
}

void larva_spawner_ceiling(LarvaAiActor *actor) {
    F5_FPTR_GET(k_larva_spawner_ceil_tbl[actor->sub_state.bytes.sub], LarvaSpawnerStateFn)();
    larva_count_active(actor);
}

void larva_spawner_wait_player(LarvaSpawnerWaitActor *actor) {
    LarvaSpawnerWaitActor *pl = (LarvaSpawnerWaitActor *)g_player_actor;
    LarvaSpawnerWaitSub *sub = &actor->sub;
    u32 st;

    if (actor->state.bytes.step == 0) {
        actor->state.bytes.step = 1;
        actor->wait_timer = LARVA_SPAWN_WAIT_BASE - (actor_rand_u8() & BIT_MASK_5);
    }
    if (actor->trigger_flag != 0) {
        st = pl->state.routine_state & LARVA_PL_RTN_HI_MASK;
        if (st == RE2_RTN_MOVE_1 || st == LARVA_PL_RTN_MOVE_3) {
            actor->wait_timer -= LARVA_SPAWN_TIMER_STEP_WALK;
        } else if (st == RE2_RTN_MOVE_2) {
            actor->wait_timer -= LARVA_SPAWN_TIMER_STEP_RUN;
        }
        if (--actor->wait_timer <= 0 || pl->hp < 0) {
            if ((LARVA_SPAWN_PROB_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) {
                sub->spawn_count = ((LARVA_SPAWN_BURST_MASK >> (actor_rand_u8() & BIT_MASK_4)) & 1) ? 5 : 2;
                sub->target_x = pl->pos_x_lo;
                sub->target_z = pl->pos_z_lo;
                actor->state.pair_view.sub_pair = LARVA_SUBSTATE_ENTER_ACTION;
            }
            actor->wait_timer = 0;
        }
    }
}

void larva_spawner_emit(LarvaSpawnerEmitActor *actor) {
    LarvaSpawnerEmitSub *sub = &actor->sub;

    if (actor->emit_step == 0) {
        while (--sub->spawn_count != INVALID_IDX_U8) {
            s32 x = sub->target_x + (((actor_rand_u8() & BIT_MASK_4) - 7) * LARVA_EMIT_SPREAD_STEP);
            s32 z = sub->target_z + (((actor_rand_u8() & BIT_MASK_4) - 7) * LARVA_EMIT_SPREAD_STEP);
            LarvaSpawnedChild *o = larva_spawn_child((LarvaChildActor *)actor, LARVA_SPAWN_CEILING_DROP, x, z);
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
        sub->active_count = em_util_find_active_by_type(actor, NULL, EM_ID_MAGGOT, 0);
        sub->recount_timer = LARVA_RECOUNT_INTERVAL;
    } else {
        sub->recount_timer--;
    }
}

void larva_idle_wriggle(void *actor, s32 anim_tbl, s32 anim_data) {
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), LARVA_ANIM_STEP_NORMAL);
}

void larva_circle_patrol(LarvaPatrolActor *actor, s32 anim_tbl, s32 anim_data) {
    LarvaPatrolSub *s1 = &actor->sub;

    if (actor->sub_state == 0) {
        actor->sub_state = 1;
        actor->vel_x = 2;
        actor->vel_z = 0;
        actor->vel_y = 0;
        s1->turn_rate = (actor_rand_u8() & 1) ? 2 : -2;
        actor->patrol_timer = FX_ONE;
    }
    actor->yaw += s1->turn_rate;
    actor_apply_local_vel_xz(actor, 0);
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), LARVA_ANIM_STEP_NORMAL);
    actor->patrol_timer -= 2;
    if (actor->patrol_timer < 0) {
        s1->turn_rate *= -1;
        actor->patrol_timer = FX_ONE;
    }
    if (((LarvaPatrolGameState *)g_game_state)->player_state_code == LARVA_PL_STATE_STOMP) {
        actor->col_y_min = actor->pos_y_lo;
        actor->col_y_max = -actor->pos_y_lo;
    } else {
        actor->col_y_min = -LARVA_COL_SIZE_DEFAULT;
        actor->col_y_max = LARVA_COL_SIZE_DEFAULT;
    }
}

void larva_spawner_trigger(LarvaAiActor *actor) {
    F5_FPTR_GET(k_larva_spawner_trig_tbl[actor->sub_state.bytes.sub], LarvaSpawnerStateFn)();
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
        actor->state.pair_view.sub_pair = LARVA_SUBSTATE_ENTER_ACTION;
    }
}

void larva_spawner_trigger_reset(LarvaAiActor *actor) {
    actor->sub_state.pair = 0;
}

void larva_damage_noop(void) {

}

void larva_death_squash(LarvaSquashActor *actor, s32 anim_tbl, s32 anim_data) {
    LarvaSquashShadow *p208 = F5_PTR_GET(actor->shadow_slot, LarvaSquashShadow);
    u32 i;
    LarvaSquashPart *p;

    if (actor->state.bytes.sub_state == 0) {
        actor->state.bytes.sub_state = 1;
        actor->anim_state = 0;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), LARVA_ANIM_STEP_NORMAL);
        larva_spawn_splatter_fx(actor, 0, k_larva_squash_fx_id_tbl[actor->state.bytes.sub_mode - 1]);
        shadow_set_slot_color(p208, LARVA_SQUASH_SHADOW_COLOR);
        if (actor->wall_mode != 0) {
            actor_set_defeated_flag(actor);
        }
        actor->squash_scale = FX_ONE;
        for (i = 0; i < 3; i++) {
            p = &F5_PTR_GET(actor->parts, LarvaSquashPart)[i];
            p->scale_x = FX_ONE;
            p->scale_y = FX_ONE;
            p->scale_z = FX_ONE;
            p->blood_timer = LARVA_SQUASH_BLOOD_TIMER;
            p->blood_color = LARVA_SQUASH_BLOOD_COLOR;
            p->flags |= LARVA_SQUASH_PART_FLAGS;
        }
    } else {
        for (i = 0; i < 3; i++) {
            p = &F5_PTR_GET(actor->parts, LarvaSquashPart)[i];
            p->scale_y = actor->squash_scale;
        }
        actor->squash_scale -= LARVA_SQUASH_SCALE_STEP;
        p208->radius_z += LARVA_SQUASH_SHADOW_DZ;
        p208->radius_x += LARVA_SQUASH_SHADOW_DX;
        if (actor->squash_scale < LARVA_SQUASH_SCALE_MIN) {
            actor->squash_scale = FX_ONE;
            actor->state.routine_state = (actor->state.bytes.sub_mode << 16) + LARVA_RTN_CORPSE_FADE_BASE;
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
    LarvaFadeShadow *p208 = F5_PTR_GET(actor->shadow_slot, LarvaFadeShadow);
    u32 i;

    switch (actor->sub_state) {
    case LARVA_FADE_INIT:
        actor->sub_state = LARVA_FADE_WAIT_DELAY;
        actor->fade_timer = k_larva_corpse_fade_delay_tbl[actor->sub_mode - 1];
    case LARVA_FADE_WAIT_DELAY:
        if (((LarvaFadeGameState *)g_game_state)->system_flags >= 0) {
            if (--actor->fade_timer == 0) {
                actor->sub_state = LARVA_FADE_SHRINK_FREE;
                actor->fade_timer = FX_ONE;
            }
        }
        break;
    case LARVA_FADE_SHRINK_FREE:
        if (((LarvaFadeGameState *)g_game_state)->system_flags >= 0) {
            for (i = 0; i < 3; i++) {
                LarvaFadePart *p = &F5_PTR_GET(actor->parts, LarvaFadePart)[i];
                s16 v = actor->fade_timer;
                p->scale_z = v;
                p->scale_x = v;
            }
            actor->fade_timer -= LARVA_ANIM_STEP_NORMAL;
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
                p208->radius_x -= LARVA_FADE_SHADOW_SHRINK_X;
                if (p208->radius_x <= 0) {
                    if (actor->spit_cooldown != 0) {
                        ((LarvaFadeGameState *)g_game_state)->status_flags &= LARVA_STATUS_SPIT_LOCK_INV;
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
    p = &F5_PTR_GET(actor->parts, LarvaSplatterPart)[part_idx];
    id = (tbl->b0 & BIT_MASK_7) << 24;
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
        target = F5_PTR_GET(((LarvaTargetGameState *)g_game_state)->partner_actor, LarvaTargetActor);
    } else {
        target = (LarvaTargetActor *)g_player_actor;
    }
    target->routine_0 = RE2_ROUTINE_DAMAGE;
    target->routine_1 = (s8) dmg_sub;
    target->routine_2 = 0;
    target->routine_3 = 0;
    target->invuln_timer |= S8_SIGN_BIT;
}

void *larva_spawn_child(LarvaChildActor *spawner, s16 spawn_type, s32 pos_x, s32 pos_z) {
    LarvaAiSub *sub;
    LarvaChildActor *child;

    sub = &spawner->sub;
    if (sub->active_count < sub->spawn_limit) {
        child = (LarvaChildActor *)em_mgr_spawn_enemy(EM_ID_MAGGOT);
        if (child != NULL) {
            if (spawner->flags & LARVA_BE_FLAG_CHILD_COPY) {
                child->flags |= LARVA_BE_FLAG_CHILD_COPY;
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
