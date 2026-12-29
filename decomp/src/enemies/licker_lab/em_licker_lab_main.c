/* enemies/licker_lab/em_licker_lab_main.c (6 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"

#define LICKER_ANIM_AMBUSH_IDLE         0x03000000
#define LICKER_ANIM_AMBUSH_DETACH       0x0C000000
#define LICKER_ANIM_AMBUSH_FALL         0x0D000000
#define LICKER_ANIM_INIT_POSE           0x01000000
#define LICKER_ANIM_LEAP_STAND          0x06000300
#define LICKER_ANIM_LEAP_FALL           0x181C0000
#define LICKER_RTN_LEAP_DONE            0x010F0000
#define LICKER_PL_RTN_SLASH_HIT         0x02020000
#define LICKER_ATTR_CEILING_WAIT        0x4000
#define LICKER_CEILING_GRAVITY          0x48
#define LICKER_CEILING_FLIP_DROP_Y      0xA8C
#define LICKER_QUADRANT_SNAP_MASK       0xC00
#define LICKER_SYS_FLAG_FREEZE          0x20000000
#define LICKER_SURF_ROT_SNAP_HALF       0x40
#define LICKER_AI_FLAG_SKIP_BG_COL      0x100
#define LICKER_AI_FLAG_SKIP_BG_COL_INV  0xFEFF
#define LICKER_AI_FLAG_AIRBORNE         0x200
#define LICKER_BG_COL_RADIUS            0x400
#define LICKER_BE_FLAGS_INIT            0x1C000000
#define LICKER_BE_FLAG_TONGUE_COL       0x02000000
#define LICKER_BE_FLAGS_CLEAR_MASK      0xE3FFFFFF
#define LICKER_BE_FLAGS_POST_SURF       0x0C000000
#define LICKER_BE_FLAGS_SURF_CLEAR      0xA
#define LICKER_DIFF_FLAG_EASY           0x20
#define LICKER_COMMON_FLAG_HP_REDUCE    0xA4U
#define LICKER_HP_REDUCE_EASY           0x28
#define LICKER_HP_REDUCE_NORMAL         0x1E
#define LICKER_TONGUE_COL_RAD           0x60
#define LICKER_TONGUE_COL_HEIGHT        0x200
#define LICKER_TONGUE_COL_EXTRA         0x138
#define LICKER_SHADOW_W                 0x44C
#define LICKER_SHADOW_H                 0x352
#define LICKER_HEAD_COL_OFS             0x1F4
#define LICKER_SHADOW_ALPHA             0xFA
#define LICKER_ANIM_STEP_LEAP_STAND     0x10400
#define LICKER_ANIM_ID_LEAP_WINDUP      0x17
#define LICKER_ANIM_ID_LEAP_AIR         0x18
#define LICKER_ANIM_ID_LEAP_LAND        0x19
#define LICKER_LEAP_INIT_OFS_Y          400
#define LICKER_LEAP_WINDUP_DECEL        10
#define LICKER_LEAP_VEL_FWD             0x226
#define LICKER_LEAP_VEL_Y               0xF5
#define LICKER_LEAP_GRAVITY             0x23
#define LICKER_LEAP_LIFT_Y              0x72F
#define LICKER_LEAP_AIR_TURN_RATE       0x20
#define LICKER_LEAP_HIT_FRAME_START     0xB
#define LICKER_LEAP_HIT_ANG_BIAS        0xC7
#define LICKER_LEAP_HIT_ANG_SPAN        0x38FU
#define LICKER_LEAP_HIT_DIST_MAX        0x898U
#define LICKER_LEAP_DMG_HIGH_HP_THRESH  0x6F
#define LICKER_LEAP_DMG_HIGH            0x64
#define LICKER_LEAP_DMG_LOW             0x50
#define LICKER_LEAP_MIN_SURVIVE_HP      0x28
#define LICKER_SFX_LEAP_WINDUP          8
#define LICKER_SFX_LEAP_SLASH_HIT       0xA
#define LICKER_GS_SEC18000_OFS          0x18000
#define LICKER_PL_DEATH_DIFF_MASK       0x04000100
#define LICKER_LEAP_LAND_MARGIN_Y       0x60F
#define LICKER_LEAP_LAND_DECEL          0x3C
#define LICKER_LEAP_BLOOD_ESP_SCALE     0x2400
#define LICKER_RUMBLE_SMALL_DUR         10
#define LICKER_RUMBLE_RAMP1_DUR         22
#define LICKER_RUMBLE_RAMP1_END         50
#define LICKER_RUMBLE_RAMP2_DUR         12
#define LICKER_RUMBLE_RAMP2_START       55
#define LICKER_RUMBLE_RAMP2_END         40
#define LICKER_RUMBLE_RAMP2_DELAY       22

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
    F5_PTR_CELL(PlayerRotView) player_actor;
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
typedef F5_PTR_CELL(u8 *) LickerActorSlotCell;
typedef struct {
    u8 pad0[0x1828C];
    F5_PTR_CELL(LickerActorSlotCell) actor_list_end;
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
typedef void (*LickerLabCbFn)(void *);
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x2E8];
        F5_FPTR_CELL(LickerLabCbFn) pl_attack_cb;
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
    F5_PTR_CELL(void) parent_mtx;
    u8 pad68[0xC4];
    F5_PTR_CELL(void) parent_part;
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
    F5_PTR_CELL(void) rot_mtx_ptr;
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
    F5_PTR_CELL(s16) shadow_slot;
    u8 pad20C[0xC];
    s32 anim_ptr_b;
    u8 pad21C[0x18];
    F5_PTR_CELL(LickerPartSlot) parts;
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
    F5_FPTR_CELL(LickerLabCbFn) post_cb;
    u8 pad2A4[0x11];
    s8 state_sub_a;
    s8 state_sub_b;
    s8 state_sub_c;
    u16 shadow_w;
    u16 shadow_h;
    s32 route_timer;
    u8 pad2C0[4];
    F5_PTR_CELL(void) target_actor;
    u16 ai_flags;
    u8 sfx_cooldown;
    u8 pad2CB[3];
    u8 height_mode;
    s8 blood_step;
    u8 pad2D0[6];
    s16 head_col_ofs;
    F5_FPTR_CELL(LickerLabCbFn) extra_cb;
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
    F5_PTR_CELL(void) attacker_actor;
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
    F5_PTR_CELL(TargetWork) target_actor;
    u16 ai_flags;
    u8 pad2CA[4];
    s8 height_mode;
    s8 blood_step;
    u8 pad2D0[8];
    F5_PTR_CELL(void) extra_cb;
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

typedef s32 (*LickerLabAiFn)(void);
typedef void (*LickerLabMainStateFn)(void *, s32, s32);

extern SVECTOR k_licker_lab_ceiling_drop_vec;
extern s32 g_player_pos;
extern F5_PTR_CELL(u8 *) g_actor_ptr_list[];
extern F5_FPTR_CELL(LickerLabMainStateFn) k_licker_lab_main_state_tbl[];
extern s32 g_common_flags;
extern Chunk32 k_gte_identity_mtx;
extern u16 k_licker_lab_hp_easy_tbl[];
extern u16 k_licker_lab_hp_normal_tbl[];
extern u8 k_licker_lab_init_state_tbl[];
extern s32 g_licker_lab_active_tongue_id;
extern F5_FPTR_CELL(LickerLabAiFn) k_licker_lab_ai_state_tbl[];
extern s32 g_player_state_word;
extern Sv4 k_licker_lab_leap_blood_vec;
extern u8 g_game_state[];
extern u8 g_player_actor[];
extern SVECTOR g_licker_lab_surface_rot_delta;

extern s32 skelanim_step_mtx_keyframe(void *, void *, void *, u32);
extern void gte_rot_matrix_yxz(void *, void *);
extern void camutil_rotate_vec_y(s32, void *, void *);

extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern void em_util_reset_local_rot_mtx(LickerCeilingAmbushWork *);
extern void camutil_rotate_vec_y_mtx(s16, void *, SVECTOR *, SVECTOR *);
extern void actor_trigger_anim_sfx(void *);
extern s32 col_actor_vs_actor(void *, void *);
extern void col_update_actor_cylinders(void *, VECTOR *);
extern void col_check_actor_bg(void *, s32);
extern s32 blk_path_update_enemy_route(void *, void *, u8, u8);
extern void re2_memset(void *, s8, s32);
extern void camutil_extract_euler_angles(void *, void *, void *, void *);
extern s32 licker_lab_update_tongue_parts(void *);
extern void licker_lab_set_height_aim_flags(void *, u32);
extern u32 actor_rand_u8(void);
extern void shadow_alloc_slot(void *, u32, u32, s32, void *);
extern s32 bitflag_test(void *, u32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void licker_lab_update_shadow_and_blood(void *);
extern void licker_lab_set_floor_hitboxes(void *);
extern void licker_lab_set_wall_hitboxes(void *);
extern void licker_lab_pl_attack_dispatch(void *);
extern void actor_apply_local_vel_xz(LickerLeapSlashWork *, s32);
extern void actor_turn_toward_xz(LickerLeapSlashWork *, s32, s32, s32);
extern u32 actor_same_facing_hemi(LickerLeapSlashWork *, void *);
extern s32 em_util_step_anim_secondary(LickerLeapSlashWork *, s32, s32, s32);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 pl_apply_damage(s32, s32);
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
        work->anim_state = LICKER_ANIM_AMBUSH_IDLE;
        skelanim_step_mtx_keyframe(work, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_ONE);
        work->height_mode = 0;
        work->vel_y = 0;
        work->ai_flags |= 2;
        work->attr_flags |= LICKER_ATTR_CEILING_WAIT;
        work->state.b.b2++;
    case LICKER_LAB_AMBUSH_WAIT:
        if (work->trigger_active != 0) {
            work->height_mode = 5;
            work->anim_state = LICKER_ANIM_AMBUSH_DETACH;
            work->ambush_timer = -1;
            work->attr_flags &= ~LICKER_ATTR_CEILING_WAIT;
            work->state.b.b2++;
        }
        break;
    case LICKER_LAB_AMBUSH_DETACH:
        work->vel_y += LICKER_CEILING_GRAVITY;
        work->pos_y += work->vel_y;
        if (skelanim_step_mtx_keyframe(work, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_ONE) != 0) {
            work->anim_state = LICKER_ANIM_AMBUSH_FALL;
            work->state.b.b2++;
        }
        break;
    case LICKER_LAB_AMBUSH_FLIP:
        sv = k_licker_lab_ceiling_drop_vec;
        work->pos_y += LICKER_CEILING_FLIP_DROP_Y;
        camutil_rotate_vec_y_mtx(work->rot_y, F5_PTR(void, work->rot_mtx_ptr), &sv, &sv);
        F5_PTR_GET(((GameStatePlayerView *)g_game_state)->player_actor, PlayerRotView)->rot_y = (actor_atan2_xz(0, 0, sv.vx, sv.vz) + ANGLE_22_5) & LICKER_QUADRANT_SNAP_MASK;
        em_util_reset_local_rot_mtx(work);
        work->state.b.b2++;
    case LICKER_LAB_AMBUSH_FALL:
        work->anim_state = LICKER_ANIM_AMBUSH_FALL;
        work->vel_y += LICKER_CEILING_GRAVITY;
        work->pos_y += work->vel_y;
        skelanim_step_mtx_keyframe(work, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_ONE);
        if (work->pos_y + work->vel_y + LICKER_CEILING_GRAVITY >= 0) {
            work->anim_state = LICKER_ANIM_AMBUSH_FALL;
            work->state.b.b2++;
        }
        break;
    case LICKER_LAB_AMBUSH_LAND:
        work->height_mode = 4;
        work->pos_y = 0;
        if (skelanim_step_mtx_keyframe(work, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_ONE) != 0) {
            work->state.w = RE2_RTN_MOVE_0;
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
    F5_PTR_CELL(u8 *) *pp;

    parts = F5_PTR_GET(work->parts, LickerPartSlot);
    blk_path_update_enemy_route(work, &g_player_pos, 0, 0);
    if (((GameStateLickerUpdateView *)g_game_state)->status_flags & LICKER_SYS_FLAG_FREEZE) {
        return;
    }
    ((RotDeltaPair *)&g_licker_lab_surface_rot_delta)->xy = 0;
    g_licker_lab_surface_rot_delta.vz = 0;
    if (work->invuln_timer & BIT_MASK_7) {
        work->invuln_timer -= 1;
    }
    if (work->sfx_cooldown != 0) {
        work->sfx_cooldown -= 1;
    }
    F5_FPTR_GET(k_licker_lab_main_state_tbl[work->state.b.main], LickerLabMainStateFn)(work, work->anim_ptr_a, work->anim_ptr_b);
    licker_lab_set_height_aim_flags(work, work->height_mode);
    if (g_licker_lab_surface_rot_delta.vx != 0 || g_licker_lab_surface_rot_delta.vy != 0 || g_licker_lab_surface_rot_delta.vz != 0) {
        camutil_extract_euler_angles(&work->pos_x, &work->surf_rot_x, &work->local_mtx, &g_licker_lab_surface_rot_delta);
        work->surf_rot_x = (work->surf_rot_x + LICKER_SURF_ROT_SNAP_HALF) & ~BIT_MASK_7;
        work->surf_rot_y = (work->surf_rot_y + LICKER_SURF_ROT_SNAP_HALF) & ~BIT_MASK_7;
        work->surf_rot_z = (work->surf_rot_z + LICKER_SURF_ROT_SNAP_HALF) & ~BIT_MASK_7;
        gte_rot_matrix_yxz(&work->surf_rot_x, F5_PTR_GET(work->rot_mtx_ptr, void));
    }
    licker_lab_update_tongue_parts(work);
    if (!(work->ai_flags & 4)) {
        actor_trigger_anim_sfx(work);
    }
    if (F5_FPTR_GET(work->extra_cb, LickerLabCbFn) != NULL) {
        F5_FPTR_GET(work->extra_cb, LickerLabCbFn)(work);
    }
    root_pos.vx = parts[0].world_x;
    root_pos.vy = parts[0].world_y;
    root_pos.vz = parts[0].world_z;
    col_update_actor_cylinders(work, &root_pos);
    work->col_slot = INVALID_IDX_U8;
    for (pp = g_actor_ptr_list; pp != F5_PTR_GET(((GameStateLickerUpdateView *)g_game_state)->actor_list_end, LickerActorSlotCell); pp++) {
        u8 *other = (u8 *)F5_PTR_GET(*pp, u8 *);
        if ((u8 *)work != other && (*(u32 *)other & BE_FLAG_ALIVE)) {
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
    if (work->ai_flags & LICKER_AI_FLAG_SKIP_BG_COL) {
        work->ai_flags &= LICKER_AI_FLAG_SKIP_BG_COL_INV;
        work->prev_col_x = work->col_x_lo;
        work->prev_col_z = work->col_z_lo;
    } else {
        col_check_actor_bg(work, LICKER_BG_COL_RADIUS);
    }
    col_update_actor_cylinders(work, &root_pos);
}

void licker_lab_init(LickerLabWork *work, s32 anim_a, s32 anim_b) {
    LickerPartSlot *p;
    LickerPartSlot *q;

    work->anim_state = LICKER_ANIM_INIT_POSE;
    skelanim_step_euler_keyframe(work, F5_PTR(void, anim_a), F5_PTR(void, anim_b), FX_ONE);
    F5_FPTR_SET(((GameState *)g_game_state)->s18000.pl_attack_cb, LickerLabCbFn, licker_lab_pl_attack_dispatch);
    work->hit_flags = 0;
    work->invuln_timer = 0;
    work->hit_z = 0;
    work->hit_x = 0;
    work->flags |= LICKER_BE_FLAGS_INIT;
    if (((GameState *)g_game_state)->s18000.difficulty_flags & LICKER_DIFF_FLAG_EASY) {
        work->hp = k_licker_lab_hp_easy_tbl[actor_rand_u8() & BIT_MASK_4];
        if (bitflag_test(&g_common_flags, LICKER_COMMON_FLAG_HP_REDUCE) != 0) {
            work->hp -= LICKER_HP_REDUCE_EASY;
        }
    } else {
        work->hp = k_licker_lab_hp_normal_tbl[actor_rand_u8() & BIT_MASK_4];
        if (bitflag_test(&g_common_flags, LICKER_COMMON_FLAG_HP_REDUCE) != 0) {
            work->hp -= LICKER_HP_REDUCE_NORMAL;
        }
    }
    work->shadow_mode = 8;
    work->shadow_flag = 0;
    p = &F5_PTR_GET(work->parts, LickerPartSlot)[8];
    work->flags |= LICKER_BE_FLAG_TONGUE_COL;
    p->col_rad_x = LICKER_TONGUE_COL_RAD;
    p->col_rad_z = LICKER_TONGUE_COL_RAD;
    p->col_height = LICKER_TONGUE_COL_HEIGHT;
    p->col_ofs_x = 0;
    p->col_ofs_y = 0;
    p->col_extra = LICKER_TONGUE_COL_EXTRA;
    q = F5_PTR_GET(work->parts, LickerPartSlot);
    p = &q[22];
    q[22].flags = 0;
    F5_PTR_SET(p->parent_mtx, void, &F5_PTR_GET(work->parts, LickerPartSlot)[8].world_mtx);
    {
        LickerPartSlot *tmp = F5_PTR_GET(work->parts, LickerPartSlot);
        p->ofs_x = 0;
        p->ofs_y = 0;
        p->ofs_z = 0;
        p->rot_x = ANGLE_90;
        p->rot_y = 0;
        p->rot_z = ANGLE_90;
        F5_PTR_SET(p->parent_part, void, &tmp[8]);
    }
    gte_rot_matrix_yxz(&q[22].rot_x, &q[22].local_mtx);
    g_licker_lab_active_tongue_id = 0;
    work->surf_rot_z = 0;
    work->surf_rot_y = 0;
    work->surf_rot_x = 0;
    work->local_mtx = k_gte_identity_mtx;
    F5_PTR_SET(work->target_actor, void, g_player_actor);
    work->shadow_w = LICKER_SHADOW_W;
    work->shadow_h = LICKER_SHADOW_H;
    work->head_col_ofs = -LICKER_HEAD_COL_OFS;
    work->state.w = RE2_RTN_MOVE_0;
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
    F5_FPTR_SET(work->extra_cb, LickerLabCbFn, NULL);
    work->flags &= ~LICKER_BE_FLAGS_SURF_CLEAR;
    work->state.b.ai = k_licker_lab_init_state_tbl[work->attr_flags & BIT_MASK_4];
    g_licker_lab_surface_rot_delta.vz = 0;
    g_licker_lab_surface_rot_delta.vy = 0;
    g_licker_lab_surface_rot_delta.vx = 0;
    switch ((work->attr_flags >> 8) & BIT_MASK_4) {
    case LICKER_LAB_SURF_FLOOR:
        licker_lab_set_floor_hitboxes(work);
        break;
    case LICKER_LAB_SURF_WALL_EAST:
        g_licker_lab_surface_rot_delta.vz = ANGLE_90;
        work->wall_face = 0;
        work->flags |= BE_FLAG_DAMAGEABLE;
        licker_lab_set_wall_hitboxes(work);
        break;
    case LICKER_LAB_SURF_WALL_WEST:
        g_licker_lab_surface_rot_delta.vz = -ANGLE_90;
        work->wall_face = 2;
        licker_lab_set_wall_hitboxes(work);
        work->flags |= BE_FLAG_DAMAGEABLE;
        break;
    case LICKER_LAB_SURF_WALL_NORTH:
        g_licker_lab_surface_rot_delta.vx = -ANGLE_90;
        work->wall_face = 3;
        licker_lab_set_wall_hitboxes(work);
        work->flags |= BE_FLAG_DAMAGEABLE;
        break;
    case LICKER_LAB_SURF_WALL_SOUTH:
        g_licker_lab_surface_rot_delta.vx = ANGLE_90;
        work->wall_face = 1;
        licker_lab_set_wall_hitboxes(work);
        work->flags |= BE_FLAG_DAMAGEABLE;
        break;
    case LICKER_LAB_SURF_CEILING:
        g_licker_lab_surface_rot_delta.vx = ANGLE_180;
        g_licker_lab_surface_rot_delta.vy = ANGLE_180;
        licker_lab_set_floor_hitboxes(work);
        break;
    }
    work->flags = (work->flags & LICKER_BE_FLAGS_CLEAR_MASK) | LICKER_BE_FLAGS_POST_SURF;
    shadow_alloc_slot(&work->shadow_slot, 0U, work->shadow_w | (work->shadow_h << 16), 0, &F5_PTR_GET(work->parts, LickerPartSlot)[2].world_x);
    *F5_PTR_GET(work->shadow_slot, s16) = LICKER_SHADOW_ALPHA;
    p = F5_PTR_GET(work->parts, LickerPartSlot);
    p->world_x = work->pos_x;
    p->world_y = work->pos_y;
    p->world_z = work->pos_z;
    p = &F5_PTR_GET(work->parts, LickerPartSlot)[1];
    p->world_x = work->pos_x;
    p->world_y = work->pos_y;
    p->world_z = work->pos_z;
    F5_FPTR_SET(work->post_cb, LickerLabCbFn, licker_lab_update_shadow_and_blood);
}

void licker_lab_ai_dispatch(LickerLabWork *work) {
    F5_FPTR_GET(k_licker_lab_ai_state_tbl[work->state.b.ai], LickerLabAiFn)();
}

void licker_lab_state_leap_slash(LickerLeapSlashWork *work, s32 anim_a, s32 anim_b) {
    static const SVECTOR init = { 0, LICKER_LEAP_INIT_OFS_Y, 0, 0 };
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
            work->anim_state.w = LICKER_ANIM_LEAP_STAND;
            work->state.b.b2++;
        } else {
            work->state.b.b2 = LICKER_LAB_LEAP_WINDUP_SETUP;
            goto case_2;
        }
    case LICKER_LAB_LEAP_STAND_UP:
        work->state.b.b2 += skelanim_step_mtx_keyframe(work, F5_PTR(void, anim_a), F5_PTR(void, anim_b), LICKER_ANIM_STEP_LEAP_STAND);
        break;
    case LICKER_LAB_LEAP_WINDUP_SETUP:
    case_2:
        work->height_mode = 3;
        work->accel_fwd = -LICKER_LEAP_WINDUP_DECEL;
        work->gravity_y = 0;
        work->ai_flags &= ~2;
        sndmgr_queue_actor_sfx(LICKER_SFX_LEAP_WINDUP, work);
        work->state.b.b2++;
    case LICKER_LAB_LEAP_WINDUP:
        work->state.b.b2 += em_util_step_anim_secondary(work, LICKER_ANIM_ID_LEAP_WINDUP, 0, 0);
        actor_turn_toward_xz(work, F5_PTR_GET(work->target_actor, TargetWork)->pos_x, F5_PTR_GET(work->target_actor, TargetWork)->pos_z, 6);
        break;
    case LICKER_LAB_LEAP_LAUNCH:
        work->vel_fwd = LICKER_LEAP_VEL_FWD;
        work->vel_y = -LICKER_LEAP_VEL_Y;
        work->accel_fwd = -8;
        work->gravity_y = LICKER_LEAP_GRAVITY;
        work->pos_y.l -= LICKER_LEAP_LIFT_Y;
        work->ai_flags |= LICKER_AI_FLAG_AIRBORNE;
        work->state.b.b2++;
    case LICKER_LAB_LEAP_AIRBORNE:
        work->state.b.b2 += em_util_step_anim_secondary(work, LICKER_ANIM_ID_LEAP_AIR, 0, 0);
        actor_turn_toward_xz(work, F5_PTR_GET(work->target_actor, TargetWork)->pos_x, F5_PTR_GET(work->target_actor, TargetWork)->pos_z, LICKER_LEAP_AIR_TURN_RATE);
        if (F5_PTR_GET(work->target_actor, TargetWork)->invuln_timer == 0 && (u32)(work->anim_state.b.b1 - LICKER_LEAP_HIT_FRAME_START) < 4U) {
            if ((u32)(licker_lab_calc_signed_angle_to_player(work) + LICKER_LEAP_HIT_ANG_BIAS) < LICKER_LEAP_HIT_ANG_SPAN && work->dist_to_target < LICKER_LEAP_HIT_DIST_MAX && work->hit_applied == 0) {
                F5_PTR_SET(work->extra_cb, void, licker_lab_update_leap_slash_blood);
                work->blood_step = 0;
                work->hit_applied = 1;
                F5_PTR_SET(F5_PTR_GET(work->target_actor, TargetWork)->attacker_actor, void, work);
                pad_rumble_add_small(LICKER_RUMBLE_SMALL_DUR, 0);
                pad_rumble_add_ramp(LICKER_RUMBLE_RAMP1_DUR, BYTE_MASK, LICKER_RUMBLE_RAMP1_END, 3);
                pad_rumble_add_ramp(LICKER_RUMBLE_RAMP2_DUR, LICKER_RUMBLE_RAMP2_START, LICKER_RUMBLE_RAMP2_END, LICKER_RUMBLE_RAMP2_DELAY);
                pl_apply_damage(F5_PTR_GET(work->target_actor, TargetWork)->hp >= LICKER_LEAP_DMG_HIGH_HP_THRESH ? LICKER_LEAP_DMG_HIGH : LICKER_LEAP_DMG_LOW, 0);
                sndmgr_queue_actor_sfx(LICKER_SFX_LEAP_SLASH_HIT, work);
                t = F5_PTR_GET(work->target_actor, TargetWork);
                if (t->hp < 0) {
                    s32 off1 = LICKER_GS_SEC18000_OFS;
                    s32 mask1 = LICKER_PL_DEATH_DIFF_MASK;
                    u8 *base_g;
                    GameStateSec18000 *gs;
                    u32 v;
                    s32 *p1134;
                    if ((F5_PTR_ADDR(work) << 1) & 1U) { s32 u0 = *((s32 *)g_player_actor + 2); s32 u1 = *((s32 *)g_player_actor + 3); s32 u2 = *((s32 *)g_player_actor + 4); s32 u3 = *((s32 *)g_player_actor + 5); t = F5_PTR(TargetWork, off1 + mask1 + (u0 + u1 + u2 + u3) + (u0 ^ u3)); }
                    t->hp = -1;
                    p1134 = &g_player_state_word;
                    base_g = F5_PTR(u8, F5_PTR_ADDR(g_game_state) | ((F5_PTR_ADDR(work) << 2) & 1U));
                    gs = (GameStateSec18000 *)(base_g + off1);
                    v = gs->difficulty_flags;
                    *p1134 = RE2_RTN_DEAD_0;
                    gs->difficulty_flags = v | mask1;
                    gs->death_facing_hemi = actor_same_facing_hemi(work, g_player_actor) & BYTE_MASK;
                } else {
                    if (t->hp < LICKER_LEAP_MIN_SURVIVE_HP) {
                        t->hp = LICKER_LEAP_MIN_SURVIVE_HP;
                    }
                    F5_PTR_GET(work->target_actor, TargetWork)->state.w = LICKER_PL_RTN_SLASH_HIT;
                    F5_PTR_GET(work->target_actor, TargetWork)->state.b.b1 += actor_same_facing_hemi(work, g_player_actor);
                }
            }
        }
        break;
    case LICKER_LAB_LEAP_FALL:
        work->anim_state.w = LICKER_ANIM_LEAP_FALL;
        if (work->ground_y - LICKER_LEAP_LAND_MARGIN_Y < work->pos_y.l) {
            work->accel_fwd = -LICKER_LEAP_LAND_DECEL;
            work->vel_y = 0;
            work->gravity_y = 0;
            work->pos_y.l = work->ground_y;
            work->ai_flags &= ~LICKER_AI_FLAG_AIRBORNE;
            work->state.b.b2++;
        } else {
            break;
        }
    case LICKER_LAB_LEAP_LAND:
        if (em_util_step_anim_secondary(work, LICKER_ANIM_ID_LEAP_LAND, 0, 0) != 0) {
            work->state.w = LICKER_RTN_LEAP_DONE;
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
        if ((F5_PTR_ADDR(work) << 1) & 1U) {
            work->blood_step = 0;
        }
        camutil_rotate_vec_y((((GameStateBloodAngleView *)g_game_state)->death_facing_hemi << 27) >> 16, &buf.v[work->blood_step >> 1], &buf.v[work->blood_step >> 1]);
        licker_lab_spawn_esp_part(g_player_actor, 0, 2, LICKER_LEAP_BLOOD_ESP_SCALE, 0, 0, &buf.v[work->blood_step >> 1]);
    }
    if (++work->blood_step == 7) {
        work->extra_cb = 0;
    }
}
