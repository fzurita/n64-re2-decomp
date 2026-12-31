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
#define IVY_RTN_LUNGE                 RE2_BE4(0x01030000)
#define IVY_RTN_GRAB                  RE2_BE4(0x01040000)
#define IVY_RTN_RETRACT               RE2_BE4(0x01050000)
#define IVY_RTN_HOLD                  RE2_BE4(0x01060000)
#define IVY_RTN_DORMANT               RE2_BE4(0x01070000)
#define IVY_ANIM_LUNGE                RE2_BE4(0x03000F00)
#define IVY_ANIM_RETRACT              RE2_BE4(0x04000F00)
#define IVY_ANIM_GRAB_HOLD            RE2_BE4(0x05000F00)
#define IVY_ANIM_PL_BREAK_FREE        RE2_BE4(0x01000700)
#define IVY_LUNGE_TURN_RATE           0x30
#define PL_RTN_EVENT_GRABBED          RE2_BE4(0x05000000)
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

typedef struct IvyVineActor IvyVineActor;
struct IvyVineActor {
    u32 active_flags; /* 0x0 */
    Re2RoutineState routine; /* 0x4 */
    u8 pad_08[0x20];
    s32 pos_x; /* 0x28 */
    s32 pos_y; /* 0x2c */
    s32 pos_z; /* 0x30 */
    u8 pad_34[0x32];
    Re2I16 rot_y; /* 0x66 */
    u8 pad_68[0xC4];
    s16 col_radius_x; /* 0x12c */
    s16 col_radius_z; /* 0x12e */
    s16 col_offset_x; /* 0x130 */
    s16 col_offset_y; /* 0x132 */
    s16 col_size_x; /* 0x134 */
    s16 col_size_y; /* 0x136 */
    s16 col_size_z; /* 0x138 */
    s16 col_height; /* 0x13a */
    u8 pad_13c[0x6E];
    union {
        u16 word;
        struct {
            RE2_BE_PAIR(u8 flags_hi, u8 subtype);
        } bytes;
    } spawn_params; /* 0x1aa */
    u8 pad_1ac[0x34];
    s16 vel_x; /* 0x1e0 */
    s16 vel_y; /* 0x1e2 */
    s16 vel_z; /* 0x1e4 */
    u8 pad_1e6[2];
    Re2RoutineState anim_cmd; /* 0x1e8 */
    u8 pad_1ec[1];
    s8 hit_react_0; /* 0x1ed */
    s8 hit_react_1; /* 0x1ee */
    s8 hit_react_2; /* 0x1ef */
    u8 pad_1f0[2];
    s16 hp; /* 0x1f2 */
    s16 ai_timer; /* 0x1f4 */
    s16 struggle_timer; /* 0x1f6 */
    u8 pad_1f8[0x10];
    u8 shadow_work[0x1C]; /* 0x208 */
    s32 grab_anim_seq_ptr; /* 0x224 */
    s32 grab_anim_delta_ptr; /* 0x228 */
    u8 pad_22c[8];
    Re2Word32 parts; /* 0x234 */
    u8 pad_238[0x18];
    RE2_PTR_CELL(IvyVineActor) grab_actor; /* 0x250 */
    u8 pad_254[8];
    s8 damage_state; /* 0x25c */
    u8 hit_part_idx; /* 0x25d */
    u8 pad_25e[6];
    s16 dmg_dir_x; /* 0x264 */
    u8 pad_266[2];
    s16 dmg_dir_y; /* 0x268 */
    u8 pad_26a[2];
    s16 dmg_dir_z; /* 0x26c */
    u8 damage_type; /* 0x26e */
    Re2I8 invuln_flags; /* 0x26f */
    u8 pad_270[0x14];
    s32 col_layer_mask; /* 0x284 */
    u8 pad_288[2];
    s16 col_body_radius; /* 0x28a */
    u32 player_dist; /* 0x28c */
    u8 pad_290[0x24];
    Re2I16 home_rot_y; /* 0x2b4 */
    u8 pad_2b6[2];
    s32 home_pos_x; /* 0x2b8 */
    s32 home_pos_z; /* 0x2bc */
    s16 emerged_flag; /* 0x2c0 */
};
typedef void (*IvyVinePlayerGrabCbFn)(void *, s32, s32);
typedef struct {
    u8 seg0, seg1, seg2, seg3, seg4, seg5, seg6;
} IvyVineSegRow;

typedef s32 (*IvyVineStateFn)(void *, s32, s32);
typedef s32 (*IvyVineThinkFn)(Re2Actor *);
typedef s32 (*IvyVineExecFn)(Re2Actor *, s32, s32);

extern u8 g_game_state[];
extern u8 k_ivy_vine_segment_part_ids[];
extern s32 g_player_pos;
typedef void (*k_ivy_vine_main_state_tbl_PcFn)(Re2Actor *, s32, s32);
extern RE2_FPTR_CELL(k_ivy_vine_main_state_tbl_PcFn) k_ivy_vine_main_state_tbl[];
extern u8 g_ivy_vine_hide_sfx_cooldown;
extern RE2_FPTR_CELL(IvyVineStateFn) k_ivy_vine_move_type_tbl;
typedef void (*k_ivy_vine_type_a_think_tbl_PcFn)(void *);
extern RE2_FPTR_CELL(k_ivy_vine_type_a_think_tbl_PcFn) k_ivy_vine_type_a_think_tbl[];
typedef void (*k_ivy_vine_type_a_exec_tbl_PcFn)(void *, s32, s32);
extern RE2_FPTR_CELL(k_ivy_vine_type_a_exec_tbl_PcFn) k_ivy_vine_type_a_exec_tbl[];
extern RE2_FPTR_CELL(IvyVineThinkFn) k_ivy_vine_type_b_think_tbl[];
extern RE2_FPTR_CELL(IvyVineExecFn) k_ivy_vine_type_b_exec_tbl[];
extern s32 g_player_state_word;
extern RE2_FPTR_CELL(IvyVineStateFn) k_ivy_vine_damage_react_tbl[];
extern RE2_FPTR_CELL(IvyVineStateFn) k_ivy_vine_death_react_tbl[];
extern RE2_FPTR_CELL(IvyVineStateFn) k_ivy_vine_event_grab_tbl[];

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
extern s32 esp_spawn_basic(s32, s32, void *, Re2SVec *);
extern s32 actor_same_facing_hemi(void *, void *);
extern void sndmgr_queue_sfx_3d(u32, void *);
void ivy_vine_set_segments_visible(Re2Actor *actor, u8 vine_side, u8 visible);
void ivy_vine_player_grab_update(void *actor_raw, s32 anim_seq, s32 skel_data);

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
        RE2_FPTR_GET(k_ivy_vine_main_state_tbl[actor->routine.bytes.routine_0], k_ivy_vine_main_state_tbl_PcFn)(actor, actor->anim_chunk_ptr, actor->anim_delta_ptr);
        col_resolve_actor_all(actor);
    }
}

void ivy_vine_init(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    s32 pad[2];
    Re2PartsWork *part;
    u8 i;

    actor->routine.word = RE2_RTN_MOVE_0;
    actor->dmg_dir_z = 0;
    actor->dmg_dir_y = 0;
    actor->dmg_dir_x = 0;
    actor->invuln_flags.s = 0;
    actor->vel_x = 0;
    actor->vel_z = 0;
    actor->vel_y = 0;
    RE2_FPTR_SET(((Re2GameState *)g_game_state)->player_grab_cb, IvyVinePlayerGrabCbFn, &ivy_vine_player_grab_update);
    actor->ai_timer = actor_rand_u8() & BIT_MASK_4;
    actor->hp = IVY_VINE_MAX_HP;
    actor->emerged_flag = 0;
    actor->hit_react_0 = IVY_HIT_REACT_DEFAULT;
    actor->hit_react_1 = IVY_HIT_REACT_DEFAULT;
    actor->hit_react_2 = IVY_HIT_REACT_DEFAULT;
    actor->home_rot_y.u = actor->rot_y.u;
    actor->home_pos_x = actor->pos_x;
    actor->home_pos_z = actor->pos_z;
    if (actor->spawn_params.word & 1) {
        i = 7;
        part = &RE2_PTR_GET(actor->parts.p, Re2PartsWork)[k_ivy_vine_segment_part_ids[7]];
        actor->damage_state = 0;
        actor->hit_part_idx = k_ivy_vine_segment_part_ids[7];
        part->cur_rot_z = IVY_TIP_COL_SIZE_XY;
        part->ang_vel_x = IVY_TIP_COL_SIZE_XY;
        part->ik_limit_c = IVY_TIP_COL_SIZE_Z;
        part->col_ofs_x = 0;
        part->vel_y = 0;
        part->ik_limit_d = IVY_TIP_COL_HEIGHT;
        do {
            part = &RE2_PTR_GET(actor->parts.p, Re2PartsWork)[k_ivy_vine_segment_part_ids[i - 1]]; part->flags = 0;
        } while (--i);
        ivy_vine_set_segments_visible((Re2Actor *)actor, 1, 0);
    } else {
        i = 7;
        part = &RE2_PTR_GET(actor->parts.p, Re2PartsWork)[k_ivy_vine_segment_part_ids[0]];
        actor->damage_state = 0;
        actor->hit_part_idx = k_ivy_vine_segment_part_ids[0];
        part->cur_rot_z = IVY_TIP_COL_SIZE_XY;
        part->ang_vel_x = IVY_TIP_COL_SIZE_XY;
        part->ik_limit_c = IVY_TIP_COL_SIZE_Z;
        part->col_ofs_x = 0;
        part->vel_y = 0;
        part->ik_limit_d = IVY_TIP_COL_HEIGHT;
        do {
            part = &RE2_PTR_GET(actor->parts.p, Re2PartsWork)[k_ivy_vine_segment_part_ids[i + 6]]; part->flags = 0;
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
    actor->anim_cmd.word = 0;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), IVY_ANIM_STEP_HALF);
    actor->active_flags |= IVY_BE_FLAG_INIT_B;
    shadow_alloc_slot(actor->shadow_work, 0, IVY_SHADOW_SIZE_PACK, 0, &RE2_PTR_GET(actor->parts.p, Re2PartsWork)->world_x.w);
}

void ivy_vine_move(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    RE2_FPTR_GET((&k_ivy_vine_move_type_tbl)[actor->spawn_params.word & 1], IvyVineStateFn)(actor, anim_seq, skel_data);
}

void ivy_vine_move_type_a(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    RE2_FPTR_GET(k_ivy_vine_type_a_think_tbl[actor->routine.bytes.routine_1], k_ivy_vine_type_a_think_tbl_PcFn)(actor);
    RE2_FPTR_GET(k_ivy_vine_type_a_exec_tbl[actor->routine.bytes.routine_1], k_ivy_vine_type_a_exec_tbl_PcFn)(actor, anim_seq, skel_data);
}

void ivy_vine_move_type_b(Re2Actor *actor, s32 anim_seq, s32 skel_data) {
    RE2_FPTR_GET(k_ivy_vine_type_b_think_tbl[actor->routine.bytes.routine_1], IvyVineThinkFn)(actor);
    RE2_FPTR_GET(k_ivy_vine_type_b_exec_tbl[actor->routine.bytes.routine_1], IvyVineExecFn)(actor, anim_seq, skel_data);
}

void ivy_vine_hide_think(IvyVineActor *actor) {
    u32 dist;
    s16 r1;
    s16 r2;

    dist = actor->player_dist;
    r1 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_90);
    r2 = actor_calc_turn_step_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, IVY_HIDE_EMERGE_ANGLE);
    if (dist < IVY_HIDE_CLOSE_DIST && r1 == 0 && actor->routine.bytes.routine_2 >= 2) {
        actor->routine.s_word = RE2_RTN_MOVE_1;
        ivy_vine_set_segments_visible((Re2Actor *)actor, actor->spawn_params.bytes.subtype & 1, 1);
        actor->pos_x = actor->home_pos_x;
        actor->pos_z = actor->home_pos_z;
        actor->invuln_flags.s = 0;
        if (actor->emerged_flag == 1) {
            if (g_ivy_vine_hide_sfx_cooldown == 0) {
                sndmgr_queue_actor_sfx(4, actor);
                g_ivy_vine_hide_sfx_cooldown = IVY_HIDE_SFX_COOLDOWN_MAX;
            }
        } else {
            actor->emerged_flag = 1;
        }
    } else if (dist < IVY_HIDE_DETECT_DIST && r2 == 0 && actor->routine.bytes.routine_2 == 2) {
        actor->routine.bytes.routine_2 = 3;
        ivy_vine_set_segments_visible((Re2Actor *)actor, actor->spawn_params.bytes.subtype & 1, 1);
        actor->invuln_flags.s = 0;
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

void ivy_vine_hide_exec(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    switch (actor->routine.bytes.routine_2) {
    case IVY_VINE_HIDE_INIT:
        actor->anim_cmd.s_word = RE2_BE4(IVY_ANIM_BLEND_SLOW);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), IVY_ANIM_STEP_HALF);
        actor->routine.bytes.routine_2 = 1;
        actor->vel_x = IVY_HIDE_PULLBACK_VEL;
        actor->vel_z = 0;
        actor->vel_y = 0;
        actor->rot_y.u = actor->home_rot_y.u;
        actor->pos_x = actor->home_pos_x;
        actor->pos_z = actor->home_pos_z;
        actor->invuln_flags.u |= IVY_INVULN_HIDDEN;
        actor_apply_local_vel_xz(actor, ANGLE_180);
    case IVY_VINE_HIDE_DELAY:
        if (--actor->ai_timer == -1) {
            actor->routine.bytes.routine_2 = 2;
        }
        break;
    case IVY_VINE_HIDE_WAIT:
        break;
    case IVY_VINE_HIDE_EMERGE:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), IVY_ANIM_STEP_HALF) != 0) {
            actor->routine.s_word = RE2_RTN_MOVE_1;
            actor->pos_x = actor->home_pos_x;
            actor->pos_z = actor->home_pos_z;
        } else if (actor->anim_cmd.bytes.routine_1 < IVY_EMERGE_MOVE_FRAMES) {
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
    if ((actor_within_xz_dist(&g_player_pos, RE2_PTR(void, actor->parts.s + (((IvyVineSegRow *)k_ivy_vine_segment_part_ids)[actor->spawn_params.word & 1].seg2 * IVY_PART_STRIDE) + IVY_PART_WORLD_POS_OFS), IVY_SWAY_LUNGE_DIST) << 16) != 0) {
        actor->routine.s_word = IVY_RTN_LUNGE;
    }
}

void ivy_vine_sway_exec(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    switch (actor->routine.bytes.routine_2) {
    case IVY_VINE_SWAY_INIT:
        actor->anim_cmd.s_word = RE2_BE4((((actor_rand_u8() & 1) + 1) << 24) + IVY_ANIM_BLEND_SLOW);
        actor->routine.bytes.routine_2 = 1;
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
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), IVY_ANIM_STEP_HALF);
        if (--actor->ai_timer == -1) {
            actor->routine.s_word = IVY_RTN_RETRACT;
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

    if ((actor_within_xz_dist(&g_player_pos, RE2_PTR(void, actor->parts.s + (((IvyVineSegRow *)k_ivy_vine_segment_part_ids)[actor->spawn_params.word & 1].seg2 * IVY_PART_STRIDE) + IVY_PART_WORLD_POS_OFS), IVY_LUNGE_GRAB_DIST) != 0) && ((u8) actor->anim_cmd.bytes.routine_1 >= 5U) && (((Re2GameState *)g_game_state)->ivy_global_flg == 0)) {
        if (!(((Re2GameState *)g_game_state)->player_invuln_flg & IVY_GRAB_ACTIVE_FLAG)) {
            actor->routine.s_word = IVY_RTN_GRAB;
            ((Re2GameState *)g_game_state)->player_invuln_flg |= IVY_GRAB_ACTIVE_FLAG;
            return;
        }
        actor->routine.s_word = IVY_RTN_HOLD;
    }
}

void ivy_vine_lunge_exec(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    u8 action_step;

    action_step = actor->routine.bytes.routine_2;
    switch (action_step) {
    case IVY_VINE_LUNGE_INIT:
        actor->anim_cmd.s_word = IVY_ANIM_LUNGE;
        actor->routine.bytes.routine_2 = 1U;
    case IVY_VINE_LUNGE_STRIKE:
        actor_turn_toward_xz(actor, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, IVY_LUNGE_TURN_RATE);
        actor->routine.bytes.routine_2 = (u8) (actor->routine.bytes.routine_2 + skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), IVY_ANIM_STEP_HALF));
        return;
    case IVY_VINE_LUNGE_END:
        actor->routine.s_word = IVY_RTN_RETRACT;
        return;
    }
}

void ivy_vine_grab_think(void) {

}

s32 ivy_vine_grab_exec(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    Re2PartsWork *p;

    switch (actor->routine.bytes.routine_2) {
    case IVY_VINE_GRAB_START:
        actor->routine.bytes.routine_2 = 1;
        actor->anim_cmd.s_word = IVY_ANIM_GRAB_HOLD;
        p = &RE2_PTR_GET(actor->parts.p, Re2PartsWork)[k_ivy_vine_segment_part_ids[(actor->spawn_params.word & 1) * 7 + 2]];
        ((Re2GameState *)g_game_state)->player_pos_x.w = p->world_x.w;
        ((Re2GameState *)g_game_state)->player_pos_z.w = p->world_z.w;
        RE2_PTR_SET(((Re2GameState *)g_game_state)->grabber_work, IvyVineActor, actor);
        ((Re2GameState *)g_game_state)->player_grapple_anim_a = actor->grab_anim_seq_ptr;
        g_player_state_word = PL_RTN_EVENT_GRABBED;
        ((Re2GameState *)g_game_state)->player_grapple_anim_b = actor->grab_anim_delta_ptr;
        pad_rumble_add_small(4, 0);
        {
            Re2GameStateHi *tmp = RE2_PTR(Re2GameStateHi, (RE2_PTR_ADDR(g_game_state) + GAMESTATE_PAGE_18000) + ((RE2_PTR_ADDR(actor) << 2) & 1U));
            if ((RE2_PTR_ADDR(actor) << 1) & 1U) {
                tmp->pl_pos_x = 0;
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
        if (actor->anim_cmd.bytes.routine_1 == 0) {
            pad_rumble_add_small(2, 0);
            pad_rumble_add_large(1, IVY_RUMBLE_MED, 0);
            pad_rumble_add_large(2, IVY_RUMBLE_STRONG, 1);
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 5 : 7, actor);
        }
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), IVY_ANIM_STEP_HALF);
        { s32 d = actor_check_struggle_input() * 2 + 1; actor->struggle_timer -= d; }
        if (actor->struggle_timer < 0) {
            actor->routine.bytes.routine_2 = 2;
            ((Re2GameState *)g_game_state)->player_routine_2 = 2;
        }
        break;
    case IVY_VINE_GRAB_RELEASE:
        ((Re2GameState *)g_game_state)->ivy_global_flg = IVY_GRAB_COOLDOWN_FRAMES;
        actor->routine.s_word = IVY_RTN_RETRACT;
        break;
    }
}

void ivy_vine_retract_think(void) {

}

void ivy_vine_retract_exec(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    u8 action_step;

    action_step = actor->routine.bytes.routine_2;
    switch (action_step) {                              
    case IVY_VINE_RETRACT_INIT:
        actor->anim_cmd.s_word = IVY_ANIM_RETRACT;
        actor->routine.bytes.routine_2 = 1U;
        actor->invuln_flags.u = (u8) (actor->invuln_flags.u | IVY_INVULN_HIDDEN);
        sndmgr_queue_actor_sfx(6, actor);
        
    case IVY_VINE_RETRACT_PULL:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), IVY_ANIM_STEP_HALF) != 0) {
            actor->ai_timer = (s16) ((actor_rand_u8() & BIT_MASK_5) + IVY_RETRACT_TIMER_BASE);
            ivy_vine_set_segments_visible((Re2Actor *)actor, actor->spawn_params.bytes.subtype & 1, 0);
            actor->routine.s_word = IVY_RTN_DORMANT;
            actor->hp = -1;
            actor->invuln_flags.u = (u8) (actor->invuln_flags.u | IVY_INVULN_HIDDEN);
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

void ivy_vine_hold_exec(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    switch (actor->routine.bytes.routine_2) {
    case IVY_VINE_HOLD_INIT:
        actor->anim_cmd.s_word = IVY_ANIM_GRAB_HOLD;
        actor->routine.bytes.routine_2 = 1;
        break;
    case IVY_VINE_HOLD_WAIT:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), IVY_ANIM_STEP_HALF);
        if (!(((Re2GameState *)g_game_state)->player_invuln_flg & IVY_GRAB_ACTIVE_FLAG)) {
            actor->routine.bytes.routine_2 = 2;
        }
        break;
    case IVY_VINE_HOLD_DONE:
        actor->routine.s_word = RE2_RTN_MOVE_1;
        break;
    }
}

void ivy_vine_dormant_think(void) {

}

void ivy_vine_dormant_exec(void) {

}

void ivy_vine_damage(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    u8 pad[4];
    RE2_FPTR_GET(k_ivy_vine_damage_react_tbl[actor->damage_type], IvyVineStateFn)(actor, anim_seq, skel_data);
}

void ivy_vine_damage_retract(IvyVineActor *actor) {
    s32 pad[14];

    actor->routine.s_word = IVY_RTN_RETRACT;
    actor->invuln_flags.u |= IVY_INVULN_HIDDEN;
    if (actor_rand_u8() & 1) {
        sndmgr_queue_actor_sfx(2, actor);
    } else {
        sndmgr_queue_actor_sfx(3, actor);
    }
}

void ivy_vine_die(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    RE2_FPTR_GET(k_ivy_vine_death_react_tbl[actor->damage_type], IvyVineStateFn)(actor, anim_seq, skel_data);
}

void ivy_vine_die_retract(Re2Actor *actor) {
    Re2SVec vec;
    void *ptr = &RE2_PTR_GET(actor->parts, Re2PartsWork)[k_ivy_vine_segment_part_ids[(actor->status_flags & 1) * 7]].world_mtx[0];

    vec.vx = 0;
    vec.vy = 0;
    vec.vz = 0;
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

void ivy_vine_event(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    RE2_FPTR_GET(k_ivy_vine_event_grab_tbl[actor->routine.bytes.routine_1], IvyVineStateFn)(actor, anim_seq, skel_data);
}

void ivy_vine_stub_a(void) {

}

void ivy_vine_dead_noop(void) {

}

void ivy_vine_grab_dispatch_alt(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    RE2_FPTR_GET(k_ivy_vine_event_grab_tbl[actor->routine.bytes.routine_1], IvyVineStateFn)(actor, anim_seq, skel_data);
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
        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[*RE2_PTR(u8, (u32)(i + base) + RE2_PTR_ADDR(tbl))];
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

void ivy_vine_player_grab_update(void *actor_raw, s32 anim_seq, s32 skel_data) {
    IvyVineActor *actor = (IvyVineActor *)actor_raw;
    RE2_FPTR_GET(k_ivy_vine_event_grab_tbl[actor->routine.bytes.routine_1], IvyVineStateFn)(actor, anim_seq, skel_data);
}

void ivy_vine_player_grab_exec(IvyVineActor *actor, s32 anim_seq, s32 skel_data) {
    s32 same_hemi;
    u8 action_step;
    IvyVineActor *grab_actor;

    action_step = actor->routine.bytes.routine_2;
    grab_actor = RE2_PTR_GET(actor->grab_actor, IvyVineActor);
    switch (action_step) {
    case IVY_VINE_PL_GRAB_INIT:
        actor->anim_cmd.s_word = RE2_BE4(IVY_ANIM_BLEND_SLOW);
        actor->routine.bytes.routine_2 = 1U;
        sndmgr_queue_sfx_3d((((actor_rand_u8() & 1) + 1) << 16) | IVY_SFX_PL_GRAB_BASE, &actor->pos_x);
        same_hemi = actor_same_facing_hemi(actor, grab_actor);
        actor_turn_toward_xz(actor, grab_actor->pos_x, grab_actor->pos_z, ANGLE_180);
        if (same_hemi & BYTE_MASK) {
            actor->rot_y.u = (u16) (actor->rot_y.u + ANGLE_180);
        }
    case IVY_VINE_PL_GRAB_HELD:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), IVY_ANIM_STEP_HALF);
        break;
    case IVY_VINE_PL_GRAB_BREAK_INIT:
        actor->anim_cmd.s_word = IVY_ANIM_PL_BREAK_FREE;
        actor->routine.bytes.routine_2 = 3U;
    case IVY_VINE_PL_GRAB_BREAK_ANIM:
        actor->routine.bytes.routine_2 = (u8) (actor->routine.bytes.routine_2 + skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), IVY_ANIM_STEP_HALF));
        break;
    case IVY_VINE_PL_GRAB_FINISH:
        actor->routine.s_word = RE2_RTN_MOVE_0;
        ((Re2GameState *)g_game_state)->player_invuln_flg &= BIT_MASK_7;
        break;
    }
}
