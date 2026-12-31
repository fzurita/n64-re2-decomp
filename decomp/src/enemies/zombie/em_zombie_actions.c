/* enemies/zombie/em_zombie_actions.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "re2_types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define ZOMBIE_ANIM_BLEND_7         0x0700
#define ZOMBIE_ANIM_BLEND_15        0x0F00
#define ZOMBIE_ANIM_FRAME_3         RE2_BE4(0x00030000)
#define ZOMBIE_ANIM_STEP_NORM       0x0100
#define ZOMBIE_ANIM_STEP_FAST       0x0200
#define ZOMBIE_ANIM_STEP_REV        0x00010100
#define ZOMBIE_ANIM_FEAST_STAND     RE2_BE4(0x15000F00)
#define ZOMBIE_ANIM_FALL_DOWN       RE2_BE4(0x0A000F00)
#define ZOMBIE_ANIM_QTURN_TURN      RE2_BE4(0x19000700)
#define ZOMBIE_ANIM_QTURN_LUNGE     RE2_BE4(0x1B000700)
#define ZOMBIE_ANIM_VOMIT           RE2_BE4(0x11000F00)
#define ZOMBIE_ANIM_RESPAWN_IDLE    RE2_BE4(0x01000000)
#define ZOMBIE_EVENT_FLAG_TRIGGER   0x10000
#define ZOMBIE_FEAST_BLOOD_ESP      0x13D0
#define ZOMBIE_FEAST_BLOOD_PART_OFS 0xBF8
#define ZOMBIE_FEAST_BLOOD_VX       200
#define ZOMBIE_SPAWN_FLAG_GRAB      0x0001
#define ZOMBIE_SPAWN_FLAG_NO_STAG   0x0040
#define ZOMBIE_SPAWN_FLAG_NO_BURN   0x0080
#define ZOMBIE_SPAWN_FLAG_CRAWL     0x2000
#define ZOMBIE_SPAWN_FLAG_FEAST     0x4000
#define ZOMBIE_SPAWN_CLEAR_FEAST    0xBFFF
#define ZOMBIE_SPAWN_GRAB_MASK      0xFFC0
#define ZOMBIE_STATUS_CRAWLING      0x0002
#define ZOMBIE_STATUS_BACK_DOWN     0x0004
#define ZOMBIE_STATUS_SHOVED        0x0008
#define ZOMBIE_STATUS_DOWN_LOCK     0x0010
#define ZOMBIE_STATUS_NO_L_ARM      0x0020
#define ZOMBIE_STATUS_NO_R_ARM      0x0040
#define ZOMBIE_STATUS_NO_ARMS       (ZOMBIE_STATUS_NO_L_ARM | ZOMBIE_STATUS_NO_R_ARM)
#define ZOMBIE_STATUS_DOWN_FALL     0x0202
#define ZOMBIE_STATUS_BURNING       0x0800
#define ZOMBIE_COL_LOCK_BIT         S8_SIGN_BIT
#define ZOMBIE_COL_UNLOCK_MASK      BIT_MASK_7
#define ZOMBIE_VOICE_COOLDOWN       150
#define ZOMBIE_SFX_VOMIT            5
#define ZOMBIE_SFX_LIMB_LOSS        9
#define ZOMBIE_SFX_MOAN_A           10
#define ZOMBIE_SFX_MOAN_B           11
#define ZOMBIE_SFX_GROAN_A          12
#define ZOMBIE_SFX_GROAN_B          13
#define ZOMBIE_SHOVE_INIT_VEL       0x190
#define ZOMBIE_SHOVE_DECEL          0x1E
#define ZOMBIE_SHOVE_ALT_FRAME_BASE 0x14
#define ZOMBIE_SHOVE_ANIM_BACK_ALT  13
#define ZOMBIE_CRAWL_FALL_FRAME_BASE 10
#define ZOMBIE_PART_R_SHIN          10
#define ZOMBIE_PART_L_THIGH         12
#define ZOMBIE_PART_L_SHIN          13
#define ZOMBIE_PART_EXTRA_16        16
#define ZOMBIE_STAGGER_BASE         0x10
#define ZOMBIE_LOW_AIM_CLEAR_MASK   0x0C000000
#define ZOMBIE_LOW_AIM_KEEP_MASK    0xF3FFFFFF
#define ZOMBIE_LOW_AIM_SET_BIT      0x04000000
#define ZOMBIE_RTN_CHASE            RE2_RTN_MOVE_1
#define ZOMBIE_RTN_GRAB             RE2_BE4(0x01030000)
#define ZOMBIE_RTN_CRAWL            RE2_BE4(0x01050000)
#define ZOMBIE_RTN_CRAWL_DOWN       RE2_BE4(0x01050200)
#define ZOMBIE_RTN_CRAWL_HIT        RE2_BE4(0x01050600)
#define ZOMBIE_WINDOW_FLAG_ACTIVE   0x4000
#define ZOMBIE_WINDOW_FLAG_HIT      0x8000
#define ZOMBIE_WINDOW_CLEAR_HIT     0x7FFF
#define ZOMBIE_WINDOW_YAW_ALT_BIT   0x4000
#define ZOMBIE_WINDOW_POUND_BASE    0x3C
#define ZOMBIE_TURN_SLOW            0x10
#define ZOMBIE_TURN_MED             0x20
#define ZOMBIE_TURN_FAST            0x80
#define ZOMBIE_QTURN_STEP_RATE      0xBE
#define ZOMBIE_QTURN_CONE_TOL       0x140
#define ZOMBIE_QTURN_VEL_X          0x0B
#define ZOMBIE_QTURN_LUNGE_END      0x19
#define ZOMBIE_FALL_GRAB_FRAME      0x12
#define ZOMBIE_FALL_GRAB_DIST       0x708U
#define ZOMBIE_QTURN_GRAB_DIST      0x514U
#define ZOMBIE_QTURN_GRAB_FRAME_MAX 0x0BU
#define ZOMBIE_PL_SUB_NO_GRAB       0x0F
#define ZOMBIE_GRAB_LOCK_BIT        S8_SIGN_BIT
#define ZOMBIE_GRAB_UNLOCK_MASK     BIT_MASK_7
#define ZOMBIE_PL_STATUS_CLEAR_GRAB 0xED
#define ZOMBIE_GRAB_ACTOR_FLAGS     0x1004
#define ZOMBIE_RESPAWN_HIT_ZONE_HP  0x0D
#define ZOMBIE_RESPAWN_INIT_FLAGS   0x0C000001
#define ZOMBIE_RESPAWN_COL_RAD      0x1F4
#define ZOMBIE_RESPAWN_COL_Y        0x5DC
#define ZOMBIE_RESPAWN_SMALL_SCALE  0xE66
#define ZOMBIE_TEX_CFG_HI_MASK      0xC0
#define ZOMBIE_DEFAULT_TINT_RGB     0x808080
#define ZOMBIE_VOMIT_SPAWN_FRAME    0x0A
#define ZOMBIE_VOMIT_ESP_CMD        0x0A001000
#define ZOMBIE_VOMIT_COOLDOWN       0x3C
#define ZOMBIE_NO_STAGGER_THRESH    0x17
#define ZOMBIE_STAGGER_BLOOD_ESP    0x17D0
#define ZOMBIE_STAGGER_BLOOD_Y      800
#define ZOMBIE_STAGGER_HEAD_BLOOD_Y 500
#define ZOMBIE_DMG_FLAG_ARM_R       0x80
#define ZOMBIE_DMG_FLAG_ARMS        0xC0
#define ZOMBIE_LIMB_BLOOD_ESP_A     0x1F40
#define ZOMBIE_LIMB_BLOOD_ESP_B     0x1B58
#define ZOMBIE_GIB_ENABLE_FLAGS     0x1062
#define ZOMBIE_GIB_GRAVITY          10
#define ZOMBIE_GIB_INIT_VY          (-200)
#define ZOMBIE_GIB_LIFE             50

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
    u8 a[8];
} ZombieAnimIdTable8;
typedef struct {
    u8 b[6];
} Arr6;
typedef struct {
    u8 b[8];
} Chunk8;
typedef struct {
    s32 w[8];
} Chunk32;
typedef struct ZombieActionActor ZombieActionActor;
struct ZombieActionActor {
    u32 flags;
    union {
        u32 word;
        s32 s_word;
        struct {
            u8 main;
            u8 sub;
            u8 step;
            u8 phase;
        } bytes;
    } state;
    u8 enemy_id;
    u8 pad09[0x1F];
    u8 pos_buf[0x3E];
    Re2I16 yaw;
    u8 pad68[0x13A];
    u8 floor_level;
    u8 pad1A3[1];
    s32 skel_data;
    u8 pad1A8[2];
    u16 spawn_flags;
    u8 pad1AC[0x34];
    s16 vel_x;
    u8 pad1E2[2];
    s16 vel_z;
    u8 pad1E6[2];
    union {
        u32 word;
        s32 s_word;
        struct {
            u8 id;
            u8 frame;
            u8 blend;
            u8 mode;
        } bytes;
    } anim_seq;
    u8 pad1EC[2];
    s8 hit_zone_b;
    u8 pad1EF[5];
    Re2I16 timer_a;
    s16 stop_ticks;
    u8 pad1F8[0xE];
    s8 variant;
    s8 dir;
    u8 pad208[0xC];
    RE2_PTR_CELL(u32) anim_event_flags;
    s32 skel_anim_bank;
    u8 pad21C[0x10];
    s32 extra_anim_hdr;
    s32 extra_anim_bank;
    RE2_PTR_CELL(Re2PartsWork) parts;
    u8 pad238[0x28];
    s16 target_x;
    s16 target_z;
    u8 pad264[8];
    u16 dmg_flags;
    u8 hit_part_idx;
    u8 col_flags;
    u16 window_yaw_cfg;
    u16 window_flags;
    u8 pad274[0x18];
    u32 target_dist;
    u8 pad290[0x24];
    u8 gait_anim_id;
    u8 pad2B5[1];
    u16 status_bits;
    u8 pad2B8[6];
    Re2I8 posture_mode;
    Re2I8 stagger_thresh;
    u8 pad2C0[0x10];
    u8 feast_exit_timer;
    u8 pad2D1[4];
    u8 voice_cooldown;
    u8 burn_hits;
    u8 pad2D7[3];
    s8 vomit_cooldown;
};

extern const ZombieAnimIdTable8 k_zombie_feast_anim_tbl;
extern Arr6 k_zombie_shove_anim_tbl;
extern s32 g_player_pos;
extern Chunk32 k_gte_identity_mtx;
extern u16 k_gte_identity_rot3x3[3][3];
extern Chunk8 k_zombie_respawn_gait_tbl;
extern u16 k_zombie_hp_normal_tbl[];
extern u32 g_player_state_word;
typedef void (*k_zombie_damage_weapon_tbl_PcFn)(ZombieActionActor *, s32, s32);
extern RE2_FPTR_CELL(k_zombie_damage_weapon_tbl_PcFn) k_zombie_damage_weapon_tbl[][9];
typedef void (*k_zombie_damage_posture_tbl_PcFn)(ZombieActionActor *, s32, s32);
extern RE2_FPTR_CELL(k_zombie_damage_posture_tbl_PcFn) k_zombie_damage_posture_tbl[];
extern u8 g_game_state[];

extern u32 actor_rand_u8(void);
extern void actor_pin_foot_ik_anchor(ZombieActionActor *, s32, s32);
extern void actor_turn_toward_xz(void *, s32, s32, s32);
extern void actor_apply_local_vel_xz(void *, s32);
extern s16 actor_calc_turn_step_yaw(void *, s32, s32);
extern s32 actor_calc_turn_step_xz(void *, s32, s32, s32);
extern void actor_extract_anim_root_delta(void *, void *, void *, s32);
extern s32 actor_is_outside_yaw_cone(void *, void *, s16, s32);
extern s32 esp_spawn_basic(s32, s32, void *, void *);
extern void sndmgr_queue_actor_sfx(s32, void *);
extern s32 skelanim_step_euler_keyframe(void *, void *, void *, u32);
extern void t64rq_bind_secondary_tex_variant(void *, void *, s32);
extern void skelanim_rebuild_hierarchy(void *, void *);
extern void zombie_apply_burn_fx(ZombieActionActor *);
extern void zombie_apply_acid_fx(ZombieActionActor *);
extern void zombie_apply_char_fx(ZombieActionActor *);
extern void zombie_spawn_spark_fx(ZombieActionActor *);
extern void zombie_down_damage(ZombieActionActor *, s32, s32);

void zombie_feast_update(ZombieActionActor *zombie, s32 anim_tbl, s32 anim_data) {
    ZombieAnimIdTable8 tbl = k_zombie_feast_anim_tbl;
    SVECTOR6 vec;

    switch (zombie->state.bytes.step) {
    case ZOMBIE_FEAST_INIT:
        zombie->state.bytes.step = 1;
        zombie->anim_seq.word = RE2_BE4((tbl.a[actor_rand_u8() & 7] << 24) + ZOMBIE_ANIM_BLEND_7);
        zombie->col_flags |= ZOMBIE_COL_LOCK_BIT;
    case ZOMBIE_FEAST_CHEW:
        zombie->state.bytes.step += skelanim_step_euler_keyframe(zombie, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_FAST);
        if (zombie->anim_seq.bytes.blend == 0) {
            actor_pin_foot_ik_anchor(zombie, 0, 1);
        }
        if (*RE2_PTR_GET(zombie->anim_event_flags, u32) & ZOMBIE_EVENT_FLAG_TRIGGER) {
            u8 *p = (u8 *)RE2_PTR_GET(zombie->parts, Re2PartsWork);
            vec.vx = ZOMBIE_FEAST_BLOOD_VX;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(ZOMBIE_FEAST_BLOOD_ESP, (actor_rand_u8() & BYTE_MASK) << 4, p + ZOMBIE_FEAST_BLOOD_PART_OFS, &vec);
        }
        if (!(zombie->spawn_flags & ZOMBIE_SPAWN_FLAG_FEAST)) {
            zombie->state.bytes.step = 3;
        }
        break;
    case ZOMBIE_FEAST_LOOP:
        zombie->anim_seq.word = (RE2_BE4((tbl.a[actor_rand_u8() & 7] << 24)) + ZOMBIE_ANIM_FRAME_3);
        zombie->state.bytes.step = 1;
        break;
    case ZOMBIE_FEAST_STAND_INIT:
        zombie->state.bytes.step = 4;
        zombie->anim_seq.word = ZOMBIE_ANIM_FEAST_STAND;
        zombie->feast_exit_timer = 2;
        zombie->col_flags &= ZOMBIE_COL_UNLOCK_MASK;
        zombie->status_bits |= ZOMBIE_STATUS_DOWN_LOCK;
        if (zombie->voice_cooldown == 0) {
            if (!(actor_rand_u8() & 1)) {
                if (actor_rand_u8() & 1) {
                    sndmgr_queue_actor_sfx(ZOMBIE_SFX_MOAN_B, zombie);
                } else if (actor_rand_u8() & 1) {
                    sndmgr_queue_actor_sfx(ZOMBIE_SFX_MOAN_A, zombie);
                }
            }
            zombie->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
    case ZOMBIE_FEAST_STAND:
        if (skelanim_step_euler_keyframe(zombie, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORM) != 0) {
            zombie->state.bytes.step = 5;
            zombie->status_bits &= ~ZOMBIE_STATUS_DOWN_LOCK;
        }
        break;
    case ZOMBIE_FEAST_DONE:
        zombie->state.word = ZOMBIE_RTN_CHASE;
        zombie->col_flags &= ZOMBIE_COL_UNLOCK_MASK;
        zombie->status_bits &= ~ZOMBIE_STATUS_DOWN_LOCK;
        break;
    case ZOMBIE_FEAST_TURN_INIT:
        zombie->state.bytes.step = 7;
        zombie->anim_seq.word = (RE2_BE4(((actor_rand_u8() & 7) << 16)) + ZOMBIE_ANIM_FEAST_STAND);
    case ZOMBIE_FEAST_TURN:
        actor_turn_toward_xz(zombie, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ZOMBIE_TURN_SLOW);
        zombie->state.bytes.step += skelanim_step_euler_keyframe(zombie, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_REV);
        break;
    case ZOMBIE_FEAST_RESET:
        zombie->state.bytes.step = 0;
        break;
    }
}

void zombie_shove_back_check(void) {

}

void zombie_shove_back_update(ZombieActionActor *zombie, s32 anim_tbl, s32 anim_data) {
    u8 tbl1[2][2] = { { 3, 3 }, { 4, ZOMBIE_SHOVE_ANIM_BACK_ALT } };
    Arr6 tbl2 = k_zombie_shove_anim_tbl;

    switch (zombie->state.bytes.step) {
    case ZOMBIE_SHOVE_INIT:
        zombie->variant = actor_rand_u8() & 1;
        zombie->anim_seq.word = RE2_BE4((tbl1[zombie->dir][zombie->variant] << 24) + ((actor_rand_u8() & 3) << 16));
        if (zombie->dir != 0 && zombie->variant != 0) {
            zombie->anim_seq.bytes.frame = (actor_rand_u8() & 3) + ZOMBIE_SHOVE_ALT_FRAME_BASE;
        }
        zombie->state.bytes.step = 1;
        zombie->vel_x = ZOMBIE_SHOVE_INIT_VEL;
        zombie->vel_z = 0;
        zombie->stop_ticks = 0;
        zombie->timer_a.s = zombie->dir * ANGLE_180;
        zombie->status_bits &= ~ZOMBIE_STATUS_DOWN_LOCK;
        zombie->status_bits |= ZOMBIE_STATUS_SHOVED;
        if (zombie->voice_cooldown == 0 && (actor_rand_u8() & 1)) {
            sndmgr_queue_actor_sfx(ZOMBIE_SFX_GROAN_A, zombie);
            zombie->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
    case ZOMBIE_SHOVE_SLIDE:
        actor_apply_local_vel_xz(zombie, zombie->timer_a.s);
        zombie->vel_x -= ZOMBIE_SHOVE_DECEL;
        if (zombie->vel_x < 0) {
            zombie->vel_x = 0;
            zombie->stop_ticks++;
        }
        if (zombie->stop_ticks == 1) {
            if (((s32)(actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & 7) {
                zombie->state.word = ZOMBIE_RTN_CRAWL;
                zombie->stagger_thresh.u = (actor_rand_u8() & BIT_MASK_4) + ZOMBIE_STAGGER_BASE;
                zombie->status_bits &= ~ZOMBIE_STATUS_SHOVED;
                zombie->variant = zombie->dir;
                zombie->status_bits &= ~ZOMBIE_STATUS_BACK_DOWN;
                if (zombie->variant != 0) {
                    zombie->status_bits |= ZOMBIE_STATUS_BACK_DOWN;
                }
                zombie->anim_seq.word = RE2_BE4((tbl2.b[zombie->variant] << 24) + ((zombie->variant * 5 + ZOMBIE_CRAWL_FALL_FRAME_BASE) << 16) + ZOMBIE_ANIM_BLEND_15);
                zombie->state.bytes.step = 1;
                zombie->posture_mode.u = 0;
                zombie->dir = 0;
                zombie->status_bits |= ZOMBIE_STATUS_DOWN_FALL;
                zombie->flags = (zombie->flags & ~ZOMBIE_LOW_AIM_CLEAR_MASK) | ZOMBIE_LOW_AIM_SET_BIT;
                zombie->col_flags |= ZOMBIE_COL_LOCK_BIT;
                zombie->spawn_flags |= ZOMBIE_SPAWN_FLAG_CRAWL;
                if (zombie->voice_cooldown == 0) {
                    sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZOMBIE_SFX_GROAN_A : ZOMBIE_SFX_GROAN_B, zombie);
                    zombie->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
                }
                zombie->timer_a.s = 0;
                break;
            }
        }
        zombie->state.bytes.step += skelanim_step_euler_keyframe(zombie, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORM);
        break;
    case ZOMBIE_SHOVE_RECOVER:
        zombie->state.word = ZOMBIE_RTN_CHASE;
        zombie->status_bits &= ~ZOMBIE_STATUS_SHOVED;
        break;
    }
}

void zombie_window_break_check(void) {

}

void zombie_window_break_update(ZombieActionActor *zombie) {
    u8 tbl[3] = { 0, 2, 4 };
    s16 r;

    zombie->window_flags |= ZOMBIE_WINDOW_FLAG_ACTIVE;
    switch (zombie->state.bytes.step) {
    case ZOMBIE_WINDOW_TURN_INIT:
        zombie->anim_seq.word = RE2_BE4((zombie->gait_anim_id << 24) + ((actor_rand_u8() & 3) << 16) + ZOMBIE_ANIM_BLEND_15);
        zombie->state.bytes.step = 1;
        zombie->variant = 0;
        if (zombie->window_yaw_cfg & ZOMBIE_WINDOW_YAW_ALT_BIT) {
            zombie->variant = (actor_rand_u8() & 1) + 1;
        }
    case ZOMBIE_WINDOW_TURN:
        skelanim_step_euler_keyframe(zombie, RE2_PTR(void, zombie->skel_data), RE2_PTR(void, zombie->skel_anim_bank), ZOMBIE_ANIM_STEP_NORM);
        r = actor_calc_turn_step_yaw(zombie, zombie->window_yaw_cfg & ANGLE_MASK, ZOMBIE_TURN_MED);
        zombie->yaw.u += r;
        if (r == 0) {
            zombie->state.bytes.step = 2;
        }
        break;
    case ZOMBIE_WINDOW_POUND_INIT:
        zombie->anim_seq.word = RE2_BE4(((tbl[zombie->variant] + (actor_rand_u8() & 1)) << 24) + ((actor_rand_u8() & 7) << 16) + ZOMBIE_ANIM_BLEND_15);
        zombie->state.bytes.step = 3;
        zombie->timer_a.s = (actor_rand_u8() & BIT_MASK_7) + ZOMBIE_WINDOW_POUND_BASE;
    case ZOMBIE_WINDOW_POUND:
        if (skelanim_step_euler_keyframe(zombie, RE2_PTR(void, zombie->extra_anim_hdr), RE2_PTR(void, zombie->extra_anim_bank), ZOMBIE_ANIM_STEP_NORM)) {
            zombie->anim_seq.word = RE2_BE4(((tbl[zombie->variant] + (actor_rand_u8() & 1)) << 24) + ((actor_rand_u8() & 7) << 16) + ZOMBIE_ANIM_BLEND_15);
        }
        zombie->window_flags &= ZOMBIE_WINDOW_CLEAR_HIT;
        if (*RE2_PTR_GET(zombie->anim_event_flags, u32) & ZOMBIE_EVENT_FLAG_TRIGGER) {
            zombie->window_flags |= ZOMBIE_WINDOW_FLAG_HIT;
        }
        if (--zombie->timer_a.s == -1) {
            zombie->state.bytes.step = 4;
        }
        break;
    case ZOMBIE_WINDOW_DONE:
        zombie->state.word = ZOMBIE_RTN_CHASE;
        break;
    }
}

void zombie_fall_down_check(void) {

}

void zombie_fall_down_update(ZombieActionActor *zombie, s32 anim_tbl, s32 anim_data) {
    switch (zombie->state.bytes.step) {
    case ZOMBIE_FALL_INIT:
        zombie->anim_seq.s_word = ZOMBIE_ANIM_FALL_DOWN;
        zombie->state.bytes.step = 1;
        actor_turn_toward_xz(zombie, zombie->target_x, zombie->target_z, ZOMBIE_TURN_FAST);
        zombie->timer_a.u = 0;
        zombie->posture_mode.s = 0;
        zombie->dir = 0;
        zombie->status_bits = (zombie->status_bits & ~ZOMBIE_STATUS_BACK_DOWN) | ZOMBIE_STATUS_CRAWLING;
        zombie->flags = (zombie->flags & ZOMBIE_LOW_AIM_KEEP_MASK) | ZOMBIE_LOW_AIM_SET_BIT;
        zombie->col_flags |= ZOMBIE_COL_LOCK_BIT;
        zombie->spawn_flags |= ZOMBIE_SPAWN_FLAG_CRAWL;
        if (zombie->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZOMBIE_SFX_MOAN_A : ZOMBIE_SFX_MOAN_B, zombie);
            zombie->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
    case ZOMBIE_FALL_ANIM:
        if (++zombie->timer_a.u & 1) {
            actor_extract_anim_root_delta(zombie, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), 0);
        } else {
            zombie->vel_x >>= 2;
        }
        zombie->state.bytes.step += skelanim_step_euler_keyframe(zombie, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORM);
        actor_apply_local_vel_xz(zombie, 0);
        if (zombie->anim_seq.bytes.frame >= ZOMBIE_FALL_GRAB_FRAME) {
            if ((s16)actor_calc_turn_step_xz(zombie, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ANGLE_22_5) == 0 &&
                zombie->target_dist < ZOMBIE_FALL_GRAB_DIST &&
                !(((Re2GameState *)g_game_state)->player_invuln_flg & ZOMBIE_GRAB_LOCK_BIT) &&
                zombie->floor_level == ((Re2GameState *)g_game_state)->player_floor_idx) {
                zombie->state.s_word = ZOMBIE_RTN_CHASE;
                zombie->spawn_flags = (zombie->spawn_flags & ZOMBIE_SPAWN_GRAB_MASK) | ZOMBIE_SPAWN_FLAG_GRAB;
                ((Re2GameState *)g_game_state)->player_invuln_flg |= ZOMBIE_GRAB_LOCK_BIT;
            }
        } else {
            actor_turn_toward_xz(zombie, zombie->target_x, zombie->target_z, ZOMBIE_TURN_SLOW);
        }
        break;
    case ZOMBIE_FALL_DOWN:
        zombie->state.s_word = ZOMBIE_RTN_CRAWL_DOWN;
        zombie->stagger_thresh.u = (actor_rand_u8() & BIT_MASK_4) + ZOMBIE_STAGGER_BASE;
        zombie->variant = 0;
        break;
    }
}

void zombie_quick_turn_check(ZombieActionActor *zombie) {
    u32 d = zombie->target_dist;

    if (zombie->state.bytes.step == 3 &&
        d < ZOMBIE_QTURN_GRAB_DIST &&
        !(((Re2GameState *)g_game_state)->player_invuln_flg & ZOMBIE_GRAB_LOCK_BIT) &&
        zombie->anim_seq.bytes.frame < ZOMBIE_QTURN_GRAB_FRAME_MAX &&
        zombie->floor_level == ((Re2GameState *)g_game_state)->player_floor_idx &&
        ((Re2GameState *)g_game_state)->player_char_id != ZOMBIE_PL_SUB_NO_GRAB) {
        if (!(zombie->status_bits & ZOMBIE_STATUS_NO_L_ARM) &&
            actor_is_outside_yaw_cone(zombie->pos_buf, &g_player_pos, (s16)(zombie->yaw.u + ANGLE_22_5), ANGLE_22_5) == 0) {
            zombie->state.s_word = ZOMBIE_RTN_GRAB;
            ((Re2GameState *)g_game_state)->player_invuln_flg |= ZOMBIE_GRAB_LOCK_BIT;
        }
        if (!(zombie->status_bits & ZOMBIE_STATUS_NO_R_ARM) &&
            actor_is_outside_yaw_cone(zombie->pos_buf, &g_player_pos, (s16)(zombie->yaw.u - ANGLE_22_5), ANGLE_22_5) == 0) {
            zombie->state.s_word = ZOMBIE_RTN_GRAB;
            ((Re2GameState *)g_game_state)->player_invuln_flg |= ZOMBIE_GRAB_LOCK_BIT;
        }
    }
}

void zombie_quick_turn_update(ZombieActionActor *zombie, s32 anim_tbl, s32 anim_data) {
    switch (zombie->state.bytes.step) {
    case ZOMBIE_QTURN_TURN_INIT:
        zombie->anim_seq.s_word = ZOMBIE_ANIM_QTURN_TURN;
        zombie->state.bytes.step = 1;
        actor_turn_toward_xz(zombie, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ZOMBIE_TURN_MED);
        zombie->timer_a.u = actor_calc_turn_step_xz(zombie, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ZOMBIE_QTURN_STEP_RATE);
        if (zombie->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(ZOMBIE_SFX_MOAN_A, zombie);
            zombie->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
        zombie->vel_x = ZOMBIE_QTURN_VEL_X;
    case ZOMBIE_QTURN_TURN:
        if (actor_calc_turn_step_xz(zombie, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ZOMBIE_QTURN_CONE_TOL) == 0) {
            zombie->timer_a.u = 0;
            zombie->state.bytes.step = 2;
        }
        zombie->yaw.u += zombie->timer_a.u;
        if (skelanim_step_euler_keyframe(zombie, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_FAST) != 0) {
            zombie->state.bytes.step = 2;
        }
        break;
    case ZOMBIE_QTURN_LUNGE_INIT:
        zombie->anim_seq.s_word = ZOMBIE_ANIM_QTURN_LUNGE;
        zombie->state.bytes.step = 3;
    case ZOMBIE_QTURN_LUNGE:
        actor_turn_toward_xz(zombie, ((Re2GameState *)g_game_state)->player_pos_x.w, ((Re2GameState *)g_game_state)->player_pos_z.w, ZOMBIE_TURN_MED);
        actor_extract_anim_root_delta(zombie, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(zombie, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_FAST) != 0) {
            zombie->state.s_word = ZOMBIE_RTN_CHASE;
        }
        actor_apply_local_vel_xz(zombie, 0);
        if (zombie->anim_seq.bytes.frame == ZOMBIE_QTURN_LUNGE_END) {
            zombie->state.s_word = ZOMBIE_RTN_CHASE;
        }
        break;
    }
}

void zombie_respawn_reset_check(void) {

}

void zombie_respawn_reset_update(Re2Actor *actor, s32 anim_tbl, s32 anim_data) {
    s32 pad[2];
    Chunk8 gait_tbl;
    s32 tex_variant;
    Re2PartsWork *p;
    s32 cnt;
    s32 i, j;
    u32 init_flags;

    gait_tbl = k_zombie_respawn_gait_tbl;
    actor->routine.s_word = RE2_RTN_MOVE_0;
    skelanim_rebuild_hierarchy(actor, RE2_PTR(void, actor->anim_chunk_ptr));
    actor->init_param_c = 0;
    actor->ctrl_flg = 0;
    actor->init_param_a = 0;
    actor->invuln_timer = 0;
    actor->hp = k_zombie_hp_normal_tbl[actor_rand_u8() & BIT_MASK_4];
    actor->anim_slot = ZOMBIE_RESPAWN_HIT_ZONE_HP;
    actor->anim_aux_b = ZOMBIE_RESPAWN_HIT_ZONE_HP;
    actor->anim_aux_c = ZOMBIE_RESPAWN_HIT_ZONE_HP;
    actor->target_partner = gait_tbl.b[actor_rand_u8() & 7];
    actor->ai_flags = 0;
    actor->action_timer = 0;
    actor->spider_ai_state = 0;
    {
        u32 r;
        r = actor_rand_u8();
        init_flags = ZOMBIE_RESPAWN_INIT_FLAGS | ((anim_tbl << 1) & 1);
        do { r &= BIT_MASK_4; } while (0);
        actor->col_size_x = ZOMBIE_RESPAWN_COL_RAD;
        actor->col_ofs_x = ZOMBIE_RESPAWN_COL_RAD;
        actor->col_half_x = ZOMBIE_RESPAWN_COL_RAD;
        actor->col_half_z = ZOMBIE_RESPAWN_COL_RAD;
        actor->ai_sub_id = r + ZOMBIE_STAGGER_BASE;
    }
    actor->active_flg = 1;
    actor->col_y_min = -ZOMBIE_RESPAWN_COL_Y;
    actor->col_y_max = ZOMBIE_RESPAWN_COL_Y;
    actor->hit_weapon_id = 0;
    actor->fx_step = 0;
    actor->col_z_or_rot_x = 0;
    actor->col_w_or_rot_y = 0;
    actor->be_flg = init_flags;
    if (actor->id == EM_ID_ZOMBIE_GIRL) {
        actor->anim_mask_flg = ZOMBIE_RESPAWN_SMALL_SCALE;
    }
    if (actor->id == EM_ID_ZOMBIE_ARMS) {
        actor->anim_mask_flg = ZOMBIE_RESPAWN_SMALL_SCALE;
    }
    actor->anim_state.s_word = ZOMBIE_ANIM_RESPAWN_IDLE;
    skelanim_step_euler_keyframe(actor, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORM);
    if ((actor->status_flags & BIT_MASK_6) == 6) {
        actor->routine.s_word = ZOMBIE_RTN_CHASE;
    }
    if (actor->id == EM_ID_ZOMBIE_1F) {
        if (!(actor->tex_variant_cfg & ZOMBIE_TEX_CFG_HI_MASK)) {
            tex_variant = (u8)((actor_rand_u8() & BYTE_MASK) % 3U);
        }
        if (actor->tex_variant_cfg & BIT_MASK_6) {
            tex_variant = (actor->tex_variant_cfg & BIT_MASK_6) - 1;
        }
        p = RE2_PTR_GET(actor->parts, Re2PartsWork);
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork) + 1;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork) + 2;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork) + 3;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork) + 4;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork) + 5;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork) + 6;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork) + 7;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork) + 9;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork) + ZOMBIE_PART_R_SHIN;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork) + ZOMBIE_PART_L_THIGH;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork) + ZOMBIE_PART_L_SHIN;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = RE2_PTR_GET(actor->parts, Re2PartsWork) + ZOMBIE_PART_EXTRA_16;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
    }
    p = RE2_PTR_GET(actor->parts, Re2PartsWork);
    cnt = actor->part_count;
    do {
        u16 *d;
        u16 *s;
        *(Chunk32 *)p->world_mtx = k_gte_identity_mtx;
        d = (u16 *)p->local_mtx;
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
        p->render_flags = 0;
        *(s32 *)&p->rot_x = 0;
        p->rot_z = 0;
        p->flags = 1;
        p->tint_color = ZOMBIE_DEFAULT_TINT_RGB;
        p->col_ofs_x = 0;
        p->vel_y = 0;
        p->cur_rot_z = 0;
        p->ang_vel_x = 0;
        p->ik_limit_c = 0;
        p->ik_limit_d = 0;
        p++;
        cnt--;
    } while (cnt != 0);
    RE2_PTR_GET(actor->parts, Re2PartsWork)[15].flags = 0;
    RE2_PTR_GET(actor->parts, Re2PartsWork)[16].flags = 0;
}

void zombie_vomit_check(void) {

}

void zombie_vomit_update(ZombieActionActor *zombie, s32 anim_tbl, s32 anim_data) {
    u8 step;

    step = zombie->state.bytes.step;
    switch (step) {
    case ZOMBIE_VOMIT_INIT:
        zombie->anim_seq.s_word = ZOMBIE_ANIM_VOMIT;
        zombie->state.bytes.step = 1U;
        zombie->vel_x = ZOMBIE_QTURN_VEL_X;
        /* fallthrough */
    case ZOMBIE_VOMIT_PLAY:
        if (zombie->anim_seq.bytes.frame == ZOMBIE_VOMIT_SPAWN_FRAME) {
            esp_spawn_basic(ZOMBIE_VOMIT_ESP_CMD, zombie->yaw.s, &RE2_PTR_GET(zombie->parts, Re2PartsWork)[8].world_mtx, NULL);
            sndmgr_queue_actor_sfx(ZOMBIE_SFX_VOMIT, zombie);
        }
        if (skelanim_step_euler_keyframe(zombie, RE2_PTR(void, anim_tbl), RE2_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORM) != 0) {
            zombie->state.s_word = RE2_RTN_MOVE_0;
            zombie->vomit_cooldown = ZOMBIE_VOMIT_COOLDOWN;
        }
        return;
    }
}

void zombie_climb_over_check(void) {

}

void zombie_climb_over_update(ZombieActionActor *zombie) {
    u8 step;

    step = zombie->state.bytes.step;
    switch (step) {
    case ZOMBIE_CLIMB_WAIT:
        zombie->anim_seq.s_word = 0;
        skelanim_step_euler_keyframe(zombie, RE2_PTR(void, zombie->extra_anim_hdr), RE2_PTR(void, zombie->extra_anim_bank), ZOMBIE_ANIM_STEP_NORM);
        if (zombie->window_yaw_cfg & 1) {
            zombie->state.bytes.step = 1U;
            zombie->anim_seq.s_word = 0;
            return;
        }
        return;
    case ZOMBIE_CLIMB_ANIM:
        actor_extract_anim_root_delta(zombie, RE2_PTR(void, zombie->extra_anim_hdr), RE2_PTR(void, zombie->extra_anim_bank), 0);
        if (skelanim_step_euler_keyframe(zombie, RE2_PTR(void, zombie->extra_anim_hdr), RE2_PTR(void, zombie->extra_anim_bank), ZOMBIE_ANIM_STEP_NORM) != 0) {
            zombie->state.s_word = ZOMBIE_RTN_CRAWL_HIT;
            zombie->dir = 0;
            zombie->variant = 0;
            zombie->col_flags &= ZOMBIE_COL_UNLOCK_MASK;
            zombie->spawn_flags &= ZOMBIE_SPAWN_CLEAR_FEAST;
            zombie->flags &= ~BE_FLAG_DAMAGEABLE;
        }
        actor_apply_local_vel_xz(zombie, 0);
        break;
    }
}

void zombie_damage_dispatch(ZombieActionActor *zombie, s32 anim_tbl, s32 anim_data) {
    Re2SVec vec;
    s32 lim;
    Re2PartsWork *p;
    Re2PartsWork *p15;

    if ((u8)((Re2GameState *)g_game_state)->pl_routine_0 == RE2_ROUTINE_EVENT && RE2_PTR_GET(((Re2GameState *)g_game_state)->grabber_work, ZombieActionActor) == zombie) {
        ((Re2GameState *)g_game_state)->player_invuln_flg &= ZOMBIE_GRAB_UNLOCK_MASK;
        ((Re2GameState *)g_game_state)->pl_ik_flg &= ZOMBIE_PL_STATUS_CLEAR_GRAB;
        zombie->flags &= ~ZOMBIE_GRAB_ACTOR_FLAGS;
        g_player_state_word = RE2_RTN_MOVE_0;
        ((Re2GameState *)g_game_state)->pl_be_flag &= ~ZOMBIE_GRAB_ACTOR_FLAGS;
    }
    if (zombie->spawn_flags & ZOMBIE_SPAWN_FLAG_GRAB) {
        RE2_FPTR_GET(k_zombie_damage_posture_tbl[zombie->state.bytes.sub - 1], k_zombie_damage_posture_tbl_PcFn)(zombie, anim_tbl, anim_data);
        return;
    }
    if (zombie->status_bits & ZOMBIE_STATUS_DOWN_LOCK) {
        zombie_down_damage(zombie, anim_tbl, anim_data);
        return;
    }
    lim = 0;
    if ((zombie->spawn_flags & ZOMBIE_SPAWN_FLAG_NO_STAG) && zombie->state.bytes.sub != WPN_KNIFE) {
        lim = ZOMBIE_NO_STAGGER_THRESH;
    }
    if (zombie->state.bytes.step == 0 && lim >= zombie->stagger_thresh.s) {
        if (zombie->posture_mode.u == 1 || zombie->state.bytes.sub == WPN_KNIFE) {
            zombie->posture_mode.u = 1;
            zombie->state.word = ZOMBIE_RTN_CRAWL;
            zombie->stagger_thresh.s = (actor_rand_u8() & BIT_MASK_4) + ZOMBIE_STAGGER_BASE;
            if ((u8)(zombie->hit_part_idx % 3) == 0) {
                p = &RE2_PTR_GET(zombie->parts, Re2PartsWork)[1];
                vec.vx = 0;
                vec.vy = ZOMBIE_STAGGER_BLOOD_Y;
                vec.vz = 0;
                esp_spawn_basic(ZOMBIE_STAGGER_BLOOD_ESP, zombie->yaw.s, &p->world_mtx, &vec);
                return;
            }
            p = &RE2_PTR_GET(zombie->parts, Re2PartsWork)[8];
            vec.vx = ((Re2Split32 *)&p->local_tx)->u.lo;
            vec.vy = ((Re2Split32 *)&p->local_ty)->u.lo + ZOMBIE_STAGGER_HEAD_BLOOD_Y;
            vec.vz = ((Re2Split32 *)&p->local_tz)->u.lo;
            p = RE2_PTR_GET(zombie->parts, Re2PartsWork);
            esp_spawn_basic(FX_ONE, zombie->yaw.s, &p->world_mtx, &vec);
            return;
        }
        zombie->posture_mode.u = 1;
    }
    if (zombie->status_bits & ZOMBIE_STATUS_CRAWLING) {
        zombie->dir = 1;
        zombie->state.word = ZOMBIE_RTN_CRAWL_HIT;
        if (zombie->state.bytes.sub == WPN_GRENADE_FLAME && !(zombie->spawn_flags & ZOMBIE_SPAWN_FLAG_NO_BURN)) {
            zombie_apply_burn_fx(zombie);
            zombie->status_bits |= ZOMBIE_STATUS_BURNING;
        }
        if (zombie->state.bytes.sub == WPN_GRENADE_ACID) {
            zombie_apply_acid_fx(zombie);
        }
        if (zombie->state.bytes.sub == WPN_GRENADE_EXPL && !(zombie->spawn_flags & ZOMBIE_SPAWN_FLAG_NO_BURN)) {
            zombie_apply_char_fx(zombie);
        }
        if (zombie->state.bytes.sub == WPN_SPARK_SHOT) {
            zombie_spawn_spark_fx(zombie);
        }
        if (zombie->state.bytes.sub == WPN_FLAMETHROWER) {
            if (!(zombie->spawn_flags & ZOMBIE_SPAWN_FLAG_NO_BURN) && zombie->burn_hits >= 9) {
                zombie_apply_burn_fx(zombie);
                zombie->status_bits |= ZOMBIE_STATUS_BURNING;
            }
            zombie->burn_hits++;
        }
        return;
    }
    if (!(zombie->status_bits & ZOMBIE_STATUS_NO_ARMS) && zombie->hit_zone_b < 0 && (zombie->dmg_flags & ZOMBIE_DMG_FLAG_ARMS)) {
        sndmgr_queue_actor_sfx(ZOMBIE_SFX_LIMB_LOSS, zombie);
        if (zombie->dmg_flags & ZOMBIE_DMG_FLAG_ARM_R) {
            p = &RE2_PTR_GET(zombie->parts, Re2PartsWork)[12];
            zombie->status_bits |= ZOMBIE_STATUS_NO_R_ARM;
        } else {
            p = &RE2_PTR_GET(zombie->parts, Re2PartsWork)[9];
            zombie->status_bits |= ZOMBIE_STATUS_NO_L_ARM;
        }
        if ((actor_rand_u8() & 1) && zombie->enemy_id != EM_ID_ZOMBIE_ARMS) {
            p15 = &RE2_PTR_GET(zombie->parts, Re2PartsWork)[15];
            p->tex_param_3 = p15->tex_param_3;
            p->mesh_prim_a = p15->mesh_prim_a;
            p->mesh_vtx_b = p15->mesh_vtx_b;
            p->mesh_prim_b = p15->mesh_prim_b;
        }
        esp_spawn_basic(ZOMBIE_LIMB_BLOOD_ESP_A, (actor_rand_u8() & BYTE_MASK) << 4, &p->world_mtx, NULL);
        p++;
        {
            u32 flg = p->flags;
            if (((Re2GameState *)g_game_state)->opt_flags & 8) {
                flg |= ZOMBIE_GIB_ENABLE_FLAGS;
            }
            p->flags = flg;
        }
        p->scatter_yaw = zombie->yaw.s + ANGLE_180;
        p->scatter_vel_y = ZOMBIE_GIB_GRAVITY;
        p->scatter_pitch = ZOMBIE_GIB_INIT_VY;
        p->detach_state = 0;
        p->detach_timer = ZOMBIE_GIB_LIFE;
        p->scatter_vel_z = 0;
        p->rot_y = zombie->yaw.s;
        p->scatter_roll = ANGLE_90;
        esp_spawn_basic(ZOMBIE_LIMB_BLOOD_ESP_B, (actor_rand_u8() & BYTE_MASK) << 4, &p->world_mtx, NULL);
    }
    RE2_FPTR_GET(k_zombie_damage_weapon_tbl[zombie->state.bytes.sub - 1][zombie->hit_part_idx], k_zombie_damage_weapon_tbl_PcFn)(zombie, anim_tbl, anim_data);
}
