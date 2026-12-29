/* enemies/zombie/em_zombie_actions.c (2 TUs, profile=gcc281_o2_asn64) */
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
    union {
        s32 word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 phase;
        } bytes;
    } state;
    u8 pad08[0x5E];
    u16 yaw;
    u8 pad68[0x178];
    s16 vel_x;
    u8 pad1E2[6];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            u8 blend;
            u8 mode;
        } bytes;
    } anim_seq;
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
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 phase;
        } bytes;
    } state;
    u8 pad08[0x5E];
    s16 yaw;
    u8 pad68[0x178];
    s16 vel_x;
    u8 pad1E2[6];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            u8 blend;
            u8 mode;
        } bytes;
    } anim_seq;
    u8 pad1EC[0x48];
    Part178 *parts;
    u8 pad238[0xA2];
    s8 vomit_cooldown;
} ZombieVomitWork;
typedef struct {
    s32 flags;
    union {
        s32 word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 phase;
        } bytes;
    } state;
    u8 pad08[0x1A2];
    u16 spawn_flags;
    u8 pad1AC[0x3C];
    s32 anim_seq;
    u8 pad1EC[0x1A];
    s8 climb_flag_a;
    s8 climb_flag_b;
    u8 pad208[0x24];
    s32 extra_anim_hdr;
    s32 extra_anim_bank;
    u8 pad234[0x3B];
    u8 col_flags;
    u16 climb_trigger_flags;
} ZombieClimbOverWork;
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
extern u8 g_game_state[];

extern u32 actor_rand_u8(void);
extern void actor_pin_foot_ik_anchor(Work11 *, s32, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_calc_turn_step_yaw(void *, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s32);
extern void esp_spawn_basic(s32, s32, void *, void *);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void t64rq_bind_secondary_tex_variant(void *, void *, s32);
extern void skelanim_rebuild_hierarchy(void *, s32);
extern void zombie_apply_burn_fx(ZombieDamageWork *);
extern void zombie_apply_acid_fx(ZombieDamageWork *);
extern void zombie_apply_char_fx(ZombieDamageWork *);
extern void zombie_spawn_spark_fx(ZombieDamageWork *);
extern void zombie_down_damage(ZombieDamageWork *, s32, s32);

void zombie_feast_update(Work11 *zombie, s32 anim_tbl, s32 anim_data) {
    ZombieAnimIdTable8 tbl = k_zombie_feast_anim_tbl;
    SVECTOR6 vec;

    switch (zombie->rno.b.b2) {
    case ZOMBIE_FEAST_INIT:
        zombie->rno.b.b2 = 1;
        zombie->anim_seq.w = (tbl.a[actor_rand_u8() & 7] << 24) + 0x700;
        zombie->col_flags |= 0x80;
    case ZOMBIE_FEAST_CHEW:
        zombie->rno.b.b2 += skelanim_step_euler_keyframe(zombie, anim_tbl, anim_data, 0x200);
        if (zombie->anim_seq.b.b2 == 0) {
            actor_pin_foot_ik_anchor(zombie, 0, 1);
        }
        if (*zombie->anim_event_flags & 0x10000) {
            s32 p = zombie->parts_ptr;
            vec.vx = 200;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(0x13D0, (actor_rand_u8() & 0xFF) << 4, (void *)(p + 0xBF8), &vec);
        }
        if (!(zombie->spawn_flags & 0x4000)) {
            zombie->rno.b.b2 = 3;
        }
        break;
    case ZOMBIE_FEAST_LOOP:
        zombie->anim_seq.w = (tbl.a[actor_rand_u8() & 7] << 24) + 0x30000;
        zombie->rno.b.b2 = 1;
        break;
    case ZOMBIE_FEAST_STAND_INIT:
        zombie->rno.b.b2 = 4;
        zombie->anim_seq.w = 0x15000F00;
        zombie->feast_exit_timer = 2;
        zombie->col_flags &= 0x7F;
        zombie->status_bits |= 0x10;
        if (zombie->voice_cooldown == 0) {
            if (!(actor_rand_u8() & 1)) {
                if (actor_rand_u8() & 1) {
                    sndmgr_queue_actor_sfx(11, zombie);
                } else if (actor_rand_u8() & 1) {
                    sndmgr_queue_actor_sfx(10, zombie);
                }
            }
            zombie->voice_cooldown = 150;
        }
    case ZOMBIE_FEAST_STAND:
        if (skelanim_step_euler_keyframe(zombie, anim_tbl, anim_data, 0x100) != 0) {
            zombie->rno.b.b2 = 5;
            zombie->status_bits &= ~0x10;
        }
        break;
    case ZOMBIE_FEAST_DONE:
        zombie->rno.w = 0x01010000;
        zombie->col_flags &= 0x7F;
        zombie->status_bits &= ~0x10;
        break;
    case ZOMBIE_FEAST_TURN_INIT:
        zombie->rno.b.b2 = 7;
        zombie->anim_seq.w = ((actor_rand_u8() & 7) << 16) + 0x15000F00;
    case ZOMBIE_FEAST_TURN:
        actor_turn_toward_xz(zombie, ((GameState *)g_game_state)->s18000.player_x, ((GameState *)g_game_state)->s18000.player_z, 0x10);
        zombie->rno.b.b2 += skelanim_step_euler_keyframe(zombie, anim_tbl, anim_data, 0x10100);
        break;
    case ZOMBIE_FEAST_RESET:
        zombie->rno.b.b2 = 0;
        break;
    }
}

void zombie_shove_back_check(void) {

}

void zombie_shove_back_update(Work *zombie, s32 anim_tbl, s32 anim_data) {
    u8 tbl1[2][2] = { { 3, 3 }, { 4, 13 } };
    Arr6 tbl2 = k_zombie_shove_anim_tbl;

    switch (zombie->st.b.step) {
    case ZOMBIE_SHOVE_INIT:
        zombie->shove_variant = actor_rand_u8() & 1;
        zombie->anim_seq.w = (tbl1[zombie->shove_dir][zombie->shove_variant] << 24) + ((actor_rand_u8() & 3) << 16);
        if (zombie->shove_dir != 0 && zombie->shove_variant != 0) {
            zombie->anim_seq.b.b1 = (actor_rand_u8() & 3) + 0x14;
        }
        zombie->st.b.step = 1;
        zombie->vel_x = 0x190;
        zombie->vel_z = 0;
        zombie->stop_ticks = 0;
        zombie->knockback_angle = zombie->shove_dir * 0x800;
        zombie->status_bits &= ~0x10;
        zombie->status_bits |= 8;
        if (zombie->voice_cooldown == 0 && (actor_rand_u8() & 1)) {
            sndmgr_queue_actor_sfx(0xC, zombie);
            zombie->voice_cooldown = 0x96;
        }
    case ZOMBIE_SHOVE_SLIDE:
        actor_apply_local_vel_xz(zombie, zombie->knockback_angle);
        zombie->vel_x -= 0x1E;
        if (zombie->vel_x < 0) {
            zombie->vel_x = 0;
            zombie->stop_ticks++;
        }
        if (zombie->stop_ticks == 1) {
            if (((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 7) {
                zombie->st.w = 0x01050000;
                zombie->stagger_thresh = (actor_rand_u8() & 0xF) + 0x10;
                zombie->status_bits &= ~8;
                zombie->shove_variant = zombie->shove_dir;
                zombie->status_bits &= ~4;
                if (zombie->shove_variant != 0) {
                    zombie->status_bits |= 4;
                }
                zombie->anim_seq.w = (tbl2.b[zombie->shove_variant] << 24) + ((zombie->shove_variant * 5 + 10) << 16) + 0xF00;
                zombie->st.b.step = 1;
                zombie->posture_mode = 0;
                zombie->shove_dir = 0;
                zombie->status_bits |= 0x202;
                zombie->flags = (zombie->flags & ~0x0C000000) | 0x04000000;
                zombie->col_flags |= 0x80;
                zombie->spawn_flags |= 0x2000;
                if (zombie->voice_cooldown == 0) {
                    sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, zombie);
                    zombie->voice_cooldown = 0x96;
                }
                zombie->knockback_angle = 0;
                break;
            }
        }
        zombie->st.b.step += skelanim_step_euler_keyframe(zombie, anim_tbl, anim_data, 0x100);
        break;
    case ZOMBIE_SHOVE_RECOVER:
        zombie->st.w = 0x01010000;
        zombie->status_bits &= ~8;
        break;
    }
}

void zombie_window_break_check(void) {

}

void zombie_window_break_update(ZombieWindowWork *zombie) {
    u8 tbl[3] = { 0, 2, 4 };
    s16 r;

    zombie->window_flags |= 0x4000;
    switch (zombie->st.b.step) {
    case ZOMBIE_WINDOW_TURN_INIT:
        zombie->anim_seq = (zombie->gait_anim_id << 24) + ((actor_rand_u8() & 3) << 16) + 0xF00;
        zombie->st.b.step = 1;
        zombie->break_anim_group = 0;
        if (zombie->window_yaw_cfg & 0x4000) {
            zombie->break_anim_group = (actor_rand_u8() & 1) + 1;
        }
    case ZOMBIE_WINDOW_TURN:
        skelanim_step_euler_keyframe(zombie, zombie->skel_data, zombie->skel_anim_bank, 0x100);
        r = actor_calc_turn_step_yaw(zombie, zombie->window_yaw_cfg & 0xFFF, 0x20);
        zombie->yaw += r;
        if (r == 0) {
            zombie->st.b.step = 2;
        }
        break;
    case ZOMBIE_WINDOW_POUND_INIT:
        zombie->anim_seq = ((tbl[zombie->break_anim_group] + (actor_rand_u8() & 1)) << 24) + ((actor_rand_u8() & 7) << 16) + 0xF00;
        zombie->st.b.step = 3;
        zombie->break_timer = (actor_rand_u8() & 0x7F) + 0x3C;
    case ZOMBIE_WINDOW_POUND:
        if (skelanim_step_euler_keyframe(zombie, zombie->extra_anim_hdr, zombie->extra_anim_bank, 0x100)) {
            zombie->anim_seq = ((tbl[zombie->break_anim_group] + (actor_rand_u8() & 1)) << 24) + ((actor_rand_u8() & 7) << 16) + 0xF00;
        }
        zombie->window_flags &= 0x7FFF;
        if (*zombie->anim_event_flags & 0x10000) {
            zombie->window_flags |= 0x8000;
        }
        if (--zombie->break_timer == -1) {
            zombie->st.b.step = 4;
        }
        break;
    case ZOMBIE_WINDOW_DONE:
        zombie->st.w = 0x01010000;
        break;
    }
}

void zombie_fall_down_check(void) {

}

void zombie_fall_down_update(ZombieFallWork *zombie, s32 anim_tbl, s32 anim_data) {
    switch (zombie->state.b.b2) {
    case ZOMBIE_FALL_INIT:
        zombie->anim_seq.w = 0x0A000F00;
        zombie->state.b.b2 = 1;
        actor_turn_toward_xz(zombie, zombie->target_x, zombie->target_z, 0x80);
        zombie->fall_ticks = 0;
        zombie->posture_mode = 0;
        zombie->fall_dir = 0;
        zombie->status_bits = (zombie->status_bits & ~4) | 2;
        zombie->flags = (zombie->flags & 0xF3FFFFFF) | 0x04000000;
        zombie->col_flags |= 0x80;
        zombie->spawn_flags |= 0x2000;
        if (zombie->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xA : 0xB, zombie);
            zombie->voice_cooldown = 0x96;
        }
    case ZOMBIE_FALL_ANIM:
        if (++zombie->fall_ticks & 1) {
            actor_extract_anim_root_delta(zombie, anim_tbl, anim_data, 0);
        } else {
            zombie->vel_x >>= 2;
        }
        zombie->state.b.b2 += skelanim_step_euler_keyframe(zombie, anim_tbl, anim_data, 0x100);
        actor_apply_local_vel_xz(zombie, 0);
        if (zombie->anim_seq.b.b1 >= 0x12) {
            if ((s16)actor_calc_turn_step_xz(zombie, ((GState *)g_game_state)->player_x, ((GState *)g_game_state)->player_z, 0x100) == 0 &&
                zombie->target_dist < 0x708U &&
                !(((GState *)g_game_state)->grab_lock_flags & 0x80) &&
                zombie->floor_level == ((GState *)g_game_state)->player_floor) {
                zombie->state.w = 0x01010000;
                zombie->spawn_flags = (zombie->spawn_flags & 0xFFC0) | 1;
                ((GState *)g_game_state)->grab_lock_flags |= 0x80;
            }
        } else {
            actor_turn_toward_xz(zombie, zombie->target_x, zombie->target_z, 0x10);
        }
        break;
    case ZOMBIE_FALL_DOWN:
        zombie->state.w = 0x01050200;
        zombie->stagger_thresh = (actor_rand_u8() & 0xF) + 0x10;
        zombie->fall_variant = 0;
        break;
    }
}

void zombie_quick_turn_check(ZombieQuickTurnCheckWork *zombie) {
    u32 d = zombie->target_dist;

    if (zombie->state.b.b2 == 3 &&
        d < 0x514U &&
        !(((GameStateQuickTurnCheck *)g_game_state)->grab_lock_flags & 0x80) &&
        zombie->anim_frame < 0xBU &&
        zombie->floor_level == ((GameStateQuickTurnCheck *)g_game_state)->player_floor &&
        ((GameStateQuickTurnCheck *)g_game_state)->player_sub_state != 0xF) {
        if (!(zombie->status_bits & 0x20) &&
            actor_is_outside_yaw_cone(zombie->pos_buf, &g_player_pos, (s16)(zombie->yaw + 0x100), 0x100) == 0) {
            zombie->state.w = 0x01030000;
            ((GameStateQuickTurnCheck *)g_game_state)->grab_lock_flags |= 0x80;
        }
        if (!(zombie->status_bits & 0x40) &&
            actor_is_outside_yaw_cone(zombie->pos_buf, &g_player_pos, (s16)(zombie->yaw - 0x100), 0x100) == 0) {
            zombie->state.w = 0x01030000;
            ((GameStateQuickTurnCheck *)g_game_state)->grab_lock_flags |= 0x80;
        }
    }
}

void zombie_quick_turn_update(ZombieQuickTurnWork *zombie, s32 anim_tbl, s32 anim_data) {
    switch (zombie->state.bytes.step) {
    case ZOMBIE_QTURN_TURN_INIT:
        zombie->anim_seq.word = 0x19000700;
        zombie->state.bytes.step = 1;
        actor_turn_toward_xz(zombie, ((GameStateQuickTurn *)g_game_state)->player_x, ((GameStateQuickTurn *)g_game_state)->player_z, 0x20);
        zombie->turn_step = actor_calc_turn_step_xz(zombie, ((GameStateQuickTurn *)g_game_state)->player_x, ((GameStateQuickTurn *)g_game_state)->player_z, 0xBE);
        if (zombie->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(0xA, zombie);
            zombie->voice_cooldown = 0x96;
        }
        zombie->vel_x = 0xB;
    case ZOMBIE_QTURN_TURN:
        if (actor_calc_turn_step_xz(zombie, ((GameStateQuickTurn *)g_game_state)->player_x, ((GameStateQuickTurn *)g_game_state)->player_z, 0x140) == 0) {
            zombie->turn_step = 0;
            zombie->state.bytes.step = 2;
        }
        zombie->yaw += zombie->turn_step;
        if (skelanim_step_euler_keyframe(zombie, anim_tbl, anim_data, 0x200) != 0) {
            zombie->state.bytes.step = 2;
        }
        break;
    case ZOMBIE_QTURN_LUNGE_INIT:
        zombie->anim_seq.word = 0x1B000700;
        zombie->state.bytes.step = 3;
    case ZOMBIE_QTURN_LUNGE:
        actor_turn_toward_xz(zombie, ((GameStateQuickTurn *)g_game_state)->player_x, ((GameStateQuickTurn *)g_game_state)->player_z, 0x20);
        actor_extract_anim_root_delta(zombie, anim_tbl, anim_data, 0);
        if (skelanim_step_euler_keyframe(zombie, anim_tbl, anim_data, 0x200) != 0) {
            zombie->state.word = 0x01010000;
        }
        actor_apply_local_vel_xz(zombie, 0);
        if (zombie->anim_seq.bytes.frame == 0x19) {
            zombie->state.word = 0x01010000;
        }
        break;
    }
}

void zombie_respawn_reset_check(void) {

}

void zombie_respawn_reset_update(ZombieRespawnActor *actor, s32 anim_tbl, s32 anim_data) {
    s32 pad[2];
    Chunk8 gait_tbl;
    s32 tex_variant;
    Part178 *p;
    s32 cnt;
    s32 i, j;
    u32 init_flags;

    gait_tbl = k_zombie_respawn_gait_tbl;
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
    actor->gait_anim_id = gait_tbl.b[actor_rand_u8() & 7];
    actor->status_bits = 0;
    actor->action_sub = 0;
    actor->posture_mode = 0;
    {
        u32 r;
        r = actor_rand_u8();
        init_flags = 0x0C000001 | ((anim_tbl << 1) & 1);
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
    skelanim_step_euler_keyframe(actor, anim_tbl, anim_data, 0x100);
    if ((actor->spawn_type & 0x3F) == 6) {
        actor->routine_state = 0x01010000;
    }
    if (actor->enemy_id == 0x1F) {
        if (!(actor->tex_variant_cfg & 0xC0)) {
            tex_variant = (u8)((actor_rand_u8() & 0xFF) % 3U);
        }
        if (actor->tex_variant_cfg & 0x3F) {
            tex_variant = (actor->tex_variant_cfg & 0x3F) - 1;
        }
        p = actor->parts;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = actor->parts + 1;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = actor->parts + 2;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = actor->parts + 3;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = actor->parts + 4;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = actor->parts + 5;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = actor->parts + 6;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = actor->parts + 7;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = actor->parts + 9;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = actor->parts + 10;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = actor->parts + 12;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = actor->parts + 13;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = actor->parts + 16;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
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

void zombie_vomit_update(ZombieVomitWork *zombie, s32 anim_tbl, s32 anim_data) {
    u8 step;

    step = zombie->state.bytes.step;
    switch (step) {
    case ZOMBIE_VOMIT_INIT:
        zombie->anim_seq.word = 0x11000F00;
        zombie->state.bytes.step = 1U;
        zombie->vel_x = 0xB;
        /* fallthrough */
    case ZOMBIE_VOMIT_PLAY:
        if (zombie->anim_seq.bytes.frame == 0xA) {
            esp_spawn_basic(0x0A001000, zombie->yaw, &zombie->parts[8].mat, 0);
            sndmgr_queue_actor_sfx(5, zombie);
        }
        if (skelanim_step_euler_keyframe(zombie, anim_tbl, anim_data, 0x100) != 0) {
            zombie->state.word = 0x01000000;
            zombie->vomit_cooldown = 0x3C;
        }
        return;
    }
}

void zombie_climb_over_check(void) {

}

void zombie_climb_over_update(ZombieClimbOverWork *zombie) {
    u8 step;

    step = zombie->state.bytes.step;
    switch (step) {
    case ZOMBIE_CLIMB_WAIT:
        zombie->anim_seq = 0;
        skelanim_step_euler_keyframe(zombie, zombie->extra_anim_hdr, zombie->extra_anim_bank, 0x100);
        if (zombie->climb_trigger_flags & 1) {
            zombie->state.bytes.step = 1U;
            zombie->anim_seq = 0;
            return;
        }
        return;
    case ZOMBIE_CLIMB_ANIM:
        actor_extract_anim_root_delta(zombie, zombie->extra_anim_hdr, zombie->extra_anim_bank, 0);
        if (skelanim_step_euler_keyframe(zombie, zombie->extra_anim_hdr, zombie->extra_anim_bank, 0x100) != 0) {
            zombie->state.word = 0x01050600;
            zombie->climb_flag_b = 0;
            zombie->climb_flag_a = 0;
            zombie->col_flags &= 0x7F;
            zombie->spawn_flags &= 0xBFFF;
            zombie->flags &= ~8;
        }
        actor_apply_local_vel_xz(zombie, 0);
        break;
    }
}

void zombie_damage_dispatch(ZombieDamageWork *zombie, s32 anim_tbl, s32 anim_data) {
    SVECTOR vec;
    s32 lim;
    Part11 *p;
    Part11 *p15;

    if (((GameStateDamage *)g_game_state)->player_main_state == 5 && ((GameStateDamage *)g_game_state)->grab_enemy_ptr == zombie) {
        ((GameStateDamage *)g_game_state)->grab_lock_flags &= 0x7F;
        ((GameStateDamage *)g_game_state)->player_status_flags &= 0xED;
        zombie->flags &= ~0x1004;
        g_player_state_word = 0x01000000;
        ((GameStateDamage *)g_game_state)->player_flags &= ~0x1004;
    }
    if (zombie->spawn_flags & 1) {
        k_zombie_damage_posture_tbl[zombie->state.bytes.sub - 1](zombie, anim_tbl, anim_data);
        return;
    }
    if (zombie->status_bits & 0x10) {
        zombie_down_damage(zombie, anim_tbl, anim_data);
        return;
    }
    lim = 0;
    if ((zombie->spawn_flags & 0x40) && zombie->state.bytes.sub != 1) {
        lim = 0x17;
    }
    if (zombie->state.bytes.step == 0 && lim >= zombie->stagger_thresh) {
        if (zombie->posture_mode == 1 || zombie->state.bytes.sub == 1) {
            zombie->posture_mode = 1;
            zombie->state.word = 0x01050000;
            zombie->stagger_thresh = (actor_rand_u8() & 0xF) + 0x10;
            if ((u8)(zombie->hit_part_idx % 3) == 0) {
                p = &zombie->parts[1];
                vec.vx = 0;
                vec.vy = 800;
                vec.vz = 0;
                esp_spawn_basic(0x17D0, zombie->yaw, &p->world_mtx, &vec);
                return;
            }
            p = &zombie->parts[8];
            vec.vx = p->off_x;
            vec.vy = p->off_y + 500;
            vec.vz = p->off_z;
            p = zombie->parts;
            esp_spawn_basic(0x1000, zombie->yaw, &p->world_mtx, &vec);
            return;
        }
        zombie->posture_mode = 1;
    }
    if (zombie->status_bits & 2) {
        zombie->down_hit_flag = 1;
        zombie->state.word = 0x01050600;
        if (zombie->state.bytes.sub == 10 && !(zombie->spawn_flags & 0x80)) {
            zombie_apply_burn_fx(zombie);
            zombie->status_bits |= 0x800;
        }
        if (zombie->state.bytes.sub == 11) {
            zombie_apply_acid_fx(zombie);
        }
        if (zombie->state.bytes.sub == 9 && !(zombie->spawn_flags & 0x80)) {
            zombie_apply_char_fx(zombie);
        }
        if (zombie->state.bytes.sub == 14) {
            zombie_spawn_spark_fx(zombie);
        }
        if (zombie->state.bytes.sub == 16) {
            if (!(zombie->spawn_flags & 0x80) && zombie->burn_hits >= 9) {
                zombie_apply_burn_fx(zombie);
                zombie->status_bits |= 0x800;
            }
            zombie->burn_hits++;
        }
        return;
    }
    if (!(zombie->status_bits & 0x60) && zombie->hit_zone_b < 0 && (zombie->dmg_flags & 0xC0)) {
        sndmgr_queue_actor_sfx(9, zombie);
        if (zombie->dmg_flags & 0x80) {
            p = &zombie->parts[12];
            zombie->status_bits |= 0x40;
        } else {
            p = &zombie->parts[9];
            zombie->status_bits |= 0x20;
        }
        if ((actor_rand_u8() & 1) && zombie->enemy_id != 0x1E) {
            p15 = &zombie->parts[15];
            p->mesh_vtx_a = p15->mesh_vtx_a;
            p->mesh_prim_a = p15->mesh_prim_a;
            p->mesh_vtx_b = p15->mesh_vtx_b;
            p->mesh_prim_b = p15->mesh_prim_b;
        }
        esp_spawn_basic(0x1F40, (actor_rand_u8() & 0xFF) << 4, &p->world_mtx, NULL);
        p++;
        {
            u32 flg = p->flags;
            if (((GameStateDamage *)g_game_state)->gore_config_flags & 8) {
                flg |= 0x1062;
            }
            p->flags = flg;
        }
        p->gib_yaw = zombie->yaw + 0x800;
        p->gib_gravity = 10;
        p->gib_vel_y = -200;
        p->gib_timer = 0;
        p->gib_life = 50;
        p->gib_rot_x = 0;
        p->gib_rot_y = zombie->yaw;
        p->gib_rot_z = 0x400;
        esp_spawn_basic(0x1B58, (actor_rand_u8() & 0xFF) << 4, &p->world_mtx, NULL);
    }
    k_zombie_damage_weapon_tbl[zombie->state.bytes.sub - 1][zombie->hit_part_idx](zombie, anim_tbl, anim_data);
}
