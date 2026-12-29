/* Merged Pure-C TU: ovl11/ovl11_mod_01 (27 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0A;
} PosBox;
typedef struct {
    u8 pad00[0x50];
    s32 f50;
} Part;
typedef struct Work Work;
struct Work {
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
    u8 pad08[0x20];
    PosBox f28;
    s32 pad_chk;
};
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
    u8 pad08[0x20];
    s32 f28;
    s32 f2C;
    u8 pad30[0x36];
    s16 f66;
    u8 pad68[0x140];
    s16 f1A8;
    u16 f1AA;
    u8 pad1AC[0x34];
    s16 f1E0;
    u8 pad1E2[0x7];
    u8 f1E9;
    u8 pad1EA[0x2A];
    u32 *f214;
    u8 pad218[0x4];
    s32 f21C;
    s32 f220;
    u8 pad224[0x10];
    Part *f234;
    u8 pad238[0x18];
    void *f250;
    u8 pad254[0x8];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x20];
    u32 f290;
    u8 pad294[0x22];
    u16 f2B6;
    u8 pad2B8[0xC];
    u32 f2C4;
    u8 pad2C8[0x4];
    u8 f2CC;
    u8 pad2CD[0x4];
    u8 f2D1;
    u16 f2D2;
    u8 pad2D4;
    u8 f2D5;
    u8 pad2D6[0x4];
    u8 f2DA;
} Enemy;
typedef struct {
    u8 pad0[0x19A5C];
    u32 f19A5C;
    u32 f19A60;
    u8 pad1[0x19A78 - 0x19A64];
    u16 f19A78;
    u8 pad2[0x19AAC - 0x19A7A];
    s32 f19AAC;
    u8 pad3[0x19C2A - 0x19AB0];
    u16 f19C2A;
    u8 pad4[0x19C70 - 0x19C2C];
    u16 f19C70;
    s16 f19C72;
    u8 pad5[0x19D3C - 0x19C74];
    u8 *f19D3C;
} S_c76b0;
typedef struct {
    u8 b[8];
} Arr8;
typedef struct {
    u32 f00;
    u32 f04;
    u8 pad08[0x44];
    s32 f4C;
    u8 pad50[0xE0];
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x3C];
} Part11;
typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 pad09[0x123];
    s16 f12C;
    s16 f12E;
    s16 f130;
    s16 f132;
    s16 f134;
    s16 f136;
    s16 f138;
    s16 f13A;
    u8 pad13C[0x64];
    u8 f1A0;
    u8 f1A1;
    u8 pad1A2[8];
    u16 f1AA;
    u8 pad1AC[0x3C];
    u32 f1E8;
    u8 pad1EC;
    s8 f1ED;
    s8 f1EE;
    s8 f1EF;
    u8 pad1F0[2];
    s16 f1F2;
    u8 pad1F4[0x14];
    void *f208;
    u8 pad20C[0x20];
    s32 f22C;
    s32 f230;
    Part11 *f234;
    u8 pad238[0x24];
    s8 f25C;
    s8 f25D;
    u8 pad25E[6];
    s16 f264;
    u8 pad266[2];
    s16 f268;
    u8 pad26A;
    u8 f26B;
    s16 f26C;
    u8 pad26E;
    u8 f26F;
    u8 pad270[0xA];
    s16 f27A;
    u8 pad27C[8];
    s32 f284;
    u8 pad288[2];
    s16 f28A;
    u8 pad28C[0x28];
    u8 f2B4;
    s8 f2B5;
    u16 f2B6;
    u8 pad2B8[6];
    s8 f2BE;
    s8 f2BF;
    u8 pad2C0[0xC];
    s8 f2CC;
    s8 f2CD;
    u8 pad2CE[4];
    s16 f2D2;
    u8 pad2D4;
    s8 f2D5;
    s8 f2D6;
    s8 f2D7;
    s8 f2D8;
} Work11;
typedef struct {
    u8 pad0[0x18298];
    void *f18298[0x40];
    void *f18398[0x40];
    u8 pad18498[0x15A4];
    u32 f19A3C;
    u8 pad19A40[0x36];
    u8 f19A76;
} GameState;
typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[0x1E8];
    u16 f1F0;
    u8 pad1F2[0x9A];
    u32 f28C;
} Work_u5;
typedef struct {
    u8 pad00[0x19A7A];
    u16 f19A7A;
    u8 pad19A7C[0x2C];
    s32 f19AA8;
    s32 pad19AAC;
    s32 f19AB0;
} GState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A7A];
        u16 f1A7A;
        u8 pad1A7C[0xC];
        u8 f1A88;
        u8 pad1A89[0x1F];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x16E];
        u8 f1C22;
        u8 pad1C23[0x4F];
        s16 f1C72;
        u8 pad1C74[0x7B];
        u8 f1CEF;
    } s18000;
} GameState_u8;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u32 f1AC;
    u8 pad1B0[0xC0];
    s16 f270;
    u8 pad272[0x1A];
    u32 f28C;
    u32 f290;
    s16 f294;
    u8 pad296[0x20];
    u16 f2B6;
    u8 pad2B8[0x22];
    u8 f2DA;
} Work11_u8;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A7A];
        u16 f1A7A;
        u8 pad1A7C[0x2C];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x23B];
        u8 f1CEF;
    } s18000;
} GameState_u9;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 f04;
            u8 f05;
            u8 f06;
            u8 f07;
        } b;
    } state;
    u8 pad08[0x5E];
    s16 f66;
    u8 pad68[0x13C];
    s32 f1A4;
    u8 pad1A8[2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } f1E8;
    u8 pad1EC[6];
    s16 f1F2;
    s16 f1F4;
    s16 f1F6;
    u8 pad1F8[0xE];
    s8 f206;
    s8 f207;
    u8 pad208[0x10];
    s32 f218;
    u8 pad21C[0x44];
    s16 f260;
    s16 f262;
    u8 pad264[0xA];
    s8 f26E;
    u8 f26F;
    u8 pad270[0x1C];
    u32 f28C;
    u8 pad290[0x24];
    u8 f2B4;
    u8 pad2B5[1];
    u16 f2B6;
    u8 pad2B8[0x1A];
    u16 f2D2;
    u8 pad2D4[1];
    u8 f2D5;
} Work_u9;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A7A];
        u16 f1A7A;
        u8 pad1A7C[0xC];
        u8 f1A88;
        u8 pad1A89[0x1F];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x16E];
        u8 f1C22;
        u8 pad1C23[0x4F];
        s16 f1C72;
        u8 pad1C74[0x7B];
        u8 f1CEF;
    } s18000;
} GameState_u10;
typedef struct {
    u8 pad0[4];
    s32 f04;
    u8 pad08[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
    u8 pad1A3[7];
    u16 f1AA;
    u32 f1AC;
    u8 pad1B0[0xC0];
    s16 f270;
    u8 pad272[0x1A];
    u32 f28C;
    u32 f290;
    s16 f294;
    u8 pad296[0x20];
    u16 f2B6;
    u8 pad2B8[0x22];
    u8 f2DA;
} Work11_u10;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x23B];
    u8 f19CEF;
} GlobalC76B0;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0x28];
    s32 gib_params;
    u8 pad64[0xCC];
    u16 gib_rot_y;
    s16 gib_vel_x;
    s16 gib_vel_y;
    s16 gib_vel_z;
    s16 gib_rot_x;
    u8 pad13A[2];
    s16 gib_rot_z;
    u8 pad13E[0x3A];
} ZombiePartSlot;
typedef struct ZombieActionWork ZombieActionWork;
struct ZombieActionWork {
    u32 flags;
    union {
        s32 w;
        u32 u;
        struct {
            u8 main, ai, sub, step;
        } b;
    } state;
    u8 actor_id;
    u8 pad09[4];
    u8 col_slot;
    u8 pad0E[0x58];
    union {
        s16 s;
        u16 u;
    } rot_y;
    u8 pad68[0xC4];
    u16 col_rad_x;
    u16 col_rad_z;
    u8 pad130[4];
    s16 col_ofs_y;
    u16 col_w;
    u16 col_d;
    u16 col_h;
    u8 pad13C[0x68];
    s32 anim_ptr_a;
    u8 pad1A8[2];
    u16 attr_flags;
    u32 move_flags;
    u8 pad1B0[0x30];
    s16 vel_x;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 id, frame, b2, b3;
        } b;
    } anim_state;
    u8 pad1EC[6];
    s16 hp;
    s16 timer_a;
    s16 timer_b;
    u8 pad1F8[0xE];
    s8 sway_timer;
    s8 knock_dir;
    u8 pad208[0x10];
    s32 anim_ptr_b;
    u8 pad21C[8];
    void *grapple_anim_a;
    void *grapple_anim_b;
    u8 pad22C[8];
    ZombiePartSlot *parts;
    u8 pad238[0x28];
    s16 target_x;
    s16 target_z;
    u8 pad264[0xA];
    s8 dmg_zone;
    u8 invuln_timer;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x24];
    u8 walk_anim_base;
    u8 pad2B5;
    u16 ai_flags;
    u8 pad2B8[6];
    s8 fall_sub_a;
    s8 fall_sub_b;
    u8 pad2C0[0x10];
    u8 stand_side;
    u8 pad2D1;
    u16 tick_counter;
    u8 pad2D4;
    u8 voice_cooldown;
    u8 pad2D6[2];
    s8 dismember_flag;
    u8 dismember_side;
};
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A3C];
        u32 f1A3C;
        u8 pad1A40[0x1A80 - 0x1A40];
        u32 f1A80;
        u8 pad1A84;
        u8 f1A85;
        u8 f1A86;
        u8 pad1A87;
        u8 f1A88;
        u8 pad1A89[0x1AA8 - 0x1A89];
        s32 f1AA8;
        s32 f1AAC;
        s32 f1AB0;
        u8 pad1AB4[0x1C86 - 0x1AB4];
        u8 f1C86;
        u8 pad1C87[0x1CA4 - 0x1C87];
        void *f1CA4;
        void *f1CA8;
        u8 pad1CAC[0x1CD0 - 0x1CAC];
        void *f1CD0;
        u8 pad1CD4[0x1CEF - 0x1CD4];
        u8 f1CEF;
        u8 pad1CF0[0x1D38 - 0x1CF0];
        ZombieActionWork *f1D38[32];
        u8 pad1DB8[0x8000 - 0x1DB8];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 f1962;
    } s20000;
} GameState_u13;
typedef struct {
    u32 f00;
    u32 f04;
} StructE1130;
typedef struct { u8 v[4][2]; } Tbl8;
typedef struct {
    u8 pad0[4];
    s32 f4;
    u8 pad8[0x20];
    s32 f28;
    u8 pad2C[0x3A];
    u16 f66;
    u8 pad68[0x13A];
    u8 f1A2;
    u8 pad1A3[0xE9];
    u32 f28C;
    u8 pad290[0x26];
    u16 f2B6;
} Work_u14;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    u8 pad19AAC[4];
    s32 f19AB0;
    u8 pad19AB4[0x16E];
    u8 f19C22;
    u8 pad19C23[0xCC];
    u8 f19CEF;
} GlobalC76B0_u14;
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
    u8 pad08[0x1A2];
    u16 f1AA;
    u8 pad1AC[0x3C];
    u32 f1E8;
    u8 pad1EC[0x70];
    u8 f25C;
    u8 pad25D[0x12];
    u8 f26F;
    u8 pad270[0x46];
    u16 f2B6;
    u8 pad2B8[0x1D];
    u8 f2D5;
} Work_u21;
typedef struct {
    u8 pad0[0x19AA8];
    s32 f19AA8;
    s32 pad1;
    s32 f19AB0;
    u8 pad2[0x19C22 - 0x19AB4];
    u8 f19C22;
    u8 pad3[0x19CEF - 0x19C23];
    u8 f19CEF;
} S_c76b0_u24;

extern void (*k_zombie_main_state_tbl[])(Enemy *, s32, s32);
extern Arr8 k_zombie_init_gait_tbl;
extern u16 k_zombie_hp_normal_tbl[];
extern u16 k_zombie_hp_easy_tbl[];
extern s32 k_zombie_ai_mode_tbl;
extern void (*k_zombie_stand_think_tbl[])(void *);
extern void (*k_zombie_stand_action_tbl[])(void *, s32, s32);
extern void (*k_zombie_crawl_think_tbl[])(void *);
extern void (*k_zombie_crawl_action_tbl[])(void *, s32, s32);
extern u16 k_zombie_walk_sway_tbl[];
extern u32 g_player_state_word;
extern const Tbl8 k_zombie_grab_anim_tbl;
extern const Tbl8 k_zombie_grab_bite_anim_tbl;

extern void actor_trigger_anim_sfx(Enemy *);
extern void ik_update_head_yaw_only(Enemy *, s32);
extern void col_resolve_actor_all(Enemy *);
extern void col_check_actor_bg(Enemy *, s32);
extern void blk_path_update_enemy_route(Enemy *, PosBox *, s32, s32);
extern u32 blk_path_find_zone_at_pos(s32, s32);
extern void zombie_update_crawl_blood(Enemy *, s32, s32);
extern void zombie_update_severed_head(Enemy *);
extern void zombie_spawn_water_splash(Enemy *);
extern void zombie_update_severed_arm(Enemy *);
extern void shadow_alloc_slot(void **, s32, s32, s32, void *);
extern void shadow_post_render_noop(void *, s32, s32, s32);
extern void t64rq_bind_secondary_tex_variant(Work11 *, Part11 *, s32);
extern void zombie_apply_burn_fx(Work11 *);
extern void zombie_pl_bite_dispatch(void);
extern void zombie_pl_death_dispatch(void);
extern s32 actor_pin_foot_ik_anchor();
extern s32 blk_path_pick_random_zone();
extern s32 actor_calc_turn_step_yaw(void *, s16, s32);
extern u8 actor_same_facing_hemi(void *, void *);
extern s32 actor_check_struggle_input(void);
extern void pad_rumble_add_small(s32, s32);
extern void pad_rumble_add_large(s32, s32, s32);
extern void pad_rumble_add_ramp(s32, s32, s32, s32);
extern s32 pl_apply_damage(u8, s32);

void zombie_update(Enemy *arg0) {
    extern S_c76b0 g_game_state;
    extern s32 g_player_actor;
    extern PosBox g_player_pos;

    s32 pad[2];
    PosBox *tgt = &g_player_pos;

    if (g_game_state.f19A5C & 0x10000000) {
        if ((arg0->f290 & 0xC0000000) == 0x40000000) {
            tgt = (PosBox *)(g_game_state.f19D3C + 0x28);
        }
        if ((u8)blk_path_find_zone_at_pos(tgt->f02, tgt->f0A) == 0xFF) {
            tgt = &g_player_pos;
        }
    }

    blk_path_update_enemy_route(arg0, tgt, arg0->f2D1, 0);
    if (g_game_state.f19A60 & 0x20000000) {
        return;
    }

    if ((arg0->f1AA & 1) || (arg0->f2B6 & 2)) {
        arg0->f00 |= 0x04000000;
    }

    if ((arg0->f00 & 0x0C000000) == 0x04000000) {
        u16 w;
        arg0->f00 |= 0x04000000;
        w = g_game_state.f19C2A & 0xFFF;
        if (w != 0xE && w != 0x12) {
            if ((g_game_state.f19C70 & 0x8000) && (g_game_state.f19AAC - 0x5DC < arg0->f2C)) {
                arg0->f00 &= ~0x04000000;
            }
            if ((g_game_state.f19C70 & 0x4000) && (g_game_state.f19AAC - 0x3E8 < arg0->f2C)) {
                arg0->f00 &= ~0x04000000;
            }
        }
    }

    if (arg0->f2D5 != 0) {
        arg0->f2D5--;
    }
    if (arg0->f2DA != 0) {
        arg0->f2DA--;
    }
    if (arg0->f26F & 0x7F) {
        arg0->f26F--;
    }
    if (arg0->f2CC != 0) {
        arg0->f2CC--;
        g_game_state.f19A78 |= 0x100;
    }

    k_zombie_main_state_tbl[arg0->st.b.f04](arg0, arg0->f21C, arg0->f220);
    zombie_update_severed_arm(arg0);

    arg0->f250 = &g_player_actor;
    arg0->f2D2++;
    arg0->f25C &= ~2;
    if ((arg0->f1AA & 0x4000) || (arg0->f2B6 & 0x200)) {
        arg0->f25C |= 2;
    }

    ik_update_head_yaw_only(arg0, arg0->f66);
    zombie_update_crawl_blood(arg0, arg0->f21C, arg0->f220);

    if (arg0->f1A8 != 0 && g_game_state.f19C72 >= 0) {
        if (arg0->f234->f50 - 0x1F4 < arg0->f1A8 && (arg0->f1E9 & 0xF) == 1 && arg0->f1E0 >= 0xB) {
            zombie_spawn_water_splash(arg0);
        }
        if ((*arg0->f214 & 0xF8000000) == 0x08000000) {
            zombie_spawn_water_splash(arg0);
        }
        if ((*arg0->f214 & 0xF8000000) == 0x48000000) {
            zombie_spawn_water_splash(arg0);
        }
    }

    zombie_update_severed_head(arg0);
    arg0->f2C4 = arg0->st.w;
    actor_trigger_anim_sfx(arg0);
    col_resolve_actor_all(arg0);
    col_check_actor_bg(arg0, 0x400);
}

void zombie_init(Work11 *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(Work11 *, s32, s32, s32);
    extern GameState g_game_state;

    s32 pad_sp[2];
    Arr8 tbl = k_zombie_init_gait_tbl;
    s32 var_s3;
    Part11 *p;

    arg0->f04 = 0x01000000;
    arg0->f26C = 0;
    arg0->f268 = 0;
    arg0->f264 = 0;
    arg0->f26F = 0;
    arg0->f1F2 = k_zombie_hp_normal_tbl[((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 0xF];
    if (g_game_state.f19A3C & 0x20) {
        arg0->f1F2 = k_zombie_hp_easy_tbl[((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 0xF];
    }
    if (!(g_game_state.f19A3C & 0x20) && g_game_state.f19A76 < 4) {
        arg0->f1F2 += 15;
    }
    p = &arg0->f234[8];
    arg0->f1ED = 13;
    arg0->f1EE = 13;
    arg0->f1EF = 13;
    arg0->f25D = 8;
    arg0->f25C = 0;
    p->f134 = 0x60;
    p->f136 = 0x60;
    p->f138 = 0x200;
    p->f130 = 0;
    p->f132 = 0;
    p->f13A = 0x138;

    arg0->f2B4 = tbl.b[((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 7];
    arg0->f2B6 = 0;
    arg0->f2B5 = 0;
    arg0->f2BE = 0;
    arg0->f2BF = (actor_rand_u8() & 0xF) + 0x10;
    arg0->f2CC = 0;
    arg0->f2CD = 0;
    arg0->f2D2 = 0;
    arg0->f2D5 = 0;
    arg0->f2D6 = 0;
    arg0->f2D7 = 0;
    arg0->f2D8 = 0;

    if (arg0->f08 == 0x11) {
        arg0->f1F2 = 250;
        arg0->f2B6 |= 0x8000;
    }
    if ((((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) % 3) == 0) {
        arg0->f2B6 |= 0x8000;
        arg0->f2BF = (actor_rand_u8() & 0xF) + 0x20;
    }

    arg0->f134 = -1500;
    arg0->f136 = 500;
    arg0->f138 = 500;
    arg0->f13A = 1500;
    arg0->f12C = 500;
    arg0->f12E = 500;
    arg0->f28A = 500;
    arg0->f284 = 1;
    arg0->f130 = 0;
    arg0->f132 = 0;
    arg0->f00 |= 0x0C000000;

    if (arg0->f08 == 0x13) {
        arg0->f27A = 0xE66;
    }
    if (arg0->f08 == 0x1E) {
        arg0->f27A = 0xE66;
    }
    arg0->f1E8 = 0x01000000;
    if ((arg0->f1AA & 0x3F) == 2) {
        arg0->f1E8 = 0x16000000;
        arg0->f04 = 0x01070000;
        arg0->f2B6 |= 4;
    }
    if ((arg0->f1AA & 0x3F) == 4) {
        arg0->f1E8 = 0x17000000;
        arg0->f04 = 0x01070000;
    }
    if ((arg0->f1AA & 0x3F) == 5) {
        arg0->f1E8 = 0x16000000;
        arg0->f04 = 0x01070000;
        arg0->f1AA = 0x4002;
        arg0->f1F2 = -1;
        arg0->f2B6 |= 4;
        arg0->f234[8].f00 |= 0x4000;
    }
    if ((arg0->f1AA & 0x3F) == 7) {
        arg0->f1E8 = 0x17000000;
        arg0->f04 = 0x01070000;
        arg0->f1AA = 0x4004;
        arg0->f1F2 = -1;
        arg0->f234[8].f00 |= 0x4000;
    }
    if ((arg0->f1AA & 0x3F) == 6) {
        arg0->f04 = 0x01010000;
    }
    if ((arg0->f1AA & 0x3F) == 8) {
        arg0->f1E8 = 0x12000000;
        arg0->f04 = 0x01080000;
    }
    if (arg0->f1AA & 1) {
        arg0->f1E8 = 0x17000000;
        arg0->f136 = 200;
        arg0->f138 = 200;
        arg0->f12C = 200;
        arg0->f12E = 200;
        arg0->f134 = -350;
        arg0->f13A = 350;
        arg0->f1AA |= 0x2000;
        arg0->f00 = (arg0->f00 & 0xF3FFFFFF) | 0x04000000;
        arg0->f1F2 /= 2;
    }
    if ((arg0->f1AA & 0x3F) == 1) {
        arg0->f04 = 0x01020000;
    }
    if ((arg0->f1AA & 0x3F) == 3) {
        arg0->f04 = 0x01000000;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);

    if ((arg0->f1AA & 0x3F) == 10) {
        arg0->f134 = -350;
        arg0->f13A = 350;
        arg0->f04 = 0x010F0000;
        arg0->f2BE = 0;
        arg0->f136 = 0;
        arg0->f138 = 0;
        arg0->f12C = 0;
        arg0->f12E = 0;
        arg0->f1E8 = 0;
        arg0->f26F |= 0x80;
        arg0->f00 = (arg0->f00 & 0xF3FFFFFF) | 0x04000000;
        arg0->f2B6 = (arg0->f2B6 & ~4) | 2;
        arg0->f00 |= 8;
        skelanim_step_euler_keyframe(arg0, arg0->f22C, arg0->f230, 0x100);
    }
    shadow_alloc_slot(&arg0->f208, 0, 0x02580190, 0, &arg0->f234[0].f4C);

    if (arg0->f08 == 0x12) {
        if (actor_rand_u8() & 1) {
            shadow_post_render_noop(&arg0->f234[8].f04, arg0->f1A0 + 2, 0, arg0->f1A1 + 0x1E2);
        }
        if (!(actor_rand_u8() & 1)) {
            p = arg0->f234;
            shadow_post_render_noop(&p->f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[16].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[1].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[2].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[3].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[4].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[5].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[6].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[7].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[9].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[10].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[11].f04, arg0->f1A0 + 2, 0, arg0->f1A1 + 0x1E2);
            shadow_post_render_noop(&arg0->f234[12].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[13].f04, arg0->f1A0 + 3, 0, arg0->f1A1 + 0x1E3);
            shadow_post_render_noop(&arg0->f234[14].f04, arg0->f1A0 + 2, 0, arg0->f1A1 + 0x1E2);
        }
    }
    if (arg0->f08 == 0x1F) {
        if (!(arg0->f26B & 0xC0)) {
            s32 r1 = actor_rand_u8();
            s32 r2 = actor_rand_u8();
            var_s3 = ((r1 & 0xFF) + ((r2 & 0xFF) << (actor_rand_u8() & 3))) % 3;
        }
        if (arg0->f26B & 0x3F) {
            var_s3 = (arg0->f26B & 0x3F) - 1;
        }
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[0], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[1], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[2], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[3], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[4], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[5], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[6], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[7], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[9], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[10], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[12], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[13], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->f234[16], var_s3);
    }
    if (arg0->f1AA & 0x80) {
        zombie_apply_burn_fx(arg0);
    }
    arg0->f234[15].f00 = 0;
    arg0->f234[16].f00 = 0;
    g_game_state.f18298[arg0->f08 - 0x10] = (void *)zombie_pl_bite_dispatch;
    g_game_state.f18398[arg0->f08 - 0x10] = (void *)zombie_pl_death_dispatch;
}

void zombie_ai_dispatch(void *arg0) {
    (*(s32 (**)())((((s32)&k_zombie_ai_mode_tbl) + (((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0x3F) * 4))))();
}

void zombie_stand_dispatch(void *arg0, s32 arg1, s32 arg2) {
    k_zombie_stand_think_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_zombie_stand_action_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void zombie_crawl_dispatch(void *arg0, s32 arg1, s32 arg2) {
    k_zombie_crawl_think_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0);
    k_zombie_crawl_action_tbl[(*(u8 *)((s8 *)(arg0) + (5)))](arg0, arg1, arg2);
}

void zombie_idle_check(Work_u5 *arg0) {
    extern s32 actor_calc_turn_step_xz(Work_u5 *, s32, s32, s32);
    extern s32 actor_rand_u8(void);
    extern GState g_game_state;

    u32 dist;
    s32 r1;
    s16 r1_b;
    s32 r2;

    dist = arg0->f28C;
    r1 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400);
    r2 = actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x320);
    r1_b = r1;
    if (dist < 0x1388U && (s16)r1 == 0 && (arg0->f1F0 & 0x800)) {
        arg0->f04 = 0x01010000;
    }
    if (dist < 0xBB8U && (s16)r2 != 0 && (g_game_state.f19A7A & 0x15) && (arg0->f1F0 & 0x800) && !(actor_rand_u8() & 1)) {
        arg0->f04 = 0x010C0000;
    }
    if (dist < 0x7D0U && r1_b != 0 && (arg0->f1F0 & 0x800) && (g_game_state.f19A7A & 0x17) && (actor_rand_u8() & 1)) {
        arg0->f04 = 0x010C0000;
    }
}

void zombie_idle_update(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_rand_u8();
    extern f32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    u16 temp_v0_2;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((actor_rand_u8() & 0x1F) << 0x10) + 0xF00);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((actor_rand_u8() & 0xFF) + 0x96);
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = (u16) ((actor_rand_u8() & 0xFF) + 0x12C);
        
    case 1:
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        temp_v0 = (*(s16 *)((s8 *)(arg0) + (0x1F6))) - 1;
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = temp_v0;
        if ((s16) temp_v0 == -1) {
            if (((*(u8 *)((s8 *)(arg0) + (0x2D5))) == 0) && (actor_rand_u8() & 1)) {
                sndmgr_queue_actor_sfx(0xB, arg0);
                (*(u8 *)((s8 *)(arg0) + (0x2D5))) = 0x96U;
            }
            (*(s16 *)((s8 *)(arg0) + (0x1F6))) = (u16) ((actor_rand_u8() & 0xFF) + 0x12C);
        }
        if ((*(u8 *)((s8 *)(arg0) + (0x1EA))) == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        if (((s16) (*(s16 *)((s8 *)(arg0) + (0x1F6))) == 0) && !(actor_rand_u8() & 1)) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 2U;
        }
        if ((s16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) == 0) {
            if (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x1D4CU) && ((*(s16 *)((s8 *)(arg0) + (0x1F0))) & 0x800)) {
                (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            }
            if ((s16) (*(s16 *)((s8 *)(arg0) + (0x1F4))) != 0) {
                goto dec_idle_timer;
            }
            return;
        }
dec_idle_timer:
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1);
        return;
    case 2:
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x2B4))) << 0x18) + 0xF00);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((actor_rand_u8() & 0xFF) + 0x96);
        (*(s8 *)((s8 *)(arg0) + (0x2D1))) = blk_path_pick_random_zone();
        (*(s16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(s16 *)((s8 *)(arg0) + (0x2B6))) | 0x400);
        
    case 3:
        actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x10);
        actor_extract_anim_root_delta(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0);
        skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x1A4))), (*(s32 *)((s8 *)(arg0) + (0x218))), 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        temp_v0_2 = (*(s16 *)((s8 *)(arg0) + (0x1F4))) - 1;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0_2;
        if ((temp_v0_2 << 0x10) == 0) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 0U;
            (*(s16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(s16 *)((s8 *)(arg0) + (0x2B6))) & 0xFBFF);
        }
        if ((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0xBB8U) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(s16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(s16 *)((s8 *)(arg0) + (0x2B6))) & 0xFBFF);
        }
        if (((u32) (*(u32 *)((s8 *)(arg0) + (0x28C))) < 0x1D4CU) && ((*(s16 *)((s8 *)(arg0) + (0x1F0))) & 0x800)) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01010000;
            (*(s16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(s16 *)((s8 *)(arg0) + (0x2B6))) & 0xFBFF);
        }
        break;
    }
}

void zombie_play_walk_se(void *arg0) {
    extern void sndmgr_queue_actor_sfx();

    u32 temp_a0;
    u32 temp_v1;

    temp_v1 = *(*(u32 **)((s8 *)(arg0) + (0x214)));
    if ((temp_v1 & 0x08000000) && ((temp_a0 = temp_v1 >> 0x1C) < 2U)) {
        if ((temp_a0 << 1) & 1U) {
            temp_a0 = temp_v1;
        }
        sndmgr_queue_actor_sfx(temp_a0, arg0);
    }
}

void zombie_walk_check(Work11_u8 *arg0) {
    extern s16 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s32);
    extern u32 actor_rand_u8(void);
    extern GameState_u8 g_game_state;
    extern s32 g_player_pos;

    u32 dist = arg0->f28C;
    s16 r1;
    s16 r2;

    r1 = actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x400);
    r2 = actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x200);
    actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x514);
    if (arg0->f2DA == 0) {
        if ((arg0->f290 & 0xC0000000) && (arg0->f290 & 0x3FFFFFFF) < 0x7D0U && actor_calc_turn_step_yaw(arg0, arg0->f294, 0x100) == 0) {
            arg0->f04 = 0x010E0000;
            return;
        }
        if (arg0->f2DA == 0 && r2 == 0 && dist < 0x7D0U && arg0->f1A2 != g_game_state.s18000.f1C22 && g_game_state.s18000.f1CEF == 0) {
            arg0->f04 = 0x010E0000;
        }
    }
    if (arg0->f270 & 0xC000) {
        if (arg0->f1AC & 1) {
            arg0->f04 = 0x010A0000;
        }
    }
    if (dist < 0xDACU && r1 != 0) {
        if ((g_game_state.s18000.f1A7A & 0x15) && !(actor_rand_u8() & 3)) {
            arg0->f04 = 0x010C0000;
        }
    }
    if (dist < 0x9C4U && r1 != 0) {
        if ((g_game_state.s18000.f1A7A & 0x17) && !(actor_rand_u8() & 1)) {
            arg0->f04 = 0x010C0000;
        }
    }
    if (g_game_state.s18000.f1A88 != 0xF) {
        if (dist < 0x4B0U && !(g_game_state.s18000.f1CEF & 0x80)) {
            if (arg0->f1A2 == g_game_state.s18000.f1C22) {
                if (!(arg0->f2B6 & 0x20) && actor_is_outside_yaw_cone(&arg0->f28, &g_player_pos, arg0->f66 + 0x100, 0x100) == 0) {
                    arg0->f04 = 0x01030000;
                    g_game_state.s18000.f1CEF |= 0x80;
                }
                if (!(arg0->f2B6 & 0x40) && actor_is_outside_yaw_cone(&arg0->f28, &g_player_pos, arg0->f66 - 0x100, 0x100) == 0) {
                    arg0->f04 = 0x01030000;
                    g_game_state.s18000.f1CEF |= 0x80;
                }
            }
        }
    } else if (arg0->f2DA == 0 && r2 == 0 && dist < 0x7D0U && g_game_state.s18000.f1CEF == 0) {
        arg0->f04 = 0x010E0000;
    }
    if (g_game_state.s18000.f1C72 == -0x8000 && r2 == 0 && dist < 0x3E8U) {
        arg0->f04 = 0x01080600;
        arg0->f1AA |= 0x4000;
    }
}

void zombie_walk_update(Work_u9 *arg0) {
    extern void actor_apply_local_vel_xz(Work_u9 *, s32);
    extern void actor_turn_toward_xz(Work_u9 *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(Work_u9 *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(Work_u9 *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, Work_u9 *);
    extern void skelanim_step_euler_keyframe(Work_u9 *, s32, s32, s32);
    extern void skelanim_advance_frame_only(Work_u9 *, s32);
    extern GameState_u9 g_game_state;

    s16 rot;

    switch (arg0->state.b.f06) {
    case 0:
        arg0->state.b.f06 = 1;
        arg0->f1E8.w = (arg0->f2B4 << 0x18) + 0xF00;
        arg0->f207 = (actor_rand_u8() & 0xF) * 2;
        arg0->f1F4 = (actor_rand_u8() & 0xFF) + (k_zombie_walk_sway_tbl[arg0->f207] & 0x7FFF);
        arg0->f206 = (actor_rand_u8() & 0x1F) + 0x1E;
        actor_extract_anim_root_delta(arg0, arg0->f1A4, arg0->f218, 0);
        arg0->f1E8.b.b1 = actor_rand_u8() & 0x1F;
        actor_extract_anim_root_delta(arg0, arg0->f1A4, arg0->f218, 0);
        arg0->f1F6 = ((actor_rand_u8() & 0xFF) >> 3) + 0x64;
    case 1:
        if (--arg0->f1F4 == -1) {
            if (++arg0->f207 >= 0x20) {
                arg0->f207 = 0;
            }
            arg0->f1F4 = (actor_rand_u8() & 0x1F) + (k_zombie_walk_sway_tbl[arg0->f207] & 0x7FFF);
            arg0->f66 = (s16)(arg0->f66 - 0x10) + ((s32)(actor_rand_u8() & 1) << 5);
        }
        if (arg0->f28C >= 0x1389U) {
            rot = 8 - ((k_zombie_walk_sway_tbl[arg0->f207] >> 0xF) * 0x10);
        } else {
            rot = 8;
        }
        actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, rot);
        if (--arg0->f206 == -1) {
            arg0->f206 = (actor_rand_u8() & 0xF) + 0x1E;
            actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 0x10);
            if (arg0->f2D5 == 0) {
                if (!(actor_rand_u8() & 0x1F)) {
                    sndmgr_queue_actor_sfx(0xA, arg0);
                    arg0->f2D5 = 0x96;
                } else if (!(actor_rand_u8() & 0x1F)) {
                    sndmgr_queue_actor_sfx(0xB, arg0);
                    arg0->f2D5 = 0x96;
                }
            }
        }
        if (arg0->f28C < 0xBB8U) {
            actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 0x10);
        }
        actor_extract_anim_root_delta(arg0, arg0->f1A4, arg0->f218, 0);
        skelanim_step_euler_keyframe(arg0, arg0->f1A4, arg0->f218, 0x100);
        if ((arg0->f1AA & 0x80) || (arg0->f2B6 & 0x8000)) {
            if ((u8)(arg0->f1E8.b.b1 % 3) == 2) {
                zombie_play_walk_se(arg0);
                actor_turn_toward_xz(arg0, arg0->f260, arg0->f262, 8);
                skelanim_advance_frame_only(arg0, arg0->f218);
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (--arg0->f1F6 == 0) {
            arg0->f1F6 = ((actor_rand_u8() & 0xFF) >> 3) + 0x64;
            if (!(actor_rand_u8() & 3) && arg0->f28C < 0x1388U) {
                arg0->state.w = 0x01020000;
            }
        }
        if ((arg0->f1AA & 0x80) || (arg0->f2B6 & 0x1000)) {
            if (!(arg0->f2D2 & 7) && (arg0->f2B6 & 0x800)) {
                u32 r = actor_rand_u8();
                arg0->f66 = (s16)(arg0->f66 + 0x40) - ((((s32)(r & 0xFF) >> (actor_rand_u8() & 3)) & 1) << 7);
                if (--arg0->f1F2 < 0) {
                    arg0->state.w = 0x030A0000;
                    if (arg0->f2B6 & 0x1000) {
                        arg0->state.w = 0x030B0000;
                    }
                    arg0->f26E = 4;
                    arg0->f26F |= 0x80;
                    arg0->f2B6 |= 0x2000;
                    return;
                }
            }
            if (arg0->f2B6 & 0x1000) {
                arg0->f66 -= ((actor_rand_u8() & 0xFF) >> 1) - 0x40;
            }
        }
        if (arg0->f28C < 0x7D0U) {
            if (actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x200) == 0 &&
                !(g_game_state.s18000.f1CEF & 0x80)) {
                arg0->state.w = 0x01020000;
            }
        }
        if ((g_game_state.s18000.f1A7A & 4) && arg0->f28C < 0x9C4U) {
            if (actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x52C) == 0) {
                arg0->state.w = 0x01020000;
            }
        }
        break;
    }
}

void zombie_lunge_walk_check(Work11_u10 *arg0) {
    extern s16 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s32);
    extern u32 actor_rand_u8(void);
    extern GameState_u10 g_game_state;
    extern s32 g_player_pos;

    u32 dist = arg0->f28C;
    s16 r1;
    s16 r2;

    r1 = actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x400);
    r2 = actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x200);
    actor_calc_turn_step_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x514);
    if (arg0->f2DA == 0) {
        if ((arg0->f290 & 0xC0000000) && (arg0->f290 & 0x3FFFFFFF) < 0x7D0U && actor_calc_turn_step_yaw(arg0, arg0->f294, 0x100) == 0) {
            arg0->f04 = 0x010E0000;
            return;
        }
        if (arg0->f2DA == 0 && r2 == 0 && dist < 0x7D0U && arg0->f1A2 != g_game_state.s18000.f1C22 && g_game_state.s18000.f1CEF == 0) {
            arg0->f04 = 0x010E0000;
        }
    }
    if (arg0->f270 & 0xC000) {
        if (arg0->f1AC & 1) {
            arg0->f04 = 0x010A0000;
        }
    }
    if (dist < 0xBB8U && r1 != 0) {
        if ((g_game_state.s18000.f1A7A & 0x17) && !(actor_rand_u8() & 1)) {
            arg0->f04 = 0x010C0000;
        }
    }
    if (g_game_state.s18000.f1A88 != 0xF) {
        if (dist < 0x4B0U && !(g_game_state.s18000.f1CEF & 0x80)) {
            if (arg0->f1A2 == g_game_state.s18000.f1C22) {
                if (!(arg0->f2B6 & 0x20) && actor_is_outside_yaw_cone(&arg0->f28, &g_player_pos, arg0->f66 + 0x100, 0x100) == 0) {
                    arg0->f04 = 0x01030000;
                    g_game_state.s18000.f1CEF |= 0x80;
                }
                if (!(arg0->f2B6 & 0x40) && actor_is_outside_yaw_cone(&arg0->f28, &g_player_pos, arg0->f66 - 0x100, 0x100) == 0) {
                    arg0->f04 = 0x01030000;
                    g_game_state.s18000.f1CEF |= 0x80;
                }
            }
        }
    } else if (arg0->f2DA == 0 && r2 == 0 && dist < 0x7D0U && g_game_state.s18000.f1CEF == 0) {
        arg0->f04 = 0x010E0000;
    }
    if (g_game_state.s18000.f1C72 == -0x8000 && r2 == 0 && dist < 0x3E8U) {
        arg0->f04 = 0x01080600;
        arg0->f1AA |= 0x4000;
    }
}

void zombie_lunge_walk_update(ZombieActionWork *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_extract_anim_root_delta();
    extern u32 actor_rand_u8(void);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern s32 skelanim_advance_frame_only();
    extern GlobalC76B0 g_game_state;

    switch (arg0->state.b.sub) {
    case 0:
        arg0->state.b.sub = 1;
        arg0->anim_state.w = ((arg0->walk_anim_base + 4) << 24) + 0xF00;
        arg0->timer_a = (actor_rand_u8() & 0x3F) + 0xB4;
        if (arg0->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(!(actor_rand_u8() & 1) ? 0xA : 0xB, arg0);
            arg0->voice_cooldown = 0x96;
        }
        actor_extract_anim_root_delta(arg0, arg0->anim_ptr_a, arg0->anim_ptr_b, 0);
        arg0->anim_state.b.frame = actor_rand_u8() & 0x1F;
        actor_extract_anim_root_delta(arg0, arg0->anim_ptr_a, arg0->anim_ptr_b, 0);
        arg0->timer_b = (actor_rand_u8() & 0x1F) + 0x2D;
        arg0->sway_timer = 0;
    case 1:
        if (arg0->sway_timer == 0) {
            actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x10);
        } else {
            actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, -0x10);
            arg0->sway_timer -= 1;
        }
        if (arg0->move_flags & 1) {
            if (--arg0->timer_b == -1) {
                arg0->timer_b = (actor_rand_u8() & 0x1F) + 0x2D;
                arg0->sway_timer = (actor_rand_u8() & 7) + 5;
            }
        }
        actor_extract_anim_root_delta(arg0, arg0->anim_ptr_a, arg0->anim_ptr_b, 0);
        skelanim_step_euler_keyframe(arg0, arg0->anim_ptr_a, arg0->anim_ptr_b, 0x100);
        if (((arg0->attr_flags & 0x80) || (arg0->ai_flags & 0x8000)) && ((u8)(arg0->anim_state.b.frame % 3U) == 2)) {
            zombie_play_walk_se(arg0);
            skelanim_advance_frame_only(arg0, arg0->anim_ptr_b);
        }
        actor_apply_local_vel_xz(arg0, 0);
        if ((arg0->attr_flags & 0x80) || (arg0->ai_flags & 0x1000)) {
            if (!(arg0->tick_counter & 7) && (arg0->ai_flags & 0x800)) {
                if (--arg0->hp < 0) {
                    arg0->state.w = 0x030A0000;
                    if (arg0->ai_flags & 0x1000) {
                        arg0->state.w = 0x030B0000;
                    }
                    arg0->dmg_zone = 4;
                    arg0->invuln_timer |= 0x80;
                    arg0->ai_flags |= 0x2000;
                    break;
                }
            }
            if (arg0->ai_flags & 0x1000) {
                s32 r = ((actor_rand_u8() & 0xFF) >> 1) - 0x40;
                arg0->rot_y.u -= r;
            }
        }
        if ((--arg0->timer_a == -1) || (g_game_state.f19CEF & 0x80)) {
            arg0->state.w = 0x01010000;
        }
        if ((arg0->dist_to_player > 0x1388U) || (actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400) != 0)) {
            if (arg0->timer_a < 0x78) {
                arg0->state.w = 0x01010000;
            }
        }
        break;
    }
}

void zombie_grab_check(void) {

}

void zombie_grab_update(ZombieActionWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_turn_toward_xz(void *, s32, s32, s32);
    extern void actor_sync_grapple_origin(void *, s32, s32, s32);
    extern void actor_apply_grapple_offset(void *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern GameState_u13 g_game_state;
    extern StructE1130 g_player_actor;

    Tbl8 tbl1 = k_zombie_grab_anim_tbl;
    SVECTOR sv;
    s32 pad[8];
    Tbl8 tbl2 = k_zombie_grab_bite_anim_tbl;
    s32 idx;

    idx = arg0->attr_flags & 1;
    if (arg0->actor_id == 0x17 || arg0->actor_id == 0x11) {
        idx += 2;
    }

    switch (arg0->state.b.sub) {
    case 0:
        arg0->anim_state.w = (tbl1.v[idx][0] << 24) + 0xF00;
        arg0->state.b.sub = 1;
        actor_turn_toward_xz(arg0, g_game_state.s18000.f1AA8, g_game_state.s18000.f1AB0, 0x800);
        g_game_state.s18000.f1CD0 = arg0;
        actor_sync_grapple_origin(&g_player_actor, arg1, arg2, 0);
        g_player_state_word = (actor_same_facing_hemi(arg0, &g_player_actor) << 16) | 0x05000000;
        if (idx & 1) {
            g_game_state.s18000.f1A85 += 2;
        }
        g_game_state.s18000.f1CA4 = arg0->grapple_anim_a;
        g_game_state.s18000.f1CA8 = arg0->grapple_anim_b;
        g_game_state.s18000.f1CEF |= 0x80;
        arg0->invuln_timer = 0xF;
        arg0->flags |= 0x1000;
        g_game_state.s18000.f1A80 |= 0x1000;
        if (arg0->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xA : 0xB, arg0);
            arg0->voice_cooldown = 0x96;
        }
        pad_rumble_add_ramp(0x14, 0, 0xFA, 0);
        /* fallthrough */
    case 1:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->state.b.sub += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        arg0->anim_state.w = (tbl1.v[idx][0] + 1) << 24;
        arg0->state.b.sub = 3;
        arg0->timer_a = 0x94;
        /* fallthrough */
    case 3:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        {
            s32 d = (actor_check_struggle_input() * 5) + 2;
            arg0->timer_a -= d;
        }
        if (arg0->timer_a < 0) {
            arg0->state.b.sub = 4;
            g_game_state.s18000.f1A86 = 4;
        }
        if (arg0->anim_state.b.frame == tbl2.v[idx][0]) {
            s32 res;
            pad_rumble_add_large(6, 0xFA, 0);
            pad_rumble_add_small(0xA, 0);
            pad_rumble_add_large(4, 0xFA, 0xF);
            pad_rumble_add_small(4, 0xD);
            sndmgr_queue_actor_sfx(3, arg0);
            res = pl_apply_damage(tbl2.v[idx][1], idx & 1);
            if (res & 1) {
                arg0->state.b.sub = 4;
                g_game_state.s18000.f1A86 = 4;
                g_game_state.s18000.f1C86 = 1;
            }
            if (res & 2) {
                arg0->state.u = 0x01060000;
                g_player_actor.f04 = (actor_same_facing_hemi(arg0, &g_player_actor) << 16) | 0x06000000;
                g_game_state.s18000.f1A3C |= 0x100;
            }
        }
        break;
    case 4:
        arg0->anim_state.w = ((tbl1.v[idx][0] + 2) << 24) + 0x700;
        arg0->state.b.sub = 5;
        arg0->timer_a = 0;
        arg0->sway_timer = 0;
        pad_rumble_add_large(4, 0xFA, 0xA);
        /* fallthrough */
    case 5:
        if ((g_game_state.s20000.f1962 & 8) && !(arg0->ai_flags & 0x60) && arg0->anim_state.b.frame == 3 && !(idx & 1)) {
            if (!(((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 0xF)) {
                arg0->dismember_flag = 1;
                arg0->dismember_side = actor_same_facing_hemi(arg0, &g_player_actor);
                arg0->dismember_side |= actor_rand_u8() & 2;
                arg0->ai_flags |= 0x40;
                if (arg0->dismember_side & 2) {
                    arg0->ai_flags = (arg0->ai_flags & ~0x40) | 0x20;
                }
            }
        }
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->state.b.sub += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (idx & 1) {
            if ((!(g_game_state.s18000.f1A88 & 1) && g_game_state.s18000.f1A88 < 0xC) || g_game_state.s18000.f1A88 == 0xC || g_game_state.s18000.f1A88 == 0xD) {
                if (arg0->anim_state.b.frame == 0x16) {
                    ZombiePartSlot *p = arg0->parts;
                    u32 flags = p[8].flags;
                    ZombiePartSlot *part = &p[8];
                    if (g_game_state.s20000.f1962 & 8) {
                        flags |= 0x4A;
                    }
                    p[8].flags = flags;
                    part->gib_rot_y = arg0->rot_y.u;
                    part->gib_rot_x = 0;
                    part->gib_vel_y = 0;
                    part->gib_vel_x = 0;
                    part->gib_vel_z = 0;
                    part->gib_rot_z = 0;
                    part->gib_params = 0x101040;
                    part = arg0->parts;
                    sv.vx = 0;
                    sv.vy = -0x258;
                    sv.vz = 0;
                    esp_spawn_basic(0x08001000, arg0->rot_y.s, part[0].world_mtx, &sv);
                    sndmgr_queue_actor_sfx(2, arg0);
                    pad_rumble_add_large(4, 0xFA, 0);
                }
            } else {
                if (arg0->anim_state.b.frame == 0x1B) {
                    if (g_game_state.s20000.f1962 & 8) {
                        arg0->ai_flags |= 0x80;
                    }
                    sndmgr_queue_actor_sfx(8, arg0);
                    pad_rumble_add_large(4, 0xFA, 0);
                }
            }
            if (arg0->anim_state.b.frame >= 0x17 && arg0->anim_state.b.frame < 0x2A && (arg0->anim_state.b.frame & 1)) {
                ZombiePartSlot *p = arg0->parts;
                sv.vx = 0;
                sv.vy = 0x64;
                sv.vz = 0;
                esp_spawn_basic(0x1000, (s16)(arg0->rot_y.u + ((actor_rand_u8() & 0xFF) * 4) - 0x200), p[8].world_mtx, &sv);
            }
        }
        if (!(idx & 1)) {
            if (arg0->anim_state.b.frame == 7) {
                arg0->state.b.sub = 7;
            }
        }
        break;
    case 6:
        arg0->state.u = 0x07000000;
        arg0->hp = -1;
        arg0->ai_flags &= ~4;
        arg0->flags = (arg0->flags & 0xF3FFFFFF) | 0x04000000;
        arg0->invuln_timer |= 0x80;
        break;
    case 7:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->state.b.sub = 8;
        /* fallthrough */
    case 8:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->state.b.sub += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        arg0->vel_x -= 0x1E;
        actor_apply_local_vel_xz(arg0, 0);
        if ((((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 0xF) != 2 && arg0->anim_state.b.frame == 0x16) {
            arg0->state.u = 0x01050000;
            arg0->fall_sub_b = (actor_rand_u8() & 0xF) + 0x10;
            arg0->sway_timer = 1;
            arg0->state.b.sub = 1;
            arg0->ai_flags &= ~8;
            arg0->anim_state.w = (((arg0->sway_timer * 10) + 10) << 16) + 0x02000A00;
            arg0->flags = (arg0->flags & 0xF3FFFFFF) | 0x04000000;
            arg0->fall_sub_a = 0;
            arg0->knock_dir = 0;
            arg0->ai_flags |= 4;
            arg0->invuln_timer |= 0x80;
            arg0->ai_flags |= 0x202;
            arg0->attr_flags |= 0x2000;
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, arg0);
            arg0->timer_a = 1;
            break;
        }
        if (arg0->anim_state.b.frame >= 7 && arg0->anim_state.b.frame < 0x19 && arg0->col_slot != 0xFF) {
            ZombieActionWork *e = g_game_state.s18000.f1D38[arg0->col_slot];
            if ((e->actor_id & 0x10) && e->hp >= 0) {
                u16 f = e->attr_flags;
                if (!(f & 1) && e->invuln_timer == 0 && !(e->ai_flags & 8) && !(f & 0x2000)) {
                    e->state.u = 0x01090000;
                    e->knock_dir = actor_same_facing_hemi(arg0, e);
                    sndmgr_queue_actor_sfx(4, arg0);
                }
            }
        }
        break;
    case 9:
        arg0->state.u = 0x01000000;
        break;
    }
}

void zombie_crawl_check(Work_u14 *arg0) {
    extern void actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern s32 actor_is_outside_yaw_cone(void *, void *, s32, s32);
    extern GlobalC76B0_u14 g_game_state;
    extern s32 g_player_pos;

    u32 dist = arg0->f28C;

    actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400);
    actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x100);
    if (dist < 1300) {
        if (!(g_game_state.f19CEF & 0x80)) {
            if (arg0->f1A2 == g_game_state.f19C22) {
                if (!(arg0->f2B6 & 0x20) && actor_is_outside_yaw_cone(&arg0->f28, &g_player_pos, (s16)(arg0->f66 + 0x100), 0x100) == 0) {
                    arg0->f4 = 0x01010000;
                    g_game_state.f19CEF |= 0x80;
                }
                if (!(arg0->f2B6 & 0x40) && actor_is_outside_yaw_cone(&arg0->f28, &g_player_pos, (s16)(arg0->f66 - 0x100), 0x100) == 0) {
                    arg0->f4 = 0x01010000;
                    g_game_state.f19CEF |= 0x80;
                }
            }
        }
    }
}

void zombie_crawl_update(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_rand_u8();
    extern s32 skelanim_step_euler_keyframe();

    u16 temp_v0;
    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case 0:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((actor_rand_u8() & 7) + 7);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = (s8) (actor_rand_u8() & 0xF);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        
    case 1:
        if ((*(s16 *)((s8 *)(arg0) + (0x1E0))) >= 0x15) {
            actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x18);
            temp_v0 = (*(u16 *)((s8 *)(arg0) + (0x1F4))) - 1;
            (*(u16 *)((s8 *)(arg0) + (0x1F4))) = temp_v0;
            if ((s16) temp_v0 == -1) {
                actor_turn_toward_xz(arg0, (*(s16 *)((s8 *)(arg0) + (0x260))), (*(s16 *)((s8 *)(arg0) + (0x262))), 0x18);
                (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((actor_rand_u8() & 7) + 7);
            }
        }
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        return;
    }
}

void zombie_stand_unused_check(void) {

}

void zombie_stand_unused_update(void) {

}

void zombie_knockdown_check(void) {

}

void zombie_knockdown_update(ZombieActionWork *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern s32 esp_spawn_basic();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 sp10[3][2] = { { 1, 2 }, { 23, 22 }, { 8, 9 } };
    SVECTOR sp18;
    u16 sp20[16] = {
        90, 30, 170, 160, 10, 40, 100, 50,
        110, 20, 35, 70, 30, 180, 30, 60
    };

    switch (arg0->state.b.sub) {
    case 0:
        arg0->sway_timer = actor_rand_u8() & 1;
        arg0->ai_flags &= ~4;
        if (arg0->sway_timer != 0) {
            arg0->ai_flags |= 4;
        }
        arg0->anim_state.w = (sp10[0][arg0->sway_timer] << 24) + ((arg0->sway_timer * 5 + 10) << 16) + 0xF00;
        arg0->state.b.sub = 1;
        arg0->fall_sub_a = 0;
        arg0->knock_dir = 0;
        arg0->ai_flags |= 0x202;
        arg0->flags = (arg0->flags & ~0x0C000000U) | 0x04000000U;
        arg0->invuln_timer |= 0x80;
        arg0->attr_flags |= 0x2000;
        if (arg0->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, arg0);
            arg0->voice_cooldown = 0x96;
        }
        arg0->timer_a = 0;
        arg0->vel_x = 0xB;
    case 1:
        arg0->state.b.sub += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        if (arg0->col_w >= 0x15U) {
            arg0->col_w -= 10;
            arg0->col_d -= 10;
            if (arg0->col_rad_x >= 0xC9U) {
                arg0->col_rad_x -= 10;
                arg0->col_rad_z -= 10;
            }
        }
        if (arg0->anim_state.b.b2 == 0 || arg0->timer_a != 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        break;
    case 2:
        arg0->state.b.sub = 3;
        arg0->anim_state.w = (sp10[1][arg0->sway_timer] << 24) + 0xF00;
        {
            u32 r0 = actor_rand_u8();
            u32 r1 = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            u16 v = sp20[((s32)(r0 & 0xFF) >> (r1 & 3)) & 0xF];
            arg0->col_rad_x = 200;
            arg0->col_rad_z = 200;
            arg0->col_ofs_y = -350;
            arg0->col_h = 350;
            arg0->col_w = 0;
            arg0->col_d = 0;
            arg0->timer_b = v + (r2 & 0xF);
            arg0->invuln_timer &= 0x7F;
        }
        arg0->vel_x = actor_rand_u8() & 3;
        if (arg0->attr_flags & 0x80) {
            arg0->vel_x = 0;
            arg0->timer_b = sp20[((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 0xF] >> 1;
        }
    case 3:
        if (arg0->vel_x == 0) {
            arg0->state.b.sub += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        }
        arg0->timer_b -= 1;
        if (arg0->timer_b == -1) {
            arg0->state.b.sub = 6;
        }
        break;
    case 4:
        arg0->timer_a = (actor_rand_u8() & 0xF) + 3;
        arg0->state.b.sub = 5;
    case 5:
        arg0->timer_a -= 1;
        if (arg0->timer_a == -1) {
            arg0->state.b.sub = 3;
        }
        arg0->timer_b -= 1;
        if (arg0->timer_b == -1) {
            arg0->state.b.sub = 6;
        }
        break;
    case 6:
        arg0->anim_state.w = (sp10[2][arg0->sway_timer] << 24) + 0xF00;
        arg0->state.b.sub = 7;
        arg0->ai_flags |= 0x10;
        arg0->stand_side = 1;
        if (arg0->ai_flags & 4) {
            arg0->stand_side = 0;
        }
        if (arg0->knock_dir == 1) {
            ZombiePartSlot *p = arg0->parts;
            sp18.vx = 0;
            sp18.vy = 0;
            sp18.vz = 0;
            esp_spawn_basic(0x1F40, arg0->rot_y.s, p[0].world_mtx, &sp18);
        }
        if (arg0->voice_cooldown == 0 && !(actor_rand_u8() & 3)) {
            sndmgr_queue_actor_sfx(0xB, arg0);
            arg0->voice_cooldown = 0x96;
        }
        arg0->vel_x = 0xB;
        arg0->ai_flags &= ~0x200;
    case 7:
        if (arg0->col_w < 0x1F4U) {
            arg0->col_w += 10;
            arg0->col_d += 10;
            if (arg0->col_rad_x < 0x1F4U) {
                arg0->col_rad_x += 10;
                arg0->col_rad_z += 10;
            }
        }
        if (arg0->col_ofs_y >= -0x5DB) {
            arg0->col_ofs_y -= 10;
            arg0->col_h += 10;
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->ai_flags &= ~0x10;
            arg0->state.b.sub = 8;
            arg0->ai_flags &= ~2;
        }
        if (arg0->anim_state.b.frame == 0x37) {
            arg0->flags |= 0x0C000000U;
        }
        break;
    case 8:
        arg0->state.w = 0x01010000;
        arg0->col_w = 500;
        arg0->col_d = 500;
        arg0->col_rad_x = 500;
        arg0->col_rad_z = 500;
        arg0->col_ofs_y = -1500;
        arg0->col_h = 1500;
        arg0->invuln_timer &= 0x7F;
        arg0->flags |= 0x0C000000U;
        arg0->attr_flags &= ~0x2000;
        arg0->ai_flags &= ~0x12;
        break;
    }
}

void zombie_play_dead_check(void) {

}

void zombie_play_dead_update(Work_u21 *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->st.b.f06) {
    case 0:
        arg0->f1E8 = 0x17000000;
        if (arg0->f2B6 & 4) {
            arg0->f1E8 = 0x16000000;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->st.b.f06 = 1;
        arg0->f26F |= 0x80;
        arg0->f25C |= 1;
    case 1:
        if (!(arg0->f1AA & 0x4000)) {
            arg0->st.b.f06 = 2;
        }
        break;
    case 2:
        arg0->f1E8 = ((actor_rand_u8() & 0xF) << 16) + 0x08000F00;
        if (arg0->f2B6 & 4) {
            arg0->f1E8 = ((actor_rand_u8() & 0xF) << 16) + 0x09000F00;
        }
        arg0->st.b.f06 = 3;
        if (arg0->f2D5 == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : ((actor_rand_u8() & 1) ? 0xB : 0xA), arg0);
            arg0->f2D5 = 0x96;
        }
    case 3:
        arg0->st.b.f06 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 4:
        arg0->st.w = 0x01010000;
        arg0->f26F &= 0x7F;
        arg0->f00 |= 0x0C000000;
        arg0->f25C &= 0xFE;
        break;
    }
}

void zombie_bite_release_check(void) {

}

void zombie_bite_release_update(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_sync_grapple_origin();
    extern s32 actor_apply_grapple_offset();
    extern s32 actor_rand_u8(void);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern s32 g_player_actor;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case 0:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x18000F00;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        actor_sync_grapple_origin(&g_player_actor, arg1, arg2, 0);
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 10 : 11, arg0);
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
    case 1:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case 2:
        *(s32 *)((s8 *)arg0 + 4) = 0x01080000;
        *(u16 *)((s8 *)arg0 + 0x1AA) |= 0x4000;
        break;
    }
}

void zombie_crawl_ambush_check(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern S_c76b0_u24 g_game_state;

    u32 temp_s2;

    temp_s2 = *(u32 *)((s8 *)arg0 + 0x28C);
    actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x400);
    if (((s16)actor_calc_turn_step_xz(arg0, g_game_state.f19AA8, g_game_state.f19AB0, 0x200) == 0)
        && (temp_s2 < 0x514U)
        && !(g_game_state.f19CEF & 0x80)
        && (*(u16 *)((s8 *)arg0 + 0x1F0) & 0x800)
        && (*(u8 *)((s8 *)arg0 + 0x1A2) == g_game_state.f19C22)) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        g_game_state.f19CEF |= 0x80;
    }
}

void zombie_crawl_ambush_update(void *arg0) {
    if ((*(u8 *)((s8 *)(arg0) + (6))) == 0) {
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x17000000;
    }
}

void zombie_feast_check(void) {

}
