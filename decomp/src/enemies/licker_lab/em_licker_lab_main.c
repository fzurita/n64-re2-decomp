/* enemies/licker_lab/em_licker_lab_main.c (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum LickerLabAmbushStep {
    LICKER_LAB_AMBUSH_INIT   = 0,
    LICKER_LAB_AMBUSH_WAIT   = 1,
    LICKER_LAB_AMBUSH_DETACH = 2,
    LICKER_LAB_AMBUSH_FLIP   = 3,
    LICKER_LAB_AMBUSH_FALL   = 4,
    LICKER_LAB_AMBUSH_LAND   = 5
} LickerLabAmbushStep;

typedef enum LickerLabSurfaceType {
    LICKER_LAB_SURF_FLOOR      = 0,
    LICKER_LAB_SURF_WALL_EAST  = 1,
    LICKER_LAB_SURF_WALL_WEST  = 2,
    LICKER_LAB_SURF_WALL_NORTH = 3,
    LICKER_LAB_SURF_WALL_SOUTH = 4,
    LICKER_LAB_SURF_CEILING    = 5
} LickerLabSurfaceType;

typedef enum LickerLabLeapStep {
    LICKER_LAB_LEAP_INIT         = 0,
    LICKER_LAB_LEAP_STAND_UP     = 1,
    LICKER_LAB_LEAP_WINDUP_SETUP = 2,
    LICKER_LAB_LEAP_WINDUP       = 3,
    LICKER_LAB_LEAP_LAUNCH       = 4,
    LICKER_LAB_LEAP_AIRBORNE     = 5,
    LICKER_LAB_LEAP_FALL         = 6,
    LICKER_LAB_LEAP_LAND         = 7
} LickerLabLeapStep;

typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
} PlayerRotView;
typedef struct {
    u8 pad0[0x18288];
    PlayerRotView *player_actor;
} GameStatePlayerView;
typedef struct {
    u8 pad0[0x4];
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x24];
    s32 pos_y;
    u8 pad30[0x36];
    s16 rot_y;
    u8 pad68[0x8];
    s32 rot_mtx_ptr;
    u8 pad74[0x136];
    u16 attr_flags;
    u8 pad1AC[0x36];
    s16 vel_y;
    u8 pad1E4[0x4];
    s32 anim_state;
    u8 pad1EC[0x8];
    s16 ambush_timer;
    u8 pad1F6[0x7A];
    s16 trigger_active;
    u8 pad272[0x4A];
    s32 route_timer;
    u8 pad2C0[0x8];
    u16 ai_flags;
    u8 pad2CA[0x4];
    s8 height_mode;
} LickerCeilingAmbushWork;
typedef struct {
    s32 vx, vy, vz, pad;
} VECTOR;
typedef struct {
    u8 pad0[0x1828C];
    u8 ***actor_list_end;
    u8 pad18290[0x17D0];
    u32 status_flags;
} GameStateLickerUpdateView;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} LickerSurfaceRotVec;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x2E8];
        void (*pl_attack_cb)(void *);
        u8 pad2EC[0x1750];
        u32 difficulty_flags;
    } s18000;
} GameState;
typedef struct {
    u8 pad00[4];
    s32 state_word;
} PlayerWork;
typedef struct {
    s32 xy;
    s16 vz;
    s16 pad;
} RotDeltaPair;
typedef struct {
    s32 flags;
    u8 pad04[4];
    u8 local_mtx[0x14];
    s32 ofs_x;
    s32 ofs_y;
    s32 ofs_z;
    u8 pad28[0x10];
    u8 world_mtx[0x14];
    s32 world_x;
    s32 world_y;
    s32 world_z;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[6];
    void *parent_mtx;
    u8 pad68[0xC4];
    void *parent_part;
    s16 col_ofs_x;
    s16 col_ofs_y;
    s16 col_rad_x;
    s16 col_rad_z;
    s16 col_height;
    s16 col_extra;
    u8 pad13C[0x3C];
} LickerPartSlot;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 main, ai, sub, step;
        } b;
    } state;
    u8 pad08[5];
    u8 col_slot;
    u8 pad0E[0x1A];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[8];
    void *rot_mtx_ptr;
    u8 pad74[0xAE];
    u16 col_x_lo;
    u8 pad124[6];
    u16 col_z_lo;
    u8 pad12C[0x78];
    s32 anim_ptr_a;
    u8 pad1A8[2];
    u16 attr_flags;
    u8 pad1AC[8];
    u16 prev_col_x;
    u16 prev_col_z;
    Chunk32 local_mtx;
    u16 surf_rot_x;
    u16 surf_rot_y;
    u16 surf_rot_z;
    u8 pad1DE[0xA];
    s32 anim_state;
    u8 pad1EC[6];
    u16 hp;
    s16 timer_a;
    s16 timer_b;
    u8 pad1F8[0xF];
    s8 wall_face;
    s16 *shadow_slot;
    u8 pad20C[0xC];
    s32 anim_ptr_b;
    u8 pad21C[0x18];
    LickerPartSlot *parts;
    u8 pad238[0x24];
    s8 shadow_flag;
    s8 shadow_mode;
    u8 pad25E[6];
    s16 hit_x;
    u8 pad266[2];
    s16 hit_z;
    u8 pad26A[2];
    s16 hit_flags;
    u8 pad26E;
    u8 invuln_timer;
    s16 evt_a;
    s16 evt_b;
    s16 evt_c;
    s16 evt_d;
    u8 pad278[0x28];
    void (*post_cb)(void *);
    u8 pad2A4[0x11];
    s8 state_sub_a;
    s8 state_sub_b;
    s8 state_sub_c;
    u16 shadow_w;
    u16 shadow_h;
    s32 route_timer;
    u8 pad2C0[4];
    void *target_actor;
    u16 ai_flags;
    u8 sfx_cooldown;
    u8 pad2CB[3];
    u8 height_mode;
    s8 blood_step;
    u8 pad2D0[6];
    s16 head_col_ofs;
    void (*extra_cb)(void *);
} LickerLabWork;
typedef struct {
    u8 pad00[0x1A3C];
    u32 difficulty_flags;
    u8 pad1A40[0x234];
    s16 death_facing_hemi;
} GameStateSec18000;
typedef struct {
    u8 pad00[0x18000];
    GameStateSec18000 s18000;
} GameStateLeapView;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x1BE];
    s16 hp;
    u8 pad1F4[0x5C];
    void *attacker_actor;
    u8 pad254[0x1B];
    u8 invuln_timer;
} TargetWork;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x24];
    union {
        s32 l;
        struct {
            u16 hi, lo;
        } u;
    } pos_y;
    u8 pad30[0x1B0];
    u16 vel_fwd;
    s16 vel_y;
    s16 vel_side;
    u8 pad1E6[2];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_state;
    u8 pad1EC[8];
    s16 hit_applied;
    u8 pad1F6[0x96];
    u32 dist_to_target;
    u8 pad290[0x34];
    TargetWork *target_actor;
    u16 ai_flags;
    u8 pad2CA[4];
    s8 height_mode;
    s8 blood_step;
    u8 pad2D0[8];
    void *extra_cb;
    u8 pad2DC[1];
    s8 accel_fwd;
    u16 gravity_y;
    s16 ground_y;
} LickerLeapSlashWork;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} LickerBloodVec;
typedef struct {
    LickerBloodVec v[4];
} Sv4;
typedef struct {
    u8 pad0[0x2CF];
    u8 blood_step;
    u8 pad2D0[8];
    s32 extra_cb;
} LickerLeapBloodWork;
typedef struct {
    u8 pad0[0x19C74];
    s16 death_facing_hemi;
} GameStateBloodAngleView;

typedef s32 (*LickerLabAiFn)();

extern SVECTOR k_licker_lab_ceiling_drop_vec;
extern s32 g_player_pos;
extern u8 **g_actor_ptr_list[];
extern void (*k_licker_lab_main_state_tbl[])(void *, s32, s32);
extern s32 g_common_flags;
extern Chunk32 k_gte_identity_mtx;
extern u16 k_licker_lab_hp_easy_tbl[];
extern u16 k_licker_lab_hp_normal_tbl[];
extern u8 k_licker_lab_init_state_tbl[];
extern s32 g_licker_lab_active_tongue_id;
extern LickerLabAiFn k_licker_lab_ai_state_tbl[];
extern s32 g_player_state_word;
extern Sv4 k_licker_lab_leap_blood_vec;
extern u8 g_game_state[];
extern u8 g_player_actor[];
extern SVECTOR g_licker_lab_surface_rot_delta;

extern s32 skelanim_step_mtx_keyframe(void *, s32, s32, s32);
extern void gte_rot_matrix_yxz(void *, void *);
extern void camutil_rotate_vec_y(s32, void *, void *);

extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern void em_util_reset_local_rot_mtx(LickerCeilingAmbushWork *);
extern void camutil_rotate_vec_y_mtx(s16, s32, SVECTOR *, SVECTOR *);
extern s32 actor_trigger_anim_sfx();
extern s32 col_actor_vs_actor();
extern s32 col_update_actor_cylinders();
extern s32 col_check_actor_bg();
extern s32 blk_path_update_enemy_route();
extern s32 re2_memset();
extern s32 camutil_extract_euler_angles();
extern s32 licker_lab_update_tongue_parts();
extern s32 licker_lab_set_height_aim_flags();
extern u32 actor_rand_u8(void);
extern void shadow_alloc_slot(void *, u32, u32, s32, void *);
extern s32 bitflag_test(void *, u32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void licker_lab_update_shadow_and_blood(void *);
extern s32 licker_lab_set_floor_hitboxes(void *);
extern void licker_lab_set_wall_hitboxes(void *);
extern void licker_lab_pl_attack_dispatch(void *);
extern void actor_apply_local_vel_xz(LickerLeapSlashWork *, s32);
extern void actor_turn_toward_xz(LickerLeapSlashWork *, s32, s32, s32);
extern u32 actor_same_facing_hemi(LickerLeapSlashWork *, void *);
extern s32 em_util_step_anim_secondary(LickerLeapSlashWork *, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern void pl_apply_damage(s32, s32);
extern void sndmgr_queue_actor_sfx(s32, LickerLeapSlashWork *);
extern s32 licker_lab_calc_signed_angle_to_player(LickerLeapSlashWork *);
extern void licker_lab_spawn_esp_part(void *, s32, s32, s32, s32, s32, void *);
void licker_lab_update_leap_slash_blood(LickerLeapBloodWork *work);

void licker_lab_state_ceiling_ambush(LickerCeilingAmbushWork *work, s32 anim_a, s32 anim_b) {
    SVECTOR sv;

    switch (work->state.b.b2) {
    case LICKER_LAB_AMBUSH_INIT:
        work->route_timer = 0;
        work->trigger_active = 0;
        work->anim_state = 0x03000000;
        skelanim_step_mtx_keyframe(work, anim_a, anim_b, 0x1000);
        work->height_mode = 0;
        work->vel_y = 0;
        work->ai_flags |= 2;
        work->attr_flags |= 0x4000;
        work->state.b.b2++;
    case LICKER_LAB_AMBUSH_WAIT:
        if (work->trigger_active != 0) {
            work->height_mode = 5;
            work->anim_state = 0x0C000000;
            work->ambush_timer = -1;
            work->attr_flags &= ~0x4000;
            work->state.b.b2++;
        }
        break;
    case LICKER_LAB_AMBUSH_DETACH:
        work->vel_y += 0x48;
        work->pos_y += work->vel_y;
        if (skelanim_step_mtx_keyframe(work, anim_a, anim_b, 0x1000) != 0) {
            work->anim_state = 0x0D000000;
            work->state.b.b2++;
        }
        break;
    case LICKER_LAB_AMBUSH_FLIP:
        sv = k_licker_lab_ceiling_drop_vec;
        work->pos_y += 0xA8C;
        camutil_rotate_vec_y_mtx(work->rot_y, work->rot_mtx_ptr, &sv, &sv);
        ((GameStatePlayerView *)g_game_state)->player_actor->rot_y = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + 0x100) & 0xC00;
        em_util_reset_local_rot_mtx(work);
        work->state.b.b2++;
    case LICKER_LAB_AMBUSH_FALL:
        work->anim_state = 0x0D000000;
        work->vel_y += 0x48;
        work->pos_y += work->vel_y;
        skelanim_step_mtx_keyframe(work, anim_a, anim_b, 0x1000);
        if (work->pos_y + work->vel_y + 0x48 >= 0) {
            work->anim_state = 0x0D000000;
            work->state.b.b2++;
        }
        break;
    case LICKER_LAB_AMBUSH_LAND:
        work->height_mode = 4;
        work->pos_y = 0;
        if (skelanim_step_mtx_keyframe(work, anim_a, anim_b, 0x1000) != 0) {
            work->state.w = 0x01000000;
        }
        break;
    }
    work->ambush_timer++;
}

void licker_lab_update(LickerLabWork *work) {
    VECTOR root_pos;
    VECTOR head_pos;
    SVECTOR head_ofs_rot;
    SVECTOR head_ofs;
    LickerPartSlot *parts;
    u8 ***pp;

    parts = work->parts;
    blk_path_update_enemy_route(work, &g_player_pos, 0, 0);
    if (((GameStateLickerUpdateView *)g_game_state)->status_flags & 0x20000000) {
        return;
    }
    ((RotDeltaPair *)&g_licker_lab_surface_rot_delta)->xy = 0;
    g_licker_lab_surface_rot_delta.vz = 0;
    if (work->invuln_timer & 0x7F) {
        work->invuln_timer -= 1;
    }
    if (work->sfx_cooldown != 0) {
        work->sfx_cooldown -= 1;
    }
    k_licker_lab_main_state_tbl[work->state.b.main](work, work->anim_ptr_a, work->anim_ptr_b);
    licker_lab_set_height_aim_flags(work, work->height_mode);
    if (g_licker_lab_surface_rot_delta.vx != 0 || g_licker_lab_surface_rot_delta.vy != 0 || g_licker_lab_surface_rot_delta.vz != 0) {
        camutil_extract_euler_angles(&work->pos_x, &work->surf_rot_x, &work->local_mtx, &g_licker_lab_surface_rot_delta);
        work->surf_rot_x = (work->surf_rot_x + 0x40) & ~0x7F;
        work->surf_rot_y = (work->surf_rot_y + 0x40) & ~0x7F;
        work->surf_rot_z = (work->surf_rot_z + 0x40) & ~0x7F;
        gte_rot_matrix_yxz(&work->surf_rot_x, work->rot_mtx_ptr);
    }
    licker_lab_update_tongue_parts(work);
    if (!(work->ai_flags & 4)) {
        actor_trigger_anim_sfx(work);
    }
    if (work->extra_cb != NULL) {
        work->extra_cb(work);
    }
    root_pos.vx = parts[0].world_x;
    root_pos.vy = parts[0].world_y;
    root_pos.vz = parts[0].world_z;
    col_update_actor_cylinders(work, &root_pos);
    work->col_slot = 0xFF;
    for (pp = (u8 ***)g_actor_ptr_list; pp != ((GameStateLickerUpdateView *)g_game_state)->actor_list_end; pp++) {
        u8 *other = (u8 *)*pp;
        if ((u8 *)work != other && (*(u32 *)other & 1)) {
            col_actor_vs_actor(other, work);
        }
    }
    re2_memset(&head_ofs, 0, 8);
    head_ofs.vx = work->head_col_ofs;
    head_ofs_rot = head_ofs;
    camutil_rotate_vec_y(work->rot_y, &head_ofs_rot, &head_ofs_rot);
    head_pos.vx = parts[1].world_x + head_ofs_rot.vx;
    head_pos.vy = parts[1].world_y + head_ofs_rot.vy;
    head_pos.vz = parts[1].world_z + head_ofs_rot.vz;
    col_update_actor_cylinders(work, &head_pos);
    if (work->ai_flags & 0x100) {
        work->ai_flags &= 0xFEFF;
        work->prev_col_x = work->col_x_lo;
        work->prev_col_z = work->col_z_lo;
    } else {
        col_check_actor_bg(work, 0x400);
    }
    col_update_actor_cylinders(work, &root_pos);
}

void licker_lab_init(LickerLabWork *work, s32 anim_a, s32 anim_b) {
    LickerPartSlot *p;
    LickerPartSlot *q;

    work->anim_state = 0x01000000;
    skelanim_step_euler_keyframe(work, anim_a, anim_b, 0x1000);
    ((GameState *)g_game_state)->s18000.pl_attack_cb = licker_lab_pl_attack_dispatch;
    work->hit_flags = 0;
    work->invuln_timer = 0;
    work->hit_z = 0;
    work->hit_x = 0;
    work->flags |= 0x1C000000;
    if (((GameState *)g_game_state)->s18000.difficulty_flags & 0x20) {
        work->hp = k_licker_lab_hp_easy_tbl[actor_rand_u8() & 0xF];
        if (bitflag_test(&g_common_flags, 0xA4U) != 0) {
            work->hp -= 0x28;
        }
    } else {
        work->hp = k_licker_lab_hp_normal_tbl[actor_rand_u8() & 0xF];
        if (bitflag_test(&g_common_flags, 0xA4U) != 0) {
            work->hp -= 0x1E;
        }
    }
    work->shadow_mode = 8;
    work->shadow_flag = 0;
    p = &work->parts[8];
    work->flags |= 0x02000000;
    p->col_rad_x = 0x60;
    p->col_rad_z = 0x60;
    p->col_height = 0x200;
    p->col_ofs_x = 0;
    p->col_ofs_y = 0;
    p->col_extra = 0x138;
    q = work->parts;
    p = &q[22];
    q[22].flags = 0;
    p->parent_mtx = &work->parts[8].world_mtx;
    {
        LickerPartSlot *tmp = work->parts;
        p->ofs_x = 0;
        p->ofs_y = 0;
        p->ofs_z = 0;
        p->rot_x = 0x400;
        p->rot_y = 0;
        p->rot_z = 0x400;
        p->parent_part = &tmp[8];
    }
    gte_rot_matrix_yxz(&q[22].rot_x, &q[22].local_mtx);
    g_licker_lab_active_tongue_id = 0;
    work->surf_rot_z = 0;
    work->surf_rot_y = 0;
    work->surf_rot_x = 0;
    work->local_mtx = k_gte_identity_mtx;
    work->target_actor = g_player_actor;
    work->shadow_w = 0x44C;
    work->shadow_h = 0x352;
    work->head_col_ofs = -0x1F4;
    work->state.w = 0x01000000;
    work->evt_a = 0;
    work->evt_b = 0;
    work->evt_c = 0;
    work->evt_d = 0;
    work->timer_b = 0;
    work->timer_a = 0;
    work->route_timer = 0;
    work->state_sub_a = 0;
    work->ai_flags = 0;
    work->sfx_cooldown = 0;
    work->state_sub_b = 0;
    work->state_sub_c = 0;
    work->blood_step = 0;
    work->extra_cb = NULL;
    work->flags &= ~0xA;
    work->state.b.ai = k_licker_lab_init_state_tbl[work->attr_flags & 0xF];
    g_licker_lab_surface_rot_delta.vz = 0;
    g_licker_lab_surface_rot_delta.vy = 0;
    g_licker_lab_surface_rot_delta.vx = 0;
    switch ((work->attr_flags >> 8) & 0xF) {
    case LICKER_LAB_SURF_FLOOR:
        licker_lab_set_floor_hitboxes(work);
        break;
    case LICKER_LAB_SURF_WALL_EAST:
        g_licker_lab_surface_rot_delta.vz = 0x400;
        work->wall_face = 0;
        work->flags |= 8;
        licker_lab_set_wall_hitboxes(work);
        break;
    case LICKER_LAB_SURF_WALL_WEST:
        g_licker_lab_surface_rot_delta.vz = -0x400;
        work->wall_face = 2;
        licker_lab_set_wall_hitboxes(work);
        work->flags |= 8;
        break;
    case LICKER_LAB_SURF_WALL_NORTH:
        g_licker_lab_surface_rot_delta.vx = -0x400;
        work->wall_face = 3;
        licker_lab_set_wall_hitboxes(work);
        work->flags |= 8;
        break;
    case LICKER_LAB_SURF_WALL_SOUTH:
        g_licker_lab_surface_rot_delta.vx = 0x400;
        work->wall_face = 1;
        licker_lab_set_wall_hitboxes(work);
        work->flags |= 8;
        break;
    case LICKER_LAB_SURF_CEILING:
        g_licker_lab_surface_rot_delta.vx = 0x800;
        g_licker_lab_surface_rot_delta.vy = 0x800;
        licker_lab_set_floor_hitboxes(work);
        break;
    }
    work->flags = (work->flags & 0xE3FFFFFF) | 0x0C000000;
    shadow_alloc_slot(&work->shadow_slot, 0U, work->shadow_w | (work->shadow_h << 16), 0, &work->parts[2].world_x);
    *work->shadow_slot = 0xFA;
    p = work->parts;
    p->world_x = work->pos_x;
    p->world_y = work->pos_y;
    p->world_z = work->pos_z;
    p = &work->parts[1];
    p->world_x = work->pos_x;
    p->world_y = work->pos_y;
    p->world_z = work->pos_z;
    work->post_cb = licker_lab_update_shadow_and_blood;
}

void licker_lab_ai_dispatch(LickerLabWork *work) {
    k_licker_lab_ai_state_tbl[work->state.b.ai]();
}

void licker_lab_state_leap_slash(LickerLeapSlashWork *work, s32 anim_a, s32 anim_b) {
    static const SVECTOR init = { 0, 400, 0, 0 };
    SVECTOR sv = init;
    TargetWork *t;

    switch (work->state.b.b2) {
    case LICKER_LAB_LEAP_INIT:
        work->vel_fwd = 0;
        work->vel_side = 0;
        work->vel_y = 0;
        work->accel_fwd = 0;
        work->gravity_y = 0;
        work->hit_applied = 0;
        work->ground_y = work->pos_y.u.lo;
        if (work->ai_flags & 2) {
            work->anim_state.w = 0x06000300;
            work->state.b.b2++;
        } else {
            work->state.b.b2 = 2;
            goto case_2;
        }
    case LICKER_LAB_LEAP_STAND_UP:
        work->state.b.b2 += skelanim_step_mtx_keyframe(work, anim_a, anim_b, 0x10400);
        break;
    case LICKER_LAB_LEAP_WINDUP_SETUP:
    case_2:
        work->height_mode = 3;
        work->accel_fwd = -10;
        work->gravity_y = 0;
        work->ai_flags &= ~2;
        sndmgr_queue_actor_sfx(8, work);
        work->state.b.b2++;
    case LICKER_LAB_LEAP_WINDUP:
        work->state.b.b2 += em_util_step_anim_secondary(work, 0x17, 0, 0);
        actor_turn_toward_xz(work, work->target_actor->pos_x, work->target_actor->pos_z, 6);
        break;
    case LICKER_LAB_LEAP_LAUNCH:
        work->vel_fwd = 0x226;
        work->vel_y = -0xF5;
        work->accel_fwd = -8;
        work->gravity_y = 0x23;
        work->pos_y.l -= 0x72F;
        work->ai_flags |= 0x200;
        work->state.b.b2++;
    case LICKER_LAB_LEAP_AIRBORNE:
        work->state.b.b2 += em_util_step_anim_secondary(work, 0x18, 0, 0);
        actor_turn_toward_xz(work, work->target_actor->pos_x, work->target_actor->pos_z, 0x20);
        if (work->target_actor->invuln_timer == 0 && (u32)(work->anim_state.b.b1 - 0xB) < 4U) {
            if ((u32)(licker_lab_calc_signed_angle_to_player(work) + 0xC7) < 0x38FU && work->dist_to_target < 0x898U && work->hit_applied == 0) {
                work->extra_cb = licker_lab_update_leap_slash_blood;
                work->blood_step = 0;
                work->hit_applied = 1;
                work->target_actor->attacker_actor = work;
                pad_rumble_add_small(0xA, 0);
                pad_rumble_add_ramp(0x16, 0xFF, 0x32, 3);
                pad_rumble_add_ramp(0xC, 0x37, 0x28, 0x16);
                pl_apply_damage(work->target_actor->hp >= 0x6F ? 0x64 : 0x50, 0);
                sndmgr_queue_actor_sfx(0xA, work);
                t = work->target_actor;
                if (t->hp < 0) {
                    s32 off1 = 0x18000;
                    s32 mask1 = 0x04000100;
                    u8 *base_g;
                    GameStateSec18000 *gs;
                    u32 v;
                    s32 *p1134;
                    if (((u32)work << 1) & 1U) { s32 u0 = *((s32 *)g_player_actor + 2); s32 u1 = *((s32 *)g_player_actor + 3); s32 u2 = *((s32 *)g_player_actor + 4); s32 u3 = *((s32 *)g_player_actor + 5); t = (TargetWork *)(off1 + mask1 + (u0 + u1 + u2 + u3) + (u0 ^ u3)); }
                    t->hp = -1;
                    p1134 = &g_player_state_word;
                    base_g = (u8 *)((u32)g_game_state | (((u32)work << 2) & 1U));
                    gs = (GameStateSec18000 *)(base_g + off1);
                    v = gs->difficulty_flags;
                    *p1134 = 0x03000000;
                    gs->difficulty_flags = v | mask1;
                    gs->death_facing_hemi = actor_same_facing_hemi(work, g_player_actor) & 0xFF;
                } else {
                    if (t->hp < 0x28) {
                        t->hp = 0x28;
                    }
                    work->target_actor->state.w = 0x02020000;
                    work->target_actor->state.b.b1 += actor_same_facing_hemi(work, g_player_actor);
                }
            }
        }
        break;
    case LICKER_LAB_LEAP_FALL:
        work->anim_state.w = 0x181C0000;
        if (work->ground_y - 0x60F < work->pos_y.l) {
            work->accel_fwd = -0x3C;
            work->vel_y = 0;
            work->gravity_y = 0;
            work->pos_y.l = work->ground_y;
            work->ai_flags &= ~0x200;
            work->state.b.b2++;
        } else {
            break;
        }
    case LICKER_LAB_LEAP_LAND:
        if (em_util_step_anim_secondary(work, 0x19, 0, 0) != 0) {
            work->state.w = 0x010F0000;
        }
        break;
    }

    work->pos_y.l += work->vel_y;
    actor_apply_local_vel_xz(work, 0);
    work->vel_fwd += (s8)work->accel_fwd;
    work->vel_y += work->gravity_y;
    if ((s16)work->vel_fwd < 0) {
        work->accel_fwd = 0;
        work->vel_fwd = 0;
    }
}

void licker_lab_update_leap_slash_blood(LickerLeapBloodWork *work) {
    Sv4 buf = k_licker_lab_leap_blood_vec;

    if (!(work->blood_step & 1)) {
        if (((u32)work << 1) & 1U) {
            work->blood_step = 0;
        }
        camutil_rotate_vec_y((((GameStateBloodAngleView *)g_game_state)->death_facing_hemi << 27) >> 16, &buf.v[work->blood_step >> 1], &buf.v[work->blood_step >> 1]);
        licker_lab_spawn_esp_part(g_player_actor, 0, 2, 0x2400, 0, 0, &buf.v[work->blood_step >> 1]);
    }
    if (++work->blood_step == 7) {
        work->extra_cb = 0;
    }
}
