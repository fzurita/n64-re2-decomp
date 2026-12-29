/* enemies/licker/em_licker_main.c (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define LICKER_ANIM_INIT               0x01000000
#define LICKER_ANIM_CEIL_WAIT          0x03000000
#define LICKER_ANIM_CEIL_DETACH        0x12000000
#define LICKER_ANIM_CEIL_FALL          0x13000000
#define LICKER_ANIM_WALL_CRAWL         0x01000F00
#define LICKER_ANIM_OUTER_CORNER       0x11000F00
#define LICKER_ANIM_INNER_CORNER       0x10000F00
#define LICKER_RTN_CEIL_PATROL         0x01150000
#define LICKER_RTN_WALL_ALERT          0x010D0000
#define LICKER_FALL_GRAVITY            0x48
#define LICKER_DROP_Y_OFFSET           0xA8C
#define LICKER_SPAWN_FLG_CEIL          0x4000
#define LICKER_SPAWN_FLG_CEIL_CLR      0xBFFF
#define LICKER_SYS_FLG_PAUSED          0x20000000
#define LICKER_SURF_SNAP_HALF          0x40
#define LICKER_AI_FLG_SKIP_BG_SNAP     0x100
#define LICKER_AI_FLG_SKIP_BG_SNAP_CLR 0xFEFF
#define LICKER_AI_FLG_CLIMBING         0xC0
#define LICKER_AI_FLG_MOUNT_WALL_CLR   0xFFBF
#define LICKER_AI_FLG_ACTIVE_CLR       0xFFFD
#define LICKER_AI_FLG_MOUNT_CEIL_CLR   0xFF7F
#define LICKER_BG_COL_HEIGHT           0x400
#define LICKER_ANIM_STEP_FAST          0x100
#define LICKER_BE_FLG_INIT             0x02000000
#define LICKER_BE_FLG_SHADOW_MASK      0xE3FFFFFF
#define LICKER_BE_FLG_SHADOW_SET       0x0C000000
#define LICKER_BE_FLG_CLR_INIT         0xA
#define LICKER_HEAD_HB_Z               0x60
#define LICKER_HEAD_HB_W               0x60
#define LICKER_HEAD_HB_H               0x200
#define LICKER_HEAD_HB_D               0x138
#define LICKER_GAME_FLG_EASY           0x20
#define LICKER_COMMON_FLG_HP_NERF      0xA4
#define LICKER_HP_NERF_EASY            0x14
#define LICKER_HP_NERF_NORMAL          0xA
#define LICKER_SHADOW_W                0x44C
#define LICKER_SHADOW_H                0x352
#define LICKER_SHADOW_OFS              0xFA
#define LICKER_COL_OFS_X               0x1F4
#define LICKER_SCA_WALL_HEIGHT         0x200
#define LICKER_CLIMB_TURN_SPEED        0x40
#define LICKER_CLIMB_TIMEOUT           0xB4
#define LICKER_ANIM_ID_MOUNT           0x11
#define LICKER_ANIM_INTERP_DEFAULT     0xF
#define LICKER_WALL_EDGE_DROP_FLAG     0x20000000
#define LICKER_WALL_EDGE_INNER_FLAG    0x40000000
#define LICKER_OUTER_CORNER_OFS        0x69D
#define LICKER_INNER_CORNER_OFS        0x670

enum LickerAmbushStep {
    LICKER_AMBUSH_INIT   = 0,
    LICKER_AMBUSH_WAIT   = 1,
    LICKER_AMBUSH_DETACH = 2,
    LICKER_AMBUSH_ORIENT = 3,
    LICKER_AMBUSH_FALL   = 4,
    LICKER_AMBUSH_LAND   = 5
};

enum LickerSpawnSurface {
    LICKER_SURFACE_FLOOR      = 0,
    LICKER_SURFACE_WALL_EAST  = 1,
    LICKER_SURFACE_WALL_WEST  = 2,
    LICKER_SURFACE_WALL_NORTH = 3,
    LICKER_SURFACE_WALL_SOUTH = 4,
    LICKER_SURFACE_CEILING    = 5
};

enum LickerClimbStep {
    LICKER_CLIMB_INIT          = 0,
    LICKER_CLIMB_TURN_UP       = 1,
    LICKER_CLIMB_FIND_WALL     = 2,
    LICKER_CLIMB_APPROACH_WALL = 3,
    LICKER_CLIMB_MOUNT_WALL    = 4,
    LICKER_CLIMB_ASCEND_WALL   = 5,
    LICKER_CLIMB_MOUNT_CEILING = 6
};

enum LickerWallCrawlStep {
    LICKER_WALL_CRAWL_INIT            = 0,
    LICKER_WALL_CRAWL_MOVE            = 1,
    LICKER_WALL_CRAWL_OUTER_CORNER_GO = 3,
    LICKER_WALL_CRAWL_OUTER_CORNER    = 4,
    LICKER_WALL_CRAWL_INNER_CORNER_GO = 5,
    LICKER_WALL_CRAWL_INNER_CORNER    = 6
};

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad00[0x66];
    s16 yaw;
} Player;
typedef struct {
    u8 pad00[0x18288];
    F5_PTR_CELL(Player) cur_enemy;
} GState;
typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 sub_mode;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad08[0x24];
    s32 pos_y;
    u8 pad30[0x36];
    s16 yaw;
    u8 pad68[8];
    s32 local_mtx;
    u8 pad74[0x136];
    u16 spawn_flags;
    u8 pad1AC[0x36];
    s16 vel_y;
    u8 pad1E4[4];
    s32 anim_ctrl;
    u8 pad1EC[8];
    s16 timer_a;
    u8 pad1F6[0x7A];
    s16 trigger_flag;
    u8 pad272[0x4A];
    s32 wall_box;
    u8 pad2C0[8];
    u16 ai_flags;
    u8 pad2CA[4];
    s8 stance_mode;
} LickerAmbushActor;
typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
    s32 pad;
} VECTOR;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} LickerRotVec;
typedef struct {
    u8 pad00[0x4C];
    s32 root_x;
    s32 root_y;
    s32 root_z;
    u8 pad58[0x16C];
    s32 body_x;
    s32 body_y;
    s32 body_z;
} LickerPartPos;
typedef struct LickerUpdateActor LickerUpdateActor;
typedef void (*LickerExtraCbFn)(LickerUpdateActor *);
struct LickerUpdateActor {
    u32 flags;
    u8 main_state;
    u8 pad05[0x8];
    u8 col_hit_id;
    u8 pad0E[0x1A];
    VECTOR pos;
    u8 pad38[0x2E];
    s16 yaw;
    u8 pad68[0x8];
    s32 local_mtx;
    u8 pad74[0xAE];
    u16 col_x;
    u8 pad124[0x6];
    u16 col_z;
    u8 pad12C[0x78];
    s32 anim_hdr;
    u8 pad1A8[0xC];
    u16 prev_col_x;
    u16 prev_col_z;
    u8 surface_mtx[0x20];
    LickerRotVec surf_rot;
    u8 pad1E0[0x38];
    s32 anim_data;
    u8 pad21C[0x18];
    F5_PTR_CELL(LickerPartPos) parts;
    u8 pad238[0x37];
    u8 invuln_timer;
    u8 pad270[0x58];
    u16 ai_flags;
    u8 atk_cooldown;
    u8 pad2CB[0x3];
    u8 stance_mode;
    u8 pad2CF[0x7];
    u16 col_offset_x;
    F5_FPTR_CELL(LickerExtraCbFn) extra_cb;
};
typedef struct {
    u8 pad0[0x1828C];
    F5_PTR_CELL(F5_PTR_CELL(LickerUpdateActor)) actor_list_end;
    u8 pad1[0x19A60 - 0x18290];
    u32 system_flags;
} LickerUpdateGameState;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} LickerInitRotVec;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x2E0];
        F5_PTR_CELL(void) pl_attack_cb;
        u8 pad2E4[0x19A3C - 0x182E4];
        u32 game_flags;
    } s18000;
} GameState;
typedef struct {
    s16 x, y, z, pad;
} SVec;
typedef struct {
    s32 x, y, z;
} Vec32;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} Zone;
typedef struct {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 main_state;
            u8 sub_mode;
            u8 sub_state;
            u8 sub_timer;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x178];
    u32 move_flags;
    u8 pad1B0[0x38];
    s8 anim_id;
    s8 anim_frame;
    u8 pad1EA[0xA];
    s16 timer_a;
    u16 timer_b;
    u8 pad1F8[0xC8];
    F5_PTR_CELL(Zone) wall_box;
    u8 pad2C4[4];
    u16 ai_flags;
    u8 pad2CA[4];
    s8 stance_mode;
    u8 pad2CF[1];
    s16 climb_target_x;
    u8 pad2D2[2];
    s16 climb_target_z;
} LickerClimbActor;
typedef struct {
    u8 pad0[0x199B8];
    F5_PTR_CELL(Zone) sca_zone_ptrs[1];
} LickerClimbGameState;
typedef s32 (*LickerAiStateFn)();

typedef void (*LickerMainStateFn)(LickerUpdateActor *, s32, s32);

extern s32 g_player_pos;
extern F5_PTR_CELL(LickerUpdateActor) g_actor_ptr_list[];
extern F5_FPTR_CELL(LickerMainStateFn) k_licker_main_state_tbl[];
extern s32 g_player_actor;
extern s32 g_common_flags;
extern Chunk32 k_gte_identity_mtx;
extern u16 k_licker_hp_normal_tbl[];
extern u16 k_licker_hp_easy_tbl[];
extern u8 k_licker_init_floor_state_tbl[];
extern u8 k_licker_init_ceil_state_tbl[];
extern s32 g_licker_active_tongue_id;
extern F5_FPTR_CELL(LickerAiStateFn) k_licker_ai_state_tbl[];
extern s32 k_licker_wall_edge_probe;
extern u8 g_game_state[];
extern SVECTOR k_licker_ceiling_drop_vec;
extern SVECTOR g_licker_surface_rot_delta;

extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern void em_util_reset_local_rot_mtx(LickerAmbushActor *);
extern void camutil_rotate_vec_y(s16, void *, void *);
extern void camutil_rotate_vec_y_mtx(s32, void *, SVECTOR *, SVECTOR *);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 skelanim_step_mtx_keyframe(void *, void *, void *, u32);
extern void actor_trigger_anim_sfx(LickerUpdateActor *);
extern s32 col_actor_vs_actor(LickerUpdateActor *, LickerUpdateActor *);
extern void col_update_actor_cylinders(LickerUpdateActor *, VECTOR *);
extern void col_check_actor_bg(LickerUpdateActor *, s32);
extern s32 blk_path_update_enemy_route(LickerUpdateActor *, void *, u8, u8);
extern void re2_memset(void *, s32, s32);
extern void camutil_extract_euler_angles(VECTOR *, LickerRotVec *, void *, void *);
extern s32 licker_update_tongue_parts(LickerUpdateActor *);
extern void licker_set_height_aim_flags(LickerUpdateActor *, s32);
extern u32 actor_rand_u8(void);
extern void shadow_alloc_slot(void *, s32, u32, s32, void *);
extern s32 bitflag_test(void *, s32);
extern void licker_update_shadow_and_blood(void *);
extern void licker_set_floor_hitboxes(void *);
extern void licker_set_wall_hitboxes(void *);
extern void licker_pl_attack_dispatch(void *);
extern s32 em_util_step_anim_secondary(void *, s32, s32, s32);
extern s32 em_util_step_anim_move_surface(void *, s32, s32, s32);
extern void em_util_turn_surface_to_pos(void *, Vec32 *, s32);
extern u32 sca_get_box_edge_dir(void *, Zone *);
extern void sca_collect_entries(s32, s32, s32);
extern s32 licker_probe_surface_ahead(void *, SVECTOR *);
extern void licker_calc_climb_target(void *);
extern void licker_step_toward_climb_anchor(void *);
extern void licker_snap_to_climb_surface(void *);
extern void actor_apply_surface_vel(void *, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern s32 sca_get_box_side_coord(s32, void *);
extern u32 licker_check_wall_edge(void *, void *);
extern s32 *licker_sense_target_floor(void *);

void licker_state_ceiling_ambush(LickerAmbushActor *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->state.parts.sub_state) {
    case LICKER_AMBUSH_INIT:
        actor->wall_box = 0;
        actor->trigger_flag = 0;
        actor->anim_ctrl = LICKER_ANIM_CEIL_WAIT;
        skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_ONE);
        actor->stance_mode = 0;
        actor->vel_y = 0;
        actor->ai_flags |= 2;
        actor->spawn_flags |= LICKER_SPAWN_FLG_CEIL;
        actor->state.parts.sub_state++;
    case LICKER_AMBUSH_WAIT:
        if (actor->trigger_flag != 0) {
            actor->stance_mode = 5;
            actor->anim_ctrl = LICKER_ANIM_CEIL_DETACH;
            actor->timer_a = -1;
            actor->spawn_flags &= LICKER_SPAWN_FLG_CEIL_CLR;
            actor->state.parts.sub_state++;
        }
        break;
    case LICKER_AMBUSH_DETACH:
        actor->vel_y += LICKER_FALL_GRAVITY;
        actor->pos_y += actor->vel_y;
        if (skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_ONE) != 0) {
            actor->anim_ctrl = LICKER_ANIM_CEIL_FALL;
            actor->state.parts.sub_state++;
        }
        break;
    case LICKER_AMBUSH_ORIENT:
        {
            SVECTOR sv = k_licker_ceiling_drop_vec;
            actor->pos_y += LICKER_DROP_Y_OFFSET;
            camutil_rotate_vec_y_mtx(actor->yaw, F5_PTR(void, actor->local_mtx), &sv, &sv);
            F5_PTR_GET(((GState *)g_game_state)->cur_enemy, Player)->yaw = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + ANGLE_22_5) & ANGLE_270;
            em_util_reset_local_rot_mtx(actor);
            actor->state.parts.sub_state++;
        }
    case LICKER_AMBUSH_FALL:
        actor->anim_ctrl = LICKER_ANIM_CEIL_FALL;
        actor->vel_y += LICKER_FALL_GRAVITY;
        actor->pos_y += actor->vel_y;
        skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_ONE);
        if (actor->pos_y + actor->vel_y + LICKER_FALL_GRAVITY >= 0) {
            actor->anim_ctrl = LICKER_ANIM_CEIL_FALL;
            actor->state.parts.sub_state++;
        }
        break;
    case LICKER_AMBUSH_LAND:
        actor->stance_mode = 4;
        actor->pos_y = 0;
        if (skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), FX_ONE) != 0) {
            actor->state.word = RE2_RTN_MOVE_0;
        }
        break;
    }
    actor->timer_a++;
}

void licker_update(LickerUpdateActor *actor) {
    VECTOR v1;
    VECTOR v2;
    LickerRotVec sv1;
    LickerRotVec sv2;
    LickerPartPos *p;
    F5_PTR_CELL(LickerUpdateActor) *wp;

    p = F5_PTR_GET(actor->parts, LickerPartPos);
    blk_path_update_enemy_route(actor, &g_player_pos, 0, 0);
    if (((LickerUpdateGameState *)g_game_state)->system_flags & LICKER_SYS_FLG_PAUSED) {
        return;
    }

    *(u32 *)&g_licker_surface_rot_delta = 0;
    g_licker_surface_rot_delta.vz = 0;

    if (actor->invuln_timer & BIT_MASK_7) {
        actor->invuln_timer--;
    }
    if (actor->atk_cooldown != 0) {
        actor->atk_cooldown--;
    }

    F5_FPTR_GET(k_licker_main_state_tbl[actor->main_state], LickerMainStateFn)(actor, actor->anim_hdr, actor->anim_data);
    licker_set_height_aim_flags(actor, actor->stance_mode);

    if (g_licker_surface_rot_delta.vx != 0 || g_licker_surface_rot_delta.vy != 0 || g_licker_surface_rot_delta.vz != 0) {
        camutil_extract_euler_angles(&actor->pos, &actor->surf_rot, actor->surface_mtx, &g_licker_surface_rot_delta);
        actor->surf_rot.vx = (actor->surf_rot.vx + LICKER_SURF_SNAP_HALF) & ~BIT_MASK_7;
        actor->surf_rot.vy = (actor->surf_rot.vy + LICKER_SURF_SNAP_HALF) & ~BIT_MASK_7;
        actor->surf_rot.vz = (actor->surf_rot.vz + LICKER_SURF_SNAP_HALF) & ~BIT_MASK_7;
        gte_rot_matrix_yxz(&actor->surf_rot, F5_PTR(void, actor->local_mtx));
    }

    licker_update_tongue_parts(actor);
    if (!(actor->ai_flags & 4)) {
        actor_trigger_anim_sfx(actor);
    }
    if (F5_FPTR_GET(actor->extra_cb, LickerExtraCbFn) != NULL) {
        F5_FPTR_GET(actor->extra_cb, LickerExtraCbFn)(actor);
    }

    v1.vx = p->root_x;
    v1.vy = p->root_y;
    v1.vz = p->root_z;
    col_update_actor_cylinders(actor, &v1);

    actor->col_hit_id = INVALID_IDX_U8;
    for (wp = g_actor_ptr_list; wp != F5_PTR_GET(((LickerUpdateGameState *)g_game_state)->actor_list_end, F5_PTR_CELL(LickerUpdateActor)); wp++) {
        if (actor != F5_PTR_GET(*wp, LickerUpdateActor) && (F5_PTR_GET(*wp, LickerUpdateActor)->flags & 1)) {
            col_actor_vs_actor(F5_PTR_GET(*wp, LickerUpdateActor), actor);
        }
    }

    re2_memset(&sv2, 0, 8);
    sv2.vx = actor->col_offset_x;
    sv1 = sv2;
    camutil_rotate_vec_y(actor->yaw, &sv1, &sv1);

    v2.vx = p->body_x + sv1.vx;
    v2.vy = p->body_y + sv1.vy;
    v2.vz = p->body_z + sv1.vz;
    col_update_actor_cylinders(actor, &v2);

    if (actor->ai_flags & LICKER_AI_FLG_SKIP_BG_SNAP) {
        actor->ai_flags &= LICKER_AI_FLG_SKIP_BG_SNAP_CLR;
        actor->prev_col_x = actor->col_x;
        actor->prev_col_z = actor->col_z;
    } else {
        col_check_actor_bg(actor, LICKER_BG_COL_HEIGHT);
    }

    col_update_actor_cylinders(actor, &v1);
}

typedef struct {
    s32 flags;
    u8 pad04[4];
    u8 local_mtx[0x14];
    s32 trans_x;
    s32 trans_y;
    s32 trans_z;
    u8 pad28[0x10];
    u8 world_mtx[0x14];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[6];
    F5_PTR_CELL(void) parent_mtx;
    u8 pad68[0xC4];
    F5_PTR_CELL(void) parent_part;
    s16 hb_x;
    s16 hb_y;
    s16 hb_z;
    s16 hb_w;
    s16 hb_h;
    s16 hb_d;
    u8 pad13C[0x3C];
} LickerModelPart;

typedef struct {
    u32 flags;
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 sub_mode;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x176];
    u16 spawn_flags;
    u8 pad1AC[0xC];
    Chunk32 surface_mtx;
    s16 surf_rot_x;
    s16 surf_rot_y;
    s16 surf_rot_z;
    u8 pad1DE[0xA];
    s32 anim_ctrl;
    u8 pad1EC[6];
    u16 hp;
    s16 timer_a;
    s16 timer_b;
    u8 pad1F8[0xE];
    u8 prev_wall_dir;
    u8 wall_dir;
    F5_PTR_CELL(s16) shadow_slot;
    u8 pad20C[0x28];
    F5_PTR_CELL(LickerModelPart) parts;
    u8 pad238[0x24];
    s8 status_flags;
    s8 head_part_idx;
    u8 pad25E[6];
    s16 dmg_x;
    u8 pad266[2];
    s16 dmg_y;
    u8 pad26A[2];
    s16 dmg_flags;
    u8 pad26E[1];
    s8 invuln_timer;
    u8 pad270[0x30];
    F5_PTR_CELL(void) post_update_cb;
    u8 pad2A4[0x10];
    u8 next_wall_dir;
    s8 patrol_mode;
    s8 tongue_active;
    s8 tongue_timer;
    u16 shadow_w;
    u16 shadow_h;
    F5_PTR_CELL(void) wall_box;
    u8 pad2C0[4];
    F5_PTR_CELL(void) target_actor;
    u16 ai_flags;
    s8 atk_cooldown;
    u8 pad2CB[3];
    s8 stance_mode;
    s8 alert_flag;
    u8 pad2D0[6];
    s16 col_offset_x;
    s32 extra_cb;
} LickerActor;

void licker_init(LickerActor *actor, s32 anim_hdr, void *anim_data) {
    LickerModelPart *part;

    actor->dmg_flags = 0;
    actor->invuln_timer = 0;
    actor->dmg_y = 0;
    actor->dmg_x = 0;
    F5_PTR_SET(((GameState *)g_game_state)->s18000.pl_attack_cb, void, (void *)&licker_pl_attack_dispatch);
    actor->anim_ctrl = LICKER_ANIM_INIT;
    skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), anim_data, LICKER_ANIM_STEP_FAST);
    actor->head_part_idx = 8;
    actor->status_flags = 0;
    actor->flags |= LICKER_BE_FLG_INIT;

    part = &F5_PTR_GET(actor->parts, LickerModelPart)[8];
    part->hb_z = LICKER_HEAD_HB_Z;
    part->hb_w = LICKER_HEAD_HB_W;
    part->hb_h = LICKER_HEAD_HB_H;
    part->hb_x = 0;
    part->hb_y = 0;
    part->hb_d = LICKER_HEAD_HB_D;

    part = &F5_PTR_GET(actor->parts, LickerModelPart)[22];
    part->flags = 0;
    F5_PTR_SET(part->parent_mtx, void, F5_PTR_GET(actor->parts, LickerModelPart)[8].world_mtx);
    F5_PTR_SET(part->parent_part, void, &F5_PTR_GET(actor->parts, LickerModelPart)[8]);
    part->trans_x = 0;
    part->trans_y = 0;
    part->trans_z = 0;
    part->rot_x = ANGLE_90;
    part->rot_y = 0;
    part->rot_z = ANGLE_90;
    gte_rot_matrix_yxz(&part->rot_x, part->local_mtx);

    g_licker_active_tongue_id = 0;
    if (((GameState *)g_game_state)->s18000.game_flags & LICKER_GAME_FLG_EASY) {
        actor->hp = k_licker_hp_easy_tbl[actor_rand_u8() & BIT_MASK_4];
        if (bitflag_test(&g_common_flags, LICKER_COMMON_FLG_HP_NERF) != 0) {
            actor->hp -= LICKER_HP_NERF_EASY;
        }
    } else {
        actor->hp = k_licker_hp_normal_tbl[actor_rand_u8() & BIT_MASK_4];
        if (bitflag_test(&g_common_flags, LICKER_COMMON_FLG_HP_NERF) != 0) {
            actor->hp -= LICKER_HP_NERF_NORMAL;
        }
    }

    actor->surf_rot_z = 0;
    actor->surf_rot_y = 0;
    actor->surf_rot_x = 0;
    actor->surface_mtx = k_gte_identity_mtx;
    F5_PTR_SET(actor->target_actor, void, &g_player_actor);
    actor->shadow_w = LICKER_SHADOW_W;
    actor->shadow_h = LICKER_SHADOW_H;
    actor->col_offset_x = -LICKER_COL_OFS_X;
    actor->state.word = RE2_RTN_MOVE_0;
    actor->timer_b = 0;
    actor->timer_a = 0;
    F5_PTR_SET(actor->wall_box, void, NULL);
    actor->patrol_mode = 0;
    actor->ai_flags = 0;
    actor->atk_cooldown = 0;
    actor->tongue_active = 0;
    actor->tongue_timer = 0;
    actor->alert_flag = 0;
    actor->extra_cb = 0;
    actor->flags &= ~LICKER_BE_FLG_CLR_INIT;

    if (actor->spawn_flags & LICKER_SPAWN_FLG_CEIL) {
        actor->state.parts.sub_mode = k_licker_init_ceil_state_tbl[actor->spawn_flags & BIT_MASK_4];
    } else {
        actor->state.parts.sub_mode = k_licker_init_floor_state_tbl[actor->spawn_flags & BIT_MASK_4];
    }

    g_licker_surface_rot_delta.vz = 0;
    g_licker_surface_rot_delta.vy = 0;
    g_licker_surface_rot_delta.vx = 0;

    switch ((actor->spawn_flags >> 8) & BIT_MASK_4) {
    case LICKER_SURFACE_FLOOR:
        licker_set_floor_hitboxes(actor);
        break;
    case LICKER_SURFACE_WALL_EAST:
        g_licker_surface_rot_delta.vz = ANGLE_90;
        actor->wall_dir = 0;
        actor->flags |= 8;
        licker_set_wall_hitboxes(actor);
        break;
    case LICKER_SURFACE_WALL_WEST:
        g_licker_surface_rot_delta.vz = -ANGLE_90;
        actor->wall_dir = 2;
        licker_set_wall_hitboxes(actor);
        actor->flags |= 8;
        break;
    case LICKER_SURFACE_WALL_NORTH:
        g_licker_surface_rot_delta.vx = -ANGLE_90;
        actor->wall_dir = 3;
        licker_set_wall_hitboxes(actor);
        actor->flags |= 8;
        break;
    case LICKER_SURFACE_WALL_SOUTH:
        g_licker_surface_rot_delta.vx = ANGLE_90;
        actor->wall_dir = 1;
        licker_set_wall_hitboxes(actor);
        actor->flags |= 8;
        break;
    case LICKER_SURFACE_CEILING:
        g_licker_surface_rot_delta.vx = ANGLE_180;
        g_licker_surface_rot_delta.vy = ANGLE_180;
        licker_set_floor_hitboxes(actor);
        break;
    }

    {
        u32 tmp = actor->shadow_w | (actor->shadow_h << 16);
        actor->flags = (actor->flags & LICKER_BE_FLG_SHADOW_MASK) | LICKER_BE_FLG_SHADOW_SET;
        shadow_alloc_slot(&actor->shadow_slot, 0, tmp, 0, &F5_PTR_GET(actor->parts, LickerModelPart)[2].pos_x);
    }
    *F5_PTR_GET(actor->shadow_slot, s16) = LICKER_SHADOW_OFS;

    part = &F5_PTR_GET(actor->parts, LickerModelPart)[0];
    part->pos_x = actor->pos_x;
    part->pos_y = actor->pos_y;
    part->pos_z = actor->pos_z;

    part = &F5_PTR_GET(actor->parts, LickerModelPart)[1];
    part->pos_x = actor->pos_x;
    part->pos_y = actor->pos_y;
    part->pos_z = actor->pos_z;

    F5_PTR_SET(actor->post_update_cb, void, (void *)&licker_update_shadow_and_blood);
}

void licker_ai_dispatch(LickerAmbushActor *actor) {
    F5_FPTR_GET(k_licker_ai_state_tbl[actor->state.parts.sub_mode], LickerAiStateFn)();
}

void licker_state_climb_wall(LickerClimbActor *actor) {
    SVECTOR probe_vec = k_licker_ceiling_drop_vec;
    Vec32 target_pos;
    LickerClimbGameState *gs;
    F5_PTR_CELL(Zone) *zp;
    s32 dist;
    s32 best;

    best = S32_MAX_VAL;
    gs = (LickerClimbGameState *)g_game_state;
    switch (actor->state.b.sub_state) {
    case LICKER_CLIMB_INIT:
        actor->anim_id = 1;
        actor->state.b.sub_state++;
    case LICKER_CLIMB_TURN_UP:
        if (!(actor->ai_flags & 2)) {
            actor->state.b.sub_state += em_util_step_anim_secondary(actor, 6, LICKER_ANIM_INTERP_DEFAULT, 0);
            break;
        }
        actor->state.b.sub_state++;
    case LICKER_CLIMB_FIND_WALL:
        actor->stance_mode = 4;
        actor->ai_flags |= 2;
        sca_collect_entries(BIT_MASK_4, LICKER_SCA_WALL_HEIGHT, -1);
        zp = gs->sca_zone_ptrs;
        do {
            s32 d;
            switch ((u16)sca_get_box_edge_dir(&actor->pos_x, F5_PTR_GET(*zp, Zone))) {
            case DIR_EAST:
                d = actor->pos_x - (F5_PTR_GET(*zp, Zone)->x + F5_PTR_GET(*zp, Zone)->w);
                if (d < 0) d = -d;
                dist = d;
                break;
            case DIR_SOUTH:
                d = F5_PTR_GET(*zp, Zone)->z - actor->pos_z;
                if (d < 0) d = -d;
                dist = d;
                break;
            case DIR_WEST:
                d = F5_PTR_GET(*zp, Zone)->x - actor->pos_x;
                if (d < 0) d = -d;
                dist = d;
                break;
            case DIR_NORTH:
                d = actor->pos_z - (F5_PTR_GET(*zp, Zone)->z + F5_PTR_GET(*zp, Zone)->h);
                if (d < 0) d = -d;
                dist = d;
                break;
            }
            if (dist < best) {
                best = dist;
                F5_PTR_SET(actor->wall_box, Zone, F5_PTR_GET(*zp, Zone));
            }
            do { do { do { zp++; } while (0); } while (0); } while (0);
        } while (F5_PTR_GET(*zp, Zone) != NULL);
        actor->climb_target_x = F5_PTR_GET(actor->wall_box, Zone)->x + (F5_PTR_GET(actor->wall_box, Zone)->w >> 1);
        actor->climb_target_z = F5_PTR_GET(actor->wall_box, Zone)->z + (F5_PTR_GET(actor->wall_box, Zone)->h >> 1);
        actor->anim_frame = 1;
        actor->timer_a = 0;
        actor->state.b.sub_state++;
    case LICKER_CLIMB_APPROACH_WALL:
        target_pos.x = actor->climb_target_x;
        target_pos.y = actor->pos_y;
        target_pos.z = actor->climb_target_z;
        em_util_turn_surface_to_pos(actor, &target_pos, LICKER_CLIMB_TURN_SPEED);
        if (actor->move_flags & 1) {
            actor->timer_b++;
        }
        if (actor->timer_a >= LICKER_CLIMB_TIMEOUT) {
            actor->state.word = RE2_RTN_MOVE_0;
        }
        if (licker_probe_surface_ahead(actor, &probe_vec) != 0) {
            licker_calc_climb_target(actor);
            actor->ai_flags |= LICKER_AI_FLG_CLIMBING;
            actor->flags |= 4;
            actor->state.b.sub_state++;
        }
        em_util_step_anim_move_surface(actor, 0, LICKER_ANIM_INTERP_DEFAULT, 0);
        break;
    case LICKER_CLIMB_MOUNT_WALL:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_MOUNT, LICKER_ANIM_INTERP_DEFAULT, 0) != 0) {
            licker_snap_to_climb_surface(actor);
            actor->ai_flags &= LICKER_AI_FLG_MOUNT_WALL_CLR;
            actor->state.b.sub_state++;
        } else {
            licker_step_toward_climb_anchor(actor);
        }
        break;
    case LICKER_CLIMB_ASCEND_WALL:
        if (licker_probe_surface_ahead(actor, &probe_vec) != 0) {
            actor->stance_mode = 1;
            actor->flags &= ~4;
            actor->ai_flags &= LICKER_AI_FLG_ACTIVE_CLR;
            licker_calc_climb_target(actor);
            actor->state.b.sub_state++;
        }
        em_util_step_anim_move_surface(actor, 0, LICKER_ANIM_INTERP_DEFAULT, 0);
        break;
    case LICKER_CLIMB_MOUNT_CEILING:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_MOUNT, LICKER_ANIM_INTERP_DEFAULT, 0) != 0) {
            licker_snap_to_climb_surface(actor);
            actor->state.word = LICKER_RTN_CEIL_PATROL;
            actor->ai_flags &= LICKER_AI_FLG_MOUNT_CEIL_CLR;
        } else {
            licker_step_toward_climb_anchor(actor);
        }
        break;
    }
}

void licker_state_wall_crawl(LickerActor *actor, s32 anim_hdr, s32 anim_data) {
    SVECTOR corner_ofs;
    s32 res;

    switch (actor->state.parts.sub_state) {
    case LICKER_WALL_CRAWL_INIT:
        actor->anim_ctrl = LICKER_ANIM_WALL_CRAWL;
        actor->stance_mode = 4;
        actor->state.parts.sub_state = 1;
        actor->ai_flags |= 2;
    case LICKER_WALL_CRAWL_MOVE:
        res = licker_check_wall_edge(actor, &k_licker_wall_edge_probe);
        if (licker_sense_target_floor(actor) != NULL || (res & LICKER_WALL_EDGE_DROP_FLAG)) {
            actor->state.word = LICKER_RTN_WALL_ALERT;
            return;
        }
        if (res >= 0) {
            actor->flags |= 4;
            if (res & LICKER_WALL_EDGE_INNER_FLAG) {
                actor->state.parts.sub_state = 5;
                goto case5;
            }
            actor->state.parts.sub_state = 3;
            actor->next_wall_dir = res;
            goto case3;
        }
        actor_extract_anim_root_delta(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), 0);
        skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), LICKER_ANIM_STEP_FAST);
        actor_apply_surface_vel(actor, 0, 0);
        break;
    case LICKER_WALL_CRAWL_OUTER_CORNER_GO:
    case3:
        actor->anim_ctrl = LICKER_ANIM_OUTER_CORNER;
        actor->state.parts.sub_state = 4;
    case LICKER_WALL_CRAWL_OUTER_CORNER:
        if (skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), LICKER_ANIM_STEP_FAST) != 0) {
            g_licker_surface_rot_delta.vy = (actor->prev_wall_dir - actor->wall_dir) * ANGLE_90;
            g_licker_surface_rot_delta.vy += (actor->prev_wall_dir - actor->next_wall_dir) * ANGLE_90;
            corner_ofs.vx = LICKER_OUTER_CORNER_OFS;
            corner_ofs.vz = 0;
            camutil_rotate_vec_y(g_licker_surface_rot_delta.vy + (actor->prev_wall_dir * ANGLE_90), &corner_ofs, &corner_ofs);
            if (actor->next_wall_dir & 1) {
                actor->pos_x += corner_ofs.vx;
                actor->pos_z = sca_get_box_side_coord(actor->next_wall_dir, F5_PTR_GET(actor->wall_box, void));
            } else {
                actor->pos_z += corner_ofs.vz;
                actor->pos_x = sca_get_box_side_coord(actor->next_wall_dir, F5_PTR_GET(actor->wall_box, void));
            }
            actor->ai_flags |= LICKER_AI_FLG_SKIP_BG_SNAP;
            actor->state.parts.sub_state = 0;
            actor->wall_dir = actor->next_wall_dir;
            actor->flags &= ~4;
        }
        break;
    case LICKER_WALL_CRAWL_INNER_CORNER_GO:
    case5:
        actor->anim_ctrl = LICKER_ANIM_INNER_CORNER;
        actor->state.parts.sub_state = 6;
    case LICKER_WALL_CRAWL_INNER_CORNER:
        if (skelanim_step_mtx_keyframe(actor, F5_PTR(void, anim_hdr), F5_PTR(void, anim_data), LICKER_ANIM_STEP_FAST) != 0) {
            g_licker_surface_rot_delta.vy = (actor->prev_wall_dir - actor->wall_dir) * ANGLE_90;
            corner_ofs.vx = LICKER_INNER_CORNER_OFS;
            corner_ofs.vz = 0;
            camutil_rotate_vec_y(g_licker_surface_rot_delta.vy + (actor->prev_wall_dir * ANGLE_90), &corner_ofs, &corner_ofs);
            actor->wall_dir = (actor->wall_dir + (g_licker_surface_rot_delta.vy >> 10)) & 3;
            if (actor->wall_dir & 1) {
                actor->pos_x += corner_ofs.vx;
                actor->pos_z = sca_get_box_side_coord(actor->wall_dir, F5_PTR_GET(actor->wall_box, void));
            } else {
                actor->pos_z += corner_ofs.vz;
                actor->pos_x = sca_get_box_side_coord(actor->wall_dir, F5_PTR_GET(actor->wall_box, void));
            }
            actor->state.parts.sub_state = 0;
            actor->flags &= ~4;
        }
        break;
    }
}
