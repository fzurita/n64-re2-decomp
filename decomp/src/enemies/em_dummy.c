/* enemies/em_dummy.c (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define DUMMY_SYS_FLAG_FREEZE            0x20000000
#define DUMMY_BG_COL_RADIUS              0x400
#define DUMMY_INIT_HP                    0xC8
#define DUMMY_HIT_PARAM_DEFAULT          0x7E
#define DUMMY_COL_Y_MIN                  0x5DC
#define DUMMY_COL_Y_MAX                  0x5DC
#define DUMMY_COL_RADIUS_XZ              0x320
#define DUMMY_SIGHT_RANGE                0x320
#define DUMMY_BE_FLAG_INIT               0x0C000000
#define DUMMY_SHADOW_SIZE_PACKED         0x02BC0320
#define DUMMY_TURN_RANGE_WIDE            0x5F4
#define DUMMY_TURN_RANGE_MID             0x400
#define DUMMY_TURN_RANGE_NEAR            0x338
#define DUMMY_TURN_RANGE_INIT            0x320
#define DUMMY_ANIM_CMD_IDLE              0x700
#define DUMMY_DMG_STATE_CLEAR_MASK       0xFD
#define DUMMY_ANIM_CMD_STAGGER_BASE      0x300
#define DUMMY_EVENT_FLAG_PLAYER_HIT      0x40
#define DUMMY_SFX_STAGGER_A              0x04000001
#define DUMMY_SFX_STAGGER_B              0x04010001
#define DUMMY_ANIM_CMD_KNOCKBACK_LAUNCH  0x01060300
#define DUMMY_ANIM_CMD_KNOCKBACK_RECOVER 0x02000300
#define DUMMY_KB_LAUNCH_SPEED            0x320
#define DUMMY_KB_LAUNCH_DECEL            0x96
#define DUMMY_KB_LAUNCH_MIN_SPEED        0x12C
#define DUMMY_KB_RECOVER_DECEL           0x14

typedef struct {
    u8 pad[0x19A60];
    s32 status_flags;
} DummyEmGameStatus;
typedef struct {
    u8 pad0[0x18298];
    F5_PTR_CELL(void) pl_hit_cbs[0x40];
    F5_PTR_CELL(void) pl_dead_cbs[0x40];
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
    F5_PTR_CELL(void) shadow_slot;
    u8 pad20C[0xC];
    s32 skel_data_ptr;
    u8 pad21C[0x18];
    F5_PTR_CELL(DummyEmPart) parts;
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
typedef void (*k_dummy_em_main_state_tbl_PcFn)(void *, s32, s32);
extern F5_FPTR_CELL(k_dummy_em_main_state_tbl_PcFn) k_dummy_em_main_state_tbl[];
extern F5_FPTR_CELL(DummyEmFn0) k_dummy_em_ai_mode_tbl;
extern F5_FPTR_CELL(DummyEmRoutineFn1) k_dummy_em_mode_a_think_tbl[];
extern F5_FPTR_CELL(DummyEmRoutineFn3) k_dummy_em_mode_a_exec_tbl[];
extern F5_FPTR_CELL(DummyEmRoutineFn3) ovl34_D_80162628_b[];
typedef void (*k_dummy_em_death_react_tbl_PcFn)(void *, s32, s32, u8);
extern F5_FPTR_CELL(k_dummy_em_death_react_tbl_PcFn) k_dummy_em_death_react_tbl[][9];
extern F5_FPTR_CELL(DummyEmFn0) k_dummy_em_attack_pl_hit_tbl[];
extern F5_FPTR_CELL(DummyEmFn0) k_dummy_em_pl_dead_tbl[];
extern F5_FPTR_CELL(DummyEmDamageReactFn) k_dummy_em_damage_react_tbl[][9];

extern void col_resolve_actor_all(void *);
extern void col_check_actor_bg(void *, s32);
extern s32 blk_path_update_enemy_route(void *, void *, u8, u8);
extern void shadow_alloc_slot(void *, u32, u32, s32, void *);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(DummyEmStaggerWork *, void *, void *, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_sfx_3d(s32, void *);
void dummy_em_player_hit_dispatch(DummyEmWork *em);
void dummy_em_player_dead_dispatch(DummyEmWork *em);

void dummy_em_main(DummyEmWork *em) {
    s32 pad[2];
    u8 cooldown;

    blk_path_update_enemy_route(em, &g_player_pos, 0, 0);
    if (!(((DummyEmGameStatus *)g_game_state)->status_flags & DUMMY_SYS_FLAG_FREEZE)) {
        cooldown = em->hit_cooldown;
        if (cooldown & BIT_MASK_7) {
            em->hit_cooldown = (u8) (cooldown - 1);
        }
        F5_FPTR_GET(k_dummy_em_main_state_tbl[em->routine.b.main_state], k_dummy_em_main_state_tbl_PcFn)(em, em->anim_data_ptr, em->skel_data_ptr);
        col_resolve_actor_all(em);
        col_check_actor_bg(em, DUMMY_BG_COL_RADIUS);
    }
}

void dummy_em_unused_noop(void) {

}

void dummy_em_init(DummyEmWork *em) {
    s32 pad[2];

    em->routine.word = RE2_RTN_MOVE_0;
    em->hp = DUMMY_INIT_HP;
    em->hit_param_0 = -DUMMY_HIT_PARAM_DEFAULT;
    em->hit_param_1 = -DUMMY_HIT_PARAM_DEFAULT;
    em->hit_param_2 = -DUMMY_HIT_PARAM_DEFAULT;
    em->hit_state = 1;
    em->col_rad_y = -DUMMY_COL_Y_MIN;
    em->col_ofs_y = DUMMY_COL_RADIUS_XZ;
    em->col_floor = DUMMY_COL_RADIUS_XZ;
    em->col_ceil = DUMMY_COL_Y_MAX;
    em->col_rx = DUMMY_COL_RADIUS_XZ;
    em->col_rz = DUMMY_COL_RADIUS_XZ;
    em->sight_range = DUMMY_SIGHT_RANGE;
    em->ai_var_2 = 0;
    em->ai_var_1 = 0;
    em->ai_var_0 = 0;
    em->hit_cooldown = 0;
    em->col_ofs_x = 0;
    em->col_ofs_z = 0;
    em->be_flg |= DUMMY_BE_FLAG_INIT;
    shadow_alloc_slot(&em->shadow_slot, 0, DUMMY_SHADOW_SIZE_PACKED, 0, &F5_PTR_GET(em->parts, DummyEmPart)->world_x);
    F5_PTR_SET(((DummyEmCallbackTable *)g_game_state)->pl_hit_cbs[em->actor_id - EM_ID_ZOMBIE_COP], void, &dummy_em_player_hit_dispatch);
    F5_PTR_SET(((DummyEmCallbackTable *)g_game_state)->pl_dead_cbs[em->actor_id - EM_ID_ZOMBIE_COP], void, &dummy_em_player_dead_dispatch);
    em->be_flg |= BE_FLAG_COLLIDE;
}

void dummy_em_ai_dispatch(DummyEmWork *em) {
    F5_FPTR_GET((&k_dummy_em_ai_mode_tbl)[em->status_flags & BIT_MASK_6], DummyEmFn0)();
}

void dummy_em_mode_a_dispatch(DummyEmRoutineWork *em, s32 anim_data, s32 skel_data) {
    F5_FPTR_GET(k_dummy_em_mode_a_think_tbl[em->routine_1], DummyEmRoutineFn1)(em);
    F5_FPTR_GET(k_dummy_em_mode_a_exec_tbl[em->routine_1], DummyEmRoutineFn3)(em, anim_data, skel_data);
}

void dummy_em_mode_b_dispatch(DummyEmRoutineWork *em, s32 anim_data, s32 skel_data) {

    ((DummyEmRoutineFn1 *)k_dummy_em_damage_react_tbl)[em->routine_1](em);
    F5_FPTR_GET(ovl34_D_80162628_b[em->routine_1], DummyEmRoutineFn3)(em, anim_data, skel_data);
}

void dummy_em_turn_init(DummyEmWork *em) {
    actor_calc_turn_step_xz(em, ((DummyEmPlayerTarget *)g_game_state)->player_pos_x, ((DummyEmPlayerTarget *)g_game_state)->player_pos_z, DUMMY_TURN_RANGE_MID);
    actor_calc_turn_step_xz(em, ((DummyEmPlayerTarget *)g_game_state)->player_pos_x, ((DummyEmPlayerTarget *)g_game_state)->player_pos_z, DUMMY_TURN_RANGE_INIT);
    em->routine.b.sub_state = 1;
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

s32 dummy_em_idle_anim(DummyEmWork *em, s32 anim_data, s32 skel_data) {
    u8 step;

    step = em->routine.b.step;
    switch (step) {                              
    case DUMMY_IDLE_INIT:
        em->anim_cmd = DUMMY_ANIM_CMD_IDLE;
        em->routine.b.step = 1U;
        em->damage_state &= DUMMY_DMG_STATE_CLEAR_MASK;
        
    case DUMMY_IDLE_STEP:
        return skelanim_step_euler_keyframe(em, F5_PTR(void, anim_data), F5_PTR(void, skel_data), FX_EIGHTH);
    default:
        return 1;
    }
}

void dummy_em_turn_track(void *em) {
    s32 pad[14];
    actor_calc_turn_step_xz(em, ((DummyEmPlayerTrackPos *)g_game_state)->player_pos_x, ((DummyEmPlayerTrackPos *)g_game_state)->player_pos_z, DUMMY_TURN_RANGE_WIDE);
    actor_calc_turn_step_xz(em, ((DummyEmPlayerTrackPos *)g_game_state)->player_pos_x, ((DummyEmPlayerTrackPos *)g_game_state)->player_pos_z, DUMMY_TURN_RANGE_NEAR);
    actor_calc_turn_step_xz(em, ((DummyEmPlayerTrackPos *)g_game_state)->player_pos_x, ((DummyEmPlayerTrackPos *)g_game_state)->player_pos_z, DUMMY_TURN_RANGE_MID);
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

void dummy_em_damage_dispatch(DummyEmWork *em, s32 anim_data, s32 skel_data) {
    F5_FPTR_GET(k_dummy_em_damage_react_tbl[em->routine.b.sub_state - 1][em->hit_zone], DummyEmDamageReactFn)(em, anim_data, skel_data);
}

void dummy_em_damage_alt_noop(void) {

}

void dummy_em_damage_noop(void) {

}

void dummy_em_death_dispatch(DummyEmWork *em, s32 anim_data, s32 skel_data) {
    u8 hit_zone = em->hit_zone;
    F5_FPTR_GET(k_dummy_em_death_react_tbl[(s32)em->routine.b.sub_state - 1][hit_zone], k_dummy_em_death_react_tbl_PcFn)(em, anim_data, skel_data, hit_zone);
}

void dummy_em_death_noop(void) {

}

void dummy_em_attack_dispatch(DummyEmWork *em) {
    F5_FPTR_GET(k_dummy_em_attack_pl_hit_tbl[em->routine.b.sub_state], DummyEmFn0)();
}

void dummy_em_attack_noop(void) {

}

void dummy_em_corpse_noop(void) {

}

void dummy_em_player_hit_dispatch(DummyEmWork *em) {
    F5_FPTR_GET(k_dummy_em_attack_pl_hit_tbl[em->routine.b.sub_state], DummyEmFn0)();
}

void dummy_em_player_hit_stagger(DummyEmStaggerWork *em, s32 anim_data, s32 skel_data) {
    switch (em->routine.b.step) {
    case DUMMY_STAGGER_INIT:
        em->routine.b.step = DUMMY_STAGGER_PLAY;
        em->anim_cmd = (em->routine.b.sub_state << 24) + DUMMY_ANIM_CMD_STAGGER_BASE;
        ((DummyEmGlobalFlags *)g_game_state)->event_flags |= DUMMY_EVENT_FLAG_PLAYER_HIT;
        em->damage_state = 1;
        em->invuln_flags |= S8_SIGN_BIT;
        if (em->routine.b.sub_state == 0) {
            sndmgr_queue_sfx_3d(DUMMY_SFX_STAGGER_A, &em->pos_x);
        } else {
            sndmgr_queue_sfx_3d(DUMMY_SFX_STAGGER_B, &em->pos_x);
        }
    case DUMMY_STAGGER_PLAY:
        actor_extract_anim_root_delta(em, F5_PTR(void, anim_data), F5_PTR(void, skel_data), 0);
        if (skelanim_step_euler_keyframe(em, F5_PTR(void, anim_data), F5_PTR(void, skel_data), FX_QUARTER) != 0) {
            em->routine.word = RE2_RTN_MOVE_0;
            em->damage_state = 0;
            em->invuln_flags &= ~S8_SIGN_BIT;
            ((DummyEmGlobalFlags *)g_game_state)->event_flags &= ~DUMMY_EVENT_FLAG_PLAYER_HIT;
        }
        actor_apply_local_vel_xz(em, 0);
        break;
    }
}

void dummy_em_player_hit_knockback(DummyEmKnockbackWork *em, s32 anim_data, s32 skel_data) {
    switch (em->routine.b.b2) {
    case DUMMY_KNOCKBACK_LAUNCH_INIT:
        em->anim_cmd = DUMMY_ANIM_CMD_KNOCKBACK_LAUNCH;
        em->routine.b.b2 = DUMMY_KNOCKBACK_LAUNCH_SLIDE;
        em->move_speed_x = DUMMY_KB_LAUNCH_SPEED;
        em->move_speed_z = 0;
        ((DummyEmGlobalFlags *)g_game_state)->event_flags |= DUMMY_EVENT_FLAG_PLAYER_HIT;
        em->damage_state = 1;
        em->invuln_flags |= S8_SIGN_BIT;
    case DUMMY_KNOCKBACK_LAUNCH_SLIDE:
        em->routine.b.b2 += skelanim_step_euler_keyframe(em, F5_PTR(void, anim_data), F5_PTR(void, skel_data), FX_QUARTER);
        em->move_speed_x -= DUMMY_KB_LAUNCH_DECEL;
        if (em->move_speed_x < DUMMY_KB_LAUNCH_MIN_SPEED) {
            em->move_speed_x = DUMMY_KB_LAUNCH_MIN_SPEED;
        }
        break;
    case DUMMY_KNOCKBACK_RECOVER_INIT:
        em->anim_cmd = DUMMY_ANIM_CMD_KNOCKBACK_RECOVER;
        em->routine.b.b2 = DUMMY_KNOCKBACK_RECOVER_SLIDE;
    case DUMMY_KNOCKBACK_RECOVER_SLIDE:
        em->routine.b.b2 += skelanim_step_euler_keyframe(em, F5_PTR(void, anim_data), F5_PTR(void, skel_data), FX_QUARTER);
        em->move_speed_x -= DUMMY_KB_RECOVER_DECEL;
        if (em->move_speed_x < 0) {
            em->move_speed_x = 0;
        }
        break;
    case DUMMY_KNOCKBACK_DONE:
        em->routine.w = RE2_RTN_MOVE_0;
        em->damage_state = 1;
        em->invuln_flags &= ~S8_SIGN_BIT;
        ((DummyEmGlobalFlags *)g_game_state)->event_flags &= ~DUMMY_EVENT_FLAG_PLAYER_HIT;
        break;
    }
    actor_apply_local_vel_xz(em, ANGLE_180);
}

void dummy_em_player_dead_dispatch(DummyEmWork *em) {
    F5_FPTR_GET(k_dummy_em_pl_dead_tbl[em->routine.b.sub_state], DummyEmFn0)();
}
