/* Merged Pure-C TU: ovl11/ovl11_mod_03 (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 player_pos_x;
        u8 pad1AAC[4];
        s32 player_pos_z;
        u8 pad1AB4[0x16E];
        u8 player_floor_id;
        u8 pad1C23[0xCC];
        u8 grapple_state;
        u8 pad1CF0[0x4C];
        u32 *partner_flags_ptr;
    } s18000;
} ZombieFlinchGameState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 player_pos_x;
        s32 pad1AAC;
        s32 player_pos_z;
        u8 pad1AB4[0x23B];
        u8 grapple_state;
    } s18000;
} ZombieKnockGameState;
typedef struct {
    s16 vx, vy, vz, pad;
} ZombieBurnSVec;
typedef struct {
    s32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0x28];
    s32 tint_rgb;
    u8 pad64[0x114];
} ZombieBurnPart;
typedef struct {
    u8 pad00[5];
    u8 sub_state;
    u8 pad06[0x60];
    s16 rot_y;
    u8 pad68[0x142];
    u16 spawn_flags;
    u8 pad1AC[0x88];
    ZombieBurnPart *parts;
} ZombieBurnWork;
typedef struct {
    s16 vx, vy, vz, pad;
} ZombieSparkSVec;
typedef struct {
    u8 pad0[0x38];
    u8 world_mtx[0x140];
} ZombieSparkPart;
typedef struct {
    u8 pad0[0x66];
    s16 rot_y;
    u8 pad68[0x1CC];
    ZombieSparkPart *parts;
} ZombieSparkWork;
typedef struct {
    s32 w[5];
} Chunk20;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1A5C];
        u32 scenario_flags;
        u8 pad1A60[0x1A80 - 0x1A60];
        s32 player_flags;
        u8 pad1A84[0x20000 - 0x19A84];
    } s18000;
    struct {
        u8 pad0[0x1962];
        u8 gore_flags;
    } s20000;
} ZombieBisectGameState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad0[0x1AA8];
        s32 player_pos_x;
        s32 player_pos_y;
        s32 player_pos_z;
    } s18000;
} ZombieSlamGameState;
typedef struct {
    u8 pad0[0x18000];
    struct {
        u8 pad[0x1A5C];
        u32 scenario_flags;
    } s18000;
    u8 pad19A60[0x65A0];
    struct {
        u8 pad[0x1962];
        u8 gore_flags;
    } s20000;
} ZombieHeadshotGameState;
typedef struct {
    u8 pad00[0x38];
    s32 world_mtx;
} ZombieCrawlPart;
typedef struct {
    u8 pad00[4];
    union {
        s32 w;
        struct {
            u8 b0, b1, b2, b3;
        } b;
    } state;
    u8 pad08[0x1A2];
    u16 spawn_flags;
    u8 pad1AC[0x3C];
    s32 anim_word;
    u8 pad1EC[0x48];
    ZombieCrawlPart *parts;
    u8 pad238[0x7E];
    u16 status_bits;
    u8 pad2B8[0x1D];
    u8 voice_cooldown;
    u8 flame_hit_cnt;
} ZombieCrawlWork;
typedef struct {
    s16 vx, vy, vz, pad;
} ZombieSpinSVec;
typedef struct {
    u8 b[8];
} Chunk8;
typedef union {
    s32 w;
    struct { s16 hi, lo; } h;
    struct { u16 hi, lo; } uh;
} WordHalf;
typedef struct {
    u32 flags;
    u8 pad04[4];
    union {
        MATRIX mtx;
        struct {
            s16 m[3][3];
            s16 pad;
            WordHalf tx;
            WordHalf ty;
            WordHalf tz;
        } parts;
    } local_mtx;
    u8 pad28[2];
    s16 vel_y;
    u8 pad2C[0x0C];
    Chunk32 world_mtx;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
    u8 pad5E[2];
    s32 tint_rgb;
    void *parent_mtx;
    u8 pad68[0xC8];
    union {
        struct {
            s32 param_a;
            s32 param_b;
        } words;
        struct {
            s16 yaw;
            s16 pitch;
            s16 roll;
            s16 speed;
            s16 grav;
            s16 pad_a;
            s16 timer;
        } fly;
        struct {
            s16 off_x;
            s16 off_y;
            s8 rate_a;
            s8 rate_b;
            s16 scale_rate;
        } dissolve;
        struct {
            u8 pad0;
            u8 hit_part_idx;
            u16 knock_yaw;
        } slam;
    } fx;
    u8 pad140[0x38];
} ZombieBonePart;
typedef struct {
    u32 flags;
    union {
        s32 word;
        u32 uword;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 phase;
        } bytes;
    } state;
    u8 pad08[0x0C];
    union {
        MATRIX mtx;
        struct {
            s16 rot_m[3][3];
            s16 pad;
            WordHalf x;
            s32 y;
            WordHalf z;
        } pos;
    } transform;
    u8 pad34[0x30];
    s16 rot_x;
    s16 rot_y;
    u8 pad68[0xC4];
    s16 col_w;
    s16 col_d;
    u8 pad130[4];
    s16 col_y_min;
    s16 col_rad_a;
    s16 col_rad_b;
    s16 col_y_max;
    u8 pad13C[0x66];
    u8 floor_id;
    u8 pad1A3;
    s32 skel_data;
    s16 ground_y;
    u16 spawn_flags;
    u8 pad1AC[0x0C];
    union {
        Chunk32 chunk;
        s32 words[8];
    } detach_mtx;
    u16 tilt_x;
    u16 tilt_y;
    u16 tilt_z;
    u8 pad1DE[2];
    s16 vel_x;
    s16 vel_y;
    s16 vel_z;
    u8 pad1E6[2];
    union {
        s32 word;
        struct {
            u8 id;
            u8 frame;
            s8 blend;
            u8 pad;
        } bytes;
    } anim;
    u8 pad1EC[6];
    s16 hp;
    s16 timer_a;
    s16 timer_b;
    u8 pad1F8[0x0E];
    s8 work_cnt_a;
    s8 work_cnt_b;
    u8 pad208[0x10];
    s32 anim_data;
    u8 pad21C[0x18];
    ZombieBonePart *parts;
    u8 pad238[0x26];
    u16 floor_y;
    s16 target_x;
    s16 target_z;
    u8 pad264[8];
    u16 dmg_flags;
    u8 hit_zone;
    u8 stun_flags;
    u8 pad270[0x1C];
    u32 dist_to_player;
    u8 pad290[0x0C];
    ZombieBonePart *wall_hit;
    u8 pad2A0[0x14];
    u8 gait_anim_id;
    u8 pad2B5;
    u16 status_bits;
    u8 pad2B8[6];
    u8 knockback_flag;
    u8 stagger_hp;
    u8 pad2C0[4];
    u32 prev_state;
    u32 saved_state;
    u8 pad2CC;
    u8 bisect_fallback;
    s16 saved_floor_y;
    u8 pad2D0[5];
    u8 voice_cooldown;
    u8 flame_hit_cnt;
} ZombieDamageActor;
typedef struct {
    u8 pad0[0x19AA8];
    WordHalf player_pos_x;
    s32 player_pos_y;
    WordHalf player_pos_z;
    u8 pad19AB4[0x23B];
    u8 grapple_state;
} ZombieSpinGameState;
typedef struct {
    u32 flags;
    u8 pad04[0x34];
    u8 world_mtx[0x140];
} ZombieDieDispPart;
typedef struct ZombieDieDispWork {
    u32 flags;
    union {
        u32 w;
        struct { u8 b0, b1, b2, b3; } b;
    } state;
    u8 pad08[0x1A2];
    u16 spawn_flags;
    u8 pad1AC[0x88];
    ZombieDieDispPart *parts;
    u8 pad238[0x36];
    u8 hit_zone;
    u8 pad26F[0x47];
    u16 status_bits;
} ZombieDieDispWork;
typedef struct {
    u8 pad0[0x19A80];
    u32 player_flags;
    u8 player_main_state;
    u8 pad19A85[0x24B];
    ZombieDieDispWork *player_attacker;
    u8 pad19CD4[0x8];
    u8 player_grapple_flags;
    u8 pad19CDD[0x12];
    u8 grapple_state;
    u8 pad19CF0[0x77AC];
    u16 kill_count;
} ZombieDieDispGameState;

extern s32 g_player_pos;
extern u8 k_zombie_flinch_stagger_tbl[];
extern s32 k_gte_identity_mtx;
extern const Chunk8 k_zombie_spin_hit_anim_tbl;
extern s32 g_player_state_word;
extern void (*k_zombie_die_weapon_tbl[][9])(ZombieDieDispWork *, s32, s32);
extern void (*k_zombie_die_posture_tbl[])(ZombieDieDispWork *, s32, s32);

extern s32 actor_turn_toward_xz();
extern s32 actor_calc_turn_step_xz();
extern s32 actor_is_outside_yaw_cone();
extern u32 actor_rand_u8(void);
extern void gte_comp_matrix_asm(void *, void *, MATRIX *);
extern void zombie_die_blast(void *, s32, s32);
extern void zombie_die_back_fall(void *, s32, s32);
extern s32 gte_apply_matrix_sv_asm();
extern s32 skelanim_lerp_rot_matrix();
extern s32 esp_kill_by_bank_id();
extern void zombie_down_die(ZombieDieDispWork *, s32, s32);
void zombie_damage_knockback(ZombieDamageActor *actor, s32 arg1, s32 arg2);
void zombie_apply_burn_fx(ZombieBurnWork *arg0);
void zombie_apply_acid_fx(ZombieDamageActor *actor);
void zombie_spawn_spark_fx(ZombieSparkWork *arg0);

enum ZombieFlinchStep {
    ZOMBIE_FLINCH_INIT    = 0,
    ZOMBIE_FLINCH_BEND    = 1,
    ZOMBIE_FLINCH_RECOVER = 2,
    ZOMBIE_FLINCH_FINISH  = 3
};

enum ZombieKnockbackStep {
    ZOMBIE_KNOCKBACK_INIT   = 0,
    ZOMBIE_KNOCKBACK_PLAY   = 1,
    ZOMBIE_KNOCKBACK_FINISH = 2
};

enum ZombieBisectStep {
    ZOMBIE_BISECT_INIT   = 0,
    ZOMBIE_BISECT_SPLIT  = 1,
    ZOMBIE_BISECT_FINISH = 2
};

enum ZombieStaggerStep {
    ZOMBIE_STAGGER_INIT   = 0,
    ZOMBIE_STAGGER_PLAY   = 1,
    ZOMBIE_STAGGER_FINISH = 2
};

enum ZombieWallSlamStep {
    ZOMBIE_WALL_SLAM_INIT      = 0,
    ZOMBIE_WALL_SLAM_SLIDE     = 1,
    ZOMBIE_WALL_SLAM_HOLD_INIT = 2,
    ZOMBIE_WALL_SLAM_HOLD_WAIT = 3,
    ZOMBIE_WALL_SLAM_RISE_INIT = 4,
    ZOMBIE_WALL_SLAM_RISE_STEP = 5,
    ZOMBIE_WALL_SLAM_FINISH    = 6
};

enum ZombieHeadshotStep {
    ZOMBIE_HEADSHOT_INIT   = 0,
    ZOMBIE_HEADSHOT_PLAY   = 1,
    ZOMBIE_HEADSHOT_FINISH = 2
};

enum ZombieCrawlDmgStep {
    ZOMBIE_CRAWL_DMG_INIT   = 0,
    ZOMBIE_CRAWL_DMG_PLAY   = 1,
    ZOMBIE_CRAWL_DMG_FINISH = 2
};

enum ZombieDownDmgStep {
    ZOMBIE_DOWN_DMG_INIT    = 0,
    ZOMBIE_DOWN_DMG_BEND    = 1,
    ZOMBIE_DOWN_DMG_RECOVER = 2,
    ZOMBIE_DOWN_DMG_FINISH  = 3
};

enum ZombieSpinHitStep {
    ZOMBIE_SPIN_HIT_INIT   = 0,
    ZOMBIE_SPIN_HIT_PLAY   = 1,
    ZOMBIE_SPIN_HIT_FINISH = 2
};

void zombie_damage_flinch(ZombieDamageActor *actor, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 esp_spawn_basic();
    extern s32 gte_mtx_mul_inplace();
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_mul_matrix_asm();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern ZombieFlinchGameState g_game_state;

    SVECTOR sp10;
    MATRIX sp18;
    s32 pad[4];
    u32 dist = actor->dist_to_player;
    ZombieBonePart *p;

    if (actor->knockback_flag == 1) {
        zombie_damage_knockback(actor, arg1, arg2);
        return;
    }
    switch (actor->state.bytes.step) {
    case ZOMBIE_FLINCH_INIT: {
        u8 saved;
        s32 off;
        u8 v;
        if (actor->gait_anim_id != actor->anim.bytes.id) {
            actor->anim.word = (actor->gait_anim_id << 24) + 0xF00;
        }
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(!(actor_rand_u8() & 1) ? 0xC : 0xB, actor);
            actor->voice_cooldown = 0x96;
        }
        actor->work_cnt_b = 0x18;
        if (actor->state.bytes.sub == 0x10) {
            if (!(actor->spawn_flags & 0x80) && actor->flame_hit_cnt >= 9U) {
                zombie_apply_burn_fx(actor);
                actor->status_bits |= 0x800;
            }
            actor->work_cnt_b = 2;
            actor->flame_hit_cnt += 1;
        }
        saved = actor->anim.bytes.frame;
        actor->anim.bytes.frame = 0;
        actor_extract_anim_root_delta(actor, actor->skel_data, actor->anim_data, 0);
        off = 0;
        actor->anim.bytes.frame = saved;
        actor_extract_anim_root_delta(actor, actor->skel_data, actor->anim_data, 0);
        actor->state.bytes.step = 1;
        actor->timer_b = 1;
        actor->timer_a = 0;
        v = actor->stagger_hp - k_zombie_flinch_stagger_tbl[actor->state.bytes.sub - 1];
        actor->stagger_hp = v;
        if (!(actor->spawn_flags & 0x40) && (s8)v <= 0 && actor->hp >= 0x51) {
            actor->stagger_hp = (actor_rand_u8() & 0xF) + 0x10;
        }
        if (actor->dmg_flags & 0x20) {
            actor->timer_b = -1;
            off = 0x800;
        }
        if (actor->state.bytes.sub != 0x10) {
            if ((u8)(actor->hit_zone % 3U) != 0) {
                p = &actor->parts[8];
                sp10.vx = p->local_mtx.parts.tx.uh.lo - (actor->timer_b * 0x64);
                sp10.vy = p->local_mtx.parts.ty.uh.lo + 0x12C;
                sp10.vz = p->local_mtx.parts.tz.uh.lo;
                p = actor->parts;
                esp_spawn_basic(0x17D0, (s16)((u16)actor->rot_y - off), &p->world_mtx, &sp10);
            } else {
                ZombieBonePart *p2 = actor->parts;
                sp10.vx = 0;
                sp10.vy = 0x320;
                sp10.vz = 0;
                esp_spawn_basic(0x17D0, (s16)((u16)actor->rot_y - off), &p2[1].world_mtx, &sp10);
            }
        }
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 0x10);
        if (actor->state.bytes.sub == 0xE) {
            zombie_spawn_spark_fx(actor);
        }
    }
    case ZOMBIE_FLINCH_BEND:
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 0x10);
        actor_extract_anim_root_delta(actor, actor->skel_data, actor->anim_data, 0);
        actor->vel_x >>= 1;
        actor->vel_z >>= 1;
        skelanim_step_euler_keyframe(actor, actor->skel_data, actor->anim_data, 0x100);
        p = actor->parts;
        sp10.vx = 0;
        sp10.vy = 0;
        sp10.vz = -(actor->timer_a * actor->work_cnt_b * 8) * actor->timer_b;
        gte_rot_matrix_yxz(&sp10, &sp18);
        gte_mul_matrix_asm(&p->local_mtx.mtx, &sp18);
        sp10.vx = 0;
        sp10.vy = 0;
        {
            s32 k = actor->timer_b * 8;
            sp10.vz = (actor->timer_a * actor->work_cnt_b) * k;
        }
        p++;
        gte_rot_matrix_yxz(&sp10, &sp18);
        gte_mtx_mul_inplace(&sp18, &p->local_mtx.mtx);
        if (actor->timer_a++ >= 3) {
            actor->state.bytes.step = 2;
            actor->timer_a = 0x10;
            if (actor->state.bytes.sub == 0xE) {
                zombie_spawn_spark_fx(actor);
            }
        }
        break;
    case ZOMBIE_FLINCH_RECOVER:
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 0x10);
        actor_extract_anim_root_delta(actor, actor->skel_data, actor->anim_data, 0);
        skelanim_step_euler_keyframe(actor, actor->skel_data, actor->anim_data, 0x100);
        p = actor->parts;
        sp10.vx = 0;
        sp10.vy = 0;
        sp10.vz = -(actor->timer_a * actor->work_cnt_b) * actor->timer_b;
        gte_rot_matrix_yxz(&sp10, &sp18);
        gte_mul_matrix_asm(&p->local_mtx.mtx, &sp18);
        sp10.vx = 0;
        sp10.vy = 0;
        sp10.vz = actor->timer_a * actor->work_cnt_b * actor->timer_b;
        p++;
        gte_rot_matrix_yxz(&sp10, &sp18);
        gte_mtx_mul_inplace(&sp18, &p->local_mtx.mtx);
        actor->timer_a -= 1;
        if (actor->timer_a == -1) {
            actor->state.bytes.step = 3;
        }
        if (dist < 0x514U && !(g_game_state.s18000.grapple_state & 0x80) && actor->floor_id == g_game_state.s18000.player_floor_id && !(*g_game_state.s18000.partner_flags_ptr & 1)) {
            if (!(actor->status_bits & 0x20) && actor_is_outside_yaw_cone(&actor->transform.pos.x, &g_player_pos, (s16)((u16)actor->rot_y + 0x100), 0x120) == 0) {
                actor->state.word = 0x01030000;
            }
            if (!(actor->status_bits & 0x40) && actor_is_outside_yaw_cone(&actor->transform.pos.x, &g_player_pos, (s16)((u16)actor->rot_y - 0x100), 0x120) == 0) {
                actor->state.word = 0x01030000;
            }
        }
        break;
    case ZOMBIE_FLINCH_FINISH: {
        s32 flag1, flag2;
        if (actor->state.bytes.sub == 0xE) {
            zombie_spawn_spark_fx(actor);
        }
        flag1 = 0;
        if (actor_calc_turn_step_xz(actor, g_game_state.s18000.player_pos_x, g_game_state.s18000.player_pos_z, 0x200) == 0 && actor->dist_to_player < 0xFA0U && !(g_game_state.s18000.grapple_state & 0x80)) {
            u32 r = actor_rand_u8() & 0xF;
            flag1 = (r == 0);
        }
        if (flag1 != 0) {
            actor->state.word = 0x010B0000;
            return;
        }
        flag2 = 0;
        if (actor_calc_turn_step_xz(actor, g_game_state.s18000.player_pos_x, g_game_state.s18000.player_pos_z, 0x400) != 0) {
            flag2 = actor_rand_u8() & 1;
        }
        if (flag2 != 0) {
            actor->state.word = 0x010C0000;
            return;
        }
        if (actor_rand_u8() & 1) {
            actor->state.word = 0x01020000;
            return;
        }
        actor->state.word = 0x01010000;
        if (actor->gait_anim_id == actor->anim.bytes.id) {
            actor->state.word = 0x01010100;
            actor->work_cnt_b = (actor_rand_u8() & 0xF) * 2;
            actor->timer_a = 0x1E;
            actor->work_cnt_a = (actor_rand_u8() & 0x1F) + 0x1E;
            actor->timer_b = (actor_rand_u8() & 0xFF) + 0x12C;
            break;
        }
        return;
    }
    }
    if (actor->gait_anim_id == actor->anim.bytes.id) {
        actor_apply_local_vel_xz(actor, 0);
    }
}

void zombie_damage_knockback(ZombieDamageActor *actor, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 esp_spawn_basic();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern ZombieKnockGameState g_game_state;

    s16 sp10[2] = { -450, 0 };
    SVECTOR sp18;
    ZombieBonePart *p;

    switch (actor->state.bytes.step) {
    case ZOMBIE_KNOCKBACK_INIT: {
        u32 flg;
        s32 off;
        actor->timer_b = 0xA;
        actor->state.bytes.step = 1;
        flg = actor->dmg_flags & 0x20;
        {
            s32 d = (flg != 0);
            actor->anim.word = ((4 - d) << 24) + 0x300;
        }
        actor->vel_x = sp10[(actor->dmg_flags >> 5) & 1];
        actor->vel_z = 0;
        actor_apply_local_vel_xz(actor, 0);
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, 0x10);
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, actor);
            actor->voice_cooldown = 0x96;
        }
        off = 0;
        actor->work_cnt_a = 1;
        if (actor->dmg_flags & 0x20) {
            off = 0x800;
            actor->work_cnt_a = -1;
        }
        if ((u8)(actor->hit_zone % 3U) != 0) {
            p = &actor->parts[8];
            sp18.vx = p->local_mtx.parts.tx.uh.lo - actor->work_cnt_a * 0x64;
            sp18.vy = p->local_mtx.parts.ty.uh.lo + 0x12C;
            sp18.vz = p->local_mtx.parts.tz.uh.lo;
            p = actor->parts;
            esp_spawn_basic(0x17D0, (s16)((u16)actor->rot_y - off), &p->world_mtx, &sp18);
        } else {
            ZombieBonePart *q = actor->parts;
            sp18.vx = 0;
            sp18.vy = 0x320;
            sp18.vz = 0;
            esp_spawn_basic(0x17D0, (s16)((u16)actor->rot_y - off), &q[1].world_mtx, &sp18);
            actor->work_cnt_a = 0;
        }
        if (actor->state.bytes.sub == 0xA && !(actor->spawn_flags & 0x80)) {
            zombie_apply_burn_fx(actor);
            actor->status_bits |= 0x800;
        }
        if (actor->state.bytes.sub == 0xB) {
            if (!(actor->status_bits & 0x1000) && !(actor_rand_u8() & 1)) {
                s32 bit = ((s32)(actor_rand_u8() & 0xFF) >> (actor_rand_u8() & 3)) & 1;
                actor->status_bits |= 0x20;
                if (bit != 0) {
                    actor->status_bits = (actor->status_bits & 0xFFDF) | 0x40;
                }
                p = &actor->parts[bit * 3 + 10];
                p->fx.dissolve.off_x = 0;
                p->fx.dissolve.off_y = 0;
                p->fx.dissolve.scale_rate = -0x7FCE;
                p->fx.dissolve.rate_a = 5;
                p->fx.dissolve.rate_b = 5;
                p->tint_rgb = 0x304040;
                p->flags |= 0x10;
                esp_spawn_basic(0x040F0BB8, actor->rot_y, &p->world_mtx, 0);
                p++;
                p->fx.dissolve.off_x = 0;
                p->fx.dissolve.off_y = 0;
                p->fx.dissolve.scale_rate = -0x7FCE;
                p->fx.dissolve.rate_a = 5;
                p->fx.dissolve.rate_b = 5;
                p->tint_rgb = 0x304040;
                p->flags |= 0x10;
                esp_spawn_basic(0x040F07D0, actor->rot_y, &p->world_mtx, 0);
            }
            zombie_apply_acid_fx(actor);
        }
    }
    case ZOMBIE_KNOCKBACK_PLAY:
        actor_extract_anim_root_delta(actor, arg1, arg2, 0);
        actor->state.bytes.step += skelanim_step_euler_keyframe(actor, arg1, arg2, 0x400);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->timer_b != 0 && actor->work_cnt_a != 0) {
            if (!((u16)actor->timer_b & 1)) {
                p = actor->parts;
                if (actor->knockback_flag == 0) {
                    s32 r1 = actor_rand_u8();
                    s32 r2 = actor_rand_u8();
                    esp_spawn_basic(0x1F40, (s16)(((u16)actor->rot_y + (r1 & 0xFF) * 0x10) - (r2 & 0xFF) * 0x10), &p->world_mtx, &actor->vel_x);
                } else {
                    s32 r1, r2;
                    actor->vel_y -= 0x1F4;
                    r1 = actor_rand_u8();
                    r2 = actor_rand_u8();
                    esp_spawn_basic(0x13E8, (s16)(((u16)actor->rot_y + (r1 & 0xFF) * 0x10) - (r2 & 0xFF) * 0x10), &p->world_mtx, &actor->vel_x);
                }
            }
            actor->timer_b -= 1;
        }
        break;
    case ZOMBIE_KNOCKBACK_FINISH: {
        s32 flag1;
        actor->state.word = 0x01010000;
        if ((s8)actor->stagger_hp <= 0) {
            actor->stagger_hp = (actor_rand_u8() & 0x10) + 0xF;
            actor->knockback_flag = 0;
        }
        flag1 = 0;
        if (actor_calc_turn_step_xz(actor, g_game_state.s18000.player_pos_x, g_game_state.s18000.player_pos_z, 0x200) == 0 &&
            actor->dist_to_player < 0xFA0U &&
            !(g_game_state.s18000.grapple_state & 0x80)) {
            u32 r = actor_rand_u8() & 3;
            flag1 = (r == 0);
        }
        if (flag1 != 0) {
            actor->state.word = 0x010B0000;
        } else {
            s32 flag2 = 0;
            if (actor->dist_to_player < 0xBB8U &&
                actor_calc_turn_step_xz(actor, g_game_state.s18000.player_pos_x, g_game_state.s18000.player_pos_z, 0x384) != 0) {
                flag2 = actor_rand_u8() & 1;
            }
            if (flag2 != 0) {
                actor->state.word = 0x010C0000;
            } else if (actor_rand_u8() & 1) {
                actor->state.word = 0x01020000;
            }
        }
        break;
    }
    }
}

void zombie_apply_burn_fx(ZombieBurnWork *arg0) {
    extern void esp_spawn_basic(s32, s32, void *, ZombieBurnSVec *);

    ZombieBurnSVec sv;
    ZombieBurnPart *p;

    arg0->spawn_flags |= 0x80;
    sv.vx = 0;
    sv.vy = 0xC8;
    sv.vz = 0;
    p = arg0->parts;
    if (actor_rand_u8() & 1) {
        esp_spawn_basic(0x05032710, arg0->rot_y, p->world_mtx, &sv);
        if (arg0->parts[8].flags & 1) {
            esp_spawn_basic(0x05031388, arg0->rot_y, arg0->parts[8].world_mtx, NULL);
        }
        if (arg0->parts[3].flags & 1) {
            esp_spawn_basic(0x050313E8, arg0->rot_y, arg0->parts[3].world_mtx, &sv);
        }
    } else {
        esp_spawn_basic(0x05032710, arg0->rot_y, p->world_mtx, NULL);
        if (arg0->parts[3].flags & 1) {
            esp_spawn_basic(0x05031388, arg0->rot_y, arg0->parts[3].world_mtx, &sv);
        }
        {
            ZombieBurnPart *q = arg0->parts;
            sv.vy = -0xC8;
            if (q[6].flags & 1) {
                esp_spawn_basic(0x050313E8, arg0->rot_y, q[6].world_mtx, &sv);
            }
        }
    }
    if (arg0->sub_state != 0x10) {
        p = arg0->parts;
        p[0].tint_rgb = 0x404040;
        arg0->parts[1].tint_rgb = 0x484848;
        arg0->parts[2].tint_rgb = 0x707070;
        arg0->parts[5].tint_rgb = 0x707070;
        arg0->parts[8].tint_rgb = 0x505050;
        arg0->parts[9].tint_rgb = 0x505050;
        arg0->parts[10].tint_rgb = 0x484848;
        arg0->parts[11].tint_rgb = 0x404040;
        arg0->parts[12].tint_rgb = 0x505050;
        arg0->parts[13].tint_rgb = 0x404040;
        arg0->parts[14].tint_rgb = 0x404040;
    }
}

void zombie_apply_acid_fx(ZombieDamageActor *actor) {
    extern s32 esp_spawn_basic();

    u8 pad[4];
    ZombieBonePart *p;
    (void)pad;
    actor->status_bits |= 0x1800;
    p = actor->parts;
    p[0].tint_rgb = 0x304040;
    actor->parts[1].tint_rgb = 0x304040;
    actor->parts[2].tint_rgb = 0x405050;
    actor->parts[5].tint_rgb = 0x405050;
    actor->parts[8].tint_rgb = 0x304040;
    actor->parts[9].tint_rgb = 0x506060;
    actor->parts[12].tint_rgb = 0x506060;
    esp_spawn_basic(0x040F1770, actor->rot_y, &actor->parts[0].world_mtx, 0);
    p = actor->parts;
    if (p[12].flags & 1) {
        esp_spawn_basic(0x040F0FA0, actor->rot_y, &p[12].world_mtx, 0);
    }
    if (actor->parts[3].flags & 1) {
        esp_spawn_basic(0x040F0FA0, actor->rot_y, &actor->parts[3].world_mtx, 0);
    }
}

void zombie_apply_char_fx(ZombieDamageActor *actor) {
    extern void esp_spawn_basic();

    SVECTOR sv;
    ZombieBonePart *p0;
    ZombieBonePart *p;

    sv.vx = 0;
    sv.vy = 0xC8;
    sv.vz = 0;
    p0 = actor->parts;
    esp_spawn_basic(0x05032710, actor->rot_y, &p0[0].world_mtx, &sv);
    p = actor->parts;
    if (p[3].flags & 1) {
        esp_spawn_basic(0x050313E8, actor->rot_y, &p[3].world_mtx, &sv);
    }
    p0 = actor->parts;
    p0[0].tint_rgb = 0x404040;
    actor->parts[1].tint_rgb = 0x484848;
    actor->parts[2].tint_rgb = 0x707070;
    actor->parts[5].tint_rgb = 0x707070;
    actor->parts[9].tint_rgb = 0x505050;
    actor->parts[10].tint_rgb = 0x484848;
    actor->parts[11].tint_rgb = 0x404040;
    actor->parts[12].tint_rgb = 0x505050;
    actor->parts[13].tint_rgb = 0x404040;
    actor->parts[14].tint_rgb = 0x404040;
}

void zombie_spawn_spark_fx(ZombieSparkWork *arg0) {
    extern void esp_spawn_basic(u32, s16, void *, ZombieSparkSVec *);

    ZombieSparkSVec sp10;
    ZombieSparkPart *p;

    p = arg0->parts;
    sp10.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x13E8) | 0x06000000, arg0->rot_y, &p[0].world_mtx, &sp10);

    p = arg0->parts;
    sp10.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1000) | 0x06000000, arg0->rot_y, &p[0].world_mtx, &sp10);

    p = arg0->parts;
    sp10.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0x1000) | 0x06000000, arg0->rot_y, &p[0].world_mtx, &sp10);

    p = arg0->parts;
    sp10.vx = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vy = 0x80 - (actor_rand_u8() & 0xFF);
    sp10.vz = 0x80 - (actor_rand_u8() & 0xFF);
    esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0xC18) | 0x06000000, arg0->rot_y, &p[0].world_mtx, &sp10);

    p = arg0->parts;
    esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) | 0x040C1000, arg0->rot_y, &p[0].world_mtx, NULL);

    {
        ZombieSparkPart *p2;
        p2 = arg0->parts;
        esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0xC18) | 0x06000000, arg0->rot_y, &p2[9].world_mtx, &sp10);

        p2 = arg0->parts;
        esp_spawn_basic((((actor_rand_u8() & 0xFF) * 8) + 0xC18) | 0x06000000, arg0->rot_y, &p2[3].world_mtx, &sp10);
    }
}

void zombie_damage_bisect(ZombieDamageActor *actor, s32 arg1, s32 arg2) {
    extern void actor_apply_local_vel_xz(void *, s32);
    extern void actor_extract_anim_root_delta(void *, s32, s32, s32);
    extern void actor_set_defeated_flag(void *);
    extern void esp_spawn_basic(s32, s32, void *, void *);
    extern void gte_mtx_mul_inplace(MATRIX *, void *);
    extern void gte_rot_matrix_yxz(void *, MATRIX *);
    extern void gte_mtx_transpose(MATRIX *, MATRIX *);
    extern void gte_mul_matrix_asm(void *, MATRIX *);
    extern void sndmgr_queue_actor_sfx(s32, void *);
    extern s32 skelanim_step_euler_keyframe(void *, s32, s32, s32);
    extern ZombieBisectGameState g_game_state;

    s16 spd[2] = { -0xFA, 0x64 };
    s32 pad[2];
    union {
        MATRIX mtx;
        s32 words[8];
    } m1;
    MATRIX m2;
    ZombieBonePart *p;
    s32 cnt;

    if (actor->bisect_fallback == 1) {
        zombie_die_back_fall(actor, arg1, arg2);
        return;
    }
    if (actor->bisect_fallback == 2) {
        zombie_die_blast(actor, arg1, arg2);
        return;
    }

    switch (actor->state.bytes.step) {
    case ZOMBIE_BISECT_INIT:
        if (g_game_state.s18000.player_flags < 0) {
            actor->bisect_fallback = 2;
            zombie_die_blast(actor, arg1, arg2);
            return;
        }
        if (actor->ground_y != 0) {
            actor->bisect_fallback = 1;
            zombie_die_back_fall(actor, arg1, arg2);
            return;
        }
        if (g_game_state.s18000.scenario_flags & 0x10000000) {
            actor->bisect_fallback = 1;
            zombie_die_back_fall(actor, arg1, arg2);
            return;
        }
        if (!(g_game_state.s20000.gore_flags & 8)) {
            actor->bisect_fallback = 1;
            zombie_die_back_fall(actor, arg1, arg2);
            return;
        }
        if ((actor_rand_u8() & 3) && actor->state.bytes.main == 3) {
            actor->bisect_fallback = 1;
            zombie_die_back_fall(actor, arg1, arg2);
            return;
        }
        actor->state.bytes.step = 1;
        actor->tilt_x = 0;
        actor->tilt_y = 0;
        actor->tilt_z = 0;
        actor->timer_a = 0;
        actor->work_cnt_b = 0;
        { s32 f = actor->dmg_flags & 0x20; f = (f > 0); actor->anim.word = ((4 - f) << 24) + 0x300; }
        actor->vel_x = spd[(actor->dmg_flags >> 5) & 1];
        actor->vel_z = 0;
        actor_apply_local_vel_xz(actor, 0);
        p = actor->parts;
        p->fx.words.param_a = 0x40;
        p->fx.words.param_b = 0x101030;
        p->flags |= 0x80;
        esp_spawn_basic(0x1770, (actor_rand_u8() & 0xFF) * 0x10, &p->world_mtx, NULL);
        esp_spawn_basic((((actor_rand_u8() & 0xFF) + 0x7D0) * 2) | 0x08000000, (actor_rand_u8() & 0xFF) * 0x10, &p->world_mtx, NULL);
        cnt = (actor_rand_u8() & 3) + 2;
        do {
            cnt--;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) + 0xC00) | 0x09020000, (actor_rand_u8() & 0xFF) * 0x10, &p->world_mtx, NULL);
        } while (cnt != 0);
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, actor);
            actor->voice_cooldown = 0x96;
        }
        sndmgr_queue_actor_sfx(9, actor);
        actor->saved_floor_y = actor->floor_y;
        actor_set_defeated_flag(actor);
        actor->stun_flags |= 0x80;
        /* fallthrough */
    case ZOMBIE_BISECT_SPLIT:
        actor_extract_anim_root_delta(actor, arg1, arg2, 0);
        actor->state.bytes.step += skelanim_step_euler_keyframe(actor, arg1, arg2, 0x400);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->state.bytes.step == 2) {
            p = actor->parts;
            gte_rot_matrix_yxz(&actor->tilt_x, &m1.mtx);
            gte_mul_matrix_asm(&p->local_mtx.mtx, &m1.mtx);
            p++;
            gte_mtx_transpose(&m1.mtx, &m2);
            gte_mtx_mul_inplace(&m2, &p->local_mtx.mtx);
        }
        if (actor->anim.bytes.frame != 0 && !(actor->anim.bytes.frame & 3)) {
            p = actor->parts;
            esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x1770, (actor_rand_u8() & 0xFF) * 0x10, &p->world_mtx, &actor->vel_x);
        }
        break;
    case ZOMBIE_BISECT_FINISH:
        p = actor->parts;
        actor->status_bits &= 0xFFFB;
        actor->stun_flags &= 0x7F;
        p->vel_y = -0xC8;
        p->rot_x = 0;
        p->rot_y = 0;
        p->rot_z = 0x400;
        actor->transform.pos.y = actor->saved_floor_y;
        actor->status_bits |= 1;
        if (actor->state.bytes.main == 3) {
            actor->hp = 0xA;
        }
        actor->spawn_flags = 0x2001;
        actor->col_rad_a = 0xC8;
        actor->col_rad_b = 0xC8;
        actor->col_w = 0xC8;
        actor->col_d = 0xC8;
        actor->col_y_min = -0x15E;
        actor->col_y_max = 0x15E;
        actor->state.uword = 0x01000000;
        actor->flags = (actor->flags & 0xF3FFFFFF) | 0x04000000;
        actor->anim.word = 0x05000F00;
        skelanim_step_euler_keyframe(actor, arg1, arg2, 0x100);
        return;
    }

    if (actor->state.bytes.step < 2) {
        p = actor->parts;
        if (actor->anim.bytes.frame < 0xA) {
            actor->tilt_y = 0;
            actor->tilt_x -= actor->work_cnt_b * 0x10;
            actor->tilt_z += actor->work_cnt_b * 0x18;
            actor->work_cnt_b++;
        }
        if (actor->anim.bytes.frame >= 0xB && actor->anim.bytes.frame < 0x1E) {
            actor->tilt_x += actor->work_cnt_b * 8;
            actor->tilt_y -= actor->timer_a * 2;
            actor->tilt_z -= actor->work_cnt_b * 2;
            actor->work_cnt_b--;
            actor->timer_a++;
        }
        if (actor->anim.bytes.frame >= 0x1F && actor->anim.bytes.frame < 0x32) {
            actor->tilt_x -= actor->work_cnt_b * 4;
            actor->tilt_y += actor->timer_a * 2;
            actor->tilt_z -= actor->work_cnt_b * 2;
            actor->work_cnt_b++;
            actor->timer_a--;
        }
        {
            gte_rot_matrix_yxz(&actor->tilt_x, &m1.mtx);
            gte_mul_matrix_asm(&p->local_mtx.mtx, &m1.mtx);
            p++;
            gte_mtx_transpose(&m1.mtx, &m2);
            gte_mtx_mul_inplace(&m2, &p->local_mtx.mtx);
        }
    }
    if (actor->anim.bytes.frame == 0x14 && actor->state.bytes.step == 1) {
        ZombieBonePart *q = actor->parts;
        q[1].parent_mtx = &actor->detach_mtx;
        actor->detach_mtx.chunk = q[0].world_mtx;
        actor->timer_b = 0xA;
        actor->work_cnt_a = 2;
        actor->detach_mtx.words[5] = actor->transform.pos.x.w;
        actor->detach_mtx.words[7] = actor->transform.pos.z.w;
        {
            ZombieBonePart *r = actor->parts;
            esp_spawn_basic(0x31000, (actor_rand_u8() & 0xFF) * 0x10, &r[1].world_mtx, NULL);
        }
        sndmgr_queue_actor_sfx(9, actor);
    }
    if (actor->anim.bytes.frame >= 0x14 && actor->state.bytes.step == 1) {
        p = actor->parts;
        p[1].flags |= 0x9000;
        p[2].flags |= 0x9000;
        p[3].flags |= 0x9000;
        p[4].flags |= 0x9000;
        p[5].flags |= 0x9000;
        p[6].flags |= 0x9000;
        p[7].flags |= 0x9000;
        gte_rot_matrix_yxz(&actor->rot_x, &actor->transform.mtx);
        gte_comp_matrix_asm(&actor->transform.mtx, &p->local_mtx.mtx, &m1.mtx);
        actor->detach_mtx.words[0] = m1.words[0];
        actor->detach_mtx.words[1] = m1.words[1];
        actor->detach_mtx.words[2] = m1.words[2];
        actor->detach_mtx.words[3] = m1.words[3];
        actor->detach_mtx.words[4] = m1.words[4];
        actor->detach_mtx.words[6] = p->local_mtx.parts.ty.w + actor->saved_floor_y;
        if (actor->work_cnt_a != 0) {
            actor->transform.pos.y += actor->timer_b;
            actor->timer_b += 5;
            if (actor->anim.bytes.frame >= 0x23) {
                actor->timer_b += 0x32;
            }
        }
        {
            s32 y0 = actor->saved_floor_y - 0xC8;
            if (y0 - p->local_mtx.parts.ty.w < actor->transform.pos.y && actor->work_cnt_a != 0) {
                s32 y1;
                actor->timer_b = -(actor->timer_b >> 3);
                y1 = actor->saved_floor_y - 0x12C;
                actor->transform.pos.y = y1 - p->local_mtx.parts.ty.w;
                actor->work_cnt_a--;
                sndmgr_queue_actor_sfx(4, actor);
            }
        }
    }
}

static inline s32 is_nz(u32 v) { return v != 0; }

void zombie_damage_stagger(ZombieDamageActor *actor, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 skelanim_step_euler_keyframe();

    s16 unused[2] = { -450, 250 };
    s32 pad[2];
    switch (actor->state.bytes.step) {
    case ZOMBIE_STAGGER_INIT:
        actor->state.bytes.step = 1;
        actor->anim.word = ((4 - is_nz(actor->dmg_flags & 0x20)) << 0x18) + 0x300;
        actor->timer_b = 0xA;
    case ZOMBIE_STAGGER_PLAY:
        actor_extract_anim_root_delta(actor, arg1, arg2, 0);
        actor->state.bytes.step += skelanim_step_euler_keyframe(actor, arg1, arg2, 0x400);
        actor_apply_local_vel_xz(actor, 0);
        return;
    case ZOMBIE_STAGGER_FINISH:
        actor->state.word = 0x01010000;
        return;
    }
}

void zombie_damage_wall_slam(ZombieDamageActor *actor) {
    extern s32 actor_atan2_xz(s32, s32, s32, s32);
    extern s32 esp_spawn_basic();
    extern void gte_rot_matrix_yxz(void *, void *);
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern ZombieSlamGameState g_game_state;

    MATRIX sp10;
    SVECTOR sp30;
    ZombieBonePart *p;

    switch (actor->state.bytes.step) {
    case ZOMBIE_WALL_SLAM_INIT: {
        s32 ang;
        p = actor->wall_hit;
        actor->work_cnt_a = p->fx.slam.hit_part_idx;
        if (p->fx.slam.hit_part_idx == 3 || p->fx.slam.hit_part_idx == 6) {
            actor->hit_zone = 3;
            return;
        }
        actor->timer_a = p->fx.slam.knock_yaw;
        p = actor->parts;
        actor->state.bytes.step = 1;
        actor->anim.word = (actor->gait_anim_id << 24) + 0xF00;
        p->flags &= ~0x40;
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xC : 0xD, actor);
            actor->voice_cooldown = 0x96;
        }
        actor->vel_x = 0x12C;
        actor->work_cnt_b = 0x32;
        actor->vel_y = 0;
        actor->vel_z = 0;
        actor->timer_b = 0;
        ang = actor_atan2_xz(actor->transform.pos.x.h.lo, actor->transform.pos.z.h.lo, (s16)g_game_state.s18000.player_pos_x, (s16)g_game_state.s18000.player_pos_z);
        p = &actor->parts[actor->work_cnt_a];
        esp_spawn_basic(((actor_rand_u8() & 0xFF) * 8) + 0x1770, (s16)ang, &p->world_mtx, 0);
    }
    case ZOMBIE_WALL_SLAM_SLIDE:
        sp30.vx = 0;
        sp30.vy = actor->timer_a;
        sp30.vz = 0;
        gte_rot_matrix_yxz(&sp30, &sp10);
        gte_apply_matrix_sv_asm(&sp10, &actor->vel_x, &sp30);
        skelanim_step_euler_keyframe(actor, actor->skel_data, actor->anim_data, 0x100);
        actor->transform.pos.x.w += sp30.vx;
        actor->transform.pos.z.w += sp30.vz;
        actor->vel_x -= actor->timer_b;
        actor->timer_b += actor->work_cnt_b;
        if (actor->vel_x < 0) {
            actor->state.bytes.step = 6;
        }
        break;
    case ZOMBIE_WALL_SLAM_HOLD_INIT:
        p = actor->parts;
        actor->state.bytes.step = 3;
        actor->work_cnt_b = (actor_rand_u8() & 0x3F) + 0x1E;
        actor->timer_b = p->local_mtx.parts.ty.uh.lo;
        actor->timer_a = 0x1000;
    case ZOMBIE_WALL_SLAM_HOLD_WAIT:
        actor->work_cnt_b -= 1;
        if (actor->work_cnt_b == -1) {
            actor->state.bytes.step = 4;
        }
        skelanim_step_euler_keyframe(actor, actor->skel_data, actor->anim_data, 0x100);
        p = actor->parts;
        sp10 = p->local_mtx.mtx;
        skelanim_lerp_rot_matrix(&k_gte_identity_mtx, &sp10, &p->local_mtx.mtx, actor->timer_a);
        p->local_mtx.parts.ty.w = actor->timer_b;
        if (actor->timer_a >= 0x401) {
            actor->timer_a -= 0x200;
        }
        break;
    case ZOMBIE_WALL_SLAM_RISE_INIT:
        actor->state.bytes.step = 5;
        actor->work_cnt_b = 0x14;
    case ZOMBIE_WALL_SLAM_RISE_STEP:
        actor->work_cnt_b -= 1;
        if (actor->work_cnt_b == -1) {
            actor->state.bytes.step = 6;
        }
        skelanim_step_euler_keyframe(actor, actor->skel_data, actor->anim_data, 0x100);
        p = actor->parts;
        sp10 = p->local_mtx.mtx;
        skelanim_lerp_rot_matrix(&k_gte_identity_mtx, &sp10, &p->local_mtx.mtx, actor->timer_a);
        p->local_mtx.parts.ty.w = actor->timer_b;
        actor->timer_a += 0x99;
        break;
    case ZOMBIE_WALL_SLAM_FINISH:
        p = actor->parts;
        p->flags &= ~0x40;
        actor->state.word = 0x01010000;
        if (actor_rand_u8() & 1) {
            actor->state.word = 0x01020000;
        }
        break;
    }
}

void zombie_damage_headshot(ZombieDamageActor *actor, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_extract_anim_root_delta();
    extern s32 actor_set_defeated_flag();
    extern s32 esp_spawn_basic();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern ZombieHeadshotGameState g_game_state;

    s16 sp10[2] = { -450, 250 };
    SVECTOR sp18;
    ZombieBonePart *q;

    switch (actor->state.bytes.step) {
    case ZOMBIE_HEADSHOT_INIT:
        actor->anim.word = 0x01000F00;
        actor_extract_anim_root_delta(actor, arg1, arg2, 0);
        actor->anim.bytes.frame = actor_rand_u8() & 7;
        actor_extract_anim_root_delta(actor, arg1, arg2, 0);
        actor->state.bytes.step = 1;
        actor->stun_flags |= 0x80;
        if (actor->state.bytes.sub != 0xC) {
            if ((actor->work_cnt_b = actor_rand_u8() & 1) != 0) {
                {
                    ZombieBonePart *p = actor->parts;
                    u32 flg = p[3].flags;
                    u16 rot;
                    q = &p[3];
                    if (g_game_state.s20000.gore_flags & 8) {
                        flg |= 0x4A;
                    }
                    p[3].flags = flg;
                    rot = actor->rot_y;
                    q->fx.fly.grav = 0;
                    q->fx.fly.roll = 0;
                    q->fx.fly.pitch = -0xA;
                    q->fx.fly.speed = 0;
                    q->fx.fly.timer = 0;
                    q->tint_rgb = 0x10104F;
                    q->fx.fly.yaw = rot + 0x800;
                    esp_kill_by_bank_id(5, 3, &p[3].world_mtx);
                }
                actor->parts[4].flags = 0;
                sndmgr_queue_actor_sfx(2, actor);
                if (actor_rand_u8() & 1) {
                    {
                        ZombieBonePart *p = actor->parts;
                        u32 flg = p[5].flags;
                        u16 rot;
                        q = &p[5];
                        if (g_game_state.s20000.gore_flags & 8) {
                            flg |= 0x4A;
                        }
                        p[5].flags = flg;
                        rot = actor->rot_y;
                        q->fx.fly.grav = 0;
                        q->fx.fly.roll = 0;
                        q->fx.fly.pitch = -0xA;
                        q->fx.fly.speed = 0;
                        q->fx.fly.timer = 0;
                        q->tint_rgb = 0x10104F;
                        q->fx.fly.yaw = rot + 0x800;
                        esp_spawn_basic(0x1770, 0, &p[5].world_mtx, 0);
                        esp_spawn_basic(0x08001000, (actor_rand_u8() & 0xFF) * 0x10, &p[5].world_mtx, 0);
                        esp_kill_by_bank_id(5, 3, &p[5].world_mtx);
                    }
                    {
                        ZombieBonePart *p = actor->parts;
                        u32 flg = p[6].flags;
                        u16 rot;
                        q = &p[6];
                        if (g_game_state.s20000.gore_flags & 8) {
                            flg |= 0x4A;
                        }
                        p[6].flags = flg;
                        rot = actor->rot_y;
                        q->fx.fly.grav = 0;
                        q->fx.fly.roll = 0;
                        q->fx.fly.pitch = -0xA;
                        q->fx.fly.speed = 0;
                        q->fx.fly.timer = 0;
                        q->tint_rgb = 0x10104F;
                        q->fx.fly.yaw = rot + 0x800;
                        esp_spawn_basic(0x1770, 0, &p[6].world_mtx, 0);
                        esp_kill_by_bank_id(5, 3, &p[6].world_mtx);
                    }
                    actor->parts[7].flags = 0;
                }
            }
            {
                Chunk32 *s = &actor->parts[3].world_mtx;
                sp18.vx = 0;
                sp18.vy = 0;
                sp18.vz = 0;
                esp_spawn_basic(0x1388, 0, s, &sp18);
                sp18.vy = 0x190;
                esp_spawn_basic(0x1770, (actor_rand_u8() & 0xFF) * 4, s, &sp18);
                sp18.vy = 0x320;
                esp_spawn_basic(0xFA0, (actor_rand_u8() & 0xFF) * 0x10, s, &sp18);
                esp_spawn_basic(0x08001000, (actor_rand_u8() & 0xFF) * 0x10, s, 0);
            }
        }
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(0xC, actor);
            actor->voice_cooldown = 0x96;
        }
        actor_set_defeated_flag(actor);
    case ZOMBIE_HEADSHOT_PLAY:
        actor_extract_anim_root_delta(actor, arg1, arg2, 0);
        actor->state.bytes.step += skelanim_step_euler_keyframe(actor, arg1, arg2, 0x100);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case ZOMBIE_HEADSHOT_FINISH:
        if (actor->state.bytes.main == 3) {
            if ((actor_rand_u8() & 3) || actor->work_cnt_b == 0) {
                actor->hp = 0xA;
            } else {
                goto dead;
            }
        }
        if (actor->ground_y != 0 || (g_game_state.s18000.scenario_flags & 0x10000000)) {
        dead:
            actor->state.word = 0x07000000;
            actor->status_bits &= 0xFFFB;
            break;
        }
        actor->col_rad_a = 0xC8;
        actor->col_rad_b = 0xC8;
        actor->col_w = 0xC8;
        actor->col_d = 0xC8;
        actor->col_y_min = -0x15E;
        actor->col_y_max = 0x15E;
        actor->spawn_flags = 0x2001;
        actor->flags = (actor->flags & 0xF3FFFFFF) | 0x04000000;
        if (actor_rand_u8() & 1) {
            actor->state.word = 0x01000000;
        } else {
            actor->state.word = 0x01020000;
        }
        actor->stun_flags &= 0x7F;
        break;
    }
}

void zombie_crawl_damage(ZombieCrawlWork *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic(s32, s32, void *, SVECTOR *);
    extern void sndmgr_queue_actor_sfx(s32, ZombieCrawlWork *);
    extern s32 skelanim_step_euler_keyframe(ZombieCrawlWork *, s32, s32, s32);

    s16 tbl[2] = { -0x1C2, 0xFA };
    SVECTOR sv;

    switch (arg0->state.b.b2) {
    case ZOMBIE_CRAWL_DMG_INIT:
        {
            ZombieCrawlPart *p;
            arg0->anim_word = ((actor_rand_u8() & 7) << 16) + 0x06000300;
            p = arg0->parts;
            arg0->state.b.b2 = 1;
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            esp_spawn_basic(0x1770, 0, &p->world_mtx, &sv);
        }
        if (arg0->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(0xC, arg0);
            arg0->voice_cooldown = 0x96;
        }
        if (arg0->state.b.b1 == 0xA && !(arg0->spawn_flags & 0x80)) {
            zombie_apply_burn_fx(arg0);
            arg0->status_bits |= 0x800;
        }
        if (arg0->state.b.b1 == 0xB) {
            zombie_apply_acid_fx(arg0);
        }
        if (arg0->state.b.b1 == 0xE) {
            zombie_spawn_spark_fx(arg0);
        }
        if (arg0->state.b.b1 == 0x10) {
            if (!(arg0->spawn_flags & 0x80) && arg0->flame_hit_cnt >= 9) {
                zombie_apply_burn_fx(arg0);
                arg0->status_bits |= 0x800;
            }
            arg0->flame_hit_cnt++;
        }
    case ZOMBIE_CRAWL_DMG_PLAY:
        arg0->state.b.b2 += skelanim_step_euler_keyframe(arg0, arg1, arg2, 0x400);
        break;
    case ZOMBIE_CRAWL_DMG_FINISH:
        arg0->spawn_flags = 1;
        arg0->state.w = 0x01000000;
        break;
    }
}

void zombie_down_damage(ZombieDamageActor *actor, s32 arg1, s32 arg2) {
    extern s32 esp_spawn_basic();
    extern s32 gte_mtx_mul_inplace();
    extern s32 gte_rot_matrix_yxz();
    extern s32 gte_mtx_transpose();
    extern s32 gte_mul_matrix_asm();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();

    SVECTOR sp10;
    MATRIX sp18;
    MATRIX sp38;
    s32 pad[4];
    ZombieBonePart *p;

    sp10.vx = 0;
    sp10.vy = 0;
    sp10.vz = 0;
    switch (actor->state.bytes.step) {
    case ZOMBIE_DOWN_DMG_INIT:
        actor->state.bytes.step = 1;
        actor->timer_a = 0;
        actor->timer_b = 1;
        actor->work_cnt_a = 0;
        if (actor->dmg_flags & 0x20) {
            actor->timer_b = -1;
        }
        {
            ZombieBonePart *q = actor->parts;
            sp10.vy = 0x12C;
            esp_spawn_basic(0x17D0, actor->rot_y, &q[8].world_mtx, &sp10);
        }
        actor->anim.bytes.blend = 0xF;
        if ((actor->prev_state & 0xFF000000) == 0x01000000) {
            actor->saved_state = actor->prev_state;
        }
        if (actor->hp < 0) {
            ZombieBonePart *p = actor->parts;
            actor->hp = 0;
            actor->work_cnt_a = 1;
            esp_spawn_basic(0x31F40, (actor_rand_u8() & 0xFF) * 0x10, &p[8].world_mtx, &sp10);
            actor->anim.bytes.blend = 0xF;
        }
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(0xC, actor);
            actor->voice_cooldown = 0x96;
        }
        if (actor->state.bytes.sub == 0xA && !(actor->spawn_flags & 0x80) && actor->hit_zone < 3) {
            zombie_apply_burn_fx(actor);
            actor->status_bits |= 0x800;
        }
        actor->work_cnt_b = 0x18;
        if (actor->state.bytes.sub == 0x10) {
            if (!(actor->spawn_flags & 0x80) && actor->flame_hit_cnt >= 9) {
                zombie_apply_burn_fx(actor);
                actor->status_bits |= 0x800;
            }
            actor->work_cnt_b = 2;
            actor->flame_hit_cnt += 1;
        }
        if (actor->state.bytes.sub == 0xF || actor->state.bytes.sub == 0x12) {
            actor->work_cnt_b = 2;
        }
        if (actor->state.bytes.sub == 0xB && actor->hit_zone < 3) {
            zombie_apply_acid_fx(actor);
        }
        if (actor->state.bytes.sub == 0xE) {
            zombie_spawn_spark_fx(actor);
        }
    case ZOMBIE_DOWN_DMG_BEND:
        if (skelanim_step_euler_keyframe(actor, arg1, arg2, 0x100) != 0) {
            goto done;
        }
        p = actor->parts;
        sp10.vz = -(actor->timer_a * actor->work_cnt_b * 8) * actor->timer_b;
        gte_rot_matrix_yxz(&sp10, &sp18);
        gte_mul_matrix_asm(&p->local_mtx.mtx, &sp18);
        p++;
        gte_mtx_transpose(&sp18, &sp38);
        gte_mtx_mul_inplace(&sp38, &p->local_mtx.mtx);
        if (actor->timer_a++ >= 3) {
            actor->state.bytes.step = 2;
            actor->timer_a = 0x10;
        }
        break;
    case ZOMBIE_DOWN_DMG_RECOVER:
        if (skelanim_step_euler_keyframe(actor, arg1, arg2, 0x100) != 0) {
            goto done;
        }
        p = actor->parts;
        sp10.vz = -(actor->timer_a * actor->work_cnt_b) * actor->timer_b;
        gte_rot_matrix_yxz(&sp10, &sp18);
        gte_mul_matrix_asm(&p->local_mtx.mtx, &sp18);
        p++;
        gte_mtx_transpose(&sp18, &sp38);
        gte_mtx_mul_inplace(&sp38, &p->local_mtx.mtx);
        if (--actor->timer_a == -1) {
            actor->state.bytes.step = 3;
        }
        break;
    case ZOMBIE_DOWN_DMG_FINISH:
        if (skelanim_step_euler_keyframe(actor, arg1, arg2, 0x100) == 0) {
            break;
        }
    done:
        actor->state.uword = actor->saved_state;
        actor->col_rad_a = 0x1F4;
        actor->col_rad_b = 0x1F4;
        actor->col_w = 0x1F4;
        actor->col_d = 0x1F4;
        actor->col_y_min = -0x5DC;
        actor->col_y_max = 0x5DC;
        actor->status_bits &= 0xFFED;
        actor->flags |= 0x0C000000;
        actor->spawn_flags &= 0xDFFF;
        actor->state.bytes.step += 1;
        break;
    }
}

void zombie_damage_spin_hit(ZombieDamageActor *actor, s32 arg1, s32 arg2) {
    extern s32 actor_apply_local_vel_xz();
    extern s32 actor_atan2_xz();
    extern s32 esp_spawn_basic();
    extern s32 sndmgr_queue_actor_sfx();
    extern s32 skelanim_step_euler_keyframe();
    extern ZombieSpinGameState g_game_state;

    ZombieSpinSVec sp10;
    Chunk8 sp18 = k_zombie_spin_hit_anim_tbl;

    switch (actor->state.bytes.step) {
    case ZOMBIE_SPIN_HIT_INIT: {
        u8 v = sp18.b[actor_rand_u8() & 7];
        actor->state.bytes.step = 1;
        actor->anim.word = (v << 24) + 0x700;
        actor->timer_a = actor_atan2_xz(actor->transform.pos.x.h.lo, actor->transform.pos.z.h.lo, g_game_state.player_pos_x.h.lo, g_game_state.player_pos_z.h.lo);
        if ((u8)(actor->hit_zone % 3U) != 0) {
            ZombieBonePart *p = actor->parts;
            u32 r;
            sp10.vx = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            sp10.vy = 0x138 - ((actor_rand_u8() & 0xFF) * 4);
            sp10.vz = 0x100 - ((actor_rand_u8() & 0xFF) * 2);
            r = actor_rand_u8();
            esp_spawn_basic(((r & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x1B58), actor->timer_a, &p[0].world_mtx, &sp10);
        } else {
            ZombieBonePart *p = actor->parts;
            u32 r;
            sp10.vx = 0x7F - (actor_rand_u8() & 0xFF);
            sp10.vy = 0x39F - (actor_rand_u8() & 0xFF);
            sp10.vz = 0x7F - (actor_rand_u8() & 0xFF);
            r = actor_rand_u8();
            esp_spawn_basic(((r & 1) << 16) | (((actor_rand_u8() & 0xFF) * 8) + 0x17D0), actor->timer_a, &p[1].world_mtx, &sp10);
        }
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(0xC, actor);
            actor->voice_cooldown = 0x96;
        }
        actor->timer_a = actor_atan2_xz(actor->transform.pos.x.h.lo, actor->transform.pos.z.h.lo, g_game_state.player_pos_x.h.lo, g_game_state.player_pos_z.h.lo);
        actor->vel_x = (actor_rand_u8() & 0x3F) + 0x14;
        actor->vel_z = 0x40 - (actor_rand_u8() & 0x7F);
        actor_apply_local_vel_xz(actor, (actor->timer_a - actor->rot_y) + 0x800);
        {
            s32 r = (actor_rand_u8() & 0x7F) - 0x40;
            actor->rot_y -= r;
        }
        actor_turn_toward_xz(actor, g_game_state.player_pos_x.w, g_game_state.player_pos_z.w, 0x10);
    }
    case ZOMBIE_SPIN_HIT_PLAY:
        actor->state.bytes.step += skelanim_step_euler_keyframe(actor, arg1, arg2, 0x200);
        break;
    case ZOMBIE_SPIN_HIT_FINISH: {
        s32 flag;
        actor->state.word = 0x01010000;
        if (actor_rand_u8() & 1) {
            actor->state.word = 0x01020000;
        }
        flag = (actor_calc_turn_step_xz(actor, g_game_state.player_pos_x.w, g_game_state.player_pos_z.w, 0x200) == 0 &&
                actor->dist_to_player < 0x1388U &&
                !(g_game_state.grapple_state & 0x80) &&
                (actor_rand_u8() & 7) == 0);
        if (flag) {
            actor->state.word = 0x010B0000;
        }
        break;
    }
    }
}

void zombie_die_dispatch(ZombieDieDispWork *arg0, s32 arg1, s32 arg2) {
    extern void esp_spawn_basic(u32, s32, void *, void *);
    extern void sndmgr_queue_actor_sfx(s32, ZombieDieDispWork *);
    extern ZombieDieDispGameState g_game_state;

    if (!(arg0->status_bits & 0x4000)) {
        g_game_state.kill_count++;
        arg0->status_bits |= 0x4000;
    }
    arg0->status_bits &= ~0x200;
    if (g_game_state.player_main_state == 5 && g_game_state.player_attacker == arg0) {
        g_game_state.grapple_state &= ~0x80;
        g_game_state.player_grapple_flags &= ~0x12;
        arg0->flags &= ~0x1004;
        g_player_state_word = 0x01000000;
        g_game_state.player_flags &= ~0x1004;
    }
    if (arg0->state.b.b2 == 0) {
        arg0->parts[3].flags |= 0x8000;
        arg0->parts[4].flags |= 0x8000;
        arg0->parts[6].flags |= 0x8000;
        arg0->parts[7].flags |= 0x8000;
        arg0->parts[8].flags |= 0x8000;
    }
    if (arg0->spawn_flags & 1) {
        k_zombie_die_posture_tbl[arg0->state.b.b1 - 1](arg0, arg1, arg2);
        return;
    }
    if (arg0->status_bits & 0x10) {
        zombie_down_die(arg0, arg1, arg2);
        return;
    }
    if (arg0->status_bits & 2) {
        esp_spawn_basic(0x1F40, 0, &arg0->parts[0].world_mtx, NULL);
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? 0xD : 0xB, arg0);
        if (arg0->state.b.b1 == 0xA && !(arg0->spawn_flags & 0x80)) {
            zombie_apply_burn_fx(arg0);
        }
        if (arg0->state.b.b1 == 0xB) {
            zombie_apply_acid_fx(arg0);
        }
        if ((arg0->state.b.b1 == 9 || arg0->state.b.b1 == 0x11) && !(arg0->spawn_flags & 0x80)) {
            zombie_apply_char_fx(arg0);
        }
        if (arg0->state.b.b1 == 0xE) {
            zombie_spawn_spark_fx(arg0);
        }
        arg0->state.w = 0x07090000;
        return;
    }
    k_zombie_die_weapon_tbl[arg0->state.b.b1 - 1][arg0->hit_zone](arg0, arg1, arg2);
}
