/* enemies/licker/em_licker_main.c (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define LICKER_ANIM_INIT               RE2_BE4(0x01000000)
#define LICKER_ANIM_CEIL_WAIT          RE2_BE4(0x03000000)
#define LICKER_ANIM_CEIL_DETACH        RE2_BE4(0x12000000)
#define LICKER_ANIM_CEIL_FALL          RE2_BE4(0x13000000)
#define LICKER_ANIM_WALL_CRAWL         RE2_BE4(0x01000F00)
#define LICKER_ANIM_OUTER_CORNER       RE2_BE4(0x11000F00)
#define LICKER_ANIM_INNER_CORNER       RE2_BE4(0x10000F00)
#define LICKER_RTN_CEIL_PATROL         RE2_BE4(0x01150000)
#define LICKER_RTN_WALL_ALERT          RE2_BE4(0x010D0000)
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
    s32 w[8];
} Chunk32;
typedef struct {
    s32 x, y, z;
} Vec32;
typedef struct {
    s16 x;
    s16 z;
    u16 w;
    u16 h;
} Zone;
typedef struct LickerActor LickerActor;
typedef void (*LickerExtraCbFn)(LickerActor *);
typedef s32 (*LickerAiStateFn)(void *, s32, s32);
typedef void (*LickerMainStateFn)(LickerActor *, s32, s32);

struct LickerActor {
    u32 flags;
    Re2RoutineState state;
    u8 pad08[5];
    u8 col_hit_id;
    u8 pad0E[0x1A];
    Re2Vec pos;
    u8 pad38[0x2E];
    s16 yaw;
    u8 pad68[8];
    RE2_PTR_CELL(void) local_mtx;
    u8 pad74[0xAC];
    RE2_BE_PAIR(u16 col_x_hi, u16 col_x);
    u8 pad124[4];
    RE2_BE_PAIR(u16 col_z_hi, u16 col_z);
    u8 pad12C[0x78];
    s32 anim_hdr;
    u8 pad1A8[2];
    u16 spawn_flags;
    u32 move_flags;
    u8 pad1B0[4];
    u16 prev_col_x;
    u16 prev_col_z;
    Chunk32 surface_mtx;
    Re2SVec surf_rot;
    u8 pad1E0[2];
    s16 vel_y;
    u8 pad1E4[4];
    Re2RoutineState anim_ctrl;
    u8 pad1EC[6];
    u16 hp;
    s16 timer_a;
    Re2I16 timer_b;
    u8 pad1F8[0xE];
    u8 prev_wall_dir;
    u8 wall_dir;
    RE2_PTR_CELL(s16) shadow_slot;
    u8 pad20C[0xC];
    s32 anim_data;
    u8 pad21C[0x18];
    RE2_PTR_CELL(Re2PartsWork) parts;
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
    Re2I8 invuln_timer;
    s16 trigger_flag;
    u8 pad272[0x2E];
    RE2_PTR_CELL(void) post_update_cb;
    u8 pad2A4[0x10];
    u8 next_wall_dir;
    s8 patrol_mode;
    s8 tongue_active;
    s8 tongue_timer;
    u16 shadow_w;
    u16 shadow_h;
    RE2_PTR_CELL(Zone) wall_box;
    RE2_PTR_CELL(Zone) climb_wall_box;
    RE2_PTR_CELL(void) target_actor;
    u16 ai_flags;
    Re2I8 atk_cooldown;
    u8 pad2CB[3];
    Re2I8 stance_mode;
    s8 alert_flag;
    s16 climb_target_x;
    u8 pad2D2[2];
    s16 climb_target_z;
    Re2I16 col_offset_x;
    RE2_FPTR_CELL(LickerExtraCbFn) extra_cb;
};

extern s32 g_player_pos;
extern RE2_PTR_CELL(LickerActor) g_actor_ptr_list[];
extern RE2_FPTR_CELL(LickerMainStateFn) k_licker_main_state_tbl[];
extern s32 g_player_actor;
extern s32 g_common_flags;
extern Chunk32 k_gte_identity_mtx;
extern u16 k_licker_hp_normal_tbl[];
extern u16 k_licker_hp_easy_tbl[];
extern u8 k_licker_init_floor_state_tbl[];
extern u8 k_licker_init_ceil_state_tbl[];
extern s32 g_licker_active_tongue_id;
extern RE2_FPTR_CELL(LickerAiStateFn) k_licker_ai_state_tbl[];
extern s32 k_licker_wall_edge_probe;
extern u8 g_game_state[];
extern Re2SVec k_licker_ceiling_drop_vec;
extern Re2SVec g_licker_surface_rot_delta;

extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern void em_util_reset_local_rot_mtx(LickerActor *);
extern void camutil_rotate_vec_y(s16, void *, void *);
extern void camutil_rotate_vec_y_mtx(s32, void *, Re2SVec *, Re2SVec *);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 skelanim_step_mtx_keyframe(void *, void *, void *, u32);
extern void actor_trigger_anim_sfx(LickerActor *);
extern s32 col_actor_vs_actor(LickerActor *, LickerActor *);
extern void col_update_actor_cylinders(LickerActor *, Re2Vec *);
extern void col_check_actor_bg(LickerActor *, s32);
extern s32 blk_path_update_enemy_route(LickerActor *, void *, u8, u8);
extern void re2_memset(void *, s32, s32);
extern void camutil_extract_euler_angles(Re2Vec *, Re2SVec *, void *, void *);
extern s32 licker_update_tongue_parts(LickerActor *);
extern void licker_set_height_aim_flags(LickerActor *, s32);
extern u32 actor_rand_u8(void);
extern void shadow_alloc_slot(void *, s32, u32, s32, void *);
extern s32 bitflag_test(void *, s32);
extern void licker_update_shadow_and_blood(void *);
extern void licker_set_floor_hitboxes(void *);
extern void licker_set_wall_hitboxes(void *);
extern void licker_pl_attack_dispatch(void *, s32, s32);
extern s32 em_util_step_anim_secondary(void *, s32, s32, s32);
extern s32 em_util_step_anim_move_surface(void *, s32, s32, s32);
extern void em_util_turn_surface_to_pos(void *, Vec32 *, s32);
extern u32 sca_get_box_edge_dir(void *, Zone *);
extern void sca_collect_entries(s32, s32, s32);
extern s32 licker_probe_surface_ahead(void *, Re2SVec *);
extern void licker_calc_climb_target(void *);
extern void licker_step_toward_climb_anchor(void *);
extern void licker_snap_to_climb_surface(void *);
extern void actor_apply_surface_vel(void *, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern s32 sca_get_box_side_coord(s32, void *);
extern u32 licker_check_wall_edge(void *, void *);
extern s32 *licker_sense_target_floor(void *);

void licker_state_ceiling_ambush(LickerActor *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->state.bytes.routine_2) {
    case LICKER_AMBUSH_INIT:
        RE2_PTR_SET(actor->wall_box, Zone, NULL);
        actor->trigger_flag = 0;
        actor->anim_ctrl.s_word = LICKER_ANIM_CEIL_WAIT;
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), FX_ONE);
        actor->stance_mode.s = 0;
        actor->vel_y = 0;
        actor->ai_flags |= 2;
        actor->spawn_flags |= LICKER_SPAWN_FLG_CEIL;
        actor->state.bytes.routine_2++;
    case LICKER_AMBUSH_WAIT:
        if (actor->trigger_flag != 0) {
            actor->stance_mode.s = 5;
            actor->anim_ctrl.s_word = LICKER_ANIM_CEIL_DETACH;
            actor->timer_a = -1;
            actor->spawn_flags &= LICKER_SPAWN_FLG_CEIL_CLR;
            actor->state.bytes.routine_2++;
        }
        break;
    case LICKER_AMBUSH_DETACH:
        actor->vel_y += LICKER_FALL_GRAVITY;
        actor->pos.vy += actor->vel_y;
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), FX_ONE) != 0) {
            actor->anim_ctrl.s_word = LICKER_ANIM_CEIL_FALL;
            actor->state.bytes.routine_2++;
        }
        break;
    case LICKER_AMBUSH_ORIENT:
        {
            Re2SVec sv = k_licker_ceiling_drop_vec;
            actor->pos.vy += LICKER_DROP_Y_OFFSET;
            camutil_rotate_vec_y_mtx(actor->yaw, RE2_PTR_GET(actor->local_mtx, void), &sv, &sv);
            RE2_PTR_GET(((Re2GameState *)g_game_state)->cur_actor_ptr, Re2Actor)->rot_y.s = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + ANGLE_22_5) & ANGLE_270;
            em_util_reset_local_rot_mtx(actor);
            actor->state.bytes.routine_2++;
        }
    case LICKER_AMBUSH_FALL:
        actor->anim_ctrl.s_word = LICKER_ANIM_CEIL_FALL;
        actor->vel_y += LICKER_FALL_GRAVITY;
        actor->pos.vy += actor->vel_y;
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), FX_ONE);
        if (actor->pos.vy + actor->vel_y + LICKER_FALL_GRAVITY >= 0) {
            actor->anim_ctrl.s_word = LICKER_ANIM_CEIL_FALL;
            actor->state.bytes.routine_2++;
        }
        break;
    case LICKER_AMBUSH_LAND:
        actor->stance_mode.s = 4;
        actor->pos.vy = 0;
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), FX_ONE) != 0) {
            actor->state.s_word = RE2_RTN_MOVE_0;
        }
        break;
    }
    actor->timer_a++;
}

void licker_update(LickerActor *actor) {
    Re2Vec v1;
    Re2Vec v2;
    Re2SVec sv1;
    Re2SVec sv2;
    Re2PartsWork *p;
    RE2_PTR_CELL(LickerActor) *wp;

    p = RE2_PTR_GET(actor->parts, Re2PartsWork);
    blk_path_update_enemy_route(actor, &g_player_pos, 0, 0);
    if (((Re2GameState *)g_game_state)->scenario_flags & LICKER_SYS_FLG_PAUSED) {
        return;
    }

    *(u32 *)&g_licker_surface_rot_delta = 0;
    g_licker_surface_rot_delta.vz = 0;

    if (actor->invuln_timer.u & BIT_MASK_7) {
        actor->invuln_timer.u--;
    }
    if (actor->atk_cooldown.u != 0) {
        actor->atk_cooldown.u--;
    }

    RE2_FPTR_GET(k_licker_main_state_tbl[actor->state.bytes.routine_0], LickerMainStateFn)(actor, actor->anim_hdr, actor->anim_data);
    licker_set_height_aim_flags(actor, actor->stance_mode.u);

    if (g_licker_surface_rot_delta.vx != 0 || g_licker_surface_rot_delta.vy != 0 || g_licker_surface_rot_delta.vz != 0) {
        camutil_extract_euler_angles(&actor->pos, &actor->surf_rot, &actor->surface_mtx, &g_licker_surface_rot_delta);
        actor->surf_rot.vx = (actor->surf_rot.vx + LICKER_SURF_SNAP_HALF) & ~BIT_MASK_7;
        actor->surf_rot.vy = (actor->surf_rot.vy + LICKER_SURF_SNAP_HALF) & ~BIT_MASK_7;
        actor->surf_rot.vz = (actor->surf_rot.vz + LICKER_SURF_SNAP_HALF) & ~BIT_MASK_7;
        gte_rot_matrix_yxz(&actor->surf_rot, RE2_PTR_GET(actor->local_mtx, void));
    }

    licker_update_tongue_parts(actor);
    if (!(actor->ai_flags & 4)) {
        actor_trigger_anim_sfx(actor);
    }
    if (RE2_FPTR_GET(actor->extra_cb, LickerExtraCbFn) != NULL) {
        RE2_FPTR_GET(actor->extra_cb, LickerExtraCbFn)(actor);
    }

    v1.vx = p[0].world_x.w;
    v1.vy = p[0].world_y.w;
    v1.vz = p[0].world_z.w;
    col_update_actor_cylinders(actor, &v1);

    actor->col_hit_id = INVALID_IDX_U8;
    for (wp = g_actor_ptr_list; wp != RE2_PTR_GET(((Re2GameState *)g_game_state)->enemy_list_end, RE2_PTR_CELL(LickerActor)); wp++) {
        if (actor != RE2_PTR_GET(*wp, LickerActor) && (RE2_PTR_GET(*wp, LickerActor)->flags & 1)) {
            col_actor_vs_actor(RE2_PTR_GET(*wp, LickerActor), actor);
        }
    }

    re2_memset(&sv2, 0, 8);
    sv2.vx = actor->col_offset_x.u;
    sv1 = sv2;
    camutil_rotate_vec_y(actor->yaw, &sv1, &sv1);

    v2.vx = p[1].world_x.w + sv1.vx;
    v2.vy = p[1].world_y.w + sv1.vy;
    v2.vz = p[1].world_z.w + sv1.vz;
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

void licker_init(LickerActor *actor, s32 anim_hdr, void *anim_data) {
    Re2PartsWork *part;

    actor->dmg_flags = 0;
    actor->invuln_timer.s = 0;
    actor->dmg_y = 0;
    actor->dmg_x = 0;
    RE2_PTR_SET(((Re2GameState *)g_game_state)->pl_attack_cb, void, (void *)&licker_pl_attack_dispatch);
    actor->anim_ctrl.s_word = LICKER_ANIM_INIT;
    skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), anim_data, LICKER_ANIM_STEP_FAST);
    actor->head_part_idx = 8;
    actor->status_flags = 0;
    actor->flags |= LICKER_BE_FLG_INIT;

    part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[8];
    part->cur_rot_z = LICKER_HEAD_HB_Z;
    part->ang_vel_x = LICKER_HEAD_HB_W;
    part->ik_limit_c = LICKER_HEAD_HB_H;
    part->col_ofs_x = 0;
    part->vel_y = 0;
    part->ik_limit_d = LICKER_HEAD_HB_D;

    part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[22];
    part->flags = 0;
    RE2_PTR_SET(part->parent_mtx, void, RE2_PTR_GET(actor->parts, Re2PartsWork)[8].world_mtx);
    RE2_PTR_SET(part->parent_part, void, &RE2_PTR_GET(actor->parts, Re2PartsWork)[8]);
    part->local_tx = 0;
    part->local_ty = 0;
    part->local_tz = 0;
    part->rot_x = ANGLE_90;
    part->rot_y_5a = 0;
    part->rot_z = ANGLE_90;
    gte_rot_matrix_yxz(&part->rot_x, part->local_mtx);

    g_licker_active_tongue_id = 0;
    if (((Re2GameState *)g_game_state)->sys_flags & LICKER_GAME_FLG_EASY) {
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

    actor->surf_rot.vz = 0;
    actor->surf_rot.vy = 0;
    actor->surf_rot.vx = 0;
    actor->surface_mtx = k_gte_identity_mtx;
    RE2_PTR_SET(actor->target_actor, void, &g_player_actor);
    actor->shadow_w = LICKER_SHADOW_W;
    actor->shadow_h = LICKER_SHADOW_H;
    actor->col_offset_x.s = -LICKER_COL_OFS_X;
    actor->state.s_word = RE2_RTN_MOVE_0;
    actor->timer_b.s = 0;
    actor->timer_a = 0;
    RE2_PTR_SET(actor->wall_box, Zone, NULL);
    actor->patrol_mode = 0;
    actor->ai_flags = 0;
    actor->atk_cooldown.s = 0;
    actor->tongue_active = 0;
    actor->tongue_timer = 0;
    actor->alert_flag = 0;
    RE2_FPTR_SET(actor->extra_cb, LickerExtraCbFn, NULL);
    actor->flags &= ~LICKER_BE_FLG_CLR_INIT;

    if (actor->spawn_flags & LICKER_SPAWN_FLG_CEIL) {
        actor->state.bytes.routine_1 = k_licker_init_ceil_state_tbl[actor->spawn_flags & BIT_MASK_4];
    } else {
        actor->state.bytes.routine_1 = k_licker_init_floor_state_tbl[actor->spawn_flags & BIT_MASK_4];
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
        shadow_alloc_slot(&actor->shadow_slot, 0, tmp, 0, &RE2_PTR_GET(actor->parts, Re2PartsWork)[2].world_x.w);
    }
    *RE2_PTR_GET(actor->shadow_slot, s16) = LICKER_SHADOW_OFS;

    part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[0];
    part->world_x.w = actor->pos.vx;
    part->world_y.w = actor->pos.vy;
    part->world_z.w = actor->pos.vz;

    part = &RE2_PTR_GET(actor->parts, Re2PartsWork)[1];
    part->world_x.w = actor->pos.vx;
    part->world_y.w = actor->pos.vy;
    part->world_z.w = actor->pos.vz;

    RE2_PTR_SET(actor->post_update_cb, void, (void *)&licker_update_shadow_and_blood);
}

void licker_ai_dispatch(LickerActor *actor, s32 anim_hdr, s32 anim_data) {
    RE2_FPTR_GET(k_licker_ai_state_tbl[actor->state.bytes.routine_1], LickerAiStateFn)(actor, anim_hdr, anim_data);
}

void licker_state_climb_wall(LickerActor *actor) {
    Re2SVec probe_vec = k_licker_ceiling_drop_vec;
    Vec32 target_pos;
    Re2GameState *gs;
    RE2_PTR_CELL(Zone) *zp;
    s32 dist;
    s32 best;

    best = S32_MAX_VAL;
    gs = (Re2GameState *)g_game_state;
    switch (actor->state.bytes.routine_2) {
    case LICKER_CLIMB_INIT:
        actor->anim_ctrl.sbytes.routine_0 = 1;
        actor->state.bytes.routine_2++;
    case LICKER_CLIMB_TURN_UP:
        if (!(actor->ai_flags & 2)) {
            actor->state.bytes.routine_2 += em_util_step_anim_secondary(actor, 6, LICKER_ANIM_INTERP_DEFAULT, 0);
            break;
        }
        actor->state.bytes.routine_2++;
    case LICKER_CLIMB_FIND_WALL:
        actor->stance_mode.s = 4;
        actor->ai_flags |= 2;
        sca_collect_entries(BIT_MASK_4, LICKER_SCA_WALL_HEIGHT, -1);
        zp = (RE2_PTR_CELL(Zone) *)&gs->sca_hit_box;
        do {
            s32 d;
            switch ((u16)sca_get_box_edge_dir(&actor->pos.vx, RE2_PTR_GET(*zp, Zone))) {
            case DIR_EAST:
                d = actor->pos.vx - (RE2_PTR_GET(*zp, Zone)->x + RE2_PTR_GET(*zp, Zone)->w);
                if (d < 0) d = -d;
                dist = d;
                break;
            case DIR_SOUTH:
                d = RE2_PTR_GET(*zp, Zone)->z - actor->pos.vz;
                if (d < 0) d = -d;
                dist = d;
                break;
            case DIR_WEST:
                d = RE2_PTR_GET(*zp, Zone)->x - actor->pos.vx;
                if (d < 0) d = -d;
                dist = d;
                break;
            case DIR_NORTH:
                d = actor->pos.vz - (RE2_PTR_GET(*zp, Zone)->z + RE2_PTR_GET(*zp, Zone)->h);
                if (d < 0) d = -d;
                dist = d;
                break;
            }
            if (dist < best) {
                best = dist;
                RE2_PTR_SET(actor->climb_wall_box, Zone, RE2_PTR_GET(*zp, Zone));
            }
            do { do { do { zp++; } while (0); } while (0); } while (0);
        } while (RE2_PTR_GET(*zp, Zone) != NULL);
        actor->climb_target_x = RE2_PTR_GET(actor->climb_wall_box, Zone)->x + (RE2_PTR_GET(actor->climb_wall_box, Zone)->w >> 1);
        actor->climb_target_z = RE2_PTR_GET(actor->climb_wall_box, Zone)->z + (RE2_PTR_GET(actor->climb_wall_box, Zone)->h >> 1);
        actor->anim_ctrl.sbytes.routine_1 = 1;
        actor->timer_a = 0;
        actor->state.bytes.routine_2++;
    case LICKER_CLIMB_APPROACH_WALL:
        target_pos.x = actor->climb_target_x;
        target_pos.y = actor->pos.vy;
        target_pos.z = actor->climb_target_z;
        em_util_turn_surface_to_pos(actor, &target_pos, LICKER_CLIMB_TURN_SPEED);
        if (actor->move_flags & 1) {
            actor->timer_b.u++;
        }
        if (actor->timer_a >= LICKER_CLIMB_TIMEOUT) {
            actor->state.word = RE2_RTN_MOVE_0;
        }
        if (licker_probe_surface_ahead(actor, &probe_vec) != 0) {
            licker_calc_climb_target(actor);
            actor->ai_flags |= LICKER_AI_FLG_CLIMBING;
            actor->flags |= 4;
            actor->state.bytes.routine_2++;
        }
        em_util_step_anim_move_surface(actor, 0, LICKER_ANIM_INTERP_DEFAULT, 0);
        break;
    case LICKER_CLIMB_MOUNT_WALL:
        if (em_util_step_anim_secondary(actor, LICKER_ANIM_ID_MOUNT, LICKER_ANIM_INTERP_DEFAULT, 0) != 0) {
            licker_snap_to_climb_surface(actor);
            actor->ai_flags &= LICKER_AI_FLG_MOUNT_WALL_CLR;
            actor->state.bytes.routine_2++;
        } else {
            licker_step_toward_climb_anchor(actor);
        }
        break;
    case LICKER_CLIMB_ASCEND_WALL:
        if (licker_probe_surface_ahead(actor, &probe_vec) != 0) {
            actor->stance_mode.s = 1;
            actor->flags &= ~4;
            actor->ai_flags &= LICKER_AI_FLG_ACTIVE_CLR;
            licker_calc_climb_target(actor);
            actor->state.bytes.routine_2++;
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
    Re2SVec corner_ofs;
    s32 res;

    switch (actor->state.bytes.routine_2) {
    case LICKER_WALL_CRAWL_INIT:
        actor->anim_ctrl.s_word = LICKER_ANIM_WALL_CRAWL;
        actor->stance_mode.s = 4;
        actor->state.bytes.routine_2 = 1;
        actor->ai_flags |= 2;
    case LICKER_WALL_CRAWL_MOVE:
        res = licker_check_wall_edge(actor, &k_licker_wall_edge_probe);
        if (licker_sense_target_floor(actor) != NULL || (res & LICKER_WALL_EDGE_DROP_FLAG)) {
            actor->state.s_word = LICKER_RTN_WALL_ALERT;
            return;
        }
        if (res >= 0) {
            actor->flags |= 4;
            if (res & LICKER_WALL_EDGE_INNER_FLAG) {
                actor->state.bytes.routine_2 = 5;
                goto case5;
            }
            actor->state.bytes.routine_2 = 3;
            actor->next_wall_dir = res;
            goto case3;
        }
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), 0);
        skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_FAST);
        actor_apply_surface_vel(actor, 0, 0);
        break;
    case LICKER_WALL_CRAWL_OUTER_CORNER_GO:
    case3:
        actor->anim_ctrl.s_word = LICKER_ANIM_OUTER_CORNER;
        actor->state.bytes.routine_2 = 4;
    case LICKER_WALL_CRAWL_OUTER_CORNER:
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_FAST) != 0) {
            g_licker_surface_rot_delta.vy = (actor->prev_wall_dir - actor->wall_dir) * ANGLE_90;
            g_licker_surface_rot_delta.vy += (actor->prev_wall_dir - actor->next_wall_dir) * ANGLE_90;
            corner_ofs.vx = LICKER_OUTER_CORNER_OFS;
            corner_ofs.vz = 0;
            camutil_rotate_vec_y(g_licker_surface_rot_delta.vy + (actor->prev_wall_dir * ANGLE_90), &corner_ofs, &corner_ofs);
            if (actor->next_wall_dir & 1) {
                actor->pos.vx += corner_ofs.vx;
                actor->pos.vz = sca_get_box_side_coord(actor->next_wall_dir, RE2_PTR_GET(actor->wall_box, void));
            } else {
                actor->pos.vz += corner_ofs.vz;
                actor->pos.vx = sca_get_box_side_coord(actor->next_wall_dir, RE2_PTR_GET(actor->wall_box, void));
            }
            actor->ai_flags |= LICKER_AI_FLG_SKIP_BG_SNAP;
            actor->state.bytes.routine_2 = 0;
            actor->wall_dir = actor->next_wall_dir;
            actor->flags &= ~4;
        }
        break;
    case LICKER_WALL_CRAWL_INNER_CORNER_GO:
    case5:
        actor->anim_ctrl.s_word = LICKER_ANIM_INNER_CORNER;
        actor->state.bytes.routine_2 = 6;
    case LICKER_WALL_CRAWL_INNER_CORNER:
        if (skelanim_step_mtx_keyframe(actor, RE2_PTR(void, anim_hdr), RE2_PTR(void, anim_data), LICKER_ANIM_STEP_FAST) != 0) {
            g_licker_surface_rot_delta.vy = (actor->prev_wall_dir - actor->wall_dir) * ANGLE_90;
            corner_ofs.vx = LICKER_INNER_CORNER_OFS;
            corner_ofs.vz = 0;
            camutil_rotate_vec_y(g_licker_surface_rot_delta.vy + (actor->prev_wall_dir * ANGLE_90), &corner_ofs, &corner_ofs);
            actor->wall_dir = (actor->wall_dir + (g_licker_surface_rot_delta.vy >> 10)) & 3;
            if (actor->wall_dir & 1) {
                actor->pos.vx += corner_ofs.vx;
                actor->pos.vz = sca_get_box_side_coord(actor->wall_dir, RE2_PTR_GET(actor->wall_box, void));
            } else {
                actor->pos.vz += corner_ofs.vz;
                actor->pos.vx = sca_get_box_side_coord(actor->wall_dir, RE2_PTR_GET(actor->wall_box, void));
            }
            actor->state.bytes.routine_2 = 0;
            actor->flags &= ~4;
        }
        break;
    }
}
