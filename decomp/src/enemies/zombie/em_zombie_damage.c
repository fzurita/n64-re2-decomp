/* enemies/zombie/em_zombie_damage.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

/* Packed zombie routine state words */
#define ZOMBIE_RTN_MAIN_MASK            0xFF000000
#define ZOMBIE_RTN_WALK_RESUME          0x01010100
#define ZOMBIE_RTN_LUNGE_GRAB           0x01030000
#define ZOMBIE_RTN_CHARGE               0x010B0000
#define ZOMBIE_RTN_TURN_CHASE           0x010C0000
#define ZOMBIE_RTN_CORPSE               0x07000000
#define ZOMBIE_RTN_CORPSE_INSTANT       0x07090000

/* Packed animation command words, blend flags, and step speeds */
#define ZOMBIE_ANIM_ID_SHIFT            24
#define ZOMBIE_ANIM_BLEND_15            15
#define ZOMBIE_ANIM_FLAGS_BLEND_3       0x0300
#define ZOMBIE_ANIM_FLAGS_BLEND_7       0x0700
#define ZOMBIE_ANIM_FLAGS_BLEND_15      0x0F00
#define ZOMBIE_ANIM_HEADSHOT_FALL       0x01000F00
#define ZOMBIE_ANIM_CRAWL_IDLE          0x05000F00
#define ZOMBIE_ANIM_CRAWL_HIT           0x06000300
#define ZOMBIE_SKEL_STEP_SLOW           0x0100
#define ZOMBIE_SKEL_STEP_NORMAL         0x0200
#define ZOMBIE_SKEL_STEP_ONCE           0x0400

/* Actor, spawn, status, damage, and body-part flags */
#define ZOMBIE_SPAWN_FLAG_NO_STAGGER    0x0040
#define ZOMBIE_SPAWN_FLAG_BURNING       0x0080
#define ZOMBIE_SPAWN_CRAWLER            0x2001
#define ZOMBIE_SPAWN_CLEAR_CRAWL_BIT    0xDFFF
#define ZOMBIE_STATUS_DOWN              0x0010
#define ZOMBIE_STATUS_NO_LEFT_ARM       0x0020
#define ZOMBIE_STATUS_NO_RIGHT_ARM      0x0040
#define ZOMBIE_STATUS_GRAB_LOCK         0x0200
#define ZOMBIE_STATUS_ON_FIRE           0x0800
#define ZOMBIE_STATUS_ACID_MELT         0x1000
#define ZOMBIE_STATUS_ACID_AND_BURN     0x1800
#define ZOMBIE_STATUS_KILL_COUNTED      0x4000
#define ZOMBIE_STATUS_CLEAR_LEFT_ARM    0xFFDF
#define ZOMBIE_STATUS_CLEAR_STAND_BIT   0xFFFB
#define ZOMBIE_STATUS_CLEAR_DOWN_BITS   0xFFED
#define ZOMBIE_DMG_FLAG_FROM_BACK       0x0020
#define ZOMBIE_PL_GRAPPLE_CLEAR_BITS    0x12
#define ZOMBIE_FLAG_GRAPPLE_COLLIDE     0x1004
#define ZOMBIE_FLAG_CRAWL_COLLIDE       0x04000000
#define ZOMBIE_FLAG_STAND_COLLIDE       0x0C000000
#define ZOMBIE_FLAG_COLLIDE_LAYER_CLEAR 0xF3FFFFFF
#define ZOMBIE_SCENARIO_NO_CRAWL        0x10000000
#define ZOMBIE_PART_FLAG_DISSOLVE       0x0010
#define ZOMBIE_PART_FLAG_WALL_SLAM      0x0040
#define ZOMBIE_PART_FLAG_GORE_DETACH    0x004A
#define ZOMBIE_PART_FLAG_BISECT_FX      0x0080
#define ZOMBIE_PART_FLAG_NO_HITBOX      0x8000
#define ZOMBIE_PART_FLAG_DETACHED_LOWER 0x9000

/* SFX IDs and RGB tint colors */
#define ZOMBIE_SFX_GROAN_A              0x0B
#define ZOMBIE_SFX_GROAN_B              0x0C
#define ZOMBIE_SFX_GROAN_C              0x0D
#define ZOMBIE_TINT_BLOOD_CHUNK         0x10104F
#define ZOMBIE_TINT_ACID_DARK           0x304040
#define ZOMBIE_TINT_ACID_MID            0x405050
#define ZOMBIE_TINT_ACID_LIGHT          0x506060
#define ZOMBIE_TINT_CHAR_DARK           0x404040
#define ZOMBIE_TINT_CHAR_MID            0x484848
#define ZOMBIE_TINT_CHAR_LIGHT          0x505050
#define ZOMBIE_TINT_CHAR_LIMB           0x707070

/* ESP particle / gore / fire / acid / spark IDs */
#define ZOMBIE_ESP_BISECT_GIB_BASE      0x07D0
#define ZOMBIE_ESP_BLOOD_CHUNK_BASE     0x0C00
#define ZOMBIE_ESP_SPARK_SMALL          0x0C18
#define ZOMBIE_ESP_HEAD_GORE_B          0x0FA0
#define ZOMBIE_ESP_SPARK_MED            0x1000
#define ZOMBIE_ESP_HEAD_GORE_A          0x1388
#define ZOMBIE_ESP_BLOOD_STREAM         0x13E8
#define ZOMBIE_ESP_BLOOD_BURST          0x1770
#define ZOMBIE_ESP_BLOOD_HIT            0x17D0
#define ZOMBIE_ESP_SPIN_BLOOD           0x1B58
#define ZOMBIE_ESP_BLOOD_SPRAY          0x1F40
#define ZOMBIE_ESP_BISECT_SPLASH        0x31000
#define ZOMBIE_ESP_DOWN_FATAL_BLOOD     0x31F40
#define ZOMBIE_ESP_SPARK_FLASH          0x040C1000
#define ZOMBIE_ESP_ACID_SMOKE_S         0x040F07D0
#define ZOMBIE_ESP_ACID_SMOKE_L         0x040F0BB8
#define ZOMBIE_ESP_ACID_LIMB            0x040F0FA0
#define ZOMBIE_ESP_ACID_TORSO           0x040F1770
#define ZOMBIE_ESP_FIRE_HEAD            0x05031388
#define ZOMBIE_ESP_FIRE_LIMB            0x050313E8
#define ZOMBIE_ESP_FIRE_TORSO           0x05032710
#define ZOMBIE_ESP_SPARK_BANK           0x06000000
#define ZOMBIE_ESP_GIB_BANK             0x08000000
#define ZOMBIE_ESP_HEAD_GIB             0x08001000
#define ZOMBIE_ESP_BLOOD_CHUNK_BANK     0x09020000

/* Combat, physics, collision, timing, and angle parameters */
#define ZOMBIE_VOICE_COOLDOWN           150
#define ZOMBIE_FLINCH_BEND_STRENGTH     24
#define ZOMBIE_FLINCH_RECOVER_FRAMES    16
#define ZOMBIE_STAGGER_MIN_HP           81
#define ZOMBIE_STAGGER_HP_BASE          16
#define ZOMBIE_STAGGER_HP_RESET_BASE    15
#define ZOMBIE_STAGGER_HP_RESET_MASK    0x10
#define ZOMBIE_TURN_SPEED_SLOW          16
#define ZOMBIE_ESP_RAND_YAW_STEP        16
#define ZOMBIE_BLOOD_OFS_X              100
#define ZOMBIE_BLOOD_OFS_Y              300
#define ZOMBIE_HEAD_BLOOD_OFS_Y         400
#define ZOMBIE_TORSO_BLOOD_OFS_Y        800
#define ZOMBIE_FLINCH_GRAB_DIST_U       1300U
#define ZOMBIE_GRAB_YAW_CONE            0x0120
#define ZOMBIE_KNOCK_TURN_CONE          0x0384
#define ZOMBIE_KNOCK_TURN_DIST_U        3000U
#define ZOMBIE_CHARGE_DIST_U            4000U
#define ZOMBIE_SPIN_CHARGE_DIST_U       5000U
#define ZOMBIE_RESUME_TIMER_BASE        30
#define ZOMBIE_WALK_TIMER_BASE          300
#define ZOMBIE_KNOCK_VEL_BACK           450
#define ZOMBIE_CRAWL_VEL_FWD            250
#define ZOMBIE_BISECT_VEL_BACK          250
#define ZOMBIE_BISECT_VEL_FWD           100
#define ZOMBIE_KNOCK_BLOOD_TICKS        10
#define ZOMBIE_KNOCK_BLOOD_Y_STEP       500
#define ZOMBIE_DISSOLVE_SCALE_RATE      (-0x7FCE)
#define ZOMBIE_PART_LEFT_ARM_BASE       10
#define ZOMBIE_BURN_FX_Y_OFS            200
#define ZOMBIE_BISECT_FX_PARAM_A        0x40
#define ZOMBIE_BISECT_FX_PARAM_B        0x101030
#define ZOMBIE_BISECT_PELVIS_Y_OFS      200
#define ZOMBIE_BISECT_BOUNCE_Y_OFS      300
#define ZOMBIE_BISECT_TILT_A_END        10
#define ZOMBIE_BISECT_TILT_B_START      11
#define ZOMBIE_BISECT_TILT_B_END        30
#define ZOMBIE_BISECT_TILT_C_START      31
#define ZOMBIE_BISECT_TILT_C_END        50
#define ZOMBIE_BISECT_DETACH_FRAME      20
#define ZOMBIE_BISECT_FAST_DROP_FRAME   35
#define ZOMBIE_BISECT_FALL_INIT_VEL     10
#define ZOMBIE_BISECT_GRAV_ACCEL        50
#define ZOMBIE_BISECT_TILT_X_STEP       16
#define ZOMBIE_BISECT_TILT_Z_STEP       24
#define ZOMBIE_CRAWL_HP_SURVIVE         10
#define ZOMBIE_CRAWL_COL_RAD            200
#define ZOMBIE_CRAWL_COL_HALF_H         350
#define ZOMBIE_STAND_COL_RAD            500
#define ZOMBIE_STAND_COL_HALF_H         1500
#define ZOMBIE_WALL_SLAM_VEL            300
#define ZOMBIE_WALL_SLAM_DECEL          50
#define ZOMBIE_WALL_SLAM_HOLD_BASE      30
#define ZOMBIE_WALL_SLAM_LERP_MIN       0x0401
#define ZOMBIE_WALL_SLAM_LERP_STEP      0x0200
#define ZOMBIE_WALL_SLAM_RISE_FRAMES    20
#define ZOMBIE_WALL_SLAM_RISE_LERP      0x0099
#define ZOMBIE_GIB_LAUNCH_PITCH         10
#define ZOMBIE_SPIN_BLOOD_SPREAD_XZ     0x0100
#define ZOMBIE_SPIN_BLOOD_OFS_Y_TORSO   0x0138
#define ZOMBIE_SPIN_BLOOD_OFS_Y_LEG     0x039F
#define ZOMBIE_SPIN_VEL_X_BASE          20
#define ZOMBIE_SPIN_VEL_Z_HALF          0x40

typedef struct {
    s16 vx;
    s16 vy;
    s16 vz;
    s16 pad;
} SVECTOR;
typedef struct {
    s16 m[3][3];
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
        F5_PTR_CELL(u32) partner_flags_ptr;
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
    F5_PTR_CELL(ZombieBurnPart) parts;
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
    F5_PTR_CELL(ZombieSparkPart) parts;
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
    F5_PTR_CELL(ZombieCrawlPart) parts;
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
    F5_PTR_CELL(void) parent_mtx;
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
            s16 vel;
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
    F5_PTR_CELL(ZombieBonePart) parts;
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
    F5_PTR_CELL(ZombieBonePart) wall_hit;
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
    F5_PTR_CELL(ZombieDieDispPart) parts;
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
    F5_PTR_CELL(ZombieDieDispWork) player_attacker;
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
typedef void (*k_zombie_die_weapon_tbl_PcFn)(ZombieDieDispWork *, s32, s32);
extern F5_FPTR_CELL(k_zombie_die_weapon_tbl_PcFn) k_zombie_die_weapon_tbl[][9];
typedef void (*k_zombie_die_posture_tbl_PcFn)(ZombieDieDispWork *, s32, s32);
extern F5_FPTR_CELL(k_zombie_die_posture_tbl_PcFn) k_zombie_die_posture_tbl[];

extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s16);
extern u32 actor_rand_u8(void);
extern void gte_comp_matrix_asm(void *, void *, MATRIX *);
extern void zombie_die_blast(void *, s32, s32);
extern void zombie_die_back_fall(void *, s32, s32);
extern void gte_apply_matrix_sv_asm(void *, void *, void *);
extern void skelanim_lerp_rot_matrix(void *, void *, void *, s32);
extern s32 esp_kill_by_bank_id(u8, u8, void *);
extern void zombie_down_die(ZombieDieDispWork *, s32, s32);
void zombie_damage_knockback(ZombieDamageActor *actor, s32 skel_data, s32 anim_data);
void zombie_apply_burn_fx(ZombieBurnWork *actor);
void zombie_apply_acid_fx(ZombieDamageActor *actor);
void zombie_spawn_spark_fx(ZombieSparkWork *actor);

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

extern u8 g_game_state[];
extern void actor_apply_local_vel_xz(void *, s32);
extern s32 actor_atan2_xz(s32, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern void actor_set_defeated_flag(void *);
extern s32 esp_spawn_basic(u32, s32, void *, void *);
extern MATRIX *gte_mtx_mul_inplace(MATRIX *, void *);
extern void gte_mtx_transpose(MATRIX *, MATRIX *);
extern void gte_mul_matrix_asm(void *, MATRIX *);
extern void gte_rot_matrix_yxz(void *, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void sndmgr_queue_actor_sfx(s32, void *);

void zombie_damage_flinch(ZombieDamageActor *actor, s32 skel_data, s32 anim_data) {
    SVECTOR rot_vec;
    MATRIX rot_mtx;
    s32 pad[4];
    u32 dist = actor->dist_to_player;
    ZombieBonePart *p;

    if (actor->knockback_flag == 1) {
        zombie_damage_knockback(actor, skel_data, anim_data);
        return;
    }
    switch (actor->state.bytes.step) {
    case ZOMBIE_FLINCH_INIT: {
        u8 saved;
        s32 off;
        u8 v;
        if (actor->gait_anim_id != actor->anim.bytes.id) {
            actor->anim.word = (actor->gait_anim_id << ZOMBIE_ANIM_ID_SHIFT) + ZOMBIE_ANIM_FLAGS_BLEND_15;
        }
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(!(actor_rand_u8() & 1) ? ZOMBIE_SFX_GROAN_B : ZOMBIE_SFX_GROAN_A, actor);
            actor->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
        actor->work_cnt_b = ZOMBIE_FLINCH_BEND_STRENGTH;
        if (actor->state.bytes.sub == WPN_FLAMETHROWER) {
            if (!(actor->spawn_flags & ZOMBIE_SPAWN_FLAG_BURNING) && actor->flame_hit_cnt >= 9U) {
                zombie_apply_burn_fx((ZombieBurnWork *)actor);
                actor->status_bits |= ZOMBIE_STATUS_ON_FIRE;
            }
            actor->work_cnt_b = 2;
            actor->flame_hit_cnt += 1;
        }
        saved = actor->anim.bytes.frame;
        actor->anim.bytes.frame = 0;
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->skel_data), F5_PTR(void, actor->anim_data), 0);
        off = 0;
        actor->anim.bytes.frame = saved;
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->skel_data), F5_PTR(void, actor->anim_data), 0);
        actor->state.bytes.step = 1;
        actor->timer_b = 1;
        actor->timer_a = 0;
        v = actor->stagger_hp - k_zombie_flinch_stagger_tbl[actor->state.bytes.sub - 1];
        actor->stagger_hp = v;
        if (!(actor->spawn_flags & ZOMBIE_SPAWN_FLAG_NO_STAGGER) && (s8)v <= 0 && actor->hp >= ZOMBIE_STAGGER_MIN_HP) {
            actor->stagger_hp = (actor_rand_u8() & BIT_MASK_4) + ZOMBIE_STAGGER_HP_BASE;
        }
        if (actor->dmg_flags & ZOMBIE_DMG_FLAG_FROM_BACK) {
            actor->timer_b = -1;
            off = ANGLE_180;
        }
        if (actor->state.bytes.sub != WPN_FLAMETHROWER) {
            if ((u8)(actor->hit_zone % 3U) != 0) {
                p = &F5_PTR_GET(actor->parts, ZombieBonePart)[8];
                rot_vec.vx = p->local_mtx.parts.tx.uh.lo - (actor->timer_b * ZOMBIE_BLOOD_OFS_X);
                rot_vec.vy = p->local_mtx.parts.ty.uh.lo + ZOMBIE_BLOOD_OFS_Y;
                rot_vec.vz = p->local_mtx.parts.tz.uh.lo;
                p = F5_PTR_GET(actor->parts, ZombieBonePart);
                esp_spawn_basic(ZOMBIE_ESP_BLOOD_HIT, (s16)((u16)actor->rot_y - off), &p->world_mtx, &rot_vec);
            } else {
                ZombieBonePart *p2 = F5_PTR_GET(actor->parts, ZombieBonePart);
                rot_vec.vx = 0;
                rot_vec.vy = ZOMBIE_TORSO_BLOOD_OFS_Y;
                rot_vec.vz = 0;
                esp_spawn_basic(ZOMBIE_ESP_BLOOD_HIT, (s16)((u16)actor->rot_y - off), &p2[1].world_mtx, &rot_vec);
            }
        }
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, ZOMBIE_TURN_SPEED_SLOW);
        if (actor->state.bytes.sub == WPN_SPARK_SHOT) {
            zombie_spawn_spark_fx((ZombieSparkWork *)actor);
        }
    }
    case ZOMBIE_FLINCH_BEND:
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, ZOMBIE_TURN_SPEED_SLOW);
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->skel_data), F5_PTR(void, actor->anim_data), 0);
        actor->vel_x >>= 1;
        actor->vel_z >>= 1;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->skel_data), F5_PTR(void, actor->anim_data), ZOMBIE_SKEL_STEP_SLOW);
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        rot_vec.vx = 0;
        rot_vec.vy = 0;
        rot_vec.vz = -(actor->timer_a * actor->work_cnt_b * 8) * actor->timer_b;
        gte_rot_matrix_yxz(&rot_vec, &rot_mtx);
        gte_mul_matrix_asm(&p->local_mtx.mtx, &rot_mtx);
        rot_vec.vx = 0;
        rot_vec.vy = 0;
        {
            s32 k = actor->timer_b * 8;
            rot_vec.vz = (actor->timer_a * actor->work_cnt_b) * k;
        }
        p++;
        gte_rot_matrix_yxz(&rot_vec, &rot_mtx);
        gte_mtx_mul_inplace(&rot_mtx, &p->local_mtx.mtx);
        if (actor->timer_a++ >= 3) {
            actor->state.bytes.step = 2;
            actor->timer_a = ZOMBIE_FLINCH_RECOVER_FRAMES;
            if (actor->state.bytes.sub == WPN_SPARK_SHOT) {
                zombie_spawn_spark_fx((ZombieSparkWork *)actor);
            }
        }
        break;
    case ZOMBIE_FLINCH_RECOVER:
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, ZOMBIE_TURN_SPEED_SLOW);
        actor_extract_anim_root_delta(actor, F5_PTR(void, actor->skel_data), F5_PTR(void, actor->anim_data), 0);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->skel_data), F5_PTR(void, actor->anim_data), ZOMBIE_SKEL_STEP_SLOW);
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        rot_vec.vx = 0;
        rot_vec.vy = 0;
        rot_vec.vz = -(actor->timer_a * actor->work_cnt_b) * actor->timer_b;
        gte_rot_matrix_yxz(&rot_vec, &rot_mtx);
        gte_mul_matrix_asm(&p->local_mtx.mtx, &rot_mtx);
        rot_vec.vx = 0;
        rot_vec.vy = 0;
        rot_vec.vz = actor->timer_a * actor->work_cnt_b * actor->timer_b;
        p++;
        gte_rot_matrix_yxz(&rot_vec, &rot_mtx);
        gte_mtx_mul_inplace(&rot_mtx, &p->local_mtx.mtx);
        actor->timer_a -= 1;
        if (actor->timer_a == -1) {
            actor->state.bytes.step = 3;
        }
        if (dist < ZOMBIE_FLINCH_GRAB_DIST_U && !(((ZombieFlinchGameState *)g_game_state)->s18000.grapple_state & S8_SIGN_BIT) && actor->floor_id == ((ZombieFlinchGameState *)g_game_state)->s18000.player_floor_id && !(*F5_PTR_GET(((ZombieFlinchGameState *)g_game_state)->s18000.partner_flags_ptr, u32) & 1)) {
            if (!(actor->status_bits & ZOMBIE_STATUS_NO_LEFT_ARM) && actor_is_outside_yaw_cone(&actor->transform.pos.x, &g_player_pos, (s16)((u16)actor->rot_y + ANGLE_22_5), ZOMBIE_GRAB_YAW_CONE) == 0) {
                actor->state.word = ZOMBIE_RTN_LUNGE_GRAB;
            }
            if (!(actor->status_bits & ZOMBIE_STATUS_NO_RIGHT_ARM) && actor_is_outside_yaw_cone(&actor->transform.pos.x, &g_player_pos, (s16)((u16)actor->rot_y - ANGLE_22_5), ZOMBIE_GRAB_YAW_CONE) == 0) {
                actor->state.word = ZOMBIE_RTN_LUNGE_GRAB;
            }
        }
        break;
    case ZOMBIE_FLINCH_FINISH: {
        s32 flag1, flag2;
        if (actor->state.bytes.sub == WPN_SPARK_SHOT) {
            zombie_spawn_spark_fx((ZombieSparkWork *)actor);
        }
        flag1 = 0;
        if (actor_calc_turn_step_xz(actor, ((ZombieFlinchGameState *)g_game_state)->s18000.player_pos_x, ((ZombieFlinchGameState *)g_game_state)->s18000.player_pos_z, ANGLE_45) == 0 && actor->dist_to_player < ZOMBIE_CHARGE_DIST_U && !(((ZombieFlinchGameState *)g_game_state)->s18000.grapple_state & S8_SIGN_BIT)) {
            u32 r = actor_rand_u8() & BIT_MASK_4;
            flag1 = (r == 0);
        }
        if (flag1 != 0) {
            actor->state.word = ZOMBIE_RTN_CHARGE;
            return;
        }
        flag2 = 0;
        if (actor_calc_turn_step_xz(actor, ((ZombieFlinchGameState *)g_game_state)->s18000.player_pos_x, ((ZombieFlinchGameState *)g_game_state)->s18000.player_pos_z, ANGLE_90) != 0) {
            flag2 = actor_rand_u8() & 1;
        }
        if (flag2 != 0) {
            actor->state.word = ZOMBIE_RTN_TURN_CHASE;
            return;
        }
        if (actor_rand_u8() & 1) {
            actor->state.word = RE2_RTN_MOVE_2;
            return;
        }
        actor->state.word = RE2_RTN_MOVE_1;
        if (actor->gait_anim_id == actor->anim.bytes.id) {
            actor->state.word = ZOMBIE_RTN_WALK_RESUME;
            actor->work_cnt_b = (actor_rand_u8() & BIT_MASK_4) * 2;
            actor->timer_a = ZOMBIE_RESUME_TIMER_BASE;
            actor->work_cnt_a = (actor_rand_u8() & BIT_MASK_5) + ZOMBIE_RESUME_TIMER_BASE;
            actor->timer_b = (actor_rand_u8() & BYTE_MASK) + ZOMBIE_WALK_TIMER_BASE;
            break;
        }
        return;
    }
    }
    if (actor->gait_anim_id == actor->anim.bytes.id) {
        actor_apply_local_vel_xz(actor, 0);
    }
}

void zombie_damage_knockback(ZombieDamageActor *actor, s32 skel_data, s32 anim_data) {
    s16 knock_vel_tbl[2] = { -ZOMBIE_KNOCK_VEL_BACK, 0 };
    SVECTOR fx_ofs;
    ZombieBonePart *p;

    switch (actor->state.bytes.step) {
    case ZOMBIE_KNOCKBACK_INIT: {
        u32 flg;
        s32 off;
        actor->timer_b = ZOMBIE_KNOCK_BLOOD_TICKS;
        actor->state.bytes.step = 1;
        flg = actor->dmg_flags & ZOMBIE_DMG_FLAG_FROM_BACK;
        {
            s32 d = (flg != 0);
            actor->anim.word = ((4 - d) << ZOMBIE_ANIM_ID_SHIFT) + ZOMBIE_ANIM_FLAGS_BLEND_3;
        }
        actor->vel_x = knock_vel_tbl[(actor->dmg_flags >> 5) & 1];
        actor->vel_z = 0;
        actor_apply_local_vel_xz(actor, 0);
        actor_turn_toward_xz(actor, actor->target_x, actor->target_z, ZOMBIE_TURN_SPEED_SLOW);
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZOMBIE_SFX_GROAN_B : ZOMBIE_SFX_GROAN_C, actor);
            actor->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
        off = 0;
        actor->work_cnt_a = 1;
        if (actor->dmg_flags & ZOMBIE_DMG_FLAG_FROM_BACK) {
            off = ANGLE_180;
            actor->work_cnt_a = -1;
        }
        if ((u8)(actor->hit_zone % 3U) != 0) {
            p = &F5_PTR_GET(actor->parts, ZombieBonePart)[8];
            fx_ofs.vx = p->local_mtx.parts.tx.uh.lo - actor->work_cnt_a * ZOMBIE_BLOOD_OFS_X;
            fx_ofs.vy = p->local_mtx.parts.ty.uh.lo + ZOMBIE_BLOOD_OFS_Y;
            fx_ofs.vz = p->local_mtx.parts.tz.uh.lo;
            p = F5_PTR_GET(actor->parts, ZombieBonePart);
            esp_spawn_basic(ZOMBIE_ESP_BLOOD_HIT, (s16)((u16)actor->rot_y - off), &p->world_mtx, &fx_ofs);
        } else {
            ZombieBonePart *q = F5_PTR_GET(actor->parts, ZombieBonePart);
            fx_ofs.vx = 0;
            fx_ofs.vy = ZOMBIE_TORSO_BLOOD_OFS_Y;
            fx_ofs.vz = 0;
            esp_spawn_basic(ZOMBIE_ESP_BLOOD_HIT, (s16)((u16)actor->rot_y - off), &q[1].world_mtx, &fx_ofs);
            actor->work_cnt_a = 0;
        }
        if (actor->state.bytes.sub == WPN_GRENADE_FLAME && !(actor->spawn_flags & ZOMBIE_SPAWN_FLAG_BURNING)) {
            zombie_apply_burn_fx((ZombieBurnWork *)actor);
            actor->status_bits |= ZOMBIE_STATUS_ON_FIRE;
        }
        if (actor->state.bytes.sub == WPN_GRENADE_ACID) {
            if (!(actor->status_bits & ZOMBIE_STATUS_ACID_MELT) && !(actor_rand_u8() & 1)) {
                s32 bit = ((s32)(actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & 1;
                actor->status_bits |= ZOMBIE_STATUS_NO_LEFT_ARM;
                if (bit != 0) {
                    actor->status_bits = (actor->status_bits & ZOMBIE_STATUS_CLEAR_LEFT_ARM) | ZOMBIE_STATUS_NO_RIGHT_ARM;
                }
                p = &F5_PTR_GET(actor->parts, ZombieBonePart)[bit * 3 + ZOMBIE_PART_LEFT_ARM_BASE];
                p->fx.dissolve.off_x = 0;
                p->fx.dissolve.off_y = 0;
                p->fx.dissolve.scale_rate = ZOMBIE_DISSOLVE_SCALE_RATE;
                p->fx.dissolve.rate_a = 5;
                p->fx.dissolve.rate_b = 5;
                p->tint_rgb = ZOMBIE_TINT_ACID_DARK;
                p->flags |= ZOMBIE_PART_FLAG_DISSOLVE;
                esp_spawn_basic(ZOMBIE_ESP_ACID_SMOKE_L, actor->rot_y, &p->world_mtx, 0);
                p++;
                p->fx.dissolve.off_x = 0;
                p->fx.dissolve.off_y = 0;
                p->fx.dissolve.scale_rate = ZOMBIE_DISSOLVE_SCALE_RATE;
                p->fx.dissolve.rate_a = 5;
                p->fx.dissolve.rate_b = 5;
                p->tint_rgb = ZOMBIE_TINT_ACID_DARK;
                p->flags |= ZOMBIE_PART_FLAG_DISSOLVE;
                esp_spawn_basic(ZOMBIE_ESP_ACID_SMOKE_S, actor->rot_y, &p->world_mtx, 0);
            }
            zombie_apply_acid_fx(actor);
        }
    }
    case ZOMBIE_KNOCKBACK_PLAY:
        actor_extract_anim_root_delta(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), 0);
        actor->state.bytes.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ZOMBIE_SKEL_STEP_ONCE);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->timer_b != 0 && actor->work_cnt_a != 0) {
            if (!((u16)actor->timer_b & 1)) {
                p = F5_PTR_GET(actor->parts, ZombieBonePart);
                if (actor->knockback_flag == 0) {
                    s32 r1 = actor_rand_u8();
                    s32 r2 = actor_rand_u8();
                    esp_spawn_basic(ZOMBIE_ESP_BLOOD_SPRAY, (s16)(((u16)actor->rot_y + (r1 & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP) - (r2 & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP), &p->world_mtx, &actor->vel_x);
                } else {
                    s32 r1, r2;
                    actor->vel_y -= ZOMBIE_KNOCK_BLOOD_Y_STEP;
                    r1 = actor_rand_u8();
                    r2 = actor_rand_u8();
                    esp_spawn_basic(ZOMBIE_ESP_BLOOD_STREAM, (s16)(((u16)actor->rot_y + (r1 & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP) - (r2 & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP), &p->world_mtx, &actor->vel_x);
                }
            }
            actor->timer_b -= 1;
        }
        break;
    case ZOMBIE_KNOCKBACK_FINISH: {
        s32 flag1;
        actor->state.word = RE2_RTN_MOVE_1;
        if ((s8)actor->stagger_hp <= 0) {
            actor->stagger_hp = (actor_rand_u8() & ZOMBIE_STAGGER_HP_RESET_MASK) + ZOMBIE_STAGGER_HP_RESET_BASE;
            actor->knockback_flag = 0;
        }
        flag1 = 0;
        if (actor_calc_turn_step_xz(actor, ((ZombieKnockGameState *)g_game_state)->s18000.player_pos_x, ((ZombieKnockGameState *)g_game_state)->s18000.player_pos_z, ANGLE_45) == 0 &&
            actor->dist_to_player < ZOMBIE_CHARGE_DIST_U &&
            !(((ZombieKnockGameState *)g_game_state)->s18000.grapple_state & S8_SIGN_BIT)) {
            u32 r = actor_rand_u8() & 3;
            flag1 = (r == 0);
        }
        if (flag1 != 0) {
            actor->state.word = ZOMBIE_RTN_CHARGE;
        } else {
            s32 flag2 = 0;
            if (actor->dist_to_player < ZOMBIE_KNOCK_TURN_DIST_U &&
                actor_calc_turn_step_xz(actor, ((ZombieKnockGameState *)g_game_state)->s18000.player_pos_x, ((ZombieKnockGameState *)g_game_state)->s18000.player_pos_z, ZOMBIE_KNOCK_TURN_CONE) != 0) {
                flag2 = actor_rand_u8() & 1;
            }
            if (flag2 != 0) {
                actor->state.word = ZOMBIE_RTN_TURN_CHASE;
            } else if (actor_rand_u8() & 1) {
                actor->state.word = RE2_RTN_MOVE_2;
            }
        }
        break;
    }
    }
}

void zombie_apply_burn_fx(ZombieBurnWork *actor) {
    ZombieBurnSVec sv;
    ZombieBurnPart *p;

    actor->spawn_flags |= ZOMBIE_SPAWN_FLAG_BURNING;
    sv.vx = 0;
    sv.vy = ZOMBIE_BURN_FX_Y_OFS;
    sv.vz = 0;
    p = F5_PTR_GET(actor->parts, ZombieBurnPart);
    if (actor_rand_u8() & 1) {
        esp_spawn_basic(ZOMBIE_ESP_FIRE_TORSO, actor->rot_y, p->world_mtx, &sv);
        if (F5_PTR_GET(actor->parts, ZombieBurnPart)[8].flags & BE_FLAG_ALIVE) {
            esp_spawn_basic(ZOMBIE_ESP_FIRE_HEAD, actor->rot_y, F5_PTR_GET(actor->parts, ZombieBurnPart)[8].world_mtx, NULL);
        }
        if (F5_PTR_GET(actor->parts, ZombieBurnPart)[3].flags & BE_FLAG_ALIVE) {
            esp_spawn_basic(ZOMBIE_ESP_FIRE_LIMB, actor->rot_y, F5_PTR_GET(actor->parts, ZombieBurnPart)[3].world_mtx, &sv);
        }
    } else {
        esp_spawn_basic(ZOMBIE_ESP_FIRE_TORSO, actor->rot_y, p->world_mtx, NULL);
        if (F5_PTR_GET(actor->parts, ZombieBurnPart)[3].flags & BE_FLAG_ALIVE) {
            esp_spawn_basic(ZOMBIE_ESP_FIRE_HEAD, actor->rot_y, F5_PTR_GET(actor->parts, ZombieBurnPart)[3].world_mtx, &sv);
        }
        {
            ZombieBurnPart *q = F5_PTR_GET(actor->parts, ZombieBurnPart);
            sv.vy = -ZOMBIE_BURN_FX_Y_OFS;
            if (q[6].flags & BE_FLAG_ALIVE) {
                esp_spawn_basic(ZOMBIE_ESP_FIRE_LIMB, actor->rot_y, q[6].world_mtx, &sv);
            }
        }
    }
    if (actor->sub_state != WPN_FLAMETHROWER) {
        p = F5_PTR_GET(actor->parts, ZombieBurnPart);
        p[0].tint_rgb = ZOMBIE_TINT_CHAR_DARK;
        F5_PTR_GET(actor->parts, ZombieBurnPart)[1].tint_rgb = ZOMBIE_TINT_CHAR_MID;
        F5_PTR_GET(actor->parts, ZombieBurnPart)[2].tint_rgb = ZOMBIE_TINT_CHAR_LIMB;
        F5_PTR_GET(actor->parts, ZombieBurnPart)[5].tint_rgb = ZOMBIE_TINT_CHAR_LIMB;
        F5_PTR_GET(actor->parts, ZombieBurnPart)[8].tint_rgb = ZOMBIE_TINT_CHAR_LIGHT;
        F5_PTR_GET(actor->parts, ZombieBurnPart)[9].tint_rgb = ZOMBIE_TINT_CHAR_LIGHT;
        F5_PTR_GET(actor->parts, ZombieBurnPart)[10].tint_rgb = ZOMBIE_TINT_CHAR_MID;
        F5_PTR_GET(actor->parts, ZombieBurnPart)[11].tint_rgb = ZOMBIE_TINT_CHAR_DARK;
        F5_PTR_GET(actor->parts, ZombieBurnPart)[12].tint_rgb = ZOMBIE_TINT_CHAR_LIGHT;
        F5_PTR_GET(actor->parts, ZombieBurnPart)[13].tint_rgb = ZOMBIE_TINT_CHAR_DARK;
        F5_PTR_GET(actor->parts, ZombieBurnPart)[14].tint_rgb = ZOMBIE_TINT_CHAR_DARK;
    }
}

void zombie_apply_acid_fx(ZombieDamageActor *actor) {
    u8 pad[4];
    ZombieBonePart *p;
    (void)pad;
    actor->status_bits |= ZOMBIE_STATUS_ACID_AND_BURN;
    p = F5_PTR_GET(actor->parts, ZombieBonePart);
    p[0].tint_rgb = ZOMBIE_TINT_ACID_DARK;
    F5_PTR_GET(actor->parts, ZombieBonePart)[1].tint_rgb = ZOMBIE_TINT_ACID_DARK;
    F5_PTR_GET(actor->parts, ZombieBonePart)[2].tint_rgb = ZOMBIE_TINT_ACID_MID;
    F5_PTR_GET(actor->parts, ZombieBonePart)[5].tint_rgb = ZOMBIE_TINT_ACID_MID;
    F5_PTR_GET(actor->parts, ZombieBonePart)[8].tint_rgb = ZOMBIE_TINT_ACID_DARK;
    F5_PTR_GET(actor->parts, ZombieBonePart)[9].tint_rgb = ZOMBIE_TINT_ACID_LIGHT;
    F5_PTR_GET(actor->parts, ZombieBonePart)[12].tint_rgb = ZOMBIE_TINT_ACID_LIGHT;
    esp_spawn_basic(ZOMBIE_ESP_ACID_TORSO, actor->rot_y, &F5_PTR_GET(actor->parts, ZombieBonePart)[0].world_mtx, 0);
    p = F5_PTR_GET(actor->parts, ZombieBonePart);
    if (p[12].flags & BE_FLAG_ALIVE) {
        esp_spawn_basic(ZOMBIE_ESP_ACID_LIMB, actor->rot_y, &p[12].world_mtx, 0);
    }
    if (F5_PTR_GET(actor->parts, ZombieBonePart)[3].flags & BE_FLAG_ALIVE) {
        esp_spawn_basic(ZOMBIE_ESP_ACID_LIMB, actor->rot_y, &F5_PTR_GET(actor->parts, ZombieBonePart)[3].world_mtx, 0);
    }
}

void zombie_apply_char_fx(ZombieDamageActor *actor) {
    SVECTOR sv;
    ZombieBonePart *p0;
    ZombieBonePart *p;

    sv.vx = 0;
    sv.vy = ZOMBIE_BURN_FX_Y_OFS;
    sv.vz = 0;
    p0 = F5_PTR_GET(actor->parts, ZombieBonePart);
    esp_spawn_basic(ZOMBIE_ESP_FIRE_TORSO, actor->rot_y, &p0[0].world_mtx, &sv);
    p = F5_PTR_GET(actor->parts, ZombieBonePart);
    if (p[3].flags & BE_FLAG_ALIVE) {
        esp_spawn_basic(ZOMBIE_ESP_FIRE_LIMB, actor->rot_y, &p[3].world_mtx, &sv);
    }
    p0 = F5_PTR_GET(actor->parts, ZombieBonePart);
    p0[0].tint_rgb = ZOMBIE_TINT_CHAR_DARK;
    F5_PTR_GET(actor->parts, ZombieBonePart)[1].tint_rgb = ZOMBIE_TINT_CHAR_MID;
    F5_PTR_GET(actor->parts, ZombieBonePart)[2].tint_rgb = ZOMBIE_TINT_CHAR_LIMB;
    F5_PTR_GET(actor->parts, ZombieBonePart)[5].tint_rgb = ZOMBIE_TINT_CHAR_LIMB;
    F5_PTR_GET(actor->parts, ZombieBonePart)[9].tint_rgb = ZOMBIE_TINT_CHAR_LIGHT;
    F5_PTR_GET(actor->parts, ZombieBonePart)[10].tint_rgb = ZOMBIE_TINT_CHAR_MID;
    F5_PTR_GET(actor->parts, ZombieBonePart)[11].tint_rgb = ZOMBIE_TINT_CHAR_DARK;
    F5_PTR_GET(actor->parts, ZombieBonePart)[12].tint_rgb = ZOMBIE_TINT_CHAR_LIGHT;
    F5_PTR_GET(actor->parts, ZombieBonePart)[13].tint_rgb = ZOMBIE_TINT_CHAR_DARK;
    F5_PTR_GET(actor->parts, ZombieBonePart)[14].tint_rgb = ZOMBIE_TINT_CHAR_DARK;
}

void zombie_spawn_spark_fx(ZombieSparkWork *actor) {
    ZombieSparkSVec fx_ofs;
    ZombieSparkPart *p;

    p = F5_PTR_GET(actor->parts, ZombieSparkPart);
    fx_ofs.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    fx_ofs.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    fx_ofs.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + ZOMBIE_ESP_BLOOD_STREAM) | ZOMBIE_ESP_SPARK_BANK, actor->rot_y, &p[0].world_mtx, &fx_ofs);

    p = F5_PTR_GET(actor->parts, ZombieSparkPart);
    fx_ofs.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    fx_ofs.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    fx_ofs.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + ZOMBIE_ESP_SPARK_MED) | ZOMBIE_ESP_SPARK_BANK, actor->rot_y, &p[0].world_mtx, &fx_ofs);

    p = F5_PTR_GET(actor->parts, ZombieSparkPart);
    fx_ofs.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    fx_ofs.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    fx_ofs.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + ZOMBIE_ESP_SPARK_MED) | ZOMBIE_ESP_SPARK_BANK, actor->rot_y, &p[0].world_mtx, &fx_ofs);

    p = F5_PTR_GET(actor->parts, ZombieSparkPart);
    fx_ofs.vx = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    fx_ofs.vy = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    fx_ofs.vz = S8_SIGN_BIT - (actor_rand_u8() & BYTE_MASK);
    esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + ZOMBIE_ESP_SPARK_SMALL) | ZOMBIE_ESP_SPARK_BANK, actor->rot_y, &p[0].world_mtx, &fx_ofs);

    p = F5_PTR_GET(actor->parts, ZombieSparkPart);
    esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) | ZOMBIE_ESP_SPARK_FLASH, actor->rot_y, &p[0].world_mtx, NULL);

    {
        ZombieSparkPart *p2;
        p2 = F5_PTR_GET(actor->parts, ZombieSparkPart);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + ZOMBIE_ESP_SPARK_SMALL) | ZOMBIE_ESP_SPARK_BANK, actor->rot_y, &p2[9].world_mtx, &fx_ofs);

        p2 = F5_PTR_GET(actor->parts, ZombieSparkPart);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) * 8) + ZOMBIE_ESP_SPARK_SMALL) | ZOMBIE_ESP_SPARK_BANK, actor->rot_y, &p2[3].world_mtx, &fx_ofs);
    }
}

void zombie_damage_bisect(ZombieDamageActor *actor, s32 skel_data, s32 anim_data) {
    s16 spd[2] = { -ZOMBIE_BISECT_VEL_BACK, ZOMBIE_BISECT_VEL_FWD };
    s32 pad[2];
    union {
        MATRIX mtx;
        s32 words[8];
    } m1;
    MATRIX m2;
    ZombieBonePart *p;
    s32 cnt;

    if (actor->bisect_fallback == 1) {
        zombie_die_back_fall(actor, skel_data, anim_data);
        return;
    }
    if (actor->bisect_fallback == 2) {
        zombie_die_blast(actor, skel_data, anim_data);
        return;
    }

    switch (actor->state.bytes.step) {
    case ZOMBIE_BISECT_INIT:
        if (((ZombieBisectGameState *)g_game_state)->s18000.player_flags < 0) {
            actor->bisect_fallback = 2;
            zombie_die_blast(actor, skel_data, anim_data);
            return;
        }
        if (actor->ground_y != 0) {
            actor->bisect_fallback = 1;
            zombie_die_back_fall(actor, skel_data, anim_data);
            return;
        }
        if (((ZombieBisectGameState *)g_game_state)->s18000.scenario_flags & ZOMBIE_SCENARIO_NO_CRAWL) {
            actor->bisect_fallback = 1;
            zombie_die_back_fall(actor, skel_data, anim_data);
            return;
        }
        if (!(((ZombieBisectGameState *)g_game_state)->s20000.gore_flags & 8)) {
            actor->bisect_fallback = 1;
            zombie_die_back_fall(actor, skel_data, anim_data);
            return;
        }
        if ((actor_rand_u8() & 3) && actor->state.bytes.main == RE2_ROUTINE_DEAD) {
            actor->bisect_fallback = 1;
            zombie_die_back_fall(actor, skel_data, anim_data);
            return;
        }
        actor->state.bytes.step = 1;
        actor->tilt_x = 0;
        actor->tilt_y = 0;
        actor->tilt_z = 0;
        actor->timer_a = 0;
        actor->work_cnt_b = 0;
        { s32 f = actor->dmg_flags & ZOMBIE_DMG_FLAG_FROM_BACK; f = (f > 0); actor->anim.word = ((4 - f) << ZOMBIE_ANIM_ID_SHIFT) + ZOMBIE_ANIM_FLAGS_BLEND_3; }
        actor->vel_x = spd[(actor->dmg_flags >> 5) & 1];
        actor->vel_z = 0;
        actor_apply_local_vel_xz(actor, 0);
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        p->fx.words.param_a = ZOMBIE_BISECT_FX_PARAM_A;
        p->fx.words.param_b = ZOMBIE_BISECT_FX_PARAM_B;
        p->flags |= ZOMBIE_PART_FLAG_BISECT_FX;
        esp_spawn_basic(ZOMBIE_ESP_BLOOD_BURST, (actor_rand_u8() & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP, &p->world_mtx, NULL);
        esp_spawn_basic((((actor_rand_u8() & BYTE_MASK) + ZOMBIE_ESP_BISECT_GIB_BASE) * 2) | ZOMBIE_ESP_GIB_BANK, (actor_rand_u8() & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP, &p->world_mtx, NULL);
        cnt = (actor_rand_u8() & 3) + 2;
        do {
            cnt--;
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) + ZOMBIE_ESP_BLOOD_CHUNK_BASE) | ZOMBIE_ESP_BLOOD_CHUNK_BANK, (actor_rand_u8() & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP, &p->world_mtx, NULL);
        } while (cnt != 0);
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZOMBIE_SFX_GROAN_B : ZOMBIE_SFX_GROAN_C, actor);
            actor->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
        sndmgr_queue_actor_sfx(9, actor);
        actor->saved_floor_y = actor->floor_y;
        actor_set_defeated_flag(actor);
        actor->stun_flags |= S8_SIGN_BIT;
        /* fallthrough */
    case ZOMBIE_BISECT_SPLIT:
        actor_extract_anim_root_delta(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), 0);
        actor->state.bytes.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ZOMBIE_SKEL_STEP_ONCE);
        actor_apply_local_vel_xz(actor, 0);
        if (actor->state.bytes.step == 2) {
            p = F5_PTR_GET(actor->parts, ZombieBonePart);
            gte_rot_matrix_yxz(&actor->tilt_x, &m1.mtx);
            gte_mul_matrix_asm(&p->local_mtx.mtx, &m1.mtx);
            p++;
            gte_mtx_transpose(&m1.mtx, &m2);
            gte_mtx_mul_inplace(&m2, &p->local_mtx.mtx);
        }
        if (actor->anim.bytes.frame != 0 && !(actor->anim.bytes.frame & 3)) {
            p = F5_PTR_GET(actor->parts, ZombieBonePart);
            esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + ZOMBIE_ESP_BLOOD_BURST, (actor_rand_u8() & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP, &p->world_mtx, &actor->vel_x);
        }
        break;
    case ZOMBIE_BISECT_FINISH:
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        actor->status_bits &= ZOMBIE_STATUS_CLEAR_STAND_BIT;
        actor->stun_flags &= BIT_MASK_7;
        p->vel_y = -ZOMBIE_BISECT_PELVIS_Y_OFS;
        p->rot_x = 0;
        p->rot_y = 0;
        p->rot_z = ANGLE_90;
        actor->transform.pos.y = actor->saved_floor_y;
        actor->status_bits |= 1;
        if (actor->state.bytes.main == RE2_ROUTINE_DEAD) {
            actor->hp = ZOMBIE_CRAWL_HP_SURVIVE;
        }
        actor->spawn_flags = ZOMBIE_SPAWN_CRAWLER;
        actor->col_rad_a = ZOMBIE_CRAWL_COL_RAD;
        actor->col_rad_b = ZOMBIE_CRAWL_COL_RAD;
        actor->col_w = ZOMBIE_CRAWL_COL_RAD;
        actor->col_d = ZOMBIE_CRAWL_COL_RAD;
        actor->col_y_min = -ZOMBIE_CRAWL_COL_HALF_H;
        actor->col_y_max = ZOMBIE_CRAWL_COL_HALF_H;
        actor->state.uword = RE2_RTN_MOVE_0;
        actor->flags = (actor->flags & ZOMBIE_FLAG_COLLIDE_LAYER_CLEAR) | ZOMBIE_FLAG_CRAWL_COLLIDE;
        actor->anim.word = ZOMBIE_ANIM_CRAWL_IDLE;
        skelanim_step_euler_keyframe(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ZOMBIE_SKEL_STEP_SLOW);
        return;
    }

    if (actor->state.bytes.step < 2) {
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        if (actor->anim.bytes.frame < ZOMBIE_BISECT_TILT_A_END) {
            actor->tilt_y = 0;
            actor->tilt_x -= actor->work_cnt_b * ZOMBIE_BISECT_TILT_X_STEP;
            actor->tilt_z += actor->work_cnt_b * ZOMBIE_BISECT_TILT_Z_STEP;
            actor->work_cnt_b++;
        }
        if (actor->anim.bytes.frame >= ZOMBIE_BISECT_TILT_B_START && actor->anim.bytes.frame < ZOMBIE_BISECT_TILT_B_END) {
            actor->tilt_x += actor->work_cnt_b * 8;
            actor->tilt_y -= actor->timer_a * 2;
            actor->tilt_z -= actor->work_cnt_b * 2;
            actor->work_cnt_b--;
            actor->timer_a++;
        }
        if (actor->anim.bytes.frame >= ZOMBIE_BISECT_TILT_C_START && actor->anim.bytes.frame < ZOMBIE_BISECT_TILT_C_END) {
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
    if (actor->anim.bytes.frame == ZOMBIE_BISECT_DETACH_FRAME && actor->state.bytes.step == 1) {
        ZombieBonePart *q = F5_PTR_GET(actor->parts, ZombieBonePart);
        F5_PTR_SET(q[1].parent_mtx, void, &actor->detach_mtx);
        actor->detach_mtx.chunk = q[0].world_mtx;
        actor->timer_b = ZOMBIE_BISECT_FALL_INIT_VEL;
        actor->work_cnt_a = 2;
        actor->detach_mtx.words[5] = actor->transform.pos.x.w;
        actor->detach_mtx.words[7] = actor->transform.pos.z.w;
        {
            ZombieBonePart *r = F5_PTR_GET(actor->parts, ZombieBonePart);
            esp_spawn_basic(ZOMBIE_ESP_BISECT_SPLASH, (actor_rand_u8() & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP, &r[1].world_mtx, NULL);
        }
        sndmgr_queue_actor_sfx(9, actor);
    }
    if (actor->anim.bytes.frame >= ZOMBIE_BISECT_DETACH_FRAME && actor->state.bytes.step == 1) {
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        p[1].flags |= ZOMBIE_PART_FLAG_DETACHED_LOWER;
        p[2].flags |= ZOMBIE_PART_FLAG_DETACHED_LOWER;
        p[3].flags |= ZOMBIE_PART_FLAG_DETACHED_LOWER;
        p[4].flags |= ZOMBIE_PART_FLAG_DETACHED_LOWER;
        p[5].flags |= ZOMBIE_PART_FLAG_DETACHED_LOWER;
        p[6].flags |= ZOMBIE_PART_FLAG_DETACHED_LOWER;
        p[7].flags |= ZOMBIE_PART_FLAG_DETACHED_LOWER;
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
            if (actor->anim.bytes.frame >= ZOMBIE_BISECT_FAST_DROP_FRAME) {
                actor->timer_b += ZOMBIE_BISECT_GRAV_ACCEL;
            }
        }
        {
            s32 y0 = actor->saved_floor_y - ZOMBIE_BISECT_PELVIS_Y_OFS;
            if (y0 - p->local_mtx.parts.ty.w < actor->transform.pos.y && actor->work_cnt_a != 0) {
                s32 y1;
                actor->timer_b = -(actor->timer_b >> 3);
                y1 = actor->saved_floor_y - ZOMBIE_BISECT_BOUNCE_Y_OFS;
                actor->transform.pos.y = y1 - p->local_mtx.parts.ty.w;
                actor->work_cnt_a--;
                sndmgr_queue_actor_sfx(4, actor);
            }
        }
    }
}

static inline s32 is_nz(u32 v) { return v != 0; }

void zombie_damage_stagger(ZombieDamageActor *actor, s32 skel_data, s32 anim_data) {
    s16 unused[2] = { -ZOMBIE_KNOCK_VEL_BACK, ZOMBIE_CRAWL_VEL_FWD };
    s32 pad[2];
    switch (actor->state.bytes.step) {
    case ZOMBIE_STAGGER_INIT:
        actor->state.bytes.step = 1;
        actor->anim.word = ((4 - is_nz(actor->dmg_flags & ZOMBIE_DMG_FLAG_FROM_BACK)) << ZOMBIE_ANIM_ID_SHIFT) + ZOMBIE_ANIM_FLAGS_BLEND_3;
        actor->timer_b = ZOMBIE_KNOCK_BLOOD_TICKS;
    case ZOMBIE_STAGGER_PLAY:
        actor_extract_anim_root_delta(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), 0);
        actor->state.bytes.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ZOMBIE_SKEL_STEP_ONCE);
        actor_apply_local_vel_xz(actor, 0);
        return;
    case ZOMBIE_STAGGER_FINISH:
        actor->state.word = RE2_RTN_MOVE_1;
        return;
    }
}

void zombie_damage_wall_slam(ZombieDamageActor *actor) {
    MATRIX work_mtx;
    SVECTOR work_vec;
    ZombieBonePart *p;

    switch (actor->state.bytes.step) {
    case ZOMBIE_WALL_SLAM_INIT: {
        s32 ang;
        p = F5_PTR_GET(actor->wall_hit, ZombieBonePart);
        actor->work_cnt_a = p->fx.slam.hit_part_idx;
        if (p->fx.slam.hit_part_idx == 3 || p->fx.slam.hit_part_idx == 6) {
            actor->hit_zone = 3;
            return;
        }
        actor->timer_a = p->fx.slam.knock_yaw;
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        actor->state.bytes.step = 1;
        actor->anim.word = (actor->gait_anim_id << ZOMBIE_ANIM_ID_SHIFT) + ZOMBIE_ANIM_FLAGS_BLEND_15;
        p->flags &= ~ZOMBIE_PART_FLAG_WALL_SLAM;
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZOMBIE_SFX_GROAN_B : ZOMBIE_SFX_GROAN_C, actor);
            actor->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
        actor->vel_x = ZOMBIE_WALL_SLAM_VEL;
        actor->work_cnt_b = ZOMBIE_WALL_SLAM_DECEL;
        actor->vel_y = 0;
        actor->vel_z = 0;
        actor->timer_b = 0;
        ang = actor_atan2_xz(actor->transform.pos.x.h.lo, actor->transform.pos.z.h.lo, (s16)((ZombieSlamGameState *)g_game_state)->s18000.player_pos_x, (s16)((ZombieSlamGameState *)g_game_state)->s18000.player_pos_z);
        p = &F5_PTR_GET(actor->parts, ZombieBonePart)[actor->work_cnt_a];
        esp_spawn_basic(((actor_rand_u8() & BYTE_MASK) * 8) + ZOMBIE_ESP_BLOOD_BURST, (s16)ang, &p->world_mtx, 0);
    }
    case ZOMBIE_WALL_SLAM_SLIDE:
        work_vec.vx = 0;
        work_vec.vy = actor->timer_a;
        work_vec.vz = 0;
        gte_rot_matrix_yxz(&work_vec, &work_mtx);
        gte_apply_matrix_sv_asm(&work_mtx, &actor->vel_x, &work_vec);
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->skel_data), F5_PTR(void, actor->anim_data), ZOMBIE_SKEL_STEP_SLOW);
        actor->transform.pos.x.w += work_vec.vx;
        actor->transform.pos.z.w += work_vec.vz;
        actor->vel_x -= actor->timer_b;
        actor->timer_b += actor->work_cnt_b;
        if (actor->vel_x < 0) {
            actor->state.bytes.step = 6;
        }
        break;
    case ZOMBIE_WALL_SLAM_HOLD_INIT:
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        actor->state.bytes.step = 3;
        actor->work_cnt_b = (actor_rand_u8() & BIT_MASK_6) + ZOMBIE_WALL_SLAM_HOLD_BASE;
        actor->timer_b = p->local_mtx.parts.ty.uh.lo;
        actor->timer_a = FX_ONE;
    case ZOMBIE_WALL_SLAM_HOLD_WAIT:
        actor->work_cnt_b -= 1;
        if (actor->work_cnt_b == -1) {
            actor->state.bytes.step = 4;
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->skel_data), F5_PTR(void, actor->anim_data), ZOMBIE_SKEL_STEP_SLOW);
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        work_mtx = p->local_mtx.mtx;
        skelanim_lerp_rot_matrix(&k_gte_identity_mtx, &work_mtx, &p->local_mtx.mtx, actor->timer_a);
        p->local_mtx.parts.ty.w = actor->timer_b;
        if (actor->timer_a >= ZOMBIE_WALL_SLAM_LERP_MIN) {
            actor->timer_a -= ZOMBIE_WALL_SLAM_LERP_STEP;
        }
        break;
    case ZOMBIE_WALL_SLAM_RISE_INIT:
        actor->state.bytes.step = 5;
        actor->work_cnt_b = ZOMBIE_WALL_SLAM_RISE_FRAMES;
    case ZOMBIE_WALL_SLAM_RISE_STEP:
        actor->work_cnt_b -= 1;
        if (actor->work_cnt_b == -1) {
            actor->state.bytes.step = 6;
        }
        skelanim_step_euler_keyframe(actor, F5_PTR(void, actor->skel_data), F5_PTR(void, actor->anim_data), ZOMBIE_SKEL_STEP_SLOW);
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        work_mtx = p->local_mtx.mtx;
        skelanim_lerp_rot_matrix(&k_gte_identity_mtx, &work_mtx, &p->local_mtx.mtx, actor->timer_a);
        p->local_mtx.parts.ty.w = actor->timer_b;
        actor->timer_a += ZOMBIE_WALL_SLAM_RISE_LERP;
        break;
    case ZOMBIE_WALL_SLAM_FINISH:
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        p->flags &= ~ZOMBIE_PART_FLAG_WALL_SLAM;
        actor->state.word = RE2_RTN_MOVE_1;
        if (actor_rand_u8() & 1) {
            actor->state.word = RE2_RTN_MOVE_2;
        }
        break;
    }
}

void zombie_damage_headshot(ZombieDamageActor *actor, s32 skel_data, s32 anim_data) {
    s16 unused_vel_tbl[2] = { -ZOMBIE_KNOCK_VEL_BACK, ZOMBIE_CRAWL_VEL_FWD };
    SVECTOR fx_ofs;
    ZombieBonePart *q;

    switch (actor->state.bytes.step) {
    case ZOMBIE_HEADSHOT_INIT:
        actor->anim.word = ZOMBIE_ANIM_HEADSHOT_FALL;
        actor_extract_anim_root_delta(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), 0);
        actor->anim.bytes.frame = actor_rand_u8() & 7;
        actor_extract_anim_root_delta(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), 0);
        actor->state.bytes.step = 1;
        actor->stun_flags |= S8_SIGN_BIT;
        if (actor->state.bytes.sub != WPN_BOWGUN) {
            if ((actor->work_cnt_b = actor_rand_u8() & 1) != 0) {
                {
                    ZombieBonePart *p = F5_PTR_GET(actor->parts, ZombieBonePart);
                    u32 flg = p[3].flags;
                    u16 rot;
                    q = &p[3];
                    if (((ZombieHeadshotGameState *)g_game_state)->s20000.gore_flags & 8) {
                        flg |= ZOMBIE_PART_FLAG_GORE_DETACH;
                    }
                    p[3].flags = flg;
                    rot = actor->rot_y;
                    q->fx.fly.grav = 0;
                    q->fx.fly.roll = 0;
                    q->fx.fly.pitch = -ZOMBIE_GIB_LAUNCH_PITCH;
                    q->fx.fly.vel = 0;
                    q->fx.fly.timer = 0;
                    q->tint_rgb = ZOMBIE_TINT_BLOOD_CHUNK;
                    q->fx.fly.yaw = rot + ANGLE_180;
                    esp_kill_by_bank_id(5, 3, &p[3].world_mtx);
                }
                F5_PTR_GET(actor->parts, ZombieBonePart)[4].flags = 0;
                sndmgr_queue_actor_sfx(2, actor);
                if (actor_rand_u8() & 1) {
                    {
                        ZombieBonePart *p = F5_PTR_GET(actor->parts, ZombieBonePart);
                        u32 flg = p[5].flags;
                        u16 rot;
                        q = &p[5];
                        if (((ZombieHeadshotGameState *)g_game_state)->s20000.gore_flags & 8) {
                            flg |= ZOMBIE_PART_FLAG_GORE_DETACH;
                        }
                        p[5].flags = flg;
                        rot = actor->rot_y;
                        q->fx.fly.grav = 0;
                        q->fx.fly.roll = 0;
                        q->fx.fly.pitch = -ZOMBIE_GIB_LAUNCH_PITCH;
                        q->fx.fly.vel = 0;
                        q->fx.fly.timer = 0;
                        q->tint_rgb = ZOMBIE_TINT_BLOOD_CHUNK;
                        q->fx.fly.yaw = rot + ANGLE_180;
                        esp_spawn_basic(ZOMBIE_ESP_BLOOD_BURST, 0, &p[5].world_mtx, 0);
                        esp_spawn_basic(ZOMBIE_ESP_HEAD_GIB, (actor_rand_u8() & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP, &p[5].world_mtx, 0);
                        esp_kill_by_bank_id(5, 3, &p[5].world_mtx);
                    }
                    {
                        ZombieBonePart *p = F5_PTR_GET(actor->parts, ZombieBonePart);
                        u32 flg = p[6].flags;
                        u16 rot;
                        q = &p[6];
                        if (((ZombieHeadshotGameState *)g_game_state)->s20000.gore_flags & 8) {
                            flg |= ZOMBIE_PART_FLAG_GORE_DETACH;
                        }
                        p[6].flags = flg;
                        rot = actor->rot_y;
                        q->fx.fly.grav = 0;
                        q->fx.fly.roll = 0;
                        q->fx.fly.pitch = -ZOMBIE_GIB_LAUNCH_PITCH;
                        q->fx.fly.vel = 0;
                        q->fx.fly.timer = 0;
                        q->tint_rgb = ZOMBIE_TINT_BLOOD_CHUNK;
                        q->fx.fly.yaw = rot + ANGLE_180;
                        esp_spawn_basic(ZOMBIE_ESP_BLOOD_BURST, 0, &p[6].world_mtx, 0);
                        esp_kill_by_bank_id(5, 3, &p[6].world_mtx);
                    }
                    F5_PTR_GET(actor->parts, ZombieBonePart)[7].flags = 0;
                }
            }
            {
                Chunk32 *s = &F5_PTR_GET(actor->parts, ZombieBonePart)[3].world_mtx;
                fx_ofs.vx = 0;
                fx_ofs.vy = 0;
                fx_ofs.vz = 0;
                esp_spawn_basic(ZOMBIE_ESP_HEAD_GORE_A, 0, s, &fx_ofs);
                fx_ofs.vy = ZOMBIE_HEAD_BLOOD_OFS_Y;
                esp_spawn_basic(ZOMBIE_ESP_BLOOD_BURST, (actor_rand_u8() & BYTE_MASK) * 4, s, &fx_ofs);
                fx_ofs.vy = ZOMBIE_TORSO_BLOOD_OFS_Y;
                esp_spawn_basic(ZOMBIE_ESP_HEAD_GORE_B, (actor_rand_u8() & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP, s, &fx_ofs);
                esp_spawn_basic(ZOMBIE_ESP_HEAD_GIB, (actor_rand_u8() & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP, s, 0);
            }
        }
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(ZOMBIE_SFX_GROAN_B, actor);
            actor->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
        actor_set_defeated_flag(actor);
    case ZOMBIE_HEADSHOT_PLAY:
        actor_extract_anim_root_delta(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), 0);
        actor->state.bytes.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ZOMBIE_SKEL_STEP_SLOW);
        actor_apply_local_vel_xz(actor, 0);
        break;
    case ZOMBIE_HEADSHOT_FINISH:
        if (actor->state.bytes.main == RE2_ROUTINE_DEAD) {
            if ((actor_rand_u8() & 3) || actor->work_cnt_b == 0) {
                actor->hp = ZOMBIE_CRAWL_HP_SURVIVE;
            } else {
                goto dead;
            }
        }
        if (actor->ground_y != 0 || (((ZombieHeadshotGameState *)g_game_state)->s18000.scenario_flags & ZOMBIE_SCENARIO_NO_CRAWL)) {
        dead:
            actor->state.word = ZOMBIE_RTN_CORPSE;
            actor->status_bits &= ZOMBIE_STATUS_CLEAR_STAND_BIT;
            break;
        }
        actor->col_rad_a = ZOMBIE_CRAWL_COL_RAD;
        actor->col_rad_b = ZOMBIE_CRAWL_COL_RAD;
        actor->col_w = ZOMBIE_CRAWL_COL_RAD;
        actor->col_d = ZOMBIE_CRAWL_COL_RAD;
        actor->col_y_min = -ZOMBIE_CRAWL_COL_HALF_H;
        actor->col_y_max = ZOMBIE_CRAWL_COL_HALF_H;
        actor->spawn_flags = ZOMBIE_SPAWN_CRAWLER;
        actor->flags = (actor->flags & ZOMBIE_FLAG_COLLIDE_LAYER_CLEAR) | ZOMBIE_FLAG_CRAWL_COLLIDE;
        if (actor_rand_u8() & 1) {
            actor->state.word = RE2_RTN_MOVE_0;
        } else {
            actor->state.word = RE2_RTN_MOVE_2;
        }
        actor->stun_flags &= BIT_MASK_7;
        break;
    }
}

void zombie_crawl_damage(ZombieCrawlWork *actor, s32 skel_data, s32 anim_data) {
    s16 tbl[2] = { -ZOMBIE_KNOCK_VEL_BACK, ZOMBIE_CRAWL_VEL_FWD };
    SVECTOR sv;

    switch (actor->state.b.b2) {
    case ZOMBIE_CRAWL_DMG_INIT:
        {
            ZombieCrawlPart *p;
            actor->anim_word = ((actor_rand_u8() & 7) << 16) + ZOMBIE_ANIM_CRAWL_HIT;
            p = F5_PTR_GET(actor->parts, ZombieCrawlPart);
            actor->state.b.b2 = 1;
            sv.vx = 0;
            sv.vy = 0;
            sv.vz = 0;
            esp_spawn_basic(ZOMBIE_ESP_BLOOD_BURST, 0, &p->world_mtx, &sv);
        }
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(ZOMBIE_SFX_GROAN_B, actor);
            actor->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
        if (actor->state.b.b1 == WPN_GRENADE_FLAME && !(actor->spawn_flags & ZOMBIE_SPAWN_FLAG_BURNING)) {
            zombie_apply_burn_fx((ZombieBurnWork *)actor);
            actor->status_bits |= ZOMBIE_STATUS_ON_FIRE;
        }
        if (actor->state.b.b1 == WPN_GRENADE_ACID) {
            zombie_apply_acid_fx((ZombieDamageActor *)actor);
        }
        if (actor->state.b.b1 == WPN_SPARK_SHOT) {
            zombie_spawn_spark_fx((ZombieSparkWork *)actor);
        }
        if (actor->state.b.b1 == WPN_FLAMETHROWER) {
            if (!(actor->spawn_flags & ZOMBIE_SPAWN_FLAG_BURNING) && actor->flame_hit_cnt >= 9) {
                zombie_apply_burn_fx((ZombieBurnWork *)actor);
                actor->status_bits |= ZOMBIE_STATUS_ON_FIRE;
            }
            actor->flame_hit_cnt++;
        }
    case ZOMBIE_CRAWL_DMG_PLAY:
        actor->state.b.b2 += skelanim_step_euler_keyframe(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ZOMBIE_SKEL_STEP_ONCE);
        break;
    case ZOMBIE_CRAWL_DMG_FINISH:
        actor->spawn_flags = 1;
        actor->state.w = RE2_RTN_MOVE_0;
        break;
    }
}

void zombie_down_damage(ZombieDamageActor *actor, s32 skel_data, s32 anim_data) {
    SVECTOR rot_vec;
    MATRIX rot_mtx;
    MATRIX inv_mtx;
    s32 pad[4];
    ZombieBonePart *p;

    rot_vec.vx = 0;
    rot_vec.vy = 0;
    rot_vec.vz = 0;
    switch (actor->state.bytes.step) {
    case ZOMBIE_DOWN_DMG_INIT:
        actor->state.bytes.step = 1;
        actor->timer_a = 0;
        actor->timer_b = 1;
        actor->work_cnt_a = 0;
        if (actor->dmg_flags & ZOMBIE_DMG_FLAG_FROM_BACK) {
            actor->timer_b = -1;
        }
        {
            ZombieBonePart *q = F5_PTR_GET(actor->parts, ZombieBonePart);
            rot_vec.vy = ZOMBIE_BLOOD_OFS_Y;
            esp_spawn_basic(ZOMBIE_ESP_BLOOD_HIT, actor->rot_y, &q[8].world_mtx, &rot_vec);
        }
        actor->anim.bytes.blend = ZOMBIE_ANIM_BLEND_15;
        if ((actor->prev_state & ZOMBIE_RTN_MAIN_MASK) == RE2_RTN_MOVE_0) {
            actor->saved_state = actor->prev_state;
        }
        if (actor->hp < 0) {
            ZombieBonePart *p = F5_PTR_GET(actor->parts, ZombieBonePart);
            actor->hp = 0;
            actor->work_cnt_a = 1;
            esp_spawn_basic(ZOMBIE_ESP_DOWN_FATAL_BLOOD, (actor_rand_u8() & BYTE_MASK) * ZOMBIE_ESP_RAND_YAW_STEP, &p[8].world_mtx, &rot_vec);
            actor->anim.bytes.blend = ZOMBIE_ANIM_BLEND_15;
        }
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(ZOMBIE_SFX_GROAN_B, actor);
            actor->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
        if (actor->state.bytes.sub == WPN_GRENADE_FLAME && !(actor->spawn_flags & ZOMBIE_SPAWN_FLAG_BURNING) && actor->hit_zone < 3) {
            zombie_apply_burn_fx((ZombieBurnWork *)actor);
            actor->status_bits |= ZOMBIE_STATUS_ON_FIRE;
        }
        actor->work_cnt_b = ZOMBIE_FLINCH_BEND_STRENGTH;
        if (actor->state.bytes.sub == WPN_FLAMETHROWER) {
            if (!(actor->spawn_flags & ZOMBIE_SPAWN_FLAG_BURNING) && actor->flame_hit_cnt >= 9) {
                zombie_apply_burn_fx((ZombieBurnWork *)actor);
                actor->status_bits |= ZOMBIE_STATUS_ON_FIRE;
            }
            actor->work_cnt_b = 2;
            actor->flame_hit_cnt += 1;
        }
        if (actor->state.bytes.sub == WPN_SMG || actor->state.bytes.sub == WPN_GATLING_GUN) {
            actor->work_cnt_b = 2;
        }
        if (actor->state.bytes.sub == WPN_GRENADE_ACID && actor->hit_zone < 3) {
            zombie_apply_acid_fx(actor);
        }
        if (actor->state.bytes.sub == WPN_SPARK_SHOT) {
            zombie_spawn_spark_fx((ZombieSparkWork *)actor);
        }
    case ZOMBIE_DOWN_DMG_BEND:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ZOMBIE_SKEL_STEP_SLOW) != 0) {
            goto done;
        }
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        rot_vec.vz = -(actor->timer_a * actor->work_cnt_b * 8) * actor->timer_b;
        gte_rot_matrix_yxz(&rot_vec, &rot_mtx);
        gte_mul_matrix_asm(&p->local_mtx.mtx, &rot_mtx);
        p++;
        gte_mtx_transpose(&rot_mtx, &inv_mtx);
        gte_mtx_mul_inplace(&inv_mtx, &p->local_mtx.mtx);
        if (actor->timer_a++ >= 3) {
            actor->state.bytes.step = 2;
            actor->timer_a = ZOMBIE_FLINCH_RECOVER_FRAMES;
        }
        break;
    case ZOMBIE_DOWN_DMG_RECOVER:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ZOMBIE_SKEL_STEP_SLOW) != 0) {
            goto done;
        }
        p = F5_PTR_GET(actor->parts, ZombieBonePart);
        rot_vec.vz = -(actor->timer_a * actor->work_cnt_b) * actor->timer_b;
        gte_rot_matrix_yxz(&rot_vec, &rot_mtx);
        gte_mul_matrix_asm(&p->local_mtx.mtx, &rot_mtx);
        p++;
        gte_mtx_transpose(&rot_mtx, &inv_mtx);
        gte_mtx_mul_inplace(&inv_mtx, &p->local_mtx.mtx);
        if (--actor->timer_a == -1) {
            actor->state.bytes.step = 3;
        }
        break;
    case ZOMBIE_DOWN_DMG_FINISH:
        if (skelanim_step_euler_keyframe(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ZOMBIE_SKEL_STEP_SLOW) == 0) {
            break;
        }
    done:
        actor->state.uword = actor->saved_state;
        actor->col_rad_a = ZOMBIE_STAND_COL_RAD;
        actor->col_rad_b = ZOMBIE_STAND_COL_RAD;
        actor->col_w = ZOMBIE_STAND_COL_RAD;
        actor->col_d = ZOMBIE_STAND_COL_RAD;
        actor->col_y_min = -ZOMBIE_STAND_COL_HALF_H;
        actor->col_y_max = ZOMBIE_STAND_COL_HALF_H;
        actor->status_bits &= ZOMBIE_STATUS_CLEAR_DOWN_BITS;
        actor->flags |= ZOMBIE_FLAG_STAND_COLLIDE;
        actor->spawn_flags &= ZOMBIE_SPAWN_CLEAR_CRAWL_BIT;
        actor->state.bytes.step += 1;
        break;
    }
}

void zombie_damage_spin_hit(ZombieDamageActor *actor, s32 skel_data, s32 anim_data) {
    ZombieSpinSVec fx_ofs;
    Chunk8 anim_tbl = k_zombie_spin_hit_anim_tbl;

    switch (actor->state.bytes.step) {
    case ZOMBIE_SPIN_HIT_INIT: {
        u8 v = anim_tbl.b[actor_rand_u8() & 7];
        actor->state.bytes.step = 1;
        actor->anim.word = (v << ZOMBIE_ANIM_ID_SHIFT) + ZOMBIE_ANIM_FLAGS_BLEND_7;
        actor->timer_a = actor_atan2_xz(actor->transform.pos.x.h.lo, actor->transform.pos.z.h.lo, ((ZombieSpinGameState *)g_game_state)->player_pos_x.h.lo, ((ZombieSpinGameState *)g_game_state)->player_pos_z.h.lo);
        if ((u8)(actor->hit_zone % 3U) != 0) {
            ZombieBonePart *p = F5_PTR_GET(actor->parts, ZombieBonePart);
            u32 r;
            fx_ofs.vx = ZOMBIE_SPIN_BLOOD_SPREAD_XZ - ((actor_rand_u8() & BYTE_MASK) * 2);
            fx_ofs.vy = ZOMBIE_SPIN_BLOOD_OFS_Y_TORSO - ((actor_rand_u8() & BYTE_MASK) * 4);
            fx_ofs.vz = ZOMBIE_SPIN_BLOOD_SPREAD_XZ - ((actor_rand_u8() & BYTE_MASK) * 2);
            r = actor_rand_u8();
            esp_spawn_basic(((r & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + ZOMBIE_ESP_SPIN_BLOOD), actor->timer_a, &p[0].world_mtx, &fx_ofs);
        } else {
            ZombieBonePart *p = F5_PTR_GET(actor->parts, ZombieBonePart);
            u32 r;
            fx_ofs.vx = BIT_MASK_7 - (actor_rand_u8() & BYTE_MASK);
            fx_ofs.vy = ZOMBIE_SPIN_BLOOD_OFS_Y_LEG - (actor_rand_u8() & BYTE_MASK);
            fx_ofs.vz = BIT_MASK_7 - (actor_rand_u8() & BYTE_MASK);
            r = actor_rand_u8();
            esp_spawn_basic(((r & 1) << 16) | (((actor_rand_u8() & BYTE_MASK) * 8) + ZOMBIE_ESP_BLOOD_HIT), actor->timer_a, &p[1].world_mtx, &fx_ofs);
        }
        if (actor->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(ZOMBIE_SFX_GROAN_B, actor);
            actor->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
        actor->timer_a = actor_atan2_xz(actor->transform.pos.x.h.lo, actor->transform.pos.z.h.lo, ((ZombieSpinGameState *)g_game_state)->player_pos_x.h.lo, ((ZombieSpinGameState *)g_game_state)->player_pos_z.h.lo);
        actor->vel_x = (actor_rand_u8() & BIT_MASK_6) + ZOMBIE_SPIN_VEL_X_BASE;
        actor->vel_z = ZOMBIE_SPIN_VEL_Z_HALF - (actor_rand_u8() & BIT_MASK_7);
        actor_apply_local_vel_xz(actor, (actor->timer_a - actor->rot_y) + ANGLE_180);
        {
            s32 r = (actor_rand_u8() & BIT_MASK_7) - ZOMBIE_SPIN_VEL_Z_HALF;
            actor->rot_y -= r;
        }
        actor_turn_toward_xz(actor, ((ZombieSpinGameState *)g_game_state)->player_pos_x.w, ((ZombieSpinGameState *)g_game_state)->player_pos_z.w, ZOMBIE_TURN_SPEED_SLOW);
    }
    case ZOMBIE_SPIN_HIT_PLAY:
        actor->state.bytes.step += skelanim_step_euler_keyframe(actor, F5_PTR(void, skel_data), F5_PTR(void, anim_data), ZOMBIE_SKEL_STEP_NORMAL);
        break;
    case ZOMBIE_SPIN_HIT_FINISH: {
        s32 flag;
        actor->state.word = RE2_RTN_MOVE_1;
        if (actor_rand_u8() & 1) {
            actor->state.word = RE2_RTN_MOVE_2;
        }
        flag = (actor_calc_turn_step_xz(actor, ((ZombieSpinGameState *)g_game_state)->player_pos_x.w, ((ZombieSpinGameState *)g_game_state)->player_pos_z.w, ANGLE_45) == 0 &&
                actor->dist_to_player < ZOMBIE_SPIN_CHARGE_DIST_U &&
                !(((ZombieSpinGameState *)g_game_state)->grapple_state & S8_SIGN_BIT) &&
                (actor_rand_u8() & 7) == 0);
        if (flag) {
            actor->state.word = ZOMBIE_RTN_CHARGE;
        }
        break;
    }
    }
}

void zombie_die_dispatch(ZombieDieDispWork *actor, s32 skel_data, s32 anim_data) {
    if (!(actor->status_bits & ZOMBIE_STATUS_KILL_COUNTED)) {
        ((ZombieDieDispGameState *)g_game_state)->kill_count++;
        actor->status_bits |= ZOMBIE_STATUS_KILL_COUNTED;
    }
    actor->status_bits &= ~ZOMBIE_STATUS_GRAB_LOCK;
    if (((ZombieDieDispGameState *)g_game_state)->player_main_state == RE2_ROUTINE_EVENT && F5_PTR_GET(((ZombieDieDispGameState *)g_game_state)->player_attacker, ZombieDieDispWork) == actor) {
        ((ZombieDieDispGameState *)g_game_state)->grapple_state &= ~S8_SIGN_BIT;
        ((ZombieDieDispGameState *)g_game_state)->player_grapple_flags &= ~ZOMBIE_PL_GRAPPLE_CLEAR_BITS;
        actor->flags &= ~ZOMBIE_FLAG_GRAPPLE_COLLIDE;
        g_player_state_word = RE2_RTN_MOVE_0;
        ((ZombieDieDispGameState *)g_game_state)->player_flags &= ~ZOMBIE_FLAG_GRAPPLE_COLLIDE;
    }
    if (actor->state.b.b2 == 0) {
        F5_PTR_GET(actor->parts, ZombieDieDispPart)[3].flags |= ZOMBIE_PART_FLAG_NO_HITBOX;
        F5_PTR_GET(actor->parts, ZombieDieDispPart)[4].flags |= ZOMBIE_PART_FLAG_NO_HITBOX;
        F5_PTR_GET(actor->parts, ZombieDieDispPart)[6].flags |= ZOMBIE_PART_FLAG_NO_HITBOX;
        F5_PTR_GET(actor->parts, ZombieDieDispPart)[7].flags |= ZOMBIE_PART_FLAG_NO_HITBOX;
        F5_PTR_GET(actor->parts, ZombieDieDispPart)[8].flags |= ZOMBIE_PART_FLAG_NO_HITBOX;
    }
    if (actor->spawn_flags & 1) {
        F5_FPTR_GET(k_zombie_die_posture_tbl[actor->state.b.b1 - 1], k_zombie_die_posture_tbl_PcFn)(actor, skel_data, anim_data);
        return;
    }
    if (actor->status_bits & ZOMBIE_STATUS_DOWN) {
        zombie_down_die(actor, skel_data, anim_data);
        return;
    }
    if (actor->status_bits & 2) {
        esp_spawn_basic(ZOMBIE_ESP_BLOOD_SPRAY, 0, &F5_PTR_GET(actor->parts, ZombieDieDispPart)[0].world_mtx, NULL);
        sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZOMBIE_SFX_GROAN_C : ZOMBIE_SFX_GROAN_A, actor);
        if (actor->state.b.b1 == WPN_GRENADE_FLAME && !(actor->spawn_flags & ZOMBIE_SPAWN_FLAG_BURNING)) {
            zombie_apply_burn_fx((ZombieBurnWork *)actor);
        }
        if (actor->state.b.b1 == WPN_GRENADE_ACID) {
            zombie_apply_acid_fx((ZombieDamageActor *)actor);
        }
        if ((actor->state.b.b1 == WPN_GRENADE_EXPL || actor->state.b.b1 == WPN_ROCKET_LAUNCHER) && !(actor->spawn_flags & ZOMBIE_SPAWN_FLAG_BURNING)) {
            zombie_apply_char_fx((ZombieDamageActor *)actor);
        }
        if (actor->state.b.b1 == WPN_SPARK_SHOT) {
            zombie_spawn_spark_fx((ZombieSparkWork *)actor);
        }
        actor->state.w = ZOMBIE_RTN_CORPSE_INSTANT;
        return;
    }
    F5_FPTR_GET(k_zombie_die_weapon_tbl[actor->state.b.b1 - 1][actor->hit_zone], k_zombie_die_weapon_tbl_PcFn)(actor, skel_data, anim_data);
}
