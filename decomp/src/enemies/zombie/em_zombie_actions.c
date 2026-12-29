/* enemies/zombie/em_zombie_actions.c (2 TUs, profile=gcc281_o2_asn64) */
#include "types.h"
#include "common.h"
#include "re2_constants.h"
#include "re2_enums.h"

#define ZOMBIE_ANIM_BLEND_7         0x0700
#define ZOMBIE_ANIM_BLEND_15        0x0F00
#define ZOMBIE_ANIM_FRAME_3         0x00030000
#define ZOMBIE_ANIM_STEP_NORM       0x0100
#define ZOMBIE_ANIM_STEP_FAST       0x0200
#define ZOMBIE_ANIM_STEP_REV        0x00010100
#define ZOMBIE_ANIM_FEAST_STAND     0x15000F00
#define ZOMBIE_ANIM_FALL_DOWN       0x0A000F00
#define ZOMBIE_ANIM_QTURN_TURN      0x19000700
#define ZOMBIE_ANIM_QTURN_LUNGE     0x1B000700
#define ZOMBIE_ANIM_VOMIT           0x11000F00
#define ZOMBIE_ANIM_RESPAWN_IDLE    0x01000000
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
#define ZOMBIE_RTN_GRAB             0x01030000
#define ZOMBIE_RTN_CRAWL            0x01050000
#define ZOMBIE_RTN_CRAWL_DOWN       0x01050200
#define ZOMBIE_RTN_CRAWL_HIT        0x01050600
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
    F5_PTR_CELL(u32) anim_event_flags;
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
    F5_PTR_CELL(u32) anim_event_flags;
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
    F5_PTR_CELL(Part178) parts;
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
    F5_PTR_CELL(Part178) parts;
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
    F5_PTR_CELL(Part11) parts;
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
    F5_PTR_CELL(ZombieDamageWork) grab_enemy_ptr;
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
typedef void (*k_zombie_damage_weapon_tbl_PcFn)(ZombieDamageWork *, s32, s32);
extern F5_FPTR_CELL(k_zombie_damage_weapon_tbl_PcFn) k_zombie_damage_weapon_tbl[][9];
typedef void (*k_zombie_damage_posture_tbl_PcFn)(ZombieDamageWork *, s32, s32);
extern F5_FPTR_CELL(k_zombie_damage_posture_tbl_PcFn) k_zombie_damage_posture_tbl[];
extern u8 g_game_state[];

extern u32 actor_rand_u8(void);
extern void actor_pin_foot_ik_anchor(Work11 *, s32, s32);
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
        zombie->anim_seq.w = (tbl.a[actor_rand_u8() & 7] << 24) + ZOMBIE_ANIM_BLEND_7;
        zombie->col_flags |= ZOMBIE_COL_LOCK_BIT;
    case ZOMBIE_FEAST_CHEW:
        zombie->rno.b.b2 += skelanim_step_euler_keyframe(zombie, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), ZOMBIE_ANIM_STEP_FAST);
        if (zombie->anim_seq.b.b2 == 0) {
            actor_pin_foot_ik_anchor(zombie, 0, 1);
        }
        if (*F5_PTR_GET(zombie->anim_event_flags, u32) & ZOMBIE_EVENT_FLAG_TRIGGER) {
            s32 p = zombie->parts_ptr;
            vec.vx = ZOMBIE_FEAST_BLOOD_VX;
            vec.vy = 0;
            vec.vz = 0;
            esp_spawn_basic(ZOMBIE_FEAST_BLOOD_ESP, (actor_rand_u8() & BYTE_MASK) << 4, F5_PTR(void, p + ZOMBIE_FEAST_BLOOD_PART_OFS), &vec);
        }
        if (!(zombie->spawn_flags & ZOMBIE_SPAWN_FLAG_FEAST)) {
            zombie->rno.b.b2 = 3;
        }
        break;
    case ZOMBIE_FEAST_LOOP:
        zombie->anim_seq.w = (tbl.a[actor_rand_u8() & 7] << 24) + ZOMBIE_ANIM_FRAME_3;
        zombie->rno.b.b2 = 1;
        break;
    case ZOMBIE_FEAST_STAND_INIT:
        zombie->rno.b.b2 = 4;
        zombie->anim_seq.w = ZOMBIE_ANIM_FEAST_STAND;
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
        if (skelanim_step_euler_keyframe(zombie, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORM) != 0) {
            zombie->rno.b.b2 = 5;
            zombie->status_bits &= ~ZOMBIE_STATUS_DOWN_LOCK;
        }
        break;
    case ZOMBIE_FEAST_DONE:
        zombie->rno.w = ZOMBIE_RTN_CHASE;
        zombie->col_flags &= ZOMBIE_COL_UNLOCK_MASK;
        zombie->status_bits &= ~ZOMBIE_STATUS_DOWN_LOCK;
        break;
    case ZOMBIE_FEAST_TURN_INIT:
        zombie->rno.b.b2 = 7;
        zombie->anim_seq.w = ((actor_rand_u8() & 7) << 16) + ZOMBIE_ANIM_FEAST_STAND;
    case ZOMBIE_FEAST_TURN:
        actor_turn_toward_xz(zombie, ((GameState *)g_game_state)->s18000.player_x, ((GameState *)g_game_state)->s18000.player_z, ZOMBIE_TURN_SLOW);
        zombie->rno.b.b2 += skelanim_step_euler_keyframe(zombie, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), ZOMBIE_ANIM_STEP_REV);
        break;
    case ZOMBIE_FEAST_RESET:
        zombie->rno.b.b2 = 0;
        break;
    }
}

void zombie_shove_back_check(void) {

}

void zombie_shove_back_update(Work *zombie, s32 anim_tbl, s32 anim_data) {
    u8 tbl1[2][2] = { { 3, 3 }, { 4, ZOMBIE_SHOVE_ANIM_BACK_ALT } };
    Arr6 tbl2 = k_zombie_shove_anim_tbl;

    switch (zombie->st.b.step) {
    case ZOMBIE_SHOVE_INIT:
        zombie->shove_variant = actor_rand_u8() & 1;
        zombie->anim_seq.w = (tbl1[zombie->shove_dir][zombie->shove_variant] << 24) + ((actor_rand_u8() & 3) << 16);
        if (zombie->shove_dir != 0 && zombie->shove_variant != 0) {
            zombie->anim_seq.b.b1 = (actor_rand_u8() & 3) + ZOMBIE_SHOVE_ALT_FRAME_BASE;
        }
        zombie->st.b.step = 1;
        zombie->vel_x = ZOMBIE_SHOVE_INIT_VEL;
        zombie->vel_z = 0;
        zombie->stop_ticks = 0;
        zombie->knockback_angle = zombie->shove_dir * ANGLE_180;
        zombie->status_bits &= ~ZOMBIE_STATUS_DOWN_LOCK;
        zombie->status_bits |= ZOMBIE_STATUS_SHOVED;
        if (zombie->voice_cooldown == 0 && (actor_rand_u8() & 1)) {
            sndmgr_queue_actor_sfx(ZOMBIE_SFX_GROAN_A, zombie);
            zombie->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
    case ZOMBIE_SHOVE_SLIDE:
        actor_apply_local_vel_xz(zombie, zombie->knockback_angle);
        zombie->vel_x -= ZOMBIE_SHOVE_DECEL;
        if (zombie->vel_x < 0) {
            zombie->vel_x = 0;
            zombie->stop_ticks++;
        }
        if (zombie->stop_ticks == 1) {
            if (((s32)(actor_rand_u8() & BYTE_MASK) >> (actor_rand_u8() & 3)) & 7) {
                zombie->st.w = ZOMBIE_RTN_CRAWL;
                zombie->stagger_thresh = (actor_rand_u8() & BIT_MASK_4) + ZOMBIE_STAGGER_BASE;
                zombie->status_bits &= ~ZOMBIE_STATUS_SHOVED;
                zombie->shove_variant = zombie->shove_dir;
                zombie->status_bits &= ~ZOMBIE_STATUS_BACK_DOWN;
                if (zombie->shove_variant != 0) {
                    zombie->status_bits |= ZOMBIE_STATUS_BACK_DOWN;
                }
                zombie->anim_seq.w = (tbl2.b[zombie->shove_variant] << 24) + ((zombie->shove_variant * 5 + ZOMBIE_CRAWL_FALL_FRAME_BASE) << 16) + ZOMBIE_ANIM_BLEND_15;
                zombie->st.b.step = 1;
                zombie->posture_mode = 0;
                zombie->shove_dir = 0;
                zombie->status_bits |= ZOMBIE_STATUS_DOWN_FALL;
                zombie->flags = (zombie->flags & ~ZOMBIE_LOW_AIM_CLEAR_MASK) | ZOMBIE_LOW_AIM_SET_BIT;
                zombie->col_flags |= ZOMBIE_COL_LOCK_BIT;
                zombie->spawn_flags |= ZOMBIE_SPAWN_FLAG_CRAWL;
                if (zombie->voice_cooldown == 0) {
                    sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZOMBIE_SFX_GROAN_A : ZOMBIE_SFX_GROAN_B, zombie);
                    zombie->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
                }
                zombie->knockback_angle = 0;
                break;
            }
        }
        zombie->st.b.step += skelanim_step_euler_keyframe(zombie, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORM);
        break;
    case ZOMBIE_SHOVE_RECOVER:
        zombie->st.w = ZOMBIE_RTN_CHASE;
        zombie->status_bits &= ~ZOMBIE_STATUS_SHOVED;
        break;
    }
}

void zombie_window_break_check(void) {

}

void zombie_window_break_update(ZombieWindowWork *zombie) {
    u8 tbl[3] = { 0, 2, 4 };
    s16 r;

    zombie->window_flags |= ZOMBIE_WINDOW_FLAG_ACTIVE;
    switch (zombie->st.b.step) {
    case ZOMBIE_WINDOW_TURN_INIT:
        zombie->anim_seq = (zombie->gait_anim_id << 24) + ((actor_rand_u8() & 3) << 16) + ZOMBIE_ANIM_BLEND_15;
        zombie->st.b.step = 1;
        zombie->break_anim_group = 0;
        if (zombie->window_yaw_cfg & ZOMBIE_WINDOW_YAW_ALT_BIT) {
            zombie->break_anim_group = (actor_rand_u8() & 1) + 1;
        }
    case ZOMBIE_WINDOW_TURN:
        skelanim_step_euler_keyframe(zombie, F5_PTR(void, zombie->skel_data), F5_PTR(void, zombie->skel_anim_bank), ZOMBIE_ANIM_STEP_NORM);
        r = actor_calc_turn_step_yaw(zombie, zombie->window_yaw_cfg & ANGLE_MASK, ZOMBIE_TURN_MED);
        zombie->yaw += r;
        if (r == 0) {
            zombie->st.b.step = 2;
        }
        break;
    case ZOMBIE_WINDOW_POUND_INIT:
        zombie->anim_seq = ((tbl[zombie->break_anim_group] + (actor_rand_u8() & 1)) << 24) + ((actor_rand_u8() & 7) << 16) + ZOMBIE_ANIM_BLEND_15;
        zombie->st.b.step = 3;
        zombie->break_timer = (actor_rand_u8() & BIT_MASK_7) + ZOMBIE_WINDOW_POUND_BASE;
    case ZOMBIE_WINDOW_POUND:
        if (skelanim_step_euler_keyframe(zombie, F5_PTR(void, zombie->extra_anim_hdr), F5_PTR(void, zombie->extra_anim_bank), ZOMBIE_ANIM_STEP_NORM)) {
            zombie->anim_seq = ((tbl[zombie->break_anim_group] + (actor_rand_u8() & 1)) << 24) + ((actor_rand_u8() & 7) << 16) + ZOMBIE_ANIM_BLEND_15;
        }
        zombie->window_flags &= ZOMBIE_WINDOW_CLEAR_HIT;
        if (*F5_PTR_GET(zombie->anim_event_flags, u32) & ZOMBIE_EVENT_FLAG_TRIGGER) {
            zombie->window_flags |= ZOMBIE_WINDOW_FLAG_HIT;
        }
        if (--zombie->break_timer == -1) {
            zombie->st.b.step = 4;
        }
        break;
    case ZOMBIE_WINDOW_DONE:
        zombie->st.w = ZOMBIE_RTN_CHASE;
        break;
    }
}

void zombie_fall_down_check(void) {

}

void zombie_fall_down_update(ZombieFallWork *zombie, s32 anim_tbl, s32 anim_data) {
    switch (zombie->state.b.b2) {
    case ZOMBIE_FALL_INIT:
        zombie->anim_seq.w = ZOMBIE_ANIM_FALL_DOWN;
        zombie->state.b.b2 = 1;
        actor_turn_toward_xz(zombie, zombie->target_x, zombie->target_z, ZOMBIE_TURN_FAST);
        zombie->fall_ticks = 0;
        zombie->posture_mode = 0;
        zombie->fall_dir = 0;
        zombie->status_bits = (zombie->status_bits & ~ZOMBIE_STATUS_BACK_DOWN) | ZOMBIE_STATUS_CRAWLING;
        zombie->flags = (zombie->flags & ZOMBIE_LOW_AIM_KEEP_MASK) | ZOMBIE_LOW_AIM_SET_BIT;
        zombie->col_flags |= ZOMBIE_COL_LOCK_BIT;
        zombie->spawn_flags |= ZOMBIE_SPAWN_FLAG_CRAWL;
        if (zombie->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx((actor_rand_u8() & 1) ? ZOMBIE_SFX_MOAN_A : ZOMBIE_SFX_MOAN_B, zombie);
            zombie->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
    case ZOMBIE_FALL_ANIM:
        if (++zombie->fall_ticks & 1) {
            actor_extract_anim_root_delta(zombie, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), 0);
        } else {
            zombie->vel_x >>= 2;
        }
        zombie->state.b.b2 += skelanim_step_euler_keyframe(zombie, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORM);
        actor_apply_local_vel_xz(zombie, 0);
        if (zombie->anim_seq.b.b1 >= ZOMBIE_FALL_GRAB_FRAME) {
            if ((s16)actor_calc_turn_step_xz(zombie, ((GState *)g_game_state)->player_x, ((GState *)g_game_state)->player_z, ANGLE_22_5) == 0 &&
                zombie->target_dist < ZOMBIE_FALL_GRAB_DIST &&
                !(((GState *)g_game_state)->grab_lock_flags & ZOMBIE_GRAB_LOCK_BIT) &&
                zombie->floor_level == ((GState *)g_game_state)->player_floor) {
                zombie->state.w = ZOMBIE_RTN_CHASE;
                zombie->spawn_flags = (zombie->spawn_flags & ZOMBIE_SPAWN_GRAB_MASK) | ZOMBIE_SPAWN_FLAG_GRAB;
                ((GState *)g_game_state)->grab_lock_flags |= ZOMBIE_GRAB_LOCK_BIT;
            }
        } else {
            actor_turn_toward_xz(zombie, zombie->target_x, zombie->target_z, ZOMBIE_TURN_SLOW);
        }
        break;
    case ZOMBIE_FALL_DOWN:
        zombie->state.w = ZOMBIE_RTN_CRAWL_DOWN;
        zombie->stagger_thresh = (actor_rand_u8() & BIT_MASK_4) + ZOMBIE_STAGGER_BASE;
        zombie->fall_variant = 0;
        break;
    }
}

void zombie_quick_turn_check(ZombieQuickTurnCheckWork *zombie) {
    u32 d = zombie->target_dist;

    if (zombie->state.b.b2 == 3 &&
        d < ZOMBIE_QTURN_GRAB_DIST &&
        !(((GameStateQuickTurnCheck *)g_game_state)->grab_lock_flags & ZOMBIE_GRAB_LOCK_BIT) &&
        zombie->anim_frame < ZOMBIE_QTURN_GRAB_FRAME_MAX &&
        zombie->floor_level == ((GameStateQuickTurnCheck *)g_game_state)->player_floor &&
        ((GameStateQuickTurnCheck *)g_game_state)->player_sub_state != ZOMBIE_PL_SUB_NO_GRAB) {
        if (!(zombie->status_bits & ZOMBIE_STATUS_NO_L_ARM) &&
            actor_is_outside_yaw_cone(zombie->pos_buf, &g_player_pos, (s16)(zombie->yaw + ANGLE_22_5), ANGLE_22_5) == 0) {
            zombie->state.w = ZOMBIE_RTN_GRAB;
            ((GameStateQuickTurnCheck *)g_game_state)->grab_lock_flags |= ZOMBIE_GRAB_LOCK_BIT;
        }
        if (!(zombie->status_bits & ZOMBIE_STATUS_NO_R_ARM) &&
            actor_is_outside_yaw_cone(zombie->pos_buf, &g_player_pos, (s16)(zombie->yaw - ANGLE_22_5), ANGLE_22_5) == 0) {
            zombie->state.w = ZOMBIE_RTN_GRAB;
            ((GameStateQuickTurnCheck *)g_game_state)->grab_lock_flags |= ZOMBIE_GRAB_LOCK_BIT;
        }
    }
}

void zombie_quick_turn_update(ZombieQuickTurnWork *zombie, s32 anim_tbl, s32 anim_data) {
    switch (zombie->state.bytes.step) {
    case ZOMBIE_QTURN_TURN_INIT:
        zombie->anim_seq.word = ZOMBIE_ANIM_QTURN_TURN;
        zombie->state.bytes.step = 1;
        actor_turn_toward_xz(zombie, ((GameStateQuickTurn *)g_game_state)->player_x, ((GameStateQuickTurn *)g_game_state)->player_z, ZOMBIE_TURN_MED);
        zombie->turn_step = actor_calc_turn_step_xz(zombie, ((GameStateQuickTurn *)g_game_state)->player_x, ((GameStateQuickTurn *)g_game_state)->player_z, ZOMBIE_QTURN_STEP_RATE);
        if (zombie->voice_cooldown == 0) {
            sndmgr_queue_actor_sfx(ZOMBIE_SFX_MOAN_A, zombie);
            zombie->voice_cooldown = ZOMBIE_VOICE_COOLDOWN;
        }
        zombie->vel_x = ZOMBIE_QTURN_VEL_X;
    case ZOMBIE_QTURN_TURN:
        if (actor_calc_turn_step_xz(zombie, ((GameStateQuickTurn *)g_game_state)->player_x, ((GameStateQuickTurn *)g_game_state)->player_z, ZOMBIE_QTURN_CONE_TOL) == 0) {
            zombie->turn_step = 0;
            zombie->state.bytes.step = 2;
        }
        zombie->yaw += zombie->turn_step;
        if (skelanim_step_euler_keyframe(zombie, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), ZOMBIE_ANIM_STEP_FAST) != 0) {
            zombie->state.bytes.step = 2;
        }
        break;
    case ZOMBIE_QTURN_LUNGE_INIT:
        zombie->anim_seq.word = ZOMBIE_ANIM_QTURN_LUNGE;
        zombie->state.bytes.step = 3;
    case ZOMBIE_QTURN_LUNGE:
        actor_turn_toward_xz(zombie, ((GameStateQuickTurn *)g_game_state)->player_x, ((GameStateQuickTurn *)g_game_state)->player_z, ZOMBIE_TURN_MED);
        actor_extract_anim_root_delta(zombie, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), 0);
        if (skelanim_step_euler_keyframe(zombie, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), ZOMBIE_ANIM_STEP_FAST) != 0) {
            zombie->state.word = ZOMBIE_RTN_CHASE;
        }
        actor_apply_local_vel_xz(zombie, 0);
        if (zombie->anim_seq.bytes.frame == ZOMBIE_QTURN_LUNGE_END) {
            zombie->state.word = ZOMBIE_RTN_CHASE;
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
    actor->routine_state = RE2_RTN_MOVE_0;
    skelanim_rebuild_hierarchy(actor, F5_PTR(void, actor->skel_data));
    actor->dmg_flags = 0;
    actor->dmg_timer_b = 0;
    actor->dmg_timer_a = 0;
    actor->stun_timer = 0;
    actor->hp = k_zombie_hp_normal_tbl[actor_rand_u8() & BIT_MASK_4];
    actor->hit_zone_a = ZOMBIE_RESPAWN_HIT_ZONE_HP;
    actor->hit_zone_b = ZOMBIE_RESPAWN_HIT_ZONE_HP;
    actor->hit_zone_c = ZOMBIE_RESPAWN_HIT_ZONE_HP;
    actor->gait_anim_id = gait_tbl.b[actor_rand_u8() & 7];
    actor->status_bits = 0;
    actor->action_sub = 0;
    actor->posture_mode = 0;
    {
        u32 r;
        r = actor_rand_u8();
        init_flags = ZOMBIE_RESPAWN_INIT_FLAGS | ((anim_tbl << 1) & 1);
        do { r &= BIT_MASK_4; } while (0);
        actor->col_rad_a = ZOMBIE_RESPAWN_COL_RAD;
        actor->col_rad_b = ZOMBIE_RESPAWN_COL_RAD;
        actor->col_w = ZOMBIE_RESPAWN_COL_RAD;
        actor->col_d = ZOMBIE_RESPAWN_COL_RAD;
        actor->stagger_thresh = r + ZOMBIE_STAGGER_BASE;
    }
    actor->col_layer = 1;
    actor->col_y_min = -ZOMBIE_RESPAWN_COL_Y;
    actor->col_y_max = ZOMBIE_RESPAWN_COL_Y;
    actor->grab_flag_a = 0;
    actor->grab_flag_b = 0;
    actor->col_off_x = 0;
    actor->col_off_z = 0;
    actor->flags = init_flags;
    if (actor->enemy_id == EM_ID_ZOMBIE_GIRL) {
        actor->model_scale = ZOMBIE_RESPAWN_SMALL_SCALE;
    }
    if (actor->enemy_id == EM_ID_ZOMBIE_ARMS) {
        actor->model_scale = ZOMBIE_RESPAWN_SMALL_SCALE;
    }
    actor->anim_state = ZOMBIE_ANIM_RESPAWN_IDLE;
    skelanim_step_euler_keyframe(actor, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORM);
    if ((actor->spawn_type & BIT_MASK_6) == 6) {
        actor->routine_state = ZOMBIE_RTN_CHASE;
    }
    if (actor->enemy_id == EM_ID_ZOMBIE_1F) {
        if (!(actor->tex_variant_cfg & ZOMBIE_TEX_CFG_HI_MASK)) {
            tex_variant = (u8)((actor_rand_u8() & BYTE_MASK) % 3U);
        }
        if (actor->tex_variant_cfg & BIT_MASK_6) {
            tex_variant = (actor->tex_variant_cfg & BIT_MASK_6) - 1;
        }
        p = F5_PTR_GET(actor->parts, Part178);
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = F5_PTR_GET(actor->parts, Part178) + 1;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = F5_PTR_GET(actor->parts, Part178) + 2;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = F5_PTR_GET(actor->parts, Part178) + 3;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = F5_PTR_GET(actor->parts, Part178) + 4;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = F5_PTR_GET(actor->parts, Part178) + 5;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = F5_PTR_GET(actor->parts, Part178) + 6;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = F5_PTR_GET(actor->parts, Part178) + 7;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = F5_PTR_GET(actor->parts, Part178) + 9;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = F5_PTR_GET(actor->parts, Part178) + ZOMBIE_PART_R_SHIN;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = F5_PTR_GET(actor->parts, Part178) + ZOMBIE_PART_L_THIGH;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = F5_PTR_GET(actor->parts, Part178) + ZOMBIE_PART_L_SHIN;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
        p = F5_PTR_GET(actor->parts, Part178) + ZOMBIE_PART_EXTRA_16;
        t64rq_bind_secondary_tex_variant(actor, p, tex_variant);
    }
    p = F5_PTR_GET(actor->parts, Part178);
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
        p->tint_rgba = ZOMBIE_DEFAULT_TINT_RGB;
        p->rot_euler[0] = 0;
        p->rot_euler[1] = 0;
        p->rot_euler[2] = 0;
        p->rot_euler[3] = 0;
        p->rot_euler[4] = 0;
        p->rot_euler[5] = 0;
        p++;
        cnt--;
    } while (cnt != 0);
    F5_PTR_GET(actor->parts, Part178)[15].flags = 0;
    F5_PTR_GET(actor->parts, Part178)[16].flags = 0;
}

void zombie_vomit_check(void) {

}

void zombie_vomit_update(ZombieVomitWork *zombie, s32 anim_tbl, s32 anim_data) {
    u8 step;

    step = zombie->state.bytes.step;
    switch (step) {
    case ZOMBIE_VOMIT_INIT:
        zombie->anim_seq.word = ZOMBIE_ANIM_VOMIT;
        zombie->state.bytes.step = 1U;
        zombie->vel_x = ZOMBIE_QTURN_VEL_X;
        /* fallthrough */
    case ZOMBIE_VOMIT_PLAY:
        if (zombie->anim_seq.bytes.frame == ZOMBIE_VOMIT_SPAWN_FRAME) {
            esp_spawn_basic(ZOMBIE_VOMIT_ESP_CMD, zombie->yaw, &F5_PTR_GET(zombie->parts, Part178)[8].mat, NULL);
            sndmgr_queue_actor_sfx(ZOMBIE_SFX_VOMIT, zombie);
        }
        if (skelanim_step_euler_keyframe(zombie, F5_PTR(void, anim_tbl), F5_PTR(void, anim_data), ZOMBIE_ANIM_STEP_NORM) != 0) {
            zombie->state.word = RE2_RTN_MOVE_0;
            zombie->vomit_cooldown = ZOMBIE_VOMIT_COOLDOWN;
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
        skelanim_step_euler_keyframe(zombie, F5_PTR(void, zombie->extra_anim_hdr), F5_PTR(void, zombie->extra_anim_bank), ZOMBIE_ANIM_STEP_NORM);
        if (zombie->climb_trigger_flags & 1) {
            zombie->state.bytes.step = 1U;
            zombie->anim_seq = 0;
            return;
        }
        return;
    case ZOMBIE_CLIMB_ANIM:
        actor_extract_anim_root_delta(zombie, F5_PTR(void, zombie->extra_anim_hdr), F5_PTR(void, zombie->extra_anim_bank), 0);
        if (skelanim_step_euler_keyframe(zombie, F5_PTR(void, zombie->extra_anim_hdr), F5_PTR(void, zombie->extra_anim_bank), ZOMBIE_ANIM_STEP_NORM) != 0) {
            zombie->state.word = ZOMBIE_RTN_CRAWL_HIT;
            zombie->climb_flag_b = 0;
            zombie->climb_flag_a = 0;
            zombie->col_flags &= ZOMBIE_COL_UNLOCK_MASK;
            zombie->spawn_flags &= ZOMBIE_SPAWN_CLEAR_FEAST;
            zombie->flags &= ~BE_FLAG_DAMAGEABLE;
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

    if (((GameStateDamage *)g_game_state)->player_main_state == RE2_ROUTINE_EVENT && F5_PTR_GET(((GameStateDamage *)g_game_state)->grab_enemy_ptr, ZombieDamageWork) == zombie) {
        ((GameStateDamage *)g_game_state)->grab_lock_flags &= ZOMBIE_GRAB_UNLOCK_MASK;
        ((GameStateDamage *)g_game_state)->player_status_flags &= ZOMBIE_PL_STATUS_CLEAR_GRAB;
        zombie->flags &= ~ZOMBIE_GRAB_ACTOR_FLAGS;
        g_player_state_word = RE2_RTN_MOVE_0;
        ((GameStateDamage *)g_game_state)->player_flags &= ~ZOMBIE_GRAB_ACTOR_FLAGS;
    }
    if (zombie->spawn_flags & ZOMBIE_SPAWN_FLAG_GRAB) {
        F5_FPTR_GET(k_zombie_damage_posture_tbl[zombie->state.bytes.sub - 1], k_zombie_damage_posture_tbl_PcFn)(zombie, anim_tbl, anim_data);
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
    if (zombie->state.bytes.step == 0 && lim >= zombie->stagger_thresh) {
        if (zombie->posture_mode == 1 || zombie->state.bytes.sub == WPN_KNIFE) {
            zombie->posture_mode = 1;
            zombie->state.word = ZOMBIE_RTN_CRAWL;
            zombie->stagger_thresh = (actor_rand_u8() & BIT_MASK_4) + ZOMBIE_STAGGER_BASE;
            if ((u8)(zombie->hit_part_idx % 3) == 0) {
                p = &F5_PTR_GET(zombie->parts, Part11)[1];
                vec.vx = 0;
                vec.vy = ZOMBIE_STAGGER_BLOOD_Y;
                vec.vz = 0;
                esp_spawn_basic(ZOMBIE_STAGGER_BLOOD_ESP, zombie->yaw, &p->world_mtx, &vec);
                return;
            }
            p = &F5_PTR_GET(zombie->parts, Part11)[8];
            vec.vx = p->off_x;
            vec.vy = p->off_y + ZOMBIE_STAGGER_HEAD_BLOOD_Y;
            vec.vz = p->off_z;
            p = F5_PTR_GET(zombie->parts, Part11);
            esp_spawn_basic(FX_ONE, zombie->yaw, &p->world_mtx, &vec);
            return;
        }
        zombie->posture_mode = 1;
    }
    if (zombie->status_bits & ZOMBIE_STATUS_CRAWLING) {
        zombie->down_hit_flag = 1;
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
            p = &F5_PTR_GET(zombie->parts, Part11)[12];
            zombie->status_bits |= ZOMBIE_STATUS_NO_R_ARM;
        } else {
            p = &F5_PTR_GET(zombie->parts, Part11)[9];
            zombie->status_bits |= ZOMBIE_STATUS_NO_L_ARM;
        }
        if ((actor_rand_u8() & 1) && zombie->enemy_id != EM_ID_ZOMBIE_ARMS) {
            p15 = &F5_PTR_GET(zombie->parts, Part11)[15];
            p->mesh_vtx_a = p15->mesh_vtx_a;
            p->mesh_prim_a = p15->mesh_prim_a;
            p->mesh_vtx_b = p15->mesh_vtx_b;
            p->mesh_prim_b = p15->mesh_prim_b;
        }
        esp_spawn_basic(ZOMBIE_LIMB_BLOOD_ESP_A, (actor_rand_u8() & BYTE_MASK) << 4, &p->world_mtx, NULL);
        p++;
        {
            u32 flg = p->flags;
            if (((GameStateDamage *)g_game_state)->gore_config_flags & 8) {
                flg |= ZOMBIE_GIB_ENABLE_FLAGS;
            }
            p->flags = flg;
        }
        p->gib_yaw = zombie->yaw + ANGLE_180;
        p->gib_gravity = ZOMBIE_GIB_GRAVITY;
        p->gib_vel_y = ZOMBIE_GIB_INIT_VY;
        p->gib_timer = 0;
        p->gib_life = ZOMBIE_GIB_LIFE;
        p->gib_rot_x = 0;
        p->gib_rot_y = zombie->yaw;
        p->gib_rot_z = ANGLE_90;
        esp_spawn_basic(ZOMBIE_LIMB_BLOOD_ESP_B, (actor_rand_u8() & BYTE_MASK) << 4, &p->world_mtx, NULL);
    }
    F5_FPTR_GET(k_zombie_damage_weapon_tbl[zombie->state.bytes.sub - 1][zombie->hit_part_idx], k_zombie_damage_weapon_tbl_PcFn)(zombie, anim_tbl, anim_data);
}
