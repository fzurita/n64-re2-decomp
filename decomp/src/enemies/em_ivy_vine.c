/* enemies/em_ivy_vine.c (32 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"

#define IVY_GAME_FLAG_PAUSED          0x20000000
#define IVY_SPAWN_FLAG_COOLDOWN_OWNER 0x10
#define IVY_VINE_MAX_HP               0xFA
#define IVY_HIT_REACT_DEFAULT         (-0x7E)
#define IVY_TIP_COL_SIZE_XY           0x60
#define IVY_TIP_COL_SIZE_Z            0x200
#define IVY_TIP_COL_HEIGHT            0x138
#define IVY_BODY_COL_RADIUS           0x320
#define IVY_BODY_COL_HEIGHT           0x1F4
#define IVY_BE_FLAG_INIT_A            0x0C000000
#define IVY_BE_FLAG_INIT_B            0x1404
#define IVY_ANIM_STEP_HALF            0x100
#define IVY_SHADOW_SIZE_PACK          0x02BC0258
#define IVY_HIDE_EMERGE_ANGLE         0x2F8
#define IVY_HIDE_CLOSE_DIST           0x9C4U
#define IVY_HIDE_DETECT_DIST          0xBB8U
#define IVY_HIDE_SFX_COOLDOWN_MAX     0x3C
#define IVY_ANIM_BLEND_SLOW           0xF00
#define IVY_HIDE_PULLBACK_VEL         0x190
#define IVY_INVULN_HIDDEN             0x80
#define IVY_EMERGE_MOVE_FRAMES        0xB
#define IVY_EMERGE_VEL_X              0x32
#define IVY_PART_STRIDE               0x178
#define IVY_PART_WORLD_POS_OFS        0x4C
#define IVY_SWAY_LUNGE_DIST           0x384
#define IVY_SWAY_TIMER_BASE           0x3C
#define IVY_SWAY_TURN_RATE            0x20
#define IVY_SWAY_YAW_CLAMP            0x180
#define IVY_LUNGE_GRAB_DIST           0x258
#define IVY_GRAB_ACTIVE_FLAG          0x80
#define IVY_RTN_LUNGE                 0x01030000
#define IVY_RTN_GRAB                  0x01040000
#define IVY_RTN_RETRACT               0x01050000
#define IVY_RTN_HOLD                  0x01060000
#define IVY_RTN_DORMANT               0x01070000
#define IVY_ANIM_LUNGE                0x03000F00
#define IVY_ANIM_RETRACT              0x04000F00
#define IVY_ANIM_GRAB_HOLD            0x05000F00
#define IVY_ANIM_PL_BREAK_FREE        0x01000700
#define IVY_LUNGE_TURN_RATE           0x30
#define PL_RTN_EVENT_GRABBED          0x05000000
#define GAMESTATE_PAGE_18000          0x18000
#define IVY_RUMBLE_STRONG             0xFA
#define IVY_RUMBLE_MED                0xB4
#define IVY_RUMBLE_RAMP_DUR           0x64
#define IVY_RUMBLE_RAMP_START         0x32
#define IVY_GRAB_STRUGGLE_TIME        0x96
#define IVY_GRAB_COOLDOWN_FRAMES      0x78
#define IVY_RETRACT_TIMER_BASE        0x1E
#define IVY_RETRACT_VEL_X             0x1E
#define IVY_ESP_DIE_SPLASH            0x21000
#define IVY_SFX_PL_GRAB_BASE          0x04000001

typedef struct {
    u32 active_flags;
    u32 routine_word;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad34[0x32];
    u16 rot_y;
    u8 pad68[0xC4];
    s16 col_radius_x;
    s16 col_radius_z;
    s16 col_offset_x;
    s16 col_offset_y;
    s16 col_size_x;
    s16 col_size_y;
    s16 col_size_z;
    s16 col_height;
    u8 pad13C[0x6E];
    u16 spawn_params;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u32 anim_cmd;
    u8 pad1EC[1];
    s8 hit_react_0;
    s8 hit_react_1;
    s8 hit_react_2;
    u8 pad1F0[2];
    s16 hp;
    s16 ai_timer;
    u8 pad1F6[0x12];
    u8 shadow_work[0x2C];
    F5_PTR_CELL(Re2PartsWork) parts_ptr;
    u8 pad238[0x24];
    s8 damage_state;
    u8 hit_part_idx;
    u8 pad25E[6];
    s16 dmg_dir_x;
    u8 pad266[2];
    s16 dmg_dir_y;
    u8 pad26A[2];
    s16 dmg_dir_z;
    u8 pad26E[1];
    s8 invuln_flags;
    u8 pad270[0x14];
    s32 col_layer_mask;
    u8 pad288[2];
    s16 col_body_radius;
    u8 pad28C[0x28];
    u16 home_rot_y;
    s32 home_pos_x;
    s32 home_pos_z;
    s16 emerged_flag;
} IvyVineInitWork;
typedef void (*IvyVinePlayerGrabCbFn)(void *);
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pad2C;
    s32 pos_z;
    u8 pad34[0x177];
    u8 spawn_subtype;
    u8 pad1AC[0xC3];
    s8 invuln_flags;
    u8 pad270[0x1C];
    u32 player_dist;
    u8 pad290[0x28];
    s32 home_pos_x;
    s32 home_pos_z;
    s16 emerged_flag;
} IvyVineHideWork;
typedef struct IvyVineActor {
    u32 active_flags;
    s32 routine_word;
    u8 pad_8[0x20];
    s32 pos_x;
    u8 pad_2c[0x4];
    s32 pos_z;
    u8 pad_34[0x32];
    u16 rot_y;
    u8 pad_68[0xc4];
    s16 col_radius_x;
    s16 col_radius_z;
    s16 col_offset_x;
    s16 col_offset_y;
    s16 col_size_x;
    s16 col_size_y;
    s16 col_size_z;
    s16 col_height;
    u8 pad_13c[0x6e];
    u16 spawn_params;
    u8 pad_1ac[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    Re2RoutineState anim_cmd;
    u8 pad_1ec[0x1];
    s8 hit_react_0;
    s8 hit_react_1;
    s8 hit_react_2;
    u8 pad_1f0[0x2];
    s16 hp;
    s16 ai_timer;
    u8 pad_1f6[0x12];
    u8 shadow_work[44];
    s32 parts_base_addr;
    u8 pad_238[0x24];
    s8 damage_state;
    u8 hit_part_idx;
    u8 pad_25e[0x6];
    s16 dmg_dir_x;
    u8 pad_266[0x2];
    s16 dmg_dir_y;
    u8 pad_26a[0x2];
    s16 dmg_dir_z;
    u8 pad_26e[0x1];
    s8 invuln_flags;
    u8 pad_270[0x14];
    s32 col_layer_mask;
    u8 pad_288[0x2];
    s16 col_body_radius;
    u8 pad_28c[0x28];
    u16 home_rot_y;
    s32 home_pos_x;
    s32 home_pos_z;
    s16 emerged_flag;
} IvyVineActor;
typedef struct IvyVineSegmentRow { u8 pad_0[0x2]; u8 tip_part_id; u8 pad_end[0x4]; } IvyVineSegmentRow;
typedef struct IvyVineLungeSegRow { u8 pad_0[0x2]; u8 tip_part_id; u8 pad_end[0x4]; } IvyVineLungeSegRow;
typedef struct {
    u8 seg0, seg1, seg2, seg3, seg4, seg5, seg6;
} IvyVineGrabSegRow;
typedef struct {
    u8 pad00[4];
    union { s32 w; struct { u8 b0, b1, b2, b3; } b; } routine;
    u8 pad08[0x1A2];
    u16 spawn_params;
    u8 pad1AC[0x3C];
    union { s32 w; struct { u8 b0, b1, b2, b3; } b; } anim_ctrl;
    u8 pad1EC[0xA];
    s16 struggle_timer;
    u8 pad1F8[0x2C];
    s32 grab_anim_seq_ptr;
    s32 grab_anim_delta_ptr;
    u8 pad22C[8];
    F5_PTR_CELL(Re2PartsWork) parts_ptr;
} IvyVineGrabWork;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR;
typedef struct {
    u8 pad[0x38];
    u8 world_mtx_base;
    u8 pad2[0x13F];
} IvyVineDiePart;
typedef struct IvyVineExecWork IvyVineExecWork;
struct IvyVineExecWork {
    u32 active_flags;
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 action_step;
            u8 action_sub;
        } parts;
    } routine;
    u8 pad_08[0x20];
    s32 pos_x;
    s32 pos_y;
    s32 pos_z;
    u8 pad_34[0x32];
    union {
        s16 s;
        u16 u;
    } rot_y;
    u8 pad_68[0x142];
    union {
        u16 word;
        struct {
            u8 flags_hi;
            u8 subtype;
        } bytes;
    } spawn_params;
    u8 pad_1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad_1E6[2];
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 anim_frame;
            u8 anim_flags;
            u8 anim_speed;
        } bytes;
    } anim_cmd;
    u8 pad_1EC[6];
    s16 hp;
    s16 ai_timer;
    u8 pad_1F6[0x5A];
    F5_PTR_CELL(IvyVineExecWork) grab_actor;
    u8 pad_254[0x1A];
    u8 damage_type;
    u8 invuln_flags;
    u8 pad_270[0x44];
    union {
        s16 s;
        u16 u;
    } home_rot_y;
    u8 pad_2B6[2];
    s32 home_pos_x;
    s32 home_pos_z;
};

typedef s32 (*IvyVineVoidFn)(void);
typedef s32 (*IvyVineThinkFn)(Re2Actor *);
typedef s32 (*IvyVineExecFn)(Re2Actor *, s32, s32);

extern u8 g_game_state[];
extern u8 k_ivy_vine_segment_part_ids[];
extern s32 g_player_pos;
typedef void (*k_ivy_vine_main_state_tbl_PcFn)(Re2Actor *, s32, s32);
extern F5_FPTR_CELL(k_ivy_vine_main_state_tbl_PcFn) k_ivy_vine_main_state_tbl[];
extern u8 g_ivy_vine_hide_sfx_cooldown;
extern F5_FPTR_CELL(IvyVineVoidFn) k_ivy_vine_move_type_tbl;
typedef void (*k_ivy_vine_type_a_think_tbl_PcFn)(void *);
extern F5_FPTR_CELL(k_ivy_vine_type_a_think_tbl_PcFn) k_ivy_vine_type_a_think_tbl[];
typedef void (*k_ivy_vine_type_a_exec_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_ivy_vine_type_a_exec_tbl_PcFn) k_ivy_vine_type_a_exec_tbl[];
extern F5_FPTR_CELL(IvyVineThinkFn) k_ivy_vine_type_b_think_tbl[];
extern F5_FPTR_CELL(IvyVineExecFn) k_ivy_vine_type_b_exec_tbl[];
extern s32 g_player_state_word;
extern F5_FPTR_CELL(IvyVineVoidFn) k_ivy_vine_damage_react_tbl[];
extern F5_FPTR_CELL(IvyVineVoidFn) k_ivy_vine_death_react_tbl[];
extern F5_FPTR_CELL(IvyVineVoidFn) k_ivy_vine_event_grab_tbl[];

extern void col_resolve_actor_all(void *);
extern s32 blk_path_update_enemy_route(void *, void *, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s16 actor_within_xz_dist(void *, void *, s32);
extern s32 actor_check_struggle_input(void);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern s32 esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern s32 actor_same_facing_hemi(void *, void *);
extern void sndmgr_queue_sfx_3d(u32, void *);
void ivy_vine_set_segments_visible(Re2Actor *actor, u8 vine_side, u8 visible);
void ivy_vine_player_grab_update(void *actor_raw);

void ivy_vine_update(Re2Actor *actor) {
    s32 pad[2];

    blk_path_update_enemy_route(actor, &g_player_pos, 0, 0);
    if (!(((Re2GameState *)g_game_state)->scenario_flags & IVY_GAME_FLAG_PAUSED)) {
        if (((Re2GameState *)g_game_state)->ivy_global_flg != 0 && (actor->status_flags & IVY_SPAWN_FLAG_COOLDOWN_OWNER)) {
            ((Re2GameState *)g_game_state)->ivy_global_flg--;
        }
        if (g_ivy_vine_hide_sfx_cooldown != 0 && (actor->status_flags & IVY_SPAWN_FLAG_COOLDOWN_OWNER)) {
            g_ivy_vine_hide_sfx_cooldown--;
        }
        F5_FPTR_GET(k_ivy_vine_main_state_tbl[actor->routine.bytes.routine_0], k_ivy_vine_main_state_tbl_PcFn)(actor, actor->anim_chunk_ptr, actor->anim_delta_ptr);
        col_resolve_actor_all(actor);
    }
}

void ivy_vine_init(IvyVineInitWork *actor, s32 anim_seq, s32 skel_data) {
    s32 pad[2];
    Re2PartsWork *part;
    u8 i;

    actor->routine_word = RE2_RTN_MOVE_0;
    actor->dmg_dir_z = 0;
    actor->dmg_dir_y = 0;
    actor->dmg_dir_x = 0;
    actor->invuln_flags = 0;
    actor->vel_x = 0;
    actor->vel_z = 0;
    actor->vel_y = 0;
    F5_FPTR_SET(((Re2GameState *)g_game_state)->player_grab_cb, IvyVinePlayerGrabCbFn, &ivy_vine_player_grab_update);
    actor->ai_timer = actor_rand_u8() & BIT_MASK_4;
    actor->hp = IVY_VINE_MAX_HP;
    actor->emerged_flag = 0;
    actor->hit_react_0 = IVY_HIT_REACT_DEFAULT;
    actor->hit_react_1 = IVY_HIT_REACT_DEFAULT;
    actor->hit_react_2 = IVY_HIT_REACT_DEFAULT;
    actor->home_rot_y = actor->rot_y;
    actor->home_pos_x = actor->pos_x;
    actor->home_pos_z = actor->pos_z;
    if (actor->spawn_params & 1) {
        i = 7;
        part = &F5_PTR_GET(actor->parts_ptr, Re2PartsWork)[k_ivy_vine_segment_part_ids[7]];
        actor->damage_state = 0;
        actor->hit_part_idx = k_ivy_vine_segment_part_ids[7];
        part->cur_rot_z = IVY_TIP_COL_SIZE_XY;
        part->ang_vel_x = IVY_TIP_COL_SIZE_XY;
        part->ik_limit_c = IVY_TIP_COL_SIZE_Z;
        part->col_ofs_x = 0;
        part->vel_y = 0;
        part->ik_limit_d = IVY_TIP_COL_HEIGHT;
        do {
            part = &F5_PTR_GET(actor->parts_ptr, Re2PartsWork)[k_ivy_vine_segment_part_ids[i - 1]]; part->flags = 0;
        } while (--i);
        ivy_vine_set_segments_visible((Re2Actor *)actor, 1, 0);
    } else {
        i = 7;
        part = &F5_PTR_GET(actor->parts_ptr, Re2PartsWork)[k_ivy_vine_segment_part_ids[0]];
        actor->damage_state = 0;
        actor->hit_part_idx = k_ivy_vine_segment_part_ids[0];
        part->cur_rot_z = IVY_TIP_COL_SIZE_XY;
        part->ang_vel_x = IVY_TIP_COL_SIZE_XY;
        part->ik_limit_c = IVY_TIP_COL_SIZE_Z;
        part->col_ofs_x = 0;
        part->vel_y = 0;
        part->ik_limit_d = IVY_TIP_COL_HEIGHT;
        do {
            part = &F5_PTR_GET(actor->parts_ptr, Re2PartsWork)[k_ivy_vine_segment_part_ids[i + 6]]; part->flags = 0;
        } while (--i);
        ivy_vine_set_segments_visible((Re2Actor *)actor, 0, 0);
    }
    ((Re2GameState *)g_game_state)->ivy_global_flg = 0;
    g_ivy_vine_hide_sfx_cooldown = 0;
    actor->col_layer_mask = 1;
    actor->col_size_y = IVY_BODY_COL_RADIUS;
    actor->col_size_z = IVY_BODY_COL_RADIUS;
    actor->col_height = IVY_BODY_COL_HEIGHT;
    actor->col_radius_x = IVY_BODY_COL_RADIUS;
    actor->col_radius_z = IVY_BODY_COL_RADIUS;
    actor->col_body_radius = IVY_BODY_COL_RADIUS;
    actor->active_flags |= IVY_BE_FLAG_INIT_A;
    
    actor->col_offset_x = 0;
    actor->col_size_x = 0;
    actor->col_offset_y = 0;
    actor->anim_cmd = 0;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), IVY_ANIM_STEP_HALF);
    actor->active_flags |= IVY_BE_FLAG_INIT_B;
    shadow_alloc_slot(actor->shadow_work, 0, IVY_SHADOW_SIZE_PACK, 0, &F5_PTR_GET(actor->parts_ptr, Re2PartsWork)->world_x.w);
}

void ivy_vine_move(IvyVineExecWork *actor) {
    F5_FPTR_GET((&k_ivy_vine_move_type_tbl)[actor->spawn_params.word & 1], IvyVineVoidFn)();
}

void ivy_vine_move_type_a(IvyVineExecWork *actor, s32 anim_seq, s32 skel_data) {
    F5_FPTR_GET(k_ivy_vine_type_a_think_tbl[actor->routine.parts.sub_state], k_ivy_vine_type_a_think_tbl_PcFn)(actor);
    F5_FPTR_GET(k_ivy_vine_type_a_exec_tbl[actor->routine.parts.sub_state], k_ivy_vine_type_a_exec_tbl_PcFn)(actor, anim_seq, skel_data);
}

void ivy_vine_move_type_b(Re2Actor *actor, s32 anim_seq, s32 skel_data) {
    F5_FPTR_GET(k_ivy_vine_type_b_think_tbl[actor->routine.bytes.routine_1], IvyVineThinkFn)(actor);
    F5_FPTR_GET(k_ivy_vine_type_b_exec_tbl[actor->routine.bytes.routine_1], IvyVineExecFn)(actor, anim_seq, skel_data);
}

void ivy_vine_hide_think(IvyVineHideWork *actor) {
    u32 dist;
    s16 r1;
    s16 r2;

    dist = actor->player_dist;
    r1 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    r2 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, IVY_HIDE_EMERGE_ANGLE);
    if (dist < IVY_HIDE_CLOSE_DIST && r1 == 0 && actor->routine.b.b2 >= 2) {
        actor->routine.w = RE2_RTN_MOVE_1;
        ivy_vine_set_segments_visible((Re2Actor *)actor, actor->spawn_subtype & 1, 1);
        actor->pos_x = actor->home_pos_x;
        actor->pos_z = actor->home_pos_z;
        actor->invuln_flags = 0;
        if (actor->emerged_flag == 1) {
            if (g_ivy_vine_hide_sfx_cooldown == 0) {
                sndmgr_queue_actor_sfx(4, actor);
                g_ivy_vine_hide_sfx_cooldown = IVY_HIDE_SFX_COOLDOWN_MAX;
            }
        } else {
            actor->emerged_flag = 1;
        }
    } else if (dist < IVY_HIDE_DETECT_DIST && r2 == 0 && actor->routine.b.b2 == 2) {
        actor->routine.b.b2 = 3;
        ivy_vine_set_segments_visible((Re2Actor *)actor, actor->spawn_subtype & 1, 1);
        actor->invuln_flags = 0;
        if (actor->emerged_flag == 1) {
            if (g_ivy_vine_hide_sfx_cooldown == 0) {
                sndmgr_queue_actor_sfx(4, actor);
                g_ivy_vine_hide_sfx_cooldown = IVY_HIDE_SFX_COOLDOWN_MAX;
            }
        } else {
            actor->emerged_flag = 1;
        }
    }
}

enum IvyVineHideStep {
    IVY_VINE_HIDE_INIT   = 0,
    IVY_VINE_HIDE_DELAY  = 1,
    IVY_VINE_HIDE_WAIT   = 2,
    IVY_VINE_HIDE_EMERGE = 3
};

enum IvyVineSwayStep {
    IVY_VINE_SWAY_INIT = 0,
    IVY_VINE_SWAY_LOOP = 1
};

enum IvyVineLungeStep {
    IVY_VINE_LUNGE_INIT   = 0,
    IVY_VINE_LUNGE_STRIKE = 1,
    IVY_VINE_LUNGE_END    = 2
};

enum IvyVineGrabStep {
    IVY_VINE_GRAB_START    = 0,
    IVY_VINE_GRAB_STRUGGLE = 1,
    IVY_VINE_GRAB_RELEASE  = 2
};

enum IvyVineRetractStep {
    IVY_VINE_RETRACT_INIT = 0,
    IVY_VINE_RETRACT_PULL = 1
};

enum IvyVineHoldStep {
    IVY_VINE_HOLD_INIT = 0,
    IVY_VINE_HOLD_WAIT = 1,
    IVY_VINE_HOLD_DONE = 2
};

enum IvyVinePlayerGrabStep {
    IVY_VINE_PL_GRAB_INIT       = 0,
    IVY_VINE_PL_GRAB_HELD       = 1,
    IVY_VINE_PL_GRAB_BREAK_INIT = 2,
    IVY_VINE_PL_GRAB_BREAK_ANIM = 3,
    IVY_VINE_PL_GRAB_FINISH     = 4
};

void ivy_vine_hide_exec(IvyVineExecWork *actor, s32 anim_seq, s32 skel_data) {
    switch (actor->routine.parts.action_step) {
    case IVY_VINE_HIDE_INIT:
        actor->anim_cmd.word = IVY_ANIM_BLEND_SLOW;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), IVY_ANIM_STEP_HALF);
        actor->routine.parts.action_step = 1;
        actor->vel_x = IVY_HIDE_PULLBACK_VEL;
        actor->vel_z = 0;
        actor->vel_y = 0;
        actor->rot_y.u = actor->home_rot_y.u;
        actor->pos_x = actor->home_pos_x;
        actor->pos_z = actor->home_pos_z;
        actor->invuln_flags |= IVY_INVULN_HIDDEN;
        actor_apply_local_vel_xz(actor, ANGLE_180);
    case IVY_VINE_HIDE_DELAY:
        if (--actor->ai_timer == -1) {
            actor->routine.parts.action_step = 2;
        }
        break;
    case IVY_VINE_HIDE_WAIT:
        break;
    case IVY_VINE_HIDE_EMERGE:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), IVY_ANIM_STEP_HALF) != 0) {
            actor->routine.word = RE2_RTN_MOVE_1;
            actor->pos_x = actor->home_pos_x;
            actor->pos_z = actor->home_pos_z;
        } else if (actor->anim_cmd.bytes.anim_frame < IVY_EMERGE_MOVE_FRAMES) {
            actor->vel_x = IVY_EMERGE_VEL_X;
            actor->vel_z = 0;
            actor->vel_y = 0;
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    }
}

void ivy_vine_sway_think(IvyVineActor *actor) {
    u8 pad[4];
    if ((actor_within_xz_dist(&g_player_pos, F5_PTR(void, actor->parts_base_addr + (((IvyVineSegmentRow *)k_ivy_vine_segment_part_ids)[actor->spawn_params & 1].tip_part_id * IVY_PART_STRIDE) + IVY_PART_WORLD_POS_OFS), IVY_SWAY_LUNGE_DIST) << 16) != 0) {
        actor->routine_word = IVY_RTN_LUNGE;
    }
}

void ivy_vine_sway_exec(IvyVineExecWork *actor, s32 anim_seq, s32 skel_data) {
    switch (actor->routine.parts.action_step) {
    case IVY_VINE_SWAY_INIT:
        actor->anim_cmd.word = (((actor_rand_u8() & 1) + 1) << 24) + IVY_ANIM_BLEND_SLOW;
        actor->routine.parts.action_step = 1;
        actor->ai_timer = (actor_rand_u8() & BIT_MASK_5) + IVY_SWAY_TIMER_BASE;
        if (actor_rand_u8() & 1) {
            if (actor_rand_u8() & 1) {
                sndmgr_queue_actor_sfx(0, actor);
            } else {
                sndmgr_queue_actor_sfx(1, actor);
            }
        }
    case IVY_VINE_SWAY_LOOP:
        actor->rot_y.s += actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, IVY_SWAY_TURN_RATE);
        if (actor->rot_y.s > actor->home_rot_y.s + IVY_SWAY_YAW_CLAMP) {
            actor->rot_y.s = actor->home_rot_y.s + IVY_SWAY_YAW_CLAMP;
        }
        if (actor->rot_y.s < actor->home_rot_y.s - IVY_SWAY_YAW_CLAMP) {
            actor->rot_y.s = actor->home_rot_y.s - IVY_SWAY_YAW_CLAMP;
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), IVY_ANIM_STEP_HALF);
        if (--actor->ai_timer == -1) {
            actor->routine.word = IVY_RTN_RETRACT;
        }
        break;
    }
}

void ivy_vine_unused_think(void) {

}

void ivy_vine_unused_exec(void) {

}

void ivy_vine_lunge_think(IvyVineActor *actor) {
    s32 pad[2];

    if ((actor_within_xz_dist(&g_player_pos, F5_PTR(void, actor->parts_base_addr + (((IvyVineLungeSegRow *)k_ivy_vine_segment_part_ids)[actor->spawn_params & 1].tip_part_id * IVY_PART_STRIDE) + IVY_PART_WORLD_POS_OFS), IVY_LUNGE_GRAB_DIST) != 0) && ((u8) actor->anim_cmd.bytes.routine_1 >= 5U) && (((Re2GameState *)g_game_state)->ivy_global_flg == 0)) {
        if (!(((Re2GameState *)g_game_state)->player_invuln_flg & IVY_GRAB_ACTIVE_FLAG)) {
            actor->routine_word = IVY_RTN_GRAB;
            ((Re2GameState *)g_game_state)->player_invuln_flg |= IVY_GRAB_ACTIVE_FLAG;
            return;
        }
        actor->routine_word = IVY_RTN_HOLD;
    }
}

void ivy_vine_lunge_exec(IvyVineExecWork *actor, s32 anim_seq, s32 skel_data) {
    u8 action_step;

    action_step = actor->routine.parts.action_step;
    switch (action_step) {
    case IVY_VINE_LUNGE_INIT:
        actor->anim_cmd.word = IVY_ANIM_LUNGE;
        actor->routine.parts.action_step = 1U;
    case IVY_VINE_LUNGE_STRIKE:
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, IVY_LUNGE_TURN_RATE);
        actor->routine.parts.action_step = (u8) (actor->routine.parts.action_step + skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), IVY_ANIM_STEP_HALF));
        return;
    case IVY_VINE_LUNGE_END:
        actor->routine.word = IVY_RTN_RETRACT;
        return;
    }
}

void ivy_vine_grab_think(void) {

}

typedef struct {
    u8 pad00[0x1AA8];
    s32 player_pos_x;
} GameStatePage18000;

s32 ivy_vine_grab_exec(IvyVineGrabWork *actor, s32 anim_seq, s32 skel_data) {
    Re2PartsWork *p;

    switch (actor->routine.b.b2) {
    case IVY_VINE_GRAB_START:
        actor->routine.b.b2 = 1;
        actor->anim_ctrl.w = IVY_ANIM_GRAB_HOLD;
        p = &F5_PTR_GET(actor->parts_ptr, Re2PartsWork)[k_ivy_vine_segment_part_ids[(actor->spawn_params & 1) * 7 + 2]];
        ((Re2GameState *)g_game_state)->player_pos_x.w = p->world_x.w;
        ((Re2GameState *)g_game_state)->player_pos_z.w = p->world_z.w;
        F5_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, IvyVineGrabWork, actor);
        ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->grab_anim_seq_ptr;
        g_player_state_word = PL_RTN_EVENT_GRABBED;
        ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->grab_anim_delta_ptr;
        pad_rumble_add_small(4, 0);
        {
            GameStatePage18000 *tmp = F5_PTR(GameStatePage18000, (F5_PTR_ADDR(g_game_state) + GAMESTATE_PAGE_18000) + ((F5_PTR_ADDR(actor) << 2) & 1U));
            if ((F5_PTR_ADDR(actor) << 1) & 1U) {
                tmp->player_pos_x = 0;
            }
        }
        pad_rumble_add_large(4, IVY_RUMBLE_STRONG, 0);
#if defined(__mips__) || defined(_MIPS_SZPTR)
        { s32 ret = ((s32 (*)(s32, s32, s32, s32))pad_rumble_add_ramp)(IVY_RUMBLE_RAMP_DUR, IVY_RUMBLE_RAMP_START, IVY_GRAB_STRUGGLE_TIME, 0); actor->struggle_timer = IVY_GRAB_STRUGGLE_TIME; return ret; }
#else
        pad_rumble_add_ramp(IVY_RUMBLE_RAMP_DUR, IVY_RUMBLE_RAMP_START, IVY_GRAB_STRUGGLE_TIME, 0);
        actor->struggle_timer = IVY_GRAB_STRUGGLE_TIME;
        return 0;
#endif
    case IVY_VINE_GRAB_STRUGGLE:
        if (actor->anim_ctrl.b.b1 == 0) {
            pad_rumble_add_small(2, 0);
            pad_rumble_add_large(1, IVY_RUMBLE_MED, 0);
            pad_rumble_add_large(2, IVY_RUMBLE_STRONG, 1);
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 5 : 7, actor);
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), IVY_ANIM_STEP_HALF);
        { s32 d = actor_check_struggle_input() * 2 + 1; actor->struggle_timer -= d; }
        if (actor->struggle_timer < 0) {
            actor->routine.b.b2 = 2;
            ((Re2GameState *)g_game_state)->player_routine_2 = 2;
        }
        break;
    case IVY_VINE_GRAB_RELEASE:
        ((Re2GameState *)g_game_state)->ivy_global_flg = IVY_GRAB_COOLDOWN_FRAMES;
        actor->routine.w = IVY_RTN_RETRACT;
        break;
    }
}

void ivy_vine_retract_think(void) {

}

void ivy_vine_retract_exec(IvyVineExecWork *actor, s32 anim_seq, s32 skel_data) {
    u8 action_step;

    action_step = actor->routine.parts.action_step;
    switch (action_step) {                              
    case IVY_VINE_RETRACT_INIT:
        actor->anim_cmd.word = IVY_ANIM_RETRACT;
        actor->routine.parts.action_step = 1U;
        actor->invuln_flags = (u8) (actor->invuln_flags | IVY_INVULN_HIDDEN);
        sndmgr_queue_actor_sfx(6, actor);
        
    case IVY_VINE_RETRACT_PULL:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), IVY_ANIM_STEP_HALF) != 0) {
            actor->ai_timer = (s16) ((actor_rand_u8() & BIT_MASK_5) + IVY_RETRACT_TIMER_BASE);
            ivy_vine_set_segments_visible((Re2Actor *)actor, actor->spawn_params.bytes.subtype & 1, 0);
            actor->routine.word = IVY_RTN_DORMANT;
            actor->hp = -1;
            actor->invuln_flags = (u8) (actor->invuln_flags | IVY_INVULN_HIDDEN);
        }
        actor->vel_x = IVY_RETRACT_VEL_X;
        actor->vel_z = 0;
        actor->vel_y = 0;
        actor_apply_local_vel_xz(actor, ANGLE_180);
        return;
    }
}

void ivy_vine_hold_think(void) {

}

void ivy_vine_hold_exec(IvyVineExecWork *actor, s32 anim_seq, s32 skel_data) {
    switch (actor->routine.parts.action_step) {
    case IVY_VINE_HOLD_INIT:
        actor->anim_cmd.word = IVY_ANIM_GRAB_HOLD;
        actor->routine.parts.action_step = 1;
        break;
    case IVY_VINE_HOLD_WAIT:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), IVY_ANIM_STEP_HALF);
        if (!(((Re2GameState *)g_game_state)->player_invuln_flg & IVY_GRAB_ACTIVE_FLAG)) {
            actor->routine.parts.action_step = 2;
        }
        break;
    case IVY_VINE_HOLD_DONE:
        actor->routine.word = RE2_RTN_MOVE_1;
        break;
    }
}

void ivy_vine_dormant_think(void) {

}

void ivy_vine_dormant_exec(void) {

}

void ivy_vine_damage(IvyVineExecWork *actor) {
    u8 pad[4];
    F5_FPTR_GET(k_ivy_vine_damage_react_tbl[actor->damage_type], IvyVineVoidFn)();
}

void ivy_vine_damage_retract(IvyVineExecWork *actor) {
    s32 pad[14];

    actor->routine.word = IVY_RTN_RETRACT;
    actor->invuln_flags |= IVY_INVULN_HIDDEN;
    if (actor_rand_u8() & 1) {
        sndmgr_queue_actor_sfx(2, actor);
    } else {
        sndmgr_queue_actor_sfx(3, actor);
    }
}

void ivy_vine_die(IvyVineExecWork *actor) {
    F5_FPTR_GET(k_ivy_vine_death_react_tbl[actor->damage_type], IvyVineVoidFn)();
}

void ivy_vine_die_retract(Re2Actor *actor) {
    SVECTOR vec;
    void *ptr = &F5_PTR_GET(actor->parts, IvyVineDiePart)[k_ivy_vine_segment_part_ids[(actor->status_flags & 1) * 7]].world_mtx_base;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    esp_spawn_basic(IVY_ESP_DIE_SPLASH, actor->rot_y.s, ptr, &vec);
    actor->hp = IVY_VINE_MAX_HP;
    actor->routine.s_word = IVY_RTN_RETRACT;
    actor->invuln_timer |= IVY_INVULN_HIDDEN;
    if (actor_rand_u8() & 1) {
        sndmgr_queue_actor_sfx(2, actor);
    } else {
        sndmgr_queue_actor_sfx(3, actor);
    }
}

void ivy_vine_event(IvyVineExecWork *actor) {
    F5_FPTR_GET(k_ivy_vine_event_grab_tbl[actor->routine.parts.sub_state], IvyVineVoidFn)();
}

void ivy_vine_stub_a(void) {

}

void ivy_vine_dead_noop(void) {

}

void ivy_vine_grab_dispatch_alt(IvyVineExecWork *actor) {
    F5_FPTR_GET(k_ivy_vine_event_grab_tbl[actor->routine.parts.sub_state], IvyVineVoidFn)();
}

void ivy_vine_set_segments_visible(Re2Actor *actor, u8 vine_side, u8 visible) {
    u8 i;
    Re2PartsWork *p;
    u8 *tbl;
    s32 base;

    i = 7;
    tbl = k_ivy_vine_segment_part_ids;
    base = vine_side * 7 - 1;
    do {
        p = &F5_PTR_GET(actor->parts, Re2PartsWork)[*F5_PTR(u8, (u32)(i + base) + F5_PTR_ADDR(tbl))];
        if (visible) {
            p->flags |= 1;
        } else {
            p->flags &= ~1;
        }
    } while (--i);
    if (visible) {
        actor->be_flg &= ~2;
    } else {
        actor->be_flg |= 2;
    }
}

void ivy_vine_player_grab_update(void *actor_raw) {
    IvyVineExecWork *actor = (IvyVineExecWork *)actor_raw;
    F5_FPTR_GET(k_ivy_vine_event_grab_tbl[actor->routine.parts.sub_state], IvyVineVoidFn)();
}

void ivy_vine_player_grab_exec(IvyVineExecWork *actor, s32 anim_seq, s32 skel_data) {
    s32 same_hemi;
    u8 action_step;
    IvyVineExecWork *grab_actor;

    action_step = actor->routine.parts.action_step;
    grab_actor = F5_PTR_GET(actor->grab_actor, IvyVineExecWork);
    switch (action_step) {
    case IVY_VINE_PL_GRAB_INIT:
        actor->anim_cmd.word = IVY_ANIM_BLEND_SLOW;
        actor->routine.parts.action_step = 1U;
        sndmgr_queue_sfx_3d((((actor_rand_u8() & 1) + 1) << 16) | IVY_SFX_PL_GRAB_BASE, &actor->pos_x);
        same_hemi = actor_same_facing_hemi(actor, grab_actor);
        actor_turn_toward_xz(actor, grab_actor->pos_x, grab_actor->pos_z, ANGLE_180);
        if (same_hemi & BYTE_MASK) {
            actor->rot_y.u = (u16) (actor->rot_y.u + ANGLE_180);
        }
    case IVY_VINE_PL_GRAB_HELD:
        skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), IVY_ANIM_STEP_HALF);
        break;
    case IVY_VINE_PL_GRAB_BREAK_INIT:
        actor->anim_cmd.word = IVY_ANIM_PL_BREAK_FREE;
        actor->routine.parts.action_step = 3U;
    case IVY_VINE_PL_GRAB_BREAK_ANIM:
        actor->routine.parts.action_step = (u8) (actor->routine.parts.action_step + skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_seq), F5_PTR(void, skel_data), IVY_ANIM_STEP_HALF));
        break;
    case IVY_VINE_PL_GRAB_FINISH:
        actor->routine.word = RE2_RTN_MOVE_0;
        ((Re2GameState *)g_game_state)->player_invuln_flg &= BIT_MASK_7;
        break;
    }
}
