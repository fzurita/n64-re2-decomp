/* enemies/zombie/em_zombie_death.c (9 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define ZMB_RTN_CORPSE               RE2_BE4(0x07000000)
#define ZMB_FLG_FALL_BACK            0x0004
#define ZMB_FLG_CLEAR_FALL_BACK      0xFFFB
#define ZMB_FLG_NO_LEFT_ARM          0x0020
#define ZMB_FLG_NO_RIGHT_ARM         0x0040
#define ZMB_FLG_ACID_APPLIED         0x1000
#define ZMB_FLG_FORCE_FALL_FRONT     0x2000
#define ZMB_SPAWN_FLG_NO_BURN_FX     0x0080
#define ZMB_SPAWN_FLG_REVIVE_CRAWL   0x2001
#define ZMB_GS_FLG_NO_REVIVE         0x10000000
#define ZMB_AIM_ZONE_CLEAR_MASK      0xF3FFFFFF
#define ZMB_AIM_ZONE_LOW             0x04000000
#define ZMB_HIT_FLG_FRONT            0x0020
#define ZMB_GORE_CONFIG_BIT          8

#define ZMB_ANIM_BLEND_3             0x0300
#define ZMB_ANIM_BLEND_7             0x0700
#define ZMB_ANIM_BLEND_15            0x0F00
#define ZMB_ANIM_BLEND_31            0x1F00
#define ZMB_ANIM_SIDE_FRAME_OFS      RE2_BE4(0x000A0000)
#define ZMB_ANIM_CRAWL_DIE           RE2_BE4(0x07000F00)
#define ZMB_ANIM_STUMBLE_FALL        RE2_BE4(0x01000700)
#define ZMB_ANIM_BLAST_FALL          RE2_BE4(0x01000F00)
#define ZMB_ANIM_BACKFALL_CTRL       RE2_BE4(0x000F0F00)
#define ZMB_ANIM_DOWN_ALT_CTRL       RE2_BE4(0x001E1F00)

#define ZMB_SKEL_STEP_SLOW           0x0080
#define ZMB_SKEL_STEP_NORMAL         0x0100
#define ZMB_SKEL_STEP_FAST           0x0200
#define ZMB_SKEL_STEP_RECOIL         0x0400

#define ZMB_ESP_HEAD_BURST           0x0BB8
#define ZMB_ESP_BLOOD_DRIP_BASE      0x0FD0
#define ZMB_ESP_BLOOD_SPRAY          0x17D0
#define ZMB_ESP_BLOOD_JET            0x1F40
#define ZMB_ESP_BLOOD_POOL           0x1FA0
#define ZMB_ESP_BLOOD_BURST_BASE     0x0FA0
#define ZMB_ESP_BANK_BLOOD_U         0x08000000U
#define ZMB_ESP_ACID_SMOKE           0x040F0FA0
#define ZMB_ESP_BLAST_BLOOD_A        0x08001B58
#define ZMB_ESP_BLAST_BLOOD_B        0x00021F40
#define ZMB_ESP_GIB_SPRAY_BASE       0x0600
#define ZMB_ESP_GIB_SPRAY_BANK       0x09020000

#define ZMB_PART_FLG_ACID            0x0010
#define ZMB_PART_FLG_GIB_HEAD        0x004A
#define ZMB_PART_FLG_DISSOLVE        0x0080
#define ZMB_PART_FLG_GIB_LIMB        0x1062
#define ZMB_PART_WORLD_MTX_OFS       0x38
#define ZMB_ACID_MELT_PARAM          (-0x7FE2)
#define ZMB_ACID_TINT_RGB            0x00304040
#define ZMB_HEAD_BLOOD_RGB           0x00101030
#define ZMB_BLAST_BLOOD_RGB          0x00101040
#define ZMB_DISSOLVE_DARK_RGB        0x00101010
#define ZMB_DISSOLVE_RATE_BODY       0x20
#define ZMB_DISSOLVE_RATE_LIMB       0x40
#define ZMB_DISSOLVE_COLOR_BODY      0x20

#define ZMB_SFX_DIE_HEADBLOW         2
#define ZMB_SFX_DIE_MAIN             11
#define ZMB_SFX_DIE_ALT              13

#define ZMB_BLOOD_OFS_Y_300          300
#define ZMB_BLOOD_OFS_Y_500          500
#define ZMB_BLOOD_OFS_Y_800          800
#define ZMB_BLAST_BLOOD_DY           400
#define ZMB_GIB_VEL_XZ               400
#define ZMB_GIB_VEL_Y                (-100)
#define ZMB_GIB_GRAVITY              (-50)
#define ZMB_GIB_STEP_A               10
#define ZMB_LIMB_FLY_SPEED           100
#define ZMB_LIMB_DETACH_TIMER        30
#define ZMB_FALL_INIT_VEL_X          11
#define ZMB_BACKFALL_VEL_X           400
#define ZMB_BACKFALL_DECEL           50
#define ZMB_GIB_SPRAY_XZ_BIAS        0x100
#define ZMB_GIB_SPRAY_Y_BIAS         0x38
#define ZMB_STUMBLE_MIN_WAIT_HEAD    15
#define ZMB_STUMBLE_MIN_WAIT_BLAST   30
#define ZMB_EVENT_WALK_TURN_SPD      0x24
#define ZMB_REVIVE_HIT_RAD           200
#define ZMB_REVIVE_HIT_H             350
#define ZMB_ACID_PART_VEL_XZ         10
#define ZMB_FALL_BLOOD_SIDE_FRAME_OFS 10
#define ZMB_FALL_BLOOD_FRAME_END     16
#define ZMB_HEADBLOW_RECOIL_BACK_VEL 450
#define ZMB_HEADBLOW_RECOIL_FWD_VEL  250
#define ZMB_HEADBLOW_BLOOD_FRAMES    10
#define ZMB_ESP_RAND_YAW_STEP        16
#define ZMB_HEADBLOW_FALL_SIDE_FRAME 15
#define ZMB_HEADBLOW_FALL_BASE_FRAME 10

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
} ZombieCrawlVec3s;

typedef union {
    s32 w;
    struct { RE2_BE_PAIR(s16 hi, s16 lo); } h;
} WordHalf;

typedef union {
    struct {
        s16 rx;
        s16 rz;
        s8 vx;
        s8 vz;
        s16 param;
    } acid;
    struct {
        s32 fade_rate;
        s32 fade_color;
    } dissolve;
    struct {
        u8 unused_lo;
        u8 hit_part_idx;
    } slam;
} ZombiePartFx;

typedef struct {
    u8 a[3][3];
} ZombieDownAnimTbl;

typedef struct {
    u32 flags;
    union {
        u32 word;
        s32 s_word;
        struct {
            u8 main_state;
            u8 death_type;
            u8 sub_state;
            u8 sub_timer;
        } parts;
    } state;
    u8 pad08[0x20];
    RE2_BE_PAIR(s16 pos_x_hi, s16 pos_x_lo);
    u8 pad2C[4];
    RE2_BE_PAIR(s16 pos_z_hi, s16 pos_z_lo);
    u8 pad34[0x32];
    Re2I16 yaw;
    u8 pad68[0xC4];
    s16 hit_rx;
    s16 hit_rz;
    u8 pad130[4];
    s16 hit_oy;
    s16 hit_rad;
    s16 hit_w;
    s16 hit_h;
    u8 pad13C[0x68];
    s32 anim_bank_a;
    s16 water_y;
    u16 spawn_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    s16 vel_pad;
    union {
        u32 word;
        s32 s_word;
        struct {
            u8 anim_id;
            u8 frame;
            u8 blend_step;
            u8 flags;
        } parts;
    } anim;
    u8 pad1EC[6];
    s16 hp;
    s16 wait_timer;
    Re2I16 blood_timer;
    u8 pad1F8[0xE];
    s8 fall_side;
    s8 blow_side;
    u8 pad208[0x10];
    s32 anim_bank_b;
    u8 pad21C[0x18];
    RE2_PTR_CELL(Re2PartsWork) parts;
    u8 pad238[0x24];
    u8 status_flags;
    u8 pad25D[3];
    s16 nav_x;
    s16 nav_z;
    u8 pad264[8];
    u16 hit_flags;
    u8 blood_var;
    u8 invuln_flags;
    u8 pad270[0x2C];
    RE2_PTR_CELL(Re2PartsWork) hit_part_ref;
    u8 pad2A0[0x14];
    u8 walk_anim_id;
    u8 pad2B5[1];
    u16 zombie_flags;
    u8 pad2B8[0x15];
    u8 back_fall_flag;
} ZombieDeathActor;

extern s32 g_player_actor;
extern u8 g_game_state[];
extern ZombieDownAnimTbl k_zombie_down_die_anim_tbl;
typedef void (*k_zombie_event_state_tbl_PcFn)(ZombieDeathActor *, s32, s32);
extern RE2_FPTR_CELL(k_zombie_event_state_tbl_PcFn) k_zombie_event_state_tbl[];

extern s32 actor_same_facing_hemi(ZombieDeathActor *, void *);
extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_atan2_xz(s16, s16, s16, s16);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern u32 actor_rand_u8(void);
extern void actor_pin_foot_ik_anchor(void *, s32, s32);
extern void actor_set_defeated_flag(void *);
extern s32 esp_spawn_basic(u32, s16, void *, void *);
extern s32 esp_kill_by_bank_id(u8, u8, void *);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void zombie_apply_burn_fx(void *);
extern void zombie_apply_acid_fx(void *);
extern void zombie_apply_char_fx(void *);
extern void zombie_spawn_spark_fx(void *);
void zombie_die_back_fall(ZombieDeathActor *actor, s32 anim_seq, s32 skel_data);

void zombie_die_fall(ZombieDeathActor *actor, s32 anim_seq, s32 skel_data) {
    u8 tbl[2] = { 1, 2 };
    Re2SVec vec;
    Re2PartsWork *p;

    switch (actor->state.parts.sub_state) {
    case ZOMBIE_FALL_INIT:
        actor->fall_side = actor_rand_u8() & 1;
        if (actor->zombie_flags & ZMB_FLG_FORCE_FALL_FRONT) {
            actor->fall_side = 0;
        }
        actor->zombie_flags &= ~ZMB_FLG_FALL_BACK;
        if (actor->fall_side != 0) {
            actor->zombie_flags |= ZMB_FLG_FALL_BACK;
        }
        {
            s32 side = actor->fall_side;
            u32 t = tbl[side];
            actor->status_flags |= 1;
            actor->state.parts.sub_state = 1;
            actor->invuln_flags |= S8_SIGN_BIT;
            actor->anim.word = RE2_BE4((t << 24) + (side * RE2_BE4(ZMB_ANIM_SIDE_FRAME_OFS)) + ZMB_ANIM_BLEND_15);
        }
        if ((u8)(actor->blood_var % 3) != 0) {
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[8];
            vec.vx = ((Re2Split32 *)&p->local_tx)->u.lo;
            vec.vy = ((Re2Split32 *)&p->local_ty)->u.lo + ZMB_BLOOD_OFS_Y_300;
            vec.vz = ((Re2Split32 *)&p->local_tz)->u.lo;
            p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            esp_spawn_basic(ZMB_ESP_BLOOD_POOL, actor->yaw.s, &p->world_mtx, &vec);
        } else {
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[1];
            vec.vx = 0;
            vec.vy = ZMB_BLOOD_OFS_Y_800;
            vec.vz = 0;
            esp_spawn_basic(ZMB_ESP_BLOOD_SPRAY, actor->yaw.s, &p->world_mtx, &vec);
        }
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZMB_SFX_DIE_ALT : ZMB_SFX_DIE_MAIN, actor);
        actor_set_defeated_flag(actor);
        if (actor->state.parts.death_type == WPN_GRENADE_FLAME && !(actor->spawn_flags & ZMB_SPAWN_FLG_NO_BURN_FX)) {
            zombie_apply_burn_fx(actor);
        }
        actor->blow_side = 0;
        if (actor->state.parts.death_type == WPN_GRENADE_ACID) {
            zombie_apply_acid_fx(actor);
            if (actor_rand_u8() & 1) {
                Re2PartsWork *base = RE2_PTR_GET(actor->parts, Re2PartsWork);
                p = &base[8];
                base[8].flags |= ZMB_PART_FLG_ACID;
                p->ang_vel_x = ZMB_ACID_MELT_PARAM;
                p->col_ofs_x = 0;
                p->vel_y = 0;
                ((s8 *)&p->cur_rot_z)[0] = ZMB_ACID_PART_VEL_XZ;
                ((s8 *)&p->cur_rot_z)[1] = ZMB_ACID_PART_VEL_XZ;
                p->tint_color = ZMB_ACID_TINT_RGB;
                esp_spawn_basic(ZMB_ESP_ACID_SMOKE, actor->yaw.s, &base[8].world_mtx, NULL);
                actor->blow_side = 1;
            }
        }
        if ((actor->state.parts.death_type == WPN_GRENADE_EXPL || actor->state.parts.death_type == WPN_ROCKET_LAUNCHER) && !(actor->spawn_flags & ZMB_SPAWN_FLG_NO_BURN_FX)) {
            zombie_apply_char_fx(actor);
        }
        if (actor->state.parts.death_type == WPN_SPARK_SHOT) {
            zombie_spawn_spark_fx(actor);
        }
        if (actor->state.parts.death_type == WPN_FLAMETHROWER && !(actor->spawn_flags & ZMB_SPAWN_FLG_NO_BURN_FX)) {
            zombie_apply_burn_fx(actor);
        }
        actor->vel_x = ZMB_FALL_INIT_VEL_X;
    case ZOMBIE_FALL_PLAY_ANIM:
        if ((u8)(actor->blood_var % 3) != 0) {
            if (actor->anim.parts.frame >= actor->fall_side * ZMB_FALL_BLOOD_SIDE_FRAME_OFS + 4 && actor->anim.parts.frame <= actor->fall_side * ZMB_FALL_BLOOD_SIDE_FRAME_OFS + ZMB_FALL_BLOOD_FRAME_END) {
                if (actor->anim.parts.frame & 1) {
                    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[8];
                    vec.vx = ((Re2Split32 *)&p->local_tx)->u.lo;
                    vec.vy = ((Re2Split32 *)&p->local_ty)->u.lo + ZMB_BLOOD_OFS_Y_500;
                    vec.vz = ((Re2Split32 *)&p->local_tz)->u.lo;
                    p = RE2_PTR_GET(actor->parts, Re2PartsWork);
                    esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 3) + ZMB_ESP_BLOOD_DRIP_BASE,
                                  (actor_rand_u8() & BYTE_MASK) << 4,
                                  &p->world_mtx, &vec);
                }
            }
        }
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZMB_SKEL_STEP_NORMAL);
        if (actor->anim.parts.blend_step == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        break;
    case ZOMBIE_FALL_FINISH:
        actor->state.word = ZMB_RTN_CORPSE;
        if (!(actor_rand_u8() & 3) && !(actor->zombie_flags & ZMB_FLG_FALL_BACK) && actor->water_y == 0 && actor->blow_side == 0 &&
            !(((Re2GameState *)g_game_state)->status_flg & ZMB_GS_FLG_NO_REVIVE)) {
            actor->hit_rad = ZMB_REVIVE_HIT_RAD;
            actor->hit_w = ZMB_REVIVE_HIT_RAD;
            actor->hit_rx = ZMB_REVIVE_HIT_RAD;
            actor->hit_rz = ZMB_REVIVE_HIT_RAD;
            actor->hit_oy = -ZMB_REVIVE_HIT_H;
            actor->hit_h = ZMB_REVIVE_HIT_H;
            actor->hp = 1;
            actor->flags = (actor->flags & ZMB_AIM_ZONE_CLEAR_MASK) | ZMB_AIM_ZONE_LOW;
            actor->spawn_flags = ZMB_SPAWN_FLG_REVIVE_CRAWL;
            if (!(actor_rand_u8() & 7)) {
                actor->state.word = RE2_RTN_MOVE_0;
            } else {
                actor->state.word = RE2_RTN_MOVE_2;
            }
            actor->invuln_flags &= BIT_MASK_7;
        }
        break;
    }
}

void zombie_crawl_die(ZombieDeathActor *actor, s32 anim_seq, s32 skel_data) {
    u8 tbl[2] = { 1, 2 };
    ZombieCrawlVec3s blood_pos;

    switch (actor->state.parts.sub_state) {
    case ZOMBIE_CRAWL_DIE_INIT:
        {
            u8 *p234;
            actor->anim.s_word = ZMB_ANIM_CRAWL_DIE;
            actor->state.parts.sub_state = 1;
            actor->zombie_flags &= ~ZMB_FLG_FALL_BACK;
            p234 = (u8 *)RE2_PTR_GET(actor->parts, Re2PartsWork);
            actor->status_flags |= 1;
            actor->invuln_flags |= S8_SIGN_BIT;
            blood_pos.vx = 0;
            blood_pos.vy = ZMB_BLOOD_OFS_Y_300;
            blood_pos.vz = 0;
            esp_spawn_basic(ZMB_ESP_BLOOD_POOL, actor->yaw.s, p234 + ZMB_PART_WORLD_MTX_OFS, &blood_pos);
        }
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZMB_SFX_DIE_ALT : ZMB_SFX_DIE_MAIN, actor);
        actor_set_defeated_flag(actor);
        if (actor->state.parts.death_type == WPN_GRENADE_FLAME && !(actor->spawn_flags & ZMB_SPAWN_FLG_NO_BURN_FX)) {
            zombie_apply_burn_fx(actor);
        }
        if (actor->state.parts.death_type == WPN_GRENADE_ACID && !(actor->zombie_flags & ZMB_FLG_ACID_APPLIED)) {
            zombie_apply_acid_fx(actor);
        }
        if ((actor->state.parts.death_type == WPN_GRENADE_EXPL || actor->state.parts.death_type == WPN_ROCKET_LAUNCHER) && !(actor->spawn_flags & ZMB_SPAWN_FLG_NO_BURN_FX)) {
            zombie_apply_char_fx(actor);
        }
        if (actor->state.parts.death_type == WPN_SPARK_SHOT) {
            zombie_spawn_spark_fx(actor);
        }
    case ZOMBIE_CRAWL_DIE_PLAY_ANIM:
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZMB_SKEL_STEP_NORMAL);
        break;
    case ZOMBIE_CRAWL_DIE_FINISH:
        actor->state.s_word = ZMB_RTN_CORPSE;
        break;
    }
}

void zombie_die_head_blowoff(ZombieDeathActor *actor, s32 anim_seq, s32 skel_data) {
    s16 recoil_vel_tbl[2] = { -ZMB_HEADBLOW_RECOIL_BACK_VEL, ZMB_HEADBLOW_RECOIL_FWD_VEL };
    Re2SVec blood_pos;
    u8 fall_anim_tbl[2] = { 2, 1 };

    if (actor->back_fall_flag == 1) {
        zombie_die_back_fall(actor, anim_seq, skel_data);
        return;
    }

    switch (actor->state.parts.sub_state) {
    case ZOMBIE_HEADBLOW_INIT: {
        Re2PartsWork *p;
        if ((actor_rand_u8() & 3) != 0 && ((Re2GameState *)g_game_state)->pl_be_flag >= 0 && actor->state.parts.death_type != WPN_GRENADE_EXPL && actor->state.parts.death_type != WPN_ROCKET_LAUNCHER) {
            actor->back_fall_flag = 1;
            zombie_die_back_fall(actor, anim_seq, skel_data);
            return;
        }
        if ((actor->state.parts.death_type == WPN_GRENADE_EXPL || actor->state.parts.death_type == WPN_ROCKET_LAUNCHER) && !(actor->spawn_flags & ZMB_SPAWN_FLG_NO_BURN_FX)) {
            zombie_apply_char_fx(actor);
        }
        if ((((s32)(actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 7)) & 3) != 0 && actor->state.parts.death_type == WPN_GRENADE_EXPL) {
            actor->back_fall_flag = 1;
            zombie_die_back_fall(actor, anim_seq, skel_data);
            return;
        }
        actor->blow_side = (actor->hit_flags & ZMB_HIT_FLG_FRONT) >> 5;
        actor->zombie_flags &= ~ZMB_FLG_FALL_BACK;
        if (actor->blow_side == 0) {
            actor->zombie_flags |= ZMB_FLG_FALL_BACK;
        }
        actor->state.parts.sub_state = 1;
        actor->blood_timer.s = ZMB_HEADBLOW_BLOOD_FRAMES;
        actor->anim.s_word = RE2_BE4(((4 - actor->blow_side) << 24) + ZMB_ANIM_BLEND_3);
        actor->vel_x = recoil_vel_tbl[actor->blow_side];
        actor->vel_z = 0;
        actor_apply_local_vel_xz(actor, 0);
        actor->status_flags = 1;
        {
            Re2PartsWork *base = RE2_PTR_GET(actor->parts, Re2PartsWork);
            actor->invuln_flags |= S8_SIGN_BIT;
            p = &base[8];
            p->flags |= (((Re2GameState *)g_game_state)->opt_flags & ZMB_GORE_CONFIG_BIT) ? ZMB_PART_FLG_GIB_HEAD : 0;
            p->col_ofs_x = actor->yaw.u + ANGLE_180;
            p->cur_rot_z = ZMB_GIB_VEL_XZ;
            p->vel_y = ZMB_GIB_VEL_Y;
            p->ik_limit_c = 0;
            p->ang_vel_x = ZMB_GIB_STEP_A;
            p->gravity_y = ZMB_GIB_GRAVITY;
            p->tint_color = ZMB_HEAD_BLOOD_RGB;
            esp_spawn_basic(ZMB_ESP_HEAD_BURST, (actor_rand_u8() & BYTE_MASK) * ZMB_ESP_RAND_YAW_STEP, base[8].world_mtx, NULL);
            esp_kill_by_bank_id(5, 3, base[8].world_mtx);
        }

        {
            Re2PartsWork *base = RE2_PTR_GET(actor->parts, Re2PartsWork);
            p = &base[9];
            if (!(actor->zombie_flags & ZMB_FLG_NO_LEFT_ARM)) {
                Re2PartsWork *b2;
                p->flags |= (((Re2GameState *)g_game_state)->opt_flags & ZMB_GORE_CONFIG_BIT) ? ZMB_PART_FLG_GIB_LIMB : 0;
                p->scatter_yaw = actor->yaw.u + ANGLE_180;
                p->scatter_vel_y = ZMB_LIMB_FLY_SPEED;
                p->detach_state = 0;
                p->scatter_pitch = 0;
                p->detach_timer = ZMB_LIMB_DETACH_TIMER;
                p->scatter_vel_z = 0;
                p->rot_y = actor->yaw.u;
                p->scatter_roll = ANGLE_90;
                b2 = RE2_PTR_GET(actor->parts, Re2PartsWork);
                b2[10].flags |= ZMB_PART_FLG_DISSOLVE;
                p = &b2[10];
                ((ZombiePartFx *)&p->col_ofs_x)->dissolve.fade_rate = ZMB_DISSOLVE_RATE_LIMB;
                ((ZombiePartFx *)&p->col_ofs_x)->dissolve.fade_color = ZMB_DISSOLVE_DARK_RGB;
            } else {
                p->flags = 0;
                p[1].flags = 0;
                esp_kill_by_bank_id(5, 3, base[10].world_mtx);
                p[2].flags = 0;
                esp_kill_by_bank_id(5, 3, base[11].world_mtx);
            }
        }

        {
            Re2PartsWork *base = RE2_PTR_GET(actor->parts, Re2PartsWork);
            p = &base[12];
            if (!(actor->zombie_flags & ZMB_FLG_NO_RIGHT_ARM) && !(actor_rand_u8() & 1)) {
                p->flags |= (((Re2GameState *)g_game_state)->opt_flags & ZMB_GORE_CONFIG_BIT) ? ZMB_PART_FLG_GIB_LIMB : 0;
                p->scatter_yaw = actor->yaw.u + ANGLE_180;
                p->scatter_vel_y = ZMB_LIMB_FLY_SPEED;
                p->detach_state = 0;
                p->scatter_pitch = 0;
                p->detach_timer = ZMB_LIMB_DETACH_TIMER;
                p->scatter_vel_z = 0;
                p->rot_y = actor->yaw.u;
                p->scatter_roll = ANGLE_90;
                base[13].flags |= ZMB_PART_FLG_DISSOLVE;
                p = &base[13];
                ((ZombiePartFx *)&p->col_ofs_x)->dissolve.fade_rate = ZMB_DISSOLVE_RATE_LIMB;
                ((ZombiePartFx *)&p->col_ofs_x)->dissolve.fade_color = ZMB_DISSOLVE_DARK_RGB;
            }
        }
        {
            Re2PartsWork *b2 = RE2_PTR_GET(actor->parts, Re2PartsWork);
            b2[11].flags |= ZMB_PART_FLG_DISSOLVE;
            p = &b2[11];
            ((ZombiePartFx *)&p->col_ofs_x)->dissolve.fade_rate = ZMB_DISSOLVE_RATE_LIMB;
            ((ZombiePartFx *)&p->col_ofs_x)->dissolve.fade_color = ZMB_DISSOLVE_DARK_RGB;
        }

        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        ((ZombiePartFx *)&p->col_ofs_x)->dissolve.fade_rate = ZMB_DISSOLVE_RATE_BODY;
        ((ZombiePartFx *)&p->col_ofs_x)->dissolve.fade_color = ZMB_DISSOLVE_COLOR_BODY;
        p->flags |= ZMB_PART_FLG_DISSOLVE;
        if (((Re2GameState *)g_game_state)->opt_flags & ZMB_GORE_CONFIG_BIT) {
            Re2PartsWork *b2 = RE2_PTR_GET(actor->parts, Re2PartsWork);
            p = &b2[16];
            b2->tex_param_0 = p->tex_param_0;
            b2->tex_param_1 = p->tex_param_1;
            b2->tex_param_2 = p->tex_param_2;
            b2->tex_param_3 = p->tex_param_3;
            b2->clut_x = p->clut_x;
            b2->clut_y = p->clut_y;
            b2->prim_ptr = p->prim_ptr;
            b2->vtx_ptr = p->vtx_ptr;
        }

        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        blood_pos.vx = 0;
        blood_pos.vy = -ZMB_BLOOD_OFS_Y_500;
        blood_pos.vz = 0;
        esp_spawn_basic(ZMB_ESP_BLOOD_JET, (s16)(actor->yaw.u + ((actor_rand_u8() & BYTE_MASK) * ZMB_ESP_RAND_YAW_STEP) - ((actor_rand_u8() & BYTE_MASK) * ZMB_ESP_RAND_YAW_STEP)), p->world_mtx, &blood_pos);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) + ZMB_ESP_BLOOD_BURST_BASE) * 4) | ZMB_ESP_BANK_BLOOD_U, (actor_rand_u8() & BYTE_MASK) * ZMB_ESP_RAND_YAW_STEP, p->world_mtx, &blood_pos);
        sndmgr_queue_actor_sfx(ZMB_SFX_DIE_HEADBLOW, actor);
        actor_set_defeated_flag(actor);
        actor->vel_x = ZMB_FALL_INIT_VEL_X;
    }
    case ZOMBIE_HEADBLOW_RECOIL:
        actor_extract_anim_root_delta(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), 0);
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZMB_SKEL_STEP_RECOIL);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->blood_timer.s != 0) {
            if (!(actor->blood_timer.u & 1)) {
                Re2PartsWork *p = RE2_PTR_GET(actor->parts, Re2PartsWork);
                esp_spawn_basic(ZMB_ESP_BLOOD_JET, (s16)(actor->yaw.u + ((actor_rand_u8() & BYTE_MASK) * ZMB_ESP_RAND_YAW_STEP) - ((actor_rand_u8() & BYTE_MASK) * ZMB_ESP_RAND_YAW_STEP)), p->world_mtx, &actor->vel_x);
                esp_spawn_basic(ZMB_ESP_BLOOD_JET, (s16)(actor->yaw.u + ((actor_rand_u8() & BYTE_MASK) * ZMB_ESP_RAND_YAW_STEP) - ((actor_rand_u8() & BYTE_MASK) * ZMB_ESP_RAND_YAW_STEP)), p->world_mtx, &actor->vel_x);
            }
            actor->blood_timer.s -= 1;
        }
        break;
    case ZOMBIE_HEADBLOW_BRANCH:
        if (actor_rand_u8() & 1) {
            actor->state.parts.sub_state = 5;
            return;
        }
        actor->anim.s_word = RE2_BE4((fall_anim_tbl[actor->blow_side] << 24) + ((actor->blow_side * ZMB_HEADBLOW_FALL_SIDE_FRAME + ZMB_HEADBLOW_FALL_BASE_FRAME) << 16) + ZMB_ANIM_BLEND_7);
        actor->state.parts.sub_state = 3;
    case ZOMBIE_HEADBLOW_COLLAPSE:
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZMB_SKEL_STEP_FAST);
        if (actor->anim.parts.blend_step == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        break;
    case ZOMBIE_HEADBLOW_FINISH:
        actor->state.s_word = ZMB_RTN_CORPSE;
        break;
    case ZOMBIE_HEADBLOW_STUMBLE_INIT:
        actor->state.parts.sub_state = 6;
        actor->anim.s_word = RE2_BE4((actor->walk_anim_id << 24) + ZMB_ANIM_BLEND_15);
        actor->wait_timer = (actor_rand_u8() & BIT_MASK_5) + ZMB_STUMBLE_MIN_WAIT_HEAD;
    case ZOMBIE_HEADBLOW_STUMBLE_WALK:
        actor->wait_timer -= 1;
        if (actor->wait_timer == -1) {
            actor->state.parts.sub_state = 3;
            actor->anim.s_word = ZMB_ANIM_STUMBLE_FALL;
            actor->zombie_flags &= ~ZMB_FLG_FALL_BACK;
        }
        actor_turn_toward_xz(actor, actor->nav_x, actor->nav_z, 8);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_bank_a), RE2_PTR(void, actor->anim_bank_b), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->anim_bank_a), RE2_PTR(void, actor->anim_bank_b), ZMB_SKEL_STEP_NORMAL);
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void zombie_die_blast(ZombieDeathActor *actor, s32 anim_seq, s32 skel_data) {
    u8 fall_anim_tbl[2] = { 1, 2 };
    Re2PartsWork *p;
    Re2SVec blood_pos;
    Re2SVec *blood_pos_ptr;
    u8 one;

    switch (actor->state.parts.sub_state) {
    case ZOMBIE_BLAST_INIT: {
        s16 dir;
        u8 *mtx;

        actor->fall_side = actor_rand_u8() & 1;
        actor->zombie_flags &= ZMB_FLG_CLEAR_FALL_BACK;
        if (actor->fall_side != 0) {
            actor->zombie_flags |= ZMB_FLG_FALL_BACK;
        }
        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[8];
        actor->anim.s_word = RE2_BE4((fall_anim_tbl[actor->fall_side] << 24) + (actor->fall_side * RE2_BE4(ZMB_ANIM_SIDE_FRAME_OFS)) + ZMB_ANIM_BLEND_3);
        one = 1;
        actor->state.parts.sub_state = one;
        actor->invuln_flags |= S8_SIGN_BIT;
        blood_pos.vx = ((Re2Split32 *)&p->local_tx)->s.lo;
        blood_pos.vy = ((Re2Split32 *)&p->local_ty)->s.lo + ZMB_BLOOD_OFS_Y_300;
        blood_pos.vz = ((Re2Split32 *)&p->local_tz)->s.lo;
        mtx = RE2_PTR_GET(actor->parts, Re2PartsWork)->world_mtx;
        blood_pos_ptr = &blood_pos;
        esp_spawn_basic(ZMB_ESP_BLOOD_JET, actor->yaw.s, mtx, blood_pos_ptr);
        dir = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo);
        blood_pos.vy -= ZMB_BLAST_BLOOD_DY;
        esp_spawn_basic(ZMB_ESP_BLAST_BLOOD_A, dir, mtx, blood_pos_ptr);
        esp_spawn_basic(ZMB_ESP_BLAST_BLOOD_B, actor->yaw.s, mtx, blood_pos_ptr);
        actor->status_flags = one;
        {
            Re2PartsWork *base = RE2_PTR_GET(actor->parts, Re2PartsWork);
            u32 flags = base[8].flags;
            p = &base[8];
            if (((Re2GameState *)g_game_state)->opt_flags & ZMB_GORE_CONFIG_BIT) {
                flags |= ZMB_PART_FLG_GIB_HEAD;
            }
            p->flags = flags;
            p->col_ofs_x = dir + ANGLE_180;
            p->cur_rot_z = ZMB_GIB_VEL_XZ;
            p->vel_y = ZMB_GIB_VEL_Y;
            p->ang_vel_x = ZMB_GIB_STEP_A;
            p->ik_limit_c = 0;
            p->gravity_y = ZMB_GIB_GRAVITY;
            p->tint_color = ZMB_BLAST_BLOOD_RGB;
            esp_kill_by_bank_id(5, 3, base[8].world_mtx);
        }
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        ((ZombiePartFx *)&p->col_ofs_x)->dissolve.fade_rate = ZMB_DISSOLVE_RATE_LIMB;
        ((ZombiePartFx *)&p->col_ofs_x)->dissolve.fade_color = ZMB_DISSOLVE_DARK_RGB;
        p->flags |= ZMB_PART_FLG_DISSOLVE;
        sndmgr_queue_actor_sfx(ZMB_SFX_DIE_HEADBLOW, actor);
        actor_set_defeated_flag(actor);
        actor->vel_x = ZMB_FALL_INIT_VEL_X;
        if (actor_rand_u8() & 1) {
            actor->state.parts.sub_state = 3;
            if ((RE2_PTR_ADDR(actor) << 1) & 1U) { u8 *rp = (u8 *)p; ((void **)rp)[0] = blood_pos_ptr; ((void **)rp)[1] = blood_pos_ptr; ((void **)rp)[2] = blood_pos_ptr; ((void **)rp)[3] = blood_pos_ptr; ((void **)rp)[4] = blood_pos_ptr; ((void **)rp)[5] = blood_pos_ptr; ((void **)rp)[6] = blood_pos_ptr; ((void **)rp)[7] = blood_pos_ptr; ((void **)rp)[8] = blood_pos_ptr; ((void **)rp)[9] = blood_pos_ptr; ((void **)rp)[10] = blood_pos_ptr; ((void **)rp)[11] = blood_pos_ptr; ((void **)rp)[12] = blood_pos_ptr; ((void **)rp)[13] = blood_pos_ptr; ((void **)rp)[14] = blood_pos_ptr; ((void **)rp)[15] = blood_pos_ptr; ((void **)rp)[16] = blood_pos_ptr; ((void **)rp)[17] = blood_pos_ptr; ((void **)rp)[18] = blood_pos_ptr; ((void **)rp)[19] = blood_pos_ptr; ((void **)rp)[20] = blood_pos_ptr; ((void **)rp)[21] = blood_pos_ptr; ((void **)rp)[22] = blood_pos_ptr; ((void **)rp)[23] = blood_pos_ptr; ((void **)rp)[24] = blood_pos_ptr; ((void **)rp)[25] = blood_pos_ptr; ((void **)rp)[26] = blood_pos_ptr; ((void **)rp)[27] = blood_pos_ptr; ((void **)rp)[28] = blood_pos_ptr; ((void **)rp)[29] = blood_pos_ptr; ((void **)rp)[30] = blood_pos_ptr; ((void **)rp)[31] = blood_pos_ptr; ((void **)rp)[32] = blood_pos_ptr; ((void **)rp)[33] = blood_pos_ptr; ((void **)rp)[34] = blood_pos_ptr; rp[256] = one; rp[257] = one; rp[258] = one; rp[259] = one; rp[260] = one; rp[261] = one; rp[262] = one; rp[263] = one; rp[264] = one; rp[265] = one; rp[266] = one; rp[267] = one; rp[268] = one; rp[269] = one; rp[270] = one; rp[271] = one; rp[272] = one; rp[273] = one; rp[274] = one; rp[275] = one; rp[276] = one; rp[277] = one; rp[278] = one; rp[279] = one; rp[280] = one; rp[281] = one; rp[282] = one; rp[283] = one; rp[284] = one; rp[285] = one; rp[286] = one; rp[287] = one; rp[288] = one; rp[289] = one; rp[290] = one; rp[291] = one; rp[292] = one; rp[293] = one; rp[294] = one; rp[295] = one; rp[296] = one; rp[297] = one; rp[298] = one; rp[299] = one; rp[300] = one; rp[301] = one; rp[302] = one; rp[303] = one; rp[304] = one; rp[305] = one; rp[306] = one; rp[307] = one; rp[308] = one; rp[309] = one; rp[310] = one; rp[311] = one; rp[312] = one; rp[313] = one; rp[314] = one; rp[315] = one; rp[316] = one; rp[317] = one; rp[318] = one; rp[319] = one; rp[320] = one; one = 2; }
            break;
        }
    }
    case ZOMBIE_BLAST_COLLAPSE:
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZMB_SKEL_STEP_NORMAL);
        if (actor->anim.parts.blend_step == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        break;
    case ZOMBIE_BLAST_FINISH:
        actor->state.s_word = ZMB_RTN_CORPSE;
        break;
    case ZOMBIE_BLAST_STUMBLE_INIT:
        actor->state.parts.sub_state = 4;
        actor->anim.s_word = RE2_BE4((actor->walk_anim_id << 24) + ZMB_ANIM_BLEND_15);
        actor->wait_timer = (actor_rand_u8() & BIT_MASK_6) + ZMB_STUMBLE_MIN_WAIT_BLAST;
    case ZOMBIE_BLAST_STUMBLE_WALK:
        if (--actor->wait_timer == -1) {
            actor->state.parts.sub_state = 1;
            actor->anim.s_word = ZMB_ANIM_BLAST_FALL;
            actor->zombie_flags &= ZMB_FLG_CLEAR_FALL_BACK;
        }
        actor_turn_toward_xz(actor, actor->nav_x, actor->nav_z, 8);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_bank_a), RE2_PTR(void, actor->anim_bank_b), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->anim_bank_a), RE2_PTR(void, actor->anim_bank_b), ZMB_SKEL_STEP_NORMAL);
        actor_apply_local_vel_xz(actor, 0);
        break;
    }
}

void zombie_die_back_fall(ZombieDeathActor *actor, s32 anim_seq, s32 skel_data) {
    u8 tbl[2] = { 1, 2 };
    Re2SVec vec;
    s32 i;
    Re2PartsWork *p;

    switch (actor->state.parts.sub_state) {
    case ZOMBIE_BACKFALL_INIT:
        actor->status_flags |= 1;
        actor->invuln_flags |= S8_SIGN_BIT;
        actor->wait_timer = actor_atan2_xz(actor->pos_x_lo, actor->pos_z_lo, ((Re2GameState *)g_game_state)->player_pos_x.s.lo, ((Re2GameState *)g_game_state)->player_pos_z.s.lo);
        i = (actor_rand_u8() & 3) + 1;
        if (actor->state.parts.death_type != WPN_BOWGUN) {
            p = RE2_PTR_GET(actor->parts, Re2PartsWork);
            vec.vx = 0;
            vec.vy = -ZMB_BLOOD_OFS_Y_300;
            vec.vz = 0;
            esp_spawn_basic(ZMB_ESP_BLOOD_POOL, actor->wait_timer, &p->world_mtx, &vec);
            vec.vx = 0;
            vec.vy = ZMB_GIB_VEL_Y;
            vec.vz = 0;
            esp_spawn_basic(ZMB_ESP_BLOOD_SPRAY, actor->wait_timer, &p->world_mtx, &vec);
            do {
                vec.vx = ZMB_GIB_SPRAY_XZ_BIAS - ((actor_rand_u8() & BYTE_MASK) << 1);
                vec.vy = ZMB_GIB_SPRAY_Y_BIAS - ((actor_rand_u8() & BYTE_MASK) << 1);
                vec.vz = ZMB_GIB_SPRAY_XZ_BIAS - ((actor_rand_u8() & BYTE_MASK) << 1);
                esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) << 2) + ZMB_ESP_GIB_SPRAY_BASE) | ZMB_ESP_GIB_SPRAY_BANK,
                              (s16)(actor->wait_timer - (((actor_rand_u8() & BYTE_MASK) << 2) - ANGLE_45)),
                              &p->world_mtx, &vec);
            } while (--i);
        } else {
            p = RE2_PTR_GET(actor->hit_part_ref, Re2PartsWork);
            actor->fall_side = ((ZombiePartFx *)&p->col_ofs_x)->slam.hit_part_idx;
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[actor->fall_side];
            esp_spawn_basic(ZMB_ESP_BLOOD_SPRAY, actor->wait_timer, &p->world_mtx, NULL);
        }
        actor->fall_side = ~actor_same_facing_hemi(actor, &g_player_actor) & 1;
        actor->zombie_flags &= ~ZMB_FLG_FALL_BACK;
        if (actor->fall_side != 0) {
            actor->zombie_flags |= ZMB_FLG_FALL_BACK;
        }
        actor->anim.word = (RE2_BE4((tbl[actor->fall_side] << 24)) + ZMB_ANIM_BACKFALL_CTRL);
        actor->state.parts.sub_state = 1;
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZMB_SFX_DIE_ALT : ZMB_SFX_DIE_MAIN, actor);
        actor_set_defeated_flag(actor);
        actor->vel_x = ZMB_BACKFALL_VEL_X;
        actor->vel_z = 0;
    case ZOMBIE_BACKFALL_PLAY_ANIM:
        if (actor->state.parts.death_type != WPN_BOWGUN) {
            if (actor->anim.parts.frame >= actor->fall_side * ZMB_FALL_BLOOD_SIDE_FRAME_OFS + 4 && actor->anim.parts.frame <= actor->fall_side * ZMB_FALL_BLOOD_SIDE_FRAME_OFS + ZMB_FALL_BLOOD_FRAME_END) {
                if (actor->anim.parts.frame & 1) {
                    p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[8];
                    vec.vx = ((Re2Split32 *)&p->local_tx)->u.lo;
                    vec.vy = ((Re2Split32 *)&p->local_ty)->u.lo + ZMB_BLOOD_OFS_Y_500;
                    vec.vz = ((Re2Split32 *)&p->local_tz)->u.lo;
                    p = RE2_PTR_GET(actor->parts, Re2PartsWork);
                    esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) << 3) + ZMB_ESP_BLOOD_DRIP_BASE,
                                  (actor_rand_u8() & BYTE_MASK) << 4,
                                  &p->world_mtx, &vec);
                }
            }
        }
        actor->state.parts.sub_state += skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZMB_SKEL_STEP_NORMAL);
        actor_apply_local_vel_xz(actor, actor->fall_side << 11);
        actor->vel_x -= ZMB_BACKFALL_DECEL;
        if (actor->vel_x < 0) {
            actor->vel_x = 0;
        }
        if (actor->vel_x == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        break;
    case ZOMBIE_BACKFALL_FINISH:
        actor->state.word = ZMB_RTN_CORPSE;
        break;
    }
}

void zombie_down_die(Re2Actor *actor, s32 anim_seq, s32 skel_data) {
    ZombieDownAnimTbl tbl;
    Re2SVec sv;
    Re2PartsWork *p;

    tbl = k_zombie_down_die_anim_tbl;
    switch (actor->routine.bytes.routine_2) {
    case ZOMBIE_DOWN_DIE_INIT:
        actor->ai_flags |= ZMB_FLG_FALL_BACK;
        if (actor->jaw_bone_a == 1) {
            actor->ai_flags &= ~ZMB_FLG_FALL_BACK;
        }
        if (((Re2Actor *)actor)->anim_state.bytes.routine_1 < tbl.a[actor->jaw_bone_a][0]) {
            actor->anim_state.s_word = RE2_BE4((tbl.a[actor->jaw_bone_a][1] << 24) + ZMB_ANIM_BLEND_31);
            actor->swing_hit_flg = 0;
        } else {
            actor->ai_flags &= ~ZMB_FLG_FALL_BACK;
            actor->anim_state.s_word = (RE2_BE4((tbl.a[actor->jaw_bone_a][2] << 24)) + ZMB_ANIM_DOWN_ALT_CTRL);
            actor->swing_hit_flg = 1;
        }
        actor->routine.bytes.routine_2 = 1;
        p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[8];
        actor->ik_flg |= 1;
        actor->invuln_timer |= S8_SIGN_BIT;
        sv.vx = ((Re2Split32 *)&p->local_tx)->u.lo;
        sv.vy = ((Re2Split32 *)&p->local_ty)->u.lo + ZMB_BLOOD_OFS_Y_300;
        sv.vz = ((Re2Split32 *)&p->local_tz)->u.lo;
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        esp_spawn_basic(ZMB_ESP_BLOOD_POOL, actor->rot_y.s, p->world_mtx, &sv);
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZMB_SFX_DIE_ALT : ZMB_SFX_DIE_MAIN, actor);
        actor_set_defeated_flag(actor);
        if (actor->routine.bytes.routine_1 == WPN_GRENADE_FLAME && !(actor->status_flags & ZMB_SPAWN_FLG_NO_BURN_FX)) {
            zombie_apply_burn_fx(actor);
        }
        if (actor->routine.bytes.routine_1 == WPN_GRENADE_ACID) {
            zombie_apply_acid_fx(actor);
            p = &RE2_PTR_GET(actor->parts, Re2PartsWork)[8];
            p->flags |= ZMB_PART_FLG_ACID;
            p->ang_vel_x = ZMB_ACID_MELT_PARAM;
            p->col_ofs_x = 0;
            p->vel_y = 0;
            ((s8 *)&p->cur_rot_z)[0] = ZMB_GIB_STEP_A;
            ((s8 *)&p->cur_rot_z)[1] = ZMB_GIB_STEP_A;
            p->tint_color = ZMB_ACID_TINT_RGB;
            esp_spawn_basic(ZMB_ESP_ACID_SMOKE, actor->rot_y.s, p->world_mtx, (Re2SVec *)0);
        }
        if (actor->routine.bytes.routine_1 == WPN_GRENADE_EXPL || actor->routine.bytes.routine_1 == WPN_ROCKET_LAUNCHER) {
            if (!(actor->status_flags & ZMB_SPAWN_FLG_NO_BURN_FX)) {
                zombie_apply_char_fx(actor);
            }
        }
        if (actor->routine.bytes.routine_1 == WPN_SPARK_SHOT) {
            zombie_spawn_spark_fx(actor);
        }
        actor->vel_x = ZMB_FALL_INIT_VEL_X;
    case ZOMBIE_DOWN_DIE_ANIM:
        if (skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZMB_SKEL_STEP_SLOW) != 0) {
            if (actor->swing_hit_flg == 0) {
                actor->routine.bytes.routine_2 = 2;
            } else {
                actor->routine.bytes.routine_2 = 3;
            }
        }
        break;
    case ZOMBIE_DOWN_DIE_BLEND_OUT:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZMB_SKEL_STEP_SLOW);
        if (((Re2Actor *)actor)->anim_state.bytes.routine_2 == 0) {
            actor->routine.bytes.routine_2 = 3;
        }
        break;
    case ZOMBIE_DOWN_DIE_FINISH:
        ((Re2Actor *)actor)->routine.s_word = ZMB_RTN_CORPSE;
        break;
    }
}

void zombie_event_dispatch(ZombieDeathActor *actor, s32 anim_seq, s32 skel_data) {
    RE2_FPTR_GET(k_zombie_event_state_tbl[actor->state.parts.death_type], k_zombie_event_state_tbl_PcFn)(actor, anim_seq, skel_data);
}

void zombie_event_idle(ZombieDeathActor *actor, s32 anim_seq, s32 skel_data) {
    u8 step;

    step = actor->state.parts.sub_state;
    switch (step) {                              
    case ZOMBIE_EVT_SUB_INIT:
        actor->anim.s_word = RE2_BE4(ZMB_ANIM_BLEND_15);
        actor->state.parts.sub_state = 1U;
        
    case ZOMBIE_EVT_SUB_LOOP:
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_seq), RE2_PTR(void, skel_data), ZMB_SKEL_STEP_NORMAL);
        if (actor->anim.parts.blend_step == 0) {
            actor_pin_foot_ik_anchor(actor, 0, 1);
        }
        return;
    }
}

void zombie_event_walk(ZombieDeathActor *actor) {
    u8 step;

    step = actor->state.parts.sub_state;
    switch (step) {                              
    case ZOMBIE_EVT_SUB_INIT:
        actor->state.parts.sub_state = 1U;
        actor->anim.s_word = RE2_BE4((actor->walk_anim_id << 24) + ZMB_ANIM_BLEND_15);
        
    case ZOMBIE_EVT_SUB_LOOP:
        actor_turn_toward_xz(actor, actor->nav_x, actor->nav_z, ZMB_EVENT_WALK_TURN_SPD);
        actor_extract_anim_root_delta(actor, RE2_PTR(void, actor->anim_bank_a), RE2_PTR(void, actor->anim_bank_b), 0);
        skelanim_step_euler_keyframe(actor, RE2_PTR(void, actor->anim_bank_a), RE2_PTR(void, actor->anim_bank_b), ZMB_SKEL_STEP_NORMAL);
        actor_apply_local_vel_xz(actor, 0);
        return;
    }
}
