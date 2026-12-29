/* Merged Pure-C TU: ovl23/ovl23_mod_03 (23 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    u32 f00;
    union {
        u32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } st;
    u8 pad08[0x1E0];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } f1E8;
    u8 pad1EC[0x8];
    s16 f1F4;
    u8 pad1F6[0x96];
    u32 f28C;
    u8 pad290[0x28];
    u16 f2B8;
    u8 pad2BA[0xC];
    u8 f2C6;
    u8 pad2C7;
    s16 f2C8;
    s16 f2CA;
    u8 pad2CC[0x4];
    s16 f2D0;
} Work;
typedef struct {
    u8 pad0[0x19A3C];
    u32 f19A3C;
    u8 pad1[0x19A60 - 0x19A40];
    u32 f19A60;
    u8 pad2[0x19AA8 - 0x19A64];
    s32 f19AA8;
    s32 pad3;
    s32 f19AB0;
    u8 pad4[0x19BB6 - 0x19AB4];
    u16 f19BB6;
    u8 pad5[0x19C72 - 0x19BB8];
    s16 f19C72;
} S_c76b0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x181];
    u8 f1E9;
    s8 f1EA;
    u8 pad1EB[9];
    s16 f1F4;
    u8 pad1F6[0xC2];
    u16 f2B8;
    u8 pad2BA[0xE];
    s16 f2C8;
    s16 f2CA;
    u8 pad2CC[4];
    s16 f2D0;
} Work_u2;
typedef struct {
    u8 pad00[0x19AA8];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
    u8 pad19AB4[0x19BB6 - 0x19AB4];
    u16 f19BB6;
} GState;
typedef struct {
    s16 x, y, z, pad;
} SVec;
typedef struct {
    s32 x, y, z;
} Vec32;
typedef struct EnemyWork EnemyWork;
struct EnemyWork {
    u32 f00;
    u32 f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0xCE];
    u16 f136;
    u8 pad138[0xB0];
    s8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x2E];
    u32 f224;
    u32 f228;
    u8 pad22C[0x24];
    EnemyWork *f250;
    u8 pad254[0x64];
    u16 f2B8;
    u8 pad2BA[0xC];
    s8 f2C6;
};
typedef struct {
    u8 pad0[0x18538];
    u8 unk18538;
    u8 pad1[0x1571];
    s16 unk19AAA;
    u8 pad2[6];
    s16 unk19AB2;
} S_800c76b0;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u8;
typedef struct {
    s32 vx, vy, vz;
} VECTOR;
typedef struct {
    u8 pad0[0x19A80];
    u32 f19A80;
    u8 pad19A84[0x24];
    s32 f19AA8;
    s32 f19AAC;
    s32 f19AB0;
} GState_u8;
typedef struct {
    u32 f00;
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad8[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x181];
    s8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    s16 f1F6;
} Work_u8;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    s8 f1E8;
    u8 f1E9;
    u8 pad1EA[0xA];
    s16 f1F4;
    u8 pad1F6[0x7A];
    s16 f270;
    u8 pad272[0x60];
    s8 f2D2;
} Work_u10;
typedef struct {
    u8 pad0[0x26C];
    u16 f26C;
    s8 f26E;
    u8 pad26F[0x49];
    u16 f2B8;
    u8 pad2BA;
    s8 f2BB;
    u8 pad2BC[8];
    s8 f2C4;
    u8 pad2C5[0xB];
    s16 f2D0;
} Work_u11;
typedef struct {
    u8 pad[0x19AA8];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} S_800c76b0_u14;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x264];
        u32 f0264;
        u8 pad268[0x17F4];
        s32 f1A5C;
        s32 f1A60;
        u8 pad1A64[0x1C];
        s32 f1A80;
        u8 pad1A84[0x24];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x32];
        u16 f1AE6;
        u8 pad1AE8[0x1CC];
        u8 *f1CB4;
    } s18000;
    u8 pad_gap[0x8000 - 0x1CB8];
    struct {
        u8 pad0[0x15FC];
        s16 f15FC;
    } s20000;
} GameState;
typedef struct {
    u8 pad[0xE];
    u8 f0E;
    u8 f0F;
} StructE9174;
typedef struct {
    s32 flags;
    u8 pad04[0x174];
} TyrantPartSlot;
typedef struct {
    u32 flags;
    u8 pad04[2];
    u8 sub_state;
    u8 pad07[0x21];
    union {
        s32 l;
        struct {
            u16 hi, lo;
        } u;
    } pos_x;
    s32 pos_y;
    union {
        s32 l;
        struct {
            u16 hi, lo;
        } u;
    } pos_z;
    u8 pad34[0x32];
    s16 rot_y;
    u8 pad68[0x142];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[8];
    s16 timer;
    s16 fire_flag;
    u8 pad1F8[0xE];
    s8 rocket_timer;
    u8 pad207[0x2D];
    TyrantPartSlot *parts;
    u8 pad238[0x37];
    u8 invuln_flags;
    u8 pad270[2];
    s16 phase_step;
    u8 pad274[0x44];
    u16 ai_flags;
    u8 pad2BA[0x12];
    s16 saved_x;
    s16 saved_z;
    u8 pad2D0[2];
    s8 cutscene_flag;
} TyrantRocketWork;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR_u19;
typedef struct {
    u8 pad00[0x38];
    u8 f38;
} Parts;
typedef struct {
    u8 pad00[6];
    u8 f06;
    u8 pad07[0x5F];
    s16 f66;
    u8 pad68[0x180];
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0x3C];
    Parts *f234;
} Work_u19;
typedef struct Work_u20 Work_u20;
struct Work_u20 {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f04;
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    s32 f30;
    u8 pad34[0x32];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[4];
    u32 f1AC;
    u8 pad1B0[0x30];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    s16 f1E6;
    s32 f1E8;
    u8 pad1EC[8];
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x11];
    s32 f218;
    u8 pad21C[8];
    s32 f224;
    s32 f228;
    u8 pad22C[0x24];
    Work_u20 *f250;
    u8 pad254[8];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
};
typedef struct {
    u8 pad0[6];
    u8 f6;
    u8 pad7[0x1D9];
    s16 f1E0;
    s16 f1E2;
    s16 f1E4;
    u8 pad1E6[2];
    s32 f1E8;
    u8 pad1EC[0xA];
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    u8 pad207[0x55];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
} Ovl23Arg;

extern s32 g_super_tyrant_lclaw_prev_x;
extern s32 g_super_tyrant_lclaw_prev_z;
extern s32 g_super_tyrant_rclaw_prev_x;
extern s32 g_super_tyrant_rclaw_prev_z;
extern s32 g_super_tyrant_rclaw_next_x;
extern s32 g_super_tyrant_rclaw_next_z;
extern SVec k_super_tyrant_impale_target_ofs;
extern Vec32 g_super_tyrant_impale_target_pos;
extern SVECTOR_u8 k_super_tyrant_finisher_align_ofs;
extern s32 g_super_tyrant_flinch_bag_a_rem;
extern s32 g_super_tyrant_flinch_bag_a_bits;
extern s32 g_super_tyrant_flinch_bag_b_rem;
extern s32 g_super_tyrant_flinch_bag_b_bits;
extern s32 k_super_tyrant_damage_react_tbl;
extern s32 k_super_tyrant_move_exec_tbl;
extern s32 k_super_tyrant_death_cb;
extern s32 g_player_pos;
extern s32 k_gte_identity_mtx;
extern s32 g_pad_rumble_stop_req;
extern StructE9174 g_screen_fade_ctrl;
extern s16 g_super_tyrant_rocket_saved_pl_x;
extern s16 g_super_tyrant_rocket_saved_pl_z;
extern u16 g_super_tyrant_rocket_saved_pl_rot;
extern s16 g_super_tyrant_rocket_saved_cut_id;
extern s32 k_super_tyrant_pl_grab_tbl;

extern void super_tyrant_damage_player(s32);
extern s32 actor_calc_turn_step_xz(Work_u2 *, s32, s32, s32);
extern void actor_extract_anim_root_delta(Work_u2 *, s32, s32, s32);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern s32 gte_sqrt_u32(s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void super_tyrant_anchor_foot_pos(void *, s32);
extern void super_tyrant_set_part_tint(void *, s32, s32, s32, s32);
extern s32 actor_atan2_xz();
extern s32 actor_turn_toward_yaw();
extern s32 super_tyrant_roll_flinch_bag(s32, void *, void *);
extern void super_tyrant_spawn_hit_blood(Work_u11 *, s32, s32, s32, s32, s32);
extern void super_tyrant_tick_bleed_fx(Work_u11 *);
extern void super_tyrant_tick_spark_fx(Work_u11 *);
extern s32 rom_voice_play();
extern s32 actor_set_defeated_flag();
extern s32 esp_spawn_ext();
extern s32 esp_kill_by_bank_id();
extern s32 esp_kill_by_tag();
extern s32 camutil_switch_camera_cut();
extern s32 super_tyrant_init_gibs();
extern s32 super_tyrant_update_gibs();
extern void super_tyrant_spawn_gib_blood(void *);
extern s32 super_tyrant_place_gibs();
extern s32 super_tyrant_char_part();
extern s32 super_tyrant_position_player_front();
extern s32 actor_check_struggle_input(void);

void super_tyrant_double_slash_exec(Work *arg0) {
    extern void actor_turn_toward_xz(Work *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(Work *, s32, s32, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work *);
    extern s32 super_tyrant_check_claw_hit(Work *, s32, s32, s32, s32, s32);
    extern void super_tyrant_stagger_player(Work *);
    extern void super_tyrant_knockback_player(void *, s32, s32, s32);
    extern S_c76b0 g_game_state;

    s32 hit;

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1E8.b.b1 = 0;
        arg0->st.b.f06++;
    case 1:
        arg0->f2C8 = g_super_tyrant_rclaw_prev_x;
        arg0->f2CA = g_super_tyrant_rclaw_prev_z;
        hit = super_tyrant_check_claw_hit(arg0, 0xA, 0xF, 0x13, 0xAA, g_game_state.f19BB6 * 3);
        g_super_tyrant_rclaw_next_x = arg0->f2C8;
        g_super_tyrant_rclaw_next_z = arg0->f2CA;
        arg0->f2C8 = g_super_tyrant_lclaw_prev_x;
        arg0->f2CA = g_super_tyrant_lclaw_prev_z;
        hit |= super_tyrant_check_claw_hit(arg0, 0x10, 0xF, 0x13, 0xAA, g_game_state.f19BB6 * 3) << 1;

        if (hit != 0) {
            pad_rumble_add_small(5, 0);
            pad_rumble_add_ramp(0x12, 0xC8, 0x28, 1);
            super_tyrant_damage_player(0x19);
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->f2D0 = 0;
            arg0->f2C6 = 0x30;
            if (g_game_state.f19C72 < 0) {
                arg0->f2B8 |= 8;
                g_game_state.f19A3C |= 0x04000100;
                arg0->st.w = 0x01070000;
                g_game_state.f19A60 |= 0x01000000;
                super_tyrant_stagger_player(arg0);
            } else if (hit & 1) {
                super_tyrant_knockback_player(arg0, (s16)g_super_tyrant_rclaw_prev_x, (s16)g_super_tyrant_rclaw_prev_z, 0xA);
            } else {
                super_tyrant_knockback_player(arg0, (s16)g_super_tyrant_lclaw_prev_x, (s16)g_super_tyrant_lclaw_prev_z, 0x10);
            }
        }

        g_super_tyrant_rclaw_prev_x = g_super_tyrant_rclaw_next_x;
        g_super_tyrant_rclaw_prev_z = g_super_tyrant_rclaw_next_z;
        g_super_tyrant_lclaw_prev_x = arg0->f2C8;
        g_super_tyrant_lclaw_prev_z = arg0->f2CA;

        if (g_game_state.f19C72 > 0x50 && (u32)(arg0->f1E8.b.b1 - 0xA) < 3U && arg0->f28C >= 0xB55U) {
            arg0->st.w = 0x01010000;
            break;
        }
        if (arg0->f1E8.b.b1 == 0x1E && arg0->f1F4 == 0) {
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x20);
            arg0->st.w = 0x01010000;
            break;
        }
        arg0->st.b.f06 += em_util_step_anim_move_xz(arg0, 4, 0xF, 0);
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 8);
        break;
    case 2:
        arg0->st.w = 0x01010000;
        break;
    }
}

void super_tyrant_charge_dash_think(void) {

}

void super_tyrant_charge_dash_exec(Work_u2 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(Work_u2 *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(Work_u2 *, s32, s32, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work_u2 *);
    extern s32 super_tyrant_check_claw_hit(Work_u2 *, s32, s32, s32, s32, s32);
    extern void super_tyrant_spawn_world_esp(Work_u2 *, s32, s32, s32, s32, s32, SVECTOR *);
    extern void super_tyrant_knockback_player(void *, s32, s32, s32);
    extern GState g_game_state;

    SVECTOR sv;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1E9 = 0;
        arg0->f2B8 |= 1;
        arg0->f04.b.b2++;
    case 1:
        if (arg0->f1E9 < 0x1B && actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x2BC) != 0) {
            arg0->f1E9 = 0x1B;
            arg0->f1EA = 0;
            arg0->f2B8 &= ~1;
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        }
        if (arg0->f1E9 >= 0x16 && arg0->f1E9 <= 0x19) {
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            super_tyrant_spawn_world_esp(arg0, 1, 6, 0x800, arg0->f66, 9, &sv);
            super_tyrant_spawn_world_esp(arg0, 1, 6, 0x800, arg0->f66, 0xA, &sv);
            super_tyrant_spawn_world_esp(arg0, 1, 6, 0x800, arg0->f66, 0xB, &sv);
        }
        if (em_util_step_anim_move_xz(arg0, 8, 0xF, 0) != 0) {
            arg0->f04.w = 0x01010000;
            arg0->f2B8 &= ~1;
        }
        if (super_tyrant_check_claw_hit(arg0, 0xA, 0x1B, 0x21, 0x190, g_game_state.f19BB6 * 2) != 0) {
            super_tyrant_knockback_player(arg0, arg0->f2C8, arg0->f2CA, 0xA);
            sndmgr_queue_actor_sfx(5, arg0);
            arg0->f2D0 = 0;
            pad_rumble_add_small(4, 0);
            pad_rumble_add_ramp(0x12, 0xDC, 0x28, 1);
            super_tyrant_damage_player(0x1E);
        }
        if (arg0->f1E9 < 0x14) {
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x40);
        } else {
            actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x10);
        }
        break;
    }
}

void super_tyrant_impale_think(void) {

}

void super_tyrant_impale_exec(EnemyWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern void actor_apply_grapple_offset(void *, s32, s32, s32);
    extern void em_util_move_toward_xz(void *, Vec32 *, s32);
    extern s32 em_util_step_anim_primary(void *, s32, s32, s32);
    extern void em_util_step_anim_move_xz(void *, s32, s32, s32);
    extern void pad_rumble_add_small(s32, s32);
    extern void pad_rumble_add_ramp(s32, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern void camutil_rotate_vec_y(s16, SVec *, SVec *);
    extern s32 super_tyrant_check_claw_hit(void *, s32, s32, s32, s32, s32);
    extern void super_tyrant_stagger_player(void *);
    extern EnemyWork g_player_actor;

    SVec sp18 = k_super_tyrant_impale_target_ofs;
    EnemyWork *pl = &g_player_actor;
    s32 dx, dz;

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1F4 = 0;
        camutil_rotate_vec_y(arg0->f66, &sp18, &sp18);
        g_super_tyrant_impale_target_pos.x = arg0->f28 + sp18.x;
        g_super_tyrant_impale_target_pos.z = arg0->f30 + sp18.z;
        *((u8 *)arg0 + 6) += 1;
    case 1:
        if (super_tyrant_check_claw_hit(arg0, 0xA, 6, 0xA, 0xC8, pl->f136) != 0) {
            super_tyrant_stagger_player(arg0);
            pad_rumble_add_small(3, 0);
            pad_rumble_add_ramp(0xC, 0xB4, 0x28, 0);
            sndmgr_queue_actor_sfx(5, arg0);
            if (!(arg0->f2B8 & 8)) {
                super_tyrant_damage_player(0xA);
            }
        }
        if (arg0->f1E9 == 0xF && !(arg0->f2B8 & 8)) {
            arg0->f04 = 0x01010000;
            arg0->f2C6 = 0x1E;
        }
        em_util_step_anim_move_xz(arg0, 9, 3, 0);
        actor_turn_toward_xz(arg0, pl->f28, pl->f30, 0x20);
        if (arg0->f2B8 & 8) {
            em_util_move_toward_xz(&pl->f28, &g_super_tyrant_impale_target_pos, 0xC8);
        }
        dx = arg0->f28 - g_super_tyrant_impale_target_pos.x;
        dz = arg0->f30 - g_super_tyrant_impale_target_pos.z;
        gte_sqrt_u32(dx * dx + dz * dz);
        if (arg0->f1E9 == 0x29 && (arg0->f2B8 & 8)) {
            arg0->f1E9 = 0xA;
            *((u8 *)arg0 + 6) += 1;
        }
        break;
    case 2:
        if (arg0->f1E9 == 0xB) {
            pad_rumble_add_small(6, 2);
            pad_rumble_add_ramp(0x1E, 0xF0, 0x78, 1);
            pad_rumble_add_large(0x32, 0x78, 0x1E);
            pad_rumble_add_ramp(0x14, 0xFF, 0x64, 0x60);
            pad_rumble_add_ramp(0x11, 0xB4, 0x32, 0x74);
            pl->f250 = arg0;
            pl->f66 = arg0->f66 + 0x800;
            pl->f224 = arg0->f224;
            pl->f228 = arg0->f228;
            pl->f04 = 0x05000000;
            actor_sync_grapple_origin(pl, arg1, arg2, 0);
            super_tyrant_set_part_tint(arg0, 8, 0xD0, 0x50, 0x50);
            super_tyrant_set_part_tint(arg0, 9, 0xD0, 0x50, 0x50);
            super_tyrant_set_part_tint(arg0, 0xA, 0xD0, 0x50, 0x50);
            super_tyrant_set_part_tint(arg0, 0xB, 0xD0, 0x50, 0x50);
        }
        arg0->f1E8 = 3;
        if (em_util_step_anim_primary(arg0, 3, 3, 0) != 0) {
            if (arg0->f2B8 & 8) {
                arg0->f04 = 0x01060000;
            } else {
                arg0->f04 = 0x01010000;
            }
        }
        if (arg0->f1E9 >= 0xCU) {
            actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        } else {
            super_tyrant_anchor_foot_pos(arg0, 0);
        }
        break;
    }
}

void super_tyrant_victory_walk_think(void) {

}

void super_tyrant_victory_walk_exec(s32 arg0) {
    extern s32 em_util_step_anim_move_xz();
    extern S_800c76b0 g_game_state;

    s32 var_v0;

    var_v0 = actor_atan2_xz((s32) g_game_state.unk19AAA, (s32) g_game_state.unk19AB2, (s32) (*(s16 *)((s8 *)(arg0) + (0x2A))), (s32) (*(s16 *)((s8 *)(arg0) + (0x32))));
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        if (g_game_state.unk18538 != 0) {
            em_util_step_anim_move_xz(arg0, 1, 3, 0);
        }
        actor_turn_toward_yaw(arg0, (s16) var_v0, 8);
    }
}

void super_tyrant_finisher_align_think(void) {

}

void super_tyrant_finisher_align_exec(Work_u8 *arg0) {
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern s16 em_util_move_toward_xz(void *, VECTOR *, s32);
    extern void em_util_step_anim_primary(Work_u8 *, s32, s32, s32);
    extern void camutil_rotate_vec_y(s16, SVECTOR_u8 *, SVECTOR_u8 *);
    extern GState_u8 g_game_state;
    extern Work_u8 g_player_actor;

    SVECTOR_u8 sv = k_super_tyrant_finisher_align_ofs;
    VECTOR pos;

    camutil_rotate_vec_y(arg0->f66, &sv, &sv);
    pos.vx = arg0->f28 + sv.vx;
    pos.vz = arg0->f30 + sv.vz;
    switch (arg0->state.b.b2) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        arg0->f00 |= 0xA;
        g_game_state.f19A80 |= 0xA;
        arg0->state.b.b2++;
    case 1:
        if (++arg0->f1F4 == 7) {
            arg0->f1F4 = 0;
            arg0->state.b.b2++;
        }
        if (arg0->f1F6 == 0) {
            arg0->f1F6 = em_util_move_toward_xz(&g_player_actor.f28, &pos, 0x190);
        }
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x100);
        actor_turn_toward_xz(&g_player_actor, arg0->f28, arg0->f30, 0x100);
        arg0->f1E9 = 0;
        em_util_step_anim_primary(arg0, 2, 0xF, 0);
        break;
    case 2:
        if (++arg0->f1F4 == 0xF) {
            arg0->state.w = 0x01020000;
        }
        arg0->f1E9 = 0;
        em_util_step_anim_primary(arg0, 2, 0xF, 0);
        break;
    }
}

void super_tyrant_intro_think(void) {

}

void super_tyrant_intro_exec(Work_u10 *arg0) {
    extern void em_util_step_anim_primary(void *, s32, s32, s32);
    extern s32 em_util_step_anim_move_xz(void *, s32, s32, s32);

    switch (*((u8 *)arg0 + 6)) {
    case 0:
        arg0->f1E9 = 0;
        arg0->f1AA |= 0x4000;
        em_util_step_anim_move_xz(arg0, 10, 0, 0);
        arg0->f1F4 = 0;
        *((u8 *)arg0 + 6) += 1;
    case 1:
        if (arg0->f270 == 1) {
            arg0->f1E9 = 1;
            arg0->f2D2 = 1;
            arg0->f1AA &= 0xBFFF;
            *((u8 *)arg0 + 6) += 1;
        }
        return;
    case 2:
        arg0->f1E8 = 10;
        if (arg0->f1E9 < 16) {
            em_util_step_anim_move_xz(arg0, 10, 0, 0);
            return;
        }
        if (arg0->f270 == 2) {
            *((u8 *)arg0 + 6) += 1;
        }
        return;
    case 3:
        arg0->f1E8 = 10;
        *((u8 *)arg0 + 6) += em_util_step_anim_move_xz(arg0, 10, 0, 0);
        break;
    case 4:
        if (++arg0->f1F4 >= 6) {
            *((u8 *)arg0 + 6) += 1;
        }
        break;
    case 5:
        em_util_step_anim_primary(arg0, 10, 3, 1);
        break;
    default:
        return;
    }
    if (arg0->f270 == 3) {
        arg0->f4 = 0x01010000;
    }
}

void super_tyrant_select_damage_react(Work_u11 *arg0) {
    u32 mode = 0;

    arg0->f2D0 = 0;
    arg0->f2C4 = 0;
    switch (arg0->f2BB) {
    case 2:
    case 3:
    case 4:
        super_tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x2000, 3);
        mode = 1;
        break;
    case 7:
        super_tyrant_spawn_hit_blood(arg0, 4, 0, 6, 0x2400, 3);
        super_tyrant_spawn_hit_blood(arg0, 2, 0, 6, 0x2300, 2);
        mode = 2;
        break;
    case 8:
        super_tyrant_spawn_hit_blood(arg0, 4, 0, 6, 0x2600, 3);
        super_tyrant_spawn_hit_blood(arg0, 4, 0, 6, 0x2500, 2);
        mode = 2;
        break;
    case 9:
        super_tyrant_spawn_hit_blood(arg0, 3, 4, 6, 0x1100, 7);
        mode = 2;
        break;
    case 10:
        super_tyrant_spawn_hit_blood(arg0, 5, 4, 6, 0x1100, 7);
        mode = 1;
    case 16:
        arg0->f26E = 0;
        break;
    case 11:
        super_tyrant_spawn_hit_blood(arg0, 3, 4, 9, 0x1100, 7);
        mode = 2;
        break;
    case 12:
        mode = 1;
        break;
    case 5:
    case 6:
    case 13:
        super_tyrant_spawn_hit_blood(arg0, 1, 0, 6, 0x2000, 3);
        break;
    case 14:
        super_tyrant_tick_spark_fx(arg0);
        mode = 2;
        break;
    case 15:
        super_tyrant_tick_bleed_fx(arg0);
        mode = 1;
        break;
    case 18:
        super_tyrant_tick_bleed_fx(arg0);
        break;
    case 1:
    case 17:
    case 19:
        break;
    }

    if (arg0->f2B8 & 1) {
        arg0->f26E = 0;
        return;
    }
    switch (mode) {
    case 0:
        if (super_tyrant_roll_flinch_bag(4, &g_super_tyrant_flinch_bag_a_rem, &g_super_tyrant_flinch_bag_a_bits) == 0) {
            arg0->f26E = 0;
            return;
        }
        if (arg0->f26C & 0x20) {
            arg0->f26E = 2;
        } else {
            arg0->f26E = 1;
        }
        break;
    case 1:
        arg0->f26E = 0;
        break;
    case 2:
        if (super_tyrant_roll_flinch_bag(3, &g_super_tyrant_flinch_bag_b_rem, &g_super_tyrant_flinch_bag_b_bits) == 0) {
            arg0->f26E = 0;
            return;
        }
        if (arg0->f26C & 0x20) {
            arg0->f26E = mode;
        } else {
            arg0->f26E = 1;
        }
        break;
    default:
        arg0->f26E = 0;
        break;
    }
}

s32 super_tyrant_damage(s32 arg0, s32 arg1, s32 arg2) {
    u8 temp_v0;

    temp_v0 = (*(u8 *)((s8 *)(arg0) + (5)));
    if (temp_v0 != 0xFF) {
        (*(u8 *)((s8 *)(arg0) + (0x2BB))) = temp_v0;
        (*(u8 *)((s8 *)(arg0) + (5))) = 0xFFU;
        super_tyrant_select_damage_react(arg0);
    }
    return ((s32 (*)(s32, s32, s32)) (&k_super_tyrant_damage_react_tbl)[(*(u8 *)((s8 *)(arg0) + (0x26E)))])(arg0, arg1, arg2);
}

void super_tyrant_damage_ignore(void *arg0) {
    (*(s32 *)((s8 *)(arg0) + (4))) = (s32) (*(s32 *)((s8 *)(arg0) + (0x298)));
    if ((*(u8 *)((s8 *)(arg0) + (4))) == 1) {
        ((s32 (*)()) (&k_super_tyrant_move_exec_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
        return;
    }
    (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
}

void super_tyrant_damage_flinch_light(void *arg0) {
    extern s32 actor_turn_toward_xz();
    extern s32 actor_rand_u8();
    extern s32 em_util_step_anim_move_xz();
    extern S_800c76b0_u14 g_game_state;

    switch (*(u8 *)((u8 *)arg0 + 7)) {
    case 0:
        *(u8 *)((u8 *)arg0 + 7) = 1;
        *(s16 *)((u8 *)arg0 + 0x1F4) = actor_rand_u8() & 1;
    case 1:
        *(u8 *)((u8 *)arg0 + 7) += em_util_step_anim_move_xz(arg0, *(s16 *)((u8 *)arg0 + 0x1F4) + 6, 3, 0);
        actor_turn_toward_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 8);
        break;
    case 2:
        *(s32 *)((u8 *)arg0 + 4) = 0x01010000;
        break;
    }
}

void super_tyrant_damage_flinch_heavy(void *arg0) {
    extern s32 em_util_step_anim_move_xz();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (7)));
    switch (temp_v1) {                              
    case 0:
        (*(u8 *)((s8 *)(arg0) + (7))) = (u8) ((*(u8 *)((s8 *)(arg0) + (7))) + em_util_step_anim_move_xz(arg0, 5, 0xF, 0));
        return;
    case 1:
        (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
        return;
    }
}

void super_tyrant_die(void) {
    ((s32 (*)()) k_super_tyrant_death_cb)();
}

void super_tyrant_die_rocket_cutscene(TyrantRocketWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();
    extern s32 pad_rumble_add_small();
    extern s32 pad_rumble_add_ramp();
    extern s32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern GameState g_game_state;

    SVECTOR sp10;
    u8 *pl = g_game_state.s18000.f1CB4;
    TyrantPartSlot *parts = arg0->parts;

    switch (arg0->sub_state) {
    case 0: {
        u16 ox = arg0->pos_x.u.lo;
        u16 oz = arg0->pos_z.u.lo;
        u16 px, pz, pr;
        arg0->pos_x.l = -0x38D3;
        arg0->pos_z.l = -0x392C;
        arg0->rot_y = 0x598;
        arg0->fire_flag = 0;
        arg0->rocket_timer = 0;
        arg0->flags |= 0xA;
        arg0->anim_state = 0x050A0000;
        arg0->saved_x = ox;
        arg0->saved_z = oz;
        arg0->invuln_flags |= 0x80;
        arg0->ai_flags |= 4;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        g_pad_rumble_stop_req = 1;
        px = (u16)g_game_state.s18000.f1AA8;
        pz = (u16)g_game_state.s18000.f1AB0;
        g_game_state.s18000.f1AA8 = -0x4A51;
        g_game_state.s18000.f1AAC = 0xC8;
        g_game_state.s18000.f1AB0 = -0x517D;
        pr = g_game_state.s18000.f1AE6;
        g_game_state.s18000.f1AE6 = 0x1151;
        g_game_state.s18000.f1A60 |= 0x80000000U;
        g_game_state.s18000.f1A60 |= 0x01000000U;
        g_game_state.s18000.f1A5C |= 0x10;
        g_super_tyrant_rocket_saved_pl_x = px;
        g_super_tyrant_rocket_saved_pl_z = pz;
        g_super_tyrant_rocket_saved_pl_rot = pr;
        g_super_tyrant_rocket_saved_cut_id = g_game_state.s20000.f15FC;
        g_game_state.s18000.f1A5C |= 0x100;
        camutil_switch_camera_cut(0xB);
        g_screen_fade_ctrl.f0F = 1;
        arg0->phase_step = 1;
        arg0->timer = 0;
        arg0->sub_state += 1;
    }
    case 1:
        if (arg0->fire_flag != 0) {
            g_game_state.s18000.f0264 |= 0x100;
        } else {
            g_game_state.s18000.f0264 |= 0x140;
            arg0->rocket_timer = 1;
        }
        if (arg0->rocket_timer == 8) {
            esp_kill_by_bank_id(2, 0xD, 0);
        }
        if (arg0->rocket_timer > 0) {
            arg0->rocket_timer += 1;
        }
        if (arg0->phase_step == 2) {
            arg0->fire_flag = 1;
            g_game_state.s18000.f1A60 &= ~0x80000000U;
        }
        if (arg0->phase_step != 3) {
            break;
        }
        g_game_state.s18000.f1A60 |= 0x80000000U;
        camutil_switch_camera_cut(8);
        g_screen_fade_ctrl.f0F = 1;
        g_game_state.s18000.f1A80 |= 0x80400;
        super_tyrant_position_player_front(arg0, 0x2710);
        arg0->timer = 0;
        arg0->sub_state += 1;
    case 2:
        sp10.vx = 0x258;
        sp10.vz = 0x190;
        sp10.vy = 0;
        if (arg0->timer == 1) {
            esp_spawn_ext(0x020D1000, 0x80, pl + 0x1060, &sp10);
            sndmgr_queue_sfx_3d(0x01000001, &g_player_pos);
        }
        if (arg0->timer == 0xF) {
            g_game_state.s18000.f1A60 |= 0x10000000;
        }
        arg0->timer += 1;
        if (arg0->timer == 0x28) {
            arg0->sub_state += 1;
        }
        break;
    case 3:
        g_game_state.s18000.f1A60 &= ~0x10000000;
        esp_kill_by_bank_id(3, 0xA, 0);
        esp_kill_by_tag(0x80);
        camutil_switch_camera_cut(9);
        g_screen_fade_ctrl.f0F = 1;
        super_tyrant_position_player_front(arg0, 0x1388);
        arg0->timer = 0;
        arg0->sub_state += 1;
    case 4:
        sp10.vx = 0x258;
        sp10.vz = 0x190;
        sp10.vy = 0;
        if (arg0->timer == 1) {
            esp_spawn_ext(0x020D1000, 0x81, pl + 0x1060, &sp10);
            sndmgr_queue_sfx_3d(0x01000001, &g_player_pos);
        }
        if (arg0->timer == 7) {
            g_game_state.s18000.f1A60 |= 0x10000000;
        }
        arg0->timer += 1;
        if (arg0->timer == 0x20) {
            arg0->sub_state += 1;
        }
        break;
    case 5:
        g_game_state.s18000.f1A60 &= ~0x10000000;
        esp_kill_by_bank_id(3, 0xA, 0);
        esp_kill_by_tag(0x81);
        camutil_switch_camera_cut(0xA);
        g_screen_fade_ctrl.f0F = 1;
        super_tyrant_position_player_front(arg0, 0xBB8);
        arg0->timer = 0;
        arg0->sub_state += 1;
    case 6:
        sp10.vx = 0x258;
        sp10.vz = 0x190;
        sp10.vy = 0;
        if (arg0->timer == 1) {
            esp_spawn_ext(0x270A1000, 0x82, pl + 0x1060, &sp10);
            sndmgr_queue_sfx_3d(0x01000001, &g_player_pos);
        }
        arg0->timer += 1;
        if (arg0->timer == 0xA) {
            arg0->sub_state += 1;
            esp_kill_by_tag(0x82);
            pad_rumble_add_small(6, 3);
            pad_rumble_add_ramp(0x3C, 0xFA, 0, 0);
        }
        break;
    case 7:
        esp_kill_by_tag(0x82);
        g_screen_fade_ctrl.f0E = 5;
        g_game_state.s18000.f1A5C |= 4;
        arg0->flags |= 0x400;
        sp10.vx = arg0->pos_x.u.lo;
        sp10.vy = -0x708;
        sp10.vz = arg0->pos_z.u.lo;
        esp_spawn_basic(0x031F5000, 0, &k_gte_identity_mtx, &sp10);
        sndmgr_queue_sfx_3d(0x010A0001, &arg0->pos_x);
        sndmgr_queue_sfx_3d(0x020F0001, &arg0->pos_x);
        esp_kill_by_tag(0x90);
        esp_kill_by_tag(0x91);
        esp_kill_by_tag(0x92);
        esp_kill_by_tag(0x93);
        esp_kill_by_tag(0x94);
        esp_kill_by_tag(0x95);
        esp_kill_by_tag(0x96);
        esp_kill_by_tag(0x97);
        esp_kill_by_tag(0x98);
        esp_kill_by_tag(0x99);
        esp_kill_by_tag(0x9A);
        esp_kill_by_tag(0x9B);
        esp_kill_by_tag(0x9C);
        esp_kill_by_tag(0x9D);
        esp_kill_by_tag(0x9E);
        rom_voice_play(0, 3);
        g_game_state.s18000.f1A5C |= 0x20;
        super_tyrant_init_gibs(arg0);
        super_tyrant_char_part(arg0, 0);
        super_tyrant_char_part(arg0, 3);
        super_tyrant_char_part(arg0, 5);
        super_tyrant_char_part(arg0, 7);
        super_tyrant_char_part(arg0, 0xD);
        super_tyrant_char_part(arg0, 0x14);
        arg0->timer = 0;
        arg0->attr_flags |= 0x4000;
        arg0->sub_state += 1;
    case 8:
        super_tyrant_update_gibs(arg0);
        if (arg0->timer++ < 0xE) {
            sp10.vx = arg0->pos_x.u.lo + ((s8)actor_rand_u8() * 0x14);
            sp10.vy = ((s8)actor_rand_u8() * 0x14) - 0x9C4;
            sp10.vz = arg0->pos_z.u.lo + ((s8)actor_rand_u8() * 0x14);
            esp_spawn_basic(0x031F5000, 0, &k_gte_identity_mtx, &sp10);
        }
        if (arg0->timer == 0x10) {
            g_game_state.s18000.f1A5C &= ~4;
            parts[0].flags = 0;
            parts[3].flags = 0;
            parts[5].flags = 0;
            parts[7].flags = 0;
            parts[13].flags = 0;
            parts[20].flags = 0;
            super_tyrant_spawn_gib_blood(arg0);
        }
        if (!(g_game_state.s18000.f1A5C & 0x20)) {
            actor_set_defeated_flag(arg0);
            g_game_state.s18000.f1AAC = 0;
            g_game_state.s18000.f1AA8 = g_super_tyrant_rocket_saved_pl_x;
            g_game_state.s18000.f1AB0 = g_super_tyrant_rocket_saved_pl_z;
            g_game_state.s18000.f1AE6 = g_super_tyrant_rocket_saved_pl_rot;
            arg0->cutscene_flag = 0;
            arg0->sub_state += 1;
        }
        break;
    case 9:
        if (arg0->phase_step == 4) {
            s32 r;
            g_screen_fade_ctrl.f0E = 2;
            super_tyrant_place_gibs(arg0, arg0->saved_x, arg0->saved_z);
            r = g_super_tyrant_rocket_saved_cut_id;
            arg0->pos_x.l = arg0->saved_x;
            arg0->pos_z.l = arg0->saved_z;
            camutil_switch_camera_cut(r);
            g_screen_fade_ctrl.f0F = 1;
            g_game_state.s18000.f1A60 &= ~0x80000000U;
            g_game_state.s18000.f1A60 &= ~0x01000000U;
            g_game_state.s18000.f1A80 &= ~0x80400;
            arg0->sub_state += 1;
        }
        break;
    }
}

void super_tyrant_player_grab_update(void *arg0) {
    ((s32 (*)()) (&k_super_tyrant_pl_grab_tbl)[(*(u8 *)((s8 *)(arg0) + (5)))])();
}

void super_tyrant_player_impaled(Work_u19 *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_grapple_offset(Work_u19 *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR_u19 *);
    extern void skelanim_step_euler_keyframe(Work_u19 *, s32, s32, s32);

    Parts *parts = arg0->f234;
    SVECTOR_u19 sv;

    sv.vy = -300;
    sv.vz = 0;
    switch (arg0->f06) {
    case 0:
        arg0->f1F4 = 0;
        arg0->f1F6 = 0;
        sv.vx = 250;
        esp_spawn_basic(0x62300, 0, &parts->f38, &sv);
        esp_spawn_basic(0x62300, 0, &parts->f38, &sv);
        sv.vx = 250;
        esp_spawn_basic(0x62300, 0x800, &parts->f38, &sv);
        esp_spawn_basic(0x62300, 0x800, &parts->f38, &sv);
        arg0->f06++;
    case 1:
        arg0->f1E8 = 0;
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        arg0->f66 += 0x800;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->f66 -= 0x800;
        arg0->f06++;
        break;
    case 2:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x1000);
        if (((u8 *)&arg0->f1E8)[1] == 0x6C) {
            arg0->f06++;
        }
        if (++arg0->f1F6 == 2) {
            if (arg0->f1F4 != 0) {
                sv.vx = 250;
            } else {
                sv.vx = -250;
            }
            arg0->f1F6 = 0;
            arg0->f1F4 ^= 1;
        }
        if (((u8 *)&arg0->f1E8)[1] < 0x50) {
            esp_spawn_basic(0x32000, 0, &parts->f38, &sv);
            esp_spawn_basic(0x62000, 0, &parts->f38, &sv);
        }
        arg0->f66 += 0x800;
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->f66 -= 0x800;
        break;
    }
}

void super_tyrant_player_knockback_front(Work_u20 *arg0) {
    extern void actor_turn_toward_xz(Work_u20 *, s32, s32, s32);
    extern void sndmgr_queue_sfx_3d(s32, void *);
    extern s32 skelanim_step_euler_keyframe(Work_u20 *, s32, s32, s32);
    extern void super_tyrant_spawn_world_esp(Work_u20 *, s32, s32, s32, s32, s32, SVECTOR *);
    extern void super_tyrant_apply_knockback_vel(Work_u20 *, s16);

    SVECTOR sv;
    Work_u20 *tgt = arg0->f250;
    s16 rot = tgt->f66;

    switch (arg0->f04.b.b2) {
    case 0:
        arg0->f1E8 = 0x03000300;
        sndmgr_queue_sfx_3d(0x04010001, &arg0->f28);
        arg0->f04.b.b2 = 1;
        arg0->f1F4 = 5;
        arg0->f1E0 = 0x2BC;
        arg0->f26F |= 0x80;
        arg0->f206 = 1;
        arg0->f1F6 = 0;
        arg0->f1E4 = 0;
        arg0->f25C |= 0x12;
    case 1:
        super_tyrant_apply_knockback_vel(arg0, rot);
        if (arg0->f1F6 == 0) {
            arg0->f1F6 = skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400);
            if (arg0->f1F6 == 0) {
                arg0->f1F6 = skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400);
            }
        }
        if (--arg0->f1F4 == 0) {
            arg0->f04.b.b2++;
        }
        arg0->f1E0 -= 0x64;
        if (arg0->f1AC & 1) {
            arg0->f04.b.b2 = 5;
            arg0->f206 = 0;
        }
        break;
    case 2:
        arg0->f1E8 = 0x04000300;
        arg0->f1F4 = 0;
        arg0->f206 = 0;
        sndmgr_queue_sfx_3d(0x022A0001, &arg0->f28);
        arg0->f04.b.b2 = 3;
    case 3:
        super_tyrant_apply_knockback_vel(arg0, rot);
        {
            s32 r = skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400);
            r += skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400);
            arg0->f04.b.b2 += r;
        }
        sv.vz = 0;
        sv.vx = 0;
        sv.vy = 0x64;
        if ((u16)(arg0->f1F4++ - 5) < 8U) {
            super_tyrant_spawn_world_esp(arg0, 4, 0x55, 0x448, 0, 4, &sv);
            super_tyrant_spawn_world_esp(arg0, 4, 0x55, 0x448, 0, 7, &sv);
        }
        arg0->f1E0 -= 0xA;
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 4:
        arg0->f04.w = 0x01000000;
        arg0->f26F = 0;
        arg0->f25C &= ~0x12;
        break;
    case 5:
        arg0->f1E8 = 0x01000300;
        arg0->f04.b.b2++;
        sndmgr_queue_sfx_3d(0x04020001, &arg0->f28);
        sndmgr_queue_sfx_3d(0x02290001, &arg0->f28);
    case 6:
        {
            s32 r = skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400);
            r += skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400);
            if (r != 0) {
                arg0->f04.b.b2++;
            }
        }
        break;
    case 7:
        arg0->f1E8 = 0x05000300;
        arg0->f1F4 = 0;
        arg0->f04.b.b2++;
    case 8:
        skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x10400);
        {
            s32 d = actor_check_struggle_input() * 5 + 1;
            arg0->f1F4 -= d;
        }
        if (arg0->f1F4 < 0) {
            arg0->f04.b.b2 = 9;
        }
        break;
    case 9:
        arg0->f1E8 = 0x02000300;
        arg0->f26F = 0;
        arg0->f04.b.b2++;
    case 10:
        if (skelanim_step_euler_keyframe(arg0, arg0->f224, arg0->f228, 0x400) != 0) {
            arg0->f04.b.b2 = 0xB;
            arg0->f1E8 = 0x06000300;
        }
        break;
    case 11:
        if (skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0 ||
            skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x10400) != 0) {
            arg0->f04.b.b2 = 4;
        }
        break;
    }
    if (arg0->f206 != 0) {
        actor_turn_toward_xz(arg0, tgt->f28, tgt->f30, 0x20);
    }
}

void super_tyrant_player_knockback_back(Ovl23Arg *arg0) {
    extern f32 sndmgr_queue_sfx_3d();
    extern s32 skelanim_step_euler_keyframe();
    extern s32 super_tyrant_apply_knockback_vel();

    s32 r;
    u16 temp_s2;

    temp_s2 = *(u16 *)((u8 *)(*(void **)((u8 *)arg0 + 0x250)) + 0x66);
    switch (arg0->f6) {
    case 0:
        sndmgr_queue_sfx_3d(0x04020001, (u8 *)arg0 + 0x28);
        arg0->f1E8 = 0x06000300;
        arg0->f6 = 1;
        arg0->f1F6 = 0xA;
        arg0->f1E0 = 0x12C;
        arg0->f1E4 = 0;
        arg0->f26F |= 0x80;
        arg0->f25C |= 0x12;
        arg0->f206 = 1;
    case 1:
        super_tyrant_apply_knockback_vel(arg0, (s16)temp_s2);
        arg0->f6 += skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        if (--arg0->f1F6 > 0) {
            arg0->f1E0 -= 0xF;
        } else {
            arg0->f1E0 -= 0x19;
        }
        if (arg0->f1E0 < 0) {
            arg0->f1E0 = 0;
        }
        break;
    case 2:
        arg0->f1E8 = 0x02000300;
        arg0->f206 = 0;
        arg0->f26F = 0;
        arg0->f6 += 1;
    case 3:
        r = skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        r += skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x224), *(s32 *)((u8 *)arg0 + 0x228), 0x400);
        if (r != 0) {
            arg0->f1E8 = 0x06000300;
            arg0->f6 += 1;
        }
        break;
    case 4:
        if (skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x1A4), *(s32 *)((u8 *)arg0 + 0x218), 0x10400) != 0 ||
            skelanim_step_euler_keyframe(arg0, *(s32 *)((u8 *)arg0 + 0x1A4), *(s32 *)((u8 *)arg0 + 0x218), 0x10400) != 0) {
            *(s32 *)((u8 *)arg0 + 4) = 0x01000000;
            arg0->f26F = 0;
            arg0->f25C &= 0xED;
        }
        break;
    }
    if (arg0->f206 != 0) {
        actor_turn_toward_yaw(arg0, (s16)temp_s2, 0x20);
    }
}

void super_tyrant_end_stub(void) {

}
