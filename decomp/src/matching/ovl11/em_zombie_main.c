/* Merged Pure-C TU: ovl11/ovl11_mod_01 (27 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 pos_x_hi;
    s16 pos_x_lo;
    s16 pos_y_hi;
    s16 pos_y_lo;
    s16 pos_z_hi;
    s16 pos_z_lo;
} ZombiePosBox;
typedef struct {
    u8 pad00[0x50];
    s32 world_y;
} ZombiePartRef;
typedef struct ZombieWorkHeader ZombieWorkHeader;
struct ZombieWorkHeader {
    u32 flags;
    union {
        u32 w;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x20];
    ZombiePosBox pos_box;
    s32 pad_chk;
};
typedef struct {
    u32 flags;
    union {
        u32 w;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x20];
    s32 pos_x;
    s32 pos_y;
    u8 pad30[0x36];
    s16 cdir_y;
    u8 pad68[0x140];
    s16 water_height;
    u16 attr_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    u8 pad1E2[0x7];
    u8 anim_frame;
    u8 pad1EA[0x2A];
    u32 *anim_event_ptr;
    u8 pad218[0x4];
    s32 main_anim_a;
    s32 main_anim_b;
    u8 pad224[0x10];
    ZombiePartRef *parts;
    u8 pad238[0x18];
    void *target_actor;
    u8 pad254[0x8];
    u8 room_flags;
    u8 pad25D[0x12];
    u8 invuln_timer;
    u8 pad270[0x20];
    u32 partner_dist_flags;
    u8 pad294[0x22];
    u16 ai_flags;
    u8 pad2B8[0xC];
    u32 prev_state_word;
    u8 pad2C8[0x4];
    u8 alert_timer;
    u8 pad2CD[0x4];
    u8 path_zone_id;
    u16 tick_counter;
    u8 pad2D4;
    u8 voice_cooldown;
    u8 pad2D6[0x4];
    u8 chase_cooldown;
} ZombieUpdateActor;
typedef struct {
    u8 pad0[0x19A5C];
    u32 partner_active_flg;
    u32 game_status_flg;
    u8 pad1[0x19A78 - 0x19A64];
    u16 room_alert_flg;
    u8 pad2[0x19AAC - 0x19A7A];
    s32 player_pos_y;
    u8 pad3[0x19C2A - 0x19AB0];
    u16 player_weapon_id;
    u8 pad4[0x19C70 - 0x19C2C];
    u16 player_aim_flg;
    s16 player_water_flg;
    u8 pad5[0x19D3C - 0x19C74];
    u8 *partner_actor;
} ZombieUpdateGameState;
typedef struct {
    u8 b[8];
} ZombieGaitTable;
typedef struct {
    u32 flags;
    u32 tex_slot;
    u8 pad08[0x44];
    s32 world_x;
    u8 pad50[0xE0];
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    s16 col_w;
    s16 col_d;
    s16 col_h;
    u8 pad13C[0x3C];
} ZombieInitPart;
typedef struct {
    u32 flags;
    u32 state_word;
    u8 actor_id;
    u8 pad09[0x123];
    s16 col_rad_x;
    s16 col_rad_z;
    s16 col_ofs_x;
    s16 col_ofs_z;
    s16 col_ofs_y;
    s16 col_w;
    s16 col_d;
    s16 col_h;
    u8 pad13C[0x64];
    u8 tex_page_base;
    u8 clut_base;
    u8 pad1A2[8];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    u32 anim_state;
    u8 pad1EC;
    s8 neck_bone_a;
    s8 neck_bone_b;
    s8 neck_bone_c;
    u8 pad1F0[2];
    s16 hp;
    u8 pad1F4[0x14];
    void *shadow_slot;
    u8 pad20C[0x20];
    s32 crawl_anim_a;
    s32 crawl_anim_b;
    ZombieInitPart *parts;
    u8 pad238[0x24];
    s8 room_flags;
    s8 head_part_idx;
    u8 pad25E[6];
    s16 ofs_x;
    u8 pad266[2];
    s16 ofs_y;
    u8 pad26A;
    u8 tex_variant_flg;
    s16 ofs_z;
    u8 pad26E;
    u8 invuln_timer;
    u8 pad270[0xA];
    s16 scale_y;
    u8 pad27C[8];
    s32 active_flg;
    u8 pad288[2];
    s16 attack_power;
    u8 pad28C[0x28];
    u8 walk_anim_base;
    s8 ai_sub_state;
    u16 ai_flags;
    u8 pad2B8[6];
    s8 fall_sub_a;
    s8 fall_sub_b;
    u8 pad2C0[0xC];
    s8 alert_timer;
    s8 ai_counter;
    u8 pad2CE[4];
    s16 tick_counter;
    u8 pad2D4;
    s8 voice_cooldown;
    s8 dismember_extra_a;
    s8 dismember_extra_b;
    s8 dismember_flag;
} ZombieInitActor;
typedef struct {
    u8 pad0[0x18298];
    void *em_pl_bite_tbl[0x40];
    void *em_pl_death_tbl[0x40];
    u8 pad18498[0x15A4];
    u32 difficulty_flg;
    u8 pad19A40[0x36];
    u8 stage_no;
} ZombieInitGameState;
typedef struct {
    u8 pad00[4];
    s32 state_word;
    u8 pad08[0x1E8];
    u16 sight_flags;
    u8 pad1F2[0x9A];
    u32 dist_to_player;
} ZombieIdleCheckActor;
typedef struct {
    u8 pad00[0x19A7A];
    u16 player_action_flg;
    u8 pad19A7C[0x2C];
    s32 player_pos_x;
    s32 pad19AAC;
    s32 player_pos_z;
} ZombieIdleGameState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A7A];
        u16 player_action_flg;
        u8 pad1A7C[0xC];
        u8 player_char_id;
        u8 pad1A89[0x1F];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
        u8 pad1AB4[0x16E];
        u8 player_floor_idx;
        u8 pad1C23[0x4F];
        s16 player_water_flg;
        u8 pad1C74[0x7B];
        u8 player_invuln_flg;
    } player_block;
} ZombieWalkCheckGameState;
typedef struct {
    u8 pad0[4];
    s32 state_word;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    u16 cdir_y;
    u8 pad68[0x13A];
    u8 floor_idx;
    u8 pad1A3[7];
    u16 attr_flags;
    u32 move_flags;
    u8 pad1B0[0xC0];
    s16 path_flags;
    u8 pad272[0x1A];
    u32 dist_to_player;
    u32 partner_dist_flags;
    s16 partner_yaw;
    u8 pad296[0x20];
    u16 ai_flags;
    u8 pad2B8[0x22];
    u8 chase_cooldown;
} ZombieWalkCheckActor;
typedef struct {
    u8 pad00[0x18000];
    struct {
        u8 pad00[0x1A7A];
        u16 player_action_flg;
        u8 pad1A7C[0x2C];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
        u8 pad1AB4[0x23B];
        u8 player_invuln_flg;
    } player_block;
} ZombieWalkUpdateGameState;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } state;
    u8 pad08[0x5E];
    s16 cdir_y;
    u8 pad68[0x13C];
    s32 anim_ptr_a;
    u8 pad1A8[2];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_state;
    u8 pad1EC[6];
    s16 hp;
    s16 timer_a;
    s16 timer_b;
    u8 pad1F8[0xE];
    s8 sway_timer;
    s8 sway_idx;
    u8 pad208[0x10];
    s32 anim_ptr_b;
    u8 pad21C[0x44];
    s16 target_x;
    s16 target_z;
    u8 pad264[0xA];
    s8 dmg_zone;
    u8 invuln_timer;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x24];
    u8 walk_anim_base;
    u8 pad2B5[1];
    u16 ai_flags;
    u8 pad2B8[0x1A];
    u16 tick_counter;
    u8 pad2D4[1];
    u8 voice_cooldown;
} ZombieWalkUpdateActor;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A7A];
        u16 player_action_flg;
        u8 pad1A7C[0xC];
        u8 player_char_id;
        u8 pad1A89[0x1F];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
        u8 pad1AB4[0x16E];
        u8 player_floor_idx;
        u8 pad1C23[0x4F];
        s16 player_water_flg;
        u8 pad1C74[0x7B];
        u8 player_invuln_flg;
    } player_block;
} ZombieLungeCheckGameState;
typedef struct {
    u8 pad0[4];
    s32 state_word;
    u8 pad08[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    u16 cdir_y;
    u8 pad68[0x13A];
    u8 floor_idx;
    u8 pad1A3[7];
    u16 attr_flags;
    u32 move_flags;
    u8 pad1B0[0xC0];
    s16 path_flags;
    u8 pad272[0x1A];
    u32 dist_to_player;
    u32 partner_dist_flags;
    s16 partner_yaw;
    u8 pad296[0x20];
    u16 ai_flags;
    u8 pad2B8[0x22];
    u8 chase_cooldown;
} ZombieLungeCheckActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    u8 pad19AAC[4];
    s32 player_pos_z;
    u8 pad19AB4[0x23B];
    u8 player_invuln_flg;
} ZombieLungeGameState;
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
        u32 difficulty_flg;
        u8 pad1A40[0x1A80 - 0x1A40];
        u32 player_be_flg;
        u8 pad1A84;
        u8 player_routine_1;
        u8 player_routine_2;
        u8 pad1A87;
        u8 player_char_id;
        u8 pad1A89[0x1AA8 - 0x1A89];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
        u8 pad1AB4[0x1C86 - 0x1AB4];
        u8 player_bite_escaped;
        u8 pad1C87[0x1CA4 - 0x1C87];
        void *player_grapple_anim_a;
        void *player_grapple_anim_b;
        u8 pad1CAC[0x1CD0 - 0x1CAC];
        void *player_grabber_actor;
        u8 pad1CD4[0x1CEF - 0x1CD4];
        u8 player_invuln_flg;
        u8 pad1CF0[0x1D38 - 0x1CF0];
        ZombieActionWork *enemy_slots[32];
        u8 pad1DB8[0x8000 - 0x1DB8];
    } player_block;
    struct {
        u8 pad0[0x1962];
        u8 gore_config_flg;
    } sys_block;
} ZombieGrabGameState;
typedef struct {
    u32 flags;
    u32 state_word;
} ZombiePlayerActorRef;
typedef struct { u8 v[4][2]; } ZombieGrabAnimTable;
typedef struct {
    u8 pad0[4];
    s32 state_word;
    u8 pad8[0x20];
    s32 pos_x;
    u8 pad2C[0x3A];
    u16 cdir_y;
    u8 pad68[0x13A];
    u8 floor_idx;
    u8 pad1A3[0xE9];
    u32 dist_to_player;
    u8 pad290[0x26];
    u16 ai_flags;
} ZombieCrawlCheckActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    u8 pad19AAC[4];
    s32 player_pos_z;
    u8 pad19AB4[0x16E];
    u8 player_floor_idx;
    u8 pad19C23[0xCC];
    u8 player_invuln_flg;
} ZombieCrawlCheckGameState;
typedef struct {
    u32 flags;
    union {
        u32 w;
        struct {
            u8 r0;
            u8 r1;
            u8 r2;
            u8 r3;
        } b;
    } routine;
    u8 pad08[0x1A2];
    u16 attr_flags;
    u8 pad1AC[0x3C];
    u32 anim_state;
    u8 pad1EC[0x70];
    u8 room_flags;
    u8 pad25D[0x12];
    u8 invuln_timer;
    u8 pad270[0x46];
    u16 ai_flags;
    u8 pad2B8[0x1D];
    u8 voice_cooldown;
} ZombiePlayDeadActor;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_pos_x;
    s32 pad1;
    s32 player_pos_z;
    u8 pad2[0x19C22 - 0x19AB4];
    u8 player_floor_idx;
    u8 pad3[0x19CEF - 0x19C23];
    u8 player_invuln_flg;
} ZombieAmbushGameState;

extern void (*k_zombie_main_state_tbl[])(ZombieUpdateActor *, s32, s32);
extern ZombieGaitTable k_zombie_init_gait_tbl;
extern u16 k_zombie_hp_normal_tbl[];
extern u16 k_zombie_hp_easy_tbl[];
extern s32 k_zombie_ai_mode_tbl;
extern void (*k_zombie_stand_think_tbl[])(void *);
extern void (*k_zombie_stand_action_tbl[])(void *, s32, s32);
extern void (*k_zombie_crawl_think_tbl[])(void *);
extern void (*k_zombie_crawl_action_tbl[])(void *, s32, s32);
extern u16 k_zombie_walk_sway_tbl[];
extern u32 g_player_state_word;
extern const ZombieGrabAnimTable k_zombie_grab_anim_tbl;
extern const ZombieGrabAnimTable k_zombie_grab_bite_anim_tbl;

extern void actor_trigger_anim_sfx(ZombieUpdateActor *);
extern void ik_update_head_yaw_only(ZombieUpdateActor *, s32);
extern void col_resolve_actor_all(ZombieUpdateActor *);
extern void col_check_actor_bg(ZombieUpdateActor *, s32);
extern void blk_path_update_enemy_route(ZombieUpdateActor *, ZombiePosBox *, s32, s32);
extern u32 blk_path_find_zone_at_pos(s32, s32);
extern void zombie_update_crawl_blood(ZombieUpdateActor *, s32, s32);
extern void zombie_update_severed_head(ZombieUpdateActor *);
extern void zombie_spawn_water_splash(ZombieUpdateActor *);
extern void zombie_update_severed_arm(ZombieUpdateActor *);
extern void shadow_alloc_slot(void **, s32, s32, s32, void *);
extern void shadow_post_render_noop(void *, s32, s32, s32);
extern void t64rq_bind_secondary_tex_variant(ZombieInitActor *, ZombieInitPart *, s32);
extern void zombie_apply_burn_fx(ZombieInitActor *);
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

void zombie_update(ZombieUpdateActor *arg0) {
    extern ZombieUpdateGameState g_game_state;
    extern s32 g_player_actor;
    extern ZombiePosBox g_player_pos;

    s32 pad[2];
    ZombiePosBox *tgt = &g_player_pos;

    if (g_game_state.partner_active_flg & 0x10000000) {
        if ((arg0->partner_dist_flags & 0xC0000000) == 0x40000000) {
            tgt = (ZombiePosBox *)(g_game_state.partner_actor + 0x28);
        }
        if ((u8)blk_path_find_zone_at_pos(tgt->pos_x_lo, tgt->pos_z_lo) == 0xFF) {
            tgt = &g_player_pos;
        }
    }

    blk_path_update_enemy_route(arg0, tgt, arg0->path_zone_id, 0);
    if (g_game_state.game_status_flg & 0x20000000) {
        return;
    }

    if ((arg0->attr_flags & 1) || (arg0->ai_flags & 2)) {
        arg0->flags |= 0x04000000;
    }

    if ((arg0->flags & 0x0C000000) == 0x04000000) {
        u16 w;
        arg0->flags |= 0x04000000;
        w = g_game_state.player_weapon_id & 0xFFF;
        if (w != 0xE && w != 0x12) {
            if ((g_game_state.player_aim_flg & 0x8000) && (g_game_state.player_pos_y - 0x5DC < arg0->pos_y)) {
                arg0->flags &= ~0x04000000;
            }
            if ((g_game_state.player_aim_flg & 0x4000) && (g_game_state.player_pos_y - 0x3E8 < arg0->pos_y)) {
                arg0->flags &= ~0x04000000;
            }
        }
    }

    if (arg0->voice_cooldown != 0) {
        arg0->voice_cooldown--;
    }
    if (arg0->chase_cooldown != 0) {
        arg0->chase_cooldown--;
    }
    if (arg0->invuln_timer & 0x7F) {
        arg0->invuln_timer--;
    }
    if (arg0->alert_timer != 0) {
        arg0->alert_timer--;
        g_game_state.room_alert_flg |= 0x100;
    }

    k_zombie_main_state_tbl[arg0->routine.b.r0](arg0, arg0->main_anim_a, arg0->main_anim_b);
    zombie_update_severed_arm(arg0);

    arg0->target_actor = &g_player_actor;
    arg0->tick_counter++;
    arg0->room_flags &= ~2;
    if ((arg0->attr_flags & 0x4000) || (arg0->ai_flags & 0x200)) {
        arg0->room_flags |= 2;
    }

    ik_update_head_yaw_only(arg0, arg0->cdir_y);
    zombie_update_crawl_blood(arg0, arg0->main_anim_a, arg0->main_anim_b);

    if (arg0->water_height != 0 && g_game_state.player_water_flg >= 0) {
        if (arg0->parts->world_y - 0x1F4 < arg0->water_height && (arg0->anim_frame & 0xF) == 1 && arg0->vel_x >= 0xB) {
            zombie_spawn_water_splash(arg0);
        }
        if ((*arg0->anim_event_ptr & 0xF8000000) == 0x08000000) {
            zombie_spawn_water_splash(arg0);
        }
        if ((*arg0->anim_event_ptr & 0xF8000000) == 0x48000000) {
            zombie_spawn_water_splash(arg0);
        }
    }

    zombie_update_severed_head(arg0);
    arg0->prev_state_word = arg0->routine.w;
    actor_trigger_anim_sfx(arg0);
    col_resolve_actor_all(arg0);
    col_check_actor_bg(arg0, 0x400);
}

void zombie_init(ZombieInitActor *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_rand_u8(void);
    extern void skelanim_step_euler_keyframe(ZombieInitActor *, s32, s32, s32);
    extern ZombieInitGameState g_game_state;

    s32 pad_sp[2];
    ZombieGaitTable tbl = k_zombie_init_gait_tbl;
    s32 var_s3;
    ZombieInitPart *p;

    arg0->state_word = 0x01000000;
    arg0->ofs_z = 0;
    arg0->ofs_y = 0;
    arg0->ofs_x = 0;
    arg0->invuln_timer = 0;
    arg0->hp = k_zombie_hp_normal_tbl[((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 0xF];
    if (g_game_state.difficulty_flg & 0x20) {
        arg0->hp = k_zombie_hp_easy_tbl[((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 0xF];
    }
    if (!(g_game_state.difficulty_flg & 0x20) && g_game_state.stage_no < 4) {
        arg0->hp += 15;
    }
    p = &arg0->parts[8];
    arg0->neck_bone_a = 13;
    arg0->neck_bone_b = 13;
    arg0->neck_bone_c = 13;
    arg0->head_part_idx = 8;
    arg0->room_flags = 0;
    p->col_ofs_y = 0x60;
    p->col_w = 0x60;
    p->col_d = 0x200;
    p->col_ofs_x = 0;
    p->col_ofs_z = 0;
    p->col_h = 0x138;

    arg0->walk_anim_base = tbl.b[((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 7];
    arg0->ai_flags = 0;
    arg0->ai_sub_state = 0;
    arg0->fall_sub_a = 0;
    arg0->fall_sub_b = (actor_rand_u8() & 0xF) + 0x10;
    arg0->alert_timer = 0;
    arg0->ai_counter = 0;
    arg0->tick_counter = 0;
    arg0->voice_cooldown = 0;
    arg0->dismember_extra_a = 0;
    arg0->dismember_extra_b = 0;
    arg0->dismember_flag = 0;

    if (arg0->actor_id == 0x11) {
        arg0->hp = 250;
        arg0->ai_flags |= 0x8000;
    }
    if ((((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) % 3) == 0) {
        arg0->ai_flags |= 0x8000;
        arg0->fall_sub_b = (actor_rand_u8() & 0xF) + 0x20;
    }

    arg0->col_ofs_y = -1500;
    arg0->col_w = 500;
    arg0->col_d = 500;
    arg0->col_h = 1500;
    arg0->col_rad_x = 500;
    arg0->col_rad_z = 500;
    arg0->attack_power = 500;
    arg0->active_flg = 1;
    arg0->col_ofs_x = 0;
    arg0->col_ofs_z = 0;
    arg0->flags |= 0x0C000000;

    if (arg0->actor_id == 0x13) {
        arg0->scale_y = 0xE66;
    }
    if (arg0->actor_id == 0x1E) {
        arg0->scale_y = 0xE66;
    }
    arg0->anim_state = 0x01000000;
    if ((arg0->attr_flags & 0x3F) == 2) {
        arg0->anim_state = 0x16000000;
        arg0->state_word = 0x01070000;
        arg0->ai_flags |= 4;
    }
    if ((arg0->attr_flags & 0x3F) == 4) {
        arg0->anim_state = 0x17000000;
        arg0->state_word = 0x01070000;
    }
    if ((arg0->attr_flags & 0x3F) == 5) {
        arg0->anim_state = 0x16000000;
        arg0->state_word = 0x01070000;
        arg0->attr_flags = 0x4002;
        arg0->hp = -1;
        arg0->ai_flags |= 4;
        arg0->parts[8].flags |= 0x4000;
    }
    if ((arg0->attr_flags & 0x3F) == 7) {
        arg0->anim_state = 0x17000000;
        arg0->state_word = 0x01070000;
        arg0->attr_flags = 0x4004;
        arg0->hp = -1;
        arg0->parts[8].flags |= 0x4000;
    }
    if ((arg0->attr_flags & 0x3F) == 6) {
        arg0->state_word = 0x01010000;
    }
    if ((arg0->attr_flags & 0x3F) == 8) {
        arg0->anim_state = 0x12000000;
        arg0->state_word = 0x01080000;
    }
    if (arg0->attr_flags & 1) {
        arg0->anim_state = 0x17000000;
        arg0->col_w = 200;
        arg0->col_d = 200;
        arg0->col_rad_x = 200;
        arg0->col_rad_z = 200;
        arg0->col_ofs_y = -350;
        arg0->col_h = 350;
        arg0->attr_flags |= 0x2000;
        arg0->flags = (arg0->flags & 0xF3FFFFFF) | 0x04000000;
        arg0->hp /= 2;
    }
    if ((arg0->attr_flags & 0x3F) == 1) {
        arg0->state_word = 0x01020000;
    }
    if ((arg0->attr_flags & 0x3F) == 3) {
        arg0->state_word = 0x01000000;
    }
    skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);

    if ((arg0->attr_flags & 0x3F) == 10) {
        arg0->col_ofs_y = -350;
        arg0->col_h = 350;
        arg0->state_word = 0x010F0000;
        arg0->fall_sub_a = 0;
        arg0->col_w = 0;
        arg0->col_d = 0;
        arg0->col_rad_x = 0;
        arg0->col_rad_z = 0;
        arg0->anim_state = 0;
        arg0->invuln_timer |= 0x80;
        arg0->flags = (arg0->flags & 0xF3FFFFFF) | 0x04000000;
        arg0->ai_flags = (arg0->ai_flags & ~4) | 2;
        arg0->flags |= 8;
        skelanim_step_euler_keyframe(arg0, arg0->crawl_anim_a, arg0->crawl_anim_b, 0x100);
    }
    shadow_alloc_slot(&arg0->shadow_slot, 0, 0x02580190, 0, &arg0->parts[0].world_x);

    if (arg0->actor_id == 0x12) {
        if (actor_rand_u8() & 1) {
            shadow_post_render_noop(&arg0->parts[8].tex_slot, arg0->tex_page_base + 2, 0, arg0->clut_base + 0x1E2);
        }
        if (!(actor_rand_u8() & 1)) {
            p = arg0->parts;
            shadow_post_render_noop(&p->tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[16].tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[1].tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[2].tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[3].tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[4].tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[5].tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[6].tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[7].tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[9].tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[10].tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[11].tex_slot, arg0->tex_page_base + 2, 0, arg0->clut_base + 0x1E2);
            shadow_post_render_noop(&arg0->parts[12].tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[13].tex_slot, arg0->tex_page_base + 3, 0, arg0->clut_base + 0x1E3);
            shadow_post_render_noop(&arg0->parts[14].tex_slot, arg0->tex_page_base + 2, 0, arg0->clut_base + 0x1E2);
        }
    }
    if (arg0->actor_id == 0x1F) {
        if (!(arg0->tex_variant_flg & 0xC0)) {
            s32 r1 = actor_rand_u8();
            s32 r2 = actor_rand_u8();
            var_s3 = ((r1 & 0xFF) + ((r2 & 0xFF) << (actor_rand_u8() & 3))) % 3;
        }
        if (arg0->tex_variant_flg & 0x3F) {
            var_s3 = (arg0->tex_variant_flg & 0x3F) - 1;
        }
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[0], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[1], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[2], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[3], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[4], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[5], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[6], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[7], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[9], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[10], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[12], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[13], var_s3);
        t64rq_bind_secondary_tex_variant(arg0, &arg0->parts[16], var_s3);
    }
    if (arg0->attr_flags & 0x80) {
        zombie_apply_burn_fx(arg0);
    }
    arg0->parts[15].flags = 0;
    arg0->parts[16].flags = 0;
    g_game_state.em_pl_bite_tbl[arg0->actor_id - 0x10] = (void *)zombie_pl_bite_dispatch;
    g_game_state.em_pl_death_tbl[arg0->actor_id - 0x10] = (void *)zombie_pl_death_dispatch;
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

void zombie_idle_check(ZombieIdleCheckActor *arg0) {
    extern s32 actor_calc_turn_step_xz(ZombieIdleCheckActor *, s32, s32, s32);
    extern s32 actor_rand_u8(void);
    extern ZombieIdleGameState g_game_state;

    u32 dist;
    s32 r1;
    s16 r1_b;
    s32 r2;

    dist = arg0->dist_to_player;
    r1 = actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x400);
    r2 = actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x320);
    r1_b = r1;
    if (dist < 0x1388U && (s16)r1 == 0 && (arg0->sight_flags & 0x800)) {
        arg0->state_word = 0x01010000;
    }
    if (dist < 0xBB8U && (s16)r2 != 0 && (g_game_state.player_action_flg & 0x15) && (arg0->sight_flags & 0x800) && !(actor_rand_u8() & 1)) {
        arg0->state_word = 0x010C0000;
    }
    if (dist < 0x7D0U && r1_b != 0 && (arg0->sight_flags & 0x800) && (g_game_state.player_action_flg & 0x17) && (actor_rand_u8() & 1)) {
        arg0->state_word = 0x010C0000;
    }
}

enum ZombieIdleStep {
    ZOMBIE_IDLE_STAND_INIT  = 0,
    ZOMBIE_IDLE_STAND_WAIT  = 1,
    ZOMBIE_IDLE_WANDER_INIT = 2,
    ZOMBIE_IDLE_WANDER_WALK = 3
};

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
    case ZOMBIE_IDLE_STAND_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((actor_rand_u8() & 0x1F) << 0x10) + 0xF00);
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((actor_rand_u8() & 0xFF) + 0x96);
        (*(s16 *)((s8 *)(arg0) + (0x1F6))) = (u16) ((actor_rand_u8() & 0xFF) + 0x12C);

    case ZOMBIE_IDLE_STAND_WAIT:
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
    case ZOMBIE_IDLE_WANDER_INIT:
        (*(u8 *)((s8 *)(arg0) + (6))) = 3U;
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = (s32) (((*(u8 *)((s8 *)(arg0) + (0x2B4))) << 0x18) + 0xF00);
        (*(s16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((actor_rand_u8() & 0xFF) + 0x96);
        (*(s8 *)((s8 *)(arg0) + (0x2D1))) = blk_path_pick_random_zone();
        (*(s16 *)((s8 *)(arg0) + (0x2B6))) = (u16) ((*(s16 *)((s8 *)(arg0) + (0x2B6))) | 0x400);

    case ZOMBIE_IDLE_WANDER_WALK:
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

void zombie_walk_check(ZombieWalkCheckActor *arg0) {
    extern s16 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s32);
    extern u32 actor_rand_u8(void);
    extern ZombieWalkCheckGameState g_game_state;
    extern s32 g_player_pos;

    u32 dist = arg0->dist_to_player;
    s16 r1;
    s16 r2;

    r1 = actor_calc_turn_step_xz(arg0, g_game_state.player_block.player_pos_x, g_game_state.player_block.player_pos_z, 0x400);
    r2 = actor_calc_turn_step_xz(arg0, g_game_state.player_block.player_pos_x, g_game_state.player_block.player_pos_z, 0x200);
    actor_calc_turn_step_xz(arg0, g_game_state.player_block.player_pos_x, g_game_state.player_block.player_pos_z, 0x514);
    if (arg0->chase_cooldown == 0) {
        if ((arg0->partner_dist_flags & 0xC0000000) && (arg0->partner_dist_flags & 0x3FFFFFFF) < 0x7D0U && actor_calc_turn_step_yaw(arg0, arg0->partner_yaw, 0x100) == 0) {
            arg0->state_word = 0x010E0000;
            return;
        }
        if (arg0->chase_cooldown == 0 && r2 == 0 && dist < 0x7D0U && arg0->floor_idx != g_game_state.player_block.player_floor_idx && g_game_state.player_block.player_invuln_flg == 0) {
            arg0->state_word = 0x010E0000;
        }
    }
    if (arg0->path_flags & 0xC000) {
        if (arg0->move_flags & 1) {
            arg0->state_word = 0x010A0000;
        }
    }
    if (dist < 0xDACU && r1 != 0) {
        if ((g_game_state.player_block.player_action_flg & 0x15) && !(actor_rand_u8() & 3)) {
            arg0->state_word = 0x010C0000;
        }
    }
    if (dist < 0x9C4U && r1 != 0) {
        if ((g_game_state.player_block.player_action_flg & 0x17) && !(actor_rand_u8() & 1)) {
            arg0->state_word = 0x010C0000;
        }
    }
    if (g_game_state.player_block.player_char_id != 0xF) {
        if (dist < 0x4B0U && !(g_game_state.player_block.player_invuln_flg & 0x80)) {
            if (arg0->floor_idx == g_game_state.player_block.player_floor_idx) {
                if (!(arg0->ai_flags & 0x20) && actor_is_outside_yaw_cone(&arg0->pos_x, &g_player_pos, arg0->cdir_y + 0x100, 0x100) == 0) {
                    arg0->state_word = 0x01030000;
                    g_game_state.player_block.player_invuln_flg |= 0x80;
                }
                if (!(arg0->ai_flags & 0x40) && actor_is_outside_yaw_cone(&arg0->pos_x, &g_player_pos, arg0->cdir_y - 0x100, 0x100) == 0) {
                    arg0->state_word = 0x01030000;
                    g_game_state.player_block.player_invuln_flg |= 0x80;
                }
            }
        }
    } else if (arg0->chase_cooldown == 0 && r2 == 0 && dist < 0x7D0U && g_game_state.player_block.player_invuln_flg == 0) {
        arg0->state_word = 0x010E0000;
    }
    if (g_game_state.player_block.player_water_flg == -0x8000 && r2 == 0 && dist < 0x3E8U) {
        arg0->state_word = 0x01080600;
        arg0->attr_flags |= 0x4000;
    }
}

enum ZombieWalkStep {
    ZOMBIE_WALK_INIT = 0,
    ZOMBIE_WALK_STEP = 1
};

void zombie_walk_update(ZombieWalkUpdateActor *arg0) {
    extern void actor_apply_local_vel_xz(ZombieWalkUpdateActor *, s32);
    extern void actor_turn_toward_xz(ZombieWalkUpdateActor *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(ZombieWalkUpdateActor *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(ZombieWalkUpdateActor *, s32, s32, s32);
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, ZombieWalkUpdateActor *);
    extern void skelanim_step_euler_keyframe(ZombieWalkUpdateActor *, s32, s32, s32);
    extern void skelanim_advance_frame_only(ZombieWalkUpdateActor *, s32);
    extern ZombieWalkUpdateGameState g_game_state;

    s16 rot;

    switch (arg0->state.b.r2) {
    case ZOMBIE_WALK_INIT:
        arg0->state.b.r2 = 1;
        arg0->anim_state.w = (arg0->walk_anim_base << 0x18) + 0xF00;
        arg0->sway_idx = (actor_rand_u8() & 0xF) * 2;
        arg0->timer_a = (actor_rand_u8() & 0xFF) + (k_zombie_walk_sway_tbl[arg0->sway_idx] & 0x7FFF);
        arg0->sway_timer = (actor_rand_u8() & 0x1F) + 0x1E;
        actor_extract_anim_root_delta(arg0, arg0->anim_ptr_a, arg0->anim_ptr_b, 0);
        arg0->anim_state.b.b1 = actor_rand_u8() & 0x1F;
        actor_extract_anim_root_delta(arg0, arg0->anim_ptr_a, arg0->anim_ptr_b, 0);
        arg0->timer_b = ((actor_rand_u8() & 0xFF) >> 3) + 0x64;
    case ZOMBIE_WALK_STEP:
        if (--arg0->timer_a == -1) {
            if (++arg0->sway_idx >= 0x20) {
                arg0->sway_idx = 0;
            }
            arg0->timer_a = (actor_rand_u8() & 0x1F) + (k_zombie_walk_sway_tbl[arg0->sway_idx] & 0x7FFF);
            arg0->cdir_y = (s16)(arg0->cdir_y - 0x10) + ((s32)(actor_rand_u8() & 1) << 5);
        }
        if (arg0->dist_to_player >= 0x1389U) {
            rot = 8 - ((k_zombie_walk_sway_tbl[arg0->sway_idx] >> 0xF) * 0x10);
        } else {
            rot = 8;
        }
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, rot);
        if (--arg0->sway_timer == -1) {
            arg0->sway_timer = (actor_rand_u8() & 0xF) + 0x1E;
            actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x10);
            if (arg0->voice_cooldown == 0) {
                if (!(actor_rand_u8() & 0x1F)) {
                    sndmgr_queue_actor_sfx(0xA, arg0);
                    arg0->voice_cooldown = 0x96;
                } else if (!(actor_rand_u8() & 0x1F)) {
                    sndmgr_queue_actor_sfx(0xB, arg0);
                    arg0->voice_cooldown = 0x96;
                }
            }
        }
        if (arg0->dist_to_player < 0xBB8U) {
            actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x10);
        }
        actor_extract_anim_root_delta(arg0, arg0->anim_ptr_a, arg0->anim_ptr_b, 0);
        skelanim_step_euler_keyframe(arg0, arg0->anim_ptr_a, arg0->anim_ptr_b, 0x100);
        if ((arg0->attr_flags & 0x80) || (arg0->ai_flags & 0x8000)) {
            if ((u8)(arg0->anim_state.b.b1 % 3) == 2) {
                zombie_play_walk_se(arg0);
                actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 8);
                skelanim_advance_frame_only(arg0, arg0->anim_ptr_b);
            }
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (--arg0->timer_b == 0) {
            arg0->timer_b = ((actor_rand_u8() & 0xFF) >> 3) + 0x64;
            if (!(actor_rand_u8() & 3) && arg0->dist_to_player < 0x1388U) {
                arg0->state.w = 0x01020000;
            }
        }
        if ((arg0->attr_flags & 0x80) || (arg0->ai_flags & 0x1000)) {
            if (!(arg0->tick_counter & 7) && (arg0->ai_flags & 0x800)) {
                u32 r = actor_rand_u8();
                arg0->cdir_y = (s16)(arg0->cdir_y + 0x40) - ((((s32)(r & 0xFF) >> (actor_rand_u8() & 3)) & 1) << 7);
                if (--arg0->hp < 0) {
                    arg0->state.w = 0x030A0000;
                    if (arg0->ai_flags & 0x1000) {
                        arg0->state.w = 0x030B0000;
                    }
                    arg0->dmg_zone = 4;
                    arg0->invuln_timer |= 0x80;
                    arg0->ai_flags |= 0x2000;
                    return;
                }
            }
            if (arg0->ai_flags & 0x1000) {
                arg0->cdir_y -= ((actor_rand_u8() & 0xFF) >> 1) - 0x40;
            }
        }
        if (arg0->dist_to_player < 0x7D0U) {
            if (actor_calc_turn_step_xz(arg0, g_game_state.player_block.player_pos_x, g_game_state.player_block.player_pos_z, 0x200) == 0 &&
                !(g_game_state.player_block.player_invuln_flg & 0x80)) {
                arg0->state.w = 0x01020000;
            }
        }
        if ((g_game_state.player_block.player_action_flg & 4) && arg0->dist_to_player < 0x9C4U) {
            if (actor_calc_turn_step_xz(arg0, g_game_state.player_block.player_pos_x, g_game_state.player_block.player_pos_z, 0x52C) == 0) {
                arg0->state.w = 0x01020000;
            }
        }
        break;
    }
}

void zombie_lunge_walk_check(ZombieLungeCheckActor *arg0) {
    extern s16 actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s32);
    extern u32 actor_rand_u8(void);
    extern ZombieLungeCheckGameState g_game_state;
    extern s32 g_player_pos;

    u32 dist = arg0->dist_to_player;
    s16 r1;
    s16 r2;

    r1 = actor_calc_turn_step_xz(arg0, g_game_state.player_block.player_pos_x, g_game_state.player_block.player_pos_z, 0x400);
    r2 = actor_calc_turn_step_xz(arg0, g_game_state.player_block.player_pos_x, g_game_state.player_block.player_pos_z, 0x200);
    actor_calc_turn_step_xz(arg0, g_game_state.player_block.player_pos_x, g_game_state.player_block.player_pos_z, 0x514);
    if (arg0->chase_cooldown == 0) {
        if ((arg0->partner_dist_flags & 0xC0000000) && (arg0->partner_dist_flags & 0x3FFFFFFF) < 0x7D0U && actor_calc_turn_step_yaw(arg0, arg0->partner_yaw, 0x100) == 0) {
            arg0->state_word = 0x010E0000;
            return;
        }
        if (arg0->chase_cooldown == 0 && r2 == 0 && dist < 0x7D0U && arg0->floor_idx != g_game_state.player_block.player_floor_idx && g_game_state.player_block.player_invuln_flg == 0) {
            arg0->state_word = 0x010E0000;
        }
    }
    if (arg0->path_flags & 0xC000) {
        if (arg0->move_flags & 1) {
            arg0->state_word = 0x010A0000;
        }
    }
    if (dist < 0xBB8U && r1 != 0) {
        if ((g_game_state.player_block.player_action_flg & 0x17) && !(actor_rand_u8() & 1)) {
            arg0->state_word = 0x010C0000;
        }
    }
    if (g_game_state.player_block.player_char_id != 0xF) {
        if (dist < 0x4B0U && !(g_game_state.player_block.player_invuln_flg & 0x80)) {
            if (arg0->floor_idx == g_game_state.player_block.player_floor_idx) {
                if (!(arg0->ai_flags & 0x20) && actor_is_outside_yaw_cone(&arg0->pos_x, &g_player_pos, arg0->cdir_y + 0x100, 0x100) == 0) {
                    arg0->state_word = 0x01030000;
                    g_game_state.player_block.player_invuln_flg |= 0x80;
                }
                if (!(arg0->ai_flags & 0x40) && actor_is_outside_yaw_cone(&arg0->pos_x, &g_player_pos, arg0->cdir_y - 0x100, 0x100) == 0) {
                    arg0->state_word = 0x01030000;
                    g_game_state.player_block.player_invuln_flg |= 0x80;
                }
            }
        }
    } else if (arg0->chase_cooldown == 0 && r2 == 0 && dist < 0x7D0U && g_game_state.player_block.player_invuln_flg == 0) {
        arg0->state_word = 0x010E0000;
    }
    if (g_game_state.player_block.player_water_flg == -0x8000 && r2 == 0 && dist < 0x3E8U) {
        arg0->state_word = 0x01080600;
        arg0->attr_flags |= 0x4000;
    }
}

enum ZombieLungeStep {
    ZOMBIE_LUNGE_INIT = 0,
    ZOMBIE_LUNGE_STEP = 1
};

void zombie_lunge_walk_update(ZombieActionWork *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_turn_toward_xz();
    extern s32 actor_calc_turn_step_xz();
    extern s32 actor_extract_anim_root_delta();
    extern u32 actor_rand_u8(void);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern s32 skelanim_advance_frame_only();
    extern ZombieLungeGameState g_game_state;

    switch (arg0->state.b.sub) {
    case ZOMBIE_LUNGE_INIT:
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
    case ZOMBIE_LUNGE_STEP:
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
        if ((--arg0->timer_a == -1) || (g_game_state.player_invuln_flg & 0x80)) {
            arg0->state.w = 0x01010000;
        }
        if ((arg0->dist_to_player > 0x1388U) || (actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x400) != 0)) {
            if (arg0->timer_a < 0x78) {
                arg0->state.w = 0x01010000;
            }
        }
        break;
    }
}

void zombie_grab_check(void) {

}

enum ZombieGrabStep {
    ZOMBIE_GRAB_LATCH_INIT      = 0,
    ZOMBIE_GRAB_LATCH_ANIM      = 1,
    ZOMBIE_GRAB_BITE_INIT       = 2,
    ZOMBIE_GRAB_BITE_LOOP       = 3,
    ZOMBIE_GRAB_RELEASE_INIT    = 4,
    ZOMBIE_GRAB_RELEASE_ANIM    = 5,
    ZOMBIE_GRAB_HEAD_STOMP_DIE  = 6,
    ZOMBIE_GRAB_SHOVE_BACK_INIT = 7,
    ZOMBIE_GRAB_SHOVE_BACK_STEP = 8,
    ZOMBIE_GRAB_END_TO_IDLE     = 9
};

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
    extern ZombieGrabGameState g_game_state;
    extern ZombiePlayerActorRef g_player_actor;

    ZombieGrabAnimTable tbl1 = k_zombie_grab_anim_tbl;
    SVECTOR sv;
    s32 pad[8];
    ZombieGrabAnimTable tbl2 = k_zombie_grab_bite_anim_tbl;
    s32 idx;

    idx = arg0->attr_flags & 1;
    if (arg0->actor_id == 0x17 || arg0->actor_id == 0x11) {
        idx += 2;
    }

    switch (arg0->state.b.sub) {
    case ZOMBIE_GRAB_LATCH_INIT:
        arg0->anim_state.w = (tbl1.v[idx][0] << 24) + 0xF00;
        arg0->state.b.sub = 1;
        actor_turn_toward_xz(arg0, g_game_state.player_block.player_pos_x, g_game_state.player_block.player_pos_z, 0x800);
        g_game_state.player_block.player_grabber_actor = arg0;
        actor_sync_grapple_origin(&g_player_actor, arg1, arg2, 0);
        g_player_state_word = (actor_same_facing_hemi(arg0, &g_player_actor) << 16) | 0x05000000;
        if (idx & 1) {
            g_game_state.player_block.player_routine_1 += 2;
        }
        g_game_state.player_block.player_grapple_anim_a = arg0->grapple_anim_a;
        g_game_state.player_block.player_grapple_anim_b = arg0->grapple_anim_b;
        g_game_state.player_block.player_invuln_flg |= 0x80;
        arg0->invuln_timer = 0xF;
        arg0->flags |= 0x1000;
        g_game_state.player_block.player_be_flg |= 0x1000;
        if (arg0->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xA : 0xB, arg0);
            arg0->voice_cooldown = 0x96;
        }
        pad_rumble_add_ramp(0x14, 0, 0xFA, 0);
        /* fallthrough */
    case ZOMBIE_GRAB_LATCH_ANIM:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        arg0->state.b.sub += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case ZOMBIE_GRAB_BITE_INIT:
        arg0->anim_state.w = (tbl1.v[idx][0] + 1) << 24;
        arg0->state.b.sub = 3;
        arg0->timer_a = 0x94;
        /* fallthrough */
    case ZOMBIE_GRAB_BITE_LOOP:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        {
            s32 d = (actor_check_struggle_input() * 5) + 2;
            arg0->timer_a -= d;
        }
        if (arg0->timer_a < 0) {
            arg0->state.b.sub = 4;
            g_game_state.player_block.player_routine_2 = 4;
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
                g_game_state.player_block.player_routine_2 = 4;
                g_game_state.player_block.player_bite_escaped = 1;
            }
            if (res & 2) {
                arg0->state.u = 0x01060000;
                g_player_actor.state_word = (actor_same_facing_hemi(arg0, &g_player_actor) << 16) | 0x06000000;
                g_game_state.player_block.difficulty_flg |= 0x100;
            }
        }
        break;
    case ZOMBIE_GRAB_RELEASE_INIT:
        arg0->anim_state.w = ((tbl1.v[idx][0] + 2) << 24) + 0x700;
        arg0->state.b.sub = 5;
        arg0->timer_a = 0;
        arg0->sway_timer = 0;
        pad_rumble_add_large(4, 0xFA, 0xA);
        /* fallthrough */
    case ZOMBIE_GRAB_RELEASE_ANIM:
        if ((g_game_state.sys_block.gore_config_flg & 8) && !(arg0->ai_flags & 0x60) && arg0->anim_state.b.frame == 3 && !(idx & 1)) {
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
            if ((!(g_game_state.player_block.player_char_id & 1) && g_game_state.player_block.player_char_id < 0xC) || g_game_state.player_block.player_char_id == 0xC || g_game_state.player_block.player_char_id == 0xD) {
                if (arg0->anim_state.b.frame == 0x16) {
                    ZombiePartSlot *p = arg0->parts;
                    u32 flags = p[8].flags;
                    ZombiePartSlot *part = &p[8];
                    if (g_game_state.sys_block.gore_config_flg & 8) {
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
                    if (g_game_state.sys_block.gore_config_flg & 8) {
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
    case ZOMBIE_GRAB_HEAD_STOMP_DIE:
        arg0->state.u = 0x07000000;
        arg0->hp = -1;
        arg0->ai_flags &= ~4;
        arg0->flags = (arg0->flags & 0xF3FFFFFF) | 0x04000000;
        arg0->invuln_timer |= 0x80;
        break;
    case ZOMBIE_GRAB_SHOVE_BACK_INIT:
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        arg0->state.b.sub = 8;
        /* fallthrough */
    case ZOMBIE_GRAB_SHOVE_BACK_STEP:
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
            ZombieActionWork *e = g_game_state.player_block.enemy_slots[arg0->col_slot];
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
    case ZOMBIE_GRAB_END_TO_IDLE:
        arg0->state.u = 0x01000000;
        break;
    }
}

void zombie_crawl_check(ZombieCrawlCheckActor *arg0) {
    extern void actor_calc_turn_step_xz(void *, s32, s32, s32);
    extern s32 actor_is_outside_yaw_cone(void *, void *, s32, s32);
    extern ZombieCrawlCheckGameState g_game_state;
    extern s32 g_player_pos;

    u32 dist = arg0->dist_to_player;

    actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x400);
    actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x100);
    if (dist < 1300) {
        if (!(g_game_state.player_invuln_flg & 0x80)) {
            if (arg0->floor_idx == g_game_state.player_floor_idx) {
                if (!(arg0->ai_flags & 0x20) && actor_is_outside_yaw_cone(&arg0->pos_x, &g_player_pos, (s16)(arg0->cdir_y + 0x100), 0x100) == 0) {
                    arg0->state_word = 0x01010000;
                    g_game_state.player_invuln_flg |= 0x80;
                }
                if (!(arg0->ai_flags & 0x40) && actor_is_outside_yaw_cone(&arg0->pos_x, &g_player_pos, (s16)(arg0->cdir_y - 0x100), 0x100) == 0) {
                    arg0->state_word = 0x01010000;
                    g_game_state.player_invuln_flg |= 0x80;
                }
            }
        }
    }
}

enum ZombieCrawlStep {
    ZOMBIE_CRAWL_INIT = 0,
    ZOMBIE_CRAWL_STEP = 1
};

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
    case ZOMBIE_CRAWL_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x05000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(u16 *)((s8 *)(arg0) + (0x1F4))) = (u16) ((actor_rand_u8() & 7) + 7);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        (*(s8 *)((s8 *)(arg0) + (0x1E9))) = (s8) (actor_rand_u8() & 0xF);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);

    case ZOMBIE_CRAWL_STEP:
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

enum ZombieKnockdownStep {
    ZOMBIE_KNOCKDOWN_FALL_INIT    = 0,
    ZOMBIE_KNOCKDOWN_FALL_ANIM    = 1,
    ZOMBIE_KNOCKDOWN_DOWN_INIT    = 2,
    ZOMBIE_KNOCKDOWN_DOWN_WAIT    = 3,
    ZOMBIE_KNOCKDOWN_PAUSE_INIT   = 4,
    ZOMBIE_KNOCKDOWN_PAUSE_WAIT   = 5,
    ZOMBIE_KNOCKDOWN_RISE_INIT    = 6,
    ZOMBIE_KNOCKDOWN_RISE_ANIM    = 7,
    ZOMBIE_KNOCKDOWN_RECOVER_WALK = 8
};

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
    case ZOMBIE_KNOCKDOWN_FALL_INIT:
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
    case ZOMBIE_KNOCKDOWN_FALL_ANIM:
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
    case ZOMBIE_KNOCKDOWN_DOWN_INIT:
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
    case ZOMBIE_KNOCKDOWN_DOWN_WAIT:
        if (arg0->vel_x == 0) {
            arg0->state.b.sub += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        }
        arg0->timer_b -= 1;
        if (arg0->timer_b == -1) {
            arg0->state.b.sub = 6;
        }
        break;
    case ZOMBIE_KNOCKDOWN_PAUSE_INIT:
        arg0->timer_a = (actor_rand_u8() & 0xF) + 3;
        arg0->state.b.sub = 5;
    case ZOMBIE_KNOCKDOWN_PAUSE_WAIT:
        arg0->timer_a -= 1;
        if (arg0->timer_a == -1) {
            arg0->state.b.sub = 3;
        }
        arg0->timer_b -= 1;
        if (arg0->timer_b == -1) {
            arg0->state.b.sub = 6;
        }
        break;
    case ZOMBIE_KNOCKDOWN_RISE_INIT:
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
    case ZOMBIE_KNOCKDOWN_RISE_ANIM:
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
    case ZOMBIE_KNOCKDOWN_RECOVER_WALK:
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

enum ZombiePlayDeadStep {
    ZOMBIE_PLAY_DEAD_POSE_INIT = 0,
    ZOMBIE_PLAY_DEAD_LIE_WAIT  = 1,
    ZOMBIE_PLAY_DEAD_RISE_INIT = 2,
    ZOMBIE_PLAY_DEAD_RISE_ANIM = 3,
    ZOMBIE_PLAY_DEAD_WAKE_WALK = 4
};

void zombie_play_dead_update(ZombiePlayDeadActor *arg0, s32 arg1, s32 arg2) {
    extern u32 actor_rand_u8(void);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    switch (arg0->routine.b.r2) {
    case ZOMBIE_PLAY_DEAD_POSE_INIT:
        arg0->anim_state = 0x17000000;
        if (arg0->ai_flags & 4) {
            arg0->anim_state = 0x16000000;
        }
        skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        arg0->routine.b.r2 = 1;
        arg0->invuln_timer |= 0x80;
        arg0->room_flags |= 1;
    case ZOMBIE_PLAY_DEAD_LIE_WAIT:
        if (!(arg0->attr_flags & 0x4000)) {
            arg0->routine.b.r2 = 2;
        }
        break;
    case ZOMBIE_PLAY_DEAD_RISE_INIT:
        arg0->anim_state = ((actor_rand_u8() & 0xF) << 16) + 0x08000F00;
        if (arg0->ai_flags & 4) {
            arg0->anim_state = ((actor_rand_u8() & 0xF) << 16) + 0x09000F00;
        }
        arg0->routine.b.r2 = 3;
        if (arg0->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : ((actor_rand_u8() & 1) ? 0xB : 0xA), arg0);
            arg0->voice_cooldown = 0x96;
        }
    case ZOMBIE_PLAY_DEAD_RISE_ANIM:
        arg0->routine.b.r2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case ZOMBIE_PLAY_DEAD_WAKE_WALK:
        arg0->routine.w = 0x01010000;
        arg0->invuln_timer &= 0x7F;
        arg0->flags |= 0x0C000000;
        arg0->room_flags &= 0xFE;
        break;
    }
}

void zombie_bite_release_check(void) {

}

enum ZombieBiteReleaseStep {
    ZOMBIE_BITE_RELEASE_INIT = 0,
    ZOMBIE_BITE_RELEASE_ANIM = 1,
    ZOMBIE_BITE_RELEASE_DONE = 2
};

void zombie_bite_release_update(void *arg0, s32 arg1, s32 arg2) {
    extern s32 actor_sync_grapple_origin();
    extern s32 actor_apply_grapple_offset();
    extern s32 actor_rand_u8(void);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern s32 g_player_actor;

    switch (*(u8 *)((s8 *)arg0 + 6)) {
    case ZOMBIE_BITE_RELEASE_INIT:
        *(s32 *)((s8 *)arg0 + 0x1E8) = 0x18000F00;
        *(u8 *)((s8 *)arg0 + 6) = 1;
        actor_sync_grapple_origin(&g_player_actor, arg1, arg2, 0);
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 10 : 11, arg0);
        *(u8 *)((s8 *)arg0 + 0x26F) |= 0x80;
    case ZOMBIE_BITE_RELEASE_ANIM:
        actor_apply_grapple_offset(arg0, arg1, arg2, 0);
        *(u8 *)((s8 *)arg0 + 6) += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case ZOMBIE_BITE_RELEASE_DONE:
        *(s32 *)((s8 *)arg0 + 4) = 0x01080000;
        *(u16 *)((s8 *)arg0 + 0x1AA) |= 0x4000;
        break;
    }
}

void zombie_crawl_ambush_check(void *arg0) {
    extern s32 actor_calc_turn_step_xz();
    extern ZombieAmbushGameState g_game_state;

    u32 temp_s2;

    temp_s2 = *(u32 *)((s8 *)arg0 + 0x28C);
    actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x400);
    if (((s16)actor_calc_turn_step_xz(arg0, g_game_state.player_pos_x, g_game_state.player_pos_z, 0x200) == 0)
        && (temp_s2 < 0x514U)
        && !(g_game_state.player_invuln_flg & 0x80)
        && (*(u16 *)((s8 *)arg0 + 0x1F0) & 0x800)
        && (*(u8 *)((s8 *)arg0 + 0x1A2) == g_game_state.player_floor_idx)) {
        *(s32 *)((s8 *)arg0 + 4) = 0x01010000;
        g_game_state.player_invuln_flg |= 0x80;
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
