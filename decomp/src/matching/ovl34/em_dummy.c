/* Merged Pure-C TU: ovl34/ovl34_mod_01 (5 TUs, profile=gcc281_o2_asn64) */
#include "types.h"

typedef struct {
    u8 pad[0x19A60];
    s32 f19A60;
} S_800c76b0;
typedef struct {
    u8 pad0[0x18298];
    void *f18298[0x40];
    void *f18398[0x40];
} S_800c76b0_u2;
typedef struct { u8 pad[5]; u8 unk5; } Work;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} S_800c76b0_u6;
typedef struct {
    u8 pad0[0x19AA8];
    s32 unk19AA8;
    s32 unk19AAC;
    s32 unk19AB0;
} S_800c76b0_u8;
typedef struct {
    u8 pad00[4];
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x1BC];
    s32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u4;
typedef struct {
    u8 pad00[0x19A5C];
    u32 f19A5C;
} GState;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x1D8];
    s16 f1E0;
    u16 pad1E2;
    s16 f1E4;
    u16 pad1E6;
    s32 f1E8;
    u8 pad1EC[0x70];
    s8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Work_u6;

extern s32 g_player_pos;
extern void (*k_dummy_em_main_state_tbl[])(void *, s32, s32);
extern s32 k_dummy_em_ai_mode_tbl;
extern s32 k_dummy_em_mode_a_think_tbl;
extern s32 k_dummy_em_mode_a_exec_tbl;
extern s32 ovl34_D_80162628_b;
extern void (*k_dummy_em_death_react_tbl[][9])(void *, s32, s32, u8);
extern s32 k_dummy_em_attack_pl_hit_tbl;
extern s32 k_dummy_em_pl_dead_tbl;

extern void col_resolve_actor_all();
extern void col_check_actor_bg();
extern void blk_path_update_enemy_route();
extern void shadow_alloc_slot();
extern s32 actor_calc_turn_step_xz();
extern void actor_extract_anim_root_delta(Work_u4 *, s32, s32, s32);
extern void sndmgr_queue_sfx_3d(s32, void *);
void dummy_em_player_hit_dispatch(void *arg0);
void dummy_em_player_dead_dispatch(void *arg0);

void dummy_em_main(void *arg0) {
    extern S_800c76b0 g_game_state;

    s32 pad[2];
    u8 temp_v1;

    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (!(g_game_state.f19A60 & 0x20000000)) {
        temp_v1 = (*(u8 *)((s8 *)(arg0) + (0x26F)));
        if (temp_v1 & 0x7F) {
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) (temp_v1 - 1);
        }
        k_dummy_em_main_state_tbl[(*(u8 *)((s8 *)(arg0) + (4)))](arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))));
        col_resolve_actor_all(arg0);
        col_check_actor_bg(arg0, 0x400);
    }
}

void dummy_em_unused_noop(void) {

}

void dummy_em_init(void *arg0) {
    extern S_800c76b0_u2 g_game_state;

    s32 pad[2];

    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
    (*(s16 *)((s8 *)(arg0) + (0x1F2))) = 0xC8;
    (*(s8 *)((s8 *)(arg0) + (0x1ED))) = -0x7E;
    (*(s8 *)((s8 *)(arg0) + (0x1EE))) = -0x7E;
    (*(s8 *)((s8 *)(arg0) + (0x1EF))) = -0x7E;
    (*(s32 *)((s8 *)(arg0) + (0x284))) = 1;
    (*(s16 *)((s8 *)(arg0) + (0x134))) = -0x5DC;
    (*(s16 *)((s8 *)(arg0) + (0x136))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x138))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x13A))) = 0x5DC;
    (*(s16 *)((s8 *)(arg0) + (0x12C))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x12E))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x28A))) = 0x320;
    (*(s16 *)((s8 *)(arg0) + (0x26C))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x268))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x264))) = 0;
    (*(s8 *)((s8 *)(arg0) + (0x26F))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x130))) = 0;
    (*(s16 *)((s8 *)(arg0) + (0x132))) = 0;
    (*(s32 *)(arg0)) |= 0x0C000000;
    shadow_alloc_slot((unsigned char *)(arg0) + 0x208, 0, 0x02BC0320, 0, (*(s32 *)((s8 *)(arg0) + (0x234))) + 0x4C);
    g_game_state.f18298[(*(u8 *)((s8 *)(arg0) + (8))) - 0x10] = &dummy_em_player_hit_dispatch;
    g_game_state.f18398[(*(u8 *)((s8 *)(arg0) + (8))) - 0x10] = &dummy_em_player_dead_dispatch;
    (*(s32 *)(arg0)) |= 4;
}

void dummy_em_ai_dispatch(void *arg0) {
    ((s32 (*)()) (&k_dummy_em_ai_mode_tbl)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F])();
}

void dummy_em_mode_a_dispatch(Work *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(Work *)) (&k_dummy_em_mode_a_think_tbl)[arg0->unk5])(arg0);
    ((s32 (*)(Work *, s32, s32)) (&k_dummy_em_mode_a_exec_tbl)[arg0->unk5])(arg0, arg1, arg2);
}

void dummy_em_mode_b_dispatch(Work *arg0, s32 arg1, s32 arg2) {
    extern s32 k_dummy_em_damage_react_tbl;

    ((s32 (*)(Work *)) (&k_dummy_em_damage_react_tbl)[arg0->unk5])(arg0);
    ((s32 (*)(Work *, s32, s32)) (&ovl34_D_80162628_b)[arg0->unk5])(arg0, arg1, arg2);
}

void dummy_em_turn_init(void *arg0) {
    extern S_800c76b0_u6 g_game_state;

    actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400);
    actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x320);
    *(s8 *)((u8 *)arg0 + 5) = 1;
}

s32 dummy_em_idle_anim(s32 arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x25C))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x25C))) & 0xFD);
        
    case 1:
        return skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
    default:
        return 1;
    }
}

void dummy_em_turn_track(s32 arg0) {
    extern S_800c76b0_u8 g_game_state;

    s32 pad[14];
    actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x5F4);
    actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x338);
    actor_calc_turn_step_xz(arg0, g_game_state.unk19AA8, g_game_state.unk19AB0, 0x400);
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

void dummy_em_damage_dispatch(void *arg0, s32 arg1, s32 arg2) {
    extern void (*k_dummy_em_damage_react_tbl[][9])(void *, s32, s32);

    k_dummy_em_damage_react_tbl[(*(u8 *)((u8 *)arg0 + 5)) - 1][*(u8 *)((u8 *)arg0 + 0x26E)](arg0, arg1, arg2);
}

void dummy_em_damage_alt_noop(void) {

}

void dummy_em_damage_noop(void) {

}

void dummy_em_death_dispatch(void *arg0, s32 arg1, s32 arg2) {
    u8 temp_a3 = (*(u8 *)((s8 *)(arg0) + (0x26E)));
    k_dummy_em_death_react_tbl[(s32)(*(u8 *)((s8 *)(arg0) + (5))) - 1][temp_a3](arg0, arg1, arg2, temp_a3);
}

void dummy_em_death_noop(void) {

}

void dummy_em_attack_dispatch(void *arg0) {
    ((s32 (*)()) (&k_dummy_em_attack_pl_hit_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void dummy_em_attack_noop(void) {

}

void dummy_em_corpse_noop(void) {

}

void dummy_em_player_hit_dispatch(void *arg0) {
    ((s32 (*)()) (&k_dummy_em_attack_pl_hit_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void dummy_em_player_hit_stagger(Work_u4 *arg0, s32 arg1, s32 arg2) {
    extern GState g_game_state;

    extern void actor_apply_local_vel_xz(Work_u4 *, s32);
    extern s32 skelanim_step_euler_keyframe(Work_u4 *, s32, s32, s32);

    switch (((u8 *)arg0)[6]) {
    case 0:
        ((u8 *)arg0)[6] = 1;
        arg0->f1E8 = (((u8 *)arg0)[5] << 24) + 0x300;
        g_game_state.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
        if (((u8 *)arg0)[5] == 0) {
            sndmgr_queue_sfx_3d(0x04000001, &arg0->f28);
        } else {
            sndmgr_queue_sfx_3d(0x04010001, &arg0->f28);
        }
    case 1:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400) != 0) {
            arg0->f04 = 0x01000000;
            arg0->f25C = 0;
            arg0->f26F &= ~0x80;
            g_game_state.f19A5C &= ~0x40;
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void dummy_em_player_hit_knockback(Work_u6 *arg0, s32 arg1, s32 arg2) {
    extern GState g_game_state;

    extern void actor_apply_local_vel_xz(Work_u6 *, s32);
    extern s32 skelanim_step_euler_keyframe(Work_u6 *, s32, s32, s32);

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x01060300;
        arg0->f04.b.b2 = 1;
        arg0->f1E0 = 0x320;
        arg0->f1E4 = 0;
        g_game_state.f19A5C |= 0x40;
        arg0->f25C = 1;
        arg0->f26F |= 0x80;
    case 1:
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        arg0->f1E0 -= 0x96;
        if (arg0->f1E0 < 0x12C) {
            arg0->f1E0 = 0x12C;
        }
        break;
    case 2:
        arg0->f1E8 = 0x02000300;
        arg0->f04.b.b2 = 3;
    case 3:
        arg0->f04.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        arg0->f1E0 -= 0x14;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 4:
        arg0->f04.w = 0x01000000;
        arg0->f25C = 1;
        arg0->f26F &= ~0x80;
        g_game_state.f19A5C &= ~0x40;
        break;
    }
    actor_apply_local_vel_xz(arg0, 0x800);
}

void dummy_em_player_dead_dispatch(void *arg0) {
    ((s32 (*)()) (&k_dummy_em_pl_dead_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}
