/* Merged Pure-C TU: ovl25/ovl25_mod_01 (32 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u8 pad0[0x19A60];
    s32 f19A60;
    u8 pad1[0x14];
    u16 f19A78;
} GlobalC76B0;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 pad5[0x19F];
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0x6C];
    s32 f218;
} Obj_ovl25_80161cf0;
typedef struct {
    u32 f00;
    u8 pad04[0x12C];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    u16 f66;
    u8 pad68[0xC4];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x6E];
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    u32 f1E8;
    u8 pad1EC[1];
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    s16 f1F4;
    u8 pad1F6[0x12];
    u8 f208[0x2C];
    Part *f234;
    u8 pad238[0x24];
    s8 f25C;
    u8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A[2];
    s16 f26C;
    u8 pad26E[1];
    s8 f26F;
    u8 pad270[0x14];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    u16 f2B4;
    u8 pad2B6[2];
    s32 f2B8;
    s32 f2BC;
    s16 f2C0;
} EnemyWork;
typedef struct {
    u8 pad0[0x1830C];
    void *f1830C;
    u8 pad18310[0x1768];
    s16 f19A78;
} GState;
typedef struct { u8 pad[5]; u8 unk5; } Work;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 pad2C;
    s32 f30;
    u8 pad34[0x177];
    u8 f1AB;
    u8 pad1AC[0xC3];
    s8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x28];
    s32 f2B8;
    s32 f2BC;
    s16 f2C0;
} Work_u5;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} GState_u5;
typedef struct M2cAutoStruct_ovl25_80162438_arg0 { u8 pad_0[0x4]; s32 f_0x4; u8 pad_1[0x1A2]; u16 f_0x1AA; u8 pad_2[0x88]; s32 f_0x234; } M2cAutoStruct_ovl25_80162438_arg0;
typedef struct M2cAutoElem_ovl25_80162438_ovl25_D_80163020 { u8 pad_0[0x2]; u8 f_0x2; u8 pad_end[0x4]; } M2cAutoElem_ovl25_80162438_ovl25_D_80163020;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f_19AA8;
    s32 f_19AAC;
    s32 f_19AB0;
} GlobalC76B0_u8;
typedef struct {
    u8 pad0[0x19A78];
    u16 unk19A78;
    u8 pad1[0x275];
    u8 unk19CEF;
} S_800c76b0;
typedef struct M2cAutoStruct_ovl25_80162630_arg0 { u8 pad_0[0x4]; s32 f_0x4; u8 pad_1[0x1A2]; u16 f_0x1AA; u8 pad_2[0x3D]; u8 f_0x1E9; u8 pad_3[0x4A]; s32 f_0x234; } M2cAutoStruct_ovl25_80162630_arg0;
typedef struct M2cAutoElem_ovl25_80162630_ovl25_D_80163020 { u8 pad_0[0x2]; u8 f_0x2; u8 pad_end[0x4]; } M2cAutoElem_ovl25_80162630_ovl25_D_80163020;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad2;
    s32 f19AB0;
} S_800c76b0_u12;
typedef struct {
    u8 pad00[0x4C];
    s32 f4C;
    s32 f50;
    s32 f54;
    u8 pad58[0x178 - 0x58];
} Part178;
typedef struct {
    u8 f00, f01, f02, f03, f04, f05, f06;
} Entry7;
typedef struct {
    u8 pad00[4];
    union { s32 w; struct { u8 b0, b1, b2, b3; } b; } f04;
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    union { s32 w; struct { u8 b0, b1, b2, b3; } b; } f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0x2C];
    s32 f224;
    s32 f228;
    u8 pad22C[8];
    Part178 *f234;
} Work_u14;
typedef struct {
    s32 f00;
    u8 pad04[0x19A74];
    s16 f19A78;
    u8 pad19A7A[0xC];
    s8 f19A86;
    u8 pad19A87[0x21];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19CA4 - 0x19AB4];
    s32 f19CA4;
    s32 f19CA8;
    u8 pad19CAC[0x24];
    Work_u14 *f19CD0;
} GState_u14;
typedef struct {
    u8 pad[0x19CEF];
    u8 f19CEF;
} S_c76b0;
typedef struct {
    s16 x, y, z, pad;
} SVECTOR;
typedef struct {
    u8 pad[0x38];
    u8 f38;
    u8 pad2[0x13F];
} Elem178;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x5E];
    s16 f66;
    u8 pad68[0x142];
    u16 f1AA;
    u8 pad1AC[0x46];
    s16 f1F2;
    u8 pad1F4[0x40];
    Elem178 *f234;
    u8 pad238[0x37];
    u8 f26F;
} Obj_ovl25_80162c5c;
typedef struct {
    u32 flags;
    u8 pad04[0x174];
} Part_u29;
typedef struct {
    u32 flags;
    u8 pad04[0x230];
    Part_u29 *parts;
} Work_u29;

extern s32 g_player_pos;
extern void (*k_ivy_vine_main_state_tbl[])(Obj_ovl25_80161cf0 *, s32, s32);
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
void ivy_vine_set_segments_visible(Work_u29 *arg0, u8 arg1, u8 arg2);
void ivy_vine_player_grab_update(void *arg0);

void ivy_vine_update(Obj_ovl25_80161cf0 *arg0) {
    extern GlobalC76B0 g_game_state;

    s32 pad[2];

    blk_path_update_enemy_route(arg0, &g_player_pos, 0, 0);
    if (!(g_game_state.f19A60 & 0x20000000)) {
        if (g_game_state.f19A78 != 0 && (arg0->f1AA & 0x10)) {
            g_game_state.f19A78--;
        }
        if (g_ivy_vine_hide_sfx_cooldown != 0 && (arg0->f1AA & 0x10)) {
            g_ivy_vine_hide_sfx_cooldown--;
        }
        k_ivy_vine_main_state_tbl[arg0->f4](arg0, arg0->f1A4, arg0->f218);
        col_resolve_actor_all(arg0);
    }
}

void ivy_vine_init(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GState g_game_state;
    extern u8 k_ivy_vine_segment_part_ids[];

    s32 pad[2];
    Part *part;
    u8 i;

    arg0->f04 = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    arg0->f1E0 = 0;
    arg0->f1E4 = 0;
    arg0->f1E2 = 0;
    g_game_state.f1830C = &ivy_vine_player_grab_update;
    arg0->f1F4 = actor_rand_u8() & 0xF;
    arg0->f1F2 = 0xFA;
    arg0->f2C0 = 0;
    arg0->f1ED = -0x7E;
    arg0->f1EE = -0x7E;
    arg0->f1EF = -0x7E;
    arg0->f2B4 = arg0->f66;
    arg0->f2B8 = arg0->f28;
    arg0->f2BC = arg0->f30;
    if (arg0->f1AA & 1) {
        i = 7;
        part = &arg0->f234[k_ivy_vine_segment_part_ids[7]];
        arg0->f25C = 0;
        arg0->f25D = k_ivy_vine_segment_part_ids[7];
        part->f134 = 0x60;
        part->f136 = 0x60;
        part->f138 = 0x200;
        part->f130 = 0;
        part->f132 = 0;
        part->f13A = 0x138;
        do {
            part = &arg0->f234[k_ivy_vine_segment_part_ids[i - 1]]; part->f00 = 0;
        } while (--i);
        ivy_vine_set_segments_visible(arg0, 1, 0);
    } else {
        i = 7;
        part = &arg0->f234[k_ivy_vine_segment_part_ids[0]];
        arg0->f25C = 0;
        arg0->f25D = k_ivy_vine_segment_part_ids[0];
        part->f134 = 0x60;
        part->f136 = 0x60;
        part->f138 = 0x200;
        part->f130 = 0;
        part->f132 = 0;
        part->f13A = 0x138;
        do {
            part = &arg0->f234[k_ivy_vine_segment_part_ids[i + 6]]; part->f00 = 0;
        } while (--i);
        ivy_vine_set_segments_visible(arg0, 0, 0);
    }
    g_game_state.f19A78 = 0;
    g_ivy_vine_hide_sfx_cooldown = 0;
    arg0->f284 = 1;
    arg0->f136 = 0x320;
    arg0->f138 = 0x320;
    arg0->f13A = 0x1F4;
    arg0->f12C = 0x320;
    arg0->f12E = 0x320;
    arg0->f28A = 0x320;
    arg0->f00 |= 0x0C000000;
    
    arg0->f130 = 0;
    arg0->f134 = 0;
    arg0->f132 = 0;
    arg0->f1E8 = 0;
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
    arg0->f00 |= 0x1404;
    shadow_alloc_slot(arg0->f208, 0, 0x02BC0258, 0, (u8 *)arg0->f234 + 0x4C);
}

void ivy_vine_move(void *arg0) {
    ((s32 (*)()) (&k_ivy_vine_move_type_tbl)[(*(u16 *)((s8 *)(arg0) + (0x1AA))) & 1])();
}

void ivy_vine_move_type_a(void *arg0, s32 arg1, s32 arg2) {
    k_ivy_vine_type_a_think_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_ivy_vine_type_a_exec_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void ivy_vine_move_type_b(Work *arg0, s32 arg1, s32 arg2) {
    ((s32 (*)(Work *)) (&k_ivy_vine_type_b_think_tbl)[arg0->unk5])(arg0);
    ((s32 (*)(Work *, s32, s32)) (&k_ivy_vine_type_b_exec_tbl)[arg0->unk5])(arg0, arg1, arg2);
}

void ivy_vine_hide_think(Work_u5 *arg0) {
    extern s16 actor_calc_turn_step_xz(Work_u5 *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u5 *);
    extern GState_u5 g_game_state;

    u32 dist;
    s16 r1;
    s16 r2;

    dist = arg0->f28C;
    r1 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400);
    r2 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x2F8);
    if (dist < 0x9C4U && r1 == 0 && arg0->f04.b.b2 >= 2) {
        arg0->f04.w = 0x01010000;
        ivy_vine_set_segments_visible(arg0, arg0->f1AB & 1, 1);
        arg0->f28 = arg0->f2B8;
        arg0->f30 = arg0->f2BC;
        arg0->f26F = 0;
        if (arg0->f2C0 == 1) {
            if (g_ivy_vine_hide_sfx_cooldown == 0) {
                sndmgr_queue_actor_sfx(4, arg0);
                g_ivy_vine_hide_sfx_cooldown = 0x3C;
            }
        } else {
            arg0->f2C0 = 1;
        }
    } else if (dist < 0xBB8U && r2 == 0 && arg0->f04.b.b2 == 2) {
        arg0->f04.b.b2 = 3;
        ivy_vine_set_segments_visible(arg0, arg0->f1AB & 1, 1);
        arg0->f26F = 0;
        if (arg0->f2C0 == 1) {
            if (g_ivy_vine_hide_sfx_cooldown == 0) {
                sndmgr_queue_actor_sfx(4, arg0);
                g_ivy_vine_hide_sfx_cooldown = 0x3C;
            }
        } else {
            arg0->f2C0 = 1;
        }
    }
}

void ivy_vine_hide_exec(void *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz();
    extern s32 skelanim_step_euler_keyframe();

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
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
    case 1:
        if (--(*(s16 *)((u8 *)arg0 + 0x1F4)) == -1) {
            *(u8 *)((u8 *)arg0 + 6) = 2;
        }
        break;
    case 2:
        break;
    case 3:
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

void ivy_vine_sway_think(M2cAutoStruct_ovl25_80162438_arg0 *arg0) {
    extern s32 actor_within_xz_dist();
    extern u8 k_ivy_vine_segment_part_ids;

    u8 pad[4];
    if ((actor_within_xz_dist(&g_player_pos, arg0->f_0x234 + (((M2cAutoElem_ovl25_80162438_ovl25_D_80163020 *)&k_ivy_vine_segment_part_ids)[arg0->f_0x1AA & 1].f_0x2 * 0x178) + 0x4C, 0x384) << 0x10) != 0) {
        arg0->f_0x4 = 0x01030000;
    }
}

void ivy_vine_sway_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_rand_u8();
    extern void sndmgr_queue_actor_sfx();
    extern void skelanim_step_euler_keyframe();
    extern GlobalC76B0_u8 g_game_state;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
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
    case 1:
        *(s16 *)((u8 *)arg0 + 0x66) += actor_calc_turn_step_xz(arg0, g_game_state.f_19AA8, g_game_state.f_19AB0, 0x20);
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

void ivy_vine_lunge_think(M2cAutoStruct_ovl25_80162630_arg0 *arg0) {
    extern s16 actor_within_xz_dist();
    extern S_800c76b0 g_game_state;
    extern M2cAutoElem_ovl25_80162630_ovl25_D_80163020 k_ivy_vine_segment_part_ids[];

    s32 pad[2];

    if ((actor_within_xz_dist(&g_player_pos, arg0->f_0x234 + (k_ivy_vine_segment_part_ids[arg0->f_0x1AA & 1].f_0x2 * 0x178) + 0x4C, 0x258) != 0) && ((u8) arg0->f_0x1E9 >= 5U) && (g_game_state.unk19A78 == 0)) {
        if (!(g_game_state.unk19CEF & 0x80)) {
            arg0->f_0x4 = 0x01040000;
            g_game_state.unk19CEF |= 0x80;
            return;
        }
        arg0->f_0x4 = 0x01060000;
    }
}

void ivy_vine_lunge_exec(void *arg0, s32 arg1, s32 arg2) {
    extern s32 skelanim_step_euler_keyframe();
    extern S_800c76b0_u12 g_game_state;

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x03000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
    case 1:
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x30);
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100));
        return;
    case 2:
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

s32 ivy_vine_grab_exec(Work_u14 *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, Work_u14 *);
    extern void skelanim_step_euler_keyframe(Work_u14 *, s32, s32, s32);
    extern GState_u14 g_game_state;
    extern Entry7 k_ivy_vine_segment_part_ids[];

    Part178 *p;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f04.b.b2 = 1;
        arg0->f1E8.w = 0x05000F00;
        p = &arg0->f234[k_ivy_vine_segment_part_ids[arg0->f1AA & 1].f02];
        g_game_state.f19AA8 = p->f4C;
        g_game_state.f19AB0 = p->f54;
        g_game_state.f19CD0 = arg0;
        g_game_state.f19CA4 = arg0->f224;
        g_player_state_word = 0x05000000;
        g_game_state.f19CA8 = arg0->f228;
        pad_rumble_add_small(4, 0);
        {
            GameStatePage18000 *tmp = (GameStatePage18000 *)(((u32)&g_game_state + 0x18000) + (((u32)arg0 << 2) & 1U));
            if (((u32)arg0 << 1) & 1U) {
                tmp->player_pos_x = 0;
            }
        }
        pad_rumble_add_large(4, 0xFA, 0);
        { s32 ret = pad_rumble_add_ramp(0x64, 0x32, 0x96, 0); arg0->f1F6 = 0x96; return ret; }
    case 1:
        if (arg0->f1E8.b.b1 == 0) {
            pad_rumble_add_small(2, 0);
            pad_rumble_add_large(1, 0xB4, 0);
            pad_rumble_add_large(2, 0xFA, 1);
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 5 : 7, arg0);
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        { s32 d = actor_check_struggle_input() * 2 + 1; arg0->f1F6 -= d; }
        if (arg0->f1F6 < 0) {
            arg0->f04.b.b2 = 2;
            g_game_state.f19A86 = 2;
        }
        break;
    case 2:
        g_game_state.f19A78 = 0x78;
        arg0->f04.w = 0x01050000;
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
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x04000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) | 0x80);
        sndmgr_queue_actor_sfx(6, arg0);
        
    case 1:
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
    extern S_c76b0 g_game_state;

    switch (*(u8 *)((u8 *)arg0 + 6)) {
    case 0:
        (*(s32 *)((u8 *)arg0 + 0x1E8)) = 0x05000F00;
        (*(u8 *)((u8 *)arg0 + 6)) = 1;
        break;
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (!(g_game_state.f19CEF & 0x80)) {
            (*(u8 *)((u8 *)arg0 + 6)) = 2;
        }
        break;
    case 2:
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

void ivy_vine_die_retract(Obj_ovl25_80162c5c *arg0) {
    extern s32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern u8 k_ivy_vine_segment_part_ids[][7];

    SVECTOR vec;
    void *ptr = &arg0->f234[k_ivy_vine_segment_part_ids[arg0->f1AA & 1][0]].f38;

    vec.x = 0;
    vec.y = 0;
    vec.z = 0;
    esp_spawn_basic(0x21000, arg0->f66, ptr, &vec);
    arg0->f1F2 = 0xFA;
    arg0->f4 = 0x01050000;
    arg0->f26F |= 0x80;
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

void ivy_vine_set_segments_visible(Work_u29 *arg0, u8 arg1, u8 arg2) {
    extern u8 k_ivy_vine_segment_part_ids[];

    u8 i;
    Part_u29 *p;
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
    extern S_c76b0 g_game_state;

    s32 temp_s0_2;
    u8 temp_v1;
    void *temp_s0;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    temp_s0 = (*(s32 **)((s8 *)(arg0) + (0x250)));
    switch (temp_v1) {
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0xF00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        sndmgr_queue_sfx_3d((((actor_rand_u8() & 1) + 1) << 0x10) | 0x04000001, (unsigned char *)(arg0) + 0x28);
        temp_s0_2 = actor_same_facing_hemi(arg0, temp_s0);
        actor_turn_toward_xz(arg0, (*(s32 *)((s8 *)(temp_s0) + (0x28))), (*(s32 *)((s8 *)(temp_s0) + (0x30))), 0x800);
        if (temp_s0_2 & 0xFF) {
            (*(u16 *)((s8 *)(arg0) + (0x66))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x66))) + 0x800);
        }
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x01000700;
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
    case 3:
        (*(u8 *)((s8 *)(arg0) + (6))) = (u8) ((*(u8 *)((s8 *)(arg0) + (6))) + skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100));
        break;
    case 4:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
        g_game_state.f19CEF &= 0x7F;
        break;
    }
}
