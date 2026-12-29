/* Merged Pure-C TU: ovl11/ovl11_mod_02 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef enum ZombieFeastStep {
    ZOMBIE_FEAST_INIT       = 0,
    ZOMBIE_FEAST_CHEW       = 1,
    ZOMBIE_FEAST_LOOP       = 2,
    ZOMBIE_FEAST_STAND_INIT = 3,
    ZOMBIE_FEAST_STAND      = 4,
    ZOMBIE_FEAST_DONE       = 5,
    ZOMBIE_FEAST_TURN_INIT  = 6,
    ZOMBIE_FEAST_TURN       = 7,
    ZOMBIE_FEAST_RESET      = 8
} ZombieFeastStep;

typedef enum ZombieShoveStep {
    ZOMBIE_SHOVE_INIT    = 0,
    ZOMBIE_SHOVE_SLIDE   = 1,
    ZOMBIE_SHOVE_RECOVER = 2
} ZombieShoveStep;

typedef enum ZombieWindowBreakStep {
    ZOMBIE_WINDOW_TURN_INIT  = 0,
    ZOMBIE_WINDOW_TURN       = 1,
    ZOMBIE_WINDOW_POUND_INIT = 2,
    ZOMBIE_WINDOW_POUND      = 3,
    ZOMBIE_WINDOW_DONE       = 4
} ZombieWindowBreakStep;

typedef enum ZombieFallDownStep {
    ZOMBIE_FALL_INIT = 0,
    ZOMBIE_FALL_ANIM = 1,
    ZOMBIE_FALL_DOWN = 2
} ZombieFallDownStep;

typedef enum ZombieQuickTurnStep {
    ZOMBIE_QTURN_TURN_INIT  = 0,
    ZOMBIE_QTURN_TURN       = 1,
    ZOMBIE_QTURN_LUNGE_INIT = 2,
    ZOMBIE_QTURN_LUNGE      = 3
} ZombieQuickTurnStep;

typedef enum ZombieVomitStep {
    ZOMBIE_VOMIT_INIT = 0,
    ZOMBIE_VOMIT_PLAY = 1
} ZombieVomitStep;

typedef enum ZombieClimbOverStep {
    ZOMBIE_CLIMB_WAIT = 0,
    ZOMBIE_CLIMB_ANIM = 1
} ZombieClimbOverStep;

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} SVECTOR6;
typedef struct {
    u8 pad0[4];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } rno;
    u8 pad8[0x1A2];
    u16 spawn_flags;
    u8 pad1AC[0x3C];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_seq;
    u8 pad1EC[0x28];
    u32 *anim_event_flags;
    u8 pad218[0x1C];
    s32 parts_ptr;
    u8 pad238[0x37];
    u8 col_flags;
    u8 pad270[0x46];
    u16 status_bits;
    u8 pad2B8[0x18];
    u8 feast_exit_timer;
    u8 pad2D1[4];
    u8 voice_cooldown;
} Work11;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 player_x;
        s32 player_y;
        s32 player_z;
    } s18000;
} GameState;
typedef struct {
    u8 a[8];
} ZombieAnimIdTable8;
typedef struct {
    u8 b[6];
} Arr6;
typedef struct {
    u32 flags;
    union {
        u32 w;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 phase;
        } b;
    } st;
    u8 pad08[0x1A2];
    u16 spawn_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    u8 pad1E2[0x2];
    s16 vel_z;
    u8 pad1E6[0x2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim_seq;
    u8 pad1EC[0x8];
    s16 knockback_angle;
    s16 stop_ticks;
    u8 pad1F8[0xE];
    s8 shove_variant;
    s8 shove_dir;
    u8 pad208[0x67];
    u8 col_flags;
    u8 pad270[0x46];
    u16 status_bits;
    u8 pad2B8[0x6];
    u8 posture_mode;
    u8 stagger_thresh;
    u8 pad2C0[0x15];
    u8 voice_cooldown;
} Work;
typedef struct {
    u32 flags;
    union {
        u32 w;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 phase;
        } b;
    } st;
    u8 pad08[0x5E];
    u16 yaw;
    u8 pad68[0x13C];
    s32 skel_data;
    u8 pad1A8[0x40];
    u32 anim_seq;
    u8 pad1EC[0x8];
    s16 break_timer;
    u8 pad1F6[0x10];
    s8 break_anim_group;
    u8 pad207[0xD];
    u32 *anim_event_flags;
    s32 skel_anim_bank;
    u8 pad21C[0x10];
    s32 extra_anim_hdr;
    s32 extra_anim_bank;
    u8 pad234[0x3C];
    u16 window_yaw_cfg;
    u16 window_flags;
    u8 pad274[0x40];
    u8 gait_anim_id;
} ZombieWindowWork;
typedef struct {
    u32 flags;
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x19A];
    u8 floor_level;
    u8 pad1A3[7];
    u16 spawn_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    u8 pad1E2[6];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } anim_seq;
    u8 pad1EC[8];
    u16 fall_ticks;
    u8 pad1F6[0x10];
    s8 fall_variant;
    s8 fall_dir;
    u8 pad208[0x58];
    s16 target_x;
    s16 target_z;
    u8 pad264[0xB];
    u8 col_flags;
    u8 pad270[0x1C];
    u32 target_dist;
    u8 pad290[0x26];
    u16 status_bits;
    u8 pad2B8[6];
    s8 posture_mode;
    u8 stagger_thresh;
    u8 pad2C0[0x15];
    u8 voice_cooldown;
} ZombieFallWork;
typedef struct {
    u8 pad00[0x19AA8];
    s32 player_x;
    s32 player_y;
    s32 player_z;
    u8 pad19AB4[0x19C22 - 0x19AB4];
    u8 player_floor;
    u8 pad19C23[0x19CEF - 0x19C23];
    u8 grab_lock_flags;
} GState;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x20];
    u8 pos_buf[0x3E];
    u16 yaw;
    u8 pad68[0x13A];
    u8 floor_level;
    u8 pad1A3[0x46];
    u8 anim_frame;
    u8 pad1EA[0xA2];
    u32 target_dist;
    u8 pad290[0x26];
    u16 status_bits;
} ZombieQuickTurnCheckWork;
typedef struct {
    u8 pad00[0x19A88];
    u8 player_sub_state;
    u8 pad19A89[0x199];
    u8 player_floor;
    u8 pad19C23[0xCC];
    u8 grab_lock_flags;
} GameStateQuickTurnCheck;
typedef struct {
    u32 flags;
    s32 state_word;
    u8 pad08[0x5E];
    u16 yaw;
    u8 pad68[0x178];
    s16 vel_x;
    u8 pad1E2[6];
    s32 anim_seq;
    u8 pad1EC[8];
    u16 turn_step;
    u8 pad1F6[0xDF];
    u8 voice_cooldown;
} ZombieQuickTurnWork;
typedef struct {
    u8 pad0[0x19AA8];
    s32 player_x;
    s32 pad19AAC;
    s32 player_z;
} GameStateQuickTurn;
typedef struct {
    u8 b[8];
} Chunk8;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    s32 flags;
    s32 part_state;
    u16 m[3][3];
    u8 pad1A[0x38 - 0x1A];
    Chunk32 mat;
    s32 alpha_w;
    s16 alpha_h;
    u8 pad5E[2];
    s32 tint_rgba;
    u8 pad64[0x130 - 0x64];
    s16 rot_euler[6];
    u8 pad13C[0x178 - 0x13C];
} Part178;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 flags;
    u8 pad04[0x1A];
    u16 off_x;
    u8 pad20[2];
    u16 off_y;
    u8 pad24[2];
    u16 off_z;
    s16 gib_yaw;
    s16 gib_vel_y;
    s16 gib_gravity;
    s16 gib_rot_x;
    s16 gib_rot_y;
    s16 gib_rot_z;
    u8 pad34[4];
    u8 world_mtx[0x7C];
    u32 mesh_vtx_a;
    u32 mesh_vtx_b;
    u32 mesh_prim_a;
    u32 mesh_prim_b;
    u8 padC4[0x4D];
    s8 gib_life;
    u8 pad112[0xC];
    s16 gib_timer;
    u8 pad120[0x58];
} Part11;
typedef struct {
    u32 flags;
    s32 routine_state;
    u8 enemy_id;
    u8 pad09[0x123];
    s16 col_w;
    s16 col_d;
    s16 col_off_x;
    s16 col_off_z;
    s16 col_y_min;
    s16 col_rad_a;
    s16 col_rad_b;
    s16 col_y_max;
    u8 pad13C[0x67];
    u8 part_count;
    s32 skel_data;
    u8 pad1A8[2];
    u16 spawn_type;
    u8 pad1AC[0x3C];
    s32 anim_state;
    u8 pad1EC[1];
    s8 hit_zone_a;
    s8 hit_zone_b;
    s8 hit_zone_c;
    u8 pad1F0[2];
    u16 hp;
    u8 pad1F4[0x40];
    Part178 *parts;
    u8 pad238[0x2C];
    s16 dmg_timer_a;
    u8 pad266[2];
    s16 dmg_timer_b;
    u8 pad26A[1];
    u8 tex_variant_cfg;
    s16 dmg_flags;
    u8 pad26E[1];
    s8 stun_timer;
    u8 pad270[0xA];
    s16 model_scale;
    u8 pad27C[8];
    s32 col_layer;
    u8 pad288[0x2C];
    u8 gait_anim_id;
    s8 action_sub;
    s16 status_bits;
    u8 pad2B8[6];
    s8 posture_mode;
    s8 stagger_thresh;
    u8 pad2C0[0xC];
    s8 grab_flag_a;
    s8 grab_flag_b;
} ZombieRespawnActor;
typedef struct ZombieDamageWork ZombieDamageWork;
struct ZombieDamageWork {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 phase;
        } bytes;
    } state;
    u8 enemy_id;
    u8 pad09[0x5D];
    s16 yaw;
    u8 pad68[0x142];
    u16 spawn_flags;
    u8 pad1AC[0x42];
    s8 hit_zone_b;
    u8 pad1EF[0x18];
    s8 down_hit_flag;
    u8 pad208[0x2C];
    Part11 *parts;
    u8 pad238[0x34];
    u16 dmg_flags;
    u8 hit_part_idx;
    u8 pad26F[0x47];
    u16 status_bits;
    u8 pad2B8[6];
    u8 posture_mode;
    s8 stagger_thresh;
    u8 pad2C0[0x16];
    u8 burn_hits;
};
typedef struct {
    u8 pad0[0x19A80];
    u32 player_flags;
    u8 player_main_state;
    u8 pad19A85[0x24B];
    ZombieDamageWork *grab_enemy_ptr;
    u8 pad19CD4[8];
    u8 player_status_flags;
    u8 pad19CDD[0x12];
    u8 grab_lock_flags;
    u8 pad19CF0[0x7C72];
    u8 gore_config_flags;
} GameStateDamage;

extern const ZombieAnimIdTable8 k_zombie_feast_anim_tbl;
extern Arr6 k_zombie_shove_anim_tbl;
extern s32 g_player_pos;
extern Chunk32 k_gte_identity_mtx;
extern u16 k_gte_identity_rot3x3[3][3];
extern Chunk8 k_zombie_respawn_gait_tbl;
extern u16 k_zombie_hp_normal_tbl[];
extern u32 g_player_state_word;
extern void (*k_zombie_damage_weapon_tbl[][9])(ZombieDamageWork *, s32, s32);
extern void (*k_zombie_damage_posture_tbl[])(ZombieDamageWork *, s32, s32);

extern u32 actor_rand_u8(void);
extern void actor_pin_foot_ik_anchor(Work11 *, s32, s32);
extern s16 actor_calc_turn_step_yaw(void *, s32, s32);
extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s32);
extern void t64rq_bind_secondary_tex_variant(void *, void *, s32);
extern void skelanim_rebuild_hierarchy(void *, s32);
extern void zombie_apply_burn_fx(ZombieDamageWork *);
extern void zombie_apply_acid_fx(ZombieDamageWork *);
extern void zombie_apply_char_fx(ZombieDamageWork *);
extern void zombie_spawn_spark_fx(ZombieDamageWork *);
extern void zombie_down_damage(ZombieDamageWork *, s32, s32);

void zombie_feast_update(Work11 *arg0, s32 arg1, s32 arg2) {
    extern void actor_turn_toward_xz(Work11 *, s32, s32, s32);
    extern void esp_spawn_basic(s32, s32, s32, SVECTOR6 *);
    extern void sndmgr_queue_actor_sfx(s32, Work11 *);
    extern s32 skelanim_step_euler_keyframe(Work11 *, s32, s32, s32);
    extern GameState g_game_state;

    ZombieAnimIdTable8 tbl = k_zombie_feast_anim_tbl;
    SVECTOR6 vec;

    switch (arg0->rno.b.b2) {
    case ZOMBIE_FEAST_INIT:
        arg0->rno.b.b2 = 1;
        arg0->anim_seq.w = (tbl.a[actor_rand_u8() & 7] << 24) + 0x700;
        arg0->col_flags |= 0x80;
    case ZOMBIE_FEAST_CHEW:
        arg0->rno.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200);
        if (arg0->anim_seq.b.b2 == 0) {
            actor_pin_foot_ik_anchor(arg0, 0, 1);
        }
        if (*arg0->anim_event_flags & 0x10000) {
            s32 p = arg0->parts_ptr;
            vec.vx = 200;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(0x13D0, (actor_rand_u8() & 0xFF) << 4, p + 0xBF8, &vec);
        }
        if (!(arg0->spawn_flags & 0x4000)) {
            arg0->rno.b.b2 = 3;
        }
        break;
    case ZOMBIE_FEAST_LOOP:
        arg0->anim_seq.w = (tbl.a[actor_rand_u8() & 7] << 24) + 0x30000;
        arg0->rno.b.b2 = 1;
        break;
    case ZOMBIE_FEAST_STAND_INIT:
        arg0->rno.b.b2 = 4;
        arg0->anim_seq.w = 0x15000F00;
        arg0->feast_exit_timer = 2;
        arg0->col_flags &= 0x7F;
        arg0->status_bits |= 0x10;
        if (arg0->voice_cooldown == 0) {
            if (!(actor_rand_u8() & 1)) {
                if (actor_rand_u8() & 1) {
                    sndmgr_queue_actor_sfx(11, arg0);
                } else if (actor_rand_u8() & 1) {
                    sndmgr_queue_actor_sfx(10, arg0);
                }
            }
            arg0->voice_cooldown = 150;
        }
    case ZOMBIE_FEAST_STAND:
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            arg0->rno.b.b2 = 5;
            arg0->status_bits &= ~0x10;
        }
        break;
    case ZOMBIE_FEAST_DONE:
        arg0->rno.w = 0x01010000;
        arg0->col_flags &= 0x7F;
        arg0->status_bits &= ~0x10;
        break;
    case ZOMBIE_FEAST_TURN_INIT:
        arg0->rno.b.b2 = 7;
        arg0->anim_seq.w = ((actor_rand_u8() & 7) << 16) + 0x15000F00;
    case ZOMBIE_FEAST_TURN:
        actor_turn_toward_xz(arg0, g_game_state.s18000.player_x, g_game_state.s18000.player_z, 0x10);
        arg0->rno.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x10100);
        break;
    case ZOMBIE_FEAST_RESET:
        arg0->rno.b.b2 = 0;
        break;
    }
}

void zombie_shove_back_check(void) {

}

void zombie_shove_back_update(Work *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(Work *, s32);
    extern void sndmgr_queue_actor_sfx(s32, Work *);
    extern s32 skelanim_step_euler_keyframe(Work *, s32, s32, s32);

    u8 tbl1[2][2] = { { 3, 3 }, { 4, 13 } };
    Arr6 tbl2 = k_zombie_shove_anim_tbl;

    switch (arg0->st.b.step) {
    case ZOMBIE_SHOVE_INIT:
        arg0->shove_variant = actor_rand_u8() & 1;
        arg0->anim_seq.w = (tbl1[arg0->shove_dir][arg0->shove_variant] << 24) + ((actor_rand_u8() & 3) << 16);
        if (arg0->shove_dir != 0 && arg0->shove_variant != 0) {
            arg0->anim_seq.b.b1 = (actor_rand_u8() & 3) + 0x14;
        }
        arg0->st.b.step = 1;
        arg0->vel_x = 0x190;
        arg0->vel_z = 0;
        arg0->stop_ticks = 0;
        arg0->knockback_angle = arg0->shove_dir * 0x800;
        arg0->status_bits &= ~0x10;
        arg0->status_bits |= 8;
        if (arg0->voice_cooldown == 0 && (actor_rand_u8() & 1)) {
            sndmgr_queue_actor_sfx(0xC, arg0);
            arg0->voice_cooldown = 0x96;
        }
    case ZOMBIE_SHOVE_SLIDE:
        actor_apply_local_vel_xz(arg0, arg0->knockback_angle);
        arg0->vel_x -= 0x1E;
        if (arg0->vel_x < 0) {
            arg0->vel_x = 0;
            arg0->stop_ticks++;
        }
        if (arg0->stop_ticks == 1) {
            if (((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 7) {
                arg0->st.w = 0x01050000;
                arg0->stagger_thresh = (actor_rand_u8() & 0xF) + 0x10;
                arg0->status_bits &= ~8;
                arg0->shove_variant = arg0->shove_dir;
                arg0->status_bits &= ~4;
                if (arg0->shove_variant != 0) {
                    arg0->status_bits |= 4;
                }
                arg0->anim_seq.w = (tbl2.b[arg0->shove_variant] << 24) + ((arg0->shove_variant * 5 + 10) << 16) + 0xF00;
                arg0->st.b.step = 1;
                arg0->posture_mode = 0;
                arg0->shove_dir = 0;
                arg0->status_bits |= 0x202;
                arg0->flags = (arg0->flags & ~0x0C000000) | 0x04000000;
                arg0->col_flags |= 0x80;
                arg0->spawn_flags |= 0x2000;
                if (arg0->voice_cooldown == 0) {
                    sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, arg0);
                    arg0->voice_cooldown = 0x96;
                }
                arg0->knockback_angle = 0;
                break;
            }
        }
        arg0->st.b.step += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        break;
    case ZOMBIE_SHOVE_RECOVER:
        arg0->st.w = 0x01010000;
        arg0->status_bits &= ~8;
        break;
    }
}

void zombie_window_break_check(void) {

}

void zombie_window_break_update(ZombieWindowWork *arg0) {
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);

    u8 tbl[3] = { 0, 2, 4 };
    s16 r;

    arg0->window_flags |= 0x4000;
    switch (arg0->st.b.step) {
    case ZOMBIE_WINDOW_TURN_INIT:
        arg0->anim_seq = (arg0->gait_anim_id << 24) + ((actor_rand_u8() & 3) << 16) + 0xF00;
        arg0->st.b.step = 1;
        arg0->break_anim_group = 0;
        if (arg0->window_yaw_cfg & 0x4000) {
            arg0->break_anim_group = (actor_rand_u8() & 1) + 1;
        }
    case ZOMBIE_WINDOW_TURN:
        skelanim_step_euler_keyframe(arg0, arg0->skel_data, arg0->skel_anim_bank, 0x100);
        r = actor_calc_turn_step_yaw(arg0, arg0->window_yaw_cfg & 0xFFF, 0x20);
        arg0->yaw += r;
        if (r == 0) {
            arg0->st.b.step = 2;
        }
        break;
    case ZOMBIE_WINDOW_POUND_INIT:
        arg0->anim_seq = ((tbl[arg0->break_anim_group] + (actor_rand_u8() & 1)) << 24) + ((actor_rand_u8() & 7) << 16) + 0xF00;
        arg0->st.b.step = 3;
        arg0->break_timer = (actor_rand_u8() & 0x7F) + 0x3C;
    case ZOMBIE_WINDOW_POUND:
        if (skelanim_step_euler_keyframe(arg0, arg0->extra_anim_hdr, arg0->extra_anim_bank, 0x100)) {
            arg0->anim_seq = ((tbl[arg0->break_anim_group] + (actor_rand_u8() & 1)) << 24) + ((actor_rand_u8() & 7) << 16) + 0xF00;
        }
        arg0->window_flags &= 0x7FFF;
        if (*arg0->anim_event_flags & 0x10000) {
            arg0->window_flags |= 0x8000;
        }
        if (--arg0->break_timer == -1) {
            arg0->st.b.step = 4;
        }
        break;
    case ZOMBIE_WINDOW_DONE:
        arg0->st.w = 0x01010000;
        break;
    }
}

void zombie_fall_down_check(void) {

}

void zombie_fall_down_update(ZombieFallWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(ZombieFallWork *, s32);
    extern void actor_turn_toward_xz(ZombieFallWork *, s32, s32, s32);
    extern s16 actor_calc_turn_step_xz(ZombieFallWork *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(ZombieFallWork *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, ZombieFallWork *);
    extern s32 skelanim_step_euler_keyframe(ZombieFallWork *, s32, s32, s32);
    extern GState g_game_state;

    switch (arg0->state.b.b2) {
    case ZOMBIE_FALL_INIT:
        arg0->anim_seq.w = 0x0A000F00;
        arg0->state.b.b2 = 1;
        actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x80);
        arg0->fall_ticks = 0;
        arg0->posture_mode = 0;
        arg0->fall_dir = 0;
        arg0->status_bits = (arg0->status_bits & ~4) | 2;
        arg0->flags = (arg0->flags & 0xF3FFFFFF) | 0x04000000;
        arg0->col_flags |= 0x80;
        arg0->spawn_flags |= 0x2000;
        if (arg0->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xA : 0xB, arg0);
            arg0->voice_cooldown = 0x96;
        }
    case ZOMBIE_FALL_ANIM:
        if (++arg0->fall_ticks & 1) {
            actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        } else {
            arg0->vel_x >>= 2;
        }
        arg0->state.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(arg0, 0);
        if (arg0->anim_seq.b.b1 >= 0x12) {
            if (actor_calc_turn_step_xz(arg0, g_game_state.player_x, g_game_state.player_z, 0x100) == 0 &&
                arg0->target_dist < 0x708U &&
                !(g_game_state.grab_lock_flags & 0x80) &&
                arg0->floor_level == g_game_state.player_floor) {
                arg0->state.w = 0x01010000;
                arg0->spawn_flags = (arg0->spawn_flags & 0xFFC0) | 1;
                g_game_state.grab_lock_flags |= 0x80;
            }
        } else {
            actor_turn_toward_xz(arg0, arg0->target_x, arg0->target_z, 0x10);
        }
        break;
    case ZOMBIE_FALL_DOWN:
        arg0->state.w = 0x01050200;
        arg0->stagger_thresh = (actor_rand_u8() & 0xF) + 0x10;
        arg0->fall_variant = 0;
        break;
    }
}

void zombie_quick_turn_check(ZombieQuickTurnCheckWork *arg0) {
    extern GameStateQuickTurnCheck g_game_state;

    u32 d = arg0->target_dist;

    if (arg0->state.b.b2 == 3 &&
        d < 0x514U &&
        !(g_game_state.grab_lock_flags & 0x80) &&
        arg0->anim_frame < 0xBU &&
        arg0->floor_level == g_game_state.player_floor &&
        g_game_state.player_sub_state != 0xF) {
        if (!(arg0->status_bits & 0x20) &&
            actor_is_outside_yaw_cone(arg0->pos_buf, &g_player_pos, (s16)(arg0->yaw + 0x100), 0x100) == 0) {
            arg0->state.w = 0x01030000;
            g_game_state.grab_lock_flags |= 0x80;
        }
        if (!(arg0->status_bits & 0x40) &&
            actor_is_outside_yaw_cone(arg0->pos_buf, &g_player_pos, (s16)(arg0->yaw - 0x100), 0x100) == 0) {
            arg0->state.w = 0x01030000;
            g_game_state.grab_lock_flags |= 0x80;
        }
    }
}

void zombie_quick_turn_update(ZombieQuickTurnWork *arg0, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(ZombieQuickTurnWork *, s32);
    extern void actor_turn_toward_xz(ZombieQuickTurnWork *, s32, s32, s32);
    extern s32 actor_calc_turn_step_xz(ZombieQuickTurnWork *, s32, s32, s32);
    extern void actor_extract_anim_root_delta(ZombieQuickTurnWork *, s32, s32, s32);
    extern void sndmgr_queue_actor_sfx(s32, ZombieQuickTurnWork *);
    extern s32 skelanim_step_euler_keyframe(ZombieQuickTurnWork *, s32, s32, s32);
    extern GameStateQuickTurn g_game_state;

    switch (*((u8 *)&arg0->state_word + 2)) {
    case ZOMBIE_QTURN_TURN_INIT:
        arg0->anim_seq = 0x19000700;
        *((u8 *)&arg0->state_word + 2) = 1;
        actor_turn_toward_xz(arg0, g_game_state.player_x, g_game_state.player_z, 0x20);
        arg0->turn_step = actor_calc_turn_step_xz(arg0, g_game_state.player_x, g_game_state.player_z, 0xBE);
        if (arg0->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(0xA, arg0);
            arg0->voice_cooldown = 0x96;
        }
        arg0->vel_x = 0xB;
    case ZOMBIE_QTURN_TURN:
        if (actor_calc_turn_step_xz(arg0, g_game_state.player_x, g_game_state.player_z, 0x140) == 0) {
            arg0->turn_step = 0;
            *((u8 *)&arg0->state_word + 2) = 2;
        }
        arg0->yaw += arg0->turn_step;
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            *((u8 *)&arg0->state_word + 2) = 2;
        }
        break;
    case ZOMBIE_QTURN_LUNGE_INIT:
        arg0->anim_seq = 0x1B000700;
        *((u8 *)&arg0->state_word + 2) = 3;
    case ZOMBIE_QTURN_LUNGE:
        actor_turn_toward_xz(arg0, g_game_state.player_x, g_game_state.player_z, 0x20);
        actor_extract_anim_root_delta(arg0, arg1, arg2, 0);
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x200) != 0) {
            arg0->state_word = 0x01010000;
        }
        actor_apply_local_vel_xz(arg0, 0);
        if (*((u8 *)&arg0->anim_seq + 1) == 0x19) {
            arg0->state_word = 0x01010000;
        }
        break;
    }
}

void zombie_respawn_reset_check(void) {

}

void zombie_respawn_reset_update(ZombieRespawnActor *actor, s32 arg1, s32 arg2) {
    extern void skelanim_step_euler_keyframe(void *, s32, s32, s32);

    s32 pad[2];
    Chunk8 sp18;
    s32 var_s1;
    Part178 *p;
    s32 cnt;
    s32 i, j;
    u32 init_flags;

    sp18 = k_zombie_respawn_gait_tbl;
    actor->routine_state = 0x01000000;
    skelanim_rebuild_hierarchy(actor, actor->skel_data);
    actor->dmg_flags = 0;
    actor->dmg_timer_b = 0;
    actor->dmg_timer_a = 0;
    actor->stun_timer = 0;
    actor->hp = k_zombie_hp_normal_tbl[actor_rand_u8() & 0xF];
    actor->hit_zone_a = 0xD;
    actor->hit_zone_b = 0xD;
    actor->hit_zone_c = 0xD;
    actor->gait_anim_id = sp18.b[actor_rand_u8() & 7];
    actor->status_bits = 0;
    actor->action_sub = 0;
    actor->posture_mode = 0;
    {
        u32 r;
        r = actor_rand_u8();
        init_flags = 0x0C000001 | ((arg1 << 1) & 1);
        do { r &= 0xF; } while (0);
        actor->col_rad_a = 0x1F4;
        actor->col_rad_b = 0x1F4;
        actor->col_w = 0x1F4;
        actor->col_d = 0x1F4;
        actor->stagger_thresh = r + 0x10;
    }
    actor->col_layer = 1;
    actor->col_y_min = -0x5DC;
    actor->col_y_max = 0x5DC;
    actor->grab_flag_a = 0;
    actor->grab_flag_b = 0;
    actor->col_off_x = 0;
    actor->col_off_z = 0;
    actor->flags = init_flags;
    if (actor->enemy_id == 0x13) {
        actor->model_scale = 0xE66;
    }
    if (actor->enemy_id == 0x1E) {
        actor->model_scale = 0xE66;
    }
    actor->anim_state = 0x01000000;
    skelanim_step_euler_keyframe(actor, arg1, arg2, 0x100);
    if ((actor->spawn_type & 0x3F) == 6) {
        actor->routine_state = 0x01010000;
    }
    if (actor->enemy_id == 0x1F) {
        if (!(actor->tex_variant_cfg & 0xC0)) {
            var_s1 = (u8)((actor_rand_u8() & 0xFF) % 3U);
        }
        if (actor->tex_variant_cfg & 0x3F) {
            var_s1 = (actor->tex_variant_cfg & 0x3F) - 1;
        }
        p = actor->parts;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 1;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 2;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 3;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 4;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 5;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 6;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 7;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 9;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 10;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 12;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 13;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
        p = actor->parts + 16;
        t64rq_bind_secondary_tex_variant(actor, p, var_s1);
    }
    p = actor->parts;
    cnt = actor->part_count;
    do {
        u16 *d;
        u16 *s;
        p->mat = k_gte_identity_mtx;
        d = &p->m[0][0];
        i = 2;
        s = &k_gte_identity_rot3x3[0][0];
        do {
            u16 *dp = d;
            u16 *sp;
            j = 2;
            sp = s;
            do {
                *dp++ = *sp++;
            } while (--j != -1);
            d += 3;
            s += 3;
        } while (--i != -1);
        p->part_state = 0;
        p->alpha_w = 0;
        p->alpha_h = 0;
        p->flags = 1;
        p->tint_rgba = 0x808080;
        p->rot_euler[0] = 0;
        p->rot_euler[1] = 0;
        p->rot_euler[2] = 0;
        p->rot_euler[3] = 0;
        p->rot_euler[4] = 0;
        p->rot_euler[5] = 0;
        p++;
        cnt--;
    } while (cnt != 0);
    actor->parts[15].flags = 0;
    actor->parts[16].flags = 0;
}

void zombie_vomit_check(void) {

}

void zombie_vomit_update(void *arg0, s32 arg1, s32 arg2) {
    extern s32 esp_spawn_basic();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case ZOMBIE_VOMIT_INIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0x11000F00;
        (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
        (*(s16 *)((s8 *)(arg0) + (0x1E0))) = 0xB;
        
    case ZOMBIE_VOMIT_PLAY:
        if ((*(u8 *)((s8 *)(arg0) + (0x1E9))) == 0xA) {
            esp_spawn_basic(0x0A001000, (*(s16 *)((s8 *)(arg0) + (0x66))), (*(s32 *)((s8 *)(arg0) + (0x234))) + 0xBF8, 0);
            sndmgr_queue_actor_sfx(5, arg0);
        }
        if (skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01000000;
            (*(s8 *)((s8 *)(arg0) + (0x2DA))) = 0x3C;
        }
        return;
    }
}

void zombie_climb_over_check(void) {

}

void zombie_climb_over_update(void *arg0) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    u8 temp_v1;

    temp_v1 = (*(u8 *)((s8 *)(arg0) + (6)));
    switch (temp_v1) {                              
    case ZOMBIE_CLIMB_WAIT:
        (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
        skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x100);
        if ((*(u16 *)((s8 *)(arg0) + (0x270))) & 1) {
            (*(u8 *)((s8 *)(arg0) + (6))) = 1U;
            (*(s32 *)((s8 *)(arg0) + (0x1E8))) = 0;
            return;
        }
        return;
    case ZOMBIE_CLIMB_ANIM:
        actor_extract_anim_root_delta(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0);
        if (skelanim_step_euler_keyframe(arg0, (*(s32 *)((s8 *)(arg0) + (0x22C))), (*(s32 *)((s8 *)(arg0) + (0x230))), 0x100) != 0) {
            (*(s32 *)((s8 *)(arg0) + (4))) = 0x01050600;
            (*(s8 *)((s8 *)(arg0) + (0x207))) = 0;
            (*(s8 *)((s8 *)(arg0) + (0x206))) = 0;
            (*(u8 *)((s8 *)(arg0) + (0x26F))) = (u8) ((*(u8 *)((s8 *)(arg0) + (0x26F))) & 0x7F);
            (*(u16 *)((s8 *)(arg0) + (0x1AA))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x1AA))) & 0xBFFF);
            (*(s32 *)(arg0)) = (s32) ((*(s32 *)(arg0)) & ~8);
        }
        actor_apply_local_vel_xz(arg0, 0);
        break;
    }
}

void zombie_damage_dispatch(ZombieDamageWork *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, ZombieDamageWork *);
    extern GameStateDamage g_game_state;

    SVECTOR vec;
    s32 lim;
    Part11 *p;
    Part11 *p15;

    if (g_game_state.player_main_state == 5 && g_game_state.grab_enemy_ptr == arg0) {
        g_game_state.grab_lock_flags &= 0x7F;
        g_game_state.player_status_flags &= 0xED;
        arg0->flags &= ~0x1004;
        g_player_state_word = 0x01000000;
        g_game_state.player_flags &= ~0x1004;
    }
    if (arg0->spawn_flags & 1) {
        k_zombie_damage_posture_tbl[arg0->state.bytes.sub - 1](arg0, arg1, arg2);
        return;
    }
    if (arg0->status_bits & 0x10) {
        zombie_down_damage(arg0, arg1, arg2);
        return;
    }
    lim = 0;
    if ((arg0->spawn_flags & 0x40) && arg0->state.bytes.sub != 1) {
        lim = 0x17;
    }
    if (arg0->state.bytes.step == 0 && lim >= arg0->stagger_thresh) {
        if (arg0->posture_mode == 1 || arg0->state.bytes.sub == 1) {
            arg0->posture_mode = 1;
            arg0->state.word = 0x01050000;
            arg0->stagger_thresh = (actor_rand_u8() & 0xF) + 0x10;
            if ((u8)(arg0->hit_part_idx % 3) == 0) {
                p = &arg0->parts[1];
                vec.vx = 0;
                vec.vy = 800;
                vec.vz = 0;
                esp_spawn_basic(0x17D0, arg0->yaw, &p->world_mtx, &vec);
                return;
            }
            p = &arg0->parts[8];
            vec.vx = p->off_x;
            vec.vy = p->off_y + 500;
            vec.vz = p->off_z;
            p = arg0->parts;
            esp_spawn_basic(0x1000, arg0->yaw, &p->world_mtx, &vec);
            return;
        }
        arg0->posture_mode = 1;
    }
    if (arg0->status_bits & 2) {
        arg0->down_hit_flag = 1;
        arg0->state.word = 0x01050600;
        if (arg0->state.bytes.sub == 10 && !(arg0->spawn_flags & 0x80)) {
            zombie_apply_burn_fx(arg0);
            arg0->status_bits |= 0x800;
        }
        if (arg0->state.bytes.sub == 11) {
            zombie_apply_acid_fx(arg0);
        }
        if (arg0->state.bytes.sub == 9 && !(arg0->spawn_flags & 0x80)) {
            zombie_apply_char_fx(arg0);
        }
        if (arg0->state.bytes.sub == 14) {
            zombie_spawn_spark_fx(arg0);
        }
        if (arg0->state.bytes.sub == 16) {
            if (!(arg0->spawn_flags & 0x80) && arg0->burn_hits >= 9) {
                zombie_apply_burn_fx(arg0);
                arg0->status_bits |= 0x800;
            }
            arg0->burn_hits++;
        }
        return;
    }
    if (!(arg0->status_bits & 0x60) && arg0->hit_zone_b < 0 && (arg0->dmg_flags & 0xC0)) {
        sndmgr_queue_actor_sfx(9, arg0);
        if (arg0->dmg_flags & 0x80) {
            p = &arg0->parts[12];
            arg0->status_bits |= 0x40;
        } else {
            p = &arg0->parts[9];
            arg0->status_bits |= 0x20;
        }
        if ((actor_rand_u8() & 1) && arg0->enemy_id != 0x1E) {
            p15 = &arg0->parts[15];
            p->mesh_vtx_a = p15->mesh_vtx_a;
            p->mesh_prim_a = p15->mesh_prim_a;
            p->mesh_vtx_b = p15->mesh_vtx_b;
            p->mesh_prim_b = p15->mesh_prim_b;
        }
        esp_spawn_basic(0x1F40, (actor_rand_u8() & 0xFF) << 4, &p->world_mtx, NULL);
        p++;
        {
            u32 flg = p->flags;
            if (g_game_state.gore_config_flags & 8) {
                flg |= 0x1062;
            }
            p->flags = flg;
        }
        p->gib_yaw = arg0->yaw + 0x800;
        p->gib_gravity = 10;
        p->gib_vel_y = -200;
        p->gib_timer = 0;
        p->gib_life = 50;
        p->gib_rot_x = 0;
        p->gib_rot_y = arg0->yaw;
        p->gib_rot_z = 0x400;
        esp_spawn_basic(0x1B58, (actor_rand_u8() & 0xFF) << 4, &p->world_mtx, NULL);
    }
    k_zombie_damage_weapon_tbl[arg0->state.bytes.sub - 1][arg0->hit_part_idx](arg0, arg1, arg2);
}
