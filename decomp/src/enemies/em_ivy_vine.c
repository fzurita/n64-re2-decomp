/* enemies/em_ivy_vine.c (32 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x19A60];
    s32 status_flags;
    u8 pad1[0x14];
    u16 grab_cooldown;
} IvyVineUpdateGameState;
typedef struct {
    u8 pad0[4];
    u8 routine_0;
    u8 pad5[0x19F];
    s32 anim_seq_ptr;
    u8 pad1A8[2];
    u16 spawn_params;
    u8 pad1AC[0x6C];
    s32 anim_delta_ptr;
} IvyVineUpdateWork;
typedef struct {
    u32 part_flags;
    u8 pad04[0x48];
    s32 world_pos_x;
    s32 world_pos_y;
    s32 world_pos_z;
    u8 pad58[0xD8];
    s16 col_offset_x;
    s16 col_offset_y;
    s16 col_size_x;
    s16 col_size_y;
    s16 col_size_z;
    s16 col_height;
    u8 pad13C[0x3C];
} IvyVinePart;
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
    u8 pad1E6[2];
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
    IvyVinePart *parts_ptr;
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
    u8 pad2B6[2];
    s32 home_pos_x;
    s32 home_pos_z;
    s16 emerged_flag;
} IvyVineInitWork;
typedef struct {
    u8 pad0[0x1830C];
    void *player_grab_cb;
    u8 pad18310[0x1768];
    s16 grab_cooldown;
} IvyVineInitGameState;
typedef struct { u8 pad[5]; u8 routine_1; } IvyVineDispatchWork;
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
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
} IvyVineHideGameState;
typedef struct IvyVineSwayWork { u8 pad_0[0x4]; s32 routine_word; u8 pad_1[0x1A2]; u16 spawn_params; u8 pad_2[0x88]; s32 parts_base_addr; } IvyVineSwayWork;
typedef struct IvyVineSegmentRow { u8 pad_0[0x2]; u8 tip_part_id; u8 pad_end[0x4]; } IvyVineSegmentRow;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} IvyVineSwayGameState;
typedef struct {
    u8 pad0[0x19A78];
    u16 grab_cooldown;
    u8 pad1[0x275];
    u8 player_grab_flags;
} IvyVineLungeGameState;
typedef struct IvyVineLungeWork { u8 pad_0[0x4]; s32 routine_word; u8 pad_1[0x1A2]; u16 spawn_params; u8 pad_2[0x3D]; u8 anim_frame; u8 pad_3[0x4A]; s32 parts_base_addr; } IvyVineLungeWork;
typedef struct IvyVineLungeSegRow { u8 pad_0[0x2]; u8 tip_part_id; u8 pad_end[0x4]; } IvyVineLungeSegRow;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad2;
    s32 player_pos_z;
} IvyVineLungeExecGameState;
typedef struct {
    u8 pad00[0x4C];
    s32 world_pos_x;
    s32 world_pos_y;
    s32 world_pos_z;
    u8 pad58[0x178 - 0x58];
} IvyVineGrabPart;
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
    IvyVineGrabPart *parts_ptr;
} IvyVineGrabWork;
typedef struct {
    s32 head_word;
    u8 pad04[0x19A74];
    s16 grab_cooldown;
    u8 pad19A7A[0xC];
    s8 player_routine_2;
    u8 pad19A87[0x21];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
    u8 pad19AB4[0x19CA4 - 0x19AB4];
    s32 player_grab_seq_ptr;
    s32 player_grab_delta_ptr;
    u8 pad19CAC[0x24];
    IvyVineGrabWork *player_grab_actor;
} IvyVineGrabGameState;
typedef struct {
    u8 pad[0x19CEF];
    u8 player_grab_flags;
} IvyVineHoldGameState;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR;
typedef struct {
    u8 pad[0x38];
    u8 world_mtx_base;
    u8 pad2[0x13F];
} IvyVineDiePart;
typedef struct {
    u8 pad0[4];
    s32 routine_word;
    u8 pad8[0x5E];
    s16 rot_y;
    u8 pad68[0x142];
    u16 spawn_params;
    u8 pad1AC[0x46];
    s16 hp;
    u8 pad1F4[0x40];
    IvyVineDiePart *parts_ptr;
    u8 pad238[0x37];
    u8 invuln_flags;
} IvyVineDieWork;
typedef struct {
    u32 flags;
    u8 pad04[0x174];
} IvyVineVisPart;
typedef struct {
    u32 flags;
    u8 pad04[0x230];
    IvyVineVisPart *parts;
} IvyVineVisWork;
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
    IvyVineExecWork *grab_actor;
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
typedef s32 (*IvyVineThinkFn)(IvyVineDispatchWork *);
typedef s32 (*IvyVineExecFn)(IvyVineDispatchWork *, s32, s32);

extern u8 g_game_state[];
extern u8 k_ivy_vine_segment_part_ids[];
extern s32 g_player_pos;
extern void (*k_ivy_vine_main_state_tbl[])(IvyVineUpdateWork *, s32, s32);
extern u8 g_ivy_vine_hide_sfx_cooldown;
extern s32 k_ivy_vine_move_type_tbl;
extern void (*k_ivy_vine_type_a_think_tbl[])(void *);
extern void (*k_ivy_vine_type_a_exec_tbl[])(void *, s32, s32);
extern IvyVineThinkFn k_ivy_vine_type_b_think_tbl[];
extern IvyVineExecFn k_ivy_vine_type_b_exec_tbl[];
extern s32 g_player_state_word;
extern IvyVineVoidFn k_ivy_vine_damage_react_tbl[];
extern IvyVineVoidFn k_ivy_vine_death_react_tbl[];
extern IvyVineVoidFn k_ivy_vine_event_grab_tbl[];

extern void col_resolve_actor_all(void *);
extern void blk_path_update_enemy_route(void *, void *, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern s32 actor_turn_toward_xz();
extern s16 actor_within_xz_dist(void *, s32, s32);
extern s32 actor_check_struggle_input(void);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern s32 pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern s32 actor_same_facing_hemi();
extern f32 sndmgr_queue_sfx_3d();
void ivy_vine_set_segments_visible(IvyVineVisWork *actor, u8 vine_side, u8 visible);
void ivy_vine_player_grab_update(void *actor_raw);

void ivy_vine_update(IvyVineUpdateWork *actor) {
    s32 pad[2];

    blk_path_update_enemy_route(actor, &g_player_pos, 0, 0);
    if (!(((IvyVineUpdateGameState *)g_game_state)->status_flags & 0x20000000)) {
        if (((IvyVineUpdateGameState *)g_game_state)->grab_cooldown != 0 && (actor->spawn_params & 0x10)) {
            ((IvyVineUpdateGameState *)g_game_state)->grab_cooldown--;
        }
        if (g_ivy_vine_hide_sfx_cooldown != 0 && (actor->spawn_params & 0x10)) {
            g_ivy_vine_hide_sfx_cooldown--;
        }
        k_ivy_vine_main_state_tbl[actor->routine_0](actor, actor->anim_seq_ptr, actor->anim_delta_ptr);
        col_resolve_actor_all(actor);
    }
}

void ivy_vine_init(IvyVineInitWork *actor, s32 anim_seq, s32 skel_data) {
    s32 pad[2];
    IvyVinePart *part;
    u8 i;

    actor->routine_word = 0x01000000;
    actor->dmg_dir_z = 0;
    actor->dmg_dir_y = 0;
    actor->dmg_dir_x = 0;
    actor->invuln_flags = 0;
    actor->vel_x = 0;
    actor->vel_z = 0;
    actor->vel_y = 0;
    ((IvyVineInitGameState *)g_game_state)->player_grab_cb = &ivy_vine_player_grab_update;
    actor->ai_timer = actor_rand_u8() & 0xF;
    actor->hp = 0xFA;
    actor->emerged_flag = 0;
    actor->hit_react_0 = -0x7E;
    actor->hit_react_1 = -0x7E;
    actor->hit_react_2 = -0x7E;
    actor->home_rot_y = actor->rot_y;
    actor->home_pos_x = actor->pos_x;
    actor->home_pos_z = actor->pos_z;
    if (actor->spawn_params & 1) {
        i = 7;
        part = &actor->parts_ptr[k_ivy_vine_segment_part_ids[7]];
        actor->damage_state = 0;
        actor->hit_part_idx = k_ivy_vine_segment_part_ids[7];
        part->col_size_x = 0x60;
        part->col_size_y = 0x60;
        part->col_size_z = 0x200;
        part->col_offset_x = 0;
        part->col_offset_y = 0;
        part->col_height = 0x138;
        do {
            part = &actor->parts_ptr[k_ivy_vine_segment_part_ids[i - 1]]; part->part_flags = 0;
        } while (--i);
        ivy_vine_set_segments_visible(actor, 1, 0);
    } else {
        i = 7;
        part = &actor->parts_ptr[k_ivy_vine_segment_part_ids[0]];
        actor->damage_state = 0;
        actor->hit_part_idx = k_ivy_vine_segment_part_ids[0];
        part->col_size_x = 0x60;
        part->col_size_y = 0x60;
        part->col_size_z = 0x200;
        part->col_offset_x = 0;
        part->col_offset_y = 0;
        part->col_height = 0x138;
        do {
            part = &actor->parts_ptr[k_ivy_vine_segment_part_ids[i + 6]]; part->part_flags = 0;
        } while (--i);
        ivy_vine_set_segments_visible(actor, 0, 0);
    }
    ((IvyVineInitGameState *)g_game_state)->grab_cooldown = 0;
    g_ivy_vine_hide_sfx_cooldown = 0;
    actor->col_layer_mask = 1;
    actor->col_size_y = 0x320;
    actor->col_size_z = 0x320;
    actor->col_height = 0x1F4;
    actor->col_radius_x = 0x320;
    actor->col_radius_z = 0x320;
    actor->col_body_radius = 0x320;
    actor->active_flags |= 0x0C000000;
    
    actor->col_offset_x = 0;
    actor->col_size_x = 0;
    actor->col_offset_y = 0;
    actor->anim_cmd = 0;
    skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100);
    actor->active_flags |= 0x1404;
    shadow_alloc_slot(actor->shadow_work, 0, 0x02BC0258, 0, &actor->parts_ptr->world_pos_x);
}

void ivy_vine_move(IvyVineExecWork *actor) {
    ((IvyVineVoidFn) (&k_ivy_vine_move_type_tbl)[actor->spawn_params.word & 1])();
}

void ivy_vine_move_type_a(IvyVineExecWork *actor, s32 anim_seq, s32 skel_data) {
    k_ivy_vine_type_a_think_tbl[actor->routine.parts.sub_state](actor);
    k_ivy_vine_type_a_exec_tbl[actor->routine.parts.sub_state](actor, anim_seq, skel_data);
}

void ivy_vine_move_type_b(IvyVineDispatchWork *actor, s32 anim_seq, s32 skel_data) {
    k_ivy_vine_type_b_think_tbl[actor->routine_1](actor);
    k_ivy_vine_type_b_exec_tbl[actor->routine_1](actor, anim_seq, skel_data);
}

void ivy_vine_hide_think(IvyVineHideWork *actor) {
    u32 dist;
    s16 r1;
    s16 r2;

    dist = actor->player_dist;
    r1 = actor_calc_turn_step_xz(actor, ((IvyVineHideGameState *)g_game_state)->player_pos_x, ((IvyVineHideGameState *)g_game_state)->player_pos_z, 0x400);
    r2 = actor_calc_turn_step_xz(actor, ((IvyVineHideGameState *)g_game_state)->player_pos_x, ((IvyVineHideGameState *)g_game_state)->player_pos_z, 0x2F8);
    if (dist < 0x9C4U && r1 == 0 && actor->routine.b.b2 >= 2) {
        actor->routine.w = 0x01010000;
        ivy_vine_set_segments_visible(actor, actor->spawn_subtype & 1, 1);
        actor->pos_x = actor->home_pos_x;
        actor->pos_z = actor->home_pos_z;
        actor->invuln_flags = 0;
        if (actor->emerged_flag == 1) {
            if (g_ivy_vine_hide_sfx_cooldown == 0) {
                sndmgr_queue_actor_sfx(4, actor);
                g_ivy_vine_hide_sfx_cooldown = 0x3C;
            }
        } else {
            actor->emerged_flag = 1;
        }
    } else if (dist < 0xBB8U && r2 == 0 && actor->routine.b.b2 == 2) {
        actor->routine.b.b2 = 3;
        ivy_vine_set_segments_visible(actor, actor->spawn_subtype & 1, 1);
        actor->invuln_flags = 0;
        if (actor->emerged_flag == 1) {
            if (g_ivy_vine_hide_sfx_cooldown == 0) {
                sndmgr_queue_actor_sfx(4, actor);
                g_ivy_vine_hide_sfx_cooldown = 0x3C;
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
        actor->anim_cmd.word = 0xF00;
        skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100);
        actor->routine.parts.action_step = 1;
        actor->vel_x = 0x190;
        actor->vel_z = 0;
        actor->vel_y = 0;
        actor->rot_y.u = actor->home_rot_y.u;
        actor->pos_x = actor->home_pos_x;
        actor->pos_z = actor->home_pos_z;
        actor->invuln_flags |= 0x80;
        actor_apply_local_vel_xz(actor, 0x800);
    case IVY_VINE_HIDE_DELAY:
        if (--actor->ai_timer == -1) {
            actor->routine.parts.action_step = 2;
        }
        break;
    case IVY_VINE_HIDE_WAIT:
        break;
    case IVY_VINE_HIDE_EMERGE:
        if (skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100) != 0) {
            actor->routine.word = 0x01010000;
            actor->pos_x = actor->home_pos_x;
            actor->pos_z = actor->home_pos_z;
        } else if (actor->anim_cmd.bytes.anim_frame < 0xB) {
            actor->vel_x = 0x32;
            actor->vel_z = 0;
            actor->vel_y = 0;
            actor_apply_local_vel_xz(actor, 0);
        }
        break;
    }
}

void ivy_vine_sway_think(IvyVineSwayWork *actor) {
    u8 pad[4];
    if ((actor_within_xz_dist(&g_player_pos, actor->parts_base_addr + (((IvyVineSegmentRow *)k_ivy_vine_segment_part_ids)[actor->spawn_params & 1].tip_part_id * 0x178) + 0x4C, 0x384) << 0x10) != 0) {
        actor->routine_word = 0x01030000;
    }
}

void ivy_vine_sway_exec(IvyVineExecWork *actor, s32 anim_seq, s32 skel_data) {
    switch (actor->routine.parts.action_step) {
    case IVY_VINE_SWAY_INIT:
        actor->anim_cmd.word = (((actor_rand_u8() & 1) + 1) << 24) + 0xF00;
        actor->routine.parts.action_step = 1;
        actor->ai_timer = (actor_rand_u8() & 0x1F) + 0x3C;
        if (actor_rand_u8() & 1) {
            if (actor_rand_u8() & 1) {
                sndmgr_queue_actor_sfx(0, actor);
            } else {
                sndmgr_queue_actor_sfx(1, actor);
            }
        }
    case IVY_VINE_SWAY_LOOP:
        actor->rot_y.s += actor_calc_turn_step_xz(actor, ((IvyVineSwayGameState *)g_game_state)->player_pos_x, ((IvyVineSwayGameState *)g_game_state)->player_pos_z, 0x20);
        if (actor->rot_y.s > actor->home_rot_y.s + 0x180) {
            actor->rot_y.s = actor->home_rot_y.s + 0x180;
        }
        if (actor->rot_y.s < actor->home_rot_y.s - 0x180) {
            actor->rot_y.s = actor->home_rot_y.s - 0x180;
        }
        skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100);
        if (--actor->ai_timer == -1) {
            actor->routine.word = 0x01050000;
        }
        break;
    }
}

void ivy_vine_unused_think(void) {

}

void ivy_vine_unused_exec(void) {

}

void ivy_vine_lunge_think(IvyVineLungeWork *actor) {
    s32 pad[2];

    if ((actor_within_xz_dist(&g_player_pos, actor->parts_base_addr + (((IvyVineLungeSegRow *)k_ivy_vine_segment_part_ids)[actor->spawn_params & 1].tip_part_id * 0x178) + 0x4C, 0x258) != 0) && ((u8) actor->anim_frame >= 5U) && (((IvyVineLungeGameState *)g_game_state)->grab_cooldown == 0)) {
        if (!(((IvyVineLungeGameState *)g_game_state)->player_grab_flags & 0x80)) {
            actor->routine_word = 0x01040000;
            ((IvyVineLungeGameState *)g_game_state)->player_grab_flags |= 0x80;
            return;
        }
        actor->routine_word = 0x01060000;
    }
}

void ivy_vine_lunge_exec(IvyVineExecWork *actor, s32 anim_seq, s32 skel_data) {
    u8 action_step;

    action_step = actor->routine.parts.action_step;
    switch (action_step) {
    case IVY_VINE_LUNGE_INIT:
        actor->anim_cmd.word = 0x03000F00;
        actor->routine.parts.action_step = 1U;
    case IVY_VINE_LUNGE_STRIKE:
        actor_turn_toward_xz(actor, ((IvyVineLungeExecGameState *)g_game_state)->player_pos_x, ((IvyVineLungeExecGameState *)g_game_state)->player_pos_z, 0x30);
        actor->routine.parts.action_step = (u8) (actor->routine.parts.action_step + skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100));
        return;
    case IVY_VINE_LUNGE_END:
        actor->routine.word = 0x01050000;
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
    IvyVineGrabPart *p;

    switch (actor->routine.b.b2) {
    case IVY_VINE_GRAB_START:
        actor->routine.b.b2 = 1;
        actor->anim_ctrl.w = 0x05000F00;
        p = &actor->parts_ptr[k_ivy_vine_segment_part_ids[(actor->spawn_params & 1) * 7 + 2]];
        ((IvyVineGrabGameState *)g_game_state)->player_pos_x = p->world_pos_x;
        ((IvyVineGrabGameState *)g_game_state)->player_pos_z = p->world_pos_z;
        ((IvyVineGrabGameState *)g_game_state)->player_grab_actor = actor;
        ((IvyVineGrabGameState *)g_game_state)->player_grab_seq_ptr = actor->grab_anim_seq_ptr;
        g_player_state_word = 0x05000000;
        ((IvyVineGrabGameState *)g_game_state)->player_grab_delta_ptr = actor->grab_anim_delta_ptr;
        pad_rumble_add_small(4, 0);
        {
            GameStatePage18000 *tmp = (GameStatePage18000 *)(((u32)g_game_state + 0x18000) + (((u32)actor << 2) & 1U));
            if (((u32)actor << 1) & 1U) {
                tmp->player_pos_x = 0;
            }
        }
        pad_rumble_add_large(4, 0xFA, 0);
        { s32 ret = pad_rumble_add_ramp(0x64, 0x32, 0x96, 0); actor->struggle_timer = 0x96; return ret; }
    case IVY_VINE_GRAB_STRUGGLE:
        if (actor->anim_ctrl.b.b1 == 0) {
            pad_rumble_add_small(2, 0);
            pad_rumble_add_large(1, 0xB4, 0);
            pad_rumble_add_large(2, 0xFA, 1);
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 5 : 7, actor);
        }
        skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100);
        { s32 d = actor_check_struggle_input() * 2 + 1; actor->struggle_timer -= d; }
        if (actor->struggle_timer < 0) {
            actor->routine.b.b2 = 2;
            ((IvyVineGrabGameState *)g_game_state)->player_routine_2 = 2;
        }
        break;
    case IVY_VINE_GRAB_RELEASE:
        ((IvyVineGrabGameState *)g_game_state)->grab_cooldown = 0x78;
        actor->routine.w = 0x01050000;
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
        actor->anim_cmd.word = 0x04000F00;
        actor->routine.parts.action_step = 1U;
        actor->invuln_flags = (u8) (actor->invuln_flags | 0x80);
        sndmgr_queue_actor_sfx(6, actor);
        
    case IVY_VINE_RETRACT_PULL:
        if (skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100) != 0) {
            actor->ai_timer = (s16) ((actor_rand_u8() & 0x1F) + 0x1E);
            ivy_vine_set_segments_visible((IvyVineVisWork *)actor, actor->spawn_params.bytes.subtype & 1, 0);
            actor->routine.word = 0x01070000;
            actor->hp = -1;
            actor->invuln_flags = (u8) (actor->invuln_flags | 0x80);
        }
        actor->vel_x = 0x1E;
        actor->vel_z = 0;
        actor->vel_y = 0;
        actor_apply_local_vel_xz(actor, 0x800);
        return;
    }
}

void ivy_vine_hold_think(void) {

}

void ivy_vine_hold_exec(IvyVineExecWork *actor, s32 anim_seq, s32 skel_data) {
    switch (actor->routine.parts.action_step) {
    case IVY_VINE_HOLD_INIT:
        actor->anim_cmd.word = 0x05000F00;
        actor->routine.parts.action_step = 1;
        break;
    case IVY_VINE_HOLD_WAIT:
        skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100);
        if (!(((IvyVineHoldGameState *)g_game_state)->player_grab_flags & 0x80)) {
            actor->routine.parts.action_step = 2;
        }
        break;
    case IVY_VINE_HOLD_DONE:
        actor->routine.word = 0x01010000;
        break;
    }
}

void ivy_vine_dormant_think(void) {

}

void ivy_vine_dormant_exec(void) {

}

void ivy_vine_damage(IvyVineExecWork *actor) {
    u8 pad[4];
    k_ivy_vine_damage_react_tbl[actor->damage_type]();
}

void ivy_vine_damage_retract(IvyVineExecWork *actor) {
    s32 pad[14];

    actor->routine.word = 0x01050000;
    actor->invuln_flags |= 0x80;
    if (actor_rand_u8() & 1) {
        sndmgr_queue_actor_sfx(2, actor);
    } else {
        sndmgr_queue_actor_sfx(3, actor);
    }
}

void ivy_vine_die(IvyVineExecWork *actor) {
    k_ivy_vine_death_react_tbl[actor->damage_type]();
}

void ivy_vine_die_retract(IvyVineDieWork *actor) {
    SVECTOR vec;
    void *ptr = &actor->parts_ptr[k_ivy_vine_segment_part_ids[(actor->spawn_params & 1) * 7]].world_mtx_base;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    esp_spawn_basic(0x21000, actor->rot_y, ptr, &vec);
    actor->hp = 0xFA;
    actor->routine_word = 0x01050000;
    actor->invuln_flags |= 0x80;
    if (actor_rand_u8() & 1) {
        sndmgr_queue_actor_sfx(2, actor);
    } else {
        sndmgr_queue_actor_sfx(3, actor);
    }
}

void ivy_vine_event(IvyVineExecWork *actor) {
    k_ivy_vine_event_grab_tbl[actor->routine.parts.sub_state]();
}

void ivy_vine_stub_a(void) {

}

void ivy_vine_dead_noop(void) {

}

void ivy_vine_grab_dispatch_alt(IvyVineExecWork *actor) {
    k_ivy_vine_event_grab_tbl[actor->routine.parts.sub_state]();
}

void ivy_vine_set_segments_visible(IvyVineVisWork *actor, u8 vine_side, u8 visible) {
    u8 i;
    IvyVineVisPart *p;
    u8 *tbl;
    s32 base;

    i = 7;
    tbl = k_ivy_vine_segment_part_ids;
    base = vine_side * 7 - 1;
    do {
        p = &actor->parts[*(u8 *)((u32)(i + base) + (u32)tbl)];
        if (visible) {
            p->flags |= 1;
        } else {
            p->flags &= ~1;
        }
    } while (--i);
    if (visible) {
        actor->flags &= ~2;
    } else {
        actor->flags |= 2;
    }
}

void ivy_vine_player_grab_update(void *actor_raw) {
    IvyVineExecWork *actor = (IvyVineExecWork *)actor_raw;
    k_ivy_vine_event_grab_tbl[actor->routine.parts.sub_state]();
}

void ivy_vine_player_grab_exec(IvyVineExecWork *actor, s32 anim_seq, s32 skel_data) {
    s32 same_hemi;
    u8 action_step;
    IvyVineExecWork *grab_actor;

    action_step = actor->routine.parts.action_step;
    grab_actor = actor->grab_actor;
    switch (action_step) {
    case IVY_VINE_PL_GRAB_INIT:
        actor->anim_cmd.word = 0xF00;
        actor->routine.parts.action_step = 1U;
        sndmgr_queue_sfx_3d((((actor_rand_u8() & 1) + 1) << 0x10) | 0x04000001, &actor->pos_x);
        same_hemi = actor_same_facing_hemi(actor, grab_actor);
        actor_turn_toward_xz(actor, grab_actor->pos_x, grab_actor->pos_z, 0x800);
        if (same_hemi & 0xFF) {
            actor->rot_y.u = (u16) (actor->rot_y.u + 0x800);
        }
    case IVY_VINE_PL_GRAB_HELD:
        skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100);
        break;
    case IVY_VINE_PL_GRAB_BREAK_INIT:
        actor->anim_cmd.word = 0x01000700;
        actor->routine.parts.action_step = 3U;
    case IVY_VINE_PL_GRAB_BREAK_ANIM:
        actor->routine.parts.action_step = (u8) (actor->routine.parts.action_step + skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100));
        break;
    case IVY_VINE_PL_GRAB_FINISH:
        actor->routine.word = 0x01000000;
        ((IvyVineHoldGameState *)g_game_state)->player_grab_flags &= 0x7F;
        break;
    }
}
