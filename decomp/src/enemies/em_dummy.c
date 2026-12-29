/* enemies/em_dummy.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A60];
    s32 status_flags;
} DummyEmGameStatus;
typedef struct {
    u8 pad0[0x18298];
    void *pl_hit_cbs[0x40];
    void *pl_dead_cbs[0x40];
} DummyEmCallbackTable;
typedef struct { u8 pad[5]; u8 routine_1; } DummyEmRoutineWork;
typedef struct {
    u8 pad[0x19AA8];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
} DummyEmPlayerTarget;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 player_pos_y;
    s32 player_pos_z;
} DummyEmPlayerTrackPos;
typedef struct {
    u8 pad00[0x4C];
    s32 world_x;
} DummyEmPart;
typedef struct {
    u32 be_flg;
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 step;
            u8 flag;
        } b;
    } routine;
    u8 actor_id;
    u8 pad09[0x123];
    s16 col_rx;
    s16 col_rz;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_rad_y;
    s16 col_ofs_y;
    s16 col_floor;
    s16 col_ceil;
    u8 pad13C[0x68];
    s32 anim_data_ptr;
    u8 pad1A8[2];
    u16 status_flags;
    u8 pad1AC[0x3C];
    s32 anim_cmd;
    u8 pad1EC;
    s8 hit_param_0;
    s8 hit_param_1;
    s8 hit_param_2;
    u8 pad1F0[2];
    s16 hp;
    u8 pad1F4[0x14];
    void *shadow_slot;
    u8 pad20C[0xC];
    s32 skel_data_ptr;
    u8 pad21C[0x18];
    DummyEmPart *parts;
    u8 pad238[0x24];
    u8 damage_state;
    u8 pad25D[7];
    s16 ai_var_0;
    u8 pad266[2];
    s16 ai_var_1;
    u8 pad26A[2];
    s16 ai_var_2;
    u8 hit_zone;
    u8 hit_cooldown;
    u8 pad270[0x14];
    s32 hit_state;
    u8 pad288[2];
    s16 sight_range;
} DummyEmWork;
typedef struct {
    u8 pad00[4];
    union {
        u32 word;
        struct {
            u8 main_state;
            u8 sub_state;
            u8 step;
            u8 flag;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x1BC];
    s32 anim_cmd;
    u8 pad1EC[0x70];
    u8 damage_state;
    u8 pad25D[0x12];
    u8 invuln_flags;
} DummyEmStaggerWork;
typedef struct {
    u8 pad00[0x19A5C];
    u32 event_flags;
} DummyEmGlobalFlags;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } routine;
    u8 pad08[0x1D8];
    s16 move_speed_x;
    u16 pad1E2;
    s16 move_speed_z;
    u16 pad1E6;
    s32 anim_cmd;
    u8 pad1EC[0x70];
    s8 damage_state;
    u8 pad25D[0x12];
    u8 invuln_flags;
} DummyEmKnockbackWork;

typedef s32 (*DummyEmFn0)(void);
typedef s32 (*DummyEmRoutineFn1)(DummyEmRoutineWork *);
typedef s32 (*DummyEmRoutineFn3)(DummyEmRoutineWork *, s32, s32);
typedef void (*DummyEmDamageReactFn)(void *, s32, s32);

extern u8 g_game_state[];
extern s32 g_player_pos;
extern void (*k_dummy_em_main_state_tbl[])(void *, s32, s32);
extern DummyEmFn0 k_dummy_em_ai_mode_tbl;
extern DummyEmRoutineFn1 k_dummy_em_mode_a_think_tbl[];
extern DummyEmRoutineFn3 k_dummy_em_mode_a_exec_tbl[];
extern DummyEmRoutineFn3 ovl34_D_80162628_b[];
extern void (*k_dummy_em_death_react_tbl[][9])(void *, s32, s32, u8);
extern DummyEmFn0 k_dummy_em_attack_pl_hit_tbl[];
extern DummyEmFn0 k_dummy_em_pl_dead_tbl[];
extern DummyEmDamageReactFn k_dummy_em_damage_react_tbl[][9];

extern void col_resolve_actor_all();
extern void col_check_actor_bg();
extern void blk_path_update_enemy_route();
extern void shadow_alloc_slot();
extern s32 actor_calc_turn_step_xz();
extern void actor_extract_anim_root_delta(DummyEmStaggerWork *, s32, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
void dummy_em_player_hit_dispatch(DummyEmWork *arg0);
void dummy_em_player_dead_dispatch(DummyEmWork *arg0);

void dummy_em_main(DummyEmWork *arg0) {
    s32 pad[2];
    u8 temp_v1;

    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (!(((DummyEmGameStatus *)g_game_state)->status_flags & 0x20000000)) {
        temp_v1 = arg0->hit_cooldown;
        if (temp_v1 & 0x7F) {
            arg0->hit_cooldown = (u8) (temp_v1 - 1);
        }
        k_dummy_em_main_state_tbl[arg0->routine.b.main_state](arg0, arg0->anim_data_ptr, arg0->skel_data_ptr);
        col_resolve_actor_all(arg0);
        col_check_actor_bg(arg0, 0x400);
    }
}

void dummy_em_unused_noop(void) {

}

void dummy_em_init(DummyEmWork *arg0) {
    s32 pad[2];

    arg0->routine.word = 0x01000000;
    arg0->hp = 0xC8;
    arg0->hit_param_0 = -0x7E;
    arg0->hit_param_1 = -0x7E;
    arg0->hit_param_2 = -0x7E;
    arg0->hit_state = 1;
    arg0->col_rad_y = -0x5DC;
    arg0->col_ofs_y = 0x320;
    arg0->col_floor = 0x320;
    arg0->col_ceil = 0x5DC;
    arg0->col_rx = 0x320;
    arg0->col_rz = 0x320;
    arg0->sight_range = 0x320;
    arg0->ai_var_2 = 0;
    arg0->ai_var_1 = 0;
    arg0->ai_var_0 = 0;
    arg0->hit_cooldown = 0;
    arg0->col_ofs_x = 0;
    arg0->col_ofs_z = 0;
    arg0->be_flg |= 0x0C000000;
    shadow_alloc_slot(&arg0->shadow_slot, 0, 0x02BC0320, 0, &arg0->parts->world_x);
    ((DummyEmCallbackTable *)g_game_state)->pl_hit_cbs[arg0->actor_id - 0x10] = &dummy_em_player_hit_dispatch;
    ((DummyEmCallbackTable *)g_game_state)->pl_dead_cbs[arg0->actor_id - 0x10] = &dummy_em_player_dead_dispatch;
    arg0->be_flg |= 4;
}

void dummy_em_ai_dispatch(DummyEmWork *arg0) {
    (&k_dummy_em_ai_mode_tbl)[arg0->status_flags & 0x3F]();
}

void dummy_em_mode_a_dispatch(DummyEmRoutineWork *arg0, s32 arg1, s32 arg2) {
    k_dummy_em_mode_a_think_tbl[arg0->routine_1](arg0);
    k_dummy_em_mode_a_exec_tbl[arg0->routine_1](arg0, arg1, arg2);
}

void dummy_em_mode_b_dispatch(DummyEmRoutineWork *arg0, s32 arg1, s32 arg2) {

    ((DummyEmRoutineFn1 *)k_dummy_em_damage_react_tbl)[arg0->routine_1](arg0);
    ovl34_D_80162628_b[arg0->routine_1](arg0, arg1, arg2);
}

void dummy_em_turn_init(DummyEmWork *arg0) {
    actor_calc_turn_step_xz(arg0, ((DummyEmPlayerTarget *)g_game_state)->player_pos_x, ((DummyEmPlayerTarget *)g_game_state)->player_pos_z, 0x400);
    actor_calc_turn_step_xz(arg0, ((DummyEmPlayerTarget *)g_game_state)->player_pos_x, ((DummyEmPlayerTarget *)g_game_state)->player_pos_z, 0x320);
    arg0->routine.b.sub_state = 1;
}

enum DummyEmIdleStep {
    DUMMY_IDLE_INIT = 0,
    DUMMY_IDLE_STEP = 1
};

enum DummyEmStaggerStep {
    DUMMY_STAGGER_INIT = 0,
    DUMMY_STAGGER_PLAY = 1
};

enum DummyEmKnockbackStep {
    DUMMY_KNOCKBACK_LAUNCH_INIT   = 0,
    DUMMY_KNOCKBACK_LAUNCH_SLIDE  = 1,
    DUMMY_KNOCKBACK_RECOVER_INIT  = 2,
    DUMMY_KNOCKBACK_RECOVER_SLIDE = 3,
    DUMMY_KNOCKBACK_DONE          = 4
};

s32 dummy_em_idle_anim(DummyEmWork *arg0, s32 arg1, s32 arg2) {
    u8 temp_v1;

    temp_v1 = arg0->routine.b.step;
    switch (temp_v1) {                              
    case DUMMY_IDLE_INIT:
        arg0->anim_cmd = 0x700;
        arg0->routine.b.step = 1U;
        arg0->damage_state &= 0xFD;
        
    case DUMMY_IDLE_STEP:
        return skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    default:
        return 1;
    }
}

void dummy_em_turn_track(s32 arg0) {
    s32 pad[14];
    actor_calc_turn_step_xz(arg0, ((DummyEmPlayerTrackPos *)g_game_state)->player_pos_x, ((DummyEmPlayerTrackPos *)g_game_state)->player_pos_z, 0x5F4);
    actor_calc_turn_step_xz(arg0, ((DummyEmPlayerTrackPos *)g_game_state)->player_pos_x, ((DummyEmPlayerTrackPos *)g_game_state)->player_pos_z, 0x338);
    actor_calc_turn_step_xz(arg0, ((DummyEmPlayerTrackPos *)g_game_state)->player_pos_x, ((DummyEmPlayerTrackPos *)g_game_state)->player_pos_z, 0x400);
}

void dummy_em_action_01_noop(void) {

}

void dummy_em_action_02_noop(void) {

}

void dummy_em_action_03_noop(void) {

}

void dummy_em_action_04_noop(void) {

}

void dummy_em_action_05_noop(void) {

}

void dummy_em_action_06_noop(void) {

}

void dummy_em_action_07_noop(void) {

}

void dummy_em_action_08_noop(void) {

}

void dummy_em_action_09_noop(void) {

}

void dummy_em_action_10_noop(void) {

}

void dummy_em_action_11_noop(void) {

}

void dummy_em_action_12_noop(void) {

}

void dummy_em_action_13_noop(void) {

}

void dummy_em_action_14_noop(void) {

}

void dummy_em_action_15_noop(void) {

}

void dummy_em_action_16_noop(void) {

}

void dummy_em_action_17_noop(void) {

}

void dummy_em_damage_dispatch(DummyEmWork *arg0, s32 arg1, s32 arg2) {
    k_dummy_em_damage_react_tbl[arg0->routine.b.sub_state - 1][arg0->hit_zone](arg0, arg1, arg2);
}

void dummy_em_damage_alt_noop(void) {

}

void dummy_em_damage_noop(void) {

}

void dummy_em_death_dispatch(DummyEmWork *arg0, s32 arg1, s32 arg2) {
    u8 temp_a3 = arg0->hit_zone;
    k_dummy_em_death_react_tbl[(s32)arg0->routine.b.sub_state - 1][temp_a3](arg0, arg1, arg2, temp_a3);
}

void dummy_em_death_noop(void) {

}

void dummy_em_attack_dispatch(DummyEmWork *arg0) {
    k_dummy_em_attack_pl_hit_tbl[arg0->routine.b.sub_state]();
}

void dummy_em_attack_noop(void) {

}

void dummy_em_corpse_noop(void) {

}

void dummy_em_player_hit_dispatch(DummyEmWork *arg0) {
    k_dummy_em_attack_pl_hit_tbl[arg0->routine.b.sub_state]();
}

void dummy_em_player_hit_stagger(DummyEmStaggerWork *arg0, s32 arg1, s32 arg2) {
    switch (arg0->routine.b.step) {
    case DUMMY_STAGGER_INIT:
        arg0->routine.b.step = 1;
        arg0->anim_cmd = (arg0->routine.b.sub_state << 24) + 0x300;
        ((DummyEmGlobalFlags *)g_game_state)->event_flags |= 0x40;
        arg0->damage_state = 1;
        arg0->invuln_flags |= 0x80;
        if (arg0->routine.b.sub_state == 0) {
            sndmgr_queue_sfx_3d(0x04000001, &arg0->pos_x);
        } else {
            sndmgr_queue_sfx_3d(0x04010001, &arg0->pos_x);
        }
    case DUMMY_STAGGER_PLAY:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->routine.word = 0x01000000;
            arg0->damage_state = 0;
            arg0->invuln_flags &= ~0x80;
            ((DummyEmGlobalFlags *)g_game_state)->event_flags &= ~0x40;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void dummy_em_player_hit_knockback(DummyEmKnockbackWork *arg0, s32 arg1, s32 arg2) {
    switch (arg0->routine.b.b2) {
    case DUMMY_KNOCKBACK_LAUNCH_INIT:
        arg0->anim_cmd = 0x01060300;
        arg0->routine.b.b2 = 1;
        arg0->move_speed_x = 0x320;
        arg0->move_speed_z = 0;
        ((DummyEmGlobalFlags *)g_game_state)->event_flags |= 0x40;
        arg0->damage_state = 1;
        arg0->invuln_flags |= 0x80;
    case DUMMY_KNOCKBACK_LAUNCH_SLIDE:
        arg0->routine.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        arg0->move_speed_x -= 0x96;
        if (arg0->move_speed_x < 0x12C) {
            arg0->move_speed_x = 0x12C;
        }
        break;
    case DUMMY_KNOCKBACK_RECOVER_INIT:
        arg0->anim_cmd = 0x02000300;
        arg0->routine.b.b2 = 3;
    case DUMMY_KNOCKBACK_RECOVER_SLIDE:
        arg0->routine.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        arg0->move_speed_x -= 0x14;
        if (arg0->move_speed_x < 0) {
            arg0->move_speed_x = 0;
        }
        break;
    case DUMMY_KNOCKBACK_DONE:
        arg0->routine.w = 0x01000000;
        arg0->damage_state = 1;
        arg0->invuln_flags &= ~0x80;
        ((DummyEmGlobalFlags *)g_game_state)->event_flags &= ~0x40;
        break;
    }
    actor_apply_local_vel_xz(arg0, 0x800);
}

void dummy_em_player_dead_dispatch(DummyEmWork *arg0) {
    k_dummy_em_pl_dead_tbl[arg0->routine.b.sub_state]();
}
