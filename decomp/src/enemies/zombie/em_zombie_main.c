/* enemies/zombie/em_zombie_main.c (27 TUs, profile=gcc281_o2_asn64) */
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
    ZombieWorkHeader *partner_actor;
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
    u8 pad1EC[4];
    u16 sight_flags;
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
    u8 pad13C[0x66];
    u8 floor_idx;
    u8 pad1A3;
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
    u8 pad1EC[4];
    u16 sight_flags;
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
    s8 path_zone_id;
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
extern void (*k_zombie_ai_mode_tbl[])(void);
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

extern u8 g_game_state[];
extern u8 g_player_actor[];
extern ZombiePosBox g_player_pos;
extern void actor_apply_grapple_offset(void *, s32, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s32);
extern s32 actor_rand_u8(void);
extern void actor_sync_grapple_origin(void *, s32, s32, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void esp_spawn_basic(s32, s32, void *, void *);
extern void skelanim_advance_frame_only(void *, s32);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void zombie_update(ZombieUpdateActor *actor) {
    s32 pad[2];
    ZombiePosBox *tgt = &g_player_pos;

    if (((ZombieUpdateGameState *)g_game_state)->partner_active_flg & 0x10000000) {
        if ((actor->partner_dist_flags & 0xC0000000) == 0x40000000) {
            tgt = &((ZombieUpdateGameState *)g_game_state)->partner_actor->pos_box;
        }
        if ((u8)blk_path_find_zone_at_pos(tgt->pos_x_lo, tgt->pos_z_lo) == 0xFF) {
            tgt = &g_player_pos;
        }
    }

    blk_path_update_enemy_route(actor, tgt, actor->path_zone_id, 0);
    if (((ZombieUpdateGameState *)g_game_state)->game_status_flg & 0x20000000) {
        return;
    }

    if ((actor->attr_flags & 1) || (actor->ai_flags & 2)) {
        actor->flags |= 0x04000000;
    }

    if ((actor->flags & 0x0C000000) == 0x04000000) {
        u16 w;
        actor->flags |= 0x04000000;
        w = ((ZombieUpdateGameState *)g_game_state)->player_weapon_id & 0xFFF;
        if (w != 0xE && w != 0x12) {
            if ((((ZombieUpdateGameState *)g_game_state)->player_aim_flg & 0x8000) && (((ZombieUpdateGameState *)g_game_state)->player_pos_y - 0x5DC < actor->pos_y)) {
                actor->flags &= ~0x04000000;
            }
            if ((((ZombieUpdateGameState *)g_game_state)->player_aim_flg & 0x4000) && (((ZombieUpdateGameState *)g_game_state)->player_pos_y - 0x3E8 < actor->pos_y)) {
                actor->flags &= ~0x04000000;
            }
        }
    }

    if (actor->voice_cooldown != 0) {
        actor->voice_cooldown--;
    }
    if (actor->chase_cooldown != 0) {
        actor->chase_cooldown--;
    }
    if (actor->invuln_timer & 0x7F) {
        actor->invuln_timer--;
    }
    if (actor->alert_timer != 0) {
        actor->alert_timer--;
        ((ZombieUpdateGameState *)g_game_state)->room_alert_flg |= 0x100;
    }

    k_zombie_main_state_tbl[actor->routine.b.r0](actor, actor->main_anim_a, actor->main_anim_b);
    zombie_update_severed_arm(actor);

    actor->target_actor = (s32 *)g_player_actor;
    actor->tick_counter++;
    actor->room_flags &= ~2;
    if ((actor->attr_flags & 0x4000) || (actor->ai_flags & 0x200)) {
        actor->room_flags |= 2;
    }

    ik_update_head_yaw_only(actor, actor->cdir_y);
    zombie_update_crawl_blood(actor, actor->main_anim_a, actor->main_anim_b);

    if (actor->water_height != 0 && ((ZombieUpdateGameState *)g_game_state)->player_water_flg >= 0) {
        if (actor->parts->world_y - 0x1F4 < actor->water_height && (actor->anim_frame & 0xF) == 1 && actor->vel_x >= 0xB) {
            zombie_spawn_water_splash(actor);
        }
        if ((*actor->anim_event_ptr & 0xF8000000) == 0x08000000) {
            zombie_spawn_water_splash(actor);
        }
        if ((*actor->anim_event_ptr & 0xF8000000) == 0x48000000) {
            zombie_spawn_water_splash(actor);
        }
    }

    zombie_update_severed_head(actor);
    actor->prev_state_word = actor->routine.w;
    actor_trigger_anim_sfx(actor);
    col_resolve_actor_all(actor);
    col_check_actor_bg(actor, 0x400);
}

void zombie_init(ZombieInitActor *actor, s32 anim_hdr, s32 anim_data) {
    s32 pad_sp[2];
    ZombieGaitTable tbl = k_zombie_init_gait_tbl;
    s32 tex_variant;
    ZombieInitPart *p;

    actor->state_word = 0x01000000;
    actor->ofs_z = 0;
    actor->ofs_y = 0;
    actor->ofs_x = 0;
    actor->invuln_timer = 0;
    actor->hp = k_zombie_hp_normal_tbl[((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 0xF];
    if (((ZombieInitGameState *)g_game_state)->difficulty_flg & 0x20) {
        actor->hp = k_zombie_hp_easy_tbl[((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 0xF];
    }
    if (!(((ZombieInitGameState *)g_game_state)->difficulty_flg & 0x20) && ((ZombieInitGameState *)g_game_state)->stage_no < 4) {
        actor->hp += 15;
    }
    p = &actor->parts[8];
    actor->neck_bone_a = 13;
    actor->neck_bone_b = 13;
    actor->neck_bone_c = 13;
    actor->head_part_idx = 8;
    actor->room_flags = 0;
    p->col_ofs_y = 0x60;
    p->col_w = 0x60;
    p->col_d = 0x200;
    p->col_ofs_x = 0;
    p->col_ofs_z = 0;
    p->col_h = 0x138;

    actor->walk_anim_base = tbl.b[((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 7];
    actor->ai_flags = 0;
    actor->ai_sub_state = 0;
    actor->fall_sub_a = 0;
    actor->fall_sub_b = (actor_rand_u8() & 0xF) + 0x10;
    actor->alert_timer = 0;
    actor->ai_counter = 0;
    actor->tick_counter = 0;
    actor->voice_cooldown = 0;
    actor->dismember_extra_a = 0;
    actor->dismember_extra_b = 0;
    actor->dismember_flag = 0;

    if (actor->actor_id == 0x11) {
        actor->hp = 250;
        actor->ai_flags |= 0x8000;
    }
    if ((((actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) % 3) == 0) {
        actor->ai_flags |= 0x8000;
        actor->fall_sub_b = (actor_rand_u8() & 0xF) + 0x20;
    }

    actor->col_ofs_y = -1500;
    actor->col_w = 500;
    actor->col_d = 500;
    actor->col_h = 1500;
    actor->col_rad_x = 500;
    actor->col_rad_z = 500;
    actor->attack_power = 500;
    actor->active_flg = 1;
    actor->col_ofs_x = 0;
    actor->col_ofs_z = 0;
    actor->flags |= 0x0C000000;

    if (actor->actor_id == 0x13) {
        actor->scale_y = 0xE66;
    }
    if (actor->actor_id == 0x1E) {
        actor->scale_y = 0xE66;
    }
    actor->anim_state = 0x01000000;
    if ((actor->attr_flags & 0x3F) == 2) {
        actor->anim_state = 0x16000000;
        actor->state_word = 0x01070000;
        actor->ai_flags |= 4;
    }
    if ((actor->attr_flags & 0x3F) == 4) {
        actor->anim_state = 0x17000000;
        actor->state_word = 0x01070000;
    }
    if ((actor->attr_flags & 0x3F) == 5) {
        actor->anim_state = 0x16000000;
        actor->state_word = 0x01070000;
        actor->attr_flags = 0x4002;
        actor->hp = -1;
        actor->ai_flags |= 4;
        actor->parts[8].flags |= 0x4000;
    }
    if ((actor->attr_flags & 0x3F) == 7) {
        actor->anim_state = 0x17000000;
        actor->state_word = 0x01070000;
        actor->attr_flags = 0x4004;
        actor->hp = -1;
        actor->parts[8].flags |= 0x4000;
    }
    if ((actor->attr_flags & 0x3F) == 6) {
        actor->state_word = 0x01010000;
    }
    if ((actor->attr_flags & 0x3F) == 8) {
        actor->anim_state = 0x12000000;
        actor->state_word = 0x01080000;
    }
    if (actor->attr_flags & 1) {
        actor->anim_state = 0x17000000;
        actor->col_w = 200;
        actor->col_d = 200;
        actor->col_rad_x = 200;
        actor->col_rad_z = 200;
        actor->col_ofs_y = -350;
        actor->col_h = 350;
        actor->attr_flags |= 0x2000;
        actor->flags = (actor->flags & 0xF3FFFFFF) | 0x04000000;
        actor->hp /= 2;
    }
    if ((actor->attr_flags & 0x3F) == 1) {
        actor->state_word = 0x01020000;
    }
    if ((actor->attr_flags & 0x3F) == 3) {
        actor->state_word = 0x01000000;
    }
    skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);

    if ((actor->attr_flags & 0x3F) == 10) {
        actor->col_ofs_y = -350;
        actor->col_h = 350;
        actor->state_word = 0x010F0000;
        actor->fall_sub_a = 0;
        actor->col_w = 0;
        actor->col_d = 0;
        actor->col_rad_x = 0;
        actor->col_rad_z = 0;
        actor->anim_state = 0;
        actor->invuln_timer |= 0x80;
        actor->flags = (actor->flags & 0xF3FFFFFF) | 0x04000000;
        actor->ai_flags = (actor->ai_flags & ~4) | 2;
        actor->flags |= 8;
        skelanim_step_euler_keyframe(actor, actor->crawl_anim_a, actor->crawl_anim_b, 0x100);
    }
    shadow_alloc_slot(&actor->shadow_slot, 0, 0x02580190, 0, &actor->parts[0].world_x);

    if (actor->actor_id == 0x12) {
        if (actor_rand_u8() & 1) {
            shadow_post_render_noop(&actor->parts[8].tex_slot, actor->tex_page_base + 2, 0, actor->clut_base + 0x1E2);
        }
        if (!(actor_rand_u8() & 1)) {
            p = actor->parts;
            shadow_post_render_noop(&p->tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[16].tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[1].tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[2].tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[3].tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[4].tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[5].tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[6].tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[7].tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[9].tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[10].tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[11].tex_slot, actor->tex_page_base + 2, 0, actor->clut_base + 0x1E2);
            shadow_post_render_noop(&actor->parts[12].tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[13].tex_slot, actor->tex_page_base + 3, 0, actor->clut_base + 0x1E3);
            shadow_post_render_noop(&actor->parts[14].tex_slot, actor->tex_page_base + 2, 0, actor->clut_base + 0x1E2);
        }
    }
    if (actor->actor_id == 0x1F) {
        if (!(actor->tex_variant_flg & 0xC0)) {
            s32 r1 = actor_rand_u8();
            s32 r2 = actor_rand_u8();
            tex_variant = ((r1 & 0xFF) + ((r2 & 0xFF) << (actor_rand_u8() & 3))) % 3;
        }
        if (actor->tex_variant_flg & 0x3F) {
            tex_variant = (actor->tex_variant_flg & 0x3F) - 1;
        }
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[0], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[1], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[2], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[3], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[4], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[5], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[6], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[7], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[9], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[10], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[12], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[13], tex_variant);
        t64rq_bind_secondary_tex_variant(actor, &actor->parts[16], tex_variant);
    }
    if (actor->attr_flags & 0x80) {
        zombie_apply_burn_fx(actor);
    }
    actor->parts[15].flags = 0;
    actor->parts[16].flags = 0;
    ((ZombieInitGameState *)g_game_state)->em_pl_bite_tbl[actor->actor_id - 0x10] = (void *)zombie_pl_bite_dispatch;
    ((ZombieInitGameState *)g_game_state)->em_pl_death_tbl[actor->actor_id - 0x10] = (void *)zombie_pl_death_dispatch;
}

void zombie_ai_dispatch(ZombieUpdateActor *actor) {
    u32 idx = actor->attr_flags & 0x3F;
    k_zombie_ai_mode_tbl[idx]();
}

void zombie_stand_dispatch(ZombieUpdateActor *actor, s32 anim_hdr, s32 anim_data) {
    k_zombie_stand_think_tbl[actor->routine.b.r1](actor);
    k_zombie_stand_action_tbl[actor->routine.b.r1](actor, anim_hdr, anim_data);
}

void zombie_crawl_dispatch(ZombieUpdateActor *actor, s32 anim_hdr, s32 anim_data) {
    k_zombie_crawl_think_tbl[actor->routine.b.r1](actor);
    k_zombie_crawl_action_tbl[actor->routine.b.r1](actor, anim_hdr, anim_data);
}

void zombie_idle_check(ZombieIdleCheckActor *actor) {
    u32 dist;
    s32 r1;
    s16 r1_b;
    s32 r2;

    dist = actor->dist_to_player;
    r1 = actor_calc_turn_step_xz(actor, ((ZombieIdleGameState *)g_game_state)->player_pos_x, ((ZombieIdleGameState *)g_game_state)->player_pos_z, 0x400);
    r2 = actor_calc_turn_step_xz(actor, ((ZombieIdleGameState *)g_game_state)->player_pos_x, ((ZombieIdleGameState *)g_game_state)->player_pos_z, 0x320);
    r1_b = r1;
    if (dist < 0x1388U && (s16)r1 == 0 && (actor->sight_flags & 0x800)) {
        actor->state_word = 0x01010000;
    }
    if (dist < 0xBB8U && (s16)r2 != 0 && (((ZombieIdleGameState *)g_game_state)->player_action_flg & 0x15) && (actor->sight_flags & 0x800) && !(actor_rand_u8() & 1)) {
        actor->state_word = 0x010C0000;
    }
    if (dist < 0x7D0U && r1_b != 0 && (actor->sight_flags & 0x800) && (((ZombieIdleGameState *)g_game_state)->player_action_flg & 0x17) && (actor_rand_u8() & 1)) {
        actor->state_word = 0x010C0000;
    }
}

enum ZombieIdleStep {
    ZOMBIE_IDLE_STAND_INIT  = 0,
    ZOMBIE_IDLE_STAND_WAIT  = 1,
    ZOMBIE_IDLE_WANDER_INIT = 2,
    ZOMBIE_IDLE_WANDER_WALK = 3
};

void zombie_idle_update(ZombieActionWork *actor, s32 anim_hdr, s32 anim_data) {
    u16 next_voice_timer;
    u16 next_idle_timer;
    u8 sub_step;

    sub_step = actor->state.b.sub;
    switch (sub_step) {
    case ZOMBIE_IDLE_STAND_INIT:
        actor->anim_state.w = ((actor_rand_u8() & 0x1F) << 0x10) + 0xF00;
        actor->state.b.sub = 1U;
        actor->timer_a = (u16) ((actor_rand_u8() & 0xFF) + 0x96);
        actor->timer_b = (u16) ((actor_rand_u8() & 0xFF) + 0x12C);

    case ZOMBIE_IDLE_STAND_WAIT:
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        next_voice_timer = actor->timer_b - 1;
        actor->timer_b = next_voice_timer;
        if ((s16) next_voice_timer == -1) {
            if ((actor->voice_cooldown == 0) && (actor_rand_u8() & 1)) {
                sndmgr_queue_actor_sfx(0xB, actor);
                actor->voice_cooldown = 0x96U;
            }
            actor->timer_b = (u16) ((actor_rand_u8() & 0xFF) + 0x12C);
        }
        if (actor->anim_state.b.b2 == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        if ((actor->timer_b == 0) && !(actor_rand_u8() & 1)) {
            actor->state.b.sub = 2U;
        }
        if (actor->timer_a == 0) {
            if ((actor->dist_to_player < 0x1D4CU) && (actor->sight_flags & 0x800)) {
                actor->state.w = 0x01010000;
            }
            if (actor->timer_a != 0) {
                goto dec_idle_timer;
            }
            return;
        }
dec_idle_timer:
        actor->timer_a = (u16) (actor->timer_a - 1);
        return;
    case ZOMBIE_IDLE_WANDER_INIT:
        actor->state.b.sub = 3U;
        actor->anim_state.w = (actor->walk_anim_base << 0x18) + 0xF00;
        actor->timer_a = (u16) ((actor_rand_u8() & 0xFF) + 0x96);
        actor->path_zone_id = blk_path_pick_random_zone();
        actor->ai_flags |= 0x400;

    case ZOMBIE_IDLE_WANDER_WALK:
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 0x10);
        actor_extract_anim_root_delta(actor, actor->anim_ptr_a, actor->anim_ptr_b, 0);
        skelanim_step_euler_keyframe(actor, actor->anim_ptr_a, actor->anim_ptr_b, 0x100);
        actor_apply_local_vel_xz(actor, 0);
        next_idle_timer = actor->timer_a - 1;
        actor->timer_a = next_idle_timer;
        if ((next_idle_timer << 0x10) == 0) {
            actor->state.b.sub = 0U;
            actor->ai_flags &= 0xFBFF;
        }
        if (actor->dist_to_player < 0xBB8U) {
            actor->state.w = 0x01010000;
            actor->ai_flags &= 0xFBFF;
        }
        if ((actor->dist_to_player < 0x1D4CU) && (actor->sight_flags & 0x800)) {
            actor->state.w = 0x01010000;
            actor->ai_flags &= 0xFBFF;
        }
        break;
    }
}

void zombie_play_walk_se(ZombieUpdateActor *actor) {
    u32 sfx_id;
    u32 event_word;

    event_word = *actor->anim_event_ptr;
    if ((event_word & 0x08000000) && ((sfx_id = event_word >> 0x1C) < 2U)) {
        if ((sfx_id << 1) & 1U) {
            sfx_id = event_word;
        }
        sndmgr_queue_actor_sfx(sfx_id, actor);
    }
}

void zombie_walk_check(ZombieWalkCheckActor *actor) {
    u32 dist = actor->dist_to_player;
    s16 r1;
    s16 r2;

    r1 = actor_calc_turn_step_xz(actor, ((ZombieWalkCheckGameState *)g_game_state)->player_block.player_pos_x, ((ZombieWalkCheckGameState *)g_game_state)->player_block.player_pos_z, 0x400);
    r2 = actor_calc_turn_step_xz(actor, ((ZombieWalkCheckGameState *)g_game_state)->player_block.player_pos_x, ((ZombieWalkCheckGameState *)g_game_state)->player_block.player_pos_z, 0x200);
    actor_calc_turn_step_xz(actor, ((ZombieWalkCheckGameState *)g_game_state)->player_block.player_pos_x, ((ZombieWalkCheckGameState *)g_game_state)->player_block.player_pos_z, 0x514);
    if (actor->chase_cooldown == 0) {
        if ((actor->partner_dist_flags & 0xC0000000) && (actor->partner_dist_flags & 0x3FFFFFFF) < 0x7D0U && actor_calc_turn_step_yaw(actor, actor->partner_yaw, 0x100) == 0) {
            actor->state_word = 0x010E0000;
            return;
        }
        if (actor->chase_cooldown == 0 && r2 == 0 && dist < 0x7D0U && actor->floor_idx != ((ZombieWalkCheckGameState *)g_game_state)->player_block.player_floor_idx && ((ZombieWalkCheckGameState *)g_game_state)->player_block.player_invuln_flg == 0) {
            actor->state_word = 0x010E0000;
        }
    }
    if (actor->path_flags & 0xC000) {
        if (actor->move_flags & 1) {
            actor->state_word = 0x010A0000;
        }
    }
    if (dist < 0xDACU && r1 != 0) {
        if ((((ZombieWalkCheckGameState *)g_game_state)->player_block.player_action_flg & 0x15) && !(actor_rand_u8() & 3)) {
            actor->state_word = 0x010C0000;
        }
    }
    if (dist < 0x9C4U && r1 != 0) {
        if ((((ZombieWalkCheckGameState *)g_game_state)->player_block.player_action_flg & 0x17) && !(actor_rand_u8() & 1)) {
            actor->state_word = 0x010C0000;
        }
    }
    if (((ZombieWalkCheckGameState *)g_game_state)->player_block.player_char_id != 0xF) {
        if (dist < 0x4B0U && !(((ZombieWalkCheckGameState *)g_game_state)->player_block.player_invuln_flg & 0x80)) {
            if (actor->floor_idx == ((ZombieWalkCheckGameState *)g_game_state)->player_block.player_floor_idx) {
                if (!(actor->ai_flags & 0x20) && actor_is_outside_yaw_cone(&actor->pos_x, &g_player_pos, actor->cdir_y + 0x100, 0x100) == 0) {
                    actor->state_word = 0x01030000;
                    ((ZombieWalkCheckGameState *)g_game_state)->player_block.player_invuln_flg |= 0x80;
                }
                if (!(actor->ai_flags & 0x40) && actor_is_outside_yaw_cone(&actor->pos_x, &g_player_pos, actor->cdir_y - 0x100, 0x100) == 0) {
                    actor->state_word = 0x01030000;
                    ((ZombieWalkCheckGameState *)g_game_state)->player_block.player_invuln_flg |= 0x80;
                }
            }
        }
    } else if (actor->chase_cooldown == 0 && r2 == 0 && dist < 0x7D0U && ((ZombieWalkCheckGameState *)g_game_state)->player_block.player_invuln_flg == 0) {
        actor->state_word = 0x010E0000;
    }
    if (((ZombieWalkCheckGameState *)g_game_state)->player_block.player_water_flg == -0x8000 && r2 == 0 && dist < 0x3E8U) {
        actor->state_word = 0x01080600;
        actor->attr_flags |= 0x4000;
    }
}

enum ZombieWalkStep {
    ZOMBIE_WALK_INIT = 0,
    ZOMBIE_WALK_STEP = 1
};

void zombie_walk_update(ZombieWalkUpdateActor *actor) {
    s16 rot;

    switch (actor->state.b.r2) {
    case ZOMBIE_WALK_INIT:
        actor->state.b.r2 = 1;
        actor->anim_state.w = (actor->walk_anim_base << 0x18) + 0xF00;
        actor->sway_idx = (actor_rand_u8() & 0xF) * 2;
        actor->timer_a = (actor_rand_u8() & 0xFF) + (k_zombie_walk_sway_tbl[actor->sway_idx] & 0x7FFF);
        actor->sway_timer = (actor_rand_u8() & 0x1F) + 0x1E;
        actor_extract_anim_root_delta(actor, actor->anim_ptr_a, actor->anim_ptr_b, 0);
        actor->anim_state.b.b1 = actor_rand_u8() & 0x1F;
        actor_extract_anim_root_delta(actor, actor->anim_ptr_a, actor->anim_ptr_b, 0);
        actor->timer_b = (((u32)actor_rand_u8() & 0xFF) >> 3) + 0x64;
    case ZOMBIE_WALK_STEP:
        if (--actor->timer_a == -1) {
            if (++actor->sway_idx >= 0x20) {
                actor->sway_idx = 0;
            }
            actor->timer_a = (actor_rand_u8() & 0x1F) + (k_zombie_walk_sway_tbl[actor->sway_idx] & 0x7FFF);
            actor->cdir_y = (s16)(actor->cdir_y - 0x10) + ((s32)(actor_rand_u8() & 1) << 5);
        }
        if (actor->dist_to_player >= 0x1389U) {
            rot = 8 - ((k_zombie_walk_sway_tbl[actor->sway_idx] >> 0xF) * 0x10);
        } else {
            rot = 8;
        }
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, rot);
        if (--actor->sway_timer == -1) {
            actor->sway_timer = (actor_rand_u8() & 0xF) + 0x1E;
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 0x10);
            if (actor->voice_cooldown == 0) {
                if (!(actor_rand_u8() & 0x1F)) {
                    sndmgr_queue_actor_sfx(0xA, actor);
                    actor->voice_cooldown = 0x96;
                } else if (!(actor_rand_u8() & 0x1F)) {
                    sndmgr_queue_actor_sfx(0xB, actor);
                    actor->voice_cooldown = 0x96;
                }
            }
        }
        if (actor->dist_to_player < 0xBB8U) {
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 0x10);
        }
        actor_extract_anim_root_delta(actor, actor->anim_ptr_a, actor->anim_ptr_b, 0);
        skelanim_step_euler_keyframe(actor, actor->anim_ptr_a, actor->anim_ptr_b, 0x100);
        if ((actor->attr_flags & 0x80) || (actor->ai_flags & 0x8000)) {
            if ((u8)(actor->anim_state.b.b1 % 3) == 2) {
                zombie_play_walk_se(actor);
                actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 8);
                skelanim_advance_frame_only(actor, actor->anim_ptr_b);
            }
        }
        actor_apply_local_vel_xz(actor, 0);
        if (--actor->timer_b == 0) {
            actor->timer_b = (((u32)actor_rand_u8() & 0xFF) >> 3) + 0x64;
            if (!(actor_rand_u8() & 3) && actor->dist_to_player < 0x1388U) {
                actor->state.w = 0x01020000;
            }
        }
        if ((actor->attr_flags & 0x80) || (actor->ai_flags & 0x1000)) {
            if (!(actor->tick_counter & 7) && (actor->ai_flags & 0x800)) {
                u32 r = actor_rand_u8();
                actor->cdir_y = (s16)(actor->cdir_y + 0x40) - ((((s32)(r & 0xFF) >> (actor_rand_u8() & 3)) & 1) << 7);
                if (--actor->hp < 0) {
                    actor->state.w = 0x030A0000;
                    if (actor->ai_flags & 0x1000) {
                        actor->state.w = 0x030B0000;
                    }
                    actor->dmg_zone = 4;
                    actor->invuln_timer |= 0x80;
                    actor->ai_flags |= 0x2000;
                    return;
                }
            }
            if (actor->ai_flags & 0x1000) {
                actor->cdir_y -= (((u32)actor_rand_u8() & 0xFF) >> 1) - 0x40;
            }
        }
        if (actor->dist_to_player < 0x7D0U) {
            if (actor_calc_turn_step_xz(actor, ((ZombieWalkUpdateGameState *)g_game_state)->player_block.player_pos_x, ((ZombieWalkUpdateGameState *)g_game_state)->player_block.player_pos_z, 0x200) == 0 &&
                !(((ZombieWalkUpdateGameState *)g_game_state)->player_block.player_invuln_flg & 0x80)) {
                actor->state.w = 0x01020000;
            }
        }
        if ((((ZombieWalkUpdateGameState *)g_game_state)->player_block.player_action_flg & 4) && actor->dist_to_player < 0x9C4U) {
            if (actor_calc_turn_step_xz(actor, ((ZombieWalkUpdateGameState *)g_game_state)->player_block.player_pos_x, ((ZombieWalkUpdateGameState *)g_game_state)->player_block.player_pos_z, 0x52C) == 0) {
                actor->state.w = 0x01020000;
            }
        }
        break;
    }
}

void zombie_lunge_walk_check(ZombieLungeCheckActor *actor) {
    u32 dist = actor->dist_to_player;
    s16 r1;
    s16 r2;

    r1 = actor_calc_turn_step_xz(actor, ((ZombieLungeCheckGameState *)g_game_state)->player_block.player_pos_x, ((ZombieLungeCheckGameState *)g_game_state)->player_block.player_pos_z, 0x400);
    r2 = actor_calc_turn_step_xz(actor, ((ZombieLungeCheckGameState *)g_game_state)->player_block.player_pos_x, ((ZombieLungeCheckGameState *)g_game_state)->player_block.player_pos_z, 0x200);
    actor_calc_turn_step_xz(actor, ((ZombieLungeCheckGameState *)g_game_state)->player_block.player_pos_x, ((ZombieLungeCheckGameState *)g_game_state)->player_block.player_pos_z, 0x514);
    if (actor->chase_cooldown == 0) {
        if ((actor->partner_dist_flags & 0xC0000000) && (actor->partner_dist_flags & 0x3FFFFFFF) < 0x7D0U && actor_calc_turn_step_yaw(actor, actor->partner_yaw, 0x100) == 0) {
            actor->state_word = 0x010E0000;
            return;
        }
        if (actor->chase_cooldown == 0 && r2 == 0 && dist < 0x7D0U && actor->floor_idx != ((ZombieLungeCheckGameState *)g_game_state)->player_block.player_floor_idx && ((ZombieLungeCheckGameState *)g_game_state)->player_block.player_invuln_flg == 0) {
            actor->state_word = 0x010E0000;
        }
    }
    if (actor->path_flags & 0xC000) {
        if (actor->move_flags & 1) {
            actor->state_word = 0x010A0000;
        }
    }
    if (dist < 0xBB8U && r1 != 0) {
        if ((((ZombieLungeCheckGameState *)g_game_state)->player_block.player_action_flg & 0x17) && !(actor_rand_u8() & 1)) {
            actor->state_word = 0x010C0000;
        }
    }
    if (((ZombieLungeCheckGameState *)g_game_state)->player_block.player_char_id != 0xF) {
        if (dist < 0x4B0U && !(((ZombieLungeCheckGameState *)g_game_state)->player_block.player_invuln_flg & 0x80)) {
            if (actor->floor_idx == ((ZombieLungeCheckGameState *)g_game_state)->player_block.player_floor_idx) {
                if (!(actor->ai_flags & 0x20) && actor_is_outside_yaw_cone(&actor->pos_x, &g_player_pos, actor->cdir_y + 0x100, 0x100) == 0) {
                    actor->state_word = 0x01030000;
                    ((ZombieLungeCheckGameState *)g_game_state)->player_block.player_invuln_flg |= 0x80;
                }
                if (!(actor->ai_flags & 0x40) && actor_is_outside_yaw_cone(&actor->pos_x, &g_player_pos, actor->cdir_y - 0x100, 0x100) == 0) {
                    actor->state_word = 0x01030000;
                    ((ZombieLungeCheckGameState *)g_game_state)->player_block.player_invuln_flg |= 0x80;
                }
            }
        }
    } else if (actor->chase_cooldown == 0 && r2 == 0 && dist < 0x7D0U && ((ZombieLungeCheckGameState *)g_game_state)->player_block.player_invuln_flg == 0) {
        actor->state_word = 0x010E0000;
    }
    if (((ZombieLungeCheckGameState *)g_game_state)->player_block.player_water_flg == -0x8000 && r2 == 0 && dist < 0x3E8U) {
        actor->state_word = 0x01080600;
        actor->attr_flags |= 0x4000;
    }
}

enum ZombieLungeStep {
    ZOMBIE_LUNGE_INIT = 0,
    ZOMBIE_LUNGE_STEP = 1
};

void zombie_lunge_walk_update(ZombieActionWork *actor) {
    switch (actor->state.b.sub) {
    case ZOMBIE_LUNGE_INIT:
        actor->state.b.sub = 1;
        actor->anim_state.w = ((actor->walk_anim_base + 4) << 24) + 0xF00;
        actor->timer_a = (actor_rand_u8() & 0x3F) + 0xB4;
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(!(actor_rand_u8() & 1) ? 0xA : 0xB, actor);
            actor->voice_cooldown = 0x96;
        }
        actor_extract_anim_root_delta(actor, actor->anim_ptr_a, actor->anim_ptr_b, 0);
        actor->anim_state.b.frame = actor_rand_u8() & 0x1F;
        actor_extract_anim_root_delta(actor, actor->anim_ptr_a, actor->anim_ptr_b, 0);
        actor->timer_b = (actor_rand_u8() & 0x1F) + 0x2D;
        actor->sway_timer = 0;
    case ZOMBIE_LUNGE_STEP:
        if (actor->sway_timer == 0) {
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 0x10);
        } else {
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, -0x10);
            actor->sway_timer -= 1;
        }
        if (actor->move_flags & 1) {
            if (--actor->timer_b == -1) {
                actor->timer_b = (actor_rand_u8() & 0x1F) + 0x2D;
                actor->sway_timer = (actor_rand_u8() & 7) + 5;
            }
        }
        actor_extract_anim_root_delta(actor, actor->anim_ptr_a, actor->anim_ptr_b, 0);
        skelanim_step_euler_keyframe(actor, actor->anim_ptr_a, actor->anim_ptr_b, 0x100);
        if (((actor->attr_flags & 0x80) || (actor->ai_flags & 0x8000)) && ((u8)(actor->anim_state.b.frame % 3U) == 2)) {
            zombie_play_walk_se(actor);
            skelanim_advance_frame_only(actor, actor->anim_ptr_b);
        }
        actor_apply_local_vel_xz(actor, 0);
        if ((actor->attr_flags & 0x80) || (actor->ai_flags & 0x1000)) {
            if (!(actor->tick_counter & 7) && (actor->ai_flags & 0x800)) {
                if (--actor->hp < 0) {
                    actor->state.w = 0x030A0000;
                    if (actor->ai_flags & 0x1000) {
                        actor->state.w = 0x030B0000;
                    }
                    actor->dmg_zone = 4;
                    actor->invuln_timer |= 0x80;
                    actor->ai_flags |= 0x2000;
                    break;
                }
            }
            if (actor->ai_flags & 0x1000) {
                s32 r = (((u32)actor_rand_u8() & 0xFF) >> 1) - 0x40;
                actor->rot_y.u -= r;
            }
        }
        if ((--actor->timer_a == -1) || (((ZombieLungeGameState *)g_game_state)->player_invuln_flg & 0x80)) {
            actor->state.w = 0x01010000;
        }
        if ((actor->dist_to_player > 0x1388U) || (actor_calc_turn_step_xz(actor, ((ZombieLungeGameState *)g_game_state)->player_pos_x, ((ZombieLungeGameState *)g_game_state)->player_pos_z, 0x400) != 0)) {
            if (actor->timer_a < 0x78) {
                actor->state.w = 0x01010000;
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

void zombie_grab_update(ZombieActionWork *actor, s32 anim_hdr, s32 anim_data) {
    ZombieGrabAnimTable tbl1 = k_zombie_grab_anim_tbl;
    SVECTOR sv;
    s32 pad[8];
    ZombieGrabAnimTable tbl2 = k_zombie_grab_bite_anim_tbl;
    s32 idx;

    idx = actor->attr_flags & 1;
    if (actor->actor_id == 0x17 || actor->actor_id == 0x11) {
        idx += 2;
    }

    switch (actor->state.b.sub) {
    case ZOMBIE_GRAB_LATCH_INIT:
        actor->anim_state.w = (tbl1.v[idx][0] << 24) + 0xF00;
        actor->state.b.sub = 1;
        actor_turn_toward_xz(actor, ((ZombieGrabGameState *)g_game_state)->player_block.player_pos_x, ((ZombieGrabGameState *)g_game_state)->player_block.player_pos_z, 0x800);
        ((ZombieGrabGameState *)g_game_state)->player_block.player_grabber_actor = actor;
        actor_sync_grapple_origin((ZombiePlayerActorRef *)g_player_actor, anim_hdr, anim_data, 0);
        g_player_state_word = (actor_same_facing_hemi(actor, (ZombiePlayerActorRef *)g_player_actor) << 16) | 0x05000000;
        if (idx & 1) {
            ((ZombieGrabGameState *)g_game_state)->player_block.player_routine_1 += 2;
        }
        ((ZombieGrabGameState *)g_game_state)->player_block.player_grapple_anim_a = actor->grapple_anim_a;
        ((ZombieGrabGameState *)g_game_state)->player_block.player_grapple_anim_b = actor->grapple_anim_b;
        ((ZombieGrabGameState *)g_game_state)->player_block.player_invuln_flg |= 0x80;
        actor->invuln_timer = 0xF;
        actor->flags |= 0x1000;
        ((ZombieGrabGameState *)g_game_state)->player_block.player_be_flg |= 0x1000;
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xA : 0xB, actor);
            actor->voice_cooldown = 0x96;
        }
        pad_rumble_add_ramp(0x14, 0, 0xFA, 0);
        /* fallthrough */
    case ZOMBIE_GRAB_LATCH_ANIM:
        actor_apply_grapple_offset(actor, anim_hdr, anim_data, 0);
        actor->state.b.sub += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        break;
    case ZOMBIE_GRAB_BITE_INIT:
        actor->anim_state.w = (tbl1.v[idx][0] + 1) << 24;
        actor->state.b.sub = 3;
        actor->timer_a = 0x94;
        /* fallthrough */
    case ZOMBIE_GRAB_BITE_LOOP:
        actor_apply_grapple_offset(actor, anim_hdr, anim_data, 0);
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        {
            s32 d = (actor_check_struggle_input() * 5) + 2;
            actor->timer_a -= d;
        }
        if (actor->timer_a < 0) {
            actor->state.b.sub = 4;
            ((ZombieGrabGameState *)g_game_state)->player_block.player_routine_2 = 4;
        }
        if (actor->anim_state.b.frame == tbl2.v[idx][0]) {
            s32 res;
            pad_rumble_add_large(6, 0xFA, 0);
            pad_rumble_add_small(0xA, 0);
            pad_rumble_add_large(4, 0xFA, 0xF);
            pad_rumble_add_small(4, 0xD);
            sndmgr_queue_actor_sfx(3, actor);
            res = pl_apply_damage(tbl2.v[idx][1], idx & 1);
            if (res & 1) {
                actor->state.b.sub = 4;
                ((ZombieGrabGameState *)g_game_state)->player_block.player_routine_2 = 4;
                ((ZombieGrabGameState *)g_game_state)->player_block.player_bite_escaped = 1;
            }
            if (res & 2) {
                actor->state.u = 0x01060000;
                ((ZombiePlayerActorRef *)g_player_actor)->state_word = (actor_same_facing_hemi(actor, (ZombiePlayerActorRef *)g_player_actor) << 16) | 0x06000000;
                ((ZombieGrabGameState *)g_game_state)->player_block.difficulty_flg |= 0x100;
            }
        }
        break;
    case ZOMBIE_GRAB_RELEASE_INIT:
        actor->anim_state.w = ((tbl1.v[idx][0] + 2) << 24) + 0x700;
        actor->state.b.sub = 5;
        actor->timer_a = 0;
        actor->sway_timer = 0;
        pad_rumble_add_large(4, 0xFA, 0xA);
        /* fallthrough */
    case ZOMBIE_GRAB_RELEASE_ANIM:
        if ((((ZombieGrabGameState *)g_game_state)->sys_block.gore_config_flg & 8) && !(actor->ai_flags & 0x60) && actor->anim_state.b.frame == 3 && !(idx & 1)) {
            if (!(((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 0xF)) {
                actor->dismember_flag = 1;
                actor->dismember_side = actor_same_facing_hemi(actor, (ZombiePlayerActorRef *)g_player_actor);
                actor->dismember_side |= actor_rand_u8() & 2;
                actor->ai_flags |= 0x40;
                if (actor->dismember_side & 2) {
                    actor->ai_flags = (actor->ai_flags & ~0x40) | 0x20;
                }
            }
        }
        actor_apply_grapple_offset(actor, anim_hdr, anim_data, 0);
        actor->state.b.sub += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x200);
        if (idx & 1) {
            if ((!(((ZombieGrabGameState *)g_game_state)->player_block.player_char_id & 1) && ((ZombieGrabGameState *)g_game_state)->player_block.player_char_id < 0xC) || ((ZombieGrabGameState *)g_game_state)->player_block.player_char_id == 0xC || ((ZombieGrabGameState *)g_game_state)->player_block.player_char_id == 0xD) {
                if (actor->anim_state.b.frame == 0x16) {
                    ZombiePartSlot *p = actor->parts;
                    u32 flags = p[8].flags;
                    ZombiePartSlot *part = &p[8];
                    if (((ZombieGrabGameState *)g_game_state)->sys_block.gore_config_flg & 8) {
                        flags |= 0x4A;
                    }
                    p[8].flags = flags;
                    part->gib_rot_y = actor->rot_y.u;
                    part->gib_rot_x = 0;
                    part->gib_vel_y = 0;
                    part->gib_vel_x = 0;
                    part->gib_vel_z = 0;
                    part->gib_rot_z = 0;
                    part->gib_params = 0x101040;
                    part = actor->parts;
                    sv.vx = 0;
                    sv.vy = -0x258;
                    sv.vz = 0;
                    esp_spawn_basic(0x08001000, actor->rot_y.s, part[0].world_mtx, &sv);
                    sndmgr_queue_actor_sfx(2, actor);
                    pad_rumble_add_large(4, 0xFA, 0);
                }
            } else {
                if (actor->anim_state.b.frame == 0x1B) {
                    if (((ZombieGrabGameState *)g_game_state)->sys_block.gore_config_flg & 8) {
                        actor->ai_flags |= 0x80;
                    }
                    sndmgr_queue_actor_sfx(8, actor);
                    pad_rumble_add_large(4, 0xFA, 0);
                }
            }
            if (actor->anim_state.b.frame >= 0x17 && actor->anim_state.b.frame < 0x2A && (actor->anim_state.b.frame & 1)) {
                ZombiePartSlot *p = actor->parts;
                sv.vx = 0;
                sv.vy = 0x64;
                sv.vz = 0;
                esp_spawn_basic(0x1000, (s16)(actor->rot_y.u + ((actor_rand_u8() & 0xFF) * 4) - 0x200), p[8].world_mtx, &sv);
            }
        }
        if (!(idx & 1)) {
            if (actor->anim_state.b.frame == 7) {
                actor->state.b.sub = 7;
            }
        }
        break;
    case ZOMBIE_GRAB_HEAD_STOMP_DIE:
        actor->state.u = 0x07000000;
        actor->hp = -1;
        actor->ai_flags &= ~4;
        actor->flags = (actor->flags & 0xF3FFFFFF) | 0x04000000;
        actor->invuln_timer |= 0x80;
        break;
    case ZOMBIE_GRAB_SHOVE_BACK_INIT:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        actor->state.b.sub = 8;
        /* fallthrough */
    case ZOMBIE_GRAB_SHOVE_BACK_STEP:
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        actor->state.b.sub += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x200);
        actor->vel_x -= 0x1E;
        actor_apply_local_vel_xz(actor, 0);
        if ((((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 0xF) != 2 && actor->anim_state.b.frame == 0x16) {
            actor->state.u = 0x01050000;
            actor->fall_sub_b = (actor_rand_u8() & 0xF) + 0x10;
            actor->sway_timer = 1;
            actor->state.b.sub = 1;
            actor->ai_flags &= ~8;
            actor->anim_state.w = (((actor->sway_timer * 10) + 10) << 16) + 0x02000A00;
            actor->flags = (actor->flags & 0xF3FFFFFF) | 0x04000000;
            actor->fall_sub_a = 0;
            actor->knock_dir = 0;
            actor->ai_flags |= 4;
            actor->invuln_timer |= 0x80;
            actor->ai_flags |= 0x202;
            actor->attr_flags |= 0x2000;
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, actor);
            actor->timer_a = 1;
            break;
        }
        if (actor->anim_state.b.frame >= 7 && actor->anim_state.b.frame < 0x19 && actor->col_slot != 0xFF) {
            ZombieActionWork *e = ((ZombieGrabGameState *)g_game_state)->player_block.enemy_slots[actor->col_slot];
            if ((e->actor_id & 0x10) && e->hp >= 0) {
                u16 f = e->attr_flags;
                if (!(f & 1) && e->invuln_timer == 0 && !(e->ai_flags & 8) && !(f & 0x2000)) {
                    e->state.u = 0x01090000;
                    e->knock_dir = actor_same_facing_hemi(actor, e);
                    sndmgr_queue_actor_sfx(4, actor);
                }
            }
        }
        break;
    case ZOMBIE_GRAB_END_TO_IDLE:
        actor->state.u = 0x01000000;
        break;
    }
}

void zombie_crawl_check(ZombieCrawlCheckActor *actor) {
    u32 dist = actor->dist_to_player;

    actor_calc_turn_step_xz(actor, ((ZombieCrawlCheckGameState *)g_game_state)->player_pos_x, ((ZombieCrawlCheckGameState *)g_game_state)->player_pos_z, 0x400);
    actor_calc_turn_step_xz(actor, ((ZombieCrawlCheckGameState *)g_game_state)->player_pos_x, ((ZombieCrawlCheckGameState *)g_game_state)->player_pos_z, 0x100);
    if (dist < 1300) {
        if (!(((ZombieCrawlCheckGameState *)g_game_state)->player_invuln_flg & 0x80)) {
            if (actor->floor_idx == ((ZombieCrawlCheckGameState *)g_game_state)->player_floor_idx) {
                if (!(actor->ai_flags & 0x20) && actor_is_outside_yaw_cone(&actor->pos_x, &g_player_pos, (s16)(actor->cdir_y + 0x100), 0x100) == 0) {
                    actor->state_word = 0x01010000;
                    ((ZombieCrawlCheckGameState *)g_game_state)->player_invuln_flg |= 0x80;
                }
                if (!(actor->ai_flags & 0x40) && actor_is_outside_yaw_cone(&actor->pos_x, &g_player_pos, (s16)(actor->cdir_y - 0x100), 0x100) == 0) {
                    actor->state_word = 0x01010000;
                    ((ZombieCrawlCheckGameState *)g_game_state)->player_invuln_flg |= 0x80;
                }
            }
        }
    }
}

enum ZombieCrawlStep {
    ZOMBIE_CRAWL_INIT = 0,
    ZOMBIE_CRAWL_STEP = 1
};

void zombie_crawl_update(ZombieActionWork *actor, s32 anim_hdr, s32 anim_data) {
    u16 next_turn_timer;
    u8 sub_step;

    sub_step = actor->state.b.sub;
    switch (sub_step) {
    case ZOMBIE_CRAWL_INIT:
        actor->anim_state.w = 0x05000F00;
        actor->state.b.sub = 1U;
        actor->timer_a = (u16) ((actor_rand_u8() & 7) + 7);
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        actor->anim_state.b.frame = (s8) (actor_rand_u8() & 0xF);
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);

    case ZOMBIE_CRAWL_STEP:
        if (actor->vel_x >= 0x15) {
            actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 0x18);
            next_turn_timer = actor->timer_a - 1;
            actor->timer_a = next_turn_timer;
            if ((s16) next_turn_timer == -1) {
                actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 0x18);
                actor->timer_a = (u16) ((actor_rand_u8() & 7) + 7);
            }
        }
        actor_extract_anim_root_delta(actor, anim_hdr, anim_data, 0);
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        actor_apply_local_vel_xz(actor, 0);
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

void zombie_knockdown_update(ZombieActionWork *actor, s32 anim_hdr, s32 anim_data) {
    u8 anim_ids[3][2] = { { 1, 2 }, { 23, 22 }, { 8, 9 } };
    SVECTOR fx_offset;
    u16 down_wait_tbl[16] = {
        90, 30, 170, 160, 10, 40, 100, 50,
        110, 20, 35, 70, 30, 180, 30, 60
    };

    switch (actor->state.b.sub) {
    case ZOMBIE_KNOCKDOWN_FALL_INIT:
        actor->sway_timer = actor_rand_u8() & 1;
        actor->ai_flags &= ~4;
        if (actor->sway_timer != 0) {
            actor->ai_flags |= 4;
        }
        actor->anim_state.w = (anim_ids[0][actor->sway_timer] << 24) + ((actor->sway_timer * 5 + 10) << 16) + 0xF00;
        actor->state.b.sub = 1;
        actor->fall_sub_a = 0;
        actor->knock_dir = 0;
        actor->ai_flags |= 0x202;
        actor->flags = (actor->flags & ~0x0C000000U) | 0x04000000U;
        actor->invuln_timer |= 0x80;
        actor->attr_flags |= 0x2000;
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, actor);
            actor->voice_cooldown = 0x96;
        }
        actor->timer_a = 0;
        actor->vel_x = 0xB;
    case ZOMBIE_KNOCKDOWN_FALL_ANIM:
        actor->state.b.sub += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        if (actor->col_w >= 0x15U) {
            actor->col_w -= 10;
            actor->col_d -= 10;
            if (actor->col_rad_x >= 0xC9U) {
                actor->col_rad_x -= 10;
                actor->col_rad_z -= 10;
            }
        }
        if (actor->anim_state.b.b2 == 0 || actor->timer_a != 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        break;
    case ZOMBIE_KNOCKDOWN_DOWN_INIT:
        actor->state.b.sub = 3;
        actor->anim_state.w = (anim_ids[1][actor->sway_timer] << 24) + 0xF00;
        {
            u32 r0 = actor_rand_u8();
            u32 r1 = actor_rand_u8();
            u32 r2 = actor_rand_u8();
            u16 v = down_wait_tbl[((s32)(r0 & 0xFF) >> (r1 & 3)) & 0xF];
            actor->col_rad_x = 200;
            actor->col_rad_z = 200;
            actor->col_ofs_y = -350;
            actor->col_h = 350;
            actor->col_w = 0;
            actor->col_d = 0;
            actor->timer_b = v + (r2 & 0xF);
            actor->invuln_timer &= 0x7F;
        }
        actor->vel_x = actor_rand_u8() & 3;
        if (actor->attr_flags & 0x80) {
            actor->vel_x = 0;
            actor->timer_b = down_wait_tbl[((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 0xF] >> 1;
        }
    case ZOMBIE_KNOCKDOWN_DOWN_WAIT:
        if (actor->vel_x == 0) {
            actor->state.b.sub += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        }
        actor->timer_b -= 1;
        if (actor->timer_b == -1) {
            actor->state.b.sub = 6;
        }
        break;
    case ZOMBIE_KNOCKDOWN_PAUSE_INIT:
        actor->timer_a = (actor_rand_u8() & 0xF) + 3;
        actor->state.b.sub = 5;
    case ZOMBIE_KNOCKDOWN_PAUSE_WAIT:
        actor->timer_a -= 1;
        if (actor->timer_a == -1) {
            actor->state.b.sub = 3;
        }
        actor->timer_b -= 1;
        if (actor->timer_b == -1) {
            actor->state.b.sub = 6;
        }
        break;
    case ZOMBIE_KNOCKDOWN_RISE_INIT:
        actor->anim_state.w = (anim_ids[2][actor->sway_timer] << 24) + 0xF00;
        actor->state.b.sub = 7;
        actor->ai_flags |= 0x10;
        actor->stand_side = 1;
        if (actor->ai_flags & 4) {
            actor->stand_side = 0;
        }
        if (actor->knock_dir == 1) {
            ZombiePartSlot *p = actor->parts;
            fx_offset.vx = 0;
            fx_offset.vy = 0;
            fx_offset.vz = 0;
            esp_spawn_basic(0x1F40, actor->rot_y.s, p[0].world_mtx, &fx_offset);
        }
        if (actor->voice_cooldown == 0 && !(actor_rand_u8() & 3)) {
            sndmgr_queue_actor_sfx(0xB, actor);
            actor->voice_cooldown = 0x96;
        }
        actor->vel_x = 0xB;
        actor->ai_flags &= ~0x200;
    case ZOMBIE_KNOCKDOWN_RISE_ANIM:
        if (actor->col_w < 0x1F4U) {
            actor->col_w += 10;
            actor->col_d += 10;
            if (actor->col_rad_x < 0x1F4U) {
                actor->col_rad_x += 10;
                actor->col_rad_z += 10;
            }
        }
        if (actor->col_ofs_y >= -0x5DB) {
            actor->col_ofs_y -= 10;
            actor->col_h += 10;
        }
        if (skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100) != 0) {
            actor->ai_flags &= ~0x10;
            actor->state.b.sub = 8;
            actor->ai_flags &= ~2;
        }
        if (actor->anim_state.b.frame == 0x37) {
            actor->flags |= 0x0C000000U;
        }
        break;
    case ZOMBIE_KNOCKDOWN_RECOVER_WALK:
        actor->state.w = 0x01010000;
        actor->col_w = 500;
        actor->col_d = 500;
        actor->col_rad_x = 500;
        actor->col_rad_z = 500;
        actor->col_ofs_y = -1500;
        actor->col_h = 1500;
        actor->invuln_timer &= 0x7F;
        actor->flags |= 0x0C000000U;
        actor->attr_flags &= ~0x2000;
        actor->ai_flags &= ~0x12;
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

void zombie_play_dead_update(ZombiePlayDeadActor *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->routine.b.r2) {
    case ZOMBIE_PLAY_DEAD_POSE_INIT:
        actor->anim_state = 0x17000000;
        if (actor->ai_flags & 4) {
            actor->anim_state = 0x16000000;
        }
        skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        actor->routine.b.r2 = 1;
        actor->invuln_timer |= 0x80;
        actor->room_flags |= 1;
    case ZOMBIE_PLAY_DEAD_LIE_WAIT:
        if (!(actor->attr_flags & 0x4000)) {
            actor->routine.b.r2 = 2;
        }
        break;
    case ZOMBIE_PLAY_DEAD_RISE_INIT:
        actor->anim_state = ((actor_rand_u8() & 0xF) << 16) + 0x08000F00;
        if (actor->ai_flags & 4) {
            actor->anim_state = ((actor_rand_u8() & 0xF) << 16) + 0x09000F00;
        }
        actor->routine.b.r2 = 3;
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : ((actor_rand_u8() & 1) ? 0xB : 0xA), actor);
            actor->voice_cooldown = 0x96;
        }
    case ZOMBIE_PLAY_DEAD_RISE_ANIM:
        actor->routine.b.r2 += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        break;
    case ZOMBIE_PLAY_DEAD_WAKE_WALK:
        actor->routine.w = 0x01010000;
        actor->invuln_timer &= 0x7F;
        actor->flags |= 0x0C000000;
        actor->room_flags &= 0xFE;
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

void zombie_bite_release_update(ZombiePlayDeadActor *actor, s32 anim_hdr, s32 anim_data) {
    switch (actor->routine.b.r2) {
    case ZOMBIE_BITE_RELEASE_INIT:
        actor->anim_state = 0x18000F00;
        actor->routine.b.r2 = 1;
        actor_sync_grapple_origin((s32 *)g_player_actor, anim_hdr, anim_data, 0);
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 10 : 11, actor);
        actor->invuln_timer |= 0x80;
    case ZOMBIE_BITE_RELEASE_ANIM:
        actor_apply_grapple_offset(actor, anim_hdr, anim_data, 0);
        actor->routine.b.r2 += skelanim_step_euler_keyframe(actor, anim_hdr, anim_data, 0x100);
        break;
    case ZOMBIE_BITE_RELEASE_DONE:
        actor->routine.w = 0x01080000;
        actor->attr_flags |= 0x4000;
        break;
    }
}

void zombie_crawl_ambush_check(ZombieActionWork *actor) {
    u32 player_dist;

    player_dist = actor->dist_to_player;
    actor_calc_turn_step_xz(actor, ((ZombieAmbushGameState *)g_game_state)->player_pos_x, ((ZombieAmbushGameState *)g_game_state)->player_pos_z, 0x400);
    if (((s16)actor_calc_turn_step_xz(actor, ((ZombieAmbushGameState *)g_game_state)->player_pos_x, ((ZombieAmbushGameState *)g_game_state)->player_pos_z, 0x200) == 0)
        && (player_dist < 0x514U)
        && !(((ZombieAmbushGameState *)g_game_state)->player_invuln_flg & 0x80)
        && (actor->sight_flags & 0x800)
        && (actor->floor_idx == ((ZombieAmbushGameState *)g_game_state)->player_floor_idx)) {
        actor->state.w = 0x01010000;
        ((ZombieAmbushGameState *)g_game_state)->player_invuln_flg |= 0x80;
    }
}

void zombie_crawl_ambush_update(ZombiePlayDeadActor *actor) {
    if (actor->routine.b.r2 == 0) {
        actor->routine.b.r2 = 1U;
        actor->anim_state = 0x17000000;
    }
}

void zombie_feast_check(void) {

}
