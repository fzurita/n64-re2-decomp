/* Merged Pure-C TU: ovl25/ovl25_mod_01 (32 TUs, profile=gcc281_o2_asn64) */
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
    u8 pad04[0x12C];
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

extern s32 g_player_pos;
extern void (*k_ivy_vine_main_state_tbl[])(IvyVineUpdateWork *, s32, s32);
extern u8 g_ivy_vine_hide_sfx_cooldown;
extern s32 k_ivy_vine_move_type_tbl;
extern void (*k_ivy_vine_type_a_think_tbl[])(void *);
extern void (*k_ivy_vine_type_a_exec_tbl[])(void *, s32, s32);
extern s32 k_ivy_vine_type_b_think_tbl;
extern s32 k_ivy_vine_type_b_exec_tbl;
extern s32 g_player_state_word;
extern s32 k_ivy_vine_damage_react_tbl;
extern s32 k_ivy_vine_death_react_tbl;
extern s32 k_ivy_vine_event_grab_tbl;

extern void col_resolve_actor_all(void *);
extern void blk_path_update_enemy_route(void *, void *, s32, s32);
extern void shadow_alloc_slot(void *, s32, s32, s32, void *);
extern s32 actor_turn_toward_xz();
extern s32 actor_check_struggle_input(void);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern s32 pad_rumble_add_ramp(s32, s32, s32, s32);
extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
extern s32 actor_same_facing_hemi();
extern f32 sndmgr_queue_sfx_3d();
void ivy_vine_set_segments_visible(IvyVineVisWork *arg0, u8 arg1, u8 arg2);
void ivy_vine_player_grab_update(void *arg0);

void ivy_vine_update(IvyVineUpdateWork *arg0) {
    extern IvyVineUpdateGameState g_game_state;

    s32 pad[2];

    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (!(g_game_state.status_flags & 0x20000000)) {
        if (g_game_state.grab_cooldown != 0 && (arg0->spawn_params & 0x10)) {
            g_game_state.grab_cooldown--;
        }
        if (g_ivy_vine_hide_sfx_cooldown != 0 && (arg0->spawn_params & 0x10)) {
            g_ivy_vine_hide_sfx_cooldown--;
        }
        k_ivy_vine_main_state_tbl[arg0->routine_0](arg0, arg0->anim_seq_ptr, arg0->anim_delta_ptr);
        col_resolve_actor_all(arg0);
    }
}

void ivy_vine_init(IvyVineInitWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern IvyVineInitGameState g_game_state;
    extern u8 k_ivy_vine_segment_part_ids[];

    s32 pad[2];
    IvyVinePart *part;
    u8 i;

    arg0->routine_word = 0x01000000;
    arg0->dmg_dir_z = 0;
    arg0->dmg_dir_y = 0;
    arg0->dmg_dir_x = 0;
    arg0->invuln_flags = 0;
    arg0->vel_x = 0;
    arg0->vel_z = 0;
    arg0->vel_y = 0;
    g_game_state.player_grab_cb = &ivy_vine_player_grab_update;
    arg0->ai_timer = actor_rand_u8() & 0xF;
    arg0->hp = 0xFA;
    arg0->emerged_flag = 0;
    arg0->hit_react_0 = -0x7E;
    arg0->hit_react_1 = -0x7E;
    arg0->hit_react_2 = -0x7E;
    arg0->home_rot_y = arg0->rot_y;
    arg0->home_pos_x = arg0->pos_x;
    arg0->home_pos_z = arg0->pos_z;
    if (arg0->spawn_params & 1) {
        i = 7;
        part = &arg0->parts_ptr[k_ivy_vine_segment_part_ids[7]];
        arg0->damage_state = 0;
        arg0->hit_part_idx = k_ivy_vine_segment_part_ids[7];
        part->col_size_x = 0x60;
        part->col_size_y = 0x60;
        part->col_size_z = 0x200;
        part->col_offset_x = 0;
        part->col_offset_y = 0;
        part->col_height = 0x138;
        do {
            part = &arg0->parts_ptr[k_ivy_vine_segment_part_ids[i - 1]]; part->part_flags = 0;
        } while (--i);
        ivy_vine_set_segments_visible(arg0, 1, 0);
    } else {
        i = 7;
        part = &arg0->parts_ptr[k_ivy_vine_segment_part_ids[0]];
        arg0->damage_state = 0;
        arg0->hit_part_idx = k_ivy_vine_segment_part_ids[0];
        part->col_size_x = 0x60;
        part->col_size_y = 0x60;
        part->col_size_z = 0x200;
        part->col_offset_x = 0;
        part->col_offset_y = 0;
        part->col_height = 0x138;
        do {
            part = &arg0->parts_ptr[k_ivy_vine_segment_part_ids[i + 6]]; part->part_flags = 0;
        } while (--i);
        ivy_vine_set_segments_visible(arg0, 0, 0);
    }
    g_game_state.grab_cooldown = 0;
    g_ivy_vine_hide_sfx_cooldown = 0;
    arg0->col_layer_mask = 1;
    arg0->col_size_y = 0x320;
    arg0->col_size_z = 0x320;
    arg0->col_height = 0x1F4;
    arg0->col_radius_x = 0x320;
    arg0->col_radius_z = 0x320;
    arg0->col_body_radius = 0x320;
    arg0->active_flags |= 0x0C000000;
    
    arg0->col_offset_x = 0;
    arg0->col_size_x = 0;
    arg0->col_offset_y = 0;
    arg0->anim_cmd = 0;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    arg0->active_flags |= 0x1404;
    shadow_alloc_slot(arg0->shadow_work, 0, 0x02BC0258, 0, (u8 *)arg0->parts_ptr + 0x4C);
}

void ivy_vine_move(void *arg0) {
    ((s32 (*)()) (&k_ivy_vine_move_type_tbl)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1])();
}

void ivy_vine_move_type_a(void *arg0, s32 arg1, s32 arg2) {
    k_ivy_vine_type_a_think_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_ivy_vine_type_a_exec_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void ivy_vine_move_type_b(IvyVineDispatchWork *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(IvyVineDispatchWork *)) (&k_ivy_vine_type_b_think_tbl)[arg0->routine_1])(arg0);
    ((s32 (*)(IvyVineDispatchWork *, s32, s32)) (&k_ivy_vine_type_b_exec_tbl)[arg0->routine_1])(arg0, arg1, arg2);
}

void ivy_vine_hide_think(IvyVineHideWork *arg0) {
    extern s16 actor_calc_turn_step_xz(IvyVineHideWork *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, IvyVineHideWork *);
    extern IvyVineHideGameState g_game_state;

    u32 dist;
    s16 r1;
    s16 r2;

    dist = arg0->player_dist;
    r1 = actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x400);
    r2 = actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x2F8);
    if (dist < 0x9C4U && r1 == 0 && arg0->routine.b.b2 >= 2) {
        arg0->routine.w = 0x01010000;
        ivy_vine_set_segments_visible(arg0, arg0->spawn_subtype & 1, 1);
        arg0->pos_x = arg0->home_pos_x;
        arg0->pos_z = arg0->home_pos_z;
        arg0->invuln_flags = 0;
        if (arg0->emerged_flag == 1) {
            if (g_ivy_vine_hide_sfx_cooldown == 0) {
                sndmgr_queue_actor_sfx(4, arg0);
                g_ivy_vine_hide_sfx_cooldown = 0x3C;
            }
        } else {
            arg0->emerged_flag = 1;
        }
    } else if (dist < 0xBB8U && r2 == 0 && arg0->routine.b.b2 == 2) {
        arg0->routine.b.b2 = 3;
        ivy_vine_set_segments_visible(arg0, arg0->spawn_subtype & 1, 1);
        arg0->invuln_flags = 0;
        if (arg0->emerged_flag == 1) {
            if (g_ivy_vine_hide_sfx_cooldown == 0) {
                sndmgr_queue_actor_sfx(4, arg0);
                g_ivy_vine_hide_sfx_cooldown = 0x3C;
            }
        } else {
            arg0->emerged_flag = 1;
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

void ivy_vine_hide_exec(void *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case IVY_VINE_HIDE_INIT:
        *(s32 *)((u8 *)arg0 + 0x1E8) = 0xF00;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(s16 *)((u8 *)arg0 + 0x1E0) = 0x190;
        *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
        *(s16 *)((u8 *)arg0 + 0x1E2) = 0;
        *(u16 *)((u8 *)arg0 + 0x66) = *(u16 *)((u8 *)arg0 + 0x2B4);
        *(s32 *)((u8 *)arg0 + 0x28) = *(s32 *)((u8 *)arg0 + 0x2B8);
        *(s32 *)((u8 *)arg0 + 0x30) = *(s32 *)((u8 *)arg0 + 0x2BC);
        *(u8 *)((u8 *)arg0 + 0x26F) |= 0x80;
        actor_apply_local_vel_xz(arg0, 0x800);
    case IVY_VINE_HIDE_DELAY:
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == -1) {
            *(u8 *)((u8 *)arg0 + 6) = 2;
        }
        break;
    case IVY_VINE_HIDE_WAIT:
        break;
    case IVY_VINE_HIDE_EMERGE:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
            *(s32 *)((u8 *)arg0 + 0x28) = *(s32 *)((u8 *)arg0 + 0x2B8);
            *(s32 *)((u8 *)arg0 + 0x30) = *(s32 *)((u8 *)arg0 + 0x2BC);
        } else if (*(u8 *)((u8 *)arg0 + 0x1E9) < 0xB) {
            *(s16 *)((u8 *)arg0 + 0x1E0) = 0x32;
            *(s16 *)((u8 *)arg0 + 0x1E4) = 0;
            *(s16 *)((u8 *)arg0 + 0x1E2) = 0;
            actor_apply_local_vel_xz(arg0, 0);
        }
        break;
    }
}

void ivy_vine_sway_think(IvyVineSwayWork *arg0) {
    extern s32 actor_within_xz_dist();
    extern u8 k_ivy_vine_segment_part_ids;

    u8 pad[4];
    if ((actor_within_xz_dist(&g_player_pos, arg0->parts_base_addr + (((IvyVineSegmentRow *)&k_ivy_vine_segment_part_ids)[arg0->spawn_params & 1].tip_part_id * 0x178) + 0x4C, 0x384) << 0x10) != 0) {
        arg0->routine_word = 0x01030000;
    }
}

void ivy_vine_sway_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_rand_u8();
    extern void sndmgr_queue_actor_sfx();
    extern void skelanim_step_euler_keyframe();
    extern IvyVineSwayGameState g_game_state;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case IVY_VINE_SWAY_INIT:
        *(s32 *)((u8 *)arg0 + 0x1E8) = (((actor_rand_u8() & 1) + 1) << 24) + 0xF00;
        *(u8 *)((u8 *)arg0 + 6) = 1;
        *(u16 *)((u8 *)arg0 + 0x1F4) = (actor_rand_u8() & 0x1F) + 0x3C;
        if (actor_rand_u8() & 1) {
            if (actor_rand_u8() & 1) {
                sndmgr_queue_actor_sfx(0, arg0);
            } else {
                sndmgr_queue_actor_sfx(1, arg0);
            }
        }
    case IVY_VINE_SWAY_LOOP:
        *(s16 *)((u8 *)arg0 + 0x66) += actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x20);
        if (*(s16 *)((u8 *)arg0 + 0x66) > *(s16 *)((u8 *)arg0 + 0x2B4) + 0x180) {
            *(s16 *)((u8 *)arg0 + 0x66) = *(s16 *)((u8 *)arg0 + 0x2B4) + 0x180;
        }
        if (*(s16 *)((u8 *)arg0 + 0x66) < *(s16 *)((u8 *)arg0 + 0x2B4) - 0x180) {
            *(s16 *)((u8 *)arg0 + 0x66) = *(s16 *)((u8 *)arg0 + 0x2B4) - 0x180;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == -1) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01050000;
        }
        break;
    }
}

void ivy_vine_unused_think(void) {

}

void ivy_vine_unused_exec(void) {

}

void ivy_vine_lunge_think(IvyVineLungeWork *arg0) {
    extern s16 actor_within_xz_dist();
    extern IvyVineLungeGameState g_game_state;
    extern IvyVineLungeSegRow k_ivy_vine_segment_part_ids[];

    s32 pad[2];

    if ((actor_within_xz_dist(&g_player_pos, arg0->parts_base_addr + (k_ivy_vine_segment_part_ids[arg0->spawn_params & 1].tip_part_id * 0x178) + 0x4C, 0x258) != 0) && ((u8) arg0->anim_frame >= 5U) && (g_game_state.grab_cooldown == 0)) {
        if (!(g_game_state.player_grab_flags & 0x80)) {
            arg0->routine_word = 0x01040000;
            g_game_state.player_grab_flags |= 0x80;
            return;
        }
        arg0->routine_word = 0x01060000;
    }
}

void ivy_vine_lunge_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern IvyVineLungeExecGameState g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case IVY_VINE_LUNGE_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case IVY_VINE_LUNGE_STRIKE:
        actor_turn_toward_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x30);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100));
        return;
    case IVY_VINE_LUNGE_END:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
        return;
    }
}

void ivy_vine_grab_think(void) {

}

typedef struct {
    u8 pad00[0x1AA8];
    s32 player_pos_x;
} GameStatePage18000;

s32 ivy_vine_grab_exec(IvyVineGrabWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, IvyVineGrabWork *);
    extern void skelanim_step_euler_keyframe(IvyVineGrabWork *, s32, s32, s32);
    extern IvyVineGrabGameState g_game_state;
    extern IvyVineGrabSegRow k_ivy_vine_segment_part_ids[];

    IvyVineGrabPart *p;

    switch (arg0->routine.b.b2) {
    case IVY_VINE_GRAB_START:
        arg0->routine.b.b2 = 1;
        arg0->anim_ctrl.w = 0x05000F00;
        p = &arg0->parts_ptr[k_ivy_vine_segment_part_ids[arg0->spawn_params & 1].seg2];
        g_game_state.player_pos_x = p->world_pos_x;
        g_game_state.player_pos_z = p->world_pos_z;
        g_game_state.player_grab_actor = arg0;
        g_game_state.player_grab_seq_ptr = arg0->grab_anim_seq_ptr;
        g_player_state_word = 0x05000000;
        g_game_state.player_grab_delta_ptr = arg0->grab_anim_delta_ptr;
        pad_rumble_add_small(4, 0);
        {
            GameStatePage18000 *tmp = (GameStatePage18000 *)(((u32)&g_game_state + 0x18000) + (((u32)arg0 << 2) & 1U));
            if (((u32)arg0 << 1) & 1U) {
                tmp->player_pos_x = 0;
            }
        }
        pad_rumble_add_large(4, 0xFA, 0);
        { s32 ret = pad_rumble_add_ramp(0x64, 0x32, 0x96, 0); arg0->struggle_timer = 0x96; return ret; }
    case IVY_VINE_GRAB_STRUGGLE:
        if (arg0->anim_ctrl.b.b1 == 0) {
            pad_rumble_add_small(2, 0);
            pad_rumble_add_large(1, 0xB4, 0);
            pad_rumble_add_large(2, 0xFA, 1);
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 5 : 7, arg0);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        { s32 d = actor_check_struggle_input() * 2 + 1; arg0->struggle_timer -= d; }
        if (arg0->struggle_timer < 0) {
            arg0->routine.b.b2 = 2;
            g_game_state.player_routine_2 = 2;
        }
        break;
    case IVY_VINE_GRAB_RELEASE:
        g_game_state.grab_cooldown = 0x78;
        arg0->routine.w = 0x01050000;
        break;
    }
}

void ivy_vine_retract_think(void) {

}

void ivy_vine_retract_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_rand_u8();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case IVY_VINE_RETRACT_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        sndmgr_queue_actor_sfx(6, arg0);
        
    case IVY_VINE_RETRACT_PULL:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (s16) ((actor_rand_u8() & 0x1F) + 0x1E);
            ivy_vine_set_segments_visible(arg0, (*(u8 *)((s8 *)(arg0) + (0x1AB))) & 1, 0);
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01070000;
            (*(s16 *)((s8 *)(arg0) + (0x1F2))) = -1;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        }
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0x1E;
        (*(s16 *)((s8 *)(arg0) + (0x1E4))) = 0;
        (*(s16 *)((s8 *)(arg0) + (0x1E2))) = 0;
        actor_apply_local_vel_xz(arg0, 0x800);
        return;
    }
}

void ivy_vine_hold_think(void) {

}

void ivy_vine_hold_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern IvyVineHoldGameState g_game_state;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case IVY_VINE_HOLD_INIT:
        (*(s32 *)((u8 *)arg0 + 0x1E8)) = 0x05000F00;
        (*(u8 *)((u8 *)arg0 + 6)) = 1;
        break;
    case IVY_VINE_HOLD_WAIT:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (!(g_game_state.player_grab_flags & 0x80)) {
            (*(u8 *)((u8 *)arg0 + 6)) = 2;
        }
        break;
    case IVY_VINE_HOLD_DONE:
        (*(s32 *)((u8 *)arg0 + 4)) = 0x01010000;
        break;
    }
}

void ivy_vine_dormant_think(void) {

}

void ivy_vine_dormant_exec(void) {

}

void ivy_vine_damage(void *arg0) {
    u8 pad[4];
    ((s32 (*)()) (&k_ivy_vine_damage_react_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])();
}

void ivy_vine_damage_retract(void *arg0) {
    extern s32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx();

    s32 pad[14];

    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050000;
    (*(u8 *)((s8 *)(arg0) + (0x26F))) |= 0x80;
    if (actor_rand_u8() & 1) {
        sndmgr_queue_actor_sfx(2, arg0);
    } else {
        sndmgr_queue_actor_sfx(3, arg0);
    }
}

void ivy_vine_die(void *arg0) {
    ((s32 (*)()) (&k_ivy_vine_death_react_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])();
}

void ivy_vine_die_retract(IvyVineDieWork *arg0) {
    extern s32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern u8 k_ivy_vine_segment_part_ids[][7];

    SVECTOR vec;
    void *ptr = &arg0->parts_ptr[k_ivy_vine_segment_part_ids[arg0->spawn_params & 1][0]].world_mtx_base;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    esp_spawn_basic(0x21000, arg0->rot_y, ptr, &vec);
    arg0->hp = 0xFA;
    arg0->routine_word = 0x01050000;
    arg0->invuln_flags |= 0x80;
    if (actor_rand_u8() & 1) {
        sndmgr_queue_actor_sfx(2, arg0);
    } else {
        sndmgr_queue_actor_sfx(3, arg0);
    }
}

void ivy_vine_event(void *arg0) {
    ((s32 (*)()) (&k_ivy_vine_event_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ivy_vine_stub_a(void) {

}

void ivy_vine_dead_noop(void) {

}

void ivy_vine_grab_dispatch_alt(void *arg0) {
    ((s32 (*)()) (&k_ivy_vine_event_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ivy_vine_set_segments_visible(IvyVineVisWork *arg0, u8 arg1, u8 arg2) {
    extern u8 k_ivy_vine_segment_part_ids[];

    u8 i;
    IvyVineVisPart *p;
    u8 *tbl;
    s32 base;

    i = 7;
    tbl = k_ivy_vine_segment_part_ids;
    base = arg1 * 7 - 1;
    do {
        p = &arg0->parts[*(u8 *)((u32)(i + base) + (u32)tbl)];
        if (arg2) {
            p->flags |= 1;
        } else {
            p->flags &= ~1;
        }
    } while (--i);
    if (arg2) {
        arg0->flags &= ~2;
    } else {
        arg0->flags |= 2;
    }
}

void ivy_vine_player_grab_update(void *arg0) {
    ((s32 (*)()) (&k_ivy_vine_event_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void ivy_vine_player_grab_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();
    extern IvyVineHoldGameState g_game_state;

    s32 temp_s0_2;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x250)));
    switch (temp_v1) {
    case IVY_VINE_PL_GRAB_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        sndmgr_queue_sfx_3d((((actor_rand_u8() & 1) + 1) << 0x10) | 0x04000001, (unsigned char *)(arg0) + 0x28);
        temp_s0_2 = actor_same_facing_hemi(arg0, temp_s0);
        actor_turn_toward_xz(arg0, (*(s32 *)((s8 *)(temp_s0) + (0x28))), (*(s32 *)((s8 *)(temp_s0) + (0x30))), 0x800);
        if (temp_s0_2 & 0xFF) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
        }
    case IVY_VINE_PL_GRAB_HELD:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case IVY_VINE_PL_GRAB_BREAK_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
    case IVY_VINE_PL_GRAB_BREAK_ANIM:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100));
        break;
    case IVY_VINE_PL_GRAB_FINISH:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        g_game_state.player_grab_flags &= 0x7F;
        break;
    }
}
