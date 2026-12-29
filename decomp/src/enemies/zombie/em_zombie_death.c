/* enemies/zombie/em_zombie_death.c (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

enum ZombieFallSubState {
    ZOMBIE_FALL_INIT      = 0,
    ZOMBIE_FALL_PLAY_ANIM = 1,
    ZOMBIE_FALL_FINISH    = 2
};

enum ZombieCrawlDieSubState {
    ZOMBIE_CRAWL_DIE_INIT      = 0,
    ZOMBIE_CRAWL_DIE_PLAY_ANIM = 1,
    ZOMBIE_CRAWL_DIE_FINISH    = 2
};

enum ZombieHeadBlowSubState {
    ZOMBIE_HEADBLOW_INIT         = 0,
    ZOMBIE_HEADBLOW_RECOIL       = 1,
    ZOMBIE_HEADBLOW_BRANCH       = 2,
    ZOMBIE_HEADBLOW_COLLAPSE     = 3,
    ZOMBIE_HEADBLOW_FINISH       = 4,
    ZOMBIE_HEADBLOW_STUMBLE_INIT = 5,
    ZOMBIE_HEADBLOW_STUMBLE_WALK = 6
};

enum ZombieBlastSubState {
    ZOMBIE_BLAST_INIT         = 0,
    ZOMBIE_BLAST_COLLAPSE     = 1,
    ZOMBIE_BLAST_FINISH       = 2,
    ZOMBIE_BLAST_STUMBLE_INIT = 3,
    ZOMBIE_BLAST_STUMBLE_WALK = 4
};

enum ZombieBackFallSubState {
    ZOMBIE_BACKFALL_INIT      = 0,
    ZOMBIE_BACKFALL_PLAY_ANIM = 1,
    ZOMBIE_BACKFALL_FINISH    = 2
};

enum ZombieDownDieSubState {
    ZOMBIE_DOWN_DIE_INIT      = 0,
    ZOMBIE_DOWN_DIE_ANIM      = 1,
    ZOMBIE_DOWN_DIE_BLEND_OUT = 2,
    ZOMBIE_DOWN_DIE_FINISH    = 3
};

enum ZombieEventSubState {
    ZOMBIE_EVT_SUB_INIT = 0,
    ZOMBIE_EVT_SUB_LOOP = 1
};

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    u32 flags;
    u8 pad04[0x1A];
    u16 joint_x;
    u8 pad20[2];
    u16 joint_y;
    u8 pad24[2];
    u16 joint_z;
    u8 pad28[0x10];
    u8 world_mtx[0x28];
    u32 tint_color;
    u8 pad64[0xCC];
    s16 acid_rx;
    s16 acid_rz;
    s8 acid_vx;
    s8 acid_vz;
    s16 acid_param;
    u8 pad138[0x40];
} ZombieFallPart;
typedef struct {
    u32 flags;
    union {
        u32 word;
        struct {
            u8 main_state;
            u8 death_type;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0xC4];
    s16 hit_rx;
    s16 hit_rz;
    u8 pad130[4];
    s16 hit_oy;
    s16 hit_rad;
    s16 hit_w;
    s16 hit_h;
    u8 pad13C[0x6C];
    s16 water_y;
    u16 spawn_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    u8 pad1E2[6];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim;
    u8 pad1EC[6];
    s16 hp;
    u8 pad1F4[0x12];
    s8 fall_side;
    s8 acid_melt_flag;
    u8 pad208[0x2C];
    ZombieFallPart *parts;
    u8 pad238[0x24];
    u8 status_flags;
    u8 pad25D[0x11];
    u8 blood_var;
    u8 invuln_flags;
    u8 pad270[0x46];
    u16 zombie_flags;
} ZombieFallActor;
typedef struct {
    u8 pad0[0x19A5C];
    u32 status_flags;
} ZombieFallGameState;
typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
} ZombieCrawlVec3s;
typedef struct {
    u32 flags;
    union { s32 w; struct { u8 b0, b1, b2, b3; } b; } state;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x142];
    u16 spawn_flags;
    u8 pad1AC[0x3C];
    s32 anim_word;
    u8 pad1EC[0x48];
    u8 *parts_base;
    u8 pad238[0x24];
    u8 status_flags;
    u8 pad25D[0x12];
    u8 invuln_flags;
    u8 pad270[0x46];
    u16 zombie_flags;
} ZombieCrawlActor;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A80];
        s32 player_state_word;
    } s18000;
    u8 pad_gap[0x8000 - 0x1A84];
    struct {
        u8 pad0[0x1962];
        u8 game_config_flags;
    } s20000;
} ZombieHeadBlowGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} ZombieBlastVec3s;
typedef union {
    s32 w;
    struct { s16 hi, lo; } h;
} WordHalf;
typedef struct {
    u8 pad0[0x19AA8];
    WordHalf player_pos_x;
    s32 player_pos_y;
    WordHalf player_pos_z;
    u8 pad19AB4[0x7EAE];
    u8 game_config_flags;
} ZombieBlastGameState;
typedef struct {
    u8 pad0[0x1E];
    u16 joint_x;
    u8 pad20[2];
    u16 joint_y;
    u8 pad24[2];
    u16 joint_z;
    u8 pad28[0x10];
    u8 world_mtx[0xF9];
    u8 hit_part_idx;
    u8 pad132[0x46];
} ZombieBackFallPart;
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
    } state;
    u8 pad08[0x22];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x1AC];
    s16 vel_x;
    u8 pad1E2[2];
    s16 vel_z;
    u8 pad1E6[2];
    union {
        u32 w;
        struct {
            u8 b0;
            u8 b1;
            u8 b2;
            u8 b3;
        } b;
    } anim;
    u8 pad1EC[8];
    s16 hit_dir;
    u8 pad1F6[0x10];
    s8 fall_side;
    u8 pad207[0x2D];
    ZombieBackFallPart *parts;
    u8 pad238[0x24];
    u8 status_flags;
    u8 pad25D[0x12];
    u8 invuln_flags;
    u8 pad270[0x2C];
    ZombieBackFallPart *hit_part_ref;
    u8 pad2A0[0x16];
    u16 zombie_flags;
} ZombieBackFallActor;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AAA];
        s16 player_pos_x_lo;
        u8 pad1AAC[6];
        s16 player_pos_z_lo;
    } s18000;
} ZombieBackFallGameState;
typedef struct {
    u8 a[3][3];
} ZombieDownAnimTbl;
typedef struct {
    u32 flags;
    u8 pad04[0x1A];
    u16 joint_x;
    u8 pad20[2];
    u16 joint_y;
    u8 pad24[2];
    u16 joint_z;
    u8 pad28[0x10];
    u8 world_mtx[0x28];
    u32 tint_color;
    u8 pad64[0xCC];
    s16 acid_rx;
    s16 acid_rz;
    s8 acid_vx;
    s8 acid_vz;
    s16 acid_param;
    u8 pad138[0x40];
} ZombieDownPart;
typedef struct {
    u8 pad0[4];
    s32 state_word;
} ZombieDownStateHdr;
typedef struct {
    u8 pad0[4];
    u8 main_state;
    u8 death_type;
    u8 sub_state;
    u8 sub_timer;
    u8 pad08[0x5E];
    s16 rot_y;
    u8 pad68[0x142];
    u16 spawn_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    u8 pad1E2[6];
    s32 anim_word;
    u8 pad1EC[0x1B];
    s8 alt_die_flag;
    u8 pad208[0x2C];
    ZombieDownPart *parts;
    u8 pad238[0x24];
    u8 status_flags;
    u8 pad25D[0x12];
    u8 invuln_flags;
    u8 pad270[0x46];
    u16 zombie_flags;
    u8 pad2B8[0x18];
    u8 down_pose;
} ZombieDownActor;
typedef struct {
    u8 pad0[0x1E9];
    u8 anim_frame;
    u8 anim_blend;
} ZombieDownAnimView;

typedef struct {
    u8 pad0[4];
    u8 main_state;
    u8 sub_state;
    u8 step;
    u8 pad07[0x19D];
    s32 anim_data_ptr;
    u8 pad1A8[0x40];
    union {
        s32 word;
        struct {
            u8 idx;
            u8 frame;
            u8 blend;
            u8 flag;
        } b;
    } anim;
    u8 pad1EC[0x2C];
    s32 skel_data_ptr;
    u8 pad21C[0x44];
    s16 target_x;
    s16 target_z;
    u8 pad264[0x50];
    u8 event_anim_idx;
} ZombieEventActor;

extern s32 g_player_actor;
extern u8 g_game_state[];
extern ZombieDownAnimTbl k_zombie_down_die_anim_tbl;
extern void (*k_zombie_event_state_tbl[])();

extern s32 actor_same_facing_hemi(ZombieBackFallActor *, void *);
extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
extern u32 actor_rand_u8(void);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern void actor_set_defeated_flag(void *);
extern void esp_spawn_basic(s32, s32, void *, void *);
extern void esp_kill_by_bank_id(s32, s32, void *);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern u32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
extern void zombie_apply_burn_fx(void *);
extern void zombie_apply_acid_fx(void *);
extern void zombie_apply_char_fx(void *);
extern void zombie_spawn_spark_fx(void *);
void zombie_die_back_fall(ZombieBackFallActor *actor, s32 anim_seq, s32 skel_data);

void zombie_die_fall(ZombieFallActor *actor, s32 anim_seq, s32 skel_data) {
    u8 tbl[2] = { 1, 2 };
    SVECTOR vec;
    ZombieFallPart *p;

    switch (actor->state.parts.sub_state) {
    case ZOMBIE_FALL_INIT:
        actor->fall_side = actor_rand_u8() & 1;
        if (actor->zombie_flags & 0x2000) {
            actor->fall_side = 0;
        }
        actor->zombie_flags &= ~4;
        if (actor->fall_side != 0) {
            actor->zombie_flags |= 4;
        }
        {
            s32 side = actor->fall_side;
            u32 t = tbl[side];
            actor->status_flags |= 1;
            actor->state.parts.sub_state = 1;
            actor->invuln_flags |= 0x80;
            actor->anim.w = (t << 24) + (side * 0xA0000) + 0xF00;
        }
        if ((u8)(actor->blood_var % 3) != 0) {
            p = &actor->parts[8];
            vec.vx = p->joint_x;
            vec.vy = p->joint_y + 300;
            vec.vz = p->joint_z;
            p = actor->parts;
            esp_spawn_basic(0x1FA0, actor->rot_y, &p->world_mtx, &vec);
        } else {
            p = &actor->parts[1];
            vec.vx = 0;
            vec.vy = 800;
            vec.vz = 0;
            esp_spawn_basic(0x17D0, actor->rot_y, &p->world_mtx, &vec);
        }
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xD : 0xB, actor);
        actor_set_defeated_flag(actor);
        if (actor->state.parts.death_type == 10 && !(actor->spawn_flags & 0x80)) {
            zombie_apply_burn_fx(actor);
        }
        actor->acid_melt_flag = 0;
        if (actor->state.parts.death_type == 11) {
            zombie_apply_acid_fx(actor);
            if (actor_rand_u8() & 1) {
                ZombieFallPart *base = actor->parts;
                p = &base[8];
                base[8].flags |= 0x10;
                p->acid_param = -0x7FE2;
                p->acid_rx = 0;
                p->acid_rz = 0;
                p->acid_vx = 10;
                p->acid_vz = 10;
                p->tint_color = 0x304040;
                esp_spawn_basic(0x040F0FA0, actor->rot_y, &base[8].world_mtx, NULL);
                actor->acid_melt_flag = 1;
            }
        }
        if ((actor->state.parts.death_type == 9 || actor->state.parts.death_type == 17) && !(actor->spawn_flags & 0x80)) {
            zombie_apply_char_fx(actor);
        }
        if (actor->state.parts.death_type == 14) {
            zombie_spawn_spark_fx(actor);
        }
        if (actor->state.parts.death_type == 16 && !(actor->spawn_flags & 0x80)) {
            zombie_apply_burn_fx(actor);
        }
        actor->vel_x = 11;
    case ZOMBIE_FALL_PLAY_ANIM:
        if ((u8)(actor->blood_var % 3) != 0) {
            if (actor->anim.b.b1 >= actor->fall_side * 10 + 4 && actor->anim.b.b1 <= actor->fall_side * 10 + 16) {
                if (actor->anim.b.b1 & 1) {
                    p = &actor->parts[8];
                    vec.vx = p->joint_x;
                    vec.vy = p->joint_y + 500;
                    vec.vz = p->joint_z;
                    p = actor->parts;
                    esp_spawn_basic(((actor_rand_u8() & 0xFF) << 3) + 0xFD0,
                                  (actor_rand_u8() & 0xFF) << 4,
                                  &p->world_mtx, &vec);
                }
            }
        }
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100);
        if (actor->anim.b.b2 == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        break;
    case ZOMBIE_FALL_FINISH:
        actor->state.word = 0x07000000;
        if (!(actor_rand_u8() & 3) && !(actor->zombie_flags & 4) && actor->water_y == 0 && actor->acid_melt_flag == 0 &&
            !(((ZombieFallGameState *)g_game_state)->status_flags & 0x10000000)) {
            actor->hit_rad = 200;
            actor->hit_w = 200;
            actor->hit_rx = 200;
            actor->hit_rz = 200;
            actor->hit_oy = -350;
            actor->hit_h = 350;
            actor->hp = 1;
            actor->flags = (actor->flags & 0xF3FFFFFF) | 0x04000000;
            actor->spawn_flags = 0x2001;
            if (!(actor_rand_u8() & 7)) {
                actor->state.word = 0x01000000;
            } else {
                actor->state.word = 0x01020000;
            }
            actor->invuln_flags &= 0x7F;
        }
        break;
    }
}

void zombie_crawl_die(ZombieCrawlActor *actor, s32 anim_seq, s32 skel_data) {
    u8 tbl[2] = { 1, 2 };
    ZombieCrawlVec3s blood_pos;

    switch (actor->state.b.b2) {
    case ZOMBIE_CRAWL_DIE_INIT:
        {
            u8 *p234;
            actor->anim_word = 0x07000F00;
            actor->state.b.b2 = 1;
            actor->zombie_flags &= ~4;
            p234 = actor->parts_base;
            actor->status_flags |= 1;
            actor->invuln_flags |= 0x80;
            blood_pos.vx = 0;
            blood_pos.vy = 0x12C;
            blood_pos.vz = 0;
            esp_spawn_basic(0x1FA0, actor->rot_y, p234 + 0x38, &blood_pos);
        }
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xD : 0xB, actor);
        actor_set_defeated_flag(actor);
        if (actor->state.b.b1 == 0xA && !(actor->spawn_flags & 0x80)) {
            zombie_apply_burn_fx(actor);
        }
        if (actor->state.b.b1 == 0xB && !(actor->zombie_flags & 0x1000)) {
            zombie_apply_acid_fx(actor);
        }
        if ((actor->state.b.b1 == 9 || actor->state.b.b1 == 0x11) && !(actor->spawn_flags & 0x80)) {
            zombie_apply_char_fx(actor);
        }
        if (actor->state.b.b1 == 0xE) {
            zombie_spawn_spark_fx(actor);
        }
    case ZOMBIE_CRAWL_DIE_PLAY_ANIM:
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100);
        break;
    case ZOMBIE_CRAWL_DIE_FINISH:
        actor->state.w = 0x07000000;
        break;
    }
}

typedef struct {
    u32 flags;
    u8 pad04[0x1A];
    s16 joint_x;
    u8 pad20[2];
    s16 joint_y;
    u8 pad24[2];
    s16 joint_z;
    u16 fly_yaw;
    s16 fly_pitch;
    s16 fly_speed;
    s16 fly_roll;
    u16 spin_yaw;
    s16 spin_rate;
    u8 pad34[4];
    u8 world_mtx[0x28];
    s32 blood_color;
    u8 pad64[0x44];
    s32 mesh_a;
    s32 mesh_b;
    s32 mesh_c;
    s32 mesh_d;
    u8 padB8[0xC];
    u16 mesh_h0;
    u16 mesh_h1;
    s32 mesh_e;
    s32 mesh_f;
    u8 padD0[0x41];
    u8 detach_timer;
    u8 pad112[0xC];
    s16 detach_vel;
    u8 pad120[0x10];
    union {
        struct {
            s32 fade_rate;
            s32 fade_color;
        } dissolve;
        struct {
            s16 dir_yaw;
            s16 vel_y;
            s16 vel_xz;
            s16 step_a;
            s16 step_b;
            s16 pad_13a;
            s16 gravity;
        } gib;
    } fx;
    u8 pad140[0x38];
} ZombieDeathPart;

typedef struct {
    u8 pad00[4];
    union {
        s32 word;
        struct {
            u8 main_state;
            u8 death_type;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad08[0x22];
    s16 pos_x_lo;
    u8 pad2C[6];
    s16 pos_z_lo;
    u8 pad34[0x32];
    union {
        s16 s;
        u16 u;
    } yaw;
    u8 pad68[0x13C];
    s32 anim_bank_a;
    u8 pad1A8[2];
    u16 spawn_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    union {
        s32 word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 blend_step;
            u8 flags;
        } parts;
    } anim;
    u8 pad1EC[8];
    s16 wait_timer;
    union {
        s16 s;
        u16 u;
    } blood_timer;
    u8 pad1F8[0xE];
    s8 fall_side;
    s8 blow_side;
    u8 pad208[0x10];
    s32 anim_bank_b;
    u8 pad21C[0x18];
    ZombieDeathPart *parts;
    u8 pad238[0x24];
    u8 status_flags;
    u8 pad25D[3];
    s16 nav_x;
    s16 nav_z;
    u8 pad264[8];
    u16 hit_flags;
    u8 pad26E[1];
    u8 invuln_flags;
    u8 pad270[0x44];
    u8 walk_anim_id;
    u8 pad2B5[1];
    u16 zombie_flags;
    u8 pad2B8[0x15];
    u8 back_fall_flag;
} ZombieDeathActor;

void zombie_die_head_blowoff(ZombieDeathActor *actor, s32 anim_seq, s32 skel_data) {
    s16 recoil_vel_tbl[2] = { -450, 250 };
    SVECTOR blood_pos;
    u8 fall_anim_tbl[2] = { 2, 1 };

    if (actor->back_fall_flag == 1) {
        zombie_die_back_fall((ZombieBackFallActor *)actor, anim_seq, skel_data);
        return;
    }

    switch (actor->state.parts.sub_state) {
    case ZOMBIE_HEADBLOW_INIT: {
        ZombieDeathPart *p;
        if ((actor_rand_u8() & 3) != 0 && ((ZombieHeadBlowGameState *)g_game_state)->s18000.player_state_word >= 0 && actor->state.parts.death_type != 9 && actor->state.parts.death_type != 0x11) {
            actor->back_fall_flag = 1;
            zombie_die_back_fall((ZombieBackFallActor *)actor, anim_seq, skel_data);
            return;
        }
        if ((actor->state.parts.death_type == 9 || actor->state.parts.death_type == 0x11) && !(actor->spawn_flags & 0x80)) {
            zombie_apply_char_fx(actor);
        }
        if ((((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 7)) & 3) != 0 && actor->state.parts.death_type == 9) {
            actor->back_fall_flag = 1;
            zombie_die_back_fall((ZombieBackFallActor *)actor, anim_seq, skel_data);
            return;
        }
        actor->blow_side = (actor->hit_flags & 0x20) >> 5;
        actor->zombie_flags &= ~4;
        if (actor->blow_side == 0) {
            actor->zombie_flags |= 4;
        }
        actor->state.parts.sub_state = 1;
        actor->blood_timer.s = 10;
        actor->anim.word = ((4 - actor->blow_side) << 24) + 0x300;
        actor->vel_x = recoil_vel_tbl[actor->blow_side];
        actor->vel_z = 0;
        actor_apply_local_vel_xz(actor, 0);
        actor->status_flags = 1;
        {
            ZombieDeathPart *base = actor->parts;
            actor->invuln_flags |= 0x80;
            p = &base[8];
            p->flags |= (((ZombieHeadBlowGameState *)g_game_state)->s20000.game_config_flags & 8) ? 0x4A : 0;
            p->fx.gib.dir_yaw = actor->yaw.u + 0x800;
            p->fx.gib.vel_xz = 400;
            p->fx.gib.vel_y = -100;
            p->fx.gib.step_b = 0;
            p->fx.gib.step_a = 10;
            p->fx.gib.gravity = -50;
            p->blood_color = 0x00101030;
            esp_spawn_basic(0xBB8, (actor_rand_u8() & 0xFF) * 0x10, base[8].world_mtx, 0);
            esp_kill_by_bank_id(5, 3, base[8].world_mtx);
        }

        {
            ZombieDeathPart *base = actor->parts;
            p = &base[9];
            if (!(actor->zombie_flags & 0x20)) {
                ZombieDeathPart *b2;
                p->flags |= (((ZombieHeadBlowGameState *)g_game_state)->s20000.game_config_flags & 8) ? 0x1062 : 0;
                p->fly_yaw = actor->yaw.u + 0x800;
                p->fly_speed = 100;
                p->detach_vel = 0;
                p->fly_pitch = 0;
                p->detach_timer = 30;
                p->fly_roll = 0;
                p->spin_yaw = actor->yaw.u;
                p->spin_rate = 0x400;
                b2 = actor->parts;
                b2[10].flags |= 0x80;
                p = &b2[10];
                p->fx.dissolve.fade_rate = 0x40;
                p->fx.dissolve.fade_color = 0x00101010;
            } else {
                p->flags = 0;
                p[1].flags = 0;
                esp_kill_by_bank_id(5, 3, base[10].world_mtx);
                p[2].flags = 0;
                esp_kill_by_bank_id(5, 3, base[11].world_mtx);
            }
        }

        {
            ZombieDeathPart *base = actor->parts;
            p = &base[12];
            if (!(actor->zombie_flags & 0x40) && !(actor_rand_u8() & 1)) {
                p->flags |= (((ZombieHeadBlowGameState *)g_game_state)->s20000.game_config_flags & 8) ? 0x1062 : 0;
                p->fly_yaw = actor->yaw.u + 0x800;
                p->fly_speed = 100;
                p->detach_vel = 0;
                p->fly_pitch = 0;
                p->detach_timer = 30;
                p->fly_roll = 0;
                p->spin_yaw = actor->yaw.u;
                p->spin_rate = 0x400;
                base[13].flags |= 0x80;
                p = &base[13];
                p->fx.dissolve.fade_rate = 0x40;
                p->fx.dissolve.fade_color = 0x00101010;
            }
        }
        {
            ZombieDeathPart *b2 = actor->parts;
            b2[11].flags |= 0x80;
            p = &b2[11];
            p->fx.dissolve.fade_rate = 0x40;
            p->fx.dissolve.fade_color = 0x00101010;
        }

        p = actor->parts;
        p->fx.dissolve.fade_rate = 0x20;
        p->fx.dissolve.fade_color = 0x20;
        p->flags |= 0x80;
        if (((ZombieHeadBlowGameState *)g_game_state)->s20000.game_config_flags & 8) {
            ZombieDeathPart *b2 = actor->parts;
            p = &b2[16];
            b2->mesh_a = p->mesh_a;
            b2->mesh_b = p->mesh_b;
            b2->mesh_c = p->mesh_c;
            b2->mesh_d = p->mesh_d;
            b2->mesh_h0 = p->mesh_h0;
            b2->mesh_h1 = p->mesh_h1;
            b2->mesh_f = p->mesh_f;
            b2->mesh_e = p->mesh_e;
        }

        p = actor->parts;
        blood_pos.vx = 0;
        blood_pos.vy = -500;
        blood_pos.vz = 0;
        esp_spawn_basic(0x1F40, (s16)(actor->yaw.u + ((actor_rand_u8() & 0xFF) * 0x10) - ((actor_rand_u8() & 0xFF) * 0x10)), p->world_mtx, &blood_pos);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) + 0xFA0) * 4) | 0x08000000U, (actor_rand_u8() & 0xFF) * 0x10, p->world_mtx, &blood_pos);
        sndmgr_queue_actor_sfx(2, actor);
        actor_set_defeated_flag(actor);
        actor->vel_x = 0xB;
    }
    case ZOMBIE_HEADBLOW_RECOIL:
        actor_extract_anim_root_delta(actor, anim_seq, skel_data, 0);
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x400);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->blood_timer.s != 0) {
            if (!(actor->blood_timer.u & 1)) {
                ZombieDeathPart *p = actor->parts;
                esp_spawn_basic(0x1F40, (s16)(actor->yaw.u + ((actor_rand_u8() & 0xFF) * 0x10) - ((actor_rand_u8() & 0xFF) * 0x10)), p->world_mtx, &actor->vel_x);
                esp_spawn_basic(0x1F40, (s16)(actor->yaw.u + ((actor_rand_u8() & 0xFF) * 0x10) - ((actor_rand_u8() & 0xFF) * 0x10)), p->world_mtx, &actor->vel_x);
            }
            actor->blood_timer.s -= 1;
        }
        break;
    case ZOMBIE_HEADBLOW_BRANCH:
        if (actor_rand_u8() & 1) {
            actor->state.parts.sub_state = 5;
            return;
        }
        actor->anim.word = (fall_anim_tbl[actor->blow_side] << 24) + ((actor->blow_side * 15 + 10) << 16) + 0x700;
        actor->state.parts.sub_state = 3;
    case ZOMBIE_HEADBLOW_COLLAPSE:
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x200);
        if (actor->anim.parts.blend_step == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        break;
    case ZOMBIE_HEADBLOW_FINISH:
        actor->state.word = 0x07000000;
        break;
    case ZOMBIE_HEADBLOW_STUMBLE_INIT:
        actor->state.parts.sub_state = 6;
        actor->anim.word = (actor->walk_anim_id << 24) + 0xF00;
        actor->wait_timer = (actor_rand_u8() & 0x1F) + 0xF;
    case ZOMBIE_HEADBLOW_STUMBLE_WALK:
        actor->wait_timer -= 1;
        if (actor->wait_timer == -1) {
            actor->state.parts.sub_state = 3;
            actor->anim.word = 0x01000700;
            actor->zombie_flags &= ~4;
        }
        actor_turn_toward_xz(actor, actor->nav_x, actor->nav_z, 8);
        actor_extract_anim_root_delta(actor, actor->anim_bank_a, actor->anim_bank_b, 0);
        skelanim_step_euler_keyframe(actor, actor->anim_bank_a, actor->anim_bank_b, 0x100);
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void zombie_die_blast(ZombieDeathActor *actor, s32 anim_seq, s32 skel_data) {
    u8 fall_anim_tbl[2] = { 1, 2 };
    ZombieDeathPart *p;
    ZombieBlastVec3s blood_pos;
    ZombieBlastVec3s *blood_pos_ptr;
    u8 one;

    switch (actor->state.parts.sub_state) {
    case ZOMBIE_BLAST_INIT: {
        s16 dir;
        u8 *mtx;

        actor->fall_side = actor_rand_u8() & 1;
        actor->zombie_flags &= 0xFFFB;
        if (actor->fall_side != 0) {
            actor->zombie_flags |= 4;
        }
        p = &actor->parts[8];
        actor->anim.word = (fall_anim_tbl[actor->fall_side] << 24) + (actor->fall_side * 0xA0000) + 0x300;
        one = 1;
        actor->state.parts.sub_state = one;
        actor->invuln_flags |= 0x80;
        blood_pos.vx = p->joint_x;
        blood_pos.vy = p->joint_y + 0x12C;
        blood_pos.vz = p->joint_z;
        mtx = actor->parts->world_mtx;
        blood_pos_ptr = &blood_pos;
        esp_spawn_basic(0x1F40, actor->yaw.s, mtx, blood_pos_ptr);
        dir = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, ((ZombieBlastGameState *)g_game_state)->player_pos_x.h.lo, ((ZombieBlastGameState *)g_game_state)->player_pos_z.h.lo);
        blood_pos.vy -= 0x190;
        esp_spawn_basic(0x08001B58, dir, mtx, blood_pos_ptr);
        esp_spawn_basic(0x00021F40, actor->yaw.s, mtx, blood_pos_ptr);
        actor->status_flags = one;
        {
            ZombieDeathPart *base = actor->parts;
            u32 flags = base[8].flags;
            p = &base[8];
            if (((ZombieBlastGameState *)g_game_state)->game_config_flags & 8) {
                flags |= 0x4A;
            }
            p->flags = flags;
            p->fx.gib.dir_yaw = dir + 0x800;
            p->fx.gib.vel_xz = 0x190;
            p->fx.gib.vel_y = -0x64;
            p->fx.gib.step_a = 0xA;
            p->fx.gib.step_b = 0;
            p->fx.gib.gravity = -0x32;
            p->blood_color = 0x00101040;
            esp_kill_by_bank_id(5, 3, base[8].world_mtx);
        }
        p = actor->parts;
        p->fx.dissolve.fade_rate = 0x40;
        p->fx.dissolve.fade_color = 0x00101010;
        p->flags |= 0x80;
        sndmgr_queue_actor_sfx(2, actor);
        actor_set_defeated_flag(actor);
        actor->vel_x = 0xB;
        if (actor_rand_u8() & 1) {
            actor->state.parts.sub_state = 3;
            if (((u32)actor << 1) & 1U) { u8 *rp = (u8 *)p; ((void **)rp)[0] = blood_pos_ptr; ((void **)rp)[1] = blood_pos_ptr; ((void **)rp)[2] = blood_pos_ptr; ((void **)rp)[3] = blood_pos_ptr; ((void **)rp)[4] = blood_pos_ptr; ((void **)rp)[5] = blood_pos_ptr; ((void **)rp)[6] = blood_pos_ptr; ((void **)rp)[7] = blood_pos_ptr; ((void **)rp)[8] = blood_pos_ptr; ((void **)rp)[9] = blood_pos_ptr; ((void **)rp)[10] = blood_pos_ptr; ((void **)rp)[11] = blood_pos_ptr; ((void **)rp)[12] = blood_pos_ptr; ((void **)rp)[13] = blood_pos_ptr; ((void **)rp)[14] = blood_pos_ptr; ((void **)rp)[15] = blood_pos_ptr; ((void **)rp)[16] = blood_pos_ptr; ((void **)rp)[17] = blood_pos_ptr; ((void **)rp)[18] = blood_pos_ptr; ((void **)rp)[19] = blood_pos_ptr; ((void **)rp)[20] = blood_pos_ptr; ((void **)rp)[21] = blood_pos_ptr; ((void **)rp)[22] = blood_pos_ptr; ((void **)rp)[23] = blood_pos_ptr; ((void **)rp)[24] = blood_pos_ptr; ((void **)rp)[25] = blood_pos_ptr; ((void **)rp)[26] = blood_pos_ptr; ((void **)rp)[27] = blood_pos_ptr; ((void **)rp)[28] = blood_pos_ptr; ((void **)rp)[29] = blood_pos_ptr; ((void **)rp)[30] = blood_pos_ptr; ((void **)rp)[31] = blood_pos_ptr; ((void **)rp)[32] = blood_pos_ptr; ((void **)rp)[33] = blood_pos_ptr; ((void **)rp)[34] = blood_pos_ptr; rp[256] = one; rp[257] = one; rp[258] = one; rp[259] = one; rp[260] = one; rp[261] = one; rp[262] = one; rp[263] = one; rp[264] = one; rp[265] = one; rp[266] = one; rp[267] = one; rp[268] = one; rp[269] = one; rp[270] = one; rp[271] = one; rp[272] = one; rp[273] = one; rp[274] = one; rp[275] = one; rp[276] = one; rp[277] = one; rp[278] = one; rp[279] = one; rp[280] = one; rp[281] = one; rp[282] = one; rp[283] = one; rp[284] = one; rp[285] = one; rp[286] = one; rp[287] = one; rp[288] = one; rp[289] = one; rp[290] = one; rp[291] = one; rp[292] = one; rp[293] = one; rp[294] = one; rp[295] = one; rp[296] = one; rp[297] = one; rp[298] = one; rp[299] = one; rp[300] = one; rp[301] = one; rp[302] = one; rp[303] = one; rp[304] = one; rp[305] = one; rp[306] = one; rp[307] = one; rp[308] = one; rp[309] = one; rp[310] = one; rp[311] = one; rp[312] = one; rp[313] = one; rp[314] = one; rp[315] = one; rp[316] = one; rp[317] = one; rp[318] = one; rp[319] = one; rp[320] = one; one = 2; }
            break;
        }
    }
    case ZOMBIE_BLAST_COLLAPSE:
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100);
        if (actor->anim.parts.blend_step == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        break;
    case ZOMBIE_BLAST_FINISH:
        actor->state.word = 0x07000000;
        break;
    case ZOMBIE_BLAST_STUMBLE_INIT:
        actor->state.parts.sub_state = 4;
        actor->anim.word = (actor->walk_anim_id << 24) + 0xF00;
        actor->wait_timer = (actor_rand_u8() & 0x3F) + 0x1E;
    case ZOMBIE_BLAST_STUMBLE_WALK:
        if (--actor->wait_timer == -1) {
            actor->state.parts.sub_state = 1;
            actor->anim.word = 0x01000F00;
            actor->zombie_flags &= 0xFFFB;
        }
        actor_turn_toward_xz(actor, actor->nav_x, actor->nav_z, 8);
        actor_extract_anim_root_delta(actor, actor->anim_bank_a, actor->anim_bank_b, 0);
        skelanim_step_euler_keyframe(actor, actor->anim_bank_a, actor->anim_bank_b, 0x100);
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void zombie_die_back_fall(ZombieBackFallActor *actor, s32 anim_seq, s32 skel_data) {
    u8 tbl[2] = { 1, 2 };
    SVECTOR vec;
    s32 i;
    ZombieBackFallPart *p;

    switch (actor->state.b.b2) {
    case ZOMBIE_BACKFALL_INIT:
        actor->status_flags |= 1;
        actor->invuln_flags |= 0x80;
        actor->hit_dir = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, ((ZombieBackFallGameState *)g_game_state)->s18000.player_pos_x_lo, ((ZombieBackFallGameState *)g_game_state)->s18000.player_pos_z_lo);
        i = (actor_rand_u8() & 3) + 1;
        if (actor->state.b.b1 != 0xC) {
            p = actor->parts;
            vec.vx = 0;
            vec.vy = -300;
            vec.vz = 0;
            esp_spawn_basic(0x1FA0, actor->hit_dir, &p->world_mtx, &vec);
            vec.vx = 0;
            vec.vy = -100;
            vec.vz = 0;
            esp_spawn_basic(0x17D0, actor->hit_dir, &p->world_mtx, &vec);
            do {
                vec.vx = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
                vec.vy = 0x38 - ((actor_rand_u8() & 0xFF) << 1);
                vec.vz = 0x100 - ((actor_rand_u8() & 0xFF) << 1);
                esp_spawn_basic((((actor_rand_u8() & 0xFF) << 2) + 0x600) | 0x09020000,
                              (s16)(actor->hit_dir - (((actor_rand_u8() & 0xFF) << 2) - 0x200)),
                              &p->world_mtx, &vec);
            } while (--i);
        } else {
            p = actor->hit_part_ref;
            actor->fall_side = p->hit_part_idx;
            p = &actor->parts[actor->fall_side];
            esp_spawn_basic(0x17D0, actor->hit_dir, &p->world_mtx, NULL);
        }
        actor->fall_side = ~actor_same_facing_hemi(actor, &g_player_actor) & 1;
        actor->zombie_flags &= ~4;
        if (actor->fall_side != 0) {
            actor->zombie_flags |= 4;
        }
        actor->anim.w = (tbl[actor->fall_side] << 24) + 0x000F0F00;
        actor->state.b.b2 = 1;
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xD : 0xB, actor);
        actor_set_defeated_flag(actor);
        actor->vel_x = 0x190;
        actor->vel_z = 0;
    case ZOMBIE_BACKFALL_PLAY_ANIM:
        if (actor->state.b.b1 != 0xC) {
            if (actor->anim.b.b1 >= actor->fall_side * 10 + 4 && actor->anim.b.b1 <= actor->fall_side * 10 + 16) {
                if (actor->anim.b.b1 & 1) {
                    p = &actor->parts[8];
                    vec.vx = p->joint_x;
                    vec.vy = p->joint_y + 500;
                    vec.vz = p->joint_z;
                    p = actor->parts;
                    esp_spawn_basic(((actor_rand_u8() & 0xFF) << 3) + 0xFD0,
                                  (actor_rand_u8() & 0xFF) << 4,
                                  &p->world_mtx, &vec);
                }
            }
        }
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100);
        actor_apply_local_vel_xz(actor, actor->fall_side << 11);
        actor->vel_x -= 0x32;
        if (actor->vel_x < 0) {
            actor->vel_x = 0;
        }
        if (actor->vel_x == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        break;
    case ZOMBIE_BACKFALL_FINISH:
        actor->state.w = 0x07000000;
        break;
    }
}

void zombie_down_die(ZombieDownActor *actor, s32 anim_seq, s32 skel_data) {
    ZombieDownAnimTbl tbl;
    SVECTOR sv;
    ZombieDownPart *p;

    tbl = k_zombie_down_die_anim_tbl;
    switch (actor->sub_state) {
    case ZOMBIE_DOWN_DIE_INIT:
        actor->zombie_flags |= 4;
        if (actor->down_pose == 1) {
            actor->zombie_flags &= ~4;
        }
        if (((ZombieDownAnimView *)actor)->anim_frame < tbl.a[actor->down_pose][0]) {
            actor->anim_word = (tbl.a[actor->down_pose][1] << 24) + 0x1F00;
            actor->alt_die_flag = 0;
        } else {
            actor->zombie_flags &= ~4;
            actor->anim_word = (tbl.a[actor->down_pose][2] << 24) + 0x1E1F00;
            actor->alt_die_flag = 1;
        }
        actor->sub_state = 1;
        p = &actor->parts[8];
        actor->status_flags |= 1;
        actor->invuln_flags |= 0x80;
        sv.vx = p->joint_x;
        sv.vy = p->joint_y + 0x12C;
        sv.vz = p->joint_z;
        p = actor->parts;
        esp_spawn_basic(0x1FA0, actor->rot_y, p->world_mtx, &sv);
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xD : 0xB, actor);
        actor_set_defeated_flag(actor);
        if (actor->death_type == 0xA && !(actor->spawn_flags & 0x80)) {
            zombie_apply_burn_fx(actor);
        }
        if (actor->death_type == 0xB) {
            zombie_apply_acid_fx(actor);
            p = &actor->parts[8];
            p->flags |= 0x10;
            p->acid_param = -0x7FE2;
            p->acid_rx = 0;
            p->acid_rz = 0;
            p->acid_vx = 0xA;
            p->acid_vz = 0xA;
            p->tint_color = 0x304040;
            esp_spawn_basic(0x040F0FA0, actor->rot_y, p->world_mtx, (SVECTOR *)0);
        }
        if (actor->death_type == 9 || actor->death_type == 0x11) {
            if (!(actor->spawn_flags & 0x80)) {
                zombie_apply_char_fx(actor);
            }
        }
        if (actor->death_type == 0xE) {
            zombie_spawn_spark_fx(actor);
        }
        actor->vel_x = 0xB;
    case ZOMBIE_DOWN_DIE_ANIM:
        if (skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x80) != 0) {
            if (actor->alt_die_flag == 0) {
                actor->sub_state = 2;
            } else {
                actor->sub_state = 3;
            }
        }
        break;
    case ZOMBIE_DOWN_DIE_BLEND_OUT:
        skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x80);
        if (((ZombieDownAnimView *)actor)->anim_blend == 0) {
            actor->sub_state = 3;
        }
        break;
    case ZOMBIE_DOWN_DIE_FINISH:
        ((ZombieDownStateHdr *)actor)->state_word = 0x07000000;
        break;
    }
}

void zombie_event_dispatch(ZombieEventActor *actor) {
    k_zombie_event_state_tbl[actor->sub_state]();
}

void zombie_event_idle(ZombieEventActor *actor, s32 anim_seq, s32 skel_data) {
    u8 step;

    step = actor->step;
    switch (step) {                              
    case ZOMBIE_EVT_SUB_INIT:
        actor->anim.word = 0xF00;
        actor->step = 1U;
        
    case ZOMBIE_EVT_SUB_LOOP:
        skelanim_step_euler_keyframe(actor, anim_seq, skel_data, 0x100);
        if (actor->anim.b.blend == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        return;
    }
}

void zombie_event_walk(ZombieEventActor *actor) {
    u8 step;

    step = actor->step;
    switch (step) {                              
    case ZOMBIE_EVT_SUB_INIT:
        actor->step = 1U;
        actor->anim.word = (actor->event_anim_idx << 0x18) + 0xF00;
        
    case ZOMBIE_EVT_SUB_LOOP:
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 0x24);
        actor_extract_anim_root_delta(actor, actor->anim_data_ptr, actor->skel_data_ptr, 0);
        skelanim_step_euler_keyframe(actor, actor->anim_data_ptr, actor->skel_data_ptr, 0x100);
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}
