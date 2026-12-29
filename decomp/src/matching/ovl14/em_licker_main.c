/* Merged Pure-C TU: ovl14/ovl14_mod_03 (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_enums.h"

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
    Player *cur_enemy;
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
    LickerPartPos *parts;
    u8 pad238[0x37];
    u8 invuln_timer;
    u8 pad270[0x58];
    u16 ai_flags;
    u8 atk_cooldown;
    u8 pad2CB[0x3];
    u8 stance_mode;
    u8 pad2CF[0x7];
    u16 col_offset_x;
    void (*extra_cb)(LickerUpdateActor *);
};
typedef struct {
    u8 pad0[0x1828C];
    LickerUpdateActor **actor_list_end;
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
        void *pl_attack_cb;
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
    Zone *wall_box;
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
    Zone *sca_zone_ptrs[1];
} LickerClimbGameState;

extern s32 g_player_pos;
extern LickerUpdateActor *g_actor_ptr_list[];
extern void (*k_licker_main_state_tbl[])(LickerUpdateActor *, s32, s32);
extern s32 g_player_actor;
extern s32 g_common_flags;
extern Chunk32 k_gte_identity_mtx;
extern u16 k_licker_hp_normal_tbl[];
extern u16 k_licker_hp_easy_tbl[];
extern u8 k_licker_init_floor_state_tbl[];
extern u8 k_licker_init_ceil_state_tbl[];
extern s32 g_licker_active_tongue_id;
extern s32 k_licker_ai_state_tbl;
extern s32 k_licker_wall_edge_probe;

extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern void em_util_reset_local_rot_mtx(LickerAmbushActor *);
extern void camutil_rotate_vec_y_mtx(s32, s32, SVECTOR *, SVECTOR *);
extern void actor_trigger_anim_sfx(LickerUpdateActor *);
extern void col_actor_vs_actor(LickerUpdateActor *, LickerUpdateActor *);
extern void col_update_actor_cylinders(LickerUpdateActor *, VECTOR *);
extern void col_check_actor_bg(LickerUpdateActor *, s32);
extern void blk_path_update_enemy_route(LickerUpdateActor *, void *, s32, s32);
extern void re2_memset(void *, s32, s32);
extern void camutil_extract_euler_angles(VECTOR *, LickerRotVec *, void *, LickerRotVec *);
extern void licker_update_tongue_parts(LickerUpdateActor *);
extern void licker_set_height_aim_flags(LickerUpdateActor *, s32);
extern u32 actor_rand_u8(void);
extern void shadow_alloc_slot(void *, s32, u32, s32, void *);
extern s32 bitflag_test(void *, s32);
extern void licker_update_shadow_and_blood(void);
extern void licker_set_floor_hitboxes(void *);
extern void licker_set_wall_hitboxes(void *);
extern void licker_pl_attack_dispatch(void);
extern s32 em_util_step_anim_secondary(void *, s32, s32, s32);
extern void em_util_step_anim_move_surface(void *, s32, s32, s32);
extern void em_util_turn_surface_to_pos(void *, Vec32 *, s32);
extern u32 sca_get_box_edge_dir(void *, Zone *);
extern void sca_collect_entries(s32, s32, s32);
extern s32 licker_probe_surface_ahead(void *, SVec *);
extern void licker_calc_climb_target(void *);
extern void licker_step_toward_climb_anchor(void *);
extern void licker_snap_to_climb_surface(void *);
extern void actor_apply_surface_vel(void *, s32, s32);
extern s32 actor_extract_anim_root_delta();
extern s32 sca_get_box_side_coord(s32, void *);
extern s32 licker_check_wall_edge();
extern s32 *licker_sense_target_floor(void *);

void licker_state_ceiling_ambush(LickerAmbushActor *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_mtx_keyframe(LickerAmbushActor *, s32, s32, s32);
    extern GState g_game_state;
    extern SVECTOR k_licker_ceiling_drop_vec;

    switch (arg0->state.parts.sub_state) {
    case LICKER_AMBUSH_INIT:
        arg0->wall_box = 0;
        arg0->trigger_flag = 0;
        arg0->anim_ctrl = 0x03000000;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        arg0->stance_mode = 0;
        arg0->vel_y = 0;
        arg0->ai_flags |= 2;
        arg0->spawn_flags |= 0x4000;
        arg0->state.parts.sub_state++;
    case LICKER_AMBUSH_WAIT:
        if (arg0->trigger_flag != 0) {
            arg0->stance_mode = 5;
            arg0->anim_ctrl = 0x12000000;
            arg0->timer_a = -1;
            arg0->spawn_flags &= 0xBFFF;
            arg0->state.parts.sub_state++;
        }
        break;
    case LICKER_AMBUSH_DETACH:
        arg0->vel_y += 0x48;
        arg0->pos_y += arg0->vel_y;
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->anim_ctrl = 0x13000000;
            arg0->state.parts.sub_state++;
        }
        break;
    case LICKER_AMBUSH_ORIENT:
        {
            SVECTOR sv = k_licker_ceiling_drop_vec;
            arg0->pos_y += 0xA8C;
            camutil_rotate_vec_y_mtx(arg0->yaw, arg0->local_mtx, &sv, &sv);
            g_game_state.cur_enemy->yaw = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00;
            em_util_reset_local_rot_mtx(arg0);
            arg0->state.parts.sub_state++;
        }
    case LICKER_AMBUSH_FALL:
        arg0->anim_ctrl = 0x13000000;
        arg0->vel_y += 0x48;
        arg0->pos_y += arg0->vel_y;
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000);
        if (arg0->pos_y + arg0->vel_y + 0x48 >= 0) {
            arg0->anim_ctrl = 0x13000000;
            arg0->state.parts.sub_state++;
        }
        break;
    case LICKER_AMBUSH_LAND:
        arg0->stance_mode = 4;
        arg0->pos_y = 0;
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x1000) != 0) {
            arg0->state.word = 0x01000000;
        }
        break;
    }
    arg0->timer_a++;
}

void licker_update(LickerUpdateActor *arg0) {
    extern void gte_rot_matrix_yxz(LickerRotVec *, s32);
    extern void camutil_rotate_vec_y(s32, LickerRotVec *, LickerRotVec *);
    extern LickerUpdateGameState g_game_state;
    extern LickerRotVec g_licker_surface_rot_delta;

    VECTOR v1;
    VECTOR v2;
    LickerRotVec sv1;
    LickerRotVec sv2;
    LickerPartPos *p;
    LickerUpdateActor **wp;

    p = arg0->parts;
    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (g_game_state.system_flags & 0x20000000) {
        return;
    }

    *(u32 *)&g_licker_surface_rot_delta = 0;
    g_licker_surface_rot_delta.vz = 0;

    if (arg0->invuln_timer & 0x7F) {
        arg0->invuln_timer--;
    }
    if (arg0->atk_cooldown != 0) {
        arg0->atk_cooldown--;
    }

    k_licker_main_state_tbl[arg0->main_state](arg0, arg0->anim_hdr, arg0->anim_data);
    licker_set_height_aim_flags(arg0, arg0->stance_mode);

    if (g_licker_surface_rot_delta.vx != 0 || g_licker_surface_rot_delta.vy != 0 || g_licker_surface_rot_delta.vz != 0) {
        camutil_extract_euler_angles(&arg0->pos, &arg0->surf_rot, arg0->surface_mtx, &g_licker_surface_rot_delta);
        arg0->surf_rot.vx = (arg0->surf_rot.vx + 0x40) & ~0x7F;
        arg0->surf_rot.vy = (arg0->surf_rot.vy + 0x40) & ~0x7F;
        arg0->surf_rot.vz = (arg0->surf_rot.vz + 0x40) & ~0x7F;
        gte_rot_matrix_yxz(&arg0->surf_rot, arg0->local_mtx);
    }

    licker_update_tongue_parts(arg0);
    if (!(arg0->ai_flags & 4)) {
        actor_trigger_anim_sfx(arg0);
    }
    if (arg0->extra_cb != NULL) {
        arg0->extra_cb(arg0);
    }

    v1.vx = p->root_x;
    v1.vy = p->root_y;
    v1.vz = p->root_z;
    col_update_actor_cylinders(arg0, &v1);

    arg0->col_hit_id = 0xFF;
    for (wp = g_actor_ptr_list; wp != g_game_state.actor_list_end; wp++) {
        if (arg0 != *wp && ((*wp)->flags & 1)) {
            col_actor_vs_actor(*wp, arg0);
        }
    }

    re2_memset(&sv2, 0, 8);
    sv2.vx = arg0->col_offset_x;
    sv1 = sv2;
    camutil_rotate_vec_y(arg0->yaw, &sv1, &sv1);

    v2.vx = p->body_x + sv1.vx;
    v2.vy = p->body_y + sv1.vy;
    v2.vz = p->body_z + sv1.vz;
    col_update_actor_cylinders(arg0, &v2);

    if (arg0->ai_flags & 0x100) {
        arg0->ai_flags &= 0xFEFF;
        arg0->prev_col_x = arg0->col_x;
        arg0->prev_col_z = arg0->col_z;
    } else {
        col_check_actor_bg(arg0, 0x400);
    }

    col_update_actor_cylinders(arg0, &v1);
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
    void *parent_mtx;
    u8 pad68[0xC4];
    void *parent_part;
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
    s16 *shadow_slot;
    u8 pad20C[0x28];
    LickerModelPart *parts;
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
    void *post_update_cb;
    u8 pad2A4[0x10];
    u8 next_wall_dir;
    s8 patrol_mode;
    s8 tongue_active;
    s8 tongue_timer;
    u16 shadow_w;
    u16 shadow_h;
    void *wall_box;
    u8 pad2C0[4];
    void *target_actor;
    u16 ai_flags;
    s8 atk_cooldown;
    u8 pad2CB[3];
    s8 stance_mode;
    s8 alert_flag;
    u8 pad2D0[6];
    s16 col_offset_x;
    s32 extra_cb;
} LickerActor;

void licker_init(LickerActor *arg0, s32 arg1, void *arg2) {
    extern void gte_rot_matrix_yxz(void *, void *);
    extern void skelanim_step_mtx_keyframe(void *, s32, void *, s32);
    extern GameState g_game_state;
    extern LickerInitRotVec g_licker_surface_rot_delta;

    LickerModelPart *part;

    arg0->dmg_flags = 0;
    arg0->invuln_timer = 0;
    arg0->dmg_y = 0;
    arg0->dmg_x = 0;
    g_game_state.s18000.pl_attack_cb = (void *)&licker_pl_attack_dispatch;
    arg0->anim_ctrl = 0x01000000;
    skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
    arg0->head_part_idx = 8;
    arg0->status_flags = 0;
    arg0->flags |= 0x02000000;

    part = &arg0->parts[8];
    part->hb_z = 0x60;
    part->hb_w = 0x60;
    part->hb_h = 0x200;
    part->hb_x = 0;
    part->hb_y = 0;
    part->hb_d = 0x138;

    part = &arg0->parts[22];
    part->flags = 0;
    part->parent_mtx = arg0->parts[8].world_mtx;
    part->parent_part = &arg0->parts[8];
    part->trans_x = 0;
    part->trans_y = 0;
    part->trans_z = 0;
    part->rot_x = 0x400;
    part->rot_y = 0;
    part->rot_z = 0x400;
    gte_rot_matrix_yxz(&part->rot_x, part->local_mtx);

    g_licker_active_tongue_id = 0;
    if (g_game_state.s18000.game_flags & 0x20) {
        arg0->hp = k_licker_hp_easy_tbl[actor_rand_u8() & 0xF];
        if (bitflag_test(&g_common_flags, 0xA4) != 0) {
            arg0->hp -= 0x14;
        }
    } else {
        arg0->hp = k_licker_hp_normal_tbl[actor_rand_u8() & 0xF];
        if (bitflag_test(&g_common_flags, 0xA4) != 0) {
            arg0->hp -= 0xA;
        }
    }

    arg0->surf_rot_z = 0;
    arg0->surf_rot_y = 0;
    arg0->surf_rot_x = 0;
    arg0->surface_mtx = k_gte_identity_mtx;
    arg0->target_actor = &g_player_actor;
    arg0->shadow_w = 0x44C;
    arg0->shadow_h = 0x352;
    arg0->col_offset_x = -0x1F4;
    arg0->state.word = 0x01000000;
    arg0->timer_b = 0;
    arg0->timer_a = 0;
    arg0->wall_box = NULL;
    arg0->patrol_mode = 0;
    arg0->ai_flags = 0;
    arg0->atk_cooldown = 0;
    arg0->tongue_active = 0;
    arg0->tongue_timer = 0;
    arg0->alert_flag = 0;
    arg0->extra_cb = 0;
    arg0->flags &= ~0xA;

    if (arg0->spawn_flags & 0x4000) {
        arg0->state.parts.sub_mode = k_licker_init_ceil_state_tbl[arg0->spawn_flags & 0xF];
    } else {
        arg0->state.parts.sub_mode = k_licker_init_floor_state_tbl[arg0->spawn_flags & 0xF];
    }

    g_licker_surface_rot_delta.vz = 0;
    g_licker_surface_rot_delta.vy = 0;
    g_licker_surface_rot_delta.vx = 0;

    switch ((arg0->spawn_flags >> 8) & 0xF) {
    case LICKER_SURFACE_FLOOR:
        licker_set_floor_hitboxes(arg0);
        break;
    case LICKER_SURFACE_WALL_EAST:
        g_licker_surface_rot_delta.vz = 0x400;
        arg0->wall_dir = 0;
        arg0->flags |= 8;
        licker_set_wall_hitboxes(arg0);
        break;
    case LICKER_SURFACE_WALL_WEST:
        g_licker_surface_rot_delta.vz = -0x400;
        arg0->wall_dir = 2;
        licker_set_wall_hitboxes(arg0);
        arg0->flags |= 8;
        break;
    case LICKER_SURFACE_WALL_NORTH:
        g_licker_surface_rot_delta.vx = -0x400;
        arg0->wall_dir = 3;
        licker_set_wall_hitboxes(arg0);
        arg0->flags |= 8;
        break;
    case LICKER_SURFACE_WALL_SOUTH:
        g_licker_surface_rot_delta.vx = 0x400;
        arg0->wall_dir = 1;
        licker_set_wall_hitboxes(arg0);
        arg0->flags |= 8;
        break;
    case LICKER_SURFACE_CEILING:
        g_licker_surface_rot_delta.vx = 0x800;
        g_licker_surface_rot_delta.vy = 0x800;
        licker_set_floor_hitboxes(arg0);
        break;
    }

    {
        u32 tmp = arg0->shadow_w | (arg0->shadow_h << 16);
        arg0->flags = (arg0->flags & 0xE3FFFFFF) | 0x0C000000;
        shadow_alloc_slot(&arg0->shadow_slot, 0, tmp, 0, &arg0->parts[2].pos_x);
    }
    *arg0->shadow_slot = 0xFA;

    part = &arg0->parts[0];
    part->pos_x = arg0->pos_x;
    part->pos_y = arg0->pos_y;
    part->pos_z = arg0->pos_z;

    part = &arg0->parts[1];
    part->pos_x = arg0->pos_x;
    part->pos_y = arg0->pos_y;
    part->pos_z = arg0->pos_z;

    arg0->post_update_cb = (void *)&licker_update_shadow_and_blood;
}

void licker_ai_dispatch(void *arg0) {
    ((s32 (*)()) (&k_licker_ai_state_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void licker_state_climb_wall(LickerClimbActor *arg0) {
    extern LickerClimbGameState g_game_state;
    extern SVec k_licker_ceiling_drop_vec;

    SVec sp10 = k_licker_ceiling_drop_vec;
    Vec32 sp18;
    Zone **zp;
    s32 dist;
    s32 best;

    best = 0x7FFFFFFF;
    zp = (Zone **)&g_game_state;
    switch (arg0->state.b.sub_state) {
    case LICKER_CLIMB_INIT:
        arg0->anim_id = 1;
        arg0->state.b.sub_state++;
    case LICKER_CLIMB_TURN_UP:
        if (!(arg0->ai_flags & 2)) {
            arg0->state.b.sub_state += em_util_step_anim_secondary(arg0, 6, 0xF, 0);
            break;
        }
        arg0->state.b.sub_state++;
    case LICKER_CLIMB_FIND_WALL:
        arg0->stance_mode = 4;
        arg0->ai_flags |= 2;
        sca_collect_entries(0xF, 0x200, -1);
        zp = (Zone **)((u8 *)zp + 0x199B8);
        do {
            s32 d;
            switch ((u16)sca_get_box_edge_dir(&arg0->pos_x, *zp)) {
            case DIR_EAST:
                d = arg0->pos_x - ((*zp)->x + (*zp)->w);
                if (d < 0) d = -d;
                dist = d;
                break;
            case DIR_SOUTH:
                d = (*zp)->z - arg0->pos_z;
                if (d < 0) d = -d;
                dist = d;
                break;
            case DIR_WEST:
                d = (*zp)->x - arg0->pos_x;
                if (d < 0) d = -d;
                dist = d;
                break;
            case DIR_NORTH:
                d = arg0->pos_z - ((*zp)->z + (*zp)->h);
                if (d < 0) d = -d;
                dist = d;
                break;
            }
            if (dist < best) {
                best = dist;
                arg0->wall_box = *zp;
            }
            do { do { do { zp++; } while (0); } while (0); } while (0);
        } while (*zp != NULL);
        arg0->climb_target_x = arg0->wall_box->x + (arg0->wall_box->w >> 1);
        arg0->climb_target_z = arg0->wall_box->z + (arg0->wall_box->h >> 1);
        arg0->anim_frame = 1;
        arg0->timer_a = 0;
        arg0->state.b.sub_state++;
    case LICKER_CLIMB_APPROACH_WALL:
        sp18.x = arg0->climb_target_x;
        sp18.y = arg0->pos_y;
        sp18.z = arg0->climb_target_z;
        em_util_turn_surface_to_pos(arg0, &sp18, 0x40);
        if (arg0->move_flags & 1) {
            arg0->timer_b++;
        }
        if (arg0->timer_a >= 0xB4) {
            arg0->state.word = 0x01000000;
        }
        if (licker_probe_surface_ahead(arg0, &sp10) != 0) {
            licker_calc_climb_target(arg0);
            arg0->ai_flags |= 0xC0;
            arg0->flags |= 4;
            arg0->state.b.sub_state++;
        }
        em_util_step_anim_move_surface(arg0, 0, 0xF, 0);
        break;
    case LICKER_CLIMB_MOUNT_WALL:
        if (em_util_step_anim_secondary(arg0, 0x11, 0xF, 0) != 0) {
            licker_snap_to_climb_surface(arg0);
            arg0->ai_flags &= 0xFFBF;
            arg0->state.b.sub_state++;
        } else {
            licker_step_toward_climb_anchor(arg0);
        }
        break;
    case LICKER_CLIMB_ASCEND_WALL:
        if (licker_probe_surface_ahead(arg0, &sp10) != 0) {
            arg0->stance_mode = 1;
            arg0->flags &= ~4;
            arg0->ai_flags &= 0xFFFD;
            licker_calc_climb_target(arg0);
            arg0->state.b.sub_state++;
        }
        em_util_step_anim_move_surface(arg0, 0, 0xF, 0);
        break;
    case LICKER_CLIMB_MOUNT_CEILING:
        if (em_util_step_anim_secondary(arg0, 0x11, 0xF, 0) != 0) {
            licker_snap_to_climb_surface(arg0);
            arg0->state.word = 0x01150000;
            arg0->ai_flags &= 0xFF7F;
        } else {
            licker_step_toward_climb_anchor(arg0);
        }
        break;
    }
}

void licker_state_wall_crawl(LickerActor *arg0, s32 arg1, s32 arg2) {
    extern void camutil_rotate_vec_y(s16, void *, void *);
    extern s32 skelanim_step_mtx_keyframe();
    extern SVECTOR g_licker_surface_rot_delta;

    SVECTOR sp10;
    s32 res;

    switch (arg0->state.parts.sub_state) {
    case LICKER_WALL_CRAWL_INIT:
        arg0->anim_ctrl = 0x01000F00;
        arg0->stance_mode = 4;
        arg0->state.parts.sub_state = 1;
        arg0->ai_flags |= 2;
    case LICKER_WALL_CRAWL_MOVE:
        res = licker_check_wall_edge(arg0, &k_licker_wall_edge_probe);
        if (licker_sense_target_floor(arg0) != NULL || (res & 0x20000000)) {
            arg0->state.word = 0x010D0000;
            return;
        }
        if (res >= 0) {
            arg0->flags |= 4;
            if (res & 0x40000000) {
                arg0->state.parts.sub_state = 5;
                goto case5;
            }
            arg0->state.parts.sub_state = 3;
            arg0->next_wall_dir = res;
            goto case3;
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_surface_vel(arg0, 0, 0);
        break;
    case LICKER_WALL_CRAWL_OUTER_CORNER_GO:
    case3:
        arg0->anim_ctrl = 0x11000F00;
        arg0->state.parts.sub_state = 4;
    case LICKER_WALL_CRAWL_OUTER_CORNER:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            g_licker_surface_rot_delta.vy = (arg0->prev_wall_dir - arg0->wall_dir) * 0x400;
            g_licker_surface_rot_delta.vy += (arg0->prev_wall_dir - arg0->next_wall_dir) * 0x400;
            sp10.vx = 0x69D;
            sp10.vz = 0;
            camutil_rotate_vec_y(g_licker_surface_rot_delta.vy + (arg0->prev_wall_dir * 0x400), &sp10, &sp10);
            if (arg0->next_wall_dir & 1) {
                arg0->pos_x += sp10.vx;
                arg0->pos_z = sca_get_box_side_coord(arg0->next_wall_dir, arg0->wall_box);
            } else {
                arg0->pos_z += sp10.vz;
                arg0->pos_x = sca_get_box_side_coord(arg0->next_wall_dir, arg0->wall_box);
            }
            arg0->ai_flags |= 0x100;
            arg0->state.parts.sub_state = 0;
            arg0->wall_dir = arg0->next_wall_dir;
            arg0->flags &= ~4;
        }
        break;
    case LICKER_WALL_CRAWL_INNER_CORNER_GO:
    case5:
        arg0->anim_ctrl = 0x10000F00;
        arg0->state.parts.sub_state = 6;
    case LICKER_WALL_CRAWL_INNER_CORNER:
        if (skelanim_step_mtx_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            g_licker_surface_rot_delta.vy = (arg0->prev_wall_dir - arg0->wall_dir) * 0x400;
            sp10.vx = 0x670;
            sp10.vz = 0;
            camutil_rotate_vec_y(g_licker_surface_rot_delta.vy + (arg0->prev_wall_dir * 0x400), &sp10, &sp10);
            arg0->wall_dir = (arg0->wall_dir + (g_licker_surface_rot_delta.vy >> 10)) & 3;
            if (arg0->wall_dir & 1) {
                arg0->pos_x += sp10.vx;
                arg0->pos_z = sca_get_box_side_coord(arg0->wall_dir, arg0->wall_box);
            } else {
                arg0->pos_z += sp10.vz;
                arg0->pos_x = sca_get_box_side_coord(arg0->wall_dir, arg0->wall_box);
            }
            arg0->state.parts.sub_state = 0;
            arg0->flags &= ~4;
        }
        break;
    }
}
